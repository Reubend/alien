// [Alien pure view (ts) | 171 fns, 0 structs | 0 effectful]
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
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/**
 * Prescan `xs` for `(150 224 0)` MV-marker clears and absence of `h.catch.enter` (`(71 208 _)`) or raw TC-base
 * loads (`(70 _ 0)` which could indirectly alias `gs:[224]` through memory ops).
 */
export function xaBeX64MvPrescan(xs: unknown, cnt: unknown): unknown {
  if ((xs === null)) {
    return al_bool((cnt >= 1n));
  } else {
    const ins = head(xs);
    const op = head(ins);
    if ((((op === 71n) && (nth(1n, ins) === 208n)) || ((op === 70n) && (nth(2n, ins) === 0n)))) {
      return null;
    } else if (((op === 150n) && (nth(1n, ins) === 224n) && al_equal(nth(2n, ins), 0n))) {
      return xaBeX64MvPrescan(tail(xs), al_wrap((cnt + 1n)));
    } else {
      return xaBeX64MvPrescan(tail(xs), cnt);
    }
  }
}

/**
 * True for direct calls whose entry cannot inspect the caller's `gs:[224]` MV marker: direct user functions
 * `"xfn_*"` plus an explicit fail-closed allowlist of live non-MV arithmetic/allocation/collection `rt_*` helpers.
 */
export function xaBeX64MvUserCallP(tgt: unknown): unknown {
  return (
    stringp(tgt)
      ? al_or(
        stringEqAt(tgt, 0n, "xfn_"),
        () => al_or(
          xaBeX64PeepRtSvP(tgt),
          () => (() => {
            switch (tgt) {
              case "rt_cmp_i":
              case "rt_alloc":
              case "rt_alloc_clo":
              case "rt_f64_box":
              case "rt_f64_box_slow":
              case "rt_f64_unbox":
              case "rt_f64_from_i64_u":
              case "rt_i64_to_val":
              case "rt_u64_to_val":
              case "rt_val_to_i64":
              case "rt_rem_slot":
              case "rt_b_map_has":
              case "rt_b_lt":
              case "rt_b_gt":
              case "rt_b_le":
              case "rt_b_ge":
              case "rt_b_num_eq":
              case "rt_b_add":
              case "rt_b_sub":
              case "rt_b_mul":
              case "rt_b_vec_set":
              case "rt_b_vec_len":
              case "rt_b_append":
              case "rt_b_assoc":
              case "rt_b_member":
              {
                return true;
              }
              default:
              {
                return null;
              }
            }
          })()
        )
      )
      : null
  );
}

/** Classify a direct call as forcing the marker live, killing it, or passing through its liveness. */
// local
function xaBeX64MvCallEffect(tgt: unknown, svM: unknown): unknown {
  if ((!al_truthy(xaBeX64MvUserCallP(tgt)))) {
    return sym("live");
  } else if ((al_truthy(xaBeX64PeepRtSvP(tgt)) || ((!(svM === null)) && svM.has(tgt)))) {
    return sym("dead");
  } else {
    return sym("pass");
  }
}

/**
 * Backward 1-bit `gs:[224]` MV-marker liveness transfer across one instruction (using `sv-m` so known single-value
 * calls that unconditionally clear `gs:[224]` before returning also kill earlier redundant clears).
 */
export function xaBeX64MvStep(ins: unknown, live: unknown, lblToBid: unknown, liveInM: unknown, svM: unknown): unknown {
  switch (head(ins)) {
    case 150n:
    {
      if (((nth(1n, ins) === 224n) && al_equal(nth(2n, ins), 0n))) {
        return null;
      } else {
        return live;
      }
    }
    case 71n:
    {
      if ((nth(1n, ins) === 224n)) {
        return null;
      } else {
        return live;
      }
    }
    case 70n:
    {
      if ((nth(2n, ins) === 224n)) {
        return true;
      } else {
        return live;
      }
    }
    case 21n:
    case 59n:
    case 60n:
    {
      return true;
    }
    case 9n:
    {
      switch (xaBeX64MvCallEffect(head(tail(ins)), svM)) {
        case sym("live"):
        {
          return true;
        }
        case sym("dead"):
        {
          return null;
        }
        default:
        {
          return live;
        }
      }
    }
    case 7n:
    case 8n:
    {
      const tbid = (lblToBid.get(nth(1n, ins)) ?? null);
      if ((tbid === null)) {
        return true;
      } else {
        return al_bool((!((liveInM.get(tbid) ?? null) === null)));
      }
    }
    case 5n:
    case 6n:
    {
      const tbid = (lblToBid.get(nth(2n, ins)) ?? null);
      return (
        al_truthy(live)
          ? live
          : ((tbid === null) ? true : al_bool((!((liveInM.get(tbid) ?? null) === null))))
      );
    }
    default:
    {
      return live;
    }
  }
}

/**
 * Summarize MV live-in as true or the OR of a list of successor block ids (nil means false).
 * Writes discard the downstream expression; reads and unknown exits replace it with true.
 */
// local
function xaBeX64MvBlkDeps(revInsts: unknown, deps: unknown, lblToBid: unknown, svM: unknown): unknown {
  if ((revInsts === null)) {
    return deps;
  } else {
    const ins = head(revInsts);
    const deps1 = (() => {
      switch (head(ins)) {
        case 150n:
        {
          if (((head(tail(ins)) === 224n) && al_equal(nth(2n, ins), 0n))) {
            return null;
          } else {
            return deps;
          }
        }
        case 71n:
        {
          if ((head(tail(ins)) === 224n)) {
            return null;
          } else {
            return deps;
          }
        }
        case 70n:
        {
          if ((nth(2n, ins) === 224n)) {
            return true;
          } else {
            return deps;
          }
        }
        case 21n:
        case 59n:
        case 60n:
        {
          return true;
        }
        case 9n:
        {
          switch (xaBeX64MvCallEffect(head(tail(ins)), svM)) {
            case sym("live"):
            {
              return true;
            }
            case sym("dead"):
            {
              return null;
            }
            default:
            {
              return deps;
            }
          }
        }
        case 7n:
        case 8n:
        {
          const bid = (lblToBid.get(head(tail(ins))) ?? null);
          if ((bid === null)) {
            return true;
          } else {
            return [bid];
          }
        }
        case 5n:
        case 6n:
        {
          if (al_eq(deps, true)) {
            return true;
          } else {
            const bid = (lblToBid.get(nth(2n, ins)) ?? null);
            if ((bid === null)) {
              return true;
            } else {
              return cons(bid, deps);
            }
          }
        }
        default:
        {
          return deps;
        }
      }
    })();
    return xaBeX64MvBlkDeps(tail(revInsts), deps1, lblToBid, svM);
  }
}

/** Decode MV block dependencies once rather than interpreting the whole IR on every sweep. */
// local
function xaBeX64MvDepsVec(blks: unknown, i: unknown, nb: unknown, lblToBid: unknown, svM: unknown, acc: unknown): unknown {
  if ((i < 0n)) {
    return xaAirListToVec(acc);
  } else {
    const blk = al_vec_ref(blks, i);
    const next = al_wrap((i + 1n));
    const ft = ((al_truthy(al_vec_ref(blk, 3n)) && (next < nb)) ? [next] : null);
    const deps = xaBeX64MvBlkDeps(al_vec_ref(blk, 2n), ft, lblToBid, svM);
    return xaBeX64MvDepsVec(blks, al_wrap((i - 1n)), nb, lblToBid, svM, cons(deps, acc));
  }
}

/** Evaluate the summary on the current sweep's live-in values. */
// local
function xaBeX64MvDepsLiveP(deps: unknown, liveInM: unknown): unknown {
  if (al_eq(deps, true)) {
    return true;
  } else if ((deps === null)) {
    return null;
  } else if (al_truthy((liveInM.get(head(deps)) ?? null))) {
    return true;
  } else {
    return xaBeX64MvDepsLiveP(tail(deps), liveInM);
  }
}

/** Iterate MV-marker liveness backwards with the original 24-sweep fail-closed cap. */
// local
function xaBeX64MvSolve(depVec: unknown, i: unknown, last: unknown, liveInM: unknown, iter: unknown, chg: unknown): unknown {
  if ((i < 0n)) {
    if ((!al_truthy(chg))) {
      return liveInM;
    } else if ((iter >= 23n)) {
      return null;
    } else {
      return xaBeX64MvSolve(depVec, last, last, liveInM, al_wrap((iter + 1n)), null);
    }
  } else {
    const oldIn = al_bool((!((liveInM.get(i) ?? null) === null)));
    const newIn = xaBeX64MvDepsLiveP(al_vec_ref(depVec, i), liveInM);
    if (al_eq(newIn, oldIn)) {
      return xaBeX64MvSolve(depVec, al_wrap((i - 1n)), last, liveInM, iter, chg);
    } else {
      return xaBeX64MvSolve(depVec, al_wrap((i - 1n)), last, mapPut(liveInM, i, newIn), iter, true);
    }
  }
}

/**
 * Rewrite one block's reversed instructions dropping dead `(150 224 0)` clears whose `gs:[224]` is overwritten
 * before any read, non-user call, or function exit.
 */
export function xaBeX64MvRwBlk(revInsts: unknown, live: unknown, lblToBid: unknown, liveInM: unknown, svM: unknown, out: unknown): unknown {
  if ((revInsts === null)) {
    return out;
  } else {
    const ins = head(revInsts);
    const op = head(ins);
    if (((!al_truthy(live)) && (op === 150n) && (nth(1n, ins) === 224n) && al_equal(nth(2n, ins), 0n))) {
      return xaBeX64MvRwBlk(tail(revInsts), live, lblToBid, liveInM, svM, out);
    } else {
      return xaBeX64MvRwBlk(tail(revInsts), xaBeX64MvStep(ins, live, lblToBid, liveInM, svM), lblToBid, liveInM, svM, cons(ins, out));
    }
  }
}

/** Prepend the rewritten reversed blocks directly onto their final suffix. */
// local
function xaBeX64MvEmitBlks(blks: unknown, i: unknown, nb: unknown, lblToBid: unknown, liveInM: unknown, svM: unknown, out: unknown): unknown {
  if ((i < 0n)) {
    return out;
  } else {
    const blk = al_vec_ref(blks, i);
    const ftP = al_vec_ref(blk, 3n);
    const ftIn = (
      al_truthy(ftP)
        ? (
          al_bool((al_wrap((i + 1n)) < nb)) &&
          al_bool((!((liveInM.get(al_wrap((i + 1n))) ?? null) === null)))
        )
        : null
    );
    const rw = xaBeX64MvRwBlk(al_vec_ref(blk, 2n), ftIn, lblToBid, liveInM, svM, out);
    return xaBeX64MvEmitBlks(blks, al_wrap((i - 1n)), nb, lblToBid, liveInM, svM, xaAppendFast(al_vec_ref(blk, 1n), rw));
  }
}

/**
 * Forward straight-line scan from just after an MV-marker clear: t when `gs:[224]` is certainly read on the only path
 * (a marker load, a function exit or a live call) before any write, branch, or end of code; nil when undecided.
 */
export function xaBeX64MvScanLiveP(xs: unknown, svM: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    switch (op) {
      case 150n:
      {
        if (((nth(1n, ins) === 224n) && al_equal(nth(2n, ins), 0n))) {
          return null;
        } else {
          return xaBeX64MvScanLiveP(tail(xs), svM);
        }
      }
      case 71n:
      {
        if ((nth(1n, ins) === 224n)) {
          return null;
        } else {
          return xaBeX64MvScanLiveP(tail(xs), svM);
        }
      }
      case 70n:
      {
        if ((nth(2n, ins) === 224n)) {
          return true;
        } else {
          return xaBeX64MvScanLiveP(tail(xs), svM);
        }
      }
      case 21n:
      case 59n:
      case 60n:
      {
        return true;
      }
      case 9n:
      {
        switch (xaBeX64MvCallEffect(head(tail(ins)), svM)) {
          case sym("live"):
          {
            return true;
          }
          case sym("dead"):
          {
            return null;
          }
          default:
          {
            return xaBeX64MvScanLiveP(tail(xs), svM);
          }
        }
      }
      case 5n:
      case 6n:
      case 7n:
      case 8n:
      {
        return null;
      }
      default:
      {
        return xaBeX64MvScanLiveP(tail(xs), svM);
      }
    }
  }
}

/**
 * True when every `(150 224 0)` clear of `xs` is followed on its single straight-line path by a certain marker read,
 * so `xa-be-x64-dead-mv-clear` could drop none of them and its CFG solve can be skipped.
 */
export function xaBeX64MvAllLiveP(xs: unknown, svM: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if (al_truthy((() => {
    const ins = head(xs);
    return (
      al_bool((head(ins) === 150n)) &&
      (al_bool((nth(1n, ins) === 224n)) && al_equal(nth(2n, ins), 0n))
    );
  })())) {
    if (al_truthy(xaBeX64MvScanLiveP(tail(xs), svM))) {
      return xaBeX64MvAllLiveP(tail(xs), svM);
    } else {
      return null;
    }
  } else {
    return xaBeX64MvAllLiveP(tail(xs), svM);
  }
}

/**
 * True when the backward marker liveness `live-in-m` leaves some `(150 224 0)` clear of a block dead, i.e. exactly when
 * `xa-be-x64-mv-emit-blks` would drop an instruction (the same transfer as `xa-be-x64-mv-rw-blk`, without rebuilding).
 */
export function xaBeX64MvAnyDeadP(blks: unknown, i: unknown, nb: unknown, lblToBid: unknown, liveInM: unknown, svM: unknown): unknown {
  if ((i < 0n)) {
    return null;
  } else {
    const blk = al_vec_ref(blks, i);
    const ftIn = (
      al_truthy(al_vec_ref(blk, 3n))
        ? (
          al_bool((al_wrap((i + 1n)) < nb)) &&
          al_bool((!((liveInM.get(al_wrap((i + 1n))) ?? null) === null)))
        )
        : null
    );
    if (al_truthy(xaBeX64MvDeadInBlkP(al_vec_ref(blk, 2n), ftIn, lblToBid, liveInM, svM))) {
      return true;
    } else {
      return xaBeX64MvAnyDeadP(blks, al_wrap((i - 1n)), nb, lblToBid, liveInM, svM);
    }
  }
}

/** True when walking one block's reversed instructions backwards from liveness `live` meets a clear while dead. */
export function xaBeX64MvDeadInBlkP(revInsts: unknown, live: unknown, lblToBid: unknown, liveInM: unknown, svM: unknown): unknown {
  if ((revInsts === null)) {
    return null;
  } else if (al_truthy((() => {
    const ins = head(revInsts);
    return (
      al_bool((!al_truthy(live))) &&
      (
        al_bool((head(ins) === 150n)) &&
        (al_bool((nth(1n, ins) === 224n)) && al_equal(nth(2n, ins), 0n))
      )
    );
  })())) {
    return true;
  } else {
    return xaBeX64MvDeadInBlkP(tail(revInsts), xaBeX64MvStep(head(revInsts), live, lblToBid, liveInM, svM), lblToBid, liveInM, svM);
  }
}

/**
 * Eliminate dead `(150 224 0)` (`mov gs:[224], 0`) MV-marker clears in framed, catch-free functions whenever every
 * path overwrites `gs:[224]` before any MV read, runtime/indirect call, tailcall, or return. Returns `ir` itself when no
 * clear can go (every clear provably read on its straight-line path, or none dead after the CFG solve).
 */
export function xaBeX64DeadMvClear(ir: unknown, fr: unknown, svM: unknown): unknown {
  if (((ir === null) ||
    al_truthy(xaBeX64FrFramelessP(fr)) ||
    (!(al_truthy(xaBeX64MvPrescan(ir, 0n)))) ||
    al_truthy(xaBeX64MvAllLiveP(ir, svM)))) {
    return ir;
  } else {
    const sp = xaBeX64LvSplit(ir, null, null, 0n, null, null, null, null, null, new Map());
    const blksRaw = nth(0n, sp);
    const lblToBid = nth(1n, sp);
    if ((blksRaw === null)) {
      return ir;
    } else {
      const blks = xaAirListToVec(blksRaw);
      const nb = al_len(blks);
      const last = al_wrap((nb - 1n));
      const deps = xaBeX64MvDepsVec(blks, last, nb, lblToBid, svM, null);
      const liveInM = xaBeX64MvSolve(deps, last, last, new Map(), 0n, null);
      if (((liveInM === null) ||
        (!(al_truthy(xaBeX64MvAnyDeadP(blks, last, nb, lblToBid, liveInM, svM)))))) {
        return ir;
      } else {
        return xaBeX64MvEmitBlks(blks, last, nb, lblToBid, liveInM, svM, null);
      }
    }
  }
}

/**
 * Run the full x86-64 peephole pipeline with explicit `mv-ret-p` multi-return liveness seeding: exact jump-table label
 * seeding, forward-edge/cold-stub merges, 17-bit GPR+flag liveness with module `sv-m`, stub hoisting, runtime tail calls,
 * dead MV-marker clear, scalar XMM peepholes and dead slot-store removal.
 */
export function xaBeX64PeepholeSvEx(irList: unknown, fr: unknown, hasJtblP: unknown, hasFpGetP: unknown, cmodIn: unknown, cmodOut: unknown, coldFirst: unknown, callArityM: unknown, svM: unknown, mvRetP: unknown): unknown {
  if ((irList === null)) {
    return irList;
  } else {
    const ref0 = (
      (al_truthy(hasJtblP) && (!(cmodOut === null)))
        ? xaBeX64PeepCollectDataLbls(
          xaCmodXcmdata(cmodOut),
          ((cmodIn === null) ? null : xaCmodXcmdata(cmodIn)),
          new Map()
        )
        : new Map()
    );
    const li = xaBeX64PeepLabelInfoR2(irList, ref0, new Map(), new Map(), ref0, new Map(), null);
    const refM = cons(nth(0n, li), nth(1n, li));
    const cfgM = [nth(2n, li), nth(3n, li), ref0, svM, hasJtblP];
    const safeSlotMin = (al_truthy(hasFpGetP) ? 0n : ((xaBeX64FrAllocaBase(fr) < 0n) ? xaBeX64FrTmp3(fr) : -1000000000n));
    const ir0 = xaBeX64FwdConstSlots(irList, head(refM), fr, safeSlotMin, hasFpGetP);
    const p1 = xaBeX64PeepRunEx(ir0, refM, safeSlotMin, null, null, null, null, null, null, cfgM, new Map(), null);
    const pre = xaBeX64LlPrescan(p1, 2n, null, new Map());
    const lc = (al_truthy(nth(1n, pre)) ? xaBeX64LeaCse(p1, head(refM), null, null) : p1);
    const rot = xaBeX64LoopLayout(lc, head(refM), coldFirst, nth(0n, pre), nth(2n, pre));
    const ref2 = xaBeX64CollectRefLbls(head(rot), ref0);
    const p2 = xaBeX64LivenessOptR3(
      head(rot),
      ref2,
      coldFirst,
      callArityM,
      (al_truthy(hasFpGetP) ? null : safeSlotMin),
      mvRetP
    );
    const p2o = xaBeX64OvfUndo(p2, callArityM, mvRetP);
    const p3 = xaBeX64PostLvBrClean(p2o, ref0, coldFirst, xaBeX64FrCountedP(fr));
    const p3h = xaBeX64SteadyPeep(p3, fr, hasFpGetP, callArityM, safeSlotMin, cmodOut);
    const p4 = xaBeX64DeadMvClear(p3h, fr, svM);
    const p4x = xaBeX64FwdImmOvfStores(xaBeX64XsPeep(p4, fr, hasFpGetP, safeSlotMin), safeSlotMin);
    const p4n = xaBeX64DropNoopTmpsave(p4x, fr, safeSlotMin, hasFpGetP);
    return xaBeX64DeadSlotStores(p4n, fr, safeSlotMin, hasFpGetP);
  }
}

/** Backwards-compatible 9-argument peephole entry point (`mv-ret-p` inferred from TC ops only). */
export function xaBeX64PeepholeSv(irList: unknown, fr: unknown, hasJtblP: unknown, hasFpGetP: unknown, cmodIn: unknown, cmodOut: unknown, coldFirst: unknown, callArityM: unknown, svM: unknown): unknown {
  return xaBeX64PeepholeSvEx(irList, fr, hasJtblP, hasFpGetP, cmodIn, cmodOut, coldFirst, callArityM, svM, null);
}

/** Backwards-compatible 8-argument peephole entry point without module-wide `sv-m`. */
export function xaBeX64PeepholeEx(irList: unknown, fr: unknown, hasJtblP: unknown, hasFpGetP: unknown, cmodIn: unknown, cmodOut: unknown, coldFirst: unknown, callArityM: unknown): unknown {
  return xaBeX64PeepholeSv(irList, fr, hasJtblP, hasFpGetP, cmodIn, cmodOut, coldFirst, callArityM, null);
}

/** Run the x86 peephole with label and frame-slot facts gathered for this function. */
export function xaBeX64Peephole(irList: unknown, fr: unknown, hasJtblP: unknown, hasFpGetP: unknown): unknown {
  return xaBeX64PeepholeEx(irList, fr, hasJtblP, hasFpGetP, null, null, null, null);
}

/** Check whether any instruction in `ir` addresses `[rbp + disp]` with `disp < limit` (O(1) jump-table dispatch). */
export function xaBeX64InsRbpBelowP(ins: unknown, limit: unknown): unknown {
  if ((!pairp(ins))) {
    return null;
  } else {
    switch (head(ins)) {
      case 2n:
      case 14n:
      case 38n:
      case 81n:
      case 95n:
      case 97n:
      case 106n:
      case 111n:
      case 114n:
      case 121n:
      case 126n:
      case 127n:
      case 134n:
      case 135n:
      case 143n:
      case 245n:
      case 261n:
      case 171n:
      {
        return (al_equal(nth(2n, ins), 5n) && (numberp(nth(3n, ins)) && al_bool((nth(3n, ins) < limit))));
      }
      case 3n:
      case 39n:
      case 72n:
      case 73n:
      case 74n:
      case 96n:
      case 98n:
      case 107n:
      case 115n:
      case 122n:
      case 128n:
      case 136n:
      case 142n:
      case 144n:
      case 151n:
      {
        return (al_equal(nth(1n, ins), 5n) && (numberp(nth(2n, ins)) && al_bool((nth(2n, ins) < limit))));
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
        return (al_equal(nth(2n, ins), 5n) || al_equal(nth(3n, ins), 5n));
      }
      case 41n:
      case 43n:
      case 45n:
      case 188n:
      case 190n:
      case 211n:
      case 248n:
      {
        return (al_equal(nth(1n, ins), 5n) || al_equal(nth(2n, ins), 5n));
      }
      default:
      {
        return null;
      }
    }
  }
}

/** Return true if any instruction in an x86-64 IR list accesses `[rbp + disp]` below `limit`. */
export function xaBeX64IrUsesRbpBelowP(ir: unknown, limit: unknown): unknown {
  if ((ir === null)) {
    return null;
  } else if (al_truthy(xaBeX64InsRbpBelowP(head(ir), limit))) {
    return true;
  } else {
    return xaBeX64IrUsesRbpBelowP(tail(ir), limit);
  }
}

/** Rewrite (or drop when 0) the prologue `sub rsp, old-sub` instruction before the first body block label. */
export function xaBeX64PatchPrologueSub(xs: unknown, oldSub: unknown, newSub: unknown, seenPro: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const op = head(ins);
    if ((al_truthy(seenPro) && (op === 12n) && (nth(1n, ins) === 4n) && (nth(2n, ins) === oldSub))) {
      if ((newSub > 0n)) {
        return xaRevPrepend(acc, cons([12n, 4n, newSub], tail(xs)));
      } else {
        return xaRevPrepend(acc, tail(xs));
      }
    } else if ((al_truthy(seenPro) && (op === 0n))) {
      return xaRevPrepend(acc, xs);
    } else {
      return xaBeX64PatchPrologueSub(tail(xs), oldSub, newSub, (
        al_truthy(seenPro)
          ? seenPro
          : (al_bool((op === 1n)) && (al_bool((nth(1n, ins) === 5n)) && al_bool((nth(2n, ins) === 4n))))
      ), cons(ins, acc));
    }
  }
}

/** Shrink a framed function's prologue `sub rsp` when scratch slots below `pos-after-prof` were never referenced. */
export function xaBeX64TrimFrame(irList: unknown, fr: unknown): unknown {
  const posProf = xaBeX64FrPosAfterProf(fr);
  const topUsed = xaBeX64FrTopUsed(fr);
  if ((al_truthy(xaBeX64FrFramelessP(fr)) ||
    (xaBeX64FrAllocaBase(fr) < 0n) ||
    (xaBeX64FrTier2OutBytes(fr) > 0n) ||
    (posProf === null) ||
    (topUsed === null))) {
    return irList;
  } else {
    const oldRawSub = xaBeX64FrRawSub(fr);
    const newTot = xaBeX64AlignUp(posProf, 16n);
    const newRawSub = al_wrap((newTot - topUsed));
    if (((newRawSub >= 0n) &&
      (newRawSub < oldRawSub) &&
      (!(al_truthy(xaBeX64IrUsesRbpBelowP(irList, al_wrap((0n - posProf)))))))) {
      return xaBeX64PatchPrologueSub(irList, oldRawSub, newRawSub, null, null);
    } else {
      return irList;
    }
  }
}

/** Build `(list cs-pairs cs-off-m cs-mask)` from `saved-raw-offs` (`((reg-name . off) ...)`). */
export function xaBeX64RcsBuildSaved(rawOffs: unknown, pairs: unknown, offM: unknown, mask: unknown): unknown {
  if ((rawOffs === null)) {
    return [reverse(pairs), offM, mask];
  } else {
    const p = head(rawOffs);
    const gid = xaBeX64GprId(head(p));
    const off = tail(p);
    return xaBeX64RcsBuildSaved(tail(rawOffs), cons(cons(gid, off), pairs), mapPut(offM, off, gid), (mask | al_wrap((1n << (gid & 63n)))));
  }
}

/**
 * Verify every reference to a saved-callee slot `[rbp+off]` is strictly its canonical save/restore and check for
 * disqualifying instructions (`lea [rbp-...]`, `syscall`, `cpuid`, `xgetbv`, `jmp-r`); returns `(cons ok-p has-call-p)`.
 */
export function xaBeX64RcsCheck(xs: unknown, csOffM: unknown, hasCall: unknown): unknown {
  if ((xs === null)) {
    return cons(true, hasCall);
  } else {
    const ins = head(xs);
    const op = head(ins);
    switch (op) {
      case 53n:
      case 60n:
      case 103n:
      case 104n:
      case 227n:
      case 228n:
      case 229n:
      case 230n:
      case 231n:
      case 232n:
      case 233n:
      case 234n:
      case 235n:
      case 236n:
      case 237n:
      {
        return cons(null, null);
      }
      case 9n:
      case 59n:
      {
        return xaBeX64RcsCheck(tail(xs), csOffM, true);
      }
      case 3n:
      {
        if (((nth(1n, ins) === 5n) && csOffM.has(nth(2n, ins)))) {
          if ((nth(3n, ins) === (csOffM.get(nth(2n, ins)) ?? null))) {
            return xaBeX64RcsCheck(tail(xs), csOffM, hasCall);
          } else {
            return cons(null, null);
          }
        } else {
          return xaBeX64RcsCheck(tail(xs), csOffM, hasCall);
        }
      }
      case 2n:
      {
        if (((nth(2n, ins) === 5n) && csOffM.has(nth(3n, ins)))) {
          if ((nth(1n, ins) === (csOffM.get(nth(3n, ins)) ?? null))) {
            return xaBeX64RcsCheck(tail(xs), csOffM, hasCall);
          } else {
            return cons(null, null);
          }
        } else {
          return xaBeX64RcsCheck(tail(xs), csOffM, hasCall);
        }
      }
      case 14n:
      case 148n:
      {
        if (((nth(2n, ins) === 5n) && (((op === 14n) ? nth(3n, ins) : nth(5n, ins)) < 0n))) {
          return cons(null, null);
        } else {
          return xaBeX64RcsCheck(tail(xs), csOffM, hasCall);
        }
      }
      case 38n:
      case 135n:
      case 143n:
      case 245n:
      case 261n:
      {
        if (((nth(2n, ins) === 5n) && csOffM.has(nth(3n, ins)))) {
          return cons(null, null);
        } else {
          return xaBeX64RcsCheck(tail(xs), csOffM, hasCall);
        }
      }
      case 39n:
      case 136n:
      case 142n:
      case 144n:
      {
        if (((nth(1n, ins) === 5n) && csOffM.has(nth(2n, ins)))) {
          return cons(null, null);
        } else {
          return xaBeX64RcsCheck(tail(xs), csOffM, hasCall);
        }
      }
      case 40n:
      case 42n:
      case 44n:
      case 187n:
      case 196n:
      case 197n:
      case 120n:
      case 246n:
      case 247n:
      {
        if ((nth(2n, ins) === 5n)) {
          return cons(null, null);
        } else {
          return xaBeX64RcsCheck(tail(xs), csOffM, hasCall);
        }
      }
      case 41n:
      case 43n:
      case 45n:
      case 188n:
      case 190n:
      case 248n:
      case 72n:
      case 73n:
      case 74n:
      {
        if ((nth(1n, ins) === 5n)) {
          return cons(null, null);
        } else {
          return xaBeX64RcsCheck(tail(xs), csOffM, hasCall);
        }
      }
      case 210n:
      {
        if (((nth(2n, ins) === 5n) || (nth(3n, ins) === 5n))) {
          return cons(null, null);
        } else {
          return xaBeX64RcsCheck(tail(xs), csOffM, hasCall);
        }
      }
      case 211n:
      {
        if (((nth(1n, ins) === 5n) || (nth(2n, ins) === 5n))) {
          return cons(null, null);
        } else {
          return xaBeX64RcsCheck(tail(xs), csOffM, hasCall);
        }
      }
      default:
      {
        return xaBeX64RcsCheck(tail(xs), csOffM, hasCall);
      }
    }
  }
}

/** Strip canonical callee-saved saves/restores for slots in `off-m` from IR (used for interference analysis). */
export function xaBeX64RcsMaskSr(xs: unknown, offM: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const op = head(ins);
    if ((((op === 3n) && (nth(1n, ins) === 5n) && offM.has(nth(2n, ins))) ||
      ((op === 2n) && (nth(2n, ins) === 5n) && offM.has(nth(3n, ins))))) {
      return xaBeX64RcsMaskSr(tail(xs), offM, acc);
    } else {
      return xaBeX64RcsMaskSr(tail(xs), offM, cons(ins, acc));
    }
  }
}

/**
 * Return the 16-bit mask of GPRs written or implicitly clobbered by `ins` (65535 on unmodeled ops).
 * Local jumps `(7|8 lbl)` with `lbl` in `lbl-to-bid` clobber nothing; external tailcalls clobber caller-saved regs.
 */
export function xaBeX64RcsDefMask(ins: unknown, lblToBid: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case 0n:
    case 3n:
    case 5n:
    case 6n:
    case 10n:
    case 13n:
    case 17n:
    case 18n:
    case 20n:
    case 21n:
    case 22n:
    case 28n:
    case 263n:
    case 39n:
    case 41n:
    case 43n:
    case 45n:
    case 188n:
    case 190n:
    case 248n:
    case 51n:
    case 191n:
    case 71n:
    case 75n:
    case 186n:
    case 79n:
    case 81n:
    case 82n:
    case 83n:
    case 85n:
    case 86n:
    case 87n:
    case 88n:
    case 89n:
    case 90n:
    case 91n:
    case 92n:
    case 94n:
    case 95n:
    case 96n:
    case 97n:
    case 98n:
    case 99n:
    case 100n:
    case 101n:
    case 102n:
    case 105n:
    case 106n:
    case 107n:
    case 108n:
    case 109n:
    case 110n:
    case 111n:
    case 112n:
    case 113n:
    case 114n:
    case 115n:
    case 116n:
    case 117n:
    case 118n:
    case 119n:
    case 121n:
    case 122n:
    case 123n:
    case 124n:
    case 125n:
    case 126n:
    case 127n:
    case 128n:
    case 129n:
    case 130n:
    case 131n:
    case 133n:
    case 134n:
    case 136n:
    case 142n:
    case 144n:
    case 150n:
    case 151n:
    case 152n:
    case 153n:
    case 154n:
    case 155n:
    case 156n:
    case 157n:
    case 158n:
    case 159n:
    case 160n:
    case 161n:
    case 162n:
    case 164n:
    case 165n:
    case 166n:
    case 167n:
    case 168n:
    case 169n:
    case 170n:
    case 171n:
    case 172n:
    case 173n:
    case 174n:
    case 175n:
    case 176n:
    case 179n:
    case 180n:
    case 181n:
    case 184n:
    case 185n:
    case 192n:
    case 193n:
    case 194n:
    case 195n:
    case 196n:
    case 197n:
    case 198n:
    case 199n:
    case 200n:
    case 201n:
    case 202n:
    case 203n:
    case 204n:
    case 205n:
    case 206n:
    case 208n:
    case 209n:
    case 210n:
    case 211n:
    case 212n:
    case 213n:
    case 214n:
    case 215n:
    case 216n:
    case 217n:
    case 218n:
    case 219n:
    case 220n:
    case 221n:
    case 222n:
    case 223n:
    case 224n:
    case 225n:
    case 226n:
    case 262n:
    case 264n:
    case 265n:
    {
      return 0n;
    }
    case 7n:
    case 8n:
    {
      if (((!(lblToBid === null)) && (!((lblToBid.get(nth(1n, ins)) ?? null) === null)))) {
        return 0n;
      } else {
        return 4039n;
      }
    }
    case 9n:
    case 59n:
    {
      return 4039n;
    }
    case 1n:
    case 2n:
    case 4n:
    case 11n:
    case 12n:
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
    case 61n:
    case 62n:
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
    case 261n:
    {
      return al_wrap((1n << (nth(1n, ins) & 63n)));
    }
    case 76n:
    case 140n:
    case 145n:
    {
      return al_wrap((1n << (nth(2n, ins) & 63n)));
    }
    case 72n:
    case 73n:
    {
      return al_wrap((1n << (nth(3n, ins) & 63n)));
    }
    case 74n:
    {
      return 1n;
    }
    case 52n:
    {
      return 4n;
    }
    case 54n:
    case 55n:
    {
      return 194n;
    }
    case 243n:
    case 244n:
    {
      return 131n;
    }
    case 57n:
    case 58n:
    case 67n:
    {
      return (2n | al_wrap((1n << (nth(1n, ins) & 63n))));
    }
    case 63n:
    case 64n:
    case 65n:
    case 66n:
    case 238n:
    case 68n:
    {
      return 5n;
    }
    default:
    {
      return 65535n;
    }
  }
}

