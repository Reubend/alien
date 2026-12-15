// [Alien pure view (ts) | 194 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
function mapPut(m: any, k: any, v: any): any { const out = new Map(m); out.set(k, v); return out; }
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
function al_vec_ref(v: any, i: any): any { // negative i counts from the end; out of range is an error
  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= v.length) throw new Error("Index out of bounds");
  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/**
 * Classify a hoistable stub move as `(list kind dst read-key)`: kind 'reg (GPR destination) or 'slot (8-byte
 * `[rbp + off]` destination below the GC count header), read-key the GPR id or slot offset it reads (nil for an
 * immediate). Only non-faulting, flag-free moves qualify; anything else is nil.
 */
export function xaBeX64ShMovInfo(ins: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case 1n:
    {
      const d = nth(1n, ins);
      const s = nth(2n, ins);
      if (((d === 4n) ||
        (d === 5n) ||
        (d === 12n) ||
        (d === 13n) ||
        (d === s) ||
        (s === 4n) ||
        (s === 5n))) {
        return null;
      } else {
        return [sym("reg"), d, s];
      }
    }
    case 2n:
    {
      const d = nth(1n, ins);
      const off = nth(3n, ins);
      if (((nth(2n, ins) === 5n) &&
        (off < -8n) &&
        ((off & 7n) === 0n) &&
        (!(d === 4n)) &&
        (!(d === 5n)) &&
        (!(d === 12n)) &&
        (!(d === 13n)))) {
        return [sym("reg"), d, off];
      } else {
        return null;
      }
    }
    case 3n:
    {
      const off = nth(2n, ins);
      const s = nth(3n, ins);
      if (((nth(1n, ins) === 5n) && (off < -8n) && ((off & 7n) === 0n) && (!(s === 4n)) && (!(s === 5n)))) {
        return [sym("slot"), off, s];
      } else {
        return null;
      }
    }
    case 4n:
    {
      const d = nth(1n, ins);
      if (((d === 4n) || (d === 5n) || (d === 12n) || (d === 13n))) {
        return null;
      } else {
        return [sym("reg"), d, null];
      }
    }
    case 142n:
    {
      const off = nth(2n, ins);
      if (((nth(1n, ins) === 5n) && (off < -8n) && ((off & 7n) === 0n))) {
        return [sym("slot"), off, null];
      } else {
        return null;
      }
    }
    default:
    {
      return null;
    }
  }
}

/**
 * Return `(cons moves lt)` when the instructions from index `i` are 1..2 hoistable moves then `(7 lt)` to a local
 * label, else nil.
 */
export function xaBeX64ShStub(iv: unknown, i: unknown, n: unknown, k: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = head(ins);
    if ((op === 7n)) {
      const lt = nth(1n, ins);
      if (((k > 0n) && al_truthy(xaBeX64PeepLocalLblP(lt)))) {
        return cons(reverse(acc), lt);
      } else {
        return null;
      }
    } else if ((k >= 2n)) {
      return null;
    } else if ((xaBeX64ShMovInfo(ins) === null)) {
      return null;
    } else {
      return xaBeX64ShStub(iv, al_wrap((i + 1n)), n, al_wrap((k + 1n)), cons(ins, acc));
    }
  }
}

/** True when the access `[disp, disp + w)` overlaps the 8-byte slot at `off`. */
export function xaBeX64ShOverlapP(disp: unknown, w: unknown, off: unknown): unknown {
  return (al_bool((disp < al_wrap((off + 8n)))) && al_bool((al_wrap((disp + w)) > off)));
}

/**
 * Classify how `ins` touches the 8-byte frame slot `[rbp + off]`: 'kill (exact full overwrite, or the frame teardown
 * `mov rsp, rbp` after which no slot is read), 'use (any read, partial or wide overlap, rbp-based address escape or
 * copy, rbp as a SIB base or index, indirect call, arena call, or, when `groot` marks a counted GC-root slot, any
 * call: every call is a GC safepoint that scans counted slots), or nil (no interaction).
 */
export function xaBeX64ShSlotTouch(ins: unknown, off: unknown, groot: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case 1n:
    {
      if ((!(nth(2n, ins) === 5n))) {
        return null;
      } else if ((nth(1n, ins) === 4n)) {
        return sym("kill");
      } else {
        return sym("use");
      }
    }
    case 3n:
    case 142n:
    {
      if ((nth(1n, ins) === 5n)) {
        const d = nth(2n, ins);
        if ((d === off)) {
          return sym("kill");
        } else if (al_truthy(xaBeX64ShOverlapP(d, 8n, off))) {
          return sym("use");
        } else {
          return null;
        }
      } else {
        return null;
      }
    }
    case 39n:
    case 136n:
    case 144n:
    case 96n:
    case 115n:
    case 98n:
    case 151n:
    case 107n:
    case 122n:
    case 128n:
    {
      if (((nth(1n, ins) === 5n) && al_truthy(xaBeX64ShOverlapP(nth(2n, ins), 32n, off)))) {
        return sym("use");
      } else {
        return null;
      }
    }
    case 2n:
    case 38n:
    case 135n:
    case 143n:
    case 245n:
    case 261n:
    case 95n:
    case 114n:
    case 81n:
    case 97n:
    case 111n:
    case 126n:
    case 134n:
    case 171n:
    case 106n:
    case 121n:
    case 127n:
    {
      if (((nth(2n, ins) === 5n) && al_truthy(xaBeX64ShOverlapP(nth(3n, ins), 32n, off)))) {
        return sym("use");
      } else {
        return null;
      }
    }
    case 14n:
    {
      if ((nth(2n, ins) === 5n)) {
        return sym("use");
      } else {
        return null;
      }
    }
    case 148n:
    case 40n:
    case 42n:
    case 44n:
    case 187n:
    case 196n:
    case 197n:
    case 210n:
    case 120n:
    case 246n:
    case 247n:
    {
      if (((nth(2n, ins) === 5n) || (nth(3n, ins) === 5n))) {
        return sym("use");
      } else {
        return null;
      }
    }
    case 41n:
    case 43n:
    case 45n:
    case 188n:
    case 190n:
    case 211n:
    case 248n:
    {
      if (((nth(1n, ins) === 5n) || (nth(2n, ins) === 5n))) {
        return sym("use");
      } else {
        return null;
      }
    }
    case 72n:
    case 73n:
    case 74n:
    {
      if ((nth(1n, ins) === 5n)) {
        return sym("use");
      } else {
        return null;
      }
    }
    case 9n:
    {
      const tgt = nth(1n, ins);
      if ((al_truthy(groot) || (!stringp(tgt)) || (stringFind(tgt, "arena", 0n) >= 0n))) {
        return sym("use");
      } else {
        return null;
      }
    }
    case 54n:
    case 55n:
    case 59n:
    case 243n:
    case 244n:
    {
      return sym("use");
    }
    default:
    {
      return null;
    }
  }
}

/**
 * True when the `pause` at index `i` is the unreachable tail of a noreturn trap call (any other `pause`, such as a
 * spin-wait hint, falls through like an ordinary instruction).
 */
export function xaBeX64ShPauseExitP(iv: unknown, i: unknown): unknown {
  return (
    (i > 0n)
      ? (() => {
        const p = al_vec_ref(iv, al_wrap((i - 1n)));
        return ((head(p) === 9n) ? xaBeX64GcdNoreturnLblP(nth(1n, p)) : null);
      })()
      : null
  );
}

/**
 * At a function exit or noreturn transfer reading GPR mask `mask`, a raw slot is dead and a register is dead unless
 * read; a counted GC-root slot ('groot) is not, since the frame may still be scanned (only the teardown kills it).
 */
export function xaBeX64ShExitOkP(kind: unknown, dst: unknown, mask: unknown): unknown {
  if (al_eq(kind, sym("slot"))) {
    return true;
  } else if (al_eq(kind, sym("groot"))) {
    return null;
  } else {
    return al_bool(((mask & al_wrap((1n << (dst & 63n)))) === 0n));
  }
}

/** Pop the next unvisited path start from `wl` and walk it, or succeed when every path is proven. */
// local
/** @unique seen: !map */
function xaBeX64ShDeadP(iv: unknown, n: unknown, lblPos: unknown, kind: unknown, dst: unknown, callArityM: unknown, wl: unknown, seen: ReadonlyMap<unknown, unknown>, budget: unknown): unknown {
  if ((wl === null)) {
    return true;
  } else if (seen.has(head(wl))) {
    return xaBeX64ShDeadP(iv, n, lblPos, kind, dst, callArityM, tail(wl), seen, budget);
  } else {
    return xaBeX64ShDeadWalk(iv, n, lblPos, kind, dst, callArityM, xaBeX64ShPathBody(iv, n, head(wl)), tail(wl), mapPut(seen, head(wl), true), budget);
  }
}

/**
 * First instruction index of a path starting at `s`: a path start at a label (already marked covered) begins at the
 * instruction after it.
 */
export function xaBeX64ShPathBody(iv: unknown, n: unknown, s: unknown): unknown {
  if (((s < n) && (head(al_vec_ref(iv, s)) === 0n))) {
    return al_wrap((s + 1n));
  } else {
    return s;
  }
}

/**
 * Forward walk from index `i` proving that location `dst` ('reg GPR id or 'slot rbp offset) is overwritten before any
 * read on every path or the function exits; local branch targets join the worklist `wl`. The shared instruction
 * budget, unknown transfers and missing labels fail closed (nil).
 */
// local
/** @unique seen: !map */
function xaBeX64ShDeadWalk(iv: unknown, n: unknown, lblPos: unknown, kind: unknown, dst: unknown, callArityM: unknown, i: unknown, wl: unknown, seen: ReadonlyMap<unknown, unknown>, budget: unknown): unknown {
  if (((budget <= 0n) || (i >= n))) {
    return null;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = head(ins);
    const b1 = al_wrap((budget - 1n));
    switch (op) {
      case 0n:
      {
        if (seen.has(i)) {
          return xaBeX64ShDeadP(iv, n, lblPos, kind, dst, callArityM, wl, seen, b1);
        } else {
          return xaBeX64ShDeadWalk(iv, n, lblPos, kind, dst, callArityM, al_wrap((i + 1n)), wl, mapPut(seen, i, true), b1);
        }
      }
      case 51n:
      case 191n:
      case 267n:
      {
        return xaBeX64ShDeadWalk(iv, n, lblPos, kind, dst, callArityM, al_wrap((i + 1n)), wl, seen, b1);
      }
      case 5n:
      case 6n:
      {
        const tgt = nth(2n, ins);
        const ti = (lblPos.get(tgt) ?? null);
        if ((!(ti === null))) {
          return xaBeX64ShDeadWalk(iv, n, lblPos, kind, dst, callArityM, al_wrap((i + 1n)), cons(ti, wl), seen, b1);
        } else if (al_truthy(xaBeX64PeepLocalLblP(tgt))) {
          return null;
        } else if (((al_eq(kind, sym("slot")) || al_eq(kind, sym("groot"))) &&
          (!(al_equal(tgt, "rt_sb_stack_err"))))) {
          return null;
        } else if (al_truthy(xaBeX64ShExitOkP(kind, dst, (al_equal(tgt, "rt_sb_stack_err") ? 12336n : 65535n)))) {
          return xaBeX64ShDeadWalk(iv, n, lblPos, kind, dst, callArityM, al_wrap((i + 1n)), wl, seen, b1);
        } else {
          return null;
        }
      }
      case 7n:
      case 8n:
      {
        const tgt = nth(1n, ins);
        const ti = (lblPos.get(tgt) ?? null);
        if ((!(ti === null))) {
          return xaBeX64ShDeadP(iv, n, lblPos, kind, dst, callArityM, cons(ti, wl), seen, b1);
        } else if (al_truthy(xaBeX64PeepLocalLblP(tgt))) {
          return null;
        } else if (al_truthy(xaBeX64ShExitOkP(kind, dst, (49160n | xaBeX64LvCallUseMask(tgt, callArityM))))) {
          return xaBeX64ShDeadP(iv, n, lblPos, kind, dst, callArityM, wl, seen, b1);
        } else {
          return null;
        }
      }
      case 21n:
      {
        if ((al_eq(kind, sym("groot")) || al_truthy(xaBeX64ShExitOkP(kind, dst, 61759n)))) {
          return xaBeX64ShDeadP(iv, n, lblPos, kind, dst, callArityM, wl, seen, b1);
        } else {
          return null;
        }
      }
      case 60n:
      {
        return null;
      }
      case 75n:
      {
        if (al_truthy(xaBeX64ShPauseExitP(iv, i))) {
          return xaBeX64ShDeadP(iv, n, lblPos, kind, dst, callArityM, wl, seen, b1);
        } else {
          return xaBeX64ShDeadWalk(iv, n, lblPos, kind, dst, callArityM, al_wrap((i + 1n)), wl, seen, b1);
        }
      }
      default:
      {
        if ((al_eq(kind, sym("slot")) || al_eq(kind, sym("groot")))) {
          const tc = xaBeX64ShSlotTouch(ins, dst, al_eq(kind, sym("groot")));
          if (al_eq(tc, sym("use"))) {
            return null;
          } else if (al_eq(tc, sym("kill"))) {
            return xaBeX64ShDeadP(iv, n, lblPos, kind, dst, callArityM, wl, seen, b1);
          } else {
            return xaBeX64ShDeadWalk(iv, n, lblPos, kind, dst, callArityM, al_wrap((i + 1n)), wl, seen, b1);
          }
        } else {
          const bit = al_wrap((1n << (dst & 63n)));
          const u = xaBeX64LvStep(ins, 0n, null, null, callArityM, 61759n);
          const a = xaBeX64LvStep(ins, 131071n, null, null, callArityM, 61759n);
          if ((!((u & bit) === 0n))) {
            return null;
          } else if (((a & bit) === 0n)) {
            return xaBeX64ShDeadP(iv, n, lblPos, kind, dst, callArityM, wl, seen, b1);
          } else {
            return xaBeX64ShDeadWalk(iv, n, lblPos, kind, dst, callArityM, al_wrap((i + 1n)), wl, seen, b1);
          }
        }
      }
    }
  }
}

/**
 * True when every destination of `moves` is dead at instruction index `start`; slot destinations at or above `gc-lo`
 * (the counted GC-root region) are walked as 'groot.
 */
export function xaBeX64ShMovesDeadP(moves: unknown, iv: unknown, n: unknown, lblPos: unknown, start: unknown, callArityM: unknown, gcLo: unknown): unknown {
  if ((moves === null)) {
    return true;
  } else {
    const mi = xaBeX64ShMovInfo(head(moves));
    const k0 = head(mi);
    const k = ((al_eq(k0, sym("slot")) && (nth(1n, mi) >= gcLo)) ? sym("groot") : k0);
    return (
      al_truthy(xaBeX64ShDeadP(iv, n, lblPos, k, nth(1n, mi), callArityM, [start], new Map(), 96n))
        ? xaBeX64ShMovesDeadP(tail(moves), iv, n, lblPos, start, callArityM, gcLo)
        : null
    );
  }
}

/**
 * Lowest offset of the counted GC-root slot region `[rbp - 8 * (count + 1), rbp - 16]` of a framed function, read from
 * its prologue `push rbp; mov rbp, rsp; push count`; fail-closed (every slot counted) when no such prologue is found or
 * the count header `[rbp - 8]` is ever written.
 */
export function xaBeX64ShGcLo(iv: unknown, n: unknown): unknown {
  const pidx = xaBeX64ShFindPush(iv, 0n, ((n < 16n) ? n : 16n));
  if (((pidx < 0n) ||
    (al_wrap((pidx + 2n)) >= n) ||
    (!(al_truthy(xaBeX64RtcIns3P(al_vec_ref(iv, al_wrap((pidx + 1n))), 1n, 5n, 4n)))) ||
    (!(head(al_vec_ref(iv, al_wrap((pidx + 2n)))) === 20n)) ||
    (!(numberp(nth(1n, al_vec_ref(iv, al_wrap((pidx + 2n))))))) ||
    (nth(1n, al_vec_ref(iv, al_wrap((pidx + 2n)))) < 0n) ||
    al_truthy(xaBeX64ShHdrWrittenP(iv, al_wrap((pidx + 3n)), n)))) {
    return -1000000000n;
  } else {
    return al_wrap((-8n - al_wrap((8n * nth(1n, al_vec_ref(iv, al_wrap((pidx + 2n))))))));
  }
}

/** Index of the first frame push `push rbp` in `iv` before index `lim`, or -1. */
export function xaBeX64ShFindPush(iv: unknown, i: unknown, lim: unknown): unknown {
  if ((i >= lim)) {
    return -1n;
  } else if (al_truthy(xaBeX64GsPushRbpP(al_vec_ref(iv, i)))) {
    return i;
  } else {
    return xaBeX64ShFindPush(iv, al_wrap((i + 1n)), lim);
  }
}

/** True when some instruction from index `i` stores to (any byte of) the count header `[rbp - 8]`. */
export function xaBeX64ShHdrWrittenP(iv: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else if (al_truthy((() => {
    const ins = al_vec_ref(iv, i);
    switch (head(ins)) {
      case 3n:
      case 142n:
      case 39n:
      case 136n:
      case 144n:
      case 96n:
      case 115n:
      case 98n:
      case 151n:
      case 107n:
      case 122n:
      case 128n:
      {
        return ((nth(1n, ins) === 5n) ? xaBeX64ShOverlapP(nth(2n, ins), 32n, -8n) : null);
      }
      default:
      {
        return null;
      }
    }
  })())) {
    return true;
  } else {
    return xaBeX64ShHdrWrittenP(iv, al_wrap((i + 1n)), n);
  }
}

/** GPR read mask of a cmp/test flag setter (ops 10/13 read one register, 22/28 two), or -1 for any other op. */
export function xaBeX64ShFlagSrcMask(ins: unknown): unknown {
  switch (head(ins)) {
    case 10n:
    case 13n:
    {
      return al_wrap((1n << (nth(1n, ins) & 63n)));
    }
    case 22n:
    case 28n:
    {
      return (al_wrap((1n << (nth(1n, ins) & 63n))) | al_wrap((1n << (nth(2n, ins) & 63n))));
    }
    default:
    {
      return -1n;
    }
  }
}

/**
 * Static branch prediction for hoisting: true when the `jcc cc` after flag setter `fs` is predicted taken. Against a
 * constant (`cmp-ri`) or zero (`test r, r`), equality is predicted false (`ne` taken) and signed orderings taken; a
 * tag/bit-mask test is predicted clean (`e` taken, `ne` not); sign/overflow traps are predicted clear. Register
 * pair equality/ordering and unsigned range checks have no prior and are never hoisted.
 */
export function xaBeX64ShHotArmP(fs: unknown, cc: unknown): unknown {
  const op = head(fs);
  const zeroTest = (al_bool((op === 28n)) && al_bool((nth(1n, fs) === nth(2n, fs))));
  const maskTest = (al_bool((op === 13n)) || (al_bool((op === 28n)) && al_bool((!al_truthy(zeroTest)))));
  const vsConst = ((op === 10n) ? true : zeroTest);
  const k = xaBeX64ShCcClass(cc);
  if ((k === 4n)) {
    return true;
  } else if (al_truthy(maskTest)) {
    return al_bool((k === 1n));
  } else if ((!al_truthy(vsConst))) {
    return null;
  } else {
    return (al_bool((k === 2n)) || al_bool((k === 3n)));
  }
}

/**
 * Classify a condition-code string by its bytes: 1 `e`, 2 `ne`, 3 signed ordering (`g`/`ge`/`l`/`le`), 4 `ns`/`no`,
 * 0 anything else.
 */
export function xaBeX64ShCcClass(cc: unknown): unknown {
  const n = al_len(cc);
  if ((n === 1n)) {
    const c0 = al_at(cc, 0n);
    if ((c0 === 101n)) {
      return 1n;
    } else if (((c0 === 103n) || (c0 === 108n))) {
      return 3n;
    } else {
      return 0n;
    }
  } else if ((n === 2n)) {
    const c0 = al_at(cc, 0n);
    const c1 = al_at(cc, 1n);
    if (((c0 === 110n) && (c1 === 101n))) {
      return 2n;
    } else if ((((c0 === 103n) || (c0 === 108n)) && (c1 === 101n))) {
      return 3n;
    } else if (((c0 === 110n) && ((c1 === 115n) || (c1 === 111n)))) {
      return 4n;
    } else {
      return 0n;
    }
  } else {
    return 0n;
  }
}

/** GPR write mask of hoistable `moves`. */
export function xaBeX64ShMovesWmask(moves: unknown, acc: unknown): unknown {
  if ((moves === null)) {
    return acc;
  } else {
    const mi = xaBeX64ShMovInfo(head(moves));
    return xaBeX64ShMovesWmask(tail(moves), (al_eq(head(mi), sym("reg")) ? (acc | al_wrap((1n << (nth(1n, mi) & 63n)))) : acc));
  }
}

/** Location keys (GPR ids 0..15 and negative slot offsets) that `moves` read or write, prepended onto `acc`. */
export function xaBeX64ShLocs(moves: unknown, acc: unknown): unknown {
  if ((moves === null)) {
    return acc;
  } else {
    const mi = xaBeX64ShMovInfo(head(moves));
    const a1 = cons(nth(1n, mi), acc);
    return xaBeX64ShLocs(tail(moves), ((nth(2n, mi) === null) ? a1 : cons(nth(2n, mi), a1)));
  }
}

/** Map each local label to its instruction index. */
// local
/** @unique m: !map */
function xaBeX64ShLblPos(iv: unknown, i: unknown, n: unknown, m: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((i >= n)) {
    return m;
  } else {
    const ins = al_vec_ref(iv, i);
    return xaBeX64ShLblPos(iv, al_wrap((i + 1n)), n, (
      ((head(ins) === 0n) && al_truthy(xaBeX64PeepLocalLblP(nth(1n, ins))))
        ? mapPut(m, nth(1n, ins), i)
        : m
    ));
  }
}

/**
 * Map every label defined in `iv` from index `i` onward (both local labels and non-local intra-function labels such as
 * switch `xjta_*` / `xjtd_*` blocks) so CFG walks never mistake an internal target for an external exit.
 */
// local
/** @unique m: !map */
function xaBeX64ShBodyLblPos(iv: unknown, i: unknown, n: unknown, m: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((i >= n)) {
    return m;
  } else {
    const ins = al_vec_ref(iv, i);
    return xaBeX64ShBodyLblPos(iv, al_wrap((i + 1n)), n, ((head(ins) === 0n) ? mapPut(m, nth(1n, ins), i) : m));
  }
}

/** True when `iv` from index `i` contains `(140 "e" _)` (`sete`), the idiom that can seed fixnum-flag implications. */
export function xaBeX64ShHasSeteP(iv: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else if (al_truthy((() => {
    const ins = al_vec_ref(iv, i);
    return (al_bool((head(ins) === 140n)) && al_equal(nth(1n, ins), "e"));
  })())) {
    return true;
  } else {
    return xaBeX64ShHasSeteP(iv, al_wrap((i + 1n)), n);
  }
}

/**
 * True when any move in `moves` stores a register into a frame slot (`mov [rbp + off], r`): alien-ir-verify carries
 * fixnum provenance ('fx) through every aligned rbp slot, counted GC root or raw area alike, and a reload restores
 * it, so such a store must stay below the fixnum-proving `test r, 7`.
 */
export function xaBeX64ShMovesRegStoreP(moves: unknown): unknown {
  if ((moves === null)) {
    return null;
  } else if (al_truthy((() => {
    const ins = head(moves);
    return (al_bool((head(ins) === 3n)) && al_bool((nth(1n, ins) === 5n)));
  })())) {
    return true;
  } else {
    return xaBeX64ShMovesRegStoreP(tail(moves));
  }
}

/**
 * True when any move in `moves` copies or stores a register (`mov-rr` / `mov-mr`): only those can read the witness
 * register an implied `test f, f` guard proves, since a slot load or an immediate never reads a register.
 */
export function xaBeX64ShMovesReadRegP(moves: unknown): unknown {
  if ((moves === null)) {
    return null;
  } else if (al_truthy((() => {
    const op = head(head(moves));
    return (al_bool((op === 1n)) || al_bool((op === 3n)));
  })())) {
    return true;
  } else {
    return xaBeX64ShMovesReadRegP(tail(moves));
  }
}

/**
 * True when the straight-line code from index `i` back toward the block start definitely writes register `r` (a
 * plain move, load, lea, cmov or ALU write) or calls out before reaching any `(141 f)` that could complete a `sete`
 * idiom for flag `f`: alien-ir-verify kills an implication `(f . w)` on every write of `f` or `w` and on every call,
 * so with `r` = `f`, or `r` = a would-be witness `w`, no implied proof through it reaches the following `test f, f`.
 * A label, a transfer or `(141 f)` ends the scan with nil (an implication may reach the test).
 */
export function xaBeX64ShRegKilledP(iv: unknown, i: unknown, r: unknown, f: unknown): unknown {
  if ((i < 0n)) {
    return null;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = head(ins);
    if (((op === 0n) ||
      (op === 5n) ||
      (op === 6n) ||
      (op === 7n) ||
      (op === 8n) ||
      (op === 21n) ||
      (op === 60n))) {
      return null;
    } else if ((op === 141n)) {
      if ((nth(1n, ins) === f)) {
        return null;
      } else {
        return xaBeX64ShRegKilledP(iv, al_wrap((i - 1n)), r, f);
      }
    } else if (((op === 9n) || (op === 59n))) {
      return true;
    } else if (((op === 76n) && (nth(2n, ins) === r))) {
      return true;
    } else if ((((op === 1n) ||
        (op === 2n) ||
        (op === 4n) ||
        (op === 14n) ||
        (op === 11n) ||
        (op === 12n) ||
        (op === 23n) ||
        (op === 24n) ||
        (op === 25n) ||
        (op === 26n) ||
        (op === 27n) ||
        (op === 31n) ||
        (op === 32n) ||
        (op === 33n) ||
        (op === 34n) ||
        (op === 35n) ||
        (op === 36n) ||
        (op === 37n)) &&
      (nth(1n, ins) === r))) {
      return true;
    } else {
      return xaBeX64ShRegKilledP(iv, al_wrap((i - 1n)), r, f);
    }
  }
}

/**
 * True when every register a `mov-rr` / `mov-mr` in `moves` reads is killed before the flag test at `fi`
 * (xa-be-x64-sh-reg-killed-p), so none of them can be the witness of an implied proof on flag `f`.
 */
export function xaBeX64ShSrcsKilledP(moves: unknown, iv: unknown, fi: unknown, f: unknown): unknown {
  if ((moves === null)) {
    return true;
  } else if (al_truthy((() => {
    const ins = head(moves);
    const op = head(ins);
    return (
      (al_bool((op === 1n)) || al_bool((op === 3n))) &&
      al_bool((!(al_truthy(xaBeX64ShRegKilledP(iv, al_wrap((fi - 1n)), ((op === 1n) ? nth(2n, ins) : nth(3n, ins)), f)))))
    );
  })())) {
    return null;
  } else {
    return xaBeX64ShSrcsKilledP(tail(moves), iv, fi, f);
  }
}

/**
 * True when inserting `moves` before flag setter `iv[fi]` would split a multi-instruction fixnum guard (`or + test 7`,
 * `mov-rm + test 7`, `and 7 + test/cmp 0`), move a register store above a fixnum-proving `test r, 7`, or move a
 * register copy/store above the `test f, f; jne` of a function holding the `sete` idiom when an implied fixnum proof
 * may reach it through a register the move reads: only the `ne` edge carries one (alien-ir-verify
 * xav-impl-guard-edge; `je` is never a hot arm of `test f, f`), and none survives an in-block write of `f` or of the
 * witness (xa-be-x64-sh-reg-killed-p).
 */
export function xaBeX64ShGuardHazardP(iv: unknown, fi: unknown, moves: unknown, hasSeteP: unknown): unknown {
  const fs = al_vec_ref(iv, fi);
  const op = head(fs);
  const prev = ((fi > 0n) ? al_vec_ref(iv, al_wrap((fi - 1n))) : null);
  const pop = ((prev === null) ? -1n : head(prev));
  if (((op === 13n) && al_equal(nth(2n, fs), 7n))) {
    return (
      ((pop === 25n) && (nth(1n, prev) === nth(1n, fs)))
        ? true
        : (
          ((pop === 2n) && (nth(1n, prev) === nth(1n, fs)) && (nth(2n, prev) === 5n))
            ? true
            : xaBeX64ShMovesRegStoreP(moves)
        )
    );
  } else if ((((op === 28n) && (nth(1n, fs) === nth(2n, fs))) || ((op === 10n) && al_equal(nth(2n, fs), 0n)))) {
    return (
      ((pop === 31n) && (nth(1n, prev) === nth(1n, fs)) && al_equal(nth(2n, prev), 7n))
        ? true
        : (
          al_truthy(hasSeteP)
            ? (
              (op === 28n)
                ? (
                  al_equal(nth(1n, al_vec_ref(iv, al_wrap((fi + 1n)))), "ne")
                    ? (
                      al_truthy(xaBeX64ShMovesReadRegP(moves))
                        ? (
                          al_bool((!(al_truthy(xaBeX64ShRegKilledP(iv, al_wrap((fi - 1n)), nth(1n, fs), nth(1n, fs)))))) &&
                          al_bool((!(al_truthy(xaBeX64ShSrcsKilledP(moves, iv, fi, nth(1n, fs))))))
                        )
                        : null
                    )
                    : null
                )
                : null
            )
            : null
        )
    );
  } else {
    return null;
  }
}

/** Index of the first local label after the entry label (the end of the straight-line entry prefix), or `n`. */
export function xaBeX64ShFirstLbl(iv: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return n;
  } else if (((head(al_vec_ref(iv, i)) === 0n) &&
    al_truthy(xaBeX64PeepLocalLblP(nth(1n, al_vec_ref(iv, i)))))) {
    return i;
  } else {
    return xaBeX64ShFirstLbl(iv, al_wrap((i + 1n)), n);
  }
}

/**
 * Collect rewrites `(list flag-idx jcc-idx moves lt)` for every `cmp/test; (5 cc Ls)` past the entry prefix whose
 * stub moves leave the flag setter's inputs intact, preserve fixnum-guard R1 patterns, and are dead on fall-through.
 * A candidate touching a location an earlier accepted candidate touches is skipped, so rewrites stay independent.
 */
export function xaBeX64ShCollect(iv: unknown, i: unknown, n: unknown, lblPos: unknown, callArityM: unknown, safeMin: unknown, gcLo: unknown, hasSeteP: unknown, touched: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    const ins = al_vec_ref(iv, i);
    if (((head(ins) === 5n) && al_truthy(xaBeX64PeepLocalLblP(nth(2n, ins))))) {
      const fs = al_vec_ref(iv, al_wrap((i - 1n)));
      const fm = (al_truthy(xaBeX64ShHotArmP(fs, nth(1n, ins))) ? xaBeX64ShFlagSrcMask(fs) : -1n);
      const si = ((fm < 0n) ? null : (lblPos.get(nth(2n, ins)) ?? null));
      const sb = ((si === null) ? null : xaBeX64ShStub(iv, al_wrap((si + 1n)), n, 0n, null));
      const ks = ((sb === null) ? null : xaBeX64ShLocs(head(sb), null));
      if (((!(sb === null)) &&
        (!(al_equal(tail(sb), nth(2n, ins)))) &&
        (!((lblPos.get(tail(sb)) ?? null) === null)) &&
        ((fm & xaBeX64ShMovesWmask(head(sb), 0n)) === 0n) &&
        al_truthy(xaBeX64ShMovesSafeP(head(sb), safeMin)) &&
        (!(al_truthy(xaBeX64ShGuardHazardP(iv, al_wrap((i - 1n)), head(sb), hasSeteP)))) &&
        (!(al_truthy(xaAirSroaAnyInP(ks, touched)))) &&
        al_truthy(xaBeX64ShMovesDeadP(head(sb), iv, n, lblPos, al_wrap((i + 1n)), callArityM, gcLo)))) {
        return xaBeX64ShCollect(iv, al_wrap((i + 1n)), n, lblPos, callArityM, safeMin, gcLo, hasSeteP, xaObjX64StrSet(ks, touched), cons([al_wrap((i - 1n)), i, head(sb), tail(sb)], acc));
      } else {
        return xaBeX64ShCollect(iv, al_wrap((i + 1n)), n, lblPos, callArityM, safeMin, gcLo, hasSeteP, touched, acc);
      }
    } else {
      return xaBeX64ShCollect(iv, al_wrap((i + 1n)), n, lblPos, callArityM, safeMin, gcLo, hasSeteP, touched, acc);
    }
  }
}

