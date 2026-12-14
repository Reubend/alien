// [Alien pure view (js) | 186 fns, 0 structs | 0 effectful]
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
function al_len(v) { // len: nil -> 0n, strings are byte strings (UTF-8 byte count), vectors by element count (BigInt)
  if (v === null) return 0n;
  return BigInt(typeof v === "string" ? al_bytes(v).length : (v instanceof Map ? v.size : v.length));
}
function al_map_get_or(m, k, d) { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
function al_map_fold(fn, init, m) { // unordered fold calling fn(acc, k, v) for each entry
  if (typeof fn !== "function") throw new TypeError("map-fold: expected function");
  if (!(m instanceof Map)) throw new TypeError("map-fold: expected map");
  let acc = init;
  for (const [k, v] of m.entries()) acc = fn(acc, k, v);
  return acc;
}
function al_mod(a, b) { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/**
 * Resolve a memory-access base register to its entry_rsp-relative offset (`i64`), `'raw` (unframed rbp or
 * unknown stack offset), or `nil` when the register is not known to be rbp/rsp-derived (R2-03).
 */
/** @param {bigint} base @param {bigint} rsp @param {boolean} framed @param {XaiFpMap} fpm */
function xavFpBaseEa(base, rsp, framed, fpm) {
  if ((base === 4n)) {
    return rsp;
  } else if ((base === 5n)) {
    if (al_truthy(framed)) {
      return -8n;
    } else {
      return sym("raw");
    }
  } else if ((al_len(fpm) === 0n)) {
    return null;
  } else {
    return al_map_get_or(fpm, base, null);
  }
}

/**
 * 16-bit mask of the GPRs holding a frame address: rsp and rbp (this frame's or, unframed, the caller's) always, plus
 * every register `fpm` tracks as rbp/rsp-derived (keys 0..15; keys 16..31 carry catch-record provenance instead).
 */
/** @param {XaiFpMap} fpm @returns {bigint} */
function xavFpMask(fpm) {
  if (al_truthy(xavFpmBareP(fpm))) {
    return 48n;
  } else {
    return xavFpMaskLoop(fpm, 0n, 48n);
  }
}

/** Accumulate into `acc` the bit of every register from `r` up to 15 that `fpm` tracks as frame-derived. */
/** @param {XaiFpMap} fpm @param {bigint} r @param {bigint} acc @returns {bigint} */
function xavFpMaskLoop(fpm, r, acc) {
  if ((r >= 16n)) {
    return acc;
  } else {
    return xavFpMaskLoop(fpm, al_wrap((r + 1n)), (fpm.has(r) ? (acc | xavBitm(r)) : acc));
  }
}

/** Delete a single register `r`'s frame (`r`) and TC (`r+16`) provenance from `fpm` in O(1) without looping. */
/** @param {XaiFpMap} fpm @param {bigint} r @returns {XaiFpMap} */
function xavFpmDelReg(fpm, r) {
  if (al_truthy(xavFpmBareP(fpm))) {
    return fpm;
  } else {
    const f1 = (fpm.has(r) ? mapDel(fpm, r) : fpm);
    if (f1.has(al_wrap((r + 16n)))) {
      return mapDel(f1, al_wrap((r + 16n)));
    } else {
      return f1;
    }
  }
}

/**
 * Delete every register whose bit is set in `mask` from `fpm`, both its frame provenance (key r) and its
 * catch-record provenance (key r + 16), terminating as soon as `mask` or `fpm` becomes empty.
 */
/** @param {XaiFpMap} fpm @param {bigint} mask @param {bigint} r @returns {XaiFpMap} */
function xavFpmDelMaskLoop(fpm, mask, r) {
  if (((mask === 0n) || (r >= 16n) || (al_len(fpm) === 0n))) {
    return fpm;
  } else if (((mask & 1n) === 0n)) {
    return xavFpmDelMaskLoop(fpm, (mask >> 1n), al_wrap((r + 1n)));
  } else {
    const f1 = (fpm.has(r) ? mapDel(fpm, r) : fpm);
    const f2 = (f1.has(al_wrap((r + 16n))) ? mapDel(f1, al_wrap((r + 16n))) : f1);
    return xavFpmDelMaskLoop(f2, (mask >> 1n), al_wrap((r + 1n)));
  }
}

/**
 * Clear every GPR in bitmask `mask` (bits 0..15) from the rbp/rsp-derived pointer map `fpm`. When bit 16 (`65536`) is
 * set (vector scratch helpers that return their `rdi` buffer pointer in `rax`), copy `fpm[7]` onto `fpm[0]`.
 */
/** @param {XaiFpMap} fpm @param {bigint} mask @returns {XaiFpMap} */
function xavFpmDelMask(fpm, mask) {
  if (((mask === 0n) || al_truthy(xavFpmBareP(fpm)))) {
    return fpm;
  } else {
    const retRdiFp = al_bool((!((mask & 65536n) === 0n)));
    const be = (al_truthy(retRdiFp) ? al_map_get_or(fpm, 7n, null) : null);
    const f1 = xavFpmDelMaskLoop(fpm, (mask & 65535n), 0n);
    if ((al_truthy(retRdiFp) && (!(be === null)))) {
      return mapPut(f1, 0n, be);
    } else {
      return f1;
    }
  }
}

/**
 * Mark every GPR in `mask` from `r` on, rsp and rbp excepted, as a frame address of unknown offset ('raw), dropping
 * any catch-record provenance it carried.
 */
/** @param {XaiFpMap} fpm @param {bigint} mask @param {bigint} r @returns {XaiFpMap} */
function xavFpmTaintMask(fpm, mask, r) {
  if ((r >= 16n)) {
    return fpm;
  } else if ((((mask & xavBitm(r)) === 0n) || (r === 4n) || (r === 5n))) {
    return xavFpmTaintMask(fpm, mask, al_wrap((r + 1n)));
  } else {
    return xavFpmTaintMask(mapPut((fpm.has(al_wrap((r + 16n))) ? mapDel(fpm, al_wrap((r + 16n))) : fpm), r, sym("raw")), mask, al_wrap((r + 1n)));
  }
}

/**
 * Thread-context (TC) provenance of register `r` (key r + 16), tracked like its frame provenance (key r): a pair
 * `(kind . off)` for a pointer `off` bytes past a tracked base, 'raw for a TC-derived pointer of unknown base or
 * offset, or nil. Kinds: 'tcb (the TC base, gs:[0]), 'ctop (the innermost catch record, gs:[208]), 'cslot (the free
 * record slot h.catch.enter fills: gs:[208] + 32 or gs:[0] + 8704) and 'cprev (the previous record, `[ctop+0]`).
 */
/** @param {XaiFpMap} fpm @param {bigint} r */
function xavFpmTcProv(fpm, r) {
  if (al_truthy(xavFpmBareP(fpm))) {
    return null;
  } else {
    return al_map_get_or(fpm, al_wrap((r + 16n)), null);
  }
}

/**
 * Exact catch-record kind of register `r`: the kind of a TC pointer at offset 0 from its base, else nil ('raw and
 * offset pointers included). Only an exact 'cslot base may receive rbp and rsp (xav-amir-escape-allowed-p), and only an
 * exact 'cslot or 'cprev value may become gs:[208] (xav-amir-implicit-mem-err).
 */
/** @param {XaiFpMap} fpm @param {bigint} r */
function xavFpmTcKind(fpm, r) {
  if (al_truthy(xavFpmBareP(fpm))) {
    return null;
  } else {
    const p = al_map_get_or(fpm, al_wrap((r + 16n)), null);
    if ((pairp(p) && al_equal(tail(p), 0n))) {
      return head(p);
    } else {
      return null;
    }
  }
}

/**
 * Canonical TC provenance: an offset that left the bounded range (see xav-fpm-add-off) makes the pointer 'raw (the
 * free catch slot is made canonical by xav-tc-canon-fpm, which needs the state's catch-chain facts).
 */
function xavTcCanon(p) {
  if ((pairp(p) && (!numberp(tail(p))))) {
    return sym("raw");
  } else {
    return p;
  }
}

/**
 * TC provenance `p` that `lea`/`add`/`sub` computed in state `fpm`, with the free catch-record slot made canonical:
 * `ctop + 32` is the free 'cslot only on a path where the chain is proven non-empty (key 32 'cnonempty, set on the
 * non-zero edge of a gs:[208] test by xav-amir-cnonempty-blk): with gs:[208] == 0 it would be address 0x20, a NULL-page
 * record that the depth check `cmp slot, tcb + 63392; jae` passes, so otherwise it stays a TC pointer of unknown
 * offset; and `tcb + 8704`, the first catch-record slot, is the free 'cslot only while the chain is proven empty (key 32
 * 'cempty, the zero edge, xav-amir-cempty-blk); otherwise it stays a catch-stack pointer that can neither be written
 * through nor become gs:[208].
 */
/** @param {XaiFpMap} fpm */
function xavTcCanonFpm(fpm, p) {
  const cf = al_map_get_or(fpm, 32n, null);
  if ((!pairp(p))) {
    return p;
  } else if ((al_eq(head(p), sym("ctop")) && al_equal(tail(p), 32n))) {
    if (al_eq(cf, sym("cnonempty"))) {
      return cons(sym("cslot"), 0n);
    } else {
      return sym("raw");
    }
  } else if ((al_eq(cf, sym("cempty")) && al_eq(head(p), sym("tcb")) && al_equal(tail(p), 8704n))) {
    return cons(sym("cslot"), 0n);
  } else {
    return p;
  }
}

/**
 * Drop the catch-chain facts of `fpm` where gs:[208] may change (calls, unwinds, gs: stores), since each describes the
 * current chain top or its free slot: the emptiness proof (key 32, 'cempty or 'cnonempty), the fill state of the free
 * record (key 33, xav-amir-cslot-fill-step) and the proof that the free slot lies inside the catch-record stack (key 34
 * 'cbound, xav-amir-cbound-blk). The catch stack of the records this function installed (key 35, xav-amir-cstack-step)
 * is kept: every verified function leaves gs:[208] as it found it.
 */
/** @param {XaiFpMap} fpm @returns {XaiFpMap} */
function xavFpmDropCatchFacts(fpm) {
  const f1 = (fpm.has(32n) ? mapDel(fpm, 32n) : fpm);
  const f2 = (f1.has(33n) ? mapDel(f1, 33n) : f1);
  if (f2.has(34n)) {
    return mapDel(f2, 34n);
  } else {
    return f2;
  }
}

/**
 * Move TC provenance `p` by the immediate `imm` (`lea`, `add`, `sub`): nil stays nil, and 'raw, an unbounded immediate
 * or an overflowing offset give 'raw, so no arithmetic launders a TC pointer.
 */
function xavTcProvAdd(p, imm) {
  if ((p === null)) {
    return null;
  } else if (pairp(p)) {
    return xavTcCanon(cons(head(p), xavFpmAddOff(tail(p), imm)));
  } else {
    return sym("raw");
  }
}

/**
 * Join two TC provenances (`cmovcc`, CFG merges): equal values survive and any disagreement, a TC pointer on one side
 * only included, widens to 'raw.
 */
function xavTcJoin(a, b) {
  if (((a === null) && (b === null))) {
    return null;
  } else if (al_equal(a, b)) {
    return a;
  } else {
    return sym("raw");
  }
}

/** True when some GPR of bitmask `mask`, from `r` up, carries TC provenance (keys 16..31 of `fpm`). */
/** @param {XaiFpMap} fpm @param {bigint} mask @param {bigint} r @returns {boolean} */
function xavTcAnyP(fpm, mask, r) {
  if (((r >= 16n) || ((mask >> (r & 63n)) === 0n) || al_truthy(xavFpmBareP(fpm)))) {
    return null;
  } else if (((!((mask & xavBit(r)) === 0n)) && fpm.has(al_wrap((r + 16n))))) {
    return true;
  } else {
    return xavTcAnyP(fpm, mask, al_wrap((r + 1n)));
  }
}

/** Mark every GPR in `mask` from `r` on, rsp and rbp excepted, as a TC pointer of unknown base and offset ('raw). */
/** @param {XaiFpMap} fpm @param {bigint} mask @param {bigint} r @returns {XaiFpMap} */
function xavFpmTcTaintMask(fpm, mask, r) {
  if ((r >= 16n)) {
    return fpm;
  } else if ((((mask & xavBit(r)) === 0n) || (r === 4n) || (r === 5n))) {
    return xavFpmTcTaintMask(fpm, mask, al_wrap((r + 1n)));
  } else {
    return xavFpmTcTaintMask(mapPut(fpm, al_wrap((r + 16n)), sym("raw")), mask, al_wrap((r + 1n)));
  }
}

/**
 * True when `[off, off+w)` overlaps either catch-record stack: the primary one at `[8704..63392)` that h.catch.enter
 * fills and the overflow records the runtime's closure call barrier places at `[66624..69632)`; both hold prev links
 * (TC pointers) and saved rbp/rsp words.
 */
// local
/** @param {bigint} off @param {bigint} w @returns {boolean} */
function xavTcCatchStackOverlapP(off, w) {
  const end = al_wrap((off + w));
  return (
    (al_bool((off < 63392n)) && al_bool((end > 8704n))) ||
    (al_bool((off < 69632n)) && al_bool((end > 66624n)))
  );
}

/**
 * Allowlist of the thread-context bytes a load may read as plain data: `[off, off+w)` lies inside one word that never
 * holds a stack address, a TC pointer or a pointer to runtime memory holding either (docs/internals.md lists the
 * audit of the whole 128 KiB TC block): nursery-start gs:[16] (a GC heap address), nursery-size gs:[32], extra-argc
 * gs:[200], mv-count gs:[216], the GC-scanned value slots mv-roots gs:[232..264), root-stash gs:[65480] and the reader
 * cache gs:[69744..69800), the sandbox mode and fuel gs:[320..336), extra-args gs:[512..8704), arena-base/depth
 * gs:[65488..65504) and the FFI heap pointer and limit gs:[70016..70032). Every other byte (the TC base, the catch
 * chain and both catch-record stacks, the arena stack with its saved rbp and catch-top words, the xa-try / sandbox
 * unwind record, stack limits, JIT root-range pointers, the FFI frame chain, the ACR words at 122880.. and everything
 * outside the block) fails closed: its load is a frame address and a TC pointer of unknown offset.
 */
/** @param {bigint} off @param {bigint} w @returns {boolean} */
function xavTcCleanP(off, w) {
  const end = al_wrap((off + w));
  return (
    (al_bool((off >= 16n)) && al_bool((end <= 24n))) ||
    (
      (al_bool((off >= 32n)) && al_bool((end <= 40n))) ||
      (
        (al_bool((off >= 40n)) && al_bool((end <= 48n))) ||
        (
          (al_bool((off >= 56n)) && al_bool((end <= 64n))) ||
          (
            (al_bool((off >= 200n)) && al_bool((end <= 208n))) ||
            (
              (al_bool((off >= 216n)) && al_bool((end <= 224n))) ||
              (
                (al_bool((off >= 232n)) && al_bool((end <= 264n))) ||
                (
                  (al_bool((off >= 320n)) && al_bool((end <= 336n))) ||
                  (
                    (al_bool((off >= 512n)) && al_bool((end <= 8704n))) ||
                    (
                      (al_bool((off >= 65480n)) && al_bool((end <= 65504n))) ||
                      (
                        (al_bool((off >= 69744n)) && al_bool((end <= 69800n))) ||
                        (al_bool((off >= 70016n)) && al_bool((end <= 70032n)))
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
 * Taint mask of loading `[disp, disp + w)` through TC provenance `p`: bit 1 when the bytes may hold a TC pointer, bit
 * 2 when they may hold a stack address. Through the TC base both bits are set unless the bytes are plain data
 * (xav-tc-clean-p, the allowlist); through a catch record (ctop/cslot/cprev, 32 bytes) bit 1 marks the prev link and
 * bit 2 the saved rbp/rsp; an unknown base, offset or displacement and bytes outside the record set both; 0 when `p`
 * is nil.
 */
/** @param {bigint} w @returns {bigint} */
function xavTcLoadTaint(p, disp, w) {
  if ((p === null)) {
    return 0n;
  } else if (((!pairp(p)) ||
    (!numberp(tail(p))) ||
    (!(numberp(disp) && (disp >= -1000000000n) && (disp <= 1000000000n))))) {
    return 3n;
  } else {
    const e = al_wrap((tail(p) + disp));
    const end = al_wrap((e + w));
    if (al_eq(head(p), sym("tcb"))) {
      if (al_truthy(xavTcCleanP(e, w))) {
        return 0n;
      } else {
        return 3n;
      }
    } else if (((e < 0n) || (end > 32n))) {
      return 3n;
    } else {
      return (((e < 8n) ? 1n : 0n) | (((e < 24n) && (end > 8n)) ? 2n : 0n));
    }
  }
}

/**
 * True when loading `[base+disp .. +w)` may read a saved `rbp`/`rsp` word or another stack address through a TC-derived
 * base (xav-tc-load-taint bit 2): the loaded word is then a frame address of unknown offset.
 */
// local
/** @param {XaiFpMap} fpm @param {bigint} base @param {unknown} disp @param {bigint} w @returns {boolean} */
function xavFpmTcStackLoadP(fpm, base, disp, w) {
  return al_bool((!((xavTcLoadTaint(xavFpmTcProv(fpm, base), disp, w) & 2n) === 0n)));
}

/** True when loading `[base+disp .. +w)` may read a TC pointer through a TC-derived base (xav-tc-load-taint bit 1). */
// local
/** @param {XaiFpMap} fpm @param {bigint} base @param {unknown} disp @param {bigint} w @returns {boolean} */
function xavFpmTcPtrLoadP(fpm, base, disp, w) {
  return al_bool((!((xavTcLoadTaint(xavFpmTcProv(fpm, base), disp, w) & 1n) === 0n)));
}

/**
 * Apply the load taint of `[base+disp .. +w)` (xav-tc-load-taint) to destination `d` of `f0`: a stack address makes it
 * a frame address of unknown offset, a TC pointer a TC pointer of unknown offset.
 */
// local
/** @param {XaiFpMap} f0 @param {XaiFpMap} fpm @param {bigint} d @param {bigint} base @param {unknown} disp @param {bigint} w @returns {XaiFpMap} */
function xavFpmLoadDst(f0, fpm, d, base, disp, w) {
  const tm = xavTcLoadTaint(xavFpmTcProv(fpm, base), disp, w);
  const f1 = (((tm & 2n) === 0n) ? f0 : mapPut(f0, d, sym("raw")));
  if (((tm & 1n) === 0n)) {
    return f1;
  } else {
    return mapPut(f1, al_wrap((d + 16n)), sym("raw"));
  }
}

/**
 * TC provenance of a `gs:[off]` load of `w` bytes: the TC base gs:[0] and the catch chain gs:[208] read exactly, nil for
 * plain data (xav-tc-clean-p), and 'raw for every other read (partial or unaligned reads of gs:[0] / gs:[208] included).
 */
/** @param {bigint} w */
function xavTcGsLoadProv(off, w) {
  if ((!(numberp(off) && (off >= -1000000000n) && (off <= 1000000000n)))) {
    return sym("raw");
  } else if (((off === 0n) && (w === 8n))) {
    return cons(sym("tcb"), 0n);
  } else if (((off === 208n) && (w === 8n))) {
    return cons(sym("ctop"), 0n);
  } else if (al_truthy(xavTcCleanP(off, w))) {
    return null;
  } else {
    return sym("raw");
  }
}

/**
 * True when a `gs:[off]` load of `w` bytes may read a stack address, so its destination becomes a frame address of
 * unknown offset: every read but the exact TC base, the exact catch chain and plain data (xav-tc-clean-p).
 */
/** @param {bigint} w @returns {boolean} */
function xavTcGsStackLoadP(off, w) {
  if ((!(numberp(off) && (off >= -1000000000n) && (off <= 1000000000n)))) {
    return true;
  } else if (((w === 8n) && ((off === 0n) || (off === 208n)))) {
    return null;
  } else {
    return al_bool((!(al_truthy(xavTcCleanP(off, w)))));
  }
}

/** Add a bounded integer displacement `imm` to a tracked stack-pointer offset `base-ea`, yielding `'raw` on overflow or unknown base. */
function xavFpmAddOff(baseEa, imm) {
  if ((numberp(baseEa) &&
    numberp(imm) &&
    (baseEa >= -1000000000n) &&
    (baseEa <= 1000000000n) &&
    (imm >= -1000000000n) &&
    (imm <= 1000000000n))) {
    return al_wrap((baseEa + imm));
  } else {
    return sym("raw");
  }
}

/**
 * Advance the frame- and TC-provenance map across one non-call instruction, so no arithmetic launders a frame address
 * or a thread-context pointer. Exact transfers: mov copies both provenances, lea and add/sub of an immediate move both
 * offsets (`ctop + 32`, and `tcb + 8704` on a proven-empty chain, become the free 'cslot: xav-tc-canon-fpm), cmov
 * joins, and lea-sib with a tracked base or index is 'raw. gs:[0] / gs:[208] loads start 'tcb / 'ctop, `[ctop+0]` is
 * 'cprev, and a load that may read a stack address or a TC pointer (xav-tc-load-taint, xav-tc-gs-load-prov) gives a
 * 'raw value of that kind; `lock cmpxchg` (74) keeps a tracked `rax` 'raw since a matching memory word leaves `rax`
 * intact. Any other instruction that reads a tracked GPR as data (xor/sub/or/and/adc/sbb on either operand, imul,
 * shifts, partial moves, conversions, ...) makes every GPR it writes 'raw of the same kind. Zeroing idioms define
 * nothing, and neither do general loads whose base is untracked (docs/internals.md, Test-Coverage Gaps).
 */
/** @param {readonly unknown[]} ins @param {bigint} rsp @param {boolean} framed @param {XaiFpMap} fpm @param {bigint} rmask @param {bigint} wmask @returns {XaiFpMap} */
function xavStepFpmCore(ins, rsp, framed, fpm, rmask, wmask) {
  const op = head(ins);
  switch (op) {
    case 9n:
    case 59n:
    {
      return fpm;
    }
    case 1n:
    {
      const d = xavI1(ins);
      const s = xavI2(ins);
      if (((d === 4n) || (d === 5n))) {
        return xavFpmDelMask(fpm, wmask);
      } else {
        const src = xavFpBaseEa(s, rsp, framed, fpm);
        const tp = xavFpmTcProv(fpm, s);
        const f0 = xavFpmDelReg(fpm, d);
        const f1 = ((src === null) ? f0 : mapPut(f0, d, src));
        if ((tp === null)) {
          return f1;
        } else {
          return mapPut(f1, al_wrap((d + 16n)), tp);
        }
      }
    }
    case 14n:
    {
      const d = xavI1(ins);
      const base = xavI2(ins);
      const disp = xavI3(ins);
      if (((d === 4n) || (d === 5n))) {
        return xavFpmDelMask(fpm, wmask);
      } else {
        const be = xavFpBaseEa(base, rsp, framed, fpm);
        const tp = xavTcCanonFpm(fpm, xavTcProvAdd(xavFpmTcProv(fpm, base), disp));
        const f0 = xavFpmDelReg(fpm, d);
        const f1 = ((be === null) ? f0 : mapPut(f0, d, xavFpmAddOff(be, disp)));
        if ((tp === null)) {
          return f1;
        } else {
          return mapPut(f1, al_wrap((d + 16n)), tp);
        }
      }
    }
    case 11n:
    case 12n:
    {
      const d = xavI1(ins);
      const imm = xavI2(ins);
      const delta = ((op === 11n) ? imm : ((numberp(imm) && (imm >= -1000000000n) && (imm <= 1000000000n)) ? al_wrap((0n - imm)) : sym("raw")));
      if (((d === 4n) || (d === 5n))) {
        return xavFpmDelMask(fpm, wmask);
      } else {
        const tp = xavTcCanonFpm(fpm, xavTcProvAdd(xavFpmTcProv(fpm, d), delta));
        const f0 = xavFpmDelReg(fpm, d);
        const f1 = (fpm.has(d) ? mapPut(f0, d, xavFpmAddOff((fpm.get(d) ?? null), delta)) : f0);
        if ((tp === null)) {
          return f1;
        } else {
          return mapPut(f1, al_wrap((d + 16n)), tp);
        }
      }
    }
    case 76n:
    {
      const d = xavI2(ins);
      const s = xavI3(ins);
      if (((d === 4n) || (d === 5n))) {
        return xavFpmDelMask(fpm, wmask);
      } else {
        const da = (fpm.has(d) ? (fpm.get(d) ?? null) : null);
        const sa = xavFpBaseEa(s, rsp, framed, fpm);
        const tp = xavTcJoin(xavFpmTcProv(fpm, d), xavFpmTcProv(fpm, s));
        const f0 = xavFpmDelReg(fpm, d);
        const f1 = (((da === null) && (sa === null)) ? f0 : (al_equal(da, sa) ? mapPut(f0, d, da) : mapPut(f0, d, sym("raw"))));
        if ((tp === null)) {
          return f1;
        } else {
          return mapPut(f1, al_wrap((d + 16n)), tp);
        }
      }
    }
    case 148n:
    {
      const d = xavI1(ins);
      if (((d === 4n) || (d === 5n))) {
        return xavFpmDelMask(fpm, wmask);
      } else {
        const f0 = xavFpmDelReg(fpm, d);
        const f1 = (
          ((!(xavFpBaseEa(xavI2(ins), rsp, framed, fpm) === null)) ||
            (!(xavFpBaseEa(xavI3(ins), rsp, framed, fpm) === null)))
            ? mapPut(f0, d, sym("raw"))
            : f0
        );
        if (((!(xavFpmTcProv(fpm, xavI2(ins)) === null)) || (!(xavFpmTcProv(fpm, xavI3(ins)) === null)))) {
          return mapPut(f1, al_wrap((d + 16n)), sym("raw"));
        } else {
          return f1;
        }
      }
    }
    case 70n:
    {
      const d = xavI1(ins);
      const off = xavI2(ins);
      const f0 = xavFpmDelReg(fpm, xavI1(ins));
      if (((d === 4n) || (d === 5n))) {
        return f0;
      } else {
        const f1 = (al_truthy(xavTcGsStackLoadP(off, 8n)) ? mapPut(f0, d, sym("raw")) : f0);
        const tp = xavTcGsLoadProv(off, 8n);
        if ((tp === null)) {
          return f1;
        } else {
          return mapPut(f1, al_wrap((d + 16n)), tp);
        }
      }
    }
    case 2n:
    {
      const d = xavI1(ins);
      const base = xavI2(ins);
      const disp = xavI3(ins);
      const f0 = xavFpmDelReg(fpm, xavI1(ins));
      if (((d === 4n) || (d === 5n))) {
        return f0;
      } else if ((al_eq(xavFpmTcKind(fpm, base), sym("ctop")) && al_equal(disp, 0n))) {
        return mapPut(f0, al_wrap((d + 16n)), cons(sym("cprev"), 0n));
      } else {
        return xavFpmLoadDst(f0, fpm, d, base, disp, 8n);
      }
    }
    case 38n:
    case 135n:
    case 143n:
    case 245n:
    {
      const d = xavI1(ins);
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
          default:
          {
            return 4n;
          }
        }
      })();
      const f0 = xavFpmDelReg(fpm, xavI1(ins));
      if (((d === 4n) || (d === 5n))) {
        return f0;
      } else {
        return xavFpmLoadDst(f0, fpm, d, xavI2(ins), xavI3(ins), w);
      }
    }
    case 261n:
    {
      const d = xavI1(ins);
      const f0 = xavFpmDelReg(fpm, xavI1(ins));
      if (((d === 4n) || (d === 5n) || (xavFpmTcProv(fpm, xavI2(ins)) === null))) {
        return f0;
      } else {
        return mapPut(mapPut(f0, d, sym("raw")), al_wrap((d + 16n)), sym("raw"));
      }
    }
    case 40n:
    case 42n:
    case 44n:
    case 187n:
    case 120n:
    case 246n:
    case 247n:
    {
      const d = xavI1(ins);
      const f0 = xavFpmDelReg(fpm, xavI1(ins));
      if (((d === 4n) ||
        (d === 5n) ||
        ((xavFpmTcProv(fpm, xavI2(ins)) === null) && (xavFpmTcProv(fpm, xavI3(ins)) === null)))) {
        return f0;
      } else {
        return mapPut(mapPut(f0, d, sym("raw")), al_wrap((d + 16n)), sym("raw"));
      }
    }
    case 72n:
    case 73n:
    {
      const d = xavI3(ins);
      const f0 = xavFpmDelReg(fpm, xavI3(ins));
      if (((d === 4n) || (d === 5n))) {
        return f0;
      } else {
        return xavFpmLoadDst(f0, fpm, d, xavI1(ins), xavI2(ins), 8n);
      }
    }
    case 74n:
    {
      const f0 = xavFpmDelReg(fpm, 0n);
      const tm = xavTcLoadTaint(xavFpmTcProv(fpm, xavI1(ins)), xavI2(ins), 8n);
      const f1 = ((fpm.has(0n) || (!((tm & 2n) === 0n))) ? mapPut(f0, 0n, sym("raw")) : f0);
      if ((fpm.has(16n) || (!((tm & 1n) === 0n)))) {
        return mapPut(f1, 16n, sym("raw"));
      } else {
        return f1;
      }
    }
    case 4n:
    case 15n:
    case 16n:
    case 80n:
    case 93n:
    {
      return xavFpmDelReg(fpm, xavI1(ins));
    }
    default:
    {
      if ((wmask === 0n)) {
        return fpm;
      } else {
        const zeroP = (
          (al_bool((op === 24n)) || (al_bool((op === 27n)) || al_bool((op === 163n)))) &&
          al_equal(xavI1(ins), xavI2(ins))
        );
        const f0 = (
          ((!al_truthy(zeroP)) && (!((rmask & xavFpMask(fpm)) === 0n)))
            ? xavFpmTaintMask(fpm, wmask, 0n)
            : xavFpmDelMask(fpm, wmask)
        );
        if (((!al_truthy(zeroP)) && al_truthy(xavTcAnyP(fpm, rmask, 0n)))) {
          return xavFpmTcTaintMask(f0, wmask, 0n);
        } else {
          return f0;
        }
      }
    }
  }
}

/**
 * Advance `fpm` across `ins` (xav-step-fpm-core), first forgetting what the catch chain held (xav-fpm-catch-changed)
 * at an instruction that may change gs:[208]: a call, a syscall or a gs: store overlapping it.
 */
/** @param {readonly unknown[]} ins @param {bigint} rsp @param {boolean} framed @param {XaiFpMap} fpm @param {bigint} rmask @param {bigint} wmask @returns {XaiFpMap} */
function xavStepFpm(ins, rsp, framed, fpm, rmask, wmask) {
  const op = head(ins);
  return xavStepFpmCore(ins, rsp, framed, (
    ((op === 9n) ||
      (op === 59n) ||
      (op === 53n) ||
      (((op === 71n) || (op === 150n)) &&
        al_truthy((() => {
          const off = nth(1n, ins);
          return (al_bool((!numberp(off))) || (al_bool((off < 216n)) && al_bool((off > 200n))));
        })())))
      ? xavFpmCatchChanged(fpm)
      : fpm
  ), rmask, wmask);
}

/**
 * State `fpm` after gs:[208] may have changed: the proven-empty catch chain marker (key 32) is dropped and a register
 * still holding a pointer relative to the old chain top ('ctop, 'cslot or 'cprev, any offset) becomes a TC pointer of
 * unknown offset, so no stale record pointer proves the chain empty, fills a record or becomes gs:[208] again.
 */
/** @param {XaiFpMap} fpm @returns {XaiFpMap} */
function xavFpmCatchChanged(fpm) {
  const f0 = (fpm.has(42n) ? mapDel(fpm, 42n) : fpm);
  if (al_truthy(xavFpmBareP(f0))) {
    return f0;
  } else {
    return xavFpmCatchChangedLoop(xavFpmDropCatchFacts(f0), 0n);
  }
}

/** Turn the catch-record provenance ('ctop, 'cslot, 'cprev) of every register from `r` up to 15 into 'raw. */
/** @param {XaiFpMap} fpm @param {bigint} r @returns {XaiFpMap} */
function xavFpmCatchChangedLoop(fpm, r) {
  if ((r >= 16n)) {
    return fpm;
  } else {
    const p = al_map_get_or(fpm, al_wrap((r + 16n)), null);
    return xavFpmCatchChangedLoop((
      (pairp(p) && (!(al_eq(head(p), sym("tcb")))))
        ? mapPut(fpm, al_wrap((r + 16n)), sym("raw"))
        : fpm
    ), al_wrap((r + 1n)));
  }
}

/**
 * Allocated but unwritten stack bytes of a function (fpm key 40, xav-amir-us-step): an ascending list of disjoint,
 * non-adjacent entry_rsp-relative byte ranges `(lo . hi)`, nil when empty, so equal sets are `equal` lists.
 */
/** @param {XaiFpMap} fpm */
function xavFpmUs(fpm) {
  if ((al_len(fpm) === 0n)) {
    return null;
  } else {
    return al_map_get_or(fpm, 40n, null);
  }
}

/** `fpm` with its uninitialized stack byte set (key 40) replaced by `u`; the key is absent when `u` is empty. */
/** @param {XaiFpMap} fpm @returns {XaiFpMap} */
function xavFpmUsPut(fpm, u) {
  if ((!(u === null))) {
    return mapPut(fpm, 40n, u);
  } else if (fpm.has(40n)) {
    return mapDel(fpm, 40n);
  } else {
    return fpm;
  }
}

/**
 * True when `fpm` holds at most the unwritten stack byte set (key 40), nursery headroom state (key 41), and must-nonzero
 * GPR bitmask (key 42), which no provenance, label, catch or no-heap-regs rule reads, keeping empty-fpm fast paths exact.
 */
/** @param {XaiFpMap} fpm @returns {boolean} */
function xavFpmBareP(fpm) {
  const n = al_len(fpm);
  if ((n === 0n)) {
    return true;
  } else if ((n > 3n)) {
    return null;
  } else {
    return al_bool((n === al_wrap(((fpm.has(40n) ? 1n : 0n) + al_wrap(((fpm.has(41n) ? 1n : 0n) + (fpm.has(42n) ? 1n : 0n)))))));
  }
}

/** Must-nonzero GPR bitmask (fpm key 42): bit `r` is 1 when GPR `r` is proven nonzero on every path to this point. */
/** @param {XaiFpMap} fpm @returns {bigint} */
function xavFpmNz(fpm) {
  if ((al_len(fpm) === 0n)) {
    return 0n;
  } else {
    return al_map_get_or(fpm, 42n, 0n);
  }
}

/** `fpm` with its must-nonzero GPR bitmask (key 42) replaced by `nz`; key 42 is omitted when `nz` is 0. */
/** @param {XaiFpMap} fpm @param {bigint} nz @returns {XaiFpMap} */
function xavFpmNzPut(fpm, nz) {
  if ((!(nz === 0n))) {
    return mapPut(fpm, 42n, nz);
  } else if (fpm.has(42n)) {
    return mapDel(fpm, 42n);
  } else {
    return fpm;
  }
}

/** Nursery headroom state (fpm key 41): `(list hp-rem alloc-grant rdi-k hp-cand hp-pre)` or nil when all empty. */
/** @param {XaiFpMap} fpm */
function xavFpmHp(fpm) {
  if ((al_len(fpm) === 0n)) {
    return null;
  } else {
    return al_map_get_or(fpm, 41n, null);
  }
}

/** `fpm` with its nursery headroom state (key 41) replaced by `hp`; key 41 is omitted when empty. */
/** @param {XaiFpMap} fpm @returns {XaiFpMap} */
function xavFpmHpPut(fpm, hp) {
  if (((hp === null) ||
    ((nth(0n, hp) === 0n) &&
      (nth(1n, hp) === 0n) &&
      (nth(2n, hp) === 0n) &&
      (nth(3n, hp) === 0n) &&
      (nth(4n, hp) === null)))) {
    if (fpm.has(41n)) {
      return mapDel(fpm, 41n);
    } else {
      return fpm;
    }
  } else {
    return mapPut(fpm, 41n, hp);
  }
}

/** Look up register `r` in ascending `hp-pre` alist `pre`, returning its non-negative byte delta above `r12` or -1. */
// local
/** @param {bigint} r @returns {bigint} */
function xavHpPreGet(pre, r) {
  if ((pre === null)) {
    return -1n;
  } else if ((head(head(pre)) === r)) {
    return tail(head(pre));
  } else if ((head(head(pre)) > r)) {
    return -1n;
  } else {
    return xavHpPreGet(tail(pre), r);
  }
}

/** Insert or replace `(r . d)` in ascending `hp-pre` alist `pre`. */
// local
/** @param {bigint} r @param {bigint} d */
function xavHpPrePut(pre, r, d, acc) {
  if ((pre === null)) {
    return xavUsRevapp(acc, [cons(r, d)]);
  } else if ((head(head(pre)) === r)) {
    return xavUsRevapp(acc, cons(cons(r, d), tail(pre)));
  } else if ((head(head(pre)) > r)) {
    return xavUsRevapp(acc, cons(cons(r, d), pre));
  } else {
    return xavHpPrePut(tail(pre), r, d, cons(head(pre), acc));
  }
}

/** Remove every register in `wmask` from ascending `hp-pre` alist `pre`. */
// local
/** @param {bigint} wmask */
function xavHpPreDelMask(pre, wmask, acc) {
  if ((pre === null)) {
    return xavUsRevapp(acc, null);
  } else if ((!((wmask & xavBit(head(head(pre)))) === 0n))) {
    return xavHpPreDelMask(tail(pre), wmask, acc);
  } else {
    return xavHpPreDelMask(tail(pre), wmask, cons(head(pre), acc));
  }
}

/** Intersect two ascending `hp-pre` alists keeping only entries with identical `(reg . delta)`. */
// local
function xavHpPreInter(a, b, acc) {
  if (((a === null) || (b === null))) {
    return xavUsRevapp(acc, null);
  } else if ((head(head(a)) < head(head(b)))) {
    return xavHpPreInter(tail(a), b, acc);
  } else if ((head(head(a)) > head(head(b)))) {
    return xavHpPreInter(a, tail(b), acc);
  } else if ((tail(head(a)) === tail(head(b)))) {
    return xavHpPreInter(tail(a), tail(b), cons(head(a), acc));
  } else {
    return xavHpPreInter(tail(a), tail(b), acc);
  }
}

/** Monotone CFG join of two nursery headroom states `(hp-rem alloc-grant rdi-k hp-cand hp-pre)`. */
function xavHpJoin(a, b) {
  if (((a === null) || (b === null))) {
    return null;
  } else if (al_equal(a, b)) {
    return a;
  } else {
    const r1 = nth(0n, a);
    const r2 = nth(0n, b);
    const g1 = nth(1n, a);
    const g2 = nth(1n, b);
    const k1 = nth(2n, a);
    const k2 = nth(2n, b);
    const rem = ((r1 < r2) ? r1 : r2);
    const g = ((g1 < g2) ? g1 : g2);
    const rk = ((k1 === k2) ? k1 : 0n);
    const hc = (nth(3n, a) & nth(3n, b));
    const pre = xavHpPreInter(nth(4n, a), nth(4n, b), null);
    if (((rem === 0n) && (g === 0n) && (rk === 0n) && (hc === 0n) && (pre === null))) {
      return null;
    } else {
      return [rem, g, rk, hc, pre];
    }
  }
}

/**
 * True when an unsaved write to nursery pointer `r12` is aligned, positive, and backed by proven `r13` headroom
 * (`hp-rem` for `add r12, 8k`, `alloc-grant` for `lea r12, [rax + 8k]` after `rt_alloc`, or `hp-cand` for `mov r12, r`).
 */
/** @param {readonly unknown[]} ins @param {XaiFpMap} fpm @param {bigint} r12b @returns {boolean} */
function xavAmirHpR12OkP(ins, fpm, r12b) {
  const op = head(ins);
  const hp = xavFpmHp(fpm);
  const rem = ((hp === null) ? 0n : nth(0n, hp));
  const grant = ((hp === null) ? 0n : nth(1n, hp));
  const hc = ((hp === null) ? 0n : nth(3n, hp));
  if (((op === 11n) && (xavI1(ins) === 12n))) {
    const step = xavI2(ins);
    return (
      al_truthy(fixnump(step))
        ? (al_bool((step > 0n)) && (al_bool(((step & 7n) === 0n)) && al_bool((step <= rem))))
        : null
    );
  } else if (((op === 14n) && (xavI1(ins) === 12n))) {
    const base = xavI2(ins);
    const step = xavI3(ins);
    return (
      al_truthy(fixnump(step))
        ? (
          al_bool((step > 0n)) &&
          (
            al_bool(((step & 7n) === 0n)) &&
            (
              (al_bool((base === 0n)) && (al_bool((grant > 0n)) && al_bool((step <= grant)))) ||
              (al_bool((base === 12n)) && al_bool((step <= rem)))
            )
          )
        )
        : null
    );
  } else if (((op === 1n) && (xavI1(ins) === 12n))) {
    const src = xavI2(ins);
    return (
      al_truthy(fixnump(src))
        ? (
          al_bool((src >= 0n)) &&
          (
            al_bool((src < 16n)) &&
            (al_bool((!((r12b & xavBit(src)) === 0n))) && al_bool((!((hc & xavBit(src)) === 0n))))
          )
        )
        : null
    );
  } else {
    return null;
  }
}

/**
 * Step nursery headroom `fpm[41]` across one non-call x86-64 instruction `ins`, reading old state from `fpm` and writing
 * onto `fpm-out` with zero list/map allocations when headroom state is absent or unchanged.
 */
/** @param {readonly unknown[]} ins @param {bigint} op @param {bigint} wmask @param {boolean} r12BorrowedP @param {XaiFpMap} fpm @param {XaiFpMap} fpmOut @returns {XaiFpMap} */
function xavAmirHpStep(ins, op, wmask, r12BorrowedP, fpm, fpmOut) {
  if (al_truthy(r12BorrowedP)) {
    if ((al_eq(fpmOut, fpm) && (xavFpmHp(fpm) === null))) {
      return fpmOut;
    } else {
      return xavFpmHpPut(fpmOut, null);
    }
  } else {
    const hp = xavFpmHp(fpm);
    if (((hp === null) && (!((op === 4n) || (op === 14n) || (op === 1n))))) {
      if (al_eq(fpmOut, fpm)) {
        return fpmOut;
      } else {
        return xavFpmHpPut(fpmOut, null);
      }
    } else {
      const rem = ((hp === null) ? 0n : nth(0n, hp));
      const grant = ((hp === null) ? 0n : nth(1n, hp));
      const rk = ((hp === null) ? 0n : nth(2n, hp));
      const hc = ((hp === null) ? 0n : nth(3n, hp));
      const pre = ((hp === null) ? null : nth(4n, hp));
      const rk1 = (((op === 4n) && (xavI1(ins) === 7n)) ? (() => {
        const k = xavI2(ins);
        if ((al_truthy(fixnump(k)) && (k > 0n) && ((k & 7n) === 0n))) {
          return k;
        } else {
          return 0n;
        }
      })() : ((!((wmask & 128n) === 0n)) ? 0n : rk));
      if ((!((wmask & 8192n) === 0n))) {
        if (((hp === null) && (rk1 === 0n) && al_eq(fpmOut, fpm))) {
          return fpmOut;
        } else {
          return xavFpmHpPut(fpmOut, [0n, 0n, rk1, 0n, null]);
        }
      } else if ((!((wmask & 4096n) === 0n))) {
        const rem1 = (((op === 11n) && (xavI1(ins) === 12n) && al_truthy(fixnump(xavI2(ins))) && (rem >= xavI2(ins))) ? al_wrap((rem - xavI2(ins))) : (((op === 14n) &&
          (xavI1(ins) === 12n) &&
          (xavI2(ins) === 0n) &&
          al_truthy(fixnump(xavI3(ins))) &&
          (grant >= xavI3(ins))) ? al_wrap((grant - xavI3(ins))) : (((op === 14n) &&
          (xavI1(ins) === 12n) &&
          (xavI2(ins) === 12n) &&
          al_truthy(fixnump(xavI3(ins))) &&
          (rem >= xavI3(ins))) ? al_wrap((rem - xavI3(ins))) : 0n)));
        if (((hp === null) && (rem1 === 0n) && (rk1 === 0n) && al_eq(fpmOut, fpm))) {
          return fpmOut;
        } else {
          return xavFpmHpPut(fpmOut, [rem1, 0n, rk1, 0n, null]);
        }
      } else {
        const grant1 = (((wmask & 1n) === 0n) ? grant : 0n);
        const hc1 = (hc & ((wmask ^ 65535n) & 65535n));
        const pre0 = ((pre === null) ? null : xavHpPreDelMask(pre, wmask, null));
        const pre1 = (((op === 14n) &&
          (!(xavI1(ins) === 12n)) &&
          al_truthy(fixnump(xavI3(ins))) &&
          (xavI3(ins) > 0n) &&
          ((xavI3(ins) & 7n) === 0n)) ? (() => {
          const b = xavI2(ins);
          if ((b === 12n)) {
            return xavHpPrePut(pre0, xavI1(ins), xavI3(ins), null);
          } else if ((xavHpPreGet(pre, b) >= 0n)) {
            return xavHpPrePut(pre0, xavI1(ins), al_wrap((xavHpPreGet(pre, b) + xavI3(ins))), null);
          } else {
            return pre0;
          }
        })() : (((op === 11n) &&
          (!(xavI1(ins) === 12n)) &&
          al_truthy(fixnump(xavI2(ins))) &&
          (xavI2(ins) > 0n) &&
          ((xavI2(ins) & 7n) === 0n) &&
          (xavHpPreGet(pre, xavI1(ins)) >= 0n)) ? xavHpPrePut(pre0, xavI1(ins), al_wrap((xavHpPreGet(pre, xavI1(ins)) + xavI2(ins))), null) : (((op === 1n) && (!(xavI1(ins) === 12n))) ? (() => {
          const s = xavI2(ins);
          if ((s === 12n)) {
            return xavHpPrePut(pre0, xavI1(ins), 0n, null);
          } else if ((xavHpPreGet(pre, s) >= 0n)) {
            return xavHpPrePut(pre0, xavI1(ins), xavHpPreGet(pre, s), null);
          } else {
            return pre0;
          }
        })() : pre0)));
        if ((al_eq(fpmOut, fpm) && (grant1 === grant) && (rk1 === rk) && (hc1 === hc) && al_eq(pre1, pre))) {
          return fpmOut;
        } else if (((rem === 0n) && (grant1 === 0n) && (rk1 === 0n) && (hc1 === 0n) && (pre1 === null))) {
          if (((hp === null) && al_eq(fpmOut, fpm))) {
            return fpmOut;
          } else {
            return xavFpmHpPut(fpmOut, null);
          }
        } else {
          return xavFpmHpPut(fpmOut, [rem, grant1, rk1, hc1, pre1]);
        }
      }
    }
  }
}

/**
 * Step nursery headroom `fpm[41]` across a call to `tgt`: `rt_alloc` grants `alloc-grant = rdi-k` when `0 < rdi-k <= 32768`
 * (requests > 32768 B route to old-gen via `rt_w2s_large_old_p` and leave `r12` unchanged); any other call clears.
 */
/** @param {XaiFpMap} fpmIn @param {XaiFpMap} fpmOut @returns {XaiFpMap} */
function xavAmirHpStepCall(tgt, fpmIn, fpmOut) {
  if (al_equal(tgt, "rt_alloc")) {
    const hp = xavFpmHp(fpmIn);
    const rk = ((hp === null) ? 0n : nth(2n, hp));
    return xavFpmHpPut(fpmOut, (((rk > 0n) && (rk <= 32768n)) ? [0n, rk, 0n, 0n, null] : null));
  } else {
    return xavFpmHpPut(fpmOut, null);
  }
}

/**
 * Target block, checked register, and headroom byte count `(values blk reg delta)` proven `reg <= r13` by a `cmp` + `jcc`
 * ending block `[s, e)` when `hp-pre` maps `reg -> delta > 0`, else `(values -1 -1 0)`.
 */
/** @param {XaiInstVec} imap @param {bigint} s @param {bigint} e @param {XaiStrIntMap} l2b @param {bigint} fallBlk @param {XaiFpMap} fpm @returns {[bigint, bigint, bigint]} */
function xavAmirHpProveEdge(imap, s, e, l2b, fallBlk, fpm) {
  const hp = xavFpmHp(fpm);
  if (((hp === null) || (nth(4n, hp) === null) || (al_wrap((e - s)) < 2n))) {
    return [-1n, -1n, 0n];
  } else {
    const ins1 = al_at(imap, al_wrap((e - 2n)));
    const ins0 = al_at(imap, al_wrap((e - 1n)));
    const op1 = head(ins1);
    const op0 = head(ins0);
    if ((!((op1 === 22n) && ((op0 === 5n) || (op0 === 6n))))) {
      return [-1n, -1n, 0n];
    } else {
      const r1 = xavI1(ins1);
      const r2 = xavI2(ins1);
      const cc = xavI1(ins0);
      const tgt = xavI2(ins0);
      const tk = xavLblKey(tgt);
      const tb = (l2b.has(tk) ? (l2b.get(tk) ?? null) : -1n);
      const pre = nth(4n, hp);
      if ((r2 === 13n)) {
        const d = xavHpPreGet(pre, r1);
        if ((d <= 0n)) {
          return [-1n, -1n, 0n];
        } else if ((al_equal(cc, "a") && (al_truthy(xavTrapLabelP(tgt)) || ((tb >= 0n) && (!(tb === fallBlk)))))) {
          return [fallBlk, r1, d];
        } else if ((al_equal(cc, "be") && (tb >= 0n) && (!(tb === fallBlk)))) {
          return [tb, r1, d];
        } else {
          return [-1n, -1n, 0n];
        }
      } else if ((r1 === 13n)) {
        const d = xavHpPreGet(pre, r2);
        if ((d <= 0n)) {
          return [-1n, -1n, 0n];
        } else if ((al_equal(cc, "b") && (al_truthy(xavTrapLabelP(tgt)) || ((tb >= 0n) && (!(tb === fallBlk)))))) {
          return [fallBlk, r2, d];
        } else if ((al_equal(cc, "ae") && (tb >= 0n) && (!(tb === fallBlk)))) {
          return [tb, r2, d];
        } else {
          return [-1n, -1n, 0n];
        }
      } else {
        return [-1n, -1n, 0n];
      }
    }
  }
}

/** Lift `hp-rem` and set `hp-cand` bit for `reg` inside `fpm[41]` on edges entering `hp-blk`. */
/** @param {XaiEdgeList} edges @param {bigint} hpBlk @param {bigint} hpReg @param {bigint} hpD @param {XaiEdgeList} acc @returns {XaiEdgeList} */
function xavAmirMarkHpEdges(edges, hpBlk, hpReg, hpD, acc) {
  if ((edges === null)) {
    return reverse(acc);
  } else {
    const ed = head(edges);
    const st = tail(ed);
    if ((!(head(ed) === hpBlk))) {
      return xavAmirMarkHpEdges(tail(edges), hpBlk, hpReg, hpD, cons(ed, acc));
    } else {
      const fpm = al_at(st, 10n);
      const hp = xavFpmHp(fpm);
      const rem = ((hp === null) ? 0n : nth(0n, hp));
      const grant = ((hp === null) ? 0n : nth(1n, hp));
      const rk = ((hp === null) ? 0n : nth(2n, hp));
      const hc = ((hp === null) ? 0n : nth(3n, hp));
      const pre = ((hp === null) ? null : nth(4n, hp));
      const rem1 = ((hpD > rem) ? hpD : rem);
      const hc1 = (hc | xavBit(hpReg));
      const nfpm = xavFpmHpPut(fpm, [rem1, grant, rk, hc1, pre]);
      const nst = xavAmirStCfiOf(
        xavAmirMkSt(
          al_at(st, 0n),
          al_at(st, 1n),
          al_at(st, 2n),
          al_at(st, 3n),
          al_at(st, 4n),
          al_at(st, 5n),
          al_at(st, 6n),
          al_at(st, 7n),
          al_at(st, 8n),
          al_at(st, 9n),
          nfpm,
          al_at(st, 11n),
          al_at(st, 12n),
          al_at(st, 13n)
        ),
        st
      );
      return xavAmirMarkHpEdges(tail(edges), hpBlk, hpReg, hpD, cons(cons(head(ed), nst), acc));
    }
  }
}

/** The reversed range list `acc` prepended onto `tail`. */
// local
function xavUsRevapp(acc, tail_2) {
  if ((acc === null)) {
    return tail_2;
  } else {
    return xavUsRevapp(tail(acc), cons(head(acc), tail_2));
  }
}

/**
 * Byte range set `u` with `[a, b)` added, overlapping and adjacent ranges coalesced; `acc` holds the kept ranges
 * below `a`, reversed.
 */
/** @param {bigint} a @param {bigint} b */
function xavUsAdd(u, a, b, acc) {
  if ((a >= b)) {
    return xavUsRevapp(acc, u);
  } else if ((u === null)) {
    return xavUsRevapp(acc, [cons(a, b)]);
  } else if ((tail(head(u)) < a)) {
    return xavUsAdd(tail(u), a, b, cons(head(u), acc));
  } else if ((b < head(head(u)))) {
    return xavUsRevapp(acc, cons(cons(a, b), u));
  } else {
    return xavUsAdd(tail(u), ((head(head(u)) < a) ? head(head(u)) : a), ((tail(head(u)) > b) ? tail(head(u)) : b), acc);
  }
}

/** Byte range set `u` with `[a, b)` removed; `acc` holds the kept ranges below `a`, reversed. */
/** @param {bigint} a @param {bigint} b */
function xavUsSub(u, a, b, acc) {
  if (((u === null) || (a >= b))) {
    return xavUsRevapp(acc, u);
  } else if ((tail(head(u)) <= a)) {
    return xavUsSub(tail(u), a, b, cons(head(u), acc));
  } else if ((b <= head(head(u)))) {
    return xavUsRevapp(acc, u);
  } else {
    const lo = head(head(u));
    const hi = tail(head(u));
    const acc1 = ((lo < a) ? cons(cons(lo, a), acc) : acc);
    if ((b < hi)) {
      return xavUsRevapp(acc1, cons(cons(b, hi), tail(u)));
    } else {
      return xavUsSub(tail(u), a, b, acc1);
    }
  }
}

/** Byte range set `u` without `[a, b)`, `u` itself (no allocation) when the two do not meet. */
/** @param {bigint} a @param {bigint} b */
function xavUsCut(u, a, b) {
  if (al_truthy(xavUsHitP(u, a, b))) {
    return xavUsSub(u, a, b, null);
  } else {
    return u;
  }
}

/** True when byte range set `u` meets the non-empty byte range `[a, b)`. */
/** @param {bigint} a @param {bigint} b @returns {boolean} */
function xavUsHitP(u, a, b) {
  return al_bool((xavUsFirstHit(u, a, b) >= 0n));
}

/** Offset from `a` of the first byte of `[a, b)` in byte range set `u`, or -1 when none is. */
/** @param {bigint} a @param {bigint} b @returns {bigint} */
function xavUsFirstHit(u, a, b) {
  if (((u === null) || (a >= b) || (b <= head(head(u))))) {
    return -1n;
  } else if ((a < tail(head(u)))) {
    if ((head(head(u)) > a)) {
      return al_wrap((head(head(u)) - a));
    } else {
      return 0n;
    }
  } else {
    return xavUsFirstHit(tail(u), a, b);
  }
}

/** Byte range set `u` without its bytes below `r`: the bytes an rsp increase to `r` frees. */
/** @param {bigint} r */
function xavUsDropBelow(u, r) {
  if ((u === null)) {
    return null;
  } else if ((tail(head(u)) <= r)) {
    return xavUsDropBelow(tail(u), r);
  } else if ((head(head(u)) < r)) {
    return cons(cons(r, tail(head(u))), tail(u));
  } else {
    return u;
  }
}

/** Union of byte range sets `u` and `v`, the CFG join of fpm key 40: a byte left unwritten on some path stays so. */
function xavUsUnion(u, v) {
  if ((v === null)) {
    return u;
  } else if (((u === null) || al_equal(u, v))) {
    return v;
  } else {
    return xavUsUnionLoop(u, v);
  }
}

/** Loop of xav-us-union adding the ranges of `v` one by one. */
// local
function xavUsUnionLoop(u, v) {
  if ((v === null)) {
    return u;
  } else {
    return xavUsUnionLoop(xavUsAdd(u, head(head(v)), tail(head(v)), null), tail(v));
  }
}

/** Update left-side keys of `a` against `b` for CFG `fpm` join, returning `a` pointer-identical when unchanged. */
// local
/** @param {XaiIntList} ks @param {XaiFpMap} a @param {XaiFpMap} b @returns {XaiFpMap} */
function xavFpmMergeLeft(ks, a, b) {
  if ((ks === null)) {
    return a;
  } else {
    const k = head(ks);
    const va = (a.get(k) ?? null);
    const a1 = (((k === 36n) || (k === 37n) || (k === 39n)) ? (() => {
      const m = (va | al_map_get_or(b, k, 0n));
      if ((m === va)) {
        return a;
      } else if ((m === 0n)) {
        return mapDel(a, k);
      } else {
        return mapPut(a, k, m);
      }
    })() : ((k === 40n) ? (() => {
      const m = xavUsUnion(va, al_map_get_or(b, k, null));
      if (al_equal(m, va)) {
        return a;
      } else {
        return mapPut(a, k, m);
      }
    })() : ((k === 41n) ? (() => {
      const m = xavHpJoin(va, al_map_get_or(b, k, null));
      if ((m === null)) {
        return mapDel(a, k);
      } else if (al_equal(m, va)) {
        return a;
      } else {
        return mapPut(a, k, m);
      }
    })() : ((k === 42n) ? (() => {
      const m = (va & al_map_get_or(b, 42n, 0n));
      if ((m === va)) {
        return a;
      } else if ((m === 0n)) {
        return mapDel(a, 42n);
      } else {
        return mapPut(a, 42n, m);
      }
    })() : ((b.has(k) && al_equal(va, (b.get(k) ?? null))) ? a : ((k >= 32n) ? mapDel(a, k) : (al_eq(va, sym("raw")) ? a : mapPut(a, k, sym("raw")))))))));
    return xavFpmMergeLeft(tail(ks), a1, b);
  }
}

/** Add right-only keys of `b` (absent from original `orig-a`) into `acc` for CFG `fpm` join. */
// local
/** @param {XaiIntList} ks @param {XaiFpMap} origA @param {XaiFpMap} b @param {XaiFpMap} acc @returns {XaiFpMap} */
function xavFpmMergeRight(ks, origA, b, acc) {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    if (origA.has(k)) {
      return xavFpmMergeRight(tail(ks), origA, b, acc);
    } else {
      const acc1 = (((k === 36n) || (k === 37n) || (k === 39n)) ? (() => {
        const vb = (b.get(k) ?? null);
        if ((vb === 0n)) {
          return acc;
        } else {
          return mapPut(acc, k, vb);
        }
      })() : ((k === 40n) ? mapPut(acc, k, (b.get(k) ?? null)) : ((k >= 32n) ? acc : mapPut(acc, k, sym("raw")))));
      return xavFpmMergeRight(tail(ks), origA, b, acc1);
    }
  }
}

/** Merge two `fp-map` instances monotonically across a CFG join, returning `a` pointer-identical when `a` subsumes `b`. */
/** @param {XaiFpMap} a @param {XaiFpMap} b @returns {XaiFpMap} */
function xavFpmMerge(a, b) {
  if (al_eq(a, b)) {
    return a;
  } else if (((al_len(a) === 0n) && (al_len(b) === 0n))) {
    return a;
  } else if ((al_len(a) === 0n)) {
    return xavFpmMergeRight(mapKeys(b), a, b, a);
  } else if ((al_len(b) === 0n)) {
    return xavFpmMergeLeft(mapKeys(a), a, b);
  } else {
    return xavFpmMergeRight(mapKeys(b), a, b, xavFpmMergeLeft(mapKeys(a), a, b));
  }
}

/** Compare two `fp-map` instances entry-by-entry without generic HAMT NaN scans. */
// local
/** @param {XaiIntList} ks @param {XaiFpMap} a @param {XaiFpMap} b @returns {boolean} */
function xavFpmEqLoop(ks, a, b) {
  if ((ks === null)) {
    return true;
  } else if (al_truthy((() => {
    const k = head(ks);
    return (
      b.has(k)
        ? (() => {
          const va = (a.get(k) ?? null);
          const vb = (b.get(k) ?? null);
          return (al_eq(va, vb) || al_equal(va, vb));
        })()
        : null
    );
  })())) {
    return xavFpmEqLoop(tail(ks), a, b);
  } else {
    return null;
  }
}

/** Fast pointer-first equality for `fp-map` instances. */
/** @param {XaiFpMap} a @param {XaiFpMap} b @returns {boolean} */
function xavFpmEqP(a, b) {
  if (al_eq(a, b)) {
    return true;
  } else if ((!(al_len(a) === al_len(b)))) {
    return null;
  } else if ((al_len(a) === 0n)) {
    return true;
  } else {
    return xavFpmEqLoop(mapKeys(a), a, b);
  }
}

/** Set a bit in the abstract state's frame/provenance flags word. */
/** @param {bigint} flags @param {bigint} bit @returns {bigint} */
function xavFlagSet(flags, bit) {
  return (flags | bit);
}

/** Clear bit(s) in the frame/provenance flags word (bits 0..12; bits 16.. carry the running-count HI, kept). */
/** @param {bigint} flags @param {bigint} bit @returns {bigint} */
function xavFlagClr(flags, bit) {
  return (flags & (bit ^ -1n));
}

/** Extract the 2-bit value-kind tag (uninit/tagged/raw/any) for a GPR from the packed 32-bit word. */
/** @param {bigint} vk @param {bigint} r @returns {bigint} */
function xavVkGet(vk, r) {
  return ((vk >> (al_wrap((r << 1n)) & 63n)) & 3n);
}

/** Update a single GPR's 2-bit value-kind tag inside the packed 32-bit value-kind word. */
/** @param {bigint} vk @param {bigint} r @param {bigint} v @returns {bigint} */
function xavVkSet(vk, r, v) {
  const sh = al_wrap((r << 1n));
  const clr = ((al_wrap((3n << (sh & 63n))) ^ 4294967295n) & 4294967295n);
  return ((vk & clr) | al_wrap(((v & 3n) << (sh & 63n))));
}

/** Lattice total order: tagged(1) < any(3) < uninit(0) < raw(2) */
/** @param {bigint} v @returns {bigint} */
function xavVkRank(v) {
  switch (v) {
    case 1n:
    {
      return 0n;
    }
    case 3n:
    {
      return 1n;
    }
    case 0n:
    {
      return 2n;
    }
    default:
    {
      return 3n;
    }
  }
}

/** Join two single-register value kinds using the conservative safety lattice (tagged < any < uninit < raw). */
/** @param {bigint} a @param {bigint} b @returns {bigint} */
function xavVkJoin1(a, b) {
  if ((a === b)) {
    return a;
  } else if ((xavVkRank(a) >= xavVkRank(b))) {
    return a;
  } else {
    return b;
  }
}

/**
 * Pointwise join of 16 two-bit value kinds. The inverted low bit is the high rank bit;
 * the original high bit is the low rank bit. Select the right lane only when its rank is larger.
 */
/** @param {bigint} v1 @param {bigint} v2 @returns {bigint} */
function xavVkJoin(v1, v2) {
  const diff = (v1 ^ v2);
  const hiDiff = (diff & 1431655765n);
  const rightHiWins = (v1 & hiDiff);
  const rightLoWins = ((v2 >> 1n) & (diff >> 1n));
  const right = (rightHiWins | (rightLoWins & (1431655765n ^ hiDiff)));
  const lanes = (right | al_wrap((right << 1n)));
  return (v1 ^ (lanes & diff));
}

/** Return (values gpr-reads gpr-writes xmm-reads xmm-writes) bitmasks for instruction */
function xavInstRwMasks(ins) {
  const op = head(ins);
  switch (op) {
    case 0n:
    case 5n:
    case 6n:
    case 7n:
    case 8n:
    case 20n:
    case 21n:
    case 46n:
    case 47n:
    case 48n:
    case 49n:
    case 50n:
    case 51n:
    case 191n:
    case 267n:
    case 75n:
    case 105n:
    case 186n:
    {
      return [0n, 0n, 0n, 0n];
    }
    case 1n:
    {
      return [xavBitm(xavI2(ins)), xavBitm(xavI1(ins)), 0n, 0n];
    }
    case 2n:
    case 14n:
    case 38n:
    case 135n:
    case 261n:
    {
      return [xavBitm(xavI2(ins)), xavBitm(xavI1(ins)), 0n, 0n];
    }
    case 3n:
    case 39n:
    case 136n:
    {
      return [(xavBitm(xavI1(ins)) | xavBitm(xavI3(ins))), 0n, 0n, 0n];
    }
    case 142n:
    {
      return [xavBitm(xavI1(ins)), 0n, 0n, 0n];
    }
    case 4n:
    case 15n:
    case 16n:
    case 70n:
    {
      return [0n, xavBitm(xavI1(ins)), 0n, 0n];
    }
    case 9n:
    {
      return [0n, 0n, 0n, 0n];
    }
    case 10n:
    case 13n:
    {
      return [xavBitm(xavI1(ins)), 0n, 0n, 0n];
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
    case 138n:
    case 207n:
    case 183n:
    case 266n:
    {
      const b = xavBitm(xavI1(ins));
      return [b, b, 0n, 0n];
    }
    case 17n:
    case 71n:
    {
      return [xavBitm(xavI2(ins)), 0n, 0n, 0n];
    }
    case 18n:
    {
      return [xavBitm(xavI1(ins)), 0n, 0n, 0n];
    }
    case 19n:
    {
      return [0n, xavBitm(xavI1(ins)), 0n, 0n];
    }
    case 22n:
    case 28n:
    case 263n:
    {
      return [(xavBitm(xavI1(ins)) | xavBitm(xavI2(ins))), 0n, 0n, 0n];
    }
    case 24n:
    case 27n:
    case 163n:
    {
      const d = xavI1(ins);
      const s = xavI2(ins);
      if ((d === s)) {
        return [0n, xavBitm(d), 0n, 0n];
      } else {
        return [(xavBitm(d) | xavBitm(s)), xavBitm(d), 0n, 0n];
      }
    }
    case 23n:
    case 25n:
    case 26n:
    case 29n:
    case 30n:
    case 37n:
    {
      const d = xavI1(ins);
      const s = xavI2(ins);
      return [(xavBitm(d) | xavBitm(s)), xavBitm(d), 0n, 0n];
    }
    case 40n:
    case 42n:
    case 44n:
    case 187n:
    case 120n:
    case 246n:
    case 247n:
    {
      return [(xavBitm(xavI2(ins)) | xavBitm(xavI3(ins))), xavBitm(xavI1(ins)), 0n, 0n];
    }
    case 41n:
    case 43n:
    case 45n:
    case 188n:
    case 190n:
    case 248n:
    {
      return [(xavBitm(xavI1(ins)) | (xavBitm(xavI2(ins)) | xavBitm(xavI3(ins)))), 0n, 0n, 0n];
    }
    case 52n:
    {
      return [1n, 4n, 0n, 0n];
    }
    case 53n:
    {
      return [1n, 2051n, 0n, 0n];
    }
    case 54n:
    case 55n:
    {
      return [194n, 194n, 0n, 0n];
    }
    case 243n:
    case 244n:
    {
      return [131n, 130n, 0n, 0n];
    }
    case 56n:
    case 69n:
    case 189n:
    {
      return [xavBitm(xavI2(ins)), xavBitm(xavI1(ins)), 0n, 0n];
    }
    case 78n:
    case 139n:
    {
      return [(xavBitm(xavI1(ins)) | xavBitm(xavI2(ins))), xavBitm(xavI1(ins)), 0n, 0n];
    }
    case 57n:
    case 58n:
    case 67n:
    {
      return [(xavBitm(xavI1(ins)) | 2n), xavBitm(xavI1(ins)), 0n, 0n];
    }
    case 59n:
    case 60n:
    {
      return [xavBitm(xavI1(ins)), 0n, 0n, 0n];
    }
    case 63n:
    case 64n:
    {
      return [(1n | xavBitm(xavI1(ins))), 5n, 0n, 0n];
    }
    case 65n:
    case 66n:
    case 238n:
    {
      return [(5n | xavBitm(xavI1(ins))), 5n, 0n, 0n];
    }
    case 68n:
    {
      return [0n, 5n, 0n, 0n];
    }
    case 72n:
    case 73n:
    {
      return [(xavBitm(xavI1(ins)) | xavBitm(xavI3(ins))), xavBitm(xavI3(ins)), 0n, 0n];
    }
    case 74n:
    {
      return [(1n | (xavBitm(xavI1(ins)) | xavBitm(xavI3(ins)))), 1n, 0n, 0n];
    }
    case 76n:
    {
      const d = xavI2(ins);
      const s = xavI3(ins);
      return [(xavBitm(d) | xavBitm(s)), xavBitm(d), 0n, 0n];
    }
    case 77n:
    {
      return [xavBitm(xavI2(ins)), xavBitm(xavI1(ins)), 0n, 0n];
    }
    case 79n:
    case 92n:
    case 259n:
    {
      return [xavBitm(xavI2(ins)), 0n, 0n, xavBitm(xavI1(ins))];
    }
    case 80n:
    case 84n:
    case 93n:
    case 132n:
    case 260n:
    case 271n:
    case 272n:
    {
      return [0n, xavBitm(xavI1(ins)), xavBitm(xavI2(ins)), 0n];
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
    {
      return [xavBitm(xavI2(ins)), 0n, 0n, xavBitm(xavI1(ins))];
    }
    case 196n:
    case 197n:
    case 210n:
    {
      return [(xavBitm(xavI2(ins)) | xavBitm(xavI3(ins))), 0n, 0n, xavBitm(xavI1(ins))];
    }
    case 211n:
    {
      return [(xavBitm(xavI1(ins)) | xavBitm(xavI2(ins))), 0n, xavBitm(xavI3(ins)), 0n];
    }
    case 180n:
    {
      return [0n, 0n, 0n, xavBitm(xavI1(ins))];
    }
    case 82n:
    case 83n:
    case 85n:
    case 86n:
    case 87n:
    case 88n:
    case 89n:
    case 99n:
    case 100n:
    case 101n:
    case 102n:
    case 118n:
    case 119n:
    case 153n:
    case 154n:
    case 156n:
    case 157n:
    case 159n:
    case 160n:
    case 179n:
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
    case 239n:
    case 240n:
    case 241n:
    case 242n:
    {
      const d = xavI1(ins);
      const s = xavI2(ins);
      return [0n, 0n, (xavBitm(d) | xavBitm(s)), xavBitm(d)];
    }
    case 90n:
    case 94n:
    case 116n:
    case 117n:
    case 133n:
    case 152n:
    case 155n:
    case 209n:
    case 262n:
    {
      return [0n, 0n, xavBitm(xavI2(ins)), xavBitm(xavI1(ins))];
    }
    case 158n:
    {
      const d = xavI1(ins);
      const s = xavI2(ins);
      return [0n, 0n, (1n | (xavBitm(d) | xavBitm(s))), xavBitm(d)];
    }
    case 91n:
    {
      return [0n, 0n, (xavBitm(xavI1(ins)) | xavBitm(xavI2(ins))), 0n];
    }
    case 96n:
    case 98n:
    case 107n:
    case 115n:
    case 122n:
    case 128n:
    case 151n:
    {
      return [xavBitm(xavI1(ins)), 0n, xavBitm(xavI3(ins)), 0n];
    }
    case 103n:
    {
      return [3n, 15n, 0n, 0n];
    }
    case 104n:
    {
      return [2n, 5n, 0n, 0n];
    }
    case 227n:
    case 228n:
    case 229n:
    {
      return [4n, 1n, 0n, 0n];
    }
    case 230n:
    case 231n:
    case 232n:
    {
      return [5n, 0n, 0n, 0n];
    }
    case 233n:
    {
      return [2n, 5n, 0n, 0n];
    }
    case 234n:
    {
      return [7n, 0n, 0n, 0n];
    }
    case 235n:
    case 236n:
    {
      return [0n, xavBitm(xavI1(ins)), 0n, 0n];
    }
    case 237n:
    {
      return [0n, 0n, 0n, 0n];
    }
    case 108n:
    case 109n:
    case 123n:
    case 124n:
    case 129n:
    case 130n:
    case 131n:
    case 212n:
    case 213n:
    {
      return [0n, 0n, (xavBitm(xavI2(ins)) | xavBitm(xavI3(ins))), xavBitm(xavI1(ins))];
    }
    case 110n:
    case 125n:
    case 161n:
    case 162n:
    case 215n:
    case 216n:
    {
      return [0n, 0n, (xavBitm(xavI1(ins)) | (xavBitm(xavI2(ins)) | xavBitm(xavI3(ins)))), xavBitm(xavI1(ins))];
    }
    case 112n:
    {
      return [0n, 0n, xavBitm(xavI2(ins)), xavBitm(xavI1(ins))];
    }
    case 113n:
    {
      const d = xavI1(ins);
      const s1 = xavI2(ins);
      const s2 = xavI3(ins);
      if ((s1 === s2)) {
        return [0n, 0n, 0n, xavBitm(d)];
      } else {
        return [0n, 0n, (xavBitm(s1) | xavBitm(s2)), xavBitm(d)];
      }
    }
    case 164n:
    case 165n:
    case 166n:
    case 167n:
    case 173n:
    case 214n:
    case 225n:
    case 226n:
    case 253n:
    case 254n:
    case 255n:
    case 256n:
    case 258n:
    case 265n:
    {
      return [0n, 0n, xavBitm(xavI2(ins)), xavBitm(xavI1(ins))];
    }
    case 168n:
    {
      const d = xavI1(ins);
      const s = xavI2(ins);
      if ((d === s)) {
        return [0n, 0n, 0n, xavBitm(d)];
      } else {
        return [0n, 0n, (xavBitm(d) | xavBitm(s)), xavBitm(d)];
      }
    }
    case 220n:
    {
      return [0n, 0n, xavBitm(xavI1(ins)), xavBitm(xavI1(ins))];
    }
    case 169n:
    case 170n:
    case 217n:
    case 218n:
    case 219n:
    case 221n:
    case 222n:
    case 223n:
    case 224n:
    {
      const d = xavI1(ins);
      const s = xavI2(ins);
      return [0n, 0n, (xavBitm(d) | xavBitm(s)), xavBitm(d)];
    }
    case 171n:
    {
      return [xavBitm(xavI2(ins)), 0n, 0n, xavBitm(xavI1(ins))];
    }
    case 172n:
    case 174n:
    case 249n:
    case 250n:
    case 251n:
    case 252n:
    case 257n:
    case 264n:
    case 268n:
    case 269n:
    case 270n:
    {
      return [0n, 0n, (xavBitm(xavI2(ins)) | xavBitm(xavI3(ins))), xavBitm(xavI1(ins))];
    }
    case 175n:
    case 176n:
    {
      return [0n, 0n, (xavBitm(xavI1(ins)) | (xavBitm(xavI2(ins)) | xavBitm(xavI3(ins)))), xavBitm(xavI1(ins))];
    }
    case 177n:
    {
      return [0n, xavBitm(xavI1(ins)), 0n, 0n];
    }
    case 178n:
    {
      return [xavBitm(xavI1(ins)), 0n, 0n, 0n];
    }
    default:
    {
      return [0n, 0n, 0n, 0n];
    }
  }
}

/** Find first set bit index in 16-bit mask (for diagnostic reporting) */
/** @param {bigint} mask @param {bigint} i @returns {bigint} */
function xavFirstBitLoop(mask, i) {
  if ((i >= 16n)) {
    return -1n;
  } else if ((!((mask & al_wrap((1n << (i & 63n)))) === 0n))) {
    return i;
  } else {
    return xavFirstBitLoop(mask, al_wrap((i + 1n)));
  }
}

/** Return the lowest set bit index in `[i, 32)` of 32-bit mask `mask`, or `-1` (for AArch64 32-register/32-slot masks). */
/** @param {bigint} mask @param {bigint} i @returns {bigint} */
function xavA64FirstBit(mask, i) {
  if ((i >= 32n)) {
    return -1n;
  } else if ((!((mask & al_wrap((1n << (i & 63n)))) === 0n))) {
    return i;
  } else {
    return xavA64FirstBit(mask, al_wrap((i + 1n)));
  }
}

/** Check whether [rbp + off] is inside the GC-scanned local slot window [-8*(nslots+1), -40] */
/** @param {boolean} framed @param {bigint} nslots @param {bigint} off @returns {boolean} */
function xavIsGcSlotP(framed, nslots, off) {
  return (
    al_truthy(framed)
      ? (
        al_bool((nslots > 3n)) &&
        (al_bool((off <= -40n)) && al_bool((off >= al_wrap((-8n * al_wrap((nslots + 1n)))))))
      )
      : null
  );
}

/** Floor-align signed byte offset to 8-byte slot boundary via two's-complement bitmask */
/** @param {bigint} x @returns {bigint} */
function xavAlignDown8(x) {
  return (x & -8n);
}

/** Taint every 8-byte GC slot in [gc-lo, -40] overlapping half-open byte range [lo, hi), keeping `'clob` and `'adr`. */
/** @param {bigint} slot @param {bigint} endSlot @param {XaiRslotsMap} rslots @returns {XaiRslotsMap} */
function xavTaintGcLoop(slot, endSlot, rslots) {
  if ((slot > endSlot)) {
    return rslots;
  } else {
    return xavTaintGcLoop(al_wrap((slot + 8n)), endSlot, (() => {
      const tg = xavRsGet(rslots, slot);
      if ((al_eq(tg, sym("clob")) || al_eq(tg, sym("adr")))) {
        return rslots;
      } else {
        return xavRsPut(rslots, slot, true);
      }
    })());
  }
}

/**
 * Taint 8-byte stack slots overlapped by a raw/partial/unaligned store over [lo, hi): fully covered slots become raw (t),
 * while a partially covered 'uninit or 'adr slot keeps its tag so unwritten bytes stay unreadable and address bytes keep
 * provenance, and a call-clobbered dead spill ('clob) always stays 'clob.
 */
/** @param {bigint} slot @param {bigint} endSlot @param {bigint} lo @param {bigint} hi @param {XaiRslotsMap} rslots @returns {XaiRslotsMap} */
function xavTaintStoreLoop(slot, endSlot, lo, hi, rslots) {
  if ((slot > endSlot)) {
    return rslots;
  } else {
    return xavTaintStoreLoop(al_wrap((slot + 8n)), endSlot, lo, hi, (() => {
      const tag = xavRsGet(rslots, slot);
      if ((al_eq(tag, sym("clob")) ||
        (((slot < lo) || (al_wrap((slot + 8n)) > hi)) &&
          (al_eq(tag, sym("uninit")) || al_eq(tag, sym("adr")))))) {
        return rslots;
      } else {
        return xavRsPut(rslots, slot, true);
      }
    })());
  }
}

/**
 * Clip a stack store span [lo, hi) below the frame header (-32) and apply coverage-aware raw tainting at any depth: a
 * raw store far below the GC window still taints its slot, so a later 8-byte reload of it is raw, never "any".
 */
/** @param {bigint} lo @param {bigint} hi @param {XaiRslotsMap} rslots @returns {XaiRslotsMap} */
function xavTaintStoreRange(lo, hi, rslots) {
  const ahi = ((hi < -32n) ? hi : -32n);
  if ((lo >= ahi)) {
    return rslots;
  } else {
    return xavTaintStoreLoop(xavAlignDown8(lo), xavAlignDown8(al_wrap((ahi - 1n))), lo, hi, rslots);
  }
}

/**
 * Mark the 8-byte stack slots at rbp offsets from OFF down to END (step 8) 'uninit (unknown contents); `'clob` dead
 * spills and `'adr` address spills always keep their tag across slot reuse, and with KEEP-RAW plain raw slots stay raw.
 */
function xavUninitRangeLoop(off, end, rslots, keepRaw) {
  if ((off < end)) {
    return rslots;
  } else {
    return xavUninitRangeLoop(al_wrap((off - 8n)), end, (() => {
      const tag = xavRsGet(rslots, off);
      if ((al_eq(tag, sym("clob")) || al_eq(tag, sym("adr")) || (al_truthy(keepRaw) && al_eq(tag, true)))) {
        return rslots;
      } else {
        return xavRsPut(rslots, off, sym("uninit"));
      }
    })(), keepRaw);
  }
}

/**
 * Value kind of an 8-byte load from the frame slot at rbp offset ROFF (tracked when 8-aligned and <= TOP): 'nfx is a
 * tagged pointer (1) and a raw tag is raw (2). An 'uninit GC slot of the counted window (GC-P: never written, or not
 * scanned by the last GC) holds garbage, never a root, so it is raw (2); an 'uninit spill slot outside the window keeps
 * "any" (3), as the allocator spills only non-pointer values there (a fixnum may live across a GC call unscanned).
 * Other tracked slots are "any" (3) unless GC-P marks a scanned root (1). Above TOP, the frame header words (GC count
 * word [rbp-8], saved rbp [rbp+0], return address [rbp+8]) are raw machine words (2) and only the caller's stack
 * arguments ([rbp+16] and up) are "any" (3). A misaligned load splices the bytes of two slots: raw (2).
 */
/** @param {bigint} roff @param {bigint} top @param {XaiRslotsMap} rslots @param {boolean} gcP @returns {bigint} */
function xavFrameLoadKind(roff, top, rslots, gcP) {
  if ((!((roff & 7n) === 0n))) {
    return 2n;
  } else if ((roff > top)) {
    if (((roff >= -8n) && (roff < 16n))) {
      return 2n;
    } else {
      return 3n;
    }
  } else {
    const rtag = xavRsGet(rslots, roff);
    if ((al_eq(rtag, sym("nfx")) || al_eq(rtag, sym("nfx-nil")) || al_eq(rtag, sym("fx")))) {
      return 1n;
    } else if (al_eq(rtag, sym("uninit"))) {
      if (al_truthy(gcP)) {
        return 2n;
      } else {
        return 3n;
      }
    } else if ((!(rtag === null))) {
      return 2n;
    } else if (al_truthy(gcP)) {
      return 1n;
    } else {
      return 3n;
    }
  }
}

/**
 * Running GC slot counts: bits 16.. of the frame flags word hold HI, the largest count any path into this point may
 * have in [rbp-8], while nslots holds the smallest (xav-state-merge keeps both).
 */
function xavHi(flags) {
  return (flags >> 16n);
}

/** Replace HI in a frame flags word. */
function xavHiSet(flags, h) {
  return ((flags & 65535n) | al_wrap((h << 16n)));
}

/** Access width of a SIB vector move (210 / 211): 32 bytes for the ymm kinds 2 / 3, else 16. */
/** @param {readonly unknown[]} ins @returns {bigint} */
function xavVsibWidth(ins) {
  const k = nth(6n, ins);
  if ((al_truthy(fixnump(k)) && (k >= 2n))) {
    return 32n;
  } else {
    return 16n;
  }
}

/**
 * Classify memory access via [base+disp] or SIB, returning (values mkind base disp width):
 *   mkind: 0=none, 1=int-load, 2=flt-load, 3=int-store8 (mov-mr), 4=partial/atomic-store,
 *          5=flt/simd-store, 6=sib-load, 7=sib-store
 */
function xavMemAccessInfo(ins) {
  const op = head(ins);
  switch (op) {
    case 2n:
    {
      return [1n, xavI2(ins), xavI3(ins), 8n];
    }
    case 135n:
    case 261n:
    {
      return [1n, xavI2(ins), xavI3(ins), 4n];
    }
    case 136n:
    {
      return [4n, xavI1(ins), xavI2(ins), 4n];
    }
    case 38n:
    {
      return [1n, xavI2(ins), xavI3(ins), 1n];
    }
    case 81n:
    {
      return [2n, xavI2(ins), xavI3(ins), 16n];
    }
    case 95n:
    {
      return [2n, xavI2(ins), xavI3(ins), 8n];
    }
    case 97n:
    {
      return [2n, xavI2(ins), xavI3(ins), 16n];
    }
    case 106n:
    {
      return [2n, xavI2(ins), xavI3(ins), 32n];
    }
    case 111n:
    {
      return [2n, xavI2(ins), xavI3(ins), 8n];
    }
    case 114n:
    {
      return [2n, xavI2(ins), xavI3(ins), 4n];
    }
    case 121n:
    {
      return [2n, xavI2(ins), xavI3(ins), 32n];
    }
    case 134n:
    {
      return [2n, xavI2(ins), xavI3(ins), 16n];
    }
    case 171n:
    {
      return [2n, xavI2(ins), xavI3(ins), 16n];
    }
    case 126n:
    {
      return [2n, xavI2(ins), xavI3(ins), 4n];
    }
    case 127n:
    {
      return [2n, xavI2(ins), xavI3(ins), 32n];
    }
    case 3n:
    {
      return [3n, xavI1(ins), xavI2(ins), 8n];
    }
    case 142n:
    {
      return [3n, xavI1(ins), xavI2(ins), 8n];
    }
    case 39n:
    {
      return [4n, xavI1(ins), xavI2(ins), 1n];
    }
    case 72n:
    case 73n:
    case 74n:
    {
      return [4n, xavI1(ins), xavI2(ins), 8n];
    }
    case 96n:
    {
      return [5n, xavI1(ins), xavI2(ins), 8n];
    }
    case 98n:
    {
      return [5n, xavI1(ins), xavI2(ins), 16n];
    }
    case 151n:
    {
      return [5n, xavI1(ins), xavI2(ins), 16n];
    }
    case 107n:
    {
      return [5n, xavI1(ins), xavI2(ins), 32n];
    }
    case 115n:
    {
      return [5n, xavI1(ins), xavI2(ins), 4n];
    }
    case 122n:
    {
      return [5n, xavI1(ins), xavI2(ins), 32n];
    }
    case 128n:
    {
      return [5n, xavI1(ins), xavI2(ins), 32n];
    }
    case 40n:
    {
      return [6n, xavI2(ins), 0n, 1n];
    }
    case 246n:
    {
      return [6n, xavI2(ins), 0n, 2n];
    }
    case 42n:
    case 247n:
    {
      return [6n, xavI2(ins), 0n, 4n];
    }
    case 44n:
    {
      return [6n, xavI2(ins), 0n, 8n];
    }
    case 187n:
    {
      return [6n, xavI2(ins), 0n, 8n];
    }
    case 196n:
    {
      return [6n, xavI2(ins), 0n, 8n];
    }
    case 197n:
    {
      return [6n, xavI2(ins), 0n, 4n];
    }
    case 210n:
    {
      return [6n, xavI2(ins), 0n, xavVsibWidth(ins)];
    }
    case 120n:
    {
      return [6n, xavI2(ins), 0n, 4n];
    }
    case 41n:
    {
      return [7n, xavI1(ins), 0n, 1n];
    }
    case 43n:
    case 248n:
    {
      return [7n, xavI1(ins), 0n, 4n];
    }
    case 45n:
    {
      return [7n, xavI1(ins), 0n, 8n];
    }
    case 188n:
    {
      return [7n, xavI1(ins), 0n, 8n];
    }
    case 190n:
    {
      return [7n, xavI1(ins), 0n, 8n];
    }
    case 211n:
    {
      return [7n, xavI1(ins), 0n, xavVsibWidth(ins)];
    }
    default:
    {
      return [0n, 0n, 0n, 0n];
    }
  }
}

/**
 * Static .rodata object labels that may be tagged immediately after (15 dst lbl) via (11 dst tag), each only by its
 * own tag and classified by its exact namespace (xav-amir-user-ns-p, never a namespace spelled inside a user function
 * name such as `xclo:foo_xstr_1`). Excludes all defined .text code labels (code-lbls), function entries and the
 * runtime code routines named like static closures (rt_clo_name, rt_clo_name_in_table) so raw code pointers cannot be
 * laundered!
 */
/** @param {bigint} tag @param {XaiStrSet} codeLbls @returns {boolean} */
function xavStaticDataTagP(lbl, tag, codeLbls) {
  if (((!stringp(lbl)) ||
    ((!(codeLbls === null)) && codeLbls.has(xavLblKey(lbl))) ||
    al_truthy(xavAmirUserNsP(lbl, "xfn_")) ||
    al_truthy(xavAmirUserNsP(lbl, "xfn:")) ||
    al_equal(lbl, "rt_clo_name") ||
    al_equal(lbl, "rt_clo_name_in_table"))) {
    return null;
  } else {
    switch (tag) {
      case 2n:
      {
        return al_or(xavAmirUserNsP(lbl, "xstr_"), () => xavAmirUserNsP(lbl, "xbx_db_"));
      }
      case 4n:
      {
        return al_or(
          xavAmirUserNsP(lbl, "xclo_"),
          () => al_or(xavAmirUserNsP(lbl, "xclo:"), () => xavStrStartsWithP(lbl, "rt_clo_"))
        );
      }
      case 5n:
      {
        return al_or(xavAmirUserNsP(lbl, "xbx_df64_"), () => xavAmirUserNsP(lbl, "xbx_dtv_"));
      }
      default:
      {
        return null;
      }
    }
  }
}

/**
 * Known non-fixnum mov-rrip data labels (symbols, empty string, bigints, quoted constants; not xg_* globals), by exact
 * namespace (xav-amir-user-ns-p), so neither `xfn:foo_xsym_1` nor `alien_foo_xq_1` (code) counts as a value slot.
 */
function xavRripNonfxLblP(lbl) {
  return (
    stringp(lbl)
      ? (
        al_equal(lbl, "rt_val_t")
          ? true
          : (
            al_equal(lbl, "rt_val_empty_str")
              ? true
              : al_or(
                xavAmirUserNsP(lbl, "xsym_"),
                () => al_or(xavAmirUserNsP(lbl, "xbig_"), () => xavAmirUserNsP(lbl, "xq_"))
              )
          )
      )
      : null
  );
}

/** Runtime helpers known to return non-fixnum tagged pointers (never fixnums) */
function xavRtNonfxRetP(tgt) {
  return (
    stringp(tgt) &&
    (
      al_equal(tgt, "rt_b_cons") ||
      (
        al_equal(tgt, "rt_alloc_clo") ||
        (
          al_equal(tgt, "rt_make_clo") ||
          (
            al_equal(tgt, "rt_b_vec") ||
            (
              al_equal(tgt, "rt_b_cat") ||
              (
                al_equal(tgt, "rt_b_str") ||
                (al_equal(tgt, "rt_b_list") || (al_equal(tgt, "rt_b_map") || al_equal(tgt, "rt_b_f64_box")))
              )
            )
          )
        )
      )
    )
  );
}

/**
 * Update reg-vkind, raw-slots, and non-fixnum mask (nfx) for a non-call instruction.
 * raw (2) is STICKY through arithmetic/bitwise/shift/lea/mul ops so raw cannot be laundered to any (3)!
 * Non-fixnum tagged values (nil=7, heap/static pointers) are tracked in nfx so tag-forging ALU ops yield raw (2)!
 */
/** @param {readonly unknown[]} ins @param {bigint} prevVk @param {bigint} prevNfx @param {bigint} rsp @param {boolean} framed @param {bigint} nslots @param {bigint} vk @param {XaiRslotsMap} rslots @param {boolean} r10Alloc @param {bigint} nfx @param {XaiStrSet} codeLbls @param {XaiFpMap} fpm */
function xavUpdateVkind(ins, prevIns, prevVk, prevNfx, rsp, framed, nslots, vk, rslots, r10Alloc, nfx, codeLbls, fpm) {
  const op = head(ins);
  switch (op) {
    case 38n:
    case 40n:
    case 42n:
    case 56n:
    case 69n:
    case 78n:
    case 189n:
    case 80n:
    case 84n:
    case 93n:
    case 120n:
    case 132n:
    case 135n:
    case 137n:
    case 138n:
    case 207n:
    case 139n:
    case 177n:
    case 183n:
    case 235n:
    case 236n:
    case 245n:
    case 246n:
    case 247n:
    case 260n:
    case 261n:
    case 266n:
    case 271n:
    case 272n:
    {
      const d = xavI1(ins);
      return [xavVkSet(vk, d, 2n), rslots, xavNfxClr(nfx, d)];
    }
    case 53n:
    {
      return [xavVkSet(xavVkSet(xavVkSet(vk, 0n, 2n), 1n, 2n), 11n, 2n), rslots, xavNfxClr(xavNfxClr(xavNfxClr(nfx, 0n), 1n), 11n)];
    }
    case 227n:
    case 228n:
    case 229n:
    {
      return [xavVkSet(vk, 0n, 2n), rslots, xavNfxClr(nfx, 0n)];
    }
    case 35n:
    case 36n:
    {
      const dst = xavI1(ins);
      const cnt = xavI2(ins);
      const isPow2Mod = (
        al_bool((op === 35n)) &&
        (
          al_bool((!(prevIns === null))) &&
          (
            al_bool((head(prevIns) === 34n)) &&
            (
              al_bool((xavI1(prevIns) === dst)) &&
              (
                al_bool((xavI2(prevIns) === cnt)) &&
                (al_bool((xavVkGet(prevVk, dst) === 1n)) && al_bool((!(al_truthy(xavNfxP(prevNfx, dst))))))
              )
            )
          )
        )
      );
      if ((cnt === 0n)) {
        return [vk, rslots, nfx];
      } else if (al_truthy(isPow2Mod)) {
        return [xavVkSet(vk, dst, 1n), rslots, xavNfxClr(nfx, dst)];
      } else {
        return [xavVkSet(vk, dst, 2n), rslots, xavNfxClr(nfx, dst)];
      }
    }
    case 58n:
    case 67n:
    {
      const d = xavI1(ins);
      return [xavVkSet(vk, d, 2n), rslots, xavNfxClr(nfx, d)];
    }
    case 34n:
    {
      const dst = xavI1(ins);
      const cnt = (xavI2(ins) & 63n);
      const cur = xavVkGet(vk, dst);
      const k = ((cnt === 0n) ? cur : ((cnt >= 3n) ? 1n : (((cur === 2n) || al_truthy(xavNfxP(nfx, dst))) ? 2n : ((cur === 1n) ? 1n : 3n))));
      const nnfx = ((cnt === 0n) ? nfx : xavNfxClr(nfx, dst));
      return [xavVkSet(vk, dst, k), rslots, nnfx];
    }
    case 52n:
    {
      return [xavVkSet(vk, 2n, 2n), rslots, xavNfxClr(nfx, 2n)];
    }
    case 65n:
    case 66n:
    case 68n:
    case 233n:
    case 238n:
    {
      return [xavVkSet(xavVkSet(vk, 0n, 2n), 2n, 2n), rslots, xavNfxClr(xavNfxClr(nfx, 0n), 2n)];
    }
    case 77n:
    {
      const dst = xavI1(ins);
      const src = xavI2(ins);
      const imm = xavI3(ins);
      const sk = xavVkGet(vk, src);
      const k = (((imm & 7n) === 0n) ? 1n : (((sk === 2n) || al_truthy(xavNfxP(nfx, src))) ? 2n : ((sk === 1n) ? 1n : 3n)));
      return [xavVkSet(vk, dst, k), rslots, xavNfxClr(nfx, dst)];
    }
    case 4n:
    {
      const dst = xavI1(ins);
      const imm = xavI2(ins);
      const isNil = al_equal(imm, 7n);
      const k = ((al_truthy(isNil) || al_equal(al_mod(imm, 8n), 0n)) ? 1n : 2n);
      return [xavVkSet(vk, dst, k), rslots, xavNfxPut(nfx, dst, isNil)];
    }
    case 16n:
    {
      const dst = xavI1(ins);
      const lbl = xavI2(ins);
      return [xavVkSet(vk, dst, 1n), rslots, xavNfxPut(nfx, dst, xavRripNonfxLblP(lbl))];
    }
    case 15n:
    {
      const dst = xavI1(ins);
      return [xavVkSet(vk, dst, 2n), rslots, xavNfxClr(nfx, dst)];
    }
    case 14n:
    {
      const dst = xavI1(ins);
      const base = xavI2(ins);
      const disp = xavI3(ins);
      const lo = (disp & 7n);
      const bk = xavVkGet(vk, base);
      const bnfx = xavNfxP(nfx, base);
      const isStaticTag = (
        (!(prevIns === null))
          ? (
            (head(prevIns) === 15n)
              ? ((xavI1(prevIns) === base) ? xavStaticDataTagP(xavI2(prevIns), disp, codeLbls) : null)
              : null
          )
          : null
      );
      const isPtrTag = (
        al_truthy(isStaticTag)
          ? isStaticTag
          : (
            ((base === 12n) && numberp(disp) && (disp >= 1n) && (disp <= 6n))
              ? true
              : (
                (base === 10n)
                  ? (numberp(disp) ? ((disp >= 1n) ? ((disp <= 6n) ? r10Alloc : null) : null) : null)
                  : null
              )
          )
      );
      const k = (al_truthy(isPtrTag) ? 1n : (((base === 12n) && (lo === 0n)) ? 2n : ((bk === 2n) ? 2n : ((!(lo === 0n)) ? 2n : ((al_truthy(bnfx) && (!(disp === 0n))) ? 2n : ((bk === 1n) ? 1n : 3n))))));
      const dnfx = (
        al_truthy(isPtrTag)
          ? isPtrTag
          : (al_truthy(bnfx) ? (al_bool((disp === 0n)) && al_bool((!(k === 2n)))) : null)
      );
      return [xavVkSet(vk, dst, k), rslots, xavNfxPut(nfx, dst, dnfx)];
    }
    case 1n:
    {
      const d = xavI1(ins);
      const s = xavI2(ins);
      return [xavVkSet(vk, d, xavVkGet(vk, s)), rslots, xavNfxPut(nfx, d, xavNfxP(nfx, s))];
    }
    case 2n:
    {
      const dst = xavI1(ins);
      const base = xavI2(ins);
      const off = xavI3(ins);
      const be = xavFpBaseEa(base, rsp, framed, fpm);
      if (al_eq(be, sym("raw"))) {
        return [xavVkSet(vk, dst, 2n), rslots, xavNfxClr(nfx, dst)];
      } else if ((al_truthy(framed) && numberp(be))) {
        const roff = al_wrap((al_wrap((be + off)) + 8n));
        return [xavVkSet(vk, dst, xavFrameLoadKind(roff, -40n, rslots, xavIsGcSlotP(framed, nslots, roff))), rslots, xavNfxPut(
          nfx,
          dst,
          (
            ((roff & 7n) === 0n)
              ? (() => {
                const rt = xavRsGet(rslots, roff);
                return (al_eq(rt, sym("nfx")) || al_eq(rt, sym("nfx-nil")));
              })()
              : null
          )
        )];
      } else if (numberp(be)) {
        return [xavVkSet(vk, dst, 2n), rslots, xavNfxClr(nfx, dst)];
      } else {
        return [xavVkSet(vk, dst, 3n), rslots, xavNfxClr(nfx, dst)];
      }
    }
    default:
    {
      return xavUpdateVkindMem(ins, prevIns, prevVk, prevNfx, rsp, framed, nslots, vk, rslots, r10Alloc, nfx, codeLbls, fpm);
    }
  }
}

/** Continues xav-update-vkind for stores (mov-mr, mov-mi64, partial, lock RMW, float/SIMD) and immediate/register ALU ops. */
// local
/** @param {readonly unknown[]} ins @param {bigint} prevVk @param {bigint} prevNfx @param {bigint} rsp @param {boolean} framed @param {bigint} nslots @param {bigint} vk @param {XaiRslotsMap} rslots @param {boolean} r10Alloc @param {bigint} nfx @param {XaiStrSet} codeLbls @param {XaiFpMap} fpm */
function xavUpdateVkindMem(ins, prevIns, prevVk, prevNfx, rsp, framed, nslots, vk, rslots, r10Alloc, nfx, codeLbls, fpm) {
  const op = head(ins);
  switch (op) {
    case 3n:
    {
      const base = nth(1n, ins);
      const off = nth(2n, ins);
      const src = nth(3n, ins);
      const be = xavFpBaseEa(base, rsp, framed, fpm);
      if ((al_truthy(framed) && numberp(be))) {
        const roff = al_wrap((al_wrap((be + off)) + 8n));
        if ((((roff & 7n) === 0n) && (roff <= -40n))) {
          const sk = xavVkGet(vk, src);
          if (((sk === 2n) || (sk === 0n))) {
            return [vk, xavRsPut(rslots, roff, true), nfx];
          } else if (al_truthy(xavNfxP(nfx, src))) {
            return [vk, xavRsPut(rslots, roff, sym("nfx")), nfx];
          } else {
            return [vk, xavRsDel(rslots, roff), nfx];
          }
        } else {
          return [vk, xavTaintStoreRange(roff, al_wrap((roff + 8n)), rslots), nfx];
        }
      } else {
        return [vk, rslots, nfx];
      }
    }
    case 142n:
    {
      const base = nth(1n, ins);
      const off = nth(2n, ins);
      const imm = nth(3n, ins);
      const be = xavFpBaseEa(base, rsp, framed, fpm);
      if ((al_truthy(framed) && numberp(be))) {
        const roff = al_wrap((al_wrap((be + off)) + 8n));
        if ((((roff & 7n) === 0n) && (roff <= -40n))) {
          return [vk, (al_equal(imm, 7n) ? xavRsPut(rslots, roff, sym("nfx")) : (((imm & 7n) === 0n) ? xavRsDel(rslots, roff) : xavRsPut(rslots, roff, true))), nfx];
        } else {
          return [vk, xavTaintStoreRange(roff, al_wrap((roff + 8n)), rslots), nfx];
        }
      } else {
        return [vk, rslots, nfx];
      }
    }
    case 39n:
    case 136n:
    {
      const base = nth(1n, ins);
      const off = nth(2n, ins);
      const width = ((op === 136n) ? 4n : 1n);
      const be = xavFpBaseEa(base, rsp, framed, fpm);
      if ((al_truthy(framed) && numberp(be))) {
        const roff = al_wrap((al_wrap((be + off)) + 8n));
        return [vk, xavTaintStoreRange(roff, al_wrap((roff + width)), rslots), nfx];
      } else {
        return [vk, rslots, nfx];
      }
    }
    case 72n:
    case 73n:
    case 74n:
    {
      const base = nth(1n, ins);
      const off = nth(2n, ins);
      const d = ((op === 74n) ? 0n : nth(3n, ins));
      const be = xavFpBaseEa(base, rsp, framed, fpm);
      const fp = (al_truthy(framed) ? numberp(be) : null);
      const roff = (al_truthy(fp) ? al_wrap((al_wrap((be + off)) + 8n)) : 0n);
      const lk = (al_eq(be, sym("raw")) ? 2n : (al_truthy(fp) ? xavFrameLoadKind(roff, -40n, rslots, xavIsGcSlotP(framed, nslots, roff)) : (numberp(be) ? 2n : 3n)));
      const dk = ((op === 74n) ? xavVkJoin1(lk, xavVkGet(vk, 0n)) : lk);
      const ln = (
        al_truthy(fp)
          ? (
            ((roff & 7n) === 0n)
              ? (() => {
                const rt = xavRsGet(rslots, roff);
                return (al_eq(rt, sym("nfx")) || al_eq(rt, sym("nfx-nil")));
              })()
              : null
          )
          : null
      );
      const dnfx = ((op === 74n) ? (al_truthy(ln) ? ln : xavNfxP(nfx, 0n)) : ln);
      const nrslots = (al_truthy(fp) ? xavTaintStoreRange(roff, al_wrap((roff + 8n)), rslots) : rslots);
      return [xavVkSet(vk, d, dk), nrslots, xavNfxPut(nfx, d, dnfx)];
    }
    case 96n:
    case 98n:
    case 107n:
    case 115n:
    case 122n:
    case 128n:
    case 151n:
    {
      const base = nth(1n, ins);
      const off = nth(2n, ins);
      const width = (() => {
        switch (op) {
          case 115n:
          {
            return 4n;
          }
          case 96n:
          {
            return 8n;
          }
          case 98n:
          case 151n:
          {
            return 16n;
          }
          default:
          {
            return 32n;
          }
        }
      })();
      const be = xavFpBaseEa(base, rsp, framed, fpm);
      if ((al_truthy(framed) && numberp(be))) {
        const roff = al_wrap((al_wrap((be + off)) + 8n));
        return [vk, xavTaintStoreRange(roff, al_wrap((roff + width)), rslots), nfx];
      } else {
        return [vk, rslots, nfx];
      }
    }
    case 11n:
    case 12n:
    case 32n:
    case 33n:
    {
      const dst = nth(1n, ins);
      const imm = nth(2n, ins);
      const cur = xavVkGet(vk, dst);
      const dnfx = xavNfxP(nfx, dst);
      const isStaticTag = (
        (op === 11n)
          ? (
            (!(prevIns === null))
              ? (
                (head(prevIns) === 15n)
                  ? ((nth(1n, prevIns) === dst) ? xavStaticDataTagP(nth(2n, prevIns), imm, codeLbls) : null)
                  : null
              )
              : null
          )
          : null
      );
      const isAllocTag = (
        (op === 11n)
          ? (
            (dst === 10n)
              ? (al_truthy(r10Alloc) ? (al_bool((imm >= 1n)) && al_bool((imm <= 6n))) : null)
              : null
          )
          : null
      );
      const k = ((al_truthy(isStaticTag) || al_truthy(isAllocTag)) ? 1n : ((cur === 2n) ? 2n : ((!((imm & 7n) === 0n)) ? 2n : ((al_truthy(dnfx) && (!(al_equal(imm, 0n)))) ? 2n : cur))));
      const nnfx = ((al_truthy(isStaticTag) || al_truthy(isAllocTag)) ? xavNfxSet(nfx, dst) : ((al_truthy(dnfx) && al_equal(imm, 0n) && (!(k === 2n))) ? nfx : xavNfxClr(nfx, dst)));
      return [xavVkSet(vk, dst, k), rslots, nnfx];
    }
    case 31n:
    {
      const dst = nth(1n, ins);
      const imm = nth(2n, ins);
      const k = (((imm & 7n) === 0n) ? 1n : 2n);
      return [xavVkSet(vk, dst, k), rslots, xavNfxClr(nfx, dst)];
    }
    case 24n:
    case 27n:
    {
      const d = nth(1n, ins);
      const s = nth(2n, ins);
      if ((d === s)) {
        return [xavVkSet(vk, d, 1n), rslots, xavNfxClr(nfx, d)];
      } else {
        const dk = xavVkGet(vk, d);
        const sk = xavVkGet(vk, s);
        return [xavVkSet(vk, d, (((dk === 2n) || (sk === 2n) || al_truthy(xavNfxP(nfx, d)) || al_truthy(xavNfxP(nfx, s))) ? 2n : (((dk === 1n) && (sk === 1n)) ? 1n : 3n))), rslots, xavNfxClr(nfx, d)];
      }
    }
    case 163n:
    {
      const d = nth(1n, ins);
      return [xavVkSet(vk, d, ((d === nth(2n, ins)) ? 1n : 2n)), rslots, xavNfxClr(nfx, d)];
    }
    case 23n:
    case 25n:
    case 26n:
    {
      const d = nth(1n, ins);
      const s = nth(2n, ins);
      const dk = xavVkGet(vk, d);
      const sk = xavVkGet(vk, s);
      return [xavVkSet(vk, d, (((dk === 2n) || (sk === 2n) || al_truthy(xavNfxP(nfx, d)) || al_truthy(xavNfxP(nfx, s))) ? 2n : (((dk === 1n) && (sk === 1n)) ? 1n : 3n))), rslots, xavNfxClr(nfx, d)];
    }
    case 29n:
    case 30n:
    {
      const d = nth(1n, ins);
      return [xavVkSet(vk, d, 2n), rslots, xavNfxClr(nfx, d)];
    }
    default:
    {
      return xavUpdateVkindAlu(ins, prevIns, prevVk, prevNfx, rsp, framed, nslots, vk, rslots, r10Alloc, nfx, codeLbls, fpm);
    }
  }
}

/** Finishes xav-update-vkind for imul-rr, neg/not, SIB lea, pop, gs: loads, cmov, mul and cpuid/xgetbv; others keep state. */
// local
/** @param {readonly unknown[]} ins @param {bigint} prevVk @param {bigint} prevNfx @param {bigint} rsp @param {boolean} framed @param {bigint} nslots @param {bigint} vk @param {XaiRslotsMap} rslots @param {boolean} r10Alloc @param {bigint} nfx @param {XaiStrSet} codeLbls @param {XaiFpMap} fpm */
function xavUpdateVkindAlu(ins, prevIns, prevVk, prevNfx, rsp, framed, nslots, vk, rslots, r10Alloc, nfx, codeLbls, fpm) {
  const op = head(ins);
  switch (op) {
    case 37n:
    {
      const d = nth(1n, ins);
      const s = nth(2n, ins);
      const dk = xavVkGet(vk, d);
      const sk = xavVkGet(vk, s);
      const isFxMul = (
        (!(prevIns === null))
          ? (
            (head(prevIns) === 36n)
              ? (
                (nth(2n, prevIns) === 3n)
                  ? al_or(
                    (
                      (nth(1n, prevIns) === d)
                        ? (() => {
                          const pk = xavVkGet(prevVk, d);
                          return (
                            (al_bool((pk === 1n)) || al_bool((pk === 3n))) &&
                            (
                              al_bool((!(al_truthy(xavNfxP(prevNfx, d))))) &&
                              ((al_bool((sk === 1n)) || al_bool((sk === 3n))) && al_bool((!(al_truthy(xavNfxP(nfx, s))))))
                            )
                          );
                        })()
                        : null
                    ),
                    () => (
                      (nth(1n, prevIns) === s)
                        ? (() => {
                          const pk = xavVkGet(prevVk, s);
                          return (
                            (al_bool((pk === 1n)) || al_bool((pk === 3n))) &&
                            (
                              al_bool((!(al_truthy(xavNfxP(prevNfx, s))))) &&
                              ((al_bool((dk === 1n)) || al_bool((dk === 3n))) && al_bool((!(al_truthy(xavNfxP(nfx, d))))))
                            )
                          );
                        })()
                        : null
                    )
                  )
                  : null
              )
              : null
          )
          : null
      );
      return [xavVkSet(vk, d, (al_truthy(isFxMul) ? 1n : (al_truthy(xavImmMovP(prevIns, s, d)) ? xavImulImmKind(nth(2n, prevIns)) : (al_truthy(xavImmMovP(prevIns, d, s)) ? xavImulImmKind(nth(2n, prevIns)) : (((dk === 2n) || (sk === 2n) || al_truthy(xavNfxP(nfx, d)) || al_truthy(xavNfxP(nfx, s))) ? 2n : (((dk === 1n) && (sk === 1n)) ? 1n : 3n)))))), rslots, xavNfxClr(nfx, d)];
    }
    case 57n:
    case 61n:
    {
      const d = nth(1n, ins);
      const dk = xavVkGet(vk, d);
      const k = (((dk === 2n) || al_truthy(xavNfxP(nfx, d))) ? 2n : ((dk === 1n) ? 1n : 3n));
      return [xavVkSet(vk, d, k), rslots, xavNfxClr(nfx, d)];
    }
    case 62n:
    {
      const d = nth(1n, ins);
      return [xavVkSet(vk, d, 2n), rslots, xavNfxClr(nfx, d)];
    }
    case 44n:
    case 187n:
    {
      const d = nth(1n, ins);
      const be = xavFpBaseEa(nth(2n, ins), rsp, framed, fpm);
      return [xavVkSet(vk, d, ((!(be === null)) ? 2n : 3n)), rslots, xavNfxClr(nfx, d)];
    }
    case 19n:
    {
      const d = nth(1n, ins);
      return [xavVkSet(vk, d, (((d === 5n) || (!al_truthy(framed))) ? 2n : 3n)), rslots, xavNfxClr(nfx, d)];
    }
    case 70n:
    {
      const dst = nth(1n, ins);
      const off = nth(2n, ins);
      return [xavVkSet(vk, dst, ((!al_truthy(xavTcValueOffP(off))) ? 2n : (((off >= 232n) && (off <= 256n)) ? 1n : 3n))), rslots, xavNfxClr(nfx, dst)];
    }
    case 76n:
    {
      const d = nth(2n, ins);
      const s = nth(3n, ins);
      return [xavVkSet(vk, d, xavVkJoin1(xavVkGet(vk, d), xavVkGet(vk, s))), rslots, xavNfxPut(nfx, d, al_or(xavNfxP(nfx, d), () => xavNfxP(nfx, s)))];
    }
    case 54n:
    case 55n:
    {
      return [xavVkSet(xavVkSet(xavVkSet(vk, 1n, 2n), 6n, 2n), 7n, 2n), rslots, xavNfxClr(xavNfxClr(xavNfxClr(nfx, 1n), 6n), 7n)];
    }
    case 243n:
    case 244n:
    {
      return [xavVkSet(xavVkSet(vk, 1n, 2n), 7n, 2n), rslots, xavNfxClr(xavNfxClr(nfx, 1n), 7n)];
    }
    case 63n:
    case 64n:
    {
      const r = nth(1n, ins);
      const k = (
        ((xavVkGet(vk, 0n) === 2n) ||
          (xavVkGet(vk, r) === 2n) ||
          al_truthy(xavNfxP(nfx, 0n)) ||
          al_truthy(xavNfxP(nfx, r)))
          ? 2n
          : 3n
      );
      return [xavVkSet(xavVkSet(vk, 0n, k), 2n, 2n), rslots, xavNfxClr(xavNfxClr(nfx, 0n), 2n)];
    }
    case 104n:
    {
      return [xavVkSet(xavVkSet(vk, 0n, 2n), 2n, 2n), rslots, xavNfxClr(xavNfxClr(nfx, 0n), 2n)];
    }
    case 103n:
    {
      return [xavVkSet(xavVkSet(xavVkSet(xavVkSet(vk, 0n, 2n), 1n, 2n), 2n, 2n), 3n, 2n), rslots, (nfx & (15n ^ -1n))];
    }
    default:
    {
      return [vk, rslots, nfx];
    }
  }
}

/**
 * True when the previous instruction loaded the integer constant multiplier into register r (`mov r, imm`) and the
 * other imul operand is a different register, so `imul` multiplies by a known immediate like imul-rri (77).
 */
/** @param {bigint} r @param {bigint} other @returns {boolean} */
function xavImmMovP(prevIns, r, other) {
  return (
    al_bool((!(prevIns === null))) &&
    (
      al_bool((head(prevIns) === 4n)) &&
      (al_bool((nth(1n, prevIns) === r)) && (al_bool((!(r === other))) && numberp(nth(2n, prevIns))))
    )
  );
}

/**
 * Value kind of an integer-constant product (`mov r, imm; imul`): imm % 8 == 0 always produces low 3 bits == 0
 * (valid tagged fixnum; `mod` handles 64-bit BigInts without crashing). An odd immediate can forge tags on any
 * non-fixnum operand (including tagged heap pointers and 'any' values), so it stays raw (2) unless AIR MIR's
 * `aux.fx` already proved the other operand is a fixnum.
 */
/** @returns {bigint} */
function xavImulImmKind(imm) {
  if (al_equal(al_mod(imm, 8n), 0n)) {
    return 1n;
  } else {
    return 2n;
  }
}

/** Return a conservative 16-bit superset of all GPRs written by `ins`, failing closed (65535) on calls or unknown ops. */
/** @param {readonly unknown[]} ins @returns {bigint} */
function xavGprWriteSuperset(ins) {
  const op = head(ins);
  switch (op) {
    case 9n:
    case 59n:
    {
      return 65535n;
    }
    case 18n:
    case 20n:
    {
      return 16n;
    }
    case 19n:
    {
      return (xavBitm(xavI1(ins)) | 16n);
    }
    case 0n:
    case 3n:
    case 5n:
    case 6n:
    case 7n:
    case 8n:
    case 10n:
    case 13n:
    case 17n:
    case 21n:
    case 22n:
    case 28n:
    case 39n:
    case 41n:
    case 43n:
    case 45n:
    case 188n:
    case 190n:
    case 248n:
    case 46n:
    case 47n:
    case 48n:
    case 49n:
    case 50n:
    case 51n:
    case 191n:
    case 267n:
    case 60n:
    case 71n:
    case 75n:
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
    case 178n:
    case 179n:
    case 180n:
    case 181n:
    case 184n:
    case 185n:
    case 186n:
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
    case 230n:
    case 231n:
    case 232n:
    case 234n:
    case 237n:
    case 239n:
    case 240n:
    case 241n:
    case 242n:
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
    case 259n:
    case 262n:
    case 263n:
    case 264n:
    case 265n:
    case 268n:
    case 269n:
    case 270n:
    {
      return 0n;
    }
    default:
    {
      const [_r, wm, _xr, _xw] = xavAmirRwMasks(ins);
      if ((wm === 0n)) {
        return 65535n;
      } else {
        return wm;
      }
    }
  }
}

/** Assign fresh distinct value IDs to every GPR bit set in `wmask`, returning `(values new-vids new-nid)`. */
/** @param {XaiIntIntMap} vids @param {bigint} wmask @param {bigint} r @param {bigint} nid */
function xavVidKillMask(vids, wmask, r, nid) {
  if (((wmask === 0n) || (r >= 16n))) {
    return [vids, nid];
  } else if (((wmask & 1n) === 0n)) {
    return xavVidKillMask(vids, (wmask >> 1n), al_wrap((r + 1n)), nid);
  } else {
    return xavVidKillMask(mapPut(vids, r, nid), (wmask >> 1n), al_wrap((r + 1n)), al_wrap((nid + 1n)));
  }
}

/** Forward-simulate intra-block register copy equivalence over `[idx, limit)` where equal IDs guarantee bit-identical 64-bit GPR contents. */
/** @param {XaiInstVec} imap @param {bigint} idx @param {bigint} limit @param {XaiIntIntMap} vids @param {bigint} nid @returns {XaiIntIntMap} */
function xavVidSimLoop(imap, idx, limit, vids, nid) {
  if ((idx >= limit)) {
    return vids;
  } else {
    const ins = al_at(imap, idx);
    const op = head(ins);
    if ((op === 1n)) {
      const d = xavI1(ins);
      const s = xavI2(ins);
      return xavVidSimLoop(imap, al_wrap((idx + 1n)), limit, ((d === s) ? vids : mapPut(vids, d, al_map_get_or(vids, s, s))), nid);
    } else if ((al_len(vids) === 0n)) {
      return xavVidSimLoop(imap, al_wrap((idx + 1n)), limit, vids, nid);
    } else {
      const wm = xavGprWriteSuperset(ins);
      if ((wm === 0n)) {
        return xavVidSimLoop(imap, al_wrap((idx + 1n)), limit, vids, nid);
      } else if ((wm === 65535n)) {
        return xavVidSimLoop(imap, al_wrap((idx + 1n)), limit, new Map(), 16n);
      } else {
        const [v2, nid2] = xavVidKillMask(vids, wm, 0n, nid);
        return xavVidSimLoop(imap, al_wrap((idx + 1n)), limit, v2, nid2);
      }
    }
  }
}

/** Collect the 16-bit mask of all GPRs whose simulated value ID equals `v1` or `v2`. */
/** @param {XaiIntIntMap} vids @param {bigint} v1 @param {bigint} v2 @param {bigint} r @param {bigint} acc @returns {bigint} */
function xavVidMatchMaskLoop(vids, v1, v2, r, acc) {
  if ((r >= 16n)) {
    return acc;
  } else {
    const vr = al_map_get_or(vids, r, r);
    return xavVidMatchMaskLoop(vids, v1, v2, al_wrap((r + 1n)), (((vr === v1) || (vr === v2)) ? (acc | xavBit(r)) : acc));
  }
}

/**
 * Copy-equivalence partitions: a list of 16 class representatives (the lowest-numbered GPR holding the same 64-bit
 * value), so `(0 1 ... 15)` means no two registers are known equal.
 */
/** @returns {readonly unknown[]} */
function xavEqIdentity() {
  return [0n, 1n, 2n, 3n, 4n, 5n, 6n, 7n, 8n, 9n, 10n, 11n, 12n, 13n, 14n, 15n];
}

/** Seed vid map for a partition (each register mapped to its representative, singletons left implicit); nil is identity. */
/** @param {bigint} r @param {XaiIntIntMap} m @returns {XaiIntIntMap} */
function xavEqToVids(eq0, r, m) {
  if ((!pairp(eq0))) {
    return m;
  } else if ((head(eq0) === r)) {
    return xavEqToVids(tail(eq0), al_wrap((r + 1n)), m);
  } else {
    return xavEqToVids(tail(eq0), al_wrap((r + 1n)), mapPut(m, r, head(eq0)));
  }
}

/**
 * Canonical partition of a simulated vid map: each register maps to the lowest register sharing its vid (`first`
 * remembers the first register seen per vid), in one pass.
 */
/** @param {XaiIntIntMap} vids @param {bigint} r @param {XaiIntIntMap} first @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavEqCanon(vids, r, first, acc) {
  if ((r >= 16n)) {
    return reverse(acc);
  } else {
    const id = al_map_get_or(vids, r, r);
    const f = (first.get(id) ?? null);
    if ((f === null)) {
      return xavEqCanon(vids, al_wrap((r + 1n)), mapPut(first, id, r), cons(r, acc));
    } else {
      return xavEqCanon(vids, al_wrap((r + 1n)), first, cons(f, acc));
    }
  }
}

/**
 * One-pass meet of two partitions keyed by the representative pair `16 * a + b`: registers stay equal only when equal
 * in both.
 */
/** @param {readonly unknown[]} a @param {readonly unknown[]} b @param {bigint} r @param {XaiIntIntMap} first @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavEqMeetLoop(a, b, r, first, acc) {
  if (((a === null) || (b === null))) {
    return reverse(acc);
  } else {
    const k = al_wrap((al_wrap((head(a) * 16n)) + head(b)));
    const f = (first.get(k) ?? null);
    if ((f === null)) {
      return xavEqMeetLoop(tail(a), tail(b), al_wrap((r + 1n)), mapPut(first, k, r), cons(r, acc));
    } else {
      return xavEqMeetLoop(tail(a), tail(b), al_wrap((r + 1n)), first, cons(f, acc));
    }
  }
}

/** Meet (intersection) of two copy partitions at a CFG join. */
/** @param {readonly unknown[]} a @param {readonly unknown[]} b @returns {readonly unknown[]} */
function xavEqMeet(a, b) {
  if (al_equal(a, b)) {
    return a;
  } else {
    return xavEqMeetLoop(a, b, 0n, new Map(), null);
  }
}

/**
 * Fixnum-test implications: an alist of `(f . enc)` sorted by `f`, where `enc < 16` means `f != 0` proves `w = enc` a
 * fixnum (`setcc/movzx` idiom) and `enc >= 16` means `f == 0` proves `w = enc - 16` a fixnum (`(1 f w) (31 f 7)` idiom).
 */
/** @param {readonly unknown[]} impl @param {bigint} wm @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavImplKill(impl, wm, acc) {
  if ((impl === null)) {
    return reverse(acc);
  } else if (((!((wm & xavBit(head(head(impl)))) === 0n)) ||
    (!((wm & xavBit((tail(head(impl)) & 15n))) === 0n)))) {
    return xavImplKill(tail(impl), wm, acc);
  } else {
    return xavImplKill(tail(impl), wm, cons(head(impl), acc));
  }
}

/** Insert implication `(f . w)` into a sorted alist that holds no entry for `f`. */
/** @param {readonly unknown[]} impl @param {bigint} f @param {bigint} w @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavImplAdd(impl, f, w, acc) {
  if (((impl === null) || (head(head(impl)) > f))) {
    return xavAppendFast(reverse(acc), cons(cons(f, w), impl));
  } else {
    return xavImplAdd(tail(impl), f, w, cons(head(impl), acc));
  }
}

/** Witness register an implication alist records for flag `f`, or -1. */
/** @param {readonly unknown[]} impl @param {bigint} f @returns {bigint} */
function xavImplGet(impl, f) {
  if ((impl === null)) {
    return -1n;
  } else if ((head(head(impl)) === f)) {
    return tail(head(impl));
  } else {
    return xavImplGet(tail(impl), f);
  }
}

/** Meet of sorted implication alists at a CFG join: keep the entries both paths carry. */
/** @param {readonly unknown[]} a @param {readonly unknown[]} b @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavImplMeet(a, b, acc) {
  if (((a === null) || (b === null))) {
    return reverse(acc);
  } else if ((head(head(a)) < head(head(b)))) {
    return xavImplMeet(tail(a), b, acc);
  } else if ((head(head(a)) > head(head(b)))) {
    return xavImplMeet(a, tail(b), acc);
  } else if ((tail(head(a)) === tail(head(b)))) {
    return xavImplMeet(tail(a), tail(b), cons(head(a), acc));
  } else {
    return xavImplMeet(tail(a), tail(b), acc);
  }
}

/**
 * Witness `w` when the `(141 f)` at `idx` completes `(1 t w) (31 t 7) (140 "e" f) (141 f)` inside the block range that
 * starts at `lo` (so f = 1 exactly when `w & 7 == 0`), else -1. `w` must survive the test (w != t, w != f).
 */
/** @param {XaiInstVec} imap @param {bigint} lo @param {bigint} idx @param {bigint} f @returns {bigint} */
function xavImplIdiomW(imap, lo, idx, f) {
  if ((al_wrap((idx - 3n)) < lo)) {
    return -1n;
  } else {
    const i1 = al_at(imap, al_wrap((idx - 1n)));
    const i2 = al_at(imap, al_wrap((idx - 2n)));
    const i3 = al_at(imap, al_wrap((idx - 3n)));
    if (((head(i1) === 140n) &&
      al_equal(nth(1n, i1), "e") &&
      al_equal(nth(2n, i1), f) &&
      (head(i2) === 31n) &&
      al_equal(nth(2n, i2), 7n) &&
      (head(i3) === 1n) &&
      al_equal(nth(1n, i3), nth(1n, i2)) &&
      numberp(nth(2n, i3)) &&
      (!(al_equal(nth(2n, i3), nth(1n, i2)))) &&
      (!(al_equal(nth(2n, i3), f))))) {
      return nth(2n, i3);
    } else {
      return -1n;
    }
  }
}

/**
 * Encoded zero-polarity witness `w + 16` when `(31 f 7)` at `idx` immediately follows `(1 f w)` (`w != f`) inside `[lo, ...)`,
 * meaning `f == (w & 7)` so `f == 0` proves `w` is a fixnum; returns -1 otherwise.
 */
// local
/** @param {XaiInstVec} imap @param {bigint} lo @param {bigint} idx @param {bigint} f @returns {bigint} */
function xavImplTag7W(imap, lo, idx, f) {
  if ((idx <= lo)) {
    return -1n;
  } else {
    const i1 = al_at(imap, al_wrap((idx - 1n)));
    if (((head(i1) === 1n) &&
      al_equal(xavI1(i1), f) &&
      al_truthy(fixnump(xavI2(i1))) &&
      (xavI2(i1) >= 0n) &&
      (xavI2(i1) < 16n) &&
      (!(xavI2(i1) === f)))) {
      return al_wrap((xavI2(i1) + 16n));
    } else {
      return -1n;
    }
  }
}

/** True when x86-64 MIR opcode `op` never writes to stack or heap memory (fail-closed allowlist for must frame-slot equality). */
// local
/** @param {bigint} op @returns {boolean} */
function xavSlotEqPureOpP(op) {
  switch (op) {
    case 0n:
    case 1n:
    case 2n:
    case 4n:
    case 5n:
    case 6n:
    case 7n:
    case 8n:
    case 10n:
    case 11n:
    case 12n:
    case 13n:
    case 14n:
    case 15n:
    case 16n:
    case 21n:
    case 22n:
    case 23n:
    case 24n:
    case 25n:
    case 26n:
    case 27n:
    case 28n:
    case 263n:
    case 266n:
    case 29n:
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
    case 50n:
    case 51n:
    case 52n:
    case 56n:
    case 57n:
    case 58n:
    case 60n:
    case 61n:
    case 62n:
    case 63n:
    case 64n:
    case 65n:
    case 66n:
    case 67n:
    case 68n:
    case 69n:
    case 70n:
    case 71n:
    case 75n:
    case 76n:
    case 77n:
    case 78n:
    case 79n:
    case 80n:
    case 81n:
    case 82n:
    case 83n:
    case 84n:
    case 85n:
    case 86n:
    case 87n:
    case 88n:
    case 89n:
    case 90n:
    case 91n:
    case 92n:
    case 93n:
    case 94n:
    case 95n:
    case 97n:
    case 99n:
    case 100n:
    case 101n:
    case 102n:
    case 114n:
    case 116n:
    case 117n:
    case 118n:
    case 119n:
    case 120n:
    case 135n:
    case 139n:
    case 140n:
    case 141n:
    case 143n:
    case 145n:
    case 148n:
    case 150n:
    case 152n:
    case 153n:
    case 154n:
    case 155n:
    case 156n:
    case 157n:
    case 163n:
    case 168n:
    case 169n:
    case 170n:
    case 179n:
    case 180n:
    case 181n:
    case 183n:
    case 184n:
    case 185n:
    case 186n:
    case 187n:
    case 189n:
    case 191n:
    case 267n:
    case 192n:
    case 193n:
    case 195n:
    case 196n:
    case 197n:
    case 199n:
    case 200n:
    case 201n:
    case 202n:
    case 203n:
    case 204n:
    case 205n:
    case 206n:
    case 210n:
    case 212n:
    case 213n:
    case 214n:
    case 215n:
    case 216n:
    case 225n:
    case 226n:
    case 238n:
    case 239n:
    case 240n:
    case 241n:
    case 242n:
    case 245n:
    case 246n:
    case 247n:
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
    case 259n:
    case 260n:
    case 261n:
    case 262n:
    case 264n:
    case 265n:
    case 268n:
    case 269n:
    case 270n:
    case 271n:
    case 272n:
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** Clear GPR bitmask `wm` from every tracked rbp-slot equality in `slots`, resetting to empty if rbp (bit 5) is written. */
// local
/** @param {XaiIntIntMap} slots @param {bigint} wm @returns {XaiIntIntMap} */
function xavSlotEqKillMask(slots, wm) {
  if ((al_len(slots) === 0n)) {
    return slots;
  } else if ((!((wm & 32n) === 0n))) {
    return new Map();
  } else {
    const keep = ((wm ^ 65535n) & 65535n);
    return al_map_fold(((acc, k, rm) => {
      const nrm = (rm & keep);
      if ((nrm === rm)) {
        return acc;
      } else if ((nrm === 0n)) {
        return mapDel(acc, k);
      } else {
        return mapPut(acc, k, nrm);
      }
    }), slots, slots);
  }
}

/** Update tracked rbp-slot equalities across `mov d, s` (resetting if `d` is rbp). */
// local
/** @param {XaiIntIntMap} slots @param {bigint} d @param {bigint} s @returns {XaiIntIntMap} */
function xavSlotEqCopy(slots, d, s) {
  if ((d === 5n)) {
    return new Map();
  } else if (((d === s) || (al_len(slots) === 0n))) {
    return slots;
  } else {
    const db = xavBitm(d);
    const sb = xavBitm(s);
    const ndb = ((xavBitm(d) ^ 65535n) & 65535n);
    return al_map_fold(((acc, k, rm) => {
      const nrm = ((!((rm & sb) === 0n)) ? (rm | db) : (rm & ndb));
      if ((nrm === rm)) {
        return acc;
      } else if ((nrm === 0n)) {
        return mapDel(acc, k);
      } else {
        return mapPut(acc, k, nrm);
      }
    }), slots, slots);
  }
}

/**
 * Advance tracked rbp-slot equalities across one instruction `ins` with pre-step copy `vids` (fail-closed on any store
 * other than an exact aligned `[rbp+disp]` qword store or any non-pure opcode).
 */
// local
/** @param {readonly unknown[]} ins @param {XaiIntIntMap} vids @param {XaiIntIntMap} slots @returns {XaiIntIntMap} */
function xavSlotEqStep(ins, vids, slots) {
  const op = head(ins);
  if ((op === 1n)) {
    return xavSlotEqCopy(slots, xavI1(ins), xavI2(ins));
  } else if ((op === 3n)) {
    const b = xavI1(ins);
    const disp = xavI2(ins);
    const r = xavI3(ins);
    if ((al_equal(b, 5n) &&
      numberp(disp) &&
      (disp <= -16n) &&
      ((disp & 7n) === 0n) &&
      al_truthy(fixnump(r)) &&
      (r >= 0n) &&
      (r < 16n) &&
      (!(r === 4n)) &&
      (!(r === 5n)))) {
      const vr = al_map_get_or(vids, r, r);
      const rm = (xavVidMatchMaskLoop(vids, vr, vr, 0n, 0n) & 65487n);
      if ((rm === 0n)) {
        return mapDel(slots, disp);
      } else {
        return mapPut(slots, disp, rm);
      }
    } else {
      return new Map();
    }
  } else if ((op === 2n)) {
    const d = xavI1(ins);
    const b = xavI2(ins);
    const disp = xavI3(ins);
    if (al_equal(d, 5n)) {
      return new Map();
    } else {
      const s1 = xavSlotEqKillMask(slots, xavBitm(d));
      if ((al_equal(b, 5n) &&
        numberp(disp) &&
        (disp <= -16n) &&
        ((disp & 7n) === 0n) &&
        al_truthy(fixnump(d)) &&
        (d >= 0n) &&
        (d < 16n) &&
        (!(d === 4n)))) {
        return mapPut(s1, disp, (al_map_get_or(s1, disp, 0n) | xavBitm(d)));
      } else {
        return s1;
      }
    }
  } else if ((op === 142n)) {
    const b = xavI1(ins);
    const disp = xavI2(ins);
    if ((al_equal(b, 5n) && numberp(disp) && (disp <= -16n) && ((disp & 7n) === 0n))) {
      return mapDel(slots, disp);
    } else if ((al_equal(b, 5n) && al_equal(disp, -8n))) {
      return slots;
    } else {
      return new Map();
    }
  } else if (al_truthy(xavSlotEqPureOpP(op))) {
    const wm = xavGprWriteSuperset(ins);
    if ((wm === 0n)) {
      return slots;
    } else if ((wm === 65535n)) {
      return new Map();
    } else {
      return xavSlotEqKillMask(slots, wm);
    }
  } else {
    return new Map();
  }
}

/** Meet (intersection) of two rbp-slot equality maps at a CFG join. */
// local
/** @param {XaiIntIntMap} a @param {XaiIntIntMap} b @returns {XaiIntIntMap} */
function xavSlotEqMeet(a, b) {
  if (((al_len(a) === 0n) || (al_len(b) === 0n))) {
    return new Map();
  } else if (al_eq(a, b)) {
    return a;
  } else {
    return al_map_fold(((acc, k, rm) => {
      const nrm = (rm & al_map_get_or(b, k, 0n));
      if ((nrm === 0n)) {
        return acc;
      } else {
        return mapPut(acc, k, nrm);
      }
    }), new Map(), a);
  }
}

/** Collect rbp slot offsets in `slots` whose equal-GPR bitmask intersects `mask`. */
/** @param {XaiIntIntMap} slots @param {bigint} mask @returns {XaiIntList} */
function xavSlotEqMatchList(slots, mask) {
  if (((mask === 0n) || (al_len(slots) === 0n))) {
    return null;
  } else {
    return al_map_fold(((acc, k, rm) => {
      if (((rm & mask) === 0n)) {
        return acc;
      } else {
        return cons(k, acc);
      }
    }), null, slots);
  }
}

/**
 * Forward-simulate copy vids, implications, and rbp-slot equalities together over `[idx, limit)` of the block range
 * starting at `lo` (copies as in xav-vid-sim-loop; every write, by the fail-closed xav-gpr-write-superset, kills the
 * implications it touches before a completed fixnum test adds one), returning `(values vids impl slots)`.
 */
/** @param {XaiInstVec} imap @param {bigint} lo @param {bigint} idx @param {bigint} limit @param {XaiIntIntMap} vids @param {bigint} nid @param {readonly unknown[]} impl @param {XaiIntIntMap} slots */
function xavEqiSimLoop(imap, lo, idx, limit, vids, nid, impl, slots) {
  if ((idx >= limit)) {
    return [vids, impl, slots];
  } else {
    const ins = al_at(imap, idx);
    const op = head(ins);
    const slots2 = xavSlotEqStep(ins, vids, slots);
    if ((op === 1n)) {
      const d = xavI1(ins);
      const s = xavI2(ins);
      return xavEqiSimLoop(imap, lo, al_wrap((idx + 1n)), limit, ((d === s) ? vids : mapPut(vids, d, al_map_get_or(vids, s, s))), nid, ((impl === null) ? impl : xavImplKill(impl, xavBitm(d), null)), slots2);
    } else if (((al_len(vids) === 0n) &&
      (impl === null) &&
      (!(op === 141n)) &&
      (!((op === 31n) && al_equal(xavI2(ins), 7n))))) {
      return xavEqiSimLoop(imap, lo, al_wrap((idx + 1n)), limit, vids, nid, null, slots2);
    } else {
      const wm = xavGprWriteSuperset(ins);
      if ((wm === 0n)) {
        return xavEqiSimLoop(imap, lo, al_wrap((idx + 1n)), limit, vids, nid, impl, slots2);
      } else if ((wm === 65535n)) {
        return xavEqiSimLoop(imap, lo, al_wrap((idx + 1n)), limit, new Map(), 16n, null, slots2);
      } else {
        const [v2, nid2] = ((al_len(vids) === 0n) ? [vids, nid] : xavVidKillMask(vids, wm, 0n, nid));
        const k = ((impl === null) ? impl : xavImplKill(impl, wm, null));
        const w = (((op === 141n) && numberp(xavI1(ins))) ? xavImplIdiomW(imap, lo, idx, xavI1(ins)) : (((op === 31n) && al_equal(xavI2(ins), 7n) && numberp(xavI1(ins))) ? xavImplTag7W(imap, lo, idx, xavI1(ins)) : -1n));
        return xavEqiSimLoop(imap, lo, al_wrap((idx + 1n)), limit, v2, nid2, ((w < 0n) ? k : xavImplAdd(k, xavI1(ins), w, null)), slots2);
      }
    }
  }
}

/** Forward-simulate `(vids, slots)` over `[s, limit)` from block-entry `(eq0, slots0)` for closure-guard matching. */
/** @param {XaiInstVec} imap @param {bigint} s @param {bigint} limit @param {XaiIntIntMap} slots0 */
function xavSlotEqSim(imap, s, limit, eq0, slots0) {
  const [vids, _impl, slots] = xavEqiSimLoop(imap, s, s, limit, xavEqToVids(eq0, 0n, new Map()), 16n, null, slots0);
  return [vids, slots];
}

/** Entry facts of the must pre-pass: the identity copy partition, no implications, and no rbp-slot equalities. */
/** @returns {readonly unknown[]} */
function xavEqiIdentity() {
  return [xavEqIdentity(), null, new Map()];
}

/** Meet of pre-pass facts `(partition impl slots)` at a CFG join. */
/** @param {readonly unknown[]} a @param {readonly unknown[]} b @returns {readonly unknown[]} */
function xavEqiMeet(a, b) {
  if (al_equal(a, b)) {
    return a;
  } else {
    return [
      xavEqMeet(nth(0n, a), nth(0n, b)),
      xavImplMeet(nth(1n, a), nth(1n, b), null),
      xavSlotEqMeet(nth(2n, a), nth(2n, b))
    ];
  }
}

/** Exit facts of block `[s, e)` entered with pre-pass facts `st`. */
/** @param {XaiInstVec} imap @param {bigint} s @param {bigint} e @param {readonly unknown[]} st @returns {readonly unknown[]} */
function xavEqiTransfer(imap, s, e, st) {
  const [vids, impl, slots] = xavEqiSimLoop(imap, s, s, e, xavEqToVids(nth(0n, st), 0n, new Map()), 16n, nth(1n, st), nth(2n, st));
  return [((al_len(vids) === 0n) ? xavEqIdentity() : xavEqCanon(vids, 0n, new Map(), null)), impl, slots];
}

/**
 * Edge on which the flag tested by a block-ending `(28 f f) (5|6 cc tgt)` proves a witness register a fixnum according
 * to `impl0` (nonzero polarity `enc < 16` or zero polarity `enc >= 16`); returns `(values blk mask)` or `(values -1 0)`.
 */
/** @param {XaiInstVec} imap @param {bigint} s @param {bigint} e @param {XaiStrIntMap} l2b @param {bigint} fallBlk */
function xavImplGuardEdge(imap, s, e, l2b, fallBlk, impl0) {
  const i0 = al_wrap((e - 1n));
  if (((!pairp(impl0)) || (al_wrap((i0 - 1n)) < s))) {
    return [-1n, 0n];
  } else {
    const ins0 = al_at(imap, i0);
    const ins1 = al_at(imap, al_wrap((i0 - 1n)));
    if ((!(((head(ins0) === 5n) || (head(ins0) === 6n)) &&
      (head(ins1) === 28n) &&
      numberp(nth(1n, ins1)) &&
      al_equal(nth(1n, ins1), nth(2n, ins1))))) {
      return [-1n, 0n];
    } else {
      const cc = nth(1n, ins0);
      if ((!(al_equal(cc, "e") || al_equal(cc, "ne")))) {
        return [-1n, 0n];
      } else {
        const [_vids, impl, _slots] = xavEqiSimLoop(imap, s, s, al_wrap((i0 - 1n)), new Map(), 16n, impl0, new Map());
        const w = xavImplGet(impl, nth(1n, ins1));
        if ((w < 0n)) {
          return [-1n, 0n];
        } else {
          const tgt = nth(2n, ins0);
          const tk = xavLblKey(tgt);
          const zpol = al_bool((w >= 16n));
          const onTgt = (al_truthy(zpol) ? al_equal(cc, "e") : al_equal(cc, "ne"));
          const blk = (al_truthy(onTgt) ? ((l2b.has(tk) && (!((l2b.get(tk) ?? null) === fallBlk))) ? (l2b.get(tk) ?? null) : -1n) : ((al_truthy(xavTrapLabelP(tgt)) || (l2b.has(tk) && (!((l2b.get(tk) ?? null) === fallBlk)))) ? fallBlk : -1n));
          if ((blk < 0n)) {
            return [-1n, 0n];
          } else {
            return [blk, xavBit((w & 15n))];
          }
        }
      }
    }
  }
}

/**
 * Blocks entered through lea-rip-taken local labels (catch handlers and any other address-taken target): their
 * entry facts stay identity because such edges carry no register copies or tests the pre-pass can see.
 */
/** @param {XaiInstVec} imap @param {bigint} i @param {bigint} n @param {XaiStrIntMap} l2b @param {XaiIntSet} acc @returns {XaiIntSet} */
function xavEqAddrBlks(imap, i, n, l2b, acc) {
  if ((i >= n)) {
    return acc;
  } else {
    const ins = al_at(imap, i);
    return xavEqAddrBlks(imap, al_wrap((i + 1n)), n, l2b, (
      ((head(ins) === 15n) && l2b.has(xavLblKey(nth(2n, ins))))
        ? mapPut(acc, (l2b.get(xavLblKey(nth(2n, ins))) ?? null), true)
        : acc
    ));
  }
}

/**
 * True when the function holds a fixnum tag test (`(13 r 7)` or `(31 r 7)`), the only shapes whose guard edges read
 * the pre-pass facts; other functions skip the pre-pass.
 */
/** @param {XaiInstVec} imap @param {bigint} i @param {bigint} n @returns {boolean} */
function xavEqHasFxTestP(imap, i, n) {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_at(imap, i);
    if ((((head(ins) === 13n) || (head(ins) === 31n)) && al_equal(nth(2n, ins), 7n))) {
      return true;
    } else {
      return xavEqHasFxTestP(imap, al_wrap((i + 1n)), n);
    }
  }
}

/** Propagate block exit facts `out` to successors, meeting at joins and pinning address-taken blocks to identity. */
/** @param {XaiIntList} succs @param {readonly unknown[]} out @param {XaiIntSet} addr @param {ReadonlyMap<unknown, unknown>} inM @param {XaiIntList} wl */
function xavEqProp(succs, out, addr, inM, wl) {
  if ((succs === null)) {
    return [inM, wl];
  } else {
    const sb = head(succs);
    const old = (inM.get(sb) ?? null);
    const new_ = (addr.has(sb) ? xavEqiIdentity() : ((old === null) ? out : xavEqiMeet(old, out)));
    if (al_equal(new_, old)) {
      return xavEqProp(tail(succs), out, addr, inM, wl);
    } else {
      return xavEqProp(tail(succs), out, addr, mapPut(inM, sb, new_), cons(sb, wl));
    }
  }
}

/** Worklist for the must pre-pass; on a step-budget overrun it returns an empty map (every block identity). */
/** @param {XaiIntList} wl @param {bigint} nb @param {XaiBlkVec} bmap @param {XaiInstVec} imap @param {readonly unknown[]} llist @param {XaiStrIntMap} l2b @param {string} fnName @param {boolean} hasJtblMeta @param {XaiJtblMap} jtblMap @param {XaiIntSet} addr @param {ReadonlyMap<unknown, unknown>} inM @param {bigint} steps */
function xavEqWl(wl, nb, bmap, imap, llist, l2b, fnName, hasJtblMeta, jtblMap, addr, inM, steps) {
  if ((wl === null)) {
    return inM;
  } else if ((steps <= 0n)) {
    return new Map();
  } else {
    const b = head(wl);
    const br = al_at(bmap, b);
    const out = xavEqiTransfer(imap, head(br), tail(br), (inM.get(b) ?? null));
    const [succs, _isJtbl, err, _disp] = xavAmirBlockSuccs(b, nb, bmap, imap, llist, l2b, fnName, hasJtblMeta, jtblMap);
    if ((!(err === null))) {
      return xavEqWl(tail(wl), nb, bmap, imap, llist, l2b, fnName, hasJtblMeta, jtblMap, addr, inM, al_wrap((steps - 1n)));
    } else {
      const [in2, wl2] = xavEqProp(succs, out, addr, inM, tail(wl));
      return xavEqWl(wl2, nb, bmap, imap, llist, l2b, fnName, hasJtblMeta, jtblMap, addr, in2, al_wrap((steps - 1n)));
    }
  }
}

/** Seed the pre-pass with identity facts at every block in `bs` (the address-taken roots). */
/** @param {XaiIntList} bs @param {ReadonlyMap<unknown, unknown>} inM @returns {ReadonlyMap<unknown, unknown>} */
function xavEqSeedRoots(bs, inM) {
  if ((bs === null)) {
    return inM;
  } else {
    return xavEqSeedRoots(tail(bs), mapPut(inM, head(bs), xavEqiIdentity()));
  }
}

/**
 * Must pre-pass for one MIR function: block -> `(partition . implications)`, the GPRs proven bit-identical and the
 * fixnum-test flags valid on every path into the block (meet = intersection). The entry and every address-taken block
 * (catch handlers, entered by unwinding rather than by a CFG edge) are roots with identity facts, so a handler's
 * successors meet the handler path too. Only fixnum-guard edges consume the result.
 */
/** @param {bigint} n @param {bigint} nb @param {XaiBlkVec} bmap @param {XaiInstVec} imap @param {readonly unknown[]} llist @param {XaiStrIntMap} l2b @param {string} fnName @param {boolean} hasJtblMeta @param {XaiJtblMap} jtblMap @returns {ReadonlyMap<unknown, unknown>} */
function xavAmirCopyEq(n, nb, bmap, imap, llist, l2b, fnName, hasJtblMeta, jtblMap) {
  if ((!(al_truthy(xavEqHasFxTestP(imap, 0n, n))))) {
    return new Map();
  } else {
    const addr = xavEqAddrBlks(imap, 0n, n, l2b, new Map());
    const roots = mapKeys(addr);
    return xavEqWl(cons(0n, roots), nb, bmap, imap, llist, l2b, fnName, hasJtblMeta, jtblMap, addr, xavEqSeedRoots(roots, mapPut(new Map(), 0n, xavEqiIdentity())), al_wrap((1000n + al_wrap((64n * nb)))));
  }
}

/**
 * Pure non-store GPR load/move opcodes whose destination `(nth 1 ins)` is their only write (safe to skip when
 * scanning backward from `(13 tr 7)` to a matching frame-slot load/spill of `tr` in the same basic block).
 */
// local
/** @param {readonly unknown[]} ins @param {bigint} tr @returns {boolean} */
function xavFxSlotSkipP(ins, tr) {
  switch (head(ins)) {
    case 1n:
    case 2n:
    case 4n:
    case 14n:
    case 15n:
    case 16n:
    case 38n:
    case 40n:
    case 42n:
    case 44n:
    case 56n:
    case 120n:
    case 135n:
    case 143n:
    case 148n:
    case 163n:
    case 187n:
    case 245n:
    case 246n:
    case 247n:
    case 261n:
    {
      const d = nth(1n, ins);
      return (numberp(d) && (al_bool((!(d === tr))) && al_bool((!(d === 5n)))));
    }
    default:
    {
      return null;
    }
  }
}

/** True when integer `x` appears in integer list `xs`. */
// local
/** @param {bigint} x @param {XaiIntList} xs @returns {boolean} */
function xavFxSlotMemq(x, xs) {
  if ((xs === null)) {
    return null;
  } else if ((head(xs) === x)) {
    return true;
  } else {
    return xavFxSlotMemq(x, tail(xs));
  }
}

/**
 * Walk backward in `[s, j]` from `(13 tr 7)` for `(2 tr 5 off)` or `(3 5 off tr)`, skipping only pure non-store
 * instructions that write neither `tr` nor `rbp` and aligned 8-byte rbp stores to other slots (recording every
 * overwritten slot in `killed` so a later store to `off` always blocks refining `off`).
 */
// local
/** @param {XaiInstVec} imap @param {bigint} s @param {bigint} j @param {bigint} tr @param {XaiIntList} killed */
function xavFxGuardSlotScan(imap, s, j, tr, killed) {
  if ((j < s)) {
    return null;
  } else {
    const ins = al_at(imap, j);
    const op = head(ins);
    if (((op === 2n) && (nth(1n, ins) === tr) && (nth(2n, ins) === 5n))) {
      const off = nth(3n, ins);
      if ((numberp(off) &&
        ((off & 7n) === 0n) &&
        (off <= -16n) &&
        (!(al_truthy(xavFxSlotMemq(off, killed)))))) {
        return off;
      } else {
        return null;
      }
    } else if (((op === 3n) && (nth(1n, ins) === 5n))) {
      const off = nth(2n, ins);
      if ((!(numberp(off) && ((off & 7n) === 0n) && (off <= -16n)))) {
        return null;
      } else if (((nth(3n, ins) === tr) && (!(al_truthy(xavFxSlotMemq(off, killed)))))) {
        return off;
      } else {
        return xavFxGuardSlotScan(imap, s, al_wrap((j - 1n)), tr, cons(off, killed));
      }
    } else if (((op === 142n) && (nth(1n, ins) === 5n))) {
      const off = nth(2n, ins);
      if ((numberp(off) && ((off & 7n) === 0n) && (off <= -16n))) {
        return xavFxGuardSlotScan(imap, s, al_wrap((j - 1n)), tr, cons(off, killed));
      } else {
        return null;
      }
    } else if (((op === 1n) && (nth(1n, ins) === tr) && numberp(nth(2n, ins)) && (!(nth(2n, ins) === 5n)))) {
      return xavFxGuardSlotScan(imap, s, al_wrap((j - 1n)), nth(2n, ins), killed);
    } else if (al_truthy(xavFxSlotSkipP(ins, tr))) {
      return xavFxGuardSlotScan(imap, s, al_wrap((j - 1n)), tr, killed);
    } else {
      return null;
    }
  }
}

/**
 * Step `i0 - 1` back past an optional flag-preserving `(140 cc f) (141 f)` pair or lone `(140 cc f)` (as rewritten
 * by `xor32 + cmp + setcc`) right before the jcc at `i0`, returning `(values k kill-mask)` where `k` is the
 * flag-setting instruction index and `kill-mask` masks out `f`.
 */
/** @param {XaiInstVec} imap @param {bigint} s @param {bigint} i0 @returns {[bigint, bigint]} */
function xavFxGuardPreJcc(imap, s, i0) {
  const k1 = al_wrap((i0 - 1n));
  if (((al_wrap((i0 - 3n)) >= s) &&
    al_truthy((() => {
      const a = al_at(imap, k1);
      const b = al_at(imap, al_wrap((i0 - 2n)));
      return (
        al_bool((head(a) === 141n)) &&
        (
          numberp(nth(1n, a)) &&
          (
            al_bool((nth(1n, a) >= 0n)) &&
            (
              al_bool((nth(1n, a) < 16n)) &&
              (al_bool((head(b) === 140n)) && al_equal(nth(2n, b), nth(1n, a)))
            )
          )
        )
      );
    })()))) {
    return [al_wrap((i0 - 3n)), xavBitm(nth(1n, al_at(imap, k1)))];
  } else if (((al_wrap((i0 - 2n)) >= s) &&
    al_truthy((() => {
      const a = al_at(imap, k1);
      return (
        al_bool((head(a) === 140n)) &&
        (numberp(nth(2n, a)) && (al_bool((nth(2n, a) >= 0n)) && al_bool((nth(2n, a) < 16n))))
      );
    })()))) {
    return [al_wrap((i0 - 2n)), xavBitm(nth(2n, al_at(imap, k1)))];
  } else {
    return [k1, 0n];
  }
}

/**
 * List of 0..2 rbp offsets of frame slots that a fixnum guard tests after reloading or spilling them, `(2 tr 5 off)
 * ... (13 tr 7) [(140 cc f) (141 f)] (5|6 ..)` or `(3 5 off tr) ... (13 tr 7) ...` (and both operands of a fused
 * `(25 tr r2) (13 tr 7)` check, since `(a | b) & 7 == 0` iff `a & 7 == 0` and `b & 7 == 0`) ending block `[s, e)`:
 * on the guard's ZF=1 edge each slot holds a proven fixnum (applied only to slots already holding tagged values).
 */
/** @param {XaiInstVec} imap @param {bigint} s @param {bigint} e @returns {XaiIntList} */
function xavFxGuardSlot(imap, s, e) {
  const i0 = al_wrap((e - 1n));
  if ((al_wrap((i0 - 2n)) < s)) {
    return null;
  } else {
    const [k, killM] = xavFxGuardPreJcc(imap, s, i0);
    if ((k <= s)) {
      return null;
    } else {
      const ins1 = al_at(imap, k);
      const tr = (((head(ins1) === 13n) && (nth(2n, ins1) === 7n)) ? nth(1n, ins1) : -1n);
      if (((tr < 0n) || (tr === 5n) || (!((killM & xavBitm(tr)) === 0n)))) {
        return null;
      } else {
        const prev = al_at(imap, al_wrap((k - 1n)));
        if (((head(prev) === 25n) && (nth(1n, prev) === tr) && (al_wrap((k - 2n)) >= s))) {
          const r2 = nth(2n, prev);
          const s1 = xavFxGuardSlotScan(imap, s, al_wrap((k - 2n)), tr, null);
          const s2 = (
            (numberp(r2) && (!(r2 === 5n)) && (!(r2 === tr)))
              ? xavFxGuardSlotScan(imap, s, al_wrap((k - 2n)), r2, null)
              : null
          );
          if (((!(s1 === null)) && (!(s2 === null)) && (!(s1 === s2)))) {
            return [s1, s2];
          } else if ((!(s1 === null))) {
            return [s1];
          } else if ((!(s2 === null))) {
            return [s2];
          } else {
            return null;
          }
        } else {
          const s1 = xavFxGuardSlotScan(imap, s, al_wrap((k - 1n)), tr, null);
          if ((s1 === null)) {
            return null;
          } else {
            return [s1];
          }
        }
      }
    }
  }
}

/**
 * Scan backward in `[s, j]` from `(28 f f)` / `(10 f 0)` for `(13 tr 7) (140 "e"|"ne" f) (141 f)`, skipping only
 * pure non-`f`-writing ops and aligned 8-byte `[rbp-k]` stores (recording every overwritten slot in `killed`).
 */
// local
/** @param {XaiInstVec} imap @param {bigint} s @param {bigint} j @param {bigint} f @param {XaiIntList} killed @returns {[bigint, bigint, string, XaiIntList]} */
function xavFxFlagSlotFind(imap, s, j, f, killed) {
  if ((al_wrap((j - 2n)) < s)) {
    return [-1n, -1n, "", null];
  } else {
    const ins = al_at(imap, j);
    const op = head(ins);
    if (((op === 141n) && al_equal(nth(1n, ins), f))) {
      const b = al_at(imap, al_wrap((j - 1n)));
      const c = al_at(imap, al_wrap((j - 2n)));
      if (((head(b) === 140n) &&
        al_equal(nth(2n, b), f) &&
        (al_equal(nth(1n, b), "e") || al_equal(nth(1n, b), "ne")) &&
        (head(c) === 13n) &&
        al_equal(nth(2n, c), 7n) &&
        numberp(nth(1n, c)) &&
        (nth(1n, c) >= 0n) &&
        (nth(1n, c) < 16n) &&
        (!(nth(1n, c) === 5n)))) {
        return [al_wrap((j - 2n)), nth(1n, c), nth(1n, b), killed];
      } else {
        return [-1n, -1n, "", null];
      }
    } else if ((((op === 3n) || (op === 142n)) && (nth(1n, ins) === 5n))) {
      const off = nth(2n, ins);
      if ((numberp(off) && ((off & 7n) === 0n) && (off <= -16n))) {
        return xavFxFlagSlotFind(imap, s, al_wrap((j - 1n)), f, cons(off, killed));
      } else {
        return [-1n, -1n, "", null];
      }
    } else if (al_truthy(xavFxSlotSkipP(ins, f))) {
      return xavFxFlagSlotFind(imap, s, al_wrap((j - 1n)), f, killed);
    } else {
      return [-1n, -1n, "", null];
    }
  }
}

/**
 * Identify a materialized-flag fixnum slot guard `(2 tr 5 off) ... (13 tr 7) (140 "e"|"ne" f) (141 f) [pure/other-slot]
 * (28 f f | 10 f 0) (5|6 "e"|"ne" tgt)` ending block `[s, e)`, returning `(values fl-blk slots)` with exact polarity.
 */
/** @param {XaiInstVec} imap @param {bigint} s @param {bigint} e @param {XaiStrIntMap} l2b @param {bigint} fallBlk @returns {[bigint, XaiIntList]} */
function xavFxFlagSlotEdge(imap, s, e, l2b, fallBlk) {
  const i0 = al_wrap((e - 1n));
  if ((al_wrap((i0 - 4n)) < s)) {
    return [-1n, null];
  } else {
    const ins0 = al_at(imap, i0);
    const op0 = head(ins0);
    const ins1 = al_at(imap, al_wrap((i0 - 1n)));
    const op1 = head(ins1);
    const f = (((op1 === 28n) && numberp(nth(1n, ins1)) && al_equal(nth(1n, ins1), nth(2n, ins1))) ? nth(1n, ins1) : (((op1 === 10n) && numberp(nth(1n, ins1)) && al_equal(nth(2n, ins1), 0n)) ? nth(1n, ins1) : -1n));
    if (((!((op0 === 5n) || (op0 === 6n))) ||
      (!(al_equal(nth(1n, ins0), "e") || al_equal(nth(1n, ins0), "ne"))) ||
      (f < 0n) ||
      (f >= 16n) ||
      (f === 5n))) {
      return [-1n, null];
    } else {
      const [k, tr, ccS, killed] = xavFxFlagSlotFind(imap, s, al_wrap((i0 - 2n)), f, null);
      if ((k <= s)) {
        return [-1n, null];
      } else {
        const cc = nth(1n, ins0);
        const tgt = nth(2n, ins0);
        const tk = xavLblKey(tgt);
        const fallP = (al_equal(ccS, "e") ? al_equal(cc, "e") : al_equal(cc, "ne"));
        const flBlk = (al_truthy(fallP) ? (
          (al_truthy(xavTrapLabelP(tgt)) || (l2b.has(tk) && (!((l2b.get(tk) ?? null) === fallBlk))))
            ? fallBlk
            : -1n
        ) : ((l2b.has(tk) && (!((l2b.get(tk) ?? null) === fallBlk))) ? (l2b.get(tk) ?? null) : -1n));
        const s1 = ((flBlk < 0n) ? null : xavFxGuardSlotScan(imap, s, al_wrap((k - 1n)), tr, killed));
        if ((s1 === null)) {
          return [-1n, null];
        } else {
          return [flBlk, [s1]];
        }
      }
    }
  }
}

/**
 * Compute the proven fixnum register bitmask for an `and`/`test` guard at index `k` (with optional preceding
 * `(25 reg r2)`), excluding any register overwritten by a trailing flag-preserving `setcc`+`movzx` (`kill-m`).
 */
// local
/** @param {XaiInstVec} imap @param {bigint} s @param {bigint} k @param {bigint} reg @param {bigint} killM @returns {bigint} */
function xavFxGuardMask(imap, s, k, reg, killM, eq0) {
  const km = ((65535n ^ killM) & 65535n);
  if (((al_wrap((k - 1n)) >= s) &&
    al_truthy((() => {
      const p = al_at(imap, al_wrap((k - 1n)));
      return (al_bool((head(p) === 25n)) && al_bool((nth(1n, p) === reg)));
    })()))) {
    const p = al_at(imap, al_wrap((k - 1n)));
    const r2 = nth(2n, p);
    const vids = xavVidSimLoop(imap, s, al_wrap((k - 1n)), xavEqToVids(eq0, 0n, new Map()), 16n);
    const v1 = al_map_get_or(vids, reg, reg);
    const v2 = al_map_get_or(vids, r2, r2);
    return (xavVidMatchMaskLoop(vids, v1, v2, 0n, 0n) & km);
  } else {
    const vids = xavVidSimLoop(imap, s, k, xavEqToVids(eq0, 0n, new Map()), 16n);
    const v1 = al_map_get_or(vids, reg, reg);
    return (xavVidMatchMaskLoop(vids, v1, v1, 0n, 0n) & km);
  }
}

/**
 * Scan backward in `[s, j]` from `(28 tmp tmp)` / `(10 tmp 0)` for `(31 tmp 7)` defining `tmp`, accumulating every
 * intervening GPR write into `kill-m` (stopping on any call/syscall or any other write to `tmp`), returning `(values idx kill-m)`.
 */
// local
/** @param {XaiInstVec} imap @param {bigint} s @param {bigint} j @param {bigint} tmp @param {bigint} killM @returns {[bigint, bigint]} */
function xavFxGuardFindAnd7(imap, s, j, tmp, killM) {
  if ((j < s)) {
    return [-1n, killM];
  } else {
    const ins = al_at(imap, j);
    const op = head(ins);
    if (((op === 9n) || (op === 53n) || (op === 59n))) {
      return [-1n, killM];
    } else if (((op === 31n) && (nth(1n, ins) === tmp) && (nth(2n, ins) === 7n))) {
      return [j, killM];
    } else {
      const wm = xavGprWriteSuperset(ins);
      if ((!((wm & xavBitm(tmp)) === 0n))) {
        return [-1n, killM];
      } else {
        return xavFxGuardFindAnd7(imap, s, al_wrap((j - 1n)), tmp, (killM | wm));
      }
    }
  }
}

/**
 * Identify a fixnum tag-guard exit on basic block `[s, e)` proving `(reg & 7) == 0` along a single outgoing edge.
 * Handles `(5|6 "ne"|"e" tgt)` preceded by optional flag-preserving `(140 cc f) (141 f)` and either
 * `[or tr r2] (13 tr 7)`, `[or tmp r2] (31 tmp 7)`, or `[or tmp r2] (31 tmp 7) ... (28 tmp tmp | 10 tmp 0)`.
 * Returns `(values fx-blk fx-mask)` where `fx-blk` is the ZF=1 successor block ID (`-1` if none); `eq0` seeds the copy
 * simulation with the registers proven equal at block entry (xav-amir-copy-eq), so copies made in predecessors count.
 */
/** @param {XaiInstVec} imap @param {bigint} s @param {bigint} e @param {XaiStrIntMap} l2b @param {bigint} fallBlk */
function xavFxGuardEdge(imap, s, e, l2b, fallBlk, eq0) {
  const i0 = al_wrap((e - 1n));
  if ((i0 < al_wrap((s + 1n)))) {
    return [-1n, 0n];
  } else {
    const ins0 = al_at(imap, i0);
    const op0 = head(ins0);
    const fxBlk = (
      (!((op0 === 5n) || (op0 === 6n)))
        ? -1n
        : (() => {
          const cc = nth(1n, ins0);
          const tgt = nth(2n, ins0);
          if (al_equal(cc, "ne")) {
            if ((al_truthy(xavTrapLabelP(tgt)) ||
              al_truthy((() => {
                const tk = xavLblKey(tgt);
                return (al_bool(l2b.has(tk)) && al_bool((!((l2b.get(tk) ?? null) === fallBlk))));
              })()))) {
              return fallBlk;
            } else {
              return -1n;
            }
          } else if (al_equal(cc, "e")) {
            const tk = xavLblKey(tgt);
            if ((l2b.has(tk) && (!((l2b.get(tk) ?? null) === fallBlk)))) {
              return (l2b.get(tk) ?? null);
            } else {
              return -1n;
            }
          } else {
            return -1n;
          }
        })()
    );
    if ((fxBlk < 0n)) {
      return [-1n, 0n];
    } else {
      const [k, killM] = xavFxGuardPreJcc(imap, s, i0);
      const ins1 = al_at(imap, k);
      if (((head(ins1) === 13n) && (nth(2n, ins1) === 7n))) {
        return [fxBlk, xavFxGuardMask(imap, s, k, nth(1n, ins1), killM, eq0)];
      } else if (((head(ins1) === 31n) && (nth(2n, ins1) === 7n))) {
        return [fxBlk, xavFxGuardMask(imap, s, k, nth(1n, ins1), killM, eq0)];
      } else if (((k >= al_wrap((s + 1n))) &&
        (((head(ins1) === 28n) && (nth(1n, ins1) === nth(2n, ins1))) ||
          ((head(ins1) === 10n) && (nth(2n, ins1) === 0n))))) {
        const [j, km] = xavFxGuardFindAnd7(imap, s, al_wrap((k - 1n)), nth(1n, ins1), killM);
        if ((j >= s)) {
          return [fxBlk, xavFxGuardMask(imap, s, j, nth(1n, ins1), km, eq0)];
        } else {
          return [-1n, 0n];
        }
      } else {
        return [-1n, 0n];
      }
    }
  }
}

/** Exact x86-64 condition-code inversion for zero-extended `setcc` + `jcc` zero-guard refinement, or `""` if unknown. */
// local
/** @param {string} cc @returns {string} */
function xavCcNeg(cc) {
  switch (cc) {
    case "e":
    {
      return "ne";
    }
    case "ne":
    {
      return "e";
    }
    case "g":
    {
      return "le";
    }
    case "le":
    {
      return "g";
    }
    case "ge":
    {
      return "l";
    }
    case "l":
    {
      return "ge";
    }
    case "a":
    {
      return "be";
    }
    case "be":
    {
      return "a";
    }
    case "ae":
    {
      return "b";
    }
    case "b":
    {
      return "ae";
    }
    case "s":
    {
      return "ns";
    }
    case "ns":
    {
      return "s";
    }
    case "o":
    {
      return "no";
    }
    case "no":
    {
      return "o";
    }
    default:
    {
      return "";
    }
  }
}

/** Step `k` backward past pure flag-preserving, zero-GPR-writing XMM/SIMD move/zeroing ops inside `[s, k]`. */
/** @param {XaiInstVec} imap @param {bigint} s @param {bigint} k @returns {bigint} */
function xavZeroGuardSkipXmm(imap, s, k) {
  if ((k < s)) {
    return k;
  } else {
    switch (head(al_at(imap, k))) {
      case 94n:
      case 95n:
      case 96n:
      case 97n:
      case 98n:
      case 152n:
      case 168n:
      case 180n:
      {
        return xavZeroGuardSkipXmm(imap, s, al_wrap((k - 1n)));
      }
      default:
      {
        return k;
      }
    }
  }
}

/**
 * Zero-equality guard shape ending at the jcc `i0` of a block starting at `s`: `(values r pol copies-p)` with the
 * guarded register `r` (-1 for no shape), the jcc polarity `pol` of its ZF=1-like edge ("e": the jcc target, "ne": the
 * fallthrough) and whether registers proven equal to `r` share the proof. `(28 r r)` and `(10 r imm)` prove r == 0 or
 * r == imm on ZF=1; 64-bit `(31 r imm)` (`and r, imm`) and `(25|26|27 r s)` (`or/and/xor r, s`) leave the written
 * r == 0 on ZF=1 without constraining prior copies (`copies-p` nil); `(140 cc r) (141 r)` (setcc + movzx, with optional
 * pure flag-preserving XMM ops before the jcc) leave r == 0 where cc is false (fallthrough of cc, target of neg(cc)).
 */
// local
/** @param {XaiInstVec} imap @param {bigint} s @param {bigint} i0 @returns {[bigint, string, boolean]} */
function xavZeroGuardShape(imap, s, i0) {
  const k = xavZeroGuardSkipXmm(imap, s, al_wrap((i0 - 1n)));
  if ((k < s)) {
    return [-1n, "", null];
  } else {
    const cc0 = nth(1n, al_at(imap, i0));
    const ins1 = al_at(imap, k);
    const op1 = head(ins1);
    if (((op1 === 28n) && numberp(nth(1n, ins1)) && al_equal(nth(1n, ins1), nth(2n, ins1)))) {
      return [nth(1n, ins1), cc0, true];
    } else if (((op1 === 10n) &&
      numberp(nth(1n, ins1)) &&
      numberp(nth(2n, ins1)) &&
      (!(f64p(nth(2n, ins1)))) &&
      al_truthy(xavI32OkP(nth(2n, ins1))) &&
      ((nth(2n, ins1) & 7n) === 0n))) {
      return [nth(1n, ins1), cc0, true];
    } else if (((op1 === 31n) &&
      numberp(nth(1n, ins1)) &&
      numberp(nth(2n, ins1)) &&
      (!(f64p(nth(2n, ins1)))) &&
      al_truthy(xavI32OkP(nth(2n, ins1))))) {
      return [nth(1n, ins1), cc0, null];
    } else if ((((op1 === 25n) || (op1 === 26n) || (op1 === 27n)) &&
      al_truthy(xavRegOkP(nth(1n, ins1))) &&
      al_truthy(xavRegOkP(nth(2n, ins1))))) {
      return [nth(1n, ins1), cc0, null];
    } else if (((op1 === 141n) && numberp(nth(1n, ins1)) && (al_wrap((k - 1n)) >= s))) {
      const ins2 = al_at(imap, al_wrap((k - 1n)));
      const r = nth(1n, ins1);
      if ((!((head(ins2) === 140n) && stringp(nth(1n, ins2)) && al_equal(nth(2n, ins2), r)))) {
        return [-1n, "", null];
      } else if (al_equal(cc0, nth(1n, ins2))) {
        return [r, "ne", null];
      } else if (al_equal(cc0, xavCcNeg(nth(1n, ins2)))) {
        return [r, "e", null];
      } else {
        return [-1n, "", null];
      }
    } else if (((op1 === 140n) && stringp(nth(1n, ins1)) && numberp(nth(2n, ins1)) && (al_wrap((k - 2n)) >= s))) {
      const ins2 = al_at(imap, al_wrap((k - 1n)));
      const ins3 = al_at(imap, al_wrap((k - 2n)));
      const r = nth(2n, ins1);
      if ((!(((head(ins2) === 10n) || (head(ins2) === 22n)) &&
        (head(ins3) === 163n) &&
        al_equal(nth(1n, ins3), r) &&
        al_equal(nth(2n, ins3), r)))) {
        return [-1n, "", null];
      } else if (al_equal(cc0, nth(1n, ins1))) {
        return [r, "ne", null];
      } else if (al_equal(cc0, xavCcNeg(nth(1n, ins1)))) {
        return [r, "e", null];
      } else {
        return [-1n, "", null];
      }
    } else {
      return [-1n, "", null];
    }
  }
}

/**
 * Identify a 64-bit fixnum-constant equality branch ending block `[s, e)` (xav-zero-guard-shape: `(28 r r)` proving
 * `r == 0`, `(10 r imm)` with `(imm & 7) == 0` proving `r == sign_ext(imm32)`, `(31 r imm)` leaving the written
 * `r == 0`, or a zero-extended setcc proving `r == 0`), followed by `(5|6 "e"|"ne" tgt)`. On that successor edge
 * (`z-blk`), `r` (and, for the `test` / `cmp` shapes only, every register proven equal to `r` via `eq0` and intra-block
 * copies; an `and` rewrites `r`, so a copy of its old value proves nothing) holds a valid tagged fixnum, returning
 * `(values z-blk mask)` (still subject to `xav-fx-vk-mask` R2-03 filtering).
 */
/** @param {XaiInstVec} imap @param {bigint} s @param {bigint} e @param {XaiStrIntMap} l2b @param {bigint} fallBlk */
function xavZeroGuardEdge(imap, s, e, l2b, fallBlk, eq0) {
  const i0 = al_wrap((e - 1n));
  if (((i0 < al_wrap((s + 1n))) ||
    (!((head(al_at(imap, i0)) === 5n) || (head(al_at(imap, i0)) === 6n))))) {
    return [-1n, 0n];
  } else {
    const [r, cc, copiesP] = xavZeroGuardShape(imap, s, i0);
    if (((r < 0n) || (r >= 16n))) {
      return [-1n, 0n];
    } else {
      const tgt = nth(2n, al_at(imap, i0));
      const tk = xavLblKey(tgt);
      const zBlk = (al_equal(cc, "ne") ? (
        (al_truthy(xavTrapLabelP(tgt)) || (l2b.has(tk) && (!((l2b.get(tk) ?? null) === fallBlk))))
          ? fallBlk
          : -1n
      ) : (al_equal(cc, "e") ? ((l2b.has(tk) && (!((l2b.get(tk) ?? null) === fallBlk))) ? (l2b.get(tk) ?? null) : -1n) : -1n));
      if ((zBlk < 0n)) {
        return [-1n, 0n];
      } else if ((!al_truthy(copiesP))) {
        return [zBlk, xavBitm(r)];
      } else {
        const vids = xavVidSimLoop(imap, s, al_wrap((i0 - 1n)), xavEqToVids(eq0, 0n, new Map()), 16n);
        const v1 = al_map_get_or(vids, r, r);
        return [zBlk, xavVidMatchMaskLoop(vids, v1, v1, 0n, 0n)];
      }
    }
  }
}

/**
 * Identify a 64-bit signed immediate comparison `(10 r imm) (5|6 cc tgt)` ending block `[s, e)` whose proven
 * comparison strictly excludes `nil` (7) on one outgoing edge, returning `(values nn-blk r)` (`-1 -1` if none).
 */
/** @param {XaiInstVec} imap @param {bigint} s @param {bigint} e @param {XaiStrIntMap} l2b @param {bigint} fallBlk @returns {[bigint, bigint]} */
function xavNonnilGuardEdge(imap, s, e, l2b, fallBlk) {
  const i0 = al_wrap((e - 1n));
  if (((i0 < al_wrap((s + 1n))) ||
    (!((head(al_at(imap, i0)) === 5n) || (head(al_at(imap, i0)) === 6n))))) {
    return [-1n, -1n];
  } else {
    const ins0 = al_at(imap, i0);
    const ins1 = al_at(imap, al_wrap((i0 - 1n)));
    const cc = nth(1n, ins0);
    const tgt = nth(2n, ins0);
    const r = (
      ((head(ins1) === 10n) &&
        numberp(nth(1n, ins1)) &&
        numberp(nth(2n, ins1)) &&
        (!(f64p(nth(2n, ins1)))) &&
        al_truthy(xavI32OkP(nth(2n, ins1))))
        ? nth(1n, ins1)
        : -1n
    );
    if (((r < 0n) || (r >= 16n))) {
      return [-1n, -1n];
    } else {
      const imm = nth(2n, ins1);
      const tk = xavLblKey(tgt);
      const tBlk = ((l2b.has(tk) && (!((l2b.get(tk) ?? null) === fallBlk))) ? (l2b.get(tk) ?? null) : -1n);
      const fBlk = ((al_truthy(xavTrapLabelP(tgt)) || (tBlk >= 0n)) ? fallBlk : -1n);
      const nnBlk = (al_equal(cc, "e") ? ((imm === 7n) ? fBlk : tBlk) : (al_equal(cc, "ne") ? ((imm === 7n) ? tBlk : fBlk) : (al_equal(cc, "l") ? ((imm > 7n) ? fBlk : tBlk) : (al_equal(cc, "le") ? ((imm >= 7n) ? fBlk : tBlk) : (al_equal(cc, "g") ? ((imm >= 7n) ? tBlk : fBlk) : (al_equal(cc, "ge") ? ((imm > 7n) ? tBlk : fBlk) : -1n))))));
      if ((nnBlk < 0n)) {
        return [-1n, -1n];
      } else {
        return [nnBlk, r];
      }
    }
  }
}

/** True when `consts`/`sp-off` value `c` is a static- or heap-closure exact sink marker `[-281474976712023, -281474976711000]`. */
/** @param {bigint} c @returns {boolean} */
function xavA64ScloMarkP(c) {
  return (al_bool((c <= -281474976711000n)) && al_bool((c >= -281474976712023n)));
}

/** Byte length encoded by a bounded `xstr_*` tagged-base marker `[-281474993497215, -281474976720001]`, or -1. */
/** @param {bigint} c @returns {bigint} */
function xavA64XstrBaseLen(c) {
  if (((c <= -281474976720001n) && (c >= -281474993497215n))) {
    return al_wrap((-281474976720000n - c));
  } else {
    return -1n;
  }
}

/** Remaining readable payload bytes encoded by an `xstr_*` payload marker `[-281475011777215, -281474995000001]`, or -1. */
/** @param {bigint} c @returns {bigint} */
function xavA64XstrPayRem(c) {
  if (((c <= -281474995000001n) && (c >= -281475011777215n))) {
    return al_wrap((-281474995000000n - c));
  } else {
    return -1n;
  }
}

/** True when `v` is a spillable closure, `xba_dfk_*`, or bounded `xstr_*` marker for `4000+off` frame slots. */
/** @param {bigint} v @returns {boolean} */
function xavA64RoMarkP(v) {
  return (
    (v === -281474976710667n)
      ? true
      : al_or(
        xavA64ScloMarkP(v),
        () => (al_bool((xavA64XstrBaseLen(v) > 0n)) || al_bool((xavA64XstrPayRem(v) > 0n)))
      )
  );
}

/**
 * Advance a bounded `xstr_*` base or payload marker `sc` across `(add-i d s k)` or `(add-i12 d s k12)`, returning the new
 * payload marker `-281474995000000 - rem` when `rem > 0`, else 0.
 */
/** @param {string} op @param {readonly unknown[]} ins @param {bigint} sc @returns {bigint} */
function xavA64XstrStepAdd(op, ins, sc) {
  const delta = ((al_eq(op, sym("add-i")) && al_truthy(fixnump(xavI3(ins))) && (xavI3(ins) >= 0n)) ? xavI3(ins) : ((al_eq(op, sym("add-i12")) && al_truthy(fixnump(xavI3(ins))) && (xavI3(ins) >= 1n)) ? al_wrap((4096n * xavI3(ins))) : -1n));
  const blen = xavA64XstrBaseLen(sc);
  const rem0 = xavA64XstrPayRem(sc);
  if ((delta < 0n)) {
    return 0n;
  } else if (((blen > 0n) && (delta >= 14n))) {
    const rem = al_wrap((blen - al_wrap((delta - 14n))));
    if ((rem > 0n)) {
      return al_wrap((-281474995000000n - rem));
    } else {
      return 0n;
    }
  } else if ((rem0 > 0n)) {
    const rem = al_wrap((rem0 - delta));
    if ((rem > 0n)) {
      return al_wrap((-281474995000000n - rem));
    } else {
      return 0n;
    }
  } else {
    return 0n;
  }
}

/**
 * True when load `ins` from base marker `bc` stays strictly within its proven read-only `xba_dfk_*` or `xstr_*` payload
 * using unsigned index upper-bound `ub0` (low 31 bits = `< ub`, bit 31 = arithmetic-derived flag, `0` = unknown).
 */
/** @param {readonly unknown[]} ins @param {bigint} bc @param {bigint} ub0 @returns {boolean} */
function xavA64RoLoadBoundedP(ins, bc, ub0) {
  const op = head(ins);
  const ub = (ub0 & 2147483647n);
  if ((al_eq(op, sym("ldur-d")) || al_eq(op, sym("ldr-d")))) {
    const off = xavI3(ins);
    const blen = xavA64XstrBaseLen(bc);
    const rem = xavA64XstrPayRem(bc);
    return (
      al_truthy(fixnump(off))
        ? (
          (al_bool((off === 0n)) && al_bool((bc === -281474976710667n))) ||
          (
            (al_bool((blen > 0n)) && (al_bool((off >= 14n)) && al_bool((al_wrap((off - 6n)) <= blen)))) ||
            (al_bool((rem > 0n)) && (al_bool((off >= 0n)) && al_bool((al_wrap((off + 8n)) <= rem))))
          )
        )
        : null
    );
  } else if ((al_eq(op, sym("ldr-rd")) ||
    al_eq(op, sym("ldr-rb")) ||
    al_eq(op, sym("ldr-rx")) ||
    al_eq(op, sym("ldr-rw")) ||
    al_eq(op, sym("ldr-rh")))) {
    const rem = xavA64XstrPayRem(bc);
    const sh = xavI4(ins);
    const w = (() => {
      switch (op) {
        case sym("ldr-rd"):
        case sym("ldr-rx"):
        {
          return 8n;
        }
        case sym("ldr-rw"):
        {
          return 4n;
        }
        case sym("ldr-rh"):
        {
          return 2n;
        }
        default:
        {
          return 1n;
        }
      }
    })();
    return (
      (rem > 0n)
        ? (
          (ub > 0n)
            ? (
              al_truthy(fixnump(sh))
                ? ((sh === 0n) ? al_bool((al_wrap((al_wrap((ub - 1n)) + w)) <= rem)) : ((sh === 1n) ? al_bool((al_wrap((ub * w)) <= rem)) : null))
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

/** Main-pass bounded read-only literal check reading index upper bound from `(ubnds, um)`. */
/** @param {readonly unknown[]} ins @param {bigint} bc @param {XaiIntIntMap} ubnds @param {bigint} um @returns {boolean} */
function xavA64RoLoadOkP(ins, bc, ubnds, um) {
  if ((bc >= -281474976710666n)) {
    return null;
  } else {
    const op = head(ins);
    const ub = (
      (al_eq(op, sym("ldr-rd")) ||
        al_eq(op, sym("ldr-rb")) ||
        al_eq(op, sym("ldr-rx")) ||
        al_eq(op, sym("ldr-rw")) ||
        al_eq(op, sym("ldr-rh")))
        ? (() => {
          const di = xavI3(ins);
          if ((al_truthy(fixnump(di)) && (di >= 0n) && (di < 31n) && (!((um & xavBit(di)) === 0n)))) {
            return (ubnds.get(di) ?? null);
          } else {
            return 0n;
          }
        })()
        : 0n
    );
    return xavA64RoLoadBoundedP(ins, bc, ub);
  }
}

/** Summary-pass bounded read-only literal check reading base marker `300+b` and upper bound `500+di` from `sp-off`. */
/** @param {readonly unknown[]} ins @returns {boolean} */
function xavA64RoSaLoadOkP(ins, spOff) {
  if ((spOff === null)) {
    return null;
  } else {
    const op = head(ins);
    const b = xavI2(ins);
    const bc = (al_truthy(fixnump(b)) ? al_map_get_or(spOff, al_wrap((300n + b)), 0n) : 0n);
    if ((bc >= -281474976710666n)) {
      return null;
    } else {
      const ub = (
        (al_eq(op, sym("ldr-rd")) ||
          al_eq(op, sym("ldr-rb")) ||
          al_eq(op, sym("ldr-rx")) ||
          al_eq(op, sym("ldr-rw")) ||
          al_eq(op, sym("ldr-rh")))
          ? (() => {
            const di = xavI3(ins);
            if (al_truthy(fixnump(di))) {
              return al_map_get_or(spOff, al_wrap((500n + di)), 0n);
            } else {
              return 0n;
            }
          })()
          : 0n
      );
      return xavA64RoLoadBoundedP(ins, bc, ub);
    }
  }
}

/**
 * Compute the exact strict unsigned upper bound (`> 0`, or `0` if unknown; bit 31 flags growing arithmetic-derived bounds
 * so loop merges widen immediately in 1 iteration) of `and-bm`, `ubfm`, `sbfm`, or `add-i` from source bound `sub0`.
 */
/** @param {string} op @param {readonly unknown[]} ins @param {bigint} sub0 @returns {bigint} */
function xavA64UbndAluVal(op, ins, sub0) {
  const sub = (sub0 & 2147483647n);
  const hi = (sub0 & 2147483648n);
  switch (op) {
    case sym("and-bm"):
    {
      const immr = xavI3(ins);
      const imms = xavI4(ins);
      if (((immr === 0n) && (imms >= 0n) && (imms <= 30n))) {
        return al_wrap((1n << (al_wrap((imms + 1n)) & 63n)));
      } else if (((immr > 0n) &&
        (immr < 64n) &&
        (imms >= 0n) &&
        (imms < immr) &&
        (al_wrap((al_wrap((64n - immr)) + al_wrap((imms + 1n)))) <= 31n))) {
        return al_wrap((al_wrap((al_wrap((al_wrap((1n << (al_wrap((imms + 1n)) & 63n))) - 1n)) << (al_wrap((64n - immr)) & 63n))) + 1n));
      } else if ((sub > 0n)) {
        return sub0;
      } else {
        return 0n;
      }
    }
    case sym("ubfm"):
    {
      const immr = xavI3(ins);
      const imms = xavI4(ins);
      if (((imms === 63n) && (immr >= 33n))) {
        return al_wrap((1n << (al_wrap((64n - immr)) & 63n)));
      } else if (((imms >= immr) && (al_wrap((imms - immr)) <= 30n))) {
        return al_wrap((1n << (al_wrap((al_wrap((imms - immr)) + 1n)) & 63n)));
      } else if (((sub > 0n) && (immr === al_wrap((imms + 1n))) && (immr >= 34n) && (immr <= 63n))) {
        const sh = al_wrap((64n - immr));
        const mx = al_wrap((sub - 1n));
        if ((mx <= (2147483646n >> (sh & 63n)))) {
          return (2147483648n | al_wrap((al_wrap((mx << (sh & 63n))) + 1n)));
        } else {
          return 0n;
        }
      } else {
        return 0n;
      }
    }
    case sym("sbfm"):
    {
      const immr = xavI3(ins);
      const imms = xavI4(ins);
      if (((sub > 0n) && (imms === 63n) && (immr >= 1n) && (immr <= 31n))) {
        return (hi | al_wrap(((al_wrap((sub - 1n)) >> (immr & 63n)) + 1n)));
      } else {
        return 0n;
      }
    }
    case sym("add-i"):
    {
      const k = xavI3(ins);
      if (((sub > 0n) && al_truthy(fixnump(k)) && (k >= 0n) && (k <= al_wrap((2147483647n - sub))))) {
        return (2147483648n | al_wrap((sub + k)));
      } else {
        return 0n;
      }
    }
    default:
    {
      return 0n;
    }
  }
}

/**
 * Merge two AArch64 `hp-pre` maps at a CFG join: keep identical register deltas (`0..30`) and intersect the 8-byte
 * alignment bitmask stored under key `100` via bitwise `and`.
 */
/** @param {XaiIntIntMap} a @param {XaiIntIntMap} b @returns {XaiIntIntMap} */
function xavA64HpPreMerge(a, b) {
  if (al_eq(a, b)) {
    return a;
  } else if (((al_len(a) === 0n) || (al_len(b) === 0n))) {
    return new Map();
  } else {
    const a8 = (al_map_get_or(a, 100n, 0n) & al_map_get_or(b, 100n, 0n));
    const m0 = al_map_fold(((acc, k, v) => {
      if (((k < 31n) && b.has(k) && (v === (b.get(k) ?? null)))) {
        return mapPut(acc, k, v);
      } else {
        return acc;
      }
    }), new Map(), a);
    if ((a8 === 0n)) {
      return m0;
    } else {
      return mapPut(m0, 100n, a8);
    }
  }
}

/**
 * Advance AArch64 `hp-pre` (`0..30 -> positive 8-byte-aligned delta above x27`, or `-1` for a dynamic bump proven
 * non-negative, non-wrapping `<= 1 GiB` via `ubnds` and 8-byte aligned via key `100`); clears on any `x27`/`x26` write.
 */
/** @param {readonly unknown[]} ins @param {XaiIntIntMap} hpPre @param {XaiIntIntMap} consts @param {XaiIntIntMap} ubnds @param {bigint} um @param {bigint} wmask @returns {XaiIntIntMap} */
function xavA64HpPreStep(ins, hpPre, consts, ubnds, um, wmask) {
  if ((!((wmask & (xavBit(27n) | xavBit(26n))) === 0n))) {
    return new Map();
  } else {
    const op = head(ins);
    const hp0 = (
      (al_len(hpPre) === 0n)
        ? hpPre
        : al_map_fold(((acc, k, _v) => {
          if (((k < 31n) && (!((wmask & xavBit(k)) === 0n)))) {
            return mapDel(acc, k);
          } else {
            return acc;
          }
        }), hpPre, hpPre)
    );
    const a8In = al_map_get_or(hpPre, 100n, 0n);
    const a80 = (a8In & (wmask ^ 2147483647n));
    const rd = ((pairp(tail(ins)) && al_truthy(fixnump(xavI1(ins)))) ? xavI1(ins) : -1n);
    const a8Gen = (((rd < 0n) || (rd >= 31n)) ? 0n : ((al_eq(op, sym("and-bm")) && al_equal(xavI3(ins), 61n) && al_equal(xavI4(ins), 60n)) ? xavBit(rd) : ((al_eq(op, sym("ubfm")) &&
      al_truthy(fixnump(xavI3(ins))) &&
      al_truthy(fixnump(xavI4(ins))) &&
      (xavI3(ins) >= 1n) &&
      (xavI3(ins) <= 61n) &&
      (xavI4(ins) >= 0n) &&
      (xavI4(ins) < xavI3(ins))) ? xavBit(rd) : ((al_eq(op, sym("mov-rr")) &&
      al_truthy(fixnump(xavI2(ins))) &&
      (xavI2(ins) < 31n) &&
      (!((a8In & xavBit(xavI2(ins))) === 0n))) ? xavBit(rd) : (((al_eq(op, sym("add-i")) || al_eq(op, sym("sub-i"))) &&
      al_truthy(fixnump(xavI2(ins))) &&
      (xavI2(ins) < 31n) &&
      (!((a8In & xavBit(xavI2(ins))) === 0n)) &&
      ((xavI3(ins) & 7n) === 0n)) ? xavBit(rd) : (((al_eq(op, sym("add-i12")) || al_eq(op, sym("sub-i12"))) &&
      al_truthy(fixnump(xavI2(ins))) &&
      (xavI2(ins) < 31n) &&
      (!((a8In & xavBit(xavI2(ins))) === 0n))) ? xavBit(rd) : 0n))))));
    const a81 = (a80 | a8Gen);
    const hp1 = ((!(a81 === 0n)) ? mapPut(hp0, 100n, a81) : (hp0.has(100n) ? mapDel(hp0, 100n) : hp0));
    if (((rd < 0n) || (rd >= 31n))) {
      return hp1;
    } else if (((al_eq(op, sym("add-i")) || al_eq(op, sym("add-i12"))) && (xavI2(ins) === 27n))) {
      const d = (al_eq(op, sym("add-i12")) ? al_wrap((xavI3(ins) * 4096n)) : xavI3(ins));
      if (((d > 0n) && ((d & 7n) === 0n) && (d <= 1073741824n))) {
        return mapPut(hp1, rd, d);
      } else {
        return hp1;
      }
    } else if (((al_eq(op, sym("add-i")) || al_eq(op, sym("add-i12"))) &&
      (xavI2(ins) < 31n) &&
      hpPre.has(xavI2(ins)))) {
      const b = (hpPre.get(xavI2(ins)) ?? null);
      const d = (al_eq(op, sym("add-i12")) ? al_wrap((xavI3(ins) * 4096n)) : xavI3(ins));
      if (((b > 0n) &&
        ((b & 7n) === 0n) &&
        (d > 0n) &&
        ((d & 7n) === 0n) &&
        (al_wrap((b + d)) <= 1073741824n))) {
        return mapPut(hp1, rd, al_wrap((b + d)));
      } else {
        return hp1;
      }
    } else if (((al_eq(op, sym("add-r")) || al_eq(op, sym("add-ext"))) && (xavI2(ins) === 27n))) {
      const rm = xavI3(ins);
      if (consts.has(rm)) {
        const c = (consts.get(rm) ?? null);
        if (((c > 0n) && (c <= 1073741824n) && ((c & 7n) === 0n))) {
          return mapPut(hp1, rd, c);
        } else {
          return hp1;
        }
      } else if (((rm < 31n) &&
        (!((um & xavBit(rm)) === 0n)) &&
        (!((a8In & xavBit(rm)) === 0n)) &&
        al_truthy((() => {
          const u = ((ubnds.get(rm) ?? null) & 2147483647n);
          return (al_bool((u > 0n)) && al_bool((u <= 1073741824n)));
        })()))) {
        return mapPut(hp1, rd, -1n);
      } else {
        return hp1;
      }
    } else {
      return hp1;
    }
  }
}

/** Drop tracked `cset` unsigned-bound keys `5000+d` from `consts` when `wmask` writes `d` or source `r` (O(1) skip via `5030`). */
/** @param {XaiIntIntMap} consts @param {bigint} wmask @returns {XaiIntIntMap} */
function xavA64ConstsInvalCset(consts, wmask) {
  if (((wmask === 0n) || (!consts.has(5030n)))) {
    return consts;
  } else {
    const c1 = al_map_fold(((m, k, v) => {
      if (((k >= 5000n) &&
        (k < 5030n) &&
        (!((wmask & (xavBit(al_wrap((k - 5000n))) | xavBit(((v >> 12n) & 31n)))) === 0n)))) {
        return mapDel(m, k);
      } else {
        return m;
      }
    }), consts, consts);
    if (al_truthy(al_map_fold(((a, k, _v) => {
      return (al_truthy(a) ? a : (al_bool((k >= 5000n)) && al_bool((k < 5030n))));
    }), null, c1))) {
      return c1;
    } else {
      return mapDel(c1, 5030n);
    }
  }
}

/** Extract `(data NAME kind payload)` byte lengths and `(func NAME ...)` forms from AIR-L module `lmod`. */
// local
/** @param {readonly unknown[]} items @param {XaiStrIntMap} dmap @param {ReadonlyMap<unknown, unknown>} fmap @returns {[XaiStrIntMap, ReadonlyMap<unknown, unknown>]} */
function xavA64LmodDataFns(items, dmap, fmap) {
  if ((items === null)) {
    return [dmap, fmap];
  } else {
    const it = head(items);
    const h = (pairp(it) ? xavAirId(head(it)) : "");
    if ((al_equal(h, "data") && (xavListLen(it) >= 4n))) {
      const dn = xavAirId(nth(1n, it));
      const dk = xavAirId(nth(2n, it));
      const p = nth(3n, it);
      const bl = (
        (al_equal(dk, "string") || al_equal(dk, "bytes"))
          ? (stringp(p) ? al_len(p) : (vecp(p) ? al_len(p) : (pairp(p) ? xavListLen(p) : -1n)))
          : -1n
      );
      return xavA64LmodDataFns(tail(items), ((bl >= 0n) ? mapPut(dmap, dn, bl) : dmap), fmap);
    } else if ((al_equal(h, "func") && pairp(tail(it)))) {
      return xavA64LmodDataFns(tail(items), dmap, mapPut(fmap, xavAirId(nth(1n, it)), it));
    } else {
      return xavA64LmodDataFns(tail(items), dmap, fmap);
    }
  }
}

/** Extract `(data DNAME)` name from an AIR-L `(= _ (h.const/l.const (data DNAME)) ...)` form, or "". */
// local
/** @returns {string} */
function xavA64AirConstDataNm(ains) {
  if ((pairp(ains) && al_equal(xavAirId(head(ains)), "=") && pairp(tail(tail(ains))))) {
    const rhs = nth(2n, ains);
    if ((pairp(rhs) &&
      (al_equal(xavAirId(head(rhs)), "h.const") || al_equal(xavAirId(head(rhs)), "l.const")) &&
      pairp(tail(rhs)) &&
      pairp(nth(1n, rhs)) &&
      al_equal(xavAirId(head(nth(1n, rhs))), "data") &&
      pairp(tail(nth(1n, rhs))))) {
      return xavAirId(nth(1n, nth(1n, rhs)));
    } else {
      return "";
    }
  } else {
    return "";
  }
}

/** Build a vector of per-block instruction vectors for raw AIR-L `(func ...)` form `afn`. */
// local
/** @returns {readonly unknown[]} */
function xavA64AirFnBvecs(afn) {
  const b0 = ((pairp(afn) && (xavListLen(afn) >= 5n)) ? tail(tail(tail(tail(tail(afn))))) : null);
  const blks = ((pairp(b0) && pairp(head(b0)) && al_equal(xavAirId(head(head(b0))), "attrs")) ? tail(b0) : b0);
  return vec(...(reverse(
    xavListFold(
      ((acc, bf) => {
        if ((pairp(bf) && al_equal(xavAirId(head(bf)), "block") && (xavListLen(bf) >= 3n))) {
          const i0 = tail(tail(tail(bf)));
          const is = ((pairp(i0) && pairp(head(i0)) && al_equal(xavAirId(head(head(i0))), "attrs")) ? tail(i0) : i0);
          return cons(vec(...is), acc);
        } else {
          return acc;
        }
      }),
      null,
      blks
    )
  )));
}

/** Locate the `(bid aidx path lo hi)` entry in `entries` covering MIR index `idx`, returning `(cons bid aidx)` or nil. */
// local
/** @param {readonly unknown[]} entries @param {bigint} idx @returns {unknown} */
function xavA64ImapFind(entries, idx) {
  if ((entries === null)) {
    return null;
  } else {
    const e = head(entries);
    if ((pairp(e) &&
      (xavListLen(e) >= 5n) &&
      al_truthy(fixnump(nth(3n, e))) &&
      al_truthy(fixnump(nth(4n, e))) &&
      (nth(3n, e) <= idx) &&
      (idx < nth(4n, e)))) {
      return cons(nth(0n, e), nth(1n, e));
    } else {
      return xavA64ImapFind(tail(entries), idx);
    }
  }
}

/**
 * Scan MIR `insts` of one `ro-set` function, binding each `(adr-lbl-add _ "xstr_*" 2)` via `imap` + AIR `bvecs` to its
 * exact `(data ...)` byte length in `xlens` (recording `-1` on any missing or conflicting length to fail closed).
 */
// local
/** @param {readonly unknown[]} insts @param {bigint} idx @param {readonly unknown[]} entries @param {readonly unknown[]} bvecs @param {XaiStrIntMap} dmap @param {XaiStrIntMap} xlens @returns {XaiStrIntMap} */
function xavA64ScanXstrFn(insts, idx, entries, bvecs, dmap, xlens) {
  if ((insts === null)) {
    return xlens;
  } else {
    const ins = head(insts);
    if ((pairp(ins) &&
      al_eq(head(ins), sym("adr-lbl-add")) &&
      al_equal(xavI3(ins), 2n) &&
      stringp(xavI2(ins)) &&
      al_truthy(xavAmirUserNsP(xavI2(ins), "xstr_")))) {
      const lbl = xavI2(ins);
      const loc = xavA64ImapFind(entries, idx);
      const bl = (
        (pairp(loc) &&
          al_truthy(fixnump(head(loc))) &&
          al_truthy(fixnump(tail(loc))) &&
          (head(loc) >= 0n) &&
          (head(loc) < al_len(bvecs)))
          ? (() => {
            const iv = al_at(bvecs, head(loc));
            if (((tail(loc) >= 0n) && (tail(loc) < al_len(iv)))) {
              const dn = xavA64AirConstDataNm(al_at(iv, tail(loc)));
              if (al_equal(dn, "")) {
                return -1n;
              } else {
                return al_map_get_or(dmap, dn, -1n);
              }
            } else {
              return -1n;
            }
          })()
          : -1n
      );
      const nv = ((bl < 0n) ? -1n : (xlens.has(lbl) ? (((xlens.get(lbl) ?? null) === bl) ? bl : -1n) : bl));
      return xavA64ScanXstrFn(tail(insts), al_wrap((idx + 1n)), entries, bvecs, dmap, mapPut(xlens, lbl, nv));
    } else {
      return xavA64ScanXstrFn(tail(insts), al_wrap((idx + 1n)), entries, bvecs, dmap, xlens);
    }
  }
}

/** True when MIR instruction list `insts` contains any `(adr-lbl-add _ "xstr_*" 2)`. */
// local
/** @param {readonly unknown[]} insts @param {bigint} fl @returns {boolean} */
function xavA64InstsHasXstrP(insts, fl) {
  if ((!(fl === 0n))) {
    return true;
  } else if ((insts === null)) {
    return null;
  } else {
    const ins = head(insts);
    const op = (pairp(ins) ? head(ins) : null);
    const f1 = (
      (al_eq(op, sym("adr-lbl-add")) &&
        al_equal(xavI3(ins), 2n) &&
        stringp(xavI2(ins)) &&
        al_truthy(xavAmirUserNsP(xavI2(ins), "xstr_")))
        ? 1n
        : fl
    );
    return xavA64InstsHasXstrP(tail(insts), f1);
  }
}

/** Walk `mir-fns`, populating `xstr_* -> byte_len` from `-v2` `imap` + `lmod` `(data ...)`. */
// local
/** @param {readonly unknown[]} fents @param {XaiStrSet} roSet @param {XaiStrIntMap} dmap @param {ReadonlyMap<unknown, unknown>} fmap @param {XaiStrIntMap} xlens @returns {XaiStrIntMap} */
function xavA64XstrLensLoop(fents, roSet, dmap, fmap, xlens) {
  if ((fents === null)) {
    return xlens;
  } else {
    const fe = head(fents);
    const nm = ((pairp(fe) && stringp(nth(0n, fe))) ? nth(0n, fe) : "");
    if ((al_equal(nm, "") ||
      (!(xavListLen(fe) === 7n)) ||
      (!(pairp(nth(4n, fe)))) ||
      (!(al_truthy(xavA64InstsHasXstrP(nth(4n, fe), 0n)))))) {
      return xavA64XstrLensLoop(tail(fents), roSet, dmap, fmap, xlens);
    } else {
      const ev = nth(6n, fe);
      const sec = (
        (pairp(ev) && pairp(tail(ev)) && pairp(tail(tail(ev))))
          ? xavListFold(
            ((acc, x) => {
              if (((acc === null) && pairp(x) && al_equal(xavAirId(head(x)), "csp-v1"))) {
                return x;
              } else {
                return acc;
              }
            }),
            null,
            tail(tail(ev))
          )
          : null
      );
      const im = ((pairp(sec) && (xavListLen(sec) >= 4n)) ? nth(3n, sec) : null);
      const fnf = ((pairp(im) && pairp(tail(im))) ? nth(1n, im) : null);
      const afn = (
        (pairp(fnf) && al_equal(xavAirId(head(fnf)), "fn") && pairp(tail(fnf)))
          ? al_map_get_or(fmap, xavAirId(nth(1n, fnf)), null)
          : null
      );
      if ((afn === null)) {
        return xavA64XstrLensLoop(tail(fents), roSet, dmap, fmap, xlens);
      } else {
        return xavA64XstrLensLoop(tail(fents), roSet, dmap, fmap, xavA64ScanXstrFn(nth(4n, fe), 0n, tail(tail(im)), xavA64AirFnBvecs(afn), dmap, xlens));
      }
    }
  }
}

/**
 * Build `xstr_* -> byte_len` map from AIR-L module `lmod` and `-v2` `imap` evidence (empty map when `lmod` is absent,
 * so literal exemptions fail closed without AIR data).
 */
/** @param {readonly unknown[]} mirFns @param {XaiStrSet} roSet @returns {XaiStrIntMap} */
function xavA64BuildXstrLens(mirFns, lmod, roSet) {
  if (((lmod === null) || (!pairp(lmod)) || (!pairp(tail(lmod))))) {
    return new Map();
  } else {
    const [dmap, fmap] = xavA64LmodDataFns(tail(tail(lmod)), new Map(), new Map());
    if ((al_len(dmap) === 0n)) {
      return new Map();
    } else {
      return xavA64XstrLensLoop(mirFns, roSet, dmap, fmap, new Map());
    }
  }
}

/** True when every element of vector `v[i..n)` is a fixnum (`fixnump`). */
// local
/** @param {readonly unknown[]} v @param {bigint} i @param {bigint} n @returns {boolean} */
function xavA64FixvecElemsOkP(v, i, n) {
  if ((i >= n)) {
    return true;
  } else if ((!(al_truthy(fixnump(al_at(v, i)))))) {
    return null;
  } else {
    return xavA64FixvecElemsOkP(v, al_wrap((i + 1n)), n);
  }
}

/** Collect `(values fixvec-data-names air-fn-map)` from verified AIR-L module items `xs`. */
// local
/** @param {XaiStrSet} fv @param {ReadonlyMap<unknown, unknown>} fmap @returns {[XaiStrSet, ReadonlyMap<unknown, unknown>]} */
function xavA64LmodFixvecs(xs, fv, fmap) {
  if ((!pairp(xs))) {
    return [fv, fmap];
  } else {
    const it = head(xs);
    if (pairp(it)) {
      const tag = xavAirId(head(it));
      if ((al_equal(tag, "data") &&
        (xavListLen(it) >= 4n) &&
        al_equal(xavAirId(nth(2n, it)), "vec") &&
        vecp(nth(3n, it)) &&
        al_truthy(xavA64FixvecElemsOkP(nth(3n, it), 0n, al_len(nth(3n, it)))))) {
        return xavA64LmodFixvecs(tail(xs), mapPut(fv, xavAirId(nth(1n, it)), true), fmap);
      } else if ((al_equal(tag, "func") && (xavListLen(it) >= 5n))) {
        return xavA64LmodFixvecs(tail(xs), fv, mapPut(fmap, xavAirId(nth(1n, it)), it));
      } else {
        return xavA64LmodFixvecs(tail(xs), fv, fmap);
      }
    } else {
      return xavA64LmodFixvecs(tail(xs), fv, fmap);
    }
  }
}

/** True when `insts` contains any `(adr-ldr-x _ "xq_*")` literal load. */
// local
/** @param {readonly unknown[]} insts @returns {boolean} */
function xavA64InstsHasXqP(insts) {
  if ((insts === null)) {
    return null;
  } else if ((pairp(head(insts)) &&
    al_eq(head(head(insts)), sym("adr-ldr-x")) &&
    stringp(xavI2(head(insts))) &&
    al_truthy(xavAmirUserNsP(xavI2(head(insts)), "xq_")))) {
    return true;
  } else {
    return xavA64InstsHasXqP(tail(insts));
  }
}

/**
 * Scan `insts` of one MIR function, recording `256` for `"xq_*"` labels proven all-fixnum constant vectors via `imap`
 * (`-1` on any missing/non-fixvec use to fail closed).
 */
// local
/** @param {readonly unknown[]} insts @param {bigint} idx @param {readonly unknown[]} entries @param {readonly unknown[]} bvecs @param {XaiStrSet} fv @param {XaiStrIntMap} acc @returns {XaiStrIntMap} */
function xavA64ScanFxvFn(insts, idx, entries, bvecs, fv, acc) {
  if ((insts === null)) {
    return acc;
  } else {
    const ins = head(insts);
    if ((pairp(ins) &&
      al_eq(head(ins), sym("adr-ldr-x")) &&
      stringp(xavI2(ins)) &&
      al_truthy(xavAmirUserNsP(xavI2(ins), "xq_")))) {
      const lbl = xavI2(ins);
      const loc = xavA64ImapFind(entries, idx);
      const ok = (
        pairp(loc)
          ? (
            al_truthy(fixnump(head(loc)))
              ? (
                al_truthy(fixnump(tail(loc)))
                  ? (
                    (head(loc) >= 0n)
                      ? (
                        (head(loc) < al_len(bvecs))
                          ? (() => {
                            const iv = al_at(bvecs, head(loc));
                            return (
                              (tail(loc) >= 0n)
                                ? (
                                  (tail(loc) < al_len(iv))
                                    ? (() => {
                                      const dn = xavA64AirConstDataNm(al_at(iv, tail(loc)));
                                      return (al_bool((!(al_equal(dn, "")))) && al_bool(fv.has(dn)));
                                    })()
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
      );
      const nv = ((!al_truthy(ok)) ? -1n : (acc.has(lbl) ? (((acc.get(lbl) ?? null) === 256n) ? 256n : -1n) : 256n));
      return xavA64ScanFxvFn(tail(insts), al_wrap((idx + 1n)), entries, bvecs, fv, mapPut(acc, lbl, nv));
    } else {
      return xavA64ScanFxvFn(tail(insts), al_wrap((idx + 1n)), entries, bvecs, fv, acc);
    }
  }
}

/** Walk `fents` collecting all-fixnum `"xq_*"` quote labels from `-v2` `imap` + `lmod` `(data ... vec #(...))`. */
// local
/** @param {readonly unknown[]} fents @param {XaiStrSet} fv @param {ReadonlyMap<unknown, unknown>} fmap @param {XaiStrIntMap} acc @returns {XaiStrIntMap} */
function xavA64FxvLoop(fents, fv, fmap, acc) {
  if ((fents === null)) {
    return acc;
  } else {
    const fe = head(fents);
    if (((!pairp(fe)) ||
      (!(xavListLen(fe) === 7n)) ||
      (!(pairp(nth(4n, fe)))) ||
      (!(al_truthy(xavA64InstsHasXqP(nth(4n, fe))))))) {
      return xavA64FxvLoop(tail(fents), fv, fmap, acc);
    } else {
      const ev = nth(6n, fe);
      const sec = (
        (pairp(ev) && pairp(tail(ev)) && pairp(tail(tail(ev))))
          ? xavListFold(
            ((a, x) => {
              if (((a === null) && pairp(x) && al_equal(xavAirId(head(x)), "csp-v1"))) {
                return x;
              } else {
                return a;
              }
            }),
            null,
            tail(tail(ev))
          )
          : null
      );
      const im = ((pairp(sec) && (xavListLen(sec) >= 4n)) ? nth(3n, sec) : null);
      const fnf = ((pairp(im) && pairp(tail(im))) ? nth(1n, im) : null);
      const afn = (
        (pairp(fnf) && al_equal(xavAirId(head(fnf)), "fn") && pairp(tail(fnf)))
          ? al_map_get_or(fmap, xavAirId(nth(1n, fnf)), null)
          : null
      );
      if ((afn === null)) {
        return xavA64FxvLoop(tail(fents), fv, fmap, acc);
      } else {
        return xavA64FxvLoop(tail(fents), fv, fmap, xavA64ScanFxvFn(nth(4n, fe), 0n, tail(tail(im)), xavA64AirFnBvecs(afn), fv, acc));
      }
    }
  }
}

/** Merge verified all-fixnum quote vector labels (bit 8 = `256`) into `lf` from `lmod` + `-v2` `imap` (no-op without `lmod`). */
/** @param {readonly unknown[]} mirFns @param {XaiStrIntMap} lf @returns {XaiStrIntMap} */
function xavA64GcAddFixvecs(mirFns, lmod, lf) {
  if (((lmod === null) || (!pairp(lmod)) || (!pairp(tail(lmod))))) {
    return lf;
  } else {
    const [fv, fmap] = xavA64LmodFixvecs(tail(tail(lmod)), new Map(), new Map());
    if ((al_len(fv) === 0n)) {
      return lf;
    } else {
      const found = xavA64FxvLoop(mirFns, fv, fmap, new Map());
      return al_map_fold(((m, k, v) => {
        if ((v === 256n)) {
          return mapPut(m, k, (al_map_get_or(m, k, 0n) | 256n));
        } else {
          return m;
        }
      }), lf, found);
    }
  }
}

/**
 * Update `sp-off` summary upper bounds `500+d` and `cset` flag-bound `5000` for an `is-ro` function, reading source
 * bounds from pre-write `old-so` and writing into post-delete `new-so`.
 */
/** @param {string} op @param {readonly unknown[]} ins @param {readonly unknown[]} imap @param {bigint} i */
function xavA64SaStepRoUbnd(op, ins, imap, i, oldSo, newSo) {
  const d = ((pairp(tail(ins)) && al_truthy(fixnump(xavI1(ins)))) ? xavI1(ins) : -1n);
  if (((d < 0n) || (d >= 30n))) {
    return newSo;
  } else {
    switch (op) {
      case sym("movz"):
      {
        if (al_equal(xavI3(ins), 0n)) {
          return mapPut(((newSo === null) ? new Map() : newSo), al_wrap((500n + d)), al_wrap((xavI2(ins) + 1n)));
        } else {
          return newSo;
        }
      }
      case sym("mov-rr"):
      {
        const sr = xavI2(ins);
        if (((!(oldSo === null)) &&
          al_truthy(fixnump(sr)) &&
          (sr >= 0n) &&
          (sr < 30n) &&
          oldSo.has(al_wrap((500n + sr))))) {
          return mapPut(((newSo === null) ? new Map() : newSo), al_wrap((500n + d)), (oldSo.get(al_wrap((500n + sr))) ?? null));
        } else {
          return newSo;
        }
      }
      case sym("and-bm"):
      case sym("ubfm"):
      case sym("sbfm"):
      case sym("add-i"):
      {
        const sr = xavI2(ins);
        const sub = (
          ((!(oldSo === null)) && al_truthy(fixnump(sr)) && (sr >= 0n) && (sr < 30n))
            ? al_map_get_or(oldSo, al_wrap((500n + sr)), 0n)
            : 0n
        );
        const ub = xavA64UbndAluVal(op, ins, sub);
        if ((ub > 0n)) {
          return mapPut(((newSo === null) ? new Map() : newSo), al_wrap((500n + d)), ub);
        } else {
          return newSo;
        }
      }
      case sym("ldr-b"):
      case sym("ldur-b"):
      case sym("ldr-rb"):
      {
        return mapPut(((newSo === null) ? new Map() : newSo), al_wrap((500n + d)), 256n);
      }
      case sym("ldr-h"):
      case sym("ldur-h"):
      case sym("ldr-rh"):
      {
        return mapPut(((newSo === null) ? new Map() : newSo), al_wrap((500n + d)), 65536n);
      }
      case sym("cset"):
      {
        const s1 = mapPut(((newSo === null) ? new Map() : newSo), al_wrap((500n + d)), 2n);
        const cc = xavI2(ins);
        if (((al_equal(cc, "cc") || al_equal(cc, "lo") || al_equal(cc, "b")) && (i > 0n))) {
          const p1 = al_at(imap, al_wrap((i - 1n)));
          if ((al_eq(head(p1), sym("cmp-i")) &&
            al_truthy(fixnump(xavI1(p1))) &&
            (xavI1(p1) >= 0n) &&
            (xavI1(p1) < 30n) &&
            (!(xavI1(p1) === d)) &&
            al_truthy(fixnump(xavI2(p1))) &&
            (xavI2(p1) >= 1n) &&
            (xavI2(p1) < 4096n))) {
            return mapPut(mapPut(s1, al_wrap((5000n + d)), (al_wrap((xavI1(p1) << 12n)) | xavI2(p1))), 5030n, 1n);
          } else {
            return s1;
          }
        } else {
          return s1;
        }
      }
      default:
      {
        return newSo;
      }
    }
  }
}

/**
 * Refine `sp-off[500+r]` upper bound on the outgoing edge of `bcond` (including `(add-i t r c) (cmp-i t k)` when `r`
 * already has a non-wrapping bound) or `cbz` (via `5000+d`) for an `is-ro` summary function.
 */
/** @param {readonly unknown[]} sv @param {readonly unknown[]} imap @param {bigint} s @param {bigint} i0 @param {boolean} taken @returns {readonly unknown[]} */
function xavA64SaRefineRoUbnd(sv, imap, s, i0, taken) {
  const ins0 = al_at(imap, i0);
  const op0 = head(ins0);
  const so = al_at(sv, 15n);
  if ((al_eq(op0, sym("cbz")) &&
    (!al_truthy(taken)) &&
    (!(so === null)) &&
    so.has(al_wrap((5000n + xavI1(ins0)))))) {
    const pv = (so.get(al_wrap((5000n + xavI1(ins0)))) ?? null);
    const sr = ((pv >> 12n) & 31n);
    const k = (pv & 4095n);
    const ov = al_map_get_or(so, al_wrap((500n + sr)), 0n);
    if (((ov > 0n) && ((ov & 2147483647n) <= k))) {
      return sv;
    } else {
      return mapPut(sv, 15n, mapPut(so, al_wrap((500n + sr)), k));
    }
  } else if ((al_eq(op0, sym("bcond")) && (i0 >= al_wrap((s + 1n))))) {
    const p1 = al_at(imap, al_wrap((i0 - 1n)));
    const cc = xavI1(ins0);
    if ((al_eq(head(p1), sym("cmp-i")) &&
      al_truthy(fixnump(xavI1(p1))) &&
      (xavI1(p1) >= 0n) &&
      (xavI1(p1) < 30n) &&
      al_truthy(fixnump(xavI2(p1))))) {
      const r = xavI1(p1);
      const k = xavI2(p1);
      const nb = (((!al_truthy(taken)) &&
        (al_equal(cc, "cs") || al_equal(cc, "hs") || al_equal(cc, "ae")) &&
        (k >= 1n)) ? k : (((!al_truthy(taken)) && (al_equal(cc, "hi") || al_equal(cc, "a")) && (k >= 0n)) ? al_wrap((k + 1n)) : ((al_truthy(taken) &&
        (al_equal(cc, "cc") || al_equal(cc, "lo") || al_equal(cc, "b")) &&
        (k >= 1n)) ? k : ((al_truthy(taken) && (al_equal(cc, "ls") || al_equal(cc, "be")) && (k >= 0n)) ? al_wrap((k + 1n)) : 0n))));
      if ((nb <= 0n)) {
        return sv;
      } else {
        const ov = ((so === null) ? 0n : al_map_get_or(so, al_wrap((500n + r)), 0n));
        const so1 = (
          ((ov > 0n) && ((ov & 2147483647n) <= nb))
            ? so
            : mapPut(((so === null) ? new Map() : so), al_wrap((500n + r)), nb)
        );
        const so2 = (
          (i0 >= al_wrap((s + 2n)))
            ? (() => {
              const p2 = al_at(imap, al_wrap((i0 - 2n)));
              if ((al_eq(head(p2), sym("add-i")) &&
                al_equal(xavI1(p2), r) &&
                al_truthy(fixnump(xavI2(p2))) &&
                (xavI2(p2) >= 0n) &&
                (xavI2(p2) < 30n) &&
                (!(xavI2(p2) === r)) &&
                al_truthy(fixnump(xavI3(p2))) &&
                (xavI3(p2) >= 1n) &&
                (xavI3(p2) < nb))) {
                const sr = xavI2(p2);
                const c = xavI3(p2);
                const sub = ((so === null) ? 0n : (al_map_get_or(so, al_wrap((500n + sr)), 0n) & 2147483647n));
                const nb2 = al_wrap((nb - c));
                if (((sub > 0n) && (nb2 < sub))) {
                  return mapPut(so1, al_wrap((500n + sr)), nb2);
                } else {
                  return so1;
                }
              } else {
                return so1;
              }
            })()
            : so1
        );
        if (al_eq(so2, so)) {
          return sv;
        } else {
          return mapPut(sv, 15n, so2);
        }
      }
    } else {
      return sv;
    }
  } else {
    return sv;
  }
}

/**
 * Update `sp-off` across a store instruction `ins`: drop overwritten `x29` alias slots and `4000+off` markers across any
 * overlapping store (via `x29`, `sp`, known alias, or unknown frame alias), and track/invalidate key `380` and `4000+off`.
 */
/** @param {string} op @param {readonly unknown[]} ins @param {bigint} spRel @param {bigint} spm @param {bigint} tcm @param {bigint} p0 @param {bigint} p1 @param {bigint} p2 @param {bigint} p3 @param {bigint} p4 @param {bigint} p5 */
function xavA64SaSpoffStore(op, ins, spRel, spOff, spm, tcm, p0, p1, p2, p3, p4, p5) {
  const so1a = (
    (spOff === null)
      ? null
      : (() => {
        const [isSt, b, lo, hi] = xavA64StoreSpan(ins);
        if ((!al_truthy(isSt))) {
          return spOff;
        } else if ((b === 29n)) {
          return xavA64SpoffInvalSlot(spOff, lo, hi, null);
        } else if (((b === 31n) && (spRel <= 0n))) {
          return xavA64SpoffInvalSlot(spOff, al_wrap((spRel + lo)), al_wrap((spRel + hi)), null);
        } else if (((b >= 0n) && (b < 30n) && spOff.has(b))) {
          const xo = (spOff.get(b) ?? null);
          return xavA64SpoffInvalSlot(spOff, al_wrap((xo + lo)), al_wrap((xo + hi)), null);
        } else if (((b === 31n) || ((b >= 0n) && (b < 30n) && (!((spm & xavBit(b)) === 0n))))) {
          return xavA64SpoffInvalSlot(spOff, 0n, 0n, true);
        } else {
          return spOff;
        }
      })()
  );
  const so1b = (((al_eq(op, sym("stur-x")) || al_eq(op, sym("str-x"))) &&
    al_equal(xavI2(ins), 29n) &&
    (xavI3(ins) < 0n) &&
    al_truthy(fixnump(xavI1(ins))) &&
    al_truthy(xavA64TcmNt5P(tcm, xavI1(ins))) &&
    (!((xavA64PGet(xavI1(ins), p0, p1, p2, p3, p4, p5) & 1024n) === 0n))) ? mapPut(((so1a === null) ? new Map() : so1a), 380n, xavI3(ins)) : ((al_eq(op, sym("stp-off")) &&
    al_equal(xavI3(ins), 29n) &&
    al_truthy(fixnump(xavI4(ins))) &&
    (xavI4(ins) < 0n)) ? xavA64SaGenericSpoff(op, ins, so1a, tcm, p0, p1, p2, p3, p4, p5) : (((!(so1a === null)) &&
    so1a.has(380n) &&
    al_truthy((() => {
      const [isSt, b, lo, hi] = xavA64StoreSpan(ins);
      return (
        al_truthy(isSt)
          ? (
            al_bool((b === 29n)) &&
            (
              al_bool((lo < al_wrap(((so1a.get(380n) ?? null) + 8n)))) &&
              al_bool((hi > (so1a.get(380n) ?? null)))
            )
          )
          : null
      );
    })())) ? mapDel(so1a, 380n) : so1a)));
  if (((al_eq(op, sym("stur-x")) || al_eq(op, sym("str-x"))) &&
    al_equal(xavI2(ins), 29n) &&
    (xavI3(ins) < 0n) &&
    (xavI3(ins) >= -1000n) &&
    al_truthy(fixnump(xavI1(ins))) &&
    (!(spOff === null)))) {
    const k = al_wrap((4000n + xavI3(ins)));
    const v = al_map_get_or(spOff, al_wrap((300n + xavI1(ins))), 0n);
    if (al_truthy(xavA64RoMarkP(v))) {
      return mapPut(mapPut(((so1b === null) ? new Map() : so1b), k, v), 4000n, 1n);
    } else if (((!(so1b === null)) && so1b.has(k))) {
      return mapDel(so1b, k);
    } else {
      return so1b;
    }
  } else if ((al_eq(op, sym("stp-off")) &&
    al_equal(xavI3(ins), 29n) &&
    al_truthy(fixnump(xavI4(ins))) &&
    (xavI4(ins) < 0n) &&
    (xavI4(ins) >= -125n) &&
    (!(spOff === null)))) {
    const o1 = al_wrap((8n * xavI4(ins)));
    const o2 = al_wrap((o1 + 8n));
    const k1 = al_wrap((4000n + o1));
    const k2 = al_wrap((4000n + o2));
    const r1 = xavI1(ins);
    const r2 = xavI2(ins);
    const v1 = (al_truthy(fixnump(r1)) ? al_map_get_or(spOff, al_wrap((300n + r1)), 0n) : 0n);
    const v2 = (al_truthy(fixnump(r2)) ? al_map_get_or(spOff, al_wrap((300n + r2)), 0n) : 0n);
    const s1 = (al_truthy(xavA64RoMarkP(v1)) ? mapPut(mapPut(((so1b === null) ? new Map() : so1b), k1, v1), 4000n, 1n) : (((!(so1b === null)) && so1b.has(k1)) ? mapDel(so1b, k1) : so1b));
    if (al_truthy(xavA64RoMarkP(v2))) {
      return mapPut(mapPut(((s1 === null) ? new Map() : s1), k2, v2), 4000n, 1n);
    } else if (((!(s1 === null)) && s1.has(k2))) {
      return mapDel(s1, k2);
    } else {
      return s1;
    }
  } else {
    return so1b;
  }
}

/** Push unvisited names `ns` present in `cfgm` onto FIFO tail `qb` and `seen`. */
// local
/** @param {readonly unknown[]} ns @param {ReadonlyMap<unknown, unknown>} cfgm @param {readonly unknown[]} qb @param {XaiStrSet} seen @returns {[readonly unknown[], XaiStrSet]} */
function xavA64SaBfsEnq(ns, cfgm, qb, seen) {
  if ((ns === null)) {
    return [qb, seen];
  } else {
    const c = head(ns);
    if (((!stringp(c)) || seen.has(c) || (!cfgm.has(c)))) {
      return xavA64SaBfsEnq(tail(ns), cfgm, qb, seen);
    } else {
      return xavA64SaBfsEnq(tail(ns), cfgm, cons(c, qb), mapPut(seen, c, true));
    }
  }
}

/**
 * Upward call-graph BFS computing every function that can generate or transitively return static-label taint (`can-gen`),
 * propagating through `icall-ls` once any `ataken` closure (or external closure) can generate taint.
 */
// local
/** @param {readonly unknown[]} qf @param {readonly unknown[]} qb @param {ReadonlyMap<unknown, unknown>} callers @param {ReadonlyMap<unknown, unknown>} cfgm @param {ReadonlyMap<unknown, unknown>} ataken @param {readonly unknown[]} icallLs @param {boolean} icDone @param {XaiStrSet} seen @returns {XaiStrSet} */
function xavA64SaCangenBfs(qf, qb, callers, cfgm, ataken, icallLs, icDone, seen) {
  if (((qf === null) && (qb === null))) {
    return seen;
  } else if ((qf === null)) {
    return xavA64SaCangenBfs(reverse(qb), null, callers, cfgm, ataken, icallLs, icDone, seen);
  } else {
    const u = head(qf);
    const trig = (al_bool((!al_truthy(icDone))) && (al_bool((al_len(ataken) === 0n)) || al_bool(ataken.has(u))));
    const [qb1, s1] = xavA64SaBfsEnq(al_map_get_or(callers, u, null), cfgm, qb, seen);
    const [qb2, s2] = ((al_truthy(trig) && pairp(icallLs)) ? xavA64SaBfsEnq(icallLs, cfgm, qb1, s1) : [qb1, s1]);
    return xavA64SaCangenBfs(tail(qf), qb2, callers, cfgm, ataken, icallLs, (al_truthy(icDone) ? icDone : trig), s2);
  }
}

/**
 * Downward call-graph BFS from `can-gen` computing every function reachable from a taint generator (`can-gen U can-recv`),
 * including all `ataken` closures when an indirect call site is reachable.
 */
// local
/** @param {readonly unknown[]} qf @param {readonly unknown[]} qb @param {ReadonlyMap<unknown, unknown>} cfgm @param {XaiStrSet} icalls @param {readonly unknown[]} atLs @param {boolean} atDone @param {XaiStrSet} seen @returns {XaiStrSet} */
function xavA64SaNeedBfs(qf, qb, cfgm, icalls, atLs, atDone, seen) {
  if (((qf === null) && (qb === null))) {
    return seen;
  } else if ((qf === null)) {
    return xavA64SaNeedBfs(reverse(qb), null, cfgm, icalls, atLs, atDone, seen);
  } else {
    const u = head(qf);
    const cfg = al_map_get_or(cfgm, u, null);
    const trig = (al_bool((!al_truthy(atDone))) && al_bool(icalls.has(u)));
    const [qb1, s1] = (pairp(cfg) ? xavA64SaBfsEnq(nth(6n, cfg), cfgm, qb, seen) : [qb, seen]);
    const [qb2, s2] = ((al_truthy(trig) && pairp(atLs)) ? xavA64SaBfsEnq(atLs, cfgm, qb1, s1) : [qb1, s1]);
    return xavA64SaNeedBfs(tail(qf), qb2, cfgm, icalls, atLs, (al_truthy(atDone) ? atDone : trig), s2);
  }
}

/**
 * Filter callee-first `order` to only functions that can generate or receive static-label taint (`can-gen U can-recv`),
 * returning `(values pruned-order need-set)`.
 */
/** @param {readonly unknown[]} order @param {readonly unknown[]} adrFns @param {ReadonlyMap<unknown, unknown>} callers @param {ReadonlyMap<unknown, unknown>} cfgm @param {XaiStrSet} icalls @param {readonly unknown[]} icallLs @param {ReadonlyMap<unknown, unknown>} ataken @param {boolean} extClo @returns {[readonly unknown[], XaiStrSet]} */
function xavA64SaPruneOrder(order, adrFns, callers, cfgm, icalls, icallLs, ataken, extClo) {
  const seeds0 = (al_truthy(extClo) ? append(icallLs, adrFns) : adrFns);
  const cg0 = xavListFold(
    ((m, nm) => {
      return mapPut(m, nm, true);
    }),
    new Map(),
    seeds0
  );
  const cangen = xavA64SaCangenBfs(mapKeys(cg0), null, callers, cfgm, ataken, icallLs, extClo, cg0);
  const need = xavA64SaNeedBfs(mapKeys(cangen), null, cfgm, icalls, mapKeys(ataken), null, cangen);
  return [reverse(
    xavListFold(
      ((acc, nm) => {
        if (need.has(nm)) {
          return cons(nm, acc);
        } else {
          return acc;
        }
      }),
      null,
      order
    )
  ), need];
}

/**
 * Extract exact 48-bit constant materialized into register `rc` immediately before `imap[cmp-i]` (`movz` or `movz`+`movk`),
 * or `-281474976710657` if absent.
 */
/** @param {readonly unknown[]} imap @param {bigint} s @param {bigint} cmpI @param {bigint} rc @returns {bigint} */
function xavA64SaImmBefore(imap, s, cmpI, rc) {
  if ((cmpI <= s)) {
    return -281474976710657n;
  } else {
    const p1 = al_at(imap, al_wrap((cmpI - 1n)));
    if ((al_eq(head(p1), sym("movz")) && al_equal(xavI1(p1), rc) && (xavI3(p1) <= 2n))) {
      return al_wrap((xavI2(p1) << (al_wrap((xavI3(p1) * 16n)) & 63n)));
    } else if ((al_eq(head(p1), sym("movk")) &&
      al_equal(xavI1(p1), rc) &&
      (xavI3(p1) <= 2n) &&
      (cmpI >= al_wrap((s + 2n))))) {
      const p2 = al_at(imap, al_wrap((cmpI - 2n)));
      if ((al_eq(head(p2), sym("movz")) && al_equal(xavI1(p2), rc) && (xavI3(p2) <= 2n))) {
        const lo = al_wrap((xavI2(p2) << (al_wrap((xavI3(p2) * 16n)) & 63n)));
        const hw = xavI3(p1);
        return ((lo & (al_wrap((65535n << (al_wrap((hw * 16n)) & 63n))) ^ 281474976710655n)) | al_wrap((xavI2(p1) << (al_wrap((hw * 16n)) & 63n))));
      } else {
        return -281474976710657n;
      }
    } else {
      return -281474976710657n;
    }
  }
}

/** Extract the 8-bit union of input bits `0..7` that reached any return lane, TC-out, or store sink in summary `sv`. */
/** @param {readonly unknown[]} sv @returns {bigint} */
function xavA64SaSumUsed8(sv) {
  const g0 = al_at(sv, 1n);
  const g1 = al_at(sv, 2n);
  const f0 = al_at(sv, 3n);
  const f1 = al_at(sv, 4n);
  const m = al_at(sv, 5n);
  const u = ((m & 255n) | (((m >> 10n) & 255n) | ((m >> 20n) & 255n)));
  const u1 = (u | ((g0 & 255n) | (((g0 >> 10n) & 255n) | (((g0 >> 20n) & 255n) | ((g0 >> 30n) & 255n)))));
  const u2 = (u1 | ((g1 & 255n) | (((g1 >> 10n) & 255n) | (((g1 >> 20n) & 255n) | ((g1 >> 30n) & 255n)))));
  const u3 = (u2 | ((f0 & 255n) | (((f0 >> 10n) & 255n) | (((f0 >> 20n) & 255n) | ((f0 >> 30n) & 255n)))));
  return (u3 | ((f1 & 255n) | (((f1 >> 10n) & 255n) | (((f1 >> 20n) & 255n) | ((f1 >> 30n) & 255n)))));
}

/** Exact equality of two 8-element function summaries. */
/** @param {readonly unknown[]} a @param {readonly unknown[]} b @returns {boolean} */
function xavA64SaSumEqP(a, b) {
  return (
    al_bool((al_at(a, 0n) === al_at(b, 0n))) &&
    (
      al_bool((al_at(a, 1n) === al_at(b, 1n))) &&
      (
        al_bool((al_at(a, 2n) === al_at(b, 2n))) &&
        (
          al_bool((al_at(a, 3n) === al_at(b, 3n))) &&
          (
            al_bool((al_at(a, 4n) === al_at(b, 4n))) &&
            (
              al_bool((al_at(a, 5n) === al_at(b, 5n))) &&
              (al_bool((al_at(a, 6n) === al_at(b, 6n))) && al_bool((al_at(a, 7n) === al_at(b, 7n))))
            )
          )
        )
      )
    )
  );
}

/** True when an 8-element function summary is completely empty (all provenance & TC-read words zero). */
/** @param {readonly unknown[]} s @returns {boolean} */
function xavA64SaSumZeroP(s) {
  return (
    al_bool((al_at(s, 0n) === 0n)) &&
    (
      al_bool((al_at(s, 1n) === 0n)) &&
      (
        al_bool((al_at(s, 2n) === 0n)) &&
        (
          al_bool((al_at(s, 3n) === 0n)) &&
          (
            al_bool((al_at(s, 4n) === 0n)) &&
            (al_bool((al_at(s, 5n) === 0n)) && al_bool((al_at(s, 7n) === 0n)))
          )
        )
      )
    )
  );
}

/** Enqueue callers `cs` not yet in `fpfns` onto FIFO tail `qb`. */
// local
/** @param {readonly unknown[]} cs @param {readonly unknown[]} qb @param {XaiStrSet} fpfns @returns {[readonly unknown[], XaiStrSet]} */
function xavA64SaFpEnq(cs, qb, fpfns) {
  if ((cs === null)) {
    return [qb, fpfns];
  } else {
    const c = head(cs);
    if (fpfns.has(c)) {
      return xavA64SaFpEnq(tail(cs), qb, fpfns);
    } else {
      return xavA64SaFpEnq(tail(cs), cons(c, qb), mapPut(fpfns, c, true));
    }
  }
}

/** Transitive backward BFS along `callers` expanding `fpfns` to every function that directly or transitively touches FP. */
/** @param {readonly unknown[]} qf @param {readonly unknown[]} qb @param {ReadonlyMap<unknown, unknown>} callers @param {XaiStrSet} fpfns @returns {XaiStrSet} */
function xavA64SaFpBfs(qf, qb, callers, fpfns) {
  if (((qf === null) && (qb === null))) {
    return fpfns;
  } else if ((qf === null)) {
    return xavA64SaFpBfs(reverse(qb), null, callers, fpfns);
  } else {
    const [qb1, fp1] = xavA64SaFpEnq(al_map_get_or(callers, head(qf), null), qb, fpfns);
    return xavA64SaFpBfs(tail(qf), qb1, callers, fp1);
  }
}

/** Enqueue every name in `ns` that is in `cfgm` and not yet in `inq` onto FIFO tail `qb`. */
/** @param {readonly unknown[]} ns @param {ReadonlyMap<unknown, unknown>} cfgm @param {readonly unknown[]} qb @param {XaiStrSet} inq @returns {[readonly unknown[], XaiStrSet]} */
function xavA64SaWlEnq(ns, cfgm, qb, inq) {
  if ((ns === null)) {
    return [qb, inq];
  } else {
    const c = head(ns);
    if ((inq.has(c) || (!cfgm.has(c)))) {
      return xavA64SaWlEnq(tail(ns), cfgm, qb, inq);
    } else {
      return xavA64SaWlEnq(tail(ns), cfgm, cons(c, qb), mapPut(inq, c, true));
    }
  }
}

/** True when `xav-a64-step-mv-flags` must run for `ins` given `f0b`, `is-call`, and `ctx`. */
/** @param {readonly unknown[]} ins @param {bigint} f0b @param {boolean} isCall @param {readonly unknown[]} ctx @returns {boolean} */
function xavA64MvFlagsActiveP(op, ins, f0b, isCall, ctx) {
  return (
    (!((f0b & 65536n) === 0n))
      ? true
      : al_or(
        (
          al_truthy(al_at(ctx, 7n))
            ? (
              al_truthy(isCall)
                ? isCall
                : ((al_eq(op, sym("str-x")) || al_eq(op, sym("stur-x"))) && al_equal(xavI2(ins), 28n))
            )
            : null
        ),
        () => (
          al_truthy(al_at(ctx, 8n))
            ? (
              al_truthy(isCall)
                ? isCall
                : (
                  al_eq(op, sym("ldp-post")) ||
                  (
                    ((al_eq(op, sym("str-x")) || al_eq(op, sym("stur-x"))) && al_equal(xavI2(ins), 28n)) ||
                    (
                      (
                        (al_eq(op, sym("ldr-x")) || al_eq(op, sym("ldur-x"))) &&
                        (al_equal(xavI2(ins), 29n) && al_equal(xavI3(ins), 0n))
                      ) ||
                      al_bool((((f0b >> 10n) & 31n) < 30n))
                    )
                  )
                )
            )
            : null
        )
      )
  );
}

/** True when a key `k` of word map `m` with a bit of `bit` set overlaps the byte span `[lo, hi)` (an unordered map-fold). */
/** @param {XaiIntIntMap} m @param {bigint} lo @param {bigint} hi @param {bigint} bit @returns {boolean} */
function xavA64WordBitOverlapP(m, lo, hi, bit) {
  return (
    (al_len(m) > 0n)
      ? al_map_fold(((acc, k, v) => {
        return (
          al_truthy(acc)
            ? acc
            : (al_bool((k < hi)) && (al_bool((al_wrap((k + 8n)) > lo)) && al_bool((!((v & bit) === 0n)))))
        );
      }), null, m)
      : null
  );
}

/** Return the byte width read by GPR or FP/SIMD load `op` (a pair counts both registers), or 0 for any other op. */
/** @returns {bigint} */
function xavA64LoadWidth(op) {
  switch (op) {
    case sym("ldr-x"):
    case sym("ldur-x"):
    case sym("ldar-x"):
    case sym("ldaxr-x"):
    case sym("ldr-d"):
    case sym("ldur-d"):
    case sym("ldr-rx"):
    case sym("ldr-rd"):
    {
      return 8n;
    }
    case sym("ldr-w"):
    case sym("ldur-w"):
    case sym("ldrsw-x"):
    case sym("ldursw-x"):
    case sym("ldar-w"):
    case sym("ldaxr-w"):
    case sym("ldr-s"):
    case sym("ldur-s"):
    case sym("ldr-rw"):
    case sym("ldrsw-rx"):
    case sym("ldr-rs"):
    {
      return 4n;
    }
    case sym("ldr-h"):
    case sym("ldur-h"):
    case sym("ldrsh-x"):
    case sym("ldursh-x"):
    case sym("ldar-h"):
    case sym("ldaxr-h"):
    case sym("ldr-rh"):
    case sym("ldrsh-rx"):
    {
      return 2n;
    }
    case sym("ldr-b"):
    case sym("ldur-b"):
    case sym("ldrsb-x"):
    case sym("ldursb-x"):
    case sym("ldar-b"):
    case sym("ldaxr-b"):
    case sym("ldr-rb"):
    case sym("ldrsb-rx"):
    {
      return 1n;
    }
    case sym("ldr-q"):
    case sym("ldur-q"):
    case sym("ldr-rq"):
    case sym("ldp-off"):
    case sym("ldp-post"):
    case sym("ldp-d-off"):
    {
      return 16n;
    }
    case sym("ldp-q-off"):
    {
      return 32n;
    }
    default:
    {
      return 0n;
    }
  }
}

/** Return the immediate byte offset of a non-register-offset load `ins` (0 for `ldar`/`ldaxr`/`ldp-post`). */
/** @param {readonly unknown[]} ins @returns {bigint} */
function xavA64LoadOff(ins) {
  switch (head(ins)) {
    case sym("ldp-off"):
    case sym("ldp-d-off"):
    {
      return al_wrap((8n * xavI4(ins)));
    }
    case sym("ldp-q-off"):
    {
      return al_wrap((16n * xavI4(ins)));
    }
    case sym("ldp-post"):
    case sym("ldar-x"):
    case sym("ldar-w"):
    case sym("ldar-h"):
    case sym("ldar-b"):
    case sym("ldaxr-x"):
    case sym("ldaxr-w"):
    case sym("ldaxr-h"):
    case sym("ldaxr-b"):
    {
      return 0n;
    }
    default:
    {
      return xavI3(ins);
    }
  }
}

/**
 * Marker value in `consts` (slot 13) of a register holding a local code label address from `adr-lbl` (a catch
 * handler); a far-negative fixnum, so arithmetic with it never yields an accepted offset or size.
 */
/** @returns {bigint} */
function xavA64CodeLblMark() {
  return -1152921504606846975n;
}

/**
 * True when register rt may be stored into catch record field f (byte offset): 0 the previous catch top (catch-top
 * provenance), 8 the frame pointer x29, 16 a stack pointer, 24 a local code label (the handler).
 */
/** @param {bigint} rt @param {bigint} f @param {readonly unknown[]} st @returns {boolean} */
function xavA64CrecFieldOkP(rt, f, st) {
  if ((f === 0n)) {
    return (al_bool((rt < 31n)) && al_bool((!((al_at(st, 17n) & xavBit(rt)) === 0n))));
  } else if ((f === 8n)) {
    return al_bool((rt === 29n));
  } else if ((f === 16n)) {
    return al_bool((al_at(st, 15n)).has(rt));
  } else if ((f === 24n)) {
    return (
      al_bool((al_at(st, 13n)).has(rt)) &&
      al_bool((((al_at(st, 13n)).get(rt) ?? null) === xavA64CodeLblMark()))
    );
  } else {
    return null;
  }
}

/**
 * True when store ins writes catch record fields from field offset f only with verified values: one `str-x` field,
 * or an `stp-off` pair ({previous top, x29} at field 0 or {sp, handler} at field 16).
 */
/** @param {readonly unknown[]} ins @param {bigint} f @param {readonly unknown[]} st @returns {boolean} */
function xavA64CrecStoreOkP(ins, f, st) {
  if (al_eq(head(ins), sym("str-x"))) {
    return xavA64CrecFieldOkP(xavI1(ins), f, st);
  } else if (al_eq(head(ins), sym("stp-off"))) {
    return al_or(
      (
        (f === 0n)
          ? (
            al_truthy(xavA64CrecFieldOkP(xavI1(ins), 0n, st))
              ? xavA64CrecFieldOkP(xavI2(ins), 8n, st)
              : null
          )
          : null
      ),
      () => (
        (f === 16n)
          ? (
            al_truthy(xavA64CrecFieldOkP(xavI1(ins), 16n, st))
              ? xavA64CrecFieldOkP(xavI2(ins), 24n, st)
              : null
          )
          : null
      )
    );
  } else {
    return null;
  }
}

/**
 * True when a store to the catch top [x28 + 208] installs a verified catch record, restores a previous catch top or
 * installs the TC initial catch frame (x28 + 8704).
 */
/** @param {readonly unknown[]} ins @param {readonly unknown[]} st @returns {boolean} */
function xavA64CatchTopSrcOkP(ins, st) {
  const rt = xavI1(ins);
  return (
    al_eq(head(ins), sym("str-x")) &&
    (
      al_bool((rt < 31n)) &&
      (
        al_bool((!(((al_at(st, 17n) | al_at(st, 19n)) & xavBit(rt)) === 0n))) ||
        (al_bool((al_at(st, 14n)).has(rt)) && al_bool((((al_at(st, 14n)).get(rt) ?? null) === 8704n)))
      )
    )
  );
}

/**
 * True when storing GPR `rt` to the catch top would install a new record (a verified record or the TC initial catch
 * frame), as opposed to restoring a previous catch top.
 */
/** @param {bigint} rt @param {readonly unknown[]} st @returns {boolean} */
function xavA64CrecInstallSrcP(rt, st) {
  return (
    al_bool((rt < 31n)) &&
    (
      al_bool((!((al_at(st, 19n) & xavBit(rt)) === 0n))) ||
      (al_bool((al_at(st, 14n)).has(rt)) && al_bool((((al_at(st, 14n)).get(rt) ?? null) === 8704n)))
    )
  );
}