/** Update interference bitmasks for every callee-saved GPR in `cs-list` at one instruction with `def-m`, `live`, `nlive`. */
export function xaBeX64RcsUpdInterf(csList: unknown, defM: unknown, live: unknown, nlive: unknown, interf: unknown): unknown {
  if ((csList === null)) {
    return interf;
  } else {
    const cs = head(head(csList));
    const csb = al_wrap((1n << (cs & 63n)));
    const touch = (
      al_bool((!((defM & csb) === 0n))) ||
      (al_bool((!((live & csb) === 0n))) || al_bool((!((nlive & csb) === 0n))))
    );
    return xaBeX64RcsUpdInterf(tail(csList), defM, live, nlive, (
      al_truthy(touch)
        ? (() => {
          const cur = (interf.get(cs) ?? null);
          return mapPut(interf, cs, (((cur === null) ? 0n : cur) | ((defM | (live | nlive)) & 65535n)));
        })()
        : interf
    ));
  }
}

/** Walk one block's reversed instructions backward accumulating exact GPR interference for `cs-list`. */
export function xaBeX64RcsInterfBlk(revInsts: unknown, live: unknown, csList: unknown, lblToBid: unknown, liveInM: unknown, callArityM: unknown, retMask: unknown, interf: unknown): unknown {
  if ((revInsts === null)) {
    return interf;
  } else {
    const ins = head(revInsts);
    const rem = tail(revInsts);
    if (((head(ins) === 141n) &&
      pairp(rem) &&
      (head(head(rem)) === 140n) &&
      (nth(2n, head(rem)) === nth(1n, ins)))) {
      const r = nth(1n, ins);
      const db = al_wrap((1n << (r & 63n)));
      const nlive = ((live & (131071n ^ db)) | 65536n);
      const i1 = xaBeX64RcsUpdInterf(csList, db, live, nlive, interf);
      return xaBeX64RcsInterfBlk(tail(rem), nlive, csList, lblToBid, liveInM, callArityM, retMask, i1);
    } else {
      const nlive = xaBeX64LvStep(ins, live, lblToBid, liveInM, callArityM, retMask);
      const defM = xaBeX64RcsDefMask(ins, lblToBid);
      const i1 = xaBeX64RcsUpdInterf(csList, defM, live, nlive, interf);
      return xaBeX64RcsInterfBlk(rem, nlive, csList, lblToBid, liveInM, callArityM, retMask, i1);
    }
  }
}

/** Accumulate exact GPR interference across all blocks `0..nb-1`. */
export function xaBeX64RcsInterfBlks(blks: unknown, i: unknown, nb: unknown, csList: unknown, lblToBid: unknown, liveInM: unknown, callArityM: unknown, retMask: unknown, interf: unknown): unknown {
  if ((i >= nb)) {
    return interf;
  } else {
    const blk = al_vec_ref(blks, i);
    const ftP = al_at(blk, 3n);
    const ftRaw = ((al_truthy(ftP) && (al_wrap((i + 1n)) < nb)) ? xaBeX64LvGet(liveInM, al_wrap((i + 1n))) : null);
    const liveOut = ((ftRaw === null) ? 0n : ftRaw);
    const i1 = xaBeX64RcsInterfBlk(al_at(blk, 2n), liveOut, csList, lblToBid, liveInM, callArityM, retMask, interf);
    return xaBeX64RcsInterfBlks(blks, al_wrap((i + 1n)), nb, csList, lblToBid, liveInM, callArityM, retMask, i1);
  }
}

/** Greedily assign free caller-saved GPRs from `(10 0 1 2 6 7 8 9)` to non-interfering callee-saved GPRs in `cs-list`. */
export function xaBeX64RcsAssign(csList: unknown, interf: unknown, usedT: unknown, remapM: unknown, dropOffM: unknown): unknown {
  if ((csList === null)) {
    return cons(remapM, dropOffM);
  } else {
    const p = head(csList);
    const cs = head(p);
    const off = tail(p);
    const im0 = (interf.get(cs) ?? null);
    const im = (((im0 === null) ? 0n : im0) | usedT);
    const tReg = xaBeX64LvPickFreeSc(-1n, im, [10n, 0n, 1n, 2n, 6n, 7n, 8n, 9n]);
    if ((tReg < 0n)) {
      return xaBeX64RcsAssign(tail(csList), interf, usedT, remapM, dropOffM);
    } else {
      return xaBeX64RcsAssign(tail(csList), interf, (usedT | al_wrap((1n << (tReg & 63n)))), mapPut(remapM, cs, tReg), mapPut(dropOffM, off, cs));
    }
  }
}

/** Lookup remapped GPR id for `r` in `remap-m`, returning `r` when unmapped. */
export function xaBeX64RcsR(r: unknown, remapM: unknown): unknown {
  const h = (remapM.get(r) ?? null);
  if ((h === null)) {
    return r;
  } else {
    return h;
  }
}

/** Substitute all GPR operands of `ins` according to `remap-m` (returns `'drop` on self-move `(1 r r)`). */
export function xaBeX64RcsSubstIns(ins: unknown, remapM: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case 0n:
    case 5n:
    case 6n:
    case 7n:
    case 8n:
    case 9n:
    case 20n:
    case 21n:
    case 46n:
    case 47n:
    case 48n:
    case 49n:
    case 50n:
    case 51n:
    case 191n:
    case 52n:
    case 53n:
    case 54n:
    case 55n:
    case 243n:
    case 244n:
    case 68n:
    case 75n:
    case 186n:
    case 82n:
    case 83n:
    case 85n:
    case 86n:
    case 87n:
    case 88n:
    case 89n:
    case 90n:
    case 91n:
    case 94n:
    case 99n:
    case 100n:
    case 101n:
    case 102n:
    case 103n:
    case 104n:
    case 105n:
    case 108n:
    case 109n:
    case 110n:
    case 112n:
    case 113n:
    case 116n:
    case 117n:
    case 118n:
    case 119n:
    case 123n:
    case 124n:
    case 125n:
    case 129n:
    case 130n:
    case 131n:
    case 133n:
    case 150n:
    case 152n:
    case 153n:
    case 154n:
    case 155n:
    case 156n:
    case 157n:
    case 158n:
    case 159n:
    case 160n:
    case 161n:
    case 162n:
    case 164n:
    case 165n:
    case 166n:
    case 167n:
    case 168n:
    case 169n:
    case 170n:
    case 172n:
    case 173n:
    case 174n:
    case 175n:
    case 176n:
    case 179n:
    case 180n:
    case 181n:
    case 184n:
    case 185n:
    case 192n:
    case 193n:
    case 194n:
    case 195n:
    case 198n:
    case 199n:
    case 200n:
    case 201n:
    case 202n:
    case 203n:
    case 204n:
    case 205n:
    case 206n:
    case 208n:
    case 209n:
    case 212n:
    case 213n:
    case 214n:
    case 215n:
    case 216n:
    case 217n:
    case 218n:
    case 219n:
    case 220n:
    case 221n:
    case 222n:
    case 223n:
    case 224n:
    case 225n:
    case 226n:
    case 262n:
    case 264n:
    case 265n:
    {
      return ins;
    }
    case 1n:
    {
      const d = xaBeX64RcsR(nth(1n, ins), remapM);
      const s = xaBeX64RcsR(nth(2n, ins), remapM);
      if ((d === s)) {
        return sym("drop");
      } else {
        return [1n, d, s];
      }
    }
    case 18n:
    case 19n:
    case 57n:
    case 58n:
    case 59n:
    case 60n:
    case 61n:
    case 62n:
    case 63n:
    case 64n:
    case 65n:
    case 66n:
    case 238n:
    case 67n:
    case 138n:
    case 207n:
    case 141n:
    {
      return [op, xaBeX64RcsR(nth(1n, ins), remapM)];
    }
    case 4n:
    case 10n:
    case 11n:
    case 12n:
    case 13n:
    case 15n:
    case 16n:
    case 31n:
    case 32n:
    case 33n:
    case 34n:
    case 35n:
    case 36n:
    case 70n:
    case 80n:
    case 84n:
    case 93n:
    case 132n:
    case 137n:
    case 183n:
    {
      return [op, xaBeX64RcsR(nth(1n, ins), remapM), nth(2n, ins)];
    }
    case 17n:
    case 71n:
    case 79n:
    case 92n:
    {
      return [op, nth(1n, ins), xaBeX64RcsR(nth(2n, ins), remapM)];
    }
    case 22n:
    case 23n:
    case 24n:
    case 25n:
    case 26n:
    case 27n:
    case 28n:
    case 263n:
    case 29n:
    case 30n:
    case 37n:
    case 56n:
    case 69n:
    case 78n:
    case 189n:
    case 139n:
    case 163n:
    {
      return [op, xaBeX64RcsR(nth(1n, ins), remapM), xaBeX64RcsR(nth(2n, ins), remapM)];
    }
    case 2n:
    case 14n:
    case 38n:
    case 77n:
    case 135n:
    case 143n:
    case 245n:
    case 261n:
    {
      return [op, xaBeX64RcsR(nth(1n, ins), remapM), xaBeX64RcsR(nth(2n, ins), remapM), nth(3n, ins)];
    }
    case 3n:
    case 39n:
    case 72n:
    case 73n:
    case 74n:
    case 136n:
    case 144n:
    {
      return [op, xaBeX64RcsR(nth(1n, ins), remapM), nth(2n, ins), xaBeX64RcsR(nth(3n, ins), remapM)];
    }
    case 142n:
    {
      return [142n, xaBeX64RcsR(nth(1n, ins), remapM), nth(2n, ins), nth(3n, ins)];
    }
    case 76n:
    {
      return [76n, nth(1n, ins), xaBeX64RcsR(nth(2n, ins), remapM), xaBeX64RcsR(nth(3n, ins), remapM)];
    }
    case 140n:
    {
      return [140n, nth(1n, ins), xaBeX64RcsR(nth(2n, ins), remapM)];
    }
    case 145n:
    {
      return [145n, nth(1n, ins), xaBeX64RcsR(nth(2n, ins), remapM), xaBeX64RcsR(nth(3n, ins), remapM)];
    }
    case 148n:
    {
      return [
        148n,
        xaBeX64RcsR(nth(1n, ins), remapM),
        xaBeX64RcsR(nth(2n, ins), remapM),
        xaBeX64RcsR(nth(3n, ins), remapM),
        nth(4n, ins),
        nth(5n, ins)
      ];
    }
    case 40n:
    case 42n:
    case 44n:
    case 187n:
    case 120n:
    case 246n:
    case 247n:
    {
      const t4 = tail(tail(tail(tail(ins))));
      if (pairp(t4)) {
        return [
          op,
          xaBeX64RcsR(nth(1n, ins), remapM),
          xaBeX64RcsR(nth(2n, ins), remapM),
          xaBeX64RcsR(nth(3n, ins), remapM),
          head(t4)
        ];
      } else {
        return [
          op,
          xaBeX64RcsR(nth(1n, ins), remapM),
          xaBeX64RcsR(nth(2n, ins), remapM),
          xaBeX64RcsR(nth(3n, ins), remapM)
        ];
      }
    }
    case 41n:
    case 43n:
    case 45n:
    case 188n:
    case 248n:
    {
      const t4 = tail(tail(tail(tail(ins))));
      if (pairp(t4)) {
        return [
          op,
          xaBeX64RcsR(nth(1n, ins), remapM),
          xaBeX64RcsR(nth(2n, ins), remapM),
          xaBeX64RcsR(nth(3n, ins), remapM),
          head(t4)
        ];
      } else {
        return [
          op,
          xaBeX64RcsR(nth(1n, ins), remapM),
          xaBeX64RcsR(nth(2n, ins), remapM),
          xaBeX64RcsR(nth(3n, ins), remapM)
        ];
      }
    }
    case 81n:
    case 95n:
    case 97n:
    case 106n:
    case 111n:
    case 114n:
    case 121n:
    case 126n:
    case 127n:
    case 134n:
    case 171n:
    {
      return [op, nth(1n, ins), xaBeX64RcsR(nth(2n, ins), remapM), nth(3n, ins)];
    }
    case 196n:
    case 197n:
    {
      return [
        op,
        nth(1n, ins),
        xaBeX64RcsR(nth(2n, ins), remapM),
        xaBeX64RcsR(nth(3n, ins), remapM),
        nth(4n, ins),
        nth(5n, ins)
      ];
    }
    case 210n:
    {
      return [
        op,
        nth(1n, ins),
        xaBeX64RcsR(nth(2n, ins), remapM),
        xaBeX64RcsR(nth(3n, ins), remapM),
        nth(4n, ins),
        nth(5n, ins),
        nth(6n, ins)
      ];
    }
    case 211n:
    {
      return [
        op,
        xaBeX64RcsR(nth(1n, ins), remapM),
        xaBeX64RcsR(nth(2n, ins), remapM),
        nth(3n, ins),
        nth(4n, ins),
        nth(5n, ins),
        nth(6n, ins)
      ];
    }
    case 96n:
    case 98n:
    case 107n:
    case 115n:
    case 122n:
    case 128n:
    case 151n:
    {
      return [op, xaBeX64RcsR(nth(1n, ins), remapM), nth(2n, ins), nth(3n, ins)];
    }
    case 190n:
    {
      return [
        190n,
        xaBeX64RcsR(nth(1n, ins), remapM),
        xaBeX64RcsR(nth(2n, ins), remapM),
        xaBeX64RcsR(nth(3n, ins), remapM),
        nth(4n, ins),
        nth(5n, ins)
      ];
    }
    default:
    {
      return ins;
    }
  }
}

/** Rewrite IR applying `remap-m` and dropping saves/restores for slots in `drop-off-m`. */
export function xaBeX64RcsRewrite(xs: unknown, remapM: unknown, dropOffM: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const op = head(ins);
    if ((((op === 3n) && (nth(1n, ins) === 5n) && dropOffM.has(nth(2n, ins))) ||
      ((op === 2n) && (nth(2n, ins) === 5n) && dropOffM.has(nth(3n, ins))))) {
      return xaBeX64RcsRewrite(tail(xs), remapM, dropOffM, acc);
    } else {
      const rw = xaBeX64RcsSubstIns(ins, remapM);
      return xaBeX64RcsRewrite(tail(xs), remapM, dropOffM, (al_eq(rw, sym("drop")) ? acc : cons(rw, acc)));
    }
  }
}

/**
 * Check whether an uncounted leaf IR list uses `rbp` (5) or `rsp` (4) ONLY in canonical frame setup/teardown
 * and the entry stack guard `(22 4 11)`.
 */
export function xaBeX64RcsCanStripFrameP(xs: unknown, seenPro: unknown): unknown {
  if ((xs === null)) {
    return seenPro;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((!al_truthy(seenPro)) && al_truthy(xaBeX64Tier2InP(xs)))) {
      return null;
    } else if (al_equal(ins, [22n, 4n, 11n])) {
      return xaBeX64RcsCanStripFrameP(tail(xs), seenPro);
    } else if (((!al_truthy(seenPro)) &&
      al_equal(ins, [18n, 5n]) &&
      pairp(tail(xs)) &&
      al_equal(nth(1n, xs), [1n, 5n, 4n]) &&
      pairp(tail(tail(xs))) &&
      al_equal(nth(2n, xs), [20n, 0n]))) {
      const after3 = tail(tail(tail(xs)));
      if ((pairp(after3) && (head(head(after3)) === 12n) && (nth(1n, head(after3)) === 4n))) {
        return xaBeX64RcsCanStripFrameP(tail(after3), true);
      } else {
        return xaBeX64RcsCanStripFrameP(after3, true);
      }
    } else if ((al_truthy(seenPro) &&
      al_equal(ins, [1n, 4n, 5n]) &&
      pairp(tail(xs)) &&
      al_equal(nth(1n, xs), [19n, 5n]))) {
      return xaBeX64RcsCanStripFrameP(tail(tail(xs)), true);
    } else {
      const u = xaBeX64LvScRwMask(ins, 0n);
      if (((op === 0n) ||
        (op === 5n) ||
        (op === 6n) ||
        (op === 7n) ||
        (op === 8n) ||
        (op === 21n) ||
        (op === 51n) ||
        (op === 191n) ||
        (op === 52n) ||
        (op === 54n) ||
        (op === 55n) ||
        (op === 243n) ||
        (op === 244n) ||
        (op === 68n) ||
        (op === 75n) ||
        (op === 186n) ||
        (op === 82n) ||
        (op === 83n) ||
        (op === 85n) ||
        (op === 86n) ||
        (op === 87n) ||
        (op === 88n) ||
        (op === 89n) ||
        (op === 90n) ||
        (op === 91n) ||
        (op === 94n) ||
        (op === 99n) ||
        (op === 100n) ||
        (op === 101n) ||
        (op === 102n) ||
        (op === 116n) ||
        (op === 117n) ||
        (op === 118n) ||
        (op === 119n) ||
        (op === 152n) ||
        (op === 168n) ||
        (op === 179n) ||
        (op === 180n) ||
        (op === 181n) ||
        (op === 184n) ||
        (op === 185n) ||
        (op === 192n) ||
        (op === 193n) ||
        (op === 194n) ||
        (op === 195n) ||
        ((op >= 198n) && (op <= 206n)) ||
        (op === 208n) ||
        (op === 209n) ||
        ((op >= 212n) && (op <= 226n)) ||
        (op === 262n) ||
        (op === 264n) ||
        (op === 265n))) {
        return xaBeX64RcsCanStripFrameP(tail(xs), seenPro);
      } else if (((op === 57n) ||
        (op === 58n) ||
        (op === 63n) ||
        (op === 64n) ||
        (op === 65n) ||
        (op === 66n) ||
        (op === 238n) ||
        (op === 67n) ||
        (op === 80n) ||
        (op === 84n) ||
        (op === 93n) ||
        (op === 96n) ||
        (op === 98n) ||
        (op === 115n) ||
        (op === 137n) ||
        (op === 183n) ||
        (op === 138n) ||
        (op === 207n) ||
        (op === 151n))) {
        if (((nth(1n, ins) === 4n) || (nth(1n, ins) === 5n))) {
          return null;
        } else {
          return xaBeX64RcsCanStripFrameP(tail(xs), seenPro);
        }
      } else if (((op === 79n) || (op === 81n) || (op === 92n) || (op === 95n) || (op === 97n) || (op === 114n))) {
        if (((nth(2n, ins) === 4n) || (nth(2n, ins) === 5n))) {
          return null;
        } else {
          return xaBeX64RcsCanStripFrameP(tail(xs), seenPro);
        }
      } else if (((op === 69n) || (op === 78n) || (op === 189n) || (op === 139n))) {
        if (((nth(1n, ins) === 4n) ||
          (nth(1n, ins) === 5n) ||
          (nth(2n, ins) === 4n) ||
          (nth(2n, ins) === 5n))) {
          return null;
        } else {
          return xaBeX64RcsCanStripFrameP(tail(xs), seenPro);
        }
      } else if (((u >= 0n) && ((u & 48n) === 0n))) {
        return xaBeX64RcsCanStripFrameP(tail(xs), seenPro);
      } else {
        return null;
      }
    }
  }
}

/** Strip canonical uncounted frame setup `(18 5) (1 5 4) (20 0) [(12 4 N)]` and epilogues `(1 4 5) (19 5)`. */
export function xaBeX64RcsStripFrame(xs: unknown, seenPro: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    if (((!al_truthy(seenPro)) &&
      al_equal(ins, [18n, 5n]) &&
      pairp(tail(xs)) &&
      al_equal(nth(1n, xs), [1n, 5n, 4n]) &&
      pairp(tail(tail(xs))) &&
      al_equal(nth(2n, xs), [20n, 0n]))) {
      const after3 = tail(tail(tail(xs)));
      if ((pairp(after3) && (head(head(after3)) === 12n) && (nth(1n, head(after3)) === 4n))) {
        return xaBeX64RcsStripFrame(tail(after3), true, acc);
      } else {
        return xaBeX64RcsStripFrame(after3, true, acc);
      }
    } else if ((al_truthy(seenPro) &&
      al_equal(ins, [1n, 4n, 5n]) &&
      pairp(tail(xs)) &&
      al_equal(nth(1n, xs), [19n, 5n]))) {
      return xaBeX64RcsStripFrame(tail(tail(xs)), true, acc);
    } else {
      return xaBeX64RcsStripFrame(tail(xs), seenPro, cons(ins, acc));
    }
  }
}

/** Mark any callee-saved GPR unexpectedly live at function entry as non-remappable (65535). */
export function xaBeX64RcsBanEntryLive(csList: unknown, entryIn: unknown, interf: unknown): unknown {
  if ((csList === null)) {
    return interf;
  } else {
    const cs = head(head(csList));
    return xaBeX64RcsBanEntryLive(tail(csList), entryIn, ((!((entryIn & al_wrap((1n << (cs & 63n)))) === 0n)) ? mapPut(interf, cs, 65535n) : interf));
  }
}

/** Filter `saved-raw-offs` down to entries whose save slot was not dropped by `drop-off-m`. */
// local
function xaBeX64RcsKeptRawOffs(pairs: unknown, dropOffM: unknown, acc: unknown): unknown {
  if ((pairs === null)) {
    return reverse(acc);
  } else {
    const p = head(pairs);
    return xaBeX64RcsKeptRawOffs(tail(pairs), dropOffM, (dropOffM.has(tail(p)) ? acc : cons(p, acc)));
  }
}

/** Replace the uncounted prologue's `(20 old-hdr)` immediately after `(18 5) (1 5 4)` with `(20 new-hdr)`. */
// local
function xaBeX64RcsPatchHdr(xs: unknown, oldHdr: unknown, newHdr: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((al_equal(head(xs), [18n, 5n]) &&
    pairp(tail(xs)) &&
    al_equal(nth(1n, xs), [1n, 5n, 4n]) &&
    pairp(tail(tail(xs))) &&
    al_equal(nth(2n, xs), [20n, oldHdr]))) {
    return xaRevPrepend(cons([20n, newHdr], cons([1n, 5n, 4n], cons([18n, 5n], acc))), tail(tail(tail(xs))));
  } else {
    return xaBeX64RcsPatchHdr(tail(xs), oldHdr, newHdr, cons(head(xs), acc));
  }
}

/**
 * Post-liveness callee-saved register remapper for uncounted framed functions: uses exact 17-bit interference (with
 * explicit `mv-ret-p` keeping `rdx`/`rcx`/`r8` live at `ret` for `raw-mv` and multi-return `no-tc` functions) to remap
 * callee-saved GPRs into free caller-saved GPRs, drops their saves/restores (updating any no-heap-regs header tag),
 * and recovers a 100% frameless leaf whenever all callee-saved regs, calls, and frame accesses vanish.
 */
export function xaBeX64RemapCalleeSavedEx(ir0: unknown, fr: unknown, cloSelfVids: unknown, hasFpGetP: unknown, callArityM: unknown, mvRetP: unknown): unknown {
  if (((ir0 === null) ||
    al_truthy(xaBeX64FrFramelessP(fr)) ||
    al_truthy(xaBeX64FrCountedP(fr)) ||
    (!(xaBeX64FrProfFid(fr) === null)) ||
    al_truthy(xaBeX64FrHasSimd(fr)) ||
    (xaBeX64FrAllocaBase(fr) < 0n) ||
    al_truthy(hasFpGetP))) {
    return ir0;
  } else if ((xaBeX64FrSavedRawOffs(fr) === null)) {
    const ir = xaBeX64TcOvfLeafFwd(ir0);
    if (al_truthy(xaBeX64RcsCanStripFrameP(ir, null))) {
      return xaBeX64RcsStripFrame(ir, null, null);
    } else {
      return ir;
    }
  } else {
    const ir = xaBeX64TcOvfLeafFwd(ir0);
    const sraw = xaBeX64FrSavedRawOffs(fr);
    const sb = xaBeX64RcsBuildSaved(sraw, null, new Map(), 0n);
    const csList = nth(0n, sb);
    const csOffM = nth(1n, sb);
    const csMask = nth(2n, sb);
    const chk = xaBeX64RcsCheck(ir, csOffM, null);
    if ((!al_truthy(head(chk)))) {
      return ir;
    } else {
      const hasCall = tail(chk);
      const irM = xaBeX64RcsMaskSr(ir, csOffM, null);
      const sp = xaBeX64LvSplit(irM, null, null, 0n, null, null, null, mvRetP, null, new Map());
      const blksRaw = nth(0n, sp);
      const lblToBid = nth(1n, sp);
      const retMask = ((al_truthy(nth(2n, sp)) ? 61759n : 61497n) & (131071n ^ csMask));
      if ((blksRaw === null)) {
        return ir;
      } else {
        const blks = xaBeX64LvPrepBlks(blksRaw, lblToBid, callArityM, retMask, null);
        const nb = al_len(blks);
        const liveInM = xaBeX64LvSolve(blks, nb);
        if ((liveInM === null)) {
          return ir;
        } else {
          const entryIn0 = xaBeX64LvGet(liveInM, 0n);
          const entryIn = (((entryIn0 === null) ? 0n : entryIn0) | (pairp(cloSelfVids) ? 1024n : 0n));
          const initInterf = xaBeX64RcsBanEntryLive(csList, entryIn, new Map());
          const i0 = xaBeX64RcsInterfBlks(blks, 0n, nb, csList, lblToBid, liveInM, callArityM, retMask, initInterf);
          const asgn = xaBeX64RcsAssign(csList, i0, (pairp(cloSelfVids) ? 1024n : 0n), new Map(), new Map());
          const remapM = head(asgn);
          const dropOffM = tail(asgn);
          if ((al_len(remapM) === 0n)) {
            return ir;
          } else {
            const irRw0 = xaBeX64RcsRewrite(ir, remapM, dropOffM, null);
            const oldHdr = xaBeX64NhrHdrTag(sraw);
            const newHdr = ((oldHdr === 0n) ? 0n : xaBeX64NhrHdrTag(xaBeX64RcsKeptRawOffs(sraw, dropOffM, null)));
            const irRw = ((oldHdr === newHdr) ? irRw0 : xaBeX64RcsPatchHdr(irRw0, oldHdr, newHdr, null));
            if (((!al_truthy(hasCall)) &&
              (al_len(dropOffM) === xaListLen(csList)) &&
              al_truthy(xaBeX64RcsCanStripFrameP(irRw, null)))) {
              return xaBeX64RcsStripFrame(irRw, null, null);
            } else {
              return irRw;
            }
          }
        }
      }
    }
  }
}

/** Backwards-compatible 5-argument callee-saved remapper entry point (`mv-ret-p` inferred from TC ops only). */
export function xaBeX64RemapCalleeSaved(ir: unknown, fr: unknown, cloSelfVids: unknown, hasFpGetP: unknown, callArityM: unknown): unknown {
  return xaBeX64RemapCalleeSavedEx(ir, fr, cloSelfVids, hasFpGetP, callArityM, null);
}

/**
 * Return `(cons rmask wmask)` of GPRs read/written by a pure/load/cmp instruction allowed in shrink-wrap hoisted
 * prefixes or clean early-exit bodies, or nil on disallowed ops (calls, stores, push/pop, branches, or unmodeled ops).
 */
