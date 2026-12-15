// [Alien pure view (ts) | 135 fns, 0 structs | 0 effectful]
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
function al_div(a: any, b: any): any { // integers (BigInt): floored division (rounds toward -infinity); f64: true division; mixing is an error
  if (typeof a === "bigint" && typeof b === "bigint") {
    if (b === 0n) throw new Error("division by zero");
    const q = a / b; return (a % b !== 0n && (a < 0n) !== (b < 0n)) ? q - 1n : q;
  }
  if (typeof a === "number" && typeof b === "number") return a / b;
  throw new TypeError("Cannot mix integer and float operands");
}
function al_mod(a: any, b: any): any { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Read a block's 29-bit live-in mask from either a dense `i64-vec` or sparse map (`0` when unset/oob). */
// local
function xaBeA64PeepLinRef(linTbl: unknown, bid: unknown): unknown {
  if (mapp(linTbl)) {
    const v = (linTbl.get(bid) ?? null);
    if ((v === null)) {
      return 0n;
    } else {
      return v;
    }
  } else if (((bid >= 0n) && (bid < al_len(linTbl)))) {
    const v = al_vec_ref(linTbl, bid);
    if ((v < 0n)) {
      return 0n;
    } else {
      return v;
    }
  } else {
    return 0n;
  }
}

/** Compute the 29-bit `live-out` mask of a block from its successor labels, fallthrough, `trap-live`, `call-use-m`, and `live-in` table. */
export function xaBeA64PeepBlkLiveOut(succLbls: unknown, exitLive: unknown, ftP: unknown, nextBid: unknown, lblM: unknown, linM: unknown, trapLive: unknown, callUseM: unknown): unknown {
  const m0 = (al_truthy(ftP) ? (exitLive | xaBeA64PeepLinRef(linM, nextBid)) : exitLive);
  if ((succLbls === null)) {
    return m0;
  } else {
    const l = head(succLbls);
    const tbid = (lblM.get(l) ?? null);
    if ((!(tbid === null))) {
      return (m0 | xaBeA64PeepLinRef(linM, tbid));
    } else if (al_truthy(xaBeA64PeepNoreturnTrapP(l))) {
      return (m0 | trapLive);
    } else if (((!(callUseM === null)) && callUseM.has(l))) {
      const v = (callUseM.get(l) ?? null);
      return (m0 | (536346624n | (pairp(v) ? head(v) : v)));
    } else {
      return 536870911n;
    }
  }
}

/** Populate `lin-m` with conservative `ALL29` for every block when fixed-point iteration hits its cap. */
export function xaBeA64PeepLiveAll29(revBlks: unknown, linM: unknown): unknown {
  if ((revBlks === null)) {
    return linM;
  } else {
    return xaBeA64PeepLiveAll29(tail(revBlks), mapPut(linM, nth(0n, head(revBlks)), 536870911n));
  }
}

/** Pre-resolve each block's successor bid and constant exit-live mask once before liveness fixpoint sweeps. */
// local
function xaBeA64PeepLivePrep(revBlks: unknown, lblM: unknown, trapLive: unknown, callUseM: unknown, acc: unknown): unknown {
  if ((revBlks === null)) {
    return reverse(acc);
  } else {
    const blk = head(revBlks);
    const bid = nth(0n, blk);
    const bu = nth(2n, blk);
    const nkill = (536870911n ^ nth(3n, blk));
    const succLbls = nth(4n, blk);
    const exitLive = nth(5n, blk);
    const ftBid = (al_truthy(nth(6n, blk)) ? al_wrap((bid + 1n)) : -1n);
    const sl = ((succLbls === null) ? null : head(succLbls));
    const tbid0 = ((sl === null) ? null : (lblM.get(sl) ?? null));
    const tgtBid = ((tbid0 === null) ? -1n : tbid0);
    const constOut = (((sl === null) || (!(tbid0 === null))) ? exitLive : (al_truthy(xaBeA64PeepNoreturnTrapP(sl)) ? (exitLive | trapLive) : (((!(callUseM === null)) && callUseM.has(sl)) ? (() => {
      const v = (callUseM.get(sl) ?? null);
      return (exitLive | (536346624n | (pairp(v) ? head(v) : v)));
    })() : 536870911n)));
    return xaBeA64PeepLivePrep(tail(revBlks), lblM, trapLive, callUseM, cons([bid, bu, nkill, ftBid, tgtBid, constOut], acc));
  }
}

/** Perform one backward sweep over pre-resolved block summaries `lsums` without re-querying `lbl-m`/`call-use-m`. */
// local
function xaBeA64PeepLiveSweepFast(lsums: unknown, linM: unknown, changed: unknown): unknown {
  if ((lsums === null)) {
    return cons(changed, linM);
  } else {
    const s = head(lsums);
    const bid = nth(0n, s);
    const fb = nth(3n, s);
    const tb = nth(4n, s);
    const m0 = nth(5n, s);
    const m1 = (
      (fb >= 0n)
        ? (() => {
          const v = (linM.get(fb) ?? null);
          if ((v === null)) {
            return m0;
          } else {
            return (m0 | v);
          }
        })()
        : m0
    );
    const lout = (
      (tb >= 0n)
        ? (() => {
          const v = (linM.get(tb) ?? null);
          if ((v === null)) {
            return m1;
          } else {
            return (m1 | v);
          }
        })()
        : m1
    );
    const nlin = ((lout & nth(2n, s)) | nth(1n, s));
    const old = (linM.get(bid) ?? null);
    if (((!(old === null)) && (old === nlin))) {
      return xaBeA64PeepLiveSweepFast(tail(lsums), linM, changed);
    } else {
      return xaBeA64PeepLiveSweepFast(tail(lsums), mapPut(linM, bid, nlin), true);
    }
  }
}

/** Iterate pre-resolved 29-bit liveness sweeps up to `iters`, falling back safely to `ALL29`. */
// local
function xaBeA64PeepLiveSolveFast(lsums: unknown, revBlks: unknown, linM: unknown, iters: unknown): unknown {
  if ((iters <= 0n)) {
    return xaBeA64PeepLiveAll29(revBlks, linM);
  } else {
    const r = xaBeA64PeepLiveSweepFast(lsums, linM, null);
    if ((!al_truthy(head(r)))) {
      return tail(r);
    } else {
      return xaBeA64PeepLiveSolveFast(lsums, revBlks, tail(r), al_wrap((iters - 1n)));
    }
  }
}

/** Single tail-recursive dense backward liveness solver updating `!i64-vec` `lv` in place with zero per-sweep allocation. */
// local
/** @unique lv: !i64-vec */
function xaBeA64PeepLiveDense(cur: unknown, lsums: unknown, lv: bigint[], nb: unknown, iters: unknown, chg: unknown): unknown {
  if ((cur === null)) {
    if ((!al_truthy(chg))) {
      return lv;
    } else if ((iters <= 1n)) {
      return new Array(al_idx(nb)).fill(536870911n);
    } else {
      return xaBeA64PeepLiveDense(lsums, lsums, lv, nb, al_wrap((iters - 1n)), null);
    }
  } else {
    const s = head(cur);
    const bid = nth(0n, s);
    const fb = nth(3n, s);
    const tb = nth(4n, s);
    const m0 = nth(5n, s);
    const m1 = (
      ((fb >= 0n) && (fb < nb))
        ? (() => {
          const v = al_vec_ref(lv, fb);
          if ((v < 0n)) {
            return m0;
          } else {
            return (m0 | v);
          }
        })()
        : m0
    );
    const lout = (
      ((tb >= 0n) && (tb < nb))
        ? (() => {
          const v = al_vec_ref(lv, tb);
          if ((v < 0n)) {
            return m1;
          } else {
            return (m1 | v);
          }
        })()
        : m1
    );
    const nlin = ((lout & nth(2n, s)) | nth(1n, s));
    const old = al_vec_ref(lv, bid);
    if ((old === nlin)) {
      return xaBeA64PeepLiveDense(tail(cur), lsums, lv, nb, iters, chg);
    } else {
      return xaBeA64PeepLiveDense(tail(cur), lsums, i64VecSet(lv, bid, nlin), nb, iters, true);
    }
  }
}

/** Run bounded backward 29-bit liveness fixed point (dense `!i64-vec` for `<= 256` blocks, sparse map otherwise). */
export function xaBeA64PeepLiveSolve(revBlks: unknown, lblM: unknown, linM: unknown, trapLive: unknown, callUseM: unknown, iters: unknown): unknown {
  const lsums = xaBeA64PeepLivePrep(revBlks, lblM, trapLive, callUseM, null);
  const nb = ((revBlks === null) ? 0n : al_wrap((head(head(revBlks)) + 1n)));
  if (((nb > 0n) && (nb <= 256n) && (al_len(linM) === 0n))) {
    if ((iters <= 0n)) {
      return new Array(al_idx(nb)).fill(536870911n);
    } else {
      return xaBeA64PeepLiveDense(lsums, lsums, new Array(al_idx(nb)).fill(-1n), nb, iters, null);
    }
  } else {
    return xaBeA64PeepLiveSolveFast(lsums, revBlks, linM, iters);
  }
}

/** Check whether an instruction is a control-flow or call barrier that cross-insn retargeting must not cross. */
export function xaBeA64PeepRetgtBarrierP(op: unknown): unknown {
  switch (op) {
    case sym("lbl"):
    case sym("b"):
    case sym("b-far"):
    case sym("bcond"):
    case sym("bcond-far"):
    case sym("cbz"):
    case sym("cbz-far"):
    case sym("cbnz"):
    case sym("cbnz-far"):
    case sym("tbz"):
    case sym("tbz-far"):
    case sym("tbnz"):
    case sym("tbnz-far"):
    case sym("bl"):
    case sym("blr"):
    case sym("br"):
    case sym("ret"):
    case sym("svc"):
    case sym("brk"):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** Adjust prefix live masks when splicing out `(mov-rr rd2 d)` and retargeting producer from `d` to `rd2`. */
export function xaBeA64PeepFixLout(prefLout: unknown, dbit: unknown, rd2bit: unknown, acc: unknown): unknown {
  if ((prefLout === null)) {
    return acc;
  } else {
    const m = head(prefLout);
    return xaBeA64PeepFixLout(tail(prefLout), dbit, rd2bit, cons(((m & (536870911n ^ dbit)) | rd2bit), acc));
  }
}

/** Zero-alloc read-only check whether a candidate `(mov-rr rd2 d)` exists within `fuel` steps before a barrier. */
export function xaBeA64PeepHasRetgtMovP(d: unknown, out: unknown, fuel: unknown): unknown {
  if (((out === null) || (fuel <= 0n))) {
    return null;
  } else {
    const cand = head(out);
    const op = head(cand);
    if ((al_eq(op, sym("mov-rr")) && al_equal(nth(2n, cand), d))) {
      return true;
    } else if (al_truthy(xaBeA64PeepRetgtBarrierP(op))) {
      return null;
    } else {
      return xaBeA64PeepHasRetgtMovP(d, tail(out), al_wrap((fuel - 1n)));
    }
  }
}

/**
 * Search up to `fuel` non-interfering instructions in `out` for `(mov-rr rd2 d)` with `d` dead after it.
 * Returns `(rd2 new-out new-lout)` or nil.
 */
export function xaBeA64PeepFindRetgtMov(d: unknown, dbit: unknown, out: unknown, lout: unknown, blUse: unknown, trapLive: unknown, callUseM: unknown, fuel: unknown, prefOut: unknown, prefLout: unknown): unknown {
  if (((out === null) || (fuel <= 0n))) {
    return null;
  } else {
    const cand = head(out);
    const op = head(cand);
    const clive = head(lout);
    if ((al_eq(op, sym("mov-rr")) && al_equal(nth(2n, cand), d))) {
      const rd2 = nth(1n, cand);
      if (((rd2 >= 0n) &&
        (rd2 <= 28n) &&
        (!(rd2 === d)) &&
        ((clive & dbit) === 0n) &&
        al_truthy(xaBeA64PeepPrefNoTouchP(prefOut, xaBeA64PeepGbit(rd2), blUse, trapLive, callUseM)))) {
        const rd2bit = xaBeA64PeepGbit(rd2);
        const nout = xaObjWasmBs(prefOut, tail(out));
        const nlout = xaBeA64PeepFixLout(prefLout, dbit, rd2bit, tail(lout));
        return [rd2, nout, nlout];
      } else {
        return null;
      }
    } else if (al_truthy(xaBeA64PeepRetgtBarrierP(op))) {
      return null;
    } else {
      const ud = xaBeA64PeepLiveUd(cand, blUse, trapLive, callUseM);
      const touch = ((ud & 536870911n) | (ud >> 29n));
      if ((!((touch & dbit) === 0n))) {
        return null;
      } else {
        return xaBeA64PeepFindRetgtMov(d, dbit, tail(out), tail(lout), blUse, trapLive, callUseM, al_wrap((fuel - 1n)), cons(cand, prefOut), cons(clive, prefLout));
      }
    }
  }
}

/** Verify no instruction in `rev-pref` reads or writes GPR bit `rbit`. */
export function xaBeA64PeepPrefNoTouchP(revPref: unknown, rbit: unknown, blUse: unknown, trapLive: unknown, callUseM: unknown): unknown {
  if ((revPref === null)) {
    return true;
  } else {
    const ud = xaBeA64PeepLiveUd(head(revPref), blUse, trapLive, callUseM);
    const touch = ((ud & 536870911n) | (ud >> 29n));
    if ((!((touch & rbit) === 0n))) {
      return null;
    } else {
      return xaBeA64PeepPrefNoTouchP(tail(revPref), rbit, blUse, trapLive, callUseM);
    }
  }
}

/** Extract `(sk . sh)` for a pure shift `ubfm`/`sbfm` instruction, or nil. */
export function xaBeA64PeepShiftKind(ins: unknown): unknown {
  const op = head(ins);
  if ((al_eq(op, sym("ubfm")) && (nth(4n, ins) === 63n))) {
    return cons(sym("lsr"), nth(3n, ins));
  } else if ((al_eq(op, sym("sbfm")) && (nth(4n, ins) === 63n))) {
    return cons(sym("asr"), nth(3n, ins));
  } else if ((al_eq(op, sym("ubfm")) &&
    (nth(3n, ins) >= 1n) &&
    (nth(4n, ins) === al_wrap((nth(3n, ins) - 1n))))) {
    return cons(sym("lsl"), al_wrap((64n - nth(3n, ins))));
  } else {
    return null;
  }
}

/** Map `add-i`/`sub-i` + following load/store with dead address temp into a single folded offset load/store. */
export function xaBeA64PeepBwdFoldAddMem(ins: unknown, ins1: unknown, dDead1: unknown): unknown {
  const op = head(ins);
  const d = nth(1n, ins);
  const base = nth(2n, ins);
  const imm = nth(3n, ins);
  const op1 = head(ins1);
  const delta = (al_eq(op, sym("sub-i")) ? al_wrap((0n - imm)) : imm);
  if ((!((d < 29n) && (base < 31n) && al_equal(nth(2n, ins1), d)))) {
    return null;
  } else {
    const lwk = xaBeA64PeepLoadWk(op1);
    if (((!(lwk === null)) && (al_truthy(dDead1) || al_equal(nth(1n, ins1), d)))) {
      const sum_2 = al_wrap((delta + nth(3n, ins1)));
      const sc = xaBeA64WkScale(lwk);
      if (((sum_2 >= 0n) && (sum_2 <= al_wrap((4095n * sc))) && (al_mod(sum_2, sc) === 0n))) {
        return [xaBeA64LdScaledOp(lwk), nth(1n, ins1), base, sum_2];
      } else if (((sum_2 >= -256n) && (sum_2 <= 255n))) {
        return [xaBeA64LdUnscaledOp(lwk), nth(1n, ins1), base, sum_2];
      } else {
        return null;
      }
    } else {
      const swk = (() => {
        switch (op1) {
          case sym("str-x"):
          case sym("stur-x"):
          {
            return sym("x");
          }
          case sym("str-w"):
          case sym("stur-w"):
          {
            return sym("w");
          }
          case sym("str-h"):
          case sym("stur-h"):
          {
            return sym("h");
          }
          case sym("str-b"):
          case sym("stur-b"):
          {
            return sym("b");
          }
          default:
          {
            return null;
          }
        }
      })();
      if (((!(swk === null)) && al_truthy(dDead1) && (!(al_equal(nth(1n, ins1), d))))) {
        const sum_2 = al_wrap((delta + nth(3n, ins1)));
        const sc = xaBeA64WkScale(swk);
        if (((sum_2 >= 0n) && (sum_2 <= al_wrap((4095n * sc))) && (al_mod(sum_2, sc) === 0n))) {
          return [xaBeA64StScaledOp(swk), nth(1n, ins1), base, sum_2];
        } else if (((sum_2 >= -256n) && (sum_2 <= 255n))) {
          return [xaBeA64StUnscaledOp(swk), nth(1n, ins1), base, sum_2];
        } else {
          return null;
        }
      } else {
        return null;
      }
    }
  }
}

/**
 * True when condition `cc` ignores the carry flag (every code except cs/cc/hi/ls), so its outcome is the same after
 * `cmp x, #0` (C=1, V=0) and after `tst`/`ands` (C=0, V=0) of operands with equal N and Z.
 */
export function xaBeA64PeepCFreeCcP(cc: unknown): unknown {
  const code = xaBeA64CcCode(cc);
  return al_bool((!((code === 2n) || (code === 3n) || (code === 8n) || (code === 9n))));
}

/**
 * Scan up to `fuel` instructions after a `cmp x, #0` that would become `tst`, proving every NZCV reader before the
 * next flag sink uses a carry-free condition and no control transfer carries the flags to an unknown reader
 * (local targets must be in `flag-m`; falling off the block end needs `ft-fdead`). nil when unsure.
 */
export function xaBeA64PeepCFreeReadersP(rest: unknown, flagM: unknown, ftFdead: unknown, fuel: unknown): unknown {
  if ((rest === null)) {
    return ftFdead;
  } else if ((fuel <= 0n)) {
    return null;
  } else {
    const ins = head(rest);
    const op = head(ins);
    if (al_truthy(xaBeA64PeepFlagSinkP(op))) {
      return true;
    } else if ((al_eq(op, sym("bcond")) || al_eq(op, sym("bcond-far")))) {
      if ((al_truthy(xaBeA64PeepCFreeCcP(nth(1n, ins))) &&
        ((!(al_truthy(xaBeX64PeepLocalLblP(nth(2n, ins))))) ||
          ((!(flagM === null)) && flagM.has(nth(2n, ins)))))) {
        return xaBeA64PeepCFreeReadersP(tail(rest), flagM, ftFdead, al_wrap((fuel - 1n)));
      } else {
        return null;
      }
    } else if (al_eq(op, sym("cset"))) {
      if (al_truthy(xaBeA64PeepCFreeCcP(nth(2n, ins)))) {
        return xaBeA64PeepCFreeReadersP(tail(rest), flagM, ftFdead, al_wrap((fuel - 1n)));
      } else {
        return null;
      }
    } else if ((al_eq(op, sym("csel")) ||
      al_eq(op, sym("csinc")) ||
      al_eq(op, sym("csinv")) ||
      al_eq(op, sym("csneg")))) {
      if (al_truthy(xaBeA64PeepCFreeCcP(nth(4n, ins)))) {
        return xaBeA64PeepCFreeReadersP(tail(rest), flagM, ftFdead, al_wrap((fuel - 1n)));
      } else {
        return null;
      }
    } else if (al_eq(op, sym("ccmp-i"))) {
      return xaBeA64PeepCFreeCcP(nth(4n, ins));
    } else if (al_truthy(xaBeA64PeepFlagReaderP(op))) {
      return null;
    } else if (al_eq(op, sym("b"))) {
      return (al_bool((!(flagM === null))) && al_bool(flagM.has(nth(1n, ins))));
    } else if ((al_eq(op, sym("cbz")) ||
      al_eq(op, sym("cbnz")) ||
      al_eq(op, sym("cbz-far")) ||
      al_eq(op, sym("cbnz-far")))) {
      if (((!(flagM === null)) &&
        ((!(al_truthy(xaBeX64PeepLocalLblP(nth(2n, ins))))) || flagM.has(nth(2n, ins))))) {
        return xaBeA64PeepCFreeReadersP(tail(rest), flagM, ftFdead, al_wrap((fuel - 1n)));
      } else {
        return null;
      }
    } else if ((al_eq(op, sym("tbz")) ||
      al_eq(op, sym("tbnz")) ||
      al_eq(op, sym("tbz-far")) ||
      al_eq(op, sym("tbnz-far")))) {
      if (((!(flagM === null)) &&
        ((!(al_truthy(xaBeX64PeepLocalLblP(nth(3n, ins))))) || flagM.has(nth(3n, ins))))) {
        return xaBeA64PeepCFreeReadersP(tail(rest), flagM, ftFdead, al_wrap((fuel - 1n)));
      } else {
        return null;
      }
    } else if ((al_eq(op, sym("b-far")) || al_eq(op, sym("br")) || al_eq(op, sym("lbl")))) {
      return null;
    } else {
      return xaBeA64PeepCFreeReadersP(tail(rest), flagM, ftFdead, al_wrap((fuel - 1n)));
    }
  }
}

/**
 * Attempt 2-instruction backward dead-temp fusion between `ins` and `ins1` (`(car out)`), given `d-dead1`; `rest`
 * (the instructions after `ins1`), `flag-m` and `ft-fdead` let flag-changing folds prove the readers unaffected.
 */
export function xaBeA64PeepBwdFuse2(ins: unknown, ins1: unknown, dDead1: unknown, rest: unknown, flagM: unknown, ftFdead: unknown): unknown {
  const op = head(ins);
  const op1 = head(ins1);
  const d = nth(1n, ins);
  switch (op) {
    case sym("movz"):
    {
      const imm = nth(2n, ins);
      const hw = nth(3n, ins);
      if (((hw === 0n) && al_truthy(dDead1) && (imm === 0n))) {
        switch (op1) {
          case sym("str-x"):
          case sym("stur-x"):
          case sym("str-w"):
          case sym("stur-w"):
          case sym("str-h"):
          case sym("stur-h"):
          case sym("str-b"):
          case sym("stur-b"):
          {
            if (((nth(1n, ins1) === d) && (!(nth(2n, ins1) === d)))) {
              return [op1, 31n, nth(2n, ins1), nth(3n, ins1)];
            } else {
              return null;
            }
          }
          case sym("str-rx"):
          case sym("str-rw"):
          case sym("str-rh"):
          case sym("str-rb"):
          {
            if (((nth(1n, ins1) === d) && (!(nth(2n, ins1) === d)) && (!(nth(3n, ins1) === d)))) {
              return [op1, 31n, nth(2n, ins1), nth(3n, ins1), nth(4n, ins1)];
            } else {
              return null;
            }
          }
          case sym("stp-off"):
          {
            if (((!(nth(3n, ins1) === d)) && ((nth(1n, ins1) === d) || (nth(2n, ins1) === d)))) {
              return [
                sym("stp-off"),
                ((nth(1n, ins1) === d) ? 31n : nth(1n, ins1)),
                ((nth(2n, ins1) === d) ? 31n : nth(2n, ins1)),
                nth(3n, ins1),
                nth(4n, ins1)
              ];
            } else {
              return null;
            }
          }
          case sym("cmp-r"):
          {
            if (((nth(2n, ins1) === d) && (!(nth(1n, ins1) === d)) && (nth(1n, ins1) < 31n))) {
              return [sym("cmp-i"), nth(1n, ins1), 0n];
            } else {
              return null;
            }
          }
          case sym("add-r"):
          {
            const dst = nth(1n, ins1);
            const a = nth(2n, ins1);
            const b = nth(3n, ins1);
            if ((!(dst < 31n))) {
              return null;
            } else if ((al_equal(a, d) && (!(al_equal(b, d))) && (b < 31n))) {
              return [sym("mov-rr"), dst, b];
            } else if ((al_equal(b, d) && (!(al_equal(a, d))) && (a < 31n))) {
              return [sym("mov-rr"), dst, a];
            } else {
              return null;
            }
          }
          case sym("sub-r"):
          {
            const dst = nth(1n, ins1);
            const a = nth(2n, ins1);
            const b = nth(3n, ins1);
            if (((dst < 31n) && (b === d) && (!(a === d)) && (a < 31n))) {
              return [sym("mov-rr"), dst, a];
            } else {
              return null;
            }
          }
          default:
          {
            return null;
          }
        }
      } else if (((hw === 0n) && (imm <= 4095n))) {
        switch (op1) {
          case sym("cmp-r"):
          {
            if ((al_truthy(dDead1) &&
              (nth(2n, ins1) === d) &&
              (!(nth(1n, ins1) === d)) &&
              (nth(1n, ins1) < 31n))) {
              return [sym("cmp-i"), nth(1n, ins1), imm];
            } else {
              return null;
            }
          }
          case sym("add-r"):
          {
            const dst = nth(1n, ins1);
            const a = nth(2n, ins1);
            const b = nth(3n, ins1);
            if (((!(dst < 31n)) || (!(al_truthy(dDead1) || al_equal(dst, d))))) {
              return null;
            } else if ((al_equal(a, d) && (!(al_equal(b, d))) && (b < 31n))) {
              if ((imm === 0n)) {
                return [sym("mov-rr"), dst, b];
              } else {
                return [sym("add-i"), dst, b, imm];
              }
            } else if (((b === d) && (!(a === d)) && (a < 31n))) {
              if ((imm === 0n)) {
                return [sym("mov-rr"), dst, a];
              } else {
                return [sym("add-i"), dst, a, imm];
              }
            } else {
              return null;
            }
          }
          case sym("sub-r"):
          {
            const dst = nth(1n, ins1);
            const a = nth(2n, ins1);
            const b = nth(3n, ins1);
            if (((dst < 31n) &&
              (al_truthy(dDead1) || al_equal(dst, d)) &&
              al_equal(b, d) &&
              (!(al_equal(a, d))) &&
              (a < 31n))) {
              if ((imm === 0n)) {
                return [sym("mov-rr"), dst, a];
              } else {
                return [sym("sub-i"), dst, a, imm];
              }
            } else {
              return null;
            }
          }
          default:
          {
            return null;
          }
        }
      } else if ((((hw === 0n) && (imm > 4095n) && ((imm & 4095n) === 0n)) ||
        ((hw === 1n) && (imm >= 1n) && (imm <= 255n)))) {
        const sh12 = ((hw === 0n) ? (imm >> 12n) : al_wrap((imm << 4n)));
        switch (op1) {
          case sym("cmp-r"):
          {
            if ((al_truthy(dDead1) &&
              (nth(2n, ins1) === d) &&
              (!(nth(1n, ins1) === d)) &&
              (nth(1n, ins1) < 31n))) {
              return [sym("cmp-i12"), nth(1n, ins1), sh12];
            } else {
              return null;
            }
          }
          case sym("add-r"):
          {
            const dst = nth(1n, ins1);
            const a = nth(2n, ins1);
            const b = nth(3n, ins1);
            if ((!((dst < 31n) && (al_truthy(dDead1) || (dst === d))))) {
              return null;
            } else if (((a === d) && (!(b === d)) && (b < 31n))) {
              return [sym("add-i12"), dst, b, sh12];
            } else if (((b === d) && (!(a === d)) && (a < 31n))) {
              return [sym("add-i12"), dst, a, sh12];
            } else {
              return null;
            }
          }
          case sym("sub-r"):
          {
            const dst = nth(1n, ins1);
            const a = nth(2n, ins1);
            const b = nth(3n, ins1);
            if (((dst < 31n) && (al_truthy(dDead1) || (dst === d)) && (b === d) && (!(a === d)) && (a < 31n))) {
              return [sym("sub-i12"), dst, a, sh12];
            } else {
              return null;
            }
          }
          default:
          {
            return null;
          }
        }
      } else {
        return null;
      }
    }
    case sym("movn"):
    {
      const imm = nth(2n, ins);
      const hw = nth(3n, ins);
      if ((!(hw === 0n))) {
        return null;
      } else if (((imm === 0n) && al_eq(op1, sym("eor-r")) && (al_truthy(dDead1) || (nth(1n, ins1) === d)))) {
        const dst = nth(1n, ins1);
        const a = nth(2n, ins1);
        const b = nth(3n, ins1);
        if (((a === d) && (!(b === d)) && (b < 31n))) {
          return [sym("mvn-r"), dst, b];
        } else if (((b === d) && (!(a === d)) && (a < 31n))) {
          return [sym("mvn-r"), dst, a];
        } else {
          return null;
        }
      } else if (((imm >= 0n) && (imm <= 4094n))) {
        const k = al_wrap((imm + 1n));
        switch (op1) {
          case sym("cmp-r"):
          {
            if ((al_truthy(dDead1) &&
              (nth(2n, ins1) === d) &&
              (!(nth(1n, ins1) === d)) &&
              (nth(1n, ins1) < 31n))) {
              return [sym("cmn-i"), nth(1n, ins1), k];
            } else {
              return null;
            }
          }
          case sym("add-r"):
          {
            const dst = nth(1n, ins1);
            const a = nth(2n, ins1);
            const b = nth(3n, ins1);
            if ((!((dst < 31n) && (al_truthy(dDead1) || (dst === d))))) {
              return null;
            } else if (((a === d) && (!(b === d)) && (b < 31n))) {
              return [sym("sub-i"), dst, b, k];
            } else if (((b === d) && (!(a === d)) && (a < 31n))) {
              return [sym("sub-i"), dst, a, k];
            } else {
              return null;
            }
          }
          case sym("sub-r"):
          {
            const dst = nth(1n, ins1);
            const a = nth(2n, ins1);
            const b = nth(3n, ins1);
            if (((dst < 31n) && (al_truthy(dDead1) || (dst === d)) && (b === d) && (!(a === d)) && (a < 31n))) {
              return [sym("add-i"), dst, a, k];
            } else {
              return null;
            }
          }
          default:
          {
            return null;
          }
        }
      } else {
        return null;
      }
    }
    case sym("cset"):
    {
      const cc = nth(2n, ins);
      if ((xaBeA64CcCode(cc) >= 14n)) {
        return null;
      } else {
        switch (op1) {
          case sym("cbz"):
          case sym("cbnz"):
          {
            if ((al_truthy(dDead1) && al_equal(nth(1n, ins1), d))) {
              return [sym("bcond"), (al_eq(op1, sym("cbz")) ? xaBeA64InvertCc(cc) : cc), nth(2n, ins1)];
            } else {
              return null;
            }
          }
          case sym("add-r"):
          {
            const dst = nth(1n, ins1);
            const a = nth(2n, ins1);
            const b = nth(3n, ins1);
            if ((!(al_truthy(dDead1) || al_equal(dst, d)))) {
              return null;
            } else if ((al_equal(a, d) && (!(al_equal(b, d))) && (b < 31n))) {
              return [sym("csinc"), dst, b, b, xaBeA64InvertCc(cc)];
            } else if ((al_equal(b, d) && (!(al_equal(a, d))) && (a < 31n))) {
              return [sym("csinc"), dst, a, a, xaBeA64InvertCc(cc)];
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
    }
    default:
    {
      return xaBeA64PeepBwdFuse2G2(ins, ins1, dDead1, rest, flagM, ftFdead, op, op1, d);
    }
  }
}

/**
 * Dispatch group 2 of `xa-be-a64-peep-bwd-fuse2` covering the `neg-r` through `ubfm sbfm` arms, split out to
 * respect the function size cap; unmatched keys fall through to `xa-be-a64-peep-bwd-fuse2-g3`.
 */
// local
function xaBeA64PeepBwdFuse2G2(ins: unknown, ins1: unknown, dDead1: unknown, rest: unknown, flagM: unknown, ftFdead: unknown, op: unknown, op1: unknown, d: unknown): unknown {
  switch (op) {
    case sym("neg-r"):
    {
      if ((al_eq(op1, sym("csel")) && (al_truthy(dDead1) || al_equal(nth(1n, ins1), d)))) {
        return xaBeA64PeepFoldCselOp(ins, ins1);
      } else {
        return null;
      }
    }
    case sym("mvn-r"):
    {
      const s = nth(2n, ins);
      if ((al_eq(op1, sym("and-r")) && (s < 31n) && (al_truthy(dDead1) || al_equal(nth(1n, ins1), d)))) {
        const dst = nth(1n, ins1);
        const a = nth(2n, ins1);
        const b = nth(3n, ins1);
        if ((al_equal(a, d) && (!(al_equal(b, d))) && (b < 31n))) {
          return [sym("bic-r"), dst, b, s];
        } else if ((al_equal(b, d) && (!(al_equal(a, d))) && (a < 31n))) {
          return [sym("bic-r"), dst, a, s];
        } else {
          return null;
        }
      } else if ((al_eq(op1, sym("csel")) && (al_truthy(dDead1) || al_equal(nth(1n, ins1), d)))) {
        return xaBeA64PeepFoldCselOp(ins, ins1);
      } else {
        return null;
      }
    }
    case sym("add-i"):
    case sym("sub-i"):
    {
      const cf = (
        (al_eq(op, sym("add-i")) &&
          al_eq(op1, sym("csel")) &&
          (al_truthy(dDead1) || al_equal(nth(1n, ins1), d)))
          ? xaBeA64PeepFoldCselOp(ins, ins1)
          : null
      );
      if ((!(cf === null))) {
        return cf;
      } else {
        return xaBeA64PeepBwdFoldAddMem(ins, ins1, dDead1);
      }
    }
    case sym("add-r"):
    case sym("add-r-lsl"):
    {
      const rn = nth(2n, ins);
      const rm = nth(3n, ins);
      const sh = (al_eq(op, sym("add-r-lsl")) ? nth(4n, ins) : 0n);
      if ((!((rn < 31n) && (rm < 31n) && al_equal(nth(2n, ins1), d) && al_equal(nth(3n, ins1), 0n)))) {
        return null;
      } else {
        const li = xaBeA64PeepLoadRxInfo(op1);
        if (((!(li === null)) &&
          al_truthy((
            al_truthy(xaBeA64PeepFpRxOpP(head(li)))
              ? dDead1
              : (al_truthy(dDead1) ? dDead1 : al_equal(nth(1n, ins1), d))
          )))) {
          if ((sh === 0n)) {
            return [head(li), nth(1n, ins1), rn, rm, 0n];
          } else if (((tail(li) > 0n) && (sh === tail(li)))) {
            return [head(li), nth(1n, ins1), rn, rm, 1n];
          } else {
            return null;
          }
        } else {
          const si = xaBeA64PeepStoreRxInfo(op1);
          if (((!(si === null)) &&
            al_truthy(dDead1) &&
            (al_truthy(xaBeA64PeepFpRxOpP(head(si))) || (!(al_equal(nth(1n, ins1), d)))))) {
            if ((sh === 0n)) {
              return [head(si), nth(1n, ins1), rn, rm, 0n];
            } else if (((tail(si) > 0n) && (sh === tail(si)))) {
              return [head(si), nth(1n, ins1), rn, rm, 1n];
            } else {
              return null;
            }
          } else {
            return null;
          }
        }
      }
    }
    case sym("and-bm"):
    case sym("and-bm0"):
    {
      const rn = nth(2n, ins);
      const immr = nth(3n, ins);
      const imms = nth(4n, ins);
      if ((!(rn < 31n))) {
        return null;
      } else {
        switch (op1) {
          case sym("cbz"):
          case sym("cbnz"):
          {
            if ((al_eq(op, sym("and-bm")) && (imms === 0n) && al_truthy(dDead1) && al_equal(nth(1n, ins1), d))) {
              return [
                (al_eq(op1, sym("cbz")) ? sym("tbz") : sym("tbnz")),
                rn,
                (al_wrap((64n - immr)) & 63n),
                nth(2n, ins1)
              ];
            } else {
              return null;
            }
          }
          case sym("cmp-i"):
          {
            if ((al_truthy(dDead1) &&
              al_equal(nth(1n, ins1), d) &&
              al_equal(nth(2n, ins1), 0n) &&
              al_truthy(xaBeA64PeepCFreeReadersP(rest, flagM, ftFdead, 16n)))) {
              return [(al_eq(op, sym("and-bm")) ? sym("tst-bm") : sym("tst-bm0")), rn, immr, imms];
            } else {
              return null;
            }
          }
          case sym("ubfm"):
          {
            if ((al_eq(op, sym("and-bm")) &&
              al_equal(nth(2n, ins1), d) &&
              al_equal(nth(4n, ins1), 63n) &&
              (al_truthy(dDead1) || al_equal(nth(1n, ins1), d)))) {
              const r = (al_wrap((64n - immr)) & 63n);
              const w = al_wrap((imms + 1n));
              const sh = nth(3n, ins1);
              if (((al_wrap((r + w)) <= 64n) && (r <= sh) && (sh < al_wrap((r + w))))) {
                return [sym("ubfm"), nth(1n, ins1), rn, sh, al_wrap((al_wrap((r + w)) - 1n))];
              } else {
                return null;
              }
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
    }
    case sym("ubfm"):
    case sym("sbfm"):
    {
      const sk = xaBeA64PeepShiftKind(ins);
      const rn = nth(2n, ins);
      if (((sk === null) || (!(rn < 31n)))) {
        return null;
      } else if (((al_eq(head(sk), sym("lsr")) || al_eq(head(sk), sym("asr"))) &&
        al_eq(op1, sym("and-bm")) &&
        al_equal(nth(2n, ins1), d) &&
        al_equal(nth(3n, ins1), 0n) &&
        (al_truthy(dDead1) || al_equal(nth(1n, ins1), d)) &&
        (al_wrap((tail(sk) + nth(4n, ins1))) <= 63n))) {
        return [sym("ubfm"), nth(1n, ins1), rn, tail(sk), al_wrap((tail(sk) + nth(4n, ins1)))];
      } else if ((al_eq(head(sk), sym("lsl")) &&
        (al_eq(op1, sym("sbfm")) || al_eq(op1, sym("ubfm"))) &&
        al_equal(nth(2n, ins1), d) &&
        al_equal(nth(4n, ins1), 63n) &&
        (nth(3n, ins1) >= tail(sk)) &&
        (al_truthy(dDead1) || al_equal(nth(1n, ins1), d)))) {
        return [op1, nth(1n, ins1), rn, al_wrap((nth(3n, ins1) - tail(sk))), al_wrap((63n - tail(sk)))];
      } else if ((al_eq(head(sk), sym("asr")) &&
        al_eq(op1, sym("sbfm")) &&
        al_equal(nth(2n, ins1), d) &&
        al_equal(nth(3n, ins1), 0n) &&
        (al_truthy(dDead1) || al_equal(nth(1n, ins1), d)) &&
        (al_wrap((tail(sk) + nth(4n, ins1))) <= 63n))) {
        return [sym("sbfm"), nth(1n, ins1), rn, tail(sk), al_wrap((tail(sk) + nth(4n, ins1)))];
      } else if ((al_eq(op1, sym("cmp-r")) &&
        al_truthy(dDead1) &&
        al_equal(nth(2n, ins1), d) &&
        (!(al_equal(nth(1n, ins1), d))) &&
        (nth(1n, ins1) < 31n))) {
        return [
          (() => {
            switch (head(sk)) {
              case sym("lsl"):
              {
                return sym("cmp-r-lsl");
              }
              case sym("lsr"):
              {
                return sym("cmp-r-lsr");
              }
              default:
              {
                return sym("cmp-r-asr");
              }
            }
          })(),
          nth(1n, ins1),
          rn,
          tail(sk)
        ];
      } else if ((al_eq(op1, sym("tst-r")) && al_truthy(dDead1))) {
        const a = nth(1n, ins1);
        const b = nth(2n, ins1);
        const top = (() => {
          switch (head(sk)) {
            case sym("lsl"):
            {
              return sym("tst-r-lsl");
            }
            case sym("lsr"):
            {
              return sym("tst-r-lsr");
            }
            default:
            {
              return sym("tst-r-asr");
            }
          }
        })();
        if ((al_equal(b, d) && (!(al_equal(a, d))) && (a < 31n))) {
          return [top, a, rn, tail(sk)];
        } else if ((al_equal(a, d) && (!(al_equal(b, d))) && (b < 31n))) {
          return [top, b, rn, tail(sk)];
        } else {
          return null;
        }
      } else {
        const mop = xaBeA64PeepShOp(op1, head(sk));
        if (((mop === null) || (!(al_truthy(dDead1) || al_equal(nth(1n, ins1), d))))) {
          return null;
        } else {
          const dst = nth(1n, ins1);
          const a = nth(2n, ins1);
          const b = nth(3n, ins1);
          if ((al_equal(b, d) && (!(al_equal(a, d))) && (a < 31n))) {
            return [mop, dst, a, rn, tail(sk)];
          } else if (((!(al_eq(op1, sym("sub-r")))) && al_equal(a, d) && (!(al_equal(b, d))) && (b < 31n))) {
            return [mop, dst, b, rn, tail(sk)];
          } else {
            return null;
          }
        }
      }
    }
    default:
    {
      return xaBeA64PeepBwdFuse2G3(ins, ins1, dDead1, op, op1, d);
    }
  }
}

/**
 * Dispatch group 3 of `xa-be-a64-peep-bwd-fuse2` covering the `mul` through `adr-lbl` arms, split out to
 * respect the function size cap; it also holds the original fallback.
 */
// local
function xaBeA64PeepBwdFuse2G3(ins: unknown, ins1: unknown, dDead1: unknown, op: unknown, op1: unknown, d: unknown): unknown {
  switch (op) {
    case sym("mul"):
    {
      if ((!(al_truthy(dDead1) ||
        ((al_eq(op1, sym("add-r")) || al_eq(op1, sym("sub-r"))) && al_equal(nth(1n, ins1), d))))) {
        return null;
      } else if (al_eq(op1, sym("add-r"))) {
        const dst = nth(1n, ins1);
        const a = nth(2n, ins1);
        const b = nth(3n, ins1);
        if ((al_equal(a, d) && (!(al_equal(b, d))) && (b < 31n))) {
          return [sym("madd"), dst, nth(2n, ins), nth(3n, ins), b];
        } else if ((al_equal(b, d) && (!(al_equal(a, d))) && (a < 31n))) {
          return [sym("madd"), dst, nth(2n, ins), nth(3n, ins), a];
        } else {
          return null;
        }
      } else if (al_eq(op1, sym("sub-r"))) {
        const dst = nth(1n, ins1);
        const a = nth(2n, ins1);
        const b = nth(3n, ins1);
        if ((al_equal(b, d) && (!(al_equal(a, d))) && (a < 31n))) {
          return [sym("msub"), dst, nth(2n, ins), nth(3n, ins), a];
        } else {
          return null;
        }
      } else {
        return null;
      }
    }
    case sym("adr-lbl"):
    {
      const lbl = nth(2n, ins);
      if ((!al_truthy(xaBeA64PeepAligned8LblP(lbl)))) {
        return null;
      } else {
        switch (op1) {
          case sym("ldr-x"):
          case sym("ldur-x"):
          {
            if ((al_equal(nth(2n, ins1), d) &&
              al_equal(nth(3n, ins1), 0n) &&
              (nth(1n, ins1) < 31n) &&
              (al_truthy(dDead1) || al_equal(nth(1n, ins1), d)))) {
              return [sym("adr-ldr-x"), nth(1n, ins1), lbl];
            } else {
              return null;
            }
          }
          case sym("str-x"):
          case sym("stur-x"):
          {
            if ((al_truthy(dDead1) &&
              al_equal(nth(2n, ins1), d) &&
              al_equal(nth(3n, ins1), 0n) &&
              (!(al_equal(nth(1n, ins1), d))))) {
              return [sym("adr-str-x"), nth(1n, ins1), d, lbl];
            } else {
              return null;
            }
          }
          case sym("add-i"):
          {
            if ((al_equal(nth(2n, ins1), d) &&
              (nth(1n, ins1) < 31n) &&
              (nth(3n, ins1) >= 0n) &&
              (nth(3n, ins1) <= 7n) &&
              (al_truthy(dDead1) || al_equal(nth(1n, ins1), d)))) {
              return [sym("adr-lbl-add"), nth(1n, ins1), lbl, nth(3n, ins1)];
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
    }
    default:
    {
      return null;
    }
  }
}

/**
 * Like `xa-be-a64-peep-flags-dead-blk-p`, but uses `ft-fdead` on block fallthrough and steps past flag-transparent
 * `cbz`/`cbnz`/`tbz`/`tbnz` when the branch target also kills NZCV.
 */
// local
function xaBeA64PeepFlagsDeadBlkFtP(rest: unknown, flagM: unknown, ftFdead: unknown, fuel: unknown): unknown {
  if ((fuel <= 0n)) {
    return null;
  } else if ((rest === null)) {
    return ftFdead;
  } else {
    const ins = head(rest);
    const op = head(ins);
    if (al_truthy(xaBeA64PeepFlagSinkP(op))) {
      return true;
    } else if (al_truthy(xaBeA64PeepFlagReaderP(op))) {
      return null;
    } else if (al_eq(op, sym("b"))) {
      return (
        al_bool((!(al_truthy(xaBeX64PeepLocalLblP(nth(1n, ins)))))) ||
        (al_bool((!(flagM === null))) && al_bool(flagM.has(nth(1n, ins))))
      );
    } else if ((al_eq(op, sym("cbz")) ||
      al_eq(op, sym("cbnz")) ||
      al_eq(op, sym("cbz-far")) ||
      al_eq(op, sym("cbnz-far")))) {
      const tgt = nth(2n, ins);
      if (((!al_truthy(xaBeX64PeepLocalLblP(tgt))) || ((!(flagM === null)) && flagM.has(tgt)))) {
        return xaBeA64PeepFlagsDeadBlkFtP(tail(rest), flagM, ftFdead, al_wrap((fuel - 1n)));
      } else {
        return null;
      }
    } else if ((al_eq(op, sym("tbz")) ||
      al_eq(op, sym("tbnz")) ||
      al_eq(op, sym("tbz-far")) ||
      al_eq(op, sym("tbnz-far")))) {
      const tgt = nth(3n, ins);
      if (((!al_truthy(xaBeX64PeepLocalLblP(tgt))) || ((!(flagM === null)) && flagM.has(tgt)))) {
        return xaBeA64PeepFlagsDeadBlkFtP(tail(rest), flagM, ftFdead, al_wrap((fuel - 1n)));
      } else {
        return null;
      }
    } else if ((al_eq(op, sym("lbl")) || al_eq(op, sym("b-far")) || al_eq(op, sym("br")))) {
      return null;
    } else {
      return xaBeA64PeepFlagsDeadBlkFtP(tail(rest), flagM, ftFdead, al_wrap((fuel - 1n)));
    }
  }
}

/**
 * Fold `cset r cc; [neg-r t s;] cmp-i r 0; csel/csinc/csinv/csneg/bcond ... eq/ne` when `r` and NZCV flags are dead.
 * Returns `(fused-ins tail-out tail-lout)` or nil.
 */
export function xaBeA64PeepBwdFuseCsetCmp(ins: unknown, out: unknown, lout: unknown, flagM: unknown, ftFdead: unknown): unknown {
  const r = nth(1n, ins);
  const cc = nth(2n, ins);
  if (((r < 0n) || (r > 25n) || (xaBeA64CcCode(cc) >= 14n) || (!(pairp(out) && pairp(tail(out)))))) {
    return null;
  } else {
    const o0 = head(out);
    const o1 = head(tail(out));
    const rbit = xaBeA64PeepGbit(r);
    if ((al_eq(head(o0), sym("cmp-i")) &&
      al_equal(nth(1n, o0), r) &&
      al_equal(nth(2n, o0), 0n) &&
      (al_eq(head(o1), sym("csel")) ||
        al_eq(head(o1), sym("csinc")) ||
        al_eq(head(o1), sym("csinv")) ||
        al_eq(head(o1), sym("csneg"))) &&
      (al_equal(nth(4n, o1), "ne") || al_equal(nth(4n, o1), "eq")) &&
      (!(al_equal(nth(2n, o1), r))) &&
      (!(al_equal(nth(3n, o1), r))))) {
      const liveAft = head(tail(lout));
      const tailOut = tail(tail(out));
      const tailLout = tail(tail(lout));
      if (((al_equal(nth(1n, o1), r) || ((liveAft & rbit) === 0n)) &&
        al_truthy(xaBeA64PeepFlagsDeadBlkFtP(tailOut, flagM, ftFdead, 16n)))) {
        const effCc = (al_equal(nth(4n, o1), "ne") ? cc : xaBeA64InvertCc(cc));
        return [[head(o1), nth(1n, o1), nth(2n, o1), nth(3n, o1), effCc], tailOut, tailLout];
      } else {
        return null;
      }
    } else if ((al_eq(head(o0), sym("cmp-i")) &&
      al_equal(nth(1n, o0), r) &&
      al_equal(nth(2n, o0), 0n) &&
      al_eq(head(o1), sym("bcond")) &&
      (al_equal(nth(1n, o1), "ne") || al_equal(nth(1n, o1), "eq")))) {
      const liveAft = head(tail(lout));
      const tailOut = tail(tail(out));
      const tailLout = tail(tail(lout));
      const tgt = nth(2n, o1);
      if ((((liveAft & rbit) === 0n) &&
        al_truthy(xaBeA64PeepFlagsDeadBlkFtP(tailOut, flagM, ftFdead, 16n)) &&
        ((!al_truthy(xaBeX64PeepLocalLblP(tgt))) || flagM.has(tgt)))) {
        const effCc = (al_equal(nth(1n, o1), "ne") ? cc : xaBeA64InvertCc(cc));
        return [[sym("bcond"), effCc, tgt], tailOut, tailLout];
      } else {
        return null;
      }
    } else if ((al_eq(head(o0), sym("neg-r")) &&
      pairp(tail(tail(out))) &&
      al_truthy((() => {
        const o2 = head(tail(tail(out)));
        return (
          al_eq(head(o1), sym("cmp-i")) &&
          (
            al_equal(nth(1n, o1), r) &&
            (
              al_equal(nth(2n, o1), 0n) &&
              (al_eq(head(o2), sym("csel")) && (al_equal(nth(4n, o2), "ne") || al_equal(nth(4n, o2), "eq")))
            )
          )
        );
      })()))) {
      const treg = nth(1n, o0);
      const sreg = nth(2n, o0);
      const o2 = head(tail(tail(out)));
      const dst = nth(1n, o2);
      const a = nth(2n, o2);
      const b = nth(3n, o2);
      const c2 = nth(4n, o2);
      const liveAft = head(tail(tail(lout)));
      const tailOut = tail(tail(tail(out)));
      const tailLout = tail(tail(tail(lout)));
      if (((treg >= 0n) &&
        (treg <= 25n) &&
        (!(al_equal(treg, r))) &&
        (!(al_equal(sreg, r))) &&
        (!(al_equal(treg, sreg))) &&
        (sreg < 31n) &&
        (al_equal(dst, r) || ((liveAft & rbit) === 0n)) &&
        (al_equal(dst, treg) || ((liveAft & xaBeA64PeepGbit(treg)) === 0n)) &&
        al_truthy(xaBeA64PeepFlagsDeadBlkP(tailOut, flagM, 16n)))) {
        const effCc = (al_equal(c2, "ne") ? cc : xaBeA64InvertCc(cc));
        if ((al_equal(a, treg) && al_equal(b, sreg))) {
          return [[sym("csneg"), dst, sreg, sreg, xaBeA64InvertCc(effCc)], tailOut, tailLout];
        } else if ((al_equal(a, sreg) && al_equal(b, treg))) {
          return [[sym("csneg"), dst, sreg, sreg, effCc], tailOut, tailLout];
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

/** Check whether `op` is a pure flag-only compare/test opcode safe to delete when immediately overwritten by a flag sink. */
export function xaBeA64PeepPureCmpP(op: unknown): unknown {
  switch (op) {
    case sym("cmp-i"):
    case sym("cmn-i"):
    case sym("cmp-i12"):
    case sym("cmn-i12"):
    case sym("cmp-r"):
    case sym("cmp-r-lsl"):
    case sym("cmp-r-lsr"):
    case sym("cmp-r-asr"):
    case sym("tst-bm"):
    case sym("tst-bm0"):
    case sym("tst-r"):
    case sym("tst-r-lsl"):
    case sym("tst-r-lsr"):
    case sym("tst-r-asr"):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** Return the highest zero-extended bit index for a narrow zero-extending load opcode (`ldr-b/h/w`), or -1. */
export function xaBeA64PeepZloadTop(op: unknown): unknown {
  switch (op) {
    case sym("ldr-b"):
    case sym("ldur-b"):
    case sym("ldr-rb"):
    {
      return 7n;
    }
    case sym("ldr-h"):
    case sym("ldur-h"):
    case sym("ldr-rh"):
    {
      return 15n;
    }
    case sym("ldr-w"):
    case sym("ldur-w"):
    case sym("ldr-rw"):
    {
      return 31n;
    }
    default:
    {
      return -1n;
    }
  }
}

/**
 * Fold an address add across one independent ordinary load without changing memory order.
 * The load must neither consume the address temporary nor overwrite either component of the address.
 */
export function xaBeA64PeepBwdFoldAddrMiddle(ins: unknown, mid: unknown, mem: unknown, laft: unknown): unknown {
  const d = nth(1n, ins);
  const rn = nth(2n, ins);
  const rm = nth(3n, ins);
  const op = head(mid);
  if (((d >= 0n) &&
    (d <= 25n) &&
    ((!(xaBeA64PeepLoadWk(op) === null)) ||
      al_truthy((() => {
        switch (op) {
          case sym("ldr-rx"):
          case sym("ldr-rw"):
          case sym("ldrsw-rx"):
          case sym("ldr-rh"):
          case sym("ldrsh-rx"):
          case sym("ldr-rb"):
          case sym("ldrsb-rx"):
          {
            return true;
          }
          default:
          {
            return null;
          }
        }
      })())) &&
    (!(al_equal(nth(1n, mid), rn))) &&
    (!(al_equal(nth(1n, mid), rm))) &&
    (!(al_equal(nth(1n, mid), d))) &&
    (!(al_equal(nth(2n, mid), d))) &&
    ((!(xaBeA64PeepLoadWk(op) === null)) || (!(al_equal(nth(3n, mid), d)))) &&
    pairp(tail(tail(mem))) &&
    al_equal(nth(2n, mem), d))) {
    return xaBeA64PeepBwdFuse2(ins, mem, al_bool(((laft & xaBeA64PeepGbit(d)) === 0n)), null, null, null);
  } else {
    return null;
  }
}

/**
 * Fold 3-instruction backward patterns, returning `(kind ins-a ins-b tail-out tail-lout laft)` or nil.
 * Keep independent loads in place when eliding an address calculation or a shifted comparison temporary.
 */
export function xaBeA64PeepBwdFuse3(ins: unknown, out: unknown, lout: unknown, flagM: unknown, ftFdead: unknown): unknown {
  if ((!(pairp(out) && pairp(tail(out))))) {
    return null;
  } else {
    const op = head(ins);
    const o0 = head(out);
    const o1 = head(tail(out));
    const tailOut = tail(tail(out));
    const tailLout = tail(tail(lout));
    if ((al_eq(op, sym("add-r")) || al_eq(op, sym("add-r-lsl")))) {
      const laft = head(tail(lout));
      const fused = xaBeA64PeepBwdFoldAddrMiddle(ins, o0, o1, laft);
      if ((fused === null)) {
        return null;
      } else {
        return [sym("addr"), o0, fused, tailOut, tailLout, laft];
      }
    } else if (((al_eq(op, sym("ubfm")) || al_eq(op, sym("sbfm"))) &&
      al_eq(head(o0), sym("cmp-r")) &&
      al_eq(head(o1), sym("bcond")))) {
      const d = nth(1n, ins);
      const rn = nth(2n, ins);
      const sk = xaBeA64PeepShiftKind(ins);
      const b = nth(2n, o0);
      const cc = nth(1n, o1);
      const tgt = nth(2n, o1);
      const sw = xaBeA64SwapCc(cc);
      if (((!(sk === null)) &&
        (!(sw === null)) &&
        (d >= 0n) &&
        (d <= 25n) &&
        (rn < 31n) &&
        al_equal(nth(1n, o0), d) &&
        (!(al_equal(b, d))) &&
        (b < 31n) &&
        ((head(lout) & xaBeA64PeepGbit(d)) === 0n) &&
        al_truthy(((tailOut === null) ? ftFdead : xaBeA64PeepFlagsDeadBlkP(tailOut, flagM, 16n))) &&
        ((!al_truthy(xaBeX64PeepLocalLblP(tgt))) || flagM.has(tgt)))) {
        const cop = (() => {
          switch (head(sk)) {
            case sym("lsl"):
            {
              return sym("cmp-r-lsl");
            }
            case sym("lsr"):
            {
              return sym("cmp-r-lsr");
            }
            default:
            {
              return sym("cmp-r-asr");
            }
          }
        })();
        return [sym("shcmp"), [cop, b, rn, tail(sk)], [sym("bcond"), sw, tgt], tailOut, tailLout, head(tail(lout))];
      } else {
        return null;
      }
    } else if (al_eq(op, sym("mul"))) {
      const d = nth(1n, ins);
      const rn = nth(2n, ins);
      const rm = nth(3n, ins);
      const op1 = head(o1);
      const laft = head(tail(lout));
      if (((d >= 0n) &&
        (d <= 25n) &&
        (rn < 31n) &&
        (rm < 31n) &&
        (al_eq(op1, sym("add-r")) || al_eq(op1, sym("sub-r"))) &&
        al_truthy(xaBeA64PeepPureRegMidP(o0)) &&
        al_truthy((() => {
          const md = nth(1n, o0);
          return (
            al_bool((!(al_equal(md, d)))) &&
            (
              al_bool((!(al_equal(md, rn)))) &&
              (al_bool((!(al_equal(md, rm)))) && al_bool((!(al_truthy(xaBeA64PeepMidReadsP(o0, d))))))
            )
          );
        })()) &&
        (al_equal(nth(1n, o1), d) || ((laft & xaBeA64PeepGbit(d)) === 0n)))) {
        const fused = xaBeA64PeepBwdFuse2(ins, o1, al_bool(((laft & xaBeA64PeepGbit(d)) === 0n)), null, null, null);
        if ((fused === null)) {
          return null;
        } else {
          return [sym("madd"), o0, fused, tailOut, tailLout, laft];
        }
      } else {
        return null;
      }
    } else if (((xaBeA64PeepZloadTop(op) >= 0n) &&
      al_eq(head(o0), sym("ubfm")) &&
      (al_eq(head(o1), sym("cmp-i")) || al_eq(head(o1), sym("sub-i"))))) {
      const ztop = xaBeA64PeepZloadTop(op);
      const d = nth(1n, ins);
      const d2 = nth(1n, o0);
      const immr = nth(3n, o0);
      const imms = nth(4n, o0);
      const isLsl = (al_bool((immr >= 1n)) && al_bool((imms === al_wrap((immr - 1n)))));
      const k = (al_truthy(isLsl) ? al_wrap((64n - immr)) : 0n);
      const laft = head(tail(lout));
      if ((al_eq(head(o1), sym("cmp-i")) &&
        al_truthy(isLsl) &&
        (d >= 0n) &&
        (d <= 25n) &&
        (d2 >= 0n) &&
        (d2 <= 25n) &&
        al_equal(nth(2n, o0), d) &&
        al_equal(nth(1n, o1), d2) &&
        (al_wrap((ztop + k)) <= 62n) &&
        ((laft & xaBeA64PeepGbit(d2)) === 0n) &&
        al_truthy((() => {
          const imm = nth(2n, o1);
          if ((k >= 12n)) {
            return al_bool((imm === 0n));
          } else {
            return al_bool(((imm & al_wrap((al_wrap((1n << (k & 63n))) - 1n))) === 0n));
          }
        })()))) {
        const imm = nth(2n, o1);
        return [
          sym("zcmp"),
          ins,
          [sym("cmp-i"), d, ((k >= 12n) ? 0n : (imm >> (k & 63n)))],
          tailOut,
          tailLout,
          laft
        ];
      } else if ((al_eq(head(o1), sym("sub-i")) &&
        al_truthy(isLsl) &&
        (k < 12n) &&
        (d >= 0n) &&
        (d <= 25n) &&
        (d2 >= 0n) &&
        (d2 <= 25n) &&
        al_equal(nth(2n, o0), d) &&
        al_equal(nth(2n, o1), d2) &&
        (al_wrap((ztop + k)) <= 62n) &&
        ((laft & xaBeA64PeepGbit(d2)) === 0n) &&
        pairp(tailOut) &&
        pairp(tail(tailOut)) &&
        al_truthy((() => {
          const dst = nth(1n, o1);
          const o2 = head(tailOut);
          const o3 = head(tail(tailOut));
          const lo = nth(3n, o1);
          const mask = al_wrap((al_wrap((1n << (k & 63n))) - 1n));
          return (
            (dst >= 0n)
              ? (
                (dst <= 25n)
                  ? (
                    (!(dst === d))
                      ? (
                        al_eq(head(o2), sym("cmp-i"))
                          ? (
                            al_equal(nth(1n, o2), dst)
                              ? (
                                ((lo & mask) === 0n)
                                  ? (
                                    ((nth(2n, o2) & mask) === 0n)
                                      ? (
                                        ((head(tailLout) & xaBeA64PeepGbit(dst)) === 0n)
                                          ? (
                                            al_eq(head(o3), sym("bcond"))
                                              ? (
                                                al_truthy((() => {
                                                  const cc = nth(1n, o3);
                                                  return (
                                                    al_equal(cc, "ls") ||
                                                    (
                                                      al_equal(cc, "hi") ||
                                                      (
                                                        al_equal(cc, "cc") ||
                                                        (
                                                          al_equal(cc, "lo") ||
                                                          (al_equal(cc, "cs") || (al_equal(cc, "hs") || (al_equal(cc, "eq") || al_equal(cc, "ne"))))
                                                        )
                                                      )
                                                    )
                                                  );
                                                })())
                                                  ? (() => {
                                                    const afterO3 = tail(tail(tailOut));
                                                    const tgt = nth(2n, o3);
                                                    return (
                                                      al_truthy(((afterO3 === null) ? ftFdead : xaBeA64PeepFlagsDeadBlkP(afterO3, flagM, 16n)))
                                                        ? (al_bool((!al_truthy(xaBeX64PeepLocalLblP(tgt)))) || al_bool(flagM.has(tgt)))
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
          );
        })()))) {
        const dst = nth(1n, o1);
        const o2 = head(tailOut);
        const lo2 = (nth(3n, o1) >> (k & 63n));
        const span2 = (nth(2n, o2) >> (k & 63n));
        const lAfterO2 = head(tailLout);
        const lBeforeO2 = (lAfterO2 | xaBeA64PeepGbit(dst));
        return [
          sym("zrng"),
          ins,
          [sym("sub-i"), dst, d, lo2],
          cons([sym("cmp-i"), dst, span2], tail(tailOut)),
          tailLout,
          lBeforeO2
        ];
      } else {
        return null;
      }
    } else if (al_eq(op, sym("cset"))) {
      const r = nth(1n, ins);
      const cc = nth(2n, ins);
      if (((r < 0n) ||
        (r > 25n) ||
        (xaBeA64CcCode(cc) >= 14n) ||
        (!(al_eq(head(o0), sym("cmp-i")) && al_equal(nth(1n, o0), r) && al_equal(nth(2n, o0), 0n))))) {
        return null;
      } else {
        const op1 = head(o1);
        const laft = head(tail(lout));
        if (((al_eq(op1, sym("csel")) ||
            al_eq(op1, sym("csinc")) ||
            al_eq(op1, sym("csinv")) ||
            al_eq(op1, sym("csneg"))) &&
          (al_equal(nth(4n, o1), "ne") || al_equal(nth(4n, o1), "eq")) &&
          al_truthy(xaBeA64PeepFlagsDeadBlkFtP(tailOut, flagM, ftFdead, 16n)))) {
          const effCc = (al_equal(nth(4n, o1), "ne") ? cc : xaBeA64InvertCc(cc));
          return [sym("cset2"), ins, [op1, nth(1n, o1), nth(2n, o1), nth(3n, o1), effCc], tailOut, tailLout, laft];
        } else if ((al_eq(op1, sym("bcond")) &&
          (al_equal(nth(1n, o1), "ne") || al_equal(nth(1n, o1), "eq")) &&
          al_truthy((() => {
            const tgt = nth(2n, o1);
            return (
              al_truthy(xaBeA64PeepFlagsDeadBlkFtP(tailOut, flagM, ftFdead, 16n))
                ? (al_bool((!al_truthy(xaBeX64PeepLocalLblP(tgt)))) || al_bool(flagM.has(tgt)))
                : null
            );
          })()))) {
          const effCc = (al_equal(nth(1n, o1), "ne") ? cc : xaBeA64InvertCc(cc));
          return [sym("cset2"), ins, [sym("bcond"), effCc, nth(2n, o1)], tailOut, tailLout, laft];
        } else {
          return null;
        }
      }
    } else if ((al_eq(op, sym("neg-r")) ||
      al_eq(op, sym("mvn-r")) ||
      al_eq(op, sym("add-i")) ||
      al_eq(op, sym("movz")) ||
      al_eq(op, sym("movn")))) {
      return xaBeA64PeepFoldCselFuse3(ins, out, lout);
    } else {
      return null;
    }
  }
}

/**
 * Drop a redundant exact-equal pure compare `ins` appearing after 1..3 non-flag-writing conditional ops
 * (`cset`/`csel`/`csinc`/`csinv`/`csneg`) that leave `ins`'s operand GPR(s) untouched. Returns `(out . lout)` or nil.
 */
// local
function xaBeA64PeepDropDupCmpLoop(ins: unknown, r1: unknown, r2: unknown, out: unknown, lout: unknown, steps: unknown, accO: unknown, accL: unknown): unknown {
  if (((out === null) || (steps <= 0n))) {
    return null;
  } else {
    const cur = head(out);
    const cop = head(cur);
    if (al_equal(cur, ins)) {
      return cons(xaRevPrepend(accO, tail(out)), xaRevPrepend(accL, tail(lout)));
    } else if (((al_eq(cop, sym("cset")) ||
        al_eq(cop, sym("csel")) ||
        al_eq(cop, sym("csinc")) ||
        al_eq(cop, sym("csinv")) ||
        al_eq(cop, sym("csneg"))) &&
      (!(al_equal(nth(1n, cur), r1))) &&
      (!(al_equal(nth(1n, cur), r2))))) {
      return xaBeA64PeepDropDupCmpLoop(ins, r1, r2, tail(out), tail(lout), al_wrap((steps - 1n)), cons(cur, accO), cons(head(lout), accL));
    } else {
      return null;
    }
  }
}

// local
function xaBeA64PeepDropDupCmp(ins: unknown, out: unknown, lout: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case sym("cmp-r"):
    case sym("tst-r"):
    {
      return xaBeA64PeepDropDupCmpLoop(ins, nth(1n, ins), nth(2n, ins), out, lout, 4n, null, null);
    }
    case sym("cmp-i"):
    case sym("cmn-i"):
    case sym("tst-bm"):
    case sym("tst-bm0"):
    {
      return xaBeA64PeepDropDupCmpLoop(ins, nth(1n, ins), -1n, out, lout, 4n, null, null);
    }
    default:
    {
      return null;
    }
  }
}

/** Compute the distance (`0..4`) to the first `(mov-rr ...)` in `out` before any barrier, or `5` when none exists. */
// local
function xaBeA64PeepMovDist(out: unknown, idx: unknown): unknown {
  if (((out === null) || (idx >= 5n))) {
    return 5n;
  } else {
    const op = head(head(out));
    if (al_eq(op, sym("mov-rr"))) {
      return idx;
    } else if (al_truthy(xaBeA64PeepRetgtBarrierP(op))) {
      return 5n;
    } else {
      return xaBeA64PeepMovDist(tail(out), al_wrap((idx + 1n)));
    }
  }
}

/** Advance `dmov` when prepending instruction with opcode `op` onto `out`. */
// local
function xaBeA64PeepNextDmov(op: unknown, dmov: unknown): unknown {
  if (al_eq(op, sym("mov-rr"))) {
    return 0n;
  } else if (al_truthy(xaBeA64PeepRetgtBarrierP(op))) {
    return 5n;
  } else if ((dmov < 5n)) {
    return al_wrap((dmov + 1n));
  } else {
    return 5n;
  }
}

/** Fast 6-arg backward single-block pass with exact `dmov` tracking and packed `bcfg = (vec bl-use trap-live call-use-m flag-m ft-fdead)`. */
// local
function xaBeA64PeepBwdBlkFast(revInsns: unknown, live: unknown, out: unknown, lout: unknown, dmov: unknown, bcfg: unknown): unknown {
  if ((revInsns === null)) {
    return out;
  } else {
    const ins = head(revInsns);
    const rem = tail(revInsns);
    const op = head(ins);
    const blUse = al_at(bcfg, 0n);
    const trapLive = al_at(bcfg, 1n);
    const callUseM = al_at(bcfg, 2n);
    switch (op) {
      case sym("lbl"):
      case sym("b"):
      case sym("b-far"):
      case sym("bcond"):
      case sym("bcond-far"):
      case sym("cbz"):
      case sym("cbnz"):
      case sym("cbz-far"):
      case sym("cbnz-far"):
      case sym("tbz"):
      case sym("tbnz"):
      case sym("tbz-far"):
      case sym("tbnz-far"):
      case sym("str-x"):
      case sym("stur-x"):
      case sym("str-w"):
      case sym("stur-w"):
      case sym("str-h"):
      case sym("stur-h"):
      case sym("str-b"):
      case sym("stur-b"):
      case sym("str-d"):
      case sym("stur-d"):
      case sym("str-s"):
      case sym("stur-s"):
      case sym("str-q"):
      case sym("stur-q"):
      case sym("stp-off"):
      case sym("stp-pre"):
      case sym("stp-d-off"):
      case sym("stp-q-off"):
      case sym("ldp-off"):
      case sym("ldp-post"):
      case sym("ldp-d-off"):
      case sym("ldp-q-off"):
      case sym("bl"):
      case sym("blr"):
      case sym("br"):
      case sym("ret"):
      case sym("svc"):
      case sym("brk"):
      case sym("nop"):
      {
        const ud = xaBeA64PeepLiveUd(ins, blUse, trapLive, callUseM);
        const nlive = ((live & (536870911n ^ (ud >> 29n))) | (ud & 536870911n));
        return xaBeA64PeepBwdBlkFast(rem, nlive, cons(ins, out), cons(live, lout), xaBeA64PeepNextDmov(op, dmov), bcfg);
      }
      default:
      {
        if ((al_truthy(xaBeA64PeepPureDceP(ins)) && ((live & xaBeA64PeepGbit(head(tail(ins)))) === 0n))) {
          return xaBeA64PeepBwdBlkFast(rem, live, out, lout, dmov, bcfg);
        } else if ((pairp(out) &&
          al_truthy(xaBeA64PeepPureCmpP(op)) &&
          al_truthy(xaBeA64PeepFlagSinkP(head(head(out)))))) {
          return xaBeA64PeepBwdBlkFast(rem, live, out, lout, dmov, bcfg);
        } else if ((pairp(out) &&
          al_truthy(xaBeA64PeepPureCmpP(op)) &&
          (!(xaBeA64PeepDropDupCmp(ins, out, lout) === null)))) {
          const dc = xaBeA64PeepDropDupCmp(ins, out, lout);
          const out1 = head(dc);
          const lout1 = tail(dc);
          const ud = xaBeA64PeepLiveUd(ins, blUse, trapLive, callUseM);
          const nlive = ((live & (536870911n ^ (ud >> 29n))) | (ud & 536870911n));
          const nout = cons(ins, out1);
          return xaBeA64PeepBwdBlkFast(rem, nlive, nout, cons(live, lout1), xaBeA64PeepMovDist(nout, 0n), bcfg);
        } else if ((out === null)) {
          const ud = xaBeA64PeepLiveUd(ins, blUse, trapLive, callUseM);
          const nlive = ((live & (536870911n ^ (ud >> 29n))) | (ud & 536870911n));
          return xaBeA64PeepBwdBlkFast(rem, nlive, cons(ins, out), cons(live, lout), xaBeA64PeepNextDmov(op, 5n), bcfg);
        } else {
          const flagM = al_at(bcfg, 3n);
          const ftFdead = al_at(bcfg, 4n);
          const fr = (al_eq(op, sym("cset")) ? xaBeA64PeepBwdFuseCsetCmp(ins, out, lout, flagM, ftFdead) : null);
          if ((!(fr === null))) {
            const fins = nth(0n, fr);
            const tout = nth(1n, fr);
            const tlout = nth(2n, fr);
            const laft = (al_eq(head(head(out)), sym("neg-r")) ? nth(2n, lout) : nth(1n, lout));
            const ud = xaBeA64PeepLiveUd(fins, blUse, trapLive, callUseM);
            const nlive = ((laft & (536870911n ^ (ud >> 29n))) | (ud & 536870911n));
            const nout = cons(fins, tout);
            return xaBeA64PeepBwdBlkFast(rem, nlive, nout, cons(laft, tlout), xaBeA64PeepMovDist(nout, 0n), bcfg);
          } else {
            const f3 = (
              al_truthy((() => {
                switch (op) {
                  case sym("add-r"):
                  case sym("add-r-lsl"):
                  case sym("mul"):
                  case sym("ubfm"):
                  case sym("sbfm"):
                  case sym("ldr-b"):
                  case sym("ldur-b"):
                  case sym("ldr-rb"):
                  case sym("ldr-h"):
                  case sym("ldur-h"):
                  case sym("ldr-rh"):
                  case sym("ldr-w"):
                  case sym("ldur-w"):
                  case sym("ldr-rw"):
                  case sym("cset"):
                  case sym("neg-r"):
                  case sym("mvn-r"):
                  case sym("add-i"):
                  case sym("movz"):
                  case sym("movn"):
                  {
                    return true;
                  }
                  default:
                  {
                    return null;
                  }
                }
              })())
                ? xaBeA64PeepBwdFuse3(ins, out, lout, flagM, ftFdead)
                : null
            );
            if ((!(f3 === null))) {
              const ia = nth(1n, f3);
              const ib = nth(2n, f3);
              const tout = nth(3n, f3);
              const tlout = nth(4n, f3);
              const laft = nth(5n, f3);
              const udb = xaBeA64PeepLiveUd(ib, blUse, trapLive, callUseM);
              const lmid = ((laft & (536870911n ^ (udb >> 29n))) | (udb & 536870911n));
              const uda = xaBeA64PeepLiveUd(ia, blUse, trapLive, callUseM);
              const nlive = ((lmid & (536870911n ^ (uda >> 29n))) | (uda & 536870911n));
              const nout = cons(ia, cons(ib, tout));
              return xaBeA64PeepBwdBlkFast(rem, nlive, nout, cons(lmid, cons(laft, tlout)), xaBeA64PeepMovDist(nout, 0n), bcfg);
            } else {
              const f2 = (
                (al_truthy((() => {
                    switch (op) {
                      case sym("movz"):
                      case sym("movn"):
                      case sym("cset"):
                      case sym("neg-r"):
                      case sym("mvn-r"):
                      case sym("add-i"):
                      case sym("sub-i"):
                      case sym("add-r"):
                      case sym("add-r-lsl"):
                      case sym("and-bm"):
                      case sym("and-bm0"):
                      case sym("ubfm"):
                      case sym("sbfm"):
                      case sym("mul"):
                      case sym("adr-lbl"):
                      {
                        return true;
                      }
                      default:
                      {
                        return null;
                      }
                    }
                  })()) &&
                  (head(tail(ins)) >= 0n) &&
                  (head(tail(ins)) <= 25n))
                  ? xaBeA64PeepBwdFuse2(ins, head(out), al_bool(((head(lout) & xaBeA64PeepGbit(head(tail(ins)))) === 0n)), tail(out), flagM, ftFdead)
                  : null
              );
              if ((!(f2 === null))) {
                const laft = head(lout);
                if ((al_eq(head(f2), sym("mov-rr")) && al_equal(head(tail(f2)), nth(2n, f2)))) {
                  const nout = tail(out);
                  return xaBeA64PeepBwdBlkFast(rem, laft, nout, tail(lout), xaBeA64PeepMovDist(nout, 0n), bcfg);
                } else {
                  const ud = xaBeA64PeepLiveUd(f2, blUse, trapLive, callUseM);
                  const nlive = ((laft & (536870911n ^ (ud >> 29n))) | (ud & 536870911n));
                  const nout = cons(f2, tail(out));
                  return xaBeA64PeepBwdBlkFast(rem, nlive, nout, cons(laft, tail(lout)), xaBeA64PeepMovDist(nout, 0n), bcfg);
                }
              } else {
                const rm = (
                  ((dmov < 5n) &&
                    al_truthy(xaBeA64PeepRetargetableP(ins)) &&
                    al_truthy(xaBeA64PeepHasRetgtMovP(head(tail(ins)), out, 5n)))
                    ? xaBeA64PeepFindRetgtMov(head(tail(ins)), xaBeA64PeepGbit(head(tail(ins))), out, lout, blUse, trapLive, callUseM, 5n, null, null)
                    : null
                );
                if ((!(rm === null))) {
                  const d = head(tail(ins));
                  const dbit = xaBeA64PeepGbit(d);
                  const rd2 = nth(0n, rm);
                  const rd2bit = xaBeA64PeepGbit(rd2);
                  const nout = nth(1n, rm);
                  const nlout = nth(2n, rm);
                  const rins = cons(op, cons(rd2, tail(tail(ins))));
                  const laft = ((live & (536870911n ^ dbit)) | rd2bit);
                  if ((al_eq(op, sym("mov-rr")) && al_equal(rd2, nth(2n, ins)))) {
                    return xaBeA64PeepBwdBlkFast(rem, laft, nout, nlout, xaBeA64PeepMovDist(nout, 0n), bcfg);
                  } else {
                    const ud = xaBeA64PeepLiveUd(rins, blUse, trapLive, callUseM);
                    const nlive = ((laft & (536870911n ^ (ud >> 29n))) | (ud & 536870911n));
                    const nout1 = cons(rins, nout);
                    return xaBeA64PeepBwdBlkFast(rem, nlive, nout1, cons(laft, nlout), xaBeA64PeepMovDist(nout1, 0n), bcfg);
                  }
                } else {
                  const ud = xaBeA64PeepLiveUd(ins, blUse, trapLive, callUseM);
                  const nlive = ((live & (536870911n ^ (ud >> 29n))) | (ud & 536870911n));
                  return xaBeA64PeepBwdBlkFast(rem, nlive, cons(ins, out), cons(live, lout), xaBeA64PeepNextDmov(op, dmov), bcfg);
                }
              }
            }
          }
        }
      }
    }
  }
}

/** Backward single-block pass performing dead pure-def/dead-cmp elimination, dead-temp fusion, and 0..4-insn retargeting. */
export function xaBeA64PeepBwdBlk(revInsns: unknown, live: unknown, out: unknown, lout: unknown, blUse: unknown, trapLive: unknown, callUseM: unknown, flagM: unknown, ftFdead: unknown): unknown {
  return xaBeA64PeepBwdBlkFast(revInsns, live, out, lout, ((out === null) ? 5n : xaBeA64PeepMovDist(out, 0n)), [blUse, trapLive, callUseM, flagM, ftFdead]);
}

/** Rewrite every basic block in `rev-blks` using solved `lin-m` and concatenate blocks back into forward IR order. */
export function xaBeA64PeepBwdAll(revBlks: unknown, lblM: unknown, linM: unknown, blUse: unknown, trapLive: unknown, callUseM: unknown, flagM: unknown, acc: unknown): unknown {
  if ((revBlks === null)) {
    return acc;
  } else {
    const blk = head(revBlks);
    const bid = nth(0n, blk);
    const rins = nth(1n, blk);
    const lout = xaBeA64PeepBlkLiveOut(nth(4n, blk), nth(5n, blk), nth(6n, blk), al_wrap((bid + 1n)), lblM, linM, trapLive, callUseM);
    const ftFdead = (
      (al_truthy(nth(6n, blk)) && pairp(rins) && al_eq(head(head(rins)), sym("bcond")))
        ? xaBeA64PeepFlagsDeadNextP(acc, flagM, 16n)
        : al_bool((!(al_truthy(nth(6n, blk)))))
    );
    const bout = xaBeA64PeepBwdBlk(rins, lout, null, null, blUse, trapLive, callUseM, flagM, ftFdead);
    return xaBeA64PeepBwdAll(tail(revBlks), lblM, linM, blUse, trapLive, callUseM, flagM, xaAppendFast(bout, acc));
  }
}

/** Mark entry block 0 plus any block with multiple leading labels or a non-local label as forbidden `sink-movz` targets. */
// local
function xaBeA64PeepSinkBadLbls(ks: unknown, lblM: unknown, seen: unknown, bad: unknown): unknown {
  if ((ks === null)) {
    return bad;
  } else {
    const l = head(ks);
    const b = (lblM.get(l) ?? null);
    const bad1 = ((seen.has(b) || (!al_truthy(xaBeX64PeepLocalLblP(l)))) ? mapPut(bad, b, true) : bad);
    return xaBeA64PeepSinkBadLbls(tail(ks), lblM, mapPut(seen, b, true), bad1);
  }
}

/** Count local branch references, mark fallthrough targets, and detect indirect `br` across `rev-blks` for `sink-movz`. */
export function xaBeA64PeepSinkScan(revBlks: unknown, refCnt: unknown, fallM: unknown, hasBr: unknown): unknown {
  if ((revBlks === null)) {
    return [refCnt, fallM, hasBr];
  } else {
    const blk = head(revBlks);
    const bid = nth(0n, blk);
    const rins = nth(1n, blk);
    const succs = nth(4n, blk);
    const ftP = nth(6n, blk);
    const brP = (al_truthy(hasBr) ? hasBr : (pairp(rins) && al_eq(head(head(rins)), sym("br"))));
    const fm1 = (al_truthy(ftP) ? mapPut(fallM, al_wrap((bid + 1n)), true) : fallM);
    const rc1 = (
      pairp(succs)
        ? (() => {
          const l = head(succs);
          const c = (refCnt.get(l) ?? null);
          return mapPut(refCnt, l, ((c === null) ? 1n : al_wrap((c + 1n))));
        })()
        : refCnt
    );
    return xaBeA64PeepSinkScan(tail(revBlks), rc1, fm1, brP);
  }
}

/**
 * Search up to `fuel` instructions before a conditional branch in reversed block `rem` for a dead-on-fallthrough
 * `(movz/movn d imm hw)` (`0 <= d <= 25`) safe to sink into unique target `tbid`; returns `(cons mov-ins new-rem)` or nil.
 */
export function xaBeA64PeepSinkFind(rem: unknown, brRead: unknown, ftLive: unknown, tgtLive: unknown, blUse: unknown, trapLive: unknown, callUseM: unknown, fuel: unknown, midsTouch: unknown, skippedRev: unknown): unknown {
  if (((rem === null) || (fuel <= 0n))) {
    return null;
  } else {
    const ins = head(rem);
    const op = head(ins);
    if ((al_eq(op, sym("movz")) || al_eq(op, sym("movn")))) {
      const d = head(tail(ins));
      const dbit = xaBeA64PeepGbit(d);
      if (((d >= 0n) &&
        (d <= 25n) &&
        ((brRead & dbit) === 0n) &&
        ((midsTouch & dbit) === 0n) &&
        ((ftLive & dbit) === 0n) &&
        (!((tgtLive & dbit) === 0n)))) {
        return cons(ins, xaRevPrepend(skippedRev, tail(rem)));
      } else {
        return null;
      }
    } else if ((al_truthy(xaBeA64PeepPureCmpP(op)) || al_truthy(xaBeA64PeepPureRegMidP(ins)))) {
      const ud = xaBeA64PeepLiveUd(ins, blUse, trapLive, callUseM);
      const mt = (midsTouch | ((ud & 536870911n) | (ud >> 29n)));
      return xaBeA64PeepSinkFind(tail(rem), brRead, ftLive, tgtLive, blUse, trapLive, callUseM, al_wrap((fuel - 1n)), mt, cons(ins, skippedRev));
    } else {
      return null;
    }
  }
}

/** Splice `mov-ins` right after the single leading `(lbl ...)` of forward list `fwd`, returning reversed block instructions. */
export function xaBeA64PeepSpliceFwd(fwd: unknown, movIns: unknown, acc: unknown): unknown {
  if ((pairp(fwd) && al_eq(head(head(fwd)), sym("lbl")))) {
    return xaRevPrepend(tail(fwd), cons(movIns, cons(head(fwd), acc)));
  } else {
    return xaRevPrepend(fwd, cons(movIns, acc));
  }
}

/**
 * First pass of `sink-movz`: strip sinkable `movz`/`movn` from source blocks and collect `tbid -> mov-ins` in `splice-m`.
 * Refuses entry block 0, fallthrough targets, multi-label/non-local blocks (`fall-m`), and blocks with no fallthrough successor.
 */
export function xaBeA64PeepSinkCollect(revBlks: unknown, maxBid: unknown, lblM: unknown, linM: unknown, refCnt: unknown, fallM: unknown, blUse: unknown, trapLive: unknown, callUseM: unknown, spliceM: unknown, acc: unknown): unknown {
  if ((revBlks === null)) {
    return cons(reverse(acc), spliceM);
  } else {
    const blk = head(revBlks);
    const bid = nth(0n, blk);
    const rins = nth(1n, blk);
    const succs = nth(4n, blk);
    const ftP = nth(6n, blk);
    const tgt = (
      (al_truthy(ftP) && (bid < maxBid) && pairp(succs) && (tail(succs) === null))
        ? head(succs)
        : null
    );
    const tbid = (
      (al_truthy(xaBeX64PeepLocalLblP(tgt)) && al_equal((refCnt.get(tgt) ?? null), 1n))
        ? (lblM.get(tgt) ?? null)
        : null
    );
    if (((!(tbid === null)) &&
      (!(tbid === bid)) &&
      (!fallM.has(tbid)) &&
      (!spliceM.has(tbid)) &&
      pairp(rins) &&
      pairp(tail(rins)))) {
      const br = head(rins);
      const brRead = (xaBeA64PeepLiveUd(br, blUse, trapLive, callUseM) & 536870911n);
      const fl0 = xaBeA64PeepLinRef(linM, al_wrap((bid + 1n)));
      const tl0 = xaBeA64PeepLinRef(linM, tbid);
      const hit = xaBeA64PeepSinkFind(tail(rins), brRead, fl0, tl0, blUse, trapLive, callUseM, 3n, 0n, null);
      if ((hit === null)) {
        return xaBeA64PeepSinkCollect(tail(revBlks), maxBid, lblM, linM, refCnt, fallM, blUse, trapLive, callUseM, spliceM, cons(blk, acc));
      } else {
        const nblk = [bid, cons(br, tail(hit)), nth(2n, blk), nth(3n, blk), succs, nth(5n, blk), ftP];
        return xaBeA64PeepSinkCollect(tail(revBlks), maxBid, lblM, linM, refCnt, fallM, blUse, trapLive, callUseM, mapPut(spliceM, tbid, head(hit)), cons(nblk, acc));
      }
    } else {
      return xaBeA64PeepSinkCollect(tail(revBlks), maxBid, lblM, linM, refCnt, fallM, blUse, trapLive, callUseM, spliceM, cons(blk, acc));
    }
  }
}

/** Second pass of `sink-movz`: insert each sunk `movz`/`movn` at the entry of its unique target block. */
export function xaBeA64PeepSinkApply(revBlks: unknown, spliceM: unknown, acc: unknown): unknown {
  if ((revBlks === null)) {
    return reverse(acc);
  } else {
    const blk = head(revBlks);
    const bid = nth(0n, blk);
    if (spliceM.has(bid)) {
      const nrins = xaBeA64PeepSpliceFwd(reverse(nth(1n, blk)), (spliceM.get(bid) ?? null), null);
      const nblk = [bid, nrins, nth(2n, blk), nth(3n, blk), nth(4n, blk), nth(5n, blk), nth(6n, blk)];
      return xaBeA64PeepSinkApply(tail(revBlks), spliceM, cons(nblk, acc));
    } else {
      return xaBeA64PeepSinkApply(tail(revBlks), spliceM, cons(blk, acc));
    }
  }
}

/** Sink dead-on-fallthrough `movz`/`movn` across `0..2` pure ops + conditional branch into single-label unique-pred targets. */
export function xaBeA64PeepSinkMovz(revBlks: unknown, lblM: unknown, linM: unknown, blUse: unknown, trapLive: unknown, callUseM: unknown): unknown {
  if ((revBlks === null)) {
    return revBlks;
  } else {
    const maxBid = nth(0n, head(revBlks));
    const bad0 = xaBeA64PeepSinkBadLbls(mapKeys(lblM), lblM, new Map(), mapPut(new Map(), 0n, true));
    const sc = xaBeA64PeepSinkScan(revBlks, new Map(), bad0, null);
    if (al_truthy(nth(2n, sc))) {
      return revBlks;
    } else {
      const col = xaBeA64PeepSinkCollect(revBlks, maxBid, lblM, linM, nth(0n, sc), nth(1n, sc), blUse, trapLive, callUseM, new Map(), null);
      if ((al_len(tail(col)) === 0n)) {
        return revBlks;
      } else {
        return xaBeA64PeepSinkApply(head(col), tail(col), null);
      }
    }
  }
}

/**
 * Global 29-bit fixnum liveness + backward DCE + cross-insn retargeting + dead-temp fusion + movz sinking pass.
 * Non-catch `bl`/`blr`/traps keep GC roots `x19..x22` and `x26..x28` live (`477630463`/`477626369`; `rt_gc_entry` scans them); catch adds `x23..x25`.
 * `raw-mv-p` keeps `x1..x7` live at every `(ret)` even when `(str-x 31 28 224)` ran earlier in the same block.
 */
export function xaBeA64PeepDceRetargetEx(ir: unknown, flagM: unknown, callUseM: unknown, rawMvP: unknown): unknown {
  const sp0 = xaBeA64PeepSplitBlksEx(
    ir,
    0n,
    null,
    null,
    null,
    0n,
    0n,
    477630463n,
    477626369n,
    callUseM,
    rawMvP,
    null,
    new Map(),
    null
  );
  const ladrP = nth(2n, sp0);
  const blUse = (al_truthy(ladrP) ? 536350719n : 477630463n);
  const trapLive = (al_truthy(ladrP) ? 536346625n : 477626369n);
  const sp = (
    al_truthy(ladrP)
      ? xaBeA64PeepSplitBlksEx(
        ir,
        0n,
        null,
        null,
        null,
        0n,
        0n,
        536350719n,
        536346625n,
        callUseM,
        rawMvP,
        null,
        new Map(),
        null
      )
      : sp0
  );
  const revBlks = nth(0n, sp);
  const lblM = nth(1n, sp);
  if ((revBlks === null)) {
    return ir;
  } else if (((tail(revBlks) === null) && (nth(4n, head(revBlks)) === null))) {
    return xaBeA64PeepBwdBlk(nth(1n, head(revBlks)), nth(5n, head(revBlks)), null, null, blUse, trapLive, callUseM, flagM, true);
  } else {
    const linM = xaBeA64PeepLiveSolve(revBlks, lblM, new Map(), trapLive, callUseM, 8n);
    const rblks1 = (
      al_truthy(ladrP)
        ? revBlks
        : xaBeA64PeepSinkMovz(revBlks, lblM, linM, blUse, trapLive, callUseM)
    );
    return xaBeA64PeepBwdAll(rblks1, lblM, linM, blUse, trapLive, callUseM, flagM, null);
  }
}

/** Fast pre-scan for `[x28+224]` MV-marker CFG pass: returns `(cons has-clr-p x28-escaped-p)`. */
export function xaBeA64MvPrescan(xs: unknown, hasClr: unknown): unknown {
  if ((xs === null)) {
    return cons(hasClr, null);
  } else {
    const ins = head(xs);
    const op = head(ins);
    if ((al_eq(op, sym("str-x")) &&
      al_equal(nth(1n, ins), 31n) &&
      al_equal(nth(2n, ins), 28n) &&
      al_equal(nth(3n, ins), 224n))) {
      return xaBeA64MvPrescan(tail(xs), true);
    } else if (al_truthy((() => {
      switch (op) {
        case sym("mov-rr"):
        case sym("add-i"):
        case sym("sub-i"):
        case sym("add-i12"):
        case sym("sub-i12"):
        case sym("adds-i"):
        case sym("subs-i"):
        case sym("adds-i12"):
        case sym("subs-i12"):
        {
          return al_equal(nth(2n, ins), 28n);
        }
        case sym("add-r"):
        case sym("sub-r"):
        case sym("adds-r"):
        case sym("subs-r"):
        case sym("add-ext"):
        case sym("sub-ext"):
        case sym("add-r-lsl"):
        case sym("add-r-lsr"):
        case sym("add-r-asr"):
        case sym("sub-r-lsl"):
        case sym("sub-r-lsr"):
        case sym("sub-r-asr"):
        {
          return (al_equal(nth(2n, ins), 28n) || al_equal(nth(3n, ins), 28n));
        }
        case sym("str-x"):
        case sym("stur-x"):
        {
          return (al_equal(nth(1n, ins), 28n) && al_bool((!(al_equal(nth(2n, ins), 29n)))));
        }
        default:
        {
          return null;
        }
      }
    })())) {
      return cons(null, true);
    } else {
      return xaBeA64MvPrescan(tail(xs), hasClr);
    }
  }
}

/**
 * Split IR into basic blocks `(bid fwd-insns succ-lbls ft-p term-kind)` + `(lbl-m . bad-in-m)` for MV-clear CFG analysis.
 * `term-kind`: `'normal`, `'ret`, `'ext-jmp`, `'brk`, `'br`.
 */
export function xaBeA64MvSplit(xs: unknown, bid: unknown, curRev: unknown, curNonlbl: unknown, lblM: unknown, badM: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    const acc1 = ((curRev === null) ? acc : cons([bid, reverse(curRev), null, null, sym("ext-jmp")], acc));
    return [reverse(acc1), lblM, badM];
  } else {
    const ins = head(xs);
    const r1 = tail(xs);
    const op = head(ins);
    switch (op) {
      case sym("lbl"):
      {
        const l = nth(1n, ins);
        const bm1 = ((!al_truthy(xaBeX64PeepLocalLblP(l))) ? mapPut(badM, l, true) : badM);
        if (al_truthy(curNonlbl)) {
          const nbid = al_wrap((bid + 1n));
          return xaBeA64MvSplit(r1, nbid, [ins], null, mapPut(lblM, l, nbid), bm1, cons([bid, reverse(curRev), null, true, sym("normal")], acc));
        } else {
          return xaBeA64MvSplit(r1, bid, cons(ins, curRev), null, mapPut(lblM, l, bid), bm1, acc);
        }
      }
      case sym("b"):
      case sym("b-far"):
      {
        return xaBeA64MvSplit(r1, al_wrap((bid + 1n)), null, null, lblM, badM, cons([bid, reverse(cons(ins, curRev)), [nth(1n, ins)], null, sym("normal")], acc));
      }
      case sym("bcond"):
      case sym("bcond-far"):
      case sym("cbz"):
      case sym("cbz-far"):
      case sym("cbnz"):
      case sym("cbnz-far"):
      case sym("tbz"):
      case sym("tbz-far"):
      case sym("tbnz"):
      case sym("tbnz-far"):
      {
        const tgt = (
          (al_eq(op, sym("tbz")) ||
            al_eq(op, sym("tbz-far")) ||
            al_eq(op, sym("tbnz")) ||
            al_eq(op, sym("tbnz-far")))
            ? nth(3n, ins)
            : nth(2n, ins)
        );
        return xaBeA64MvSplit(r1, al_wrap((bid + 1n)), null, null, lblM, badM, cons([bid, reverse(cons(ins, curRev)), [tgt], true, sym("normal")], acc));
      }
      case sym("ret"):
      {
        return xaBeA64MvSplit(r1, al_wrap((bid + 1n)), null, null, lblM, badM, cons([bid, reverse(cons(ins, curRev)), null, null, sym("ret")], acc));
      }
      case sym("brk"):
      {
        return xaBeA64MvSplit(r1, al_wrap((bid + 1n)), null, null, lblM, badM, cons([bid, reverse(cons(ins, curRev)), null, null, sym("brk")], acc));
      }
      case sym("br"):
      {
        return xaBeA64MvSplit(r1, al_wrap((bid + 1n)), null, null, lblM, badM, cons([bid, reverse(cons(ins, curRev)), null, null, sym("br")], acc));
      }
      case sym("adr-lbl"):
      case sym("adr-lbl-add"):
      case sym("adr-ldr-x"):
      {
        return xaBeA64MvSplit(r1, bid, cons(ins, curRev), true, lblM, mapPut(badM, nth(2n, ins), true), acc);
      }
      case sym("adr-str-x"):
      {
        return xaBeA64MvSplit(r1, bid, cons(ins, curRev), true, lblM, mapPut(badM, nth(3n, ins), true), acc);
      }
      case sym("u64-lbl"):
      case sym("addr"):
      {
        return xaBeA64MvSplit(r1, bid, cons(ins, curRev), true, lblM, mapPut(badM, nth(1n, ins), true), acc);
      }
      default:
      {
        return xaBeA64MvSplit(r1, bid, cons(ins, curRev), true, lblM, badM, acc);
      }
    }
  }
}

/** Check whether `ins` is a non-frame store that conservatively clears forward `mvclr`. */
export function xaBeA64MvNonfpStoreP(ins: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case sym("str-x"):
    case sym("stur-x"):
    case sym("str-w"):
    case sym("stur-w"):
    case sym("str-h"):
    case sym("stur-h"):
    case sym("str-b"):
    case sym("stur-b"):
    case sym("str-d"):
    case sym("stur-d"):
    case sym("str-s"):
    case sym("stur-s"):
    case sym("str-q"):
    case sym("stur-q"):
    case sym("stlr-x"):
    case sym("stlr-w"):
    case sym("stlr-h"):
    case sym("stlr-b"):
    case sym("stlxr-x"):
    case sym("stlxr-w"):
    case sym("stlxr-h"):
    case sym("stlxr-b"):
    {
      return al_bool((!(al_equal(nth(2n, ins), 29n))));
    }
    case sym("str-rx"):
    case sym("str-rw"):
    case sym("str-rh"):
    case sym("str-rb"):
    case sym("str-rd"):
    case sym("str-rs"):
    case sym("str-rq"):
    case sym("adr-str-x"):
    {
      return true;
    }
    case sym("stp-off"):
    case sym("stp-d-off"):
    case sym("stp-q-off"):
    {
      return al_bool((!(al_equal(nth(3n, ins), 29n))));
    }
    default:
    {
      return null;
    }
  }
}

/** Check whether any leading `(lbl ...)` of `fwd` is marked in `bad-m`. */
export function xaBeA64MvLeadingBadP(fwd: unknown, badM: unknown): unknown {
  if (((fwd === null) || (!(al_eq(head(head(fwd)), sym("lbl")))))) {
    return null;
  } else if (badM.has(nth(1n, head(fwd)))) {
    return true;
  } else {
    return xaBeA64MvLeadingBadP(tail(fwd), badM);
  }
}

/** Check whether all predecessors of `bid` currently have `out[pred] == t`. */
export function xaBeA64MvAllPredsTP(ps: unknown, outM: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else if ((!(al_truthy((outM.get(head(ps)) ?? null))))) {
    return null;
  } else {
    return xaBeA64MvAllPredsTP(tail(ps), outM);
  }
}

/** Initialize forward `mvclr` in/out maps optimistically (`t` for non-entry blocks with >=1 pred, else `nil`). */
export function xaBeA64MvFwdInit(sums: unknown, predsM: unknown, badBids: unknown, inM: unknown, outM: unknown): unknown {
  if ((sums === null)) {
    return cons(inM, outM);
  } else {
    const s = head(sums);
    const bid = nth(0n, s);
    const vIn = (al_bool((!badBids.has(bid))) && pairp((predsM.get(bid) ?? null)));
    const vOut = (al_truthy(vIn) ? nth(2n, s) : nth(1n, s));
    return xaBeA64MvFwdInit(tail(sums), predsM, badBids, mapPut(inM, bid, vIn), mapPut(outM, bid, vOut));
  }
}

/** One forward monotone sweep updating `in-m` and `out-m`, returning `(list changed-p in-m out-m)`. */
export function xaBeA64MvFwdSweep(sums: unknown, predsM: unknown, badBids: unknown, inM: unknown, outM: unknown, chg: unknown): unknown {
  if ((sums === null)) {
    return [chg, inM, outM];
  } else {
    const s = head(sums);
    const bid = nth(0n, s);
    const oldIn = (inM.get(bid) ?? null);
    const newIn = (
      (!badBids.has(bid))
        ? (pairp((predsM.get(bid) ?? null)) ? xaBeA64MvAllPredsTP((predsM.get(bid) ?? null), outM) : null)
        : null
    );
    const newOut = (al_truthy(newIn) ? nth(2n, s) : nth(1n, s));
    const oldOut = (outM.get(bid) ?? null);
    if ((al_eq(oldIn, newIn) && al_eq(oldOut, newOut))) {
      return xaBeA64MvFwdSweep(tail(sums), predsM, badBids, inM, outM, chg);
    } else {
      return xaBeA64MvFwdSweep(tail(sums), predsM, badBids, mapPut(inM, bid, newIn), mapPut(outM, bid, newOut), true);
    }
  }
}

/** Iterate forward `mvclr` fixpoint up to `iters` sweeps, falling back safely to all-nil on non-convergence. */
export function xaBeA64MvFwdSolve(sums: unknown, predsM: unknown, badBids: unknown, inM: unknown, outM: unknown, iters: unknown): unknown {
  if ((iters <= 0n)) {
    return new Map();
  } else {
    const r = xaBeA64MvFwdSweep(sums, predsM, badBids, inM, outM, null);
    if ((!(al_truthy(nth(0n, r))))) {
      return nth(1n, r);
    } else {
      return xaBeA64MvFwdSolve(sums, predsM, badBids, nth(1n, r), nth(2n, r), al_wrap((iters - 1n)));
    }
  }
}

/** Backward `[x28+224]` liveness transfer across one reversed instruction list; drops dead `(str-x 31 28 224)` when `rewrite-p`. */
export function xaBeA64MvBwdBlk(revInsns: unknown, live: unknown, svM: unknown, rewriteP: unknown, out: unknown): unknown {
  if ((revInsns === null)) {
    return cons(live, out);
  } else {
    const ins = head(revInsns);
    const op = head(ins);
    if ((al_eq(op, sym("str-x")) && al_equal(nth(2n, ins), 28n) && al_equal(nth(3n, ins), 224n))) {
      const isClr = al_equal(nth(1n, ins), 31n);
      if ((al_truthy(rewriteP) && al_truthy(isClr) && (!al_truthy(live)))) {
        return xaBeA64MvBwdBlk(tail(revInsns), null, svM, rewriteP, out);
      } else {
        return xaBeA64MvBwdBlk(tail(revInsns), null, svM, rewriteP, (al_truthy(rewriteP) ? cons(ins, out) : out));
      }
    } else if ((al_eq(op, sym("stur-x")) && al_equal(nth(2n, ins), 28n) && al_equal(nth(3n, ins), 224n))) {
      return xaBeA64MvBwdBlk(tail(revInsns), null, svM, rewriteP, (al_truthy(rewriteP) ? cons(ins, out) : out));
    } else if (((al_eq(op, sym("ldr-x")) || al_eq(op, sym("ldur-x"))) &&
      al_equal(nth(2n, ins), 28n) &&
      al_equal(nth(3n, ins), 224n))) {
      return xaBeA64MvBwdBlk(tail(revInsns), true, svM, rewriteP, (al_truthy(rewriteP) ? cons(ins, out) : out));
    } else if ((al_eq(op, sym("ldp-off")) &&
      al_equal(nth(3n, ins), 28n) &&
      (al_equal(nth(4n, ins), 28n) || al_equal(nth(4n, ins), 27n)))) {
      return xaBeA64MvBwdBlk(tail(revInsns), true, svM, rewriteP, (al_truthy(rewriteP) ? cons(ins, out) : out));
    } else if (al_eq(op, sym("bl"))) {
      const tgt = nth(1n, ins);
      const nlive = (al_truthy(xaBeA64PeepNoreturnTrapP(tgt)) ? null : ((al_truthy(xaBeA64PeepRtSvP(tgt)) ||
        ((!(svM === null)) && (!(al_eq(svM, true))) && svM.has(tgt))) ? null : ((stringp(tgt) && al_truthy(xaBeA64StrPfxP(tgt, "xfn_"))) ? live : true)));
      return xaBeA64MvBwdBlk(tail(revInsns), nlive, svM, rewriteP, (al_truthy(rewriteP) ? cons(ins, out) : out));
    } else if ((al_eq(op, sym("blr")) || al_eq(op, sym("svc")))) {
      return xaBeA64MvBwdBlk(tail(revInsns), true, svM, rewriteP, (al_truthy(rewriteP) ? cons(ins, out) : out));
    } else {
      return xaBeA64MvBwdBlk(tail(revInsns), live, svM, rewriteP, (al_truthy(rewriteP) ? cons(ins, out) : out));
    }
  }
}

/** Read one block's 1-bit `[x28+224]` live-in boolean from either a dense `i64-vec` or sparse map. */
// local
function xaBeA64MvLinP(linTbl: unknown, bid: unknown): unknown {
  if (mapp(linTbl)) {
    return al_bool((!((linTbl.get(bid) ?? null) === null)));
  } else {
    return (
      al_bool((bid >= 0n)) &&
      (al_bool((bid < al_len(linTbl))) && al_bool((!(al_vec_ref(linTbl, bid) === 0n))))
    );
  }
}

/** Compute backward `[x28+224]` `live-out` for one block. */
export function xaBeA64MvBwdLout(blk: unknown, lblM: unknown, linM: unknown): unknown {
  const tk = nth(4n, blk);
  if (al_eq(tk, sym("brk"))) {
    return null;
  } else if ((al_eq(tk, sym("ret")) || al_eq(tk, sym("ext-jmp")) || al_eq(tk, sym("br")))) {
    return true;
  } else {
    const ftLive = (al_truthy(nth(3n, blk)) ? xaBeA64MvLinP(linM, al_wrap((nth(0n, blk) + 1n))) : null);
    const succs = nth(2n, blk);
    if ((succs === null)) {
      return ftLive;
    } else {
      const tbid = (lblM.get(head(succs)) ?? null);
      if ((!(tbid === null))) {
        return (al_truthy(ftLive) ? ftLive : xaBeA64MvLinP(linM, tbid));
      } else if (al_truthy(xaBeA64PeepNoreturnTrapP(head(succs)))) {
        return ftLive;
      } else {
        return true;
      }
    }
  }
}

/**
 * Single-pass split for MV-clear CFG analysis storing reversed per-block instructions to avoid repeated `reverse`.
 * Each block is `(bid rev-insns succ-lbls ft-p term-kind)`.
 */
// local
function xaBeA64MvSplitRev(xs: unknown, bid: unknown, curRev: unknown, curNonlbl: unknown, lblM: unknown, badM: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    const acc1 = ((curRev === null) ? acc : cons([bid, curRev, null, null, sym("ext-jmp")], acc));
    return [acc1, lblM, badM];
  } else {
    const ins = head(xs);
    const r1 = tail(xs);
    const op = head(ins);
    switch (op) {
      case sym("lbl"):
      {
        const l = head(tail(ins));
        const bm1 = ((!al_truthy(xaBeX64PeepLocalLblP(l))) ? mapPut(badM, l, true) : badM);
        if (al_truthy(curNonlbl)) {
          const nbid = al_wrap((bid + 1n));
          return xaBeA64MvSplitRev(r1, nbid, [ins], null, mapPut(lblM, l, nbid), bm1, cons([bid, curRev, null, true, sym("normal")], acc));
        } else {
          return xaBeA64MvSplitRev(r1, bid, cons(ins, curRev), null, mapPut(lblM, l, bid), bm1, acc);
        }
      }
      case sym("b"):
      case sym("b-far"):
      {
        return xaBeA64MvSplitRev(r1, al_wrap((bid + 1n)), null, null, lblM, badM, cons([bid, cons(ins, curRev), [head(tail(ins))], null, sym("normal")], acc));
      }
      case sym("bcond"):
      case sym("bcond-far"):
      case sym("cbz"):
      case sym("cbz-far"):
      case sym("cbnz"):
      case sym("cbnz-far"):
      case sym("tbz"):
      case sym("tbz-far"):
      case sym("tbnz"):
      case sym("tbnz-far"):
      {
        const tgt = (
          (al_eq(op, sym("tbz")) ||
            al_eq(op, sym("tbz-far")) ||
            al_eq(op, sym("tbnz")) ||
            al_eq(op, sym("tbnz-far")))
            ? nth(3n, ins)
            : nth(2n, ins)
        );
        return xaBeA64MvSplitRev(r1, al_wrap((bid + 1n)), null, null, lblM, badM, cons([bid, cons(ins, curRev), [tgt], true, sym("normal")], acc));
      }
      case sym("ret"):
      {
        return xaBeA64MvSplitRev(r1, al_wrap((bid + 1n)), null, null, lblM, badM, cons([bid, cons(ins, curRev), null, null, sym("ret")], acc));
      }
      case sym("brk"):
      {
        return xaBeA64MvSplitRev(r1, al_wrap((bid + 1n)), null, null, lblM, badM, cons([bid, cons(ins, curRev), null, null, sym("brk")], acc));
      }
      case sym("br"):
      {
        return xaBeA64MvSplitRev(r1, al_wrap((bid + 1n)), null, null, lblM, badM, cons([bid, cons(ins, curRev), null, null, sym("br")], acc));
      }
      case sym("adr-lbl"):
      case sym("adr-lbl-add"):
      case sym("adr-ldr-x"):
      {
        return xaBeA64MvSplitRev(r1, bid, cons(ins, curRev), true, lblM, mapPut(badM, nth(2n, ins), true), acc);
      }
      case sym("adr-str-x"):
      {
        return xaBeA64MvSplitRev(r1, bid, cons(ins, curRev), true, lblM, mapPut(badM, nth(3n, ins), true), acc);
      }
      case sym("u64-lbl"):
      case sym("addr"):
      {
        return xaBeA64MvSplitRev(r1, bid, cons(ins, curRev), true, lblM, mapPut(badM, head(tail(ins)), true), acc);
      }
      default:
      {
        return xaBeA64MvSplitRev(r1, bid, cons(ins, curRev), true, lblM, badM, acc);
      }
    }
  }
}

/**
 * Check whether any leading `(lbl ...)` of reversed block `rev-insns` (at the tail of `rev-insns`) is in `bad-m`.
 * Walk `rev-insns` once from end to start, recording the last-seen label badness and the first non-id forward effect:
 * returns `(list has-bad-lbl fwd-eff has-clr-p)` where `fwd-eff` is `'t`, `'nil`, or `'id`.
 */
// local
function xaBeA64MvRevSummary(rins: unknown, badM: unknown, svM: unknown, eff: unknown, hasClr: unknown): unknown {
  if ((rins === null)) {
    return [null, eff, hasClr];
  } else {
    const ins = head(rins);
    const op = head(ins);
    if (al_eq(op, sym("lbl"))) {
      if (badM.has(head(tail(ins)))) {
        return [true, eff, hasClr];
      } else {
        return xaBeA64MvRevSummary(tail(rins), badM, svM, eff, hasClr);
      }
    } else if ((al_eq(op, sym("str-x")) &&
      al_equal(head(tail(ins)), 31n) &&
      al_equal(nth(2n, ins), 28n) &&
      al_equal(nth(3n, ins), 224n))) {
      return xaBeA64MvRevSummary(tail(rins), badM, svM, (al_eq(eff, sym("id")) ? true : eff), true);
    } else if ((!(al_eq(eff, sym("id"))))) {
      return xaBeA64MvRevSummary(tail(rins), badM, svM, eff, hasClr);
    } else if (al_eq(op, sym("bl"))) {
      const tgt = head(tail(ins));
      const ne = (
        (al_truthy(xaBeA64PeepRtSvP(tgt)) ||
          ((!(svM === null)) && (!(al_eq(svM, true))) && svM.has(tgt)))
          ? true
          : null
      );
      return xaBeA64MvRevSummary(tail(rins), badM, svM, ne, hasClr);
    } else if ((al_eq(op, sym("blr")) || al_eq(op, sym("svc")) || al_truthy(xaBeA64MvNonfpStoreP(ins)))) {
      return xaBeA64MvRevSummary(tail(rins), badM, svM, null, hasClr);
    } else {
      return xaBeA64MvRevSummary(tail(rins), badM, svM, eff, hasClr);
    }
  }
}

/** Forward MV-marker rewrite returning reversed block instructions directly (avoids double `reverse`). */
// local
function xaBeA64MvFwdBlkRev(insns: unknown, mv: unknown, svM: unknown, acc: unknown): unknown {
  if ((insns === null)) {
    return acc;
  } else {
    const ins = head(insns);
    const op = head(ins);
    if ((al_eq(op, sym("str-x")) &&
      al_equal(head(tail(ins)), 31n) &&
      al_equal(nth(2n, ins), 28n) &&
      al_equal(nth(3n, ins), 224n))) {
      if (al_truthy(mv)) {
        return xaBeA64MvFwdBlkRev(tail(insns), true, svM, acc);
      } else {
        return xaBeA64MvFwdBlkRev(tail(insns), true, svM, cons(ins, acc));
      }
    } else if (al_eq(op, sym("bl"))) {
      const tgt = head(tail(ins));
      const mv1 = al_or(
        xaBeA64PeepRtSvP(tgt),
        () => (al_bool((!(svM === null))) && (al_bool((!(al_eq(svM, true)))) && al_bool(svM.has(tgt))))
      );
      return xaBeA64MvFwdBlkRev(tail(insns), mv1, svM, cons(ins, acc));
    } else if ((al_eq(op, sym("blr")) || al_eq(op, sym("svc")) || al_truthy(xaBeA64MvNonfpStoreP(ins)))) {
      return xaBeA64MvFwdBlkRev(tail(insns), null, svM, cons(ins, acc));
    } else {
      return xaBeA64MvFwdBlkRev(tail(insns), mv, svM, cons(ins, acc));
    }
  }
}

/** Build forward summaries, predecessor map, conservative `bad-bids`, and `has-clr` block set in one pass over `rev-blks`. */
// local
function xaBeA64MvFwdPrep(revBlks: unknown, lblM: unknown, badM: unknown, svM: unknown, predsM: unknown, badBids: unknown, clrM: unknown, sums: unknown): unknown {
  if ((revBlks === null)) {
    return [predsM, badBids, sums, clrM];
  } else {
    const blk = head(revBlks);
    const bid = nth(0n, blk);
    const rins = nth(1n, blk);
    const succs = nth(2n, blk);
    const ftP = nth(3n, blk);
    const sum_2 = xaBeA64MvRevSummary(rins, badM, svM, sym("id"), null);
    const badLblP = nth(0n, sum_2);
    const eff = nth(1n, sum_2);
    const hasClr = nth(2n, sum_2);
    const r0 = al_eq(eff, true);
    const r1 = al_bool((!(al_eq(eff, null))));
    const bb1 = (((bid === 0n) || al_truthy(badLblP)) ? mapPut(badBids, bid, true) : badBids);
    const cm1 = (al_truthy(hasClr) ? mapPut(clrM, bid, true) : clrM);
    const pm1 = (
      al_truthy(ftP)
        ? (() => {
          const nb = al_wrap((bid + 1n));
          return mapPut(predsM, nb, cons(bid, (predsM.get(nb) ?? null)));
        })()
        : predsM
    );
    const pm2 = (
      pairp(succs)
        ? (() => {
          const tbid = (lblM.get(head(succs)) ?? null);
          if ((tbid === null)) {
            return pm1;
          } else {
            return mapPut(pm1, tbid, cons(bid, (pm1.get(tbid) ?? null)));
          }
        })()
        : pm1
    );
    return xaBeA64MvFwdPrep(tail(revBlks), lblM, badM, svM, pm2, bb1, cm1, cons([bid, r0, r1], sums));
  }
}

/** Rewrite `rev-blks` forward only on blocks present in `clr-m` (containing `(str-x 31 28 224)`), keeping reversed insns. */
// local
function xaBeA64MvFwdRewriteRev(revBlks: unknown, inM: unknown, clrM: unknown, svM: unknown, acc: unknown): unknown {
  if ((revBlks === null)) {
    return reverse(acc);
  } else {
    const blk = head(revBlks);
    const bid = nth(0n, blk);
    if ((!clrM.has(bid))) {
      return xaBeA64MvFwdRewriteRev(tail(revBlks), inM, clrM, svM, cons(blk, acc));
    } else {
      const nrins = xaBeA64MvFwdBlkRev(reverse(nth(1n, blk)), al_bool((!((inM.get(bid) ?? null) === null))), svM, null);
      const nblk = [bid, nrins, nth(2n, blk), nth(3n, blk), nth(4n, blk)];
      return xaBeA64MvFwdRewriteRev(tail(revBlks), inM, clrM, svM, cons(nblk, acc));
    }
  }
}

/** Summarize one reversed block's backward `[x28+224]` liveness transfer as `'live`, `'dead`, or `'pass`. */
// local
function xaBeA64MvBwdBlkEff(revInsns: unknown, st: unknown, svM: unknown): unknown {
  if ((revInsns === null)) {
    return st;
  } else {
    const ins = head(revInsns);
    const op = head(ins);
    if ((al_eq(op, sym("str-x")) && al_equal(nth(2n, ins), 28n) && al_equal(nth(3n, ins), 224n))) {
      return xaBeA64MvBwdBlkEff(tail(revInsns), sym("dead"), svM);
    } else if ((al_eq(op, sym("stur-x")) && al_equal(nth(2n, ins), 28n) && al_equal(nth(3n, ins), 224n))) {
      return xaBeA64MvBwdBlkEff(tail(revInsns), sym("dead"), svM);
    } else if (((al_eq(op, sym("ldr-x")) || al_eq(op, sym("ldur-x"))) &&
      al_equal(nth(2n, ins), 28n) &&
      al_equal(nth(3n, ins), 224n))) {
      return xaBeA64MvBwdBlkEff(tail(revInsns), sym("live"), svM);
    } else if ((al_eq(op, sym("ldp-off")) &&
      al_equal(nth(3n, ins), 28n) &&
      (al_equal(nth(4n, ins), 28n) || al_equal(nth(4n, ins), 27n)))) {
      return xaBeA64MvBwdBlkEff(tail(revInsns), sym("live"), svM);
    } else if (al_eq(op, sym("bl"))) {
      const tgt = head(tail(ins));
      const nst = (al_truthy(xaBeA64PeepNoreturnTrapP(tgt)) ? sym("dead") : ((al_truthy(xaBeA64PeepRtSvP(tgt)) ||
        ((!(svM === null)) && (!(al_eq(svM, true))) && svM.has(tgt))) ? sym("dead") : ((stringp(tgt) && al_truthy(xaBeA64StrPfxP(tgt, "xfn_"))) ? st : sym("live"))));
      return xaBeA64MvBwdBlkEff(tail(revInsns), nst, svM);
    } else if ((al_eq(op, sym("blr")) || al_eq(op, sym("svc")))) {
      return xaBeA64MvBwdBlkEff(tail(revInsns), sym("live"), svM);
    } else {
      return xaBeA64MvBwdBlkEff(tail(revInsns), st, svM);
    }
  }
}

/** Precompute backward liveness summaries `(bid eff ft-bid tgt-bid const-lout)` once per block before fixpoint sweeps. */
// local
function xaBeA64MvBwdPrep(revBlks: unknown, lblM: unknown, svM: unknown, acc: unknown): unknown {
  if ((revBlks === null)) {
    return reverse(acc);
  } else {
    const blk = head(revBlks);
    const bid = nth(0n, blk);
    const eff = xaBeA64MvBwdBlkEff(nth(1n, blk), sym("pass"), svM);
    const tk = nth(4n, blk);
    const ftBid = ((al_eq(tk, sym("normal")) && al_truthy(nth(3n, blk))) ? al_wrap((bid + 1n)) : -1n);
    const succs = nth(2n, blk);
    const tbid0 = ((al_eq(tk, sym("normal")) && pairp(succs)) ? (lblM.get(head(succs)) ?? null) : null);
    const tgtBid = ((tbid0 === null) ? -1n : tbid0);
    const constLout = (al_eq(tk, sym("brk")) ? null : ((al_eq(tk, sym("ret")) || al_eq(tk, sym("ext-jmp")) || al_eq(tk, sym("br"))) ? true : ((pairp(succs) && (tbid0 === null) && (!al_truthy(xaBeA64PeepNoreturnTrapP(head(succs))))) ? true : null)));
    return xaBeA64MvBwdPrep(tail(revBlks), lblM, svM, cons([bid, eff, ftBid, tgtBid, constLout], acc));
  }
}

/** One backward sweep over precomputed block summaries without rescanning or reversing block instructions. */
// local
function xaBeA64MvBwdSweepSum(bsums: unknown, linM: unknown, chg: unknown): unknown {
  if ((bsums === null)) {
    return cons(chg, linM);
  } else {
    const bs = head(bsums);
    const bid = nth(0n, bs);
    const eff = nth(1n, bs);
    const nlin = (al_eq(eff, sym("live")) ? true : (al_eq(eff, sym("dead")) ? null : (al_truthy(nth(4n, bs)) ? true : (() => {
      const fb = nth(2n, bs);
      const tb = nth(3n, bs);
      return (
        (al_bool((fb >= 0n)) && al_bool((!((linM.get(fb) ?? null) === null)))) ||
        (al_bool((tb >= 0n)) && al_bool((!((linM.get(tb) ?? null) === null))))
      );
    })())));
    const old = al_bool((!((linM.get(bid) ?? null) === null)));
    if (al_eq(old, nlin)) {
      return xaBeA64MvBwdSweepSum(tail(bsums), linM, chg);
    } else {
      return xaBeA64MvBwdSweepSum(tail(bsums), mapPut(linM, bid, nlin), true);
    }
  }
}

/** Single tail-recursive dense backward `[x28+224]` liveness solver updating `!i64-vec` `lv` in place. */
// local
/** @unique lv: !i64-vec */
function xaBeA64MvBwdDense(cur: unknown, bsums: unknown, lv: bigint[], nb: unknown, iters: unknown, chg: unknown): unknown {
  if ((cur === null)) {
    if ((!al_truthy(chg))) {
      return lv;
    } else if ((iters <= 1n)) {
      return null;
    } else {
      return xaBeA64MvBwdDense(bsums, bsums, lv, nb, al_wrap((iters - 1n)), null);
    }
  } else {
    const bs = head(cur);
    const bid = nth(0n, bs);
    const eff = nth(1n, bs);
    const nval = (al_eq(eff, sym("live")) ? 1n : (al_eq(eff, sym("dead")) ? 0n : (al_truthy(nth(4n, bs)) ? 1n : (() => {
      const fb = nth(2n, bs);
      const tb = nth(3n, bs);
      if ((((fb >= 0n) && (fb < nb) && (!(al_vec_ref(lv, fb) === 0n))) ||
        ((tb >= 0n) && (tb < nb) && (!(al_vec_ref(lv, tb) === 0n))))) {
        return 1n;
      } else {
        return 0n;
      }
    })())));
    const old = al_vec_ref(lv, bid);
    if ((old === nval)) {
      return xaBeA64MvBwdDense(tail(cur), bsums, lv, nb, iters, chg);
    } else {
      return xaBeA64MvBwdDense(tail(cur), bsums, i64VecSet(lv, bid, nval), nb, iters, true);
    }
  }
}

/** Solve backward `[x28+224]` liveness fixpoint over precomputed summaries (dense `!i64-vec` for `<= 256` blocks). */
// local
function xaBeA64MvBwdSolveSum(bsums: unknown, linM: unknown, iters: unknown): unknown {
  const nb = ((bsums === null) ? 0n : al_wrap((head(head(bsums)) + 1n)));
  if ((iters <= 0n)) {
    return null;
  } else if (((nb > 0n) && (nb <= 256n) && (al_len(linM) === 0n))) {
    return xaBeA64MvBwdDense(bsums, bsums, new Array(al_idx(nb)).fill(0n), nb, iters, null);
  } else {
    const r = xaBeA64MvBwdSweepSum(bsums, linM, null);
    if ((!al_truthy(head(r)))) {
      return tail(r);
    } else {
      return xaBeA64MvBwdSolveSum(bsums, tail(r), al_wrap((iters - 1n)));
    }
  }
}

/** Rewrite all reversed blocks backward dropping dead `(str-x 31 28 224)` directly onto forward accumulator `acc`. */
// local
function xaBeA64MvBwdEmitRev(revBlks: unknown, lblM: unknown, linM: unknown, svM: unknown, acc: unknown): unknown {
  if ((revBlks === null)) {
    return acc;
  } else {
    const blk = head(revBlks);
    const lout = xaBeA64MvBwdLout(blk, lblM, linM);
    const res = xaBeA64MvBwdBlk(nth(1n, blk), lout, svM, true, acc);
    return xaBeA64MvBwdEmitRev(tail(revBlks), lblM, linM, svM, tail(res));
  }
}

/** Flatten reversed blocks (each holding reversed instructions) directly onto forward accumulator `acc`. */
// local
function xaBeA64MvFlattenRev(revBlks: unknown, acc: unknown): unknown {
  if ((revBlks === null)) {
    return acc;
  } else {
    return xaBeA64MvFlattenRev(tail(revBlks), xaRevPrepend(nth(1n, head(revBlks)), acc));
  }
}

/** Forward + backward CFG elimination of redundant and dead `[x28+224]` MV-marker clears (`str xzr, [x28, #224]`). */
export function xaBeA64PeepMvclrOpt(ir: unknown, svM: unknown): unknown {
  const ps = xaBeA64MvPrescan(ir, null);
  if (((!al_truthy(head(ps))) || al_truthy(tail(ps)))) {
    return ir;
  } else {
    const sp = xaBeA64MvSplitRev(ir, 0n, null, null, new Map(), new Map(), null);
    const revBlks = nth(0n, sp);
    const lblM = nth(1n, sp);
    const badM = nth(2n, sp);
    if ((revBlks === null)) {
      return ir;
    } else {
      const fp = xaBeA64MvFwdPrep(revBlks, lblM, badM, svM, new Map(), new Map(), new Map(), null);
      const predsM = nth(0n, fp);
      const badBids = nth(1n, fp);
      const sums = nth(2n, fp);
      const clrM = nth(3n, fp);
      const fi = xaBeA64MvFwdInit(sums, predsM, badBids, new Map(), new Map());
      const finM = xaBeA64MvFwdSolve(sums, predsM, badBids, head(fi), tail(fi), 10n);
      const revBlks1 = xaBeA64MvFwdRewriteRev(revBlks, finM, clrM, svM, null);
      const bsums = xaBeA64MvBwdPrep(revBlks1, lblM, svM, null);
      const linM = xaBeA64MvBwdSolveSum(bsums, new Map(), 10n);
      if ((linM === null)) {
        return xaBeA64MvFlattenRev(revBlks1, null);
      } else {
        return xaBeA64MvBwdEmitRev(revBlks1, lblM, linM, svM, null);
      }
    }
  }
}

/** Recognize a short, side-effect-free loop test followed by the fallthrough body label. */
export function xaBeA64PeepLoopTest(xs: unknown, fuel: unknown, revTest: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else {
    const ins = head(xs);
    const rest = tail(xs);
    const exitLbl = xaBeA64PeepBrTgt(ins);
    if ((al_truthy(xaBeX64PeepLocalLblP(exitLbl)) &&
      pairp(rest) &&
      al_eq(head(head(rest)), sym("lbl")) &&
      al_truthy(xaBeX64PeepLocalLblP(nth(1n, head(rest)))) &&
      (!(al_truthy(xaBeA64PeepLeadingLblP(rest, exitLbl)))))) {
      const back = xaBeA64PeepInvertBr(ins, nth(1n, head(rest)));
      if ((back === null)) {
        return null;
      } else {
        return [revTest, back, exitLbl, rest];
      }
    } else if (((fuel > 0n) && al_truthy(xaBeA64PeepPureCmpP(head(ins))))) {
      return xaBeA64PeepLoopTest(rest, al_wrap((fuel - 1n)), cons(ins, revTest));
    } else {
      return null;
    }
  }
}

/** Find a nearby backedge to the test whose new fallthrough is the original exit. */
export function xaBeA64PeepLoopLatch(xs: unknown, hdr: unknown, exitLbl: unknown, fuel: unknown, revBody: unknown): unknown {
  if (((xs === null) || (fuel <= 0n))) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    const rest = tail(xs);
    if ((al_eq(op, sym("b")) &&
      al_equal(nth(1n, ins), hdr) &&
      al_truthy(xaBeA64PeepLeadingLblP(rest, exitLbl)))) {
      return cons(revBody, rest);
    } else if ((al_eq(op, sym("align8")) ||
      al_eq(op, sym("align16")) ||
      al_eq(op, sym("align32")) ||
      al_eq(op, sym("zeros")) ||
      al_eq(op, sym("u64-lbl")) ||
      al_eq(op, sym("addr")) ||
      al_eq(op, sym("u32")) ||
      al_eq(op, sym("u64")) ||
      (al_eq(op, sym("lbl")) && (!(al_truthy(xaBeX64PeepLocalLblP(nth(1n, ins)))))))) {
      return null;
    } else {
      return xaBeA64PeepLoopLatch(rest, hdr, exitLbl, al_wrap((fuel - 1n)), cons(ins, revBody));
    }
  }
}

/** Zero-alloc prescan checking whether `xs` contains any rotatable loop header before copying. */
// local
function xaBeA64PeepHasRotLoopP(xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else {
    const ins = head(xs);
    const rest = tail(xs);
    if ((al_eq(head(ins), sym("lbl")) &&
      al_truthy((() => {
        const hdr = head(tail(ins));
        return (
          al_truthy(xaBeX64PeepLocalLblP(hdr))
            ? (() => {
              const test = xaBeA64PeepLoopTest(rest, 2n, null);
              return (
                al_bool((!(test === null))) &&
                (
                  al_bool((!(al_equal(hdr, nth(2n, test))))) &&
                  al_bool((!(xaBeA64PeepLoopLatch(nth(3n, test), hdr, nth(2n, test), 96n, null) === null)))
                )
              );
            })()
            : null
        );
      })()))) {
      return true;
    } else {
      return xaBeA64PeepHasRotLoopP(rest);
    }
  }
}

/** Rewrite loop headers to their latches after confirming at least one loop qualifies. */
// local
function xaBeA64PeepRotateLoopsGo(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const rest = tail(xs);
    const hdr = (al_eq(head(ins), sym("lbl")) ? head(tail(ins)) : null);
    const test = (al_truthy(xaBeX64PeepLocalLblP(hdr)) ? xaBeA64PeepLoopTest(rest, 2n, null) : null);
    const exitLbl = ((test === null) ? null : nth(2n, test));
    const latch = (
      ((test === null) || al_equal(hdr, exitLbl))
        ? null
        : xaBeA64PeepLoopLatch(nth(3n, test), hdr, exitLbl, 96n, null)
    );
    if ((latch === null)) {
      return xaBeA64PeepRotateLoopsGo(rest, cons(ins, acc));
    } else {
      const prev = ((acc === null) ? null : head(head(acc)));
      const entry = (
        al_truthy((() => {
          switch (prev) {
            case sym("b"):
            case sym("b-far"):
            case sym("br"):
            case sym("ret"):
            case sym("brk"):
            {
              return true;
            }
            default:
            {
              return null;
            }
          }
        })())
          ? acc
          : cons([sym("b"), hdr], acc)
      );
      const body = xaAppendFast(head(latch), entry);
      const end = cons(nth(1n, test), xaAppendFast(nth(0n, test), cons(ins, body)));
      return xaBeA64PeepRotateLoopsGo(tail(latch), end);
    }
  }
}

/**
 * Move the header to its latch: initial entry jumps to the same test, while a body iteration falls into it.
 * The loop's taken edge still tests the same values; no instruction, frame transition or safepoint is duplicated.
 */
export function xaBeA64PeepRotateLoops(xs: unknown, acc: unknown): unknown {
  if (((acc === null) && (!al_truthy(xaBeA64PeepHasRotLoopP(xs))))) {
    return xs;
  } else {
    return xaBeA64PeepRotateLoopsGo(xs, acc);
  }
}

/** Traverse dense blocks with a visited bitmap; the unknown destination of an indirect branch is handled by the caller. */
// local
/** @unique bits: !i64-vec */
function xaBeA64PeepReachBits(wl: unknown, blkV: unknown, nb: unknown, lblM: unknown, bits: bigint[], nseen: unknown): unknown {
  if ((wl === null)) {
    return cons(nseen, bits);
  } else {
    const bid = head(wl);
    const rem = tail(wl);
    const word = (bid >> 5n);
    const mask = al_wrap((1n << ((bid & 31n) & 63n)));
    if (((bid >= nb) || (!((al_vec_ref(bits, word) & mask) === 0n)))) {
      return xaBeA64PeepReachBits(rem, blkV, nb, lblM, bits, nseen);
    } else {
      const blk = al_vec_ref(blkV, bid);
      const succs = nth(2n, blk);
      const w1 = (al_truthy(nth(3n, blk)) ? cons(al_wrap((bid + 1n)), rem) : rem);
      const tbid = ((succs === null) ? null : (lblM.get(head(succs)) ?? null));
      const w2 = ((tbid === null) ? w1 : cons(tbid, w1));
      return xaBeA64PeepReachBits(w2, blkV, nb, lblM, i64VecSet(bits, word, (al_vec_ref(bits, word) | mask)), al_wrap((nseen + 1n)));
    }
  }
}

/** Collect roots (entry, public labels, address-taken labels) or bail out on an indirect branch. */
// local
function xaBeA64PeepDeadRoots(blks: unknown, badM: unknown, roots: unknown): unknown {
  if ((blks === null)) {
    return roots;
  } else if (al_eq(nth(4n, head(blks)), sym("br"))) {
    return null;
  } else {
    const blk = head(blks);
    const bid = nth(0n, blk);
    const rootP = ((bid === 0n) ? true : xaBeA64MvLeadingBadP(nth(1n, blk), badM));
    return xaBeA64PeepDeadRoots(tail(blks), badM, (al_truthy(rootP) ? cons(bid, roots) : roots));
  }
}

/** Reassemble only marked blocks, preserving their original instruction order. */
// local
function xaBeA64PeepEmitReach(blks: unknown, bits: unknown, acc: unknown): unknown {
  if ((blks === null)) {
    return acc;
  } else {
    const blk = head(blks);
    const bid = head(blk);
    const live = (al_vec_ref(bits, (bid >> 5n)) & al_wrap((1n << ((bid & 31n) & 63n))));
    return xaBeA64PeepEmitReach(tail(blks), bits, ((live === 0n) ? acc : xaAppendFast(nth(1n, blk), acc)));
  }
}

/**
 * Single-pass inductive reachability proof: if every block after an unconditional terminator starts with a
 * non-local label or a label already targeted by an earlier (hence reachable) block, all blocks are reachable.
 * `after-st`: `nil` (normal), `'term` (after unconditional terminator), `'lbl-bad` (unreferenced local lbl after term), `'lbl-ok`.
 */
// local
function xaBeA64DdbAllReachP(xs: unknown, afterSt: unknown, fwdRefs: unknown): unknown {
  if ((xs === null)) {
    return al_bool((!(al_eq(afterSt, sym("lbl-bad")))));
  } else {
    const ins = head(xs);
    const rest = tail(xs);
    const op = head(ins);
    switch (op) {
      case sym("lbl"):
      {
        const l = head(tail(ins));
        const nst = ((afterSt === null) ? null : (al_eq(afterSt, sym("lbl-ok")) ? sym("lbl-ok") : (((!al_truthy(xaBeX64PeepLocalLblP(l))) || fwdRefs.has(l)) ? sym("lbl-ok") : sym("lbl-bad"))));
        return xaBeA64DdbAllReachP(rest, nst, fwdRefs);
      }
      case sym("br"):
      {
        return true;
      }
      case sym("b"):
      case sym("b-far"):
      {
        if ((al_eq(afterSt, sym("term")) || al_eq(afterSt, sym("lbl-bad")))) {
          return null;
        } else {
          const l = head(tail(ins));
          return xaBeA64DdbAllReachP(rest, sym("term"), (fwdRefs.has(l) ? fwdRefs : mapPut(fwdRefs, l, true)));
        }
      }
      case sym("ret"):
      case sym("brk"):
      {
        if ((al_eq(afterSt, sym("term")) || al_eq(afterSt, sym("lbl-bad")))) {
          return null;
        } else {
          return xaBeA64DdbAllReachP(rest, sym("term"), fwdRefs);
        }
      }
      case sym("bcond"):
      case sym("bcond-far"):
      case sym("cbz"):
      case sym("cbz-far"):
      case sym("cbnz"):
      case sym("cbnz-far"):
      case sym("adr-lbl"):
      case sym("adr-lbl-add"):
      case sym("adr-ldr-x"):
      {
        if ((al_eq(afterSt, sym("term")) || al_eq(afterSt, sym("lbl-bad")))) {
          return null;
        } else {
          const l = nth(2n, ins);
          return xaBeA64DdbAllReachP(rest, null, (fwdRefs.has(l) ? fwdRefs : mapPut(fwdRefs, l, true)));
        }
      }
      case sym("tbz"):
      case sym("tbz-far"):
      case sym("tbnz"):
      case sym("tbnz-far"):
      case sym("adr-str-x"):
      {
        if ((al_eq(afterSt, sym("term")) || al_eq(afterSt, sym("lbl-bad")))) {
          return null;
        } else {
          const l = nth(3n, ins);
          return xaBeA64DdbAllReachP(rest, null, (fwdRefs.has(l) ? fwdRefs : mapPut(fwdRefs, l, true)));
        }
      }
      case sym("u64-lbl"):
      case sym("addr"):
      {
        if ((al_eq(afterSt, sym("term")) || al_eq(afterSt, sym("lbl-bad")))) {
          return null;
        } else {
          const l = head(tail(ins));
          return xaBeA64DdbAllReachP(rest, null, (fwdRefs.has(l) ? fwdRefs : mapPut(fwdRefs, l, true)));
        }
      }
      default:
      {
        if ((al_eq(afterSt, sym("term")) || al_eq(afterSt, sym("lbl-bad")))) {
          return null;
        } else {
          return xaBeA64DdbAllReachP(rest, null, fwdRefs);
        }
      }
    }
  }
}

/** Strip blocks made unreachable by static branch folding (preserving entry, non-local/address-taken targets, and `br` functions). */
export function xaBeA64PeepStripDeadBlks(ir: unknown): unknown {
  if (((ir === null) || al_truthy(xaBeA64DdbAllReachP(ir, null, new Map())))) {
    return ir;
  } else {
    const sp = xaBeA64MvSplit(ir, 0n, null, null, new Map(), new Map(), null);
    const blks = nth(0n, sp);
    const lblM = nth(1n, sp);
    const badM = nth(2n, sp);
    if (((blks === null) || (tail(blks) === null))) {
      return ir;
    } else {
      const roots = xaBeA64PeepDeadRoots(blks, badM, null);
      if ((roots === null)) {
        return ir;
      } else {
        const blkV = xaAirListToVec(blks);
        const nb = al_len(blkV);
        const live = xaBeA64PeepReachBits(roots, blkV, nb, lblM, new Array(al_idx((al_wrap((nb + 31n)) >> 5n))).fill(0n), 0n);
        if ((head(live) === nb)) {
          return ir;
        } else {
          return xaBeA64PeepEmitReach(reverse(blks), tail(live), null);
        }
      }
    }
  }
}

/** Collect block labels whose AIR block carries block parameters (so jump-threading never bypasses `csp-v1` renames). */
export function xaBeA64BpLblMap(blks: unknown, i: unknown, n: unknown, blkLblMap: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const blk = xaAirVBlkAt(blks, i);
    return xaBeA64BpLblMap(blks, al_wrap((i + 1n)), n, blkLblMap, (pairp(xaAirBlkParams(blk)) ? mapPut(acc, xaBeX64BlockLabel(blkLblMap, i), true) : acc));
  }
}

/** True when `r1` (tail after a local `(lbl L)`) begins with a threadable label/branch hitting a label in `bp-lbls`. */
// local
function xaBeA64BpNextHitsP(r1: unknown, bpLbls: unknown): unknown {
  if ((r1 === null)) {
    return null;
  } else {
    const nxt = head(r1);
    const nop = head(nxt);
    const aft = tail(r1);
    const fl = ((pairp(aft) && al_eq(head(head(aft)), sym("lbl"))) ? nth(1n, head(aft)) : null);
    switch (nop) {
      case sym("lbl"):
      case sym("b"):
      {
        return al_bool(bpLbls.has(nth(1n, nxt)));
      }
      case sym("cbz"):
      case sym("cbnz"):
      {
        return (al_bool(bpLbls.has(nth(2n, nxt))) || (al_bool((!(fl === null))) && al_bool(bpLbls.has(fl))));
      }
      case sym("tbz"):
      case sym("tbnz"):
      {
        return (al_bool(bpLbls.has(nth(3n, nxt))) || (al_bool((!(fl === null))) && al_bool(bpLbls.has(fl))));
      }
      default:
      {
        return null;
      }
    }
  }
}

/** True when `(lbl L)` followed by `r1` must be guarded against jump-threading across a block-parameter edge. */
// local
function xaBeA64BpLblGuardP(ins: unknown, r1: unknown, bpLbls: unknown): unknown {
  return (
    al_eq(head(ins), sym("lbl"))
      ? (
        pairp(r1)
          ? (() => {
            const nop = head(head(r1));
            return (
              (al_eq(nop, sym("lbl")) ||
                al_eq(nop, sym("b")) ||
                al_eq(nop, sym("cbz")) ||
                al_eq(nop, sym("cbnz")) ||
                al_eq(nop, sym("tbz")) ||
                al_eq(nop, sym("tbnz")))
                ? (bpLbls.has(nth(1n, ins)) ? true : xaBeA64BpNextHitsP(r1, bpLbls))
                : null
            );
          })()
          : null
      )
      : null
  );
}

/** True when any local `(lbl L)` in `xs` needs a temporary guard against jump-threading across a block-param edge. */
// local
function xaBeA64BpGuardNeededP(xs: unknown, bpLbls: unknown): unknown {
  if (((xs === null) || (tail(xs) === null))) {
    return null;
  } else if (al_truthy(xaBeA64BpLblGuardP(head(xs), tail(xs), bpLbls))) {
    return true;
  } else {
    return xaBeA64BpGuardNeededP(tail(xs), bpLbls);
  }
}

/** Insert sentinel `tok` (`(nop)`) right after every threadable label that enters or leaves a `bp-lbls` edge. */
// local
function xaBeA64BpGuardInsert(xs: unknown, bpLbls: unknown, tok: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const r1 = tail(xs);
    if (al_truthy(xaBeA64BpLblGuardP(ins, r1, bpLbls))) {
      return xaBeA64BpGuardInsert(r1, bpLbls, tok, cons(tok, cons(ins, acc)));
    } else {
      return xaBeA64BpGuardInsert(r1, bpLbls, tok, cons(ins, acc));
    }
  }
}

/** Strip sentinel `tok` (by `eq` identity) from `xs`, preserving object identity on every real instruction. */
// local
function xaBeA64BpGuardStrip(xs: unknown, tok: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    return xaBeA64BpGuardStrip(tail(xs), tok, (al_eq(ins, tok) ? acc : cons(ins, acc)));
  }
}

/** Run `xa-be-a64-peep-pair-ldst-ex-bp` while preventing `merge-epilogues` from threading or deduping across any `bp-lbls` edge. */
export function xaBeA64PeepPairLdstBp(xs: unknown, fpOnly: unknown, bpLbls: unknown): unknown {
  if ((al_truthy(fpOnly) || (bpLbls === null) || (al_len(bpLbls) === 0n))) {
    return xaBeA64PeepPairLdstExBp(xs, null, fpOnly, bpLbls);
  } else if ((!(al_truthy(xaBeA64BpGuardNeededP(xs, bpLbls))))) {
    return xaBeA64PeepPairLdstExBp(xs, null, fpOnly, bpLbls);
  } else {
    const tok = [sym("nop")];
    return xaBeA64BpGuardStrip(xaBeA64PeepPairLdstExBp(xaBeA64BpGuardInsert(xs, bpLbls, tok, null), null, fpOnly, bpLbls), tok, null);
  }
}

/** Keep only entries of `m` whose key and target label(s) are not in `drop-m` (tail-recursive helper over `ks`). */
// local
function xaBeA64PeepDropKeysLoop(ks: unknown, m: unknown, dropM: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    const v = (m.get(k) ?? null);
    const hit = (
      dropM.has(k)
        ? true
        : (
          pairp(v)
            ? (
              al_bool(dropM.has(nth(3n, v))) ||
              (al_bool((!(nth(4n, v) === null))) && al_bool(dropM.has(nth(4n, v))))
            )
            : al_bool(dropM.has(v))
        )
    );
    return xaBeA64PeepDropKeysLoop(tail(ks), m, dropM, (al_truthy(hit) ? acc : mapPut(acc, k, v)));
  }
}

/** Return `m` with every key in `drop-m` (or targeting a label in `drop-m`) removed. */
export function xaBeA64PeepDropKeys(m: unknown, dropM: unknown): unknown {
  if (((m === null) || (dropM === null) || (al_len(m) === 0n) || (al_len(dropM) === 0n))) {
    return m;
  } else {
    return xaBeA64PeepDropKeysLoop(mapKeys(m), m, dropM, new Map());
  }
}

/** Thread local `L: b M` chains and known-condition branches without bypassing any block-parameter label in `bp-lbls`. */
export function xaBeA64PeepThreadJmpsBp(irList: unknown, bpLbls: unknown): unknown {
  const r = xaBeA64PeepBuildJmpMapEx(irList, new Map(), new Map(), null);
  const jm = xaBeA64PeepDropKeys(nth(0n, r), bpLbls);
  const cm = xaBeA64PeepDropKeys(nth(1n, r), bpLbls);
  const hasJm = al_bool((al_len(jm) > 0n));
  const hasCm = al_bool((al_len(cm) > 0n));
  if ((al_truthy(hasJm) || al_truthy(hasCm) || al_truthy(nth(2n, r)))) {
    return xaBeA64PeepRewriteJmpsEx(
      irList,
      (al_truthy(hasJm) ? jm : null),
      (al_truthy(hasCm) ? cm : null),
      null
    );
  } else {
    return irList;
  }
}

/**
 * Run loop layout, jump-threading (preserving `bp-lbls`), label stripping, forward edge/const/tag/range peephole,
 * unreachable-block stripping, global 29-bit liveness DCE/retarget/fusion/movz-sinking, and CFG `[x28+224]` MV-clear DSE.
 * When `raw-mv-p` is true, suppresses single-GPR `ret1-m` folds and preserves `x1..x7` at every `(ret)`.
 */
export function xaBeA64PeepholeCoreSvBp(irList: unknown, safeSlotMin: unknown, hasJtblP: unknown, callUseM: unknown, svM: unknown, rawMvP: unknown, bpLbls: unknown): unknown {
  if ((irList === null)) {
    return irList;
  } else {
    const ir0 = (al_truthy(hasJtblP) ? irList : xaBeA64PeepRotateLoops(irList, null));
    const ir1 = xaBeA64PeepThreadJmpsBp(ir0, bpLbls);
    const info = xaBeA64PeepLabelInfoEx(ir1, new Map(), new Map(), new Map(), new Map(), new Map());
    const ir1s = xaBeA64PeepStripUnrefLbls(ir1, nth(0n, info));
    const x16Ok = al_bool((!(al_truthy(xaBeA64PeepX16UeP(ir1s, null)))));
    const cfg = [
      nth(0n, info),
      nth(1n, info),
      (al_truthy(rawMvP) ? new Map() : nth(2n, info)),
      nth(3n, info),
      svM,
      x16Ok
    ];
    const ir2 = xaBeA64PeepRunR6(
      ir1s,
      cfg,
      safeSlotMin,
      xaBeA64PeepFpdEnv(ir1s, safeSlotMin),
      0n,
      null,
      null,
      null,
      null,
      null,
      cons(null, null),
      null,
      null,
      new Map(),
      null
    );
    const ir2d = xaBeA64PeepStripDeadBlks(ir2);
    const flagM2 = nth(1n, xaBeA64PeepLabelInfoEx(ir2d, new Map(), new Map(), new Map(), new Map(), new Map()));
    const ir3 = xaBeA64PeepDceRetargetEx(ir2d, flagM2, callUseM, rawMvP);
    return xaBeA64PeepMvclrOpt(ir3, svM);
  }
}

/**
 * Streaming & packed AArch64 assembler (fn-local ltbl, *-far external widening, NOP=0xd503201f)
 * Initialize a streaming per-function packed AArch64 assembler state `(pos gtbl acc rels widx sdefs)`.
 */
export function xaBeA64StreamNew(startPos: unknown, seedGtbl: unknown): unknown {
  return [startPos, ((seedGtbl === null) ? new Map() : seedGtbl), null, null, 0n, null];
}

/** Collect string labels defined inside a single function so inter-function branches can be identified. */
export function xaBeA64FnCollectStrLbls(forms: unknown, tbl: unknown): unknown {
  if ((forms === null)) {
    return tbl;
  } else {
    const f = head(forms);
    if ((pairp(f) && al_eq(head(f), sym("lbl")) && stringp(nth(1n, f)))) {
      return xaBeA64FnCollectStrLbls(tail(forms), mapPut(tbl, nth(1n, f), true));
    } else {
      return xaBeA64FnCollectStrLbls(tail(forms), tbl);
    }
  }
}

/** Check whether any conditional branch targets an external string label outside `fn-str-lbls`. */
export function xaBeA64FnHasExtBrP(forms: unknown, fnStrLbls: unknown): unknown {
  if ((forms === null)) {
    return null;
  } else {
    const f = head(forms);
    const op = head(f);
    if (((al_eq(op, sym("bcond")) || al_eq(op, sym("cbz")) || al_eq(op, sym("cbnz"))) &&
      stringp(nth(2n, f)) &&
      (!(fnStrLbls.has(nth(2n, f)))))) {
      return true;
    } else if (((al_eq(op, sym("tbz")) || al_eq(op, sym("tbnz"))) &&
      stringp(nth(3n, f)) &&
      (!(fnStrLbls.has(nth(3n, f)))))) {
      return true;
    } else {
      return xaBeA64FnHasExtBrP(tail(forms), fnStrLbls);
    }
  }
}

/** Pre-widen conditional branches targeting external string labels to `*-far` so chunk linking only needs 26-bit relocs. */
export function xaBeA64FnWidenExtBrLoop(forms: unknown, fnStrLbls: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return reverse(acc);
  } else {
    const f = head(forms);
    const op = head(f);
    const nf = (((al_eq(op, sym("bcond")) || al_eq(op, sym("cbz")) || al_eq(op, sym("cbnz"))) &&
      stringp(nth(2n, f)) &&
      (!(fnStrLbls.has(nth(2n, f))))) ? [
      (() => {
        switch (op) {
          case sym("bcond"):
          {
            return sym("bcond-far");
          }
          case sym("cbz"):
          {
            return sym("cbz-far");
          }
          default:
          {
            return sym("cbnz-far");
          }
        }
      })(),
      nth(1n, f),
      nth(2n, f)
    ] : (((al_eq(op, sym("tbz")) || al_eq(op, sym("tbnz"))) &&
      stringp(nth(3n, f)) &&
      (!(fnStrLbls.has(nth(3n, f))))) ? [(al_eq(op, sym("tbz")) ? sym("tbz-far") : sym("tbnz-far")), nth(1n, f), nth(2n, f), nth(3n, f)] : f));
    return xaBeA64FnWidenExtBrLoop(tail(forms), fnStrLbls, cons(nf, acc));
  }
}

/** Pre-widen external conditional branches only when present, avoiding list copying on leaf/noguard functions. */
export function xaBeA64FnWidenExtBr(forms: unknown, fnStrLbls: unknown, acc: unknown): unknown {
  if (((acc === null) && (!(al_truthy(xaBeA64FnHasExtBrP(forms, fnStrLbls)))))) {
    return forms;
  } else {
    return xaBeA64FnWidenExtBrLoop(forms, fnStrLbls, acc);
  }
}

/** Bind numeric labels into function-local `ltbl` and string labels into chunk `fn-gtbl` + export `sdefs`. */
export function xaBeA64FnBindPending(pending: unknown, pos: unknown, vbase: unknown, ltbl: unknown, fnGtbl: unknown, sdefs: unknown): unknown {
  if ((pending === null)) {
    return [ltbl, fnGtbl, sdefs];
  } else {
    const nm = head(pending);
    const vaddr = (vbase + pos);
    if (numberp(nm)) {
      if (ltbl.has(nm)) {
        throw new Error(("Duplicate AArch64 local label: " + al_str(nm)));
      } else {
        return xaBeA64FnBindPending(tail(pending), pos, vbase, mapPut(ltbl, nm, cons(vaddr, true)), fnGtbl, sdefs);
      }
    } else if (fnGtbl.has(nm)) {
      throw new Error(("Duplicate AArch64 label: " + al_str(nm)));
    } else {
      return xaBeA64FnBindPending(tail(pending), pos, vbase, ltbl, mapPut(fnGtbl, nm, cons(vaddr, true)), cons(cons(nm, pos), sdefs));
    }
  }
}

/**
 * Return a reachable in-chunk target label (`lbl` itself or chunk-private veneer `".L_a64ven_<lbl>"`) in `gtbl`
 * within 900 KiB behind `fn-vaddr` for a `< 32 KiB` function so `bcond`/`cbz`/`cbnz` stays 4 bytes (`±1 MiB`).
 */
// local
function xaBeA64ExtBrShortTgt(lbl: unknown, fnVaddr: unknown, gtbl: unknown): unknown {
  if ((gtbl === null)) {
    return null;
  } else {
    const e0 = (gtbl.has(lbl) ? (gtbl.get(lbl) ?? null) : null);
    if (((!(e0 === null)) &&
      al_truthy(tail(e0)) &&
      (fnVaddr >= head(e0)) &&
      ((fnVaddr - head(e0)) <= 900000n))) {
      return lbl;
    } else {
      const vk = (".L_a64ven_" + lbl);
      const e1 = (gtbl.has(vk) ? (gtbl.get(vk) ?? null) : null);
      if (((!(e1 === null)) &&
        al_truthy(tail(e1)) &&
        (fnVaddr >= head(e1)) &&
        ((fnVaddr - head(e1)) <= 900000n))) {
        return vk;
      } else {
        return null;
      }
    }
  }
}

/**
 * Compute per-function instruction offsets and bind local/string labels in streaming packed assembly,
 * sizing external `bcond`/`cbz`/`cbnz` to 4 bytes when an in-chunk target/veneer is within 900 KiB in `gtbl-in`, else 8.
 */
// local
function xaBeA64FnLayoutLoopExt(forms: unknown, pos: unknown, vbase: unknown, pending: unknown, ltbl: unknown, fnGtbl: unknown, sdefs: unknown, fnStrLbls: unknown, fnVaddr: unknown, gtblIn: unknown): unknown {
  if ((forms === null)) {
    if ((pending === null)) {
      return [pos, ltbl, fnGtbl, sdefs];
    } else {
      const bs = xaBeA64FnBindPending(pending, pos, vbase, ltbl, fnGtbl, sdefs);
      return [pos, nth(0n, bs), nth(1n, bs), nth(2n, bs)];
    }
  } else {
    const form = head(forms);
    const op = head(form);
    if (al_eq(op, sym("lbl"))) {
      return xaBeA64FnLayoutLoopExt(tail(forms), pos, vbase, cons(head(tail(form)), pending), ltbl, fnGtbl, sdefs, fnStrLbls, fnVaddr, gtblIn);
    } else if ((al_eq(op, sym("align8")) || al_eq(op, sym("align16")) || al_eq(op, sym("align32")))) {
      const pad = xaBeA64AlignPad(pos, (al_eq(op, sym("align32")) ? 32n : (al_eq(op, sym("align16")) ? 16n : 8n)));
      return xaBeA64FnLayoutLoopExt(tail(forms), al_wrap((pos + pad)), vbase, pending, ltbl, fnGtbl, sdefs, fnStrLbls, fnVaddr, gtblIn);
    } else if (al_eq(op, sym("zeros"))) {
      const cnt = head(tail(form));
      const sz = ((cnt > 0n) ? xaBeA64AlignUp(cnt, 4n) : 0n);
      return xaBeA64FnLayoutLoopExt(tail(forms), al_wrap((pos + sz)), vbase, pending, ltbl, fnGtbl, sdefs, fnStrLbls, fnVaddr, gtblIn);
    } else {
      if ((!((pos & 3n) === 0n))) {
        throw new Error(("Unaligned AArch64 instruction at " + al_str(pos)));
      } else {
        const sz = (() => {
          switch (op) {
            case sym("adr-lbl"):
            case sym("adr-lbl-add"):
            case sym("adr-ldr-x"):
            case sym("adr-str-x"):
            case sym("bcond-far"):
            case sym("cbz-far"):
            case sym("cbnz-far"):
            case sym("tbz-far"):
            case sym("tbnz-far"):
            {
              return 8n;
            }
            case sym("qs-chk"):
            {
              return 12n;
            }
            case sym("bcond"):
            {
              const lbl = nth(2n, form);
              if ((stringp(lbl) && (!fnStrLbls.has(lbl)))) {
                if (((xaBeA64CcCode(nth(1n, form)) < 14n) &&
                  (!(xaBeA64ExtBrShortTgt(lbl, fnVaddr, gtblIn) === null)))) {
                  return 4n;
                } else {
                  return 8n;
                }
              } else {
                return 4n;
              }
            }
            case sym("cbz"):
            case sym("cbnz"):
            {
              const lbl = nth(2n, form);
              if ((stringp(lbl) && (!fnStrLbls.has(lbl)))) {
                if ((!(xaBeA64ExtBrShortTgt(lbl, fnVaddr, gtblIn) === null))) {
                  return 4n;
                } else {
                  return 8n;
                }
              } else {
                return 4n;
              }
            }
            case sym("tbz"):
            case sym("tbnz"):
            {
              const lbl = nth(3n, form);
              if ((stringp(lbl) && (!fnStrLbls.has(lbl)))) {
                return 8n;
              } else {
                return 4n;
              }
            }
            default:
            {
              return 4n;
            }
          }
        })();
        if ((pending === null)) {
          return xaBeA64FnLayoutLoopExt(tail(forms), al_wrap((pos + sz)), vbase, null, ltbl, fnGtbl, sdefs, fnStrLbls, fnVaddr, gtblIn);
        } else {
          const bs = xaBeA64FnBindPending(pending, pos, vbase, ltbl, fnGtbl, sdefs);
          return xaBeA64FnLayoutLoopExt(tail(forms), al_wrap((pos + sz)), vbase, null, nth(0n, bs), nth(1n, bs), nth(2n, bs), fnStrLbls, fnVaddr, gtblIn);
        }
      }
    }
  }
}

/** Compute per-function instruction offsets and bind local/string labels in streaming packed assembly. */
export function xaBeA64FnLayoutLoop(forms: unknown, pos: unknown, vbase: unknown, pending: unknown, ltbl: unknown, fnGtbl: unknown, sdefs: unknown): unknown {
  if ((forms === null)) {
    if ((pending === null)) {
      return [pos, ltbl, fnGtbl, sdefs];
    } else {
      const bs = xaBeA64FnBindPending(pending, pos, vbase, ltbl, fnGtbl, sdefs);
      return [pos, nth(0n, bs), nth(1n, bs), nth(2n, bs)];
    }
  } else {
    const form = head(forms);
    const op = head(form);
    if (al_eq(op, sym("lbl"))) {
      return xaBeA64FnLayoutLoop(tail(forms), pos, vbase, cons(nth(1n, form), pending), ltbl, fnGtbl, sdefs);
    } else if ((al_eq(op, sym("align8")) || al_eq(op, sym("align16")) || al_eq(op, sym("align32")))) {
      const pad = xaBeA64AlignPad(pos, (al_eq(op, sym("align32")) ? 32n : (al_eq(op, sym("align16")) ? 16n : 8n)));
      return xaBeA64FnLayoutLoop(tail(forms), al_wrap((pos + pad)), vbase, pending, ltbl, fnGtbl, sdefs);
    } else if (al_eq(op, sym("zeros"))) {
      const cnt = nth(1n, form);
      const sz = ((cnt > 0n) ? xaBeA64AlignUp(cnt, 4n) : 0n);
      return xaBeA64FnLayoutLoop(tail(forms), al_wrap((pos + sz)), vbase, pending, ltbl, fnGtbl, sdefs);
    } else {
      if ((!((pos & 3n) === 0n))) {
        throw new Error(("Unaligned AArch64 instruction at " + al_str(pos)));
      } else {
        const sz = (() => {
          switch (op) {
            case sym("adr-lbl"):
            case sym("adr-lbl-add"):
            case sym("adr-ldr-x"):
            case sym("adr-str-x"):
            case sym("bcond-far"):
            case sym("cbz-far"):
            case sym("cbnz-far"):
            case sym("tbz-far"):
            case sym("tbnz-far"):
            {
              return 8n;
            }
            case sym("qs-chk"):
            {
              return 12n;
            }
            default:
            {
              return 4n;
            }
          }
        })();
        if ((pending === null)) {
          return xaBeA64FnLayoutLoop(tail(forms), al_wrap((pos + sz)), vbase, null, ltbl, fnGtbl, sdefs);
        } else {
          const bs = xaBeA64FnBindPending(pending, pos, vbase, ltbl, fnGtbl, sdefs);
          return xaBeA64FnLayoutLoop(tail(forms), al_wrap((pos + sz)), vbase, null, nth(0n, bs), nth(1n, bs), nth(2n, bs));
        }
      }
    }
  }
}

/** Check whether any function-local `tbz`/`tbnz` exceeds ±32 KiB during streaming function layout. */
export function xaBeA64FnHasOobTbzP(forms: unknown, pos: unknown, vbase: unknown, ltbl: unknown, fnGtbl: unknown): unknown {
  if ((forms === null)) {
    return null;
  } else {
    const form = head(forms);
    const op = head(form);
    const sz = (al_eq(op, sym("zeros")) ? ((nth(1n, form) > 0n) ? xaBeA64AlignUp(nth(1n, form), 4n) : 0n) : xaBeA64FormSize(form, pos));
    if (((al_eq(op, sym("tbz")) || al_eq(op, sym("tbnz"))) &&
      al_truthy((() => {
        const lbl = nth(3n, form);
        const tbl = (numberp(lbl) ? ltbl : fnGtbl);
        const delta = (xaBeA64LookupLbl(lbl, tbl, true) - (vbase + pos));
        return (al_bool((delta < -32768n)) || al_bool((delta >= 32768n)));
      })()))) {
      return true;
    } else {
      return xaBeA64FnHasOobTbzP(tail(forms), (pos + sz), vbase, ltbl, fnGtbl);
    }
  }
}

/** Widen out-of-range function-local `bcond`/`cbz`/`cbnz`/`tbz`/`tbnz` to `*-far` in streaming assembly. */
export function xaBeA64FnWidenBcondLoop(forms: unknown, pos: unknown, vbase: unknown, ltbl: unknown, fnGtbl: unknown, changed: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return cons(changed, reverse(acc));
  } else {
    const form = head(forms);
    const op = head(form);
    const sz = (al_eq(op, sym("zeros")) ? ((nth(1n, form) > 0n) ? xaBeA64AlignUp(nth(1n, form), 4n) : 0n) : xaBeA64FormSize(form, pos));
    if ((al_eq(op, sym("bcond")) || al_eq(op, sym("cbz")) || al_eq(op, sym("cbnz")))) {
      const lbl = nth(2n, form);
      const tbl = (numberp(lbl) ? ltbl : fnGtbl);
      const tgt = xaBeA64LookupLbl(lbl, tbl, true);
      const delta = (tgt - (vbase + pos));
      if (((delta < -1048576n) || (delta >= 1048576n))) {
        const farOp = (() => {
          switch (op) {
            case sym("bcond"):
            {
              return sym("bcond-far");
            }
            case sym("cbz"):
            {
              return sym("cbz-far");
            }
            default:
            {
              return sym("cbnz-far");
            }
          }
        })();
        return xaBeA64FnWidenBcondLoop(tail(forms), (pos + sz), vbase, ltbl, fnGtbl, true, cons([farOp, nth(1n, form), lbl], acc));
      } else {
        return xaBeA64FnWidenBcondLoop(tail(forms), (pos + sz), vbase, ltbl, fnGtbl, changed, cons(form, acc));
      }
    } else if ((al_eq(op, sym("tbz")) || al_eq(op, sym("tbnz")))) {
      const lbl = nth(3n, form);
      const tbl = (numberp(lbl) ? ltbl : fnGtbl);
      const tgt = xaBeA64LookupLbl(lbl, tbl, true);
      const delta = (tgt - (vbase + pos));
      if (((delta < -32768n) || (delta >= 32768n))) {
        const farOp = (al_eq(op, sym("tbz")) ? sym("tbz-far") : sym("tbnz-far"));
        return xaBeA64FnWidenBcondLoop(tail(forms), (pos + sz), vbase, ltbl, fnGtbl, true, cons([farOp, nth(1n, form), nth(2n, form), lbl], acc));
      } else {
        return xaBeA64FnWidenBcondLoop(tail(forms), (pos + sz), vbase, ltbl, fnGtbl, changed, cons(form, acc));
      }
    } else {
      return xaBeA64FnWidenBcondLoop(tail(forms), (pos + sz), vbase, ltbl, fnGtbl, changed, cons(form, acc));
    }
  }
}

/** Run per-function layout + branch-widening fixpoint using split local/global label tables. */
export function xaBeA64FnLayoutFixpoint(forms: unknown, startPos: unknown, vbase: unknown, gtbl: unknown, sdefs: unknown): unknown {
  const lay = xaBeA64FnLayoutLoop(forms, startPos, vbase, null, new Map(), gtbl, sdefs);
  const endPos = nth(0n, lay);
  const ltbl = nth(1n, lay);
  const fnGtbl = nth(2n, lay);
  const sdefs1 = nth(3n, lay);
  const span = (endPos - startPos);
  if ((span < 32768n)) {
    return [endPos, ltbl, fnGtbl, sdefs1, forms];
  } else if (((span < 1048576n) && (!(al_truthy(xaBeA64FnHasOobTbzP(forms, startPos, vbase, ltbl, fnGtbl)))))) {
    return [endPos, ltbl, fnGtbl, sdefs1, forms];
  } else {
    const wr = xaBeA64FnWidenBcondLoop(forms, startPos, vbase, ltbl, fnGtbl, null, null);
    if (al_truthy(head(wr))) {
      return xaBeA64FnLayoutFixpoint(tail(wr), startPos, vbase, gtbl, sdefs);
    } else {
      return [endPos, ltbl, fnGtbl, sdefs1, forms];
    }
  }
}

/** Encode a `B`/`BL` immediately when its target is already known, else emit a placeholder + `'b26` relocation. */
export function xaBeA64FnEncRelBr(base: unknown, lbl: unknown, pcVaddr: unknown, ltbl: unknown, gtbl: unknown, widx: unknown, acc: unknown, rels: unknown): unknown {
  const isNum = numberp(lbl);
  const tbl = (al_truthy(isNum) ? ltbl : gtbl);
  if ((al_truthy(isNum) || tbl.has(lbl))) {
    const w = xaBeA64BranchWord(base, lbl, pcVaddr, tbl);
    return cons(cons(xaPkU32(w), acc), rels);
  } else {
    return cons(cons(xaPkU32(0n), acc), cons([sym("b26"), widx, lbl, base], rels));
  }
}

/** Encode a 2-word far conditional branch (`b.!cc +8; b lbl` or `b lbl; nop`) into `(acc . rels)`. */
// local
function xaBeA64FnEncBcondFar(cc: unknown, lbl: unknown, pos: unknown, fenv: unknown, widx: unknown, acc: unknown, rels: unknown): unknown {
  if ((xaBeA64CcCode(cc) >= 14n)) {
    const pr = xaBeA64FnEncRelBr(335544320n, lbl, al_wrap((al_vec_ref(fenv, 0n) + pos)), al_vec_ref(fenv, 1n), al_vec_ref(fenv, 2n), widx, acc, rels);
    return cons(cons(xaPkU32(3573751839n), head(pr)), tail(pr));
  } else {
    const inv = xaBeA64CcCode(xaBeA64InvertCc(cc));
    const w0 = xaBeA64U32((1409286144n | (al_wrap((2n << 5n)) | inv)));
    return xaBeA64FnEncRelBr(335544320n, lbl, al_wrap((al_wrap((al_vec_ref(fenv, 0n) + pos)) + 4n)), al_vec_ref(fenv, 1n), al_vec_ref(fenv, 2n), al_wrap((widx + 1n)), cons(xaPkU32(w0), acc), rels);
  }
}

/**
 * Encode `bcond` in streaming assembly, reusing a reachable in-chunk target/veneer (4B) or widening (8B + recording veneer).
 * Returns `(list next-pos acc rels next-widx ven-gtbl)`.
 */
// local
function xaBeA64FnEncBcondExt(form: unknown, pos: unknown, fenv: unknown, acc: unknown, rels: unknown, widx: unknown, venGtbl: unknown): unknown {
  const cc = head(tail(form));
  const lbl = nth(2n, form);
  const vbase = al_vec_ref(fenv, 0n);
  const fnStr = al_vec_ref(fenv, 3n);
  if (((!(fnStr === null)) && stringp(lbl) && (!fnStr.has(lbl)))) {
    const gtblIn = al_vec_ref(fenv, 5n);
    const stgt = ((xaBeA64CcCode(cc) < 14n) ? xaBeA64ExtBrShortTgt(lbl, al_vec_ref(fenv, 4n), gtblIn) : null);
    if ((!(stgt === null))) {
      const w = xaBeA64InstWord([sym("bcond"), cc, stgt], al_wrap((vbase + pos)), gtblIn);
      return [al_wrap((pos + 4n)), cons(xaPkU32(w), acc), rels, al_wrap((widx + 1n)), venGtbl];
    } else {
      const pr = xaBeA64FnEncBcondFar(cc, lbl, pos, fenv, widx, acc, rels);
      const vg1 = (
        (xaBeA64CcCode(cc) < 14n)
          ? mapPut(venGtbl, (".L_a64ven_" + lbl), cons(al_wrap((vbase + al_wrap((pos + 4n)))), true))
          : venGtbl
      );
      return [al_wrap((pos + 8n)), head(pr), tail(pr), al_wrap((widx + 2n)), vg1];
    }
  } else {
    const tbl = (numberp(lbl) ? al_vec_ref(fenv, 1n) : al_vec_ref(fenv, 2n));
    const w = xaBeA64InstWord(form, al_wrap((vbase + pos)), tbl);
    return [al_wrap((pos + 4n)), cons(xaPkU32(w), acc), rels, al_wrap((widx + 1n)), venGtbl];
  }
}

/**
 * Encode `cbz`/`cbnz` in streaming assembly, reusing a reachable in-chunk target/veneer (4B) or widening (8B + recording veneer).
 * Returns `(list next-pos acc rels next-widx ven-gtbl)`.
 */
// local
function xaBeA64FnEncCbzExt(form: unknown, pos: unknown, fenv: unknown, acc: unknown, rels: unknown, widx: unknown, venGtbl: unknown): unknown {
  const op = head(form);
  const lbl = nth(2n, form);
  const vbase = al_vec_ref(fenv, 0n);
  const fnStr = al_vec_ref(fenv, 3n);
  if (((!(fnStr === null)) && stringp(lbl) && (!fnStr.has(lbl)))) {
    const gtblIn = al_vec_ref(fenv, 5n);
    const stgt = xaBeA64ExtBrShortTgt(lbl, al_vec_ref(fenv, 4n), gtblIn);
    if ((!(stgt === null))) {
      const w = xaBeA64InstWord([op, head(tail(form)), stgt], al_wrap((vbase + pos)), gtblIn);
      return [al_wrap((pos + 4n)), cons(xaPkU32(w), acc), rels, al_wrap((widx + 1n)), venGtbl];
    } else {
      const invBase = (al_eq(op, sym("cbnz")) ? 3019898880n : 3036676096n);
      const r = xaBeA64ChkReg31(head(tail(form)), "cbz rt");
      const w0 = xaBeA64U32((invBase | (al_wrap((2n << 5n)) | r)));
      const pr = xaBeA64FnEncRelBr(335544320n, lbl, al_wrap((al_wrap((vbase + pos)) + 4n)), al_vec_ref(fenv, 1n), al_vec_ref(fenv, 2n), al_wrap((widx + 1n)), cons(xaPkU32(w0), acc), rels);
      const vg1 = mapPut(venGtbl, (".L_a64ven_" + lbl), cons(al_wrap((vbase + al_wrap((pos + 4n)))), true));
      return [al_wrap((pos + 8n)), head(pr), tail(pr), al_wrap((widx + 2n)), vg1];
    }
  } else {
    const tbl = (numberp(lbl) ? al_vec_ref(fenv, 1n) : al_vec_ref(fenv, 2n));
    const w = xaBeA64InstWord(form, al_wrap((vbase + pos)), tbl);
    return [al_wrap((pos + 4n)), cons(xaPkU32(w), acc), rels, al_wrap((widx + 1n)), venGtbl];
  }
}

/** Compact inner loop encoding one laid-out function into packed 32-bit instruction words plus deferred relocations and updated veneers. */
// local
function xaBeA64FnEncodeLoopEnv(forms: unknown, pos: unknown, fenv: unknown, acc: unknown, rels: unknown, widx: unknown, venGtbl: unknown): unknown {
  if ((forms === null)) {
    return [acc, rels, widx, venGtbl];
  } else {
    const form = head(forms);
    const op = head(form);
    switch (op) {
      case sym("lbl"):
      {
        return xaBeA64FnEncodeLoopEnv(tail(forms), pos, fenv, acc, rels, widx, venGtbl);
      }
      case sym("align8"):
      case sym("align16"):
      case sym("align32"):
      {
        const pad = xaBeA64AlignPad(pos, (al_eq(op, sym("align32")) ? 32n : (al_eq(op, sym("align16")) ? 16n : 8n)));
        const nw = (pad >> 2n);
        return xaBeA64FnEncodeLoopEnv(tail(forms), al_wrap((pos + pad)), fenv, xaBeA64PushNopsEnc(nw, acc), rels, al_wrap((widx + nw)), venGtbl);
      }
      case sym("zeros"):
      {
        const cnt = head(tail(form));
        const nw = ((cnt > 0n) ? (xaBeA64AlignUp(cnt, 4n) >> 2n) : 0n);
        return xaBeA64FnEncodeLoopEnv(tail(forms), al_wrap((pos + al_wrap((nw << 2n)))), fenv, xaBeA64PushNopsEnc(nw, acc), rels, al_wrap((widx + nw)), venGtbl);
      }
      case sym("adr-lbl"):
      {
        const albl = nth(2n, form);
        const arel = (
          numberp(albl)
            ? [
              sym("adrp2-off"),
              widx,
              (xaBeA64LookupLbl(albl, al_vec_ref(fenv, 1n), null) - al_vec_ref(fenv, 0n)),
              head(tail(form))
            ]
            : [sym("adrp2"), widx, albl, head(tail(form))]
        );
        return xaBeA64FnEncodeLoopEnv(tail(forms), al_wrap((pos + 8n)), fenv, cons(xaPkU32(0n), cons(xaPkU32(0n), acc)), cons(arel, rels), al_wrap((widx + 2n)), venGtbl);
      }
      case sym("adr-lbl-add"):
      {
        const albl = nth(2n, form);
        const extra = cons(head(tail(form)), nth(3n, form));
        const arel = (
          numberp(albl)
            ? [
              sym("adrp2-add-off"),
              widx,
              (xaBeA64LookupLbl(albl, al_vec_ref(fenv, 1n), null) - al_vec_ref(fenv, 0n)),
              extra
            ]
            : [sym("adrp2-add"), widx, albl, extra]
        );
        return xaBeA64FnEncodeLoopEnv(tail(forms), al_wrap((pos + 8n)), fenv, cons(xaPkU32(0n), cons(xaPkU32(0n), acc)), cons(arel, rels), al_wrap((widx + 2n)), venGtbl);
      }
      case sym("adr-ldr-x"):
      {
        const albl = nth(2n, form);
        const arel = (
          numberp(albl)
            ? [
              sym("adrp2-ldr-off"),
              widx,
              (xaBeA64LookupLbl(albl, al_vec_ref(fenv, 1n), null) - al_vec_ref(fenv, 0n)),
              head(tail(form))
            ]
            : [sym("adrp2-ldr"), widx, albl, head(tail(form))]
        );
        return xaBeA64FnEncodeLoopEnv(tail(forms), al_wrap((pos + 8n)), fenv, cons(xaPkU32(0n), cons(xaPkU32(0n), acc)), cons(arel, rels), al_wrap((widx + 2n)), venGtbl);
      }
      case sym("adr-str-x"):
      {
        const albl = nth(3n, form);
        const extra = cons(head(tail(form)), nth(2n, form));
        const arel = (
          numberp(albl)
            ? [
              sym("adrp2-str-off"),
              widx,
              (xaBeA64LookupLbl(albl, al_vec_ref(fenv, 1n), null) - al_vec_ref(fenv, 0n)),
              extra
            ]
            : [sym("adrp2-str"), widx, albl, extra]
        );
        return xaBeA64FnEncodeLoopEnv(tail(forms), al_wrap((pos + 8n)), fenv, cons(xaPkU32(0n), cons(xaPkU32(0n), acc)), cons(arel, rels), al_wrap((widx + 2n)), venGtbl);
      }
      case sym("qs-chk"):
      {
        const wStp = xaPkU32(xaBeA64InstWord([sym("stp-pre"), 29n, 30n, 31n, -2n], 0n, null));
        const wLdp = xaPkU32(xaBeA64InstWord([sym("ldp-post"), 29n, 30n, 31n, 2n], 0n, null));
        return xaBeA64FnEncodeLoopEnv(tail(forms), al_wrap((pos + 12n)), fenv, cons(wLdp, cons(xaPkU32(0n), cons(wStp, acc))), cons([sym("qs-chk"), widx, head(tail(form)), null], rels), al_wrap((widx + 3n)), venGtbl);
      }
      case sym("bcond-far"):
      {
        const pr = xaBeA64FnEncBcondFar(head(tail(form)), nth(2n, form), pos, fenv, widx, acc, rels);
        return xaBeA64FnEncodeLoopEnv(tail(forms), al_wrap((pos + 8n)), fenv, head(pr), tail(pr), al_wrap((widx + 2n)), venGtbl);
      }
      case sym("cbz-far"):
      case sym("cbnz-far"):
      {
        const invBase = (al_eq(op, sym("cbnz-far")) ? 3019898880n : 3036676096n);
        const r = xaBeA64ChkReg31(head(tail(form)), "cbz rt");
        const w0 = xaBeA64U32((invBase | (al_wrap((2n << 5n)) | r)));
        const pr = xaBeA64FnEncRelBr(335544320n, nth(2n, form), al_wrap((al_wrap((al_vec_ref(fenv, 0n) + pos)) + 4n)), al_vec_ref(fenv, 1n), al_vec_ref(fenv, 2n), al_wrap((widx + 1n)), cons(xaPkU32(w0), acc), rels);
        return xaBeA64FnEncodeLoopEnv(tail(forms), al_wrap((pos + 8n)), fenv, head(pr), tail(pr), al_wrap((widx + 2n)), venGtbl);
      }
      case sym("tbz-far"):
      case sym("tbnz-far"):
      {
        const invBase = (al_eq(op, sym("tbnz-far")) ? 905969664n : 922746880n);
        const b = xaBeA64ChkU(nth(2n, form), 63n, "tbz bit");
        const b5 = (b >> 5n);
        const b40 = (b & 31n);
        const r = xaBeA64ChkReg31(head(tail(form)), "tbz rt");
        const w0 = xaBeA64U32((invBase | (al_wrap((b5 << 31n)) | (al_wrap((b40 << 19n)) | (al_wrap((2n << 5n)) | r)))));
        const pr = xaBeA64FnEncRelBr(335544320n, nth(3n, form), al_wrap((al_wrap((al_vec_ref(fenv, 0n) + pos)) + 4n)), al_vec_ref(fenv, 1n), al_vec_ref(fenv, 2n), al_wrap((widx + 1n)), cons(xaPkU32(w0), acc), rels);
        return xaBeA64FnEncodeLoopEnv(tail(forms), al_wrap((pos + 8n)), fenv, head(pr), tail(pr), al_wrap((widx + 2n)), venGtbl);
      }
      case sym("b"):
      case sym("bl"):
      {
        const base = (al_eq(op, sym("b")) ? 335544320n : 2483027968n);
        const pr = xaBeA64FnEncRelBr(base, head(tail(form)), al_wrap((al_vec_ref(fenv, 0n) + pos)), al_vec_ref(fenv, 1n), al_vec_ref(fenv, 2n), widx, acc, rels);
        return xaBeA64FnEncodeLoopEnv(tail(forms), al_wrap((pos + 4n)), fenv, head(pr), tail(pr), al_wrap((widx + 1n)), venGtbl);
      }
      case sym("bcond"):
      {
        const er = xaBeA64FnEncBcondExt(form, pos, fenv, acc, rels, widx, venGtbl);
        return xaBeA64FnEncodeLoopEnv(tail(forms), nth(0n, er), fenv, nth(1n, er), nth(2n, er), nth(3n, er), nth(4n, er));
      }
      case sym("cbz"):
      case sym("cbnz"):
      {
        const er = xaBeA64FnEncCbzExt(form, pos, fenv, acc, rels, widx, venGtbl);
        return xaBeA64FnEncodeLoopEnv(tail(forms), nth(0n, er), fenv, nth(1n, er), nth(2n, er), nth(3n, er), nth(4n, er));
      }
      case sym("tbz"):
      case sym("tbnz"):
      {
        const lbl = nth(3n, form);
        if (((!(al_vec_ref(fenv, 3n) === null)) && stringp(lbl) && (!((al_vec_ref(fenv, 3n)).has(lbl))))) {
          const invBase = (al_eq(op, sym("tbnz")) ? 905969664n : 922746880n);
          const b = xaBeA64ChkU(nth(2n, form), 63n, "tbz bit");
          const b5 = (b >> 5n);
          const b40 = (b & 31n);
          const r = xaBeA64ChkReg31(head(tail(form)), "tbz rt");
          const w0 = xaBeA64U32((invBase | (al_wrap((b5 << 31n)) | (al_wrap((b40 << 19n)) | (al_wrap((2n << 5n)) | r)))));
          const pr = xaBeA64FnEncRelBr(335544320n, lbl, al_wrap((al_wrap((al_vec_ref(fenv, 0n) + pos)) + 4n)), al_vec_ref(fenv, 1n), al_vec_ref(fenv, 2n), al_wrap((widx + 1n)), cons(xaPkU32(w0), acc), rels);
          return xaBeA64FnEncodeLoopEnv(tail(forms), al_wrap((pos + 8n)), fenv, head(pr), tail(pr), al_wrap((widx + 2n)), venGtbl);
        } else {
          const tbl = (numberp(lbl) ? al_vec_ref(fenv, 1n) : al_vec_ref(fenv, 2n));
          const w = xaBeA64InstWord(form, al_wrap((al_vec_ref(fenv, 0n) + pos)), tbl);
          return xaBeA64FnEncodeLoopEnv(tail(forms), al_wrap((pos + 4n)), fenv, cons(xaPkU32(w), acc), rels, al_wrap((widx + 1n)), venGtbl);
        }
      }
      default:
      {
        const w = xaBeA64InstWord(form, al_wrap((al_vec_ref(fenv, 0n) + pos)), null);
        return xaBeA64FnEncodeLoopEnv(tail(forms), al_wrap((pos + 4n)), fenv, cons(xaPkU32(w), acc), rels, al_wrap((widx + 1n)), venGtbl);
      }
    }
  }
}

/**
 * Encode one laid-out function into packed 32-bit instruction words plus deferred `'b26`/`'adrp2` relocations,
 * reusing in-chunk veneers for external `bcond`/`cbz`/`cbnz` when `fn-str-lbls` is non-nil.
 */
// local
function xaBeA64FnEncodeLoopExt(forms: unknown, pos: unknown, vbase: unknown, ltbl: unknown, gtbl: unknown, fnStrLbls: unknown, fnVaddr: unknown, gtblIn: unknown, acc: unknown, rels: unknown, widx: unknown): unknown {
  return xaBeA64FnEncodeLoopEnv(forms, pos, [vbase, ltbl, gtbl, fnStrLbls, fnVaddr, gtblIn], acc, rels, widx, gtbl);
}

/** Encode one laid-out function into packed 32-bit instruction words plus deferred `'b26`/`'adrp2` relocations. */
export function xaBeA64FnEncodeLoop(forms: unknown, pos: unknown, vbase: unknown, ltbl: unknown, gtbl: unknown, acc: unknown, rels: unknown, widx: unknown): unknown {
  const r = xaBeA64FnEncodeLoopExt(forms, pos, vbase, ltbl, gtbl, null, 0n, null, acc, rels, widx);
  return [nth(0n, r), nth(1n, r), nth(2n, r)];
}

/**
 * Insert `(qs-chk lbl)` before every `(adr-ldr-x reg lbl)` targeting an exact static quote label in `qsl`;
 * fail closed if any other non-label instruction references a label in `qsl`.
 */
// local
function xaBeA64QsGuardLblsLoop(forms: unknown, qsl: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return reverse(acc);
  } else {
    const f = head(forms);
    if ((pairp(f) && al_eq(head(f), sym("adr-ldr-x")) && al_truthy(xaAirDualStrMemP(nth(2n, f), qsl)))) {
      return xaBeA64QsGuardLblsLoop(tail(forms), qsl, cons(f, cons([sym("qs-chk"), nth(2n, f)], acc)));
    } else if ((pairp(f) && (!(al_eq(head(f), sym("lbl")))) && al_truthy(xaQsInsHasP(tail(f), qsl)))) {
      throw new Error(("xa-be-a64-qs-guard-fn-ir: unguarded static quote op: " + al_str(head(f))));
    } else {
      return xaBeA64QsGuardLblsLoop(tail(forms), qsl, cons(f, acc));
    }
  }
}

/**
 * Guard static quote loads in one compiled function's IR using the exact static quote labels added between
 * `old-mod` and `new-mod` (`xa-qs-new-lbls`); returns `forms` unchanged when sandboxed or no static quotes exist.
 */
export function xaBeA64QsGuardFnIr(forms: unknown, newMod: unknown, oldMod: unknown): unknown {
  if (al_truthy(xaCmodSandboxP(newMod))) {
    return forms;
  } else {
    const qsl = xaQsNewLbls(xaCmodXcmquos(newMod), xaCmodXcmquos(oldMod), newMod, null);
    if ((qsl === null)) {
      return forms;
    } else {
      return xaBeA64QsGuardLblsLoop(forms, qsl, null);
    }
  }
}

/** Assemble one function's IR into a streaming chunk (in-chunk veneer reuse for <32 KiB spans, fixpoint fallback above). */
export function xaBeA64StreamAddFnIr(forms: unknown, vbase: unknown, sst: unknown): unknown {
  const pos = nth(0n, sst);
  const gtbl = nth(1n, sst);
  const acc = nth(2n, sst);
  const rels = nth(3n, sst);
  const widx = nth(4n, sst);
  const sdefs = nth(5n, sst);
  const fnVaddr = (vbase + pos);
  const fnStrLbls = xaBeA64FnCollectStrLbls(forms, new Map());
  const lay0 = xaBeA64FnLayoutLoopExt(forms, pos, vbase, null, new Map(), gtbl, sdefs, fnStrLbls, fnVaddr, gtbl);
  const endPos0 = nth(0n, lay0);
  if (((endPos0 - pos) < 32768n)) {
    const enc = xaBeA64FnEncodeLoopExt(forms, pos, vbase, nth(1n, lay0), nth(2n, lay0), fnStrLbls, fnVaddr, gtbl, acc, rels, widx);
    return [endPos0, nth(3n, enc), nth(0n, enc), nth(1n, enc), nth(2n, enc), nth(3n, lay0)];
  } else {
    const pforms = xaBeA64FnWidenExtBr(forms, fnStrLbls, null);
    const lay = xaBeA64FnLayoutFixpoint(pforms, pos, vbase, gtbl, sdefs);
    const endPos = nth(0n, lay);
    const ltbl = nth(1n, lay);
    const gtbl1 = nth(2n, lay);
    const sdefs1 = nth(3n, lay);
    const wforms = nth(4n, lay);
    const enc = xaBeA64FnEncodeLoop(wforms, pos, vbase, ltbl, gtbl1, acc, rels, widx);
    return [endPos, gtbl1, nth(0n, enc), nth(1n, enc), nth(2n, enc), sdefs1];
  }
}

/** Pad a streaming code chunk to 32-byte alignment with NOPs and pack its words into an `i64-vec`. */
export function xaBeA64StreamFinishChunk(sst: unknown): unknown {
  const cpos0 = nth(0n, sst);
  const acc0 = nth(2n, sst);
  const cpad = xaBeA64AlignPad(cpos0, 32n);
  const nw = al_div(cpad, 4n);
  const cpos = (cpos0 + cpad);
  const acc1 = xaBeA64PushNopsEnc(nw, acc0);
  const pvec = [...reverse(acc1)];
  const rels = reverse(nth(3n, sst));
  const sdefs = reverse(nth(5n, sst));
  return [cpos, pvec, rels, sdefs];
}

/** Shift a chunk's relative string label offsets by its final virtual base address into the global symbol table. */
export function xaBeA64ShiftSdefs(sdefs: unknown, cvbase: unknown, gtbl: unknown): unknown {
  if ((sdefs === null)) {
    return gtbl;
  } else {
    const ent = head(sdefs);
    const nm = head(ent);
    const vaddr = (cvbase + tail(ent));
    if (gtbl.has(nm)) {
      throw new Error(("Duplicate AArch64 label: " + al_str(nm)));
    } else {
      return xaBeA64ShiftSdefs(tail(sdefs), cvbase, mapPut(gtbl, nm, cons(vaddr, true)));
    }
  }
}

/** Place all parallel-compiled packed code chunks contiguously starting at `code-off` and build the global symbol table. */
export function xaBeA64ShiftChunksLoop(chunks: unknown, pos: unknown, vbase: unknown, gtbl: unknown, revPlaced: unknown): unknown {
  if ((chunks === null)) {
    return [pos, gtbl, reverse(revPlaced)];
  } else {
    const ch = head(chunks);
    const cpos = nth(0n, ch);
    const pvec = nth(1n, ch);
    const rels = nth(2n, ch);
    const sdefs = nth(3n, ch);
    const cvbase = (vbase + pos);
    const gtbl1 = xaBeA64ShiftSdefs(sdefs, cvbase, gtbl);
    return xaBeA64ShiftChunksLoop(tail(chunks), (pos + cpos), vbase, gtbl1, cons([pvec, rels, cvbase], revPlaced));
  }
}

/** Fail closed when a `'qs-chk` guard relocation was not immediately paired with its static quote load. */
// local
function xaBeA64QsChkUnpaired(prevQs: unknown): unknown {
  if ((!(prevQs === null))) {
    throw new Error(("xa-be-a64-resolve-rels: unpaired qs-chk guard for: " + al_str(tail(prevQs))));
  } else {
    return null;
  }
}

/**
 * Resolve a chunk's `'b26`, `'qs-chk`, `'adrp2`, and `'adrp2-off` relocations into `(word-idx, patched-u32)` pairs.
 * Fails closed if a `'qs-chk` targets a non-static quote or is unpaired, or if any static quote ref is unguarded.
 */
export function xaBeA64ResolveRelsLoop(rels: unknown, cvbase: unknown, tbl3: unknown, qsSet: unknown, prevQs: unknown, racc: unknown): unknown {
  if ((rels === null)) {
    const _u = xaBeA64QsChkUnpaired(prevQs);
    return [...reverse(racc)];
  } else {
    const rel = head(rels);
    const kind = nth(0n, rel);
    const widx = nth(1n, rel);
    const lbl = nth(2n, rel);
    const extra = nth(3n, rel);
    const pc = (cvbase + al_wrap((widx * 4n)));
    if (al_eq(kind, sym("qs-chk"))) {
      const _u = xaBeA64QsChkUnpaired(prevQs);
      const _q = (
        qsSet.has(lbl)
          ? null
          : (() => { throw new Error(("xa-be-a64-resolve-rels: unexpected qs-chk for non-static quote: " + al_str(lbl))); })()
      );
      const tgt = xaBeA64LookupLbl("xa_qs_chk", tbl3, true);
      const w = xaBeA64BranchDeltaWord(2483027968n, (tgt - (pc + 4n)), "xa_qs_chk");
      return xaBeA64ResolveRelsLoop(tail(rels), cvbase, tbl3, qsSet, cons(widx, lbl), cons(xaPkU32(w), cons(al_wrap((widx + 1n)), racc)));
    } else if (al_eq(kind, sym("adrp2-ldr"))) {
      const _g = (
        qsSet.has(lbl)
          ? (
            ((!(prevQs === null)) && (al_wrap((head(prevQs) + 3n)) === widx) && al_equal(tail(prevQs), lbl))
              ? null
              : (() => { throw new Error(("xa-be-a64-resolve-rels: unguarded static quote load: " + al_str(lbl))); })()
          )
          : xaBeA64QsChkUnpaired(prevQs)
      );
      const ws = xaBeA64AdrpLdrWords(extra, lbl, pc, tbl3);
      return xaBeA64ResolveRelsLoop(tail(rels), cvbase, tbl3, qsSet, null, cons(xaPkU32(tail(ws)), cons(al_wrap((widx + 1n)), cons(xaPkU32(head(ws)), cons(widx, racc)))));
    } else {
      const _u = xaBeA64QsChkUnpaired(prevQs);
      if (al_eq(kind, sym("b26"))) {
        const tgt = xaBeA64LookupLbl(lbl, tbl3, true);
        const w = xaBeA64BranchDeltaWord(extra, (tgt - pc), lbl);
        return xaBeA64ResolveRelsLoop(tail(rels), cvbase, tbl3, qsSet, null, cons(xaPkU32(w), cons(widx, racc)));
      } else if (al_eq(kind, sym("adrp2-off"))) {
        const ws = xaBeA64AdrpWordsAddr(extra, (cvbase + lbl), pc);
        return xaBeA64ResolveRelsLoop(tail(rels), cvbase, tbl3, qsSet, null, cons(xaPkU32(tail(ws)), cons(al_wrap((widx + 1n)), cons(xaPkU32(head(ws)), cons(widx, racc)))));
      } else if (al_eq(kind, sym("adrp2-add"))) {
        const _q = (
          qsSet.has(lbl)
            ? (() => { throw new Error(("xa-be-a64-resolve-rels: unguarded static quote ref: " + al_str(lbl))); })()
            : null
        );
        const ws = xaBeA64AdrpAddWords(head(extra), lbl, tail(extra), pc, tbl3);
        return xaBeA64ResolveRelsLoop(tail(rels), cvbase, tbl3, qsSet, null, cons(xaPkU32(tail(ws)), cons(al_wrap((widx + 1n)), cons(xaPkU32(head(ws)), cons(widx, racc)))));
      } else if (al_eq(kind, sym("adrp2-add-off"))) {
        const ws = xaBeA64AdrpAddWordsAddr(head(extra), (cvbase + lbl), tail(extra), pc);
        return xaBeA64ResolveRelsLoop(tail(rels), cvbase, tbl3, qsSet, null, cons(xaPkU32(tail(ws)), cons(al_wrap((widx + 1n)), cons(xaPkU32(head(ws)), cons(widx, racc)))));
      } else if (al_eq(kind, sym("adrp2-ldr-off"))) {
        const ws = xaBeA64AdrpLdrWordsAddr(extra, (cvbase + lbl), pc);
        return xaBeA64ResolveRelsLoop(tail(rels), cvbase, tbl3, qsSet, null, cons(xaPkU32(tail(ws)), cons(al_wrap((widx + 1n)), cons(xaPkU32(head(ws)), cons(widx, racc)))));
      } else if (al_eq(kind, sym("adrp2-str"))) {
        const _q = (
          qsSet.has(lbl)
            ? (() => { throw new Error(("xa-be-a64-resolve-rels: unguarded static quote ref: " + al_str(lbl))); })()
            : null
        );
        const ws = xaBeA64AdrpStrWords(head(extra), tail(extra), lbl, pc, tbl3);
        return xaBeA64ResolveRelsLoop(tail(rels), cvbase, tbl3, qsSet, null, cons(xaPkU32(tail(ws)), cons(al_wrap((widx + 1n)), cons(xaPkU32(head(ws)), cons(widx, racc)))));
      } else if (al_eq(kind, sym("adrp2-str-off"))) {
        const ws = xaBeA64AdrpStrWordsAddr(head(extra), tail(extra), (cvbase + lbl), pc);
        return xaBeA64ResolveRelsLoop(tail(rels), cvbase, tbl3, qsSet, null, cons(xaPkU32(tail(ws)), cons(al_wrap((widx + 1n)), cons(xaPkU32(head(ws)), cons(widx, racc)))));
      } else {
        const _q = (
          qsSet.has(lbl)
            ? (() => { throw new Error(("xa-be-a64-resolve-rels: unguarded static quote ref: " + al_str(lbl))); })()
            : null
        );
        const ws = xaBeA64AdrpWords(extra, lbl, pc, tbl3);
        return xaBeA64ResolveRelsLoop(tail(rels), cvbase, tbl3, qsSet, null, cons(xaPkU32(tail(ws)), cons(al_wrap((widx + 1n)), cons(xaPkU32(head(ws)), cons(widx, racc)))));
      }
    }
  }
}

/** Attach each placed code chunk's resolved relocation patch vector for streaming ELF emission (avoids cloning `tbl3`). */
export function xaBeA64PushResolvedChunks(placed: unknown, tbl3: unknown, qsSet: unknown, acc: unknown): unknown {
  if ((placed === null)) {
    return acc;
  } else {
    const pl = head(placed);
    const pvec = nth(0n, pl);
    const rels = nth(1n, pl);
    const cvbase = nth(2n, pl);
    const acc1 = (
      (al_len(pvec) === 0n)
        ? acc
        : cons([pvec, xaBeA64ResolveRelsLoop(rels, cvbase, tbl3, qsSet, null, null)], acc)
    );
    return xaBeA64PushResolvedChunks(tail(placed), tbl3, qsSet, acc1);
  }
}

/** Bind zero-fill runtime buffer labels before resolving packed code and data relocations. */
// local
function xaBeA64BindBssLabels(labels: unknown, base: unknown, tbl: unknown): unknown {
  if ((labels === null)) {
    return tbl;
  } else {
    const ent = head(labels);
    return xaBeA64BindBssLabels(tail(labels), base, mapPut(tbl, head(ent), cons((base + tail(ent)), null)));
  }
}

/**
 * Link packed code with initialized data and an optional tail of zero-fill runtime buffers.
 * Keep `xa_bss_base` at the original caller-owned BSS, before the separately aligned runtime buffers.
 */
// local
function xaBeA64ParMergePackedBss(codeChunks: unknown, dataForms: unknown, bssSize: unknown, jitNoteP: unknown, rtBssSize: unknown, rtBssLabels: unknown): unknown {
  return al_at(xaBeA64ParMergePackedParts(codeChunks, dataForms, bssSize, jitNoteP, rtBssSize, rtBssLabels), 0n);
}

/**
 * Linker body of `xa-be-a64-par-merge-packed-bss`: `#(elf labels code-end data-off data-size data-memsize
 * jit-note-p data-vaddr)`, elf being the packed `(total-bytes . chunks)` image; `-g` builds read the layout from it.
 */
export function xaBeA64ParMergePackedParts(codeChunks: unknown, dataForms: unknown, bssSize: unknown, jitNoteP: unknown, rtBssSize: unknown, rtBssLabels: unknown): unknown {
  const vbase = 4194304n;
  const codeOff = (al_truthy(jitNoteP) ? xaElfAirJitCodeOff() : xaElfCodeOff());
  const sh = xaBeA64ShiftChunksLoop(codeChunks, codeOff, vbase, new Map(), null);
  const codeEnd = nth(0n, sh);
  const tbl1 = nth(1n, sh);
  const placed = nth(2n, sh);
  const dseg = xaBeA64DataSegLayout(codeEnd, vbase);
  const dataOff = head(dseg);
  const dataVaddr = tail(dseg);
  const dlay = xaBeA64LayoutLoop(dataForms, 0n, dataVaddr, null, tbl1);
  const dataSz = head(dlay);
  const tbl2 = tail(dlay);
  const bssPad = xaBeA64AlignPad(dataSz, 8n);
  const bssVaddr = ((dataVaddr + dataSz) + bssPad);
  const bssEnd = ((dataSz + bssPad) + bssSize);
  const rtBssOff = ((rtBssSize === 0n) ? bssEnd : xaBeA64AlignUp(bssEnd, 16n));
  const tbl3 = xaBeA64BindBssLabels(rtBssLabels, (dataVaddr + rtBssOff), mapPut(tbl2, "xa_bss_base", cons(bssVaddr, null)));
  const entry = xaBeA64LookupLbl("_start", tbl3, true);
  const dmemsz = (rtBssOff + rtBssSize);
  const r0 = xaBeA64PushEhdr(entry, (al_truthy(jitNoteP) ? 3n : 2n), null);
  const r1 = xaBeA64PushPhdr(5n, 0n, vbase, codeEnd, codeEnd, 65536n, r0);
  const r2 = xaBeA64PushPhdr(6n, dataOff, dataVaddr, dataSz, dmemsz, 65536n, r1);
  const r2b = xaPushZerosRaw(
    xaElfHdrPad(codeOff, (al_truthy(jitNoteP) ? 272n : 176n)),
    (al_truthy(jitNoteP) ? xaPushAirJitNoteRaw(vbase, ("A64_AIR_" + "JIT_V01"), r2) : r2)
  );
  const qsSet = xaBeA64QsRootsSet(dataForms, null, new Map());
  const r3 = xaBeA64PushResolvedChunks(placed, tbl3, qsSet, r2b);
  const gap = (dataOff - codeEnd);
  const r4 = xaPushZerosRaw(gap, r3);
  const r5 = xaBeA64EncodeLoopEx(dataForms, 0n, dataVaddr, tbl3, null, r4);
  const totBytes = (dataOff + dataSz);
  return [cons(totBytes, reverse(r5)), tbl3, codeEnd, dataOff, dataSz, dmemsz, jitNoteP, dataVaddr];
}

/** Split allowlisted zero-fill buffers (runtime tables and `xa_qs_cells`) out of both runtime and user data. */
// local
function xaBeA64LinkSplitData(rtData: unknown, userData: unknown): unknown {
  const rs = xaRtBssSplit(rtData, sym("lbl"), sym("zeros"));
  const us = xaRtBssSplit(userData, sym("lbl"), sym("zeros"));
  const rSz = head(tail(rs));
  const uSz = head(tail(us));
  const uBase = ((uSz > 0n) ? xaBeA64AlignUp(rSz, 16n) : rSz);
  const bssLbls = ((uSz > 0n) ? xaBeA64QsShiftBssPairs(tail(tail(us)), uBase, tail(tail(rs))) : tail(tail(rs)));
  return [xaAppendFast(head(rs), head(us)), al_wrap((uBase + uSz)), bssLbls];
}

/** Link initialized runtime and user data, moving only allowlisted zero buffers into the RW segment's NOBITS tail. */
export function xaBeA64LinkRuntimePacked(codeChunks: unknown, rtData: unknown, userData: unknown, jitNoteP: unknown): unknown {
  const sp = xaBeA64LinkSplitData(rtData, userData);
  return xaBeA64ParMergePackedBss(codeChunks, nth(0n, sp), 0n, jitNoteP, nth(1n, sp), nth(2n, sp));
}

/** `xa-be-a64-link-runtime-packed` returning the linker parts of `xa-be-a64-par-merge-packed-parts` (`-g` builds). */
export function xaBeA64LinkRuntimeParts(codeChunks: unknown, rtData: unknown, userData: unknown, jitNoteP: unknown): unknown {
  const sp = xaBeA64LinkSplitData(rtData, userData);
  return xaBeA64ParMergePackedParts(codeChunks, nth(0n, sp), 0n, jitNoteP, nth(1n, sp), nth(2n, sp));
}

/** Count `(cons all-refs uncond-b-refs)` per label across an AArch64 IR list (including inline data label refs). */
// local
function xaBeA64RotCountRefs(xs: unknown, allM: unknown, bM: unknown): unknown {
  if ((xs === null)) {
    return cons(allM, bM);
  } else {
    const ins = head(xs);
    const op = head(ins);
    const tgt = (() => {
      switch (op) {
        case sym("b"):
        case sym("b-far"):
        case sym("bl"):
        case sym("u64-lbl"):
        case sym("addr"):
        {
          return head(tail(ins));
        }
        case sym("bcond"):
        case sym("bcond-far"):
        case sym("cbz"):
        case sym("cbz-far"):
        case sym("cbnz"):
        case sym("cbnz-far"):
        case sym("adr-lbl"):
        case sym("adr-lbl-add"):
        case sym("adr-ldr-x"):
        {
          return nth(2n, ins);
        }
        case sym("tbz"):
        case sym("tbz-far"):
        case sym("tbnz"):
        case sym("tbnz-far"):
        case sym("adr-str-x"):
        {
          return nth(3n, ins);
        }
        default:
        {
          return null;
        }
      }
    })();
    return xaBeA64RotCountRefs(tail(xs), (
      (tgt === null)
        ? allM
        : mapPut(allM, tgt, al_wrap(((allM.has(tgt) ? (allM.get(tgt) ?? null) : 0n) + 1n)))
    ), (
      (al_eq(op, sym("b")) && (!(tgt === null)))
        ? mapPut(bM, tgt, al_wrap(((bM.has(tgt) ? (bM.get(tgt) ?? null) : 0n) + 1n)))
        : bM
    ));
  }
}

/** True when `ins` is a side-effect-free single-instruction flag setter safe to rotate to a loop back-edge. */
// local
function xaBeA64RotCmpP(ins: unknown): unknown {
  switch (head(ins)) {
    case sym("cmp-r"):
    case sym("cmp-i"):
    case sym("cmn-i"):
    case sym("cmp-i12"):
    case sym("cmn-i12"):
    case sym("tst-r"):
    case sym("tst-bm"):
    case sym("tst-bm0"):
    case sym("cmp-r-lsl"):
    case sym("cmp-r-lsr"):
    case sym("cmp-r-asr"):
    case sym("tst-r-lsl"):
    case sym("tst-r-lsr"):
    case sym("tst-r-asr"):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** True when `ins` is a single-instruction zero/bit conditional branch safe to rotate to a loop back-edge. */
// local
function xaBeA64RotBr1P(ins: unknown): unknown {
  switch (head(ins)) {
    case sym("cbz"):
    case sym("cbnz"):
    case sym("tbz"):
    case sym("tbnz"):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** True when `op` is an unconditional terminator so the next `(lbl ...)` is NOT entered by fallthrough. */
// local
function xaBeA64RotUncondTermP(op: unknown): unknown {
  switch (op) {
    case sym("b"):
    case sym("b-far"):
    case sym("br"):
    case sym("ret"):
    case sym("brk"):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** True when `xs` contains `(b tgt)` later in the IR list (ensures `tgt` is a genuine loop back-edge). */
// local
function xaBeA64RotHasBAfterP(xs: unknown, tgt: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if ((al_eq(head(head(xs)), sym("b")) && al_equal(head(tail(head(xs))), tgt))) {
    return true;
  } else {
    return xaBeA64RotHasBAfterP(tail(xs), tgt);
  }
}

/** True when `lh` is a single-pred local loop header referenced solely by one unconditional `(b lh)` back-edge. */
// local
function xaBeA64RotHdrOkP(lh: unknown, allRefs: unknown, bRefs: unknown): unknown {
  return (
    al_truthy(xaBeX64PeepLocalLblP(lh))
      ? (
        al_bool(allRefs.has(lh)) &&
        (
          al_bool(((allRefs.get(lh) ?? null) === 1n)) &&
          (al_bool(bRefs.has(lh)) && al_bool(((bRefs.get(lh) ?? null) === 1n)))
        )
      )
      : null
  );
}

/**
 * Rotate single-pred top-tested loops into bottom-tested form: handles both `CMP + bcond` and 1-insn
 * `cbz`/`cbnz`/`tbz`/`tbnz` headers in shrink-wrapped `(b Lb) (lbl Lh) ... (lbl Lb)` and fallthrough forms.
 */
// local
function xaBeA64RotCollect(xs: unknown, allRefs: unknown, bRefs: unknown, rotM: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return cons(reverse(acc), rotM);
  } else {
    const ins = head(xs);
    const r1 = tail(xs);
    if ((al_eq(head(ins), sym("b")) &&
      pairp(r1) &&
      al_eq(head(head(r1)), sym("lbl")) &&
      al_truthy(xaBeA64RotHdrOkP(head(tail(head(r1))), allRefs, bRefs)) &&
      pairp(tail(r1)) &&
      al_truthy(xaBeA64RotCmpP(head(tail(r1)))) &&
      pairp(tail(tail(r1))) &&
      al_eq(head(nth(2n, r1)), sym("bcond")) &&
      pairp(tail(tail(tail(r1)))) &&
      al_eq(head(nth(3n, r1)), sym("lbl")) &&
      al_equal(head(tail(ins)), head(tail(nth(3n, r1)))) &&
      (!(al_equal(head(tail(head(r1))), head(tail(ins))))) &&
      (!(al_equal(head(tail(head(r1))), nth(2n, nth(2n, r1))))) &&
      al_truthy((() => {
        const cc = nth(1n, nth(2n, r1));
        return (al_bool((!(al_equal(cc, "al")))) && al_bool((!(al_equal(cc, "nv")))));
      })()))) {
      const lh = head(tail(head(r1)));
      const cmpIns = head(tail(r1));
      const brIns = nth(2n, r1);
      const lb = head(tail(ins));
      const invCc = xaBeA64InvertCc(nth(1n, brIns));
      const lx = nth(2n, brIns);
      return xaBeA64RotCollect(tail(tail(tail(r1))), allRefs, bRefs, mapPut(rotM, lh, [cmpIns, [sym("bcond"), invCc, lb], [sym("b"), lx]]), acc);
    } else if ((al_eq(head(ins), sym("b")) &&
      pairp(r1) &&
      al_eq(head(head(r1)), sym("lbl")) &&
      al_truthy(xaBeA64RotHdrOkP(head(tail(head(r1))), allRefs, bRefs)) &&
      pairp(tail(r1)) &&
      al_truthy(xaBeA64RotBr1P(head(tail(r1)))) &&
      pairp(tail(tail(r1))) &&
      al_eq(head(nth(2n, r1)), sym("lbl")) &&
      al_equal(head(tail(ins)), head(tail(nth(2n, r1)))) &&
      (!(al_equal(head(tail(head(r1))), head(tail(ins))))) &&
      (!(al_equal(head(tail(head(r1))), xaBeA64PeepBrTgt(head(tail(r1)))))) &&
      (!(xaBeA64PeepInvertBr(head(tail(r1)), head(tail(ins))) === null)))) {
      const lh = head(tail(head(r1)));
      const brIns = head(tail(r1));
      const lb = head(tail(ins));
      const inv = xaBeA64PeepInvertBr(brIns, lb);
      const lx = xaBeA64PeepBrTgt(brIns);
      return xaBeA64RotCollect(tail(tail(r1)), allRefs, bRefs, mapPut(rotM, lh, [inv, [sym("b"), lx]]), acc);
    } else if ((al_eq(head(ins), sym("lbl")) &&
      pairp(acc) &&
      (!al_truthy(xaBeA64RotUncondTermP(head(head(acc))))) &&
      al_truthy(xaBeA64RotHdrOkP(head(tail(ins)), allRefs, bRefs)) &&
      pairp(r1) &&
      al_truthy(xaBeA64RotCmpP(head(r1))) &&
      pairp(tail(r1)) &&
      al_eq(head(head(tail(r1))), sym("bcond")) &&
      al_truthy((() => {
        const cc = nth(1n, head(tail(r1)));
        const lh = head(tail(ins));
        return (
          (!(al_equal(cc, "al")))
            ? (
              (!(al_equal(cc, "nv")))
                ? ((!(al_equal(lh, nth(2n, head(tail(r1)))))) ? xaBeA64RotHasBAfterP(tail(tail(r1)), lh) : null)
                : null
            )
            : null
        );
      })()))) {
      const lh = head(tail(ins));
      const cmpIns = head(r1);
      const brIns = head(tail(r1));
      const invCc = xaBeA64InvertCc(nth(1n, brIns));
      const lx = nth(2n, brIns);
      return xaBeA64RotCollect(tail(tail(r1)), allRefs, bRefs, mapPut(rotM, lh, [cmpIns, [sym("bcond"), invCc, lh], [sym("b"), lx]]), cons(ins, cons(brIns, cons(cmpIns, acc))));
    } else if ((al_eq(head(ins), sym("lbl")) &&
      pairp(acc) &&
      (!al_truthy(xaBeA64RotUncondTermP(head(head(acc))))) &&
      al_truthy(xaBeA64RotHdrOkP(head(tail(ins)), allRefs, bRefs)) &&
      pairp(r1) &&
      al_truthy(xaBeA64RotBr1P(head(r1))) &&
      al_truthy((() => {
        const lh = head(tail(ins));
        const brIns = head(r1);
        return (
          (!(al_equal(lh, xaBeA64PeepBrTgt(brIns))))
            ? ((!(xaBeA64PeepInvertBr(brIns, lh) === null)) ? xaBeA64RotHasBAfterP(tail(r1), lh) : null)
            : null
        );
      })()))) {
      const lh = head(tail(ins));
      const brIns = head(r1);
      const inv = xaBeA64PeepInvertBr(brIns, lh);
      const lx = xaBeA64PeepBrTgt(brIns);
      return xaBeA64RotCollect(tail(r1), allRefs, bRefs, mapPut(rotM, lh, [inv, [sym("b"), lx]]), cons(ins, cons(brIns, acc)));
    } else {
      return xaBeA64RotCollect(r1, allRefs, bRefs, rotM, cons(ins, acc));
    }
  }
}

/** Substitute rotated `(b Lh)` back-edges using `rot-m` from `xa-be-a64-rot-collect`. */
// local
function xaBeA64RotApply(xs: unknown, rotM: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    if ((al_eq(head(ins), sym("b")) && rotM.has(head(tail(ins))))) {
      return xaBeA64RotApply(tail(xs), rotM, xaRevPrepend((rotM.get(head(tail(ins))) ?? null), acc));
    } else {
      return xaBeA64RotApply(tail(xs), rotM, cons(ins, acc));
    }
  }
}

/** Rotate eligible single-pred top-tested loops in `ir` into bottom-tested form. */
export function xaBeA64RotRun(ir: unknown): unknown {
  const refs = xaBeA64RotCountRefs(ir, new Map(), new Map());
  const rc = xaBeA64RotCollect(ir, head(refs), tail(refs), new Map(), null);
  if ((al_len(tail(rc)) === 0n)) {
    return ir;
  } else {
    return xaBeA64RotApply(head(rc), tail(rc), null);
  }
}

/** True when ARMv8 condition `cc` depends only on Z and/or N flags (exact for `tst` vs `and + cmp #0`). */
export function xaBeA64PpZnCcP(cc: unknown): unknown {
  return (
    al_equal(cc, "eq") ||
    (al_equal(cc, "e") || (al_equal(cc, "ne") || (al_equal(cc, "mi") || al_equal(cc, "pl"))))
  );
}

/** Try folding `(and-bm/and-bm0/and-r d ...); (cmp-i d 0); <Z/N consumer>` using exact global liveness and `flag-m`. */
export function xaBeA64PpFoldAndCmp0(ins: unknown, r1: unknown, lblM: unknown, linM: unknown, flagM: unknown, callUseM: unknown, singleRetP: unknown, rawMvP: unknown): unknown {
  if (((flagM === null) ||
    (!pairp(r1)) ||
    (!pairp(tail(r1))) ||
    (!(al_eq(head(head(r1)), sym("cmp-i")))) ||
    (!(al_equal(nth(2n, head(r1)), 0n))))) {
    return null;
  } else {
    const op = head(ins);
    const d = nth(1n, ins);
    const c0 = head(r1);
    const ins2 = head(tail(r1));
    const op2 = head(ins2);
    const tail_2 = tail(tail(r1));
    if (((!numberp(d)) ||
      (d >= 31n) ||
      (!(al_equal(nth(1n, c0), d))) ||
      (!(al_truthy(xaBeA64PpDeadAfterP(d, tail(r1), lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32n)))))) {
      return null;
    } else {
      const tstIns = ((al_eq(op, sym("and-bm")) && (nth(2n, ins) < 31n)) ? [sym("tst-bm"), nth(2n, ins), nth(3n, ins), nth(4n, ins)] : ((al_eq(op, sym("and-bm0")) && (nth(2n, ins) < 31n)) ? [sym("tst-bm0"), nth(2n, ins), nth(3n, ins), nth(4n, ins)] : ((al_eq(op, sym("and-r")) && (nth(2n, ins) < 31n) && (nth(3n, ins) < 31n)) ? [sym("tst-r"), nth(2n, ins), nth(3n, ins)] : null)));
      if ((tstIns === null)) {
        return null;
      } else if ((al_eq(op2, sym("bcond")) &&
        al_truthy(xaBeA64PpZnCcP(nth(1n, ins2))) &&
        al_truthy(xaBeA64PeepFlagsDeadBothP(tail_2, nth(2n, ins2), flagM)))) {
        if ((al_eq(op, sym("and-bm")) &&
          al_equal(nth(4n, ins), 0n) &&
          (al_equal(nth(1n, ins2), "eq") || al_equal(nth(1n, ins2), "e") || al_equal(nth(1n, ins2), "ne")))) {
          return cons(
            [
              (al_equal(nth(1n, ins2), "ne") ? sym("tbnz") : sym("tbz")),
              nth(2n, ins),
              (al_wrap((64n - nth(3n, ins))) & 63n),
              nth(2n, ins2)
            ],
            tail_2
          );
        } else {
          return cons(tstIns, tail(r1));
        }
      } else if (((al_eq(op2, sym("cset")) ||
          al_eq(op2, sym("csel")) ||
          al_eq(op2, sym("csinc")) ||
          al_eq(op2, sym("csinv")) ||
          al_eq(op2, sym("csneg"))) &&
        al_truthy(xaBeA64PpZnCcP((al_eq(op2, sym("cset")) ? nth(2n, ins2) : nth(4n, ins2)))) &&
        al_truthy(xaBeA64PeepFlagsDeadNextP(tail_2, flagM, 32n)))) {
        return cons(tstIns, tail(r1));
      } else {
        return null;
      }
    }
  }
}

/** True when `ins` is a non-flag-touching op that neither reads nor writes GPR `r` (safe between chained `csel*` consumers). */
// local
function xaBeA64PpChainSkipP(ins: unknown, r: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case sym("ldur-x"):
    case sym("ldr-x"):
    case sym("ldur-w"):
    case sym("ldr-w"):
    case sym("ldur-h"):
    case sym("ldr-h"):
    case sym("ldur-b"):
    case sym("ldr-b"):
    case sym("mov-rr"):
    case sym("add-i"):
    case sym("sub-i"):
    {
      return (al_bool((!(al_equal(nth(1n, ins), r)))) && al_bool((!(al_equal(nth(2n, ins), r)))));
    }
    case sym("ldur-d"):
    case sym("ldr-d"):
    {
      return al_bool((!(al_equal(nth(2n, ins), r))));
    }
    case sym("movz"):
    case sym("movk"):
    {
      return al_bool((!(al_equal(nth(1n, ins), r))));
    }
    default:
    {
      return null;
    }
  }
}

/**
 * Walk a chain of 1..6 `csel`/`csinc`/`csinv`/`csneg` consumers (with optional non-flag loads/movs) of `(cset r cc); (cmp-i r 0)`.
 * Returns `(cons rewritten-insns-list rest-tail)` when `r` and NZCV both die cleanly at the end of the chain, else nil.
 */
// local
function xaBeA64PpCsetChainLoop(xs: unknown, r: unknown, cc: unknown, rKilled: unknown, matched: unknown, out: unknown, lblM: unknown, linM: unknown, flagM: unknown, callUseM: unknown, singleRetP: unknown, rawMvP: unknown, fuel: unknown): unknown {
  if (((xs === null) || (fuel <= 0n))) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    const rest = tail(xs);
    if (((al_eq(op, sym("csel")) ||
        al_eq(op, sym("csinc")) ||
        al_eq(op, sym("csinv")) ||
        al_eq(op, sym("csneg"))) &&
      (!(al_equal(nth(2n, ins), r))) &&
      (!(al_equal(nth(3n, ins), r))) &&
      (al_equal(nth(4n, ins), "ne") || al_equal(nth(4n, ins), "eq") || al_equal(nth(4n, ins), "e")))) {
      const ncc = (al_equal(nth(4n, ins), "ne") ? cc : xaBeA64InvertCc(cc));
      const nins = [op, nth(1n, ins), nth(2n, ins), nth(3n, ins), ncc];
      const rk1 = (al_truthy(rKilled) ? rKilled : al_equal(nth(1n, ins), r));
      const out1 = cons(nins, out);
      if (((al_truthy(rk1) ||
          al_truthy(xaBeA64PpDeadAfterP(r, rest, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32n))) &&
        al_truthy(xaBeA64PeepFlagsDeadNextP(rest, flagM, 32n)))) {
        return cons(reverse(out1), rest);
      } else {
        return xaBeA64PpCsetChainLoop(rest, r, cc, rk1, true, out1, lblM, linM, flagM, callUseM, singleRetP, rawMvP, al_wrap((fuel - 1n)));
      }
    } else if ((al_truthy(matched) && al_truthy(xaBeA64PpChainSkipP(ins, r)))) {
      return xaBeA64PpCsetChainLoop(rest, r, cc, rKilled, true, cons(ins, out), lblM, linM, flagM, callUseM, singleRetP, rawMvP, al_wrap((fuel - 1n)));
    } else {
      return null;
    }
  }
}

/** Try folding `(cset r cc); (cmp-i r 0); <csel* chain>` into direct `csel*` ops when `r` and NZCV die at chain end. */
export function xaBeA64PpFoldCsetCsel(ins: unknown, r1: unknown, lblM: unknown, linM: unknown, flagM: unknown, callUseM: unknown, singleRetP: unknown, rawMvP: unknown): unknown {
  if (((flagM === null) || (!pairp(r1)) || (!pairp(tail(r1))))) {
    return null;
  } else {
    const r = nth(1n, ins);
    const cc = nth(2n, ins);
    const c0 = head(r1);
    if (((r < 31n) &&
      (xaBeA64CcCode(cc) < 14n) &&
      al_eq(head(c0), sym("cmp-i")) &&
      al_equal(nth(1n, c0), r) &&
      al_equal(nth(2n, c0), 0n))) {
      return xaBeA64PpCsetChainLoop(tail(r1), r, cc, null, null, null, lblM, linM, flagM, callUseM, singleRetP, rawMvP, 6n);
    } else {
      return null;
    }
  }
}

/** Fold `(cmp-i x 0)` + `(bcond eff-cc tgt)` into `cbz`/`cbnz`/`tbnz`/`tbz` when `eff-cc` matches, else nil. */
export function xaBeA64PpCmp0Br(cmpIns: unknown, effCc: unknown, tgt: unknown): unknown {
  if ((al_eq(head(cmpIns), sym("cmp-i")) && al_equal(nth(2n, cmpIns), 0n) && (nth(1n, cmpIns) < 31n))) {
    const x = nth(1n, cmpIns);
    if ((al_equal(effCc, "eq") || al_equal(effCc, "e"))) {
      return [sym("cbz"), x, tgt];
    } else if (al_equal(effCc, "ne")) {
      return [sym("cbnz"), x, tgt];
    } else if (al_equal(effCc, "lt")) {
      return [sym("tbnz"), x, 63n, tgt];
    } else if (al_equal(effCc, "ge")) {
      return [sym("tbz"), x, 63n, tgt];
    } else {
      return null;
    }
  } else {
    return null;
  }
}

