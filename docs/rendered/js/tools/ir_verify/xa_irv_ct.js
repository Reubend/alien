// [Alien pure view (js) | 230 fns, 0 structs | 4 effectful]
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
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Register accessor (an absent register is fail-closed top). */
/** @param {bigint} r */
function xcbReg(st, r) {
  const v = ((al_at(st, 0n)).get(r) ?? null);
  if ((v === null)) {
    return xctTop();
  } else {
    return v;
  }
}

/** Pseudo-register key for the upper 128 bits ymm[255:128] of x86-64 vector register x (0..15). */
/** @param {bigint} x @returns {string} */
function xcbYhKey(x) {
  return ("yh" + al_str(x));
}

/** Upper 128-bit lane abstract value of x86-64 ymm register x (0..15), fail-closed top when absent. */
/** @param {bigint} x */
function xcbYh(st, x) {
  const v = ((al_at(st, 0n)).get(xcbYhKey(x)) ?? null);
  if ((v === null)) {
    return xctTop();
  } else {
    return v;
  }
}

/** Full 256-bit x86-64 ymm register x (0..15): join of low 128 bits regs[16+x] and upper 128 bits yh[x]. */
/** @param {bigint} x */
function xcbYmm(st, x) {
  return xctJoin(xcbReg(st, al_wrap((16n + x))), xcbYh(st, x));
}

/** Write the upper 128-bit lane of x86-64 ymm register x (0..15). */
/** @param {bigint} x */
function xcbSetYh(st, x, av) {
  return [mapPut(al_at(st, 0n), xcbYhKey(x), av), al_at(st, 1n), al_at(st, 2n), al_at(st, 3n)];
}

/** Write both the low 128-bit lane regs[16+x] and the upper 128-bit lane yh[x] of ymm register x (0..15). */
/** @param {bigint} x */
function xcbSetYmm(st, x, lo, hi) {
  return xcbSetYh(xcbSet(st, al_wrap((16n + x)), lo), x, hi);
}

/** Clear the upper 128-bit lanes of ymm0..ymm15 (x86-64 vzeroupper). */
/** @param {bigint} r */
function xcbVzeroupper(st, r) {
  if ((r >= 16n)) {
    return st;
  } else {
    return xcbVzeroupper(xcbSetYh(st, r, xctConst(0n)), al_wrap((r + 1n)));
  }
}

/** True when lbl is the table label of an audited jump-table entry belonging to the current function. */
/** @param {XaiCfgMap} c @returns {boolean} */
function xcbFnHasJtblP(c, lbl) {
  return (
    stringp(lbl)
      ? xavListAnyP(
        ((jt) => {
          return (pairp(jt) && al_equal(head(jt), lbl));
        }),
        (c.get("jtbls") ?? null)
      )
      : null
  );
}

/** Number of target slots in the function's jump table tlbl (0 when absent or empty). */
/** @param {XaiCfgMap} c @param {string} tlbl @returns {bigint} */
function xcbJtblSpan(c, tlbl) {
  return xavListFold(
    ((acc, jt) => {
      if ((pairp(jt) && al_equal(head(jt), tlbl))) {
        return al_wrap((acc + xavListLen(tail(jt))));
      } else {
        return acc;
      }
    }),
    0n,
    (c.get("jtbls") ?? null)
  );
}

/** Jump-table label when [b + ix*8] loads an audited in-range (0 <=u ix < span) entry from a public jtb base, else nil. */
/** @param {XaiCfgMap} c @param {bigint} b @param {bigint} ix */
function xcbJtblLoadLbl(c, st, b, ix) {
  const tl = xcbJtbOf(st, b);
  const span = ((tl === null) ? 0n : xcbJtblSpan(c, tl));
  const bv = xcbReg(st, b);
  const ixv = xcbReg(st, ix);
  const uub = xctUubOf(ixv);
  if (((!(tl === null)) &&
    (span > 0n) &&
    (!al_truthy(xctS(bv))) &&
    (!al_truthy(xctS(ixv))) &&
    al_truthy(xctScalarP(ixv)) &&
    (!(uub === null)) &&
    (uub <= span))) {
    return tl;
  } else {
    return null;
  }
}

/** Record in block-local loc that register r's current VN holds the base address of jump table lbl. */
/** @param {bigint} r @param {string} lbl */
function xcbMarkJtb(st, r, lbl) {
  const vn = xcbVn(st, r);
  if ((vn === null)) {
    return st;
  } else {
    return [al_at(st, 0n), al_at(st, 1n), al_at(st, 2n), mapPut(al_at(st, 3n), ("jtb:" + vn), lbl)];
  }
}

/** Record in block-local loc that register r's current VN holds a target loaded from jump table lbl. */
/** @param {bigint} r @param {string} lbl */
function xcbMarkJtt(st, r, lbl) {
  const vn = xcbVn(st, r);
  if ((vn === null)) {
    return st;
  } else {
    return [al_at(st, 0n), al_at(st, 1n), al_at(st, 2n), mapPut(al_at(st, 3n), ("jtt:" + vn), lbl)];
  }
}

/** Jump-table label whose base address register r's current VN holds, or nil. */
/** @param {bigint} r */
function xcbJtbOf(st, r) {
  const vn = xcbVn(st, r);
  if ((vn === null)) {
    return null;
  } else {
    return ((al_at(st, 3n)).get(("jtb:" + vn)) ?? null);
  }
}

/** Jump-table label whose loaded target register r's current VN holds, or nil. */
/** @param {bigint} r */
function xcbJttOf(st, r) {
  const vn = xcbVn(st, r);
  if ((vn === null)) {
    return null;
  } else {
    return ((al_at(st, 3n)).get(("jtt:" + vn)) ?? null);
  }
}

/** Write register r, dropping its block-local identity. */
/** @param {bigint} r */
function xcbSet(st, r, av) {
  return [mapPut(al_at(st, 0n), r, av), al_at(st, 1n), al_at(st, 2n), mapDel(al_at(st, 3n), r)];
}

/** Write register r with a known dynamic value number vn (nil = unknown). */
/** @param {bigint} r */
function xcbSetVn(st, r, av, vn) {
  const st2 = xcbSet(st, r, av);
  if ((vn === null)) {
    return st2;
  } else {
    return [al_at(st2, 0n), al_at(st2, 1n), al_at(st2, 2n), mapPut(al_at(st2, 3n), r, vn)];
  }
}

/** Dynamic value number of register r in the current block, or nil. */
/** @param {bigint} r */
function xcbVn(st, r) {
  return ((al_at(st, 3n)).get(r) ?? null);
}

/** Record that value number vn is (shl orig 3) in the current block. */
function xcbSetSh3(st, vn, orig) {
  if (((vn === null) || (orig === null))) {
    return st;
  } else {
    return [al_at(st, 0n), al_at(st, 1n), al_at(st, 2n), mapPut(al_at(st, 3n), ("h" + al_str(vn)), orig)];
  }
}

/** Flags accessor: (vec s src). */
function xcbFlags(st) {
  return al_at(st, 1n);
}

/** Replace the flags (the optional third flags element records (vn-of-left . right-non-negative) for compares). */
function xcbSetFlags(st, s, src) {
  return [al_at(st, 0n), [s, src, null], al_at(st, 2n), al_at(st, 3n)];
}

/** Replace the flags, recording compare operand facts x. */
function xcbSetFlagsX(st, s, src, x) {
  return [al_at(st, 0n), [s, src, x], al_at(st, 2n), al_at(st, 3n)];
}

/** Replace the flags, recording compare operand facts x and the right operand's known value k (see `xcb-small-k`). */
function xcbSetFlagsXk(st, s, src, x, k) {
  return [al_at(st, 0n), [s, src, x, k], al_at(st, 2n), al_at(st, 3n)];
}

/** Known right operand value recorded by the last compare, or nil. */
function xcbFlagsK(fl) {
  if ((al_len(fl) > 3n)) {
    return al_at(fl, 3n);
  } else {
    return null;
  }
}