export function xaBeX64SwPureInfo(ins: unknown, allowGsiP: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case 1n:
    {
      return cons(al_wrap((1n << (nth(2n, ins) & 63n))), al_wrap((1n << (nth(1n, ins) & 63n))));
    }
    case 4n:
    case 15n:
    case 16n:
    case 70n:
    {
      return cons(0n, al_wrap((1n << (nth(1n, ins) & 63n))));
    }
    case 10n:
    case 13n:
    {
      return cons(al_wrap((1n << (nth(1n, ins) & 63n))), 0n);
    }
    case 22n:
    case 28n:
    case 263n:
    {
      return cons((al_wrap((1n << (nth(1n, ins) & 63n))) | al_wrap((1n << (nth(2n, ins) & 63n)))), 0n);
    }
    case 11n:
    case 12n:
    case 31n:
    case 32n:
    case 33n:
    case 34n:
    case 35n:
    case 36n:
    case 61n:
    case 62n:
    case 137n:
    case 183n:
    case 138n:
    case 207n:
    case 141n:
    {
      const b = al_wrap((1n << (nth(1n, ins) & 63n)));
      return cons(b, b);
    }
    case 23n:
    case 24n:
    case 25n:
    case 26n:
    case 37n:
    {
      const db = al_wrap((1n << (nth(1n, ins) & 63n)));
      return cons((db | al_wrap((1n << (nth(2n, ins) & 63n)))), db);
    }
    case 27n:
    case 163n:
    {
      const d = nth(1n, ins);
      const s = nth(2n, ins);
      if ((d === s)) {
        return cons(0n, al_wrap((1n << (d & 63n))));
      } else {
        return cons((al_wrap((1n << (d & 63n))) | al_wrap((1n << (s & 63n)))), al_wrap((1n << (d & 63n))));
      }
    }
    case 56n:
    case 69n:
    case 77n:
    case 78n:
    case 189n:
    case 139n:
    {
      return cons(al_wrap((1n << (nth(2n, ins) & 63n))), al_wrap((1n << (nth(1n, ins) & 63n))));
    }
    case 2n:
    case 14n:
    case 38n:
    case 135n:
    case 143n:
    case 245n:
    case 261n:
    {
      return cons(al_wrap((1n << (nth(2n, ins) & 63n))), al_wrap((1n << (nth(1n, ins) & 63n))));
    }
    case 40n:
    case 42n:
    case 44n:
    case 187n:
    case 120n:
    case 148n:
    case 246n:
    case 247n:
    {
      return cons(
        (al_wrap((1n << (nth(2n, ins) & 63n))) | al_wrap((1n << (nth(3n, ins) & 63n)))),
        al_wrap((1n << (nth(1n, ins) & 63n)))
      );
    }
    case 76n:
    {
      const db = al_wrap((1n << (nth(2n, ins) & 63n)));
      return cons((db | al_wrap((1n << (nth(3n, ins) & 63n)))), db);
    }
    case 140n:
    {
      const b = al_wrap((1n << (nth(2n, ins) & 63n)));
      return cons(b, b);
    }
    case 145n:
    {
      return cons(al_wrap((1n << (nth(3n, ins) & 63n))), al_wrap((1n << (nth(2n, ins) & 63n))));
    }
    case 150n:
    {
      if (al_truthy(allowGsiP)) {
        return cons(0n, 0n);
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
 * Return the bitmask of GPRs read or written by a pure/load/cmp instruction allowed in shrink-wrap hoisted prefixes
 * or clean early-exit bodies (returns -1 on disallowed ops such as calls, stores, push/pop, or branches).
 */
export function xaBeX64SwPureRw(ins: unknown, allowGsiP: unknown): unknown {
  const pi = xaBeX64SwPureInfo(ins, allowGsiP);
  if ((pi === null)) {
    return -1n;
  } else {
    return (head(pi) | tail(pi));
  }
}

/** True when `r` is a callee-saved GPR (`rbx`=3, `r12`=12, `r13`=13, `r14`=14, `r15`=15) eligible for entry-copy sinking. */
export function xaBeX64SwCsRegP(r: unknown): unknown {
  return (
    al_bool((r === 3n)) ||
    (
      al_bool((r === 12n)) ||
      (al_bool((r === 13n)) || (al_bool((r === 14n)) || al_bool((r === 15n))))
    )
  );
}

/**
 * True when `r` is a caller-saved GPR (`rax,rcx,rdx,rsi,rdi,r8,r9,r10`, never `rsp`/`rbp`/`r11`/`r12`/`r13`) safe as
 * a sunk entry-copy source (none has low 3 bits == 4, so SIB substitution is always legal).
 */
export function xaBeX64SwCallerSrcP(r: unknown): unknown {
  return (
    al_bool((r === 0n)) ||
    (
      al_bool((r === 1n)) ||
      (
        al_bool((r === 2n)) ||
        (
          al_bool((r === 6n)) ||
          (al_bool((r === 7n)) || (al_bool((r === 8n)) || (al_bool((r === 9n)) || al_bool((r === 10n)))))
        )
      )
    )
  );
}

/** Verify every callee-saved GPR in `{3, 12, 13, 14, 15}` read by `rmask` has an active entry copy in `cs-copy-m`. */
export function xaBeX64SwCsReadsOkP(rmask: unknown, csCopyM: unknown): unknown {
  return (
    (al_bool(((rmask & 8n) === 0n)) || al_bool(csCopyM.has(3n))) &&
    (
      (al_bool(((rmask & 4096n) === 0n)) || al_bool(csCopyM.has(12n))) &&
      (
        (al_bool(((rmask & 8192n) === 0n)) || al_bool(csCopyM.has(13n))) &&
        (
          (al_bool(((rmask & 16384n) === 0n)) || al_bool(csCopyM.has(14n))) &&
          (al_bool(((rmask & 32768n) === 0n)) || al_bool(csCopyM.has(15n)))
        )
      )
    )
  );
}

/** Verify no callee-saved GPR read by `rmask` maps via `cs-copy-m` to a source register already overwritten in `written`. */
export function xaBeX64SwCsSrcsUnclobP(rmask: unknown, csCopyM: unknown, written: unknown): unknown {
  return (
    (
      al_bool(((rmask & 8n) === 0n)) ||
      al_bool(((written & al_wrap((1n << ((csCopyM.get(3n) ?? null) & 63n)))) === 0n))
    ) &&
    (
      (
        al_bool(((rmask & 4096n) === 0n)) ||
        al_bool(((written & al_wrap((1n << ((csCopyM.get(12n) ?? null) & 63n)))) === 0n))
      ) &&
      (
        (
          al_bool(((rmask & 8192n) === 0n)) ||
          al_bool(((written & al_wrap((1n << ((csCopyM.get(13n) ?? null) & 63n)))) === 0n))
        ) &&
        (
          (
            al_bool(((rmask & 16384n) === 0n)) ||
            al_bool(((written & al_wrap((1n << ((csCopyM.get(14n) ?? null) & 63n)))) === 0n))
          ) &&
          (
            al_bool(((rmask & 32768n) === 0n)) ||
            al_bool(((written & al_wrap((1n << ((csCopyM.get(15n) ?? null) & 63n)))) === 0n))
          )
        )
      )
    )
  );
}

/**
 * Forward-substitute `cs-copy-m` into a straight-line pure body, checking `forbid-wm` and source clobbers;
 * returns `(list t rewritten-body written-mask)` or `(list nil nil 0)`.
 */
export function xaBeX64SwSubstBody(body: unknown, csCopyM: unknown, written: unknown, forbidWm: unknown, allowGsiP: unknown, acc: unknown): unknown {
  if ((body === null)) {
    return [true, reverse(acc), written];
  } else {
    const ins = head(body);
    const pi = xaBeX64SwPureInfo(ins, allowGsiP);
    if ((pi === null)) {
      return [null, null, 0n];
    } else {
      const rm = head(pi);
      const wm = tail(pi);
      if (((!((rm & 48n) === 0n)) ||
        (!((wm & forbidWm) === 0n)) ||
        (!(al_truthy(xaBeX64SwCsReadsOkP(rm, csCopyM)))) ||
        (!(al_truthy(xaBeX64SwCsSrcsUnclobP(rm, csCopyM, written)))))) {
        return [null, null, 0n];
      } else {
        const rw = ((al_len(csCopyM) === 0n) ? ins : xaBeX64RcsSubstIns(ins, csCopyM));
        if (al_eq(rw, sym("drop"))) {
          return xaBeX64SwSubstBody(tail(body), csCopyM, written, forbidWm, allowGsiP, acc);
        } else {
          return xaBeX64SwSubstBody(tail(body), csCopyM, (written | wm), forbidWm, allowGsiP, cons(rw, acc));
        }
      }
    }
  }
}

/** Index the first occurrence of each local label for split-exit checks. IR tails are shared, not copied. */
// local
function xaBeX64SwLocalTails(xs: unknown, m: unknown): unknown {
  if ((xs === null)) {
    return m;
  } else {
    const ins = head(xs);
    if (((head(ins) === 0n) && al_truthy(xaBeX64PeepLocalLblP(nth(1n, ins))))) {
      const lbl = nth(1n, ins);
      return xaBeX64SwLocalTails(tail(xs), (m.has(lbl) ? m : mapPut(m, lbl, tail(xs))));
    } else {
      return xaBeX64SwLocalTails(tail(xs), m);
    }
  }
}

/**
 * Split a framed function IR into `(list pre-pro pro-rev rest spill-reg-mask)` for early-exit shrink-wrapping,
 * absorbing up to 2 initial entry-param spills `(3 5 off caller-reg)` right after the prologue; returns nil on mismatch.
 */
export function xaBeX64SwSplitPro(xs: unknown, phase: unknown, preAcc: unknown, proAcc: unknown, nsp: unknown, spillM: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    switch (phase) {
      case 0n:
      {
        if (((op === 0n) ||
          al_equal(ins, [70n, 11n, 504n]) ||
          al_equal(ins, [22n, 4n, 11n]) ||
          al_equal(ins, [5n, "be", "rt_sb_stack_err"]))) {
          return xaBeX64SwSplitPro(tail(xs), 0n, cons(ins, preAcc), proAcc, nsp, spillM);
        } else if (al_equal(ins, [18n, 5n])) {
          return xaBeX64SwSplitPro(tail(xs), 1n, preAcc, cons(ins, proAcc), nsp, spillM);
        } else {
          return null;
        }
      }
      case 1n:
      {
        if (al_equal(ins, [1n, 5n, 4n])) {
          return xaBeX64SwSplitPro(tail(xs), 2n, preAcc, cons(ins, proAcc), nsp, spillM);
        } else {
          return null;
        }
      }
      case 2n:
      {
        if (((op === 20n) && numberp(nth(1n, ins)))) {
          return xaBeX64SwSplitPro(tail(xs), 3n, preAcc, cons(ins, proAcc), nsp, spillM);
        } else {
          return null;
        }
      }
      case 3n:
      {
        if ((((op === 18n) &&
            al_truthy((() => {
              const r = nth(1n, ins);
              return (al_bool((r === 3n)) || (al_bool((r === 14n)) || al_bool((r === 15n))));
            })())) ||
          al_equal(ins, [20n, 7n]))) {
          return xaBeX64SwSplitPro(tail(xs), 3n, preAcc, cons(ins, proAcc), nsp, spillM);
        } else if (((op === 12n) && (nth(1n, ins) === 4n))) {
          return xaBeX64SwSplitPro(tail(xs), 4n, preAcc, cons(ins, proAcc), nsp, spillM);
        } else {
          return xaBeX64SwSplitPro(xs, 4n, preAcc, proAcc, nsp, spillM);
        }
      }
      case 4n:
      {
        if (((op === 3n) &&
          (nth(1n, ins) === 5n) &&
          (nth(2n, ins) < -8n) &&
          al_truthy(xaBeX64SwCsRegP(nth(3n, ins))))) {
          return xaBeX64SwSplitPro(tail(xs), 4n, preAcc, cons(ins, proAcc), nsp, spillM);
        } else if (((op === 142n) && (nth(1n, ins) === 5n) && (nth(2n, ins) < -8n) && al_equal(nth(3n, ins), 7n))) {
          return xaBeX64SwSplitPro(tail(xs), 4n, preAcc, cons(ins, proAcc), nsp, spillM);
        } else {
          return xaBeX64SwSplitPro(xs, 5n, preAcc, proAcc, nsp, spillM);
        }
      }
      case 5n:
      {
        if (((nsp < 2n) &&
          (op === 3n) &&
          (nth(1n, ins) === 5n) &&
          (nth(2n, ins) < -8n) &&
          al_truthy((() => {
            const r = nth(3n, ins);
            return (
              al_bool((r === 0n)) ||
              (
                al_bool((r === 1n)) ||
                (
                  al_bool((r === 2n)) ||
                  (al_bool((r === 6n)) || (al_bool((r === 7n)) || (al_bool((r === 8n)) || al_bool((r === 9n)))))
                )
              )
            );
          })()))) {
          return xaBeX64SwSplitPro(tail(xs), 5n, preAcc, cons(ins, proAcc), al_wrap((nsp + 1n)), (spillM | al_wrap((1n << (nth(3n, ins) & 63n)))));
        } else {
          return [reverse(preAcc), reverse(proAcc), xs, spillM];
        }
      }
      default:
      {
        return null;
      }
    }
  }
}

/** Parse a clean epilogue tail `[0..5 callee restores]; (1 4 5); (19 5); (21) | (7 ext-lbl)`, returning the terminator or nil. */
export function xaBeX64SwParseEpi(xs: unknown, nrest: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (((nrest < 5n) &&
    (head(head(xs)) === 2n) &&
    (nth(2n, head(xs)) === 5n) &&
    (nth(3n, head(xs)) < 0n) &&
    al_truthy(xaBeX64SwCsRegP(nth(1n, head(xs)))))) {
    return xaBeX64SwParseEpi(tail(xs), al_wrap((nrest + 1n)));
  } else if ((al_equal(head(xs), [1n, 4n, 5n]) &&
    pairp(tail(xs)) &&
    al_equal(nth(1n, xs), [19n, 5n]) &&
    pairp(tail(tail(xs))))) {
    const tm = nth(2n, xs);
    const top = head(tm);
    if ((top === 21n)) {
      return tm;
    } else if (((top === 7n) && (!(al_truthy(xaBeX64PeepLocalLblP(nth(1n, tm))))))) {
      return tm;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Parse a clean early-exit block body (0..6 pure ops + clean epilogue), returning `(cons body term)` or nil.
 * When `allow-empty-tail-p` is nil, reject empty-body external tailcalls `(7 ext)` so downstream `xa-peep-opt`
 * never threads `(5 cc L); L: (7 ext)` into a cross-function `jcc` disallowed by `alien-ir-verify`.
 */
export function xaBeX64SwParseExitBody(xs: unknown, k: unknown, acc: unknown, allowEmptyTailP: unknown): unknown {
  const epi = xaBeX64SwParseEpi(xs, 0n);
  if ((!(epi === null))) {
    if (((acc === null) && (head(epi) === 7n) && (!al_truthy(allowEmptyTailP)))) {
      return null;
    } else {
      return cons(reverse(acc), epi);
    }
  } else if (((xs === null) || (k >= 6n))) {
    return null;
  } else {
    const ins = head(xs);
    const rw = xaBeX64SwPureRw(ins, true);
    const dm = xaBeX64RcsDefMask(ins, null);
    if (((rw >= 0n) && ((rw & 48n) === 0n) && ((dm & 61496n) === 0n))) {
      return xaBeX64SwParseExitBody(tail(xs), al_wrap((k + 1n)), cons(ins, acc), allowEmptyTailP);
    } else {
      return null;
    }
  }
}

/**
 * Parse the bounded 1-hop split shape before looking up its continuation. The caller still checks incoming RFLAGS.
 * Returns `(list 'split chk-body cc2 L_framed eb)` or nil.
 */
export function xaBeX64SwParseSplitExit(xs: unknown, k: unknown, acc: unknown, allowEmptyTailP: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((op === 5n) && al_truthy(xaBeX64PeepLocalLblP(nth(2n, ins))))) {
      const eb = xaBeX64SwParseExitBody(tail(xs), 0n, null, allowEmptyTailP);
      if ((eb === null)) {
        return null;
      } else {
        return [sym("split"), reverse(acc), nth(1n, ins), nth(2n, ins), eb];
      }
    } else if ((k >= 3n)) {
      return null;
    } else {
      const pi = xaBeX64SwPureInfo(ins, null);
      if (((!(pi === null)) && ((head(pi) & 48n) === 0n) && ((tail(pi) & 61496n) === 0n))) {
        return xaBeX64SwParseSplitExit(tail(xs), al_wrap((k + 1n)), cons(ins, acc), allowEmptyTailP);
      } else {
        return null;
      }
    }
  }
}

/**
 * Collect candidate local `jcc` target labels reachable in the pure straight-line entry prefix (sinking entry copies
 * `mov cs, caller` into `cs-copy-m`), as a fast O(1) filter before scanning exit blocks.
 */
export function xaBeX64SwPrefixCands(xs: unknown, csCopyM: unknown, forbidWm: unknown, written: unknown, candM: unknown): unknown {
  if ((xs === null)) {
    return candM;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if ((op === 5n)) {
      const tgt = nth(2n, ins);
      if (al_truthy(xaBeX64PeepLocalLblP(tgt))) {
        return xaBeX64SwPrefixCands(tail(xs), csCopyM, forbidWm, written, mapPut(((candM === null) ? new Map() : candM), tgt, true));
      } else {
        return candM;
      }
    } else if (((op === 1n) &&
      al_truthy(xaBeX64SwCsRegP(nth(1n, ins))) &&
      al_truthy(xaBeX64SwCallerSrcP(nth(2n, ins))) &&
      (!(csCopyM.has(nth(1n, ins)))) &&
      ((written & al_wrap((1n << (nth(2n, ins) & 63n)))) === 0n))) {
      return xaBeX64SwPrefixCands(tail(xs), mapPut(csCopyM, nth(1n, ins), nth(2n, ins)), (forbidWm | al_wrap((1n << (nth(2n, ins) & 63n)))), written, candM);
    } else if (((op === 3n) &&
      (nth(1n, ins) === 5n) &&
      (nth(2n, ins) < -8n) &&
      al_truthy(xaBeX64SwCallerSrcP(nth(3n, ins))) &&
      ((written & al_wrap((1n << (nth(3n, ins) & 63n)))) === 0n))) {
      return xaBeX64SwPrefixCands(tail(xs), csCopyM, (forbidWm | al_wrap((1n << (nth(3n, ins) & 63n)))), written, candM);
    } else {
      const pi = xaBeX64SwPureInfo(ins, null);
      if (((!(pi === null)) &&
        ((head(pi) & 48n) === 0n) &&
        ((tail(pi) & forbidWm) === 0n) &&
        al_truthy(xaBeX64SwCsReadsOkP(head(pi), csCopyM)))) {
        return xaBeX64SwPrefixCands(tail(xs), csCopyM, forbidWm, (written | tail(pi)), candM);
      } else {
        return candM;
      }
    }
  }
}

/**
 * True when `xs` is a cold straight-line noreturn trap body ending in `(9 noreturn-rt) (75)` within `k` ops
 * and `r11` is dead on entry (never read before overwritten, so `.Lswp_` stack-guard writes to `r11` are safe).
 */
export function xaBeX64SwTrapBodyP(xs: unknown, k: unknown, r11DefP: unknown): unknown {
  if (((xs === null) || (k < 0n))) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if ((op === 9n)) {
      return (
        al_truthy(xaBeX64GcdNoreturnLblP(nth(1n, ins)))
          ? (pairp(tail(xs)) && al_equal(head(tail(xs)), [75n]))
          : null
      );
    } else if (((op === 0n) ||
      (op === 5n) ||
      (op === 6n) ||
      (op === 7n) ||
      (op === 8n) ||
      (op === 18n) ||
      (op === 19n) ||
      (op === 20n) ||
      (op === 21n) ||
      (op === 53n) ||
      (op === 59n) ||
      (op === 60n))) {
      return null;
    } else if (al_truthy(r11DefP)) {
      return xaBeX64SwTrapBodyP(tail(xs), al_wrap((k - 1n)), true);
    } else if (((((op === 4n) || (op === 15n) || (op === 16n) || (op === 70n)) && (nth(1n, ins) === 11n)) ||
      (((op === 1n) ||
          (op === 2n) ||
          (op === 14n) ||
          (op === 38n) ||
          (op === 135n) ||
          (op === 143n) ||
          (op === 245n) ||
          (op === 261n)) &&
        (nth(1n, ins) === 11n) &&
        (!(nth(2n, ins) === 11n))) ||
      ((op === 163n) && (nth(1n, ins) === 11n) && (nth(2n, ins) === 11n)))) {
      return xaBeX64SwTrapBodyP(tail(xs), al_wrap((k - 1n)), true);
    } else {
      const gm = xaBeX64CcwInsGprMask(ins);
      if (((gm >= 0n) && ((gm & 2048n) === 0n))) {
        return xaBeX64SwTrapBodyP(tail(xs), al_wrap((k - 1n)), null);
      } else {
        return null;
      }
    }
  }
}

/** Collect clean direct, 1-hop split, or cold noreturn trap targets for prefix shrink-wrapping (SysV-only caller). */
export function xaBeX64SwCollectExits(xs: unknown, fullRest: unknown, candM: unknown, allowEmptyTailP: unknown, allowSplitP: unknown, forbidM: unknown, win64P: unknown, tails: unknown, m: unknown): unknown {
  if ((xs === null)) {
    return m;
  } else {
    const ins = head(xs);
    if (((head(ins) === 0n) && candM.has(nth(1n, ins)))) {
      const eb = xaBeX64SwParseExitBody(tail(xs), 0n, null, allowEmptyTailP);
      if ((!(eb === null))) {
        return xaBeX64SwCollectExits(tail(xs), fullRest, candM, allowEmptyTailP, allowSplitP, forbidM, win64P, tails, mapPut(m, nth(1n, ins), cons(sym("direct"), eb)));
      } else {
        const split = (al_truthy(allowSplitP) ? xaBeX64SwParseSplitExit(tail(xs), 0n, null, allowEmptyTailP) : null);
        if ((split === null)) {
          const index = ((tails === null) ? xaBeX64SwLocalTails(fullRest, new Map()) : tails);
          const lcfg = xaBeX64SwParseLeafCfg(nth(1n, ins), index, forbidM, win64P);
          const m1 = ((!(lcfg === null)) ? mapPut(m, nth(1n, ins), lcfg) : ((al_truthy(allowSplitP) &&
            al_truthy(xaBeX64SwTrapBodyP(tail(xs), 16n, null)) &&
            al_truthy(xaBeX64PeepFlagsDeadNextP(tail(xs), null, 16n))) ? mapPut(m, nth(1n, ins), sym("trap")) : m));
          return xaBeX64SwCollectExits(tail(xs), fullRest, candM, allowEmptyTailP, allowSplitP, forbidM, win64P, index, m1);
        } else {
          const index = ((tails === null) ? xaBeX64SwLocalTails(fullRest, new Map()) : tails);
          const target = (index.get(nth(3n, split)) ?? null);
          const m1 = (al_truthy(xaBeX64PeepFlagsDeadNextP(target, null, 16n)) ? mapPut(m, nth(1n, ins), split) : m);
          return xaBeX64SwCollectExits(tail(xs), fullRest, candM, allowEmptyTailP, allowSplitP, forbidM, win64P, index, m1);
        }
      }
    } else {
      return xaBeX64SwCollectExits(tail(xs), fullRest, candM, allowEmptyTailP, allowSplitP, forbidM, win64P, tails, m);
    }
  }
}

/**
 * Build a validated frameless exit stub spec for `spec` under active `cs-copy-m`, `forbid-wm`, `sunk-movs`, and
 * `allow-empty-tail-p` (re-checking emptiness after `'drop` self-move elision so `xa-peephole-o2` never threads a
 * cross-function `jcc` disallowed by `alien-ir-verify`), or nil.
 */
export function xaBeX64SwBuildStub(spec: unknown, csCopyM: unknown, forbidWm: unknown, sunkMovs: unknown, allowEmptyTailP: unknown): unknown {
  if (al_eq(head(spec), sym("leaf-cfg"))) {
    return spec;
  } else if (al_eq(head(spec), sym("direct"))) {
    const eb = tail(spec);
    const term = tail(eb);
    const sb = xaBeX64SwSubstBody(head(eb), csCopyM, 0n, 61496n, true, null);
    if ((al_truthy(nth(0n, sb)) &&
      (al_truthy(allowEmptyTailP) || (!(head(term) === 7n)) || pairp(nth(1n, sb))))) {
      return [sym("direct"), nth(1n, sb), term];
    } else {
      return null;
    }
  } else {
    const chkBody = nth(1n, spec);
    const cc2 = nth(2n, spec);
    const lfrm = nth(3n, spec);
    const eb = nth(4n, spec);
    const term = tail(eb);
    const sb1 = xaBeX64SwSubstBody(chkBody, csCopyM, 0n, forbidWm, null, null);
    if ((!(al_truthy(nth(0n, sb1))))) {
      return null;
    } else {
      const sb2 = xaBeX64SwSubstBody(head(eb), csCopyM, nth(2n, sb1), 61496n, true, null);
      if ((al_truthy(nth(0n, sb2)) &&
        (al_truthy(allowEmptyTailP) || (!(head(term) === 7n)) || pairp(nth(1n, sb2))))) {
        return [sym("split"), nth(1n, sb1), cc2, lfrm, nth(1n, sb2), term, reverse(sunkMovs), csCopyM];
      } else {
        return null;
      }
    }
  }
}

/**
 * Scan the straight-line entry prefix of `rest` for the longest hoistable sequence ending at a validated early-exit
 * `jcc` where RFLAGS is dead before entering the prologue; sinks `mov cs, caller` copies into `sunk-movs`.
 */
export function xaBeX64SwScanPrefix(xs: unknown, cleanExits: unknown, csCopyM: unknown, sunkMovs: unknown, forbidWm: unknown, written: unknown, allowEt: unknown, pfxAcc: unknown, best: unknown): unknown {
  if ((xs === null)) {
    return best;
  } else {
    const ins = head(xs);
    const r1 = tail(xs);
    const op = head(ins);
    if ((op === 5n)) {
      const lex = nth(2n, ins);
      const spec = (cleanExits.has(lex) ? (cleanExits.get(lex) ?? null) : null);
      if (al_eq(spec, sym("trap"))) {
        return xaBeX64SwScanPrefix(r1, cleanExits, csCopyM, sunkMovs, forbidWm, written, allowEt, cons([sym("sw-trap"), nth(1n, ins), lex, reverse(sunkMovs)], pfxAcc), best);
      } else if ((spec === null)) {
        return best;
      } else {
        const built = xaBeX64SwBuildStub(spec, csCopyM, forbidWm, sunkMovs, allowEt);
        if ((built === null)) {
          return best;
        } else {
          const pfx1 = cons([sym("sw-br"), nth(1n, ins), lex, built], pfxAcc);
          const nbest = (al_truthy(xaBeX64PeepFlagsDeadNextP(r1, null, 16n)) ? [pfx1, r1, reverse(sunkMovs)] : best);
          return xaBeX64SwScanPrefix(r1, cleanExits, csCopyM, sunkMovs, forbidWm, written, allowEt, pfx1, nbest);
        }
      }
    } else if (((op === 1n) &&
      al_truthy(xaBeX64SwCsRegP(nth(1n, ins))) &&
      al_truthy(xaBeX64SwCallerSrcP(nth(2n, ins))) &&
      (!(csCopyM.has(nth(1n, ins)))) &&
      ((written & al_wrap((1n << (nth(2n, ins) & 63n)))) === 0n))) {
      return xaBeX64SwScanPrefix(r1, cleanExits, mapPut(csCopyM, nth(1n, ins), nth(2n, ins)), cons(ins, sunkMovs), (forbidWm | al_wrap((1n << (nth(2n, ins) & 63n)))), written, allowEt, pfxAcc, best);
    } else if (((op === 3n) &&
      (nth(1n, ins) === 5n) &&
      (nth(2n, ins) < -8n) &&
      al_truthy(xaBeX64SwCallerSrcP(nth(3n, ins))) &&
      ((written & al_wrap((1n << (nth(3n, ins) & 63n)))) === 0n))) {
      return xaBeX64SwScanPrefix(r1, cleanExits, csCopyM, cons(ins, sunkMovs), (forbidWm | al_wrap((1n << (nth(3n, ins) & 63n)))), written, allowEt, pfxAcc, best);
    } else {
      const pi = xaBeX64SwPureInfo(ins, null);
      if (((!(pi === null)) &&
        ((head(pi) & 48n) === 0n) &&
        ((tail(pi) & forbidWm) === 0n) &&
        al_truthy(xaBeX64SwCsReadsOkP(head(pi), csCopyM)))) {
        const rw = ((al_len(csCopyM) === 0n) ? ins : xaBeX64RcsSubstIns(ins, csCopyM));
        return xaBeX64SwScanPrefix(r1, cleanExits, csCopyM, sunkMovs, forbidWm, (written | tail(pi)), allowEt, (al_eq(rw, sym("drop")) ? pfxAcc : cons(rw, pfxAcc)), best);
      } else {
        return best;
      }
    }
  }
}

/** Map a SysV GPR argument register id (`rdi=7,rsi=6,rdx=2,rcx=1,r8=8,r9=9`) to its 0..5 GPR parameter index, or -1. */
export function xaBeX64SwArgRegIdx(r: unknown): unknown {
  switch (r) {
    case 7n:
    {
      return 0n;
    }
    case 6n:
    {
      return 1n;
    }
    case 2n:
    {
      return 2n;
    }
    case 1n:
    {
      return 3n;
    }
    case 8n:
    {
      return 4n;
    }
    case 9n:
    {
      return 5n;
    }
    default:
    {
      return -1n;
    }
  }
}

/** Build map `gidx -> bool` indicating whether the `gidx`-th GPR parameter of `params` has GC-tagged AIR type `"val"`. */
export function xaBeX64SwValParamMap(params: unknown, gidx: unknown, m: unknown): unknown {
  if ((params === null)) {
    return m;
  } else {
    const pty = xaAirVParamType(head(params));
    const rk = xaAirRaRepKind(xaAirRaNormRep(pty));
    if ((al_eq(rk, sym("fp")) || al_eq(rk, sym("simd")))) {
      return xaBeX64SwValParamMap(tail(params), gidx, m);
    } else {
      return xaBeX64SwValParamMap(tail(params), al_wrap((gidx + 1n)), mapPut(m, gidx, al_equal(al_str(pty), "val")));
    }
  }
}

/**
 * Collect distinct GC-tagged `"val"` incoming argument registers from `cs-map` (returning nil if any value is not
 * a distinct SysV GPR `"val"` parameter).
 */
export function xaBeX64SwSaveArgs(ks: unknown, csMap: unknown, vpM: unknown, seen: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return reverse(acc);
  } else {
    const ar = (csMap.get(head(ks)) ?? null);
    const gi = xaBeX64SwArgRegIdx(ar);
    if (((gi >= 0n) && al_eq((vpM.get(gi) ?? null), true) && (!seen.has(ar)))) {
      return xaBeX64SwSaveArgs(tail(ks), csMap, vpM, mapPut(seen, ar, true), cons(ar, acc));
    } else {
      return null;
    }
  }
}

/** Compute the 16-bit register bitmask for a list of hardware GPR ids. */
export function xaBeX64SwArgsMask(rs: unknown, m: unknown): unknown {
  if ((rs === null)) {
    return m;
  } else {
    return xaBeX64SwArgsMask(tail(rs), (m | al_wrap((1n << (head(rs) & 63n)))));
  }
}

/** Extract the first `push-i N` (`op 20`) header value from prologue `pro`, or -1. */
export function xaBeX64SwProHdr(pro: unknown): unknown {
  if ((pro === null)) {
    return -1n;
  } else if ((head(head(pro)) === 20n)) {
    return nth(1n, head(pro));
  } else {
    return xaBeX64SwProHdr(tail(pro));
  }
}

/** Find label `(0 lbl)` in `xs` starting at index `idx`, returning `(cons idx-after-lbl tail-after-lbl)` or nil. */
export function xaBeX64SwFindLbl(xs: unknown, lbl: unknown, idx: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (((head(head(xs)) === 0n) && al_equal(nth(1n, head(xs)), lbl))) {
    return cons(al_wrap((idx + 1n)), tail(xs));
  } else {
    return xaBeX64SwFindLbl(tail(xs), lbl, al_wrap((idx + 1n)));
  }
}

/** Return true if any call instruction in block `insts` has >1 live destination vregs (actually receiving MV lanes). */
export function xaBeX64BlkHasMvDstP(insts: unknown, i: unknown, n: unknown, useCntM: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = xaAirVInstAt(insts, i);
    if ((al_truthy(xaAirVAnyCallOpP(xaAirInstOp(ins))) &&
      al_truthy((() => {
        const dsts = xaAirInstDsts(ins);
        return al_bool((xaListLen(((useCntM === null) ? dsts : xaBeX64MvLiveDsts(dsts, useCntM))) > 1n));
      })()))) {
      return true;
    } else {
      return xaBeX64BlkHasMvDstP(insts, al_wrap((i + 1n)), n, useCntM);
    }
  }
}

/** Return true if any block in `air-l-fn` has a call with >1 live destination vregs (multi-value receive). */
export function xaBeX64FnHasMvCallLoop(blks: unknown, i: unknown, n: unknown, useCntM: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else if (al_truthy((() => {
    const insts = xaAirBlkInsts(xaAirVBlkAt(blks, i));
    return xaBeX64BlkHasMvDstP(insts, 0n, xaAirVNinsts(insts), useCntM);
  })())) {
    return true;
  } else {
    return xaBeX64FnHasMvCallLoop(blks, al_wrap((i + 1n)), n, useCntM);
  }
}

/** Return true if IR list `xs` reads the `gs:[224]` MV marker (`(70 _ 224)`). */
export function xaBeX64IrReadsMvP(xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (((head(head(xs)) === 70n) && (nth(2n, head(xs)) === 224n))) {
    return true;
  } else {
    return xaBeX64IrReadsMvP(tail(xs));
  }
}

/**
 * True for direct callees safe to outline in a `.Lswm_` mini-frame: either proven single-value via `sv-m`/`rt-sv-p`
 * (excluding `rt_cmp`), or a standard SysV non-`rt_cmp` `mv-user-call-p` callee when `no-mv-rx-p` proves the caller
 * never consumes secondary MV return lanes (`rdx`/`rcx`/`r8`/`gs:[224]`) so `.Lswp_` arg reloads cannot clobber them.
 */
export function xaBeX64SwFcCalleeOkP(tgt: unknown, svM: unknown, noMvRxP: unknown): unknown {
  return (
    (!(al_equal(tgt, "rt_cmp")))
      ? (
        ((!(svM === null)) && svM.has(tgt))
          ? true
          : al_or(xaBeX64PeepRtSvP(tgt), () => (al_truthy(noMvRxP) ? xaBeX64MvUserCallP(tgt) : null))
      )
      : null
  );
}

/**
 * Parse `0..4` setup moves before `(9 callee)`, substituting `cs-map` and rejecting flag-reading ops (`76`/`140`)
 * or cross-move write-before-read hazards; returns `(list setup-rw callee idx-after-call tail-after-call)` or nil.
 */
export function xaBeX64SwFcSetup(xs: unknown, idx: unknown, k: unknown, csMap: unknown, svM: unknown, noMvRxP: unknown, writtenM: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((op === 9n) && al_truthy(xaBeX64SwFcCalleeOkP(nth(1n, ins), svM, noMvRxP)))) {
      return [reverse(acc), nth(1n, ins), al_wrap((idx + 1n)), tail(xs)];
    } else if (((k >= 4n) || (op === 76n) || (op === 140n))) {
      return null;
    } else {
      const pi = xaBeX64SwPureInfo(ins, null);
      if (((!(pi === null)) &&
        ((head(pi) & 48n) === 0n) &&
        ((tail(pi) & 61496n) === 0n) &&
        al_truthy(xaBeX64SwCsReadsOkP(head(pi), csMap)))) {
        const rw = xaBeX64RcsSubstIns(ins, csMap);
        if (al_eq(rw, sym("drop"))) {
          return xaBeX64SwFcSetup(tail(xs), al_wrap((idx + 1n)), al_wrap((k + 1n)), csMap, svM, noMvRxP, writtenM, acc);
        } else {
          const rpi = xaBeX64SwPureInfo(rw, null);
          if (((!(rpi === null)) && ((head(rpi) & writtenM) === 0n))) {
            return xaBeX64SwFcSetup(tail(xs), al_wrap((idx + 1n)), al_wrap((k + 1n)), csMap, svM, noMvRxP, (writtenM | tail(rpi)), cons(rw, acc));
          } else {
            return null;
          }
        }
      } else {
        return null;
      }
    }
  }
}

/**
 * Parse `1..4` post-call check ops (touching no callee-saved/rsp/rbp regs and writing none of `save-args-m`) ending
 * at `(5 cc_ret L_ret)`, returning `(list check-ops cc-ret lret slow-idx tail-after-jcc)` or nil.
 */
export function xaBeX64SwFcCheck(xs: unknown, idx: unknown, k: unknown, saveArgsM: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((op === 5n) &&
      (k > 0n) &&
      al_truthy(xaBeX64PeepLocalLblP(nth(2n, ins))) &&
      al_truthy(xaBeX64PeepFlagsDeadNextP(tail(xs), null, 12n)))) {
      return [reverse(acc), nth(1n, ins), nth(2n, ins), al_wrap((idx + 1n)), tail(xs)];
    } else if ((k >= 4n)) {
      return null;
    } else {
      const pi = xaBeX64SwPureInfo(ins, null);
      if (((!(pi === null)) &&
        (((head(pi) | tail(pi)) & 61496n) === 0n) &&
        ((tail(pi) & saveArgsM) === 0n))) {
        return xaBeX64SwFcCheck(tail(xs), al_wrap((idx + 1n)), al_wrap((k + 1n)), saveArgsM, cons(ins, acc));
      } else {
        return null;
      }
    }
  }
}

/**
 * Detect a 1-call fast-return continuation at `lcont` in `rem`: `setup; call callee; check; jcc L_ret; L_slow`
 * where `L_ret` is a clean return epilogue touching no callee-saved regs. Returns `(list setup callee check cc-ret ret-body slow-idx)` or nil.
 */
export function xaBeX64SwParseFastCall(rem: unknown, lcont: unknown, csMap: unknown, svM: unknown, noMvRxP: unknown, saveArgsM: unknown): unknown {
  const found = xaBeX64SwFindLbl(rem, lcont, 0n);
  if ((found === null)) {
    return null;
  } else {
    const su = xaBeX64SwFcSetup(tail(found), head(found), 0n, csMap, svM, noMvRxP, 0n, null);
    if ((su === null)) {
      return null;
    } else {
      const ck = xaBeX64SwFcCheck(nth(3n, su), nth(2n, su), 0n, saveArgsM, null);
      if ((ck === null)) {
        return null;
      } else {
        const retFound = xaBeX64SwFindLbl(rem, nth(2n, ck), 0n);
        if ((retFound === null)) {
          return null;
        } else {
          const eb = xaBeX64SwParseExitBody(tail(retFound), 0n, null, null);
          if (((!(eb === null)) && (head(tail(eb)) === 21n))) {
            const sb = xaBeX64SwSubstBody(head(eb), new Map(), 0n, 61496n, true, null);
            if (al_truthy(nth(0n, sb))) {
              return [nth(0n, su), nth(1n, su), nth(0n, ck), nth(1n, ck), nth(1n, sb), nth(3n, ck)];
            } else {
              return null;
            }
          } else {
            return null;
          }
        }
      }
    }
  }
}

/** Push each incoming `"val"` argument register in `args` onto the counted mini-frame stack. */
export function xaBeX64SwPushArgs(args: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return acc;
  } else {
    return xaBeX64SwPushArgs(tail(args), cons([18n, head(args)], acc));
  }
}

