// [Alien pure view (ts) | 157 fns, 0 structs | 0 effectful]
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
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Straight-line proof that caller-saved GPR `r` (`0..7`) is overwritten before read at the start of `xs` (never crosses branches/calls/labels). */
// local
function xaBeA64SwRegDeadBodyP(xs: unknown, r: unknown, fuel: unknown): unknown {
  if (((xs === null) || (fuel <= 0n))) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (al_truthy(xaBeA64PeepKillsGprP(ins, r))) {
      return true;
    } else if (al_truthy((() => {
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
    })())) {
      return null;
    } else if (al_truthy(xaBeA64PeepNotReadsGprP(ins, r))) {
      return xaBeA64SwRegDeadBodyP(tail(xs), r, al_wrap((fuel - 1n)));
    } else {
      return null;
    }
  }
}

/** Skip leading labels at a target tail and test whether caller-saved GPR `r` is overwritten before any read. */
// local
function xaBeA64SwRegDeadAtP(xs: unknown, r: unknown): unknown {
  const body = xaBeA64PeepFirstNonlblTail(xs);
  if ((body === null)) {
    return null;
  } else {
    return xaBeA64SwRegDeadBodyP(body, r, 8n);
  }
}

/** Return true if any restore `(mov-rr _ s)` in `rs` reads GPR `r`. */
// local
function xaBeA64SwRestoresReadP(rs: unknown, r: unknown): unknown {
  if ((rs === null)) {
    return null;
  } else if ((al_eq(head(head(rs)), sym("mov-rr")) && (nth(2n, head(rs)) === r))) {
    return true;
  } else {
    return xaBeA64SwRestoresReadP(tail(rs), r);
  }
}

/** Drop dead caller-saved (`x0..x7`) rename restores whose destination is proven overwritten before read at `target-xs`. */
// local
function xaBeA64SwPruneRestores(rs: unknown, targetXs: unknown, acc: unknown): unknown {
  if ((rs === null)) {
    return reverse(acc);
  } else if ((targetXs === null)) {
    return xaAppendFast(reverse(acc), rs);
  } else {
    const ins = head(rs);
    const r1 = tail(rs);
    if ((al_eq(head(ins), sym("mov-rr")) &&
      (nth(1n, ins) >= 0n) &&
      (nth(1n, ins) <= 7n) &&
      (!(al_truthy(xaBeA64SwRestoresReadP(r1, nth(1n, ins))))) &&
      al_truthy(xaBeA64SwRegDeadAtP(targetXs, nth(1n, ins))))) {
      return xaBeA64SwPruneRestores(r1, targetXs, acc);
    } else {
      return xaBeA64SwPruneRestores(r1, targetXs, cons(ins, acc));
    }
  }
}

/**
 * Emit rewritten hoisted prefix, shared `.Lsw_*` / `.Lswp_*` direct, split, 2-way, inverted-split, and framed stubs.
 * If a `'framed` branch targets `rem-lbl` (with identical `restores`), it jumps directly to shared `fall-lbl` on `pro`.
 */
export function xaBeA64SwRewritePfx(xs: unknown, pro: unknown, remLbl: unknown, fallLbl: unknown, fallRestores: unknown, fullRest: unknown, stubLblM: unknown, hrefM: unknown, cmod: unknown, pfxAcc: unknown, stubsAcc: unknown): unknown {
  if ((xs === null)) {
    return [reverse(pfxAcc), reverse(stubsAcc), hrefM, cmod];
  } else {
    const it = head(xs);
    if (al_eq(head(it), sym("sw-br"))) {
      const brIns = nth(1n, it);
      const tgt = nth(2n, it);
      const stub = nth(3n, it);
      const stag = (pairp(stub) ? head(stub) : null);
      const hc = (hrefM.get(tgt) ?? null);
      const href1 = (
        al_eq(stag, sym("framed"))
          ? hrefM
          : mapPut(hrefM, tgt, ((hc === null) ? 1n : al_wrap((hc + 1n))))
      );
      if (al_eq(stag, sym("framed"))) {
        if (((!(remLbl === null)) &&
          (!(fallLbl === null)) &&
          al_equal(nth(1n, stub), remLbl) &&
          al_equal(nth(2n, stub), fallRestores))) {
          return xaBeA64SwRewritePfx(tail(xs), pro, remLbl, fallLbl, fallRestores, fullRest, stubLblM, href1, cmod, cons(xaBeA64SwRetargetBr(brIns, fallLbl), pfxAcc), stubsAcc);
        } else {
          const lp = xaCmodLabel(".Lswp_", cmod);
          const plbl = head(lp);
          const cmod1 = tail(lp);
          const rm1 = xaBeA64SwPruneRestores(nth(2n, stub), xaBeA64SwFindLblTail(fullRest, nth(1n, stub)), null);
          const st1 = cons(
            [sym("b"), nth(1n, stub)],
            xaRevPrepend(rm1, xaRevPrepend(pro, cons([sym("lbl"), plbl], stubsAcc)))
          );
          return xaBeA64SwRewritePfx(tail(xs), pro, remLbl, fallLbl, fallRestores, fullRest, stubLblM, href1, cmod1, cons(xaBeA64SwRetargetBr(brIns, plbl), pfxAcc), st1);
        }
      } else if (al_eq(stag, sym("split"))) {
        const lp = xaCmodLabel(".Lsw_", cmod);
        const slbl = head(lp);
        const cmod1 = tail(lp);
        const lp2 = xaCmodLabel(".Lswp_", cmod1);
        const plbl = head(lp2);
        const cmod2 = tail(lp2);
        const rm1 = xaBeA64SwPruneRestores(nth(5n, stub), xaBeA64SwFindLblTail(fullRest, nth(3n, stub)), null);
        const st1 = xaRevPrepend(
          nth(4n, stub),
          cons(
            xaBeA64SwRetargetBr(nth(2n, stub), plbl),
            xaRevPrepend(nth(1n, stub), cons([sym("lbl"), slbl], stubsAcc))
          )
        );
        const st2 = cons([sym("b"), nth(3n, stub)], xaRevPrepend(rm1, xaRevPrepend(pro, cons([sym("lbl"), plbl], st1))));
        return xaBeA64SwRewritePfx(tail(xs), pro, remLbl, fallLbl, fallRestores, fullRest, stubLblM, href1, cmod2, cons(xaBeA64SwRetargetBr(brIns, slbl), pfxAcc), st2);
      } else if (al_eq(stag, sym("exit2"))) {
        const lp = xaCmodLabel(".Lsw_", cmod);
        const slbl = head(lp);
        const cmod1 = tail(lp);
        const em = xaBeA64SwEmitSteps(nth(1n, stub), pro, cmod1, new Map(), [[sym("lbl"), slbl]], stubsAcc);
        const st1 = xaRevPrepend(nth(2n, stub), nth(0n, em));
        const sa1 = xaAppendFast(st1, nth(1n, em));
        return xaBeA64SwRewritePfx(tail(xs), pro, remLbl, fallLbl, fallRestores, fullRest, stubLblM, href1, nth(2n, em), cons(xaBeA64SwRetargetBr(brIns, slbl), pfxAcc), sa1);
      } else if (al_eq(stag, sym("inv-split"))) {
        const lp = xaCmodLabel(".Lsw_", cmod);
        const slbl = head(lp);
        const cmod1 = tail(lp);
        const lp2 = xaCmodLabel(".Lswp_", cmod1);
        const plbl = head(lp2);
        const cmod2 = tail(lp2);
        const rm1 = xaBeA64SwPruneRestores(nth(3n, stub), xaBeA64SwFindLblTail(fullRest, nth(1n, stub)), null);
        const em = xaBeA64SwEmitSteps(nth(2n, stub), pro, cmod2, new Map(), [[sym("lbl"), slbl]], stubsAcc);
        const st1 = cons([sym("b"), plbl], nth(0n, em));
        const sa1 = xaAppendFast(st1, nth(1n, em));
        const sa2 = cons([sym("b"), nth(1n, stub)], xaRevPrepend(rm1, xaRevPrepend(pro, cons([sym("lbl"), plbl], sa1))));
        return xaBeA64SwRewritePfx(tail(xs), pro, remLbl, fallLbl, fallRestores, fullRest, stubLblM, href1, nth(2n, em), cons(xaBeA64SwRetargetBr(brIns, slbl), pfxAcc), sa2);
      } else {
        const key = cons(tgt, stub);
        if (stubLblM.has(key)) {
          return xaBeA64SwRewritePfx(tail(xs), pro, remLbl, fallLbl, fallRestores, fullRest, stubLblM, href1, cmod, cons(xaBeA64SwRetargetBr(brIns, (stubLblM.get(key) ?? null)), pfxAcc), stubsAcc);
        } else {
          const lp = xaCmodLabel(".Lsw_", cmod);
          const slbl = head(lp);
          const cmod1 = tail(lp);
          const st1 = xaRevPrepend(stub, cons([sym("lbl"), slbl], stubsAcc));
          return xaBeA64SwRewritePfx(tail(xs), pro, remLbl, fallLbl, fallRestores, fullRest, mapPut(stubLblM, key, slbl), href1, cmod1, cons(xaBeA64SwRetargetBr(brIns, slbl), pfxAcc), st1);
        }
      }
    } else {
      return xaBeA64SwRewritePfx(tail(xs), pro, remLbl, fallLbl, fallRestores, fullRest, stubLblM, hrefM, cmod, cons(it, pfxAcc), stubsAcc);
    }
  }
}

/** Build the set of original exit labels rendered completely dead after hoisting (all refs hoisted, no fall-in, no inner lbl). */
export function xaBeA64SwDeadLbls(ks: unknown, hrefM: unknown, refM: unknown, fallM: unknown, cleanM: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const l = head(ks);
    const hc = (hrefM.get(l) ?? null);
    const rc = (refM.get(l) ?? null);
    const eb = (cleanM.get(l) ?? null);
    return xaBeA64SwDeadLbls(tail(ks), hrefM, refM, fallM, cleanM, (
      (al_truthy(xaBeA64PeepLocalLblP(l)) &&
        (!fallM.has(l)) &&
        (!(eb === null)) &&
        (al_eq(nth(0n, eb), sym("ret")) ||
          al_eq(nth(0n, eb), sym("tail")) ||
          al_eq(nth(0n, eb), sym("trap"))) &&
        (!(al_truthy(nth(4n, eb)))) &&
        (!(hc === null)) &&
        (!(rc === null)) &&
        (hc === rc))
        ? mapPut(acc, l, true)
        : acc
    ));
  }
}

/** Strip completely dead single-block exit bodies for labels in `dead-m` from `rem`, stopping before any other `(lbl ...)`. */
export function xaBeA64SwDropDeadExits(xs: unknown, deadM: unknown, skipping: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const op = head(ins);
    if ((al_truthy(skipping) && al_eq(op, sym("lbl")))) {
      if (deadM.has(nth(1n, ins))) {
        return xaBeA64SwDropDeadExits(tail(xs), deadM, true, acc);
      } else {
        return xaBeA64SwDropDeadExits(tail(xs), deadM, null, cons(ins, acc));
      }
    } else if (al_truthy(skipping)) {
      const isEnd = (
        al_eq(op, sym("ret")) ||
        (
          al_eq(op, sym("b")) ||
          (al_eq(op, sym("b-far")) || (al_eq(op, sym("brk")) || al_eq(op, sym("br"))))
        )
      );
      return xaBeA64SwDropDeadExits(tail(xs), deadM, al_bool((!al_truthy(isEnd))), acc);
    } else if ((al_eq(op, sym("lbl")) && deadM.has(nth(1n, ins)))) {
      return xaBeA64SwDropDeadExits(tail(xs), deadM, true, acc);
    } else {
      return xaBeA64SwDropDeadExits(tail(xs), deadM, null, cons(ins, acc));
    }
  }
}

/**
 * Scan a pure entry loop starting at `(lbl hdr)` up to `(b hdr)` (<= 32 pure ops, zero `x16`/`x17`/`x19..x28`),
 * returning `(list loop-insns int-lbl-m br-tgts)` or nil.
 */
export function xaBeA64SwScanPureLoop(xs: unknown, hdr: unknown, k: unknown, intM: unknown, tgts: unknown, acc: unknown): unknown {
  if (((xs === null) || (k > 32n))) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if ((al_eq(op, sym("b")) && al_equal(nth(1n, ins), hdr))) {
      return [reverse(cons(ins, acc)), intM, tgts];
    } else if ((al_eq(op, sym("lbl")) && al_truthy(xaBeA64PeepLocalLblP(nth(1n, ins))))) {
      return xaBeA64SwScanPureLoop(tail(xs), hdr, al_wrap((k + 1n)), mapPut(intM, nth(1n, ins), true), tgts, cons(ins, acc));
    } else if ((!(xaBeA64SwBrInfo(ins) === null))) {
      const bi = xaBeA64SwBrInfo(ins);
      const rr = nth(1n, bi);
      const tgt = nth(2n, bi);
      if (((!al_truthy(xaBeA64PeepLocalLblP(tgt))) ||
        ((rr >= 0n) && (!((al_wrap((1n << (rr & 63n))) & 536805376n) === 0n))))) {
        return null;
      } else {
        return xaBeA64SwScanPureLoop(tail(xs), hdr, al_wrap((k + 1n)), intM, cons(tgt, tgts), cons(ins, acc));
      }
    } else {
      const pi = xaBeA64SwPureInfo(ins);
      if (((!(pi === null)) && ((head(pi) & 536805376n) === 0n) && ((tail(pi) & 536805376n) === 0n))) {
        return xaBeA64SwScanPureLoop(tail(xs), hdr, al_wrap((k + 1n)), intM, tgts, cons(ins, acc));
      } else {
        return null;
      }
    }
  }
}

/** Find the instruction list immediately following `(lbl tgt)` in `xs`, or nil. */
export function xaBeA64SwFindLblTail(xs: unknown, tgt: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if ((al_eq(head(head(xs)), sym("lbl")) && al_equal(nth(1n, head(xs)), tgt))) {
    return tail(xs);
  } else {
    return xaBeA64SwFindLblTail(tail(xs), tgt);
  }
}

/**
 * Classify every branch target of a pure entry loop into internal, frameless exit (direct, `'exit2`, or `'inv-split`),
 * or framed target (`<= 2`); returns `(list ok-p exit-stubs-m framed-lbls)` or nil.
 */
export function xaBeA64SwClassifyLoopTgts(tgts: unknown, intM: unknown, ex2M: unknown, fullRest: unknown, x16Ok: unknown, x17Ok: unknown, exitM: unknown, frM: unknown, frCnt: unknown): unknown {
  if ((tgts === null)) {
    if (((al_len(exitM) >= 1n) && (frCnt <= 2n))) {
      return [true, exitM, frM];
    } else {
      return null;
    }
  } else {
    const tgt = head(tgts);
    if ((intM.has(tgt) || exitM.has(tgt) || frM.has(tgt))) {
      return xaBeA64SwClassifyLoopTgts(tail(tgts), intM, ex2M, fullRest, x16Ok, x17Ok, exitM, frM, frCnt);
    } else if (ex2M.has(tgt)) {
      const st = xaBeA64SwBuildStubR6((ex2M.get(tgt) ?? null), new Map(), null, 536608768n, null, null);
      if ((st === null)) {
        return null;
      } else {
        return xaBeA64SwClassifyLoopTgts(tail(tgts), intM, ex2M, fullRest, x16Ok, x17Ok, mapPut(exitM, tgt, st), frM, frCnt);
      }
    } else {
      const ltail = (
        ((al_truthy(x16Ok) || al_truthy(xaBeA64SwLblScratchDeadP(fullRest, tgt, 16n))) &&
          (al_truthy(x17Ok) || al_truthy(xaBeA64SwLblScratchDeadP(fullRest, tgt, 17n))))
          ? xaBeA64SwFindLblTail(fullRest, tgt)
          : null
      );
      const inv = ((ltail === null) ? null : xaBeA64SwParseInvSplit(tgt, ltail, 0n, null, null, 0n, ex2M));
      const invSt = ((inv === null) ? null : xaBeA64SwBuildStubR6(inv, new Map(), null, 536608768n, null, null));
      if ((!(invSt === null))) {
        return xaBeA64SwClassifyLoopTgts(tail(tgts), intM, ex2M, fullRest, x16Ok, x17Ok, mapPut(exitM, tgt, invSt), frM, frCnt);
      } else if (((frCnt < 2n) && (!(ltail === null)))) {
        return xaBeA64SwClassifyLoopTgts(tail(tgts), intM, ex2M, fullRest, x16Ok, x17Ok, exitM, mapPut(frM, tgt, true), al_wrap((frCnt + 1n)));
      } else {
        return null;
      }
    }
  }
}

/** Allocate fresh `.Lswl_*`/`.Lsw_*`/`.Lswp_*` labels for a cloned pure entry loop. */
export function xaBeA64SwAllocLblMap(ks: unknown, pfx: unknown, cmod: unknown, m: unknown): unknown {
  if ((ks === null)) {
    return cons(m, cmod);
  } else {
    const lp = xaCmodLabel(pfx, cmod);
    const nl = head(lp);
    return xaBeA64SwAllocLblMap(tail(ks), pfx, tail(lp), mapPut(m, head(ks), nl));
  }
}

/** Rewrite labels and branch targets inside a cloned pure entry loop using `lmap`. */
export function xaBeA64SwCloneLoopInsns(xs: unknown, lmap: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (al_eq(op, sym("lbl"))) {
      return xaBeA64SwCloneLoopInsns(tail(xs), lmap, cons([sym("lbl"), (lmap.get(nth(1n, ins)) ?? null)], acc));
    } else if (al_eq(op, sym("b"))) {
      return xaBeA64SwCloneLoopInsns(tail(xs), lmap, cons([sym("b"), (lmap.get(nth(1n, ins)) ?? null)], acc));
    } else if ((!(xaBeA64SwBrInfo(ins) === null))) {
      const tgt = nth(2n, xaBeA64SwBrInfo(ins));
      return xaBeA64SwCloneLoopInsns(tail(xs), lmap, cons(xaBeA64SwRetargetBr(ins, (lmap.get(tgt) ?? null)), acc));
    } else {
      return xaBeA64SwCloneLoopInsns(tail(xs), lmap, cons(ins, acc));
    }
  }
}

/** Emit frameless exit stubs (flat, `'exit2`, or `'inv-split`) for a cloned pure entry loop; returns `(cons insns cmod)`. */
export function xaBeA64SwEmitLoopExits(ks: unknown, exitM: unknown, lmap: unknown, pro: unknown, cmod: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return cons(reverse(acc), cmod);
  } else {
    const k = head(ks);
    const slbl = (lmap.get(k) ?? null);
    const stub = (exitM.get(k) ?? null);
    const stag = (pairp(stub) ? head(stub) : null);
    if (al_eq(stag, sym("exit2"))) {
      const em = xaBeA64SwEmitSteps(nth(1n, stub), pro, cmod, new Map(), [[sym("lbl"), slbl]], acc);
      const st1 = xaRevPrepend(nth(2n, stub), nth(0n, em));
      const sa1 = xaAppendFast(st1, nth(1n, em));
      return xaBeA64SwEmitLoopExits(tail(ks), exitM, lmap, pro, nth(2n, em), sa1);
    } else if (al_eq(stag, sym("inv-split"))) {
      const steps = nth(2n, stub);
      const s0 = head(steps);
      const inv0 = (
        (pairp(s0) &&
          pairp(tail(steps)) &&
          pairp(nth(2n, s0)) &&
          (!(al_eq(head(nth(2n, s0)), sym("exit2")))) &&
          (xaListLen(nth(2n, s0)) <= 4n))
          ? xaBeA64PeepInvertBr(nth(1n, s0), 0n)
          : null
      );
      if ((!(inv0 === null))) {
        const lp1 = xaCmodLabel(".Lsw_", cmod);
        const rlbl = head(lp1);
        const lp2 = xaCmodLabel(".Lswp_", tail(lp1));
        const plbl = head(lp2);
        const em = xaBeA64SwEmitSteps(tail(steps), pro, tail(lp2), new Map(), [[sym("lbl"), rlbl]], acc);
        const fast = xaRevPrepend(
          nth(2n, s0),
          cons(xaBeA64SwRetargetBr(inv0, rlbl), xaRevPrepend(nth(0n, s0), [[sym("lbl"), slbl]]))
        );
        const restB = cons([sym("b"), plbl], nth(0n, em));
        const sa1 = xaAppendFast(restB, xaAppendFast(fast, nth(1n, em)));
        const sa2 = cons([sym("b"), nth(1n, stub)], xaRevPrepend(pro, cons([sym("lbl"), plbl], sa1)));
        return xaBeA64SwEmitLoopExits(tail(ks), exitM, lmap, pro, nth(2n, em), sa2);
      } else {
        const lp2 = xaCmodLabel(".Lswp_", cmod);
        const plbl = head(lp2);
        const em = xaBeA64SwEmitSteps(steps, pro, tail(lp2), new Map(), [[sym("lbl"), slbl]], acc);
        const st1 = cons([sym("b"), plbl], nth(0n, em));
        const sa1 = xaAppendFast(st1, nth(1n, em));
        const sa2 = cons([sym("b"), nth(1n, stub)], xaRevPrepend(pro, cons([sym("lbl"), plbl], sa1)));
        return xaBeA64SwEmitLoopExits(tail(ks), exitM, lmap, pro, nth(2n, em), sa2);
      }
    } else {
      return xaBeA64SwEmitLoopExits(tail(ks), exitM, lmap, pro, cmod, xaRevPrepend(stub, cons([sym("lbl"), slbl], acc)));
    }
  }
}

/** Emit framed transition stubs `<pro>; (b L_fr)` for a cloned pure entry loop. */
export function xaBeA64SwEmitLoopFrs(ks: unknown, pro: unknown, lmap: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return reverse(acc);
  } else {
    const k = head(ks);
    return xaBeA64SwEmitLoopFrs(tail(ks), pro, lmap, cons([sym("b"), k], xaRevPrepend(pro, cons([sym("lbl"), (lmap.get(k) ?? null)], acc))));
  }
}

/**
 * Pure entry-loop frameless shrink-wrap (for flat-list loops like `bm-count-list`): clones a pure caller-saved-only
 * entry loop before `pro`, exiting framelessly on base cases and materializing `pro` lazily on the first framed branch.
 */
export function xaBeA64SwTryPureLoop(prePro: unknown, pro: unknown, rest: unknown, ex2M: unknown, x16Ok: unknown, x17Ok: unknown, cmod: unknown): unknown {
  if (((rest === null) ||
    (!(al_eq(head(head(rest)), sym("lbl")))) ||
    (!(al_truthy(xaBeA64PeepLocalLblP(nth(1n, head(rest)))))) ||
    (xaListLen(pro) > 16n))) {
    return null;
  } else {
    const hdr = nth(1n, head(rest));
    const sc = xaBeA64SwScanPureLoop(tail(rest), hdr, 0n, mapPut(new Map(), hdr, true), null, [head(rest)]);
    if ((sc === null)) {
      return null;
    } else {
      const cl = xaBeA64SwClassifyLoopTgts(nth(2n, sc), nth(1n, sc), ex2M, rest, x16Ok, x17Ok, new Map(), new Map(), 0n);
      if ((cl === null)) {
        return null;
      } else {
        const exitM = nth(1n, cl);
        const frM = nth(2n, cl);
        const r1 = xaBeA64SwAllocLblMap(mapKeys(nth(1n, sc)), ".Lswl_", cmod, new Map());
        const r2 = xaBeA64SwAllocLblMap(mapKeys(exitM), ".Lsw_", tail(r1), head(r1));
        const r3 = xaBeA64SwAllocLblMap(mapKeys(frM), ".Lswp_", tail(r2), head(r2));
        const lmap = head(r3);
        const cloop = xaBeA64SwCloneLoopInsns(nth(0n, sc), lmap, null);
        const exPr = xaBeA64SwEmitLoopExits(mapKeys(exitM), exitM, lmap, pro, tail(r3), null);
        const frInsns = xaBeA64SwEmitLoopFrs(mapKeys(frM), pro, lmap, null);
        const ir1 = xaAppendFast(prePro, xaAppendFast(cloop, xaAppendFast(head(exPr), xaAppendFast(rest, frInsns))));
        return cons(ir1, tail(exPr));
      }
    }
  }
}

/**
 * Verify a framed function has no escaping `x29` addresses, no `[sp, ...]` outgoing arg stores, and at least one SV `bl`
 * candidate for sibling tail-call optimization.
 */
