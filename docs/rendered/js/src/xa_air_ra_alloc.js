// [Alien pure view (js) | 263 fns, 0 structs | 0 effectful]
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
function al_vec_ref(v, i) { // negative i counts from the end; out of range is an error
  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= v.length) throw new Error("Index out of bounds");
  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt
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

/** Returns true when a parallel-copy location is a stack/memory slot (`gc-slot`, `raw-slot`, `simd-slot`, or `scratch-slot`). */
function xaAirRaParcopySlotP(loc) {
  return (
    pairp(loc) &&
    (
      al_eq(head(loc), sym("gc-slot")) ||
      (
        al_eq(head(loc), sym("raw-slot")) ||
        (al_eq(head(loc), sym("simd-slot")) || al_eq(head(loc), sym("scratch-slot")))
      )
    )
  );
}

/** Prefix-matching helper used to classify FP and SIMD register names (non-allocating). */
function xaAirRaParcopyStartsWithP(s, pfx) {
  return stringEqAt(s, 0n, pfx);
}

/** Checks whether an ASCII code point is a decimal digit `'0'..'9'`. */
function xaAirRaParcopyDigitP(cc) {
  return (al_bool((cc >= 48n)) && al_bool((cc <= 57n)));
}

/** Identifies 128-bit+ SIMD locations (tagged SIMD slots, `ymm*`/`zmm*`, or AArch64 `q*`/`v*` regs). */
function xaAirRaParcopySimdLocP(loc) {
  if (pairp(loc)) {
    return (
      al_eq(head(loc), sym("simd-slot")) ||
      (
        al_eq(head(loc), sym("raw-slot")) &&
        (pairp(tail(tail(loc))) && al_eq(nth(2n, loc), sym("simd")))
      )
    );
  } else if (stringp(loc)) {
    return al_or(
      xaAirRaParcopyStartsWithP(loc, "ymm"),
      () => al_or(
        xaAirRaParcopyStartsWithP(loc, "zmm"),
        () => (
          (al_len(loc) >= 2n)
            ? (
              ((al_at(loc, 0n) === 113n) || (al_at(loc, 0n) === 118n))
                ? xaAirRaParcopyDigitP(al_at(loc, 1n))
                : null
            )
            : null
        )
      )
    );
  } else {
    return null;
  }
}

/** True when the list `xs` has at most `k` elements; walks at most k+1 cells. */
function xaAirRaLenLeP(xs, k) {
  if ((xs === null)) {
    return true;
  } else if ((k <= 0n)) {
    return null;
  } else {
    return xaAirRaLenLeP(tail(xs), al_wrap((k - 1n)));
  }
}

/**
 * xa-air-ra-parcopy-validate for a short copy list: the destinations seen so far live in a list compared with `equal`,
 * as the map keys compare, so the verdict and its order are unchanged without hashing every location.
 */
function xaAirRaParcopyValidateL(copies, tmpReg, seen) {
  if ((copies === null)) {
    return null;
  } else {
    const p = head(copies);
    const d = head(p);
    const s = tail(p);
    if ((al_equal(d, tmpReg) || al_equal(s, tmpReg))) {
      return [sym("err"), ("parcopy tmp-reg conflict: " + formatSexp(tmpReg))];
    } else if (al_truthy(xaAirRaInListP(d, seen))) {
      return [sym("err"), ("parcopy duplicate destination: " + formatSexp(d))];
    } else {
      return xaAirRaParcopyValidateL(tail(copies), tmpReg, cons(d, seen));
    }
  }
}

/** Rejects parallel copies that touch the reserved cycle-break temp register or assign the same destination twice. */
function xaAirRaParcopyValidate(copies, tmpReg, dsts) {
  if ((copies === null)) {
    return null;
  } else {
    const p = head(copies);
    const d = head(p);
    const s = tail(p);
    if ((al_equal(d, tmpReg) || al_equal(s, tmpReg))) {
      return [sym("err"), ("parcopy tmp-reg conflict: " + formatSexp(tmpReg))];
    } else if (dsts.has(d)) {
      return [sym("err"), ("parcopy duplicate destination: " + formatSexp(d))];
    } else {
      return xaAirRaParcopyValidate(tail(copies), tmpReg, mapPut(dsts, d, true));
    }
  }
}

/** Drops trivial `dst == src` identity moves before parallel-copy scheduling. */
function xaAirRaParcopyFilterSelf(copies, acc) {
  if ((copies === null)) {
    return reverse(acc);
  } else {
    const p = head(copies);
    return xaAirRaParcopyFilterSelf(tail(copies), (al_equal(head(p), tail(p)) ? acc : cons(p, acc)));
  }
}

/**
 * Classifies any location belonging to the unified FP/SIMD register-and-slot partition: SIMD slots and the register
 * names `xmm*`/`ymm*`/`zmm*` and `d`/`q`/`v` followed by a digit (`simd-loc-p` or `fp-reg-p`, dispatched on the
 * first character so general-purpose register names cost one test).
 */
function xaAirRaParcopyFpSimdP(loc) {
  if (pairp(loc)) {
    return xaAirRaParcopySimdLocP(loc);
  } else if (stringp(loc)) {
    const n = al_len(loc);
    if ((n === 0n)) {
      return null;
    } else {
      const c0 = al_at(loc, 0n);
      if ((c0 === 120n)) {
        return xaAirRaParcopyStartsWithP(loc, "xmm");
      } else if ((c0 === 121n)) {
        return xaAirRaParcopyStartsWithP(loc, "ymm");
      } else if ((c0 === 122n)) {
        return xaAirRaParcopyStartsWithP(loc, "zmm");
      } else if (((c0 === 113n) || (c0 === 118n) || (c0 === 100n))) {
        return ((n >= 2n) ? xaAirRaParcopyDigitP(al_at(loc, 1n)) : null);
      } else {
        return null;
      }
    }
  } else {
    return null;
  }
}

/** Checks whether an FP/SIMD copy partition touches any 16-byte SIMD location to select wide scratch temporaries. */
function xaAirRaParcopyHasSimdP(copies) {
  if ((copies === null)) {
    return null;
  } else if ((al_truthy(xaAirRaParcopySimdLocP(head(head(copies)))) ||
    al_truthy(xaAirRaParcopySimdLocP(tail(head(copies)))))) {
    return true;
  } else {
    return xaAirRaParcopyHasSimdP(tail(copies));
  }
}

/**
 * Checks whether a copy partition names a 256-bit "ymm" register (x86-64 edges carrying AVX vectors), whose cycles
 * must break through the 32-byte `ymm-tmp` rather than a 16-byte temp.
 */
function xaAirRaParcopyHasYmmP(copies) {
  if ((copies === null)) {
    return null;
  } else if (((stringp(head(head(copies))) && al_truthy(xaAirRaParcopyStartsWithP(head(head(copies)), "ymm"))) ||
    (stringp(tail(head(copies))) && al_truthy(xaAirRaParcopyStartsWithP(tail(head(copies)), "ymm"))))) {
    return true;
  } else {
    return xaAirRaParcopyHasYmmP(tail(copies));
  }
}

/** Splits parallel copies into initial FP/SIMD and GPR buckets while seeding the set of FP/SIMD-touched locations. */
function xaAirRaParcopySeed(copies, fpLocs, fpSimdAcc, gprAcc) {
  if ((copies === null)) {
    return [fpLocs, fpSimdAcc, reverse(gprAcc)];
  } else {
    const p = head(copies);
    const d = head(p);
    const s = tail(p);
    if ((al_truthy(xaAirRaParcopyFpSimdP(d)) || al_truthy(xaAirRaParcopyFpSimdP(s)))) {
      return xaAirRaParcopySeed(tail(copies), mapPut(mapPut(fpLocs, d, true), s, true), cons(p, fpSimdAcc), gprAcc);
    } else {
      return xaAirRaParcopySeed(tail(copies), fpLocs, fpSimdAcc, cons(p, gprAcc));
    }
  }
}

/** Iterates transitive closure over shared slots so any move touching an FP/SIMD-connected slot stays in the FP/SIMD partition. */
function xaAirRaParcopyExpand(rem, fpLocs, fpSimdAcc, gprAcc, changed) {
  if ((rem === null)) {
    if (al_truthy(changed)) {
      return xaAirRaParcopyExpand(reverse(gprAcc), fpLocs, fpSimdAcc, null, null);
    } else {
      return [reverse(gprAcc), reverse(fpSimdAcc)];
    }
  } else {
    const p = head(rem);
    const d = head(p);
    const s = tail(p);
    if ((fpLocs.has(d) || fpLocs.has(s))) {
      return xaAirRaParcopyExpand(tail(rem), mapPut(mapPut(fpLocs, d, true), s, true), cons(p, fpSimdAcc), gprAcc, true);
    } else {
      return xaAirRaParcopyExpand(tail(rem), fpLocs, fpSimdAcc, cons(p, gprAcc), changed);
    }
  }
}

/**
 * Partition GPR vs unified FP/SIMD moves (with transitive slot-closure so shared raw-slots stay together); without an
 * FP/SIMD move no location can join that partition, so the closure is skipped.
 */
function xaAirRaParcopyPartition(copies) {
  const seeded = xaAirRaParcopySeed(copies, new Map(), null, null);
  if ((nth(1n, seeded) === null)) {
    return [nth(2n, seeded), null];
  } else {
    return xaAirRaParcopyExpand(nth(2n, seeded), nth(0n, seeded), nth(1n, seeded), null, null);
  }
}

/** Counts how many pending parallel copies still read each source location to find safe overwrite targets. */
function xaAirRaParcopySrcCounts(rem, counts) {
  if ((rem === null)) {
    return counts;
  } else {
    const s = tail(head(rem));
    const c0 = (counts.get(s) ?? null);
    return xaAirRaParcopySrcCounts(tail(rem), mapPut(counts, s, al_wrap((((c0 === null) ? 0n : c0) + 1n))));
  }
}

/** Finds a pending copy whose destination has zero remaining readers so it can be emitted without clobbering live inputs. */
function xaAirRaParcopyFindReady(rem, counts, prevRev) {
  if ((rem === null)) {
    return null;
  } else {
    const p = head(rem);
    const c0 = (counts.get(head(p)) ?? null);
    if ((((c0 === null) ? 0n : c0) === 0n)) {
      return cons(p, xaRevPrepend(prevRev, tail(rem)));
    } else {
      return xaAirRaParcopyFindReady(tail(rem), counts, cons(p, prevRev));
    }
  }
}

/** True when some pending copy of `rem` reads location `d`. */
function xaAirRaParcopyReadP(rem, d) {
  if ((rem === null)) {
    return null;
  } else if (al_equal(tail(head(rem)), d)) {
    return true;
  } else {
    return xaAirRaParcopyReadP(tail(rem), d);
  }
}

/**
 * xa-air-ra-parcopy-find-ready for a short pending list `all`: a copy is ready when no pending copy reads its
 * destination (a zero source count), found by scanning instead of building the count map; same pick and order.
 */
function xaAirRaParcopyFindReadyL(rem, all, prevRev) {
  if ((rem === null)) {
    return null;
  } else {
    const p = head(rem);
    if (al_truthy(xaAirRaParcopyReadP(all, head(p)))) {
      return xaAirRaParcopyFindReadyL(tail(rem), all, cons(p, prevRev));
    } else {
      return cons(p, xaRevPrepend(prevRev, tail(rem)));
    }
  }
}

/** Picks a slot-targeted copy within a cycle so x86-64 can break memory cycles via `scratch-slot` instead of starving `r11`. */
function xaAirRaParcopyFindSlotPair(rem) {
  if ((rem === null)) {
    return null;
  } else if (al_truthy(xaAirRaParcopySlotP(head(head(rem))))) {
    return head(rem);
  } else {
    return xaAirRaParcopyFindSlotPair(tail(rem));
  }
}

/** Redirects all pending copies reading `old-src` to read from the cycle-break temporary `new-src`. */
function xaAirRaParcopyRewriteSrc(rem, oldSrc, newSrc, acc) {
  if ((rem === null)) {
    return reverse(acc);
  } else {
    const p = head(rem);
    return xaAirRaParcopyRewriteSrc(tail(rem), oldSrc, newSrc, cons((al_equal(tail(p), oldSrc) ? cons(head(p), newSrc) : p), acc));
  }
}

/** Emit move lowering mem-to-mem via `mem-tmp` (never emitting mem-to-mem directly!) */
function xaAirRaParcopyEmitMov(dst, src, memTmp, acc) {
  if ((al_truthy(xaAirRaParcopySlotP(dst)) && al_truthy(xaAirRaParcopySlotP(src)))) {
    return cons([sym("mov"), dst, memTmp], cons([sym("mov"), memTmp, src], acc));
  } else {
    return cons([sym("mov"), dst, src], acc);
  }
}

/** The pending copy of `rem` reading location `loc`, or nil. */
function xaAirRaParcopyReader(rem, loc) {
  if ((rem === null)) {
    return null;
  } else if (al_equal(tail(head(rem)), loc)) {
    return head(rem);
  } else {
    return xaAirRaParcopyReader(tail(rem), loc);
  }
}

/**
 * True when the cycle from copy `p` (each destination read by the next pending copy, back to `p0`, at most `k` steps)
 * holds a slot-to-slot copy, or is no simple cycle, so the memory temp `r11` cannot hold its broken value.
 */
function xaAirRaParcopyCycleM2mP(rem, p0, p, k) {
  const nx = xaAirRaParcopyReader(rem, head(p));
  if (((nx === null) || (k <= 0n))) {
    return true;
  } else if ((al_truthy(xaAirRaParcopySlotP(head(p))) && al_truthy(xaAirRaParcopySlotP(tail(p))))) {
    return true;
  } else if (al_equal(head(nx), head(p0))) {
    return null;
  } else {
    return xaAirRaParcopyCycleM2mP(rem, p0, nx, al_wrap((k - 1n)));
  }
}

/**
 * The first register of `rtmps` (`(reg . free-p)`) that may break the cycle through pending copy `p0` (all pending
 * copies lie on simple cycles when none is ready): a free register (no memory move uses it) always, the memory temp
 * only for a cycle without a slot-to-slot copy, since only that cycle's copies run while it holds the broken value.
 * `m2m` is 'unknown until the cycle is walked; nil when no register may.
 */
function xaAirRaParcopyPickRtmp(rem, p0, rtmps, m2m) {
  if ((rtmps === null)) {
    return null;
  } else if (al_truthy(tail(head(rtmps)))) {
    return head(head(rtmps));
  } else if (al_eq(m2m, sym("unknown"))) {
    return xaAirRaParcopyPickRtmp(rem, p0, rtmps, xaAirRaParcopyCycleM2mP(rem, p0, p0, xaListLen(rem)));
  } else if ((!al_truthy(m2m))) {
    return head(head(rtmps));
  } else {
    return xaAirRaParcopyPickRtmp(rem, p0, tail(rtmps), m2m);
  }
}

/** True when a copy of `copies` reads or writes location `loc`. */
function xaAirRaParcopyTouchesP(copies, loc) {
  if ((copies === null)) {
    return null;
  } else if ((al_equal(head(head(copies)), loc) || al_equal(tail(head(copies)), loc))) {
    return true;
  } else {
    return xaAirRaParcopyTouchesP(tail(copies), loc);
  }
}

/**
 * Sequentializes a register-class copy partition by emitting ready moves and breaking remaining cycles with bounded
 * steps. The cycle to break is the one through a slot destination when `slot-cycle-tmp` (x64 scratch-slot) is set
 * and one exists, else the first pending copy's; its temp is a register of `rtmps` (xa-air-ra-parcopy-pick-rtmp) when
 * one may, else `slot-cycle-tmp` at that slot or `cycle-tmp` (A64 x16 while x17 moves mem-to-mem, or fp/simd temps).
 */
function xaAirRaParcopyLoop(rem, cycleTmp, memTmp, slotCycleTmp, rtmps, steps, maxSteps, acc) {
  if ((rem === null)) {
    return reverse(acc);
  } else if ((steps >= maxSteps)) {
    return [sym("err"), "parcopy iteration cap exceeded"];
  } else {
    const ready = (
      al_truthy(xaAirRaLenLeP(rem, 8n))
        ? xaAirRaParcopyFindReadyL(rem, rem, null)
        : xaAirRaParcopyFindReady(rem, xaAirRaParcopySrcCounts(rem, new Map()), null)
    );
    if ((!(ready === null))) {
      const p = head(ready);
      const nrem = tail(ready);
      return xaAirRaParcopyLoop(nrem, cycleTmp, memTmp, slotCycleTmp, rtmps, al_wrap((steps + 1n)), maxSteps, xaAirRaParcopyEmitMov(head(p), tail(p), memTmp, acc));
    } else {
      const slotP = ((slotCycleTmp === null) ? null : xaAirRaParcopyFindSlotPair(rem));
      const p0 = ((slotP === null) ? head(rem) : slotP);
      const rt = xaAirRaParcopyPickRtmp(rem, p0, rtmps, sym("unknown"));
      const d0 = head(p0);
      const ctmp = ((!(rt === null)) ? rt : ((!(slotP === null)) ? slotCycleTmp : cycleTmp));
      const nrem = xaAirRaParcopyRewriteSrc(rem, d0, ctmp, null);
      const acc1 = xaAirRaParcopyEmitMov(ctmp, d0, memTmp, acc);
      return xaAirRaParcopyLoop(nrem, cycleTmp, memTmp, slotCycleTmp, rtmps, al_wrap((steps + 1n)), maxSteps, acc1);
    }
  }
}

/** Runs the parallel-copy scheduler on one non-empty class partition with a `4*(N+1)` step bound. */
function xaAirRaParcopyRunPart(part, cycleTmp, memTmp, slotCycleTmp, rtmps) {
  if ((part === null)) {
    return null;
  } else {
    return xaAirRaParcopyLoop(part, cycleTmp, memTmp, slotCycleTmp, rtmps, 0n, al_wrap((4n * al_wrap((1n + xaListLen(part))))), null);
  }
}

/** Top-level parallel-copy resolver without frame facts (xa-air-ra-resolve-parcopy-fp). */
function xaAirRaResolveParcopy(copies, tmpReg) {
  return xaAirRaResolveParcopyFp(copies, tmpReg, null);
}

/**
 * Validates, partitions GPR vs FP/SIMD copies and emits mem-to-mem-free moves. x86-64 GPR cycles break through `r11`
 * unless a slot-to-slot copy needs it (never through an XMM register: a `val` would lose its GC-root provenance).
 * `fpo`, a frame fact of a function without SIMD values (nil: none), is `(list fp-reg)`: scalar FP slot-to-slot copies
 * then move through `r11` and FP cycles break through `fp-reg` (the free FP scratch `xmm15`) or `r11`, never through a
 * frame slot.
 */
function xaAirRaResolveParcopyFp(copies, tmpReg, fpo) {
  const verr = (
    al_truthy(xaAirRaLenLeP(copies, 8n))
      ? xaAirRaParcopyValidateL(copies, tmpReg, null)
      : xaAirRaParcopyValidate(copies, tmpReg, new Map())
  );
  if ((!(verr === null))) {
    return verr;
  } else {
    const filtered = xaAirRaParcopyFilterSelf(copies, null);
    const isA64 = al_equal(tmpReg, "x16");
    const scalP = (pairp(fpo) && al_bool((!al_truthy(isA64))));
    const fpr = (
      (al_truthy(scalP) &&
        (!(head(fpo) === null)) &&
        (!(al_truthy(xaAirRaParcopyTouchesP(filtered, head(fpo))))))
        ? head(fpo)
        : null
    );
    if ((filtered === null)) {
      return null;
    } else if ((tail(filtered) === null)) {
      const d = head(head(filtered));
      const s = tail(head(filtered));
      return reverse(xaAirRaParcopyEmitMov(d, s, ((!(al_truthy(xaAirRaParcopyFpSimdP(d)) || al_truthy(xaAirRaParcopyFpSimdP(s)))) ? (al_truthy(isA64) ? "x17" : tmpReg) : ((al_truthy(xaAirRaParcopySimdLocP(d)) || al_truthy(xaAirRaParcopySimdLocP(s))) ? [sym("simd-tmp2")] : (al_truthy(scalP) ? tmpReg : [sym("fp-tmp2")]))), null));
    } else {
      const parts = xaAirRaParcopyPartition(filtered);
      const gprPart = nth(0n, parts);
      const fpSimdPart = nth(1n, parts);
      const gprMemTmp = (al_truthy(isA64) ? "x17" : tmpReg);
      const gprSlotTmp = (al_truthy(isA64) ? null : [sym("scratch-slot")]);
      const gprRt = (al_truthy(isA64) ? null : [cons(tmpReg, null)]);
      const rGpr = xaAirRaParcopyRunPart(gprPart, tmpReg, gprMemTmp, gprSlotTmp, gprRt);
      if ((pairp(rGpr) && al_eq(head(rGpr), sym("err")))) {
        return rGpr;
      } else {
        const hasYmm = xaAirRaParcopyHasYmmP(fpSimdPart);
        const hasSimd = xaAirRaParcopyHasSimdP(fpSimdPart);
        const scal = (al_truthy(scalP) ? al_bool((!al_truthy(hasSimd))) : null);
        const fpCycleTmp = (al_truthy(hasYmm) ? [sym("ymm-tmp")] : (al_truthy(hasSimd) ? [sym("simd-tmp")] : [sym("fp-tmp")]));
        const fpMemTmp = (al_truthy(hasSimd) ? [sym("simd-tmp2")] : (al_truthy(scal) ? tmpReg : [sym("fp-tmp2")]));
        const fpRt = ((!al_truthy(scal)) ? null : ((fpr === null) ? [cons(tmpReg, null)] : [cons(fpr, true)]));
        const rFpSimd = xaAirRaParcopyRunPart(fpSimdPart, fpCycleTmp, fpMemTmp, null, fpRt);
        if ((pairp(rFpSimd) && al_eq(head(rFpSimd), sym("err")))) {
          return rFpSimd;
        } else {
          return xaAppendFast(rGpr, rFpSimd);
        }
      }
    }
  }
}

/**
 * Result record:
 * (vec 'ra-result mode target-name loc-map loc-vec counted-p n-gc-slots
 *      saved-roots saved-rawsave saved-fpsave raw-bytes total-frame-bytes
 *      scrub-plan parcopies moves order ivinfo save-plan)
 * Accessor for the allocator mode (`'full` or `'fast`) recorded in an `ra-result`.
 */
function xaAirRaResMode(r) {
  return al_vec_ref(r, 1n);
}

/** Accessor for the vreg-ID-to-location map (physical register or stack slot) in an `ra-result`. */
function xaAirRaResLocMap(r) {
  return al_vec_ref(r, 3n);
}

/** Accessor for the dense vreg-index-ordered location vector in an `ra-result`. */
function xaAirRaResLocVec(r) {
  return al_vec_ref(r, 4n);
}

/** Accessor for whether the function requires a GC-counted root frame. */
function xaAirRaResCountedP(r) {
  return al_vec_ref(r, 5n);
}

/** Accessor for the total number of GC root slots (saved roots plus GC spills and alignment padding). */
function xaAirRaResNGcSlots(r) {
  return al_vec_ref(r, 6n);
}

/** Accessor for callee-saved root registers (paired with GC slot indices when counted, bare names otherwise). */
function xaAirRaResSavedRoots(r) {
  return al_vec_ref(r, 7n);
}

/** Accessor for callee-saved raw GPRs that must be preserved in the raw frame area. */
function xaAirRaResSavedRawsave(r) {
  return al_vec_ref(r, 8n);
}

/** Accessor for callee-saved FP registers that must be preserved in the raw frame area. */
function xaAirRaResSavedFpsave(r) {
  return al_vec_ref(r, 9n);
}

/** Accessor for the aligned byte size of the non-GC raw spill and callee-save frame area. */
function xaAirRaResRawBytes(r) {
  return al_vec_ref(r, 10n);
}

/** Accessor for the aligned total stack frame size (GC header + GC slots + raw area). */
function xaAirRaResTotalFrameBytes(r) {
  return al_vec_ref(r, 11n);
}

/** Accessor for the per-`h.arena.exit` list of dead root locations to zero before releasing an arena. */
function xaAirRaResScrubPlan(r) {
  return al_vec_ref(r, 12n);
}

/** Accessor for the resolved per-edge sequentialized move lists for all CFG block arguments. */
function xaAirRaResParcopies(r) {
  return al_vec_ref(r, 13n);
}

/** Accessor for pre/post-instruction constraint fixup, reload, spill, and tied-copy move records. */
function xaAirRaResMoves(r) {
  return al_vec_ref(r, 14n);
}

/** Accessor for the RPO block order used to linearize and allocate the function. */
function xaAirRaResOrder(r) {
  return al_vec_ref(r, 15n);
}

/** Accessor for the `ra-ivinfo` interval and instruction metadata bundle. */
function xaAirRaResIvinfo(r) {
  return al_vec_ref(r, 16n);
}

/** Accessor for the cold-safepoint save plan `((pos (reg save-loc rk) ...) ...)` (ascending positions; nil if none). */
function xaAirRaResSavePlan(r) {
  if ((al_len(r) > 17n)) {
    return al_vec_ref(r, 17n);
  } else {
    return null;
  }
}

/** Returns true if a location is a GC-traced stack slot `(gc-slot idx)`. */
function xaAirRaGcSlotP(loc) {
  return (pairp(loc) && al_eq(head(loc), sym("gc-slot")));
}

/** Returns true if a location is an untraced raw stack slot `(raw-slot idx)`. */
function xaAirRaRawSlotP(loc) {
  return (pairp(loc) && al_eq(head(loc), sym("raw-slot")));
}

/** Returns true if a location is either a GC stack slot or a raw stack slot. */
function xaAirRaAnySlotP(loc) {
  return al_or(xaAirRaGcSlotP(loc), () => xaAirRaRawSlotP(loc));
}

/**
 * Flag-liveness checks:
 * pre-inst moves (reload, fixup-in, tied-copy) at ipos: fstart < ipos <= fend
 * post-inst moves (spill, fixup-out) at dpos: fstart < dpos < fend
 */
function xaAirRaInFlagPreP(pos, flagRanges) {
  if ((flagRanges === null)) {
    return null;
  } else if (al_truthy((() => {
    const fr = head(flagRanges);
    return (al_bool((head(fr) < pos)) && al_bool((pos <= tail(fr))));
  })())) {
    return true;
  } else {
    return xaAirRaInFlagPreP(pos, tail(flagRanges));
  }
}

/** Checks via linear scan whether a post-instruction move at `pos` lies strictly inside any live condition-flag range. */
function xaAirRaInFlagPostP(pos, flagRanges) {
  if ((flagRanges === null)) {
    return null;
  } else if (al_truthy((() => {
    const fr = head(flagRanges);
    return (al_bool((head(fr) < pos)) && al_bool((pos < tail(fr))));
  })())) {
    return true;
  } else {
    return xaAirRaInFlagPostP(pos, tail(flagRanges));
  }
}

/** Advances a sorted flag-range cursor past ranges that ended strictly before `pos` for amortized-O(1) queries. */
function xaAirRaAdvanceFr(pos, frs) {
  if ((pairp(frs) && (tail(head(frs)) < pos))) {
    return xaAirRaAdvanceFr(pos, tail(frs));
  } else {
    return frs;
  }
}

/** Fast sorted-cursor flag-liveness test (`fstart < pos <= fend`) for pre-instruction moves. */
function xaAirRaInFlagPreSortedP(pos, frs) {
  if ((frs === null)) {
    return null;
  } else {
    const fr = head(frs);
    if ((head(fr) >= pos)) {
      return null;
    } else if ((pos <= tail(fr))) {
      return true;
    } else {
      return xaAirRaInFlagPreSortedP(pos, tail(frs));
    }
  }
}

/** Fast sorted-cursor flag-liveness test (`fstart < pos < fend`) for post-instruction moves. */
function xaAirRaInFlagPostSortedP(pos, frs) {
  if ((frs === null)) {
    return null;
  } else {
    const fr = head(frs);
    if ((head(fr) >= pos)) {
      return null;
    } else if ((pos < tail(fr))) {
      return true;
    } else {
      return xaAirRaInFlagPostSortedP(pos, tail(frs));
    }
  }
}