/** Collect caller-reg bitmask spilled by sunk `(3 5 off caller)` entries in `xs` for mini-frame safety. */
// local
function xaBeX64SwSunkSpillM(xs: unknown, m: unknown): unknown {
  if ((xs === null)) {
    return m;
  } else {
    const x = head(xs);
    return xaBeX64SwSunkSpillM(tail(xs), ((head(x) === 3n) ? (m | al_wrap((1n << (nth(3n, x) & 63n)))) : m));
  }
}

/** Reload each saved argument register in `args` from mini-frame slots `[rbp-16], [rbp-24], ...` on the slow path. */
export function xaBeX64SwReloadArgs(args: unknown, idx: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return acc;
  } else {
    return xaBeX64SwReloadArgs(tail(args), al_wrap((idx + 1n)), cons([2n, head(args), 5n, al_wrap((-16n - al_wrap((8n * idx))))], acc));
  }
}

/** Splice injected `.Lsws_` labels from `inj-m` (`idx -> lbl`) into `xs` starting at instruction index `idx`. */
export function xaBeX64SwInjectLbls(xs: unknown, idx: unknown, injM: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const lbl = (injM.get(idx) ?? null);
    return xaBeX64SwInjectLbls(tail(xs), al_wrap((idx + 1n)), injM, cons(head(xs), ((lbl === null) ? acc : cons([0n, lbl], acc))));
  }
}

/**
 * Check mini-frame eligibility for a `'split` stub's `cs-copy-m`, returning the ordered list of `"val"` argument
 * registers to save in `.Lswm_` or nil when ineligible.
 */
export function xaBeX64SwMiniSaveArgs(csCopyM: unknown, airLFn: unknown, fr: unknown, pro: unknown, spillM: unknown): unknown {
  if (((!(airLFn === null)) &&
    al_truthy(xaBeX64FrCountedP(fr)) &&
    (al_len(csCopyM) > 0n) &&
    (al_len(csCopyM) === xaListLen(xaBeX64FrSavedRoots(fr))))) {
    const vpM = xaBeX64SwValParamMap(xaAirFnParams(airLFn), 0n, new Map());
    const sa = xaBeX64SwSaveArgs(mapKeys(csCopyM), csCopyM, vpM, new Map(), null);
    const ka = ((sa === null) ? 0n : xaListLen(sa));
    const nt = xaBeX64FrNTot(fr);
    const ph = xaBeX64SwProHdr(pro);
    if (((ka > 0n) &&
      ((spillM & (65535n ^ xaBeX64SwArgsMask(sa, 0n))) === 0n) &&
      (((ka === nt) && (ph === nt)) || ((ka < nt) && (ph >= 0n) && (ph < nt))))) {
      return sa;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Drop redundant `(150 224 0)` clears from a mini-frame fast return whose SV callee already zeroed `gs:[224]`. */
// local
function xaBeX64SwDropMvclr(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if (al_equal(head(xs), [150n, 224n, 0n])) {
    return xaBeX64SwDropMvclr(tail(xs), acc);
  } else {
    return xaBeX64SwDropMvclr(tail(xs), cons(head(xs), acc));
  }
}

/**
 * Materialize hoisted prefix `sw-br`/`sw-trap` entries into frameless `.Lsw_` exit stubs and deduplicated `.Lswp_`
 * prologue bridges (outlining eligible single-value 1-call fast-return split continuations into `.Lswm_` mini-frames).
 */
export function xaBeX64SwRewritePfx(xs: unknown, pro: unknown, rem: unknown, airLFn: unknown, fr: unknown, spillM: unknown, svM: unknown, useCntM: unknown, stubLblM: unknown, injM: unknown, cmod: unknown, pfxAcc: unknown, stubsAcc: unknown): unknown {
  if ((xs === null)) {
    return [reverse(pfxAcc), reverse(stubsAcc), injM, cmod];
  } else {
    const ins = head(xs);
    if (al_eq(head(ins), sym("sw-trap"))) {
      const cc = nth(1n, ins);
      const ltrap = nth(2n, ins);
      const smovs = nth(3n, ins);
      const tkey = cons(ltrap, xaListLen(smovs));
      if (stubLblM.has(tkey)) {
        return xaBeX64SwRewritePfx(tail(xs), pro, rem, airLFn, fr, spillM, svM, useCntM, stubLblM, injM, cmod, cons([5n, cc, (stubLblM.get(tkey) ?? null)], pfxAcc), stubsAcc);
      } else {
        const lp = xaCmodLabel(".Lswp_", cmod);
        const plbl = head(lp);
        const cmod1 = tail(lp);
        const st1 = cons([7n, ltrap], xaRevPrepend(smovs, xaRevPrepend(pro, cons([0n, plbl], stubsAcc))));
        return xaBeX64SwRewritePfx(tail(xs), pro, rem, airLFn, fr, spillM, svM, useCntM, mapPut(stubLblM, tkey, plbl), injM, cmod1, cons([5n, cc, plbl], pfxAcc), st1);
      }
    } else if (al_eq(head(ins), sym("sw-br"))) {
      const cc = nth(1n, ins);
      const lex = nth(2n, ins);
      const built = nth(3n, ins);
      if ((al_eq(head(built), sym("direct")) &&
        stubLblM.has(lex) &&
        al_equal(tail((stubLblM.get(lex) ?? null)), built))) {
        return xaBeX64SwRewritePfx(tail(xs), pro, rem, airLFn, fr, spillM, svM, useCntM, stubLblM, injM, cmod, cons([5n, cc, head((stubLblM.get(lex) ?? null))], pfxAcc), stubsAcc);
      } else {
        const lp = xaCmodLabel(".Lsw_", cmod);
        const slbl = head(lp);
        const cmod1 = tail(lp);
        if (al_eq(head(built), sym("leaf-cfg"))) {
          const er = xaBeX64SwEmitLeafCfg(built, slbl, cmod1, stubsAcc);
          return xaBeX64SwRewritePfx(tail(xs), pro, rem, airLFn, fr, spillM, svM, useCntM, stubLblM, injM, tail(er), cons([5n, cc, slbl], pfxAcc), head(er));
        } else if (al_eq(head(built), sym("direct"))) {
          const st1 = cons(nth(2n, built), xaRevPrepend(nth(1n, built), cons([0n, slbl], stubsAcc)));
          return xaBeX64SwRewritePfx(tail(xs), pro, rem, airLFn, fr, spillM, svM, useCntM, mapPut(stubLblM, lex, cons(slbl, built)), injM, cmod1, cons([5n, cc, slbl], pfxAcc), st1);
        } else {
          const csCopyM = nth(7n, built);
          const saveArgs = xaBeX64SwMiniSaveArgs(csCopyM, airLFn, fr, pro, xaBeX64SwSunkSpillM(nth(6n, built), spillM));
          const noMvRxP = (
            pairp(saveArgs)
              ? (
                (!(airLFn === null))
                  ? (
                    al_truthy((() => {
                      const blks = xaAirFnBlocks(airLFn);
                      return al_bool((!(al_truthy(xaBeX64FnHasMvCallLoop(blks, 0n, xaAirVNblks(blks), useCntM)))));
                    })())
                      ? al_bool((!al_truthy(xaBeX64IrReadsMvP(rem))))
                      : null
                  )
                  : null
              )
              : null
          );
          const fc = (
            pairp(saveArgs)
              ? xaBeX64SwParseFastCall(rem, nth(3n, built), csCopyM, svM, noMvRxP, xaBeX64SwArgsMask(saveArgs, 0n))
              : null
          );
          if ((!(fc === null))) {
            const kArgs = xaListLen(saveArgs);
            const lmP = xaCmodLabel(".Lswm_", cmod1);
            const mlbl = head(lmP);
            const lp2 = xaCmodLabel(".Lswp_", tail(lmP));
            const plbl = head(lp2);
            const slowI = nth(5n, fc);
            const hasSi = al_bool(injM.has(slowI));
            const lsP = (
              al_truthy(hasSi)
                ? cons((injM.get(slowI) ?? null), tail(lp2))
                : xaCmodLabel(".Lsws_", tail(lp2))
            );
            const slbl2 = head(lsP);
            const cmod2 = tail(lsP);
            const inj1 = (al_truthy(hasSi) ? injM : mapPut(injM, slowI, slbl2));
            const st1 = cons(
              nth(5n, built),
              xaRevPrepend(
                nth(4n, built),
                cons([5n, nth(2n, built), mlbl], xaRevPrepend(nth(1n, built), cons([0n, slbl], stubsAcc)))
              )
            );
            const a0 = cons([20n, kArgs], cons([1n, 5n, 4n], cons([18n, 5n], cons([0n, mlbl], st1))));
            const a1 = xaBeX64SwPushArgs(saveArgs, a0);
            const a2 = (((kArgs & 1n) === 0n) ? cons([12n, 4n, 8n], a1) : a1);
            const a3 = cons([9n, nth(1n, fc)], xaRevPrepend(nth(0n, fc), a2));
            const a4 = cons([5n, xaBeX64InvertCc(nth(3n, fc)), plbl], xaRevPrepend(nth(2n, fc), a3));
            const fcSvP = al_or(
              xaBeX64PeepRtSvP(nth(1n, fc)),
              () => (al_bool((!(svM === null))) && al_bool(svM.has(nth(1n, fc))))
            );
            const retBody = (al_truthy(fcSvP) ? xaBeX64SwDropMvclr(nth(4n, fc), null) : nth(4n, fc));
            const a5 = cons([21n], cons([19n, 5n], cons([1n, 4n, 5n], xaRevPrepend(retBody, a4))));
            const a6 = xaBeX64SwReloadArgs(saveArgs, 0n, cons([0n, plbl], a5));
            const a7 = cons(
              [7n, slbl2],
              xaRevPrepend(nth(6n, built), xaRevPrepend(pro, cons([19n, 5n], cons([1n, 4n, 5n], a6))))
            );
            return xaBeX64SwRewritePfx(tail(xs), pro, rem, airLFn, fr, spillM, svM, useCntM, stubLblM, inj1, cmod2, cons([5n, cc, slbl], pfxAcc), a7);
          } else {
            const lp2 = xaCmodLabel(".Lswp_", cmod1);
            const plbl = head(lp2);
            const cmod2 = tail(lp2);
            const st1 = cons(
              nth(5n, built),
              xaRevPrepend(
                nth(4n, built),
                cons([5n, nth(2n, built), plbl], xaRevPrepend(nth(1n, built), cons([0n, slbl], stubsAcc)))
              )
            );
            const st2 = cons([7n, nth(3n, built)], xaRevPrepend(nth(6n, built), xaRevPrepend(pro, cons([0n, plbl], st1))));
            return xaBeX64SwRewritePfx(tail(xs), pro, rem, airLFn, fr, spillM, svM, useCntM, stubLblM, injM, cmod2, cons([5n, cc, slbl], pfxAcc), st2);
          }
        }
      }
    } else {
      return xaBeX64SwRewritePfx(tail(xs), pro, rem, airLFn, fr, spillM, svM, useCntM, stubLblM, injM, cmod, cons(ins, pfxAcc), stubsAcc);
    }
  }
}

/**
 * Pure-read entry loop shrink-wrapping (`xa-be-x64-sw-readloop-ret`): clones a small caller-saved read-only entry loop
 * (like `List` `tail-tak`'s `is-shorter-than`) before `pre-pro` + `pro` so early-return calls execute 100% framelessly
 * while preserving the original framed loop for self-tail-recursion.
 */
// local
function xaBeX64SwRlPeelCs(xs: unknown, csM: unknown, sunk: unknown, forbidWm: unknown): unknown {
  if ((xs === null)) {
    return [csM, reverse(sunk), forbidWm, xs];
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((op === 1n) &&
      al_truthy(xaBeX64SwCsRegP(nth(1n, ins))) &&
      al_truthy(xaBeX64SwCallerSrcP(nth(2n, ins))) &&
      (!(csM.has(nth(1n, ins)))) &&
      ((forbidWm & al_wrap((1n << (nth(2n, ins) & 63n)))) === 0n))) {
      return xaBeX64SwRlPeelCs(tail(xs), mapPut(csM, nth(1n, ins), nth(2n, ins)), cons(ins, sunk), (forbidWm | al_wrap((1n << (nth(2n, ins) & 63n)))));
    } else {
      return [csM, reverse(sunk), forbidWm, xs];
    }
  }
}

/**
 * Scan up to `left` pure read-only instructions after `cs-m` copies until `(7 L_ret)` immediately followed by `(0 L_slow)`.
 * Returns `(list body-fwd in-lbls-map ret-lbl slow-lbl tail-from-slow)` or nil.
 */
// local
function xaBeX64SwRlScan(xs: unknown, csM: unknown, forbidWm: unknown, left: unknown, inLbls: unknown, acc: unknown): unknown {
  if (((xs === null) || (left <= 0n))) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((op === 7n) &&
      pairp(tail(xs)) &&
      (head(head(tail(xs))) === 0n) &&
      al_truthy(xaBeX64PeepLocalLblP(nth(1n, ins))) &&
      al_truthy(xaBeX64PeepLocalLblP(nth(1n, head(tail(xs))))))) {
      return [reverse(cons(ins, acc)), inLbls, nth(1n, ins), nth(1n, head(tail(xs))), tail(xs)];
    } else if ((op === 0n)) {
      if ((!(al_truthy(xaBeX64PeepLocalLblP(nth(1n, ins)))))) {
        return null;
      } else {
        return xaBeX64SwRlScan(tail(xs), csM, forbidWm, al_wrap((left - 1n)), mapPut(inLbls, nth(1n, ins), true), cons(ins, acc));
      }
    } else if (((op === 51n) || (op === 5n) || (op === 7n))) {
      if (((!(op === 51n)) &&
        (!(al_truthy(xaBeX64PeepLocalLblP(((op === 5n) ? nth(2n, ins) : nth(1n, ins)))))))) {
        return null;
      } else {
        return xaBeX64SwRlScan(tail(xs), csM, forbidWm, al_wrap((left - 1n)), inLbls, cons(ins, acc));
      }
    } else {
      const pi = xaBeX64SwPureInfo(ins, null);
      if (((!(pi === null)) &&
        ((head(pi) & 48n) === 0n) &&
        ((tail(pi) & forbidWm) === 0n) &&
        al_truthy(xaBeX64SwCsReadsOkP(head(pi), csM)))) {
        const rw = xaBeX64RcsSubstIns(ins, csM);
        return xaBeX64SwRlScan(tail(xs), csM, forbidWm, al_wrap((left - 1n)), inLbls, (al_eq(rw, sym("drop")) ? acc : cons(rw, acc)));
      } else {
        return null;
      }
    }
  }
}

/** Validate branch/jump targets in `body` (every target in `in-lbls`, `ret-lbl`, or `slow-lbl`; at least 1 back-edge). */
// local
function xaBeX64SwRlTgtsOk(xs: unknown, inLbls: unknown, retLbl: unknown, slowLbl: unknown, seenLbls: unknown, hasBack: unknown): unknown {
  if ((xs === null)) {
    return hasBack;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if ((op === 0n)) {
      return xaBeX64SwRlTgtsOk(tail(xs), inLbls, retLbl, slowLbl, mapPut(seenLbls, nth(1n, ins), true), hasBack);
    } else if (((op === 5n) || (op === 7n))) {
      const tgt = ((op === 5n) ? nth(2n, ins) : nth(1n, ins));
      if (inLbls.has(tgt)) {
        return xaBeX64SwRlTgtsOk(tail(xs), inLbls, retLbl, slowLbl, seenLbls, (al_truthy(hasBack) ? hasBack : al_bool(seenLbls.has(tgt))));
      } else if ((al_equal(tgt, retLbl) || al_equal(tgt, slowLbl))) {
        return xaBeX64SwRlTgtsOk(tail(xs), inLbls, retLbl, slowLbl, seenLbls, hasBack);
      } else {
        return null;
      }
    } else {
      return xaBeX64SwRlTgtsOk(tail(xs), inLbls, retLbl, slowLbl, seenLbls, hasBack);
    }
  }
}

/** Allocate fresh `.Lswl_` clone labels for all labels in `ks`. */
// local
function xaBeX64SwRlFreshLbls(ks: unknown, m: unknown, cmod: unknown): unknown {
  if ((ks === null)) {
    return cons(m, cmod);
  } else {
    const lp = xaCmodLabel(".Lswl_", cmod);
    return xaBeX64SwRlFreshLbls(tail(ks), mapPut(m, head(ks), head(lp)), tail(lp));
  }
}

/** Rename labels in cloned loop body (`in-lbls -> lmap`, `ret-lbl -> rlbl`, `slow-lbl -> slbl`). */
// local
function xaBeX64SwRlRen(xs: unknown, lmap: unknown, retLbl: unknown, rlbl: unknown, slowLbl: unknown, slbl: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const op = head(ins);
    const ni = ((op === 0n) ? [0n, (lmap.get(nth(1n, ins)) ?? null)] : ((op === 5n) ? (() => {
      const t0 = nth(2n, ins);
      return [5n, nth(1n, ins), (lmap.has(t0) ? (lmap.get(t0) ?? null) : (al_equal(t0, retLbl) ? rlbl : slbl))];
    })() : ((op === 7n) ? (() => {
      const t0 = nth(1n, ins);
      return [7n, (lmap.has(t0) ? (lmap.get(t0) ?? null) : (al_equal(t0, retLbl) ? rlbl : slbl))];
    })() : ins)));
    return xaBeX64SwRlRen(tail(xs), lmap, retLbl, rlbl, slowLbl, slbl, cons(ni, acc));
  }
}

/** True when `xs` (a cold trap block tail) consists solely of 1..2 0-arg `rt_err_*`/`rt_prim_*` calls ending in `pause` (75). */
// local
function xaBeX64SwColdErrTrapP(xs: unknown, calls: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((op === 75n) && (calls >= 1n))) {
      return true;
    } else if (((op === 9n) &&
      (calls < 2n) &&
      stringp(nth(1n, ins)) &&
      (!(al_equal(nth(1n, ins), "rt_err_i64_msg"))) &&
      (al_truthy(stringEqAt(nth(1n, ins), 0n, "rt_err_")) ||
        al_truthy(stringEqAt(nth(1n, ins), 0n, "rt_prim_"))))) {
      return xaBeX64SwColdErrTrapP(tail(xs), al_wrap((calls + 1n)));
    } else {
      return null;
    }
  }
}

/**
 * Pure-read entry loop shrink-wrapping: keeps `pre-pro` (entry labels + `%gs:0x1f8` stack guard) strictly BEFORE
 * the cloned frameless loop so stack checks always execute before any load, while hoisting `pro` (frame setup +
 * callee-saved spills) off early-returning leaf calls.
 */
// local
function xaBeX64SwReadloopRet(ir: unknown, prePro: unknown, pro: unknown, rest: unknown, fr: unknown, spillM: unknown, cmod: unknown): unknown {
  if (((cmod === null) || al_truthy(xaTgtWin64AbiP(xaCmodTargetDesc(cmod))))) {
    return cons(ir, cmod);
  } else {
    const forbid0 = (61496n | spillM);
    const pr = xaBeX64SwRlPeelCs(rest, new Map(), null, forbid0);
    const csM = nth(0n, pr);
    const sunk = nth(1n, pr);
    const forbid1 = nth(2n, pr);
    const afterCs = nth(3n, pr);
    if ((al_len(csM) === 0n)) {
      return cons(ir, cmod);
    } else {
      const sc = xaBeX64SwRlScan(afterCs, csM, forbid1, 24n, new Map(), null);
      if ((sc === null)) {
        return cons(ir, cmod);
      } else {
        const body = nth(0n, sc);
        const inLbls = nth(1n, sc);
        const retLbl = nth(2n, sc);
        const slowLbl = nth(3n, sc);
        const tailSlow = nth(4n, sc);
        if ((inLbls.has(retLbl) ||
          inLbls.has(slowLbl) ||
          al_equal(retLbl, slowLbl) ||
          (!(al_truthy(xaBeX64SwRlTgtsOk(body, inLbls, retLbl, slowLbl, new Map(), null)))) ||
          (!(al_truthy(xaBeX64PeepFlagsDeadNextP(tail(tailSlow), null, 16n)))))) {
          return cons(ir, cmod);
        } else {
          const candM = mapPut(new Map(), retLbl, true);
          const ex = xaBeX64SwCollectExits(rest, rest, candM, null, null, forbid1, true, null, new Map());
          const spec = (ex.get(retLbl) ?? null);
          const built = (
            ((!(spec === null)) && al_eq(head(spec), sym("direct")))
              ? xaBeX64SwBuildStub(spec, csM, forbid1, sunk, null)
              : null
          );
          if (((built === null) || (!(head(nth(2n, built)) === 21n)))) {
            return cons(ir, cmod);
          } else {
            const fl = xaBeX64SwRlFreshLbls(mapKeys(inLbls), new Map(), cmod);
            const lpr = xaCmodLabel(".Lswr_", tail(fl));
            const rlbl = head(lpr);
            const lps = xaCmodLabel(".Lsws_", tail(lpr));
            const slbl = head(lps);
            const cmod2 = tail(lps);
            const cloned = xaBeX64SwRlRen(body, head(fl), retLbl, rlbl, slowLbl, slbl, null);
            const rstub = cons([0n, rlbl], xaAppendFast(nth(1n, built), [nth(2n, built)]));
            const slowEnt = cons([0n, slbl], xaAppendFast(pro, xaAppendFast(sunk, [[7n, slowLbl]])));
            const ir1 = xaAppendFast(prePro, xaAppendFast(cloned, xaAppendFast(rstub, xaAppendFast(slowEnt, afterCs))));
            return cons(ir1, cmod2);
          }
        }
      }
    }
  }
}

/** Collect branch target labels from `xs` (up to `left` insts) into `m`. */
// local
function xaBeX64SwSrCands(xs: unknown, left: unknown, m: unknown): unknown {
  if (((xs === null) || (left <= 0n))) {
    return m;
  } else {
    const ins = head(xs);
    const op = head(ins);
    return xaBeX64SwSrCands(tail(xs), al_wrap((left - 1n)), (
      ((op === 5n) && al_truthy(xaBeX64PeepLocalLblP(nth(2n, ins))))
        ? mapPut(m, nth(2n, ins), true)
        : m
    ));
  }
}

/**
 * Scan `xs` trying each `(5 cc L_ret)` whose `L_ret` is in `ex` as `'direct`. Cold error-trap branches `(5 cc L_trap)`
 * are allowed ONLY strictly BEFORE any `mov-mr32` store (`not seen-st`), so no observable store precedes any trap.
 */
// local
function xaBeX64SwSrFind(xs: unknown, forbidWm: unknown, ex: unknown, refM: unknown, tails: unknown, seenSt: unknown, left: unknown, acc: unknown): unknown {
  if (((xs === null) || (left <= 0n))) {
    return null;
  } else {
    const ins = head(xs);
    const r1 = tail(xs);
    const op = head(ins);
    if (((op === 0n) && al_truthy(xaBeX64PeepLocalLblP(nth(1n, ins))) && (!(refM.has(nth(1n, ins)))))) {
      return xaBeX64SwSrFind(r1, forbidWm, ex, refM, tails, seenSt, al_wrap((left - 1n)), acc);
    } else if ((op === 5n)) {
      const tgt = nth(2n, ins);
      const sp = (ex.get(tgt) ?? null);
      if ((pairp(sp) &&
        al_eq(head(sp), sym("direct")) &&
        al_truthy(xaBeX64PeepFlagsDeadNextP(r1, null, 16n)))) {
        return [reverse(acc), nth(1n, ins), tgt, sp, r1];
      } else if (((!al_truthy(seenSt)) &&
        al_truthy(xaBeX64PeepLocalLblP(tgt)) &&
        tails.has(tgt) &&
        al_truthy(xaBeX64SwColdErrTrapP((tails.get(tgt) ?? null), 0n)))) {
        return xaBeX64SwSrFind(r1, forbidWm, ex, refM, tails, seenSt, al_wrap((left - 1n)), cons([sym("sw-tr"), nth(1n, ins), tgt], acc));
      } else {
        return null;
      }
    } else if (((op === 136n) &&
      (!(nth(1n, ins) === 4n)) &&
      (!(nth(1n, ins) === 5n)) &&
      ((al_wrap((1n << (nth(1n, ins) & 63n))) & 61496n) === 0n) &&
      ((al_wrap((1n << (nth(3n, ins) & 63n))) & 61496n) === 0n))) {
      return xaBeX64SwSrFind(r1, forbidWm, ex, refM, tails, true, al_wrap((left - 1n)), cons(ins, acc));
    } else {
      const pi = xaBeX64SwPureInfo(ins, null);
      if (((!(pi === null)) && ((head(pi) & 61496n) === 0n) && ((tail(pi) & forbidWm) === 0n))) {
        return xaBeX64SwSrFind(r1, forbidWm, ex, refM, tails, seenSt, al_wrap((left - 1n)), cons(ins, acc));
      } else {
        return null;
      }
    }
  }
}

/** Rewrite `'sw-tr` cold error-trap branches in hoisted prefix to fresh `.Lswt_` stubs running `pro + (7 L_trap)`. */
// local
function xaBeX64SwSrRwTraps(xs: unknown, pro: unknown, cmod: unknown, pfxAcc: unknown, stAcc: unknown): unknown {
  if ((xs === null)) {
    return [reverse(pfxAcc), stAcc, cmod];
  } else {
    const ins = head(xs);
    if (al_eq(head(ins), sym("sw-tr"))) {
      const lp = xaCmodLabel(".Lswt_", cmod);
      const tlbl = head(lp);
      const cmod1 = tail(lp);
      const stub = cons([0n, tlbl], xaAppendFast(pro, [[7n, nth(2n, ins)]]));
      return xaBeX64SwSrRwTraps(tail(xs), pro, cmod1, cons([5n, nth(1n, ins), tlbl], pfxAcc), xaAppendFast(stAcc, stub));
    } else {
      return xaBeX64SwSrRwTraps(tail(xs), pro, cmod, cons(ins, pfxAcc), stAcc);
    }
  }
}

/**
 * Store-prefix early-return shrink-wrapping: keeps `pre-pro` (entry labels + `%gs:0x1f8` stack guard) strictly BEFORE
 * `pfx` so no memory access or store ever executes ahead of stack checking, and allows no trap after a store.
 */
// local
function xaBeX64SwStoreRet(ir: unknown, prePro: unknown, pro: unknown, rest: unknown, fr: unknown, spillM: unknown, cmod: unknown): unknown {
  if (((cmod === null) || al_truthy(xaTgtWin64AbiP(xaCmodTargetDesc(cmod))))) {
    return cons(ir, cmod);
  } else {
    const forbid = (61496n | spillM);
    const cands = xaBeX64SwSrCands(rest, 16n, new Map());
    if ((al_len(cands) === 0n)) {
      return cons(ir, cmod);
    } else {
      const refM = xaBeX64CollectRefLbls(rest, new Map());
      const tails = xaBeX64SwLocalTails(rest, new Map());
      const ex = xaBeX64SwCollectExits(rest, rest, cands, null, null, forbid, true, null, new Map());
      const hit = xaBeX64SwSrFind(rest, forbid, ex, refM, tails, null, 16n, null);
      if ((hit === null)) {
        return cons(ir, cmod);
      } else {
        const built = xaBeX64SwBuildStub(nth(3n, hit), new Map(), forbid, null, null);
        if (((built === null) || (!(head(nth(2n, built)) === 21n)))) {
          return cons(ir, cmod);
        } else {
          const rw = xaBeX64SwSrRwTraps(nth(0n, hit), pro, cmod, null, null);
          const lps = xaCmodLabel(".Lsws_", nth(2n, rw));
          const slbl = head(lps);
          const cmod2 = tail(lps);
          const invCc = xaBeX64InvertCc(nth(1n, hit));
          const rfall = xaAppendFast(nth(1n, built), [nth(2n, built)]);
          const pfx = xaAppendFast(nth(0n, rw), cons([5n, invCc, slbl], rfall));
          const tail_2 = cons([0n, slbl], xaAppendFast(pro, xaAppendFast(nth(4n, hit), nth(1n, rw))));
          const ir1 = xaAppendFast(prePro, xaAppendFast(pfx, tail_2));
          return cons(ir1, cmod2);
        }
      }
    }
  }
}

/** Fallback shrink-wrap: try fallthrough early-return, then store-prefix early-return, then pure-read entry loop shrink-wrapping. */
// local
function xaBeX64SwFallback(ir: unknown, prePro: unknown, pro: unknown, rest: unknown, fr: unknown, spillM: unknown, cmod: unknown): unknown {
  const r1 = xaBeX64SwFallthroughRet(ir, prePro, pro, rest, fr, spillM, cmod);
  if ((!(al_eq(head(r1), ir)))) {
    return r1;
  } else {
    const r2 = xaBeX64SwStoreRet(ir, prePro, pro, rest, fr, spillM, cmod);
    if ((!(al_eq(head(r2), ir)))) {
      return r2;
    } else {
      return xaBeX64SwReadloopRet(ir, prePro, pro, rest, fr, spillM, cmod);
    }
  }
}

/** Rotation pin: `(t t t t t)` for header-loaded slot kept, exit-only store sunk, and `mov`/`lea rbp` escapes fail closed. */
export function xaBeX64LrSelftest(): unknown {
  const a = [
    [18n, 5n],
    [1n, 5n, 4n],
    [20n, 0n],
    [12n, 4n, 32n],
    [3n, 5n, -24n, 7n],
    [4n, 6n, 10n],
    [4n, 0n, 0n],
    [0n, 1n],
    [2n, 2n, 5n, -24n],
    [11n, 2n, 1n],
    [3n, 5n, -24n, 2n],
    [22n, 2n, 6n],
    [5n, "ge", 2n],
    [11n, 0n, 1n],
    [7n, 1n],
    [0n, 2n],
    [1n, 4n, 5n],
    [19n, 5n],
    [21n]
  ];
  const b = [
    [18n, 5n],
    [1n, 5n, 4n],
    [20n, 0n],
    [12n, 4n, 32n],
    [4n, 6n, 10n],
    [4n, 0n, 0n],
    [0n, 1n],
    [1n, 2n, 7n],
    [11n, 2n, 1n],
    [3n, 5n, -24n, 2n],
    [22n, 2n, 6n],
    [5n, "ge", 2n],
    [11n, 0n, 1n],
    [11n, 7n, 1n],
    [7n, 1n],
    [0n, 2n],
    [2n, 0n, 5n, -24n],
    [1n, 4n, 5n],
    [19n, 5n],
    [21n]
  ];
  const c = [
    [18n, 5n],
    [1n, 5n, 4n],
    [20n, 0n],
    [12n, 4n, 32n],
    [1n, 10n, 5n],
    [4n, 6n, 10n],
    [4n, 0n, 0n],
    [0n, 1n],
    [3n, 5n, -24n, 7n],
    [22n, 7n, 6n],
    [5n, "ge", 2n],
    [2n, 8n, 10n, -24n],
    [23n, 0n, 8n],
    [11n, 7n, 1n],
    [7n, 1n],
    [0n, 2n],
    [1n, 4n, 5n],
    [19n, 5n],
    [21n]
  ];
  const d = [
    [18n, 5n],
    [1n, 5n, 4n],
    [20n, 0n],
    [12n, 4n, 32n],
    [14n, 10n, 5n, -8n],
    [4n, 6n, 10n],
    [4n, 0n, 0n],
    [0n, 1n],
    [3n, 5n, -24n, 7n],
    [22n, 7n, 6n],
    [5n, "ge", 2n],
    [2n, 8n, 10n, -16n],
    [23n, 0n, 8n],
    [11n, 7n, 1n],
    [7n, 1n],
    [0n, 2n],
    [1n, 4n, 5n],
    [19n, 5n],
    [21n]
  ];
  const ra = xaBeX64LivenessOptR3(a, xaBeX64CollectRefLbls(a, new Map()), null, null, -1000000000n, null);
  const rb = xaBeX64LivenessOptR3(b, xaBeX64CollectRefLbls(b, new Map()), null, null, -1000000000n, null);
  const rc = xaBeX64LivenessOptR3(c, xaBeX64CollectRefLbls(c, new Map()), null, null, -1000000000n, null);
  const rd = xaBeX64LivenessOptR3(d, xaBeX64CollectRefLbls(d, new Map()), null, null, -1000000000n, null);
  return [
    al_bool((member([0n, ".Llrx_1"], ra) === null)),
    al_bool((!(member([5n, "l", ".Llrb_1"], member([3n, 5n, -24n, 2n], tail(member([3n, 5n, -24n, 2n], ra)))) === null))),
    al_equal(head(tail(member([0n, ".Llrx_1"], rb))), [3n, 5n, -24n, 2n]),
    al_bool((member([0n, ".Llrx_1"], rc) === null)),
    al_bool((member([0n, ".Llrx_1"], rd) === null))
  ];
}

/**
 * Early-exit prologue shrink-wrapping with optional single-value 1-call fast-return mini-frame outlining: hoist
 * straight-line pure entry checks and direct or 1-hop split early-exit branches above `push rbp`, outlining eligible
 * single-value 1-call fast-return continuations with a minimal zero-callee-save counted GC frame.
 */
