// [Alien pure view (js) | 111 fns, 0 structs | 3 effectful]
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
function al_map_get_or(m, k, d) { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
function al_mod(a, b) { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/**
 * Inline fast-path macro for `xav-amir-step-fpm-fast`: uses precomputed `bare` (`xav-fpm-bare-p fpm`) to avoid
 * redundant `fpm` probes and 10-arg calls on ~85% of instructions.
 */
// macro
function xavAmirStepFpmInline(ins, prevIns, op, rsp, framed, fpm, bare, l2b, rmask, wmask, codeLbls, nhrCs3) {
  return [sym("if"), [sym("and"), bare, [sym("fx="), nhrCs3, 0n], [sym("not"), [sym("or"), [sym("fx="), op, 15n], [sym("fx="), op, 16n], [sym("fx="), op, 53n], [sym("fx="), op, 70n], [sym("fx="), op, 76n], [sym("fx="), op, 148n], [sym("and"), [sym("fx="), op, 1n], [sym("let"), [[sym("_s"), [sym("xav-i2"), ins]]], [sym("or"), [sym("fx="), sym("_s"), 4n], [sym("fx="), sym("_s"), 5n]]]], [sym("and"), [sym("fx="), op, 14n], [sym("let"), [[sym("_b"), [sym("xav-i2"), ins]]], [sym("or"), [sym("fx="), sym("_b"), 4n], [sym("fx="), sym("_b"), 5n]]]], [sym("and"), [sym("not"), [sym("fx="), wmask, 0n]], [sym("not"), [sym("fx="), [sym("fxand"), rmask, 48n], 0n]]]]]], fpm, [sym("xav-amir-step-fpm-fast"), ins, prevIns, rsp, framed, fpm, l2b, rmask, wmask, codeLbls, nhrCs3]];
}

/**
 * Final post-state of `ins` stepped from `st` with the stage fields given, built in ONE allocation with three folds:
 * every GPR holding a local code label or exact label address (fpm keys 36, 37) turns raw (kind 2, no non-fixnum,
 * header, fixnum, untag or `cd.ptr60` proof: a code address is never an Alien value), the unsigned bound step when `sw` bit 32
 * asks for it (xav-ubnd-step-inst), and the closure CFI words when bit 33 does (xav-amir-cfi-words, computed from the
 * demoted kinds; otherwise the CFI slots of `st` carry over); `sw` packs the GPR read (bits 0..15) and write (bits
 * 16..31) masks of `ins`; when its bit 34 is clear, `st` itself if every slot is unchanged.
 */
/** @param {readonly unknown[]} ins @param {XaiAmirSt} st @param {bigint} sw @param {XaiStrIntMap} l2b @param {XaiStrSet} codeLbls @param {bigint} rsp @param {bigint} nslots @param {bigint} flags @param {bigint} amask @param {bigint} r12b @param {bigint} vk @param {XaiRslotsMap} rslots @param {bigint} aux @param {bigint} nfx @param {XaiFpMap} fpm @param {XaiIntIntMap} ubnds @param {bigint} um @param {bigint} cd @returns {XaiAmirSt} */
function xavAmirMkStf(ins, prevIns, st, sw, l2b, codeLbls, rsp, nslots, flags, amask, r12b, vk, rslots, soffs, aux, nfx, fpm, ubnds, um, cd) {
  const opF = head(ins);
  const cd_2 = ((opF === 263n) ? (cd | 144115188075855872n) : ((((opF >= 10n) && (opF <= 13n)) ||
    ((opF >= 22n) && (opF <= 33n)) ||
    (opF === 9n) ||
    (opF === 59n) ||
    (opF === 61n) ||
    (opF === 69n) ||
    (opF === 91n) ||
    (opF === 163n) ||
    (opF === 266n)) ? (cd & (144115188075855872n ^ -1n)) : cd));
  const m = (al_truthy(xavFpmBareP(fpm)) ? 0n : (al_map_get_or(fpm, 36n, 0n) | al_map_get_or(fpm, 37n, 0n)));
  if (((m === 0n) && ((sw & 12884901888n) === 0n))) {
    if ((((sw & 17179869184n) === 0n) &&
      (aux === al_at(st, 8n)) &&
      (vk === al_at(st, 5n)) &&
      (rsp === al_at(st, 0n)) &&
      (flags === al_at(st, 2n)) &&
      al_eq(fpm, al_at(st, 10n)) &&
      al_eq(rslots, al_at(st, 6n)) &&
      (cd_2 === al_at(st, 13n)) &&
      (amask === al_at(st, 3n)) &&
      (r12b === al_at(st, 4n)) &&
      (nfx === al_at(st, 9n)) &&
      (nslots === al_at(st, 1n)) &&
      al_eq(soffs, al_at(st, 7n)) &&
      al_eq(ubnds, al_at(st, 11n)) &&
      (um === al_at(st, 12n)))) {
      return st;
    } else {
      return [
        rsp,
        nslots,
        flags,
        amask,
        r12b,
        vk,
        rslots,
        soffs,
        aux,
        nfx,
        fpm,
        ubnds,
        um,
        cd_2,
        al_at(st, 14n),
        al_at(st, 15n),
        al_at(st, 16n),
        al_at(st, 17n)
      ];
    }
  } else {
    const keep = ((m ^ 65535n) & 65535n);
    const vk1 = ((m === 0n) ? vk : xavVkClobberMaskLoop(vk, m, 0n));
    const aux1 = ((m === 0n) ? aux : xavAmirPackAux((aux & keep), ((aux >> 16n) & keep), ((aux >> 32n) & keep)));
    const nfx1 = ((m === 0n) ? nfx : xavNfxClrMask(nfx, m));
    const cd1 = ((m === 0n) ? cd_2 : xavCdClrPtr60(cd_2, m));
    const [ub1, um1] = (((sw & 4294967296n) === 0n) ? [ubnds, um] : xavUbndStepInst(ins, ubnds, um));
    const [a, b, cm, ce] = (
  ((sw & 8589934592n) === 0n)
    ? [al_at(st, 14n), al_at(st, 15n), al_at(st, 16n), al_at(st, 17n)]
    : xavAmirCfiWords(ins, prevIns, st, sw, ((aux1 >> 16n) & 65535n), vk1, l2b, codeLbls)
);
    if ((((sw & 17179869184n) === 0n) &&
      (aux1 === al_at(st, 8n)) &&
      (vk1 === al_at(st, 5n)) &&
      (a === al_at(st, 14n)) &&
      (b === al_at(st, 15n)) &&
      (rsp === al_at(st, 0n)) &&
      (flags === al_at(st, 2n)) &&
      al_eq(fpm, al_at(st, 10n)) &&
      al_eq(rslots, al_at(st, 6n)) &&
      al_eq(cm, al_at(st, 16n)) &&
      (cd1 === al_at(st, 13n)) &&
      (amask === al_at(st, 3n)) &&
      (r12b === al_at(st, 4n)) &&
      (nfx1 === al_at(st, 9n)) &&
      (nslots === al_at(st, 1n)) &&
      al_eq(soffs, al_at(st, 7n)) &&
      al_eq(ub1, al_at(st, 11n)) &&
      (um1 === al_at(st, 12n)) &&
      (ce === al_at(st, 17n)))) {
      return st;
    } else {
      return [rsp, nslots, flags, amask, r12b, vk1, rslots, soffs, aux1, nfx1, fpm, ub1, um1, cd1, a, b, cm, ce];
    }
  }
}

/**
 * xav-amir-mk-stf over the stage fields of a state `nst` (a stage that kept `st` or built `nst` with xav-amir-mk-st),
 * reusing `st` when nothing changed.
 */
/** @param {readonly unknown[]} ins @param {XaiAmirSt} st @param {bigint} sw @param {XaiStrIntMap} l2b @param {XaiStrSet} codeLbls @param {XaiAmirSt} nst @returns {XaiAmirSt} */
function xavAmirStFin(ins, prevIns, st, sw, l2b, codeLbls, nst) {
  return xavAmirMkStf(ins, prevIns, st, (sw & -17179869185n), l2b, codeLbls, al_at(nst, 0n), al_at(nst, 1n), al_at(nst, 2n), al_at(nst, 3n), al_at(nst, 4n), al_at(nst, 5n), al_at(nst, 6n), al_at(nst, 7n), al_at(nst, 8n), al_at(nst, 9n), al_at(nst, 10n), al_at(nst, 11n), al_at(nst, 12n), al_at(nst, 13n));
}

/**
 * Compute updated `fpm` across one instruction, bypassing all 5 provenance/label helpers in O(1) when `fpm` is empty
 * but for key 40 and `ins` cannot introduce a frame, TC, code-label, or no-heap-regs entry.
 */
// local
/** @param {readonly unknown[]} ins @param {bigint} rsp @param {boolean} framed @param {XaiFpMap} fpm @param {XaiStrIntMap} l2b @param {bigint} rmask @param {bigint} wmask @param {XaiStrSet} codeLbls @param {bigint} nhrCs3 @returns {XaiFpMap} */
function xavAmirStepFpmFast(ins, prevIns, rsp, framed, fpm, l2b, rmask, wmask, codeLbls, nhrCs3) {
  const op = head(ins);
  if ((al_truthy(xavFpmBareP(fpm)) &&
    (nhrCs3 === 0n) &&
    (!((op === 15n) ||
      (op === 16n) ||
      (op === 53n) ||
      (op === 70n) ||
      (op === 76n) ||
      (op === 148n) ||
      ((op === 1n) &&
        al_truthy((() => {
          const s = xavI2(ins);
          return (al_bool((s === 4n)) || al_bool((s === 5n)));
        })())) ||
      ((op === 14n) &&
        al_truthy((() => {
          const b = xavI2(ins);
          return (al_bool((b === 4n)) || al_bool((b === 5n)));
        })())) ||
      ((!(wmask === 0n)) && (!((rmask & 48n) === 0n))))))) {
    return fpm;
  } else {
    const fpm0 = xavAmirLlblStep(
      ins,
      prevIns,
      fpm,
      xavAmirCstackStep(
        ins,
        fpm,
        xavAmirCslotFillStep(
          ins,
          prevIns,
          rsp,
          fpm,
          xavStepFpm(ins, rsp, framed, xavAmirPairFpm(ins, prevIns, fpm), rmask, wmask)
        )
      ),
      l2b,
      rmask,
      wmask,
      codeLbls
    );
    if ((!(nhrCs3 === 0n))) {
      return mapPut(fpm0, 39n, nhrCs3);
    } else if (((al_len(fpm0) > 0n) && fpm0.has(39n))) {
      return mapDel(fpm0, 39n);
    } else {
      return fpm0;
    }
  }
}

/**
 * True when a register of an XMM SIB load (196 / 197 / 210; base `b`, index `i`) carries a frame, thread-context or local
 * code label mark: the load, at an offset no pass can bound, could move a protected word into an XMM register, which
 * no mark follows (op 95's XMM escape checks, for an unknown offset).
 */
/** @param {XaiFpMap} fpm @param {bigint} rsp @param {boolean} framed @param {bigint} b @param {bigint} i @returns {boolean} */
function xavAmirXidxTaintP(fpm, rsp, framed, b, i) {
  return (
    (!(xavFpBaseEa(b, rsp, framed, fpm) === null))
      ? true
      : (
        (!(xavFpBaseEa(i, rsp, framed, fpm) === null))
          ? true
          : (
            (!(xavFpmTcProv(fpm, b) === null))
              ? true
              : (
                (!(xavFpmTcProv(fpm, i) === null))
                  ? true
                  : al_or(xavAmirLlblRegP(fpm, b), () => xavAmirLlblRegP(fpm, i))
              )
          )
      )
  );
}

/** Return incoming Tier-2 stack-argument byte count for `fn-name` from `rt-tbls` slot 15 (0 when absent). */
// local
/** @param {unknown} rtTbls @param {string} fnName @returns {bigint} */
function xavAmirFnT2InB(rtTbls, fnName) {
  if ((vecp(rtTbls) && (al_len(rtTbls) >= 22n))) {
    return al_at(rtTbls, 20n);
  } else {
    const m = xavRtTbl(rtTbls, 15n, null);
    if (((!(m === null)) && m.has(fnName))) {
      return (m.get(fnName) ?? null);
    } else {
      return 0n;
    }
  }
}

/**
 * True when load `ins` (GPR, XMM or SIB; `mkind`, `base`, `disp`, `width` from xav-amir-mem-info) may read a saved
 * frame link, a stack address that no frame map follows: the own saved rbp `[entry-8, entry)` while rbp is saved, any
 * word of the caller's frame above the return address outside the verified `[8, 8 + t2-in-b)` Tier-2 incoming
 * stack-argument window (it holds the caller's saved rbp, and a runtime caller's frame may hold any stack address), or
 * either through a frame address of unknown offset or a SIB frame base or index.
 */
// local
/** @param {readonly unknown[]} ins @param {bigint} mkind @param {bigint} base @param {bigint} disp @param {bigint} width @param {bigint} rsp @param {boolean} framed @param {boolean} rbpSaved @param {XaiFpMap} fpm @param {bigint} t2InB @returns {boolean} */
function xavAmirLinkLoadP(ins, mkind, base, disp, width, rsp, framed, rbpSaved, fpm, t2InB) {
  if ((mkind === 6n)) {
    return (
      al_bool((!(xavFpBaseEa(base, rsp, framed, fpm) === null))) ||
      al_bool((!(xavFpBaseEa(xavI3(ins), rsp, framed, fpm) === null)))
    );
  } else if ((!((mkind === 1n) || (mkind === 2n)))) {
    return null;
  } else {
    const be = xavFpBaseEa(base, rsp, framed, fpm);
    if ((be === null)) {
      return null;
    } else if ((!numberp(be))) {
      return true;
    } else {
      const lo = al_wrap((be + disp));
      const hi = al_wrap((lo + width));
      return (
        ((hi > 8n) && ((lo < 8n) || (hi > al_wrap((8n + t2InB)))))
          ? true
          : (al_truthy(rbpSaved) ? (al_bool((lo < 0n)) && al_bool((hi > -8n))) : null)
      );
    }
  }
}

/**
 * Frame map after `ins` (`f`, from xav-amir-step-fpm-inline) with the frame-link taint: a GPR load or GPR SIB load that
 * may read a saved frame link (xav-amir-link-load-p) makes its destination a frame address of unknown offset, so the
 * loaded word can be neither written through, stored, pushed, passed, returned nor moved into an XMM register.
 */
// local
/** @param {XaiFpMap} f @param {readonly unknown[]} ins @param {bigint} op @param {bigint} mkind @param {bigint} base @param {bigint} disp @param {bigint} width @param {bigint} rsp @param {boolean} framed @param {boolean} rbpSaved @param {XaiFpMap} fpm @param {bigint} t2InB @returns {XaiFpMap} */
function xavAmirLinkTaintFpm(f, ins, op, mkind, base, disp, width, rsp, framed, rbpSaved, fpm, t2InB) {
  if ((((mkind === 1n) || ((mkind === 6n) && (!((op === 196n) || (op === 197n) || (op === 210n))))) &&
    (!(xavI1(ins) === 4n)) &&
    (!(xavI1(ins) === 5n)) &&
    al_truthy(xavAmirLinkLoadP(ins, mkind, base, disp, width, rsp, framed, rbpSaved, fpm, t2InB)))) {
    return mapPut(f, xavI1(ins), sym("raw"));
  } else {
    return f;
  }
}

/**
 * Step one AIR MIR instruction, enforcing CFG, stack balance and R1-R4 invariants: (values ok post-state err), the
 * post-state complete (local code label demotion, and the unsigned bounds and closure CFI words when `need` bits 0
 * and 1 ask for them, all folded into one allocation by xav-amir-mk-stf).
 */
/** @param {readonly unknown[]} ins @param {bigint} prevVk @param {bigint} prevAux @param {bigint} prevNfx @param {XaiAmirSt} st @param {string} fnName @param {bigint} idx @param {boolean} isJtblLast @param {XaiStrIntMap} l2b @param {unknown} rtTbls @param {XaiStrSet} codeLbls @param {bigint} need */
function xavAmirStepInst(ins, prevIns, prevVk, prevAux, prevNfx, st, fnName, idx, metaNgc, isJtblLast, l2b, rtTbls, codeLbls, need) {
  if (((!((al_at(st, 13n) & 144115188075855872n) === 0n)) &&
    al_truthy((() => {
      const op0 = head(ins);
      return (
        al_bool((op0 === 5n)) ||
        (al_bool((op0 === 6n)) || (al_bool((op0 === 76n)) || al_bool((op0 === 140n))))
      );
    })()) &&
    al_truthy((() => {
      const cc0 = xavI1(ins);
      return al_bool((!(al_equal(cc0, "b") || al_equal(cc0, "ae"))));
    })()))) {
    return [null, st, (fnName + "@" + al_str(idx) + ": condition code '" + al_str(xavI1(ins)) + "' reads non-CF flag after bt-rr (op 263)")];
  } else {
    const op = head(ins);
    const rsp = al_at(st, 0n);
    const nslots = al_at(st, 1n);
    const flags = al_at(st, 2n);
    const rslots = al_at(st, 6n);
    const soffs = al_at(st, 7n);
    const fpm = al_at(st, 10n);
    const framed = xavFlagPm(flags, 1n);
    const hasPushi = xavFlagPm(flags, 2n);
    const rbpSaved = xavFlagPm(flags, 4n);
    const [rmask, wmask, _xrm, _xwm] = xavAmirRwMasks(ins);
    const [mkind, base, disp, width] = xavAmirMemInfo(ins);
    const sw = (((rmask & 65535n) | al_wrap(((wmask & 65535n) << 16n))) | (al_wrap(((need & 3n) << 32n)) | 17179869184n));
    const isWr = (al_bool((mkind === 3n)) || (al_bool((mkind === 4n)) || al_bool((mkind === 5n))));
    const isFlt = al_bool((mkind === 5n));
    const isSibWr = al_bool((mkind === 7n));
    const isBd = (al_bool((mkind >= 1n)) && al_bool((mkind <= 5n)));
    const be = ((al_truthy(isBd) || al_truthy(isSibWr)) ? xavFpBaseEa(base, rsp, framed, fpm) : null);
    const fb = numberp(be);
    const fea = (al_truthy(fb) ? al_wrap((be + disp)) : 0n);
    const rbpOff = al_wrap((fea + 8n));
    const rbpEnd = al_wrap((rbpOff + width));
    const gcLo = al_wrap((-8n * al_wrap((nslots + 1n))));
    const nhi = ((xavHi(flags) > nslots) ? xavHi(flags) : nslots);
    const gcHi = al_wrap((-8n * al_wrap((nhi + 1n))));
    const isUncountedCsSave = (
      al_truthy(framed)
        ? (
          al_truthy(hasPushi)
            ? (
              (nslots === 0n)
                ? (
                  (op === 3n)
                    ? (
                      (base === 5n)
                        ? (
                          (disp < 0n)
                            ? (() => {
                              const sreg = xavI3(ins);
                              return (
                                (
                                  al_bool((!(xavAmirCsSavedBit(sreg) === 0n))) &&
                                  (
                                    al_bool((!(al_truthy(xavFlagPm(flags, xavAmirCsSavedBit(sreg)))))) &&
                                    al_bool((!(al_truthy(xavFlagPm(flags, xavAmirCsDirtyBit(sreg))))))
                                  )
                                ) ||
                                (
                                  (al_bool((sreg === 12n)) || al_bool((sreg === 13n))) &&
                                  (
                                    al_bool((disp === xavAmirNhrExpOff(fpm, sreg))) &&
                                    (
                                      al_bool((!(disp === 0n))) &&
                                      (
                                        al_bool((!(al_truthy(xavAmirNhrSavedP(fpm, sreg))))) &&
                                        al_bool((!(al_truthy(xavAmirNhrRegDirtyP(fpm, sreg)))))
                                      )
                                    )
                                  )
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
            )
            : null
        )
        : null
    );
    if (((op === 46n) || (op === 47n) || (op === 48n) || (op === 49n) || (op === 50n))) {
      return [null, st, (fnName + "@" + al_str(idx) + ": data pseudo-op " + al_str(op) + " reached by control flow")];
    } else if (((op === 142n) && al_eq(xavI1(ins), 5n) && al_eq(xavI2(ins), -8n))) {
      const [cok, cst, cerr] = xavAmirCountStore(ins, st, fnName, idx);
      if (al_truthy(cok)) {
        return [true, xavAmirStFin(ins, prevIns, st, sw, l2b, codeLbls, cst), null];
      } else {
        return [null, cst, cerr];
      }
    } else if ((al_truthy(xavFlagPm(flags, 1024n)) &&
      al_truthy(framed) &&
      ((mkind === 1n) || (mkind === 2n) || (op === 72n) || (op === 73n) || (op === 74n)) &&
      al_truthy(fb) &&
      (metaNgc > 0n) &&
      al_truthy(xavAmirUninitGcReadP(rslots, rbpOff, width, metaNgc)))) {
      return [null, st, (fnName + "@" + al_str(idx) + ": read of a GC slot never written or left unscanned across a GC call")];
    } else if ((al_truthy(xavFlagPm(flags, 1024n)) &&
      al_truthy(framed) &&
      (op === 19n) &&
      (metaNgc > 0n) &&
      al_truthy(xavAmirUninitGcReadP(rslots, al_wrap((rsp + 8n)), 8n, metaNgc)))) {
      return [null, st, (fnName + "@" + al_str(idx) + ": read of a GC slot never written or left unscanned across a GC call")];
    } else if ((al_truthy(xavFlagPm(flags, 1024n)) &&
      al_truthy(framed) &&
      (metaNgc > 0n) &&
      (!(xavAmirUncountedGcAddrOff(ins, rsp, framed, fpm, metaNgc, gcLo) === null)))) {
      const loff = xavAmirUncountedGcAddrOff(ins, rsp, framed, fpm, metaNgc, gcLo);
      return [null, st, (fnName + "@" + al_str(idx) + ": address of GC slot [rbp" + al_str(loff) + "] escapes outside the counted window (nslots=" + al_str(nslots) + ")")];
    } else if (((mkind === 2n) && (al_len(fpm) > 0n) && al_truthy(xavFpmTcStackLoadP(fpm, base, disp, width)))) {
      return [null, st, (fnName + "@" + al_str(idx) + ": frame-derived address escapes into an XMM register")];
    } else if (((mkind === 2n) && (al_len(fpm) > 0n) && al_truthy(xavFpmTcPtrLoadP(fpm, base, disp, width)))) {
      return [null, st, (fnName + "@" + al_str(idx) + ": thread-context address escapes into an XMM register")];
    } else if (((mkind === 2n) &&
      (al_len(fpm) > 0n) &&
      (al_truthy(xavAmirLlblRegP(fpm, base)) ||
        al_truthy(xavTcHandlerLoadP(xavFpmTcProv(fpm, base), disp, width))))) {
      return [null, st, (fnName + "@" + al_str(idx) + ": local code label escapes into an XMM register")];
    } else if ((((op === 196n) || (op === 197n) || (op === 210n)) &&
      al_truthy(xavAmirXidxTaintP(fpm, rsp, framed, xavI2(ins), xavI3(ins))))) {
      return [null, st, (fnName + "@" + al_str(idx) + ": frame, thread-context or code-label word escapes into an XMM register")];
    } else if ((al_truthy(isSibWr) && (!(be === null)))) {
      return [null, st, (fnName + "@" + al_str(idx) + ": forbidden SIB store via " + xavRegName(base))];
    } else if ((al_truthy(isSibWr) && (!(xavFpBaseEa(xavI2(ins), rsp, framed, fpm) === null)))) {
      return [null, st, (fnName + "@" + al_str(idx) + ": forbidden SIB store with frame-derived index")];
    } else if ((al_truthy(isBd) && (!al_truthy(framed)) && al_truthy(fb) && (fea < rsp))) {
      return [null, st, (fnName + "@" + al_str(idx) + ": unframed access [" + xavRegName(base) + "+" + al_str(disp) + "] below rsp")];
    } else if ((al_truthy(isBd) &&
      (!al_truthy(framed)) &&
      al_truthy(isWr) &&
      al_truthy(fb) &&
      al_truthy((
        al_truthy(rbpSaved)
          ? al_bool((al_wrap((fea + width)) > -8n))
          : al_bool((al_wrap((fea + width)) > 0n))
      )))) {
      return [null, st, (fnName + "@" + al_str(idx) + ": unframed write overlaps saved rbp/caller frame")];
    } else if ((al_truthy(isBd) && (!al_truthy(framed)) && al_truthy(isWr) && (base === 5n))) {
      return [null, st, (fnName + "@" + al_str(idx) + ": unframed write through caller [rbp+" + al_str(disp) + "]")];
    } else if ((al_truthy(isBd) &&
      (!al_truthy(framed)) &&
      al_truthy(isWr) &&
      al_truthy(fb) &&
      (!(soffs === null)) &&
      al_truthy(xavAmirSoffsOverlapP(soffs, fea, al_wrap((fea + width)))))) {
      return [null, st, (fnName + "@" + al_str(idx) + ": R3/R4 write overwrites saved callee-saved register slot")];
    } else if ((al_truthy(isBd) &&
      (!al_truthy(framed)) &&
      ((mkind === 1n) || (mkind === 2n)) &&
      al_truthy(fb) &&
      (!(soffs === null)) &&
      al_truthy(xavAmirSoffsR1213OverlapP(soffs, fea, al_wrap((fea + width)))))) {
      return [null, st, (fnName + "@" + al_str(idx) + ": R4 violation: unframed read of saved heap-register slot")];
    } else if ((((mkind === 1n) || (mkind === 2n) || (mkind === 6n)) &&
      (!(al_equal(xavAmirNhrStackReadErr(ins, mkind, base, disp, width, be, rsp, framed, rbpSaved, soffs, fpm, rtTbls, fnName), ""))))) {
      return [null, st, (fnName + "@" + al_str(idx) + ": " + xavAmirNhrStackReadErr(ins, mkind, base, disp, width, be, rsp, framed, rbpSaved, soffs, fpm, rtTbls, fnName))];
    } else if ((al_truthy(isWr) && al_eq(be, sym("raw")))) {
      return [null, st, (fnName + "@" + al_str(idx) + ": store through frame-derived address of unknown offset")];
    } else if ((al_truthy(isBd) && al_truthy(framed) && al_truthy(fb) && (fea < rsp))) {
      return [null, st, (fnName + "@" + al_str(idx) + ": frame access below current rsp")];
    } else if ((al_truthy(isBd) && al_truthy(framed) && al_truthy(isWr) && al_truthy(fb) && (rbpEnd > -8n))) {
      return [null, st, (fnName + "@" + al_str(idx) + ": R3/R4 write overlaps protected frame header/retaddr [rbp-8..+inf)")];
    } else if ((al_truthy(isBd) &&
      al_truthy(framed) &&
      al_truthy(isWr) &&
      al_truthy(fb) &&
      (!al_truthy(isUncountedCsSave)) &&
      al_truthy(xavAmirSoffsOverlapP(soffs, rbpOff, rbpEnd)))) {
      return [null, st, (fnName + "@" + al_str(idx) + ": R3/R4 write overwrites saved callee-saved register slot")];
    } else if ((al_truthy(isBd) &&
      al_truthy(framed) &&
      al_truthy(hasPushi) &&
      al_truthy(isFlt) &&
      al_truthy(fb) &&
      (nhi > 0n) &&
      (rbpOff < -8n) &&
      (rbpEnd > gcHi))) {
      return [null, st, (fnName + "@" + al_str(idx) + ": R2 violation: unboxed float/SIMD write overlaps GC-root slots")];
    } else if (((mkind === 2n) &&
      al_truthy(xavAmirLinkLoadP(ins, mkind, base, disp, width, rsp, framed, rbpSaved, fpm, xavAmirFnT2InB(rtTbls, fnName))))) {
      return [null, st, (fnName + "@" + al_str(idx) + ": saved frame link escapes into an XMM register")];
    } else {
      return xavAmirStepRegs(ins, prevIns, prevVk, prevAux, prevNfx, st, fnName, idx, metaNgc, isJtblLast, l2b, rtTbls, codeLbls, rmask, wmask, (mkind | (al_wrap((base << 4n)) | (al_wrap((width << 10n)) | (al_truthy(isUncountedCsSave) ? 65536n : 0n)))), disp, be, sw);
    }
  }
}

/** Lazy escape/TC/label/root-word check stage returning `""` on pass or the exact diagnostic suffix. */
// local
/** @param {readonly unknown[]} ins @param {XaiAmirSt} st @param {XaiStrIntMap} l2b @param {bigint} mkind @param {bigint} base @param {bigint} disp @param {bigint} width @param {boolean} rawMvP @returns {string} */
function xavAmirStepRegsErr(ins, prevIns, st, l2b, mkind, base, disp, width, be, rawMvP) {
  const op = head(ins);
  const rsp = al_at(st, 0n);
  const framed = xavFlagPm(al_at(st, 2n), 1n);
  const vk = al_at(st, 5n);
  const fpm = al_at(st, 10n);
  const fpmNe = al_bool((!al_truthy(xavFpmBareP(fpm))));
  const isBd = (al_bool((mkind >= 1n)) && al_bool((mkind <= 5n)));
  const isWr = (al_bool((mkind === 3n)) || (al_bool((mkind === 4n)) || al_bool((mkind === 5n))));
  const isSibWr = al_bool((mkind === 7n));
  const escErr = xavAmirEscapeErr(ins, rsp, framed, fpm);
  if ((!(al_equal(escErr, "")))) {
    return escErr;
  } else if ((al_truthy(fpmNe) && (!(al_equal(xavAmirTcEscapeErr(ins, fpm), ""))))) {
    return xavAmirTcEscapeErr(ins, fpm);
  } else if ((al_truthy(fpmNe) &&
    al_truthy(isBd) &&
    al_truthy(isWr) &&
    (!(al_equal(xavAmirTcWriteErr(ins, base, disp, width, fpm, xavAmirHlblP(ins, prevIns, l2b)), ""))))) {
    return xavAmirTcWriteErr(ins, base, disp, width, fpm, xavAmirHlblP(ins, prevIns, l2b));
  } else if ((al_truthy(rawMvP) &&
    al_truthy(fpmNe) &&
    al_truthy(isBd) &&
    al_truthy(isWr) &&
    al_truthy((() => {
      const tcbp = xavFpmTcProv(fpm, base);
      return (
        pairp(tcbp) &&
        (
          al_eq(head(tcbp), sym("tcb")) &&
          (
            numberp(tail(tcbp)) &&
            (
              numberp(disp) &&
              (
                al_bool((disp >= -1000000000n)) &&
                (
                  al_bool((disp <= 1000000000n)) &&
                  (
                    al_bool((al_wrap((tail(tcbp) + disp)) < 264n)) &&
                    al_bool((al_wrap((al_wrap((tail(tcbp) + disp)) + width)) > 216n))
                  )
                )
              )
            )
          )
        )
      );
    })()))) {
    return "raw-mv function must not write TC mv-count/mv-marker/mv-roots (216..263) through gs:[0]";
  } else if ((al_truthy(fpmNe) &&
    al_truthy(isSibWr) &&
    ((!(xavFpmTcProv(fpm, base) === null)) || (!(xavFpmTcProv(fpm, xavI2(ins)) === null))))) {
    return "forbidden SIB store into the thread context";
  } else if ((!(al_equal(xavAmirImplicitMemErr(ins, fpm), "")))) {
    return xavAmirImplicitMemErr(ins, fpm);
  } else if (((al_truthy(fpmNe) && al_truthy(isWr) && al_truthy(xavAmirLlblRegP(fpm, base))) ||
    (al_truthy(fpmNe) &&
      al_truthy(isSibWr) &&
      (al_truthy(xavAmirLlblRegP(fpm, base)) || al_truthy(xavAmirLlblRegP(fpm, xavI2(ins))))) ||
    ((op === 17n) && al_truthy(xavAmirCodeRefP(xavI1(ins), l2b))))) {
    return "store through a local code label or jump-table address";
  } else if ((al_truthy(fpmNe) &&
    ((al_truthy(isWr) && al_truthy(xavAmirElblRegP(fpm, base))) ||
      (al_truthy(isSibWr) &&
        (al_truthy(xavAmirElblRegP(fpm, base)) || al_truthy(xavAmirElblRegP(fpm, xavI2(ins)))))))) {
    return "store through a rip-relative label address";
  } else if ((al_truthy(fpmNe) &&
    ((((mkind === 1n) || (mkind === 2n)) && al_truthy(xavAmirElblRegP(fpm, base))) ||
      ((mkind === 6n) &&
        (al_truthy(xavAmirElblRegP(fpm, base)) || al_truthy(xavAmirElblRegP(fpm, xavI3(ins)))))))) {
    return "load through a rip-relative label address";
  } else if ((al_truthy(fpmNe) && (!(al_equal(xavAmirLlblEscapeErr(ins, prevIns, fpm, l2b), ""))))) {
    return xavAmirLlblEscapeErr(ins, prevIns, fpm, l2b);
  } else if ((al_truthy(fpmNe) &&
    al_truthy((() => {
      const tcbp = ((al_truthy(isBd) && al_truthy(isWr)) ? xavFpmTcProv(fpm, base) : null);
      return al_bool((!(al_equal(xavAmirElblEscapeErr(ins, be, tcbp, fpm), ""))));
    })()))) {
    return xavAmirElblEscapeErr(
      ins,
      be,
      ((al_truthy(isBd) && al_truthy(isWr)) ? xavFpmTcProv(fpm, base) : null),
      fpm
    );
  } else if (((op === 71n) || (op === 150n))) {
    return xavAmirRootWordStoreErr(ins, xavI1(ins), 8n, vk);
  } else if ((al_truthy(fpmNe) &&
    al_truthy(isBd) &&
    al_truthy(isWr) &&
    al_truthy((() => {
      const tcbp = xavFpmTcProv(fpm, base);
      return (
        pairp(tcbp) &&
        (
          al_eq(head(tcbp), sym("tcb")) &&
          (
            numberp(tail(tcbp)) &&
            (numberp(disp) && (al_bool((disp >= -1000000000n)) && al_bool((disp <= 1000000000n))))
          )
        )
      );
    })()))) {
    return xavAmirRootWordStoreErr(ins, al_wrap((tail(xavFpmTcProv(fpm, base)) + disp)), width, vk);
  } else {
    return "";
  }
}

/**
 * Path-sensitive read guard for `r12`/`r13` inside `mir-nhr` functions: reading `r12` or `r13` is allowed ONLY
 * in its own save instruction (framed `[rbp-k]` store or compact `push`) or after it has been both saved and
 * written (`dirty == 1`), blocking dead-block push/pop and unsaved/pre-init `r12`/`r13` observation.
 */
// local
/** @param {readonly unknown[]} ins @param {bigint} op @param {bigint} r @param {boolean} framed @param {boolean} rbpSaved @param {bigint} metaNgc @param {bigint} flags @param {XaiFpMap} fpm @param {boolean} isUncountedCsSave @returns {boolean} */
function xavAmirNhrReadOkP(ins, prevIns, op, r, framed, rbpSaved, metaNgc, flags, fpm, soffs, isUncountedCsSave) {
  return al_or(
    (al_truthy(isUncountedCsSave) ? al_bool((xavI3(ins) === r)) : null),
    () => al_or(
      (
        (op === 18n)
          ? (
            (xavI1(ins) === r)
              ? xavAmirCompactPushCsP(r, framed, rbpSaved, metaNgc, flags, fpm, soffs, true)
              : null
          )
          : null
      ),
      () => al_or(
        ((op === 140n) ? ((xavI2(ins) === r) ? xavAmirNhrSavedP(fpm, r) : null) : null),
        () => al_or(
          (
            al_truthy(xavAmirSetccZextP(ins, prevIns))
              ? ((xavI1(ins) === r) ? xavAmirNhrSavedP(fpm, r) : null)
              : null
          ),
          () => al_or(
            (
              ((op === 78n) || (op === 139n))
                ? ((xavI1(ins) === r) ? ((!(xavI2(ins) === r)) ? xavAmirNhrSavedP(fpm, r) : null) : null)
                : null
            ),
            () => al_or(
              (
                al_truthy(xavAmirBsxCmoveP(ins, prevIns))
                  ? ((xavI2(ins) === r) ? xavAmirNhrSavedP(fpm, r) : null)
                  : null
              ),
              () => (
                al_truthy(xavAmirNhrSavedP(fpm, r))
                  ? (
                    al_truthy(xavAmirNhrRegDirtyP(fpm, r))
                      ? al_bool((!(al_truthy(xavAmirNhrRegPartialP(fpm, r)))))
                      : null
                  )
                  : null
              )
            )
          )
        )
      )
    )
  );
}

/**
 * Path-sensitive read guard for `r12`/`r13` inside `mir-nhr` functions: reading `r12` or `r13` is allowed ONLY
 * in its own save instruction, a saved `setcc` (`op 140`, writes bits 0..7 from flags) or its immediately following
 * same-block `movzx-rb` (`op 141`), or after it has been both saved and fully 64-bit written on EVERY path since the
 * save or the last reload from its slot (`dirty == 1, partial == 0`; the caller-bits flag unions at joins).
 */
// local
/** @param {readonly unknown[]} ins @param {XaiAmirSt} st @param {string} fnName @param {bigint} idx @param {unknown} rtTbls @param {bigint} rmask @param {boolean} isUncountedCsSave @returns {string} */
function xavAmirNhrReadErr(ins, prevIns, st, fnName, idx, metaNgc, rtTbls, rmask, isUncountedCsSave) {
  if ((((rmask & 12288n) === 0n) || (!(al_truthy(xavRtInNhrP(rtTbls, fnName)))))) {
    return "";
  } else {
    const op = head(ins);
    const flags = al_at(st, 2n);
    const framed = xavFlagPm(flags, 1n);
    const rbpSaved = xavFlagPm(flags, 4n);
    const fpm = al_at(st, 10n);
    const soffs = al_at(st, 7n);
    const bad12 = (
      al_bool((!((rmask & 4096n) === 0n))) &&
      al_bool((!(al_truthy(xavAmirNhrReadOkP(ins, prevIns, op, 12n, framed, rbpSaved, metaNgc, flags, fpm, soffs, isUncountedCsSave)))))
    );
    const bad13 = (
      al_bool((!((rmask & 8192n) === 0n))) &&
      al_bool((!(al_truthy(xavAmirNhrReadOkP(ins, prevIns, op, 13n, framed, rbpSaved, metaNgc, flags, fpm, soffs, isUncountedCsSave)))))
    );
    if (al_truthy(bad12)) {
      return (fnName + "@" + al_str(idx) + ": R4 violation: read of unsaved/uninitialized heap reg r12 in no-heap-regs function");
    } else if (al_truthy(bad13)) {
      return (fnName + "@" + al_str(idx) + ": R4 violation: read of unsaved/uninitialized heap reg r13 in no-heap-regs function");
    } else {
      return "";
    }
  }
}

/**
 * R4 stack-read guard of a no-heap-regs (mir-nhr) function: its live r12/r13 save slots hold the caller's heap
 * registers and the frame above its return address may hold a borrowing caller's slots, so a load of any width (GPR
 * or XMM) that may read either is refused: at a known frame offset (through rbp, rsp or a frame copy) that touches
 * the caller's frame outside the verified Tier-2 incoming stack-argument window `[8, 8 + t2-in-b)` (the arguments
 * the caller stored, xav-amir-fn-t2-in-b), its saved rbp (the caller's frame address, which no frame map follows) or
 * a live slot, through a frame address of unknown offset, or at a SIB address with a frame base or index. Only the
 * exact restore `(2 12|13 5 <own slot>)` may load a slot (it sets the caller-bits flag, xav-amir-nhr-step-cs). "" or
 * why.
 */
// local
/** @param {readonly unknown[]} ins @param {bigint} mkind @param {bigint} base @param {bigint} disp @param {bigint} width @param {bigint} rsp @param {boolean} framed @param {boolean} rbpSaved @param {XaiFpMap} fpm @param {unknown} rtTbls @param {string} fnName @returns {string} */
function xavAmirNhrStackReadErr(ins, mkind, base, disp, width, be, rsp, framed, rbpSaved, soffs, fpm, rtTbls, fnName) {
  const sib = al_bool((mkind === 6n));
  if ((al_truthy((
      al_truthy(sib)
        ? (
          al_bool((xavFpBaseEa(base, rsp, framed, fpm) === null)) &&
          al_bool((xavFpBaseEa(xavI3(ins), rsp, framed, fpm) === null))
        )
        : al_bool((be === null))
    )) ||
    (!(al_truthy(xavRtInNhrP(rtTbls, fnName)))))) {
    return "";
  } else if (al_truthy(sib)) {
    return "R4 violation: SIB load through a frame register in no-heap-regs function";
  } else if ((!numberp(be))) {
    return "R4 violation: load through a frame address of unknown offset in no-heap-regs function";
  } else {
    const fea = al_wrap((be + disp));
    const lo = (al_truthy(framed) ? al_wrap((fea + 8n)) : fea);
    if (((al_wrap((fea + width)) > 8n) &&
      ((fea < 8n) || (al_wrap((fea + width)) > al_wrap((8n + xavAmirFnT2InB(rtTbls, fnName))))))) {
      return "R4 violation: no-heap-regs function reads its caller's frame";
    } else if ((al_truthy(xavAmirSoffsR1213OverlapP(soffs, lo, al_wrap((lo + width)))) &&
      (!((head(ins) === 2n) &&
        (base === 5n) &&
        al_truthy((() => {
          const d = xavI1(ins);
          return (
            (al_bool((d === 12n)) && al_bool((disp === al_at(soffs, 1n)))) ||
            (al_bool((d === 13n)) && al_bool((disp === al_at(soffs, 2n))))
          );
        })()))) &&
      (!(al_truthy(xavAmirNhrLaneLoadP(ins, soffs, lo)))))) {
      return "R4 violation: read of saved heap-register slot in no-heap-regs function";
    } else if ((al_truthy(rbpSaved) && (fea < 0n) && (al_wrap((fea + width)) > -8n))) {
      return "R4 violation: no-heap-regs function reads its saved rbp";
    } else {
      return "";
    }
  }
}

/**
 * True when GPR qword load `ins` at slot-relative `lo` reaches a live r12/r13 save slot (`soffs`) only past its first
 * byte, the shape of the x64 v.extract-mem lane over-read: xav-amir-stack-read-err then admits it only when the next
 * `shl` discards every slot byte (xav-amir-nhr-slot-lane-err).
 */
// local
/** @param {readonly unknown[]} ins @param {bigint} lo @returns {boolean} */
function xavAmirNhrLaneLoadP(ins, soffs, lo) {
  return (
    al_bool((head(ins) === 2n)) &&
    al_bool((!(al_truthy(xavAmirSoffsR1213OverlapP(soffs, lo, al_wrap((lo + 1n)))))))
  );
}

/**
 * "" or why GPR qword load `ins` (entry-relative `a`, index `idx` of `imap`) of no-heap-regs function `fn-name` may
 * keep a byte of a live r12/r13 save slot (state `st`, xav-amir-nhr-lane-load-p): the slot bytes must all be shifted
 * out at once by the lane idiom of xav-amir-us-shift-out-p, as the unwritten bytes of the same over-read are.
 */
// local
/** @param {readonly unknown[]} ins @param {XaiAmirSt} st @param {bigint} a @param {XaiInstVec} imap @param {bigint} idx @param {unknown} rtTbls @param {string} fnName @returns {string} */
function xavAmirNhrSlotLaneErr(ins, st, a, imap, idx, rtTbls, fnName) {
  const soffs = al_at(st, 7n);
  const k = (al_truthy(xavFlagPm(al_at(st, 2n), 1n)) ? 8n : 0n);
  const inNhr = xavRtInNhrP(rtTbls, fnName);
  if (((soffs === null) ||
    (!al_truthy(inNhr)) ||
    (!(al_truthy(xavAmirNhrLaneLoadP(ins, soffs, al_wrap((a + k)))))) ||
    (!(al_truthy(xavAmirSoffsR1213OverlapP(soffs, al_wrap((a + k)), al_wrap((a + al_wrap((k + 8n)))))))))) {
    return "";
  } else {
    const o12 = al_at(soffs, 1n);
    const o13 = al_at(soffs, 2n);
    const r12 = ((o12 === 0n) ? null : cons(al_wrap((o12 - k)), al_wrap((al_wrap((o12 - k)) + 8n))));
    const r13 = ((o13 === 0n) ? null : cons(al_wrap((o13 - k)), al_wrap((al_wrap((o13 - k)) + 8n))));
    const u = ((r12 === null) ? [r13] : ((r13 === null) ? [r12] : ((head(r12) < head(r13)) ? [r12, r13] : [r13, r12])));
    if (al_truthy(xavAmirUsShiftOutP(u, a, xavI1(ins), imap, idx))) {
      return "";
    } else {
      return "R4 violation: read of saved heap-register slot in no-heap-regs function";
    }
  }
}

/**
 * R4 stack read guard of every function, run on `ins` (state `st` before it) once all its other checks passed
 * (xav-amir-exec-blk): "" or why it may load a stack byte that holds no value this frame stored there, such as a
 * caller's r12, r13 or rbp left in a popped save slot, a torn-down frame or a dead callee's frame. Refused: a GPR SIB
 * load through a frame register and a load through a frame address of unknown offset (either may reach below rsp), a
 * load reaching the caller's frame above the return address outside the function's verified Tier-2 incoming
 * stack-argument window `[8, 8 + t2-in-b)` (xav-amir-fn-t2-in-b of `rt-tbls`, which the caller's outgoing stores fill),
 * and a GPR or XMM load, `pop` or lock xadd / xchg / cmpxchg of a byte that `sub rsp` allocated and this frame has not
 * written since (fpm key 40). The one exemption is the lane idiom of xav-amir-us-shift-out-p, whose unwritten bytes
 * never reach anything but bits shifted out at once.
 */
// local
/** @param {readonly unknown[]} ins @param {bigint} op @param {XaiAmirSt} st @param {XaiInstVec} imap @param {bigint} idx @param {unknown} rtTbls @param {string} fnName @returns {string} */
function xavAmirStackReadErr(ins, op, st, imap, idx, rtTbls, fnName) {
  const [mkind, base, disp, width] = xavAmirMemInfo(ins);
  const rsp = al_at(st, 0n);
  const framed = xavFlagPm(al_at(st, 2n), 1n);
  const fpm = al_at(st, 10n);
  const be = (
    ((mkind === 1n) || (mkind === 2n) || (op === 72n) || (op === 73n) || (op === 74n))
      ? xavFpBaseEa(base, rsp, framed, fpm)
      : null
  );
  const a = ((op === 19n) ? rsp : (numberp(be) ? al_wrap((be + disp)) : null));
  const w = ((op === 19n) ? 8n : width);
  const u = ((a === null) ? null : xavFpmUs(fpm));
  if (((mkind === 6n) &&
    ((!(xavFpBaseEa(base, rsp, framed, fpm) === null)) ||
      (!(xavFpBaseEa(xavI3(ins), rsp, framed, fpm) === null))))) {
    return "R4 violation: SIB load through a frame register";
  } else if (al_eq(be, sym("raw"))) {
    return "R4 violation: load through a frame address of unknown offset";
  } else if ((a === null)) {
    return "";
  } else if ((!(al_equal(xavAmirNhrSlotLaneErr(ins, st, a, imap, idx, rtTbls, fnName), "")))) {
    return xavAmirNhrSlotLaneErr(ins, st, a, imap, idx, rtTbls, fnName);
  } else if (((al_wrap((a + w)) > 8n) &&
    ((a < 8n) || (al_wrap((a + w)) > al_wrap((8n + xavAmirFnT2InB(rtTbls, fnName))))))) {
    return "R4 violation: load from the caller's frame above the return address";
  } else if ((al_wrap((a + w)) > 8n)) {
    return "";
  } else if (((u === null) || (!(al_truthy(xavUsHitP(u, a, al_wrap((a + w)))))))) {
    return "";
  } else if (((op === 2n) && al_truthy(xavAmirUsShiftOutP(u, a, xavI1(ins), imap, idx)))) {
    return "";
  } else {
    return "R4 violation: read of stack bytes this frame has not written since allocating them";
  }
}

/**
 * True when the qword load into GPR `d` at entry_rsp-relative `a` finds unwritten bytes (set `u`) only in the bits the
 * next instruction, `shl d, s`, shifts out, and xav-amir-flags-dead-p holds after it: the x64 v.extract-mem
 * integer-lane idiom, whose 8-byte load of a high lane runs past the staged 16-byte vector.
 */
// local
/** @param {bigint} a @param {bigint} d @param {XaiInstVec} imap @param {bigint} idx @returns {boolean} */
function xavAmirUsShiftOutP(u, a, d, imap, idx) {
  return (
    (al_wrap((idx + 1n)) < al_len(imap))
      ? (() => {
        const i1 = al_at(imap, al_wrap((idx + 1n)));
        return (
          (head(i1) === 34n)
            ? (
              al_equal(xavI1(i1), d)
                ? (
                  al_truthy(fixnump(xavI2(i1)))
                    ? (
                      (xavI2(i1) <= 63n)
                        ? (
                          (xavI2(i1) >= al_wrap((64n - al_wrap((8n * xavUsFirstHit(u, a, al_wrap((a + 8n))))))))
                            ? xavAmirFlagsDeadP(imap, al_wrap((idx + 2n)), 16n)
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
  );
}

/**
 * True when an instruction from index `i` on (at most `n` of them) rewrites every flag (cmp, test, add, sub, and, or or
 * xor) before one reads a flag (jcc, adc, sbb, cmov, setcc) or control may leave the straight-line run (a label, jump,
 * call, ret or syscall), so neither the CF a shift took from an unwritten byte nor the OF and AF a multi-bit shift
 * leaves undefined reaches any observer.
 */
// local
/** @param {XaiInstVec} imap @param {bigint} i @param {bigint} n @returns {boolean} */
function xavAmirFlagsDeadP(imap, i, n) {
  if (((i >= al_len(imap)) || (n <= 0n))) {
    return null;
  } else {
    const op = head(al_at(imap, i));
    if ((((op >= 10n) && (op <= 13n)) || ((op >= 22n) && (op <= 28n)) || ((op >= 31n) && (op <= 33n)))) {
      return true;
    } else if (((op === 0n) ||
      ((op >= 5n) && (op <= 9n)) ||
      (op === 21n) ||
      (op === 29n) ||
      (op === 30n) ||
      (op === 53n) ||
      (op === 59n) ||
      (op === 60n) ||
      (op === 76n) ||
      (op === 140n))) {
      return null;
    } else {
      return xavAmirFlagsDeadP(imap, al_wrap((i + 1n)), al_wrap((n - 1n)));
    }
  }
}

/**
 * fpm key 40 of any function after `ins` (xav-fpm-us; `fpm` and `rsp` before it, `fpm1` its other keys): `sub rsp`
 * adds the bytes it allocates, a push or a store at a known frame offset (any width, partial and vector stores
 * included) removes the bytes it writes, and `pop`, `add rsp` and `mov rsp, rbp` drop the bytes they free, so a byte is
 * readable only once this frame has written it since it was last allocated (xav-amir-stack-read-err).
 */
// local
/** @param {readonly unknown[]} ins @param {bigint} op @param {bigint} mkind @param {bigint} base @param {bigint} disp @param {bigint} width @param {bigint} rsp @param {boolean} framed @param {XaiFpMap} fpm @param {XaiFpMap} fpm1 @returns {XaiFpMap} */
function xavAmirUsStep(ins, op, mkind, base, disp, width, rsp, framed, fpm, fpm1) {
  const u0 = xavFpmUs(fpm);
  if (((u0 === null) && (!(op === 12n)))) {
    return fpm1;
  } else {
    const k = (
      (((op === 11n) || (op === 12n)) &&
        (xavI1(ins) === 4n) &&
        al_truthy(fixnump(xavI2(ins))) &&
        (xavI2(ins) > 0n))
        ? xavI2(ins)
        : 0n
    );
    const u1 = (((op === 12n) && (k > 0n)) ? xavUsAdd(u0, al_wrap((rsp - k)), rsp, null) : ((u0 === null) ? null : (((op === 18n) || (op === 20n)) ? xavUsCut(u0, al_wrap((rsp - 8n)), rsp) : ((op === 19n) ? xavUsDropBelow(u0, al_wrap((rsp + 8n))) : (((op === 11n) && (k > 0n)) ? xavUsDropBelow(u0, al_wrap((rsp + k))) : (((op === 1n) && (xavI1(ins) === 4n) && (xavI2(ins) === 5n)) ? xavUsDropBelow(u0, -8n) : (((mkind === 3n) || (mkind === 4n) || (mkind === 5n)) ? (() => {
      const be = xavFpBaseEa(base, rsp, framed, fpm);
      if (numberp(be)) {
        return xavUsCut(u0, al_wrap((be + disp)), al_wrap((al_wrap((be + disp)) + width)));
      } else {
        return u0;
      }
    })() : u0)))))));
    if ((al_eq(u1, u0) && al_eq(fpm1, fpm))) {
      return fpm1;
    } else {
      const uf = xavFpmUs(fpm1);
      if ((al_eq(u1, uf) || al_equal(u1, uf))) {
        return fpm1;
      } else {
        return xavFpmUsPut(fpm1, u1);
      }
    }
  }
}

/**
 * Second check stage of xav-amir-step-inst: escape, TC-write, code-label and rip-label store/load, root-word and
 * r13/r12/rbp write checks, in their original order; `mi-bits`/`disp`/`be` carry stage 1's facts with zero heap alloc.
 */
// local
/** @param {readonly unknown[]} ins @param {bigint} prevVk @param {bigint} prevAux @param {bigint} prevNfx @param {XaiAmirSt} st @param {string} fnName @param {bigint} idx @param {boolean} isJtblLast @param {XaiStrIntMap} l2b @param {unknown} rtTbls @param {XaiStrSet} codeLbls @param {bigint} rmask @param {bigint} wmask @param {bigint} miBits @param {bigint} disp @param {bigint} sw */
function xavAmirStepRegs(ins, prevIns, prevVk, prevAux, prevNfx, st, fnName, idx, metaNgc, isJtblLast, l2b, rtTbls, codeLbls, rmask, wmask, miBits, disp, be, sw) {
  const op = head(ins);
  const rsp = al_at(st, 0n);
  const flags = al_at(st, 2n);
  const amask = al_at(st, 3n);
  const r12b = al_at(st, 4n);
  const fpm = al_at(st, 10n);
  const framed = xavFlagPm(flags, 1n);
  const rbpSaved = xavFlagPm(flags, 4n);
  const mkind = (miBits & 15n);
  const base = ((miBits >> 4n) & 15n);
  const width = ((miBits >> 10n) & 63n);
  const isUncountedCsSave = al_bool((!((miBits & 65536n) === 0n)));
  const rerr = (
    (al_truthy(xavFpmBareP(fpm)) &&
      (!((mkind === 3n) ||
        (mkind === 4n) ||
        (mkind === 5n) ||
        (mkind === 7n) ||
        (op === 17n) ||
        (op === 18n) ||
        (op === 53n) ||
        (op === 54n) ||
        (op === 55n) ||
        (op === 243n) ||
        (op === 244n) ||
        (op === 71n) ||
        (op === 79n) ||
        (op === 92n) ||
        (op === 150n) ||
        (op === 259n))))
      ? ""
      : xavAmirStepRegsErr(ins, prevIns, st, l2b, mkind, base, disp, width, be, xavRtInRawMvP(rtTbls, fnName))
  );
  const nhrRerr = (
    al_equal(rerr, "")
      ? xavAmirNhrReadErr(ins, prevIns, st, fnName, idx, metaNgc, rtTbls, rmask, isUncountedCsSave)
      : ""
  );
  if ((!(al_equal(rerr, "")))) {
    return [null, st, (fnName + "@" + al_str(idx) + ": " + rerr)];
  } else if (((!(xavCdDead(al_at(st, 13n)) === 0n)) &&
    (!(al_equal(xavAmirClobDeadErr(ins, mkind, base, rsp, framed, fpm, xavCdDead(al_at(st, 13n))), ""))))) {
    return [null, st, (fnName + "@" + al_str(idx) + ": " + xavAmirClobDeadErr(ins, mkind, base, rsp, framed, fpm, xavCdDead(al_at(st, 13n))))];
  } else if (((!((al_at(st, 13n) & 1048576n) === 0n)) &&
    (!(al_equal(xavAmirClobSlotErr(ins, mkind, base, disp, width, rsp, framed, fpm, al_at(st, 6n)), ""))))) {
    return [null, st, (fnName + "@" + al_str(idx) + ": " + xavAmirClobSlotErr(ins, mkind, base, disp, width, rsp, framed, fpm, al_at(st, 6n)))];
  } else if (((!((wmask & 8192n) === 0n)) && (!(al_truthy(xavAmirNhrSavedP(fpm, 13n)))))) {
    return [null, st, (fnName + "@" + al_str(idx) + ": forbidden write to nursery limit reg r13")];
  } else if (((!((wmask & 4096n) === 0n)) &&
    (!(al_truthy(xavAmirNhrSavedP(fpm, 12n)))) &&
    (al_truthy(xavRtInNhrP(rtTbls, fnName)) || (!(al_truthy(xavAmirHpR12OkP(ins, fpm, r12b))))))) {
    return [null, st, (fnName + "@" + al_str(idx) + ": unauthorized write to nursery pointer r12")];
  } else if ((!(al_equal(nhrRerr, "")))) {
    return [null, st, nhrRerr];
  } else if (((!((wmask & 32n) === 0n)) &&
    (!(((op === 1n) &&
        (xavI1(ins) === 5n) &&
        (xavI2(ins) === 4n) &&
        (!al_truthy(framed)) &&
        (rsp === -8n) &&
        al_truthy(rbpSaved)) ||
      ((op === 19n) && (xavI1(ins) === 5n) && al_truthy(rbpSaved) && (rsp === -8n)))))) {
    return [null, st, (fnName + "@" + al_str(idx) + ": unauthorized write to frame pointer rbp")];
  } else {
    return xavAmirStepCs(ins, prevIns, prevVk, prevAux, prevNfx, st, fnName, idx, metaNgc, isJtblLast, l2b, rtTbls, codeLbls, rmask, wmask, miBits, disp, sw);
  }
}

/**
 * True when `(18 r)` in an unframed `meta-ngc == 0` function saves an unsaved, clean callee-saved register `r`
 * (`rbx/r12/r13/r14/r15`) into a compact push/pop frame slot at `entry_rsp + nrsp`. Compact `r12`/`r13` pushes
 * are restricted strictly to functions proven in `mir-nhr` (`in-mir-nhr`).
 */
// local
/** @param {bigint} r @param {boolean} framed @param {boolean} rbpSaved @param {bigint} metaNgc @param {bigint} flags @param {XaiFpMap} fpm @param {boolean} inMirNhr @returns {boolean} */
function xavAmirCompactPushCsP(r, framed, rbpSaved, metaNgc, flags, fpm, soffs, inMirNhr) {
  return (
    (!al_truthy(framed))
      ? (
        (!al_truthy(rbpSaved))
          ? (
            (metaNgc === 0n)
              ? (
                (xavAmirSoffsGet(soffs, r) === 0n)
                  ? (() => {
                    const csb = xavAmirCsSavedBit(r);
                    if ((!(csb === 0n))) {
                      return (
                        al_bool((!(al_truthy(xavFlagPm(flags, csb))))) &&
                        al_bool((!(al_truthy(xavFlagPm(flags, xavAmirCsDirtyBit(r))))))
                      );
                    } else if (((r === 12n) || (r === 13n))) {
                      return (
                        al_truthy(inMirNhr)
                          ? (
                            al_bool((!(al_truthy(xavAmirNhrSavedP(fpm, r))))) &&
                            al_bool((!(al_truthy(xavAmirNhrRegDirtyP(fpm, r)))))
                          )
                          : null
                      );
                    } else {
                      return null;
                    }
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
 * True when `(19 r)` restores callee-saved register `r` (`rbx/r12/r13/r14/r15`) from its exact compact push/pop
 * save slot at `entry_rsp + rsp` in an unframed function.
 */
// local
/** @param {bigint} op @param {bigint} r @param {boolean} framed @param {boolean} rbpSaved @param {bigint} rsp @returns {boolean} */
function xavAmirCompactPopCsP(op, r, framed, rbpSaved, rsp, soffs) {
  return (
    (op === 19n)
      ? (
        (!al_truthy(framed))
          ? (
            (!al_truthy(rbpSaved))
              ? (
                (!(soffs === null))
                  ? (() => {
                    const o = xavAmirSoffsGet(soffs, r);
                    return (al_bool((!(o === 0n))) && al_bool((o === rsp)));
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
 * Advance `fpm[39]` (no-heap-regs saved/dirty bits for `r12`/`r13`) across framed NHR saves/restores and compact
 * unframed `push/pop r12/r13`. A save or a reload from the save slot also sets the register's caller-bits flag (16 for
 * `r12`, 32 for `r13`, xav-amir-nhr-reg-partial-p): the register then holds the caller's heap register until a full
 * write clears the flag, and joins union the flags, so a path that never overwrote it keeps every read rejected.
 */
// local
/** @param {bigint} nhrCs0 @param {bigint} op @param {readonly unknown[]} ins @param {boolean} nzBsxP @param {boolean} isUncountedCsSave @param {boolean} isCpPush @param {boolean} isCpPop @param {bigint} rmDst @param {bigint} rmOff @param {boolean} w12 @param {boolean} w13 @returns {bigint} */
function xavAmirNhrStepCs(nhrCs0, op, ins, prevIns, nzBsxP, isUncountedCsSave, isCpPush, isCpPop, rmDst, rmOff, soffs, w12, w13) {
  const sreg = (al_truthy(isUncountedCsSave) ? xavI3(ins) : (al_truthy(isCpPush) ? xavI1(ins) : -1n));
  const c1 = ((sreg === 12n) ? (nhrCs0 | 17n) : ((sreg === 13n) ? (nhrCs0 | 34n) : nhrCs0));
  const r12Pop = (al_truthy(isCpPop) ? al_bool((xavI1(ins) === 12n)) : null);
  const r13Pop = (al_truthy(isCpPop) ? al_bool((xavI1(ins) === 13n)) : null);
  const r12Rm = (
    (rmDst === 12n)
      ? (() => {
        const o = al_at(soffs, 1n);
        return (al_bool((!(o === 0n))) && al_bool((rmOff === o)));
      })()
      : null
  );
  const r13Rm = (
    (rmDst === 13n)
      ? (() => {
        const o = al_at(soffs, 2n);
        return (al_bool((!(o === 0n))) && al_bool((rmOff === o)));
      })()
      : null
  );
  const partialW = (
    al_bool((op === 140n)) ||
    (
      ((al_bool((op === 78n)) || al_bool((op === 139n))) && al_bool((!al_truthy(nzBsxP)))) ||
      (al_bool((op === 76n)) && al_bool((!(al_truthy(xavAmirBsxCmoveP(ins, prevIns))))))
    )
  );
  const c2 = (al_truthy(r12Pop) ? (c1 & (21n ^ -1n)) : (al_truthy(r12Rm) ? ((c1 & (20n ^ -1n)) | 16n) : ((al_truthy(w12) && (!((c1 & 1n) === 0n))) ? (
    (al_truthy(partialW) && (((c1 & 4n) === 0n) || (!((c1 & 16n) === 0n))))
      ? (c1 | 20n)
      : ((c1 | 4n) & (16n ^ -1n))
  ) : c1)));
  if (al_truthy(r13Pop)) {
    return (c2 & (42n ^ -1n));
  } else if (al_truthy(r13Rm)) {
    return ((c2 & (40n ^ -1n)) | 32n);
  } else if ((al_truthy(w13) && (!((c2 & 2n) === 0n)))) {
    if ((al_truthy(partialW) && (((c2 & 8n) === 0n) || (!((c2 & 32n) === 0n))))) {
      return (c2 | 40n);
    } else {
      return ((c2 | 8n) & (32n ^ -1n));
    }
  } else {
    return c2;
  }
}

/**
 * Third stage of xav-amir-step-inst: rejects writes to unsaved callee-saved registers, then computes the dirty bits,
 * saved offsets, alloc/r12 masks, aux word and frame map and dispatches the opcode transfer with zero heap vecs.
 */
// local
/** @param {readonly unknown[]} ins @param {bigint} prevVk @param {bigint} prevAux @param {bigint} prevNfx @param {XaiAmirSt} st @param {string} fnName @param {bigint} idx @param {boolean} isJtblLast @param {XaiStrIntMap} l2b @param {unknown} rtTbls @param {XaiStrSet} codeLbls @param {bigint} rmask @param {bigint} wmask @param {bigint} miBits @param {bigint} disp @param {bigint} sw */
function xavAmirStepCs(ins, prevIns, prevVk, prevAux, prevNfx, st, fnName, idx, metaNgc, isJtblLast, l2b, rtTbls, codeLbls, rmask, wmask, miBits, disp, sw) {
  const op = head(ins);
  const rsp = al_at(st, 0n);
  const flags = al_at(st, 2n);
  const amask = al_at(st, 3n);
  const r12b = al_at(st, 4n);
  const vk = al_at(st, 5n);
  const rslots = al_at(st, 6n);
  const soffs = al_at(st, 7n);
  const aux = al_at(st, 8n);
  const nfx = al_at(st, 9n);
  const fpm = al_at(st, 10n);
  const framed = xavFlagPm(flags, 1n);
  const rbpSaved = xavFlagPm(flags, 4n);
  const mkind = (miBits & 15n);
  const base = ((miBits >> 4n) & 15n);
  const width = ((miBits >> 10n) & 63n);
  const isBd = (al_bool((mkind >= 1n)) && al_bool((mkind <= 5n)));
  const isWr = (al_bool((mkind === 3n)) || (al_bool((mkind === 4n)) || al_bool((mkind === 5n))));
  const isUncountedCsSave = al_bool((!((miBits & 65536n) === 0n)));
  const wCs = (wmask & 49160n);
  const savedCsRegs = ((al_truthy(xavFlagPm(flags, 8n)) ? 8n : 0n) | ((al_truthy(xavFlagPm(flags, 16n)) ? 16384n : 0n) | (al_truthy(xavFlagPm(flags, 32n)) ? 32768n : 0n)));
  const unsavedW = (wCs & (savedCsRegs ^ 65535n));
  if ((!(unsavedW === 0n))) {
    return [null, st, (fnName + "@" + al_str(idx) + ": R3/R4 violation: write to unsaved callee-saved reg " + xavRegName(xavFirstBitLoop(unsavedW, 0n)))];
  } else {
    const isRm5 = (al_bool((op === 2n)) && (al_bool((!(soffs === null))) && al_bool((xavI2(ins) === 5n))));
    const rmDst = (al_truthy(isRm5) ? xavI1(ins) : -1n);
    const rmOff = (al_truthy(isRm5) ? xavI3(ins) : 0n);
    const soffs0 = (al_truthy(isUncountedCsSave) ? xavAmirSoffsPut(soffs, xavI3(ins), disp) : soffs);
    const isRmRest3 = (
      (al_at(st, 1n) === 0n)
        ? (
          (rmDst === 3n)
            ? (() => {
              const o = al_at(soffs0, 0n);
              return (al_bool((!(o === 0n))) && al_bool((rmOff === o)));
            })()
            : null
        )
        : null
    );
    const soffs1 = (al_truthy(isRmRest3) ? xavAmirSoffsDel(soffs0, 3n) : soffs0);
    const inMirNhr = xavRtInNhrP(rtTbls, fnName);
    const fpmBare = xavFpmBareP(fpm);
    const isCpPush = (
      (op === 18n)
        ? xavAmirCompactPushCsP(xavI1(ins), framed, rbpSaved, metaNgc, flags, fpm, soffs1, inMirNhr)
        : null
    );
    const isCpPop = ((op === 19n) ? xavAmirCompactPopCsP(op, xavI1(ins), framed, rbpSaved, rsp, soffs1) : null);
    const isRest3 = al_or(
      (al_truthy(isCpPop) ? al_bool((xavI1(ins) === 3n)) : null),
      () => (
        (rmDst === 3n)
          ? (() => {
            const o = al_at(soffs0, 0n);
            return (al_bool((!(o === 0n))) && al_bool((rmOff === o)));
          })()
          : null
      )
    );
    const isRest14 = al_or(
      (al_truthy(isCpPop) ? al_bool((xavI1(ins) === 14n)) : null),
      () => (
        (rmDst === 14n)
          ? (() => {
            const o = al_at(soffs1, 3n);
            return (al_bool((!(o === 0n))) && al_bool((rmOff === o)));
          })()
          : null
      )
    );
    const isRest15 = al_or(
      (al_truthy(isCpPop) ? al_bool((xavI1(ins) === 15n)) : null),
      () => (
        (rmDst === 15n)
          ? (() => {
            const o = al_at(soffs1, 4n);
            return (al_bool((!(o === 0n))) && al_bool((rmOff === o)));
          })()
          : null
      )
    );
    const f1 = (al_truthy(isRest3) ? xavFlagClr(flags, 64n) : ((!((wmask & 8n) === 0n)) ? xavFlagSet(flags, 64n) : flags));
    const f2 = (al_truthy(isRest14) ? xavFlagClr(f1, 128n) : ((!((wmask & 16384n) === 0n)) ? xavFlagSet(f1, 128n) : f1));
    const f3 = (al_truthy(isRest15) ? xavFlagClr(f2, 256n) : ((!((wmask & 32768n) === 0n)) ? xavFlagSet(f2, 256n) : f2));
    const tcbMv = (
      al_truthy(isBd)
        ? (
          al_truthy(isWr)
            ? ((!al_truthy(fpmBare)) ? xavAmirTcbMvWriteP(fpm, base, disp, width) : null)
            : null
        )
        : null
    );
    const f3b = (
      ((!((wmask & 512n) === 0n)) ||
        (op === 53n) ||
        (((op === 71n) || (op === 150n)) &&
          al_truthy((() => {
            const off = xavI1(ins);
            return (al_bool((!numberp(off))) || (al_bool((off > 200n)) && al_bool((off < 216n))));
          })())) ||
        al_truthy(tcbMv))
        ? xavFlagClr(f3, 2048n)
        : f3
    );
    const mvCmovP = (
      (op === 76n)
        ? xavAmirMvCmovOkP(prevIns, ins, (
          al_truthy(xavFlagPm(f3b, 4096n))
            ? (al_truthy(xavFlagPm(f3b, 8192n)) ? xavFlagPm(f3b, 16384n) : null)
            : null
        ), vk)
        : null
    );
    const f3c = (((op === 18n) ||
      (op === 19n) ||
      (op === 20n) ||
      (!((wmask & 16n) === 0n)) ||
      (((op === 71n) || (op === 150n)) &&
        al_truthy((() => {
          const off = xavI1(ins);
          return (numberp(off) && (al_bool((off > 208n)) && al_bool((off < 232n))));
        })())) ||
      al_truthy(tcbMv)) ? xavFlagClr(f3b, 28672n) : (((op === 70n) &&
      (xavI1(ins) === 11n) &&
      (xavI2(ins) === 216n) &&
      al_truthy(xavFlagPm(f3b, 4096n))) ? xavFlagSet(f3b, 8192n) : (() => {
      const fc0 = ((!((wmask & 2048n) === 0n)) ? xavFlagClr(f3b, 8192n) : f3b);
      if (((!al_truthy(mvCmovP)) && (!((wmask & 262n) === 0n)))) {
        return xavFlagClr(fc0, 16384n);
      } else {
        return fc0;
      }
    })()));
    const f4 = ((al_truthy(isUncountedCsSave) && (!(xavAmirCsSavedBit(xavI3(ins)) === 0n))) ? xavFlagSet(f3c, xavAmirCsSavedBit(xavI3(ins))) : (al_truthy(isRmRest3) ? xavFlagClr(f3c, 8n) : f3c));
    const w12 = al_bool((!((wmask & 4096n) === 0n)));
    const w13 = al_bool((!((wmask & 8192n) === 0n)));
    const nhrCs0 = (al_truthy(fpmBare) ? 0n : al_map_get_or(fpm, 39n, 0n));
    const nhrCs3 = xavAmirNhrStepCs(nhrCs0, op, ins, prevIns, xavAmirBsxNzP(ins, fpm), isUncountedCsSave, isCpPush, isCpPop, rmDst, rmOff, soffs1, w12, w13);
    const r12BorrowedP = (al_truthy(inMirNhr) ? inMirNhr : al_bool((!((nhrCs3 & 5n) === 0n))));
    const notw = ((wmask ^ 65535n) & 65535n);
    const am1 = (() => {
      const a0 = (al_truthy(r12BorrowedP) ? (amask & (notw & (4096n ^ 65535n))) : ((amask & notw) | 4096n));
      if (((op === 1n) && (!((amask & xavBitm(xavI2(ins))) === 0n)))) {
        return (a0 | xavBitm(xavI1(ins)));
      } else if (((op === 14n) &&
        (!((amask & xavBitm(xavI2(ins))) === 0n)) &&
        (xavI3(ins) >= 0n) &&
        ((xavI3(ins) & 7n) === 0n))) {
        return (a0 | xavBitm(xavI1(ins)));
      } else {
        return a0;
      }
    })();
    const b1 = (
      (al_truthy(w12) || al_truthy(r12BorrowedP))
        ? 0n
        : (() => {
          const b0 = (r12b & notw);
          if (((op === 14n) &&
            (!((amask & xavBitm(xavI2(ins))) === 0n)) &&
            (xavI3(ins) > 0n) &&
            ((xavI3(ins) & 7n) === 0n))) {
            return (b0 | xavBitm(xavI1(ins)));
          } else if (((op === 11n) &&
            (xavI2(ins) > 0n) &&
            ((xavI2(ins) & 7n) === 0n) &&
            ((!((amask & xavBitm(xavI1(ins))) === 0n)) || (!((r12b & xavBitm(xavI1(ins))) === 0n))))) {
            return (b0 | xavBitm(xavI1(ins)));
          } else {
            return b0;
          }
        })()
    );
    const aux0 = ((wmask === 0n) ? aux : xavAmirStepAux(ins, prevIns, prevAux, st, wmask));
    const aux1 = (
      ((op === 2n) && al_truthy(framed) && (!(al_eq(rslots, 0n))))
        ? xavAmirFxSlotLoad(aux0, ins, rsp, framed, rslots, fpm)
        : aux0
    );
    const fpm1 = xavAmirLinkTaintFpm(xavAmirStepFpmInline(ins, prevIns, op, rsp, framed, fpm, fpmBare, l2b, rmask, wmask, codeLbls, nhrCs3), ins, op, mkind, base, disp, width, rsp, framed, rbpSaved, fpm, xavAmirFnT2InB(rtTbls, fnName));
    const fpm1u = xavAmirUsStep(ins, op, mkind, base, disp, width, rsp, framed, fpm, fpm1);
    const fpm1h = xavAmirNzStep(ins, prevIns, op, wmask, fpm, xavAmirHpStep(ins, op, wmask, r12BorrowedP, fpm, fpm1u));
    const nhrSeed = (
      (nhrCs0 === nhrCs3)
        ? 0n
        : (((((nhrCs0 & 1n) === 0n) && (!((nhrCs3 & 1n) === 0n))) ? 4096n : 0n) | ((((nhrCs0 & 2n) === 0n) && (!((nhrCs3 & 2n) === 0n))) ? 8192n : 0n))
    );
    const cdIn = al_at(st, 13n);
    const cd0 = (
      (((cdIn & 2097151n) === 0n) && (!((op === 71n) || (op === 150n))))
        ? cdIn
        : xavAmirClobDeadStep(
          ins,
          prevIns,
          rsp,
          framed,
          rslots,
          fpm,
          cdIn,
          al_at(st, 11n),
          al_at(st, 12n),
          rmask,
          wmask
        )
    );
    const cd0b = ((nhrSeed === 0n) ? cd0 : (cd0 | al_wrap((nhrSeed << 21n))));
    const cd1 = xavAmirAdrCdFast(ins, prevIns, op, mkind, base, st, cd0b, fpm, amask, aux, rmask, wmask, codeLbls);
    if (((op === 18n) || (op === 20n) || (op === 19n))) {
      return xavAmirStepPushPop(ins, prevIns, st, fnName, idx, metaNgc, l2b, codeLbls, sw, f4, soffs1, am1, b1, aux1, fpm1h, cd1, inMirNhr);
    } else if ((((op === 1n) && (xavI1(ins) === 5n) && (xavI2(ins) === 4n)) ||
      ((op === 1n) && (xavI1(ins) === 4n) && (xavI2(ins) === 5n)) ||
      ((op === 12n) && (xavI1(ins) === 4n)) ||
      ((op === 11n) && (xavI1(ins) === 4n)))) {
      return xavAmirStepRsp(ins, prevIns, st, fnName, idx, l2b, codeLbls, sw, f4, soffs1, am1, b1, aux1, fpm1h, cd1);
    } else if (((op === 9n) || (op === 59n))) {
      return xavAmirStepCall(ins, prevIns, st, fnName, idx, metaNgc, rtTbls, l2b, codeLbls, sw, f4, soffs1, am1, b1, aux1);
    } else {
      return xavAmirStepCtl(ins, prevIns, prevVk, prevAux, prevNfx, st, fnName, idx, l2b, codeLbls, rtTbls, (wmask | ((al_truthy(isJtblLast) ? 65536n : 0n) | (al_truthy(mvCmovP) ? 131072n : 0n))), f4, soffs1, am1, b1, aux1, fpm1h, cd1, sw);
    }
  }
}

/**
 * Prologue push-i `imm` of a framed function (rsp -8, no push-i yet). A valid `0x5A5A5A__` header starts an uncounted
 * no-heap-regs frame (fpm key 38) only in a mir-nhr function (`in-mir-nhr`, meta-ngc 0); any other `0x5A5A5A__`
 * sentinel (rt_restore_heap_regs reloads r12/r13 from what it names) and any count of 65536 or more (which the GC
 * skips) is refused, never taken as a slot count; else `imm >= 0` is the GC slot count.
 */
// local
/** @param {readonly unknown[]} ins @param {XaiAmirSt} st @param {string} fnName @param {bigint} idx @param {XaiStrIntMap} l2b @param {XaiStrSet} codeLbls @param {bigint} sw @param {bigint} f4 @param {bigint} am1 @param {bigint} b1 @param {bigint} aux1 @param {XaiFpMap} fpm1 @param {bigint} cd1 @param {boolean} inMirNhr */
function xavAmirStepPushiPro(ins, prevIns, st, fnName, idx, metaNgc, l2b, codeLbls, sw, f4, soffs1, am1, b1, aux1, fpm1, cd1, inMirNhr) {
  const imm = xavI1(ins);
  const nrsp = al_wrap((al_at(st, 0n) - 8n));
  const hm = xavAmirNhrHdrMeta(imm);
  const pfl = xavHiSet(xavFlagSet(xavFlagSet(f4, 2n), 512n), ((hm > 0n) ? 0n : imm));
  if (((hm > 0n) && al_truthy(inMirNhr) && (metaNgc === 0n))) {
    return [true, xavAmirMkStf(ins, prevIns, st, sw, l2b, codeLbls, nrsp, 0n, pfl, am1, b1, al_at(st, 5n), al_at(st, 6n), soffs1, aux1, al_at(st, 9n), mapPut(fpm1, 38n, hm), al_at(st, 11n), al_at(st, 12n), cd1), null];
  } else if (((imm >> 8n) === 5921370n)) {
    return [null, st, (fnName + "@" + al_str(idx) + ": R4 violation: " + ((hm > 0n) ? "" : "malformed ") + "no-heap-regs frame header push-i " + al_str(imm) + ((hm > 0n) ? " outside no-heap-regs function" : ""))];
  } else if ((imm < 0n)) {
    return [null, st, (fnName + "@" + al_str(idx) + ": negative prologue nslots " + al_str(imm))];
  } else if ((imm >= 65536n)) {
    return [null, st, (fnName + "@" + al_str(idx) + ": prologue push-i " + al_str(imm) + " is no GC slot count (the GC scans only counts below 65536)")];
  } else {
    return [true, xavAmirMkStf(ins, prevIns, st, sw, l2b, codeLbls, nrsp, imm, (((metaNgc > 0n) && (imm < metaNgc)) ? xavFlagSet(pfl, 1024n) : pfl), am1, b1, al_at(st, 5n), al_at(st, 6n), soffs1, aux1, al_at(st, 9n), fpm1, al_at(st, 11n), al_at(st, 12n), cd1), null];
  }
}

/**
 * Transfer for push r (18), push-i (20) and pop r (19): frame-slot, saved-register and prologue checks plus the
 * pushed or popped slot's value kind.
 */
// local
/** @param {readonly unknown[]} ins @param {XaiAmirSt} st @param {string} fnName @param {bigint} idx @param {XaiStrIntMap} l2b @param {XaiStrSet} codeLbls @param {bigint} sw @param {bigint} f4 @param {bigint} am1 @param {bigint} b1 @param {bigint} aux1 @param {XaiFpMap} fpm1 @param {bigint} cd1 @param {boolean} inMirNhr */
function xavAmirStepPushPop(ins, prevIns, st, fnName, idx, metaNgc, l2b, codeLbls, sw, f4, soffs1, am1, b1, aux1, fpm1, cd1, inMirNhr) {
  const op = head(ins);
  const rsp = al_at(st, 0n);
  const nslots = al_at(st, 1n);
  const flags = al_at(st, 2n);
  const amask = al_at(st, 3n);
  const vk = al_at(st, 5n);
  const rslots = al_at(st, 6n);
  const aux = al_at(st, 8n);
  const nfx = al_at(st, 9n);
  const fpm = al_at(st, 10n);
  const ubnds = al_at(st, 11n);
  const um = al_at(st, 12n);
  const framed = xavFlagPm(flags, 1n);
  const hasPushi = xavFlagPm(flags, 2n);
  const rbpSaved = xavFlagPm(flags, 4n);
  const inGcPro = xavFlagPm(flags, 512n);
  const nhi = ((xavHi(flags) > nslots) ? xavHi(flags) : nslots);
  if ((op === 18n)) {
    const r = xavI1(ins);
    const nrsp = al_wrap((rsp - 8n));
    const poff = al_wrap((nrsp + 8n));
    if (((r === 5n) && (al_truthy(framed) || (!(rsp === 0n)) || al_truthy(rbpSaved)))) {
      return [null, st, (fnName + "@" + al_str(idx) + ": non-canonical push rbp")];
    } else if (((!al_truthy(framed)) && ((r === 12n) || (r === 13n)) && (!al_truthy(inMirNhr)))) {
      return [null, st, (fnName + "@" + al_str(idx) + ": R4 violation: unframed push of heap register " + xavRegName(r) + " outside no-heap-regs function")];
    } else if ((al_truthy(framed) && (!al_truthy(hasPushi)) && (rsp === -8n))) {
      return [null, st, (fnName + "@" + al_str(idx) + ": R4 violation: framed prologue must start with push-i nslots")];
    } else if ((al_truthy(framed) &&
      al_truthy(hasPushi) &&
      ((poff > -16n) || al_truthy(xavAmirSoffsOverlapP(soffs1, poff, al_wrap((poff + 8n))))))) {
      return [null, st, (fnName + "@" + al_str(idx) + ": R3/R4 violation: push overwrites protected frame slot")];
    } else if (((!al_truthy(framed)) &&
      (!(soffs1 === null)) &&
      al_truthy(xavAmirSoffsOverlapP(soffs1, nrsp, al_wrap((nrsp + 8n)))))) {
      return [null, st, (fnName + "@" + al_str(idx) + ": R3/R4 violation: push overwrites protected frame slot")];
    } else {
      const csb = xavAmirCsSavedBit(r);
      const isProSave = (
        al_truthy(framed)
          ? (
            al_truthy(hasPushi)
              ? (
                al_truthy(inGcPro)
                  ? (
                    (nslots > 0n)
                      ? (
                        (!(csb === 0n))
                          ? ((!(al_truthy(xavFlagPm(f4, csb)))) ? xavAmirIsGcSlotP(framed, hasPushi, nslots, poff) : null)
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
      const isCpSave = xavAmirCompactPushCsP(r, framed, rbpSaved, metaNgc, flags, fpm, soffs1, inMirNhr);
      const nfl = (((r === 5n) && (!al_truthy(framed)) && (rsp === 0n) && (!al_truthy(rbpSaved))) ? xavFlagSet(f4, 4n) : ((al_truthy(isProSave) || (al_truthy(isCpSave) && (!(csb === 0n)))) ? xavFlagSet(f4, csb) : xavFlagClr(f4, 512n)));
      const soffs2 = (al_truthy(isProSave) ? xavAmirSoffsPut(soffs1, r, poff) : (al_truthy(isCpSave) ? xavAmirSoffsPut(soffs1, r, nrsp) : soffs1));
      const nrslots = (
        (al_truthy(framed) && (!al_truthy(isProSave)) && (poff <= -16n))
          ? (() => {
            const rk = xavVkGet(vk, r);
            if (al_truthy(xavAmirAdrRegP(r, amask, aux, fpm, al_at(st, 13n)))) {
              return xavRsPut(rslots, poff, sym("adr"));
            } else if (((rk === 2n) || (rk === 0n))) {
              return xavRsPut(rslots, poff, true);
            } else if (al_truthy(xavNfxP(nfx, r))) {
              return xavRsPut(
                rslots,
                poff,
                (
                  ((!(al_truthy(xavCdNp60P(al_at(st, 13n))))) ||
                    al_truthy(xavAmirNfxPtrP(nfx, al_at(st, 13n), r)))
                    ? sym("nfx")
                    : sym("nfx-nil")
                )
              );
            } else {
              return xavRsDel(rslots, poff);
            }
          })()
          : rslots
      );
      return [true, xavAmirMkStf(ins, prevIns, st, sw, l2b, codeLbls, nrsp, nslots, nfl, am1, b1, vk, nrslots, soffs2, aux1, (
        (al_truthy(framed) && (poff <= -16n))
          ? xavNilsmPut(nfx, poff, ((!al_truthy(isProSave)) ? xavNilmP(nfx, r) : null))
          : nfx
      ), fpm1, ubnds, um, cd1), null];
    }
  } else if ((op === 20n)) {
    const imm = xavI1(ins);
    const nrsp = al_wrap((rsp - 8n));
    const poff = al_wrap((nrsp + 8n));
    if ((al_truthy(framed) && (!al_truthy(hasPushi)) && (rsp === -8n))) {
      return xavAmirStepPushiPro(ins, prevIns, st, fnName, idx, metaNgc, l2b, codeLbls, sw, f4, soffs1, am1, b1, aux1, fpm1, cd1, inMirNhr);
    } else if (((al_truthy(framed) &&
        al_truthy(hasPushi) &&
        ((poff > -16n) || al_truthy(xavAmirSoffsOverlapP(soffs1, poff, al_wrap((poff + 8n)))))) ||
      ((!al_truthy(framed)) &&
        (!(soffs1 === null)) &&
        al_truthy(xavAmirSoffsOverlapP(soffs1, nrsp, al_wrap((nrsp + 8n))))))) {
      return [null, st, (fnName + "@" + al_str(idx) + ": R3/R4 violation: push-i overwrites protected frame slot")];
    } else {
      const nfl = xavFlagClr(f4, 512n);
      const nrslots = (
        (al_truthy(framed) && (poff <= -16n))
          ? (al_equal(imm, 7n) ? xavRsPut(rslots, poff, (al_truthy(xavCdNp60P(al_at(st, 13n))) ? sym("nfx-nil") : sym("nfx"))) : (al_equal(al_mod(imm, 8n), 0n) ? xavRsDel(rslots, poff) : xavRsPut(rslots, poff, true)))
          : rslots
      );
      return [true, xavAmirMkStf(ins, prevIns, st, sw, l2b, codeLbls, nrsp, nslots, nfl, am1, b1, vk, nrslots, soffs1, aux1, ((al_truthy(framed) && (poff <= -16n)) ? xavNilsmPut(nfx, poff, null) : nfx), fpm1, ubnds, um, cd1), null];
    }
  } else if ((op === 19n)) {
    const r = xavI1(ins);
    const nrsp = al_wrap((rsp + 8n));
    const isCpPop = xavAmirCompactPopCsP(19n, r, framed, rbpSaved, rsp, soffs1);
    if ((r === 4n)) {
      return [null, st, (fnName + "@" + al_str(idx) + ": forbidden pop rsp")];
    } else if ((nrsp > 0n)) {
      return [null, st, (fnName + "@" + al_str(idx) + ": pop underflow (rsp > 0)")];
    } else if (((r === 5n) && ((!al_truthy(rbpSaved)) || (!(rsp === -8n))))) {
      return [null, st, (fnName + "@" + al_str(idx) + ": non-canonical pop rbp")];
    } else if ((al_truthy(framed) &&
      al_truthy((
        al_truthy(hasPushi)
          ? (
            (nrsp > -16n)
              ? true
              : (
                ((nhi > 0n) && (nrsp > al_wrap((-8n * al_wrap((nhi + 2n))))))
                  ? true
                  : xavAmirSoffsPoppedP(soffs1, al_wrap((nrsp + 8n)))
              )
          )
          : al_bool((nrsp > -8n))
      )))) {
      return [null, st, (fnName + "@" + al_str(idx) + ": R3/R4 violation: pop rises into protected frame slot")];
    } else if (((!al_truthy(framed)) &&
      (!al_truthy(isCpPop)) &&
      (!(soffs1 === null)) &&
      al_truthy(xavAmirSoffsPoppedP(soffs1, nrsp)))) {
      return [null, st, (fnName + "@" + al_str(idx) + ": R3/R4 violation: compact pop reg mismatch for saved callee-saved slot")];
    } else if ((al_truthy(rbpSaved) && (!(r === 5n)) && (nrsp > -8n))) {
      return [null, st, (fnName + "@" + al_str(idx) + ": R3/R4 violation: pop rises above saved rbp slot")];
    } else {
      const poff = al_wrap((rsp + 8n));
      const rtag = ((al_truthy(framed) && (poff <= -16n)) ? xavRsGet(rslots, poff) : null);
      const nfl = ((r === 5n) ? xavFlagClr(f4, 35391n) : ((al_truthy(isCpPop) && (!(xavAmirCsSavedBit(r) === 0n))) ? xavFlagClr(xavFlagClr(f4, xavAmirCsSavedBit(r)), 512n) : xavFlagClr(f4, 512n)));
      const nsoffs = ((r === 5n) ? null : (al_truthy(isCpPop) ? xavAmirSoffsDel(soffs1, r) : soffs1));
      const nrslots = ((al_truthy(framed) && (!(al_eq(rtag, sym("adr"))))) ? xavRsDel(rslots, poff) : rslots);
      const popVk = (((r === 5n) || (!al_truthy(framed))) ? 2n : ((poff > -16n) ? 2n : ((al_eq(rtag, sym("nfx")) || al_eq(rtag, sym("nfx-nil")) || al_eq(rtag, sym("fx"))) ? 1n : (al_eq(rtag, sym("uninit")) ? (
        ((!(al_truthy(xavFlagPm(f4, 1024n)))) ||
          al_truthy(xavCdK57P(al_at(st, 13n))) ||
          al_truthy(xavAmirIsGcSlotP(framed, hasPushi, nhi, poff)))
          ? 2n
          : 3n
      ) : ((!(rtag === null)) ? 2n : 3n)))));
      const nnfx = xavNilmStepPop(nfx, r, framed, poff, rtag);
      return [true, xavAmirMkStf(ins, prevIns, st, sw, l2b, codeLbls, nrsp, nslots, nfl, am1, b1, xavVkSet(vk, r, popVk), nrslots, nsoffs, aux1, nnfx, ((r === 5n) ? xavAmirNhrTeardownFpm(fpm1) : fpm1), ubnds, um, cd1), null];
    }
  } else {
    return null;
  }
}

/** Transfer for the rsp/rbp frame moves (mov rbp,rsp / mov rsp,rbp) and rsp arithmetic (sub/add rsp, k). */
// local
/** @param {readonly unknown[]} ins @param {XaiAmirSt} st @param {string} fnName @param {bigint} idx @param {XaiStrIntMap} l2b @param {XaiStrSet} codeLbls @param {bigint} sw @param {bigint} f4 @param {bigint} am1 @param {bigint} b1 @param {bigint} aux1 @param {XaiFpMap} fpm1 @param {bigint} cd1 */
function xavAmirStepRsp(ins, prevIns, st, fnName, idx, l2b, codeLbls, sw, f4, soffs1, am1, b1, aux1, fpm1, cd1) {
  const op = head(ins);
  const rsp = al_at(st, 0n);
  const nslots = al_at(st, 1n);
  const flags = al_at(st, 2n);
  const vk = al_at(st, 5n);
  const rslots = al_at(st, 6n);
  const nfx = al_at(st, 9n);
  const ubnds = al_at(st, 11n);
  const um = al_at(st, 12n);
  const framed = xavFlagPm(flags, 1n);
  const hasPushi = xavFlagPm(flags, 2n);
  const rbpSaved = xavFlagPm(flags, 4n);
  const gcLo = al_wrap((-8n * al_wrap((nslots + 1n))));
  const nhi = ((xavHi(flags) > nslots) ? xavHi(flags) : nslots);
  if (((op === 1n) && (xavI1(ins) === 5n) && (xavI2(ins) === 4n))) {
    return [true, xavAmirMkStf(ins, prevIns, st, sw, l2b, codeLbls, rsp, nslots, xavFlagClr(xavFlagSet(f4, 1n), 32768n), am1, b1, vk, rslots, soffs1, aux1, nfx, fpm1, ubnds, um, cd1), null];
  } else if (((op === 1n) && (xavI1(ins) === 4n) && (xavI2(ins) === 5n))) {
    if ((!(al_truthy(framed) && al_truthy(rbpSaved)))) {
      return [null, st, (fnName + "@" + al_str(idx) + ": illegal mov rsp, rbp")];
    } else {
      return [true, xavAmirMkStf(ins, prevIns, st, sw, l2b, codeLbls, -8n, nslots, xavFlagSet(xavFlagClr(f4, 2619n), 32768n), am1, b1, vk, 0n, null, aux1, (nfx & 4294967295n), xavAmirNhrTeardownFpm(fpm1), ubnds, um, cd1), null];
    }
  } else if (((op === 12n) && (xavI1(ins) === 4n))) {
    const k = xavI2(ins);
    if ((al_truthy(framed) && (!al_truthy(hasPushi)) && (rsp === -8n))) {
      return [null, st, (fnName + "@" + al_str(idx) + ": R4 violation: framed prologue missing push-i nslots")];
    } else if (((k < 0n) || (!((k & 7n) === 0n)))) {
      return [null, st, (fnName + "@" + al_str(idx) + ": invalid sub rsp, " + al_str(k))];
    } else {
      const nrsp = al_wrap((rsp - k));
      const nrslots0 = (
        (al_truthy(framed) && al_truthy(hasPushi) && (nslots > 0n))
          ? xavAmirTaintGcRange(al_wrap((nrsp + 8n)), al_wrap((rsp + 8n)), gcLo, rslots)
          : rslots
      );
      const nrslots = (
        al_truthy(framed)
          ? xavAmirUninitBelowWindow(al_wrap((nrsp + 8n)), al_wrap((rsp + 8n)), nslots, nrslots0, null)
          : nrslots0
      );
      return [true, xavAmirMkStf(ins, prevIns, st, sw, l2b, codeLbls, nrsp, nslots, xavFlagClr(f4, 512n), am1, b1, vk, nrslots, soffs1, aux1, (al_truthy(framed) ? xavNilsmClrRange(nfx, al_wrap((nrsp + 8n)), al_wrap((rsp + 8n))) : nfx), fpm1, ubnds, um, cd1), null];
    }
  } else if (((op === 11n) && (xavI1(ins) === 4n))) {
    const k = xavI2(ins);
    const nrsp = al_wrap((rsp + k));
    if (((k < 0n) ||
      (!((k & 7n) === 0n)) ||
      (nrsp > 0n) ||
      (al_truthy(rbpSaved) && (nrsp > -8n)) ||
      ((!al_truthy(framed)) && (!(soffs1 === null)) && al_truthy(xavAmirSoffsPoppedP(soffs1, nrsp))) ||
      (al_truthy(framed) &&
        al_truthy((
          al_truthy(hasPushi)
            ? (
              (nrsp > -16n)
                ? true
                : (
                  ((nhi > 0n) && (nrsp > al_wrap((-8n * al_wrap((nhi + 2n))))))
                    ? true
                    : xavAmirSoffsPoppedP(soffs1, al_wrap((nrsp + 8n)))
                )
            )
            : al_bool((nrsp > -8n))
        ))))) {
      return [null, st, (fnName + "@" + al_str(idx) + ": invalid add rsp, " + al_str(k))];
    } else {
      return [true, xavAmirMkStf(ins, prevIns, st, sw, l2b, codeLbls, nrsp, nslots, xavFlagClr(f4, 512n), am1, b1, vk, rslots, soffs1, aux1, (al_truthy(framed) ? xavNilsmClrRange(nfx, al_wrap((rsp + 8n)), al_wrap((nrsp + 8n))) : nfx), fpm1, ubnds, um, cd1), null];
    }
  } else {
    return null;
  }
}

/** Build the post-call MIR state for a verified returning call (`is-gc-call` / optional verifier IPRA summary). */
// local
/** @param {readonly unknown[]} ins @param {XaiAmirSt} st @param {string} fnName @param {boolean} isGcCall @param {unknown} rtTbls @param {XaiStrIntMap} l2b @param {XaiStrSet} codeLbls @param {bigint} sw @param {bigint} f4 @param {bigint} am1 @param {bigint} b1 @param {bigint} aux1 @returns {XaiAmirSt} */
function xavAmirCallPostSt(ins, prevIns, st, fnName, tgt, isGcCall, rtTbls, l2b, codeLbls, sw, f4, soffs1, am1, b1, aux1) {
  const rsp = al_at(st, 0n);
  const nslots = al_at(st, 1n);
  const vk = al_at(st, 5n);
  const rslots = al_at(st, 6n);
  const nfx = al_at(st, 9n);
  const fpm = al_at(st, 10n);
  const ubnds = al_at(st, 11n);
  const um = al_at(st, 12n);
  const framed = xavFlagPm(al_at(st, 2n), 1n);
  const mirIpra = xavRtTbl(rtTbls, 13n, null);
  const isWrs = al_equal(tgt, "rt_x64_wr_slow");
  const ipraCallP = (
    (!al_truthy(isWrs))
      ? (
        (head(ins) === 9n)
          ? (
            stringp(tgt)
              ? (
                al_truthy(xavRtInIpraP(rtTbls, fnName))
                  ? (al_bool((!(mirIpra === null))) && al_bool(mirIpra.has(tgt)))
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
  const wIpra = (al_truthy(ipraCallP) ? (mirIpra.get(tgt) ?? null) : 0n);
  const writesRax = (
    al_bool((!al_truthy(isWrs))) &&
    (al_bool((!al_truthy(ipraCallP))) || al_bool((!((wIpra & 1n) === 0n))))
  );
  const [gset, gclr, _xset, _xclr] = (
  al_truthy(ipraCallP)
    ? [(wIpra & 4038n), (al_truthy(writesRax) ? 1n : 0n), 0n, 0n]
    : xavCallClobberMasks(tgt, rtTbls, xavRtTbl(rtTbls, 8n, new Map()))
);
  const isAllocCall = (al_equal(tgt, "rt_alloc") || al_equal(tgt, "rt_alloc_slow"));
  const isF64abiTgt = (stringp(tgt) ? xavStrEndsWithP(tgt, "$f64") : null);
  const isUserCall = ((!al_truthy(isF64abiTgt)) ? xavMvUserCallP(tgt) : null);
  const retVk = ((al_truthy(isF64abiTgt) || al_truthy(isAllocCall) || al_truthy(xavRtI64UnboxP(tgt))) ? 2n : 1n);
  const vk0 = xavVkClobberMaskLoop(vk, gset, 0n);
  const vk1a = (al_truthy(isWrs) ? xavVkSet(vk0, 10n, 2n) : (al_truthy(writesRax) ? xavVkSet(vk0, 0n, retVk) : vk0));
  const vk1 = (
    (al_truthy(isUserCall) && (!al_truthy(ipraCallP)) && (!(al_equal(tgt, "rt_b_funcall"))))
      ? xavVkSet(xavVkSet(xavVkSet(vk1a, 2n, 1n), 1n, 1n), 8n, 1n)
      : vk1a
  );
  const inMirNhr = xavRtInNhrP(rtTbls, fnName);
  const r12NhrP = (
    al_truthy(inMirNhr)
      ? inMirNhr
      : (al_bool((al_len(fpm) > 0n)) && al_bool((!((al_map_get_or(fpm, 39n, 0n) & 5n) === 0n))))
  );
  const wcall = (gset | gclr);
  const keep = ((wcall ^ 65535n) & 65535n);
  const nam = (al_truthy(isGcCall) ? (al_truthy(isAllocCall) ? 4097n : 4096n) : (al_truthy(isWrs) ? (am1 & keep) : (al_truthy(r12NhrP) ? (am1 & 49160n) : ((am1 & 53256n) | 4096n))));
  const nb1 = (al_truthy(isGcCall) ? 0n : (al_truthy(isWrs) ? (b1 & keep) : (b1 & 53256n)));
  const nauxFx = (() => {
    const fxKeep = (al_truthy(isWrs) ? keep : (((!al_truthy(ipraCallP)) &&
      stringp(tgt) &&
      ((xavRtTbl(rtTbls, 1n, new Map())).has(tgt) || (xavRtTbl(rtTbls, 2n, new Map())).has(tgt))) ? (keep & 53199n) : 49160n));
    const csFx = ((aux1 >> 16n) & fxKeep);
    if ((al_truthy(xavRtFxRetP(tgt)) ||
      (al_truthy(writesRax) &&
        (!al_truthy(isF64abiTgt)) &&
        stringp(tgt) &&
        al_truthy((() => {
          const fxm = xavRtTbl(rtTbls, 22n, null);
          return (al_bool((!(fxm === null))) && al_bool(fxm.has(xavNormCalleeFn(tgt))));
        })())))) {
      return (csFx | 1n);
    } else {
      return csFx;
    }
  })();
  const naux = xavAmirPackAux(0n, nauxFx, 0n);
  const nnfx0 = xavNfxClrMask(nfx, (wcall | (al_truthy(writesRax) ? 1n : 0n)));
  const nnfx = (al_truthy(writesRax) ? xavNfxPut(nnfx0, 0n, xavRtNonfxRetP(tgt)) : nnfx0);
  const nfpm0 = (
    al_truthy(xavFpmBareP(fpm))
      ? fpm
      : xavAmirLlblClr(
        (al_truthy(isWrs) ? xavFpmDelMask(fpm, wcall) : xavFpmCatchChanged(xavFpmDelMask(fpm, wcall))),
        (al_truthy(isWrs) ? wcall : (al_equal(tgt, "rt_tail_guard_chk") ? 0n : gclr))
      )
  );
  const nfpm = xavAmirNzStepCall((al_truthy(isWrs) ? keep : 49160n), fpm, xavAmirHpStepCall(tgt, fpm, nfpm0));
  const ncd = xavAmirCallDeadCd(al_at(st, 13n), tgt, gset, gclr);
  const nflCall = (() => {
    const fc = xavFlagClr(f4, 31232n);
    if ((al_truthy(isUserCall) && (!al_truthy(ipraCallP)))) {
      return xavFlagSet(fc, 16384n);
    } else {
      return fc;
    }
  })();
  const [nub, num] = (al_truthy(ipraCallP) ? [new Map(), 0n] : ((um === 0n) ? [ubnds, 0n] : xavUbndDelMask(ubnds, um, wcall)));
  const nst = xavAmirMkStf(ins, prevIns, st, sw, l2b, codeLbls, rsp, nslots, nflCall, nam, nb1, vk1, (
    (al_truthy(isGcCall) && al_truthy(framed) && al_truthy(xavFlagPm(f4, 1024n)))
      ? xavAmirUninitBelowWindow(al_wrap((rsp + 8n)), -8n, nslots, rslots, true)
      : rslots
  ), soffs1, naux, nnfx, nfpm, nub, num, ncd);
  if ((al_truthy(ipraCallP) && (!(((sw >> 32n) & 2n) === 0n)))) {
    const fkeep = ((al_at(st, 14n) | gset) & (al_truthy(writesRax) ? 4038n : 4039n));
    return xavAmirStCfi(nst, (al_at(nst, 14n) | fkeep), al_at(nst, 15n), al_at(nst, 16n));
  } else {
    return nst;
  }
}

/**
 * "" or why call or trap transfer `op` to `tgt` (state `st` before it) may reach rt_restore_heap_regs, which reloads r12
 * and r13 as the `[rbp-8]` word of every frame on the rbp chain names, while rbp names this frame but `[rbp-8]` is not
 * its verified prologue word, so a word earlier code left there (a forged `0x5A5A5A__`) would hijack r12/r13. After
 * `mov rbp, rsp` (rsp -8) until the prologue push-i, only a `call` of a trap may run: its own return address fills
 * `[rbp-8]` (the compiler's trap frame `push rbp; mov rbp, rsp; call trap`). After `mov rsp, rbp` frees the word,
 * nothing may until `pop rbp` (flag 32768).
 */
// local
/** @param {XaiAmirSt} st @param {bigint} op @param {string} fnName @param {bigint} idx @returns {string} */
function xavAmirFpHdrErr(st, op, tgt, fnName, idx) {
  const fl = al_at(st, 2n);
  if ((al_truthy(xavFlagPm(fl, 1n)) &&
    (!(al_truthy(xavFlagPm(fl, 2n)))) &&
    (!((op === 9n) && (al_at(st, 0n) === -8n) && al_truthy(xavTrapLabelP(tgt)))))) {
    return (fnName + "@" + al_str(idx) + ": R4 violation: call/trap " + ((tgt === null) ? "<indirect>" : al_str(tgt)) + " before the prologue push-i writes the frame header [rbp-8]");
  } else if (al_truthy(xavFlagPm(fl, 32768n))) {
    return (fnName + "@" + al_str(idx) + ": R4 violation: call/trap " + ((tgt === null) ? "<indirect>" : al_str(tgt)) + " after mov rsp, rbp freed the frame header [rbp-8] that rbp still names");
  } else {
    return "";
  }
}

/**
 * Check whether a call or trap transfer to `tgt` is permitted while `r12`/`r13` is borrowed (`fpm[38]` or
 * `fpm[39] != 0`): framed `0x5A5A5A__` callers allow `rt_restore_heap_regs`-backed noreturn traps and `mir-nhr`
 * callees; unframed compact `push r12`/`r13` callers allow only trap-free `mir-nhr` callees (`tk == 0`), or
 * `ipra-noreturn` fatal traps (`tk <= 1`) inside closed-world `--strict-unpriv` no-TC dumps. Returns `""` or why.
 */
// local
/** @param {bigint} op @param {boolean} framed @param {XaiFpMap} fpm @param {boolean} isTrap @param {boolean} isLocalNogc @param {unknown} rtTbls @param {string} fnName @param {bigint} idx @returns {string} */
function xavAmirNhrCallErr(op, tgt, framed, fpm, isTrap, isLocalNogc, rtTbls, fnName, idx) {
  if (((al_len(fpm) === 0n) || ((!fpm.has(38n)) && (al_map_get_or(fpm, 39n, 0n) === 0n)))) {
    return "";
  } else {
    const strictNoalloc = xavRtTbl(rtTbls, 0n, new Map());
    const mirNhr = xavRtTbl(rtTbls, 5n, null);
    const strictP = xavRtStrictUnprivP(rtTbls);
    const dumpNoTc = xavRtTbl(rtTbls, 14n, null);
    const framedNhr = (al_truthy(framed) ? al_bool(fpm.has(38n)) : null);
    const closedFatalOk = ((!al_truthy(framed)) ? (al_truthy(strictP) ? dumpNoTc : null) : null);
    const tnm = ((tgt === null) ? "<indirect>" : al_str(tgt));
    if (al_truthy(isTrap)) {
      if (al_truthy(framedNhr)) {
        return "";
      } else if ((al_truthy(closedFatalOk) && stringp(tgt) && al_truthy(xavAmirIpraNoreturnP(tgt)))) {
        return "";
      } else {
        return (fnName + "@" + al_str(idx) + ": R4 violation: unwinding/non-restorable trap " + tnm + " while r12/r13 borrowed");
      }
    } else if ((op === 59n)) {
      return (fnName + "@" + al_str(idx) + ": R4 violation: heap-register-clobbering call <indirect> while r12/r13 borrowed");
    } else if ((al_truthy(framedNhr) && stringp(tgt) && al_truthy(xavAmirRtNhrSafeP(tgt, strictNoalloc)))) {
      return "";
    } else if ((al_truthy(isLocalNogc) && stringp(tgt))) {
      const ctk = al_map_get_or(mirNhr, tgt, 2n);
      if (al_truthy(framedNhr)) {
        return "";
      } else if ((ctk === 0n)) {
        return "";
      } else if ((al_truthy(closedFatalOk) && (ctk <= 1n))) {
        return "";
      } else {
        return (fnName + "@" + al_str(idx) + ": R4 violation: trap-reaching call " + tnm + " while r12/r13 compact-saved");
      }
    } else {
      return (fnName + "@" + al_str(idx) + ": R4 violation: heap-register-clobbering call " + tnm + " while r12/r13 borrowed");
    }
  }
}

/** Transfer for call (9) / call-r (59): R1 and R4 checks at the safepoint, then the post-call clobbered state. */
// local
/** @param {readonly unknown[]} ins @param {XaiAmirSt} st @param {string} fnName @param {bigint} idx @param {unknown} rtTbls @param {XaiStrIntMap} l2b @param {XaiStrSet} codeLbls @param {bigint} sw @param {bigint} f4 @param {bigint} am1 @param {bigint} b1 @param {bigint} aux1 */
function xavAmirStepCall(ins, prevIns, st, fnName, idx, metaNgc, rtTbls, l2b, codeLbls, sw, f4, soffs1, am1, b1, aux1) {
  const op = head(ins);
  const rsp = al_at(st, 0n);
  const nslots = al_at(st, 1n);
  const flags = al_at(st, 2n);
  const vk = al_at(st, 5n);
  const rslots = al_at(st, 6n);
  const fpm = al_at(st, 10n);
  const framed = xavFlagPm(flags, 1n);
  const hasPushi = xavFlagPm(flags, 2n);
  const strictNoalloc = xavRtTbl(rtTbls, 0n, new Map());
  const mirNhr = xavRtTbl(rtTbls, 5n, null);
  const gcLo = al_wrap((-8n * al_wrap((nslots + 1n))));
  const nhi = ((xavHi(flags) > nslots) ? xavHi(flags) : nslots);
  const tgt = ((op === 9n) ? xavI1(ins) : null);
  const isTrap = ((!(tgt === null)) ? xavTrapLabelP(tgt) : null);
  const isLocalNogc = (
    al_bool((op === 9n)) &&
    (stringp(tgt) && (al_bool((!(mirNhr === null))) && al_bool(mirNhr.has(tgt))))
  );
  const isGcCall = (
    al_bool((!al_truthy(isTrap))) &&
    (
      al_bool((tgt === null)) ||
      (al_bool((!strictNoalloc.has(tgt))) && al_bool((!al_truthy(isLocalNogc))))
    )
  );
  const perr = xavAmirCallProvErr(op, ((op === 59n) ? xavI1(ins) : tgt), st, rtTbls, fnName, idx);
  const nhrCerr = xavAmirNhrCallErr(op, tgt, framed, fpm, isTrap, isLocalNogc, rtTbls, fnName, idx);
  if (((rsp > 0n) || (!((rsp & 7n) === 0n)))) {
    return [null, st, (fnName + "@" + al_str(idx) + ": unaligned/positive rsp=" + al_str(rsp) + " at call")];
  } else if (((!al_truthy(framed)) &&
    (!al_truthy(isTrap)) &&
    al_truthy(isLocalNogc) &&
    (!((rsp & 15n) === 8n)))) {
    return [null, st, (fnName + "@" + al_str(idx) + ": unaligned rsp=" + al_str(rsp) + " at unframed call (need rsp == -8 mod 16)")];
  } else if (((op === 59n) &&
    (al_len(fpm) > 0n) &&
    (!((al_map_get_or(fpm, 36n, 0n) & xavBitm(xavI1(ins))) === 0n)))) {
    return [null, st, (fnName + "@" + al_str(idx) + ": forbidden indirect call-r to local code label")];
  } else if (((op === 9n) &&
    (al_len(fpm) > 0n) &&
    al_truthy(xavAmirLlblRegP(fpm, xavAmirTrampTargetReg(tgt))))) {
    return [null, st, (fnName + "@" + al_str(idx) + ": forbidden indirect transfer through " + tgt + " to local code label in " + xavRegName(xavAmirTrampTargetReg(tgt)))];
  } else if ((al_truthy(isTrap) &&
    al_equal(tgt, "rt_unwind_return") &&
    (!(al_equal(xavAmirDeliverErr(st, 1n), ""))))) {
    return [null, st, (fnName + "@" + al_str(idx) + ": " + xavAmirDeliverErr(st, 1n))];
  } else if (al_truthy(xavAmirNhrUnsavedDeclP(fpm))) {
    return [null, st, (fnName + "@" + al_str(idx) + ": R4 violation: call/trap " + ((tgt === null) ? "<indirect>" : tgt) + " before declared r12/r13 save")];
  } else if ((!(al_equal(nhrCerr, "")))) {
    return [null, st, nhrCerr];
  } else if (((!al_truthy(isGcCall)) && (!(al_equal(xavAmirFpHdrErr(st, op, tgt, fnName, idx), ""))))) {
    return [null, st, xavAmirFpHdrErr(st, op, tgt, fnName, idx)];
  } else if ((al_truthy(isTrap) && (!(al_equal(perr, ""))))) {
    return [null, st, perr];
  } else if (al_truthy(isTrap)) {
    return [true, xavAmirStFin(ins, prevIns, st, sw, l2b, codeLbls, st), null];
  } else if ((al_truthy(isGcCall) && (!(al_truthy(framed) && al_truthy(hasPushi))))) {
    return [null, st, (fnName + "@" + al_str(idx) + ": R4 violation: GC-capable call " + ((tgt === null) ? "<indirect>" : tgt) + " without counted frame header")];
  } else if ((al_truthy(isGcCall) &&
    (metaNgc > 0n) &&
    (nslots < metaNgc) &&
    (!(al_truthy(xavFlagPm(f4, 1024n)))))) {
    return [null, st, (fnName + "@" + al_str(idx) + ": R4 violation: push-i nslots=" + al_str(nslots) + " smaller than required GC slots " + al_str(metaNgc))];
  } else if ((al_truthy(isGcCall) && (nhi > 0n) && (rsp > al_wrap((-8n * al_wrap((nhi + 2n))))))) {
    return [null, st, (fnName + "@" + al_str(idx) + ": R4 violation: nslots=" + al_str(nhi) + " exceeds allocated stack rsp=" + al_str(rsp))];
  } else if ((al_truthy(isGcCall) &&
    (nhi > 0n) &&
    al_truthy(xavAmirRslotsBadP(rslots, framed, hasPushi, nslots, nhi)))) {
    return [null, st, (fnName + "@" + al_str(idx) + ": R1 violation: raw/uninit value live in GC-root slot at call " + ((tgt === null) ? "<indirect>" : tgt))];
  } else if ((al_truthy(isGcCall) &&
    (nhi > 0n) &&
    ((al_truthy(xavFlagPm(f4, 8n)) && (xavVkGet(vk, 3n) === 2n)) ||
      (al_truthy(xavFlagPm(f4, 16n)) && (xavVkGet(vk, 14n) === 2n)) ||
      (al_truthy(xavFlagPm(f4, 32n)) && (xavVkGet(vk, 15n) === 2n))))) {
    return [null, st, (fnName + "@" + al_str(idx) + ": R1 violation: raw unboxed value in callee-saved GC root reg at call " + ((tgt === null) ? "<indirect>" : tgt))];
  } else if ((al_truthy(isGcCall) &&
    al_truthy(xavFlagPm(f4, 1024n)) &&
    al_truthy(framed) &&
    (metaNgc > 0n) &&
    (!(al_equal(xavAmirFpmUncountedGcErr(fpm, 0n, nslots, metaNgc, gcLo), ""))))) {
    return [null, st, (fnName + "@" + al_str(idx) + ": " + xavAmirFpmUncountedGcErr(fpm, 0n, nslots, metaNgc, gcLo))];
  } else if ((!(al_equal(perr, "")))) {
    return [null, st, perr];
  } else {
    return [true, xavAmirCallPostSt(ins, prevIns, st, fnName, tgt, isGcCall, rtTbls, l2b, codeLbls, sw, f4, soffs1, am1, b1, aux1), null];
  }
}

/**
 * Post-call slot-13 word: a user call marks every caller-saved GPR it may leave behind (`gset`) dead and any other
 * call keeps the dead marks of registers it does not return (`gclr`); a multi-value count set or published before
 * the call turns bad; `cd.adr` clears clobbered GPRs, `cd.ptr60` clears clobbered GPRs (and `rax` when overwritten)
 * and sets bit 0 when `tgt` returns a non-fixnum pointer, and sticky bit 20 / bits 53..55 (`k57..59`) are preserved.
 */
// local
/** @param {bigint} cd @param {bigint} gset @param {bigint} gclr @returns {bigint} */
function xavAmirCallDeadCd(cd, tgt, gset, gclr) {
  const wrs = al_equal(tgt, "rt_x64_wr_slow");
  const wcall = (gset | gclr);
  const c0 = xavCdDead(cd);
  const cprev = (c0 & ((gclr ^ 65535n) & 65535n));
  const c1 = ((al_truthy(xavMvUserCallP(tgt)) || al_truthy(wrs)) ? (cprev | gset) : cprev);
  const mv0 = xavCdMv(cd);
  const mv1 = (al_truthy(wrs) ? mv0 : (((mv0 & 7n) >= 2n) ? (mv0 | 8n) : 0n));
  const a0 = xavCdAdr(cd);
  const a1 = (a0 & ((wcall ^ 65535n) & 65535n));
  const p0 = xavCdPtr60(cd);
  const pCl = (p0 & (((wcall | (al_truthy(xavRtNonfxRetP(tgt)) ? 1n : 0n)) ^ 65535n) & 65535n));
  const p1 = ((al_truthy(xavCdNp60P(cd)) && al_truthy(xavRtNonfxRetP(tgt))) ? (pCl | 1n) : pCl);
  if (((c1 === c0) && (mv1 === mv0) && (a1 === a0) && (p1 === p0))) {
    return cd;
  } else {
    return (c1 | (al_wrap((mv1 << 16n)) | ((cd & 135107988822163456n) | (al_wrap((a1 << 21n)) | al_wrap((p1 << 37n))))));
  }
}

/** True when any callee-saved register remains dirty or still has an unpopped compact save slot at function exit. */
// local
/** @param {bigint} f4 @param {XaiFpMap} fpm1 @returns {boolean} */
function xavAmirCsUnrestoredP(f4, fpm1, soffs1) {
  return (
    (!((f4 & 448n) === 0n))
      ? true
      : al_or(
        xavAmirNhrDirtyP(fpm1),
        () => (
          al_bool((!(soffs1 === null))) ||
          (al_bool((al_len(fpm1) > 0n)) && al_bool((!(al_map_get_or(fpm1, 39n, 0n) === 0n))))
        )
      )
  );
}

/**
 * Shared trap-jump check for `jcc` (`op 5/6`) and `jmp` (`op 7/8`): verifies `rt_unwind_return` delivery,
 * declared `r12`/`r13` saves, the frame header word (xav-amir-fp-hdr-err) and `xav-amir-nhr-call-err` in a single
 * evaluation. Returns `""` on pass or why.
 */
// local
/** @param {bigint} op @param {XaiAmirSt} st @param {boolean} framed @param {XaiFpMap} fpm @param {unknown} rtTbls @param {string} fnName @param {bigint} idx @returns {string} */
function xavAmirTrapJmpErr(op, tgt, st, framed, fpm, rtTbls, fnName, idx) {
  if ((al_equal(tgt, "rt_unwind_return") && (!(al_equal(xavAmirDeliverErr(st, 1n), ""))))) {
    return (fnName + "@" + al_str(idx) + ": " + xavAmirDeliverErr(st, 1n));
  } else if ((al_truthy(xavTrapLabelP(tgt)) && al_truthy(xavAmirNhrUnsavedDeclP(fpm)))) {
    return (fnName + "@" + al_str(idx) + ": R4 violation: trap jump " + al_str(tgt) + " before declared r12/r13 save");
  } else if ((al_truthy(xavTrapLabelP(tgt)) && (!(al_equal(xavAmirFpHdrErr(st, op, tgt, fnName, idx), ""))))) {
    return xavAmirFpHdrErr(st, op, tgt, fnName, idx);
  } else if (al_truthy(xavTrapLabelP(tgt))) {
    return xavAmirNhrCallErr(op, tgt, framed, fpm, true, null, rtTbls, fnName, idx);
  } else {
    return "";
  }
}

/**
 * Transfer for conditional tail jcc, ret (21), jmp (7/8) and jmp-r (60) R3 checks; every other instruction updates
 * the value kinds and raw slots (xav-amir-update-vkind). `wm-fl` packs wmask (0..15), is-jtbl-last (bit 16), mv-cmov-p (bit 17).
 */
// local
/** @param {readonly unknown[]} ins @param {bigint} prevVk @param {bigint} prevAux @param {bigint} prevNfx @param {XaiAmirSt} st @param {string} fnName @param {bigint} idx @param {XaiStrIntMap} l2b @param {XaiStrSet} codeLbls @param {unknown} rtTbls @param {bigint} wmFl @param {bigint} f4 @param {bigint} am1 @param {bigint} b1 @param {bigint} aux1 @param {XaiFpMap} fpm1 @param {bigint} cd1 @param {bigint} sw */
function xavAmirStepCtl(ins, prevIns, prevVk, prevAux, prevNfx, st, fnName, idx, l2b, codeLbls, rtTbls, wmFl, f4, soffs1, am1, b1, aux1, fpm1, cd1, sw) {
  const op = head(ins);
  const rsp = al_at(st, 0n);
  const nslots = al_at(st, 1n);
  const flags = al_at(st, 2n);
  const amask = al_at(st, 3n);
  const vk = al_at(st, 5n);
  const rslots = al_at(st, 6n);
  const aux = al_at(st, 8n);
  const nfx = al_at(st, 9n);
  const fpm = al_at(st, 10n);
  const ubnds = al_at(st, 11n);
  const um = al_at(st, 12n);
  const framed = xavFlagPm(flags, 1n);
  const hasPushi = xavFlagPm(flags, 2n);
  const rbpSaved = xavFlagPm(flags, 4n);
  const nhi = ((xavHi(flags) > nslots) ? xavHi(flags) : nslots);
  const wmask = (wmFl & 65535n);
  const isJtblLast = al_bool((!((wmFl & 65536n) === 0n)));
  const mvCmovP = al_bool((!((wmFl & 131072n) === 0n)));
  const jccTerr = (
    ((op === 5n) || (op === 6n))
      ? xavAmirTrapJmpErr(op, xavI2(ins), st, framed, fpm, rtTbls, fnName, idx)
      : ""
  );
  if ((!(al_equal(jccTerr, "")))) {
    return [null, st, jccTerr];
  } else if ((((op === 5n) || (op === 6n)) &&
    (!l2b.has(xavLblKey(xavI2(ins)))) &&
    (!al_truthy(xavTrapLabelP(xavI2(ins)))) &&
    ((!(rsp === 0n)) ||
      al_truthy(framed) ||
      al_truthy(rbpSaved) ||
      al_truthy(xavAmirCsUnrestoredP(f4, fpm1, soffs1)) ||
      ((al_len(fpm) > 0n) && pairp(al_map_get_or(fpm, 35n, null)))))) {
    return [null, st, (fnName + "@" + al_str(idx) + ": R3 violation: conditional tail jcc to " + al_str(xavI2(ins)) + ((!(rsp === 0n)) ? (" with rsp=" + al_str(rsp)) : ((al_truthy(framed) || al_truthy(rbpSaved)) ? " with unpopped frame" : (al_truthy(xavAmirCsUnrestoredP(f4, fpm1, soffs1)) ? " with dirty callee-saved reg" : " with a catch record still installed"))))];
  } else if ((((op === 5n) || (op === 6n)) &&
    (!l2b.has(xavLblKey(xavI2(ins)))) &&
    (!(al_equal(xavAmirCallProvErr(op, xavI2(ins), st, rtTbls, fnName, idx), ""))))) {
    return [null, st, xavAmirCallProvErr(op, xavI2(ins), st, rtTbls, fnName, idx)];
  } else if ((op === 21n)) {
    if ((!(rsp === 0n))) {
      return [null, st, (fnName + "@" + al_str(idx) + ": R3 violation: ret with non-zero rsp=" + al_str(rsp))];
    } else if ((al_truthy(framed) || al_truthy(rbpSaved))) {
      return [null, st, (fnName + "@" + al_str(idx) + ": R3 violation: ret with unpopped frame")];
    } else if (al_truthy(xavAmirCsUnrestoredP(f4, fpm1, soffs1))) {
      return [null, st, (fnName + "@" + al_str(idx) + ": R3 violation: ret with unrestored callee-saved reg")];
    } else if (((al_len(fpm) > 0n) && pairp(al_map_get_or(fpm, 35n, null)))) {
      return [null, st, (fnName + "@" + al_str(idx) + ": R3 violation: ret with a catch record still installed")];
    } else if ((!(al_equal(xavAmirRetProvErr(st, fnName, idx), "")))) {
      return [null, st, xavAmirRetProvErr(st, fnName, idx)];
    } else {
      return [true, xavAmirMkStf(ins, prevIns, st, sw, l2b, codeLbls, rsp, nslots, f4, am1, b1, vk, rslots, soffs1, aux1, nfx, fpm1, ubnds, um, cd1), null];
    }
  } else if (((op === 7n) || (op === 8n))) {
    const tgt = xavI1(ins);
    const jmpTerr = xavAmirTrapJmpErr(op, tgt, st, framed, fpm, rtTbls, fnName, idx);
    if ((!(al_equal(jmpTerr, "")))) {
      return [null, st, jmpTerr];
    } else if (al_equal(tgt, "rt_x64_wr_slow")) {
      return [null, st, (fnName + "@" + al_str(idx) + ": forbidden tail jump to call-only runtime leaf: rt_x64_wr_slow")];
    } else if (((al_len(fpm) > 0n) && al_truthy(xavAmirLlblRegP(fpm, xavAmirTrampTargetReg(tgt))))) {
      return [null, st, (fnName + "@" + al_str(idx) + ": forbidden indirect transfer through " + tgt + " to local code label in " + xavRegName(xavAmirTrampTargetReg(tgt)))];
    } else if (l2b.has(xavLblKey(tgt))) {
      return [true, xavAmirMkStf(ins, prevIns, st, sw, l2b, codeLbls, rsp, nslots, xavFlagClr(f4, 512n), am1, b1, vk, rslots, soffs1, aux1, nfx, fpm1, ubnds, um, cd1), null];
    } else if (al_truthy(xavTrapLabelP(tgt))) {
      if ((!(al_equal(xavAmirCallProvErr(op, tgt, st, rtTbls, fnName, idx), "")))) {
        return [null, st, xavAmirCallProvErr(op, tgt, st, rtTbls, fnName, idx)];
      } else {
        return [true, xavAmirMkStf(ins, prevIns, st, sw, l2b, codeLbls, rsp, nslots, xavFlagClr(f4, 512n), am1, b1, vk, rslots, soffs1, aux1, nfx, fpm1, ubnds, um, cd1), null];
      }
    } else if ((!(rsp === 0n))) {
      return [null, st, (fnName + "@" + al_str(idx) + ": R3 violation: tail jmp to " + al_str(tgt) + " with rsp=" + al_str(rsp))];
    } else if ((al_truthy(framed) || al_truthy(rbpSaved))) {
      return [null, st, (fnName + "@" + al_str(idx) + ": R3 violation: tail jmp to " + al_str(tgt) + " with unpopped frame")];
    } else if (al_truthy(xavAmirCsUnrestoredP(f4, fpm1, soffs1))) {
      return [null, st, (fnName + "@" + al_str(idx) + ": R3 violation: tail jmp to " + al_str(tgt) + " with dirty callee-saved reg")];
    } else if (((al_len(fpm) > 0n) && pairp(al_map_get_or(fpm, 35n, null)))) {
      return [null, st, (fnName + "@" + al_str(idx) + ": R3 violation: tail jmp to " + al_str(tgt) + " with a catch record still installed")];
    } else if ((!(al_equal(xavAmirCallProvErr(op, tgt, st, rtTbls, fnName, idx), "")))) {
      return [null, st, xavAmirCallProvErr(op, tgt, st, rtTbls, fnName, idx)];
    } else {
      return [true, xavAmirMkStf(ins, prevIns, st, sw, l2b, codeLbls, rsp, nslots, f4, am1, b1, vk, rslots, soffs1, aux1, nfx, fpm1, ubnds, um, cd1), null];
    }
  } else if ((op === 60n)) {
    if (al_truthy(isJtblLast)) {
      return [true, xavAmirMkStf(ins, prevIns, st, sw, l2b, codeLbls, rsp, nslots, xavFlagClr(f4, 512n), am1, b1, vk, rslots, soffs1, aux1, nfx, fpm1, ubnds, um, cd1), null];
    } else if (((al_len(fpm) > 0n) && (!((al_map_get_or(fpm, 36n, 0n) & xavBitm(xavI1(ins))) === 0n)))) {
      return [null, st, (fnName + "@" + al_str(idx) + ": forbidden indirect jmp-r to local code label")];
    } else if ((!(rsp === 0n))) {
      return [null, st, (fnName + "@" + al_str(idx) + ": R3 violation: indirect tail jmp-r with rsp=" + al_str(rsp))];
    } else if ((al_truthy(framed) || al_truthy(rbpSaved))) {
      return [null, st, (fnName + "@" + al_str(idx) + ": R3 violation: indirect tail jmp-r with unpopped frame")];
    } else if (al_truthy(xavAmirCsUnrestoredP(f4, fpm1, soffs1))) {
      return [null, st, (fnName + "@" + al_str(idx) + ": R3 violation: indirect tail jmp-r with dirty callee-saved reg")];
    } else if (((al_len(fpm) > 0n) && pairp(al_map_get_or(fpm, 35n, null)))) {
      return [null, st, (fnName + "@" + al_str(idx) + ": R3 violation: indirect tail jmp-r with a catch record still installed")];
    } else if ((!(al_equal(xavAmirCallProvErr(op, xavI1(ins), st, rtTbls, fnName, idx), "")))) {
      return [null, st, xavAmirCallProvErr(op, xavI1(ins), st, rtTbls, fnName, idx)];
    } else {
      return [true, xavAmirMkStf(ins, prevIns, st, sw, l2b, codeLbls, rsp, nslots, f4, am1, b1, vk, rslots, soffs1, aux1, nfx, fpm1, ubnds, um, cd1), null];
    }
  } else {
    if ((!((wmask & 16n) === 0n))) {
      return [null, st, (fnName + "@" + al_str(idx) + ": unauthorized write to rsp")];
    } else if (al_truthy(mvCmovP)) {
      const d = xavI2(ins);
      const s = xavI3(ins);
      const nvk = xavVkSet(vk, d, 1n);
      const nnfx = xavNilmPut(
        xavNfxPut(nfx, d, al_or(xavNfxP(nfx, d), () => xavNfxP(nfx, s))),
        d,
        (al_truthy(xavNilmP(nfx, d)) ? xavNilmP(nfx, s) : null)
      );
      const cf0 = xavFpmDelReg(fpm1, d);
      const cf1 = (((al_len(fpm) > 0n) && fpm.has(s)) ? mapPut(cf0, d, sym("raw")) : cf0);
      const cf2 = (
        ((al_len(fpm) > 0n) && fpm.has(al_wrap((s + 16n))))
          ? mapPut(cf1, al_wrap((d + 16n)), sym("raw"))
          : cf1
      );
      const cm0 = xavCdDead(cd1);
      const cm1 = (cm0 & ((xavBitm(d) ^ 65535n) & 65535n));
      const cm2 = (((xavCdDead(al_at(st, 13n)) & xavBitm(s)) === 0n) ? cm1 : (cm1 | xavBitm(d)));
      const ncd0 = ((cm2 === cm0) ? cd1 : xavCdPack(cm2, xavCdMv(cd1), cd1));
      const ncd = (
        al_truthy(xavAmirAdrRegP(s, amask, aux, fpm, al_at(st, 13n)))
          ? ncd0
          : xavCdClrAdr(ncd0, xavBitm(d))
      );
      return [true, xavAmirMkStf(ins, prevIns, st, sw, l2b, codeLbls, rsp, nslots, xavFlagClr(f4, 512n), am1, b1, nvk, rslots, soffs1, aux1, nnfx, cf2, ubnds, um, ncd), null];
    } else {
      const [nvk0, nrslots, nnfx0] = xavAmirUpdateVkind(
  ins,
  prevIns,
  prevVk,
  prevAux,
  prevNfx,
  rsp,
  framed,
  hasPushi,
  nhi,
  amask,
  aux,
  vk,
  rslots,
  nfx,
  codeLbls,
  fpm,
  al_at(st, 13n)
);
      const nfl = xavFlagClr(f4, 512n);
      const rawLd = (
        ((op === 2n) ||
          (op === 70n) ||
          (op === 44n) ||
          (op === 187n) ||
          (op === 72n) ||
          (op === 73n) ||
          (op === 74n))
          ? xavAmirRawLoadP(ins, st, xavFlagPm(f4, 1024n), aux1)
          : null
      );
      const ldst = (al_truthy(rawLd) ? xavAmirLoadDst(ins) : -1n);
      const nvk = (al_truthy(rawLd) ? xavVkSet(nvk0, ldst, 2n) : nvk0);
      const nnfx1 = xavAmirStepNilm(ins, st, wmask, nnfx0);
      const nnfx = (al_truthy(rawLd) ? xavNilmPut(xavNfxClr(nnfx1, ldst), ldst, null) : nnfx1);
      const ncd = (al_truthy(rawLd) ? xavCdClrPtr60(cd1, xavBitm(ldst)) : cd1);
      return [true, xavAmirMkStf(ins, prevIns, st, (sw & -17179869185n), l2b, codeLbls, rsp, nslots, nfl, am1, b1, nvk, nrslots, soffs1, aux1, nnfx, fpm1, ubnds, um, ncd), null];
    }
  }
}

/**
 * Mark every GPR whose bit is set in `mask` tagged (`1`): on a fixnum-guard edge those registers are proven to hold a
 * value with its low 3 bits clear, i.e. a valid fixnum, whatever raw producer (imul by an odd constant, add of a raw
 * operand) last wrote them, so R1 may root them and arithmetic on two of them stays tagged.
 */
/** @param {bigint} vk @param {bigint} mask @param {bigint} r @returns {bigint} */
function xavVkFxMaskLoop(vk, mask, r) {
  if ((r >= 16n)) {
    return vk;
  } else {
    return xavVkFxMaskLoop((((mask & xavBit(r)) === 0n) ? vk : xavVkSet(vk, r, 1n)), mask, al_wrap((r + 1n)));
  }
}

/**
 * Drop from a fixnum-guard mask the registers R2-03 keeps raw even when their low bits are clear: rsp, rbp, unborrowed
 * r12/r13 (`xav-amir-fixed-adr-mask`), frame- and TC-derived copies (`fpm`, field 10), allocation-pointer copies
 * (`amask`, field 3), untagged heap-object pointers (`aux >> 32`, field 8), local code labels or exact label addresses
 * (fpm keys 36, 37), and extra address-provenance registers (`cd.adr`, slot 13 bits 21..36) of state `st`.
 */
/** @param {bigint} mask @param {XaiAmirSt} st @returns {bigint} */
function xavFxVkMask(mask, st) {
  const fpm = al_at(st, 10n);
  const deny = (xavAmirFixedAdrMask(fpm) | ((al_at(st, 3n) & 65535n) | (((al_at(st, 8n) >> 32n) & 65535n) | (xavCdAdr(al_at(st, 13n)) | (al_truthy(xavFpmBareP(fpm)) ? 0n : (al_map_get_or(fpm, 36n, 0n) | al_map_get_or(fpm, 37n, 0n)))))));
  return xavFxVkMaskLoop((mask & (deny ^ 65535n)), fpm, 0n);
}

/** Clear the bits of `mask` whose register has a frame-pointer or thread-context provenance entry in `fpm`. */
/** @param {bigint} mask @param {XaiFpMap} fpm @param {bigint} r @returns {bigint} */
function xavFxVkMaskLoop(mask, fpm, r) {
  if (((r >= 16n) || al_truthy(xavFpmBareP(fpm)))) {
    return mask;
  } else if (((!((mask & xavBitm(r)) === 0n)) && (fpm.has(r) || fpm.has(al_wrap((r + 16n)))))) {
    return xavFxVkMaskLoop((mask ^ xavBitm(r)), fpm, al_wrap((r + 1n)));
  } else {
    return xavFxVkMaskLoop(mask, fpm, al_wrap((r + 1n)));
  }
}

/** Set the value-kind of every GPR whose bit is set in `mask` to raw (`2`) after a call or exception clobber. */
/** @param {bigint} vk @param {bigint} mask @param {bigint} r @returns {bigint} */
function xavVkClobberMaskLoop(vk, mask, r) {
  if (((mask === 0n) || (r >= 16n))) {
    return vk;
  } else if (((mask & 1n) === 0n)) {
    return xavVkClobberMaskLoop(vk, (mask >> 1n), al_wrap((r + 1n)));
  } else {
    return xavVkClobberMaskLoop(xavVkSet(vk, r, 2n), (mask >> 1n), al_wrap((r + 1n)));
  }
}

/**
 * Return true when `ins` is a multi-value nil-clamping `cmovle` right after `cmp r11, k`
 * with proven `gs:[224] == rsp`, `r11 == gs:[216]`, and a tagged fallback operand `src`.
 */
/** @param {readonly unknown[]} ins @param {boolean} mvCntOk @param {bigint} vk @returns {boolean} */
function xavAmirMvCmovOkP(prevIns, ins, mvCntOk, vk) {
  return (
    al_truthy(mvCntOk)
      ? (
        (!(prevIns === null))
          ? (
            (head(prevIns) === 10n)
              ? (
                (nth(1n, prevIns) === 11n)
                  ? (
                    (head(ins) === 76n)
                      ? (
                        al_equal(nth(1n, ins), "le")
                          ? (
                            (xavVkGet(vk, nth(3n, ins)) === 1n)
                              ? (() => {
                                const k = nth(2n, prevIns);
                                const d = nth(2n, ins);
                                return (
                                  (al_bool((k === 1n)) && al_bool((d === 2n))) ||
                                  ((al_bool((k === 2n)) && al_bool((d === 1n))) || (al_bool((k === 3n)) && al_bool((d === 8n))))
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

/**
 * Return true when basic block `[s, e)` ends with `(70 r 224) (22 r 4) (5|6 "ne" lbl)` (`lbl != fall-blk`),
 * proving `gs:[224] == rsp` (multi-value return active for this frame) on the fallthrough edge.
 */
/** @param {XaiInstVec} imap @param {bigint} s @param {bigint} e @param {XaiStrIntMap} l2b @param {bigint} fallBlk @returns {boolean} */
function xavAmirFallthroughMvMarkerP(imap, s, e, l2b, fallBlk) {
  return (
    (al_wrap((e - s)) >= 3n)
      ? (() => {
        const i2 = al_at(imap, al_wrap((e - 3n)));
        const i1 = al_at(imap, al_wrap((e - 2n)));
        const i0 = al_at(imap, al_wrap((e - 1n)));
        return (
          (head(i2) === 70n)
            ? (
              (nth(2n, i2) === 224n)
                ? (
                  (head(i1) === 22n)
                    ? (
                      (nth(1n, i1) === nth(1n, i2))
                        ? (
                          (nth(2n, i1) === 4n)
                            ? (
                              ((head(i0) === 5n) || (head(i0) === 6n))
                                ? (
                                  al_equal(nth(1n, i0), "ne")
                                    ? (() => {
                                      const tgt = nth(2n, i0);
                                      return al_or(
                                        xavTrapLabelP(tgt),
                                        () => (() => {
                                          const tk = xavLblKey(tgt);
                                          return (al_bool(l2b.has(tk)) && al_bool((!((l2b.get(tk) ?? null) === fallBlk))));
                                        })()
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
      })()
      : null
  );
}

/**
 * Return true when basic block `[s, e)` ends with `(70 9 208) (10 9 0) (5 "e" "rt_unwind_return")`,
 * proving `r9` holds a valid non-null catch-frame pointer on the fallthrough edge.
 */
/** @param {XaiInstVec} imap @param {bigint} s @param {bigint} e @returns {boolean} */
function xavAmirFallthroughCatchPtrP(imap, s, e) {
  return (
    al_bool((al_wrap((e - s)) >= 3n)) &&
    (
      al_equal(al_at(imap, al_wrap((e - 3n))), [70n, 9n, 208n]) &&
      (
        al_equal(al_at(imap, al_wrap((e - 2n))), [10n, 9n, 0n]) &&
        al_equal(al_at(imap, al_wrap((e - 1n))), [5n, "e", "rt_unwind_return"])
      )
    )
  );
}

/**
 * Return true when `imap[idx..end-1]` matches the exact 20-instruction multi-value `h.catch-ret` arena-unwind block
 * that saves MV regs, aligns `rsp`, calls no-GC `rt_arena_unwind_to`, and restores `rsp` and the saved MV regs.
 */
/** @param {XaiInstVec} imap @param {bigint} idx @param {bigint} end @returns {boolean} */
function xavAmirCatchArenaUnwindP(imap, idx, end) {
  return (
    al_bool((al_wrap((idx + 20n)) === end)) &&
    (
      al_equal(al_at(imap, idx), [18n, 7n]) &&
      (
        al_equal(al_at(imap, al_wrap((idx + 1n))), [18n, 2n]) &&
        (
          al_equal(al_at(imap, al_wrap((idx + 2n))), [18n, 1n]) &&
          (
            al_equal(al_at(imap, al_wrap((idx + 3n))), [18n, 8n]) &&
            (
              al_equal(al_at(imap, al_wrap((idx + 4n))), [18n, 9n]) &&
              (
                al_equal(al_at(imap, al_wrap((idx + 5n))), [1n, 10n, 4n]) &&
                (
                  al_equal(al_at(imap, al_wrap((idx + 6n))), [31n, 4n, -16n]) &&
                  (
                    al_equal(al_at(imap, al_wrap((idx + 7n))), [18n, 10n]) &&
                    (
                      al_equal(al_at(imap, al_wrap((idx + 8n))), [12n, 4n, 8n]) &&
                      (
                        al_equal(al_at(imap, al_wrap((idx + 9n))), [2n, 7n, 9n, 8n]) &&
                        (
                          al_equal(al_at(imap, al_wrap((idx + 10n))), [1n, 6n, 9n]) &&
                          (
                            al_equal(al_at(imap, al_wrap((idx + 11n))), [9n, "rt_arena_unwind_to"]) &&
                            (
                              al_equal(al_at(imap, al_wrap((idx + 12n))), [11n, 4n, 8n]) &&
                              (
                                al_equal(al_at(imap, al_wrap((idx + 13n))), [19n, 10n]) &&
                                (
                                  al_equal(al_at(imap, al_wrap((idx + 14n))), [1n, 4n, 10n]) &&
                                  (
                                    al_equal(al_at(imap, al_wrap((idx + 15n))), [19n, 9n]) &&
                                    (
                                      al_equal(al_at(imap, al_wrap((idx + 16n))), [19n, 8n]) &&
                                      (
                                        al_equal(al_at(imap, al_wrap((idx + 17n))), [19n, 1n]) &&
                                        (
                                          al_equal(al_at(imap, al_wrap((idx + 18n))), [19n, 2n]) &&
                                          al_equal(al_at(imap, al_wrap((idx + 19n))), [19n, 7n])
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
 * Return true when `imap[idx..end-1]` is the exact 11-instruction multi-value `h.catch-ret` unwind tail
 * publishing MV count/marker, popping the catch frame, restoring handler `rbp`/`rsp` from `[r9+8]`/`[r9+16]`, and jumping to `[r9+24]`.
 */
/** @param {XaiInstVec} imap @param {bigint} idx @param {bigint} end @returns {boolean} */
function xavAmirCatchRetTailP(imap, idx, end) {
  return (
    (al_wrap((idx + 11n)) === end)
      ? (
        al_truthy((() => {
          const i0 = al_at(imap, idx);
          return (
            pairp(i0) &&
            (
              al_bool((xavListLen(i0) === 3n)) &&
              (
                al_eq(head(i0), 4n) &&
                (
                  al_equal(nth(1n, i0), 11n) &&
                  (
                    numberp(nth(2n, i0)) &&
                    (
                      al_bool((!(f64p(nth(2n, i0))))) &&
                      (al_bool((nth(2n, i0) >= 2n)) && al_bool((nth(2n, i0) <= 8n)))
                    )
                  )
                )
              )
            )
          );
        })())
          ? (
            al_equal(al_at(imap, al_wrap((idx + 1n))), [71n, 216n, 11n]) &&
            (
              al_equal(al_at(imap, al_wrap((idx + 2n))), [2n, 10n, 9n, 16n]) &&
              (
                al_equal(al_at(imap, al_wrap((idx + 3n))), [71n, 224n, 10n]) &&
                (
                  al_equal(al_at(imap, al_wrap((idx + 4n))), [2n, 10n, 9n, 0n]) &&
                  (
                    al_equal(al_at(imap, al_wrap((idx + 5n))), [71n, 208n, 10n]) &&
                    (
                      al_equal(al_at(imap, al_wrap((idx + 6n))), [2n, 5n, 9n, 8n]) &&
                      (
                        al_equal(al_at(imap, al_wrap((idx + 7n))), [2n, 4n, 9n, 16n]) &&
                        (
                          al_equal(al_at(imap, al_wrap((idx + 8n))), [2n, 11n, 9n, 24n]) &&
                          (
                            al_equal(al_at(imap, al_wrap((idx + 9n))), [1n, 0n, 7n]) &&
                            al_equal(al_at(imap, al_wrap((idx + 10n))), [60n, 11n])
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
}

/** Delete the `'fx` entries among keys `ks` of overflow map `ov`. */
/** @param {XaiIntList} ks @param {XaiRslotsOv} ov @returns {XaiRslotsOv} */
function xavRslotsDropFxLoop(ks, ov) {
  if ((ks === null)) {
    return ov;
  } else if (al_eq((ov.get(head(ks)) ?? null), sym("fx"))) {
    return xavRslotsDropFxLoop(tail(ks), mapDel(ov, head(ks)));
  } else {
    return xavRslotsDropFxLoop(tail(ks), ov);
  }
}

/** Raw-slot map without its `'fx` proofs (they become clean, i.e. tagged), for the registration edge of a handler. */
/** @param {XaiRslotsMap} rslots @returns {XaiRslotsMap} */
function xavRslotsDropFx(rslots) {
  if (al_eq(rslots, 0n)) {
    return 0n;
  } else if (numberp(rslots)) {
    return xavRsWordDropFx(rslots, rslots, 0n);
  } else {
    const w0 = head(rslots);
    const w1 = head(tail(rslots));
    const ov = tail(tail(rslots));
    const nw0 = xavRsWordDropFx(w0, w0, 0n);
    const nw1 = xavRsWordDropFx(w1, w1, 0n);
    const nov = ((al_len(ov) === 0n) ? ov : xavRslotsDropFxLoop(mapKeys(ov), ov));
    if (((nw1 === 0n) && (al_len(nov) === 0n))) {
      return nw0;
    } else {
      return cons(nw0, cons(nw1, nov));
    }
  }
}

/**
 * Lea-rip entry `(r L rsp)` of register `r` in `lrip`: `r` still holds label L's raw address from an earlier same-block
 * `lea-rip` executed at entry_rsp-relative `rsp`, or nil.
 */
/** @param {readonly unknown[]} lrip @param {bigint} r */
function xavAmirLripEnt(lrip, r) {
  if ((lrip === null)) {
    return null;
  } else if ((head(head(lrip)) === r)) {
    return head(lrip);
  } else {
    return xavAmirLripEnt(tail(lrip), r);
  }
}

/** Keep the lea-rip provenance entries whose register is outside the write mask `wm`. */
/** @param {readonly unknown[]} lrip @param {bigint} wm @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavAmirLripKill(lrip, wm, acc) {
  if ((lrip === null)) {
    return reverse(acc);
  } else if (((wm & xavBit(head(head(lrip)))) === 0n)) {
    return xavAmirLripKill(tail(lrip), wm, cons(head(lrip), acc));
  } else {
    return xavAmirLripKill(tail(lrip), wm, acc);
  }
}

/**
 * Advance same-block lea-rip provenance across `ins`, executed at entry_rsp-relative `rsp`: drop every register `ins`
 * may write (fail-closed superset, all registers on calls and unknown ops), then record `(15 r L)` as `(r L rsp)`: `r`
 * holds label L's raw address (a named label or a numbered local code label), materialized where rsp was `rsp`.
 */
/** @param {readonly unknown[]} ins @param {readonly unknown[]} lrip @param {bigint} rsp @returns {readonly unknown[]} */
function xavAmirLripStep(ins, lrip, rsp) {
  const wm = xavGprWriteSuperset(ins);
  const kept = (((lrip === null) || (wm === 0n)) ? lrip : xavAmirLripKill(lrip, wm, null));
  if (((head(ins) === 15n) &&
    numberp(nth(1n, ins)) &&
    (stringp(nth(2n, ins)) || numberp(nth(2n, ins))))) {
    return cons([nth(1n, ins), nth(2n, ins), rsp], kept);
  } else {
    return kept;
  }
}

/**
 * Previous instruction handed to the static-object tagging rules and the catch-record handler check: when `ins` tags
 * (lea-rm 14 / add-ri 11) or stores (mov-mr 3) a register that still holds a lea-rip raw address from earlier in the
 * block (a scheduler or the Rule-5d move commute may slot independent instructions in between), the synthetic adjacent
 * `(15 r L rsp)`, whose 4th element is the rsp at that lea-rip (the rsp of the catch edge it emitted); otherwise the
 * real previous instruction.
 */
/** @param {readonly unknown[]} ins @param {readonly unknown[]} lrip */
function xavAmirLripPrev(ins, prevIns, lrip) {
  if ((lrip === null)) {
    return prevIns;
  } else {
    const op = head(ins);
    const r = ((op === 14n) ? nth(2n, ins) : ((op === 11n) ? nth(1n, ins) : ((op === 3n) ? nth(3n, ins) : -1n)));
    const ent = ((r < 0n) ? null : xavAmirLripEnt(lrip, r));
    if ((ent === null)) {
      return prevIns;
    } else {
      return [15n, r, nth(1n, ent), nth(2n, ent)];
    }
  }
}

/** Advance `idx` past any leading `(0 lbl)` label pseudo-instructions inside `[idx, end)`. */
// local
/** @param {XaiInstVec} imap @param {bigint} idx @param {bigint} end @returns {bigint} */
function xavAmirSkipLbls(imap, idx, end) {
  if (((idx < end) && (head(al_at(imap, idx)) === 0n))) {
    return xavAmirSkipLbls(imap, al_wrap((idx + 1n)), end);
  } else {
    return idx;
  }
}

/**
 * True when flag-only `cmp`/`test` `ins` (op 10, 13, 22 or 28) reads r12 or r13 in a mir-nhr function. It must then
 * step through xav-amir-nhr-read-err: a chain of such compares and branches rebuilds all 64 bits of a caller's unsaved
 * heap register in an untainted register.
 */
// local
/** @param {readonly unknown[]} ins @param {bigint} op @param {unknown} rtTbls @param {string} fnName @returns {boolean} */
function xavAmirNhrFlagReadP(ins, op, rtTbls, fnName) {
  return (
    al_truthy((() => {
      const a = xavI1(ins);
      return (
        al_equal(a, 12n)
          ? true
          : (
            al_equal(a, 13n)
              ? true
              : (
                ((op === 22n) || (op === 28n))
                  ? (() => {
                    const b = xavI2(ins);
                    return (al_equal(b, 12n) || al_equal(b, 13n));
                  })()
                  : null
              )
          )
      );
    })())
      ? xavRtInNhrP(rtTbls, fnName)
      : null
  );
}

/**
 * Abstractly execute all MIR instructions in basic block `[idx, end)`, also emitting the catch edges of its throw points
 * into the handler of the innermost catch record this function installed (xav-amir-throw-edge).
 * `next-tail-k` is the MV count (`2..8`) of the block's sole fallthrough `xav-amir-catch-ret-tail-p` successor (or `0`
 * when the successor is not an immediate catch-ret unwind tail, rejecting non-tail `xav-amir-catch-arena-unwind-p`).
 * `lrip` tracks registers still holding a same-block lea-rip address (see xav-amir-lrip-step); it starts empty per block.
 * `jinfo` is `nil` or `(list load-idx tlbl span)` for verified jump-table blocks (enforcing `0 <= idx < span` pre-step).
 * `need` bit 0 enables separate `(ubnds, um)` tracking only in functions that contain jump-table, staged-array or
 * multi-value count sites, bit 1 the closure CFI words only in functions with a CFI sink (xav-amir-verify-fn), bit 2
 * (an r10 reader) the guarded-closure check on every edge back into the entry block (xav-amir-entry-edges-ok-p);
 * `jspan-map` bounds every other jump-table load (xav-amir-pre-step-err).
 */
/** @param {bigint} idx @param {bigint} end @param {XaiInstVec} imap @param {XaiAmirSt} st @param {string} fnName @param {boolean} isJtbl @param {bigint} nextTailK @param {XaiStrIntMap} l2b @param {unknown} rtTbls @param {XaiStrSet} codeLbls @param {XaiEdgeList} catchEdges @param {bigint} prevVk @param {bigint} prevAux @param {bigint} prevNfx @param {readonly unknown[]} lrip @param {bigint} need @param {XaiStrIntMap} jspanMap */
function xavAmirExecBlk(idx, end, imap, st, fnName, metaNgc, isJtbl, jinfo, nextTailK, l2b, rtTbls, codeLbls, catchEdges, prevIns, prevVk, prevAux, prevNfx, lrip, need, jspanMap) {
  if ((idx >= end)) {
    return [true, st, catchEdges, null];
  } else if ((al_truthy(xavFlagPm(al_at(st, 2n), 2048n)) &&
    (al_wrap((idx + 20n)) === end) &&
    al_truthy(xavAmirCatchArenaUnwindP(imap, idx, end)) &&
    al_truthy((() => {
      const rsp = al_at(st, 0n);
      const fl = al_at(st, 2n);
      const soffs = al_at(st, 7n);
      return (
        al_truthy(xavFlagPm(fl, 1n))
          ? (
            al_truthy(xavFlagPm(fl, 2n))
              ? (
                al_bool((!(al_truthy(xavFlagPm(fl, 512n))))) &&
                (
                  al_bool((rsp <= -16n)) &&
                  (
                    al_bool(((rsp & 7n) === 0n)) &&
                    al_bool((!(al_truthy(xavAmirSoffsOverlapP(soffs, al_wrap((rsp - 32n)), al_wrap((rsp + 8n)))))))
                  )
                )
              )
              : null
          )
          : null
      );
    })()))) {
    if (((al_len(al_at(st, 10n)) > 0n) &&
      ((al_at(st, 10n)).has(38n) || (!(al_map_get_or(al_at(st, 10n), 39n, 0n) === 0n))))) {
      return [null, st, catchEdges, (fnName + "@" + al_str(idx) + ": R4 violation: h.catch-ret arena-unwind while r12/r13 borrowed")];
    } else if ((nextTailK <= 0n)) {
      return [null, st, catchEdges, (fnName + "@" + al_str(idx) + ": h.catch-ret arena-unwind block must fall through directly to a catch-ret unwind tail")];
    } else {
      const derr = xavAmirDeliverErr(st, nextTailK);
      const fpm = al_at(st, 10n);
      const f0 = xavFpmCallClobber(fpm, 2049n, 0n);
      const f1 = xavFpmDelMask(f0, 1088n);
      const f2 = (fpm.has(9n) ? mapPut(f1, 6n, (fpm.get(9n) ?? null)) : f1);
      const f3 = (fpm.has(25n) ? mapPut(f2, 22n, (fpm.get(25n) ?? null)) : f2);
      const f4 = mapPut(f3, 10n, xavFpmAddOff(al_at(st, 0n), -40n));
      const [nub, num] = (
  (al_at(st, 12n) === 0n)
    ? [al_at(st, 11n), 0n]
    : xavUbndDelMask(al_at(st, 11n), al_at(st, 12n), 4039n)
);
      const nst = xavAmirMkSt(
        al_at(st, 0n),
        al_at(st, 1n),
        xavFlagClr(al_at(st, 2n), 29184n),
        ((al_at(st, 3n) & 53256n) | 4096n),
        (al_at(st, 4n) & 53256n),
        xavVkClobberMaskLoop(al_at(st, 5n), 3137n, 0n),
        al_at(st, 6n),
        al_at(st, 7n),
        xavAmirPackAux(0n, ((al_at(st, 8n) >> 16n) & 49160n), 0n),
        (al_at(st, 9n) & 62398n),
        xavFpmCatchChanged(f4),
        nub,
        num,
        xavCdClrPtr60(al_at(st, 13n), 3137n)
      );
      const nstc = xavAmirStCfi(
        nst,
        ((al_at(st, 14n) & (17347372908544n ^ -1n)) | 205589569n),
        ((al_at(st, 15n) & 4294967295n) & (264703943n ^ -1n)),
        al_at(st, 16n)
      );
      if (al_equal(derr, "")) {
        return [true, nstc, catchEdges, null];
      } else {
        return [null, st, catchEdges, (fnName + "@" + al_str(idx) + ": " + derr)];
      }
    }
  } else if ((al_truthy(xavFlagPm(al_at(st, 2n), 2048n)) &&
    (al_wrap((idx + 11n)) === end) &&
    al_truthy(xavAmirCatchRetTailP(imap, idx, end)) &&
    al_truthy((() => {
      const rsp = al_at(st, 0n);
      const fl = al_at(st, 2n);
      return (
        al_truthy(xavFlagPm(fl, 1n))
          ? (
            al_truthy(xavFlagPm(fl, 2n))
              ? (
                al_bool((!(al_truthy(xavFlagPm(fl, 512n))))) &&
                (al_bool((rsp <= 0n)) && al_bool(((rsp & 7n) === 0n)))
              )
              : null
          )
          : null
      );
    })()))) {
    const derr = xavAmirDeliverErr(st, xavI2(al_at(imap, idx)));
    if (((al_len(al_at(st, 10n)) > 0n) &&
      ((al_at(st, 10n)).has(38n) || (!(al_map_get_or(al_at(st, 10n), 39n, 0n) === 0n))))) {
      return [null, st, catchEdges, (fnName + "@" + al_str(idx) + ": R4 violation: h.catch-ret unwind tail while r12/r13 borrowed")];
    } else if ((!(al_equal(derr, "")))) {
      return [null, st, catchEdges, (fnName + "@" + al_str(idx) + ": " + derr)];
    } else {
      const [tok, tedges, terr] = xavAmirThrowEdge(al_at(imap, idx), st, st, true, l2b, fnName, idx, catchEdges);
      if ((tok === null)) {
        return [null, st, catchEdges, terr];
      } else {
        return [true, st, tedges, null];
      }
    }
  } else {
    const ins = al_at(imap, idx);
    const op = head(ins);
    const curVk = al_at(st, 5n);
    const curAux = al_at(st, 8n);
    const curNfx = al_at(st, 9n);
    if (((!(al_truthy(xavFlagPm(al_at(st, 2n), 512n)))) &&
      ((al_at(st, 13n) & 144115188075855872n) === 0n) &&
      ((op === 0n) ||
        (op === 75n) ||
        (op === 191n) ||
        (op === 267n) ||
        (((op === 10n) || (op === 13n) || (op === 22n) || (op === 28n)) &&
          (!(al_truthy(xavAmirNhrFlagReadP(ins, op, rtTbls, fnName))))) ||
        (((op === 5n) || (op === 6n)) && l2b.has(xavLblKey(xavI2(ins)))) ||
        (((op === 7n) || (op === 8n)) && l2b.has(xavLblKey(xavI1(ins))))))) {
      return xavAmirExecBlk(al_wrap((idx + 1n)), end, imap, st, fnName, metaNgc, isJtbl, jinfo, nextTailK, l2b, rtTbls, codeLbls, catchEdges, ins, curVk, curAux, curNfx, lrip, need, jspanMap);
    } else {
      const isLast = al_bool((idx === al_wrap((end - 1n))));
      const pins = ((lrip === null) ? prevIns : xavAmirLripPrev(ins, prevIns, lrip));
      const cfiP = al_bool((!((need & 2n) === 0n)));
      const jberr = (
        (pairp(jinfo) && (idx === head(jinfo)))
          ? xavAmirJtblBoundsErr(ins, st, xavI1(jinfo), xavI2(jinfo), fnName, idx)
          : xavAmirPreStepErr(ins, op, st, imap, lrip, jspanMap, rtTbls, fnName, idx, cfiP)
      );
      if ((!(al_equal(jberr, "")))) {
        return [null, st, catchEdges, jberr];
      } else {
        const [ok, nst, err] = xavAmirStepInst(ins, pins, prevVk, prevAux, prevNfx, st, fnName, idx, metaNgc, (al_truthy(isLast) ? isJtbl : null), l2b, rtTbls, codeLbls, need);
        if (((ok === null) ||
          (!(al_equal(xavAmirPostStepErr(ins, op, st, imap, fnName, idx, cfiP, (al_truthy(isLast) ? isJtbl : null), need, rtTbls), ""))))) {
          return [null, st, catchEdges, (
            (ok === null)
              ? err
              : xavAmirPostStepErr(ins, op, st, imap, fnName, idx, cfiP, (al_truthy(isLast) ? isJtbl : null), need, rtTbls)
          )];
        } else {
          const [tok, ce1, terr] = (
  al_truthy(xavFpmBareP(al_at(st, 10n)))
    ? [true, catchEdges, ""]
    : xavAmirThrowEdge(ins, st, nst, null, l2b, fnName, idx, catchEdges)
);
          if ((tok === null)) {
            return [null, st, catchEdges, terr];
          } else {
            const ce2 = (
              ((op === 15n) &&
                l2b.has(xavLblKey(xavI2(ins))) &&
                ((l2b.get(xavLblKey(xavI2(ins))) ?? null) > 0n))
                ? cons(
                  cons(
                    (l2b.get(xavLblKey(xavI2(ins))) ?? null),
                    xavAmirHandlerSt(
                      xavAmirStCfiOf(
                        xavAmirMkSt(
                          al_at(nst, 0n),
                          al_at(nst, 1n),
                          al_at(nst, 2n),
                          al_at(nst, 3n),
                          al_at(nst, 4n),
                          al_at(nst, 5n),
                          xavRslotsDropFx(al_at(nst, 6n)),
                          al_at(nst, 7n),
                          al_at(nst, 8n),
                          al_at(nst, 9n),
                          al_at(nst, 10n),
                          al_at(nst, 11n),
                          al_at(nst, 12n),
                          al_at(nst, 13n)
                        ),
                        nst
                      ),
                      al_at(st, 0n),
                      ((al_len(al_at(st, 10n)) === 0n) ? null : al_map_get_or(al_at(st, 10n), 35n, null))
                    )
                  ),
                  ce1
                )
                : ce1
            );
            const nlrip = (((lrip === null) && (!(op === 15n))) ? null : xavAmirLripStep(ins, lrip, al_at(st, 0n)));
            return xavAmirExecBlk(al_wrap((idx + 1n)), end, imap, nst, fnName, metaNgc, isJtbl, jinfo, nextTailK, l2b, rtTbls, codeLbls, ce2, ins, curVk, curAux, curNfx, nlrip, need, jspanMap);
          }
        }
      }
    }
  }
}

/**
 * Check of `ins` at `idx` (state `st` before it) once xav-amir-step-inst accepted it: the closure CFI sink check when
 * `cfi-p` (`jtl`: the jump-table dispatch of the block), then, unless `need` bit 3 asks for the run without it
 * (xav-amir-wl-run), the stack read guard xav-amir-stack-read-err (`rt-tbls` for the Tier-2 window). "" or why.
 */
// local
/** @param {readonly unknown[]} ins @param {bigint} op @param {XaiAmirSt} st @param {XaiInstVec} imap @param {string} fnName @param {bigint} idx @param {boolean} cfiP @param {boolean} jtl @param {bigint} need @param {unknown} rtTbls @returns {string} */
function xavAmirPostStepErr(ins, op, st, imap, fnName, idx, cfiP, jtl, need, rtTbls) {
  const ce = (al_truthy(cfiP) ? xavAmirCfiSinkErr(ins, st, jtl) : "");
  if ((!(al_equal(ce, "")))) {
    return (fnName + "@" + al_str(idx) + ": " + ce);
  } else if ((!((need & 8n) === 0n))) {
    return "";
  } else {
    const se = xavAmirStackReadErr(ins, op, st, imap, idx, rtTbls, fnName);
    if ((!(al_equal(se, "")))) {
      return (fnName + "@" + al_str(idx) + ": " + se);
    } else {
      return xavAmirTransferAdrErr(ins, op, st, imap, jtl, rtTbls, fnName, idx);
    }
  }
}

/** True when register r still holds a same-block `lea-rip` of a jump table (an `xjtbl_` label). */
// local
/** @param {readonly unknown[]} lrip @param {bigint} r @returns {boolean} */
function xavAmirJtblLripP(lrip, r) {
  const ent = xavAmirLripEnt(lrip, r);
  return (pairp(ent) ? (stringp(nth(1n, ent)) ? xavAmirUserNsP(nth(1n, ent), "xjtbl_") : null) : null);
}

/**
 * Pre-step checks of `ins` outside a verified jump-table dispatch load: any other `(44 dst base idx)` load whose base
 * still holds a same-block `lea-rip` of a jump table must index inside that table's span, a rt_tail_guard
 * transfer may forward no call-clobbered dead register its tail callee reads (xav-amir-tg-clob-err), a closure body
 * is entered only through its own closure or a self transfer keeping its entry r10 (xav-amir-cfi-env-err), rt_alloc_clo
 * allocates at least the captured slots its closure body reads (xav-amir-alloc-clo-err), and a decremented fuel store
 * has the exact fuel tick shape (xav-amir-fuel-tick-err; a forged value is refused by xav-amir-cfi-sink-err). "" or why.
 * Without `cfi-p` (a function with no CFI sink, xav-amir-verify-fn) neither closure check can fire: every transfer to
 * rt_alloc_clo is a static CFI sink (xav-inst-needs-cfi-p).
 */
// local
/** @param {readonly unknown[]} ins @param {bigint} op @param {XaiAmirSt} st @param {XaiInstVec} imap @param {readonly unknown[]} lrip @param {XaiStrIntMap} jspanMap @param {unknown} rtTbls @param {string} fnName @param {bigint} idx @param {boolean} cfiP @returns {string} */
function xavAmirPreStepErr(ins, op, st, imap, lrip, jspanMap, rtTbls, fnName, idx, cfiP) {
  if (((op === 44n) && (!(lrip === null)))) {
    const ent = xavAmirLripEnt(lrip, xavI2(ins));
    if ((pairp(ent) && stringp(nth(1n, ent)) && al_truthy(xavAmirUserNsP(nth(1n, ent), "xjtbl_")))) {
      const tlbl = nth(1n, ent);
      if (jspanMap.has(tlbl)) {
        return xavAmirJtblBoundsErr(ins, st, tlbl, (jspanMap.get(tlbl) ?? null), fnName, idx);
      } else {
        return (fnName + "@" + al_str(idx) + ": jump-table load " + tlbl + " missing jump-table metadata");
      }
    } else {
      return "";
    }
  } else if ((((op === 187n) || (op === 196n) || (op === 197n) || (op === 210n)) &&
    (!(lrip === null)) &&
    (al_truthy(xavAmirJtblLripP(lrip, xavI2(ins))) || al_truthy(xavAmirJtblLripP(lrip, xavI3(ins)))))) {
    return (fnName + "@" + al_str(idx) + ": unscaled SIB load from a jump table");
  } else if ((((op === 7n) || (op === 8n) || (op === 9n)) &&
    al_equal(xavI1(ins), "rt_tail_guard") &&
    (!(xavCdDead(al_at(st, 13n)) === 0n)) &&
    (!(al_equal(xavAmirTgClobErr(st, imap, rtTbls, fnName, idx), ""))))) {
    return xavAmirTgClobErr(st, imap, rtTbls, fnName, idx);
  } else if ((al_truthy(cfiP) && (((op >= 5n) && (op <= 9n)) || (op === 59n) || (op === 60n)))) {
    const ce = xavAmirCfiEnvErr(ins, st, imap, rtTbls, idx, fnName);
    if ((!(al_equal(ce, "")))) {
      return (fnName + "@" + al_str(idx) + ": " + ce);
    } else if ((!(al_equal((((op === 5n) || (op === 6n)) ? xavI2(ins) : xavI1(ins)), "rt_alloc_clo")))) {
      return "";
    } else {
      const ae = xavAmirAllocCloErr(st, imap, idx, rtTbls);
      if (al_equal(ae, "")) {
        return "";
      } else {
        return (fnName + "@" + al_str(idx) + ": " + ae);
      }
    }
  } else if (((op === 71n) &&
    al_equal(xavI1(ins), 328n) &&
    al_truthy(xavCfiHasP(al_at(st, 15n), 48n, xavI2(ins))) &&
    (!(al_equal(xavAmirFuelTickErr(ins, imap, idx), ""))))) {
    return (fnName + "@" + al_str(idx) + ": " + xavAmirFuelTickErr(ins, imap, idx));
  } else {
    return "";
  }
}

/**
 * Merge outgoing MIR abstract states into target blocks and push any block whose entry state widened onto the worklist.
 * Propagate outgoing edge states into `in-states` (`!vec` of length `nb + 2`: `0..nb-1` = block states, `nb` = worklist,
 * `nb+1` = error string or nil) in O(1) per edge with zero map allocations.
 */
/** @param {XaiEdgeList} edges @param {readonly unknown[]} inStates @param {bigint} nb @param {XaiIntList} wl @param {string} fnName @unique inStates: (!vec any), -> (!vec any) @returns {readonly unknown[]} */
function xavAmirPropEdges(edges, inStates, nb, wl, fnName) {
  if ((edges === null)) {
    return mapPut(mapPut(inStates, nb, wl), al_wrap((nb + 1n)), null);
  } else {
    const e = head(edges);
    const tgt = head(e);
    const st = tail(e);
    const old = al_at(inStates, tgt);
    if ((old === null)) {
      return xavAmirPropEdges(tail(edges), mapPut(inStates, tgt, st), nb, cons(tgt, wl), fnName);
    } else if (al_eq(old, st)) {
      return xavAmirPropEdges(tail(edges), inStates, nb, wl, fnName);
    } else {
      const [ok, mrg] = xavAmirStMerge(old, st, fnName, tgt);
      if ((ok === null)) {
        return mapPut(mapPut(inStates, nb, wl), al_wrap((nb + 1n)), mrg);
      } else if (al_truthy(xavAmirStEqP(old, mrg))) {
        return xavAmirPropEdges(tail(edges), inStates, nb, wl, fnName);
      } else {
        return xavAmirPropEdges(tail(edges), mapPut(inStates, tgt, mrg), nb, cons(tgt, wl), fnName);
      }
    }
  }
}

/**
 * Recognize AIR switch jump-table dispatch:
 *   (15 base "xjtbl_<id>") (44 dst base idx) [<=3 non-dst-writing reloads] (60 dst)
 * The table may also sit behind an XAO object prefix (`std_xjtbl_1`, xav-amir-user-ns-p), which xav-amir-block-succs
 * then rejects as another unit's table.
 * Collects local "xjta_*" and "xjtd_*" blocks defined in THIS function (never cross-function!). The table load must
 * be the plain 4-operand form (a displacement would read past the table), and no instruction between it and the
 * `jmp dst` may write dst: xav-gpr-write-superset fails closed on calls, call-r and unknown ops (whose GPR write mask
 * is 0 in the rw tables), and a syscall or `rep movs` aborts the match outright, so the jump goes through the table
 * word the load produced.
 */
/** @param {XaiInstVec} imap @param {bigint} startIdx @param {bigint} curIdx @param {bigint} dstReg @param {bigint} rem */
function xavAmirJtblFindMov(imap, startIdx, curIdx, dstReg, rem) {
  if (((curIdx < startIdx) || (rem < 0n))) {
    return null;
  } else {
    const ins = al_at(imap, curIdx);
    const op = head(ins);
    if (((op === 44n) && (nth(1n, ins) === dstReg))) {
      if (((curIdx > startIdx) && (xavListLen(ins) === 4n))) {
        const i2 = al_at(imap, al_wrap((curIdx - 1n)));
        if (((head(i2) === 15n) &&
          (nth(1n, i2) === nth(2n, ins)) &&
          stringp(nth(2n, i2)) &&
          al_truthy(xavAmirUserNsP(nth(2n, i2), "xjtbl_")))) {
          return nth(2n, i2);
        } else {
          return null;
        }
      } else {
        return null;
      }
    } else if (((op === 9n) ||
      (op === 59n) ||
      (op === 53n) ||
      (op === 54n) ||
      (op === 55n) ||
      (op === 243n) ||
      (op === 244n))) {
      return null;
    } else if ((!((xavGprWriteSuperset(ins) & xavBit(dstReg)) === 0n))) {
      return null;
    } else {
      return xavAmirJtblFindMov(imap, startIdx, al_wrap((curIdx - 1n)), dstReg, al_wrap((rem - 1n)));
    }
  }
}

/**
 * Resolve one jump table's emitted .data target label strings into deduplicated local block IDs, failing closed
 * if any target is not a defined local label in `l2b`, and recording all claimed target label keys.
 */
/** @param {string} tlbl @param {XaiStrIntMap} l2b @param {string} fnName @param {XaiIntSet} bseen @param {XaiIntList} bids @param {XaiStrSet} claimed */
function xavAmirResolveJtblTgts(tgts, tlbl, l2b, fnName, bseen, bids, claimed) {
  if ((tgts === null)) {
    return [true, null, reverse(bids), claimed];
  } else {
    const tgt = head(tgts);
    const k = xavLblKey(tgt);
    if ((!l2b.has(k))) {
      return [null, (fnName + ": jump table " + tlbl + " references unknown local label " + tgt), null, claimed];
    } else {
      const bid = (l2b.get(k) ?? null);
      const claimed1 = mapPut(claimed, k, true);
      if (bseen.has(bid)) {
        return xavAmirResolveJtblTgts(tail(tgts), tlbl, l2b, fnName, bseen, bids, claimed1);
      } else {
        return xavAmirResolveJtblTgts(tail(tgts), tlbl, l2b, fnName, mapPut(bseen, bid, true), cons(bid, bids), claimed1);
      }
    }
  }
}

/**
 * Build the verified `xjtbl_* -> target-block-ids` map and the set of all claimed target labels from a function's
 * 6th-element jump-table metadata, rejecting duplicate table entries or unknown targets.
 */
/** @param {XaiStrIntMap} l2b @param {string} fnName @param {XaiJtblMap} jmap @param {XaiStrSet} claimed */
function xavAmirBuildJtblMap(jtbls, l2b, fnName, jmap, claimed) {
  if ((jtbls === null)) {
    return [true, null, jmap, claimed];
  } else {
    const jt = head(jtbls);
    const tlbl = head(jt);
    if (jmap.has(tlbl)) {
      return [null, (fnName + ": duplicate jump-table metadata for " + tlbl), jmap, claimed];
    } else {
      const [ok, err, bids, claimed1] = xavAmirResolveJtblTgts(tail(jt), tlbl, l2b, fnName, new Map(), null, claimed);
      if ((ok === null)) {
        return [null, err, jmap, claimed1];
      } else {
        return xavAmirBuildJtblMap(tail(jtbls), l2b, fnName, mapPut(jmap, tlbl, bids), claimed1);
      }
    }
  }
}

/** Fail closed if any `xjta_*` or `xjtd_*` label defined in the function is omitted from jump-table metadata. */
/** @param {readonly unknown[]} llist @param {XaiStrSet} claimed @param {string} fnName */
function xavAmirCheckUnclaimedJtblLbls(llist, claimed, fnName) {
  if ((llist === null)) {
    return null;
  } else {
    const lbl = head(llist);
    if ((stringp(lbl) &&
      (al_truthy(xavStrStartsWithP(lbl, "xjta_")) || al_truthy(xavStrStartsWithP(lbl, "xjtd_"))) &&
      (!claimed.has(xavLblKey(lbl))))) {
      return (fnName + ": jump-table target label " + lbl + " is unaccounted for in jump-table metadata");
    } else {
      return xavAmirCheckUnclaimedJtblLbls(tail(llist), claimed, fnName);
    }
  }
}

/** Fail closed if any table in jump-table metadata was never reached by a verified `op 60` dispatch in the CFG. */
/** @param {XaiStrList} keys @param {XaiStrSet} seenJtbls @param {string} fnName */
function xavAmirCheckUnreachedJtbls(keys, seenJtbls, fnName) {
  if ((keys === null)) {
    return null;
  } else if ((!seenJtbls.has(head(keys)))) {
    return (fnName + ": jump table " + head(keys) + " in metadata is never reached by any verified dispatch");
  } else {
    return xavAmirCheckUnreachedJtbls(tail(keys), seenJtbls, fnName);
  }
}

/**
 * Compute CFG successors and verified jump-table load site in a single backward scan.
 * Returns `(values succs is-jtbl err disp-tlbl jload-idx)`.
 */
// local
/** @param {bigint} b @param {bigint} nb @param {XaiBlkVec} bmap @param {XaiInstVec} imap @param {readonly unknown[]} llist @param {XaiStrIntMap} l2b @param {string} fnName @param {boolean} hasJtblMeta @param {XaiJtblMap} jtblMap */
function xavAmirBlockSuccsSite(b, nb, bmap, imap, llist, l2b, fnName, hasJtblMeta, jtblMap) {
  const br = al_at(bmap, b);
  const s = head(br);
  const e = tail(br);
  const lastIdx = al_wrap((e - 1n));
  const ins = al_at(imap, lastIdx);
  const op = head(ins);
  if ((op === 60n)) {
    const [jlidx, tlbl] = xavAmirJtblLoadSite(imap, s, al_wrap((lastIdx - 1n)), xavI1(ins), 3n);
    if (((!(tlbl === null)) && (!(al_truthy(stringEqAt(tlbl, 0n, "xjtbl_")))))) {
      return [null, null, (fnName + "@" + al_str(lastIdx) + ": jump-table dispatch through another unit's table " + tlbl), null, -1n];
    } else if ((!(tlbl === null))) {
      if (al_truthy(hasJtblMeta)) {
        if ((!jtblMap.has(tlbl))) {
          return [null, null, (fnName + "@" + al_str(lastIdx) + ": jump-table dispatch " + tlbl + " missing from jump-table metadata"), null, -1n];
        } else {
          const js = (jtblMap.get(tlbl) ?? null);
          if ((js === null)) {
            return [null, null, (fnName + "@" + al_str(lastIdx) + ": empty jump-table target list for " + tlbl), null, -1n];
          } else {
            return [js, true, null, tlbl, jlidx];
          }
        }
      } else {
        return [null, null, (fnName + "@" + al_str(lastIdx) + ": jump-table dispatch " + tlbl + " missing jump-table metadata"), null, -1n];
      }
    } else {
      return [null, null, null, null, -1n];
    }
  } else {
    const [succs, isJtbl, fallErr] = xavBlockSuccs(b, nb, bmap, imap, llist, l2b, fnName);
    return [succs, isJtbl, fallErr, null, -1n];
  }
}

/**
 * Compute CFG successors for a MIR basic block, resolving validated `xjtbl_*` jump-table indirect jumps (`op 60`).
 * Returns (values succs is-jtbl err disp-tlbl).
 */
/** @param {bigint} b @param {bigint} nb @param {XaiBlkVec} bmap @param {XaiInstVec} imap @param {readonly unknown[]} llist @param {XaiStrIntMap} l2b @param {string} fnName @param {boolean} hasJtblMeta @param {XaiJtblMap} jtblMap */
function xavAmirBlockSuccs(b, nb, bmap, imap, llist, l2b, fnName, hasJtblMeta, jtblMap) {
  const [succs, isJtbl, err, disp, _jlidx] = xavAmirBlockSuccsSite(b, nb, bmap, imap, llist, l2b, fnName, hasJtblMeta, jtblMap);
  return [succs, isJtbl, err, disp];
}

/** Refine each rbp slot offset in `slots` to `'fx` when it currently holds a tagged Alien value (`nil`, `'nfx`, `'nfx-nil`, `'fx`). */
// local
/** @param {XaiIntList} slots @param {XaiRslotsMap} rs @returns {XaiRslotsMap} */
function xavAmirRefineFxSlots(slots, rs) {
  if ((slots === null)) {
    return rs;
  } else {
    const off = head(slots);
    const rtag = xavRsGet(rs, off);
    const rs1 = (
      ((rtag === null) ||
        al_eq(rtag, sym("nfx")) ||
        al_eq(rtag, sym("nfx-nil")) ||
        al_eq(rtag, sym("fx")))
        ? xavRsPut(rs, off, sym("fx"))
        : rs
    );
    return xavAmirRefineFxSlots(tail(slots), rs1);
  }
}

/**
 * Pair MIR CFG successors with outgoing state, refining `aux` fixnum provenance, `nfx`, value kinds and the re-tested frame
 * slots `fx-slots` along the fixnum-guard edge (`fx-blk`) and zero-equality edge (`z-blk`), and setting `r9-catch-ptr` (2048)
 * / `mv-marker-ok` (4096) along `fall-blk`.
 */
/** @param {XaiIntList} succs @param {XaiAmirSt} st @param {bigint} fallBlk @param {bigint} fxBlk @param {bigint} fxMask @param {bigint} zBlk @param {bigint} zMask @param {boolean} catchFallP @param {boolean} mvFallP @param {XaiEdgeList} acc @returns {XaiEdgeList} */
function xavAmirMakeEdgesFx(succs, st, fallBlk, fxBlk, fxMask, fxSlot, zBlk, zMask, catchFallP, mvFallP, acc) {
  if ((succs === null)) {
    return acc;
  } else {
    const sb = head(succs);
    const doFx1 = (al_bool((!(fxMask === 0n))) && al_bool((sb === fxBlk)));
    const doZ = (al_bool((!(zMask === 0n))) && al_bool((sb === zBlk)));
    const doFx = (al_truthy(doFx1) ? doFx1 : doZ);
    const doSl0 = (al_bool((fxMask === 0n)) && (al_bool((sb === fxBlk)) && al_bool((!(fxSlot === null)))));
    const em = ((al_truthy(doFx1) ? fxMask : 0n) | (al_truthy(doZ) ? zMask : 0n));
    const doCp = (al_truthy(catchFallP) ? al_bool((sb === fallBlk)) : null);
    const doMv = (al_truthy(mvFallP) ? al_bool((sb === fallBlk)) : null);
    const est = (
      (al_truthy(doFx) || al_truthy(doSl0) || al_truthy(doCp) || al_truthy(doMv))
        ? (() => {
          const fl0 = al_at(st, 2n);
          const fl1 = (al_truthy(doCp) ? xavFlagSet(fl0, 2048n) : fl0);
          const nfl = (al_truthy(doMv) ? xavFlagSet(fl1, 4096n) : fl1);
          const aux = al_at(st, 8n);
          const fvm = (al_truthy(doFx) ? xavFxVkMask(em, st) : 0n);
          const nfxm = ((fvm ^ 65535n) & 65535n);
          const naux = (
            al_truthy(doFx)
              ? xavAmirPackAux((aux & 65535n), (((aux >> 16n) & 65535n) | fvm), (((aux >> 32n) & 65535n) & nfxm))
              : aux
          );
          const doRsl = (
            al_truthy(al_or((al_truthy(doFx1) ? al_bool((!(fvm === 0n))) : null), () => doSl0))
              ? ((!(fxSlot === null)) ? xavFlagPm(fl0, 1n) : null)
              : null
          );
          const nnfx0 = (al_truthy(doFx) ? xavNfxClrMask(al_at(st, 9n), fvm) : al_at(st, 9n));
          const nnfx = (al_truthy(doRsl) ? xavNilsmClrSlots((pairp(fxSlot) ? fxSlot : [fxSlot]), nnfx0) : nnfx0);
          const nvk = (al_truthy(doFx) ? xavVkFxMaskLoop(al_at(st, 5n), fvm, 0n) : al_at(st, 5n));
          const nrs = (
            al_truthy(doRsl)
              ? xavAmirRefineFxSlots((pairp(fxSlot) ? fxSlot : [fxSlot]), al_at(st, 6n))
              : al_at(st, 6n)
          );
          const ncd0 = (() => {
            const cd = al_at(st, 13n);
            if ((al_truthy(doMv) && (!((cd & 262n) === 0n)))) {
              return (cd & (262n ^ -1n));
            } else {
              return cd;
            }
          })();
          const ncd = (al_truthy(doFx) ? xavCdClrPtr60(ncd0, fvm) : ncd0);
          return xavAmirStCfiOf(
            xavAmirMkSt(
              al_at(st, 0n),
              al_at(st, 1n),
              nfl,
              al_at(st, 3n),
              al_at(st, 4n),
              nvk,
              nrs,
              al_at(st, 7n),
              naux,
              nnfx,
              al_at(st, 10n),
              al_at(st, 11n),
              al_at(st, 12n),
              ncd
            ),
            st
          );
        })()
        : st
    );
    return xavAmirMakeEdgesFx(tail(succs), st, fallBlk, fxBlk, fxMask, fxSlot, zBlk, zMask, catchFallP, mvFallP, cons(cons(sb, est), acc));
  }
}

/**
 * Clear a nil-only `nfx` bit (`cd.np60` set, `nfx(r)` set, `cd.ptr60(r)` clear) on edge `nn-blk` where `r != 7` is proven.
 * Sound because every non-nil non-fixnum producer sets `cd.ptr60` under `np60`, except on registers of address
 * provenance (an `adr` register stepped by `add/sub/or/xor r, 0` or `lea d, [b+0]` drops ptr60 but keeps nfx, and a
 * copy into rsp/rbp leaves cd unchanged); those are raw anyway, and the R2-03 deny filter (xav-fx-vk-mask) keeps the
 * refinement off them so the argument holds locally rather than through that invariant.
 */
// local
/** @param {XaiEdgeList} edges @param {bigint} nnBlk @param {bigint} r @param {XaiEdgeList} acc @returns {XaiEdgeList} */
function xavAmirClearNonnilEdges(edges, nnBlk, r, acc) {
  if ((edges === null)) {
    return reverse(acc);
  } else {
    const e = head(edges);
    const sb = head(e);
    const st = tail(e);
    const cd = al_at(st, 13n);
    const nfx = al_at(st, 9n);
    if (((sb === nnBlk) &&
      al_truthy(xavCdNp60P(cd)) &&
      al_truthy(xavNfxP(nfx, r)) &&
      ((xavCdPtr60(cd) & xavBitm(r)) === 0n) &&
      (!(xavFxVkMask(xavBitm(r), st) === 0n)))) {
      const st1 = xavAmirStCfiOf(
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
          xavNilmPut(xavNfxClr(nfx, r), r, null),
          al_at(st, 10n),
          al_at(st, 11n),
          al_at(st, 12n),
          cd
        ),
        st
      );
      return xavAmirClearNonnilEdges(tail(edges), nnBlk, r, cons(cons(sb, st1), acc));
    } else {
      return xavAmirClearNonnilEdges(tail(edges), nnBlk, r, cons(e, acc));
    }
  }
}

/**
 * Target block of the zero edge of a catch-chain emptiness test ending block `[s, e)` (`cmp r, 0` or `test r, r`,
 * then `je`/`jne` between two local blocks) when `r` holds exactly gs:[208] ('ctop) in `st`, else -1.
 */
/** @param {XaiInstVec} imap @param {bigint} s @param {bigint} e @param {XaiStrIntMap} l2b @param {bigint} fallBlk @param {XaiAmirSt} st @returns {bigint} */
function xavAmirCemptyBlk(imap, s, e, l2b, fallBlk, st) {
  const i0 = al_wrap((e - 1n));
  const fpm = al_at(st, 10n);
  if (((al_len(fpm) === 0n) || (i0 < al_wrap((s + 1n))))) {
    return -1n;
  } else {
    const ins0 = al_at(imap, i0);
    const ins1 = al_at(imap, al_wrap((i0 - 1n)));
    const op0 = head(ins0);
    const op1 = head(ins1);
    const r = (((op1 === 28n) && numberp(xavI1(ins1)) && al_equal(xavI1(ins1), xavI2(ins1))) ? xavI1(ins1) : (((op1 === 10n) && numberp(xavI1(ins1)) && al_equal(xavI2(ins1), 0n)) ? xavI1(ins1) : -1n));
    if (((r < 0n) ||
      (r >= 16n) ||
      (!((op0 === 5n) || (op0 === 6n))) ||
      (!(al_eq(xavFpmTcKind(fpm, r), sym("ctop")))))) {
      return -1n;
    } else {
      const cc = xavI1(ins0);
      const tgt = xavI2(ins0);
      const tk = xavLblKey(tgt);
      if (al_equal(cc, "ne")) {
        if ((al_truthy(xavTrapLabelP(tgt)) || (l2b.has(tk) && (!((l2b.get(tk) ?? null) === fallBlk))))) {
          return fallBlk;
        } else {
          return -1n;
        }
      } else if ((al_equal(cc, "e") && l2b.has(tk) && (!((l2b.get(tk) ?? null) === fallBlk)))) {
        return (l2b.get(tk) ?? null);
      } else {
        return -1n;
      }
    }
  }
}

/** Target block of the non-zero edge of the catch-chain emptiness test given already-computed `ce-blk`, else -1. */
// local
/** @param {XaiInstVec} imap @param {bigint} e @param {XaiStrIntMap} l2b @param {bigint} fallBlk @param {bigint} ceBlk @returns {bigint} */
function xavAmirCnonemptyBlkFrom(imap, e, l2b, fallBlk, ceBlk) {
  if ((ceBlk < 0n)) {
    return -1n;
  } else {
    const i0 = al_at(imap, al_wrap((e - 1n)));
    const tk = xavLblKey(xavI2(i0));
    if (al_equal(xavI1(i0), "e")) {
      return fallBlk;
    } else if (l2b.has(tk)) {
      return (l2b.get(tk) ?? null);
    } else {
      return -1n;
    }
  }
}

/**
 * Target block of the in-bounds edge of the h.catch.enter depth check ending block `[s, e)` (`cmp slot, lim` with
 * `slot` exactly the free 'cslot and `lim` exactly `tcb + 63392`), else -1.
 */
/** @param {XaiInstVec} imap @param {bigint} s @param {bigint} e @param {XaiStrIntMap} l2b @param {bigint} fallBlk @param {XaiAmirSt} st @returns {bigint} */
function xavAmirCboundBlk(imap, s, e, l2b, fallBlk, st) {
  const fpm = al_at(st, 10n);
  if (((al_len(fpm) === 0n) || (al_wrap((e - s)) < 2n))) {
    return -1n;
  } else {
    const i1 = al_at(imap, al_wrap((e - 2n)));
    const i0 = al_at(imap, al_wrap((e - 1n)));
    if ((!(al_eq(head(i1), 22n) &&
      (al_eq(head(i0), 5n) || al_eq(head(i0), 6n)) &&
      al_eq(xavFpmTcKind(fpm, xavI1(i1)), sym("cslot")) &&
      al_equal(xavFpmTcProv(fpm, xavI2(i1)), cons(sym("tcb"), 63392n))))) {
      return -1n;
    } else {
      const cc = xavI1(i0);
      const tk = xavLblKey(xavI2(i0));
      const tb = (l2b.has(tk) ? (l2b.get(tk) ?? null) : -1n);
      if ((tb === fallBlk)) {
        return -1n;
      } else if (al_equal(cc, "ae")) {
        return fallBlk;
      } else if ((al_equal(cc, "b") && (tb >= 0n))) {
        return tb;
      } else {
        return -1n;
      }
    }
  }
}

/** `fpm` with each catch-chain fact `(key . value)` of `facts` set (see xav-fpm-drop-catch-facts). */
/** @param {XaiFpMap} fpm @param {readonly unknown[]} facts @returns {XaiFpMap} */
function xavFpmPutFacts(fpm, facts) {
  if ((facts === null)) {
    return fpm;
  } else {
    return xavFpmPutFacts(mapPut(fpm, head(head(facts)), tail(head(facts))), tail(facts));
  }
}

/** Mark the edges of `edges` that enter block `cb` with the catch-chain facts `facts`. */
/** @param {XaiEdgeList} edges @param {bigint} cb @param {readonly unknown[]} facts @param {XaiEdgeList} acc @returns {XaiEdgeList} */
function xavAmirMarkFacts(edges, cb, facts, acc) {
  if ((edges === null)) {
    return reverse(acc);
  } else {
    const ed = head(edges);
    const st = tail(ed);
    const ned = (
      (head(ed) === cb)
        ? cons(
          head(ed),
          xavAmirStCfiOf(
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
              xavFpmPutFacts(al_at(st, 10n), facts),
              al_at(st, 11n),
              al_at(st, 12n),
              al_at(st, 13n)
            ),
            st
          )
        )
        : ed
    );
    return xavAmirMarkFacts(tail(edges), cb, facts, cons(ned, acc));
  }
}

/**
 * Compute static per-block CFG, jump-table, and branch-guard facts once per block so worklist revisits reuse them in O(1).
 * Returns `(values ok desc-or-err)`.
 */
// local
/** @param {bigint} b @param {bigint} nb @param {XaiBlkVec} bmap @param {XaiInstVec} imap @param {readonly unknown[]} llist @param {XaiStrIntMap} l2b @param {string} fnName @param {boolean} hasJtblMeta @param {XaiJtblMap} jtblMap @param {XaiStrIntMap} jspanMap @param {ReadonlyMap<unknown, unknown>} eqM @param {boolean} needUbnd */
function xavAmirBlkDesc(b, nb, bmap, imap, llist, l2b, fnName, hasJtblMeta, jtblMap, jspanMap, eqM, needUbnd) {
  const br = al_at(bmap, b);
  const s = head(br);
  const e = tail(br);
  const nb1 = al_wrap((b + 1n));
  const [succs, isJtbl, fallErr, dispTlbl, jlidx] = xavAmirBlockSuccsSite(b, nb, bmap, imap, llist, l2b, fnName, hasJtblMeta, jtblMap);
  if ((!(fallErr === null))) {
    return [null, fallErr];
  } else {
    const jinfo = (
      al_truthy(isJtbl)
        ? (
          ((dispTlbl === null) || (!jspanMap.has(dispTlbl)) || (jlidx < 0n))
            ? sym("jtbl-err")
            : [jlidx, dispTlbl, (jspanMap.get(dispTlbl) ?? null)]
        )
        : null
    );
    const nextTailK = (
      ((nb1 < nb) && al_equal(succs, [nb1]))
        ? (() => {
          const nbr = al_at(bmap, nb1);
          const ns = xavAmirSkipLbls(imap, head(nbr), tail(nbr));
          if (al_truthy(xavAmirCatchRetTailP(imap, ns, tail(nbr)))) {
            return xavI2(al_at(imap, ns));
          } else {
            return 0n;
          }
        })()
        : 0n
    );
    if (al_eq(jinfo, sym("jtbl-err"))) {
      return [null, (fnName + ": jump-table dispatch " + al_str(dispTlbl) + " failed bounds-site match")];
    } else {
      const [fxBlk, fxMask, zBlk, zMask, fxSlots] = (() => {
  const pre = ((al_len(eqM) === 0n) ? null : (eqM.get(b) ?? null));
  const [gb, gm] = xavFxGuardEdge(imap, s, e, l2b, nb1, (pairp(pre) ? nth(0n, pre) : null));
  const [zb, zm] = xavZeroGuardEdge(imap, s, e, l2b, nb1, (pairp(pre) ? nth(0n, pre) : null));
  if ((gb >= 0n)) {
    return [gb, gm, zb, zm, xavFxGuardSlot(imap, s, e)];
  } else {
    const [ib, im] = xavImplGuardEdge(imap, s, e, l2b, nb1, (pairp(pre) ? nth(1n, pre) : null));
    if ((ib >= 0n)) {
      return [ib, im, zb, zm, xavFxGuardSlot(imap, s, e)];
    } else {
      const [fb, fsl] = xavFxFlagSlotEdge(imap, s, e, l2b, nb1);
      if ((fb >= 0n)) {
        return [fb, 0n, zb, zm, fsl];
      } else {
        return [zb, zm, -1n, 0n, ((zb < 0n) ? null : xavFxGuardSlot(imap, s, e))];
      }
    }
  }
})();
      const [ubBlk, ubReg, ubLim, ubCopy] = (al_truthy(needUbnd) ? xavUbndBranchEdge(imap, s, e, l2b, nb1) : [-1n, -1n, 0n, -1n]);
      const [nnBlk, nnReg] = xavNonnilGuardEdge(imap, s, e, l2b, nb1);
      return [true, [
        s,
        e,
        succs,
        isJtbl,
        dispTlbl,
        jinfo,
        nextTailK,
        fxBlk,
        fxMask,
        zBlk,
        zMask,
        fxSlots,
        ubBlk,
        ubReg,
        ubLim,
        xavAmirFallthroughCatchPtrP(imap, s, e),
        xavAmirFallthroughMvMarkerP(imap, s, e, l2b, nb1),
        (() => {
          const pre = ((al_len(eqM) === 0n) ? null : (eqM.get(b) ?? null));
          return xavAmirCloGuardInfo(
            imap,
            s,
            e,
            l2b,
            nb1,
            (pairp(pre) ? nth(0n, pre) : null),
            (pairp(pre) ? nth(2n, pre) : new Map())
          );
        })(),
        ubCopy,
        nnBlk,
        nnReg
      ]];
    }
  }
}

/**
 * Worklist fixed-point verifier for one lowered x86-64 AIR MIR function, checking CFG safety, R1-R4 GC/ABI invariants,
 * fixnum edges, jump-table bounds, catch-ret unwinds, and catch edges with per-block static fact caching.
 */
/** @param {XaiIntList} wl @param {bigint} nb @param {XaiBlkVec} bmap @param {XaiInstVec} imap @param {readonly unknown[]} llist @param {XaiStrIntMap} l2b @param {readonly unknown[]} inStates @param {string} fnName @param {unknown} rtTbls @param {XaiStrSet} codeLbls @param {boolean} hasJtblMeta @param {XaiJtblMap} jtblMap @param {XaiStrIntMap} jspanMap @param {XaiStrSet} seenJtbls @param {bigint} steps @param {ReadonlyMap<unknown, unknown>} eqM @param {bigint} need @param {readonly unknown[]} bcache @unique inStates: (!vec any), bcache: (!vec any) */
function xavAmirWlLoop(wl, nb, bmap, imap, llist, l2b, inStates, fnName, metaNgc, rtTbls, codeLbls, hasJtblMeta, jtblMap, jspanMap, seenJtbls, steps, eqM, need, bcache) {
  if ((wl === null)) {
    if (al_truthy(hasJtblMeta)) {
      const uerr = xavAmirCheckUnreachedJtbls(mapKeys(jtblMap), seenJtbls, fnName);
      if ((uerr === null)) {
        return [true, "OK"];
      } else {
        return [null, uerr];
      }
    } else {
      return [true, "OK"];
    }
  } else if ((steps <= 0n)) {
    return [null, (fnName + ": AIR MIR CFG verifier exceeded iteration bound")];
  } else {
    const b = head(wl);
    const rem = tail(wl);
    const cached = al_at(bcache, b);
    const [okD, desc] = (
  (!(cached === null))
    ? [true, cached]
    : xavAmirBlkDesc(b, nb, bmap, imap, llist, l2b, fnName, hasJtblMeta, jtblMap, jspanMap, eqM, al_bool((!((need & 1n) === 0n))))
);
    if ((okD === null)) {
      return [null, desc];
    } else {
      const bcache2 = ((!(cached === null)) ? bcache : mapPut(bcache, b, desc)); // !unique
      const s = al_at(desc, 0n);
      const e = al_at(desc, 1n);
      const succs = al_at(desc, 2n);
      const isJtbl = al_at(desc, 3n);
      const dispTlbl = al_at(desc, 4n);
      const seen2 = ((dispTlbl === null) ? seenJtbls : mapPut(seenJtbls, dispTlbl, true));
      const [okB, outSt, cedges, errB] = xavAmirExecBlk(s, e, imap, al_at(inStates, b), fnName, metaNgc, isJtbl, al_at(desc, 5n), al_at(desc, 6n), l2b, rtTbls, codeLbls, null, null, 0n, 0n, 0n, null, need, jspanMap);
      if ((okB === null)) {
        return [null, errB];
      } else {
        const nb1 = al_wrap((b + 1n));
        const fxEdges0 = xavAmirMakeEdgesFx(succs, outSt, nb1, al_at(desc, 7n), al_at(desc, 8n), al_at(desc, 11n), al_at(desc, 9n), al_at(desc, 10n), al_at(desc, 15n), al_at(desc, 16n), null);
        const fxEdges = (
          (al_at(desc, 19n) < 0n)
            ? fxEdges0
            : xavAmirClearNonnilEdges(fxEdges0, al_at(desc, 19n), al_at(desc, 20n), null)
        );
        const ubBlk = al_at(desc, 12n);
        const ubEdges1 = (
          (ubBlk < 0n)
            ? fxEdges
            : xavUbndMarkEdges(fxEdges, ubBlk, al_at(desc, 13n), al_at(desc, 14n), null)
        );
        const ubEdges0 = (
          ((ubBlk < 0n) || (al_at(desc, 18n) < 0n))
            ? ubEdges1
            : xavUbndMarkEdges(ubEdges1, ubBlk, al_at(desc, 18n), al_at(desc, 14n), null)
        );
        const ubEdges2 = ((al_at(desc, 17n) === null) ? ubEdges0 : xavAmirMarkCloEdges(ubEdges0, al_at(desc, 17n), null));
        const ubEdges = (() => {
          const [hpBlk, hpReg, hpD] = xavAmirHpProveEdge(imap, s, e, l2b, nb1, al_at(outSt, 10n));
          if ((hpBlk < 0n)) {
            return ubEdges2;
          } else {
            return xavAmirMarkHpEdges(ubEdges2, hpBlk, hpReg, hpD, null);
          }
        })();
        const nzEdges = (() => {
          const [nzBlk, nzM] = xavNzGuardEdge(
          imap,
          s,
          e,
          l2b,
          nb1,
          (() => {
            const pre = ((al_len(eqM) === 0n) ? null : (eqM.get(b) ?? null));
            if (pairp(pre)) {
              return nth(0n, pre);
            } else {
              return null;
            }
          })()
        );
          if ((nzBlk < 0n)) {
            return ubEdges;
          } else {
            return xavAmirMarkNzEdges(ubEdges, nzBlk, nzM, null);
          }
        })();
        const allEdges = (
          al_truthy(xavFpmBareP(al_at(outSt, 10n)))
            ? ((cedges === null) ? nzEdges : xavAppendFast(nzEdges, cedges))
            : (() => {
              const ceBlk = xavAmirCemptyBlk(imap, s, e, l2b, nb1, outSt);
              const cnBlk = xavAmirCnonemptyBlkFrom(imap, e, l2b, nb1, ceBlk);
              const cbBlk = xavAmirCboundBlk(imap, s, e, l2b, nb1, outSt);
              const ce0 = (
                (ceBlk < 0n)
                  ? nzEdges
                  : xavAmirMarkFacts(nzEdges, ceBlk, [cons(32n, sym("cempty")), cons(34n, sym("cbound"))], null)
              );
              const ce1 = ((cnBlk < 0n) ? ce0 : xavAmirMarkFacts(ce0, cnBlk, [cons(32n, sym("cnonempty"))], null));
              const ce2 = ((cbBlk < 0n) ? ce1 : xavAmirMarkFacts(ce1, cbBlk, [cons(34n, sym("cbound"))], null));
              if ((cedges === null)) {
                return ce2;
              } else {
                return xavAppendFast(ce2, cedges);
              }
            })()
        );
        const ee = (((need & 4n) === 0n) ? "" : xavAmirEntryEdgesErr(allEdges));
        if ((!(al_equal(ee, "")))) {
          return [null, (fnName + "@" + al_str(al_wrap((e - 1n))) + ": " + ee)];
        } else {
          const is2 = xavAmirPropEdges(allEdges, inStates, nb, rem, fnName); // !unique
          const errP = al_at(is2, al_wrap((nb + 1n)));
          if ((!(errP === null))) {
            return [null, errP];
          } else {
            const wl2 = al_at(is2, nb);
            return xavAmirWlLoop(wl2, nb, bmap, imap, llist, l2b, is2, fnName, metaNgc, rtTbls, codeLbls, hasJtblMeta, jtblMap, jspanMap, seen2, al_wrap((steps - 1n)), eqM, need, bcache2);
          }
        }
      }
    }
  }
}

/**
 * Check entry stack guard covering `min-frame` bytes: fast 3-instruction `gs:[504]` guard for frames <= 4096 B,
 * or the 7-instruction frame-sized guard (or 4-instruction huge-frame trap) with verified size and skip target.
 */
/** @param {readonly unknown[]} insts @returns {boolean} */
function xavAmirHasGuardP(insts, minFrame) {
  if ((insts === null)) {
    return null;
  } else if ((pairp(tail(insts)) &&
    pairp(tail(tail(insts))) &&
    al_equal(head(insts), [70n, 11n, 504n]) &&
    (((minFrame <= 4096n) &&
        al_equal(nth(1n, insts), [22n, 4n, 11n]) &&
        al_equal(nth(2n, insts), [5n, "be", "rt_sb_stack_err"])) ||
      (al_equal(nth(1n, insts), [28n, 11n, 11n]) &&
        pairp(nth(2n, insts)) &&
        al_equal(head(nth(2n, insts)), 5n) &&
        al_equal(nth(1n, nth(2n, insts)), "e") &&
        pairp(tail(tail(tail(insts)))) &&
        al_truthy((() => {
          const lok = nth(2n, nth(2n, insts));
          const r3 = tail(tail(tail(insts)));
          return (
            (al_equal(head(r3), [7n, "rt_sb_stack_err"]) &&
              pairp(tail(r3)) &&
              al_equal(nth(1n, r3), [0n, lok]))
              ? true
              : (
                pairp(tail(r3))
                  ? (
                    pairp(tail(tail(r3)))
                      ? (
                        pairp(tail(tail(tail(r3))))
                          ? (
                            pairp(tail(tail(tail(tail(r3)))))
                              ? (
                                pairp(head(r3))
                                  ? (
                                    al_equal(head(head(r3)), 11n)
                                      ? (
                                        al_equal(nth(1n, head(r3)), 11n)
                                          ? (
                                            al_truthy((() => {
                                              const imm = nth(2n, head(r3));
                                              return (
                                                numberp(imm) &&
                                                (al_bool((!f64p(imm))) && (al_bool((imm > 4096n)) && al_bool((imm >= minFrame))))
                                              );
                                            })())
                                              ? (
                                                al_equal(nth(1n, r3), [5n, "b", "rt_sb_stack_err"]) &&
                                                (
                                                  al_equal(nth(2n, r3), [22n, 4n, 11n]) &&
                                                  (al_equal(nth(3n, r3), [5n, "be", "rt_sb_stack_err"]) && al_equal(nth(4n, r3), [0n, lok]))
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
          );
        })()))))) {
    return true;
  } else {
    return xavAmirHasGuardP(tail(insts), minFrame);
  }
}

/**
 * Analysis 1 checks of one MIR function entry `(fn-lbl meta-ngc tot-bytes noguard-p insts [jtbls])`: its own entry
 * label first, the entry stack guard, and every instruction's structure, operand and label bounds. nil or the error.
 */
// local
/** @param {XaiStrSet} fnEntries @param {XaiStrSet} codeLbls @param {boolean} strictP */
function xavAmirFnBoundsErr(fent, ll, fnEntries, codeLbls, strictP, bopts) {
  const flen = (pairp(fent) ? xavListLen(fent) : -1n);
  if ((!((flen === 5n) || (flen === 6n)))) {
    return "malformed AIR MIR function entry";
  } else {
    const fnName = al_str(nth(0n, fent));
    const totBytes = nth(2n, fent);
    const insts = nth(4n, fent);
    const reqFrame = ((numberp(totBytes) && (!f64p(totBytes)) && (totBytes > 0n)) ? (totBytes + 16n) : 0n);
    if (((!pairp(insts)) ||
      (!pairp(head(insts))) ||
      (!(al_eq(head(head(insts)), 0n))) ||
      (!pairp(tail(head(insts)))) ||
      (!(al_equal(xavLblKey(xavI1(head(insts))), xavLblKey(fnName)))))) {
      return (fnName + ": AIR MIR function must start with (0 fn-lbl)");
    } else if (((nth(3n, fent) === null) && (!(al_truthy(xavAmirHasGuardP(insts, reqFrame)))))) {
      return (fnName + ": missing entry stack guard (gs:[504])");
    } else {
      const berr = xavAmirCheckBoundsLoop(
        insts,
        0n,
        fnName,
        ((ll === null) ? new Map() : ll),
        fnEntries,
        codeLbls,
        strictP,
        bopts
      );
      if ((!(berr === null))) {
        return berr;
      } else if (al_truthy(xavBoptsFpxP(bopts))) {
        return null;
      } else {
        return xavAmirFpxGuardErr(insts, fnName, ((flen === 6n) ? nth(5n, fent) : null));
      }
    }
  }
}

/**
 * Worklist verification of one function body from its entry state `in0` (xav-amir-wl-loop; `has-jt` with the jump-table
 * maps): (values ok msg). A rejected body runs once more with `need` bit 3, which turns the stack read guard
 * (xav-amir-stack-read-err) off, and that run's error is the one reported when it has one: the guard only rejects
 * bodies every other rule accepts, so it never changes another rule's diagnostic (rt-tbls slot 17 runs only that
 * second pass, xav-amir-mir-fail-msg). The block-visit budget grows with
 * the block count `nb` (64 visits per block over a base of 40000), as the unwritten-byte sets (fpm key 40) of a large
 * frame can widen a block's entry state many times (a 22,255-instruction -O2 function needs 53,049 visits).
 * Allocate fresh `!vec` state table of size `nb + 2` seeded with entry state `st0` at block 0.
 */
// local
/** @param {bigint} nb @param {XaiAmirSt} st0 @unique -> (!vec any) @returns {readonly unknown[]} */
function xavAmirInitInVec(nb, st0) {
  const v = new Array(al_idx(al_wrap((nb + 2n)))).fill(null); // !unique
  return mapPut(v, 0n, st0);
}

/** Run the MIR CFG worklist verifier for one function, retrying without the stack-read guard to preserve diagnostic priority. */
// local
/** @param {bigint} nb @param {XaiBlkVec} bmap @param {XaiInstVec} imap @param {readonly unknown[]} llist @param {XaiStrIntMap} l2b @param {XaiAmirSt} st0 @param {string} fnName @param {unknown} rtTbls @param {XaiStrSet} codeLbls @param {boolean} hasJt @param {XaiJtblMap} jtblMap @param {XaiStrIntMap} jspanMap @param {ReadonlyMap<unknown, unknown>} eqM @param {bigint} need */
function xavAmirWlRun(nb, bmap, imap, llist, l2b, st0, fnName, metaNgc, rtTbls, codeLbls, hasJt, jtblMap, jspanMap, eqM, need) {
  const fuel = al_wrap((40000n + al_wrap((64n * nb))));
  const [ok, msg] = xavAmirWlLoop([0n], nb, bmap, imap, llist, l2b, xavAmirInitInVec(nb, st0), fnName, metaNgc, rtTbls, codeLbls, hasJt, jtblMap, jspanMap, new Map(), fuel, eqM, (al_truthy(xavRtTbl(rtTbls, 17n, null)) ? (need | 8n) : need), new Array(al_idx(nb)).fill(null));
  if (al_truthy(ok)) {
    return [true, msg];
  } else {
    const [ok2, msg2] = xavAmirWlLoop([0n], nb, bmap, imap, llist, l2b, xavAmirInitInVec(nb, st0), fnName, metaNgc, rtTbls, codeLbls, hasJt, jtblMap, jspanMap, new Map(), fuel, eqM, (need | 8n), new Array(al_idx(nb)).fill(null));
    return [null, (al_truthy(ok2) ? msg : msg2)];
  }
}

/**
 * Verify one AIR-lowered x86-64 MIR function entry `(fn-lbl meta-ngc tot-bytes noguard-p insts [jtbls])` that already
 * passed the module-wide Analysis 1 pre-pass (xav-amir-fn-bounds-err in xav-amir-compute-interproc). A function
 * that reads r10 on entry with no verified producer of its environment (xav-env-ungrounded, rt-tbls slot 11 value t)
 * or that materializes a refused static closure record (xav-sclo-roots, slot 11 value its diagnostic) is rejected
 * once its body verifies (a body error is reported first). The closure CFI words are tracked only when the function has a CFI sink: a static one
 * (xav-inst-needs-cfi-p) or a direct transfer into an r10-reading closure body (rt-tbls slot 10); any other function
 * runs with the fail-closed constant CFI slots of xav-amir-mk-st, which no check consults. A tracked function starts
 * with r10 a guarded closure, and an r10 reader with the EN mark that it is the very closure it was entered with
 * (xav-cfe-en-p; only a reader's self transfers consult it).
 * Populate per-function cached slots `18..21` (`in-mir-nhr`, `in-raw-mv`, `t2-in-b`, `in-mir-ipra`) on a 23-slot vec `rt-tbls` (slot 22 = `fn-fxret`).
 */
// local
/** @param {unknown} rtTbls @param {string} fnName @returns {readonly unknown[]} */
function xavAmirFnRtTbls(rtTbls, fnName) {
  const mnhr = xavRtTbl(rtTbls, 5n, null);
  const inNhr = (al_bool((!(mnhr === null))) && al_bool(mnhr.has(fnName)));
  const rm = xavRtTbl(rtTbls, 16n, null);
  const inRm = (al_bool((!(rm === null))) && al_bool(rm.has(fnName)));
  const t2m = xavRtTbl(rtTbls, 15n, null);
  const t2b = (((!(t2m === null)) && t2m.has(fnName)) ? (t2m.get(fnName) ?? null) : 0n);
  const mip = xavRtTbl(rtTbls, 13n, null);
  const inIp = (al_bool((!(mip === null))) && al_bool(mip.has(fnName)));
  const fxr = xavRtTbl(rtTbls, 22n, null);
  if ((vecp(rtTbls) && (al_len(rtTbls) >= 22n))) {
    return [
      al_at(rtTbls, 0n),
      al_at(rtTbls, 1n),
      al_at(rtTbls, 2n),
      al_at(rtTbls, 3n),
      al_at(rtTbls, 4n),
      mnhr,
      al_at(rtTbls, 6n),
      al_at(rtTbls, 7n),
      al_at(rtTbls, 8n),
      al_at(rtTbls, 9n),
      al_at(rtTbls, 10n),
      al_at(rtTbls, 11n),
      al_at(rtTbls, 12n),
      mip,
      al_at(rtTbls, 14n),
      t2m,
      rm,
      al_at(rtTbls, 17n),
      inNhr,
      inRm,
      t2b,
      inIp,
      fxr
    ];
  } else {
    return [
      xavRtTbl(rtTbls, 0n, new Map()),
      xavRtTbl(rtTbls, 1n, new Map()),
      xavRtTbl(rtTbls, 2n, new Map()),
      xavRtTbl(rtTbls, 3n, new Map()),
      xavRtTbl(rtTbls, 4n, new Map()),
      mnhr,
      xavRtTbl(rtTbls, 6n, null),
      xavRtTbl(rtTbls, 7n, null),
      xavRtTbl(rtTbls, 8n, null),
      xavRtTbl(rtTbls, 9n, null),
      xavRtTbl(rtTbls, 10n, null),
      xavRtTbl(rtTbls, 11n, null),
      xavRtTbl(rtTbls, 12n, null),
      mip,
      xavRtTbl(rtTbls, 14n, null),
      t2m,
      rm,
      xavRtTbl(rtTbls, 17n, null),
      inNhr,
      inRm,
      t2b,
      inIp,
      fxr
    ];
  }
}

/** Verify one x86-64 AIR MIR function entry (stack balance, R1-R4, jump tables, CFI, and closure-environment roots). */
/** @param {XaiStrSet} fnEntries @param {unknown} rtTbls @param {XaiStrSet} codeLbls */
function xavAmirVerifyFn(fent, fnEntries, rtTbls, codeLbls) {
  const flen = (pairp(fent) ? xavListLen(fent) : -1n);
  if ((!((flen === 5n) || (flen === 6n)))) {
    return [null, "malformed AIR MIR function entry", 0n];
  } else {
    const fnName = al_str(nth(0n, fent));
    const metaNgc = nth(1n, fent);
    const ftbls = xavAmirFnRtTbls(rtTbls, fnName);
    const icache = al_at(ftbls, 9n);
    const idxRes = (
      ((!(icache === null)) && icache.has(fnName))
        ? (icache.get(fnName) ?? null)
        : xavIndexFn(nth(4n, fent))
    );
    const n = nth(0n, idxRes);
    const imap = nth(1n, idxRes);
    const bmap = nth(2n, idxRes);
    const nb = nth(3n, idxRes);
    const l2b = nth(4n, idxRes);
    const llist = nth(5n, idxRes);
    const needPtr60 = nth(7n, idxRes);
    const cd0 = (al_truthy(needPtr60) ? 72057594037927936n : 0n);
    const cfiP = (
      (!(nth(8n, idxRes) === null))
        ? true
        : (() => {
          const ec = al_at(ftbls, 10n);
          return (al_bool((!(ec === null))) && al_bool(ec.has(fnName)));
        })()
    );
    const rootV = (() => {
      const er = al_at(ftbls, 11n);
      if ((er === null)) {
        return null;
      } else {
        return al_map_get_or(er, fnName, null);
      }
    })();
    const readerP = xavAmirEnvReaderP(fnName, ftbls);
    const need = (((al_truthy(nth(6n, idxRes)) ? 1n : 0n) | (al_truthy(cfiP) ? 2n : 0n)) | (al_truthy(readerP) ? 4n : 0n));
    const am0 = (al_truthy(al_at(ftbls, 18n)) ? 0n : 4096n);
    const in0 = (
      al_truthy(cfiP)
        ? xavAmirStCfie(
          xavAmirMkSt(0n, 0n, 0n, am0, 0n, 1515543125n, 0n, null, 0n, 0n, new Map(), new Map(), 0n, cd0),
          2049n,
          1024n,
          null,
          (al_truthy(readerP) ? 4294967296n : 0n)
        )
        : xavAmirMkSt(0n, 0n, 0n, am0, 0n, 1515543125n, 0n, null, 0n, 0n, new Map(), new Map(), 0n, cd0)
    );
    const [vok, vmsg, vn] = (
  (flen === 6n)
    ? (() => {
      const [jok, jerr, jtblMap, claimed] = xavAmirBuildJtblMap(nth(5n, fent), l2b, fnName, new Map(), new Map());
      if ((jok === null)) {
        return [null, jerr, n];
      } else {
        const cerr = xavAmirCheckUnclaimedJtblLbls(llist, claimed, fnName);
        const jspanMap = xavAmirBuildJspanMap(nth(5n, fent), new Map());
        if ((!(cerr === null))) {
          return [null, cerr, n];
        } else {
          const [ok, msg] = xavAmirWlRun(nb, bmap, imap, llist, l2b, in0, fnName, metaNgc, ftbls, codeLbls, true, jtblMap, jspanMap, xavAmirCopyEq(n, nb, bmap, imap, llist, l2b, fnName, true, jtblMap), need);
          if (al_truthy(ok)) {
            return [true, "OK", n];
          } else {
            return [null, msg, n];
          }
        }
      }
    })()
    : (() => {
      const [ok, msg] = xavAmirWlRun(nb, bmap, imap, llist, l2b, in0, fnName, metaNgc, ftbls, codeLbls, null, new Map(), new Map(), xavAmirCopyEq(n, nb, bmap, imap, llist, l2b, fnName, null, new Map()), need);
      if (al_truthy(ok)) {
        return [true, "OK", n];
      } else {
        return [null, msg, n];
      }
    })()
);
    if (((!al_truthy(vok)) || (rootV === null))) {
      return [vok, vmsg, vn];
    } else if (stringp(rootV)) {
      return [null, (fnName + rootV), vn];
    } else if (al_truthy(xavEnvExtEntryP(fnName))) {
      return [null, (fnName + ": externally callable entry reads r10 as its closure environment on entry;" + " another unit can enter it without a verified environment"), vn];
    } else if (al_eq(rootV, sym("wp-top"))) {
      return [null, (fnName + ": top-level function reads r10 as its closure environment on entry;" + " the host enters it through its static closure record"), vn];
    } else {
      return [null, (fnName + ": root entrypoint reads r10 as its closure environment on entry, but no verified" + " caller in this dump passes it one (no function that does not read r10 itself reaches it" + " through direct transfers or entry addresses)"), vn];
    }
  }
}

/**
 * Record the jump-table metadata names of `jtbls` (function `fname`) in `owners`: (values owners err), err the first
 * table name already defined by any function.
 */
/** @param {string} fname @param {XaiStrStrMap} owners */
function xavAmirDupJtblNames(jtbls, fname, owners) {
  if ((!pairp(jtbls))) {
    return [owners, null];
  } else if ((!(pairp(head(jtbls)) && stringp(head(head(jtbls)))))) {
    return xavAmirDupJtblNames(tail(jtbls), fname, owners);
  } else {
    const k = head(head(jtbls));
    if (owners.has(k)) {
      return [owners, (fname + ": jump table " + k + " already defined by " + (owners.get(k) ?? null))];
    } else {
      return xavAmirDupJtblNames(tail(jtbls), fname, mapPut(owners, k, ("table of " + fname)));
    }
  }
}

/** Fold xav-amir-dup-jtbl-names over every function entry `(fn-lbl meta-ngc bytes noguard insts [jtbls])`. */
/** @param {readonly unknown[]} fents @param {XaiStrStrMap} owners */
function xavAmirDupJtblFns(fents, owners) {
  if ((!pairp(fents))) {
    return [owners, null];
  } else {
    const fe = head(fents);
    if ((pairp(fe) && (xavListLen(fe) === 6n))) {
      const [o1, err] = xavAmirDupJtblNames(nth(5n, fe), al_str(nth(0n, fe)), owners);
      if ((err === null)) {
        return xavAmirDupJtblFns(tail(fents), o1);
      } else {
        return [o1, err];
      }
    } else {
      return xavAmirDupJtblFns(tail(fents), owners);
    }
  }
}

/** Build the set of all defined function entry labels in a MIR dump so direct call/tailcall targets can be validated. */
/** @param {readonly unknown[]} fents @param {XaiStrSet} m @returns {XaiStrSet} */
function xavAmirCollectEntries(fents, m) {
  if ((fents === null)) {
    return m;
  } else {
    const fe = head(fents);
    const nm = (pairp(fe) ? al_str(nth(0n, fe)) : null);
    return xavAmirCollectEntries(tail(fents), ((nm === null) ? m : mapPut(m, xavLblKey(nm), true)));
  }
}

/** Verify every lowered x86-64 MIR function in a module dump, accumulating total function and instruction counts. */
/** @param {readonly unknown[]} fents @param {XaiStrSet} fnEntries @param {unknown} rtTbls @param {XaiStrSet} codeLbls @param {bigint} nf @param {bigint} ni */
function xavAmirVerifyFnsLoop(fents, fnEntries, rtTbls, codeLbls, nf, ni) {
  if ((fents === null)) {
    return [true, "OK", nf, ni];
  } else {
    const [ok, msg, cnt] = xavAmirVerifyFn(head(fents), fnEntries, rtTbls, codeLbls);
    if ((ok === null)) {
      return [null, msg, nf, ni];
    } else {
      return xavAmirVerifyFnsLoop(tail(fents), fnEntries, rtTbls, codeLbls, al_wrap((nf + 1n)), al_wrap((ni + cnt)));
    }
  }
}

/**
 * Analysis 0 (shape) fused with the label pre-passes in ONE traversal of the instruction stream `insts` of function
 * `fname` (each pass over the parsed dump is memory-bound, so one walk replaces four): every IR instruction must be a
 * proper list headed by a fixnum opcode in 0..242, checked before any later pass reads an operand, so a malformed dump
 * (empty instruction, non-numeric or BigInt opcode, vector, dotted stream) is rejected with a diagnostic instead of
 * crashing. Each label `(0 lbl)` joins the dump's code labels `code-lbls`, the label owners `owners` (a string or
 * numeric label some function already defines, in its stream or as a metadata jump table, is `dup-err`, the first
 * one) and, as a well-formed 2-element label, the function's local labels `ll`. Returns
 * (values shape-err code-lbls owners dup-err ll).
 */
// local
/** @param {bigint} idx @param {string} fname @param {XaiStrSet} codeLbls @param {XaiStrStrMap} owners @param {XaiStrSet} ll */
function xavAmirPreInsts(insts, idx, fname, codeLbls, owners, dupErr, ll) {
  if ((insts === null)) {
    return [null, codeLbls, owners, dupErr, ll];
  } else if ((!pairp(insts))) {
    return [(fname + ": instruction stream is not a proper list"), codeLbls, owners, dupErr, ll];
  } else {
    const ins = head(insts);
    const alen = (pairp(ins) ? xavListLen(ins) : -1n);
    if ((!((alen > 0n) && numberp(head(ins)) && (head(ins) >= 0n) && (head(ins) <= 272n)))) {
      return [(fname + "@" + al_str(idx) + ": malformed IR instruction (expected a proper list headed by an opcode 0..272): " + al_str(ins)), codeLbls, owners, dupErr, ll];
    } else if (((!(al_eq(head(ins), 0n))) || (alen < 2n))) {
      return xavAmirPreInsts(tail(insts), al_wrap((idx + 1n)), fname, codeLbls, owners, dupErr, ll);
    } else {
      const l = xavI1(ins);
      const k = xavLblKey(l);
      const named = (stringp(l) || numberp(l));
      const dup1 = ((!(dupErr === null)) ? dupErr : ((al_truthy(named) && owners.has(k)) ? (fname + ": duplicate label definition " + al_str(l) + " (already defined by " + (owners.get(k) ?? null) + ")") : null));
      return xavAmirPreInsts(tail(insts), al_wrap((idx + 1n)), fname, mapPut(codeLbls, k, true), ((al_truthy(named) && (dup1 === null)) ? mapPut(owners, k, fname) : owners), dup1, (((alen === 2n) && al_truthy(xavLblOperandOkP(l))) ? mapPut(ll, k, true) : ll));
    }
  }
}

/** True when `xs` is a proper list of label strings. */
/** @returns {boolean} */
function xavAmirJtblStrsOkP(xs) {
  if ((xs === null)) {
    return true;
  } else if ((!pairp(xs))) {
    return null;
  } else if ((!stringp(head(xs)))) {
    return null;
  } else {
    return xavAmirJtblStrsOkP(tail(xs));
  }
}

/**
 * Structural check of the optional 6th element `(jtbls)` on an AIR MIR function entry: nil or a proper list of
 * `(jtbl-lbl tgt1 ...)` entries where `jtbl-lbl` starts with `xjtbl_` and every target is a string.
 */
/** @param {string} fnName */
function xavAmirJtblsShapeErr(jtbls, fnName) {
  if ((jtbls === null)) {
    return null;
  } else if ((!pairp(jtbls))) {
    return (fnName + ": malformed AIR MIR jump-table metadata (expected proper list)");
  } else {
    const jt = head(jtbls);
    if ((pairp(jt) &&
      (xavListLen(jt) >= 2n) &&
      stringp(head(jt)) &&
      al_truthy(xavStrStartsWithP(head(jt), "xjtbl_")) &&
      al_truthy(xavAmirJtblStrsOkP(tail(jt))))) {
      return xavAmirJtblsShapeErr(tail(jtbls), fnName);
    } else {
      return (fnName + ": malformed AIR MIR jump-table entry: " + al_str(jt));
    }
  }
}

/**
 * Shape check (meta-ngc in 0..2147483647, then every instruction, then the jump-table metadata) and label pre-passes
 * (xav-amir-pre-insts) over every 5- or 6-element function entry `(fn-lbl meta-ngc bytes noguard insts [jtbls])`, so a
 * BigInt/string field can never reach the fixnum-only pre-passes or step pass; every named entry's own label joins
 * `code-lbls`. Returns (values shape-err code-lbls dup-err llmaps), `llmaps` the local label maps in entry order (nil
 * for a malformed entry); after a shape error the other results are not used.
 */
// local
/** @param {XaiStrSet} codeLbls @param {XaiStrStrMap} owners @param {readonly unknown[]} lls */
function xavAmirPreFns(fents, codeLbls, owners, dupErr, lls) {
  if ((!pairp(fents))) {
    return [null, codeLbls, dupErr, reverse(lls)];
  } else {
    const fe = head(fents);
    const flen = (pairp(fe) ? xavListLen(fe) : -1n);
    const cl0 = (
      (pairp(fe) && (!(nth(0n, fe) === null)))
        ? mapPut(codeLbls, xavLblKey(al_str(nth(0n, fe))), true)
        : codeLbls
    );
    if ((!((flen === 5n) || (flen === 6n)))) {
      return xavAmirPreFns(tail(fents), cl0, owners, dupErr, cons(null, lls));
    } else {
      const ngc = nth(1n, fe);
      const fname = al_str(nth(0n, fe));
      if ((!(numberp(ngc) && (ngc >= 0n) && (ngc <= 2147483647n)))) {
        return [(fname + ": malformed AIR MIR function entry (meta-ngc must be an integer 0..2147483647): " + al_str(ngc)), cl0, dupErr, null];
      } else {
        const [ie, cl1, own1, dup1, ll] = xavAmirPreInsts(nth(4n, fe), 0n, fname, cl0, owners, dupErr, new Map());
        const je = (((ie === null) && (flen === 6n)) ? xavAmirJtblsShapeErr(nth(5n, fe), fname) : null);
        if (((!(ie === null)) || (!(je === null)))) {
          return [((ie === null) ? je : ie), cl1, dup1, null];
        } else {
          return xavAmirPreFns(tail(fents), cl1, own1, dup1, cons(ll, lls));
        }
      }
    }
  }
}

/**
 * Structural pre-check of an (xa-air-mir-dump[-v2] mode air-h air-l mir-fns [rt-air]) form before any pass reads it,
 * fused with the MIR label pre-passes (xav-amir-pre-fns): (values shape-err code-lbls dup-err llmaps), shape-err nil or
 * the diagnostic for a wrong element count (5, or 6 for `-v2`), a `-v2` entry without its evidence element, or a
 * malformed MIR function entry / instruction stream, dup-err nil or the first label
 * defined twice (xav-amir-dup-jtbl-fns records every metadata jump table first; a dotted function list, which
 * xav-verify-air-form-rt rejects before any duplicate is reported, skips it). Every label of a dump must name
 * exactly one place: the direct ELF assembler keeps one label table for the whole program and lets a later definition
 * silently overwrite an earlier one (xa-lbl-put), so a label defined twice would send direct calls, jumps and table
 * words to code this verifier only checked elsewhere or never.
 */
function xavAmirDumpPre(form) {
  if ((!(al_truthy(xavMirDumpLenOkP(xavMirDumpRootOf(form, "x64"), form))))) {
    return ["malformed xa-air-mir-dump (expected 5 elements, or 6 for -v2)", new Map(), null, null];
  } else if (((nth(2n, form) === null) && (nth(3n, form) === null) && (nth(4n, form) === null))) {
    return ["empty xa-air-mir-dump (no AIR or MIR input)", new Map(), null, null];
  } else if ((!(xavMirDumpFormEvErr(form, "x64") === null))) {
    return [("[" + al_str(nth(1n, form)) + " MIR] " + al_str(xavMirDumpFormEvErr(form, "x64"))), new Map(), null, null];
  } else {
    const [owners0, jerr] = (
  (xavListLen(nth(4n, form)) < 0n)
    ? [new Map(), null]
    : xavAmirDupJtblFns(xavMirDumpStripEvFns(nth(4n, form)), new Map())
);
    const [e, codeLbls, dupErr, llmaps] = xavAmirPreFns(xavMirDumpStripEvFns(nth(4n, form)), new Map(), owners0, jerr, null);
    return [((e === null) ? null : ("[" + al_str(nth(1n, form)) + " MIR] " + e)), codeLbls, dupErr, llmaps];
  }
}

/** Verify either an (air-module ...) OR a full (xa-air-mir-dump[-v2] ...) using pre-built runtime tables. */
/** @param {unknown} rtTbls */
function xavVerifyAirFormRt(form, rtTbls) {
  if ((!pairp(form))) {
    return [null, "AIR dump root must be a list", 0n, 0n, 0n];
  } else if (al_equal(xavAirId(head(form)), "air-module")) {
    const [ok, msg, nf] = xavAirVerifyMod(form);
    return [ok, msg, nf, 0n, 0n];
  } else if ((pairp(xavMirDumpRootOf(form, "x64")) && (xavListLen(form) === 6n))) {
    return [null, "rt-air-v1 requires linked-image verification with --image", 0n, 0n, 0n];
  } else if (pairp(xavMirDumpRootOf(form, "x64"))) {
    const [serr, codeLbls, dupErr, llmaps] = xavAmirDumpPre(form);
    if ((!(serr === null))) {
      return [null, serr, 0n, 0n, 0n];
    } else {
      const mode = nth(1n, form);
      const hmod = nth(2n, form);
      const lmod = nth(3n, form);
      const mirFns = xavMirDumpStripEvFns(nth(4n, form));
      const [okH, msgH, nfH] = ((hmod === null) ? [true, "OK", 0n] : xavAirVerifyModOpts(hmod, al_bool((mirFns === null))));
      if ((okH === null)) {
        return [null, ("[" + al_str(mode) + " AIR-H] " + msgH), 0n, 0n, 0n];
      } else {
        const [okL, msgL, nfL] = ((lmod === null) ? [true, "OK", 0n] : xavAirVerifyModOpts(lmod, al_bool((mirFns === null))));
        if ((okL === null)) {
          return [null, ("[" + al_str(mode) + " AIR-L] " + msgL), nfH, 0n, 0n];
        } else if (((!(mirFns === null)) && (xavListLen(mirFns) < 0n))) {
          return [null, ("[" + al_str(mode) + " MIR] malformed mir-fns list (dotted tail)"), al_wrap((nfH + nfL)), 0n, 0n];
        } else {
          const fnEntries = xavAmirCollectEntries(mirFns, new Map());
          const strictP = xavRtStrictUnprivP(rtTbls);
          const bopts = ((al_truthy(xavRtImageFpxP(rtTbls)) ? 1n : 0n) | (al_truthy(xavRtAllowPrivIsaP(rtTbls)) ? 2n : 0n));
          const d4aErr = (
            ((!al_truthy(strictP)) && ((!(hmod === null)) || (!(lmod === null))))
              ? xavAmirCheckUnprivD4aFns(mirFns)
              : null
          );
          if ((!(d4aErr === null))) {
            return [null, ("[" + al_str(mode) + " MIR] " + d4aErr), al_wrap((nfH + nfL)), 0n, 0n];
          } else {
            const [bErr, fnAmasks, fnMvmin, icache, envCallers, envRoots, envExt] = (
  ((mirFns === null) || (!(dupErr === null)))
    ? [null, new Map(), new Map(), new Map(), new Map(), new Map(), new Map()]
    : xavAmirComputeInterproc(mirFns, llmaps, [fnEntries, codeLbls, strictP, bopts])
);
            const fnMvmin1 = (
              ((!(mirFns === null)) && (dupErr === null) && (bErr === null))
                ? xavT2SeedRawMvMvmin(nth(4n, form), lmod, fnMvmin, icache)
                : fnMvmin
            );
            const mirNhr = (
              ((!(mirFns === null)) && (dupErr === null) && (bErr === null))
                ? xavAmirComputeNhrSet(mirFns, xavRtTbl(rtTbls, 0n, new Map()), icache)
                : new Map()
            );
            const mirIpra = (
              ((!(mirFns === null)) && (dupErr === null) && (bErr === null))
                ? xavAmirComputeIpra(mirFns, mirNhr, icache)
                : new Map()
            );
            const fnFxret = (
              ((!(mirFns === null)) && (dupErr === null) && (bErr === null))
                ? xavAmirComputeFxret(mirFns, icache)
                : new Map()
            );
            const dumpNoTc = (
              ((!(mirFns === null)) && (dupErr === null) && (bErr === null))
                ? xavAmirDumpNoTcP(mirFns)
                : null
            );
            const tbls = [
              xavRtTbl(rtTbls, 0n, new Map()),
              xavRtTbl(rtTbls, 1n, new Map()),
              xavRtTbl(rtTbls, 2n, new Map()),
              xavRtTbl(rtTbls, 3n, new Map()),
              xavRtTbl(rtTbls, 4n, new Map()),
              mirNhr,
              strictP,
              fnAmasks,
              fnMvmin1,
              icache,
              envCallers,
              envRoots,
              envExt,
              mirIpra,
              dumpNoTc,
              xavT2InBytesMap(nth(4n, form), lmod, new Map()),
              xavT2RawMvSet(nth(4n, form), lmod),
              null,
              null,
              null,
              0n,
              null,
              fnFxret
            ];
            const [okM, msgM, mFns, mInsts] = ((mirFns === null) ? [true, "OK", 0n, 0n] : ((!(dupErr === null)) ? [null, dupErr, 0n, 0n] : ((!(bErr === null)) ? [null, bErr, 0n, 0n] : xavAmirVerifyFnsLoop(mirFns, fnEntries, tbls, codeLbls, 0n, 0n))));
            if ((okM === null)) {
              return [null, (
                ((!(dupErr === null)) || (!(bErr === null)))
                  ? ("[" + al_str(mode) + " MIR] " + msgM)
                  : xavAmirMirFailMsg(mirFns, fnEntries, tbls, codeLbls, form, lmod, al_str(mode), msgM)
              ), al_wrap((nfH + nfL)), mFns, mInsts];
            } else {
              const v2P = al_equal(nth(1n, xavMirDumpRootOf(form, "x64")), 2n);
              const [okT2, msgT2] = xavX64Tier2VerifyMod(nth(4n, form), lmod, v2P);
              if ((okT2 === null)) {
                return [null, ("[" + al_str(mode) + " MIR-T2] " + msgT2), al_wrap((nfH + nfL)), mFns, mInsts];
              } else {
                return [true, "OK", al_wrap((nfH + nfL)), mFns, mInsts];
              }
            }
          }
        }
      }
    }
  } else {
    return [null, ("unknown AIR dump head: " + al_str(head(form))), 0n, 0n, 0n];
  }
}

/**
 * The error to report when the x86-64 MIR functions `mir-fns` of dump `form` failed verification with `tbls` and `msg`
 * (`mode` tags it): the Tier-2 evidence error (xav-x64-tier2-verify-mod over `lmod`) when the functions verify with the
 * stack read guard off (rt-tbls slot 17) and that evidence fails, as the guard only rejects what every other rule
 * accepts and so must not hide a Tier-2 diagnostic; else `msg` itself as an MIR error.
 */
// local
/** @param {unknown} tbls @param {string} mode @param {string} msg @returns {string} */
function xavAmirMirFailMsg(mirFns, fnEntries, tbls, codeLbls, form, lmod, mode, msg) {
  const [okG, _mg, _gf, _gi] = xavAmirVerifyFnsLoop(mirFns, fnEntries, (vecp(tbls) ? mapPut(tbls, 17n, true) : append(tbls, [true])), codeLbls, 0n, 0n);
  if ((!al_truthy(okG))) {
    return ("[" + mode + " MIR] " + msg);
  } else {
    const [okT2, msgT2] = xavX64Tier2VerifyMod(nth(4n, form), lmod, al_equal(nth(1n, xavMirDumpRootOf(form, "x64")), 2n));
    if (al_truthy(okT2)) {
      return ("[" + mode + " MIR] " + msg);
    } else {
      return ("[" + mode + " MIR-T2] " + msgT2);
    }
  }
}

/** Verify the parsed forms of one dump file: exactly one dump form, since a trailing form would never be verified. */
/** @param {readonly unknown[]} forms @param {unknown} rtTbls @param {string} what @returns {[boolean, string, bigint, bigint, bigint]} */
function xavVerifyAirFormsRt(forms, rtTbls, what) {
  if ((forms === null)) {
    return [null, ("empty AIR file: " + what), 0n, 0n, 0n];
  } else if ((!(tail(forms) === null))) {
    return [null, ("unexpected top-level forms after the AIR dump in " + what), 0n, 0n, 0n];
  } else {
    return xavVerifyAirFormRt(head(forms), rtTbls);
  }
}

/** Read, parse (pure `try-parse-lisp`), and verify an `.airdump` S-expression file using pre-built runtime tables. */
/** @param {string} airPath @param {unknown} rtTbls @caps (!fs-ro !try) @returns {[boolean, string, bigint, bigint, bigint]} */
function xavVerifyAirFileRt(airPath, rtTbls) {
  if ((!al_truthy(xavFileExistsP(airPath)))) {
    return [null, ("AIR file not found: " + airPath), 0n, 0n, 0n];
  } else {
    const rf = xaTry(
      (() => {
        return readFile(airPath);
      })
    );
    if ((!(vecp(rf) && al_eq(al_at(rf, 0n), sym("ok"))))) {
      return [null, ("AIR parse error in " + airPath + ": " + al_str(al_at(rf, 1n))), 0n, 0n, 0n];
    } else {
      const pr = tryParseLisp(al_at(rf, 1n));
      if ((!(vecp(pr) && al_eq(al_at(pr, 0n), sym("ok"))))) {
        return [null, ("AIR parse error in " + airPath + ": " + al_str(al_at(pr, 1n))), 0n, 0n, 0n];
      } else {
        return xavVerifyAirFormsRt(al_at(pr, 1n), rtTbls, airPath);
      }
    }
  }
}

/**
 * Dump `-O2` AIR-H/AIR-L/MIR (running GC slot counts, xa-be-x64-gcd) for one source and verify it with pre-built
 * runtime tables, like xav-verify-lisp-air-rt.
 */
/** @param {string} comp @param {string} lispPath @param {string} td @param {string} tag @param {unknown} rtTbls @caps (!fs-ro !exec !try) */
function xavVerifyLispAirO2Rt(comp, lispPath, td, tag, rtTbls) {
  const ap = xavPathJoin(td, (tag + ".airdump"));
  const [okD, msgD] = xavRunCmd(
  [comp, "--call", "xa-dump-air-mir-o2-to", "--aln-file-arg", lispPath, "--arg", ap],
  ("dump-air-o2 " + tag)
);
  if ((okD === null)) {
    return [null, msgD, 0n, 0n, 0n];
  } else {
    return xavVerifyAirFileRt(ap, rtTbls);
  }
}

/** Dump and verify a `.aln` source file under AIR or M4b using pre-built runtime tables. */
/** @param {string} comp @param {string} lispPath @param {string} td @param {string} tag @param {boolean} m4bP @param {unknown} rtTbls @caps (!fs-ro !exec !try) */
function xavVerifyLispAirRt(comp, lispPath, td, tag, m4bP, rtTbls) {
  const ap = xavPathJoin(td, (tag + ".airdump"));
  const fnName = (al_truthy(m4bP) ? "xa-dump-air-m4b-mir-to" : "xa-dump-air-mir-to");
  const [okD, msgD] = xavRunCmd([comp, "--call", fnName, "--aln-file-arg", lispPath, "--arg", ap], ("dump-air " + tag));
  if ((okD === null)) {
    return [null, msgD, 0n, 0n, 0n];
  } else {
    return xavVerifyAirFileRt(ap, rtTbls);
  }
}

/** True when `v` is an exact integer (never f64) whose low 3 bits are zero (a tagged fixnum / 8-byte aligned offset). */
// local
/** @returns {boolean} */
function xavFxretImm8P(v) {
  return (numberp(v) && (al_bool((!f64p(v))) && al_equal(al_mod(v, 8n), 0n)));
}

/** True when GPR `r` (0..15) is marked proven low-3-bits-zero in 16-bit mask `fxm`. */
// local
/** @param {bigint} fxm @returns {boolean} */
function xavFxretHasP(fxm, r) {
  return (
    al_truthy(fixnump(r))
      ? (al_bool((r >= 0n)) && (al_bool((r < 16n)) && al_bool((!((fxm & xavBitm(r)) === 0n)))))
      : null
  );
}

/** Set GPR `r`'s bit in `fxm`, never marking rsp (4) or rbp (5) as fixnums. */
// local
/** @param {bigint} fxm @returns {bigint} */
function xavFxretSet(fxm, r) {
  if ((al_truthy(fixnump(r)) && (r >= 0n) && (r < 16n) && (!(r === 4n)) && (!(r === 5n)))) {
    return (fxm | xavBitm(r));
  } else {
    return fxm;
  }
}

/** Step `fxm` across one non-call MIR instruction (fail closed via xav-gpr-write-superset on every unmodeled opcode). */
// local
/** @param {readonly unknown[]} ins @param {bigint} fxm @returns {bigint} */
function xavFxretStepNoncall(ins, fxm) {
  const op = head(ins);
  const base = (fxm & ((xavGprWriteSuperset(ins) ^ 65535n) & 65535n));
  switch (op) {
    case 1n:
    {
      if (al_truthy(xavFxretHasP(fxm, xavI2(ins)))) {
        return xavFxretSet(base, xavI1(ins));
      } else {
        return base;
      }
    }
    case 4n:
    {
      if (al_truthy(xavFxretImm8P(xavI2(ins)))) {
        return xavFxretSet(base, xavI1(ins));
      } else {
        return base;
      }
    }
    case 163n:
    {
      const d = xavI1(ins);
      const s = xavI2(ins);
      if ((al_equal(d, s) || (al_truthy(xavFxretHasP(fxm, d)) && al_truthy(xavFxretHasP(fxm, s))))) {
        return xavFxretSet(base, d);
      } else {
        return base;
      }
    }
    case 23n:
    case 25n:
    {
      if ((al_truthy(xavFxretHasP(fxm, xavI1(ins))) && al_truthy(xavFxretHasP(fxm, xavI2(ins))))) {
        return xavFxretSet(base, xavI1(ins));
      } else {
        return base;
      }
    }
    case 24n:
    case 27n:
    {
      const d = xavI1(ins);
      const s = xavI2(ins);
      if ((al_equal(d, s) || (al_truthy(xavFxretHasP(fxm, d)) && al_truthy(xavFxretHasP(fxm, s))))) {
        return xavFxretSet(base, d);
      } else {
        return base;
      }
    }
    case 26n:
    {
      if ((al_truthy(xavFxretHasP(fxm, xavI1(ins))) || al_truthy(xavFxretHasP(fxm, xavI2(ins))))) {
        return xavFxretSet(base, xavI1(ins));
      } else {
        return base;
      }
    }
    case 11n:
    case 12n:
    case 32n:
    case 33n:
    {
      if ((al_truthy(xavFxretHasP(fxm, xavI1(ins))) && al_truthy(xavFxretImm8P(xavI2(ins))))) {
        return xavFxretSet(base, xavI1(ins));
      } else {
        return base;
      }
    }
    case 31n:
    {
      if ((al_truthy(xavFxretHasP(fxm, xavI1(ins))) || al_truthy(xavFxretImm8P(xavI2(ins))))) {
        return xavFxretSet(base, xavI1(ins));
      } else {
        return base;
      }
    }
    case 34n:
    {
      const sh = xavI2(ins);
      if ((al_truthy(xavFxretHasP(fxm, xavI1(ins))) || (al_truthy(fixnump(sh)) && ((sh & 63n) >= 3n)))) {
        return xavFxretSet(base, xavI1(ins));
      } else {
        return base;
      }
    }
    case 56n:
    {
      if (al_truthy(xavFxretHasP(fxm, xavI2(ins)))) {
        return xavFxretSet(base, xavI1(ins));
      } else {
        return base;
      }
    }
    case 57n:
    case 61n:
    {
      if (al_truthy(xavFxretHasP(fxm, xavI1(ins)))) {
        return xavFxretSet(base, xavI1(ins));
      } else {
        return base;
      }
    }
    case 76n:
    {
      if ((al_truthy(xavFxretHasP(fxm, xavI2(ins))) && al_truthy(xavFxretHasP(fxm, xavI3(ins))))) {
        return xavFxretSet(base, xavI2(ins));
      } else {
        return base;
      }
    }
    case 77n:
    {
      if ((al_truthy(xavFxretHasP(fxm, xavI2(ins))) || al_truthy(xavFxretImm8P(xavI3(ins))))) {
        return xavFxretSet(base, xavI1(ins));
      } else {
        return base;
      }
    }
    case 14n:
    {
      if ((al_truthy(xavFxretHasP(fxm, xavI2(ins))) && al_truthy(xavFxretImm8P(xavI3(ins))))) {
        return xavFxretSet(base, xavI1(ins));
      } else {
        return base;
      }
    }
    case 148n:
    {
      const sc = xavI4(ins);
      if ((al_truthy(xavFxretHasP(fxm, xavI2(ins))) &&
        al_truthy(xavFxretImm8P(xavI5(ins))) &&
        al_truthy(fixnump(sc)) &&
        ((sc >= 3n) || al_truthy(xavFxretHasP(fxm, xavI3(ins)))))) {
        return xavFxretSet(base, xavI1(ins));
      } else {
        return base;
      }
    }
    default:
    {
      return base;
    }
  }
}

/** Execute basic block `[i, e)` under candidate fixnum-return set `fxset`: `(values trap-p fxm-out deps)`. */
// local
/** @param {bigint} i @param {bigint} e @param {XaiInstVec} imap @param {bigint} fxm @param {XaiStrSet} fxset @param {readonly unknown[]} deps @returns {[boolean, bigint, readonly unknown[]]} */
function xavFxretExecBlk(i, e, imap, fxm, fxset, deps) {
  if ((i >= e)) {
    return [null, fxm, deps];
  } else {
    const ins = al_at(imap, i);
    const op = head(ins);
    if ((op === 9n)) {
      const tgt = xavI1(ins);
      if (al_truthy(xavTrapLabelP(tgt))) {
        return [true, 0n, deps];
      } else if (al_equal(tgt, "rt_x64_wr_slow")) {
        return xavFxretExecBlk(al_wrap((i + 1n)), e, imap, (fxm & 62463n), fxset, deps);
      } else if (al_truthy(xavRtFxRetP(tgt))) {
        return xavFxretExecBlk(al_wrap((i + 1n)), e, imap, ((fxm & 49160n) | 1n), fxset, deps);
      } else if ((stringp(tgt) &&
        (!(al_truthy(xavStrEndsWithP(tgt, "$f64")))) &&
        (!(al_truthy(xavStrStartsWithP(tgt, "rt_")))) &&
        fxset.has(xavNormCalleeFn(tgt)))) {
        const nt = xavNormCalleeFn(tgt);
        return xavFxretExecBlk(al_wrap((i + 1n)), e, imap, ((fxm & 49160n) | 1n), fxset, cons(nt, deps));
      } else {
        return xavFxretExecBlk(al_wrap((i + 1n)), e, imap, (fxm & 49160n), fxset, deps);
      }
    } else if ((op === 59n)) {
      return xavFxretExecBlk(al_wrap((i + 1n)), e, imap, (fxm & 49160n), fxset, deps);
    } else {
      return xavFxretExecBlk(al_wrap((i + 1n)), e, imap, xavFxretStepNoncall(ins, fxm), fxset, deps);
    }
  }
}

/** Detect `[(25 r r2)] (13|31 r 7) [(140 cc f) (141 f)] (5|6 "e"|"ne" tgt)` at end of `[s, e)`: `(values zf-blk add-m)`. */
// local
/** @param {XaiInstVec} imap @param {bigint} s @param {bigint} e @param {XaiStrIntMap} l2b @param {bigint} fall @param {bigint} nb @returns {[bigint, bigint]} */
function xavFxretGuardEdge(imap, s, e, l2b, fall, nb) {
  const i0 = al_wrap((e - 1n));
  if ((i0 <= s)) {
    return [-1n, 0n];
  } else {
    const last = al_at(imap, i0);
    const lop = head(last);
    if ((!((lop === 5n) || (lop === 6n)))) {
      return [-1n, 0n];
    } else {
      const cc = xavI1(last);
      const tgt = xavI2(last);
      const tb = al_map_get_or(l2b, xavLblKey(tgt), -1n);
      const zfBlk = ((tb === fall) ? -1n : (al_equal(cc, "e") ? tb : (al_equal(cc, "ne") ? ((fall < nb) ? fall : -1n) : -1n)));
      if ((zfBlk < 0n)) {
        return [-1n, 0n];
      } else {
        const [k, killM] = xavFxGuardPreJcc(imap, s, i0);
        if ((k < s)) {
          return [-1n, 0n];
        } else {
          const ins1 = al_at(imap, k);
          const op1 = head(ins1);
          const r = ((((op1 === 13n) || (op1 === 31n)) && al_equal(xavI2(ins1), 7n)) ? xavI1(ins1) : -1n);
          if ((r < 0n)) {
            return [-1n, 0n];
          } else {
            const m0 = xavFxretSet(0n, r);
            const m1 = (
              ((k > s) &&
                al_truthy((() => {
                  const p = al_at(imap, al_wrap((k - 1n)));
                  return (al_bool((head(p) === 25n)) && al_equal(xavI1(p), r));
                })()))
                ? xavFxretSet(m0, xavI2(al_at(imap, al_wrap((k - 1n)))))
                : m0
            );
            return [zfBlk, (m1 & ((killM ^ 65535n) & 65535n))];
          }
        }
      }
    }
  }
}

/** Join outgoing mask `fm` into block `sb` of `inm`, enqueueing `sb` onto `wl` when its MUST-mask changes. */
// local
/** @param {bigint} sb @param {bigint} fm @param {readonly unknown[]} inm @param {XaiIntList} wl @returns {[readonly unknown[], XaiIntList]} */
function xavFxretPush(sb, fm, inm, wl) {
  const old = al_at(inm, sb);
  if ((old === null)) {
    return [mapPut(inm, sb, fm), cons(sb, wl)];
  } else {
    const j = (old & fm);
    if ((j === old)) {
      return [inm, wl];
    } else {
      return [mapPut(inm, sb, j), cons(sb, wl)];
    }
  }
}

/** Enqueue all local jump-table successors `succs` with mask `fm`. */
// local
/** @param {XaiIntList} succs @param {bigint} fm @param {readonly unknown[]} inm @param {XaiIntList} wl @returns {[readonly unknown[], XaiIntList]} */
function xavFxretPushAll(succs, fm, inm, wl) {
  if ((succs === null)) {
    return [inm, wl];
  } else {
    const [inm1, wl1] = xavFxretPush(head(succs), fm, inm, wl);
    return xavFxretPushAll(tail(succs), fm, inm1, wl1);
  }
}

/** Check whether a non-local tail transfer target `tgt` is a trap, proven fx runtime helper, or user fn in `fxset`. */
// local
/** @param {XaiStrSet} fxset @param {readonly unknown[]} deps @returns {[boolean, readonly unknown[]]} */
function xavFxretTailOk(tgt, fxset, deps) {
  if ((al_truthy(xavTrapLabelP(tgt)) || al_truthy(xavRtFxRetP(tgt)))) {
    return [true, deps];
  } else if ((stringp(tgt) &&
    (!(al_truthy(xavStrEndsWithP(tgt, "$f64")))) &&
    (!(al_truthy(xavStrStartsWithP(tgt, "rt_")))) &&
    fxset.has(xavNormCalleeFn(tgt)))) {
    return [true, cons(xavNormCalleeFn(tgt), deps)];
  } else {
    return [null, deps];
  }
}

/** Bounded forward MUST-dataflow worklist proving every reachable return/tail-call of one function returns a fixnum. */
// local
/** @param {XaiIntList} wl @param {bigint} nb @param {XaiBlkVec} bmap @param {XaiInstVec} imap @param {readonly unknown[]} llist @param {XaiStrIntMap} l2b @param {string} fnName @param {boolean} hasJt @param {XaiJtblMap} jmap @param {XaiStrSet} fxset @param {readonly unknown[]} inm @param {readonly unknown[]} deps @param {bigint} steps @returns {[boolean, readonly unknown[]]} */
function xavFxretWl(wl, nb, bmap, imap, llist, l2b, fnName, hasJt, jmap, fxset, inm, deps, steps) {
  if ((wl === null)) {
    return [true, deps];
  } else if ((steps <= 0n)) {
    return [null, null];
  } else {
    const b = head(wl);
    const rem = tail(wl);
    const rng = al_at(bmap, b);
    const s = head(rng);
    const e = tail(rng);
    const fm0 = al_at(inm, b);
    if ((s >= e)) {
      if ((al_wrap((b + 1n)) >= nb)) {
        return [null, null];
      } else {
        const [inm1, wl1] = xavFxretPush(al_wrap((b + 1n)), fm0, inm, rem);
        return xavFxretWl(wl1, nb, bmap, imap, llist, l2b, fnName, hasJt, jmap, fxset, inm1, deps, al_wrap((steps - 1n)));
      }
    } else {
      const [trapP, fm, deps1] = xavFxretExecBlk(s, e, imap, fm0, fxset, deps);
      if (al_truthy(trapP)) {
        return xavFxretWl(rem, nb, bmap, imap, llist, l2b, fnName, hasJt, jmap, fxset, inm, deps1, al_wrap((steps - 1n)));
      } else {
        const last = al_at(imap, al_wrap((e - 1n)));
        const lop = head(last);
        if ((lop === 21n)) {
          if (al_truthy(xavFxretHasP(fm, 0n))) {
            return xavFxretWl(rem, nb, bmap, imap, llist, l2b, fnName, hasJt, jmap, fxset, inm, deps1, al_wrap((steps - 1n)));
          } else {
            return [null, null];
          }
        } else if (((lop === 7n) || (lop === 8n))) {
          const tgt = xavI1(last);
          const tk = xavLblKey(tgt);
          if (l2b.has(tk)) {
            const [inm1, wl1] = xavFxretPush((l2b.get(tk) ?? null), fm, inm, rem);
            return xavFxretWl(wl1, nb, bmap, imap, llist, l2b, fnName, hasJt, jmap, fxset, inm1, deps1, al_wrap((steps - 1n)));
          } else {
            const [tok, deps2] = xavFxretTailOk(tgt, fxset, deps1);
            if (al_truthy(tok)) {
              return xavFxretWl(rem, nb, bmap, imap, llist, l2b, fnName, hasJt, jmap, fxset, inm, deps2, al_wrap((steps - 1n)));
            } else {
              return [null, null];
            }
          }
        } else if (((lop === 5n) || (lop === 6n))) {
          const tgt = xavI2(last);
          const tk = xavLblKey(tgt);
          const fall = al_wrap((b + 1n));
          if ((fall >= nb)) {
            return [null, null];
          } else {
            const [zfBlk, addM] = xavFxretGuardEdge(imap, s, e, l2b, fall, nb);
            const fmFall = ((fall === zfBlk) ? (fm | addM) : fm);
            const [inm1, wl1] = xavFxretPush(fall, fmFall, inm, rem);
            if (l2b.has(tk)) {
              const tb = (l2b.get(tk) ?? null);
              const fmT = ((tb === zfBlk) ? (fm | addM) : fm);
              const [inm2, wl2] = xavFxretPush(tb, fmT, inm1, wl1);
              return xavFxretWl(wl2, nb, bmap, imap, llist, l2b, fnName, hasJt, jmap, fxset, inm2, deps1, al_wrap((steps - 1n)));
            } else {
              const [tok, deps2] = xavFxretTailOk(tgt, fxset, deps1);
              if (al_truthy(tok)) {
                return xavFxretWl(wl1, nb, bmap, imap, llist, l2b, fnName, hasJt, jmap, fxset, inm1, deps2, al_wrap((steps - 1n)));
              } else {
                return [null, null];
              }
            }
          }
        } else if ((lop === 60n)) {
          const [succs, isJt, jerr, _d] = xavAmirBlockSuccs(b, nb, bmap, imap, llist, l2b, fnName, hasJt, jmap);
          if ((al_truthy(isJt) && (jerr === null))) {
            const [inm1, wl1] = xavFxretPushAll(succs, fm, inm, rem);
            return xavFxretWl(wl1, nb, bmap, imap, llist, l2b, fnName, hasJt, jmap, fxset, inm1, deps1, al_wrap((steps - 1n)));
          } else {
            return [null, null];
          }
        } else {
          if ((al_wrap((b + 1n)) >= nb)) {
            return [null, null];
          } else {
            const [inm1, wl1] = xavFxretPush(al_wrap((b + 1n)), fm, inm, rem);
            return xavFxretWl(wl1, nb, bmap, imap, llist, l2b, fnName, hasJt, jmap, fxset, inm1, deps1, al_wrap((steps - 1n)));
          }
        }
      }
    }
  }
}

/** Seed worklist root blocks `ks` (entry block 0 and all address-taken handler blocks) with conservative mask 0. */
// local
/** @param {XaiIntList} ks @param {readonly unknown[]} inm @returns {readonly unknown[]} */
function xavFxretSeedRoots(ks, inm) {
  if ((ks === null)) {
    return inm;
  } else {
    return xavFxretSeedRoots(tail(ks), mapPut(inm, head(ks), 0n));
  }
}

/** Verify whether one MIR function entry `fe` always returns a fixnum under `fxset`: `(values ok deps)`. */
// local
/** @param {ReadonlyMap<unknown, unknown>} icache @param {XaiStrSet} fxset @returns {[boolean, readonly unknown[]]} */
function xavFxretCheckFn(fe, icache, fxset) {
  const fnName = al_str(nth(0n, fe));
  const idxRes = (icache.has(fnName) ? (icache.get(fnName) ?? null) : xavIndexFn(nth(4n, fe)));
  const n = nth(0n, idxRes);
  const imap = nth(1n, idxRes);
  const bmap = nth(2n, idxRes);
  const nb = nth(3n, idxRes);
  const l2b = nth(4n, idxRes);
  const llist = nth(5n, idxRes);
  if (((nb <= 0n) || al_truthy(xavStrEndsWithP(fnName, "$f64")))) {
    return [null, null];
  } else {
    const hasJt = al_bool((xavListLen(fe) === 6n));
    const jmap = (
      al_truthy(hasJt)
        ? (() => {
          const [jok, _je, jm, _cl] = xavAmirBuildJtblMap(nth(5n, fe), l2b, fnName, new Map(), new Map());
          if (al_truthy(jok)) {
            return jm;
          } else {
            return new Map();
          }
        })()
        : new Map()
    );
    const roots = cons(0n, mapKeys(xavEqAddrBlks(imap, 0n, n, l2b, new Map())));
    const inm = xavFxretSeedRoots(roots, new Array(al_idx(nb)).fill(null));
    return xavFxretWl(roots, nb, bmap, imap, llist, l2b, fnName, hasJt, jmap, fxset, inm, null, al_wrap((1000n + al_wrap((64n * nb)))));
  }
}

/** Seed the initial greatest-fixed-point candidate set with every non-$f64 user function entry in `fents`. */
// local
/** @param {readonly unknown[]} fents @param {XaiStrSet} acc @returns {XaiStrSet} */
function xavFxretInitSet(fents, acc) {
  if ((!pairp(fents))) {
    return acc;
  } else if ((!pairp(head(fents)))) {
    return xavFxretInitSet(tail(fents), acc);
  } else {
    const nm = al_str(nth(0n, head(fents)));
    return xavFxretInitSet(tail(fents), (
      (al_truthy(xavStrEndsWithP(nm, "$f64")) || al_truthy(xavStrStartsWithP(nm, "rt_")))
        ? acc
        : mapPut(acc, nm, true)
    ));
  }
}

/** True when every callee recorded in `deps` remains in `fxset`. */
// local
/** @param {readonly unknown[]} deps @param {XaiStrSet} fxset @returns {boolean} */
function xavFxretDepsOkP(deps, fxset) {
  if ((deps === null)) {
    return true;
  } else if ((!fxset.has(head(deps)))) {
    return null;
  } else {
    return xavFxretDepsOkP(tail(deps), fxset);
  }
}

/** One pruning pass of `fn-fx-ret`, re-checking only functions on pass 1 or whose recorded callee deps shrank. */
// local
/** @param {readonly unknown[]} fents @param {ReadonlyMap<unknown, unknown>} icache @param {XaiStrSet} fxset @param {ReadonlyMap<unknown, unknown>} depm @param {boolean} firstP @param {boolean} chg @returns {[XaiStrSet, ReadonlyMap<unknown, unknown>, boolean]} */
function xavFxretPass(fents, icache, fxset, depm, firstP, chg) {
  if ((!pairp(fents))) {
    return [fxset, depm, chg];
  } else {
    const fe = head(fents);
    const nm = (pairp(fe) ? al_str(nth(0n, fe)) : "");
    if (((!pairp(fe)) ||
      (!fxset.has(nm)) ||
      ((!al_truthy(firstP)) && al_truthy(xavFxretDepsOkP(al_map_get_or(depm, nm, null), fxset))))) {
      return xavFxretPass(tail(fents), icache, fxset, depm, firstP, chg);
    } else {
      const [ok, deps] = xavFxretCheckFn(fe, icache, fxset);
      if (al_truthy(ok)) {
        return xavFxretPass(tail(fents), icache, fxset, mapPut(depm, nm, deps), firstP, chg);
      } else {
        return xavFxretPass(tail(fents), icache, mapDel(fxset, nm), mapDel(depm, nm), firstP, true);
      }
    }
  }
}

/** Iterate greatest-fixed-point `fn-fx-ret` pruning to convergence (fail closed to empty map if unconverged). */
// local
/** @param {readonly unknown[]} fents @param {ReadonlyMap<unknown, unknown>} icache @param {XaiStrSet} fxset @param {ReadonlyMap<unknown, unknown>} depm @param {boolean} firstP @param {bigint} steps @returns {XaiStrSet} */
function xavFxretFix(fents, icache, fxset, depm, firstP, steps) {
  if ((steps <= 0n)) {
    return new Map();
  } else {
    const [fx1, dm1, chg] = xavFxretPass(fents, icache, fxset, depm, firstP, null);
    if (al_truthy(chg)) {
      return xavFxretFix(fents, icache, fx1, dm1, null, al_wrap((steps - 1n)));
    } else {
      return fx1;
    }
  }
}

/** Compute the sound greatest-fixed-point map of user functions in `fents` proven to always return a tagged fixnum. */
/** @param {readonly unknown[]} fents @param {ReadonlyMap<unknown, unknown>} icache @returns {XaiStrSet} */
function xavAmirComputeFxret(fents, icache) {
  const s0 = xavFxretInitSet(fents, new Map());
  if ((al_len(s0) === 0n)) {
    return s0;
  } else {
    return xavFxretFix(fents, icache, s0, new Map(), true, 32n);
  }
}