/** Rebuild the IR inserting each candidate's moves before its flag setter (`ins-m`) and retargeting its branch (`tgt-m`). */
export function xaBeX64ShApply(iv: unknown, i: unknown, n: unknown, insM: unknown, tgtM: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    const ins = al_vec_ref(iv, i);
    const pre = (insM.get(i) ?? null);
    const acc1 = ((pre === null) ? acc : xaRevPrepend(pre, acc));
    const nt = (tgtM.get(i) ?? null);
    return xaBeX64ShApply(iv, al_wrap((i + 1n)), n, insM, tgtM, cons(((nt === null) ? ins : [5n, nth(1n, ins), nt]), acc1));
  }
}

/** Index candidate rewrites as `(cons flag-idx -> moves, jcc-idx -> lt)` maps. */
export function xaBeX64ShMaps(cands: unknown, insM: unknown, tgtM: unknown): unknown {
  if ((cands === null)) {
    return cons(insM, tgtM);
  } else {
    const c = head(cands);
    return xaBeX64ShMaps(tail(cands), mapPut(insM, nth(0n, c), nth(2n, c)), mapPut(tgtM, nth(1n, c), nth(3n, c)));
  }
}

/** True when every slot destination among `moves` lies at or above `safe-min` (slots below it may be aliased). */
export function xaBeX64ShMovesSafeP(moves: unknown, safeMin: unknown): unknown {
  if ((moves === null)) {
    return true;
  } else if (al_truthy((() => {
    const mi = xaBeX64ShMovInfo(head(moves));
    return (al_eq(head(mi), sym("slot")) && al_bool((nth(1n, mi) < safeMin)));
  })())) {
    return null;
  } else {
    return xaBeX64ShMovesSafeP(tail(moves), safeMin);
  }
}

/** True when the stub starting after a label at `xs` is 1..2 hoistable moves then a jump to a local label. */
export function xaBeX64ShStubListP(xs: unknown, k: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if ((head(head(xs)) === 7n)) {
    return ((k > 0n) ? xaBeX64PeepLocalLblP(nth(1n, head(xs))) : null);
  } else if ((k >= 2n)) {
    return null;
  } else if ((xaBeX64ShMovInfo(head(xs)) === null)) {
    return null;
  } else {
    return xaBeX64ShStubListP(tail(xs), al_wrap((k + 1n)));
  }
}

/**
 * Branch-site edge-stub hoisting over one function's IR; declined when the frame pointer escapes (`l.fp.get`), when
 * the function exits an arena or installs a catch handler, and for slot stores below `safe-min` (alloca region).
 */
export function xaBeX64StubHoist(ir: unknown, hasFpGetP: unknown, callArityM: unknown, safeMin: unknown): unknown {
  if (((ir === null) || al_truthy(hasFpGetP))) {
    return ir;
  } else {
    const pf = xaBeX64SteadyPrescan(ir, null, null, null, 0n);
    if ((((pf & 1n) === 1n) && ((pf & 4n) === 0n))) {
      return xaBeX64StubHoistRun(ir, callArityM, safeMin);
    } else {
      return ir;
    }
  }
}

/**
 * Stub-hoisting machinery for a function whose prechecks passed: label map, candidate collection, rewrite and
 * join-reload forwarding.
 */
export function xaBeX64StubHoistRun(ir: unknown, callArityM: unknown, safeMin: unknown): unknown {
  if ((ir === null)) {
    return ir;
  } else {
    const iv = xaAirListToVec(ir);
    const n = al_len(iv);
    const body0 = xaBeX64GsSkipLbls(iv, 0n, n);
    const lblPos = xaBeX64ShBodyLblPos(iv, body0, n, new Map());
    const start = xaBeX64ShFirstLbl(iv, 1n, n);
    const cands = (
      (start >= n)
        ? null
        : xaBeX64ShCollect(iv, al_wrap((start + 1n)), n, lblPos, callArityM, safeMin, xaBeX64ShGcLo(iv, n), xaBeX64ShHasSeteP(iv, body0, n), new Map(), null)
    );
    if ((cands === null)) {
      return ir;
    } else {
      const ms = xaBeX64ShMaps(cands, new Map(), new Map());
      return xaBeX64JoinReloadFwd(xaBeX64ShApply(iv, 0n, n, head(ms), tail(ms), null));
    }
  }
}

/**
 * The register `r` with `[rbp + off] == r` guaranteed on the edge leaving index `j` (a store at `j`, or a store at
 * `j - 1` followed by a register-only cmp/test at `j`), or nil.
 */