export function xaBeX64ShrinkWrapEx(ir: unknown, airLFn: unknown, fr: unknown, fnLbl: unknown, noguardP: unknown, svM: unknown, useCntM: unknown, cmod: unknown): unknown {
  return xaBeX64Avx2VecWrap(
    (
      ((ir === null) ||
        al_truthy(xaBeX64FrFramelessP(fr)) ||
        (!(xaBeX64FrProfFid(fr) === null)) ||
        (xaBeX64FrAllocaBase(fr) < 0n) ||
        al_truthy(xaCmodSandboxP(cmod)))
        ? cons(ir, cmod)
        : (() => {
          const sp = xaBeX64SwSplitPro(ir, 0n, null, null, 0n, 0n);
          if ((sp === null)) {
            return cons(ir, cmod);
          } else {
            const prePro = nth(0n, sp);
            const pro = nth(1n, sp);
            const rest = nth(2n, sp);
            const spillM = nth(3n, sp);
            const forbidWm = (61496n | spillM);
            const candM = xaBeX64SwPrefixCands(rest, new Map(), forbidWm, 0n, null);
            if (((candM === null) || ((!(cmod === null)) && al_truthy(xaTgtWin64AbiP(xaCmodTargetDesc(cmod)))))) {
              return xaBeX64SwFallback(ir, prePro, pro, rest, fr, spillM, cmod);
            } else {
              const allowEt = (
                al_truthy(noguardP)
                  ? (
                    stringp(fnLbl) &&
                    (
                      al_bool((al_len(fnLbl) >= 3n)) &&
                      (
                        al_bool((al_at(fnLbl, 0n) === 114n)) &&
                        (al_bool((al_at(fnLbl, 1n) === 116n)) && al_bool((al_at(fnLbl, 2n) === 95n)))
                      )
                    )
                  )
                  : null
              );
              const allowSplit = al_bool((xaListLen(pro) <= 16n));
              const cleanExits = xaBeX64SwCollectExits(rest, rest, candM, allowEt, allowSplit, forbidWm, null, null, new Map());
              if ((al_len(cleanExits) === 0n)) {
                return xaBeX64SwFallback(ir, prePro, pro, rest, fr, spillM, cmod);
              } else {
                const cut = xaBeX64SwScanPrefix(rest, cleanExits, new Map(), null, forbidWm, 0n, allowEt, null, null);
                if ((cut === null)) {
                  return xaBeX64SwFallback(ir, prePro, pro, rest, fr, spillM, cmod);
                } else {
                  const rem = nth(1n, cut);
                  const sunkMovs = nth(2n, cut);
                  const rw = xaBeX64SwRewritePfx(reverse(nth(0n, cut)), pro, rem, airLFn, fr, spillM, svM, useCntM, new Map(), new Map(), cmod, null, null);
                  const pfxRw = nth(0n, rw);
                  const stubs = nth(1n, rw);
                  const injM = nth(2n, rw);
                  const cmod1 = nth(3n, rw);
                  const rem1 = ((al_len(injM) === 0n) ? rem : xaBeX64SwInjectLbls(rem, 0n, injM, null));
                  const bodyTail = ((stubs === null) ? rem1 : xaAppendFast(rem1, stubs));
                  const proTail = ((sunkMovs === null) ? bodyTail : xaAppendFast(sunkMovs, bodyTail));
                  const ir1 = xaAppendFast(prePro, xaAppendFast(pfxRw, xaAppendFast(pro, proTail)));
                  return cons(ir1, cmod1);
                }
              }
            }
          }
        })()
    ),
    airLFn,
    fr
  );
}

/** Backwards-compatible 5-argument entry point for early-exit prologue shrink-wrapping. */
export function xaBeX64ShrinkWrap(ir: unknown, fr: unknown, fnLbl: unknown, noguardP: unknown, cmod: unknown): unknown {
  return xaBeX64ShrinkWrapEx(ir, null, fr, fnLbl, noguardP, null, null, cmod);
}

/**
 * Collect the label set of the maximal trailing all-cold suffix of `ord` (non-entry `(attrs cold)` blocks only;
 * excludes `bjoin-m` boolean-join blocks so hot paths like `numberp` fixnum joins stay frameless under `cold-call-wrap`).
 */
export function xaBeX64ColdLblSet(ord: unknown, blks: unknown, bjoinM: unknown, blkLblMap: unknown, m: unknown): unknown {
  if ((ord === null)) {
    return m;
  } else {
    const bid = head(ord);
    const blk = xaAirVBlkAt(blks, bid);
    const coldP = (
      (!(bid === 0n))
        ? (pairp(xaAirBlkAttrs(blk)) ? xaAirVHasAttrP(xaAirBlkAttrs(blk), "cold") : null)
        : null
    );
    return xaBeX64ColdLblSet(tail(ord), blks, bjoinM, blkLblMap, (
      al_truthy(coldP)
        ? mapPut(((m === null) ? new Map() : m), xaBeX64BlockLabel(blkLblMap, bid), true)
        : null
    ));
  }
}

/**
 * Collect local labels whose entire block is a bare external tailcall `(0 L) (7 ext)` (which `xa-peephole-o2` would
 * otherwise thread from `(5 cc L)` into an illegal cross-function `jcc`).
 */
export function xaBeX64ExtTailLbls(xs: unknown, m: unknown): unknown {
  if (((xs === null) || (tail(xs) === null))) {
    return m;
  } else {
    const i0 = head(xs);
    const i1 = head(tail(xs));
    if (((head(i0) === 0n) &&
      al_truthy(xaBeX64PeepLocalLblP(nth(1n, i0))) &&
      (head(i1) === 7n) &&
      (!(al_truthy(xaBeX64PeepLocalLblP(nth(1n, i1))))) &&
      (!(al_equal(nth(1n, i1), "rt_tail_guard"))) &&
      (!(al_equal(nth(1n, i1), "rt_tail_guard_chk"))))) {
      return xaBeX64ExtTailLbls(tail(xs), mapPut(m, nth(1n, i0), nth(1n, i1)));
    } else {
      return xaBeX64ExtTailLbls(tail(xs), m);
    }
  }
}

/** Scan up to `k` straight-line instructions ending in `(21)` (`ret`), returning `(cons body rest)` or nil. */
export function xaBeX64ScanShortRet(xs: unknown, k: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if ((op === 21n)) {
      return cons(reverse(cons(ins, acc)), tail(xs));
    } else if (((k <= 0n) ||
      (op === 0n) ||
      (op === 5n) ||
      (op === 6n) ||
      (op === 7n) ||
      (op === 8n) ||
      (op === 9n) ||
      (op === 59n) ||
      (op === 60n) ||
      (op === 75n) ||
      (op === 186n))) {
      return null;
    } else {
      return xaBeX64ScanShortRet(tail(xs), al_wrap((k - 1n)), cons(ins, acc));
    }
  }
}

/**
 * Rewrite `(5 cc L_tail); <short-ret>` where `L_tail` is a bare external tailcall `(7 ext)` into
 * `(5 inv-cc L_ret); (7 ext); (0 L_ret); <short-ret>` so downstream jump threading never emits cross-function `jcc`.
 */
export function xaBeX64FixExtJccLoop(xs: unknown, tailM: unknown, cmod: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return cons(reverse(acc), cmod);
  } else {
    const ins = head(xs);
    if (((head(ins) === 5n) && tailM.has(nth(2n, ins)))) {
      const sr = xaBeX64ScanShortRet(tail(xs), 6n, null);
      if ((sr === null)) {
        return xaBeX64FixExtJccLoop(tail(xs), tailM, cmod, cons(ins, acc));
      } else {
        const lp = xaCmodLabel(".Lxt_", cmod);
        const rlbl = head(lp);
        const cmod1 = tail(lp);
        const ext = (tailM.get(nth(2n, ins)) ?? null);
        const inv = xaBeX64InvertCc(nth(1n, ins));
        const acc1 = xaRevPrepend(head(sr), cons([0n, rlbl], cons([7n, ext], cons([5n, inv, rlbl], acc))));
        return xaBeX64FixExtJccLoop(tail(sr), tailM, cmod1, acc1);
      }
    } else {
      return xaBeX64FixExtJccLoop(tail(xs), tailM, cmod, cons(ins, acc));
    }
  }
}

/** Collect local labels targeted by a conditional jump `(5/6 cc L)` in `xs` that are in `tail-m`. */
export function xaBeX64ExtJccUsed(xs: unknown, tailM: unknown, m: unknown): unknown {
  if ((xs === null)) {
    return m;
  } else {
    const ins = head(xs);
    return xaBeX64ExtJccUsed(tail(xs), tailM, (
      (((head(ins) === 5n) || (head(ins) === 6n)) && tailM.has(nth(2n, ins)))
        ? mapPut(m, nth(2n, ins), true)
        : m
    ));
  }
}

/**
 * Insert `(163 11 11)` (`xor r11d, r11d`, zero-latency 3B scratch zero) at any remaining bare `(0 L) (7 ext)` block
 * targeted by a `jcc` so downstream `xa-peephole-o2` never threads `jcc L` into an illegal cross-function `jcc ext`.
 */
export function xaBeX64GuardExtTails(xs: unknown, guardM: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    return xaBeX64GuardExtTails(tail(xs), guardM, (
      ((head(ins) === 0n) && guardM.has(nth(1n, ins)))
        ? cons([163n, 11n, 11n], cons(ins, acc))
        : cons(ins, acc)
    ));
  }
}

/** Eliminate `(5 cc L)` branches to empty external-tailcall labels in frameless (or remapper-stripped) functions. */
export function xaBeX64FixExtJcc(ir: unknown, fr: unknown, cmod: unknown, strippedP: unknown): unknown {
  if ((!(al_truthy(strippedP) || al_truthy(xaBeX64FrFramelessP(fr))))) {
    return cons(ir, cmod);
  } else {
    const tm = xaBeX64ExtTailLbls(ir, new Map());
    if ((al_len(tm) === 0n)) {
      return cons(ir, cmod);
    } else {
      const r1 = xaBeX64FixExtJccLoop(ir, tm, cmod, null);
      const ir1 = head(r1);
      const gm = xaBeX64ExtJccUsed(ir1, tm, new Map());
      return cons(((al_len(gm) === 0n) ? ir1 : xaBeX64GuardExtTails(ir1, gm, null)), tail(r1));
    }
  }
}

/** Map SysV GPR parameter count `0..6` to its 16-bit incoming argument register mask (`rdi,rsi,rdx,rcx,r8,r9`). */
export function xaBeX64CcwEntryMask(gcnt: unknown): unknown {
  switch (gcnt) {
    case 0n:
    {
      return 0n;
    }
    case 1n:
    {
      return 128n;
    }
    case 2n:
    {
      return 192n;
    }
    case 3n:
    {
      return 196n;
    }
    case 4n:
    {
      return 198n;
    }
    case 5n:
    {
      return 454n;
    }
    default:
    {
      return 966n;
    }
  }
}

/**
 * True when a cold-suffix block `xs` has zero calls, touches neither `rsp` nor `rbp` (except canonical epilogue
 * ops/cs-restores), and ends with an unconditional transfer before the next label (so it stays frameless in `hot-ir`).
 */
// local
function xaBeX64CcwBlkCallfreeP(xs: unknown, lastOp: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if ((op === 0n)) {
      return (
        al_bool((lastOp === 7n)) ||
        (al_bool((lastOp === 8n)) || (al_bool((lastOp === 21n)) || al_bool((lastOp === 60n))))
      );
    } else if (((op === 21n) ||
      al_equal(ins, [1n, 4n, 5n]) ||
      al_equal(ins, [19n, 5n]) ||
      ((op === 2n) &&
        (nth(2n, ins) === 5n) &&
        al_truthy((() => {
          const d = nth(1n, ins);
          return (
            al_bool((d === 3n)) ||
            (
              al_bool((d === 12n)) ||
              (al_bool((d === 13n)) || (al_bool((d === 14n)) || al_bool((d === 15n))))
            )
          );
        })())))) {
      return xaBeX64CcwBlkCallfreeP(tail(xs), op);
    } else {
      const gm = xaBeX64CcwInsGprMask(ins);
      if (((gm >= 0n) && ((gm & 48n) === 0n))) {
        return xaBeX64CcwBlkCallfreeP(tail(xs), op);
      } else {
        return null;
      }
    }
  }
}

/** Split at the first frame-needing cold boundary only if the hot prefix contains no calls and cannot fall through. */
export function xaBeX64CcwSplitColdLoop(xs: unknown, coldM: unknown, seenCold: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    switch (op) {
      case 9n:
      case 59n:
      {
        return null;
      }
      case 0n:
      {
        const sc = (al_truthy(seenCold) ? seenCold : al_bool(coldM.has(nth(1n, ins))));
        if ((al_truthy(sc) && (!(al_truthy(xaBeX64CcwBlkCallfreeP(tail(xs), -1n)))))) {
          return (
            pairp(acc)
              ? (() => {
                switch (head(head(acc))) {
                  case 7n:
                  case 8n:
                  case 21n:
                  case 60n:
                  case 75n:
                  {
                    return cons(reverse(acc), xs);
                  }
                  default:
                  {
                    return null;
                  }
                }
              })()
              : null
          );
        } else {
          return xaBeX64CcwSplitColdLoop(tail(xs), coldM, sc, cons(ins, acc));
        }
      }
      default:
      {
        return xaBeX64CcwSplitColdLoop(tail(xs), coldM, seenCold, cons(ins, acc));
      }
    }
  }
}

/** Backwards-compatible 3-arg wrapper for `xa-be-x64-ccw-split-cold-loop`. */
export function xaBeX64CcwSplitCold(xs: unknown, coldM: unknown, acc: unknown): unknown {
  return xaBeX64CcwSplitColdLoop(xs, coldM, null, acc);
}

/**
 * Split `hot-ir` into `(list pre-pro pro-frame hot-body cs-offs)` where `pro-frame` is strictly the stack frame
 * setup (counted with `n-tot == |cs-offs|` or uncounted with raw saves) and `cs-offs` is `((cs . rbp-off) ...)`.
 */
export function xaBeX64CcwSplitPro(xs: unknown, phase: unknown, preAcc: unknown, proAcc: unknown, nHdr: unknown, csOffs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    switch (phase) {
      case 0n:
      {
        if (((op === 0n) ||
          al_equal(ins, [70n, 11n, 504n]) ||
          al_equal(ins, [22n, 4n, 11n]) ||
          al_equal(ins, [5n, "be", "rt_sb_stack_err"]))) {
          return xaBeX64CcwSplitPro(tail(xs), 0n, cons(ins, preAcc), proAcc, nHdr, csOffs);
        } else if (al_equal(ins, [18n, 5n])) {
          return xaBeX64CcwSplitPro(tail(xs), 1n, preAcc, cons(ins, proAcc), nHdr, csOffs);
        } else {
          return null;
        }
      }
      case 1n:
      {
        if (al_equal(ins, [1n, 5n, 4n])) {
          return xaBeX64CcwSplitPro(tail(xs), 2n, preAcc, cons(ins, proAcc), nHdr, csOffs);
        } else {
          return null;
        }
      }
      case 2n:
      {
        if (((op === 20n) && numberp(nth(1n, ins)) && (nth(1n, ins) >= 0n))) {
          return xaBeX64CcwSplitPro(tail(xs), 3n, preAcc, cons(ins, proAcc), nth(1n, ins), csOffs);
        } else {
          return null;
        }
      }
      case 3n:
      {
        if (((op === 18n) &&
          al_truthy((() => {
            const r = nth(1n, ins);
            return (al_bool((r === 3n)) || (al_bool((r === 14n)) || al_bool((r === 15n))));
          })()))) {
          const off = al_wrap((-16n - al_wrap((8n * xaListLen(csOffs)))));
          return xaBeX64CcwSplitPro(tail(xs), 3n, preAcc, cons(ins, proAcc), nHdr, cons(cons(nth(1n, ins), off), csOffs));
        } else if (al_equal(ins, [20n, 7n])) {
          return null;
        } else if (((op === 12n) && (nth(1n, ins) === 4n))) {
          return xaBeX64CcwSplitPro(tail(xs), 4n, preAcc, cons(ins, proAcc), nHdr, csOffs);
        } else {
          return xaBeX64CcwSplitPro(xs, 4n, preAcc, proAcc, nHdr, csOffs);
        }
      }
      case 4n:
      {
        if (((nHdr === 0n) &&
          (op === 3n) &&
          (nth(1n, ins) === 5n) &&
          (nth(2n, ins) < -8n) &&
          al_truthy((() => {
            const r = nth(3n, ins);
            return (al_bool((r === 3n)) || (al_bool((r === 14n)) || al_bool((r === 15n))));
          })()))) {
          return xaBeX64CcwSplitPro(tail(xs), 4n, preAcc, cons(ins, proAcc), nHdr, cons(cons(nth(3n, ins), nth(2n, ins)), csOffs));
        } else if (((op === 142n) && (nth(1n, ins) === 5n) && (nth(2n, ins) < -8n) && al_equal(nth(3n, ins), 7n))) {
          return null;
        } else {
          const csFwd = reverse(csOffs);
          if (((nHdr === 0n) || (nHdr === xaListLen(csFwd)))) {
            return [reverse(preAcc), reverse(proAcc), xs, csFwd];
          } else {
            return null;
          }
        }
      }
      default:
      {
        return null;
      }
    }
  }
}

/** Prepend `n` nil-slot pushes `(20 7)` onto `acc`. */
// local
function xaBeX64CcwPushNils(n: unknown, acc: unknown): unknown {
  if ((n <= 0n)) {
    return acc;
  } else {
    return xaBeX64CcwPushNils(al_wrap((n - 1n)), cons([20n, 7n], acc));
  }
}

/**
 * Restore a `gcd`-shortened cold prologue `(20 k-cs) ... (12 4 sub)` to full `(20 n-tot) ... (20 7)*extra [(12 4 ns)]`
 * so `.Lhc_` never sets MIR running-count bit 1024 and `.Lch_` merges cleanly back into frameless hot blocks.
 */
// local
function xaBeX64CcwUnrollGcdPro(xs: unknown, nTot: unknown, extra: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if ((op === 20n)) {
      return xaBeX64CcwUnrollGcdPro(tail(xs), nTot, extra, cons([20n, nTot], acc));
    } else if (((op === 12n) && (nth(1n, ins) === 4n) && (tail(xs) === null))) {
      const ns = al_wrap((nth(2n, ins) - al_wrap((8n * extra))));
      if ((ns < 0n)) {
        return null;
      } else {
        const a1 = xaBeX64CcwPushNils(extra, acc);
        return reverse(((ns > 0n) ? cons([12n, 4n, ns], a1) : a1));
      }
    } else {
      return xaBeX64CcwUnrollGcdPro(tail(xs), nTot, extra, cons(ins, acc));
    }
  }
}

/** Collect all label definitions `(0 lbl)` in `xs` into map `m`. */
export function xaBeX64CcwCollectLbls(xs: unknown, m: unknown): unknown {
  if ((xs === null)) {
    return m;
  } else {
    const ins = head(xs);
    return xaBeX64CcwCollectLbls(tail(xs), ((head(ins) === 0n) ? mapPut(m, nth(1n, ins), true) : m));
  }
}

/** Build a lookup map of callee-saved GPR ids present in `cs-offs`. */
export function xaBeX64CcwCsSet(csOffs: unknown, m: unknown): unknown {
  if ((csOffs === null)) {
    return m;
  } else {
    return xaBeX64CcwCsSet(tail(csOffs), mapPut(m, head(head(csOffs)), true));
  }
}

/** Peel leading `(1 cs arg)` entry-parameter copies from `hot-body`, returning `(cons entry-copy-m rest)`. */
export function xaBeX64CcwPeelEntryCopies(xs: unknown, csSet: unknown, copyM: unknown): unknown {
  if ((xs === null)) {
    return cons(copyM, xs);
  } else {
    const ins = head(xs);
    if (((head(ins) === 1n) &&
      csSet.has(nth(1n, ins)) &&
      (!(copyM.has(nth(1n, ins)))) &&
      al_truthy((() => {
        const s = nth(2n, ins);
        return (
          al_bool((s === 0n)) ||
          (
            al_bool((s === 1n)) ||
            (
              al_bool((s === 2n)) ||
              (al_bool((s === 6n)) || (al_bool((s === 7n)) || (al_bool((s === 8n)) || al_bool((s === 9n)))))
            )
          )
        );
      })()))) {
      return xaBeX64CcwPeelEntryCopies(tail(xs), csSet, mapPut(copyM, nth(1n, ins), nth(2n, ins)));
    } else {
      return cons(copyM, xs);
    }
  }
}

/** Verify `cold-ir` contains at least one `call` and no nested frame ops, catch/MV ops, or indirect jumps. */
export function xaBeX64CcwCheckCold(xs: unknown, hasCall: unknown): unknown {
  if ((xs === null)) {
    return hasCall;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if ((op === 9n)) {
      return xaBeX64CcwCheckCold(tail(xs), true);
    } else if (((op === 53n) ||
      (op === 59n) ||
      (op === 60n) ||
      (op === 103n) ||
      (op === 104n) ||
      al_equal(ins, [18n, 5n]) ||
      al_equal(ins, [1n, 5n, 4n]) ||
      ((op === 71n) && ((nth(1n, ins) === 208n) || (nth(1n, ins) === 224n))) ||
      ((op === 70n) && (nth(2n, ins) === 224n)))) {
      return null;
    } else {
      return xaBeX64CcwCheckCold(tail(xs), hasCall);
    }
  }
}

/**
 * Match a canonical epilogue `[restore each (cs . off) in cs-offs]; (1 4 5); (19 5); (21)` at the head of `xs`,
 * returning `(cons t tail-after-ret)` or nil on mismatch (wrapping in a pair so an empty tail `nil` is truthy).
 */
export function xaBeX64CcwMatchEpi(xs: unknown, csOffs: unknown): unknown {
  if (pairp(csOffs)) {
    if ((pairp(xs) && al_equal(head(xs), [2n, head(head(csOffs)), 5n, tail(head(csOffs))]))) {
      return xaBeX64CcwMatchEpi(tail(xs), tail(csOffs));
    } else {
      return null;
    }
  } else if ((pairp(xs) &&
    al_equal(head(xs), [1n, 4n, 5n]) &&
    pairp(tail(xs)) &&
    al_equal(nth(1n, xs), [19n, 5n]) &&
    pairp(tail(tail(xs))) &&
    al_equal(nth(2n, xs), [21n]))) {
    return cons(true, tail(tail(tail(xs))));
  } else {
    return null;
  }
}

/** Return the 16-bit bitmask of GPRs read or written by a non-call, non-frame instruction, or -1 if disallowed. */
export function xaBeX64CcwInsGprMask(ins: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case 0n:
    case 5n:
    case 6n:
    case 7n:
    case 8n:
    case 51n:
    case 191n:
    case 150n:
    {
      return 0n;
    }
    case 4n:
    case 10n:
    case 11n:
    case 12n:
    case 13n:
    case 15n:
    case 16n:
    case 31n:
    case 32n:
    case 33n:
    case 34n:
    case 35n:
    case 36n:
    case 61n:
    case 62n:
    case 70n:
    case 137n:
    case 183n:
    case 138n:
    case 207n:
    case 141n:
    {
      return al_wrap((1n << (nth(1n, ins) & 63n)));
    }
    case 17n:
    case 71n:
    case 79n:
    case 92n:
    case 140n:
    {
      return al_wrap((1n << (nth(2n, ins) & 63n)));
    }
    case 1n:
    case 22n:
    case 23n:
    case 24n:
    case 25n:
    case 26n:
    case 27n:
    case 28n:
    case 263n:
    case 29n:
    case 30n:
    case 37n:
    case 56n:
    case 69n:
    case 77n:
    case 78n:
    case 189n:
    case 139n:
    case 163n:
    {
      return (al_wrap((1n << (nth(1n, ins) & 63n))) | al_wrap((1n << (nth(2n, ins) & 63n))));
    }
    case 2n:
    case 14n:
    case 38n:
    case 135n:
    case 143n:
    case 245n:
    case 261n:
    {
      return (al_wrap((1n << (nth(1n, ins) & 63n))) | al_wrap((1n << (nth(2n, ins) & 63n))));
    }
    case 3n:
    case 39n:
    case 136n:
    case 144n:
    {
      return (al_wrap((1n << (nth(1n, ins) & 63n))) | al_wrap((1n << (nth(3n, ins) & 63n))));
    }
    case 142n:
    {
      return al_wrap((1n << (nth(1n, ins) & 63n)));
    }
    case 76n:
    case 145n:
    {
      return (al_wrap((1n << (nth(2n, ins) & 63n))) | al_wrap((1n << (nth(3n, ins) & 63n))));
    }
    case 40n:
    case 42n:
    case 44n:
    case 187n:
    case 120n:
    case 148n:
    case 246n:
    case 247n:
    {
      return (al_wrap((1n << (nth(1n, ins) & 63n))) | (al_wrap((1n << (nth(2n, ins) & 63n))) | al_wrap((1n << (nth(3n, ins) & 63n)))));
    }
    case 41n:
    case 43n:
    case 45n:
    case 188n:
    case 190n:
    case 248n:
    {
      return (al_wrap((1n << (nth(1n, ins) & 63n))) | (al_wrap((1n << (nth(2n, ins) & 63n))) | al_wrap((1n << (nth(3n, ins) & 63n)))));
    }
    default:
    {
      return -1n;
    }
  }
}

/**
 * Validate `hot-body` (after entry param copies): zero calls, only canonical epilogue `ret` exits, only aligned 8B
 * raw `[rbp-off]` slots below `gc-floor`, and collect `(list used-mask raw-slot-map hc-tgt-map)` or nil on bail.
 */
export function xaBeX64CcwScanHot(xs: unknown, csOffs: unknown, gcFloor: unknown, coldLbls: unknown, hotLbls: unknown, usedM: unknown, rawM: unknown, hcM: unknown): unknown {
  if ((xs === null)) {
    return [usedM, rawM, hcM];
  } else {
    const epiRes = xaBeX64CcwMatchEpi(xs, csOffs);
    if ((!(epiRes === null))) {
      return xaBeX64CcwScanHot(tail(epiRes), csOffs, gcFloor, coldLbls, hotLbls, (usedM | 1n), rawM, hcM);
    } else {
      const ins = head(xs);
      const op = head(ins);
      if (((op === 9n) ||
        (op === 21n) ||
        (op === 59n) ||
        (op === 60n) ||
        (op === 75n) ||
        (op === 186n) ||
        ((op === 71n) && ((nth(1n, ins) === 208n) || (nth(1n, ins) === 224n))) ||
        ((op === 70n) && (nth(2n, ins) === 224n)))) {
        return null;
      } else if (((op === 5n) || (op === 6n))) {
        const tgt = nth(2n, ins);
        if (coldLbls.has(tgt)) {
          return xaBeX64CcwScanHot(tail(xs), csOffs, gcFloor, coldLbls, hotLbls, usedM, rawM, mapPut(hcM, tgt, true));
        } else if (hotLbls.has(tgt)) {
          return xaBeX64CcwScanHot(tail(xs), csOffs, gcFloor, coldLbls, hotLbls, usedM, rawM, hcM);
        } else {
          return null;
        }
      } else if (((op === 7n) || (op === 8n))) {
        const tgt = nth(1n, ins);
        if (coldLbls.has(tgt)) {
          return xaBeX64CcwScanHot(tail(xs), csOffs, gcFloor, coldLbls, hotLbls, usedM, rawM, mapPut(hcM, tgt, true));
        } else if (hotLbls.has(tgt)) {
          return xaBeX64CcwScanHot(tail(xs), csOffs, gcFloor, coldLbls, hotLbls, usedM, rawM, hcM);
        } else {
          return null;
        }
      } else if (((op === 2n) && (nth(2n, ins) === 5n))) {
        const r = nth(1n, ins);
        const off = nth(3n, ins);
        if (((off < gcFloor) && ((off & 7n) === 0n) && (!(r === 4n)) && (!(r === 5n)))) {
          return xaBeX64CcwScanHot(tail(xs), csOffs, gcFloor, coldLbls, hotLbls, (usedM | al_wrap((1n << (r & 63n)))), mapPut(rawM, off, true), hcM);
        } else {
          return null;
        }
      } else if (((op === 3n) && (nth(1n, ins) === 5n))) {
        const off = nth(2n, ins);
        const r = nth(3n, ins);
        if (((off < gcFloor) && ((off & 7n) === 0n) && (!(r === 4n)) && (!(r === 5n)))) {
          return xaBeX64CcwScanHot(tail(xs), csOffs, gcFloor, coldLbls, hotLbls, (usedM | al_wrap((1n << (r & 63n)))), mapPut(rawM, off, true), hcM);
        } else {
          return null;
        }
      } else if (((op === 142n) && (nth(1n, ins) === 5n))) {
        const off = nth(2n, ins);
        if (((off < gcFloor) && ((off & 7n) === 0n))) {
          return xaBeX64CcwScanHot(tail(xs), csOffs, gcFloor, coldLbls, hotLbls, usedM, mapPut(rawM, off, true), hcM);
        } else {
          return null;
        }
      } else {
        const gm = xaBeX64CcwInsGprMask(ins);
        if (((gm < 0n) || (!((gm & 48n) === 0n)))) {
          return null;
        } else {
          return xaBeX64CcwScanHot(tail(xs), csOffs, gcFloor, coldLbls, hotLbls, (usedM | gm), rawM, hcM);
        }
      }
    }
  }
}

/**
 * Assign free caller-saved GPRs to every saved callee-saved register in `cs-offs` (reusing untouched entry-copy
 * argument registers first so entry moves disappear completely); returns `(list cs-remap taken-m)` or nil.
 */
export function xaBeX64CcwAssignCs(csOffs: unknown, entryCopyM: unknown, usedM: unknown, entryArgM: unknown, takenM: unknown, csRemap: unknown): unknown {
  if ((csOffs === null)) {
    return [csRemap, takenM];
  } else {
    const cs = head(head(csOffs));
    const pref = (entryCopyM.get(cs) ?? null);
    const prefOk = (
      al_bool((!(pref === null))) &&
      al_bool((((usedM | takenM) & al_wrap((1n << (pref & 63n)))) === 0n))
    );
    const pick = (
      al_truthy(prefOk)
        ? pref
        : xaBeX64LvPickFreeSc(-1n, (usedM | (entryArgM | takenM)), [10n, 8n, 9n, 7n, 6n, 2n, 1n])
    );
    if ((pick < 0n)) {
      return null;
    } else {
      return xaBeX64CcwAssignCs(tail(csOffs), entryCopyM, usedM, entryArgM, (takenM | al_wrap((1n << (pick & 63n)))), mapPut(csRemap, cs, pick));
    }
  }
}

/** Assign free caller-saved GPRs to every raw `[rbp-off]` slot in `raw-offs`; returns `raw-remap` (`off -> reg`) or nil. */
export function xaBeX64CcwAssignRaw(rawOffs: unknown, usedM: unknown, entryArgM: unknown, takenM: unknown, rawRemap: unknown): unknown {
  if ((rawOffs === null)) {
    return rawRemap;
  } else {
    const off = head(rawOffs);
    const pick = xaBeX64LvPickFreeSc(-1n, (usedM | (entryArgM | takenM)), [8n, 9n, 10n, 7n, 6n, 2n, 1n]);
    if ((pick < 0n)) {
      return null;
    } else {
      return xaBeX64CcwAssignRaw(tail(rawOffs), usedM, entryArgM, (takenM | al_wrap((1n << (pick & 63n)))), mapPut(rawRemap, off, pick));
    }
  }
}

/** Check that every cold target in `hc-m` is flags-dead on entry (safe after `pro-frame`'s `sub rsp`). */
export function xaBeX64CcwColdFdeadOkP(xs: unknown, hcM: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if (((head(head(xs)) === 0n) && hcM.has(nth(1n, head(xs))))) {
    return (
      al_truthy(xaBeX64PeepFlagsDeadNextP(tail(xs), null, 12n))
        ? xaBeX64CcwColdFdeadOkP(tail(xs), hcM)
        : null
    );
  } else {
    return xaBeX64CcwColdFdeadOkP(tail(xs), hcM);
  }
}

/** Allocate `.Lhc_` hot-to-cold bridge labels for every target label in `tgts`. */
export function xaBeX64CcwAllocHc(tgts: unknown, m: unknown, cmod: unknown): unknown {
  if ((tgts === null)) {
    return cons(m, cmod);
  } else {
    const lp = xaCmodLabel(".Lhc_", cmod);
    return xaBeX64CcwAllocHc(tail(tgts), mapPut(m, head(tgts), head(lp)), tail(lp));
  }
}

/**
 * Return true when `r11` (bit 2048) is provably dead on entry to `xs` (checked conservatively via straight-line
 * kills/exits and `lv-in` at branch/label targets).
 */
export function xaBeX64CcwR11DeadP(xs: unknown, lvL2b: unknown, lvIn: unknown, fuel: unknown): unknown {
  if (((fuel <= 0n) || (xs === null))) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if ((op === 21n)) {
      return true;
    } else if (((op === 0n) || (op === 7n) || (op === 8n))) {
      const bid = (lvL2b.get(nth(1n, ins)) ?? null);
      return (al_bool((!(bid === null))) && al_bool(((xaBeX64LvGet(lvIn, bid) & 2048n) === 0n)));
    } else if (((op === 5n) || (op === 6n))) {
      const bid = (lvL2b.get(nth(2n, ins)) ?? null);
      return (
        (!(bid === null))
          ? (
            ((xaBeX64LvGet(lvIn, bid) & 2048n) === 0n)
              ? xaBeX64CcwR11DeadP(tail(xs), lvL2b, lvIn, al_wrap((fuel - 1n)))
              : null
          )
          : null
      );
    } else if ((((op === 4n) || (op === 15n) || (op === 16n) || (op === 70n)) && (nth(1n, ins) === 11n))) {
      return true;
    } else if ((((op === 1n) ||
        (op === 2n) ||
        (op === 14n) ||
        (op === 38n) ||
        (op === 135n) ||
        (op === 143n) ||
        (op === 245n) ||
        (op === 261n)) &&
      (nth(1n, ins) === 11n) &&
      (!(nth(2n, ins) === 11n)))) {
      return true;
    } else if (((op === 163n) && (nth(1n, ins) === 11n) && (nth(2n, ins) === 11n))) {
      return true;
    } else {
      const gm = xaBeX64CcwInsGprMask(ins);
      if (((gm >= 0n) && ((gm & 2048n) === 0n))) {
        return xaBeX64CcwR11DeadP(tail(xs), lvL2b, lvIn, al_wrap((fuel - 1n)));
      } else {
        return null;
      }
    }
  }
}