export function xaBeA64TcoFnOkP(xs: unknown, svM: unknown, hasCand: unknown): unknown {
  if ((xs === null)) {
    return hasCand;
  } else {
    const ins = head(xs);
    const op = head(ins);
    switch (op) {
      case sym("bl"):
      {
        const tgt = nth(1n, ins);
        if ((stringp(tgt) && al_truthy(xaBeA64StrPfxP(tgt, "rt_acr_")))) {
          return null;
        } else {
          const cand = (
            stringp(tgt)
              ? (
                (!al_truthy(xaBeA64PeepNoreturnTrapP(tgt)))
                  ? al_or(
                    xaBeA64TcoRtOkP(tgt),
                    () => (al_bool((!(svM === null))) && (al_bool((!(al_eq(svM, true)))) && al_bool(svM.has(tgt))))
                  )
                  : null
              )
              : null
          );
          return xaBeA64TcoFnOkP(tail(xs), svM, (al_truthy(hasCand) ? hasCand : cand));
        }
      }
      case sym("add-i"):
      case sym("sub-i"):
      case sym("add-i12"):
      case sym("sub-i12"):
      case sym("adds-i"):
      case sym("subs-i"):
      case sym("adds-i12"):
      case sym("subs-i12"):
      {
        if (al_equal(nth(2n, ins), 29n)) {
          return null;
        } else {
          return xaBeA64TcoFnOkP(tail(xs), svM, hasCand);
        }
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
      case sym("ldr-rx"):
      case sym("ldr-rw"):
      case sym("ldrsw-rx"):
      case sym("ldr-rh"):
      case sym("ldrsh-rx"):
      case sym("ldr-rb"):
      case sym("ldrsb-rx"):
      case sym("ldr-rd"):
      case sym("ldr-rs"):
      case sym("ldr-rq"):
      case sym("str-rx"):
      case sym("str-rw"):
      case sym("str-rh"):
      case sym("str-rb"):
      case sym("str-rd"):
      case sym("str-rs"):
      case sym("str-rq"):
      {
        if ((al_equal(nth(2n, ins), 29n) ||
          al_equal(nth(3n, ins), 29n) ||
          al_equal(nth(2n, ins), 31n) ||
          al_equal(nth(3n, ins), 31n))) {
          return null;
        } else {
          return xaBeA64TcoFnOkP(tail(xs), svM, hasCand);
        }
      }
      case sym("mov-rr"):
      {
        if ((al_equal(nth(2n, ins), 29n) && (!(al_equal(nth(1n, ins), 31n))))) {
          return null;
        } else {
          return xaBeA64TcoFnOkP(tail(xs), svM, hasCand);
        }
      }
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
      {
        if (al_equal(nth(2n, ins), 31n)) {
          return null;
        } else {
          return xaBeA64TcoFnOkP(tail(xs), svM, hasCand);
        }
      }
      case sym("stp-off"):
      case sym("stp-d-off"):
      case sym("stp-q-off"):
      {
        if (al_equal(nth(3n, ins), 31n)) {
          return null;
        } else {
          return xaBeA64TcoFnOkP(tail(xs), svM, hasCand);
        }
      }
      default:
      {
        return xaBeA64TcoFnOkP(tail(xs), svM, hasCand);
      }
    }
  }
}

/**
 * Parse a canonical framed epilogue `[optional str xzr,[x28,#224]]; 0..8 cs restores; mov sp,x29; ldp x29,x30; ret`
 * (or 1-hop `b L_epi` via `epi-m`), returning `(cons forward-epi-without-ret-or-mvclr tail)` or nil.
 */
export function xaBeA64TcoMatchEpi(xs: unknown, nrest: unknown, seenClr: unknown, epiM: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((!al_truthy(seenClr)) && (nrest === 0n) && al_equal(ins, [sym("str-x"), 31n, 28n, 224n]))) {
      return xaBeA64TcoMatchEpi(tail(xs), nrest, true, epiM, acc);
    } else if (((nrest < 8n) &&
      al_eq(op, sym("ldur-x")) &&
      al_equal(nth(2n, ins), 29n) &&
      (nth(3n, ins) < 0n) &&
      (nth(1n, ins) >= 19n) &&
      (nth(1n, ins) <= 25n))) {
      return xaBeA64TcoMatchEpi(tail(xs), al_wrap((nrest + 1n)), seenClr, epiM, cons(ins, acc));
    } else if (((nrest < 8n) &&
      al_eq(op, sym("ldp-off")) &&
      al_equal(nth(3n, ins), 29n) &&
      (nth(4n, ins) < 0n) &&
      (nth(1n, ins) >= 19n) &&
      (nth(1n, ins) <= 25n) &&
      (nth(2n, ins) >= 19n) &&
      (nth(2n, ins) <= 25n))) {
      return xaBeA64TcoMatchEpi(tail(xs), al_wrap((nrest + 1n)), seenClr, epiM, cons(ins, acc));
    } else if (((nrest < 8n) &&
      al_eq(op, sym("ldur-d")) &&
      al_equal(nth(2n, ins), 29n) &&
      (nth(3n, ins) < 0n) &&
      (nth(1n, ins) >= 8n) &&
      (nth(1n, ins) <= 15n))) {
      return xaBeA64TcoMatchEpi(tail(xs), al_wrap((nrest + 1n)), seenClr, epiM, cons(ins, acc));
    } else if (((nrest < 8n) &&
      al_eq(op, sym("ldp-d-off")) &&
      al_equal(nth(3n, ins), 29n) &&
      (nth(4n, ins) < 0n) &&
      (nth(1n, ins) >= 8n) &&
      (nth(1n, ins) <= 15n) &&
      (nth(2n, ins) >= 8n) &&
      (nth(2n, ins) <= 15n))) {
      return xaBeA64TcoMatchEpi(tail(xs), al_wrap((nrest + 1n)), seenClr, epiM, cons(ins, acc));
    } else if ((al_equal(ins, [sym("mov-rr"), 31n, 29n]) &&
      pairp(tail(xs)) &&
      al_equal(nth(1n, xs), [sym("ldp-post"), 29n, 30n, 31n, 2n]) &&
      pairp(tail(tail(xs))) &&
      al_eq(head(nth(2n, xs)), sym("ret")))) {
      return cons(
        reverse(cons([sym("ldp-post"), 29n, 30n, 31n, 2n], cons([sym("mov-rr"), 31n, 29n], acc))),
        tail(tail(tail(xs)))
      );
    } else if (((nrest === 0n) && al_eq(op, sym("b")) && (!(epiM === null)) && epiM.has(nth(1n, ins)))) {
      return cons((epiM.get(nth(1n, ins)) ?? null), tail(xs));
    } else {
      return null;
    }
  }
}

/** Collect local shared-epilogue labels (`L -> forward-epi-insns`) for sibling TCO. */
export function xaBeA64TcoCollectEpis(xs: unknown, m: unknown): unknown {
  if ((xs === null)) {
    return m;
  } else {
    const ins = head(xs);
    if ((al_eq(head(ins), sym("lbl")) && al_truthy(xaBeA64PeepLocalLblP(nth(1n, ins))))) {
      const ep = xaBeA64TcoMatchEpi(tail(xs), 0n, null, null, null);
      return xaBeA64TcoCollectEpis(tail(xs), ((ep === null) ? m : mapPut(m, nth(1n, ins), head(ep))));
    } else {
      return xaBeA64TcoCollectEpis(tail(xs), m);
    }
  }
}

/** Rewrite `bl sv-callee; [str xzr,[x28,#224]]; <epi>; ret` into `<epi>; b sv-callee`. */
export function xaBeA64TcoRewrite(xs: unknown, svM: unknown, epiM: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    if ((al_eq(head(ins), sym("bl")) &&
      al_truthy((() => {
        const tgt = nth(1n, ins);
        return (
          stringp(tgt)
            ? (
              (!al_truthy(xaBeA64PeepNoreturnTrapP(tgt)))
                ? al_or(
                  xaBeA64TcoRtOkP(tgt),
                  () => (al_bool((!(svM === null))) && (al_bool((!(al_eq(svM, true)))) && al_bool(svM.has(tgt))))
                )
                : null
            )
            : null
        );
      })()))) {
      const ep = xaBeA64TcoMatchEpi(tail(xs), 0n, null, epiM, null);
      if ((ep === null)) {
        return xaBeA64TcoRewrite(tail(xs), svM, epiM, cons(ins, acc));
      } else {
        return xaBeA64TcoRewrite(tail(ep), svM, epiM, cons([sym("b"), nth(1n, ins)], xaRevPrepend(head(ep), acc)));
      }
    } else {
      return xaBeA64TcoRewrite(tail(xs), svM, epiM, cons(ins, acc));
    }
  }
}

/**
 * Runtime helpers the sibling TCO may tail-jump to: single-value allocators (`xa-be-a64-peep-rt-sv-p`) whose only
 * failure, out of memory, is a fatal exit. Every other helper can raise a catchable error (`vec-ref` out of bounds,
 * `car` of a non-pair, a non-fixnum `+`), whose backtrace would lose the frame of the function that tail-jumped, the one
 * whose operation failed; x86-64 keeps that call a call, so both targets print the same frames.
 */
export function xaBeA64TcoRtOkP(lbl: unknown): unknown {
  return (
    stringp(lbl) &&
    (al_equal(lbl, "rt_alloc") || (al_equal(lbl, "rt_alloc_slow") || al_equal(lbl, "rt_b_cons")))
  );
}

/**
 * Sibling tail-call optimization for framed non-profiled functions without escaping `x29` or stack args:
 * turns `bl sv-callee; [str xzr,[x28,#224]]; <canonical epilogue>; ret` into `<canonical epilogue>; b sv-callee`.
 */
export function xaBeA64PeepSiblingTco(ir: unknown, fr: unknown, hasFpGetP: unknown, svM: unknown): unknown {
  if (((ir === null) ||
    al_truthy(xaBeA64FrFramelessP(fr)) ||
    (!(xaBeA64FrProfFid(fr) === null)) ||
    (xaBeA64FrAllocaBase(fr) < 0n) ||
    al_truthy(hasFpGetP))) {
    return ir;
  } else if ((!(al_truthy(xaBeA64TcoFnOkP(ir, svM, null))))) {
    return ir;
  } else {
    const epiM = xaBeA64TcoCollectEpis(ir, new Map());
    return xaBeA64TcoRewrite(ir, svM, epiM, null);
  }
}