/**
 * Build compact clobber structure: (vec target call-sp-vec explicit-clob-map)
 * Calls and default safepoints (safepoints without explicit clobbers) share one sorted vector
 * for all scratch+fp regs instead of duplicating & sorting 24+ times per function.
 */
function xaAirRaClobAddRegs(regs, pos, cmap) {
  if ((regs === null)) {
    return cmap;
  } else {
    const r = head(regs);
    const cur = (cmap.get(r) ?? null);
    return xaAirRaClobAddRegs(tail(regs), pos, mapPut(cmap, r, cons(pos, cur)));
  }
}

/** Records instruction-specific clobber lists and tracks which positions supplied explicit clobbers. */
function xaAirRaClobAddExplicit(clobList, tgtAll, allPtr, allPos, cmap, posM) {
  if ((clobList === null)) {
    return [cmap, posM, reverse(allPos)];
  } else {
    const it = head(clobList);
    const pos = head(it);
    const regs = tail(it);
    if (((!(allPtr === null)) && al_eq(regs, allPtr))) {
      return xaAirRaClobAddExplicit(tail(clobList), tgtAll, allPtr, cons(pos, allPos), cmap, mapPut(posM, pos, true));
    } else if (al_equal(regs, tgtAll)) {
      return xaAirRaClobAddExplicit(tail(clobList), tgtAll, regs, cons(pos, allPos), cmap, mapPut(posM, pos, true));
    } else {
      return xaAirRaClobAddExplicit(tail(clobList), tgtAll, allPtr, allPos, xaAirRaClobAddRegs(regs, pos, cmap), mapPut(posM, pos, true));
    }
  }
}

/** Applies default caller-saved clobbers at safepoints that did not declare an explicit clobber list. */
function xaAirRaClobFilterSps(sps, explicitPosM, acc) {
  if ((sps === null)) {
    return reverse(acc);
  } else {
    const p = head(sps);
    if (explicitPosM.has(p)) {
      return xaAirRaClobFilterSps(tail(sps), explicitPosM, acc);
    } else {
      return xaAirRaClobFilterSps(tail(sps), explicitPosM, cons(p, acc));
    }
  }
}

/** Checks whether an integer list is already strictly ascending after `prev`. */
function xaAirRaStrictAscLoop(xs, prev) {
  if ((xs === null)) {
    return true;
  } else if ((head(xs) <= prev)) {
    return null;
  } else {
    return xaAirRaStrictAscLoop(tail(xs), head(xs));
  }
}

/** Normalizes an integer list into a strictly ascending sorted set, returning it unchanged when already canonical. */
function xaAirRaEnsureIset(xs) {
  if ((xs === null)) {
    return null;
  } else if ((tail(xs) === null)) {
    return xs;
  } else if (al_truthy(xaAirRaStrictAscLoop(tail(xs), head(xs)))) {
    return xs;
  } else {
    return xaAirRaIsetFromList(xs);
  }
}

/** Sorts, deduplicates, and converts each register's clobber positions into a binary-searchable vector. */
function xaAirRaClobFinalizeRegs(regs, cmap, out) {
  if ((regs === null)) {
    return out;
  } else {
    const r = head(regs);
    const h = (cmap.get(r) ?? null);
    if ((h === null)) {
      return xaAirRaClobFinalizeRegs(tail(regs), cmap, out);
    } else {
      const sorted = xaAirRaIsetFromList(h);
      return xaAirRaClobFinalizeRegs(tail(regs), cmap, mapPut(out, r, xaAirListToVec(sorted)));
    }
  }
}

/** Builds the per-physical-register sorted clobber position table from calls, safepoints, and explicit clobbers. */
function xaAirRaBuildClobMap(target, safepoints, calls, clobList) {
  const hasExp = al_bool((!(clobList === null)));
  const tgtAll = xaAirRaTgtAllCaller(target);
  const er = (
    al_truthy(hasExp)
      ? xaAirRaClobAddExplicit(clobList, tgtAll, null, null, new Map(), new Map())
      : [new Map(), new Map(), null]
  );
  const expRaw = nth(0n, er);
  const expPosM = nth(1n, er);
  const allPos = nth(2n, er);
  const defSps = (al_truthy(hasExp) ? xaAirRaClobFilterSps(safepoints, expPosM, null) : safepoints);
  const csp0 = xaAirRaIsetUnion(xaAirRaEnsureIset(calls), xaAirRaEnsureIset(defSps));
  const cspList = ((allPos === null) ? csp0 : xaAirRaIsetUnion(csp0, xaAirRaEnsureIset(allPos)));
  const cspVec = ((cspList === null) ? null : xaAirListToVec(cspList));
  const expOut = (
    (al_len(expRaw) === 0n)
      ? new Map()
      : xaAirRaClobFinalizeRegs(mapKeys(expRaw), expRaw, new Map())
  );
  return [target, cspVec, expOut];
}

/**
 * Groups soft fixed-operand uses `(reg pos . vid)` (latest first) into `reg -> ((pos . vid) ...)` lists in ascending
 * position order.
 */
function xaAirRaSoftGroup(evs, m) {
  if ((evs === null)) {
    return m;
  } else {
    const ev = head(evs);
    const r = head(ev);
    return xaAirRaSoftGroup(tail(evs), mapPut(m, r, cons(tail(ev), (m.get(r) ?? null))));
  }
}

/**
 * Extends a clobber structure with the soft fixed-operand map built from the interval walk's soft uses `soft-l`
 * (element 3; unchanged when there is none).
 */
function xaAirRaClobMapWithSoft(clobMap, softL) {
  if ((softL === null)) {
    return clobMap;
  } else {
    return [
      al_vec_ref(clobMap, 0n),
      al_vec_ref(clobMap, 1n),
      al_vec_ref(clobMap, 2n),
      xaAirRaSoftGroup(softL, new Map())
    ];
  }
}

/** Tests via binary search whether physical register `preg` is clobbered strictly inside live interval `(s, e)`. */
function xaAirRaRegClobberedP(preg, s, e, clobMap) {
  if ((s < 0n)) {
    return null;
  } else {
    const tgt = al_vec_ref(clobMap, 0n);
    const cspV = al_vec_ref(clobMap, 1n);
    const expM = al_vec_ref(clobMap, 2n);
    if (((!(cspV === null)) &&
      (al_truthy(xaAirRaTgtIsScratchP(tgt, preg)) || al_truthy(xaAirRaTgtIsFpP(tgt, preg))) &&
      al_truthy(xaAirRaVecAnyBetweenP(cspV, s, e)))) {
      return true;
    } else if ((al_len(expM) === 0n)) {
      return null;
    } else {
      const v = (expM.get(preg) ?? null);
      if ((v === null)) {
        return null;
      } else {
        return xaAirRaVecAnyBetweenP(v, s, e);
      }
    }
  }
}

/**
 * Walks crossed positions `ps`: a call or default safepoint (in `csp-v`) clobbers every scratch/FP register (`all-p`),
 * an explicit clobber list only the registers indexed in `ev`.
 */
function xaAirRaRegClobberedAtLoop(ps, allP, cspV, ev) {
  if ((ps === null)) {
    return null;
  } else if ((al_truthy(allP) && al_truthy(xaAirRaVecHasP(cspV, head(ps))))) {
    return true;
  } else if (((!(ev === null)) && al_truthy(xaAirRaVecHasP(ev, head(ps))))) {
    return true;
  } else {
    return xaAirRaRegClobberedAtLoop(tail(ps), allP, cspV, ev);
  }
}

/** True when physical register `preg` is clobbered at any of the positions in `ps`. */
function xaAirRaRegClobberedAtP(preg, ps, clobMap) {
  if ((ps === null)) {
    return null;
  } else {
    const tgt = al_vec_ref(clobMap, 0n);
    const cspV = al_vec_ref(clobMap, 1n);
    const expM = al_vec_ref(clobMap, 2n);
    const allP = (
      (!(cspV === null))
        ? al_or(xaAirRaTgtIsScratchP(tgt, preg), () => xaAirRaTgtIsFpP(tgt, preg))
        : null
    );
    return xaAirRaRegClobberedAtLoop(ps, allP, cspV, ((al_len(expM) === 0n) ? null : (expM.get(preg) ?? null)));
  }
}

/**
 * True when `preg` is clobbered by an instruction interval `iv` is live across: its hole-aware crossed positions when
 * known, else any clobber strictly inside its linear span.
 */
function xaAirRaIvClobberedP(preg, iv, clobMap) {
  const xp = xaAirRaIvXp(iv);
  if (al_eq(xp, sym("span"))) {
    return xaAirRaRegClobberedP(preg, al_vec_ref(iv, 2n), al_vec_ref(iv, 3n), clobMap);
  } else {
    return xaAirRaRegClobberedAtP(preg, xp, clobMap);
  }
}

/** True when two ascending closed range lists `((lo . hi) ...)` share a position. */
function xaAirRaRangesMeetP(a, b) {
  if (((a === null) || (b === null))) {
    return null;
  } else if ((tail(head(a)) < head(head(b)))) {
    return xaAirRaRangesMeetP(tail(a), b);
  } else if ((tail(head(b)) < head(head(a)))) {
    return xaAirRaRangesMeetP(a, tail(b));
  } else {
    return true;
  }
}

/** True when ascending range list `a` intersects single closed range `[lo, hi]`. */
function xaAirRaRangesMeet1P(a, lo, hi) {
  if ((a === null)) {
    return null;
  } else if ((tail(head(a)) < lo)) {
    return xaAirRaRangesMeet1P(tail(a), lo, hi);
  } else if ((head(head(a)) <= hi)) {
    return true;
  } else {
    return null;
  }
}

/** Fast-path occupancy fit check for a single closed range `[lo, hi]`. */
function xaAirRaLxFits1P(occ, lo, hi) {
  if ((occ === null)) {
    return true;
  } else {
    const e0 = head(occ);
    const oend = head(e0);
    if ((oend < lo)) {
      return xaAirRaLxFits1P(tail(occ), lo, hi);
    } else {
      const ors = head(tail(e0));
      if ((tail(ors) === null)) {
        if ((head(head(ors)) <= hi)) {
          return null;
        } else {
          return xaAirRaLxFits1P(tail(occ), lo, hi);
        }
      } else if (al_truthy(xaAirRaRangesMeet1P(ors, lo, hi))) {
        return null;
      } else {
        return xaAirRaLxFits1P(tail(occ), lo, hi);
      }
    }
  }
}

/** True when no unexpired occupant in `occ` has a live range meeting the ranges `rs` of an interval starting at `s`. */
function xaAirRaLxFitsP(occ, rs, s) {
  if ((occ === null)) {
    return true;
  } else if ((pairp(rs) && (tail(rs) === null))) {
    return xaAirRaLxFits1P(occ, head(head(rs)), tail(head(rs)));
  } else if (((head(head(occ)) >= s) && al_truthy(xaAirRaRangesMeetP(head(tail(head(occ))), rs)))) {
    return null;
  } else {
    return xaAirRaLxFitsP(tail(occ), rs, s);
  }
}

/** True when every unexpired occupant of `occ` whose ranges meet `rs` belongs to copy class `cls` (it holds the same bits). */
function xaAirRaLxFitsClassP(occ, rs, s, cls) {
  if ((occ === null)) {
    return true;
  } else if (((head(head(occ)) >= s) &&
    (!(xaAirRaIvClass(tail(tail(head(occ)))) === cls)) &&
    al_truthy(xaAirRaRangesMeetP(head(tail(head(occ))), rs)))) {
    return null;
  } else {
    return xaAirRaLxFitsClassP(tail(occ), rs, s, cls);
  }
}

/**
 * True when pure copy `iv` may take its source's register (occupancy `occ`): it crosses no call, safepoint, or cold
 * safepoint (explicit arithmetic clobbers are excluded by `cm` at the caller) and conflicts only with its copy class.
 */
function xaAirRaLxCopyFitsP(occ, iv, rs, s) {
  const r = xaAirRaIvCroot(iv);
  return (
    (!(r === null))
      ? (
        (al_vec_ref(iv, 4n) === null)
          ? ((!(al_eq(xaAirRaIvXp(iv), sym("csp")))) ? xaAirRaLxFitsClassP(occ, rs, s, r) : null)
          : null
      )
      : null
  );
}

/** Unexpired occupants (span end at or after `s`) of an occupancy list (reversed). */
function xaAirRaOccLive(occ, s, acc) {
  if ((occ === null)) {
    return acc;
  } else if ((head(head(occ)) < s)) {
    return xaAirRaOccLive(tail(occ), s, acc);
  } else if (((acc === null) && (tail(occ) === null))) {
    return occ;
  } else {
    return xaAirRaOccLive(tail(occ), s, cons(head(occ), acc));
  }
}

/**
 * Returns nil for no conflict, the only conflicting occupancy record, or 'many. Eviction can never
 * take a second conflicting occupant, so stop there instead of materializing and traversing a list.
 */
// local
function xaAirRaLxConflict(occ, rs, s, first) {
  if ((occ === null)) {
    return first;
  } else if (((head(head(occ)) >= s) && al_truthy(xaAirRaRangesMeetP(head(tail(head(occ))), rs)))) {
    if ((first === null)) {
      return xaAirRaLxConflict(tail(occ), rs, s, head(occ));
    } else {
      return sym("many");
    }
  } else {
    return xaAirRaLxConflict(tail(occ), rs, s, first);
  }
}

/** Occupancy list without the entry `ent` (identity), reversed. */
function xaAirRaOccDrop(occ, ent, acc) {
  if ((occ === null)) {
    return acc;
  } else if (al_eq(head(occ), ent)) {
    return xaAirRaOccDrop(tail(occ), ent, acc);
  } else {
    return xaAirRaOccDrop(tail(occ), ent, cons(head(occ), acc));
  }
}

/** True when an ascending `(pos . vid)` list holds a position strictly inside a range of `rs` that belongs to another vreg. */
function xaAirRaSoftHitP(ps, vid, rs) {
  if (((ps === null) || (rs === null))) {
    return null;
  } else if ((tail(head(rs)) <= head(head(ps)))) {
    return xaAirRaSoftHitP(ps, vid, tail(rs));
  } else if ((head(head(rs)) >= head(head(ps)))) {
    return xaAirRaSoftHitP(tail(ps), vid, rs);
  } else if ((tail(head(ps)) === vid)) {
    return xaAirRaSoftHitP(tail(ps), vid, rs);
  } else {
    return true;
  }
}

/**
 * First register of index list `cands` that interval `vid` (ranges `rs`, start `s`, clobber mask `cm`) fits in and is
 * unclobbered at, skipping soft fixed-operand clobbers (a variable shift count in rcx: the backend saves and restores
 * that register around the instruction) when `softv` (index -> ascending `(pos . vid)` list) is given; -1 if none.
 */
function xaAirRaLxFreePass(cands, active, rs, s, cm, softv, vid) {
  if ((cands === null)) {
    return -1n;
  } else {
    const i = head(cands);
    if ((((cm & al_wrap((1n << (i & 63n)))) === 0n) &&
      al_truthy((() => {
        const occ = al_vec_ref(active, i);
        return ((occ === null) ? true : xaAirRaLxFitsP(occ, rs, s));
      })()) &&
      ((softv === null) ||
        al_truthy((() => {
          const ps = al_vec_ref(softv, i);
          return (al_bool((ps === null)) || al_bool((!(al_truthy(xaAirRaSoftHitP(ps, vid, rs))))));
        })())))) {
      return i;
    } else {
      return xaAirRaLxFreePass(tail(cands), active, rs, s, cm, softv, vid);
    }
  }
}

/** Free candidate register index for an interval, preferring one without soft fixed-operand clobbers; -1 if none. */
function xaAirRaLxPickFree(cands, active, rs, s, cm, softv, vid) {
  if ((softv === null)) {
    return xaAirRaLxFreePass(cands, active, rs, s, cm, null, vid);
  } else {
    const i = xaAirRaLxFreePass(cands, active, rs, s, cm, softv, vid);
    if ((i < 0n)) {
      return xaAirRaLxFreePass(cands, active, rs, s, cm, null, vid);
    } else {
      return i;
    }
  }
}

/**
 * Lazy-deletion expiration for a hole-aware spill bank `#(act free nx end-m occ-m arid-m)`: moves slots whose
 * current `end-m` ended strictly before `s` to `free` (marking `end-m = -2` and clearing `occ-m`/`arid-m`).
 */
// local
/** @param {bigint} nx @param {bigint} s */
function xaAirRaSbExpire(act, free, nx, endM, occM, aridM, s) {
  if (((act === null) || (xaAirRaHeapMinKey(act) >= s))) {
    return [act, free, nx, endM, occM, aridM];
  } else {
    const k = xaAirRaHeapMinKey(act);
    const slot = xaAirRaHeapMinVal(act);
    const act1 = xaAirRaHeapPop(act);
    const cur = (endM.get(slot) ?? null);
    if ((numberp(cur) && (cur === k))) {
      return xaAirRaSbExpire(act1, xaAirRaHeapPush(free, slot, slot), nx, mapPut(endM, slot, -2n), mapDel(occM, slot), mapDel(aridM, slot), s);
    } else {
      return xaAirRaSbExpire(act1, free, nx, endM, occM, aridM, s);
    }
  }
}

/** Pops the lowest-index still-free (`end-m == -2`) slot from `free`, skipping entries already taken by coalescing. */
// local
function xaAirRaSbPopFree(free, endM) {
  if ((free === null)) {
    return cons(-1n, null);
  } else {
    const slot = xaAirRaHeapMinVal(free);
    const f1 = xaAirRaHeapPop(free);
    if (al_equal((endM.get(slot) ?? null), -2n)) {
      return cons(slot, f1);
    } else {
      return xaAirRaSbPopFree(f1, endM);
    }
  }
}

/** Commits spilled interval `iv` (ranges `rs`, `[s, e]`, arena-born `arid-p`) into `slot` of bank `bk`; returns `(slot . bk1)`. */
// local
/** @param {bigint} slot @param {bigint} s @param {bigint} e */
function xaAirRaSbCommit(bk, slot, iv, rs, s, e, aridP) {
  const act = al_vec_ref(bk, 0n);
  const free = al_vec_ref(bk, 1n);
  const nx = al_vec_ref(bk, 2n);
  const endM = al_vec_ref(bk, 3n);
  const occM = al_vec_ref(bk, 4n);
  const aridM = al_vec_ref(bk, 5n);
  const oe0 = (endM.get(slot) ?? null);
  const oe = (numberp(oe0) ? oe0 : -2n);
  const ne = (((oe === -2n) || (e > oe)) ? e : oe);
  const act1 = (((oe === -2n) || (ne > oe)) ? xaAirRaHeapPush(act, ne, slot) : act);
  const occ0 = (((oe === -2n) || (s < 0n)) ? null : xaAirRaOccLive((occM.get(slot) ?? null), s, null));
  const occ1 = ((s < 0n) ? occM : mapPut(occM, slot, cons(cons(e, cons(rs, iv)), occ0)));
  return cons(
    slot,
    [
      act1,
      free,
      ((slot >= nx) ? al_wrap((slot + 1n)) : nx),
      mapPut(endM, slot, ne),
      occ1,
      (al_truthy(aridP) ? mapPut(aridM, slot, true) : aridM)
    ]
  );
}

/** Finds an already-assigned same-bank spill slot among edge-copy partners `ps` whose ranges do not meet `rs`, or -1. */
// local
/** @param {bigint} s @returns {bigint} */
function xaAirRaSbPartner(ps, locs, gcP, rs, s, endM, occM, aridM) {
  if ((ps === null)) {
    return -1n;
  } else {
    const pl = (locs.get(head(ps)) ?? null);
    const same = (al_truthy(gcP) ? xaAirRaGcSlotP(pl) : xaAirRaRawSlotP(pl));
    const slot = (al_truthy(same) ? nth(1n, pl) : -1n);
    const oe = ((slot >= 0n) ? (endM.get(slot) ?? null) : null);
    const ok = (
      (slot >= 0n)
        ? (
          al_equal(oe, -2n)
            ? true
            : (
              al_truthy(gcP)
                ? ((!aridM.has(slot)) ? xaAirRaLxFitsP((occM.get(slot) ?? null), rs, s) : null)
                : null
            )
        )
        : null
    );
    if (al_truthy(ok)) {
      return slot;
    } else {
      return xaAirRaSbPartner(tail(ps), locs, gcP, rs, s, endM, occM, aridM);
    }
  }
}

/** Scans active GC slots `[i, lim)` for a dead-interval lifetime-hole fit (disjoint ranges), or -1. */
// local
/** @param {bigint} i @param {bigint} lim @param {bigint} s @returns {bigint} */
function xaAirRaSbHole(i, lim, gcP, rs, s, occM, aridM) {
  if (((!al_truthy(gcP)) || (i >= lim))) {
    return -1n;
  } else if (((!aridM.has(i)) && al_truthy(xaAirRaLxFitsP((occM.get(i) ?? null), rs, s)))) {
    return i;
  } else {
    return xaAirRaSbHole(al_wrap((i + 1n)), lim, gcP, rs, s, occM, aridM);
  }
}

/** Allocates a same-bank spill slot: optional partner coalescing, expired-slot reuse, optional bounded hole reuse, or fresh. */
// local
/** @param {bigint} s @param {bigint} e */
function xaAirRaSbAlloc(bk, iv, rs, s, e, gcP, locs, holeOk) {
  const aridP = (
    al_truthy(gcP)
      ? (al_bool((al_len(iv) > 8n)) && al_bool((!(al_vec_ref(iv, 8n) === null))))
      : null
  );
  const bk1 = xaAirRaSbExpire(al_vec_ref(bk, 0n), al_vec_ref(bk, 1n), al_vec_ref(bk, 2n), al_vec_ref(bk, 3n), al_vec_ref(bk, 4n), al_vec_ref(bk, 5n), s);
  const nx = al_vec_ref(bk1, 2n);
  const endM = al_vec_ref(bk1, 3n);
  const occM = al_vec_ref(bk1, 4n);
  const aridM = al_vec_ref(bk1, 5n);
  const p0 = (
    ((!al_truthy(holeOk)) || (s < 0n) || al_truthy(aridP))
      ? -1n
      : xaAirRaSbPartner(xaAirRaIvEin(iv), locs, gcP, rs, s, endM, occM, aridM)
  );
  const ps = (
    ((!al_truthy(holeOk)) || (p0 >= 0n) || (s < 0n) || al_truthy(aridP))
      ? p0
      : xaAirRaSbPartner(xaAirRaIvEout(iv), locs, gcP, rs, s, endM, occM, aridM)
  );
  if ((ps >= 0n)) {
    return xaAirRaSbCommit(bk1, ps, iv, rs, s, e, aridP);
  } else {
    const pf = xaAirRaSbPopFree(al_vec_ref(bk1, 1n), endM);
    const fs = head(pf);
    const bk2 = [al_vec_ref(bk1, 0n), tail(pf), nx, endM, occM, aridM];
    if ((fs >= 0n)) {
      return xaAirRaSbCommit(bk2, fs, iv, rs, s, e, aridP);
    } else {
      const hs = (
        ((!al_truthy(holeOk)) || (s < 0n) || al_truthy(aridP) || (nx <= 0n))
          ? -1n
          : xaAirRaSbHole(0n, xaAirRaMin2(nx, 32n), gcP, rs, s, occM, aridM)
      );
      return xaAirRaSbCommit(bk2, ((hs >= 0n) ? hs : nx), iv, rs, s, e, aridP);
    }
  }
}

/**
 * Copy-class spill-bank key `(cls . bank)` for non-SIMD spilled intervals that may safely share one stack slot
 * (unconditionally skips intervals crossing any safepoint or `'csp` to satisfy `xa-air-ra-chk-coloc` in both GC
 * and `nogc` functions, and separates `'gc`/`'raw` banks when `allow-gc-p` is set).
 */
// local
function xaAirRaSpillCcKey(iv, allowGcP) {
  const rk = xaAirRaRepKind(al_vec_ref(iv, 1n));
  if ((al_eq(rk, sym("simd")) || (al_len(iv) < 6n))) {
    return null;
  } else if ((al_truthy(al_vec_ref(iv, 4n)) || al_eq(xaAirRaIvXp(iv), sym("csp")))) {
    return null;
  } else {
    return cons(xaAirRaIvClass(iv), ((al_truthy(allowGcP) && al_eq(rk, sym("val"))) ? sym("gc") : sym("raw")));
  }
}

/**
 * Precompute `(max-end . multi-p)` per `(cls . bank)` so multi-member copy classes reserve their full `[s, e_cls]`
 * span while single-member intervals keep their exact hole-aware live ranges for dead-interval slot reuse.
 */
// local
function xaAirRaSpillCcEnds(ivs, allowGcP, acc) {
  if ((ivs === null)) {
    return acc;
  } else {
    const iv = head(ivs);
    const k = xaAirRaSpillCcKey(iv, allowGcP);
    const e = al_vec_ref(iv, 3n);
    const cur = ((k === null) ? null : (acc.get(k) ?? null));
    return xaAirRaSpillCcEnds(tail(ivs), allowGcP, ((k === null) ? acc : ((cur === null) ? mapPut(acc, k, cons(e, null)) : mapPut(acc, k, cons(((e > head(cur)) ? e : head(cur)), true)))));
  }
}

/** Pack spill homes by strictly separated GC/raw banks with optional partner/hole reuse, expired reuse, and copy-class sharing. */
function xaAirRaPackSpillSlots(ivs, allowGcP, locs, gbk, rbk, sizes, cends, cslots, holeOk) {
  if ((ivs === null)) {
    return [locs, al_vec_ref(gbk, 2n), al_vec_ref(rbk, 2n), sizes];
  } else {
    const iv = head(ivs);
    const vid = al_vec_ref(iv, 0n);
    const rk = xaAirRaRepKind(al_vec_ref(iv, 1n));
    const s = al_vec_ref(iv, 2n);
    const ck0 = xaAirRaSpillCcKey(iv, allowGcP);
    const ce = ((ck0 === null) ? null : (cends.get(ck0) ?? null));
    const ck = ((pairp(ce) && al_truthy(tail(ce))) ? ck0 : null);
    const hit = ((ck === null) ? null : (cslots.get(ck) ?? null));
    if ((!(hit === null))) {
      return xaAirRaPackSpillSlots(tail(ivs), allowGcP, mapPut(locs, vid, hit), gbk, rbk, sizes, cends, cslots, holeOk);
    } else {
      const e0 = al_vec_ref(iv, 3n);
      const e = ((ck === null) ? e0 : head(ce));
      const rs = ((ck === null) ? xaAirRaIvRanges(iv) : [cons(s, e)]);
      if ((al_truthy(allowGcP) && al_eq(rk, sym("val")))) {
        const a = xaAirRaSbAlloc(gbk, iv, rs, s, e, true, locs, holeOk);
        const loc = [sym("gc-slot"), head(a)];
        return xaAirRaPackSpillSlots(tail(ivs), allowGcP, mapPut(locs, vid, loc), tail(a), rbk, sizes, cends, ((ck === null) ? cslots : mapPut(cslots, ck, loc)), holeOk);
      } else {
        const a = xaAirRaSbAlloc(rbk, iv, rs, s, e, null, locs, holeOk);
        const slot = head(a);
        const loc = [sym("raw-slot"), slot];
        return xaAirRaPackSpillSlots(tail(ivs), allowGcP, mapPut(locs, vid, loc), gbk, tail(a), (al_eq(rk, sym("simd")) ? mapPut(sizes, slot, 16n) : sizes), cends, ((ck === null) ? cslots : mapPut(cslots, ck, loc)), holeOk);
      }
    }
  }
}

/** Build the final spill map with optional hole/partner reuse (`hole-ok = nil` on AArch64 to preserve `[A-CSP]` anchor proofs). */
function xaAirRaLxSpillHomesOpt(st, allowGcP, holeOk) {
  const spills = al_vec_ref(st, 2n);
  const locs = al_vec_ref(st, 0n);
  if ((spills === null)) {
    return [locs, 0n, 0n, new Map()];
  } else {
    const sorted = xaAirRaSort(spills, sym("iv-start"));
    const cends = xaAirRaSpillCcEnds(sorted, allowGcP, new Map());
    const ebk = [null, null, 0n, new Map(), new Map(), new Map()];
    return xaAirRaPackSpillSlots(sorted, allowGcP, locs, ebk, ebk, new Map(), cends, new Map(), holeOk);
  }
}

