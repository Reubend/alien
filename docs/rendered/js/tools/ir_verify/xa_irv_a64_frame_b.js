// [Alien pure view (js) | 151 fns, 0 structs | 0 effectful]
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
function al_map_fold(fn, init, m) { // unordered fold calling fn(acc, k, v) for each entry
  if (typeof fn !== "function") throw new TypeError("map-fold: expected function");
  if (!(m instanceof Map)) throw new TypeError("map-fold: expected map");
  let acc = init;
  for (const [k, v] of m.entries()) acc = fn(acc, k, v);
  return acc;
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/**
 * Post-step hook of the AArch64 step (xav-a64-step-inst) on its post-state `nst`: a dead scratch spill
 * (xav-a64-dead-spill-p) marks its stack word (eslots bit 4), a call-clobbered-dead own-stack spill marks
 * its stack word (eslots bit 8), and handler/call MV delivery facts advance (xav-a64-hdlv-post). A call leaves x16/x17
 * as dead scratch and, when `mv-en` holds and `[x28 + 224]` was clean before the call (`flags` bit 4), seeds `hdlv`
 * `DLV` + `FRESH` for any dead `x1..x7` lanes so a verified multi-value receive cascade can revive them.
 */
/** @param {readonly unknown[]} ins @param {readonly unknown[]} st @param {readonly unknown[]} nst @param {boolean} mvEn @returns {readonly unknown[]} */
function xavA64StepPost(ins, st, nst, mvEn) {
  const op = head(ins);
  if (((al_at(st, 31n) === 0n) &&
    (!(al_truthy((() => {
      switch (op) {
        case sym("bl"):
        case sym("blr"):
        case sym("str-x"):
        case sym("stur-x"):
        case sym("stp-off"):
        case sym("stp-pre"):
        case sym("ldr-x"):
        case sym("ldur-x"):
        {
          return true;
        }
        default:
        {
          return null;
        }
      }
    })()))))) {
    return nst;
  } else {
    const n0 = ((al_at(st, 33n) === 0n) ? nst : (al_truthy(xavA64CdStpPreP(ins)) ? xavA64MarkCdStp(ins, st, nst) : (al_truthy(xavA64CdOwnSpillP(ins, st)) ? xavA64MarkCdOwn(ins, st, nst) : nst)));
    const n1 = (
      al_truthy(xavA64DeadSpillP(ins, st))
        ? (() => {
          const [_s, boff] = xavA64StkBaseOff(xavI2(ins), st);
          const w = al_wrap((boff + xavI3(ins)));
          return mapPut(n0, 23n, mapPut(al_at(n0, 23n), w, (al_map_get_or(al_at(n0, 23n), w, 0n) | 4n)));
        })()
        : n0
    );
    const n2 = xavA64HdlvPost(ins, st, n1);
    if ((al_eq(op, sym("bl")) || al_eq(op, sym("blr")))) {
      const cd7 = ((al_truthy(mvEn) && (!((al_at(st, 20n) & 16n) === 0n))) ? (al_at(n2, 33n) & 254n) : 0n);
      const h0 = (al_at(n2, 31n) | xavA64DeadBits(196608n));
      const h1 = ((cd7 === 0n) ? h0 : ((cd7 | 256n) | (h0 & (2251799813685247n ^ -1n))));
      return mapPut(mapPut(n2, 16n, (al_at(n2, 16n) | 196608n)), 31n, h1);
    } else {
      return n2;
    }
  }
}

/**
 * Handler delivery facts (state slot 31, `hdlv`), set at a catch-handler entry (xav-a64-hdl-hdlv) or after a cleared
 * multi-value call (xav-a64-step-post) and only weakened afterwards: bits 1..7 (DLV) the dead lanes x1..x7 still as
 * left; 256 (FRESH) the multi-value count [x28 + 216] and marker [x28 + 224] unchanged; 512 (MKOK) the entry marker
 * proven equal to x29 on this path; 1024 (EQM) the flags hold `entry marker == x29`; 2048 (GTV) the flags satisfy
 * `gt` only when the entry marker equals x29 and the entry count exceeds J (bits 12..14); bits 15..32 x0..x17 holding
 * the entry marker; bits 33..50 x0..x17 holding the entry count; bits 51..58 the dead scratch registers
 * (xav-a64-dead-m, xav-a64-hdlv-dead).
 */
/** @param {readonly unknown[]} ins @param {readonly unknown[]} st @param {readonly unknown[]} nst @returns {readonly unknown[]} */
function xavA64HdlvPost(ins, st, nst) {
  const h = al_at(st, 31n);
  if (((h === 0n) && (!(al_eq(head(ins), sym("ldr-x")))) && (!(al_eq(head(ins), sym("ldur-x")))))) {
    return nst;
  } else {
    const hl = (
      (al_truthy(al_at(nst, 1n)) && al_truthy(al_at(nst, 2n)) && (al_at(st, 3n) === al_at(nst, 3n)))
        ? (h & 2251799813685247n)
        : 0n
    );
    const n2 = mapPut(nst, 31n, (((hl === 0n) ? 0n : xavA64HdlvNext(ins, st, hl)) | xavA64HdlvDead(ins, st, h)));
    if (((!(hl === 0n)) && al_truthy(xavA64HdlvReviveP(ins, st, hl)))) {
      const d = xavI1(ins);
      const clr = (xavBit(xavI1(ins)) ^ 2147483647n);
      return mapPut(mapPut(mapPut(n2, 16n, (al_at(n2, 16n) & clr)), 33n, (al_at(n2, 33n) & clr)), 22n, (
        al_truthy(xavA64EligRegP(xavI3(ins), al_at(st, 22n)))
          ? (al_at(n2, 22n) | xavBit(d))
          : al_at(n2, 22n)
      ));
    } else {
      return n2;
    }
  }
}

/**
 * Dead scratch bits (hdlv 51..58) after `ins` from facts `h`: a write retires its registers, while a copy of a dead
 * register or a whole-word reload of a marked dead stack word (eslots bit 4) at or above sp into x8 or x11..x17 makes
 * the destination dead (a stale word below sp keeps its mark but grants no spill permission).
 */
// local
/** @param {readonly unknown[]} ins @param {readonly unknown[]} st @param {bigint} h @returns {bigint} */
function xavA64HdlvDead(ins, st, h) {
  const op = head(ins);
  const dm = xavA64DeadM(h);
  const d = (dm & (xavA64GprWriteMask(ins) ^ -1n));
  const rd = (
    ((al_eq(op, sym("ldr-x")) || al_eq(op, sym("ldur-x")) || al_eq(op, sym("mov-rr"))) &&
      al_truthy(fixnump(xavI1(ins))))
      ? xavI1(ins)
      : -1n
  );
  return xavA64DeadBits(
    ((!((rd >= 0n) && (rd < 18n) && al_truthy(fixnump(xavI2(ins))))) ? d : (al_eq(op, sym("mov-rr")) ? (((xavI2(ins) < 18n) && (!((dm & xavBit(xavI2(ins))) === 0n))) ? (d | xavBit(rd)) : d) : ((!al_truthy(fixnump(xavI3(ins)))) ? d : (() => {
      const [isStk, boff] = xavA64StkBaseOff(xavI2(ins), st);
      const w = al_wrap((boff + xavI3(ins)));
      if ((al_truthy(isStk) &&
        (w >= al_at(st, 0n)) &&
        ((al_map_get_or(al_at(st, 23n), w, 0n) & 4n) === 4n))) {
        return (d | xavBit(rd));
      } else {
        return d;
      }
    })())))
  );
}

/**
 * Handler delivery facts of a CFG join of states `a` and `b` (xav-a64-st-merge): the lane, count and flag facts hold
 * only when they hold on both edges (AND), and a register stays dead scratch when it is an unknown-offset pointer on an
 * edge and, on each edge, either dead scratch or no frame, stack, TC or catch pointer at all.
 */
/** @param {readonly unknown[]} a @param {readonly unknown[]} b @returns {bigint} */
function xavA64HdlvMerge(a, b) {
  const ha = al_at(a, 31n);
  const hb = al_at(b, 31n);
  return (((ha & hb) & 2251799813685247n) | xavA64DeadBits(((al_at(a, 16n) | al_at(b, 16n)) & ((xavA64DeadM(ha) | (xavA64AllPtrMask(a) ^ -1n)) & (xavA64DeadM(hb) | (xavA64AllPtrMask(b) ^ -1n))))));
}

/**
 * True when `ins` is the receive's `csel d k s "gt"` reviving dead lane k (1..7, still in DLV of `h`) into d: the flags
 * satisfy `gt` only when the entry marker equals x29 and the entry count exceeds J >= k (GTV), so a selected x_k holds
 * a delivered value, and s (the tagged nil selected otherwise) holds no pointer, static address or dead lane.
 */
// local
/** @param {readonly unknown[]} ins @param {readonly unknown[]} st @param {bigint} h @returns {boolean} */
function xavA64HdlvReviveP(ins, st, h) {
  return (
    al_eq(head(ins), sym("csel"))
      ? (
        al_equal(xavI4(ins), "gt")
          ? (
            (!((h & 2048n) === 0n))
              ? (() => {
                const d = xavI1(ins);
                const k = xavI2(ins);
                const s = xavI3(ins);
                return (
                  al_truthy(fixnump(d))
                    ? (
                      (d >= 0n)
                        ? (
                          (d < 31n)
                            ? (
                              al_truthy(fixnump(k))
                                ? (
                                  (k >= 1n)
                                    ? (
                                      (k <= ((h >> 12n) & 7n))
                                        ? (
                                          (!((h & xavBit(k)) === 0n))
                                            ? (
                                              al_truthy(fixnump(s))
                                                ? (
                                                  al_bool((s >= 0n)) &&
                                                  (
                                                    al_bool((s < 31n)) &&
                                                    al_bool((((xavA64AllPtrMask(st) | (al_at(st, 25n) | al_at(st, 33n))) & xavBit(s)) === 0n))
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
                );
              })()
              : null
          )
          : null
      )
      : null
  );
}

/**
 * Handler delivery facts after `ins` from state `st` with facts `h` (xav-a64-hdlv-post): a call ends them; a write
 * retires the lanes and the marker/count registers it overwrites; a store overlapping TC [216, 232) ends FRESH; a load of
 * the marker or count while FRESH records its register (xav-a64-hdlv-loads); the flag facts follow xav-a64-hdlv-flags.
 */
// local
/** @param {readonly unknown[]} ins @param {readonly unknown[]} st @param {bigint} h @returns {bigint} */
function xavA64HdlvNext(ins, st, h) {
  const wm = xavA64GprWriteMask(ins);
  const dlv = (h & (254n & (wm ^ 2147483647n)));
  const keep = ((wm ^ 2147483647n) & 262143n);
  const fresh = al_bool((!((h & 256n) === 0n)));
  if (((dlv === 0n) || al_eq(head(ins), sym("bl")) || al_eq(head(ins), sym("blr")))) {
    return 0n;
  } else {
    const [mr, cr] = xavA64HdlvLoads(ins, st, fresh, ((h >> 15n) & keep), ((h >> 33n) & keep));
    return (dlv | (((al_truthy(fresh) && (!(al_truthy(xavA64HdlvMvStoreP(ins, st))))) ? 256n : 0n) | ((h & 512n) | (xavA64HdlvFlags(ins, st, h) | (al_wrap((mr << 15n)) | al_wrap((cr << 33n)))))));
  }
}

/** True when store `ins` may write the multi-value count or marker (TC bytes [216, 232) through x28 or a TC pointer). */
// local
/** @param {readonly unknown[]} ins @param {readonly unknown[]} st @returns {boolean} */
function xavA64HdlvMvStoreP(ins, st) {
  const [isSt, base, lo, hi] = xavA64StoreSpan(ins);
  return (
    al_truthy(isSt)
      ? (() => {
        const [isTc, toff] = xavA64TcBaseOff(base, al_at(st, 14n));
        return (
          al_truthy(isTc)
            ? (al_bool((al_wrap((toff + lo)) < 232n)) && al_bool((al_wrap((toff + hi)) > 216n)))
            : null
        );
      })()
      : null
  );
}

/**
 * Entry marker / count registers `(mr cr)` (x0..x17 masks, written registers already retired) after `ins`: while FRESH
 * a qword load of the marker [x28 + 224] or the count [x28 + 216] (ldr-x, ldur-x, or either half of an ldp-off with two
 * distinct destinations, through x28 or an exact TC pointer) records its destination.
 */
// local
/** @param {readonly unknown[]} ins @param {readonly unknown[]} st @param {bigint} mr @param {bigint} cr @returns {[bigint, bigint]} */
function xavA64HdlvLoads(ins, st, fresh, mr, cr) {
  const op = head(ins);
  if ((!(al_truthy(fresh) &&
    (al_eq(op, sym("ldr-x")) ||
      al_eq(op, sym("ldur-x")) ||
      (al_eq(op, sym("ldp-off")) && (!(al_equal(xavI1(ins), xavI2(ins))))))))) {
    return [mr, cr];
  } else {
    const [isTc, toff] = xavA64TcBaseOff((al_eq(op, sym("ldp-off")) ? xavI3(ins) : xavI2(ins)), al_at(st, 14n));
    if ((!al_truthy(isTc))) {
      return [mr, cr];
    } else {
      const t0 = al_wrap((toff + (al_eq(op, sym("ldp-off")) ? al_wrap((8n * xavI4(ins))) : xavI3(ins))));
      const b1 = ((xavI1(ins) < 18n) ? xavBit(xavI1(ins)) : 0n);
      const b2 = ((al_eq(op, sym("ldp-off")) && (xavI2(ins) < 18n)) ? xavBit(xavI2(ins)) : 0n);
      return [(mr | (((t0 === 224n) ? b1 : 0n) | ((t0 === 216n) ? b2 : 0n))), (cr | (((t0 === 216n) ? b1 : 0n) | ((t0 === 208n) ? b2 : 0n)))];
    }
  }
}

/**
 * Flag facts (EQM, GTV and J of xav-a64-hdlv-post, at their bit positions) after `ins`: `cmp-r m 29` (either order)
 * with an entry-marker m in the active frame gives EQM; `ccmp-i c j 4 cc` with an entry-count c gives GTV with J =
 * min(j, 7) when `cc` is "eq" under EQM or "gt" under GTV (a failed condition sets NZCV 4, so `gt` fails); `cmp-i c j`
 * does under MKOK; movz, mov-rr and csel set no flags and keep them; every other instruction clears them.
 */
// local
/** @param {readonly unknown[]} ins @param {readonly unknown[]} st @param {bigint} h @returns {bigint} */
function xavA64HdlvFlags(ins, st, h) {
  const op = head(ins);
  switch (op) {
    case sym("movz"):
    case sym("mov-rr"):
    case sym("csel"):
    {
      return (h & 31744n);
    }
    case sym("cmp-r"):
    {
      const a = xavI1(ins);
      const b = xavI2(ins);
      const mr = (h >> 15n);
      if ((al_truthy(al_at(st, 1n)) &&
        al_truthy(al_at(st, 2n)) &&
        (((b === 29n) && (a < 18n) && (!((mr & xavBit(a)) === 0n))) ||
          ((a === 29n) && (b < 18n) && (!((mr & xavBit(b)) === 0n)))))) {
        return 1024n;
      } else {
        return 0n;
      }
    }
    case sym("ccmp-i"):
    case sym("cmp-i"):
    {
      const c = xavI1(ins);
      const j = xavI2(ins);
      if ((al_truthy(fixnump(c)) &&
        (c < 18n) &&
        (!(((h >> 33n) & xavBit(c)) === 0n)) &&
        al_truthy(fixnump(j)) &&
        (j >= 0n) &&
        al_truthy((
          al_eq(op, sym("cmp-i"))
            ? al_bool((!((h & 512n) === 0n)))
            : (
              al_equal(xavI3(ins), 4n) &&
              (
                (al_equal(xavI4(ins), "eq") && al_bool((!((h & 1024n) === 0n)))) ||
                (al_equal(xavI4(ins), "gt") && al_bool((!((h & 2048n) === 0n))))
              )
            )
        )))) {
        return (2048n | al_wrap((((j < 7n) ? j : 7n) << 12n)));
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

/** Return the unique `eslots` key `w < 0` with `sa` bit 2 set in `ea` and clear in `eb`, or `0` if none / multiple. */
// local
/** @param {XaiIntIntMap} ea @param {XaiIntIntMap} eb @returns {bigint} */
function xavA64DiscUniqSlot(ea, eb) {
  return al_map_fold(((acc, k, v) => {
    if (((acc === 1n) || (k >= 0n) || ((v & 2n) === 0n) || (!((al_map_get_or(eb, k, 0n) & 2n) === 0n)))) {
      return acc;
    } else if ((acc === 0n)) {
      return k;
    } else {
      return 1n;
    }
  }), 0n, ea);
}

/**
 * xav-a64-refine-branch plus the receive's marker check (EQM/MKOK), sound multi-value `x0`-discriminant clearing, and
 * tag-5 high-half (`clo-gen`) clearing when every address-taken closure's static `x0` return is proven `(x0 & 7) != 5`.
 */
/** @param {readonly unknown[]} imap @param {bigint} s @param {bigint} e @param {readonly unknown[]} st @param {readonly unknown[]} saInfo @returns {[readonly unknown[], readonly unknown[]]} */
function xavA64RefineBranchMv(imap, s, e, st, saInfo) {
  const [stT0, stF0] = xavA64RefineBranch(imap, s, e, st);
  const i0 = al_wrap((e - 1n));
  const ins0 = al_at(imap, i0);
  const isBc = al_eq(head(ins0), sym("bcond"));
  const cc = (al_truthy(isBc) ? xavI1(ins0) : "");
  const [dm, sw] = (
  (al_truthy(isBc) && (al_equal(cc, "eq") || al_equal(cc, "ne")))
    ? xavA64SaDiscClear(imap, s, i0, st, al_at(saInfo, 0n))
    : [0n, 0n]
);
  const stT1 = (
    (((!(dm === 0n)) || (sw < 0n)) && al_equal(cc, "eq"))
      ? xavA64StDropSaMask(stT0, dm, sw)
      : stT0
  );
  const stF1 = (
    (((!(dm === 0n)) || (sw < 0n)) && al_equal(cc, "ne"))
      ? xavA64StDropSaMask(stF0, dm, sw)
      : stF0
  );
  const [tr, tk] = (
  (al_truthy(isBc) &&
    (al_equal(cc, "eq") || al_equal(cc, "ne")) &&
    ((!((al_at(st, 25n) >> 30n) === 0n)) || (al_len(al_at(st, 23n)) > 0n)))
    ? xavA64TagTestInfo(imap, s, i0)
    : [-1n, -1n]
);
  const pr = (
    (al_truthy(isBc) &&
      (al_equal(cc, "eq") || al_equal(cc, "ne")) &&
      (tk < 0n) &&
      (i0 >= al_wrap((s + 2n))) &&
      (!((al_at(st, 25n) >> 30n) === 0n)) &&
      al_truthy((() => {
        const p1 = al_at(imap, al_wrap((i0 - 1n)));
        const p2 = al_at(imap, al_wrap((i0 - 2n)));
        return (
          al_eq(head(p1), sym("cmp-i")) &&
          (
            al_equal(xavI1(p1), 0n) &&
            (
              al_equal(xavI2(p1), 7n) &&
              (
                al_eq(head(p2), sym("bl")) &&
                (stringp(xavI1(p2)) && al_bool((al_at(saInfo, 6n)).has(xavI1(p2))))
              )
            )
          )
        );
      })()))
      ? xavA64T5PredArgReg(
        imap,
        al_wrap((i0 - 3n)),
        ((al_wrap((i0 - 10n)) > s) ? al_wrap((i0 - 10n)) : s),
        0n
      )
      : -1n
  );
  const stT = ((((tk === 5n) || (tk === 1n)) && al_equal(cc, "eq")) ? xavA64StDropSlotFromLd(xavA64StDropHi(stT1, tr), imap, al_wrap((i0 - 3n)), tr, null) : (((pr >= 0n) && al_equal(cc, "ne")) ? xavA64StDropHi(stT1, pr) : stT1));
  const stF = ((((tk === 5n) || (tk === 1n)) && al_equal(cc, "ne")) ? xavA64StDropSlotFromLd(xavA64StDropHi(stF1, tr), imap, al_wrap((i0 - 3n)), tr, null) : (((pr >= 0n) && al_equal(cc, "eq")) ? xavA64StDropHi(stF1, pr) : stF1));
  if (((!al_truthy(isBc)) || ((al_at(st, 31n) & 1024n) === 0n))) {
    return [stT, stF];
  } else if (al_equal(cc, "ne")) {
    return [(((al_at(st, 31n) & 256n) === 0n) ? stT : xavA64StSetBit(stT, 20n, 16n)), xavA64StSetBit(stF, 31n, 512n)];
  } else if (al_equal(cc, "eq")) {
    return [xavA64StSetBit(stT, 31n, 512n), (((al_at(st, 31n) & 256n) === 0n) ? stF : xavA64StSetBit(stF, 20n, 16n))];
  } else {
    return [stT, stF];
  }
}

/** Return the GPR return-lane mask (`x0..x7`) of function `nm` (`255` for MV publishers, `rmv-m[nm]` for raw-mv, else 1). */
// local
/** @param {string} nm @param {readonly unknown[]} mvSets @param {XaiStrIntMap} rmvM @returns {bigint} */
function xavA64SaFnRetM(nm, mvSets, rmvM) {
  if ((al_at(mvSets, 0n)).has(nm)) {
    return 255n;
  } else {
    return al_map_get_or(rmvM, nm, 1n);
  }
}

/** Return the input GPR bitmask (`x0..x7`) whose static-label taint passes to `x0` for runtime field/element readers. */
// local
/** @returns {bigint} */
function xavA64RtSaPassMask(lbl) {
  if ((!(stringp(lbl) &&
    (al_len(lbl) >= 6n) &&
    (al_at(lbl, 0n) === 114n) &&
    (al_at(lbl, 1n) === 116n) &&
    (al_at(lbl, 2n) === 95n)))) {
    return 0n;
  } else {
    switch (al_at(lbl, 3n)) {
      case 98n:
      {
        if ((al_equal(lbl, "rt_b_car") ||
          al_equal(lbl, "rt_b_cdr") ||
          al_equal(lbl, "rt_b_caar") ||
          al_equal(lbl, "rt_b_cadr") ||
          al_equal(lbl, "rt_b_cdar") ||
          al_equal(lbl, "rt_b_cddr") ||
          al_equal(lbl, "rt_b_vec_ref") ||
          al_equal(lbl, "rt_b_at") ||
          al_equal(lbl, "rt_b_elt") ||
          al_equal(lbl, "rt_b_reverse") ||
          al_equal(lbl, "rt_b_vecx_tail") ||
          al_equal(lbl, "rt_b_vecx_take") ||
          al_equal(lbl, "rt_b_vecx_drop") ||
          al_equal(lbl, "rt_b_vecx_sub") ||
          al_equal(lbl, "rt_b_map_get") ||
          al_equal(lbl, "rt_b_map_get_raw") ||
          al_equal(lbl, "rt_b_map_get_sym_raw") ||
          al_equal(lbl, "rt_b_map_get_id_sub") ||
          al_equal(lbl, "rt_b_map_get_str_sub") ||
          al_equal(lbl, "rt_b_get") ||
          al_equal(lbl, "rt_b_str") ||
          al_equal(lbl, "rt_b_force"))) {
          return 1n;
        } else if ((al_equal(lbl, "rt_b_nth") || al_equal(lbl, "rt_b_assoc") || al_equal(lbl, "rt_b_member"))) {
          return 2n;
        } else if ((al_equal(lbl, "rt_b_append") ||
          al_equal(lbl, "rt_b_vecx_append") ||
          al_equal(lbl, "rt_b_vecx_push"))) {
          return 3n;
        } else {
          return 0n;
        }
      }
      case 102n:
      {
        if (al_equal(lbl, "rt_fbip_reverse")) {
          return 1n;
        } else {
          return 0n;
        }
      }
      case 109n:
      {
        if (al_equal(lbl, "rt_map_get_str_range")) {
          return 1n;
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
}

/**
 * Record address-taken closure targets (`xfn_*` with exact `rt_alloc_clo` arity or `-1`, or `xclo_*` with `-1`) from
 * `lbl` into `(ataken, ext-clo)`.
 */
// local
/** @param {bigint} ar @param {ReadonlyMap<unknown, unknown>} cfgm @param {ReadonlyMap<unknown, unknown>} ataken @param {boolean} extClo @returns {[ReadonlyMap<unknown, unknown>, boolean]} */
function xavA64SaAddAtaken(lbl, ar, cfgm, ataken, extClo) {
  if ((!stringp(lbl))) {
    return [ataken, extClo];
  } else if (cfgm.has(lbl)) {
    return [xavA64SaAtakenPut(ataken, lbl, ar), extClo];
  } else if (al_truthy(xavScloLblP(lbl))) {
    const ls = xavScloCodeLbls(lbl);
    const res = xavListFold(
      ((acc, fn) => {
        if (cfgm.has(fn)) {
          return cons(xavA64SaAtakenPut(head(acc), fn, -1n), true);
        } else {
          return acc;
        }
      }),
      cons(ataken, null),
      ls
    );
    return [head(res), (
      al_truthy(extClo)
        ? extClo
        : (al_bool((!al_truthy(tail(res)))) && al_bool((!al_truthy(xavScloSameUnitP(lbl)))))
    )];
  } else {
    return [ataken, extClo];
  }
}

/**
 * Single linear scan of `imap[i..n)` returning `(values flags ataken ext-clo)`: bit 0 (`1`) = has `adr-lbl`/`adr-lbl-add`,
 * bit 1 (`2`) = has indirect call, bit 2 (`4`) = touches FP/SIMD, bit 3 (`8`) = RO-literal load op, bit 4 (`16`) =
 * direct self-recursion to `nm`, bit 5 (`32`) = calls `rt_w1d_vec_writable`.
 */
// local
/** @param {readonly unknown[]} imap @param {bigint} i @param {bigint} n @param {bigint} m @param {string} nm @param {ReadonlyMap<unknown, unknown>} cfgm @param {ReadonlyMap<unknown, unknown>} ataken @param {boolean} extClo @returns {[bigint, ReadonlyMap<unknown, unknown>, boolean]} */
function xavA64SaScanFn(imap, i, n, m, nm, cfgm, ataken, extClo) {
  if ((i >= n)) {
    return [m, ataken, extClo];
  } else {
    const ins = al_at(imap, i);
    const op = head(ins);
    if ((al_eq(op, sym("adr-lbl")) || al_eq(op, sym("adr-lbl-add")))) {
      const lbl = xavI2(ins);
      const ar = (
        (al_eq(op, sym("adr-lbl")) && al_equal(xavI1(ins), 0n))
          ? xavA64SaAllocCloArity(
            imap,
            al_wrap((i + 1n)),
            ((al_wrap((i + 7n)) < n) ? al_wrap((i + 7n)) : n),
            -1n
          )
          : -1n
      );
      const roAdr = (
        (stringp(lbl) &&
          ((al_eq(op, sym("adr-lbl")) && al_truthy(xavAmirUserNsP(lbl, "xba_dfk_"))) ||
            (al_eq(op, sym("adr-lbl-add")) &&
              al_equal(xavI3(ins), 2n) &&
              al_truthy(xavAmirUserNsP(lbl, "xstr_")))))
          ? 64n
          : 0n
      );
      const [at1, ex1] = xavA64SaAddAtaken(lbl, ar, cfgm, ataken, extClo);
      return xavA64SaScanFn(imap, al_wrap((i + 1n)), n, (m | (1n | roAdr)), nm, cfgm, at1, ex1);
    } else {
      const m1 = (() => {
        switch (op) {
          case sym("lbl"):
          case sym("mov-rr"):
          case sym("movz"):
          case sym("movn"):
          case sym("movk"):
          case sym("add-i"):
          case sym("sub-i"):
          case sym("add-i12"):
          case sym("sub-i12"):
          case sym("adds-i"):
          case sym("subs-i"):
          case sym("cmp-i"):
          case sym("cmp-r"):
          case sym("bcond"):
          case sym("cbz"):
          case sym("cbnz"):
          case sym("tbz"):
          case sym("tbnz"):
          case sym("ldur-x"):
          case sym("ldr-x"):
          case sym("stur-x"):
          case sym("str-x"):
          case sym("stp-off"):
          case sym("ldp-off"):
          case sym("stp-pre"):
          case sym("ldp-post"):
          case sym("ret"):
          case sym("and-bm"):
          case sym("orr-bm"):
          case sym("eor-bm"):
          case sym("ubfm"):
          case sym("sbfm"):
          case sym("add-r"):
          case sym("sub-r"):
          case sym("orr-r"):
          case sym("eor-r"):
          case sym("and-r"):
          case sym("bic-r"):
          case sym("mul"):
          case sym("sdiv"):
          case sym("udiv"):
          case sym("cset"):
          case sym("csel"):
          case sym("tst-bm"):
          case sym("brk"):
          case sym("nop"):
          {
            return m;
          }
          case sym("blr"):
          case sym("br"):
          {
            return (m | 2n);
          }
          case sym("ldr-rb"):
          case sym("ldr-rx"):
          case sym("ldr-rw"):
          case sym("ldr-rh"):
          {
            return (m | 8n);
          }
          case sym("ldr-rd"):
          case sym("ldur-d"):
          case sym("ldr-d"):
          {
            return (m | 12n);
          }
          case sym("bl"):
          case sym("b"):
          {
            const tgt = xavI1(ins);
            const m0 = (
              (al_equal(tgt, "rt_call_clo") ||
                al_equal(tgt, "rt_b_funcall") ||
                al_equal(tgt, "rt_b_apply") ||
                al_equal(tgt, "rt_tail_guard"))
                ? (m | 2n)
                : m
            );
            const m2 = (al_equal(tgt, nm) ? (m0 | 16n) : m0);
            if ((al_eq(op, sym("bl")) && al_equal(tgt, "rt_w1d_vec_writable"))) {
              return (m2 | 32n);
            } else {
              return m2;
            }
          }
          default:
          {
            if ((((m & 4n) === 0n) &&
              (al_truthy(xavA64FpToGprOpP(op)) ||
                al_truthy(xavA64FpStoreOpP(op)) ||
                (!(xavA64FpDestMask(ins) === 0n))))) {
              return (m | 4n);
            } else {
              return m;
            }
          }
        }
      })();
      return xavA64SaScanFn(imap, al_wrap((i + 1n)), n, m1, nm, cfgm, ataken, extClo);
    }
  }
}

/**
 * Reject a direct call or tail transfer to user callee `tgt` when a static-label-tainted argument (GPR `x0..x7` in
 * either `sa-m` half, FP, or TC word read by `tgt`) enters a parameter lane that `tgt` (or a transitive callee) stores through.
 */
// local
/** @param {string} tgt @param {readonly unknown[]} st @param {readonly unknown[]} ctx @param {string} fnName @param {bigint} idx @returns {string} */
function xavA64SaParamStoreErr(tgt, st, ctx, fnName, idx) {
  const saRaw = al_at(st, 25n);
  const sa8 = (((saRaw & 1073741823n) | (saRaw >> 30n)) & 255n);
  const fsa = (al_at(st, 28n) & 4294902015n);
  const tcf = al_at(st, 24n);
  if (((sa8 === 0n) && (fsa === 0n) && (al_len(tcf) === 0n))) {
    return "";
  } else {
    const sv = al_map_get_or(al_at(al_at(ctx, 9n), 0n), tgt, null);
    const stin = ((sv === null) ? 0n : (al_at(sv, 5n) & 1023n));
    if ((stin === 0n)) {
      return "";
    } else {
      const tr = ((al_len(sv) >= 8n) ? al_at(sv, 7n) : 8589934591n);
      const tsink = xavA64SaTsinkMask(tr);
      const tcin = (((!((stin & 512n) === 0n)) && al_truthy(xavA64TcfHitsRdP(tcf, tsink))) ? 512n : 0n);
      const hit = ((sa8 | (((fsa === 0n) ? 0n : 256n) | tcin)) & stin);
      if ((hit === 0n)) {
        return "";
      } else {
        return xavA64SaSinkMsg(hit, tgt, fnName, idx);
      }
    }
  }
}

/**
 * Reject an indirect closure call (`blr`, closure tail `br`, or closure `rt_tail_guard`) when any active static-tainted
 * argument (`arg-mask` of `x0..x7`, FP, or TC) hits the closure store-through-parameter mask (exact target mask when `x9`
 * carries a local static closure `consts` marker `<= -281474976711000`, else arity-scoped `clo-astin` / `clo-stin`).
 */
/** @param {readonly unknown[]} st @param {readonly unknown[]} ctx @param {bigint} argMask @param {string} fnName @param {bigint} idx @param {string} who @returns {string} */
function xavA64SaIndStoreErr(st, ctx, argMask, fnName, idx, who) {
  const saInfo = al_at(ctx, 9n);
  const cstin0 = al_at(saInfo, 4n);
  if ((cstin0 === 0n)) {
    return "";
  } else {
    const imap = al_at(ctx, 3n);
    const c9 = al_map_get_or(al_at(st, 13n), 9n, 0n);
    const scOk = xavA64ScloMarkP(c9);
    const ar = (
      ((!al_truthy(scOk)) && vecp(imap))
        ? xavA64SaIndCallArity(
          imap,
          al_wrap((idx - 1n)),
          ((al_wrap((idx - 16n)) > 0n) ? al_wrap((idx - 16n)) : 0n)
        )
        : -1n
    );
    const cstin = (
      al_truthy(scOk)
        ? al_wrap((-281474976711000n - c9))
        : xavA64SaCstinFor(cstin0, al_at(saInfo, 5n), ar)
    );
    if ((cstin === 0n)) {
      return "";
    } else {
      const saRaw = al_at(st, 25n);
      const sa8 = ((((saRaw & 1073741823n) | (saRaw >> 30n)) & 255n) & argMask);
      const fsa = (((al_at(st, 28n) & 4294902015n) === 0n) ? 0n : 256n);
      const tcin = (al_truthy(xavA64TcfHasSaP(al_at(st, 24n))) ? 512n : 0n);
      const hit = ((sa8 | (fsa | tcin)) & cstin);
      if ((hit === 0n)) {
        return "";
      } else {
        return xavA64SaSinkMsg(hit, who, fnName, idx);
      }
    }
  }
}

/**
 * Check whether any staged argument `j` in `0..narg-1` at `[boff + (skip + j)*8]` carries static-label taint (`eslots`
 * bit 2) into `cstin` (arg `j < 8` checked against bit `j`, extra arg `j >= 8` against TC bit 9).
 */
// local
/** @param {XaiIntIntMap} es @param {bigint} boff @param {bigint} skip @param {bigint} j @param {bigint} narg @param {bigint} cstin @returns {boolean} */
function xavA64SaStagedHitP(es, boff, skip, j, narg, cstin) {
  if ((j >= narg)) {
    return null;
  } else if ((al_truthy(((j < 8n) ? al_bool((!((cstin & xavBit(j)) === 0n))) : al_bool((!((cstin & 512n) === 0n))))) &&
    al_truthy(xavA64WordBitOverlapP(
      es,
      al_wrap((boff + al_wrap((al_wrap((skip + j)) * 8n)))),
      al_wrap((boff + al_wrap((al_wrap((al_wrap((skip + j)) + 1n)) * 8n)))),
      18n
    )))) {
    return true;
  } else {
    return xavA64SaStagedHitP(es, boff, skip, al_wrap((j + 1n)), narg, cstin);
  }
}

/**
 * Reject a closure dispatcher call (`rt_call_clo`, `rt_b_funcall`, `rt_b_apply`) when arity-scoped `clo-stin != 0` and
 * any staged argument word matching `clo-stin` (or FP/TC) carries static-label taint.
 */
// local
/** @param {string} tgt @param {readonly unknown[]} st @param {readonly unknown[]} ctx @param {bigint} creg @param {bigint} areg @param {bigint} skip @param {string} fnName @param {bigint} idx @returns {string} */
function xavA64SaIndDispErr(tgt, st, ctx, creg, areg, skip, fnName, idx) {
  const saInfo = al_at(ctx, 9n);
  const cstin0 = al_at(saInfo, 4n);
  if ((cstin0 === 0n)) {
    return "";
  } else {
    const hasK = (al_bool((al_at(st, 13n)).has(creg)) && al_bool((((al_at(st, 13n)).get(creg) ?? null) >= 0n)));
    const k = (al_truthy(hasK) ? ((al_at(st, 13n)).get(creg) ?? null) : 8n);
    const narg = al_wrap((k - skip));
    const c0 = (al_equal(tgt, "rt_call_clo") ? al_map_get_or(al_at(st, 13n), 0n, 0n) : (((al_at(st, 15n)).has(areg) && al_truthy(al_at(st, 1n))) ? (() => {
      const xo = al_wrap((((al_at(st, 15n)).get(areg) ?? null) - al_at(st, 3n)));
      if (((xo < 0n) && (xo >= -1000n))) {
        return al_map_get_or(al_at(st, 13n), al_wrap((4000n + xo)), 0n);
      } else {
        return 0n;
      }
    })() : 0n));
    const scOk = xavA64ScloMarkP(c0);
    const ar = (
      ((!al_truthy(scOk)) && (!(al_equal(tgt, "rt_b_apply"))) && al_truthy(hasK) && (narg >= 0n))
        ? narg
        : -1n
    );
    const cstin = (
      al_truthy(scOk)
        ? al_wrap((-281474976711000n - c0))
        : xavA64SaCstinFor(cstin0, al_at(saInfo, 5n), ar)
    );
    if ((cstin === 0n)) {
      return "";
    } else {
      const fsa = (((al_at(st, 28n) & 4294902015n) === 0n) ? 0n : 256n);
      const tcin = (al_truthy(xavA64TcfHasSaP(al_at(st, 24n))) ? 512n : 0n);
      const hit0 = ((fsa | tcin) & cstin);
      if ((!(hit0 === 0n))) {
        return xavA64SaSinkMsg(hit0, tgt, fnName, idx);
      } else if ((((cstin & 767n) === 0n) || (!((al_at(st, 15n)).has(areg))))) {
        return "";
      } else {
        const boff = ((al_at(st, 15n)).get(areg) ?? null);
        const hit = (
          ((!(al_equal(tgt, "rt_b_apply"))) && al_truthy(hasK) && (narg >= 0n) && (narg <= 32n))
            ? xavA64SaStagedHitP(al_at(st, 23n), boff, skip, 0n, narg, cstin)
            : (
              (narg > 0n)
                ? (
                  (!((cstin & 255n) === 0n))
                    ? xavA64WordBitOverlapP(
                      al_at(st, 23n),
                      al_wrap((boff + al_wrap((skip * 8n)))),
                      al_wrap((boff + al_wrap((((k < 8n) ? k : 8n) * 8n)))),
                      18n
                    )
                    : null
                )
                : null
            )
        );
        if ((!al_truthy(hit))) {
          return "";
        } else {
          return (fnName + "@" + al_str(idx) + ": forbidden static code/data label address in staged arguments to " + tgt + " (stores through parameter)");
        }
      }
    }
  }
}

/** Scan `imap[s..i)` backward up to 8 instructions for a constant `(movz r imm 0)` setting register `r`, or -1. */
/** @param {readonly unknown[]} imap @param {bigint} j @param {bigint} lim @param {bigint} r @returns {bigint} */
function xavA64SaFindMovz(imap, j, lim, r) {
  if ((j < lim)) {
    return -1n;
  } else {
    const ins = al_at(imap, j);
    if ((al_eq(head(ins), sym("movz")) && al_equal(xavI1(ins), r) && al_equal(xavI3(ins), 0n))) {
      return xavI2(ins);
    } else if ((!((xavA64GprWriteMask(ins) & xavBit(r)) === 0n))) {
      return -1n;
    } else {
      return xavA64SaFindMovz(imap, al_wrap((j - 1n)), lim, r);
    }
  }
}

/** Union provenances of staged arguments `[boff + (skip + j)*8]` for `j < narg` matching sink mask `m10`. */
// local
/** @param {bigint} spUnk @param {bigint} boff @param {bigint} skip @param {bigint} j @param {bigint} narg @param {bigint} m10 @param {bigint} acc @returns {bigint} */
function xavA64SaStagedLoop(spSa, spUnk, boff, skip, j, narg, m10, acc) {
  if ((j >= narg)) {
    return acc;
  } else {
    const hit = ((j < 8n) ? al_bool((!((m10 & xavBit(j)) === 0n))) : al_bool((!((m10 & 512n) === 0n))));
    return xavA64SaStagedLoop(spSa, spUnk, boff, skip, al_wrap((j + 1n)), narg, m10, (
      al_truthy(hit)
        ? (acc | xavA64SaStkRead(spSa, spUnk, al_wrap((boff + al_wrap((al_wrap((skip + j)) * 8n)))), 8n))
        : acc
    ));
  }
}

/**
 * Compute exact staged-argument provenance hitting `m10` at a `rt_call_clo` / `rt_b_funcall` / `rt_b_apply` call,
 * falling back to `sp-all` when the staged count or base offset is unknown (or for `rt_b_apply`).
 */
// local
/** @param {unknown} tgt @param {readonly unknown[]} imap @param {bigint} s @param {bigint} i @param {bigint} m10 @param {bigint} spUnk @returns {bigint} */
function xavA64SaStagedProv(tgt, imap, s, i, m10, spSa, spUnk, spOff) {
  if (((m10 & 767n) === 0n)) {
    return 0n;
  } else {
    const isCc = al_equal(tgt, "rt_call_clo");
    const isFc = al_equal(tgt, "rt_b_funcall");
    const creg = (al_truthy(isCc) ? 1n : 0n);
    const areg = (al_truthy(isCc) ? 2n : 1n);
    const skip = (al_truthy(isCc) ? 0n : 1n);
    const lim = ((al_wrap((i - 8n)) > s) ? al_wrap((i - 8n)) : s);
    const k = (
      (al_truthy(isCc) || al_truthy(isFc))
        ? xavA64SaFindMovz(imap, al_wrap((i - 1n)), lim, creg)
        : -1n
    );
    if (((al_truthy(isCc) || al_truthy(isFc)) &&
      (k >= skip) &&
      (k <= 32n) &&
      (!(spOff === null)) &&
      spOff.has(areg))) {
      return xavA64SaStagedLoop(spSa, spUnk, (spOff.get(areg) ?? null), skip, 0n, al_wrap((k - skip)), m10, 0n);
    } else if (((m10 & 255n) === 0n)) {
      return 0n;
    } else {
      return xavA64SaStkAll(spSa, spUnk);
    }
  }
}

/**
 * Update `(sp-sa sp-unk tc stin)` across one store instruction `ins` with per-word pair precision (LOW-3) and downward
 * parameter-store sink tracking (`stin`). `sp-rel` is unboxed `sp - x29` (`<= 0` when known, `1` when unknown).
 */
// local
/** @param {readonly unknown[]} ins @param {unknown} imap @param {bigint} idx @param {bigint} p0 @param {bigint} p1 @param {bigint} p2 @param {bigint} p3 @param {bigint} p4 @param {bigint} p5 @param {bigint} fp0 @param {bigint} fp1 @param {bigint} fph @param {bigint} spm @param {bigint} tcm @param {bigint} spUnk @param {bigint} spRel @returns {[unknown, bigint, unknown, bigint]} */
function xavA64SaStepStore(ins, imap, idx, p0, p1, p2, p3, p4, p5, fp0, fp1, fph, spm, tcm, tc, spSa, spUnk, spRel, spOff) {
  const op = head(ins);
  const dbase = xavA64DynStoreBase(ins);
  if ((dbase >= 0n)) {
    const didx = xavA64DynIndex(ins);
    const stB = (
      ((dbase === 31n) ||
        (dbase === 29n) ||
        (dbase === 28n) ||
        (!(((spm | tcm) & xavA64RegBit(dbase, null)) === 0n)))
        ? 0n
        : xavA64PGet(dbase, p0, p1, p2, p3, p4, p5)
    );
    const stI = (((didx >= 0n) && (didx < 30n)) ? xavA64PGet(didx, p0, p1, p2, p3, p4, p5) : 0n);
    const stM = (stB | stI);
    const dp = (
      al_truthy(xavA64FpStoreOpP(op))
        ? xavA64FpGet(xavI1(ins), fp0, fp1, fph)
        : xavA64PGet(xavI1(ins), p0, p1, p2, p3, p4, p5)
    );
    const isSp = (
      al_bool((dbase === 31n)) ||
      (al_bool((dbase === 29n)) || al_bool((!((spm & xavA64RegBit(dbase, null)) === 0n))))
    );
    const isTc = (al_bool((dbase === 28n)) || al_bool((!((tcm & xavA64RegBit(dbase, null)) === 0n))));
    return [spSa, (al_truthy(isSp) ? (spUnk | dp) : spUnk), (al_truthy(isTc) ? xavA64SaTcOrUnk(tc, dp) : tc), (stM & 3071n)];
  } else {
    const [isSt, base, lo, _hi] = xavA64StoreSpan(ins);
    if ((!al_truthy(isSt))) {
      return [spSa, spUnk, tc, 0n];
    } else {
      const isFp = xavA64FpStoreOpP(op);
      const v1 = (
        al_truthy(isFp)
          ? xavA64FpGet(xavI1(ins), fp0, fp1, fph)
          : xavA64PGet(xavI1(ins), p0, p1, p2, p3, p4, p5)
      );
      const isPr = (
        al_eq(op, sym("stp-off")) ||
        (al_eq(op, sym("stp-pre")) || (al_eq(op, sym("stp-d-off")) || al_eq(op, sym("stp-q-off"))))
      );
      const v2 = (
        al_truthy(isPr)
          ? (
            al_truthy(isFp)
              ? xavA64FpGet(xavI2(ins), fp0, fp1, fph)
              : xavA64PGet(xavI2(ins), p0, p1, p2, p3, p4, p5)
          )
          : 0n
      );
      const vall = (v1 | v2);
      const isSpExact = (al_bool((base === 31n)) && al_bool((spRel <= 0n)));
      const isX29 = (
        (base === 29n)
          ? true
          : (al_truthy(isSpExact) ? isSpExact : (al_bool((!(spOff === null))) && al_bool(spOff.has(base))))
      );
      const xlo = ((base === 29n) ? lo : (al_truthy(isSpExact) ? al_wrap((spRel + lo)) : (al_truthy(isX29) ? al_wrap(((spOff.get(base) ?? null) + lo)) : lo)));
      if ((al_truthy(isX29) &&
        (al_eq(op, sym("str-x")) ||
          al_eq(op, sym("stur-x")) ||
          al_eq(op, sym("str-d")) ||
          al_eq(op, sym("stur-d"))))) {
        return [xavA64SaStkPut(spSa, xlo, v1), spUnk, tc, 0n];
      } else if ((al_truthy(isX29) &&
        (al_eq(op, sym("stp-off")) || al_eq(op, sym("stp-pre")) || al_eq(op, sym("stp-d-off"))))) {
        return [xavA64SaStkPut(xavA64SaStkPut(spSa, xlo, v1), al_wrap((xlo + 8n)), v2), spUnk, tc, 0n];
      } else if ((al_truthy(isX29) && (al_eq(op, sym("str-q")) || al_eq(op, sym("stur-q"))))) {
        return [xavA64SaStkPut(xavA64SaStkPut(spSa, xlo, v1), al_wrap((xlo + 8n)), v1), spUnk, tc, 0n];
      } else if ((al_truthy(isX29) && al_eq(op, sym("stp-q-off")))) {
        const s1 = xavA64SaStkPut(xavA64SaStkPut(spSa, xlo, v1), al_wrap((xlo + 8n)), v1);
        const s2 = xavA64SaStkPut(xavA64SaStkPut(s1, al_wrap((xlo + 16n)), v2), al_wrap((xlo + 24n)), v2);
        return [s2, spUnk, tc, 0n];
      } else if (((base === 31n) ||
        al_truthy(isX29) ||
        ((base >= 0n) && (base < 31n) && (!((spm & xavBit(base)) === 0n))))) {
        return [spSa, (spUnk | vall), tc, 0n];
      } else if (((base === 28n) &&
        (lo >= 512n) &&
        (lo < 8704n) &&
        (al_eq(op, sym("str-x")) ||
          al_eq(op, sym("stur-x")) ||
          al_eq(op, sym("str-d")) ||
          al_eq(op, sym("stur-d"))))) {
        return [spSa, spUnk, xavA64SaTcPut(tc, lo, v1), 0n];
      } else if (((base === 28n) &&
        (lo >= 512n) &&
        (lo < 8696n) &&
        (al_eq(op, sym("stp-off")) || al_eq(op, sym("stp-d-off"))))) {
        return [spSa, spUnk, xavA64SaTcPut(xavA64SaTcPut(tc, lo, v1), al_wrap((lo + 8n)), v2), 0n];
      } else if (((base === 28n) || ((base >= 0n) && (base < 31n) && (!((tcm & xavBit(base)) === 0n))))) {
        return [spSa, spUnk, xavA64SaTcOrUnk(tc, vall), 0n];
      } else {
        return [spSa, spUnk, tc, (xavA64PGet(base, p0, p1, p2, p3, p4, p5) & 3071n)];
      }
    }
  }
}

/**
 * Advance state `(p0..p5, fp0, fp1, fph, spm, tcm, tc, sp-sa, sp-unk, sp-rel, sp-off)` across one generic non-control
 * instruction `ins`, returning `(values next-st-vec stin tcrd)`.
 */
// local
/** @param {readonly unknown[]} ins @param {bigint} p0 @param {bigint} p1 @param {bigint} p2 @param {bigint} p3 @param {bigint} p4 @param {bigint} p5 @param {bigint} fp0 @param {bigint} fp1 @param {bigint} fph @param {bigint} spm @param {bigint} tcm @param {bigint} spUnk @param {bigint} spRel @param {bigint} tcProbe @param {boolean} xstrB @returns {[readonly unknown[], bigint, bigint]} */
function xavA64SaStepGeneric(ins, p0, p1, p2, p3, p4, p5, fp0, fp1, fph, spm, tcm, tc, spSa, spUnk, spRel, spOff, tcProbe, xstrB) {
  const op = head(ins);
  const w30 = (xavA64GprWriteMask(ins) & 1073741823n);
  const dm = xavA64FpDestMask(ins);
  const vrm = xavA64GprValReadMask(ins);
  const spm1 = (
    (w30 === 0n)
      ? spm
      : (() => {
        const s0 = ((spm & (w30 ^ 2147483647n)) | 536870912n);
        const s1 = ((!((vrm & (spm & 2147483647n)) === 0n)) ? (s0 | w30) : s0);
        const z0 = ((((w30 & 1n) === 0n) && (!((spm & 2147483648n) === 0n))) ? 1n : 0n);
        const wr0 = ((spm >> 32n) & 31n);
        const wr = (((wr0 >= 31n) || (!((w30 & (1n | xavBit(wr0))) === 0n))) ? 31n : wr0);
        const z11 = ((((w30 & 2048n) === 0n) && (!((spm & 137438953472n) === 0n))) ? 1n : 0n);
        const okw0 = ((spm >> 38n) & 31n);
        const okw = (((okw0 >= 31n) || (!((w30 & xavBit(okw0)) === 0n))) ? 31n : okw0);
        return (xavA64SpmPack(s1, z0, wr, z11, okw) | ((((w30 & 1n) === 0n) ? (spm & 8796093022208n) : 0n) | (((w30 & 2n) === 0n) ? (spm & 17592186044416n) : 0n)));
      })()
  );
  const tcm1 = (
    (w30 === 0n)
      ? tcm
      : (() => {
        const tlo0 = (((tcm & 1073741823n) & (w30 ^ 1073741823n)) | 268435456n);
        const tlo = ((!(((vrm & 1073741823n) & (tcm & 1073741823n)) === 0n)) ? (tlo0 | w30) : tlo0);
        const nhi = ((tcm >> 30n) & ((w30 & 536870911n) ^ 536870911n));
        return (tlo | al_wrap((nhi << 30n)));
      })()
  );
  const sr1 = (
    (al_eq(op, sym("stp-pre")) && al_equal(xavI3(ins), 31n))
      ? ((spRel <= 0n) ? al_wrap((spRel + al_wrap((8n * xavI4(ins))))) : 1n)
      : spRel
  );
  const so1 = ((spOff === null) ? null : xavA64SpoffDelMask(spOff, w30));
  const w = xavA64LoadWidth(op);
  const [gv, tr1] = ((w30 === 0n) ? [0n, 0n] : (al_truthy(xavA64FpToGprOpP(op)) ? [xavA64FpReadMask(xavA64FpSrcMask(ins), fp0, fp1, fph, 0n), 0n] : ((w > 0n) ? (() => {
  const di = xavA64DynIndex(ins);
  const b = ((al_eq(op, sym("ldp-off")) || al_eq(op, sym("ldp-post"))) ? xavI3(ins) : xavI2(ins));
  if ((di >= 0n)) {
    const tcP = (
      al_bool((b === 28n)) ||
      (
        al_bool((!((tcm & xavA64RegBit(b, null)) === 0n))) ||
        al_bool((!((tcm & xavA64RegBit(di, null)) === 0n)))
      )
    );
    return [((
      ((b === 31n) ||
        (!((spm & xavA64RegBit(b, null)) === 0n)) ||
        (!((spm & xavA64RegBit(di, null)) === 0n)))
        ? xavA64SaStkAll(spSa, spUnk)
        : 0n
    ) | ((al_truthy(tcP) ? (512n | xavA64SaTcOut(tc)) : 0n) | ((al_truthy(xstrB) ? 0n : xavA64PGet(b, p0, p1, p2, p3, p4, p5)) | xavA64PGet(di, p0, p1, p2, p3, p4, p5)))), (al_truthy(tcP) ? 4294967296n : 0n)];
  } else {
    return xavA64SaLoadw(b, xavA64LoadOff(ins), w, p0, p1, p2, p3, p4, p5, spm, tcm, tc, spSa, spUnk, spRel, spOff, tcProbe);
  }
})() : [xavA64PReadMask((vrm & 1073741823n), p0, p1, p2, p3, p4, p5, 0n), 0n])));
  const [sp1, su1, tc1, st1] = (() => {
  switch (op) {
    case sym("add-r"):
    case sym("sub-r"):
    case sym("orr-r"):
    case sym("eor-r"):
    case sym("and-r"):
    case sym("csel"):
    case sym("movk"):
    case sym("mul"):
    case sym("sdiv"):
    case sym("udiv"):
    case sym("madd"):
    case sym("msub"):
    case sym("add-r-lsl"):
    case sym("add-r-lsr"):
    case sym("add-r-asr"):
    case sym("orr-r-lsl"):
    case sym("add-ext"):
    case sym("sub-ext"):
    case sym("ldr-w"):
    case sym("ldur-w"):
    case sym("ldr-b"):
    case sym("ldur-b"):
    case sym("ldr-h"):
    case sym("ldur-h"):
    case sym("ldr-rx"):
    case sym("ldr-rb"):
    case sym("ldr-rd"):
    case sym("ldur-d"):
    case sym("ldr-d"):
    case sym("fcmp-d"):
    case sym("fadd-d"):
    case sym("fsub-d"):
    case sym("fmul-d"):
    case sym("fdiv-d"):
    case sym("fmov-dd"):
    case sym("fmov-di"):
    case sym("v-movi0"):
    case sym("fmov-dx"):
    case sym("fmov-xd"):
    case sym("scvtf-dx"):
    case sym("fcvtzs-xd"):
    case sym("v-dup-gpr"):
    {
      return [spSa, spUnk, tc, 0n];
    }
    default:
    {
      return xavA64SaStepStore(ins, null, -1n, p0, p1, p2, p3, p4, p5, fp0, fp1, fph, spm, tcm, tc, spSa, spUnk, spRel, spOff);
    }
  }
})();
  const [q0, q1, q2, q3, q4, q5] = xavA64PSetMask(w30, gv, p0, p1, p2, p3, p4, p5);
  if ((dm === 0n)) {
    return [[q0, q1, q2, q3, q4, q5, fp0, fp1, fph, spm1, tcm1, tc1, sp1, su1, sr1, so1], st1, tr1];
  } else if ((al_eq(op, sym("ldp-d-off")) &&
    (al_equal(xavI3(ins), 29n) ||
      (al_equal(xavI3(ins), 31n) && (spRel <= 0n)) ||
      ((!(spOff === null)) && spOff.has(xavI3(ins)))))) {
    const b = xavI3(ins);
    const bo = (al_equal(b, 29n) ? 0n : (al_equal(b, 31n) ? spRel : (spOff.get(b) ?? null)));
    const lo = al_wrap((bo + al_wrap((8n * xavI4(ins)))));
    const v1 = xavA64SaStkRead(spSa, spUnk, lo, 8n);
    const v2 = xavA64SaStkRead(spSa, spUnk, al_wrap((lo + 8n)), 8n);
    const [a0, a1, ah] = xavA64FpSet(xavI1(ins), v1, fp0, fp1, fph);
    const [n0, n1, nh] = xavA64FpSet(xavI2(ins), v2, a0, a1, ah);
    return [[q0, q1, q2, q3, q4, q5, n0, n1, nh, spm1, tcm1, tc1, sp1, su1, sr1, so1], st1, tr1];
  } else {
    const [fv, tr2] = (() => {
  switch (op) {
    case sym("fmov-dx"):
    case sym("fmov-sx"):
    case sym("scvtf-dx"):
    {
      return [xavA64PGet(xavI2(ins), p0, p1, p2, p3, p4, p5), 0n];
    }
    case sym("v-dup-gpr"):
    {
      return [xavA64PGet(xavI3(ins), p0, p1, p2, p3, p4, p5), 0n];
    }
    case sym("ldr-d"):
    case sym("ldur-d"):
    case sym("ldr-s"):
    case sym("ldur-s"):
    case sym("ldr-q"):
    case sym("ldur-q"):
    case sym("ldr-rd"):
    case sym("ldr-rs"):
    case sym("ldr-rq"):
    case sym("ldp-d-off"):
    case sym("ldp-q-off"):
    {
      const b = nth(((al_eq(op, sym("ldp-d-off")) || al_eq(op, sym("ldp-q-off"))) ? 3n : 2n), ins);
      const di = xavA64DynIndex(ins);
      const roF64 = xavA64RoSaLoadOkP(ins, spOff);
      if ((al_truthy(roF64) && (di < 0n))) {
        return [0n, 0n];
      } else if ((di >= 0n)) {
        const tcP = (
          al_bool((b === 28n)) ||
          (
            al_bool((!((tcm & xavA64RegBit(b, null)) === 0n))) ||
            al_bool((!((tcm & xavA64RegBit(di, null)) === 0n)))
          )
        );
        return [((
          ((b === 31n) ||
            (!((spm & xavA64RegBit(b, null)) === 0n)) ||
            (!((spm & xavA64RegBit(di, null)) === 0n)))
            ? xavA64SaStkAll(spSa, spUnk)
            : 0n
        ) | ((al_truthy(tcP) ? (512n | xavA64SaTcOut(tc)) : 0n) | ((al_truthy(roF64) ? 0n : xavA64PGet(b, p0, p1, p2, p3, p4, p5)) | xavA64PGet(di, p0, p1, p2, p3, p4, p5)))), (al_truthy(tcP) ? 4294967296n : 0n)];
      } else {
        return xavA64SaLoadw(b, xavA64LoadOff(ins), w, p0, p1, p2, p3, p4, p5, spm, tcm, tc, spSa, spUnk, spRel, spOff, tcProbe);
      }
    }
    default:
    {
      return [xavA64FpReadMask(xavA64FpSrcMask(ins), fp0, fp1, fph, 0n), 0n];
    }
  }
})();
    const [n0, n1, nh] = xavA64FpSetMask(dm, fv, fp0, fp1, fph);
    return [[q0, q1, q2, q3, q4, q5, n0, n1, nh, spm1, tcm1, tc1, sp1, su1, sr1, so1], st1, (tr1 | tr2)];
  }
}

/**
 * Read `(values prov tcrd)` of a `w`-byte load from `[b + off]`: preserves full 12-bit provenance and records any
 * unwritten TC slot read bit into `tcrd`.
 */
// local
/** @param {bigint} b @param {bigint} off @param {bigint} w @param {bigint} p0 @param {bigint} p1 @param {bigint} p2 @param {bigint} p3 @param {bigint} p4 @param {bigint} p5 @param {bigint} spm @param {bigint} tcm @param {bigint} spUnk @param {bigint} spRel @param {bigint} tcProbe @returns {[bigint, bigint]} */
function xavA64SaLoadw(b, off, w, p0, p1, p2, p3, p4, p5, spm, tcm, tc, spSa, spUnk, spRel, spOff, tcProbe) {
  if ((b === 29n)) {
    return [xavA64SaStkRead(spSa, spUnk, off, w), 0n];
  } else if (((b === 31n) && (spRel <= 0n))) {
    return [xavA64SaStkRead(spSa, spUnk, al_wrap((spRel + off)), w), 0n];
  } else if (((!(spOff === null)) && spOff.has(b))) {
    return [xavA64SaStkRead(spSa, spUnk, al_wrap(((spOff.get(b) ?? null) + off)), w), 0n];
  } else if (((b === 31n) || ((b >= 0n) && (b < 31n) && (!((spm & xavBit(b)) === 0n))))) {
    return [xavA64SaStkAll(spSa, spUnk), 0n];
  } else if ((b === 28n)) {
    return xavA64SaTcReadInfo(tc, off, w, tcProbe);
  } else if (((b >= 0n) && (b < 31n) && (!((tcm & xavBit(b)) === 0n)))) {
    return [(512n | xavA64SaTcOut(tc)), 4294967296n];
  } else {
    return [xavA64PGet(b, p0, p1, p2, p3, p4, p5), 0n];
  }
}

/** Update unboxed `sp-rel` (`sp - x29`, `<= 0` known or `1` unknown) and `sp-off` across a 1-source GPR/SP arithmetic op. */
// local
/** @param {string} op @param {readonly unknown[]} ins @param {bigint} d @param {bigint} sr @param {bigint} spRel @param {bigint} fnFl @returns {[bigint, unknown]} */
function xavA64SaStepSpAlu(op, ins, d, sr, spRel, spOff, fnFl) {
  if (((d === 29n) && al_eq(op, sym("mov-rr")) && al_equal(sr, 31n))) {
    return [0n, spOff];
  } else if (((d === 31n) && al_eq(op, sym("mov-rr")) && al_equal(sr, 29n))) {
    return [0n, spOff];
  } else if (((d === 31n) &&
    (al_eq(op, sym("add-i")) ||
      al_eq(op, sym("sub-i")) ||
      al_eq(op, sym("add-i12")) ||
      al_eq(op, sym("sub-i12"))) &&
    al_equal(sr, 31n) &&
    (spRel <= 0n))) {
    return [al_wrap((spRel + (al_eq(op, sym("add-i")) ? xavI3(ins) : (al_eq(op, sym("sub-i")) ? al_wrap((0n - xavI3(ins))) : (al_eq(op, sym("add-i12")) ? al_wrap((4096n * xavI3(ins))) : al_wrap((-4096n * xavI3(ins)))))))), spOff];
  } else if ((d === 31n)) {
    return [1n, spOff];
  } else if (((al_eq(op, sym("mov-rr")) ||
      al_eq(op, sym("add-i")) ||
      al_eq(op, sym("sub-i")) ||
      al_eq(op, sym("add-i12")) ||
      al_eq(op, sym("sub-i12"))) &&
    (al_equal(sr, 29n) ||
      (al_equal(sr, 31n) && (spRel <= 0n)) ||
      ((!(spOff === null)) && spOff.has(sr))))) {
    const bo = (al_equal(sr, 29n) ? 0n : (al_equal(sr, 31n) ? spRel : (spOff.get(sr) ?? null)));
    const dl = (al_eq(op, sym("mov-rr")) ? 0n : (al_eq(op, sym("add-i")) ? xavI3(ins) : (al_eq(op, sym("sub-i")) ? al_wrap((0n - xavI3(ins))) : (al_eq(op, sym("add-i12")) ? al_wrap((4096n * xavI3(ins))) : al_wrap((-4096n * xavI3(ins)))))));
    const s0 = ((spOff === null) ? null : xavA64SpoffDel(spOff, d));
    return [spRel, mapPut(((s0 === null) ? new Map() : s0), d, al_wrap((bo + dl)))];
  } else if ((al_eq(op, sym("sub-i")) &&
    (d === 0n) &&
    al_equal(xavI3(ins), 5n) &&
    al_truthy(fixnump(sr)) &&
    (sr >= 0n) &&
    (sr < 19n) &&
    (!(spOff === null)) &&
    spOff.has(al_wrap((100n + sr))))) {
    const v = (spOff.get(al_wrap((100n + sr))) ?? null);
    const s0 = xavA64SpoffDel(spOff, 0n);
    return [spRel, mapPut(((s0 === null) ? new Map() : s0), 201n, v)];
  } else if (((al_eq(op, sym("add-i")) || al_eq(op, sym("add-i12"))) &&
    al_truthy(fixnump(d)) &&
    (d >= 0n) &&
    (d < 30n) &&
    al_truthy(fixnump(sr)) &&
    (!(spOff === null)) &&
    (!(xavA64XstrStepAdd(op, ins, al_map_get_or(spOff, al_wrap((300n + sr)), 0n)) === 0n)))) {
    const nm = xavA64XstrStepAdd(op, ins, al_map_get_or(spOff, al_wrap((300n + sr)), 0n));
    const s0 = xavA64SpoffDel(spOff, d);
    return [spRel, mapPut(((s0 === null) ? new Map() : s0), al_wrap((300n + d)), nm)];
  } else if ((al_eq(op, sym("mov-rr")) &&
    al_truthy(fixnump(d)) &&
    (d >= 0n) &&
    (d < 30n) &&
    al_truthy(fixnump(sr)) &&
    (!(spOff === null)) &&
    spOff.has(al_wrap((300n + sr))))) {
    const s0 = xavA64SpoffDel(spOff, d);
    return [spRel, mapPut(((s0 === null) ? new Map() : s0), al_wrap((300n + d)), (spOff.get(al_wrap((300n + sr))) ?? null))];
  } else if (((!((fnFl & 2n) === 0n)) &&
    al_eq(op, sym("mov-rr")) &&
    (d >= 19n) &&
    (d <= 25n) &&
    al_truthy(fixnump(sr)) &&
    (sr >= 0n) &&
    (sr < 19n))) {
    const s0 = xavA64SpoffDel(spOff, d);
    return [spRel, mapPut(((s0 === null) ? new Map() : s0), al_wrap((100n + sr)), d)];
  } else if ((spOff === null)) {
    return [spRel, null];
  } else {
    return [spRel, xavA64SpoffDel(spOff, d)];
  }
}

/**
 * Pack `(z0, wr-reg, z11, ok-wr)` into high bits of `spm` (bit 31 = `x0 == 0`; bits 32..36 = callee-saved reg `19..25`
 * proven writable when `x0 != 0`; bit 37 = `x11 == 0`; bits 38..42 = callee-saved reg already proven writable on all
 * paths reaching here), keeping low 31 bits `spm[0..30]` unchanged.
 */
// local
/** @param {bigint} spm31 @param {bigint} z0 @param {bigint} wr @param {bigint} z11 @param {bigint} okw @returns {bigint} */
function xavA64SpmPack(spm31, z0, wr, z11, okw) {
  return ((spm31 & 2147483647n) | (((z0 === 0n) ? 0n : 2147483648n) | (al_wrap(((wr & 31n) << 32n)) | (((z11 === 0n) ? 0n : 137438953472n) | al_wrap(((okw & 31n) << 38n))))));
}

/**
 * Update `spm`'s high `(z0, wr, z11, okw)` metadata across a GPR write to register `d`: `(movz 0 0 0)` or `(mov-rr 0 11)`
 * with `z11=1` sets `z0=1`; `(movz 0 1 0)` sets `wr=okw`; `(movz 11 0 0)` sets `z11=1`; `(cset 0 "ne")` after
 * `(cmp-i 0 0)` and `(and-r 0 0 _)` preserve `wr`.
 */
// local
/** @param {string} op @param {readonly unknown[]} ins @param {readonly unknown[]} imap @param {bigint} s @param {bigint} i @param {bigint} spm @param {bigint} d @returns {bigint} */
function xavA64SpmMetaStep(op, ins, imap, s, i, spm, d) {
  const z0 = (((spm & 2147483648n) === 0n) ? 0n : 1n);
  const wr = ((spm >> 32n) & 31n);
  const z11 = (((spm & 137438953472n) === 0n) ? 0n : 1n);
  const okw = ((spm >> 38n) & 31n);
  const okw1 = ((d === okw) ? 31n : okw);
  const nt5 = (spm & 8796093022208n);
  const nt51 = (spm & 17592186044416n);
  if ((d === 0n)) {
    const nt5b = (
      (al_eq(op, sym("movz")) &&
        al_equal(xavI3(ins), 0n) &&
        al_truthy(fixnump(xavI2(ins))) &&
        (!((xavI2(ins) & 7n) === 5n)) &&
        (!((xavI2(ins) & 7n) === 1n)))
        ? 8796093022208n
        : 0n
    );
    return ((nt5b | nt51) | ((al_eq(op, sym("movz")) && al_equal(xavI2(ins), 0n) && al_equal(xavI3(ins), 0n)) ? xavA64SpmPack(spm, 1n, 31n, z11, okw1) : ((al_eq(op, sym("movz")) && al_equal(xavI2(ins), 1n) && al_equal(xavI3(ins), 0n)) ? xavA64SpmPack(spm, 0n, okw1, z11, okw1) : ((al_eq(op, sym("mov-rr")) && al_equal(xavI2(ins), 11n) && (z11 === 1n)) ? xavA64SpmPack(spm, 1n, 31n, z11, okw1) : ((al_eq(op, sym("mov-rr")) &&
      al_truthy(fixnump(xavI2(ins))) &&
      (xavI2(ins) >= 0n) &&
      (xavI2(ins) < 30n) &&
      (xavA64SaFindK48(
        imap,
        al_wrap((i - 1n)),
        ((al_wrap((i - 20n)) > 0n) ? al_wrap((i - 20n)) : 0n),
        xavI2(ins)
      ) === 0n)) ? xavA64SpmPack(spm, 1n, 31n, z11, okw1) : ((al_eq(op, sym("cset")) &&
      al_equal(xavI2(ins), "ne") &&
      (wr < 31n) &&
      (i > s) &&
      al_truthy((() => {
        const pv = al_at(imap, al_wrap((i - 1n)));
        return (al_eq(head(pv), sym("cmp-i")) && (al_equal(xavI1(pv), 0n) && al_equal(xavI2(pv), 0n)));
      })())) ? xavA64SpmPack(spm, 0n, wr, z11, okw1) : ((al_eq(op, sym("and-r")) &&
      (wr < 31n) &&
      (al_equal(xavI2(ins), 0n) || al_equal(xavI3(ins), 0n))) ? xavA64SpmPack(spm, 0n, wr, z11, okw1) : xavA64SpmPack(spm, 0n, 31n, z11, okw1))))))));
  } else if ((d === 1n)) {
    return (spm & 17592186044415n);
  } else if ((d === 11n)) {
    return ((nt5 | nt51) | xavA64SpmPack(spm, z0, ((d === wr) ? 31n : wr), ((al_eq(op, sym("movz")) && al_equal(xavI2(ins), 0n) && al_equal(xavI3(ins), 0n)) ? 1n : 0n), okw1));
  } else if (((d === wr) || (d === okw))) {
    return ((nt5 | nt51) | xavA64SpmPack(spm, z0, ((d === wr) ? 31n : wr), z11, okw1));
  } else {
    return spm;
  }
}

/**
 * Resolve `(values wr-reg wr-slot)` for `(bl "rt_w1d_vec_writable")` at `imap[i]` following `(sub-i 0 r 5)`:
 * returns `wr-reg` in `19..25` directly or via `sp-off[100+r]` alias, and `wr-slot < 0` when `sp-off[100+r]` names a
 * spilled `x29` frame slot.
 */
// local
/** @param {unknown} tgt @param {readonly unknown[]} imap @param {bigint} s @param {bigint} i @returns {[bigint, bigint]} */
function xavA64SaBlWrInfo(tgt, imap, s, i, spOff) {
  if ((al_equal(tgt, "rt_w1d_vec_writable") && (i > s))) {
    const pv = al_at(imap, al_wrap((i - 1n)));
    if ((al_eq(head(pv), sym("sub-i")) &&
      al_equal(xavI1(pv), 0n) &&
      al_equal(xavI3(pv), 5n) &&
      al_truthy(fixnump(xavI2(pv))))) {
      const r = xavI2(pv);
      if (((r >= 19n) && (r <= 25n))) {
        return [r, 0n];
      } else if (((!(spOff === null)) && spOff.has(201n))) {
        const v = (spOff.get(201n) ?? null);
        if ((v < 0n)) {
          return [31n, v];
        } else {
          return [v, 0n];
        }
      } else if (((r >= 0n) && (r < 19n) && (!(spOff === null)) && spOff.has(al_wrap((100n + r))))) {
        const v = (spOff.get(al_wrap((100n + r))) ?? null);
        if ((v < 0n)) {
          return [31n, v];
        } else {
          return [v, 0n];
        }
      } else {
        return [31n, 0n];
      }
    } else {
      return [31n, 0n];
    }
  } else {
    return [31n, 0n];
  }
}

/**
 * Return callee-saved register `v` (19..25) when `bl "rt_w1d_vec_writable"` at `imap[i]` directly follows `(sub-i 0 v 5)`;
 * else `31` (none).
 */
/** @param {unknown} tgt @param {readonly unknown[]} imap @param {bigint} s @param {bigint} i @returns {bigint} */
function xavA64SaBlWrReg(tgt, imap, s, i) {
  const [wr, _sl] = xavA64SaBlWrInfo(tgt, imap, s, i, null);
  return wr;
}

/** Step a non-tail `bl` or `blr` call in `xav-a64-sa-blk-step`, returning `(values call-vec acc1)`. */
// local
/** @param {readonly unknown[]} fctx @param {string} op @param {readonly unknown[]} ins @param {bigint} s @param {bigint} i @param {bigint} p0 @param {bigint} p1 @param {bigint} fp0 @param {bigint} fp1 @param {bigint} fph @param {bigint} spm @param {bigint} tcm @param {bigint} spUnk @param {readonly unknown[]} acc @returns {[readonly unknown[], readonly unknown[]]} */
function xavA64SaStepCall(fctx, op, ins, s, i, p0, p1, fp0, fp1, fph, spm, tcm, tc, spSa, spUnk, spOff, acc) {
  const imap = al_at(fctx, 0n);
  const isBl = al_eq(op, sym("bl"));
  const tgt = (al_truthy(isBl) ? xavI1(ins) : null);
  const [_u, sv, rtPm] = (
  al_truthy(isBl)
    ? xavA64SaResolveTgt(tgt, al_at(fctx, 2n), al_at(fctx, 3n), al_at(fctx, 5n), al_at(fctx, 7n), imap, i)
    : (() => {
      const ar = xavA64SaIndCallArity(imap, al_wrap((i - 1n)), ((al_wrap((i - 16n)) > s) ? al_wrap((i - 16n)) : s));
      const cs = xavA64SaCstinFor(al_at(fctx, 5n), al_at(fctx, 7n), ar);
      return [null, [al_at(fctx, 3n), 0n, 0n, 0n, 0n, cs, -281474976710657n, (((cs & 512n) === 0n) ? 0n : 8589934591n)], 0n];
    })()
);
  const stP = (
    al_truthy(isBl)
      ? (al_equal(tgt, "rt_call_clo") || (al_equal(tgt, "rt_b_funcall") || al_equal(tgt, "rt_b_apply")))
      : null
  );
  const [np0a, np1, nfp0, nfp1, nfph, ntc, nstin, ptcr] = xavA64SaCallEffect(
  sv,
  rtPm,
  p0,
  p1,
  fp0,
  fp1,
  fph,
  tc,
  stP,
  (
    al_truthy(stP)
      ? xavA64SaStagedProv(tgt, imap, s, i, ((sv === null) ? 0n : (al_at(sv, 5n) & 1023n)), spSa, spUnk, spOff)
      : 0n
  ),
  al_at(fctx, 6n)
);
  const np0 = (
    (al_truthy(isBl) &&
      (al_equal(tgt, "rt_b_at") || al_equal(tgt, "rt_b_vec_ref")) &&
      ((p0 & 1023n) === 0n) &&
      ((!((spm & 8796093022208n) === 0n)) || al_truthy(xavA64TcmNt5P(tcm, 0n))))
      ? 0n
      : np0a
  );
  const [wr, wsl] = (al_truthy(isBl) ? xavA64SaBlWrInfo(tgt, imap, s, i, spOff) : [31n, 0n]);
  const acc0 = ((nstin === 0n) ? acc : mapPut(acc, 5n, (al_at(acc, 5n) | nstin)));
  const acc1 = ((ptcr === 0n) ? acc0 : mapPut(acc0, 7n, xavA64SaTrOr(al_at(acc0, 7n), ptcr)));
  const nt5 = (
    (vecp(sv) &&
      ((al_at(sv, 0n) & 2199023255552n) === 0n) &&
      al_truthy(xavA64SaInNt5P((al_at(sv, 1n) & 1023n), p0, p1, fp0, fp1, fph, tc, tcm)))
      ? 8796093022208n
      : 0n
  );
  const nt51 = (
    (vecp(sv) &&
      ((al_at(sv, 0n) & 4398046511104n) === 0n) &&
      al_truthy(xavA64SaInNt5P(((al_at(sv, 1n) >> 10n) & 1023n), p0, p1, fp0, fp1, fph, tc, tcm)))
      ? 17592186044416n
      : 0n
  );
  const spm1 = (xavA64SpmPack(((spm & 1073217536n) | 536870912n), 0n, wr, 0n, ((spm >> 38n) & 31n)) | (nt5 | nt51));
  const nhi = (((tcm >> 30n) & 536346624n) | ((((!(nt5 === 0n)) || ((np0 & 2047n) === 0n)) ? 1n : 0n) | (((!(nt51 === 0n)) || (((np0 >> 12n) & 2047n) === 0n)) ? 2n : 0n)));
  const tcm1 = ((((tcm & 1073741823n) & 1073217536n) | 268435456n) | al_wrap((nhi << 30n)));
  const so0 = ((spOff === null) ? null : xavA64SpoffDelMask(spOff, 524287n));
  const so1 = ((wsl < 0n) ? mapPut(((so0 === null) ? new Map() : so0), 200n, wsl) : so0);
  return [[np0, np1, nfp0, nfp1, nfph, spm1, tcm1, ntc, so1], acc1];
}

/**
 * Step a terminator branch (`b`, `bcond`, `cbz`, `cbnz`, `tbz`, `tbnz`, `br`) in `xav-a64-sa-blk-step`, folding
 * direct or indirect tail transfers into `acc` and returning `(values st-out acc1 dead-p)`.
 */
// local
/** @param {readonly unknown[]} fctx @param {string} op @param {readonly unknown[]} ins @param {bigint} s @param {bigint} i @param {bigint} p0 @param {bigint} p1 @param {bigint} p2 @param {bigint} p3 @param {bigint} p4 @param {bigint} p5 @param {bigint} fp0 @param {bigint} fp1 @param {bigint} fph @param {bigint} spm @param {bigint} tcm @param {bigint} spUnk @param {bigint} spRel @param {bigint} x0k @param {readonly unknown[]} acc @returns {[readonly unknown[], readonly unknown[], boolean]} */
function xavA64SaStepBranch(fctx, op, ins, s, i, p0, p1, p2, p3, p4, p5, fp0, fp1, fph, spm, tcm, tc, spSa, spUnk, spRel, spOff, x0k, acc) {
  const imap = al_at(fctx, 0n);
  const stOut = [p0, p1, p2, p3, p4, p5, fp0, fp1, fph, spm, tcm, tc, spSa, spUnk, spRel, spOff, x0k];
  if (al_eq(op, sym("br"))) {
    if ((al_truthy(xavA64MatchJtblBrP(imap, i, xavI1(ins))) ||
      (xavA64CatchUnwindLen(imap, s, al_wrap((i + 1n))) > 0n))) {
      return [stOut, acc, true];
    } else {
      const ar = xavA64SaIndCallArity(imap, al_wrap((i - 1n)), ((al_wrap((i - 16n)) > s) ? al_wrap((i - 16n)) : s));
      const cs = xavA64SaCstinFor(al_at(fctx, 5n), al_at(fctx, 7n), ar);
      const [np0, np1, nfp0, nfp1, nfph, ntc, nstin, ptcr] = xavA64SaCallEffect(
  [al_at(fctx, 3n), 0n, 0n, 0n, 0n, cs, -281474976710657n, (((cs & 512n) === 0n) ? 0n : 8589934591n)],
  0n,
  p0,
  p1,
  fp0,
  fp1,
  fph,
  tc,
  null,
  0n,
  al_at(fctx, 6n)
);
      const acc0 = ((nstin === 0n) ? acc : mapPut(acc, 5n, (al_at(acc, 5n) | nstin)));
      const acc0b = ((ptcr === 0n) ? acc0 : mapPut(acc0, 7n, xavA64SaTrOr(al_at(acc0, 7n), ptcr)));
      const nt5 = (al_bool(((al_at(fctx, 3n) & 2199023255552n) === 0n)) && al_bool(((np0 & 1023n) === 0n)));
      const nt51 = (
        al_bool(((al_at(fctx, 3n) & 4398046511104n) === 0n)) &&
        al_bool((((np0 >> 12n) & 1023n) === 0n))
      );
      const acc1 = xavA64SaAccRet(
        np0,
        np1,
        nfp0,
        nfp1,
        nfph,
        ntc,
        -281474976710657n,
        nt5,
        nt51,
        al_at(fctx, 4n),
        acc0b
      );
      return [stOut, acc1, true];
    }
  } else {
    const tgt = (() => {
      switch (op) {
        case sym("b"):
        {
          return xavI1(ins);
        }
        case sym("tbz"):
        case sym("tbnz"):
        {
          return xavI3(ins);
        }
        default:
        {
          return xavI2(ins);
        }
      }
    })();
    if ((stringp(tgt) &&
      (!((al_at(fctx, 1n)).has(xavLblKey(tgt)))) &&
      (!al_truthy(xavA64TrapLblP(tgt))))) {
      const [_u, sv, rtPm] = xavA64SaResolveTgt(tgt, al_at(fctx, 2n), al_at(fctx, 3n), al_at(fctx, 5n), al_at(fctx, 7n), imap, i);
      const stP = (al_equal(tgt, "rt_call_clo") || (al_equal(tgt, "rt_b_funcall") || al_equal(tgt, "rt_b_apply")));
      const [np0, np1, nfp0, nfp1, nfph, ntc, nstin, ptcr] = xavA64SaCallEffect(
  sv,
  rtPm,
  p0,
  p1,
  fp0,
  fp1,
  fph,
  tc,
  stP,
  (
    al_truthy(stP)
      ? xavA64SaStagedProv(tgt, imap, s, i, ((sv === null) ? 0n : (al_at(sv, 5n) & 1023n)), spSa, spUnk, spOff)
      : 0n
  ),
  al_at(fctx, 6n)
);
      const acc0 = ((nstin === 0n) ? acc : mapPut(acc, 5n, (al_at(acc, 5n) | nstin)));
      const acc0b = ((ptcr === 0n) ? acc0 : mapPut(acc0, 7n, xavA64SaTrOr(al_at(acc0, 7n), ptcr)));
      const tk = ((vecp(sv) && (al_len(sv) >= 7n)) ? al_at(sv, 6n) : -281474976710657n);
      const nt5 = (
        vecp(sv)
          ? (
            ((al_at(sv, 0n) & 2199023255552n) === 0n)
              ? xavA64SaInNt5P((al_at(sv, 1n) & 1023n), p0, p1, fp0, fp1, fph, tc, tcm)
              : null
          )
          : null
      );
      const nt51 = (
        vecp(sv)
          ? (
            ((al_at(sv, 0n) & 4398046511104n) === 0n)
              ? xavA64SaInNt5P(((al_at(sv, 1n) >> 10n) & 1023n), p0, p1, fp0, fp1, fph, tc, tcm)
              : null
          )
          : null
      );
      const acc1 = xavA64SaAccRet(np0, np1, nfp0, nfp1, nfph, ntc, tk, nt5, nt51, al_at(fctx, 4n), acc0b);
      return [stOut, acc1, al_eq(op, sym("b"))];
    } else {
      return [stOut, acc, (al_eq(op, sym("b")) ? (stringp(tgt) ? xavA64TrapLblP(tgt) : null) : null)];
    }
  }
}

/** Step `(spm, sp-off, tcm)` across `(adr-lbl d lbl)` or `(adr-lbl-add d lbl add)` in `xav-a64-sa-blk-step`. */
// local
/** @param {string} op @param {readonly unknown[]} ins @param {readonly unknown[]} imap @param {bigint} s @param {bigint} i @param {bigint} spm @param {bigint} tcm @param {XaiStrIntMap} xlens @param {bigint} fnFl @returns {[bigint, unknown, bigint]} */
function xavA64SaStepAdr(op, ins, imap, s, i, spm, spOff, tcm, xlens, fnFl) {
  const d = xavI1(ins);
  const spm0 = (
    ((!((fnFl & 2n) === 0n)) || al_equal(d, 0n) || al_equal(d, 1n) || al_equal(d, 11n))
      ? xavA64SpmMetaStep(op, ins, imap, s, i, spm, d)
      : spm
  );
  const ntOk = (
    al_eq(op, sym("adr-lbl")) ||
    (al_bool((!((xavI3(ins) & 7n) === 5n))) && al_bool((!((xavI3(ins) & 7n) === 1n))))
  );
  const spm1 = (al_equal(d, 0n) ? (al_truthy(ntOk) ? (spm0 | 8796093022208n) : (spm0 & 26388279066623n)) : (al_equal(d, 1n) ? (al_truthy(ntOk) ? (spm0 | 17592186044416n) : (spm0 & 17592186044415n)) : spm0));
  const so0 = ((spOff === null) ? null : xavA64SpoffDel(spOff, d));
  const so1 = ((al_eq(op, sym("adr-lbl-add")) &&
    al_truthy(fixnump(d)) &&
    (d >= 0n) &&
    (d < 30n) &&
    al_equal(xavI3(ins), 2n) &&
    stringp(xavI2(ins)) &&
    al_truthy(xavAmirUserNsP(xavI2(ins), "xstr_"))) ? (() => {
    const bl = al_map_get_or(xlens, xavI2(ins), -1n);
    if (((bl > 0n) && (bl <= 16777215n))) {
      return mapPut(((so0 === null) ? new Map() : so0), al_wrap((300n + d)), al_wrap((-281474976720000n - bl)));
    } else {
      return so0;
    }
  })() : ((al_eq(op, sym("adr-lbl")) &&
    al_truthy(fixnump(d)) &&
    (d >= 0n) &&
    (d < 30n) &&
    stringp(xavI2(ins)) &&
    al_truthy(xavAmirUserNsP(xavI2(ins), "xba_dfk_"))) ? mapPut(((so0 === null) ? new Map() : so0), al_wrap((300n + d)), -281474976710667n) : so0));
  const tcm1 = (al_truthy(fixnump(d)) ? xavA64TcmSetNt5(tcm, d, ntOk) : tcm);
  return [spm1, so1, tcm1];
}

/** Build merged `(100..104)` discriminant correlation preserving `ca`'s correlation against `cb`/`eb`/`sa-b`, or nil. */
/** @param {XaiIntIntMap} c1 @param {XaiIntIntMap} ca @param {XaiIntIntMap} cb @param {XaiIntIntMap} eb @param {bigint} saB @returns {unknown} */
function xavA64MergeDiscKeep(c1, ca, cb, eb, saB) {
  if ((!(ca.has(100n) && ca.has(101n)))) {
    return null;
  } else {
    const k = (ca.get(100n) ?? null);
    const w = (ca.get(101n) ?? null);
    const dr0 = al_map_get_or(ca, 102n, 0n);
    const dm = al_map_get_or(ca, 104n, xavBit(dr0));
    const cleanB = ((w < 0n) ? al_bool(((al_map_get_or(eb, w, 0n) & 18n) === 0n)) : al_bool(((saB & w) === 0n)));
    const sameB = (
      al_bool(cb.has(100n)) &&
      (
        al_bool(cb.has(101n)) &&
        (al_bool(((cb.get(100n) ?? null) === k)) && al_bool(((cb.get(101n) ?? null) === w)))
      )
    );
    const dmb = (al_truthy(sameB) ? (dm & al_map_get_or(cb, 104n, xavBit(al_map_get_or(cb, 102n, 0n)))) : 0n);
    const mr = xavA64DiscMatchDr(dm, cb, k);
    const ndm = (al_truthy(cleanB) ? dm : ((dmb > 0n) ? dmb : ((mr >= 0n) ? xavBit(mr) : 0n)));
    if ((ndm === 0n)) {
      return null;
    } else {
      const dr = ((!((ndm & xavBit(dr0)) === 0n)) ? dr0 : xavA64FirstBit(ndm, 0n));
      const m0 = mapPut(mapPut(mapPut(c1, 100n, k), 101n, w), 102n, dr);
      const m = ((!(ndm === xavBit(dr))) ? mapPut(m0, 104n, ndm) : m0);
      if ((ca.has(103n) &&
        al_truthy((() => {
          const sw = (ca.get(103n) ?? null);
          return (
            ((al_map_get_or(eb, sw, 0n) & 18n) === 0n)
              ? true
              : al_or(
                (
                  al_truthy(sameB)
                    ? (
                      al_bool((dmb > 0n)) &&
                      (
                        al_bool(((ndm & (dmb ^ 1073741823n)) === 0n)) &&
                        (al_bool(cb.has(103n)) && al_bool(((cb.get(103n) ?? null) === sw)))
                      )
                    )
                    : null
                ),
                () => (
                  (ndm === xavBit(dr))
                    ? (
                      cb.has(dr)
                        ? (al_truthy(xavA64K48P((cb.get(dr) ?? null))) ? al_bool(((cb.get(dr) ?? null) === k)) : null)
                        : null
                    )
                    : null
                )
              )
          );
        })()))) {
        return mapPut(m, 103n, (ca.get(103n) ?? null));
      } else {
        return m;
      }
    }
  }
}

/** Find a register `r` in 30-bit mask `dm` whose exact 48-bit constant in `cb` equals `k`, or `-1`. */
/** @param {bigint} dm @param {XaiIntIntMap} cb @param {bigint} k @returns {bigint} */
function xavA64DiscMatchDr(dm, cb, k) {
  if ((dm === 0n)) {
    return -1n;
  } else {
    const r = xavA64FirstBit(dm, 0n);
    if ((cb.has(r) && al_truthy(xavA64K48P((cb.get(r) ?? null))) && ((cb.get(r) ?? null) === k))) {
      return r;
    } else {
      return xavA64DiscMatchDr((dm & al_wrap((dm - 1n))), cb, k);
    }
  }
}

/**
 * Record `(100 -> k-err, 101 -> 1<<d, 102 -> d1)` in `nc` when `imap[idx-1..idx]` is a paired same-condition `csel`
 * (`csel d1 t1 f1 cc; csel d s1 s2 cc`) choosing between two distinct 48-bit constants `(kt, kf)` in `d1` and one
 * static-tainted vs one clean arm in `d`.
 */
/** @param {readonly unknown[]} ins @param {readonly unknown[]} st @param {readonly unknown[]} ctx @param {XaiIntIntMap} nc @param {bigint} idx @returns {XaiIntIntMap} */
function xavA64CselDiscConsts(ins, st, ctx, nc, idx) {
  const imap = al_at(ctx, 3n);
  const d = xavI1(ins);
  const s1 = xavI2(ins);
  const s2 = xavI3(ins);
  const cc = xavI4(ins);
  if ((!((idx > 0n) && vecp(imap) && stringp(cc) && al_truthy(fixnump(d)) && (d >= 0n) && (d < 30n)))) {
    return nc;
  } else {
    const pv = al_at(imap, al_wrap((idx - 1n)));
    if ((!(al_eq(head(pv), sym("csel")) && al_equal(xavI4(pv), cc)))) {
      return nc;
    } else {
      const d1 = xavI1(pv);
      const t1 = xavI2(pv);
      const f1 = xavI3(pv);
      if ((!(al_truthy(fixnump(d1)) &&
        (d1 >= 0n) &&
        (d1 < 30n) &&
        (!(d1 === d)) &&
        (!(al_equal(d1, s1))) &&
        (!(al_equal(d1, s2))) &&
        al_truthy(fixnump(t1)) &&
        (t1 >= 0n) &&
        (t1 < 30n) &&
        al_truthy(fixnump(f1)) &&
        (f1 >= 0n) &&
        (f1 < 30n)))) {
        return nc;
      } else {
        const lim = ((al_wrap((idx - 16n)) > 0n) ? al_wrap((idx - 16n)) : 0n);
        const kt = xavA64SaFindK48(imap, al_wrap((idx - 2n)), lim, t1);
        const kf = xavA64SaFindK48(imap, al_wrap((idx - 2n)), lim, f1);
        const sa = ((al_at(st, 25n) & 1073741823n) | (al_at(st, 25n) >> 30n));
        const tSa = (
          al_truthy(fixnump(s1))
            ? (al_bool((s1 >= 0n)) && (al_bool((s1 < 30n)) && al_bool((!((sa & xavBit(s1)) === 0n)))))
            : null
        );
        const fSa = (
          al_truthy(fixnump(s2))
            ? (al_bool((s2 >= 0n)) && (al_bool((s2 < 30n)) && al_bool((!((sa & xavBit(s2)) === 0n)))))
            : null
        );
        if ((!(al_truthy(xavA64K48P(kt)) && al_truthy(xavA64K48P(kf)) && (!(kt === kf))))) {
          return nc;
        } else if (((!al_truthy(tSa)) && al_truthy(fSa))) {
          return mapPut(mapPut(mapPut(xavA64DelDiscConsts(nc), 100n, kf), 101n, xavBit(d)), 102n, d1);
        } else if ((al_truthy(tSa) && (!al_truthy(fSa)))) {
          return mapPut(mapPut(mapPut(xavA64DelDiscConsts(nc), 100n, kt), 101n, xavBit(d)), 102n, d1);
        } else {
          return nc;
        }
      }
    }
  }
}

/**
 * Record `(391 -> k-err, 392 -> 1<<d, 393 -> d1)` in `so0` when `imap[i-1..i]` is a paired same-condition `csel`
 * (`csel d1 t1 f1 cc; csel d s1 s2 cc`) choosing between two distinct 48-bit constants `(kt, kf)` in `d1` and one
 * static-generated (`gen` bit 10) vs one non-`gen` arm in `d`.
 */
// local
/** @param {readonly unknown[]} imap @param {bigint} s @param {bigint} i @param {bigint} d @param {unknown} cc @param {bigint} p0 @param {bigint} p1 @param {bigint} p2 @param {bigint} p3 @param {bigint} p4 @param {bigint} p5 */
function xavA64SaCselPairSo(imap, s, i, d, s1, s2, cc, p0, p1, p2, p3, p4, p5, so0) {
  if (((i <= s) || (!stringp(cc)))) {
    return so0;
  } else {
    const pv = al_at(imap, al_wrap((i - 1n)));
    if ((!(al_eq(head(pv), sym("csel")) && al_equal(xavI4(pv), cc)))) {
      return so0;
    } else {
      const d1 = xavI1(pv);
      const t1 = xavI2(pv);
      const f1 = xavI3(pv);
      if ((!(al_truthy(fixnump(d1)) &&
        (d1 >= 0n) &&
        (d1 < 30n) &&
        (!(d1 === d)) &&
        (!(al_equal(d1, s1))) &&
        (!(al_equal(d1, s2))) &&
        al_truthy(fixnump(t1)) &&
        (t1 >= 0n) &&
        (t1 < 30n) &&
        al_truthy(fixnump(f1)) &&
        (f1 >= 0n) &&
        (f1 < 30n)))) {
        return so0;
      } else {
        const lim = ((al_wrap((i - 16n)) > s) ? al_wrap((i - 16n)) : s);
        const kt = xavA64SaFindK48(imap, al_wrap((i - 2n)), lim, t1);
        const kf = xavA64SaFindK48(imap, al_wrap((i - 2n)), lim, f1);
        const g1 = (xavA64PGet(s1, p0, p1, p2, p3, p4, p5) & 1024n);
        const g2 = (xavA64PGet(s2, p0, p1, p2, p3, p4, p5) & 1024n);
        if ((!(al_truthy(xavA64K48P(kt)) && al_truthy(xavA64K48P(kf)) && (!(kt === kf))))) {
          return so0;
        } else if (((g1 === 0n) && (!(g2 === 0n)))) {
          return mapPut(mapPut(mapPut(((so0 === null) ? new Map() : so0), 391n, kf), 392n, xavBit(d)), 393n, d1);
        } else if (((!(g1 === 0n)) && (g2 === 0n))) {
          return mapPut(mapPut(mapPut(((so0 === null) ? new Map() : so0), 391n, kt), 392n, xavBit(d)), 393n, d1);
        } else {
          return so0;
        }
      }
    }
  }
}

/** Step one 2-source GPR ALU / `csel` instruction in `xav-a64-sa-blk-step`, returning `(values v spm1 tcm1 so1 xk1)`. */
// local
/** @param {readonly unknown[]} ins @param {readonly unknown[]} imap @param {bigint} s @param {bigint} i @param {bigint} d @param {bigint} p0 @param {bigint} p1 @param {bigint} p2 @param {bigint} p3 @param {bigint} p4 @param {bigint} p5 @param {bigint} spm @param {bigint} tcm @param {bigint} x0k @param {boolean} hasWr @returns {[bigint, bigint, bigint, unknown, bigint]} */
function xavA64SaStepAlu2(op, ins, imap, s, i, d, p0, p1, p2, p3, p4, p5, spm, tcm, spOff, x0k, hasWr) {
  const s1 = xavI2(ins);
  const s2 = xavI3(ins);
  const db = xavBit(d);
  const k = (db ^ 2147483647n);
  const bm = (((al_truthy(fixnump(s1)) && (s1 >= 0n) && (s1 < 31n)) ? xavBit(s1) : 0n) | ((al_truthy(fixnump(s2)) && (s2 >= 0n) && (s2 < 31n)) ? xavBit(s2) : 0n));
  const v = (xavA64PGet(s1, p0, p1, p2, p3, p4, p5) | xavA64PGet(s2, p0, p1, p2, p3, p4, p5));
  const ns0 = ((spm & (k | 35182224605184n)) | 536870912n);
  const ns1 = (((!((spm & bm) === 0n)) || al_equal(s1, 31n) || al_equal(s2, 31n)) ? (ns0 | db) : ns0);
  const ns = (
    (al_truthy(hasWr) || (d === 0n) || (d === 1n) || (d === 11n))
      ? xavA64SpmMetaStep(op, ins, imap, s, i, ns1, d)
      : ns1
  );
  const nt0 = (((tcm & 1073741823n) & k) | (268435456n | (tcm & 576460751229681664n)));
  const tcm1 = xavA64SaCselTcm(
    op,
    d,
    s1,
    s2,
    p0,
    p1,
    p2,
    p3,
    p4,
    p5,
    ((!(((tcm & 1073741823n) & bm) === 0n)) ? (nt0 | db) : nt0)
  );
  const so0 = ((spOff === null) ? null : xavA64SpoffDel(spOff, d));
  const so1 = (
    al_eq(op, sym("csel"))
      ? xavA64SaCselPairSo(imap, s, i, d, s1, s2, xavI4(ins), p0, p1, p2, p3, p4, p5, so0)
      : so0
  );
  return [v, ns, tcm1, so1, ((d === 0n) ? -281474976710657n : x0k)];
}

/** Compute `x0k` after a 1-source ALU op writing `d` from `sr` (propagating `sp-off[390]` on `mov-rr 0 1` across blocks). */
// local
/** @param {string} op @param {bigint} d @param {readonly unknown[]} imap @param {bigint} i @param {bigint} x0k @returns {bigint} */
function xavA64SaAlu1X0k(op, d, sr, imap, i, spOff, x0k) {
  if ((!(d === 0n))) {
    return x0k;
  } else if ((al_eq(op, sym("mov-rr")) && al_equal(sr, 1n) && (!(spOff === null)) && spOff.has(390n))) {
    return (spOff.get(390n) ?? null);
  } else if ((al_eq(op, sym("mov-rr")) && al_truthy(fixnump(sr)) && (sr >= 0n) && (sr < 30n))) {
    return xavA64SaFindK48(imap, al_wrap((i - 1n)), ((al_wrap((i - 12n)) > 0n) ? al_wrap((i - 12n)) : 0n), sr);
  } else {
    return -281474976710657n;
  }
}

/** Resolve `x1` error-discriminant `x0` constant at `ret`: direct `x0k`, else `sp-off[391]` when `(391, 392, 393=0)` covers `x1`. */
// local
/** @param {bigint} x0k @returns {bigint} */
function xavA64SaRetErrk(x0k, spOff) {
  if (al_truthy(xavA64K48P(x0k))) {
    return x0k;
  } else if (((!(spOff === null)) &&
    spOff.has(391n) &&
    spOff.has(392n) &&
    (al_map_get_or(spOff, 393n, 1n) === 0n) &&
    (!(((spOff.get(392n) ?? null) & 2n) === 0n)))) {
    return (spOff.get(391n) ?? null);
  } else {
    return x0k;
  }
}

/**
 * Step provenance state across block `imap[i..e)` (where `fctx` is `(vec imap l2b sums clo-gen ret-m clo-stin tc-probe clo-astin)`),
 * accumulating return, downward-store, TC-read, and `x0`-discriminant summary into 8-vec `acc`.
 */
// local
/** @param {readonly unknown[]} fctx @param {bigint} s @param {bigint} i @param {bigint} e @param {bigint} p0 @param {bigint} p1 @param {bigint} p2 @param {bigint} p3 @param {bigint} p4 @param {bigint} p5 @param {bigint} fp0 @param {bigint} fp1 @param {bigint} fph @param {bigint} spm @param {bigint} tcm @param {bigint} spUnk @param {bigint} spRel @param {bigint} x0k @param {readonly unknown[]} acc @returns {[readonly unknown[], readonly unknown[], boolean]} */
function xavA64SaBlkStep(fctx, s, i, e, p0, p1, p2, p3, p4, p5, fp0, fp1, fph, spm, tcm, tc, spSa, spUnk, spRel, spOff, x0k, acc) {
  if ((i >= e)) {
    return [[p0, p1, p2, p3, p4, p5, fp0, fp1, fph, spm, tcm, tc, spSa, spUnk, spRel, spOff, x0k], acc, null];
  } else {
    const imap = al_at(fctx, 0n);
    const ins = al_at(imap, i);
    const op = head(ins);
    const fnFl = al_at(fctx, 9n);
    const isRo = al_bool((!((fnFl & 1n) === 0n)));
    const hasWr = al_bool((!((fnFl & 2n) === 0n)));
    switch (op) {
      case sym("lbl"):
      case sym("cmp-i"):
      case sym("cmp-r"):
      case sym("tst-bm"):
      case sym("cmp-sp"):
      case sym("ccmp-i"):
      case sym("nop"):
      case sym("align32"):
      case sym("fcmp-d"):
      case sym("fcmp-s"):
      case sym("cmn-i"):
      case sym("cmn-r"):
      case sym("tst-r"):
      case sym("cmp-r-lsl"):
      {
        return xavA64SaBlkStep(fctx, s, al_wrap((i + 1n)), e, p0, p1, p2, p3, p4, p5, fp0, fp1, fph, spm, tcm, tc, spSa, spUnk, spRel, spOff, x0k, acc);
      }
      case sym("mov-rr"):
      case sym("add-i"):
      case sym("sub-i"):
      case sym("and-bm"):
      case sym("ubfm"):
      case sym("sbfm"):
      case sym("add-i12"):
      case sym("sub-i12"):
      case sym("adds-i"):
      case sym("subs-i"):
      case sym("orr-bm"):
      case sym("eor-bm"):
      case sym("neg-r"):
      case sym("mvn-r"):
      {
        const d = xavI1(ins);
        const sr = xavI2(ins);
        const [sr1, so1a] = xavA64SaStepSpAlu(op, ins, d, sr, spRel, spOff, fnFl);
        const so1r = (
          (al_eq(op, sym("mov-rr")) &&
            (!(so1a === null)) &&
            so1a.has(391n) &&
            so1a.has(392n) &&
            so1a.has(393n) &&
            al_truthy(fixnump(d)) &&
            (d >= 0n) &&
            (d < 30n) &&
            al_equal(sr, (so1a.get(393n) ?? null)) &&
            (!(d === sr)))
            ? mapPut(so1a, 393n, d)
            : so1a
        );
        const so1b = (
          (al_eq(op, sym("mov-rr")) && al_equal(d, 1n))
            ? xavA64SaAlu1Spoff(op, imap, i, d, sr, so1r)
            : so1r
        );
        const so1 = (al_truthy(isRo) ? xavA64SaStepRoUbnd(op, ins, imap, i, spOff, so1b) : so1b);
        if ((al_truthy(fixnump(d)) && (d >= 0n) && (d < 30n))) {
          const db = xavBit(d);
          const k = (db ^ 2147483647n);
          const sb = ((al_truthy(fixnump(sr)) && (sr >= 0n) && (sr < 31n)) ? xavBit(sr) : 0n);
          const v = (
            (al_eq(op, sym("and-bm")) &&
              (xavI4(ins) <= 15n) &&
              ((al_wrap((xavI4(ins) + (al_wrap((64n - xavI3(ins))) & 63n))) < 16n) || (xavI3(ins) === 61n)))
              ? 0n
              : xavA64PGet(sr, p0, p1, p2, p3, p4, p5)
          );
          const isBm = (al_eq(op, sym("and-bm")) || (al_eq(op, sym("ubfm")) || al_eq(op, sym("sbfm"))));
          const ns0 = ((spm & (k | 35182224605184n)) | 536870912n);
          const ns1 = (((!((spm & sb) === 0n)) || (al_equal(sr, 31n) && (!al_truthy(isBm)))) ? (ns0 | db) : ns0);
          const ns = (
            (al_truthy(hasWr) || (d === 0n) || (d === 1n) || (d === 11n))
              ? xavA64SpmMetaStep(op, ins, imap, s, i, ns1, d)
              : ns1
          );
          const nt = (
            ((v === 0n) &&
              (((tcm & 1073741823n) & (db | sb)) === 0n) &&
              ((d >= 29n) || (!(((tcm >> 30n) & db) === 0n))))
              ? tcm
              : xavA64SaAlu1Tcm(op, ins, d, sr, v, isBm, tcm)
          );
          const xk1 = xavA64SaAlu1X0k(op, d, sr, imap, i, spOff, x0k);
          if ((v === xavA64PGet(d, p0, p1, p2, p3, p4, p5))) {
            return xavA64SaBlkStep(fctx, s, al_wrap((i + 1n)), e, p0, p1, p2, p3, p4, p5, fp0, fp1, fph, ns, nt, tc, spSa, spUnk, sr1, so1, xk1, acc);
          } else {
            const [q0, q1, q2, q3, q4, q5] = xavA64PSet(d, v, p0, p1, p2, p3, p4, p5);
            return xavA64SaBlkStep(fctx, s, al_wrap((i + 1n)), e, q0, q1, q2, q3, q4, q5, fp0, fp1, fph, ns, nt, tc, spSa, spUnk, sr1, so1, xk1, acc);
          }
        } else {
          return xavA64SaBlkStep(fctx, s, al_wrap((i + 1n)), e, p0, p1, p2, p3, p4, p5, fp0, fp1, fph, spm, tcm, tc, spSa, spUnk, sr1, so1, x0k, acc);
        }
      }
      case sym("ldur-x"):
      case sym("ldr-x"):
      case sym("ldr-w"):
      case sym("ldur-w"):
      case sym("ldr-b"):
      case sym("ldur-b"):
      case sym("ldr-h"):
      case sym("ldur-h"):
      case sym("ldrsw-x"):
      case sym("ldursw-x"):
      {
        const d = xavI1(ins);
        if ((al_truthy(fixnump(d)) && (d >= 0n) && (d < 30n))) {
          const k = (xavBit(d) ^ 2147483647n);
          const w = ((al_eq(op, sym("ldur-x")) || al_eq(op, sym("ldr-x"))) ? 8n : xavA64LoadWidth(op));
          const off = ((al_eq(op, sym("ldur-x")) || al_eq(op, sym("ldr-x"))) ? xavI3(ins) : xavA64LoadOff(ins));
          const ns0 = ((spm & (k | 35182224605184n)) | 536870912n);
          const spm1a = (
            (al_truthy(hasWr) || (d === 0n) || (d === 1n) || (d === 11n))
              ? xavA64SpmMetaStep(op, ins, imap, s, i, ns0, d)
              : ns0
          );
          const tcm1a = (((tcm & 1073741823n) & k) | (268435456n | (tcm & 576460751229681664n)));
          const xk1 = ((d === 0n) ? -281474976710657n : x0k);
          const [so1a, spm1, tcm1] = xavA64SaLdSpoff(op, ins, d, off, spOff, spm1a, tcm1a, hasWr);
          const so1 = (al_truthy(isRo) ? xavA64SaStepRoUbnd(op, ins, imap, i, spOff, so1a) : so1a);
          const [v0, tr] = xavA64SaLoadw(xavI2(ins), off, w, p0, p1, p2, p3, p4, p5, spm, tcm, tc, spSa, spUnk, spRel, spOff, al_at(fctx, 6n));
          const v = (
            al_truthy(xavA64SaStrLenLdP(op, off, xavI2(ins), al_at(fctx, 8n), spm, tcm, spOff, imap, i))
              ? 0n
              : v0
          );
          const acc1 = ((tr === 0n) ? acc : mapPut(acc, 7n, xavA64SaTrOr(al_at(acc, 7n), tr)));
          if ((v === xavA64PGet(d, p0, p1, p2, p3, p4, p5))) {
            return xavA64SaBlkStep(fctx, s, al_wrap((i + 1n)), e, p0, p1, p2, p3, p4, p5, fp0, fp1, fph, spm1, tcm1, tc, spSa, spUnk, spRel, so1, xk1, acc1);
          } else {
            const [q0, q1, q2, q3, q4, q5] = xavA64PSet(d, v, p0, p1, p2, p3, p4, p5);
            return xavA64SaBlkStep(fctx, s, al_wrap((i + 1n)), e, q0, q1, q2, q3, q4, q5, fp0, fp1, fph, spm1, tcm1, tc, spSa, spUnk, spRel, so1, xk1, acc1);
          }
        } else {
          return xavA64SaBlkStep(fctx, s, al_wrap((i + 1n)), e, p0, p1, p2, p3, p4, p5, fp0, fp1, fph, spm, tcm, tc, spSa, spUnk, spRel, spOff, x0k, acc);
        }
      }
      case sym("stur-x"):
      case sym("str-x"):
      case sym("stp-off"):
      case sym("str-d"):
      case sym("stur-d"):
      case sym("stp-d-off"):
      case sym("str-w"):
      case sym("stur-w"):
      case sym("str-b"):
      case sym("stur-b"):
      case sym("str-h"):
      case sym("stur-h"):
      case sym("str-s"):
      case sym("stur-s"):
      case sym("str-q"):
      case sym("stur-q"):
      case sym("stp-q-off"):
      case sym("str-rx"):
      case sym("str-rb"):
      case sym("str-rw"):
      case sym("str-rd"):
      case sym("str-rh"):
      {
        const [sp1, su1, tc1, st1] = xavA64SaStepStore(ins, imap, i, p0, p1, p2, p3, p4, p5, fp0, fp1, fph, spm, tcm, tc, spSa, spUnk, spRel, spOff);
        const stM = ((st1 & 1023n) | (((st1 & 2048n) === 0n) ? 0n : 512n));
        const acc0 = ((stM === 0n) ? acc : mapPut(acc, 5n, (al_at(acc, 5n) | stM)));
        const acc1 = (((st1 & 2048n) === 0n) ? acc0 : mapPut(acc0, 7n, (al_at(acc0, 7n) | 4294967296n)));
        const so1 = xavA64SaSpoffStore(op, ins, spRel, spOff, spm, tcm, p0, p1, p2, p3, p4, p5);
        return xavA64SaBlkStep(fctx, s, al_wrap((i + 1n)), e, p0, p1, p2, p3, p4, p5, fp0, fp1, fph, spm, tcm, tc1, sp1, su1, spRel, so1, x0k, acc1);
      }
      case sym("bcond"):
      case sym("b"):
      case sym("cbz"):
      case sym("cbnz"):
      case sym("tbz"):
      case sym("tbnz"):
      case sym("br"):
      {
        return xavA64SaStepBranch(fctx, op, ins, s, i, p0, p1, p2, p3, p4, p5, fp0, fp1, fph, spm, tcm, tc, spSa, spUnk, spRel, spOff, x0k, acc);
      }
      case sym("movz"):
      case sym("movn"):
      case sym("cset"):
      {
        const d = xavI1(ins);
        if ((al_truthy(fixnump(d)) && (d >= 0n) && (d < 30n))) {
          const k = (xavBit(d) ^ 2147483647n);
          const so0 = ((spOff === null) ? null : xavA64SpoffDel(spOff, d));
          const so1a = (
            ((d === 1n) && al_eq(op, sym("movz")) && (xavI3(ins) <= 2n) && (xavI2(ins) >= 256n))
              ? mapPut(((so0 === null) ? new Map() : so0), 390n, al_wrap((xavI2(ins) << (al_wrap((xavI3(ins) * 16n)) & 63n))))
              : so0
          );
          const so1 = (al_truthy(isRo) ? xavA64SaStepRoUbnd(op, ins, imap, i, spOff, so1a) : so1a);
          const ns0 = ((spm & (k | 35182224605184n)) | 536870912n);
          const spm1 = (
            (al_truthy(hasWr) || (d === 0n) || (d === 1n) || (d === 11n))
              ? xavA64SpmMetaStep(op, ins, imap, s, i, ns0, d)
              : ns0
          );
          const tcm1 = (
            ((((tcm & 1073741823n) & xavBit(d)) === 0n) &&
              ((d >= 29n) || (!(((tcm >> 30n) & xavBit(d)) === 0n))))
              ? tcm
              : xavA64TcmSetNt5((((tcm & 1073741823n) & k) | (268435456n | (tcm & 576460751229681664n))), d, true)
          );
          const xk1 = ((d === 0n) ? xavA64SaStepX0k(op, ins, x0k) : x0k);
          if ((xavA64PGet(d, p0, p1, p2, p3, p4, p5) === 0n)) {
            return xavA64SaBlkStep(fctx, s, al_wrap((i + 1n)), e, p0, p1, p2, p3, p4, p5, fp0, fp1, fph, spm1, tcm1, tc, spSa, spUnk, spRel, so1, xk1, acc);
          } else {
            const [q0, q1, q2, q3, q4, q5] = xavA64PSet(d, 0n, p0, p1, p2, p3, p4, p5);
            return xavA64SaBlkStep(fctx, s, al_wrap((i + 1n)), e, q0, q1, q2, q3, q4, q5, fp0, fp1, fph, spm1, tcm1, tc, spSa, spUnk, spRel, so1, xk1, acc);
          }
        } else {
          return xavA64SaBlkStep(fctx, s, al_wrap((i + 1n)), e, p0, p1, p2, p3, p4, p5, fp0, fp1, fph, spm, tcm, tc, spSa, spUnk, spRel, spOff, x0k, acc);
        }
      }
      case sym("bl"):
      case sym("blr"):
      {
        if ((al_eq(op, sym("bl")) && stringp(xavI1(ins)) && al_truthy(xavA64TrapLblP(xavI1(ins))))) {
          return [[p0, p1, p2, p3, p4, p5, fp0, fp1, fph, spm, tcm, tc, spSa, spUnk, spRel, spOff, x0k], acc, true];
        } else {
          const [cv, acc1] = xavA64SaStepCall(fctx, op, ins, s, i, p0, p1, fp0, fp1, fph, spm, tcm, tc, spSa, spUnk, spOff, acc);
          return xavA64SaBlkStep(fctx, s, al_wrap((i + 1n)), e, al_at(cv, 0n), al_at(cv, 1n), 0n, (p3 & 1152640029630136320n), p4, p5, al_at(cv, 2n), al_at(cv, 3n), al_at(cv, 4n), al_at(cv, 5n), al_at(cv, 6n), al_at(cv, 7n), spSa, spUnk, spRel, al_at(cv, 8n), -281474976710657n, acc1);
        }
      }
      case sym("ldp-off"):
      case sym("ldp-post"):
      {
        const r1 = xavI1(ins);
        const r2 = xavI2(ins);
        const b = xavI3(ins);
        const off = (al_eq(op, sym("ldp-off")) ? al_wrap((8n * xavI4(ins))) : 0n);
        const k = ((xavA64RegBit(r1, null) | xavA64RegBit(r2, null)) ^ 2147483647n);
        const sr1 = (
          (al_eq(op, sym("ldp-post")) && al_equal(b, 31n) && (spRel <= 0n))
            ? al_wrap((spRel + al_wrap((8n * xavI4(ins)))))
            : spRel
        );
        const so1 = xavA64SaLdpSpoff(
          op,
          ins,
          ((spOff === null) ? null : xavA64SpoffDel(xavA64SpoffDel(spOff, r1), r2)),
          spOff
        );
        const tcm1 = xavA64SaLdpTcm(
          op,
          r1,
          r2,
          b,
          off,
          spOff,
          (((tcm & 1073741823n) & k) | (268435456n | (tcm & 576460751229681664n)))
        );
        const ns0 = ((spm & (k | 35182224605184n)) | 536870912n);
        const spm1 = (
          (al_truthy(hasWr) ||
            al_equal(r1, 0n) ||
            al_equal(r2, 0n) ||
            al_equal(r1, 1n) ||
            al_equal(r2, 1n) ||
            al_equal(r1, 11n) ||
            al_equal(r2, 11n))
            ? xavA64SpmMetaStep(op, ins, imap, s, i, xavA64SpmMetaStep(op, ins, imap, s, i, ns0, r1), r2)
            : ns0
        );
        const xk1 = ((al_equal(r1, 0n) || al_equal(r2, 0n)) ? -281474976710657n : x0k);
        const [v1, tr1] = xavA64SaLoadw(b, off, 8n, p0, p1, p2, p3, p4, p5, spm, tcm, tc, spSa, spUnk, spRel, spOff, al_at(fctx, 6n));
        const [v2, tr2] = xavA64SaLoadw(b, al_wrap((off + 8n)), 8n, p0, p1, p2, p3, p4, p5, spm, tcm, tc, spSa, spUnk, spRel, spOff, al_at(fctx, 6n));
        const acc1 = (
          ((tr1 | tr2) === 0n)
            ? acc
            : mapPut(acc, 7n, xavA64SaTrOr(al_at(acc, 7n), xavA64SaTrOr(tr1, tr2)))
        );
        const [a0, a1, a2, a3, a4, a5] = xavA64PSet(r1, v1, p0, p1, p2, p3, p4, p5);
        const [q0, q1, q2, q3, q4, q5] = xavA64PSet(r2, v2, a0, a1, a2, a3, a4, a5);
        return xavA64SaBlkStep(fctx, s, al_wrap((i + 1n)), e, q0, q1, q2, q3, q4, q5, fp0, fp1, fph, spm1, tcm1, tc, spSa, spUnk, sr1, so1, xk1, acc1);
      }
      case sym("add-r"):
      case sym("sub-r"):
      case sym("adds-r"):
      case sym("subs-r"):
      case sym("orr-r"):
      case sym("eor-r"):
      case sym("and-r"):
      case sym("bic-r"):
      case sym("mul"):
      case sym("sdiv"):
      case sym("udiv"):
      case sym("lsl-r"):
      case sym("lsr-r"):
      case sym("asr-r"):
      case sym("add-r-lsl"):
      case sym("add-r-lsr"):
      case sym("add-r-asr"):
      case sym("sub-r-lsl"):
      case sym("orr-r-lsl"):
      case sym("add-ext"):
      case sym("sub-ext"):
      case sym("csel"):
      {
        const d = xavI1(ins);
        if ((al_truthy(fixnump(d)) && (d >= 0n) && (d < 30n))) {
          const [v, ns, tcm1, so1, xk1] = xavA64SaStepAlu2(op, ins, imap, s, i, d, p0, p1, p2, p3, p4, p5, spm, tcm, spOff, x0k, hasWr);
          if ((v === xavA64PGet(d, p0, p1, p2, p3, p4, p5))) {
            return xavA64SaBlkStep(fctx, s, al_wrap((i + 1n)), e, p0, p1, p2, p3, p4, p5, fp0, fp1, fph, ns, tcm1, tc, spSa, spUnk, spRel, so1, xk1, acc);
          } else {
            const [q0, q1, q2, q3, q4, q5] = xavA64PSet(d, v, p0, p1, p2, p3, p4, p5);
            return xavA64SaBlkStep(fctx, s, al_wrap((i + 1n)), e, q0, q1, q2, q3, q4, q5, fp0, fp1, fph, ns, tcm1, tc, spSa, spUnk, spRel, so1, xk1, acc);
          }
        } else {
          return xavA64SaBlkStep(fctx, s, al_wrap((i + 1n)), e, p0, p1, p2, p3, p4, p5, fp0, fp1, fph, spm, tcm, tc, spSa, spUnk, spRel, spOff, x0k, acc);
        }
      }
      case sym("ret"):
      {
        return [[p0, p1, p2, p3, p4, p5, fp0, fp1, fph, spm, tcm, tc, spSa, spUnk, spRel, spOff, x0k], xavA64SaAccRet(
          p0,
          p1,
          fp0,
          fp1,
          fph,
          tc,
          xavA64SaRetErrk(x0k, spOff),
          ((!((spm & 8796093022208n) === 0n)) ? true : xavA64TcmNt5P(tcm, 0n)),
          ((!((spm & 17592186044416n) === 0n)) ? true : xavA64TcmNt5P(tcm, 1n)),
          al_at(fctx, 4n),
          acc
        ), true];
      }
      case sym("brk"):
      {
        return [[p0, p1, p2, p3, p4, p5, fp0, fp1, fph, spm, tcm, tc, spSa, spUnk, spRel, spOff, x0k], acc, true];
      }
      case sym("adr-lbl"):
      case sym("adr-lbl-add"):
      {
        const d = xavI1(ins);
        const [spm1, so1, tcm1] = xavA64SaStepAdr(op, ins, imap, s, i, spm, spOff, tcm, al_at(fctx, 8n), fnFl);
        const [q0, q1, q2, q3, q4, q5] = xavA64PSet(d, 1024n, p0, p1, p2, p3, p4, p5);
        return xavA64SaBlkStep(fctx, s, al_wrap((i + 1n)), e, q0, q1, q2, q3, q4, q5, fp0, fp1, fph, spm1, tcm1, tc, spSa, spUnk, spRel, so1, (al_equal(d, 0n) ? -281474976710657n : x0k), acc);
      }
      case sym("movk"):
      {
        const d = xavI1(ins);
        return xavA64SaBlkStep(fctx, s, al_wrap((i + 1n)), e, p0, p1, p2, p3, p4, p5, fp0, fp1, fph, (
          (al_truthy(fixnump(d)) && (al_truthy(hasWr) || (d === 0n) || (d === 1n) || (d === 11n)))
            ? xavA64SpmMetaStep(op, ins, imap, s, i, spm, d)
            : spm
        ), ((al_truthy(fixnump(d)) && al_equal(xavI3(ins), 0n)) ? xavA64TcmSetNt5(tcm, d, null) : tcm), tc, spSa, spUnk, spRel, xavA64SaMovkSpoff(ins, d, spOff), xavA64SaStepX0k(op, ins, x0k), acc);
      }
      default:
      {
        const [nv, st1, tr1] = xavA64SaStepGeneric(ins, p0, p1, p2, p3, p4, p5, fp0, fp1, fph, spm, tcm, tc, spSa, spUnk, spRel, spOff, al_at(fctx, 6n), xavA64SaStrPayLdP(op, ins, imap, i, spOff, al_at(fctx, 8n)));
        const stM = ((st1 & 1023n) | (((st1 & 2048n) === 0n) ? 0n : 512n));
        const trM = (((st1 & 2048n) === 0n) ? tr1 : (tr1 | 4294967296n));
        const acc0 = ((stM === 0n) ? acc : mapPut(acc, 5n, (al_at(acc, 5n) | stM)));
        const acc1 = ((trM === 0n) ? acc0 : mapPut(acc0, 7n, xavA64SaTrOr(al_at(acc0, 7n), trM)));
        const so1 = (al_truthy(isRo) ? xavA64SaStepRoUbnd(op, ins, imap, i, spOff, al_at(nv, 15n)) : al_at(nv, 15n));
        const xk1 = (((xavA64GprWriteMask(ins) & 1n) === 0n) ? x0k : -281474976710657n);
        return xavA64SaBlkStep(fctx, s, al_wrap((i + 1n)), e, al_at(nv, 0n), al_at(nv, 1n), al_at(nv, 2n), al_at(nv, 3n), al_at(nv, 4n), al_at(nv, 5n), al_at(nv, 6n), al_at(nv, 7n), al_at(nv, 8n), al_at(nv, 9n), al_at(nv, 10n), al_at(nv, 11n), al_at(nv, 12n), al_at(nv, 13n), al_at(nv, 14n), so1, xk1, acc1);
      }
    }
  }
}

/** Join successor states `sv` into `in-m`, inserting changed blocks into ascending ready list `inq`. */
// local
/** @param {readonly unknown[]} succs @param {readonly unknown[]} sv @param {ReadonlyMap<unknown, unknown>} inM @param {readonly unknown[]} inq @returns {[ReadonlyMap<unknown, unknown>, readonly unknown[]]} */
function xavA64SaPushQ(succs, sv, inM, inq) {
  if ((succs === null)) {
    return [inM, inq];
  } else {
    const sb = head(succs);
    if ((!inM.has(sb))) {
      return xavA64SaPushQ(tail(succs), sv, mapPut(inM, sb, sv), xavA64SaInsBlk(sb, inq));
    } else {
      const ov = (inM.get(sb) ?? null);
      if (al_eq(ov, sv)) {
        return xavA64SaPushQ(tail(succs), sv, inM, inq);
      } else {
        const n0 = (al_at(ov, 0n) | al_at(sv, 0n));
        const n1 = (al_at(ov, 1n) | al_at(sv, 1n));
        const n2 = (al_at(ov, 2n) | al_at(sv, 2n));
        const n3 = (al_at(ov, 3n) | al_at(sv, 3n));
        const n4 = (al_at(ov, 4n) | al_at(sv, 4n));
        const n5 = (al_at(ov, 5n) | al_at(sv, 5n));
        const nf0 = (al_at(ov, 6n) | al_at(sv, 6n));
        const nf1 = (al_at(ov, 7n) | al_at(sv, 7n));
        const nfh = (al_at(ov, 8n) | al_at(sv, 8n));
        const nsp0 = ((al_at(ov, 9n) & 2147483647n) | (al_at(sv, 9n) & 2147483647n));
        const z0A = al_bool((!((al_at(ov, 9n) & 2147483648n) === 0n)));
        const z0B = al_bool((!((al_at(sv, 9n) & 2147483648n) === 0n)));
        const nz0 = ((al_truthy(z0A) && al_truthy(z0B)) ? 1n : 0n);
        const wr1 = ((al_at(ov, 9n) >> 32n) & 31n);
        const wr2 = ((al_at(sv, 9n) >> 32n) & 31n);
        const nwr = ((wr1 === wr2) ? wr1 : (al_truthy(z0A) ? wr2 : (al_truthy(z0B) ? wr1 : 31n)));
        const nz11 = (
          ((!((al_at(ov, 9n) & 137438953472n) === 0n)) && (!((al_at(sv, 9n) & 137438953472n) === 0n)))
            ? 1n
            : 0n
        );
        const okw1 = ((al_at(ov, 9n) >> 38n) & 31n);
        const okw2 = ((al_at(sv, 9n) >> 38n) & 31n);
        const nsp = (xavA64SpmPack(nsp0, nz0, nwr, nz11, ((okw1 === okw2) ? okw1 : 31n)) | ((al_at(ov, 9n) & al_at(sv, 9n)) & 26388279066624n));
        const ntc0 = xavA64TcmJoin(ov, sv);
        const ntc = xavA64SaTcJoin(al_at(ov, 11n), al_at(sv, 11n));
        const nsps = xavA64SaStkJoin(al_at(ov, 12n), al_at(sv, 12n));
        const nsu = (al_at(ov, 13n) | al_at(sv, 13n));
        const nsr = ((al_at(ov, 14n) === al_at(sv, 14n)) ? al_at(ov, 14n) : 1n);
        const nso = (
          ((al_at(ov, 15n) === null) &&
            (al_at(sv, 15n) === null) &&
            (al_at(ov, 16n) === -281474976710657n) &&
            (al_at(sv, 16n) === -281474976710657n))
            ? null
            : xavA64SaMergeX1d(
              xavA64SpoffJoin(al_at(ov, 15n), al_at(sv, 15n)),
              al_at(ov, 15n),
              al_at(sv, 15n),
              ov,
              sv
            )
        );
        const nxk = ((al_at(ov, 16n) === al_at(sv, 16n)) ? al_at(ov, 16n) : -281474976710657n);
        if (((n0 === al_at(ov, 0n)) &&
          (n1 === al_at(ov, 1n)) &&
          (n2 === al_at(ov, 2n)) &&
          (n3 === al_at(ov, 3n)) &&
          (n4 === al_at(ov, 4n)) &&
          (n5 === al_at(ov, 5n)) &&
          (nf0 === al_at(ov, 6n)) &&
          (nf1 === al_at(ov, 7n)) &&
          (nfh === al_at(ov, 8n)) &&
          (nsp === al_at(ov, 9n)) &&
          (ntc0 === al_at(ov, 10n)) &&
          (nsu === al_at(ov, 13n)) &&
          (nsr === al_at(ov, 14n)) &&
          (nxk === al_at(ov, 16n)) &&
          al_truthy(xavA64SaTcEqP(ntc, al_at(ov, 11n))) &&
          al_truthy(xavA64SaStkEqP(nsps, al_at(ov, 12n))) &&
          al_truthy(xavA64SaStkEqP(nso, al_at(ov, 15n))))) {
          return xavA64SaPushQ(tail(succs), sv, inM, inq);
        } else {
          return xavA64SaPushQ(tail(succs), sv, mapPut(inM, sb, [n0, n1, n2, n3, n4, n5, nf0, nf1, nfh, nsp, ntc0, ntc, nsps, nsu, nsr, nso, nxk]), xavA64SaInsBlk(sb, inq));
        }
      }
    }
  }
}

/** Clear provenance of register `r` (and optional frame slot `off` when `< 0`; record `okw = r` in `sv[9]` when `rec-ok`). */
// local
/** @param {readonly unknown[]} sv @param {bigint} r @param {bigint} off @param {boolean} recOk @returns {readonly unknown[]} */
function xavA64SaStClearReg(sv, r, off, recOk) {
  const [q0, q1, q2, q3, q4, q5] = xavA64PSet(
  r,
  0n,
  al_at(sv, 0n),
  al_at(sv, 1n),
  al_at(sv, 2n),
  al_at(sv, 3n),
  al_at(sv, 4n),
  al_at(sv, 5n)
);
  const s9 = al_at(sv, 9n);
  const s9b = (
    al_truthy(recOk)
      ? (xavA64SpmPack(s9, (((s9 & 2147483648n) === 0n) ? 0n : 1n), ((s9 >> 32n) & 31n), (((s9 & 137438953472n) === 0n) ? 0n : 1n), r) | (s9 & 8796093022208n))
      : s9
  );
  return [
    q0,
    q1,
    q2,
    q3,
    q4,
    q5,
    al_at(sv, 6n),
    al_at(sv, 7n),
    al_at(sv, 8n),
    s9b,
    al_at(sv, 10n),
    al_at(sv, 11n),
    ((off < 0n) ? xavA64SaStkPut(al_at(sv, 12n), off, 0n) : al_at(sv, 12n)),
    al_at(sv, 13n),
    al_at(sv, 14n),
    al_at(sv, 15n),
    al_at(sv, 16n)
  ];
}

/**
 * On the fallthrough edge of a block `[s, e)` ending in `cbz 0 _` when `wr-reg` in `sv[9]` or `sp-off[200]` proves
 * a register or spilled `x29` slot passed `rt_w1d_vec_writable`, clear its provenance.
 */
// local
/** @param {readonly unknown[]} imap @param {bigint} s @param {bigint} e @param {readonly unknown[]} stOut @returns {readonly unknown[]} */
function xavA64SaFtRefine(imap, s, e, stOut) {
  const ins = al_at(imap, al_wrap((e - 1n)));
  const wr = ((al_at(stOut, 9n) >> 32n) & 31n);
  const so = al_at(stOut, 15n);
  const wsl = (((!(so === null)) && so.has(200n)) ? (so.get(200n) ?? null) : 0n);
  if ((al_eq(head(ins), sym("cbz")) && al_equal(xavI1(ins), 0n) && (wr < 29n))) {
    return xavA64SaStClearReg(stOut, wr, 0n, true);
  } else if ((al_eq(head(ins), sym("cbz")) && al_equal(xavI1(ins), 0n) && (wsl < 0n))) {
    return xavA64SaStClearReg(stOut, 31n, wsl, null);
  } else {
    return stOut;
  }
}

/**
 * Clear generated static-label bit 10 (`1024`) on every register in `rm` (preserving parameter/FP/TC dependency bits
 * 0..9) on summary state vector `sv`.
 */
// local
/** @param {bigint} rm @param {bigint} p0 @param {bigint} p1 @param {bigint} p2 @param {bigint} p3 @param {bigint} p4 @param {bigint} p5 @returns {[bigint, bigint, bigint, bigint, bigint, bigint]} */
function xavA64PClrGenMask(rm, p0, p1, p2, p3, p4, p5) {
  if ((rm === 0n)) {
    return [p0, p1, p2, p3, p4, p5];
  } else {
    const r = xavA64FirstBit(rm, 0n);
    const v = (xavA64PGet(r, p0, p1, p2, p3, p4, p5) & 1023n);
    const [q0, q1, q2, q3, q4, q5] = xavA64PSet(r, v, p0, p1, p2, p3, p4, p5);
    return xavA64PClrGenMask((rm & al_wrap((rm - 1n))), q0, q1, q2, q3, q4, q5);
  }
}

/** Clear bit 10 (`gen`) for every register in 30-bit mask `rm` and optional spilled `x29` slot `soff < 0` on `sv`. */
// local
/** @param {readonly unknown[]} sv @param {bigint} rm @param {bigint} soff @returns {readonly unknown[]} */
function xavA64SaStClearMask(sv, rm, soff) {
  const m = (rm & 1073741823n);
  const sp0 = al_at(sv, 12n);
  const sp1 = (
    ((soff < 0n) && (!(sp0 === null)) && sp0.has(soff))
      ? mapPut(sp0, soff, ((sp0.get(soff) ?? null) & 1023n))
      : sp0
  );
  if (((m === 0n) && al_eq(sp1, sp0))) {
    return sv;
  } else {
    const [q0, q1, q2, q3, q4, q5] = xavA64PClrGenMask(m, al_at(sv, 0n), al_at(sv, 1n), al_at(sv, 2n), al_at(sv, 3n), al_at(sv, 4n), al_at(sv, 5n));
    return [
      q0,
      q1,
      q2,
      q3,
      q4,
      q5,
      al_at(sv, 6n),
      al_at(sv, 7n),
      al_at(sv, 8n),
      al_at(sv, 9n),
      al_at(sv, 10n),
      al_at(sv, 11n),
      sp1,
      al_at(sv, 13n),
      al_at(sv, 14n),
      al_at(sv, 15n),
      al_at(sv, 16n)
    ];
  }
}

/**
 * Summary-pass analog of `xav-a64-sa-disc-clear`: returns the register mask to clear on the `x0 == k-test` edge of
 * `(cmp-r 0 rc) (bcond "eq"/"ne" _)` when the preceding `(bl tgt)` returns tainted `x1` only at `x0 == k-err != k-test`.
 */
// local
/** @param {readonly unknown[]} imap @param {bigint} s @param {bigint} i0 @param {ReadonlyMap<unknown, unknown>} sums @returns {bigint} */
function xavA64SaDiscClearSum(imap, s, i0, sums) {
  if ((i0 < al_wrap((s + 2n)))) {
    return 0n;
  } else {
    const ins1 = al_at(imap, al_wrap((i0 - 1n)));
    if ((!(al_eq(head(ins1), sym("cmp-r"))))) {
      return 0n;
    } else {
      const a = xavI1(ins1);
      const b = xavI2(ins1);
      const rc = (al_equal(a, 0n) ? b : (al_equal(b, 0n) ? a : -1n));
      const kTest = ((rc >= 0n) ? xavA64SaImmBefore(imap, s, al_wrap((i0 - 1n)), rc) : -281474976710657n);
      if ((!al_truthy(xavA64K48P(kTest)))) {
        return 0n;
      } else {
        const lim = ((al_wrap((i0 - 18n)) > s) ? al_wrap((i0 - 18n)) : s);
        const bi = xavA64SaDiscFindBl(imap, al_wrap((i0 - 2n)), lim);
        if ((bi < 0n)) {
          return 0n;
        } else {
          const tgt = xavI1(al_at(imap, bi));
          const sv = (stringp(tgt) ? al_map_get_or(sums, tgt, null) : null);
          if ((vecp(sv) &&
            (al_len(sv) >= 7n) &&
            al_truthy(xavA64K48P(al_at(sv, 6n))) &&
            (!(al_at(sv, 6n) === kTest)))) {
            const [rm, _so] = xavA64SaDiscFwd(imap, al_wrap((bi + 1n)), al_wrap((i0 - 1n)), 2n, 0n, 0n);
            return rm;
          } else {
            return 0n;
          }
        }
      }
    }
  }
}

/**
 * Record `(tr & 7) != 1 && != 5` in `tcm[30..58]` on `sv` when `(and-bm t tr 0 2) (cmp-i t tk) (bcond "eq"/"ne" _)` proves
 * `(tr & 7) == tk != 1 && != 5` on this edge.
 */
// local
/** @param {readonly unknown[]} sv @param {readonly unknown[]} imap @param {bigint} s @param {bigint} i0 @param {boolean} eqEdge @returns {readonly unknown[]} */
function xavA64SaMarkNt5(sv, imap, s, i0, eqEdge) {
  if ((!al_truthy(eqEdge))) {
    return sv;
  } else {
    const [tr, tk] = xavA64TagTestInfo(imap, s, i0);
    if (((tr >= 0n) && (tr < 29n) && (tk >= 0n) && (!((tk & 7n) === 5n)) && (!((tk & 7n) === 1n)))) {
      const nt = xavA64TcmSetNt5(al_at(sv, 10n), tr, true);
      if ((nt === al_at(sv, 10n))) {
        return sv;
      } else {
        return mapPut(sv, 10n, nt);
      }
    } else {
      return sv;
    }
  }
}

/**
 * Return 1 if the edge `eq-edge` of `(bcond "eq"/"ne" _)` at `imap[i0]` proves `(x0 & 7) != 1` and `!= 5` via `(cmp-i 0 k)`
 * or `(and-bm t 0 0 2) (cmp-i t k)`, else 0.
 */
// local
/** @param {readonly unknown[]} imap @param {bigint} s @param {bigint} i0 @param {boolean} eqEdge @returns {boolean} */
function xavA64SaEdgeNt5P(imap, s, i0, eqEdge) {
  return (
    al_truthy(eqEdge)
      ? (
        (i0 >= al_wrap((s + 1n)))
          ? (() => {
            const p1 = al_at(imap, al_wrap((i0 - 1n)));
            return al_or(
              (
                al_eq(head(p1), sym("cmp-i"))
                  ? (
                    al_equal(xavI1(p1), 0n)
                      ? (
                        al_truthy(fixnump(xavI2(p1)))
                          ? (al_bool((!((xavI2(p1) & 7n) === 5n))) && al_bool((!((xavI2(p1) & 7n) === 1n))))
                          : null
                      )
                      : null
                  )
                  : null
              ),
              () => (() => {
                const [tr, tk] = xavA64TagTestInfo(imap, s, i0);
                return (
                  al_bool((tr === 0n)) &&
                  (al_bool((tk >= 0n)) && (al_bool((!((tk & 7n) === 5n))) && al_bool((!((tk & 7n) === 1n)))))
                );
              })()
            );
          })()
          : null
      )
      : null
  );
}

/** Full fail-closed 8-element top summary for GPR return mask `rm` (taints every return lane, FP, TC, may-t5, sinks & TC reads). */
// local
/** @param {bigint} rm @returns {readonly unknown[]} */
function xavA64SaTopSum(rm) {
  return [
    (rm | (al_wrap((4294902015n << 8n)) | (1099511627776n | 6597069766656n))),
    1099511627775n,
    1099511627775n,
    1099511627775n,
    1099511627775n,
    (1048575n | (al_wrap((1023n << 20n)) | al_wrap((65535n << 30n)))),
    -281474976710657n,
    8589934591n
  ];
}

/**
 * Min-block-id worklist solver for `xav-a64-sa-eval-fn`: visits sequential diamond CFGs in 1 pass (never O(D^2) waves)
 * and cold-path loops without sweep exhaustion, failing closed to full return + store-sink summary on fuel exhaustion.
 */
// local
/** @param {readonly unknown[]} inq @param {ReadonlyMap<unknown, unknown>} inM @param {readonly unknown[]} cfg @param {readonly unknown[]} fctx @param {readonly unknown[]} acc @param {bigint} fuel @returns {readonly unknown[]} */
function xavA64SaSolve(inq, inM, cfg, fctx, acc, fuel) {
  if ((inq === null)) {
    return acc;
  } else if ((fuel <= 0n)) {
    return xavA64SaTopSum(al_at(fctx, 4n));
  } else {
    const b = head(inq);
    const inq1 = tail(inq);
    const imap = nth(0n, cfg);
    const bmap = nth(1n, cfg);
    const br = al_at(bmap, b);
    const sv = (inM.get(b) ?? null);
    const [stOut, acc1, dead] = xavA64SaBlkStep(fctx, head(br), head(br), tail(br), al_at(sv, 0n), al_at(sv, 1n), al_at(sv, 2n), al_at(sv, 3n), al_at(sv, 4n), al_at(sv, 5n), al_at(sv, 6n), al_at(sv, 7n), al_at(sv, 8n), al_at(sv, 9n), al_at(sv, 10n), al_at(sv, 11n), al_at(sv, 12n), al_at(sv, 13n), al_at(sv, 14n), al_at(sv, 15n), al_at(sv, 16n), acc);
    if (al_truthy(dead)) {
      return xavA64SaSolve(inq1, inM, cfg, fctx, acc1, al_wrap((fuel - 1n)));
    } else {
      const lastIns = al_at(imap, al_wrap((tail(br) - 1n)));
      const lop = head(lastIns);
      const isBc = al_eq(lop, sym("bcond"));
      const ft = al_wrap((b + 1n));
      if ((!(al_truthy(isBc) || al_eq(lop, sym("cbz")) || al_eq(lop, sym("cbnz"))))) {
        const [m1, inq2] = xavA64SaPushQ(xavA64X9Succs(imap, bmap, b, nth(2n, cfg), nth(3n, cfg), nth(4n, cfg), nth(5n, cfg)), stOut, inM, inq1);
        return xavA64SaSolve(inq2, m1, cfg, fctx, acc1, al_wrap((fuel - 1n)));
      } else {
        const z0Dead = (
          al_eq(lop, sym("cbnz")) &&
          (al_equal(xavI1(lastIns), 0n) && al_bool((!((al_at(stOut, 9n) & 2147483648n) === 0n))))
        );
        const succs = (
          (al_truthy(z0Dead) && (ft < nth(2n, cfg)))
            ? [ft]
            : xavA64X9Succs(imap, bmap, b, nth(2n, cfg), nth(3n, cfg), nth(4n, cfg), nth(5n, cfg))
        );
        const bcc = (al_truthy(isBc) ? xavI1(lastIns) : "");
        const isEqNe = (al_truthy(isBc) ? (al_equal(bcc, "eq") || al_equal(bcc, "ne")) : null);
        const hasGen = al_bool((!(((al_at(stOut, 0n) | (al_at(stOut, 1n) | (al_at(stOut, 2n) | (al_at(stOut, 3n) | (al_at(stOut, 4n) | al_at(stOut, 5n)))))) & 1126174883218432n) === 0n)));
        const dm0a = (
          (al_truthy(isEqNe) && (!((al_at(stOut, 0n) & 4194304n) === 0n)))
            ? xavA64SaDiscClearSum(imap, head(br), al_wrap((tail(br) - 1n)), al_at(fctx, 2n))
            : 0n
        );
        const soOut = al_at(stOut, 15n);
        const dm0 = (
          (al_truthy(isEqNe) &&
            al_truthy(hasGen) &&
            (!(soOut === null)) &&
            soOut.has(391n) &&
            soOut.has(392n) &&
            (al_wrap((tail(br) - 1n)) >= al_wrap((head(br) + 2n))))
            ? (() => {
              const p1 = al_at(imap, al_wrap((tail(br) - 2n)));
              const dr = al_map_get_or(soOut, 393n, 1n);
              if ((al_eq(head(p1), sym("cmp-r")) && (al_equal(xavI1(p1), dr) || al_equal(xavI2(p1), dr)))) {
                const rc = (al_equal(xavI1(p1), dr) ? xavI2(p1) : xavI1(p1));
                const kt = (
                  al_truthy(fixnump(rc))
                    ? xavA64SaImmBefore(imap, head(br), al_wrap((tail(br) - 2n)), rc)
                    : -281474976710657n
                );
                if ((al_truthy(xavA64K48P(kt)) && (!(kt === (soOut.get(391n) ?? null))))) {
                  return (dm0a | (soOut.get(392n) ?? null));
                } else {
                  return dm0a;
                }
              } else {
                return dm0a;
              }
            })()
            : dm0a
        );
        const dOff = ((al_truthy(isEqNe) && (!((dm0a & 2n) === 0n))) ? xavA64SaFindX1Spill(imap, head(br), al_wrap((tail(br) - 2n))) : ((al_truthy(isEqNe) && al_truthy(hasGen) && (!(soOut === null)) && soOut.has(380n)) ? (() => {
          const [tr, tk] = xavA64TagTestInfo(imap, head(br), al_wrap((tail(br) - 1n)));
          if ((((tk === 5n) || (tk === 1n)) &&
            (al_wrap((tail(br) - 4n)) >= head(br)) &&
            al_truthy((() => {
              const p3 = al_at(imap, al_wrap((tail(br) - 4n)));
              return (
                (al_eq(head(p3), sym("stur-x")) || al_eq(head(p3), sym("str-x"))) &&
                (
                  al_equal(xavI1(p3), tr) &&
                  (al_equal(xavI2(p3), 29n) && al_equal(xavI3(p3), (soOut.get(380n) ?? null)))
                )
              );
            })()))) {
            return (soOut.get(380n) ?? null);
          } else {
            return 0n;
          }
        })() : 0n));
        const tcmOut = al_at(stOut, 10n);
        const dm = (
          (al_truthy(isEqNe) && al_truthy(hasGen) && (!((tcmOut >> 30n) === 0n)))
            ? (() => {
              const [tr, tk] = xavA64TagTestInfo(imap, head(br), al_wrap((tail(br) - 1n)));
              if ((((tk === 5n) || (tk === 1n)) && (tr >= 0n) && (tr < 29n))) {
                const m1 = (al_truthy(xavA64TcmNt5P(tcmOut, tr)) ? (dm0 | xavBit(tr)) : dm0);
                const m2 = (
                  (al_wrap((tail(br) - 4n)) >= head(br))
                    ? (() => {
                      const p3 = al_at(imap, al_wrap((tail(br) - 4n)));
                      if ((al_eq(head(p3), sym("mov-rr")) &&
                        al_equal(xavI2(p3), tr) &&
                        al_truthy(fixnump(xavI1(p3))) &&
                        al_truthy(xavA64TcmNt5P(tcmOut, xavI1(p3))))) {
                        return (m1 | xavBit(xavI1(p3)));
                      } else {
                        return m1;
                      }
                    })()
                    : m1
                );
                return m2;
              } else {
                return dm0;
              }
            })()
            : dm0
        );
        const isRo = al_bool((!((al_at(fctx, 9n) & 1n) === 0n)));
        const stFt0 = (() => {
          const f0 = (al_eq(lop, sym("cbz")) ? xavA64SaFtRefine(imap, head(br), tail(br), stOut) : stOut);
          const f1 = (
            (((!(dm === 0n)) || (dOff < 0n)) && al_equal(bcc, "ne"))
              ? xavA64SaStClearMask(f0, dm, dOff)
              : f0
          );
          const f2a = (
            (al_truthy(isBc) &&
              al_equal(bcc, "ne") &&
              (!((al_at(f1, 0n) & 1024n) === 0n)) &&
              al_truthy(xavA64SaEdgeNt5P(imap, head(br), al_wrap((tail(br) - 1n)), true)))
              ? mapPut(f1, 9n, (al_at(f1, 9n) | 8796093022208n))
              : f1
          );
          const f2b = (
            (al_truthy(isBc) && al_truthy(hasGen) && al_equal(bcc, "ne"))
              ? xavA64SaEqSmallClear(f2a, imap, head(br), al_wrap((tail(br) - 1n)), true)
              : f2a
          );
          const f2 = (
            (al_truthy(isBc) && al_truthy(hasGen) && al_equal(bcc, "ne"))
              ? xavA64SaMarkNt5(f2b, imap, head(br), al_wrap((tail(br) - 1n)), true)
              : f2b
          );
          if ((al_eq(lop, sym("cbnz")) &&
            al_equal(xavI1(lastIns), 0n) &&
            ((al_at(f2, 9n) & 2147483648n) === 0n))) {
            return mapPut(f2, 9n, (al_at(f2, 9n) | 2147483648n));
          } else {
            return f2;
          }
        })();
        const stFt = (
          al_truthy(isRo)
            ? xavA64SaRefineRoUbnd(stFt0, imap, head(br), al_wrap((tail(br) - 1n)), null)
            : stFt0
        );
        const stTk0 = ((((!(dm === 0n)) || (dOff < 0n)) && al_equal(bcc, "eq")) ? xavA64SaStClearMask(stOut, dm, dOff) : ((al_eq(lop, sym("cbz")) &&
          al_equal(xavI1(lastIns), 0n) &&
          ((al_at(stOut, 9n) & 2147483648n) === 0n)) ? mapPut(stOut, 9n, (al_at(stOut, 9n) | 2147483648n)) : ((al_eq(lop, sym("cbnz")) &&
          al_equal(xavI1(lastIns), 0n) &&
          (((al_at(stOut, 9n) >> 32n) & 31n) < 29n)) ? xavA64SaStClearReg(stOut, ((al_at(stOut, 9n) >> 32n) & 31n), 0n, true) : ((al_eq(lop, sym("cbnz")) &&
          al_equal(xavI1(lastIns), 0n) &&
          (!(soOut === null)) &&
          soOut.has(200n) &&
          ((soOut.get(200n) ?? null) < 0n)) ? xavA64SaStClearReg(stOut, 31n, (soOut.get(200n) ?? null), null) : stOut))));
        const stTk1 = (
          (al_truthy(isBc) &&
            al_equal(bcc, "eq") &&
            (!((al_at(stTk0, 0n) & 1024n) === 0n)) &&
            al_truthy(xavA64SaEdgeNt5P(imap, head(br), al_wrap((tail(br) - 1n)), true)))
            ? mapPut(stTk0, 9n, (al_at(stTk0, 9n) | 8796093022208n))
            : stTk0
        );
        const stTk2 = (
          (al_truthy(isBc) && al_truthy(hasGen) && al_equal(bcc, "eq"))
            ? xavA64SaEqSmallClear(stTk1, imap, head(br), al_wrap((tail(br) - 1n)), true)
            : stTk1
        );
        const stTk3 = (
          (al_truthy(isBc) && al_truthy(hasGen) && al_equal(bcc, "eq"))
            ? xavA64SaMarkNt5(stTk2, imap, head(br), al_wrap((tail(br) - 1n)), true)
            : stTk2
        );
        const stTk = (
          al_truthy(isRo)
            ? xavA64SaRefineRoUbnd(stTk3, imap, head(br), al_wrap((tail(br) - 1n)), true)
            : stTk3
        );
        if ((((!(al_eq(stFt, stOut))) || (!(al_eq(stTk, stOut)))) && (ft < nth(2n, cfg)))) {
          const [m0, inq0] = xavA64SaPushQ([ft], stFt, inM, inq1);
          const other = ((pairp(succs) && (head(succs) === ft)) ? tail(succs) : ((pairp(succs) && pairp(tail(succs)) && (head(tail(succs)) === ft)) ? [head(succs)] : succs));
          const [m1, inq2] = xavA64SaPushQ(other, stTk, m0, inq0);
          return xavA64SaSolve(inq2, m1, cfg, fctx, acc1, al_wrap((fuel - 1n)));
        } else {
          const [m1, inq2] = xavA64SaPushQ(succs, stTk, inM, inq1);
          return xavA64SaSolve(inq2, m1, cfg, fctx, acc1, al_wrap((fuel - 1n)));
        }
      }
    }
  }
}

/**
 * Evaluate 8-element summary `(vec gen gout0 gout1 fout0 fout1 meta err-k tc-rd)` of `cfg` in linear time; when multiple
 * exact TC slots `512..568` are read without wildcard bit 32, prune slots proven never to reach any return/store/TC-out.
 */
// local
/** @param {readonly unknown[]} cfg @param {ReadonlyMap<unknown, unknown>} sums @param {bigint} cloGen @param {bigint} cloStin @param {XaiIntIntMap} cloAstin @param {bigint} retM @param {boolean} hasFp @param {XaiStrIntMap} xlens @param {bigint} fnFl @returns {readonly unknown[]} */
function xavA64SaEvalFn(cfg, sums, cloGen, cloStin, cloAstin, retM, hasFp, xlens, fnFl) {
  if (((!pairp(cfg)) || (nth(2n, cfg) <= 0n))) {
    return [0n, 0n, 0n, 0n, 0n, 0n, -281474976710658n, 0n];
  } else {
    const p0 = 4504149450301441n;
    const p1 = 2147745824n;
    const fp0 = (al_truthy(hasFp) ? 72075190519988480n : 0n);
    const fp1 = (al_truthy(hasFp) ? 17596482060544n : 0n);
    const fph = (al_truthy(hasFp) ? 4294901760n : 0n);
    const spm0 = xavA64SpmPack(536870912n, 0n, 31n, 0n, 31n);
    const fctx = [nth(0n, cfg), nth(3n, cfg), sums, cloGen, retM, cloStin, 0n, cloAstin, xlens, fnFl];
    const acc0 = [0n, 0n, 0n, 0n, 0n, 0n, -281474976710658n, 0n];
    const tcm0 = 576460751498117120n;
    const res = (
      (nth(2n, cfg) === 1n)
        ? (() => {
          const br = al_at(nth(1n, cfg), 0n);
          const [_st, acc1, _d] = xavA64SaBlkStep(fctx, head(br), head(br), tail(br), p0, p1, 0n, 0n, 0n, 0n, fp0, fp1, fph, spm0, tcm0, null, null, 0n, 1n, null, -281474976710657n, acc0);
          return acc1;
        })()
        : (() => {
          const st0 = [p0, p1, 0n, 0n, 0n, 0n, fp0, fp1, fph, spm0, tcm0, null, null, 0n, 1n, null, -281474976710657n];
          return xavA64SaSolve([0n], mapPut(new Map(), 0n, st0), cfg, fctx, acc0, al_wrap((256n + al_wrap((nth(2n, cfg) * 48n)))));
        })()
    );
    const tr0 = al_at(res, 7n);
    const tr8 = (tr0 & 255n);
    const thi = al_wrap((((tr0 >> 51n) & 255n) << 51n));
    const tr1 = (
      (((tr0 & 4294967296n) === 0n) && (!(tr8 === 0n)) && (!((tr8 & al_wrap((tr8 - 1n))) === 0n)))
        ? (
          (((al_at(res, 5n) & 537395712n) === 0n) &&
            (((al_at(res, 1n) | (al_at(res, 2n) | (al_at(res, 3n) | al_at(res, 4n)))) & 550293209600n) === 0n))
            ? (thi | ((tr0 & 8589934336n) | 2199023255552n))
            : (() => {
              const fctx2 = [nth(0n, cfg), nth(3n, cfg), sums, cloGen, retM, cloStin, 1n, cloAstin, xlens, fnFl];
              const acc2 = [0n, 0n, 0n, 0n, 0n, 0n, -281474976710658n, 0n];
              const pr = (
                (nth(2n, cfg) === 1n)
                  ? (() => {
                    const br = al_at(nth(1n, cfg), 0n);
                    const [_st, a1, _d] = xavA64SaBlkStep(fctx2, head(br), head(br), tail(br), 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, spm0, 268435456n, null, null, 0n, 1n, null, -281474976710657n, acc2);
                    return a1;
                  })()
                  : (() => {
                    const st2 = [0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, spm0, 268435456n, null, null, 0n, 1n, null, -281474976710657n];
                    return xavA64SaSolve([0n], mapPut(new Map(), 0n, st2), cfg, fctx2, acc2, al_wrap((256n + al_wrap((nth(2n, cfg) * 48n)))));
                  })()
              );
              const u8 = xavA64SaSumUsed8(pr);
              const s8 = (al_at(pr, 5n) & 255n);
              return (thi | (((tr0 & 8589934336n) | (tr8 & u8)) | (2199023255552n | al_wrap(((tr8 & s8) << 33n)))));
            })()
        )
        : tr0
    );
    const trh = ((tr0 >> 8n) & 255n);
    const tr2 = (
      (((tr0 & 4294967296n) === 0n) && (!(trh === 0n)))
        ? (
          ((al_at(res, 5n) & 512n) === 0n)
            ? (tr1 | 1125899906842624n)
            : (() => {
              const fctx3 = [nth(0n, cfg), nth(3n, cfg), sums, cloGen, retM, cloStin, 2n, cloAstin, xlens, fnFl];
              const acc3 = [0n, 0n, 0n, 0n, 0n, 0n, -281474976710658n, 0n];
              const prh = (
                (nth(2n, cfg) === 1n)
                  ? (() => {
                    const br = al_at(nth(1n, cfg), 0n);
                    const [_st, a1, _d] = xavA64SaBlkStep(fctx3, head(br), head(br), tail(br), 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, spm0, 268435456n, null, null, 0n, 1n, null, -281474976710657n, acc3);
                    return a1;
                  })()
                  : (() => {
                    const st3 = [0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n, spm0, 268435456n, null, null, 0n, 1n, null, -281474976710657n];
                    return xavA64SaSolve([0n], mapPut(new Map(), 0n, st3), cfg, fctx3, acc3, al_wrap((256n + al_wrap((nth(2n, cfg) * 48n)))));
                  })()
              );
              const sh = (al_at(prh, 5n) & 255n);
              return (tr1 | (1125899906842624n | al_wrap(((trh & sh) << 42n))));
            })()
        )
        : tr1
    );
    if ((tr2 === tr0)) {
      return res;
    } else {
      return mapPut(res, 7n, tr2);
    }
  }
}

/** Pointwise union of two 8-element function summaries (preserves exact TC-sink bits 33..50 only when both sides agree). */
// local
/** @param {readonly unknown[]} a @param {readonly unknown[]} b @returns {readonly unknown[]} */
function xavA64SaSumOr(a, b) {
  const ta = al_at(a, 7n);
  const tb = al_at(b, 7n);
  const ha = ((ta >> 51n) & 255n);
  const hb = ((tb >> 51n) & 255n);
  const tlo = (((ta & 8589934591n) | (tb & 8589934591n)) | al_wrap((((ha > hb) ? ha : hb) << 51n)));
  const pa = al_bool((!((ta & 2199023255552n) === 0n)));
  const pb = al_bool((!((tb & 2199023255552n) === 0n)));
  const qa = al_bool((!((ta & 1125899906842624n) === 0n)));
  const qb = al_bool((!((tb & 1125899906842624n) === 0n)));
  const t7a = (
    (al_truthy(pa) && al_truthy(pb) && ((tlo & 4294967296n) === 0n))
      ? (tlo | (2199023255552n | al_wrap(((((ta >> 33n) & 255n) | ((tb >> 33n) & 255n)) << 33n))))
      : tlo
  );
  const t7 = (
    (al_truthy(qa) && al_truthy(qb) && ((tlo & 4294967296n) === 0n))
      ? (t7a | (1125899906842624n | al_wrap(((((ta >> 42n) & 255n) | ((tb >> 42n) & 255n)) << 42n))))
      : t7a
  );
  return [
    (al_at(a, 0n) | al_at(b, 0n)),
    (al_at(a, 1n) | al_at(b, 1n)),
    (al_at(a, 2n) | al_at(b, 2n)),
    (al_at(a, 3n) | al_at(b, 3n)),
    (al_at(a, 4n) | al_at(b, 4n)),
    (al_at(a, 5n) | al_at(b, 5n)),
    xavA64SaErrkJoin(al_at(a, 6n), al_at(b, 6n)),
    t7
  ];
}

/** Fail-closed top-summary fill for every function in `order` when the module fixpoint exhausts its step fuel. */
// local
/** @param {readonly unknown[]} order @param {ReadonlyMap<unknown, unknown>} sums @returns {[ReadonlyMap<unknown, unknown>, bigint, bigint, XaiIntIntMap]} */
function xavA64SaFailClosed(order, sums) {
  const top = xavA64SaTopSum(255n);
  return [xavListFold(
    ((acc, nm) => {
      return mapPut(acc, nm, top);
    }),
    sums,
    order
  ), al_at(top, 0n), 1023n, mapPut(new Map(), -1n, 1023n)];
}

/**
 * Amortized-O(1) callee-first FIFO worklist for module static-label summaries: runs in linear time on arbitrary DAG call
 * chains (e.g. 2,000+ deep), converges cyclic and self-recursive call graphs, and fails closed on fuel exhaustion.
 */
// local
/** @param {readonly unknown[]} qf @param {readonly unknown[]} qb @param {XaiStrSet} inq @param {ReadonlyMap<unknown, unknown>} cfgm @param {ReadonlyMap<unknown, unknown>} callers @param {ReadonlyMap<unknown, unknown>} sums @param {bigint} cloGen @param {bigint} cloStin @param {XaiIntIntMap} cloAstin @param {readonly unknown[]} mvSets @param {XaiStrIntMap} rmvM @param {readonly unknown[]} icallLs @param {XaiStrSet} fpfns @param {ReadonlyMap<unknown, unknown>} ataken @param {readonly unknown[]} order @param {readonly unknown[]} wmeta @param {bigint} fuel @returns {[ReadonlyMap<unknown, unknown>, bigint, bigint, XaiIntIntMap]} */
function xavA64SaWl(qf, qb, inq, cfgm, callers, sums, cloGen, cloStin, cloAstin, mvSets, rmvM, icallLs, fpfns, ataken, order, wmeta, fuel) {
  if (((qf === null) && (qb === null))) {
    return [sums, cloGen, cloStin, cloAstin];
  } else if ((fuel <= 0n)) {
    return xavA64SaFailClosed(order, sums);
  } else if ((qf === null)) {
    return xavA64SaWl(reverse(qb), null, inq, cfgm, callers, sums, cloGen, cloStin, cloAstin, mvSets, rmvM, icallLs, fpfns, ataken, order, wmeta, fuel);
  } else {
    const nm = head(qf);
    const qf1 = tail(qf);
    const inq1 = mapDel(inq, nm);
    const cfg = al_map_get_or(cfgm, nm, null);
    if (((!pairp(cfg)) || (nth(2n, cfg) <= 0n))) {
      return xavA64SaWl(qf1, qb, inq1, cfgm, callers, sums, cloGen, cloStin, cloAstin, mvSets, rmvM, icallLs, fpfns, ataken, order, wmeta, al_wrap((fuel - 1n)));
    } else {
      const old = al_map_get_or(sums, nm, null);
      const fnFl = (((al_at(wmeta, 1n)).has(nm) ? 1n : 0n) | ((al_at(wmeta, 2n)).has(nm) ? 2n : 0n));
      const raw = xavA64SaEvalFn(cfg, sums, cloGen, cloStin, cloAstin, xavA64SaFnRetM(nm, mvSets, rmvM), al_bool(fpfns.has(nm)), al_at(wmeta, 0n), fnFl);
      const nv = ((old === null) ? raw : xavA64SaSumOr(old, raw));
      if ((((old === null) && al_truthy(xavA64SaSumZeroP(nv))) ||
        ((!(old === null)) && al_truthy(xavA64SaSumEqP(nv, old))))) {
        return xavA64SaWl(qf1, qb, inq1, cfgm, callers, sums, cloGen, cloStin, cloAstin, mvSets, rmvM, icallLs, fpfns, ataken, order, wmeta, al_wrap((fuel - 1n)));
      } else {
        const hasAt = al_bool((al_len(ataken) > 0n));
        const cg1 = (((!al_truthy(hasAt)) || ataken.has(nm)) ? (cloGen | al_at(nv, 0n)) : cloGen);
        const stM = (al_at(nv, 5n) & 1023n);
        const cs1 = (ataken.has(nm) ? (cloStin | stM) : cloStin);
        const ca1 = (
          (ataken.has(nm) && (!(stM === 0n)))
            ? (() => {
              const ar = (ataken.get(nm) ?? null);
              const ov = al_map_get_or(cloAstin, ar, 0n);
              const nv2 = (ov | stM);
              if ((nv2 === ov)) {
                return cloAstin;
              } else {
                return mapPut(cloAstin, ar, nv2);
              }
            })()
            : cloAstin
        );
        const csWl = (
          (al_at(wmeta, 3n)).has(nm)
            ? cons(nm, al_map_get_or(callers, nm, null))
            : al_map_get_or(callers, nm, null)
        );
        const [qb1, inq2] = xavA64SaWlEnq(csWl, al_at(wmeta, 4n), qb, inq1);
        const [qb2, inq3] = (
  (((!(cg1 === cloGen)) || (!(cs1 === cloStin)) || (!(al_eq(ca1, cloAstin)))) && pairp(icallLs))
    ? xavA64SaWlEnq(icallLs, al_at(wmeta, 4n), qb1, inq2)
    : [qb1, inq2]
);
        return xavA64SaWl(qf1, qb2, inq3, cfgm, callers, mapPut(sums, nm, nv), cg1, cs1, ca1, mvSets, rmvM, icallLs, fpfns, ataken, order, wmeta, al_wrap((fuel - 1n)));
      }
    }
  }
}

/** Collect `(values adr-fns icall-set fp-set ataken ext-clo t5-preds (vec ro-set selfrec wr-set))` across `cfgs`. */
// local
/** @param {readonly unknown[]} cfgs @param {ReadonlyMap<unknown, unknown>} cfgm @param {readonly unknown[]} adrFns @param {XaiStrSet} icalls @param {XaiStrSet} fpfns @param {ReadonlyMap<unknown, unknown>} ataken @param {boolean} extClo @param {XaiStrIntMap} t5p @param {XaiStrSet} roSet @param {XaiStrSet} selfrec @param {XaiStrSet} wrSet @returns {[readonly unknown[], XaiStrSet, XaiStrSet, ReadonlyMap<unknown, unknown>, boolean, XaiStrIntMap, readonly unknown[]]} */
function xavA64SaCollect(cfgs, cfgm, adrFns, icalls, fpfns, ataken, extClo, t5p, roSet, selfrec, wrSet) {
  if ((cfgs === null)) {
    return [adrFns, icalls, fpfns, ataken, extClo, t5p, [roSet, selfrec, wrSet]];
  } else {
    const c = head(cfgs);
    const cfg = tail(c);
    if ((!pairp(cfg))) {
      return xavA64SaCollect(tail(cfgs), cfgm, adrFns, icalls, fpfns, ataken, extClo, t5p, roSet, selfrec, wrSet);
    } else {
      const nm = head(c);
      const tk = xavA64SaT5PredKind(cfg);
      const [fl, at1, ex1] = xavA64SaScanFn(nth(0n, cfg), 0n, al_len(nth(0n, cfg)), 0n, nm, cfgm, ataken, extClo);
      return xavA64SaCollect(tail(cfgs), cfgm, (((fl & 1n) === 0n) ? adrFns : cons(nm, adrFns)), (((fl & 2n) === 0n) ? icalls : mapPut(icalls, nm, true)), (((fl & 4n) === 0n) ? fpfns : mapPut(fpfns, nm, true)), at1, ex1, ((tk === 0n) ? t5p : mapPut(t5p, nm, tk)), (((fl & 72n) === 72n) ? mapPut(roSet, nm, true) : roSet), (((fl & 16n) === 0n) ? selfrec : mapPut(selfrec, nm, true)), (((fl & 32n) === 0n) ? wrSet : mapPut(wrSet, nm, true)));
    }
  }
}

/**
 * Precompute once per module `(vec sums clo-gen icalls fpfns clo-stin clo-astin t5-preds ro-set has-tcout xstr-lens)`:
 * per-function static-label generation, pass-through transfer, arity-scoped closure sinks, bounded literal lengths, and flags.
 */
/** @param {readonly unknown[]} cfgs @param {ReadonlyMap<unknown, unknown>} cfgm @param {readonly unknown[]} mvSets @param {XaiStrIntMap} rmvM @param {readonly unknown[]} mirFns @returns {readonly unknown[]} */
function xavA64BuildSaRet(cfgs, cfgm, mvSets, rmvM, mirFns, lmod) {
  const [adrFns, icalls, fpfns0, ataken, extClo, t5p, sets3] = xavA64SaCollect(cfgs, cfgm, null, new Map(), new Map(), new Map(), null, new Map(), new Map(), new Map(), new Map());
  const roSet = al_at(sets3, 0n);
  const selfrec = al_at(sets3, 1n);
  const wrSet = al_at(sets3, 2n);
  if (((adrFns === null) && (!al_truthy(extClo)))) {
    return [new Map(), 0n, icalls, fpfns0, 0n, new Map(), t5p, roSet, null, new Map()];
  } else {
    const [order0, callers] = xavA64CgOrderCallers(cfgs, cfgm);
    const xlens = xavA64BuildXstrLens(mirFns, lmod, roSet);
    const icallLs = mapKeys(icalls);
    const [order, need] = xavA64SaPruneOrder(order0, adrFns, callers, cfgm, icalls, icallLs, ataken, extClo);
    const wmeta = [xlens, roSet, wrSet, selfrec, need];
    const fpSeeds = ((al_len(fpfns0) === 0n) ? null : append(mapKeys(fpfns0), icallLs));
    const fpfns1 = xavListFold(
      ((acc, nm) => {
        return mapPut(acc, nm, true);
      }),
      fpfns0,
      fpSeeds
    );
    const fpfns = ((fpSeeds === null) ? fpfns1 : xavA64SaFpBfs(fpSeeds, null, callers, fpfns1));
    const inq0 = xavListFold(
      ((acc, nm) => {
        return mapPut(acc, nm, true);
      }),
      new Map(),
      order
    );
    const cg0 = (al_truthy(extClo) ? al_at(xavA64SaTopSum(255n), 0n) : 0n);
    const cs0 = (al_truthy(extClo) ? 1023n : 0n);
    const ca0 = (al_truthy(extClo) ? mapPut(new Map(), -1n, 1023n) : new Map());
    const [sums, cloGen, cloStin, cloAstin] = xavA64SaWl(order, null, inq0, cfgm, callers, new Map(), cg0, cs0, ca0, mvSets, rmvM, icallLs, fpfns, ataken, order, wmeta, al_wrap((256n + al_wrap((32n * xavListLen(order))))));
    const hasTco = (
      (!((cloGen & 1099511627776n) === 0n))
        ? true
        : al_map_fold(((b, _k, v) => {
          return (al_truthy(b) ? b : al_bool((!((al_at(v, 0n) & 1099511627776n) === 0n))));
        }), null, sums)
    );
    return [sums, cloGen, icalls, fpfns, cloStin, cloAstin, t5p, roSet, hasTco, xlens];
  }
}

/**
 * Packed 41-bit static-label taint returned by call `ins` (`bl` or `blr`) from state `st` and `ctx` in O(1): applies
 * the precomputed module summary (`sums`/`clo-gen`) and runtime field-reader pass-through (`xav-a64-rt-sa-pass-mask`)
 * to caller's tainted GPR, FP, and TC extra-argument inputs with zero per-call callee re-walks.
 */
/** @param {readonly unknown[]} ins @param {readonly unknown[]} st @param {readonly unknown[]} ctx @returns {bigint} */
function xavA64CallSaPack(ins, st, ctx) {
  const op = head(ins);
  const saInfo = al_at(ctx, 9n);
  const sums = al_at(saInfo, 0n);
  const cloGen = al_at(saInfo, 1n);
  if (al_eq(op, sym("blr"))) {
    return cloGen;
  } else {
    const tgt = xavI1(ins);
    if ((!stringp(tgt))) {
      return cloGen;
    } else if ((al_equal(tgt, "rt_call_clo") || al_equal(tgt, "rt_b_funcall") || al_equal(tgt, "rt_b_apply"))) {
      return cloGen;
    } else if (al_truthy(xavStrStartsWithP(tgt, "rt_"))) {
      const pm = xavA64RtSaPassMask(tgt);
      const saAll = ((al_at(st, 25n) & 1073741823n) | (al_at(st, 25n) >> 30n));
      if (((!(pm === 0n)) && (!((saAll & pm) === 0n)))) {
        return 1n;
      } else {
        return 0n;
      }
    } else {
      const sv = al_map_get_or(sums, tgt, null);
      const fsaCs = (al_at(st, 28n) & 4294902015n);
      const fpKeep = (((!(fsaCs === 0n)) && (!((al_at(saInfo, 3n)).has(tgt)))) ? al_wrap((fsaCs << 8n)) : 0n);
      if ((sv === null)) {
        return fpKeep;
      } else {
        const saRaw = al_at(st, 25n);
        const t5Trap = al_bool((al_map_get_or(al_at(saInfo, 6n), tgt, 0n) === 2n));
        const saHi = (al_truthy(t5Trap) ? ((saRaw >> 30n) & 1073741822n) : (saRaw >> 30n));
        const sa8 = (((saRaw & 1073741823n) | saHi) & 255n);
        const fin = ((fsaCs === 0n) ? 0n : 256n);
        const trSv = (
          (al_len(sv) >= 8n)
            ? (() => {
              const tr7 = al_at(sv, 7n);
              return ((tr7 & 8589934591n) | al_wrap((((tr7 >> 51n) & 255n) << 51n)));
            })()
            : 8589934591n
        );
        const tcin = (al_truthy(xavA64TcfHitsRdP(al_at(st, 24n), trSv)) ? 512n : 0n);
        const in10 = (sa8 | (fin | tcin));
        const x1GenOnly = (
          ((!((al_at(sv, 0n) & 2n) === 0n)) && ((((al_at(sv, 1n) >> 10n) & 1023n) & in10) === 0n))
            ? 2199023255552n
            : 0n
        );
        const x0Hi = (
          ((!((al_at(sv, 0n) & 1n) === 0n)) &&
            (((al_at(sv, 1n) & 1023n) & in10) === 0n) &&
            ((al_at(sv, 0n) & 2199023255552n) === 0n))
            ? 8796093022208n
            : 0n
        );
        const x1Hi = (((!(x1GenOnly === 0n)) && ((al_at(sv, 0n) & 4398046511104n) === 0n)) ? 4398046511104n : 0n);
        return (x0Hi | (x1Hi | (x1GenOnly | (fpKeep | (xavA64SaEvalSum(sv, in10) & 1152914907537080319n)))));
      }
    }
  }
}

/**
 * Build an AArch64 R1-R4 GC-root abstract state vector (16 slots):
 *   5: nfx (non-fixnum tagged mask), 12: cmp-fx-m (bitmask of GPRs proven fixnum on eq/cbz),
 *   14: pfix (proven-fixnum mask: (w & 7) == 0), 15: orr-m (map rd -> bitmask of orr-r inputs for combined tag checks).
 */
// local
/** @param {bigint} sp @param {boolean} fr @param {bigint} fp @param {bigint} hn @param {bigint} rr @param {bigint} nfx @param {bigint} am @param {bigint} vn @param {XaiIntIntMap} sl @param {XaiIntIntMap} cs @param {bigint} cd @param {XaiIntIntMap} csl @param {bigint} cfxm @param {bigint} cinv @param {bigint} pfix @param {XaiIntIntMap} orrm @returns {readonly unknown[]} */
function xavA64GcMk(sp, fr, fp, hn, rr, nfx, am, vn, sl, cs, cd, csl, cfxm, cinv, pfix, orrm) {
  return [sp, fr, fp, hn, rr, nfx, am, vn, sl, cs, cd, csl, cfxm, cinv, pfix, orrm];
}

/** True when AIR parameter fact list `fs` carries the verified `fix` fact. */
// local
/** @returns {boolean} */
function xavA64GcFactsFixP(fs) {
  if ((!pairp(fs))) {
    return null;
  } else if (al_equal(xavAirId(head(fs)), "fix")) {
    return true;
  } else {
    return xavA64GcFactsFixP(tail(fs));
  }
}

/**
 * Compute `(values gpr-pfix extra-pfix)` bitmasks from verified AIR-L parameter list `ps` (`(name ty [facts])`):
 * `gpr-pfix` bits `0..7` cover `x0..x7`, `extra-pfix` bit `k` covers TC extra-arg `k` at `[x28 + 512 + 8*k]`.
 */
// local
/** @param {bigint} g @param {bigint} gm @param {bigint} em @returns {[bigint, bigint]} */
function xavA64GcAirPfixLoop(ps, g, gm, em) {
  if ((!pairp(ps))) {
    return [gm, em];
  } else {
    const p = head(ps);
    const ty = ((pairp(p) && pairp(tail(p))) ? nth(1n, p) : null);
    const isFp = al_or(xavT2RepFpP(ty), () => xavT2RepSimdP(ty));
    const fs = ((pairp(p) && (xavListLen(p) >= 3n)) ? nth(2n, p) : null);
    const isVal = al_equal(xavAirId(ty), "val");
    const isFx = (al_truthy(isVal) ? xavA64GcFactsFixP(fs) : null);
    if (al_truthy(isFp)) {
      return xavA64GcAirPfixLoop(tail(ps), g, gm, em);
    } else {
      const ngm = ((al_truthy(isFx) && (g < 8n)) ? (gm | xavBit(g)) : gm);
      const nem = ((al_truthy(isFx) && (g >= 8n) && (g < 60n)) ? (em | xavBit(al_wrap((g - 8n)))) : em);
      return xavA64GcAirPfixLoop(tail(ps), al_wrap((g + 1n)), ngm, nem);
    }
  }
}

/** Collect MIR labels of sibling functions whose verified AIR-L calls carry `(facts fix)` (already checked by AIR verifier). */
// local
/** @param {XaiStrSet} acc @returns {XaiStrSet} */
function xavA64GcScanFixcallsInsts(insts, acc) {
  if ((!pairp(insts))) {
    return acc;
  } else {
    const it = head(insts);
    const acc1 = (
      (pairp(it) && al_equal(xavAirId(head(it)), "=") && (xavListLen(it) >= 4n))
        ? (() => {
          const rhs = nth(2n, it);
          const rop = (pairp(rhs) ? xavAirId(head(rhs)) : "");
          const callee = (
            ((al_equal(rop, "call") || al_equal(rop, "call.u")) &&
              pairp(tail(rhs)) &&
              pairp(nth(1n, rhs)) &&
              al_equal(xavAirId(head(nth(1n, rhs))), "sym"))
              ? xavAirId(nth(1n, nth(1n, rhs)))
              : null
          );
          if ((stringp(callee) && al_truthy(xavA64GcInstHasFixFactP(tail(tail(tail(it))))))) {
            return mapPut(acc, callee, true);
          } else {
            return acc;
          }
        })()
        : acc
    );
    return xavA64GcScanFixcallsInsts(tail(insts), acc1);
  }
}

/** True when trailing clauses of an AIR `(= ...)` form include `(facts ... fix ...)`. */
// local
/** @returns {boolean} */
function xavA64GcInstHasFixFactP(clauses) {
  if ((!pairp(clauses))) {
    return null;
  } else if ((pairp(head(clauses)) &&
    al_equal(xavAirId(head(head(clauses))), "facts") &&
    al_truthy(xavA64GcFactsFixP(tail(head(clauses)))))) {
    return true;
  } else {
    return xavA64GcInstHasFixFactP(tail(clauses));
  }
}

/** Scan all blocks of AIR-L functions `afns` for verified `(facts fix)` direct call targets. */
// local
/** @param {XaiStrSet} acc @returns {XaiStrSet} */
function xavA64GcScanFixcallsBlks(blks, acc) {
  if ((!pairp(blks))) {
    return acc;
  } else {
    const b = head(blks);
    return xavA64GcScanFixcallsBlks(tail(blks), (
      (pairp(b) && al_equal(xavAirId(head(b)), "block") && (xavListLen(b) >= 4n))
        ? xavA64GcScanFixcallsInsts(tail(tail(tail(b))), acc)
        : acc
    ));
  }
}

/** Collect local SSA names in `afn` proven to be tagged fixnums (`(fix)` params, `h.const (i ...)`, `l.fix.word`, `(facts ... fix)`). */
// local
/** @param {XaiStrSet} acc @returns {XaiStrSet} */
function xavA64GcFnFixVarsParams(ps, acc) {
  if ((!pairp(ps))) {
    return acc;
  } else {
    const p = head(ps);
    const nm = (pairp(p) ? xavAirId(head(p)) : null);
    const fs = ((pairp(p) && (xavListLen(p) >= 3n)) ? nth(2n, p) : null);
    return xavA64GcFnFixVarsParams(tail(ps), ((stringp(nm) && al_truthy(xavA64GcFactsFixP(fs))) ? mapPut(acc, nm, true) : acc));
  }
}

/** Scan instructions of one block to add proven-fixnum SSA destinations into `acc` (consulting GFP `cand` for calls). */
// local
/** @param {XaiStrIntMap} cand @param {XaiStrSet} acc @returns {XaiStrSet} */
function xavA64GcFnFixVarsInsts(insts, cand, acc) {
  if ((!pairp(insts))) {
    return acc;
  } else {
    const it = head(insts);
    const acc1 = (
      (pairp(it) && al_equal(xavAirId(head(it)), "=") && (xavListLen(it) >= 3n))
        ? (() => {
          const dst = nth(1n, it);
          const rhs = nth(2n, it);
          const rop = (pairp(rhs) ? xavAirId(head(rhs)) : "");
          const cm = (
            ((al_equal(rop, "call") || al_equal(rop, "call.u")) &&
              pairp(tail(rhs)) &&
              pairp(nth(1n, rhs)) &&
              al_equal(xavAirId(head(nth(1n, rhs))), "sym"))
              ? al_map_get_or(cand, xavAirId(nth(1n, nth(1n, rhs))), 0n)
              : 0n
          );
          if ((pairp(dst) && pairp(head(dst)))) {
            if ((cm > 0n)) {
              return xavA64GcMvCallFix(dst, 0n, cm, acc);
            } else {
              return acc;
            }
          } else {
            const dnm = (pairp(dst) ? xavAirId(head(dst)) : null);
            const isFx = (
              (!((cm & 1n) === 0n))
                ? true
                : (
                  al_equal(rop, "l.fix.word")
                    ? true
                    : (
                      (al_equal(rop, "h.const") &&
                        pairp(tail(rhs)) &&
                        pairp(nth(1n, rhs)) &&
                        al_equal(xavAirId(head(nth(1n, rhs))), "i"))
                        ? true
                        : al_or(
                          (
                            (al_equal(rop, "h.refine") || al_equal(rop, "l.copy") || al_equal(rop, "h.copy"))
                              ? (
                                pairp(tail(rhs))
                                  ? (() => {
                                    const sn = xavAirId(nth(1n, rhs));
                                    return (stringp(sn) && al_bool(acc.has(sn)));
                                  })()
                                  : null
                              )
                              : null
                          ),
                          () => xavA64GcInstHasFixFactP(tail(tail(tail(it))))
                        )
                    )
                )
            );
            if ((stringp(dnm) && al_truthy(isFx))) {
              return mapPut(acc, dnm, true);
            } else {
              return acc;
            }
          }
        })()
        : acc
    );
    return xavA64GcFnFixVarsInsts(tail(insts), cand, acc1);
  }
}

/** Scan all blocks of `afn` for proven-fixnum SSA names (entry/block params and instructions, one pass). */
// local
/** @param {XaiStrIntMap} cand @param {XaiStrSet} acc @returns {XaiStrSet} */
function xavA64GcFnFixVarsBlksRaw(blks, cand, acc) {
  if ((!pairp(blks))) {
    return acc;
  } else {
    const b = head(blks);
    if ((pairp(b) && al_equal(xavAirId(head(b)), "block") && (xavListLen(b) >= 4n))) {
      const a1 = xavA64GcFnFixVarsParams(nth(2n, b), acc);
      return xavA64GcFnFixVarsBlksRaw(tail(blks), cand, xavA64GcFnFixVarsInsts(tail(tail(tail(b))), cand, a1));
    } else {
      return xavA64GcFnFixVarsBlksRaw(tail(blks), cand, acc);
    }
  }
}

/** Iterate instruction + non-entry non-handler block-parameter fixnum closure to fixpoint (bounded by `rem` rounds). */
// local
/** @param {XaiStrIntMap} cand @param {ReadonlyMap<unknown, unknown>} jmap @param {XaiStrSet} bad @param {XaiStrSet} acc @param {bigint} rem @returns {XaiStrSet} */
function xavA64GcFnFixVarsFp(blks, cand, jmap, bad, acc, rem) {
  if ((rem <= 0n)) {
    return acc;
  } else {
    const a1 = xavA64GcFnFixVarsBlksRaw(blks, cand, acc);
    const [a2, _chg] = xavA64GcBparamFixSweep(blks, jmap, bad, a1, null);
    if ((al_len(a2) === al_len(acc))) {
      return a2;
    } else {
      return xavA64GcFnFixVarsFp(blks, cand, jmap, bad, a2, al_wrap((rem - 1n)));
    }
  }
}

/** Scan all blocks of `afn` for proven-fixnum SSA names, closing over copies, direct calls, and non-entry non-handler phis. */
// local
/** @param {XaiStrIntMap} cand @param {XaiStrSet} acc @returns {XaiStrSet} */
function xavA64GcFnFixVarsBlks(blks, cand, acc) {
  const a1 = xavA64GcFnFixVarsBlksRaw(blks, cand, acc);
  if ((!(al_truthy(xavA64GcAnyNonentryBparamsP(blks, null))))) {
    const a2 = xavA64GcFnFixVarsBlksRaw(blks, cand, a1);
    if ((al_len(a2) === al_len(a1))) {
      return a2;
    } else {
      return xavA64GcFnFixVarsFp(blks, cand, new Map(), new Map(), a2, 6n);
    }
  } else {
    const [jmap, bad] = xavA64GcCollectBparamCfg(blks, null, new Map(), new Map());
    return xavA64GcFnFixVarsFp(blks, cand, jmap, bad, a1, 8n);
  }
}

/** Return the last element of non-empty list `xs`, or nil. */
// local
/** @returns {unknown} */
function xavA64GcLastElem(xs) {
  if ((!pairp(xs))) {
    return null;
  } else if ((tail(xs) === null)) {
    return head(xs);
  } else {
    return xavA64GcLastElem(tail(xs));
  }
}

/** Return `t` when every parameter/return type in AIR-L return-type list `rtys` is `"val"` (so return index == GPR `x0..x7`). */
// local
/** @returns {boolean} */
function xavA64GcAllValRtysP(rtys) {
  if ((!pairp(rtys))) {
    return true;
  } else if (al_equal(xavAirId(head(rtys)), "val")) {
    return xavA64GcAllValRtysP(tail(rtys));
  } else {
    return null;
  }
}

/** Compute 8-bit proven-fixnum bitmask (`x0..x7`) of `ret`/`ret.u` operands `args` given proven-fixnum SSA set `fvars`. */
// local
/** @param {bigint} i @param {XaiStrSet} fvars @param {bigint} acc @returns {bigint} */
function xavA64GcRetArgsFixMask(args, i, fvars, acc) {
  if (((!pairp(args)) || (i >= 8n))) {
    return acc;
  } else {
    const arg = head(args);
    const isFx = (
      (pairp(arg) && al_equal(xavAirId(head(arg)), "i"))
        ? true
        : (() => {
          const vn = xavAirId(arg);
          return (stringp(vn) && al_bool(fvars.has(vn)));
        })()
    );
    return xavA64GcRetArgsFixMask(tail(args), al_wrap((i + 1n)), fvars, (al_truthy(isFx) ? (acc | xavBit(i)) : acc));
  }
}

/** Intersect 8-bit proven-fixnum return bitmask (`x0..x7`) across every `ret`/`tailcall` terminator in `blks`. */
// local
/** @param {XaiStrSet} fvars @param {XaiStrIntMap} cand @param {bigint} acc @returns {bigint} */
function xavA64GcFnRetsFixMask(blks, fvars, cand, acc) {
  if (((!pairp(blks)) || (acc === 0n))) {
    return acc;
  } else {
    const b = head(blks);
    if ((!(pairp(b) && al_equal(xavAirId(head(b)), "block") && (xavListLen(b) >= 4n)))) {
      return xavA64GcFnRetsFixMask(tail(blks), fvars, cand, acc);
    } else {
      const tm = xavA64GcLastElem(tail(tail(tail(b))));
      const top = (pairp(tm) ? xavAirId(head(tm)) : "");
      if ((al_equal(top, "ret") || al_equal(top, "ret.u"))) {
        return xavA64GcFnRetsFixMask(tail(blks), fvars, cand, (acc & xavA64GcRetArgsFixMask(tail(tm), 0n, fvars, 0n)));
      } else if ((al_equal(top, "tailcall") || al_equal(top, "tailcall.u"))) {
        const tc = (
          (pairp(tail(tm)) && pairp(nth(1n, tm)) && al_equal(xavAirId(head(nth(1n, tm))), "sym"))
            ? xavAirId(nth(1n, nth(1n, tm)))
            : ""
        );
        return xavA64GcFnRetsFixMask(tail(blks), fvars, cand, (acc & al_map_get_or(cand, tc, 0n)));
      } else if ((al_equal(top, "tailcall.rt") || al_equal(top, "tailcall.clo"))) {
        return 0n;
      } else {
        return xavA64GcFnRetsFixMask(tail(blks), fvars, cand, acc);
      }
    }
  }
}

/** True when block list `blks` contains at least one `(block ...)` form (excluding body-less `extern` declarations). */
// local
/** @returns {boolean} */
function xavA64GcHasBlkP(blks) {
  if ((!pairp(blks))) {
    return null;
  } else if ((pairp(head(blks)) &&
    al_equal(xavAirId(head(head(blks))), "block") &&
    (xavListLen(head(blks)) >= 4n))) {
    return true;
  } else {
    return xavA64GcHasBlkP(tail(blks));
  }
}

/** Collect all defined AIR-L functions (with >= 1 block) having `val` or all-`val` MV return signature mapped to `255` for GFP. */
// local
/** @param {XaiStrIntMap} acc @returns {XaiStrIntMap} */
function xavA64GcAirFnMasks(afns, acc) {
  if ((!pairp(afns))) {
    return acc;
  } else {
    const f = head(afns);
    const fnm = ((pairp(f) && (xavListLen(f) >= 6n)) ? xavAirId(nth(1n, f)) : null);
    const rtys = ((pairp(f) && (xavListLen(f) >= 6n)) ? nth(4n, f) : null);
    const ok = (
      al_truthy((al_equal(xavAirId(rtys), "val") ? true : (pairp(rtys) ? xavA64GcAllValRtysP(rtys) : null)))
        ? xavA64GcHasBlkP(tail(tail(tail(tail(f)))))
        : null
    );
    return xavA64GcAirFnMasks(tail(afns), ((stringp(fnm) && al_truthy(ok)) ? mapPut(acc, fnm, 255n) : acc));
  }
}

/** Insert target block names from `(bname . args)` pairs `refs` into `hset`. */
// local
/** @param {readonly unknown[]} refs @param {XaiStrSet} hset @returns {XaiStrSet} */
function xavA64GcAddRefNames(refs, hset) {
  if ((refs === null)) {
    return hset;
  } else {
    return xavA64GcAddRefNames(tail(refs), mapPut(hset, head(head(refs)), true));
  }
}

/** Record `(blk bname ...)` instruction operands in `insts` into `hset` so unwind/handler targets stay excluded. */
// local
/** @param {XaiStrSet} hset @returns {XaiStrSet} */
function xavA64GcBlkOpndsSet(insts, hset) {
  if ((!pairp(insts))) {
    return hset;
  } else {
    const it = head(insts);
    const rhs = ((pairp(it) && al_equal(xavAirId(head(it)), "=") && (xavListLen(it) >= 3n)) ? nth(2n, it) : it);
    const refs = (pairp(rhs) ? xavAirCollectBlkOpndsLoop(tail(rhs), null) : null);
    return xavA64GcBlkOpndsSet(tail(insts), xavA64GcAddRefNames(refs, hset));
  }
}

/** Append `(bname . args)` terminator edges `refs` into `jmap` (`bname -> list of arg-lists`). */
// local
/** @param {readonly unknown[]} refs @param {ReadonlyMap<unknown, unknown>} jmap @returns {ReadonlyMap<unknown, unknown>} */
function xavA64GcAddEdges(refs, jmap) {
  if ((refs === null)) {
    return jmap;
  } else {
    const r = head(refs);
    const bn = head(r);
    return xavA64GcAddEdges(tail(refs), mapPut(jmap, bn, cons(tail(r), al_map_get_or(jmap, bn, null))));
  }
}

/** Extract outgoing `(bname . args)` edges from raw AIR-L terminator `tm` (`jump`, `br`, `switch`). */
// local
/** @returns {readonly unknown[]} */
function xavA64GcBparamTermEdges(tm) {
  if ((!pairp(tm))) {
    return null;
  } else {
    const op = xavAirId(head(tm));
    const args = tail(tm);
    if ((al_equal(op, "jump") && pairp(args))) {
      if (pairp(head(args))) {
        const [ok, r, _e] = xavAirParseBlkRef(head(args));
        if (al_truthy(ok)) {
          return [r];
        } else {
          return null;
        }
      } else {
        const bn = xavAirId(head(args));
        if (stringp(bn)) {
          return [cons(bn, tail(args))];
        } else {
          return null;
        }
      }
    } else if ((al_equal(op, "br") && (xavListLen(args) === 3n))) {
      const [ok1, r1, _e1] = xavAirParseBlkRef(nth(1n, args));
      const [ok2, r2, _e2] = xavAirParseBlkRef(nth(2n, args));
      return append((al_truthy(ok1) ? [r1] : null), (al_truthy(ok2) ? [r2] : null));
    } else if ((al_equal(op, "switch") &&
      (xavListLen(args) >= 3n) &&
      pairp(nth(2n, args)) &&
      al_equal(xavAirId(head(nth(2n, args))), "default") &&
      pairp(tail(nth(2n, args))))) {
      const [okA, arefs, _ea] = ((nth(1n, args) === null) ? [true, null, null] : xavAirParseSwArms(nth(1n, args), null));
      const [okD, dref, _ed] = xavAirParseBlkRef(nth(1n, nth(2n, args)));
      return append((al_truthy(okD) ? [dref] : null), (al_truthy(okA) ? arefs : null));
    } else {
      return null;
    }
  }
}

/** Collect `(values jmap bad-blks)` across `blks`: incoming `jump`/`br`/`switch` edge-arg lists plus entry/handler set. */
// local
/** @param {boolean} seenEntry @param {ReadonlyMap<unknown, unknown>} jmap @param {XaiStrSet} bad @returns {[ReadonlyMap<unknown, unknown>, XaiStrSet]} */
function xavA64GcCollectBparamCfg(blks, seenEntry, jmap, bad) {
  if ((!pairp(blks))) {
    return [jmap, bad];
  } else {
    const b = head(blks);
    if ((!(pairp(b) && al_equal(xavAirId(head(b)), "block") && (xavListLen(b) >= 4n)))) {
      return xavA64GcCollectBparamCfg(tail(blks), seenEntry, jmap, bad);
    } else {
      const bn = xavAirId(nth(1n, b));
      const body = tail(tail(tail(b)));
      const tm = xavA64GcLastElem(body);
      const j1 = xavA64GcAddEdges(xavA64GcBparamTermEdges(tm), jmap);
      const __th_1 = (
        (stringp(bn) && ((!al_truthy(seenEntry)) || al_truthy(xavA64GcBlkHandlerP(b))))
          ? mapPut(bad, bn, true)
          : bad
      );
      const __th_2 = xavA64GcBlkOpndsSet(body, __th_1);
      return xavA64GcCollectBparamCfg(tail(blks), true, j1, __th_2);
    }
  }
}

/** True when every incoming edge in `edges` supplies a proven-fixnum operand (`(i ...)` or in `fvars`) at slot `idx`. */
// local
/** @param {bigint} idx @param {XaiStrSet} fvars @returns {boolean} */
function xavA64GcEdgesAllFixP(edges, idx, fvars) {
  if ((!pairp(edges))) {
    return true;
  } else {
    const args = head(edges);
    if ((pairp(args) && (xavListLen(args) > idx))) {
      const arg = nth(idx, args);
      const ok = (
        (pairp(arg) && al_equal(xavAirId(head(arg)), "i"))
          ? true
          : (() => {
            const vn = xavAirId(arg);
            return (stringp(vn) && al_bool(fvars.has(vn)));
          })()
      );
      if (al_truthy(ok)) {
        return xavA64GcEdgesAllFixP(tail(edges), idx, fvars);
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Add `val` block parameters of `ps` whose incoming edges in `edges` all pass proven-fixnum values into `fvars`. */
// local
/** @param {bigint} idx @param {XaiStrSet} fvars @param {boolean} chg @returns {[XaiStrSet, boolean]} */
function xavA64GcBparamFixPs(ps, idx, edges, fvars, chg) {
  if ((!pairp(ps))) {
    return [fvars, chg];
  } else {
    const p = head(ps);
    const nm = (pairp(p) ? xavAirId(head(p)) : null);
    const ty = ((pairp(p) && pairp(tail(p))) ? xavAirId(nth(1n, p)) : null);
    const add = (
      stringp(nm)
        ? (
          al_equal(ty, "val")
            ? ((!fvars.has(nm)) ? xavA64GcEdgesAllFixP(edges, idx, fvars) : null)
            : null
        )
        : null
    );
    return xavA64GcBparamFixPs(tail(ps), al_wrap((idx + 1n)), edges, (al_truthy(add) ? mapPut(fvars, nm, true) : fvars), (al_truthy(chg) ? chg : add));
  }
}

/** True when AIR-L block `b` carries a `(attrs ... handler ...)` or `(attrs ... (handler ...) ...)` clause. */
// local
/** @returns {boolean} */
function xavA64GcBlkHandlerP(b) {
  const body = ((pairp(b) && (xavListLen(b) >= 4n)) ? tail(tail(tail(b))) : null);
  return (
    pairp(body)
      ? (
        pairp(head(body))
          ? (
            al_equal(xavAirId(head(head(body))), "attrs")
              ? xavA64GcAttrsHasP(tail(head(body)), "handler")
              : null
          )
          : null
      )
      : null
  );
}

/** True when attribute list `xs` contains `want` as an atom or headed clause `(want ...)`. */
// local
/** @param {string} want @returns {boolean} */
function xavA64GcAttrsHasP(xs, want) {
  if ((!pairp(xs))) {
    return null;
  } else if ((al_equal(xavAirId(head(xs)), want) ||
    (pairp(head(xs)) && al_equal(xavAirId(head(head(xs))), want)))) {
    return true;
  } else {
    return xavA64GcAttrsHasP(tail(xs), want);
  }
}

/** One monotone sweep promoting parameterized non-entry non-handler block params in `blks` whose edges are all fixnum. */
// local
/** @param {ReadonlyMap<unknown, unknown>} jmap @param {XaiStrSet} bad @param {XaiStrSet} fvars @param {boolean} chg @returns {[XaiStrSet, boolean]} */
function xavA64GcBparamFixSweep(blks, jmap, bad, fvars, chg) {
  if ((!pairp(blks))) {
    return [fvars, chg];
  } else {
    const b = head(blks);
    if ((pairp(b) && al_equal(xavAirId(head(b)), "block") && (xavListLen(b) >= 4n) && pairp(nth(2n, b)))) {
      const bn = xavAirId(nth(1n, b));
      const edges = ((stringp(bn) && (!bad.has(bn))) ? al_map_get_or(jmap, bn, null) : null);
      if (pairp(edges)) {
        const [fv1, c1] = xavA64GcBparamFixPs(nth(2n, b), 0n, edges, fvars, chg);
        return xavA64GcBparamFixSweep(tail(blks), jmap, bad, fv1, c1);
      } else {
        return xavA64GcBparamFixSweep(tail(blks), jmap, bad, fvars, chg);
      }
    } else {
      return xavA64GcBparamFixSweep(tail(blks), jmap, bad, fvars, chg);
    }
  }
}

/** True when any non-entry block in `blks` declares at least one block parameter. */
// local
/** @param {boolean} seenEntry @returns {boolean} */
function xavA64GcAnyNonentryBparamsP(blks, seenEntry) {
  if ((!pairp(blks))) {
    return null;
  } else if ((pairp(head(blks)) &&
    al_equal(xavAirId(head(head(blks))), "block") &&
    (xavListLen(head(blks)) >= 4n))) {
    if ((al_truthy(seenEntry) && pairp(nth(2n, head(blks))))) {
      return true;
    } else {
      return xavA64GcAnyNonentryBparamsP(tail(blks), true);
    }
  } else {
    return xavA64GcAnyNonentryBparamsP(tail(blks), seenEntry);
  }
}

/** One greatest-fixpoint pruning pass over `afns`, narrowing each function's 8-bit `x0..x7` fixnum return mask. */
// local
/** @param {XaiStrIntMap} cand @param {XaiStrIntMap} acc @param {boolean} chg @returns {[XaiStrIntMap, boolean]} */
function xavA64GcGfpFixretPass(afns, cand, acc, chg) {
  if ((!pairp(afns))) {
    return [acc, chg];
  } else {
    const f = head(afns);
    if ((pairp(f) && (xavListLen(f) >= 5n))) {
      const fnm = xavAirId(nth(1n, f));
      const old = (stringp(fnm) ? al_map_get_or(cand, fnm, 0n) : 0n);
      if ((old > 0n)) {
        const blks = tail(tail(tail(tail(f))));
        const fvars = xavA64GcFnFixVarsBlks(blks, cand, xavA64GcFnFixVarsParams(nth(2n, f), new Map()));
        const nm = (old & xavA64GcFnRetsFixMask(blks, fvars, cand, old));
        return xavA64GcGfpFixretPass(tail(afns), cand, ((nm > 0n) ? mapPut(acc, fnm, nm) : acc), (al_truthy(chg) ? chg : al_bool((!(nm === old)))));
      } else {
        return xavA64GcGfpFixretPass(tail(afns), cand, acc, chg);
      }
    } else {
      return xavA64GcGfpFixretPass(tail(afns), cand, acc, chg);
    }
  }
}

/** Iterate greatest-fixpoint pruning to convergence (closing mutual tailcall cycles across single & multi-value returns). */
// local
/** @param {XaiStrIntMap} cand @param {bigint} rem @returns {XaiStrIntMap} */
function xavA64GcGfpFixretLoop(afns, cand, rem) {
  if (((rem <= 0n) || (al_len(cand) === 0n))) {
    if ((rem <= 0n)) {
      return new Map();
    } else {
      return cand;
    }
  } else {
    const [nxt, chg] = xavA64GcGfpFixretPass(afns, cand, new Map(), null);
    if ((!al_truthy(chg))) {
      return nxt;
    } else {
      return xavA64GcGfpFixretLoop(afns, nxt, al_wrap((rem - 1n)));
    }
  }
}

/** Merge verified `(facts fix)` direct call targets (bit 0 = `x0`) into 8-bit fixnum return mask map `acc`. */
// local
/** @param {readonly unknown[]} ks @param {XaiStrIntMap} acc @returns {XaiStrIntMap} */
function xavA64GcMergeFixcalls(ks, acc) {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    return xavA64GcMergeFixcalls(tail(ks), mapPut(acc, k, (al_map_get_or(acc, k, 0n) | 1n)));
  }
}

/** Collect verified `(facts fix)` direct call targets across `afns`. */
// local
/** @param {XaiStrSet} acc @returns {XaiStrSet} */
function xavA64GcScanFixcallsFns(afns, acc) {
  if ((!pairp(afns))) {
    return acc;
  } else {
    const f = head(afns);
    return xavA64GcScanFixcallsFns(tail(afns), (
      (pairp(f) && (xavListLen(f) >= 5n))
        ? xavA64GcScanFixcallsBlks(tail(tail(tail(tail(f)))), acc)
        : acc
    ));
  }
}

/** Map verified AIR-L 8-bit fixnum-return masks in `air-fix` onto MIR labels of `fents`. */
// local
/** @param {readonly unknown[]} fents @param {XaiStrIntMap} airFix @param {XaiStrIntMap} acc @returns {XaiStrIntMap} */
function xavA64GcMapFixretMir(fents, airFix, acc) {
  if ((fents === null)) {
    return acc;
  } else {
    const fe = head(fents);
    const mnm = ((pairp(fe) && stringp(nth(0n, fe))) ? nth(0n, fe) : null);
    const ev = ((pairp(fe) && (xavListLen(fe) >= 7n)) ? nth(6n, fe) : null);
    const anm = ((pairp(ev) && al_eq(head(ev), sym("ev"))) ? xavT2FindAirFnTag(ev) : null);
    const m = ((stringp(anm) && airFix.has(anm)) ? (airFix.get(anm) ?? null) : ((stringp(mnm) && airFix.has(mnm)) ? (airFix.get(mnm) ?? null) : 0n));
    return xavA64GcMapFixretMir(tail(fents), airFix, (((m > 0n) && stringp(mnm)) ? mapPut(acc, mnm, m) : acc));
  }
}

/** Compute pure GFP `air-fn-name -> 8-bit x0..x7 fixnum return mask` over all return paths of verified AIR-L `lmod`. */
/** @returns {XaiStrIntMap} */
function xavA64GcAirGfpFixret(lmod) {
  if ((!pairp(lmod))) {
    return new Map();
  } else {
    const afns = xavT2LmodFuncs(lmod);
    const c0 = xavA64GcAirFnMasks(afns, new Map());
    return xavA64GcGfpFixretLoop(afns, c0, al_wrap((al_wrap((al_len(c0) * 8n)) + 4n)));
  }
}

/** Build map `mir-name -> 8-bit x0..x7 fixnum return mask` over `mir-fns` from verified AIR-L module `lmod`. */
// local
/** @param {readonly unknown[]} mirFns @returns {XaiStrIntMap} */
function xavA64GcLocalFixret(mirFns, lmod) {
  if ((!pairp(lmod))) {
    return new Map();
  } else {
    const afns = xavT2LmodFuncs(lmod);
    const gfp = xavA64GcAirGfpFixret(lmod);
    const af = xavA64GcMergeFixcalls(mapKeys(xavA64GcScanFixcallsFns(afns, new Map())), gfp);
    if ((al_len(af) === 0n)) {
      return new Map();
    } else {
      return xavA64GcMapFixretMir(mirFns, af, new Map());
    }
  }
}

/** Compute `(values gpr-pfix extra-pfix)` for `fent` from verified AIR-L module `lmod` (`0, 0` without AIR-L). */
// local
/** @param {readonly unknown[]} fent @returns {[bigint, bigint]} */
function xavA64GcEntryPfix(fent, lmod) {
  if ((!pairp(lmod))) {
    return [0n, 0n];
  } else {
    const ev = ((xavListLen(fent) >= 7n) ? nth(6n, fent) : null);
    const anm = ((pairp(ev) && al_eq(head(ev), sym("ev"))) ? xavT2FindAirFnTag(ev) : null);
    const afn = (stringp(anm) ? xavT2FindAirFn(lmod, anm) : (stringp(nth(0n, fent)) ? xavT2FindAirFn(lmod, nth(0n, fent)) : null));
    if ((pairp(afn) && (xavListLen(afn) >= 3n))) {
      return xavA64GcAirPfixLoop(nth(2n, afn), 0n, 0n, 0n);
    } else {
      return [0n, 0n];
    }
  }
}

/**
 * Initial entry state: x0..x7 (params), x9 (env, nfx), x19..x22 (caller GC roots) are tagged; all other GPRs raw.
 * `cinv` encodes tag-test provenance: `-2` none, `-1` NZCV flags (`tst-bm`/`cmp-i 0`), `0..30` GPR holding `(rn & 7)`.
 * `epfix` carries verified AIR-L `(fix)` parameter facts for `x0..x7`; `expfix` is stored in `orrm` key `128`.
 */
// local
/** @param {bigint} epfix @param {bigint} expfix @returns {readonly unknown[]} */
function xavA64GcEntrySt(epfix, expfix) {
  return xavA64GcMk(0n, null, 0n, -1n, 2139618560n, xavBit(9n), xavBit(27n), 0n, new Map(), new Map(), 0n, new Map(), 0n, -2n, epfix, ((expfix === 0n) ? new Map() : mapPut(new Map(), 128n, expfix)));
}

/** True when GPR `r` (0..31) is proven fixnum (`(w & 7) == 0`) in `pfix` (`xzr` 31 is 0 = fixnum). */
// local
/** @param {bigint} r @param {bigint} pfix @returns {boolean} */
function xavA64GcRegPfixP(r, pfix) {
  return (
    al_bool((r === 31n)) ||
    (al_bool((r >= 0n)) && (al_bool((r < 31n)) && al_bool((!((pfix & xavBit(r)) === 0n)))))
  );
}

/** True when GPR `r` (0..31) is tagged (GC-safe) in `r-raw` (`xzr` 31 is 0 = fixnum). */
// local
/** @param {bigint} r @param {bigint} rr @returns {boolean} */
function xavA64GcRegTagP(r, rr) {
  return (
    al_bool((r === 31n)) ||
    (al_bool((r >= 0n)) && (al_bool((r < 31n)) && al_bool(((rr & xavBit(r)) === 0n))))
  );
}

/** True when GPR `r` (0..31) is marked non-fixnum (`nil`/pointer) in `nfx`. */
// local
/** @param {bigint} r @param {bigint} nfx @returns {boolean} */
function xavA64GcRegNfxP(r, nfx) {
  return (al_bool((r >= 0n)) && (al_bool((r < 31n)) && al_bool((!((nfx & xavBit(r)) === 0n)))));
}

/** Set or clear bit `r` (0..30) in bitmask `m`. */
// local
/** @param {bigint} m @param {bigint} r @param {boolean} on @returns {bigint} */
function xavA64GcBset(m, r, on) {
  if (((r < 0n) || (r >= 31n))) {
    return m;
  } else if (al_truthy(on)) {
    return (m | xavBit(r));
  } else {
    return (m & (xavBit(r) ^ -1n));
  }
}

/** True when 64-bit constant `v` is GC-safe (fixnum `(v & 7) == 0`, `t` 3, or `nil` 7). */
// local
/** @param {bigint} v @returns {boolean} */
function xavA64GcConstTagP(v) {
  const tg = (v & 7n);
  return (al_bool((tg === 0n)) || (al_bool((v === 3n)) || al_bool((v === 7n))));
}

/** True when `(and-bm rd rn immr imms)` clears low 3 bits (`1 <= immr <= 61` and `imms < immr`, e.g. `-8` = 61/60). */
// local
/** @param {bigint} immr @param {bigint} imms @returns {boolean} */
function xavA64GcAndbmFixP(immr, imms) {
  return (
    al_bool((immr >= 1n)) &&
    (al_bool((immr <= 61n)) && (al_bool((imms >= 0n)) && al_bool((imms < immr))))
  );
}

/** True when `(ubfm rd rn immr imms)` is a `ubfiz`/`lsl` left-inserting by `64 - immr >= 3` bits (`1 <= immr <= 61`, `0 <= imms < immr`). */
// local
/** @param {bigint} immr @param {bigint} imms @returns {boolean} */
function xavA64GcUbfmFixP(immr, imms) {
  return (
    al_bool((immr >= 1n)) &&
    (al_bool((immr <= 61n)) && (al_bool((imms >= 0n)) && al_bool((imms < immr))))
  );
}

/** True when `ins` is any AArch64 store instruction recognized by `xav-a64-store-span`. */
// local
/** @param {readonly unknown[]} ins @returns {boolean} */
function xavA64GcStoreP(ins) {
  const [isSt, _b, _lo, _hi] = xavA64StoreSpan(ins);
  return isSt;
}

/** True when `tgt` is a local user function proven non-allocating or a strict-noalloc/trap runtime label. */
// local
/** @param {XaiStrSet} strictNoalloc @param {XaiStrSet} localNogc @returns {boolean} */
function xavA64GcNogcCallP(tgt, strictNoalloc, localNogc) {
  return (
    stringp(tgt)
      ? al_or(
        xavA64TrapLblP(tgt),
        () => (al_bool(strictNoalloc.has(tgt)) || al_bool(localNogc.has(tgt)))
      )
      : null
  );
}

/** Scan instructions `i..n-1` of one AArch64 function for GC-capable call targets: returns `(values gc-p callees)`. */
// local
/** @param {readonly unknown[]} imap @param {bigint} i @param {bigint} n @param {XaiStrSet} known @param {XaiStrSet} sn @param {boolean} gc @param {readonly unknown[]} cs @returns {[boolean, readonly unknown[]]} */
function xavA64GcScanNogc(imap, i, n, known, sn, gc, cs) {
  if ((al_truthy(gc) || (i >= n))) {
    return [gc, cs];
  } else {
    const ins = al_at(imap, i);
    const op = head(ins);
    if (al_eq(op, sym("blr"))) {
      return [true, cs];
    } else if (al_eq(op, sym("bl"))) {
      const tgt = xavI1(ins);
      if ((!stringp(tgt))) {
        return [true, cs];
      } else if ((al_truthy(xavA64TrapLblP(tgt)) || sn.has(tgt))) {
        return xavA64GcScanNogc(imap, al_wrap((i + 1n)), n, known, sn, gc, cs);
      } else if (known.has(tgt)) {
        return xavA64GcScanNogc(imap, al_wrap((i + 1n)), n, known, sn, gc, cons(tgt, cs));
      } else {
        return [true, cs];
      }
    } else if ((al_eq(op, sym("b")) && stringp(xavI1(ins)) && known.has(xavI1(ins)))) {
      return xavA64GcScanNogc(imap, al_wrap((i + 1n)), n, known, sn, gc, cons(xavI1(ins), cs));
    } else {
      return xavA64GcScanNogc(imap, al_wrap((i + 1n)), n, known, sn, gc, cs);
    }
  }
}

/** Collect known function name set from AArch64 `mir-fns`. */
// local
/** @param {readonly unknown[]} fents @param {XaiStrSet} acc @returns {XaiStrSet} */
function xavA64GcKnownSet(fents, acc) {
  if ((fents === null)) {
    return acc;
  } else {
    const fe = head(fents);
    return xavA64GcKnownSet(tail(fents), ((pairp(fe) && stringp(nth(0n, fe))) ? mapPut(acc, nth(0n, fe), true) : acc));
  }
}

/** Record reverse call edge `callee -> caller` for each callee in `cs`. */
// local
/** @param {readonly unknown[]} cs @param {string} caller @param {ReadonlyMap<unknown, unknown>} rev @returns {ReadonlyMap<unknown, unknown>} */
function xavA64GcRevAdd(cs, caller, rev) {
  if ((cs === null)) {
    return rev;
  } else {
    return xavA64GcRevAdd(tail(cs), caller, mapPut(rev, head(cs), cons(caller, al_map_get_or(rev, head(cs), null))));
  }
}

/** Seed GC-capable function worklist and reverse call graph over `mir-fns`. */
// local
/** @param {readonly unknown[]} fents @param {ReadonlyMap<unknown, unknown>} cfgm @param {XaiStrSet} known @param {XaiStrSet} sn @param {readonly unknown[]} wl @param {ReadonlyMap<unknown, unknown>} rev @returns {[readonly unknown[], ReadonlyMap<unknown, unknown>]} */
function xavA64GcSeedNogc(fents, cfgm, known, sn, wl, rev) {
  if ((fents === null)) {
    return [wl, rev];
  } else {
    const fe = head(fents);
    const nm = ((pairp(fe) && stringp(nth(0n, fe))) ? nth(0n, fe) : "");
    if (al_equal(nm, "")) {
      return xavA64GcSeedNogc(tail(fents), cfgm, known, sn, wl, rev);
    } else {
      const c = al_map_get_or(cfgm, nm, null);
      const imap = (pairp(c) ? nth(0n, c) : vec(...(nth(4n, fe))));
      const [gc, cs] = xavA64GcScanNogc(imap, 0n, al_len(imap), known, sn, null, null);
      return xavA64GcSeedNogc(tail(fents), cfgm, known, sn, (al_truthy(gc) ? cons(nm, wl) : wl), xavA64GcRevAdd(cs, nm, rev));
    }
  }
}

/** Backward BFS closing GC-capable functions over `rev`. */
// local
/** @param {readonly unknown[]} wl @param {ReadonlyMap<unknown, unknown>} rev @param {XaiStrSet} gcs @returns {XaiStrSet} */
function xavA64GcClose(wl, rev, gcs) {
  if ((wl === null)) {
    return gcs;
  } else if (gcs.has(head(wl))) {
    return xavA64GcClose(tail(wl), rev, gcs);
  } else {
    return xavA64GcClose(append(al_map_get_or(rev, head(wl), null), tail(wl)), rev, mapPut(gcs, head(wl), true));
  }
}

/** Compute complement of `gcs` over `known` (all proven local `nogc` sibling functions). */
// local
/** @param {readonly unknown[]} ks @param {XaiStrSet} gcs @param {XaiStrSet} acc @returns {XaiStrSet} */
function xavA64GcComp(ks, gcs, acc) {
  if ((ks === null)) {
    return acc;
  } else {
    return xavA64GcComp(tail(ks), gcs, (gcs.has(head(ks)) ? acc : mapPut(acc, head(ks), true)));
  }
}

/** Inter-procedural local `nogc` function set over `mir-fns`. */
// local
/** @param {readonly unknown[]} fents @param {ReadonlyMap<unknown, unknown>} cfgm @param {XaiStrSet} sn @returns {XaiStrSet} */
function xavA64GcLocalNogc(fents, cfgm, sn) {
  const known = xavA64GcKnownSet(fents, new Map());
  const [wl, rev] = xavA64GcSeedNogc(fents, cfgm, known, sn, null, new Map());
  return xavA64GcComp(mapKeys(known), xavA64GcClose(wl, rev, new Map()), new Map());
}

/** Initialize uninitialized counted GC slots `[-8*(hn+1), -16]` to `0` (`uninit`) where not yet present in `sl`. */
// local
/** @param {bigint} w @param {bigint} lo @param {XaiIntIntMap} sl @returns {XaiIntIntMap} */
function xavA64GcInitSlots(w, lo, sl) {
  if ((w < lo)) {
    return sl;
  } else {
    return xavA64GcInitSlots(al_wrap((w - 8n)), lo, (sl.has(w) ? sl : mapPut(sl, w, 0n)));
  }
}

/** Set 8-byte slots covering `[lo, hi)` to kind `k` in `sl`. */
// local
/** @param {bigint} w @param {bigint} hi @param {bigint} k @param {XaiIntIntMap} sl @returns {XaiIntIntMap} */
function xavA64GcSetSpan(w, hi, k, sl) {
  if ((w >= hi)) {
    return sl;
  } else {
    return xavA64GcSetSpan(al_wrap((w + 8n)), hi, k, mapPut(sl, w, k));
  }
}

/** Check whether every counted GC slot in `[-8*(hn+1), -16]` holds `1` (`tagged`), `3` (`pfix`), or `4` (`fixvec`), returning bad offset or `0`. */
// local
/** @param {bigint} w @param {bigint} lo @param {XaiIntIntMap} sl @returns {bigint} */
function xavA64GcBadSlot(w, lo, sl) {
  if ((w < lo)) {
    return 0n;
  } else if (al_truthy((() => {
    const k = al_map_get_or(sl, w, 0n);
    return (al_bool((!(k === 1n))) && (al_bool((!(k === 3n))) && al_bool((!(k === 4n)))));
  })())) {
    return w;
  } else {
    return xavA64GcBadSlot(al_wrap((w - 8n)), lo, sl);
  }
}

/** Check R4 callee-saved root save rule for `x19..x22`: returns bad reg `19..22` or `-1`. */
// local
/** @param {bigint} r @param {bigint} cd @param {XaiIntIntMap} csl @param {bigint} lo @returns {bigint} */
function xavA64GcBadCsroot(r, cd, csl, lo) {
  if ((r > 22n)) {
    return -1n;
  } else if (((cd & xavBit(al_wrap((r - 19n)))) === 0n)) {
    return xavA64GcBadCsroot(al_wrap((r + 1n)), cd, csl, lo);
  } else {
    const w = al_map_get_or(csl, r, 0n);
    if (((w <= -16n) && (w >= lo) && ((w & 7n) === 0n))) {
      return xavA64GcBadCsroot(al_wrap((r + 1n)), cd, csl, lo);
    } else {
      return r;
    }
  }
}

/** Check R1 callee-saved GC root regs `x19..x22` are tagged (not raw): returns bad reg `19..22` or `-1`. */
// local
/** @param {bigint} r @param {bigint} rr @returns {bigint} */
function xavA64GcBadRootreg(r, rr) {
  if ((r > 22n)) {
    return -1n;
  } else if ((!((rr & xavBit(r)) === 0n))) {
    return r;
  } else {
    return xavA64GcBadRootreg(al_wrap((r + 1n)), rr);
  }
}

/** Merge two `slot-st` entries (`0`=uninit, `1`=tagged, `2`=raw, `3`=pfix, `4`=fixvec): raw > uninit > tagged > pfix/fixvec. */
// local
/** @param {bigint} a @param {bigint} b @returns {bigint} */
function xavA64GcSlotJoin(a, b) {
  if (((a === 2n) || (b === 2n))) {
    return 2n;
  } else if (((a === 0n) || (b === 0n))) {
    return 0n;
  } else if (((a === 3n) && (b === 3n))) {
    return 3n;
  } else if (((a === 4n) && (b === 4n))) {
    return 4n;
  } else {
    return 1n;
  }
}

/** Merge two `slot-st` maps across all keys in `ks`. */
// local
/** @param {readonly unknown[]} ks @param {XaiIntIntMap} a @param {XaiIntIntMap} b @param {XaiIntIntMap} acc @returns {XaiIntIntMap} */
function xavA64GcSmapJoin(ks, a, b, acc) {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    return xavA64GcSmapJoin(tail(ks), a, b, mapPut(acc, k, xavA64GcSlotJoin(al_map_get_or(a, k, 0n), al_map_get_or(b, k, 0n))));
  }
}

/** Intersect two exact-constant or `cs-slot` maps (keep only keys equal on both paths). */
// local
/** @param {readonly unknown[]} ks @param {XaiIntIntMap} a @param {XaiIntIntMap} b @param {XaiIntIntMap} acc @returns {XaiIntIntMap} */
function xavA64GcImapInter(ks, a, b, acc) {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    return xavA64GcImapInter(tail(ks), a, b, (
      (b.has(k) && ((a.get(k) ?? null) === (b.get(k) ?? null)))
        ? mapPut(acc, k, (a.get(k) ?? null))
        : acc
    ));
  }
}

/** Merge two AArch64 GC-root states at a CFG join. */
// local
/** @param {readonly unknown[]} a @param {readonly unknown[]} b @returns {readonly unknown[]} */
function xavA64GcMerge(a, b) {
  const ha = al_at(a, 3n);
  const hb = al_at(b, 3n);
  const hn = ((ha === hb) ? ha : (((ha >= 0n) && (hb >= 0n)) ? ((ha < hb) ? ha : hb) : -1n));
  const sa = al_at(a, 8n);
  const sb = al_at(b, 8n);
  const s0 = xavA64GcSmapJoin(mapKeys(sa), sa, sb, new Map());
  const sl = xavA64GcSmapJoin(mapKeys(sb), sa, sb, s0);
  return xavA64GcMk(al_at(a, 0n), (al_truthy(al_at(a, 1n)) ? al_at(b, 1n) : null), al_at(a, 2n), hn, (al_at(a, 4n) | al_at(b, 4n)), (al_at(a, 5n) | al_at(b, 5n)), (al_at(a, 6n) & al_at(b, 6n)), (al_at(a, 7n) & al_at(b, 7n)), sl, xavA64GcImapInter(mapKeys(al_at(a, 9n)), al_at(a, 9n), al_at(b, 9n), new Map()), (al_at(a, 10n) | al_at(b, 10n)), xavA64GcImapInter(mapKeys(al_at(a, 11n)), al_at(a, 11n), al_at(b, 11n), new Map()), (((al_at(a, 12n) === al_at(b, 12n)) && (al_at(a, 13n) === al_at(b, 13n))) ? al_at(a, 12n) : 0n), (((al_at(a, 12n) === al_at(b, 12n)) && (al_at(a, 13n) === al_at(b, 13n))) ? al_at(a, 13n) : -2n), (al_at(a, 14n) & al_at(b, 14n)), xavA64GcOmInter(mapKeys(al_at(a, 15n)), al_at(a, 15n), al_at(b, 15n), new Map()));
}

/** Equality test for two `xai-int-int-map` maps on `ks`. */
// local
/** @param {readonly unknown[]} ks @param {XaiIntIntMap} a @param {XaiIntIntMap} b @returns {boolean} */
function xavA64GcImapEqP(ks, a, b) {
  if ((ks === null)) {
    return true;
  } else if ((b.has(head(ks)) && ((a.get(head(ks)) ?? null) === (b.get(head(ks)) ?? null)))) {
    return xavA64GcImapEqP(tail(ks), a, b);
  } else {
    return null;
  }
}

/** Exact equality of two AArch64 GC-root abstract states. */
// local
/** @param {readonly unknown[]} a @param {readonly unknown[]} b @returns {boolean} */
function xavA64GcStEqP(a, b) {
  return (
    (al_at(a, 0n) === al_at(b, 0n))
      ? (
        al_eq(al_at(a, 1n), al_at(b, 1n))
          ? (
            (al_at(a, 2n) === al_at(b, 2n))
              ? (
                (al_at(a, 3n) === al_at(b, 3n))
                  ? (
                    (al_at(a, 4n) === al_at(b, 4n))
                      ? (
                        (al_at(a, 5n) === al_at(b, 5n))
                          ? (
                            (al_at(a, 6n) === al_at(b, 6n))
                              ? (
                                (al_at(a, 7n) === al_at(b, 7n))
                                  ? (
                                    (al_at(a, 10n) === al_at(b, 10n))
                                      ? (
                                        (al_at(a, 12n) === al_at(b, 12n))
                                          ? (
                                            (al_at(a, 13n) === al_at(b, 13n))
                                              ? (
                                                (al_at(a, 14n) === al_at(b, 14n))
                                                  ? (
                                                    (al_len(al_at(a, 8n)) === al_len(al_at(b, 8n)))
                                                      ? (
                                                        al_truthy(xavA64GcImapEqP(mapKeys(al_at(a, 8n)), al_at(a, 8n), al_at(b, 8n)))
                                                          ? (
                                                            (al_len(al_at(a, 9n)) === al_len(al_at(b, 9n)))
                                                              ? (
                                                                al_truthy(xavA64GcImapEqP(mapKeys(al_at(a, 9n)), al_at(a, 9n), al_at(b, 9n)))
                                                                  ? (
                                                                    (al_len(al_at(a, 11n)) === al_len(al_at(b, 11n)))
                                                                      ? (
                                                                        al_truthy(xavA64GcImapEqP(mapKeys(al_at(a, 11n)), al_at(a, 11n), al_at(b, 11n)))
                                                                          ? (
                                                                            (al_len(al_at(a, 15n)) === al_len(al_at(b, 15n)))
                                                                              ? xavA64GcImapEqP(mapKeys(al_at(a, 15n)), al_at(a, 15n), al_at(b, 15n))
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
 * Resolve stack base GPR `base` to `(values is-fp-rel x29-rel-off)` when `framed`, tracking `x29`, `sp`, and
 * far-offset scratch `x17`/`x16` materialized by `sub-i`/`add-i` from `x29` (recorded in `orrm` key `base + 64`).
 */
// local
/** @param {bigint} base @param {readonly unknown[]} st @returns {[boolean, bigint]} */
function xavA64GcFpBase(base, st) {
  if ((!(al_truthy(al_at(st, 1n))))) {
    return [null, 0n];
  } else if ((base === 29n)) {
    return [true, 0n];
  } else if ((base === 31n)) {
    return [true, al_wrap((al_at(st, 0n) - al_at(st, 2n)))];
  } else if (((base >= 0n) && (base < 31n) && (al_at(st, 15n)).has(al_wrap((base + 64n))))) {
    return [true, ((al_at(st, 15n)).get(al_wrap((base + 64n))) ?? null)];
  } else {
    return [null, 0n];
  }
}

/** Update `cs-slot` if an unmodified callee-saved root `rs` (`19..22`) is stored at `x29`-relative offset `w`. */
// local
/** @param {bigint} rs @param {bigint} w @param {bigint} cd @param {XaiIntIntMap} csl @returns {XaiIntIntMap} */
function xavA64GcRecCsroot(rs, w, cd, csl) {
  if (((rs >= 19n) && (rs <= 22n) && ((cd & xavBit(al_wrap((rs - 19n)))) === 0n) && (!csl.has(rs)))) {
    return mapPut(csl, rs, w);
  } else {
    return csl;
  }
}

/** Invalidate any `cs-slot` entry whose saved offset overlaps `[lo, hi)`. */
// local
/** @param {readonly unknown[]} ks @param {XaiIntIntMap} csl @param {bigint} lo @param {bigint} hi @returns {XaiIntIntMap} */
function xavA64GcInvalCs(ks, csl, lo, hi) {
  if ((ks === null)) {
    return csl;
  } else {
    const r = head(ks);
    const w = (csl.get(r) ?? null);
    return xavA64GcInvalCs(tail(ks), (((w < hi) && (al_wrap((w + 8n)) > lo)) ? mapDel(csl, r) : csl), lo, hi);
  }
}

/** Compute post-call `xav-a64-gc-mk` state after checking R1/R4 at a `bl`/`blr` instruction `ins`. */
// local
/** @param {readonly unknown[]} ins @param {readonly unknown[]} st @param {bigint} metaNgc @param {XaiStrSet} sn @param {XaiStrSet} ln @param {XaiStrIntMap} lf @param {string} fnName @param {bigint} idx @returns {[boolean, readonly unknown[], string]} */
function xavA64GcStepCall(ins, st, metaNgc, sn, ln, lf, fnName, idx) {
  const op = head(ins);
  const tgt = (al_eq(op, sym("bl")) ? xavI1(ins) : null);
  const isGc = al_bool((!(al_eq(op, sym("bl")) && al_truthy(xavA64GcNogcCallP(tgt, sn, ln)))));
  const fr = al_at(st, 1n);
  const hn = al_at(st, 3n);
  const rr = al_at(st, 4n);
  const sl = al_at(st, 8n);
  const cd = al_at(st, 10n);
  const csl = al_at(st, 11n);
  const needHdr = (al_bool((metaNgc > 0n)) || al_bool((hn >= 0n)));
  const gcLo = ((hn > 0n) ? al_wrap((-8n * al_wrap((hn + 1n)))) : 0n);
  const spRel = al_wrap((al_at(st, 0n) - al_at(st, 2n)));
  const badSl = ((al_truthy(isGc) && (hn > 0n)) ? xavA64GcBadSlot(-16n, gcLo, sl) : 0n);
  const badRr = (al_truthy(isGc) ? xavA64GcBadRootreg(19n, rr) : -1n);
  const badCs = (al_truthy(isGc) ? xavA64GcBadCsroot(19n, cd, csl, gcLo) : -1n);
  const tname = (stringp(tgt) ? tgt : "<indirect>");
  if ((al_truthy(isGc) && al_truthy(needHdr) && ((!al_truthy(fr)) || (hn < 0n)))) {
    return [null, st, (fnName + "@" + al_str(idx) + ": R4 violation: GC-capable call " + tname + " without counted frame header [x29-8]")];
  } else if ((al_truthy(isGc) && (metaNgc > 0n) && (hn < metaNgc))) {
    return [null, st, (fnName + "@" + al_str(idx) + ": R4 violation: GC frame header count N=" + al_str(hn) + " < required " + al_str(metaNgc))];
  } else if ((al_truthy(isGc) && (hn > 0n) && (spRel > gcLo))) {
    return [null, st, (fnName + "@" + al_str(idx) + ": R4 violation: GC slot count N=" + al_str(hn) + " exceeds allocated stack sp-fp=" + al_str(spRel))];
  } else if ((!(badSl === 0n))) {
    return [null, st, (fnName + "@" + al_str(idx) + ": R1 violation: raw/uninit value live in GC-root slot [x29" + al_str(badSl) + "] at call " + tname)];
  } else if ((badRr >= 0n)) {
    return [null, st, (fnName + "@" + al_str(idx) + ": R1 violation: raw unboxed value in callee-saved GC root reg x" + al_str(badRr) + " at call " + tname)];
  } else if ((badCs >= 0n)) {
    return [null, st, (fnName + "@" + al_str(idx) + ": R4 violation: modified callee-saved GC root reg x" + al_str(badCs) + " not saved in counted GC slot at call " + tname)];
  } else {
    const isAlloc = (stringp(tgt) && (al_equal(tgt, "rt_alloc") || al_equal(tgt, "rt_alloc_slow")));
    const isF64 = (stringp(tgt) ? xavStrEndsWithP(tgt, "$f64") : null);
    const isUnbox = (stringp(tgt) ? xavRtI64UnboxP(tgt) : null);
    const isMv = (
      al_bool((!al_truthy(isF64))) &&
      (
        al_eq(op, sym("blr")) ||
        (
          al_bool((!stringp(tgt))) ||
          (
            al_bool((!(al_truthy(xavStrStartsWithP(tgt, "rt_"))))) ||
            (
              al_equal(tgt, "rt_call_clo") ||
              (
                al_equal(tgt, "rt_call_clo_vec") ||
                (al_equal(tgt, "rt_b_funcall") || al_equal(tgt, "rt_b_apply"))
              )
            )
          )
        )
      )
    );
    const rr0 = (al_truthy(isMv) ? ((rr & (254n ^ -1n)) | 261888n) : (rr | 262142n));
    const rr1 = xavA64GcBset(rr0, 0n, (al_truthy(isAlloc) ? isAlloc : (al_truthy(isF64) ? isF64 : isUnbox)));
    const nfx1 = (al_at(st, 5n) & (262143n ^ -1n));
    const pfix0 = (al_at(st, 14n) & (262143n ^ -1n));
    const fxvRet = (al_equal(tgt, "rt_b_vec_ref") && al_bool((al_map_get_or(al_at(st, 15n), 600n, 0n) === 1n)));
    const fmask = (
      stringp(tgt)
        ? (((al_truthy(fxvRet) || al_truthy(xavA64GcRtFixRetP(tgt))) ? 1n : 0n) | (al_map_get_or(lf, tgt, 0n) & 255n))
        : 0n
    );
    const pfix1 = (pfix0 | fmask);
    const am1 = (
      al_truthy(isGc)
        ? (al_truthy(isAlloc) ? (xavBit(27n) | 1n) : xavBit(27n))
        : (al_at(st, 6n) & (262143n ^ -1n))
    );
    const mvp = (fmask & 254n);
    const om0 = xavA64GcOmCallKeep(mapKeys(al_at(st, 15n)), al_at(st, 15n), new Map());
    const om1 = ((mvp > 0n) ? mapPut(om0, 129n, mvp) : om0);
    return [true, xavA64GcMk(al_at(st, 0n), fr, al_at(st, 2n), hn, rr1, nfx1, am1, 0n, sl, new Map(), cd, csl, 0n, -2n, pfix1, om1), ""];
  }
}

/** Step a stack store instruction `ins` (via register `base`) on `x29`-relative span `[lo, hi)`, checking R2/R3/R4 and updating `hdr-n`/`slot-st`/`cs-slot`. */
// local
/** @param {readonly unknown[]} ins @param {readonly unknown[]} st @param {bigint} base @param {bigint} lo @param {bigint} hi @param {string} fnName @param {bigint} idx @returns {[boolean, readonly unknown[], string]} */
function xavA64GcStepStkStore(ins, st, base, lo, hi, fnName, idx) {
  const op = head(ins);
  const hn = al_at(st, 3n);
  const rr = al_at(st, 4n);
  const sl = al_at(st, 8n);
  const cs = al_at(st, 9n);
  const cd = al_at(st, 10n);
  const csl = al_at(st, 11n);
  const gcLo = ((hn > 0n) ? al_wrap((-8n * al_wrap((hn + 1n)))) : 0n);
  const hitsGc = (al_bool((hn > 0n)) && (al_bool((lo < -8n)) && al_bool((hi > gcLo))));
  const hitsHdr = (al_bool((hn >= 0n)) && (al_bool((lo < 0n)) && al_bool((hi > -8n))));
  const unaligned = al_bool((!((lo & 7n) === 0n)));
  const isFp = (() => {
    switch (op) {
      case sym("str-d"):
      case sym("stur-d"):
      case sym("str-s"):
      case sym("stur-s"):
      case sym("stp-d-off"):
      {
        return true;
      }
      default:
      {
        return null;
      }
    }
  })();
  const isQ = (() => {
    switch (op) {
      case sym("str-q"):
      case sym("stur-q"):
      case sym("stp-q-off"):
      {
        return true;
      }
      default:
      {
        return null;
      }
    }
  })();
  const isNarrow = (() => {
    switch (op) {
      case sym("str-b"):
      case sym("str-h"):
      case sym("str-w"):
      case sym("stur-b"):
      case sym("stur-h"):
      case sym("stur-w"):
      {
        return true;
      }
      default:
      {
        return null;
      }
    }
  })();
  const vnOk = (
    al_truthy(isQ)
      ? (
        al_eq(op, sym("stp-q-off"))
          ? (
            al_bool((!((al_at(st, 7n) & xavA64Vbit(xavI1(ins))) === 0n))) &&
            al_bool((!((al_at(st, 7n) & xavA64Vbit(xavI2(ins))) === 0n)))
          )
          : al_bool((!((al_at(st, 7n) & xavA64Vbit(xavI1(ins))) === 0n)))
      )
      : null
  );
  if ((al_truthy(unaligned) && (al_truthy(hitsGc) || al_truthy(hitsHdr)))) {
    return [null, st, (fnName + "@" + al_str(idx) + ": R2/R3 violation: unaligned store (" + al_str(op) + ") overlaps GC-root or header slots")];
  } else if ((al_truthy(hitsGc) && (al_truthy(isFp) || al_truthy(isNarrow)))) {
    return [null, st, (fnName + "@" + al_str(idx) + ": R2 violation: unboxed float/narrow write (" + al_str(op) + ") overlaps GC-root slots")];
  } else if ((al_truthy(hitsGc) && al_truthy(isQ) && (!al_truthy(vnOk)))) {
    return [null, st, (fnName + "@" + al_str(idx) + ": R2 violation: unboxed SIMD write (" + al_str(op) + ") overlaps GC-root slots")];
  } else if ((al_truthy(hitsHdr) && (al_truthy(isFp) || al_truthy(isQ) || al_truthy(isNarrow)))) {
    return [null, st, (fnName + "@" + al_str(idx) + ": R3/R4 violation: non-64-bit/FP write corrupts GC frame header [x29-8]")];
  } else if ((al_truthy(isQ) || al_truthy(isFp) || al_truthy(isNarrow) || al_truthy(unaligned))) {
    const sl1 = xavA64GcSetSpan(xavAlignDown8(lo), hi, (((!al_truthy(unaligned)) && al_truthy(vnOk)) ? 1n : 2n), sl);
    const csl1 = xavA64GcInvalCs(mapKeys(csl), csl, lo, hi);
    const om1 = xavA64GcOrrmKillStk(mapKeys(al_at(st, 15n)), al_at(st, 15n), lo, hi);
    return [true, xavA64GcMk(al_at(st, 0n), al_at(st, 1n), al_at(st, 2n), hn, rr, al_at(st, 5n), al_at(st, 6n), al_at(st, 7n), sl1, cs, cd, csl1, al_at(st, 12n), al_at(st, 13n), al_at(st, 14n), om1), ""];
  } else if (al_eq(op, sym("stp-off"))) {
    const r0 = xavI1(ins);
    const r1 = xavI2(ins);
    const pf = al_at(st, 14n);
    const omIn = al_at(st, 15n);
    const k0 = (al_truthy(xavA64GcRegPfixP(r0, pf)) ? 3n : (((r0 >= 0n) && (r0 < 31n) && (al_map_get_or(omIn, al_wrap((600n + r0)), 0n) === 1n)) ? 4n : (al_truthy(xavA64GcRegTagP(r0, rr)) ? 1n : 2n)));
    const k1 = (al_truthy(xavA64GcRegPfixP(r1, pf)) ? 3n : (((r1 >= 0n) && (r1 < 31n) && (al_map_get_or(omIn, al_wrap((600n + r1)), 0n) === 1n)) ? 4n : (al_truthy(xavA64GcRegTagP(r1, rr)) ? 1n : 2n)));
    const hdrAt1 = (al_bool((al_wrap((lo + 8n)) === -8n)) && (al_bool((base === 29n)) || al_bool((hn >= 0n))));
    const hconst = (al_truthy(hdrAt1) ? ((r1 === 31n) ? 0n : (cs.has(r1) ? (cs.get(r1) ?? null) : -2n)) : -1n);
    const badHdr = (
      al_truthy(hdrAt1)
        ? (
          (al_bool((hn >= 0n)) || (al_bool((hconst >= 0n)) && al_bool((hconst > 65535n)))) &&
          (al_bool((hconst < 0n)) || al_bool((hconst > 65535n)))
        )
        : null
    );
    const nhn = ((al_truthy(hdrAt1) && (hconst >= 0n) && (hconst <= 65535n)) ? hconst : hn);
    if (al_truthy(badHdr)) {
      return [null, st, (fnName + "@" + al_str(idx) + ": R3/R4 violation: non-constant or invalid GC frame header store to [x29-8]")];
    } else {
      const csl0 = xavA64GcInvalCs(mapKeys(csl), csl, lo, hi);
      const csl1 = xavA64GcRecCsroot(r0, lo, cd, csl0);
      const csl2 = (
        (al_truthy(hdrAt1) && (nhn >= 0n))
          ? csl1
          : xavA64GcRecCsroot(r1, al_wrap((lo + 8n)), cd, csl1)
      );
      const sl0 = (
        (al_truthy(hdrAt1) && (nhn > 0n))
          ? xavA64GcInitSlots(-16n, al_wrap((-8n * al_wrap((nhn + 1n)))), sl)
          : sl
      );
      const sl1 = mapPut(sl0, lo, k0);
      const sl2 = ((al_truthy(hdrAt1) && (nhn >= 0n)) ? sl1 : mapPut(sl1, al_wrap((lo + 8n)), k1));
      const om0 = xavA64GcOrrmKillStk(mapKeys(al_at(st, 15n)), al_at(st, 15n), lo, hi);
      const om1 = (
        ((r0 >= 0n) && (r0 < 31n) && (lo <= -16n) && (!(r0 === r1)))
          ? mapPut(om0, al_wrap((r0 + 512n)), lo)
          : om0
      );
      const om2 = (
        ((!(al_truthy(hdrAt1) && (nhn >= 0n))) &&
          (r1 >= 0n) &&
          (r1 < 31n) &&
          (al_wrap((lo + 8n)) <= -16n))
          ? mapPut(om1, al_wrap((r1 + 512n)), al_wrap((lo + 8n)))
          : om1
      );
      return [true, xavA64GcMk(al_at(st, 0n), al_at(st, 1n), al_at(st, 2n), nhn, rr, al_at(st, 5n), al_at(st, 6n), al_at(st, 7n), sl2, cs, cd, csl2, al_at(st, 12n), al_at(st, 13n), al_at(st, 14n), om2), ""];
    }
  } else {
    const rs = xavI1(ins);
    const pf = al_at(st, 14n);
    const omIn = al_at(st, 15n);
    const ks = (al_truthy(xavA64GcRegPfixP(rs, pf)) ? 3n : (((rs >= 0n) && (rs < 31n) && (al_map_get_or(omIn, al_wrap((600n + rs)), 0n) === 1n)) ? 4n : (al_truthy(xavA64GcRegTagP(rs, rr)) ? 1n : 2n)));
    const isHdr = (al_bool((lo === -8n)) && (al_bool((base === 29n)) || al_bool((hn >= 0n))));
    const hconst = (al_truthy(isHdr) ? ((rs === 31n) ? 0n : (cs.has(rs) ? (cs.get(rs) ?? null) : -2n)) : -1n);
    const badHdr = (
      al_truthy(isHdr)
        ? (
          (al_bool((hn >= 0n)) || (al_bool((hconst >= 0n)) && al_bool((hconst > 65535n)))) &&
          (al_bool((hconst < 0n)) || al_bool((hconst > 65535n)))
        )
        : null
    );
    const nhn = ((al_truthy(isHdr) && (hconst >= 0n) && (hconst <= 65535n)) ? hconst : hn);
    if (al_truthy(badHdr)) {
      return [null, st, (fnName + "@" + al_str(idx) + ": R3/R4 violation: non-constant or invalid GC frame header store to [x29-8]")];
    } else {
      const csl0 = xavA64GcInvalCs(mapKeys(csl), csl, lo, hi);
      const csl1 = ((al_truthy(isHdr) && (nhn >= 0n)) ? csl0 : xavA64GcRecCsroot(rs, lo, cd, csl0));
      const sl0 = (
        (al_truthy(isHdr) && (nhn > 0n))
          ? xavA64GcInitSlots(-16n, al_wrap((-8n * al_wrap((nhn + 1n)))), sl)
          : sl
      );
      const sl1 = ((al_truthy(isHdr) && (nhn >= 0n)) ? sl0 : mapPut(sl0, lo, ks));
      const om0 = xavA64GcOrrmKillStk(mapKeys(al_at(st, 15n)), al_at(st, 15n), lo, hi);
      const om1 = (
        ((!(al_truthy(isHdr) && (nhn >= 0n))) && (rs >= 0n) && (rs < 31n) && (lo <= -16n))
          ? mapPut(om0, al_wrap((rs + 512n)), lo)
          : om0
      );
      return [true, xavA64GcMk(al_at(st, 0n), al_at(st, 1n), al_at(st, 2n), nhn, rr, al_at(st, 5n), al_at(st, 6n), al_at(st, 7n), sl1, cs, cd, csl1, al_at(st, 12n), al_at(st, 13n), al_at(st, 14n), om1), ""];
    }
  }
}

/**
 * Invalidate ALL stack-slot copy aliases (`om[512..542]`) on any non-FP-tracked memory store (defense-in-depth).
 * Invalidate all stack-slot copy aliases (`om[512+r]`) and slot tag-tests (`om[800+r]`, `om[850]`).
 */
// local
/** @param {readonly unknown[]} ks @param {XaiIntIntMap} om @returns {XaiIntIntMap} */
function xavA64GcOrrmKillAllStk(ks, om) {
  if ((ks === null)) {
    return om;
  } else {
    const k = head(ks);
    return xavA64GcOrrmKillAllStk(tail(ks), (
      (((k >= 512n) && (k < 543n)) || ((k >= 800n) && (k < 831n)) || (k === 850n))
        ? mapDel(om, k)
        : om
    ));
  }
}

/** Invalidate any stack-slot copy alias (`om[512+r]`) or slot tag-test (`om[800+r]`, `om[850]`) overlapping `[lo, hi)`. */
// local
/** @param {readonly unknown[]} ks @param {XaiIntIntMap} om @param {bigint} lo @param {bigint} hi @returns {XaiIntIntMap} */
function xavA64GcOrrmKillStk(ks, om, lo, hi) {
  if ((ks === null)) {
    return om;
  } else {
    const k = head(ks);
    const w = (om.get(k) ?? null);
    const hit = (
      (
        (al_bool((k >= 512n)) && al_bool((k < 543n))) ||
        ((al_bool((k >= 800n)) && al_bool((k < 831n))) || al_bool((k === 850n)))
      ) &&
      (al_bool((w < hi)) && al_bool((al_wrap((w + 8n)) > lo)))
    );
    return xavA64GcOrrmKillStk(tail(ks), (al_truthy(hit) ? mapDel(om, k) : om), lo, hi);
  }
}

/**
 * Apply a GPR write of destination `rd` with `(is-tag is-nfx is-pfix is-alloc cval cfxm cinv)` to `st`.
 * When `cfxm == 0` and `cinv == -2` (no new tag-test produced), preserve an existing GPR-held tag-test (`st[13] >= 0`)
 * if `rd` overwrites neither the tested tag register `st[13]` nor any source register in `st[12]`; clears stale NZCV
 * flags (`st[13] < 0`) even when `rd == 31` (`xzr`, e.g. flag-setting `adds`/`subs` targeting `xzr`).
 */
// local
/** @param {readonly unknown[]} st @param {bigint} rd @param {boolean} isTag @param {boolean} isNfx @param {boolean} isPfix @param {boolean} isAlloc @param {unknown} cval @param {bigint} cfxm @param {bigint} cinv @returns {readonly unknown[]} */
function xavA64GcUpdGpr(st, rd, isTag, isNfx, isPfix, isAlloc, cval, cfxm, cinv) {
  if (((rd < 0n) || (rd >= 31n))) {
    if (((cinv === -2n) && (al_at(st, 13n) < 0n) && (!(al_at(st, 12n) === 0n)))) {
      return xavA64GcMk(al_at(st, 0n), al_at(st, 1n), al_at(st, 2n), al_at(st, 3n), al_at(st, 4n), al_at(st, 5n), al_at(st, 6n), al_at(st, 7n), al_at(st, 8n), al_at(st, 9n), al_at(st, 10n), al_at(st, 11n), 0n, -2n, al_at(st, 14n), al_at(st, 15n));
    } else {
      return st;
    }
  } else {
    const rr = xavA64GcBset(al_at(st, 4n), rd, al_bool((!al_truthy(isTag))));
    const nfx = xavA64GcBset(al_at(st, 5n), rd, (al_truthy(isTag) ? isNfx : null));
    const pfix = xavA64GcBset(al_at(st, 14n), rd, (al_truthy(isTag) ? isPfix : null));
    const am = xavA64GcBset(al_at(st, 6n), rd, isAlloc);
    const cs = (al_truthy(fixnump(cval)) ? mapPut(al_at(st, 9n), rd, cval) : mapDel(al_at(st, 9n), rd));
    const cd = (((rd >= 19n) && (rd <= 22n)) ? (al_at(st, 10n) | xavBit(al_wrap((rd - 19n)))) : al_at(st, 10n));
    const om = xavA64GcOrrmKill(mapKeys(al_at(st, 15n)), al_at(st, 15n), xavBit(rd));
    const keepGprCi = (
      al_bool((cfxm === 0n)) &&
      (
        al_bool((cinv === -2n)) &&
        (
          al_bool((al_at(st, 13n) >= 0n)) &&
          (al_bool((!(rd === al_at(st, 13n)))) && al_bool(((al_at(st, 12n) & xavBit(rd)) === 0n)))
        )
      )
    );
    const ncfxm = (al_truthy(keepGprCi) ? al_at(st, 12n) : cfxm);
    const ncinv = (al_truthy(keepGprCi) ? al_at(st, 13n) : cinv);
    return xavA64GcMk(al_at(st, 0n), al_at(st, 1n), al_at(st, 2n), al_at(st, 3n), rr, nfx, am, al_at(st, 7n), al_at(st, 8n), cs, cd, al_at(st, 11n), ncfxm, ncinv, pfix, om);
  }
}

/** Step `ldr-x`/`ldur-x` GPR load updates for AArch64 R1-R4 verification (FP slot, TCB extra-arg, and quote-fixvec tracking). */
// local
/** @param {readonly unknown[]} ins @param {readonly unknown[]} st0 @returns {readonly unknown[]} */
function xavA64GcStepLdx(ins, st0) {
  const rd = xavI1(ins);
  const base = xavI2(ins);
  const off = xavA64LoadOff(ins);
  const om = al_at(st0, 15n);
  if ((!(al_truthy(fixnump(rd)) && al_truthy(fixnump(base))))) {
    return st0;
  } else {
    const [isFp, boff] = xavA64GcFpBase(base, st0);
    const w = al_wrap((boff + off));
    const sk = ((al_truthy(isFp) && (w < 16n)) ? al_map_get_or(al_at(st0, 8n), w, 2n) : 1n);
    const tagP = (al_truthy(isFp) ? ((w >= 16n) ? true : (al_bool((sk === 1n)) || (al_bool((sk === 3n)) || al_bool((sk === 4n))))) : ((base === 28n) ? (
      (al_bool((off >= 232n)) && al_bool((off < 264n))) ||
      (al_bool((off >= 512n)) && al_bool((off < 8704n)))
    ) : true));
    const pfP = al_or(
      (al_truthy(isFp) ? (al_bool((w < 16n)) && al_bool((sk === 3n))) : null),
      () => (
        ((!al_truthy(isFp)) &&
          (!(base === 28n)) &&
          (off === 11n) &&
          (base >= 0n) &&
          (base < 31n) &&
          (al_map_get_or(om, al_wrap((600n + base)), 0n) === 3n))
          ? true
          : (
            (base === 28n)
              ? (
                (off >= 512n)
                  ? (
                    (off < 928n)
                      ? (
                        ((off & 7n) === 0n)
                          ? (() => {
                            const ek = (al_wrap((off - 512n)) >> 3n);
                            const em = al_map_get_or(om, 128n, 0n);
                            return (al_bool((ek < 52n)) && al_bool((!((em & xavBit(ek)) === 0n))));
                          })()
                          : null
                      )
                      : null
                  )
                  : null
              )
              : null
          )
      )
    );
    const s1 = xavA64GcUpdGpr(st0, rd, tagP, null, pfP, null, null, 0n, -2n);
    const s2 = ((al_truthy(isFp) && (w < 16n) && (sk === 4n) && (rd >= 0n) && (rd < 31n)) ? mapPut(s1, 15n, mapPut(al_at(s1, 15n), al_wrap((600n + rd)), 1n)) : (((!al_truthy(isFp)) &&
      (!(base === 28n)) &&
      (off === 3n) &&
      (base >= 0n) &&
      (base < 31n) &&
      (al_map_get_or(om, al_wrap((600n + base)), 0n) === 1n) &&
      (rd >= 0n) &&
      (rd < 31n) &&
      (!(rd === base))) ? mapPut(s1, 15n, mapPut(al_at(s1, 15n), al_wrap((600n + rd)), al_wrap((10n + base)))) : s1));
    if ((al_truthy(isFp) && (w <= -16n) && ((w & 7n) === 0n) && (rd >= 0n) && (rd < 31n))) {
      return mapPut(s2, 15n, mapPut(al_at(s2, 15n), al_wrap((rd + 512n)), w));
    } else {
      return s2;
    }
  }
}

/** Step arithmetic/bitwise/load GPR updates for AArch64 R1-R4 verification (companion of `xav-a64-gc-step-gpr`). */
// local
/** @param {readonly unknown[]} ins @param {readonly unknown[]} st0 @returns {readonly unknown[]} */
function xavA64GcStepGprAlu(ins, st0) {
  const op = head(ins);
  const rr = al_at(st0, 4n);
  const nfx = al_at(st0, 5n);
  const am = al_at(st0, 6n);
  const cs = al_at(st0, 9n);
  const pfix = al_at(st0, 14n);
  const om = al_at(st0, 15n);
  if ((al_eq(op, sym("and-r-lsl")) || al_eq(op, sym("and-r-lsr")) || al_eq(op, sym("and-r-asr")))) {
    const rd = xavI1(ins);
    const rn = xavI2(ins);
    const rm = xavI3(ins);
    const sh = xavI4(ins);
    if ((!(al_truthy(fixnump(rd)) &&
      al_truthy(fixnump(rn)) &&
      al_truthy(fixnump(rm)) &&
      al_truthy(fixnump(sh))))) {
      return st0;
    } else {
      const isPf = al_or(
        xavA64GcRegPfixP(rn, pfix),
        () => (al_eq(op, sym("and-r-lsl")) ? ((sh >= 3n) ? true : xavA64GcRegPfixP(rm, pfix)) : null)
      );
      return xavA64GcUpdGpr(st0, rd, isPf, null, isPf, null, null, 0n, -2n);
    }
  } else if ((al_eq(op, sym("orr-r-lsl")) ||
    al_eq(op, sym("eor-r-lsl")) ||
    al_eq(op, sym("add-r-lsl")) ||
    al_eq(op, sym("sub-r-lsl")))) {
    const rd = xavI1(ins);
    const rn = xavI2(ins);
    const rm = xavI3(ins);
    const sh = xavI4(ins);
    if ((!(al_truthy(fixnump(rd)) &&
      al_truthy(fixnump(rn)) &&
      al_truthy(fixnump(rm)) &&
      al_truthy(fixnump(sh))))) {
      return st0;
    } else {
      const isPf = (
        al_truthy(xavA64GcRegPfixP(rn, pfix))
          ? ((sh >= 3n) ? true : xavA64GcRegPfixP(rm, pfix))
          : null
      );
      return xavA64GcUpdGpr(st0, rd, isPf, null, isPf, null, null, 0n, -2n);
    }
  } else if ((al_eq(op, sym("bic-r")) ||
    al_eq(op, sym("bic-r-lsl")) ||
    al_eq(op, sym("bic-r-lsr")) ||
    al_eq(op, sym("bic-r-asr")))) {
    const rd = xavI1(ins);
    const rn = xavI2(ins);
    if ((!(al_truthy(fixnump(rd)) && al_truthy(fixnump(rn))))) {
      return st0;
    } else {
      const isPf = xavA64GcRegPfixP(rn, pfix);
      return xavA64GcUpdGpr(st0, rd, isPf, null, isPf, null, null, 0n, -2n);
    }
  } else if ((al_eq(op, sym("madd")) || al_eq(op, sym("msub")))) {
    const rd = xavI1(ins);
    const rn = xavI2(ins);
    const rm = xavI3(ins);
    const ra = xavI4(ins);
    if ((!(al_truthy(fixnump(rd)) &&
      al_truthy(fixnump(rn)) &&
      al_truthy(fixnump(rm)) &&
      al_truthy(fixnump(ra))))) {
      return st0;
    } else {
      const isPf = (
        al_truthy(xavA64GcRegPfixP(ra, pfix))
          ? al_or(xavA64GcRegPfixP(rn, pfix), () => xavA64GcRegPfixP(rm, pfix))
          : null
      );
      return xavA64GcUpdGpr(st0, rd, isPf, null, isPf, null, null, 0n, -2n);
    }
  } else if (al_eq(op, sym("lslv"))) {
    const rd = xavI1(ins);
    const rn = xavI2(ins);
    if ((!(al_truthy(fixnump(rd)) && al_truthy(fixnump(rn))))) {
      return st0;
    } else {
      const isPf = xavA64GcRegPfixP(rn, pfix);
      return xavA64GcUpdGpr(st0, rd, isPf, null, isPf, null, null, 0n, -2n);
    }
  } else if (al_eq(op, sym("neg-r"))) {
    const rd = xavI1(ins);
    const rn = xavI2(ins);
    if ((!(al_truthy(fixnump(rd)) && al_truthy(fixnump(rn))))) {
      return st0;
    } else {
      const isPf = xavA64GcRegPfixP(rn, pfix);
      return xavA64GcUpdGpr(st0, rd, isPf, null, isPf, null, null, 0n, -2n);
    }
  } else if (al_eq(op, sym("orr-r"))) {
    const rd = xavI1(ins);
    const r1 = xavI2(ins);
    const r2 = xavI3(ins);
    if ((!(al_truthy(fixnump(rd)) && al_truthy(fixnump(r1)) && al_truthy(fixnump(r2))))) {
      return st0;
    } else {
      const isPf = (al_truthy(xavA64GcRegPfixP(r1, pfix)) ? xavA64GcRegPfixP(r2, pfix) : null);
      const inm0 = ((((r1 >= 0n) && (r1 < 31n)) ? (xavBit(r1) | al_map_get_or(om, r1, 0n)) : 0n) | (((r2 >= 0n) && (r2 < 31n)) ? (xavBit(r2) | al_map_get_or(om, r2, 0n)) : 0n));
      const inm1 = ((inm0 === 0n) ? 0n : xavA64GcExpandCopies(mapKeys(om), om, inm0, inm0));
      const inm = (((rd >= 0n) && (rd < 31n)) ? (inm1 & (xavBit(rd) ^ -1n)) : inm1);
      const s1 = xavA64GcUpdGpr(st0, rd, isPf, null, isPf, null, null, 0n, -2n);
      if (((rd >= 0n) && (rd < 31n) && (!(inm === 0n)))) {
        return mapPut(s1, 15n, mapPut(al_at(s1, 15n), rd, inm));
      } else {
        return s1;
      }
    }
  } else if ((al_eq(op, sym("orr-bm")) ||
    al_eq(op, sym("eor-bm")) ||
    al_eq(op, sym("orr-bm0")) ||
    al_eq(op, sym("eor-bm0")))) {
    const rd = xavI1(ins);
    const rn = xavI2(ins);
    const ir = xavI3(ins);
    const is = xavI4(ins);
    if ((!(al_truthy(fixnump(rd)) &&
      al_truthy(fixnump(rn)) &&
      al_truthy(fixnump(ir)) &&
      al_truthy(fixnump(is))))) {
      return st0;
    } else {
      const m8 = (
        (al_eq(op, sym("orr-bm0")) || al_eq(op, sym("eor-bm0")))
          ? xavA64GcBm0FixP(ir, is)
          : xavA64GcAndbmFixP(ir, is)
      );
      const isPf = (al_truthy(m8) ? xavA64GcRegPfixP(rn, pfix) : null);
      return xavA64GcUpdGpr(st0, rd, isPf, null, isPf, null, null, 0n, -2n);
    }
  } else if ((al_eq(op, sym("add-r")) ||
    al_eq(op, sym("sub-r")) ||
    al_eq(op, sym("adds-r")) ||
    al_eq(op, sym("subs-r")) ||
    al_eq(op, sym("eor-r")) ||
    al_eq(op, sym("and-r")) ||
    al_eq(op, sym("mul")))) {
    const rd = xavI1(ins);
    const r1 = xavI2(ins);
    const r2 = xavI3(ins);
    if ((!(al_truthy(fixnump(rd)) && al_truthy(fixnump(r1)) && al_truthy(fixnump(r2))))) {
      return st0;
    } else {
      const zeroId = ((al_eq(op, sym("sub-r")) || al_eq(op, sym("eor-r"))) && al_bool((r1 === r2)));
      const onePf = al_or(xavA64GcRegPfixP(r1, pfix), () => xavA64GcRegPfixP(r2, pfix));
      const bothPf = (al_truthy(xavA64GcRegPfixP(r1, pfix)) ? xavA64GcRegPfixP(r2, pfix) : null);
      const isPf = (
        al_truthy(zeroId)
          ? zeroId
          : (
            al_truthy(bothPf)
              ? bothPf
              : ((al_eq(op, sym("and-r")) || al_eq(op, sym("mul"))) ? onePf : null)
          )
      );
      const fxvAddr = (al_eq(op, sym("add-r")) ? xavA64GcFxvAddrP(om, r1, r2) : null);
      const s1 = xavA64GcUpdGpr(st0, rd, isPf, null, isPf, null, (al_truthy(zeroId) ? 0n : null), 0n, -2n);
      const s2 = (
        (al_truthy(fxvAddr) && (rd >= 0n) && (rd < 31n))
          ? mapPut(s1, 15n, mapPut(al_at(s1, 15n), al_wrap((600n + rd)), 3n))
          : s1
      );
      if ((al_eq(op, sym("adds-r")) || al_eq(op, sym("subs-r")))) {
        return mapPut(s2, 15n, mapDel(mapDel(mapDel(al_at(s2, 15n), 131n), 640n), 850n));
      } else {
        return s2;
      }
    }
  } else if (al_eq(op, sym("ldr-rx"))) {
    const rd = xavI1(ins);
    const rb = xavI2(ins);
    if (al_truthy(fixnump(rd))) {
      const fxvP = (
        al_truthy(fixnump(rb))
          ? (
            al_bool((rb >= 0n)) &&
            (al_bool((rb < 31n)) && al_bool((al_map_get_or(om, al_wrap((600n + rb)), 0n) === 2n)))
          )
          : null
      );
      return xavA64GcUpdGpr(st0, rd, true, null, fxvP, null, null, 0n, -2n);
    } else {
      return st0;
    }
  } else if ((al_eq(op, sym("ldr-x")) || al_eq(op, sym("ldur-x")))) {
    return xavA64GcStepLdx(ins, st0);
  } else if (al_eq(op, sym("ldp-off"))) {
    const r0 = xavI1(ins);
    const r1 = xavI2(ins);
    const base = xavI3(ins);
    const imm = xavI4(ins);
    if ((!(al_truthy(fixnump(r0)) &&
      al_truthy(fixnump(r1)) &&
      al_truthy(fixnump(base)) &&
      al_truthy(fixnump(imm))))) {
      return st0;
    } else {
      const [isFp, boff] = xavA64GcFpBase(base, st0);
      const w0 = al_wrap((boff + al_wrap((8n * imm))));
      const w1 = al_wrap((w0 + 8n));
      const sk0 = ((al_truthy(isFp) && (w0 < 16n)) ? al_map_get_or(al_at(st0, 8n), w0, 2n) : 1n);
      const sk1 = ((al_truthy(isFp) && (w1 < 16n)) ? al_map_get_or(al_at(st0, 8n), w1, 2n) : 1n);
      const t0 = (
        al_truthy(isFp)
          ? (
            (w0 >= 16n)
              ? true
              : (al_bool((sk0 === 1n)) || (al_bool((sk0 === 3n)) || al_bool((sk0 === 4n))))
          )
          : true
      );
      const t1 = (
        al_truthy(isFp)
          ? (
            (w1 >= 16n)
              ? true
              : (al_bool((sk1 === 1n)) || (al_bool((sk1 === 3n)) || al_bool((sk1 === 4n))))
          )
          : true
      );
      const p0 = (al_truthy(isFp) ? (al_bool((w0 < 16n)) && al_bool((sk0 === 3n))) : null);
      const p1 = (al_truthy(isFp) ? (al_bool((w1 < 16n)) && al_bool((sk1 === 3n))) : null);
      const s1 = xavA64GcUpdGpr(xavA64GcUpdGpr(st0, r0, t0, null, p0, null, null, 0n, -2n), r1, t1, null, p1, null, null, 0n, -2n);
      const om0 = al_at(s1, 15n);
      const om0a = (
        (al_truthy(isFp) && (w0 < 16n) && (sk0 === 4n) && (r0 >= 0n) && (r0 < 31n) && (!(r0 === r1)))
          ? mapPut(om0, al_wrap((600n + r0)), 1n)
          : om0
      );
      const om0b = (
        (al_truthy(isFp) && (w1 < 16n) && (sk1 === 4n) && (r1 >= 0n) && (r1 < 31n))
          ? mapPut(om0a, al_wrap((600n + r1)), 1n)
          : om0a
      );
      const om1 = (
        (al_truthy(isFp) &&
          (w0 <= -16n) &&
          ((w0 & 7n) === 0n) &&
          (r0 >= 0n) &&
          (r0 < 31n) &&
          (!(r0 === r1)))
          ? mapPut(om0b, al_wrap((r0 + 512n)), w0)
          : om0b
      );
      const om2 = (
        (al_truthy(isFp) && (w1 <= -16n) && ((w1 & 7n) === 0n) && (r1 >= 0n) && (r1 < 31n))
          ? mapPut(om1, al_wrap((r1 + 512n)), w1)
          : om1
      );
      const om3 = (
        ((base === 28n) &&
          (imm === 27n) &&
          (al_map_get_or(om2, 129n, 0n) > 0n) &&
          (r0 >= 0n) &&
          (r0 < 31n) &&
          (r1 >= 0n) &&
          (r1 < 31n) &&
          (!(r0 === r1)))
          ? mapPut(mapPut(om2, 130n, r0), 132n, r1)
          : om2
      );
      return mapPut(s1, 15n, om3);
    }
  } else {
    const wm = (xavA64GprWriteMask(ins) & 1073741823n);
    if ((wm === 0n)) {
      if (((al_at(st0, 13n) < 0n) && (!(al_at(st0, 12n) === 0n)))) {
        return xavA64GcMk(al_at(st0, 0n), al_at(st0, 1n), al_at(st0, 2n), al_at(st0, 3n), rr, nfx, am, al_at(st0, 7n), al_at(st0, 8n), cs, al_at(st0, 10n), al_at(st0, 11n), 0n, -2n, pfix, om);
      } else {
        return st0;
      }
    } else {
      const cinv0 = al_at(st0, 13n);
      const cfxm0 = al_at(st0, 12n);
      const keepGprCi = (al_bool((cinv0 >= 0n)) && al_bool(((wm & (xavBit(cinv0) | cfxm0)) === 0n)));
      const ncfxm = (al_truthy(keepGprCi) ? cfxm0 : 0n);
      const ncinv = (al_truthy(keepGprCi) ? cinv0 : -2n);
      return xavA64GcMk(al_at(st0, 0n), al_at(st0, 1n), al_at(st0, 2n), al_at(st0, 3n), (rr | wm), (nfx & (wm ^ -1n)), (am & (wm ^ -1n)), al_at(st0, 7n), al_at(st0, 8n), xavA64GcDelMask(mapKeys(cs), cs, wm), (al_at(st0, 10n) | ((wm >> 19n) & 15n)), al_at(st0, 11n), ncfxm, ncinv, (pfix & (wm ^ -1n)), mapDel(xavA64GcOrrmKill(mapKeys(om), om, wm), 850n));
    }
  }
}

/**
 * Step `csinc`/`csinv` for AArch64 R1-R4 GC-root verification: proves a GC-safe tagged result only when `r2` holds an
 * exact tracked 48-bit constant whose transformed value (`v2 + 1` or `~v2`) passes `xav-a64-gc-const-tag-p` alongside tagged `r1`.
 */
// local
/** @param {string} op @param {readonly unknown[]} ins @param {readonly unknown[]} st0 @returns {readonly unknown[]} */
function xavA64GcStepCsop(op, ins, st0) {
  const rd = xavI1(ins);
  const r1 = xavI2(ins);
  const r2 = xavI3(ins);
  if ((!(al_truthy(fixnump(rd)) && al_truthy(fixnump(r1)) && al_truthy(fixnump(r2))))) {
    return st0;
  } else {
    const cs = al_at(st0, 9n);
    const v2 = ((r2 === 31n) ? 0n : (cs.has(r2) ? (cs.get(r2) ?? null) : null));
    const v2p = (
      (al_truthy(fixnump(v2)) && (v2 >= -140737488355328n) && (v2 < 140737488355327n))
        ? (al_eq(op, sym("csinc")) ? al_wrap((v2 + 1n)) : (v2 ^ -1n))
        : null
    );
    const r2Tag = (al_truthy(fixnump(v2p)) ? xavA64GcConstTagP(v2p) : null);
    const r2Fx = (al_truthy(fixnump(v2p)) ? al_bool(((v2p & 7n) === 0n)) : null);
    const isTag = (al_truthy(xavA64GcRegTagP(r1, al_at(st0, 4n))) ? r2Tag : null);
    const isPf = (al_truthy(xavA64GcRegPfixP(r1, al_at(st0, 14n))) ? r2Fx : null);
    const isNfx = (
      al_truthy(isTag)
        ? al_or(xavA64GcRegNfxP(r1, al_at(st0, 5n)), () => al_bool((!al_truthy(r2Fx))))
        : null
    );
    return xavA64GcUpdGpr(st0, rd, isTag, isNfx, isPf, null, null, 0n, -2n);
  }
}

/** Step constant/move/select/immediate GPR updates for AArch64 R1-R4 value-kind verification. */
// local
/** @param {readonly unknown[]} ins @param {readonly unknown[]} st0 @returns {readonly unknown[]} */
function xavA64GcStepGpr(ins, st0) {
  const op = head(ins);
  const rr = al_at(st0, 4n);
  const nfx = al_at(st0, 5n);
  const am = al_at(st0, 6n);
  const cs = al_at(st0, 9n);
  const pfix = al_at(st0, 14n);
  const om = al_at(st0, 15n);
  if (al_eq(op, sym("movz"))) {
    const rd = xavI1(ins);
    const imm = xavI2(ins);
    const sh = xavI3(ins);
    if ((!(al_truthy(fixnump(rd)) && al_truthy(fixnump(imm)) && al_truthy(fixnump(sh))))) {
      return st0;
    } else {
      const v = al_wrap((imm << (al_wrap((sh * 16n)) & 63n)));
      const fx0 = al_bool(((v & 7n) === 0n));
      const keepCi = (al_bool((!(rd === al_at(st0, 13n)))) && al_bool(((al_at(st0, 12n) & xavBit(rd)) === 0n)));
      return xavA64GcUpdGpr(st0, rd, xavA64GcConstTagP(v), al_bool((!al_truthy(fx0))), fx0, null, v, (al_truthy(keepCi) ? al_at(st0, 12n) : 0n), (al_truthy(keepCi) ? al_at(st0, 13n) : -2n));
    }
  } else if (al_eq(op, sym("movn"))) {
    const rd = xavI1(ins);
    const imm = xavI2(ins);
    const sh = xavI3(ins);
    if ((!(al_truthy(fixnump(rd)) && al_truthy(fixnump(imm)) && al_truthy(fixnump(sh))))) {
      return st0;
    } else {
      const v = (al_wrap((imm << (al_wrap((sh * 16n)) & 63n))) ^ -1n);
      const fx0 = al_bool(((v & 7n) === 0n));
      const keepCi = (al_bool((!(rd === al_at(st0, 13n)))) && al_bool(((al_at(st0, 12n) & xavBit(rd)) === 0n)));
      return xavA64GcUpdGpr(st0, rd, xavA64GcConstTagP(v), al_bool((!al_truthy(fx0))), fx0, null, v, (al_truthy(keepCi) ? al_at(st0, 12n) : 0n), (al_truthy(keepCi) ? al_at(st0, 13n) : -2n));
    }
  } else if (al_eq(op, sym("movk"))) {
    const rd = xavI1(ins);
    const imm = xavI2(ins);
    const sh0 = xavI3(ins);
    if ((!(al_truthy(fixnump(rd)) && al_truthy(fixnump(imm)) && al_truthy(fixnump(sh0))))) {
      return st0;
    } else {
      const sh = al_wrap((sh0 * 16n));
      const v = (
        cs.has(rd)
          ? (((cs.get(rd) ?? null) & (al_wrap((65535n << (sh & 63n))) ^ -1n)) | al_wrap((imm << (sh & 63n))))
          : null
      );
      const fx0 = (al_truthy(fixnump(v)) ? al_bool(((v & 7n) === 0n)) : null);
      const keepCi = (al_bool((!(rd === al_at(st0, 13n)))) && al_bool(((al_at(st0, 12n) & xavBit(rd)) === 0n)));
      return xavA64GcUpdGpr(st0, rd, (al_truthy(fixnump(v)) ? xavA64GcConstTagP(v) : null), (al_truthy(fixnump(v)) ? al_bool((!al_truthy(fx0))) : null), fx0, null, v, (al_truthy(keepCi) ? al_at(st0, 12n) : 0n), (al_truthy(keepCi) ? al_at(st0, 13n) : -2n));
    }
  } else if (al_eq(op, sym("mov-rr"))) {
    const rd = xavI1(ins);
    const rs = xavI2(ins);
    if ((!(al_truthy(fixnump(rd)) && al_truthy(fixnump(rs))))) {
      return st0;
    } else {
      const keepCi = (al_bool((!(rd === al_at(st0, 13n)))) && al_bool(((al_at(st0, 12n) & xavBit(rd)) === 0n)));
      const ncfxm = (al_truthy(keepCi) ? al_at(st0, 12n) : 0n);
      const ncinv = (al_truthy(keepCi) ? al_at(st0, 13n) : -2n);
      const orig0 = (
        ((rs >= 0n) && (rs < 31n) && om.has(al_wrap((rs + 256n))))
          ? (om.get(al_wrap((rs + 256n))) ?? null)
          : rs
      );
      const orig = ((orig0 === rd) ? rs : orig0);
      const s1 = xavA64GcUpdGpr(st0, rd, xavA64GcRegTagP(rs, rr), xavA64GcRegNfxP(rs, nfx), xavA64GcRegPfixP(rs, pfix), (al_bool((rs >= 0n)) && (al_bool((rs < 31n)) && al_bool((!((am & xavBit(rs)) === 0n))))), ((rs === 31n) ? 0n : (cs.has(rs) ? (cs.get(rs) ?? null) : null)), ncfxm, ncinv);
      const s2 = (
        ((rd >= 0n) &&
          (rd < 31n) &&
          (rs >= 0n) &&
          (rs < 31n) &&
          (al_at(s1, 15n)).has(al_wrap((600n + rs))))
          ? mapPut(s1, 15n, mapPut(al_at(s1, 15n), al_wrap((600n + rd)), ((al_at(s1, 15n)).get(al_wrap((600n + rs))) ?? null)))
          : s1
      );
      const [isFp, boff] = ((al_truthy(al_at(st0, 1n)) && (rd >= 0n) && (rd < 31n)) ? xavA64GcFpBase(rs, st0) : [null, 0n]);
      if (al_truthy(isFp)) {
        return mapPut(s2, 15n, mapPut(al_at(s2, 15n), al_wrap((rd + 64n)), boff));
      } else if (((rd >= 0n) && (rd < 31n) && (orig >= 0n) && (orig < 31n) && (!(rd === orig)))) {
        return mapPut(s2, 15n, mapPut(al_at(s2, 15n), al_wrap((rd + 256n)), orig));
      } else {
        return s2;
      }
    }
  } else if (al_eq(op, sym("csel"))) {
    const rd = xavI1(ins);
    const r1 = xavI2(ins);
    const r2 = xavI3(ins);
    const cc = xavI4(ins);
    if ((!(al_truthy(fixnump(rd)) && al_truthy(fixnump(r1)) && al_truthy(fixnump(r2))))) {
      return st0;
    } else {
      const mvKeep = (
        al_equal(cc, "gt")
          ? (
            (r1 >= 1n)
              ? (
                (r1 <= 7n)
                  ? (
                    (al_map_get_or(om, 131n, -1n) === r1)
                      ? (
                        (!((al_map_get_or(om, 129n, 0n) & xavBit(r1)) === 0n))
                          ? (al_truthy(xavA64GcRegPfixP(r1, pfix)) ? xavA64GcRegTagP(r2, rr) : null)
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
      const fxm = (
        ((al_at(st0, 13n) === -1n) && (!(al_at(st0, 12n) === 0n)))
          ? (xavA64GcExpandCopies(mapKeys(om), om, al_at(st0, 12n), al_at(st0, 12n)) & ((am | 2080374784n) ^ -1n))
          : 0n
      );
      const r1Fx = (
        (al_equal(cc, "eq") || al_equal(cc, "e")) &&
        (al_bool((r1 >= 0n)) && (al_bool((r1 < 26n)) && al_bool((!((fxm & xavBit(r1)) === 0n)))))
      );
      const r2Fx = (
        al_equal(cc, "ne") &&
        (al_bool((r2 >= 0n)) && (al_bool((r2 < 26n)) && al_bool((!((fxm & xavBit(r2)) === 0n)))))
      );
      const isPf = (
        al_truthy(mvKeep)
          ? mvKeep
          : (
            al_truthy((al_truthy(r1Fx) ? r1Fx : xavA64GcRegPfixP(r1, pfix)))
              ? (al_truthy(r2Fx) ? r2Fx : xavA64GcRegPfixP(r2, pfix))
              : null
          )
      );
      const isTag = (
        al_truthy(mvKeep)
          ? mvKeep
          : (
            al_truthy((al_truthy(r1Fx) ? r1Fx : xavA64GcRegTagP(r1, rr)))
              ? (al_truthy(r2Fx) ? r2Fx : xavA64GcRegTagP(r2, rr))
              : null
          )
      );
      const isNfx = (
        (!al_truthy(mvKeep))
          ? ((!al_truthy(isPf)) ? al_or(xavA64GcRegNfxP(r1, nfx), () => xavA64GcRegNfxP(r2, nfx)) : null)
          : null
      );
      return xavA64GcUpdGpr(st0, rd, isTag, isNfx, isPf, null, null, 0n, -2n);
    }
  } else if (al_eq(op, sym("csneg"))) {
    const rd = xavI1(ins);
    const r1 = xavI2(ins);
    const r2 = xavI3(ins);
    if ((!(al_truthy(fixnump(rd)) && al_truthy(fixnump(r1)) && al_truthy(fixnump(r2))))) {
      return st0;
    } else {
      const isPf = (al_truthy(xavA64GcRegPfixP(r1, pfix)) ? xavA64GcRegPfixP(r2, pfix) : null);
      return xavA64GcUpdGpr(st0, rd, isPf, null, isPf, null, null, 0n, -2n);
    }
  } else if (al_eq(op, sym("cset"))) {
    const rd = xavI1(ins);
    if ((!al_truthy(fixnump(rd)))) {
      return st0;
    } else {
      return xavA64GcCsetOm(st0, xavA64GcUpdGpr(st0, rd, null, null, null, null, null, 0n, -2n), rd, xavI2(ins));
    }
  } else if ((al_eq(op, sym("csinc")) || al_eq(op, sym("csinv")))) {
    return xavA64GcStepCsop(op, ins, st0);
  } else if (al_eq(op, sym("adr-ldr-x"))) {
    if (al_truthy(fixnump(xavI1(ins)))) {
      return xavA64GcUpdGpr(st0, xavI1(ins), true, null, null, null, null, 0n, -2n);
    } else {
      return st0;
    }
  } else if (al_eq(op, sym("adr-lbl-add"))) {
    const rd = xavI1(ins);
    const off = xavI3(ins);
    if ((!al_truthy(fixnump(rd)))) {
      return st0;
    } else {
      const ok = (al_truthy(fixnump(off)) ? (al_bool((off >= 1n)) && al_bool((off <= 6n))) : null);
      return xavA64GcUpdGpr(st0, rd, ok, ok, null, null, null, 0n, -2n);
    }
  } else if ((al_eq(op, sym("and-bm")) || al_eq(op, sym("and-bm0")))) {
    const rd = xavI1(ins);
    const rn = xavI2(ins);
    const ir = xavI3(ins);
    const is = xavI4(ins);
    if ((!(al_truthy(fixnump(rd)) &&
      al_truthy(fixnump(rn)) &&
      al_truthy(fixnump(ir)) &&
      al_truthy(fixnump(is))))) {
      return st0;
    } else {
      const isT7 = (al_eq(op, sym("and-bm")) && (al_bool((ir === 0n)) && al_bool((is === 2n))));
      const isFx = al_or(
        (al_eq(op, sym("and-bm0")) ? xavA64GcBm0FixP(ir, is) : xavA64GcAndbmFixP(ir, is)),
        () => (al_eq(op, sym("and-bm0")) ? xavA64GcRegPfixP(rn, pfix) : null)
      );
      const fm = (
        (al_truthy(isT7) && (rn >= 0n) && (rn < 31n))
          ? xavA64GcAndbmT7Mask(
            rd,
            rn,
            om,
            ((rd === rn) ? xavA64GcExpandCopies(mapKeys(om), om, xavBit(rn), xavBit(rn)) : 0n)
          )
          : 0n
      );
      const s1 = xavA64GcUpdGpr(st0, rd, isFx, null, isFx, null, null, fm, ((!(fm === 0n)) ? rd : -2n));
      return xavA64GcAndbmSlotOm(s1, om, isT7, rd, rn, fm);
    }
  } else if (al_eq(op, sym("ubfm"))) {
    const rd = xavI1(ins);
    const rn = xavI2(ins);
    const ir = xavI3(ins);
    const is = xavI4(ins);
    if ((!(al_truthy(fixnump(rd)) &&
      al_truthy(fixnump(rn)) &&
      al_truthy(fixnump(ir)) &&
      al_truthy(fixnump(is))))) {
      return st0;
    } else {
      const fxp = al_or(
        xavA64GcUbfmFixP(ir, is),
        () => (
          (ir >= 1n)
            ? ((ir <= 63n) ? ((is >= 0n) ? ((is < ir) ? xavA64GcRegPfixP(rn, pfix) : null) : null) : null)
            : null
        )
      );
      return xavA64GcUpdGpr(st0, rd, fxp, null, fxp, null, null, 0n, -2n);
    }
  } else if ((al_eq(op, sym("add-i")) ||
    al_eq(op, sym("sub-i")) ||
    al_eq(op, sym("adds-i")) ||
    al_eq(op, sym("subs-i")) ||
    al_eq(op, sym("add-i12")) ||
    al_eq(op, sym("sub-i12")) ||
    al_eq(op, sym("adds-i12")) ||
    al_eq(op, sym("subs-i12")))) {
    const rd = xavI1(ins);
    const rn = xavI2(ins);
    const imm0 = xavI3(ins);
    if ((!(al_truthy(fixnump(rd)) && al_truthy(fixnump(rn)) && al_truthy(fixnump(imm0))))) {
      return st0;
    } else {
      const sh12 = (
        al_eq(op, sym("add-i12")) ||
        (al_eq(op, sym("sub-i12")) || (al_eq(op, sym("adds-i12")) || al_eq(op, sym("subs-i12"))))
      );
      const imm = (al_truthy(sh12) ? al_wrap((imm0 << 12n)) : imm0);
      const rnAm = (al_bool((rn >= 0n)) && (al_bool((rn < 31n)) && al_bool((!((am & xavBit(rn)) === 0n)))));
      const isTagAlloc = (
        al_eq(op, sym("add-i"))
          ? (al_truthy(rnAm) ? (al_bool((imm >= 1n)) && al_bool((imm <= 6n))) : null)
          : null
      );
      const isAllocBump = (al_truthy(rnAm) ? al_bool(((imm & 7n) === 0n)) : null);
      const imm8 = al_bool(((imm & 7n) === 0n));
      const isPf = (al_truthy(imm8) ? xavA64GcRegPfixP(rn, pfix) : null);
      const isFx = (al_truthy(isPf) ? isPf : ((imm === 0n) ? xavA64GcRegTagP(rn, rr) : null));
      const s1 = (() => {
        const s0 = xavA64GcUpdGpr(st0, rd, (al_truthy(isTagAlloc) ? isTagAlloc : isFx), (al_truthy(isTagAlloc) ? isTagAlloc : ((imm === 0n) ? xavA64GcRegNfxP(rn, nfx) : null)), isPf, isAllocBump, null, 0n, -2n);
        if ((al_eq(op, sym("adds-i")) ||
          al_eq(op, sym("subs-i")) ||
          al_eq(op, sym("adds-i12")) ||
          al_eq(op, sym("subs-i12")))) {
          return mapPut(s0, 15n, mapDel(mapDel(mapDel(al_at(s0, 15n), 131n), 640n), 850n));
        } else {
          return s0;
        }
      })();
      const isFpOp = (
        al_truthy(al_at(st0, 1n))
          ? (
            al_bool((rd >= 0n)) &&
            (
              al_bool((rd < 31n)) &&
              (
                al_eq(op, sym("add-i")) ||
                (al_eq(op, sym("sub-i")) || (al_eq(op, sym("add-i12")) || al_eq(op, sym("sub-i12"))))
              )
            )
          )
          : null
      );
      const [isFp, boff] = (al_truthy(isFpOp) ? xavA64GcFpBase(rn, st0) : [null, 0n]);
      if (al_truthy(isFp)) {
        return mapPut(s1, 15n, mapPut(al_at(s1, 15n), al_wrap((rd + 64n)), (
          (al_eq(op, sym("sub-i")) || al_eq(op, sym("sub-i12")))
            ? al_wrap((boff - imm))
            : al_wrap((boff + imm))
        )));
      } else if ((al_eq(op, sym("add-i")) &&
        (imm >= 11n) &&
        ((al_wrap((imm - 11n)) & 7n) === 0n) &&
        (rd >= 0n) &&
        (rd < 31n) &&
        (rn >= 0n) &&
        (rn < 31n) &&
        (al_map_get_or(om, al_wrap((600n + rn)), 0n) === 1n))) {
        return mapPut(s1, 15n, mapPut(al_at(s1, 15n), al_wrap((600n + rd)), 2n));
      } else if ((al_truthy(imm8) &&
        (!al_truthy(rnAm)) &&
        (rd >= 0n) &&
        (rd < 26n) &&
        (rn >= 0n) &&
        (rn < 26n) &&
        (!(om.has(al_wrap((rn + 64n))))))) {
        const orig = (om.has(al_wrap((rn + 256n))) ? (om.get(al_wrap((rn + 256n))) ?? null) : rn);
        if (((orig >= 0n) && (orig < 26n) && (!(rd === orig)))) {
          return mapPut(s1, 15n, mapPut(al_at(s1, 15n), al_wrap((rd + 256n)), orig));
        } else {
          return s1;
        }
      } else {
        return s1;
      }
    }
  } else {
    return xavA64GcStepGprAlu(ins, st0);
  }
}

/** Update MV-receive cascade NZCV proof (`om[131]`: `0` after `cmp-r rmk 29`, `k` after `ccmp-i rcnt k 4 eq/gt`) on a flag-setting op. */
// local
/** @param {readonly unknown[]} ins @param {XaiIntIntMap} om @returns {XaiIntIntMap} */
function xavA64GcMvFlagOm(ins, om) {
  const op = head(ins);
  const mvp = al_map_get_or(om, 129n, 0n);
  if ((mvp === 0n)) {
    if (om.has(131n)) {
      return mapDel(om, 131n);
    } else {
      return om;
    }
  } else if ((al_eq(op, sym("cmp-r")) &&
    om.has(132n) &&
    al_truthy((() => {
      const rmk = (om.get(132n) ?? null);
      const a = xavI1(ins);
      const b = xavI2(ins);
      return ((al_equal(a, rmk) && al_equal(b, 29n)) || (al_equal(a, 29n) && al_equal(b, rmk)));
    })()))) {
    return mapPut(om, 131n, 0n);
  } else if ((al_eq(op, sym("ccmp-i")) &&
    om.has(130n) &&
    om.has(131n) &&
    al_equal(xavI1(ins), (om.get(130n) ?? null)) &&
    al_equal(xavI3(ins), 4n) &&
    al_truthy(fixnump(xavI2(ins))) &&
    (xavI2(ins) >= 1n) &&
    (xavI2(ins) <= 7n) &&
    ((mvp >> (xavI2(ins) & 63n)) > 0n) &&
    al_truthy((() => {
      const prev = (om.get(131n) ?? null);
      const cc = xavI4(ins);
      return (
        (al_bool((prev === 0n)) && al_equal(cc, "eq")) ||
        (al_bool((prev >= 1n)) && (al_bool((xavI2(ins) > prev)) && al_equal(cc, "gt")))
      );
    })()))) {
    return mapPut(om, 131n, xavI2(ins));
  } else if (om.has(131n)) {
    return mapDel(om, 131n);
  } else {
    return om;
  }
}

/** Step one non-branch AArch64 instruction for R1-R4 GC-root value-kind tracking. */
// local
/** @param {readonly unknown[]} ins @param {readonly unknown[]} st @param {bigint} metaNgc @param {XaiStrSet} sn @param {XaiStrSet} ln @param {XaiStrIntMap} lf @param {string} fnName @param {bigint} idx @returns {[boolean, readonly unknown[], string]} */
function xavA64GcStepInst(ins, st, metaNgc, sn, ln, lf, fnName, idx) {
  const op = head(ins);
  const rr = al_at(st, 4n);
  const nfx = al_at(st, 5n);
  const am = al_at(st, 6n);
  const cs = al_at(st, 9n);
  const pf = al_at(st, 14n);
  const om = al_at(st, 15n);
  const vn = (al_at(st, 7n) & (xavA64FpDestMask(ins) ^ -1n));
  const st0 = (
    (vn === al_at(st, 7n))
      ? st
      : xavA64GcMk(al_at(st, 0n), al_at(st, 1n), al_at(st, 2n), al_at(st, 3n), rr, nfx, am, vn, al_at(st, 8n), cs, al_at(st, 10n), al_at(st, 11n), al_at(st, 12n), al_at(st, 13n), pf, om)
  );
  if ((al_eq(op, sym("lbl")) ||
    al_eq(op, sym("nop")) ||
    al_eq(op, sym("align32")) ||
    al_eq(op, sym("dmb-ish")) ||
    al_eq(op, sym("dmb-ishst")) ||
    al_eq(op, sym("yield")))) {
    return [true, st0, ""];
  } else if ((al_eq(op, sym("bl")) || al_eq(op, sym("blr")))) {
    return xavA64GcStepCall(ins, st0, metaNgc, sn, ln, lf, fnName, idx);
  } else if ((al_eq(op, sym("stp-pre")) &&
    al_equal(xavI1(ins), 29n) &&
    al_equal(xavI2(ins), 30n) &&
    al_equal(xavI3(ins), 31n))) {
    return [true, xavA64GcMk(al_wrap((al_at(st0, 0n) + al_wrap((8n * xavI4(ins))))), null, al_at(st0, 2n), -1n, rr, nfx, am, vn, new Map(), cs, 0n, new Map(), 0n, -2n, pf, om), ""];
  } else if ((al_eq(op, sym("ldp-post")) &&
    al_equal(xavI1(ins), 29n) &&
    al_equal(xavI2(ins), 30n) &&
    al_equal(xavI3(ins), 31n))) {
    return [true, xavA64GcMk(al_wrap((al_at(st0, 0n) + al_wrap((8n * xavI4(ins))))), null, 0n, -1n, rr, nfx, am, vn, new Map(), cs, 0n, new Map(), 0n, -2n, pf, om), ""];
  } else if ((al_eq(op, sym("mov-rr")) && al_equal(xavI1(ins), 29n) && al_equal(xavI2(ins), 31n))) {
    return [true, xavA64GcMk(al_at(st0, 0n), true, al_at(st0, 0n), -1n, rr, nfx, am, vn, al_at(st0, 8n), cs, al_at(st0, 10n), al_at(st0, 11n), 0n, -2n, pf, om), ""];
  } else if ((al_eq(op, sym("mov-rr")) && al_equal(xavI1(ins), 31n) && al_equal(xavI2(ins), 29n))) {
    return [true, xavA64GcMk(al_at(st0, 2n), al_at(st0, 1n), al_at(st0, 2n), al_at(st0, 3n), rr, nfx, am, vn, al_at(st0, 8n), cs, al_at(st0, 10n), al_at(st0, 11n), 0n, -2n, pf, om), ""];
  } else if ((al_eq(op, sym("sub-i")) && al_equal(xavI1(ins), 31n) && al_equal(xavI2(ins), 31n))) {
    return [true, xavA64GcMk(al_wrap((al_at(st0, 0n) - xavI3(ins))), al_at(st0, 1n), al_at(st0, 2n), al_at(st0, 3n), rr, nfx, am, vn, al_at(st0, 8n), cs, al_at(st0, 10n), al_at(st0, 11n), al_at(st0, 12n), al_at(st0, 13n), pf, om), ""];
  } else if ((al_eq(op, sym("add-i")) && al_equal(xavI1(ins), 31n) && al_equal(xavI2(ins), 31n))) {
    return [true, xavA64GcMk(al_wrap((al_at(st0, 0n) + xavI3(ins))), al_at(st0, 1n), al_at(st0, 2n), al_at(st0, 3n), rr, nfx, am, vn, al_at(st0, 8n), cs, al_at(st0, 10n), al_at(st0, 11n), al_at(st0, 12n), al_at(st0, 13n), pf, om), ""];
  } else if ((al_eq(op, sym("sub-i12")) && al_equal(xavI1(ins), 31n) && al_equal(xavI2(ins), 31n))) {
    return [true, xavA64GcMk(al_wrap((al_at(st0, 0n) - al_wrap((xavI3(ins) << 12n)))), al_at(st0, 1n), al_at(st0, 2n), al_at(st0, 3n), rr, nfx, am, vn, al_at(st0, 8n), cs, al_at(st0, 10n), al_at(st0, 11n), al_at(st0, 12n), al_at(st0, 13n), pf, om), ""];
  } else if ((al_eq(op, sym("add-i12")) && al_equal(xavI1(ins), 31n) && al_equal(xavI2(ins), 31n))) {
    return [true, xavA64GcMk(al_wrap((al_at(st0, 0n) + al_wrap((xavI3(ins) << 12n)))), al_at(st0, 1n), al_at(st0, 2n), al_at(st0, 3n), rr, nfx, am, vn, al_at(st0, 8n), cs, al_at(st0, 10n), al_at(st0, 11n), al_at(st0, 12n), al_at(st0, 13n), pf, om), ""];
  } else if ((al_eq(op, sym("v-dup-gpr")) &&
    al_eq(xavI1(ins), sym("d2")) &&
    al_truthy(fixnump(xavI2(ins))) &&
    al_truthy(fixnump(xavI3(ins))) &&
    (al_map_get_or(cs, xavI3(ins), -1n) === 7n))) {
    return [true, xavA64GcMk(al_at(st0, 0n), al_at(st0, 1n), al_at(st0, 2n), al_at(st0, 3n), rr, nfx, am, (vn | xavA64Vbit(xavI2(ins))), al_at(st0, 8n), cs, al_at(st0, 10n), al_at(st0, 11n), al_at(st0, 12n), al_at(st0, 13n), pf, om), ""];
  } else if ((al_eq(op, sym("tst-bm")) &&
    al_truthy(fixnump(xavI1(ins))) &&
    al_equal(xavI2(ins), 0n) &&
    al_equal(xavI3(ins), 2n))) {
    const rn = xavI1(ins);
    const fm = (((rn >= 0n) && (rn < 31n)) ? (xavBit(rn) | al_map_get_or(om, rn, 0n)) : 0n);
    const om1 = mapDel(mapDel(mapDel(om, 131n), 640n), 850n);
    return [true, xavA64GcMk(al_at(st0, 0n), al_at(st0, 1n), al_at(st0, 2n), al_at(st0, 3n), rr, nfx, am, vn, al_at(st0, 8n), cs, al_at(st0, 10n), al_at(st0, 11n), fm, -1n, pf, om1), ""];
  } else if ((al_eq(op, sym("cmp-i")) &&
    al_truthy(fixnump(xavI1(ins))) &&
    al_equal(xavI2(ins), 0n) &&
    al_truthy((() => {
      const r = xavI1(ins);
      return (
        (al_bool((!(al_at(st0, 12n) === 0n))) && al_bool((r === al_at(st0, 13n)))) ||
        (al_bool((r >= 0n)) && (al_bool((r < 31n)) && al_bool(om.has(al_wrap((700n + r))))))
      );
    })()))) {
    const r = xavI1(ins);
    const fm = (
      ((!(al_at(st0, 12n) === 0n)) && (r === al_at(st0, 13n)))
        ? al_at(st0, 12n)
        : (om.get(al_wrap((700n + r))) ?? null)
    );
    const om1 = xavA64GcCmpSlotOm(mapDel(mapDel(om, 131n), 640n), op, r, 0n);
    return [true, xavA64GcMk(al_at(st0, 0n), al_at(st0, 1n), al_at(st0, 2n), al_at(st0, 3n), rr, nfx, am, vn, al_at(st0, 8n), cs, al_at(st0, 10n), al_at(st0, 11n), fm, -1n, pf, om1), ""];
  } else if (((al_eq(op, sym("cmp-i")) || al_eq(op, sym("cmn-i"))) &&
    al_truthy(fixnump(xavI1(ins))) &&
    al_truthy(fixnump(xavI2(ins))) &&
    (xavI1(ins) >= 0n) &&
    (xavI1(ins) < 26n) &&
    ((xavI2(ins) & 7n) === 0n))) {
    const om1 = xavA64GcCmpSlotOm(xavA64GcFxvFlagOm(ins, xavA64GcMvFlagOm(ins, om), pf), op, xavI1(ins), xavI2(ins));
    return [true, xavA64GcMk(al_at(st0, 0n), al_at(st0, 1n), al_at(st0, 2n), al_at(st0, 3n), rr, nfx, am, vn, al_at(st0, 8n), cs, al_at(st0, 10n), al_at(st0, 11n), xavBit(xavI1(ins)), -1n, pf, om1), ""];
  } else if ((al_eq(op, sym("ccmp-i")) &&
    (!(al_at(st0, 12n) === 0n)) &&
    al_truthy(fixnump(xavI3(ins))) &&
    (xavI3(ins) >= 0n) &&
    (xavI3(ins) <= 15n) &&
    stringp(xavI4(ins)) &&
    al_truthy((() => {
      const ci = al_at(st0, 13n);
      const cc = xavI4(ins);
      return (
        (al_bool((ci === -1n)) && (al_equal(cc, "eq") || al_equal(cc, "e"))) ||
        (
          al_bool((ci <= -4n)) &&
          (al_bool((ci >= -19n)) && al_bool((xavA64NzcvCcEval(cc, al_wrap((-4n - ci))) === 0n)))
        )
      );
    })()))) {
    const om1 = mapDel(mapDel(xavA64GcMvFlagOm(ins, om), 640n), 850n);
    return [true, xavA64GcMk(al_at(st0, 0n), al_at(st0, 1n), al_at(st0, 2n), al_at(st0, 3n), rr, nfx, am, vn, al_at(st0, 8n), cs, al_at(st0, 10n), al_at(st0, 11n), al_at(st0, 12n), al_wrap((-4n - xavI3(ins))), pf, om1), ""];
  } else if ((al_eq(op, sym("ccmp-i")) &&
    al_truthy(fixnump(xavI1(ins))) &&
    al_equal(xavI2(ins), 0n) &&
    al_truthy(fixnump(xavI3(ins))) &&
    ((xavI3(ins) & 4n) === 0n) &&
    (xavI1(ins) >= 0n) &&
    (xavI1(ins) < 31n) &&
    om.has(al_wrap((700n + xavI1(ins)))))) {
    const om1 = mapDel(mapDel(xavA64GcMvFlagOm(ins, om), 640n), 850n);
    return [true, xavA64GcMk(al_at(st0, 0n), al_at(st0, 1n), al_at(st0, 2n), al_at(st0, 3n), rr, nfx, am, vn, al_at(st0, 8n), cs, al_at(st0, 10n), al_at(st0, 11n), (om.get(al_wrap((700n + xavI1(ins)))) ?? null), -1n, pf, om1), ""];
  } else if (al_truthy((() => {
    switch (op) {
      case sym("cmp-i"):
      case sym("cmp-i12"):
      case sym("cmp-r"):
      case sym("cmp-sp"):
      case sym("cmp-r-asr63"):
      case sym("cmp-r-lsl"):
      case sym("cmp-r-lsr"):
      case sym("cmp-r-asr"):
      case sym("cmn-i"):
      case sym("cmn-i12"):
      case sym("ccmp-i"):
      case sym("tst-bm"):
      case sym("tst-bm0"):
      case sym("tst-r"):
      case sym("tst-r-lsl"):
      case sym("tst-r-lsr"):
      case sym("tst-r-asr"):
      case sym("fcmp-d"):
      case sym("fcmp-s"):
      case sym("fcmp-dd"):
      {
        return true;
      }
      default:
      {
        return null;
      }
    }
  })())) {
    const om1 = xavA64GcCmpSlotOm(xavA64GcFxvFlagOm(ins, xavA64GcMvFlagOm(ins, om), pf), op, xavI1(ins), xavI2(ins));
    return [true, xavA64GcMk(al_at(st0, 0n), al_at(st0, 1n), al_at(st0, 2n), al_at(st0, 3n), rr, nfx, am, vn, al_at(st0, 8n), cs, al_at(st0, 10n), al_at(st0, 11n), ((al_at(st0, 13n) >= 0n) ? al_at(st0, 12n) : 0n), ((al_at(st0, 13n) >= 0n) ? al_at(st0, 13n) : -2n), pf, om1), ""];
  } else if (al_truthy(xavA64GcStoreP(ins))) {
    const [_isSt, base, lo, hi] = xavA64StoreSpan(ins);
    const [isFp, boff] = xavA64GcFpBase(base, st0);
    if (al_truthy(isFp)) {
      return xavA64GcStepStkStore(ins, st0, base, al_wrap((boff + lo)), al_wrap((boff + hi)), fnName, idx);
    } else {
      const om1 = ((base === 28n) ? om : xavA64GcOrrmKillAllStk(mapKeys(om), om));
      const om2 = (((base === 28n) && (lo < 928n) && (hi > 512n) && om1.has(128n)) ? mapDel(om1, 128n) : om1);
      const om3 = (((base === 28n) && (lo < 232n) && (hi > 216n) && om2.has(129n)) ? mapDel(om2, 129n) : om2);
      return [true, mapPut(st0, 15n, om3), ""];
    }
  } else if ((al_eq(op, sym("adr-ldr-x")) &&
    al_truthy(fixnump(xavI1(ins))) &&
    stringp(xavI2(ins)) &&
    (!((al_map_get_or(lf, xavI2(ins), 0n) & 256n) === 0n)))) {
    const rd = xavI1(ins);
    const s1 = xavA64GcUpdGpr(st0, rd, true, null, null, null, null, 0n, -2n);
    return [true, (
      ((rd >= 0n) && (rd < 31n))
        ? mapPut(s1, 15n, mapPut(al_at(s1, 15n), al_wrap((600n + rd)), 1n))
        : s1
    ), ""];
  } else {
    return [true, xavA64GcStepGpr(ins, st0), ""];
  }
}

/** Delete all keys in `ks` whose bit is set in `wm` from constant map `cs`. */
// local
/** @param {readonly unknown[]} ks @param {XaiIntIntMap} cs @param {bigint} wm @returns {XaiIntIntMap} */
function xavA64GcDelMask(ks, cs, wm) {
  if ((ks === null)) {
    return cs;
  } else {
    const k = head(ks);
    return xavA64GcDelMask(tail(ks), (((k >= 0n) && (k < 31n) && (!((wm & xavBit(k)) === 0n))) ? mapDel(cs, k) : cs), wm);
  }
}

/** Step instructions `[i, lim)` of one basic block for R1-R4 GC-root verification. */
// local
/** @param {readonly unknown[]} imap @param {bigint} i @param {bigint} lim @param {readonly unknown[]} st @param {bigint} metaNgc @param {XaiStrSet} sn @param {XaiStrSet} ln @param {XaiStrIntMap} lf @param {string} fnName @returns {[boolean, readonly unknown[], string, boolean]} */
function xavA64GcStepBlk(imap, i, lim, st, metaNgc, sn, ln, lf, fnName) {
  if ((i >= lim)) {
    return [true, st, "", null];
  } else {
    const ins = al_at(imap, i);
    const op = head(ins);
    const nextBrk = (al_bool((al_wrap((i + 1n)) < lim)) && al_eq(head(al_at(imap, al_wrap((i + 1n)))), sym("brk")));
    if (al_eq(op, sym("brk"))) {
      return [true, st, "", true];
    } else if ((al_eq(op, sym("bl")) &&
      stringp(xavI1(ins)) &&
      al_truthy(xavA64TrapLblP(xavI1(ins))) &&
      al_truthy(nextBrk))) {
      return [true, st, "", true];
    } else {
      const [ok, nst, msg] = xavA64GcStepInst(ins, st, metaNgc, sn, ln, lf, fnName, i);
      if ((!al_truthy(ok))) {
        return [null, nst, msg, null];
      } else {
        return xavA64GcStepBlk(imap, al_wrap((i + 1n)), lim, nst, metaNgc, sn, ln, lf, fnName);
      }
    }
  }
}

/** Refine `st` on a `cbz`-taken / `cbnz`-fallthrough edge: GPR `r` is proven equal to `0` (fixnum 0 = tagged + pfix). */
// local
/** @param {readonly unknown[]} st @param {bigint} r @returns {readonly unknown[]} */
function xavA64GcRefineZero(st, r) {
  if (((r < 0n) || (r >= 31n))) {
    return st;
  } else {
    return xavA64GcMk(al_at(st, 0n), al_at(st, 1n), al_at(st, 2n), al_at(st, 3n), xavA64GcBset(al_at(st, 4n), r, null), xavA64GcBset(al_at(st, 5n), r, null), xavA64GcBset(al_at(st, 6n), r, null), al_at(st, 7n), al_at(st, 8n), mapPut(al_at(st, 9n), r, 0n), al_at(st, 10n), al_at(st, 11n), al_at(st, 12n), al_at(st, 13n), xavA64GcBset(al_at(st, 14n), r, true), al_at(st, 15n));
  }
}

/** Expand fixnum-proven bitmask `rm` across live exact register copies (`om[256+rd] == rs` implies `reg[rd] == reg[rs]`). */
// local
/** @param {readonly unknown[]} ks @param {XaiIntIntMap} om @param {bigint} rm @param {bigint} acc @returns {bigint} */
function xavA64GcExpandCopies(ks, om, rm, acc) {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    if (((k >= 256n) && (k < 287n))) {
      const rd = al_wrap((k - 256n));
      const rs = (om.get(k) ?? null);
      const bd = xavBit(rd);
      const bs = xavBit(rs);
      const hit = (al_bool((!((rm & bd) === 0n))) || al_bool((!((rm & bs) === 0n))));
      return xavA64GcExpandCopies(tail(ks), om, rm, (al_truthy(hit) ? (acc | (bd | bs)) : acc));
    } else {
      return xavA64GcExpandCopies(tail(ks), om, rm, acc);
    }
  }
}

/** Upgrade tagged stack slots aliased to a newly proven-fixnum register (`om[512+r] == off`) to slot kind `3` (`pfix`). */
// local
/** @param {readonly unknown[]} ks @param {XaiIntIntMap} om @param {bigint} okm @param {XaiIntIntMap} sl @returns {XaiIntIntMap} */
function xavA64GcRefineFxSlots(ks, om, okm, sl) {
  if ((ks === null)) {
    return sl;
  } else {
    const k = head(ks);
    if (((k >= 512n) && (k < 543n) && (!((okm & xavBit(al_wrap((k - 512n)))) === 0n)))) {
      const w = (om.get(k) ?? null);
      const sk = al_map_get_or(sl, w, 2n);
      return xavA64GcRefineFxSlots(tail(ks), om, okm, ((sk === 1n) ? mapPut(sl, w, 3n) : sl));
    } else {
      return xavA64GcRefineFxSlots(tail(ks), om, okm, sl);
    }
  }
}

/** Refine `st` on a fixnum-guard edge (every GPR in bitmask `rm`, its live reg copies, and aliased tagged stack slots). */
// local
/** @param {readonly unknown[]} st @param {bigint} rm @returns {readonly unknown[]} */
function xavA64GcRefineFx(st, rm) {
  const om = al_at(st, 15n);
  const ks = mapKeys(om);
  const rm1 = xavA64GcExpandCopies(ks, om, rm, rm);
  const rm2 = xavA64GcExpandCopies(ks, om, rm1, rm1);
  const okm = (rm2 & ((al_at(st, 6n) | 2080374784n) ^ -1n));
  if ((okm === 0n)) {
    return st;
  } else {
    return xavA64GcMk(al_at(st, 0n), al_at(st, 1n), al_at(st, 2n), al_at(st, 3n), (al_at(st, 4n) & (okm ^ -1n)), (al_at(st, 5n) & (okm ^ -1n)), al_at(st, 6n), al_at(st, 7n), xavA64GcRefineFxSlots(ks, om, okm, al_at(st, 8n)), al_at(st, 9n), al_at(st, 10n), al_at(st, 11n), ((al_at(st, 13n) >= 0n) ? al_at(st, 12n) : 0n), ((al_at(st, 13n) >= 0n) ? al_at(st, 13n) : -2n), (al_at(st, 14n) | okm), om);
  }
}

/** Enqueue successor edge `(tgt-blk . edge-st)` into worklist `(wl . in-map)`. */
// local
/** @param {bigint} bi @param {readonly unknown[]} st @param {readonly unknown[]} wl @param {ReadonlyMap<unknown, unknown>} inM @returns {[readonly unknown[], ReadonlyMap<unknown, unknown>]} */
function xavA64GcPush(bi, st, wl, inM) {
  if ((!inM.has(bi))) {
    return [cons(bi, wl), mapPut(inM, bi, st)];
  } else {
    const old = (inM.get(bi) ?? null);
    const mrg = xavA64GcMerge(old, st);
    if (al_truthy(xavA64GcStEqP(old, mrg))) {
      return [wl, inM];
    } else {
      return [cons(bi, wl), mapPut(inM, bi, mrg)];
    }
  }
}

/** Look up jump table `tlbl` in `jtbls` (`((jtbl-lbl . targets) ...)`), returning its target list or nil. */
// local
/** @param {readonly unknown[]} jtbls @param {string} tlbl @returns {readonly unknown[]} */
function xavA64GcFindJtbl(jtbls, tlbl) {
  if ((jtbls === null)) {
    return null;
  } else if ((pairp(head(jtbls)) && al_equal(head(head(jtbls)), tlbl))) {
    return tail(head(jtbls));
  } else {
    return xavA64GcFindJtbl(tail(jtbls), tlbl);
  }
}

/** Enqueue all local jump-table target blocks of `jtbls` (`((jtbl-lbl . targets) ...)`) from `st`. */
// local
/** @param {readonly unknown[]} jtbls @param {readonly unknown[]} st @param {XaiStrIntMap} l2b @param {readonly unknown[]} wl @param {ReadonlyMap<unknown, unknown>} inM @returns {[readonly unknown[], ReadonlyMap<unknown, unknown>]} */
function xavA64GcPushJtbls(jtbls, st, l2b, wl, inM) {
  if ((jtbls === null)) {
    return [wl, inM];
  } else {
    const ent = head(jtbls);
    if ((pairp(ent) && pairp(tail(ent)))) {
      const [w1, m1] = xavA64GcPushLbls(tail(ent), st, l2b, wl, inM);
      return xavA64GcPushJtbls(tail(jtbls), st, l2b, w1, m1);
    } else {
      return xavA64GcPushJtbls(tail(jtbls), st, l2b, wl, inM);
    }
  }
}

/** Enqueue each label in `lbls` present in `l2b`. */
// local
/** @param {readonly unknown[]} lbls @param {readonly unknown[]} st @param {XaiStrIntMap} l2b @param {readonly unknown[]} wl @param {ReadonlyMap<unknown, unknown>} inM @returns {[readonly unknown[], ReadonlyMap<unknown, unknown>]} */
function xavA64GcPushLbls(lbls, st, l2b, wl, inM) {
  if ((lbls === null)) {
    return [wl, inM];
  } else {
    const bi = al_map_get_or(l2b, xavLblKey(head(lbls)), -1n);
    if ((bi >= 0n)) {
      const [w1, m1] = xavA64GcPush(bi, st, wl, inM);
      return xavA64GcPushLbls(tail(lbls), st, l2b, w1, m1);
    } else {
      return xavA64GcPushLbls(tail(lbls), st, l2b, wl, inM);
    }
  }
}

/** Refine `st1` on a `cbz`-taken / `cbnz`-fallthrough edge for register `br` (zero + GPR/stack-slot tag-test). */
// local
/** @param {readonly unknown[]} st1 @param {bigint} cfxm @param {bigint} cinv @returns {readonly unknown[]} */
function xavA64GcRefineCbz(st1, br, cfxm, cinv) {
  if ((!al_truthy(fixnump(br)))) {
    return st1;
  } else {
    const s0 = xavA64GcRefineZero(st1, br);
    const tfm = (((cinv >= 0n) && (br === cinv) && (!(cfxm === 0n))) ? cfxm : (((br >= 0n) && (br < 31n)) ? al_map_get_or(al_at(st1, 15n), al_wrap((700n + br)), 0n) : 0n));
    const s1 = ((!(tfm === 0n)) ? xavA64GcRefineFx(s0, tfm) : s0);
    if (((br >= 0n) && (br < 31n) && (al_at(s1, 15n)).has(al_wrap((800n + br))))) {
      return xavA64GcRefineSlotPfix(s1, ((al_at(s1, 15n)).get(al_wrap((800n + br))) ?? null));
    } else {
      return s1;
    }
  }
}

/** Worklist CFG fixpoint for AArch64 GC-root value-kind R1-R4 verification on one function. */
// local
/** @param {readonly unknown[]} wl @param {ReadonlyMap<unknown, unknown>} inM @param {readonly unknown[]} bmap @param {readonly unknown[]} imap @param {XaiStrIntMap} l2b @param {readonly unknown[]} jtbls @param {bigint} metaNgc @param {XaiStrSet} sn @param {XaiStrSet} ln @param {XaiStrIntMap} lf @param {string} fnName @param {bigint} steps @param {bigint} lim @returns {[boolean, string]} */
function xavA64GcWl(wl, inM, bmap, imap, l2b, jtbls, metaNgc, sn, ln, lf, fnName, steps, lim) {
  if ((wl === null)) {
    return [true, "OK"];
  } else if ((steps >= lim)) {
    return [null, (fnName + ": AArch64 R1-R4 GC-root verifier worklist limit exceeded")];
  } else {
    const bi = head(wl);
    const rest = tail(wl);
    const st = (inM.get(bi) ?? null);
    const br = al_at(bmap, bi);
    const s = head(br);
    const e = tail(br);
    const lastI = al_wrap((e - 1n));
    const lastIns = ((lastI >= s) ? al_at(imap, lastI) : null);
    const top = (pairp(lastIns) ? head(lastIns) : null);
    const isTerm = (() => {
      switch (top) {
        case sym("b"):
        case sym("bcond"):
        case sym("cbz"):
        case sym("cbnz"):
        case sym("tbz"):
        case sym("tbnz"):
        case sym("ret"):
        case sym("br"):
        case sym("brk"):
        {
          return true;
        }
        default:
        {
          return null;
        }
      }
    })();
    const bodyEnd = (al_truthy(isTerm) ? lastI : e);
    const [ok, st1, msg, dead] = xavA64GcStepBlk(imap, s, bodyEnd, st, metaNgc, sn, ln, lf, fnName);
    if ((!al_truthy(ok))) {
      return [null, msg];
    } else if (al_truthy(dead)) {
      return xavA64GcWl(rest, inM, bmap, imap, l2b, jtbls, metaNgc, sn, ln, lf, fnName, al_wrap((steps + 1n)), lim);
    } else if ((!al_truthy(isTerm))) {
      if ((al_wrap((bi + 1n)) < al_len(bmap))) {
        const [w1, m1] = xavA64GcPush(al_wrap((bi + 1n)), st1, rest, inM);
        return xavA64GcWl(w1, m1, bmap, imap, l2b, jtbls, metaNgc, sn, ln, lf, fnName, al_wrap((steps + 1n)), lim);
      } else {
        return xavA64GcWl(rest, inM, bmap, imap, l2b, jtbls, metaNgc, sn, ln, lf, fnName, al_wrap((steps + 1n)), lim);
      }
    } else if ((al_eq(top, sym("ret")) || al_eq(top, sym("brk")))) {
      return xavA64GcWl(rest, inM, bmap, imap, l2b, jtbls, metaNgc, sn, ln, lf, fnName, al_wrap((steps + 1n)), lim);
    } else if (al_eq(top, sym("br"))) {
      const [isJt, tlbl, _jr] = xavA64MatchJtblBr(imap, s, lastI, xavI1(lastIns));
      const tgts = ((al_truthy(isJt) && stringp(tlbl)) ? xavA64GcFindJtbl(jtbls, tlbl) : null);
      const [w1, m1] = (
  pairp(tgts)
    ? xavA64GcPushLbls(tgts, st1, l2b, rest, inM)
    : xavA64GcPushJtbls(jtbls, st1, l2b, rest, inM)
);
      return xavA64GcWl(w1, m1, bmap, imap, l2b, jtbls, metaNgc, sn, ln, lf, fnName, al_wrap((steps + 1n)), lim);
    } else if (al_eq(top, sym("b"))) {
      const ti = al_map_get_or(l2b, xavLblKey(xavI1(lastIns)), -1n);
      if ((ti >= 0n)) {
        const [w1, m1] = xavA64GcPush(ti, st1, rest, inM);
        return xavA64GcWl(w1, m1, bmap, imap, l2b, jtbls, metaNgc, sn, ln, lf, fnName, al_wrap((steps + 1n)), lim);
      } else {
        return xavA64GcWl(rest, inM, bmap, imap, l2b, jtbls, metaNgc, sn, ln, lf, fnName, al_wrap((steps + 1n)), lim);
      }
    } else {
      const tgt = ((al_eq(top, sym("tbz")) || al_eq(top, sym("tbnz"))) ? xavI3(lastIns) : xavI2(lastIns));
      const ti = al_map_get_or(l2b, xavLblKey(tgt), -1n);
      const cfxm = al_at(st1, 12n);
      const cinv = al_at(st1, 13n);
      const cc = (al_eq(top, sym("bcond")) ? xavI1(lastIns) : "");
      const eqP = (al_equal(cc, "eq") || al_equal(cc, "e"));
      const neP = al_equal(cc, "ne");
      const ccEv = (
        (al_eq(top, sym("bcond")) && (cinv <= -4n) && (cinv >= -19n) && (!(cfxm === 0n)))
          ? xavA64NzcvCcEval(cc, al_wrap((-4n - cinv)))
          : -1n
      );
      const stT = xavA64GcBcondSlotPfix(
        xavA64GcFxvBcond(
          ((al_eq(top, sym("bcond")) && al_truthy(eqP) && (cinv === -1n) && (!(cfxm === 0n))) ? xavA64GcRefineFx(st1, cfxm) : ((ccEv === 0n) ? xavA64GcRefineFx(st1, cfxm) : (al_eq(top, sym("cbz")) ? xavA64GcRefineCbz(st1, xavI1(lastIns), cfxm, cinv) : ((al_eq(top, sym("cbnz")) &&
            al_truthy(fixnump(xavI1(lastIns))) &&
            (xavI1(lastIns) >= 0n) &&
            (xavI1(lastIns) < 31n) &&
            (al_at(st1, 15n)).has(al_wrap((750n + xavI1(lastIns))))) ? xavA64GcRefineFx(st1, ((al_at(st1, 15n)).get(al_wrap((750n + xavI1(lastIns)))) ?? null)) : st1)))),
          cc,
          true
        ),
        top,
        eqP
      );
      const stF = xavA64GcBcondSlotPfix(
        xavA64GcFxvBcond(
          ((al_eq(top, sym("bcond")) && al_truthy(neP) && (cinv === -1n) && (!(cfxm === 0n))) ? xavA64GcRefineFx(st1, cfxm) : ((ccEv === 1n) ? xavA64GcRefineFx(st1, cfxm) : (al_eq(top, sym("cbnz")) ? xavA64GcRefineCbz(st1, xavI1(lastIns), cfxm, cinv) : ((al_eq(top, sym("cbz")) &&
            al_truthy(fixnump(xavI1(lastIns))) &&
            (xavI1(lastIns) >= 0n) &&
            (xavI1(lastIns) < 31n) &&
            (al_at(st1, 15n)).has(al_wrap((750n + xavI1(lastIns))))) ? xavA64GcRefineFx(st1, ((al_at(st1, 15n)).get(al_wrap((750n + xavI1(lastIns)))) ?? null)) : st1)))),
          cc,
          null
        ),
        top,
        neP
      );
      const [w1, m1] = ((ti >= 0n) ? xavA64GcPush(ti, stT, rest, inM) : [rest, inM]);
      const [w2, m2] = ((al_wrap((bi + 1n)) < al_len(bmap)) ? xavA64GcPush(al_wrap((bi + 1n)), stF, w1, m1) : [w1, m1]);
      return xavA64GcWl(w2, m2, bmap, imap, l2b, jtbls, metaNgc, sn, ln, lf, fnName, al_wrap((steps + 1n)), lim);
    }
  }
}

/** Verify R1-R4 GC-root value-kind invariants on one AArch64 MIR function entry `fent`. */
// local
/** @param {readonly unknown[]} fent @param {XaiStrSet} sn @param {XaiStrSet} ln @param {XaiStrIntMap} lf @returns {[boolean, string]} */
function xavA64GcVerifyFn(fent, lmod, cfg, sn, ln, lf) {
  const fnName = nth(0n, fent);
  const metaNgc = nth(1n, fent);
  const insts = nth(4n, fent);
  const jtbls = ((xavListLen(fent) >= 6n) ? nth(5n, fent) : null);
  const imap = (pairp(cfg) ? nth(0n, cfg) : vec(...insts));
  const ix = (pairp(cfg) ? null : xavA64IndexLoop(insts, 0n, 0n, 0n, null, null, new Map(), new Map()));
  const bmap = (pairp(cfg) ? nth(1n, cfg) : vec(...(nth(0n, ix))));
  const l2b = (pairp(cfg) ? nth(3n, cfg) : nth(1n, ix));
  const nb = al_len(bmap);
  const [epfix, expfix] = xavA64GcEntryPfix(fent, lmod);
  return xavA64GcWl([0n], mapPut(new Map(), 0n, xavA64GcEntrySt(epfix, expfix)), bmap, imap, l2b, jtbls, metaNgc, sn, ln, lf, fnName, 0n, al_wrap((256n + al_wrap((nb * 32n)))));
}

/** Verify R1-R4 GC-root value-kind invariants across all AArch64 MIR functions in `mir-fns`. */
/** @param {readonly unknown[]} mirFns @param {ReadonlyMap<unknown, unknown>} cfgm @param {XaiStrSet} strictNoalloc @returns {[boolean, string]} */
function xavA64GcR14VerifyMod(mirFns, lmod, cfgm, strictNoalloc) {
  const ln = xavA64GcLocalNogc(mirFns, cfgm, strictNoalloc);
  const lf = xavA64GcAddFixvecs(mirFns, lmod, xavA64GcLocalFixret(mirFns, lmod));
  return xavA64GcVerifyModLoop(mirFns, lmod, cfgm, strictNoalloc, ln, lf);
}

/** Loop verifying every function in `fents` under `xav-a64-gc-verify-fn`. */
// local
/** @param {readonly unknown[]} fents @param {ReadonlyMap<unknown, unknown>} cfgm @param {XaiStrSet} sn @param {XaiStrSet} ln @param {XaiStrIntMap} lf @returns {[boolean, string]} */
function xavA64GcVerifyModLoop(fents, lmod, cfgm, sn, ln, lf) {
  if ((fents === null)) {
    return [true, "OK"];
  } else {
    const fe = head(fents);
    const nm = ((pairp(fe) && stringp(nth(0n, fe))) ? nth(0n, fe) : "");
    const [ok, msg] = xavA64GcVerifyFn(fe, lmod, al_map_get_or(cfgm, nm, null), sn, ln, lf);
    if ((!al_truthy(ok))) {
      return [null, msg];
    } else {
      return xavA64GcVerifyModLoop(tail(fents), lmod, cfgm, sn, ln, lf);
    }
  }
}

