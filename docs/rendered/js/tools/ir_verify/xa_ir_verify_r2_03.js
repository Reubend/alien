// [Alien pure view (js) | 49 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s) => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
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
function al_map_get_or(m, k, d) { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Helper for AIR negative MIR cases: wraps insts in (xa-air-mir-dump "neg" nil nil ((fn-lbl meta-ngc 80 t insts))) */
// macro
function xavAmirNeg(name, fnLbl, metaNgc, noguard, ...insts) {
  return [sym("cons"), name, [sym("list"), [sym("quote"), sym("xa-air-mir-dump")], "neg", null, null, [sym("list"), [sym("list"), fnLbl, metaNgc, 80n, noguard, [sym("list"), ...insts]]]]];
}

/**
 * Packed slot-13 (`cd`, 56 unsigned bits) R2-03 field accessors, kept outside `fpm` so empty-`fpm` fast paths survive.
 * Layout: bits 0..15 dead, 16..19 mv, 20 clob-spill, 21..36 adr (ex-k56), 37..52 ptr60 (ex-k60), 53..55 k57/k58/k59.
 */
// macro
function xavCdAdr(cd) {
  return [sym("fxand"), [sym("fxshr"), cd, 21n], 65535n];
}

/** Known non-nil non-fixnum GPR mask (ex-fpm key 60, bits 37..52) of packed state slot-13 word `cd`. */
// macro
function xavCdPtr60(cd) {
  return [sym("fxand"), [sym("fxshr"), cd, 37n], 65535n];
}

/** Sticky XMM address-taint bit (ex-fpm key 57, bit 53) of packed state slot-13 word `cd`. */
// macro
function xavCdK57P(cd) {
  return [sym("not"), [sym("fx="), [sym("fxand"), cd, 9007199254740992n], 0n]];
}

/** Sticky profiling-counter address-taint bit (ex-fpm key 58, bit 54) of packed state slot-13 word `cd`. */
// macro
function xavCdK58P(cd) {
  return [sym("not"), [sym("fx="), [sym("fxand"), cd, 18014398509481984n], 0n]];
}

/** Sticky writable-TC-word address-taint bit (ex-fpm key 59, bit 55) of packed state slot-13 word `cd`. */
// macro
function xavCdK59P(cd) {
  return [sym("not"), [sym("fx="), [sym("fxand"), cd, 36028797018963968n], 0n]];
}

/** Function-constant flag (bit 56) enabling `ptr60` / `'nfx-nil` refinement only when the function can consume it. */
// macro
function xavCdNp60P(cd) {
  return [sym("not"), [sym("fx="), [sym("fxand"), cd, 72057594037927936n], 0n]];
}

/** Clear GPR bits `mask` from the `adr` lane (bits 21..36) of packed slot-13 word `cd`. */
// macro
function xavCdClrAdr(cd, mask) {
  return [sym("fxand"), cd, [sym("fxxor"), [sym("fxshl"), mask, 21n], -1n]];
}

/** Clear GPR bits `mask` from the `ptr60` lane (bits 37..52) of packed slot-13 word `cd`. */
// macro
function xavCdClrPtr60(cd, mask) {
  return [sym("fxand"), cd, [sym("fxxor"), [sym("fxshl"), mask, 37n], -1n]];
}

/**
 * True when GPR `r` is proven on every path to hold the exact 64-bit constant 7 (`nil` / raw integer 7, never a heap
 * pointer), stored in bits 16..31 of slot-9 `nfx` (joined by `fxand` at CFG merges).
 */
// macro
function xavNilmP(nfx, r) {
  return [sym("not"), [sym("fx="), [sym("fxand"), [sym("fxshr"), nfx, 16n], [sym("xav-bitm"), r]], 0n]];
}

/** Packed slot-9 (`nfx`) bit for aligned frame slot `roff` in `[-232..-16]` (slots 0..27 in bits 32..59), else 0. */
// local
/** @param {bigint} roff @returns {bigint} */
function xavNilsmBit(roff) {
  if ((((roff & 7n) === 0n) && (roff <= -16n) && (roff >= -232n))) {
    return al_wrap((1n << (al_wrap((32n + (al_wrap((-16n - roff)) >> 3n))) & 63n)));
  } else {
    return 0n;
  }
}

/** True when aligned frame slot `[rbp + roff]` is proven on every path to hold exact constant 7 (`nilsm` bits 32..59). */
/** @param {bigint} nfx @param {bigint} roff @returns {boolean} */
function xavNilsmP(nfx, roff) {
  const b = xavNilsmBit(roff);
  return (al_bool((!(b === 0n))) && al_bool((!((nfx & b) === 0n))));
}

/** Set or clear GPR `r`'s MUST-constant-7 bit (bits 16..31) in `nfx`, never marking rsp (4) or rbp (5). */
/** @param {bigint} nfx @param {bigint} r @param {boolean} flag @returns {bigint} */
function xavNilmPut(nfx, r, flag) {
  const b = al_wrap((xavBitm(r) << 16n));
  if ((al_truthy(flag) && (!(r === 4n)) && (!(r === 5n)))) {
    return (nfx | b);
  } else {
    return (nfx & (b ^ -1n));
  }
}

/** Set or clear aligned frame slot `roff`'s MUST-constant-7 bit (bits 32..59) in `nfx`. */
/** @param {bigint} nfx @param {bigint} roff @param {boolean} flag @returns {bigint} */
function xavNilsmPut(nfx, roff, flag) {
  const b = xavNilsmBit(roff);
  if ((b === 0n)) {
    return nfx;
  } else if (al_truthy(flag)) {
    return (nfx | b);
  } else {
    return (nfx & (b ^ -1n));
  }
}

/** Tail-recursive loop clearing `nilsm` bits for aligned frame slots `o` in `[o, hi)` up to `-16`. */
// local
/** @param {bigint} nfx @param {bigint} o @param {bigint} hi @returns {bigint} */
function xavNilsmClrRangeLoop(nfx, o, hi) {
  if (((o >= hi) || (o > -16n))) {
    return nfx;
  } else {
    return xavNilsmClrRangeLoop((nfx & (xavNilsmBit(o) ^ -1n)), al_wrap((o + 8n)), hi);
  }
}

/** Clear every `nilsm` bit whose 8-byte frame slot `[off, off+8)` overlaps `[lo, hi)`. */
/** @param {bigint} nfx @param {bigint} lo @param {bigint} hi @returns {bigint} */
function xavNilsmClrRange(nfx, lo, hi) {
  if ((((nfx >> 32n) === 0n) || (lo >= hi) || (lo >= -8n) || (hi <= -232n))) {
    return nfx;
  } else {
    const o0 = xavAlignDown8(lo);
    return xavNilsmClrRangeLoop(nfx, ((o0 < -232n) ? -232n : o0), hi);
  }
}

/** Clear `nilsm` bits for each rbp-relative offset in `slots` (used when a fixnum-guard refines a frame slot to `'fx`). */
/** @param {XaiIntList} slots @param {bigint} nfx @returns {bigint} */
function xavNilsmClrSlots(slots, nfx) {
  if (((slots === null) || ((nfx >> 32n) === 0n))) {
    return nfx;
  } else {
    return xavNilsmClrSlots(tail(slots), xavNilsmPut(nfx, head(slots), null));
  }
}

/** Clear both MAY-`nfx` (bits 0..15) and MUST-`nilm` (bits 16..31) for GPR mask `m`, preserving frame `nilsm` (bits 32..59). */
/** @param {bigint} nfx @param {bigint} m @returns {bigint} */
function xavNfxClrMask(nfx, m) {
  const m16 = (m & 65535n);
  return (nfx & ((m16 | al_wrap((m16 << 16n))) ^ -1n));
}

/** Join two packed slot-9 `nfx` words at a CFG merge: MAY `nfx` (0..15) unites (`fxor`), MUST `nilm`/`nilsm` (16..59) intersects (`fxand`). */
/** @param {bigint} a @param {bigint} b @returns {bigint} */
function xavNfxMerge(a, b) {
  return (((a & 65535n) | (b & 65535n)) | ((a & b) & -65536n));
}

/** Update packed slot-9 `nfx` across `pop r` (19): copies `nilsm[poff]` into `nilm[r]` and clears `nilsm[poff]` (or all `nilsm` on `pop rbp`). */
/** @param {bigint} nfx @param {bigint} r @param {boolean} framed @param {bigint} poff @returns {bigint} */
function xavNilmStepPop(nfx, r, framed, poff, rtag) {
  const n0 = xavNfxPut(
    nfx,
    r,
    (
      al_truthy(framed)
        ? (
          al_bool((!(r === 5n))) &&
          (al_bool((poff <= -16n)) && (al_eq(rtag, sym("nfx")) || al_eq(rtag, sym("nfx-nil"))))
        )
        : null
    )
  );
  if ((r === 5n)) {
    return (n0 & 4294967295n);
  } else {
    return xavNilsmPut(xavNilmPut(n0, r, (al_truthy(framed) ? ((poff <= -16n) ? xavNilsmP(nfx, poff) : null) : null)), poff, null);
  }
}

/**
 * Update MUST-constant-7 (`nilm` 16..31, `nilsm` 32..59) in slot-9 `nfx` across one non-call MIR instruction.
 * Fails closed: every GPR write in `wmask` clears `nilm`, every unmodeled/raw-base/SIB/rep store clears `nilsm`, and
 * only exact immediate-7 writes (`mov r, 7`, `mov qword [rbp+off], 7`) seed new bits.
 */
/** @param {readonly unknown[]} ins @param {XaiAmirSt} st @param {bigint} wmask @param {bigint} nfx0 @returns {bigint} */
function xavAmirStepNilm(ins, st, wmask, nfx0) {
  const op = head(ins);
  const old = al_at(st, 9n);
  if ((((old >> 16n) === 0n) &&
    (!((op === 4n) && al_equal(xavI2(ins), 7n))) &&
    (!((op === 142n) && al_equal(xavI3(ins), 7n))))) {
    return (nfx0 & 65535n);
  } else {
    const rsp = al_at(st, 0n);
    const framed = xavFlagPm(al_at(st, 2n), 1n);
    const fpm = al_at(st, 10n);
    const base = ((nfx0 & 65535n) | (old & ((65535n | al_wrap(((wmask & 65535n) << 16n))) ^ -1n)));
    switch (op) {
      case 4n:
      {
        if (al_equal(xavI2(ins), 7n)) {
          return xavNilmPut(base, xavI1(ins), true);
        } else {
          return base;
        }
      }
      case 1n:
      {
        return xavNilmPut(base, xavI1(ins), xavNilmP(old, xavI2(ins)));
      }
      case 2n:
      {
        const be = xavFpBaseEa(xavI2(ins), rsp, framed, fpm);
        if ((al_truthy(framed) && numberp(be))) {
          return xavNilmPut(base, xavI1(ins), xavNilsmP(old, al_wrap((al_wrap((be + xavI3(ins))) + 8n))));
        } else {
          return base;
        }
      }
      case 3n:
      case 142n:
      {
        const be = xavFpBaseEa(xavI1(ins), rsp, framed, fpm);
        if ((al_eq(be, sym("raw")) || ((!al_truthy(framed)) && (!(be === null))))) {
          return (base & 4294967295n);
        } else if ((al_truthy(framed) && numberp(be))) {
          const roff = al_wrap((al_wrap((be + xavI2(ins))) + 8n));
          if ((!(xavNilsmBit(roff) === 0n))) {
            return xavNilsmPut(base, roff, ((op === 142n) ? al_equal(xavI3(ins), 7n) : xavNilmP(old, xavI3(ins))));
          } else {
            return xavNilsmClrRange(base, roff, al_wrap((roff + 8n)));
          }
        } else {
          return base;
        }
      }
      case 76n:
      {
        return xavNilmPut(base, xavI2(ins), (al_truthy(xavNilmP(old, xavI2(ins))) ? xavNilmP(old, xavI3(ins)) : null));
      }
      case 11n:
      case 12n:
      case 32n:
      case 33n:
      {
        if (al_equal(xavI2(ins), 0n)) {
          return xavNilmPut(base, xavI1(ins), xavNilmP(old, xavI1(ins)));
        } else {
          return base;
        }
      }
      case 34n:
      case 35n:
      case 36n:
      {
        if ((((op === 34n) ? (xavI2(ins) & 63n) : xavI2(ins)) === 0n)) {
          return xavNilmPut(base, xavI1(ins), xavNilmP(old, xavI1(ins)));
        } else {
          return base;
        }
      }
      case 14n:
      {
        if (al_equal(xavI3(ins), 0n)) {
          return xavNilmPut(base, xavI1(ins), xavNilmP(old, xavI2(ins)));
        } else {
          return base;
        }
      }
      case 63n:
      case 64n:
      {
        return (base & 4294967295n);
      }
      default:
      {
        const [mkind, mb, md, mw] = xavAmirMemInfo(ins);
        if ((mkind === 7n)) {
          return (base & 4294967295n);
        } else if (((mkind === 4n) || (mkind === 5n))) {
          const be = xavFpBaseEa(mb, rsp, framed, fpm);
          if ((al_eq(be, sym("raw")) || ((!al_truthy(framed)) && (!(be === null))))) {
            return (base & 4294967295n);
          } else if ((al_truthy(framed) && numberp(be))) {
            const roff = al_wrap((al_wrap((be + md)) + 8n));
            return xavNilsmClrRange(base, roff, al_wrap((roff + mw)));
          } else {
            return base;
          }
        } else {
          return base;
        }
      }
    }
  }
}

/**
 * Bitmask of always-address registers: rsp(16) + rbp(32) = 48, plus r12(4096) when not saved in a no-heap-regs frame
 * (`fpm` key 39 bit 0) and r13(8192) when not saved (`fpm` key 39 bit 1). Saving r12/r13 seeds their bit into `cd.adr`
 * so they stay tracked as addresses until overwritten with a non-address, and monotone joins preserve one-arm paths.
 */
/** @param {XaiFpMap} fpm @returns {bigint} */
function xavAmirFixedAdrMask(fpm) {
  if (al_truthy(xavFpmBareP(fpm))) {
    return 12336n;
  } else {
    const nhr = al_map_get_or(fpm, 39n, 0n);
    return (48n | ((((nhr & 1n) === 0n) ? 4096n : 0n) | (((nhr & 2n) === 0n) ? 8192n : 0n)));
  }
}

/**
 * True when GPR `r` carries R2-03 address provenance (rsp/rbp or unborrowed r12/r13, `cd.adr`, frame/TC/code-label in
 * `fpm`, fresh allocation pointer in `amask`, or untagged heap pointer in `aux >> 32`), so shifts/masks/multiplies never re-tag it.
 */
// local
/** @param {bigint} r @param {bigint} amask @param {bigint} aux @param {XaiFpMap} fpm @param {bigint} cd @returns {boolean} */
function xavAmirAdrRegP(r, amask, aux, fpm, cd) {
  const b = xavBitm(r);
  if (al_truthy(xavFpmBareP(fpm))) {
    return al_bool((!(((12336n | (amask | (((aux >> 32n) & 65535n) | xavCdAdr(cd)))) & b) === 0n)));
  } else {
    return (
      al_bool((!(((xavAmirFixedAdrMask(fpm) | (amask | (((aux >> 32n) & 65535n) | xavCdAdr(cd)))) & b) === 0n))) ||
      (
        al_bool(fpm.has(r)) ||
        (
          al_bool(fpm.has(al_wrap((r + 16n)))) ||
          al_bool((!(((al_map_get_or(fpm, 36n, 0n) | al_map_get_or(fpm, 37n, 0n)) & b) === 0n)))
        )
      )
    );
  }
}

/** Check whether any GPR bit in `mask` (from `r` up) has a frame (`r`) or thread-context (`r+16`) provenance entry in `fpm`. */
// local
/** @param {bigint} mask @param {XaiFpMap} fpm @param {bigint} r @returns {boolean} */
function xavAmirAdrFpmAnyP(mask, fpm, r) {
  if (((r >= 16n) || (mask === 0n))) {
    return null;
  } else if (((!((mask & xavBitm(r)) === 0n)) && (fpm.has(r) || fpm.has(al_wrap((r + 16n)))))) {
    return true;
  } else {
    return xavAmirAdrFpmAnyP(mask, fpm, al_wrap((r + 1n)));
  }
}

/** True when any GPR whose bit is set in `mask` carries R2-03 address provenance (`xav-amir-adr-reg-p`), checking bitmasks in O(1) first. */
// local
/** @param {bigint} mask @param {bigint} amask @param {bigint} aux @param {XaiFpMap} fpm @param {bigint} cd @param {bigint} r @returns {boolean} */
function xavAmirAdrAnyP(mask, amask, aux, fpm, cd, r) {
  if ((mask === 0n)) {
    return null;
  } else {
    const emptyP = xavFpmBareP(fpm);
    const fastMask = ((al_truthy(emptyP) ? 12336n : xavAmirFixedAdrMask(fpm)) | (amask | (((aux >> 32n) & 65535n) | (xavCdAdr(cd) | (al_truthy(emptyP) ? 0n : (al_map_get_or(fpm, 36n, 0n) | al_map_get_or(fpm, 37n, 0n)))))));
    if ((!((mask & fastMask) === 0n))) {
      return true;
    } else if (al_truthy(emptyP)) {
      return null;
    } else {
      return xavAmirAdrFpmAnyP(mask, fpm, r);
    }
  }
}

/**
 * True when GPR `r` may hold a known non-nil non-fixnum (heap/static pointer, symbol, or bigint; `cd.ptr60`),
 * as opposed to nil (7), whose bitwise AND with a tag-clearing mask is fixnum 0.
 */
/** @param {bigint} nfx @param {bigint} cd @param {bigint} r @returns {boolean} */
function xavAmirNfxPtrP(nfx, cd, r) {
  return al_bool((!(((nfx & xavCdPtr60(cd)) & xavBitm(r)) === 0n)));
}

/** True when an aligned word in `[o, end)` is a frame header word, an `'adr`/`'clob` spill or a known-pointer `'nfx` slot. */
// local
/** @param {bigint} o @param {bigint} end @param {XaiRslotsMap} rslots @returns {boolean} */
function xavAmirAdrXmmWordsP(o, end, rslots) {
  if ((o >= end)) {
    return null;
  } else if ((((o >= -8n) && (o < 16n)) ||
    al_truthy((() => {
      const rt = xavRsGet(rslots, o);
      return (al_eq(rt, sym("adr")) || (al_eq(rt, sym("clob")) || al_eq(rt, sym("nfx"))));
    })()))) {
    return true;
  } else {
    return xavAmirAdrXmmWordsP(al_wrap((o + 8n)), end, rslots);
  }
}

/** True when an XMM/YMM load of `w` bytes at `[base + off]` with pre-computed frame base `be` may load an address into XMM. */
// local
/** @param {bigint} off @param {bigint} w @param {boolean} framed @param {XaiRslotsMap} rslots @returns {boolean} */
function xavAmirAdrXmmLdBeP(be, off, w, framed, rslots) {
  return (
    (!(be === null))
      ? (
        al_eq(be, sym("raw"))
          ? true
          : (
            (!al_truthy(framed))
              ? true
              : (() => {
                const roff = al_wrap((al_wrap((be + off)) + 8n));
                return ((!((roff & 7n) === 0n)) ? true : xavAmirAdrXmmWordsP(roff, al_wrap((roff + w)), rslots));
              })()
          )
      )
      : null
  );
}

/**
 * Mark every frame word an XMM store overlaps in `[o, hi)` (below the header) as an `'adr` spill while `cd.k57` is set,
 * keeping a `'clob` dead spill and a partially covered `'uninit` word intact (a GC slot reload is refused; any other reload
 * is marked raw and `cd.adr` while `cd.k57` is set).
 */
/** @param {bigint} o @param {bigint} hi @param {XaiRslotsMap} rslots @returns {XaiRslotsMap} */
function xavAmirAdrStoreRange(o, hi, rslots) {
  if (((o >= hi) || (o >= -8n))) {
    return rslots;
  } else if (al_truthy((() => {
    const rt = xavRsGet(rslots, o);
    return (al_eq(rt, sym("uninit")) || al_eq(rt, sym("clob")));
  })())) {
    return xavAmirAdrStoreRange(al_wrap((o + 8n)), hi, rslots);
  } else {
    return xavAmirAdrStoreRange(al_wrap((o + 8n)), hi, xavRsPut(rslots, o, sym("adr")));
  }
}

/**
 * Mark every frame slot in `[o, hi)` below the header (`-8`) as `'adr` for an unaligned, partial, or RMW address store,
 * keeping `'clob` dead spills at the top of the lattice.
 */
/** @param {bigint} o @param {bigint} hi @param {XaiRslotsMap} rslots @returns {XaiRslotsMap} */
function xavAmirAdrStoreRangeAll(o, hi, rslots) {
  if (((o >= hi) || (o >= -8n))) {
    return rslots;
  } else if (al_eq(xavRsGet(rslots, o), sym("clob"))) {
    return xavAmirAdrStoreRangeAll(al_wrap((o + 8n)), hi, rslots);
  } else {
    return xavAmirAdrStoreRangeAll(al_wrap((o + 8n)), hi, xavRsPut(rslots, o, sym("adr")));
  }
}

/**
 * True when TC bytes `[off, off+w)` overlap a word a user store may fill with any GPR and reload unmarked: the
 * multi-value count / marker gs:[216..232) and the sandbox fuel gs:[328..336) (xav-tc-writable-p).
 */
// local
/** @param {bigint} off @param {bigint} w @returns {boolean} */
function xavAmirTcAnyWordP(off, w) {
  const end = al_wrap((off + w));
  return (
    (al_bool((off < 232n)) && al_bool((end > 216n))) ||
    (al_bool((off < 336n)) && al_bool((end > 328n)))
  );
}

/** True when `[base + off]` (base an exact-offset TC pointer, 'tcb provenance) overlaps such a TC word. */
// local
/** @param {bigint} base @param {bigint} off @param {bigint} w @param {XaiFpMap} fpm @returns {boolean} */
function xavAmirTcbAnyWordP(base, off, w, fpm) {
  const p = xavFpmTcProv(fpm, base);
  return (
    pairp(p)
      ? (
        al_eq(head(p), sym("tcb"))
          ? (
            numberp(tail(p))
              ? (
                numberp(off)
                  ? (
                    (off >= -1000000000n)
                      ? ((off <= 1000000000n) ? xavAmirTcAnyWordP(al_wrap((tail(p) + off)), w) : null)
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
 * True when GPR `r` carries an address a later reload could not see (R2-03 mark, unborrowed r12/r13, fresh or untagged
 * pointer, or a known pointer), as opposed to frame or TC provenance, whose own escape checks refuse the store.
 */
// local
/** @param {bigint} r @param {bigint} rsp @param {boolean} framed @param {bigint} amask @param {bigint} aux @param {bigint} nfx @param {XaiFpMap} fpm @param {bigint} cd @returns {boolean} */
function xavAmirAdrTaintSrcP(r, rsp, framed, amask, aux, nfx, fpm, cd) {
  return (
    al_truthy(al_or(xavAmirAdrRegP(r, amask, aux, fpm, cd), () => xavAmirNfxPtrP(nfx, cd, r)))
      ? (
        al_bool((xavFpBaseEa(r, rsp, framed, fpm) === null)) &&
        al_bool((xavFpmTcProv(fpm, r) === null))
      )
      : null
  );
}

/**
 * True when any aligned 8-byte stack slot in `[o, end)` may hold an address, pointer, header word, or uninit/clob data
 * (only slots <= -16 explicitly marked plain non-address raw `t`, `'fx`, or `'nfx-nil` are proven address-free).
 */
// local
/** @param {bigint} o @param {bigint} end @param {XaiRslotsMap} rslots @returns {boolean} */
function xavAmirAdrSpanBadP(o, end, rslots) {
  if ((o >= end)) {
    return null;
  } else if ((o > -16n)) {
    return true;
  } else {
    const rt = xavRsGet(rslots, o);
    if ((al_eq(rt, true) || al_eq(rt, sym("fx")) || al_eq(rt, sym("nfx-nil")))) {
      return xavAmirAdrSpanBadP(al_wrap((o + 8n)), end, rslots);
    } else {
      return true;
    }
  }
}

/** Update `cd.adr`/`cd.ptr60` for GPR loads (`2`/`38`/`135`/`143`) using at most 6 register arguments and one `rslots` lookup. */
// local
/** @param {readonly unknown[]} ins @param {bigint} op @param {XaiAmirSt} st @param {bigint} cd @param {bigint} wmask @returns {bigint} */
function xavAmirAdrCdLoad(ins, op, st, cd, wmask) {
  const rsp = al_at(st, 0n);
  const flags = al_at(st, 2n);
  const framed = xavFlagPm(flags, 1n);
  const rcFrame = xavFlagPm(flags, 1024n);
  const rslots = al_at(st, 6n);
  const fpm = al_at(st, 10n);
  const be = xavFpBaseEa(xavI2(ins), rsp, framed, fpm);
  const clr = (al_wrap((wmask << 21n)) | al_wrap((wmask << 37n)));
  if (((be === null) && (!al_truthy(xavCdK59P(cd))))) {
    if (((cd & clr) === 0n)) {
      return cd;
    } else {
      return (cd & (clr ^ -1n));
    }
  } else if ((be === null)) {
    const w = (() => {
      switch (op) {
        case 38n:
        {
          return 1n;
        }
        case 143n:
        case 245n:
        {
          return 2n;
        }
        case 135n:
        case 261n:
        {
          return 4n;
        }
        default:
        {
          return 8n;
        }
      }
    })();
    if (((!al_truthy(xavFpmBareP(fpm))) &&
      al_truthy(xavAmirTcbAnyWordP(xavI2(ins), xavI3(ins), w, fpm)))) {
      return ((cd & (clr ^ -1n)) | al_wrap(((wmask & 65487n) << 21n)));
    } else if (((cd & clr) === 0n)) {
      return cd;
    } else {
      return (cd & (clr ^ -1n));
    }
  } else if ((al_eq(be, sym("raw")) || (!al_truthy(framed)))) {
    return ((cd & (clr ^ -1n)) | al_wrap(((wmask & 65487n) << 21n)));
  } else {
    const roff = al_wrap((al_wrap((be + xavI3(ins))) + 8n));
    const db = (wmask & 65487n);
    if (((roff >= -8n) && (roff < 16n))) {
      return ((cd & (clr ^ -1n)) | al_wrap((db << 21n)));
    } else if ((!((roff & 7n) === 0n))) {
      const w = (() => {
        switch (op) {
          case 38n:
          {
            return 1n;
          }
          case 143n:
          case 245n:
          {
            return 2n;
          }
          case 135n:
          case 261n:
          {
            return 4n;
          }
          default:
          {
            return 8n;
          }
        }
      })();
      if (al_truthy(xavAmirAdrSpanBadP(xavAlignDown8(roff), al_wrap((roff + w)), rslots))) {
        return ((cd & (clr ^ -1n)) | al_wrap((db << 21n)));
      } else if (((cd & clr) === 0n)) {
        return cd;
      } else {
        return (cd & (clr ^ -1n));
      }
    } else {
      const rt = xavRsGet(rslots, roff);
      const badLd = (
        al_eq(rt, sym("adr"))
          ? true
          : (
            al_eq(rt, sym("clob"))
              ? true
              : (al_eq(rt, sym("uninit")) ? ((!al_truthy(rcFrame)) ? true : xavCdK57P(cd)) : null)
          )
      );
      const isNfx = (
        (op === 2n)
          ? (al_truthy(xavCdNp60P(cd)) ? (al_bool((roff <= -16n)) && al_eq(rt, sym("nfx"))) : null)
          : null
      );
      if (al_truthy(badLd)) {
        return ((cd & (clr ^ -1n)) | al_wrap((db << 21n)));
      } else if (al_truthy(isNfx)) {
        return ((cd & (clr ^ -1n)) | al_wrap((db << 37n)));
      } else {
        if (((cd & clr) === 0n)) {
          return cd;
        } else {
          return (cd & (clr ^ -1n));
        }
      }
    }
  }
}

/** Update `cd.adr`/`cd.ptr60`/`cd.k59` for lock RMW (`72`/`73`/`74`) using 5 register arguments. */
// local
/** @param {readonly unknown[]} ins @param {bigint} op @param {XaiAmirSt} st @param {bigint} cd @param {bigint} wmask @returns {bigint} */
function xavAmirAdrCdRmw(ins, op, st, cd, wmask) {
  const rsp = al_at(st, 0n);
  const flags = al_at(st, 2n);
  const framed = xavFlagPm(flags, 1n);
  const rcFrame = xavFlagPm(flags, 1024n);
  const amask = al_at(st, 3n);
  const rslots = al_at(st, 6n);
  const aux = al_at(st, 8n);
  const nfx = al_at(st, 9n);
  const fpm = al_at(st, 10n);
  const base = xavI1(ins);
  const off = xavI2(ins);
  const src = xavI3(ins);
  const be = xavFpBaseEa(base, rsp, framed, fpm);
  const dst = ((op === 74n) ? 0n : src);
  const db = (xavBitm(dst) & 65487n);
  const clr = (al_wrap((wmask << 21n)) | al_wrap((wmask << 37n)));
  const badLd = ((!(be === null)) ? (
    al_eq(be, sym("raw"))
      ? true
      : (
        (!al_truthy(framed))
          ? true
          : (() => {
            const roff = al_wrap((al_wrap((be + off)) + 8n));
            return (
              (!((roff & 7n) === 0n))
                ? true
                : (
                  ((roff >= -8n) && (roff < 16n))
                    ? true
                    : (() => {
                      const rt = xavRsGet(rslots, roff);
                      return (
                        al_eq(rt, sym("adr"))
                          ? true
                          : (
                            al_eq(rt, sym("clob"))
                              ? true
                              : (al_eq(rt, sym("uninit")) ? ((!al_truthy(rcFrame)) ? true : xavCdK57P(cd)) : null)
                          )
                      );
                    })()
                )
            );
          })()
      )
  ) : ((al_truthy(xavCdK59P(cd)) && (!al_truthy(xavFpmBareP(fpm)))) ? xavAmirTcbAnyWordP(base, off, 8n, fpm) : null));
  const keepRax = ((op === 74n) ? xavAmirAdrRegP(0n, amask, aux, fpm, cd) : null);
  const setAdr = ((al_truthy(badLd) || al_truthy(keepRax)) ? al_wrap((db << 21n)) : 0n);
  const setP60 = (((op === 74n) && (!((xavCdPtr60(cd) & 1n) === 0n))) ? al_wrap((1n << 37n)) : 0n);
  const setK59 = (
    ((!al_truthy(xavCdK59P(cd))) &&
      (!al_truthy(xavFpmBareP(fpm))) &&
      al_truthy(xavAmirTcbAnyWordP(base, off, 8n, fpm)) &&
      al_truthy(xavAmirAdrTaintSrcP(src, rsp, framed, amask, aux, nfx, fpm, cd)))
      ? 36028797018963968n
      : 0n
  );
  return ((cd & (clr ^ -1n)) | (setAdr | (setP60 | setK59)));
}

/** Update `cd.adr`/`cd.ptr60` for `pop r` (19): preserves `'adr`/`'clob`/non-rc-or-k57 `'uninit` and known-pointer `'nfx`. */
// local
/** @param {readonly unknown[]} ins @param {XaiAmirSt} st @param {bigint} cd @returns {bigint} */
function xavAmirAdrCdPop(ins, st, cd) {
  const dst = xavI1(ins);
  if (((dst === 4n) || (dst === 5n))) {
    return cd;
  } else {
    const rsp = al_at(st, 0n);
    const flags = al_at(st, 2n);
    const framed = xavFlagPm(flags, 1n);
    const rcFrame = xavFlagPm(flags, 1024n);
    const rslots = al_at(st, 6n);
    const db = xavBitm(dst);
    const clr = (al_wrap((db << 21n)) | al_wrap((db << 37n)));
    const poff = al_wrap((rsp + 8n));
    const rtag = ((al_truthy(framed) && (poff <= -16n)) ? xavRsGet(rslots, poff) : null);
    const badPop = (
      (!al_truthy(framed))
        ? true
        : (
          (poff > -16n)
            ? true
            : (
              al_eq(rtag, sym("adr"))
                ? true
                : (
                  al_eq(rtag, sym("clob"))
                    ? true
                    : (al_eq(rtag, sym("uninit")) ? ((!al_truthy(rcFrame)) ? true : xavCdK57P(cd)) : null)
                )
            )
        )
    );
    if (al_truthy(badPop)) {
      return ((cd & (clr ^ -1n)) | al_wrap((db << 21n)));
    } else if ((al_truthy(framed) && al_truthy(xavCdNp60P(cd)) && (poff <= -16n) && al_eq(rtag, sym("nfx")))) {
      return ((cd & (clr ^ -1n)) | al_wrap((db << 37n)));
    } else {
      if (((cd & clr) === 0n)) {
        return cd;
      } else {
        return (cd & (clr ^ -1n));
      }
    }
  }
}

/**
 * True when `shl d, cnt` (op 34) immediately after `(2 d base disp)` shifts out every byte outside address-free
 * stack slots (the x64 `v.extract-mem` lane idiom: only bytes `[roff, roff + 8 - cnt/8)` survive in `d`).
 */
// local
/** @param {bigint} d @param {bigint} cnt @param {XaiAmirSt} st @returns {boolean} */
function xavAmirAdrLaneClearP(d, cnt, prevIns, st) {
  return (
    (!(prevIns === null))
      ? (
        (head(prevIns) === 2n)
          ? (
            al_equal(xavI1(prevIns), d)
              ? (
                (!(al_equal(xavI2(prevIns), d)))
                  ? (
                    al_truthy(fixnump(cnt))
                      ? (
                        (cnt > 0n)
                          ? (
                            (cnt < 64n)
                              ? (
                                ((cnt & 7n) === 0n)
                                  ? (
                                    al_truthy(xavFlagPm(al_at(st, 2n), 1n))
                                      ? (() => {
                                        const be = xavFpBaseEa(xavI2(prevIns), al_at(st, 0n), true, al_at(st, 10n));
                                        return (
                                          numberp(be)
                                            ? (() => {
                                              const roff = al_wrap((al_wrap((be + xavI3(prevIns))) + 8n));
                                              const keep = al_wrap((8n - (cnt >> 3n)));
                                              return (
                                                al_bool((roff <= -16n)) &&
                                                al_bool((!(al_truthy(xavAmirAdrSpanBadP(xavAlignDown8(roff), al_wrap((roff + keep)), al_at(st, 6n))))))
                                              );
                                            })()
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
  );
}

/** Update `cd.adr`/`cd.ptr60` for immediate add/sub/or/xor/shifts and `lea-rm` (`11`/`12`/`14`/`32`/`33`/`34`/`35`/`36`). */
// local
/** @param {readonly unknown[]} ins @param {bigint} op @param {XaiAmirSt} st @param {bigint} cd @param {XaiStrSet} codeLbls @returns {bigint} */
function xavAmirAdrCdAddLea(ins, prevIns, op, st, cd, codeLbls) {
  const d = xavI1(ins);
  if (((d === 4n) || (d === 5n))) {
    return cd;
  } else {
    const amask = al_at(st, 3n);
    const vk = al_at(st, 5n);
    const aux = al_at(st, 8n);
    const fpm = al_at(st, 10n);
    const db = xavBitm(d);
    const clr = (al_wrap((db << 21n)) | al_wrap((db << 37n)));
    const baseCd = (((cd & clr) === 0n) ? cd : (cd & (clr ^ -1n)));
    switch (op) {
      case 11n:
      {
        const imm = xavI2(ins);
        const tagA = (al_bool((!((amask & db) === 0n))) && (al_bool((imm >= 1n)) && al_bool((imm <= 6n))));
        const tagS = xavAmirStaticTagP(prevIns, d, imm, codeLbls);
        if ((al_truthy(tagA) || al_truthy(tagS))) {
          if (al_truthy(xavCdNp60P(cd))) {
            return (baseCd | al_wrap((db << 37n)));
          } else {
            return baseCd;
          }
        } else if (al_truthy(xavAmirAdrRegP(d, amask, aux, fpm, cd))) {
          return (baseCd | al_wrap((db << 21n)));
        } else if ((al_equal(imm, 0n) && (!(xavVkGet(vk, d) === 2n)) && (!((xavCdPtr60(cd) & db) === 0n)))) {
          return (baseCd | al_wrap((db << 37n)));
        } else {
          return baseCd;
        }
      }
      case 14n:
      {
        const b = xavI2(ins);
        const disp = xavI3(ins);
        const bb = xavBitm(b);
        const tagA = (al_bool((!((amask & bb) === 0n))) && al_bool((!((disp & 7n) === 0n))));
        const tagS = xavAmirStaticTagP(prevIns, b, disp, codeLbls);
        if ((al_truthy(tagA) || al_truthy(tagS))) {
          if (al_truthy(xavCdNp60P(cd))) {
            return (baseCd | al_wrap((db << 37n)));
          } else {
            return baseCd;
          }
        } else if (al_truthy(xavAmirAdrRegP(b, amask, aux, fpm, cd))) {
          return (baseCd | al_wrap((db << 21n)));
        } else if ((al_equal(disp, 0n) &&
          ((amask & bb) === 0n) &&
          (!(xavVkGet(vk, b) === 2n)) &&
          (!((xavCdPtr60(cd) & bb) === 0n)))) {
          return (baseCd | al_wrap((db << 37n)));
        } else {
          return baseCd;
        }
      }
      case 12n:
      case 32n:
      case 33n:
      {
        if (al_truthy(xavAmirAdrRegP(d, amask, aux, fpm, cd))) {
          return (baseCd | al_wrap((db << 21n)));
        } else if ((al_equal(xavI2(ins), 0n) && (!(xavVkGet(vk, d) === 2n)) && (!((xavCdPtr60(cd) & db) === 0n)))) {
          return (baseCd | al_wrap((db << 37n)));
        } else {
          return baseCd;
        }
      }
      default:
      {
        const cnt = xavI2(ins);
        const keepP60 = ((op === 34n) ? al_bool(((cnt & 63n) === 0n)) : al_bool((cnt === 0n)));
        const laneClr = ((op === 34n) ? xavAmirAdrLaneClearP(d, cnt, prevIns, st) : null);
        const setAdr = (
          ((!al_truthy(laneClr)) && al_truthy(xavAmirAdrRegP(d, amask, aux, fpm, cd)))
            ? al_wrap((db << 21n))
            : 0n
        );
        const setP60 = ((al_truthy(keepP60) && (!((xavCdPtr60(cd) & db) === 0n))) ? al_wrap((db << 37n)) : 0n);
        return (baseCd | (setAdr | setP60));
      }
    }
  }
}

/** Update `cd.k57` for XMM/YMM loads (only called when `k57` is still 0). */
// local
/** @param {readonly unknown[]} ins @param {bigint} op @param {XaiAmirSt} st @param {bigint} cd @returns {bigint} */
function xavAmirAdrCdXmmLd(ins, op, st, cd) {
  const rsp = al_at(st, 0n);
  const framed = xavFlagPm(al_at(st, 2n), 1n);
  const rslots = al_at(st, 6n);
  const fpm = al_at(st, 10n);
  const be = xavFpBaseEa(xavI2(ins), rsp, framed, fpm);
  const w = (() => {
    switch (op) {
      case 114n:
      case 126n:
      {
        return 4n;
      }
      case 95n:
      case 111n:
      {
        return 8n;
      }
      case 81n:
      case 97n:
      case 134n:
      case 171n:
      {
        return 16n;
      }
      default:
      {
        return 32n;
      }
    }
  })();
  if ((al_truthy(xavAmirAdrXmmLdBeP(be, xavI3(ins), w, framed, rslots)) ||
    (al_truthy(xavCdK59P(cd)) &&
      (!al_truthy(xavFpmBareP(fpm))) &&
      al_truthy(xavAmirTcbAnyWordP(xavI2(ins), xavI3(ins), w, fpm))))) {
    return (cd | 9007199254740992n);
  } else {
    return cd;
  }
}

/** General-case `cd.adr`/`cd.ptr60` transfer for remaining GPR-writing ALU ops (with self-zeroing & `setcc+movzx` clear). */
// local
/** @param {readonly unknown[]} ins @param {bigint} op @param {XaiAmirSt} st @param {bigint} cd @param {bigint} rw @returns {bigint} */
function xavAmirAdrCdAlu(ins, prevIns, op, st, cd, rw) {
  const wmask = (rw >> 16n);
  if ((wmask === 0n)) {
    return cd;
  } else {
    const rmask = (rw & 65535n);
    const clr = (al_wrap((wmask << 21n)) | al_wrap((wmask << 37n)));
    const baseCd = (((cd & clr) === 0n) ? cd : (cd & (clr ^ -1n)));
    if (((((op === 24n) || (op === 27n) || (op === 163n)) && al_equal(xavI1(ins), xavI2(ins))) ||
      ((op === 141n) && al_truthy(xavAmirSetccZextP(ins, prevIns))) ||
      (!(al_truthy(xavAmirAdrAnyP(rmask, al_at(st, 3n), al_at(st, 8n), al_at(st, 10n), cd, 0n)))))) {
      return baseCd;
    } else {
      return (baseCd | al_wrap(((wmask & 65487n) << 21n)));
    }
  }
}

/**
 * Inline fast-path macro for `xav-amir-adr-cd-step`: bypasses all function-call overhead on ~82% of MIR instructions
 * (zero-write non-taint ops, calls, pushes, `mov-ri`, heap `mov-rm`, and empty-`fpm` `mov-rr`), falling back to the
 * 6-register-argument `xav-amir-adr-cd-step` with zero `gs:[512..]` extra-args on the remaining instructions.
 */
// macro
function xavAmirAdrCdFast(ins, prevIns, op, mkind, base, st, cd0, fpm, amask, aux, rmask, wmask, codeLbls) {
  return [sym("cond"), [[sym("and"), [sym("fx="), wmask, 0n], [sym("fx="), [sym("map-len"), fpm], 0n], [sym("not"), [sym("fx="), mkind, 2n]], [sym("not"), [sym("or"), [sym("fx="), op, 17n], [sym("fx="), op, 71n], [sym("fx="), op, 79n], [sym("fx="), op, 92n], [sym("fx="), op, 259n]]]], cd0], [[sym("or"), [sym("fx="), op, 9n], [sym("fx="), op, 18n], [sym("fx="), op, 20n], [sym("fx="), op, 59n]], cd0], [[sym("or"), [sym("fx="), op, 4n], [sym("fx="), op, 15n], [sym("fx="), op, 53n], [sym("and"), [sym("fx="), op, 2n], [sym("fx="), [sym("map-len"), fpm], 0n], [sym("not"), [sym("fx="), base, 4n]], [sym("not"), [sym("fx="), base, 5n]], [sym("not"), [sym("xav-cd-k59-p"), cd0]]]], [sym("let"), [[sym("_clr"), [sym("fxor"), [sym("fxshl"), wmask, 21n], [sym("fxshl"), wmask, 37n]]]], [sym("if"), [sym("fx="), [sym("fxand"), cd0, sym("_clr")], 0n], cd0, [sym("fxand"), cd0, [sym("fxxor"), sym("_clr"), -1n]]]]], [[sym("and"), [sym("fx="), op, 1n], [sym("fx="), [sym("map-len"), fpm], 0n]], [sym("let"), [[sym("_d"), [sym("xav-i1"), ins]], [sym("_s"), [sym("xav-i2"), ins]]], [sym("if"), [sym("or"), [sym("fx="), sym("_d"), 4n], [sym("fx="), sym("_d"), 5n]], cd0, [sym("let*"), [[sym("_db"), [sym("xav-bitm"), sym("_d")]], [sym("_sb"), [sym("xav-bitm"), sym("_s")]], [sym("_clr"), [sym("fxor"), [sym("fxshl"), sym("_db"), 21n], [sym("fxshl"), sym("_db"), 37n]]], [sym("_sa"), [sym("not"), [sym("fx="), [sym("fxand"), [sym("fxor"), 12336n, [sym("fxor"), amask, [sym("fxor"), [sym("fxand"), [sym("fxshr"), aux, 32n], 65535n], [sym("xav-cd-adr"), cd0]]]], sym("_sb")], 0n]]], [sym("_sp"), [sym("not"), [sym("fx="), [sym("fxand"), [sym("xav-cd-ptr60"), cd0], sym("_sb")], 0n]]]], [sym("fxor"), [sym("if"), [sym("fx="), [sym("fxand"), cd0, sym("_clr")], 0n], cd0, [sym("fxand"), cd0, [sym("fxxor"), sym("_clr"), -1n]]], [sym("fxor"), [sym("if"), sym("_sa"), [sym("fxshl"), sym("_db"), 21n], 0n], [sym("if"), sym("_sp"), [sym("fxshl"), sym("_db"), 37n], 0n]]]]]]], [true, [sym("xav-amir-adr-cd-step"), ins, prevIns, st, cd0, [sym("fxor"), rmask, [sym("fxshl"), wmask, 16n]], codeLbls]]];
}

/**
 * Advance packed R2-03 fields in slot-13 `cd` (`adr` 21..36, `ptr60` 37..52, sticky `k57..k59` 53..55) across one
 * non-call instruction via 6-register-argument O(1) `case op` dispatch (zero `gs:[512..]` extra-args, zero HAMT ops).
 */
// local
/** @param {readonly unknown[]} ins @param {XaiAmirSt} st @param {bigint} cd @param {bigint} rw @param {XaiStrSet} codeLbls @returns {bigint} */
function xavAmirAdrCdStep(ins, prevIns, st, cd, rw, codeLbls) {
  const op = head(ins);
  switch (op) {
    case 0n:
    case 5n:
    case 6n:
    case 7n:
    case 8n:
    case 9n:
    case 10n:
    case 13n:
    case 18n:
    case 20n:
    case 21n:
    case 22n:
    case 28n:
    case 263n:
    case 41n:
    case 43n:
    case 45n:
    case 46n:
    case 47n:
    case 48n:
    case 49n:
    case 50n:
    case 51n:
    case 59n:
    case 60n:
    case 75n:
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
    case 142n:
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
    case 178n:
    case 179n:
    case 180n:
    case 181n:
    case 184n:
    case 185n:
    case 186n:
    case 188n:
    case 190n:
    case 191n:
    case 267n:
    case 239n:
    case 240n:
    case 241n:
    case 242n:
    case 248n:
    case 249n:
    case 250n:
    case 251n:
    case 252n:
    case 253n:
    case 254n:
    case 255n:
    case 256n:
    case 257n:
    case 258n:
    case 262n:
    case 264n:
    case 265n:
    case 268n:
    case 269n:
    case 270n:
    {
      return cd;
    }
    case 3n:
    case 39n:
    case 136n:
    case 144n:
    {
      const fpm = al_at(st, 10n);
      if ((al_truthy(xavFpmBareP(fpm)) || al_truthy(xavCdK59P(cd)))) {
        return cd;
      } else if ((al_truthy(xavAmirTcbAnyWordP(xavI1(ins), xavI2(ins), (() => {
          switch (op) {
            case 39n:
            {
              return 1n;
            }
            case 144n:
            {
              return 2n;
            }
            case 136n:
            {
              return 4n;
            }
            default:
            {
              return 8n;
            }
          }
        })(), fpm)) &&
        al_truthy(xavAmirAdrTaintSrcP(xavI3(ins), al_at(st, 0n), xavFlagPm(al_at(st, 2n), 1n), al_at(st, 3n), al_at(st, 8n), al_at(st, 9n), fpm, cd)))) {
        return (cd | 36028797018963968n);
      } else {
        return cd;
      }
    }
    case 4n:
    case 15n:
    case 53n:
    {
      const wmask = (rw >> 16n);
      const clr = (al_wrap((wmask << 21n)) | al_wrap((wmask << 37n)));
      if (((cd & clr) === 0n)) {
        return cd;
      } else {
        return (cd & (clr ^ -1n));
      }
    }
    case 1n:
    {
      const d = xavI1(ins);
      const s = xavI2(ins);
      if (((d === 4n) || (d === 5n))) {
        return cd;
      } else {
        const db = xavBitm(d);
        const sb = xavBitm(s);
        const clr = (al_wrap((db << 21n)) | al_wrap((db << 37n)));
        const setA = (
          al_truthy(xavAmirAdrRegP(s, al_at(st, 3n), al_at(st, 8n), al_at(st, 10n), cd))
            ? al_wrap((db << 21n))
            : 0n
        );
        const setP = (((xavCdPtr60(cd) & sb) === 0n) ? 0n : al_wrap((db << 37n)));
        return ((((cd & clr) === 0n) ? cd : (cd & (clr ^ -1n))) | (setA | setP));
      }
    }
    case 2n:
    case 38n:
    case 135n:
    case 143n:
    case 245n:
    case 261n:
    {
      return xavAmirAdrCdLoad(ins, op, st, cd, (rw >> 16n));
    }
    case 72n:
    case 73n:
    case 74n:
    {
      return xavAmirAdrCdRmw(ins, op, st, cd, (rw >> 16n));
    }
    case 19n:
    {
      return xavAmirAdrCdPop(ins, st, cd);
    }
    case 11n:
    case 12n:
    case 14n:
    case 32n:
    case 33n:
    case 34n:
    case 35n:
    case 36n:
    {
      return xavAmirAdrCdAddLea(ins, prevIns, op, st, cd, codeLbls);
    }
    case 16n:
    {
      const d = xavI1(ins);
      const lbl = xavI2(ins);
      const db = xavBitm(d);
      const clr = (al_wrap((db << 21n)) | al_wrap((db << 37n)));
      const setA = (
        (al_truthy(xavCdK58P(cd)) && stringp(lbl) && al_truthy(xavStrStartsWithP(lbl, "xpc_")))
          ? al_wrap((db << 21n))
          : 0n
      );
      const setP = (
        (al_truthy(xavCdNp60P(cd)) &&
          al_truthy(xavAmirRripValLblP(lbl, codeLbls)) &&
          al_truthy(xavRripNonfxLblP(lbl)))
          ? al_wrap((db << 37n))
          : 0n
      );
      return ((((cd & clr) === 0n) ? cd : (cd & (clr ^ -1n))) | (setA | setP));
    }
    case 70n:
    {
      const d = xavI1(ins);
      const off = xavI2(ins);
      const db = xavBitm(d);
      const clr = (al_wrap((db << 21n)) | al_wrap((db << 37n)));
      const setA = (
        (al_truthy(xavCdK59P(cd)) && numberp(off) && al_truthy(xavAmirTcAnyWordP(off, 8n)))
          ? al_wrap((db << 21n))
          : 0n
      );
      return ((((cd & clr) === 0n) ? cd : (cd & (clr ^ -1n))) | setA);
    }
    case 26n:
    {
      const d = xavI1(ins);
      const s = xavI2(ins);
      const db = xavBitm(d);
      const amask = al_at(st, 3n);
      const aux = al_at(st, 8n);
      const nfx = al_at(st, 9n);
      const fpm = al_at(st, 10n);
      const clr = (al_wrap((db << 21n)) | al_wrap((db << 37n)));
      const setA = (
        (al_truthy(xavAmirAdrRegP(d, amask, aux, fpm, cd)) ||
          al_truthy(xavAmirAdrRegP(s, amask, aux, fpm, cd)) ||
          ((al_truthy(xavAmirNfxPtrP(nfx, cd, d)) || al_truthy(xavAmirNfxPtrP(nfx, cd, s))) &&
            (al_truthy(xavAmirFxHasP(aux, d)) || al_truthy(xavAmirFxHasP(aux, s)))))
          ? al_wrap((db << 21n))
          : 0n
      );
      return ((((cd & clr) === 0n) ? cd : (cd & (clr ^ -1n))) | setA);
    }
    case 31n:
    {
      const d = xavI1(ins);
      const imm = xavI2(ins);
      const db = xavBitm(d);
      const clr = (al_wrap((db << 21n)) | al_wrap((db << 37n)));
      const setA = (
        ((!(al_equal(imm, 0n))) &&
          (!((imm >= 0n) && (imm <= 7n))) &&
          (al_truthy(xavAmirNfxPtrP(al_at(st, 9n), cd, d)) ||
            al_truthy(xavAmirAdrRegP(d, al_at(st, 3n), al_at(st, 8n), al_at(st, 10n), cd))))
          ? al_wrap((db << 21n))
          : 0n
      );
      return ((((cd & clr) === 0n) ? cd : (cd & (clr ^ -1n))) | setA);
    }
    case 78n:
    case 139n:
    {
      if (al_truthy(xavAmirBsxNzP(ins, al_at(st, 10n)))) {
        const d = xavI1(ins);
        const s = xavI2(ins);
        const db = xavBitm(d);
        const clr = (al_wrap((db << 21n)) | al_wrap((db << 37n)));
        const setA = (
          al_truthy(xavAmirAdrRegP(s, al_at(st, 3n), al_at(st, 8n), al_at(st, 10n), cd))
            ? al_wrap((db << 21n))
            : 0n
        );
        return ((((cd & clr) === 0n) ? cd : (cd & (clr ^ -1n))) | setA);
      } else {
        return xavAmirAdrCdAlu(ins, prevIns, op, st, cd, rw);
      }
    }
    case 76n:
    {
      const d = xavI2(ins);
      const s = xavI3(ins);
      const db = xavBitm(d);
      const sb = xavBitm(s);
      const bsxP = xavAmirBsxCmoveP(ins, prevIns);
      const a0 = (al_truthy(bsxP) ? xavI2(prevIns) : d);
      const a0b = xavBitm(a0);
      const amask = al_at(st, 3n);
      const aux = al_at(st, 8n);
      const fpm = al_at(st, 10n);
      const clr = (al_wrap((db << 21n)) | al_wrap((db << 37n)));
      const setA = (
        (al_truthy(xavAmirAdrRegP(a0, amask, aux, fpm, cd)) ||
          al_truthy(xavAmirAdrRegP(s, amask, aux, fpm, cd)))
          ? al_wrap((db << 21n))
          : 0n
      );
      const setP = (((xavCdPtr60(cd) & (a0b | sb)) === 0n) ? 0n : al_wrap((db << 37n)));
      return ((((cd & clr) === 0n) ? cd : (cd & (clr ^ -1n))) | (setA | setP));
    }
    case 40n:
    case 42n:
    case 44n:
    case 120n:
    case 187n:
    case 246n:
    case 247n:
    {
      const rsp = al_at(st, 0n);
      const framed = xavFlagPm(al_at(st, 2n), 1n);
      const fpm = al_at(st, 10n);
      const db = (xavBitm(xavI1(ins)) & 65487n);
      const clr = (al_wrap((db << 21n)) | al_wrap((db << 37n)));
      const setA = (
        ((!(xavFpBaseEa(xavI2(ins), rsp, framed, fpm) === null)) ||
          (!(xavFpBaseEa(xavI3(ins), rsp, framed, fpm) === null)))
          ? al_wrap((db << 21n))
          : 0n
      );
      return ((((cd & clr) === 0n) ? cd : (cd & (clr ^ -1n))) | setA);
    }
    case 80n:
    case 84n:
    case 93n:
    case 132n:
    case 260n:
    case 271n:
    case 272n:
    {
      const db = (xavBitm(xavI1(ins)) & 65487n);
      const clr = (al_wrap((db << 21n)) | al_wrap((db << 37n)));
      return ((((cd & clr) === 0n) ? cd : (cd & (clr ^ -1n))) | (al_truthy(xavCdK57P(cd)) ? al_wrap((db << 21n)) : 0n));
    }
    case 79n:
    case 92n:
    case 259n:
    {
      if (((!al_truthy(xavCdK57P(cd))) &&
        (al_truthy(xavAmirAdrRegP(xavI2(ins), al_at(st, 3n), al_at(st, 8n), al_at(st, 10n), cd)) ||
          al_truthy(xavAmirNfxPtrP(al_at(st, 9n), cd, xavI2(ins)))))) {
        return (cd | 9007199254740992n);
      } else {
        return cd;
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
      if (al_truthy(xavCdK57P(cd))) {
        return cd;
      } else {
        return xavAmirAdrCdXmmLd(ins, op, st, cd);
      }
    }
    case 96n:
    case 98n:
    case 107n:
    case 115n:
    case 122n:
    case 128n:
    case 151n:
    {
      const fpm = al_at(st, 10n);
      if ((al_truthy(xavCdK57P(cd)) &&
        (!al_truthy(xavCdK59P(cd))) &&
        (!al_truthy(xavFpmBareP(fpm))) &&
        al_truthy(xavAmirTcbAnyWordP(xavI1(ins), xavI2(ins), 1n, fpm)))) {
        return (cd | 36028797018963968n);
      } else {
        return cd;
      }
    }
    case 17n:
    {
      if (((!al_truthy(xavCdK58P(cd))) &&
        stringp(xavI1(ins)) &&
        al_truthy(xavStrStartsWithP(xavI1(ins), "xpc_")) &&
        (al_truthy(xavAmirAdrRegP(xavI2(ins), al_at(st, 3n), al_at(st, 8n), al_at(st, 10n), cd)) ||
          al_truthy(xavAmirNfxPtrP(al_at(st, 9n), cd, xavI2(ins)))))) {
        return (cd | 18014398509481984n);
      } else {
        return cd;
      }
    }
    case 71n:
    {
      if (((!al_truthy(xavCdK59P(cd))) &&
        numberp(xavI1(ins)) &&
        al_truthy(xavAmirTcAnyWordP(xavI1(ins), 8n)) &&
        al_truthy(xavAmirAdrTaintSrcP(xavI2(ins), al_at(st, 0n), xavFlagPm(al_at(st, 2n), 1n), al_at(st, 3n), al_at(st, 8n), al_at(st, 9n), al_at(st, 10n), cd)))) {
        return (cd | 36028797018963968n);
      } else {
        return cd;
      }
    }
    default:
    {
      return xavAmirAdrCdAlu(ins, prevIns, op, st, cd, rw);
    }
  }
}

/** Track AIR GC-slot range `[-8*(nslots+1)..-16]`, `'clob`, `'adr`, `'fx`, `'nfx` (pointer) and `'nfx-nil` (nil-only) for `mov-mr` (3). */
// local
/** @param {readonly unknown[]} ins @param {bigint} rsp @param {boolean} framed @param {bigint} amask @param {bigint} aux @param {bigint} vk @param {XaiRslotsMap} rslots @param {bigint} nfx @param {XaiFpMap} fpm @param {bigint} cd */
function xavAmirVkMovMr(ins, rsp, framed, amask, aux, vk, rslots, nfx, fpm, cd) {
  const base = xavI1(ins);
  const off = xavI2(ins);
  const src = xavI3(ins);
  const be = xavFpBaseEa(base, rsp, framed, fpm);
  if ((al_truthy(framed) && numberp(be))) {
    const roff = al_wrap((al_wrap((be + off)) + 8n));
    if ((((roff & 7n) === 0n) && (roff <= -16n))) {
      const sk = xavVkGet(vk, src);
      if ((!((xavCdDead(cd) & xavBitm(src)) === 0n))) {
        return [vk, xavRsPut(rslots, roff, sym("clob")), nfx];
      } else if (al_truthy(xavAmirAdrRegP(src, amask, aux, fpm, cd))) {
        return [vk, xavRsPut(rslots, roff, sym("adr")), nfx];
      } else if (((sk === 1n) && al_truthy(xavAmirFxHasP(aux, src)))) {
        return [vk, xavRsPut(rslots, roff, sym("fx")), nfx];
      } else if (((sk === 2n) || (sk === 0n))) {
        return [vk, xavRsPut(rslots, roff, true), nfx];
      } else if (al_truthy(xavNfxP(nfx, src))) {
        return [vk, xavRsPut(
          rslots,
          roff,
          (
            ((!al_truthy(xavCdNp60P(cd))) || al_truthy(xavAmirNfxPtrP(nfx, cd, src)))
              ? sym("nfx")
              : sym("nfx-nil")
          )
        ), nfx];
      } else {
        return [vk, xavRsDel(rslots, roff), nfx];
      }
    } else {
      const r1 = xavAmirTaintStoreRange(roff, al_wrap((roff + 8n)), rslots);
      return [vk, (
        al_truthy(xavAmirAdrRegP(src, amask, aux, fpm, cd))
          ? xavAmirAdrStoreRangeAll(xavAlignDown8(roff), al_wrap((roff + 8n)), r1)
          : r1
      ), nfx];
    }
  } else {
    return [vk, rslots, nfx];
  }
}

/**
 * Track partial 1-/2-/4-byte GPR frame stores (`39`/`144`/`136`): apply coverage-aware raw tainting (preserving
 * partially covered `'uninit` and `'adr` slots) and mark overlapped slots `'adr` when `src` carries address provenance.
 */
/** @param {readonly unknown[]} ins @param {bigint} width @param {bigint} rsp @param {boolean} framed @param {bigint} amask @param {bigint} aux @param {bigint} vk @param {XaiRslotsMap} rslots @param {bigint} nfx @param {XaiFpMap} fpm @param {bigint} cd */
function xavAmirVkPartialMr(ins, width, rsp, framed, amask, aux, vk, rslots, nfx, fpm, cd) {
  const base = xavI1(ins);
  const off = xavI2(ins);
  const src = xavI3(ins);
  const be = xavFpBaseEa(base, rsp, framed, fpm);
  if ((al_truthy(framed) && numberp(be))) {
    const roff = al_wrap((al_wrap((be + off)) + 8n));
    const r1 = xavAmirTaintStoreRange(roff, al_wrap((roff + width)), rslots);
    return [vk, (
      al_truthy(xavAmirAdrRegP(src, amask, aux, fpm, cd))
        ? xavAmirAdrStoreRangeAll(xavAlignDown8(roff), al_wrap((roff + width)), r1)
        : r1
    ), nfx];
  } else {
    return [vk, rslots, nfx];
  }
}

/**
 * Update `rslots` for a framed lock RMW (`72`/`73`/`74`) at `roff` with source GPR `src`: taint overlapped slots raw,
 * and mark overlapped/aligned slots `'adr` when `src` carries address/pointer provenance or `xadd`/`cmpxchg` updates an `'adr` slot.
 */
/** @param {bigint} op @param {bigint} roff @param {bigint} src @param {bigint} amask @param {bigint} aux @param {bigint} nfx @param {XaiRslotsMap} rslots @param {XaiFpMap} fpm @param {bigint} cd @returns {XaiRslotsMap} */
function xavAmirRmwRslots(op, roff, src, amask, aux, nfx, rslots, fpm, cd) {
  const r1 = xavAmirTaintStoreRange(roff, al_wrap((roff + 8n)), rslots);
  const srcAdr = al_or(xavAmirAdrRegP(src, amask, aux, fpm, cd), () => xavAmirNfxPtrP(nfx, cd, src));
  const keepOldAdr = (
    (al_bool((op === 72n)) || al_bool((op === 74n))) &&
    (
      al_bool(((roff & 7n) === 0n)) &&
      (al_bool((roff <= -16n)) && al_eq(xavRsGet(rslots, roff), sym("adr")))
    )
  );
  if (al_truthy(srcAdr)) {
    return xavAmirAdrStoreRangeAll(xavAlignDown8(roff), al_wrap((roff + 8n)), r1);
  } else if (al_truthy(keepOldAdr)) {
    return xavRsPut(r1, roff, sym("adr"));
  } else {
    return r1;
  }
}

/**
 * Update `(vk, rslots, nfx)` for `lea dst, [r12 + disp]` when `r12` is borrowed in a no-heap-regs frame (outside `amask`),
 * treating `r12` as an ordinary GPR so `lea d, [r12+1]` cannot forge a tagged pointer and `lea d, [r12+0]` stays in sync with key 60.
 */
/** @param {bigint} dst @param {bigint} disp @param {bigint} vk @param {XaiRslotsMap} rslots @param {bigint} nfx @param {XaiStrSet} codeLbls */
function xavAmirVkLeaBorrowedR12(dst, disp, prevIns, vk, rslots, nfx, codeLbls) {
  const lo = (disp & 7n);
  const bk = xavVkGet(vk, 12n);
  const bnfx = xavNfxP(nfx, 12n);
  const isStaticTag = xavAmirStaticTagP(prevIns, 12n, disp, codeLbls);
  const k = (al_truthy(isStaticTag) ? 1n : ((bk === 2n) ? 2n : ((!(lo === 0n)) ? 2n : ((al_truthy(bnfx) && (!(disp === 0n))) ? 2n : ((bk === 1n) ? 1n : 3n)))));
  const dnfx = (
    al_truthy(isStaticTag)
      ? isStaticTag
      : (al_truthy(bnfx) ? (al_bool((disp === 0n)) && al_bool((!(k === 2n)))) : null)
  );
  return [xavVkSet(vk, dst, k), rslots, xavNfxPut(nfx, dst, dnfx)];
}

/** Negative MIR tests 673..691: R2-03 address re-tagging via shr/shl, imul, lea-sib scale 3, and -8/and-rr, sub/neg, and push/pop r12 stays raw. */
// local
function xavAirNegativeTestsR203() {
  return [
    xavAmirNeg("air-mir-neg-adr-shr3-shl3-imul1-rbp", "xfn_n3r49_673", 2n, true, [0n, "xfn_n3r49_673"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [1n, 0n, 5n], [35n, 0n, 3n], [34n, 0n, 3n], [4n, 11n, 1n], [37n, 0n, 11n], [1n, 3n, 0n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-adr-shr3-shl3-rbp", "xfn_n3r49_674", 2n, true, [0n, "xfn_n3r49_674"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [1n, 0n, 5n], [35n, 0n, 3n], [34n, 0n, 3n], [1n, 3n, 0n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-adr-shr3-shl3-guard-rbp", "xfn_n3r49_675", 2n, true, [0n, "xfn_n3r49_675"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [1n, 0n, 5n], [35n, 0n, 3n], [34n, 0n, 3n], [13n, 0n, 7n], [5n, "ne", 9n], [1n, 3n, 0n], [9n, "rt_b_cons"], [0n, 9n], [4n, 0n, 8n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-adr-shr3-imul8-tcbase", "xfn_n3r49_676", 2n, true, [0n, "xfn_n3r49_676"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [70n, 0n, 0n], [35n, 0n, 3n], [4n, 11n, 8n], [37n, 0n, 11n], [1n, 3n, 0n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-adr-shr3-imulrri8-rbp", "xfn_n3r49_677", 2n, true, [0n, "xfn_n3r49_677"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [1n, 0n, 5n], [35n, 0n, 3n], [77n, 3n, 0n, 8n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-adr-andri-rbp", "xfn_n3r49_678", 2n, true, [0n, "xfn_n3r49_678"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [1n, 0n, 5n], [31n, 0n, -8n], [1n, 3n, 0n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-adr-andri-retaddr", "xfn_n3r49_679", 2n, true, [0n, "xfn_n3r49_679"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [2n, 0n, 5n, 8n], [31n, 0n, -8n], [1n, 3n, 0n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-adr-andri-fresh-ptr", "xfn_n3r49_680", 2n, true, [0n, "xfn_n3r49_680"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [14n, 0n, 12n, 1n], [31n, 0n, -8n], [1n, 3n, 0n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-adr-sub-neg-shr-shl-rbp", "xfn_n3r49_681", 2n, true, [0n, "xfn_n3r49_681"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [1n, 0n, 5n], [4n, 1n, 0n], [24n, 1n, 0n], [61n, 1n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-adr-push-pop-r12", "xfn_n3r49_682", 2n, true, [0n, "xfn_n3r49_682"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [1n, 0n, 12n], [18n, 0n], [19n, 1n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-adr-leasib-scale3-rbp-shr", "xfn_n3r61_683", 2n, true, [0n, "xfn_n3r61_683"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [1n, 0n, 5n], [35n, 0n, 3n], [24n, 1n, 1n], [148n, 3n, 1n, 0n, 3n, 0n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-adr-leasib-scale3-rbp", "xfn_n3r61_684", 2n, true, [0n, "xfn_n3r61_684"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [1n, 0n, 5n], [24n, 1n, 1n], [148n, 3n, 1n, 0n, 3n, 0n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-adr-leasib-scale3-rbp-d8", "xfn_n3r61_685", 2n, true, [0n, "xfn_n3r61_685"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [1n, 0n, 5n], [24n, 1n, 1n], [148n, 3n, 1n, 0n, 3n, 8n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-adr-leasib-scale3-r12", "xfn_n3r61_686", 2n, true, [0n, "xfn_n3r61_686"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [24n, 1n, 1n], [148n, 3n, 1n, 12n, 3n, 0n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-adr-leasib-scale3-retaddr", "xfn_n3r61_687", 2n, true, [0n, "xfn_n3r61_687"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [2n, 0n, 5n, 8n], [24n, 1n, 1n], [148n, 3n, 1n, 0n, 3n, 0n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-adr-shr4-shl4-rbp", "xfn_n3r61_688", 2n, true, [0n, "xfn_n3r61_688"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [1n, 0n, 5n], [35n, 0n, 4n], [34n, 0n, 4n], [1n, 3n, 0n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-adr-shr3-imulrri16-rbp", "xfn_n3r61_689", 2n, true, [0n, "xfn_n3r61_689"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [1n, 0n, 5n], [35n, 0n, 3n], [77n, 3n, 0n, 16n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-adr-andrr-rbp", "xfn_n3r61_690", 2n, true, [0n, "xfn_n3r61_690"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [1n, 0n, 5n], [4n, 1n, -8n], [26n, 0n, 1n], [1n, 3n, 0n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-adr-andrr-fresh-ptr", "xfn_n3r61_691", 2n, true, [0n, "xfn_n3r61_691"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [14n, 0n, 12n, 1n], [4n, 1n, -8n], [26n, 0n, 1n], [1n, 3n, 0n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n])
  ];
}

/** Negative MIR tests 692..712: R63 LOW-1 SIB-indexed load / XMM round-trip provenance bypasses and MED-1 k38 delivery. */
// local
function xavAirNegativeTestsR203SibXmm() {
  return [
    xavAmirNeg("air-mir-neg-adr-sib44-retaddr-shr-shl", "xfn_n3r63_692", 2n, true, [0n, "xfn_n3r63_692"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [24n, 1n, 1n], [44n, 0n, 5n, 1n, 8n], [35n, 0n, 3n], [34n, 0n, 3n], [1n, 3n, 0n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-adr-sib44-savedrbp-andri", "xfn_n3r63_693", 2n, true, [0n, "xfn_n3r63_693"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [24n, 1n, 1n], [44n, 0n, 5n, 1n, 0n], [31n, 0n, -8n], [1n, 3n, 0n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-adr-sib44-savedrbp-andrr", "xfn_n3r63_694", 2n, true, [0n, "xfn_n3r63_694"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [24n, 1n, 1n], [44n, 0n, 5n, 1n, 0n], [4n, 2n, -8n], [26n, 0n, 2n], [1n, 3n, 0n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-adr-sib44-retaddr-leasib3", "xfn_n3r63_695", 2n, true, [0n, "xfn_n3r63_695"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [24n, 1n, 1n], [44n, 0n, 5n, 1n, 8n], [35n, 0n, 3n], [24n, 2n, 2n], [148n, 3n, 2n, 0n, 3n, 0n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-adr-sib44-retaddr-imul8", "xfn_n3r63_696", 2n, true, [0n, "xfn_n3r63_696"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [24n, 1n, 1n], [44n, 0n, 5n, 1n, 8n], [35n, 0n, 3n], [77n, 3n, 0n, 8n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-adr-xmm95-retaddr-shr-shl", "xfn_n3r63_697", 2n, true, [0n, "xfn_n3r63_697"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [95n, 0n, 5n, 8n], [80n, 0n, 0n], [35n, 0n, 3n], [34n, 0n, 3n], [1n, 3n, 0n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-adr-xmm95-savedrbp-andrr", "xfn_n3r63_698", 2n, true, [0n, "xfn_n3r63_698"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [95n, 0n, 5n, 0n], [80n, 0n, 0n], [4n, 2n, -8n], [26n, 0n, 2n], [1n, 3n, 0n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-adr-sib44-rspbase-retaddr", "xfn_n3r63_699", 2n, true, [0n, "xfn_n3r63_699"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [24n, 1n, 1n], [44n, 0n, 4n, 1n, 88n], [35n, 0n, 3n], [34n, 0n, 3n], [1n, 3n, 0n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-adr-r12spill-sib44-shr-shl", "xfn_n3r63_700", 2n, true, [0n, "xfn_n3r63_700"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [3n, 5n, -48n, 12n], [24n, 1n, 1n], [44n, 0n, 5n, 1n, -48n], [35n, 0n, 3n], [34n, 0n, 3n], [1n, 3n, 0n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-adr-sib120-retaddr-shl3", "xfn_n3r63_701", 2n, true, [0n, "xfn_n3r63_701"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [24n, 1n, 1n], [120n, 0n, 5n, 1n, 8n], [34n, 0n, 3n], [1n, 3n, 0n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-adr-sib44-rbpcopy-retaddr", "xfn_n3r63_702", 2n, true, [0n, "xfn_n3r63_702"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [1n, 2n, 5n], [24n, 1n, 1n], [44n, 0n, 2n, 1n, 8n], [35n, 0n, 3n], [34n, 0n, 3n], [1n, 3n, 0n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-adr-xmm79-r12-shr-shl", "xfn_n3r63_703", 2n, true, [0n, "xfn_n3r63_703"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [79n, 0n, 12n], [80n, 0n, 0n], [35n, 0n, 3n], [34n, 0n, 3n], [1n, 3n, 0n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-adr-retaddr-xmm79-shr-shl", "xfn_n3r63_704", 2n, true, [0n, "xfn_n3r63_704"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [2n, 0n, 5n, 8n], [79n, 0n, 0n], [80n, 0n, 0n], [35n, 0n, 3n], [34n, 0n, 3n], [1n, 3n, 0n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-adr-freshptr-xmm79-andri", "xfn_n3r63_705", 2n, true, [0n, "xfn_n3r63_705"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [14n, 0n, 12n, 1n], [79n, 0n, 0n], [80n, 0n, 0n], [31n, 0n, -8n], [1n, 3n, 0n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-adr-sib40-retaddr-2byte-or", "xfn_n3r63_706", 2n, true, [0n, "xfn_n3r63_706"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [24n, 1n, 1n], [40n, 0n, 5n, 1n, 8n], [40n, 2n, 5n, 1n, 9n], [34n, 2n, 8n], [25n, 0n, 2n], [34n, 0n, 3n], [1n, 3n, 0n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-adr-sib42-retaddr-2dword-or", "xfn_n3r63_707", 2n, true, [0n, "xfn_n3r63_707"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [24n, 1n, 1n], [42n, 0n, 5n, 1n, 8n], [42n, 2n, 5n, 1n, 12n], [34n, 2n, 32n], [25n, 0n, 2n], [35n, 0n, 3n], [34n, 0n, 3n], [1n, 3n, 0n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-adr-sib44-gcslot-andrr", "xfn_n3r63_708", 2n, true, [0n, "xfn_n3r63_708"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [24n, 1n, 1n], [44n, 0n, 5n, 1n, -24n], [4n, 2n, -8n], [26n, 0n, 2n], [1n, 3n, 0n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-adr-xmm97-retaddr-andrr", "xfn_n3r63_709", 2n, true, [0n, "xfn_n3r63_709"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [97n, 0n, 5n, 8n], [80n, 0n, 0n], [4n, 2n, -8n], [26n, 0n, 2n], [1n, 3n, 0n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-adr-xmm114-savedrbp-shl3", "xfn_n3r63_710", 2n, true, [0n, "xfn_n3r63_710"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [114n, 0n, 5n, 0n], [80n, 0n, 0n], [34n, 0n, 3n], [1n, 3n, 0n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-adr-sib44-retaddr-cmov-andrr", "xfn_n3r63_711", 2n, true, [0n, "xfn_n3r63_711"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [24n, 1n, 1n], [44n, 0n, 5n, 1n, 8n], [4n, 2n, 0n], [13n, 1n, 7n], [76n, "e", 2n, 0n], [4n, 6n, -8n], [26n, 2n, 6n], [1n, 3n, 2n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r63-deliver-adr-k38", "xfn_n3r63_712", 0n, true, [0n, "xfn_n3r63_712"], [18n, 5n], [1n, 5n, 4n], [20n, 0n], [2n, 7n, 5n, 8n], [7n, "rt_unwind_return"])
  ];
}

/** Negative MIR tests 713..730: R65 LOW-1 XMM taint routes (cvt, magic cvtt, pmovmskb, XMM spill, upper lanes, 'nfx GC slots) and key-39 join. */
// local
function xavAirNegativeTestsR65Xmm() {
  return [
    xavAmirNeg("air-mir-neg-r65-cvt92-93-retaddr", "xfn_n3r65_713", 2n, true, [0n, "xfn_n3r65_713"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [2n, 0n, 5n, 8n], [92n, 0n, 0n], [93n, 0n, 0n], [35n, 0n, 3n], [34n, 0n, 3n], [1n, 3n, 0n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r65-cvt92-93-r12", "xfn_n3r65_714", 2n, true, [0n, "xfn_n3r65_714"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [92n, 0n, 12n], [93n, 0n, 0n], [35n, 0n, 3n], [34n, 0n, 3n], [1n, 3n, 0n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r65-cvt92-93-savedrbp-andri", "xfn_n3r65_715", 2n, true, [0n, "xfn_n3r65_715"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [2n, 0n, 5n, 0n], [92n, 1n, 0n], [93n, 0n, 1n], [31n, 0n, -8n], [1n, 3n, 0n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r65-movq-magic-cvtt-retaddr", "xfn_n3r65_716", 2n, true, [0n, "xfn_n3r65_716"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [2n, 0n, 5n, 8n], [79n, 0n, 0n], [4n, 1n, 4841369599423283200n], [79n, 1n, 1n], [83n, 0n, 1n], [87n, 0n, 1n], [93n, 2n, 0n], [35n, 2n, 3n], [34n, 2n, 3n], [1n, 3n, 2n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r65-pmovmskb84-retaddr", "xfn_n3r65_717", 2n, true, [0n, "xfn_n3r65_717"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [2n, 0n, 5n, 8n], [79n, 0n, 0n], [84n, 1n, 0n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r65-vpmovmskb132-retaddr", "xfn_n3r65_718", 2n, true, [0n, "xfn_n3r65_718"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [2n, 0n, 5n, 8n], [79n, 0n, 0n], [132n, 1n, 0n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r65-xmmst96-scratch-reload", "xfn_n3r65_719", 2n, true, [0n, "xfn_n3r65_719"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [2n, 0n, 5n, 8n], [79n, 0n, 0n], [96n, 5n, -48n, 0n], [2n, 1n, 5n, -48n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r65-xmmst151-scratch-reload", "xfn_n3r65_720", 2n, true, [0n, "xfn_n3r65_720"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [2n, 0n, 5n, 8n], [79n, 0n, 0n], [151n, 5n, -48n, 0n], [2n, 1n, 5n, -48n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r65-ymm127-hdr-span-hi", "xfn_n3r65_721", 2n, true, [0n, "xfn_n3r65_721"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [127n, 0n, 5n, -16n], [112n, 1n, 0n, 1n], [80n, 2n, 1n], [35n, 2n, 3n], [34n, 2n, 3n], [1n, 3n, 2n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r65-ymm106-hdr-span-lane3", "xfn_n3r65_722", 2n, true, [0n, "xfn_n3r65_722"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [106n, 0n, 5n, -24n], [112n, 1n, 0n, 1n], [153n, 1n, 1n], [80n, 2n, 1n], [35n, 2n, 3n], [34n, 2n, 3n], [1n, 3n, 2n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r65-xmm81-adr-upper-lane", "xfn_n3r65_723", 2n, true, [0n, "xfn_n3r65_723"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [2n, 0n, 5n, 8n], [3n, 5n, -48n, 0n], [81n, 1n, 5n, -56n], [153n, 1n, 1n], [80n, 2n, 1n], [35n, 2n, 3n], [34n, 2n, 3n], [1n, 3n, 2n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r65-cvt92-93-freshptr-andri", "xfn_n3r65_724", 2n, true, [0n, "xfn_n3r65_724"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [14n, 0n, 12n, 1n], [92n, 0n, 0n], [93n, 1n, 0n], [31n, 1n, -8n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r65-xmmst115-ss-reload", "xfn_n3r65_725", 2n, true, [0n, "xfn_n3r65_725"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [2n, 0n, 5n, 8n], [79n, 0n, 0n], [115n, 5n, -48n, 0n], [2n, 1n, 5n, -48n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r65-ymmst128-scratch-reload", "xfn_n3r65_726", 2n, true, [0n, "xfn_n3r65_726"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [2n, 0n, 5n, 8n], [79n, 0n, 0n], [128n, 5n, -80n, 0n], [2n, 1n, 5n, -80n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r65-xmm95-nfxslot-andri", "xfn_n3r65_727", 2n, true, [0n, "xfn_n3r65_727"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [4n, 7n, 7n], [4n, 6n, 7n], [9n, "rt_b_cons"], [0n, 50n], [3n, 5n, -24n, 0n], [95n, 0n, 5n, -24n], [80n, 1n, 0n], [31n, 1n, -8n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r65-xmm95-nfxslot-shrshl", "xfn_n3r65_728", 2n, true, [0n, "xfn_n3r65_728"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [4n, 7n, 7n], [4n, 6n, 7n], [9n, "rt_b_cons"], [0n, 50n], [3n, 5n, -24n, 0n], [95n, 0n, 5n, -24n], [80n, 1n, 0n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r65-xmm81-nfxslot-lane-andri", "xfn_n3r65_729", 2n, true, [0n, "xfn_n3r65_729"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [4n, 7n, 7n], [4n, 6n, 7n], [9n, "rt_b_cons"], [0n, 50n], [3n, 5n, -24n, 0n], [81n, 0n, 5n, -32n], [153n, 0n, 0n], [80n, 1n, 0n], [31n, 1n, -8n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r65-join-xmm-taint-one-arm", "xfn_n3r65_730", 2n, true, [0n, "xfn_n3r65_730"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [2n, 0n, 5n, 8n], [28n, 2n, 2n], [5n, "e", 77n], [79n, 0n, 0n], [0n, 77n], [80n, 1n, 0n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n])
  ];
}

/** Negative MIR tests 731..742: R65 LOW-2 profiling-counter and writable TC-word round trips, plus MED-1 real-pointer controls. */
// local
function xavAirNegativeTestsR65XpcTc() {
  return [
    xavAmirNeg("air-mir-neg-r65-xpc-retaddr-retag", "xfn_n3r65_731", 2n, true, [0n, "xfn_n3r65_731"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [2n, 0n, 5n, 8n], [17n, "xpc_0", 0n], [16n, 1n, "xpc_0"], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r65-xpc-r12-retag", "xfn_n3r65_732", 2n, true, [0n, "xfn_n3r65_732"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [17n, "xpc_0", 12n], [16n, 1n, "xpc_0"], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r65-xpc-join-one-arm", "xfn_n3r65_733", 2n, true, [0n, "xfn_n3r65_733"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [2n, 0n, 5n, 8n], [28n, 2n, 2n], [5n, "e", 77n], [17n, "xpc_0", 0n], [0n, 77n], [16n, 1n, "xpc_0"], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r65-xpc-freshptr-andri", "xfn_n3r65_734", 2n, true, [0n, "xfn_n3r65_734"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [14n, 0n, 12n, 1n], [17n, "xpc_0", 0n], [16n, 1n, "xpc_0"], [31n, 1n, -8n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r65-gs328-fuel-retaddr", "xfn_n3r65_735", 2n, true, [0n, "xfn_n3r65_735"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [2n, 0n, 5n, 8n], [71n, 328n, 0n], [70n, 1n, 328n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r65-gs216-mvcnt-retaddr", "xfn_n3r65_736", 2n, true, [0n, "xfn_n3r65_736"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [2n, 0n, 5n, 8n], [71n, 216n, 0n], [70n, 1n, 216n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r65-gs328-fuel-r12-andri", "xfn_n3r65_737", 2n, true, [0n, "xfn_n3r65_737"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [71n, 328n, 12n], [70n, 1n, 328n], [31n, 1n, -8n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r65-tcb-fuel-store-reload", "xfn_n3r65_738", 2n, true, [0n, "xfn_n3r65_738"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [70n, 2n, 0n], [2n, 0n, 5n, 8n], [3n, 2n, 328n, 0n], [2n, 1n, 2n, 328n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r65-gs-store-tcb-reload", "xfn_n3r65_739", 2n, true, [0n, "xfn_n3r65_739"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [70n, 2n, 0n], [2n, 0n, 5n, 8n], [71n, 328n, 0n], [2n, 1n, 2n, 328n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r65-tcb-store-gs-reload-mvcnt", "xfn_n3r65_740", 2n, true, [0n, "xfn_n3r65_740"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [70n, 2n, 0n], [2n, 0n, 5n, 8n], [3n, 2n, 216n, 0n], [70n, 1n, 216n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r65-ptr-path-fxand", "xfn_n3r65_741", 2n, true, [0n, "xfn_n3r65_741"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [4n, 7n, 7n], [4n, 6n, 7n], [9n, "rt_b_cons"], [0n, 50n], [1n, 1n, 0n], [28n, 2n, 2n], [5n, "e", 77n], [4n, 1n, 8n], [0n, 77n], [31n, 1n, 1073741816n], [3n, 5n, -24n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r65-ptr-spill-fxand", "xfn_n3r65_742", 2n, true, [0n, "xfn_n3r65_742"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [4n, 7n, 7n], [4n, 6n, 7n], [9n, "rt_b_cons"], [0n, 50n], [3n, 5n, -24n, 0n], [28n, 2n, 2n], [5n, "e", 77n], [142n, 5n, -24n, 7n], [0n, 77n], [2n, 1n, 5n, -24n], [31n, 1n, 1073741816n], [3n, 5n, -24n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n])
  ];
}

/** Negative MIR tests 743..763: R67 LOW-2 thread-context return-address leaks via lock RMW and XMM loads/stores through 'tcb. */
// local
function xavAirNegativeTestsR67Tc() {
  return [
    xavAmirNeg("air-mir-neg-r67-tcb-fuel-xadd72", "xfn_n3r67_743", 2n, true, [0n, "xfn_n3r67_743"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [70n, 2n, 0n], [2n, 0n, 5n, 8n], [71n, 328n, 0n], [4n, 1n, 0n], [72n, 2n, 328n, 1n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r67-tcb-fuel-xchg73", "xfn_n3r67_744", 2n, true, [0n, "xfn_n3r67_744"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [70n, 2n, 0n], [2n, 0n, 5n, 8n], [71n, 328n, 0n], [4n, 1n, 0n], [73n, 2n, 328n, 1n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r67-tcb-fuel-cmpxchg74", "xfn_n3r67_745", 2n, true, [0n, "xfn_n3r67_745"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [70n, 2n, 0n], [2n, 1n, 5n, 8n], [71n, 328n, 1n], [4n, 0n, 0n], [4n, 1n, 0n], [74n, 2n, 328n, 1n], [35n, 0n, 3n], [34n, 0n, 3n], [1n, 3n, 0n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r67-tcb-mvcnt-xchg73", "xfn_n3r67_746", 2n, true, [0n, "xfn_n3r67_746"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [70n, 2n, 0n], [2n, 0n, 5n, 8n], [71n, 216n, 0n], [4n, 1n, 0n], [73n, 2n, 216n, 1n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r67-tcb-xadd72-store-gs-reload", "xfn_n3r67_747", 2n, true, [0n, "xfn_n3r67_747"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [70n, 2n, 0n], [2n, 0n, 5n, 8n], [72n, 2n, 328n, 0n], [70n, 1n, 328n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r67-tcb-xchg73-store-gs-reload", "xfn_n3r67_748", 2n, true, [0n, "xfn_n3r67_748"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [70n, 2n, 0n], [2n, 0n, 5n, 8n], [73n, 2n, 328n, 0n], [70n, 1n, 328n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r67-tcb-cmpxchg74-store-gs-reload", "xfn_n3r67_749", 2n, true, [0n, "xfn_n3r67_749"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [70n, 2n, 0n], [2n, 1n, 5n, 8n], [4n, 0n, 0n], [74n, 2n, 328n, 1n], [70n, 1n, 328n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r67-tcb-fuel-xmm95-movq", "xfn_n3r67_750", 2n, true, [0n, "xfn_n3r67_750"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [70n, 2n, 0n], [2n, 0n, 5n, 8n], [71n, 328n, 0n], [95n, 0n, 2n, 328n], [80n, 1n, 0n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r67-tcb-mvcnt-xmm111-movq", "xfn_n3r67_751", 2n, true, [0n, "xfn_n3r67_751"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [70n, 2n, 0n], [2n, 0n, 5n, 8n], [71n, 216n, 0n], [111n, 0n, 2n, 216n], [80n, 1n, 0n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r67-tcb-fuel-xmm114-shl3", "xfn_n3r67_752", 2n, true, [0n, "xfn_n3r67_752"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [70n, 2n, 0n], [2n, 0n, 5n, 8n], [71n, 328n, 0n], [114n, 0n, 2n, 328n], [80n, 1n, 0n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r67-tcb-mvcnt-xmm126-shl3", "xfn_n3r67_753", 2n, true, [0n, "xfn_n3r67_753"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [70n, 2n, 0n], [2n, 0n, 5n, 8n], [71n, 216n, 0n], [126n, 0n, 2n, 216n], [80n, 1n, 0n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r67-tcb-fuel-xmm81-span16", "xfn_n3r67_754", 2n, true, [0n, "xfn_n3r67_754"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [70n, 2n, 0n], [2n, 0n, 5n, 8n], [71n, 328n, 0n], [81n, 0n, 2n, 320n], [153n, 0n, 0n], [80n, 1n, 0n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r67-tcb-fuel-xmm97-span16", "xfn_n3r67_755", 2n, true, [0n, "xfn_n3r67_755"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [70n, 2n, 0n], [2n, 0n, 5n, 8n], [71n, 328n, 0n], [97n, 0n, 2n, 320n], [153n, 0n, 0n], [80n, 1n, 0n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r67-tcb-fuel-xmm134-span16", "xfn_n3r67_756", 2n, true, [0n, "xfn_n3r67_756"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [70n, 2n, 0n], [2n, 0n, 5n, 8n], [71n, 328n, 0n], [134n, 0n, 2n, 320n], [153n, 0n, 0n], [80n, 1n, 0n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r67-tcb-fuel-xmm171-span16", "xfn_n3r67_757", 2n, true, [0n, "xfn_n3r67_757"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [70n, 2n, 0n], [2n, 0n, 5n, 8n], [71n, 328n, 0n], [171n, 0n, 2n, 320n], [153n, 0n, 0n], [80n, 1n, 0n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r67-tcb-fuel-xmm95-cvtt93", "xfn_n3r67_758", 2n, true, [0n, "xfn_n3r67_758"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [70n, 2n, 0n], [2n, 0n, 5n, 8n], [71n, 328n, 0n], [95n, 0n, 2n, 328n], [93n, 1n, 0n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r67-tcb-fuel-xmm95-pmovmskb84", "xfn_n3r67_759", 2n, true, [0n, "xfn_n3r67_759"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [70n, 2n, 0n], [2n, 0n, 5n, 8n], [71n, 328n, 0n], [95n, 0n, 2n, 328n], [84n, 1n, 0n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r67-xmm-st96-tcb-fuel-reload", "xfn_n3r67_760", 2n, true, [0n, "xfn_n3r67_760"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [70n, 2n, 0n], [2n, 0n, 5n, 8n], [79n, 0n, 0n], [96n, 2n, 328n, 0n], [70n, 1n, 328n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r67-xmm-st115-tcb-fuel-reload", "xfn_n3r67_761", 2n, true, [0n, "xfn_n3r67_761"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [70n, 2n, 0n], [2n, 0n, 5n, 8n], [79n, 0n, 0n], [115n, 2n, 328n, 0n], [70n, 1n, 328n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r67-xmm-st98-tcb-mvcnt-reload", "xfn_n3r67_762", 2n, true, [0n, "xfn_n3r67_762"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [70n, 2n, 0n], [2n, 0n, 5n, 8n], [79n, 0n, 0n], [98n, 2n, 216n, 0n], [70n, 1n, 216n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r67-xmm-st151-tcb-mvcnt-reload", "xfn_n3r67_763", 2n, true, [0n, "xfn_n3r67_763"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [70n, 2n, 0n], [2n, 0n, 5n, 8n], [79n, 0n, 0n], [151n, 2n, 216n, 0n], [70n, 1n, 216n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n])
  ];
}

/**
 * Negative MIR tests 978..985 (W8-7): the mv-count twins of R65/R67 thread-context return-address round trips
 * 738/739/747..750/760/761, whose fuel-slot fixtures W7-4's fuel integrity rule now refuses at the gs:[328] store
 * (before the k59 taint is reached): a return address stored to the 'tcb or direct mv-count word gs:[216] through
 * mov, lock xadd / xchg / cmpxchg or an XMM store reloads raw, so it never becomes a GC root.
 */
// local
function xavAirNegativeTestsR67Tc216() {
  return [
    xavAmirNeg("air-mir-neg-w87-tcb-mvcnt-store-reload", "xfn_w87t_975", 2n, true, [0n, "xfn_w87t_975"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [70n, 2n, 0n], [2n, 0n, 5n, 8n], [3n, 2n, 216n, 0n], [2n, 1n, 2n, 216n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-w87-gs-mvcnt-store-tcb-reload", "xfn_w87t_976", 2n, true, [0n, "xfn_w87t_976"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [70n, 2n, 0n], [2n, 0n, 5n, 8n], [71n, 216n, 0n], [2n, 1n, 2n, 216n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-w87-tcb-mvcnt-xadd72-gs-reload", "xfn_w87t_977", 2n, true, [0n, "xfn_w87t_977"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [70n, 2n, 0n], [2n, 0n, 5n, 8n], [72n, 2n, 216n, 0n], [70n, 1n, 216n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-w87-tcb-mvcnt-xchg73-gs-reload", "xfn_w87t_978", 2n, true, [0n, "xfn_w87t_978"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [70n, 2n, 0n], [2n, 0n, 5n, 8n], [73n, 2n, 216n, 0n], [70n, 1n, 216n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-w87-tcb-mvcnt-cmpxchg74-gs-reload", "xfn_w87t_979", 2n, true, [0n, "xfn_w87t_979"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [70n, 2n, 0n], [2n, 1n, 5n, 8n], [4n, 0n, 0n], [74n, 2n, 216n, 1n], [70n, 1n, 216n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-w87-xmm-st96-tcb-mvcnt-reload", "xfn_w87t_980", 2n, true, [0n, "xfn_w87t_980"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [70n, 2n, 0n], [2n, 0n, 5n, 8n], [79n, 0n, 0n], [96n, 2n, 216n, 0n], [70n, 1n, 216n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-w87-xmm-st115-tcb-mvcnt-reload", "xfn_w87t_981", 2n, true, [0n, "xfn_w87t_981"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [70n, 2n, 0n], [2n, 0n, 5n, 8n], [79n, 0n, 0n], [115n, 2n, 216n, 0n], [70n, 1n, 216n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-w87-tcb-mvcnt-xmm95-movq", "xfn_w87t_982", 2n, true, [0n, "xfn_w87t_982"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [70n, 2n, 0n], [2n, 0n, 5n, 8n], [3n, 2n, 216n, 0n], [95n, 0n, 2n, 216n], [80n, 1n, 0n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n])
  ];
}

/** Negative MIR tests: R69 MED-1 op 183 (`ror r64`) provenance propagation and Wave-10 no-heap-regs r12/r13 laundering. */
// local
function xavAirNegativeTestsR69W10Ror() {
  return [
    xavAmirNeg("air-mir-neg-r69-adr-ror183-shl3-rbp", "xfn_n3r69_764", 2n, true, [0n, "xfn_n3r69_764"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [1n, 0n, 5n], [183n, 0n, 3n], [34n, 0n, 3n], [1n, 3n, 0n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r69-nhr-r12-before-overwrite", "xfn_n3r69_765", 0n, true, [0n, "xfn_n3r69_765"], [18n, 5n], [1n, 5n, 4n], [20n, 1515870752n], [12n, 4n, 24n], [3n, 5n, -16n, 12n], [1n, 7n, 12n], [35n, 7n, 3n], [34n, 7n, 3n], [7n, "rt_unwind_return"]),
    xavAmirNeg("air-mir-neg-r69-nhr-r13-before-overwrite", "xfn_n3r69_766", 0n, true, [0n, "xfn_n3r69_766"], [18n, 5n], [1n, 5n, 4n], [20n, 1515870722n], [12n, 4n, 24n], [3n, 5n, -16n, 13n], [1n, 7n, 13n], [31n, 7n, -8n], [7n, "rt_unwind_return"]),
    xavAmirNeg("air-mir-neg-r69-nhr-r12-one-arm-launder", "xfn_n3r69_767", 0n, true, [0n, "xfn_n3r69_767"], [18n, 5n], [1n, 5n, 4n], [20n, 1515870752n], [12n, 4n, 24n], [3n, 5n, -16n, 12n], [28n, 7n, 7n], [5n, "e", 76n], [7n, 77n], [0n, 76n], [4n, 12n, 40n], [0n, 77n], [1n, 7n, 12n], [35n, 7n, 3n], [34n, 7n, 3n], [7n, "rt_unwind_return"]),
    xavAmirNeg("air-mir-neg-r69-nhr-r12-saved-slot-reload", "xfn_n3r69_768", 0n, true, [0n, "xfn_n3r69_768"], [18n, 5n], [1n, 5n, 4n], [20n, 1515870752n], [12n, 4n, 24n], [3n, 5n, -16n, 12n], [4n, 12n, 40n], [2n, 7n, 5n, -16n], [35n, 7n, 3n], [34n, 7n, 3n], [7n, "rt_unwind_return"]),
    xavAmirNeg("air-mir-neg-r69-nhr-r12-after-restore", "xfn_n3r69_769", 0n, true, [0n, "xfn_n3r69_769"], [18n, 5n], [1n, 5n, 4n], [20n, 1515870752n], [12n, 4n, 24n], [3n, 5n, -16n, 12n], [4n, 12n, 40n], [2n, 12n, 5n, -16n], [1n, 7n, 12n], [35n, 7n, 3n], [34n, 7n, 3n], [7n, "rt_unwind_return"]),
    xavAmirNeg("air-mir-neg-r69-adr-retaddr-fxguard", "xfn_n3r69_770", 2n, true, [0n, "xfn_n3r69_770"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [2n, 0n, 5n, 8n], [13n, 0n, 7n], [5n, "ne", 9n], [1n, 3n, 0n], [9n, "rt_b_cons"], [0n, 9n], [4n, 0n, 8n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n])
  ];
}

/**
 * Negative MIR tests 771..792: R71 LOW-1 `'adr` spill-slot lock RMW / partial-overwrite / unaligned-store seals,
 * running-count key-57 `'uninit` reload seal, and LOW-2 borrowed-r12 `lea` (op 14) key-60 / forgery fixtures.
 */
// local
function xavAirNegativeTestsR71RmwPartial() {
  return [
    xavAmirNeg("air-mir-neg-r71-rmw-xchg-retaddr", "xfn_n3r71_771", 2n, true, [0n, "xfn_n3r71_771"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [2n, 1n, 5n, 8n], [4n, 0n, 40n], [3n, 5n, -40n, 0n], [73n, 5n, -40n, 1n], [2n, 1n, 5n, -40n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r71-rmw-xadd-retaddr", "xfn_n3r71_772", 2n, true, [0n, "xfn_n3r71_772"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [2n, 1n, 5n, 8n], [4n, 0n, 0n], [3n, 5n, -40n, 0n], [72n, 5n, -40n, 1n], [2n, 1n, 5n, -40n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r71-rmw-cmpxchg-retaddr", "xfn_n3r71_773", 2n, true, [0n, "xfn_n3r71_773"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [2n, 1n, 5n, 8n], [4n, 0n, 0n], [3n, 5n, -40n, 0n], [74n, 5n, -40n, 1n], [2n, 1n, 5n, -40n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r71-rmw-xchg-r12copy", "xfn_n3r71_774", 2n, true, [0n, "xfn_n3r71_774"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [1n, 1n, 12n], [4n, 0n, 40n], [3n, 5n, -40n, 0n], [73n, 5n, -40n, 1n], [2n, 1n, 5n, -40n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r71-rmw-xchg-savedrbp", "xfn_n3r71_775", 2n, true, [0n, "xfn_n3r71_775"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [2n, 1n, 5n, 0n], [4n, 0n, 40n], [3n, 5n, -40n, 0n], [73n, 5n, -40n, 1n], [2n, 1n, 5n, -40n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r71-rmw-xadd-old-adr", "xfn_n3r71_776", 2n, true, [0n, "xfn_n3r71_776"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [2n, 1n, 5n, 8n], [3n, 5n, -40n, 1n], [4n, 0n, 0n], [72n, 5n, -40n, 0n], [2n, 1n, 5n, -40n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r71-rmw-cmpxchg-old-adr", "xfn_n3r71_777", 2n, true, [0n, "xfn_n3r71_777"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [2n, 1n, 5n, 8n], [3n, 5n, -40n, 1n], [4n, 0n, 0n], [74n, 5n, -40n, 0n], [2n, 1n, 5n, -40n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r71-partial8-over-adr", "xfn_n3r71_778", 2n, true, [0n, "xfn_n3r71_778"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [2n, 1n, 5n, 8n], [3n, 5n, -40n, 1n], [4n, 0n, 0n], [39n, 5n, -40n, 0n], [2n, 1n, 5n, -40n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r71-partial16-over-adr", "xfn_n3r71_779", 2n, true, [0n, "xfn_n3r71_779"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [2n, 1n, 5n, 8n], [3n, 5n, -40n, 1n], [4n, 0n, 0n], [144n, 5n, -34n, 0n], [2n, 1n, 5n, -40n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r71-partial32hi-over-adr", "xfn_n3r71_780", 2n, true, [0n, "xfn_n3r71_780"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [2n, 1n, 5n, 8n], [3n, 5n, -40n, 1n], [4n, 0n, 0n], [136n, 5n, -36n, 0n], [2n, 1n, 5n, -40n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r71-partial32hi-over-adr-r12", "xfn_n3r71_781", 2n, true, [0n, "xfn_n3r71_781"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [1n, 1n, 12n], [3n, 5n, -40n, 1n], [4n, 0n, 0n], [136n, 5n, -36n, 0n], [2n, 1n, 5n, -40n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r71-xmm-movss-over-adr", "xfn_n3r71_782", 2n, true, [0n, "xfn_n3r71_782"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [2n, 1n, 5n, 8n], [3n, 5n, -40n, 1n], [4n, 0n, 0n], [79n, 0n, 0n], [115n, 5n, -36n, 0n], [2n, 1n, 5n, -40n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r71-nhr-xchg-hp", "xfn_n3r71_783", 0n, true, [0n, "xfn_n3r71_783"], [18n, 5n], [1n, 5n, 4n], [20n, 1515870752n], [12n, 4n, 40n], [3n, 5n, -16n, 12n], [4n, 0n, 40n], [3n, 5n, -24n, 0n], [73n, 5n, -24n, 12n], [2n, 7n, 5n, -24n], [35n, 7n, 3n], [34n, 7n, 3n], [7n, "rt_unwind_return"]),
    xavAmirNeg("air-mir-neg-r71-nhr-xadd-hp", "xfn_n3r71_784", 0n, true, [0n, "xfn_n3r71_784"], [18n, 5n], [1n, 5n, 4n], [20n, 1515870752n], [12n, 4n, 40n], [3n, 5n, -16n, 12n], [4n, 0n, 0n], [3n, 5n, -24n, 0n], [72n, 5n, -24n, 12n], [2n, 7n, 5n, -24n], [35n, 7n, 3n], [34n, 7n, 3n], [7n, "rt_unwind_return"]),
    xavAmirNeg("air-mir-neg-r71-nhr-cmpxchg-hpcopy", "xfn_n3r71_785", 0n, true, [0n, "xfn_n3r71_785"], [18n, 5n], [1n, 5n, 4n], [20n, 1515870752n], [12n, 4n, 40n], [3n, 5n, -16n, 12n], [1n, 6n, 12n], [4n, 0n, 0n], [3n, 5n, -24n, 0n], [74n, 5n, -24n, 6n], [2n, 7n, 5n, -24n], [35n, 7n, 3n], [34n, 7n, 3n], [7n, "rt_unwind_return"]),
    xavAmirNeg("air-mir-neg-r71-nhr-partial32hi-hp", "xfn_n3r71_786", 0n, true, [0n, "xfn_n3r71_786"], [18n, 5n], [1n, 5n, 4n], [20n, 1515870752n], [12n, 4n, 40n], [3n, 5n, -16n, 12n], [3n, 5n, -24n, 12n], [4n, 0n, 0n], [136n, 5n, -20n, 0n], [2n, 7n, 5n, -24n], [35n, 7n, 3n], [34n, 7n, 3n], [7n, "rt_unwind_return"]),
    xavAmirNeg("air-mir-neg-r71-nhr-xchg-unsaved-r13", "xfn_n3r71_787", 0n, true, [0n, "xfn_n3r71_787"], [18n, 5n], [1n, 5n, 4n], [20n, 1515870752n], [12n, 4n, 40n], [3n, 5n, -16n, 12n], [1n, 6n, 13n], [4n, 0n, 40n], [3n, 5n, -24n, 0n], [73n, 5n, -24n, 6n], [2n, 7n, 5n, -24n], [35n, 7n, 3n], [34n, 7n, 3n], [7n, "rt_unwind_return"]),
    xavAmirNeg("air-mir-neg-r71-unaligned-movmr-r12", "xfn_n3r71_788", 2n, true, [0n, "xfn_n3r71_788"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [3n, 5n, -44n, 12n], [2n, 1n, 5n, -48n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r71-partial32-store-r12", "xfn_n3r71_789", 2n, true, [0n, "xfn_n3r71_789"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [136n, 5n, -40n, 12n], [2n, 1n, 5n, -40n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r71-nhr-r12-lea0-ptr60-andri", "xfn_n3r71_790", 0n, true, [0n, "xfn_n3r71_790"], [18n, 5n], [1n, 5n, 4n], [20n, 1515870752n], [12n, 4n, 24n], [3n, 5n, -16n, 12n], [16n, 12n, "xsym_0"], [14n, 7n, 12n, 0n], [31n, 7n, -8n], [7n, "rt_unwind_return"]),
    xavAmirNeg("air-mir-neg-r71-nhr-r12-lea1-forge", "xfn_n3r71_791", 0n, true, [0n, "xfn_n3r71_791"], [18n, 5n], [1n, 5n, 4n], [20n, 1515870752n], [12n, 4n, 24n], [3n, 5n, -16n, 12n], [4n, 12n, 40n], [14n, 7n, 12n, 1n], [7n, "rt_unwind_return"]),
    xavAmirNeg("air-mir-neg-r71-rc-k57-uninit-root", "xfn_n3r71_792", 4n, true, [0n, "xfn_n3r71_792"], [18n, 5n], [1n, 5n, 4n], [20n, 3n], [18n, 3n], [18n, 14n], [18n, 15n], [12n, 4n, 48n], [2n, 0n, 5n, 8n], [79n, 0n, 0n], [115n, 5n, -64n, 0n], [2n, 3n, 5n, -64n], [9n, "rt_b_cons"], [0n, 9n], [2n, 15n, 5n, -32n], [2n, 14n, 5n, -24n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r71-frameless-key56-right-merge", "xfn_n3r71_793", 0n, true, [0n, "xfn_n3r71_793"], [28n, 7n, 7n], [5n, "e", 76n], [2n, 0n, 4n, 0n], [7n, 77n], [0n, 76n], [4n, 0n, 40n], [0n, 77n], [35n, 0n, 3n], [34n, 0n, 3n], [1n, 7n, 0n], [7n, "rt_unwind_return"])
  ];
}

/**
 * Negative MIR tests 794..806: R73 LOW-1 `'adr` spill survival across frame-slot reuse (`pop`, `add`/`sub rsp`,
 * teardown/reframe A1..A4/A6) and LOW-2 mutation-killing fixtures for N3, N5 (R1/R1b), N9 (K1), N19 (E1/E1b/E1c), N21 (J4).
 */
// local
function xavAirNegativeTestsR73Low1Low2() {
  const callee = ["xfn_n3r73_callee", 0n, 80n, true, [[0n, "xfn_n3r73_callee"], [4n, 0n, 8n], [21n]]];
  return [
    xavAmirNeg("air-mir-neg-r73-a1-push-add-sub-reload", "xfn_n3r73_794", 2n, true, [0n, "xfn_n3r73_794"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [2n, 1n, 5n, 8n], [18n, 1n], [11n, 4n, 8n], [12n, 4n, 8n], [2n, 1n, 5n, -96n], [11n, 4n, 8n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r73-a2-push-pop-sub-reload", "xfn_n3r73_795", 2n, true, [0n, "xfn_n3r73_795"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [2n, 1n, 5n, 8n], [18n, 1n], [19n, 2n], [12n, 4n, 8n], [2n, 1n, 5n, -96n], [11n, 4n, 8n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r73-a3-spill-add-sub-reload", "xfn_n3r73_796", 2n, true, [0n, "xfn_n3r73_796"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [2n, 1n, 5n, 8n], [3n, 5n, -88n, 1n], [11n, 4n, 8n], [12n, 4n, 8n], [2n, 1n, 5n, -88n], [11n, 4n, 8n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r73-a4-push-add-sub-pop", "xfn_n3r73_797", 2n, true, [0n, "xfn_n3r73_797"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [2n, 1n, 5n, 8n], [18n, 1n], [11n, 4n, 8n], [12n, 4n, 8n], [19n, 1n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r73-a6-teardown-reframe-reload", "xfn_n3r73_798", 2n, true, [0n, "xfn_n3r73_798"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [2n, 1n, 5n, 8n], [3n, 5n, -40n, 1n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [2n, 1n, 5n, -40n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r73-n3-rmw-known-ptr-andm8", "xfn_n3r73_799", 2n, true, [0n, "xfn_n3r73_799"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [9n, "rt_b_cons"], [1n, 1n, 0n], [4n, 0n, 40n], [3n, 5n, -40n, 0n], [73n, 5n, -40n, 1n], [2n, 1n, 5n, -40n], [31n, 1n, -8n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r73-r1-rc-adr-across-gc-root", "xfn_n3r73_800", 4n, true, [0n, "xfn_n3r73_800"], [18n, 5n], [1n, 5n, 4n], [20n, 3n], [18n, 3n], [18n, 14n], [18n, 15n], [12n, 4n, 48n], [2n, 0n, 5n, 8n], [3n, 5n, -64n, 0n], [9n, "rt_b_cons"], [2n, 3n, 5n, -64n], [9n, "rt_b_cons"], [0n, 9n], [2n, 15n, 5n, -32n], [2n, 14n, 5n, -24n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r73-r1b-rc-adr-across-gc-launder", "xfn_n3r73_801", 4n, true, [0n, "xfn_n3r73_801"], [18n, 5n], [1n, 5n, 4n], [20n, 3n], [18n, 3n], [18n, 14n], [18n, 15n], [12n, 4n, 48n], [2n, 0n, 5n, 8n], [3n, 5n, -64n, 0n], [9n, "rt_b_cons"], [2n, 3n, 5n, -64n], [35n, 3n, 3n], [34n, 3n, 3n], [9n, "rt_b_cons"], [0n, 9n], [2n, 15n, 5n, -32n], [2n, 14n, 5n, -24n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r73-k1-rc-k57-uninit-pop-root", "xfn_n3r73_802", 4n, true, [0n, "xfn_n3r73_802"], [18n, 5n], [1n, 5n, 4n], [20n, 3n], [18n, 3n], [18n, 14n], [18n, 15n], [12n, 4n, 48n], [2n, 0n, 5n, 8n], [79n, 0n, 0n], [115n, 4n, 0n, 0n], [19n, 3n], [12n, 4n, 8n], [9n, "rt_b_cons"], [0n, 9n], [2n, 15n, 5n, -32n], [2n, 14n, 5n, -24n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    cons(
      "air-mir-neg-r73-e1-join-adr-clob-launder",
      [
        sym("xa-air-mir-dump"),
        "neg",
        null,
        null,
        [
          [
            "xfn_n3r73_803",
            2n,
            80n,
            true,
            [
              [0n, "xfn_n3r73_803"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 2n],
              [18n, 3n],
              [20n, 7n],
              [12n, 4n, 64n],
              [28n, 7n, 7n],
              [5n, "e", 76n],
              [2n, 1n, 5n, 8n],
              [3n, 5n, -40n, 1n],
              [7n, 77n],
              [0n, 76n],
              [9n, "xfn_n3r73_callee"],
              [3n, 5n, -40n, 1n],
              [0n, 77n],
              [2n, 1n, 5n, -40n],
              [35n, 1n, 3n],
              [34n, 1n, 3n],
              [4n, 7n, 8n],
              [4n, 6n, 16n],
              [1n, 3n, 1n],
              [9n, "rt_b_cons"],
              [0n, 9n],
              [2n, 3n, 5n, -16n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ],
          callee
        ]
      ]
    ),
    cons(
      "air-mir-neg-r73-e1b-clob-reload-launder",
      [
        sym("xa-air-mir-dump"),
        "neg",
        null,
        null,
        [
          [
            "xfn_n3r73_804",
            2n,
            80n,
            true,
            [
              [0n, "xfn_n3r73_804"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 2n],
              [18n, 3n],
              [20n, 7n],
              [12n, 4n, 64n],
              [9n, "xfn_n3r73_callee"],
              [3n, 5n, -40n, 1n],
              [2n, 1n, 5n, -40n],
              [35n, 1n, 3n],
              [34n, 1n, 3n],
              [4n, 7n, 8n],
              [4n, 6n, 16n],
              [1n, 3n, 1n],
              [9n, "rt_b_cons"],
              [0n, 9n],
              [2n, 3n, 5n, -16n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ],
          callee
        ]
      ]
    ),
    cons(
      "air-mir-neg-r73-e1c-join-adr-clob-andm8",
      [
        sym("xa-air-mir-dump"),
        "neg",
        null,
        null,
        [
          [
            "xfn_n3r73_805",
            2n,
            80n,
            true,
            [
              [0n, "xfn_n3r73_805"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 2n],
              [18n, 3n],
              [20n, 7n],
              [12n, 4n, 64n],
              [28n, 7n, 7n],
              [5n, "e", 76n],
              [2n, 1n, 5n, 8n],
              [3n, 5n, -40n, 1n],
              [7n, 77n],
              [0n, 76n],
              [9n, "xfn_n3r73_callee"],
              [3n, 5n, -40n, 1n],
              [0n, 77n],
              [2n, 1n, 5n, -40n],
              [31n, 1n, -8n],
              [4n, 7n, 8n],
              [4n, 6n, 16n],
              [1n, 3n, 1n],
              [9n, "rt_b_cons"],
              [0n, 9n],
              [2n, 3n, 5n, -16n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ],
          callee
        ]
      ]
    ),
    xavAmirNeg("air-mir-neg-r73-j4-join-vdeep-adr-fallthrough", "xfn_n3r73_806", 2n, true, [0n, "xfn_n3r73_806"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 512n], [28n, 7n, 7n], [5n, "e", 76n], [2n, 1n, 5n, 8n], [3n, 5n, -480n, 1n], [0n, 76n], [2n, 1n, 5n, -480n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r73-n6-partial32-over-fx-r12", "xfn_n3r73_807", 2n, true, [0n, "xfn_n3r73_807"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [4n, 0n, 8n], [3n, 5n, -40n, 0n], [136n, 5n, -40n, 12n], [2n, 1n, 5n, -40n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r73-n7-unaligned-over-fx-r12", "xfn_n3r73_808", 2n, true, [0n, "xfn_n3r73_808"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [4n, 0n, 8n], [3n, 5n, -48n, 0n], [3n, 5n, -40n, 0n], [3n, 5n, -44n, 12n], [2n, 1n, 5n, -48n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r73-l1-rc-push-pop-sub-reload", "xfn_n3r73_809", 4n, true, [0n, "xfn_n3r73_809"], [18n, 5n], [1n, 5n, 4n], [20n, 3n], [18n, 3n], [18n, 14n], [18n, 15n], [12n, 4n, 48n], [2n, 1n, 5n, 8n], [18n, 1n], [19n, 2n], [12n, 4n, 8n], [2n, 1n, 5n, -88n], [11n, 4n, 8n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 15n, 5n, -32n], [2n, 14n, 5n, -24n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r73-l2-rc-spill-add-sub-reload", "xfn_n3r73_810", 4n, true, [0n, "xfn_n3r73_810"], [18n, 5n], [1n, 5n, 4n], [20n, 3n], [18n, 3n], [18n, 14n], [18n, 15n], [12n, 4n, 48n], [2n, 1n, 5n, 8n], [3n, 5n, -80n, 1n], [11n, 4n, 8n], [12n, 4n, 8n], [2n, 1n, 5n, -80n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 15n, 5n, -32n], [2n, 14n, 5n, -24n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r73-n10-rc-k57-uninit-launder", "xfn_n3r73_811", 4n, true, [0n, "xfn_n3r73_811"], [18n, 5n], [1n, 5n, 4n], [20n, 3n], [18n, 3n], [18n, 14n], [18n, 15n], [12n, 4n, 48n], [2n, 0n, 5n, 8n], [79n, 0n, 0n], [115n, 5n, -64n, 0n], [2n, 3n, 5n, -64n], [35n, 3n, 3n], [34n, 3n, 3n], [9n, "rt_b_cons"], [0n, 9n], [2n, 15n, 5n, -32n], [2n, 14n, 5n, -24n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n])
  ];
}

/**
 * Negative MIR tests 812..827: R75 LOW-2 mutation-killing fixtures for need-ptr60 gate entries (17, 70, 71, 72..74,
 * 79, 92), bit-56 preservation across cd-pack joins and clob-dead-step repacks, A6R/A6P non-rc `'uninit` RMW/pop,
 * CF4 mov-rr empty-fpm `cd.adr`, and CS1 `bsr`/`bsf`/`popcnt` provenance.
 */
// local
function xavAirNegativeTestsR75Low2() {
  const callee = ["xfn_n3r75_callee", 0n, 80n, true, [[0n, "xfn_n3r75_callee"], [4n, 0n, 8n], [21n]]];
  return [
    xavAmirNeg("air-mir-neg-r75-k17-xpc-ptr-roundtrip", "xfn_n3r75_812", 2n, true, [0n, "xfn_n3r75_812"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [9n, "rt_b_cons"], [17n, "xpc_r75", 0n], [16n, 1n, "xpc_r75"], [13n, 1n, 7n], [5n, "ne", 9n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r75-k70-tcb-store-ptr-reload", "xfn_n3r75_813", 2n, true, [0n, "xfn_n3r75_813"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [9n, "rt_b_cons"], [70n, 11n, 0n], [3n, 11n, 328n, 0n], [70n, 1n, 328n], [13n, 1n, 7n], [5n, "ne", 9n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r75-k71-gs328-ptr-roundtrip", "xfn_n3r75_814", 2n, true, [0n, "xfn_n3r75_814"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [9n, "rt_b_cons"], [71n, 328n, 0n], [70n, 1n, 328n], [13n, 1n, 7n], [5n, "ne", 9n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r75-k72-xadd-ptr-into-slot", "xfn_n3r75_815", 2n, true, [0n, "xfn_n3r75_815"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [9n, "rt_b_cons"], [4n, 2n, 8n], [3n, 5n, -40n, 2n], [72n, 5n, -40n, 0n], [2n, 1n, 5n, -40n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r75-k73-xchg-ptr-into-slot", "xfn_n3r75_816", 2n, true, [0n, "xfn_n3r75_816"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [9n, "rt_b_cons"], [4n, 2n, 8n], [3n, 5n, -40n, 2n], [73n, 5n, -40n, 0n], [2n, 1n, 5n, -40n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r75-k79-movq-ptr-roundtrip", "xfn_n3r75_817", 2n, true, [0n, "xfn_n3r75_817"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [9n, "rt_b_cons"], [79n, 0n, 0n], [80n, 1n, 0n], [13n, 1n, 7n], [5n, "ne", 9n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r75-k92-cvtsi2sd-ptr-cvttsd2si", "xfn_n3r75_818", 2n, true, [0n, "xfn_n3r75_818"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [9n, "rt_b_cons"], [92n, 0n, 0n], [93n, 1n, 0n], [13n, 1n, 7n], [5n, "ne", 9n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r75-b56j-join-cons-andm8", "xfn_n3r75_819", 2n, true, [0n, "xfn_n3r75_819"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [28n, 7n, 7n], [5n, "e", 76n], [2n, 2n, 5n, 8n], [0n, 76n], [9n, "rt_b_cons"], [1n, 1n, 0n], [31n, 1n, -8n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    cons(
      "air-mir-neg-r75-b56d-usercall-revive-cons-andm8",
      [
        sym("xa-air-mir-dump"),
        "neg",
        null,
        null,
        [
          [
            "xfn_n3r75_820",
            2n,
            80n,
            true,
            [
              [0n, "xfn_n3r75_820"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 2n],
              [18n, 3n],
              [20n, 7n],
              [12n, 4n, 64n],
              [9n, "xfn_n3r75_callee"],
              [4n, 1n, 8n],
              [4n, 7n, 8n],
              [4n, 6n, 16n],
              [4n, 2n, 24n],
              [9n, "rt_b_cons"],
              [1n, 1n, 0n],
              [31n, 1n, -8n],
              [1n, 3n, 1n],
              [9n, "rt_b_cons"],
              [0n, 9n],
              [2n, 3n, 5n, -16n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ],
          callee
        ]
      ]
    ),
    xavAmirNeg("air-mir-neg-r75-p2-rmw-nonrc-uninit", "xfn_n3r75_821", 2n, true, [0n, "xfn_n3r75_821"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [135n, 2n, 5n, -48n], [3n, 5n, -48n, 2n], [11n, 4n, 8n], [12n, 4n, 8n], [4n, 0n, 8n], [73n, 5n, -88n, 0n], [1n, 1n, 0n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r75-p2b-xadd-nonrc-uninit", "xfn_n3r75_822", 2n, true, [0n, "xfn_n3r75_822"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [135n, 2n, 5n, -48n], [3n, 5n, -48n, 2n], [11n, 4n, 8n], [12n, 4n, 8n], [4n, 0n, 8n], [72n, 5n, -88n, 0n], [1n, 1n, 0n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r75-t3-a6-pop-after-reframe", "xfn_n3r75_823", 2n, true, [0n, "xfn_n3r75_823"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [2n, 1n, 5n, 8n], [3n, 5n, -88n, 1n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [19n, 1n], [12n, 4n, 8n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r75-f1-movrr-adr-empty-fpm", "xfn_n3r75_824", 2n, true, [0n, "xfn_n3r75_824"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [2n, 1n, 5n, 8n], [1n, 2n, 1n], [1n, 1n, 2n], [35n, 1n, 3n], [34n, 1n, 3n], [1n, 3n, 1n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r75-p3-bsr-retaddr-root", "xfn_n3r75_825", 2n, true, [0n, "xfn_n3r75_825"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [2n, 1n, 5n, 8n], [189n, 2n, 1n], [13n, 2n, 7n], [5n, "ne", 9n], [1n, 3n, 2n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r75-p3b-bsf-retaddr-root", "xfn_n3r75_826", 2n, true, [0n, "xfn_n3r75_826"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [2n, 1n, 5n, 8n], [78n, 2n, 1n], [13n, 2n, 7n], [5n, "ne", 9n], [1n, 3n, 2n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-r75-p3c-popcnt-retaddr-root", "xfn_n3r75_827", 2n, true, [0n, "xfn_n3r75_827"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [2n, 1n, 5n, 8n], [139n, 2n, 1n], [13n, 2n, 7n], [5n, "ne", 9n], [1n, 3n, 2n], [9n, "rt_b_cons"], [0n, 9n], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n])
  ];
}

/**
 * Positive MIR fixtures for MUST-constant-7 (`nilm`/`nilsm`): unboxed `-O2` loops starting at raw i64 7 (decremented
 * by 1 via `sub r, 1` or `lea d, [r-1]`) must NOT taint the counter as an untagged heap pointer (`aux.untag`).
 */
/** @returns {readonly unknown[]} */
function xavAirMirPosNilm() {
  return [
    cons(
      "air-mir-pos-nilm-loop7-spill-sar-string-ref",
      [
        sym("xa-air-mir-dump"),
        "pos",
        null,
        null,
        [
          [
            "xfn_nilm_pos_1",
            1n,
            96n,
            true,
            [
              [0n, "xfn_nilm_pos_1"],
              [18n, 5n],
              [1n, 5n, 4n],
              [20n, 1n],
              [18n, 3n],
              [12n, 4n, 16n],
              [1n, 3n, 2n],
              [36n, 7n, 3n],
              [3n, 5n, -24n, 7n],
              [142n, 5n, -32n, 7n],
              [4n, 11n, 7n],
              [28n, 11n, 11n],
              [5n, "s", 75n],
              [0n, 76n],
              [15n, 7n, "xstr_1"],
              [11n, 7n, 2n],
              [1n, 1n, 11n],
              [34n, 1n, 2n],
              [2n, 0n, 5n, -24n],
              [67n, 0n],
              [34n, 0n, 3n],
              [31n, 0n, 120n],
              [1n, 6n, 0n],
              [9n, "rt_b_string_ref"],
              [1n, 7n, 3n],
              [1n, 6n, 0n],
              [9n, "rt_str_append2"],
              [2n, 1n, 5n, -32n],
              [12n, 1n, 1n],
              [3n, 5n, -32n, 1n],
              [1n, 3n, 0n],
              [1n, 11n, 1n],
              [28n, 1n, 1n],
              [5n, "ns", 76n],
              [0n, 75n],
              [1n, 0n, 3n],
              [150n, 224n, 0n],
              [2n, 3n, 5n, -16n],
              [1n, 4n, 5n],
              [19n, 5n],
              [21n]
            ]
          ]
        ]
      ]
    ),
    cons(
      "air-mir-pos-nilm-loop7-reg-lea-sar-string-ref",
      [
        sym("xa-air-mir-dump"),
        "pos",
        null,
        null,
        [
          [
            "xfn_nilm_pos_2",
            0n,
            0n,
            true,
            [
              [0n, "xfn_nilm_pos_2"],
              [1n, 0n, 2n],
              [36n, 7n, 3n],
              [4n, 6n, 7n],
              [7n, 75n],
              [0n, 76n],
              [14n, 2n, 6n, -1n],
              [1n, 1n, 6n],
              [34n, 1n, 2n],
              [1n, 11n, 7n],
              [67n, 11n],
              [1n, 1n, 11n],
              [34n, 1n, 3n],
              [31n, 1n, 120n],
              [1n, 0n, 1n],
              [1n, 6n, 2n],
              [0n, 75n],
              [28n, 6n, 6n],
              [5n, "ns", 76n],
              [15n, 7n, "xstr_1"],
              [11n, 7n, 2n],
              [1n, 6n, 0n],
              [9n, "rt_b_string_ref"],
              [21n]
            ]
          ]
        ]
      ]
    )
  ];
}

/** Negative MIR fixtures pinning MUST (`fxand`) join soundness for `nilm`/`nilsm` and rejecting constant-7 header loads. */
/** @returns {readonly unknown[]} */
function xavAirNegNilmCases() {
  return [
    xavAmirNeg("air-mir-neg-nilm-merge-param-and-7", "xfn_nilm_neg_1", 2n, true, [0n, "xfn_nilm_neg_1"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [28n, 6n, 6n], [5n, "e", 77n], [4n, 7n, 7n], [0n, 77n], [14n, 1n, 7n, -1n], [34n, 1n, 3n], [3n, 5n, -24n, 1n], [9n, "rt_b_cons"], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-nilm-slot-merge-param-and-7", "xfn_nilm_neg_2", 2n, true, [0n, "xfn_nilm_neg_2"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [3n, 5n, -32n, 7n], [28n, 6n, 6n], [5n, "e", 78n], [142n, 5n, -32n, 7n], [0n, 78n], [2n, 0n, 5n, -32n], [12n, 0n, 1n], [34n, 0n, 3n], [3n, 5n, -24n, 0n], [9n, "rt_b_cons"], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n]),
    xavAmirNeg("air-mir-neg-nilm-const7-hdr-launder", "xfn_nilm_neg_3", 2n, true, [0n, "xfn_nilm_neg_3"], [18n, 5n], [1n, 5n, 4n], [20n, 2n], [18n, 3n], [20n, 7n], [12n, 4n, 64n], [4n, 0n, 7n], [2n, 1n, 0n, -1n], [35n, 1n, 8n], [12n, 1n, 8n], [3n, 5n, -24n, 1n], [9n, "rt_b_cons"], [2n, 3n, 5n, -16n], [1n, 4n, 5n], [19n, 5n], [21n])
  ];
}

/** Expected rejection reasons for `xav-air-neg-nilm-cases`. */
/** @returns {XaiStrPairList} */
function xavAirNegNilmExpected() {
  return [
    cons(
      "air-mir-neg-nilm-merge-param-and-7",
      "xfn_nilm_neg_1@14: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"
    ),
    cons(
      "air-mir-neg-nilm-slot-merge-param-and-7",
      "xfn_nilm_neg_2@16: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"
    ),
    cons(
      "air-mir-neg-nilm-const7-hdr-launder",
      "xfn_nilm_neg_3@12: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"
    )
  ];
}