/** Build the final spill map with hole/partner reuse enabled (default x86-64/Wasm32 and selftests). */
function xaAirRaLxSpillHomes(st, allowGcP) {
  return xaAirRaLxSpillHomesOpt(st, allowGcP, true);
}

/** Unit selftest for hole-aware GC spill reuse, GC/raw isolation, copy-class hull guard, cold eviction, and bucket verifier. */
function xaAirRaSpillReuseSelftest() {
  const h0 = [
    0n,
    "val",
    0n,
    50n,
    null,
    null,
    null,
    null,
    null,
    null,
    null,
    null,
    null,
    null,
    [cons(0n, 10n), cons(40n, 50n)],
    null
  ];
  const h1 = [
    1n,
    "val",
    15n,
    30n,
    null,
    null,
    null,
    null,
    null,
    null,
    null,
    null,
    null,
    null,
    [cons(15n, 30n)],
    null
  ];
  const h2 = [
    2n,
    "i64",
    15n,
    30n,
    null,
    null,
    null,
    null,
    null,
    null,
    null,
    null,
    null,
    null,
    [cons(15n, 30n)],
    null
  ];
  const r1 = xaAirRaLxSpillHomes([new Map(), null, [h0, h1, h2], null, 0n], true);
  const c1 = [
    1n,
    "val",
    20n,
    30n,
    null,
    null,
    null,
    null,
    null,
    null,
    null,
    null,
    null,
    null,
    [cons(20n, 30n)],
    0n
  ];
  const c2 = [
    2n,
    "val",
    15n,
    35n,
    null,
    null,
    null,
    null,
    null,
    null,
    null,
    null,
    null,
    null,
    [cons(15n, 35n)],
    null
  ];
  const r2 = xaAirRaLxSpillHomes([new Map(), null, [h0, c1, c2], null, 0n], true);
  const wm90 = mapPut(new Map(), 0n, 90n);
  const wm100 = mapPut(new Map(), 0n, 100n);
  const eSh = cons(29n, cons([cons(10n, 29n)], [0n, "i64", 10n, 29n, null]));
  const eLg = cons(209n, cons([cons(10n, 209n)], [0n, "i64", 10n, 209n, null]));
  const ePtr = cons(29n, cons([cons(10n, 29n)], [0n, "ptr", 10n, 29n, null]));
  const dSh = xaAirRaEvictOneW(eSh, 10n, 500n, 200n, 1000n, 200n, wm90);
  const dLg = xaAirRaEvictOneW(eLg, 10n, 500n, 200n, 1000n, 200n, wm90);
  const dNo = xaAirRaEvictOneW(eSh, 10n, 500n, 200n, 1000n, 200n, wm100);
  const dPt = xaAirRaEvictOneW(ePtr, 10n, 500n, 200n, 1000n, 200n, wm90);
  const ov = [
    3n,
    "i64",
    35n,
    45n,
    null,
    null,
    null,
    null,
    null,
    null,
    null,
    null,
    null,
    null,
    [cons(35n, 45n)],
    null
  ];
  const tc = [
    4n,
    "i64",
    50n,
    60n,
    null,
    null,
    null,
    null,
    null,
    null,
    null,
    null,
    null,
    null,
    [cons(50n, 60n)],
    null
  ];
  return [
    (
      al_bool((al_vec_ref(r1, 1n) === 1n)) &&
      (
        al_bool((al_vec_ref(r1, 2n) === 1n)) &&
        (
          al_equal(((al_vec_ref(r1, 0n)).get(0n) ?? null), [sym("gc-slot"), 0n]) &&
          (
            al_equal(((al_vec_ref(r1, 0n)).get(1n) ?? null), [sym("gc-slot"), 0n]) &&
            al_equal(((al_vec_ref(r1, 0n)).get(2n) ?? null), [sym("raw-slot"), 0n])
          )
        )
      )
    ),
    (
      al_bool((al_vec_ref(r2, 1n) === 2n)) &&
      (
        al_bool((al_vec_ref(r2, 2n) === 0n)) &&
        (
          al_equal(((al_vec_ref(r2, 0n)).get(0n) ?? null), [sym("gc-slot"), 0n]) &&
          (
            al_equal(((al_vec_ref(r2, 0n)).get(1n) ?? null), [sym("gc-slot"), 0n]) &&
            al_equal(((al_vec_ref(r2, 0n)).get(2n) ?? null), [sym("gc-slot"), 1n])
          )
        )
      )
    ),
    (
      al_bool((dLg > 0n)) &&
      (
        al_bool((dSh > dLg)) &&
        (
          al_bool((dNo === -1n)) &&
          (
            al_bool((dPt === -1n)) &&
            (
              al_bool((xaAirRaChkBucketSorted([h0, h1], null, [sym("raw-slot"), 0n], new Map(), null, null) === null)) &&
              (
                pairp(xaAirRaChkBucketSorted([h0, ov], null, [sym("raw-slot"), 0n], new Map(), null, null)) &&
                (
                  pairp(xaAirRaChkBucketSorted([h0, tc], null, [sym("raw-slot"), 0n], new Map(), null, null)) &&
                  al_bool((xaAirRaChkBucketSorted(
                    [h0, tc],
                    null,
                    [sym("raw-slot"), 0n],
                    mapPut(new Map(), cons(4n, 0n), true),
                    null,
                    null
                  ) === null))
                )
              )
            )
          )
        )
      )
    )
  ];
}

/** Adds `delta` to `vid`'s accumulated spill weight in `wm`. */
function xaAirRaWAdd(vid, delta, wm) {
  const cur = (wm.get(vid) ?? null);
  return mapPut(wm, vid, ((cur === null) ? delta : al_wrap((cur + delta))));
}

/** Adds `delta` spill weight for every operand vreg in `opnds`. */
function xaAirRaWOpnds(opnds, delta, wm) {
  if ((opnds === null)) {
    return wm;
  } else {
    return xaAirRaWOpnds(tail(opnds), delta, xaAirRaWAdd(al_vec_ref(head(opnds), 1n), delta, wm));
  }
}

/** Adds `delta` spill weight for every vreg ID in `vids`. */
function xaAirRaWVids(vids, delta, wm) {
  if ((vids === null)) {
    return wm;
  } else {
    return xaAirRaWVids(tail(vids), delta, xaAirRaWAdd(head(vids), delta, wm));
  }
}

/**
 * Adds `delta` spill weight for source and destination vregs of edge-copy pairs; a self-copy (a loop-invariant value
 * passed back unchanged) emits no move and adds nothing.
 */
function xaAirRaWEcPairs(pairs, delta, wm) {
  if ((pairs === null)) {
    return wm;
  } else {
    const p = head(pairs);
    return xaAirRaWEcPairs(tail(pairs), delta, ((head(p) === tail(p)) ? wm : xaAirRaWAdd(head(p), delta, xaAirRaWAdd(tail(p), delta, wm))));
  }
}

/** Adds `delta` spill weight across all outgoing edge copies of a block. */
function xaAirRaWEcs(ecs, delta, wm) {
  if ((ecs === null)) {
    return wm;
  } else {
    return xaAirRaWEcs(tail(ecs), delta, xaAirRaWEcPairs(nth(1n, head(ecs)), delta, wm));
  }
}

/** Accumulates per-vreg spill weights across one block's MIR instructions. */
function xaAirRaWInsts(minsts, i, n, bw, wm) {
  if ((i >= n)) {
    return wm;
  } else {
    const mi = al_vec_ref(minsts, i);
    const __th_1 = wm;
    const __th_2 = xaAirRaWOpnds(al_vec_ref(mi, 1n), bw, __th_1);
    const __th_3 = xaAirRaWOpnds(al_vec_ref(mi, 2n), bw, __th_2);
    return xaAirRaWInsts(minsts, al_wrap((i + 1n)), n, bw, __th_3);
  }
}

/**
 * Spill weight of one operand of block `bid` (natural-loop depths `dv`, nil without loops): 1 in a cold block, else
 * 10^(min(d, 4) + 1) at depth d, so a reload or store inside a loop costs ten times one outside it.
 */
function xaAirRaWBlkBw(blk, bid, dv) {
  if (al_truthy(al_vec_ref(blk, 2n))) {
    return 1n;
  } else {
    const d = ((dv === null) ? 0n : al_vec_ref(dv, bid));
    if ((d <= 0n)) {
      return 10n;
    } else if ((d === 1n)) {
      return 100n;
    } else if ((d === 2n)) {
      return 1000n;
    } else if ((d === 3n)) {
      return 10000n;
    } else {
      return 100000n;
    }
  }
}

/**
 * Accumulates loop-depth-weighted spill costs for all vregs across `order`: every operand, block parameter (its
 * incoming move) and edge-copy end costs its block's weight.
 */
function xaAirRaWBlks(ord, blks, dv, wm) {
  if ((ord === null)) {
    return wm;
  } else {
    const bid = head(ord);
    const blk = al_vec_ref(blks, bid);
    const bw = xaAirRaWBlkBw(blk, bid, dv);
    const minsts = al_vec_ref(blk, 4n);
    const __th_1 = wm;
    const __th_2 = xaAirRaWVids(al_vec_ref(blk, 3n), ((bw >= 100n) ? al_wrap((bw * 4n)) : bw), __th_1);
    const __th_3 = xaAirRaWInsts(minsts, 0n, al_len(minsts), bw, __th_2);
    const __th_4 = xaAirRaWEcs(al_vec_ref(blk, 6n), bw, __th_3);
    return xaAirRaWBlks(tail(ord), blks, dv, __th_4);
  }
}

/** Dense twin of xa-air-ra-w-add on a unique vid-indexed weight vector, updated in place. */
// local
/** @param {bigint[]} wm @unique wm: !i64-vec, -> !i64-vec @returns {bigint[]} */
function xaAirRaWvAdd(vid, delta, wm) {
  if ((numberp(vid) && (vid >= 0n) && (vid < al_len(wm)))) {
    return i64VecSet(wm, vid, al_wrap((al_vec_ref(wm, vid) + delta)));
  } else {
    return wm;
  }
}

/** Dense twin of xa-air-ra-w-opnds (operand vids read in place, each added as xa-air-ra-wv-add does). */
// local
/** @param {bigint[]} wm @unique wm: !i64-vec, -> !i64-vec @returns {bigint[]} */
function xaAirRaWvOpnds(opnds, delta, wm) {
  if ((opnds === null)) {
    return wm;
  } else {
    const vid = al_vec_ref(head(opnds), 1n);
    return xaAirRaWvOpnds(tail(opnds), delta, (
      (numberp(vid) && (vid >= 0n) && (vid < al_len(wm)))
        ? i64VecSet(wm, vid, al_wrap((al_vec_ref(wm, vid) + delta)))
        : wm
    ));
  }
}

/** Dense twin of xa-air-ra-w-vids. */
// local
/** @param {bigint[]} wm @unique wm: !i64-vec, -> !i64-vec @returns {bigint[]} */
function xaAirRaWvVids(vids, delta, wm) {
  if ((vids === null)) {
    return wm;
  } else {
    return xaAirRaWvVids(tail(vids), delta, xaAirRaWvAdd(head(vids), delta, wm));
  }
}

/** Dense twin of xa-air-ra-w-ec-pairs (self-copies add nothing). */
// local
/** @param {bigint[]} wm @unique wm: !i64-vec, -> !i64-vec @returns {bigint[]} */
function xaAirRaWvEcPairs(pairs, delta, wm) {
  if ((pairs === null)) {
    return wm;
  } else {
    const p = head(pairs);
    return xaAirRaWvEcPairs(tail(pairs), delta, ((head(p) === tail(p)) ? wm : xaAirRaWvAdd(head(p), delta, xaAirRaWvAdd(tail(p), delta, wm))));
  }
}

/** Dense twin of xa-air-ra-w-ecs. */
// local
/** @param {bigint[]} wm @unique wm: !i64-vec, -> !i64-vec @returns {bigint[]} */
function xaAirRaWvEcs(ecs, delta, wm) {
  if ((ecs === null)) {
    return wm;
  } else {
    return xaAirRaWvEcs(tail(ecs), delta, xaAirRaWvEcPairs(nth(1n, head(ecs)), delta, wm));
  }
}

/** Dense twin of xa-air-ra-w-insts (uses and defs of each MIR instruction). */
// local
/** @param {bigint[]} wm @unique wm: !i64-vec, -> !i64-vec @returns {bigint[]} */
function xaAirRaWvInsts(minsts, i, n, bw, wm) {
  if ((i >= n)) {
    return wm;
  } else {
    const mi = al_vec_ref(minsts, i);
    return xaAirRaWvInsts(minsts, al_wrap((i + 1n)), n, bw, xaAirRaWvOpnds(al_vec_ref(mi, 2n), bw, xaAirRaWvOpnds(al_vec_ref(mi, 1n), bw, wm)));
  }
}

/** Dense twin of xa-air-ra-w-blks: the same sums (accumulation order is irrelevant) without a map update per operand. */
/** @param {bigint[]} wm @unique wm: !i64-vec, -> !i64-vec @returns {bigint[]} */
function xaAirRaWvBlks(ord, blks, dv, wm) {
  if ((ord === null)) {
    return wm;
  } else {
    const bid = head(ord);
    const blk = al_vec_ref(blks, bid);
    const bw = xaAirRaWBlkBw(blk, bid, dv);
    const minsts = al_vec_ref(blk, 4n);
    return xaAirRaWvBlks(tail(ord), blks, dv, xaAirRaWvEcs(al_vec_ref(blk, 6n), bw, xaAirRaWvInsts(minsts, 0n, al_len(minsts), bw, xaAirRaWvVids(al_vec_ref(blk, 3n), ((bw >= 100n) ? al_wrap((bw * 4n)) : bw), wm))));
  }
}

/**
 * Dense weight-vector length (one past the largest vreg id), or -1 when an id is not a non-negative fixnum or the ids
 * are too sparse to index densely (the map-based weights then apply).
 */
function xaAirRaWDenseLen(vregs, i, n, hi) {
  if ((i >= n)) {
    if ((hi > al_wrap((al_wrap((4n * n)) + 1024n)))) {
      return -1n;
    } else {
      return hi;
    }
  } else {
    const vid = al_vec_ref(al_vec_ref(vregs, i), 0n);
    if ((numberp(vid) && (vid >= 0n))) {
      return xaAirRaWDenseLen(vregs, al_wrap((i + 1n)), n, ((vid >= hi) ? al_wrap((vid + 1n)) : hi));
    } else {
      return -1n;
    }
  }
}

/** Computes per-vreg loop-depth-weighted spill costs (dense vector when vid range allows, else map). */
function xaAirRaComputeWeights(order, blks, vregs) {
  return xaAirRaComputeWeightsImpl(order, blks, vregs, null);
}

/** Target-aware spill weights (adds x86-64 cheap pure-immediate `l.add` constant decay on x86-64). */
function xaAirRaComputeWeightsTgt(order, blks, vregs, target) {
  return xaAirRaComputeWeightsImpl(order, blks, vregs, target);
}

/** Downweight 1-bit `pwf_` writability flags (`bw/8`, min 1) so cold-guard flags spill before hot arithmetic / LUTs. */
/** @param {bigint} i @param {bigint} n @param {bigint[]} wm @unique wm: !i64-vec, -> !i64-vec @returns {bigint[]} */
function xaAirRaWvDepriPwf(vregs, i, n, wm) {
  if ((i >= n)) {
    return wm;
  } else {
    const vr = al_vec_ref(vregs, i);
    const vid = al_vec_ref(vr, 0n);
    const nm = al_vec_ref(vr, 1n);
    return xaAirRaWvDepriPwf(vregs, al_wrap((i + 1n)), n, (
      (stringp(nm) &&
        (al_len(nm) >= 4n) &&
        al_truthy(stringEqAt(nm, 0n, "pwf_")) &&
        numberp(vid) &&
        (vid >= 0n) &&
        (vid < al_len(wm)))
        ? (() => {
          const cur = al_vec_ref(wm, vid);
          return i64VecSet(wm, vid, ((cur > 8n) ? (cur >> 3n) : ((cur > 0n) ? 1n : 0n)));
        })()
        : wm
    ));
  }
}

/**
 * Reads the accumulated spill weight for `vid` from a dense weight vector or map, defaulting to 0 when no weight
 * table is active.
 */
function xaAirRaIvWeight(vid, weightM) {
  if ((weightM === null)) {
    return 0n;
  } else if (Array.isArray(weightM)) {
    if ((numberp(vid) && (vid >= 0n) && (vid < al_len(weightM)))) {
      return al_vec_ref(weightM, vid);
    } else {
      return 0n;
    }
  } else {
    const w = (weightM.get(vid) ?? null);
    if ((w === null)) {
      return 0n;
    } else {
      return w;
    }
  }
}

/** Latest end below `s` among the occupants of `occ` (the ones xa-air-ra-occ-live drops), at least `m`. */
function xaAirRaOccDroppedMax(occ, s, m) {
  if ((occ === null)) {
    return m;
  } else if ((head(head(occ)) < s)) {
    return xaAirRaOccDroppedMax(tail(occ), s, xaAirRaMax2(m, head(head(occ))));
  } else {
    return xaAirRaOccDroppedMax(tail(occ), s, m);
  }
}

/** True when no occupant left in `occ` (expired ones included) has live ranges meeting `rs`. */
function xaAirRaLxFitsAllP(occ, rs) {
  if ((occ === null)) {
    return true;
  } else if (al_truthy(xaAirRaRangesMeetP(head(tail(head(occ))), rs))) {
    return null;
  } else {
    return xaAirRaLxFitsAllP(tail(occ), rs);
  }
}

/**
 * First register of index list `cands` other than `q` that occupant `v` (ranges `vrs`, clobber mask `vcm`) fits for its
 * whole life, restricted to the registers set in `used` when `used-only` (taking no new callee-saved register); -1 if
 * none.
 */
function xaAirRaLxRelocPick(cands, q, v, vrs, vcm, active, pm, used, usedOnly) {
  if ((cands === null)) {
    return -1n;
  } else {
    const r = head(cands);
    if (((!(r === q)) &&
      ((vcm & al_wrap((1n << (r & 63n)))) === 0n) &&
      ((!al_truthy(usedOnly)) || (!((used & al_wrap((1n << (r & 63n)))) === 0n))) &&
      (al_vec_ref(pm, r) < al_vec_ref(v, 2n)) &&
      al_truthy(xaAirRaLxFitsAllP(al_vec_ref(active, r), vrs)))) {
      return r;
    } else {
      return xaAirRaLxRelocPick(tail(cands), q, v, vrs, vcm, active, pm, used, usedOnly);
    }
  }
}

/** Read-only relocation target search taking `active` and `pm` directly. */
// local
/** @param {bigint} used @returns {bigint} */
function xaAirRaLxRelocTargetU(ent, q, cx, active, pm, used) {
  const v = tail(tail(ent));
  const code = xaAirRaLxCandCode(v, al_vec_ref(cx, 3n));
  if (((code === null) || (al_vec_ref(v, 2n) < 0n))) {
    return -1n;
  } else {
    const vc = al_vec_ref(al_vec_ref(cx, 6n), code);
    const vrs = head(tail(ent));
    const vcm = (
      ((code === 1n) && (al_vec_ref(cx, 13n)).has(xaAirRaIvClass(v)))
        ? (xaAirRaLxClobMask(v, cx) | al_vec_ref(al_vec_ref(cx, 7n), 0n))
        : xaAirRaLxClobMask(v, cx)
    );
    const r = xaAirRaLxRelocPick(vc, q, v, vrs, vcm, active, pm, used, true);
    if ((r >= 0n)) {
      return r;
    } else {
      return xaAirRaLxRelocPick(vc, q, v, vrs, vcm, active, pm, used, null);
    }
  }
}

/** Read-only relocation search returning `(list q ent r)` or nil (no mutation of `active` or `loc-map`). */
// local
/** @param {bigint} used */
function xaAirRaLxRelocFind(iv, rs, s, cm, cands, cx, active, pm, used) {
  if ((cands === null)) {
    return null;
  } else {
    const q = head(cands);
    const ent = (
      ((cm & al_wrap((1n << (q & 63n)))) === 0n)
        ? xaAirRaLxConflict(al_vec_ref(active, q), rs, s, null)
        : null
    );
    const r = (pairp(ent) ? xaAirRaLxRelocTargetU(ent, q, cx, active, pm, used) : -1n);
    if ((r >= 0n)) {
      return [q, ent, r];
    } else {
      return xaAirRaLxRelocFind(iv, rs, s, cm, tail(cands), cx, active, pm, used);
    }
  }
}

/**
 * Spill-density eviction heuristic: among unclobbered candidate registers whose conflicting occupants are worth
 * evicting, picks the lowest occupant density (farthest end on ties), or -1 when none qualifies. Uses a zero-alloc
 * fast path for lone conflicts (xa-air-ra-evict-one-w) and falls back to multi-occupant eviction (xa-air-ra-evict-many)
 * when lifetime holes stack multiple cheap occupants in one register.
 */
function xaAirRaLxFindEvict(cands, active, rs, s, cm, hotEnd, ivLen, ivD, ivW, weightM, best, bestW, bestEnd) {
  if ((cands === null)) {
    return best;
  } else {
    const i = head(cands);
    const ent = (
      ((cm & al_wrap((1n << (i & 63n)))) === 0n)
        ? xaAirRaLxConflict(al_vec_ref(active, i), rs, s, null)
        : null
    );
    const ow = (pairp(ent) ? xaAirRaEvictOneW(ent, s, hotEnd, ivLen, ivD, ivW, weightM) : -1n);
    if (((ow >= 0n) && ((best < 0n) || (ow < bestW) || ((ow === bestW) && (head(ent) > bestEnd))))) {
      return xaAirRaLxFindEvict(tail(cands), active, rs, s, cm, hotEnd, ivLen, ivD, ivW, weightM, i, ow, head(ent));
    } else {
      return xaAirRaLxFindEvictRest(
        ent,
        i,
        cands,
        active,
        rs,
        s,
        cm,
        hotEnd,
        ivLen,
        ivD,
        ivW,
        weightM,
        best,
        bestW,
        bestEnd
      );
    }
  }
}