export function xaBeX64JrfFact(iv: unknown, j: unknown, off: unknown): unknown {
  if ((j < 0n)) {
    return null;
  } else {
    const ins = al_vec_ref(iv, j);
    if (((head(ins) === 3n) && (nth(1n, ins) === 5n) && (nth(2n, ins) === off))) {
      return nth(3n, ins);
    } else if (((xaBeX64ShFlagSrcMask(ins) >= 0n) && (j > 0n))) {
      const p = al_vec_ref(iv, al_wrap((j - 1n)));
      if (((head(p) === 3n) && (nth(1n, p) === 5n) && (nth(2n, p) === off))) {
        return nth(3n, p);
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/**
 * Collect, per local label, the list of predecessor facts for jumps (`r`, or 'bad), and mark labels whose address
 * escapes (RIP-relative use or data reference) as 'bad.
 */
// local
/** @unique m: !map */
function xaBeX64JrfPreds(iv: unknown, i: unknown, n: unknown, lblPos: unknown, m: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((i >= n)) {
    return m;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = head(ins);
    const l = (((op === 5n) || (op === 6n) || (op === 15n) || (op === 16n)) ? nth(2n, ins) : (((op === 7n) || (op === 8n) || (op === 17n) || (op === 47n)) ? nth(1n, ins) : null));
    if (((l === null) || (!lblPos.has(l)))) {
      return xaBeX64JrfPreds(iv, al_wrap((i + 1n)), n, lblPos, m);
    } else {
      const tgt = (lblPos.get(l) ?? null);
      const first = xaBeX64GsSkipLbls(iv, tgt, n);
      const ld = ((first < n) ? al_vec_ref(iv, first) : null);
      const off = ((pairp(ld) && (head(ld) === 2n) && (nth(2n, ld) === 5n)) ? nth(3n, ld) : null);
      const f = ((off === null) ? sym("bad") : (((op === 5n) || (op === 6n) || (op === 7n) || (op === 8n)) ? xaBeX64JrfFact(iv, al_wrap((i - 1n)), off) : sym("bad")));
      const old = (m.get(l) ?? null);
      return xaBeX64JrfPreds(iv, al_wrap((i + 1n)), n, lblPos, mapPut(m, l, cons(((f === null) ? sym("bad") : f), ((old === null) ? null : old))));
    }
  }
}

/** True when every element of `fs` is the register `r`. */
export function xaBeX64JrfAllP(fs: unknown, r: unknown): unknown {
  if ((fs === null)) {
    return true;
  } else if (al_equal(head(fs), r)) {
    return xaBeX64JrfAllP(tail(fs), r);
  } else {
    return null;
  }
}

/**
 * Rewrite pass: for each label run starting a reload `(2 d 5 off)`, forward the agreed register when the fall-through
 * predecessor (if any) and every jump predecessor store the same register to the slot.
 */
export function xaBeX64JrfRw(iv: unknown, i: unknown, n: unknown, pm: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    const ins = al_vec_ref(iv, i);
    if (((head(ins) === 2n) &&
      (nth(2n, ins) === 5n) &&
      (i > 0n) &&
      (head(al_vec_ref(iv, al_wrap((i - 1n)))) === 0n))) {
      const ls = xaBeX64JrfRunLbls(iv, al_wrap((i - 1n)), null);
      const lstart = al_wrap((i - xaListLen(ls)));
      const prev = ((lstart > 0n) ? al_vec_ref(iv, al_wrap((lstart - 1n))) : null);
      const falls = (pairp(prev) && al_bool((!al_truthy(xaBeX64JrfTermP(prev)))));
      const ff = (al_truthy(falls) ? xaBeX64JrfFact(iv, al_wrap((lstart - 1n)), nth(3n, ins)) : null);
      const jf = xaBeX64JrfLabelFacts(ls, pm, null);
      const r = (al_eq(jf, sym("bad")) ? null : (al_truthy(falls) ? ff : (pairp(jf) ? head(jf) : null)));
      if (((!(r === null)) &&
        (!(al_eq(jf, sym("bad")))) &&
        al_truthy(xaBeX64JrfAllP(jf, r)) &&
        (!(r === 4n)) &&
        (!(r === 5n)) &&
        (!(r === 11n)))) {
        return xaBeX64JrfRw(iv, al_wrap((i + 1n)), n, pm, ((r === nth(1n, ins)) ? acc : cons([1n, nth(1n, ins), r], acc)));
      } else {
        return xaBeX64JrfRw(iv, al_wrap((i + 1n)), n, pm, cons(ins, acc));
      }
    } else {
      return xaBeX64JrfRw(iv, al_wrap((i + 1n)), n, pm, cons(ins, acc));
    }
  }
}

/** Labels of the run of consecutive label instructions ending at index `j` (scanning backwards). */
export function xaBeX64JrfRunLbls(iv: unknown, j: unknown, acc: unknown): unknown {
  if (((j >= 0n) && (head(al_vec_ref(iv, j)) === 0n))) {
    return xaBeX64JrfRunLbls(iv, al_wrap((j - 1n)), cons(nth(1n, al_vec_ref(iv, j)), acc));
  } else {
    return acc;
  }
}

/**
 * True when `ins` never falls through (unconditional jump, return or indirect jump). A `pause` is treated as
 * falling through, which only forgoes forwarding after an unreachable trap tail.
 */
export function xaBeX64JrfTermP(ins: unknown): unknown {
  switch (head(ins)) {
    case 7n:
    case 8n:
    case 21n:
    case 60n:
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** Concatenate the jump-predecessor facts of labels `ls`; 'bad when any label is non-local or has a bad fact. */
export function xaBeX64JrfLabelFacts(ls: unknown, pm: unknown, acc: unknown): unknown {
  if ((ls === null)) {
    return acc;
  } else if ((!al_truthy(xaBeX64PeepLocalLblP(head(ls))))) {
    return sym("bad");
  } else {
    const fs = (pm.get(head(ls)) ?? null);
    if (al_truthy(xaBeX64JrfAnyBadP(fs))) {
      return sym("bad");
    } else {
      return xaBeX64JrfLabelFacts(tail(ls), pm, xaAppendFast(fs, acc));
    }
  }
}

/** True when the fact list `fs` contains 'bad. */
export function xaBeX64JrfAnyBadP(fs: unknown): unknown {
  if ((fs === null)) {
    return null;
  } else if (al_eq(head(fs), sym("bad"))) {
    return true;
  } else {
    return xaBeX64JrfAnyBadP(tail(fs));
  }
}

/** Join-reload forwarding over a function's IR. */
export function xaBeX64JoinReloadFwd(ir: unknown): unknown {
  const iv = xaAirListToVec(ir);
  const n = al_len(iv);
  const lblPos = xaBeX64ShLblPos(iv, 0n, n, new Map());
  const pm = xaBeX64JrfPreds(iv, 0n, n, lblPos, new Map());
  return xaBeX64JrfRw(iv, 0n, n, pm, null);
}

/** True when `ins` is the 3-field instruction `(op a b)` over fixnum operands (no generic list equality). */
export function xaBeX64RtcIns3P(ins: unknown, op: unknown, a: unknown, b: unknown): unknown {
  return (
    al_bool((head(ins) === op)) &&
    (al_bool((nth(1n, ins) === a)) && al_bool((nth(2n, ins) === b)))
  );
}

/** True for the MV-marker clear `mov qword gs:[224], 0`. */
export function xaBeX64RtcMvClearP(ins: unknown): unknown {
  return (
    al_bool((head(ins) === 150n)) &&
    (al_bool((nth(1n, ins) === 224n)) && al_equal(nth(2n, ins), 0n))
  );
}

/**
 * Return the epilogue instructions starting `xs` (callee-saved restores from rbp slots, `mov rsp, rbp; pop rbp`)
 * when they end in `ret`, as `(cons epi-list rest-after-ret)`, else nil.
 */
export function xaBeX64RtcEpi(xs: unknown, k: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (((k < 5n) &&
    (head(head(xs)) === 2n) &&
    (nth(2n, head(xs)) === 5n) &&
    (nth(3n, head(xs)) < 0n) &&
    al_truthy((() => {
      const r = nth(1n, head(xs));
      return (
        al_bool((r === 3n)) ||
        (
          al_bool((r === 12n)) ||
          (al_bool((r === 13n)) || (al_bool((r === 14n)) || al_bool((r === 15n))))
        )
      );
    })()))) {
    return xaBeX64RtcEpi(tail(xs), al_wrap((k + 1n)), cons(head(xs), acc));
  } else if ((al_truthy(xaBeX64RtcIns3P(head(xs), 1n, 4n, 5n)) &&
    pairp(tail(xs)) &&
    (head(nth(1n, xs)) === 19n) &&
    (nth(1n, nth(1n, xs)) === 5n) &&
    pairp(tail(tail(xs))) &&
    (head(nth(2n, xs)) === 21n))) {
    return cons(reverse(cons([19n, 5n], cons([1n, 4n, 5n], acc))), tail(tail(tail(xs))));
  } else {
    return null;
  }
}

/**
 * One combined list scan deciding the steady-state peephole passes for a function, returned as a bit mask:
 * 1 a stub-hoisting candidate (a predicted-taken `cmp/test; jcc` targets a hoistable stub), 2 a convertible runtime
 * call-then-return, 4 an arena call or catch-frame push (stub hoisting declined), 8 a frame-address escape (rbp-based
 * `lea`) or catch-frame push (tail-call conversion declined).
 */
export function xaBeX64SteadyPrescan(xs: unknown, prev: unknown, stubs: unknown, jccs: unknown, flags: unknown): unknown {
  if ((xs === null)) {
    if ((pairp(jccs) &&
      pairp(stubs) &&
      al_truthy(xaAirSroaAnyInP(jccs, xaObjX64StrSet(stubs, new Map()))))) {
      return (flags | 1n);
    } else {
      return flags;
    }
  } else {
    const ins = head(xs);
    const op = head(ins);
    if ((op === 0n)) {
      return xaBeX64SteadyPrescan(tail(xs), ins, (
        (al_truthy(xaBeX64PeepLocalLblP(nth(1n, ins))) && al_truthy(xaBeX64ShStubListP(tail(xs), 0n)))
          ? cons(nth(1n, ins), stubs)
          : stubs
      ), jccs, flags);
    } else if ((op === 5n)) {
      return xaBeX64SteadyPrescan(tail(xs), ins, stubs, (
        (pairp(prev) &&
          (xaBeX64ShFlagSrcMask(prev) >= 0n) &&
          al_truthy(xaBeX64PeepLocalLblP(nth(2n, ins))) &&
          al_truthy(xaBeX64ShHotArmP(prev, nth(1n, ins))))
          ? cons(nth(2n, ins), jccs)
          : jccs
      ), flags);
    } else if ((op === 9n)) {
      const tgt = nth(1n, ins);
      const f1 = (((!stringp(tgt)) || (!(stringFind(tgt, "arena", 0n) < 0n))) ? (flags | 4n) : flags);
      const f2 = (
        (((f1 & 2n) === 0n) &&
          al_truthy(xaBeX64TcoRtOkP(tgt)) &&
          (!(xaBeX64RtcEpi(((pairp(tail(xs)) && al_truthy(xaBeX64RtcMvClearP(nth(1n, xs)))) ? tail(tail(xs)) : tail(xs)), 0n, null) === null)))
          ? (f1 | 2n)
          : f1
      );
      return xaBeX64SteadyPrescan(tail(xs), ins, stubs, jccs, f2);
    } else if (((op === 71n) && (nth(1n, ins) === 208n))) {
      return xaBeX64SteadyPrescan(tail(xs), ins, stubs, jccs, (flags | 12n));
    } else if (al_truthy(xaBeX64ShRbpEscapeP(ins))) {
      return xaBeX64SteadyPrescan(tail(xs), ins, stubs, jccs, (flags | 12n));
    } else {
      return xaBeX64SteadyPrescan(tail(xs), ins, stubs, jccs, flags);
    }
  }
}

/**
 * True when `ins` lets the frame address escape: an rbp-based `lea` (base or SIB index), a register copy of rbp other
 * than the teardown `mov rsp, rbp`, or rbp stored to memory or thread context.
 */
export function xaBeX64ShRbpEscapeP(ins: unknown): unknown {
  switch (head(ins)) {
    case 14n:
    {
      return al_bool((nth(2n, ins) === 5n));
    }
    case 148n:
    {
      return (al_bool((nth(2n, ins) === 5n)) || al_bool((nth(3n, ins) === 5n)));
    }
    case 1n:
    {
      return (al_bool((nth(2n, ins) === 5n)) && al_bool((!(nth(1n, ins) === 4n))));
    }
    case 3n:
    case 39n:
    case 41n:
    case 43n:
    case 45n:
    case 188n:
    case 190n:
    case 248n:
    case 72n:
    case 73n:
    case 74n:
    case 76n:
    case 136n:
    case 144n:
    case 145n:
    {
      return al_bool((nth(3n, ins) === 5n));
    }
    case 17n:
    case 56n:
    case 71n:
    case 79n:
    {
      return al_bool((nth(2n, ins) === 5n));
    }
    default:
    {
      return null;
    }
  }
}

/**
 * Run the steady-state peephole passes a prescan mask selected: stub hoisting (with join-reload forwarding), then
 * the runtime tail-call conversion. Declined wholesale when the frame pointer escapes (`l.fp.get`) and in sandbox or
 * module-less builds.
 */
export function xaBeX64SteadyPeep(ir: unknown, fr: unknown, hasFpGetP: unknown, callArityM: unknown, safeMin: unknown, cmodOut: unknown): unknown {
  if (((ir === null) ||
    al_truthy(hasFpGetP) ||
    (cmodOut === null) ||
    al_truthy(xaCmodSandboxP(cmodOut)))) {
    return ir;
  } else {
    const pf = xaBeX64SteadyPrescan(ir, null, null, null, 0n);
    const ir1 = ((((pf & 1n) === 1n) && ((pf & 4n) === 0n)) ? xaBeX64StubHoistRun(ir, callArityM, safeMin) : ir);
    if ((((pf & 2n) === 2n) &&
      ((pf & 8n) === 0n) &&
      (!(xaBeX64FrAllocaBase(fr) < 0n)) &&
      al_truthy(xaBeX64RtTailcallAnyP(ir1)))) {
      return xaBeX64RtTailcall(ir1, null);
    } else {
      return ir1;
    }
  }
}

/**
 * Runtime helpers `xa-be-x64-rt-tailcall` may tail-jump to: single-value allocators whose only failure, out of
 * memory, is a fatal exit (shared with AArch64 TCO). Raising helpers (`rt_b_vec_ref`, `rt_add2`, ...)
 * stay calls so runtime backtraces preserve the calling frame.
 */
export function xaBeX64TcoRtOkP(lbl: unknown): unknown {
  return (
    stringp(lbl) &&
    (al_equal(lbl, "rt_alloc") || (al_equal(lbl, "rt_alloc_slow") || al_equal(lbl, "rt_b_cons")))
  );
}

/**
 * True when `xa-be-x64-rt-tailcall` would rewrite some call of `xs` (its first rewrite site is the first position
 * passing the same test), so a list without one is kept as is.
 */
export function xaBeX64RtTailcallAnyP(xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_truthy((() => {
    const ins = head(xs);
    return (
      (head(ins) === 9n)
        ? (
          al_truthy(xaBeX64TcoRtOkP(nth(1n, ins)))
            ? (() => {
              const r1 = ((pairp(tail(xs)) && al_truthy(xaBeX64RtcMvClearP(nth(1n, xs)))) ? tail(tail(xs)) : tail(xs));
              return al_bool((!(xaBeX64RtcEpi(r1, 0n, null) === null)));
            })()
            : null
        )
        : null
    );
  })())) {
    return true;
  } else {
    return xaBeX64RtTailcallAnyP(tail(xs));
  }
}

/** Rewrite every eligible runtime call-then-return into a tail jump. */
export function xaBeX64RtTailcall(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    if (((head(ins) === 9n) && al_truthy(xaBeX64TcoRtOkP(nth(1n, ins))))) {
      const r1 = ((pairp(tail(xs)) && al_truthy(xaBeX64RtcMvClearP(nth(1n, xs)))) ? tail(tail(xs)) : tail(xs));
      const ep = xaBeX64RtcEpi(r1, 0n, null);
      if ((ep === null)) {
        return xaBeX64RtTailcall(tail(xs), cons(ins, acc));
      } else {
        return xaBeX64RtTailcall(tail(ep), cons([7n, nth(1n, ins)], xaRevPrepend(head(ep), acc)));
      }
    } else {
      return xaBeX64RtTailcall(tail(xs), cons(ins, acc));
    }
  }
}

/**
 * True when `ins` may grow the stack: a call, push, push-imm, `sub rsp`, `add rsp` with a negative or unknown
 * immediate, or any other instruction writing rsp (fail closed).
 */
export function xaBeX64GsGrowP(ins: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case 9n:
    case 59n:
    case 18n:
    case 20n:
    {
      return true;
    }
    case 12n:
    {
      return al_bool((nth(1n, ins) === 4n));
    }
    case 11n:
    {
      return (al_bool((nth(1n, ins) === 4n)) && al_bool((!(numberp(nth(2n, ins)) && (nth(2n, ins) >= 0n)))));
    }
    case 72n:
    case 73n:
    {
      return al_bool((nth(3n, ins) === 4n));
    }
    case 76n:
    case 140n:
    case 145n:
    {
      return al_bool((nth(2n, ins) === 4n));
    }
    case 1n:
    case 2n:
    case 4n:
    case 14n:
    case 15n:
    case 16n:
    case 19n:
    case 23n:
    case 24n:
    case 25n:
    case 26n:
    case 27n:
    case 29n:
    case 30n:
    case 31n:
    case 32n:
    case 33n:
    case 34n:
    case 35n:
    case 36n:
    case 37n:
    case 38n:
    case 40n:
    case 42n:
    case 44n:
    case 187n:
    case 245n:
    case 246n:
    case 247n:
    case 56n:
    case 57n:
    case 58n:
    case 61n:
    case 62n:
    case 67n:
    case 69n:
    case 70n:
    case 77n:
    case 78n:
    case 189n:
    case 80n:
    case 84n:
    case 93n:
    case 120n:
    case 132n:
    case 135n:
    case 137n:
    case 183n:
    case 138n:
    case 207n:
    case 139n:
    case 141n:
    case 143n:
    case 148n:
    case 163n:
    case 177n:
    case 260n:
    case 261n:
    case 266n:
    case 271n:
    case 272n:
    {
      return al_bool((nth(1n, ins) === 4n));
    }
    default:
    {
      return null;
    }
  }
}

/**
 * Worklist walk over instruction indices reachable from the entry without crossing a frame push `(18 5)`: true when
 * none of them grows the stack and every transfer is understood (body labels, external error/tail exits, returns).
 */
// local
/** @unique seen: !map */
function xaBeX64GsReachOkP(iv: unknown, n: unknown, lblPos: unknown, wl: unknown, seen: ReadonlyMap<unknown, unknown>, budget: unknown): unknown {
  if ((wl === null)) {
    return true;
  } else if (seen.has(head(wl))) {
    return xaBeX64GsReachOkP(iv, n, lblPos, tail(wl), seen, budget);
  } else {
    return xaBeX64GsReachWalk(iv, n, lblPos, xaBeX64ShPathBody(iv, n, head(wl)), tail(wl), mapPut(seen, head(wl), true), budget);
  }
}

/** Straight-line part of `xa-be-x64-gs-reach-ok-p` from index `i`; a label already covered ends the path. */
// local
/** @unique seen: !map */
function xaBeX64GsReachWalk(iv: unknown, n: unknown, lblPos: unknown, i: unknown, wl: unknown, seen: ReadonlyMap<unknown, unknown>, budget: unknown): unknown {
  if (((budget <= 0n) || (i >= n))) {
    return null;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = head(ins);
    const b1 = al_wrap((budget - 1n));
    if ((op === 0n)) {
      if (seen.has(i)) {
        return xaBeX64GsReachOkP(iv, n, lblPos, wl, seen, b1);
      } else {
        return xaBeX64GsReachWalk(iv, n, lblPos, al_wrap((i + 1n)), wl, mapPut(seen, i, true), b1);
      }
    } else if (al_truthy(xaBeX64GsPushRbpP(ins))) {
      return xaBeX64GsReachOkP(iv, n, lblPos, wl, seen, b1);
    } else if (al_truthy(xaBeX64GsGrowP(ins))) {
      return null;
    } else if (((op === 5n) || (op === 6n))) {
      const tgt = nth(2n, ins);
      const ti = (lblPos.get(tgt) ?? null);
      if ((!(ti === null))) {
        return xaBeX64GsReachWalk(iv, n, lblPos, al_wrap((i + 1n)), cons(ti, wl), seen, b1);
      } else if (al_truthy(xaBeX64PeepLocalLblP(tgt))) {
        return null;
      } else {
        return xaBeX64GsReachWalk(iv, n, lblPos, al_wrap((i + 1n)), wl, seen, b1);
      }
    } else if (((op === 7n) || (op === 8n))) {
      const tgt = nth(1n, ins);
      const ti = (lblPos.get(tgt) ?? null);
      if ((!(ti === null))) {
        return xaBeX64GsReachOkP(iv, n, lblPos, cons(ti, wl), seen, b1);
      } else if (al_truthy(xaBeX64PeepLocalLblP(tgt))) {
        return null;
      } else {
        return xaBeX64GsReachOkP(iv, n, lblPos, wl, seen, b1);
      }
    } else if (((op === 21n) || ((op === 75n) && al_truthy(xaBeX64ShPauseExitP(iv, i))))) {
      return xaBeX64GsReachOkP(iv, n, lblPos, wl, seen, b1);
    } else if ((op === 60n)) {
      return null;
    } else {
      return xaBeX64GsReachWalk(iv, n, lblPos, al_wrap((i + 1n)), wl, seen, b1);
    }
  }
}

/**
 * Collect the indices of every frame push `(18 5)` in `iv`, requiring each to be followed by `mov rbp, rsp`;
 * returns -1 on a malformed frame push.
 */
export function xaBeX64GsPushes(iv: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else if (al_truthy(xaBeX64GsPushRbpP(al_vec_ref(iv, i)))) {
    if (((al_wrap((i + 1n)) < n) &&
      al_truthy(xaBeX64RtcIns3P(al_vec_ref(iv, al_wrap((i + 1n))), 1n, 5n, 4n)))) {
      return xaBeX64GsPushes(iv, al_wrap((i + 1n)), n, cons(i, acc));
    } else {
      return -1n;
    }
  } else {
    return xaBeX64GsPushes(iv, al_wrap((i + 1n)), n, acc);
  }
}

/**
 * True when the flags register is dead at index `i`: every forward path rewrites RFLAGS before a conditional
 * branch, cmov, setcc or carry use reads them (bounded; unknown transfers fail closed).
 */
// local
/** @unique seen: !map */
function xaBeX64GsFlagsDeadP(iv: unknown, n: unknown, lblPos: unknown, wl: unknown, seen: ReadonlyMap<unknown, unknown>, budget: unknown): unknown {
  if ((wl === null)) {
    return true;
  } else if (seen.has(head(wl))) {
    return xaBeX64GsFlagsDeadP(iv, n, lblPos, tail(wl), seen, budget);
  } else {
    return xaBeX64GsFlagsWalk(iv, n, lblPos, xaBeX64ShPathBody(iv, n, head(wl)), tail(wl), mapPut(seen, head(wl), true), budget);
  }
}

/** Straight-line part of `xa-be-x64-gs-flags-dead-p` from index `i`; a label already covered ends the path. */
// local
/** @unique seen: !map */
function xaBeX64GsFlagsWalk(iv: unknown, n: unknown, lblPos: unknown, i: unknown, wl: unknown, seen: ReadonlyMap<unknown, unknown>, budget: unknown): unknown {
  if (((budget <= 0n) || (i >= n))) {
    return null;
  } else {
    const ins = al_vec_ref(iv, i);
    const op = head(ins);
    const b1 = al_wrap((budget - 1n));
    if ((op === 0n)) {
      if (seen.has(i)) {
        return xaBeX64GsFlagsDeadP(iv, n, lblPos, wl, seen, b1);
      } else {
        return xaBeX64GsFlagsWalk(iv, n, lblPos, al_wrap((i + 1n)), wl, mapPut(seen, i, true), b1);
      }
    } else if (((op === 51n) || (op === 191n) || (op === 267n))) {
      return xaBeX64GsFlagsWalk(iv, n, lblPos, al_wrap((i + 1n)), wl, seen, b1);
    } else if (((op === 5n) || (op === 6n) || (op === 60n))) {
      return null;
    } else if (((op === 7n) || (op === 8n))) {
      const tgt = nth(1n, ins);
      const ti = (lblPos.get(tgt) ?? null);
      if ((!(ti === null))) {
        return xaBeX64GsFlagsDeadP(iv, n, lblPos, cons(ti, wl), seen, b1);
      } else if (al_truthy(xaBeX64PeepLocalLblP(tgt))) {
        return null;
      } else {
        return xaBeX64GsFlagsDeadP(iv, n, lblPos, wl, seen, b1);
      }
    } else if (((op === 21n) || ((op === 75n) && al_truthy(xaBeX64ShPauseExitP(iv, i))))) {
      return xaBeX64GsFlagsDeadP(iv, n, lblPos, wl, seen, b1);
    } else {
      const u = xaBeX64LvStep(ins, 0n, null, null, null, 61759n);
      const a = xaBeX64LvStep(ins, 131071n, null, null, null, 61759n);
      if ((!((u & 65536n) === 0n))) {
        return null;
      } else if (((a & 65536n) === 0n)) {
        return xaBeX64GsFlagsDeadP(iv, n, lblPos, wl, seen, b1);
      } else {
        return xaBeX64GsFlagsWalk(iv, n, lblPos, al_wrap((i + 1n)), wl, seen, b1);
      }
    }
  }
}

/** True when r11 and RFLAGS are dead at every frame-push index in `ps`. */
export function xaBeX64GsClobberOkP(ps: unknown, iv: unknown, n: unknown, lblPos: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else {
    const lc = xaBeX64GsLocalClobber(iv, head(ps), n, null, null, 24n);
    if (al_eq(lc, sym("live"))) {
      return null;
    } else if (((!(al_eq(lc, sym("dead")))) &&
      (!(al_truthy(xaBeX64ShDeadP(iv, n, lblPos, sym("reg"), 11n, null, [head(ps)], new Map(), 512n)))))) {
      return null;
    } else if (((!(al_eq(lc, sym("dead")))) &&
      (!(al_truthy(xaBeX64GsFlagsDeadP(iv, n, lblPos, [head(ps)], new Map(), 512n)))))) {
      return null;
    } else {
      return xaBeX64GsClobberOkP(tail(ps), iv, n, lblPos);
    }
  }
}

/**
 * Straight-line r11/RFLAGS check from frame push index `i`: 'dead once both are written before any read, 'live on a
 * read first, 'unknown at control flow, a label or after `k` instructions (the caller then runs the CFG walks).
 */
export function xaBeX64GsLocalClobber(iv: unknown, i: unknown, n: unknown, r11Done: unknown, flDone: unknown, k: unknown): unknown {
  if (((i >= n) || (k <= 0n))) {
    return sym("unknown");
  } else {
    const ins = al_vec_ref(iv, i);
    const op = head(ins);
    if (al_truthy((() => {
      switch (op) {
        case 0n:
        case 5n:
        case 6n:
        case 7n:
        case 8n:
        case 21n:
        case 51n:
        case 191n:
        case 267n:
        case 60n:
        case 75n:
        {
          return true;
        }
        default:
        {
          return null;
        }
      }
    })())) {
      return sym("unknown");
    } else {
      const u = xaBeX64LvStep(ins, 0n, null, null, null, 61759n);
      const a = xaBeX64LvStep(ins, 131071n, null, null, null, 61759n);
      if (((!al_truthy(r11Done)) && (!((u & 2048n) === 0n)))) {
        return sym("live");
      } else if (((!al_truthy(flDone)) && (!((u & 65536n) === 0n)))) {
        return sym("live");
      } else {
        const r1 = (al_truthy(r11Done) ? r11Done : al_bool(((a & 2048n) === 0n)));
        const f1 = (al_truthy(flDone) ? flDone : al_bool(((a & 65536n) === 0n)));
        if ((al_truthy(r1) && al_truthy(f1))) {
          return sym("dead");
        } else {
          return xaBeX64GsLocalClobber(iv, al_wrap((i + 1n)), n, r1, f1, al_wrap((k - 1n)));
        }
      }
    }
  }
}

/** Rebuild `iv` from index `i` (dropping the entry guard at `g0 .. g0 + 2`) with the fast guard before each frame push. */
export function xaBeX64GsRebuild(iv: unknown, i: unknown, n: unknown, g0: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return reverse(acc);
  } else if (((i >= g0) && (i < al_wrap((g0 + 3n))))) {
    return xaBeX64GsRebuild(iv, al_wrap((i + 1n)), n, g0, acc);
  } else if (al_truthy(xaBeX64GsPushRbpP(al_vec_ref(iv, i)))) {
    return xaBeX64GsRebuild(iv, al_wrap((i + 1n)), n, g0, cons(
      al_vec_ref(iv, i),
      cons([5n, "be", "rt_sb_stack_err"], cons([22n, 4n, 11n], cons([70n, 11n, 504n], acc)))
    ));
  } else {
    return xaBeX64GsRebuild(iv, al_wrap((i + 1n)), n, g0, cons(al_vec_ref(iv, i), acc));
  }
}

/**
 * Cheap list precheck for guard sinking: the entry labels are followed by the fast guard, something other than the
 * frame push comes next, and some frame push exists later.
 */
export function xaBeX64GsPrecheck(xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if ((head(head(xs)) === 0n)) {
    return xaBeX64GsPrecheck(tail(xs));
  } else {
    return (
      pairp(tail(xs))
        ? (
          pairp(tail(tail(xs)))
            ? (
              pairp(tail(tail(tail(xs))))
                ? (
                  al_truthy(xaBeX64GsFastGuardP(head(xs), nth(1n, xs), nth(2n, xs)))
                    ? (
                      (!(al_truthy(xaBeX64GsPushRbpP(nth(3n, xs)))))
                        ? xaBeX64GsHasPushP(tail(tail(tail(xs))))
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

/** True when `xs` contains a frame push `(18 5)`. */
export function xaBeX64GsHasPushP(xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_truthy(xaBeX64GsPushRbpP(head(xs)))) {
    return true;
  } else {
    return xaBeX64GsHasPushP(tail(xs));
  }
}

/** True for a frame push `push rbp` `(18 5)`. */
export function xaBeX64GsPushRbpP(ins: unknown): unknown {
  return (al_bool((head(ins) === 18n)) && al_bool((nth(1n, ins) === 5n)));
}

/** True when `a b c` are the 3-instruction fast stack guard `mov r11, gs:[504]; cmp rsp, r11; jbe rt_sb_stack_err`. */
export function xaBeX64GsFastGuardP(a: unknown, b: unknown, c: unknown): unknown {
  return (
    al_truthy(xaBeX64RtcIns3P(a, 70n, 11n, 504n))
      ? (
        al_truthy(xaBeX64RtcIns3P(b, 22n, 4n, 11n))
          ? (
            al_bool((head(c) === 5n)) &&
            (al_equal(nth(2n, c), "rt_sb_stack_err") && al_equal(nth(1n, c), "be"))
          )
          : null
      )
      : null
  );
}

/** Index of the first non-label instruction of `iv` from `i`. */
export function xaBeX64GsSkipLbls(iv: unknown, i: unknown, n: unknown): unknown {
  if (((i < n) && (head(al_vec_ref(iv, i)) === 0n))) {
    return xaBeX64GsSkipLbls(iv, al_wrap((i + 1n)), n);
  } else {
    return i;
  }
}

/**
 * Sink a function's entry fast guard onto its frame pushes when that leaves some path guard-free (outside sandbox
 * builds); otherwise return `ir` unchanged.
 */
export function xaBeX64GuardSink(ir: unknown, cmod: unknown): unknown {
  if (((ir === null) ||
    (cmod === null) ||
    al_truthy(xaCmodSandboxP(cmod)) ||
    (!al_truthy(xaBeX64GsPrecheck(ir))))) {
    return ir;
  } else if (al_truthy(xaBeX64GsTrapsOnlyP(ir))) {
    return xaBeX64GsSinkList(ir, null, null);
  } else {
    return xaBeX64GuardSinkCfg(ir);
  }
}

/**
 * True when every stack-growing instruction of `xs` sits inside a trap frame `push rbp; mov rbp, rsp; call trap;
 * pause` (a frameless function whose only growth is its noreturn trap paths): there r11 and RFLAGS are dead at the
 * frame push (the trap call clobbers both and never returns), so the guard moves without any CFG walk.
 */
export function xaBeX64GsTrapsOnlyP(xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if (al_truthy(xaBeX64GsPushRbpP(head(xs)))) {
    return (al_truthy(xaBeX64FgsTrapFrameP(xs)) ? xaBeX64GsTrapsOnlyP(tail(tail(tail(tail(xs))))) : null);
  } else if (al_truthy(xaBeX64GsGrowP(head(xs)))) {
    return null;
  } else {
    return xaBeX64GsTrapsOnlyP(tail(xs));
  }
}

/** True when `xs` starts with a trap frame `(18 5) (1 5 4) (9 trap) (75)` calling a noreturn runtime trap. */
export function xaBeX64FgsTrapFrameP(xs: unknown): unknown {
  return (
    pairp(tail(xs))
      ? (
        al_truthy(xaBeX64RtcIns3P(nth(1n, xs), 1n, 5n, 4n))
          ? (
            pairp(tail(tail(xs)))
              ? (
                (head(nth(2n, xs)) === 9n)
                  ? (
                    al_truthy(xaBeX64GcdNoreturnLblP(nth(1n, nth(2n, xs))))
                      ? (pairp(tail(tail(tail(xs)))) && al_bool((head(nth(3n, xs)) === 75n)))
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

/**
 * Rebuild list `xs` without its entry guard (the first one seen, after the entry labels) and with the fast guard in
 * front of every frame push, onto reversed `acc`.
 */
export function xaBeX64GsSinkList(xs: unknown, dropped: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if (((!al_truthy(dropped)) && (head(head(xs)) === 70n))) {
    return xaBeX64GsSinkList(tail(tail(tail(xs))), true, acc);
  } else if (al_truthy(xaBeX64GsPushRbpP(head(xs)))) {
    return xaBeX64GsSinkList(tail(xs), dropped, cons(
      head(xs),
      cons([5n, "be", "rt_sb_stack_err"], cons([22n, 4n, 11n], cons([70n, 11n, 504n], acc)))
    ));
  } else {
    return xaBeX64GsSinkList(tail(xs), dropped, cons(head(xs), acc));
  }
}

/**
 * Guard sinking for functions with framed regions: CFG walks prove that no stack growth is reachable before a frame
 * push and that r11 and RFLAGS are dead at every frame push.
 */
export function xaBeX64GuardSinkCfg(ir: unknown): unknown {
  if ((ir === null)) {
    return ir;
  } else {
    const iv = xaAirListToVec(ir);
    const n = al_len(iv);
    const g0 = xaBeX64GsSkipLbls(iv, 0n, n);
    if ((!((al_wrap((g0 + 3n)) < n) &&
      al_truthy(xaBeX64GsFastGuardP(al_vec_ref(iv, g0), al_vec_ref(iv, al_wrap((g0 + 1n))), al_vec_ref(iv, al_wrap((g0 + 2n))))) &&
      (!(al_truthy(xaBeX64GsPushRbpP(al_vec_ref(iv, al_wrap((g0 + 3n)))))))))) {
      return ir;
    } else {
      const ps = xaBeX64GsPushes(iv, al_wrap((g0 + 3n)), n, null);
      if (((!pairp(ps)) || (xaListLen(ps) > 64n))) {
        return ir;
      } else {
        const lblPos = xaBeX64ShBodyLblPos(iv, al_wrap((g0 + 3n)), n, new Map());
        if ((al_truthy(xaBeX64GsReachOkP(iv, n, lblPos, [al_wrap((g0 + 3n))], new Map(), 4096n)) &&
          al_truthy(xaBeX64GsClobberOkP(ps, iv, n, lblPos)))) {
          return xaBeX64GsRebuild(iv, 0n, n, g0, null);
        } else {
          return ir;
        }
      }
    }
  }
}

/**
 * Counts the `(blk-ref name ...)` operands naming each block anywhere in the worklist of operand trees, so a block
 * reached by any branch, switch arm or handler edge other than the one being examined is never treated as single-entry.
 */
// local
function xaBeX64NzcRefs(stk: unknown, m: unknown): unknown {
  if ((stk === null)) {
    return m;
  } else if ((!pairp(head(stk)))) {
    return xaBeX64NzcRefs(tail(stk), m);
  } else if ((al_eq(head(head(stk)), sym("blk-ref")) && pairp(tail(head(stk))))) {
    const nm = nth(1n, head(stk));
    return xaBeX64NzcRefs(cons(tail(tail(head(stk))), tail(stk)), mapPut(m, nm, al_wrap(((m.has(nm) ? (m.get(nm) ?? null) : 0n) + 1n))));
  } else {
    return xaBeX64NzcRefs(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), m);
  }
}

/** Pushes every instruction's and terminator's args of blocks i..n-1 onto acc, the worklist xa-be-x64-nzc-refs scans. */
// local
function xaBeX64NzcAllForms(blks: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const b = xaAirVBlkAt(blks, i);
    const insts = xaAirBlkInsts(b);
    const tm = xaAirBlkTerm(b);
    return xaBeX64NzcAllForms(blks, al_wrap((i + 1n)), n, xaBeX64NzcInstsForms(insts, 0n, xaAirVNinsts(insts), ((tm === null) ? acc : cons(xaAirTermArgs(tm), acc))));
  }
}

/** Pushes the operand lists of instructions i..n-1 of one block onto acc. */
// local
function xaBeX64NzcInstsForms(insts: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    return xaBeX64NzcInstsForms(insts, al_wrap((i + 1n)), n, cons(xaAirInstArgs(xaAirVInstAt(insts, i)), acc));
  }
}

/** Maps every single-destination instruction's SSA name to that instruction (AIR-L defines each name once). */
// local
function xaBeX64NzcDefs(blks: unknown, i: unknown, n: unknown, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    const insts = xaAirBlkInsts(xaAirVBlkAt(blks, i));
    return xaBeX64NzcDefs(blks, al_wrap((i + 1n)), n, xaBeX64NzcDefsInsts(insts, 0n, xaAirVNinsts(insts), m));
  }
}

/** Adds the single-destination definitions of instructions i..n-1 to m. */
// local
function xaBeX64NzcDefsInsts(insts: unknown, i: unknown, n: unknown, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    const ins = xaAirVInstAt(insts, i);
    const ds = xaAirInstDsts(ins);
    return xaBeX64NzcDefsInsts(insts, al_wrap((i + 1n)), n, ((pairp(ds) && (tail(ds) === null)) ? mapPut(m, xaAirVDstName(head(ds)), ins) : m));
  }
}

/** Splits an `l.ne`/`l.eq` of an i64 variable and an integer immediate (either order) into (var-name . k), else nil. */
// local
function xaBeX64NzcVarImm(args: unknown, valtbl: unknown): unknown {
  const a = nth(0n, args);
  const b = nth(1n, args);
  if ((al_eq(xaAirVOpTag(a), sym("var")) &&
    al_eq(xaAirVOpTag(b), sym("imm-i")) &&
    al_equal(al_str(xaAirVOpType(a, valtbl)), "i64"))) {
    return cons(xaAirVOpArg1(a), xaAirVOpArg1(b));
  } else if ((al_eq(xaAirVOpTag(b), sym("var")) &&
    al_eq(xaAirVOpTag(a), sym("imm-i")) &&
    al_equal(al_str(xaAirVOpType(b, valtbl)), "i64"))) {
    return cons(xaAirVOpArg1(b), xaAirVOpArg1(a));
  } else {
    return null;
  }
}

/** True when `v` is `(l.val.bits p)` of a proven fixnum `p` (low 3 bits zero, so `v != 0` iff `(v >> 3) != 0`). */
// local
function xaBeX64NzcFixBitsP(v: unknown, defs: unknown, valtbl: unknown): unknown {
  const vd = (defs.get(v) ?? null);
  const vargs = (
    ((!(vd === null)) && al_equal(al_str(xaAirInstOp(vd)), "l.val.bits"))
      ? xaAirInstArgs(vd)
      : null
  );
  const p = (
    (pairp(vargs) && al_eq(xaAirVOpTag(head(vargs)), sym("var")))
      ? xaAirVOpArg1(head(vargs))
      : null
  );
  const vt = ((p === null) ? null : (valtbl.get(p) ?? null));
  const fs = (pairp(vt) ? nth(2n, vt) : null);
  const pd = ((p === null) ? null : (defs.get(p) ?? null));
  return (
    (!(p === null))
      ? al_or(
        xaAirVHasFactP(fs, "fix"),
        () => (al_bool((!(pd === null))) && al_equal(al_str(xaAirInstOp(pd)), "l.fix.word"))
      )
      : null
  );
}

/**
 * True when i64 instruction `ins` computes zero exactly when var v equals k: `v ^ k`, `v - k`, `v + (-k)`,
 * `~v` for k = -1, or `(l.sar v 3)` when `v-fix-p` proves low 3 bits of `v` zero (`k = 0`).
 */
// local
function xaBeX64NzcDiffP(ins: unknown, v: unknown, k: unknown, vFixP: unknown): unknown {
  const op = al_str(xaAirInstOp(ins));
  const args = xaAirInstArgs(ins);
  const a = nth(0n, args);
  const b = nth(1n, args);
  const aV = (al_eq(xaAirVOpTag(a), sym("var")) && al_equal(xaAirVOpArg1(a), v));
  const bV = (al_eq(xaAirVOpTag(b), sym("var")) && al_equal(xaAirVOpArg1(b), v));
  const aK = (al_eq(xaAirVOpTag(a), sym("imm-i")) && al_bool((xaAirVOpArg1(a) === k)));
  const bK = (al_eq(xaAirVOpTag(b), sym("imm-i")) && al_bool((xaAirVOpArg1(b) === k)));
  if ((!(al_equal(al_str(xaAirVParamType(head(xaAirInstDsts(ins)))), "i64")))) {
    return null;
  } else if (al_equal(op, "l.xor")) {
    return al_or((al_truthy(aV) ? bK : null), () => (al_truthy(bV) ? aK : null));
  } else if (al_equal(op, "l.sub")) {
    return (al_truthy(aV) ? bK : null);
  } else if (al_equal(op, "l.add")) {
    return al_or(
      (
        al_truthy(aV)
          ? (al_eq(xaAirVOpTag(b), sym("imm-i")) && al_bool(((xaAirVOpArg1(b) + k) === 0n)))
          : null
      ),
      () => (
        al_truthy(bV)
          ? (al_eq(xaAirVOpTag(a), sym("imm-i")) && al_bool(((xaAirVOpArg1(a) + k) === 0n)))
          : null
      )
    );
  } else if (al_equal(op, "l.not")) {
    return (al_truthy(aV) ? al_bool((k === -1n)) : null);
  } else if (al_equal(op, "l.sar")) {
    return (
      al_truthy(vFixP)
        ? (
          al_truthy(aV)
            ? (al_eq(xaAirVOpTag(b), sym("imm-i")) && al_bool((xaAirVOpArg1(b) === 3n)))
            : null
        )
        : null
    );
  } else {
    return null;
  }
}

/**
 * Scans the instructions of a single-entry block in which v != k holds, adding to res the destination of each i64
 * `l.ctz` whose operand is v (k = 0) or an earlier value of the block that is zero only when v = k.
 */
// local
function xaBeX64NzcScan(insts: unknown, i: unknown, n: unknown, v: unknown, k: unknown, vFixP: unknown, nzs: unknown, res: unknown): unknown {
  if ((i >= n)) {
    return res;
  } else {
    const ins = xaAirVInstAt(insts, i);
    const ds = xaAirInstDsts(ins);
    const d = ((pairp(ds) && (tail(ds) === null)) ? head(ds) : null);
    const args = xaAirInstArgs(ins);
    const a = (pairp(args) ? head(args) : null);
    if ((d === null)) {
      return xaBeX64NzcScan(insts, al_wrap((i + 1n)), n, v, k, vFixP, nzs, res);
    } else if ((al_equal(al_str(xaAirInstOp(ins)), "l.ctz") &&
      al_eq(xaAirVOpTag(a), sym("var")) &&
      al_equal(al_str(xaAirVParamType(d)), "i64") &&
      nzs.has(xaAirVOpArg1(a)))) {
      return xaBeX64NzcScan(insts, al_wrap((i + 1n)), n, v, k, vFixP, nzs, mapPut(res, xaAirVDstName(d), true));
    } else if (al_truthy(xaBeX64NzcDiffP(ins, v, k, vFixP))) {
      return xaBeX64NzcScan(insts, al_wrap((i + 1n)), n, v, k, vFixP, mapPut(nzs, xaAirVDstName(d), true), res);
    } else {
      return xaBeX64NzcScan(insts, al_wrap((i + 1n)), n, v, k, vFixP, nzs, res);
    }
  }
}

/**
 * For block i ending in `br c T F` with c = `v != k` (or `v == k`), scans the arm where v != k when that arm is not
 * the entry block, is not the other arm too, and has exactly one incoming reference (this branch).
 */
// local
function xaBeX64NzcBlk(blks: unknown, i: unknown, defs: unknown, refs: unknown, valtbl: unknown, entry: unknown, res: unknown): unknown {
  const tm = xaAirBlkTerm(xaAirVBlkAt(blks, i));
  const targs = ((!(tm === null)) ? xaAirTermArgs(tm) : null);
  const c = (pairp(targs) ? head(targs) : null);
  const cdef = (
    ((!(tm === null)) &&
      al_equal(al_str(xaAirTermOp(tm)), "br") &&
      al_eq(xaAirVOpTag(c), sym("var")) &&
      defs.has(xaAirVOpArg1(c)))
      ? (defs.get(xaAirVOpArg1(c)) ?? null)
      : null
  );
  const cop = ((cdef === null) ? "" : al_str(xaAirInstOp(cdef)));
  const vk = (
    (al_equal(cop, "l.ne") || al_equal(cop, "l.eq"))
      ? xaBeX64NzcVarImm(xaAirInstArgs(cdef), valtbl)
      : null
  );
  const tn = ((vk === null) ? null : xaAirVOpArg1(nth(1n, targs)));
  const fn = ((vk === null) ? null : xaAirVOpArg1(nth(2n, targs)));
  const sn = (al_equal(cop, "l.ne") ? tn : fn);
  if (((vk === null) ||
    (!stringp(tn)) ||
    (!stringp(fn)) ||
    al_equal(tn, fn) ||
    al_equal(sn, entry) ||
    (!refs.has(sn)) ||
    (!((refs.get(sn) ?? null) === 1n)))) {
    return res;
  } else {
    return xaBeX64NzcTarget(blks, 0n, xaAirVNblks(blks), sn, head(vk), tail(vk), ((tail(vk) === 0n) ? xaBeX64NzcFixBitsP(head(vk), defs, valtbl) : null), res);
  }
}

/** Finds block sn and scans it with v != k known (an initial nonzero set {v} when k = 0). */
// local
function xaBeX64NzcTarget(blks: unknown, j: unknown, n: unknown, sn: unknown, v: unknown, k: unknown, vFixP: unknown, res: unknown): unknown {
  if ((j >= n)) {
    return res;
  } else if (al_equal(xaAirBlkName(xaAirVBlkAt(blks, j)), sn)) {
    const insts = xaAirBlkInsts(xaAirVBlkAt(blks, j));
    return xaBeX64NzcScan(insts, 0n, xaAirVNinsts(insts), v, k, vFixP, ((k === 0n) ? mapPut(new Map(), v, true) : new Map()), res);
  } else {
    return xaBeX64NzcTarget(blks, al_wrap((j + 1n)), n, sn, v, k, vFixP, res);
  }
}

/** Applies xa-be-x64-nzc-blk to blocks i..n-1. */
// local
function xaBeX64NzcBlks(blks: unknown, i: unknown, n: unknown, defs: unknown, refs: unknown, valtbl: unknown, entry: unknown, res: unknown): unknown {
  if ((i >= n)) {
    return res;
  } else {
    return xaBeX64NzcBlks(blks, al_wrap((i + 1n)), n, defs, refs, valtbl, entry, xaBeX64NzcBlk(blks, i, defs, refs, valtbl, entry, res));
  }
}

/** True when some instruction of blocks i..n-1 is an `l.ctz` (so functions without one skip the analysis). */
// local
function xaBeX64NzcHasCtzP(blks: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else if (al_truthy(xaBeX64NzcInstsCtzP(xaAirBlkInsts(xaAirVBlkAt(blks, i)), 0n, xaAirVNinsts(xaAirBlkInsts(xaAirVBlkAt(blks, i)))))) {
    return true;
  } else {
    return xaBeX64NzcHasCtzP(blks, al_wrap((i + 1n)), n);
  }
}

/** True when one of instructions i..n-1 is an `l.ctz`. */
// local
function xaBeX64NzcInstsCtzP(insts: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else if (al_equal(al_str(xaAirInstOp(xaAirVInstAt(insts, i))), "l.ctz")) {
    return true;
  } else {
    return xaBeX64NzcInstsCtzP(insts, al_wrap((i + 1n)), n);
  }
}

/**
 * Map of the `l.ctz` destinations whose i64 operand is nonzero on every path: the ctz sits in the sole successor
 * reached when a dominating `v != k` branch holds, and its operand is v (k = 0) or a value zero only at v = k.
 * Returns nil for functions without l.ctz. The x86-64 backend then emits a bare tzcnt (op 189).
 */
export function xaBeX64NzCtzMap(airFn: unknown): unknown {
  const blks = xaAirFnBlocks(airFn);
  const n = xaAirVNblks(blks);
  if (((n === 0n) || (!(al_truthy(xaBeX64NzcHasCtzP(blks, 0n, n)))))) {
    return null;
  } else {
    const refs = xaBeX64NzcRefs(xaBeX64NzcAllForms(blks, 0n, n, null), new Map());
    const defs = xaBeX64NzcDefs(blks, 0n, n, new Map());
    return xaBeX64NzcBlks(blks, 0n, n, defs, refs, xaAirFnValtbl(airFn), xaAirBlkName(xaAirVBlkAt(blks, 0n)), new Map());
  }
}

/** True when ctx (slot 14, xa-be-x64-nz-ctz-map) proves the source of the `l.ctz` with destination d0 nonzero. */
export function xaBeX64NzCtzP(ctx: unknown, d0: unknown): unknown {
  const m = ((al_len(ctx) > 14n) ? al_at(ctx, 14n) : null);
  return (al_bool((!(m === null))) && al_bool(m.has(xaAirVDstName(d0))));
}

/**
 * MIR ALU opcode (23 add, 24 sub, 25 or, 26 and, 27 xor) of an i64 combine whose one operand is var w (the left
 * one for sub), or 0.
 */
// local
function xaBeX64RmwOp(ins: unknown, w: unknown): unknown {
  const op = al_str(xaAirInstOp(ins));
  const args = xaAirInstArgs(ins);
  const a = nth(0n, args);
  const b = nth(1n, args);
  const aW = (al_eq(xaAirVOpTag(a), sym("var")) && al_equal(xaAirVOpArg1(a), w));
  const bW = (al_eq(xaAirVOpTag(b), sym("var")) && al_equal(xaAirVOpArg1(b), w));
  const code = (al_equal(op, "l.add") ? 23n : (al_equal(op, "l.sub") ? 24n : (al_equal(op, "l.or") ? 25n : (al_equal(op, "l.and") ? 26n : (al_equal(op, "l.xor") ? 27n : 0n)))));
  if (((code === 0n) || (al_truthy(aW) && al_truthy(bW)))) {
    return 0n;
  } else if ((code === 24n)) {
    if (al_truthy(aW)) {
      return 24n;
    } else {
      return 0n;
    }
  } else if ((al_truthy(aW) || al_truthy(bW))) {
    return code;
  } else {
    return 0n;
  }
}

/**
 * True for the AIR-L ops that may sit between the fused load and its combine: register-only and unable to trap,
 * store or call, so delaying the load past them changes nothing.
 */
// local
function xaBeX64RmwPureP(ins: unknown): unknown {
  return xaAirRtInListP(
    al_str(xaAirInstOp(ins)),
    [
      "l.add",
      "l.sub",
      "l.mul",
      "l.and",
      "l.or",
      "l.xor",
      "l.shl",
      "l.shr",
      "l.sar",
      "l.not",
      "l.neg",
      "l.ctz",
      "l.clz",
      "l.popcnt",
      "l.eq",
      "l.ne",
      "l.lt",
      "l.le",
      "l.gt",
      "l.ge",
      "l.ult",
      "l.ule",
      "l.ugt",
      "l.uge",
      "l.zext",
      "l.sext",
      "l.trunc"
    ]
  );
}

/** Index of the combine using w within the next `fuel` instructions after i (all pure until then), or -1. */
// local
function xaBeX64RmwFindOp(insts: unknown, k: unknown, n: unknown, w: unknown, fuel: unknown): unknown {
  if (((k >= n) || (fuel <= 0n))) {
    return -1n;
  } else if ((xaBeX64RmwOp(xaAirVInstAt(insts, k), w) > 0n)) {
    return k;
  } else if (al_truthy(xaBeX64RmwPureP(xaAirVInstAt(insts, k)))) {
    return xaBeX64RmwFindOp(insts, al_wrap((k + 1n)), n, w, al_wrap((fuel - 1n)));
  } else {
    return -1n;
  }
}

/** GPR of var operand o under the function's allocation, or -1 when it is not a register-resident var. */
// local
function xaBeX64RmwGpr(o: unknown, ctx: unknown): unknown {
  if (al_eq(xaAirVOpTag(o), sym("var"))) {
    return xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(o), al_at(ctx, 2n), al_at(ctx, 3n), al_at(ctx, 4n)));
  } else {
    return -1n;
  }
}

/** True when `ins` is a plain i64 `l.load`/`l.store` whose first two non-type operands are vars named p and o. */
// local
function xaBeX64RmwMemP(ins: unknown, opname: unknown, p: unknown, o: unknown): unknown {
  const args = xaAirInstArgs(ins);
  return (
    al_equal(al_str(xaAirInstOp(ins)), opname) &&
    (
      al_eq(xaAirVOpTag(head(args)), sym("imm-type")) &&
      (
        al_equal(al_str(xaAirVOpArg1(head(args))), "i64") &&
        (
          al_eq(xaAirVOpTag(nth(1n, args)), sym("var")) &&
          (
            al_eq(xaAirVOpTag(nth(2n, args)), sym("var")) &&
            (
              al_bool((p === null)) ||
              (al_equal(xaAirVOpArg1(nth(1n, args)), p) && al_equal(xaAirVOpArg1(nth(2n, args)), o))
            )
          )
        )
      )
    )
  );
}

/**
 * Records one fusible triple starting at load index i of a block in m: the load and combine are skipped and the
 * store becomes `(op [b+i], x)`. Requires single-use i64 results, the combine directly before the store, the same
 * register-resident base/offset vars on both memory ops, and only pure ops between load and combine.
 */
// local
function xaBeX64RmwAt(insts: unknown, i: unknown, n: unknown, ctx: unknown, m: unknown): unknown {
  const ld = xaAirVInstAt(insts, i);
  const ds = xaAirInstDsts(ld);
  if ((!(pairp(ds) &&
    (tail(ds) === null) &&
    al_equal(al_str(xaAirVParamType(head(ds))), "i64") &&
    al_truthy(xaBeX64RmwMemP(ld, "l.load", null, null))))) {
    return m;
  } else {
    const w = xaAirVDstName(head(ds));
    const args = xaAirInstArgs(ld);
    const p = xaAirVOpArg1(nth(1n, args));
    const o = xaAirVOpArg1(nth(2n, args));
    const k = (
      al_equal(xaBeX64UseCnt(al_at(ctx, 8n), w), 1n)
        ? xaBeX64RmwFindOp(insts, al_wrap((i + 1n)), n, w, 8n)
        : -1n
    );
    const a = ((k >= 0n) ? xaAirVInstAt(insts, k) : null);
    const ads = ((a === null) ? null : xaAirInstDsts(a));
    const nw = (
      (pairp(ads) && (tail(ads) === null) && al_equal(al_str(xaAirVParamType(head(ads))), "i64"))
        ? xaAirVDstName(head(ads))
        : null
    );
    const s = (((!(nw === null)) && (al_wrap((k + 1n)) < n)) ? xaAirVInstAt(insts, al_wrap((k + 1n))) : null);
    const sv = ((s === null) ? null : nth(3n, xaAirInstArgs(s)));
    const bg = xaBeX64RmwGpr(nth(1n, args), ctx);
    const ig = xaBeX64RmwGpr(nth(2n, args), ctx);
    if ((!((!(s === null)) &&
      al_truthy(xaBeX64RmwMemP(s, "l.store", p, o)) &&
      al_eq(xaAirVOpTag(sv), sym("var")) &&
      al_equal(xaAirVOpArg1(sv), nw) &&
      al_equal(xaBeX64UseCnt(al_at(ctx, 8n), nw), 1n) &&
      (al_truthy(xaBeX64SibRegsOkP(bg, ig)) || al_truthy(xaBeX64SibRegsOkP(ig, bg)))))) {
      return m;
    } else {
      const aargs = xaAirInstArgs(a);
      const x = (
        (al_eq(xaAirVOpTag(head(aargs)), sym("var")) && al_equal(xaAirVOpArg1(head(aargs)), w))
          ? nth(1n, aargs)
          : head(aargs)
      );
      const swap = al_bool((!(al_truthy(xaBeX64SibRegsOkP(bg, ig)))));
      if ((!(al_eq(xaAirVOpTag(x), sym("var")) ||
        (al_eq(xaAirVOpTag(x), sym("imm-i")) && al_truthy(xaBeX64I32Fits(xaAirVOpArg1(x))))))) {
        return m;
      } else {
        return mapPut(mapPut(mapPut(m, ("s:" + w), true), ("s:" + nw), true), ("r:" + nw), [(al_truthy(swap) ? ig : bg), (al_truthy(swap) ? bg : ig), x, xaBeX64RmwOp(a, w)]);
      }
    }
  }
}

/** Scans instructions i..n-1 of one block for fusible read-modify-write triples. */
// local
function xaBeX64RmwInsts(insts: unknown, i: unknown, n: unknown, ctx: unknown, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    return xaBeX64RmwInsts(insts, al_wrap((i + 1n)), n, ctx, xaBeX64RmwAt(insts, i, n, ctx, m));
  }
}

/** Scans blocks i..n-1. */
// local
function xaBeX64RmwBlks(blks: unknown, i: unknown, n: unknown, ctx: unknown, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    const insts = xaAirBlkInsts(xaAirVBlkAt(blks, i));
    return xaBeX64RmwBlks(blks, al_wrap((i + 1n)), n, ctx, xaBeX64RmwInsts(insts, 0n, xaAirVNinsts(insts), ctx, m));
  }
}

/**
 * Map of the fused read-modify-write triples of a function (keys "s:<load or combine dst>" are skipped,
 * "r:<combine dst>" gives the store's `(base-gpr idx-gpr x-operand alu-op)`), or nil when there is none.
 */
export function xaBeX64RmwMap(airFn: unknown, ctx: unknown): unknown {
  const blks = xaAirFnBlocks(airFn);
  const m = xaBeX64RmwBlks(blks, 0n, xaAirVNblks(blks), ctx, new Map());
  if ((al_len(m) === 0n)) {
    return null;
  } else {
    return m;
  }
}

/** True for the ALU opcodes a read-modify-write (190) may name. */
export function xaBeX64RmwAluP(op: unknown): unknown {
  return (numberp(op) && (al_bool((!f64p(op))) && (al_bool((op >= 23n)) && al_bool((op <= 27n)))));
}

/**
 * The fusion entry of AIR instruction ins (ctx slot 15): 'skip for a fused load or combine, the store's entry for a
 * fused store, else nil.
 */
export function xaBeX64RmwEntry(ctx: unknown, ins: unknown): unknown {
  const m = ((al_len(ctx) > 15n) ? al_at(ctx, 15n) : null);
  if ((m === null)) {
    return null;
  } else {
    const ds = xaAirInstDsts(ins);
    if ((pairp(ds) && (tail(ds) === null) && m.has(("s:" + xaAirVDstName(head(ds)))))) {
      return sym("skip");
    } else if (((ds === null) &&
      al_equal(al_str(xaAirInstOp(ins)), "l.store") &&
      pairp(tail(tail(tail(xaAirInstArgs(ins))))) &&
      al_eq(xaAirVOpTag(nth(3n, xaAirInstArgs(ins))), sym("var")))) {
      return (m.get(("r:" + xaAirVOpArg1(nth(3n, xaAirInstArgs(ins))))) ?? null);
    } else {
      return null;
    }
  }
}

/**
 * True when one of instructions i..j-1 (below n) belongs to a fused read-modify-write triple, so no lookahead
 * fusion may consume it (its load or combine is skipped and its store reads the operands' registers).
 */
export function xaBeX64RmwNearP(ctx: unknown, insts: unknown, i: unknown, j: unknown, n: unknown): unknown {
  if (((i >= j) || (i >= n) || (!(al_len(ctx) > 15n)) || (al_at(ctx, 15n) === null))) {
    return null;
  } else if ((!(xaBeX64RmwEntry(ctx, xaAirVInstAt(insts, i)) === null))) {
    return true;
  } else {
    return xaBeX64RmwNearP(ctx, insts, al_wrap((i + 1n)), j, n);
  }
}

/** Emits a fused store `(190 b i x 0 op)`, loading an immediate or spilled combine operand into r11 first. */
export function xaBeX64EmitRmw(e: unknown, ctx: unknown, st: unknown): unknown {
  const x = nth(2n, e);
  const xg = xaBeX64RmwGpr(x, ctx);
  if ((xg >= 0n)) {
    return xaBeX64Emit([190n, nth(0n, e), nth(1n, e), xg, 0n, nth(3n, e)], st);
  } else {
    const __th_1 = st;
    const __th_2 = xaBeX64LoadOpGpr(
      x,
      11n,
      al_at(ctx, 2n),
      al_at(ctx, 3n),
      al_at(ctx, 4n),
      null,
      al_at(ctx, 1n),
      __th_1
    );
    return xaBeX64Emit([190n, nth(0n, e), nth(1n, e), 11n, 0n, nth(3n, e)], __th_2);
  }
}

/** Map each block id to the ids of its distinct CFG predecessors (terminator and `h.catch.enter` successors). */
/** @unique acc: !map, -> !map */
export function xaBeX64PredSets(blks: unknown, b: unknown, nb: unknown, bmap: unknown, acc: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((b >= nb)) {
    return acc;
  } else {
    return xaBeX64PredSets(blks, al_wrap((b + 1n)), nb, bmap, xaBeX64PredAdd(b, xaAirOptBlkSuccs(xaAirVBlkAt(blks, b), bmap), acc));
  }
}

/** Record block `b` as a predecessor of every successor id in `ss`. */
/** @unique acc: !map, -> !map */
export function xaBeX64PredAdd(b: unknown, ss: unknown, acc: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((ss === null)) {
    return acc;
  } else {
    return xaBeX64PredAdd(b, tail(ss), mapPut(acc, head(ss), cons(b, (acc.get(head(ss)) ?? null))));
  }
}

/** Layout align map with fallthrough-only blocks marked `'ft`; skipped when no non-entry block is a loop header. */
export function xaBeX64FtAlignM(ord: unknown, blks: unknown, bmap: unknown, alignM: unknown): unknown {
  const nb = xaAirVNblks(blks);
  if (((nb <= 1n) || (!(al_truthy(xaBeX64BlksHasLhP(blks, 1n, nb)))))) {
    return alignM;
  } else {
    return xaBeX64FtAlignLoop(ord, null, xaBeX64PredSets(blks, 0n, nb, bmap, new Map()), alignM);
  }
}

/** Walk the layout order `ord` (previous block id `prev`) marking fallthrough-only blocks with no align record. */
export function xaBeX64FtAlignLoop(ord: unknown, prev: unknown, pc: unknown, alignM: unknown): unknown {
  if ((ord === null)) {
    return alignM;
  } else {
    const bid = head(ord);
    const ps = (pc.has(bid) ? (pc.get(bid) ?? null) : null);
    const ft = (
      al_bool((!(prev === null))) &&
      (
        pairp(ps) &&
        (
          al_bool((tail(ps) === null)) &&
          (al_equal(head(ps), prev) && (al_bool((alignM === null)) || al_bool((!alignM.has(bid)))))
        )
      )
    );
    return xaBeX64FtAlignLoop(tail(ord), bid, pc, (al_truthy(ft) ? mapPut(((alignM === null) ? new Map() : alignM), bid, sym("ft")) : alignM));
  }
}

/**
 * Emit prologue, entry parameter setup, and lowered hot+cold blocks into one x86-64 IR instruction list with optional
 * `sv-m` and `td`, finishing with stack-guard sinking onto the function's frame pushes.
 */
export function xaBeX64EmitFnBodySvTd(airLFn: unknown, raRes: unknown, locMap: unknown, vmap: unknown, fr: unknown, fnLblMap: unknown, dataMap: unknown, fnLbl: unknown, entryAliases: unknown, noguardP: unknown, blkLblMap: unknown, bmap: unknown, useCntM: unknown, bjoinM: unknown, emitOrd: unknown, target: unknown, cloSelfVids: unknown, cmod1: unknown, svM: unknown, td: unknown): unknown {
  const blks = xaAirFnBlocks(airLFn);
  const fscanFl = ((al_len(fr) > 26n) ? al_at(fr, 26n) : null);
  const hasSw = (
    (fscanFl === null)
      ? head(xaBeX64FnHasJtblOrFpP(blks, 0n, xaAirVNblks(blks), null, null))
      : al_bool((!((fscanFl & 8n) === 0n)))
  );
  const hasFpGet = (
    (fscanFl === null)
      ? tail(xaBeX64FnHasJtblOrFpP(blks, 0n, xaAirVNblks(blks), null, null))
      : al_bool((!((fscanFl & 4n) === 0n)))
  );
  const jblRes = (
    al_truthy(hasSw)
      ? xaBeX64AllocJtblBlkLbls(
        airLFn,
        emitOrd,
        bmap,
        bjoinM,
        [fnLblMap, dataMap, locMap, vmap, fr, raRes, blkLblMap, bmap, useCntM, bjoinM, null, null, null, td],
        cmod1
      )
      : cons(null, cmod1)
  );
  const jtblBlkM = head(jblRes);
  const cmod2 = tail(jblRes);
  const layout = xaAirOptLoopLayout(emitOrd, blks, bmap, null, null);
  const ctx0 = [
    fnLblMap,
    dataMap,
    locMap,
    vmap,
    fr,
    raRes,
    blkLblMap,
    bmap,
    useCntM,
    bjoinM,
    xaBeX64FtAlignM(head(layout), blks, bmap, tail(layout)),
    xaBeLeafUtAlMap(xaAirRaResSavePlan(raRes), new Map()),
    jtblBlkM,
    td,
    xaBeX64NzCtzMap(airLFn),
    null
  ];
  const ctx = vecSet(ctx0, 15n, xaBeX64RmwMap(airLFn, ctx0));
  const st0 = [null, null, xaDwsX64Reset(cmod2)];
  const st1 = xaBeX64EmitPrologueOpts(fnLbl, entryAliases, noguardP, fr, st0);
  const st2 = xaBeX64EmitEntryParamsDm(airLFn, raRes, locMap, vmap, fr, target, cloSelfVids, dataMap, st1);
  const st3 = xaBeX64LowerBlksLoop(head(layout), airLFn, ctx, st2);
  const dbgM = xaDwsX64Map(st3);
  const coldIr = reverse(nth(1n, st3));
  const irRaw = xaRevPrepend(nth(0n, st3), coldIr);
  const coldFirst = ((coldIr === null) ? null : head(coldIr));
  const coldSet0 = xaBeX64ColdLblSet(head(layout), blks, bjoinM, blkLblMap, null);
  const gcdColdM = (
    (pairp(coldFirst) && (head(coldFirst) === 0n))
      ? mapPut(((coldSet0 === null) ? new Map() : coldSet0), nth(1n, coldFirst), true)
      : coldSet0
  );
  const callArM = (
    ((((fscanFl === null) ? 17n : fscanFl) & 17n) === 0n)
      ? null
      : xaBeX64CollectFnArities(blks, 0n, xaAirVNblks(blks), fnLblMap, new Map())
  );
  const isrP = xaAirVHasAttrP(xaAirFnAttrs(airLFn), "isr");
  const leafCabiP = al_bool((!(xaBeLeafCtxOf(dataMap) === null)));
  const mvRetP = al_bool((xaBeX64RetGprCount(xaAirFnRets(airLFn), 0n) >= 2n));
  const irPeep = (
    al_truthy(isrP)
      ? irRaw
      : xaBeX64PeepholeSvEx(
        irRaw,
        fr,
        hasSw,
        hasFpGet,
        cmod1,
        nth(2n, st3),
        coldFirst,
        callArM,
        svM,
        mvRetP
      )
  );
  const irRcs = (
    (al_truthy(isrP) || al_truthy(leafCabiP))
      ? irPeep
      : xaBeX64RemapCalleeSavedEx(irPeep, fr, cloSelfVids, hasFpGet, callArM, mvRetP)
  );
  const irGcd = (
    al_truthy(isrP)
      ? xaBeX64TrimFrame(irRcs, fr)
      : xaBeX64Gcd(xaBeX64TrimFrame(irRcs, fr), fr, cmod1, nth(2n, st3), gcdColdM)
  );
  const ccwRes = (
    (al_truthy(isrP) || al_truthy(leafCabiP))
      ? cons(irGcd, nth(2n, st3))
      : xaBeX64ColdCallWrap(
        irGcd,
        airLFn,
        fr,
        gcdColdM,
        cloSelfVids,
        hasSw,
        hasFpGet,
        callArM,
        nth(2n, st3)
      )
  );
  const swRes = (
    (al_truthy(isrP) || al_truthy(leafCabiP))
      ? ccwRes
      : xaBeX64ShrinkWrapEx(head(ccwRes), airLFn, fr, fnLbl, noguardP, svM, useCntM, tail(ccwRes))
  );
  const fxRes = xaBeX64FixExtJcc(head(swRes), fr, tail(swRes), al_bool((!(al_eq(irRcs, irPeep)))));
  const irDead0 = xaBeX64DropDeadBlks(head(fxRes), null);
  const irDead = ((al_truthy(isrP) || al_truthy(leafCabiP)) ? irDead0 : xaBeX64GuardSink(irDead0, tail(fxRes)));
  const irClean0 = (
    (al_truthy(isrP) || al_truthy(leafCabiP))
      ? irDead
      : xaBeX64CompactRawFrameEx(
        irDead,
        airLFn,
        fr,
        noguardP,
        hasFpGet,
        (
          al_bool((!al_truthy(xaTgtWin64AbiP(target)))) &&
          al_bool((!al_truthy(xaCmodSandboxP(tail(fxRes)))))
        )
      )
  );
  const irClean = (
    (al_truthy(isrP) ||
      al_truthy(xaCmodSandboxP(tail(fxRes))) ||
      al_truthy(xaAirVHasAttrP(xaAirFnAttrs(airLFn), "ffi-export")) ||
      (stringp(fnLbl) && (al_len(fnLbl) >= 3n) && al_truthy(stringEqAt(fnLbl, 0n, "rt_"))))
      ? irClean0
      : (() => {
        const noEh = al_bool((!(al_truthy(xaAirRaBlocksHaveHandlerP(blks, 0n, xaAirVNblks(blks))))));
        const o2Reloc = ((al_truthy(noEh) && al_truthy(xaCmodO2P(cmod1)) && (!al_truthy(leafCabiP))) ? sym("o2") : noEh);
        const rets = xaAirFnRets(airLFn);
        const sr0 = (
          (!al_truthy(mvRetP))
            ? ((xaListLen(rets) <= 1n) ? xaAirVHasAttrP(xaAirFnAttrs(airLFn), "sv-nomv") : null)
            : null
        );
        const sr = (
          (al_truthy(sr0) &&
            ((rets === null) ||
              ((!(al_equal(al_str(head(rets)), "i128"))) && (!(al_equal(al_str(head(rets)), "u128"))))))
            ? sym("sr1")
            : sr0
        );
        return xaBeX64PpR2PassEx4(irClean0, sr, ((!al_truthy(hasSw)) ? noEh : null), o2Reloc);
      })()
  );
  return xaDwsX64FinishFn(
    xaBeX64GuardSink(irClean, tail(fxRes)),
    dbgM,
    fnLbl,
    airLFn,
    locMap,
    vmap,
    fr,
    al_bool((!(al_eq(irRcs, irPeep)))),
    (
      al_bool((!al_truthy(xaBeX64FrCountedP(fr)))) &&
      (al_bool((!al_truthy(xaBeX64FrFramelessP(fr)))) && al_bool((!(al_eq(irClean0, irDead)))))
    ),
    tail(fxRes)
  );
}

/**
 * Split a counted frame's IR at the end of its prologue: entry labels, optional stack guard, push rbp,
 * mov rbp, rsp, push-i N-TOT, the saved-root pushes ROOTS, exactly N-TOT - |ROOTS| nil pushes, then an optional
 * sub rsp. Returns (reversed-prefix-with-push-i-of-|ROOTS| raw-sub rest), or nil for any other shape.
 */
export function xaBeX64GcdSplit(xs: unknown, nTot: unknown, roots: unknown, k: unknown, phase: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else {
    const ins = head(xs);
    switch (phase) {
      case 0n:
      {
        if ((head(ins) === 0n)) {
          return xaBeX64GcdSplit(tail(xs), nTot, roots, k, 0n, cons(ins, acc));
        } else if (al_equal(ins, [70n, 11n, 504n])) {
          return xaBeX64GcdSplit(tail(xs), nTot, roots, k, 0n, cons(ins, acc));
        } else if (al_equal(ins, [22n, 4n, 11n])) {
          return xaBeX64GcdSplit(tail(xs), nTot, roots, k, 0n, cons(ins, acc));
        } else if (al_equal(ins, [5n, "be", "rt_sb_stack_err"])) {
          return xaBeX64GcdSplit(tail(xs), nTot, roots, k, 0n, cons(ins, acc));
        } else if (al_equal(ins, [18n, 5n])) {
          return xaBeX64GcdSplit(tail(xs), nTot, roots, k, 1n, cons(ins, acc));
        } else {
          return null;
        }
      }
      case 1n:
      {
        if (al_equal(ins, [1n, 5n, 4n])) {
          return xaBeX64GcdSplit(tail(xs), nTot, roots, k, 2n, cons(ins, acc));
        } else {
          return null;
        }
      }
      case 2n:
      {
        if (al_equal(ins, [20n, nTot])) {
          return xaBeX64GcdSplit(tail(xs), nTot, roots, k, 3n, cons([20n, k], acc));
        } else {
          return null;
        }
      }
      case 3n:
      {
        if ((!(roots === null))) {
          if (al_equal(ins, [18n, xaBeX64GprId(head(roots))])) {
            return xaBeX64GcdSplit(tail(xs), nTot, tail(roots), k, 3n, cons(ins, acc));
          } else {
            return null;
          }
        } else {
          return xaBeX64GcdSkipNils(xs, al_wrap((nTot - k)), acc);
        }
      }
      default:
      {
        return null;
      }
    }
  }
}

/** Drop exactly n nil pushes (push-i 7) and an optional following sub rsp (see xa-be-x64-gcd-split). */
export function xaBeX64GcdSkipNils(xs: unknown, n: unknown, acc: unknown): unknown {
  if ((n > 0n)) {
    if (((!(xs === null)) && al_equal(head(xs), [20n, 7n]))) {
      return xaBeX64GcdSkipNils(tail(xs), al_wrap((n - 1n)), acc);
    } else {
      return null;
    }
  } else if (((!(xs === null)) &&
    (head(head(xs)) === 12n) &&
    al_equal(nth(1n, head(xs)), 4n) &&
    numberp(nth(2n, head(xs))))) {
    return [acc, nth(2n, head(xs)), tail(xs)];
  } else {
    return [acc, 0n, xs];
  }
}

/**
 * True when `lbl` is a machine-checked fatal runtime trap emitted by `xa-be-x64-emit-trap-call*` or fuel tick
 * that never returns to the instruction after `call` (so the trailing `pause` is an unreachable exit for `xa-gcd-run`).
 */
export function xaBeX64GcdNoreturnLblP(lbl: unknown): unknown {
  return (
    stringp(lbl) &&
    (
      al_bool((!(al_equal(lbl, "rt_err_i64_msg")))) &&
      (
        (al_bool((al_len(lbl) > 7n)) && al_equal(al_sub(lbl, 0n, 7n), "rt_err_")) ||
        (
          al_equal(lbl, "rt_prim_oob") ||
          (
            al_equal(lbl, "rt_prim_oob_val") ||
            (
              al_equal(lbl, "rt_div_zero") ||
              (
                al_equal(lbl, "rt_sb_cap_err") ||
                (
                  al_equal(lbl, "rt_sb_stack_err") ||
                  (
                    al_equal(lbl, "rt_sandbox_fuel_err") ||
                    (al_equal(lbl, "rt_gc_oom") || (al_equal(lbl, "rt_fatal_str") || al_equal(lbl, "rt_b_error")))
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
 * Produce a 1-to-1 same-index shadow instruction list for `xa-gcd-run` where any `(75)` (`pause`) immediately after
 * a fatal trap call becomes `(46 0)` (an unreachable exit event in `xa-gcd-fwd`), preventing GC-slot liveness from
 * bleeding backward from unrelated cold blocks through `pause` to function entry.
 */
export function xaBeX64GcdMarkTraps(xs: unknown, prevTrapP: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const op = head(ins);
    if ((al_truthy(prevTrapP) && (op === 75n))) {
      return xaBeX64GcdMarkTraps(tail(xs), null, cons([46n, 0n], acc));
    } else {
      return xaBeX64GcdMarkTraps(tail(xs), ((op === 9n) ? xaBeX64GcdNoreturnLblP(nth(1n, ins)) : null), cons(ins, acc));
    }
  }
}

/** True when any planned dynamic GC count store falls inside hot code (`idx < cold-idx`). */
export function xaBeX64GcdHasHotPlanP(plan: unknown, coldIdx: unknown): unknown {
  if ((plan === null)) {
    return null;
  } else if ((head(head(plan)) < coldIdx)) {
    return true;
  } else {
    return xaBeX64GcdHasHotPlanP(tail(plan), coldIdx);
  }
}

/**
 * Split the hot prefix `0 .. cold-idx - 1` into basic blocks `(vec bid max-plan succs ft-p has-ind)`
 * and `lbl -> bid` map, recording the largest planned GC count store inside each hot block.
 */
export function xaBeX64GcdHotBlks(xs: unknown, i: unknown, coldIdx: unknown, plan: unknown, bid: unknown, curMp: unknown, curSucc: unknown, curInd: unknown, hasIns: unknown, lblM: unknown, acc: unknown): unknown {
  if (((xs === null) || (i >= coldIdx))) {
    const acc1 = (al_truthy(hasIns) ? cons([bid, curMp, curSucc, null, curInd], acc) : acc);
    return cons(xaAirListToVec(reverse(acc1)), lblM);
  } else {
    const ins = head(xs);
    const op = head(ins);
    const pHit = (pairp(plan) && al_bool((head(head(plan)) === i)));
    const mp1 = (al_truthy(pHit) ? xaBeX64Max2(curMp, nth(2n, head(plan))) : curMp);
    const plan1 = (al_truthy(pHit) ? tail(plan) : plan);
    if ((op === 0n)) {
      if ((!al_truthy(hasIns))) {
        return xaBeX64GcdHotBlks(tail(xs), al_wrap((i + 1n)), coldIdx, plan1, bid, mp1, curSucc, curInd, null, mapPut(lblM, nth(1n, ins), bid), acc);
      } else {
        const nbid = al_wrap((bid + 1n));
        return xaBeX64GcdHotBlks(tail(xs), al_wrap((i + 1n)), coldIdx, plan1, nbid, 0n, null, null, null, mapPut(lblM, nth(1n, ins), nbid), cons([bid, curMp, curSucc, true, curInd], acc));
      }
    } else if (((op === 5n) || (op === 6n))) {
      return xaBeX64GcdHotBlks(tail(xs), al_wrap((i + 1n)), coldIdx, plan1, bid, mp1, cons(nth(2n, ins), curSucc), curInd, true, lblM, acc);
    } else if (((op === 7n) || (op === 8n))) {
      return xaBeX64GcdHotBlks(tail(xs), al_wrap((i + 1n)), coldIdx, plan1, al_wrap((bid + 1n)), 0n, null, null, null, lblM, cons([bid, mp1, cons(nth(1n, ins), curSucc), null, curInd], acc));
    } else if (((op === 21n) || (op === 46n))) {
      return xaBeX64GcdHotBlks(tail(xs), al_wrap((i + 1n)), coldIdx, plan1, al_wrap((bid + 1n)), 0n, null, null, null, lblM, cons([bid, mp1, curSucc, null, curInd], acc));
    } else if ((op === 60n)) {
      return xaBeX64GcdHotBlks(tail(xs), al_wrap((i + 1n)), coldIdx, plan1, al_wrap((bid + 1n)), 0n, null, null, null, lblM, cons([bid, mp1, curSucc, null, true], acc));
    } else {
      return xaBeX64GcdHotBlks(tail(xs), al_wrap((i + 1n)), coldIdx, plan1, bid, mp1, curSucc, curInd, true, lblM, acc);
    }
  }
}

/** Return true if any label in `succs` resolves in `lbl-m` to a hot block id `<= bid` (a hot back-edge). */
export function xaBeX64GcdHasBackP(succs: unknown, bid: unknown, lblM: unknown): unknown {
  if ((succs === null)) {
    return null;
  } else if (al_truthy((() => {
    const tbid = (lblM.get(head(succs)) ?? null);
    return (al_bool((!(tbid === null))) && al_bool((tbid <= bid)));
  })())) {
    return true;
  } else {
    return xaBeX64GcdHasBackP(tail(succs), bid, lblM);
  }
}

/** Seed `in-loop` with every hot block containing a direct hot back-edge (`tbid <= bid`). */
export function xaBeX64GcdSeedBack(blks: unknown, i: unknown, nb: unknown, lblM: unknown, m: unknown): unknown {
  if ((i >= nb)) {
    return m;
  } else {
    const b = al_vec_ref(blks, i);
    return xaBeX64GcdSeedBack(blks, al_wrap((i + 1n)), nb, lblM, (al_truthy(xaBeX64GcdHasBackP(al_at(b, 2n), i, lblM)) ? mapPut(m, i, true) : m));
  }
}

/** Return true if any label in `succs` targets a block marked in `in-loop`. */
export function xaBeX64GcdSuccInLoopP(succs: unknown, lblM: unknown, inLoop: unknown): unknown {
  if ((succs === null)) {
    return null;
  } else if (al_truthy((() => {
    const tbid = (lblM.get(head(succs)) ?? null);
    return (al_bool((!(tbid === null))) && al_bool(inLoop.has(tbid)));
  })())) {
    return true;
  } else {
    return xaBeX64GcdSuccInLoopP(tail(succs), lblM, inLoop);
  }
}

/**
 * One backward sweep marking every hot block that can reach a hot back-edge (excluding indirect jump-table
 * dispatch targets whose arms exit without looping).
 */
export function xaBeX64GcdLoopSweep(blks: unknown, i: unknown, nb: unknown, lblM: unknown, inLoop: unknown, chg: unknown): unknown {
  if ((i < 0n)) {
    return cons(inLoop, chg);
  } else if (inLoop.has(i)) {
    return xaBeX64GcdLoopSweep(blks, al_wrap((i - 1n)), nb, lblM, inLoop, chg);
  } else {
    const b = al_vec_ref(blks, i);
    const reach = al_or(
      (
        al_truthy(al_at(b, 3n))
          ? (al_bool((al_wrap((i + 1n)) < nb)) && al_bool(inLoop.has(al_wrap((i + 1n)))))
          : null
      ),
      () => xaBeX64GcdSuccInLoopP(al_at(b, 2n), lblM, inLoop)
    );
    if (al_truthy(reach)) {
      return xaBeX64GcdLoopSweep(blks, al_wrap((i - 1n)), nb, lblM, mapPut(inLoop, i, true), true);
    } else {
      return xaBeX64GcdLoopSweep(blks, al_wrap((i - 1n)), nb, lblM, inLoop, chg);
    }
  }
}

/** Iterate backward hot-loop reachability to a fixed point (capped at 24 sweeps; returns nil on non-convergence). */
export function xaBeX64GcdLoopFix(blks: unknown, nb: unknown, lblM: unknown, inLoop: unknown, iter: unknown): unknown {
  if ((iter >= 24n)) {
    return null;
  } else {
    const r = xaBeX64GcdLoopSweep(blks, al_wrap((nb - 1n)), nb, lblM, inLoop, null);
    if (al_truthy(tail(r))) {
      return xaBeX64GcdLoopFix(blks, nb, lblM, head(r), al_wrap((iter + 1n)));
    } else {
      return head(r);
    }
  }
}

/** Raise floor `fl` to cover every planned GC count store that sits in a block reaching a hot loop back-edge. */
export function xaBeX64GcdMaxLoopPlan(blks: unknown, i: unknown, nb: unknown, inLoop: unknown, fl: unknown): unknown {
  if ((i >= nb)) {
    return fl;
  } else {
    const b = al_vec_ref(blks, i);
    const mp = al_at(b, 1n);
    return xaBeX64GcdMaxLoopPlan(blks, al_wrap((i + 1n)), nb, inLoop, (((mp > fl) && inLoop.has(i)) ? mp : fl));
  }
}

/** Compute a loop-safe prologue GC count floor so hot loops never execute per-iteration `[rbp-8]` count stores. */
export function xaBeX64GcdSafeFloor(bodyGcd: unknown, coldIdx: unknown, plan: unknown, fl: unknown, nTot: unknown): unknown {
  if ((!(al_truthy(xaBeX64GcdHasHotPlanP(plan, coldIdx))))) {
    return fl;
  } else {
    const hb = xaBeX64GcdHotBlks(bodyGcd, 0n, coldIdx, plan, 0n, 0n, null, null, null, new Map(), null);
    const blks = head(hb);
    const lblM = tail(hb);
    const nb = al_len(blks);
    const seed = xaBeX64GcdSeedBack(blks, 0n, nb, lblM, new Map());
    if ((al_len(seed) === 0n)) {
      return fl;
    } else {
      const inLoop = xaBeX64GcdLoopFix(blks, nb, lblM, seed, 0n);
      if ((inLoop === null)) {
        return nTot;
      } else {
        return xaBeX64GcdMaxLoopPlan(blks, 0n, nb, inLoop, fl);
      }
    }
  }
}

/**
 * Filter a dynamic GC count plan for a raised prologue floor `fl2`, dropping entries already covered by `fl2`
 * and clearing fill bits for slots `< fl2` already nil-filled in the prologue.
 */
export function xaBeX64GcdFilterPlan(plan: unknown, fl2: unknown, clearM: unknown, acc: unknown): unknown {
  if ((plan === null)) {
    return reverse(acc);
  } else {
    const p = head(plan);
    const cnt = nth(2n, p);
    if ((cnt <= fl2)) {
      return xaBeX64GcdFilterPlan(tail(plan), fl2, clearM, acc);
    } else {
      return xaBeX64GcdFilterPlan(tail(plan), fl2, clearM, cons([nth(0n, p), (nth(1n, p) & clearM), cnt], acc));
    }
  }
}

/**
 * Running GC slot counts for a counted -O2 frame (see xa-gcd-run): the prologue pushes the saved-root count instead
 * of n-tot and reserves the remaining GC slots without nil-filling them; count stores and nil fills precede the
 * safepoints that need them. Returns IR unchanged when the prologue has another shape or the pass declines.
 */
export function xaBeX64Gcd(ir: unknown, fr: unknown, cmodIn: unknown, cmodOut: unknown, coldFirst: unknown): unknown {
  if (((!al_truthy(xaBeX64FrCountedP(fr))) ||
    al_truthy(xaBeX64FrFramelessP(fr)) ||
    (!al_truthy(xaCmodO2P(cmodOut))))) {
    return ir;
  } else {
    const nTot = xaBeX64FrNTot(fr);
    const roots = xaBeX64FrSavedRoots(fr);
    const k = xaListLen(roots);
    const sp = ((k < nTot) ? xaBeX64GcdSplit(ir, nTot, roots, k, 0n, null) : null);
    const bodyGcd = ((sp === null) ? null : xaBeX64GcdMarkTraps(nth(2n, sp), null, null));
    const coldIdx = ((sp === null) ? 1073741824n : xaBeX64GcdColdIdx(nth(2n, sp), coldFirst, 0n));
    const dyn = (
      (sp === null)
        ? null
        : xaGcdRunEx([bodyGcd], nTot, k, xaCmodXcmdata(cmodOut), xaCmodXcmdata(cmodIn), new Map(), coldIdx)
    );
    if ((dyn === null)) {
      return ir;
    } else {
      const fl0 = nth(2n, dyn);
      const plan0 = nth(1n, dyn);
      const ekill = nth(3n, dyn);
      const fl = xaBeX64GcdSafeFloor(bodyGcd, coldIdx, plan0, fl0, nTot);
      const init0 = head(dyn);
      const initm = (
        (fl === fl0)
          ? init0
          : (((xaGcdLowmask(fl) & (ekill ^ -1n)) | init0) & (xaGcdLowmask(k) ^ -1n))
      );
      const fullm = (xaGcdLowmask(nTot) & (xaGcdLowmask(k) ^ -1n));
      if (((fl >= nTot) && (initm === fullm))) {
        return ir;
      } else {
        const plan = ((fl >= nTot) ? null : ((fl === fl0) ? plan0 : xaBeX64GcdFilterPlan(plan0, fl, (xaGcdLowmask(fl) ^ -1n), null)));
        const sub = al_wrap((al_wrap((8n * al_wrap((nTot - k)))) + nth(1n, sp)));
        const pre = xaBeX64GcdSetCount(nth(0n, sp), k, fl, null);
        const acc = ((sub > 0n) ? cons([12n, 4n, sub], pre) : pre);
        return reverse(xaGcdRewrite(nth(2n, sp), null, 0n, plan, xaGcdEmitFills(initm, 0n, acc)));
      }
    }
  }
}

/**
 * Index in XS of the first label instruction matching COLD-SPEC (a single `(0 lbl)` instruction or a map of cold
 * label names -> t) that starts the out-of-line cold code, or a huge index when absent.
 */
export function xaBeX64GcdColdIdx(xs: unknown, coldSpec: unknown, i: unknown): unknown {
  if (((xs === null) || (coldSpec === null))) {
    return 1073741824n;
  } else if (pairp(coldSpec)) {
    if ((!(al_eq(head(coldSpec), 0n)))) {
      return 1073741824n;
    } else if ((al_eq(head(head(xs)), 0n) && al_equal(head(xs), coldSpec))) {
      return i;
    } else {
      return xaBeX64GcdColdIdx(tail(xs), coldSpec, al_wrap((i + 1n)));
    }
  } else if ((al_len(coldSpec) === 0n)) {
    return 1073741824n;
  } else if ((al_eq(head(head(xs)), 0n) && coldSpec.has(nth(1n, head(xs))))) {
    return i;
  } else {
    return xaBeX64GcdColdIdx(tail(xs), coldSpec, al_wrap((i + 1n)));
  }
}

/**
 * Replace the prologue header push-i of the split prefix (a reversed list holding exactly one (20 k)) by the count
 * xa-gcd-run chose (k in running mode, the largest needed count in static mode).
 */
export function xaBeX64GcdSetCount(xs: unknown, k: unknown, c: unknown, acc: unknown): unknown {
  if ((k === c)) {
    return xs;
  } else if ((xs === null)) {
    return reverse(acc);
  } else if (al_equal(head(xs), [20n, k])) {
    return xaRevPrepend(acc, cons([20n, c], tail(xs)));
  } else {
    return xaBeX64GcdSetCount(tail(xs), k, c, cons(head(xs), acc));
  }
}

// local
function xaBeX64PpHbmPro(xs: unknown, st: bigint, refM: unknown, pfx: unknown, sm: unknown, cm: unknown, pwM: bigint): unknown {
  if ((xs === null)) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if ((st === 0n)) {
      if ((op === 18n)) {
        if (((nth(1n, ins) === 5n) && pairp(tail(xs)) && al_equal(head(tail(xs)), [1n, 5n, 4n]))) {
          return xaBeX64PpHbmPro(tail(tail(xs)), 1n, refM, cons([1n, 5n, 4n], cons(ins, pfx)), sm, cm, pwM);
        } else {
          return null;
        }
      } else if (((op === 0n) ||
        (op === 51n) ||
        (op === 191n) ||
        (op === 267n) ||
        (op === 70n) ||
        (op === 22n) ||
        (((op === 5n) || (op === 6n)) && (!(al_truthy(xaBeX64PeepLocalLblP(nth(2n, ins)))))))) {
        return xaBeX64PpHbmPro(tail(xs), 0n, refM, cons(ins, pfx), sm, cm, pwM);
      } else {
        return null;
      }
    } else if ((st === 1n)) {
      if ((((op === 20n) &&
          al_truthy((() => {
            const v = nth(1n, ins);
            return (
              al_equal(v, 0n) ||
              (numberp(v) && (al_bool((v >= 1515870800n)) && al_bool((v <= 1515870815n))))
            );
          })())) ||
        ((op === 12n) && (nth(1n, ins) === 4n)))) {
        return xaBeX64PpHbmPro(tail(xs), 1n, refM, cons(ins, pfx), sm, cm, pwM);
      } else if (((op === 3n) &&
        (nth(1n, ins) === 5n) &&
        (nth(2n, ins) < 0n) &&
        ((nth(3n, ins) === 3n) ||
          (nth(3n, ins) === 12n) ||
          (nth(3n, ins) === 13n) ||
          (nth(3n, ins) === 14n) ||
          (nth(3n, ins) === 15n)))) {
        return xaBeX64PpHbmPro(tail(xs), 2n, refM, cons(ins, pfx), mapPut(sm, nth(3n, ins), nth(2n, ins)), cm, pwM);
      } else {
        return null;
      }
    } else if ((st === 2n)) {
      if (((op === 3n) &&
        (nth(1n, ins) === 5n) &&
        (nth(2n, ins) < 0n) &&
        ((nth(3n, ins) === 3n) ||
          (nth(3n, ins) === 12n) ||
          (nth(3n, ins) === 13n) ||
          (nth(3n, ins) === 14n) ||
          (nth(3n, ins) === 15n)))) {
        return xaBeX64PpHbmPro(tail(xs), 2n, refM, cons(ins, pfx), mapPut(sm, nth(3n, ins), nth(2n, ins)), cm, pwM);
      } else if (((op === 51n) || (op === 191n) || (op === 267n) || ((op === 0n) && (!(refM.has(nth(1n, ins))))))) {
        return xaBeX64PpHbmPro(tail(xs), 2n, refM, cons(ins, pfx), sm, cm, pwM);
      } else if (((op === 1n) &&
        (!(sm.has(nth(1n, ins)))) &&
        (!(cm.has(nth(1n, ins)))) &&
        (!(nth(1n, ins) === 4n)) &&
        (!(nth(1n, ins) === 5n)))) {
        return xaBeX64PpHbmPro(tail(xs), 2n, refM, cons(ins, pfx), sm, cm, (pwM | al_wrap((1n << (nth(1n, ins) & 63n)))));
      } else if (((op === 4n) &&
        al_truthy((() => {
          const r = nth(1n, ins);
          return (
            (
              al_bool(sm.has(r)) ||
              (
                al_bool((r === 0n)) ||
                (
                  al_bool((r === 1n)) ||
                  (al_bool((r === 2n)) || (al_bool((r === 8n)) || (al_bool((r === 9n)) || al_bool((r === 10n)))))
                )
              )
            ) &&
            (al_bool((!cm.has(r))) && al_bool(((pwM & al_wrap((1n << (r & 63n)))) === 0n)))
          );
        })()) &&
        numberp(nth(2n, ins)) &&
        (!(al_equal(nth(2n, ins), 0n))) &&
        al_truthy(xaBeX64I32Fits(nth(2n, ins))))) {
        return xaBeX64PpHbmPro(tail(xs), 3n, refM, cons(ins, pfx), sm, mapPut(cm, nth(1n, ins), nth(2n, ins)), pwM);
      } else {
        return [pfx, sm, xs, cm, pwM];
      }
    } else {
      return [pfx, sm, xs, cm, pwM];
    }
  }
}

/**
 * Verified zero-arg `() -> ()` `(attrs noguard noreturn)` Alien runtime trap stubs in `src/xa_air_rt_core.aln` &
 * `src/xa_air_rt_w1_data.aln` (every one is `(tailcall "rt_fatal_str" (data "..."))` and never reads `%rax`!).
 */
// local
function xaBeX64PpHbmTrapSymP(sym_2: unknown): boolean {
  return (
    stringp(sym_2) &&
    (
      al_equal(sym_2, "rt_err_i32_rng") ||
      (
        al_equal(sym_2, "rt_err_u8_rng") ||
        (
          al_equal(sym_2, "rt_prim_oob") ||
          (
            al_equal(sym_2, "rt_div_zero") ||
            (
              al_equal(sym_2, "rt_err_type") ||
              (
                al_equal(sym_2, "rt_err_pair") ||
                (
                  al_equal(sym_2, "rt_err_not_num") ||
                  (
                    al_equal(sym_2, "rt_err_arity") ||
                    (
                      al_equal(sym_2, "rt_err_i64raw_ovf") ||
                      (
                        al_equal(sym_2, "rt_sb_cap_err") ||
                        (
                          al_equal(sym_2, "rt_sb_stack_err") ||
                          (
                            al_equal(sym_2, "rt_sandbox_fuel_err") ||
                            (al_equal(sym_2, "rt_gc_oom") || al_equal(sym_2, "rt_err_catch_depth"))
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

/**
 * True ONLY when `ins` is a verified zero-arg noreturn runtime trap call followed immediately by `op 75` (pause)
 * + label/end, OR by `(9 trap-sym) (75)` + label/end (`(unreachable)` after `rt_err_i32_rng`), ensuring a returning
 * user call can NEVER be exempted from `%rax` blocking!
 */
// local
function xaBeX64PpHbmTrapTailP(ins: unknown, r1: unknown): boolean {
  return (
    al_truthy(xaBeX64PpHbmTrapSymP(nth(1n, ins)))
      ? (
        pairp(r1)
          ? (
            ((head(head(r1)) === 75n) && ((tail(r1) === null) || (head(head(tail(r1))) === 0n)))
              ? true
              : (
                (head(head(r1)) === 9n)
                  ? (
                    al_truthy(xaBeX64PpHbmTrapSymP(nth(1n, head(r1))))
                      ? (
                        pairp(tail(r1)) &&
                        (
                          al_bool((head(head(tail(r1))) === 75n)) &&
                          (al_bool((tail(tail(r1)) === null)) || al_bool((head(nth(2n, r1)) === 0n)))
                        )
                      )
                      : null
                  )
                  : null
              )
          )
          : null
      )
      : null
  );
}

/** Advance past a verified canonical terminal epilogue ending in `(1 4 5) (19 5) (21)`. */
// local
function xaBeX64PpHbmSkipEpi(xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_equal(head(xs), [21n])) {
    return tail(xs);
  } else {
    return xaBeX64PpHbmSkipEpi(tail(xs));
  }
}

/** Verify `xs` starting at a callee-saved restore `(2 r 5 sm[r])` is a genuine canonical terminal epilogue ending in `(21)`. */
// local
function xaBeX64PpHbmEpiP(xs: unknown, sm: unknown, k: bigint): boolean {
  if (((xs === null) || (k > 8n))) {
    return null;
  } else if ((al_equal(head(xs), [1n, 4n, 5n]) &&
    pairp(tail(xs)) &&
    al_equal(head(tail(xs)), [19n, 5n]) &&
    pairp(tail(tail(xs))) &&
    al_equal(nth(2n, xs), [21n]))) {
    return true;
  } else if (al_truthy((() => {
    const ins = head(xs);
    return (
      al_bool((head(ins) === 2n)) &&
      (
        al_bool((nth(2n, ins) === 5n)) &&
        (al_bool(sm.has(nth(1n, ins))) && al_bool((nth(3n, ins) === (sm.get(nth(1n, ins)) ?? null))))
      )
    );
  })())) {
    return xaBeX64PpHbmEpiP(tail(xs), sm, al_wrap((k + 1n)));
  } else {
    return null;
  }
}

/**
 * Exact intra-block backward liveness at the start of `xs` using precomputed exact CFG `live-in-m` (stops at first
 * label `(0 L)` or block terminator `5/6/7/8/21`, reading exact `live-in-m` at branch targets!). Returns live-in mask or -1.
 */
// local
function xaBeX64PpHbmBlkRev(xs: unknown, lblToBid: unknown, acc: unknown, k: bigint): unknown {
  if (((xs === null) || (k <= 0n))) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((op === 0n) && lblToBid.has(nth(1n, ins)))) {
      return cons(nth(1n, ins), acc);
    } else if ((op === 0n)) {
      return xaBeX64PpHbmBlkRev(tail(xs), lblToBid, acc, al_wrap((k - 1n)));
    } else if (((op === 7n) || (op === 8n) || (op === 21n))) {
      return cons(null, cons(ins, acc));
    } else {
      return xaBeX64PpHbmBlkRev(tail(xs), lblToBid, cons(ins, acc), al_wrap((k - 1n)));
    }
  }
}

// local
function xaBeX64PpHbmStepRev(rev: unknown, live: bigint, lblToBid: unknown, liveInM: unknown, retMask: bigint): bigint {
  if (((rev === null) || (live < 0n))) {
    return live;
  } else {
    return xaBeX64PpHbmStepRev(tail(rev), xaBeX64LvStep(head(rev), live, lblToBid, liveInM, null, retMask), lblToBid, liveInM, retMask);
  }
}

/** Exact live-in bitmask at the head of `xs` (returns -1 on bailout). */
// local
function xaBeX64PpHbmLiveAt(xs: unknown, lblToBid: unknown, liveInM: unknown, retMask: bigint): bigint {
  const br = xaBeX64PpHbmBlkRev(xs, lblToBid, null, 256n);
  if ((br === null)) {
    return -1n;
  } else {
    const nlbl = head(br);
    const rev = tail(br);
    const seed = ((nlbl === null) ? 0n : xaBeX64LvTgtIn(nlbl, lblToBid, liveInM));
    if ((seed < 0n)) {
      return -1n;
    } else {
      return xaBeX64PpHbmStepRev(rev, seed, lblToBid, liveInM, retMask);
    }
  }
}

// local
function xaBeX64PpHbmRegDeadP(r: bigint, xs: unknown, lblToBid: unknown, liveInM: unknown, retMask: bigint): boolean {
  const lv = xaBeX64PpHbmLiveAt(xs, lblToBid, liveInM, retMask);
  return (al_bool((lv >= 0n)) && al_bool(((lv & al_wrap((1n << (r & 63n)))) === 0n)));
}

// local
function xaBeX64PpHbmCreadP(ins: unknown, r1: unknown, r: bigint, lblToBid: unknown, liveInM: unknown, retMask: bigint): bigint {
  const op = head(ins);
  if (((op === 1n) && (nth(2n, ins) === r) && (!(nth(1n, ins) === r)))) {
    return 0n;
  } else if (((op === 145n) && (nth(1n, ins) === 32n) && (nth(3n, ins) === r) && (!(nth(2n, ins) === r)))) {
    return 0n;
  } else if (((op === 136n) &&
    (nth(3n, ins) === r) &&
    (!(nth(1n, ins) === r)) &&
    (!(nth(1n, ins) === 11n)) &&
    al_truthy(xaBeX64PpHbmRegDeadP(11n, r1, lblToBid, liveInM, retMask)))) {
    return 1n;
  } else if (((op === 43n) &&
    (nth(3n, ins) === r) &&
    (!(nth(1n, ins) === r)) &&
    (!(nth(2n, ins) === r)) &&
    (!(nth(1n, ins) === 11n)) &&
    (!(nth(2n, ins) === 11n)) &&
    al_truthy(xaBeX64PpHbmRegDeadP(11n, r1, lblToBid, liveInM, retMask)))) {
    return 1n;
  } else {
    return -1n;
  }
}

/** Check EVERY `cm` register touched by `gm` (never stopping at the first!) so multi-`cm` instructions update `bcm` & `rc` completely. */
// local
function xaBeX64PpHbmChkCm(rs: unknown, ins: unknown, r1: unknown, gm: bigint, cm: unknown, lblToBid: unknown, liveInM: unknown, retMask: bigint, bcm: bigint, rc: bigint): unknown {
  if ((rs === null)) {
    return cons(bcm, rc);
  } else {
    const r = head(rs);
    if (((!cm.has(r)) || ((gm & al_wrap((1n << (r & 63n)))) === 0n))) {
      return xaBeX64PpHbmChkCm(tail(rs), ins, r1, gm, cm, lblToBid, liveInM, retMask, bcm, rc);
    } else {
      const ccost = xaBeX64PpHbmCreadP(ins, r1, r, lblToBid, liveInM, retMask);
      return xaBeX64PpHbmChkCm(tail(rs), ins, r1, gm, cm, lblToBid, liveInM, retMask, ((ccost < 0n) ? (bcm | al_wrap((1n << (r & 63n)))) : bcm), ((ccost > 0n) ? al_wrap((rc + ccost)) : rc));
    }
  }
}

// local
function xaBeX64PpHbmScan(xs: unknown, sm: unknown, cm: unknown, lblToBid: unknown, liveInM: unknown, retMask: bigint, um: bigint, bcm: bigint, rc: bigint, km: unknown): unknown {
  if ((xs === null)) {
    return [um, km, bcm, rc];
  } else {
    const ins = head(xs);
    const op = head(ins);
    const r1 = tail(xs);
    if (((op === 59n) || (op === 60n) || (op === 53n) || (op === 180n))) {
      return null;
    } else if (((op === 1n) &&
      (nth(1n, ins) === 0n) &&
      (!(nth(2n, ins) === 0n)) &&
      al_truthy(xaBeX64PpHbmEpiP(r1, sm, 0n)))) {
      const smask = al_wrap((1n << (nth(2n, ins) & 63n)));
      return xaBeX64PpHbmScan(xaBeX64PpHbmSkipEpi(r1), sm, cm, lblToBid, liveInM, retMask, (um | smask), (bcm | smask), rc, km);
    } else if (((op === 8n) ||
      ((op === 7n) && (!(al_truthy(xaBeX64PeepLocalLblP(nth(1n, ins)))))) ||
      (((op === 5n) || (op === 6n)) &&
        (!(al_truthy(xaBeX64PeepLocalLblP(nth(2n, ins))))) &&
        (!(al_truthy(xaBeX64PpHbmTrapSymP(nth(2n, ins)))))) ||
      (((op === 71n) || (op === 150n)) &&
        numberp(nth(1n, ins)) &&
        ((nth(1n, ins) === 208n) || (nth(1n, ins) === 70016n) || (nth(1n, ins) === 70024n))) ||
      ((op === 9n) && (!(al_truthy(xaBeX64PpHbmTrapTailP(ins, r1))))))) {
      const rm = (1991n | ((op === 71n) ? al_wrap((1n << (nth(2n, ins) & 63n))) : 0n));
      return xaBeX64PpHbmScan(r1, sm, cm, lblToBid, liveInM, retMask, (um | rm), (bcm | rm), rc, km);
    } else if ((op === 21n)) {
      return xaBeX64PpHbmScan(r1, sm, cm, lblToBid, liveInM, retMask, (um | 1n), (bcm | 1n), rc, km);
    } else if (((op === 0n) ||
      (op === 5n) ||
      (op === 6n) ||
      (op === 7n) ||
      (op === 9n) ||
      (op === 51n) ||
      (op === 75n) ||
      (op === 191n) ||
      (op === 267n) ||
      ((op === 19n) && (nth(1n, ins) === 5n)))) {
      return xaBeX64PpHbmScan(r1, sm, cm, lblToBid, liveInM, retMask, um, bcm, rc, km);
    } else if (((op === 2n) &&
      (nth(2n, ins) === 5n) &&
      sm.has(nth(1n, ins)) &&
      (nth(3n, ins) === (sm.get(nth(1n, ins)) ?? null)) &&
      al_truthy(xaBeX64PpHbmEpiP(xs, sm, 0n)))) {
      return xaBeX64PpHbmScan(r1, sm, cm, lblToBid, liveInM, retMask, um, bcm, rc, km);
    } else {
      const gm = xaBeX64CcwInsGprMask(ins);
      if ((gm < 0n)) {
        return null;
      } else {
        const um1 = (um | gm);
        const cr = xaBeX64PpHbmChkCm([3n, 14n, 15n, 12n, 13n, 0n, 1n, 2n, 8n, 9n, 10n], ins, r1, gm, cm, lblToBid, liveInM, retMask, bcm, rc);
        const km1 = (
          ((op === 4n) &&
            numberp(nth(2n, ins)) &&
            (!(al_truthy(xaBeX64I32Fits(nth(2n, ins))))) &&
            pairp(r1) &&
            (head(head(r1)) === 263n) &&
            (nth(1n, head(r1)) === nth(1n, ins)) &&
            (!(nth(2n, head(r1)) === nth(1n, ins))) &&
            al_truthy(xaBeX64PpHbmRegDeadP(nth(1n, ins), tail(r1), lblToBid, liveInM, retMask)))
            ? (() => {
              const k = nth(2n, ins);
              return mapPut(km, k, al_wrap(((km.has(k) ? (km.get(k) ?? null) : 0n) + 1n)));
            })()
            : km
        );
        return xaBeX64PpHbmScan(r1, sm, cm, lblToBid, liveInM, retMask, um1, head(cr), tail(cr), km1);
      }
    }
  }
}

// local
function xaBeX64PpHbmBestK(ks: unknown, km: unknown, bestK: unknown, bestC: bigint): unknown {
  if ((ks === null)) {
    if ((bestC >= 3n)) {
      return cons(bestK, bestC);
    } else {
      return null;
    }
  } else {
    const k = head(ks);
    const c = (km.get(k) ?? null);
    if ((c > bestC)) {
      return xaBeX64PpHbmBestK(tail(ks), km, k, c);
    } else {
      return xaBeX64PpHbmBestK(tail(ks), km, bestK, bestC);
    }
  }
}

// local
function xaBeX64PpHbmPickReg(cands: unknown, sm: unknown, um: bigint): bigint {
  if ((cands === null)) {
    return -1n;
  } else if ((sm.has(head(cands)) && ((um & al_wrap((1n << (head(cands) & 63n)))) === 0n))) {
    return head(cands);
  } else {
    return xaBeX64PpHbmPickReg(tail(cands), sm, um);
  }
}

// local
function xaBeX64PpHbmRw(xs: unknown, kreg: bigint, kv: unknown, cval: unknown, lblToBid: unknown, liveInM: unknown, retMask: bigint, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const op = head(ins);
    const r1 = tail(xs);
    if (((!(cval === null)) && (op === 1n) && (nth(2n, ins) === kreg) && (!(nth(1n, ins) === kreg)))) {
      return xaBeX64PpHbmRw(r1, kreg, kv, cval, lblToBid, liveInM, retMask, cons([4n, nth(1n, ins), cval], acc));
    } else if (((!(cval === null)) &&
      (op === 145n) &&
      (nth(1n, ins) === 32n) &&
      (nth(3n, ins) === kreg) &&
      (!(nth(2n, ins) === kreg)))) {
      return xaBeX64PpHbmRw(r1, kreg, kv, cval, lblToBid, liveInM, retMask, cons([4n, nth(2n, ins), cval], acc));
    } else if (((!(cval === null)) && (op === 136n) && (nth(3n, ins) === kreg))) {
      return xaBeX64PpHbmRw(r1, kreg, kv, cval, lblToBid, liveInM, retMask, cons([136n, nth(1n, ins), nth(2n, ins), 11n], cons([4n, 11n, cval], acc)));
    } else if (((!(cval === null)) && (op === 43n) && (nth(3n, ins) === kreg))) {
      const st43 = (
        (xaListLen(ins) === 5n)
          ? [43n, nth(1n, ins), nth(2n, ins), 11n, nth(4n, ins)]
          : [43n, nth(1n, ins), nth(2n, ins), 11n]
      );
      return xaBeX64PpHbmRw(r1, kreg, kv, cval, lblToBid, liveInM, retMask, cons(st43, cons([4n, 11n, cval], acc)));
    } else if (((op === 4n) &&
      al_equal(nth(2n, ins), kv) &&
      pairp(r1) &&
      (head(head(r1)) === 263n) &&
      (nth(1n, head(r1)) === nth(1n, ins)) &&
      (!(nth(2n, head(r1)) === nth(1n, ins))) &&
      al_truthy(xaBeX64PpHbmRegDeadP(nth(1n, ins), tail(r1), lblToBid, liveInM, retMask)))) {
      return xaBeX64PpHbmRw(tail(r1), kreg, kv, cval, lblToBid, liveInM, retMask, cons([263n, kreg, nth(2n, head(r1))], acc));
    } else {
      return xaBeX64PpHbmRw(r1, kreg, kv, cval, lblToBid, liveInM, retMask, cons(ins, acc));
    }
  }
}

// local
function xaBeX64PpHbmReplaceInit(pfx: unknown, kreg: bigint, kv: unknown, cval: unknown): unknown {
  if (((!(cval === null)) && pairp(pfx) && al_equal(head(pfx), [4n, kreg, cval]))) {
    return cons([4n, kreg, kv], tail(pfx));
  } else {
    return cons([4n, kreg, kv], pfx);
  }
}

// local
function xaBeX64PpHbmHasBtP(xs: unknown): boolean {
  if ((xs === null)) {
    return null;
  } else if ((head(head(xs)) === 263n)) {
    return true;
  } else {
    return xaBeX64PpHbmHasBtP(tail(xs));
  }
}

/**
 * Strict `mir-nhr`-aligned non-returning fatal trap allowlist (exact subset of `xav-amir-nhr-fatal-trap-p` and
 * `xa-be-x64-noreturn-rt-p`; excludes `rt_b_error`, `rt_err_user`, `rt_fatal_str`, and returning `rt_err_i64_msg`).
 */
// local
function xaBeX64CrfNhrFatalTrapP(tgt: string): boolean {
  return (
    al_equal(tgt, "rt_prim_oob") ||
    (
      al_equal(tgt, "rt_prim_oob_val") ||
      (
        al_equal(tgt, "rt_div_zero") ||
        (
          al_equal(tgt, "rt_gc_oom") ||
          (
            al_equal(tgt, "rt_sb_stack_err") ||
            (
              al_equal(tgt, "rt_sandbox_fuel_err") ||
              (
                al_equal(tgt, "rt_err_pair") ||
                (
                  al_equal(tgt, "rt_err_pair_val") ||
                  (
                    al_equal(tgt, "rt_err_not_num") ||
                    (
                      al_equal(tgt, "rt_err_not_num_val") ||
                      (
                        al_equal(tgt, "rt_err_not_str") ||
                        (
                          al_equal(tgt, "rt_err_not_str_val") ||
                          (
                            al_equal(tgt, "rt_err_not_vec") ||
                            (
                              al_equal(tgt, "rt_err_arity") ||
                              (
                                al_equal(tgt, "rt_err_notfn") ||
                                (
                                  al_equal(tgt, "rt_err_type") ||
                                  (
                                    al_equal(tgt, "rt_err_type_val") ||
                                    (
                                      al_equal(tgt, "rt_err_i64raw_ovf") ||
                                      (
                                        al_equal(tgt, "rt_err_not_map") ||
                                        (
                                          al_equal(tgt, "rt_err_not_slice") ||
                                          (
                                            al_equal(tgt, "rt_err_i32_rng") ||
                                            (
                                              al_equal(tgt, "rt_err_u8_rng") ||
                                              (
                                                al_equal(tgt, "rt_err_depth") ||
                                                (
                                                  al_equal(tgt, "rt_err_str_big") ||
                                                  (
                                                    al_equal(tgt, "rt_err_str_big_val") ||
                                                    (
                                                      al_equal(tgt, "rt_err_i64_val") ||
                                                      (
                                                        al_equal(tgt, "rt_err_expects") ||
                                                        (
                                                          al_equal(tgt, "rt_err_arity_clo") ||
                                                          (
                                                            al_equal(tgt, "rt_err_len_type") ||
                                                            (
                                                              al_equal(tgt, "rt_err_vsz") ||
                                                              (
                                                                al_equal(tgt, "rt_err_not_f64") ||
                                                                (
                                                                  al_equal(tgt, "rt_err_not_i64v") ||
                                                                  (
                                                                    al_equal(tgt, "rt_err_not_f64v") ||
                                                                    (
                                                                      al_equal(tgt, "rt_err_not_f32v") ||
                                                                      (
                                                                        al_equal(tgt, "rt_err_not_i32v") ||
                                                                        (
                                                                          al_equal(tgt, "rt_err_not_u8v") ||
                                                                          (
                                                                            al_equal(tgt, "rt_err_f32add_len") ||
                                                                            (
                                                                              al_equal(tgt, "rt_err_i32add_len") ||
                                                                              (
                                                                                al_equal(tgt, "rt_err_nul") ||
                                                                                (
                                                                                  al_equal(tgt, "rt_err_io") ||
                                                                                  (
                                                                                    al_equal(tgt, "rt_err_f64_int") ||
                                                                                    (al_equal(tgt, "rt_err_arena_depth") || al_equal(tgt, "rt_err_catch_depth"))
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
  );
}

/**
 * True when `ir` satisfies `mir-nhr` self-recursive non-allocating rules: zero TC alloc/catch writes, zero `r12`/`r13`,
 * and every `(9 tgt)` call strictly targets `fn-lbl` or an audited `mir-nhr` fatal trap.
 */
// local
function xaBeX64CrfSelfNogcScan(xs: unknown, fnLbl: string): boolean {
  if ((xs === null)) {
    return true;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((op === 53n) ||
      (op === 54n) ||
      (op === 55n) ||
      (op === 243n) ||
      (op === 244n) ||
      (op === 59n) ||
      (op === 60n) ||
      (op === 177n) ||
      (op === 178n))) {
      return null;
    } else if ((((op === 71n) || (op === 150n)) &&
      numberp(nth(1n, ins)) &&
      ((nth(1n, ins) === 208n) || (nth(1n, ins) === 70016n) || (nth(1n, ins) === 70024n)))) {
      return null;
    } else if ((op === 9n)) {
      const tgt = nth(1n, ins);
      if ((stringp(tgt) && (al_equal(tgt, fnLbl) || al_truthy(xaBeX64CrfNhrFatalTrapP(tgt))))) {
        return xaBeX64CrfSelfNogcScan(tail(xs), fnLbl);
      } else {
        return null;
      }
    } else {
      return xaBeX64CrfSelfNogcScan(tail(xs), fnLbl);
    }
  }
}

/**
 * Reachability walk checking that `want-epi` (`t` = post-prologue body, `nil` = pre-prologue shrink-wrap prefix)
 * reaches ONLY matching exits (matched epilogues iff `want-epi`, bare `(21)` iff `not want-epi`), never calls `(9 ...)`
 * before `(18 5)` (preserving 16-byte stack alignment), and never re-enters `(18 5)`.
 */
// local
function xaBeX64CrfExitsWl(xs: unknown, wl: unknown, seen: unknown, tails: unknown, saves: unknown, wantEpi: boolean, fuel: bigint): boolean {
  if ((fuel <= 0n)) {
    return null;
  } else if ((xs === null)) {
    if ((wl === null)) {
      return true;
    } else {
      return xaBeX64CrfExitsWl(head(wl), tail(wl), seen, tails, saves, wantEpi, al_wrap((fuel - 1n)));
    }
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (al_equal(ins, [18n, 5n])) {
      if (al_truthy(wantEpi)) {
        return null;
      } else if ((wl === null)) {
        return true;
      } else {
        return xaBeX64CrfExitsWl(head(wl), tail(wl), seen, tails, saves, wantEpi, al_wrap((fuel - 1n)));
      }
    } else if (((!al_truthy(wantEpi)) && (op === 9n))) {
      return null;
    } else if (al_truthy((() => {
      const em = xaBeX64CrfMatchEpi(xs, saves);
      return al_bool((!(em === null)));
    })())) {
      if ((!al_truthy(wantEpi))) {
        return null;
      } else if ((wl === null)) {
        return true;
      } else {
        return xaBeX64CrfExitsWl(head(wl), tail(wl), seen, tails, saves, wantEpi, al_wrap((fuel - 1n)));
      }
    } else if ((op === 21n)) {
      if (al_truthy(wantEpi)) {
        return null;
      } else if ((wl === null)) {
        return true;
      } else {
        return xaBeX64CrfExitsWl(head(wl), tail(wl), seen, tails, saves, wantEpi, al_wrap((fuel - 1n)));
      }
    } else if ((((op === 7n) || (op === 8n)) && tails.has(nth(1n, ins)))) {
      const lbl = nth(1n, ins);
      if (seen.has(lbl)) {
        if ((wl === null)) {
          return true;
        } else {
          return xaBeX64CrfExitsWl(head(wl), tail(wl), seen, tails, saves, wantEpi, al_wrap((fuel - 1n)));
        }
      } else {
        return xaBeX64CrfExitsWl((tails.get(lbl) ?? null), wl, mapPut(seen, lbl, true), tails, saves, wantEpi, al_wrap((fuel - 1n)));
      }
    } else if (((op === 7n) || (op === 8n) || (op === 75n))) {
      if ((wl === null)) {
        return true;
      } else {
        return xaBeX64CrfExitsWl(head(wl), tail(wl), seen, tails, saves, wantEpi, al_wrap((fuel - 1n)));
      }
    } else if ((((op === 5n) || (op === 6n)) && tails.has(nth(2n, ins)))) {
      const lbl = nth(2n, ins);
      if (seen.has(lbl)) {
        return xaBeX64CrfExitsWl(tail(xs), wl, seen, tails, saves, wantEpi, al_wrap((fuel - 1n)));
      } else {
        return xaBeX64CrfExitsWl(tail(xs), cons((tails.get(lbl) ?? null), wl), mapPut(seen, lbl, true), tails, saves, wantEpi, al_wrap((fuel - 1n)));
      }
    } else if ((op === 0n)) {
      const lbl = nth(1n, ins);
      if (seen.has(lbl)) {
        if ((wl === null)) {
          return true;
        } else {
          return xaBeX64CrfExitsWl(head(wl), tail(wl), seen, tails, saves, wantEpi, al_wrap((fuel - 1n)));
        }
      } else {
        return xaBeX64CrfExitsWl(tail(xs), wl, mapPut(seen, lbl, true), tails, saves, wantEpi, al_wrap((fuel - 1n)));
      }
    } else {
      return xaBeX64CrfExitsWl(tail(xs), wl, seen, tails, saves, wantEpi, al_wrap((fuel - 1n)));
    }
  }
}

/** Find the instruction tail immediately after the matched prologue `(18 5) ...`, or nil. */
// local
function xaBeX64CrfAfterPro(xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_equal(head(xs), [18n, 5n])) {
    const pm = xaBeX64CrfMatchPro(xs);
    if ((pm === null)) {
      return null;
    } else {
      return tail(pm);
    }
  } else {
    return xaBeX64CrfAfterPro(tail(xs));
  }
}

/** True when `ir` is eligible for SysV self-recursive zero-alloc push/pop compaction (disjoint pre/post exits, no r12/r13). */
export function xaBeX64CrfSelfNogcOkP(ir: unknown, saves: unknown, usedCs: bigint, hasTrapJmp: unknown): boolean {
  return (
    (!al_truthy(hasTrapJmp))
      ? (
        ((usedCs & 12288n) === 0n)
          ? (
            (!al_truthy(xaBeX64CrfHasHeapP(saves)))
              ? (
                pairp(ir)
                  ? (
                    (head(head(ir)) === 0n)
                      ? (
                        stringp(nth(1n, head(ir)))
                          ? (
                            al_truthy(xaBeX64CrfSelfNogcScan(ir, nth(1n, head(ir))))
                              ? (() => {
                                const after = xaBeX64CrfAfterPro(ir);
                                const tails = xaBeX64PpLblTails(ir, new Map());
                                return (
                                  (!(after === null))
                                    ? (
                                      al_truthy(xaBeX64CrfExitsWl(ir, null, new Map(), tails, saves, null, 2048n))
                                        ? xaBeX64CrfExitsWl(after, null, new Map(), tails, saves, true, 2048n)
                                        : null
                                    )
                                    : null
                                );
                              })()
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

/** Run final x86-64 MIR polish passes (`inv-br` -> `hoist-bt-mask` -> `demote-movsxd-rx32` -> `reloc-bridge` -> `thread-cmp-jmp` -> `align-back-loops`). */
export function xaBeX64PpHoistBtMaskEx(ir: unknown, noMvRetP: unknown, relocOkP: unknown): unknown {
  const ir0 = xaBeX64PpInvBrRw(ir, null);
  const hbm = (
    (!al_truthy(xaBeX64PpHbmHasBtP(ir0)))
      ? cons(ir0, null)
      : (() => {
        const refM = xaBeX64CollectRefLbls(ir0, new Map());
        const pro = xaBeX64PpHbmPro(ir0, 0n, refM, null, new Map(), new Map(), 0n);
        if ((pro === null)) {
          return cons(ir0, null);
        } else {
          const pfx = nth(0n, pro);
          const sm = nth(1n, pro);
          const rest = nth(2n, pro);
          const cm = nth(3n, pro);
          const pwM = nth(4n, pro);
          const sp = xaBeX64LvSplit(
            ir0,
            refM,
            null,
            0n,
            null,
            null,
            null,
            al_bool((!al_truthy(noMvRetP))),
            null,
            new Map()
          );
          const blksRaw = nth(0n, sp);
          const lblToBid = nth(1n, sp);
          const retMask = (al_truthy(nth(2n, sp)) ? 61759n : (al_eq(noMvRetP, sym("sr1")) ? 61497n : 61501n));
          const retBlk = (al_truthy(nth(2n, sp)) ? 263n : (al_eq(noMvRetP, sym("sr1")) ? 0n : 4n));
          const blks = ((blksRaw === null) ? null : xaBeX64LvPrepBlks(blksRaw, lblToBid, null, retMask, null));
          const liveInM = ((blks === null) ? null : xaBeX64LvSolve(blks, al_len(blks)));
          if ((liveInM === null)) {
            return cons(ir0, null);
          } else {
            const sc = xaBeX64PpHbmScan(rest, sm, cm, lblToBid, liveInM, retMask, (pwM | retBlk), retBlk, 0n, new Map());
            if (((sc === null) || (al_len(nth(1n, sc)) === 0n))) {
              return cons(ir0, [lblToBid, liveInM, retMask, -1n]);
            } else {
              const bk = xaBeX64PpHbmBestK(mapKeys(nth(1n, sc)), nth(1n, sc), null, 0n);
              const kv = ((bk === null) ? null : head(bk));
              const bc = ((bk === null) ? 0n : tail(bk));
              const fr = ((kv === null) ? -1n : xaBeX64PpHbmPickReg([14n, 15n, 3n, 12n, 13n], sm, nth(0n, sc)));
              const cr = (
                ((fr < 0n) && (!(kv === null)) && (bc >= 5n) && (al_wrap((2n * bc)) > nth(3n, sc)))
                  ? xaBeX64PpHbmPickReg([3n, 14n, 15n, 12n, 13n, 0n, 1n, 2n, 8n, 9n, 10n], cm, nth(2n, sc))
                  : -1n
              );
              const kreg = ((fr >= 0n) ? fr : cr);
              const cval = (((fr < 0n) && (cr >= 0n)) ? (cm.get(cr) ?? null) : null);
              if ((kreg < 0n)) {
                return cons(ir0, [lblToBid, liveInM, retMask, -1n]);
              } else {
                return cons(
                  xaRevPrepend(
                    xaBeX64PpHbmReplaceInit(pfx, kreg, kv, cval),
                    xaBeX64PpHbmRw(rest, kreg, kv, cval, lblToBid, liveInM, retMask, null)
                  ),
                  [lblToBid, liveInM, retMask, kreg]
                );
              }
            }
          }
        }
      })()
  );
  const irDm0 = xaBeX64PpDemoteMovsxdRx32Ex(head(hbm), noMvRetP, tail(hbm));
  const sldR = (
    al_eq(relocOkP, sym("o2"))
      ? xaBeX64PpSinkLd32CmpEx(irDm0, noMvRetP, tail(hbm))
      : cons(irDm0, tail(hbm))
  );
  const irSld = head(sldR);
  const irLc = (
    al_eq(relocOkP, sym("o2"))
      ? xaBeX64PpLcStlf(irSld, noMvRetP, (al_eq(irSld, irDm0) ? tail(sldR) : null))
      : irSld
  );
  const irDm1 = (
    al_truthy(relocOkP)
      ? xaBeX64PpCmovStlfFwd(irLc, noMvRetP, ((al_eq(irLc, irSld) && al_eq(irSld, irDm0)) ? tail(hbm) : null))
      : irLc
  );
  const irDm = xaBeX64PpThreadCmpJmp(irDm1);
  const irRb = (al_truthy(relocOkP) ? xaBeX64PpRelocBridge(irDm) : irDm);
  return xaBeX64PpAlignBackLoopsEx(irRb, al_eq(relocOkP, sym("o2")));
}

export function xaBeX64PpHoistBtMask(ir: unknown, noMvRetP: unknown): unknown {
  return xaBeX64PpHoistBtMaskEx(ir, noMvRetP, null);
}

export function xaBeX64PpDm120LblMap(xs: unknown, m: unknown): unknown {
  if ((xs === null)) {
    return m;
  } else {
    const ins = head(xs);
    return xaBeX64PpDm120LblMap(tail(xs), (
      ((head(ins) === 0n) && al_truthy(xaBeX64PeepLocalLblP(nth(1n, ins))))
        ? mapPut(m, nth(1n, ins), tail(xs))
        : m
    ));
  }
}

/**
 * True when `d` is dead at `xs`: either proven dead by `xa-be-x64-pp-r2-dead-sr-p`, or `d == 0` (`%rax`)
 * immediately before a direct Alien `xfn_` call (never varargs; never reads `%rax` on entry; overwrites `%rax`).
 */
// local
function xaBeX64PpDm120DeadP(d: bigint, xs: unknown, ltM: unknown, noMvRetP: unknown): boolean {
  return al_or(
    xaBeX64PpR2DeadSrP(d, xs, ltM, noMvRetP, 96n),
    () => (
      (d === 0n)
        ? (
          pairp(xs)
            ? (() => {
              const i0 = head(xs);
              const o0 = head(i0);
              const cIns = ((o0 === 9n) ? i0 : (((o0 === 1n) && (!(nth(2n, i0) === 0n)) && pairp(tail(xs)) && (head(head(tail(xs))) === 9n)) ? head(tail(xs)) : null));
              return (
                (!(cIns === null))
                  ? (
                    stringp(nth(1n, cIns))
                      ? ((al_len(nth(1n, cIns)) >= 4n) ? stringEqAt(nth(1n, cIns), 0n, "xfn_") : null)
                      : null
                  )
                  : null
              );
            })()
            : null
        )
        : null
    )
  );
}

/**
 * True when `d` is only read in low-32-bit positions (`43`/`136` value operand) across a straight-line window `k`
 * of non-clobbering 32-bit loads/stores and is dead afterwards (demotes interleaved 2-load/2-store swaps!).
 */
// local
function xaBeX64PpDm120Low32WinP(d: bigint, xs: unknown, k: bigint, ltM: unknown, noMvRetP: unknown, seen: unknown): boolean {
  if ((al_truthy(seen) && al_truthy(xaBeX64PpDm120DeadP(d, xs, ltM, noMvRetP)))) {
    return true;
  } else if (((xs === null) || (k <= 0n))) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((op === 43n) && (!(nth(1n, ins) === d)) && (!(nth(2n, ins) === d)))) {
      return xaBeX64PpDm120Low32WinP(d, tail(xs), al_wrap((k - 1n)), ltM, noMvRetP, (al_truthy(seen) ? seen : al_bool((nth(3n, ins) === d))));
    } else if (((op === 136n) && (!(nth(1n, ins) === d)))) {
      return xaBeX64PpDm120Low32WinP(d, tail(xs), al_wrap((k - 1n)), ltM, noMvRetP, (al_truthy(seen) ? seen : al_bool((nth(3n, ins) === d))));
    } else if ((((op === 120n) || (op === 42n)) &&
      (!(nth(1n, ins) === d)) &&
      (!(nth(2n, ins) === d)) &&
      (!(nth(3n, ins) === d)))) {
      return xaBeX64PpDm120Low32WinP(d, tail(xs), al_wrap((k - 1n)), ltM, noMvRetP, seen);
    } else if (((op === 135n) && (!(nth(1n, ins) === d)) && (!(nth(2n, ins) === d)))) {
      return xaBeX64PpDm120Low32WinP(d, tail(xs), al_wrap((k - 1n)), ltM, noMvRetP, seen);
    } else {
      return null;
    }
  }
}

/**
 * True when `d` is consumed solely by a zero-testing `or` chain (`(25 a b)` -> `[(25 ...)]` -> `[(28 a a)]` -> `(5|6 "e"|"ne" L)`)
 * across up to `k` non-clobbering 32-bit loads, with every `or`-accumulated reg & RFLAGS dead on both exits.
 * Bit-exact: `(sext32(x) | y) == 0 <=> (zext32(x) | y) == 0` when `y`'s high 32 bits match `0` iff `y == 0` (true for all zext32/sext32)!
 */
// local
function xaBeX64PpDm120Or0P(d: bigint, xs: unknown, k: bigint, ltM: unknown, noMvRetP: unknown, orDone: boolean): boolean {
  if (((xs === null) || (k <= 0n))) {
    return null;
  } else {
    const ins = head(xs);
    const r1 = tail(xs);
    const op = head(ins);
    if ((al_truthy(orDone) &&
      ((op === 5n) || (op === 6n)) &&
      (al_equal(nth(1n, ins), "e") || al_equal(nth(1n, ins), "ne")))) {
      const tl = (ltM.get(nth(2n, ins)) ?? null);
      return (
        (!(tl === null))
          ? (
            al_truthy(xaBeX64PpR2DeadSrP(d, cons(ins, r1), ltM, noMvRetP, 96n))
              ? (
                al_truthy(xaBeX64PpR2FlagsDeadLtP(r1, ltM, 16n))
                  ? xaBeX64PpR2FlagsDeadLtP(tl, ltM, 16n)
                  : null
              )
              : null
          )
          : null
      );
    } else if ((al_truthy(orDone) && (op === 28n) && (nth(1n, ins) === d) && (nth(2n, ins) === d))) {
      return xaBeX64PpDm120Or0P(d, r1, al_wrap((k - 1n)), ltM, noMvRetP, true);
    } else if (((op === 25n) &&
      ((nth(1n, ins) === d) || (nth(2n, ins) === d)) &&
      (!(nth(1n, ins) === 4n)) &&
      (!(nth(1n, ins) === 5n)))) {
      const dst = nth(1n, ins);
      return (
        al_truthy(((dst === d) ? true : xaBeX64PpR2DeadSrP(d, r1, ltM, noMvRetP, 96n)))
          ? xaBeX64PpDm120Or0P(dst, r1, al_wrap((k - 1n)), ltM, noMvRetP, true)
          : null
      );
    } else if ((((op === 120n) || (op === 42n)) &&
      (!(nth(1n, ins) === d)) &&
      (!(nth(2n, ins) === d)) &&
      (!(nth(3n, ins) === d)))) {
      return xaBeX64PpDm120Or0P(d, r1, al_wrap((k - 1n)), ltM, noMvRetP, orDone);
    } else if ((((op === 135n) || (op === 261n)) && (!(nth(1n, ins) === d)) && (!(nth(2n, ins) === d)))) {
      return xaBeX64PpDm120Or0P(d, r1, al_wrap((k - 1n)), ltM, noMvRetP, orDone);
    } else {
      return null;
    }
  }
}

/**
 * Helper for `dm120` Case (C): true when `xs` starts with `(28 d d | 10 d K)` (`0 <= K <= 2^31-1`) + `(5 "e"|"ne" L)`
 * with flags dead and `d` dead (or low-32-store-only) on both exits.
 */
// local
function xaBeX64PpDm120CP(d: bigint, xs: unknown, ltM: unknown, noMvRetP: unknown): boolean {
  if (((!pairp(xs)) || (!pairp(tail(xs))))) {
    return null;
  } else {
    const i1 = head(xs);
    const i2 = head(tail(xs));
    const r2 = tail(tail(xs));
    const o1 = head(i1);
    const o2 = head(i2);
    return (
      (o2 === 5n)
        ? (
          (al_equal(nth(1n, i2), "e") || al_equal(nth(1n, i2), "ne"))
            ? (
              (((o1 === 28n) && (nth(1n, i1) === d) && (nth(2n, i1) === d)) ||
                ((o1 === 10n) &&
                  (nth(1n, i1) === d) &&
                  numberp(nth(2n, i1)) &&
                  (!(f64p(nth(2n, i1)))) &&
                  (nth(2n, i1) >= 0n) &&
                  (nth(2n, i1) <= 2147483647n)))
                ? (() => {
                  const tl = (ltM.get(nth(2n, i2)) ?? null);
                  return (
                    (!(tl === null))
                      ? (
                        al_truthy(xaBeX64PpR2FlagsDeadLtP(r2, ltM, 16n))
                          ? (
                            al_truthy(xaBeX64PpR2FlagsDeadLtP(tl, ltM, 16n))
                              ? al_or(
                                xaBeX64PpR2DeadSrP(d, cons(i2, r2), ltM, noMvRetP, 96n),
                                () => (
                                  al_truthy(xaBeX64PpR2DeadSrP(d, tl, ltM, noMvRetP, 96n))
                                    ? xaBeX64PpDm120Low32WinP(d, r2, 2n, ltM, noMvRetP, null)
                                    : null
                                )
                              )
                              : null
                          )
                          : null
                      )
                      : null
                  );
                })()
                : null
            )
            : null
        )
        : null
    );
  }
}

/**
 * Helper for `dm120` Case (C2): skip one independent `(22|10|28) + (5 cc L0)` (with `d` untouched and dead at `L0`)
 * before a Case (C) test/cmp on `d`, plus Case (F): optional `(0 L)` followed by `(145 32 d2 d)` (`sext32`, reads only low 32b).
 */
// local
function xaBeX64PpDm120ExtP(d: bigint, r1: unknown, ltM: unknown, noMvRetP: unknown): boolean {
  const i1 = head(r1);
  const i2 = head(tail(r1));
  const r2 = tail(tail(r1));
  const o1 = head(i1);
  const o2 = head(i2);
  return al_or(
    (
      (o2 === 5n)
        ? (
          ((((o1 === 22n) || (o1 === 28n)) && (!(nth(1n, i1) === d)) && (!(nth(2n, i1) === d))) ||
            ((o1 === 10n) && (!(nth(1n, i1) === d))))
            ? (() => {
              const tl0 = (ltM.get(nth(2n, i2)) ?? null);
              return (
                (!(tl0 === null))
                  ? (
                    al_truthy(xaBeX64PpR2DeadSrP(d, tl0, ltM, noMvRetP, 96n))
                      ? xaBeX64PpDm120CP(d, r2, ltM, noMvRetP)
                      : null
                  )
                  : null
              );
            })()
            : null
        )
        : null
    ),
    () => (() => {
      const nx = ((o1 === 0n) ? i2 : i1);
      const rn = ((o1 === 0n) ? r2 : tail(r1));
      return (
        (head(nx) === 145n)
          ? (
            (nth(1n, nx) === 32n)
              ? (
                (nth(3n, nx) === d)
                  ? ((nth(2n, nx) === d) ? true : xaBeX64PpR2DeadSrP(d, rn, ltM, noMvRetP, 96n))
                  : null
              )
              : null
          )
          : null
      );
    })()
  );
}

// local
function xaBeX64PpDm120OkP(d: bigint, r1: unknown, ltM: unknown, noMvRetP: unknown): boolean {
  if (((d === 4n) || (d === 5n) || (!pairp(r1)) || (!pairp(tail(r1))))) {
    return null;
  } else {
    const i1 = head(r1);
    const i2 = head(tail(r1));
    const r2 = tail(tail(r1));
    const o1 = head(i1);
    const o2 = head(i2);
    if (((o1 === 263n) &&
      (nth(2n, i1) === d) &&
      (!(nth(1n, i1) === d)) &&
      (o2 === 5n) &&
      (al_equal(nth(1n, i2), "b") || al_equal(nth(1n, i2), "ae")))) {
      const tl1 = (ltM.get(nth(2n, i2)) ?? null);
      return (
        (!(tl1 === null))
          ? (
            al_truthy(xaBeX64PpR2DeadSrP(d, tl1, ltM, noMvRetP, 96n))
              ? al_or(
                xaBeX64PpR2DeadSrP(d, r2, ltM, noMvRetP, 96n),
                () => (
                  pairp(r2)
                    ? (
                      pairp(tail(r2))
                        ? (() => {
                          const c3 = head(r2);
                          const j3 = head(tail(r2));
                          const r3 = tail(tail(r2));
                          const tl2 = ((head(j3) === 5n) ? (ltM.get(nth(2n, j3)) ?? null) : null);
                          return (
                            (head(c3) === 10n)
                              ? (
                                (nth(1n, c3) === d)
                                  ? (
                                    numberp(nth(2n, c3))
                                      ? (
                                        (!(f64p(nth(2n, c3))))
                                          ? (
                                            (nth(2n, c3) >= 0n)
                                              ? (
                                                (nth(2n, c3) <= 2147483647n)
                                                  ? (
                                                    (head(j3) === 5n)
                                                      ? (
                                                        (al_equal(nth(1n, j3), "e") || al_equal(nth(1n, j3), "ne"))
                                                          ? (
                                                            (!(tl2 === null))
                                                              ? (
                                                                al_truthy(xaBeX64PpR2DeadSrP(d, cons(j3, r3), ltM, noMvRetP, 96n))
                                                                  ? (
                                                                    al_truthy(xaBeX64PpR2FlagsDeadLtP(r3, ltM, 16n))
                                                                      ? xaBeX64PpR2FlagsDeadLtP(tl2, ltM, 16n)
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
                        })()
                        : null
                    )
                    : null
                )
              )
              : null
          )
          : null
      );
    } else if ((((o1 === 31n) || (o1 === 32n) || (o1 === 33n)) &&
      (nth(1n, i1) === d) &&
      (((o2 === 43n) && (nth(3n, i2) === d) && (!(nth(1n, i2) === d)) && (!(nth(2n, i2) === d))) ||
        ((o2 === 136n) && (nth(3n, i2) === d) && (!(nth(1n, i2) === d)))) &&
      al_truthy(xaBeX64PpR2DeadSrP(d, r2, ltM, noMvRetP, 96n)) &&
      al_truthy(xaBeX64PpR2FlagsDeadLtP(r2, ltM, 16n)))) {
      return true;
    } else if (al_truthy(xaBeX64PpDm120CP(d, r1, ltM, noMvRetP))) {
      return true;
    } else if (al_truthy(xaBeX64PpDm120ExtP(d, r1, ltM, noMvRetP))) {
      return true;
    } else if (al_truthy(xaBeX64PpDm120Low32WinP(d, r1, 4n, ltM, noMvRetP, null))) {
      return true;
    } else if (al_truthy(xaBeX64PpDm120Or0P(d, r1, 5n, ltM, noMvRetP, null))) {
      return true;
    } else {
      return null;
    }
  }
}

/**
 * Demote `op 120` (`movsxd r64, dword [b+i*4+d]`) -> zero-extending `op 42` (`mov r32, dword [b+i*4+d]`)
 * whenever `d`'s upper 32 bits are provably unobservable (Patterns A/B/C/D), eliminating Zen 4's ~12-cycle
 * 32->64 sign-extending STLF replay stall with ZERO extra instructions!
 * R21-2: Parallelize 32-bit in-place `+1` overflow checks & break serial copy chains:
 *   (1) `(135 d b o) (145 32 d d) (11 d 1) (10 d 2147483647) (5 "g" L) [(0 Lmid-unref)] (136 b o d)` with `d` & flags
 *       dead at `L` and after `(136 b o d)` -> `(135 d b o) (10 d 2147483647) (5 "e" L) (11 d 1) (136 b o d)`.
 *   (2) `(1 b a) (1 c b)` -> `(1 b a) (1 c a)`, and `(1 b a) (10 b K)` -> `(1 b a) (10 a K)` (breaks serial chains!).
 * R24-3: Exact 32-bit `add32-ri` (`op 266`) + `jo` overflow-check fusion for in-place `i32` `+K` (`1 <= K <= 127`)
 * increments on `[b+o]` (eliminates `movslq` + 7-byte `cmp $0x7fffffff` while preserving exact `INT32_MAX` trap).
 */
// local
function xaBeX64PpI32IncTry(xs: unknown, ltM: unknown, refM: unknown, hasInd: boolean, noMvRetP: unknown): unknown {
  if (((xs === null) ||
    (tail(xs) === null) ||
    (tail(tail(xs)) === null) ||
    (tail(tail(tail(xs))) === null) ||
    (tail(tail(tail(tail(xs)))) === null))) {
    return null;
  } else {
    const i0 = head(xs);
    const i1 = head(tail(xs));
    const i2 = nth(2n, xs);
    const i3 = nth(3n, xs);
    const i4 = nth(4n, xs);
    const t5 = tail(tail(tail(tail(tail(xs)))));
    if (((head(i0) === 135n) &&
      pairp(t5) &&
      al_truthy((() => {
        const skipL = (
          (!al_truthy(hasInd))
            ? (
              pairp(tail(t5))
                ? (
                  (head(head(t5)) === 0n)
                    ? (
                      al_truthy(xaBeX64PeepLocalLblP(nth(1n, head(t5))))
                        ? al_bool((!(refM.has(nth(1n, head(t5))))))
                        : null
                    )
                    : null
                )
                : null
            )
            : null
        );
        const i5 = (al_truthy(skipL) ? head(tail(t5)) : head(t5));
        const rest = (al_truthy(skipL) ? tail(tail(t5)) : tail(t5));
        const d = nth(1n, i0);
        const b = nth(2n, i0);
        const o = nth(3n, i0);
        return (
          (!(d === 4n))
            ? (
              (!(d === 5n))
                ? (
                  (!(d === b))
                    ? (
                      al_equal(i1, [145n, 32n, d, d])
                        ? (
                          (head(i2) === 11n)
                            ? (
                              (nth(1n, i2) === d)
                                ? (
                                  numberp(nth(2n, i2))
                                    ? (
                                      (!(f64p(nth(2n, i2))))
                                        ? (
                                          (nth(2n, i2) >= 1n)
                                            ? (
                                              (nth(2n, i2) <= 127n)
                                                ? (
                                                  al_equal(i3, [10n, d, 2147483647n])
                                                    ? (
                                                      (head(i4) === 5n)
                                                        ? (
                                                          al_equal(nth(1n, i4), "g")
                                                            ? (
                                                              al_equal(i5, [136n, b, o, d])
                                                                ? (() => {
                                                                  const tl = (ltM.get(nth(2n, i4)) ?? null);
                                                                  return (
                                                                    (!(tl === null))
                                                                      ? (
                                                                        al_truthy(xaBeX64PpR2DeadSrP(d, tl, ltM, noMvRetP, 96n))
                                                                          ? (
                                                                            al_truthy(xaBeX64PpR2FlagsDeadLtP(tl, ltM, 16n))
                                                                              ? (
                                                                                al_truthy(xaBeX64PpR2DeadSrP(d, rest, ltM, noMvRetP, 96n))
                                                                                  ? xaBeX64PpR2FlagsDeadLtP(rest, ltM, 16n)
                                                                                  : null
                                                                              )
                                                                              : null
                                                                          )
                                                                          : null
                                                                      )
                                                                      : null
                                                                  );
                                                                })()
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
      })()))) {
      const skipL = (
        (!al_truthy(hasInd))
          ? (
            pairp(tail(t5))
              ? (
                (head(head(t5)) === 0n)
                  ? (
                    al_truthy(xaBeX64PeepLocalLblP(nth(1n, head(t5))))
                      ? al_bool((!(refM.has(nth(1n, head(t5))))))
                      : null
                  )
                  : null
              )
              : null
          )
          : null
      );
      const i5 = (al_truthy(skipL) ? head(tail(t5)) : head(t5));
      const rest = (al_truthy(skipL) ? tail(tail(t5)) : tail(t5));
      return cons([i0, [266n, nth(1n, i0), nth(2n, i2)], [5n, "o", nth(2n, i4)], i5], rest);
    } else if (((head(i0) === 135n) &&
      al_truthy((() => {
        const d = nth(1n, i0);
        const b = nth(2n, i0);
        const o = nth(3n, i0);
        return (
          (!(d === 4n))
            ? (
              (!(d === 5n))
                ? (
                  (!(d === b))
                    ? (
                      al_equal(i1, [10n, d, 2147483647n])
                        ? (
                          (head(i2) === 5n)
                            ? (
                              al_equal(nth(1n, i2), "e")
                                ? (
                                  al_equal(i3, [11n, d, 1n])
                                    ? (
                                      al_equal(i4, [136n, b, o, d])
                                        ? (() => {
                                          const tl = (ltM.get(nth(2n, i2)) ?? null);
                                          return (
                                            (!(tl === null))
                                              ? (
                                                al_truthy(xaBeX64PpR2DeadSrP(d, tl, ltM, noMvRetP, 96n))
                                                  ? (
                                                    al_truthy(xaBeX64PpR2FlagsDeadLtP(tl, ltM, 16n))
                                                      ? (
                                                        al_truthy(xaBeX64PpR2DeadSrP(d, t5, ltM, noMvRetP, 96n))
                                                          ? xaBeX64PpR2FlagsDeadLtP(t5, ltM, 16n)
                                                          : null
                                                      )
                                                      : null
                                                  )
                                                  : null
                                              )
                                              : null
                                          );
                                        })()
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
      })()))) {
      return cons([i0, [266n, nth(1n, i0), 1n], [5n, "o", nth(2n, i2)], i4], t5);
    } else {
      return null;
    }
  }
}

/**
 * R24-3B: Exact 32-bit `add32-ri` (`op 266`) + `jo` fusion for indexed `i32` `-1` decrements (also folding trailing
 * `cmp d, 1; je/jne L2` into the zero flag already set by `addl $-1, d32`, preserved across `jo` and `movl`!).
 */
// local
function xaBeX64PpI32DecTry(xs: unknown, ltM: unknown, noMvRetP: unknown): unknown {
  if (((xs === null) ||
    (tail(xs) === null) ||
    (tail(tail(xs)) === null) ||
    (tail(tail(tail(xs))) === null) ||
    (tail(tail(tail(tail(xs)))) === null))) {
    return null;
  } else {
    const i0 = head(xs);
    const i1 = head(tail(xs));
    const i2 = nth(2n, xs);
    const i3 = nth(3n, xs);
    const i4 = nth(4n, xs);
    const r5 = tail(tail(tail(tail(tail(xs)))));
    if (((head(i0) === 120n) &&
      (head(i1) === 14n) &&
      (head(i2) === 10n) &&
      (head(i3) === 5n) &&
      (head(i4) === 43n) &&
      al_truthy((() => {
        const d = nth(1n, i0);
        const b = nth(2n, i0);
        const ix = nth(3n, i0);
        const disp = xaIdxDisp(i0);
        const r = nth(1n, i1);
        return (
          al_bool((!(d === 4n))) &&
          (
            al_bool((!(d === 5n))) &&
            (
              al_bool((!(r === 4n))) &&
              (
                al_bool((!(r === 5n))) &&
                (
                  al_bool((!(d === b))) &&
                  (
                    al_bool((!(d === ix))) &&
                    (
                      al_bool((!(r === d))) &&
                      (
                        al_bool((!(r === b))) &&
                        (
                          al_bool((!(r === ix))) &&
                          (
                            al_bool((nth(2n, i1) === d)) &&
                            (
                              al_equal(nth(3n, i1), -1n) &&
                              (
                                al_bool((nth(1n, i2) === r)) &&
                                (
                                  al_equal(nth(2n, i2), -2147483648n) &&
                                  (
                                    al_equal(nth(1n, i3), "l") &&
                                    (
                                      al_bool((nth(1n, i4) === b)) &&
                                      (
                                        al_bool((nth(2n, i4) === ix)) &&
                                        (al_bool((nth(3n, i4) === r)) && al_bool((xaIdxDisp(i4) === disp)))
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
      })()))) {
      const d = nth(1n, i0);
      const b = nth(2n, i0);
      const ix = nth(3n, i0);
      const disp = xaIdxDisp(i0);
      const r = nth(1n, i1);
      const tl = (ltM.get(nth(2n, i3)) ?? null);
      const stD = ((xaListLen(i4) === 5n) ? [43n, b, ix, d, nth(4n, i4)] : [43n, b, ix, d]);
      const trOk = (
        (!(tl === null))
          ? (
            al_truthy(xaBeX64PpR2DeadSrP(d, tl, ltM, noMvRetP, 96n))
              ? (
                al_truthy(xaBeX64PpR2DeadSrP(r, tl, ltM, noMvRetP, 96n))
                  ? xaBeX64PpR2FlagsDeadLtP(tl, ltM, 16n)
                  : null
              )
              : null
          )
          : null
      );
      if ((!al_truthy(trOk))) {
        return null;
      } else {
        if ((pairp(r5) &&
          pairp(tail(r5)) &&
          al_equal(head(r5), [10n, d, 1n]) &&
          (head(head(tail(r5))) === 5n) &&
          (al_equal(nth(1n, head(tail(r5))), "e") || al_equal(nth(1n, head(tail(r5))), "ne")) &&
          al_truthy((() => {
            const j2 = head(tail(r5));
            const r7 = tail(tail(r5));
            const tl2 = (ltM.get(nth(2n, j2)) ?? null);
            return (
              (!(tl2 === null))
                ? (
                  al_truthy(xaBeX64PpR2DeadSrP(d, tl2, ltM, noMvRetP, 96n))
                    ? (
                      al_truthy(xaBeX64PpR2DeadSrP(r, tl2, ltM, noMvRetP, 96n))
                        ? (
                          al_truthy(xaBeX64PpR2FlagsDeadLtP(tl2, ltM, 16n))
                            ? (
                              al_truthy(xaBeX64PpR2DeadSrP(d, r7, ltM, noMvRetP, 96n))
                                ? (
                                  al_truthy(xaBeX64PpR2DeadSrP(r, r7, ltM, noMvRetP, 96n))
                                    ? xaBeX64PpR2FlagsDeadLtP(r7, ltM, 16n)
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
          return cons(
            [[42n, d, b, ix, disp], [266n, d, -1n], [5n, "o", nth(2n, i3)], stD, head(tail(r5))],
            tail(tail(r5))
          );
        } else if ((al_truthy(xaBeX64PpR2DeadSrP(d, r5, ltM, noMvRetP, 96n)) &&
          al_truthy(xaBeX64PpR2DeadSrP(r, r5, ltM, noMvRetP, 96n)) &&
          al_truthy(xaBeX64PpR2FlagsDeadLtP(r5, ltM, 16n)))) {
          return cons([[42n, d, b, ix, disp], [266n, d, -1n], [5n, "o", nth(2n, i3)], stD], r5);
        } else {
          return null;
        }
      }
    } else {
      return null;
    }
  }
}

/**
 * Forward copy `(1 b a)` through up to `k` straight-line instructions that do not modify `a` or `b`,
 * replacing reads of `b` in `(1 c b)`, `(10 b K)`, `(28 b b)`, `(34|35|36)`-transparent ops with `a`;
 * returns updated suffix `(cons chg new-r1)`. If `b` is dead in `new-r1`, the caller drops `(1 b a)`!
 */
// local
function xaBeX64PpCpRwWin(b: bigint, a: bigint, xs: unknown, k: bigint, acc: unknown, chg: unknown): unknown {
  if (((xs === null) || (k <= 0n))) {
    return cons(chg, xaRevPrepend(acc, xs));
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((op === 1n) &&
      (nth(2n, ins) === b) &&
      (!(nth(1n, ins) === a)) &&
      (!(nth(1n, ins) === b)) &&
      (!(nth(1n, ins) === 4n)) &&
      (!(nth(1n, ins) === 5n)))) {
      return xaBeX64PpCpRwWin(b, a, tail(xs), al_wrap((k - 1n)), cons([1n, nth(1n, ins), a], acc), true);
    } else if (((op === 10n) && (nth(1n, ins) === b))) {
      return xaBeX64PpCpRwWin(b, a, tail(xs), al_wrap((k - 1n)), cons([10n, a, nth(2n, ins)], acc), true);
    } else if (((op === 22n) && ((nth(1n, ins) === b) || (nth(2n, ins) === b)))) {
      return xaBeX64PpCpRwWin(b, a, tail(xs), al_wrap((k - 1n)), cons(
        [22n, ((nth(1n, ins) === b) ? a : nth(1n, ins)), ((nth(2n, ins) === b) ? a : nth(2n, ins))],
        acc
      ), true);
    } else if (((op === 28n) && (nth(1n, ins) === b) && (nth(2n, ins) === b))) {
      return xaBeX64PpCpRwWin(b, a, tail(xs), al_wrap((k - 1n)), cons([28n, a, a], acc), true);
    } else if ((((op === 34n) ||
        (op === 35n) ||
        (op === 36n) ||
        (op === 11n) ||
        (op === 12n) ||
        (op === 31n) ||
        (op === 32n) ||
        (op === 33n)) &&
      (!(nth(1n, ins) === a)) &&
      (!(nth(1n, ins) === b)))) {
      return xaBeX64PpCpRwWin(b, a, tail(xs), al_wrap((k - 1n)), cons(ins, acc), chg);
    } else if ((((op === 1n) || (op === 4n) || (op === 14n)) &&
      (!(nth(1n, ins) === a)) &&
      (!(nth(1n, ins) === b)) &&
      ((op === 4n) || (!(nth(2n, ins) === b))))) {
      return xaBeX64PpCpRwWin(b, a, tail(xs), al_wrap((k - 1n)), cons(ins, acc), chg);
    } else if (((op === 43n) && (!(nth(1n, ins) === b)) && (!(nth(2n, ins) === b)))) {
      if ((nth(3n, ins) === b)) {
        return xaBeX64PpCpRwWin(b, a, tail(xs), al_wrap((k - 1n)), cons(
          (
            (xaListLen(ins) === 5n)
              ? [43n, nth(1n, ins), nth(2n, ins), a, nth(4n, ins)]
              : [43n, nth(1n, ins), nth(2n, ins), a]
          ),
          acc
        ), true);
      } else {
        return xaBeX64PpCpRwWin(b, a, tail(xs), al_wrap((k - 1n)), cons(ins, acc), chg);
      }
    } else if (((op === 136n) && (!(nth(1n, ins) === b)))) {
      if ((nth(3n, ins) === b)) {
        return xaBeX64PpCpRwWin(b, a, tail(xs), al_wrap((k - 1n)), cons([136n, nth(1n, ins), nth(2n, ins), a], acc), true);
      } else {
        return xaBeX64PpCpRwWin(b, a, tail(xs), al_wrap((k - 1n)), cons(ins, acc), chg);
      }
    } else {
      return cons(chg, xaRevPrepend(acc, xs));
    }
  }
}

/** True when `lbl` appears in the leading run of `(0 Lx)` labels of `xs` (never crosses `(51)`/`(191)` align NOPs). */
// local
function xaBeX64PpInvLeadLblP(xs: unknown, lbl: unknown): boolean {
  if ((xs === null)) {
    return null;
  } else {
    const op = head(head(xs));
    if ((op === 0n)) {
      if (al_equal(nth(1n, head(xs)), lbl)) {
        return true;
      } else {
        return xaBeX64PpInvLeadLblP(tail(xs), lbl);
      }
    } else {
      return null;
    }
  }
}

/**
 * Invert conditional-over-unconditional jump `(5|6 cc L1) (7|8 L2) (0 Lx)* (0 L1)` -> `(5 inv(cc) L2) ...`
 * for local targets `L2` (preserves `fix-ext-jcc` invariant; always emits rel32 `op 5`; zero change to RFLAGS).
 */
// local
function xaBeX64PpInvBrRw(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const i0 = head(xs);
    const r1 = tail(xs);
    const o0 = head(i0);
    if ((((o0 === 5n) || (o0 === 6n)) &&
      al_truthy(xaBeX64InvertibleCcP(nth(1n, i0))) &&
      pairp(r1) &&
      ((head(head(r1)) === 7n) || (head(head(r1)) === 8n)) &&
      al_truthy(xaBeX64PeepLocalLblP(nth(1n, head(r1)))) &&
      (!(al_equal(nth(2n, i0), nth(1n, head(r1))))) &&
      al_truthy(xaBeX64PpInvLeadLblP(tail(r1), nth(2n, i0))))) {
      return xaBeX64PpInvBrRw(tail(r1), cons([5n, xaBeX64InvertCc(nth(1n, i0)), nth(1n, head(r1))], acc));
    } else {
      return xaBeX64PpInvBrRw(r1, cons(i0, acc));
    }
  }
}

/** Pick a caller-saved scratch register dead at `xs` (all rewritten sites kill `tr` before reading it, preserving `live_in`). */
// local
function xaBeX64PpPickDeadCs(cands: unknown, forbM: bigint, xs: unknown, ltM: unknown, noMvRetP: unknown, lvCtx: unknown): bigint {
  if ((cands === null)) {
    return -1n;
  } else {
    const r = head(cands);
    if ((((forbM & al_wrap((1n << (r & 63n)))) === 0n) &&
      (al_truthy(xaBeX64PpR2DeadSrP(r, xs, ltM, noMvRetP, 96n)) ||
        ((!(lvCtx === null)) &&
          (!(r === nth(3n, lvCtx))) &&
          al_truthy(xaBeX64PpHbmRegDeadP(r, xs, nth(0n, lvCtx), nth(1n, lvCtx), nth(2n, lvCtx))))))) {
      return r;
    } else {
      return xaBeX64PpPickDeadCs(tail(cands), forbM, xs, ltM, noMvRetP, lvCtx);
    }
  }
}

/**
 * Replace `(10|22 cmp) (140 cc d) (141 d)` with zero-latency `(163 d d) (10|22 cmp) (140 cc d)` (dropping `movzbl`).
 * When `d` aliases a `cmp` operand and is immediately stored by `(43|136 ... d)` then dead, uses a dead caller-saved reg `t`.
 */
// local
function xaBeX64PpSetccZTry(xs: unknown, ltM: unknown, noMvRetP: unknown, lvCtx: unknown): unknown {
  if (((xs === null) || (tail(xs) === null) || (tail(tail(xs)) === null))) {
    return null;
  } else {
    const i0 = head(xs);
    const i1 = head(tail(xs));
    const i2 = nth(2n, xs);
    const r3 = tail(tail(tail(xs)));
    const o0 = head(i0);
    if ((((o0 === 10n) || (o0 === 22n)) &&
      (head(i1) === 140n) &&
      (head(i2) === 141n) &&
      al_truthy((() => {
        const d = nth(2n, i1);
        return (al_bool((nth(1n, i2) === d)) && (al_bool((!(d === 4n))) && al_bool((!(d === 5n)))));
      })()))) {
      const d = nth(2n, i1);
      const a = nth(1n, i0);
      const b = ((o0 === 22n) ? nth(2n, i0) : -1n);
      if (((!(d === a)) && (!(d === b)))) {
        return cons([[163n, d, d], i0, i1], r3);
      } else if (pairp(r3)) {
        const i3 = head(r3);
        const r4 = tail(r3);
        const o3 = head(i3);
        const stOk = (
          (
            al_bool((o3 === 43n)) &&
            (
              al_bool((nth(3n, i3) === d)) &&
              (al_bool((!(nth(1n, i3) === d))) && al_bool((!(nth(2n, i3) === d))))
            )
          ) ||
          (al_bool((o3 === 136n)) && (al_bool((nth(3n, i3) === d)) && al_bool((!(nth(1n, i3) === d)))))
        );
        if ((al_truthy(stOk) &&
          (al_truthy(xaBeX64PpR2DeadSrP(d, r4, ltM, noMvRetP, 96n)) ||
            ((!(lvCtx === null)) &&
              (!(d === nth(3n, lvCtx))) &&
              (!(d === 11n)) &&
              al_truthy(xaBeX64PpHbmRegDeadP(d, r4, nth(0n, lvCtx), nth(1n, lvCtx), nth(2n, lvCtx))))))) {
          const fm0 = (al_wrap((1n << (d & 63n))) | al_wrap((1n << (a & 63n))));
          const fm1 = ((b >= 0n) ? (fm0 | al_wrap((1n << (b & 63n)))) : fm0);
          const fm2 = (fm1 | al_wrap((1n << (nth(1n, i3) & 63n))));
          const fm3 = ((o3 === 43n) ? (fm2 | al_wrap((1n << (nth(2n, i3) & 63n)))) : fm2);
          const fm4 = (
            ((!(lvCtx === null)) && (nth(3n, lvCtx) >= 0n))
              ? (fm3 | al_wrap((1n << (nth(3n, lvCtx) & 63n))))
              : fm3
          );
          const tr = xaBeX64PpPickDeadCs([11n, 10n, 9n, 8n, 7n, 6n, 2n, 1n, 0n], fm4, xs, ltM, noMvRetP, lvCtx);
          if ((tr < 0n)) {
            return null;
          } else {
            const ni3 = (
              (o3 === 43n)
                ? (
                  (xaListLen(i3) === 5n)
                    ? [43n, nth(1n, i3), nth(2n, i3), tr, nth(4n, i3)]
                    : [43n, nth(1n, i3), nth(2n, i3), tr]
                )
                : [136n, nth(1n, i3), nth(2n, i3), tr]
            );
            return cons([[163n, tr, tr], i0, [140n, nth(1n, i1), tr], ni3], r4);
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
 * R24-4a: Sink `(1 t s) (34 t k)` past `(10 s c) (5 "e"|"ne" L) (1 d t)` when `t` is dead at `L` & after `(1 d t)`
 * and flags are dead after `(1 d t)`, eliminating speculative shift on loop exit and one copy on every iteration.
 * Drops an intervening unreferenced local label (only when the fn has no indirect labels) so `lv-ctx` stays exact.
 */
// local
function xaBeX64PpSinkShlTry(xs: unknown, ltM: unknown, refM: unknown, hasInd: boolean, noMvRetP: unknown, lvCtx: unknown): unknown {
  if (((xs === null) ||
    (tail(xs) === null) ||
    (tail(tail(xs)) === null) ||
    (tail(tail(tail(xs))) === null) ||
    (tail(tail(tail(tail(xs)))) === null))) {
    return null;
  } else {
    const i0 = head(xs);
    const i1 = head(tail(xs));
    const i2 = nth(2n, xs);
    const i3 = nth(3n, xs);
    const t4 = tail(tail(tail(tail(xs))));
    const ulbl = (
      (!al_truthy(hasInd))
        ? (
          pairp(t4)
            ? (
              pairp(tail(t4))
                ? (
                  (head(head(t4)) === 0n)
                    ? (
                      al_truthy(xaBeX64PeepLocalLblP(nth(1n, head(t4))))
                        ? al_bool((!(refM.has(nth(1n, head(t4))))))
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
    const i4 = (al_truthy(ulbl) ? head(tail(t4)) : head(t4));
    const r5 = (al_truthy(ulbl) ? tail(tail(t4)) : tail(t4));
    if (((head(i0) === 1n) &&
      (head(i1) === 34n) &&
      (head(i2) === 10n) &&
      (head(i3) === 5n) &&
      (head(i4) === 1n) &&
      al_truthy((() => {
        const treg = nth(1n, i0);
        const s = nth(2n, i0);
        const d = nth(1n, i4);
        return (
          (!(treg === s))
            ? (
              (!(treg === 4n))
                ? (
                  (!(treg === 5n))
                    ? (
                      (!(s === 4n))
                        ? (
                          (!(s === 5n))
                            ? (
                              (!(d === 4n))
                                ? (
                                  (!(d === 5n))
                                    ? (
                                      (!(d === treg))
                                        ? (
                                          (nth(1n, i1) === treg)
                                            ? (
                                              (nth(1n, i2) === s)
                                                ? (
                                                  (nth(2n, i4) === treg)
                                                    ? (
                                                      (al_equal(nth(1n, i3), "e") || al_equal(nth(1n, i3), "ne"))
                                                        ? (() => {
                                                          const tl = (ltM.get(nth(2n, i3)) ?? null);
                                                          return (
                                                            (!(tl === null))
                                                              ? (
                                                                al_truthy(xaBeX64PpR2FlagsDeadLtP(r5, ltM, 16n))
                                                                  ? (
                                                                    al_truthy(al_or(
                                                                      xaBeX64PpR2DeadSrP(treg, tl, ltM, noMvRetP, 96n),
                                                                      () => (
                                                                        (!(lvCtx === null))
                                                                          ? (
                                                                            (!(treg === nth(3n, lvCtx)))
                                                                              ? (
                                                                                (!(treg === 11n))
                                                                                  ? xaBeX64PpHbmRegDeadP(treg, tl, nth(0n, lvCtx), nth(1n, lvCtx), nth(2n, lvCtx))
                                                                                  : null
                                                                              )
                                                                              : null
                                                                          )
                                                                          : null
                                                                      )
                                                                    ))
                                                                      ? al_or(
                                                                        xaBeX64PpR2DeadSrP(treg, r5, ltM, noMvRetP, 96n),
                                                                        () => (
                                                                          (!(lvCtx === null))
                                                                            ? (
                                                                              (!(treg === nth(3n, lvCtx)))
                                                                                ? (
                                                                                  (!(treg === 11n))
                                                                                    ? xaBeX64PpHbmRegDeadP(treg, r5, nth(0n, lvCtx), nth(1n, lvCtx), nth(2n, lvCtx))
                                                                                    : null
                                                                                )
                                                                                : null
                                                                            )
                                                                            : null
                                                                        )
                                                                      )
                                                                      : null
                                                                  )
                                                                  : null
                                                              )
                                                              : null
                                                          );
                                                        })()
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
      })()))) {
      const s = nth(2n, i0);
      const d = nth(1n, i4);
      const sh = [34n, d, nth(2n, i1)];
      const tail_2 = ((d === s) ? [sh] : [[1n, d, s], sh]);
      return cons(cons(i2, cons(i3, tail_2)), r5);
    } else {
      return null;
    }
  }
}

// local
function xaBeX64PpDm120Rw(xs: unknown, ltM: unknown, refM: unknown, hasInd: boolean, noMvRetP: unknown, lvCtx: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const r1 = tail(xs);
    const incHit = xaBeX64PpI32IncTry(xs, ltM, refM, hasInd, noMvRetP);
    const decHit = ((incHit === null) ? xaBeX64PpI32DecTry(xs, ltM, noMvRetP) : null);
    const scHit = (((incHit === null) && (decHit === null)) ? xaBeX64PpSetccZTry(xs, ltM, noMvRetP, lvCtx) : null);
    const shHit = (
      ((incHit === null) && (decHit === null) && (scHit === null))
        ? xaBeX64PpSinkShlTry(xs, ltM, refM, hasInd, noMvRetP, lvCtx)
        : null
    );
    if ((!(incHit === null))) {
      return xaBeX64PpDm120Rw(tail(incHit), ltM, refM, hasInd, noMvRetP, lvCtx, xaRevPrepend(head(incHit), acc));
    } else if ((!(decHit === null))) {
      return xaBeX64PpDm120Rw(tail(decHit), ltM, refM, hasInd, noMvRetP, lvCtx, xaRevPrepend(head(decHit), acc));
    } else if ((!(scHit === null))) {
      return xaBeX64PpDm120Rw(tail(scHit), ltM, refM, hasInd, noMvRetP, lvCtx, xaRevPrepend(head(scHit), acc));
    } else if ((!(shHit === null))) {
      return xaBeX64PpDm120Rw(tail(shHit), ltM, refM, hasInd, noMvRetP, lvCtx, xaRevPrepend(head(shHit), acc));
    } else if (((head(ins) === 145n) &&
      (nth(1n, ins) === 32n) &&
      (nth(2n, ins) === nth(3n, ins)) &&
      pairp(r1) &&
      pairp(tail(r1)) &&
      ((head(head(r1)) === 43n) || (head(head(r1)) === 136n)) &&
      al_equal(head(tail(r1)), ins))) {
      return xaBeX64PpDm120Rw(tail(tail(r1)), ltM, refM, hasInd, noMvRetP, lvCtx, cons(head(r1), cons(ins, acc)));
    } else if (((head(ins) === 145n) &&
      (nth(1n, ins) === 32n) &&
      (nth(2n, ins) === nth(3n, ins)) &&
      (!(nth(2n, ins) === 4n)) &&
      (!(nth(2n, ins) === 5n)) &&
      al_truthy(xaBeX64PpDm120Low32WinP(nth(2n, ins), r1, 4n, ltM, noMvRetP, null)))) {
      return xaBeX64PpDm120Rw(r1, ltM, refM, hasInd, noMvRetP, lvCtx, acc);
    } else if (((head(ins) === 135n) &&
      pairp(r1) &&
      pairp(tail(r1)) &&
      pairp(tail(tail(r1))) &&
      al_truthy((() => {
        const d = nth(1n, ins);
        const i1 = head(r1);
        const i2 = head(tail(r1));
        const i3 = nth(2n, r1);
        const r3 = tail(tail(tail(r1)));
        const tl = ((head(i3) === 5n) ? (ltM.get(nth(2n, i3)) ?? null) : null);
        return (
          (!(d === 4n))
            ? (
              (!(d === 5n))
                ? (
                  al_equal(i1, [145n, 32n, d, d])
                    ? (
                      al_equal(i2, [28n, d, d])
                        ? (
                          (head(i3) === 5n)
                            ? (
                              (al_equal(nth(1n, i3), "e") || al_equal(nth(1n, i3), "ne"))
                                ? (
                                  (!(tl === null))
                                    ? (
                                      al_truthy(xaBeX64PpR2DeadSrP(d, cons(i3, r3), ltM, noMvRetP, 96n))
                                        ? (
                                          al_truthy(xaBeX64PpR2FlagsDeadLtP(r3, ltM, 16n))
                                            ? xaBeX64PpR2FlagsDeadLtP(tl, ltM, 16n)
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
      })()))) {
      return xaBeX64PpDm120Rw(tail(r1), ltM, refM, hasInd, noMvRetP, lvCtx, cons(ins, acc));
    } else if (((head(ins) === 1n) &&
      pairp(r1) &&
      (!(nth(1n, ins) === nth(2n, ins))) &&
      (!(nth(1n, ins) === 4n)) &&
      (!(nth(2n, ins) === 4n)) &&
      (!(nth(1n, ins) === 5n)) &&
      (!(nth(2n, ins) === 5n)))) {
      const b = nth(1n, ins);
      const a = nth(2n, ins);
      const cw = xaBeX64PpCpRwWin(b, a, r1, 4n, null, null);
      const nr1 = (al_truthy(head(cw)) ? tail(cw) : r1);
      const csSafe = (al_bool((!(b === 3n))) && al_bool((b < 12n)));
      const deadB = (
        al_truthy(csSafe)
          ? al_or(
            (
              (!(lvCtx === null))
                ? (
                  (!(b === nth(3n, lvCtx)))
                    ? (
                      (!(b === 11n))
                        ? xaBeX64PpHbmRegDeadP(b, nr1, nth(0n, lvCtx), nth(1n, lvCtx), nth(2n, lvCtx))
                        : null
                    )
                    : null
                )
                : null
            ),
            () => al_or(
              (al_truthy(head(cw)) ? xaBeX64PpR2DeadSrP(b, nr1, ltM, noMvRetP, 96n) : null),
              () => ((lvCtx === null) ? xaBeX64PpR2DeadSrP(b, nr1, ltM, noMvRetP, 12n) : null)
            )
          )
          : null
      );
      return xaBeX64PpDm120Rw(nr1, ltM, refM, hasInd, noMvRetP, lvCtx, (al_truthy(deadB) ? acc : cons(ins, acc)));
    } else if (((head(ins) === 120n) && al_truthy(xaBeX64PpDm120OkP(nth(1n, ins), r1, ltM, noMvRetP)))) {
      return xaBeX64PpDm120Rw(r1, ltM, refM, hasInd, noMvRetP, lvCtx, cons([42n, nth(1n, ins), nth(2n, ins), nth(3n, ins), xaIdxDisp(ins)], acc));
    } else {
      return xaBeX64PpDm120Rw(r1, ltM, refM, hasInd, noMvRetP, lvCtx, cons(ins, acc));
    }
  }
}

/**
 * R24-1: Zero-duplication tiny fallthrough-bridge block relocation (`xa-be-x64-pp-reloc-bridge`).
 * Relocates a short local block `(0 H1)..(0 Hk) B... (7 F)` (`1 <= |B| <= 10`) into a `(7 Hi) (0 Lx)* (0 F)` site
 * (dropping both `(7 Hi)` and `(7 F)` and leaving `(7 H1)` at the old site only if fallen into), collapsing split
 * cross-page dispatch loops into single tight fallthrough loops with zero code duplication.
 */
// local
function xaBeX64PpRbOpOkP(ins: unknown): boolean {
  const op = head(ins);
  if ((op === 5n)) {
    return xaBeX64PeepLocalLblP(nth(2n, ins));
  } else if (((op === 10n) || (op === 13n) || (op === 22n) || (op === 28n) || (op === 263n))) {
    return true;
  } else if (((op === 3n) ||
    (op === 39n) ||
    (op === 41n) ||
    (op === 43n) ||
    (op === 45n) ||
    (op === 136n) ||
    (op === 142n) ||
    (op === 144n) ||
    (op === 188n) ||
    (op === 248n))) {
    return true;
  } else if (((op === 1n) ||
    (op === 2n) ||
    (op === 4n) ||
    (op === 11n) ||
    (op === 12n) ||
    (op === 14n) ||
    (op === 23n) ||
    (op === 24n) ||
    (op === 25n) ||
    (op === 26n) ||
    (op === 27n) ||
    (op === 31n) ||
    (op === 32n) ||
    (op === 33n) ||
    (op === 34n) ||
    (op === 35n) ||
    (op === 36n) ||
    (op === 37n) ||
    (op === 38n) ||
    (op === 40n) ||
    (op === 42n) ||
    (op === 44n) ||
    (op === 56n) ||
    (op === 61n) ||
    (op === 62n) ||
    (op === 69n) ||
    (op === 76n) ||
    (op === 77n) ||
    (op === 78n) ||
    (op === 120n) ||
    (op === 135n) ||
    (op === 137n) ||
    (op === 138n) ||
    (op === 139n) ||
    (op === 140n) ||
    (op === 141n) ||
    (op === 143n) ||
    (op === 145n) ||
    (op === 148n) ||
    (op === 163n) ||
    (op === 183n) ||
    (op === 187n) ||
    (op === 189n) ||
    (op === 207n) ||
    (op === 245n) ||
    (op === 246n) ||
    (op === 247n) ||
    (op === 261n) ||
    (op === 266n))) {
    const d = (((op === 76n) || (op === 140n) || (op === 145n)) ? nth(2n, ins) : nth(1n, ins));
    return (numberp(d) && (al_bool((!(d === 4n))) && al_bool((!(d === 5n)))));
  } else {
    return null;
  }
}

// local
function xaBeX64PpRbInLblsP(lbls: unknown, x: unknown): boolean {
  if ((lbls === null)) {
    return null;
  } else if (al_equal(nth(1n, head(lbls)), x)) {
    return true;
  } else {
    return xaBeX64PpRbInLblsP(tail(lbls), x);
  }
}

// local
function xaBeX64PpRbLblRun(xs: unknown, idx: bigint, acc: unknown): unknown {
  if ((pairp(xs) && (head(head(xs)) === 0n) && al_truthy(xaBeX64PeepLocalLblP(nth(1n, head(xs)))))) {
    return xaBeX64PpRbLblRun(tail(xs), al_wrap((idx + 1n)), cons(head(xs), acc));
  } else {
    return [reverse(acc), xs, idx];
  }
}

// local
function xaBeX64PpRbBody(xs: unknown, idx: bigint, lim: bigint, refM: unknown, acc: unknown): unknown {
  if (((xs === null) || (lim < 0n))) {
    return null;
  } else if (((head(head(xs)) === 7n) && al_truthy(xaBeX64PeepLocalLblP(nth(1n, head(xs)))) && pairp(acc))) {
    return [reverse(acc), nth(1n, head(xs)), tail(xs), al_wrap((idx + 1n))];
  } else if (((head(head(xs)) === 0n) &&
    al_truthy(xaBeX64PeepLocalLblP(nth(1n, head(xs)))) &&
    (!(refM.has(nth(1n, head(xs))))))) {
    return xaBeX64PpRbBody(tail(xs), al_wrap((idx + 1n)), lim, refM, acc);
  } else if (((lim > 0n) && al_truthy(xaBeX64PpRbOpOkP(head(xs))))) {
    return xaBeX64PpRbBody(tail(xs), al_wrap((idx + 1n)), al_wrap((lim - 1n)), refM, cons(head(xs), acc));
  } else {
    return null;
  }
}

// local
function xaBeX64PpRbPutLbls(lbls: unknown, val: unknown, m: unknown): unknown {
  if ((lbls === null)) {
    return m;
  } else {
    return xaBeX64PpRbPutLbls(tail(lbls), val, mapPut(m, nth(1n, head(lbls)), val));
  }
}

// local
function xaBeX64PpRbScan(xs: unknown, idx: bigint, prevOp: bigint, refM: unknown, m: unknown): unknown {
  if ((xs === null)) {
    return m;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((idx > 0n) && (op === 0n) && al_truthy(xaBeX64PeepLocalLblP(nth(1n, ins))))) {
      const lr = xaBeX64PpRbLblRun(xs, idx, null);
      const lbls = nth(0n, lr);
      const afterL = nth(1n, lr);
      const idx1 = nth(2n, lr);
      const bd = xaBeX64PpRbBody(afterL, idx1, 10n, refM, null);
      if (((!(bd === null)) &&
        (!(al_truthy(xaBeX64PpRbInLblsP(lbls, nth(1n, bd))))) &&
        (!(al_truthy(xaBeX64PpRbLeadLblP(nth(2n, bd), nth(1n, bd))))))) {
        const ft = al_bool((!((prevOp === 7n) || (prevOp === 8n) || (prevOp === 21n) || (prevOp === 60n))));
        const ent = [idx, nth(3n, bd), lbls, nth(0n, bd), nth(1n, bd), ft];
        return xaBeX64PpRbScan(nth(2n, bd), nth(3n, bd), 7n, refM, xaBeX64PpRbPutLbls(lbls, ent, m));
      } else {
        return xaBeX64PpRbScan(afterL, idx1, 0n, refM, m);
      }
    } else {
      return xaBeX64PpRbScan(tail(xs), al_wrap((idx + 1n)), op, refM, m);
    }
  }
}

/** True when `lbl` appears in the leading run of `(0 Lx)` / `(51)` / `(191)` immediately after an unconditional `(7 H)`. */
// local
function xaBeX64PpRbLeadLblP(xs: unknown, lbl: unknown): boolean {
  if ((xs === null)) {
    return null;
  } else {
    const op = head(head(xs));
    if ((op === 0n)) {
      if (al_equal(nth(1n, head(xs)), lbl)) {
        return true;
      } else {
        return xaBeX64PpRbLeadLblP(tail(xs), lbl);
      }
    } else if (((op === 51n) || (op === 191n) || (op === 267n))) {
      return xaBeX64PpRbLeadLblP(tail(xs), lbl);
    } else {
      return null;
    }
  }
}

// local
function xaBeX64PpRbSkipAlnCnt(xs: unknown, k: bigint): unknown {
  if ((pairp(xs) &&
    ((head(head(xs)) === 51n) || (head(head(xs)) === 191n) || (head(head(xs)) === 267n)))) {
    return xaBeX64PpRbSkipAlnCnt(tail(xs), al_wrap((k + 1n)));
  } else {
    return cons(xs, k);
  }
}

// local
function xaBeX64PpRbFindSite(xs: unknown, idx: bigint, cm: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else {
    const ins = head(xs);
    const r1 = tail(xs);
    if (((head(ins) === 7n) && cm.has(nth(1n, ins)))) {
      const ent = (cm.get(nth(1n, ins)) ?? null);
      const s = nth(0n, ent);
      const e = nth(1n, ent);
      const f = nth(4n, ent);
      if ((((idx < s) || (idx >= e)) &&
        al_truthy(xaBeX64PpRbLeadLblP(r1, f)) &&
        (!(al_truthy(xaBeX64PpRbLeadLblP(r1, nth(1n, ins))))))) {
        return cons(idx, ent);
      } else {
        return xaBeX64PpRbFindSite(r1, al_wrap((idx + 1n)), cm);
      }
    } else {
      return xaBeX64PpRbFindSite(r1, al_wrap((idx + 1n)), cm);
    }
  }
}

// local
function xaBeX64PpRbApply(xs: unknown, idx: bigint, site: bigint, s: bigint, e: bigint, lbls: unknown, body: unknown, ft: boolean, hasS: bigint, acc: unknown): unknown {
  if ((xs === null)) {
    if ((hasS === 0n)) {
      return reverse(acc);
    } else {
      return xaBeX64PpAblWidenRev(acc, null);
    }
  } else {
    const ins = head(xs);
    const op = head(ins);
    const hs1 = (((op === 6n) || (op === 8n)) ? 1n : hasS);
    if ((idx === site)) {
      const sr = xaBeX64PpRbSkipAlnCnt(tail(xs), 0n);
      return xaBeX64PpRbApply(head(sr), al_wrap((idx + al_wrap((1n + tail(sr))))), site, s, e, lbls, body, ft, hs1, xaRevPrepend(body, xaRevPrepend(lbls, acc)));
    } else if ((idx === s)) {
      return xaBeX64PpRbApply(tail(xs), al_wrap((idx + 1n)), site, s, e, lbls, body, ft, hs1, (al_truthy(ft) ? cons([7n, nth(1n, head(lbls))], acc) : acc));
    } else if (((idx > s) && (idx < e))) {
      return xaBeX64PpRbApply(tail(xs), al_wrap((idx + 1n)), site, s, e, lbls, body, ft, hs1, acc);
    } else {
      return xaBeX64PpRbApply(tail(xs), al_wrap((idx + 1n)), site, s, e, lbls, body, ft, hs1, cons(ins, acc));
    }
  }
}

// local
function xaBeX64PpRbRounds(ir: unknown, rem: bigint): unknown {
  if ((rem <= 0n)) {
    return ir;
  } else {
    const refM = xaBeX64CollectRefLbls(ir, new Map());
    const cm = xaBeX64PpRbScan(ir, 0n, -1n, refM, new Map());
    const hit = ((al_len(cm) === 0n) ? null : xaBeX64PpRbFindSite(ir, 0n, cm));
    if ((hit === null)) {
      return ir;
    } else {
      const ent = tail(hit);
      return xaBeX64PpRbRounds(xaBeX64PpRbApply(ir, 0n, head(hit), nth(0n, ent), nth(1n, ent), nth(2n, ent), nth(3n, ent), nth(5n, ent), 0n, null), al_wrap((rem - 1n)));
    }
  }
}

/**
 * R24-5: Non-speculative STLF-breaking forwarding across `store -> cmp/cmov -> store(disjoint) -> shl -> load`
 *   (Variant 1: constant-offset store `[b+o1]` matching `d_ld + 4*(K<<sh) == o1` on the `cmov` arm;
 *    Variant 2: dynamic strided store `[b+(r_tid<<sh)*4+d_ld]` modularly disjoint from `[b+o2]` on the `cmov` arm).
 *   Splits the `cmov` into an inline fast path (forwarding `nb` straight from register, zero STLF & zero `shl`/`sar`
 *   chain) and an out-of-line slow fallback appended past the function's non-fallthrough tail (100% bit-exact!).
 */
// local
function xaBeX64PpCsfFlagsDeadP(xs: unknown, ltM: unknown): boolean {
  return al_or(
    xaBeX64PpR2FlagsDeadLtP(xs, ltM, 16n),
    () => (
      pairp(xs)
        ? (
          pairp(tail(xs))
            ? (
              (head(head(xs)) === 263n)
                ? (
                  (head(head(tail(xs))) === 5n)
                    ? (
                      (al_equal(nth(1n, head(tail(xs))), "b") || al_equal(nth(1n, head(tail(xs))), "ae"))
                        ? (() => {
                          const tl = (ltM.get(nth(2n, head(tail(xs)))) ?? null);
                          return (
                            (!(tl === null))
                              ? (
                                al_truthy(xaBeX64PpR2FlagsDeadLtP(tail(tail(xs)), ltM, 16n))
                                  ? xaBeX64PpR2FlagsDeadLtP(tl, ltM, 16n)
                                  : null
                              )
                              : null
                          );
                        })()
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
  );
}

// local
function xaBeX64PpCsfLastNftP(xs: unknown, lastOp: bigint): boolean {
  if ((xs === null)) {
    return (
      al_bool((lastOp === 7n)) ||
      (al_bool((lastOp === 8n)) || (al_bool((lastOp === 21n)) || al_bool((lastOp === 60n))))
    );
  } else {
    return xaBeX64PpCsfLastNftP(tail(xs), head(head(xs)));
  }
}

/**
 * Reject split-frame / shrink-wrapped functions (where `push rbp` appears after any interior label, local branch,
 * or return), while allowing the normal entry stack-guard `(5 "be" "rt_sb_stack_err")` before the main prologue;
 * this guarantees every CSF site and its appended slow stub share one uniform frame state for ELF CFI & Win64 unwind.
 */
export function xaBeX64PpCsfFrameSplitP(xs: unknown, seen: boolean): boolean {
  if ((xs === null)) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if ((al_truthy(seen) && (op === 18n) && (nth(1n, ins) === 5n))) {
      return true;
    } else if (((op === 0n) ||
      (op === 21n) ||
      (op === 60n) ||
      (((op === 5n) || (op === 6n)) && al_truthy(xaBeX64PeepLocalLblP(nth(2n, ins)))) ||
      (((op === 7n) || (op === 8n)) && al_truthy(xaBeX64PeepLocalLblP(nth(1n, ins)))))) {
      return xaBeX64PpCsfFrameSplitP(tail(xs), true);
    } else {
      return xaBeX64PpCsfFrameSplitP(tail(xs), seen);
    }
  }
}

// local
function xaBeX64PpCsfFreshPair(pfx: string, k: bigint, ltM: unknown, refM: unknown): unknown {
  const ls = (".Lr24cs_" + pfx + "_" + al_str(k));
  const lj = (".Lr24cj_" + pfx + "_" + al_str(k));
  if ((ltM.has(ls) || refM.has(ls) || ltM.has(lj) || refM.has(lj))) {
    return xaBeX64PpCsfFreshPair(pfx, al_wrap((k + 1n)), ltM, refM);
  } else {
    return [ls, lj, al_wrap((k + 1n))];
  }
}

// local
function xaBeX64PpCsfUpdShl(ins: unknown, pshl: unknown): unknown {
  const op = head(ins);
  if (((op === 1n) &&
    (!(nth(1n, ins) === nth(2n, ins))) &&
    (!(nth(1n, ins) === 4n)) &&
    (!(nth(1n, ins) === 5n)) &&
    (!(nth(2n, ins) === 4n)) &&
    (!(nth(2n, ins) === 5n)))) {
    return [sym("pend"), nth(1n, ins), nth(2n, ins)];
  } else if (((op === 34n) &&
    pairp(pshl) &&
    al_eq(head(pshl), sym("pend")) &&
    (nth(1n, ins) === nth(1n, pshl)) &&
    numberp(nth(2n, ins)) &&
    (!(f64p(nth(2n, ins)))) &&
    (nth(2n, ins) >= 1n) &&
    (nth(2n, ins) <= 4n))) {
    return [nth(1n, pshl), nth(2n, pshl), nth(2n, ins)];
  } else if (((pshl === null) || al_eq(head(pshl), sym("pend")))) {
    return null;
  } else if (((op === 5n) ||
    (op === 6n) ||
    (op === 10n) ||
    (op === 13n) ||
    (op === 22n) ||
    (op === 28n) ||
    (op === 263n) ||
    (op === 3n) ||
    (op === 39n) ||
    (op === 41n) ||
    (op === 43n) ||
    (op === 45n) ||
    (op === 136n))) {
    return pshl;
  } else if ((((op === 2n) ||
      (op === 4n) ||
      (op === 14n) ||
      (op === 40n) ||
      (op === 42n) ||
      (op === 44n) ||
      (op === 120n) ||
      (op === 135n) ||
      (op === 261n)) &&
    (!(nth(1n, ins) === nth(0n, pshl))) &&
    (!(nth(1n, ins) === nth(1n, pshl))))) {
    return pshl;
  } else {
    return null;
  }
}

// local
function xaBeX64PpHasNP(xs: unknown, n: bigint): boolean {
  if ((n <= 0n)) {
    return true;
  } else if ((xs === null)) {
    return null;
  } else {
    return xaBeX64PpHasNP(tail(xs), al_wrap((n - 1n)));
  }
}

// local
function xaBeX64PpCsfV1Try(xs: unknown, pfx: string, ltM: unknown, refM: unknown, noMvRetP: unknown, lvCtx: unknown, kid: bigint): unknown {
  if ((!(al_truthy(xaBeX64PpHasNP(xs, 12n))))) {
    return null;
  } else {
    const i0 = nth(0n, xs);
    const i1 = nth(1n, xs);
    const i2 = nth(2n, xs);
    const i3 = nth(3n, xs);
    const i4 = nth(4n, xs);
    const i5 = nth(5n, xs);
    const i6 = nth(6n, xs);
    const i7 = nth(7n, xs);
    const i8 = nth(8n, xs);
    const i9 = nth(9n, xs);
    const i10 = nth(10n, xs);
    const i11 = nth(11n, xs);
    const r12 = tail(tail(tail(tail(tail(tail(tail(tail(tail(tail(tail(tail(xs))))))))))));
    if (((head(i0) === 135n) &&
      ((head(i1) === 31n) || (head(i1) === 32n) || (head(i1) === 33n)) &&
      (head(i2) === 136n) &&
      (head(i3) === 261n) &&
      (head(i4) === 120n) &&
      (head(i5) === 36n) &&
      (head(i6) === 22n) &&
      (head(i7) === 4n) &&
      (head(i8) === 76n) &&
      (head(i9) === 136n) &&
      (head(i10) === 34n) &&
      (head(i11) === 42n))) {
      const d = nth(1n, i0);
      const b = nth(2n, i0);
      const o1 = nth(3n, i0);
      const m = nth(2n, i1);
      const r2 = nth(1n, i4);
      const idx = nth(3n, i4);
      const sh = nth(2n, i5);
      const cc = nth(1n, i8);
      const tk = nth(1n, i7);
      const kv = nth(2n, i7);
      const o2 = nth(2n, i9);
      const vd = nth(1n, i11);
      const dLd = xaIdxDisp(i11);
      if (((!(d === 4n)) &&
        (!(d === 5n)) &&
        (!(b === 4n)) &&
        (!(b === 5n)) &&
        (!(idx === 4n)) &&
        (!(idx === 5n)) &&
        (!(idx === b)) &&
        (!(r2 === 4n)) &&
        (!(r2 === 5n)) &&
        (!(tk === 4n)) &&
        (!(tk === 5n)) &&
        (!(vd === 4n)) &&
        (!(vd === 5n)) &&
        (!(d === b)) &&
        (!(d === idx)) &&
        (!(r2 === b)) &&
        (!(r2 === idx)) &&
        (!(r2 === d)) &&
        (!(tk === b)) &&
        (!(tk === idx)) &&
        (!(tk === d)) &&
        (!(tk === r2)) &&
        (!(vd === b)) &&
        (!(vd === idx)) &&
        (nth(1n, i1) === d) &&
        numberp(m) &&
        (!f64p(m)) &&
        (m >= 0n) &&
        (m <= 2147483647n) &&
        (nth(1n, i2) === b) &&
        (nth(2n, i2) === o1) &&
        (nth(3n, i2) === d) &&
        (nth(1n, i3) === d) &&
        (nth(2n, i3) === b) &&
        (nth(2n, i4) === b) &&
        (nth(1n, i5) === idx) &&
        numberp(sh) &&
        (!f64p(sh)) &&
        (sh >= 1n) &&
        (sh <= 4n) &&
        (nth(1n, i6) === d) &&
        (nth(2n, i6) === r2) &&
        numberp(kv) &&
        (!f64p(kv)) &&
        (kv >= 0n) &&
        (kv <= 1048576n) &&
        al_truthy(xaBeX64InvertibleCcP(cc)) &&
        (nth(2n, i8) === idx) &&
        (nth(3n, i8) === tk) &&
        (nth(1n, i9) === b) &&
        (nth(3n, i9) === idx) &&
        (o1 >= 0n) &&
        (o1 <= 1073741824n) &&
        (o2 >= 0n) &&
        (o2 <= 1073741824n) &&
        al_truthy(((o1 <= o2) ? al_bool((al_wrap((o2 - o1)) >= 4n)) : al_bool((al_wrap((o1 - o2)) >= 4n)))) &&
        (nth(1n, i10) === idx) &&
        (nth(2n, i10) === sh) &&
        (nth(2n, i11) === b) &&
        (nth(3n, i11) === idx) &&
        (dLd >= 0n) &&
        (dLd <= 1073741824n) &&
        (al_wrap((dLd + al_wrap((4n * al_wrap((kv << (sh & 63n))))))) === o1) &&
        al_truthy(xaBeX64PpCsfFlagsDeadP(r12, ltM)))) {
        const fm0 = (al_wrap((1n << (b & 63n))) | (al_wrap((1n << (d & 63n))) | (al_wrap((1n << (idx & 63n))) | (al_wrap((1n << (r2 & 63n))) | (al_wrap((1n << (tk & 63n))) | al_wrap((1n << (vd & 63n))))))));
        const fm1 = (
          ((!(lvCtx === null)) && (nth(3n, lvCtx) >= 0n))
            ? (fm0 | al_wrap((1n << (nth(3n, lvCtx) & 63n))))
            : fm0
        );
        const tr = xaBeX64PpPickDeadCs([10n, 9n, 8n, 7n, 6n, 2n, 1n, 0n], fm1, xs, ltM, noMvRetP, lvCtx);
        if ((tr < 0n)) {
          return null;
        } else {
          const fp = xaBeX64PpCsfFreshPair(pfx, kid, ltM, refM);
          const ls = nth(0n, fp);
          const lj = nth(1n, fp);
          const nk = nth(2n, fp);
          const fast = [
            [135n, tr, b, o1],
            [head(i1), tr, m],
            [136n, b, o1, tr],
            i3,
            i4,
            i6,
            i7,
            [5n, xaBeX64InvertCc(cc), ls],
            [136n, b, o2, tk],
            [4n, idx, al_wrap((kv << (sh & 63n)))],
            [1n, vd, tr],
            [0n, lj]
          ];
          const slow = [[0n, ls], i5, i9, i10, i11, [7n, lj]];
          return [fast, slow, r12, nk];
        }
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

// local
function xaBeX64PpCsfV2Try(xs: unknown, pfx: string, pshl: unknown, ltM: unknown, refM: unknown, noMvRetP: unknown, lvCtx: unknown, kid: bigint): unknown {
  if (((pshl === null) || (!(al_truthy(xaBeX64PpHasNP(xs, 11n)))))) {
    return null;
  } else {
    const i0 = nth(0n, xs);
    const i1 = nth(1n, xs);
    const i2 = nth(2n, xs);
    const i3 = nth(3n, xs);
    const i4 = nth(4n, xs);
    const i5 = nth(5n, xs);
    const i6 = nth(6n, xs);
    const i7 = nth(7n, xs);
    const i8 = nth(8n, xs);
    const i9 = nth(9n, xs);
    const i10 = nth(10n, xs);
    const r11 = tail(tail(tail(tail(tail(tail(tail(tail(tail(tail(tail(xs)))))))))));
    if (((head(i0) === 42n) &&
      ((head(i1) === 31n) || (head(i1) === 32n) || (head(i1) === 33n)) &&
      (head(i2) === 43n) &&
      (head(i3) === 120n) &&
      (head(i4) === 120n) &&
      (head(i5) === 22n) &&
      (head(i6) === 1n) &&
      (head(i7) === 76n) &&
      (head(i8) === 136n) &&
      (head(i9) === 34n) &&
      (head(i10) === 42n))) {
      const d = nth(1n, i0);
      const b = nth(2n, i0);
      const rtb = nth(3n, i0);
      const dLd = xaIdxDisp(i0);
      const m = nth(2n, i1);
      const r1 = nth(1n, i3);
      const r2 = nth(1n, i4);
      const idx = nth(3n, i4);
      const rcur = nth(2n, i6);
      const cc = nth(1n, i7);
      const rtid = nth(3n, i7);
      const o2 = nth(2n, i8);
      const sh = nth(2n, i9);
      const vd = nth(1n, i10);
      const s = al_wrap((4n << (sh & 63n)));
      const remM = (al_wrap((dLd - o2)) & al_wrap((s - 1n)));
      const needT = (al_bool((d === r1)) || al_bool((d === r2)));
      if (((rtb === nth(0n, pshl)) &&
        (rtid === nth(1n, pshl)) &&
        (sh === nth(2n, pshl)) &&
        (!(d === 4n)) &&
        (!(d === 5n)) &&
        (!(b === 4n)) &&
        (!(b === 5n)) &&
        (!(idx === 4n)) &&
        (!(idx === 5n)) &&
        (!(idx === b)) &&
        (!(vd === 4n)) &&
        (!(vd === 5n)) &&
        (!(r1 === 4n)) &&
        (!(r1 === 5n)) &&
        (!(r2 === 4n)) &&
        (!(r2 === 5n)) &&
        (!(rcur === 4n)) &&
        (!(rcur === 5n)) &&
        (!(d === b)) &&
        (!(d === rtb)) &&
        (!(d === idx)) &&
        (!(d === rcur)) &&
        (!(d === rtid)) &&
        (!(rtid === r1)) &&
        (!(rtid === r2)) &&
        (!(rtid === b)) &&
        (!(rtid === idx)) &&
        (!(rcur === r1)) &&
        (!(rcur === r2)) &&
        (!(rcur === b)) &&
        (!(rcur === idx)) &&
        (!(r1 === r2)) &&
        (!(r1 === b)) &&
        (!(r2 === b)) &&
        (!(vd === b)) &&
        (!(vd === idx)) &&
        (nth(1n, i1) === d) &&
        numberp(m) &&
        (!f64p(m)) &&
        (m >= 0n) &&
        (m <= 2147483647n) &&
        (nth(1n, i2) === b) &&
        (nth(2n, i2) === rtb) &&
        (nth(3n, i2) === d) &&
        (xaIdxDisp(i2) === dLd) &&
        (nth(2n, i3) === b) &&
        (nth(3n, i3) === rtb) &&
        (nth(2n, i4) === b) &&
        (nth(1n, i5) === r1) &&
        (nth(2n, i5) === r2) &&
        (nth(1n, i6) === idx) &&
        al_truthy(xaBeX64InvertibleCcP(cc)) &&
        (nth(2n, i7) === idx) &&
        (nth(1n, i8) === b) &&
        (nth(3n, i8) === idx) &&
        (nth(1n, i9) === idx) &&
        (nth(2n, i10) === b) &&
        (nth(3n, i10) === idx) &&
        (xaIdxDisp(i10) === dLd) &&
        (dLd >= 0n) &&
        (dLd <= 1073741824n) &&
        (o2 >= 0n) &&
        (o2 <= 1073741824n) &&
        (s >= 8n) &&
        (remM >= 4n) &&
        (remM <= al_wrap((s - 4n))) &&
        al_truthy(xaBeX64PpCsfFlagsDeadP(r11, ltM)))) {
        const fm0 = (al_wrap((1n << (b & 63n))) | (al_wrap((1n << (d & 63n))) | (al_wrap((1n << (rtb & 63n))) | (al_wrap((1n << (idx & 63n))) | (al_wrap((1n << (r1 & 63n))) | (al_wrap((1n << (r2 & 63n))) | (al_wrap((1n << (rcur & 63n))) | (al_wrap((1n << (rtid & 63n))) | al_wrap((1n << (vd & 63n)))))))))));
        const fm1 = (
          ((!(lvCtx === null)) && (nth(3n, lvCtx) >= 0n))
            ? (fm0 | al_wrap((1n << (nth(3n, lvCtx) & 63n))))
            : fm0
        );
        const tr = (
          (!al_truthy(needT))
            ? d
            : xaBeX64PpPickDeadCs([11n, 10n, 9n, 8n, 7n, 6n, 2n, 1n, 0n], fm1, xs, ltM, noMvRetP, lvCtx)
        );
        if ((tr < 0n)) {
          return null;
        } else {
          const fp = xaBeX64PpCsfFreshPair(pfx, kid, ltM, refM);
          const ls = nth(0n, fp);
          const lj = nth(1n, fp);
          const nk = nth(2n, fp);
          const ni0 = (al_truthy(needT) ? [42n, tr, b, rtb, dLd] : i0);
          const ni1 = (al_truthy(needT) ? [head(i1), tr, m] : i1);
          const ni2 = (
            al_truthy(needT)
              ? ((xaListLen(i2) === 5n) ? [43n, b, rtb, tr, nth(4n, i2)] : [43n, b, rtb, tr])
              : i2
          );
          const setIdx = (
            ((!(rtb === r1)) && (!(rtb === r2)))
              ? ((idx === rtb) ? null : [[1n, idx, rtb]])
              : [[1n, idx, rtid], [34n, idx, sh]]
          );
          const mvVd = ((vd === tr) ? [[0n, lj]] : [[1n, vd, tr], [0n, lj]]);
          const fast = xaAppendFast(
            [ni0, ni1, ni2, i3, i4, i5, [5n, xaBeX64InvertCc(cc), ls], [136n, b, o2, rtid]],
            xaAppendFast(setIdx, mvVd)
          );
          const slow = [[0n, ls], i6, i8, i9, i10, [7n, lj]];
          return [fast, slow, r11, nk];
        }
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

// local
function xaBeX64PpCsfRw(xs: unknown, pfx: string, pshl: unknown, ltM: unknown, refM: unknown, noMvRetP: unknown, lvCtx: unknown, kid: bigint, hasS: bigint, acc: unknown, stubs: unknown): unknown {
  if ((xs === null)) {
    if ((stubs === null)) {
      return null;
    } else {
      const revAll = xaRevPrepend(reverse(stubs), acc);
      if ((hasS === 0n)) {
        return reverse(revAll);
      } else {
        return xaBeX64PpAblWidenRev(revAll, null);
      }
    }
  } else {
    const ins = head(xs);
    const r1 = tail(xs);
    const op = head(ins);
    const hs1 = (((op === 6n) || (op === 8n)) ? 1n : hasS);
    const h1 = ((op === 135n) ? xaBeX64PpCsfV1Try(xs, pfx, ltM, refM, noMvRetP, lvCtx, kid) : null);
    const h2 = (
      ((h1 === null) && (op === 42n) && pairp(pshl) && (!(al_eq(head(pshl), sym("pend")))))
        ? xaBeX64PpCsfV2Try(xs, pfx, pshl, ltM, refM, noMvRetP, lvCtx, kid)
        : null
    );
    const hit = ((h1 === null) ? h2 : h1);
    if ((!(hit === null))) {
      return xaBeX64PpCsfRw(nth(2n, hit), pfx, null, ltM, refM, noMvRetP, lvCtx, nth(3n, hit), hs1, xaRevPrepend(nth(0n, hit), acc), xaRevPrepend(nth(1n, hit), stubs));
    } else {
      return xaBeX64PpCsfRw(r1, pfx, xaBeX64PpCsfUpdShl(ins, pshl), ltM, refM, noMvRetP, lvCtx, kid, hs1, cons(ins, acc), stubs);
    }
  }
}

export function xaBeX64PpCmovStlfFwd(ir: unknown, noMvRetP: unknown, lvCtx: unknown): unknown {
  if (((ir === null) ||
    al_truthy(xaBeX64PpHasIndirectLblP(ir)) ||
    (!(al_truthy(xaBeX64PpCsfLastNftP(ir, -1n)))) ||
    al_truthy(xaBeX64PpCsfFrameSplitP(tail(ir), null)))) {
    return ir;
  } else {
    const pfx = (((head(head(ir)) === 0n) && stringp(nth(1n, head(ir)))) ? nth(1n, head(ir)) : "fn");
    const ltM = xaBeX64PpDm120LblMap(ir, new Map());
    const refM = xaBeX64CollectRefLbls(ir, new Map());
    const r = xaBeX64PpCsfRw(ir, pfx, null, ltM, refM, noMvRetP, lvCtx, 0n, 0n, null, null);
    if ((r === null)) {
      return ir;
    } else {
      return r;
    }
  }
}

export function xaBeX64PpRelocBridge(ir: unknown): unknown {
  if (((ir === null) || al_truthy(xaBeX64PpHasIndirectLblP(ir)))) {
    return ir;
  } else {
    return xaBeX64PpRbRounds(ir, 4n);
  }
}

// local
function xaBeX64PpDemoteMovsxdRx32Ex(ir0: unknown, noMvRetP: unknown, lvCtx: unknown): unknown {
  const ltM = xaBeX64PpDm120LblMap(ir0, new Map());
  return xaBeX64PpDm120Rw(ir0, ltM, xaBeX64CollectRefLbls(ir0, new Map()), xaBeX64PpHasIndirectLblP(ir0), noMvRetP, lvCtx, null);
}

export function xaBeX64PpDemoteMovsxdRx32(ir: unknown, noMvRetP: unknown): unknown {
  return xaBeX64PpDemoteMovsxdRx32Ex(xaBeX64PpInvBrRw(ir, null), noMvRetP, null);
}

/**
 * General-purpose 1-test dispatch block jump-threading (`xa-be-x64-pp-thread-cmp-jmp`):
 * When local label `(0 H)` is immediately `(cmp/test ins) (5 cc T) (7 F)` (`T != H`, `F != H`),
 * replace unconditional `(7 H)` jumps with `(cmp/test ins) (5 cc T) (7 F)` (up to 32 sites per fn),
 * eliminating the extra unconditional taken branch on every loop backedge (100% semantically identical!).
 */
// local
function xaBeX64PpTcjScan(xs: unknown, m: unknown): unknown {
  if (((xs === null) ||
    (tail(xs) === null) ||
    (tail(tail(xs)) === null) ||
    (tail(tail(tail(xs))) === null))) {
    return m;
  } else {
    const i0 = head(xs);
    const i1 = head(tail(xs));
    const i2 = nth(2n, xs);
    const i3 = nth(3n, xs);
    if (((head(i0) === 0n) &&
      al_truthy(xaBeX64PeepLocalLblP(nth(1n, i0))) &&
      ((head(i1) === 10n) || (head(i1) === 22n) || (head(i1) === 28n) || (head(i1) === 263n)) &&
      (head(i2) === 5n) &&
      (head(i3) === 7n) &&
      (!(al_equal(nth(2n, i2), nth(1n, i0)))) &&
      (!(al_equal(nth(1n, i3), nth(1n, i0)))))) {
      return xaBeX64PpTcjScan(tail(xs), mapPut(m, nth(1n, i0), [i1, i2, i3]));
    } else {
      return xaBeX64PpTcjScan(tail(xs), m);
    }
  }
}

// local
function xaBeX64PpTcjRw(xs: unknown, m: unknown, rem: bigint, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((rem > 0n) && (op === 7n) && m.has(nth(1n, ins)))) {
      const tri = (m.get(nth(1n, ins)) ?? null);
      return xaBeX64PpTcjRw(tail(xs), m, al_wrap((rem - 1n)), cons(nth(2n, tri), cons(nth(1n, tri), cons(nth(0n, tri), acc))));
    } else {
      return xaBeX64PpTcjRw(tail(xs), m, rem, cons(ins, acc));
    }
  }
}

export function xaBeX64PpThreadCmpJmp(ir: unknown): unknown {
  const m = xaBeX64PpTcjScan(ir, new Map());
  if ((al_len(m) === 0n)) {
    return ir;
  } else {
    return xaBeX64PpTcjRw(ir, m, 32n, null);
  }
}

/**
 * General-purpose backward-branch loop alignment (`xa-be-x64-pp-align-back-loops`):
 * Insert `.p2align 4` (`(51)`) immediately before any local label `L` targeted by a backward conditional
 * branch `(5 cc L)` when the preceding instruction is an unconditional non-fallthrough transfer (`7`/`8`/`21`/`60`),
 * so rotated bottom-tested hot loops align cleanly to 16-byte fetch boundaries with ZERO dynamically executed NOPs!
 */
export function xaBeX64PpAblScan(xs: unknown, idx: bigint, posM: unknown, backM: unknown): unknown {
  if ((xs === null)) {
    return backM;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((op === 0n) && al_truthy(xaBeX64PeepLocalLblP(nth(1n, ins))))) {
      return xaBeX64PpAblScan(tail(xs), al_wrap((idx + 1n)), mapPut(posM, nth(1n, ins), idx), backM);
    } else if ((((op === 5n) || (op === 6n)) && posM.has(nth(2n, ins)))) {
      return xaBeX64PpAblScan(tail(xs), al_wrap((idx + 1n)), posM, mapPut(backM, nth(2n, ins), true));
    } else {
      return xaBeX64PpAblScan(tail(xs), al_wrap((idx + 1n)), posM, backM);
    }
  }
}

// local
function xaBeX64PpAblWidenRev(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    const ins = head(xs);
    const op = head(ins);
    return xaBeX64PpAblWidenRev(tail(xs), cons(
      ((op === 6n) ? [5n, nth(1n, ins), nth(2n, ins)] : ((op === 8n) ? [7n, nth(1n, ins)] : ins)),
      acc
    ));
  }
}

// local
function xaBeX64PpAblRw(xs: unknown, backM: unknown, prevOp: bigint, chg: bigint, hasS: bigint, tightAln: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    if ((chg === 0n)) {
      return null;
    } else if ((hasS === 0n)) {
      return reverse(acc);
    } else {
      return xaBeX64PpAblWidenRev(acc, null);
    }
  } else {
    const ins = head(xs);
    const op = head(ins);
    const hs1 = (((op === 6n) || (op === 8n)) ? 1n : hasS);
    if (((op === 0n) &&
      backM.has(nth(1n, ins)) &&
      ((prevOp === 7n) || (prevOp === 8n) || (prevOp === 21n) || (prevOp === 60n)))) {
      const aln = (al_truthy(xaBeX64PpTightLoopP(nth(1n, ins), tail(xs), 42n)) ? tightAln : [51n]);
      return xaBeX64PpAblRw(tail(xs), backM, 0n, 1n, hs1, tightAln, cons(ins, cons(aln, acc)));
    } else if (((op === 0n) &&
      backM.has(nth(1n, ins)) &&
      ((prevOp === 51n) || ((head(tightAln) === 267n) && (prevOp === 191n))) &&
      pairp(acc) &&
      pairp(tail(acc)) &&
      al_truthy((() => {
        const pop = head(head(tail(acc)));
        return (
          al_bool((pop === 7n)) ||
          (al_bool((pop === 8n)) || (al_bool((pop === 21n)) || al_bool((pop === 60n))))
        );
      })()) &&
      al_truthy(xaBeX64PpTightLoopP(nth(1n, ins), tail(xs), 42n)))) {
      return xaBeX64PpAblRw(tail(xs), backM, 0n, 1n, hs1, tightAln, cons(ins, cons(tightAln, tail(acc))));
    } else {
      return xaBeX64PpAblRw(tail(xs), backM, op, chg, hs1, tightAln, cons(ins, acc));
    }
  }
}

export function xaBeX64PpAlignBackLoopsEx(ir: unknown, align64P: unknown): unknown {
  const bm = xaBeX64PpAblScan(ir, 0n, new Map(), new Map());
  if ((al_len(bm) === 0n)) {
    return ir;
  } else {
    const r = xaBeX64PpAblRw(ir, bm, -1n, 0n, 0n, (al_truthy(align64P) ? [267n] : [191n]), null);
    if ((r === null)) {
      return ir;
    } else {
      return r;
    }
  }
}

export function xaBeX64PpAlignBackLoops(ir: unknown): unknown {
  return xaBeX64PpAlignBackLoopsEx(ir, null);
}