/** Upper bound of b when it is a public scalar known to lie in [0, 2^16), else nil. */
function xcbSmallK(b) {
  if (((!al_truthy(xctS(b))) && (xctRs(b) === null) && (xctSo(b) === null))) {
    if (al_truthy(xctKnownP(b))) {
      return xctKo(b);
    } else if ((al_truthy(xctNn(b)) && numberp(xctMaxOf(b)) && (xctMaxOf(b) <= 65535n))) {
      return xctMaxOf(b);
    } else if (al_truthy(xctHz(b))) {
      return 65535n;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Signed upper-bound refinement for an edge on which the last public compare x < K or x <= K holds (K below 2^16):
 * every non-negative public pure scalar register or active aligned stack slot holding x's VN lies in [0, 2^16), and
 * when x = orig << 3 for a non-negative fixnum pure scalar orig (0 <= orig < 2^60, so orig << 3 cannot wrap), every
 * public pure scalar register or active slot holding orig lies in [0, 2^16) too.
 */
/** @param {boolean} holds */
function xcbUbRefine(st, sp, fl, holds) {
  const x = al_at(fl, 2n);
  if (((!al_truthy(holds)) || al_truthy(al_at(fl, 0n)) || (!pairp(x)) || (xcbFlagsK(fl) === null))) {
    return st;
  } else {
    const st1 = xcbVnMap(st, sp, head(x), ((v) => {
      if ((al_truthy(xctNn(v)) && (!al_truthy(xctS(v))))) {
        return mapPut(mapPut(xctWithNn(v), 3n, true), 4n, true);
      } else {
        return v;
      }
    }));
    const orig = ((al_at(st1, 3n)).get(("h" + al_str(head(x)))) ?? null);
    if ((orig === null)) {
      return st1;
    } else {
      return xcbVnMap(st1, sp, orig, ((v) => {
        if ((al_truthy(xctNn(v)) && al_truthy(xctFx(v)) && (!al_truthy(xctS(v))))) {
          return mapPut(mapPut(xctWithNn(v), 3n, true), 4n, true);
        } else {
          return v;
        }
      }));
    }
  }
}

/** Current rsp offset relative to the entry rsp, or nil when untracked. */
function xcbSp(st) {
  return xctSo(xcbReg(st, 4n));
}

/** Current stack pointer offset relative to function entry (rsp = 4 on x86-64, sp = 31 on AArch64), or nil. */
/** @param {XaiCfgMap} c */
function xcbCurSp(c, st) {
  return xctSo(xcbReg(st, al_map_get_or(c, "spreg", 4n)));
}

/** True when aligned 8-byte slot off lies fully within the currently allocated private frame [sp, 0). */
/** @returns {boolean} */
function xcbActiveSlotP(sp, off) {
  return (
    al_truthy(fixnump(sp))
      ? (
        al_truthy(fixnump(off))
          ? (al_bool((off >= sp)) && (al_bool((off < 0n)) && al_bool(((off & 7n) === 0n))))
          : null
      )
      : null
  );
}

/** Stack slot read (missing, caller-frame, untracked-sp, or below-sp slots are fail-closed top). */
/** @param {bigint} off */
function xcbSlot(st, sp, off) {
  const v = ((al_at(st, 2n)).get(off) ?? null);
  if (((v === null) || (!(al_truthy(xcbActiveSlotP(sp, off)))))) {
    return xctTop();
  } else {
    return v;
  }
}

/**
 * Stack slot write, always invalidating any block-local value number attached to slot off; writes outside the
 * active private frame [sp, 0) drop the slot instead of recording stale memory.
 */
/** @param {bigint} off */
function xcbSetSlot(st, sp, off, av) {
  const s = (
    al_truthy(xcbActiveSlotP(sp, off))
      ? mapPut(al_at(st, 2n), off, av)
      : mapDel(al_at(st, 2n), off)
  );
  return [al_at(st, 0n), al_at(st, 1n), s, mapDel(al_at(st, 3n), ("sv" + al_str(off)))];
}

/** Stack slot write recording a block-local value number only for an active aligned private slot holding a pure public scalar. */
/** @param {bigint} off */
function xcbSetSlotVn(st, sp, off, av, vn) {
  const st2 = xcbSetSlot(st, sp, off, av);
  if ((al_truthy(xcbActiveSlotP(sp, off)) &&
    (!(vn === null)) &&
    (!al_truthy(xctS(av))) &&
    (xctRs(av) === null) &&
    (xctSo(av) === null))) {
    return [
      al_at(st2, 0n),
      al_at(st2, 1n),
      al_at(st2, 2n),
      mapPut(al_at(st2, 3n), ("sv" + al_str(off)), cons(off, vn))
    ];
  } else {
    return st2;
  }
}

/** Drop every stack slot and block-local slot VN outside the active private frame [sp, 0) (all of them when sp is nil). */
function xcbKillBelowSp(st, sp) {
  const slots = (
    (sp === null)
      ? new Map()
      : xavListFold(
        ((acc, k) => {
          if ((numberp(k) && al_truthy(xcbActiveSlotP(sp, k)))) {
            return acc;
          } else {
            return mapDel(acc, k);
          }
        }),
        al_at(st, 2n),
        mapKeys(al_at(st, 2n))
      )
  );
  const loc = xavListFold(
    ((acc, k) => {
      if ((stringp(k) && al_truthy(xavStrStartsWithP(k, "sv")))) {
        const e = (acc.get(k) ?? null);
        if ((pairp(e) && numberp(head(e)) && al_truthy(xcbActiveSlotP(sp, head(e))))) {
          return acc;
        } else {
          return mapDel(acc, k);
        }
      } else {
        return acc;
      }
    }),
    al_at(st, 3n),
    mapKeys(al_at(st, 3n))
  );
  return [al_at(st, 0n), al_at(st, 1n), slots, loc];
}

/**
 * Reconcile stack-slot lifetimes after one instruction stepped st0 -> st1: an untracked or discontinuous stack
 * pointer drops all tracked slots and slot VNs, and any stack shrink drops released slots below the new sp.
 */
/** @param {XaiCfgMap} c */
function xcbSpNorm(c, st0, st1) {
  if ((st1 === null)) {
    return null;
  } else {
    const sp0 = xcbCurSp(c, st0);
    const sp1 = xcbCurSp(c, st1);
    if (((sp0 === null) || (sp1 === null))) {
      return xcbKillBelowSp(st1, null);
    } else if ((sp1 > sp0)) {
      return xcbKillBelowSp(st1, sp1);
    } else {
      return st1;
    }
  }
}

/** Drop every block-local stack-slot value number (used across runtime calls, unattributed writes, and fail-closed stores). */
function xcbDropSv(st) {
  return [
    al_at(st, 0n),
    al_at(st, 1n),
    al_at(st, 2n),
    xavListFold(
      ((acc, k) => {
        if ((stringp(k) && al_truthy(xavStrStartsWithP(k, "sv")))) {
          return mapDel(acc, k);
        } else {
          return acc;
        }
      }),
      al_at(st, 3n),
      mapKeys(al_at(st, 3n))
    )
  ];
}

/** Set rsp to offset off. */
function xcbSetSp(st, off) {
  return xcbSet(st, 4n, xctMk(null, 0n, 0n, null, null, null, off));
}

/** Join two register/slot maps pointwise; keys missing on one side become top (uninitialized on that path). */
/** @param {XctAmap} a @param {XctAmap} b @returns {XctAmap} */
function xcbJoinMap(a, b) {
  const ks = mapKeys(xavMapUnion(xcbKeyset(a), xcbKeyset(b)));
  return xavListFold(
    ((acc, k) => {
      const x = (a.get(k) ?? null);
      const y = (b.get(k) ?? null);
      return mapPut(acc, k, (((x === null) || (y === null)) ? xctTop() : xctJoin(x, y)));
    }),
    new Map(),
    ks
  );
}

/** The key set of a map as a set map. */
/** @param {XctAmap} m @returns {XctAmap} */
function xcbKeyset(m) {
  return xavBuildSetLoop(mapKeys(m), new Map());
}

/** Join two machine states (nil = unreached), dropping tracked stack slots whenever the joined stack pointer is untracked. */
/** @param {bigint} spk */
function xcbJoin(a, b, spk) {
  if ((a === null)) {
    if ((b === null)) {
      return null;
    } else {
      return xcbKillBelowSp(b, xctSo(xcbReg(b, spk)));
    }
  } else if ((b === null)) {
    return xcbKillBelowSp(a, xctSo(xcbReg(a, spk)));
  } else {
    const fa = al_at(a, 1n);
    const fb = al_at(b, 1n);
    const regs = xcbJoinMap(al_at(a, 0n), al_at(b, 0n));
    const sp = (() => {
      const v = (regs.get(spk) ?? null);
      if ((v === null)) {
        return null;
      } else {
        return xctSo(v);
      }
    })();
    return [
      regs,
      [
        al_or(al_at(fa, 0n), () => al_at(fb, 0n)),
        (al_equal(al_at(fa, 1n), al_at(fb, 1n)) ? al_at(fa, 1n) : null),
        null
      ],
      ((sp === null) ? new Map() : xcbJoinMap(al_at(a, 2n), al_at(b, 2n))),
      new Map()
    ];
  }
}

/** Canonical string of a register map (for change detection and call keys). */
/** @param {XctAmap} m @returns {string} */
function xcbSerMap(m) {
  return xavListFold(
    ((acc, k) => {
      return (acc + " " + al_str(k) + "=" + xctSer((m.get(k) ?? null)));
    }),
    "",
    mapKeys(m)
  );
}

/** Canonical string of a state. */
/** @returns {string} */
function xcbSer(st) {
  if ((st === null)) {
    return "_";
  } else {
    return (xcbSerMap(al_at(st, 0n)) + "|" + al_str(al_at(al_at(st, 1n), 0n)) + al_str(al_at(al_at(st, 1n), 1n)) + "|" + xcbSerMap(al_at(st, 2n)));
  }
}

/** Location string for violation messages. */
/** @param {XaiCfgMap} c @param {bigint} idx @returns {string} */
function xcbWhere(c, idx) {
  const iv = (c.get("iv") ?? null);
  return ("[B] " + (c.get("fnname") ?? null) + " (" + (c.get("fn") ?? null) + "): inst " + al_str(idx) + ((vecp(iv) && (idx >= 0n) && (idx < al_len(iv))) ? (" " + al_str(al_at(iv, idx))) : ""));
}

/** True when cc is one of the 14 canonical x86-64 condition-code mnemonics accepted by xa-cc-code. */
/** @returns {boolean} */
function xcbCcOkP(cc) {
  return (
    stringp(cc) &&
    (
      al_equal(cc, "o") ||
      (
        al_equal(cc, "no") ||
        (
          al_equal(cc, "b") ||
          (
            al_equal(cc, "ae") ||
            (
              al_equal(cc, "e") ||
              (
                al_equal(cc, "ne") ||
                (
                  al_equal(cc, "be") ||
                  (
                    al_equal(cc, "a") ||
                    (
                      al_equal(cc, "s") ||
                      (
                        al_equal(cc, "ns") ||
                        (al_equal(cc, "l") || (al_equal(cc, "ge") || (al_equal(cc, "le") || al_equal(cc, "g"))))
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

/** Canonical x86-64 condition-code name (only the 14 names encoded by xa-cc-code are accepted; aliases fail closed). */
/** @param {string} cc @returns {string} */
function xcbCc(cc) {
  if (al_truthy(xcbCcOkP(cc))) {
    return cc;
  } else {
    return "";
  }
}

/**
 * Decide condition cc from a flags source: 1 always, 0 never, -1 data dependent. Sources: ("eq") ZF=1 CF=SF=OF=0,
 * ("zf" z) only ZF known, ("vals" x y) a compare of two known small non-negative integers.
 */
/** @param {string} cc0 @returns {bigint} */
function xcbDecide(cc0, src) {
  const cc = xcbCc(cc0);
  const k = (pairp(src) ? head(src) : null);
  if ((k === null)) {
    return -1n;
  } else if (al_equal(k, "eq")) {
    if ((al_equal(cc, "e") ||
      al_equal(cc, "ae") ||
      al_equal(cc, "be") ||
      al_equal(cc, "ns") ||
      al_equal(cc, "no") ||
      al_equal(cc, "ge") ||
      al_equal(cc, "le"))) {
      return 1n;
    } else if ((al_equal(cc, "ne") ||
      al_equal(cc, "b") ||
      al_equal(cc, "a") ||
      al_equal(cc, "s") ||
      al_equal(cc, "o") ||
      al_equal(cc, "l") ||
      al_equal(cc, "g"))) {
      return 0n;
    } else {
      return -1n;
    }
  } else if (al_equal(k, "zf")) {
    if (al_equal(cc, "e")) {
      return nth(1n, src);
    } else if (al_equal(cc, "ne")) {
      return al_wrap((1n - nth(1n, src)));
    } else {
      return -1n;
    }
  } else if (al_equal(k, "no-ovf")) {
    if (al_equal(cc, "o")) {
      return 0n;
    } else if (al_equal(cc, "no")) {
      return 1n;
    } else {
      return -1n;
    }
  } else if (al_equal(k, "vals")) {
    return xcbDecideVals(cc, nth(1n, src), nth(2n, src));
  } else {
    return -1n;
  }
}

/** Decide cc for cmp x, y over small non-negative integers (signed and unsigned orders agree, no overflow). */
/** @param {string} cc @param {bigint} x @param {bigint} y @returns {bigint} */
function xcbDecideVals(cc, x, y) {
  const r = (al_equal(cc, "e") ? al_bool((x === y)) : (al_equal(cc, "ne") ? al_bool((!(x === y))) : ((al_equal(cc, "b") || al_equal(cc, "l") || al_equal(cc, "s")) ? al_bool((x < y)) : ((al_equal(cc, "ae") || al_equal(cc, "ge") || al_equal(cc, "ns")) ? al_bool((x >= y)) : ((al_equal(cc, "be") || al_equal(cc, "le")) ? al_bool((x <= y)) : ((al_equal(cc, "a") || al_equal(cc, "g")) ? al_bool((x > y)) : (al_equal(cc, "o") ? null : (al_equal(cc, "no") ? true : sym("unk")))))))));
  if (al_eq(r, sym("unk"))) {
    return -1n;
  } else if (al_truthy(r)) {
    return 1n;
  } else {
    return 0n;
  }
}

/** Flags source for a compare of a and b (same-p = same dynamic value). */
/** @param {boolean} sameP */
function xcbCmpSrc(a, b, sameP) {
  if (al_truthy(sameP)) {
    return ["eq"];
  } else if (((!(xctSo(a) === null)) && (!(xctSo(b) === null)) && (xctSo(a) === xctSo(b)))) {
    return ["eq"];
  } else if ((al_truthy(xctKnownP(a)) && al_truthy(xctKnownP(b)))) {
    return ["vals", xctKo(a), xctKo(b)];
  } else if ((!(((xctKz(a) & xctKo(b)) | (xctKo(a) & xctKz(b))) === 0n))) {
    return ["zf", 0n];
  } else {
    return null;
  }
}

/** Flags source for a logic result r (and/or/xor/test: CF=OF=0). */
function xcbLogicSrc(r) {
  if ((al_truthy(xctKnownP(r)) && (xctKo(r) === 0n))) {
    return ["eq"];
  } else if ((!(xctKo(r) === 0n))) {
    return ["zf", 0n];
  } else {
    return null;
  }
}

/** Flags source for an arithmetic result r (only ZF can be known). */
function xcbArithSrc(r) {
  if ((al_truthy(xctKnownP(r)) && (xctKo(r) === 0n))) {
    return ["zf", 1n];
  } else if ((!(xctKo(r) === 0n))) {
    return ["zf", 0n];
  } else {
    return null;
  }
}

/** Sink checks for a memory operand [base + idx*scale + disp]: secret base or index registers leak the address. */
/** @param {XaiCfgMap} c @param {bigint} b @param {bigint} ix @param {bigint} idx @returns {XaiCfgMap} */
function xcbAddrCheck(c, st, b, ix, idx) {
  const c1 = (
    al_truthy(xctS(xcbReg(st, b)))
      ? xctViol(c, (xcbWhere(c, idx) + ": secret base address register in memory operand"))
      : c
  );
  if (((ix >= 0n) && al_truthy(xctS(xcbReg(st, ix))))) {
    return xctViol(c1, (xcbWhere(c, idx) + ": secret index register in memory operand (secret table lookup)"));
  } else {
    return c1;
  }
}

/**
 * Abstract value loaded with width w bytes from taint s and range flag fx (signed-p: sign-extending load); raw-p
 * means the bytes come from raw data or header words, never from a stored pointer. Any other load may carry a
 * pointer's bytes back (a 16- or 32-byte load in a vector lane, or a sub-word load whose halves reassemble a pointer
 * to public data that xor with another pointer would re-attribute), so it is unattributed.
 */
/** @param {bigint} w @param {boolean} signedP @param {boolean} rawP */
function xcbLoadedAv(s, fx_2, w, signedP, rawP) {
  const rs = (al_truthy(rawP) ? null : xctUnkRs());
  if ((w === 8n)) {
    return xctMk(s, 0n, 0n, null, fx_2, rs, null);
  } else if ((w > 8n)) {
    return xctMk(s, 0n, 0n, null, null, rs, null);
  } else if (al_truthy(signedP)) {
    return xctMk(s, 0n, 0n, null, true, rs, null);
  } else {
    return xctZext(xctMk(s, 0n, 0n, null, null, rs, null), al_wrap((w * 8n)));
  }
}

/**
 * Narrow a stack or thread-context slot value to a w-byte load (signed-p: sign-extending). The low bytes of a
 * pointer keep its region set (xct-mem-rs), so a pointer reassembled from partial loads still reaches its regions.
 */
/** @param {bigint} w @param {boolean} signedP */
function xcbNarrow(v, w, signedP) {
  if ((w >= 8n)) {
    return v;
  } else if (al_truthy(signedP)) {
    return xctMk(xctS(v), 0n, 0n, null, true, xctMemRs(v), null);
  } else {
    return xctZext(xctWithRs(v, xctMemRs(v), null), al_wrap((w * 8n)));
  }
}

/**
 * Width- and alignment-aware TCB load: (values c av). A load outside the 128 KiB block fails closed, and so does any
 * load that overlaps the self-pointer word [0, 8) but the exact word, which reads the TCB address (xcb-tc-self-av).
 * Otherwise an aligned access within one word narrows the path-tracked slot (or its "gs" fallback, xcb-tc-path-load)
 * and any other access joins every overlapped aligned slot (xct-tc-load-span) and narrows a sub-word result; both
 * join the "tcb" region taint.
 */
/** @param {XaiCfgMap} c @param {bigint} off @param {bigint} w @param {boolean} signedP @param {string} where */
function xcbTcLoadW(c, st, off, w, signedP, where) {
  if ((!(al_truthy(xctTcInBlockP(off, w))))) {
    return [xctViol(c, (where + ": thread-context load outside the 128 KiB block (fail closed)")), xcbNarrow(xctTop(), w, signedP)];
  } else if (((off === 0n) && (w === 8n))) {
    return xcbTcSelfAv(c, st, where);
  } else if (al_truthy(xctTcSelfOverlapP(off, w))) {
    return [xctViol(
      c,
      (where + ": partial or unaligned load of the TCB self-pointer word [0, 8) (fail closed)")
    ), xcbNarrow(xctTop(), w, signedP)];
  } else if ((((off & 7n) === 0n) && (w <= 8n))) {
    const [c1, v0] = xcbTcPathLoad(c, st, off, where);
    return [c1, xcbNarrow(xcaTcRegionJoin(c1, v0), w, signedP)];
  } else {
    const [c1, v0] = xctTcLoadSpan(c, off, w, where);
    const v1 = xcaTcRegionJoin(c1, v0);
    return [c1, ((w < 8n) ? xcbNarrow(v1, w, signedP) : v1)];
  }
}

/**
 * The TCB address read from the self-pointer word [0, 8) (`mov r, gs:[0]`, or any exact load of the word through a
 * TCB pointer on either ISA): (values c av), the TCB pointer while this path still holds "tcself" (the entry state
 * seeds it; a store that may overwrite the word drops it, also in a callee whose exit state comes back), else a
 * violation and top. A sticky secret unattributed store ("unkst") joins the "tcb" region taint, as for every TCB read.
 */
/** @param {XaiCfgMap} c @param {string} where */
function xcbTcSelfAv(c, st, where) {
  const sv = ((al_at(st, 0n)).get("tcself") ?? null);
  if (((sv === null) || al_truthy(xctTopLikeP(sv)))) {
    return [xctViol(
      c,
      (where + ": TCB self-pointer word [0, 8) read after a store that may have overwritten it (fail closed)")
    ), xctTop()];
  } else {
    return [c, (al_truthy((c.get("unkst") ?? null)) ? xcaTcRegionJoin(c, xcaTcAv()) : xcaTcAv())];
  }
}

/**
 * Validate memory operand registers and displacement for the target architecture (x86-64 requires GPRs 0..15,
 * SIB index != rsp, and signed i32 displacement; AArch64 requires base 0..31, index -1 or 0..30, and offset in
 * [-1024, 65520]); returns nil when valid or a fail-closed diagnostic suffix.
 */
/** @param {XaiCfgMap} c @returns {(string | null)} */
function xcbMemOpErr(c, b, ix, disp) {
  if (al_equal((c.get("arch") ?? null), "a64")) {
    if ((!(al_truthy(fixnump(b)) && (b >= 0n) && (b <= 31n)))) {
      return "invalid AArch64 base register in memory operand (fail closed)";
    } else if ((!(al_equal(ix, -1n) || (al_truthy(fixnump(ix)) && (ix >= 0n) && (ix <= 30n))))) {
      return "invalid AArch64 index register in memory operand (fail closed)";
    } else if ((!(al_truthy(fixnump(disp)) && (disp >= -1024n) && (disp <= 65520n)))) {
      return "memory displacement out of AArch64 range (fail closed)";
    } else {
      return null;
    }
  } else if ((!al_truthy(xavRegOkP(b)))) {
    return "invalid base register in memory operand (fail closed)";
  } else if ((!(al_equal(ix, -1n) || (al_truthy(xavRegOkP(ix)) && (!(ix === 4n)))))) {
    return "invalid or rsp SIB index register in memory operand (fail closed)";
  } else if ((!al_truthy(xavI32OkP(disp)))) {
    return "memory displacement out of x86-64 i32 range (fail closed)";
  } else {
    return null;
  }
}

/** Load w bytes from [b + ix + disp] with unscaled index (scale 1, ix = -1 for none): (values c av). */
/** @param {XaiCfgMap} c @param {bigint} w @param {boolean} signedP @param {bigint} idx */
function xcbLoad(c, st, b, ix, disp, w, signedP, idx) {
  return xcbLoadSc(c, st, b, ix, 1n, disp, w, signedP, idx);
}

/**
 * Load w bytes from [b + ix*sc + disp] (ix = -1 for none): (values c av). A frame address in either register is a
 * stack access (an indexed one is top), and the regions an index register may point into join the base's
 * (xcb-access-base), so a pointer difference in ix cannot read another region's data as the base's. A load through a
 * TCB pointer at an unknown offset (indexed, or a computed base) may read any word, inside the block or not (a
 * secret stack slot, the self-pointer word, a partial word), so it is fail-closed top and never reads "tcb".
 */
/** @param {XaiCfgMap} c @param {bigint} sc @param {bigint} w @param {boolean} signedP @param {bigint} idx */
function xcbLoadSc(c, st, b, ix, sc, disp, w, signedP, idx) {
  const merr = xcbMemOpErr(c, b, ix, disp);
  if ((!(merr === null))) {
    return [xctViol(c, (xcbWhere(c, idx) + ": " + merr)), xcbNarrow(xctTop(), w, signedP)];
  } else {
    const c1 = xcbAddrCheck(c, st, b, ix, idx);
    const base = xcbReg(st, b);
    const ixv = ((ix >= 0n) ? xcbReg(st, ix) : null);
    const so = xctSo(base);
    const tcP = al_or(xcaTcP(base), () => ((ix >= 0n) ? xcaTcP(ixv) : null));
    const tco = ((al_truthy(tcP) && (ix < 0n)) ? xcaTcOff(base, disp) : null);
    if (((!(so === null)) && (ix < 0n))) {
      const off = xcbFxAdd(so, disp);
      const end = ((off === null) ? null : xcbFxAdd(off, w));
      const serr = (((off === null) || (end === null)) ? null : xcbAllocaSpillErr(c1, off, w));
      if (((off === null) || (end === null))) {
        return [xctViol(c1, (xcbWhere(c, idx) + ": stack load offset overflow (fail closed)")), xcbNarrow(xctTop(), w, signedP)];
      } else if ((!(serr === null))) {
        return [xctViol(c1, (xcbWhere(c, idx) + ": " + serr)), xcbNarrow(xctTop(), w, signedP)];
      } else {
        return [c1, xcbStackLoad(st, xcbCurSp(c, st), off, w, signedP)];
      }
    } else if (((!(so === null)) || ((ix >= 0n) && (!(xctSo(ixv) === null))))) {
      return [c1, xctTop()];
    } else if ((!(tco === null))) {
      return xcbTcLoadW(c1, st, tco, w, signedP, xcbWhere(c, idx));
    } else if (al_truthy(tcP)) {
      return [c1, ((w < 8n) ? xcbNarrow(xctTop(), w, signedP) : xctTop())];
    } else {
      const ab = xcbAccessBase(base, ixv);
      const ids0 = xctBaseIds(ab);
      const rawOrel = xctObjrel(ab, disp, al_bool((ix >= 0n)), xcbScaledIdxNnP(st, ix, sc));
      const orel = xctOrelW(rawOrel, w);
      const [oerr, alw] = xcbAllocaAccessCheck(c1, ids0, ab, ix, ixv, sc, disp, rawOrel, w);
      const c1b = ((oerr === null) ? c1 : xctViol(c1, (xcbWhere(c, idx) + ": " + oerr)));
      const rids = (al_truthy(alw) ? xcbAllocaAllIds(c1, ids0) : ids0);
      const rorel = (al_truthy(alw) ? null : orel);
      const [s0, fx_2] = xctRgReadWord(c1b, rids, rorel, (((ix < 0n) && (!al_truthy(alw))) ? w : 0n));
      const s = (al_truthy(s0) ? s0 : (al_truthy(alw) ? xcbAnyStackSecP(st) : null));
      const v = xcbLoadedAv(s, fx_2, w, signedP, xcbRawRegionsP(c1b, ab));
      const fv = (((ix < 0n) && (!al_truthy(alw))) ? xctFldLoad(c1b, ids0, orel, w) : null);
      return [c1b, ((!(fv === null)) ? fv : (((ix < 0n) &&
        (!al_truthy(alw)) &&
        (!al_truthy(signedP)) &&
        al_truthy(xctMetaLoadP(c1b, ab, orel, w))) ? xctMetaAv(v, orel) : v))];
    }
  }
}

/**
 * Region-lookup base of an access [b + ix*scale + disp]: the base value itself, or, when the index register may hold a
 * pointer (a pointer difference in ix moves the address into its regions; a rewritten frame address adds "unk"), a
 * copy whose region set also holds the index's and whose object position is unknown.
 */
function xcbAccessBase(base, ixv) {
  if (((ixv === null) || (xctMemRs(ixv) === null))) {
    return base;
  } else {
    return xctWithPo(
      xctWithRs(
        base,
        xctRsUnion(((xctRs(base) === null) ? xctUnkRs() : xctRs(base)), xctMemRs(ixv)),
        null
      ),
      null
    );
  }
}

/** The 8-byte aligned stack slot offsets overlapping [off, off + w), in increasing order, or nil on invalid/overflow. */
/** @returns {readonly unknown[]} */
function xcbSpan(off, w) {
  const end = xcbFxAdd(off, w);
  if (((end === null) || (!al_truthy(fixnump(w))) || (w <= 0n))) {
    return null;
  } else {
    return xcbSpanLoop(al_wrap((off - (off & 7n))), end, null);
  }
}

/** Aligned slot offsets from a below end (accumulated in reverse, returned in order), stopping before 61-bit wrap. */
/** @param {bigint} a @param {bigint} end @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xcbSpanLoop(a, end, acc) {
  if ((a >= end)) {
    return reverse(acc);
  } else {
    const na = xcbFxAdd(a, 8n);
    if ((na === null)) {
      return reverse(cons(a, acc));
    } else {
      return xcbSpanLoop(na, end, cons(a, acc));
    }
  }
}

/**
 * Value of a w-byte stack load at frame offset off: an aligned load within one active slot narrows that slot; any
 * other access joins the taint of every overlapped slot (inactive or caller-frame slots read as top). An unaligned
 * 8-byte load is unattributed; any other keeps the overlapped slots' region sets (xct-span-rs), so a 16- or 32-byte
 * reload of a spilled pointer to secret data still reaches it once a lane moves back to a general register.
 */
/** @param {bigint} w @param {boolean} signedP */
function xcbStackLoad(st, sp, off, w, signedP) {
  const span = xcbSpan(off, w);
  if ((span === null)) {
    return xcbNarrow(xctTop(), w, signedP);
  } else if ((((off & 7n) === 0n) && (w <= 8n))) {
    return xcbNarrow(xcbSlot(st, sp, off), w, signedP);
  } else {
    const s = xavListAnyP(
      ((a) => {
        return al_bool((!(xctS(xcbSlot(st, sp, a)) === null)));
      }),
      span
    );
    const rs = xavListFold(
      ((acc, a) => {
        return xctRsUnion(acc, xctMemRs(xcbSlot(st, sp, a)));
      }),
      null,
      span
    );
    if ((w === 8n)) {
      return xctMk(s, 0n, 0n, null, null, xctUnkRs(), null);
    } else {
      return xcbNarrow(xctMk(s, 0n, 0n, null, null, xctSpanRs(rs, off), null), w, signedP);
    }
  }
}

/** True when every region base may point into holds raw bytes/integers (strings, i64 vectors, string buffers). */
/** @param {XaiCfgMap} c @returns {boolean} */
function xcbRawRegionsP(c, base) {
  return (
    (!(xctRs(base) === null))
      ? xavListAllP(
        ((id) => {
          return xctMetaKindP(al_at(xctRgGet(c, id), 3n));
        }),
        mapKeys(xctRs(base))
      )
      : null
  );
}

/** True when index register ix holds a value proven non-negative (by value or a dominating unsigned bounds check). */
/** @param {bigint} ix @returns {boolean} */
function xcbIdxNnP(st, ix) {
  return (
    (ix >= 0n)
      ? al_or(
        xctNn(xcbReg(st, ix)),
        () => (() => {
          const vn = xcbVn(st, ix);
          return (al_bool((!(vn === null))) && al_bool((al_at(st, 3n)).has(("nn" + vn))));
        })()
      )
      : null
  );
}

/** True when index register ix multiplied by byte scale sc provably stays non-negative without 64-bit signed wrap. */
/** @param {bigint} ix @param {bigint} sc @returns {boolean} */
function xcbScaledIdxNnP(st, ix, sc) {
  return ((ix >= 0n) ? xctScaledIdxNnP(xcbReg(st, ix), xcbIdxNnP(st, ix), sc) : null);
}

/** Store value v with width w bytes to [b + ix + disp] with unscaled index (scale 1): (values c st). */
/** @param {XaiCfgMap} c @param {bigint} w @param {bigint} idx */
function xcbStore(c, st, b, ix, disp, w, v, idx) {
  return xcbStoreVnSc(c, st, b, ix, 1n, disp, w, v, null, idx);
}

/** Store value v with width w bytes to [b + ix*sc + disp] without a block-local VN: (values c st). */
/** @param {XaiCfgMap} c @param {bigint} sc @param {bigint} w @param {bigint} idx */
function xcbStoreSc(c, st, b, ix, sc, disp, w, v, idx) {
  return xcbStoreVnSc(c, st, b, ix, sc, disp, w, v, null, idx);
}

/** Store value v with width w bytes to [b + ix + disp] with unscaled index (scale 1) and optional VN: (values c st). */
/** @param {XaiCfgMap} c @param {bigint} w @param {bigint} idx */
function xcbStoreVn(c, st, b, ix, disp, w, v, vn, idx) {
  return xcbStoreVnSc(c, st, b, ix, 1n, disp, w, v, vn, idx);
}

/**
 * Store value v with width w bytes to [b + ix*sc + disp], optionally recording block-local value number vn on an
 * aligned 8-byte private stack store of a pure public scalar: (values c st). Stack slots are tracked exactly; heap
 * stores join into every possibly aliased region, and unknown-offset TCB or unattributed stores widen every slot.
 */
/** @param {XaiCfgMap} c @param {bigint} sc @param {bigint} w @param {bigint} idx */
function xcbStoreVnSc(c, st, b, ix, sc, disp, w, v, vn, idx) {
  const merr = xcbMemOpErr(c, b, ix, disp);
  if ((!(merr === null))) {
    return [xctViol(c, (xcbWhere(c, idx) + ": " + merr)), xcbDropSv(st)];
  } else {
    const c1 = xcbAddrCheck(c, st, b, ix, idx);
    const base = xcbReg(st, b);
    const ixv = ((ix >= 0n) ? xcbReg(st, ix) : null);
    const so = xctSo(base);
    if (((!(so === null)) && (ix < 0n))) {
      const off = xcbFxAdd(so, disp);
      const end = ((off === null) ? null : xcbFxAdd(off, w));
      const serr = (((off === null) || (end === null)) ? null : xcbAllocaSpillErr(c1, off, w));
      if (((off === null) || (end === null))) {
        return [xctViol(c1, (xcbWhere(c, idx) + ": stack store offset overflow (fail closed)")), xcbDropSv(st)];
      } else if ((end > 0n)) {
        return [xctViol(c1, (xcbWhere(c, idx) + ": store into the caller frame (unmodeled, fail closed)")), xcbDropSv(st)];
      } else if ((!(serr === null))) {
        return [xctViol(c1, (xcbWhere(c, idx) + ": " + serr)), xcbDropSv(st)];
      } else {
        return [c1, xcbStackStoreVn(st, xcbCurSp(c, st), off, w, v, vn)];
      }
    } else if (((!(so === null)) || ((ix >= 0n) && (!(xctSo(ixv) === null))))) {
      return [xctViol(c1, (xcbWhere(c, idx) + ": indexed stack store (unmodeled, fail closed)")), xcbDropSv(st)];
    } else {
      const tcP = al_or(xcaTcP(base), () => ((ix >= 0n) ? xcaTcP(ixv) : null));
      const tco = ((al_truthy(tcP) && (ix < 0n)) ? xcaTcOff(base, disp) : null);
      const c1b = (al_truthy(tcP) ? xcbTcStoreCheck(c1, tco, w, v, xcbWhere(c, idx)) : c1);
      const ab = xcbAccessBase(base, ixv);
      const ids0 = xctBaseIds(ab);
      const rawOrel = xctObjrel(ab, disp, al_bool((ix >= 0n)), xcbScaledIdxNnP(st, ix, sc));
      const orel = xctOrelW(rawOrel, w);
      const [oerr, alw] = xcbAllocaAccessCheck(c1b, ids0, ab, ix, ixv, sc, disp, rawOrel, w);
      const c1c = ((oerr === null) ? c1b : xctViol(c1b, (xcbWhere(c, idx) + ": " + oerr)));
      const unk0 = (
        al_truthy(alw)
          ? alw
          : xavListAnyP(
            ((id) => {
              return al_equal(id, "unk");
            }),
            ids0
          )
      );
      const tcu = (al_truthy(tcP) ? (al_bool((tco === null)) && al_bool((!al_truthy(unk0)))) : null);
      const ids1 = (al_truthy(alw) ? xcbAllocaAllIds(c1c, ids0) : ids0);
      const ids = ((al_truthy(tcu) || al_truthy(alw)) ? cons("unk", ids1) : ids1);
      const sorel = (al_truthy(alw) ? null : orel);
      const c2 = xctHeapStore(
        c1c,
        ids,
        sorel,
        (((ix < 0n) && (!al_truthy(alw))) ? w : 0n),
        v,
        xctStoreTaint(c1c, v),
        ((w === 8n) ? xctFx(v) : null)
      );
      const c3 = ((!(tco === null)) ? xcbTcGsStore(c2, tco, w, v) : c2);
      const st1 = (al_truthy(tcP) ? xcbTcStorePath(st, tco, w, v) : st);
      if ((al_truthy(unk0) || al_truthy(tcu))) {
        return xcbUnkStore(c3, st1, v);
      } else {
        return [c3, st1];
      }
    }
  }
}

/**
 * A store through an unattributed pointer (which may be a stack pointer whose exact offset was lost) may alias
 * any stack slot or thread-context word: join its taint into every tracked slot of this frame, forget the
 * path-tracked thread-context words (xcb-drop-tc, "tcself" included), drop all block-local slot VNs, and record
 * sticky flags that every caller mirrors after each module call (xcb-after-call): "unkwr", "unkptr", and "unkst".
 */
/** @param {XaiCfgMap} c */
function xcbUnkStore(c, st, v) {
  const s = xctStoreTaint(c, v);
  const ptr = (al_bool((!(xctRs(v) === null))) || al_bool((!(xctSo(v) === null))));
  const d = xctMk(s, 0n, 0n, null, null, (al_truthy(ptr) ? xctUnkRs() : null), null);
  const st2 = xcbDropSv(xcbDropTc(xcbTaintSlots(st, xcbCurSp(c, st), d)));
  return [xcbSticky(xcbSticky(xcbSticky(c, "unkwr", true), "unkptr", ptr), "unkst", s), st2];
}

/** Set sticky context flag k when p holds, bumping "sver" the first time so the rounds rerun with it set. */
/** @param {XaiCfgMap} c @param {string} k @returns {XaiCfgMap} */
function xcbSticky(c, k, p) {
  if ((al_truthy(p) && (!(al_truthy((c.get(k) ?? null)))))) {
    return mapPut(mapPut(c, k, true), "sver", al_wrap((al_map_get_or(c, "sver", 0n) + 1n)));
  } else {
    return c;
  }
}

/** Join d into every tracked active stack slot of st. */
function xcbTaintSlots(st, sp, d) {
  return xavListFold(
    ((acc, a) => {
      return xcbSetSlot(acc, sp, a, xctJoin(xcbSlot(acc, sp, a), d));
    }),
    st,
    mapKeys(al_at(st, 2n))
  );
}

/** Store w bytes of v at frame offset off into every overlapped active slot without a block-local value number. */
/** @param {bigint} w */
function xcbStackStore(st, sp, off, w, v) {
  return xcbStackStoreVn(st, sp, off, w, v, null);
}

/**
 * Store w bytes of v at frame offset off into every overlapped active slot: an aligned 8-byte store replaces its slot
 * and records vn when pure/public, a wider full-slot store replaces with taint/regions, and a partial overwrite joins.
 */
/** @param {bigint} w */
function xcbStackStoreVn(st, sp, off, w, v, vn) {
  const end = xcbFxAdd(off, w);
  const span = ((end === null) ? null : xcbSpan(off, w));
  if (((end === null) || (span === null))) {
    return xcbDropSv(xcbKillBelowSp(st, null));
  } else if (((w === 8n) && ((off & 7n) === 0n))) {
    return xcbSetSlotVn(st, sp, off, v, vn);
  } else {
    const d = xctMk(xctS(v), 0n, 0n, null, null, xctSpanRs(xctMemRs(v), off), null);
    return xavListFold(
      ((acc, a) => {
        const a8 = xcbFxAdd(a, 8n);
        if (((!(a8 === null)) && (a >= off) && (a8 <= end))) {
          return xcbSetSlot(acc, sp, a, d);
        } else {
          return xcbSetSlot(acc, sp, a, xctJoin(xcbSlot(acc, sp, a), d));
        }
      }),
      st,
      span
    );
  }
}

/** Displacement operand of an indexed MIR form (optional trailing element). */
/** @param {readonly unknown[]} ins */
function xcbIdxDisp(ins) {
  if ((xavListLen(ins) > 4n)) {
    return nth(4n, ins);
  } else {
    return 0n;
  }
}

/** Fresh dynamic value number for the value defined at instruction idx. */
/** @param {bigint} idx @returns {string} */
function xcbFresh(idx) {
  return ("v" + al_str(idx));
}

/**
 * Exact stack offset of a stack pointer a plus immediate k (any sign or magnitude), which the 16-bit known-bits
 * domain alone cannot track; drops to unattributed on non-fixnum or 61-bit overflow, leaving non-stack values unchanged.
 */
function xcbSoImm(r, a, k) {
  const so = xctSo(a);
  if ((so === null)) {
    return r;
  } else {
    const nso = xcbFxAdd(so, k);
    if ((nso === null)) {
      return xctWithRs(r, xctRsAddUnk(xctRs(a)), null);
    } else {
      return xctWithRs(r, xctRs(a), nso);
    }
  }
}

/** Register-register / register-immediate ALU op result and flags source: (values av src). */
/** @param {bigint} op */
function xcbAlu(op, a, b) {
  if ((op === 266n)) {
    return [xctAnd(xctAddsub(a, b, null), xctConst(4294967295n)), null];
  } else if (((op === 23n) || (op === 11n))) {
    const r = xctAddsub(a, b, null);
    return [r, xcbArithSrc(r)];
  } else if (((op === 24n) || (op === 12n))) {
    const r = xctAddsub(a, b, true);
    return [r, xcbArithSrc(r)];
  } else if (((op === 26n) || (op === 31n))) {
    const r = xctAnd(a, b);
    return [r, xcbLogicSrc(r)];
  } else if (((op === 25n) || (op === 32n))) {
    const r = xctOr(a, b);
    return [r, xcbLogicSrc(r)];
  } else if (((op === 27n) || (op === 33n))) {
    const r = xctXor(a, b);
    return [r, xcbLogicSrc(r)];
  } else {
    return [xctMul(a, b), null];
  }
}

/**
 * ALU rr/ri forms (add/sub/and/or/xor/imul): dst op= src; zeroing idioms are public constants.
 * Enforces exact arity and x86-64 register/imm32 encodability and fails closed if add/sub rsp, reg overflows 61-bit stack coordinates.
 */
/** @param {XaiCfgMap} c @param {bigint} idx */
function xcbStepAlu(c, st, ins, idx) {
  const op = nth(0n, ins);
  const al = xavListLen(ins);
  const d = nth(1n, ins);
  const ri = (
    al_bool((op === 11n)) ||
    (
      al_bool((op === 12n)) ||
      (
        al_bool((op === 31n)) ||
        (al_bool((op === 32n)) || (al_bool((op === 33n)) || al_bool((op === 266n))))
      )
    )
  );
  const s2 = nth(2n, ins);
  if ((!(al === 3n))) {
    return [xctViol(c, (xcbWhere(c, idx) + ": malformed ALU operand arity (fail closed)")), st, 3n, null];
  } else if ((!al_truthy(xavRegOkP(d)))) {
    return [xctViol(c, (xcbWhere(c, idx) + ": invalid destination register in ALU (fail closed)")), st, 3n, null];
  } else if ((al_truthy(ri) && (!al_truthy(xavI32OkP(s2))))) {
    return [xctViol(c, (xcbWhere(c, idx) + ": ALU immediate out of x86-64 i32 range (fail closed)")), st, 3n, null];
  } else if (((!al_truthy(ri)) && (!al_truthy(xavRegOkP(s2))))) {
    return [xctViol(c, (xcbWhere(c, idx) + ": invalid source register in ALU (fail closed)")), st, 3n, null];
  } else {
    const same = (al_bool((!al_truthy(ri))) && al_bool((d === s2)));
    const a = xcbReg(st, d);
    const b = (al_truthy(ri) ? xctConst(s2) : xcbReg(st, s2));
    if ((al_truthy(same) && ((op === 27n) || (op === 24n)))) {
      return [c, xcbSetFlags(xcbSetVn(st, d, xctConst(0n), xcbFresh(idx)), null, ["eq"]), 0n, null];
    } else {
      const [r0, src] = xcbAlu(op, a, b);
      const k = ((op === 11n) ? s2 : ((op === 12n) ? xcbFxSub(0n, s2) : null));
      const r = ((k === null) ? r0 : xcbSoImm(xcbImmAdd(a, k), a, k));
      const rspOvf = (
        (d === 4n)
          ? (
            (xctSo(r) === null)
              ? al_or(
                (((op === 23n) || (op === 24n)) ? ((!(xctSo(a) === null)) ? xctKnownP(b) : null) : null),
                () => ((op === 23n) ? ((!(xctSo(b) === null)) ? xctKnownP(a) : null) : null)
              )
              : null
          )
          : null
      );
      const fs = (
        (op === 37n)
          ? al_or(al_at(xcbFlags(st), 0n), () => al_or(xctS(a), () => xctS(b)))
          : al_or(xctS(a), () => xctS(b))
      );
      const st2 = xcbSetFlags(xcbOffVn(xcbSetVn(st, d, r, xcbFresh(idx)), xcbVn(st, d), k, idx), fs, src);
      if (al_truthy(rspOvf)) {
        return [xctViol(c, (xcbWhere(c, idx) + ": rsp arithmetic offset overflow (fail closed)")), st, 3n, null];
      } else {
        return [c, st2, 0n, null];
      }
    }
  }
}

/** a + k for a constant k (subtracting -k when k is negative, so `xct-lb-sub` applies); guards non-fixnum and FX_MIN. */
function xcbImmAdd(a, k) {
  if ((!al_truthy(fixnump(k)))) {
    return xctAddsub(a, xctConst(k), null);
  } else if ((k < 0n)) {
    const nk = xcbFxSub(0n, k);
    if ((nk === null)) {
      return xctAddsub(a, xctConst(k), null);
    } else {
      return xctAddsub(a, xctConst(nk), true);
    }
  } else {
    return xctAddsub(a, xctConst(k), null);
  }
}

/** Record that the value number defined at instruction idx is src + k (block-local, for `xcb-sgn-refine`). */
/** @param {bigint} idx */
function xcbOffVn(st, src, k, idx) {
  if (((src === null) || (k === null))) {
    return st;
  } else {
    return [
      al_at(st, 0n),
      al_at(st, 1n),
      al_at(st, 2n),
      mapPut(al_at(st, 3n), ("o" + xcbFresh(idx)), cons(src, k))
    ];
  }
}

/**
 * Refinement of an edge on which the value with number vn is non-negative (sign bit clear): every scalar register
 * or active pure-public slot holding it becomes non-negative, and when vn = x - k (k > 0) every non-negative fixnum
 * holding x gets lower bound k (x < 2^60, so x - k cannot wrap and x - k >= 0 means x >= k).
 */
function xcbSgnRefine(st, sp, vn) {
  const o = ((al_at(st, 3n)).get(("o" + al_str(vn))) ?? null);
  const st1 = xcbVnMap(st, sp, vn, ((v) => {
    return xctWithNn(v);
  }));
  if ((pairp(o) && (tail(o) < 0n))) {
    return xcbVnMap(st1, sp, head(o), ((v) => {
      if ((al_truthy(xctNn(v)) &&
        al_truthy(xctFx(v)) &&
        ((xctLb(v) === null) || (xctLb(v) < al_wrap((0n - tail(o))))))) {
        return mapPut(v, 11n, al_wrap((0n - tail(o))));
      } else {
        return v;
      }
    }));
  } else {
    return st1;
  }
}

/** Apply f to every scalar register and active block-local aligned pure-public-scalar stack slot holding value number vn. */
function xcbVnMap(st, sp, vn, f) {
  if ((vn === null)) {
    return st;
  } else {
    return xavListFold(
      ((acc, k) => {
        if ((numberp(k) && al_equal(((al_at(acc, 3n)).get(k) ?? null), vn))) {
          const v = xcbReg(acc, k);
          if (((!(xctRs(v) === null)) || (!(xctSo(v) === null)))) {
            return acc;
          } else {
            return xcbSetVn(acc, k, f(v), vn);
          }
        } else if ((stringp(k) && al_truthy(xavStrStartsWithP(k, "sv")))) {
          const e = ((al_at(acc, 3n)).get(k) ?? null);
          if ((pairp(e) &&
            al_equal(tail(e), vn) &&
            numberp(head(e)) &&
            al_truthy(xcbActiveSlotP(sp, head(e))))) {
            const v = xcbSlot(acc, sp, head(e));
            if ((al_truthy(xctS(v)) || (!(xctRs(v) === null)) || (!(xctSo(v) === null)))) {
              return acc;
            } else {
              return xcbSetSlotVn(acc, sp, head(e), f(v), vn);
            }
          } else {
            return acc;
          }
        } else {
          return acc;
        }
      }),
      st,
      mapKeys(al_at(st, 3n))
    );
  }
}

/** Constant shifts (shl/shr/sar ri) with the block-local (sar (shl x 3) 3) == x identity. */
/** @param {XaiCfgMap} c @param {bigint} idx */
function xcbStepShiftK(c, st, ins, idx) {
  const op = nth(0n, ins);
  const d = nth(1n, ins);
  const k0 = nth(2n, ins);
  if (((!(xavListLen(ins) === 3n)) ||
    (!al_truthy(xavRegOkP(d))) ||
    (!al_truthy(fixnump(k0))) ||
    (k0 < 0n) ||
    (k0 > 63n))) {
    return [xctViol(c, (xcbWhere(c, idx) + ": invalid register or shift immediate out of 0..63 (fail closed)")), st, 3n, null];
  } else {
    const k = (k0 & 63n);
    const a = xcbReg(st, d);
    const vn = xcbVn(st, d);
    const r = ((op === 34n) ? xctShlK(a, k) : ((op === 35n) ? xctShrK(a, k, null) : xctShrK(a, k, true)));
    const orig = (
      ((op === 36n) && (k === 3n) && (!(vn === null)))
        ? ((al_at(st, 3n)).get(("h" + al_str(vn))) ?? null)
        : null
    );
    const nvn = ((orig === null) ? xcbFresh(idx) : orig);
    const st1 = xcbSetVn(st, d, r, nvn);
    const st2 = (
      ((op === 34n) && (k === 3n) && al_truthy(xctFx(a)) && (!(vn === null)))
        ? xcbSetSh3(st1, nvn, vn)
        : st1
    );
    return [c, ((k === 0n) ? st2 : ((k > 1n) ? xcbSetFlags(st2, al_or(al_at(xcbFlags(st), 0n), () => xctS(a)), null) : xcbSetFlags(st2, xctS(a), xcbArithSrc(r)))), 0n, null];
  }
}

/** Variable shifts by cl: a secret count is a sink; enforces exact arity and GPR 0..15. */
/** @param {XaiCfgMap} c @param {bigint} idx */
function xcbStepShiftCl(c, st, ins, idx) {
  if ((!((xavListLen(ins) === 2n) && al_truthy(xavRegOkP(nth(1n, ins)))))) {
    return [xctViol(c, (xcbWhere(c, idx) + ": invalid register in variable shift (fail closed)")), st, 3n, null];
  } else {
    const d = nth(1n, ins);
    const a = xcbReg(st, d);
    const cnt = xcbReg(st, 1n);
    const c1 = (
      al_truthy(xctS(cnt))
        ? xctViol(c, (xcbWhere(c, idx) + ": secret variable shift count in cl"))
        : c
    );
    const r0 = xctData([a, cnt]);
    const r = (((nth(0n, ins) === 67n) && al_truthy(xctFx(a))) ? mapPut(r0, 4n, true) : r0);
    return [c1, xcbSetFlags(xcbSet(st, d, r), al_or(al_at(xcbFlags(st), 0n), () => xctS(r)), null), 0n, null];
  }
}

/** cmp/test (rr and ri): flags only; enforces exact arity and x86-64 register/imm32 encodability. */
/** @param {XaiCfgMap} c @param {bigint} idx */
function xcbStepCmp(c, st, ins, idx) {
  const op = nth(0n, ins);
  const ri = (al_bool((op === 10n)) || al_bool((op === 13n)));
  const cmpP = (al_bool((op === 10n)) || al_bool((op === 22n)));
  const r1 = nth(1n, ins);
  const s2 = nth(2n, ins);
  if ((!(xavListLen(ins) === 3n))) {
    return [xctViol(c, (xcbWhere(c, idx) + ": malformed cmp/test operand arity (fail closed)")), st, 3n, null];
  } else if ((!al_truthy(xavRegOkP(r1)))) {
    return [xctViol(c, (xcbWhere(c, idx) + ": invalid register in cmp/test (fail closed)")), st, 3n, null];
  } else if ((al_truthy(ri) && (!al_truthy(xavI32OkP(s2))))) {
    return [xctViol(c, (xcbWhere(c, idx) + ": cmp/test immediate out of x86-64 i32 range (fail closed)")), st, 3n, null];
  } else if (((!al_truthy(ri)) && (!al_truthy(xavRegOkP(s2))))) {
    return [xctViol(c, (xcbWhere(c, idx) + ": invalid second register in cmp/test (fail closed)")), st, 3n, null];
  } else {
    const a = xcbReg(st, r1);
    const b = (al_truthy(ri) ? xctConst(s2) : xcbReg(st, s2));
    const va0 = xcbVn(st, r1);
    const vb = (al_truthy(ri) ? null : xcbVn(st, s2));
    const same = (
      (al_bool((!al_truthy(ri))) && al_bool((r1 === s2))) ||
      (al_bool((!(va0 === null))) && al_equal(va0, vb))
    );
    const s = al_or(xctS(a), () => xctS(b));
    const va = ((al_truthy(cmpP) && (va0 === null)) ? xcbFresh(idx) : va0);
    const st1 = ((al_truthy(cmpP) && (va0 === null)) ? xcbSetVn(st, r1, a, va) : st);
    if (al_truthy(cmpP)) {
      return [c, xcbSetFlagsXk(st1, s, xcbCmpSrc(a, b, same), cons(va, xcbBnd(b)), xcbSmallK(b)), 0n, null];
    } else if (((op === 28n) && (r1 === s2) && (!(va0 === null)))) {
      return [c, xcbSetFlagsX(st, s, xcbLogicSrc(a), cons(va0, "sgn")), 0n, null];
    } else {
      return [c, xcbSetFlags(st, s, xcbLogicSrc((al_truthy(same) ? a : xctAnd(a, b)))), 0n, null];
    }
  }
}

/**
 * Flag consumers that are constant time: adc/sbb (carry into dst), cmovcc (select), setcc (byte from flags). adc/sbb
 * and setcc keep their operands' region sets (xct-mem-rs); enforces exact arity, GPR 0..15 and canonical cc strings.
 */
/** @param {XaiCfgMap} c @param {bigint} idx */
function xcbStepFlagUse(c, st, ins, idx) {
  const op = nth(0n, ins);
  const al = xavListLen(ins);
  const fl = xcbFlags(st);
  const fs = al_at(fl, 0n);
  if (((op === 29n) || (op === 30n))) {
    if ((!((al === 3n) && al_truthy(xavRegOkP(nth(1n, ins))) && al_truthy(xavRegOkP(nth(2n, ins)))))) {
      return [xctViol(c, (xcbWhere(c, idx) + ": invalid register in adc/sbb (fail closed)")), st, 3n, null];
    } else {
      const d = nth(1n, ins);
      const same = al_bool((d === nth(2n, ins)));
      const s = (
        al_truthy(fs)
          ? fs
          : (
            (!(al_truthy(same) && (op === 30n)))
              ? al_or(xctS(xcbReg(st, d)), () => xctS(xcbReg(st, nth(2n, ins))))
              : null
          )
      );
      const rs = (
        (al_truthy(same) && (op === 30n))
          ? null
          : xctRsUnion(xctMemRs(xcbReg(st, d)), xctMemRs(xcbReg(st, nth(2n, ins))))
      );
      return [c, xcbSetFlags(xcbSet(st, d, xctMk(s, 0n, 0n, null, null, rs, null)), s, null), 0n, null];
    }
  } else if ((op === 76n)) {
    if ((!((al === 4n) &&
      al_truthy(xcbCcOkP(nth(1n, ins))) &&
      al_truthy(xavRegOkP(nth(2n, ins))) &&
      al_truthy(xavRegOkP(nth(3n, ins)))))) {
      return [xctViol(c, (xcbWhere(c, idx) + ": invalid condition code or register in cmovcc (fail closed)")), st, 3n, null];
    } else {
      const d = nth(2n, ins);
      const dec = xcbDecide(nth(1n, ins), al_at(fl, 1n));
      const a = xcbReg(st, d);
      const b = xcbReg(st, nth(3n, ins));
      return [c, ((dec === 1n) ? xcbSet(st, d, b) : ((dec === 0n) ? st : (() => {
        const j = xctJoin(a, b);
        return xcbSet(st, d, xctWithS(j, al_or(xctS(j), () => fs)));
      })())), 0n, null];
    }
  } else if ((!((al === 3n) && al_truthy(xcbCcOkP(nth(1n, ins))) && al_truthy(xavRegOkP(nth(2n, ins)))))) {
    return [xctViol(c, (xcbWhere(c, idx) + ": invalid condition code or register in setcc (fail closed)")), st, 3n, null];
  } else {
    const d = nth(2n, ins);
    const dec = xcbDecide(nth(1n, ins), al_at(fl, 1n));
    const old = xcbReg(st, d);
    const bit = ((dec < 0n) ? xctMk(fs, 0n, 0n, null, null, null, null) : xctConst(dec));
    const vn = xcbFresh(idx);
    const st1 = xcbSetVn(st, d, xctMk(
      al_or(xctS(old), () => xctS(bit)),
      (xctKz(old) & 65280n),
      (xctKo(old) & 65280n),
      null,
      null,
      xctMemRs(old),
      null
    ), vn);
    return [c, [
      al_at(st1, 0n),
      al_at(st1, 1n),
      al_at(st1, 2n),
      mapPut(al_at(st1, 3n), ("lb" + al_str(d)), cons(vn, bit))
    ], 0n, null];
  }
}

/**
 * mov/lea/movzx/movsx register forms. Enforces exact arity, GPR 0..15, immediate bounds and op 145 width 8/16/32.
 * A sign extension keeps its source's region set (xct-mem-rs), so a pointer reassembled from halves reaches its regions.
 */
/** @param {XaiCfgMap} c @param {bigint} idx */
function xcbStepMov(c, st, ins, idx) {
  const op = nth(0n, ins);
  const al = xavListLen(ins);
  if ((op === 1n)) {
    if ((!((al === 3n) && al_truthy(xavRegOkP(nth(1n, ins))) && al_truthy(xavRegOkP(nth(2n, ins)))))) {
      return [xctViol(c, (xcbWhere(c, idx) + ": invalid register in mov (fail closed)")), st, 3n, null];
    } else if (((nth(2n, ins) === 12n) && al_truthy(xctHpRegP(xcbReg(st, 12n))))) {
      const [c2, st2] = xcbHpCopy(c, st, nth(1n, ins), 12n, idx);
      return [c2, st2, 0n, null];
    } else {
      const d = nth(1n, ins);
      const s = nth(2n, ins);
      const v = xcbReg(st, s);
      const vn0 = xcbVn(st, s);
      const mint = (
        (vn0 === null)
          ? (
            (!(d === s))
              ? (
                (!(d === 4n))
                  ? (
                    (!(s === 4n))
                      ? ((!al_truthy(xctHpRegP(v))) ? ((!al_truthy(xctS(v))) ? xctScalarP(v) : null) : null)
                      : null
                  )
                  : null
              )
              : null
          )
          : null
      );
      const vn = (al_truthy(mint) ? xcbFresh(idx) : vn0);
      const st0 = (al_truthy(mint) ? xcbSetVn(st, s, v, vn) : st);
      return [c, xcbSetVn(st0, d, v, vn), 0n, null];
    }
  } else if ((op === 4n)) {
    if ((!((al === 3n) &&
      al_truthy(xavRegOkP(nth(1n, ins))) &&
      numberp(nth(2n, ins)) &&
      (!(f64p(nth(2n, ins))))))) {
      return [xctViol(c, (xcbWhere(c, idx) + ": invalid register or immediate in mov-imm (fail closed)")), st, 3n, null];
    } else {
      return [c, xcbSetVn(st, nth(1n, ins), xctConst(nth(2n, ins)), xcbFresh(idx)), 0n, null];
    }
  } else if ((op === 56n)) {
    if ((!((al === 3n) && al_truthy(xavRegOkP(nth(1n, ins))) && al_truthy(xavRegOkP(nth(2n, ins)))))) {
      return [xctViol(c, (xcbWhere(c, idx) + ": invalid register in mov32 (fail closed)")), st, 3n, null];
    } else {
      return [c, xcbSet(st, nth(1n, ins), xctZext(xcbReg(st, nth(2n, ins)), 32n)), 0n, null];
    }
  } else if ((op === 163n)) {
    if ((!((al === 3n) && al_truthy(xavRegOkP(nth(1n, ins))) && al_truthy(xavRegOkP(nth(2n, ins)))))) {
      return [xctViol(c, (xcbWhere(c, idx) + ": invalid register in xor32 (fail closed)")), st, 3n, null];
    } else {
      return [c, xcbSetFlags(xcbSet(st, nth(1n, ins), (
        (nth(1n, ins) === nth(2n, ins))
          ? xctConst(0n)
          : xctZext(xctXor(xcbReg(st, nth(1n, ins)), xcbReg(st, nth(2n, ins))), 32n)
      )), (
        (!(nth(1n, ins) === nth(2n, ins)))
          ? al_or(xctS(xcbReg(st, nth(1n, ins))), () => xctS(xcbReg(st, nth(2n, ins))))
          : null
      ), null), 0n, null];
    }
  } else if ((op === 14n)) {
    const d = nth(1n, ins);
    const b = nth(2n, ins);
    const disp = nth(3n, ins);
    if (((!(al === 4n)) || (!al_truthy(xavRegOkP(d))) || (!al_truthy(xavRegOkP(b))))) {
      return [xctViol(c, (xcbWhere(c, idx) + ": invalid register in lea (fail closed)")), st, 3n, null];
    } else if ((!al_truthy(xavI32OkP(disp)))) {
      return [xctViol(c, (xcbWhere(c, idx) + ": lea displacement out of x86-64 i32 range (fail closed)")), st, 3n, null];
    } else {
      const a = xcbReg(st, b);
      const [c2, alv] = ((d === 4n) ? [c, null] : xcbTryAllocaMat(c, a, disp));
      if ((!(alv === null))) {
        return [c2, xcbSetVn(st, d, alv, xcbFresh(idx)), 0n, null];
      } else {
        const r = xcbSoImm(xcbImmAdd(a, disp), a, disp);
        if (((d === 4n) && (!(xctSo(a) === null)) && (xctSo(r) === null))) {
          return [xctViol(c, (xcbWhere(c, idx) + ": rsp lea offset overflow (fail closed)")), st, 3n, null];
        } else {
          return [c, xcbOffVn(xcbSetVn(st, d, r, xcbFresh(idx)), xcbVn(st, b), disp, idx), 0n, null];
        }
      }
    }
  } else if ((op === 148n)) {
    const d = nth(1n, ins);
    const b = nth(2n, ins);
    const ix = nth(3n, ins);
    const sc = nth(4n, ins);
    const disp = nth(5n, ins);
    if (((!(al === 6n)) ||
      (!al_truthy(xavRegOkP(d))) ||
      (!al_truthy(xavRegOkP(b))) ||
      (!al_truthy(xavRegOkP(ix))))) {
      return [xctViol(c, (xcbWhere(c, idx) + ": invalid register in indexed lea (fail closed)")), st, 3n, null];
    } else if ((ix === 4n)) {
      return [xctViol(c, (xcbWhere(c, idx) + ": rsp cannot be an x86-64 SIB index in lea (fail closed)")), st, 3n, null];
    } else if ((!(al_truthy(fixnump(sc)) && (sc >= 0n) && (sc <= 3n)))) {
      return [xctViol(c, (xcbWhere(c, idx) + ": invalid SIB scale in indexed lea (fail closed)")), st, 3n, null];
    } else if ((!al_truthy(xavI32OkP(disp)))) {
      return [xctViol(c, (xcbWhere(c, idx) + ": indexed lea displacement out of x86-64 i32 range (fail closed)")), st, 3n, null];
    } else {
      const bv = xcbReg(st, b);
      const ixr0 = xcbReg(st, ix);
      const ixr = ((al_truthy(xcbIdxNnP(st, ix)) && al_truthy(xctScalarP(ixr0))) ? xctWithNn(ixr0) : ixr0);
      const ixv = xctShlK(ixr, sc);
      const dv = xctConst(disp);
      const s1 = xctAddsub(bv, ixv, null);
      const sum_2 = xctAddsub(s1, dv, null);
      const rspOvf = (
        (d === 4n)
          ? (
            (xctSo(sum_2) === null)
              ? (
                al_truthy(xctKnownP(dv))
                  ? al_or(
                    ((!(xctSo(bv) === null)) ? xctKnownP(ixv) : null),
                    () => ((!(xctSo(ixv) === null)) ? xctKnownP(bv) : null)
                  )
                  : null
              )
              : null
          )
          : null
      );
      if (al_truthy(rspOvf)) {
        return [xctViol(c, (xcbWhere(c, idx) + ": rsp lea offset overflow (fail closed)")), st, 3n, null];
      } else {
        return [c, xcbSet(st, d, xctWithRs(sum_2, xctRsUnion(xctRs(bv), xctRs(sum_2)), xctSo(sum_2))), 0n, null];
      }
    }
  } else if ((op === 141n)) {
    if ((!((al === 2n) && al_truthy(xavRegOkP(nth(1n, ins)))))) {
      return [xctViol(c, (xcbWhere(c, idx) + ": invalid register in movzx8 (fail closed)")), st, 3n, null];
    } else {
      return [c, xcbSet(st, nth(1n, ins), xcbMovzx8(st, nth(1n, ins))), 0n, null];
    }
  } else if ((op === 145n)) {
    const w = nth(1n, ins);
    if ((!((al === 4n) &&
      al_truthy(fixnump(w)) &&
      ((w === 8n) || (w === 16n) || (w === 32n)) &&
      al_truthy(xavRegOkP(nth(2n, ins))) &&
      al_truthy(xavRegOkP(nth(3n, ins)))))) {
      return [xctViol(c, (xcbWhere(c, idx) + ": invalid width or register in movsx (fail closed)")), st, 3n, null];
    } else {
      const a = xcbReg(st, nth(3n, ins));
      return [c, xcbSet(st, nth(2n, ins), xctMk(xctS(a), 0n, 0n, null, al_bool((w <= 32n)), xctMemRs(a), null)), 0n, null];
    }
  } else {
    return [xctViol(c, (xcbWhere(c, idx) + ": unmodeled mov MIR opcode " + al_str(op) + " (fail closed)")), st, 3n, null];
  }
}

/**
 * Copy of the pinned heap pointer hp into register d (x86-64 r12, AArch64 x27): (values c st). A copy of a fresh hp
 * starts a field-tracked bump object (xct-hp-copy) and leaves hp stale, recording hp's value number under "hpc" for
 * the bump that moves hp past the object (xcb-hp-fresh-norm); a copy of a stale hp is a plain untracked pointer into
 * "hp", since a second copy of one value would otherwise become a second object over the same words. The copy's own
 * value number is never recorded: anything derived from it lies in its own region, so it is never an hp value.
 */
/** @param {XaiCfgMap} c @param {bigint} d @param {bigint} hp @param {bigint} idx */
function xcbHpCopy(c, st, d, hp, idx) {
  const v = xcbReg(st, hp);
  const vn = xcbVn(st, hp);
  if ((!al_truthy(xctHpFreshP(v)))) {
    return [c, xcbSetVn(st, d, xctWithPo(v, null), vn)];
  } else {
    const [c2, av] = xctHpCopy(c, idx);
    const st1 = xcbSetVn(xcbSetVn(st, d, av, xcbFresh(idx)), hp, xctWithPo(v, null), vn);
    return [c2, [al_at(st1, 0n), al_at(st1, 1n), al_at(st1, 2n), mapPut(al_at(st1, 3n), "hpc", vn)]];
  }
}

/**
 * Freshness of the pinned heap pointer after step `ins` at idx from st0 to st (nil when control left): a new hp value
 * h + k (k > 0, an "o" value-number record) of the copied value "hpc" or of the previous fresh value is fresh again
 * and retires "hpc", as every earlier object lies below it; any other new hp value is stale, so no later copy of it is
 * field-tracked. A direct call keeps the callee's exit value, whose own steps were judged the same way; an hp value
 * left without a value number (a call clears the block-local map) gets "c<idx>", so a later bump is still recognized.
 */
/** @param {XaiCfgMap} c @param {bigint} idx */
function xcbHpFreshNorm(c, st0, st, ins, idx) {
  const a64P = al_equal((c.get("arch") ?? null), "a64");
  const hp = (al_truthy(a64P) ? 27n : 12n);
  const v0 = ((al_at(st0, 0n)).get(hp) ?? null);
  const v = ((st === null) ? null : ((al_at(st, 0n)).get(hp) ?? null));
  if (((v === null) || (!al_truthy(xctHpRegP(v))))) {
    return st;
  } else if (al_truthy((al_truthy(a64P) ? al_eq(head(ins), sym("bl")) : al_equal(head(ins), 9n)))) {
    const st2 = xcbSetVn(st, hp, v, ("c" + al_str(idx)));
    return [al_at(st2, 0n), al_at(st2, 1n), al_at(st2, 2n), mapDel(al_at(st2, 3n), "hpc")];
  } else if (al_eq(v, v0)) {
    if ((xcbVn(st, hp) === null)) {
      return xcbSetVn(st, hp, v, ("c" + al_str(idx)));
    } else {
      return st;
    }
  } else {
    const vn = xcbVn(st, hp);
    const o = ((vn === null) ? null : ((al_at(st, 3n)).get(("o" + al_str(vn))) ?? null));
    const src = ((pairp(o) && (tail(o) > 0n)) ? head(o) : null);
    const fresh = (
      (!(src === null))
        ? (
          al_equal(src, ((al_at(st, 3n)).get("hpc") ?? null))
            ? true
            : ((!(v0 === null)) ? (al_truthy(xctHpFreshP(v0)) ? al_equal(src, xcbVn(st0, hp)) : null) : null)
        )
        : null
    );
    const st2 = xcbSetVn(st, hp, xctWithPo(v, (al_truthy(fresh) ? 0n : null)), ((vn === null) ? ("c" + al_str(idx)) : vn));
    if (al_truthy(fresh)) {
      return [al_at(st2, 0n), al_at(st2, 1n), al_at(st2, 2n), mapDel(al_at(st2, 3n), "hpc")];
    } else {
      return st2;
    }
  }
}

/**
 * movzx r32, r8 of register d: when the low byte is still the setcc result recorded for d's current value number,
 * the result is exactly that 0/1 bit (the stale upper bits and their taint are discarded), else a zero extension.
 */
/** @param {bigint} d */
function xcbMovzx8(st, d) {
  const e = ((al_at(st, 3n)).get(("lb" + al_str(d))) ?? null);
  if ((pairp(e) && (!(xcbVn(st, d) === null)) && al_equal(head(e), xcbVn(st, d)))) {
    return xctZext(tail(e), 1n);
  } else {
    return xctZext(xcbReg(st, d), 8n);
  }
}

/**
 * Unary and multiply/divide forms: neg, not, mul, imul, div, idiv, div-r32, cqo, popcnt/bsf/bsr, ror32, bswap32, imul-rri.
 * neg and not keep their operand's region set; enforces exact arity and GPR 0..15 fail closed.
 */
/** @param {XaiCfgMap} c @param {bigint} idx */
function xcbStepUnary(c, st, ins, idx) {
  const op = nth(0n, ins);
  const al = xavListLen(ins);
  if ((op === 52n)) {
    if ((!(al === 1n))) {
      return [xctViol(c, (xcbWhere(c, idx) + ": malformed cqo arity (fail closed)")), st, 3n, null];
    } else {
      return [c, xcbSet(st, 2n, xctMk(xctS(xcbReg(st, 0n)), 0n, 0n, null, true, null, null)), 0n, null];
    }
  } else if (((op === 61n) ||
    (op === 62n) ||
    (op === 63n) ||
    (op === 64n) ||
    (op === 65n) ||
    (op === 66n) ||
    (op === 238n))) {
    if ((!((al === 2n) && al_truthy(xavRegOkP(nth(1n, ins)))))) {
      return [xctViol(
        c,
        (xcbWhere(c, idx) + ": invalid register in unary/mul/div op " + al_str(op) + " (fail closed)")
      ), st, 3n, null];
    } else if ((op === 62n)) {
      return [c, xcbSet(st, nth(1n, ins), xctNot(xcbReg(st, nth(1n, ins)))), 0n, null];
    } else if ((op === 61n)) {
      const a = xcbReg(st, nth(1n, ins));
      return [c, xcbSetFlags(xcbSet(st, nth(1n, ins), xctMk(xctS(a), xctLomask(xctTz(a, 0n)), 0n, null, null, xctMemRs(a), null)), xctS(a), null), 0n, null];
    } else if (((op === 63n) || (op === 64n))) {
      const a = xcbReg(st, 0n);
      const b = xcbReg(st, nth(1n, ins));
      const lo = xctMul(a, b);
      const hi = xctData([a, b]);
      return [c, xcbSetFlags(xcbSet(xcbSet(st, 0n, lo), 2n, hi), al_or(al_at(xcbFlags(st), 0n), () => xctS(hi)), null), 0n, null];
    } else {
      const avs = [xcbReg(st, 0n), xcbReg(st, 2n), xcbReg(st, nth(1n, ins))];
      const r0 = xctData(avs);
      const r = ((op === 238n) ? xctZext(r0, 32n) : r0);
      const nm = ((op === 65n) ? "div" : ((op === 66n) ? "idiv" : "div-r32"));
      const c1 = (
        al_truthy(xctS(r))
          ? xctViol(c, (xcbWhere(c, idx) + ": secret operand to variable-latency " + nm))
          : c
      );
      return [c1, xcbSetFlags(xcbSet(xcbSet(st, 0n, r), 2n, r), al_or(al_at(xcbFlags(st), 0n), () => xctS(r)), null), 0n, null];
    }
  } else if ((op === 77n)) {
    const d = nth(1n, ins);
    const s = nth(2n, ins);
    const imm = nth(3n, ins);
    if (((!(al === 4n)) ||
      (!al_truthy(xavRegOkP(d))) ||
      (!al_truthy(xavRegOkP(s))) ||
      (!al_truthy(xavI32OkP(imm))))) {
      return [xctViol(c, (xcbWhere(c, idx) + ": imul-rri operand out of x86-64 i32 range (fail closed)")), st, 3n, null];
    } else {
      const a = xcbReg(st, s);
      const noOvf = (al_truthy(xctFx(a)) ? (al_bool((imm >= 0n)) && al_bool((imm <= 8n))) : null);
      const res = ((imm === 8n) ? xctShlK(a, 3n) : xctMul(a, xctConst(imm)));
      return [c, xcbSetFlags(xcbSet(st, d, res), al_or(al_at(xcbFlags(st), 0n), () => xctS(a)), (al_truthy(noOvf) ? ["no-ovf"] : ((!al_truthy(xctS(a))) ? ["pub-o"] : null))), 0n, null];
    }
  } else if (((op === 69n) || (op === 78n) || (op === 189n) || (op === 139n))) {
    if ((!((al === 3n) && al_truthy(xavRegOkP(nth(1n, ins))) && al_truthy(xavRegOkP(nth(2n, ins)))))) {
      return [xctViol(
        c,
        (xcbWhere(c, idx) + ": invalid register in bit-scan/popcnt op " + al_str(op) + " (fail closed)")
      ), st, 3n, null];
    } else {
      const a = xcbReg(st, nth(2n, ins));
      if ((op === 69n)) {
        return [c, xcbSetFlags(xcbSet(st, nth(1n, ins), xctMk(xctS(a), 65408n, 0n, true, true, null, null)), xctS(a), null), 0n, null];
      } else {
        const old = xcbReg(st, nth(1n, ins));
        const r = (
          (xctKo(a) === 0n)
            ? xctJoin(old, xctMk(xctS(a), 65408n, 0n, true, true, null, null))
            : xctMk(xctS(a), 65408n, 0n, true, true, null, null)
        );
        return [c, xcbSetFlags(xcbSet(st, nth(1n, ins), xctWithS(r, al_or(xctS(r), () => xctS(a)))), al_or(al_at(xcbFlags(st), 0n), () => xctS(a)), null), 0n, null];
      }
    }
  } else {
    return xcbStepRot(c, st, ins, idx);
  }
}

/**
 * ror r32, imm (137) changes only CF/OF (nothing when the count is 0), bswap32 (138) and bswap64 (207) change no flags;
 * only 32-bit zero-extending forms (137/138) are guaranteed to stay in signed 61-bit fixnum range (fx = t). The result
 * keeps the operand's region set (xct-mem-rs): two bswap64 are the pointer again.
 */
/** @param {XaiCfgMap} c @param {bigint} idx */
function xcbStepRot(c, st, ins, idx) {
  const op = nth(0n, ins);
  const al = xavListLen(ins);
  const d = nth(1n, ins);
  const bsw = (al_bool((op === 138n)) || al_bool((op === 207n)));
  const cnt = (al_truthy(bsw) ? 0n : nth(2n, ins));
  if (((!(al === (al_truthy(bsw) ? 2n : 3n))) ||
    (!al_truthy(xavRegOkP(d))) ||
    (!al_truthy(fixnump(cnt))) ||
    (cnt < 0n) ||
    (cnt > 31n))) {
    return [xctViol(c, (xcbWhere(c, idx) + ": invalid register or rotate immediate out of 0..31 (fail closed)")), st, 3n, null];
  } else {
    const a = xcbReg(st, d);
    const st1 = xcbSet(st, d, xctMk(xctS(a), 0n, 0n, null, al_bool((!(op === 207n))), xctMemRs(a), null));
    if ((al_truthy(bsw) || ((cnt & 31n) === 0n))) {
      return [c, st1, 0n, null];
    } else {
      return [c, xcbSetFlags(st1, al_or(al_at(xcbFlags(st), 0n), () => xctS(a)), null), 0n, null];
    }
  }
}

/** Memory load/store forms (64/32/16/8-bit, indexed, XMM/YMM) and push/pop; enforces exact arity and GPR/XMM separation. */
/** @param {XaiCfgMap} c @param {bigint} idx */
function xcbStepMem(c, st, ins, idx) {
  const op = nth(0n, ins);
  const al = xavListLen(ins);
  if (((op === 2n) ||
    (op === 38n) ||
    (op === 135n) ||
    (op === 143n) ||
    (op === 245n) ||
    (op === 261n))) {
    if ((!(al === 4n))) {
      return [xctViol(c, (xcbWhere(c, idx) + ": malformed GPR load arity (fail closed)")), st, 3n, null];
    } else {
      const w = ((op === 2n) ? 8n : ((op === 38n) ? 1n : (((op === 135n) || (op === 261n)) ? 4n : 2n)));
      return xcbLdGpr(c, st, idx, nth(1n, ins), nth(2n, ins), -1n, nth(3n, ins), w, (al_bool((op === 143n)) || al_bool((op === 261n))));
    }
  } else if (((op === 40n) ||
    (op === 246n) ||
    (op === 42n) ||
    (op === 247n) ||
    (op === 44n) ||
    (op === 187n) ||
    (op === 120n))) {
    if ((!((al === 4n) || (al === 5n)))) {
      return [xctViol(c, (xcbWhere(c, idx) + ": malformed indexed GPR load arity (fail closed)")), st, 3n, null];
    } else {
      const sc = (((op === 42n) || (op === 120n)) ? 4n : ((op === 44n) ? 8n : 1n));
      const w = ((op === 40n) ? 1n : ((op === 246n) ? 2n : (((op === 44n) || (op === 187n)) ? 8n : 4n)));
      return xcbLdGprSc(c, st, idx, nth(1n, ins), nth(2n, ins), nth(3n, ins), sc, xcbIdxDisp(ins), w, al_bool((op === 120n)));
    }
  } else if (((op === 196n) || (op === 197n))) {
    const sc = nth(5n, ins);
    if ((!(al === 6n))) {
      return [xctViol(c, (xcbWhere(c, idx) + ": malformed SSE SIB load arity (fail closed)")), st, 3n, null];
    } else if ((!(al_truthy(fixnump(sc)) && (sc >= 0n) && (sc <= 3n)))) {
      return [xctViol(c, (xcbWhere(c, idx) + ": invalid SIB scale in SSE load (fail closed)")), st, 3n, null];
    } else {
      return xcbLdXmmSc(c, st, idx, nth(1n, ins), nth(2n, ins), nth(3n, ins), al_wrap((1n << (sc & 63n))), nth(4n, ins), ((op === 196n) ? 8n : 4n), null, null);
    }
  } else if ((op === 210n)) {
    const sc = nth(5n, ins);
    const kd = nth(6n, ins);
    if ((!(al === 7n))) {
      return [xctViol(c, (xcbWhere(c, idx) + ": malformed vector SIB load arity (fail closed)")), st, 3n, null];
    } else if ((!(al_truthy(fixnump(sc)) &&
      (sc >= 0n) &&
      (sc <= 3n) &&
      al_truthy(fixnump(kd)) &&
      (kd >= 0n) &&
      (kd <= 3n)))) {
      return [xctViol(c, (xcbWhere(c, idx) + ": invalid SIB scale or kind in vector load (fail closed)")), st, 3n, null];
    } else {
      return xcbLdXmmSc(c, st, idx, nth(1n, ins), nth(2n, ins), nth(3n, ins), al_wrap((1n << (sc & 63n))), nth(4n, ins), xavVsibWidth(ins), null, al_bool((kd >= 2n)));
    }
  } else if ((op === 211n)) {
    const sc = nth(5n, ins);
    const kd = nth(6n, ins);
    if ((!((al === 7n) &&
      al_truthy(fixnump(sc)) &&
      (sc >= 0n) &&
      (sc <= 3n) &&
      al_truthy(fixnump(kd)) &&
      (kd >= 0n) &&
      (kd <= 3n)))) {
      return [xctViol(c, (xcbWhere(c, idx) + ": invalid SIB scale or kind in vector store (fail closed)")), xcbDropSv(st), 3n, null];
    } else {
      return xcbStXmmSc(c, st, idx, nth(1n, ins), nth(2n, ins), al_wrap((1n << (sc & 63n))), nth(4n, ins), xavVsibWidth(ins), nth(3n, ins));
    }
  } else if (al_truthy(xcbXmmLoadW(op))) {
    return xcbLdX(c, st, ins, idx);
  } else if ((op === 3n)) {
    if ((!(al === 4n))) {
      return [xctViol(c, (xcbWhere(c, idx) + ": malformed GPR store arity (fail closed)")), xcbDropSv(st), 3n, null];
    } else {
      return xcbStReg(c, st, idx, nth(1n, ins), nth(2n, ins), nth(3n, ins));
    }
  } else if (((op === 39n) || (op === 136n) || (op === 144n))) {
    if ((!(al === 4n))) {
      return [xctViol(c, (xcbWhere(c, idx) + ": malformed GPR store arity (fail closed)")), xcbDropSv(st), 3n, null];
    } else {
      return xcbStGpr(c, st, idx, nth(1n, ins), -1n, nth(2n, ins), ((op === 39n) ? 1n : ((op === 136n) ? 4n : 2n)), nth(3n, ins));
    }
  } else if ((op === 142n)) {
    if (((!(al === 4n)) || (!(al_truthy(xavI32OkP(nth(3n, ins))))))) {
      return [xctViol(c, (xcbWhere(c, idx) + ": mov-mi64 immediate out of x86-64 i32 range (fail closed)")), st, 3n, null];
    } else {
      return xcbSt(c, st, idx, nth(1n, ins), -1n, nth(2n, ins), 8n, xctConst(nth(3n, ins)));
    }
  } else if (((op === 41n) || (op === 43n) || (op === 248n) || (op === 45n) || (op === 188n))) {
    if ((!((al === 4n) || (al === 5n)))) {
      return [xctViol(c, (xcbWhere(c, idx) + ": malformed indexed GPR store arity (fail closed)")), xcbDropSv(st), 3n, null];
    } else {
      const sc = ((op === 43n) ? 4n : ((op === 45n) ? 8n : 1n));
      const w = ((op === 41n) ? 1n : (((op === 43n) || (op === 248n)) ? 4n : 8n));
      return xcbStGprSc(c, st, idx, nth(1n, ins), nth(2n, ins), sc, xcbIdxDisp(ins), w, nth(3n, ins));
    }
  } else if (al_truthy(xcbXmmStoreW(op))) {
    if ((!(al === 4n))) {
      return [xctViol(c, (xcbWhere(c, idx) + ": malformed XMM/YMM store arity (fail closed)")), xcbDropSv(st), 3n, null];
    } else {
      return xcbStXmm(c, st, idx, nth(1n, ins), -1n, nth(2n, ins), xcbXmmStoreW(op), nth(3n, ins));
    }
  } else if ((op === 190n)) {
    return xcbStepRmw(c, st, ins, idx);
  } else {
    return xcbStepStack(c, st, ins, idx);
  }
}

/**
 * `alu qword [base+idx+disp], src` (190): the loaded word combined with src by the ALU op (nth 5, only the
 * add/sub/or/and/xor arms 23..27 of xcb-alu, else fail closed) is stored back; the flags take both operands' taint.
 */
/** @param {XaiCfgMap} c @param {bigint} idx */
function xcbStepRmw(c, st, ins, idx) {
  if ((!(xavListLen(ins) === 6n))) {
    return [xctViol(c, (xcbWhere(c, idx) + ": malformed read-modify-write arity (fail closed)")), st, 3n, null];
  } else if ((!(al_truthy(fixnump(nth(5n, ins))) && (nth(5n, ins) >= 23n) && (nth(5n, ins) <= 27n)))) {
    return [xctViol(
      c,
      (xcbWhere(c, idx) + ": read-modify-write ALU field outside add/sub/or/and/xor (fail closed)")
    ), st, 3n, null];
  } else if ((!(al_truthy(xavRegOkP(nth(3n, ins)))))) {
    return [xctViol(c, (xcbWhere(c, idx) + ": invalid source register in read-modify-write (fail closed)")), st, 3n, null];
  } else {
    const [c2, av] = xcbLoad(c, st, nth(1n, ins), nth(2n, ins), nth(4n, ins), 8n, null, idx);
    const b = xcbReg(st, nth(3n, ins));
    const [r, src] = xcbAlu(nth(5n, ins), av, b);
    const [c3, st3] = xcbStore(c2, st, nth(1n, ins), nth(2n, ins), nth(4n, ins), 8n, r, idx);
    return [c3, xcbSetFlags(st3, al_or(xctS(av), () => xctS(b)), src), 0n, null];
  }
}

/** Byte width of an XMM/YMM load opcode, or nil when op is not one. */
/** @param {bigint} op */
function xcbXmmLoadW(op) {
  if (((op === 81n) || (op === 97n) || (op === 134n) || (op === 171n))) {
    return 16n;
  } else if (((op === 106n) || (op === 121n) || (op === 127n))) {
    return 32n;
  } else if (((op === 114n) || (op === 126n))) {
    return 4n;
  } else if (((op === 95n) || (op === 111n))) {
    return 8n;
  } else {
    return null;
  }
}

/** True when XMM/YMM load opcode op is a VEX 256-bit load (writes full ymm; legacy non-VEX SSE loads preserve ymm[255:128]). */
/** @param {bigint} op @returns {boolean} */
function xcbXmmLoadVex256P(op) {
  return (
    al_bool((op === 106n)) ||
    (
      al_bool((op === 111n)) ||
      (
        al_bool((op === 121n)) ||
        (
          al_bool((op === 126n)) ||
          (al_bool((op === 127n)) || (al_bool((op === 134n)) || al_bool((op === 171n))))
        )
      )
    )
  );
}

/** Byte width of an XMM/YMM store opcode, or nil when op is not one. */
/** @param {bigint} op */
function xcbXmmStoreW(op) {
  if ((op === 96n)) {
    return 8n;
  } else if ((op === 115n)) {
    return 4n;
  } else if (((op === 98n) || (op === 151n))) {
    return 16n;
  } else if (((op === 107n) || (op === 122n) || (op === 128n))) {
    return 32n;
  } else {
    return null;
  }
}

/**
 * XMM/YMM load (dst xmm, base, disp) with its true width; vcvtps2pd from memory is a floating-point sink.
 * Legacy non-VEX SSE loads (81, 95, 97, 114) preserve ymm[255:128]; VEX 256-bit loads overwrite both lanes.
 */
/** @param {XaiCfgMap} c @param {bigint} idx */
function xcbLdX(c, st, ins, idx) {
  const op = nth(0n, ins);
  if ((!(xavListLen(ins) === 4n))) {
    return [xctViol(c, (xcbWhere(c, idx) + ": malformed XMM/YMM load arity (fail closed)")), st, 3n, null];
  } else {
    const [c2, st2, ctl, tgt] = xcbLdXmmSc(c, st, idx, nth(1n, ins), nth(2n, ins), -1n, 1n, nth(3n, ins), xcbXmmLoadW(op), null, xcbXmmLoadVex256P(op));
    if (((op === 134n) &&
      (!(ctl === 3n)) &&
      al_truthy(xctS(xcbReg(st2, al_wrap((16n + nth(1n, ins)))))))) {
      return [xctViol(c2, (xcbWhere(c, idx) + ": secret operand to floating-point MIR opcode 134")), st2, ctl, tgt];
    } else {
      return [c2, st2, ctl, tgt];
    }
  }
}

/** GPR load helper (scale 1): writes the loaded value into GPR dst (0..15). */
/** @param {XaiCfgMap} c @param {bigint} idx @param {bigint} w @param {boolean} signedP */
function xcbLdGpr(c, st, idx, dst, b, ix, disp, w, signedP) {
  return xcbLdGprSc(c, st, idx, dst, b, ix, 1n, disp, w, signedP);
}

/**
 * Bind `vn` (or an existing block-local VN) for an aligned 8-byte active stack-slot load into GPR `dst`, so
 * subsequent `cmp dst, bound; jcc` refines BOTH `dst` and the spilled slot while keeping pair-load VNs distinct.
 */
/** @param {XaiCfgMap} c @param {bigint} w @param {string} vn */
function xcbBindStackLdVn(c, st, dst, b, ix, disp, w, av, vn) {
  const so = (((w === 8n) && (ix < 0n)) ? xctSo(xcbReg(st, b)) : null);
  const off = ((so === null) ? null : xcbFxAdd(so, disp));
  const sp = ((off === null) ? null : xcbCurSp(c, st));
  if (((!(off === null)) &&
    ((off & 7n) === 0n) &&
    al_truthy(xcbActiveSlotP(sp, off)) &&
    (!al_truthy(xctS(av))) &&
    (xctRs(av) === null) &&
    (xctSo(av) === null))) {
    const ex = ((al_at(st, 3n)).get(("sv" + al_str(off))) ?? null);
    if ((pairp(ex) && (!(tail(ex) === null)))) {
      return xcbSetVn(st, dst, av, tail(ex));
    } else {
      return xcbSetVn(xcbSetSlotVn(st, sp, off, av, vn), dst, av, vn);
    }
  } else {
    return xcbSetVn(st, dst, av, vn);
  }
}

/**
 * Scaled GPR load helper: writes the loaded value from [b + ix*sc + disp] into GPR dst (0..15).
 * Marks jump-table target provenance when loading an 8-byte in-range entry with disp 0 from an audited xjtbl base.
 */
/** @param {XaiCfgMap} c @param {bigint} idx @param {bigint} sc @param {bigint} w @param {boolean} signedP */
function xcbLdGprSc(c, st, idx, dst, b, ix, sc, disp, w, signedP) {
  if ((!al_truthy(xavRegOkP(dst)))) {
    return [xctViol(c, (xcbWhere(c, idx) + ": invalid destination GPR register in load (fail closed)")), st, 3n, null];
  } else {
    const jtlbl = (
      ((sc === 8n) &&
        (w === 8n) &&
        (!al_truthy(signedP)) &&
        (ix >= 0n) &&
        al_equal(disp, 0n) &&
        al_truthy(xavRegOkP(b)) &&
        al_truthy(xavRegOkP(ix)))
        ? xcbJtblLoadLbl(c, st, b, ix)
        : null
    );
    const [c2, av] = xcbLoadSc(c, st, b, ix, sc, disp, w, signedP, idx);
    const st1 = xcbBindStackLdVn(c2, st, dst, b, ix, disp, w, av, xcbFresh(idx));
    return [c2, ((jtlbl === null) ? st1 : xcbMarkJtt(st1, dst, jtlbl)), 0n, null];
  }
}

/** Scaled XMM/YMM load helper: writes into regs[16+xdst] (xdst in 0..15); updates yh[xdst] on VEX.256 or preserves it on legacy SSE. */
/** @param {XaiCfgMap} c @param {bigint} idx @param {bigint} sc @param {bigint} w @param {boolean} signedP @param {boolean} vex256P */
function xcbLdXmmSc(c, st, idx, xdst, b, ix, sc, disp, w, signedP, vex256P) {
  if ((!al_truthy(xavRegOkP(xdst)))) {
    return [xctViol(c, (xcbWhere(c, idx) + ": invalid destination XMM register in load (fail closed)")), st, 3n, null];
  } else {
    const [c2, av] = xcbLoadSc(c, st, b, ix, sc, disp, w, signedP, idx);
    const st1 = xcbSetVn(st, al_wrap((16n + xdst)), av, xcbFresh(idx));
    return [c2, (al_truthy(vex256P) ? xcbSetYh(st1, xdst, av) : st1), 0n, null];
  }
}

/** Store helper (scale 1). */
/** @param {XaiCfgMap} c @param {bigint} idx @param {bigint} w */
function xcbSt(c, st, idx, b, ix, disp, w, v) {
  return xcbStSc(c, st, idx, b, ix, 1n, disp, w, v);
}

/** Scaled store helper writing v to [b + ix*sc + disp]. */
/** @param {XaiCfgMap} c @param {bigint} idx @param {bigint} sc @param {bigint} w */
function xcbStSc(c, st, idx, b, ix, sc, disp, w, v) {
  const [c2, st2] = xcbStoreSc(c, st, b, ix, sc, disp, w, v, idx);
  return [c2, st2, 0n, null];
}

/** GPR store helper (scale 1) validating the source register index before reading it. */
/** @param {XaiCfgMap} c @param {bigint} idx @param {bigint} w */
function xcbStGpr(c, st, idx, b, ix, disp, w, src) {
  return xcbStGprSc(c, st, idx, b, ix, 1n, disp, w, src);
}

/** Scaled GPR store helper validating the source register index before reading it. */
/** @param {XaiCfgMap} c @param {bigint} idx @param {bigint} sc @param {bigint} w */
function xcbStGprSc(c, st, idx, b, ix, sc, disp, w, src) {
  if ((!al_truthy(xavRegOkP(src)))) {
    return [xctViol(c, (xcbWhere(c, idx) + ": invalid source register in store (fail closed)")), xcbDropSv(st), 3n, null];
  } else {
    return xcbStSc(c, st, idx, b, ix, sc, disp, w, xcbReg(st, src));
  }
}

/** XMM/YMM store helper (scale 1) validating the source vector register index before reading it. */
/** @param {XaiCfgMap} c @param {bigint} idx @param {bigint} w */
function xcbStXmm(c, st, idx, b, ix, disp, w, xsrc) {
  return xcbStXmmSc(c, st, idx, b, ix, 1n, disp, w, xsrc);
}

/** Scaled XMM/YMM store helper validating the source vector register index; 32-byte stores read full ymm (low + upper 128). */
/** @param {XaiCfgMap} c @param {bigint} idx @param {bigint} sc @param {bigint} w */
function xcbStXmmSc(c, st, idx, b, ix, sc, disp, w, xsrc) {
  if ((!al_truthy(xavRegOkP(xsrc)))) {
    return [xctViol(c, (xcbWhere(c, idx) + ": invalid source XMM register in store (fail closed)")), xcbDropSv(st), 3n, null];
  } else {
    return xcbStSc(c, st, idx, b, ix, sc, disp, w, ((w > 16n) ? xcbYmm(st, xsrc) : xcbReg(st, al_wrap((16n + xsrc)))));
  }
}

/**
 * Aligned 64-bit GPR store helper (`op 3`): forwards src's block-local value number (minting one if absent) only
 * when storing a pure public scalar to an active aligned private stack slot via a public base register.
 */
/** @param {XaiCfgMap} c @param {bigint} idx */
function xcbStReg(c, st, idx, b, disp, src) {
  if (((!al_truthy(xavRegOkP(src))) || (!al_truthy(xavRegOkP(b))) || (!al_truthy(xavI32OkP(disp))))) {
    return [xctViol(
      c,
      (xcbWhere(c, idx) + ": invalid register or memory displacement out of x86-64 i32 range (fail closed)")
    ), xcbDropSv(st), 3n, null];
  } else {
    const v = xcbReg(st, src);
    const bv = xcbReg(st, b);
    const so = xctSo(bv);
    const sp = xcbSp(st);
    const off = ((so === null) ? null : xcbFxAdd(so, disp));
    const canVn = (
      (!(off === null))
        ? (
          (!al_truthy(xctS(bv)))
            ? (
              al_truthy(xcbActiveSlotP(sp, off))
                ? (
                  al_bool((!al_truthy(xctS(v)))) &&
                  (
                    al_bool((xctRs(v) === null)) &&
                    (al_bool((xctSo(v) === null)) && (al_bool((src >= 0n)) && al_bool((src < 16n))))
                  )
                )
                : null
            )
            : null
        )
        : null
    );
    const vn0 = (al_truthy(canVn) ? xcbVn(st, src) : null);
    const vn = ((al_truthy(canVn) && (vn0 === null)) ? xcbFresh(idx) : vn0);
    const st0 = ((al_truthy(canVn) && (vn0 === null)) ? xcbSetVn(st, src, v, vn) : st);
    const [c2, st2] = xcbStoreVn(c, st0, b, -1n, disp, 8n, v, vn, idx);
    return [c2, st2, 0n, null];
  }
}

/** push/pop/push-imm (pushes validate caller-frame and 61-bit offset bounds; pops validate offset bounds and drop released slots). */
/** @param {XaiCfgMap} c @param {bigint} idx */
function xcbStepStack(c, st, ins, idx) {
  const op = nth(0n, ins);
  const al = xavListLen(ins);
  const sp = xcbSp(st);
  if ((sp === null)) {
    return [xctViol(c, (xcbWhere(c, idx) + ": untracked stack pointer (fail closed)")), st, 3n, null];
  } else if (((op === 18n) || (op === 20n))) {
    if ((!(al === 2n))) {
      return [xctViol(c, (xcbWhere(c, idx) + ": malformed push arity (fail closed)")), st, 3n, null];
    } else if (((op === 18n) && (!(al_truthy(xavRegOkP(nth(1n, ins))))))) {
      return [xctViol(c, (xcbWhere(c, idx) + ": invalid register in push (fail closed)")), st, 3n, null];
    } else if (((op === 20n) && (!(al_truthy(xavI32OkP(nth(1n, ins))))))) {
      return [xctViol(c, (xcbWhere(c, idx) + ": push immediate out of x86-64 i32 range (fail closed)")), st, 3n, null];
    } else {
      const nsp = xcbFxSub(sp, 8n);
      if ((nsp === null)) {
        return [xctViol(c, (xcbWhere(c, idx) + ": push stack offset underflow (fail closed)")), st, 3n, null];
      } else {
        const v = ((op === 18n) ? xcbReg(st, nth(1n, ins)) : xctConst(nth(1n, ins)));
        const st1 = xcbSetSp(st, nsp);
        const serr = xcbAllocaSpillErr(c, nsp, 8n);
        if ((sp > 0n)) {
          return [xctViol(c, (xcbWhere(c, idx) + ": store into the caller frame (unmodeled, fail closed)")), xcbDropSv(st1), 0n, null];
        } else if ((!(serr === null))) {
          return [xctViol(c, (xcbWhere(c, idx) + ": " + serr)), xcbDropSv(st1), 0n, null];
        } else {
          return [c, xcbStackStore(st1, nsp, nsp, 8n, v), 0n, null];
        }
      }
    }
  } else if ((op === 19n)) {
    const r = nth(1n, ins);
    if (((!(al === 2n)) || (!al_truthy(xavRegOkP(r))))) {
      return [xctViol(c, (xcbWhere(c, idx) + ": invalid register in pop (fail closed)")), st, 3n, null];
    } else if ((r === 4n)) {
      return [xctViol(c, (xcbWhere(c, idx) + ": pop rsp (unmodeled, fail closed)")), st, 3n, null];
    } else {
      const nsp = xcbFxAdd(sp, 8n);
      if ((nsp === null)) {
        return [xctViol(c, (xcbWhere(c, idx) + ": pop stack offset overflow (fail closed)")), st, 3n, null];
      } else {
        const v = xcbSlot(st, sp, sp);
        const serr = xcbAllocaSpillErr(c, sp, 8n);
        if ((!(serr === null))) {
          return [xctViol(c, (xcbWhere(c, idx) + ": " + serr)), xcbKillBelowSp(xcbSet(xcbSetSp(st, nsp), r, xctTop()), nsp), 0n, null];
        } else {
          return [c, xcbKillBelowSp(xcbSet(xcbSetSp(st, nsp), r, v), nsp), 0n, null];
        }
      }
    }
  } else {
    return [xctViol(c, (xcbWhere(c, idx) + ": unmodeled MIR opcode " + al_str(op) + " (fail closed)")), st, 3n, null];
  }
}

/**
 * Pseudo-register key under which a path tracks the last value it stored into thread-context word off: the
 * multi-value count and marker (216, 224) and the GC-scanned value slots (multi-value roots, extra arguments), or nil.
 * The key travels with the register map into callees (which read their extra arguments through it) and back with
 * their exit state (multi-value results), is rebased like any frame address, joins to top when paths disagree on
 * whether they wrote it, and is dropped at every runtime helper call.
 */
/** @param {bigint} off */
function xcbTcKey(off) {
  if (((off === 216n) || (off === 224n) || al_truthy(xctTcValSlotP(off)))) {
    return ("tc" + al_str(off));
  } else {
    return null;
  }
}

/** Record a w=8 store of v to thread-context word off in the path-tracked pseudo registers. */
/** @param {bigint} off */
function xcbTcPathStore(st, off, v) {
  const k = xcbTcKey(off);
  if ((k === null)) {
    return st;
  } else {
    return [mapPut(al_at(st, 0n), k, v), al_at(st, 1n), al_at(st, 2n), al_at(st, 3n)];
  }
}

/**
 * Join a w-byte store of v at exact thread-context byte offset off into the flow-insensitive "gs" map. An aligned
 * 8-byte store joins v into its slot; any other store rewrites a slot only in part or with another lane's bytes, so
 * it joins just v's taint and region set (xct-span-rs) into every overlapped slot, never bits a reload would misread.
 */
/** @param {XaiCfgMap} c @param {bigint} off @param {bigint} w @returns {XaiCfgMap} */
function xcbTcGsStore(c, off, w, v) {
  const d = (
    (((off & 7n) === 0n) && (w === 8n))
      ? v
      : xctMk(xctS(v), 0n, 0n, null, null, xctSpanRs(xctMemRs(v), off), null)
  );
  return xavListFold(
    ((acc, s) => {
      return mapPut(acc, "gs", mapPut((acc.get("gs") ?? null), s, xctJoin(((acc.get("gs") ?? null).get(s) ?? null), d)));
    }),
    c,
    xcbSpan(off, w)
  );
}

/**
 * True when a w-byte thread-context store at byte offset off overlaps the self-pointer word [0, 8), from which x86-64
 * code (`mov r, gs:[0]`) and the runtime read the TCB address back; no compiled code writes it.
 */
/** @param {bigint} off @param {bigint} w @returns {boolean} */
function xctTcSelfOverlapP(off, w) {
  return (al_bool((off < 8n)) && al_bool((al_wrap((off + w)) > 0n)));
}

/**
 * TCB sink check of a w-byte store of v at exact thread-context offset tco (nil when unknown, which xcb-store also
 * treats as an unattributed store): no store may leave the 128 KiB block or overlap the self-pointer word; a stack
 * address may only be the 8-byte multi-value marker at word 224 (the one frame address compiled code stores in the
 * TCB: anywhere else a reload, or the runtime, would dereference it unseen); and a value that is secret or reaches
 * secret data (xct-reach-taint) is a sink unless it is an exact 8-byte value-slot write of a tagged fixnum or of a
 * public value, whose taint the slot keeps for every reader.
 */
/** @param {XaiCfgMap} c @param {bigint} w @param {string} where @returns {XaiCfgMap} */
function xcbTcStoreCheck(c, tco, w, v, where) {
  const c0 = (
    ((!(tco === null)) && (!(al_truthy(xctTcInBlockP(tco, w)))))
      ? xctViol(c, (where + ": store outside the 128 KiB thread-context block (fail closed)"))
      : c
  );
  const c1 = (
    ((!(tco === null)) && al_truthy(xctTcSelfOverlapP(tco, w)))
      ? xctViol(c0, (where + ": store overlapping the TCB self-pointer word [0, 8) (fail closed)"))
      : c0
  );
  const c2 = (
    ((!(xctSo(v) === null)) && (!(al_equal(tco, 224n) && (w === 8n))))
      ? xctViol(
        c1,
        (where + ": stack address stored into the thread control block outside the multi-value marker word 224")
      )
      : c1
  );
  const fixOk = (
    (!(tco === null))
      ? (
        (w === 8n)
          ? al_or(
            xctTcFixSlotP(tco, v),
            () => (al_truthy(xctTcValSlotP(tco)) ? al_bool((!al_truthy(xctS(v)))) : null)
          )
          : null
      )
      : null
  );
  if ((al_truthy(xctReachTaint(c2, v)) && (!al_truthy(fixOk)))) {
    return xctViol(c2, (where + ": secret store into the thread control block"));
  } else {
    return c2;
  }
}

/**
 * Path-tracked thread-context words after a w-byte store of v through a TCB pointer at exact offset tco (nil when
 * unknown): an aligned 8-byte store records v, any other store forgets every tracked word (a partial store joins only
 * into the flow-insensitive map), and a store that may overlap the self-pointer word (an unknown offset may) also
 * forgets "tcself", so a later `mov r, gs:[0]` fails closed.
 */
/** @param {bigint} w */
function xcbTcStorePath(st, tco, w, v) {
  if (((tco === null) || al_truthy(xctTcSelfOverlapP(tco, w)))) {
    return xcbDropTc(st);
  } else if ((((tco & 7n) === 0n) && (w === 8n))) {
    return xcbTcPathStore(st, tco, v);
  } else {
    return xcbDropTcWords(st);
  }
}

/**
 * Load thread-context word off: the path-tracked value when this path (or a caller or callee on it) stored it and
 * the paths agree that it did, else the flow-insensitive "gs" map (xct-tc-load), which joins every store anywhere
 * (including stores later in execution order, on sibling paths, before a runtime helper call or in another frame),
 * so every word read from it, tracked or not, is widened (xct-tc-widen).
 */
/** @param {XaiCfgMap} c @param {bigint} off @param {string} where */
function xcbTcPathLoad(c, st, off, where) {
  const k = xcbTcKey(off);
  const v = ((k === null) ? null : ((al_at(st, 0n)).get(k) ?? null));
  if (((!(v === null)) && (!al_truthy(xctTopLikeP(v))))) {
    return [c, v];
  } else {
    const [c1, gv] = xctTcLoad(c, off, where);
    return [c1, xctTcWiden(gv)];
  }
}

/**
 * Flow-insensitive fallback value of a thread-context word: only v's taint and its region set as its bytes carry it
 * (xct-mem-rs: a frame address stored in another frame is never rebased, so it becomes unattributed). The word may
 * still hold whatever it held before any store the map joins, so every known bit (a value slot's fixnum tag too), the
 * range flag, non-negativity and object position is dropped, and no reload of it can prune a reachable branch.
 */
function xctTcWiden(v) {
  return xctMk(xctS(v), 0n, 0n, null, null, xctMemRs(v), null);
}

/**
 * Seed the entry function's extra-argument words into the entry state's path-tracked pseudo registers as well, so
 * its prologue reloads them exactly (the "gs" fallback is widened).
 */
/** @param {readonly unknown[]} avs @param {bigint} i @param {bigint} nreg */
function xcbSeedTcArgs(st, avs, i, nreg) {
  if ((avs === null)) {
    return st;
  } else if ((i < nreg)) {
    return xcbSeedTcArgs(st, tail(avs), al_wrap((i + 1n)), nreg);
  } else {
    return xcbSeedTcArgs(xcbTcPathStore(st, al_wrap((512n + al_wrap((8n * al_wrap((i - nreg)))))), head(avs)), tail(avs), al_wrap((i + 1n)), nreg);
  }
}

/** True when v carries no more information than fail-closed top (what a join with a path lacking the key yields). */
/** @returns {boolean} */
function xctTopLikeP(v) {
  return (
    al_truthy(xctS(v))
      ? (
        al_bool((xctKz(v) === 0n)) &&
        (
          al_bool((xctKo(v) === 0n)) &&
          (al_bool((!(xctRs(v) === null))) && al_bool(xctRs(v).has("unk")))
        )
      )
      : null
  );
}

/**
 * Forget every path-tracked thread-context word, and the self-pointer flag "tcself" with them: the store that calls it
 * (through an unattributed pointer or a TCB pointer of unknown offset) may rewrite any of them, gs:[0] included.
 */
function xcbDropTc(st) {
  return [
    xavListFold(
      ((acc, k) => {
        if ((stringp(k) && al_truthy(xavStrStartsWithP(k, "tc")))) {
          return mapDel(acc, k);
        } else {
          return acc;
        }
      }),
      al_at(st, 0n),
      mapKeys(al_at(st, 0n))
    ),
    al_at(st, 1n),
    al_at(st, 2n),
    al_at(st, 3n)
  ];
}

/**
 * Forget every path-tracked thread-context word but "tcself": a runtime helper (or a TCB store at a known offset
 * outside [0, 8)) may rewrite any word except the self-pointer word gs:[0].
 */
function xcbDropTcWords(st) {
  const sv = ((al_at(st, 0n)).get("tcself") ?? null);
  const st2 = xcbDropTc(st);
  if ((sv === null)) {
    return st2;
  } else {
    return [mapPut(al_at(st2, 0n), "tcself", sv), al_at(st2, 1n), al_at(st2, 2n), al_at(st2, 3n)];
  }
}

/**
 * GS (thread control block) and RIP-relative global accesses. Every `mov r, gs:[off]` (the self-pointer word
 * gs:[0] included) is a TCB load at exact offset off (xcb-tc-load-w); enforces x86-64 reg/i32/label encodability.
 */
/** @param {XaiCfgMap} c @param {bigint} idx */
function xcbStepGlobal(c, st, ins, idx) {
  const op = nth(0n, ins);
  const al = xavListLen(ins);
  if ((op === 70n)) {
    if (((!(al === 3n)) ||
      (!(al_truthy(xavRegOkP(nth(1n, ins))))) ||
      (!(al_truthy(xavI32OkP(nth(2n, ins))))))) {
      return [xctViol(c, (xcbWhere(c, idx) + ": gs load operand out of x86-64 i32 range (fail closed)")), st, 3n, null];
    } else {
      const [c1, v] = xcbTcLoadW(c, st, nth(2n, ins), 8n, null, xcbWhere(c, idx));
      return [c1, xcbSetVn(st, nth(1n, ins), v, xcbFresh(idx)), 0n, null];
    }
  } else if (((op === 71n) || (op === 150n))) {
    const off = nth(1n, ins);
    const s2 = nth(2n, ins);
    if (((!(al === 3n)) ||
      (!al_truthy(xavI32OkP(off))) ||
      al_truthy(((op === 71n) ? al_bool((!al_truthy(xavRegOkP(s2)))) : al_bool((!al_truthy(xavI32OkP(s2)))))))) {
      return [xctViol(c, (xcbWhere(c, idx) + ": gs store operand out of x86-64 i32 range (fail closed)")), st, 3n, null];
    } else {
      const v = ((op === 71n) ? xcbReg(st, s2) : xctConst(s2));
      return [xcbTcGsStore(xcbTcStoreCheck(c, off, 8n, v, xcbWhere(c, idx)), off, 8n, v), xcbTcStorePath(st, off, 8n, v), 0n, null];
    }
  } else if (((op === 15n) || (op === 16n) || (op === 180n))) {
    if ((!((al === 3n) && al_truthy(xavRegOkP(nth(1n, ins))) && al_truthy(xavLblOperandOkP(nth(2n, ins)))))) {
      return [xctViol(
        c,
        (xcbWhere(c, idx) + ": invalid x86-64 global operand in op " + al_str(op) + " (fail closed)")
      ), st, 3n, null];
    } else if ((op === 15n)) {
      const r = nth(1n, ins);
      const lbl = nth(2n, ins);
      const st1 = xcbSetVn(st, r, xctPtrAv(("g:" + al_str(lbl)), "obj"), xcbFresh(idx));
      return [c, (al_truthy(xcbFnHasJtblP(c, lbl)) ? xcbMarkJtb(st1, r, lbl) : st1), 0n, null];
    } else if ((op === 16n)) {
      return [c, xcbSetVn(st, nth(1n, ins), xctCellLoadAv(c, nth(2n, ins)), xcbFresh(idx)), 0n, null];
    } else {
      const [s, fx_2] = xctRgReadLoop(c, [("g:" + al_str(nth(2n, ins)))], null, null, true);
      return [c, xcbSetVn(st, al_wrap((nth(1n, ins) + 16n)), xctMk(s, 0n, 0n, null, fx_2, xctUnkRs(), null), xcbFresh(idx)), 0n, null];
    }
  } else if ((!((al === 3n) && al_truthy(xavLblOperandOkP(nth(1n, ins))) && al_truthy(xavRegOkP(nth(2n, ins)))))) {
    return [xctViol(
      c,
      (xcbWhere(c, idx) + ": invalid x86-64 global operand in op " + al_str(op) + " (fail closed)")
    ), st, 3n, null];
  } else {
    return [xctRgWriteLoop(
      c,
      [("g:" + al_str(nth(1n, ins)))],
      null,
      xctStoreTaint(c, xcbReg(st, nth(2n, ins))),
      null
    ), st, 0n, null];
  }
}

/** Validate exact arity, 0..15 register bounds, and immediate ranges for every x86-64 SIMD register opcode. */
/** @param {bigint} op @param {readonly unknown[]} ins @returns {(string | null)} */
function xcbSimdOpErr(op, ins) {
  const al = xavListLen(ins);
  const r1 = nth(1n, ins);
  const r2 = nth(2n, ins);
  const r3 = nth(3n, ins);
  const ok = (
    al_truthy(xavRegOkP(r1))
      ? ((op === 220n) ? (
        (al === 3n)
          ? (al_truthy(fixnump(r2)) ? (al_bool((r2 >= 0n)) && al_bool((r2 <= 255n))) : null)
          : null
      ) : ((op === 226n) ? (
        (al === 4n)
          ? (al_truthy(xavRegOkP(r2)) ? (al_truthy(fixnump(r3)) ? al_bool((r3 === 0n)) : null) : null)
          : null
      ) : ((op === 258n) ? (
        (al === 4n)
          ? (
            al_truthy(xavRegOkP(r2))
              ? (al_truthy(fixnump(r3)) ? (al_bool((r3 === 0n)) || al_bool((r3 === 1n))) : null)
              : null
          )
          : null
      ) : ((op === 257n) ? (
        (al === 5n)
          ? (
            al_truthy(xavRegOkP(r2))
              ? (
                al_truthy(xavRegOkP(r3))
                  ? (
                    al_truthy(fixnump(nth(4n, ins)))
                      ? (al_bool((nth(4n, ins) === 0n)) || al_bool((nth(4n, ins) === 1n)))
                      : null
                  )
                  : null
              )
              : null
          )
          : null
      ) : (((op === 112n) ||
        (op === 155n) ||
        (op === 157n) ||
        (op === 221n) ||
        (op === 223n) ||
        (op === 239n) ||
        (op === 253n) ||
        (op === 254n) ||
        (op === 255n) ||
        (op === 262n) ||
        (op === 265n)) ? (
        (al === 4n)
          ? (
            al_truthy(xavRegOkP(r2))
              ? (al_truthy(fixnump(r3)) ? (al_bool((r3 >= 0n)) && al_bool((r3 <= 255n))) : null)
              : null
          )
          : null
      ) : (((op === 110n) || (op === 125n)) ? (
        ((al === 4n) || ((al === 5n) && al_equal(nth(4n, ins), 0n)))
          ? (al_truthy(xavRegOkP(r2)) ? xavRegOkP(r3) : null)
          : null
      ) : ((al_truthy(xcbFmaP(op)) || al_truthy(xcbSimdThreeP(op))) ? ((al === 4n) ? (al_truthy(xavRegOkP(r2)) ? xavRegOkP(r3) : null) : null) : ((al === 3n) ? xavRegOkP(r2) : null))))))))
      : null
  );
  if (al_truthy(ok)) {
    return null;
  } else {
    return ("invalid x86-64 SIMD operand in op " + al_str(op) + " (fail closed)");
  }
}

/** True when SIMD register opcode ins is a 128-bit VEX write (clears ymm[255:128] to zero). */
/** @param {bigint} op @param {readonly unknown[]} ins @returns {boolean} */
function xcbSimdVex128P(op, ins) {
  return (
    al_bool((op === 112n)) ||
    (
      al_bool((op === 161n)) ||
      (
        al_bool((op === 162n)) ||
        (
          al_bool((op === 215n)) ||
          (
            al_bool((op === 216n)) ||
            (
              al_bool((op === 225n)) ||
              (
                al_bool((op === 226n)) ||
                (
                  al_bool((op === 258n)) ||
                  (
                    al_bool((op === 259n)) ||
                    (
                      (al_bool((op === 110n)) || al_bool((op === 125n))) &&
                      (al_bool((xavListLen(ins) === 5n)) && al_equal(nth(4n, ins), 0n))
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

/** True when SIMD register opcode ins is a 256-bit VEX write (reads/writes full ymm). */
/** @param {bigint} op @param {readonly unknown[]} ins @returns {boolean} */
function xcbSimdVex256P(op, ins) {
  return (
    (!(al_truthy(xcbSimdVex128P(op, ins))))
      ? al_or(
        xcbSimdThreeP(op),
        () => xavListAnyP(
          ((x) => {
            return al_bool((x === op));
          }),
          [133n, 164n, 165n, 166n, 167n, 173n, 214n, 253n, 254n, 255n, 256n, 265n]
        )
      )
      : null
  );
}

/** Read source abstract values of one validated x86-64 SIMD register op (reading full ymm for 256-bit VEX sources). */
/** @param {bigint} op @param {readonly unknown[]} ins @returns {readonly unknown[]} */
function xcbSimdRead(st, op, ins) {
  const x1 = nth(1n, ins);
  const d = al_wrap((16n + nth(1n, ins)));
  const x2 = nth(2n, ins);
  const v256 = xcbSimdVex256P(op, ins);
  if (((op === 79n) || (op === 259n))) {
    return [xcbReg(st, x2)];
  } else if ((op === 132n)) {
    return [xcbYmm(st, x2)];
  } else if (((op === 80n) || (op === 84n) || (op === 93n) || (op === 260n))) {
    return [xcbReg(st, al_wrap((16n + x2)))];
  } else if (((op === 112n) || (op === 258n))) {
    return [(((nth(3n, ins) & 1n) === 0n) ? xcbReg(st, al_wrap((16n + x2))) : xcbYh(st, x2))];
  } else if ((op === 92n)) {
    return [xcbReg(st, d), xcbReg(st, x2)];
  } else if ((op === 94n)) {
    return [xcbReg(st, al_wrap((16n + x2))), xcbReg(st, d)];
  } else if (((op === 152n) ||
    (op === 133n) ||
    (op === 165n) ||
    (op === 166n) ||
    (op === 167n) ||
    (op === 173n) ||
    (op === 225n) ||
    (op === 226n) ||
    (op === 256n))) {
    return [xcbReg(st, al_wrap((16n + x2)))];
  } else if (((op === 164n) ||
    (op === 214n) ||
    (op === 253n) ||
    (op === 254n) ||
    (op === 255n) ||
    (op === 265n))) {
    return [xcbYmm(st, x2)];
  } else if ((op === 220n)) {
    return [xcbReg(st, d)];
  } else if ((op === 257n)) {
    return [xcbYmm(st, x2), xcbReg(st, al_wrap((16n + nth(3n, ins))))];
  } else if (al_truthy(xcbFmaP(op))) {
    if (al_truthy(v256)) {
      return [xcbYmm(st, x1), xcbYmm(st, x2), xcbYmm(st, nth(3n, ins))];
    } else {
      return [xcbReg(st, d), xcbReg(st, al_wrap((16n + x2))), xcbReg(st, al_wrap((16n + nth(3n, ins))))];
    }
  } else if (al_truthy(xcbSimdThreeP(op))) {
    if (al_truthy(v256)) {
      return [xcbYmm(st, x2), xcbYmm(st, nth(3n, ins))];
    } else {
      return [xcbReg(st, al_wrap((16n + x2))), xcbReg(st, al_wrap((16n + nth(3n, ins))))];
    }
  } else if ((op === 158n)) {
    return [xcbReg(st, d), xcbReg(st, al_wrap((16n + x2))), xcbReg(st, 16n)];
  } else {
    return [xcbReg(st, d), xcbReg(st, al_wrap((16n + x2)))];
  }
}

/**
 * Write destination state for one validated x86-64 SIMD register op, tracking ymm[255:128] upper-lane preservation:
 * legacy non-VEX SSE writes preserve yh[d], VEX.128 writes clear yh[d] to 0, and VEX.256 writes update both lanes.
 */
/** @param {bigint} op @param {readonly unknown[]} ins @param {readonly unknown[]} avs */
function xcbSimdWrite(st, op, ins, avs, r) {
  const x1 = nth(1n, ins);
  const d = al_wrap((16n + nth(1n, ins)));
  if ((op === 91n)) {
    return xcbSetFlags(st, xctS(r), null);
  } else if (((op === 80n) || (op === 260n))) {
    return xcbSet(st, x1, head(avs));
  } else if (((op === 84n) || (op === 93n) || (op === 132n))) {
    return xcbSet(st, x1, r);
  } else if ((op === 94n)) {
    return xcbSet(st, d, xctJoin(head(avs), nth(1n, avs)));
  } else if (((op === 79n) || (op === 152n))) {
    return xcbSet(st, d, head(avs));
  } else if ((op === 259n)) {
    return xcbSetYmm(st, x1, head(avs), xctConst(0n));
  } else if ((op === 164n)) {
    return xcbSetYmm(st, x1, xcbReg(st, al_wrap((16n + nth(2n, ins)))), xcbYh(st, nth(2n, ins)));
  } else if ((op === 257n)) {
    if ((nth(4n, ins) === 0n)) {
      return xcbSetYmm(st, x1, xcbReg(st, al_wrap((16n + nth(3n, ins)))), xcbYh(st, nth(2n, ins)));
    } else {
      return xcbSetYmm(st, x1, xcbReg(st, al_wrap((16n + nth(2n, ins)))), xcbReg(st, al_wrap((16n + nth(3n, ins)))));
    }
  } else if (((op === 113n) && (nth(2n, ins) === nth(3n, ins)))) {
    return xcbSetYmm(st, x1, xctConst(0n), xctConst(0n));
  } else if (al_truthy(xcbSimdVex128P(op, ins))) {
    return xcbSetYmm(st, x1, r, xctConst(0n));
  } else if (al_truthy(xcbSimdVex256P(op, ins))) {
    return xcbSetYmm(st, x1, r, r);
  } else {
    return xcbSet(st, d, r);
  }
}

/** SSE/AVX register forms: integer SIMD is data flow; floating-point arithmetic on secrets is a sink. */
/** @param {XaiCfgMap} c @param {bigint} idx */
function xcbStepSimd(c, st, ins, idx) {
  const op = nth(0n, ins);
  const serr = xcbSimdOpErr(op, ins);
  if ((!(serr === null))) {
    return [xctViol(c, (xcbWhere(c, idx) + ": " + serr)), st, 3n, null];
  } else {
    const fl = xcbSimdFloatP(op);
    const avs = xcbSimdRead(st, op, ins);
    const r = xctData(avs);
    const c1 = (
      (al_truthy(fl) && al_truthy(xctS(r)))
        ? xctViol(c, (xcbWhere(c, idx) + ": secret operand to floating-point MIR opcode " + al_str(op)))
        : c
    );
    return [c1, xcbSimdWrite(st, op, ins, avs, r), 0n, null];
  }
}

/** Floating-point SIMD opcodes (variable latency on subnormals/division). */
/** @param {bigint} op @returns {boolean} */
function xcbSimdFloatP(op) {
  return xavListAnyP(
    ((x) => {
      return al_bool((x === op));
    }),
    [
      86n,
      87n,
      88n,
      89n,
      90n,
      91n,
      92n,
      93n,
      99n,
      100n,
      108n,
      109n,
      110n,
      116n,
      117n,
      118n,
      119n,
      123n,
      124n,
      125n,
      161n,
      162n,
      167n,
      169n,
      170n,
      175n,
      176n,
      194n,
      198n,
      200n,
      201n,
      202n,
      203n,
      208n,
      209n,
      212n,
      213n,
      214n,
      215n,
      216n,
      223n,
      225n,
      226n,
      184n,
      185n,
      262n
    ]
  );
}

/** Fused multiply-add forms, which also read their destination. */
/** @param {bigint} op @returns {boolean} */
function xcbFmaP(op) {
  return xavListAnyP(
    ((x) => {
      return al_bool((x === op));
    }),
    [110n, 125n, 161n, 162n, 175n, 176n, 215n, 216n]
  );
}

/** Three-operand AVX forms (dst, src1, src2). */
/** @param {bigint} op @returns {boolean} */
function xcbSimdThreeP(op) {
  return xavListAnyP(
    ((x) => {
      return al_bool((x === op));
    }),
    [
      108n,
      109n,
      110n,
      113n,
      123n,
      124n,
      125n,
      129n,
      130n,
      131n,
      161n,
      162n,
      172n,
      174n,
      175n,
      176n,
      212n,
      213n,
      249n,
      250n,
      251n,
      252n,
      257n,
      264n
    ]
  );
}

/** Modeled SIMD register opcodes. */
/** @param {bigint} op @returns {boolean} */
function xcbSimdOpP(op) {
  return al_or(
    xcbSimdFloatP(op),
    () => al_or(
      xcbSimdThreeP(op),
      () => xavListAnyP(
        ((x) => {
          return al_bool((x === op));
        }),
        [
          79n,
          80n,
          82n,
          83n,
          84n,
          85n,
          94n,
          101n,
          102n,
          112n,
          132n,
          133n,
          152n,
          153n,
          154n,
          155n,
          156n,
          157n,
          158n,
          159n,
          160n,
          164n,
          165n,
          166n,
          168n,
          173n,
          179n,
          181n,
          192n,
          193n,
          195n,
          199n,
          204n,
          205n,
          206n,
          217n,
          218n,
          219n,
          220n,
          221n,
          222n,
          224n,
          239n,
          240n,
          241n,
          242n,
          253n,
          254n,
          255n,
          256n,
          258n,
          259n,
          260n,
          265n
        ]
      )
    )
  );
}

/** Argument registers of the runtime helper ABI (rdi, rsi, rdx, rcx, r8, r9). */
/** @returns {readonly unknown[]} */
function xcbArgAvs(st) {
  return [xcbReg(st, 7n), xcbReg(st, 6n), xcbReg(st, 2n), xcbReg(st, 1n), xcbReg(st, 8n), xcbReg(st, 9n)];
}

/** Set every register whose bit is in mask (offset by base: 0 GPR, 16 XMM/YMM) to fail-closed top. */
/** @param {bigint} mask @param {bigint} base @param {bigint} r */
function xcbClobber(st, mask, base, r) {
  if ((r >= 16n)) {
    return st;
  } else if ((((mask >> (r & 63n)) & 1n) === 1n)) {
    const st1 = xcbSet(st, al_wrap((base + r)), xctTop());
    return xcbClobber(((base === 16n) ? xcbSetYh(st1, r, xctTop()) : st1), mask, base, al_wrap((r + 1n)));
  } else {
    return xcbClobber(st, mask, base, al_wrap((r + 1n)));
  }
}

/** Check that every `gs:` TLS word read by `rt_x64_wr_slow` (gs:[65488/65496/320/40/56]) is public. */
// local
/** @param {XaiCfgMap} c @param {readonly unknown[]} offs @param {string} where @param {boolean} sec */
function xcbWrSlowTcCheck(c, st, offs, where, sec) {
  if ((offs === null)) {
    return [c, sec];
  } else {
    const [c1, v] = xcbTcLoadW(c, st, head(offs), 8n, null, where);
    const s = al_bool((!(xctS(v) === null)));
    const c2 = (
      al_truthy(s)
        ? xctViol(
          c1,
          (where + ": secret thread-context word gs:[" + al_str(head(offs)) + "] read by rt_x64_wr_slow")
        )
        : c1
    );
    return xcbWrSlowTcCheck(c2, st, tail(offs), where, (al_truthy(sec) ? sec : s));
  }
}

/**
 * True when dereferencing `[r10+0]` (and when bit 2 of the header is set, `[r10-8]` refcount and `[r10+([r10]>>8)]`
 * freeze-memo word) on region `id` at object offset 0 may observe secret data or a forged header. Only three cases
 * pass: (1) a field-tracked region whose `fld[0]` is public with bit 2 provably 0 (so `-8` and `+(hdr>>8)` are
 * never reached), (2) an unmodified runtime metadata container (`str`/`i64vec`/`sbuf` with clean `dhdr` and public
 * metadata: nursery objects keep header bit 2 clear and exit before `[r10-8]`, while LOS/xf-leaf slabs store public
 * runtime-owned metadata at `-8` and `+(hdr>>8)`), or (3) immutable `.rodata` `"const"`. All other regions (including
 * `"unk"`, `"tcb"`, dirty-header containers, and unverified `"obj"`/`"hp@..."`) fail closed.
 */
// local
/** @param {XaiCfgMap} c @param {string} id @returns {boolean} */
function xcbWrSlowIdSec(c, id) {
  const fv = xctFldLoad(c, [id], 0n, 8n);
  if ((!(fv === null))) {
    return al_bool((!((!al_truthy(xctS(fv))) && (!((xctKz(fv) & 4n) === 0n)))));
  } else if (al_equal(id, "const")) {
    return null;
  } else {
    const r = xctRgGet(c, id);
    const dm = (c.get("dhdr") ?? null);
    if ((al_truthy(xctMetaKindP(al_at(r, 3n))) &&
      (!(al_truthy((c.get("unkwr") ?? null)))) &&
      (!(al_truthy((c.get("unkdhdr") ?? null)))) &&
      (!((!(dm === null)) && dm.has(id))))) {
      return al_bool((!(al_at(r, 0n) === null)));
    } else {
      return true;
    }
  }
}

/**
 * Model the shared x86-64 out-of-line slow half `rt_x64_wr_slow(r10=obj) -> r10=0|1` of `rt_w1d_vec_writable`:
 * requires public attributed `r10` at object offset 0, public TLS words gs:[65488/65496/320/40/56], and a verified
 * public header (failing closed on unattributed `r10`, payload offsets, dirty headers, or unproven bit-2 slab reads at
 * `[r10-8]` and `[r10+([r10]>>8)]`), writing `r10` to public `{0, 1}` and clobbering only `r11` and `RFLAGS`.
 * Relies on the runtime header bit-2 gate (unmodified nursery headers keep bit 2 clear and never reach `[r10-8]`) and
 * on the Level B heap-metadata-integrity boundary: object headers, slab refcounts, and freeze-memo words are written
 * only by the runtime, and bounds-checked stores cannot reach them (the same assumption as Level A / AArch64 `meta0`).
 */
// local
/** @param {XaiCfgMap} c @param {bigint} idx */
function xcbRtWrSlow(c, st, idx) {
  const where = xcbWhere(c, idx);
  const obj = xcbReg(st, 10n);
  const c1 = xctNeedPub(c, obj, "object pointer in r10 passed to rt_x64_wr_slow", where);
  const c2 = (
    (xctSo(obj) === null)
      ? c1
      : xctViol(c1, (where + ": stack address in r10 passed to rt_x64_wr_slow (fail closed)"))
  );
  const [c3, tcSec] = xcbWrSlowTcCheck(c2, st, [65488n, 65496n, 320n, 40n, 56n], where, null);
  const hdrSec = (
    (!(al_equal(xctPo(obj), 0n)))
      ? true
      : xavListAnyP(
        ((id) => {
          return xcbWrSlowIdSec(c3, id);
        }),
        xctBaseIds(obj)
      )
  );
  const c4 = (
    al_truthy(hdrSec)
      ? xctViol(
        c3,
        (where + ": secret or unverified object header/slab read in r10 passed to rt_x64_wr_slow")
      )
      : c3
  );
  const sec = ((!(xctS(obj) === null)) ? true : (al_truthy(tcSec) ? tcSec : hdrSec));
  const r10Out = xctMk(sec, 65534n, 0n, true, true, null, null);
  const r11Out = xctMk(sec, 0n, 0n, null, null, xctMemRs(obj), null);
  const st1 = xcbSet(xcbSet(st, 10n, r10Out), 11n, r11Out);
  return [c4, xcbSetFlags(st1, sec, null)];
}

/**
 * Apply an audited runtime helper call: (values c st-after-or-nil). Unaudited helpers always fail closed at
 * Level B (no blind whitelist), whatever the apparent register taint.
 */
/** @param {XaiCfgMap} c @param {string} name @param {bigint} idx */
function xcbRtCall(c, st, name, idx) {
  if (al_equal(name, "rt_x64_wr_slow")) {
    return xcbRtWrSlow(c, st, idx);
  } else {
    const where = xcbWhere(c, idx);
    const c0 = xcbRtSelfCheck(c, st, name, idx);
    const baseArgs = xcbArgAvs(st);
    const site = ((c.get("fn") ?? null) + "@" + al_str(idx));
    const [c1, args] = (() => {
  const nex = xcbRtExtraArgN(name, "x64");
  if ((nex > 0n)) {
    return xcbRtLoadExtra(c0, st, 0n, nex, where, baseArgs);
  } else {
    return [c0, baseArgs];
  }
})();
    const [c2, r, handled] = xctRtApply(c1, name, args, site, where);
    if ((!al_truthy(handled))) {
      return [xctViol(c2, (where + ": call to unaudited runtime helper " + name + " (fail closed)")), null];
    } else if ((r === null)) {
      return [c2, null];
    } else {
      const [gset0, gclr, xset, xclr] = xavCallClobberMasks(name, (c.get("rt") ?? null), new Map());
      const kind = xctRtKind(name);
      const gset = ((al_equal(kind, "unbox") || al_equal(kind, "box")) ? (gset0 | 4038n) : gset0);
      const st2 = xcbClobber(xcbClobber(xcbDropTcWords(st), gset, 0n, 0n), xset, 16n, 0n);
      const [c3, st3] = xcbRtUnkWrite(c2, st2, name, args, where);
      const [c4, st4, r4] = xcbRtConsume(c3, st3, name, args, r, site, where);
      return [c4, xcbDropSv(xcbKillBelowSp(xcbSetFlags(xcbSet(st4, 0n, r4), true, null), xcbSp(st4)))];
    }
  }
}

/**
 * x86-64 runtime helpers read the TCB address back from the self-pointer word gs:[0] for every indexed thread-context
 * access (GC root scans included), so a helper called after a store that may have overwritten that word ("tcself"
 * gone, xcb-tc-self-av) fails closed: it would read and write thread state at an address the model never sees.
 */
/** @param {XaiCfgMap} c @param {string} name @param {bigint} idx @returns {XaiCfgMap} */
function xcbRtSelfCheck(c, st, name, idx) {
  const sv = ((al_at(st, 0n)).get("tcself") ?? null);
  if (((!(sv === null)) && (!al_truthy(xctTopLikeP(sv))))) {
    return c;
  } else {
    return xctViol(
      c,
      (xcbWhere(c, idx) + ": runtime helper " + name + " called after a store that may have overwritten the TCB self-pointer gs:[0] (fail closed)")
    );
  }
}

/**
 * Value a runtime helper writes through its first argument (an element set, a strbuf push, an in-place vector
 * transform or the in-place `strbuf-to-str` retag), or nil when it writes nothing through it.
 */
/** @param {string} name @param {readonly unknown[]} args */
function xcbRtWriteAv(name, args) {
  const kind = xctRtKind(name);
  if (al_equal(kind, "vset")) {
    return xctArg(args, 2n);
  } else if (al_equal(kind, "sbpush")) {
    return xctArg(args, 1n);
  } else if ((al_truthy(xavStrStartsWithP(name, "rt_fbip_")) &&
    (al_equal(kind, "vntt") ||
      al_equal(kind, "vpqmul") ||
      al_equal(kind, "vecc") ||
      al_equal(kind, "sbstr") ||
      al_equal(kind, "sbpush-str") ||
      al_equal(kind, "sbpush-slice") ||
      al_equal(kind, "argon2-fill") ||
      al_equal(kind, "sslot-seal-into") ||
      al_equal(kind, "sslot-open-into") ||
      al_equal(kind, "sslot-quic-seal") ||
      al_equal(kind, "sslot-quic-open")))) {
    return xctSec();
  } else {
    return null;
  }
}

/**
 * A runtime helper that writes through its first argument (xcb-rt-write-av) writes through a TCB pointer or an
 * unattributed pointer when that argument may be one: (values c st). A TCB pointer makes it a TCB store at an unknown
 * offset (the sink check), and since the helper picks that offset (an index past the block reaches a stack slot or
 * any object) also an unattributed store: every region's field slots are dropped and its bits joined (the "unk"
 * region write) and every stack slot and TCB word ("tcself" included) widened (xcb-unk-store). An unattributed
 * pointer may alias any stack slot or TCB word as a store through it would (xcb-unk-store).
 */
/** @param {XaiCfgMap} c @param {string} name @param {readonly unknown[]} args @param {string} where */
function xcbRtUnkWrite(c, st, name, args, where) {
  const v = xcbRtWriteAv(name, args);
  const a0 = xctArg(args, 0n);
  if ((v === null)) {
    return [c, st];
  } else if (al_truthy(xcaTcP(a0))) {
    const c1 = xcbTcStoreCheck(c, null, 8n, v, where);
    return xcbUnkStore(xctRgWriteLoop(c1, ["unk"], null, xctStoreTaint(c1, v), null), st, v);
  } else if (al_truthy(xavListAnyP(
    ((id) => {
      return al_equal(id, "unk");
    }),
    xctBaseIds(a0)
  ))) {
    return xcbUnkStore(c, st, v);
  } else {
    return [c, st];
  }
}

/**
 * After `rt_fbip_strbuf_to_str` consumed its builder's block in place (xct-rt-sbstr): (values c st r). The block is
 * now the result string plus a tail the allocator may hand out again (and a collection may move or reuse it), so every
 * pointer into the builder's regions this frame still holds is retired (xcb-dangle), and so is every one a field slot
 * holds (xcb-dangle-fld: an object any frame reaches), the regions join "sbfree" so each caller retires its own frame's
 * pointers too (xcb-user-call), and the result is the fresh string region alone. A builder that may be unattributed
 * fails closed. Every other helper returns st and r unchanged.
 */
/** @param {XaiCfgMap} c @param {string} name @param {readonly unknown[]} args @param {string} site @param {string} where */
function xcbRtConsume(c, st, name, args, r, site, where) {
  if ((!(al_equal(name, "rt_fbip_strbuf_to_str")))) {
    return [c, st, r];
  } else {
    const all = xctBaseIds(xctArg(args, 0n));
    const ids = xavListFold(
      ((acc, id) => {
        if ((al_equal(id, "unk") || al_equal(id, "tcb"))) {
          return acc;
        } else {
          return cons(id, acc);
        }
      }),
      null,
      all
    );
    const rs = xavListFold(
      ((acc, id) => {
        if (al_truthy(xavListAnyP(
          ((d) => {
            return al_equal(d, id);
          }),
          ids
        ))) {
          return acc;
        } else {
          return mapPut(acc, id, true);
        }
      }),
      mapPut(new Map(), site, true),
      mapKeys(xctRs(r))
    );
    return [xcbDangleFld((
      al_truthy(xavListAnyP(
        ((id) => {
          return al_equal(id, "unk");
        }),
        all
      ))
        ? xctViol(c, (where + ": " + name + " consumes a builder of unattributed region (fail closed)"))
        : c
    ), ids), xcbSbfreeAdd(xcbDangle(st, ids), ids), xctWithRs(r, rs, null)];
  }
}

/**
 * Retire every pointer into regions ids that st holds (registers, path-tracked TCB words and frame slots): it gains
 * the unattributed region, so a load through it reads secret and a store through it may reach anything.
 */
/** @param {XaiStrList} ids */
function xcbDangle(st, ids) {
  if ((ids === null)) {
    return st;
  } else {
    return [xcbDangleMap(al_at(st, 0n), ids), al_at(st, 1n), xcbDangleMap(al_at(st, 2n), ids), al_at(st, 3n)];
  }
}

/**
 * Retire every pointer into regions ids that a live field slot holds (xcb-dangle-map over each tracked object of
 * c["fld"]: rt_alloc, inline bump and entry struct objects), bumping "sver" when a slot changes so the rounds rerun
 * every load that read it. The slots are flow-insensitive, so loads before the consumption see the retired value too.
 */
/** @param {XaiCfgMap} c @param {XaiStrList} ids @returns {XaiCfgMap} */
function xcbDangleFld(c, ids) {
  if ((ids === null)) {
    return c;
  } else {
    return xavListFold(
      ((acc, id) => {
        if ((!(al_truthy(xctFldLiveP(acc, id))))) {
          return acc;
        } else {
          const m = ((acc.get("fld") ?? null).get(id) ?? null);
          const m2 = xcbDangleMap(m, ids);
          if (al_equal(xcbSerMap(m), xcbSerMap(m2))) {
            return acc;
          } else {
            return mapPut(mapPut(acc, "fld", mapPut((acc.get("fld") ?? null), id, m2)), "sver", al_wrap((al_map_get_or(acc, "sver", 0n) + 1n)));
          }
        }
      }),
      c,
      mapKeys((c.get("fld") ?? null))
    );
  }
}

/** xcb-dangle over one register or slot map ("sbfree" itself is kept); "unk" among ids matches every pointer. */
/** @param {XctAmap} m @param {XaiStrList} ids @returns {XctAmap} */
function xcbDangleMap(m, ids) {
  return xavListFold(
    ((acc, k) => {
      const v = (m.get(k) ?? null);
      if (((!(al_equal(k, "sbfree"))) &&
        (!(xctRs(v) === null)) &&
        al_truthy(xavListAnyP(
          ((id) => {
            return (al_equal(id, "unk") || al_bool(xctRs(v).has(id)));
          }),
          ids
        )))) {
        return mapPut(acc, k, xctWithRs(v, xctRsAddUnk(xctRs(v)), xctSo(v)));
      } else {
        return acc;
      }
    }),
    m,
    mapKeys(m)
  );
}

/**
 * Empty "sbfree" set (regions whose blocks this activation consumed): the dummy region "-" keeps it a pointer-like
 * region set, so a join is the union.
 */
function xcbSbfree0() {
  return xctMk(null, 0n, 0n, null, null, mapPut(new Map(), "-", true), null);
}

/** The regions of st's "sbfree" set, "-" excluded. */
/** @returns {XaiStrList} */
function xcbSbfreeIds(st) {
  const v = ((al_at(st, 0n)).get("sbfree") ?? null);
  if ((v === null)) {
    return null;
  } else {
    return xavListFold(
      ((acc, id) => {
        if (al_equal(id, "-")) {
          return acc;
        } else {
          return cons(id, acc);
        }
      }),
      null,
      mapKeys(xctRs(v))
    );
  }
}

/** Add regions ids to st's "sbfree" set. */
/** @param {XaiStrList} ids */
function xcbSbfreeAdd(st, ids) {
  if ((ids === null)) {
    return st;
  } else {
    const v = al_map_get_or(al_at(st, 0n), "sbfree", xcbSbfree0());
    return [
      mapPut(al_at(st, 0n), "sbfree", xctWithRs(
        v,
        xavListFold(
          ((acc, id) => {
            return mapPut(acc, id, true);
          }),
          xctRs(v),
          ids
        ),
        null
      )),
      al_at(st, 1n),
      al_at(st, 2n),
      al_at(st, 3n)
    ];
  }
}

/** Safe 61-bit fixnum sum a + b, returning nil if either operand is not a fixnum or the sum overflows/underflows. */
/** @returns {(bigint | null)} */
function xcbFxAdd(a, b) {
  if (((!al_truthy(fixnump(a))) || (!al_truthy(fixnump(b))))) {
    return null;
  } else if ((b >= 0n)) {
    if ((a <= al_wrap((1152921504606846975n - b)))) {
      return al_wrap((a + b));
    } else {
      return null;
    }
  } else {
    if ((a >= al_wrap((-1152921504606846976n - b)))) {
      return al_wrap((a + b));
    } else {
      return null;
    }
  }
}

/** Safe 61-bit fixnum difference a - b, returning nil if either operand is not a fixnum or the result overflows/underflows. */
/** @returns {(bigint | null)} */
function xcbFxSub(a, b) {
  if (((!al_truthy(fixnump(a))) || (!al_truthy(fixnump(b))))) {
    return null;
  } else if ((b >= 0n)) {
    if ((a >= al_wrap((-1152921504606846976n + b)))) {
      return al_wrap((a - b));
    } else {
      return null;
    }
  } else {
    if ((a <= al_wrap((1152921504606846975n + b)))) {
      return al_wrap((a - b));
    } else {
      return null;
    }
  }
}

/**
 * Rebase stack-offset pointers in a register map by delta (-entry-off into a callee frame, or +entry-off back to the
 * caller); pointers whose rebased offset overflows 61-bit fixnums or falls below floor become unattributed.
 */
/** @param {XctAmap} m @returns {XctAmap} */
function xcbRebase(m, delta, floor) {
  return xavListFold(
    ((acc, k) => {
      const v = (m.get(k) ?? null);
      const so = xctSo(v);
      if ((so === null)) {
        return mapPut(acc, k, v);
      } else {
        const nso = xcbFxAdd(so, delta);
        if (((nso === null) || ((!(floor === null)) && (nso < floor)))) {
          return mapPut(acc, k, xctWithRs(v, xctRsAddUnk(xctRs(v)), null));
        } else {
          return mapPut(acc, k, xctWithRs(v, xctRs(v), nso));
        }
      }
    }),
    new Map(),
    mapKeys(m)
  );
}

/**
 * Call a module MIR function (direct call or tail jump) from state st with the callee entry stack pointer at caller
 * offset entry-off: (values c caller-state-after-or-nil). The stack pointer register key is the context's "spreg"
 * (rsp = 4 on x86-64, sp = 31 on AArch64); x86-64 also propagates relative entry rsp mod 16 into the callee key.
 * The callee starts with an empty "sbfree" set; the builders it consumed (xcb-rt-consume) retire the pointers to
 * them in this frame's slots (its registers come back retired) and join this activation's set.
 */
/** @param {XaiCfgMap} c @param {string} lbl @param {bigint} entryOff @param {boolean} tailP @param {bigint} idx */
function xcbUserCall(c, st, lbl, entryOff, tailP, idx) {
  const negOff = xcbFxSub(0n, entryOff);
  if ((negOff === null)) {
    return [xctViol(c, (xcbWhere(c, idx) + ": call stack offset overflow (fail closed)")), null];
  } else {
    const spk = al_map_get_or(c, "spreg", 4n);
    const sp = xctSo(xcbReg(st, spk));
    const stLive = xcbKillBelowSp(st, sp);
    const cregs = xcbRebase(al_at(st, 0n), negOff, null);
    const cst = [
      mapPut(mapPut(cregs, spk, xctMk(null, 0n, 0n, null, null, null, 0n)), "sbfree", xcbSbfree0()),
      [true, null, null],
      new Map(),
      new Map()
    ];
    const cmod = (
      al_equal((c.get("arch") ?? null), "a64")
        ? null
        : (() => {
          const m = (c.get("spmod") ?? null);
          if ((m === null)) {
            return null;
          } else {
            return (al_wrap((m + (entryOff & 15n))) & 15n);
          }
        })()
    );
    const [c2, ex] = xcbCallFn(c, lbl, cst, cmod);
    if ((ex === null)) {
      return [c2, null];
    } else {
      const back = xcbRebase(al_at(ex, 0n), entryOff, (al_truthy(tailP) ? null : sp));
      const regs = mapPut((al_truthy(tailP) ? back : mapPut(back, spk, xcbReg(st, spk))), "sbfree", al_map_get_or(al_at(st, 0n), "sbfree", xcbSbfree0()));
      const fr = xcbSbfreeIds(ex);
      return [c2, xcbAfterCall(c2, xcbSbfreeAdd([regs, [true, null, null], xcbDangleMap(al_at(stLive, 2n), fr), new Map()], fr))];
    }
  }
}

/**
 * Caller slots after a module call: once any store went through an unattributed pointer ("unkwr"), a callee may have
 * overwritten any caller slot, so each is joined with what xcb-unk-store joins into the storing frame: no known bits,
 * secret taint once such a store was secret ("unkst"), the unattributed region once one stored a pointer ("unkptr").
 */
/** @param {XaiCfgMap} c */
function xcbAfterCall(c, st) {
  if ((al_truthy((c.get("unkwr") ?? null)) || al_truthy((c.get("unkst") ?? null)))) {
    return xcbTaintSlots(st, xcbCurSp(c, st), xctMk(
      (c.get("unkst") ?? null),
      0n,
      0n,
      null,
      null,
      (al_truthy((c.get("unkptr") ?? null)) ? xctUnkRs() : null),
      null
    ));
  } else {
    return st;
  }
}

/** Record a function exit state (ret or tail transfer). */
/** @param {XaiCfgMap} c @returns {XaiCfgMap} */
function xcbAddExit(c, st) {
  if ((st === null)) {
    return c;
  } else {
    const old = (c.get("exit") ?? null);
    const nv = xcbJoin(old, st, al_map_get_or(c, "spreg", 4n));
    if (((!(old === null)) && al_equal(xcbSer(old), xcbSer(nv)))) {
      return c;
    } else {
      return mapPut(mapPut(c, "exit", nv), "chg", true);
    }
  }
}

/** True when a branch stays inside the current function, not when it targets a module function entry. */
/** @param {XaiCfgMap} c @returns {boolean} */
function xcbLocalTgtP(c, tgt) {
  return (
    al_bool((c.get("lmap") ?? null).has(tgt)) &&
    al_bool((!(stringp(tgt) && (c.get("mfns") ?? null).has(tgt))))
  );
}

/** A runtime target must be external, not shadowed by a function entry or textual label in the dump. */
/** @param {XaiCfgMap} c @param {string} tgt @returns {boolean} */
function xcbRtTargetP(c, tgt) {
  return (
    al_truthy(xavStrStartsWithP(tgt, "rt_"))
      ? (
        al_bool((!((c.get("mfns") ?? null).has(tgt)))) &&
        (
          al_bool((!((c.get("lmap") ?? null).has(tgt)))) &&
          al_bool((!((c.get("mlbls") ?? null).has(tgt))))
        )
      )
      : null
  );
}

/** The relaxed frame rule is exclusive to external traps audited as non-returning. */
/** @param {XaiCfgMap} c @param {string} tgt @returns {boolean} */
function xcbRtAbortTgtP(c, tgt) {
  return (al_truthy(xcbRtTargetP(c, tgt)) ? al_equal(xctRtKind(tgt), "abort") : null);
}

/** Direct call (9): module function, audited runtime helper, or fail closed. */
/** @param {XaiCfgMap} c @param {bigint} idx */
function xcbStepCall(c, st, ins, idx) {
  const al = xavListLen(ins);
  const tgt = nth(1n, ins);
  const sp = xcbSp(st);
  const eoff = ((sp === null) ? null : xcbFxSub(sp, 8n));
  if ((!((al === 2n) && stringp(tgt)))) {
    return [xctViol(c, (xcbWhere(c, idx) + ": invalid call target operand (fail closed)")), st, 3n, null];
  } else if ((sp === null)) {
    return [xctViol(c, (xcbWhere(c, idx) + ": call with untracked stack pointer")), st, 3n, null];
  } else if ((sp > 0n)) {
    return [xctViol(c, (xcbWhere(c, idx) + ": call with stack pointer above entry frame (fail closed)")), st, 3n, null];
  } else if ((eoff === null)) {
    return [xctViol(c, (xcbWhere(c, idx) + ": call stack offset underflow (fail closed)")), st, 3n, null];
  } else if ((stringp(tgt) && (c.get("mfns") ?? null).has(tgt))) {
    const [c2, st2] = xcbUserCall(c, st, tgt, eoff, null, idx);
    if ((st2 === null)) {
      return [c2, st, 3n, null];
    } else {
      return [c2, st2, 0n, null];
    }
  } else if ((stringp(tgt) && al_truthy(xcbRtTargetP(c, tgt)))) {
    const [c2, st2] = xcbRtCall(c, st, tgt, idx);
    if ((st2 === null)) {
      return [c2, st, 3n, null];
    } else {
      return [c2, st2, 0n, null];
    }
  } else if ((stringp(tgt) &&
    al_truthy((c.get("rt-mode") ?? null)) &&
    (al_equal(tgt, "getenv") || al_equal(tgt, "getauxval")))) {
    const [c2, st2] = xcbRtExtCall(c, st, tgt, idx, null);
    if ((st2 === null)) {
      return [c2, st, 3n, null];
    } else {
      return [c2, st2, 0n, null];
    }
  } else {
    return [xctViol(c, (xcbWhere(c, idx) + ": call to unknown target " + al_str(tgt) + " (fail closed)")), st, 3n, null];
  }
}

/**
 * Tail transfer to an external label (jmp/jcc to "xfn_N" or "rt_x"): the callee's exit is this function's exit.
 * Returning transfers require a public balanced stack pointer (sp == 0, matching ret); noreturn abort traps permit
 * an active private frame (sp <= 0) while still rejecting an untracked, secret, or above-entry stack pointer.
 */
/** @param {XaiCfgMap} c @param {string} tgt @param {bigint} idx */
function xcbTail(c, st, tgt, idx) {
  const spv = xcbReg(st, 4n);
  const sp = xctSo(spv);
  const mfnP = al_bool((c.get("mfns") ?? null).has(tgt));
  const abortP = xcbRtAbortTgtP(c, tgt);
  if (al_equal(tgt, "rt_x64_wr_slow")) {
    return xctViol(
      c,
      (xcbWhere(c, idx) + ": forbidden tail jump to call-only runtime leaf rt_x64_wr_slow (fail closed)")
    );
  } else if (((sp === null) || al_truthy(xctS(spv)))) {
    return xctViol(
      c,
      (xcbWhere(c, idx) + ": tail transfer with untracked or secret stack pointer (fail closed)")
    );
  } else if ((sp > 0n)) {
    return xctViol(
      c,
      (xcbWhere(c, idx) + ": tail transfer with stack pointer above entry frame (fail closed)")
    );
  } else if (((!al_truthy(abortP)) && (!(sp === 0n)))) {
    return xctViol(c, (xcbWhere(c, idx) + ": tail transfer with unbalanced stack pointer (fail closed)"));
  } else if (al_truthy(mfnP)) {
    const [c2, ex] = xcbUserCall(c, st, tgt, sp, true, idx);
    return xcbAddExit(c2, ex);
  } else if (al_truthy(xcbRtTargetP(c, tgt))) {
    const [c2, st2] = xcbRtCall(c, st, tgt, idx);
    return xcbAddExit(c2, st2);
  } else {
    return xctViol(c, (xcbWhere(c, idx) + ": jump to unknown target " + al_str(tgt) + " (fail closed)"));
  }
}

/**
 * True when the instructions from i form a declassified result-selection tail: constant/stack moves, frame
 * teardown and a ret (following local jumps), with no data-dependent memory access or call (depth-bounded).
 */
/** @param {XaiCfgMap} c @param {bigint} i @param {bigint} n @returns {boolean} */
function xcbPureTailP(c, i, n) {
  const iv = (c.get("iv") ?? null);
  const ins = ((i < al_len(iv)) ? al_at(iv, i) : null);
  const op = ((ins === null) ? -1n : nth(0n, ins));
  if (((ins === null) || (n > 32n) || (xavListLen(ins) < 1n))) {
    return null;
  } else if ((op === 21n)) {
    return true;
  } else if (((op === 0n) || (op === 4n) || (op === 1n) || (op === 16n) || (op === 150n) || (op === 19n))) {
    return xcbPureTailP(c, al_wrap((i + 1n)), al_wrap((n + 1n)));
  } else if (((op === 2n) &&
    (xavListLen(ins) === 4n) &&
    (al_equal(nth(2n, ins), 5n) || al_equal(nth(2n, ins), 4n)))) {
    return xcbPureTailP(c, al_wrap((i + 1n)), al_wrap((n + 1n)));
  } else if ((((op === 7n) || (op === 8n)) &&
    (xavListLen(ins) === 2n) &&
    al_truthy(xcbLocalTgtP(c, nth(1n, ins))))) {
    return xcbPureTailP(c, ((c.get("lmap") ?? null).get(nth(1n, ins)) ?? null), al_wrap((n + 1n)));
  } else {
    return null;
  }
}

/**
 * Conditional jump: decided conditions prune an edge; an undecided secret condition is a sink unless the function
 * result is declassified and both successors are pure result-selection tails. Enforces canonical condition codes.
 */
/** @param {XaiCfgMap} c @param {bigint} idx */
function xcbStepJcc(c, st, ins, idx) {
  if ((!((xavListLen(ins) === 3n) &&
    al_truthy(xcbCcOkP(nth(1n, ins))) &&
    al_truthy(xavLblOperandOkP(nth(2n, ins)))))) {
    return [xctViol(c, (xcbWhere(c, idx) + ": invalid x86-64 jcc condition code or operand (fail closed)")), st, 3n, null];
  } else {
    const fl = xcbFlags(st);
    const dec = xcbDecide(nth(1n, ins), al_at(fl, 1n));
    const tgt = nth(2n, ins);
    const local = xcbLocalTgtP(c, tgt);
    const sel = (
      al_truthy(local)
        ? (
          al_truthy(xctDeclassP(c, (c.get("fnname") ?? null)))
            ? (
              al_truthy(xcbPureTailP(c, ((c.get("lmap") ?? null).get(tgt) ?? null), 0n))
                ? xcbPureTailP(c, al_wrap((idx + 1n)), 0n)
                : null
            )
            : null
        )
        : null
    );
    const cc = xcbCc(nth(1n, ins));
    const pubO = (
      pairp(al_at(fl, 1n)) &&
      (al_equal(head(al_at(fl, 1n)), "pub-o") && (al_equal(cc, "o") || al_equal(cc, "no")))
    );
    const c1 = (
      ((dec < 0n) && al_truthy(al_at(fl, 0n)) && (!al_truthy(pubO)) && (!al_truthy(sel)))
        ? xctViol(
          c,
          (xcbWhere(c, idx) + ": jcc " + al_str(nth(1n, ins)) + " on secret RFLAGS (secret branch)")
        )
        : c
    );
    return xcbJccOut(c, c1, xcbEdgeStates(st, xcbSp(st), cc, fl), ins, idx, dec, tgt, local);
  }
}

/**
 * Tighten exclusive unsigned upper bound (slot 12) on registers/slots holding the compared VN when an unsigned
 * compare edge proves `0 <=u x < u`, or a signed compare edge proves `x <s u` on an already non-negative `x`.
 */
/** @param {string} cc @param {boolean} takenP */
function xcbUubRefine(st, sp, fl, cc, takenP) {
  const x = al_at(fl, 2n);
  const k = xcbFlagsK(fl);
  const unsU = ((al_truthy(al_at(fl, 0n)) || (!pairp(x)) || (k === null)) ? null : (((!al_truthy(takenP)) && al_equal(cc, "ae")) ? k : (((!al_truthy(takenP)) && al_equal(cc, "a")) ? al_wrap((k + 1n)) : ((al_truthy(takenP) && al_equal(cc, "b")) ? k : ((al_truthy(takenP) && al_equal(cc, "be")) ? al_wrap((k + 1n)) : null)))));
  const sgnU = (((!(unsU === null)) || al_truthy(al_at(fl, 0n)) || (!pairp(x)) || (k === null)) ? null : (((!al_truthy(takenP)) && al_equal(cc, "ge")) ? k : (((!al_truthy(takenP)) && al_equal(cc, "g")) ? al_wrap((k + 1n)) : ((al_truthy(takenP) && al_equal(cc, "l")) ? k : ((al_truthy(takenP) && al_equal(cc, "le")) ? al_wrap((k + 1n)) : null)))));
  const u = ((!(unsU === null)) ? unsU : sgnU);
  const needNn = al_bool((unsU === null));
  if (((u === null) || (u <= 0n))) {
    return st;
  } else {
    return xcbVnMap(st, sp, head(x), ((v) => {
      if (((!al_truthy(xctS(v))) &&
        al_truthy(xctScalarP(v)) &&
        ((!al_truthy(needNn)) || al_truthy(xctNn(v))))) {
        const old = xctUub(v);
        return mapPut(xctWithNn(v), 12n, ((numberp(old) && (old < u)) ? old : u));
      } else {
        return v;
      }
    }));
  }
}

/**
 * (fallthrough-state . taken-state) of a conditional branch on canonical cc: unsigned non-negativity and upper-bound
 * facts on the edge where x <u n or x <=u n holds plus signed upper bounds (`xcb-ub-refine`) where x < K or x <= K holds.
 */
/** @param {string} cc */
function xcbEdgeStates(st, sp, cc, fl) {
  const sg = (
    al_bool((!(al_truthy(al_at(fl, 0n))))) &&
    (pairp(al_at(fl, 2n)) && al_equal(tail(al_at(fl, 2n)), "sgn"))
  );
  return cons(
    xcbUubRefine(xcbUbRefine(xcbFallFacts(((al_truthy(sg) && al_equal(cc, "s")) ? xcbSgnRefine(st, sp, head(al_at(fl, 2n))) : st), sp, (al_equal(cc, "ae") || al_equal(cc, "a")), fl), sp, fl, (al_equal(cc, "ge") || al_equal(cc, "g"))), sp, fl, cc, null),
    xcbUubRefine(xcbUbRefine(xcbFallFacts(((al_truthy(sg) && al_equal(cc, "ns")) ? xcbSgnRefine(st, sp, head(al_at(fl, 2n))) : st), sp, (al_equal(cc, "b") || al_equal(cc, "be")), fl), sp, fl, (al_equal(cc, "l") || al_equal(cc, "le"))), sp, fl, cc, true)
  );
}

/**
 * Compare right-operand bound recorded in the flags: 2 for a public non-negative fixnum scalar, t for a public
 * non-negative scalar, else nil.
 */
function xcbBnd(b) {
  if ((al_truthy(xctS(b)) || (!(xctRs(b) === null)) || (!(xctSo(b) === null)))) {
    return null;
  } else if ((al_truthy(xctNn(b)) && al_truthy(xctFx(b)))) {
    return 2n;
  } else if (al_truthy(xctNn(b))) {
    return true;
  } else {
    return null;
  }
}

/**
 * Refinement of an edge on which the last public compare x <u n or x <=u n holds (holds-p): x is non-negative when
 * n is, and when n is a non-negative fixnum every scalar register or active pure-public slot holding x's VN is too.
 */
/** @param {boolean} holdsP */
function xcbFallFacts(st, sp, holdsP, fl) {
  const x = al_at(fl, 2n);
  if (((!(al_truthy(al_at(fl, 0n)))) &&
    pairp(x) &&
    (al_eq(tail(x), true) || al_equal(tail(x), 2n)) &&
    al_truthy(holdsP))) {
    const st1 = [al_at(st, 0n), al_at(st, 1n), al_at(st, 2n), mapPut(al_at(st, 3n), ("nn" + head(x)), true)];
    if (al_equal(tail(x), 2n)) {
      return xcbVnMap(st1, sp, head(x), ((v) => {
        return xctWithNn(mapPut(v, 4n, true));
      }));
    } else {
      return st1;
    }
  } else {
    return st;
  }
}

/** Control result of a conditional jump given its decision and its (fallthrough . taken) edge states. */
/** @param {XaiCfgMap} c0 @param {XaiCfgMap} c1 @param {bigint} idx @param {bigint} dec */
function xcbJccOut(c0, c1, sts, ins, idx, dec, tgt, local) {
  const c = c0;
  const st = head(sts);
  if ((dec === 0n)) {
    return [c1, st, 0n, null];
  } else if ((al_truthy(local) && (dec === 1n))) {
    return [c1, tail(sts), 2n, ((c.get("lmap") ?? null).get(tgt) ?? null)];
  } else if (al_truthy(local)) {
    return [xcbPropagate(c1, ((c.get("lmap") ?? null).get(tgt) ?? null), tail(sts)), st, 0n, null];
  } else if (stringp(tgt)) {
    const c2 = xcbTail(c1, tail(sts), tgt, idx);
    return [c2, st, ((dec === 1n) ? 3n : 0n), null];
  } else {
    return [xctViol(c1, (xcbWhere(c, idx) + ": jcc to unknown label " + al_str(tgt))), st, 3n, null];
  }
}

/** Resolve a list of jump-table target labels to local instruction indices ('bad when any target is unresolved). */
/** @param {XaiCfgMap} c @param {readonly unknown[]} tgts */
function xcbJtblResolve(c, tgts) {
  return xavListFold(
    ((acc, tg) => {
      const k = (numberp(tg) ? tg : ((stringp(tg) && (c.get("lmap") ?? null).has(tg)) ? tg : ((stringp(tg) && (al_len(tg) > 0n) && al_truthy(xavAllDigitsP(tg, 0n, al_len(tg)))) ? xcbDigits(tg, 0n, 0n) : null)));
      if ((al_eq(acc, sym("bad")) || (k === null) || (!((c.get("lmap") ?? null).has(k))))) {
        return sym("bad");
      } else {
        return cons(((c.get("lmap") ?? null).get(k) ?? null), acc);
      }
    }),
    null,
    tgts
  );
}

/**
 * Jump-table targets (local label names, numeric labels or digit strings) of the current function as instruction
 * indices ('bad when any is unresolved).
 */
/** @param {XaiCfgMap} c */
function xcbJtblIdxs(c) {
  const tgts = xavListFold(
    ((acc, jt) => {
      return xavAppendFast((pairp(jt) ? tail(jt) : null), acc);
    }),
    null,
    (c.get("jtbls") ?? null)
  );
  return xcbJtblResolve(c, tgts);
}

/** Instruction indices of the specific jump table tlbl of the current function, or nil/'bad when absent or unresolved. */
/** @param {XaiCfgMap} c @param {string} tlbl */
function xcbJtblIdxsFor(c, tlbl) {
  const tgts = xavListFold(
    ((acc, jt) => {
      if ((pairp(jt) && al_equal(head(jt), tlbl))) {
        return xavAppendFast(tail(jt), acc);
      } else {
        return acc;
      }
    }),
    null,
    (c.get("jtbls") ?? null)
  );
  if ((tgts === null)) {
    return null;
  } else {
    return xcbJtblResolve(c, tgts);
  }
}

/**
 * Unconditional and indirect control transfers (jmp, jmp-r, call-r, ret). Indirect jmp (op 60) requires the target
 * GPR (0..15) to hold a value loaded from an audited jump table of this function.
 */
/** @param {XaiCfgMap} c @param {bigint} idx */
function xcbStepJmp(c, st, ins, idx) {
  const op = nth(0n, ins);
  const al = xavListLen(ins);
  if ((op === 21n)) {
    if ((!(al === 1n))) {
      return [xctViol(c, (xcbWhere(c, idx) + ": malformed ret arity (fail closed)")), st, 3n, null];
    } else if (((!(xcbSp(st) === null)) && (xcbSp(st) === 0n))) {
      return [xcbAddExit(c, st), st, 3n, null];
    } else {
      return [xctViol(c, (xcbWhere(c, idx) + ": ret with unbalanced or untracked stack (fail closed)")), st, 3n, null];
    }
  } else if (((op === 7n) || (op === 8n))) {
    if ((!((al === 2n) && al_truthy(xavLblOperandOkP(nth(1n, ins)))))) {
      return [xctViol(c, (xcbWhere(c, idx) + ": invalid jump target operand (fail closed)")), st, 3n, null];
    } else if (al_truthy(xcbLocalTgtP(c, nth(1n, ins)))) {
      return [c, st, 2n, ((c.get("lmap") ?? null).get(nth(1n, ins)) ?? null)];
    } else if (((op === 7n) && stringp(nth(1n, ins)))) {
      return [xcbTail(c, st, nth(1n, ins), idx), st, 3n, null];
    } else {
      return [xctViol(
        c,
        (xcbWhere(c, idx) + ": jump to unknown target " + al_str(nth(1n, ins)) + " (fail closed)")
      ), st, 3n, null];
    }
  } else if ((op === 59n)) {
    if ((!((al === 2n) && al_truthy(xavRegOkP(nth(1n, ins)))))) {
      return [xctViol(c, (xcbWhere(c, idx) + ": invalid target register in indirect call (fail closed)")), st, 3n, null];
    } else {
      return [xctViol(
        c,
        (xcbWhere(c, idx) + (
          al_truthy(xctS(xcbReg(st, nth(1n, ins))))
            ? ": indirect call on secret target register"
            : ": indirect call (unaudited control transfer, fail closed)"
        ))
      ), st, 3n, null];
    }
  } else if ((op === 60n)) {
    if ((!((al === 2n) && al_truthy(xavRegOkP(nth(1n, ins)))))) {
      return [xctViol(c, (xcbWhere(c, idx) + ": invalid target register in indirect jmp (fail closed)")), st, 3n, null];
    } else if (al_truthy(xctS(xcbReg(st, nth(1n, ins))))) {
      return [xctViol(c, (xcbWhere(c, idx) + ": indirect jmp on secret target register")), st, 3n, null];
    } else {
      const tlbl = xcbJttOf(st, nth(1n, ins));
      const js = (
        ((tlbl === null) ||
          al_truthy((c.get("unkwr") ?? null)) ||
          (c.get("store") ?? null).has(("g:" + tlbl)))
          ? null
          : xcbJtblIdxsFor(c, tlbl)
      );
      if ((al_eq(js, sym("bad")) || (js === null))) {
        return [xctViol(c, (xcbWhere(c, idx) + ": indirect jmp without audited jump table (fail closed)")), st, 3n, null];
      } else {
        return [xavListFold(
          ((acc, j) => {
            return xcbPropagate(acc, j, st);
          }),
          c,
          js
        ), st, 3n, null];
      }
    }
  } else {
    return [xctViol(c, (xcbWhere(c, idx) + ": malformed jump")), st, 3n, null];
  }
}

/** rsp-relative ALU forms (sub/add rsp, imm32; and rsp, -8/-16 using tracked entry rsp mod 16, fail closed on unknown/overflow). */
/** @param {XaiCfgMap} c @param {bigint} idx */
function xcbStepRsp(c, st, ins, idx) {
  const op = nth(0n, ins);
  const sp = xcbSp(st);
  const k = nth(2n, ins);
  if ((!(xavListLen(ins) === 3n))) {
    return [xctViol(c, (xcbWhere(c, idx) + ": malformed rsp arithmetic arity (fail closed)")), st, 3n, null];
  } else if ((sp === null)) {
    return [xctViol(c, (xcbWhere(c, idx) + ": untracked stack pointer (fail closed)")), st, 3n, null];
  } else if ((!al_truthy(xavI32OkP(k)))) {
    return [xctViol(
      c,
      (xcbWhere(c, idx) + ": unmodeled rsp arithmetic: immediate out of x86-64 i32 range (fail closed)")
    ), st, 3n, null];
  } else if (((op === 12n) || (op === 11n))) {
    const nsp = ((op === 12n) ? xcbFxSub(sp, k) : xcbFxAdd(sp, k));
    if ((nsp === null)) {
      return [xctViol(c, (xcbWhere(c, idx) + ": rsp arithmetic offset overflow (fail closed)")), st, 3n, null];
    } else {
      return [c, xcbSetFlags(xcbSetSp(st, nsp), null, null), 0n, null];
    }
  } else if (((op === 31n) && ((k === -16n) || (k === -8n)))) {
    const m = (c.get("spmod") ?? null);
    if ((m === null)) {
      return [xctViol(c, (xcbWhere(c, idx) + ": rsp alignment mask with unknown entry rsp mod 16 (fail closed)")), st, 3n, null];
    } else {
      const adj = (al_wrap((m + (sp & 15n))) & al_wrap((0n - al_wrap((k + 1n)))));
      const nsp = xcbFxSub(sp, adj);
      if ((nsp === null)) {
        return [xctViol(c, (xcbWhere(c, idx) + ": rsp alignment offset underflow (fail closed)")), st, 3n, null];
      } else {
        return [c, xcbSetFlags(xcbSetSp(st, nsp), null, null), 0n, null];
      }
    }
  } else {
    return [xctViol(c, (xcbWhere(c, idx) + ": unmodeled rsp arithmetic (fail closed)")), st, 3n, null];
  }
}

/**
 * Dispatch one MIR instruction: (values c st ctl tgt) with ctl 0 fallthrough, 1 conditional edge to tgt plus
 * fallthrough, 2 jump to tgt, 3 stop. Unmodeled opcodes fail closed.
 */
/** @param {XaiCfgMap} c @param {bigint} idx */
function xcbStep(c, st, ins, idx) {
  const op = ((xavListLen(ins) >= 1n) ? head(ins) : null);
  if ((!al_truthy(fixnump(op)))) {
    return [xctViol(c, (xcbWhere(c, idx) + ": malformed or non-numeric MIR opcode")), st, 3n, null];
  } else if ((op === 0n)) {
    return [c, st, 0n, null];
  } else if ((((op === 11n) || (op === 12n) || (op === 31n)) && al_equal(nth(1n, ins), 4n))) {
    return xcbStepRsp(c, st, ins, idx);
  } else if (al_truthy(xavListAnyP(
    ((x) => {
      return al_bool((x === op));
    }),
    [11n, 12n, 23n, 24n, 25n, 26n, 27n, 31n, 32n, 33n, 37n, 266n]
  ))) {
    return xcbStepAlu(c, st, ins, idx);
  } else if (((op === 34n) || (op === 35n) || (op === 36n))) {
    return xcbStepShiftK(c, st, ins, idx);
  } else if (((op === 57n) || (op === 58n) || (op === 67n))) {
    return xcbStepShiftCl(c, st, ins, idx);
  } else if (((op === 10n) || (op === 22n) || (op === 13n) || (op === 28n) || (op === 263n))) {
    return xcbStepCmp(c, st, ins, idx);
  } else if (((op === 29n) || (op === 30n) || (op === 76n) || (op === 140n))) {
    return xcbStepFlagUse(c, st, ins, idx);
  } else if (al_truthy(xavListAnyP(
    ((x) => {
      return al_bool((x === op));
    }),
    [1n, 4n, 14n, 56n, 141n, 145n, 148n, 163n]
  ))) {
    return xcbStepMov(c, st, ins, idx);
  } else if (al_truthy(xavListAnyP(
    ((x) => {
      return al_bool((x === op));
    }),
    [52n, 61n, 62n, 63n, 64n, 65n, 66n, 238n, 69n, 77n, 78n, 189n, 137n, 138n, 207n, 139n]
  ))) {
    return xcbStepUnary(c, st, ins, idx);
  } else if (al_truthy(xavListAnyP(
    ((x) => {
      return al_bool((x === op));
    }),
    [
      2n,
      3n,
      18n,
      19n,
      20n,
      38n,
      39n,
      40n,
      41n,
      42n,
      43n,
      44n,
      187n,
      45n,
      188n,
      190n,
      196n,
      197n,
      210n,
      211n,
      245n,
      246n,
      247n,
      248n,
      81n,
      95n,
      96n,
      97n,
      98n,
      106n,
      107n,
      111n,
      114n,
      115n,
      120n,
      121n,
      122n,
      126n,
      127n,
      128n,
      134n,
      135n,
      136n,
      142n,
      143n,
      144n,
      151n,
      171n,
      261n
    ]
  ))) {
    return xcbStepMem(c, st, ins, idx);
  } else if (al_truthy(xavListAnyP(
    ((x) => {
      return al_bool((x === op));
    }),
    [15n, 16n, 17n, 70n, 71n, 150n, 180n]
  ))) {
    return xcbStepGlobal(c, st, ins, idx);
  } else if (((op === 5n) || (op === 6n))) {
    return xcbStepJcc(c, st, ins, idx);
  } else if ((op === 9n)) {
    return xcbStepCall(c, st, ins, idx);
  } else if (al_truthy(xavListAnyP(
    ((x) => {
      return al_bool((x === op));
    }),
    [7n, 8n, 21n, 59n, 60n]
  ))) {
    return xcbStepJmp(c, st, ins, idx);
  } else if ((op === 105n)) {
    if ((xavListLen(ins) === 1n)) {
      return [c, xcbVzeroupper(st, 0n), 0n, null];
    } else {
      return [xctViol(c, (xcbWhere(c, idx) + ": malformed vzeroupper arity (fail closed)")), st, 3n, null];
    }
  } else if (((op === 75n) || (op === 51n))) {
    if ((xavListLen(ins) === 1n)) {
      return [c, st, 0n, null];
    } else {
      return [xctViol(c, (xcbWhere(c, idx) + ": malformed nop/align arity (fail closed)")), st, 3n, null];
    }
  } else if (((op === 191n) || (op === 267n))) {
    const al = xavListLen(ins);
    if (((al === 1n) || ((al === 2n) && al_truthy(fixnump(nth(1n, ins)))))) {
      return [c, st, 0n, null];
    } else {
      return [xctViol(c, (xcbWhere(c, idx) + ": malformed align operand (fail closed)")), st, 3n, null];
    }
  } else if (((op === 54n) || (op === 55n) || (op === 73n))) {
    return xcbStepZcOps(c, st, ins, idx);
  } else if (al_truthy(xcbSimdOpP(op))) {
    return xcbStepSimd(c, st, ins, idx);
  } else {
    return [xctViol(c, (xcbWhere(c, idx) + ": unmodeled MIR opcode " + al_str(op) + " (fail closed)")), st, 3n, null];
  }
}

/** Extract canonical cross-label GPR equality map from loc (mapping r -> smallest equal GPR rep < r), skipping sp and hp. */
/** @param {XctAmap} loc @param {bigint} n @param {bigint} sp @param {bigint} hp @returns {XctAmap} */
function xcbLocEq(loc, n, sp, hp) {
  return xcbLocEqLoop(loc, 0n, n, sp, hp, new Map(), new Map());
}

/** Tail loop for xcb-loc-eq: seen maps vn -> smallest GPR holding vn; out maps r -> rep for rep < r. */
/** @param {XctAmap} loc @param {bigint} r @param {bigint} n @param {bigint} sp @param {bigint} hp @param {XctAmap} seen @param {XctAmap} out @returns {XctAmap} */
function xcbLocEqLoop(loc, r, n, sp, hp, seen, out) {
  if ((r >= n)) {
    return out;
  } else if (((r === sp) || (r === hp))) {
    return xcbLocEqLoop(loc, al_wrap((r + 1n)), n, sp, hp, seen, out);
  } else {
    const vn = (loc.get(r) ?? null);
    if ((vn === null)) {
      return xcbLocEqLoop(loc, al_wrap((r + 1n)), n, sp, hp, seen, out);
    } else if (seen.has(vn)) {
      return xcbLocEqLoop(loc, al_wrap((r + 1n)), n, sp, hp, seen, mapPut(out, r, (seen.get(vn) ?? null)));
    } else {
      return xcbLocEqLoop(loc, al_wrap((r + 1n)), n, sp, hp, mapPut(seen, vn, r), out);
    }
  }
}

/** Canonical representative of GPR r in equality map eq (r itself when absent). */
/** @param {XctAmap} eq @param {bigint} r @returns {bigint} */
function xcbEqRep(eq, r) {
  return al_map_get_or(eq, r, r);
}

/** Intersection of two canonical GPR equality maps: r1 == r2 holds iff it holds in both a and b. */
/** @param {XctAmap} a @param {XctAmap} b @param {bigint} n @returns {XctAmap} */
function xcbEqInter(a, b, n) {
  return xcbEqInterLoop(a, b, 0n, n, new Map(), new Map());
}

/** Tail loop for xcb-eq-inter: groups registers by (rep-in-a, rep-in-b) pair. */
/** @param {XctAmap} a @param {XctAmap} b @param {bigint} r @param {bigint} n @param {XctAmap} seen @param {XctAmap} out @returns {XctAmap} */
function xcbEqInterLoop(a, b, r, n, seen, out) {
  if ((r >= n)) {
    return out;
  } else {
    const k = (al_str(xcbEqRep(a, r)) + ":" + al_str(xcbEqRep(b, r)));
    if (seen.has(k)) {
      return xcbEqInterLoop(a, b, al_wrap((r + 1n)), n, seen, mapPut(out, r, (seen.get(k) ?? null)));
    } else {
      return xcbEqInterLoop(a, b, al_wrap((r + 1n)), n, mapPut(seen, k, r), out);
    }
  }
}

/** Canonical string of a GPR equality map (for fixpoint change detection). */
/** @param {XctAmap} eq @returns {string} */
function xcbSerEq(eq) {
  return xavListFold(
    ((acc, k) => {
      return (acc + " " + al_str(k) + "=" + al_str((eq.get(k) ?? null)));
    }),
    "",
    mapKeys(eq)
  );
}

/** Join state st into the entry state of the label at instruction index j, queueing it when it changed. */
/** @param {XaiCfgMap} c @param {bigint} j @returns {XaiCfgMap} */
function xcbPropagate(c, j, st) {
  const old = ((c.get("states") ?? null).get(j) ?? null);
  const a64P = al_equal((c.get("arch") ?? null), "a64");
  const ngpr = (al_truthy(a64P) ? 31n : 16n);
  const eqIn = xcbLocEq(al_at(st, 3n), ngpr, (al_truthy(a64P) ? 31n : 4n), (al_truthy(a64P) ? 27n : 12n));
  const oldEq = al_map_get_or((c.get("leq") ?? null), j, new Map());
  const neq = ((old === null) ? eqIn : xcbEqInter(oldEq, eqIn, ngpr));
  const nst = xcbJoin(old, [al_at(st, 0n), al_at(st, 1n), al_at(st, 2n), new Map()], al_map_get_or(c, "spreg", 4n));
  if (((!(old === null)) &&
    al_equal(xcbSer(old), xcbSer(nst)) &&
    al_equal(xcbSerEq(oldEq), xcbSerEq(neq)))) {
    return c;
  } else {
    return mapPut(mapPut(mapPut(mapPut(c, "states", mapPut((c.get("states") ?? null), j, nst)), "leq", mapPut((c.get("leq") ?? null), j, neq)), "work", cons(j, (c.get("work") ?? null))), "chg", true);
  }
}

/** Walk straight-line code from index i with state st until a stop, a jump, or fallthrough into a label. */
/** @param {XaiCfgMap} c @param {bigint} i @param {bigint} start @returns {XaiCfgMap} */
function xcbWalk(c, st, i, start) {
  const iv = (c.get("iv") ?? null);
  if ((i >= al_len(iv))) {
    return xctViol(c, ("[B] " + (c.get("fnname") ?? null) + ": control falls off the end of the function"));
  } else if (((i > start) && al_truthy(xcbLblP(al_at(iv, i))))) {
    return xcbPropagate(c, i, st);
  } else if (((i === start) && (xavListLen(mapKeys(al_at(st, 3n))) === 0n))) {
    return xcbWalk(c, [
      al_at(st, 0n),
      al_at(st, 1n),
      al_at(st, 2n),
      xcbEntryVns(start, 0n, al_map_get_or(c, "nregs", 32n), al_map_get_or((c.get("leq") ?? null), start, new Map()), new Map())
    ], i, start);
  } else {
    const [c2, st1, ctl, tgt] = (
  al_equal((c.get("arch") ?? null), "a64")
    ? xcaStep(c, st, al_at(iv, i), i)
    : xcbStep(c, st, al_at(iv, i), i)
);
    const st2 = xcbHpFreshNorm(c, st, xcbSpNorm(c, st, st1), al_at(iv, i), i);
    if ((ctl === 0n)) {
      return xcbWalk(c2, st2, al_wrap((i + 1n)), start);
    } else if ((ctl === 1n)) {
      return xcbWalk(xcbPropagate(c2, tgt, st2), st2, al_wrap((i + 1n)), start);
    } else if ((ctl === 2n)) {
      return xcbPropagate(c2, tgt, st2);
    } else {
      return c2;
    }
  }
}

/**
 * Block-entry value numbers: every register key below n gets a value number unique to this block execution,
 * sharing the canonical representative's number for registers proven equal on all paths into start.
 */
/** @param {bigint} start @param {bigint} r @param {bigint} n @param {XctAmap} eq @param {XctAmap} m @returns {XctAmap} */
function xcbEntryVns(start, r, n, eq, m) {
  if ((r >= n)) {
    return m;
  } else {
    return xcbEntryVns(start, al_wrap((r + 1n)), n, eq, mapPut(m, r, ("e" + al_str(start) + "r" + al_str(xcbEqRep(eq, r)))));
  }
}

/** True for a local label instruction: (0 lbl) in x86-64 MIR, (lbl x) in AArch64 MIR. */
/** @returns {boolean} */
function xcbLblP(ins) {
  return (
    pairp(ins) &&
    ((numberp(head(ins)) && al_bool((head(ins) === 0n))) || al_eq(head(ins), sym("lbl")))
  );
}

/** Drain the worklist (bounded; failing to converge is a violation). */
/** @param {XaiCfgMap} c @param {bigint} n @returns {XaiCfgMap} */
function xcbWorkLoop(c, n) {
  const w = (c.get("work") ?? null);
  if ((w === null)) {
    return c;
  } else if ((n > 20000n)) {
    return xctViol(
      mapPut(c, "check", true),
      ("[B] " + (c.get("fnname") ?? null) + ": taint fixpoint did not converge (fail closed)")
    );
  } else {
    const j = head(w);
    const c1 = mapPut(c, "work", tail(w));
    return xcbWorkLoop(xcbWalk(c1, ((c1.get("states") ?? null).get(j) ?? null), j, j), al_wrap((n + 1n)));
  }
}

/** Final checking pass: walk every reached label once with violations enabled. */
/** @param {XaiCfgMap} c @returns {XaiCfgMap} */
function xcbCheckPass(c) {
  const c1 = mapPut(c, "check", true);
  return xavListFold(
    ((acc, j) => {
      return xcbWalk(acc, ((acc.get("states") ?? null).get(j) ?? null), j, j);
    }),
    c1,
    mapKeys((c1.get("states") ?? null))
  );
}

/** Index local labels of an instruction vector: label -> instruction index. */
/** @param {unknown} iv @param {bigint} i @param {XctAmap} m @returns {XctAmap} */
function xcbIndexLabels(iv, i, m) {
  if ((i >= al_len(iv))) {
    return m;
  } else if (al_truthy(xcbLblP(al_at(iv, i)))) {
    return xcbIndexLabels(iv, al_wrap((i + 1n)), mapPut(m, nth(1n, al_at(iv, i)), i));
  } else {
    return xcbIndexLabels(iv, al_wrap((i + 1n)), m);
  }
}

/** Keys of the per-function Level B frame saved around nested calls. */
/** @returns {XaiStrList} */
function xcbFrameKeys() {
  return [
    "fn",
    "fnname",
    "iv",
    "lmap",
    "jtbls",
    "states",
    "leq",
    "work",
    "exit",
    "chg",
    "check",
    "spmod",
    "almap",
    "altop"
  ];
}

/** Analyze MIR function lbl from entry state st and entry rsp mod 16 spmod (nil on AArch64 or unknown): (values c exit-state). */
/** @param {XaiCfgMap} c @param {string} lbl */
function xcbRunFn(c, lbl, st, spmod) {
  const ent = ((c.get("mfns") ?? null).get(lbl) ?? null);
  const iv = vec(...(nth(4n, ent)));
  const c0 = xctCopyKeys(new Map(), c, xcbFrameKeys());
  const [almap, altop] = xcbBuildAllocaMap(c, lbl, (numberp(nth(2n, ent)) ? nth(2n, ent) : 0n), iv);
  const c1 = mapPut(mapPut(mapPut(mapPut(mapPut(mapPut(mapPut(c, "fn", lbl), "fnname", al_map_get_or((c.get("mnames") ?? null), lbl, lbl)), "iv", iv), "lmap", xcbIndexLabels(iv, 0n, new Map())), "spmod", spmod), "almap", almap), "altop", altop);
  const c2 = mapPut(mapPut(mapPut(mapPut(mapPut(mapPut(c1, "jtbls", ((xavListLen(ent) > 5n) ? nth(5n, ent) : null)), "states", mapPut(new Map(), 0n, st)), "leq", new Map()), "work", [0n]), "exit", null), "check", null);
  const c3 = xcbWorkLoop(c2, 0n);
  const c4 = xcbCheckPass(c3);
  const ex = (c4.get("exit") ?? null);
  return [xctCopyKeys(c4, c0, xcbFrameKeys()), ex];
}

/** Widen a register map for call contexts once a function has many contexts. */
/** @param {XctAmap} m @returns {XctAmap} */
function xcbWidenMap(m) {
  return xavListFold(
    ((acc, k) => {
      return mapPut(acc, k, xctWiden((m.get(k) ?? null)));
    }),
    new Map(),
    mapKeys(m)
  );
}

/** Per-round memo/replay key for MIR function lbl, entry alignment spmod, and entry register map regs. */
/** @param {string} lbl @param {XctAmap} regs @returns {string} */
function xcbCallKey(lbl, spmod, regs) {
  return (lbl + "|" + ((spmod === null) ? "u" : al_str(spmod)) + "|" + xcbSerMap(regs));
}

/**
 * Interprocedural call of MIR function lbl, memoized per round by entry rsp mod 16 and register context (see xct-call-fn).
 * Checks exact replay keys in rdone/inprog before widening; once a function reaches 16 contexts, unseen non-ABI
 * entry alignments widen to nil while ABI alignment 8 is preserved.
 */
/** @param {XaiCfgMap} c @param {string} lbl */
function xcbCallFn(c, lbl, st0, spmod0) {
  const key0 = xcbCallKey(lbl, spmod0, al_at(st0, 0n));
  if (((c.get("rdone") ?? null).has(key0) || (c.get("inprog") ?? null).has(key0))) {
    return [c, ((c.get("memo") ?? null).get(key0) ?? null)];
  } else {
    const n = al_map_get_or((c.get("nctx") ?? null), lbl, 0n);
    const widenP = al_bool((n >= (al_truthy((c.get("rt-mode") ?? null)) ? 128n : 16n)));
    const st = (
      al_truthy(widenP)
        ? [xcbWidenMap(al_at(st0, 0n)), al_at(st0, 1n), al_at(st0, 2n), new Map()]
        : st0
    );
    const spmod = ((al_truthy(widenP) && (!(al_equal(spmod0, 8n)))) ? null : spmod0);
    const key = (al_truthy(widenP) ? xcbCallKey(lbl, spmod, al_at(st, 0n)) : key0);
    if ((al_truthy(widenP) && ((c.get("rdone") ?? null).has(key) || (c.get("inprog") ?? null).has(key)))) {
      return [c, ((c.get("memo") ?? null).get(key) ?? null)];
    } else {
      const [c2, ex] = xcbRunFn(mapPut(mapPut(c, "nctx", mapPut((c.get("nctx") ?? null), lbl, al_wrap((n + 1n)))), "inprog", mapPut((c.get("inprog") ?? null), key, true)), lbl, st, spmod);
      const old = ((c2.get("memo") ?? null).get(key) ?? null);
      const c3 = (
        ((c2.get("memo") ?? null).has(key) && al_equal(xcbSer(old), xcbSer(ex)))
          ? c2
          : mapPut(c2, "mchg", true)
      );
      return [mapPut(mapPut(mapPut(c3, "memo", mapPut((c3.get("memo") ?? null), key, ex)), "rdone", mapPut((c3.get("rdone") ?? null), key, true)), "inprog", mapDel((c3.get("inprog") ?? null), key)), ex];
    }
  }
}

/** Direct 61-bit stack-coordinate boundary self-test (overflow/underflow/span/rebase/BigInt) wired into --self-test. */
/** @returns {boolean} */
function xcbCoordSelftestOkP() {
  const fmin = -1152921504606846976n;
  const fmax = 1152921504606846975n;
  const fmax7 = 1152921504606846968n;
  const big = 18446744073709551600n;
  const c0 = mapPut(mapPut(mapPut(mapPut(xcbArchCtx(xctNewCtx(null), "x64"), "check", true), "fn", "xfn_u"), "fnname", "xfn_u"), "iv", []);
  const stMin = xcbSetSp(xcbEntryState(null, null), fmin);
  const stMax7 = xcbSetSp(xcbEntryState(null, null), fmax7);
  const spMin = xctMk(null, 0n, 0n, null, null, null, fmin);
  const spMax = xctMk(null, 0n, 0n, null, null, null, fmax);
  const sp0_2 = xctMk(null, 0n, 0n, null, null, null, 0n);
  const vImmMin = xcbSoImm(xcbImmAdd(spMin, -16n), spMin, -16n);
  const vImmBig = xcbSoImm(xcbImmAdd(sp0_2, big), sp0_2, big);
  const vAsMin = xctAddsub(spMin, xctConst(16n), true);
  const vAsMax = xctAddsub(spMax, xctConst(1n), null);
  const vAsRev = xctAddsub(xctConst(1n), spMax, null);
  const rbOvf = ((xcbRebase(mapPut(new Map(), 3n, xctMk(null, 0n, 0n, null, null, null, fmax7)), 16n, null)).get(3n) ?? null);
  const rbUnf = ((xcbRebase(mapPut(new Map(), 3n, spMin), -16n, null)).get(3n) ?? null);
  const rbFlr = ((xcbRebase(mapPut(new Map(), 3n, xctMk(null, 0n, 0n, null, null, null, -8n)), -32n, -32n)).get(3n) ?? null);
  const rbOk = ((xcbRebase(mapPut(new Map(), 3n, sp0_2), -32n, -32n)).get(3n) ?? null);
  const ldTop = xcbStackLoad(stMax7, fmax7, fmax7, 8n, null);
  return (
    al_equal(xcbFxAdd(fmin, 1n), -1152921504606846975n)
      ? (
        (xcbFxAdd(fmax, 1n) === null)
          ? (
            (xcbFxSub(fmin, 1n) === null)
              ? (
                (xcbFxAdd(big, 1n) === null)
                  ? (
                    (xcbSpan(fmax7, 8n) === null)
                      ? (
                        al_equal(xcbSpan(fmax7, 4n), [fmax7])
                          ? (
                            al_equal(xcbSpan(fmin, 8n), [fmin])
                              ? (
                                (xcbSpan(big, 8n) === null)
                                  ? (
                                    al_truthy(xctS(ldTop))
                                      ? (
                                        xctRs(ldTop).has("unk")
                                          ? (
                                            (xctSo(vImmMin) === null)
                                              ? (
                                                xctRs(vImmMin).has("unk")
                                                  ? (
                                                    (xctSo(vImmBig) === null)
                                                      ? (
                                                        xctRs(vImmBig).has("unk")
                                                          ? (
                                                            (xctSo(vAsMin) === null)
                                                              ? (
                                                                xctRs(vAsMin).has("unk")
                                                                  ? (
                                                                    (xctSo(vAsMax) === null)
                                                                      ? (
                                                                        xctRs(vAsMax).has("unk")
                                                                          ? (
                                                                            (xctSo(vAsRev) === null)
                                                                              ? (
                                                                                xctRs(vAsRev).has("unk")
                                                                                  ? (
                                                                                    (xctSo(rbOvf) === null)
                                                                                      ? (
                                                                                        xctRs(rbOvf).has("unk")
                                                                                          ? (
                                                                                            (xctSo(rbUnf) === null)
                                                                                              ? (
                                                                                                xctRs(rbUnf).has("unk")
                                                                                                  ? (
                                                                                                    (xctSo(rbFlr) === null)
                                                                                                      ? (
                                                                                                        xctRs(rbFlr).has("unk")
                                                                                                          ? (
                                                                                                            al_equal(xctSo(rbOk), -32n)
                                                                                                              ? (al_truthy(xcbCoordStepSelftestOkP(c0, stMin, stMax7, fmin)) ? xcbUnopSelftestOkP() : null)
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

/** Direct unit checks for l.tag (unaligned secret pointer + invalid immediate 0/7/arity) and l.fix.word without tag0. */
// local
/** @returns {boolean} */
function xcbUnopSelftestOkP() {
  const rs = mapPut(new Map(), "r0", true);
  const c0 = mapPut(mapPut(mapPut(mapPut(mapPut(mapPut(mapPut(mapPut(xctNewCtx(null), "check", true), "fn", "u"), "blk", "e"), "vals", mapPut(mapPut(mapPut(new Map(), "pu", xctMk(true, 0n, 0n, null, null, rs, null)), "pa", xctWithPo(xctMk(null, 7n, 0n, null, null, rs, null), 0n)), "ks", xctSec())), "loc", new Map()), "cdefs", new Map()), "facts", new Map()), "tys", new Map());
  const c1 = xctEvalUnop(c0, "l.tag", "vu", [sym("pu"), [sym("i"), 1n]], null);
  const vu = ((c1.get("vals") ?? null).get("vu") ?? null);
  const c2 = xctEvalUnop(c0, "l.tag", "va", [sym("pa"), [sym("i"), 5n]], null);
  const va = ((c2.get("vals") ?? null).get("va") ?? null);
  const c3 = xctEvalUnop(c0, "l.tag", "vb0", [sym("pa"), [sym("i"), 0n]], null);
  const c4 = xctEvalUnop(c0, "l.tag", "vb7", [sym("pa"), [sym("i"), 7n]], null);
  const c5 = xctEvalUnop(c0, "l.tag", "vba", [sym("pa")], null);
  const c6 = xctEvalUnop(c0, "l.fix.word", "fw0", [sym("ks")], null);
  const fw0 = ((c6.get("vals") ?? null).get("fw0") ?? null);
  const c7 = xctEvalUnop(c0, "l.fix.word", "fw1", [sym("ks")], [[sym("attr"), sym("tag0"), true]]);
  return (
    (!(vu === null))
      ? (
        al_truthy(xctS(vu))
          ? (
            (xctLow3(vu) === -1n)
              ? (
                xctRs(vu).has("r0")
                  ? (
                    (!(va === null))
                      ? (
                        (!al_truthy(xctS(va)))
                          ? (
                            (xctLow3(va) === 5n)
                              ? (
                                al_equal(xctPo(va), 5n)
                                  ? (
                                    pairp((c3.get("viol") ?? null))
                                      ? (
                                        pairp((c4.get("viol") ?? null))
                                          ? (
                                            pairp((c5.get("viol") ?? null))
                                              ? (
                                                (!(fw0 === null))
                                                  ? (
                                                    al_truthy(xctS(fw0))
                                                      ? (
                                                        al_bool((xctLow3(fw0) === 0n)) &&
                                                        (
                                                          al_bool((((c6.get("loc") ?? null).get("fw0") ?? null) === null)) &&
                                                          al_equal(((c7.get("loc") ?? null).get("fw1") ?? null), "ks")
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

/** Step-level 61-bit coordinate fail-closed unit checks for store, load, push/pop, rsp ALU/lea/align, and call/user-call. */
// local
/** @param {XaiCfgMap} c0 @param {bigint} fmin @returns {boolean} */
function xcbCoordStepSelftestOkP(c0, stMin, stMax7, fmin) {
  const stMinR6 = xcbSet(stMin, 6n, xctConst(16n));
  const stMax7R6 = xcbSet(stMax7, 6n, xctConst(0n));
  const [cs, _s] = xcbStoreVn(c0, stMax7, 4n, -1n, 0n, 8n, xctSec(), null, 0n);
  const [cl, vl] = xcbLoad(c0, stMax7, 4n, -1n, 8n, 8n, null, 0n);
  const [cp, _s1, _c1, _t1] = xcbStepStack(c0, stMin, [18n, 0n], 0n);
  const [co, _s2, _c2, _t2] = xcbStepStack(c0, stMax7, [19n, 0n], 0n);
  const [cr, _s3, _c3, _t3] = xcbStepRsp(c0, stMin, [12n, 4n, 16n], 0n);
  const [ca, _s4, _c4, _t4] = xcbStepRsp(c0, stMin, [31n, 4n, -16n], 0n);
  const [cm, _s5, _c5, _t5] = xcbStepMov(c0, stMin, [14n, 4n, 4n, -16n], 0n);
  const [cx, _s6, _c6, _t6] = xcbStepMov(c0, stMax7R6, [148n, 4n, 4n, 6n, 0n, 16n], 0n);
  const [cd, _s7, _c7, _t7] = xcbStepAlu(c0, stMinR6, [24n, 4n, 6n], 0n);
  const [cc, _s8, _c8, _t8] = xcbStepCall(c0, stMin, [9n, "xfn_u"], 0n);
  const [cu, _s9] = xcbUserCall(c0, stMin, "xfn_u", fmin, null, 0n);
  return (
    pairp((cs.get("viol") ?? null))
      ? (
        pairp((cl.get("viol") ?? null))
          ? (
            al_truthy(xctS(vl))
              ? (
                pairp((cp.get("viol") ?? null)) &&
                (
                  pairp((co.get("viol") ?? null)) &&
                  (
                    pairp((cr.get("viol") ?? null)) &&
                    (
                      pairp((ca.get("viol") ?? null)) &&
                      (
                        pairp((cm.get("viol") ?? null)) &&
                        (
                          pairp((cx.get("viol") ?? null)) &&
                          (
                            pairp((cd.get("viol") ?? null)) &&
                            (pairp((cc.get("viol") ?? null)) && pairp((cu.get("viol") ?? null)))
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
      )
      : null
  );
}

/** Run Level B rounds until the region store, TCB map and call summaries are stable (bounded). */
/** @param {XaiCfgMap} c @param {string} lbl @param {bigint} n @returns {XaiCfgMap} */
function xcbRounds(c, lbl, st, n) {
  const sv = al_map_get_or(c, "sver", 0n);
  const gs0 = xcbSerMap((c.get("gs") ?? null));
  const c1 = mapPut(mapPut(mapPut(mapPut(mapPut(mapPut(c, "viol", null), "vseen", new Map()), "rdone", new Map()), "mchg", null), "inprog", new Map()), "nctx", new Map());
  const [c2, ex] = xcbCallFn(c1, lbl, st, (c1.get("spmod") ?? null));
  if (((!(al_truthy((c2.get("mchg") ?? null)))) &&
    (sv === al_map_get_or(c2, "sver", 0n)) &&
    al_equal(gs0, xcbSerMap((c2.get("gs") ?? null))))) {
    return xctNoretCheck(c2, ("[B] " + lbl), ex);
  } else if ((n > 40n)) {
    return mapPut(c2, "viol", cons(
      ("[B] " + lbl + ": interprocedural taint rounds did not converge (fail closed)"),
      (c2.get("viol") ?? null)
    ));
  } else {
    return xcbRounds(c2, lbl, st, al_wrap((n + 1n)));
  }
}

/** True when AIR-L parameter descriptor p has floating-point type f64 or f32 (passed in xmm/v registers). */
/** @returns {boolean} */
function xcbFpParamP(p) {
  const ty = ((pairp(p) && pairp(tail(p))) ? xavAirTypeStr(nth(1n, p)) : "unknown");
  return (al_equal(ty, "f64") || al_equal(ty, "f32"));
}

/**
 * Bind argument values into GPRs (grs) and FP registers (frs) according to AIR-L parameter types ps
 * (or positionally into grs when ps is nil, for raw MIR tests without AIR-L).
 */
/** @param {XctAmap} regs @param {readonly unknown[]} grs @param {readonly unknown[]} frs @param {readonly unknown[]} avs @returns {XctAmap} */
function xcbBindTypedArgs(regs, grs, frs, ps, avs) {
  if ((avs === null)) {
    return regs;
  } else if ((pairp(ps) && al_truthy(xcbFpParamP(head(ps))))) {
    if ((frs === null)) {
      return regs;
    } else {
      return xcbBindTypedArgs(mapPut(regs, head(frs), head(avs)), grs, tail(frs), tail(ps), tail(avs));
    }
  } else if ((grs === null)) {
    return regs;
  } else {
    return xcbBindTypedArgs(mapPut(regs, head(grs), head(avs)), tail(grs), frs, (pairp(ps) ? tail(ps) : null), tail(avs));
  }
}

/** True when any parameter in ps has type f64/f32 and exceeds the register-passed FP or GPR argument count. */
/** @param {bigint} nreg @param {bigint} ng @param {bigint} nf @returns {boolean} */
function xcbMixedOverflowP(ps, nreg, ng, nf) {
  if ((ps === null)) {
    return (al_bool((nf > 8n)) || (al_bool((nf > 0n)) && al_bool((ng > nreg))));
  } else if (al_truthy(xcbFpParamP(head(ps)))) {
    return xcbMixedOverflowP(tail(ps), nreg, ng, al_wrap((nf + 1n)));
  } else {
    return xcbMixedOverflowP(tail(ps), nreg, al_wrap((ng + 1n)), nf);
  }
}

/**
 * Entry register file: integer arguments in rdi..r9 and FP arguments in xmm0..xmm7 (keys 16..23) according to AIR-L
 * parameter types (positional GPRs when ps is nil), r12 pinned heap, every other register and ymm upper lane public,
 * rsp at offset 0, caller-owned RFLAGS start secret/undefined, "tcself" (gs:[0] holds the TCB address) and empty "sbfree".
 */
/** @param {readonly unknown[]} avs */
function xcbEntryState(avs, ps) {
  const regs0 = xavListFold(
    ((acc, r) => {
      return mapPut(acc, r, xctPub());
    }),
    new Map(),
    [
      0n,
      1n,
      2n,
      3n,
      5n,
      6n,
      7n,
      8n,
      9n,
      10n,
      11n,
      12n,
      13n,
      14n,
      15n,
      16n,
      17n,
      18n,
      19n,
      20n,
      21n,
      22n,
      23n,
      24n,
      25n,
      26n,
      27n,
      28n,
      29n,
      30n,
      31n
    ]
  );
  const regs = xcbEntryYhLoop(0n, regs0);
  const argr = [7n, 6n, 2n, 1n, 8n, 9n];
  const fpr = [16n, 17n, 18n, 19n, 20n, 21n, 22n, 23n];
  const regs2 = xcbBindTypedArgs(regs, argr, fpr, ps, avs);
  return [
    mapPut(mapPut(mapPut(mapPut(regs2, 12n, xctHpEntryAv()), 4n, xctMk(null, 0n, 0n, null, null, null, 0n)), "tcself", xcaTcAv()), "sbfree", xcbSbfree0()),
    [true, null, null],
    new Map(),
    new Map()
  ];
}

/** Seed public upper 128-bit lanes "yh0".."yh15" for ymm0..ymm15 in the x86-64 entry register map. */
/** @param {bigint} k @param {XctAmap} m @returns {XctAmap} */
function xcbEntryYhLoop(k, m) {
  if ((k >= 16n)) {
    return m;
  } else {
    return xcbEntryYhLoop(al_wrap((k + 1n)), mapPut(m, xcbYhKey(k), xctPub()));
  }
}

/** Place argument values into argument registers. */
/** @param {XctAmap} regs @param {readonly unknown[]} rs @param {readonly unknown[]} avs @returns {XctAmap} */
function xcbBindArgRegs(regs, rs, avs) {
  if (((rs === null) || (avs === null))) {
    return regs;
  } else {
    return xcbBindArgRegs(mapPut(regs, head(rs), head(avs)), tail(rs), tail(avs));
  }
}

/** Index MIR entries by label and map labels to AIR-L function names by position: (values mfns mnames labels). */
/** @param {readonly unknown[]} mir @param {readonly unknown[]} lnames @param {XaiCfgMap} m @param {XaiCfgMap} nm @param {readonly unknown[]} labels */
function xcbIndexMir(mir, lnames, m, nm, labels) {
  if ((mir === null)) {
    return [m, nm, reverse(labels)];
  } else {
    const e = head(mir);
    const lbl = (pairp(e) ? nth(0n, e) : null);
    if ((!stringp(lbl))) {
      return xcbIndexMir(tail(mir), (pairp(lnames) ? tail(lnames) : null), m, nm, labels);
    } else {
      return xcbIndexMir(tail(mir), (pairp(lnames) ? tail(lnames) : null), mapPut(m, lbl, e), (pairp(lnames) ? mapPut(nm, lbl, head(lnames)) : nm), cons(lbl, labels));
    }
  }
}

/** Validate one secondary (non-entry) instruction label against the structural verifier's local-label admission rules. */
// local
/** @param {string} fn @param {bigint} idx @param {string} arch @returns {(string | null)} */
function xcbAdmitSecLblErr(fn, idx, l, arch) {
  if (al_truthy(fixnump(l))) {
    return null;
  } else if ((!(stringp(l) && (al_len(l) > 0n)))) {
    return (fn + "@" + al_str(idx) + ": malformed MIR label definition");
  } else if (al_truthy(xavStrStartsWithP(l, "rt_"))) {
    return (fn + "@" + al_str(idx) + ": forbidden rt_* label definition in MIR: " + l);
  } else if (al_truthy(xavAmirRtReservedLblP(l))) {
    return (fn + "@" + al_str(idx) + ": forbidden label definition in a runtime-reserved namespace: " + l);
  } else if (al_truthy(xavStrContainsP(l, "#"))) {
    return (fn + "@" + al_str(idx) + ": forbidden label definition outside local code namespaces: " + l);
  } else if (al_equal(arch, "a64")) {
    if (al_truthy(xavA64LocalLblP(l))) {
      return null;
    } else {
      return (fn + "@" + al_str(idx) + ": forbidden label definition outside local code namespaces: " + l);
    }
  } else {
    if (al_truthy(xavAmirTextLblOkP(l, null))) {
      return null;
    } else {
      return (fn + "@" + al_str(idx) + ": forbidden label definition outside local code namespaces: " + l);
    }
  }
}

/**
 * Validate all label definitions in one MIR function's instruction stream and record string labels into mlbls.
 * Returns (values ok-p err owners mlbls).
 */
// local
/** @param {bigint} idx @param {bigint} entryIdx @param {string} fn @param {string} arch @param {XaiStrSet} fnSeen @param {XaiStrStrMap} owners @param {XaiStrSet} mlbls */
function xcbAdmitInstLbls(insts, idx, entryIdx, fn, arch, fnSeen, owners, mlbls) {
  if ((insts === null)) {
    return [true, null, owners, mlbls];
  } else {
    const ins = head(insts);
    const x64Lbl = (pairp(ins) && (numberp(head(ins)) && al_bool((head(ins) === 0n))));
    const a64Lbl = (pairp(ins) && al_eq(head(ins), sym("lbl")));
    if ((!(al_truthy(x64Lbl) || al_truthy(a64Lbl)))) {
      return xcbAdmitInstLbls(tail(insts), al_wrap((idx + 1n)), entryIdx, fn, arch, fnSeen, owners, mlbls);
    } else if (al_truthy((al_equal(arch, "a64") ? x64Lbl : a64Lbl))) {
      return [null, (fn + "@" + al_str(idx) + ": mismatched MIR label opcode for " + arch), owners, mlbls];
    } else if ((!((xavListLen(ins) === 2n) && al_truthy(xavLblOperandOkP(nth(1n, ins)))))) {
      return [null, (fn + "@" + al_str(idx) + ": malformed MIR label definition"), owners, mlbls];
    } else {
      const l = nth(1n, ins);
      const k = xavLblKey(l);
      if ((idx === entryIdx)) {
        return xcbAdmitInstLbls(tail(insts), al_wrap((idx + 1n)), entryIdx, fn, arch, mapPut(fnSeen, k, true), owners, mlbls);
      } else {
        const se = xcbAdmitSecLblErr(fn, idx, l, arch);
        if ((!(se === null))) {
          return [null, se, owners, mlbls];
        } else if (fnSeen.has(k)) {
          return [null, (fn + "@" + al_str(idx) + ": duplicate label definition " + al_str(l)), owners, mlbls];
        } else if (owners.has(k)) {
          return [null, (fn + "@" + al_str(idx) + ": duplicate MIR label definition " + al_str(l) + " (already defined by " + (owners.get(k) ?? null) + ")"), owners, mlbls];
        } else {
          return xcbAdmitInstLbls(tail(insts), al_wrap((idx + 1n)), entryIdx, fn, arch, mapPut(fnSeen, k, true), mapPut(owners, k, fn), (stringp(l) ? mapPut(mlbls, l, true) : mlbls));
        }
      }
    }
  }
}

/** Validate optional jump-table metadata labels in a MIR function entry (must be unique xjtbl_* names, never rt_*). */
// local
/** @param {string} fn @param {XaiStrStrMap} owners @param {XaiStrSet} mlbls */
function xcbAdmitJtbls(jtbls, fn, owners, mlbls) {
  if ((jtbls === null)) {
    return [true, null, owners, mlbls];
  } else if ((!pairp(jtbls))) {
    return [null, (fn + ": malformed MIR jump-table metadata"), owners, mlbls];
  } else {
    const jt = head(jtbls);
    if ((!(pairp(jt) && (xavListLen(jt) >= 2n) && stringp(head(jt)) && (al_len(head(jt)) > 0n)))) {
      return [null, (fn + ": malformed MIR jump-table entry"), owners, mlbls];
    } else if (al_truthy(xavStrStartsWithP(head(jt), "rt_"))) {
      return [null, (fn + ": forbidden rt_* jump-table label in MIR: " + head(jt)), owners, mlbls];
    } else if ((!(al_truthy(xavStrStartsWithP(head(jt), "xjtbl_"))))) {
      return [null, (fn + ": forbidden MIR jump-table label outside xjtbl_ namespace: " + head(jt)), owners, mlbls];
    } else if (owners.has(head(jt))) {
      return [null, (fn + ": duplicate MIR label definition " + head(jt) + " (already defined by " + (owners.get(head(jt)) ?? null) + ")"), owners, mlbls];
    } else {
      return xcbAdmitJtbls(tail(jtbls), fn, mapPut(owners, head(jt), fn), mapPut(mlbls, head(jt), true));
    }
  }
}

/** Validate entry and secondary label definitions across every MIR function in mir: (values ok-p err mlbls). */
// local
/** @param {string} arch @param {boolean} rtMode @param {XaiStrStrMap} owners @param {XaiStrSet} mlbls */
function xcbAdmitMirLoop(mir, arch, rtMode, owners, mlbls) {
  if ((mir === null)) {
    return [true, null, mlbls];
  } else {
    const e = head(mir);
    if ((!(pairp(e) &&
      (xavListLen(e) >= 5n) &&
      stringp(nth(0n, e)) &&
      (al_len(nth(0n, e)) > 0n) &&
      pairp(nth(4n, e)) &&
      (xavListLen(nth(4n, e)) > 0n)))) {
      return [null, "malformed MIR function entry", mlbls];
    } else {
      const fn = nth(0n, e);
      const insts = nth(4n, e);
      const jtbls = ((xavListLen(e) > 5n) ? nth(5n, e) : null);
      const i0 = head(insts);
      const hasAlign = (
        pairp(i0)
          ? (
            pairp(tail(insts))
              ? (
                al_equal(arch, "a64")
                  ? al_eq(head(i0), sym("align32"))
                  : (numberp(head(i0)) && (al_bool((head(i0) === 191n)) || al_bool((head(i0) === 267n))))
              )
              : null
          )
          : null
      );
      const entryIdx = (al_truthy(hasAlign) ? 1n : 0n);
      const entryIns = (al_truthy(hasAlign) ? head(tail(insts)) : i0);
      const entryOk = (
        pairp(entryIns)
          ? (
            (xavListLen(entryIns) === 2n)
              ? (
                al_truthy((
                  al_equal(arch, "a64")
                    ? al_eq(head(entryIns), sym("lbl"))
                    : (numberp(head(entryIns)) && al_bool((head(entryIns) === 0n)))
                ))
                  ? al_equal(nth(1n, entryIns), fn)
                  : null
              )
              : null
          )
          : null
      );
      if (((!al_truthy(rtMode)) && al_truthy(xavStrStartsWithP(fn, "rt_")))) {
        return [null, ("forbidden rt_* function label in MIR: " + fn), mlbls];
      } else if ((al_truthy(xavAmirRtReservedLblP(fn)) || al_truthy(xavAmirRtTrampCodeLblP(fn)))) {
        return [null, ("forbidden reserved function label in MIR: " + fn), mlbls];
      } else if (((!al_truthy(rtMode)) && (!(al_truthy(xavA64FnLblOkP(fn, null)))))) {
        return [null, ("forbidden MIR function label outside user code namespaces: " + fn), mlbls];
      } else if ((al_truthy(rtMode) &&
        (!(al_truthy(xavStrStartsWithP(fn, "rt_")))) &&
        (!(al_truthy(xavA64FnLblOkP(fn, null)))))) {
        return [null, ("forbidden MIR function label outside user/rt_ namespaces: " + fn), mlbls];
      } else if (owners.has(fn)) {
        return [null, ("duplicate MIR function label: " + fn), mlbls];
      } else if ((!al_truthy(entryOk))) {
        return [null, (fn + ": MIR function must start with its entry label"), mlbls];
      } else {
        const [ok1, err1, owners1, mlbls1] = xcbAdmitInstLbls(insts, 0n, entryIdx, fn, arch, new Map(), mapPut(owners, fn, fn), mapPut(mlbls, fn, true));
        if ((ok1 === null)) {
          return [null, err1, mlbls1];
        } else {
          const [ok2, err2, owners2, mlbls2] = xcbAdmitJtbls(jtbls, fn, owners1, mlbls1);
          if ((ok2 === null)) {
            return [null, err2, mlbls2];
          } else {
            return xcbAdmitMirLoop(tail(mir), arch, rtMode, owners2, mlbls2);
          }
        }
      }
    }
  }
}

/** Structural-verifier-aligned MIR label admission pre-pass over all functions in mir (`rt-mode` allows `rt_*` entries). */
/** @param {string} arch @param {boolean} rtMode */
function xcbAdmitMirLabelsOpts(mir, arch, rtMode) {
  if (((!(mir === null)) && (xavListLen(mir) < 0n))) {
    return [null, "malformed MIR function list", new Map()];
  } else {
    return xcbAdmitMirLoop(mir, arch, rtMode, new Map(), new Map());
  }
}

/**
 * Structural-verifier-aligned MIR label admission pre-pass over all functions in mir: rejects rt_*, reserved,
 * non-local secondary, and duplicate label definitions anywhere in the module, returning (values ok-p err mlbls).
 */
/** @param {string} arch */
function xcbAdmitMirLabels(mir, arch) {
  return xcbAdmitMirLabelsOpts(mir, arch, null);
}

/** Level B entry point over a dump's MIR list with explicit `rt-mode`: (values ok-p message violations). */
/** @param {readonly unknown[]} mir @param {string} want @param {readonly unknown[]} idxs @param {XctAmap} ovr @param {readonly unknown[]} declass @param {readonly unknown[]} rtTbls @param {string} arch @param {boolean} rtMode */
function xcbCheckMirOpts(lmod, mir, want, idxs, ovr, declass, rtTbls, arch, rtMode) {
  const [okl, lerr, mlbls] = xcbAdmitMirLabelsOpts(mir, arch, rtMode);
  if ((okl === null)) {
    return [null, lerr, null];
  } else {
    const [okf, fns, lnames, errf] = xctIndexFuncs((pairp(lmod) ? tail(lmod) : null), new Map(), null);
    const [mfns, mnames, labels] = xcbIndexMir(mir, (al_truthy(okf) ? lnames : null), new Map(), new Map(), null);
    const [byAir, rerr] = ((al_truthy(okf) && (!(lnames === null))) ? xctResolveName(lnames, want) : [null, null]);
    const lbl = (mfns.has(want) ? want : ((byAir === null) ? null : xavListFold(
      ((acc, l) => {
        if (al_equal((mnames.get(l) ?? null), byAir)) {
          return l;
        } else {
          return acc;
        }
      }),
      null,
      labels
    )));
    const f = ((byAir === null) ? null : (fns.get(byAir) ?? null));
    const kinds = (
      (f === null)
        ? xcbRawKinds(idxs)
        : reverse(
          xavListFold(
            ((acc, p) => {
              return cons(xctParamKind(p), acc);
            }),
            null,
            nth(2n, f)
          )
        )
    );
    if ((lbl === null)) {
      return [null, ((rerr === null) ? ("MIR function not found: " + want) : rerr), null];
    } else if (((!(byAir === null)) && (!(xavListLen(labels) === xavListLen(lnames))))) {
      return [null, ("AIR-L/MIR function count mismatch (" + al_str(xavListLen(lnames)) + " vs " + al_str(xavListLen(labels)) + "): cannot map " + want + " to its MIR label"), null];
    } else if (((!(f === null)) && al_truthy(xcbMixedOverflowP(nth(2n, f), xcbNreg(arch), 0n, 0n)))) {
      return [null, (want + ": mixed FP/GPR signature overflows register arguments (not modeled at Level B)"), null];
    } else if ((al_truthy(xavListAnyP(
        ((i) => {
          return al_bool((i >= xcbNreg(arch)));
        }),
        idxs
      )) &&
      ((f === null) || (!(al_truthy(xcbGprParamsP(nth(2n, f)))))))) {
      return [null, (want + ": secret parameter index >= " + al_str(xcbNreg(arch)) + " without integer-only AIR-L parameters (stack-passed arguments are not modeled at Level B)"), null];
    } else if (al_truthy(xavListAnyP(
      ((i) => {
        return al_bool((i >= xavListLen(kinds)));
      }),
      idxs
    ))) {
      return [null, (want + ": secret parameter index out of range"), null];
    } else {
      const c0 = xctHpInit(xcbArchCtx(mapPut(mapPut(mapPut(mapPut(mapPut(mapPut(mapPut(xctNewCtx(declass), "rt-mode", rtMode), "afns", (al_truthy(okf) ? fns : new Map())), "mfns", mfns), "mnames", mnames), "mlbls", mlbls), "rt", rtTbls), "gs", new Map()), arch));
      const ps = ((f === null) ? null : nth(2n, f));
      const [c1a, avs] = xctEntryArgsLoop(c0, kinds, 0n, idxs, ovr, null);
      const c1 = xcbSeedExtraArgs(c1a, avs, 0n, xcbNreg(arch));
      const est = (al_equal(arch, "a64") ? xcaEntryState(avs, ps) : xcbEntryState(avs, ps));
      const viols = reverse(((xcbRounds(c1, lbl, xcbSeedTcArgs(est, avs, 0n, xcbNreg(arch)), 0n)).get("viol") ?? null));
      return [al_bool((viols === null)), ((viols === null) ? "OK" : head(viols)), viols];
    }
  }
}

/** Level B entry point over a dump's MIR list: (values ok-p message violations). */
/** @param {readonly unknown[]} mir @param {string} want @param {readonly unknown[]} idxs @param {XctAmap} ovr @param {readonly unknown[]} declass @param {readonly unknown[]} rtTbls @param {string} arch */
function xcbCheckMir(lmod, mir, want, idxs, ovr, declass, rtTbls, arch) {
  return xcbCheckMirOpts(lmod, mir, want, idxs, ovr, declass, rtTbls, arch, null);
}

/** Number of register-passed integer arguments: six on x86-64 (rdi..r9), eight on AArch64 (x0..x7). */
/** @param {string} arch @returns {bigint} */
function xcbNreg(arch) {
  if (al_equal(arch, "a64")) {
    return 8n;
  } else {
    return 6n;
  }
}

/**
 * True when every AIR-L parameter travels in a general-purpose register or extra-argument word (val, i64 or ptr),
 * so argument i >= nreg sits at extra-argument index i - nreg (FP/SIMD parameters use their own registers).
 */
/** @returns {boolean} */
function xcbGprParamsP(ps) {
  return xavListAllP(
    ((p) => {
      const ty = ((pairp(p) && pairp(tail(p))) ? xavAirTypeStr(nth(1n, p)) : "unknown");
      return (al_equal(ty, "val") || (al_equal(ty, "i64") || al_equal(ty, "ptr")));
    }),
    ps
  );
}

/**
 * Seed the entry function's arguments past the register limit into the thread-context extra-argument words
 * gs:[512 + 8 (i - nreg)], where the caller stores them (boxed) and the callee prologue reloads them.
 */
/** @param {XaiCfgMap} c @param {readonly unknown[]} avs @param {bigint} i @param {bigint} nreg @returns {XaiCfgMap} */
function xcbSeedExtraArgs(c, avs, i, nreg) {
  if ((avs === null)) {
    return c;
  } else if ((i < nreg)) {
    return xcbSeedExtraArgs(c, tail(avs), al_wrap((i + 1n)), nreg);
  } else {
    return xcbSeedExtraArgs(mapPut(c, "gs", mapPut((c.get("gs") ?? null), al_wrap((512n + al_wrap((8n * al_wrap((i - nreg)))))), head(avs))), tail(avs), al_wrap((i + 1n)), nreg);
  }
}

/**
 * Record the target architecture in a Level B context: AArch64 keys sp as register 31 and V0..V31 as 32..63;
 * x86-64 seeds top-level SysV entry alignment rsp == 8 mod 16 in "spmod".
 */
/** @param {XaiCfgMap} c @param {string} arch @returns {XaiCfgMap} */
function xcbArchCtx(c, arch) {
  if (al_equal(arch, "a64")) {
    return mapPut(mapPut(mapPut(c, "arch", "a64"), "spreg", 31n), "nregs", 64n);
  } else {
    return mapPut(mapPut(c, "arch", "x64"), "spmod", 8n);
  }
}

/** Decimal value of the digit string s from i, returning nil on 61-bit fixnum overflow so callers fail closed. */
/** @param {string} s @param {bigint} i @param {bigint} acc @returns {(bigint | null)} */
function xcbDigits(s, i, acc) {
  if ((i >= al_len(s))) {
    return acc;
  } else {
    const d = al_wrap((al_at(s, i) - 48n));
    if (((acc > 115292150460684697n) || ((acc === 115292150460684697n) && (d > 5n)))) {
      return null;
    } else {
      return xcbDigits(s, al_wrap((i + 1n)), al_wrap((al_wrap((acc * 10n)) + d)));
    }
  }
}

/** Parameter kinds for a MIR-only check: raw scalars up to the largest secret index. */
/** @param {readonly unknown[]} idxs @returns {XaiStrList} */
function xcbRawKinds(idxs) {
  const mx = xavListFold(
    ((acc, i) => {
      if ((i > acc)) {
        return i;
      } else {
        return acc;
      }
    }),
    -1n,
    idxs
  );
  return xcbRawKindsLoop(al_wrap((mx + 1n)), null);
}

/** n copies of "raw". */
/** @param {bigint} n @param {XaiStrList} acc @returns {XaiStrList} */
function xcbRawKindsLoop(n, acc) {
  if ((n <= 0n)) {
    return acc;
  } else {
    return xcbRawKindsLoop(al_wrap((n - 1n)), cons("raw", acc));
  }
}

/** Read and parse a dump file into its single top-level form: (values ok form err). */
/** @param {string} path @caps (!fs-ro !try) */
function xcbReadDump(path) {
  if ((!al_truthy(xavFileExistsP(path)))) {
    return [null, null, ("dump file not found: " + path)];
  } else {
    const rf = xaTry(
      (() => {
        return readFile(path);
      })
    );
    if ((!(vecp(rf) && al_eq(al_at(rf, 0n), sym("ok"))))) {
      return [null, null, ("cannot read " + path)];
    } else {
      const pr = xaTry(
        (() => {
          return parseLisp(al_at(rf, 1n));
        })
      );
      if ((!(vecp(pr) && al_eq(al_at(pr, 0n), sym("ok"))))) {
        return [null, null, ("parse error in " + path + ": " + al_str(al_at(pr, 1n)))];
      } else if (((al_at(pr, 1n) === null) || (!(tail(al_at(pr, 1n)) === null)))) {
        return [null, null, ("expected exactly one form in " + path)];
      } else {
        return [true, head(al_at(pr, 1n)), null];
      }
    }
  }
}

/**
 * Split a dump form into (values ok lmod mir err arch): an x86-64 (xa-air-mir-dump ...), an AArch64
 * (xa-air-a64-mir-dump ...) or a bare (air-module ...); arch is "x64" or "a64" and selects the Level B MIR model. A
 * `-v2` root (xav-mir-dump-root-info) must carry the evidence element on every entry, which is then stripped.
 */
function xcbSplitDump(form) {
  const ri = (pairp(form) ? xavMirDumpRootInfo(head(form)) : null);
  if ((!pairp(form))) {
    return [null, null, null, "dump root must be a list", "x64"];
  } else if (al_equal(xavAirId(head(form)), "air-module")) {
    return [true, form, null, null, "x64"];
  } else if ((pairp(ri) && al_equal(head(ri), "x64") && (xavListLen(form) === 6n))) {
    return [null, null, null, "rt-air-v1 requires linked-image verification with --image", "x64"];
  } else if ((pairp(ri) && al_truthy(xavMirDumpLenOkP(ri, form)))) {
    const ee = xavMirDumpEvErr(nth(1n, ri), nth(4n, form));
    if ((ee === null)) {
      return [true, nth(3n, form), xavMirDumpStripEvFns(nth(4n, form)), null, nth(0n, ri)];
    } else {
      return [null, null, null, ee, nth(0n, ri)];
    }
  } else {
    return [null, null, null, "unknown dump head (expected xa-air-mir-dump, xa-air-a64-mir-dump or air-module)", "x64"];
  }
}

/**
 * Check one spec against one parsed dump at the requested levels: (values ok-p report-lines). Runs structural AIR
 * type/dominance verification first whenever an AIR-L module is present (unless already verified by xcb-run-dump).
 */
/** @param {string} spec @param {string} tag @param {string} level @param {readonly unknown[]} declass @param {readonly unknown[]} rtTbls */
function xcbCheckForm(form, spec, tag, level, declass, rtTbls) {
  return xcbCheckFormPre(form, spec, tag, level, declass, rtTbls, null, null, null);
}

/** Core implementation of xcb-check-form; air-verified-p/air-err reuse one xav-air-verify-mod-ex run across specs of one dump. */
/** @param {string} spec @param {string} tag @param {string} level @param {readonly unknown[]} declass @param {readonly unknown[]} rtTbls @param {boolean} airVerifiedP @param {boolean} rtMode */
function xcbCheckFormPre(form, spec, tag, level, declass, rtTbls, airVerifiedP, airErr, rtMode) {
  const [oks, fname, idxs, ovr, serr] = xctParseSpec(spec);
  const [okd, lmod, mir, derr, arch] = xcbSplitDump(form);
  const [okv, verr, _nfv] = (al_truthy(airVerifiedP) ? [al_bool((airErr === null)), ((airErr === null) ? "OK" : airErr), 0n] : ((al_truthy(okd) && (!(lmod === null))) ? xavAirVerifyModEx(lmod, null, rtMode) : [true, "OK", 0n]));
  if ((oks === null)) {
    return [null, [("CT-CHECK FAIL [" + tag + "] " + spec + " error: " + serr)]];
  } else if ((okd === null)) {
    return [null, [("CT-CHECK FAIL [" + tag + "] " + spec + " error: " + derr)]];
  } else if ((okv === null)) {
    return [null, [("CT-CHECK FAIL [" + tag + "] " + spec + " error: IR-VERIFY failed: " + verr)]];
  } else if (al_truthy(xcbLevelMissing(level, lmod, mir))) {
    return [null, [("CT-CHECK FAIL [" + tag + "] " + spec + " " + xcbLevelMissing(level, lmod, mir))]];
  } else {
    const [oka, msga, va, namea] = (
  ((!(al_equal(level, "b"))) && (!(lmod === null)))
    ? xctCheckAirOpts(lmod, fname, idxs, ovr, declass, rtMode)
    : [true, "skipped", null, fname]
);
    const [okb, msgb, vb] = (
  ((!(al_equal(level, "a"))) && (!(mir === null)))
    ? xcbCheckMirOpts(lmod, mir, fname, idxs, ovr, declass, rtTbls, arch, rtMode)
    : [true, "skipped", null]
);
    const ok = (al_truthy(oka) ? okb : null);
    const head_2 = ("CT-CHECK " + (al_truthy(ok) ? "PASS" : "FAIL") + " [" + tag + "] " + spec + " levelA=" + ((!(al_equal(msga, "skipped"))) ? (al_truthy(oka) ? "pass" : "fail") : "skipped") + " levelB=" + ((!(al_equal(msgb, "skipped"))) ? (al_truthy(okb) ? "pass" : "fail") : "skipped") + " isa=" + ((mir === null) ? "none" : (al_equal(arch, "a64") ? "aarch64" : "x86-64")) + " opt=" + xcbOptOf(tag) + " fn=" + (stringp(namea) ? namea : fname) + " secret=" + xcbSecretDesc(idxs, ovr));
    return [ok, cons(
      head_2,
      xavAppendFast(
        xavAppendFast(
          (((oka === null) && (va === null)) ? [("  error: " + msga)] : xcbViolLines(va)),
          (((okb === null) && (vb === null)) ? [("  error: " + msgb)] : xcbViolLines(vb))
        ),
        (al_truthy(ok) ? null : xcbKindNote(idxs, ovr))
      )
    )];
  }
}

/** Optimization level named by a report tag: "O1" / "a64-O2" -> "-O1" / "-O2", anything else verbatim. */
/** @param {string} tag @returns {string} */
function xcbOptOf(tag) {
  if (al_truthy(xavStrContainsP(tag, "O1"))) {
    return "-O1";
  } else if (al_truthy(xavStrContainsP(tag, "O2"))) {
    return "-O2";
  } else {
    return tag;
  }
}

/** Secret parameter positions with their declared kinds, e.g. "#0:str,#2:fix" ("auto" = inferred, "struct" = field list). */
/** @param {readonly unknown[]} idxs @param {XctAmap} ovr @returns {string} */
function xcbSecretDesc(idxs, ovr) {
  if ((idxs === null)) {
    return "none";
  } else {
    return stringJoin(
      reverse(
        xavListFold(
          ((acc, i) => {
            const k = (ovr.get(i) ?? null);
            return cons(("#" + al_str(i) + ":" + ((k === null) ? "auto" : (stringp(k) ? k : "struct"))), acc);
          }),
          null,
          idxs
        )
      ),
      ","
    );
  }
}

/**
 * Note for a failing report whose secret parameters carry no kind suffix: a dynamic type guard on such a parameter is
 * itself checked as a secret branch.
 */
/** @param {readonly unknown[]} idxs @param {XctAmap} ovr @returns {XaiStrList} */
function xcbKindNote(idxs, ovr) {
  if (al_truthy(xavListAnyP(
    ((i) => {
      return al_bool(((ovr.get(i) ?? null) === null));
    }),
    idxs
  ))) {
    return ["  note: a secret index without a kind suffix keeps its dynamic type guard; declare x (fixnum), s (string), v/n (i64-vec) or [..] (struct) when the type is fixed"];
  } else {
    return null;
  }
}

/** Fail-closed level guard: the error text when a requested level has no input in the dump (zero levels would run), else nil. */
/** @param {string} level */
function xcbLevelMissing(level, lmod, mir) {
  if ((al_equal(level, "a") && (lmod === null))) {
    return "error: --ct-level a requested but the dump has no AIR-L module";
  } else if ((al_equal(level, "b") && (mir === null))) {
    return "error: --ct-level b requested but the dump has no MIR";
  } else if (((lmod === null) && (mir === null))) {
    return "error: the dump has neither AIR-L nor MIR, so no CT level can run";
  } else {
    return null;
  }
}

/** Report lines of violations: each "  violation: <msg>" line is followed by its class and remediation hint. */
/** @param {readonly unknown[]} vs @returns {XaiStrList} */
function xcbViolLines(vs) {
  return reverse(
    xavListFold(
      ((acc, v) => {
        const [cls, hint] = xcbViolClass(v);
        return cons(("    class: " + cls + "; hint: " + hint), cons(("  violation: " + v), acc));
      }),
      null,
      vs
    )
  );
}

/** True when msg contains any of the needles. */
/** @param {string} msg @param {XaiStrList} needles @returns {boolean} */
function xcbHasAny(msg, needles) {
  return xavListAnyP(
    ((n) => {
      return xavStrContainsP(msg, n);
    }),
    needles
  );
}

/**
 * Violation class and one-line remediation hint of a violation message: (values class hint). Order matters: the
 * more specific sinks are tested before the generic branch and memory patterns.
 */
/** @param {string} m */
function xcbViolClass(m) {
  if (al_truthy(xcbHasAny(m, ["floating-point"]))) {
    return ["secret floating-point operand", "keep secrets in integer limbs; floating-point latency can depend on the data"];
  } else if (al_truthy(xcbHasAny(m, ["variable shift"]))) {
    return ["secret variable shift", "shift by public amounts only, or compute every candidate shift and mask-select the result"];
  } else if (al_truthy(xcbHasAny(m, ["variable-latency"]))) {
    return ["secret division", "avoid div/rem on secrets: use Barrett/Montgomery reduction or multiply by a public precomputed inverse"];
  } else if (al_truthy(xcbHasAny(m, ["allocation size", "capacity", "length passed to", "allocation length"]))) {
    return ["secret alloc length", "allocate a public (maximum) length and mask the payload; lengths must not depend on secrets"];
  } else if (al_truthy(xcbHasAny(m, ["secret branch", "secret switch", "secret target register"]))) {
    return ["secret branch", ("replace the secret branch with a masked select (fxand/fxxor with a 0/-1 mask) or compare with bytes-ct-eq / ct-eq;" + " if it only builds the returned verdict, pass --ct-declassify <fn>")];
  } else if (al_truthy(xcbHasAny(m, [
    "secret index",
    "secret base address",
    "secret address offset",
    "table lookup",
    "secret pointer",
    "pointer passed to"
  ]))) {
    return ["secret memory index", "scan the whole table and mask-select the entry instead of indexing memory with a secret"];
  } else if (al_truthy(xcbHasAny(m, ["passed to trap"]))) {
    return ["secret type-guard trap", "declare the secret parameter's kind in the spec (x, s, v, n or [..]) so its type guard is proven"];
  } else if (al_truthy(xcbHasAny(m, ["unaudited runtime helper", "non-CT-summarized"]))) {
    return ["unaudited call", "pass only public values to this builtin or helper, or use a constant-time alternative"];
  } else if (al_truthy(xcbHasAny(m, ["thread control block"]))) {
    return ["secret runtime-state store", "keep secrets out of runtime thread state; return them as ordinary values"];
  } else if (al_truthy(xcbHasAny(m, ["fail closed", "unmodeled", "malformed", "unknown", "mismatch", "not found", "converge"]))) {
    return ["unmodeled (fail closed)", "the verifier cannot model this code; simplify it or check a smaller function"];
  } else {
    return ["constant-time violation", "remove the dependency of timing on secret data"];
  }
}

/** Run every spec against one dump file (`rt-mode` permits privileged runtime AIR/MIR); returns `(pair passed failed)`. */
/** @param {string} path @param {readonly unknown[]} specs @param {string} tag @param {string} level @param {readonly unknown[]} declass @param {readonly unknown[]} rtTbls @param {boolean} rtMode @caps (!io !fs-ro !try) */
function xcbRunDumpOpts(path, specs, tag, level, declass, rtTbls, rtMode) {
  const [ok, form, err] = xcbReadDump(path);
  if ((ok === null)) {
    print(("CT-CHECK FAIL [" + tag + "] " + err));
    return cons(0n, 1n);
  } else {
    const [okd, lmod, _mir, _derr, _arch] = xcbSplitDump(form);
    const [okv, verr, _nfv] = (
  (al_truthy(okd) && (!(lmod === null)))
    ? xavAirVerifyModEx(lmod, null, rtMode)
    : [true, "OK", 0n]
);
    const aerr = (al_truthy(okv) ? null : verr);
    return xavListFold(
      ((acc, spec) => {
        const [okc, lines] = xcbCheckFormPre(form, spec, tag, level, declass, rtTbls, true, aerr, rtMode);
        xavListFold(
          ((a, l) => {
            print(l);
            return a;
          }),
          null,
          lines
        );
        if (al_truthy(okc)) {
          return cons(al_wrap((head(acc) + 1n)), tail(acc));
        } else {
          return cons(head(acc), al_wrap((tail(acc) + 1n)));
        }
      }),
      cons(0n, 0n),
      specs
    );
  }
}

/** Run every spec against one unprivileged dump file; returns (pair passed failed) report counts. */
/** @param {string} path @param {readonly unknown[]} specs @param {string} tag @param {string} level @param {readonly unknown[]} declass @param {readonly unknown[]} rtTbls @caps (!io !fs-ro !try) */
function xcbRunDump(path, specs, tag, level, declass, rtTbls) {
  return xcbRunDumpOpts(path, specs, tag, level, declass, rtTbls, null);
}

/**
 * CT mode over a source file: dump -O1 and -O2 AIR-L/MIR with the compiler, then check both: (pair passed failed).
 * With a64-p the dumps carry post-RA AArch64 MIR and the report tags are a64-O1 / a64-O2.
 */
/** @param {string} comp @param {string} src @param {string} td @param {readonly unknown[]} specs @param {string} level @param {readonly unknown[]} declass @param {boolean} a64P @caps (!io !fs-ro !exec !try) */
function xcbRunFile(comp, src, td, specs, level, declass, a64P) {
  const rtTbls = xavMakeRtTables();
  const pre = (al_truthy(a64P) ? "a64-" : "");
  const t1 = (pre + "O1");
  const t2 = (pre + "O2");
  const p1 = xavPathJoin(td, (pre + "ct_o1.airdump"));
  const p2 = xavPathJoin(td, (pre + "ct_o2.airdump"));
  const [ok1, m1] = xavRunCmd(
  [
    comp,
    "--call",
    (al_truthy(a64P) ? "xa-dump-air-a64-mir-to" : "xa-dump-air-mir-to"),
    "--aln-file-arg",
    src,
    "--arg",
    p1
  ],
  ("dump-air " + t1)
);
  if ((ok1 === null)) {
    print(("CT-CHECK FAIL [" + t1 + "] " + m1));
    return cons(0n, 1n);
  } else {
    const [ok2, m2] = xavRunCmd(
  [
    comp,
    "--call",
    (al_truthy(a64P) ? "xa-dump-air-a64-mir-o2-to" : "xa-dump-air-mir-o2-to"),
    "--aln-file-arg",
    src,
    "--arg",
    p2
  ],
  ("dump-air " + t2)
);
    if ((ok2 === null)) {
      print(("CT-CHECK FAIL [" + t2 + "] " + m2));
      return cons(0n, 1n);
    } else {
      const r1 = xcbRunDump(p1, specs, t1, level, declass, rtTbls);
      const r2 = xcbRunDump(p2, specs, t2, level, declass, rtTbls);
      return cons(al_wrap((head(r1) + head(r2))), al_wrap((tail(r1) + tail(r2))));
    }
  }
}