/** Compute the union of `lv-in` register bitmasks across all cold entry labels in `tgts` (65535 if any is missing). */
export function xaBeX64CcwColdLiveU(tgts: unknown, lvL2b: unknown, lvIn: unknown, acc: unknown): unknown {
  if ((tgts === null)) {
    return acc;
  } else {
    const bid = (lvL2b.get(head(tgts)) ?? null);
    if ((bid === null)) {
      return 65535n;
    } else {
      return xaBeX64CcwColdLiveU(tail(tgts), lvL2b, lvIn, (acc | xaBeX64LvGet(lvIn, bid)));
    }
  }
}

/** Compute the 16-bit mask of all hot caller-saved registers assigned in map `m`. */
export function xaBeX64CcwValsMask(ks: unknown, m: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    return xaBeX64CcwValsMask(tail(ks), m, (acc | al_wrap((1n << ((m.get(head(ks)) ?? null) & 63n)))));
  }
}

/**
 * Rewrite `hot-body` to run 100% frameless: drop canonical epilogues, remap `cs -> hot[cs]`, promote raw slots to
 * their assigned caller-saved GPRs (folding `(2 11 5 off) (10 11 imm)` into `(10 hot[off] imm)` when `r11` is dead),
 * and redirect cold branches to `.Lhc_` bridges.
 */
export function xaBeX64CcwRwHot(xs: unknown, csOffs: unknown, csRemap: unknown, rawRemap: unknown, hcLblM: unknown, lvL2b: unknown, lvIn: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const epiRes = xaBeX64CcwMatchEpi(xs, csOffs);
    if ((!(epiRes === null))) {
      return xaBeX64CcwRwHot(tail(epiRes), csOffs, csRemap, rawRemap, hcLblM, lvL2b, lvIn, cons([21n], acc));
    } else {
      const ins = head(xs);
      const op = head(ins);
      if ((((op === 5n) || (op === 6n)) && hcLblM.has(nth(2n, ins)))) {
        return xaBeX64CcwRwHot(tail(xs), csOffs, csRemap, rawRemap, hcLblM, lvL2b, lvIn, cons([op, nth(1n, ins), (hcLblM.get(nth(2n, ins)) ?? null)], acc));
      } else if ((((op === 7n) || (op === 8n)) && hcLblM.has(nth(1n, ins)))) {
        return xaBeX64CcwRwHot(tail(xs), csOffs, csRemap, rawRemap, hcLblM, lvL2b, lvIn, cons([op, (hcLblM.get(nth(1n, ins)) ?? null)], acc));
      } else if (((op === 3n) && (nth(1n, ins) === 5n) && rawRemap.has(nth(2n, ins)))) {
        const hr = (rawRemap.get(nth(2n, ins)) ?? null);
        const sr = xaBeX64RcsR(nth(3n, ins), csRemap);
        return xaBeX64CcwRwHot(tail(xs), csOffs, csRemap, rawRemap, hcLblM, lvL2b, lvIn, ((hr === sr) ? acc : cons([1n, hr, sr], acc)));
      } else if (((op === 142n) && (nth(1n, ins) === 5n) && rawRemap.has(nth(2n, ins)))) {
        return xaBeX64CcwRwHot(tail(xs), csOffs, csRemap, rawRemap, hcLblM, lvL2b, lvIn, cons([4n, (rawRemap.get(nth(2n, ins)) ?? null), nth(3n, ins)], acc));
      } else if (((op === 2n) && (nth(2n, ins) === 5n) && rawRemap.has(nth(3n, ins)))) {
        const dr = xaBeX64RcsR(nth(1n, ins), csRemap);
        const hr = (rawRemap.get(nth(3n, ins)) ?? null);
        if (((dr === 11n) &&
          pairp(tail(xs)) &&
          (head(head(tail(xs))) === 10n) &&
          (nth(1n, head(tail(xs))) === 11n) &&
          al_truthy(xaBeX64CcwR11DeadP(tail(tail(xs)), lvL2b, lvIn, 16n)))) {
          return xaBeX64CcwRwHot(tail(tail(xs)), csOffs, csRemap, rawRemap, hcLblM, lvL2b, lvIn, cons([10n, hr, nth(2n, head(tail(xs)))], acc));
        } else {
          return xaBeX64CcwRwHot(tail(xs), csOffs, csRemap, rawRemap, hcLblM, lvL2b, lvIn, ((dr === hr) ? acc : cons([1n, dr, hr], acc)));
        }
      } else {
        const rw = xaBeX64RcsSubstIns(ins, csRemap);
        return xaBeX64CcwRwHot(tail(xs), csOffs, csRemap, rawRemap, hcLblM, lvL2b, lvIn, (al_eq(rw, sym("drop")) ? acc : cons(rw, acc)));
      }
    }
  }
}

/** Compute the 16-bit mask of all callee-saved registers present in `cs-offs`. */
export function xaBeX64CcwCsMask(csOffs: unknown, acc: unknown): unknown {
  if ((csOffs === null)) {
    return acc;
  } else {
    return xaBeX64CcwCsMask(tail(csOffs), (acc | al_wrap((1n << (head(head(csOffs)) & 63n)))));
  }
}

/** Return `(cons must-dm may-dm)` for one instruction masked to `cs-all-m` (conditional or unmodeled ops update may-only). */
export function xaBeX64CcwInsCsDef(ins: unknown, csAllM: unknown): unknown {
  const op = head(ins);
  if (((op === 76n) || (op === 140n) || (op === 145n))) {
    return cons(0n, (al_wrap((1n << (nth(2n, ins) & 63n))) & csAllM));
  } else {
    const dm = xaBeX64RcsDefMask(ins, null);
    if ((dm === 65535n)) {
      return cons(0n, csAllM);
    } else {
      const m = (dm & csAllM);
      return cons(m, m);
    }
  }
}

/** Propagate one `(must, may)` state into a target label map entry, returning `(list reach-m must-m may-m chg)`. */
export function xaBeX64CcwDefEdge(lbl: unknown, curMust: unknown, curMay: unknown, reachM: unknown, mustM: unknown, mayM: unknown, chg: unknown): unknown {
  if ((!reachM.has(lbl))) {
    return [mapPut(reachM, lbl, true), mapPut(mustM, lbl, curMust), mapPut(mayM, lbl, curMay), true];
  } else {
    const om = (mustM.get(lbl) ?? null);
    const oy = (mayM.get(lbl) ?? null);
    const nm = (om & curMust);
    const ny = (oy | curMay);
    if (((nm === om) && (ny === oy))) {
      return [reachM, mustM, mayM, chg];
    } else {
      return [reachM, mapPut(mustM, lbl, nm), mapPut(mayM, lbl, ny), true];
    }
  }
}

/** Seed `reach-m`/`must-m`/`may-m` for cold-to-hot return labels in `ch-ks` (each `.Lch_` restores all GC roots). */
export function xaBeX64CcwDefSeedCh(chKs: unknown, csAllM: unknown, reachM: unknown, mustM: unknown, mayM: unknown): unknown {
  if ((chKs === null)) {
    return [reachM, mustM, mayM];
  } else {
    const lh = head(chKs);
    return xaBeX64CcwDefSeedCh(tail(chKs), csAllM, mapPut(reachM, lh, true), mapPut(mustM, lh, csAllM), mapPut(mayM, lh, csAllM));
  }
}

/** Run one forward pass over `hot-body` propagating must-def and may-def masks across hot labels and `.Lhc_` edges. */
export function xaBeX64CcwDefPass(xs: unknown, csOffs: unknown, csAllM: unknown, coldLbls: unknown, hotLbls: unknown, reachM: unknown, mustM: unknown, mayM: unknown, hcR: unknown, hcM: unknown, hcY: unknown, reached: unknown, curM: unknown, curY: unknown, chg: unknown): unknown {
  if ((xs === null)) {
    return [reachM, mustM, mayM, hcR, hcM, hcY, chg];
  } else {
    const epiRes = xaBeX64CcwMatchEpi(xs, csOffs);
    if ((!(epiRes === null))) {
      return xaBeX64CcwDefPass(tail(epiRes), csOffs, csAllM, coldLbls, hotLbls, reachM, mustM, mayM, hcR, hcM, hcY, null, 0n, 0n, chg);
    } else {
      const ins = head(xs);
      const op = head(ins);
      if ((op === 0n)) {
        const lbl = nth(1n, ins);
        const u = (
          al_truthy(reached)
            ? xaBeX64CcwDefEdge(lbl, curM, curY, reachM, mustM, mayM, chg)
            : [reachM, mustM, mayM, chg]
        );
        const r1 = nth(0n, u);
        const m1 = nth(1n, u);
        const y1 = nth(2n, u);
        const c1 = nth(3n, u);
        const nr = al_bool(r1.has(lbl));
        return xaBeX64CcwDefPass(tail(xs), csOffs, csAllM, coldLbls, hotLbls, r1, m1, y1, hcR, hcM, hcY, nr, (al_truthy(nr) ? (m1.get(lbl) ?? null) : 0n), (al_truthy(nr) ? (y1.get(lbl) ?? null) : 0n), c1);
      } else if ((!al_truthy(reached))) {
        return xaBeX64CcwDefPass(tail(xs), csOffs, csAllM, coldLbls, hotLbls, reachM, mustM, mayM, hcR, hcM, hcY, null, 0n, 0n, chg);
      } else if (((op === 5n) || (op === 6n))) {
        const tgt = nth(2n, ins);
        if (coldLbls.has(tgt)) {
          const u = xaBeX64CcwDefEdge(tgt, curM, curY, hcR, hcM, hcY, chg);
          return xaBeX64CcwDefPass(tail(xs), csOffs, csAllM, coldLbls, hotLbls, reachM, mustM, mayM, nth(0n, u), nth(1n, u), nth(2n, u), true, curM, curY, nth(3n, u));
        } else if (hotLbls.has(tgt)) {
          const u = xaBeX64CcwDefEdge(tgt, curM, curY, reachM, mustM, mayM, chg);
          return xaBeX64CcwDefPass(tail(xs), csOffs, csAllM, coldLbls, hotLbls, nth(0n, u), nth(1n, u), nth(2n, u), hcR, hcM, hcY, true, curM, curY, nth(3n, u));
        } else {
          return xaBeX64CcwDefPass(tail(xs), csOffs, csAllM, coldLbls, hotLbls, reachM, mustM, mayM, hcR, hcM, hcY, true, curM, curY, chg);
        }
      } else if (((op === 7n) || (op === 8n))) {
        const tgt = nth(1n, ins);
        if (coldLbls.has(tgt)) {
          const u = xaBeX64CcwDefEdge(tgt, curM, curY, hcR, hcM, hcY, chg);
          return xaBeX64CcwDefPass(tail(xs), csOffs, csAllM, coldLbls, hotLbls, reachM, mustM, mayM, nth(0n, u), nth(1n, u), nth(2n, u), null, 0n, 0n, nth(3n, u));
        } else if (hotLbls.has(tgt)) {
          const u = xaBeX64CcwDefEdge(tgt, curM, curY, reachM, mustM, mayM, chg);
          return xaBeX64CcwDefPass(tail(xs), csOffs, csAllM, coldLbls, hotLbls, nth(0n, u), nth(1n, u), nth(2n, u), hcR, hcM, hcY, null, 0n, 0n, nth(3n, u));
        } else {
          return xaBeX64CcwDefPass(tail(xs), csOffs, csAllM, coldLbls, hotLbls, reachM, mustM, mayM, hcR, hcM, hcY, null, 0n, 0n, chg);
        }
      } else if (((op === 21n) || (op === 60n) || (op === 75n))) {
        return xaBeX64CcwDefPass(tail(xs), csOffs, csAllM, coldLbls, hotLbls, reachM, mustM, mayM, hcR, hcM, hcY, null, 0n, 0n, chg);
      } else {
        const d = xaBeX64CcwInsCsDef(ins, csAllM);
        return xaBeX64CcwDefPass(tail(xs), csOffs, csAllM, coldLbls, hotLbls, reachM, mustM, mayM, hcR, hcM, hcY, true, (curM | head(d)), (curY | tail(d)), chg);
      }
    }
  }
}

/** Iterate the forward must-def/may-def pass on `hot-body` to fixpoint (bounded by `fuel`); returns `(list hc-r hc-m hc-y)` or nil. */
export function xaBeX64CcwDefFix(hotBody: unknown, csOffs: unknown, csAllM: unknown, coldLbls: unknown, hotLbls: unknown, reachM: unknown, mustM: unknown, mayM: unknown, hcR: unknown, hcM: unknown, hcY: unknown, fuel: unknown): unknown {
  if ((fuel <= 0n)) {
    return null;
  } else {
    const r = xaBeX64CcwDefPass(hotBody, csOffs, csAllM, coldLbls, hotLbls, reachM, mustM, mayM, hcR, hcM, hcY, true, 0n, 0n, null);
    if (al_truthy(nth(6n, r))) {
      return xaBeX64CcwDefFix(hotBody, csOffs, csAllM, coldLbls, hotLbls, nth(0n, r), nth(1n, r), nth(2n, r), nth(3n, r), nth(4n, r), nth(5n, r), al_wrap((fuel - 1n)));
    } else {
      return [nth(3n, r), nth(4n, r), nth(5n, r)];
    }
  }
}

/** Verify no `.Lhc_` bridge has a live `cs` root that is only partially defined across incoming hot paths (`may && !must`). */
export function xaBeX64CcwHcDefsOkP(tgts: unknown, csAllM: unknown, lblToBid: unknown, liveInM: unknown, hcR: unknown, hcM: unknown, hcY: unknown): unknown {
  if ((tgts === null)) {
    return true;
  } else {
    const lc = head(tgts);
    const bid = (lblToBid.get(lc) ?? null);
    const lr0 = ((bid === null) ? null : xaBeX64LvGet(liveInM, bid));
    const liveLc = ((lr0 === null) ? 65535n : lr0);
    const mustLc = (hcR.has(lc) ? (hcM.get(lc) ?? null) : 0n);
    const mayLc = (hcR.has(lc) ? (hcY.get(lc) ?? null) : 0n);
    const partial = ((liveLc & csAllM) & (mayLc & (mustLc ^ 65535n)));
    if ((partial === 0n)) {
      return xaBeX64CcwHcDefsOkP(tail(tgts), csAllM, lblToBid, liveInM, hcR, hcM, hcY);
    } else {
      return null;
    }
  }
}

/**
 * Emit `.Lhc_` hot-to-cold bridge stubs: run `pro-frame`, populate live and definitely-defined `cs` roots from `hot[cs]`
 * (or tagged nil 7 when dead or never written on hot paths into `Lc` for GC safety), spill promoted raw regs, and jump to `Lc`.
 */
export function xaBeX64CcwHcCsMoves(csOffs: unknown, csRemap: unknown, liveLc: unknown, mustLc: unknown, acc: unknown): unknown {
  if ((csOffs === null)) {
    return acc;
  } else {
    const cs = head(head(csOffs));
    const bit = al_wrap((1n << (cs & 63n)));
    const copyP = (al_bool((!((liveLc & bit) === 0n))) && al_bool((!((mustLc & bit) === 0n))));
    return xaBeX64CcwHcCsMoves(tail(csOffs), csRemap, liveLc, mustLc, cons((al_truthy(copyP) ? [1n, cs, (csRemap.get(cs) ?? null)] : [4n, cs, 7n]), acc));
  }
}

/** Emit raw-slot spill stores `(3 5 off hot[off])` inside a `.Lhc_` bridge stub. */
export function xaBeX64CcwHcRawMoves(rawOffs: unknown, rawRemap: unknown, acc: unknown): unknown {
  if ((rawOffs === null)) {
    return acc;
  } else {
    const off = head(rawOffs);
    return xaBeX64CcwHcRawMoves(tail(rawOffs), rawRemap, cons([3n, 5n, off, (rawRemap.get(off) ?? null)], acc));
  }
}

/** Build all `.Lhc_` hot-to-cold bridge stubs for targets in `tgts`. */
export function xaBeX64CcwBuildHc(tgts: unknown, proFrame: unknown, csOffs: unknown, csRemap: unknown, rawOffs: unknown, rawRemap: unknown, hcLblM: unknown, lblToBid: unknown, liveInM: unknown, hcR: unknown, hcM: unknown, acc: unknown): unknown {
  if ((tgts === null)) {
    return reverse(acc);
  } else {
    const lc = head(tgts);
    const bid = (lblToBid.get(lc) ?? null);
    const lr0 = ((bid === null) ? null : xaBeX64LvGet(liveInM, bid));
    const a3 = xaBeX64CcwHcRawMoves(rawOffs, rawRemap, xaBeX64CcwHcCsMoves(csOffs, csRemap, ((lr0 === null) ? 65535n : lr0), (hcR.has(lc) ? (hcM.get(lc) ?? null) : 0n), xaRevPrepend(proFrame, cons([0n, (hcLblM.get(lc) ?? null)], acc))));
    return xaBeX64CcwBuildHc(tail(tgts), proFrame, csOffs, csRemap, rawOffs, rawRemap, hcLblM, lblToBid, liveInM, hcR, hcM, cons([7n, lc], a3));
  }
}

/** Rewrite `cold-ir` redirecting every jump/jcc targeting a hot label `Lh` to a shared `.Lch_` return-to-hot bridge. */
export function xaBeX64CcwRwCold(xs: unknown, hotLbls: unknown, chM: unknown, cmod: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return [reverse(acc), chM, cmod];
  } else {
    const ins = head(xs);
    const op = head(ins);
    const jccP = (al_bool((op === 5n)) || al_bool((op === 6n)));
    const lh = (al_truthy(jccP) ? nth(2n, ins) : (((op === 7n) || (op === 8n)) ? nth(1n, ins) : null));
    if (((!(lh === null)) && hotLbls.has(lh))) {
      const hasP = al_bool(chM.has(lh));
      const lp = (al_truthy(hasP) ? cons((chM.get(lh) ?? null), cmod) : xaCmodLabel(".Lch_", cmod));
      const blbl = head(lp);
      return xaBeX64CcwRwCold(tail(xs), hotLbls, (al_truthy(hasP) ? chM : mapPut(chM, lh, blbl)), tail(lp), cons((al_truthy(jccP) ? [op, nth(1n, ins), blbl] : [op, blbl]), acc));
    } else {
      return xaBeX64CcwRwCold(tail(xs), hotLbls, chM, cmod, cons(ins, acc));
    }
  }
}

/** Emit cold-to-hot moves `(1 hot[cs] cs)` inside a `.Lch_` bridge stub (flag-free). */
export function xaBeX64CcwChCsMoves(csOffs: unknown, csRemap: unknown, acc: unknown): unknown {
  if ((csOffs === null)) {
    return acc;
  } else {
    const cs = head(head(csOffs));
    return xaBeX64CcwChCsMoves(tail(csOffs), csRemap, cons([1n, (csRemap.get(cs) ?? null), cs], acc));
  }
}

/** Emit cold-to-hot raw slot reloads `(2 hot[off] 5 off)` inside a `.Lch_` bridge stub (flag-free). */
export function xaBeX64CcwChRawMoves(rawOffs: unknown, rawRemap: unknown, acc: unknown): unknown {
  if ((rawOffs === null)) {
    return acc;
  } else {
    const off = head(rawOffs);
    return xaBeX64CcwChRawMoves(tail(rawOffs), rawRemap, cons([2n, (rawRemap.get(off) ?? null), 5n, off], acc));
  }
}

/** Emit canonical callee-saved restores `(2 cs 5 save-off)` inside a `.Lch_` bridge stub (flag-free). */
export function xaBeX64CcwChRestores(csOffs: unknown, acc: unknown): unknown {
  if ((csOffs === null)) {
    return acc;
  } else {
    const p = head(csOffs);
    return xaBeX64CcwChRestores(tail(csOffs), cons([2n, head(p), 5n, tail(p)], acc));
  }
}

/** Build all `.Lch_` cold-to-hot return bridge stubs (100% flag-preserving: moves + restores + mov rsp,rbp + pop rbp). */
export function xaBeX64CcwBuildCh(lhs: unknown, chM: unknown, csOffs: unknown, csRemap: unknown, rawOffs: unknown, rawRemap: unknown, acc: unknown): unknown {
  if ((lhs === null)) {
    return reverse(acc);
  } else {
    const lh = head(lhs);
    const blbl = (chM.get(lh) ?? null);
    const a4 = xaBeX64CcwChRestores(csOffs, xaBeX64CcwChRawMoves(rawOffs, rawRemap, xaBeX64CcwChCsMoves(csOffs, csRemap, cons([0n, blbl], acc))));
    return xaBeX64CcwBuildCh(tail(lhs), chM, csOffs, csRemap, rawOffs, rawRemap, cons([7n, lh], cons([19n, 5n], cons([1n, 4n, 5n], a4))));
  }
}

/** Drop running-count `[rbp-8]` header stores `(142 5 -8 _)` from `cold-ir` once `.Lhc_` pushes full `n-tot`. */
// local
function xaBeX64CcwStripHdrSt(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    return xaBeX64CcwStripHdrSt(tail(xs), (
      ((head(ins) === 142n) && (nth(1n, ins) === 5n) && (nth(2n, ins) === -8n))
        ? acc
        : cons(ins, acc)
    ));
  }
}

/**
 * Verify fail-closed that cold-only extra GC slots `[gc-floor .. extra-hi)` in `cold-ir` are never read before
 * being written in the same straight-line cold block and that every cold `call` has `[rbp-8]` updated to cover them.
 */
export function xaBeX64CcwColdGcsOkP(xs: unknown, gcFloor: unknown, extraHi: unknown, wrM: unknown, maxK: unknown, curHdr: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((op === 0n) || (op === 7n) || (op === 8n) || (op === 21n) || (op === 75n))) {
      return xaBeX64CcwColdGcsOkP(tail(xs), gcFloor, extraHi, new Map(), 0n, 0n);
    } else if (((op === 142n) && (nth(1n, ins) === 5n) && (nth(2n, ins) === -8n) && numberp(nth(3n, ins)))) {
      return xaBeX64CcwColdGcsOkP(tail(xs), gcFloor, extraHi, wrM, maxK, nth(3n, ins));
    } else if (((op === 3n) && (nth(1n, ins) === 5n) && (nth(2n, ins) === -8n))) {
      return null;
    } else if ((((op === 3n) || (op === 142n)) &&
      (nth(1n, ins) === 5n) &&
      (nth(2n, ins) >= gcFloor) &&
      (nth(2n, ins) < extraHi))) {
      const off = nth(2n, ins);
      const k = al_wrap((al_wrap(al_div(al_wrap((0n - off)), 8n)) - 1n));
      return xaBeX64CcwColdGcsOkP(tail(xs), gcFloor, extraHi, mapPut(wrM, off, true), ((k > maxK) ? k : maxK), curHdr);
    } else if ((((op === 2n) ||
        (op === 38n) ||
        (op === 135n) ||
        (op === 143n) ||
        (op === 245n) ||
        (op === 261n)) &&
      (nth(2n, ins) === 5n) &&
      (nth(3n, ins) >= gcFloor) &&
      (nth(3n, ins) < extraHi))) {
      if (wrM.has(nth(3n, ins))) {
        return xaBeX64CcwColdGcsOkP(tail(xs), gcFloor, extraHi, wrM, maxK, curHdr);
      } else {
        return null;
      }
    } else if (((op === 9n) && (maxK > 0n) && (curHdr < maxK))) {
      return null;
    } else if (al_truthy((() => {
      switch (op) {
        case 14n:
        {
          return (
            al_bool((nth(2n, ins) === 5n)) &&
            (al_bool((nth(3n, ins) >= gcFloor)) && al_bool((nth(3n, ins) < extraHi)))
          );
        }
        case 39n:
        case 72n:
        case 73n:
        case 74n:
        case 96n:
        case 98n:
        case 115n:
        case 136n:
        case 144n:
        case 151n:
        {
          return al_bool((nth(1n, ins) === 5n));
        }
        case 81n:
        case 95n:
        case 97n:
        case 114n:
        {
          return al_bool((nth(2n, ins) === 5n));
        }
        case 40n:
        case 42n:
        case 44n:
        case 120n:
        case 148n:
        case 187n:
        case 196n:
        case 197n:
        case 210n:
        {
          return (al_bool((nth(2n, ins) === 5n)) || al_bool((nth(3n, ins) === 5n)));
        }
        case 41n:
        case 43n:
        case 45n:
        case 188n:
        case 190n:
        case 211n:
        {
          return (al_bool((nth(1n, ins) === 5n)) || al_bool((nth(2n, ins) === 5n)));
        }
        default:
        {
          return null;
        }
      }
    })())) {
      return null;
    } else {
      return xaBeX64CcwColdGcsOkP(tail(xs), gcFloor, extraHi, wrM, maxK, curHdr);
    }
  }
}

/**
 * Cold-call frameless hot-path shrink-wrapping: for functions whose `call` instructions live exclusively in the
 * out-of-line cold suffix (`gcd-cold-m`), remap callee-saved roots and raw slots in the call-free hot path into free
 * caller-saved GPRs, run the hot path 100% frameless, and construct/tear down the canonical counted/uncounted frame
 * strictly on hot<->cold bridge edges (supporting zero-CS and cold-safepoint GC save-slot frames).
 */