/** Representation of vreg vid (vregs are indexed by their dense IDs), or nil when the vector disagrees. */
function xaAirRaVidRep(vregs, vid) {
  if ((numberp(vid) && (vid >= 0n) && (vid < al_len(vregs)))) {
    const vr = al_vec_ref(vregs, vid);
    if ((al_vec_ref(vr, 0n) === vid)) {
      return al_vec_ref(vr, 2n);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Maps entry-block parameter vregs to their incoming registers: GPR-class params take the target's integer
 * argument registers in order, FP/SIMD params the FP registers the function's layout `lay` assigns (the backends'
 * entry ABI split). A parameter whose representation is unknown stops the mapping (no guesses past it).
 */
function xaAirRaParamPrefs(params, vregs, target, lay, gidx, fidx, m) {
  if ((params === null)) {
    return m;
  } else {
    const vid = head(params);
    const rep = xaAirRaVidRep(vregs, vid);
    if ((rep === null)) {
      return m;
    } else {
      const rk = xaAirRaRepKind(rep);
      const fpP = (al_eq(rk, sym("fp")) || al_eq(rk, sym("simd")));
      const args = xaAirRaTgtArgs(target);
      const reg = (al_truthy(fpP) ? (al_truthy(xaAirIntFpArgRegP(lay, fidx)) ? nth(fidx, xaAirRaTgtFp(target)) : null) : ((gidx < xaListLen(args)) ? nth(gidx, args) : null));
      return xaAirRaParamPrefs(tail(params), vregs, target, lay, (al_truthy(fpP) ? gidx : al_wrap((gidx + 1n))), (al_truthy(fpP) ? al_wrap((fidx + 1n)) : fidx), ((reg === null) ? m : mapPut(m, vid, reg)));
    }
  }
}

/**
 * Stores a soft register preference in slot 10 of the intervals in pref-m, copying only the list prefix
 * up to the last annotated interval (left counts the preferences still to place).
 */
function xaAirRaAddPrefs(ivs, prefM, left, acc) {
  if (((ivs === null) || (left <= 0n))) {
    return xaRevPrepend(acc, ivs);
  } else {
    const iv = head(ivs);
    const p = (prefM.get(al_vec_ref(iv, 0n)) ?? null);
    if ((p === null)) {
      return xaAirRaAddPrefs(tail(ivs), prefM, left, cons(iv, acc));
    } else {
      return xaAirRaAddPrefs(tail(ivs), prefM, al_wrap((left - 1n)), cons(mapPut(iv, 10n, p), acc));
    }
  }
}

/** Attaches entry-parameter preferences so parameters stay in their incoming registers when those are free. */
function xaAirRaPreferEntryParams(ivs, mfn, target) {
  const blks = al_vec_ref(mfn, 3n);
  const params = ((al_len(blks) > 0n) ? al_vec_ref(al_vec_ref(blks, 0n), 3n) : null);
  const prefM = (
    (params === null)
      ? null
      : xaAirRaParamPrefs(params, al_vec_ref(mfn, 2n), target, xaAirIntFnLayout(mfn, target), 0n, 0n, new Map())
  );
  if (((prefM === null) || (al_len(prefM) === 0n))) {
    return ivs;
  } else {
    return xaAirRaAddPrefs(ivs, prefM, al_len(prefM), null);
  }
}

/**
 * Linear-scan context `(vec target clob-map allow-gc-p allow-raw-root-p names idx-map pools pool-masks csp-v pos-mask
 * caller-mask softv rp raw-copied)`: the register numbering of `target`, the clobber structure's call/default-safepoint
 * vector, its explicit clobbers as position -> register mask (nil when none, or when `masks-p`: every record carries its
 * clobber mask), its soft fixed-operand uses by register index (nil when none), the scratch-pressure prefix counts
 * `rp` (xa-air-ra-raw-pressure, nil when the scratch registers never run short inside a loop) and the copy classes of
 * `ivs` with a raw member (xa-air-ra-lx-raw-copied).
 */
function xaAirRaLxContext(target, clobMap, allowGcP, allowRawRootP, masksP, rp, ivs) {
  const names = xaAirRaTgtRegNames(target);
  const idxM = xaAirRaTgtRegIdxMap(target);
  const expM = al_vec_ref(clobMap, 2n);
  const softM = ((al_len(clobMap) > 3n) ? al_vec_ref(clobMap, 3n) : null);
  return [
    target,
    clobMap,
    allowGcP,
    allowRawRootP,
    names,
    idxM,
    xaAirRaTgtIdxPoolsVec(target),
    xaAirRaTgtPoolMaskVec(target),
    al_vec_ref(clobMap, 1n),
    (
      (al_truthy(masksP) || (al_len(expM) === 0n))
        ? null
        : xaAirRaLxPosMasks(mapKeys(expM), expM, idxM, new Map())
    ),
    xaAirRaTgtCallerMask(target),
    (
      ((softM === null) || (al_len(softM) === 0n))
        ? null
        : xaAirRaLxSoftVec(0n, al_len(names), names, softM, null)
    ),
    rp,
    (al_truthy(allowRawRootP) ? new Map() : xaAirRaLxRawCopied(ivs, new Map()))
  ];
}

/**
 * Copy classes of the intervals `ivs` with a raw-integer member (`l.val.bits` of a `val`), as a set of class roots: such
 * a member shares its class's register only while the class stays out of the root registers, which raws never use.
 */
function xaAirRaLxRawCopied(ivs, m) {
  if ((ivs === null)) {
    return m;
  } else {
    const iv = head(ivs);
    const r = xaAirRaIvCroot(iv);
    return xaAirRaLxRawCopied(tail(ivs), (
      ((!(r === null)) && al_eq(xaAirRaRepKind(al_vec_ref(iv, 1n)), sym("raw-int")))
        ? mapPut(m, r, true)
        : m
    ));
  }
}

/**
 * Adds the register bit of every numbered register in `regs` at each of its explicit clobber positions (`exp-m`:
 * register -> ascending position vector) to the position -> register mask map `m`.
 */
function xaAirRaLxPosMasks(regs, expM, idxM, m) {
  if ((regs === null)) {
    return m;
  } else {
    const i = (idxM.get(head(regs)) ?? null);
    return xaAirRaLxPosMasks(tail(regs), expM, idxM, (
      (i === null)
        ? m
        : xaAirRaLxPosMasksV((expM.get(head(regs)) ?? null), 0n, al_wrap((1n << (i & 63n))), m)
    ));
  }
}

/** Adds register bit `bit` at every position of vector `v` from index `k`. */
function xaAirRaLxPosMasksV(v, k, bit, m) {
  if ((k >= al_len(v))) {
    return m;
  } else {
    const p = al_vec_ref(v, k);
    const c = (m.get(p) ?? null);
    return xaAirRaLxPosMasksV(v, al_wrap((k + 1n)), bit, mapPut(m, p, ((c === null) ? bit : (c | bit))));
  }
}

/** Vector of the soft fixed-operand `(pos . vid)` lists by register index (registers `names[i..n)`). */
function xaAirRaLxSoftVec(i, n, names, softM, acc) {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    return xaAirRaLxSoftVec(al_wrap((i + 1n)), n, names, softM, cons((softM.get(al_vec_ref(names, i)) ?? null), acc));
  }
}

/**
 * Fixnum mask of the registers clobbered where `iv` is live across an instruction: its hole-aware crossed positions
 * against the calls and default safepoints (every caller-saved register) and the explicit per-position clobbers; a
 * span-only record (xp = `span`) falls back to the per-register span test.
 */
function xaAirRaLxClobMask(iv, cx) {
  const xp = xaAirRaIvXp(iv);
  if ((al_len(iv) > 16n)) {
    return al_vec_ref(iv, 16n);
  } else if ((xp === null)) {
    return 0n;
  } else if (al_eq(xp, sym("span"))) {
    return xaAirRaLxSpanMask(iv, al_vec_ref(cx, 1n), al_vec_ref(cx, 4n), 0n, 0n);
  } else {
    return xaAirRaLxXpMask(xp, al_vec_ref(cx, 8n), al_vec_ref(cx, 9n), al_vec_ref(cx, 10n), 0n);
  }
}

/**
 * Clobber mask over ascending crossed positions `xp` (`csp-v`: call/default-safepoint positions clobbering the caller
 * mask `caller`; `pos-mask`: explicit clobbers by position, or nil).
 */
function xaAirRaLxXpMask(xp, cspV, posMask, caller, acc) {
  if ((xp === null)) {
    return acc;
  } else {
    const p = head(xp);
    const a1 = (al_truthy(xaAirRaVecHasP(cspV, p)) ? (acc | caller) : acc);
    const pm = ((posMask === null) ? null : (posMask.get(p) ?? null));
    return xaAirRaLxXpMask(tail(xp), cspV, posMask, caller, ((pm === null) ? a1 : (a1 | pm)));
  }
}

/** Span-only clobber mask: bit i is set when xa-air-ra-reg-clobbered-p holds for register `names[i]` over the span. */
function xaAirRaLxSpanMask(iv, clobMap, names, i, acc) {
  if ((i >= al_len(names))) {
    return acc;
  } else {
    return xaAirRaLxSpanMask(iv, clobMap, names, al_wrap((i + 1n)), (
      al_truthy(xaAirRaRegClobberedP(al_vec_ref(names, i), al_vec_ref(iv, 2n), al_vec_ref(iv, 3n), clobMap))
        ? (acc | al_wrap((1n << (i & 63n))))
        : acc
    ));
  }
}

/**
 * Candidate pool number of an interval (nil: spill), indexing the target's pool vectors: 0 val crossing, 1 val, 2/3
 * raw crossing (without/with the root registers), 4/5 raw (without/with the root registers), 6 fp crossing, 7 fp,
 * 8 simd (pool 9, pool 1 with the root registers first, serves a `val` under scratch pressure, xa-air-ra-ls-step);
 * must-spill intervals and SIMD values crossing a call or safepoint get none. Raw values crossing a call or
 * safepoint never use scratch or fp; `allow-raw-root-p` (no safepoints, no staging) unlocks the root registers.
 */
function xaAirRaLxCandCode(iv, allowRawRootP) {
  if (al_truthy(al_vec_ref(iv, 9n))) {
    return null;
  } else {
    const rk = xaAirRaRepKind(al_vec_ref(iv, 1n));
    const protectedP = al_or(al_vec_ref(iv, 4n), () => al_vec_ref(iv, 5n));
    if (al_eq(rk, sym("val"))) {
      if (al_truthy(protectedP)) {
        return 0n;
      } else {
        return 1n;
      }
    } else if (al_eq(rk, sym("raw-int"))) {
      if (al_truthy(protectedP)) {
        if (al_truthy(allowRawRootP)) {
          return 3n;
        } else {
          return 2n;
        }
      } else if (al_truthy(allowRawRootP)) {
        return 5n;
      } else {
        return 4n;
      }
    } else if (al_eq(rk, sym("fp"))) {
      if (al_truthy(protectedP)) {
        return 6n;
      } else {
        return 7n;
      }
    } else if (al_eq(rk, sym("simd"))) {
      if (al_truthy(protectedP)) {
        return null;
      } else {
        return 8n;
      }
    } else {
      return null;
    }
  }
}

/** Register index of name `r` when it is a candidate (mask `cmask`), else -1. */
function xaAirRaLxCandIdx(r, idxM, cmask) {
  if ((r === null)) {
    return -1n;
  } else {
    const i = (idxM.get(r) ?? null);
    if (((!(i === null)) && (!((cmask & al_wrap((1n << (i & 63n)))) === 0n)))) {
      return i;
    } else {
      return -1n;
    }
  }
}

/**
 * Linear-scan allocation step honoring must-spill, fixed hints, tied coalescing, edge-copy partners, entry-parameter
 * preferences, free registers and density eviction, in that order. A `val` live where the integer values outnumber the
 * registers raws may use inside a loop (xa-air-ra-raw-hot-p) takes pool 9 (root registers first) and accepts only root
 * registers from its hints, leaving the caller-saved registers to the raws; any other `val` of a raw-copied class
 * (xa-air-ra-lx-raw-copied) accepts only caller-saved hints, so a root register never spreads to it along an edge copy.
 * Copies `src[i..n)` into `!vec` `dst`.
 */
// local
/** @param {bigint} i @param {bigint} n @param {readonly unknown[]} dst @unique dst: !vec, -> !vec @returns {readonly unknown[]} */
function xaAirRaCopyUvec(src, i, n, dst) {
  if ((i >= n)) {
    return dst;
  } else {
    return xaAirRaCopyUvec(src, al_wrap((i + 1n)), n, vecSet(dst, i, al_vec_ref(src, i)));
  }
}

/** Copies `src[i..n)` (`i64-vec` or `vec`) into `!i64-vec` `dst`. */
// local
/** @param {bigint} i @param {bigint} n @param {bigint[]} dst @unique dst: !i64-vec, -> !i64-vec @returns {bigint[]} */
function xaAirRaCopyUi64v(src, i, n, dst) {
  if ((i >= n)) {
    return dst;
  } else {
    return xaAirRaCopyUi64v(src, al_wrap((i + 1n)), n, i64VecSet(dst, i, (Array.isArray(src) ? al_vec_ref(src, i) : al_vec_ref(src, i))));
  }
}

function xaAirRaLsStep(iv, cx, st) {
  const p0 = al_vec_ref(st, 5n);
  const pn = (Array.isArray(p0) ? al_len(p0) : al_len(p0));
  return xaAirRaLsLoopU([iv], cx, al_vec_ref(st, 0n), al_vec_ref(st, 1n), al_vec_ref(st, 2n), al_vec_ref(st, 3n), al_vec_ref(st, 4n), (Array.isArray(p0) ? p0 : xaAirRaCopyUi64v(p0, 0n, pn, new Array(al_idx(pn)).fill(-1n))));
}

/** Adds 1 at the start and -1 past the end of each range of `rs` to the difference vector `dv` (ends past it dropped). */
// local
/** @param {bigint[]} dv @unique dv: !i64-vec, -> !i64-vec @returns {bigint[]} */
function xaAirRaRpDiffRs(rs, dv) {
  if ((rs === null)) {
    return dv;
  } else {
    const lo = head(head(rs));
    const hi1 = al_wrap((tail(head(rs)) + 1n));
    const n = al_len(dv);
    const d1 = (((lo >= 0n) && (lo < n)) ? i64VecSet(dv, lo, al_wrap((al_vec_ref(dv, lo) + 1n))) : dv); // !unique
    return xaAirRaRpDiffRs(tail(rs), (((hi1 >= 0n) && (hi1 < n)) ? i64VecSet(d1, hi1, al_wrap((al_vec_ref(d1, hi1) - 1n))) : d1));
  }
}

/**
 * True when interval `iv` competes for the scratch and rawsave registers: referenced, not must-spill, not a pure copy
 * (it shares its class root's register, xa-air-ra-lx-copy-fits-p), and a raw integer or a `val` live across no call or
 * safepoint.
 */
function xaAirRaRpScratchIvP(iv) {
  return (
    (al_vec_ref(iv, 2n) >= 0n)
      ? (
        (al_vec_ref(iv, 9n) === null)
          ? (
            (xaAirRaIvCroot(iv) === null)
              ? (() => {
                const rk = xaAirRaRepKind(al_vec_ref(iv, 1n));
                return (
                  al_eq(rk, sym("raw-int")) ||
                  (
                    al_eq(rk, sym("val")) &&
                    (al_bool((al_vec_ref(iv, 4n) === null)) && al_bool((al_vec_ref(iv, 5n) === null)))
                  )
                );
              })()
              : null
          )
          : null
      )
      : null
  );
}

/** Difference vector of the live ranges of the intervals of `ivs` competing for the scratch registers. */
// local
/** @param {bigint[]} dv @unique dv: !i64-vec, -> !i64-vec @returns {bigint[]} */
function xaAirRaRpDiff(ivs, dv) {
  if ((ivs === null)) {
    return dv;
  } else {
    const iv = head(ivs);
    return xaAirRaRpDiff(tail(ivs), (al_truthy(xaAirRaRpScratchIvP(iv)) ? xaAirRaRpDiffRs(xaAirRaIvRanges(iv), dv) : dv));
  }
}

/** Adds 1 at `lo` and -1 at `hi` of the difference vector `lm` (positions past it dropped). */
// local
/** @param {bigint} lo @param {bigint} hi @param {bigint[]} lm @unique lm: !i64-vec, -> !i64-vec @returns {bigint[]} */
function xaAirRaRpMark(lo, hi, lm) {
  const n = al_len(lm);
  const l1 = (((lo >= 0n) && (lo < n)) ? i64VecSet(lm, lo, al_wrap((al_vec_ref(lm, lo) + 1n))) : lm); // !unique
  if (((hi >= 0n) && (hi < n))) {
    return i64VecSet(l1, hi, al_wrap((al_vec_ref(l1, hi) - 1n)));
  } else {
    return l1;
  }
}

/** Difference vector of the positions of the blocks of `ord` (spans `spans`) that lie inside a loop (depths `dv`). */
// local
/** @param {bigint[]} lm @unique lm: !i64-vec, -> !i64-vec @returns {bigint[]} */
function xaAirRaRpLoopMarks(ord, dv, spans, lm) {
  if ((ord === null)) {
    return lm;
  } else {
    const b = head(ord);
    const sp = (spans.get(b) ?? null);
    return xaAirRaRpLoopMarks(tail(ord), dv, spans, (((sp === null) || (al_vec_ref(dv, b) < 1n)) ? lm : xaAirRaRpMark(head(sp), tail(sp), lm)));
  }
}

/**
 * Replaces the difference vector `dv` in place by the prefix counts of the positions inside a loop (difference vector
 * `lm`) where at least `thr` competing intervals are live.
 */
// local
/** @param {bigint[]} dv @param {bigint} p @param {bigint} n @param {bigint} cur @param {bigint} lc @param {bigint} acc @param {bigint} thr @unique dv: !i64-vec, -> !i64-vec @returns {bigint[]} */
function xaAirRaRpPrefix(dv, lm, p, n, cur, lc, acc, thr) {
  if ((p >= n)) {
    return dv;
  } else {
    const c = al_wrap((cur + al_vec_ref(dv, p)));
    const l = al_wrap((lc + al_vec_ref(lm, p)));
    const a = (((c >= thr) && (l > 0n)) ? al_wrap((acc + 1n)) : acc);
    return xaAirRaRpPrefix(i64VecSet(dv, p, a), lm, al_wrap((p + 1n)), n, c, l, a, thr);
  }
}

/** Largest interval end of `ivs` (at least `m`). */
function xaAirRaRpMaxEnd(ivs, m) {
  if ((ivs === null)) {
    return m;
  } else {
    return xaAirRaRpMaxEnd(tail(ivs), xaAirRaMax2(m, al_vec_ref(head(ivs), 3n)));
  }
}

/**
 * Scratch-pressure prefix counts of the intervals `ivs` (`pre[p]`: the positions up to p, inside a loop of the blocks
 * `ord` with depths `dv` and spans `spans`, where the competing intervals fill the `thr` registers raws may use), or nil
 * when no position does, `thr` is not positive or the function is empty.
 */
function xaAirRaRawPressure(ivs, thr, ord, dv, spans) {
  const maxp = xaAirRaRpMaxEnd(ivs, -1n);
  if (((thr <= 0n) || (maxp < 0n))) {
    return null;
  } else {
    const n = al_wrap((maxp + 1n));
    const lm = xaAirRaRpLoopMarks(ord, dv, spans, new Array(al_idx(n)).fill(0n));
    const pre = xaAirRaRpPrefix(xaAirRaRpDiff(ivs, new Array(al_idx(n)).fill(0n)), lm, 0n, n, 0n, 0n, 0n, thr);
    if ((al_vec_ref(pre, maxp) === 0n)) {
      return null;
    } else {
      return pre;
    }
  }
}

/** True when one of the ascending ranges `rs` holds a scratch-pressure position of the prefix counts `pre`. */
function xaAirRaRawHotP(pre, rs) {
  if ((rs === null)) {
    return null;
  } else if (al_truthy((() => {
    const n = al_len(pre);
    const lo = head(head(rs));
    const hi = xaAirRaMin2(tail(head(rs)), al_wrap((n - 1n)));
    return (
      al_bool((lo >= 0n)) &&
      (
        al_bool((lo <= hi)) &&
        al_bool((al_wrap((al_vec_ref(pre, hi) - ((lo > 0n) ? al_vec_ref(pre, al_wrap((lo - 1n))) : 0n))) > 0n))
      )
    );
  })())) {
    return true;
  } else {
    return xaAirRaRawHotP(pre, tail(rs));
  }
}

/**
 * Scratch-pressure prefix counts for the linear scan of `ivs` on `target` (blocks `blks` laid out in `order` with spans
 * `spans`): only where raws may not use the root registers (`allow-raw-root-p` nil), with the threshold the size of the
 * raw candidate pool (scratch and rawsave), and only inside loops: outside one, a root register's save and restore
 * cost more than the spill it avoids, and occupant relocation still finds a root register where one pays off.
 */
function xaAirRaLxRawPressure(ivs, target, allowRawRootP, order, blks, spans) {
  if ((al_truthy(allowRawRootP) || (spans === null))) {
    return null;
  } else {
    const dv = xaAirRaLoopDepths(order, blks);
    if ((dv === null)) {
      return null;
    } else {
      return xaAirRaRawPressure(ivs, xaListLen(al_vec_ref(xaAirRaTgtIdxPoolsVec(target), 4n)), order, dv, spans);
    }
  }
}

/** Binds `iv` to register index `i` (name `nm`) in `loc-map` and updates `active` and `pm`, then resumes `ls-loop-u`. */
// local
/** @param {bigint} i @param {bigint} used */
function xaAirRaLxAssignU(iv, rs, i, nm, restIvs, cx, locMap, active, spills, wst, used, pm) {
  const s = al_vec_ref(iv, 2n);
  const occ = al_vec_ref(active, i);
  const dm = ((s < 0n) ? -1n : xaAirRaOccDroppedMax(occ, s, -1n));
  return xaAirRaLsLoopU(restIvs, cx, mapPut(locMap, al_vec_ref(iv, 0n), nm), (
    (s < 0n)
      ? active
      : vecSet(active, i, cons(cons(al_vec_ref(iv, 3n), cons(rs, iv)), xaAirRaOccLive(occ, s, null)))
  ), spills, wst, (used | al_wrap((1n << (i & 63n)))), ((dm > al_vec_ref(pm, i)) ? i64VecSet(pm, i, dm) : pm));
}

/** Relocates occupant `ent` from `q` to `r`, then assigns `iv` to `q` and resumes `ls-loop-u`. */
// local
/** @param {bigint} q @param {bigint} r @param {bigint} used */
function xaAirRaLxMoveU(iv, rs, q, ent, r, restIvs, cx, locMap, active, spills, wst, used, pm) {
  const v = tail(tail(ent));
  const names = al_vec_ref(cx, 4n);
  const a1 = vecSet(active, q, xaAirRaOccDrop(al_vec_ref(active, q), ent, null));
  const a2 = vecSet(a1, r, cons(ent, al_vec_ref(a1, r)));
  return xaAirRaLxAssignU(iv, rs, q, al_vec_ref(names, q), restIvs, cx, mapPut(locMap, al_vec_ref(v, 0n), al_vec_ref(names, r)), a2, spills, wst, (used | al_wrap((1n << (r & 63n)))), pm);
}

/** Evicts all conflicting occupants of `ev` (or spills `iv`), then resumes `ls-loop-u`. */
// local
/** @param {bigint} ev @param {bigint} used */
function xaAirRaLxEvictU(iv, rs, ev, restIvs, cx, locMap, active, spills, wst, used, pm) {
  if ((ev < 0n)) {
    return xaAirRaLsLoopU(restIvs, cx, locMap, active, cons(iv, spills), wst, used, pm);
  } else {
    const s = al_vec_ref(iv, 2n);
    const occ = al_vec_ref(active, ev);
    const confs = xaAirRaLxConflicts(occ, rs, s, null);
    const nm = al_vec_ref(al_vec_ref(cx, 4n), ev);
    if ((confs === null)) {
      return xaAirRaLxAssignU(iv, rs, ev, nm, restIvs, cx, locMap, active, spills, wst, used, pm);
    } else {
      const dr = xaAirRaLxEvictDrop(confs, locMap, occ, spills);
      return xaAirRaLxAssignU(iv, rs, ev, nm, restIvs, cx, al_vec_ref(dr, 0n), vecSet(active, ev, al_vec_ref(dr, 1n)), al_vec_ref(dr, 2n), wst, used, pm);
    }
  }
}

/** Unboxed linear-scan step: honors fixed hints (with zero-save relocation), ties, edge-copy partners, free regs, relocation, and eviction. */
// local
/** @param {bigint} s @param {bigint} used */
function xaAirRaLxStepLiveU(iv, s, cands, cmask, restIvs, cx, locMap, active, spills, wst, used, pm) {
  const rs = xaAirRaIvRanges(iv);
  const cm = xaAirRaLxClobMask(iv, cx);
  const names = al_vec_ref(cx, 4n);
  const fi = xaAirRaLxCandIdx(al_vec_ref(iv, 6n), al_vec_ref(cx, 5n), cmask);
  if ((!((fi >= 0n) && ((cm & al_wrap((1n << (fi & 63n)))) === 0n)))) {
    return xaAirRaLxStepHintsU(iv, s, rs, cm, cands, cmask, restIvs, cx, locMap, active, spills, wst, used, pm);
  } else if (al_truthy(xaAirRaLxFitsP(al_vec_ref(active, fi), rs, s))) {
    return xaAirRaLxAssignU(iv, rs, fi, al_vec_ref(names, fi), restIvs, cx, locMap, active, spills, wst, used, pm);
  } else {
    const frl = xaAirRaLxRelocFixed(fi, rs, s, cx, active, pm, used);
    if ((!(frl === null))) {
      return xaAirRaLxMoveU(iv, rs, nth(0n, frl), nth(1n, frl), nth(2n, frl), restIvs, cx, locMap, active, spills, wst, used, pm);
    } else {
      const alt = xaAirRaLxPickFreeCsU(cands, active, rs, s, cm, cx, used, al_vec_ref(iv, 0n));
      const rl = ((alt >= 0n) ? null : xaAirRaLxRelocFind(iv, rs, s, cm, cands, cx, active, pm, used));
      if ((alt >= 0n)) {
        return xaAirRaLxAssignU(iv, rs, alt, al_vec_ref(names, alt), restIvs, cx, locMap, active, spills, wst, used, pm);
      } else if ((!(rl === null))) {
        return xaAirRaLxMoveU(iv, rs, nth(0n, rl), nth(1n, rl), nth(2n, rl), restIvs, cx, locMap, active, spills, wst, used, pm);
      } else {
        const wm = (
          vecp(wst)
            ? xaAirRaComputeWeightsTgt(al_vec_ref(wst, 1n), al_vec_ref(wst, 2n), ((al_len(wst) > 3n) ? al_vec_ref(wst, 3n) : null), al_vec_ref(cx, 0n))
            : wst
        );
        const ivW = xaAirRaIvWeight(al_vec_ref(iv, 0n), wm);
        const he = ((al_len(cx) > 18n) ? al_vec_ref(cx, 18n) : -1n);
        const ivLen = xaAirRaRangesLenHot(rs, s, he);
        const ivD = xaAirRaDensityLen(ivW, ivLen);
        const fconf = xaAirRaLxConflict(al_vec_ref(active, fi), rs, s, null);
        const fok = (pairp(fconf) ? al_bool((xaAirRaEvictOneW(fconf, s, he, ivLen, ivD, ivW, wm) >= 0n)) : (al_eq(fconf, sym("many")) ? al_bool((!(xaAirRaEvictMany(al_vec_ref(active, fi), rs, s, he, ivD, ivW, wm) === null))) : null));
        const ev = (
          al_truthy(fok)
            ? fi
            : xaAirRaLxFindEvict(cands, active, rs, s, cm, he, ivLen, ivD, ivW, wm, -1n, 0n, -1n)
        );
        return xaAirRaLxEvictU(iv, rs, ev, restIvs, cx, locMap, active, spills, wm, used, pm);
      }
    }
  }
}

/** Unboxed hint tiers: priority partner, primary vs commutative tie (preferring a matching partner), then fallback. */
// local
/** @param {bigint} s @param {bigint} used */
function xaAirRaLxStepHintsU(iv, s, rs, cm, cands, cmask, restIvs, cx, locMap, active, spills, wst, used, pm) {
  const names = al_vec_ref(cx, 4n);
  const idxM = al_vec_ref(cx, 5n);
  const pf = xaAirRaLxPartnerPre(iv, cmask, active, rs, s, cm, locMap, idxM, cx);
  if ((pf >= 0n)) {
    return xaAirRaLxAssignU(iv, rs, pf, al_vec_ref(names, pf), restIvs, cx, locMap, active, spills, wst, used, pm);
  } else {
    const tied = al_vec_ref(iv, 7n);
    const tloc = ((tied === null) ? null : (locMap.get(tied) ?? null));
    const ti = (stringp(tloc) ? xaAirRaLxCandIdx(tloc, idxM, cmask) : -1n);
    const tiOk = (
      (ti >= 0n)
        ? (
          ((cm & al_wrap((1n << (ti & 63n)))) === 0n)
            ? (() => {
              const tocc = al_vec_ref(active, ti);
              return al_or(xaAirRaLxFitsP(tocc, rs, s), () => xaAirRaLxCopyFitsP(tocc, iv, rs, s));
            })()
            : null
        )
        : null
    );
    const t2 = xaAirRaIvTied2(iv);
    const t2loc = ((t2 === null) ? null : (locMap.get(t2) ?? null));
    const t2i = (stringp(t2loc) ? xaAirRaLxCandIdx(t2loc, idxM, cmask) : -1n);
    const t2Ok = (
      (t2i >= 0n)
        ? (
          (!(t2i === ti))
            ? (
              ((cm & al_wrap((1n << (t2i & 63n)))) === 0n)
                ? (() => {
                  const t2occ = al_vec_ref(active, t2i);
                  return al_or(xaAirRaLxFitsP(t2occ, rs, s), () => xaAirRaLxCopyFitsP(t2occ, iv, rs, s));
                })()
                : null
            )
            : null
        )
        : null
    );
    if ((al_truthy(tiOk) && al_truthy(t2Ok))) {
      const hasLink = (
        al_bool((!(xaAirRaIvEin(iv) === null))) ||
        (
          al_bool((!(xaAirRaIvEout(iv) === null))) ||
          (
            al_bool((al_len(cx) > 16n)) &&
            al_bool((!(((al_vec_ref(cx, 16n)).get(al_vec_ref(iv, 0n)) ?? null) === null)))
          )
        )
      );
      const pp0 = (al_truthy(hasLink) ? xaAirRaLxPartnerW(iv, cmask, active, rs, s, cm, locMap, idxM, cx) : -1n);
      const pp = (
        ((!al_truthy(hasLink)) || (pp0 >= 0n))
          ? pp0
          : xaAirRaLxChainPartner(iv, cmask, active, rs, s, cm, locMap, idxM, cx)
      );
      const pick = ((pp === t2i) ? t2i : ti);
      return xaAirRaLxAssignU(iv, rs, pick, al_vec_ref(names, pick), restIvs, cx, locMap, active, spills, wst, used, pm);
    } else if (al_truthy(tiOk)) {
      return xaAirRaLxAssignU(iv, rs, ti, al_vec_ref(names, ti), restIvs, cx, locMap, active, spills, wst, used, pm);
    } else if (al_truthy(t2Ok)) {
      return xaAirRaLxAssignU(iv, rs, t2i, al_vec_ref(names, t2i), restIvs, cx, locMap, active, spills, wst, used, pm);
    } else {
      return xaAirRaLxStepRestU(iv, s, rs, cm, cands, cmask, restIvs, cx, locMap, active, spills, wst, used, pm);
    }
  }
}

/** Unboxed fallback tiers: edge-copy partner, chain partner, entry preference, free reg, relocation, eviction. */
// local
/** @param {bigint} s @param {bigint} used */
function xaAirRaLxStepRestU(iv, s, rs, cm, cands, cmask, restIvs, cx, locMap, active, spills, wst, used, pm) {
  const names = al_vec_ref(cx, 4n);
  const idxM = al_vec_ref(cx, 5n);
  const pp = xaAirRaLxPartnerW(iv, cmask, active, rs, s, cm, locMap, idxM, cx);
  if ((pp >= 0n)) {
    return xaAirRaLxAssignU(iv, rs, pp, al_vec_ref(names, pp), restIvs, cx, locMap, active, spills, wst, used, pm);
  } else {
    const cp = xaAirRaLxChainPartner(iv, cmask, active, rs, s, cm, locMap, idxM, cx);
    const pf = ((cp >= 0n) ? cp : xaAirRaLxCandIdx(al_vec_ref(iv, 10n), idxM, cmask));
    if (((pf >= 0n) &&
      ((cm & al_wrap((1n << (pf & 63n)))) === 0n) &&
      al_truthy(xaAirRaLxFitsP(al_vec_ref(active, pf), rs, s)))) {
      return xaAirRaLxAssignU(iv, rs, pf, al_vec_ref(names, pf), restIvs, cx, locMap, active, spills, wst, used, pm);
    } else {
      const r = xaAirRaLxPickFreeCsU(cands, active, rs, s, cm, cx, used, al_vec_ref(iv, 0n));
      const rl = ((r >= 0n) ? null : xaAirRaLxRelocFind(iv, rs, s, cm, cands, cx, active, pm, used));
      if ((r >= 0n)) {
        return xaAirRaLxAssignU(iv, rs, r, al_vec_ref(names, r), restIvs, cx, locMap, active, spills, wst, used, pm);
      } else if ((!(rl === null))) {
        return xaAirRaLxMoveU(iv, rs, nth(0n, rl), nth(1n, rl), nth(2n, rl), restIvs, cx, locMap, active, spills, wst, used, pm);
      } else {
        const wm = (
          vecp(wst)
            ? xaAirRaComputeWeightsTgt(al_vec_ref(wst, 1n), al_vec_ref(wst, 2n), ((al_len(wst) > 3n) ? al_vec_ref(wst, 3n) : null), al_vec_ref(cx, 0n))
            : wst
        );
        const ivW = xaAirRaIvWeight(al_vec_ref(iv, 0n), wm);
        const he = ((al_len(cx) > 18n) ? al_vec_ref(cx, 18n) : -1n);
        const ivLen = xaAirRaRangesLenHot(rs, s, he);
        const ev = xaAirRaLxFindEvict(cands, active, rs, s, cm, he, ivLen, xaAirRaDensityLen(ivW, ivLen), ivW, wm, -1n, 0n, -1n);
        return xaAirRaLxEvictU(iv, rs, ev, restIvs, cx, locMap, active, spills, wm, used, pm);
      }
    }
  }
}

/** Unboxed linear-scan driver across `sorted-ivs` (zero per-vreg `st` boxing allocations). */
// local
/** @param {bigint} used */
function xaAirRaLsLoopU(sortedIvs, cx, locMap, active, spills, wst, used, pm) {
  if ((sortedIvs === null)) {
    return [locMap, active, spills, wst, used, pm];
  } else {
    const iv = head(sortedIvs);
    const rest = tail(sortedIvs);
    const s = al_vec_ref(iv, 2n);
    const code0 = xaAirRaLxCandCode(iv, al_vec_ref(cx, 3n));
    const rp = al_vec_ref(cx, 12n);
    const valP = (numberp(code0) && (al_bool((code0 === 1n)) && al_bool((s >= 0n))));
    const hot = (al_truthy(valP) ? ((!(rp === null)) ? xaAirRaRawHotP(rp, xaAirRaIvRanges(iv)) : null) : null);
    const code = (al_truthy(hot) ? 9n : code0);
    const cands = ((code === null) ? null : al_vec_ref(al_vec_ref(cx, 6n), code));
    const pmask = al_vec_ref(cx, 7n);
    if ((cands === null)) {
      return xaAirRaLsLoopU(rest, cx, locMap, active, cons(iv, spills), wst, used, pm);
    } else if ((s < 0n)) {
      return xaAirRaLxAssignU(iv, null, head(cands), al_vec_ref(al_vec_ref(cx, 4n), head(cands)), rest, cx, locMap, active, spills, wst, used, pm);
    } else if (al_truthy(hot)) {
      const rfree = xaAirRaLxFreePass(al_vec_ref(al_vec_ref(cx, 6n), 0n), active, xaAirRaIvRanges(iv), s, xaAirRaLxClobMask(iv, cx), null, -1n);
      const hmask = ((rfree >= 0n) ? al_vec_ref(pmask, 0n) : al_vec_ref(pmask, 1n));
      return xaAirRaLxStepLiveU(iv, s, cands, hmask, rest, cx, locMap, active, spills, wst, used, pm);
    } else if ((al_truthy(valP) && (al_vec_ref(cx, 13n)).has(xaAirRaIvClass(iv)))) {
      return xaAirRaLxStepLiveU(iv, s, cands, xaAirRaBmAndnot(al_vec_ref(pmask, 1n), al_vec_ref(pmask, 0n)), rest, cx, locMap, active, spills, wst, used, pm);
    } else {
      return xaAirRaLxStepLiveU(iv, s, cands, al_vec_ref(pmask, code), rest, cx, locMap, active, spills, wst, used, pm);
    }
  }
}

/**
 * Runs the unboxed linear-scan allocator from fresh containers for `target` and weight slot `wst`, ordering equal-start
 * partnered block params first and refilling any earlier-spilled intervals whose blocking occupant was later evicted.
 */
// local
function xaAirRaLsRun(sortedIvs, cx, target, wst) {
  const n = al_len(xaAirRaTgtRegNames(target));
  const ordIvs = xaAirRaPrioSameStart(sortedIvs, null);
  const st = xaAirRaLsLoopU(ordIvs, cx, new Map(), xaAirListToVec(xaAirRaLxNils(n, null)), null, wst, 0n, new Array(al_idx(n)).fill(-1n));
  return xaAirRaLxRefillSpills(ordIvs, cx, st);
}

/** Drives the linear-scan allocator across all intervals sorted by start position. */
function xaAirRaLsLoop(sortedIvs, cx, st) {
  if ((sortedIvs === null)) {
    return st;
  } else {
    return xaAirRaLsLoop(tail(sortedIvs), cx, xaAirRaLsStep(head(sortedIvs), cx, st));
  }
}

/** Initial linear-scan state for `target` (one empty occupancy list per numbered register) with weight slot `wst`. */
function xaAirRaLxInitSt(target, wst) {
  const n = al_len(xaAirRaTgtRegNames(target));
  return [new Map(), xaAirListToVec(xaAirRaLxNils(n, null)), null, wst, 0n, new Array(al_idx(n)).fill(-1n)];
}

/** A list of `n` nils. */
function xaAirRaLxNils(n, acc) {
  if ((n <= 0n)) {
    return acc;
  } else {
    return xaAirRaLxNils(al_wrap((n - 1n)), cons(null, acc));
  }
}

/** Collects the set of all physical registers actually assigned to at least one vreg. */
/** @param {readonly unknown[]} vregs @param {bigint} i @param {bigint} n @param {ReadonlyMap<unknown, unknown>} locMap @param {XaAirRaStrSet} usedM @returns {XaAirRaStrSet} */
function xaAirRaCollectUsedRegsMap(vregs, i, n, locMap, usedM) {
  if ((i >= n)) {
    return usedM;
  } else {
    const vid = al_vec_ref(al_vec_ref(vregs, i), 0n);
    const loc = (locMap.get(vid) ?? null);
    if (stringp(loc)) {
      return xaAirRaCollectUsedRegsMap(vregs, al_wrap((i + 1n)), n, locMap, mapPut(usedM, loc, true));
    } else {
      return xaAirRaCollectUsedRegsMap(vregs, al_wrap((i + 1n)), n, locMap, usedM);
    }
  }
}

/** Filters a target callee-saved register list down to registers used by the allocation, preserving canonical ABI order. */
/** @param {XaAirRaRegList} regs @param {XaAirRaStrSet} usedM @param {XaAirRaRegList} acc @returns {XaAirRaRegList} */
function xaAirRaFilterOrderedUsed(regs, usedM, acc) {
  if ((regs === null)) {
    return reverse(acc);
  } else {
    const r = head(regs);
    if (usedM.has(r)) {
      return xaAirRaFilterOrderedUsed(tail(regs), usedM, cons(r, acc));
    } else {
      return xaAirRaFilterOrderedUsed(tail(regs), usedM, acc);
    }
  }
}

/** Shifts spilled `(gc-slot i)` indices up by `k` to reserve low GC slots `0..k-1` for callee-saved root registers. */
/** @param {ReadonlyMap<unknown, unknown>} accM @unique accM: !map */
function xaAirRaOffsetGcLocMap(vregs, i, n, k, locMap, accM, accList) {
  if ((i >= n)) {
    return cons(accM, xaAirListToVec(reverse(accList)));
  } else {
    const vid = al_vec_ref(al_vec_ref(vregs, i), 0n);
    const loc = (locMap.get(vid) ?? null);
    const nloc = (
      ((k > 0n) && al_truthy(xaAirRaGcSlotP(loc)))
        ? [sym("gc-slot"), al_wrap((k + nth(1n, loc)))]
        : loc
    );
    return xaAirRaOffsetGcLocMap(vregs, al_wrap((i + 1n)), n, k, locMap, mapPut(accM, vid, nloc), cons(nloc, accList));
  }
}

/**
 * Post-allocation constraint-lowering pass over every minst (shared by BOTH allocate and allocate-fast!):
 * - Pre-inst: (use vid (fixed preg)) where loc != preg -> (ipos, vid, 'fixup-in, preg, loc, in-fl-pre, 'mov-noflags)
 * - Pre-inst: (use vid any/...) where loc is a slot -> (ipos, vid, 'reload, 'scratch-tmp, loc, in-fl-pre, 'mov-noflags)
 * - Pre-inst: (def dvid (tied use-idx)) where loc(dvid) != loc(uvid) -> (ipos, dvid, 'tied-copy, loc(dvid), loc(uvid), in-fl-pre, 'mov-noflags)
 * - Post-inst: (def dvid (fixed preg)) where loc != preg -> (dpos, dvid, 'fixup-out, loc, preg, in-fl-post, 'mov-noflags)
 * - Post-inst: (def dvid non-fixed) where loc is a slot -> (dpos, dvid, 'spill, loc, 'scratch-tmp, in-fl-post, 'mov-noflags)
 */
function xaAirRaLowerUses(uses, ipos, locMap, inFlPre, acc) {
  if ((uses === null)) {
    return acc;
  } else {
    const u = head(uses);
    const vid = al_vec_ref(u, 1n);
    const con = al_vec_ref(u, 2n);
    const loc = (locMap.get(vid) ?? null);
    if ((pairp(con) && al_eq(head(con), sym("fixed")))) {
      const preg = nth(1n, con);
      if (al_equal(loc, preg)) {
        return xaAirRaLowerUses(tail(uses), ipos, locMap, inFlPre, acc);
      } else {
        return xaAirRaLowerUses(tail(uses), ipos, locMap, inFlPre, cons([ipos, vid, sym("fixup-in"), preg, loc, inFlPre, sym("mov-noflags")], acc));
      }
    } else if (al_truthy(xaAirRaAnySlotP(loc))) {
      return xaAirRaLowerUses(tail(uses), ipos, locMap, inFlPre, cons([ipos, vid, sym("reload"), sym("scratch-tmp"), loc, inFlPre, sym("mov-noflags")], acc));
    } else {
      return xaAirRaLowerUses(tail(uses), ipos, locMap, inFlPre, acc);
    }
  }
}

/** Emits pre-inst `tied-copy` moves and post-inst `fixup-out`/`spill` moves for each instruction's def operands. */
function xaAirRaLowerDefs(defs, uses, ipos, locMap, frCur, inFlPre, acc) {
  if ((defs === null)) {
    return acc;
  } else {
    const d = head(defs);
    const dvid = al_vec_ref(d, 1n);
    const con = al_vec_ref(d, 2n);
    const dpos = (al_eq(con, sym("early")) ? ipos : al_wrap((ipos + 1n)));
    const dloc = (locMap.get(dvid) ?? null);
    const inFlPost = xaAirRaInFlagPostSortedP(dpos, frCur);
    const acc1 = (
      (pairp(con) && al_eq(head(con), sym("tied")) && pairp(tail(con)))
        ? (() => {
          const uidx = nth(1n, con);
          if ((numberp(uidx) && (uidx >= 0n) && (uidx < xaListLen(uses)))) {
            const uvid = al_vec_ref(nth(uidx, uses), 1n);
            const uloc = (locMap.get(uvid) ?? null);
            if (al_equal(dloc, uloc)) {
              return acc;
            } else {
              return cons([ipos, dvid, sym("tied-copy"), dloc, uloc, inFlPre, sym("mov-noflags")], acc);
            }
          } else {
            return acc;
          }
        })()
        : acc
    );
    const acc2 = ((pairp(con) && al_eq(head(con), sym("fixed"))) ? (() => {
      const preg = nth(1n, con);
      if (al_equal(dloc, preg)) {
        return acc1;
      } else {
        return cons([dpos, dvid, sym("fixup-out"), dloc, preg, inFlPost, sym("mov-noflags")], acc1);
      }
    })() : (al_truthy(xaAirRaAnySlotP(dloc)) ? cons([dpos, dvid, sym("spill"), dloc, sym("scratch-tmp"), inFlPost, sym("mov-noflags")], acc1) : acc1));
    return xaAirRaLowerDefs(tail(defs), uses, ipos, locMap, frCur, inFlPre, acc2);
  }
}

/** Walks one block's instructions in order to lower use and def operand constraints while tracking flag liveness. */
function xaAirRaLowerInsts(minsts, i, n, bstart, locMap, frCur, acc) {
  if ((i >= n)) {
    return cons(acc, frCur);
  } else {
    const ipos = al_wrap((bstart + al_wrap((2n * al_wrap((i + 1n))))));
    const frCur1 = xaAirRaAdvanceFr(ipos, frCur);
    const mi = al_vec_ref(minsts, i);
    const uses = al_vec_ref(mi, 1n);
    const defs = al_vec_ref(mi, 2n);
    const inFlPre = xaAirRaInFlagPreSortedP(ipos, frCur1);
    const __th_1 = acc;
    const __th_2 = xaAirRaLowerUses(uses, ipos, locMap, inFlPre, __th_1);
    const __th_3 = xaAirRaLowerDefs(defs, uses, ipos, locMap, frCur1, inFlPre, __th_2);
    return xaAirRaLowerInsts(minsts, al_wrap((i + 1n)), n, bstart, locMap, frCur1, __th_3);
  }
}

/** Runs the post-allocation constraint-lowering pass across all blocks in RPO order. */
function xaAirRaLowerConstraintsBlks(blks, ord, blkSpans, locMap, frCur, acc) {
  if ((ord === null)) {
    return reverse(acc);
  } else {
    const bid = head(ord);
    const blk = al_vec_ref(blks, bid);
    const bstart = head((blkSpans.get(bid) ?? null));
    const minsts = al_vec_ref(blk, 4n);
    const ir = xaAirRaLowerInsts(minsts, 0n, al_len(minsts), bstart, locMap, frCur, acc);
    return xaAirRaLowerConstraintsBlks(blks, tail(ord), blkSpans, locMap, tail(ir), head(ir));
  }
}

/** Segregate 16-byte SIMD slots on 16-byte boundaries before 8-byte scalar slots */
function xaAirRaRawLayoutStats(i, rawNext, rawSizes, n16, n8) {
  if ((i >= rawNext)) {
    return cons(n16, n8);
  } else {
    const sz0 = (rawSizes.get(i) ?? null);
    const sz = ((sz0 === null) ? 8n : sz0);
    if ((sz > 8n)) {
      return xaAirRaRawLayoutStats(al_wrap((i + 1n)), rawNext, rawSizes, al_wrap((n16 + 1n)), n8);
    } else {
      return xaAirRaRawLayoutStats(al_wrap((i + 1n)), rawNext, rawSizes, n16, al_wrap((n8 + 1n)));
    }
  }
}

/** Pairs each saved GC root register with its dedicated low GC slot index `0..k-1`. */
function xaAirRaMkSavedRootSlots(roots, idx, acc) {
  if ((roots === null)) {
    return reverse(acc);
  } else {
    return xaAirRaMkSavedRootSlots(tail(roots), al_wrap((idx + 1n)), cons(cons(idx, head(roots)), acc));
  }
}

/**
 * Region-based arena-exit scrub plan:
 * - live-locs: ONLY locations of vregs truly live ACROSS ae-pos (inside one of their live ranges) (NEVER res-vids!)
 * - scrub-locs: locations of ALL val vregs born in closing-rid (regardless of linear position!)
 *               not live across ae-pos.
 */
function xaAirRaLiveAcrossAeLocs(ivs, aePos, locMap, accM) {
  if ((ivs === null)) {
    return accM;
  } else {
    const iv = head(ivs);
    const vid = al_vec_ref(iv, 0n);
    const rk = xaAirRaRepKind(al_vec_ref(iv, 1n));
    const s = al_vec_ref(iv, 2n);
    const liveP = ((s >= 0n) ? ((s < aePos) ? xaAirRaRangesAcrossP(xaAirRaIvRanges(iv), aePos) : null) : null);
    if ((al_truthy(liveP) && al_eq(rk, sym("val")))) {
      const loc = (locMap.get(vid) ?? null);
      if ((!(loc === null))) {
        return xaAirRaLiveAcrossAeLocs(tail(ivs), aePos, locMap, mapPut(accM, loc, true));
      } else {
        return xaAirRaLiveAcrossAeLocs(tail(ivs), aePos, locMap, accM);
      }
    } else {
      return xaAirRaLiveAcrossAeLocs(tail(ivs), aePos, locMap, accM);
    }
  }
}

/** Collects GC slots and root registers holding dead `val` vregs born in `closing-rid` that must be zeroed at arena exit. */
function xaAirRaScrubLocsForAe(ivs, closingRid, resVids, liveLocs, locMap, target, seen, acc) {
  if ((ivs === null)) {
    return reverse(acc);
  } else {
    const iv = head(ivs);
    const vid = al_vec_ref(iv, 0n);
    const rk = xaAirRaRepKind(al_vec_ref(iv, 1n));
    const abRid = al_vec_ref(iv, 8n);
    const matchesRegion = (
      al_bool((!(abRid === null))) &&
      (al_bool((closingRid === null)) || al_bool((abRid === closingRid)))
    );
    if ((al_truthy(matchesRegion) &&
      al_eq(rk, sym("val")) &&
      (!(al_truthy(xaAirRaInListP(vid, resVids)))))) {
      const loc = (locMap.get(vid) ?? null);
      if ((loc === null)) {
        return xaAirRaScrubLocsForAe(tail(ivs), closingRid, resVids, liveLocs, locMap, target, seen, acc);
      } else {
        const scrubbable = al_or(xaAirRaGcSlotP(loc), () => (stringp(loc) ? xaAirRaTgtIsRootP(target, loc) : null));
        if ((al_truthy(scrubbable) && (!liveLocs.has(loc)) && (!seen.has(loc)))) {
          return xaAirRaScrubLocsForAe(tail(ivs), closingRid, resVids, liveLocs, locMap, target, mapPut(seen, loc, true), cons(loc, acc));
        } else {
          return xaAirRaScrubLocsForAe(tail(ivs), closingRid, resVids, liveLocs, locMap, target, seen, acc);
        }
      }
    } else {
      return xaAirRaScrubLocsForAe(tail(ivs), closingRid, resVids, liveLocs, locMap, target, seen, acc);
    }
  }
}

/** Builds the `(ae-pos scrub-locs)` scrub plan for every `h.arena.exit` instruction in the function. */
function xaAirRaBuildScrubPlan(aeList, ivs, locMap, target, acc) {
  if ((aeList === null)) {
    return reverse(acc);
  } else {
    const ae = head(aeList);
    const aePos = nth(0n, ae);
    const resVids = nth(1n, ae);
    const closingRid = nth(2n, ae);
    const liveLocs = xaAirRaLiveAcrossAeLocs(ivs, aePos, locMap, new Map());
    const scrubLocs = xaAirRaScrubLocsForAe(ivs, closingRid, resVids, liveLocs, locMap, target, new Map(), null);
    return xaAirRaBuildScrubPlan(tail(aeList), ivs, locMap, target, cons([aePos, scrubLocs], acc));
  }
}

/**
 * Returns the suffix of `ord` whose first block's linear span `[lo, hi)` contains `pos` (nil when none does).
 * Arena exits are visited in ascending position order, so each lookup resumes from the previous suffix (O(B + E)).
 */
function xaAirRaFindPosBlkRest(ord, blkSpans, pos) {
  if ((ord === null)) {
    return null;
  } else {
    const sp = (blkSpans.get(head(ord)) ?? null);
    if (((!(sp === null)) && (pos >= head(sp)) && (pos < tail(sp)))) {
      return ord;
    } else {
      return xaAirRaFindPosBlkRest(tail(ord), blkSpans, pos);
    }
  }
}

/** Moves the pending arena-exit candidates read by `opnds` from `pend` into `live`; returns `(vec pend live)`. */
function xaAirRaAeMarkUses(opnds, pend, live) {
  if ((opnds === null)) {
    return [pend, live];
  } else {
    const v = al_vec_ref(head(opnds), 1n);
    if (pend.has(v)) {
      return xaAirRaAeMarkUses(tail(opnds), mapDel(pend, v), mapPut(live, v, true));
    } else {
      return xaAirRaAeMarkUses(tail(opnds), pend, live);
    }
  }
}

/** Drops the pending candidates redefined by `opnds` (block params or defs): they are dead on this path. */
function xaAirRaAeKillVids(vids, pend) {
  if ((vids === null)) {
    return pend;
  } else if (pend.has(head(vids))) {
    return xaAirRaAeKillVids(tail(vids), mapDel(pend, head(vids)));
  } else {
    return xaAirRaAeKillVids(tail(vids), pend);
  }
}

/**
 * Scans `minsts[i..n-1]` once for every pending candidate (uses before defs, like the exact checker), stopping early
 * when nothing is pending; returns `(vec pend live steps)`.
 */
function xaAirRaAeMscan(minsts, i, n, pend, live, steps) {
  if (((i >= n) || (al_len(pend) === 0n))) {
    return [pend, live, steps];
  } else {
    const mi = al_vec_ref(minsts, i);
    const ul = xaAirRaAeMarkUses(al_vec_ref(mi, 1n), pend, live);
    const p1 = xaAirRaAeKillVids(xaAirRaLivOpndsVids(al_vec_ref(mi, 2n), null), al_vec_ref(ul, 0n));
    return xaAirRaAeMscan(minsts, al_wrap((i + 1n)), n, p1, al_vec_ref(ul, 1n), al_wrap((steps + 1n)));
  }
}

/** Moves pending candidates read as sources by the outgoing edge-copy pairs `pairs` into `live`; returns `(vec pend live)`. */
function xaAirRaAeMarkEcPairs(pairs, pend, live) {
  if ((pairs === null)) {
    return [pend, live];
  } else {
    const v = tail(head(pairs));
    if (pend.has(v)) {
      return xaAirRaAeMarkEcPairs(tail(pairs), mapDel(pend, v), mapPut(live, v, true));
    } else {
      return xaAirRaAeMarkEcPairs(tail(pairs), pend, live);
    }
  }
}

/** Applies every outgoing edge-copy list of a block (they read at block end) to the pending set; returns `(vec pend live)`. */
function xaAirRaAeMarkEcs(ecs, pend, live) {
  if ((ecs === null)) {
    return [pend, live];
  } else {
    const r = xaAirRaAeMarkEcPairs(nth(1n, head(ecs)), pend, live);
    return xaAirRaAeMarkEcs(tail(ecs), al_vec_ref(r, 0n), al_vec_ref(r, 1n));
  }
}

/** Pushes `(succ . pend)` worklist entries for every successor of a block that still has pending candidates. */
function xaAirRaAePushSuccs(succs, pend, wl) {
  if ((succs === null)) {
    return wl;
  } else {
    return xaAirRaAePushSuccs(tail(succs), pend, cons(cons(head(succs), pend), wl));
  }
}

/** Returns the keys `ks` of a pending set that were not yet propagated through a block entry (`seen-b` may be nil). */
function xaAirRaAeUnseen(ks, seenB, acc) {
  if ((ks === null)) {
    return acc;
  } else if (((!(seenB === null)) && seenB.has(head(ks)))) {
    return xaAirRaAeUnseen(tail(ks), seenB, acc);
  } else {
    return xaAirRaAeUnseen(tail(ks), seenB, mapPut(acc, head(ks), true));
  }
}

/** Adds the keys `ks` to the per-block seen set `seen-b` (nil when empty). */
function xaAirRaAeSeenAdd(ks, seenB) {
  if ((ks === null)) {
    return seenB;
  } else {
    return xaAirRaAeSeenAdd(tail(ks), mapPut(((seenB === null) ? new Map() : seenB), head(ks), true));
  }
}

/**
 * Forward worklist of one arena exit's liveness pass: each `(bid . pend)` entry only propagates candidates not yet seen
 * at that block entry, so every (block, candidate) pair is scanned at most once. Returns `(vec live steps)`, or nil once
 * `steps` exceeds `budget` (the caller then falls back to the linear-span check).
 */
function xaAirRaAePassLoop(blks, wl, seen, live, ncand, steps, budget) {
  if (((wl === null) || (al_len(live) >= ncand))) {
    return [live, steps];
  } else if ((steps > budget)) {
    return null;
  } else {
    const ent = head(wl);
    const b = head(ent);
    const seenB = (seen.get(b) ?? null);
    const new_ = xaAirRaAeUnseen(mapKeys(tail(ent)), seenB, new Map());
    if ((al_len(new_) === 0n)) {
      return xaAirRaAePassLoop(blks, tail(wl), seen, live, ncand, al_wrap((steps + 1n)), budget);
    } else {
      const blk = al_vec_ref(blks, b);
      const seen1 = mapPut(seen, b, xaAirRaAeSeenAdd(mapKeys(new_), seenB));
      const p0 = xaAirRaAeKillVids(al_vec_ref(blk, 3n), new_);
      const minsts = al_vec_ref(blk, 4n);
      const sc = xaAirRaAeMscan(minsts, 0n, al_len(minsts), p0, live, al_wrap((steps + 1n)));
      const ec = xaAirRaAeMarkEcs(al_vec_ref(blk, 6n), al_vec_ref(sc, 0n), al_vec_ref(sc, 1n));
      const pend = al_vec_ref(ec, 0n);
      return xaAirRaAePassLoop(blks, ((al_len(pend) === 0n) ? tail(wl) : xaAirRaAePushSuccs(al_vec_ref(blk, 5n), pend, tail(wl))), seen1, al_vec_ref(ec, 1n), ncand, al_vec_ref(sc, 2n), budget);
    }
  }
}

/** Steps the active catch stack through `minsts[i..lim-1]` (before an arena exit) and returns `(cstk . ce-rem)`. */
function xaAirRaAePostCstkPre(minsts, i, lim, cstk, ceRem) {
  if ((i >= lim)) {
    return cons(cstk, ceRem);
  } else {
    const fl = xaAirRaMinstFlags(al_vec_ref(minsts, i));
    const ceHit = (pairp(ceRem) && al_bool((head(head(ceRem)) === i)));
    const ceNext = (al_truthy(ceHit) ? tail(ceRem) : ceRem);
    const cstk1 = (al_truthy(ceHit) ? cons(tail(head(ceRem)), cstk) : ((!((fl & 128n) === 0n)) ? (pairp(cstk) ? tail(cstk) : null) : cstk));
    return xaAirRaAePostCstkPre(minsts, al_wrap((i + 1n)), lim, cstk1, ceNext);
  }
}

/** Collects abnormal handler targets reachable from `minsts[i..n-1]` (strictly after an arena exit). */
function xaAirRaAePostAbnSuf(minsts, i, n, cstk, ceRem, abnAcc) {
  if ((i >= n)) {
    return abnAcc;
  } else {
    const mi = al_vec_ref(minsts, i);
    const fl = xaAirRaMinstFlags(mi);
    const ceHit = (pairp(ceRem) && al_bool((head(head(ceRem)) === i)));
    const ceNext = (al_truthy(ceHit) ? tail(ceRem) : ceRem);
    if (al_truthy(ceHit)) {
      const hid = tail(head(ceRem));
      return xaAirRaAePostAbnSuf(minsts, al_wrap((i + 1n)), n, cons(hid, cstk), ceNext, cons(hid, abnAcc));
    } else if ((!((fl & 128n) === 0n))) {
      return xaAirRaAePostAbnSuf(minsts, al_wrap((i + 1n)), n, (pairp(cstk) ? tail(cstk) : null), ceNext, abnAcc);
    } else if ((pairp(cstk) &&
      ((!((fl & 19n) === 0n)) ||
        al_equal(al_vec_ref(mi, 0n), "h.catch-ret") ||
        al_equal(al_vec_ref(mi, 0n), "trap")))) {
      return xaAirRaAePostAbnSuf(minsts, al_wrap((i + 1n)), n, cstk, ceNext, xaAppendFast(cstk, abnAcc));
    } else {
      return xaAirRaAePostAbnSuf(minsts, al_wrap((i + 1n)), n, cstk, ceNext, abnAcc);
    }
  }
}

/**
 * Exact successor list reachable strictly after instruction index `i0 - 1` (`h.arena.exit`) in a block carrying
 * abnormal catch edges: all normal successors plus handlers active at calls or catches in `minsts[i0..n-1]`.
 */
function xaAirRaAePostSuccs(blk, inCstk, i0) {
  const minsts = xaAirRaMblkMinsts(blk);
  const n = al_len(minsts);
  const iLim = ((i0 < 0n) ? 0n : ((i0 > n) ? n : i0));
  const pre = xaAirRaAePostCstkPre(minsts, 0n, iLim, inCstk, xaAirRaMblkCatchEnters(blk));
  const abn = xaAirRaAePostAbnSuf(minsts, iLim, n, head(pre), tail(pre), null);
  const ns = xaAirRaMblkNormSuccs(blk);
  if ((abn === null)) {
    return ns;
  } else {
    return xaAirRaIsetUnion(ns, xaAirRaIsetFromList(abn));
  }
}

/** Adds every vreg in `vids` not in `excl` to live map `m`. */
function xaAirRaAeAddLiveVids(vids, excl, m) {
  if ((vids === null)) {
    return m;
  } else if (excl.has(head(vids))) {
    return xaAirRaAeAddLiveVids(tail(vids), excl, m);
  } else {
    return xaAirRaAeAddLiveVids(tail(vids), excl, mapPut(m, head(vids), true));
  }
}

/** Adds edge-copy source vregs from `pairs` into live map `m`. */
function xaAirRaAeAddEcPairs(pairs, m) {
  if ((pairs === null)) {
    return m;
  } else {
    return xaAirRaAeAddEcPairs(tail(pairs), mapPut(m, tail(head(pairs)), true));
  }
}

/** Adds outgoing edge-copy sources for edges targeting any block in `ps-m` into live map `m`. */
function xaAirRaAeAddEcs(ecs, psM, m) {
  if ((ecs === null)) {
    return m;
  } else {
    const e = head(ecs);
    return xaAirRaAeAddEcs(tail(ecs), psM, (psM.has(nth(0n, e)) ? xaAirRaAeAddEcPairs(nth(1n, e), m) : m));
  }
}

/** Builds the exact live-out map for successors `succs` (excluding each successor's formal block parameters). */
function xaAirRaAeSuccsLiveOut(succs, blks, nblks, liveIn, m) {
  if ((succs === null)) {
    return m;
  } else {
    const s = head(succs);
    if (((s >= 0n) && (s < nblks) && (s < al_len(liveIn)))) {
      const lin = al_vec_ref(liveIn, s);
      const pm = xaAirRaWlSetLoop(al_vec_ref(al_vec_ref(blks, s), 3n), new Map());
      return xaAirRaAeSuccsLiveOut(tail(succs), blks, nblks, liveIn, xaAirRaAeAddLiveVids(lin, pm, m));
    } else {
      return xaAirRaAeSuccsLiveOut(tail(succs), blks, nblks, liveIn, m);
    }
  }
}

/** Backward live-set scan over `minsts[i..stop]` (from block end down to `stop = i_ae + 1`). */
function xaAirRaAeBwdScan(minsts, i, stop, live) {
  if ((i < stop)) {
    return live;
  } else {
    const mi = al_vec_ref(minsts, i);
    const __th_1 = live;
    const __th_2 = xaAirRaChkLiveKill(al_vec_ref(mi, 2n), __th_1);
    const __th_3 = xaAirRaChkLiveGen(al_vec_ref(mi, 1n), __th_2);
    return xaAirRaAeBwdScan(minsts, al_wrap((i - 1n)), stop, __th_3);
  }
}

/**
 * Exact locations of `val` vregs truly live across `h.arena.exit` at index `i-ae` in a block carrying abnormal catch
 * edges, excluding handlers that are no longer reachable from the block suffix `minsts[i-ae+1..n-1]`.
 */
function xaAirRaAeExactLiveLocs(blks, bid, iAe, liveIn, cstkIn, locMap, vrepM) {
  const blk = al_vec_ref(blks, bid);
  const minsts = al_vec_ref(blk, 4n);
  const n = al_len(minsts);
  const i0 = al_wrap((iAe + 1n));
  const ps = xaAirRaAePostSuccs(blk, (cstkIn.get(bid) ?? null), i0);
  const psM = xaAirRaWlSetLoop(ps, new Map());
  const lo0 = xaAirRaAeSuccsLiveOut(ps, blks, al_len(blks), liveIn, new Map());
  const lo1 = xaAirRaAeAddEcs(al_vec_ref(blk, 6n), psM, lo0);
  const liveAfter = xaAirRaAeBwdScan(minsts, al_wrap((n - 1n)), i0, lo1);
  const dset = (
    ((iAe >= 0n) && (iAe < n))
      ? xaAirRaChkLiveGen(al_vec_ref(al_vec_ref(minsts, iAe), 2n), new Map())
      : new Map()
  );
  return xaAirRaChkAeLiveLocs(mapKeys(liveAfter), dset, locMap, vrepM, new Map());
}

/** True when any `h.arena.exit` in `ae-list` resides in a block carrying abnormal catch edges (slot 9 present). */
function xaAirRaAeAnyAbnP(aeList, blks, ordRem, blkSpans) {
  if ((aeList === null)) {
    return null;
  } else {
    const ord1 = xaAirRaFindPosBlkRest(ordRem, blkSpans, nth(0n, head(aeList)));
    if ((ord1 === null)) {
      return xaAirRaAeAnyAbnP(tail(aeList), blks, ordRem, blkSpans);
    } else if (al_truthy(xaAirRaMblkHasNormSuccsP(al_vec_ref(blks, head(ord1))))) {
      return true;
    } else {
      return xaAirRaAeAnyAbnP(tail(aeList), blks, ord1, blkSpans);
    }
  }
}

/**
 * Builds the full-allocator scrub plan when at least one `h.arena.exit` shares a block with abnormal catch edges,
 * using exact post-exit suffix liveness there so dead arena-born roots are scrubbed after an earlier `h.catch.exit`.
 */
function xaAirRaBuildScrubPlanAbn(aeList, blks, ordRem, blkSpans, ivs, locMap, target, liveIn, cstkIn, vrepM, acc) {
  if ((aeList === null)) {
    return reverse(acc);
  } else {
    const ae = head(aeList);
    const aePos = nth(0n, ae);
    const resVids = nth(1n, ae);
    const closingRid = nth(2n, ae);
    const ord1 = xaAirRaFindPosBlkRest(ordRem, blkSpans, aePos);
    const aeBid = ((ord1 === null) ? null : head(ord1));
    const liveLocs = (
      ((!(aeBid === null)) && al_truthy(xaAirRaMblkHasNormSuccsP(al_vec_ref(blks, aeBid))))
        ? xaAirRaAeExactLiveLocs(blks, aeBid, al_wrap((al_wrap(al_div(al_wrap((aePos - head((blkSpans.get(aeBid) ?? null)))), 2n)) - 1n)), liveIn, cstkIn, locMap, vrepM)
        : xaAirRaLiveAcrossAeLocs(ivs, aePos, locMap, new Map())
    );
    const scrubLocs = xaAirRaScrubLocsForAe(ivs, closingRid, resVids, liveLocs, locMap, target, new Map(), null);
    return xaAirRaBuildScrubPlanAbn(tail(aeList), blks, ((ord1 === null) ? ordRem : ord1), blkSpans, ivs, locMap, target, liveIn, cstkIn, vrepM, cons([aePos, scrubLocs], acc));
  }
}

/**
 * One exact forward liveness pass for ALL candidates `cands` (vid -> t) of the arena exit at `ae-pos` in block `ae-bid`:
 * scans the rest of the exit block from the instruction after the exit, then the reachable CFG (filtering abnormal
 * catch edges that are no longer reachable from the block suffix). Returns `(vec live steps)`, or nil on budget exhaust.
 */
function xaAirRaAeLivePass(blks, aeBid, aeBs, aePos, cands, cstkIn, steps, budget) {
  const blk = al_vec_ref(blks, aeBid);
  const minsts = al_vec_ref(blk, 4n);
  const n = al_len(minsts);
  const i0 = al_wrap(al_div(al_wrap((aePos - aeBs)), 2n));
  const sc = xaAirRaAeMscan(minsts, ((i0 < 0n) ? 0n : i0), n, cands, new Map(), al_wrap((steps + 1n)));
  const ec = xaAirRaAeMarkEcs(al_vec_ref(blk, 6n), al_vec_ref(sc, 0n), al_vec_ref(sc, 1n));
  const pend = al_vec_ref(ec, 0n);
  if ((al_len(pend) === 0n)) {
    return [al_vec_ref(ec, 1n), al_vec_ref(sc, 2n)];
  } else {
    const ps = (
      al_truthy(xaAirRaMblkHasNormSuccsP(blk))
        ? xaAirRaAePostSuccs(blk, (cstkIn.get(aeBid) ?? null), i0)
        : al_vec_ref(blk, 5n)
    );
    if ((ps === null)) {
      return [al_vec_ref(ec, 1n), al_vec_ref(sc, 2n)];
    } else {
      return xaAirRaAePassLoop(blks, xaAirRaAePushSuccs(ps, pend, null), new Map(), al_vec_ref(ec, 1n), al_len(cands), al_vec_ref(sc, 2n), budget);
    }
  }
}

/** Collects the `val` vregs whose linear span crosses `ae-pos` as `(vec cands vid->loc)` liveness candidates. */
function xaAirRaAeSpanCands(ivs, aePos, locMap, cands, locs) {
  if ((ivs === null)) {
    return [cands, locs];
  } else {
    const iv = head(ivs);
    const vid = al_vec_ref(iv, 0n);
    const s = al_vec_ref(iv, 2n);
    const loc = (locMap.get(vid) ?? null);
    if (((s >= 0n) &&
      (s < aePos) &&
      al_eq(xaAirRaRepKind(al_vec_ref(iv, 1n)), sym("val")) &&
      (!(loc === null)) &&
      al_truthy(xaAirRaRangesAcrossP(xaAirRaIvRanges(iv), aePos)))) {
      return xaAirRaAeSpanCands(tail(ivs), aePos, locMap, mapPut(cands, vid, true), mapPut(locs, vid, loc));
    } else {
      return xaAirRaAeSpanCands(tail(ivs), aePos, locMap, cands, locs);
    }
  }
}

/** Maps the live candidate vids `ks` to the set of their locations. */
function xaAirRaAeLiveLocs(ks, locs, acc) {
  if ((ks === null)) {
    return acc;
  } else {
    return xaAirRaAeLiveLocs(tail(ks), locs, mapPut(acc, (locs.get(head(ks)) ?? null), true));
  }
}

/** Total MIR instruction count of `blks[i..n-1]`, sizing the fast scrub-plan step budget. */
function xaAirRaAeCountInsts(blks, i, n, acc) {
  if ((i >= n)) {
    return acc;
  } else {
    return xaAirRaAeCountInsts(blks, al_wrap((i + 1n)), n, al_wrap((acc + al_wrap((1n + al_len(al_vec_ref(al_vec_ref(blks, i), 4n)))))));
  }
}

/**
 * Builds the `(ae-pos scrub-locs)` scrub plan for the fast allocator with exact forward liveness and catch-stack-aware
 * abnormal edge filtering (`cstk-in`), sharing one O(N) step budget across all exits.
 */
function xaAirRaBuildScrubPlanFastCs(aeList, blks, ordRem, blkSpans, ivs, locMap, target, cstkIn, steps, budget, acc) {
  if ((aeList === null)) {
    return reverse(acc);
  } else {
    const ae = head(aeList);
    const aePos = nth(0n, ae);
    const resVids = nth(1n, ae);
    const closingRid = nth(2n, ae);
    const ord1 = xaAirRaFindPosBlkRest(ordRem, blkSpans, aePos);
    const aeBid = ((ord1 === null) ? null : head(ord1));
    const cl = xaAirRaAeSpanCands(ivs, aePos, locMap, new Map(), new Map());
    const cands = al_vec_ref(cl, 0n);
    const pass = (
      ((aeBid === null) || (steps > budget) || (al_len(cands) === 0n))
        ? null
        : xaAirRaAeLivePass(blks, aeBid, head((blkSpans.get(aeBid) ?? null)), aePos, cands, cstkIn, steps, budget)
    );
    const liveLocs = ((!(pass === null)) ? xaAirRaAeLiveLocs(mapKeys(al_vec_ref(pass, 0n)), al_vec_ref(cl, 1n), new Map()) : ((al_len(cands) === 0n) ? new Map() : xaAirRaLiveAcrossAeLocs(ivs, aePos, locMap, new Map())));
    const steps1 = ((!(pass === null)) ? al_vec_ref(pass, 1n) : (((aeBid === null) || (al_len(cands) === 0n)) ? steps : al_wrap((budget + 1n))));
    const scrubLocs = xaAirRaScrubLocsForAe(ivs, closingRid, resVids, liveLocs, locMap, target, new Map(), null);
    return xaAirRaBuildScrubPlanFastCs(tail(aeList), blks, ((ord1 === null) ? ordRem : ord1), blkSpans, ivs, locMap, target, cstkIn, steps1, budget, cons([aePos, scrubLocs], acc));
  }
}

/**
 * Builds the `(ae-pos scrub-locs)` scrub plan for the fast allocator with one exact forward liveness pass per arena exit,
 * so cold/catch siblings laid out after an exit never suppress its scrubs. All passes share one step budget linear in the
 * function size (keeping the fallback allocator strictly O(N)); exits left once it runs out use the linear-span check.
 */
function xaAirRaBuildScrubPlanFast(aeList, blks, ordRem, blkSpans, ivs, locMap, target, steps, budget, acc) {
  return xaAirRaBuildScrubPlanFastCs(aeList, blks, ordRem, blkSpans, ivs, locMap, target, new Map(), steps, budget, acc);
}

/**
 * Resolve edge-copies on all blocks using loc-map, tagging SIMD slots for class-safe cycle breaking
 * Re-tags raw stack slots belonging to `simd` vregs as `simd-slot` so parallel-copy resolution uses 16-byte temps.
 */
function xaAirRaParcopyTagLoc(vid, loc, vrepM) {
  if ((al_truthy(xaAirRaRawSlotP(loc)) && (!(vrepM === null)))) {
    const rep = xaAirRaVrepGet(vrepM, vid);
    if (((!(rep === null)) && al_equal(rep, "simd"))) {
      return [sym("simd-slot"), nth(1n, loc)];
    } else {
      return loc;
    }
  } else {
    return loc;
  }
}

/** Maps `(dst-vid . src-vid)` edge-copy pairs into allocated physical locations with SIMD slot tagging. */
function xaAirRaMapEcPairs(pairs, locMap, vrepM, acc) {
  if ((pairs === null)) {
    return reverse(acc);
  } else {
    const p = head(pairs);
    const dvid = head(p);
    const svid = tail(p);
    const dloc = (locMap.get(dvid) ?? null);
    const sloc = (locMap.get(svid) ?? null);
    if (((!(dloc === null)) && (!(sloc === null)))) {
      return xaAirRaMapEcPairs(tail(pairs), locMap, vrepM, cons(cons(xaAirRaParcopyTagLoc(dvid, dloc, vrepM), xaAirRaParcopyTagLoc(svid, sloc, vrepM)), acc));
    } else {
      return xaAirRaMapEcPairs(tail(pairs), locMap, vrepM, acc);
    }
  }
}

/** Resolves every outgoing SSA edge-copy list of one block into sequentialized move lists. */
function xaAirRaResolveBlkEcs(ecs, bid, locMap, vrepM, tmpReg, acc) {
  if ((ecs === null)) {
    return acc;
  } else {
    const e = head(ecs);
    const sbid = nth(0n, e);
    const locPairs = xaAirRaMapEcPairs(nth(1n, e), locMap, vrepM, null);
    const movs = xaAirRaResolveParcopy(locPairs, tmpReg);
    return xaAirRaResolveBlkEcs(tail(ecs), bid, locMap, vrepM, tmpReg, cons([bid, sbid, movs], acc));
  }
}

/** Resolves all CFG edge-copies across the function in RPO order using the target's reserved temp register. */
function xaAirRaResolveAllParcopies(ord, blks, locMap, vrepM, tmpReg, acc) {
  if ((ord === null)) {
    return reverse(acc);
  } else {
    const bid = head(ord);
    const blk = al_vec_ref(blks, bid);
    const acc1 = xaAirRaResolveBlkEcs(al_vec_ref(blk, 6n), bid, locMap, vrepM, tmpReg, acc);
    return xaAirRaResolveAllParcopies(tail(ord), blks, locMap, vrepM, tmpReg, acc1);
  }
}

/** Shifts every `gc-slot` index in `loc-map` up by `k` to make room for saved-root GC slots. */
function xaAirRaOffsetGcLocOnly(vregs, i, n, k, locMap) {
  if ((i >= n)) {
    return locMap;
  } else {
    const vid = al_vec_ref(al_vec_ref(vregs, i), 0n);
    const loc = (locMap.get(vid) ?? null);
    if (al_truthy(xaAirRaGcSlotP(loc))) {
      return xaAirRaOffsetGcLocOnly(vregs, al_wrap((i + 1n)), n, k, mapPut(locMap, vid, [sym("gc-slot"), al_wrap((k + nth(1n, loc)))]));
    } else {
      return xaAirRaOffsetGcLocOnly(vregs, al_wrap((i + 1n)), n, k, locMap);
    }
  }
}

/** Builds a sparse vreg-ID map containing only `"simd"` entries for fast edge-copy slot tagging. */
function xaAirRaBuildSimdVrepMap(vregs, i, n, m) {
  if ((i >= n)) {
    return m;
  } else {
    const vr = al_vec_ref(vregs, i);
    const rep = al_vec_ref(vr, 2n);
    if (al_equal(rep, "simd")) {
      return xaAirRaBuildSimdVrepMap(vregs, al_wrap((i + 1n)), n, mapPut(m, al_vec_ref(vr, 0n), rep));
    } else {
      return xaAirRaBuildSimdVrepMap(vregs, al_wrap((i + 1n)), n, m);
    }
  }
}

/** Returns true if any block in `ord` carries parallel edge copies requiring resolution. */
function xaAirRaHasAnyEcsP(ord, blks) {
  if ((ord === null)) {
    return null;
  } else if ((!(al_vec_ref(al_vec_ref(blks, head(ord)), 6n) === null))) {
    return true;
  } else {
    return xaAirRaHasAnyEcsP(tail(ord), blks);
  }
}

/** Indexes each vreg ID to its normalized rep string for SIMD slot tagging during edge-copy resolution. */
function xaAirRaBuildVrepMap(vregs, i, n, m) {
  if ((i >= n)) {
    return m;
  } else {
    const vr = al_vec_ref(vregs, i);
    return xaAirRaBuildVrepMap(vregs, al_wrap((i + 1n)), n, mapPut(m, al_vec_ref(vr, 0n), al_vec_ref(vr, 2n)));
  }
}

/** Cold-safepoint positions strictly inside the linear span (s, e), for span-only (fast allocator) intervals. */
function xaAirRaSpanCspsLoop(v, k, e, acc) {
  if (((k >= al_len(v)) || (al_vec_ref(v, k) >= e))) {
    return reverse(acc);
  } else {
    return xaAirRaSpanCspsLoop(v, al_wrap((k + 1n)), e, cons(al_vec_ref(v, k), acc));
  }
}

/** Cold-safepoint positions an interval with only a linear span (s, e) may be live across. */
function xaAirRaSpanCsps(cspV, s, e) {
  if ((s < 0n)) {
    return null;
  } else {
    return xaAirRaSpanCspsLoop(cspV, xaAirRaVecFirstGt(cspV, s, 0n, al_len(cspV)), e, null);
  }
}

/**
 * Adds save entry `ent` under every cold-safepoint position of `ps` (`csp-m`: the cold-safepoint position set, or nil
 * when every position of `ps` is known to be one).
 */
function xaAirRaSaveAdd(ps, cspM, ent, m) {
  if ((ps === null)) {
    return m;
  } else if (((cspM === null) || cspM.has(head(ps)))) {
    return xaAirRaSaveAdd(tail(ps), cspM, ent, mapPut(m, head(ps), cons(ent, (m.get(head(ps)) ?? null))));
  } else {
    return xaAirRaSaveAdd(tail(ps), cspM, ent, m);
  }
}

/**
 * Groups the intervals held in caller-saved registers (scratch or FP class) by the cold-safepoint positions they are
 * live across (hole-aware crossed positions, else the linear span, kept only inside a live range so a register shared
 * through lifetime holes is saved for the one vreg it holds there): `pos -> ((vid loc rk) ...)`. Span and compact
 * (`csp`) records draw their positions from `csp-v` itself; only an explicit crossed-position list needs the position
 * set `csp-m` of `csps`, built on first use (nil until then).
 */
function xaAirRaSaveGroup(ivs, csps, cspM, cspV, locMap, target, m) {
  if ((ivs === null)) {
    return m;
  } else {
    const iv = head(ivs);
    const xp0 = xaAirRaIvXp(iv);
    const xp = (al_eq(xp0, sym("crossed")) ? null : xp0);
    const vid = al_vec_ref(iv, 0n);
    const loc = ((xp === null) ? null : (locMap.get(vid) ?? null));
    if ((stringp(loc) &&
      (al_truthy(xaAirRaTgtIsScratchP(target, loc)) || al_truthy(xaAirRaTgtIsFpP(target, loc))))) {
      const listP = (al_bool((!(al_eq(xp, sym("span"))))) && al_bool((!(al_eq(xp, sym("csp"))))));
      const cm = ((al_truthy(listP) && (cspM === null)) ? xaAirRaWlSetLoop(csps, new Map()) : cspM);
      return xaAirRaSaveGroup(tail(ivs), csps, cm, cspV, locMap, target, xaAirRaSaveAdd(xaAirRaRangesKeepAcross((al_eq(xp, sym("span")) ? xaAirRaSpanCsps(cspV, al_vec_ref(iv, 2n), al_vec_ref(iv, 3n)) : (al_eq(xp, sym("csp")) ? xaAirRaXqCsps(xaAirRaIvRanges(iv), cspV, null) : xp)), xaAirRaIvRanges(iv), null), (al_truthy(listP) ? cm : null), [vid, loc, xaAirRaRepKind(al_vec_ref(iv, 1n))], m));
    } else {
      return xaAirRaSaveGroup(tail(ivs), csps, cspM, cspV, locMap, target, m);
    }
  }
}

/** The positions of ascending `ps` lying strictly inside some range of `rs`, in order. */
function xaAirRaRangesKeepAcross(ps, rs, acc) {
  if (((ps === null) || (rs === null))) {
    return reverse(acc);
  } else if ((tail(head(rs)) <= head(ps))) {
    return xaAirRaRangesKeepAcross(ps, tail(rs), acc);
  } else if ((head(head(rs)) >= head(ps))) {
    return xaAirRaRangesKeepAcross(tail(ps), rs, acc);
  } else {
    return xaAirRaRangesKeepAcross(tail(ps), rs, cons(head(ps), acc));
  }
}

/**
 * Assigns one position's save slots: `val` entries take GC save slots gc-base.., other scalars raw save slots
 * raw-base..; returns `(pairs kv kr)` with pairs `((loc save-loc rk) ...)`. A SIMD entry fails closed (SIMD values
 * never stay in registers across a cold safepoint).
 */
function xaAirRaSaveAssign(ents, countedP, gcBase, rawBase, kv, kr, acc) {
  if ((ents === null)) {
    return [reverse(acc), kv, kr];
  } else {
    const ent = head(ents);
    const loc = nth(1n, ent);
    const rk = nth(2n, ent);
    if ((al_eq(rk, sym("val")) && al_truthy(countedP))) {
      return xaAirRaSaveAssign(tail(ents), countedP, gcBase, rawBase, al_wrap((kv + 1n)), kr, cons([loc, [sym("gc-slot"), al_wrap((gcBase + kv))], rk], acc));
    } else if (al_eq(rk, sym("simd"))) {
      throw new Error(("air-ra: SIMD register live across a cold safepoint: " + loc));
    } else {
      return xaAirRaSaveAssign(tail(ents), countedP, gcBase, rawBase, kv, al_wrap((kr + 1n)), cons([loc, [sym("raw-slot"), al_wrap((rawBase + kr))], rk], acc));
    }
  }
}

/**
 * Builds the save plan over ascending cold-safepoint positions: `(plan k-gc k-raw)` with plan
 * `((pos (loc save-loc rk) ...) ...)` and the save slot counts (maximum over positions; slots are shared).
 */
function xaAirRaSavePlanLoop(poss, grp, countedP, gcBase, rawBase, kg, kr, acc) {
  if ((poss === null)) {
    return [reverse(acc), kg, kr];
  } else {
    const ents = (grp.get(head(poss)) ?? null);
    if ((ents === null)) {
      return xaAirRaSavePlanLoop(tail(poss), grp, countedP, gcBase, rawBase, kg, kr, acc);
    } else {
      const r = xaAirRaSaveAssign(reverse(ents), countedP, gcBase, rawBase, 0n, 0n, null);
      return xaAirRaSavePlanLoop(tail(poss), grp, countedP, gcBase, rawBase, xaAirRaMax2(kg, nth(1n, r)), xaAirRaMax2(kr, nth(2n, r)), cons(cons(head(poss), nth(0n, r)), acc));
    }
  }
}

/**
 * Save plan of a finished allocation (`(plan k-gc k-raw)`, all empty without cold safepoints); `gc-base` is the
 * first free final GC slot index (after saved roots and GC spill slots), `raw-base` the first free raw slot.
 */
function xaAirRaBuildSavePlan(csps, ivs, locMap, target, countedP, gcBase, rawBase) {
  if ((csps === null)) {
    return [null, 0n, 0n];
  } else {
    const grp = xaAirRaSaveGroup(ivs, csps, null, xaAirListToVec(csps), locMap, target, new Map());
    if ((al_len(grp) === 0n)) {
      return [null, 0n, 0n];
    } else {
      return xaAirRaSavePlanLoop(csps, grp, countedP, gcBase, rawBase, 0n, 0n, null);
    }
  }
}

/** Callee-saved registers of `regs` (canonical order kept) set in the linear scan's used-register mask. */
function xaAirRaFilterMaskUsed(regs, idxM, mask, acc) {
  if ((regs === null)) {
    return reverse(acc);
  } else {
    const i = (idxM.get(head(regs)) ?? null);
    return xaAirRaFilterMaskUsed(tail(regs), idxM, mask, (
      ((!(i === null)) && (!((mask & al_wrap((1n << (i & 63n)))) === 0n)))
        ? cons(head(regs), acc)
        : acc
    ));
  }
}

/** Computes final GC/raw frame layout, shifts GC slots past saved roots, lowers constraints, and builds scrub/parcopy plans. */
function xaAirRaFinalizeFrameAndResOpts(mode, mfn, target, order, ivinfo, ivs, locMap, gcNext, rawNext, rawSizes, skipParcopyP, needMovesP) {
  return xaAirRaFinalizeFrameAndResUsed(mode, mfn, target, order, ivinfo, ivs, locMap, gcNext, rawNext, rawSizes, skipParcopyP, needMovesP, null);
}

/**
 * xa-air-ra-finalize-frame-and-res-opts with the linear scan's used-register mask `used-mask` (nil: derive the used
 * registers from `loc-map`).
 */
function xaAirRaFinalizeFrameAndResUsed(mode, mfn, target, order, ivinfo, ivs, locMap, gcNext, rawNext, rawSizes, skipParcopyP, needMovesP, usedMask) {
  return xaAirRaFinalizeFrameAndResLive(mode, mfn, target, order, ivinfo, ivs, locMap, gcNext, rawNext, rawSizes, skipParcopyP, needMovesP, usedMask, null);
}

/** Frame finalizer with optional `live-in` table for exact post-`h.arena.exit` scrubbing in catch-bearing blocks. */
function xaAirRaFinalizeFrameAndResLive(mode, mfn, target, order, ivinfo, ivs, locMap, gcNext, rawNext, rawSizes, skipParcopyP, needMovesP, usedMask, liveIn) {
  const vregs = al_vec_ref(mfn, 2n);
  const nv = al_len(vregs);
  const blks = al_vec_ref(mfn, 3n);
  const hasCatch = al_bool((!(al_vec_ref(mfn, 5n) === null)));
  const hasSp = (
    (!(al_vec_ref(mfn, 4n) === null))
      ? true
      : (
        (!(xaAirRaIvinfoSafepoints(ivinfo) === null))
          ? true
          : (al_truthy(hasCatch) ? hasCatch : al_bool((gcNext > 0n)))
      )
  );
  const usedM = (
    (al_truthy(hasCatch) || numberp(usedMask))
      ? null
      : xaAirRaCollectUsedRegsMap(vregs, 0n, nv, locMap, new Map())
  );
  const idxM = xaAirRaTgtRegIdxMap(target);
  const savedRootNames = (al_truthy(hasCatch) ? xaAirRaTgtRoot(target) : (numberp(usedMask) ? xaAirRaFilterMaskUsed(xaAirRaTgtRoot(target), idxM, usedMask, null) : xaAirRaFilterOrderedUsed(xaAirRaTgtRoot(target), usedM, null)));
  const savedRawsave = (al_truthy(hasCatch) ? xaAirRaTgtRawsave(target) : (numberp(usedMask) ? xaAirRaFilterMaskUsed(xaAirRaTgtRawsave(target), idxM, usedMask, null) : xaAirRaFilterOrderedUsed(xaAirRaTgtRawsave(target), usedM, null)));
  const savedFpsave = (al_truthy(hasCatch) ? xaAirRaTgtFpsave(target) : (numberp(usedMask) ? xaAirRaFilterMaskUsed(xaAirRaTgtFpsave(target), idxM, usedMask, null) : xaAirRaFilterOrderedUsed(xaAirRaTgtFpsave(target), usedM, null)));
  const kRoots = xaListLen(savedRootNames);
  const countedP = al_bool((!(hasSp === null)));
  const kShift = (al_truthy(countedP) ? kRoots : 0n);
  const splan = xaAirRaBuildSavePlan(xaAirRaIvinfoCsps(ivinfo), ivs, locMap, target, countedP, al_wrap((kShift + gcNext)), rawNext);
  const _splanOk = (
    ((!al_truthy(countedP)) && (nth(1n, splan) > 0n))
      ? (() => { throw new Error("air-ra: cold-safepoint GC save slots need a counted frame"); })()
      : null
  );
  const gcNextS = al_wrap((gcNext + nth(1n, splan)));
  const rawNextS = al_wrap((rawNext + nth(2n, splan)));
  const locPair = (
    al_truthy(needMovesP)
      ? xaAirRaOffsetGcLocMap(vregs, 0n, nv, kShift, locMap, new Map(), null)
      : cons(
        (
          ((kShift > 0n) && (gcNext > 0n))
            ? xaAirRaOffsetGcLocOnly(vregs, 0n, nv, kShift, locMap)
            : locMap
        ),
        null
      )
  );
  const finalLocMap = head(locPair);
  const finalLocVec = tail(locPair);
  const align = xaAirRaTgtStackAlign(target);
  const nGcRaw = (al_truthy(countedP) ? al_wrap((kRoots + gcNextS)) : 0n);
  const nGcSlots = (
    (al_truthy(countedP) && (align === 16n) && (al_mod(al_wrap((1n + nGcRaw)), 2n) === 1n))
      ? al_wrap((nGcRaw + 1n))
      : nGcRaw
  );
  const savedRoots = (al_truthy(countedP) ? xaAirRaMkSavedRootSlots(savedRootNames, 0n, null) : savedRootNames);
  const rlay = xaAirRaRawLayoutStats(0n, rawNextS, rawSizes, 0n, 0n);
  const n16 = head(rlay);
  const n8 = tail(rlay);
  const effAlign = ((n16 > 0n) ? xaAirRaMax2(16n, align) : align);
  const spillRawBytes = al_wrap((al_wrap((16n * n16)) + al_wrap((8n * n8))));
  const saveRawBytes = al_wrap((8n * al_wrap(((al_truthy(countedP) ? 0n : kRoots) + al_wrap((xaListLen(savedRawsave) + xaListLen(savedFpsave)))))));
  const rawBytes = xaAirRaAlignUp(al_wrap((spillRawBytes + saveRawBytes)), effAlign);
  const hdrGcBytes = (al_truthy(countedP) ? al_wrap((8n * al_wrap((1n + nGcSlots)))) : 0n);
  const totalFrameBytes = xaAirRaAlignUp(al_wrap((hdrGcBytes + rawBytes)), effAlign);
  const flagRanges = xaAirRaIvinfoFlagRanges(ivinfo);
  const blkSpans = xaAirRaIvinfoBlkSpans(ivinfo);
  const moves = (
    al_truthy(needMovesP)
      ? xaAirRaLowerConstraintsBlks(blks, order, blkSpans, finalLocMap, flagRanges, null)
      : null
  );
  const aeList = xaAirRaIvinfoArenaExits(ivinfo);
  const scrubPlan = ((aeList === null) ? null : (al_eq(mode, sym("fast")) ? (() => {
    const cstkIn = (
      al_truthy(xaAirRaAeAnyAbnP(aeList, blks, order, blkSpans))
        ? nth(3n, xaAirRaArenaCfgProbe(blks))
        : new Map()
    );
    return xaAirRaBuildScrubPlanFastCs(aeList, blks, order, blkSpans, ivs, finalLocMap, target, cstkIn, 0n, al_wrap((4096n + al_wrap((64n * xaAirRaAeCountInsts(blks, 0n, al_len(blks), 0n))))), null);
  })() : (((!(liveIn === null)) && al_truthy(xaAirRaAeAnyAbnP(aeList, blks, order, blkSpans))) ? xaAirRaBuildScrubPlanAbn(aeList, blks, order, blkSpans, ivs, finalLocMap, target, liveIn, nth(3n, xaAirRaArenaCfgProbe(blks)), xaAirRaBuildVrepMap(vregs, 0n, nv, new Map()), null) : xaAirRaBuildScrubPlan(aeList, ivs, finalLocMap, target, null))));
  const parcopies = (
    (al_truthy(skipParcopyP) || (!(al_truthy(xaAirRaHasAnyEcsP(order, blks)))))
      ? null
      : (() => {
        const resv = xaAirRaTgtReserved(target);
        const tmpReg = ((resv === null) ? "r11" : head(resv));
        const vrepM = xaAirRaBuildSimdVrepMap(vregs, 0n, nv, new Map());
        return xaAirRaResolveAllParcopies(order, blks, finalLocMap, vrepM, tmpReg, null);
      })()
  );
  return [
    sym("ra-result"),
    mode,
    xaAirRaTgtName(target),
    finalLocMap,
    finalLocVec,
    countedP,
    nGcSlots,
    savedRoots,
    savedRawsave,
    savedFpsave,
    rawBytes,
    totalFrameBytes,
    scrubPlan,
    parcopies,
    moves,
    order,
    ivinfo,
    nth(0n, splan)
  ];
}

/** Accumulates 16-byte-aligned stack offsets for constant-sized `l.alloca` instructions in one AIR block. */
function xaAirRaScanAllocasInsts(insts, i, n, tot, offsM) {
  if ((i >= n)) {
    return cons(tot, offsM);
  } else {
    const inst = xaAirVInstAt(insts, i);
    const opstr = al_str(xaAirInstOp(inst));
    if (al_equal(opstr, "l.alloca")) {
      const dsts = xaAirInstDsts(inst);
      const args = xaAirInstArgs(inst);
      const d0 = (pairp(dsts) ? xaAirVDstName(head(dsts)) : null);
      const a0 = (pairp(args) ? head(args) : null);
      const sz = (((!(a0 === null)) && al_eq(xaAirVOpTag(a0), sym("imm-i"))) ? xaAirVOpArg1(a0) : 0n);
      const asz = ((sz > 0n) ? xaAirRaAlignUp(sz, 16n) : 0n);
      if (((!(d0 === null)) && (asz > 0n))) {
        return xaAirRaScanAllocasInsts(insts, al_wrap((i + 1n)), n, al_wrap((tot + asz)), mapPut(offsM, d0, tot));
      } else {
        return xaAirRaScanAllocasInsts(insts, al_wrap((i + 1n)), n, tot, offsM);
      }
    } else {
      return xaAirRaScanAllocasInsts(insts, al_wrap((i + 1n)), n, tot, offsM);
    }
  }
}

/** Scans all AIR blocks to compute total static `l.alloca` bytes and per-destination stack offsets. */
function xaAirRaScanAllocasBlks(blocks, b, nb, tot, offsM) {
  if ((b >= nb)) {
    return cons(tot, offsM);
  } else {
    const blk = xaAirVBlkAt(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const res = xaAirRaScanAllocasInsts(insts, 0n, xaAirVNinsts(insts), tot, offsM);
    return xaAirRaScanAllocasBlks(blocks, al_wrap((b + 1n)), nb, head(res), tail(res));
  }
}

/** Entry point computing `(total-bytes . dst-offset-map)` for fixed-size `l.alloca` buffers in an AIR function. */
function xaAirRaScanAllocas(fn) {
  const blocks = xaAirFnBlocks(fn);
  return xaAirRaScanAllocasBlks(blocks, 0n, xaAirVNblks(blocks), 0n, new Map());
}

/** Detects trivial single-block functions (no edges, edge copies, or catch) that can bypass RPO and liveness. */
function xaAirRaSingleBlkP(mfn) {
  const blks = al_vec_ref(mfn, 3n);
  if ((!(al_len(blks) === 1n))) {
    return null;
  } else {
    const blk0 = al_vec_ref(blks, 0n);
    return (
      al_bool((al_vec_ref(blk0, 5n) === null)) &&
      (
        al_bool((al_vec_ref(blk0, 6n) === null)) &&
        (al_bool((al_vec_ref(mfn, 5n) === null)) && al_bool((!(al_truthy(al_vec_ref(blk0, 7n))))))
      )
    );
  }
}

/** Returns true if a call has any overflow/unfixed use operand requiring backend staging slots. */
function xaAirRaUsesHasUnfixedP(uses) {
  if ((uses === null)) {
    return null;
  } else {
    const con = al_vec_ref(head(uses), 2n);
    if ((pairp(con) && al_eq(head(con), sym("fixed")))) {
      return xaAirRaUsesHasUnfixedP(tail(uses));
    } else {
      return true;
    }
  }
}

/** Checks whether any instruction in a block may need backend staging slots (which prevents unlocking root regs for raw ints). */
function xaAirRaInstsMayStageP(minsts, i, n) {
  if ((i >= n)) {
    return null;
  } else {
    const mi = al_vec_ref(minsts, i);
    const op = al_vec_ref(mi, 0n);
    const fl = al_vec_ref(mi, 4n);
    if ((al_equal(op, "tailcall.clo") ||
      (al_equal(op, "tailcall.rt") &&
        ((!((fl & 1n) === 0n)) || al_truthy(xaAirRaUsesHasUnfixedP(al_vec_ref(mi, 1n))))) ||
      (al_equal(op, "trap") && (!((fl & 1n) === 0n))) ||
      al_equal(op, "call.clo") ||
      (al_equal(op, "call.rt") && al_truthy(xaAirRaUsesHasUnfixedP(al_vec_ref(mi, 1n)))) ||
      al_equal(op, "h.mv.call") ||
      al_equal(op, "h.arena.exit") ||
      al_equal(op, "h.clo.new") ||
      al_equal(op, "l.alloc") ||
      al_equal(op, "l.alloc.fill"))) {
      return true;
    } else {
      return xaAirRaInstsMayStageP(minsts, al_wrap((i + 1n)), n);
    }
  }
}

/** Scans all MIR blocks to detect whether any instruction requires backend argument/call staging. */
function xaAirRaBlksMayStageP(blks, i, n) {
  if ((i >= n)) {
    return null;
  } else {
    const minsts = al_vec_ref(al_vec_ref(blks, i), 4n);
    if (al_truthy(xaAirRaInstsMayStageP(minsts, 0n, al_len(minsts)))) {
      return true;
    } else {
      return xaAirRaBlksMayStageP(blks, al_wrap((i + 1n)), n);
    }
  }
}

/** Returns true if the MIR function contains ops that may stage through root-reserved areas. */
function xaAirRaMfnMayStageP(mfn) {
  const blks = al_vec_ref(mfn, 3n);
  return xaAirRaBlksMayStageP(blks, 0n, al_len(blks));
}

/** True when no vreg used by minsts[i..n) is live into the block (each use reads a value defined earlier in it). */
function xaAirRaMinstsNoLiveInP(minsts, i, n, defs) {
  if ((i >= n)) {
    return true;
  } else {
    const mi = al_vec_ref(minsts, i);
    if (al_truthy(xaAirRaOpndsDefinedP(al_vec_ref(mi, 1n), defs))) {
      return xaAirRaMinstsNoLiveInP(minsts, al_wrap((i + 1n)), n, xaAirRaOpndsAddDefs(al_vec_ref(mi, 2n), defs));
    } else {
      return null;
    }
  }
}

/** True when every operand's vreg is in the `defs` set. */
function xaAirRaOpndsDefinedP(opnds, defs) {
  if ((opnds === null)) {
    return true;
  } else if (defs.has(al_vec_ref(head(opnds), 1n))) {
    return xaAirRaOpndsDefinedP(tail(opnds), defs);
  } else {
    return null;
  }
}

/** Adds every operand's vreg to the `defs` set. */
function xaAirRaOpndsAddDefs(opnds, defs) {
  if ((opnds === null)) {
    return defs;
  } else {
    return xaAirRaOpndsAddDefs(tail(opnds), mapPut(defs, al_vec_ref(head(opnds), 1n), true));
  }
}

/**
 * A non-entry, non-handler cold block with no successors, parameters or live-in vregs (an error exit such as a
 * never-returning runtime call then `ret nil`, or a bare `trap`): moving it to the end lengthens no live interval.
 */
function xaAirRaSinkableExitP(blk, bid, coldV) {
  return (
    (!(bid === 0n))
      ? (
        (al_vec_ref(blk, 5n) === null)
          ? (
            (al_vec_ref(blk, 3n) === null)
              ? (
                (!(al_truthy(al_vec_ref(blk, 7n))))
                  ? (
                    al_truthy(al_vec_ref(coldV, bid))
                      ? (() => {
                        const minsts = al_vec_ref(blk, 4n);
                        return xaAirRaMinstsNoLiveInP(minsts, 0n, al_len(minsts), new Map());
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
  );
}

/** Stable partition of a block order into the kept blocks followed by the sinkable exit blocks. */
function xaAirRaSinkExitsLoop(ord, blks, coldV, keep, sink) {
  if ((ord === null)) {
    if ((sink === null)) {
      return reverse(keep);
    } else {
      return xaAppendFast(reverse(keep), reverse(sink));
    }
  } else {
    const bid = head(ord);
    if (al_truthy(xaAirRaSinkableExitP(al_vec_ref(blks, bid), bid, coldV))) {
      return xaAirRaSinkExitsLoop(tail(ord), blks, coldV, keep, cons(bid, sink));
    } else {
      return xaAirRaSinkExitsLoop(tail(ord), blks, coldV, cons(bid, keep), sink);
    }
  }
}

/**
 * RA/emission block order: reverse postorder with use-free cold exits last (their calls leave hot intervals) and cold
 * traps reading live values right after their only predecessor (e.g. a failed parameter guard ends its live range).
 */
function xaAirRaLinOrder(mfn) {
  const blks = al_vec_ref(mfn, 3n);
  const coldV = xaAirRaRpoColdVecLoop(blks, 0n, al_len(blks), null);
  const ord0 = xaAirRaSinkExitsLoop(xaAirRaRpoOrderCv(mfn, coldV), blks, coldV, null, null);
  const cands = xaAirRaTrapCands(ord0, blks, coldV, null);
  if ((cands === null)) {
    return ord0;
  } else {
    const nb = al_len(blks);
    const want = xaAirRaLivWlInit(cands, nb);
    const preds = xaAirRaUniquePredsLoop(blks, 0n, nb, want, new Map());
    const e0 = xaAirRaBsetNew(nb);
    const hm = xaAirRaTrapHoistMap(ord0, blks, want, preds, coldV, e0, e0, new Map(), 0n);
    if ((al_vec_ref(hm, 0n) === 0n)) {
      return ord0;
    } else {
      return xaAirRaHoistTrapsLoop(ord0, al_vec_ref(hm, 1n), al_vec_ref(hm, 2n), al_vec_ref(hm, 3n), null);
    }
  }
}

/**
 * Maps each block id of the block set `want` (xa-air-ra-bset-new) to its only predecessor, or -1 when it has several
 * (from every block's successor list).
 */
function xaAirRaUniquePredsLoop(blks, i, n, want, m) {
  if ((i >= n)) {
    return m;
  } else {
    return xaAirRaUniquePredsLoop(blks, al_wrap((i + 1n)), n, want, xaAirRaUniquePredsSuccs(al_vec_ref(al_vec_ref(blks, i), 5n), i, n, want, m));
  }
}

/**
 * Records predecessor `p` for each successor in `succs` that is a block id below `n` in the block set `want` (a second
 * distinct predecessor turns the entry into -1).
 */
function xaAirRaUniquePredsSuccs(succs, p, n, want, m) {
  if ((succs === null)) {
    return m;
  } else {
    const s = head(succs);
    if ((!((s >= 0n) && (s < n) && al_truthy(xaAirRaBsetHas(want, s))))) {
      return xaAirRaUniquePredsSuccs(tail(succs), p, n, want, m);
    } else {
      const cur = (m.get(s) ?? null);
      return xaAirRaUniquePredsSuccs(tail(succs), p, n, want, ((cur === null) ? mapPut(m, s, p) : ((cur === p) ? m : mapPut(m, s, -1n))));
    }
  }
}

/**
 * The blocks of `ord` passing the predecessor-independent tests of xa-air-ra-hoistable-trap-p (cold `trap` exits
 * without successors, parameters or handler role), consed onto `acc`.
 */
function xaAirRaTrapCands(ord, blks, coldV, acc) {
  if ((ord === null)) {
    return acc;
  } else {
    const bid = head(ord);
    const blk = al_vec_ref(blks, bid);
    const minsts = al_vec_ref(blk, 4n);
    const nm = al_len(minsts);
    return xaAirRaTrapCands(tail(ord), blks, coldV, (
      ((!(bid === 0n)) &&
        (nm > 0n) &&
        al_truthy(al_vec_ref(coldV, bid)) &&
        (al_vec_ref(blk, 5n) === null) &&
        (al_vec_ref(blk, 3n) === null) &&
        (!(al_truthy(al_vec_ref(blk, 7n)))) &&
        al_equal(al_vec_ref(al_vec_ref(minsts, al_wrap((nm - 1n))), 0n), "trap"))
        ? cons(bid, acc)
        : acc
    ));
  }
}

/**
 * A cold `trap` exit reading live-in values, with one predecessor, no successors, parameters or handler role, and
 * no call/safepoint/arena/catch op (flags 243): moving it after its predecessor makes no interval cross a call.
 */
function xaAirRaHoistableTrapP(blk, bid, preds, coldV) {
  const minsts = al_vec_ref(blk, 4n);
  const nm = al_len(minsts);
  const tm = ((nm > 0n) ? al_vec_ref(minsts, al_wrap((nm - 1n))) : null);
  const p = (preds.get(bid) ?? null);
  return (
    (!(bid === 0n))
      ? (
        (!(tm === null))
          ? (
            al_equal(al_vec_ref(tm, 0n), "trap")
              ? (
                (al_vec_ref(blk, 5n) === null)
                  ? (
                    (al_vec_ref(blk, 3n) === null)
                      ? (
                        (!(al_truthy(al_vec_ref(blk, 7n))))
                          ? (
                            al_truthy(al_vec_ref(coldV, bid))
                              ? (
                                numberp(p) &&
                                (
                                  al_bool((p >= 0n)) &&
                                  (
                                    al_bool((!(al_truthy(xaAirRaMinstsFlagP(minsts, 0n, nm, 243n))))) &&
                                    al_bool((!(al_truthy(xaAirRaMinstsNoLiveInP(minsts, 0n, nm, new Map())))))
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
}

/** True when some MIR instruction in minsts[i..n) has a bit of `mask` set in its flags. */
function xaAirRaMinstsFlagP(minsts, i, n, mask) {
  if ((i >= n)) {
    return null;
  } else if ((!((al_vec_ref(al_vec_ref(minsts, i), 4n) & mask) === 0n))) {
    return true;
  } else {
    return xaAirRaMinstsFlagP(minsts, al_wrap((i + 1n)), n, mask);
  }
}

/**
 * Hoisted trap blocks of `ord` as `(vec k hs ps pm)`: their count `k`, their block set `hs`, the block set `ps` of the
 * predecessors to place traps right after and, per such predecessor, the traps (`pm`); only the candidate blocks of the
 * block set `want` (xa-air-ra-trap-cands) can pass xa-air-ra-hoistable-trap-p.
 */
function xaAirRaTrapHoistMap(ord, blks, want, preds, coldV, hs, ps, pm, k) {
  if ((ord === null)) {
    return [k, hs, ps, pm];
  } else {
    const bid = head(ord);
    if ((al_truthy(xaAirRaBsetHas(want, bid)) &&
      al_truthy(xaAirRaHoistableTrapP(al_vec_ref(blks, bid), bid, preds, coldV)))) {
      const p = (preds.get(bid) ?? null);
      return xaAirRaTrapHoistMap(tail(ord), blks, want, preds, coldV, xaAirRaBsetAdd(hs, bid), (al_truthy(xaAirRaBsetHas(ps, p)) ? ps : xaAirRaBsetAdd(ps, p)), mapPut(pm, p, cons(bid, (pm.get(p) ?? null))), al_wrap((k + 1n)));
    } else {
      return xaAirRaTrapHoistMap(tail(ord), blks, want, preds, coldV, hs, ps, pm, k);
    }
  }
}

/**
 * Rebuilds the block order without the hoisted traps (block set `hs`), placing each predecessor's traps (`pm`, keyed
 * by the block set `ps`) right after it.
 */
function xaAirRaHoistTrapsLoop(ord, hs, ps, pm, acc) {
  if ((ord === null)) {
    return reverse(acc);
  } else {
    const bid = head(ord);
    if (al_truthy(xaAirRaBsetHas(hs, bid))) {
      return xaAirRaHoistTrapsLoop(tail(ord), hs, ps, pm, acc);
    } else {
      const hl = (al_truthy(xaAirRaBsetHas(ps, bid)) ? (pm.get(bid) ?? null) : null);
      return xaAirRaHoistTrapsLoop(tail(ord), hs, ps, pm, ((hl === null) ? cons(bid, acc) : xaAppendFast(hl, cons(bid, acc))));
    }
  }
}

/** Main full linear-scan register allocator: runs RPO, liveness (with fast-mode DoS fallback), intervals, allocation, and frame finalization. */
function xaAirRaAllocateOpts(mfn, target, needMovesP) {
  if (al_truthy(xaAirRaSingleBlkP(mfn))) {
    const order = [0n];
    const emptyV = xaAirListToVec([null]);
    const ivinfo = xaAirRaBuildIntervalsTgt(mfn, order, emptyV, emptyV, true, target);
    const ivs = xaAirRaPreferEntryParams(xaAirRaIvinfoIvs(ivinfo), mfn, target);
    const sortedIvs = xaAirRaSort(ivs, sym("iv-start"));
    const clobMap = xaAirRaClobMapWithSoft(xaAirRaIvinfoClobMap(ivinfo), xaAirRaIvinfoSoft(ivinfo));
    const allowGcP = xaAirRaAllowGcSpillP(mfn, null, xaAirRaIvinfoSafepoints(ivinfo));
    const allowRawRootP = (al_bool((!al_truthy(allowGcP))) && al_bool((!al_truthy(xaAirRaMfnMayStageP(mfn)))));
    const st = xaAirRaLsRun(sortedIvs, xaAirRaLxContext(target, clobMap, allowGcP, allowRawRootP, true, null, sortedIvs), target, null);
    const homes = xaAirRaLxSpillHomesOpt(st, allowGcP, al_bool((!(al_equal(xaAirRaTgtName(target), "aarch64")))));
    return xaAirRaFinalizeFrameAndResUsed(sym("full"), mfn, target, order, ivinfo, ivs, al_vec_ref(homes, 0n), al_vec_ref(homes, 1n), al_vec_ref(homes, 2n), al_vec_ref(homes, 3n), true, needMovesP, al_vec_ref(st, 4n));
  } else {
    const order = xaAirRaLinOrder(mfn);
    const liv = xaAirRaLiveness(mfn, order, 0n);
    if ((!(nth(3n, liv) === null))) {
      return xaAirRaAllocateFastOpts(mfn, target, needMovesP);
    } else {
      const liveIn = nth(0n, liv);
      const liveOut = nth(1n, liv);
      const hasArenaP = ((xaListLen(liv) > 4n) ? nth(4n, liv) : true);
      const ivinfo = xaAirRaBuildIntervalsTgtOpt(mfn, order, liveIn, liveOut, null, target, hasArenaP);
      const ivs = xaAirRaPreferEntryParams(xaAirRaIvinfoIvs(ivinfo), mfn, target);
      const sortedIvs = xaAirRaSort(ivs, sym("iv-start"));
      const clobMap = xaAirRaClobMapWithSoft(xaAirRaIvinfoClobMap(ivinfo), xaAirRaIvinfoSoft(ivinfo));
      const allowGcP = xaAirRaAllowGcSpillP(mfn, true, xaAirRaIvinfoSafepoints(ivinfo));
      const allowRawRootP = (al_bool((!al_truthy(allowGcP))) && al_bool((!al_truthy(xaAirRaMfnMayStageP(mfn)))));
      const st = xaAirRaLsRun(sortedIvs, xaAirRaLxLoopCx(
        xaAirRaLxContext(target, clobMap, allowGcP, allowRawRootP, true, xaAirRaLxRawPressure(sortedIvs, target, allowRawRootP, order, al_vec_ref(mfn, 3n), xaAirRaIvinfoBlkSpans(ivinfo)), sortedIvs),
        target,
        order,
        al_vec_ref(mfn, 3n),
        xaAirRaIvinfoBlkSpans(ivinfo),
        al_len(al_vec_ref(mfn, 2n)),
        sortedIvs
      ), target, [sym("lazy"), order, al_vec_ref(mfn, 3n), al_vec_ref(mfn, 2n)]);
      const homes = xaAirRaLxSpillHomesOpt(st, allowGcP, al_bool((!(al_equal(xaAirRaTgtName(target), "aarch64")))));
      return xaAirRaFinalizeFrameAndResLive(sym("full"), mfn, target, order, ivinfo, ivs, al_vec_ref(homes, 0n), al_vec_ref(homes, 1n), al_vec_ref(homes, 2n), al_vec_ref(homes, 3n), null, needMovesP, al_vec_ref(st, 4n), liveIn);
    }
  }
}

/** Full linear-scan register allocator entry point with move-list generation enabled. */
function xaAirRaAllocate(mfn, target) {
  return xaAirRaAllocateOpts(mfn, target, true);
}

/**
 * True when an `h.const` operand is a cheap immutable constant one instruction materializes on `tname`: nil, a small
 * fixnum (imm32 on x86-64, movz/movn on AArch64), or on x86-64 a 1-insn RIP-relative global (`imm-t`, `imm-sym`, `""`).
 */
function xaAirRaRematImmP(a, tname) {
  if ((!pairp(a))) {
    return null;
  } else if (al_eq(head(a), sym("imm-nil"))) {
    return true;
  } else if ((al_equal(tname, "x86-64") &&
    (al_eq(head(a), sym("imm-t")) ||
      al_eq(head(a), sym("imm-sym")) ||
      (al_eq(head(a), sym("imm-str")) &&
        pairp(tail(a)) &&
        stringp(nth(1n, a)) &&
        (al_len(nth(1n, a)) === 0n))))) {
    return true;
  } else if ((al_eq(head(a), sym("imm-i")) && pairp(tail(a)) && numberp(nth(1n, a)))) {
    const n = nth(1n, a);
    if (al_equal(tname, "x86-64")) {
      return (al_bool((n >= -268435456n)) && al_bool((n < 268435456n)));
    } else {
      return (al_bool((n >= -8192n)) && al_bool((n < 8192n)));
    }
  } else {
    return null;
  }
}

/** True when adjacent x86-64 AIR-L instructions `ins` and `ins2` form a fusible `l.mul`+`l.umulh`/`l.mulh` pair. */
// local
function xaAirRaRematMulPairP(op, args, ins2) {
  const op2 = al_str(xaAirInstOp(ins2));
  const a2 = xaAirInstArgs(ins2);
  return (
    (
      (al_equal(op, "l.mul") && (al_equal(op2, "l.umulh") || al_equal(op2, "l.mulh"))) ||
      ((al_equal(op, "l.umulh") || al_equal(op, "l.mulh")) && al_equal(op2, "l.mul"))
    ) &&
    (
      pairp(args) &&
      (
        pairp(tail(args)) &&
        (
          pairp(a2) &&
          (
            pairp(tail(a2)) &&
            (
              (al_equal(head(args), head(a2)) && al_equal(nth(1n, args), nth(1n, a2))) ||
              (al_equal(head(args), nth(1n, a2)) && al_equal(nth(1n, args), head(a2)))
            )
          )
        )
      )
    )
  );
}

/**
 * Scans one block for rematerializable constant definitions (`name -> inst`) and for names that must stay
 * unsplit (referenced by a fact, pinned `h.refine`, fusible x86-64 `l.mul`+`l.umulh`/`l.mulh` pair, or defined twice).
 */
/** @param {bigint} i @param {bigint} n */
function xaAirRaRematScanInsts(insts, i, n, tname, defs, bad) {
  if ((i >= n)) {
    return [defs, bad];
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const dsts = xaAirInstDsts(ins);
    const args = xaAirInstArgs(ins);
    const pinned = (
      al_equal(op, "h.refine")
        ? true
        : (
          al_equal(tname, "x86-64")
            ? (
              (al_wrap((i + 1n)) < n)
                ? xaAirRaRematMulPairP(op, args, al_vec_ref(insts, al_wrap((i + 1n))))
                : null
            )
            : null
        )
    );
    const bad1 = xaAirRaRematMarkBad(xaAirRaRematFactVars(xaAirInstFacts(ins), null), (al_truthy(pinned) ? xaAirRaRematArgVars(args, null) : null), bad);
    const cand = al_or(
      (
        al_equal(op, "h.const")
          ? (
            pairp(dsts)
              ? (
                (tail(dsts) === null)
                  ? (
                    al_equal(al_str(nth(1n, head(dsts))), "val")
                      ? (pairp(args) ? ((tail(args) === null) ? xaAirRaRematImmP(head(args), tname) : null) : null)
                      : null
                  )
                  : null
              )
              : null
          )
          : null
      ),
      () => al_or(xaAirRaRematF64P(op, dsts, args, tname), () => xaAirRaRematI64P(op, dsts, args, tname))
    );
    const dn = (al_truthy(cand) ? nth(0n, head(dsts)) : null);
    return xaAirRaRematScanInsts(insts, al_wrap((i + 1n)), n, tname, ((al_truthy(cand) && (!defs.has(dn))) ? mapPut(defs, dn, ins) : defs), ((al_truthy(cand) && defs.has(dn)) ? mapPut(bad1, dn, true) : bad1));
  }
}

/** Variable names mentioned by `len-of` facts. */
function xaAirRaRematFactVars(facts, acc) {
  if ((facts === null)) {
    return acc;
  } else if ((pairp(head(facts)) && pairp(tail(head(facts))) && stringp(nth(1n, head(facts))))) {
    return xaAirRaRematFactVars(tail(facts), cons(nth(1n, head(facts)), acc));
  } else {
    return xaAirRaRematFactVars(tail(facts), acc);
  }
}

/** Variable names referenced directly by an operand list. */
function xaAirRaRematArgVars(args, acc) {
  if ((args === null)) {
    return acc;
  } else if ((pairp(head(args)) && al_eq(head(head(args)), sym("var")))) {
    return xaAirRaRematArgVars(tail(args), cons(nth(1n, head(args)), acc));
  } else {
    return xaAirRaRematArgVars(tail(args), acc);
  }
}

/** Adds two name lists to the must-not-split set. */
function xaAirRaRematMarkBad(xs, ys, bad) {
  if ((!(xs === null))) {
    return xaAirRaRematMarkBad(tail(xs), ys, mapPut(bad, head(xs), true));
  } else if ((!(ys === null))) {
    return xaAirRaRematMarkBad(null, tail(ys), mapPut(bad, head(ys), true));
  } else {
    return bad;
  }
}

/** Scans every block, returning `(defs bad)` as in xa-air-ra-remat-scan-insts. */
/** @param {bigint} b @param {bigint} nb */
function xaAirRaRematScanBlks(blocks, b, nb, tname, defs, bad) {
  if ((b >= nb)) {
    return [defs, bad];
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
    const r = xaAirRaRematScanInsts(insts, 0n, al_len(insts), tname, defs, bad);
    return xaAirRaRematScanBlks(blocks, al_wrap((b + 1n)), nb, tname, nth(0n, r), nth(1n, r));
  }
}

/** Names of spilled vregs (stack-slot locations in `loc-map`) that are rematerializable constants. */
/** @param {bigint} i @param {bigint} n */
function xaAirRaRematSpilled(vregs, i, n, locMap, defs, bad, acc) {
  if ((i >= n)) {
    return acc;
  } else {
    const vr = al_vec_ref(vregs, i);
    const nm = al_vec_ref(vr, 1n);
    const loc = (locMap.get(al_vec_ref(vr, 0n)) ?? null);
    return xaAirRaRematSpilled(vregs, al_wrap((i + 1n)), n, locMap, defs, bad, (
      (al_truthy(xaAirRaAnySlotP(loc)) && defs.has(nm) && (!bad.has(nm)))
        ? mapPut(acc, nm, true)
        : acc
    ));
  }
}

/** Rewrites the variables of an edge-argument list through the clone map `cm` (name -> clone name). */
function xaAirRaRematSubstVars(args, cm, acc) {
  if ((args === null)) {
    return reverse(acc);
  } else {
    const a = head(args);
    return xaAirRaRematSubstVars(tail(args), cm, cons(
      (
        (pairp(a) && al_eq(head(a), sym("var")) && cm.has(nth(1n, a)))
          ? [sym("var"), (cm.get(nth(1n, a)) ?? null)]
          : a
      ),
      acc
    ));
  }
}

/** Rewrites a `blk-ref` operand's edge arguments through the clone map. */
function xaAirRaRematSubstBlkref(r, cm) {
  if ((pairp(r) && al_eq(head(r), sym("blk-ref")))) {
    return [sym("blk-ref"), nth(1n, r), xaAirRaRematSubstVars(nth(2n, r), cm, null)];
  } else {
    return r;
  }
}

/** Rewrites one operand list, replacing references to split names by the clone names in `cm` (name -> clone). */
function xaAirRaRematSubstArgs(args, cm, acc) {
  if ((args === null)) {
    return reverse(acc);
  } else {
    const a = head(args);
    const na = ((!pairp(a)) ? a : ((al_eq(head(a), sym("var")) && cm.has(nth(1n, a))) ? [sym("var"), (cm.get(nth(1n, a)) ?? null)] : (al_eq(head(a), sym("blk-ref")) ? xaAirRaRematSubstBlkref(a, cm) : (al_eq(head(a), sym("sw-arm")) ? [sym("sw-arm"), nth(1n, a), xaAirRaRematSubstBlkref(nth(2n, a), cm)] : a))));
    return xaAirRaRematSubstArgs(tail(args), cm, cons(na, acc));
  }
}

/**
 * For the split names referenced by `args`, emits one fresh clone of each constant onto `acc` (reversed instruction
 * list) and returns `(acc clone-map taken)`.
 */
function xaAirRaRematClones(vns, split, defs, valtbl, taken, acc, cm) {
  if ((vns === null)) {
    return [acc, cm, taken];
  } else if (((!split.has(head(vns))) || cm.has(head(vns)))) {
    return xaAirRaRematClones(tail(vns), split, defs, valtbl, taken, acc, cm);
  } else {
    const vn = head(vns);
    const ci = (defs.get(vn) ?? null);
    const nn = xaAirRaRematFresh(vn, 0n, valtbl, taken);
    const clone = xaAirMkInst(
      [[nn, nth(1n, head(xaAirInstDsts(ci)))]],
      xaAirInstOp(ci),
      xaAirInstArgs(ci),
      xaAirInstFacts(ci),
      xaAirInstSrc(ci),
      xaAirInstAttrs(ci)
    );
    return xaAirRaRematClones(tail(vns), split, defs, valtbl, mapPut(taken, nn, true), cons(clone, acc), mapPut(cm, vn, nn));
  }
}

/** Fresh clone name `vn_rmK` absent from the value table and from names already taken. */
/** @param {bigint} k */
function xaAirRaRematFresh(vn, k, valtbl, taken) {
  const cand = (vn + ("_rm" + numberToString(k)));
  if ((valtbl.has(cand) || taken.has(cand))) {
    return xaAirRaRematFresh(vn, al_wrap((k + 1n)), valtbl, taken);
  } else {
    return cand;
  }
}

/** All variable names referenced by an operand list, including edge arguments and switch arms (worklist walk). */
function xaAirRaRematAllVars(args, acc) {
  if ((args === null)) {
    return acc;
  } else {
    const a = head(args);
    if ((!pairp(a))) {
      return xaAirRaRematAllVars(tail(args), acc);
    } else if (al_eq(head(a), sym("var"))) {
      return xaAirRaRematAllVars(tail(args), cons(nth(1n, a), acc));
    } else if (al_eq(head(a), sym("blk-ref"))) {
      return xaAirRaRematAllVars(xaAppendFast(nth(2n, a), tail(args)), acc);
    } else if (al_eq(head(a), sym("sw-arm"))) {
      return xaAirRaRematAllVars(cons(nth(2n, a), tail(args)), acc);
    } else {
      return xaAirRaRematAllVars(tail(args), acc);
    }
  }
}

/**
 * Splits one block: drops the split constants' original definitions and clones them before every use.
 * Returns `(new-insts-vec new-term taken)`.
 */
/** @param {bigint} i @param {bigint} n */
function xaAirRaRematBlkInsts(insts, i, n, term, split, defs, valtbl, taken, acc) {
  if ((i >= n)) {
    const r = xaAirRaRematClones(xaAirRaRematAllVars(xaAirTermArgs(term), null), split, defs, valtbl, taken, acc, new Map());
    return [
      xaAirListToVec(reverse(nth(0n, r))),
      (
        (al_len(nth(1n, r)) === 0n)
          ? term
          : xaAirMkTerm(
            xaAirTermOp(term),
            xaAirRaRematSubstArgs(xaAirTermArgs(term), nth(1n, r), null),
            xaAirTermSrc(term),
            xaAirTermAttrs(term)
          )
      ),
      nth(2n, r)
    ];
  } else {
    const ins = al_vec_ref(insts, i);
    const dsts = xaAirInstDsts(ins);
    const self = (pairp(dsts) && (al_bool((tail(dsts) === null)) && al_bool(split.has(nth(0n, head(dsts))))));
    if (al_truthy(self)) {
      return xaAirRaRematBlkInsts(insts, al_wrap((i + 1n)), n, term, split, defs, valtbl, taken, acc);
    } else {
      const args = xaAirInstArgs(ins);
      const r = xaAirRaRematClones(xaAirRaRematAllVars(args, null), split, defs, valtbl, taken, acc, new Map());
      const nins = (
        (al_len(nth(1n, r)) === 0n)
          ? ins
          : xaAirMkInst(
            dsts,
            xaAirInstOp(ins),
            xaAirRaRematSubstArgs(args, nth(1n, r), null),
            xaAirInstFacts(ins),
            xaAirInstSrc(ins),
            xaAirInstAttrs(ins)
          )
      );
      return xaAirRaRematBlkInsts(insts, al_wrap((i + 1n)), n, term, split, defs, valtbl, nth(2n, r), cons(nins, nth(0n, r)));
    }
  }
}

/** Splits every block of a function. */
/** @param {bigint} b @param {bigint} nb */
function xaAirRaRematBlks(blocks, b, nb, split, defs, valtbl, taken, acc) {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const r = xaAirRaRematBlkInsts(insts, 0n, al_len(insts), xaAirBlkTerm(blk), split, defs, valtbl, taken, null);
    return xaAirRaRematBlks(blocks, al_wrap((b + 1n)), nb, split, defs, valtbl, nth(2n, r), cons(
      xaAirMkBlk(
        xaAirBlkId(blk),
        xaAirBlkName(blk),
        xaAirBlkParams(blk),
        nth(0n, r),
        nth(1n, r),
        xaAirBlkAttrs(blk)
      ),
      acc
    ));
  }
}

/**
 * Rematerialization rewrite of AIR-L function `air-fn` after allocation `ra-res` of its MIR `mfn` on `target`:
 * returns the split function when spilled remat constants (or x86-64 split-reg `(l.val.bits fix)` copies in
 * `i64`-spilling arena-free loops) fit the retry cost bound xa-air-ra-remat-vregs-per-slot, else nil.
 */
function xaAirRaRematFn(airFn, mfn, raRes, target) {
  const vregs = al_vec_ref(mfn, 2n);
  const locMap = xaAirRaResLocMap(raRes);
  if ((!(al_truthy(xaAirRaRematAnyValSlotP(vregs, 0n, al_len(vregs), locMap))))) {
    return null;
  } else {
    const blocks = xaAirFnBlocks(airFn);
    const nb = al_len(blocks);
    const tname = xaAirRaTgtName(target);
    const sc = xaAirRaRematScanBlks(blocks, 0n, nb, tname, new Map(), new Map());
    const split0 = (
      (al_len(nth(0n, sc)) === 0n)
        ? new Map()
        : xaAirRaRematSpilled(vregs, 0n, al_len(vregs), locMap, nth(0n, sc), nth(1n, sc), new Map())
    );
    const bi0 = xaAirFnBlkidx(airFn);
    const bmap = ((mapp(bi0) && (al_len(bi0) === nb)) ? bi0 : xaAirRaBridgeBlkMapLoop(blocks, 0n, nb, new Map()));
    const hasLoop = xaAirOptLicmHasRetreatP(blocks, 0n, nb, bmap);
    const aug = (
      (al_equal(tname, "x86-64") && al_truthy(hasLoop))
        ? xaAirRaRematVbX64(blocks, nb, xaAirFnValtbl(airFn), vregs, locMap, nth(0n, sc), nth(1n, sc), split0)
        : cons(nth(0n, sc), split0)
    );
    const defs = head(aug);
    const split1 = tail(aug);
    const split = ((al_len(split1) === 0n) ? split1 : xaAirRaRematFilterI64(blocks, nb, defs, split1));
    const ns = al_len(split);
    const nv = al_len(vregs);
    const capOk = (
      (ns > 0n)
        ? (
          (nv <= al_wrap((xaAirRaRematVregsPerSlot() * ns)))
            ? true
            : (al_truthy(hasLoop) ? (al_bool((nv <= 2048n)) && al_bool((nv <= al_wrap((1024n * ns))))) : null)
        )
        : null
    );
    if ((!al_truthy(capOk))) {
      return null;
    } else {
      return xaAirOptRebuildFn(
        airFn,
        xaAirRaRematBlks(blocks, 0n, nb, split, defs, xaAirFnValtbl(airFn), new Map(), null)
      );
    }
  }
}

/** Cost bound of the spill-driven retry (max vregs per remat slot so large single-spill functions skip doubling RA time). */
/** @returns {bigint} */
function xaAirRaRematVregsPerSlot() {
  return 48n;
}

/** True when some `val`, `f64`, or `i64` vreg was given a stack slot (the kinds a rematerializable constant can be). */
/** @param {bigint} i @param {bigint} n */
function xaAirRaRematAnyValSlotP(vregs, i, n, locMap) {
  if ((i >= n)) {
    return null;
  } else if (al_truthy((() => {
    const rep = al_vec_ref(al_vec_ref(vregs, i), 2n);
    return (
      (al_equal(rep, "val") || al_equal(rep, "f64") || al_equal(rep, "i64"))
        ? xaAirRaAnySlotP((locMap.get(al_vec_ref(al_vec_ref(vregs, i), 0n)) ?? null))
        : null
    );
  })())) {
    return true;
  } else {
    return xaAirRaRematAnyValSlotP(vregs, al_wrap((i + 1n)), n, locMap);
  }
}

/** True when the rematerialized allocation `ra1` is no worse than `ra0`: a frame no larger (fewer slots). */
function xaAirRaRematBetterP(ra0, ra1) {
  return al_bool((xaAirRaResTotalFrameBytes(ra1) <= xaAirRaResTotalFrameBytes(ra0)));
}

/**
 * True for AIR-L calls and the region/safepoint ops that stay `h.*` after lowering, across which a live `val` needs a
 * root register or a GC slot. A heuristic only: cloning a constant is correct wherever its uses are. The inline
 * `l.alloc` fast path keeps registers (its slow path saves them through the RA save plan).
 */
function xaAirRaRematSpOpP(op) {
  if ((al_len(op) < 4n)) {
    return null;
  } else if ((al_at(op, 0n) === 99n)) {
    return (al_bool((al_at(op, 1n) === 97n)) && al_bool((al_at(op, 2n) === 108n)));
  } else if ((al_at(op, 0n) === 104n)) {
    return (al_equal(op, "h.arena.exit") || (al_equal(op, "h.catch.exit") || al_equal(op, "h.mv.call")));
  } else {
    return null;
  }
}

/** Marks a list of variable names into unique `!map` `bad`. */
// local
/** @param {ReadonlyMap<unknown, unknown>} bad @unique bad: !map, -> !map @returns {ReadonlyMap<unknown, unknown>} */
function xaAirRaRematMarkBadU(xs, ys, bad) {
  if (pairp(xs)) {
    return xaAirRaRematMarkBadU(tail(xs), ys, mapPut(bad, head(xs), true));
  } else if (pairp(ys)) {
    return xaAirRaRematMarkBadU(null, tail(ys), mapPut(bad, head(ys), true));
  } else {
    return bad;
  }
}

/**
 * Fused single-pass pre-split scanner: collects remat `defs`, `bad`, `(b . k)` safepoint `defpos`, per-block safepoint
 * `totals` (`!i64-vec`), and `any-sp` in one pass over all blocks with zero persistent HAMT churn.
 */
// local
/** @param {readonly unknown[]} blocks @param {bigint} b @param {bigint} nb @param {bigint} i @param {bigint} ni @param {bigint} k @param {ReadonlyMap<unknown, unknown>} defs @param {ReadonlyMap<unknown, unknown>} bad @param {ReadonlyMap<unknown, unknown>} defpos @param {bigint[]} totals @unique defs: !map, bad: !map, defpos: !map, totals: !i64-vec */
function xaAirRaRematPreScan(blocks, b, nb, i, insts, ni, k, tname, defs, bad, defpos, totals, anySp) {
  if ((i < ni)) {
    const ins = al_vec_ref(insts, i);
    const op0 = xaAirInstOp(ins);
    const op = (stringp(op0) ? op0 : al_str(op0));
    const dsts = xaAirInstDsts(ins);
    const args = xaAirInstArgs(ins);
    const pinned = al_equal(op, "h.refine");
    const fvars = xaAirRaRematFactVars(xaAirInstFacts(ins), null);
    const pvars = (al_truthy(pinned) ? xaAirRaRematArgVars(args, null) : null);
    const cand = al_or(
      (
        al_equal(op, "h.const")
          ? (
            pairp(dsts)
              ? (
                (tail(dsts) === null)
                  ? (
                    al_truthy((() => {
                      const dt = nth(1n, head(dsts));
                      return al_equal((stringp(dt) ? dt : al_str(dt)), "val");
                    })())
                      ? (pairp(args) ? ((tail(args) === null) ? xaAirRaRematImmP(head(args), tname) : null) : null)
                      : null
                  )
                  : null
              )
              : null
          )
          : null
      ),
      () => xaAirRaRematF64P(op, dsts, args, tname)
    );
    const dn = (al_truthy(cand) ? nth(0n, head(dsts)) : null);
    const dup = (al_truthy(cand) ? al_bool(defs.has(dn)) : null);
    const sp = xaAirRaRematSpOpP(op);
    const nk = (al_truthy(sp) ? al_wrap((k + 1n)) : k);
    return xaAirRaRematPreScan(blocks, b, nb, al_wrap((i + 1n)), insts, ni, nk, tname, ((al_truthy(cand) && (!al_truthy(dup))) ? mapPut(defs, dn, ins) : defs), (() => {
      const b1 = (((fvars === null) && (pvars === null)) ? bad : xaAirRaRematMarkBadU(fvars, pvars, bad)); // !unique
      if (al_truthy(dup)) {
        return mapPut(b1, dn, true);
      } else {
        return b1;
      }
    })(), (
      (al_truthy(cand) && (!al_truthy(dup)))
        ? mapPut(defpos, dn, cons(al_wrap((b - 1n)), k))
        : defpos
    ), totals, (al_truthy(anySp) ? anySp : sp));
  } else if ((b >= nb)) {
    return [defs, bad, defpos, ((b > 0n) ? i64VecSet(totals, al_wrap((b - 1n)), k) : totals), anySp];
  } else {
    const is = xaAirBlkInsts(al_vec_ref(blocks, b));
    return xaAirRaRematPreScan(blocks, al_wrap((b + 1n)), nb, 0n, is, al_len(is), 0n, tname, defs, bad, defpos, ((b > 0n) ? i64VecSet(totals, al_wrap((b - 1n)), k) : totals), anySp);
  }
}

/** Adds to unique `!map` `split` every candidate variable in a flat `blk-ref` edge argument list. */
// local
/** @param {bigint} b @param {bigint} k @param {bigint[]} totals @param {ReadonlyMap<unknown, unknown>} split @unique split: !map, -> !map @returns {ReadonlyMap<unknown, unknown>} */
function xaAirRaRematSpBargsU(args, b, k, defpos, totals, bad, split) {
  if ((args === null)) {
    return split;
  } else {
    const a = head(args);
    if ((pairp(a) && al_eq(head(a), sym("var")))) {
      const vn = nth(1n, a);
      const dp = (defpos.get(vn) ?? null);
      const cross = (
        (!(dp === null))
          ? (
            (!bad.has(vn))
              ? (
                (head(dp) === b)
                  ? al_bool((k > tail(dp)))
                  : (al_bool((k > 0n)) || al_bool((al_vec_ref(totals, head(dp)) > tail(dp))))
              )
              : null
          )
          : null
      );
      return xaAirRaRematSpBargsU(tail(args), b, k, defpos, totals, bad, (al_truthy(cross) ? mapPut(split, vn, true) : split));
    } else {
      return xaAirRaRematSpBargsU(tail(args), b, k, defpos, totals, bad, split);
    }
  }
}

/** Adds to unique `!map` `split` every candidate variable referenced in operand list `args` across a safepoint. */
// local
/** @param {bigint} b @param {bigint} k @param {bigint[]} totals @param {ReadonlyMap<unknown, unknown>} split @unique split: !map, -> !map @returns {ReadonlyMap<unknown, unknown>} */
function xaAirRaRematSpArgsU(args, b, k, defpos, totals, bad, split) {
  if ((args === null)) {
    return split;
  } else {
    const a = head(args);
    const tag = (pairp(a) ? head(a) : null);
    if (al_eq(tag, sym("var"))) {
      const vn = nth(1n, a);
      const dp = (defpos.get(vn) ?? null);
      const cross = (
        (!(dp === null))
          ? (
            (!bad.has(vn))
              ? (
                (head(dp) === b)
                  ? al_bool((k > tail(dp)))
                  : (al_bool((k > 0n)) || al_bool((al_vec_ref(totals, head(dp)) > tail(dp))))
              )
              : null
          )
          : null
      );
      return xaAirRaRematSpArgsU(tail(args), b, k, defpos, totals, bad, (al_truthy(cross) ? mapPut(split, vn, true) : split));
    } else if (al_eq(tag, sym("blk-ref"))) {
      return xaAirRaRematSpArgsU(tail(args), b, k, defpos, totals, bad, xaAirRaRematSpBargsU(nth(2n, a), b, k, defpos, totals, bad, split));
    } else if ((al_eq(tag, sym("sw-arm")) && pairp(nth(2n, a)) && al_eq(head(nth(2n, a)), sym("blk-ref")))) {
      return xaAirRaRematSpArgsU(tail(args), b, k, defpos, totals, bad, xaAirRaRematSpBargsU(nth(2n, nth(2n, a)), b, k, defpos, totals, bad, split));
    } else {
      return xaAirRaRematSpArgsU(tail(args), b, k, defpos, totals, bad, split);
    }
  }
}

/** Pass 2 over all blocks using `!map` `split` and O(1) `i64-vec` `totals`. */
// local
/** @param {readonly unknown[]} blocks @param {bigint} b @param {bigint} nb @param {bigint} i @param {bigint} ni @param {bigint} k @param {bigint[]} totals @param {ReadonlyMap<unknown, unknown>} split @unique split: !map, -> !map @returns {ReadonlyMap<unknown, unknown>} */
function xaAirRaRematSpSplitU(blocks, b, nb, i, insts, ni, term, k, defpos, totals, bad, split) {
  if ((i < ni)) {
    const ins = al_vec_ref(insts, i);
    const op0 = xaAirInstOp(ins);
    const op = (stringp(op0) ? op0 : al_str(op0));
    return xaAirRaRematSpSplitU(blocks, b, nb, al_wrap((i + 1n)), insts, ni, term, (al_truthy(xaAirRaRematSpOpP(op)) ? al_wrap((k + 1n)) : k), defpos, totals, bad, xaAirRaRematSpArgsU(xaAirInstArgs(ins), al_wrap((b - 1n)), k, defpos, totals, bad, split));
  } else if ((!(term === null))) {
    return xaAirRaRematSpSplitU(blocks, b, nb, 0n, null, 0n, null, 0n, defpos, totals, bad, xaAirRaRematSpArgsU(xaAirTermArgs(term), al_wrap((b - 1n)), k, defpos, totals, bad, split));
  } else if ((b >= nb)) {
    return split;
  } else {
    const blk = al_vec_ref(blocks, b);
    const is = xaAirBlkInsts(blk);
    return xaAirRaRematSpSplitU(blocks, al_wrap((b + 1n)), nb, 0n, is, al_len(is), xaAirBlkTerm(blk), 0n, defpos, totals, bad, split);
  }
}

/**
 * Pre-allocation rematerialization: clones every cheap constant whose value is live across a call or safepoint at
 * its uses (where it would otherwise occupy a root register or a GC slot; for an `f64` constant only on x86-64, which
 * has no callee-saved FP register, xa-air-ra-remat-presplit-keep), so the common case needs no second
 * allocation, after marking x86-64 loop-exit call blocks cold (xa-air-ra-xc-mark-exit-calls). Returns the function
 * unchanged when neither applies.
 */
function xaAirRaRematPresplit(airFn0, target) {
  const airFn = xaAirRaXcMarkExitCalls(airFn0, target);
  const blocks = xaAirFnBlocks(airFn);
  const nb = al_len(blocks);
  const sc = (
    (nb === 0n)
      ? null
      : xaAirRaRematPreScan(blocks, 0n, nb, 0n, null, 0n, 0n, xaAirRaTgtName(target), new Map(), new Map(), new Map(), new Array(al_idx(nb)).fill(0n), null)
  );
  if (((sc === null) || (!(al_truthy(nth(4n, sc)))) || (al_len(nth(0n, sc)) === 0n))) {
    return airFn;
  } else {
    const split = xaAirRaRematPresplitKeepBlks(
      xaAirRaRematSpSplitU(blocks, 0n, nb, 0n, null, 0n, null, 0n, nth(2n, sc), nth(3n, sc), nth(1n, sc), new Map()),
      nth(0n, sc),
      target,
      airFn
    );
    if ((al_len(split) === 0n)) {
      return airFn;
    } else {
      return xaAirOptRebuildFn(
        airFn,
        xaAirRaRematBlks(blocks, 0n, nb, split, nth(0n, sc), xaAirFnValtbl(airFn), new Map(), null)
      );
    }
  }
}