/** Identify cold slow-path runtime helpers eligible for cold-call frameless hot-path shrink-wrapping. */
export function xaBeA64CcswColdCalleeP(lbl: unknown): unknown {
  return (
    stringp(lbl) &&
    (
      al_bool((al_len(lbl) >= 6n)) &&
      (
        al_bool((al_at(lbl, 0n) === 114n)) &&
        (
          al_bool((al_at(lbl, 1n) === 116n)) &&
          (
            al_bool((al_at(lbl, 2n) === 95n)) &&
            (
              al_equal(lbl, "rt_b_char_code_at") ||
              (
                al_equal(lbl, "rt_b_vec_ref") ||
                (
                  al_equal(lbl, "rt_b_string_ref") ||
                  (
                    al_equal(lbl, "rt_alloc") ||
                    (
                      al_equal(lbl, "rt_alloc_slow") ||
                      (
                        al_equal(lbl, "rt_alloc_big") ||
                        (
                          al_equal(lbl, "rt_add2") ||
                          (
                            al_equal(lbl, "rt_sub2") ||
                            (
                              al_equal(lbl, "rt_mul2") ||
                              (
                                al_equal(lbl, "rt_div2") ||
                                (
                                  al_equal(lbl, "rt_add2_fold") ||
                                  (
                                    al_equal(lbl, "rt_sub2_fold") ||
                                    (
                                      al_equal(lbl, "rt_mul2_fold") ||
                                      (
                                        al_equal(lbl, "rt_mod2") ||
                                        (
                                          al_equal(lbl, "rt_neg") ||
                                          (
                                            al_equal(lbl, "rt_cmp") ||
                                            (
                                              al_equal(lbl, "rt_b_lt") ||
                                              (
                                                al_equal(lbl, "rt_b_gt") ||
                                                (
                                                  al_equal(lbl, "rt_b_le") ||
                                                  (
                                                    al_equal(lbl, "rt_b_ge") ||
                                                    (
                                                      al_equal(lbl, "rt_b_num_eq") ||
                                                      (
                                                        al_equal(lbl, "rt_b_at") ||
                                                        (
                                                          al_equal(lbl, "rt_rem_slot") ||
                                                          (
                                                            al_equal(lbl, "rt_b_bytes_skip_ws") ||
                                                            (
                                                              al_equal(lbl, "rt_b_bytes_scan_atom") ||
                                                              (al_equal(lbl, "rt_b_bytes_find_byte") || al_equal(lbl, "rt_b_error"))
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

/** True if `ins` reads NZCV flags. */
export function xaBeA64CcswReadsFlagsP(ins: unknown): unknown {
  switch (head(ins)) {
    case sym("bcond"):
    case sym("bcond-far"):
    case sym("cset"):
    case sym("csel"):
    case sym("csinc"):
    case sym("csinv"):
    case sym("csneg"):
    case sym("ccmp-i"):
    case sym("fcsel-d"):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** Check whether straight-line `xs` reads `x16` or `x17` before defining it, or reads NZCV before defining it. */
export function xaBeA64CcswSetupOkP(xs: unknown, d16: unknown, d17: unknown, df: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((!al_truthy(df)) && al_truthy(xaBeA64CcswReadsFlagsP(ins)))) {
      return null;
    } else if (((!al_truthy(d16)) && (!(al_truthy(xaBeA64PeepNotReadsGprP(ins, 16n)))))) {
      return null;
    } else if (((!al_truthy(d17)) && (!(al_truthy(xaBeA64PeepNotReadsGprP(ins, 17n)))))) {
      return null;
    } else {
      return xaBeA64CcswSetupOkP(tail(xs), (al_truthy(d16) ? d16 : xaBeA64PeepKillsGprP(ins, 16n)), (al_truthy(d17) ? d17 : xaBeA64PeepKillsGprP(ins, 17n)), (al_truthy(df) ? df : xaBeA64PeepFlagSinkP(op)));
    }
  }
}

/**
 * Split a cold block starting right after `(lbl L_cold)` into a cold-block spec:
 * - `(list 'trap lbl setup callee rest-after bl-ins)` for noreturn trap blocks, or
 * - `(list 'cold lbl setup callee post term-ins uses-fp-p rest-after bl-ins)` for single cold-call blocks, or nil
 * (`bl-ins` the original call instruction, re-emitted as the same object; `callee` is it while parsing).
 */
export function xaBeA64CcswParseColdBlk(lbl: unknown, xs: unknown, seenBl: unknown, setupRev: unknown, callee: unknown, postRev: unknown, usesFp: unknown, k: unknown): unknown {
  if (((xs === null) || (k > 26n))) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    const r1 = tail(xs);
    if (al_eq(op, sym("lbl"))) {
      return null;
    } else if (((!al_truthy(seenBl)) && al_eq(op, sym("bl")))) {
      const tgt = nth(1n, ins);
      if (((!al_truthy(usesFp)) &&
        al_truthy(xaBeA64PeepNoreturnTrapP(tgt)) &&
        pairp(r1) &&
        al_eq(head(head(r1)), sym("brk")))) {
        if (al_truthy(xaBeA64CcswSetupOkP(reverse(setupRev), null, null, null))) {
          return [sym("trap"), lbl, reverse(setupRev), tgt, tail(r1), ins];
        } else {
          return null;
        }
      } else if (al_truthy(xaBeA64CcswColdCalleeP(tgt))) {
        const setup = reverse(setupRev);
        if (al_truthy(xaBeA64CcswSetupOkP(setup, null, null, null))) {
          return xaBeA64CcswParseColdBlk(lbl, r1, true, setup, ins, null, usesFp, al_wrap((k + 1n)));
        } else {
          return null;
        }
      } else {
        return null;
      }
    } else if ((al_truthy(seenBl) && al_eq(op, sym("b")) && al_truthy(xaBeA64PeepLocalLblP(nth(1n, ins))))) {
      return [sym("cold"), lbl, setupRev, nth(1n, callee), reverse(postRev), ins, usesFp, r1, callee];
    } else if ((al_truthy(seenBl) &&
      al_equal(ins, [sym("mov-rr"), 31n, 29n]) &&
      pairp(r1) &&
      al_equal(head(r1), [sym("ldp-post"), 29n, 30n, 31n, 2n]) &&
      pairp(tail(r1)) &&
      (al_eq(head(nth(1n, r1)), sym("ret")) ||
        (al_eq(head(nth(1n, r1)), sym("b")) &&
          (!(al_truthy(xaBeA64PeepLocalLblP(nth(1n, nth(1n, r1)))))))))) {
      return [
        sym("cold"),
        lbl,
        setupRev,
        nth(1n, callee),
        reverse(postRev),
        nth(1n, r1),
        usesFp,
        tail(tail(r1)),
        callee
      ];
    } else if (al_truthy((() => {
      switch (op) {
        case sym("bl"):
        case sym("blr"):
        case sym("br"):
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
        case sym("ret"):
        case sym("brk"):
        case sym("svc"):
        case sym("stp-pre"):
        case sym("ldp-post"):
        {
          return true;
        }
        default:
        {
          return null;
        }
      }
    })())) {
      return null;
    } else if ((!al_truthy(xaBeA64RcsKnownOpP(op)))) {
      return null;
    } else if ((al_eq(op, sym("adr-lbl")) && al_truthy(xaBeA64PeepLocalLblP(nth(2n, ins))))) {
      return null;
    } else if ((al_truthy(seenBl) &&
      al_eq(op, sym("ldur-x")) &&
      al_equal(nth(2n, ins), 29n) &&
      (nth(1n, ins) >= 19n) &&
      (nth(1n, ins) <= 25n))) {
      return xaBeA64CcswParseColdBlk(lbl, r1, true, setupRev, callee, postRev, usesFp, al_wrap((k + 1n)));
    } else if ((al_truthy(seenBl) &&
      al_eq(op, sym("ldp-off")) &&
      al_equal(nth(3n, ins), 29n) &&
      (nth(1n, ins) >= 19n) &&
      (nth(1n, ins) <= 25n) &&
      (nth(2n, ins) >= 19n) &&
      (nth(2n, ins) <= 25n))) {
      return xaBeA64CcswParseColdBlk(lbl, r1, true, setupRev, callee, postRev, usesFp, al_wrap((k + 1n)));
    } else if (al_truthy(xaBeA64RcsUsesFpSpLrP(ins))) {
      if ((((al_eq(op, sym("stur-x")) || al_eq(op, sym("ldur-x"))) &&
          al_equal(nth(2n, ins), 29n) &&
          (nth(3n, ins) < -8n) &&
          (nth(1n, ins) < 29n)) ||
        ((al_eq(op, sym("stp-off")) || al_eq(op, sym("ldp-off"))) &&
          al_equal(nth(3n, ins), 29n) &&
          (nth(4n, ins) < -1n) &&
          (nth(1n, ins) < 29n) &&
          (nth(2n, ins) < 29n)))) {
        return xaBeA64CcswParseColdBlk(lbl, r1, seenBl, (al_truthy(seenBl) ? setupRev : cons(ins, setupRev)), callee, (al_truthy(seenBl) ? cons(ins, postRev) : postRev), true, al_wrap((k + 1n)));
      } else {
        return null;
      }
    } else {
      if (((!al_truthy(seenBl)) &&
        (!(((xaBeA64PeepLiveUd(ins, 0n, 0n, null) >> 29n) & 66584576n) === 0n)))) {
        return null;
      } else {
        return xaBeA64CcswParseColdBlk(lbl, r1, seenBl, (al_truthy(seenBl) ? setupRev : cons(ins, setupRev)), callee, (al_truthy(seenBl) ? cons(ins, postRev) : postRev), usesFp, al_wrap((k + 1n)));
      }
    }
  }
}

/**
 * Skip a canonical framed hot epilogue `0..8 cs restores; mov sp,x29; ldp x29,x30; (ret | b ext)`,
 * returning `(cons term-ins tail)` or nil.
 */
export function xaBeA64CcswMatchHotEpi(xs: unknown, nrest: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((nrest < 8n) &&
      al_eq(op, sym("ldur-x")) &&
      al_equal(nth(2n, ins), 29n) &&
      (nth(3n, ins) < 0n) &&
      (nth(1n, ins) >= 19n) &&
      (nth(1n, ins) <= 25n))) {
      return xaBeA64CcswMatchHotEpi(tail(xs), al_wrap((nrest + 1n)));
    } else if (((nrest < 8n) &&
      al_eq(op, sym("ldp-off")) &&
      al_equal(nth(3n, ins), 29n) &&
      (nth(4n, ins) < 0n) &&
      (nth(1n, ins) >= 19n) &&
      (nth(1n, ins) <= 25n) &&
      (nth(2n, ins) >= 19n) &&
      (nth(2n, ins) <= 25n))) {
      return xaBeA64CcswMatchHotEpi(tail(xs), al_wrap((nrest + 1n)));
    } else if ((al_equal(ins, [sym("mov-rr"), 31n, 29n]) &&
      pairp(tail(xs)) &&
      al_equal(nth(1n, xs), [sym("ldp-post"), 29n, 30n, 31n, 2n]) &&
      pairp(tail(tail(xs))) &&
      al_truthy((() => {
        const tm = nth(2n, xs);
        return (
          al_eq(head(tm), sym("ret")) ||
          (al_eq(head(tm), sym("b")) && al_bool((!(al_truthy(xaBeA64PeepLocalLblP(nth(1n, tm)))))))
        );
      })()))) {
      return cons(nth(2n, xs), tail(tail(tail(xs))));
    } else {
      return null;
    }
  }
}

/**
 * Partition `rest` into hot items (ordinary insns + `'epi-term` stripped epilogues + `'cold-blk` specs),
 * returning `(list ok-p items-rev n-cold any-cold-fp)` or `(list nil nil 0 nil)`.
 */
export function xaBeA64CcswPartition(xs: unknown, prevTerm: unknown, nCold: unknown, anyFp: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return [(al_bool((nCold >= 1n)) && al_bool((nCold <= 12n))), reverse(acc), nCold, anyFp];
  } else {
    const ins = head(xs);
    const op = head(ins);
    const r1 = tail(xs);
    if ((!al_truthy(xaBeA64RcsKnownOpP(op)))) {
      return [null, null, 0n, null];
    } else if ((al_eq(op, sym("blr")) ||
      al_eq(op, sym("br")) ||
      al_eq(op, sym("svc")) ||
      al_eq(op, sym("stp-pre")) ||
      al_eq(op, sym("ldp-post")))) {
      return [null, null, 0n, null];
    } else if ((al_eq(op, sym("adr-lbl")) && al_truthy(xaBeA64PeepLocalLblP(nth(2n, ins))))) {
      return [null, null, 0n, null];
    } else if ((al_truthy(prevTerm) && al_eq(op, sym("lbl")) && al_truthy(xaBeA64PeepLocalLblP(nth(1n, ins))))) {
      const cb = xaBeA64CcswParseColdBlk(nth(1n, ins), r1, null, null, null, null, null, 0n);
      if ((!(cb === null))) {
        const isTrap = al_eq(nth(0n, cb), sym("trap"));
        return xaBeA64CcswPartition((al_truthy(isTrap) ? nth(4n, cb) : nth(7n, cb)), true, (al_truthy(isTrap) ? nCold : al_wrap((nCold + 1n))), (al_truthy(anyFp) ? anyFp : ((!al_truthy(isTrap)) ? nth(6n, cb) : null)), cons(cb, acc));
      } else {
        return xaBeA64CcswPartition(r1, null, nCold, anyFp, cons(ins, acc));
      }
    } else if (al_eq(op, sym("bl"))) {
      return [null, null, 0n, null];
    } else if (al_truthy(xaBeA64RcsUsesFpSpLrP(ins))) {
      const ep = xaBeA64CcswMatchHotEpi(xs, 0n);
      if ((ep === null)) {
        return [null, null, 0n, null];
      } else {
        return xaBeA64CcswPartition(tail(ep), true, nCold, anyFp, cons(head(ep), acc));
      }
    } else {
      const pt = (
        al_eq(op, sym("b")) ||
        (al_eq(op, sym("b-far")) || (al_eq(op, sym("ret")) || al_eq(op, sym("brk"))))
      );
      return xaBeA64CcswPartition(r1, pt, nCold, anyFp, cons(ins, acc));
    }
  }
}

/** Return the exact argument GPR bitmask for known cold slow-path runtime helpers, defaulting conservatively to 255 (`x0..x7`). */
export function xaBeA64CcswRtArgMask(lbl: unknown): unknown {
  if (al_equal(lbl, "rt_neg")) {
    return 1n;
  } else if ((al_equal(lbl, "rt_b_char_code_at") ||
    al_equal(lbl, "rt_b_vec_ref") ||
    al_equal(lbl, "rt_b_string_ref") ||
    al_equal(lbl, "rt_add2") ||
    al_equal(lbl, "rt_sub2") ||
    al_equal(lbl, "rt_mul2") ||
    al_equal(lbl, "rt_div2") ||
    al_equal(lbl, "rt_mod2") ||
    al_equal(lbl, "rt_add2_fold") ||
    al_equal(lbl, "rt_sub2_fold") ||
    al_equal(lbl, "rt_mul2_fold") ||
    al_equal(lbl, "rt_cmp") ||
    al_equal(lbl, "rt_b_lt") ||
    al_equal(lbl, "rt_b_gt") ||
    al_equal(lbl, "rt_b_le") ||
    al_equal(lbl, "rt_b_ge") ||
    al_equal(lbl, "rt_b_num_eq") ||
    al_equal(lbl, "rt_b_at"))) {
    return 3n;
  } else if ((al_equal(lbl, "rt_b_bytes_skip_ws") || al_equal(lbl, "rt_b_bytes_scan_atom"))) {
    return 7n;
  } else if (al_equal(lbl, "rt_b_bytes_find_byte")) {
    return 15n;
  } else {
    return 255n;
  }
}

/** Collect the 29-bit mask of all GPRs touched across partitioned items (including call argument masks for cold `bl`s). */
export function xaBeA64CcswItemsMask(items: unknown, callUseM: unknown, mask: unknown): unknown {
  if ((items === null)) {
    return mask;
  } else {
    const it = head(items);
    const tag = head(it);
    if (al_eq(tag, sym("trap"))) {
      const m1 = xaBeA64CcswInsnsMask(nth(2n, it), callUseM, mask);
      return xaBeA64CcswItemsMask(tail(items), callUseM, (m1 | 1n));
    } else if (al_eq(tag, sym("cold"))) {
      const m1 = xaBeA64CcswInsnsMask(nth(2n, it), callUseM, mask);
      const cm = (
        ((!(callUseM === null)) && callUseM.has(nth(3n, it)))
          ? (() => {
            const v = (callUseM.get(nth(3n, it)) ?? null);
            if (pairp(v)) {
              return head(v);
            } else {
              return v;
            }
          })()
          : xaBeA64CcswRtArgMask(nth(3n, it))
      );
      const m2 = xaBeA64CcswInsnsMask(nth(4n, it), callUseM, (m1 | (cm | 1n)));
      return xaBeA64CcswItemsMask(tail(items), callUseM, m2);
    } else {
      const ud = xaBeA64PeepLiveUd(it, 0n, 0n, callUseM);
      const m1 = (mask | ((ud & 536870911n) | (ud >> 29n)));
      return xaBeA64CcswItemsMask(tail(items), callUseM, m1);
    }
  }
}

/** Accumulate 29-bit touched GPR mask over a flat instruction list. */
export function xaBeA64CcswInsnsMask(xs: unknown, callUseM: unknown, mask: unknown): unknown {
  if ((xs === null)) {
    return mask;
  } else {
    const ud = xaBeA64PeepLiveUd(head(xs), 0n, 0n, callUseM);
    const m1 = (mask | ((ud & 536870911n) | (ud >> 29n)));
    return xaBeA64CcswInsnsMask(tail(xs), callUseM, m1);
  }
}

/**
 * Collect leading entry copies `(mov-rr cs arg_r)` (stopping on duplicate `cs`) at start of
 * `items`, returning `(cons entry-copy-alist remaining-items)`.
 */
export function xaBeA64CcswEntryCopies(items: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return cons(reverse(acc), null);
  } else {
    const it = head(items);
    if ((al_eq(head(it), sym("mov-rr")) &&
      (nth(1n, it) >= 19n) &&
      (nth(1n, it) <= 25n) &&
      (nth(2n, it) >= 0n) &&
      (nth(2n, it) <= 7n) &&
      (xaBeA64PeepAlGet(nth(1n, it), acc) === null))) {
      return xaBeA64CcswEntryCopies(tail(items), cons(cons(nth(1n, it), nth(2n, it)), acc));
    } else {
      return cons(reverse(acc), items);
    }
  }
}

/** Extract sorted list of callee-saved GPR ids `19..25` present in 29-bit mask `m`. */
export function xaBeA64CcswCsList(m: unknown, r: unknown, acc: unknown): unknown {
  if ((r > 25n)) {
    return reverse(acc);
  } else if ((!((m & al_wrap((1n << (r & 63n)))) === 0n))) {
    return xaBeA64CcswCsList(m, al_wrap((r + 1n)), cons(r, acc));
  } else {
    return xaBeA64CcswCsList(m, al_wrap((r + 1n)), acc);
  }
}

/** Bitmask of non-`x0` argument registers (`x1..x7`) read by leading entry copies in `ec-al`. */
// local
function xaBeA64CcswEcSrcMask(ecAl: unknown, m: unknown): unknown {
  if ((ecAl === null)) {
    return m;
  } else {
    const r = tail(head(ecAl));
    return xaBeA64CcswEcSrcMask(tail(ecAl), ((r >= 1n) ? (m | al_wrap((1n << (r & 63n)))) : m));
  }
}

/** Pass 1 of register assignment: coalesce `cs -> ec` (`1 <= ec <= 7`, dropped as a NOP) when untouched in `rest-mask`. */
// local
function xaBeA64CcswAssignPrefs(csList: unknown, ecAl: unknown, restMask: unknown, usedM: unknown, remapM: unknown): unknown {
  if ((csList === null)) {
    return cons(usedM, remapM);
  } else {
    const cs = head(csList);
    const ec = xaBeA64PeepAlGet(cs, ecAl);
    const ok = (
      al_bool((!(ec === null))) &&
      (al_bool((ec >= 1n)) && al_bool((((restMask | usedM) & al_wrap((1n << (ec & 63n)))) === 0n)))
    );
    return xaBeA64CcswAssignPrefs(tail(csList), ecAl, restMask, (al_truthy(ok) ? (usedM | al_wrap((1n << (ec & 63n)))) : usedM), (al_truthy(ok) ? mapPut(remapM, cs, ec) : remapM));
  }
}

/** Pass 2 of register assignment: allocate distinct caller-saved GPRs avoiding `forbid-m` (body + entry-copy sources). */
// local
function xaBeA64CcswAssignRest(csList: unknown, forbidM: unknown, usedM: unknown, remapM: unknown): unknown {
  if ((csList === null)) {
    return remapM;
  } else if (remapM.has(head(csList))) {
    return xaBeA64CcswAssignRest(tail(csList), forbidM, usedM, remapM);
  } else {
    const tr = xaBeA64RcsPickFree(
      (forbidM | usedM),
      [9n, 10n, 11n, 12n, 13n, 14n, 15n, 8n, 7n, 6n, 5n, 4n, 3n, 2n, 1n]
    );
    if ((tr < 0n)) {
      return null;
    } else {
      return xaBeA64CcswAssignRest(tail(csList), forbidM, (usedM | al_wrap((1n << (tr & 63n)))), mapPut(remapM, head(csList), tr));
    }
  }
}

/**
 * Assign distinct unused caller-saved GPRs (`x9..x15, x8..x1`, never `x0`) to each `cs` in `cs-list`,
 * coalescing self-moves first and keeping fallback targets disjoint from entry-copy source regs. Returns `remap-m` or nil.
 */
export function xaBeA64CcswAssign(csList: unknown, ecAl: unknown, restMask: unknown, usedM: unknown, remapM: unknown): unknown {
  const p1 = xaBeA64CcswAssignPrefs(csList, ecAl, restMask, usedM, remapM);
  return xaBeA64CcswAssignRest(csList, (restMask | xaBeA64CcswEcSrcMask(ecAl, 0n)), head(p1), tail(p1));
}

/**
 * Compute `live_after_bl` for every cold block label in `rest` via exact 29-bit liveness; returns `cold-live-m` or nil
 * if any callee-saved reg is live at entry or any caller-saved `x1..x17` is live across a cold `bl`.
 */
export function xaBeA64CcswSolveColdLives(rest: unknown, csMask: unknown, csOffM: unknown, coldLblM: unknown, callUseM: unknown, rawMvP: unknown): unknown {
  const irM = xaBeA64RcsMaskSr(rest, csOffM, null);
  const sp = xaBeA64RcsSplitBlksEx(irM, 0n, null, null, null, 0n, 0n, csMask, callUseM, rawMvP, new Map(), null);
  const revBlks = head(sp);
  const lblM = tail(sp);
  if ((revBlks === null)) {
    return null;
  } else {
    const linM = xaBeA64RcsLiveSolve(revBlks, lblM, new Map(), csMask, callUseM, 12n);
    if ((linM === null)) {
      return null;
    } else {
      const e0 = (linM.get(0n) ?? null);
      if ((!((((e0 === null) ? 0n : e0) & csMask) === 0n))) {
        return null;
      } else {
        return xaBeA64CcswExtractBlLives(revBlks, lblM, linM, csMask, coldLblM, callUseM, new Map());
      }
    }
  }
}

/** Walk one reversed cold block backward from `lout` to find the exact 29-bit mask live immediately after its `bl`. */
export function xaBeA64CcswFindBlLive(revInsns: unknown, live: unknown, callUseM: unknown): unknown {
  if ((revInsns === null)) {
    return null;
  } else {
    const ins = head(revInsns);
    const op = head(ins);
    if (al_eq(op, sym("bl"))) {
      return live;
    } else if ((al_eq(op, sym("ldp-post")) || al_equal(ins, [sym("mov-rr"), 31n, 29n]))) {
      return xaBeA64CcswFindBlLive(tail(revInsns), live, callUseM);
    } else {
      const ud = xaBeA64PeepLiveUd(ins, 469766143n, 469762049n, callUseM);
      const nlive = ((live & (536870911n ^ (ud >> 29n))) | (ud & 536870911n));
      return xaBeA64CcswFindBlLive(tail(revInsns), nlive, callUseM);
    }
  }
}

/** Extract `L_cold -> live_after_bl` for all cold call blocks, failing closed if any `x1..x17` (`262142`) is live after `bl`. */
export function xaBeA64CcswExtractBlLives(revBlks: unknown, lblM: unknown, linM: unknown, csMask: unknown, coldLblM: unknown, callUseM: unknown, acc: unknown): unknown {
  if ((revBlks === null)) {
    return acc;
  } else {
    const blk = head(revBlks);
    const rins = nth(1n, blk);
    const fwd0 = reverse(rins);
    const lbl = ((pairp(fwd0) && al_eq(head(head(fwd0)), sym("lbl"))) ? nth(1n, head(fwd0)) : null);
    if (((!(lbl === null)) && coldLblM.has(lbl))) {
      const bid = nth(0n, blk);
      const lout = xaBeA64RcsBlkLiveOut(
        nth(4n, blk),
        nth(5n, blk),
        nth(6n, blk),
        al_wrap((bid + 1n)),
        lblM,
        linM,
        csMask,
        callUseM
      );
      const blLive = xaBeA64CcswFindBlLive(rins, lout, callUseM);
      if (((blLive === null) || (!((blLive & 262142n) === 0n)))) {
        return null;
      } else {
        return xaBeA64CcswExtractBlLives(tail(revBlks), lblM, linM, csMask, coldLblM, callUseM, mapPut(acc, lbl, blLive));
      }
    } else {
      return xaBeA64CcswExtractBlLives(tail(revBlks), lblM, linM, csMask, coldLblM, callUseM, acc);
    }
  }
}

/** Collect local labels of all `'cold` specs into a lookup set. */
export function xaBeA64CcswColdLblSet(items: unknown, m: unknown): unknown {
  if ((items === null)) {
    return m;
  } else {
    const it = head(items);
    return xaBeA64CcswColdLblSet(tail(items), (al_eq(head(it), sym("cold")) ? mapPut(m, nth(1n, it), true) : m));
  }
}

/** Build a list of `(cons remapped-reg slot-off)` for live regs in `cs-list` starting at `off0` (stepping by -8). */
export function xaBeA64CcswSlotPairs(csList: unknown, liveM: unknown, remapM: unknown, off: unknown, acc: unknown): unknown {
  if ((csList === null)) {
    return cons(reverse(acc), off);
  } else {
    const r = head(csList);
    if ((!((liveM & al_wrap((1n << (r & 63n)))) === 0n))) {
      return xaBeA64CcswSlotPairs(tail(csList), liveM, remapM, al_wrap((off - 8n)), cons(cons((remapM.get(r) ?? null), off), acc));
    } else {
      return xaBeA64CcswSlotPairs(tail(csList), liveM, remapM, off, acc);
    }
  }
}

/** Emit `(stur-x r 29 off)` for every `(r . off)` pair onto reversed accumulator `acc`. */
export function xaBeA64CcswEmitSaves(pairs: unknown, acc: unknown): unknown {
  if ((pairs === null)) {
    return acc;
  } else {
    const p = head(pairs);
    return xaBeA64CcswEmitSaves(tail(pairs), cons([sym("stur-x"), head(p), 29n, tail(p)], acc));
  }
}

/** Emit `(ldur-x r 29 off)` for every `(r . off)` pair onto reversed accumulator `acc`. */
export function xaBeA64CcswEmitLoads(pairs: unknown, acc: unknown): unknown {
  if ((pairs === null)) {
    return acc;
  } else {
    const p = head(pairs);
    return xaBeA64CcswEmitLoads(tail(pairs), cons([sym("ldur-x"), head(p), 29n, tail(p)], acc));
  }
}

/** Emit `k` nil initializations `(stur-x 16 29 off)` starting at `off` (stepping by -8) onto reversed `acc`. */
export function xaBeA64CcswEmitNils(k: unknown, off: unknown, acc: unknown): unknown {
  if ((k <= 0n)) {
    return acc;
  } else {
    return xaBeA64CcswEmitNils(al_wrap((k - 1n)), al_wrap((off - 8n)), cons([sym("stur-x"), 16n, 29n, off], acc));
  }
}

/** Substitute `remap-m` across a forward instruction list onto reversed accumulator `acc` (dropping self-moves). */
export function xaBeA64CcswSubstList(xs: unknown, remapM: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    const rw = xaBeA64RcsSubstIns(head(xs), remapM);
    return xaBeA64CcswSubstList(tail(xs), remapM, (al_eq(rw, sym("drop")) ? acc : cons(rw, acc)));
  }
}

/** Emit one Case-A cold-call bridge block (with counted GC header/nil-fills when `counted-p`) onto reversed `acc`. */
export function xaBeA64CcswEmitBridgeA(cb: unknown, fr: unknown, csGc: unknown, csRaw: unknown, remapM: unknown, liveAfter: unknown, acc: unknown): unknown {
  const lbl = nth(1n, cb);
  const setup = nth(2n, cb);
  const callee = nth(3n, cb);
  const post = nth(4n, cb);
  const term = nth(5n, cb);
  const countedP = xaBeA64FrCountedP(fr);
  const nTot = (al_truthy(countedP) ? xaBeA64FrNTot(fr) : 0n);
  const gcPr = (
    al_truthy(countedP)
      ? xaBeA64CcswSlotPairs(csGc, liveAfter, remapM, -16n, null)
      : cons(null, -16n)
  );
  const gcSaves = head(gcPr);
  const nGcUsed = xaListLen(gcSaves);
  const nNil = (al_truthy(countedP) ? al_wrap((nTot - nGcUsed)) : 0n);
  const rawOff0 = al_wrap((-16n - al_wrap((8n * nTot))));
  const rawPr = xaBeA64CcswSlotPairs(csRaw, liveAfter, remapM, rawOff0, null);
  const rawSaves = head(rawPr);
  const totSlots = al_wrap((nTot + xaListLen(rawSaves)));
  const frameSz = xaBeA64AlignUp(al_wrap((8n + al_wrap((8n * totSlots)))), 16n);
  const a0 = cons(
    [sym("sub-i"), 31n, 31n, frameSz],
    cons(
      [sym("mov-rr"), 29n, 31n],
      cons([sym("stp-pre"), 29n, 30n, 31n, -2n], cons([sym("lbl"), lbl], acc))
    )
  );
  const a1 = (
    (nTot > 0n)
      ? cons([sym("stur-x"), 16n, 29n, -8n], cons([sym("movz"), 16n, nTot, 0n], a0))
      : cons([sym("stur-x"), 31n, 29n, -8n], a0)
  );
  const a2 = xaBeA64CcswEmitSaves(gcSaves, a1);
  const __th_1 = ((nNil > 0n) ? xaBeA64CcswEmitNils(nNil, tail(gcPr), cons([sym("movz"), 16n, 7n, 0n], a2)) : a2);
  const __th_2 = xaBeA64CcswEmitSaves(rawSaves, __th_1);
  const __th_3 = xaBeA64CcswSubstList(setup, remapM, __th_2);
  const __th_4 = cons(xaBeA64CcswBl(cb, 8n), __th_3);
  const __th_5 = xaBeA64CcswEmitLoads(gcSaves, __th_4);
  const __th_6 = xaBeA64CcswEmitLoads(rawSaves, __th_5);
  const __th_7 = xaBeA64CcswSubstList(post, remapM, __th_6);
  const __th_8 = cons([sym("mov-rr"), 31n, 29n], __th_7);
  const __th_9 = cons([sym("ldp-post"), 29n, 30n, 31n, 2n], __th_8);
  return cons(term, __th_9);
}

/**
 * The call instruction of cold-block spec `cb`: its original object (element `k`) when kept, else a fresh
 * `bl callee` (the dump evidence binds calls by object identity).
 */
export function xaBeA64CcswBl(cb: unknown, k: unknown): unknown {
  const o = ((xaListLen(cb) > k) ? nth(k, cb) : null);
  if (pairp(o)) {
    return o;
  } else {
    return [sym("bl"), nth(3n, cb)];
  }
}

/** Emit all partitioned hot items and cold bridges onto reversed accumulator `acc`. */
export function xaBeA64CcswEmitItems(items: unknown, fr: unknown, pro: unknown, anyFp: unknown, csGc: unknown, csRaw: unknown, remapM: unknown, coldLiveM: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return reverse(acc);
  } else {
    const it = head(items);
    const tag = head(it);
    if (al_eq(tag, sym("trap"))) {
      const a0 = xaBeA64CcswSubstList(nth(2n, it), remapM, cons([sym("lbl"), nth(1n, it)], acc));
      const a1 = cons(
        [sym("brk"), 0n],
        cons(
          xaBeA64CcswBl(it, 5n),
          cons([sym("mov-rr"), 29n, 31n], cons([sym("stp-pre"), 29n, 30n, 31n, -2n], a0))
        )
      );
      return xaBeA64CcswEmitItems(tail(items), fr, pro, anyFp, csGc, csRaw, remapM, coldLiveM, a1);
    } else if (al_eq(tag, sym("cold"))) {
      if (al_truthy(anyFp)) {
        const a0 = xaRevPrepend(pro, cons([sym("lbl"), nth(1n, it)], acc));
        const a1 = xaRevPrepend(nth(2n, it), a0);
        const a2 = cons(xaBeA64CcswBl(it, 8n), a1);
        const a3 = xaRevPrepend(nth(4n, it), a2);
        const a4 = cons(nth(5n, it), cons([sym("ldp-post"), 29n, 30n, 31n, 2n], cons([sym("mov-rr"), 31n, 29n], a3)));
        return xaBeA64CcswEmitItems(tail(items), fr, pro, anyFp, csGc, csRaw, remapM, coldLiveM, a4);
      } else {
        const a1 = xaBeA64CcswEmitBridgeA(it, fr, csGc, csRaw, remapM, (coldLiveM.get(nth(1n, it)) ?? null), acc);
        return xaBeA64CcswEmitItems(tail(items), fr, pro, anyFp, csGc, csRaw, remapM, coldLiveM, a1);
      }
    } else {
      const rw = ((al_len(remapM) === 0n) ? it : xaBeA64RcsSubstIns(it, remapM));
      return xaBeA64CcswEmitItems(tail(items), fr, pro, anyFp, csGc, csRaw, remapM, coldLiveM, (al_eq(rw, sym("drop")) ? acc : cons(rw, acc)));
    }
  }
}

/**
 * Cold-call frameless hot-path shrink-wrapping: when a framed function's ONLY calls are cold slow-path runtime helpers
 * (`rt_b_vec_ref`, `rt_b_char_code_at`, `rt_alloc`, `rt_add2`, etc.) or noreturn traps and its hot path uses zero
 * stack slots, strip the function prologue/epilogue completely, remap callee-saved `x19..x25` into free caller-saved
 * GPRs on the hot path, and materialize counted GC-safe bridge frames strictly inside each cold call block.
 */
export function xaBeA64ColdCallSwEx(ir: unknown, fr: unknown, cloSelfVids: unknown, hasFpGetP: unknown, callUseM: unknown, rawMvP: unknown, cmod: unknown): unknown {
  if (((ir === null) ||
    al_truthy(xaBeA64FrFramelessP(fr)) ||
    (!(xaBeA64FrProfFid(fr) === null)) ||
    al_truthy(xaBeA64FrHasSimd(fr)) ||
    (!(xaBeA64FrSavedFpsave(fr) === null)) ||
    (xaBeA64FrAllocaBase(fr) < 0n) ||
    al_truthy(hasFpGetP) ||
    al_truthy(xaCmodSandboxP(cmod)) ||
    (xaBeA64FrTotBelow(fr) > 4095n) ||
    (xaBeA64FrNTot(fr) > 24n))) {
    return ir;
  } else {
    const sp = xaBeA64SwSplitPro(ir, 0n, null, null, null, null, 0n, 0n);
    if (((sp === null) || (!(nth(3n, sp) === 0n)))) {
      return ir;
    } else {
      const prePro = nth(0n, sp);
      const pro = nth(1n, sp);
      const rest = nth(2n, sp);
      const part = xaBeA64CcswPartition(rest, null, 0n, null, null);
      const ue1617 = (
        al_truthy(nth(0n, part))
          ? al_or(xaBeA64PeepRegUeP(rest, 16n, true), () => xaBeA64PeepRegUeP(rest, 17n, true))
          : true
      );
      if ((al_truthy(ue1617) || (!(al_truthy(nth(0n, part)))))) {
        return ir;
      } else {
        const items = nth(1n, part);
        const anyFp = nth(3n, part);
        const allMask = xaBeA64CcswItemsMask(items, callUseM, 0n);
        const csUsed = xaBeA64CcswCsList(allMask, 19n, null);
        if ((al_truthy(anyFp) && (!(csUsed === null)))) {
          return ir;
        } else if ((csUsed === null)) {
          return xaAppendFast(
            prePro,
            xaBeA64CcswEmitItems(items, fr, pro, anyFp, null, null, new Map(), new Map(), null)
          );
        } else {
          const countedP = xaBeA64FrCountedP(fr);
          const csGc = (al_truthy(countedP) ? xaBeA64CcswCsList((allMask & 7864320n), 19n, null) : null);
          const csRaw = (al_truthy(countedP) ? xaBeA64CcswCsList((allMask & 58720256n), 23n, null) : csUsed);
          const ecPr = xaBeA64CcswEntryCopies(items, null);
          const restMask = xaBeA64CcswItemsMask(tail(ecPr), callUseM, (pairp(cloSelfVids) ? 512n : 0n));
          const remapM = (
            (al_truthy(countedP) && (xaListLen(csGc) > xaBeA64FrNTot(fr)))
              ? null
              : xaBeA64CcswAssign(csUsed, head(ecPr), restMask, 0n, new Map())
          );
          if ((remapM === null)) {
            return ir;
          } else {
            const rawOffs = xaAppendFast(xaBeA64FrSavedRawOffs(fr), xaBeA64FrSavedRawsave(fr));
            const sb = xaBeA64RcsBuildSaved(rawOffs, null, new Map(), 0n);
            const csOffM = nth(1n, sb);
            const csMask = (allMask & 66584576n);
            const coldLblM = xaBeA64CcswColdLblSet(items, new Map());
            const coldLiveM = xaBeA64CcswSolveColdLives(rest, csMask, csOffM, coldLblM, callUseM, rawMvP);
            if ((coldLiveM === null)) {
              return ir;
            } else {
              return xaAppendFast(
                prePro,
                xaBeA64CcswEmitItems(items, fr, pro, null, csGc, csRaw, remapM, coldLiveM, null)
              );
            }
          }
        }
      }
    }
  }
}

/** Legacy wrapper for `xa-be-a64-cold-call-sw-ex` (`raw-mv-p = nil`). */
export function xaBeA64ColdCallSw(ir: unknown, fr: unknown, cloSelfVids: unknown, hasFpGetP: unknown, callUseM: unknown, cmod: unknown): unknown {
  return xaBeA64ColdCallSwEx(ir, fr, cloSelfVids, hasFpGetP, callUseM, null, cmod);
}

/**
 * Early-exit AArch64 prologue shrink-wrapping: hoists pure entry checks, temp-renamed checks (`x10..x15, x8`),
 * framed-target prefix branches, direct/1-hop-split/2-way/inverted-split early exits, and pure entry loops above
 * `stp x29, x30, [sp, #-16]!` while keeping exact 16-byte `sp` alignment and `BTBL` backtraces on trap stubs.
 */
export function xaBeA64ShrinkWrap(ir: unknown, fr: unknown, noguardP: unknown, hasFpGetP: unknown, cmod: unknown): unknown {
  if (((ir === null) ||
    al_truthy(xaBeA64FrFramelessP(fr)) ||
    (!(xaBeA64FrProfFid(fr) === null)) ||
    (xaBeA64FrAllocaBase(fr) < 0n) ||
    al_truthy(hasFpGetP) ||
    al_truthy(xaCmodSandboxP(cmod)))) {
    return cons(ir, cmod);
  } else {
    const sp = xaBeA64SwSplitPro(ir, 0n, null, null, null, null, 0n, 0n);
    if ((sp === null)) {
      return cons(ir, cmod);
    } else {
      const prePro = nth(0n, sp);
      const pro = nth(1n, sp);
      const rest = nth(2n, sp);
      const spillM = nth(3n, sp);
      const forbidWm = (536608768n | spillM);
      const proLen = xaListLen(pro);
      const allowSplit = al_bool((proLen <= 16n));
      const mayPloop = (
        (spillM === 0n)
          ? (
            al_truthy(allowSplit)
              ? (
                pairp(rest)
                  ? (al_eq(head(head(rest)), sym("lbl")) ? xaBeA64PeepLocalLblP(head(tail(head(rest)))) : null)
                  : null
              )
              : null
          )
          : null
      );
      const ploopSc = (
        al_truthy(mayPloop)
          ? (() => {
            const hdr = head(tail(head(rest)));
            return xaBeA64SwScanPureLoop(tail(rest), hdr, 0n, mapPut(new Map(), hdr, true), null, [head(rest)]);
          })()
          : null
      );
      const candM = (
        (!(ploopSc === null))
          ? null
          : xaBeA64SwPrefixCands(rest, new Map(), new Map(), forbidWm, null, null, null, null)
      );
      if (((ploopSc === null) && (candM === null))) {
        return cons(ir, cmod);
      } else {
        const epiLblM = xaBeA64SwCollectEpiLbls(rest, new Map());
        const allExitM = xaBeA64SwCollectAllExits(rest, epiLblM, new Map());
        const ex2M = (al_truthy(allowSplit) ? xaBeA64SwCollectExit2s(rest, allExitM, epiLblM, allExitM) : allExitM);
        const ue1617 = xaBeA64PeepRegs1617UeLoop(rest, null, null, 0n);
        const x16Ok = al_bool(((ue1617 & 1n) === 0n));
        const x17Ok = al_bool(((ue1617 & 2n) === 0n));
        const ploop = (
          (!(ploopSc === null))
            ? xaBeA64SwTryPureLoop(prePro, pro, rest, ex2M, x16Ok, x17Ok, cmod)
            : null
        );
        if ((!(ploop === null))) {
          return ploop;
        } else {
          const candM1 = (
            (candM === null)
              ? xaBeA64SwPrefixCands(rest, new Map(), new Map(), forbidWm, null, null, null, null)
              : candM
          );
          if ((candM1 === null)) {
            return cons(ir, cmod);
          } else {
            const es = xaBeA64SwScanExits(
              rest,
              rest,
              candM1,
              epiLblM,
              ex2M,
              allowSplit,
              x16Ok,
              x17Ok,
              null,
              new Map(),
              new Map(),
              new Map()
            );
            const cleanM = nth(0n, es);
            const refM = nth(1n, es);
            const fallM = nth(2n, es);
            if ((al_len(cleanM) === 0n)) {
              return cons(ir, cmod);
            } else {
              const st = [rest, cleanM, allowSplit, x16Ok, x17Ok, proLen];
              const cut = xaBeA64SwScanPrefixR6(
                rest,
                st,
                new Map(),
                new Map(),
                null,
                forbidWm,
                0n,
                0n,
                null,
                0n,
                null,
                null,
                null,
                null,
                null
              );
              if ((cut === null)) {
                return cons(ir, cmod);
              } else {
                const restores = nth(1n, cut);
                const rem0 = nth(2n, cut);
                const joinLbl = nth(3n, cut);
                const joinOrig = nth(4n, cut);
                const remLbl = ((pairp(rem0) && al_eq(head(head(rem0)), sym("lbl"))) ? nth(1n, head(rem0)) : null);
                const flp = ((!(remLbl === null)) ? xaCmodLabel(".Lswf_", cmod) : cons(null, cmod));
                const fallLbl = head(flp);
                const cmod0 = tail(flp);
                const rw = xaBeA64SwRewritePfx(reverse(nth(0n, cut)), pro, remLbl, fallLbl, restores, rest, new Map(), new Map(), cmod0, null, null);
                const pfxRw = nth(0n, rw);
                const stubs = nth(1n, rw);
                const hrefM = nth(2n, rw);
                const cmod1 = nth(3n, rw);
                const proWithFl = ((fallLbl === null) ? pro : cons([sym("lbl"), fallLbl], pro));
                const restores1 = xaBeA64SwPruneRestores(restores, rem0, null);
                if ((!(joinLbl === null))) {
                  const lp = xaCmodLabel(".Lswb_", cmod1);
                  const blbl = head(lp);
                  const cmod2 = tail(lp);
                  const tail0 = ((stubs === null) ? rem0 : xaAppendFast(rem0, stubs));
                  const afterPro = xaAppendFast(
                    restores1,
                    cons([sym("b"), blbl], xaAppendFast(joinOrig, cons([sym("lbl"), blbl], tail0)))
                  );
                  const ir1 = xaAppendFast(prePro, xaAppendFast(pfxRw, xaAppendFast(proWithFl, afterPro)));
                  return cons(ir1, cmod2);
                } else {
                  const deadM = xaBeA64SwDeadLbls(mapKeys(hrefM), hrefM, refM, fallM, cleanM, new Map());
                  const rem1 = ((al_len(deadM) > 0n) ? xaBeA64SwDropDeadExits(rem0, deadM, null, null) : rem0);
                  const tail_2 = ((stubs === null) ? rem1 : xaAppendFast(rem1, stubs));
                  const body1 = ((restores1 === null) ? tail_2 : xaAppendFast(restores1, tail_2));
                  const ir1 = xaAppendFast(prePro, xaAppendFast(pfxRw, xaAppendFast(proWithFl, body1)));
                  return cons(ir1, cmod1);
                }
              }
            }
          }
        }
      }
    }
  }
}

/** Allocate one direct string alias label (`xjtb_*`) for an edge-copy-free jump-table target block. */
export function xaBeA64JtblRegBref(bref0: unknown, airFn: unknown, ctx0: unknown, jmap: unknown, cmod: unknown): unknown {
  const bjoinM = al_at(ctx0, 9n);
  const bref = ((bjoinM === null) ? bref0 : xaBeA64ResolveBref(bref0, bjoinM, 6n));
  const dstBid = ((al_at(ctx0, 7n)).get(xaAirVOpArg1(bref)) ?? null);
  if (((dstBid === null) ||
    jmap.has(dstBid) ||
    al_truthy(xaBeA64EdgeHasConstP(xaAirVOpArg2(bref))) ||
    pairp(xaBeA64BrefEdgeMovs(bref, airFn, ctx0)))) {
    return cons(jmap, cmod);
  } else {
    const lp = xaCmodNextId(cmod);
    const cm1 = tail(lp);
    const lbl = xaObjSym("xjtb_", head(lp), cm1);
    return cons(mapPut(jmap, dstBid, lbl), cm1);
  }
}

/** Register direct jump-table block labels for all arms of one dense switch. */
export function xaBeA64JtblRegArms(arms: unknown, airFn: unknown, ctx0: unknown, jmap: unknown, cmod: unknown): unknown {
  if ((arms === null)) {
    return cons(jmap, cmod);
  } else {
    const r = xaBeA64JtblRegBref(xaAirVOpArg2(head(arms)), airFn, ctx0, jmap, cmod);
    return xaBeA64JtblRegArms(tail(arms), airFn, ctx0, head(r), tail(r));
  }
}

/** Scan a function's blocks once to assign direct string labels to edge-copy-free jump-table target blocks. */
export function xaBeA64CollectJtblBlks(blks: unknown, i: unknown, n: unknown, airFn: unknown, ctx0: unknown, jmap: unknown, cmod: unknown): unknown {
  if ((i >= n)) {
    return cons(jmap, cmod);
  } else {
    const blk = xaAirVBlkAt(blks, i);
    const tm = xaAirBlkTerm(blk);
    if (((!(tm === null)) && al_equal(xaBeA64OpStr(xaAirTermOp(tm)), "switch"))) {
      const jinfo = xaBeA64SwitchJtblInfoFn(airFn, xaAirTermArgs(tm), xaAirFnValtbl(airFn));
      if ((jinfo === null)) {
        return xaBeA64CollectJtblBlks(blks, al_wrap((i + 1n)), n, airFn, ctx0, jmap, cmod);
      } else {
        const r1 = xaBeA64JtblRegBref(nth(5n, jinfo), airFn, ctx0, jmap, cmod);
        const r2 = xaBeA64JtblRegArms(nth(4n, jinfo), airFn, ctx0, head(r1), tail(r1));
        return xaBeA64CollectJtblBlks(blks, al_wrap((i + 1n)), n, airFn, ctx0, head(r2), tail(r2));
      }
    } else {
      return xaBeA64CollectJtblBlks(blks, al_wrap((i + 1n)), n, airFn, ctx0, jmap, cmod);
    }
  }
}

/**
 * Scan emitted block order for cold single-GPR 0-FP `ret` blocks that can share a framed epilogue
 * without adding branches to any hot return path. Returns `(host-bid . cold-map)` or nil.
 */
export function xaBeA64FindSharedEpi(ord: unknown, blks: unknown, rets: unknown, valtbl: unknown, hotBid: unknown, firstCold: unknown, coldM: unknown): unknown {
  if ((ord === null)) {
    const host = ((!(hotBid === null)) ? hotBid : firstCold);
    const nc = al_len(coldM);
    if (((!(host === null)) && (((!(hotBid === null)) && (nc >= 1n)) || (nc >= 2n)))) {
      return cons(host, coldM);
    } else {
      return null;
    }
  } else {
    const bid = head(ord);
    const blk = xaAirVBlkAt(blks, bid);
    const tm = xaAirBlkTerm(blk);
    if (((!(tm === null)) && al_equal(xaBeA64OpStr(xaAirTermOp(tm)), "ret"))) {
      const part = xaBeA64PartitionRetArgs(xaAirTermArgs(tm), rets, valtbl, null, null);
      if (((tail(part) === null) && (xaListLen(head(part)) <= 1n))) {
        const coldP = xaAirVHasAttrP(xaAirBlkAttrs(blk), "cold");
        if (al_truthy(coldP)) {
          return xaBeA64FindSharedEpi(tail(ord), blks, rets, valtbl, hotBid, ((firstCold === null) ? bid : firstCold), mapPut(coldM, bid, true));
        } else {
          return xaBeA64FindSharedEpi(tail(ord), blks, rets, valtbl, ((hotBid === null) ? bid : hotBid), firstCold, coldM);
        }
      } else {
        return xaBeA64FindSharedEpi(tail(ord), blks, rets, valtbl, hotBid, firstCold, coldM);
      }
    } else {
      return xaBeA64FindSharedEpi(tail(ord), blks, rets, valtbl, hotBid, firstCold, coldM);
    }
  }
}

/** Emit one function's prologue, entry parameter setup, lowered blocks, shared cold epilogue, and cold stubs. */
export function xaBeA64EmitFnBodyEx(airLFn: unknown, raRes: unknown, locMap: unknown, vmap: unknown, fr: unknown, target: unknown, cloSelfVids: unknown, fnLblMap: unknown, dataMap: unknown, blkLblMap: unknown, bmap: unknown, useCntM: unknown, bjoinM: unknown, emitOrd: unknown, hasSwP: unknown, cmod1: unknown, evP: unknown): unknown {
  const fname = xaAirFnName(airLFn);
  const fnLbl = xaBeA64FnLbl(fname, fnLblMap);
  const fattrs = xaAirFnAttrs(airLFn);
  const noguardP = xaAirVHasAttrP(fattrs, "noguard");
  const entryAliases = xaBeA64FnEntryAliases(fattrs, null);
  const splanM = xaBeA64SavePlanMap(xaAirRaResSavePlan(raRes), new Map());
  const ctx0 = [fnLblMap, dataMap, locMap, vmap, fr, raRes, blkLblMap, bmap, useCntM, bjoinM, splanM];
  const blks = xaAirFnBlocks(airLFn);
  const jres = (
    al_truthy(hasSwP)
      ? xaBeA64CollectJtblBlks(blks, 0n, xaAirVNblks(blks), airLFn, ctx0, new Map(), cmod1)
      : cons(null, cmod1)
  );
  const cmod2 = tail(jres);
  const epiHit = (
    ((!al_truthy(xaBeA64FrFramelessP(fr))) && (xaBeA64FrProfFid(fr) === null))
      ? xaBeA64FindSharedEpi(emitOrd, blks, xaAirFnRets(airLFn), xaAirFnValtbl(airLFn), null, null, new Map())
      : null
  );
  const epiR = ((epiHit === null) ? cons(null, cmod2) : xaCmodLabel(".Lepi_", cmod2));
  const epiInfo = ((epiHit === null) ? null : [head(epiHit), head(epiR), tail(epiHit)]);
  const noTcP = xaBeA64FnNoTcP(airLFn);
  const ctx = [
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
    splanM,
    head(jres),
    epiInfo,
    cmod1,
    noTcP,
    evP
  ];
  const st0 = [null, null, xaDwsX64Reset(tail(epiR))];
  const st1 = xaBeA64EmitPrologueOpts(fnLbl, entryAliases, noguardP, fr, st0);
  const st2 = xaBeA64EmitEntryParamsDm(airLFn, raRes, locMap, vmap, fr, target, cloSelfVids, dataMap, st1);
  const st3 = xaBeA64LowerBlksLoop(emitOrd, airLFn, ctx, st2);
  const cold = reverse(nth(1n, st3));
  const irList = xaRevPrepend(nth(0n, st3), (al_truthy(evP) ? cons([sym("air-mark"), sym("cold")], cold) : cold));
  return cons(irList, xaDwsA64SaveMap(nth(2n, st3), xaDwsX64Map(st3)));
}

/** Emit one function's lowered AArch64 IR using default switch and bool-join settings. */
export function xaBeA64EmitFnBody(airLFn: unknown, raRes: unknown, locMap: unknown, vmap: unknown, fr: unknown, target: unknown, cloSelfVids: unknown, fnLblMap: unknown, dataMap: unknown, blkLblMap: unknown, bmap: unknown, useCntM: unknown, emitOrd: unknown, cmod1: unknown): unknown {
  return xaBeA64EmitFnBodyEx(airLFn, raRes, locMap, vmap, fr, target, cloSelfVids, fnLblMap, dataMap, blkLblMap, bmap, useCntM, null, emitOrd, true, cmod1, null);
}

/** Scan one AIR-L function's block terminators to check single-value return eligibility, returning `(cons ok-p tail-dep-lbls)`. */
export function xaBeA64SvScanBlks(blks: unknown, i: unknown, n: unknown, fnLblMap: unknown, deps: unknown): unknown {
  if ((i >= n)) {
    return cons(true, deps);
  } else {
    const blk = xaAirVBlkAt(blks, i);
    const tm = xaAirBlkTerm(blk);
    if ((tm === null)) {
      return xaBeA64SvScanBlks(blks, al_wrap((i + 1n)), n, fnLblMap, deps);
    } else {
      const top = xaBeA64OpStr(xaAirTermOp(tm));
      const targs = xaAirTermArgs(tm);
      if (al_equal(top, "ret")) {
        if ((xaListLen(targs) > 1n)) {
          return cons(null, null);
        } else {
          return xaBeA64SvScanBlks(blks, al_wrap((i + 1n)), n, fnLblMap, deps);
        }
      } else if ((al_equal(top, "tailcall") || al_equal(top, "tailcall.u"))) {
        const flbl = xaBeA64FnLbl(xaAirVCalleeName(targs), fnLblMap);
        return xaBeA64SvScanBlks(blks, al_wrap((i + 1n)), n, fnLblMap, cons(flbl, deps));
      } else if (al_equal(top, "tailcall.rt")) {
        const rnm = xaAirVCalleeName(targs);
        if (al_truthy(xaBeA64PeepRtSvP(rnm))) {
          return xaBeA64SvScanBlks(blks, al_wrap((i + 1n)), n, fnLblMap, deps);
        } else {
          return cons(null, null);
        }
      } else if ((al_equal(top, "tailcall.clo") || al_equal(top, "h.catch-ret"))) {
        return cons(null, null);
      } else {
        return xaBeA64SvScanBlks(blks, al_wrap((i + 1n)), n, fnLblMap, deps);
      }
    }
  }
}

/** True when `blks[i..n)` contains at least one `ret` or `tailcall*` exit (excludes 0-exit noreturn functions). */
// local
function xaBeA64SvHasExitP(blks: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const tm = xaAirBlkTerm(xaAirVBlkAt(blks, i));
    const top = ((tm === null) ? "" : xaBeA64OpStr(xaAirTermOp(tm)));
    if ((al_equal(top, "ret") ||
      al_equal(top, "tailcall") ||
      al_equal(top, "tailcall.u") ||
      al_equal(top, "tailcall.rt"))) {
      return true;
    } else {
      return xaBeA64SvHasExitP(blks, al_wrap((i + 1n)), n);
    }
  }
}

/**
 * Initial optimistic scan over `funcs`, returning `(cons sv-map dep-alist)` for greatest-fixpoint single-value pruning.
 * `raw-mv`, `sv-nomv*`, multi-value, `var-results`, and `noreturn`/0-exit functions never enter `sv-m`.
 */
export function xaBeA64SvInitLoop(funcs: unknown, fnLblMap: unknown, svM: unknown, deps: unknown): unknown {
  if ((funcs === null)) {
    return cons(svM, deps);
  } else {
    const fn = head(funcs);
    const blks = xaAirFnBlocks(fn);
    const nb = xaAirVNblks(blks);
    const attrs = xaAirFnAttrs(fn);
    const flbl = xaBeA64FnLbl(xaAirFnName(fn), fnLblMap);
    const sr = (
      (al_truthy(xaAirFnNoSvClearP(fn)) ||
        (xaListLen(xaAirFnRets(fn)) > 1n) ||
        al_truthy(xaAirVHasAttrP(attrs, "var-results")) ||
        al_truthy(xaAirVHasAttrP(attrs, "noreturn")) ||
        (!(al_truthy(xaBeA64SvHasExitP(blks, 0n, nb)))))
        ? cons(null, null)
        : xaBeA64SvScanBlks(blks, 0n, nb, fnLblMap, null)
    );
    if (al_truthy(head(sr))) {
      return xaBeA64SvInitLoop(tail(funcs), fnLblMap, mapPut(svM, flbl, true), ((tail(sr) === null) ? deps : cons(cons(flbl, tail(sr)), deps)));
    } else {
      return xaBeA64SvInitLoop(tail(funcs), fnLblMap, svM, deps);
    }
  }
}

/** Check whether every tailcall dependency label in `ds` remains present in `sv-m`. */
export function xaBeA64SvDepsOkP(ds: unknown, svM: unknown): unknown {
  if ((ds === null)) {
    return true;
  } else if ((!svM.has(head(ds)))) {
    return null;
  } else {
    return xaBeA64SvDepsOkP(tail(ds), svM);
  }
}

/** One pruning pass of greatest-fixpoint single-value analysis over `deps`, returning `(list sv-m1 next-deps changed-p)`. */
export function xaBeA64SvPrunePass(deps: unknown, svM: unknown, keep: unknown, chg: unknown): unknown {
  if ((deps === null)) {
    return [svM, keep, chg];
  } else {
    const ent = head(deps);
    const flbl = head(ent);
    if ((!svM.has(flbl))) {
      return xaBeA64SvPrunePass(tail(deps), svM, keep, chg);
    } else if (al_truthy(xaBeA64SvDepsOkP(tail(ent), svM))) {
      return xaBeA64SvPrunePass(tail(deps), svM, cons(ent, keep), chg);
    } else {
      return xaBeA64SvPrunePass(tail(deps), mapDel(svM, flbl), keep, true);
    }
  }
}

/** Iterate single-value tailcall pruning to a fixed point. */
export function xaBeA64SvFixpoint(deps: unknown, svM: unknown): unknown {
  const pr = xaBeA64SvPrunePass(deps, svM, null, null);
  if (al_truthy(nth(2n, pr))) {
    return xaBeA64SvFixpoint(nth(1n, pr), nth(0n, pr));
  } else {
    return nth(0n, pr);
  }
}

/** Compute the exact set of module function labels guaranteed to return with `[x28 + 224] == 0`. */
export function xaBeA64ComputeSvLbls(funcs: unknown, fnLblMap: unknown): unknown {
  const ir = xaBeA64SvInitLoop(funcs, fnLblMap, new Map(), null);
  if ((tail(ir) === null)) {
    return head(ir);
  } else {
    return xaBeA64SvFixpoint(tail(ir), head(ir));
  }
}

/** Zero-alloc prescan checking whether `xs` contains any fallthrough `(b L); (lbl L)` or adjacent same-reg reload. */
// local
function xaBeA64PeepHasFinalReloadP(xs: unknown, safeSlotMin: unknown, prev: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if ((al_eq(op, sym("b")) &&
      pairp(tail(xs)) &&
      al_eq(head(head(tail(xs))), sym("lbl")) &&
      al_equal(head(tail(ins)), head(tail(head(tail(xs))))))) {
      return true;
    } else if (((safeSlotMin < -8n) &&
      al_eq(op, sym("ldur-x")) &&
      al_equal(nth(2n, ins), 29n) &&
      (head(tail(ins)) < 29n) &&
      (nth(3n, ins) < -8n) &&
      (nth(3n, ins) >= safeSlotMin) &&
      (!(prev === null)) &&
      al_truthy((() => {
        switch (head(prev)) {
          case sym("stur-x"):
          {
            return al_equal(tail(prev), tail(ins));
          }
          case sym("stp-off"):
          {
            return (
              al_equal(nth(3n, prev), 29n)
                ? (() => {
                  const off = al_wrap((nth(4n, prev) * 8n));
                  const rt = head(tail(ins));
                  return (
                    (al_equal(nth(3n, ins), off) && al_equal(head(tail(prev)), rt)) ||
                    (al_equal(nth(3n, ins), al_wrap((off + 8n))) && al_equal(nth(2n, prev), rt))
                  );
                })()
                : null
            );
          }
          default:
          {
            return null;
          }
        }
      })()))) {
      return true;
    } else {
      return xaBeA64PeepHasFinalReloadP(tail(xs), safeSlotMin, ins);
    }
  }
}

/** Scan IR once to gather saturated label reference counts, non-fallthrough local labels, and whether any sinkable `mov-rr` exists. */
// local
function xaBeA64ScmScan(xs: unknown, prevTerm: unknown, refM: unknown, nfM: unknown, hasCand: unknown): unknown {
  if ((xs === null)) {
    return [refM, nfM, hasCand];
  } else {
    const ins = head(xs);
    const op = head(ins);
    switch (op) {
      case sym("lbl"):
      {
        const l = head(tail(ins));
        const nf1 = ((al_truthy(prevTerm) && al_truthy(xaBeA64PeepLocalLblP(l))) ? mapPut(nfM, l, true) : nfM);
        return xaBeA64ScmScan(tail(xs), null, refM, nf1, hasCand);
      }
      case sym("b"):
      case sym("b-far"):
      {
        return xaBeA64ScmScan(tail(xs), true, xaBeA64PeepBumpRef(refM, head(tail(ins))), nfM, hasCand);
      }
      case sym("br"):
      case sym("ret"):
      case sym("brk"):
      {
        return xaBeA64ScmScan(tail(xs), true, refM, nfM, hasCand);
      }
      case sym("u64-lbl"):
      case sym("addr"):
      {
        return xaBeA64ScmScan(tail(xs), null, xaBeA64PeepBumpRef(refM, head(tail(ins))), nfM, hasCand);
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
        return xaBeA64ScmScan(tail(xs), null, xaBeA64PeepBumpRef(refM, nth(2n, ins)), nfM, hasCand);
      }
      case sym("tbz"):
      case sym("tbz-far"):
      case sym("tbnz"):
      case sym("tbnz-far"):
      case sym("adr-str-x"):
      {
        return xaBeA64ScmScan(tail(xs), null, xaBeA64PeepBumpRef(refM, nth(3n, ins)), nfM, hasCand);
      }
      case sym("mov-rr"):
      {
        const d = head(tail(ins));
        const s = nth(2n, ins);
        const ok = (
          al_truthy(hasCand)
            ? hasCand
            : (
              al_bool((d >= 0n)) &&
              (
                al_bool((d <= 28n)) &&
                (
                  al_bool((s >= 0n)) &&
                  (
                    al_bool((s <= 28n)) &&
                    (
                      al_bool((!(d === s))) &&
                      (
                        al_bool((!(d === 16n))) &&
                        (al_bool((!(d === 17n))) && (al_bool((!(s === 16n))) && al_bool((!(s === 17n)))))
                      )
                    )
                  )
                )
              )
            )
        );
        return xaBeA64ScmScan(tail(xs), null, refM, nfM, ok);
      }
      default:
      {
        return xaBeA64ScmScan(tail(xs), null, refM, nfM, hasCand);
      }
    }
  }
}

/** Prove GPR bit `dbit` is unconditionally overwritten before any read within `fuel` straight-line fallthrough ops. */
// local
function xaBeA64ScmDeadFtP(xs: unknown, dbit: unknown, fuel: unknown): unknown {
  if (((xs === null) || (fuel <= 0n))) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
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
      case sym("bl"):
      case sym("blr"):
      case sym("br"):
      case sym("ret"):
      case sym("svc"):
      case sym("brk"):
      {
        return null;
      }
      default:
      {
        const ud = xaBeA64PeepLiveUd(ins, 0n, 0n, null);
        const use = (ud & 536870911n);
        const def_2 = (ud >> 29n);
        if ((!((use & dbit) === 0n))) {
          return null;
        } else if ((!((def_2 & dbit) === 0n))) {
          return true;
        } else {
          return xaBeA64ScmDeadFtP(tail(xs), dbit, al_wrap((fuel - 1n)));
        }
      }
    }
  }
}

/**
 * Match `(mov-rr d s)` followed by 0..4 non-conflicting ops and a conditional branch to a single-pred non-fallthrough label
 * where `d` is killed on the fallthrough path; returns the target label or nil.
 */
// local
function xaBeA64ScmMatch(xs: unknown, d: unknown, dbit: unknown, sbit: unknown, refM: unknown, nfM: unknown, insM: unknown, fuel: unknown): unknown {
  if (((xs === null) || (fuel < 0n))) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    switch (op) {
      case sym("lbl"):
      case sym("b"):
      case sym("b-far"):
      case sym("bl"):
      case sym("blr"):
      case sym("br"):
      case sym("ret"):
      case sym("svc"):
      case sym("brk"):
      {
        return null;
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
        const isTb = (
          al_eq(op, sym("tbz")) ||
          (al_eq(op, sym("tbz-far")) || (al_eq(op, sym("tbnz")) || al_eq(op, sym("tbnz-far"))))
        );
        const isBc = (al_eq(op, sym("bcond")) || al_eq(op, sym("bcond-far")));
        const tgt = (al_truthy(isTb) ? nth(3n, ins) : nth(2n, ins));
        if (((al_truthy(isBc) || (!(head(tail(ins)) === d))) &&
          al_truthy(xaBeA64PeepLocalLblP(tgt)) &&
          al_equal((refM.get(tgt) ?? null), 1n) &&
          nfM.has(tgt) &&
          (!insM.has(tgt)) &&
          al_truthy(xaBeA64ScmDeadFtP(tail(xs), dbit, 5n)))) {
          return tgt;
        } else {
          return null;
        }
      }
      default:
      {
        if ((fuel === 0n)) {
          return null;
        } else {
          const ud = xaBeA64PeepLiveUd(ins, 0n, 0n, null);
          const use = (ud & 536870911n);
          const def_2 = (ud >> 29n);
          if (((((use | def_2) & dbit) === 0n) && ((def_2 & sbit) === 0n))) {
            return xaBeA64ScmMatch(tail(xs), d, dbit, sbit, refM, nfM, insM, al_wrap((fuel - 1n)));
          } else {
            return null;
          }
        }
      }
    }
  }
}

/** Collect `(drop-m . ins-m)` maps of hot-path `mov-rr` instructions safe to sink into single-pred cold targets. */
// local
function xaBeA64ScmCollect(xs: unknown, idx: unknown, refM: unknown, nfM: unknown, dropM: unknown, insM: unknown): unknown {
  if ((xs === null)) {
    return cons(dropM, insM);
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (al_eq(op, sym("mov-rr"))) {
      const d = head(tail(ins));
      const s = nth(2n, ins);
      if (((d >= 0n) &&
        (d <= 28n) &&
        (s >= 0n) &&
        (s <= 28n) &&
        (!(d === s)) &&
        (!(d === 16n)) &&
        (!(d === 17n)) &&
        (!(s === 16n)) &&
        (!(s === 17n)))) {
        const tgt = xaBeA64ScmMatch(tail(xs), d, xaBeA64PeepGbit(d), xaBeA64PeepGbit(s), refM, nfM, insM, 4n);
        if ((tgt === null)) {
          return xaBeA64ScmCollect(tail(xs), al_wrap((idx + 1n)), refM, nfM, dropM, insM);
        } else {
          return xaBeA64ScmCollect(tail(xs), al_wrap((idx + 1n)), refM, nfM, mapPut(dropM, idx, true), mapPut(insM, tgt, ins));
        }
      } else {
        return xaBeA64ScmCollect(tail(xs), al_wrap((idx + 1n)), refM, nfM, dropM, insM);
      }
    } else {
      return xaBeA64ScmCollect(tail(xs), al_wrap((idx + 1n)), refM, nfM, dropM, insM);
    }
  }
}

/** Rewrite `xs` by dropping sunk `mov-rr` instructions at their original indices and inserting them at their target labels. */
// local
function xaBeA64ScmApply(xs: unknown, idx: unknown, dropM: unknown, insM: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    if (dropM.has(idx)) {
      return xaBeA64ScmApply(tail(xs), al_wrap((idx + 1n)), dropM, insM, acc);
    } else if ((al_eq(head(ins), sym("lbl")) && insM.has(head(tail(ins))))) {
      return xaBeA64ScmApply(tail(xs), al_wrap((idx + 1n)), dropM, insM, cons((insM.get(head(tail(ins))) ?? null), cons(ins, acc)));
    } else {
      return xaBeA64ScmApply(tail(xs), al_wrap((idx + 1n)), dropM, insM, cons(ins, acc));
    }
  }
}

/**
 * Zero-alloc lookahead checking whether a `mov-rr d s` is followed within 0..4 ops by a local conditional branch
 * whose fallthrough kills `d`.
 */
// local
function xaBeA64ScmQuickHitP(xs: unknown, d: unknown, dbit: unknown, sbit: unknown, fuel: unknown): unknown {
  if (((xs === null) || (fuel < 0n))) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    switch (op) {
      case sym("lbl"):
      case sym("b"):
      case sym("b-far"):
      case sym("bl"):
      case sym("blr"):
      case sym("br"):
      case sym("ret"):
      case sym("svc"):
      case sym("brk"):
      {
        return null;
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
        const isTb = (
          al_eq(op, sym("tbz")) ||
          (al_eq(op, sym("tbz-far")) || (al_eq(op, sym("tbnz")) || al_eq(op, sym("tbnz-far"))))
        );
        const isBc = (al_eq(op, sym("bcond")) || al_eq(op, sym("bcond-far")));
        const tgt = (al_truthy(isTb) ? nth(3n, ins) : nth(2n, ins));
        return (
          al_truthy((al_truthy(isBc) ? isBc : al_bool((!(head(tail(ins)) === d)))))
            ? (al_truthy(xaBeA64PeepLocalLblP(tgt)) ? xaBeA64ScmDeadFtP(tail(xs), dbit, 5n) : null)
            : null
        );
      }
      default:
      {
        if ((fuel === 0n)) {
          return null;
        } else {
          const ud = xaBeA64PeepLiveUd(ins, 0n, 0n, null);
          const use = (ud & 536870911n);
          const def_2 = (ud >> 29n);
          if (((((use | def_2) & dbit) === 0n) && ((def_2 & sbit) === 0n))) {
            return xaBeA64ScmQuickHitP(tail(xs), d, dbit, sbit, al_wrap((fuel - 1n)));
          } else {
            return null;
          }
        }
      }
    }
  }
}

/** Zero-alloc prescan checking whether `ir` has any potential cold-branch `mov-rr` candidate before building label maps. */
// local
function xaBeA64ScmQuickP(xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else {
    const ins = head(xs);
    if ((al_eq(head(ins), sym("mov-rr")) &&
      al_truthy((() => {
        const d = head(tail(ins));
        const s = nth(2n, ins);
        return (
          (d >= 0n)
            ? (
              (d <= 28n)
                ? (
                  (s >= 0n)
                    ? (
                      (s <= 28n)
                        ? (
                          (!(d === s))
                            ? (
                              (!(d === 16n))
                                ? (
                                  (!(d === 17n))
                                    ? (
                                      (!(s === 16n))
                                        ? (
                                          (!(s === 17n))
                                            ? xaBeA64ScmQuickHitP(tail(xs), d, xaBeA64PeepGbit(d), xaBeA64PeepGbit(s), 4n)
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
      return true;
    } else {
      return xaBeA64ScmQuickP(tail(xs));
    }
  }
}

/**
 * Sink hot-path `mov-rr` instructions across 0..4 non-conflicting ops and a conditional branch into single-predecessor
 * non-fallthrough target blocks whenever the destination register is killed on the fallthrough path.
 */
export function xaBeA64PeepSinkColdMov(ir: unknown): unknown {
  if (((ir === null) || (!al_truthy(xaBeA64ScmQuickP(ir))))) {
    return ir;
  } else {
    const sc = xaBeA64ScmScan(ir, null, new Map(), new Map(), null);
    const refM = nth(0n, sc);
    const nfM = nth(1n, sc);
    const hasCand = nth(2n, sc);
    if (((!al_truthy(hasCand)) || (al_len(nfM) === 0n))) {
      return ir;
    } else {
      const cm = xaBeA64ScmCollect(ir, 0n, refM, nfM, new Map(), new Map());
      if ((al_len(head(cm)) === 0n)) {
        return ir;
      } else {
        return xaBeA64ScmApply(ir, 0n, head(cm), tail(cm), null);
      }
    }
  }
}

/** Drop unreachable dead `(b L)` (and its preceding unreferenced local labels) after an unconditional control transfer. */
// local
function xaBeA64PeepDropDeadJmps(xs: unknown, refM: unknown, dead: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (al_eq(op, sym("lbl"))) {
      const l = head(tail(ins));
      if ((al_truthy(xaBeA64PeepLocalLblP(l)) && (!refM.has(l)))) {
        return xaBeA64PeepDropDeadJmps(tail(xs), refM, dead, acc);
      } else {
        return xaBeA64PeepDropDeadJmps(tail(xs), refM, null, cons(ins, acc));
      }
    } else if ((al_truthy(dead) && al_eq(op, sym("b")))) {
      return xaBeA64PeepDropDeadJmps(tail(xs), refM, true, acc);
    } else if ((al_eq(op, sym("b")) ||
      al_eq(op, sym("b-far")) ||
      al_eq(op, sym("br")) ||
      al_eq(op, sym("ret")) ||
      al_eq(op, sym("brk")))) {
      return xaBeA64PeepDropDeadJmps(tail(xs), refM, true, cons(ins, acc));
    } else {
      return xaBeA64PeepDropDeadJmps(tail(xs), refM, null, cons(ins, acc));
    }
  }
}

/** Fast single-purpose scan collecting only local `L: b M` mappings (zero `cond-m` map allocation) and fallthrough `b L`. */
// local
function xaBeA64PeepBuildJmpOnly(xs: unknown, jmpM: unknown, hasFt: unknown): unknown {
  if ((xs === null)) {
    return cons(jmpM, hasFt);
  } else {
    const ins = head(xs);
    const r1 = tail(xs);
    const op = head(ins);
    if ((al_eq(op, sym("lbl")) && al_truthy(xaBeA64PeepLocalLblP(head(tail(ins)))))) {
      const l = head(tail(ins));
      const tl = xaBeA64PeepFirstNonlblTail(r1);
      const nxt = ((tl === null) ? null : head(tl));
      if (((!(nxt === null)) &&
        al_eq(head(nxt), sym("b")) &&
        al_truthy(xaBeA64PeepLocalLblP(head(tail(nxt)))) &&
        (!(al_equal(head(tail(nxt)), l))))) {
        return xaBeA64PeepBuildJmpOnly(r1, mapPut(jmpM, l, head(tail(nxt))), hasFt);
      } else {
        return xaBeA64PeepBuildJmpOnly(r1, jmpM, hasFt);
      }
    } else if (((!al_truthy(hasFt)) &&
      al_eq(op, sym("b")) &&
      al_truthy(xaBeA64PeepLeadingLblP(r1, head(tail(ins)))))) {
      return xaBeA64PeepBuildJmpOnly(r1, jmpM, true);
    } else {
      return xaBeA64PeepBuildJmpOnly(r1, jmpM, hasFt);
    }
  }
}

/** Fast late jump-threading pass after shrink-wrap/DCE: threads local `L: b M` chains (preserving `bp-lbls`) and drops orphaned `b M`. */
// local
function xaBeA64PeepThreadJmpsLate(irList: unknown, bpLbls: unknown): unknown {
  const r = xaBeA64PeepBuildJmpOnly(irList, new Map(), null);
  const jm = xaBeA64PeepDropKeys(head(r), bpLbls);
  const hasJm = al_bool((al_len(jm) > 0n));
  if ((!(al_truthy(hasJm) || al_truthy(tail(r))))) {
    return irList;
  } else {
    const rw = xaBeA64PeepRewriteJmpsEx(irList, (al_truthy(hasJm) ? jm : null), null, null);
    const refs = (al_truthy(hasJm) ? xaBeA64PeepCountRefs(rw, new Map()) : null);
    if ((refs === null)) {
      return rw;
    } else {
      return xaBeA64PeepDropDeadJmps(rw, refs, null, null);
    }
  }
}

/**
 * Drop an adjacent same-register reload of a private frame slot or a fallthrough `(b L); (lbl L)` after late passes.
 * Keep the store (including GC roots), and never cross a label, call, or other instruction.
 */
export function xaBeA64PeepFinalReloads(xs: unknown, safeSlotMin: unknown, acc: unknown): unknown {
  if (((acc === null) && (!(al_truthy(xaBeA64PeepHasFinalReloadP(xs, safeSlotMin, null)))))) {
    return xs;
  } else {
    return xaBeA64PeepFinalReloadsLoop(xs, safeSlotMin, acc);
  }
}

/** Rewriting loop for `xa-be-a64-peep-final-reloads` invoked only when at least one reload or fallthrough jump exists. */
// local
function xaBeA64PeepFinalReloadsLoop(xs: unknown, safeSlotMin: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const previous = ((acc === null) ? null : head(acc));
    if ((al_eq(head(ins), sym("b")) &&
      pairp(tail(xs)) &&
      al_eq(head(head(tail(xs))), sym("lbl")) &&
      al_equal(head(tail(ins)), head(tail(head(tail(xs))))))) {
      return xaBeA64PeepFinalReloadsLoop(tail(xs), safeSlotMin, acc);
    } else if (((safeSlotMin < -8n) &&
      al_eq(head(ins), sym("ldur-x")) &&
      al_equal(nth(2n, ins), 29n) &&
      (head(tail(ins)) < 29n) &&
      (nth(3n, ins) < -8n) &&
      (nth(3n, ins) >= safeSlotMin) &&
      (!(previous === null)) &&
      al_truthy((() => {
        switch (head(previous)) {
          case sym("stur-x"):
          {
            return al_equal(tail(previous), tail(ins));
          }
          case sym("stp-off"):
          {
            return (
              al_equal(nth(3n, previous), 29n)
                ? (() => {
                  const off = al_wrap((nth(4n, previous) * 8n));
                  const rt = head(tail(ins));
                  return (
                    (al_equal(nth(3n, ins), off) && al_equal(head(tail(previous)), rt)) ||
                    (al_equal(nth(3n, ins), al_wrap((off + 8n))) && al_equal(nth(2n, previous), rt))
                  );
                })()
                : null
            );
          }
          default:
          {
            return null;
          }
        }
      })()))) {
      return xaBeA64PeepFinalReloadsLoop(tail(xs), safeSlotMin, acc);
    } else {
      return xaBeA64PeepFinalReloadsLoop(tail(xs), safeSlotMin, cons(ins, acc));
    }
  }
}

/** Check whether one block contains any volatile memory op (`l.load.vol` or `l.store.vol`). */
// local
function xaBeA64BlkHasVolP(insts: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else if (al_truthy((() => {
    const op = xaAirInstOp(xaAirVInstAt(insts, i));
    return (
      al_eq(op, sym("l.load.vol")) ||
      (al_equal(op, "l.load.vol") || (al_eq(op, sym("l.store.vol")) || al_equal(op, "l.store.vol")))
    );
  })())) {
    return true;
  } else {
    return xaBeA64BlkHasVolP(insts, al_wrap((i + 1n)), n);
  }
}

/** Check whether any block in `blks` contains a volatile load or store, so post-peephole LDP/STP pairing stays frame-only. */
// local
function xaBeA64FnHasVolP(blks: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const insts = xaAirBlkInsts(xaAirVBlkAt(blks, i));
    if (al_truthy(xaBeA64BlkHasVolP(insts, 0n, xaAirVNinsts(insts)))) {
      return true;
    } else {
      return xaBeA64FnHasVolP(blks, al_wrap((i + 1n)), n);
    }
  }
}

/** Bit `(1 << r)` for allocatable caller-saved AArch64 GPRs `x0..x15`, or 0 for callee-saved/reserved registers. */
// local
function xaBeA64IpraRbit(r: unknown): unknown {
  if ((numberp(r) && (!f64p(r)) && (r >= 0n) && (r < 16n))) {
    return al_wrap((1n << (r & 63n)));
  } else {
    return 0n;
  }
}

/** String labels defined in one AArch64 function IR list (its entry label and aliases). */
// local
function xaBeA64IpraOwnLbls(ir: unknown, m: unknown): unknown {
  if ((ir === null)) {
    return m;
  } else if ((al_eq(head(head(ir)), sym("lbl")) && stringp(nth(1n, head(ir))))) {
    return xaBeA64IpraOwnLbls(tail(ir), mapPut(m, nth(1n, head(ir)), true));
  } else {
    return xaBeA64IpraOwnLbls(tail(ir), m);
  }
}

/** Map every string label defined in `ir` to `mask`. */
// local
function xaBeA64IpraPutLbls(ir: unknown, mask: unknown, m: unknown): unknown {
  if ((ir === null)) {
    return m;
  } else if ((al_eq(head(head(ir)), sym("lbl")) && stringp(nth(1n, head(ir))))) {
    return xaBeA64IpraPutLbls(tail(ir), mask, mapPut(m, nth(1n, head(ir)), mask));
  } else {
    return xaBeA64IpraPutLbls(tail(ir), mask, m);
  }
}

/** Caller-saved GPR clobber mask contributed by one AArch64 instruction, or -1 if outside the audited integer set. */
// local
function xaBeA64IpraInsMask(ins: unknown, own: unknown, lblM: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case sym("lbl"):
    case sym("align8"):
    case sym("align16"):
    case sym("align32"):
    case sym("nop"):
    case sym("ret"):
    case sym("brk"):
    case sym("dmb-ish"):
    case sym("dmb-ishld"):
    case sym("dmb-osh"):
    case sym("dmb-oshld"):
    case sym("dsb-ish"):
    case sym("dsb-ishst"):
    case sym("dsb-sy"):
    case sym("isb"):
    case sym("wfi"):
    case sym("yield"):
    case sym("clrex"):
    case sym("cmp-r"):
    case sym("cmp-sp"):
    case sym("cmp-r-asr63"):
    case sym("cmp-r-lsl"):
    case sym("cmp-r-lsr"):
    case sym("cmp-r-asr"):
    case sym("cmp-i"):
    case sym("cmp-i12"):
    case sym("cmn-i"):
    case sym("cmn-i12"):
    case sym("ccmp-i"):
    case sym("tst-r"):
    case sym("tst-r-lsl"):
    case sym("tst-r-lsr"):
    case sym("tst-r-asr"):
    case sym("tst-bm"):
    case sym("tst-bm0"):
    case sym("str-x"):
    case sym("stur-x"):
    case sym("str-w"):
    case sym("stur-w"):
    case sym("str-h"):
    case sym("stur-h"):
    case sym("str-b"):
    case sym("stur-b"):
    case sym("str-rx"):
    case sym("str-rw"):
    case sym("str-rh"):
    case sym("str-rb"):
    case sym("stlr-x"):
    case sym("stlr-w"):
    case sym("stlr-h"):
    case sym("stlr-b"):
    case sym("stp-off"):
    {
      return 0n;
    }
    case sym("stp-pre"):
    {
      if ((nth(3n, ins) === 31n)) {
        return 0n;
      } else {
        return -1n;
      }
    }
    case sym("b"):
    case sym("bl"):
    {
      return xaBeX64IpraTgtMask(head(tail(ins)), own, lblM);
    }
    case sym("bcond"):
    case sym("bcond-far"):
    case sym("cbz"):
    case sym("cbz-far"):
    case sym("cbnz"):
    case sym("cbnz-far"):
    {
      return xaBeX64IpraTgtMask(nth(2n, ins), own, lblM);
    }
    case sym("tbz"):
    case sym("tbz-far"):
    case sym("tbnz"):
    case sym("tbnz-far"):
    {
      return xaBeX64IpraTgtMask(nth(3n, ins), own, lblM);
    }
    case sym("ldp-off"):
    {
      return (xaBeA64IpraRbit(nth(1n, ins)) | xaBeA64IpraRbit(nth(2n, ins)));
    }
    case sym("ldp-post"):
    {
      if ((nth(3n, ins) === 31n)) {
        return (xaBeA64IpraRbit(nth(1n, ins)) | xaBeA64IpraRbit(nth(2n, ins)));
      } else {
        return -1n;
      }
    }
    case sym("mov-rr"):
    case sym("movz"):
    case sym("movn"):
    case sym("movk"):
    case sym("neg-r"):
    case sym("mvn-r"):
    case sym("add-i"):
    case sym("sub-i"):
    case sym("add-i12"):
    case sym("sub-i12"):
    case sym("adds-i"):
    case sym("subs-i"):
    case sym("adds-i12"):
    case sym("subs-i12"):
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
    case sym("and-r"):
    case sym("bic-r"):
    case sym("orr-r"):
    case sym("eor-r"):
    case sym("orn-r"):
    case sym("and-r-lsl"):
    case sym("and-r-lsr"):
    case sym("and-r-asr"):
    case sym("orr-r-lsl"):
    case sym("orr-r-lsr"):
    case sym("orr-r-asr"):
    case sym("eor-r-lsl"):
    case sym("eor-r-lsr"):
    case sym("eor-r-asr"):
    case sym("and-bm"):
    case sym("and-bm0"):
    case sym("orr-bm"):
    case sym("orr-bm0"):
    case sym("eor-bm"):
    case sym("eor-bm0"):
    case sym("mul"):
    case sym("smulh"):
    case sym("umulh"):
    case sym("madd"):
    case sym("msub"):
    case sym("sdiv"):
    case sym("udiv"):
    case sym("udiv32"):
    case sym("lslv"):
    case sym("lsrv"):
    case sym("asrv"):
    case sym("rorv"):
    case sym("rorv32"):
    case sym("ror-i32"):
    case sym("ror-i64"):
    case sym("ubfm"):
    case sym("sbfm"):
    case sym("rbit"):
    case sym("clz"):
    case sym("rev"):
    case sym("rev32"):
    case sym("cset"):
    case sym("csel"):
    case sym("csinc"):
    case sym("csinv"):
    case sym("csneg"):
    case sym("adr-lbl"):
    case sym("adr-lbl-add"):
    case sym("adr-ldr-x"):
    case sym("mrs-cntvct"):
    case sym("ldr-x"):
    case sym("ldur-x"):
    case sym("ldr-w"):
    case sym("ldur-w"):
    case sym("ldrsw-x"):
    case sym("ldursw-x"):
    case sym("ldr-h"):
    case sym("ldur-h"):
    case sym("ldrsh-x"):
    case sym("ldursh-x"):
    case sym("ldr-b"):
    case sym("ldur-b"):
    case sym("ldrsb-x"):
    case sym("ldursb-x"):
    case sym("ldr-rx"):
    case sym("ldr-rw"):
    case sym("ldrsw-rx"):
    case sym("ldr-rh"):
    case sym("ldrsh-rx"):
    case sym("ldr-rb"):
    case sym("ldrsb-rx"):
    case sym("ldar-x"):
    case sym("ldar-w"):
    case sym("ldar-h"):
    case sym("ldar-b"):
    case sym("ldaxr-x"):
    case sym("ldaxr-w"):
    case sym("ldaxr-h"):
    case sym("ldaxr-b"):
    case sym("stlxr-x"):
    case sym("stlxr-w"):
    case sym("stlxr-h"):
    case sym("stlxr-b"):
    case sym("casal-x"):
    case sym("casal-w"):
    case sym("casal-h"):
    case sym("casal-b"):
    {
      return xaBeA64IpraRbit(nth(1n, ins));
    }
    case sym("adr-str-x"):
    case sym("ldaddal-x"):
    case sym("ldaddal-w"):
    case sym("ldaddal-h"):
    case sym("ldaddal-b"):
    case sym("swpal-x"):
    case sym("swpal-w"):
    case sym("swpal-h"):
    case sym("swpal-b"):
    case sym("ldsetal-x"):
    case sym("ldsetal-w"):
    case sym("ldclral-x"):
    case sym("ldclral-w"):
    {
      return xaBeA64IpraRbit(nth(2n, ins));
    }
    default:
    {
      return -1n;
    }
  }
}

/** Union of caller-saved `x0..x15` clobber bits across `ir`, or -1 if any instruction is outside the audited set. */
// local
function xaBeA64IpraIrMask(ir: unknown, own: unknown, lblM: unknown, acc: unknown): unknown {
  if ((ir === null)) {
    return (acc & 65535n);
  } else {
    const m = xaBeA64IpraInsMask(head(ir), own, lblM);
    if ((m < 0n)) {
      return -1n;
    } else {
      return xaBeA64IpraIrMask(tail(ir), own, lblM, (acc | m));
    }
  }
}

/** True when instruction slice i..n-1 of one AIR block has no calls, safepoints, or GC ops (true leaf check). */
// local
function xaBeA64IpraInstsNogcP(insts: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const ins = xaAirVInstAt(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const attrs = xaAirInstAttrs(ins);
    if ((al_truthy(xaAirVHasAttrP(attrs, "safepoint")) ||
      al_equal(op, "l.gc.check") ||
      al_equal(op, "l.store.wb") ||
      al_equal(op, "h.case") ||
      al_equal(op, "h.catch.enter") ||
      al_equal(op, "call") ||
      al_equal(op, "call.u") ||
      al_equal(op, "call.ind") ||
      al_equal(op, "call.rt") ||
      al_equal(op, "call.clo") ||
      ((al_len(op) >= 7n) && al_truthy(stringEqAt(op, 0n, "h.alloc"))))) {
      return null;
    } else {
      return xaBeA64IpraInstsNogcP(insts, al_wrap((i + 1n)), n);
    }
  }
}

/** True when every block in `blks` has no calls, tailcalls, safepoints, or GC ops (transitively GC-free leaf). */
// local
function xaBeA64IpraBlksNogcP(blks: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const blk = xaAirVBlkAt(blks, i);
    const insts = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
    if (((!(al_equal(top, "tailcall"))) &&
      (!(al_equal(top, "tailcall.u"))) &&
      (!(al_equal(top, "tailcall.rt"))) &&
      (!(al_equal(top, "tailcall.clo"))) &&
      (!(al_equal(top, "h.catch-ret"))) &&
      al_truthy(xaBeA64IpraInstsNogcP(insts, 0n, xaAirVNinsts(insts))))) {
      return xaBeA64IpraBlksNogcP(blks, al_wrap((i + 1n)), n);
    } else {
      return null;
    }
  }
}

/** Collect eligible GC-free `no-tc` integer/pointer leaf names in `funcs`. */
// local
function xaBeA64IpraLeafSet(funcs: unknown, m: unknown): unknown {
  if ((funcs === null)) {
    return m;
  } else if (al_truthy((() => {
    const fn = head(funcs);
    return (
      al_truthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "no-tc"))
        ? (
          al_truthy(xaBeX64IpraIntParamsP(xaAirFnParams(fn)))
            ? (
              al_truthy(xaBeX64IpraIntTysP(xaAirFnRets(fn)))
                ? (() => {
                  const blks = xaAirFnBlocks(fn);
                  return xaBeA64IpraBlksNogcP(blks, 0n, xaAirVNblks(blks));
                })()
                : null
            )
            : null
        )
        : null
    );
  })())) {
    return xaBeA64IpraLeafSet(tail(funcs), mapPut(m, xaAirFnName(head(funcs)), true));
  } else {
    return xaBeA64IpraLeafSet(tail(funcs), m);
  }
}

/** Initialize module IPRA state `(vec leaf-m fn-mask-m lbl-mask-m called-m)` for AArch64 `no-tc` modules, or nil. */
// local
function xaBeA64IpraInit(funcs: unknown): unknown {
  const leafM = xaBeA64IpraLeafSet(funcs, new Map());
  if ((al_len(leafM) === 0n)) {
    return null;
  } else {
    return [leafM, new Map(), new Map(), xaBeX64IpraCallees(funcs, leafM, new Map())];
  }
}

/** Record one compiled eligible leaf's exact `x0..x15` clobber mask under its name and entry labels. */
// local
function xaBeA64IpraRecord(ipra: unknown, fn: unknown, ir: unknown): unknown {
  if (((ipra === null) || (!((al_vec_ref(ipra, 0n)).has(xaAirFnName(fn)))))) {
    return ipra;
  } else {
    const mask = xaBeA64IpraIrMask(ir, xaBeA64IpraOwnLbls(ir, new Map()), al_vec_ref(ipra, 2n), 0n);
    if ((mask < 0n)) {
      return ipra;
    } else {
      return [
        al_vec_ref(ipra, 0n),
        mapPut(al_vec_ref(ipra, 1n), xaAirFnName(fn), mask),
        xaBeA64IpraPutLbls(ir, mask, al_vec_ref(ipra, 2n)),
        al_vec_ref(ipra, 3n)
      ];
    }
  }
}

/** Prepend `(align32)` before any raw leaf called by another function in the module. */
// local
function xaBeA64IpraAlign(ir: unknown, fn: unknown, ipra: unknown): unknown {
  if (((!(ipra === null)) && (al_vec_ref(ipra, 3n)).has(xaAirFnName(fn)))) {
    return cons([sym("align32")], ir);
  } else {
    return ir;
  }
}

/** Map AArch64 caller-saved GPR number `0..15` to its RA register name. */
// local
function xaBeA64IpraGprName(r: unknown): unknown {
  switch (r) {
    case 0n:
    {
      return "x0";
    }
    case 1n:
    {
      return "x1";
    }
    case 2n:
    {
      return "x2";
    }
    case 3n:
    {
      return "x3";
    }
    case 4n:
    {
      return "x4";
    }
    case 5n:
    {
      return "x5";
    }
    case 6n:
    {
      return "x6";
    }
    case 7n:
    {
      return "x7";
    }
    case 8n:
    {
      return "x8";
    }
    case 9n:
    {
      return "x9";
    }
    case 10n:
    {
      return "x10";
    }
    case 11n:
    {
      return "x11";
    }
    case 12n:
    {
      return "x12";
    }
    case 13n:
    {
      return "x13";
    }
    case 14n:
    {
      return "x14";
    }
    case 15n:
    {
      return "x15";
    }
    default:
    {
      return null;
    }
  }
}

/** Build the RA clobber name list for bits set in `mask` across `0..15`. */
// local
function xaBeA64IpraMaskNames(r: unknown, mask: unknown, acc: unknown): unknown {
  if ((r >= 16n)) {
    return reverse(acc);
  } else if (((mask & al_wrap((1n << (r & 63n)))) === 0n)) {
    return xaBeA64IpraMaskNames(al_wrap((r + 1n)), mask, acc);
  } else {
    return xaBeA64IpraMaskNames(al_wrap((r + 1n)), mask, cons(xaBeA64IpraGprName(r), acc));
  }
}

/** Eligible AArch64 IPRA call-site clobber mask (callee mask | arg regs | x0), or -1 if ineligible. */
// local
function xaBeA64IpraSiteMask(ins: unknown, mi: unknown, ipraM: unknown, valtbl: unknown): unknown {
  const args = xaAirInstArgs(ins);
  const callee = (pairp(args) ? xaAirVCalleeName(args) : null);
  const nargs = (pairp(args) ? xaListLen(tail(args)) : 0n);
  if ((stringp(callee) &&
    ipraM.has(callee) &&
    (al_vec_ref(mi, 4n) === 2n) &&
    (nargs <= 8n) &&
    al_truthy(xaBeX64IpraIntArgsP(tail(args), valtbl)) &&
    al_truthy(xaBeX64IpraIntDstsP(xaAirInstDsts(ins))) &&
    al_truthy(xaBeX64LeafCallP(al_str(xaAirInstOp(ins)), callee, xaAirInstAttrs(ins), ipraM)))) {
    return ((ipraM.get(callee) ?? null) | (1n | al_wrap((al_wrap((1n << (nargs & 63n))) - 1n))));
  } else {
    return -1n;
  }
}

/** Narrow clobbers on eligible leaf call minsts inside one block. */
// local
function xaBeA64IpraApplyInsts(insts: unknown, j: unknown, n: unknown, minsts: unknown, ipraM: unknown, valtbl: unknown): unknown {
  if ((j >= n)) {
    return minsts;
  } else {
    const mi = al_vec_ref(minsts, j);
    const mask = xaBeA64IpraSiteMask(xaAirVInstAt(insts, j), mi, ipraM, valtbl);
    return xaBeA64IpraApplyInsts(insts, al_wrap((j + 1n)), n, (
      (mask >= 0n)
        ? vecSet(
          minsts,
          j,
          xaAirRaMkMinst(
            al_vec_ref(mi, 0n),
            al_vec_ref(mi, 1n),
            al_vec_ref(mi, 2n),
            cons("flags", xaBeA64IpraMaskNames(0n, mask, null)),
            0n
          )
        )
        : minsts
    ), ipraM, valtbl);
  }
}

/** Narrow clobbers across all MIR blocks for AArch64 IPRA. */
// local
function xaBeA64IpraApplyBlks(blocks: unknown, i: unknown, n: unknown, mblks: unknown, ipraM: unknown, valtbl: unknown): unknown {
  if ((i >= n)) {
    return mblks;
  } else {
    const insts = xaAirBlkInsts(xaAirVBlkAt(blocks, i));
    const mb = al_vec_ref(mblks, i);
    const ms = xaAirRaMblkMinsts(mb);
    const ms1 = xaBeA64IpraApplyInsts(insts, 0n, xaAirVNinsts(insts), ms, ipraM, valtbl);
    return xaBeA64IpraApplyBlks(blocks, al_wrap((i + 1n)), n, (al_eq(ms1, ms) ? mblks : vecSet(mblks, i, vecSet(mb, 4n, ms1))), ipraM, valtbl);
  }
}

/** Apply AArch64 IPRA narrowed call clobbers to a `xa-be-a64-build-mir-with-scan` result (skipped with catch handlers). */
// local
function xaBeA64IpraApply(mir: unknown, airFn: unknown, ipraM: unknown): unknown {
  const blocks = xaAirFnBlocks(airFn);
  if (((ipraM === null) ||
    (al_len(ipraM) === 0n) ||
    al_truthy(xaAirRaBlocksHaveHandlerP(blocks, 0n, xaAirVNblks(blocks))))) {
    return mir;
  } else {
    const mfn = nth(0n, mir);
    return cons(
      vecSet(
        mfn,
        3n,
        xaBeA64IpraApplyBlks(blocks, 0n, xaAirVNblks(blocks), xaAirRaMfnBlks(mfn), ipraM, xaAirFnValtbl(airFn))
      ),
      tail(mir)
    );
  }
}

/** Patch `call-use-m` entries for recorded IPRA callees into `(cons arg-use-mask clobber-def-mask)` pairs. */
// local
function xaBeA64IpraPatchCuseLoop(ks: unknown, cuse: unknown, ipraLblM: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    const u = (cuse.get(k) ?? null);
    return xaBeA64IpraPatchCuseLoop(tail(ks), cuse, ipraLblM, (
      ((!pairp(u)) && ipraLblM.has(k))
        ? mapPut(acc, k, cons(u, (((ipraLblM.get(k) ?? null) | 1n) | 196608n)))
        : acc
    ));
  }
}

/** Return `call-use-m` enriched with exact IPRA clobber masks for downstream peephole/liveness passes. */
// local
function xaBeA64IpraPatchCuse(cuse: unknown, ipraLblM: unknown): unknown {
  if (((cuse === null) || (ipraLblM === null) || (al_len(ipraLblM) === 0n))) {
    return cuse;
  } else {
    return xaBeA64IpraPatchCuseLoop(mapKeys(cuse), cuse, ipraLblM, cuse);
  }
}

/** True when GPR `r` is dead at label `lbl` using `lbl-m` and `lin-m` (dense `i64-vec` or map) from AArch64 liveness. */
// local
function xaBeA64PpDeadAtLblP(r: unknown, lbl: unknown, lblM: unknown, linM: unknown): unknown {
  return (
    lblM.has(lbl)
      ? (() => {
        const bid = (lblM.get(lbl) ?? null);
        const lm = ((!mapp(linM)) ? (((bid >= 0n) && (bid < al_len(linM))) ? al_vec_ref(linM, bid) : 536870911n) : (linM.has(bid) ? (linM.get(bid) ?? null) : 536870911n));
        return (al_bool((lm >= 0n)) && al_bool(((lm & al_wrap((1n << (r & 63n)))) === 0n)));
      })()
      : null
  );
}

/**
 * True when GPR `r` (`0..25`) is provably dead immediately before `xs` using bounded forward scan + `lbl-m`/`lin-m`.
 * At `ret`, only `x0` is live when `single-ret-p` or when `(str-x 31 28 224)` clears MV-return state (non-`raw-mv-p`).
 */
export function xaBeA64PpDeadAfterP(r: unknown, xs: unknown, lblM: unknown, linM: unknown, callUseM: unknown, singleRetP: unknown, origSr: unknown, rawMvP: unknown, fuel: unknown): unknown {
  if (((xs === null) || (fuel <= 0n) || (r < 0n) || (r > 25n))) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    const rb = al_wrap((1n << (r & 63n)));
    switch (op) {
      case sym("ret"):
      {
        if (al_truthy(singleRetP)) {
          return al_bool((!(r === 0n)));
        } else {
          return al_bool((r > 7n));
        }
      }
      case sym("brk"):
      {
        return true;
      }
      case sym("br"):
      {
        return null;
      }
      case sym("b"):
      case sym("b-far"):
      {
        return xaBeA64PpDeadAtLblP(r, head(tail(ins)), lblM, linM);
      }
      case sym("lbl"):
      {
        return xaBeA64PpDeadAfterP(r, tail(xs), lblM, linM, callUseM, singleRetP, origSr, rawMvP, al_wrap((fuel - 1n)));
      }
      case sym("bcond"):
      case sym("bcond-far"):
      {
        return (
          al_truthy(xaBeA64PpDeadAtLblP(r, nth(2n, ins), lblM, linM))
            ? xaBeA64PpDeadAfterP(r, tail(xs), lblM, linM, callUseM, singleRetP, origSr, rawMvP, al_wrap((fuel - 1n)))
            : null
        );
      }
      case sym("cbz"):
      case sym("cbz-far"):
      case sym("cbnz"):
      case sym("cbnz-far"):
      {
        return (
          (!(head(tail(ins)) === r))
            ? (
              al_truthy(xaBeA64PpDeadAtLblP(r, nth(2n, ins), lblM, linM))
                ? xaBeA64PpDeadAfterP(r, tail(xs), lblM, linM, callUseM, singleRetP, origSr, rawMvP, al_wrap((fuel - 1n)))
                : null
            )
            : null
        );
      }
      case sym("tbz"):
      case sym("tbz-far"):
      case sym("tbnz"):
      case sym("tbnz-far"):
      {
        return (
          (!(head(tail(ins)) === r))
            ? (
              al_truthy(xaBeA64PpDeadAtLblP(r, nth(3n, ins), lblM, linM))
                ? xaBeA64PpDeadAfterP(r, tail(xs), lblM, linM, callUseM, singleRetP, origSr, rawMvP, al_wrap((fuel - 1n)))
                : null
            )
            : null
        );
      }
      default:
      {
        const ud = xaBeA64PeepLiveUd(ins, 477630463n, 477626369n, callUseM);
        const u = (ud & 536870911n);
        const d = (ud >> 29n);
        const sr1 = (((!al_truthy(rawMvP)) && al_equal(ins, [sym("str-x"), 31n, 28n, 224n])) ? true : ((al_eq(op, sym("bl")) ||
          al_eq(op, sym("blr")) ||
          ((al_eq(op, sym("str-x")) || al_eq(op, sym("stur-x"))) && al_equal(nth(2n, ins), 28n)) ||
          (al_eq(op, sym("stp-off")) && al_equal(nth(3n, ins), 28n))) ? origSr : singleRetP));
        if ((!((u & rb) === 0n))) {
          return null;
        } else if ((!((d & rb) === 0n))) {
          return true;
        } else {
          return xaBeA64PpDeadAfterP(r, tail(xs), lblM, linM, callUseM, sr1, origSr, rawMvP, al_wrap((fuel - 1n)));
        }
      }
    }
  }
}

/** Bit width stored by a narrow/integer AArch64 store opcode (`8`, `16`, `32`, `64`), or `0` otherwise. */
// local
function xaBeA64PpStoreBits(op: unknown): unknown {
  switch (op) {
    case sym("stur-b"):
    case sym("str-b"):
    case sym("str-rb"):
    {
      return 8n;
    }
    case sym("stur-h"):
    case sym("str-h"):
    case sym("str-rh"):
    {
      return 16n;
    }
    case sym("stur-w"):
    case sym("str-w"):
    case sym("str-rw"):
    {
      return 32n;
    }
    case sym("stur-x"):
    case sym("str-x"):
    case sym("str-rx"):
    {
      return 64n;
    }
    default:
    {
      return 0n;
    }
  }
}

/** Rewrite the stored value register of an AArch64 store instruction from `old-r` to `new-r` (only if not an address reg). */
// local
function xaBeA64PpRetgtStore(st: unknown, oldR: unknown, newR: unknown): unknown {
  const op = head(st);
  switch (op) {
    case sym("stur-x"):
    case sym("str-x"):
    case sym("stur-w"):
    case sym("str-w"):
    case sym("stur-h"):
    case sym("str-h"):
    case sym("stur-b"):
    case sym("str-b"):
    {
      if (((nth(1n, st) === oldR) && (!(nth(2n, st) === oldR)))) {
        return [op, newR, nth(2n, st), nth(3n, st)];
      } else {
        return null;
      }
    }
    case sym("str-rx"):
    case sym("str-rw"):
    case sym("str-rh"):
    case sym("str-rb"):
    {
      if (((nth(1n, st) === oldR) && (!(nth(2n, st) === oldR)) && (!(nth(3n, st) === oldR)))) {
        return [op, newR, nth(2n, st), nth(3n, st), nth(4n, st)];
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

/** Decode 64-bit signed constant from 1-insn `(movz/movn r imm 0)` with `0 <= r <= 28`, or nil. */
// local
function xaBeA64PpMovw0Val(ins: unknown): unknown {
  const op = head(ins);
  if (((al_eq(op, sym("movz")) || al_eq(op, sym("movn"))) &&
    (nth(1n, ins) >= 0n) &&
    (nth(1n, ins) < 29n) &&
    (nth(3n, ins) === 0n))) {
    if (al_eq(op, sym("movz"))) {
      return nth(2n, ins);
    } else {
      return al_wrap((-1n - nth(2n, ins)));
    }
  } else {
    return null;
  }
}

/** True when `cmp-r`/`cmp-i` instruction `ins` reads GPR `r`. */
// local
function xaBeA64PpCmpUsesP(ins: unknown, r: unknown): unknown {
  return (
    al_bool((nth(1n, ins) === r)) ||
    (al_eq(head(ins), sym("cmp-r")) && al_bool((nth(2n, ins) === r)))
  );
}

/**
 * Try to fold `(movz/movn rA kA 0); (movz/movn rB kB 0); (cmp-r/cmp-i ...); (csel d rA rB cc)` into 3 insns
 * (`movz/movn keep; cmp; csinc/csneg/csinv`) when the dropped constant reg is unused by `cmp` and dead after `csel`.
 */
// local
function xaBeA64PpFoldMov2Csel(i0: unknown, i1: unknown, i2: unknown, i3: unknown, tail_2: unknown, lblM: unknown, linM: unknown, callUseM: unknown, singleRetP: unknown, rawMvP: unknown): unknown {
  const v0 = xaBeA64PpMovw0Val(i0);
  const v1 = xaBeA64PpMovw0Val(i1);
  const op2 = head(i2);
  if (((v0 === null) ||
    (v1 === null) ||
    (nth(1n, i0) === nth(1n, i1)) ||
    (!(al_eq(op2, sym("cmp-r")) || al_eq(op2, sym("cmp-i")))) ||
    (!(al_eq(head(i3), sym("csel")))) ||
    (nth(1n, i3) < 0n) ||
    (nth(1n, i3) >= 29n))) {
    return null;
  } else {
    const r0 = nth(1n, i0);
    const r1 = nth(1n, i1);
    const d = nth(1n, i3);
    const a = nth(2n, i3);
    const b = nth(3n, i3);
    const cc = nth(4n, i3);
    const inv = ((xaBeA64CcCode(cc) < 14n) ? xaBeA64InvertCc(cc) : null);
    if ((inv === null)) {
      return null;
    } else if (((a === r0) && (b === r1))) {
      const r1Ok = (
        (!(al_truthy(xaBeA64PpCmpUsesP(i2, r1))))
          ? (
            (d === r1)
              ? true
              : xaBeA64PpDeadAfterP(r1, tail_2, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32n)
          )
          : null
      );
      const r0Ok = (
        (!(al_truthy(xaBeA64PpCmpUsesP(i2, r0))))
          ? (
            (d === r0)
              ? true
              : xaBeA64PpDeadAfterP(r0, tail_2, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32n)
          )
          : null
      );
      if ((al_truthy(r1Ok) && (v1 === al_wrap((0n - v0))))) {
        return [i0, i2, [sym("csneg"), d, r0, r0, cc]];
      } else if ((al_truthy(r1Ok) && (v1 === al_wrap((-1n - v0))))) {
        return [i0, i2, [sym("csinv"), d, r0, r0, cc]];
      } else if ((al_truthy(r1Ok) && (v1 === al_wrap((v0 + 1n))))) {
        return [i0, i2, [sym("csinc"), d, r0, r0, cc]];
      } else if ((al_truthy(r0Ok) && (v0 === al_wrap((0n - v1))))) {
        return [i1, i2, [sym("csneg"), d, r1, r1, inv]];
      } else if ((al_truthy(r0Ok) && (v0 === al_wrap((-1n - v1))))) {
        return [i1, i2, [sym("csinv"), d, r1, r1, inv]];
      } else if ((al_truthy(r0Ok) && (v0 === al_wrap((v1 + 1n))))) {
        return [i1, i2, [sym("csinc"), d, r1, r1, inv]];
      } else {
        return null;
      }
    } else if (((a === r1) && (b === r0))) {
      const r0Ok = (
        (!(al_truthy(xaBeA64PpCmpUsesP(i2, r0))))
          ? (
            (d === r0)
              ? true
              : xaBeA64PpDeadAfterP(r0, tail_2, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32n)
          )
          : null
      );
      const r1Ok = (
        (!(al_truthy(xaBeA64PpCmpUsesP(i2, r1))))
          ? (
            (d === r1)
              ? true
              : xaBeA64PpDeadAfterP(r1, tail_2, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32n)
          )
          : null
      );
      if ((al_truthy(r0Ok) && (v0 === al_wrap((0n - v1))))) {
        return [i1, i2, [sym("csneg"), d, r1, r1, cc]];
      } else if ((al_truthy(r0Ok) && (v0 === al_wrap((-1n - v1))))) {
        return [i1, i2, [sym("csinv"), d, r1, r1, cc]];
      } else if ((al_truthy(r0Ok) && (v0 === al_wrap((v1 + 1n))))) {
        return [i1, i2, [sym("csinc"), d, r1, r1, cc]];
      } else if ((al_truthy(r1Ok) && (v1 === al_wrap((0n - v0))))) {
        return [i0, i2, [sym("csneg"), d, r0, r0, inv]];
      } else if ((al_truthy(r1Ok) && (v1 === al_wrap((-1n - v0))))) {
        return [i0, i2, [sym("csinv"), d, r0, r0, inv]];
      } else if ((al_truthy(r1Ok) && (v1 === al_wrap((v0 + 1n))))) {
        return [i0, i2, [sym("csinc"), d, r0, r0, inv]];
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/**
 * Post-liveness AArch64 micro-peepholes (`mvn+and -> bic`, dead `sbfm`/`ubfm`/`movz 0` before narrow store, `cmp+bcond+sub -> subs+bcond`,
 * `add1/neg/mvn + csel`, `cset+cmp0+csel*`, `cset+cbz/cbnz -> bcond/cbz/tbz`, `and+cmp0 -> tst/tbz`, and dead `add-i 16`).
 */
// local
function xaBeA64PostPeepLoop(xs: unknown, lblM: unknown, linM: unknown, flagM: unknown, callUseM: unknown, singleRetP: unknown, rawMvP: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const r1 = tail(xs);
    const op = head(ins);
    if ((al_eq(op, sym("mvn-r")) &&
      pairp(r1) &&
      al_eq(head(head(r1)), sym("and-r")) &&
      al_truthy((() => {
        const r = nth(1n, ins);
        const d = nth(1n, head(r1));
        const a = nth(2n, head(r1));
        const b = nth(3n, head(r1));
        return (
          ((a === r) || (b === r))
            ? (
              (!((a === r) && (b === r)))
                ? (
                  (d === r)
                    ? true
                    : xaBeA64PpDeadAfterP(r, tail(r1), lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32n)
                )
                : null
            )
            : null
        );
      })()))) {
      const r = nth(1n, ins);
      const s = nth(2n, ins);
      const a2 = head(r1);
      const other = ((nth(3n, a2) === r) ? nth(2n, a2) : nth(3n, a2));
      return xaBeA64PostPeepLoop(tail(r1), lblM, linM, flagM, callUseM, singleRetP, rawMvP, cons([sym("bic-r"), nth(1n, a2), other, s], acc));
    } else if (((al_eq(op, sym("sbfm")) || al_eq(op, sym("ubfm"))) &&
      (nth(3n, ins) === 0n) &&
      (nth(2n, ins) < 31n) &&
      ((nth(4n, ins) === 7n) || (nth(4n, ins) === 15n) || (nth(4n, ins) === 31n)) &&
      pairp(r1) &&
      al_truthy((() => {
        const sb = xaBeA64PpStoreBits(head(head(r1)));
        return (
          (sb > 0n)
            ? (
              (sb <= al_wrap((nth(4n, ins) + 1n)))
                ? (
                  (!(xaBeA64PpRetgtStore(head(r1), nth(1n, ins), nth(2n, ins)) === null))
                    ? xaBeA64PpDeadAfterP(nth(1n, ins), tail(r1), lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32n)
                    : null
                )
                : null
            )
            : null
        );
      })()))) {
      const nst = xaBeA64PpRetgtStore(head(r1), nth(1n, ins), nth(2n, ins));
      return xaBeA64PostPeepLoop(tail(r1), lblM, linM, flagM, callUseM, singleRetP, rawMvP, cons(nst, acc));
    } else if ((al_eq(op, sym("movz")) &&
      al_equal(nth(2n, ins), 0n) &&
      al_equal(nth(3n, ins), 0n) &&
      pairp(r1) &&
      (!(xaBeA64PpRetgtStore(head(r1), nth(1n, ins), 31n) === null)) &&
      al_truthy(xaBeA64PpDeadAfterP(nth(1n, ins), tail(r1), lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32n)))) {
      const nst = xaBeA64PpRetgtStore(head(r1), nth(1n, ins), 31n);
      return xaBeA64PostPeepLoop(tail(r1), lblM, linM, flagM, callUseM, singleRetP, rawMvP, cons(nst, acc));
    } else if ((al_eq(op, sym("cmp-i")) &&
      (nth(1n, ins) < 31n) &&
      pairp(r1) &&
      al_eq(head(head(r1)), sym("bcond")) &&
      pairp(tail(r1)) &&
      al_truthy((() => {
        const sins = head(tail(r1));
        const r = nth(1n, ins);
        const k = nth(2n, ins);
        return (
          al_eq(head(sins), sym("sub-i"))
            ? (
              (nth(1n, sins) === r)
                ? (
                  (nth(2n, sins) === r)
                    ? (al_equal(nth(3n, sins), k) ? xaBeA64PpDeadAtLblP(r, nth(2n, head(r1)), lblM, linM) : null)
                    : null
                )
                : null
            )
            : null
        );
      })()))) {
      const r = nth(1n, ins);
      const k = nth(2n, ins);
      const br = head(r1);
      return xaBeA64PostPeepLoop(tail(tail(r1)), lblM, linM, flagM, callUseM, singleRetP, rawMvP, cons(br, cons([sym("subs-i"), r, r, k], acc)));
    } else if (((al_eq(op, sym("add-i")) || al_eq(op, sym("neg-r")) || al_eq(op, sym("mvn-r"))) &&
      pairp(r1) &&
      al_eq(head(head(r1)), sym("csel")) &&
      (!(xaBeA64PeepFoldCselOp(ins, head(r1)) === null)) &&
      (al_equal(nth(1n, head(r1)), nth(1n, ins)) ||
        al_truthy(xaBeA64PpDeadAfterP(nth(1n, ins), tail(r1), lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32n))))) {
      return xaBeA64PostPeepLoop(tail(r1), lblM, linM, flagM, callUseM, singleRetP, rawMvP, cons(xaBeA64PeepFoldCselOp(ins, head(r1)), acc));
    } else if (((al_eq(op, sym("movz")) || al_eq(op, sym("movn"))) &&
      pairp(r1) &&
      pairp(tail(r1)) &&
      pairp(tail(tail(r1))) &&
      (!(xaBeA64PpFoldMov2Csel(ins, head(r1), head(tail(r1)), head(tail(tail(r1))), tail(tail(tail(r1))), lblM, linM, callUseM, singleRetP, rawMvP) === null)))) {
      const rep = xaBeA64PpFoldMov2Csel(ins, head(r1), head(tail(r1)), head(tail(tail(r1))), tail(tail(tail(r1))), lblM, linM, callUseM, singleRetP, rawMvP);
      return xaBeA64PostPeepLoop(tail(tail(tail(r1))), lblM, linM, flagM, callUseM, singleRetP, rawMvP, xaRevPrepend(rep, acc));
    } else if ((al_eq(op, sym("add-i")) &&
      al_equal(nth(3n, ins), 16n) &&
      (nth(1n, ins) < 26n) &&
      al_truthy(xaBeA64PpDeadAfterP(nth(1n, ins), r1, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 48n)))) {
      return xaBeA64PostPeepLoop(r1, lblM, linM, flagM, callUseM, singleRetP, rawMvP, acc);
    } else if ((al_eq(op, sym("cset")) &&
      (nth(1n, ins) < 31n) &&
      (xaBeA64CcCode(nth(2n, ins)) < 14n) &&
      pairp(r1) &&
      (al_eq(head(head(r1)), sym("cbz")) || al_eq(head(head(r1)), sym("cbnz"))) &&
      al_equal(nth(1n, head(r1)), nth(1n, ins)) &&
      al_truthy(xaBeA64PpDeadAtLblP(nth(1n, ins), nth(2n, head(r1)), lblM, linM)) &&
      al_truthy(xaBeA64PpDeadAfterP(nth(1n, ins), tail(r1), lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32n)))) {
      const br = head(r1);
      const tgt = nth(2n, br);
      const effCc = (al_eq(head(br), sym("cbnz")) ? nth(2n, ins) : xaBeA64InvertCc(nth(2n, ins)));
      const c0Br = (
        (pairp(acc) &&
          (!(flagM === null)) &&
          al_truthy(xaBeA64PeepFlagsDeadBothP(tail(r1), tgt, flagM)))
          ? xaBeA64PpCmp0Br(head(acc), effCc, tgt)
          : null
      );
      if ((!(c0Br === null))) {
        return xaBeA64PostPeepLoop(tail(r1), lblM, linM, flagM, callUseM, singleRetP, rawMvP, cons(c0Br, tail(acc)));
      } else {
        return xaBeA64PostPeepLoop(tail(r1), lblM, linM, flagM, callUseM, singleRetP, rawMvP, cons([sym("bcond"), effCc, tgt], acc));
      }
    } else if ((al_eq(op, sym("cset")) &&
      (!(xaBeA64PpFoldCsetCsel(ins, r1, lblM, linM, flagM, callUseM, singleRetP, rawMvP) === null)))) {
      const ch = xaBeA64PpFoldCsetCsel(ins, r1, lblM, linM, flagM, callUseM, singleRetP, rawMvP);
      const outXs = head(ch);
      const tail_2 = tail(ch);
      const cs1 = head(outXs);
      const cs2 = (
        ((tail(outXs) === null) &&
          pairp(acc) &&
          al_eq(head(cs1), sym("csel")) &&
          al_truthy((() => {
            const p = head(acc);
            return (
              (al_eq(head(p), sym("add-i")) || al_eq(head(p), sym("neg-r")) || al_eq(head(p), sym("mvn-r")))
                ? (
                  (!(al_equal(nth(2n, p), nth(1n, ins))))
                    ? (
                      (!(xaBeA64PeepFoldCselOp(p, cs1) === null))
                        ? (
                          al_equal(nth(1n, cs1), nth(1n, p))
                            ? true
                            : xaBeA64PpDeadAfterP(nth(1n, p), tail_2, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 32n)
                        )
                        : null
                    )
                    : null
                )
                : null
            );
          })()))
          ? xaBeA64PeepFoldCselOp(head(acc), cs1)
          : null
      );
      if ((!(cs2 === null))) {
        return xaBeA64PostPeepLoop(tail_2, lblM, linM, flagM, callUseM, singleRetP, rawMvP, cons(cs2, tail(acc)));
      } else {
        return xaBeA64PostPeepLoop(tail_2, lblM, linM, flagM, callUseM, singleRetP, rawMvP, xaRevPrepend(outXs, acc));
      }
    } else if (((al_eq(op, sym("and-bm")) || al_eq(op, sym("and-bm0")) || al_eq(op, sym("and-r"))) &&
      (!(xaBeA64PpFoldAndCmp0(ins, r1, lblM, linM, flagM, callUseM, singleRetP, rawMvP) === null)))) {
      const rw = xaBeA64PpFoldAndCmp0(ins, r1, lblM, linM, flagM, callUseM, singleRetP, rawMvP);
      return xaBeA64PostPeepLoop(tail(rw), lblM, linM, flagM, callUseM, singleRetP, rawMvP, cons(head(rw), acc));
    } else if ((al_truthy((() => {
        switch (op) {
          case sym("orr-bm"):
          case sym("orr-bm0"):
          case sym("movz"):
          case sym("movn"):
          case sym("add-i"):
          case sym("sub-i"):
          case sym("sbfm"):
          case sym("ubfm"):
          {
            return true;
          }
          default:
          {
            return null;
          }
        }
      })()) &&
      (nth(1n, ins) < 29n) &&
      al_truthy(xaBeA64PpDeadAfterP(nth(1n, ins), r1, lblM, linM, callUseM, singleRetP, singleRetP, rawMvP, 160n)))) {
      return xaBeA64PostPeepLoop(r1, lblM, linM, flagM, callUseM, singleRetP, rawMvP, acc);
    } else if (al_truthy((() => {
      const cg = xaBeA64PpTryCsetGap(ins, r1, lblM, linM, flagM, callUseM, singleRetP, rawMvP);
      return al_bool((!(cg === null)));
    })())) {
      const cg = xaBeA64PpTryCsetGap(ins, r1, lblM, linM, flagM, callUseM, singleRetP, rawMvP);
      return xaBeA64PostPeepLoop(tail(cg), lblM, linM, flagM, callUseM, singleRetP, rawMvP, xaRevPrepend(head(cg), acc));
    } else if (al_truthy((() => {
      const ex = xaBeA64PpExtRule(ins, r1, lblM, linM, flagM, callUseM, singleRetP, rawMvP);
      return al_bool((!(ex === null)));
    })())) {
      const ex = xaBeA64PpExtRule(ins, r1, lblM, linM, flagM, callUseM, singleRetP, rawMvP);
      return xaBeA64PostPeepLoop(cons(head(ex), tail(ex)), lblM, linM, flagM, callUseM, singleRetP, rawMvP, acc);
    } else if (al_truthy((() => {
      const em = xaBeA64PpExtMulti(ins, r1, lblM, linM, flagM, callUseM, singleRetP, rawMvP);
      return al_bool((!(em === null)));
    })())) {
      const em = xaBeA64PpExtMulti(ins, r1, lblM, linM, flagM, callUseM, singleRetP, rawMvP);
      return xaBeA64PostPeepLoop(tail(em), lblM, linM, flagM, callUseM, singleRetP, rawMvP, xaRevPrepend(head(em), acc));
    } else {
      return xaBeA64PostPeepLoop(r1, lblM, linM, flagM, callUseM, singleRetP, rawMvP, cons(ins, acc));
    }
  }
}

/** True when `tgt` is a non-GC-walking immediate fatal exit trap (never scans `[x29, #-8]` or unwinds catch frames). */
// local
function xaBeA64CompactExitTrapP(tgt: unknown): unknown {
  return (
    stringp(tgt) &&
    (
      al_equal(tgt, "rt_prim_oob") ||
      (
        al_equal(tgt, "rt_prim_oob_val") ||
        (
          al_equal(tgt, "rt_div_zero") ||
          (
            al_equal(tgt, "rt_fx_ovf") ||
            (
              al_equal(tgt, "rt_err_i64raw_ovf") ||
              (
                al_equal(tgt, "rt_err_type") ||
                (
                  al_equal(tgt, "rt_err_pair") ||
                  (
                    al_equal(tgt, "rt_err_not_num") ||
                    (
                      al_equal(tgt, "rt_err_i64_val") ||
                      (
                        al_equal(tgt, "rt_err_arity") ||
                        (
                          al_equal(tgt, "rt_sb_stack_err") ||
                          (
                            al_equal(tgt, "rt_sb_cap_err") ||
                            (al_equal(tgt, "rt_sandbox_fuel_err") || al_equal(tgt, "rt_gc_oom"))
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
 * Validate a spill-free `no-tc` + `noguard` AArch64 IR list for empty 16B GC-header compaction:
 * requires exactly one paired `(sub-i 31 31 16); (stur-x 31 29 -8)` prologue, zero other `sp`/`x29` uses,
 * no `blr`/`svc`, and every `bl` targeting a proven call-free GC-free leaf in `ipra-lbl-m` or a non-walking exit trap.
 */
// local
function xaBeA64CompactScan(xs: unknown, ipraLblM: unknown, proCnt: unknown): unknown {
  if ((xs === null)) {
    return al_bool((proCnt === 1n));
  } else {
    const ins = head(xs);
    const r1 = tail(xs);
    const op = head(ins);
    if ((al_equal(ins, [sym("sub-i"), 31n, 31n, 16n]) &&
      pairp(r1) &&
      al_equal(head(r1), [sym("stur-x"), 31n, 29n, -8n]))) {
      if ((proCnt === 0n)) {
        return xaBeA64CompactScan(tail(r1), ipraLblM, 1n);
      } else {
        return null;
      }
    } else if ((al_equal(ins, [sym("mov-rr"), 31n, 29n]) &&
      pairp(r1) &&
      al_equal(head(r1), [sym("ldp-post"), 29n, 30n, 31n, 2n]))) {
      if ((proCnt === 1n)) {
        return xaBeA64CompactScan(tail(r1), ipraLblM, proCnt);
      } else {
        return null;
      }
    } else if ((al_equal(ins, [sym("mov-rr"), 29n, 31n]) ||
      al_equal(ins, [sym("stp-pre"), 29n, 30n, 31n, -2n]) ||
      al_equal(ins, [sym("ldp-post"), 29n, 30n, 31n, 2n]))) {
      return xaBeA64CompactScan(r1, ipraLblM, proCnt);
    } else if ((al_eq(op, sym("blr")) || al_eq(op, sym("svc")))) {
      return null;
    } else if (al_eq(op, sym("bl"))) {
      const tgt = head(tail(ins));
      if ((al_truthy(xaBeA64CompactExitTrapP(tgt)) || ((!(ipraLblM === null)) && ipraLblM.has(tgt)))) {
        return xaBeA64CompactScan(r1, ipraLblM, proCnt);
      } else {
        return null;
      }
    } else if (al_truthy(xaBeA64ChkNegFpP(ins))) {
      return null;
    } else if (al_truthy((() => {
      switch (op) {
        case sym("sub-i"):
        case sym("add-i"):
        case sym("sub-i12"):
        case sym("add-i12"):
        {
          return (
            al_equal(nth(1n, ins), 31n) ||
            (al_equal(nth(2n, ins), 31n) || (al_equal(nth(1n, ins), 29n) || al_equal(nth(2n, ins), 29n)))
          );
        }
        case sym("ldr-x"):
        case sym("ldur-x"):
        case sym("str-x"):
        case sym("stur-x"):
        case sym("ldr-w"):
        case sym("ldur-w"):
        case sym("str-w"):
        case sym("stur-w"):
        case sym("ldr-h"):
        case sym("ldur-h"):
        case sym("str-h"):
        case sym("stur-h"):
        case sym("ldr-b"):
        case sym("ldur-b"):
        case sym("str-b"):
        case sym("stur-b"):
        case sym("ldr-d"):
        case sym("ldur-d"):
        case sym("str-d"):
        case sym("stur-d"):
        case sym("ldr-s"):
        case sym("ldur-s"):
        case sym("str-s"):
        case sym("stur-s"):
        case sym("ldr-q"):
        case sym("ldur-q"):
        case sym("str-q"):
        case sym("stur-q"):
        {
          return (al_equal(nth(2n, ins), 31n) || al_equal(nth(2n, ins), 29n));
        }
        case sym("stp-off"):
        case sym("ldp-off"):
        case sym("stp-pre"):
        case sym("ldp-post"):
        case sym("stp-d-off"):
        case sym("ldp-d-off"):
        case sym("stp-q-off"):
        case sym("ldp-q-off"):
        {
          return (al_equal(nth(3n, ins), 31n) || al_equal(nth(3n, ins), 29n));
        }
        case sym("mov-rr"):
        {
          return (
            al_equal(nth(1n, ins), 31n) ||
            (al_equal(nth(2n, ins), 31n) || (al_equal(nth(1n, ins), 29n) || al_equal(nth(2n, ins), 29n)))
          );
        }
        default:
        {
          return null;
        }
      }
    })())) {
      return null;
    } else {
      return xaBeA64CompactScan(r1, ipraLblM, proCnt);
    }
  }
}

/**
 * Strip the validated paired prologue `(sub-i 31 31 16); (stur-x 31 29 -8)` and matching epilogue `(mov-rr 31 29)`
 * before `(ldp-post 29 30 31 2)` only after the prologue has matched.
 */
// local
function xaBeA64CompactStripLoop(xs: unknown, proSeen: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const r1 = tail(xs);
    if (((!al_truthy(proSeen)) &&
      al_equal(ins, [sym("sub-i"), 31n, 31n, 16n]) &&
      pairp(r1) &&
      al_equal(head(r1), [sym("stur-x"), 31n, 29n, -8n]))) {
      return xaBeA64CompactStripLoop(tail(r1), true, acc);
    } else if ((al_truthy(proSeen) &&
      al_equal(ins, [sym("mov-rr"), 31n, 29n]) &&
      pairp(r1) &&
      al_equal(head(r1), [sym("ldp-post"), 29n, 30n, 31n, 2n]))) {
      return xaBeA64CompactStripLoop(r1, proSeen, acc);
    } else {
      return xaBeA64CompactStripLoop(r1, proSeen, cons(ins, acc));
    }
  }
}

/**
 * Compact empty 16-byte frames in spill-free GC-free `no-tc` + `noguard` leaves: elide the entire `x29`/`x30`
 * frame for pure zero-call leaves, or strip the empty 16B slot down to bare `stp/mov x29,sp ... ldp/ret`.
 */
// local
function xaBeA64CompactRawFrame(ir: unknown, noTcP: unknown, noguardP: unknown, countedP: unknown, hasFp: unknown, ipraLblM: unknown): unknown {
  const ir0 = xaBeA64ElidePureLeafFrame(ir, noTcP, noguardP, countedP, hasFp);
  if ((!(al_eq(ir0, ir)))) {
    return ir0;
  } else if ((al_truthy(noTcP) &&
    al_truthy(noguardP) &&
    (!al_truthy(countedP)) &&
    (!al_truthy(hasFp)) &&
    al_truthy(xaBeA64CompactScan(ir, ipraLblM, 0n)))) {
    return xaBeA64CompactStripLoop(ir, null, null);
  } else {
    return ir;
  }
}

/** True when no block in `blks` forwards multi-value returns via tailcall or `h.catch-ret`. */
// local
function xaBeA64NoMvFwdBlksP(blks: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const tm = xaAirBlkTerm(xaAirVBlkAt(blks, i));
    const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
    if ((al_equal(top, "tailcall") ||
      al_equal(top, "tailcall.u") ||
      al_equal(top, "tailcall.rt") ||
      al_equal(top, "tailcall.clo") ||
      al_equal(top, "h.catch-ret"))) {
      return null;
    } else {
      return xaBeA64NoMvFwdBlksP(blks, al_wrap((i + 1n)), n);
    }
  }
}

/** Narrow `ret` exit-live from `x0..x7` (`536346879`) to `x0` only (`536346625`) for single-return `no-tc` functions. */
// local
function xaBeA64PpFixRetLive(rblks: unknown, acc: unknown): unknown {
  if ((rblks === null)) {
    return reverse(acc);
  } else {
    const b = head(rblks);
    return xaBeA64PpFixRetLive(tail(rblks), cons(
      (
        (nth(5n, b) === 536346879n)
          ? [nth(0n, b), nth(1n, b), nth(2n, b), nth(3n, b), nth(4n, b), 536346625n, nth(6n, b)]
          : b
      ),
      acc
    ));
  }
}

/**
 * Run AArch64 post-peepholes (`val-cse`, `bic-r`, narrow-store `sbfm`/`ubfm`/`movz 0` elision, `subs-i`, `cset+cmp0+csel`,
 * `and+cmp0`, CFG bitmask/shift/madd/tbz/retarget extensions, fp reload forwarding, adjacent re-pairing, rotation, and loop base hoist).
 */
// local
function xaBeA64PostPeepEx(ir: unknown, callUseM: unknown, singleRetP: unknown, rawMvP: unknown, safeMin: unknown, fpOnly: unknown): unknown {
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
  if (al_truthy(ladrP)) {
    return ir;
  } else {
    const ir0a = xaBeA64PpValCse(ir);
    const ir0 = xaBeA64PpCleanRevMov(xaBeA64PpFwdFpReloads(ir0a, safeMin));
    const sp = (
      al_eq(ir0, ir)
        ? sp0
        : xaBeA64PeepSplitBlksEx(
          ir0,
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
        )
    );
    const revBlks0 = nth(0n, sp);
    const revBlks = (al_truthy(singleRetP) ? xaBeA64PpFixRetLive(revBlks0, null) : revBlks0);
    const lblM = nth(1n, sp);
    const linM = xaBeA64PeepLiveSolve(revBlks, lblM, new Map(), 477626369n, callUseM, 8n);
    const flagM = nth(1n, xaBeA64PeepLabelInfoEx(ir0, new Map(), new Map(), new Map(), new Map(), new Map()));
    const ir1 = xaBeA64PostPeepLoop(ir0, lblM, linM, flagM, callUseM, singleRetP, rawMvP, null);
    const ir2 = xaBeA64PpCleanRevMov(xaBeA64PpFwdFpReloads(ir1, safeMin));
    const ir3 = xaBeA64PpFoldDeadFpSt(xaBeA64PpRePair(ir2, fpOnly, safeMin), safeMin);
    const ir4 = xaBeA64RotRun(ir3);
    const sp2 = xaBeA64PeepSplitBlksEx(
      ir4,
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
    const rb2 = (al_truthy(singleRetP) ? xaBeA64PpFixRetLive(nth(0n, sp2), null) : nth(0n, sp2));
    const lm2 = nth(1n, sp2);
    const li2 = xaBeA64PeepLiveSolve(rb2, lm2, new Map(), 477626369n, callUseM, 8n);
    const ir5 = xaBeA64PpHoistBaseOff(ir4, lm2, li2, callUseM, singleRetP, rawMvP);
    const sp3 = (
      al_eq(ir5, ir4)
        ? sp2
        : xaBeA64PeepSplitBlksEx(
          ir5,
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
        )
    );
    const lm3 = (al_eq(ir5, ir4) ? lm2 : nth(1n, sp3));
    const li3 = (
      al_eq(ir5, ir4)
        ? li2
        : xaBeA64PeepLiveSolve(
          (al_truthy(singleRetP) ? xaBeA64PpFixRetLive(nth(0n, sp3), null) : nth(0n, sp3)),
          lm3,
          new Map(),
          477626369n,
          callUseM,
          8n
        )
    );
    const ir6 = xaBeA64PpHoistArgBase(ir5, lm3, li3, callUseM, singleRetP, rawMvP);
    const sp4 = (
      al_eq(ir6, ir5)
        ? sp3
        : xaBeA64PeepSplitBlksEx(
          ir6,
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
        )
    );
    const lm4 = (al_eq(ir6, ir5) ? lm3 : nth(1n, sp4));
    const li4 = (
      al_eq(ir6, ir5)
        ? li3
        : xaBeA64PeepLiveSolve(
          (al_truthy(singleRetP) ? xaBeA64PpFixRetLive(nth(0n, sp4), null) : nth(0n, sp4)),
          lm4,
          new Map(),
          477626369n,
          callUseM,
          8n
        )
    );
    return xaBeA64PpHoistSegBase(ir6, lm4, li4, callUseM, singleRetP, rawMvP);
  }
}

/** Selftest-compatible 4-arg wrapper for `xa-be-a64-post-peep-ex`. */
// local
function xaBeA64PostPeep(ir: unknown, callUseM: unknown, singleRetP: unknown, rawMvP: unknown): unknown {
  return xaBeA64PostPeepEx(ir, callUseM, singleRetP, rawMvP, 0n, null);
}

/** Recover the ordered vector inputs of one scalarized fused-subtract lane. None of the erased SSA names may escape. */
// local
function xaBeA64FmlsLane(is: unknown, i: unknown, k: unknown, ety: unknown, dst: unknown, off: unknown, baseD: unknown, uses: unknown): unknown {
  const ia = al_vec_ref(is, i);
  const ib = al_vec_ref(is, al_wrap((i + 1n)));
  const ic = al_vec_ref(is, al_wrap((i + 2n)));
  const f = al_vec_ref(is, al_wrap((i + 3n)));
  const st = al_vec_ref(is, al_wrap((i + 4n)));
  const a = xaBeA64FmlsExtract(ia, k, ety, uses);
  const b = xaBeA64FmlsExtract(ib, k, ety, uses);
  const c = xaBeA64FmlsExtract(ic, k, ety, uses);
  const sd = xaBeA64FmlsSingleDst(f, ety, uses);
  const delta = al_wrap((baseD + al_wrap((k * (al_equal(ety, "f64") ? 8n : 4n)))));
  if ((al_truthy(a) &&
    al_truthy(b) &&
    al_truthy(c) &&
    al_truthy(sd) &&
    al_equal(xaAirInstOp(f), "l.fmsub") &&
    al_equal(xaAirInstArgs(f), [tail(a), tail(b), tail(c)]) &&
    al_equal(xaAirInstOp(st), "l.storex") &&
    (xaAirInstAttrs(st) === null) &&
    al_equal(xaAirInstArgs(st), [[sym("imm-type"), ety], dst, off, [sym("imm-i"), 1n], [sym("imm-i"), delta], sd]))) {
    return [head(a), head(b), head(c)];
  } else {
    return null;
  }
}

/** Match one scalar destination consumed exactly once, so deleting or retyping it cannot affect another use. */
// local
function xaBeA64FmlsSingleDst(ins: unknown, ety: unknown, uses: unknown): unknown {
  const ds = xaAirInstDsts(ins);
  const nm = xaAirVDstName(head(ds));
  if ((pairp(ds) &&
    (tail(ds) === null) &&
    al_equal(xaAirVDstType(head(ds)), ety) &&
    al_equal((uses.get(nm) ?? null), 1n))) {
    return [sym("var"), nm];
  } else {
    return null;
  }
}

/** Match a lane extraction precisely; using bitcasts or a different lane number is not equivalent. */
// local
function xaBeA64FmlsExtract(ins: unknown, k: unknown, ety: unknown, uses: unknown): unknown {
  if (al_equal(xaAirInstOp(ins), "v.extract")) {
    const as = xaAirInstArgs(ins);
    const v = nth(1n, as);
    const d = xaBeA64FmlsSingleDst(ins, ety, uses);
    if ((al_truthy(d) &&
      al_eq(xaAirVOpTag(v), sym("var")) &&
      al_equal(as, [[sym("imm-type"), ety], v, [sym("imm-i"), k]]))) {
      return cons(v, d);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Require the same ordered inputs, base and offset for all contiguous lane stores. */
// local
function xaBeA64FmlsLanesP(is: unknown, i: unknown, k: unknown, n: unknown, ety: unknown, dst: unknown, off: unknown, baseD: unknown, uses: unknown, args: unknown): unknown {
  return (
    (k === n)
      ? true
      : (
        al_equal(xaBeA64FmlsLane(is, i, k, ety, dst, off, baseD, uses), args)
          ? xaBeA64FmlsLanesP(is, al_wrap((i + 5n)), al_wrap((k + 1n)), n, ety, dst, off, baseD, uses, args)
          : null
      )
  );
}

/**
 * Keep the portable AIR scalarized. AArch64 can combine exactly 16 bytes into FMLS + STR Q on an Alien vector,
 * preserving non-zero folded `l.storex` base displacements (e.g. +11 header offset) via an `l.add` offset op.
 */
// local
function xaBeA64FmlsGroup(is: unknown, i: unknown, vt: unknown, uses: unknown, tid: unknown): unknown {
  const f = al_vec_ref(is, al_wrap((i + 3n)));
  const st = al_vec_ref(is, al_wrap((i + 4n)));
  const sa = xaAirInstArgs(st);
  const ety = xaAirVDstType(head(xaAirInstDsts(f)));
  const n = (al_equal(ety, "f64") ? 2n : (al_equal(ety, "f32") ? 4n : 0n));
  const ty = [sym("vec"), ety, n];
  const hasSt = (
    al_equal(xaAirInstOp(st), "l.storex") &&
    (al_bool((xaListLen(sa) === 6n)) && al_eq(xaAirVOpTag(nth(4n, sa)), sym("imm-i")))
  );
  const dst = (al_truthy(hasSt) ? nth(1n, sa) : null);
  const off = (al_truthy(hasSt) ? nth(2n, sa) : null);
  const baseD = (al_truthy(hasSt) ? xaAirVOpArg1(nth(4n, sa)) : -1n);
  const as = (
    (al_truthy(hasSt) &&
      numberp(baseD) &&
      (!f64p(baseD)) &&
      al_truthy(xaAirLFixnumFits(baseD)) &&
      (baseD >= 0n) &&
      (baseD <= 4095n) &&
      (n > 0n) &&
      (al_wrap((i + al_wrap((n * 5n)))) <= al_len(is)) &&
      al_truthy(xaAirVTypeIsP(xaAirVOpType(dst, vt), "val")) &&
      al_truthy(xaAirVTypeIsP(xaAirVOpType(off, vt), "i64")))
      ? xaBeA64FmlsLane(is, i, 0n, ety, dst, off, baseD, uses)
      : null
  );
  if ((al_truthy(as) &&
    al_truthy(xaAirTypeEqP(xaAirVOpType(nth(0n, as), vt), ty)) &&
    al_truthy(xaAirTypeEqP(xaAirVOpType(nth(1n, as), vt), ty)) &&
    al_truthy(xaAirTypeEqP(xaAirVOpType(nth(2n, as), vt), ty)) &&
    al_truthy(xaBeA64FmlsLanesP(is, al_wrap((i + 5n)), 1n, n, ety, dst, off, baseD, uses, as)))) {
    const nm = xaAirVDstName(head(xaAirInstDsts(f)));
    const op = xaAirMkInst([[nm, ty]], "v.a64.fmls", as, null, xaAirInstSrc(f), null);
    if ((baseD === 0n)) {
      const ss = xaAirMkInst(null, "v.store", [[sym("imm-type"), ty], dst, off, [sym("var"), nm]], null, null, null);
      return cons(tid, [al_wrap((n * 5n)), op, ss]);
    } else if (al_eq(xaAirVOpTag(off), sym("imm-i"))) {
      const ss = xaAirMkInst(
        null,
        "v.store",
        [[sym("imm-type"), ty], dst, [sym("imm-i"), (xaAirVOpArg1(off) + baseD)], [sym("var"), nm]],
        null,
        null,
        null
      );
      return cons(tid, [al_wrap((n * 5n)), op, ss]);
    } else {
      const fr = xaAirOptFreshVar("_a64_fmls_off_", tid, vt);
      const onm = head(fr);
      const oa = xaAirMkInst([[onm, "i64"]], "l.add", [off, [sym("imm-i"), baseD]], null, null, null);
      const ss = xaAirMkInst(
        null,
        "v.store",
        [[sym("imm-type"), ty], dst, [sym("var"), onm], [sym("var"), nm]],
        null,
        null,
        null
      );
      return cons(tail(fr), [al_wrap((n * 5n)), oa, op, ss]);
    }
  } else {
    return null;
  }
}

/** Cheap prefilter for the first lane; exact validation happens before the backend changes any instruction. */
// local
function xaBeA64FmlsCandidateP(is: unknown, i: unknown): unknown {
  return (
    al_bool((al_wrap((i + 10n)) <= al_len(is))) &&
    (
      al_equal(xaAirInstOp(al_vec_ref(is, i)), "v.extract") &&
      al_equal(xaAirInstOp(al_vec_ref(is, al_wrap((i + 3n)))), "l.fmsub")
    )
  );
}

/** Rebuild only changed blocks, and compute function-wide use counts lazily on the first candidate. */
// local
function xaBeA64FmlsWalk(bs: unknown, b: unknown, i: unknown, vt: unknown, uses: unknown, tid: unknown, changed: unknown): unknown {
  if ((b === al_len(bs))) {
    if (al_truthy(changed)) {
      return bs;
    } else {
      return null;
    }
  } else {
    const blk = al_vec_ref(bs, b);
    const is = xaAirBlkInsts(blk);
    if ((i === al_len(is))) {
      return xaBeA64FmlsWalk(bs, al_wrap((b + 1n)), 0n, vt, uses, tid, changed);
    } else if ((!(al_truthy(xaBeA64FmlsCandidateP(is, i))))) {
      return xaBeA64FmlsWalk(bs, b, al_wrap((i + 1n)), vt, uses, tid, changed);
    } else {
      const um = (al_truthy(uses) ? uses : xaAirOptCountUsesBlks(bs, 0n, al_len(bs), new Map()));
      const gr = xaBeA64FmlsGroup(is, i, vt, um, tid);
      if ((gr === null)) {
        return xaBeA64FmlsWalk(bs, b, al_wrap((i + 1n)), vt, um, tid, changed);
      } else {
        const r = tail(gr);
        const out = xaBeA64FmlsReplace(is, i, r);
        const bb = xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), out, xaAirBlkTerm(blk), xaAirBlkAttrs(blk));
        return xaBeA64FmlsWalk(vecSet(bs, b, bb), b, al_wrap((i + xaListLen(tail(r)))), vt, um, head(gr), true);
      }
    }
  }
}

/** Replace the verified run and retain the surrounding instruction order. */
// local
function xaBeA64FmlsReplace(is: unknown, i: unknown, r: unknown): unknown {
  return xaAirListToVec(
    xaRevPrepend(
      xaAirOptVecToRevList(is, 0n, i, null),
      xaAppendFast(tail(r), reverse(xaAirOptVecToRevList(is, al_wrap((i + head(r))), al_len(is), null)))
    )
  );
}

/** Run the combine before allocation so all three packed inputs and any spilled result get correct live ranges. */
// local
function xaBeA64FmlsCombine(fn: unknown): unknown {
  const bs = xaAirFnBlocks(fn);
  const out = xaBeA64FmlsWalk(bs, 0n, 0n, xaAirFnValtbl(fn), null, 0n, null);
  if (al_truthy(out)) {
    return xaAirOptRebuildFnBi(fn, out, xaAirFnBlkidx(fn));
  } else {
    return fn;
  }
}

/**
 * MIR build plus allocation `(air-fn mir-res ra-res)` with optional NHR non-safepoint map and AArch64 IPRA leaf clobbers,
 * after every dual-width `lv-avx2` arm is legalized into paired 2x128-bit NEON ops (xa-be-a64-neon-w256-fn, falling back
 * to xa-air-opt-lv-avx2-strip-fn on unsupported shapes) and the GC-root rule R1 product tag legalization (xa-air-l-r1w-fn).
 */
export function xaBeA64RaRematNhrIpra(airFn00: unknown, fastRaP: unknown, checkP: unknown, target: unknown, fnLblMap: unknown, nhrM: unknown, ipraM: unknown, cspOn: unknown): unknown {
  const airFn0 = xaBeA64NeonF32QuietFn(xaBeA64FmlsCombine(xaAirLR1wFn(xaBeA64NeonW256Fn(airFn00))));
  const airFn = (al_truthy(fastRaP) ? airFn0 : xaAirRaRematPresplit(airFn0, target));
  const mir0 = xaBeA64IpraApply(xaBeA64BuildMirWithScanNhrCsp(airFn, target, fnLblMap, nhrM, cspOn), airFn, ipraM);
  const ra0 = (
    al_truthy(fastRaP)
      ? xaAirRaAllocateFastOpts(nth(0n, mir0), target, checkP)
      : xaAirRaAllocateOpts(nth(0n, mir0), target, checkP)
  );
  const fn1 = (al_truthy(fastRaP) ? null : xaAirRaRematFn(airFn, nth(0n, mir0), ra0, target));
  if ((fn1 === null)) {
    return [airFn, mir0, ra0];
  } else {
    const mir1 = xaBeA64IpraApply(xaBeA64BuildMirWithScanNhrCsp(fn1, target, fnLblMap, nhrM, cspOn), fn1, ipraM);
    const ra1 = xaAirRaAllocateOpts(nth(0n, mir1), target, checkP);
    if (al_truthy(xaAirRaRematBetterP(ra0, ra1))) {
      return [fn1, mir1, ra1];
    } else {
      return [airFn, mir0, ra0];
    }
  }
}

/** `xa-be-a64-ra-remat` lowering direct calls to members of the NHR callee map `nhr-m` as non-safepoint calls. */
export function xaBeA64RaRematNhr(airFn0: unknown, fastRaP: unknown, checkP: unknown, target: unknown, fnLblMap: unknown, nhrM: unknown): unknown {
  return xaBeA64RaRematNhrIpra(airFn0, fastRaP, checkP, target, fnLblMap, nhrM, null, true);
}

/** MIR build plus allocation `(air-fn mir-res ra-res)` with optional AArch64 IPRA narrowed leaf call clobbers. */
export function xaBeA64RaRematIpra(airFn0: unknown, fastRaP: unknown, checkP: unknown, target: unknown, fnLblMap: unknown, ipraM: unknown): unknown {
  return xaBeA64RaRematNhrIpra(airFn0, fastRaP, checkP, target, fnLblMap, null, ipraM, true);
}

/**
 * MIR build plus allocation `(air-fn mir-res ra-res)`: small constants live across a safepoint are first cloned at
 * their uses (xa-air-ra-remat-presplit); if the allocator still spills one, the function is re-lowered once with the
 * spilled constants rematerialized (xa-air-ra-remat-fn) when that keeps the frame no larger. The O(N) fast
 * allocator does neither.
 */
export function xaBeA64RaRemat(airFn0: unknown, fastRaP: unknown, checkP: unknown, target: unknown, fnLblMap: unknown): unknown {
  return xaBeA64RaRematIpra(airFn0, fastRaP, checkP, target, fnLblMap, null);
}

/** True when every RA remat fixture source rematerializes through both real backend MIR builders with a smaller frame. */
export function xaBeA64RematStLoop(srcs: unknown, tx: unknown, ta: unknown): unknown {
  if ((srcs === null)) {
    return true;
  } else {
    const f = tail(xaAirParseFunc(head(xaStdParseLisp(head(srcs)))));
    if ((al_truthy(xaAirRaBsRematOkP(f, xaBeX64BuildMir(f, tx), xaBeX64RaRemat(f, null, true, tx, null), tx)) &&
      al_truthy(xaAirRaBsRematOkP(
        f,
        xaBeA64BuildMirWithScan(f, ta, null),
        xaBeA64RaRemat(f, null, true, ta, null),
        ta
      )))) {
      return xaBeA64RematStLoop(tail(srcs), tx, ta);
    } else {
      return null;
    }
  }
}

/** Backend-level remat gate (`--call xa-be-a64-remat-selftest`): `(t "remat" 2)` when both fixtures pass on both targets. */
export function xaBeA64RematSelftest(): unknown {
  const srcs = [xaAirRaBsRematSrc(), xaAirRaBsRematSrc2()];
  return [xaBeA64RematStLoop(srcs, xaAirRaTargetX64(), xaAirRaTargetA64()), "remat", xaListLen(srcs)];
}

/** `xa-be-a64-compile-fn-with-tgt-sv` with no-heap-regs facts `nhr` and optional module IPRA state `ipra`. */
export function xaBeA64CompileFnWithTgtSvNhrIpra(airLFn0: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, fastRaP: unknown, checkP: unknown, target: unknown, svM: unknown, nhr: unknown, ipra: unknown): unknown {
  const fattrs = xaAirFnAttrs(airLFn0);
  if (al_truthy(xaAirVHasAttrP(fattrs, "a64-aead-hw"))) {
    const fname = xaAirFnName(airLFn0);
    return xaAirOk([xaA64AeadLeafIr(fname, xaBeA64FnLbl(fname, fnLblMap)), cmod, [0n, 0n, 0n, sym("fast")]]);
  } else if (al_truthy(xaAirVHasAttrP(fattrs, "a64-media-hw"))) {
    const fname = xaAirFnName(airLFn0);
    return xaAirOk([xaA64MediaLeafIr(fname, xaBeA64FnLbl(fname, fnLblMap)), cmod, [0n, 0n, 0n, sym("fast")]]);
  } else if ((al_truthy(xaAirVHasAttrP(fattrs, "hw-sha1")) &&
    al_truthy(xaAirVHasAttrP(fattrs, "noguard")) &&
    al_equal(xaAirFnName(airLFn0), "rt_sha1_blocks_shani"))) {
    return xaAirOk([xaA64Sha1HwIr(xaBeA64FnLbl("rt_sha1_blocks_shani", fnLblMap)), cmod, [0n, 0n, 0n, sym("fast")]]);
  } else {
    return xaBeA64CompileAirFnSvIpra(airLFn0, fnLblMap, dataMap, cmod, fastRaP, checkP, target, svM, nhr, ipra, null);
  }
}

/**
 * Dump-evidence compile of one AIR-L function (checked, no IPRA): the payload of xa-be-a64-compile-fn-with-tgt-sv-nhr
 * extended with the entry's ` (ev 1 ...)` text bound to the compiled AIR-L function (xa-be-a64-csp-bind-ev) and that
 * function itself, which the dump prints as its AIR-L.
 */
export function xaBeA64CompileFnEv(airLFn0: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, target: unknown, svM: unknown, nhr: unknown): unknown {
  const fattrs = xaAirFnAttrs(airLFn0);
  if (al_truthy(xaAirVHasAttrP(fattrs, "a64-aead-hw"))) {
    const fname = xaAirFnName(airLFn0);
    const ir = xaA64AeadLeafIr(fname, xaBeA64FnLbl(fname, fnLblMap));
    return xaAirOk([ir, cmod, [0n, 0n, 0n, sym("fast")], xaBeA64MirDumpEv(airLFn0, ir), airLFn0]);
  } else if (al_truthy(xaAirVHasAttrP(fattrs, "a64-media-hw"))) {
    const fname = xaAirFnName(airLFn0);
    const ir = xaA64MediaLeafIr(fname, xaBeA64FnLbl(fname, fnLblMap));
    return xaAirOk([ir, cmod, [0n, 0n, 0n, sym("fast")], xaBeA64MirDumpEv(airLFn0, ir), airLFn0]);
  } else if ((al_truthy(xaAirVHasAttrP(fattrs, "hw-sha1")) &&
    al_truthy(xaAirVHasAttrP(fattrs, "noguard")) &&
    al_equal(xaAirFnName(airLFn0), "rt_sha1_blocks_shani"))) {
    const ir = xaA64Sha1HwIr(xaBeA64FnLbl("rt_sha1_blocks_shani", fnLblMap));
    return xaAirOk([ir, cmod, [0n, 0n, 0n, sym("fast")], xaBeA64MirDumpEv(airLFn0, ir), airLFn0]);
  } else {
    return xaBeA64CompileAirFnSvIpra(airLFn0, fnLblMap, dataMap, cmod, null, true, target, svM, nhr, null, true);
  }
}

/** `xa-be-a64-compile-fn-with-tgt-sv` with no-heap-regs facts `nhr` (nil, `'local`, or a module NHR map). */
export function xaBeA64CompileFnWithTgtSvNhr(airLFn0: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, fastRaP: unknown, checkP: unknown, target: unknown, svM: unknown, nhr: unknown): unknown {
  return xaBeA64CompileFnWithTgtSvNhrIpra(airLFn0, fnLblMap, dataMap, cmod, fastRaP, checkP, target, svM, nhr, null);
}

/** Compile one AIR-L function to peephole-optimized AArch64 IR using a prebuilt RA target, optional `sv-m`, and optional IPRA state. */
export function xaBeA64CompileFnWithTgtIpra(airLFn0: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, fastRaP: unknown, checkP: unknown, target: unknown, svM: unknown, ipra: unknown): unknown {
  return xaBeA64CompileFnWithTgtSvNhrIpra(airLFn0, fnLblMap, dataMap, cmod, fastRaP, checkP, target, svM, null, ipra);
}

/** Compile one AIR-L function body to peephole-optimized AArch64 IR with resolved NHR call facts `nhr` and optional IPRA state. */
// local
function xaBeA64CompileAirFnSvIpra(airLFn0: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, fastRaP: unknown, checkP: unknown, target: unknown, svM: unknown, nhr: unknown, ipra: unknown, evP: unknown): unknown {
  const airLFn0b = (al_truthy(fastRaP) ? airLFn0 : xaBeA64HoistLoopConsts(airLFn0));
  const ipraM = ((ipra === null) ? null : al_vec_ref(ipra, 1n));
  const ipraLblM = ((ipra === null) ? null : al_vec_ref(ipra, 2n));
  const rm = xaBeA64RaRematNhrIpra(airLFn0b, fastRaP, checkP, target, fnLblMap, xaBeA64NhrResolve(nhr, airLFn0b, cmod, fastRaP), ipraM, xaBeA64CspModeOkP(cmod, fastRaP, fnLblMap));
  const airLFn = nth(0n, rm);
  const mirRes = nth(1n, rm);
  const mfn = nth(0n, mirRes);
  const vmap = nth(1n, mirRes);
  const bmap = nth(3n, mirRes);
  const cloSelfVids = nth(4n, mirRes);
  const fscan = nth(5n, mirRes);
  const callUseM = xaBeA64IpraPatchCuse(nth(6n, mirRes), ipraLblM);
  const raRes = nth(2n, rm);
  const raChk = (al_truthy(checkP) ? xaAirRaCheckResult(mfn, target, raRes) : [true, null]);
  if ((nth(0n, raChk) === null)) {
    return xaAirErr(("Post-RA check failed in " + (xaAirFnName(airLFn) + (": " + xaBeA64JoinErrs(nth(1n, raChk))))));
  } else {
    const fname = xaAirFnName(airLFn);
    const noguardP = xaAirVHasAttrP(xaAirFnAttrs(airLFn), "noguard");
    const blks = xaAirFnBlocks(airLFn);
    const nblks = xaAirVNblks(blks);
    const blRes = xaBeA64ReserveBlkLbls(nblks, cmod);
    const blkLblMap = head(blRes);
    const cmod1 = tail(blRes);
    const locMap = al_or(xaAirRaResLocVec(raRes), () => xaAirRaResLocMap(raRes));
    const nVregs = al_len(xaAirRaMfnVregs(mfn));
    const useCntM = cons(vmap, xaBeA64CountFnUsesV(blks, nblks, vmap, nVregs));
    const hasSw = nth(2n, fscan);
    const hasFp = nth(3n, fscan);
    const bjoinM0 = xaBeA64BuildBoolJoins(blks, 0n, nblks, useCntM, new Map());
    const bjoinM = ((al_len(bjoinM0) === 0n) ? null : bjoinM0);
    const emitOrd0 = xaBeA64PartitionColdOrderEx(xaAirRaResOrder(raRes), blks, bjoinM, null, null);
    const emitOrd = head(xaAirOptLoopLayout(emitOrd0, blks, bmap, null, null));
    const leafPlan = xaBeLeafCAbiPlan(dataMap);
    const leafCabiP = al_bool((!(leafPlan === null)));
    const fr0 = xaBeA64BuildFrameWithScan(airLFn, mfn, raRes, nth(2n, mirRes), fscan, leafCabiP);
    const em0r = xaBeA64EmitFnBodyEx(airLFn, raRes, locMap, vmap, fr0, target, cloSelfVids, fnLblMap, dataMap, blkLblMap, bmap, useCntM, bjoinM, emitOrd, hasSw, cmod1, evP);
    const em0 = xaBeA64EvStripEm(evP, em0r);
    const needRetry = (al_truthy(xaBeA64FrFramelessP(fr0)) ? xaBeA64IrUsesNegFpP(head(em0)) : null);
    const fr = (
      al_truthy(needRetry)
        ? xaBeA64BuildFrameWithScan(airLFn, mfn, raRes, nth(2n, mirRes), fscan, true)
        : fr0
    );
    const emr = (
      al_truthy(needRetry)
        ? xaBeA64EmitFnBodyEx(airLFn, raRes, locMap, vmap, fr, target, cloSelfVids, fnLblMap, dataMap, blkLblMap, bmap, useCntM, bjoinM, emitOrd, hasSw, cmod1, evP)
        : em0r
    );
    const em = (al_truthy(needRetry) ? xaBeA64EvStripEm(evP, emr) : em0);
    const safeSlotMin = (al_truthy(hasFp) ? 0n : ((xaBeA64FrAllocaBase(fr) < 0n) ? xaBeA64FrTmp3(fr) : -1000000000n));
    const isrP = xaAirVHasAttrP(xaAirFnAttrs(airLFn), "isr");
    const rawMvP = xaAirIntFnRawMvP(airLFn);
    const bpLbls = xaBeA64BpLblMap(blks, 0n, nblks, blkLblMap, new Map());
    const irPre = (al_truthy(isrP) ? head(em) : xaBeA64PeepPre(head(em)));
    const irPeep = (
      al_truthy(isrP)
        ? irPre
        : xaBeA64PeepholeCoreSvBp(irPre, safeSlotMin, hasSw, callUseM, svM, rawMvP, bpLbls)
    );
    const irTco = (
      (al_truthy(isrP) || al_truthy(rawMvP) || al_truthy(leafCabiP))
        ? irPeep
        : xaBeA64PeepSiblingTco(irPeep, fr, hasFp, svM)
    );
    const irRcs = (
      (al_truthy(isrP) || al_truthy(leafCabiP))
        ? irTco
        : xaBeA64RemapCalleeSavedEx(irTco, fr, cloSelfVids, hasFp, callUseM, rawMvP)
    );
    const irDss = (al_truthy(isrP) ? irRcs : xaBeA64DeadSlotStores(irRcs, fr, safeSlotMin, hasFp));
    const irTrim = xaBeA64TrimFrame(irDss, fr);
    const irCcsw = (
      (al_truthy(isrP) || al_truthy(leafCabiP))
        ? irTrim
        : xaBeA64ColdCallSwEx(irTrim, fr, cloSelfVids, hasFp, callUseM, rawMvP, tail(em))
    );
    const swRes = (
      (al_truthy(isrP) ||
        al_truthy(leafCabiP) ||
        (al_truthy(rawMvP) && al_truthy(xaBeA64IrHasExactOpP(irCcsw, [sym("str-x"), 31n, 28n, 224n]))))
        ? cons(irCcsw, tail(em))
        : xaBeA64ShrinkWrap(irCcsw, fr, noguardP, hasFp, tail(em))
    );
    const irScm = (al_truthy(isrP) ? head(swRes) : xaBeA64PeepSinkColdMov(head(swRes)));
    const irThr = xaBeA64PeepThreadJmpsLate(irScm, bpLbls);
    const hasVol = xaBeA64FnHasVolP(blks, 0n, nblks);
    const irPost = (al_truthy(isrP) ? irThr : xaBeA64PeepPost(irThr));
    const irPair = (
      al_truthy(leafCabiP)
        ? irPost
        : xaBeA64PeepPairLdstBp(irPost, (al_truthy(hasVol) ? hasVol : isrP), bpLbls)
    );
    const irRelo = (al_truthy(isrP) ? irPair : xaBeA64PeepFinalReloads(irPair, safeSlotMin, null));
    const noTcP = xaAirVHasAttrP(xaAirFnAttrs(airLFn), "no-tc");
    const singleRetP = (
      al_truthy(noTcP)
        ? (
          (!al_truthy(rawMvP))
            ? ((xaListLen(xaAirFnRets(airLFn)) <= 1n) ? xaBeA64NoMvFwdBlksP(blks, 0n, nblks) : null)
            : null
        )
        : null
    );
    const irPp = (
      (al_truthy(isrP) || al_truthy(leafCabiP))
        ? irRelo
        : xaBeA64StripSvNomv(
          xaBeA64PostPeepEx(irRelo, callUseM, singleRetP, rawMvP, safeSlotMin, (al_truthy(hasVol) ? hasVol : isrP)),
          airLFn
        )
    );
    const newCmod = tail(swRes);
    const nGcSlots = xaBeA64FrNTot(fr);
    const totBytes = xaBeA64FrTotBelow(fr);
    const irList = (
      (al_truthy(isrP) || al_truthy(leafCabiP))
        ? irPp
        : xaBeA64CompactRawFrame(irPp, noTcP, noguardP, xaBeA64FrCountedP(fr), hasFp, ipraLblM)
    );
    const minGuard = (al_truthy(xaBeA64FrFramelessP(fr)) ? 0n : al_wrap((totBytes + 16n)));
    const chk = (
      al_truthy(checkP)
        ? xaBeA64CheckIrFull(irList, xaBeA64FrCountedP(fr), nGcSlots, noguardP, minGuard)
        : cons(true, null)
    );
    const dfin = xaDwsA64FinishFn(
      irList,
      tail(em),
      xaBeA64FnLbl(fname, fnLblMap),
      airLFn,
      locMap,
      vmap,
      fr,
      al_bool((!(al_eq(irRcs, irTco)))),
      al_bool((!(al_eq(irList, irPp)))),
      newCmod,
      evP
    );
    if ((head(chk) === null)) {
      return xaAirErr(("Post-emission A64 IR check failed in " + (fname + (": " + xaBeA64JoinErrs(tail(chk))))));
    } else {
      return xaAirOk(
        xaBeA64EvPayload(
          evP,
          head(dfin),
          tail(dfin),
          [
            nVregs,
            nGcSlots,
            totBytes,
            xaAirRaResMode(raRes),
            (al_truthy(leafCabiP) ? xaBeA64LeafParamHomes(airLFn, leafPlan, locMap, vmap, fr) : null)
          ],
          [
            airLFn,
            mfn,
            raRes,
            emitOrd,
            fnLblMap,
            head(emr),
            head(em),
            vmap,
            locMap,
            blkLblMap,
            xaBeA64OwnChain(
              evP,
              (al_truthy(evP) ? tail(xaBeA64EvSplit(head(emr), -1n, -1n, null, null, null, null)) : null),
              [
                head(em),
                irPre,
                irPeep,
                irTco,
                irRcs,
                irDss,
                irTrim,
                irCcsw,
                head(swRes),
                irScm,
                irThr,
                irPost,
                irPair,
                irRelo,
                irPp,
                irList
              ]
            ),
            null,
            fr
          ]
        )
      );
    }
  }
}

/** Compile one AIR-L function to peephole-optimized AArch64 IR using a prebuilt RA target and optional `sv-m`. */
export function xaBeA64CompileFnWithTgtSv(airLFn0: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, fastRaP: unknown, checkP: unknown, target: unknown, svM: unknown): unknown {
  return xaBeA64CompileFnWithTgtIpra(airLFn0, fnLblMap, dataMap, cmod, fastRaP, checkP, target, svM, null);
}

/**
 * Compile one AIR-L function to peephole-optimized AArch64 IR using a prebuilt RA target: MIR build,
 * full or fast RA, optimistic frameless emission with automatic framed retry, and optional IR check.
 */
export function xaBeA64CompileFnWithTgt(airLFn: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, fastRaP: unknown, checkP: unknown, target: unknown): unknown {
  return xaBeA64CompileFnWithTgtSv(airLFn, fnLblMap, dataMap, cmod, fastRaP, checkP, target, null);
}

/** Compile one AIR-L function to peephole-optimized AArch64 IR using a fresh AArch64 RA target. */
export function xaBeA64CompileFnOpts(airLFn: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, fastRaP: unknown, checkP: unknown): unknown {
  return xaBeA64CompileFnWithTgt(airLFn, fnLblMap, dataMap, cmod, fastRaP, checkP, xaAirRaTargetA64());
}

/** Compile one AIR-L function to AArch64 IR with post-RA and post-emission checks enabled. */
export function xaBeA64CompileFn(airLFn: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, fastRaP: unknown): unknown {
  return xaBeA64CompileFnOpts(airLFn, fnLblMap, dataMap, cmod, fastRaP, true);
}

/** Build a lookup map from AIR module `(data name kind payload)` declarations. */
export function xaBeA64BuildDataMapLoop(entries: unknown, dm: unknown): unknown {
  if ((entries === null)) {
    return dm;
  } else {
    const d = head(entries);
    return xaBeA64BuildDataMapLoop(tail(entries), mapPut(dm, al_str(nth(0n, d)), [al_str(nth(1n, d)), nth(2n, d)]));
  }
}

/** Compile a list of AIR-L functions sequentially with a hoisted RA target and optional module IPRA while threading `cmod`. */
// local
function xaBeA64CompileModLoopIpra(funcs: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, fastRaP: unknown, checkP: unknown, target: unknown, ipra: unknown, acc: unknown): unknown {
  if ((funcs === null)) {
    return xaAirOk([reverse(acc), cmod]);
  } else {
    const fn = head(funcs);
    const res = xaBeA64CompileFnWithTgtIpra(fn, fnLblMap, dataMap, cmod, fastRaP, checkP, target, null, ipra);
    if (al_truthy(xaAirErrP(res))) {
      return res;
    } else {
      const payload = tail(res);
      const fnIr = nth(0n, payload);
      const cmod1 = nth(1n, payload);
      const ipra1 = xaBeA64IpraRecord(ipra, fn, fnIr);
      return xaBeA64CompileModLoopIpra(tail(funcs), fnLblMap, dataMap, cmod1, fastRaP, checkP, target, ipra1, cons(xaBeA64IpraAlign(fnIr, fn, ipra), acc));
    }
  }
}

/** Compile a list of AIR-L functions sequentially with a hoisted RA target while threading `cmod`. */
export function xaBeA64CompileModLoopWithTgt(funcs: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, fastRaP: unknown, checkP: unknown, target: unknown, acc: unknown): unknown {
  return xaBeA64CompileModLoopIpra(funcs, fnLblMap, dataMap, cmod, fastRaP, checkP, target, xaBeA64IpraInit(funcs), acc);
}

/** Compile a list of AIR-L functions sequentially while hoisting the AArch64 RA target once. */
export function xaBeA64CompileModLoopOpts(funcs: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, fastRaP: unknown, checkP: unknown, acc: unknown): unknown {
  return xaBeA64CompileModLoopWithTgt(funcs, fnLblMap, dataMap, cmod, fastRaP, checkP, xaAirRaTargetA64(), acc);
}

/** Compile a module's functions sequentially with post-RA and post-emission checks enabled. */
export function xaBeA64CompileModLoop(funcs: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, fastRaP: unknown, acc: unknown): unknown {
  return xaBeA64CompileModLoopOpts(funcs, fnLblMap, dataMap, cmod, fastRaP, true, acc);
}

/** Fork a clean per-worker `cmod` with a disjoint label-id base and empty local intern logs for parallel compilation. */
export function xaBeA64CmodChunkInit(mod: unknown, baseId: unknown): unknown {
  const v = tail(tail(tail(mod)));
  const nv = mapPut(mapPut(mapPut(mapPut(mapPut(mapPut(mapPut(v, 5n, null), 7n, null), 9n, null), 11n, null), 12n, null), 13n, null), 23n, xaDwsDbgWorker(al_at(v, 23n), baseId));
  return cons(null, cons(null, cons(baseId, nv)));
}

/** Write merged symbol/string/bigint/quote/data intern tables and advanced id counter back into `cmod`. */
export function xaBeA64CmodMergeFinal(mod: unknown, newId: unknown, syms: unknown, symord: unknown, strs: unknown, strord: unknown, bigs: unknown, bigord: unknown, quos: unknown, data: unknown): unknown {
  const v = tail(tail(tail(mod)));
  const v1 = mapPut(mapPut(mapPut(mapPut(v, 6n, syms), 7n, symord), 8n, strs), 9n, strord);
  const v2 = mapPut(mapPut(mapPut(mapPut(v1, 10n, bigs), 11n, bigord), 12n, quos), 13n, data);
  return cons(null, cons(null, cons(newId, mapPut(v2, 5n, null))));
}

/** Split the first `k` items off a work list to partition functions across parallel compiler workers. */
export function xaBeA64ParTakeDrop(xs: unknown, k: unknown, acc: unknown): unknown {
  if (((k <= 0n) || (xs === null))) {
    return cons(reverse(acc), xs);
  } else {
    return xaBeA64ParTakeDrop(tail(xs), (k - 1n), cons(head(xs), acc));
  }
}

/** Merge a worker's newly interned symbol, string, or bigint entries into the master lookup map. */
export function xaBeA64ParMergeIntern(ord: unknown, tbl: unknown): unknown {
  if ((ord === null)) {
    return tbl;
  } else {
    const it = head(ord);
    const t0 = ((tbl === null) ? new Map() : tbl);
    if ((!t0.has(tail(it)))) {
      return xaBeA64ParMergeIntern(tail(ord), mapPut(t0, tail(it), head(it)));
    } else {
      return xaBeA64ParMergeIntern(tail(ord), t0);
    }
  }
}

/** Partition a function list into `nworkers` balanced worker tasks with disjoint `cmod` id ranges and optional `sv-m`. */
export function xaBeA64ParSplitTasksSv(funcs: unknown, k: unknown, nworkers: unknown, q: unknown, r: unknown, id0: unknown, idStep: unknown, cmod: unknown, fnLblMap: unknown, dataMap: unknown, fastRaP: unknown, checkP: unknown, svM: unknown, acc: unknown): unknown {
  if ((k >= nworkers)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const ck = (q + ((k < r) ? 1n : 0n));
    const pr = xaBeA64ParTakeDrop(funcs, ck, null);
    const task = [(id0 + ((k + 1n) * idStep)), head(pr), cmod, fnLblMap, dataMap, fastRaP, checkP, svM];
    return xaBeA64ParSplitTasksSv(tail(pr), (k + 1n), nworkers, q, r, id0, idStep, cmod, fnLblMap, dataMap, fastRaP, checkP, svM, cons(task, acc));
  }
}

/** Partition a function list into `nworkers` balanced worker tasks with disjoint `cmod` id ranges. */
export function xaBeA64ParSplitTasks(funcs: unknown, k: unknown, nworkers: unknown, q: unknown, r: unknown, id0: unknown, idStep: unknown, cmod: unknown, fnLblMap: unknown, dataMap: unknown, fastRaP: unknown, checkP: unknown, acc: unknown): unknown {
  return xaBeA64ParSplitTasksSv(funcs, k, nworkers, q, r, id0, idStep, cmod, fnLblMap, dataMap, fastRaP, checkP, null, acc);
}

/** Worker entry point compiling one chunk of AIR-L functions to AArch64 IR lists. */
export function xaBeA64ParCompileChunk(task: unknown): unknown {
  const baseId = nth(0n, task);
  const chunkFuncs = nth(1n, task);
  const cmod = nth(2n, task);
  const fnLblMap = nth(3n, task);
  const dataMap = nth(4n, task);
  const fastRaP = nth(5n, task);
  const checkP = nth(6n, task);
  const m0 = xaBeA64CmodChunkInit(cmod, baseId);
  return xaBeA64CompileModLoopOpts(chunkFuncs, fnLblMap, dataMap, m0, fastRaP, checkP, null);
}

/** Merge parallel worker IR lists and intern tables back into deterministic order. */
export function xaBeA64ParMergeRes(resVec: unknown, idx: unknown, nchunks: unknown, cmod: unknown, newId: unknown, irsRev: unknown, syms: unknown, symord: unknown, strs: unknown, strord: unknown, bigs: unknown, bigord: unknown, quos: unknown, data: unknown): unknown {
  if ((idx >= nchunks)) {
    return xaAirOk(
      [
        reverse(irsRev),
        xaBeA64CmodMergeFinal(cmod, newId, syms, symord, strs, strord, bigs, bigord, quos, data)
      ]
    );
  } else {
    const cr = al_at(resVec, idx);
    if (al_truthy(xaAirErrP(cr))) {
      return cr;
    } else {
      const pl = tail(cr);
      const cirs = nth(0n, pl);
      const cm = nth(1n, pl);
      const csymord = xaCmodXcmsymord(cm);
      const cstrord = xaCmodXcmstrord(cm);
      const cbigord = xaCmodXcmbigord(cm);
      const cquos = xaCmodXcmquos(cm);
      const cdata = xaCmodXcmdata(cm);
      return xaBeA64ParMergeRes(resVec, al_wrap((idx + 1n)), nchunks, xaDwsMergeDbgCm(cmod, cm), newId, xaRevPrepend(cirs, irsRev), xaBeA64ParMergeIntern(csymord, syms), xaAppendFast(csymord, symord), xaBeA64ParMergeIntern(cstrord, strs), xaAppendFast(cstrord, strord), xaBeA64ParMergeIntern(cbigord, bigs), xaAppendFast(cbigord, bigord), xaAppendFast(cquos, quos), xaAppendFast(cdata, data));
    }
  }
}

/** True when `iv[j, lim)` reaches `(lbl tgt)` after at least one non-label instruction (`seen`). */
export function xaBeA64EvHasBodyLblP(iv: unknown, j: unknown, lim: unknown, tgt: unknown, seen: unknown): unknown {
  if ((j >= lim)) {
    return null;
  } else if (al_eq(head(al_at(iv, j)), sym("lbl"))) {
    if (al_equal(nth(1n, al_at(iv, j)), tgt)) {
      return seen;
    } else {
      return xaBeA64EvHasBodyLblP(iv, al_wrap((j + 1n)), lim, tgt, seen);
    }
  } else {
    return xaBeA64EvHasBodyLblP(iv, al_wrap((j + 1n)), lim, tgt, true);
  }
}

/** Scan straight-line shrink-wrap prologue/restore instructions from `j` to `lim` for `(b blbl) (lbl lh) ... (lbl blbl)`. */
export function xaBeA64EvSwJoinScan(iv: unknown, j: unknown, lim: unknown, n: unknown): unknown {
  if ((j >= lim)) {
    return null;
  } else {
    const ins = al_at(iv, j);
    const op = head(ins);
    if (al_eq(op, sym("b"))) {
      return (
        (al_wrap((j + 1n)) < n)
          ? (
            al_eq(head(al_at(iv, al_wrap((j + 1n)))), sym("lbl"))
              ? xaBeA64EvHasBodyLblP(iv, al_wrap((j + 2n)), ((al_wrap((j + 256n)) < n) ? al_wrap((j + 256n)) : n), nth(1n, ins), null)
              : null
          )
          : null
      );
    } else if ((al_truthy(member(op, [sym("bl"), sym("blr"), sym("brk"), sym("ret"), sym("lbl")])) ||
      al_truthy(xaBeA64EvBrP(ins)))) {
      return null;
    } else {
      return xaBeA64EvSwJoinScan(iv, al_wrap((j + 1n)), lim, n);
    }
  }
}

/** True when frame push at `p` opens a `join-lbl` shrink-wrap prologue (`pfx-rw + pro + restores + (b blbl) + join-orig + (lbl blbl)`). */
export function xaBeA64EvSwJoinP(iv: unknown, p: unknown, n: unknown): unknown {
  return (
    (p > 4n)
      ? (
        (!(al_truthy(xaBeA64EvStubAfterP(iv, al_wrap((p + 1n)), n))))
          ? xaBeA64EvSwJoinScan(iv, al_wrap((p + 1n)), ((al_wrap((p + 100n)) < n) ? al_wrap((p + 100n)) : n), n)
          : null
      )
      : null
  );
}

/** Tail-recursive scan for the last non-move register write in duplicate run `v[s, hi)`, falling back to `fb`. */
export function xaBeA64EvLastDupLoop(v: unknown, s: unknown, hi: unknown, fb: unknown): unknown {
  const j = xaBeA64EvLastNonaddr(v, s, hi);
  if ((j < 0n)) {
    return fb;
  } else if (al_truthy(member(head(al_at(v, j)), [sym("mov-rr"), sym("fmov-dd")]))) {
    return xaBeA64EvLastDupLoop(v, s, j, ((fb < 0n) ? j : fb));
  } else {
    return j;
  }
}

/** Collect the set of hot `main` block IDs present in owner vector `ov[j, n)`. */
export function xaBeA64EvHotBlks(ov: unknown, j: unknown, n: unknown, m: unknown): unknown {
  if ((j >= n)) {
    return m;
  } else {
    const k = xaBeA64EvPosKey(al_at(ov, j));
    return xaBeA64EvHotBlks(ov, al_wrap((j + 1n)), n, (pairp(k) ? mapPut(m, head(k), true) : m));
  }
}