export function xaBeX64ColdCallWrap(ir: unknown, airLFn: unknown, fr: unknown, gcdColdM: unknown, cloSelfVids: unknown, hasJtblP: unknown, hasFpGetP: unknown, callArityM: unknown, cmod: unknown): unknown {
  if (((ir === null) ||
    al_truthy(xaBeX64FrFramelessP(fr)) ||
    (gcdColdM === null) ||
    (al_len(gcdColdM) === 0n) ||
    al_truthy(hasJtblP) ||
    al_truthy(hasFpGetP) ||
    (!(xaBeX64FrProfFid(fr) === null)) ||
    al_truthy(xaBeX64FrHasSimd(fr)) ||
    (xaBeX64FrAllocaBase(fr) < 0n) ||
    pairp(cloSelfVids) ||
    ((!(airLFn === null)) &&
      al_truthy((() => {
        const rg = xaBeX64RetGprCount(xaAirFnRets(airLFn), 0n);
        return (
          al_bool((rg >= 2n)) &&
          al_bool((!(al_truthy(xaAirVHasAttrP(xaAirFnAttrs(airLFn), "raw-mv")) &&
            (rg <= 4n) &&
            (xaBeX64FrSavedRoots(fr) === null))))
        );
      })())) ||
    ((!(cmod === null)) && al_truthy(xaTgtWin64AbiP(xaCmodTargetDesc(cmod)))) ||
    al_truthy(xaCmodSandboxP(cmod)))) {
    return cons(ir, cmod);
  } else {
    const pk = xaBeX64CountParamsKinds(xaAirFnParams(airLFn), 0n, 0n);
    const gcnt = head(pk);
    const sc = ((gcnt <= 6n) ? xaBeX64CcwSplitCold(ir, gcdColdM, null) : null);
    if ((sc === null)) {
      return cons(ir, cmod);
    } else {
      const hotIr = head(sc);
      const coldIr = tail(sc);
      if ((!(al_truthy(xaBeX64CcwCheckCold(coldIr, null))))) {
        return cons(ir, cmod);
      } else {
        const sp = xaBeX64CcwSplitPro(hotIr, 0n, null, null, 0n, null);
        if ((sp === null)) {
          return cons(ir, cmod);
        } else {
          const prePro = nth(0n, sp);
          const proFrame = nth(1n, sp);
          const hotBody = nth(2n, sp);
          const csOffs = nth(3n, sp);
          const kCs = xaListLen(csOffs);
          const nTot = xaBeX64FrNTot(fr);
          const unrollP = (al_truthy(xaBeX64FrCountedP(fr)) ? al_bool((nTot > kCs)) : null);
          const proUse = (
            al_truthy(unrollP)
              ? xaBeX64CcwUnrollGcdPro(proFrame, nTot, al_wrap((nTot - kCs)), null)
              : proFrame
          );
          const gcFloor = (
            al_truthy(xaBeX64FrCountedP(fr))
              ? al_wrap((-8n - al_wrap((8n * nTot))))
              : al_wrap((-8n - al_wrap((8n * kCs))))
          );
          const extraGcOk = (
            (!(proUse === null))
              ? (
                (!al_truthy(unrollP))
                  ? true
                  : xaBeX64CcwColdGcsOkP(coldIr, gcFloor, al_wrap((-8n - al_wrap((8n * kCs)))), new Map(), 0n, 0n)
              )
              : null
          );
          const csSet = xaBeX64CcwCsSet(csOffs, new Map());
          const ec = xaBeX64CcwPeelEntryCopies(hotBody, csSet, new Map());
          const entryCopyM = head(ec);
          const hotAfterEc = tail(ec);
          const hotLbls = xaBeX64CcwCollectLbls(hotBody, new Map());
          const coldLbls = xaBeX64CcwCollectLbls(coldIr, new Map());
          const hs = (
            al_truthy(extraGcOk)
              ? xaBeX64CcwScanHot(hotAfterEc, csOffs, gcFloor, coldLbls, hotLbls, 0n, new Map(), new Map())
              : null
          );
          if (((hs === null) || (al_len(nth(2n, hs)) === 0n))) {
            return cons(ir, cmod);
          } else {
            const usedM0 = nth(0n, hs);
            const rawM = nth(1n, hs);
            const hcM = nth(2n, hs);
            const rg = ((airLFn === null) ? 0n : xaBeX64RetGprCount(xaAirFnRets(airLFn), 0n));
            const usedM = (usedM0 | ((rg >= 4n) ? 262n : ((rg === 3n) ? 6n : ((rg === 2n) ? 4n : 0n))));
            const entryArgM = xaBeX64CcwEntryMask(gcnt);
            const ca = xaBeX64CcwAssignCs(csOffs, entryCopyM, usedM, entryArgM, 0n, new Map());
            if ((ca === null)) {
              return cons(ir, cmod);
            } else {
              const csRemap = nth(0n, ca);
              const takenM = nth(1n, ca);
              const rawOffs = mapKeys(rawM);
              const rawRemap = xaBeX64CcwAssignRaw(rawOffs, usedM, entryArgM, takenM, new Map());
              if (((rawRemap === null) || (!(al_truthy(xaBeX64CcwColdFdeadOkP(coldIr, hcM)))))) {
                return cons(ir, cmod);
              } else {
                const lvSp = xaBeX64LvSplit(ir, null, null, 0n, null, null, null, null, null, new Map());
                const lvBlksRaw = nth(0n, lvSp);
                const lvL2b = nth(1n, lvSp);
                const lvRmask = (
                  (al_truthy(nth(2n, lvSp)) ||
                    ((!(airLFn === null)) && (xaBeX64RetGprCount(xaAirFnRets(airLFn), 0n) >= 2n)))
                    ? 61759n
                    : 61497n
                );
                const lvBlks = ((lvBlksRaw === null) ? null : xaBeX64LvPrepBlks(lvBlksRaw, lvL2b, callArityM, lvRmask, null));
                const lvIn = ((lvBlks === null) ? null : xaBeX64LvSolve(lvBlks, al_len(lvBlks)));
                if ((lvIn === null)) {
                  return cons(ir, cmod);
                } else {
                  const hcTgts = mapKeys(hcM);
                  const allHotM = (takenM | xaBeX64CcwValsMask(rawOffs, rawRemap, 0n));
                  const coldLu = xaBeX64CcwColdLiveU(hcTgts, lvL2b, lvIn, 0n);
                  if ((!((coldLu & (allHotM & entryArgM)) === 0n))) {
                    return cons(ir, cmod);
                  } else {
                    const ha = xaBeX64CcwAllocHc(hcTgts, new Map(), cmod);
                    const hcLblM = head(ha);
                    const cmod1 = tail(ha);
                    const cr = xaBeX64CcwRwCold(coldIr, hotLbls, new Map(), cmod1, null);
                    const coldRw0 = nth(0n, cr);
                    const chM = nth(1n, cr);
                    const cmod2 = nth(2n, cr);
                    const coldRw = (al_truthy(unrollP) ? xaBeX64CcwStripHdrSt(coldRw0, null) : coldRw0);
                    const csAllM = xaBeX64CcwCsMask(csOffs, 0n);
                    const seedCh = xaBeX64CcwDefSeedCh(mapKeys(chM), csAllM, new Map(), new Map(), new Map());
                    const hdefs = xaBeX64CcwDefFix(hotBody, csOffs, csAllM, coldLbls, hotLbls, nth(0n, seedCh), nth(1n, seedCh), nth(2n, seedCh), new Map(), new Map(), new Map(), 16n);
                    if (((hdefs === null) ||
                      (!(al_truthy(xaBeX64CcwHcDefsOkP(hcTgts, csAllM, lvL2b, lvIn, nth(0n, hdefs), nth(1n, hdefs), nth(2n, hdefs))))))) {
                      return cons(ir, cmod);
                    } else {
                      const hotRw = xaBeX64CcwRwHot(hotBody, csOffs, csRemap, rawRemap, hcLblM, lvL2b, lvIn, null);
                      const hcBr = xaBeX64CcwBuildHc(hcTgts, proUse, csOffs, csRemap, rawOffs, rawRemap, hcLblM, lvL2b, lvIn, nth(0n, hdefs), nth(1n, hdefs), null);
                      const chBr = xaBeX64CcwBuildCh(mapKeys(chM), chM, csOffs, csRemap, rawOffs, rawRemap, null);
                      const outIr = xaAppendFast(prePro, xaAppendFast(hotRw, xaAppendFast(hcBr, xaAppendFast(coldRw, chBr))));
                      return cons(outIr, cmod2);
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
  }
}

/** True when GPR `r` is one of the five x86-64 callee-saved registers (rbx, r12..r15) in a `no-tc` function. */
// local
function xaBeX64CrfCsP(r: unknown): unknown {
  return (
    al_bool((r === 3n)) ||
    (
      al_bool((r === 12n)) ||
      (al_bool((r === 13n)) || (al_bool((r === 14n)) || al_bool((r === 15n))))
    )
  );
}

/** Match consecutive prologue callee-saved stores `(3 5 off r)` (distinct cs regs, off < -8); returns `(saves . rest)`. */
// local
function xaBeX64CrfMatchSaves(xs: unknown, seen: unknown, acc: unknown): unknown {
  if ((pairp(xs) &&
    pairp(head(xs)) &&
    (head(head(xs)) === 3n) &&
    (nth(1n, head(xs)) === 5n) &&
    (nth(2n, head(xs)) < -8n) &&
    al_truthy(xaBeX64CrfCsP(nth(3n, head(xs)))) &&
    (!(seen.has(nth(3n, head(xs))))))) {
    const off = nth(2n, head(xs));
    const r = nth(3n, head(xs));
    return xaBeX64CrfMatchSaves(tail(xs), mapPut(seen, r, true), cons(cons(off, r), acc));
  } else {
    return cons(reverse(acc), xs);
  }
}

/** Match canonical uncounted prologue `(18 5) (1 5 4) (20 hdr) [(12 4 sub-k)] [(3 5 off r)...]`; returns `(saves . rest)` or nil. */
// local
function xaBeX64CrfMatchPro(xs: unknown): unknown {
  if ((pairp(xs) &&
    al_equal(head(xs), [18n, 5n]) &&
    pairp(tail(xs)) &&
    al_equal(head(tail(xs)), [1n, 5n, 4n]) &&
    pairp(tail(tail(xs))) &&
    pairp(head(tail(tail(xs)))) &&
    (head(head(tail(tail(xs)))) === 20n))) {
    const r0 = tail(tail(tail(xs)));
    const r1 = (
      (pairp(r0) && pairp(head(r0)) && (head(head(r0)) === 12n) && (nth(1n, head(r0)) === 4n))
        ? tail(r0)
        : r0
    );
    return xaBeX64CrfMatchSaves(r1, new Map(), null);
  } else {
    return null;
  }
}

/** Match exact epilogue restore sequence for `saves` followed by `(1 4 5) (19 5) (21)`; returns tail starting at `(21)` or nil. */
// local
function xaBeX64CrfMatchEpi(xs: unknown, saves: unknown): unknown {
  if ((saves === null)) {
    if ((pairp(xs) &&
      al_equal(head(xs), [1n, 4n, 5n]) &&
      pairp(tail(xs)) &&
      al_equal(head(tail(xs)), [19n, 5n]) &&
      pairp(tail(tail(xs))) &&
      al_equal(head(tail(tail(xs))), [21n]))) {
      return tail(tail(xs));
    } else {
      return null;
    }
  } else {
    const sv = head(saves);
    if ((pairp(xs) &&
      pairp(head(xs)) &&
      (head(head(xs)) === 2n) &&
      (nth(1n, head(xs)) === tail(sv)) &&
      (nth(2n, head(xs)) === 5n) &&
      (nth(3n, head(xs)) === head(sv)))) {
      return xaBeX64CrfMatchEpi(tail(xs), tail(saves));
    } else {
      return xaBeX64CrfMatchEpi(xs, tail(saves));
    }
  }
}

/**
 * True when any integer register operand of `ins` touches `rsp` (4) or `rbp` (5), or the op is stack/indirect/syscall
 * or an unlisted 0-operand instruction (e.g. `cpuid` 103, `rep movs` 54/55).
 */
// local
function xaBeX64CrfBadInsP(ins: unknown): unknown {
  const op = head(ins);
  if (((op === 0n) ||
    (op === 5n) ||
    (op === 6n) ||
    (op === 7n) ||
    (op === 8n) ||
    (op === 9n) ||
    (op === 21n) ||
    (op === 50n) ||
    (op === 51n) ||
    (op === 52n) ||
    (op === 75n) ||
    (op === 150n) ||
    (op === 186n) ||
    (op === 191n))) {
    return null;
  } else if (((op === 18n) ||
    (op === 19n) ||
    (op === 20n) ||
    (op === 53n) ||
    (op === 54n) ||
    (op === 55n) ||
    (op === 243n) ||
    (op === 244n) ||
    (op === 59n) ||
    (op === 60n) ||
    (op === 103n) ||
    (tail(ins) === null))) {
    return true;
  } else {
    return xaBeX64CrfAnySpbpP(tail(ins), op, 1n);
  }
}

/** True when any GPR-typed operand position of `ins` (starting at 1-based position `p`) is 4 (`rsp`) or 5 (`rbp`). */
// local
function xaBeX64CrfAnySpbpP(args: unknown, op: unknown, p: unknown): unknown {
  if ((args === null)) {
    return null;
  } else {
    const a = head(args);
    const isReg = (
      numberp(a)
        ? (() => {
          switch (op) {
            case 1n:
            case 22n:
            case 23n:
            case 24n:
            case 25n:
            case 26n:
            case 27n:
            case 28n:
            case 263n:
            case 29n:
            case 30n:
            case 37n:
            case 56n:
            case 69n:
            case 78n:
            case 139n:
            case 189n:
            case 163n:
            {
              return (al_bool((p === 1n)) || al_bool((p === 2n)));
            }
            case 2n:
            case 14n:
            case 38n:
            case 135n:
            case 143n:
            case 245n:
            case 261n:
            {
              return (al_bool((p === 1n)) || al_bool((p === 2n)));
            }
            case 3n:
            case 39n:
            case 136n:
            case 144n:
            case 72n:
            case 73n:
            case 74n:
            {
              return (al_bool((p === 1n)) || al_bool((p === 3n)));
            }
            case 4n:
            case 10n:
            case 11n:
            case 12n:
            case 13n:
            case 31n:
            case 32n:
            case 33n:
            case 34n:
            case 35n:
            case 36n:
            case 57n:
            case 58n:
            case 61n:
            case 62n:
            case 63n:
            case 64n:
            case 65n:
            case 66n:
            case 238n:
            case 67n:
            case 70n:
            case 137n:
            case 138n:
            case 207n:
            case 141n:
            case 142n:
            case 183n:
            {
              return al_bool((p === 1n));
            }
            case 15n:
            case 16n:
            case 17n:
            {
              if ((op === 17n)) {
                return al_bool((p === 2n));
              } else {
                return al_bool((p === 1n));
              }
            }
            case 40n:
            case 42n:
            case 44n:
            case 120n:
            case 148n:
            case 187n:
            case 190n:
            case 246n:
            case 247n:
            {
              return (al_bool((p === 1n)) || (al_bool((p === 2n)) || al_bool((p === 3n))));
            }
            case 41n:
            case 43n:
            case 45n:
            case 188n:
            case 248n:
            {
              return (al_bool((p === 1n)) || (al_bool((p === 2n)) || al_bool((p === 3n))));
            }
            case 76n:
            case 145n:
            {
              return (al_bool((p === 2n)) || al_bool((p === 3n)));
            }
            case 77n:
            {
              return (al_bool((p === 1n)) || al_bool((p === 2n)));
            }
            case 71n:
            case 140n:
            {
              return al_bool((p === 2n));
            }
            default:
            {
              return true;
            }
          }
        })()
        : null
    );
    if ((al_truthy(isReg) && ((a === 4n) || (a === 5n)))) {
      return true;
    } else {
      return xaBeX64CrfAnySpbpP(tail(args), op, al_wrap((p + 1n)));
    }
  }
}

/** Collect all defined labels in `xs` into a map so non-local tail jumps can be rejected. */
// local
function xaBeX64CrfLbls(xs: unknown, m: unknown): unknown {
  if ((xs === null)) {
    return m;
  } else if ((head(head(xs)) === 0n)) {
    return xaBeX64CrfLbls(tail(xs), mapPut(m, nth(1n, head(xs)), true));
  } else {
    return xaBeX64CrfLbls(tail(xs), m);
  }
}

/**
 * Bitmask of callee-saved GPRs (`rbx=3, r12..r15`) referenced by `ins`, or all 5 (`61448`) for unlisted ops
 * (including any unlisted 0-operand op such as `103` `cpuid`, which implicitly clobbers `rbx`).
 */
export function xaBeX64CrfInsCsMask(ins: unknown): unknown {
  const op = head(ins);
  if (((op === 0n) ||
    (op === 5n) ||
    (op === 6n) ||
    (op === 7n) ||
    (op === 8n) ||
    (op === 9n) ||
    (op === 21n) ||
    (op === 50n) ||
    (op === 51n) ||
    (op === 52n) ||
    (op === 75n) ||
    (op === 150n) ||
    (op === 186n) ||
    (op === 191n))) {
    return 0n;
  } else if ((tail(ins) === null)) {
    return 61448n;
  } else {
    return xaBeX64CrfArgsCsMask(tail(ins), op, 1n, 0n);
  }
}

/** Accumulates callee-saved GPR bits across known GPR operand positions of `op`; returns `61448` if `op` is unlisted. */
// local
function xaBeX64CrfArgsCsMask(args: unknown, op: unknown, p: unknown, mask: unknown): unknown {
  if ((args === null)) {
    return mask;
  } else {
    const a = head(args);
    const kind = (() => {
      switch (op) {
        case 1n:
        case 22n:
        case 23n:
        case 24n:
        case 25n:
        case 26n:
        case 27n:
        case 28n:
        case 263n:
        case 29n:
        case 30n:
        case 37n:
        case 56n:
        case 69n:
        case 78n:
        case 139n:
        case 189n:
        case 163n:
        {
          if (((p === 1n) || (p === 2n))) {
            return 1n;
          } else {
            return 0n;
          }
        }
        case 2n:
        case 14n:
        case 38n:
        case 135n:
        case 143n:
        case 245n:
        case 261n:
        {
          if (((p === 1n) || (p === 2n))) {
            return 1n;
          } else {
            return 0n;
          }
        }
        case 3n:
        case 39n:
        case 136n:
        case 144n:
        case 72n:
        case 73n:
        case 74n:
        {
          if (((p === 1n) || (p === 3n))) {
            return 1n;
          } else {
            return 0n;
          }
        }
        case 4n:
        case 10n:
        case 11n:
        case 12n:
        case 13n:
        case 31n:
        case 32n:
        case 33n:
        case 34n:
        case 35n:
        case 36n:
        case 57n:
        case 58n:
        case 61n:
        case 62n:
        case 63n:
        case 64n:
        case 65n:
        case 66n:
        case 238n:
        case 67n:
        case 70n:
        case 137n:
        case 138n:
        case 207n:
        case 141n:
        case 142n:
        case 183n:
        {
          if ((p === 1n)) {
            return 1n;
          } else {
            return 0n;
          }
        }
        case 15n:
        case 16n:
        case 17n:
        {
          if (al_truthy(((op === 17n) ? al_bool((p === 2n)) : al_bool((p === 1n))))) {
            return 1n;
          } else {
            return 0n;
          }
        }
        case 40n:
        case 42n:
        case 44n:
        case 120n:
        case 148n:
        case 187n:
        case 190n:
        case 246n:
        case 247n:
        {
          if (((p === 1n) || (p === 2n) || (p === 3n))) {
            return 1n;
          } else {
            return 0n;
          }
        }
        case 41n:
        case 43n:
        case 45n:
        case 188n:
        case 248n:
        {
          if (((p === 1n) || (p === 2n) || (p === 3n))) {
            return 1n;
          } else {
            return 0n;
          }
        }
        case 76n:
        case 145n:
        {
          if (((p === 2n) || (p === 3n))) {
            return 1n;
          } else {
            return 0n;
          }
        }
        case 77n:
        {
          if (((p === 1n) || (p === 2n))) {
            return 1n;
          } else {
            return 0n;
          }
        }
        case 71n:
        case 140n:
        {
          if ((p === 2n)) {
            return 1n;
          } else {
            return 0n;
          }
        }
        default:
        {
          return 2n;
        }
      }
    })();
    if ((kind === 2n)) {
      return 61448n;
    } else if (((kind === 1n) && numberp(a) && al_truthy(xaBeX64CrfCsP(a)))) {
      return xaBeX64CrfArgsCsMask(tail(args), op, al_wrap((p + 1n)), (mask | al_wrap((1n << (a & 63n)))));
    } else {
      return xaBeX64CrfArgsCsMask(tail(args), op, al_wrap((p + 1n)), mask);
    }
  }
}

/** Keeps only callee-saved entries `(off . r)` from `saves` whose bit `r` is set in `used-cs`. */
// local
function xaBeX64CrfFilterSaves(saves: unknown, usedCs: unknown, acc: unknown): unknown {
  if ((saves === null)) {
    return reverse(acc);
  } else {
    const sv = head(saves);
    return xaBeX64CrfFilterSaves(tail(saves), usedCs, ((!((usedCs & al_wrap((1n << (tail(sv) & 63n)))) === 0n)) ? cons(sv, acc) : acc));
  }
}

/** True when `saves` keeps either pinned heap register (`r12` or `r13`), which R4 requires inside a framed header. */
// local
function xaBeX64CrfHasHeapP(saves: unknown): unknown {
  if ((saves === null)) {
    return null;
  } else if (((tail(head(saves)) === 12n) || (tail(head(saves)) === 13n))) {
    return true;
  } else {
    return xaBeX64CrfHasHeapP(tail(saves));
  }
}

/**
 * Scan `xs` validating single-prologue, zero spill/rbp/rsp usage, exact epilogues, and tracking calls, trap jumps
 * and actually-used callee-saved GPRs. Returns `(list saves has-ret-call has-trap-call has-trap-jmp used-cs)` or nil.
 */
// local
function xaBeX64CrfScan(xs: unknown, lbls: unknown, proSaves: unknown, hasRetCall: unknown, hasTrapCall: unknown, hasTrapJmp: unknown, usedCs: unknown): unknown {
  if ((xs === null)) {
    if ((proSaves === null)) {
      return null;
    } else {
      return [head(proSaves), hasRetCall, hasTrapCall, hasTrapJmp, usedCs];
    }
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((proSaves === null) &&
      al_equal(ins, [70n, 11n, 504n]) &&
      pairp(tail(xs)) &&
      al_equal(head(tail(xs)), [22n, 4n, 11n]) &&
      pairp(tail(tail(xs))) &&
      al_equal(head(tail(tail(xs))), [5n, "be", "rt_sb_stack_err"]))) {
      return xaBeX64CrfScan(tail(tail(tail(xs))), lbls, proSaves, hasRetCall, hasTrapCall, hasTrapJmp, usedCs);
    } else if (((proSaves === null) && al_equal(ins, [18n, 5n]))) {
      const pm = xaBeX64CrfMatchPro(xs);
      if ((pm === null)) {
        return null;
      } else {
        return xaBeX64CrfScan(tail(pm), lbls, [head(pm)], hasRetCall, hasTrapCall, hasTrapJmp, usedCs);
      }
    } else if (((!(proSaves === null)) &&
      al_truthy((() => {
        const em = xaBeX64CrfMatchEpi(xs, head(proSaves));
        return al_bool((!(em === null)));
      })()))) {
      return xaBeX64CrfScan(tail(xaBeX64CrfMatchEpi(xs, head(proSaves))), lbls, proSaves, hasRetCall, hasTrapCall, hasTrapJmp, usedCs);
    } else if ((op === 9n)) {
      if (al_truthy(xaBeX64NoreturnRtP(nth(1n, ins)))) {
        return xaBeX64CrfScan(tail(xs), lbls, proSaves, hasRetCall, true, hasTrapJmp, usedCs);
      } else {
        return xaBeX64CrfScan(tail(xs), lbls, proSaves, true, hasTrapCall, hasTrapJmp, usedCs);
      }
    } else if (((op === 5n) || (op === 6n))) {
      const tgt = nth(2n, ins);
      if (lbls.has(tgt)) {
        return xaBeX64CrfScan(tail(xs), lbls, proSaves, hasRetCall, hasTrapCall, hasTrapJmp, usedCs);
      } else if (al_truthy(xaBeX64NoreturnRtP(tgt))) {
        return xaBeX64CrfScan(tail(xs), lbls, proSaves, hasRetCall, hasTrapCall, true, usedCs);
      } else {
        return null;
      }
    } else if (((op === 7n) || (op === 8n))) {
      const tgt = nth(1n, ins);
      if (lbls.has(tgt)) {
        return xaBeX64CrfScan(tail(xs), lbls, proSaves, hasRetCall, hasTrapCall, hasTrapJmp, usedCs);
      } else if (al_truthy(xaBeX64NoreturnRtP(tgt))) {
        return xaBeX64CrfScan(tail(xs), lbls, proSaves, hasRetCall, hasTrapCall, true, usedCs);
      } else {
        return null;
      }
    } else if (al_truthy(xaBeX64CrfBadInsP(ins))) {
      return null;
    } else {
      return xaBeX64CrfScan(tail(xs), lbls, proSaves, hasRetCall, hasTrapCall, hasTrapJmp, (usedCs | xaBeX64CrfInsCsMask(ins)));
    }
  }
}

/** Build reversed push prologue / pop epilogue lists for `saves` and 8-byte alignment pad `pad8`. */
// local
function xaBeX64CrfPushRev(saves: unknown, pad8: unknown, acc: unknown): unknown {
  if ((saves === null)) {
    if (al_truthy(pad8)) {
      return cons([12n, 4n, 8n], acc);
    } else {
      return acc;
    }
  } else {
    return xaBeX64CrfPushRev(tail(saves), pad8, cons([18n, tail(head(saves))], acc));
  }
}

/** Build reversed pop epilogue list (in reverse LIFO order) for `saves` and 8-byte alignment pad `pad8`. */
// local
function xaBeX64CrfPopRev(saves: unknown, pad8: unknown): unknown {
  return xaBeX64CrfPopLoop(reverse(saves), (al_truthy(pad8) ? [[11n, 4n, 8n]] : null));
}

/** Loop helper appending `(19 r)` onto reversed epilogue accumulator `acc`. */
// local
function xaBeX64CrfPopLoop(rsaves: unknown, acc: unknown): unknown {
  if ((rsaves === null)) {
    return acc;
  } else {
    return xaBeX64CrfPopLoop(tail(rsaves), cons([19n, tail(head(rsaves))], acc));
  }
}

/**
 * True when every returning call in `xs` is a direct non-runtime `(9 tgt)` tail call immediately before a matched epilogue.
 * Rejects indirect call/jump/syscall opcodes (`59`/`60`/`53`) explicitly so `tail-opt` never disagrees with `has-ret-call`.
 */
// local
function xaBeX64CrfAllTailP(xs: unknown, saves: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else {
    const op = head(head(xs));
    if (((op === 59n) || (op === 60n) || (op === 53n))) {
      return null;
    } else if (((op === 9n) && (!(al_truthy(xaBeX64NoreturnRtP(nth(1n, head(xs)))))))) {
      const tgt = nth(1n, head(xs));
      return (
        stringp(tgt)
          ? (
            (!((al_len(tgt) >= 3n) && al_truthy(stringEqAt(tgt, 0n, "rt_"))))
              ? (
                (!(xaBeX64CrfMatchEpi(tail(xs), saves) === null))
                  ? xaBeX64CrfAllTailP(tail(xaBeX64CrfMatchEpi(tail(xs), saves)), saves)
                  : null
              )
              : null
          )
          : null
      );
    } else {
      return xaBeX64CrfAllTailP(tail(xs), saves);
    }
  }
}

/**
 * Rewrite the validated IR replacing the rbp prologue and every matched epilogue with push/pop / sub-rsp.
 * When `pad-traps` is true (zero returning calls, even push count), emit `(12 4 8)` immediately before each cold
 * noreturn trap `call` so SysV 16-byte stack alignment holds at every call with zero hot-path overhead.
 * When `tail-opt` is true (`kept == nil` and every returning call is a tail call), emit `(7 tgt)` with no stack pad.
 */
// local
function xaBeX64CrfRewrite(xs: unknown, saves: unknown, proRev: unknown, epiRev: unknown, padTraps: unknown, tailOpt: unknown, donePro: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if (((!al_truthy(donePro)) && al_equal(head(xs), [18n, 5n]))) {
    const pm = xaBeX64CrfMatchPro(xs);
    return xaBeX64CrfRewrite(tail(pm), saves, proRev, epiRev, padTraps, tailOpt, true, append(proRev, acc));
  } else if ((al_truthy(tailOpt) &&
    (head(head(xs)) === 9n) &&
    (!(al_truthy(xaBeX64NoreturnRtP(nth(1n, head(xs)))))))) {
    const em = xaBeX64CrfMatchEpi(tail(xs), saves);
    return xaBeX64CrfRewrite(tail(em), saves, proRev, epiRev, padTraps, tailOpt, donePro, cons([7n, nth(1n, head(xs))], acc));
  } else if (al_truthy((() => {
    const em = xaBeX64CrfMatchEpi(xs, saves);
    return al_bool((!(em === null)));
  })())) {
    const em = xaBeX64CrfMatchEpi(xs, saves);
    return xaBeX64CrfRewrite(tail(em), saves, proRev, epiRev, padTraps, tailOpt, donePro, cons([21n], append(epiRev, acc)));
  } else if ((al_truthy(padTraps) &&
    (head(head(xs)) === 9n) &&
    al_truthy(xaBeX64NoreturnRtP(nth(1n, head(xs)))))) {
    return xaBeX64CrfRewrite(tail(xs), saves, proRev, epiRev, padTraps, tailOpt, donePro, cons(head(xs), cons([12n, 4n, 8n], acc)));
  } else {
    return xaBeX64CrfRewrite(tail(xs), saves, proRev, epiRev, padTraps, tailOpt, donePro, cons(head(xs), acc));
  }
}

/** Build a map from label -> remaining instruction tail for O(1) dead-register checks at branch targets. */
export function xaBeX64PpLblTails(xs: unknown, m: unknown): unknown {
  if ((xs === null)) {
    return m;
  } else if ((head(head(xs)) === 0n)) {
    return xaBeX64PpLblTails(tail(xs), mapPut(m, nth(1n, head(xs)), tail(xs)));
  } else {
    return xaBeX64PpLblTails(tail(xs), m);
  }
}

/** Post-liveness `tzcnt` coalescing: `(189 d s) (1 r d) ...` -> `(189 r s) ...` once `p2` drops dead shift copies. */
// local
function xaBeX64PpTzcntCoal(d: unknown, s: unknown, r: unknown, rest: unknown, fuel: bigint, singleRetP: unknown, acc: unknown): unknown {
  if (((rest === null) || (fuel <= 0n))) {
    return null;
  } else {
    const ins = head(rest);
    const op = head(ins);
    if (((op === 21n) &&
      (!(d === 0n)) &&
      (!(d === 3n)) &&
      (!(d === 4n)) &&
      (!(d === 5n)) &&
      (!(d === 12n)) &&
      (!(d === 13n)) &&
      (!(d === 14n)) &&
      (!(d === 15n)) &&
      (al_truthy(singleRetP) || ((!(d === 1n)) && (!(d === 2n)) && (!(d === 8n)))))) {
      return xaRevPrepend(cons(ins, acc), tail(rest));
    } else if (((op === 4n) && (!(head(tail(ins)) === r)))) {
      if ((head(tail(ins)) === d)) {
        return xaRevPrepend(acc, rest);
      } else {
        return xaBeX64PpTzcntCoal(d, s, r, tail(rest), al_wrap((fuel - 1n)), singleRetP, cons(ins, acc));
      }
    } else if ((((op === 34n) || (op === 35n) || (op === 36n)) &&
      (!(head(tail(ins)) === r)) &&
      (!(head(tail(ins)) === d)))) {
      return xaBeX64PpTzcntCoal(d, s, r, tail(rest), al_wrap((fuel - 1n)), singleRetP, cons(ins, acc));
    } else if ((((op === 57n) || (op === 58n) || (op === 67n)) &&
      (!(d === 1n)) &&
      (!(r === 1n)) &&
      (!(head(tail(ins)) === r)) &&
      (!(head(tail(ins)) === d)))) {
      return xaBeX64PpTzcntCoal(d, s, r, tail(rest), al_wrap((fuel - 1n)), singleRetP, cons(ins, acc));
    } else if ((((op === 23n) || (op === 24n) || (op === 25n) || (op === 26n) || (op === 27n)) &&
      (!(head(tail(ins)) === r)) &&
      (!(head(tail(ins)) === d)))) {
      const s2 = ((nth(2n, ins) === d) ? r : nth(2n, ins));
      return xaBeX64PpTzcntCoal(d, s, r, tail(rest), al_wrap((fuel - 1n)), singleRetP, cons([op, head(tail(ins)), s2], acc));
    } else if ((((op === 188n) || (op === 45n)) && (!(nth(1n, ins) === d)) && (!(nth(2n, ins) === d)))) {
      const sv = ((nth(3n, ins) === d) ? r : nth(3n, ins));
      const nins = (
        pairp(tail(tail(tail(tail(ins)))))
          ? [op, nth(1n, ins), nth(2n, ins), sv, nth(4n, ins)]
          : [op, nth(1n, ins), nth(2n, ins), sv]
      );
      return xaBeX64PpTzcntCoal(d, s, r, tail(rest), al_wrap((fuel - 1n)), singleRetP, cons(nins, acc));
    } else if (((op === 148n) && (!(head(tail(ins)) === r)) && (!(head(tail(ins)) === d)))) {
      const b = ((nth(2n, ins) === d) ? r : nth(2n, ins));
      const ix = ((nth(3n, ins) === d) ? r : nth(3n, ins));
      if ((ix === 4n)) {
        return null;
      } else {
        return xaBeX64PpTzcntCoal(d, s, r, tail(rest), al_wrap((fuel - 1n)), singleRetP, cons([148n, head(tail(ins)), b, ix, nth(4n, ins), nth(5n, ins)], acc));
      }
    } else {
      return null;
    }
  }
}

/** True when `xs` only uses `rcx` (1) as shift count in `(57/58/67 r)` before `rcx` dies (no other reads of `rcx` or flags). */
// local
function xaBeX64PpRcxShiftOnlyP(xs: unknown, ltM: unknown, fuel: bigint, singleRetP: unknown): unknown {
  if (((xs === null) || (fuel <= 0n))) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((op === 57n) || (op === 58n) || (op === 67n))) {
      return ((!(head(tail(ins)) === 1n)) ? xaBeX64PpConstRetP(1n, tail(xs), 8n, singleRetP) : null);
    } else if (((op === 10n) || (op === 12n) || (op === 11n) || (op === 4n))) {
      return (
        (!(head(tail(ins)) === 1n))
          ? xaBeX64PpRcxShiftOnlyP(tail(xs), ltM, al_wrap((fuel - 1n)), singleRetP)
          : null
      );
    } else if ((op === 22n)) {
      return (
        (!(head(tail(ins)) === 1n))
          ? (
            (!(nth(2n, ins) === 1n))
              ? xaBeX64PpRcxShiftOnlyP(tail(xs), ltM, al_wrap((fuel - 1n)), singleRetP)
              : null
          )
          : null
      );
    } else if (((op === 5n) || (op === 6n))) {
      return (
        al_truthy(xaBeX64PpDeadAtLblP(1n, nth(2n, ins), ltM, singleRetP))
          ? xaBeX64PpRcxShiftOnlyP(tail(xs), ltM, al_wrap((fuel - 1n)), singleRetP)
          : null
      );
    } else {
      return null;
    }
  }
}

/**
 * Skip a short prefix of instructions that do not touch GPR `r` (stopping at `(0 L)` labels, indirect transfers, or returns)
 * before an equality compare on `r`. Returns `(cons rev-prefix tail)` or nil.
 */
// local
function xaBeX64PpSkipIndep(r: unknown, xs: unknown, ltM: unknown, fuel: bigint, singleRetP: unknown, acc: unknown): unknown {
  if (((xs === null) || (fuel <= 0n))) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((op === 10n) && (head(tail(ins)) === r))) {
      return cons(acc, xs);
    } else if (((op === 51n) || (op === 191n))) {
      return xaBeX64PpSkipIndep(r, tail(xs), ltM, al_wrap((fuel - 1n)), singleRetP, cons(ins, acc));
    } else if ((((op === 5n) || (op === 6n)) &&
      al_truthy(xaBeX64PpDeadAtTgtP(r, nth(2n, ins), ltM, singleRetP)))) {
      return xaBeX64PpSkipIndep(r, tail(xs), ltM, al_wrap((fuel - 1n)), singleRetP, cons(ins, acc));
    } else if ((((op === 1n) ||
        (op === 2n) ||
        (op === 14n) ||
        (op === 22n) ||
        (op === 26n) ||
        (op === 28n) ||
        (op === 263n) ||
        (op === 38n) ||
        (op === 135n) ||
        (op === 143n) ||
        (op === 245n) ||
        (op === 261n)) &&
      (!(head(tail(ins)) === r)) &&
      (!(nth(2n, ins) === r)))) {
      return xaBeX64PpSkipIndep(r, tail(xs), ltM, al_wrap((fuel - 1n)), singleRetP, cons(ins, acc));
    } else if ((((op === 4n) || (op === 10n) || (op === 31n) || (op === 141n)) && (!(head(tail(ins)) === r)))) {
      return xaBeX64PpSkipIndep(r, tail(xs), ltM, al_wrap((fuel - 1n)), singleRetP, cons(ins, acc));
    } else if (((op === 140n) && (!(nth(2n, ins) === r)))) {
      return xaBeX64PpSkipIndep(r, tail(xs), ltM, al_wrap((fuel - 1n)), singleRetP, cons(ins, acc));
    } else {
      return null;
    }
  }
}

/**
 * Fold `(143 r b d) (31 r 65535)` (`movswq` + `and 0xffff`) when `r` is only tested for zero (`e`/`ne` -> macro-fused
 * `test r, r`) or compared for equality against 16-bit constants (`0..65535` -> signed `sext16` compare without `and`).
 * Returns `(cons emitted-rev rest)` or nil.
 */
// local
function xaBeX64PpTryU16Mask(ins: unknown, r1: unknown, ltM: unknown, singleRetP: unknown): unknown {
  const r = head(tail(ins));
  if (((r === 4n) ||
    (r === 5n) ||
    (r1 === null) ||
    (!(head(head(r1)) === 31n)) ||
    (!(head(tail(head(r1))) === r)) ||
    (!(al_equal(nth(2n, head(r1)), 65535n))) ||
    (tail(r1) === null))) {
    return null;
  } else {
    const r2 = tail(r1);
    const i2 = head(r2);
    const op2 = head(i2);
    if ((((op2 === 5n) || (op2 === 6n)) &&
      (al_equal(head(tail(i2)), "e") || al_equal(head(tail(i2)), "ne")) &&
      al_truthy(xaBeX64PpFlagsDeadP(tail(r2), 16n)) &&
      al_truthy(xaBeX64PpFlagsDeadP((ltM.get(nth(2n, i2)) ?? null), 16n)) &&
      al_truthy(xaBeX64PpDeadAtTgtP(r, nth(2n, i2), ltM, singleRetP)) &&
      al_truthy(xaBeX64PpOverwritesSoonSrP(r, tail(r2), ltM, 24n, singleRetP)))) {
      return cons([i2, [28n, r, r], ins], tail(r2));
    } else if ((((op2 === 144n) || (op2 === 39n)) &&
      (nth(3n, i2) === r) &&
      (!(nth(1n, i2) === r)) &&
      al_truthy(xaBeX64PpOverwritesSoonSrP(r, tail(r2), ltM, 40n, singleRetP)) &&
      al_truthy(xaBeX64PpFlagsDeadP(tail(r2), 16n)))) {
      return cons([i2, ins], tail(r2));
    } else {
      const sk = (
        al_truthy(xaBeX64PpFlagsDeadP(r2, 16n))
          ? xaBeX64PpSkipIndep(r, r2, ltM, 24n, singleRetP, null)
          : null
      );
      if ((sk === null)) {
        return null;
      } else {
        const preRev = head(sk);
        const c2 = tail(sk);
        const ci = head(c2);
        if ((!((head(ci) === 10n) &&
          (head(tail(ci)) === r) &&
          numberp(nth(2n, ci)) &&
          (nth(2n, ci) >= 0n) &&
          (nth(2n, ci) <= 65535n) &&
          pairp(tail(c2)) &&
          ((head(head(tail(c2))) === 5n) || (head(head(tail(c2))) === 6n)) &&
          (al_equal(head(tail(head(tail(c2)))), "e") || al_equal(head(tail(head(tail(c2)))), "ne")) &&
          al_truthy(xaBeX64PpDeadAtTgtP(r, nth(2n, head(tail(c2))), ltM, singleRetP)) &&
          al_truthy(xaBeX64PpFlagsDeadP((ltM.get(nth(2n, head(tail(c2)))) ?? null), 16n))))) {
          return null;
        } else {
          const k1 = nth(2n, ci);
          const sk1 = ((k1 >= 32768n) ? (k1 - 65536n) : k1);
          const j1 = head(tail(c2));
          const r3 = tail(tail(c2));
          const mid = xaAppendFast(preRev, [ins]);
          if ((al_truthy(xaBeX64PpOverwritesSoonSrP(r, r3, ltM, 8n, singleRetP)) &&
            al_truthy(xaBeX64PpFlagsDeadP(r3, 16n)))) {
            return cons(cons(j1, cons([10n, r, sk1], mid)), r3);
          } else if ((pairp(r3) &&
            (head(head(r3)) === 10n) &&
            (head(tail(head(r3))) === r) &&
            numberp(nth(2n, head(r3))) &&
            (nth(2n, head(r3)) >= 0n) &&
            (nth(2n, head(r3)) <= 65535n) &&
            pairp(tail(r3)) &&
            ((head(head(tail(r3))) === 5n) || (head(head(tail(r3))) === 6n)) &&
            (al_equal(head(tail(head(tail(r3)))), "e") || al_equal(head(tail(head(tail(r3)))), "ne")) &&
            al_truthy(xaBeX64PpDeadAtTgtP(r, nth(2n, head(tail(r3))), ltM, singleRetP)) &&
            al_truthy(xaBeX64PpFlagsDeadP((ltM.get(nth(2n, head(tail(r3)))) ?? null), 16n)) &&
            al_truthy(xaBeX64PpFlagsDeadP(tail(tail(r3)), 16n)) &&
            al_truthy(xaBeX64PpOverwritesSoonSrP(r, tail(tail(r3)), ltM, 16n, singleRetP)))) {
            const k2 = nth(2n, head(r3));
            const sk2 = ((k2 >= 32768n) ? (k2 - 65536n) : k2);
            const j2 = head(tail(r3));
            return cons(cons(j2, cons([10n, r, sk2], cons(j1, cons([10n, r, sk1], mid)))), tail(tail(r3)));
          } else {
            return null;
          }
        }
      }
    }
  }
}

/**
 * Post-liveness raw micro-peepholes:
 * (1) `(10 r K) (5 cc L) (12 r K)` -> `(12 r K) (5 cc L)` when `r` is dead at `L` (exact same flags on x86-64);
 * (2) `(189 d s) (1 r d)` coalesced to `(189 r s)` after `p2` removes dead shift-result copies;
 * (3) `(1 11 a) (1 a b) (24 a 11) (22 a c) (5 cc L)` -> `(1 11 b) (24 11 a) (22 11 c) (5 cc L)` when `a` dies.
 */
// local
function xaBeX64PpRawLoop(xs: unknown, ltM: unknown, align32P: unknown, singleRetP: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const op = head(ins);
    const r1 = tail(xs);
    if (((op === 10n) &&
      pairp(r1) &&
      ((head(head(r1)) === 5n) || (head(head(r1)) === 6n)) &&
      pairp(tail(r1)) &&
      (head(head(tail(r1))) === 12n) &&
      al_truthy((() => {
        const r = head(tail(ins));
        const k = nth(2n, ins);
        const j = head(r1);
        const subi = head(tail(r1));
        return (
          (head(tail(subi)) === r)
            ? (al_equal(nth(2n, subi), k) ? xaBeX64PpDeadAtLblP(r, nth(2n, j), ltM, singleRetP) : null)
            : null
        );
      })()))) {
      return xaBeX64PpRawLoop(tail(tail(r1)), ltM, align32P, singleRetP, cons(head(r1), cons(head(tail(r1)), acc)));
    } else if (((op === 189n) &&
      pairp(r1) &&
      (head(head(r1)) === 1n) &&
      (nth(2n, head(r1)) === head(tail(ins))) &&
      al_truthy((() => {
        const r = head(tail(head(r1)));
        const d = head(tail(ins));
        return (al_bool((!(r === d))) && (al_bool((!(r === 4n))) && al_bool((!(r === 5n)))));
      })()))) {
      const d = head(tail(ins));
      const s = nth(2n, ins);
      const r = head(tail(head(r1)));
      const coal = xaBeX64PpTzcntCoal(d, s, r, tail(r1), 12n, singleRetP, null);
      if ((coal === null)) {
        return xaBeX64PpRawLoop(r1, ltM, align32P, singleRetP, cons(ins, acc));
      } else {
        const acc0 = (
          ((!(d === s)) &&
            pairp(acc) &&
            (head(head(acc)) === 163n) &&
            (head(tail(head(acc))) === d) &&
            (nth(2n, head(acc)) === d))
            ? tail(acc)
            : acc
        );
        const acc1 = ((r === s) ? acc0 : cons([163n, r, r], acc0));
        return xaBeX64PpRawLoop(coal, ltM, align32P, singleRetP, cons([189n, r, s], acc1));
      }
    } else if (((op === 1n) &&
      (head(tail(ins)) === 11n) &&
      pairp(r1) &&
      (head(head(r1)) === 1n) &&
      pairp(tail(r1)) &&
      (head(head(tail(r1))) === 24n) &&
      pairp(tail(tail(r1))) &&
      (head(head(tail(tail(r1)))) === 22n) &&
      pairp(tail(tail(tail(r1)))) &&
      ((head(head(tail(tail(tail(r1))))) === 5n) || (head(head(tail(tail(tail(r1))))) === 6n)) &&
      al_truthy((() => {
        const a = nth(2n, ins);
        const b = nth(2n, head(r1));
        const subi = head(tail(r1));
        const cmpi = head(tail(tail(r1)));
        const j = head(tail(tail(tail(r1))));
        return (
          (!(a === 11n))
            ? (
              (!(b === 11n))
                ? (
                  (!(a === b))
                    ? (
                      (head(tail(head(r1))) === a)
                        ? (
                          (head(tail(subi)) === a)
                            ? (
                              (nth(2n, subi) === 11n)
                                ? (
                                  (head(tail(cmpi)) === a)
                                    ? (
                                      (!(nth(2n, cmpi) === 11n))
                                        ? (
                                          (!(nth(2n, cmpi) === a))
                                            ? (
                                              al_truthy(xaBeX64PpDeadAtLblP(a, nth(2n, j), ltM, singleRetP))
                                                ? (
                                                  al_truthy(xaBeX64PpDeadAtLblP(11n, nth(2n, j), ltM, singleRetP))
                                                    ? (
                                                      al_truthy(xaBeX64PpOverwritesSoonSrP(a, tail(tail(tail(tail(r1)))), ltM, 10n, singleRetP))
                                                        ? xaBeX64PpOverwritesSoonSrP(11n, tail(tail(tail(tail(r1)))), ltM, 10n, singleRetP)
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
      const a = nth(2n, ins);
      const b = nth(2n, head(r1));
      const cmpi = head(tail(tail(r1)));
      const j = head(tail(tail(tail(r1))));
      const rest = tail(tail(tail(tail(r1))));
      return xaBeX64PpRawLoop(rest, ltM, align32P, singleRetP, cons(j, cons([22n, 11n, nth(2n, cmpi)], cons([24n, 11n, a], cons([1n, 11n, b], acc)))));
    } else if (((op === 31n) &&
      (head(tail(ins)) === 1n) &&
      al_equal(nth(2n, ins), 63n) &&
      pairp(r1) &&
      ((head(head(r1)) === 10n) || (head(head(r1)) === 12n) || (head(head(r1)) === 22n)) &&
      al_truthy(xaBeX64PpRcxShiftOnlyP(r1, ltM, 8n, singleRetP)))) {
      return xaBeX64PpRawLoop(r1, ltM, align32P, singleRetP, acc);
    } else if (((op === 34n) &&
      al_truthy((() => {
        const k = nth(2n, ins);
        return (al_bool((k >= 1n)) && al_bool((k <= 3n)));
      })()) &&
      (!(head(tail(ins)) === 4n)) &&
      (!(head(tail(ins)) === 5n)) &&
      pairp(r1) &&
      (head(head(r1)) === 23n) &&
      (head(tail(head(r1))) === head(tail(ins))) &&
      (!(nth(2n, head(r1)) === head(tail(ins)))) &&
      (!(nth(2n, head(r1)) === 4n)) &&
      (!(nth(2n, head(r1)) === 5n)) &&
      pairp(tail(r1)) &&
      (head(head(tail(r1))) === 21n))) {
      return xaBeX64PpRawLoop(tail(r1), ltM, align32P, singleRetP, cons([148n, head(tail(ins)), nth(2n, head(r1)), head(tail(ins)), nth(2n, ins), 0n], acc));
    } else if (((op === 1n) &&
      (nth(2n, ins) === 11n) &&
      (!(head(tail(ins)) === 11n)) &&
      (!(head(tail(ins)) === 4n)) &&
      (!(head(tail(ins)) === 5n)) &&
      pairp(r1) &&
      (head(head(r1)) === 33n) &&
      (head(tail(head(r1))) === head(tail(ins))) &&
      al_equal(nth(2n, head(r1)), -1n) &&
      pairp(tail(r1)) &&
      (head(head(tail(r1))) === 190n) &&
      (nth(3n, head(tail(r1))) === head(tail(ins))) &&
      (!(nth(1n, head(tail(r1))) === head(tail(ins)))) &&
      (!(nth(2n, head(tail(r1))) === head(tail(ins)))) &&
      (!(nth(1n, head(tail(r1))) === 11n)) &&
      (!(nth(2n, head(tail(r1))) === 11n)) &&
      al_truthy(xaBeX64PpOverwritesSoonSrP(head(tail(ins)), tail(tail(r1)), ltM, 8n, singleRetP)) &&
      al_truthy(xaBeX64PpOverwritesSoonSrP(11n, tail(tail(r1)), ltM, 8n, singleRetP)))) {
      const rmw = head(tail(r1));
      const aop = nth(5n, rmw);
      const inv = (
        ((aop === 23n) || (aop === 24n) || (aop === 25n) || (aop === 26n) || (aop === 27n))
          ? [62n, 11n]
          : [33n, 11n, -1n]
      );
      return xaBeX64PpRawLoop(tail(tail(r1)), ltM, align32P, singleRetP, cons([190n, nth(1n, rmw), nth(2n, rmw), 11n, nth(4n, rmw), aop], cons(inv, acc)));
    } else if (((op === 143n) && (!(xaBeX64PpTryU16Mask(ins, r1, ltM, singleRetP) === null)))) {
      const m = xaBeX64PpTryU16Mask(ins, r1, ltM, singleRetP);
      return xaBeX64PpRawLoop(tail(m), ltM, align32P, singleRetP, append(head(m), acc));
    } else if (((op === 34n) && (!(xaBeX64PpTryShlLea(ins, r1, acc, ltM) === null)))) {
      const m = xaBeX64PpTryShlLea(ins, r1, acc, ltM);
      return xaBeX64PpRawLoop(nth(2n, m), ltM, align32P, singleRetP, append(nth(0n, m), nth(1n, m)));
    } else if ((al_truthy(align32P) &&
      (op === 51n) &&
      pairp(acc) &&
      al_truthy((() => {
        const pop = head(head(acc));
        return (
          al_bool((pop === 7n)) ||
          (al_bool((pop === 8n)) || (al_bool((pop === 21n)) || al_bool((pop === 75n))))
        );
      })()) &&
      pairp(r1) &&
      (head(head(r1)) === 0n) &&
      al_truthy(xaBeX64PpTightLoopP(nth(1n, head(r1)), tail(r1), 42n)))) {
      return xaBeX64PpRawLoop(r1, ltM, align32P, singleRetP, cons([191n], acc));
    } else if (((op === 3n) &&
      (nth(1n, ins) === 5n) &&
      (nth(2n, ins) < -8n) &&
      (!(nth(3n, ins) === 4n)) &&
      (!(nth(3n, ins) === 5n)) &&
      pairp(r1) &&
      (head(head(r1)) === 2n) &&
      (nth(2n, head(r1)) === 5n) &&
      (nth(3n, head(r1)) === nth(2n, ins)) &&
      (!(head(tail(head(r1))) === 4n)) &&
      (!(head(tail(head(r1))) === 5n)))) {
      const d = head(tail(head(r1)));
      const s = nth(3n, ins);
      return xaBeX64PpRawLoop(tail(r1), ltM, align32P, singleRetP, ((d === s) ? cons(ins, acc) : cons([1n, d, s], cons(ins, acc))));
    } else if (((op === 142n) &&
      (nth(1n, ins) === 5n) &&
      (nth(2n, ins) < -8n) &&
      pairp(r1) &&
      (head(head(r1)) === 2n) &&
      (nth(2n, head(r1)) === 5n) &&
      (nth(3n, head(r1)) === nth(2n, ins)) &&
      (!(head(tail(head(r1))) === 4n)) &&
      (!(head(tail(head(r1))) === 5n)))) {
      const d = head(tail(head(r1)));
      const k = nth(3n, ins);
      const rep = ((al_equal(k, 0n) && al_truthy(xaBeX64PpFlagsDeadP(tail(r1), 16n))) ? [163n, d, d] : [4n, d, k]);
      return xaBeX64PpRawLoop(tail(r1), ltM, align32P, singleRetP, cons(rep, cons(ins, acc)));
    } else if (((op === 4n) &&
      numberp(nth(2n, ins)) &&
      (nth(2n, ins) > 0n) &&
      (nth(2n, ins) <= 9223372036854775807n) &&
      pairp(r1) &&
      (head(head(r1)) === 28n) &&
      (head(tail(head(r1))) === head(tail(ins))) &&
      (nth(2n, head(r1)) === head(tail(ins))) &&
      pairp(tail(r1)) &&
      ((head(head(tail(r1))) === 5n) || (head(head(tail(r1))) === 6n)) &&
      al_truthy((() => {
        const cc = head(tail(head(tail(r1))));
        return (al_equal(cc, "le") || (al_equal(cc, "l") || (al_equal(cc, "e") || al_equal(cc, "s"))));
      })()) &&
      al_truthy(xaBeX64PpFlagsDeadP(tail(tail(r1)), 16n)))) {
      return xaBeX64PpRawLoop(tail(tail(r1)), ltM, align32P, singleRetP, cons(ins, acc));
    } else if (((op === 2n) &&
      (!(head(tail(ins)) === 4n)) &&
      (!(head(tail(ins)) === 5n)) &&
      (nth(2n, ins) === 5n) &&
      (nth(3n, ins) < -8n) &&
      pairp(r1) &&
      (head(head(r1)) === 12n) &&
      (head(tail(head(r1))) === head(tail(ins))) &&
      pairp(tail(r1)) &&
      (head(head(tail(r1))) === 3n) &&
      (nth(1n, head(tail(r1))) === 5n) &&
      (nth(3n, head(tail(r1))) === head(tail(ins))) &&
      (!(nth(2n, head(tail(r1))) === nth(3n, ins))) &&
      pairp(tail(tail(r1))) &&
      al_equal(head(tail(tail(r1))), ins) &&
      pairp(tail(tail(tail(r1)))) &&
      (head(head(tail(tail(tail(r1))))) === 12n) &&
      (head(tail(head(tail(tail(tail(r1)))))) === head(tail(ins))) &&
      pairp(tail(tail(tail(tail(r1))))) &&
      (head(head(tail(tail(tail(tail(r1)))))) === 3n) &&
      (nth(1n, head(tail(tail(tail(tail(r1)))))) === 5n) &&
      (nth(3n, head(tail(tail(tail(tail(r1)))))) === head(tail(ins))) &&
      (!(nth(2n, head(tail(tail(tail(tail(r1)))))) === nth(3n, ins))))) {
      const r = head(tail(ins));
      const k1 = nth(2n, head(r1));
      const st1 = head(tail(r1));
      const k2 = nth(2n, head(tail(tail(tail(r1)))));
      const st2 = head(tail(tail(tail(tail(r1)))));
      const rest2 = tail(tail(tail(tail(tail(r1)))));
      const dk12 = (k2 - k1);
      const has3 = (
        pairp(rest2) &&
        (
          al_equal(head(rest2), ins) &&
          (
            pairp(tail(rest2)) &&
            (
              al_bool((head(head(tail(rest2))) === 12n)) &&
              (
                al_bool((head(tail(head(tail(rest2)))) === r)) &&
                (
                  pairp(tail(tail(rest2))) &&
                  (
                    al_bool((head(head(tail(tail(rest2)))) === 3n)) &&
                    (
                      al_bool((nth(1n, head(tail(tail(rest2)))) === 5n)) &&
                      (
                        al_bool((nth(3n, head(tail(tail(rest2)))) === r)) &&
                        al_bool((!(nth(2n, head(tail(tail(rest2)))) === nth(3n, ins))))
                      )
                    )
                  )
                )
              )
            )
          )
        )
      );
      const k3 = (al_truthy(has3) ? nth(2n, head(tail(rest2))) : 0n);
      const dk23 = (k3 - k2);
      if ((al_truthy(has3) &&
        al_truthy(xaBeX64I32Fits(dk12)) &&
        al_truthy(xaBeX64I32Fits(dk23)) &&
        al_truthy(xaBeX64PpFlagsDeadP(tail(tail(tail(rest2))), 16n)))) {
        return xaBeX64PpRawLoop(tail(tail(tail(rest2))), ltM, align32P, singleRetP, cons(
          head(tail(tail(rest2))),
          cons([12n, r, dk23], cons(st2, cons([12n, r, dk12], cons(st1, cons(head(r1), cons(ins, acc))))))
        ));
      } else if ((al_truthy(xaBeX64I32Fits(dk12)) && al_truthy(xaBeX64PpFlagsDeadP(rest2, 16n)))) {
        return xaBeX64PpRawLoop(rest2, ltM, align32P, singleRetP, cons(st2, cons([12n, r, dk12], cons(st1, cons(head(r1), cons(ins, acc))))));
      } else {
        return xaBeX64PpRawLoop(r1, ltM, align32P, singleRetP, cons(ins, acc));
      }
    } else {
      const m = xaBeX64PpTryR2(ins, r1, ltM, singleRetP);
      if ((!(m === null))) {
        return xaBeX64PpRawLoop(tail(m), ltM, align32P, singleRetP, append(head(m), acc));
      } else {
        return xaBeX64PpRawLoop(r1, ltM, align32P, singleRetP, cons(ins, acc));
      }
    }
  }
}

/**
 * Post-liveness fold of `(34 d k)` (k in 1..3) + `(11 d imm)` / `(14 t d imm)` + optional `(2 tmp 5 off)` +
 * `(148 dst b idx 0 d2)` into one scaled `lea-sib` when `d` and flags are dead after. Also coalesces an identical
 * preceding stack reload `(2 d 5 off)` in `acc` with `(2 tmp 5 off)`. Returns `(list rev-out new-acc rest)`.
 */
// local
function xaBeX64PpTryShlLea(ins: unknown, r1: unknown, acc: unknown, ltM: unknown): unknown {
  const d = head(tail(ins));
  const k = nth(2n, ins);
  if (((r1 === null) ||
    (tail(r1) === null) ||
    (!numberp(k)) ||
    (k < 1n) ||
    (k > 3n) ||
    (d === 4n) ||
    (d === 5n))) {
    return null;
  } else {
    const ins1 = head(r1);
    const op1 = head(ins1);
    if ((!(((op1 === 11n) && (head(tail(ins1)) === d)) ||
      ((op1 === 14n) &&
        (nth(2n, ins1) === d) &&
        (!(head(tail(ins1)) === 4n)) &&
        (!(head(tail(ins1)) === 5n)))))) {
      return null;
    } else {
      const treg = head(tail(ins1));
      const imm = ((op1 === 11n) ? nth(2n, ins1) : nth(3n, ins1));
      const m1 = head(tail(r1));
      const skipLd = (
        al_bool((head(m1) === 2n)) &&
        (
          al_bool((nth(2n, m1) === 5n)) &&
          (
            al_bool((!(head(tail(m1)) === d))) &&
            (
              al_bool((!(head(tail(m1)) === treg))) &&
              (pairp(tail(tail(r1))) && al_bool((head(head(tail(tail(r1)))) === 148n)))
            )
          )
        )
      );
      const ins2 = (al_truthy(skipLd) ? head(tail(tail(r1))) : m1);
      const r3 = (al_truthy(skipLd) ? tail(tail(tail(r1))) : tail(tail(r1)));
      if ((!((head(ins2) === 148n) && (nth(4n, ins2) === 0n)))) {
        return null;
      } else {
        const dst = nth(1n, ins2);
        const b = nth(2n, ins2);
        const i = nth(3n, ins2);
        const sum_2 = (imm + nth(5n, ins2));
        const other = (((i === treg) && (!(b === treg)) && (!(b === d))) ? b : (((b === treg) && (!(i === treg)) && (!(i === d))) ? i : -1n));
        const sameSlot = (
          al_truthy(skipLd)
            ? (
              pairp(acc) &&
              (
                al_bool((head(head(acc)) === 2n)) &&
                (
                  al_bool((head(tail(head(acc))) === d)) &&
                  (
                    al_bool((nth(2n, head(acc)) === 5n)) &&
                    (
                      al_bool((nth(3n, head(acc)) === nth(3n, m1))) &&
                      (al_bool((!(head(tail(m1)) === 4n))) && al_bool((!(head(tail(m1)) === 5n))))
                    )
                  )
                )
              )
            )
            : null
        );
        if (((other >= 0n) &&
          al_truthy(xaBeX64I32Fits(sum_2)) &&
          (!((other === 5n) && (sum_2 < 0n))) &&
          ((!al_truthy(skipLd)) || ((!(head(tail(m1)) === other)) && (!(head(tail(m1)) === dst)))) &&
          ((dst === d) || al_truthy(xaBeX64PpOverwritesSoonP(d, r3, ltM, 8n))) &&
          ((treg === d) || (dst === treg) || al_truthy(xaBeX64PpOverwritesSoonP(treg, r3, ltM, 8n))) &&
          al_truthy(xaBeX64PpFlagsDeadP(r3, 16n)))) {
          if (al_truthy(sameSlot)) {
            return [[[148n, dst, other, head(tail(m1)), k, sum_2], m1], tail(acc), r3];
          } else {
            const nlea = [148n, dst, other, d, k, sum_2];
            return [(al_truthy(skipLd) ? [nlea, m1] : [nlea]), acc, r3];
          }
        } else {
          return null;
        }
      }
    }
  }
}

/** Emit 4-lane scalar fold of already-prepped 256-bit `pipe-y` via `hi-y`/`t-y`/`k-out`, prepended onto reversed `acc`. */
export function xaBeX64LfEmitFold4(pipeY: unknown, hiY: unknown, tY: unknown, kOut: unknown, fold: unknown, acc: unknown): unknown {
  const a1 = xaRevPrepend(fold, cons([260n, kOut, pipeY], cons([258n, hiY, pipeY, 1n], acc)));
  const a2 = xaRevPrepend(fold, cons([260n, kOut, tY], cons([255n, tY, pipeY, 238n], a1)));
  const a3 = xaRevPrepend(fold, cons([260n, kOut, hiY], a2));
  return xaRevPrepend(fold, cons([260n, kOut, tY], cons([255n, tY, hiY, 238n], a3)));
}

/** Build 4 forward scalar lane lists loading `[base + u-idx + disp + 32 + 8*j]` followed by `lane0`. */
// local
function xaBeX64LfScLanes(dst: unknown, base: unknown, uIdx: unknown, disp: unknown, lane0: unknown, j: bigint, acc: unknown): unknown {
  if ((j < 0n)) {
    return acc;
  } else {
    return xaBeX64LfScLanes(dst, base, uIdx, disp, lane0, al_wrap((j - 1n)), cons(cons([187n, dst, base, uIdx, (disp + al_wrap((32n + al_wrap((8n * j)))))], lane0), acc));
  }
}

/** True when scalar fold instruction list `xs` contains an integer multiply (`op 37` or `op 77`). */
export function xaBeX64LfHasMulP(xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (((head(head(xs)) === 37n) || (head(head(xs)) === 77n))) {
    return true;
  } else {
    return xaBeX64LfHasMulP(tail(xs));
  }
}

/** Build 4 forward lane extract+fold lists for prepped Mode-4 vector `py` via `hi`/`ty`/`k-out`. */
// local
function xaBeX64LfFoldLanes(py: unknown, hi: unknown, ty: unknown, kOut: unknown, fold: unknown): unknown {
  return [
    cons([258n, hi, py, 1n], cons([260n, kOut, py], fold)),
    cons([255n, ty, py, 238n], cons([260n, kOut, ty], fold)),
    cons([260n, kOut, hi], fold),
    cons([255n, ty, hi, 238n], cons([260n, kOut, ty], fold))
  ];
}

/**
 * Emit one pure-AVX2 Mode-4 pipeline step: load `[base+u-idx+ndisp]` and interleave `prep-fwd` (writing disjoint `pdst`)
 * with folding `psrc`.
 */
// local
function xaBeX64LfPipeStep(base: unknown, uIdx: unknown, ndisp: unknown, prepFwd: unknown, psrc: unknown, hi: unknown, ty: unknown, kOut: unknown, fold: unknown, acc: unknown): unknown {
  return xaBeX64AvxInterleave(
    xaBeX64LfFoldLanes(psrc, hi, ty, kOut, fold),
    prepFwd,
    4n,
    cons([210n, 0n, base, uIdx, ndisp, 0n, 3n], acc)
  );
}

/** Build Hybrid Mode 4 (64 B/iter: 1-stage software-pipelined 4-lane AVX2 + 4 interleaved scalar lanes), or nil. */
export function xaBeX64LfBuildHyb64(lh: unknown, lf: unknown, uIdx: unknown, lim2: unknown, pins: unknown, n2: unknown, tdag: unknown, u1: unknown, origRev: unknown, cmod: unknown): unknown {
  const kind = nth(0n, lf);
  const cnt = nth(1n, lf);
  const lim = nth(2n, lf);
  const idxR = nth(3n, lf);
  const step = nth(4n, lf);
  const base = nth(5n, lf);
  const disp = nth(6n, lf);
  const invConsts = nth(8n, lf);
  const kOut = nth(9n, lf);
  const kTid = nth(10n, lf);
  const fold = nth(11n, lf);
  const dst = nth(15n, lf);
  const lane0 = nth(16n, lf);
  const pipeY = n2;
  const hiY = al_wrap((n2 + 1n));
  const tY = al_wrap((n2 + 2n));
  const fys = tail(xaBeX64AvxFreeList(al_wrap((n2 + 3n)), null));
  const loc0 = i64VecSet(new Array(al_idx(al_len(tdag))).fill(-1n), 0n, 0n);
  const dr = xaBeX64AvxEmitV256Loop(
    1n,
    al_len(tdag),
    tdag,
    null,
    u1,
    new Array(al_idx(1n)).fill(0n),
    loc0,
    pins,
    null,
    null,
    fys,
    null
  );
  if ((dr === null)) {
    return null;
  } else {
    const prepRev = xaBeX64AvxRetargetY(nth(4n, dr), al_vec_ref(nth(0n, dr), kTid), pipeY);
    const al = xaBeX64AvxAllocLbls(3n, cmod, null);
    const ls = head(al);
    const cm1 = tail(al);
    const lVec = nth(0n, ls);
    const lSc = nth(1n, ls);
    const lDone = nth(2n, ls);
    const p0 = cons(
      [5n, "ge", lSc],
      cons((al_eq(kind, sym("jl-r")) ? [22n, cnt, lim] : [10n, cnt, lim]), [[0n, lh]])
    );
    const p1 = (
      al_eq(kind, sym("jl-r"))
        ? cons([5n, "o", lSc], cons([11n, uIdx, step], cons([1n, uIdx, lim], p0)))
        : p0
    );
    const p2 = cons(
      [5n, "l", lSc],
      cons(
        [10n, uIdx, al_wrap((4n * step))],
        cons(
          [5n, "o", lSc],
          cons([24n, uIdx, cnt], cons((al_eq(kind, sym("jl-r")) ? [1n, uIdx, lim] : [4n, uIdx, lim]), p1))
        )
      )
    );
    const p2b = (
      al_eq(kind, sym("jl-r"))
        ? cons([5n, "o", lSc], cons([12n, lim2, al_wrap((2n * step))], cons([1n, lim2, lim], p2)))
        : p2
    );
    const p3 = cons([5n, "e", lSc], cons([28n, uIdx, uIdx], cons([16n, uIdx, "rt_has_avx2_fma"], p2b)));
    const p4 = xaBeX64AvxEmitV256Masks(
      pins,
      xaBeX64AvxEmitConsts(invConsts, 0n, al_vec_ref(pins, 0n), al_vec_ref(pins, 1n), uIdx, p3)
    );
    const p5 = ((step === 256n) ? cons([36n, uIdx, 3n], cons([1n, uIdx, cnt], p4)) : cons([1n, uIdx, cnt], p4));
    const p6 = xaAppendFast(prepRev, cons([210n, 0n, base, uIdx, disp, 0n, 3n], p5));
    const b0 = cons([210n, 0n, base, uIdx, (disp + 64n), 0n, 3n], cons([0n, lVec], cons([191n], p6)));
    const b1 = xaBeX64LfEmitFold4(pipeY, hiY, tY, kOut, fold, b0);
    const b2 = xaBeX64AvxInterleave(
      xaBeX64LfScLanes(dst, base, uIdx, disp, lane0, 3n, null),
      reverse(prepRev),
      4n,
      b1
    );
    const b3 = cons(
      [5n, "l", lVec],
      cons(
        (al_eq(kind, sym("jl-r")) ? [22n, cnt, lim2] : [10n, cnt, (lim - al_wrap((2n * step)))]),
        cons([11n, cnt, al_wrap((2n * step))], cons([11n, uIdx, 64n], b2))
      )
    );
    const e0 = xaBeX64LfEmitFold4(pipeY, hiY, tY, kOut, fold, b3);
    const e1 = cons([11n, cnt, step], cons([105n], e0));
    const e2 = ((idxR >= 0n) ? cons([36n, idxR, 3n], cons([1n, idxR, cnt], e1)) : e1);
    const e3 = cons([5n, "ge", lDone], cons((al_eq(kind, sym("jl-r")) ? [22n, cnt, lim] : [10n, cnt, lim]), e2));
    const sc = cons([0n, lSc], xaAppendFast(xaBeX64AvxRetargetSc(origRev, lSc), [[0n, lDone]]));
    return cons(xaRevPrepend(e3, sc), cm1);
  }
}

/** Build pure-AVX2 1-stage ping-pong 64 B/iter Mode-4 loop (`pa`/`pb` disjoint ping-pong, zero extra scalar multiplies), or nil. */
export function xaBeX64LfBuildPipe64(lh: unknown, lf: unknown, uIdx: unknown, pins: unknown, n2: unknown, tdag: unknown, u1: unknown, origRev: unknown, cmod: unknown): unknown {
  const kind = nth(0n, lf);
  const cnt = nth(1n, lf);
  const lim = nth(2n, lf);
  const idxR = nth(3n, lf);
  const step = nth(4n, lf);
  const base = nth(5n, lf);
  const disp = nth(6n, lf);
  const invConsts = nth(8n, lf);
  const kOut = nth(9n, lf);
  const kTid = nth(10n, lf);
  const fold = nth(11n, lf);
  const pa = n2;
  const pb = al_wrap((n2 + 1n));
  const hi = al_wrap((n2 + 2n));
  const ty = al_wrap((n2 + 3n));
  const fys = tail(xaBeX64AvxFreeList(al_wrap((n2 + 4n)), null));
  const loc0 = i64VecSet(new Array(al_idx(al_len(tdag))).fill(-1n), 0n, 0n);
  const dr = xaBeX64AvxEmitV256Loop(
    1n,
    al_len(tdag),
    tdag,
    null,
    u1,
    new Array(al_idx(1n)).fill(0n),
    loc0,
    pins,
    null,
    null,
    fys,
    null
  );
  if ((dr === null)) {
    return null;
  } else {
    const resY = al_vec_ref(nth(0n, dr), kTid);
    const paRev = xaBeX64AvxRetargetY(nth(4n, dr), resY, pa);
    const pbRev = xaBeX64AvxRetargetY(nth(4n, dr), resY, pb);
    const paFwd = reverse(paRev);
    const pbFwd = reverse(pbRev);
    const al = xaBeX64AvxAllocLbls(3n, cmod, null);
    const ls = head(al);
    const cm1 = tail(al);
    const lVec = nth(0n, ls);
    const lSc = nth(1n, ls);
    const lDone = nth(2n, ls);
    const p0 = cons(
      [5n, "ge", lSc],
      cons((al_eq(kind, sym("jl-r")) ? [22n, cnt, lim] : [10n, cnt, lim]), [[0n, lh]])
    );
    const p1 = (
      al_eq(kind, sym("jl-r"))
        ? cons([5n, "o", lSc], cons([11n, uIdx, al_wrap((2n * step))], cons([1n, uIdx, lim], p0)))
        : p0
    );
    const p2 = cons(
      [5n, "l", lSc],
      cons(
        [10n, uIdx, al_wrap((6n * step))],
        cons(
          [5n, "o", lSc],
          cons([24n, uIdx, cnt], cons((al_eq(kind, sym("jl-r")) ? [1n, uIdx, lim] : [4n, uIdx, lim]), p1))
        )
      )
    );
    const p3 = cons([5n, "e", lSc], cons([28n, uIdx, uIdx], cons([16n, uIdx, "rt_has_avx2_fma"], p2)));
    const p4 = xaBeX64AvxEmitV256Masks(
      pins,
      xaBeX64AvxEmitConsts(invConsts, 0n, al_vec_ref(pins, 0n), al_vec_ref(pins, 1n), uIdx, p3)
    );
    const p5 = cons(
      [11n, cnt, al_wrap((2n * step))],
      ((step === 256n) ? cons([36n, uIdx, 3n], cons([1n, uIdx, cnt], p4)) : cons([1n, uIdx, cnt], p4))
    );
    const p6 = xaAppendFast(paRev, cons([210n, 0n, base, uIdx, disp, 0n, 3n], p5));
    const b0 = cons([0n, lVec], cons([191n], p6));
    const b1 = xaBeX64LfPipeStep(base, uIdx, (disp + 32n), pbFwd, pa, hi, ty, kOut, fold, b0);
    const b2 = xaBeX64LfPipeStep(base, uIdx, (disp + 64n), paFwd, pb, hi, ty, kOut, fold, b1);
    const b3 = cons(
      [5n, "l", lVec],
      cons(
        (al_eq(kind, sym("jl-r")) ? [22n, cnt, lim] : [10n, cnt, lim]),
        cons([11n, cnt, al_wrap((2n * step))], cons([11n, uIdx, 64n], b2))
      )
    );
    const e0 = xaBeX64LfEmitFold4(pa, hi, ty, kOut, fold, b3);
    const e1 = cons([12n, cnt, step], cons([105n], e0));
    const e2 = ((idxR >= 0n) ? cons([36n, idxR, 3n], cons([1n, idxR, cnt], e1)) : e1);
    const e3 = cons([5n, "ge", lDone], cons((al_eq(kind, sym("jl-r")) ? [22n, cnt, lim] : [10n, cnt, lim]), e2));
    const sc = cons([0n, lSc], xaAppendFast(xaBeX64AvxRetargetSc(origRev, lSc), [[0n, lDone]]));
    return cons(xaRevPrepend(e3, sc), cm1);
  }
}

