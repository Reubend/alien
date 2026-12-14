// [Alien pure view (js) | 193 fns, 0 structs | 0 effectful]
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
function al_sub(s, i, j) { // sub: byte-string slice. APPROXIMATE: a cut inside a multi-byte character decodes to U+FFFD (JS strings cannot hold raw bytes)
  if (typeof s !== "string") return s.slice(al_idx(i), al_idx(j));
  return new TextDecoder().decode(al_bytes(s).slice(al_idx(i), al_idx(j)));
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
function al_int(x) { // int: integers unchanged, f64 truncated toward zero, strings parsed leniently (leading space/tab/CR/LF skipped; "12abc" -> 12, "abc" -> 0)
  if (typeof x === "bigint") return x;
  if (typeof x === "number") { if (!Number.isFinite(x)) throw new RangeError("int of a non-finite float"); return BigInt(Math.trunc(x)); }
  if (typeof x === "string") { const m = /^[ \t\n\r]*([+-]?[0-9]+)/.exec(x); return m ? BigInt(m[1]) : 0n; }
  throw new TypeError("int: unsupported operand");
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Key of AIR position `(bid, idx)`. */
// local
/** @param {bigint} bid @param {bigint} idx @returns {bigint} */
function xavA64CspPk(bid, idx) {
  return al_wrap((al_wrap((al_wrap((bid + 1n)) * 65536n)) + al_wrap((idx + 1n))));
}

/**
 * True when `call.clo` instruction `pi` (val-ty `vt`) takes the two-path lowering of xa-be-a64-emit-call-clo-ex: at
 * most 8 arguments after the closure, at most one destination and only GPR arguments.
 */
// local
/** @param {readonly unknown[]} pi @param {ReadonlyMap<unknown, unknown>} vt @returns {boolean} */
function xavA64CspCloTwoP(pi, vt) {
  const args = (pairp(nth(2n, pi)) ? tail(nth(2n, pi)) : null);
  return (
    (xavListLen(args) <= 8n)
      ? (
        (xavListLen(nth(0n, pi)) <= 1n)
          ? xavListFold(
            ((ok, a) => {
              return (
                al_truthy(ok)
                  ? (() => {
                    const ty = (symbolp(a) ? al_map_get_or(vt, al_str(a), "val") : "val");
                    return al_bool((!(al_truthy(member(ty, ["f64", "f32", "vec"])))));
                  })()
                  : null
              );
            }),
            true,
            args
          )
          : null
      )
      : null
  );
}

/** Expected hot path of AIR instruction `pi`: "fast" for a two-path `call.clo`, else "main". */
// local
/** @param {unknown} pi @param {ReadonlyMap<unknown, unknown>} vt @returns {string} */
function xavA64CspHotPath(pi, vt) {
  if ((pairp(pi) && al_equal(nth(1n, pi), "call.clo") && al_truthy(xavA64CspCloTwoP(pi, vt)))) {
    return "fast";
  } else {
    return "main";
  }
}

/** Total number of AIR positions (instructions and terminators) of `af`. */
// local
/** @param {readonly unknown[]} af @returns {bigint} */
function xavA64CspNpos(af) {
  return xavListFold(
    ((acc, b) => {
      return al_wrap((acc + al_wrap((al_len(al_at(b, 6n)) + 1n))));
    }),
    0n,
    al_at(af, 1n)
  );
}

/**
 * Walk of A-CSP-0 over the imap entries `es` in order: `(values err S0 hot-map cold-map)`. The ranges are contiguous from
 * the first start to `n` (hot, cold and duplicate ranges may interleave: a pass can place out-of-line code between hot
 * blocks or copy a block's code elsewhere); each AIR position has one hot range on its lowering's hot path, each
 * block's hot ranges come in instruction order from 0 to its terminator as one group among the hot ranges, each cold
 * range has an owner with a hot range (or the prologue, `(-1 -1)`), at most one per owner, on `slow` exactly for a
 * two-path `call.clo`, and any number of duplicate ranges may name a hot position (xav-a64-csp-dup-ent-err; `dg` maps
 * `(bid . K)` to the next position of copy `K`). `cur` is
 * `(bid . next-idx)` of the open hot block, `seen` the finished blocks; the duplicate ranges are kept in the cold map
 * under xav-a64-csp-dup-key.
 */
// local
/** @param {readonly unknown[]} es @param {readonly unknown[]} af @param {bigint} n @param {unknown} cur @param {ReadonlyMap<unknown, unknown>} seen @param {bigint} s0 @param {bigint} pe @param {ReadonlyMap<unknown, unknown>} hm @param {ReadonlyMap<unknown, unknown>} cm @param {bigint} k @param {ReadonlyMap<unknown, unknown>} dg @returns {[(string | null), bigint, ReadonlyMap<unknown, unknown>, ReadonlyMap<unknown, unknown>]} */
function xavA64CspImapWalk(es, af, n, cur, seen, s0, pe, hm, cm, k, dg) {
  if ((es === null)) {
    if ((!(pe === n))) {
      return ["imap ranges do not reach the end of the function", s0, hm, cm];
    } else if ((!(k === xavA64CspNpos(af)))) {
      return ["imap does not hold one hot range per AIR instruction", s0, hm, cm];
    } else if ((pairp(cur) &&
      (!(tail(cur) === al_wrap((al_len(al_at(al_at(al_at(af, 10n), head(cur)), 6n)) + 1n)))))) {
      return [("imap block " + al_str(head(cur)) + " ends before its terminator"), s0, hm, cm];
    } else {
      return xavA64CspColdOwnersErr(af, hm, cm, s0);
    }
  } else {
    const e = head(es);
    const path = xavA64CspPath(nth(2n, e));
    const cold = (al_equal(path, "slow") || al_equal(path, "rt-cold"));
    const dup = al_equal(path, "dup");
    const pro = al_equal(path, "pro");
    const err = ((!((nth(3n, e) <= nth(4n, e)) && (nth(4n, e) <= n))) ? ("imap range out of order: " + al_str(e)) : (((pe >= 0n) && (!(nth(3n, e) === pe))) ? ("imap ranges leave a gap or overlap at " + al_str(e)) : (al_truthy(cold) ? xavA64CspColdEntErr(af, e, cm) : (al_truthy(dup) ? xavA64CspDupEntErr(af, e, dg) : (al_truthy(pro) ? (
      ((nth(0n, e) === -1n) && (nth(1n, e) === -1n) && (nth(3n, e) < nth(4n, e)))
        ? null
        : ("malformed imap prologue range: " + al_str(e))
    ) : xavA64CspHotEntErr(af, e, cur, seen))))));
    if ((!(err === null))) {
      return [err, s0, hm, cm];
    } else if (al_truthy(pro)) {
      return xavA64CspImapWalk(tail(es), af, n, cur, seen, ((s0 < 0n) ? nth(3n, e) : s0), nth(4n, e), hm, mapPut(cm, al_wrap((-1099511627776n - nth(3n, e))), [nth(3n, e), nth(4n, e)]), k, dg);
    } else if (al_truthy(cold)) {
      return xavA64CspImapWalk(tail(es), af, n, cur, seen, ((s0 < 0n) ? nth(3n, e) : s0), nth(4n, e), hm, (() => {
        const ck = (
          ((nth(0n, e) === -1n) && (nth(1n, e) === -1n))
            ? al_wrap((-2199023255552n - nth(3n, e)))
            : xavA64CspPk(nth(0n, e), nth(1n, e))
        );
        return mapPut(cm, ck, [nth(3n, e), nth(4n, e), nth(2n, e)]);
      })(), k, dg);
    } else if (al_truthy(dup)) {
      return xavA64CspImapWalk(tail(es), af, n, cur, seen, ((s0 < 0n) ? nth(3n, e) : s0), nth(4n, e), hm, (() => {
        const dk = xavA64CspDupKey(nth(0n, e), nth(1n, e));
        return mapPut(cm, dk, cons([nth(3n, e), nth(4n, e), nth(1n, nth(2n, e))], al_map_get_or(cm, dk, null)));
      })(), k, mapPut(dg, cons(nth(0n, e), nth(1n, nth(2n, e))), al_wrap((nth(1n, e) + 1n))));
    } else {
      const newb = (al_bool((cur === null)) || al_bool((!(head(cur) === nth(0n, e)))));
      return xavA64CspImapWalk(tail(es), af, n, cons(nth(0n, e), al_wrap((nth(1n, e) + 1n))), ((al_truthy(newb) && pairp(cur)) ? mapPut(seen, head(cur), true) : seen), ((s0 < 0n) ? nth(3n, e) : s0), nth(4n, e), mapPut(hm, xavA64CspPk(nth(0n, e), nth(1n, e)), [nth(3n, e), nth(4n, e), nth(2n, e)]), cm, al_wrap((k + 1n)), dg);
    }
  }
}

/** Cold-map key of the duplicate ranges `((s e K) ...)` of AIR position `(bid, idx)` (negative: no cold range key). */
// local
/** @param {bigint} bid @param {bigint} idx @returns {bigint} */
function xavA64CspDupKey(bid, idx) {
  return al_wrap((-1n - xavA64CspPk(bid, idx)));
}

/**
 * Diagnostic for the duplicate imap entry `e` = `(bid idx (dup K) s e)`, or nil: an AIR position on the lowering's
 * `main` hot path (no two-path `call.clo`). A duplicate carries no call (xav-a64-csp-dup-call-err) and no def anchor
 * (its owner path `dup` matches none), so its code only moves and computes words; the edges leaving it rename like its
 * position's (xav-a64-csp-edge-ren).
 */
// local
/** @param {readonly unknown[]} af @param {readonly unknown[]} e @param {ReadonlyMap<unknown, unknown>} dg @returns {(string | null)} */
function xavA64CspDupEntErr(af, e, dg) {
  const pi = xavA64CspAirIns(af, nth(0n, e), nth(1n, e));
  if ((pi === null)) {
    return ("imap names no AIR instruction: " + al_str(e));
  } else if ((!(al_equal(xavA64CspHotPath(pi, al_at(af, 3n)), "main")))) {
    return ("imap duplicate of a two-path instruction: " + al_str(e));
  } else {
    return null;
  }
}

/** Diagnostic for the hot imap entry `e` under the open block `cur` and the finished blocks `seen`, or nil. */
// local
/** @param {readonly unknown[]} af @param {readonly unknown[]} e @param {ReadonlyMap<unknown, unknown>} seen @returns {(string | null)} */
function xavA64CspHotEntErr(af, e, cur, seen) {
  const bid = nth(0n, e);
  const idx = nth(1n, e);
  const pi = xavA64CspAirIns(af, bid, idx);
  const newb = (al_bool((cur === null)) || al_bool((!(head(cur) === bid))));
  if ((pi === null)) {
    return ("imap names no AIR instruction: " + al_str(e));
  } else if ((!(al_equal(xavA64CspPath(nth(2n, e)), xavA64CspHotPath(pi, al_at(af, 3n)))))) {
    return ("imap hot path of " + al_str(e) + " is not the lowering path of " + nth(1n, pi));
  } else if ((al_truthy(newb) &&
    pairp(cur) &&
    (!(tail(cur) === al_wrap((al_len(al_at(al_at(al_at(af, 10n), head(cur)), 6n)) + 1n)))))) {
    return ("imap block " + al_str(head(cur)) + " ends before its terminator");
  } else if ((al_truthy(newb) && seen.has(bid))) {
    return ("imap block " + al_str(bid) + " is not contiguous");
  } else if ((!(idx === (al_truthy(newb) ? 0n : tail(cur))))) {
    return ("imap ranges of block " + al_str(bid) + " are not in AIR order at " + al_str(e));
  } else {
    return null;
  }
}

/**
 * Diagnostic for the cold imap entry `e` (cold ranges so far `cm`), or nil: a non-empty range, at most one per owner, on
 * the `slow` path exactly for a two-path `call.clo`.
 */
// local
/** @param {readonly unknown[]} af @param {readonly unknown[]} e @param {ReadonlyMap<unknown, unknown>} cm @returns {(string | null)} */
function xavA64CspColdEntErr(af, e, cm) {
  const pi = xavA64CspAirIns(af, nth(0n, e), nth(1n, e));
  const two = (
    pairp(pi)
      ? (al_equal(nth(1n, pi), "call.clo") ? xavA64CspCloTwoP(pi, al_at(af, 3n)) : null)
      : null
  );
  if ((!(nth(3n, e) < nth(4n, e)))) {
    return ("imap cold range is empty: " + al_str(e));
  } else if (((!((nth(0n, e) === -1n) && (nth(1n, e) === -1n))) &&
    cm.has(xavA64CspPk(nth(0n, e), nth(1n, e))))) {
    return ("imap owner has two cold ranges: " + al_str(e));
  } else if ((!(al_eq(al_equal(xavA64CspPath(nth(2n, e)), "slow"), two)))) {
    return ("imap cold path of " + al_str(e) + " does not match its lowering");
  } else {
    return null;
  }
}

/** Final A-CSP-0 walk result: every cold range's owner has a hot range (or is the prologue). */
// local
/** @param {readonly unknown[]} af @param {ReadonlyMap<unknown, unknown>} hm @param {ReadonlyMap<unknown, unknown>} cm @param {bigint} s0 @returns {[(string | null), bigint, ReadonlyMap<unknown, unknown>, ReadonlyMap<unknown, unknown>]} */
function xavA64CspColdOwnersErr(af, hm, cm, s0) {
  const bad = al_map_fold(((acc, key, r) => {
    if (((!(acc === null)) || (key < 0n) || hm.has(key) || (key === xavA64CspPk(-1n, -1n)))) {
      return acc;
    } else {
      return ("imap cold range has no owner: " + al_str(r));
    }
  }), null, cm);
  return [bad, s0, hm, cm];
}

/** Map `label -> defining index` of `v`. */
// local
/** @param {readonly unknown[]} v @param {bigint} i @param {bigint} n @param {ReadonlyMap<unknown, unknown>} m @returns {ReadonlyMap<unknown, unknown>} */
function xavA64CspLblMap(v, i, n, m) {
  if ((i >= n)) {
    return m;
  } else if (al_eq(head(al_at(v, i)), sym("lbl"))) {
    return xavA64CspLblMap(v, al_wrap((i + 1n)), n, mapPut(m, xavI1(al_at(v, i)), i));
  } else {
    return xavA64CspLblMap(v, al_wrap((i + 1n)), n, m);
  }
}

/**
 * Diagnostic for a cold range `(s e)` of owner hot range `(hs he)`: its first instruction is a label targeted from the
 * owner's hot range and from nowhere outside the two ranges, and it ends in `b` back into the owner's hot range (or a
 * direct AIR successor block of its owner when jump-threading folded a trivial jump), or in a noreturn trap (`brk #0`),
 * or (`falls-p`) falls through into a duplicate of code after its owner.
 * True when v[j, e) contains only straight-line non-branching non-label ops (and calls only to noreturn traps).
 */
// local
/** @param {readonly unknown[]} v @param {bigint} j @param {bigint} e @returns {boolean} */
function xavA64CspPureTrapP(v, j, e) {
  if ((j >= e)) {
    return true;
  } else {
    const ins = al_at(v, j);
    if ((al_eq(head(ins), sym("lbl")) ||
      al_eq(head(ins), sym("ret")) ||
      al_eq(head(ins), sym("br")) ||
      al_eq(head(ins), sym("blr")) ||
      al_truthy(xavA64CspBrP(ins)))) {
      return null;
    } else if ((al_eq(head(ins), sym("bl")) && (!al_truthy(xavA64TrapLblP(xavI1(ins)))))) {
      return null;
    } else {
      return xavA64CspPureTrapP(v, al_wrap((j + 1n)), e);
    }
  }
}

// local
/** @param {readonly unknown[]} af @param {readonly unknown[]} v @param {bigint} s @param {bigint} e @param {bigint} hs @param {bigint} he @param {ReadonlyMap<unknown, unknown>} lm @param {boolean} fallsP @param {bigint} ok @param {ReadonlyMap<unknown, unknown>} hm @returns {(string | null)} */
function xavA64CspColdShapeErr(af, v, s, e, hs, he, lm, fallsP, ok, hm) {
  const l0 = al_at(v, s);
  const lbl = (al_eq(head(l0), sym("lbl")) ? xavI1(l0) : null);
  const last = al_at(v, al_wrap((e - 1n)));
  const tgt = xavA64CspBrTgt(last);
  const ti = ((tgt === null) ? -1n : al_map_get_or(lm, tgt, -1n));
  const refs = xavA64CspLblRefs(v, 0n, al_len(v), lbl, null);
  if ((lbl === null)) {
    return ("@" + al_str(s) + ": cold range does not begin with a label");
  } else if ((!(al_truthy(xavListFold(
    ((acc, j) => {
      return (al_truthy(acc) ? acc : (al_bool((j >= hs)) && al_bool((j < he))));
    }),
    null,
    refs
  ))))) {
    return ("@" + al_str(s) + ": cold range is not entered from its owner's hot range");
  } else if (((!(al_eq(head(last), sym("brk")) &&
      (al_wrap((e - s)) <= 7n) &&
      al_truthy(xavA64CspPureTrapP(v, al_wrap((s + 1n)), al_wrap((e - 1n)))))) &&
    (!(al_truthy(xavListFold(
      ((ok2, j) => {
        return (
          al_truthy(ok2)
            ? ((al_bool((j >= hs)) && al_bool((j < he))) || (al_bool((j >= s)) && al_bool((j < e))))
            : null
        );
      }),
      true,
      refs
    )))))) {
    return ("@" + al_str(s) + ": cold range is entered from outside its owner");
  } else if (al_eq(head(last), sym("brk"))) {
    return null;
  } else if ((al_truthy(member(head(last), [sym("b"), sym("b-far")])) && (ti >= hs) && (ti < he))) {
    return null;
  } else if ((al_truthy(member(head(last), [sym("b"), sym("b-far")])) &&
    (ti >= 0n) &&
    al_truthy(xavA64CspColdRejoinSuccP(af, v, hm, ti, ok)))) {
    return null;
  } else if ((al_truthy(fallsP) && (!al_truthy(xavA64CspBrP(last))))) {
    return null;
  } else {
    return ("@" + al_str(al_wrap((e - 1n))) + ": cold range neither rejoins its owner's hot range nor ends in a noreturn trap");
  }
}

/**
 * True when branch target index `ti` is at the start (ignoring leading labels) of a direct AIR successor block of the
 * owner block encoded in `ok`.
 */
// local
/** @param {readonly unknown[]} af @param {readonly unknown[]} v @param {ReadonlyMap<unknown, unknown>} hm @param {bigint} ti @param {bigint} ok @returns {boolean} */
function xavA64CspColdRejoinSuccP(af, v, hm, ti, ok) {
  const ob = al_wrap(((ok >> 16n) - 1n));
  if (((ob < 0n) || (ob >= al_at(af, 6n)))) {
    return null;
  } else {
    return xavListFold(
      ((hit, e) => {
        if (al_truthy(hit)) {
          return true;
        } else {
          const h = al_map_get_or(hm, xavA64CspPk(head(e), 0n), null);
          return (
            pairp(h)
              ? ((ti >= nth(0n, h)) ? ((ti <= nth(1n, h)) ? xavA64CspNocodeP(v, nth(0n, h), ti) : null) : null)
              : null
          );
        }
      }),
      null,
      al_at(al_at(af, 7n), ob)
    );
  }
}

/**
 * Diagnostic for a prologue-owned cold range v[s, e) (stack-guard, fuel and shrink-wrap stub code), or nil: it holds
 * no call other than a noreturn trap.
 */
// local
/** @param {readonly unknown[]} v @param {bigint} s @param {bigint} e @returns {(string | null)} */
function xavA64CspStubErr(v, s, e) {
  if ((s >= e)) {
    return null;
  } else if ((al_truthy(member(head(al_at(v, s)), [sym("bl"), sym("blr")])) &&
    (!(al_truthy(xavA64CspNoreturnP(xavI1(al_at(v, s)))) &&
      (al_wrap((s + 1n)) < e) &&
      al_eq(head(al_at(v, al_wrap((s + 1n)))), sym("brk")))))) {
    return ("@" + al_str(s) + ": call in a prologue-owned cold range");
  } else {
    return xavA64CspStubErr(v, al_wrap((s + 1n)), e);
  }
}

/** Indices of the branches of v[i, n) targeting `lbl`, on `acc`. */
// local
/** @param {readonly unknown[]} v @param {bigint} i @param {bigint} n @param {unknown} lbl @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavA64CspLblRefs(v, i, n, lbl, acc) {
  if (((i >= n) || (lbl === null))) {
    return acc;
  } else if (al_equal(xavA64CspBrTgt(al_at(v, i)), lbl)) {
    return xavA64CspLblRefs(v, al_wrap((i + 1n)), n, lbl, cons(i, acc));
  } else {
    return xavA64CspLblRefs(v, al_wrap((i + 1n)), n, lbl, acc);
  }
}

/**
 * Owner vector of `n` instructions: `(vec bid idx path cold-p)` for every index of a hot, cold or duplicate range, nil in
 * the prologue region and a `(pro)` range.
 */
// local
/** @param {readonly unknown[]} es @param {bigint} n @returns {readonly unknown[]} */
function xavA64CspOwners(es, n) {
  return xavA64CspRangeVec(reverse(
    xavListFold(
      ((a, e) => {
        return cons(
          [
            nth(3n, e),
            nth(4n, e),
            (
              al_equal(xavA64CspPath(nth(2n, e)), "pro")
                ? null
                : [
                  nth(0n, e),
                  nth(1n, e),
                  xavA64CspPath(nth(2n, e)),
                  member(xavA64CspPath(nth(2n, e)), ["slow", "rt-cold"])
                ]
            )
          ],
          a
        );
      }),
      null,
      es
    )
  ), n);
}

/** `k` nils on `acc`. */
// local
/** @param {bigint} k @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavA64CspNils(k, acc) {
  if ((k <= 0n)) {
    return acc;
  } else {
    return xavA64CspNils(al_wrap((k - 1n)), cons(null, acc));
  }
}

/**
 * Vector of `n` entries holding `o` at every index of each `(s e o)` of the ascending disjoint ranges `rs`, nil
 * elsewhere (built as one list, linear in `n`).
 */
// local
/** @param {readonly unknown[]} rs @param {bigint} n @returns {readonly unknown[]} */
function xavA64CspRangeVec(rs, n) {
  return vec(...(xavA64CspRangeList(reverse(rs), n, null)));
}

/** Entries [0, p) of xav-a64-csp-range-vec for the descending ranges `rs`, onto `acc`. */
// local
/** @param {readonly unknown[]} rs @param {bigint} p @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavA64CspRangeList(rs, p, acc) {
  if ((rs === null)) {
    return xavA64CspReps(al_wrap((p - 0n)), null, acc);
  } else {
    const r = head(rs);
    const s = nth(0n, r);
    const e = ((nth(1n, r) < p) ? nth(1n, r) : p);
    return xavA64CspRangeList(tail(rs), ((s < p) ? s : p), xavA64CspReps(al_wrap((e - ((s < e) ? s : e))), nth(2n, r), xavA64CspReps(al_wrap((p - e)), null, acc)));
  }
}

/** `k` copies of `x` on `acc`. */
// local
/** @param {bigint} k @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavA64CspReps(k, x, acc) {
  if ((k <= 0n)) {
    return acc;
  } else {
    return xavA64CspReps(al_wrap((k - 1n)), x, cons(x, acc));
  }
}

/**
 * A-CSP-0 imap check of entry ranges `es` against `af`: `(values err bind)` with
 * `bind = (vec owners hot-map cold-map S0 H)` (S0 the body start, H the hot end).
 */
// local
/** @param {readonly unknown[]} es @param {readonly unknown[]} af @param {readonly unknown[]} v @returns {[(string | null), unknown]} */
function xavA64CspImapCheck(es, af, v) {
  const n = al_len(v);
  const [e1, s0, hm, cm0] = xavA64CspImapWalk(es, af, n, null, new Map(), -1n, -1n, new Map(), new Map(), 0n, new Map());
  if ((!(e1 === null))) {
    return [e1, null];
  } else {
    const cm = al_map_fold(((m, k, r) => {
      if (((k < 0n) && (k > -2199023255552n))) {
        return m;
      } else {
        return mapPut(m, k, r);
      }
    }), new Map(), cm0);
    const dm = al_map_fold(((m, k, r) => {
      if (((k < 0n) && (k > -1099511627776n))) {
        return mapPut(m, al_wrap((-1n - k)), r);
      } else {
        return m;
      }
    }), new Map(), cm0);
    const pm = xavA64CspProMap(v, 0n, n, null, -1n, -1n);
    const e5 = al_map_fold(((acc, k, r) => {
      if (((!(acc === null)) || (k > -1099511627776n) || (k <= -2199023255552n))) {
        return acc;
      } else {
        return xavA64CspProRngErr(v, pm, nth(0n, r), nth(1n, r));
      }
    }), null, cm0);
    const ds = al_map_fold(((m, k, rs) => {
      return xavListFold(
        ((m2, r) => {
          return mapPut(m2, nth(0n, r), k);
        }),
        m,
        rs
      );
    }), new Map(), dm);
    const lm = xavA64CspLblMap(v, 0n, n, new Map());
    const e3 = al_map_fold(((acc, k, r) => {
      if ((!(acc === null))) {
        return acc;
      } else if (((k <= -2199023255552n) || (k === xavA64CspPk(-1n, -1n)))) {
        return xavA64CspStubErr(v, nth(0n, r), nth(1n, r));
      } else {
        const hr = al_map_get_or(hm, k, [0n, s0, "main"]);
        return xavA64CspColdShapeErr(af, v, nth(0n, r), nth(1n, r), nth(0n, hr), nth(1n, hr), lm, xavA64CspDupFallsP(af, ds, nth(1n, r), k), k, hm);
      }
    }), null, cm);
    const e4 = al_map_fold(((acc, k, rs) => {
      if ((acc === null)) {
        return xavListFold(
          ((a, r) => {
            if ((!(a === null))) {
              return a;
            } else if (al_truthy(xavA64CspDupCallErr(v, nth(0n, r), nth(1n, r)))) {
              return xavA64CspDupCallErr(v, nth(0n, r), nth(1n, r));
            } else {
              return xavA64CspDupShapeErr(v, nth(0n, r), nth(1n, r), al_map_get_or(hm, k, null));
            }
          }),
          null,
          rs
        );
      } else {
        return acc;
      }
    }), null, dm);
    if ((!(e5 === null))) {
      return [e5, null];
    } else if ((!(e3 === null))) {
      return [e3, null];
    } else if ((!(e4 === null))) {
      return [e4, null];
    } else if (al_truthy(al_map_fold(((acc, k, r) => {
      return (al_truthy(acc) ? acc : (al_equal(xavA64CspPath(nth(2n, r)), "fast") && al_bool((!cm.has(k)))));
    }), null, hm))) {
      return ["imap: a two-path call.clo has no slow cold range", null];
    } else {
      return [null, [xavA64CspOwners(es, n), hm, cm, s0, n, dm]];
    }
  }
}

/**
 * Diagnostic for a `(pro)` range v[s, e), or nil: code of no AIR owner (the frame push of a shrink-wrapped path into
 * the body, glue a pass placed in a shrink-wrapped prefix) holding no call. It binds no def anchor and renames on no
 * edge (its values are fresh words), while every token rule (stores, clobbers, frame words) still checks it.
 */
// local
/** @param {readonly unknown[]} v @param {readonly unknown[]} pm @param {bigint} s @param {bigint} e @returns {(string | null)} */
function xavA64CspProRngErr(v, pm, s, e) {
  if (al_truthy(xavA64CspProRngOkP(v, s, e))) {
    return null;
  } else {
    return ("@" + al_str(s) + ": imap prologue range holds a call");
  }
}

/** True when v[j, e) holds no call. */
// local
/** @param {readonly unknown[]} v @param {bigint} j @param {bigint} e @returns {boolean} */
function xavA64CspProRngOkP(v, j, e) {
  if ((j >= e)) {
    return true;
  } else if (al_truthy(member(head(al_at(v, j)), [sym("bl"), sym("blr")]))) {
    return null;
  } else {
    return xavA64CspProRngOkP(v, al_wrap((j + 1n)), e);
  }
}

/**
 * True when index `e` (the end of a cold range of owner key `ok`) starts a duplicate range (`ds`: start -> position key)
 * of a later position of the owner's block or of a direct AIR successor block of the owner's block.
 */
// local
/** @param {readonly unknown[]} af @param {ReadonlyMap<unknown, unknown>} ds @param {bigint} e @param {bigint} ok @returns {boolean} */
function xavA64CspDupFallsP(af, ds, e, ok) {
  const dk = al_map_get_or(ds, e, -1n);
  if ((dk < 0n)) {
    return null;
  } else {
    const ob = al_wrap(((ok >> 16n) - 1n));
    const db = al_wrap(((dk >> 16n) - 1n));
    return (
      (al_bool((db === ob)) && al_bool(((dk & 65535n) > (ok & 65535n)))) ||
      (
        al_bool((ob >= 0n)) &&
        (al_bool((ob < al_at(af, 6n))) && pairp(xavA64CspAlist(db, al_at(al_at(af, 7n), ob))))
      )
    );
  }
}

/**
 * Diagnostic for the duplicate range v[s, e) of a position with hot range `h` = `(hs he path)`, or nil: its
 * instructions but labels, branches and register moves have, in order, the opcodes of the first ones of the hot range
 * (a copy of the start of the position's code: registers may be renamed and moved, branches retargeted, inverted or
 * added), and a duplicate holding a branch copies some computation (its edges are its position's).
 */
// local
/** @param {readonly unknown[]} v @param {bigint} s @param {bigint} e @returns {(string | null)} */
function xavA64CspDupShapeErr(v, s, e, h) {
  const d = reverse(xavA64CspOpsOf(v, s, e, null));
  const m = (pairp(h) ? reverse(xavA64CspOpsOf(v, nth(0n, h), nth(1n, h), null)) : null);
  if ((pairp(h) &&
    al_truthy(xavA64CspPrefixP(d, m)) &&
    (pairp(d) || (!(al_truthy(xavA64CspHasBrP(v, s, e))))))) {
    return null;
  } else {
    return ("@" + al_str(s) + ": duplicate range is no copy of its instruction's hot range");
  }
}

/** True when list `a` is a prefix of list `b` (`equal` elements). */
// local
/** @param {readonly unknown[]} a @param {readonly unknown[]} b @returns {boolean} */
function xavA64CspPrefixP(a, b) {
  if ((a === null)) {
    return true;
  } else if ((b === null)) {
    return null;
  } else if (al_equal(head(a), head(b))) {
    return xavA64CspPrefixP(tail(a), tail(b));
  } else {
    return null;
  }
}

/** True when v[s, e) holds a branch. */
// local
/** @param {readonly unknown[]} v @param {bigint} s @param {bigint} e @returns {boolean} */
function xavA64CspHasBrP(v, s, e) {
  if ((s >= e)) {
    return null;
  } else if (al_truthy(xavA64CspBrP(al_at(v, s)))) {
    return true;
  } else {
    return xavA64CspHasBrP(v, al_wrap((s + 1n)), e);
  }
}

/** Opcodes of v[s, e) but labels, branches and register moves, in order (reversed on `acc`). */
// local
/** @param {readonly unknown[]} v @param {bigint} s @param {bigint} e @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavA64CspOpsOf(v, s, e, acc) {
  if ((s >= e)) {
    return acc;
  } else if ((al_truthy(member(head(al_at(v, s)), [sym("lbl"), sym("mov-rr"), sym("fmov-dd"), sym("v-mov")])) ||
    al_truthy(xavA64CspBrP(al_at(v, s))))) {
    return xavA64CspOpsOf(v, al_wrap((s + 1n)), e, acc);
  } else {
    return xavA64CspOpsOf(v, al_wrap((s + 1n)), e, cons(head(al_at(v, s)), acc));
  }
}

/** Diagnostic for a call in the duplicate range v[s, e), or nil (a copy of a call would break the call bijection). */
// local
/** @param {readonly unknown[]} v @param {bigint} s @param {bigint} e @returns {(string | null)} */
function xavA64CspDupCallErr(v, s, e) {
  if ((s >= e)) {
    return null;
  } else if (al_truthy(member(head(al_at(v, s)), [sym("bl"), sym("blr")]))) {
    return ("@" + al_str(s) + ": call in a duplicate range");
  } else {
    return xavA64CspDupCallErr(v, al_wrap((s + 1n)), e);
  }
}

/**
 * Index after the stage-slot scrub that follows `bl rt_b_error` at `k - 1`: `movz x16, #7`, X stores of x16 to frame
 * words (single, pair, or the far-offset `sub x17, x29, #k` address and its store).
 */
// local
/** @param {readonly unknown[]} v @param {bigint} k @param {bigint} n @returns {bigint} */
function xavA64CspScrubEnd(v, k, n) {
  if ((k >= n)) {
    return k;
  } else {
    const ins = al_at(v, k);
    if (al_equal(ins, [sym("movz"), 16n, 7n, 0n])) {
      return xavA64CspScrubEnd(v, al_wrap((k + 1n)), n);
    } else if ((al_truthy(member(head(ins), [sym("stur-x"), sym("str-x")])) &&
      al_equal(xavI1(ins), 16n) &&
      al_equal(xavI2(ins), 29n))) {
      return xavA64CspScrubEnd(v, al_wrap((k + 1n)), n);
    } else if ((al_eq(head(ins), sym("stp-off")) &&
      al_equal(xavI1(ins), 16n) &&
      al_equal(xavI2(ins), 16n) &&
      al_equal(xavI3(ins), 29n))) {
      return xavA64CspScrubEnd(v, al_wrap((k + 1n)), n);
    } else if ((al_truthy(member(head(ins), [sym("sub-i"), sym("sub-i12")])) &&
      al_equal(xavI1(ins), 17n) &&
      al_equal(xavI2(ins), 29n) &&
      (al_wrap((k + 1n)) < n) &&
      al_truthy((() => {
        const nx = al_at(v, al_wrap((k + 1n)));
        return (
          al_truthy(member(head(nx), [sym("stur-x"), sym("str-x")]))
            ? (al_equal(xavI1(nx), 16n) && al_equal(xavI2(nx), 17n))
            : null
        );
      })()))) {
      return xavA64CspScrubEnd(v, al_wrap((k + 2n)), n);
    } else {
      return k;
    }
  }
}

/**
 * True when the instructions after a `bl rt_b_error` at `k - 1` are the stage scrub and the exact forwarding epilogue
 * of xa-be-a64-emit-mv-fwd-epilogue: `ldr x16, [x28, #224]`, `cmp x16, x29`, `b.ne L`, the marker forward
 * `ldr x16, [x29]` / `str x16, [x28, #224]`, `L:` and straight-line code to `ret` (no call, trap, branch or label).
 */
// local
/** @param {readonly unknown[]} v @param {bigint} k @param {bigint} n @returns {boolean} */
function xavA64CspFwdP(v, k, n) {
  const j = xavA64CspScrubEnd(v, k, n);
  return (
    (al_wrap((j + 5n)) < n)
      ? (
        al_equal(al_at(v, j), [sym("ldr-x"), 16n, 28n, 224n])
          ? (
            al_equal(al_at(v, al_wrap((j + 1n))), [sym("cmp-r"), 16n, 29n])
              ? (
                al_eq(head(al_at(v, al_wrap((j + 2n)))), sym("bcond"))
                  ? (
                    al_equal(xavI1(al_at(v, al_wrap((j + 2n)))), "ne")
                      ? (
                        al_equal(al_at(v, al_wrap((j + 3n))), [sym("ldr-x"), 16n, 29n, 0n])
                          ? (
                            al_equal(al_at(v, al_wrap((j + 4n))), [sym("str-x"), 16n, 28n, 224n])
                              ? (
                                al_equal(al_at(v, al_wrap((j + 5n))), [sym("lbl"), xavI2(al_at(v, al_wrap((j + 2n))))])
                                  ? xavA64CspRetAheadP(v, al_wrap((j + 6n)), n)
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

/** True when v[i, ...) reaches `ret` through straight-line code with no call, trap, branch or label. */
// local
/** @param {readonly unknown[]} v @param {bigint} i @param {bigint} n @returns {boolean} */
function xavA64CspRetAheadP(v, i, n) {
  if ((i >= n)) {
    return null;
  } else if (al_eq(head(al_at(v, i)), sym("ret"))) {
    return true;
  } else if (al_truthy(xavA64CspCutP(al_at(v, i)))) {
    return null;
  } else {
    return xavA64CspRetAheadP(v, al_wrap((i + 1n)), n);
  }
}

/** Expected `(origin-text . sp)` of the call at `k`, re-derived from its machine shape. */
/** @param {readonly unknown[]} v @param {bigint} k @param {bigint} n @returns {unknown} */
function xavA64CspOrigin(v, k, n) {
  const ins = al_at(v, k);
  const tgt = xavI1(ins);
  if (al_eq(head(ins), sym("blr"))) {
    return cons("(icall)", 1n);
  } else if ((al_truthy(xavA64CspNoreturnP(tgt)) &&
    (al_wrap((k + 1n)) < n) &&
    al_eq(head(al_at(v, al_wrap((k + 1n)))), sym("brk")))) {
    return cons("(rt trap)", 0n);
  } else if ((al_equal(tgt, "rt_b_error") && al_truthy(xavA64CspFwdP(v, al_wrap((k + 1n)), n)))) {
    return cons("(rt trap-user)", 0n);
  } else if (al_equal(tgt, "rt_alloc")) {
    return cons("(rt alloc)", 1n);
  } else if (stringp(tgt)) {
    return cons(("(call \"" + tgt + "\")"), 1n);
  } else {
    return cons("(icall)", 1n);
  }
}

/** Canonical text of a parsed origin form. */
// local
/** @param {unknown} o @returns {string} */
function xavA64CspOriginText(o) {
  const h = xavA64CspHead(o);
  if ((al_equal(h, "call") && (xavListLen(o) === 2n) && stringp(nth(1n, o)))) {
    return ("(call \"" + nth(1n, o) + "\")");
  } else if ((al_equal(h, "rt") && (xavListLen(o) === 2n))) {
    return ("(rt " + xavA64CspAtom(nth(1n, o)) + ")");
  } else if ((al_equal(h, "icall") && (xavListLen(o) === 1n))) {
    return "(icall)";
  } else {
    return ("?" + al_str(o));
  }
}

/** Map `idx -> record` of call records, or a diagnostic for a duplicate index. */
// local
/** @param {unknown} recs @param {ReadonlyMap<unknown, unknown>} m @returns {unknown} */
function xavA64CspCallsMap(recs, m) {
  if ((recs === null)) {
    return m;
  } else if (m.has(nth(0n, head(recs)))) {
    return ("duplicate call record at " + al_str(nth(0n, head(recs))));
  } else {
    return xavA64CspCallsMap(tail(recs), mapPut(m, nth(0n, head(recs)), head(recs)));
  }
}

/**
 * Diagnostic for the machine call `m` at `j` claimed as path `path` of AIR call `pi`, or nil: `call` / `call.u` is a
 * `bl` to the callee's entry label, `call.rt` a `bl` to its runtime routine, `call.clo` `bl rt_call_clo` on its slow
 * path and a `blr` or `bl rt_call_clo` on its hot path, `call.ext*` any `bl` / `blr`.
 */
// local
/** @param {readonly unknown[]} prep @param {readonly unknown[]} pi @param {readonly unknown[]} m @param {string} path @param {bigint} j @returns {(string | null)} */
function xavA64CspAirTgtErr(prep, pi, m, path, j) {
  const op = nth(1n, pi);
  const c = xavA64CspCallee(nth(2n, pi));
  const lbl = al_map_get_or(al_at(prep, 5n), c, null);
  const ok = (al_truthy(member(op, ["call", "call.u"])) ? (
    al_eq(head(m), sym("bl")) &&
    (
      stringp(xavI1(m)) &&
      (
        (al_bool((lbl === null)) || al_equal(xavI1(m), lbl)) &&
        al_bool((!(al_truthy(xavStrStartsWithP(xavI1(m), "rt_")))))
      )
    )
  ) : (al_equal(op, "call.rt") ? (al_eq(head(m), sym("bl")) && al_equal(xavI1(m), c)) : ((al_equal(op, "call.clo") || al_equal(op, "h.mv.call")) ? (
    al_equal(path, "slow")
      ? (al_eq(head(m), sym("bl")) && al_equal(xavI1(m), "rt_call_clo"))
      : (al_eq(head(m), sym("blr")) || (al_eq(head(m), sym("bl")) && al_equal(xavI1(m), "rt_call_clo")))
  ) : (al_truthy(member(op, ["call.ext", "call.ext.raw"])) ? true : null))));
  if (al_truthy(ok)) {
    return null;
  } else {
    return ("@" + al_str(j) + ": " + al_str(head(m)) + " " + al_str(xavI1(m)) + " is not the " + path + " call of AIR " + op + " " + c);
  }
}

/** Diagnostic for an `(air BLK IDX PATH)` record `rec` of the call at `j` (owner vector `ov`), or nil. */
// local
/** @param {readonly unknown[]} prep @param {unknown} af @param {readonly unknown[]} v @param {bigint} j @param {readonly unknown[]} rec @param {readonly unknown[]} ov @returns {(string | null)} */
function xavA64CspAirRecErr(prep, af, v, j, rec, ov) {
  const o = nth(1n, rec);
  const okShape = (
    (xavListLen(o) === 4n)
      ? (
        al_truthy(fixnump(nth(1n, o)))
          ? (al_truthy(fixnump(nth(2n, o))) ? al_bool((!(al_equal(xavA64CspPath(nth(3n, o)), "")))) : null)
          : null
      )
      : null
  );
  const path = (al_truthy(okShape) ? xavA64CspPath(nth(3n, o)) : "");
  const pi = ((al_truthy(okShape) && vecp(af)) ? xavA64CspAirIns(af, nth(1n, o), nth(2n, o)) : null);
  const ow = al_at(ov, j);
  if ((!vecp(af))) {
    return ("@" + al_str(j) + ": (air ...) call origin in a dump without AIR-L");
  } else if ((!al_truthy(okShape))) {
    return ("@" + al_str(j) + ": malformed (air BLK IDX PATH) origin");
  } else if ((pi === null)) {
    return ("@" + al_str(j) + ": call origin names no AIR instruction");
  } else if ((!(al_truthy(xavA64CspCallOpP(nth(1n, pi)))))) {
    return ("@" + al_str(j) + ": call origin names AIR " + nth(1n, pi) + ", which is no call");
  } else if (((!(al_eq(ow, sym("any")))) &&
    (!(vecp(ow) &&
      (al_at(ow, 0n) === nth(1n, o)) &&
      (al_at(ow, 1n) === nth(2n, o)) &&
      al_equal(al_at(ow, 2n), path))))) {
    return ("@" + al_str(j) + ": call lies outside the " + path + " range of its AIR call");
  } else if ((!(xavA64CspAirTgtErr(prep, pi, al_at(v, j), path, j) === null))) {
    return xavA64CspAirTgtErr(prep, pi, al_at(v, j), path, j);
  } else if ((!(nth(2n, rec) === xavA64CspAirSp(prep, pi)))) {
    return ("@" + al_str(j) + ": recorded safepoint bit " + al_str(nth(2n, rec)) + " differs from the recomputed " + al_str(xavA64CspAirSp(prep, pi)));
  } else {
    return null;
  }
}

/** True when `v[j+1, min(j+8, n))` holds `(bl "rt_tail_guard_chk")` (the slow path of a guarded `tailcall.clo`). */
// local
/** @param {readonly unknown[]} v @param {bigint} j @param {bigint} n @param {bigint} k @returns {boolean} */
function xavA64CspTailGuardChkP(v, j, n, k) {
  if (((j >= n) || (k <= 0n))) {
    return null;
  } else if ((al_eq(head(al_at(v, j)), sym("bl")) && al_equal(xavI1(al_at(v, j)), "rt_tail_guard_chk"))) {
    return true;
  } else {
    return xavA64CspTailGuardChkP(v, al_wrap((j + 1n)), n, al_wrap((k - 1n)));
  }
}

/**
 * Diagnostic for a backend-origin record `rec` of the call at `j`, or nil: its origin and safepoint bit are the ones
 * its machine shape re-derives; with AIR-L, `(rt trap-user)` belongs to the hot range of a `trap user` terminator and
 * the machine call of an AIR call may not carry a backend origin.
 */
// local
/** @param {readonly unknown[]} prep @param {unknown} af @param {readonly unknown[]} v @param {bigint} j @param {bigint} n @param {readonly unknown[]} rec @param {readonly unknown[]} ov @returns {(string | null)} */
function xavA64CspRtRecErr(prep, af, v, j, n, rec, ov) {
  const exp = xavA64CspOrigin(v, j, n);
  const txt = xavA64CspOriginText(nth(1n, rec));
  const ow = (vecp(af) ? al_at(ov, j) : null);
  const pi = (vecp(ow) ? xavA64CspAirIns(af, al_at(ow, 0n), al_at(ow, 1n)) : null);
  const op = (pairp(pi) ? nth(1n, pi) : "");
  if ((!(al_equal(txt, head(exp))))) {
    return ("@" + al_str(j) + ": call origin " + txt + " does not match its machine shape " + head(exp));
  } else if ((!(nth(2n, rec) === tail(exp)))) {
    return ("@" + al_str(j) + ": recorded safepoint bit " + al_str(nth(2n, rec)) + " differs from the recomputed " + al_str(tail(exp)));
  } else if ((!vecp(af))) {
    return null;
  } else if ((al_equal(txt, "(rt trap-user)") &&
    vecp(ow) &&
    (!(al_equal(op, "trap") &&
      al_equal(xavA64CspCallee(nth(2n, pi)), "user") &&
      (!(al_truthy(al_at(ow, 3n)))))))) {
    return ("@" + al_str(j) + ": (rt trap-user) call outside the hot range of a trap user terminator");
  } else if ((pairp(pi) &&
    al_truthy(xavA64CspCallOpP(op)) &&
    (xavA64CspAirTgtErr(prep, pi, al_at(v, j), al_at(ow, 2n), j) === null) &&
    (!(al_equal(txt, "(call \"rt_call_clo\")") &&
      al_truthy(xavA64CspTailGuardChkP(v, al_wrap((j + 1n)), n, 8n)))))) {
    return ("@" + al_str(j) + ": the machine call of AIR " + op + " carries the backend origin " + txt);
  } else if ((al_truthy(xavStrStartsWithP(txt, "(call ")) &&
    (!(al_truthy(xavStrStartsWithP(txt, "(call \"rt_")))) &&
    vecp(ow))) {
    return ("@" + al_str(j) + ": direct call " + txt + " has no AIR origin");
  } else {
    return null;
  }
}

/**
 * A-CSP-1 over v[i, n): every `bl`/`blr` has its record (AIR or backend origin checked) and no record names any other
 * instruction; returns `(values err bound)` with `bound` mapping an AIR position key to its `(j . path)` calls.
 */
// local
/** @param {readonly unknown[]} prep @param {unknown} af @param {readonly unknown[]} v @param {bigint} i @param {bigint} n @param {ReadonlyMap<unknown, unknown>} cm @param {readonly unknown[]} ov @param {bigint} k @param {ReadonlyMap<unknown, unknown>} bound @returns {[(string | null), ReadonlyMap<unknown, unknown>]} */
function xavA64CspCallsLoop(prep, af, v, i, n, cm, ov, k, bound) {
  if ((i >= n)) {
    return [((k === al_len(cm)) ? null : "call record names an instruction that is no bl or blr"), bound];
  } else {
    const op = head(al_at(v, i));
    if ((!(al_eq(op, sym("bl")) || al_eq(op, sym("blr"))))) {
      return xavA64CspCallsLoop(prep, af, v, al_wrap((i + 1n)), n, cm, ov, k, bound);
    } else {
      const rec = al_map_get_or(cm, i, null);
      const airP = (pairp(rec) && al_equal(xavA64CspHead(nth(1n, rec)), "air"));
      const err = ((rec === null) ? ("@" + al_str(i) + ": " + al_str(op) + " has no call record (expected " + head(xavA64CspOrigin(v, i, n)) + ")") : (al_truthy(airP) ? xavA64CspAirRecErr(prep, af, v, i, rec, ov) : xavA64CspRtRecErr(prep, af, v, i, n, rec, ov)));
      const key = (al_truthy(airP) ? xavA64CspPk(nth(1n, nth(1n, rec)), nth(2n, nth(1n, rec))) : 0n);
      const path = (al_truthy(airP) ? xavA64CspPath(nth(3n, nth(1n, rec))) : "");
      const prev = al_map_get_or(bound, key, null);
      if ((!(err === null))) {
        return [err, bound];
      } else if ((al_truthy(airP) && pairp(xavA64CspAlistV(path, prev)))) {
        return [("@" + al_str(i) + ": second " + path + " call record of one AIR call"), bound];
      } else {
        return xavA64CspCallsLoop(prep, af, v, al_wrap((i + 1n)), n, cm, ov, al_wrap((k + 1n)), (al_truthy(airP) ? mapPut(bound, key, cons(cons(i, path), prev)) : bound));
      }
    }
  }
}

/** Entry of `(j . path)` list `xs` whose path is `p`, or nil. */
// local
/** @param {string} p @param {unknown} xs @returns {unknown} */
function xavA64CspAlistV(p, xs) {
  if ((xs === null)) {
    return null;
  } else if (al_equal(tail(head(xs)), p)) {
    return head(xs);
  } else {
    return xavA64CspAlistV(p, tail(xs));
  }
}

/** End of block `bi`'s terminator hot range (its last position `ni`), or `dflt`. */
// local
/** @param {ReadonlyMap<unknown, unknown>} hm @param {bigint} bi @param {bigint} ni @param {bigint} dflt @returns {bigint} */
function xavA64CspBlkEnd(hm, bi, ni, dflt) {
  const h = al_map_get_or(hm, xavA64CspPk(bi, ni), null);
  if (pairp(h)) {
    return nth(1n, h);
  } else {
    return dflt;
  }
}

/** True when the hot range `(s e)` holds a sibling tail call (`b` / `b-far` to a function label). */
// local
/** @param {readonly unknown[]} v @param {bigint} s @param {bigint} e @returns {boolean} */
function xavA64CspTailInP(v, s, e) {
  if ((s >= e)) {
    return null;
  } else if ((al_truthy(member(head(al_at(v, s)), [sym("b"), sym("b-far")])) &&
    stringp(xavI1(al_at(v, s))) &&
    (!(al_truthy(xavStrStartsWithP(xavI1(al_at(v, s)), ".L")))))) {
    return true;
  } else {
    return xavA64CspTailInP(v, al_wrap((s + 1n)), e);
  }
}

/**
 * Bijection rest of A-CSP-1: every eligible AIR call with a non-empty hot range has its machine call on every path its
 * lowering requires (a sibling tail call excused), from block `bi`.
 */
// local
/** @param {readonly unknown[]} prep @param {readonly unknown[]} af @param {readonly unknown[]} v @param {ReadonlyMap<unknown, unknown>} hm @param {ReadonlyMap<unknown, unknown>} cmCold @param {ReadonlyMap<unknown, unknown>} bound @param {bigint} bi @returns {(string | null)} */
function xavA64CspMissingCalls(prep, af, v, hm, cmCold, bound, bi) {
  if ((bi >= al_at(af, 6n))) {
    return null;
  } else {
    const b = al_at(al_at(af, 10n), bi);
    const err = xavA64CspMissingBlk(prep, af, v, hm, cmCold, bound, bi, al_at(b, 6n), 0n);
    if ((!(err === null))) {
      return err;
    } else {
      return xavA64CspMissingCalls(prep, af, v, hm, cmCold, bound, al_wrap((bi + 1n)));
    }
  }
}

/** xav-a64-csp-missing-calls over the instructions iv[i, ...) of block `bi`. */
// local
/** @param {readonly unknown[]} prep @param {readonly unknown[]} af @param {readonly unknown[]} v @param {ReadonlyMap<unknown, unknown>} hm @param {ReadonlyMap<unknown, unknown>} cmCold @param {ReadonlyMap<unknown, unknown>} bound @param {bigint} bi @param {readonly unknown[]} iv @param {bigint} i @returns {(string | null)} */
function xavA64CspMissingBlk(prep, af, v, hm, cmCold, bound, bi, iv, i) {
  if ((i >= al_len(iv))) {
    return null;
  } else {
    const pi = al_at(iv, i);
    const key = xavA64CspPk(bi, i);
    const hr = al_map_get_or(hm, key, null);
    const bs = al_map_get_or(bound, key, null);
    const hp = xavA64CspHotPath(pi, al_at(af, 3n));
    const miss = ((!(al_truthy(xavA64CspEligibleP(prep, af, bi, i)))) ? null : (((hr === null) || (nth(0n, hr) >= nth(1n, hr))) ? null : (((xavA64CspAlistV(hp, bs) === null) &&
      (!(al_truthy(xavA64CspTailInP(v, nth(0n, hr), xavA64CspBlkEnd(hm, bi, al_len(iv), nth(1n, hr))))))) ? hp : ((al_equal(hp, "fast") && (xavA64CspAlistV("slow", bs) === null)) ? "slow" : null))));
    if ((miss === null)) {
      return xavA64CspMissingBlk(prep, af, v, hm, cmCold, bound, bi, iv, al_wrap((i + 1n)));
    } else {
      return ("AIR " + nth(1n, pi) + " at (" + al_str(bi) + " " + al_str(i) + ") has no " + miss + " call record");
    }
  }
}

/**
 * True when `x` is a proven tag-000 word (`tag0`, `(f0 . ns)`, fixnum constant with low 3 bits clear, `csel` of two
 * tag-000 words, or a value token whose names all map to `tag0` in `gcs`).
 */
// local
/** @param {ReadonlyMap<unknown, unknown>} gcs @returns {boolean} */
function xavA64CspTag0P(x, gcs) {
  if (al_eq(x, sym("tag0"))) {
    return true;
  } else if ((!pairp(x))) {
    return null;
  } else if (al_eq(head(x), sym("f0"))) {
    return true;
  } else if (al_eq(head(x), sym("k"))) {
    return al_bool(((tail(x) & 7n) === 0n));
  } else if (al_eq(head(x), sym("csel"))) {
    return (al_truthy(xavA64CspTag0P(nth(1n, x), gcs)) ? xavA64CspTag0P(nth(2n, x), gcs) : null);
  } else if (al_truthy(member(head(x), [sym("v"), sym("w")]))) {
    const ns = xavA64CspTnames(x);
    return (
      pairp(ns)
        ? (
          al_truthy(xavListFold(
            ((acc, nm) => {
              return (al_truthy(acc) ? acc : al_eq(al_map_get_or(gcs, nm, null), sym("tag0")));
            }),
            null,
            ns
          ))
            ? xavListFold(
              ((acc, nm) => {
                return (
                  al_truthy(acc)
                    ? al_bool((!(al_truthy(member(al_map_get_or(gcs, nm, null), [true, sym("b1")])))))
                    : null
                );
              }),
              true,
              ns
            )
            : null
        )
        : null
    );
  } else {
    return null;
  }
}

/**
 * Step pure tag-000-preserving bitwise/multiply-add ops (`orr-r`, `eor-r`, `and-r`, `madd`, `msub`, `neg-r`, `lslv`)
 * into `tag0` when operands mathematically guarantee low 3 bits == 000 and none holds a pointer-bearing token, else nil.
 */
// local
/** @param {readonly unknown[]} st @param {readonly unknown[]} ins @param {unknown} d @param {ReadonlyMap<unknown, unknown>} gcs @returns {unknown} */
function xavA64CspStepTag0(st, ins, d, vt, gcs) {
  const op = head(ins);
  const a = xavA64CspGtok(st, xavI2(ins), null);
  const b = (al_eq(op, sym("neg-r")) ? cons(sym("k"), 0n) : xavA64CspGtok(st, xavI3(ins), null));
  if ((al_truthy(xavA64CspFrameTokP(a)) ||
    al_truthy(xavA64CspFrameTokP(b)) ||
    al_truthy(xavA64CspTcTokP(a)) ||
    al_truthy(xavA64CspTcTokP(b)) ||
    al_truthy(xavA64CspPtrSrcP(a, vt, gcs)) ||
    al_truthy(xavA64CspPtrSrcP(b, vt, gcs)))) {
    return null;
  } else if (al_truthy(member(op, [sym("orr-r"), sym("eor-r")]))) {
    if ((al_truthy(xavA64CspTag0P(a, gcs)) && al_truthy(xavA64CspTag0P(b, gcs)))) {
      return xavA64CspGset(st, d, sym("tag0"));
    } else {
      return null;
    }
  } else if (al_eq(op, sym("and-r"))) {
    if ((al_truthy(xavA64CspTag0P(a, gcs)) || al_truthy(xavA64CspTag0P(b, gcs)))) {
      return xavA64CspGset(st, d, sym("tag0"));
    } else {
      return null;
    }
  } else if (al_truthy(member(op, [sym("neg-r"), sym("lslv")]))) {
    if (al_truthy(xavA64CspTag0P(a, gcs))) {
      return xavA64CspGset(st, d, sym("tag0"));
    } else {
      return null;
    }
  } else if (al_truthy(member(op, [sym("madd"), sym("msub")]))) {
    const c = xavA64CspGtok(st, xavI4(ins), null);
    if (((!al_truthy(xavA64CspFrameTokP(c))) &&
      (!al_truthy(xavA64CspTcTokP(c))) &&
      (!(al_truthy(xavA64CspPtrSrcP(c, vt, gcs)))) &&
      al_truthy(xavA64CspTag0P(c, gcs)) &&
      (al_truthy(xavA64CspTag0P(a, gcs)) || al_truthy(xavA64CspTag0P(b, gcs))))) {
      return xavA64CspGset(st, d, sym("tag0"));
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Propagate edge-renamed SSA names from `dst` back to `src` when predecessor block `p` ends with `(mov-rr dst src)`
 * (right before fallthrough or branch): both registers hold the exact same machine word on exit from `p`.
 */
// local
/** @param {readonly unknown[]} st @param {readonly unknown[]} v @param {readonly unknown[]} cfg @param {bigint} p @returns {readonly unknown[]} */
function xavA64CspEdgeMovSync(st, v, cfg, p) {
  const ps = al_at(al_at(cfg, 0n), p);
  const pe = al_at(al_at(cfg, 1n), p);
  const k = (
    ((pe > ps) && al_truthy(xavA64CspBrP(al_at(v, al_wrap((pe - 1n))))))
      ? al_wrap((pe - 2n))
      : al_wrap((pe - 1n))
  );
  const ins = ((k >= ps) ? al_at(v, k) : null);
  if ((pairp(ins) &&
    al_eq(head(ins), sym("mov-rr")) &&
    al_truthy(fixnump(xavI1(ins))) &&
    al_truthy(fixnump(xavI2(ins))))) {
    const dst = xavI1(ins);
    const src = xavI2(ins);
    if (((dst >= 0n) && (dst < 31n) && (src >= 0n) && (src < 31n) && (!(dst === src)))) {
      const dt = al_at(st, dst);
      const srct = al_at(st, src);
      if ((pairp(xavA64CspTnames(dt)) &&
        (!(al_truthy(xavA64CspFrameTokP(srct)) || al_eq(srct, sym("clob")) || al_eq(srct, sym("stale")))))) {
        return mapPut(st, src, xavListFold(
          ((t1, nm) => {
            return xavA64CspTokAdd(t1, nm);
          }),
          srct,
          xavA64CspTnames(dt)
        ));
      } else {
        return st;
      }
    } else {
      return st;
    }
  } else {
    return st;
  }
}

/**
 * Refine GPR `r` in `st` to a proven tag-000 word: named tokens upgrade losslessly to `(f0 . ns)` across every GPR
 * and stack slot holding the exact same token, unnamed non-frame non-clob/stale tokens become `tag0`.
 */
// local
/** @param {readonly unknown[]} st @param {bigint} r @param {ReadonlyMap<unknown, unknown>} gcs @returns {readonly unknown[]} */
function xavA64CspRefineTag0(st, r, gcs) {
  if (((r < 0n) || (r >= 31n))) {
    return st;
  } else {
    const cur = al_at(st, r);
    if ((al_truthy(xavA64CspFrameTokP(cur)) || al_eq(cur, sym("clob")) || al_eq(cur, sym("stale")))) {
      return st;
    } else if (pairp(xavA64CspTnames(cur))) {
      const nw = cons(sym("f0"), tail(cur));
      const s1 = xavA64CspStMapRegs(
        st,
        0n,
        ((x) => {
          if (al_equal(x, cur)) {
            return nw;
          } else {
            return x;
          }
        })
      );
      const sm = al_at(s1, 64n);
      const sm1 = al_map_fold(((m, k, v) => {
        if (al_equal(v, cur)) {
          return mapPut(m, k, nw);
        } else {
          return m;
        }
      }), sm, sm);
      return mapPut(s1, 64n, sm1);
    } else if (al_truthy(xavA64CspTag0P(cur, gcs))) {
      return st;
    } else {
      return mapPut(st, r, sym("tag0"));
    }
  }
}

/** True when none of the SSA names in `cur` are live-in to AIR block `bid` (checked via `ax` slot 10 `li` and slot 3 `eqv`). */
// local
/** @param {readonly unknown[]} ax @param {bigint} bid @returns {boolean} */
function xavA64CspTokDeadAtP(cur, ax, bid) {
  const li = al_at(ax, 10n);
  const eqv = al_at(ax, 3n);
  const ns = xavA64CspTnames(cur);
  if ((ns === null)) {
    return true;
  } else if (((li === null) || (bid < 0n) || (bid >= al_len(li)))) {
    return null;
  } else {
    const lv = al_at(li, bid);
    return al_bool((!(al_truthy(al_map_fold(((hit, nm, _v) => {
      return (al_truthy(hit) ? hit : al_bool((!(member(xavA64CspRoot(eqv, nm, 16n), ns) === null))));
    }), null, lv)))));
  }
}

/**
 * Add in-block post-call availability watches for block `bid` instructions `iv[p, ni)` after call at `(j, idx)`:
 * for every operand whose canonical root `rt` is in `want`, watch `rt` at `xav-a64-csp-use-point`.
 */
// local
/** @param {readonly unknown[]} iv @param {bigint} p @param {bigint} ni @param {ReadonlyMap<unknown, unknown>} hm @param {bigint} bid @param {bigint} idx @param {bigint} j @param {ReadonlyMap<unknown, unknown>} al @param {ReadonlyMap<unknown, unknown>} want @param {ReadonlyMap<unknown, unknown>} m @returns {ReadonlyMap<unknown, unknown>} */
function xavA64CspBlkWatches(iv, p, ni, hm, bid, idx, j, al, want, m) {
  if ((p >= ni)) {
    return m;
  } else {
    const hr = al_map_get_or(hm, xavA64CspPk(bid, p), null);
    const wp = (pairp(hr) ? xavA64CspUsePoint(hm, bid, p, idx, j, nth(0n, hr)) : -1n);
    const m1 = (
      (pairp(hr) && (wp > j))
        ? xavListFold(
          ((m2, nm) => {
            const rt = xavA64CspRoot(al, nm, 16n);
            if (want.has(rt)) {
              return mapPut(m2, wp, cons([sym("avail"), rt], al_map_get_or(m2, wp, null)));
            } else {
              return m2;
            }
          }),
          m,
          xavA64CspUses(al_at(iv, p), null)
        )
        : m
    );
    return xavA64CspBlkWatches(iv, al_wrap((p + 1n)), ni, hm, bid, idx, j, al, want, m1);
  }
}

/**
 * Slot of a parameter location name: register `0..63` via xav-a64-csp-loc-slot, or GC frame slot `"g-OFF"` (`OFF >= 16`,
 * 8-byte aligned) returning `-OFF`, else `-1`.
 */
// local
/** @param {string} s @returns {bigint} */
function xavA64CspParamLocSlot(s) {
  const r = xavA64CspLocSlot(s);
  if ((r >= 0n)) {
    return r;
  } else if (((al_len(s) >= 4n) && al_equal(al_sub(s, 0n, 2n), "g-"))) {
    const ds = al_sub(s, 2n, al_len(s));
    if (al_truthy(xavA64CspDigitsP(ds, 0n))) {
      const off = al_int(ds);
      if (((off >= 16n) && ((off & 7n) === 0n))) {
        return al_wrap((0n - off));
      } else {
        return -1n;
      }
    } else {
      return -1n;
    }
  } else {
    return -1n;
  }
}

/**
 * True when `ins` is a closure-env capture load `(ldur-x 16 base off)` from the entry closure pointer `(e . 9)` at a
 * valid GC-traced closure-env slot offset (`off >= 36` and `(off - 36) % 8 == 0`).
 */
// local
/** @param {readonly unknown[]} st @param {readonly unknown[]} ins @returns {boolean} */
function xavA64CspCloEnvLoadP(st, ins) {
  return (
    al_eq(head(ins), sym("ldur-x"))
      ? (
        al_equal(xavI1(ins), 16n)
          ? (
            al_truthy(fixnump(xavI2(ins)))
              ? (
                al_truthy(fixnump(xavI3(ins)))
                  ? (
                    al_bool((xavI3(ins) >= 36n)) &&
                    (
                      al_bool(((al_wrap((xavI3(ins) - 36n)) & 7n) === 0n)) &&
                      al_equal(xavA64CspGtok(st, xavI2(ins), null), cons(sym("e"), 9n))
                    )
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
 * True when runtime helper `sym` is in the exact allowlist of routines whose declared return type in `src/xa_air_rt*.aln`
 * is `(val)` in `x0` (excludes raw `i64`/`f64`/`ptr`/`void` helpers such as `rt_b_i64_bit_raw`, `rt_b_f64_vec_sum_u`,
 * `rt_b_f64_vec_dot_u`, `rt_b_error`, and `rt_alloc`).
 */
// local
/** @returns {boolean} */
function xavA64CspRtValRetP(sym_2) {
  return (
    stringp(sym_2) &&
    al_bool((!(member(
      sym_2,
      [
        "rt_add2",
        "rt_alloc_clo",
        "rt_b_add",
        "rt_b_adler32_combine",
        "rt_b_adler32_update",
        "rt_b_append",
        "rt_b_append_file",
        "rt_b_apply",
        "rt_b_assoc",
        "rt_b_at",
        "rt_b_bits_to_f64",
        "rt_b_bytes_aes128_cbc_mac",
        "rt_b_bytes_aes128_ctr32be",
        "rt_b_bytes_aes128_ecb_block",
        "rt_b_bytes_aes128_ecb_decrypt_block",
        "rt_b_bytes_aes128_gcm_open",
        "rt_b_bytes_aes128_gcm_seal",
        "rt_b_bytes_aes256_ecb_block",
        "rt_b_bytes_aes256_ecb_decrypt_block",
        "rt_b_bytes_aes256_gcm_open",
        "rt_b_bytes_aes256_gcm_seal",
        "rt_b_bytes_ascii_downcase",
        "rt_b_bytes_ascii_upcase",
        "rt_b_bytes_byte",
        "rt_b_bytes_chacha20_poly1305_open",
        "rt_b_bytes_chacha20_poly1305_seal",
        "rt_b_bytes_concat",
        "rt_b_bytes_crc32c",
        "rt_b_bytes_f32_at",
        "rt_b_bytes_f64_at",
        "rt_b_bytes_f64be_at",
        "rt_b_bytes_find_byte",
        "rt_b_bytes_find_byte_in",
        "rt_b_bytes_find_html_special",
        "rt_b_bytes_find_json_special",
        "rt_b_bytes_find_non_ascii",
        "rt_b_bytes_from_tvec",
        "rt_b_bytes_i64_at",
        "rt_b_bytes_keccak_absorb",
        "rt_b_bytes_keccak_f1600",
        "rt_b_bytes_keccak_f1600_4x",
        "rt_b_bytes_keccak_sponge",
        "rt_b_bytes_keccak_xof4x",
        "rt_b_bytes_patch_u32",
        "rt_b_bytes_scan_atom",
        "rt_b_bytes_sha256_from_midstate",
        "rt_b_bytes_sha256_midstate",
        "rt_b_bytes_sha256_slice",
        "rt_b_bytes_sha384",
        "rt_b_bytes_sha512",
        "rt_b_bytes_skip_json_ws",
        "rt_b_bytes_skip_ws",
        "rt_b_bytes_to_f32_vec",
        "rt_b_bytes_to_f64_vec",
        "rt_b_bytes_to_i32_vec",
        "rt_b_bytes_to_i64_vec",
        "rt_b_bytes_u16_at",
        "rt_b_bytes_u16be_at",
        "rt_b_bytes_u32",
        "rt_b_bytes_u32_at",
        "rt_b_bytes_u32be_at",
        "rt_b_bytes_u56_at",
        "rt_b_bytes_u64",
        "rt_b_bytes_u64_at",
        "rt_b_bytes_write_file",
        "rt_b_bytes_xxh32",
        "rt_b_bytes_xxh64",
        "rt_b_bytes_xxh64_low",
        "rt_b_caar",
        "rt_b_cadr",
        "rt_b_car",
        "rt_b_cdar",
        "rt_b_cddr",
        "rt_b_cdr",
        "rt_b_char_code",
        "rt_b_char_code_at",
        "rt_b_cli_args",
        "rt_b_cons",
        "rt_b_crc32_ieee_str",
        "rt_b_crc32_ieee_u8_vec",
        "rt_b_crc32c_str",
        "rt_b_crc32c_u8_vec",
        "rt_b_elt",
        "rt_b_eq",
        "rt_b_equal",
        "rt_b_f32_beam_search",
        "rt_b_f32_beam_step",
        "rt_b_f32_vec_add",
        "rt_b_f32_vec_dot",
        "rt_b_f32_vec_dot_at",
        "rt_b_f32_vec_dot_batch",
        "rt_b_f32_vec_dot_rows",
        "rt_b_f32_vec_from_list",
        "rt_b_f32_vec_len",
        "rt_b_f32_vec_make",
        "rt_b_f32_vec_ref",
        "rt_b_f32_vec_rng_select",
        "rt_b_f32_vec_scale",
        "rt_b_f32_vec_set",
        "rt_b_f32_vec_sum",
        "rt_b_f32_vecp",
        "rt_b_f64",
        "rt_b_f64_i64",
        "rt_b_f64_add",
        "rt_b_f64_beam_merge",
        "rt_b_f64_beam_pop",
        "rt_b_f64_beam_reset",
        "rt_b_f64_beam_sort",
        "rt_b_f64_div",
        "rt_b_f64_eq",
        "rt_b_f64_gt",
        "rt_b_f64_lt",
        "rt_b_f64_mul",
        "rt_b_f64_sqrt",
        "rt_b_f64_floor",
        "rt_b_f64_ceil",
        "rt_b_f64_trunc",
        "rt_b_f64_sub",
        "rt_b_f64_to_bits",
        "rt_b_f64_to_int",
        "rt_b_f64_to_str",
        "rt_b_f64_vec_add",
        "rt_b_f64_vec_axpy",
        "rt_b_f64_vec_axpy_u",
        "rt_b_f64_vec_dot",
        "rt_b_f64_vec_dot_sel",
        "rt_b_f64_vec_filter_sel",
        "rt_b_f64_vec_from_list",
        "rt_b_f64_vec_len",
        "rt_b_f64_vec_make",
        "rt_b_f64_vec_mask_dot",
        "rt_b_f64_vec_mask_filter",
        "rt_b_f64_vec_mul",
        "rt_b_f64_vec_mul_add1",
        "rt_b_f64_vec_ref",
        "rt_b_f64_vec_scale",
        "rt_b_f64_vec_scale_u",
        "rt_b_f64_vec_scatter_add",
        "rt_b_f64_vec_scatter_add2",
        "rt_b_f64_vec_set",
        "rt_b_f64_vec_sum",
        "rt_b_f64_vecp",
        "rt_b_f64p",
        "rt_b_fd_close",
        "rt_b_fd_fallocate",
        "rt_b_fd_fallocate_keep_size",
        "rt_b_fd_fdatasync",
        "rt_b_fd_flock",
        "rt_b_fd_fsync_dir",
        "rt_b_fd_ftruncate",
        "rt_b_fd_mmap_len",
        "rt_b_fd_mmap_read_f32_vec",
        "rt_b_fd_mmap_read_f64_vec",
        "rt_b_fd_mmap_read_i32_vec",
        "rt_b_fd_mmap_read_i64",
        "rt_b_fd_mmap_read_i64_vec",
        "rt_b_fd_mmap_read_u8",
        "rt_b_fd_mmap_ro",
        "rt_b_fd_munmap",
        "rt_b_fd_open",
        "rt_b_fd_pread",
        "rt_b_fd_pread_u8",
        "rt_b_fd_pwrite",
        "rt_b_fd_pwrite_u8",
        "rt_b_fd_size",
        "rt_b_fd_write_append",
        "rt_b_force",
        "rt_b_format_program",
        "rt_b_format_sexp",
        "rt_b_funcall",
        "rt_b_functionp",
        "rt_b_future",
        "rt_b_futurep",
        "rt_b_fx_add",
        "rt_b_fx_div",
        "rt_b_fx_eq",
        "rt_b_fx_ge",
        "rt_b_fx_gt",
        "rt_b_fx_le",
        "rt_b_fx_lt",
        "rt_b_fx_mod",
        "rt_b_fx_mul",
        "rt_b_fx_sub",
        "rt_b_fx_sub_v",
        "rt_b_fxand",
        "rt_b_fxmulhi",
        "rt_b_fxor",
        "rt_b_fxshl",
        "rt_b_fxshr",
        "rt_b_fxxor",
        "rt_b_ge",
        "rt_b_gt",
        "rt_b_hmac_sha256",
        "rt_b_i32_vec_add",
        "rt_b_i32_vec_dot",
        "rt_b_i32_vec_filter_range",
        "rt_b_i32_vec_filter_sel",
        "rt_b_i32_vec_from_list",
        "rt_b_i32_vec_hist",
        "rt_b_i32_vec_len",
        "rt_b_i32_vec_make",
        "rt_b_i32_vec_mask_range",
        "rt_b_i32_vec_pack_cond",
        "rt_b_i32_vec_ref",
        "rt_b_i32_vec_set",
        "rt_b_i32_vec_sum",
        "rt_b_i32_vecp",
        "rt_b_i64_clz",
        "rt_b_i64_ctz",
        "rt_b_i64_popcnt",
        "rt_b_i64_vec_count_distinct_sel",
        "rt_b_i64_vec_ecc",
        "rt_b_i64_vec_from_list",
        "rt_b_i64_vec_hash_sum",
        "rt_b_i64_vec_len",
        "rt_b_i64_vec_make",
        "rt_b_i64_vec_ntt",
        "rt_b_i64_vec_pqmul",
        "rt_b_i64_vec_radix_part8",
        "rt_b_i64_vec_ref",
        "rt_b_i64_vec_set",
        "rt_b_i64_vec_sum",
        "rt_b_i64_vecp",
        "rt_b_int",
        "rt_b_le",
        "rt_b_len",
        "rt_b_length",
        "rt_b_list",
        "rt_b_list_to_vec",
        "rt_b_lt",
        "rt_b_make_map",
        "rt_b_make_pid",
        "rt_b_map_del",
        "rt_b_map_fold",
        "rt_b_map_from_pairs",
        "rt_b_map_get",
        "rt_b_map_get_id_sub",
        "rt_b_map_get_raw",
        "rt_b_map_get_str_sub",
        "rt_b_map_get_sym_raw",
        "rt_b_map_has",
        "rt_b_map_has_raw",
        "rt_b_map_has_sym_raw",
        "rt_b_map_keys",
        "rt_b_map_len",
        "rt_b_map_merge",
        "rt_b_map_new",
        "rt_b_map_put",
        "rt_b_mapp",
        "rt_b_member",
        "rt_b_mmap_file",
        "rt_b_monitor",
        "rt_b_mul",
        "rt_b_node_connect",
        "rt_b_node_listen",
        "rt_b_not",
        "rt_b_nth",
        "rt_b_null",
        "rt_b_num_eq",
        "rt_b_number_to_string",
        "rt_b_numberp",
        "rt_b_pairp",
        "rt_b_par_run",
        "rt_b_parse_lisp",
        "rt_b_pfold",
        "rt_b_pidp",
        "rt_b_pmap",
        "rt_b_pmap_vec",
        "rt_b_print",
        "rt_b_print_err",
        "rt_b_print_str",
        "rt_b_print_err_str",
        "rt_b_proc_read_line",
        "rt_b_proc_spawn",
        "rt_b_proc_wait",
        "rt_b_proc_write",
        "rt_b_put",
        "rt_b_read_file",
        "rt_b_read_line",
        "rt_b_recv",
        "rt_b_recv_deadline",
        "rt_b_recv_mbox_raw",
        "rt_b_recv_stash_put",
        "rt_b_recv_stash_take",
        "rt_b_recv_timeout",
        "rt_b_reverse",
        "rt_b_secret_slot_tls13_open",
        "rt_b_secret_slot_tls13_seal",
        "rt_b_self",
        "rt_b_send",
        "rt_b_sha256",
        "rt_b_shm_ring_attach",
        "rt_b_shm_ring_call",
        "rt_b_shm_ring_close",
        "rt_b_slice",
        "rt_b_slice_eq",
        "rt_b_slice_len",
        "rt_b_slice_ref",
        "rt_b_slice_to_string",
        "rt_b_slice_to_symbol",
        "rt_b_slicep",
        "rt_b_spawn",
        "rt_b_str",
        "rt_b_strbuf_clear",
        "rt_b_strbuf_len",
        "rt_b_strbuf_new",
        "rt_b_strbuf_push_backref",
        "rt_b_strbuf_push_byte",
        "rt_b_strbuf_push_f32",
        "rt_b_strbuf_push_f64",
        "rt_b_strbuf_push_i64",
        "rt_b_strbuf_push_slice",
        "rt_b_strbuf_push_str",
        "rt_b_strbuf_push_u16",
        "rt_b_strbuf_push_u32",
        "rt_b_strbuf_push_u56",
        "rt_b_strbuf_push_u64",
        "rt_b_strbuf_to_str",
        "rt_b_strbufp",
        "rt_b_string_append",
        "rt_b_string_downcase",
        "rt_b_string_eq_at",
        "rt_b_string_find",
        "rt_b_string_join",
        "rt_b_string_length",
        "rt_b_string_ref",
        "rt_b_string_to_number",
        "rt_b_string_to_symbol",
        "rt_b_stringp",
        "rt_b_sub",
        "rt_b_substring",
        "rt_b_sym",
        "rt_b_symbol_to_string",
        "rt_b_symbolp",
        "rt_b_sys_argv",
        "rt_b_sys_exec",
        "rt_b_sys_fd_read_bytes",
        "rt_b_sys_fd_read_exact_ptr",
        "rt_b_sys_fd_read_ptr",
        "rt_b_sys_fd_write_bytes",
        "rt_b_sys_fd_write_ptr",
        "rt_b_sys_getcwd",
        "rt_b_sys_lstat",
        "rt_b_sys_mkdir",
        "rt_b_sys_random_bytes",
        "rt_b_sys_readdir",
        "rt_b_sys_readlink",
        "rt_b_sys_rename",
        "rt_b_sys_stat",
        "rt_b_sys_time_ns",
        "rt_b_sys_unlink",
        "rt_b_sys_wall_seconds",
        "rt_b_u64",
        "rt_b_u64_to_i64",
        "rt_b_u64_not",
        "rt_b_u64_bswap",
        "rt_b_u64_add",
        "rt_b_u64_sub",
        "rt_b_u64_mul",
        "rt_b_u64_mulhi",
        "rt_b_u64_div",
        "rt_b_u64_rem",
        "rt_b_u64_add_carry",
        "rt_b_u64_sub_borrow",
        "rt_b_u64_and",
        "rt_b_u64_or",
        "rt_b_u64_xor",
        "rt_b_u64_shl",
        "rt_b_u64_shr",
        "rt_b_u64_sar",
        "rt_b_u64_rotl",
        "rt_b_u64_rotr",
        "rt_b_u64_eq",
        "rt_b_u64_lt",
        "rt_b_u64_le",
        "rt_b_u64_gt",
        "rt_b_u64_ge",
        "rt_w1d_u64_to_val",
        "rt_w1d_i64_to_val",
        "rt_b_u8_vec_adc_rows",
        "rt_b_u8_vec_copy_str",
        "rt_b_u8_vec_find",
        "rt_b_u8_vec_from_list",
        "rt_b_u8_vec_hamming_rows",
        "rt_b_u8_vec_len",
        "rt_b_u8_vec_make",
        "rt_b_u8_vec_ref",
        "rt_b_u8_vec_set",
        "rt_b_u8_vec_sum",
        "rt_b_u8_vec_u16_at",
        "rt_b_u8_vec_u32_at",
        "rt_b_u8_vec_u56_at",
        "rt_b_u8_vecp",
        "rt_b_unix_accept",
        "rt_b_unix_close",
        "rt_b_unix_connect",
        "rt_b_unix_listen",
        "rt_b_unix_read_line",
        "rt_b_unix_read_line_bounded",
        "rt_b_unix_write",
        "rt_b_unix_write_bounded",
        "rt_b_uring_batch_pread_u8",
        "rt_b_uring_batch_pwrite_sync",
        "rt_b_uring_close",
        "rt_b_uring_open",
        "rt_b_uring_probe",
        "rt_b_uring_ring_pread_u8",
        "rt_b_uring_ring_pwrite_sync",
        "rt_b_vec",
        "rt_b_vec_len",
        "rt_b_vec_make",
        "rt_b_vec_ref",
        "rt_b_vec_set",
        "rt_b_vecp",
        "rt_b_vecx_append",
        "rt_b_vecx_drop",
        "rt_b_vecx_push",
        "rt_b_vecx_sub",
        "rt_b_vecx_tail",
        "rt_b_vecx_take",
        "rt_b_write_elf_raw",
        "rt_b_write_file",
        "rt_b_write_stdout",
        "rt_b_xa_jit_call",
        "rt_b_xa_jit_sandbox",
        "rt_b_xa_jit_sandbox_isolated",
        "rt_b_xa_jit_sandbox_stats",
        "rt_b_xa_try",
        "rt_call_clo",
        "rt_div2",
        "rt_ext_bytes_cmp_str_range",
        "rt_ext_bytes_crc32c",
        "rt_ext_bytes_eq",
        "rt_ext_bytes_eq_str_at",
        "rt_ext_bytes_len",
        "rt_ext_bytes_u16_at",
        "rt_ext_bytes_u32_at",
        "rt_ext_bytes_u8_at",
        "rt_i64_to_val",
        "rt_mod2",
        "rt_mul2",
        "rt_mut_bytes_color_conv",
        "rt_mut_bytes_copy_from",
        "rt_mut_bytes_fill",
        "rt_mut_bytes_len",
        "rt_mut_bytes_png_unfilter",
        "rt_mut_bytes_set_i64",
        "rt_mut_bytes_set_u16",
        "rt_mut_bytes_set_u32",
        "rt_mut_bytes_set_u8",
        "rt_mut_bytes_swizzle4",
        "rt_mut_bytes_u16_at",
        "rt_mut_bytes_u32_at",
        "rt_mut_bytes_u8_at",
        "rt_mut_bytes_yuv420_to_rgba",
        "rt_neg",
        "rt_sub2"
      ]
    ) === null)))
  );
}

/**
 * True when `r` is caller-saved (`< 19`) and every SSA name in `ns` is also held in a root register (`x19..x22`) of `st`
 * (so refining `r` to constant nil/t cannot lose any live root).
 */
// local
/** @param {readonly unknown[]} st @param {bigint} r @param {readonly unknown[]} ns @returns {boolean} */
function xavA64CspHeldElsewhereP(st, r, ns) {
  return (
    (r < 19n)
      ? xavListFold(
        ((ok, nm) => {
          return (al_truthy(ok) ? xavA64CspRegHasOtherP(st, 19n, 23n, -1n, nm) : null);
        }),
        true,
        ns
      )
      : null
  );
}

/** True when any GPR in `[i, e)` other than `skip` holds SSA name `nm`. */
// local
/** @param {readonly unknown[]} st @param {bigint} i @param {bigint} e @param {bigint} skip @returns {boolean} */
function xavA64CspRegHasOtherP(st, i, e, skip, nm) {
  if ((i >= e)) {
    return null;
  } else if (((!(i === skip)) && al_truthy(xavA64CspTokHasP(al_at(st, i), nm)))) {
    return true;
  } else {
    return xavA64CspRegHasOtherP(st, al_wrap((i + 1n)), e, skip, nm);
  }
}

/** True when machine block `b` is a short edge-store/trampoline block (`<= 3` instructions ending in unconditional `b`). */
// local
/** @param {readonly unknown[]} v @param {readonly unknown[]} cfg @param {bigint} b @returns {boolean} */
function xavA64CspEdgeBlkP(v, cfg, b) {
  const bs = al_at(al_at(cfg, 0n), b);
  const be = al_at(al_at(cfg, 1n), b);
  return (
    al_bool((be > bs)) &&
    (al_bool((al_wrap((be - bs)) <= 3n)) && al_eq(head(al_at(v, al_wrap((be - 1n)))), sym("b")))
  );
}

/**
 * Refine GPR `r` in `st` to constant `(k . k)` along a proven equality edge when `r` is not a frame address or
 * clobbered/stale, and either `r` is unnamed/non-GC-safe or (`edge-p` and `r < 19`) `k` is nil/t (`7`/`15`) and
 * `r`'s SSA names are dead at `bid` or still held in a root register.
 */
// local
/** @param {readonly unknown[]} st @param {bigint} r @param {bigint} k @param {readonly unknown[]} ax @param {bigint} bid @param {boolean} edgeP @returns {readonly unknown[]} */
function xavA64CspRefineConst(st, r, k, ax, bid, edgeP) {
  if (((r < 0n) || (r >= 31n))) {
    return st;
  } else {
    const cur = al_at(st, r);
    const gcs = al_at(ax, 8n);
    if ((al_truthy(xavA64CspFrameTokP(cur)) || al_eq(cur, sym("clob")) || al_eq(cur, sym("stale")))) {
      return st;
    } else if ((!(al_truthy(xavA64CspGcSafeP(cur, gcs))))) {
      return mapPut(st, r, cons(sym("k"), k));
    } else if ((al_truthy(edgeP) &&
      (r < 19n) &&
      ((k === 7n) || (k === 15n)) &&
      (al_truthy(xavA64CspTokDeadAtP(cur, ax, bid)) ||
        al_truthy(xavA64CspHeldElsewhereP(st, r, xavA64CspTnames(cur)))))) {
      return mapPut(st, r, cons(sym("k"), k));
    } else {
      return st;
    }
  }
}

/** Refine a register (and both inputs of a preceding `orr-r`, skipping pure stores) on a proven zero-tag (`(r & 7) == 0`) edge. */
// local
/** @param {readonly unknown[]} st @param {readonly unknown[]} v @param {bigint} ps @param {bigint} idx @param {bigint} r @param {ReadonlyMap<unknown, unknown>} gcs @returns {readonly unknown[]} */
function xavA64CspRefineTag0Pair(st, v, ps, idx, r, gcs) {
  const s1 = xavA64CspRefineTag0(st, r, gcs);
  const j0 = (
    ((idx > al_wrap((ps + 1n))) &&
      al_truthy(member(head(al_at(v, al_wrap((idx - 1n)))), [sym("stur-x"), sym("str-x"), sym("stp-off")])))
      ? al_wrap((idx - 2n))
      : al_wrap((idx - 1n))
  );
  if ((j0 >= ps)) {
    const p2 = al_at(v, j0);
    if ((al_eq(head(p2), sym("orr-r")) &&
      al_equal(xavI1(p2), r) &&
      al_truthy(fixnump(xavI2(p2))) &&
      al_truthy(fixnump(xavI3(p2))))) {
      return xavA64CspRefineTag0(xavA64CspRefineTag0(s1, xavI2(p2), gcs), xavI3(p2), gcs);
    } else {
      return s1;
    }
  } else {
    return s1;
  }
}

/** Target AIR block id of `b` (or of its single unconditional `(b L)` target when `b` is a 1-instruction trampoline). */
// local
/** @param {readonly unknown[]} v @param {readonly unknown[]} cfg @param {readonly unknown[]} ax @param {bigint} b @param {bigint} bid @returns {bigint} */
function xavA64CspTrampBid(v, cfg, ax, b, bid) {
  const bs = al_at(al_at(cfg, 0n), b);
  const be = al_at(al_at(cfg, 1n), b);
  const su = al_at(al_at(cfg, 3n), b);
  if (((al_wrap((be - bs)) === 1n) &&
    al_eq(head(al_at(v, bs)), sym("b")) &&
    pairp(su) &&
    (tail(su) === null))) {
    const s2 = al_at(al_at(cfg, 0n), head(su));
    const tw = al_at(al_at(ax, 2n), s2);
    if (vecp(tw)) {
      return al_at(tw, 0n);
    } else {
      return bid;
    }
  } else {
    return bid;
  }
}

/**
 * Path-sensitive constant and tag-000 refinement on CFG edge `p -> b` from predecessor `p`'s terminating branch:
 * `cbz`/`cbnz` proves `r == 0` on the zero edge (and `(src & 7) == 0` after `and-bm r src 0 2`); `cmp-i r K` +
 * `bcond eq/ne` proves `r == K` on the equal edge; `tst-bm r 0 2` + `bcond eq/ne` proves `(r & 7) == 0` on the
 * zero-tag edge (and both inputs of a preceding `orr-r`).
 */
// local
/** @param {readonly unknown[]} st @param {readonly unknown[]} v @param {readonly unknown[]} cfg @param {bigint} p @param {bigint} b @param {readonly unknown[]} ax @param {bigint} bid @returns {readonly unknown[]} */
function xavA64CspEdgeRefine(st, v, cfg, p, b, ax, bid) {
  const ps = al_at(al_at(cfg, 0n), p);
  const pe = al_at(al_at(cfg, 1n), p);
  const bs = al_at(al_at(cfg, 0n), b);
  const li = ((pe > ps) ? al_at(v, al_wrap((pe - 1n))) : null);
  const op = (pairp(li) ? head(li) : null);
  const tgt = (pairp(li) ? xavA64CspBrTgt(li) : null);
  const blbl = (al_eq(head(al_at(v, bs)), sym("lbl")) ? xavI1(al_at(v, bs)) : null);
  const taken = (al_bool((!(tgt === null))) && (al_bool((!(blbl === null))) && al_equal(tgt, blbl)));
  const fall = al_bool((b === al_wrap((p + 1n))));
  const bid2 = xavA64CspTrampBid(v, cfg, ax, b, bid);
  const gcs = al_at(ax, 8n);
  if (((li === null) || (al_truthy(taken) && al_truthy(fall)))) {
    return st;
  } else if ((((al_eq(op, sym("cbz")) && al_truthy(taken)) || (al_eq(op, sym("cbnz")) && al_truthy(fall))) &&
    al_truthy(fixnump(xavI1(li))))) {
    const r = xavI1(li);
    const s1 = xavA64CspRefineConst(st, r, 0n, ax, bid2, xavA64CspEdgeBlkP(v, cfg, b));
    if ((al_wrap((pe - 1n)) > ps)) {
      const prev = al_at(v, al_wrap((pe - 2n)));
      if ((al_eq(head(prev), sym("and-bm")) &&
        al_equal(xavI1(prev), r) &&
        al_truthy(fixnump(xavI2(prev))) &&
        al_equal(xavI3(prev), 0n) &&
        al_equal(xavI4(prev), 2n))) {
        return xavA64CspRefineTag0Pair(s1, v, ps, al_wrap((pe - 2n)), xavI2(prev), gcs);
      } else {
        return s1;
      }
    } else {
      return s1;
    }
  } else if ((al_eq(op, sym("bcond")) && (al_wrap((pe - 1n)) > ps))) {
    const prev = al_at(v, al_wrap((pe - 2n)));
    const cc = xavI1(li);
    if ((al_eq(head(prev), sym("cmp-i")) &&
      al_truthy(fixnump(xavI1(prev))) &&
      al_truthy(fixnump(xavI2(prev))) &&
      ((al_truthy(taken) && al_equal(cc, "eq")) || (al_truthy(fall) && al_equal(cc, "ne"))))) {
      const r = xavI1(prev);
      const k = xavI2(prev);
      const s1 = xavA64CspRefineConst(st, r, k, ax, bid2, xavA64CspEdgeBlkP(v, cfg, b));
      if (((k === 0n) && (al_wrap((pe - 2n)) > ps))) {
        const p2 = al_at(v, al_wrap((pe - 3n)));
        if ((al_eq(head(p2), sym("and-bm")) &&
          al_equal(xavI1(p2), r) &&
          al_truthy(fixnump(xavI2(p2))) &&
          al_equal(xavI3(p2), 0n) &&
          al_equal(xavI4(p2), 2n))) {
          return xavA64CspRefineTag0Pair(s1, v, ps, al_wrap((pe - 3n)), xavI2(p2), gcs);
        } else {
          return s1;
        }
      } else {
        return s1;
      }
    } else if ((al_eq(head(prev), sym("tst-bm")) &&
      al_truthy(fixnump(xavI1(prev))) &&
      al_equal(xavI2(prev), 0n) &&
      al_equal(xavI3(prev), 2n) &&
      ((al_truthy(taken) && al_equal(cc, "eq")) || (al_truthy(fall) && al_equal(cc, "ne"))))) {
      return xavA64CspRefineTag0Pair(st, v, ps, al_wrap((pe - 2n)), xavI1(prev), gcs);
    } else {
      return st;
    }
  } else {
    return st;
  }
}

/** True when AIR block `bid` is a pure trap block (terminator is `trap`). */
// local
/** @param {readonly unknown[]} af @param {bigint} bid @returns {boolean} */
function xavA64CspTrapBlkP(af, bid) {
  const b = al_at(al_at(af, 10n), bid);
  const term = al_at(b, 4n);
  return (pairp(term) && al_equal(nth(1n, term), "trap"));
}

/** Find the single source variable of `(l.eq (l.and (l.val.bits X) (i 7)) (i 0))` defining `cond-nm` in block `b`, or nil. */
// local
/** @param {readonly unknown[]} b @param {string} condNm @param {string} wantOp @returns {unknown} */
function xavA64CspFixGuardVar(b, condNm, wantOp) {
  const defs = xavListFold(
    ((m, pi) => {
      if ((pairp(nth(0n, pi)) && pairp(head(nth(0n, pi))))) {
        return mapPut(m, head(head(nth(0n, pi))), pi);
      } else {
        return m;
      }
    }),
    new Map(),
    al_at(b, 3n)
  );
  const p1 = al_map_get_or(defs, condNm, null);
  if ((pairp(p1) &&
    al_equal(nth(1n, p1), wantOp) &&
    (xavListLen(nth(2n, p1)) === 2n) &&
    symbolp(nth(0n, nth(2n, p1))) &&
    al_equal(nth(1n, nth(2n, p1)), [sym("i"), 0n]))) {
    const p2 = al_map_get_or(defs, al_str(nth(0n, nth(2n, p1))), null);
    if ((pairp(p2) &&
      al_equal(nth(1n, p2), "l.and") &&
      (xavListLen(nth(2n, p2)) === 2n) &&
      symbolp(nth(0n, nth(2n, p2))) &&
      al_equal(nth(1n, nth(2n, p2)), [sym("i"), 7n]))) {
      const p3 = al_map_get_or(defs, al_str(nth(0n, nth(2n, p2))), null);
      if ((pairp(p3) &&
        al_equal(nth(1n, p3), "l.val.bits") &&
        (xavListLen(nth(2n, p3)) === 1n) &&
        symbolp(nth(0n, nth(2n, p3))))) {
        return al_str(nth(0n, nth(2n, p3)));
      } else {
        return al_str(nth(0n, nth(2n, p2)));
      }
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Walk the straight-line dominator guard chain from block `bid` (at most `fuel` steps) and mark every value proven
 * `(X & 7) == 0` by a trap guard as `b1` (pointer-free fixnum) in `m`.
 */
// local
/** @param {readonly unknown[]} af @param {ReadonlyMap<unknown, unknown>} eqv @param {bigint} bid @param {bigint} fuel @param {ReadonlyMap<unknown, unknown>} m @returns {ReadonlyMap<unknown, unknown>} */
function xavA64CspEntryFixNames(af, eqv, bid, fuel, m) {
  if (((fuel <= 0n) || (bid < 0n) || (bid >= al_at(af, 6n)))) {
    return m;
  } else {
    const b = al_at(al_at(af, 10n), bid);
    const term = al_at(b, 4n);
    const es = al_at(al_at(af, 7n), bid);
    if ((pairp(term) &&
      al_equal(nth(1n, term), "br") &&
      (xavListLen(es) === 2n) &&
      pairp(nth(2n, term)) &&
      symbolp(nth(0n, nth(2n, term))))) {
      const t0 = head(nth(0n, es));
      const t1 = head(nth(1n, es));
      const cn = al_str(nth(0n, nth(2n, term)));
      if ((al_truthy(xavA64CspTrapBlkP(af, t1)) && (!(al_truthy(xavA64CspTrapBlkP(af, t0)))))) {
        const v = xavA64CspFixGuardVar(b, cn, "l.eq");
        return xavA64CspEntryFixNames(af, eqv, t0, al_wrap((fuel - 1n)), (stringp(v) ? mapPut(m, xavA64CspRoot(eqv, v, 16n), sym("tag0")) : m));
      } else if ((al_truthy(xavA64CspTrapBlkP(af, t0)) && (!(al_truthy(xavA64CspTrapBlkP(af, t1)))))) {
        const v = xavA64CspFixGuardVar(b, cn, "l.ne");
        return xavA64CspEntryFixNames(af, eqv, t1, al_wrap((fuel - 1n)), (stringp(v) ? mapPut(m, xavA64CspRoot(eqv, v, 16n), sym("tag0")) : m));
      } else {
        return m;
      }
    } else {
      return m;
    }
  }
}

/**
 * Token of `(csel rd rn rm cc)` from operand tokens `a` and `b` (depth-1 `csel` token only when at least one operand
 * carries a value name, else `tjoin` so loop fixpoints cannot oscillate).
 */
// local
/** @param {ReadonlyMap<unknown, unknown>} gcs @returns {unknown} */
function xavA64CspCselTok(a, b, gcs) {
  if ((al_truthy(xavA64CspFrameTokP(a)) || al_truthy(xavA64CspFrameTokP(b)))) {
    return sym("fpu");
  } else if ((al_truthy(xavA64CspTcTokP(a)) || al_truthy(xavA64CspTcTokP(b)))) {
    return sym("tcu");
  } else if ((al_eq(a, sym("clob")) || al_eq(b, sym("clob")))) {
    return sym("clob");
  } else if ((al_eq(a, sym("stale")) || al_eq(b, sym("stale")))) {
    return sym("stale");
  } else if (al_equal(a, b)) {
    return a;
  } else if (((pairp(a) && al_eq(head(a), sym("csel"))) || (pairp(b) && al_eq(head(b), sym("csel"))))) {
    return xavA64CspTjoin(a, b, gcs);
  } else if ((pairp(xavA64CspTnames(a)) || pairp(xavA64CspTnames(b)))) {
    return [sym("csel"), a, b];
  } else {
    return xavA64CspTjoin(a, b, gcs);
  }
}

/**
 * Def-map entries for `dup` ranges (and shrink-wrapped loop-header copies of `[4, pp)`) that copy a single-result
 * `l.load (type val)` instruction: the copied `ldur-x`/`ldr-x` defines a weak token of the AIR load's destination so
 * joins with the hot path preserve GC-safety.
 */
// local
/** @param {readonly unknown[]} af @param {readonly unknown[]} v @param {readonly unknown[]} ov @param {ReadonlyMap<unknown, unknown>} eqv @param {ReadonlyMap<unknown, unknown>} dm @param {bigint} j @param {bigint} n @returns {ReadonlyMap<unknown, unknown>} */
function xavA64CspDupValDefs(af, v, ov, eqv, dm, j, n) {
  const dm1 = xavA64CspDupValDefsLoop(af, v, ov, eqv, dm, j, n);
  return xavA64CspSwValDefs(af, v, dm1, n);
}

/** Loop of xav-a64-csp-dup-val-defs over `dup` ranges in v[j, n). */
// local
/** @param {readonly unknown[]} af @param {readonly unknown[]} v @param {readonly unknown[]} ov @param {ReadonlyMap<unknown, unknown>} eqv @param {ReadonlyMap<unknown, unknown>} dm @param {bigint} j @param {bigint} n @returns {ReadonlyMap<unknown, unknown>} */
function xavA64CspDupValDefsLoop(af, v, ov, eqv, dm, j, n) {
  if ((j >= n)) {
    return dm;
  } else {
    const ow = al_at(ov, j);
    const ins = al_at(v, j);
    const pi = (
      (vecp(ow) &&
        al_equal(al_at(ow, 2n), "dup") &&
        al_truthy(member(head(ins), [sym("ldur-x"), sym("ldr-x")])))
        ? xavA64CspAirIns(af, al_at(ow, 0n), al_at(ow, 1n))
        : null
    );
    return xavA64CspDupValDefsLoop(af, v, ov, eqv, (
      (pairp(pi) &&
        al_equal(nth(1n, pi), "l.load") &&
        pairp(nth(0n, pi)) &&
        (tail(nth(0n, pi)) === null) &&
        al_equal(tail(head(nth(0n, pi))), "val") &&
        al_truthy(fixnump(xavI1(ins))) &&
        (xavI1(ins) >= 0n) &&
        (xavI1(ins) < 31n) &&
        (!dm.has(j)))
        ? (() => {
          const rt = xavA64CspRoot(eqv, head(head(nth(0n, pi))), 16n);
          return mapPut(dm, j, [cons(cons(sym("w"), rt), cons(xavI1(ins), null))]);
        })()
        : dm
    ), al_wrap((j + 1n)), n);
  }
}

/** Index of the first `(stp-pre 29 30 31 -2)` in v[i, n), or -1. */
// local
/** @param {readonly unknown[]} v @param {bigint} i @param {bigint} n @returns {bigint} */
function xavA64CspFindPush(v, i, n) {
  if ((i >= n)) {
    return -1n;
  } else if (al_equal(al_at(v, i), [sym("stp-pre"), 29n, 30n, 31n, -2n])) {
    return i;
  } else {
    return xavA64CspFindPush(v, al_wrap((i + 1n)), n);
  }
}

/** Index of the first unconditional `(b L)` in v[i, hi), or -1. */
// local
/** @param {readonly unknown[]} v @param {bigint} i @param {bigint} hi @returns {bigint} */
function xavA64CspFindB(v, i, hi) {
  if ((i >= hi)) {
    return -1n;
  } else if (al_eq(head(al_at(v, i)), sym("b"))) {
    return i;
  } else {
    return xavA64CspFindB(v, al_wrap((i + 1n)), hi);
  }
}

/** Index of `(lbl L)` in v[i, n), or -1. */
// local
/** @param {readonly unknown[]} v @param {bigint} i @param {bigint} n @returns {bigint} */
function xavA64CspFindLbl(v, i, n, lbl) {
  if ((i >= n)) {
    return -1n;
  } else if ((al_eq(head(al_at(v, i)), sym("lbl")) && al_equal(xavI1(al_at(v, i)), lbl))) {
    return i;
  } else {
    return xavA64CspFindLbl(v, al_wrap((i + 1n)), n, lbl);
  }
}

/** Map `offset -> val-root-name` for every `val`-anchored `(ldur-x r base off)` in the shrink-wrap prefix v[i, pp). */
// local
/** @param {readonly unknown[]} af @param {readonly unknown[]} v @param {ReadonlyMap<unknown, unknown>} dm @param {bigint} i @param {bigint} pp @param {ReadonlyMap<unknown, unknown>} m @returns {ReadonlyMap<unknown, unknown>} */
function xavA64CspSwPrefixLoads(af, v, dm, i, pp, m) {
  if ((i >= pp)) {
    return m;
  } else {
    const ins = al_at(v, i);
    const ws = al_map_get_or(dm, i, null);
    const vt = al_at(af, 3n);
    return xavA64CspSwPrefixLoads(af, v, dm, al_wrap((i + 1n)), pp, (
      (al_eq(head(ins), sym("ldur-x")) &&
        al_truthy(fixnump(xavI3(ins))) &&
        pairp(ws) &&
        pairp(head(head(ws))) &&
        al_equal(al_map_get_or(vt, tail(head(head(ws))), ""), "val"))
        ? mapPut(m, xavI3(ins), tail(head(head(ws))))
        : m
    ));
  }
}

/**
 * Bind unanchored `(ldur-x r base off)` instructions in a shrink-wrapped loop header v[i, ji) whose offset matches a
 * `val`-anchored load in `[4, pp)` (the loop header is a shrink-wrap copy of `[4, pp)` jumping into `join_lbl`).
 */
// local
/** @param {readonly unknown[]} v @param {ReadonlyMap<unknown, unknown>} om @param {ReadonlyMap<unknown, unknown>} dm @param {bigint} i @param {bigint} ji @returns {ReadonlyMap<unknown, unknown>} */
function xavA64CspSwHdrLoads(v, om, dm, i, ji) {
  if ((i >= ji)) {
    return dm;
  } else {
    const ins = al_at(v, i);
    const rt = (
      (al_eq(head(ins), sym("ldur-x")) &&
        al_truthy(fixnump(xavI3(ins))) &&
        (!dm.has(i)) &&
        al_truthy(fixnump(xavI1(ins))) &&
        (xavI1(ins) >= 0n) &&
        (xavI1(ins) < 31n))
        ? al_map_get_or(om, xavI3(ins), null)
        : null
    );
    return xavA64CspSwHdrLoads(v, om, (stringp(rt) ? mapPut(dm, i, [cons(cons(sym("w"), rt), cons(xavI1(ins), null))]) : dm), al_wrap((i + 1n)), ji);
  }
}

/** Add weak `val` defs symmetrically between the shrink-wrap prefix `[4, pp)` and loop-header copy `[bi+1, ji)`. */
// local
/** @param {readonly unknown[]} af @param {readonly unknown[]} v @param {ReadonlyMap<unknown, unknown>} dm @param {bigint} n @returns {ReadonlyMap<unknown, unknown>} */
function xavA64CspSwValDefs(af, v, dm, n) {
  const pp = xavA64CspFindPush(v, 0n, n);
  if ((pp <= 4n)) {
    return dm;
  } else {
    const bi = xavA64CspFindB(v, pp, ((al_wrap((pp + 100n)) < n) ? al_wrap((pp + 100n)) : n));
    const ji = ((bi >= 0n) ? xavA64CspFindLbl(v, al_wrap((bi + 1n)), n, xavI1(al_at(v, bi))) : -1n);
    if (((bi >= 0n) && (ji > al_wrap((bi + 1n))) && (al_wrap((ji - bi)) < 256n))) {
      const om1 = xavA64CspSwPrefixLoads(af, v, dm, 4n, pp, new Map());
      const om2 = xavA64CspSwPrefixLoads(af, v, dm, al_wrap((bi + 1n)), ji, new Map());
      const dm1 = ((al_len(om1) > 0n) ? xavA64CspSwHdrLoads(v, om1, dm, al_wrap((bi + 1n)), ji) : dm);
      if ((al_len(om2) > 0n)) {
        return xavA64CspSwHdrLoads(v, om2, dm1, 4n, pp);
      } else {
        return dm1;
      }
    } else {
      return dm;
    }
  }
}

/**
 * Collect all rename chains from block `x` to `bid` (both direct edges and paths through codeless/0-inst blocks):
 * fast path when `x` has a direct edge to `bid` (instant `nil` when `bid` has no params; 1-hop codeless check else),
 * else BFS up to 16 visits.
 */
// local
/** @param {readonly unknown[]} ax @param {bigint} x @param {bigint} bid @returns {unknown} */
function xavA64CspEdgePaths(ax, x, bid) {
  const af = al_at(ax, 0n);
  const es = al_at(al_at(af, 7n), x);
  const hit = xavA64CspAlist(bid, es);
  const bps = al_at(al_at(al_at(af, 10n), bid), 2n);
  if ((pairp(hit) && (bps === null))) {
    return [null];
  } else if (pairp(hit)) {
    const d1 = [xavA64CspEdgesRen(ax, es, bid)];
    const found = xavListFold(
      ((acc, e2) => {
        const u = head(e2);
        if (((u === bid) ||
          (!(al_truthy(xavA64CspCodelessP(ax, u, 0n)) ||
            (al_len(al_at(al_at(al_at(af, 10n), u), 6n)) === 0n))))) {
          return acc;
        } else {
          const es2 = al_at(al_at(af, 7n), u);
          if (pairp(xavA64CspAlist(bid, es2))) {
            return cons([xavA64CspEdgesRen(ax, es, u), xavA64CspEdgesRen(ax, es2, bid)], acc);
          } else {
            return acc;
          }
        }
      }),
      [d1],
      es
    );
    if ((tail(found) === null)) {
      return d1;
    } else {
      return [xavA64CspMergeRenChains(found, null)];
    }
  } else {
    const found0 = xavA64CspEdgeBfsAll(ax, bid, [x], null, mapPut(new Map(), x, cons(-1n, null)), 0n, null, null);
    const found = (
      (found0 === null)
        ? xavA64CspEdgeBfsAll(ax, bid, [x], null, mapPut(new Map(), x, cons(-1n, null)), 0n, null, true)
        : found0
    );
    if ((found === null)) {
      return sym("none");
    } else if ((tail(found) === null)) {
      return head(found);
    } else {
      return [xavA64CspMergeRenChains(found, null)];
    }
  }
}

/**
 * True when AIR block `u` is a pure branch-only block (only pure comparison/bit-test/const ops and `br`/`jump`
 * terminator) that jump-threading can legally skip on an edge.
 */
// local
/** @param {readonly unknown[]} af @param {bigint} u @returns {boolean} */
function xavA64CspPureBrBlkP(af, u) {
  const b = al_at(al_at(af, 10n), u);
  const term = al_at(b, 4n);
  return (
    pairp(term)
      ? (
        al_truthy(member(nth(1n, term), ["br", "jump"]))
          ? xavListFold(
            ((ok, pi) => {
              return (
                al_truthy(ok)
                  ? member(
                    nth(1n, pi),
                    [
                      "l.val.bits",
                      "l.fix.word",
                      "l.and",
                      "l.or",
                      "l.xor",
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
                      "h.is",
                      "h.const"
                    ]
                  )
                  : null
              );
            }),
            true,
            al_at(b, 3n)
          )
          : null
      )
      : null
  );
}

/** BFS collecting all paths from `cur` to `bid` through codeless (or when `br-ok`, pure branch-only) blocks onto `acc`. */
// local
/** @param {readonly unknown[]} ax @param {bigint} bid @param {readonly unknown[]} cur @param {readonly unknown[]} nxt @param {ReadonlyMap<unknown, unknown>} par @param {bigint} k @param {readonly unknown[]} acc @param {boolean} brOk @returns {readonly unknown[]} */
function xavA64CspEdgeBfsAll(ax, bid, cur, nxt, par, k, acc, brOk) {
  if (((cur === null) && (nxt === null))) {
    return acc;
  } else if ((cur === null)) {
    return xavA64CspEdgeBfsAll(ax, bid, reverse(nxt), null, par, k, acc, brOk);
  } else if ((k > (al_truthy(brOk) ? 8n : 16n))) {
    return acc;
  } else {
    const af = al_at(ax, 0n);
    const u = head(cur);
    const es = al_at(al_at(af, 7n), u);
    const hit = xavA64CspAlist(bid, es);
    const acc1 = (pairp(hit) ? cons(xavA64CspEdgeChain(ax, par, u, [xavA64CspEdgesRen(ax, es, bid)]), acc) : acc);
    const r = xavListFold(
      ((a, e2) => {
        const v2 = head(e2);
        if (((v2 === bid) ||
          head(a).has(v2) ||
          (!(al_truthy(xavA64CspCodelessP(ax, v2, 0n)) ||
            (al_len(al_at(al_at(al_at(af, 10n), v2), 6n)) === 0n) ||
            (al_truthy(brOk) &&
              pairp(al_at(al_at(al_at(af, 10n), v2), 2n)) &&
              al_truthy(xavA64CspPureBrBlkP(af, v2))))))) {
          return a;
        } else {
          return cons(mapPut(head(a), v2, cons(u, tail(e2))), cons(v2, tail(a)));
        }
      }),
      cons(par, nxt),
      es
    );
    return xavA64CspEdgeBfsAll(ax, bid, tail(cur), tail(r), head(r), al_wrap((k + 1n)), acc1, brOk);
  }
}

/**
 * Merge multiple rename chains into one rename alist (keeping both slot-specific and spilled-param pairs, plus
 * `(slot (sel . specs) . to)` carrying the exact edge-argument specs for each slot-bound parameter).
 */
// local
/** @param {readonly unknown[]} chains @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavA64CspMergeRenChains(chains, acc) {
  if ((chains === null)) {
    return xavA64CspAddSelPairs(acc);
  } else {
    const lastAl = head(reverse(head(chains)));
    return xavA64CspMergeRenChains(tail(chains), append(lastAl, acc));
  }
}

/**
 * Attach `(slot (sel . specs) . (w . tp))` to rename alist `al` for each `(slot . tp)` with slot-bound incoming edge
 * arguments, where `specs` lists only the exact `(v . fa)` names and `(k . kw)` constants passed to `tp` across `al`.
 */
// local
/** @param {readonly unknown[]} al @returns {readonly unknown[]} */
function xavA64CspAddSelPairs(al) {
  const km = xavListFold(
    ((m, pr) => {
      if (((!al_truthy(fixnump(head(pr)))) &&
        pairp(head(pr)) &&
        al_eq(head(head(pr)), sym("k")) &&
        pairp(tail(pr)))) {
        const tp = tail(tail(pr));
        return mapPut(m, tp, cons(head(pr), al_map_get_or(m, tp, null)));
      } else {
        return m;
      }
    }),
    new Map(),
    al
  );
  const sm = xavListFold(
    ((m, pr) => {
      if ((al_truthy(fixnump(head(pr))) &&
        pairp(head(tail(pr))) &&
        al_eq(head(head(tail(pr))), sym("v")) &&
        pairp(tail(tail(pr))))) {
        const k = (al_str(head(pr)) + ":" + tail(tail(tail(pr))));
        const cur = al_map_get_or(m, k, [head(pr), tail(tail(tail(pr))), null]);
        return mapPut(m, k, [nth(0n, cur), nth(1n, cur), cons(head(tail(pr)), nth(2n, cur))]);
      } else {
        return m;
      }
    }),
    new Map(),
    al
  );
  return al_map_fold(((acc, _k, ent) => {
    const specs = append(nth(2n, ent), al_map_get_or(km, nth(1n, ent), null));
    if (pairp(specs)) {
      return cons(cons(nth(0n, ent), cons(cons(sym("sel"), specs), cons(sym("w"), nth(1n, ent)))), acc);
    } else {
      return acc;
    }
  }), al, sm);
}

/**
 * True when `x` is a `(csel op1 op2)` whose two operands each match an edge argument spec in `specs`
 * (`(v . nm)` by token name or `(k . kw)` by exact constant).
 */
// local
/** @param {readonly unknown[]} specs @param {ReadonlyMap<unknown, unknown>} gcs @returns {boolean} */
function xavA64CspSelMatchP(x, specs, gcs) {
  return (
    pairp(x)
      ? (
        al_eq(head(x), sym("csel"))
          ? (
            al_truthy(xavA64CspSelOpOkP(nth(1n, x), specs, gcs))
              ? xavA64CspSelOpOkP(nth(2n, x), specs, gcs)
              : null
          )
          : null
      )
      : null
  );
}

/** True when operand token `op` matches some `(v . nm)` or `(k . kw)` spec in `specs` (`tag0` matches only `tag0` specs). */
// local
/** @param {readonly unknown[]} specs @param {ReadonlyMap<unknown, unknown>} gcs @returns {boolean} */
function xavA64CspSelOpOkP(op, specs, gcs) {
  if ((specs === null)) {
    return null;
  } else if ((al_eq(head(head(specs)), sym("v")) &&
    (al_truthy(xavA64CspTokHasP(op, tail(head(specs)))) ||
      (al_eq(op, sym("tag0")) && al_eq(al_map_get_or(gcs, tail(head(specs)), null), sym("tag0")))))) {
    return true;
  } else if ((al_eq(head(head(specs)), sym("k")) && al_equal(op, head(specs)))) {
    return true;
  } else {
    return xavA64CspSelOpOkP(op, tail(specs), gcs);
  }
}

/** True when token `x` is a derived-pointer token (`dp` or `(dp . N)`). */
// local
/** @returns {boolean} */
function xavA64CspDpTokP(x) {
  return (al_eq(x, sym("dp")) || (pairp(x) && al_eq(head(x), sym("dp"))));
}

/** True when token `x` can hold a GC-managed heap pointer (or a pointer derived from one). */
// local
/** @param {ReadonlyMap<unknown, unknown>} gcs @returns {boolean} */
function xavA64CspPtrSrcP(x, vt, gcs) {
  if ((al_eq(x, sym("gcok")) || al_eq(x, sym("eroot")) || al_truthy(xavA64CspDpTokP(x)))) {
    return true;
  } else if ((pairp(x) && al_eq(head(x), sym("e")) && (tail(x) >= 19n) && (tail(x) <= 22n))) {
    return true;
  } else if ((pairp(x) && al_eq(head(x), sym("csel")))) {
    return al_or(xavA64CspPtrSrcP(nth(1n, x), vt, gcs), () => xavA64CspPtrSrcP(nth(2n, x), vt, gcs));
  } else if ((pairp(xavA64CspTnames(x)) && (!(al_eq(head(x), sym("f0")))))) {
    if (mapp(vt)) {
      return xavListFold(
        ((acc, nm) => {
          const g = al_map_get_or(gcs, nm, null);
          return (
            al_truthy(acc)
              ? acc
              : (
                al_eq(g, true) ||
                (
                  al_equal(al_map_get_or(vt, nm, "val"), "val") &&
                  al_bool((!(al_truthy(member(g, [sym("b1"), sym("tag0")])))))
                )
              )
          );
        }),
        null,
        xavA64CspTnames(x)
      );
    } else {
      return al_bool((!(al_truthy(xavA64CspFxkP(x, gcs)))));
    }
  } else {
    return null;
  }
}

/** True when joining `x` with an unknown/non-GC-safe token must preserve pointer staleness as `dp`. */
// local
/** @param {ReadonlyMap<unknown, unknown>} gcs @returns {boolean} */
function xavA64CspDpJoinP(x, gcs) {
  if ((al_eq(x, sym("gcok")) || al_eq(x, sym("eroot")) || al_truthy(xavA64CspDpTokP(x)))) {
    return true;
  } else if ((pairp(x) && al_eq(head(x), sym("e")) && (tail(x) >= 19n) && (tail(x) <= 22n))) {
    return true;
  } else if ((pairp(x) && al_eq(head(x), sym("csel")))) {
    return al_or(xavA64CspDpJoinP(nth(1n, x), gcs), () => xavA64CspDpJoinP(nth(2n, x), gcs));
  } else if (pairp(xavA64CspTnames(x))) {
    return (
      (!(al_eq(head(x), sym("f0"))))
        ? xavListFold(
          ((acc, nm) => {
            return (al_truthy(acc) ? acc : al_eq(al_map_get_or(gcs, nm, null), true));
          }),
          null,
          xavA64CspTnames(x)
        )
        : null
    );
  } else {
    return null;
  }
}

/** True when any GPR in bitmask `m` (from `r`) holds a pointer-bearing token in `st`. */
// local
/** @param {readonly unknown[]} st @param {bigint} m @param {bigint} r @param {ReadonlyMap<unknown, unknown>} gcs @returns {boolean} */
function xavA64CspMaskPtrP(st, m, r, vt, gcs) {
  if (((r >= 31n) || (m === 0n))) {
    return null;
  } else if (((!((m & xavBit(r)) === 0n)) && al_truthy(xavA64CspPtrSrcP(al_at(st, r), vt, gcs)))) {
    return true;
  } else {
    return xavA64CspMaskPtrP(st, m, al_wrap((r + 1n)), vt, gcs);
  }
}

/** True when any FP/SIMD register in bitmask `m` (from `r`) holds a pointer-bearing or stale token in `st`. */
// local
/** @param {readonly unknown[]} st @param {bigint} m @param {bigint} r @param {ReadonlyMap<unknown, unknown>} gcs @returns {boolean} */
function xavA64CspFpMaskPtrP(st, m, r, vt, gcs) {
  if (((r >= 32n) || (m === 0n))) {
    return null;
  } else if (((!((m & xavBit(r)) === 0n)) &&
    al_truthy((() => {
      const t1 = al_at(st, al_wrap((32n + r)));
      return (al_eq(t1, sym("stale")) ? true : xavA64CspPtrSrcP(t1, vt, gcs));
    })()))) {
    return true;
  } else {
    return xavA64CspFpMaskPtrP(st, m, al_wrap((r + 1n)), vt, gcs);
  }
}

/**
 * Token a Q store writes into each word: a vector constant keeps it, stale stays stale, pointer-bearing words become
 * derived pointers `(dp . N)`, else fresh.
 */
// local
/** @param {ReadonlyMap<unknown, unknown>} gcs @returns {unknown} */
function xavA64CspQtok(q, fr, vt, gcs) {
  if ((pairp(q) && al_eq(head(q), sym("k")))) {
    return q;
  } else if (al_eq(q, sym("stale"))) {
    return sym("stale");
  } else if (al_truthy(xavA64CspPtrSrcP(q, vt, gcs))) {
    return cons(sym("dp"), tail(fr));
  } else {
    return fr;
  }
}

/** Token kind (`stale`, `dp`, or nil) for a non-8B frame load of bytes [lo, hi) overlapping tracked 8B words in `fm`. */
// local
/** @param {ReadonlyMap<unknown, unknown>} fm @param {bigint} lo @param {bigint} hi @param {ReadonlyMap<unknown, unknown>} gcs @returns {unknown} */
function xavA64CspLoadOvTok(fm, lo, hi, vt, gcs) {
  return al_map_fold(((acc, k, t1) => {
    if (al_eq(acc, sym("stale"))) {
      return sym("stale");
    } else if (((k < hi) && (al_wrap((k + 8n)) > lo))) {
      if (al_eq(t1, sym("stale"))) {
        return sym("stale");
      } else if (al_truthy(xavA64CspPtrSrcP(t1, vt, gcs))) {
        return sym("dp");
      } else {
        return acc;
      }
    } else {
      return acc;
    }
  }), null, fm);
}

/**
 * State after load `ins` at `j` through a frame base of offset `o`: 8-byte X and D loads copy their word's token;
 * non-8B frame loads overlapping a stale or pointer-bearing tracked frame word propagate `stale` or `(dp . j)`, else fresh.
 */
// local
/** @param {readonly unknown[]} st @param {readonly unknown[]} ins @param {bigint} j @param {bigint} o @param {readonly unknown[]} cx @returns {readonly unknown[]} */
function xavA64CspStepLoad(st, ins, j, o, cx) {
  const op = head(ins);
  const ls = xavA64CspLoadSpan(ins);
  const w = al_wrap((o + head(tail(ls))));
  const wt = ((k) => {
    return al_map_get_or(al_at(st, 64n), k, ((k >= 16n) ? [sym("f"), j, 0n] : al_at(st, 65n)));
  });
  switch (op) {
    case sym("ldur-x"):
    case sym("ldr-x"):
    {
      return xavA64CspGset(st, xavI1(ins), wt(w));
    }
    case sym("ldur-d"):
    case sym("ldr-d"):
    {
      return mapPut(st, al_wrap((32n + xavI1(ins))), wt(w));
    }
    case sym("ldp-off"):
    {
      return xavA64CspGset(xavA64CspGset(st, xavI1(ins), wt(w)), xavI2(ins), wt(al_wrap((w + 8n))));
    }
    case sym("ldp-d-off"):
    {
      return mapPut(mapPut(st, al_wrap((32n + xavI1(ins))), wt(w)), al_wrap((32n + xavI2(ins))), wt(al_wrap((w + 8n))));
    }
    default:
    {
      const wm = xavA64GprWriteMask(ins);
      const fm = xavA64FpDestMask(ins);
      const ov = xavA64CspLoadOvTok(al_at(st, 64n), w, al_wrap((w + tail(tail(ls)))), al_at(cx, 2n), al_at(cx, 6n));
      if (al_eq(ov, sym("stale"))) {
        return xavA64CspFreshLoop(
          xavA64CspFreshLoop(st, wm, 0n, 31n, 0n, sym("stale")),
          fm,
          0n,
          32n,
          32n,
          sym("stale")
        );
      } else {
        return xavA64CspWriteFresh(st, wm, fm, j, 0n, al_eq(ov, sym("dp")));
      }
    }
  }
}

/** True when `ins` provably extracts only small non-pointer scalar bits (low <=8-bit mask/bitfield, `clz`, or `crc32c*`). */
// local
/** @param {readonly unknown[]} ins @returns {boolean} */
function xavA64CspNonPtrOpP(ins) {
  const op = head(ins);
  if (al_truthy(member(op, [sym("clz"), sym("crc32cb"), sym("crc32ch"), sym("crc32cw"), sym("crc32cx")]))) {
    return true;
  } else if (al_truthy(member(op, [sym("and-bm"), sym("and-bm0")]))) {
    return (
      al_equal(xavI3(ins), 0n)
        ? (
          al_truthy(fixnump(xavI4(ins)))
            ? (al_bool((xavI4(ins) >= 0n)) && al_bool((xavI4(ins) <= 7n)))
            : null
        )
        : null
    );
  } else if (al_truthy(member(op, [sym("ubfm"), sym("sbfm")]))) {
    return (
      al_truthy(fixnump(xavI3(ins)))
        ? (
          al_truthy(fixnump(xavI4(ins)))
            ? (al_bool((xavI3(ins) <= xavI4(ins))) && al_bool((al_wrap((xavI4(ins) - xavI3(ins))) <= 7n)))
            : null
        )
        : null
    );
  } else {
    return null;
  }
}

/** Stale any explicit ALU-derived pointer `(dp . N)` in root registers `[r, e)` at a safepoint. */
// local
/** @param {readonly unknown[]} st @param {bigint} r @param {bigint} e @returns {readonly unknown[]} */
function xavA64CspStaleDpRegs(st, r, e) {
  if ((r >= e)) {
    return st;
  } else if ((pairp(al_at(st, r)) && al_eq(head(al_at(st, r)), sym("dp")))) {
    return xavA64CspStaleDpRegs(mapPut(st, r, sym("stale")), al_wrap((r + 1n)), e);
  } else {
    return xavA64CspStaleDpRegs(st, al_wrap((r + 1n)), e);
  }
}

/**
 * True when token `x` can hold a GC-managed heap pointer that becomes stale if kept outside roots/GC slots across a
 * safepoint (`gcok`, entry root `(e . 19..22)`, a derived pointer `dp`/`(dp . N)`, a `val` token, or a `csel` with any
 * such operand).
 */
// local
/** @param {ReadonlyMap<unknown, unknown>} vt @param {ReadonlyMap<unknown, unknown>} raw @returns {boolean} */
function xavA64CspStaleTokP(x, vt, raw) {
  if ((al_eq(x, sym("gcok")) || al_eq(x, sym("eroot")) || al_truthy(xavA64CspDpTokP(x)))) {
    return true;
  } else if ((pairp(x) && al_eq(head(x), sym("e")) && (tail(x) >= 19n) && (tail(x) <= 22n))) {
    return true;
  } else if ((pairp(x) && al_eq(head(x), sym("csel")))) {
    return al_or(xavA64CspStaleTokP(nth(1n, x), vt, raw), () => xavA64CspStaleTokP(nth(2n, x), vt, raw));
  } else {
    return xavA64CspValTokP(x, vt, raw);
  }
}

/**
 * Map of label ids defined inside `v[k, ce)` to their instruction index, so cold-tail exit reachability resolves
 * internal forward and backward branches.
 */
// local
/** @param {readonly unknown[]} v @param {bigint} k @param {bigint} ce @param {ReadonlyMap<unknown, unknown>} m @returns {ReadonlyMap<unknown, unknown>} */
function xavA64CspColdLbls(v, k, ce, m) {
  if ((k >= ce)) {
    return m;
  } else if (al_eq(head(al_at(v, k)), sym("lbl"))) {
    return xavA64CspColdLbls(v, al_wrap((k + 1n)), ce, mapPut(m, xavI1(al_at(v, k)), k));
  } else {
    return xavA64CspColdLbls(v, al_wrap((k + 1n)), ce, m);
  }
}

/**
 * Worklist reachability over cold tail `v[j+1, ce)` after a cold safepoint: attaches an `avail` watch for `res-live`
 * at every reachable exiting branch (`b`/`bcond`/`cbz`/`cbnz`/`tbz`/`tbnz` outside `[j+1, ce)`), `ret`, `br`, and on
 * fallthrough past `ce - 1`, following internal branches in `il` in either direction.
 */
// local
/** @param {readonly unknown[]} v @param {bigint} ce @param {ReadonlyMap<unknown, unknown>} il @param {readonly unknown[]} wl @param {ReadonlyMap<unknown, unknown>} vis @param {readonly unknown[]} resLive @param {ReadonlyMap<unknown, unknown>} w @returns {ReadonlyMap<unknown, unknown>} */
function xavA64CspColdExits(v, ce, il, wl, vis, resLive, w) {
  if ((wl === null)) {
    return w;
  } else {
    const k = head(wl);
    const rest = tail(wl);
    if ((k >= ce)) {
      const wk = al_wrap((-2n - al_wrap((ce - 1n))));
      return xavA64CspColdExits(v, ce, il, rest, mapPut(vis, ce, true), resLive, (vis.has(ce) ? w : mapPut(w, wk, cons(cons(sym("avail"), resLive), al_map_get_or(w, wk, null)))));
    } else if (vis.has(k)) {
      return xavA64CspColdExits(v, ce, il, rest, vis, resLive, w);
    } else {
      const ins = al_at(v, k);
      const op = head(ins);
      const vis1 = mapPut(vis, k, true);
      if (al_eq(op, sym("brk"))) {
        return xavA64CspColdExits(v, ce, il, rest, vis1, resLive, w);
      } else if (al_truthy(member(op, [sym("ret"), sym("br")]))) {
        return xavA64CspColdExits(v, ce, il, rest, vis1, resLive, mapPut(w, k, cons(cons(sym("avail"), resLive), al_map_get_or(w, k, null))));
      } else if (al_truthy(xavA64CspBrP(ins))) {
        const tgt = xavA64CspBrTgt(ins);
        const intP = (al_bool((!(tgt === null))) && al_bool(il.has(tgt)));
        const wl1 = (al_truthy(intP) ? cons((il.get(tgt) ?? null), rest) : rest);
        const wl2 = (al_truthy(xavA64CspUncondP(ins)) ? wl1 : cons(al_wrap((k + 1n)), wl1));
        const w1 = (
          al_truthy(intP)
            ? w
            : mapPut(w, k, cons(cons(sym("avail"), resLive), al_map_get_or(w, k, null)))
        );
        return xavA64CspColdExits(v, ce, il, wl2, vis1, resLive, w1);
      } else {
        return xavA64CspColdExits(v, ce, il, cons(al_wrap((k + 1n)), rest), vis1, resLive, w);
      }
    }
  }
}

/**
 * Add cold-tail rejoin `avail` watches when safepoint `j` lies inside cold range `(cs ce)` of `(bid, idx)`: every live
 * value in `lc` (plus any live result of `res`) must still be held at every exit/rejoin reachable from `j` in `(j, ce)`.
 */
// local
/** @param {readonly unknown[]} v @param {ReadonlyMap<unknown, unknown>} cmCold @param {bigint} bid @param {bigint} idx @param {bigint} j @param {readonly unknown[]} lc @param {readonly unknown[]} res @param {readonly unknown[]} lco @param {readonly unknown[]} iv @param {bigint} ni @param {ReadonlyMap<unknown, unknown>} al @param {ReadonlyMap<unknown, unknown>} w @returns {ReadonlyMap<unknown, unknown>} */
function xavA64CspColdWatch(v, cmCold, bid, idx, j, lc, res, lco, iv, ni, al, w) {
  const cr = al_map_get_or(cmCold, xavA64CspPk(bid, idx), null);
  if ((!(pairp(cr) && (j >= nth(0n, cr)) && (j < nth(1n, cr))))) {
    return w;
  } else {
    const ce = nth(1n, cr);
    const resLive = xavListFold(
      ((acc, r) => {
        if ((al_truthy(member(r, lco)) ||
          al_truthy(xavA64CspUsedInBlkP(iv, al_wrap((idx + 1n)), ni, al, r)))) {
          return cons(r, acc);
        } else {
          return acc;
        }
      }),
      lc,
      res
    );
    if ((resLive === null)) {
      return w;
    } else {
      return xavA64CspColdExits(v, ce, xavA64CspColdLbls(v, al_wrap((j + 1n)), ce, new Map()), [al_wrap((j + 1n))], new Map(), resLive, w);
    }
  }
}

/** True when canonical root `rt` is read by some AIR instruction in `iv[p, ni)`. */
// local
/** @param {readonly unknown[]} iv @param {bigint} p @param {bigint} ni @param {ReadonlyMap<unknown, unknown>} al @param {string} rt @returns {boolean} */
function xavA64CspUsedInBlkP(iv, p, ni, al, rt) {
  if ((p >= ni)) {
    return null;
  } else if (al_truthy(xavListFold(
    ((hit, nm) => {
      return (al_truthy(hit) ? hit : al_equal(xavA64CspRoot(al, nm, 16n), rt));
    }),
    null,
    xavA64CspUses(al_at(iv, p), null)
  ))) {
    return true;
  } else {
    return xavA64CspUsedInBlkP(iv, al_wrap((p + 1n)), ni, al, rt);
  }
}

/** True when `specs` contains any `(k . _)` constant edge-argument spec. */
// local
/** @param {readonly unknown[]} specs @returns {boolean} */
function xavA64CspSpecsHasKP(specs) {
  if ((specs === null)) {
    return null;
  } else if ((pairp(head(specs)) && al_eq(head(head(specs)), sym("k")))) {
    return true;
  } else {
    return xavA64CspSpecsHasKP(tail(specs));
  }
}

/**
 * True when `csel` operand `op` is a definite wrong operand for `specs`: a constant `(k . _)` or a non-`tag0` GC `val`
 * token that does not match any spec in `specs` (ignores imprecise join tokens and `i64`/`tag0` shrink-wrap aliases).
 */
// local
/** @param {readonly unknown[]} specs @param {ReadonlyMap<unknown, unknown>} gcs @returns {boolean} */
function xavA64CspDefWrongSelOpP(op, specs, gcs) {
  return (
    al_truthy((
      (pairp(op) && al_eq(head(op), sym("k")))
        ? true
        : (
          pairp(xavA64CspTnames(op))
            ? (al_truthy(xavA64CspGcSafeP(op, gcs)) ? al_bool((!(al_truthy(xavA64CspTag0P(op, gcs))))) : null)
            : null
        )
    ))
      ? al_bool((!(al_truthy(xavA64CspSelOpOkP(op, specs, gcs)))))
      : null
  );
}

/**
 * True when some pure-variable `(sl (sel . specs) . _)` entry in `ch` proves `tok` = `(csel op1 op2)` has a definite
 * wrong operand (constant or non-`tag0` `val` not in `specs`).
 */
// local
/** @param {bigint} sl @param {readonly unknown[]} ch @param {ReadonlyMap<unknown, unknown>} gcs @returns {boolean} */
function xavA64CspChainWrongSelP(sl, tok, ch, gcs) {
  if ((ch === null)) {
    return null;
  } else if (al_truthy(xavA64CspPairsWrongSelP(sl, tok, head(ch), gcs))) {
    return true;
  } else {
    return xavA64CspChainWrongSelP(sl, tok, tail(ch), gcs);
  }
}

/**
 * True when `pairs` has a pure-variable `(sl (sel . specs) . (w . tp))` entry (where `tp` is a heap-pointer `val` in
 * `gcs`, not `tag0`/`b1`, and `specs` has no `(k . _)`) that proves `tok` = `(csel op1 op2)` has a definite wrong operand.
 */
// local
/** @param {bigint} sl @param {readonly unknown[]} pairs @param {ReadonlyMap<unknown, unknown>} gcs @returns {boolean} */
function xavA64CspPairsWrongSelP(sl, tok, pairs, gcs) {
  if ((pairs === null)) {
    return null;
  } else if ((al_truthy(fixnump(head(head(pairs)))) &&
    (head(head(pairs)) === sl) &&
    pairp(head(tail(head(pairs)))) &&
    al_eq(head(head(tail(head(pairs)))), sym("sel")) &&
    pairp(tail(tail(head(pairs)))) &&
    al_eq(al_map_get_or(gcs, tail(tail(tail(head(pairs)))), null), true) &&
    al_truthy((() => {
      const specs = tail(head(tail(head(pairs))));
      return (
        (!al_truthy(xavA64CspSpecsHasKP(specs)))
          ? (
            (!(al_truthy(xavA64CspSelMatchP(tok, specs, gcs))))
              ? al_or(
                xavA64CspDefWrongSelOpP(nth(1n, tok), specs, gcs),
                () => xavA64CspDefWrongSelOpP(nth(2n, tok), specs, gcs)
              )
              : null
          )
          : null
      );
    })()))) {
    return true;
  } else {
    return xavA64CspPairsWrongSelP(sl, tok, tail(pairs), gcs);
  }
}

/**
 * Clobber register `sl` in `r0` when `ins` is `(csel sl ...)` for a pure-variable heap-`val` `(sl (sel . specs) . (w . tp))`
 * merge edge in `ch` and pre-rename `o1[sl]` holds a `(csel ...)` with a definite wrong operand.
 */
// local
/** @param {readonly unknown[]} o1 @param {readonly unknown[]} r0 @param {readonly unknown[]} ch @param {ReadonlyMap<unknown, unknown>} gcs @returns {readonly unknown[]} */
function xavA64CspBadSelClobIns(o1, r0, ins, ch, gcs) {
  if ((pairp(ins) &&
    al_eq(head(ins), sym("csel")) &&
    al_truthy(fixnump(xavI1(ins))) &&
    (xavI1(ins) >= 0n) &&
    (xavI1(ins) < 31n))) {
    const sl = xavI1(ins);
    const tok = al_at(o1, sl);
    if ((pairp(tok) &&
      al_eq(head(tok), sym("csel")) &&
      al_truthy(xavA64CspChainWrongSelP(sl, tok, ch, gcs)))) {
      return mapPut(r0, sl, sym("clob"));
    } else {
      return r0;
    }
  } else {
    return r0;
  }
}

/**
 * Clobber register `sl` in `r0` if predecessor `p`'s last non-branch instruction is a wrong-operand `(csel sl ...)` for
 * a pure-variable heap-`val` merge edge in `ch`.
 */
// local
/** @param {readonly unknown[]} o1 @param {readonly unknown[]} r0 @param {readonly unknown[]} v @param {readonly unknown[]} cfg @param {bigint} p @param {readonly unknown[]} ch @param {ReadonlyMap<unknown, unknown>} gcs @returns {readonly unknown[]} */
function xavA64CspBadSelClob(o1, r0, v, cfg, p, ch, gcs) {
  const ps = al_at(al_at(cfg, 0n), p);
  const pe = al_at(al_at(cfg, 1n), p);
  const k = (
    ((pe > ps) && al_truthy(xavA64CspBrP(al_at(v, al_wrap((pe - 1n))))))
      ? al_wrap((pe - 2n))
      : al_wrap((pe - 1n))
  );
  if ((k >= ps)) {
    return xavA64CspBadSelClobIns(o1, r0, al_at(v, k), ch, gcs);
  } else {
    return r0;
  }
}

/**
 * Propagate known constant machine words from `cm` to block parameters whose incoming edge arguments all resolve to the
 * exact same fixnum constant `K` (2 sweeps via prebuilt incoming-edge map).
 */
// local
/** @param {readonly unknown[]} af @param {ReadonlyMap<unknown, unknown>} cm @returns {ReadonlyMap<unknown, unknown>} */
function xavA64CspConstPhis(af, cm) {
  const pm = xavA64CspInEdgesMap(al_at(af, 7n), 0n, al_at(af, 6n), new Map());
  return xavA64CspConstPhisSweep(af, pm, xavA64CspConstPhisSweep(af, pm, cm, 0n, al_at(af, 6n)), 0n, al_at(af, 6n));
}

/** One sweep of xav-a64-csp-const-phis over blocks `[bi, nb)`. */
// local
/** @param {readonly unknown[]} af @param {ReadonlyMap<unknown, unknown>} pm @param {ReadonlyMap<unknown, unknown>} cm @param {bigint} bi @param {bigint} nb @returns {ReadonlyMap<unknown, unknown>} */
function xavA64CspConstPhisSweep(af, pm, cm, bi, nb) {
  if ((bi >= nb)) {
    return cm;
  } else {
    const ps = al_at(al_at(al_at(af, 10n), bi), 2n);
    const ies = al_map_get_or(pm, bi, null);
    return xavA64CspConstPhisSweep(af, pm, (((ps === null) || (ies === null)) ? cm : xavA64CspConstBlkPhis(ies, cm, ps, 0n)), al_wrap((bi + 1n)), nb);
  }
}

/**
 * Check each block parameter of `ps` at index `pi` against incoming edge-arg lists `ies`: if all non-self incoming args
 * map to the same fixnum constant `K` in `cm`, bind the parameter to `K` in `cm`.
 */
// local
/** @param {readonly unknown[]} ies @param {ReadonlyMap<unknown, unknown>} cm @param {readonly unknown[]} ps @param {bigint} pi @returns {ReadonlyMap<unknown, unknown>} */
function xavA64CspConstBlkPhis(ies, cm, ps, pi) {
  if ((ps === null)) {
    return cm;
  } else {
    const pnm = head(head(ps));
    const cm1 = (
      cm.has(pnm)
        ? cm
        : (() => {
          const kw = xavListFold(
            ((acc, as) => {
              if (al_eq(acc, sym("bad"))) {
                return sym("bad");
              } else {
                const a = ((pairp(as) && (pi < xavListLen(as))) ? nth(pi, as) : null);
                const an = (symbolp(a) ? al_str(a) : "");
                const v = (symbolp(a) ? al_map_get_or(cm, an, null) : null);
                if (al_equal(an, pnm)) {
                  return acc;
                } else if ((!al_truthy(fixnump(v)))) {
                  return sym("bad");
                } else if (al_eq(acc, sym("none"))) {
                  return v;
                } else if ((acc === v)) {
                  return acc;
                } else {
                  return sym("bad");
                }
              }
            }),
            sym("none"),
            ies
          );
          if (al_truthy(fixnump(kw))) {
            return mapPut(cm, pnm, kw);
          } else {
            return cm;
          }
        })()
    );
    return xavA64CspConstBlkPhis(ies, cm1, tail(ps), al_wrap((pi + 1n)));
  }
}

/**
 * Exact tagged machine word of a constant AIR instruction `pi` (`(h.const (i N))` -> `N << 3`, `nil` -> `7`, `t` ->
 * `15`), or `t` for any other constant.
 */
// local
/** @param {readonly unknown[]} pi @returns {unknown} */
function xavA64CspConstWord(pi) {
  if ((al_equal(nth(1n, pi), "h.const") && pairp(nth(2n, pi)))) {
    const arg = nth(0n, nth(2n, pi));
    if ((pairp(arg) && al_equal(xavA64CspHead(arg), "i") && al_truthy(fixnump(nth(1n, arg))))) {
      return al_wrap((nth(1n, arg) << 3n));
    } else if ((arg === null)) {
      return 7n;
    } else if (al_eq(arg, true)) {
      return 15n;
    } else {
      return true;
    }
  } else {
    return true;
  }
}

/** True when AIR instruction `pi` produces a tag-000 word (`(l.shl _ (i k))` with `k >= 3`, or `(l.and _ (i -8))`). */
// local
/** @param {readonly unknown[]} pi @returns {boolean} */
function xavA64CspAirTag0P(pi) {
  const op = nth(1n, pi);
  const args = nth(2n, pi);
  return (
    pairp(args)
      ? (
        (xavListLen(args) === 2n)
          ? (
            pairp(nth(1n, args))
              ? (
                al_equal(xavA64CspHead(nth(1n, args)), "i")
                  ? (
                    al_truthy(fixnump(nth(1n, nth(1n, args))))
                      ? (
                        (al_equal(op, "l.shl") && al_bool((nth(1n, nth(1n, args)) >= 3n))) ||
                        (al_equal(op, "l.and") && al_bool(((nth(1n, nth(1n, args)) & 7n) === 0n)))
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
 * Propagate tag-000 (`b1`) through pure integer arithmetic and block parameters (phis whose non-self incoming args are
 * all tag-000) in `af`, `rounds` sweeps.
 */
// local
/** @param {readonly unknown[]} af @param {ReadonlyMap<unknown, unknown>} eqv @param {ReadonlyMap<unknown, unknown>} m @param {bigint} rounds @returns {ReadonlyMap<unknown, unknown>} */
function xavA64CspTag0Prop(af, eqv, m, rounds) {
  const pm = xavA64CspInEdgesMap(al_at(af, 7n), 0n, al_at(af, 6n), new Map());
  return xavA64CspTag0PropLoop(af, eqv, pm, m, rounds);
}

/** Build map `target-bid -> list of incoming edge-arg lists` in O(nb + E). */
// local
/** @param {readonly unknown[]} succs @param {bigint} u @param {bigint} nb @param {ReadonlyMap<unknown, unknown>} pm @returns {ReadonlyMap<unknown, unknown>} */
function xavA64CspInEdgesMap(succs, u, nb, pm) {
  if ((u >= nb)) {
    return pm;
  } else {
    return xavA64CspInEdgesMap(succs, al_wrap((u + 1n)), nb, xavListFold(
      ((m, e) => {
        return mapPut(m, head(e), cons(tail(e), al_map_get_or(m, head(e), null)));
      }),
      pm,
      al_at(succs, u)
    ));
  }
}

/** Sweep loop of xav-a64-csp-tag0-prop with prebuilt incoming-edge map `pm`. */
// local
/** @param {readonly unknown[]} af @param {ReadonlyMap<unknown, unknown>} eqv @param {ReadonlyMap<unknown, unknown>} pm @param {ReadonlyMap<unknown, unknown>} m @param {bigint} rounds @returns {ReadonlyMap<unknown, unknown>} */
function xavA64CspTag0PropLoop(af, eqv, pm, m, rounds) {
  if ((rounds <= 0n)) {
    return m;
  } else {
    const m1 = xavListFold(
      ((acc, b) => {
        return xavListFold(
          ((m2, pi) => {
            if ((pairp(nth(0n, pi)) && pairp(head(nth(0n, pi))) && al_truthy(xavA64CspAirTag0OpP(pi, eqv, m2)))) {
              return mapPut(m2, xavA64CspRoot(eqv, head(head(nth(0n, pi))), 16n), sym("tag0"));
            } else {
              return m2;
            }
          }),
          acc,
          al_at(b, 3n)
        );
      }),
      m,
      al_at(af, 1n)
    );
    const m2 = xavA64CspTag0Phis(af, eqv, pm, m1, 0n, al_at(af, 6n));
    return xavA64CspTag0PropLoop(af, eqv, pm, m2, al_wrap((rounds - 1n)));
  }
}

/**
 * Mark every block parameter of blocks `[bi, nb)` in `af` whose incoming edge arguments (ignoring self-edges) are all
 * proven tag-000 under `eqv` and `m` as `b1`.
 */
// local
/** @param {readonly unknown[]} af @param {ReadonlyMap<unknown, unknown>} eqv @param {ReadonlyMap<unknown, unknown>} pm @param {ReadonlyMap<unknown, unknown>} m @param {bigint} bi @param {bigint} nb @returns {ReadonlyMap<unknown, unknown>} */
function xavA64CspTag0Phis(af, eqv, pm, m, bi, nb) {
  if ((bi >= nb)) {
    return m;
  } else {
    const ps = al_at(al_at(al_at(af, 10n), bi), 2n);
    const ies = al_map_get_or(pm, bi, null);
    return xavA64CspTag0Phis(af, eqv, pm, (((ps === null) || (ies === null)) ? m : xavA64CspTag0BlkPhis(eqv, ies, m, ps, 0n)), al_wrap((bi + 1n)), nb);
  }
}

/**
 * Check each block parameter at index `pi` against incoming edge-arg lists `ies` and mark its canonical root as `b1`
 * when all non-self incoming args are tag-000.
 */
// local
/** @param {ReadonlyMap<unknown, unknown>} eqv @param {readonly unknown[]} ies @param {ReadonlyMap<unknown, unknown>} m @param {readonly unknown[]} ps @param {bigint} pi @returns {ReadonlyMap<unknown, unknown>} */
function xavA64CspTag0BlkPhis(eqv, ies, m, ps, pi) {
  if ((ps === null)) {
    return m;
  } else {
    const pnm = xavA64CspRoot(eqv, head(head(ps)), 16n);
    const m1 = (
      al_eq(al_map_get_or(m, pnm, null), sym("tag0"))
        ? m
        : (() => {
          const ok = xavListFold(
            ((acc, as) => {
              if ((!al_truthy(acc))) {
                return null;
              } else {
                const a = ((pairp(as) && (pi < xavListLen(as))) ? nth(pi, as) : null);
                const ar = (symbolp(a) ? xavA64CspRoot(eqv, al_str(a), 16n) : "");
                return ((symbolp(a) && al_equal(ar, pnm)) ? true : xavA64CspArgTag0P(a, eqv, m));
              }
            }),
            true,
            ies
          );
          if (al_truthy(ok)) {
            return mapPut(m, pnm, sym("tag0"));
          } else {
            return m;
          }
        })()
    );
    return xavA64CspTag0BlkPhis(eqv, ies, m1, tail(ps), al_wrap((pi + 1n)));
  }
}

/** True when AIR operand `a` is proven tag-000 under `eqv` and `m` (an `(i k)` multiple of 8, or a `tag0`-marked var). */
// local
/** @param {ReadonlyMap<unknown, unknown>} eqv @param {ReadonlyMap<unknown, unknown>} m @returns {boolean} */
function xavA64CspArgTag0P(a, eqv, m) {
  if ((pairp(a) && al_equal(xavA64CspHead(a), "i") && al_truthy(fixnump(nth(1n, a))))) {
    return al_bool(((nth(1n, a) & 7n) === 0n));
  } else if (symbolp(a)) {
    return al_eq(al_map_get_or(m, xavA64CspRoot(eqv, al_str(a), 16n), null), sym("tag0"));
  } else {
    return null;
  }
}

/** True when AIR instruction `pi` produces a tag-000 word given known tag-000 map `m`. */
// local
/** @param {readonly unknown[]} pi @param {ReadonlyMap<unknown, unknown>} eqv @param {ReadonlyMap<unknown, unknown>} m @returns {boolean} */
function xavA64CspAirTag0OpP(pi, eqv, m) {
  const op = nth(1n, pi);
  const args = nth(2n, pi);
  if (al_truthy(xavA64CspAirTag0P(pi))) {
    return true;
  } else if ((!(pairp(args) && (xavListLen(args) === 2n)))) {
    return null;
  } else if (al_truthy(member(op, ["l.add", "l.sub", "l.add.ovf", "l.sub.ovf", "l.or", "l.xor"]))) {
    return (
      al_truthy(xavA64CspArgTag0P(nth(0n, args), eqv, m))
        ? xavA64CspArgTag0P(nth(1n, args), eqv, m)
        : null
    );
  } else if (al_equal(op, "l.mul")) {
    return al_or(xavA64CspArgTag0P(nth(0n, args), eqv, m), () => xavA64CspArgTag0P(nth(1n, args), eqv, m));
  } else {
    return null;
  }
}

/**
 * If block `b` has a single AIR predecessor `p` (from `af[7]`) that has a direct edge to `bid`, return `p -> bid`'s
 * rename chain, else nil (handles a peephole hoisting an instruction from `b` ahead of `p`'s branch to `bid`).
 */
// local
/** @param {readonly unknown[]} ax @param {bigint} b @param {bigint} bid @returns {readonly unknown[]} */
function xavA64CspPredEdgeRen(ax, b, bid) {
  if ((b === bid)) {
    return null;
  } else {
    const af = al_at(ax, 0n);
    const nb = al_at(af, 6n);
    const ps = xavA64CspAirPreds(al_at(af, 7n), b, 0n, nb, null);
    if ((pairp(ps) && (tail(ps) === null))) {
      const es = al_at(al_at(af, 7n), head(ps));
      if (pairp(xavA64CspAlist(bid, es))) {
        return [xavA64CspEdgesRen(ax, es, bid)];
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** AIR predecessor block ids of `target` in `succs[i, nb)`, onto `acc`. */
// local
/** @param {readonly unknown[]} succs @param {bigint} target @param {bigint} i @param {bigint} nb @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavA64CspAirPreds(succs, target, i, nb, acc) {
  if ((i >= nb)) {
    return acc;
  } else if (pairp(xavA64CspAlist(target, al_at(succs, i)))) {
    return xavA64CspAirPreds(succs, target, al_wrap((i + 1n)), nb, cons(i, acc));
  } else {
    return xavA64CspAirPreds(succs, target, al_wrap((i + 1n)), nb, acc);
  }
}

/**
 * True when `(str-x 16 31 0)` at `j` is the backend's 6-instruction far-offset scratch-save sequence
 * `(sub-i 31 31 16); (str-x 16 31 0); (sub-i/sub-i12 16 29 ...); (str-x _ 16 0); (ldr-x 16 31 0); (add-i 31 31 16)`.
 */
// local
/** @param {readonly unknown[]} v @param {bigint} j @returns {boolean} */
function xavA64CspFarX16SaveP(v, j) {
  const n = al_len(v);
  return (
    (j > 0n)
      ? (
        (al_wrap((j + 4n)) < n)
          ? (
            al_equal(al_at(v, al_wrap((j - 1n))), [sym("sub-i"), 31n, 31n, 16n])
              ? (
                al_equal(al_at(v, j), [sym("str-x"), 16n, 31n, 0n])
                  ? (
                    al_truthy(member(head(al_at(v, al_wrap((j + 1n)))), [sym("sub-i"), sym("sub-i12")]))
                      ? (
                        al_equal(xavI1(al_at(v, al_wrap((j + 1n)))), 16n)
                          ? (
                            al_equal(xavI2(al_at(v, al_wrap((j + 1n)))), 29n)
                              ? (
                                al_truthy(member(
                                  head(al_at(v, al_wrap((j + 2n)))),
                                  [
                                    sym("str-x"),
                                    sym("stur-x"),
                                    sym("str-d"),
                                    sym("stur-d"),
                                    sym("str-w"),
                                    sym("stur-w"),
                                    sym("str-b"),
                                    sym("stur-b"),
                                    sym("str-h"),
                                    sym("stur-h")
                                  ]
                                ))
                                  ? (
                                    al_equal(xavI2(al_at(v, al_wrap((j + 2n)))), 16n) &&
                                    (
                                      al_equal(al_at(v, al_wrap((j + 3n))), [sym("ldr-x"), 16n, 31n, 0n]) &&
                                      al_equal(al_at(v, al_wrap((j + 4n))), [sym("add-i"), 31n, 31n, 16n])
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
}

/** True when `(ldr-x 16 31 0)` at `j` is the matching scratch reload of xav-a64-csp-far-x16-save-p. */
// local
/** @param {readonly unknown[]} v @param {bigint} j @returns {boolean} */
function xavA64CspFarX16ReloadP(v, j) {
  return ((j >= 3n) ? xavA64CspFarX16SaveP(v, al_wrap((j - 3n))) : null);
}

/**
 * State after a load `ins` at `j` through an unknown-offset frame base `fpu`: never propagates `fpu` to the loaded
 * word; propagates `stale` if any tracked frame slot (< 1000000) is stale, `(dp . j)` if any is pointer-bearing, else fresh.
 */
// local
/** @param {readonly unknown[]} st @param {readonly unknown[]} ins @param {bigint} j @param {readonly unknown[]} cx @returns {readonly unknown[]} */
function xavA64CspStepFpuLoad(st, ins, j, cx) {
  const wm = xavA64GprWriteMask(ins);
  const fmD = xavA64FpDestMask(ins);
  const ov = al_map_fold(((acc, k, t1) => {
    if ((al_eq(acc, sym("stale")) || (k >= 1000000n))) {
      return acc;
    } else if (al_eq(t1, sym("stale"))) {
      return sym("stale");
    } else if (al_truthy(xavA64CspPtrSrcP(t1, al_at(cx, 2n), al_at(cx, 6n)))) {
      return sym("dp");
    } else {
      return acc;
    }
  }), null, al_at(st, 64n));
  if (al_eq(ov, sym("stale"))) {
    return xavA64CspFreshLoop(
      xavA64CspFreshLoop(st, wm, 0n, 31n, 0n, sym("stale")),
      fmD,
      0n,
      32n,
      32n,
      sym("stale")
    );
  } else {
    return xavA64CspWriteFresh(st, wm, fmD, j, 0n, al_eq(ov, sym("dp")));
  }
}

/** `'clob` or `'stale` if any 8-byte TC extra-argument word overlapping `[lo, hi)` holds it, else nil. */
// local
/** @param {ReadonlyMap<unknown, unknown>} fm @param {bigint} lo @param {bigint} hi @returns {unknown} */
function xavA64CspTcOvTok(fm, lo, hi, def_2) {
  if ((lo >= hi)) {
    return null;
  } else {
    const k = xavA64CspTcKey((lo & -8n));
    const t1 = ((k >= 0n) ? al_map_get_or(fm, k, def_2) : null);
    const rest = xavA64CspTcOvTok(fm, al_wrap(((lo & -8n) + 8n)), hi, def_2);
    if ((al_eq(t1, sym("clob")) || al_eq(rest, sym("clob")))) {
      return sym("clob");
    } else if ((al_eq(t1, sym("stale")) || al_eq(rest, sym("stale")))) {
      return sym("stale");
    } else {
      return null;
    }
  }
}

/**
 * State after a load `ins` at `j` from the thread-context extra-argument area `[x28 + 512 .. 8704)`: reads tracked TC
 * words or the post-call TC default at key 1000000 (`stale` / `clob` after a call, `unk` before).
 */
// local
/** @param {readonly unknown[]} st @param {readonly unknown[]} ins @param {bigint} j @param {bigint} lo @param {bigint} hi @returns {readonly unknown[]} */
function xavA64CspStepTcLoad(st, ins, j, lo, hi) {
  const op = head(ins);
  const fm = al_at(st, 64n);
  const def_2 = al_map_get_or(fm, 1000000n, sym("unk"));
  const k = xavA64CspTcKey(lo);
  if ((al_truthy(member(op, [sym("ldr-x"), sym("ldur-x"), sym("ldar-x"), sym("ldaxr-x")])) &&
    (k >= 0n))) {
    return xavA64CspGset(st, xavI1(ins), al_map_get_or(fm, k, def_2));
  } else if ((al_truthy(member(op, [sym("ldr-d"), sym("ldur-d")])) && (k >= 0n))) {
    return mapPut(st, al_wrap((32n + xavI1(ins))), al_map_get_or(fm, k, def_2));
  } else if ((al_eq(op, sym("ldp-off")) && (k >= 0n))) {
    return xavA64CspGset(
      xavA64CspGset(st, xavI1(ins), al_map_get_or(fm, k, def_2)),
      xavI2(ins),
      al_map_get_or(fm, al_wrap((k + 8n)), def_2)
    );
  } else if ((al_eq(op, sym("ldp-d-off")) && (k >= 0n))) {
    return mapPut(mapPut(st, al_wrap((32n + xavI1(ins))), al_map_get_or(fm, k, def_2)), al_wrap((32n + xavI2(ins))), al_map_get_or(fm, al_wrap((k + 8n)), def_2));
  } else {
    const wm = xavA64GprWriteMask(ins);
    const fmD = xavA64FpDestMask(ins);
    const ov = xavA64CspTcOvTok(fm, lo, hi, def_2);
    if (al_truthy(member(ov, [sym("clob"), sym("stale")]))) {
      return xavA64CspFreshLoop(xavA64CspFreshLoop(st, wm, 0n, 31n, 0n, ov), fmD, 0n, 32n, 32n, ov);
    } else {
      return xavA64CspWriteFresh(st, wm, fmD, j, 0n, null);
    }
  }
}

/** True for a thread-context address token `(tc . OFF)` or `tcu`. */
// local
/** @returns {boolean} */
function xavA64CspTcTokP(x) {
  return (al_eq(x, sym("tcu")) || (pairp(x) && al_eq(head(x), sym("tc"))));
}

/** True when a GPR of mask `m` (from `r`) holds a thread-context address token. */
// local
/** @param {readonly unknown[]} st @param {bigint} m @param {bigint} r @returns {boolean} */
function xavA64CspMaskTcP(st, m, r) {
  if ((r >= 31n)) {
    return null;
  } else if (((!((m & xavBit(r)) === 0n)) && al_truthy(xavA64CspTcTokP(al_at(st, r))))) {
    return true;
  } else {
    return xavA64CspMaskTcP(st, m, al_wrap((r + 1n)));
  }
}

/** True when register `r` (`sp-p`: 31 is sp, else xzr) or its token in `st` is a frame, stack, or TC address. */
// local
/** @param {readonly unknown[]} st @param {unknown} r @param {boolean} spP @returns {boolean} */
function xavA64CspAddrRegP(st, r, spP) {
  return (
    al_truthy(fixnump(r))
      ? (
        (r === 29n)
          ? true
          : (
            (r === 28n)
              ? true
              : al_or(
                (al_truthy(spP) ? al_bool((r === 31n)) : null),
                () => (() => {
                  const t1 = xavA64CspGtok(st, r, spP);
                  return al_or(xavA64CspFrameTokP(t1), () => xavA64CspTcTokP(t1));
                })()
              )
          )
      )
      : null
  );
}

/**
 * Diagnostic when a register-offset (`ldr-r*`/`str-r*`) or atomic store (`stlr-*`/`stlxr-*`/LSE) instruction uses a
 * frame, stack, or thread-context address register, or nil.
 */
// local
/** @param {readonly unknown[]} st @param {readonly unknown[]} ins @param {bigint} j @returns {(string | null)} */
function xavA64CspDynAddrErr(st, ins, j) {
  const di = xavA64DynIndex(ins);
  const dsb = xavA64DynStoreBase(ins);
  if (((di >= 0n) &&
    (al_truthy(xavA64CspAddrRegP(st, xavI2(ins), true)) ||
      al_truthy(xavA64CspAddrRegP(st, di, null))))) {
    return ("@" + al_str(j) + ": register-offset memory access through frame/stack/TC");
  } else if (((dsb >= 0n) && (di < 0n) && al_truthy(xavA64CspAddrRegP(st, dsb, true)))) {
    return ("@" + al_str(j) + ": atomic store through frame/stack/TC");
  } else {
    return null;
  }
}

/** Drop tracked TC extra-argument keys in `[512, 8704)` whose 8-byte word overlaps `[lo, hi)`. */
// local
/** @param {ReadonlyMap<unknown, unknown>} fm @param {bigint} lo @param {bigint} hi @returns {ReadonlyMap<unknown, unknown>} */
function xavA64CspTcDropOv(fm, lo, hi) {
  if ((lo >= hi)) {
    return fm;
  } else {
    const k = xavA64CspTcKey((lo & -8n));
    return xavA64CspTcDropOv((((k >= 0n) && fm.has(k)) ? mapDel(fm, k) : fm), al_wrap(((lo & -8n) + 8n)), hi);
  }
}

/**
 * State after a store `ins` to the thread-context extra-argument area `[x28 + lo .. hi)` overlapping `[512, 8704)`:
 * tracks 8-byte X/D words (single and pair) and drops overlapped TC keys on partial or other stores.
 */
// local
/** @param {readonly unknown[]} st @param {readonly unknown[]} ins @param {bigint} lo @param {bigint} hi @returns {readonly unknown[]} */
function xavA64CspStepTcStore(st, ins, lo, hi) {
  const op = head(ins);
  const fm = al_at(st, 64n);
  const k = xavA64CspTcKey(lo);
  const k2 = xavA64CspTcKey(al_wrap((lo + 8n)));
  return mapPut(st, 64n, ((al_truthy(member(op, [sym("str-x"), sym("stur-x")])) && (k >= 0n)) ? mapPut(fm, k, xavA64CspGtok(st, xavI1(ins), null)) : ((al_truthy(member(op, [sym("str-d"), sym("stur-d")])) && (k >= 0n)) ? mapPut(fm, k, al_at(st, al_wrap((32n + xavI1(ins))))) : ((al_eq(op, sym("stp-off")) && (k >= 0n)) ? (() => {
    const m1 = mapPut(fm, k, xavA64CspGtok(st, xavI1(ins), null));
    if ((k2 >= 0n)) {
      return mapPut(m1, k2, xavA64CspGtok(st, xavI2(ins), null));
    } else {
      return m1;
    }
  })() : ((al_eq(op, sym("stp-d-off")) && (k >= 0n)) ? (() => {
    const m1 = mapPut(fm, k, al_at(st, al_wrap((32n + xavI1(ins)))));
    if ((k2 >= 0n)) {
      return mapPut(m1, k2, al_at(st, al_wrap((32n + xavI2(ins)))));
    } else {
      return m1;
    }
  })() : xavA64CspTcDropOv(fm, lo, hi))))));
}

/**
 * State after a load `ins` at `j` through an unknown-offset TC base `tcu`: propagates `clob`/`stale` if the post-call
 * TC default or any tracked TC word (`>= 1000000`) holds it, else fresh.
 */
// local
/** @param {readonly unknown[]} st @param {readonly unknown[]} ins @param {bigint} j @returns {readonly unknown[]} */
function xavA64CspStepTcuLoad(st, ins, j) {
  const wm = xavA64GprWriteMask(ins);
  const fmD = xavA64FpDestMask(ins);
  const ov = al_map_fold(((acc, k, t1) => {
    if ((al_eq(acc, sym("clob")) || (k < 1000000n))) {
      return acc;
    } else if (al_eq(t1, sym("clob"))) {
      return sym("clob");
    } else if (al_eq(t1, sym("stale"))) {
      return sym("stale");
    } else {
      return acc;
    }
  }), null, al_at(st, 64n));
  if (al_truthy(member(ov, [sym("clob"), sym("stale")]))) {
    return xavA64CspFreshLoop(xavA64CspFreshLoop(st, wm, 0n, 31n, 0n, ov), fmD, 0n, 32n, 32n, ov);
  } else {
    return xavA64CspWriteFresh(st, wm, fmD, j, 0n, null);
  }
}

/**
 * Memory and generic instructions of xav-a64-csp-step-raw: frame stores and loads through a frame address base, the
 * 8-byte words of the thread-context extra-argument area (`[x28 + 512 ..]`, kept in the frame map under
 * xav-a64-csp-tc-key until a call), register-offset and unknown-base frame/TC accesses, any other write fresh.
 */
// local
/** @param {readonly unknown[]} st @param {readonly unknown[]} ins @param {bigint} j @param {readonly unknown[]} cx @returns {readonly unknown[]} */
function xavA64CspStepMem(st, ins, j, cx) {
  const ss = xavA64CspStoreSpan(ins);
  const ls = (pairp(ss) ? null : xavA64CspLoadSpan(ins));
  const bt = (pairp(ss) ? xavA64CspGtok(st, head(ss), true) : (pairp(ls) ? xavA64CspGtok(st, head(ls), true) : null));
  const fo = ((pairp(bt) && al_eq(head(bt), sym("f"))) ? tail(bt) : null);
  const tco = ((pairp(bt) && al_eq(head(bt), sym("tc"))) ? tail(bt) : (((pairp(ss) && al_equal(head(ss), 28n)) || (pairp(ls) && al_equal(head(ls), 28n))) ? 0n : null));
  const di = xavA64DynIndex(ins);
  if (((di >= 0n) &&
    (al_truthy(xavA64CspAddrRegP(st, xavI2(ins), true)) ||
      al_truthy(xavA64CspAddrRegP(st, di, null))))) {
    return xavA64CspFreshLoop(
      xavA64CspFreshLoop(st, xavA64GprWriteMask(ins), 0n, 31n, 0n, sym("stale")),
      xavA64FpDestMask(ins),
      0n,
      32n,
      32n,
      sym("stale")
    );
  } else if ((pairp(ss) && al_truthy(fixnump(fo)))) {
    return xavA64CspStepStore(st, ins, j, fo, cx);
  } else if ((pairp(ss) &&
    al_truthy(fixnump(tco)) &&
    (al_wrap((tco + head(tail(ss)))) < 8704n) &&
    (al_wrap((tco + tail(tail(ss)))) > 512n))) {
    return xavA64CspStepTcStore(st, ins, al_wrap((tco + head(tail(ss)))), al_wrap((tco + tail(tail(ss)))));
  } else if ((pairp(ls) &&
    al_truthy(fixnump(tco)) &&
    (al_wrap((tco + head(tail(ls)))) < 8704n) &&
    (al_wrap((tco + al_wrap((head(tail(ls)) + tail(tail(ls)))))) > 512n))) {
    return xavA64CspStepTcLoad(st, ins, j, al_wrap((tco + head(tail(ls)))), al_wrap((tco + al_wrap((head(tail(ls)) + tail(tail(ls)))))));
  } else if (pairp(ss)) {
    if ((al_eq(bt, sym("fpu")) && (!(al_equal(ins, [sym("str-x"), 16n, 31n, 0n]))))) {
      return mapPut(st, 64n, new Map());
    } else {
      return st;
    }
  } else if ((pairp(ls) && al_truthy(fixnump(fo)))) {
    return xavA64CspStepLoad(st, ins, j, fo, cx);
  } else if ((pairp(ls) && al_eq(bt, sym("fpu")))) {
    return xavA64CspStepFpuLoad(st, ins, j, cx);
  } else if ((pairp(ls) && al_eq(bt, sym("tcu")))) {
    return xavA64CspStepTcuLoad(st, ins, j);
  } else if (al_truthy(xavA64CspCloEnvLoadP(st, ins))) {
    return xavA64CspGset(st, xavI1(ins), sym("gcok"));
  } else {
    const src = xavA64GprValReadMask(ins);
    const fsrc = xavA64FpSrcMask(ins);
    return xavA64CspWriteFresh(
      st,
      xavA64GprWriteMask(ins),
      xavA64FpDestMask(ins),
      j,
      (pairp(ls) ? 0n : src),
      (
        (!al_truthy(xavA64CspNonPtrOpP(ins)))
          ? al_or(
            xavA64CspMaskPtrP(st, src, 0n, al_at(cx, 2n), al_at(cx, 6n)),
            () => xavA64CspFpMaskPtrP(st, fsrc, 0n, al_at(cx, 2n), al_at(cx, 6n))
          )
          : null
      )
    );
  }
}

/**
 * State after `stp-pre rt1 rt2 base imm`: canonical frame prologue `(stp-pre 29 30 31 -2)` resets the frame map,
 * keeping TC words; any other `stp-pre` computes `new-base = tadd(base, imm*8)`, records the stored pair into the
 * frame map (for `(f . o)`), drops the frame map on `fpu`, or tracks TC extra-arg words for `(tc . o)` / `x28`, then
 * writes `new-base` back into `base`.
 */
// local
/** @param {readonly unknown[]} st @param {readonly unknown[]} ins @returns {readonly unknown[]} */
function xavA64CspStepStpPre(st, ins) {
  if (al_equal(ins, [sym("stp-pre"), 29n, 30n, 31n, -2n])) {
    return mapPut(mapPut(mapPut(st, 31n, sym("unk")), 64n, xavA64CspTcWords(al_at(st, 64n))), 65n, sym("undef"));
  } else {
    const base = xavI3(ins);
    const off = al_wrap((8n * xavI4(ins)));
    const nb = xavA64CspTadd(xavA64CspGtok(st, base, true), off, sym("unk"));
    const t1 = xavA64CspGtok(st, xavI1(ins), null);
    const t2 = xavA64CspGtok(st, xavI2(ins), null);
    const tco = ((pairp(nb) && al_eq(head(nb), sym("tc"))) ? tail(nb) : (al_equal(base, 28n) ? off : null));
    const s1 = ((pairp(nb) && al_eq(head(nb), sym("f"))) ? (() => {
      const lo = tail(nb);
      return mapPut(st, 64n, xavA64CspFmStore(
        al_at(st, 64n),
        lo,
        al_wrap((lo + 16n)),
        [cons(lo, t1), cons(al_wrap((lo + 8n)), t2)]
      ));
    })() : (al_eq(nb, sym("fpu")) ? mapPut(st, 64n, new Map()) : ((al_truthy(fixnump(tco)) && (tco < 8704n) && (al_wrap((tco + 16n)) > 512n)) ? (() => {
      const fm = al_at(st, 64n);
      const k1 = xavA64CspTcKey(tco);
      const k2 = xavA64CspTcKey(al_wrap((tco + 8n)));
      const m1 = ((k1 >= 0n) ? mapPut(fm, k1, t1) : fm);
      return mapPut(st, 64n, ((k2 >= 0n) ? mapPut(m1, k2, t2) : m1));
    })() : st)));
    if (al_equal(base, 31n)) {
      return mapPut(s1, 31n, nb);
    } else if ((al_truthy(fixnump(base)) && (base >= 0n) && (base < 31n))) {
      return xavA64CspGset(s1, base, nb);
    } else {
      return s1;
    }
  }
}

/**
 * State after `ldp-post rt1 rt2 base imm`: canonical epilogue `(ldp-post 29 30 31 2)` resets the frame map, keeping TC
 * words; any other `ldp-post` reads `base` before writeback, loads `rt1`/`rt2` from the tracked frame/TC words (or via
 * `fpu`/`tcu` load semantics so post-safepoint pops propagate `stale`/`clob`), and writes `tadd(base, imm*8)` to `base`.
 */
// local
/** @param {readonly unknown[]} st @param {readonly unknown[]} ins @param {bigint} j @param {readonly unknown[]} cx @returns {readonly unknown[]} */
function xavA64CspStepLdpPost(st, ins, j, cx) {
  if (al_equal(ins, [sym("ldp-post"), 29n, 30n, 31n, 2n])) {
    return mapPut(mapPut(mapPut(mapPut(mapPut(st, 29n, cons(sym("f"), 0n)), 30n, cons(sym("i"), j)), 31n, sym("unk")), 64n, xavA64CspTcWords(al_at(st, 64n))), 65n, sym("unk"));
  } else {
    const base = xavI3(ins);
    const off = al_wrap((8n * xavI4(ins)));
    const b = xavA64CspGtok(st, base, true);
    const nb = xavA64CspTadd(b, off, sym("unk"));
    const r1 = xavI1(ins);
    const r2 = xavI2(ins);
    const tco = ((pairp(b) && al_eq(head(b), sym("tc"))) ? tail(b) : (al_equal(base, 28n) ? 0n : null));
    const s1 = ((pairp(b) && al_eq(head(b), sym("f"))) ? (() => {
      const w = tail(b);
      const fm = al_at(st, 64n);
      const def_2 = al_at(st, 65n);
      return xavA64CspGset(
        xavA64CspGset(st, r1, al_map_get_or(fm, w, def_2)),
        r2,
        al_map_get_or(fm, al_wrap((w + 8n)), def_2)
      );
    })() : (al_eq(b, sym("fpu")) ? xavA64CspStepFpuLoad(st, ins, j, cx) : ((al_truthy(fixnump(tco)) && (tco < 8704n) && (al_wrap((tco + 16n)) > 512n)) ? (() => {
      const fm = al_at(st, 64n);
      const def_2 = al_map_get_or(fm, 1000000n, sym("unk"));
      const k1 = xavA64CspTcKey(tco);
      const k2 = xavA64CspTcKey(al_wrap((tco + 8n)));
      return xavA64CspGset(
        xavA64CspGset(st, r1, ((k1 >= 0n) ? al_map_get_or(fm, k1, def_2) : cons(sym("i"), j))),
        r2,
        ((k2 >= 0n) ? al_map_get_or(fm, k2, def_2) : cons(sym("i"), j))
      );
    })() : (al_eq(b, sym("tcu")) ? xavA64CspStepTcuLoad(st, ins, j) : (al_equal(base, 31n) ? xavA64CspStepFpuLoad(st, ins, j, cx) : xavA64CspWriteFresh(st, xavA64GprWriteMask(ins), 0n, j, 0n, null))))));
    if (al_equal(base, 31n)) {
      return mapPut(s1, 31n, nb);
    } else if ((al_truthy(fixnump(base)) && (base >= 0n) && (base < 31n))) {
      return xavA64CspGset(s1, base, nb);
    } else {
      return s1;
    }
  }
}

/**
 * Diagnostic for non-canonical `stp-pre` / `ldp-post` through an unknown-offset frame (`fpu`) or TC (`tcu`) base, or
 * a non-canonical `ldp-post` reading an uninitialized frame slot below `x29`, or nil.
 */
// local
/** @param {readonly unknown[]} st @param {readonly unknown[]} ins @param {bigint} j @param {bigint} nn @returns {(string | null)} */
function xavA64CspPpErr(st, ins, j, nn) {
  const op = head(ins);
  if ((al_eq(op, sym("stp-pre")) && (!(al_equal(ins, [sym("stp-pre"), 29n, 30n, 31n, -2n]))))) {
    const nb = xavA64CspTadd(xavA64CspGtok(st, xavI3(ins), true), al_wrap((8n * xavI4(ins))), sym("unk"));
    if (al_eq(nb, sym("fpu"))) {
      return ("@" + al_str(j) + ": store through an x29-derived register of unknown offset");
    } else if (al_eq(nb, sym("tcu"))) {
      return ("@" + al_str(j) + ": store through a thread-context register of unknown offset");
    } else {
      return null;
    }
  } else if ((al_eq(op, sym("ldp-post")) && (!(al_equal(ins, [sym("ldp-post"), 29n, 30n, 31n, 2n]))))) {
    const b = xavA64CspGtok(st, xavI3(ins), true);
    if ((al_eq(b, sym("fpu")) && (!(al_equal(ins, [sym("ldp-post"), 9n, 30n, 31n, 2n]))))) {
      return ("@" + al_str(j) + ": load through an x29-derived register of unknown offset");
    } else if (al_eq(b, sym("tcu"))) {
      return ("@" + al_str(j) + ": load through a thread-context register of unknown offset");
    } else if ((pairp(b) &&
      al_eq(head(b), sym("f")) &&
      (tail(b) < 0n) &&
      (al_eq(al_map_get_or(al_at(st, 64n), tail(b), al_at(st, 65n)), sym("undef")) ||
        ((al_wrap((tail(b) + 8n)) < 0n) &&
          al_eq(al_map_get_or(al_at(st, 64n), al_wrap((tail(b) + 8n)), al_at(st, 65n)), sym("undef")))))) {
      return ("@" + al_str(j) + ": load of " + (al_truthy(xavA64CspInFpP(tail(b), nn)) ? "a GC" : "a raw") + " frame slot [x29 - " + al_str(al_wrap((0n - tail(b)))) + "] that no store on some path to it writes");
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Scan `imap[i+1..min(n,i+6))` for `(movz 1 K 0) ... (bl "rt_alloc_clo")` with no intervening write to `x0`/`x1`;
 * returns exact closure arity `K >= 0`, or `-1` (wildcard) if the allocation arity is not statically known.
 */
/** @param {readonly unknown[]} imap @param {bigint} i @param {bigint} n @param {bigint} ar @returns {bigint} */
function xavA64SaAllocCloArity(imap, i, n, ar) {
  if ((i >= n)) {
    return -1n;
  } else {
    const ins = al_at(imap, i);
    const op = head(ins);
    if ((al_eq(op, sym("bl")) && al_equal(xavI1(ins), "rt_alloc_clo"))) {
      return ar;
    } else if ((al_eq(op, sym("movz")) &&
      al_equal(xavI1(ins), 1n) &&
      al_equal(xavI3(ins), 0n) &&
      al_truthy(fixnump(xavI2(ins))))) {
      return xavA64SaAllocCloArity(imap, al_wrap((i + 1n)), n, xavI2(ins));
    } else if ((al_eq(op, sym("bl")) ||
      al_eq(op, sym("blr")) ||
      al_eq(op, sym("b")) ||
      al_eq(op, sym("bcond")) ||
      al_eq(op, sym("cbz")) ||
      al_eq(op, sym("cbnz")) ||
      al_eq(op, sym("ret")) ||
      (!((xavA64GprWriteMask(ins) & 3n) === 0n)))) {
      return -1n;
    } else {
      return xavA64SaAllocCloArity(imap, al_wrap((i + 1n)), n, ar);
    }
  }
}

/**
 * Scan backward up to 16 instructions before an indirect call (`blr`, closure tail `br`, or closure `rt_tail_guard`)
 * for the compiler's arity guard `(ldur-x 17 _ 12) (cmp-i 17 K) (bcond "ne" _)` (stopping on any label or call);
 * returns exact arity `K >= 0`, or `-1` (unknown -> full `clo-stin` union).
 */
/** @param {readonly unknown[]} imap @param {bigint} j @param {bigint} lim @returns {bigint} */
function xavA64SaIndCallArity(imap, j, lim) {
  if ((j < al_wrap((lim + 2n)))) {
    return -1n;
  } else {
    const ins = al_at(imap, j);
    if ((al_eq(head(ins), sym("bcond")) && al_equal(xavI1(ins), "ne"))) {
      const p1 = al_at(imap, al_wrap((j - 1n)));
      const p2 = al_at(imap, al_wrap((j - 2n)));
      if ((al_eq(head(p1), sym("cmp-i")) &&
        al_equal(xavI1(p1), 17n) &&
        al_truthy(fixnump(xavI2(p1))) &&
        (xavI2(p1) >= 0n) &&
        al_eq(head(p2), sym("ldur-x")) &&
        al_equal(xavI1(p2), 17n) &&
        al_equal(xavI3(p2), 12n))) {
        return xavI2(p1);
      } else {
        return xavA64SaIndCallArity(imap, al_wrap((j - 1n)), lim);
      }
    } else if ((al_eq(head(ins), sym("lbl")) || al_eq(head(ins), sym("bl")) || al_eq(head(ins), sym("blr")))) {
      return -1n;
    } else {
      return xavA64SaIndCallArity(imap, al_wrap((j - 1n)), lim);
    }
  }
}

/**
 * Return the effective `clo-stin` mask for an indirect call of proven arity `ar` (`>= 0`: exact arity `ar` plus wildcard
 * `-1` closures; `< 0`: fail-closed union `clo-stin` across all arities).
 */
/** @param {bigint} cloStin @param {XaiIntIntMap} cloAstin @param {bigint} ar @returns {bigint} */
function xavA64SaCstinFor(cloStin, cloAstin, ar) {
  if ((ar < 0n)) {
    return cloStin;
  } else {
    return (al_map_get_or(cloAstin, ar, 0n) | al_map_get_or(cloAstin, -1n, 0n));
  }
}

/** Merge closure arity `ar` into `ataken[fn]` (`-1` on conflict / wildcard). */
/** @param {ReadonlyMap<unknown, unknown>} ataken @param {string} fn @param {bigint} ar @returns {ReadonlyMap<unknown, unknown>} */
function xavA64SaAtakenPut(ataken, fn, ar) {
  if ((!ataken.has(fn))) {
    return mapPut(ataken, fn, ar);
  } else if (((ataken.get(fn) ?? null) === ar)) {
    return ataken;
  } else {
    return mapPut(ataken, fn, -1n);
  }
}

/** Return 2 if block `b` traps (`brk` / `rt_err_*` / `rt_b_error`), 1 if it returns constant `7` (`nil`), else 0. */
// local
/** @param {readonly unknown[]} imap @param {bigint} i @param {bigint} e @param {boolean} has7 @returns {bigint} */
function xavA64SaBlkRet7Kind(imap, i, e, has7) {
  if ((i >= e)) {
    return 0n;
  } else {
    const ins = al_at(imap, i);
    const op = head(ins);
    if (al_eq(op, sym("ret"))) {
      if (al_truthy(has7)) {
        return 1n;
      } else {
        return 0n;
      }
    } else if ((al_eq(op, sym("brk")) ||
      (al_eq(op, sym("bl")) && stringp(xavI1(ins)) && al_truthy(xavA64TrapLblP(xavI1(ins)))))) {
      return 2n;
    } else if ((al_eq(op, sym("movz")) &&
      al_equal(xavI1(ins), 0n) &&
      al_equal(xavI2(ins), 7n) &&
      al_equal(xavI3(ins), 0n))) {
      return xavA64SaBlkRet7Kind(imap, al_wrap((i + 1n)), e, true);
    } else if ((al_eq(op, sym("bl")) ||
      al_eq(op, sym("blr")) ||
      al_eq(op, sym("b")) ||
      al_eq(op, sym("bcond")) ||
      al_eq(op, sym("cbz")) ||
      al_eq(op, sym("cbnz")))) {
      return 0n;
    } else {
      return xavA64SaBlkRet7Kind(imap, al_wrap((i + 1n)), e, (((xavA64GprWriteMask(ins) & 1n) === 0n) ? has7 : null));
    }
  }
}

/**
 * Scan `imap[j..lim]` backward for `(movz sr lo 0)` / `(movz sr lo 0) + (movk sr hi 1)` defining register `sr` with no
 * intervening write to `sr` or call; returns the exact 48-bit constant or `-281474976710657`.
 */
/** @param {readonly unknown[]} imap @param {bigint} j @param {bigint} lim @param {bigint} sr @returns {bigint} */
function xavA64SaFindK48(imap, j, lim, sr) {
  if ((j < lim)) {
    return -281474976710657n;
  } else {
    const ins = al_at(imap, j);
    const op = head(ins);
    if ((al_eq(op, sym("movz")) && al_equal(xavI1(ins), sr) && (xavI3(ins) <= 2n))) {
      return al_wrap((xavI2(ins) << (al_wrap((xavI3(ins) * 16n)) & 63n)));
    } else if ((al_eq(op, sym("movk")) && al_equal(xavI1(ins), sr) && (xavI3(ins) <= 2n) && (j > lim))) {
      const p = al_at(imap, al_wrap((j - 1n)));
      if ((al_eq(head(p), sym("movz")) && al_equal(xavI1(p), sr) && (xavI3(p) <= 2n))) {
        const lo = al_wrap((xavI2(p) << (al_wrap((xavI3(p) * 16n)) & 63n)));
        const hw = xavI3(ins);
        return ((lo & (al_wrap((65535n << (al_wrap((hw * 16n)) & 63n))) ^ 281474976710655n)) | al_wrap((xavI2(ins) << (al_wrap((hw * 16n)) & 63n))));
      } else {
        return -281474976710657n;
      }
    } else if ((al_eq(op, sym("lbl")) ||
      al_eq(op, sym("bl")) ||
      al_eq(op, sym("blr")) ||
      (!((xavA64GprWriteMask(ins) & xavA64RegBit(sr, null)) === 0n)))) {
      return -281474976710657n;
    } else {
      return xavA64SaFindK48(imap, al_wrap((j - 1n)), lim, sr);
    }
  }
}

/** Return 2 if block `b` traps on `(x0 & 7) != 5`, 1 if it returns `7` (`nil`), else 0. */
// local
/** @param {readonly unknown[]} imap @param {readonly unknown[]} bmap @param {ReadonlyMap<unknown, unknown>} l2b @param {bigint} b @returns {bigint} */
function xavA64SaT5PredBlkKind(imap, bmap, l2b, b) {
  const br = al_at(bmap, b);
  const s = head(br);
  const e = tail(br);
  const i0 = al_wrap((e - 1n));
  if ((i0 < al_wrap((s + 2n)))) {
    return 0n;
  } else {
    const b0 = al_at(imap, i0);
    const p1 = al_at(imap, al_wrap((i0 - 1n)));
    const p2 = al_at(imap, al_wrap((i0 - 2n)));
    if ((al_eq(head(b0), sym("bcond")) &&
      al_equal(xavI1(b0), "ne") &&
      al_eq(head(p1), sym("cmp-i")) &&
      al_equal(xavI2(p1), 5n) &&
      al_eq(head(p2), sym("and-bm")) &&
      al_equal(xavI1(p2), xavI1(p1)) &&
      al_equal(xavI2(p2), 0n) &&
      al_equal(xavI3(p2), 0n) &&
      al_equal(xavI4(p2), 2n) &&
      al_truthy(xavA64SaNoX0WrP(imap, s, al_wrap((i0 - 2n)))))) {
      const k = xavLblKey(xavI2(b0));
      if (l2b.has(k)) {
        const nbr = al_at(bmap, (l2b.get(k) ?? null));
        return xavA64SaBlkRet7Kind(imap, head(nbr), tail(nbr), null);
      } else {
        return 0n;
      }
    } else {
      return 0n;
    }
  }
}

/** Return 2 if `cfg` unconditionally traps when `(x0 & 7) != 5`, 1 if it returns `7` (`nil`), else 0. */
/** @param {readonly unknown[]} cfg @returns {bigint} */
function xavA64SaT5PredKind(cfg) {
  if (((!pairp(cfg)) || (nth(2n, cfg) < 2n))) {
    return 0n;
  } else {
    const imap = nth(0n, cfg);
    const bmap = nth(1n, cfg);
    const l2b = nth(3n, cfg);
    const k0 = xavA64SaT5PredBlkKind(imap, bmap, l2b, 0n);
    if ((!(k0 === 0n))) {
      return k0;
    } else {
      const br0 = al_at(bmap, 0n);
      const e0 = tail(br0);
      const l0 = al_at(imap, al_wrap((e0 - 1n)));
      if (((nth(2n, cfg) >= 3n) &&
        al_eq(head(l0), sym("bcond")) &&
        al_equal(xavI2(l0), "rt_sb_stack_err") &&
        al_truthy(xavA64SaNoX0WrP(imap, head(br0), e0)))) {
        return xavA64SaT5PredBlkKind(imap, bmap, l2b, 1n);
      } else {
        return 0n;
      }
    }
  }
}

/** True when `imap[i..e)` contains no write to `x0` and no call. */
// local
/** @param {readonly unknown[]} imap @param {bigint} i @param {bigint} e @returns {boolean} */
function xavA64SaNoX0WrP(imap, i, e) {
  if ((i >= e)) {
    return true;
  } else {
    const ins = al_at(imap, i);
    if ((al_eq(head(ins), sym("bl")) ||
      al_eq(head(ins), sym("blr")) ||
      (!((xavA64GprWriteMask(ins) & 1n) === 0n)))) {
      return null;
    } else {
      return xavA64SaNoX0WrP(imap, al_wrap((i + 1n)), e);
    }
  }
}

/**
 * Scan `imap[j..lim]` backward before `(bl pred)` to find the register `r` copied into `x0` (`mov-rr 0 r`) or from
 * `x0` (`mov-rr r 0`) with no intervening write to `x0` or `r`, or `-1`.
 */
/** @param {readonly unknown[]} imap @param {bigint} j @param {bigint} lim @param {bigint} wrM @returns {bigint} */
function xavA64T5PredArgReg(imap, j, lim, wrM) {
  if ((j < lim)) {
    return -1n;
  } else {
    const ins = al_at(imap, j);
    const op = head(ins);
    if ((al_eq(op, sym("mov-rr")) &&
      al_equal(xavI1(ins), 0n) &&
      al_truthy(fixnump(xavI2(ins))) &&
      (xavI2(ins) >= 0n) &&
      (xavI2(ins) < 30n) &&
      ((wrM & xavBit(xavI2(ins))) === 0n))) {
      return xavI2(ins);
    } else if ((al_eq(op, sym("mov-rr")) &&
      al_equal(xavI2(ins), 0n) &&
      al_truthy(fixnump(xavI1(ins))) &&
      (xavI1(ins) >= 0n) &&
      (xavI1(ins) < 30n) &&
      ((wrM & xavBit(xavI1(ins))) === 0n))) {
      return xavI1(ins);
    } else if ((al_eq(op, sym("bl")) || al_eq(op, sym("blr")) || (!((xavA64GprWriteMask(ins) & 1n) === 0n)))) {
      return -1n;
    } else {
      return xavA64T5PredArgReg(imap, al_wrap((j - 1n)), lim, (wrM | (xavA64GprWriteMask(ins) & 1073741823n)));
    }
  }
}

/** True when a stack load `ins` overlaps a stack word carrying `hi`-only static taint (`eslots` bit 16). */
/** @param {readonly unknown[]} ins @param {readonly unknown[]} st @returns {boolean} */
function xavA64LoadReadsHiP(ins, st) {
  const op = head(ins);
  const w = xavA64LoadWidth(op);
  if (((w === 0n) || (al_len(al_at(st, 23n)) === 0n) || (xavA64DynIndex(ins) >= 0n))) {
    return null;
  } else {
    const b = (
      (al_eq(op, sym("ldp-off")) ||
        al_eq(op, sym("ldp-post")) ||
        al_eq(op, sym("ldp-d-off")) ||
        al_eq(op, sym("ldp-q-off")))
        ? xavI3(ins)
        : xavI2(ins)
    );
    const [isStk, boff] = xavA64StkBaseOff(b, st);
    return (
      al_truthy(isStk)
        ? (() => {
          const lo = al_wrap((boff + xavA64LoadOff(ins)));
          return xavA64WordBitOverlapP(al_at(st, 23n), lo, al_wrap((lo + w)), 16n);
        })()
        : null
    );
  }
}

/**
 * Fold the keys of word map `src` (one of `a`/`b`) into `acc` at a CFG join: a bit in `and-m` holds only when it holds
 * on both edges (a missing key reads 0), every other bit when it holds on either edge; zero values are dropped. Each
 * key's result depends on that key alone, so the unordered zero-allocation map-fold replaces a sorted key list.
 */
/** @param {XaiIntIntMap} src @param {XaiIntIntMap} a @param {XaiIntIntMap} b @param {bigint} andM @param {XaiIntIntMap} acc @returns {XaiIntIntMap} */
function xavA64WordMerge(src, a, b, andM, acc) {
  return al_map_fold(((m, k, _v) => {
    const va = al_map_get_or(a, k, 0n);
    const vb = al_map_get_or(b, k, 0n);
    const v = (((va & vb) & andM) | ((va | vb) & (andM ^ 31n)));
    if ((v === 0n)) {
      if (m.has(k)) {
        return mapDel(m, k);
      } else {
        return m;
      }
    } else if ((al_map_get_or(m, k, -1n) === v)) {
      return m;
    } else {
      return mapPut(m, k, v);
    }
  }), acc, src);
}

/**
 * Merge closure provenance at a CFG join: eligible registers and eligible stack words must hold on both edges, while a
 * forged or static-address-tainted word on either edge stays so.
 */
/** @param {readonly unknown[]} a @param {readonly unknown[]} b @returns {[bigint, XaiIntIntMap, XaiIntIntMap]} */
function xavA64EligMerge(a, b) {
  const ea = al_at(a, 23n);
  const eb = al_at(b, 23n);
  const ta = al_at(a, 24n);
  const tb = al_at(b, 24n);
  return [(al_at(a, 22n) & al_at(b, 22n)), (al_eq(ea, eb) ? ea : xavA64WordMerge(eb, ea, eb, 1n, xavA64WordMerge(ea, ea, eb, 1n, ea))), (al_eq(ta, tb) ? ta : xavA64WordMerge(tb, ta, tb, 16n, xavA64WordMerge(ta, ta, tb, 16n, ta)))];
}

/**
 * Re-mark each 8-byte word in `[w, ehi)` overwritten by a store spanning `[elo, ehi)` (`m` has the overlapped keys
 * removed, `old` is the map before the store, `dsa` whether the stored data is tainted): a whole word written by GPR
 * `src` takes its eligibility and taint (preserving `hi`-only taint in bit 16 on `es-p` stack words), a whole FP/SIMD
 * word only `dsa`, and a partial write keeps old taint + `dsa` + old stack-word bits 4,8,16.
 */
/** @param {readonly unknown[]} ins @param {XaiIntIntMap} m @param {XaiIntIntMap} old @param {bigint} w @param {bigint} elo @param {bigint} ehi @param {bigint} em @param {bigint} saRaw @param {boolean} dsa @param {boolean} esP @returns {XaiIntIntMap} */
function xavA64WordMarkLoop(ins, m, old, w, elo, ehi, em, saRaw, dsa, esP) {
  if ((w >= ehi)) {
    return m;
  } else {
    const whole = (al_bool((elo <= w)) && al_bool((ehi >= al_wrap((w + 8n)))));
    const src = (al_truthy(whole) ? xavA64WordSrc(ins, w, elo) : -1n);
    const fpw = (al_truthy(whole) ? xavA64FpStoreOpP(head(ins)) : null);
    const e = xavA64EligRegP(src, em);
    const saLo = (saRaw & 1073741823n);
    const saHi = (saRaw >> 30n);
    const saAll = (saLo | saHi);
    const sLo = ((src >= 0n) ? (al_bool((src < 30n)) && al_bool((!(((al_truthy(esP) ? saLo : saAll) & xavBit(src)) === 0n)))) : (al_truthy(fpw) ? dsa : (((al_map_get_or(old, w, 0n) & 2n) === 2n) ? true : dsa)));
    const sHi = (
      al_truthy(esP)
        ? ((src >= 0n) ? (al_bool((src < 30n)) && al_bool((!((saHi & xavBit(src)) === 0n)))) : (al_truthy(fpw) ? null : al_bool((!((al_map_get_or(old, w, 0n) & 16n) === 0n)))))
        : null
    );
    const v = (((al_eq(e, esP) ? 1n : 0n) | ((al_truthy(sLo) ? 2n : 0n) | (al_truthy(sHi) ? 16n : 0n))) | (al_truthy(whole) ? 0n : (al_map_get_or(old, w, 0n) & 12n)));
    return xavA64WordMarkLoop(ins, ((v === 0n) ? m : mapPut(m, w, v)), old, al_wrap((w + 8n)), elo, ehi, em, saRaw, dsa, esP);
  }
}

/** True when `op` stores an FP/SIMD register (its words are never eligible; their taint comes from `fsa-m`). */
/** @returns {boolean} */
function xavA64FpStoreOpP(op) {
  switch (op) {
    case sym("str-d"):
    case sym("stur-d"):
    case sym("str-s"):
    case sym("stur-s"):
    case sym("str-q"):
    case sym("stur-q"):
    case sym("stp-d-off"):
    case sym("stp-q-off"):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/**
 * Advance the eligible stack-slot set `eslots` and the forged TC-word set `tcf` across one store, call or sp change:
 * stores re-mark every word they overlap (xav-a64-word-mark-loop), while a call (the callee's frame) and raising sp
 * release the stack words below sp (xav-a64-del-below: no longer eligible, still tainted); a call with `csa` bit 40
 * (`tc-out`) marks sentinel `-16` in `tcf` so subsequent reloads from TC extra-arg words stay static-address tainted.
 */
/** @param {readonly unknown[]} ins @param {readonly unknown[]} st @param {bigint} nsp @param {bigint} csa @param {boolean} tcoP @returns {[XaiIntIntMap, XaiIntIntMap]} */
function xavA64StepWords(ins, st, nsp, csa, tcoP) {
  const op = head(ins);
  const es = al_at(st, 23n);
  const tcf = al_at(st, 24n);
  switch (op) {
    case sym("movz"):
    case sym("mov-rr"):
    case sym("add-i"):
    case sym("sub-i"):
    case sym("cmp-i"):
    case sym("cmp-r"):
    case sym("ldur-x"):
    case sym("ldr-x"):
    case sym("ldp-off"):
    case sym("lbl"):
    case sym("tst-bm"):
    case sym("and-bm"):
    case sym("cset"):
    case sym("movk"):
    case sym("ubfm"):
    case sym("sbfm"):
    {
      if (((nsp > al_at(st, 0n)) && (al_len(es) > 0n))) {
        return [xavA64DelBelow(es, nsp), tcf];
      } else {
        return [es, tcf];
      }
    }
    default:
    {
      const em = al_at(st, 22n);
      const [isSt, base, lo, hi] = xavA64StoreSpan(ins);
      const [isStk, boff] = (al_truthy(isSt) ? xavA64StkBaseOff(base, st) : [null, 0n]);
      const [isTc, toff] = ((al_truthy(isSt) && (!al_truthy(isStk))) ? xavA64TcBaseOff(base, al_at(st, 14n)) : [null, 0n]);
      const saRaw = al_at(st, 25n);
      const sa = ((saRaw & 1073741823n) | (saRaw >> 30n));
      const dsa = (
        al_truthy(xavA64FpStoreOpP(op))
          ? al_bool((!((al_at(st, 28n) & (xavA64Vbit(xavI1(ins)) | ((al_eq(op, sym("stp-d-off")) || al_eq(op, sym("stp-q-off"))) ? xavA64Vbit(xavI2(ins)) : 0n))) === 0n)))
          : xavA64StoreDataSaP(ins, sa)
      );
      const es1 = (
        al_truthy(isStk)
          ? (() => {
            const elo = al_wrap((boff + lo));
            const ehi = al_wrap((boff + hi));
            return xavA64WordMarkLoop(ins, xavA64DelOverlap(es, elo, ehi), es, (elo & -8n), elo, ehi, em, saRaw, dsa, true);
          })()
          : es
      );
      const tcf0 = (
        al_truthy(isTc)
          ? (() => {
            const elo = al_wrap((toff + lo));
            const ehi = al_wrap((toff + hi));
            const m0 = xavA64WordMarkLoop(ins, xavA64DelOverlap(tcf, elo, ehi), tcf, (elo & -8n), elo, ehi, em, saRaw, dsa, null);
            if ((al_truthy(tcoP) &&
              (!al_truthy(dsa)) &&
              (elo >= 512n) &&
              (elo < 768n) &&
              ((elo & 7n) === 0n) &&
              (ehi === al_wrap((elo + 8n))))) {
              return mapPut(m0, elo, (al_map_get_or(m0, elo, 0n) | 16n));
            } else {
              return m0;
            }
          })()
          : tcf
      );
      const tcf1 = (
        ((al_eq(op, sym("bl")) || al_eq(op, sym("blr"))) && (!((csa & 1099511627776n) === 0n)))
          ? mapPut(xavA64TcfClrOvr(tcf0), -16n, 2n)
          : tcf0
      );
      const lim = ((al_eq(op, sym("bl")) || al_eq(op, sym("blr"))) ? al_at(st, 0n) : ((nsp > al_at(st, 0n)) ? nsp : 1n));
      return [(((lim > 0n) || (al_len(es1) === 0n)) ? es1 : xavA64DelBelow(es1, lim)), tcf1];
    }
  }
}

/**
 * Accumulate return summary at `ret` from `(p0, p1, fp0, fp1, fph, tc, x0k, x0-nt5, x1-nt5)` for GPR lanes in `ret-m`
 * into 8-vec `acc`; sets `gen` bit 41 (`may-t5`) / bit 42 (`x1-may-t5`) when `x0`/`x1` carries generated static taint
 * not proven `(x & 7) != 5`.
 */
/** @param {bigint} p0 @param {bigint} p1 @param {bigint} fp0 @param {bigint} fp1 @param {bigint} fph @param {bigint} x0k @param {boolean} x0Nt5 @param {boolean} x1Nt5 @param {bigint} retM @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavA64SaAccRet(p0, p1, fp0, fp1, fph, tc, x0k, x0Nt5, x1Nt5, retM, acc) {
  const gen0a = al_at(acc, 0n);
  const gen0b = (
    ((!((retM & 1n) === 0n)) && (!((p0 & 1024n) === 0n)) && (!al_truthy(x0Nt5)))
      ? (gen0a | 2199023255552n)
      : gen0a
  );
  const gen0 = (
    ((!((retM & 2n) === 0n)) && (!(((p0 >> 12n) & 1024n) === 0n)) && (!al_truthy(x1Nt5)))
      ? (gen0b | 4398046511104n)
      : gen0b
  );
  const g00 = al_at(acc, 1n);
  const g10 = al_at(acc, 2n);
  const f00 = al_at(acc, 3n);
  const f10 = al_at(acc, 4n);
  const meta0 = al_at(acc, 5n);
  const ek0 = al_at(acc, 6n);
  const tco = xavA64SaTcOut(tc);
  const mvUsed = (
    al_bool((!((tco & 2048n) === 0n))) ||
    (
      al_bool((!((p0 & 576601524159907840n) === 0n))) ||
      (
        al_bool((!((p1 & 34368129024n) === 0n))) ||
        (
          al_bool((!((fp0 & 576601524159907840n) === 0n))) ||
          al_bool((!((fp1 & 140771856484352n) === 0n)))
        )
      )
    )
  );
  const tcr0 = (al_truthy(mvUsed) ? (al_at(acc, 7n) | 4294967296n) : al_at(acc, 7n));
  const ek1 = (
    ((!((retM & 2n) === 0n)) && (!(((p0 >> 12n) & 1024n) === 0n)))
      ? xavA64SaErrkJoin(ek0, x0k)
      : ek0
  );
  const [gn1, g01, g11] = (((retM & 1n) === 0n) ? [gen0, g00, g10] : xavA64SaAccGpr(0n, (p0 & 4095n), gen0, g00, g10));
  const [gn2, g02, g12] = (
  ((retM & 2n) === 0n)
    ? [gn1, g01, g11]
    : xavA64SaAccGpr(1n, ((p0 >> 12n) & 4095n), gn1, g01, g11)
);
  const [gn3, g03, g13] = (
  ((retM & 4n) === 0n)
    ? [gn2, g02, g12]
    : xavA64SaAccGpr(2n, ((p0 >> 24n) & 4095n), gn2, g02, g12)
);
  const [gn4, g04, g14] = (
  ((retM & 8n) === 0n)
    ? [gn3, g03, g13]
    : xavA64SaAccGpr(3n, ((p0 >> 36n) & 4095n), gn3, g03, g13)
);
  const [gn5, g05, g15] = (
  ((retM & 16n) === 0n)
    ? [gn4, g04, g14]
    : xavA64SaAccGpr(4n, ((p0 >> 48n) & 4095n), gn4, g04, g14)
);
  const [gn6, g06, g16] = (((retM & 32n) === 0n) ? [gn5, g05, g15] : xavA64SaAccGpr(5n, (p1 & 4095n), gn5, g05, g15));
  const [gn7, g07, g17] = (
  ((retM & 64n) === 0n)
    ? [gn6, g06, g16]
    : xavA64SaAccGpr(6n, ((p1 >> 12n) & 4095n), gn6, g06, g16)
);
  const [gn8, g08, g18] = (
  ((retM & 128n) === 0n)
    ? [gn7, g07, g17]
    : xavA64SaAccGpr(7n, ((p1 >> 24n) & 4095n), gn7, g07, g17)
);
  if (((fp0 === 0n) && (fp1 === 0n) && (fph === 0n))) {
    const gn18 = (((tco & 1024n) === 0n) ? gn8 : (gn8 | 1099511627776n));
    const meta1 = (((tco & 1023n) === 0n) ? meta0 : (meta0 | al_wrap(((tco & 1023n) << 10n))));
    return [gn18, g08, g18, f00, f10, meta1, ek1, tcr0];
  } else {
    const [gn9, f01, f11] = xavA64SaAccFp(0n, (fp0 & 4095n), gn8, f00, f10);
    const [gn10, f02, f12] = xavA64SaAccFp(1n, ((fp0 >> 12n) & 4095n), gn9, f01, f11);
    const [gn11, f03, f13] = xavA64SaAccFp(2n, ((fp0 >> 24n) & 4095n), gn10, f02, f12);
    const [gn12, f04, f14] = xavA64SaAccFp(3n, ((fp0 >> 36n) & 4095n), gn11, f03, f13);
    const [gn13, f05, f15] = xavA64SaAccFp(4n, ((fp0 >> 48n) & 4095n), gn12, f04, f14);
    const [gn14, f06, f16] = xavA64SaAccFp(5n, (fp1 & 4095n), gn13, f05, f15);
    const [gn15, f07, f17] = xavA64SaAccFp(6n, ((fp1 >> 12n) & 4095n), gn14, f06, f16);
    const [gn16, f08, f18] = xavA64SaAccFp(7n, ((fp1 >> 24n) & 4095n), gn15, f07, f17);
    const fg = (fph & 65535n);
    const fi = (fph >> 16n);
    const up = ((fp1 >> 36n) & 4095n);
    const gn17 = (((!(fg === 0n)) && (!((up & 1024n) === 0n))) ? (gn16 | al_wrap((fg << 24n))) : gn16);
    const gn18 = (((tco & 1024n) === 0n) ? gn17 : (gn17 | 1099511627776n));
    const fhiPt = (((fg === 0n) ? 0n : (up & 1023n)) | ((fi === 0n) ? 0n : 256n));
    const fhiM = ((((up & 1023n) === 0n) ? 0n : fg) | fi);
    const meta1 = (meta0 | (al_wrap(((tco & 1023n) << 10n)) | (al_wrap((fhiPt << 20n)) | al_wrap((fhiM << 30n)))));
    return [gn18, g08, g18, f08, f18, meta1, ek1, tcr0];
  }
}

/**
 * Resolve summary `(values is-user sv rt-pm)` for direct target `tgt` (handling `rt_tail_guard`, `rt_*`, and arity-scoped
 * `clo-gen`/`clo-stin`).
 */
/** @param {ReadonlyMap<unknown, unknown>} sums @param {bigint} cloGen @param {bigint} cloStin @param {XaiIntIntMap} cloAstin @param {bigint} idx @returns {[boolean, unknown, bigint]} */
function xavA64SaResolveTgt(tgt, sums, cloGen, cloStin, cloAstin, imap, idx) {
  const ar = ((vecp(imap) && al_equal(tgt, "rt_call_clo")) ? (() => {
    const k = xavA64SaFindMovz(
      imap,
      al_wrap((idx - 1n)),
      ((al_wrap((idx - 8n)) > 0n) ? al_wrap((idx - 8n)) : 0n),
      1n
    );
    if ((k >= 0n)) {
      return k;
    } else {
      return -1n;
    }
  })() : ((vecp(imap) && al_equal(tgt, "rt_b_funcall")) ? (() => {
    const k = xavA64SaFindMovz(
      imap,
      al_wrap((idx - 1n)),
      ((al_wrap((idx - 8n)) > 0n) ? al_wrap((idx - 8n)) : 0n),
      0n
    );
    if ((k >= 1n)) {
      return al_wrap((k - 1n));
    } else {
      return -1n;
    }
  })() : ((vecp(imap) && al_equal(tgt, "rt_tail_guard")) ? xavA64SaIndCallArity(imap, al_wrap((idx - 1n)), ((al_wrap((idx - 16n)) > 0n) ? al_wrap((idx - 16n)) : 0n)) : -1n)));
  const cs = xavA64SaCstinFor(cloStin, cloAstin, ar);
  const indSv = [cloGen, 0n, 0n, 0n, 0n, cs, -281474976710657n, (((cs & 512n) === 0n) ? 0n : 8589934591n)];
  if ((!stringp(tgt))) {
    return [null, indSv, 0n];
  } else if ((al_equal(tgt, "rt_call_clo") || al_equal(tgt, "rt_b_funcall") || al_equal(tgt, "rt_b_apply"))) {
    return [null, indSv, 0n];
  } else if (al_equal(tgt, "rt_tail_guard")) {
    const tg = (
      (vecp(imap) && (idx > 0n))
        ? xavA64BlkRegSrc(imap, al_wrap((idx - 1n)), 10n, 256n, true)
        : null
    );
    if (stringp(tg)) {
      if (al_truthy(xavStrStartsWithP(tg, "rt_"))) {
        if ((al_equal(tg, "rt_call_clo") || al_equal(tg, "rt_b_funcall") || al_equal(tg, "rt_b_apply"))) {
          return [null, indSv, 0n];
        } else {
          return [null, null, xavA64RtSaPassMask(tg)];
        }
      } else {
        return [true, al_map_get_or(sums, tg, null), 0n];
      }
    } else {
      return [null, indSv, 0n];
    }
  } else if (al_truthy(xavStrStartsWithP(tgt, "rt_"))) {
    return [null, null, xavA64RtSaPassMask(tgt)];
  } else {
    return [true, al_map_get_or(sums, tgt, null), 0n];
  }
}

/**
 * Pick the first register in `(0..7)` that carries a 48-bit constant on the side(s) required by `want-a`/`want-b` and
 * differs from the other edge (when `both-p`, require both edges to hold distinct 48-bit constants).
 */
// local
/** @param {XaiIntIntMap} ca @param {XaiIntIntMap} cb @param {bigint} r @param {boolean} wantA @param {boolean} wantB @param {boolean} bothP @returns {[bigint, boolean, boolean]} */
function xavA64DiscPickReg(ca, cb, r, wantA, wantB, bothP) {
  if ((r > 7n)) {
    return [-1n, null, null];
  } else {
    const ha = (ca.has(r) ? xavA64K48P((ca.get(r) ?? null)) : null);
    const hb = (cb.has(r) ? xavA64K48P((cb.get(r) ?? null)) : null);
    if ((al_truthy((
        al_truthy(bothP)
          ? (al_truthy(ha) ? hb : null)
          : al_or((al_truthy(wantA) ? ha : null), () => (al_truthy(wantB) ? hb : null))
      )) &&
      (!(al_truthy(ha) && al_truthy(hb) && ((ca.get(r) ?? null) === (cb.get(r) ?? null)))))) {
      return [r, ha, hb];
    } else {
      return xavA64DiscPickReg(ca, cb, al_wrap((r + 1n)), wantA, wantB, bothP);
    }
  }
}

/** Remove all discriminant-correlation keys (`100..104`) from `consts` map `c`. */
/** @param {XaiIntIntMap} c @returns {XaiIntIntMap} */
function xavA64DelDiscConsts(c) {
  const c0 = (c.has(100n) ? mapDel(c, 100n) : c);
  const c1 = (c0.has(101n) ? mapDel(c0, 101n) : c0);
  const c2 = (c1.has(102n) ? mapDel(c1, 102n) : c1);
  const c3 = (c2.has(103n) ? mapDel(c2, 103n) : c2);
  if (c3.has(104n)) {
    return mapDel(c3, 104n);
  } else {
    return c3;
  }
}

/**
 * Record or preserve diamond discriminant correlation `(100 -> k-err, 101 -> tgt, 102 -> dreg, optional 103 -> sw)` in
 * `consts`: `tgt < 0` or `sw < 0` names a unique `eslots` word and `tgt > 0` names a 30-bit GPR `sa-m` mask whose taint
 * holds only when `dreg == k-err`.
 */
/** @param {XaiIntIntMap} c0 @param {XaiIntIntMap} ca @param {XaiIntIntMap} cb @param {XaiIntIntMap} ea @param {XaiIntIntMap} eb @param {bigint} saa @param {bigint} sab @returns {XaiIntIntMap} */
function xavA64MergeDiscConsts(c0, ca, cb, ea, eb, saa, sab) {
  if (((al_len(ca) === 0n) && (al_len(cb) === 0n))) {
    return c0;
  } else {
    const c1 = xavA64DelDiscConsts(c0);
    const saA = ((saa & 1073741823n) | (saa >> 30n));
    const saB = ((sab & 1073741823n) | (sab >> 30n));
    const ka = xavA64MergeDiscKeep(c1, ca, cb, eb, saB);
    const kb = ((ka === null) ? xavA64MergeDiscKeep(c1, cb, ca, ea, saA) : null);
    if ((!(ka === null))) {
      return ka;
    } else if ((!(kb === null))) {
      return kb;
    } else {
      const wa = xavA64DiscUniqSlot(ea, eb);
      const wb = xavA64DiscUniqSlot(eb, ea);
      const ra = (saA & (saB ^ 1073741823n));
      const rb = (saB & (saA ^ 1073741823n));
      const needA = ((al_bool((wa < 0n)) && al_bool((wb === 0n))) || (al_bool((ra > 0n)) && al_bool((rb === 0n))));
      const needB = ((al_bool((wb < 0n)) && al_bool((wa === 0n))) || (al_bool((rb > 0n)) && al_bool((ra === 0n))));
      if (((!al_truthy(needA)) && (!al_truthy(needB)))) {
        return c1;
      } else {
        const [dr0, ha0, hb0] = xavA64DiscPickReg(ca, cb, 0n, needA, needB, true);
        const [dr, ha, hb] = ((dr0 >= 0n) ? [dr0, ha0, hb0] : xavA64DiscPickReg(ca, cb, 0n, needA, needB, null));
        if ((dr < 0n)) {
          return c1;
        } else if ((al_truthy(ha) && (wa < 0n) && (wb === 0n))) {
          return mapPut(mapPut(mapPut(c1, 100n, (ca.get(dr) ?? null)), 101n, wa), 102n, dr);
        } else if ((al_truthy(hb) && (wb < 0n) && (wa === 0n))) {
          return mapPut(mapPut(mapPut(c1, 100n, (cb.get(dr) ?? null)), 101n, wb), 102n, dr);
        } else if ((al_truthy(ha) && (ra > 0n) && (rb === 0n))) {
          return mapPut(mapPut(mapPut(c1, 100n, (ca.get(dr) ?? null)), 101n, ra), 102n, dr);
        } else if ((al_truthy(hb) && (rb > 0n) && (ra === 0n))) {
          return mapPut(mapPut(mapPut(c1, 100n, (cb.get(dr) ?? null)), 101n, rb), 102n, dr);
        } else {
          return c1;
        }
      }
    }
  }
}

/**
 * Invalidate `(100 -> k-err, 101 -> tgt, 102 -> dreg, 103 -> sw, 104 -> dmask)` in `consts` when all discriminant copies
 * are written (tracking `mov-rr` copies of `dreg` in `104`), a tracked GPR in `tgt > 0` is written (preserving `mov-rr`/
 * `csel` aliases and recording frame spills into `103`), or `sp`/a store invalidates `tgt < 0` or `103`.
 */
/** @param {XaiIntIntMap} c @param {readonly unknown[]} ins @param {readonly unknown[]} st @param {bigint} wmask @param {bigint} nsp @returns {XaiIntIntMap} */
function xavA64InvalDiscConsts(c, ins, st, wmask, nsp) {
  const w = (c.get(101n) ?? null);
  const dr = al_map_get_or(c, 102n, 0n);
  const dm0 = al_map_get_or(c, 104n, xavBit(dr));
  const op = head(ins);
  const mvOk = (
    al_eq(op, sym("mov-rr"))
      ? (
        al_truthy(fixnump(xavI1(ins)))
          ? (
            al_truthy(fixnump(xavI2(ins)))
              ? (
                al_bool((xavI1(ins) >= 0n)) &&
                (al_bool((xavI1(ins) < 30n)) && (al_bool((xavI2(ins) >= 0n)) && al_bool((xavI2(ins) < 30n))))
              )
              : null
          )
          : null
      )
      : null
  );
  const dm = (
    (al_truthy(mvOk) && (!((dm0 & xavBit(xavI2(ins))) === 0n)))
      ? (dm0 | xavBit(xavI1(ins)))
      : (dm0 & (wmask ^ 1073741823n))
  );
  if ((dm === 0n)) {
    return xavA64DelDiscConsts(c);
  } else {
    const dr1 = ((!((dm & xavBit(dr)) === 0n)) ? dr : xavA64FirstBit(dm, 0n));
    const c0a = ((dr1 === dr) ? c : mapPut(c, 102n, dr1));
    const c0 = ((!(dm === xavBit(dr1))) ? mapPut(c0a, 104n, dm) : (c0a.has(104n) ? mapDel(c0a, 104n) : c0a));
    const c1 = (
      (c0.has(103n) &&
        al_truthy((() => {
          const sw = (c0.get(103n) ?? null);
          return (
            (nsp > sw)
              ? true
              : (() => {
                const [isSt, base, lo, hi] = xavA64StoreSpan(ins);
                return (
                  al_truthy(isSt)
                    ? (() => {
                      const [isStk, boff] = xavA64StkBaseOff(base, st);
                      return (
                        al_truthy(isStk)
                          ? (al_bool((al_wrap((boff + lo)) < al_wrap((sw + 8n)))) && al_bool((al_wrap((boff + hi)) > sw)))
                          : null
                      );
                    })()
                    : null
                );
              })()
          );
        })()))
        ? mapDel(c0, 103n)
        : c0
    );
    const c2 = (
      ((al_eq(op, sym("stur-x")) || al_eq(op, sym("str-x"))) &&
        (w > 0n) &&
        al_truthy(al_at(st, 1n)) &&
        al_equal(xavI2(ins), 29n) &&
        al_truthy(fixnump(xavI3(ins))) &&
        (xavI3(ins) < 0n) &&
        al_truthy(fixnump(xavI1(ins))) &&
        (xavI1(ins) >= 0n) &&
        (xavI1(ins) < 30n) &&
        (!((w & xavBit(xavI1(ins))) === 0n)))
        ? mapPut(c1, 103n, al_wrap((al_at(st, 3n) + xavI3(ins))))
        : c1
    );
    if ((al_truthy(mvOk) && (w > 0n) && (!((w & xavBit(xavI2(ins))) === 0n)))) {
      return mapPut(c2, 101n, (w | xavBit(xavI1(ins))));
    } else if ((al_eq(op, sym("csel")) &&
      (w > 0n) &&
      al_truthy(fixnump(xavI1(ins))) &&
      al_truthy(fixnump(xavI2(ins))) &&
      al_truthy(fixnump(xavI3(ins))) &&
      (xavI1(ins) >= 0n) &&
      (xavI1(ins) < 30n) &&
      (xavI2(ins) >= 0n) &&
      (xavI2(ins) < 30n) &&
      (xavI3(ins) >= 0n) &&
      (xavI3(ins) < 30n) &&
      al_truthy((() => {
        const sa = ((al_at(st, 25n) & 1073741823n) | (al_at(st, 25n) >> 30n));
        return (
          (al_bool((!((w & xavBit(xavI2(ins))) === 0n))) && al_bool(((sa & xavBit(xavI3(ins))) === 0n))) ||
          (al_bool((!((w & xavBit(xavI3(ins))) === 0n))) && al_bool(((sa & xavBit(xavI2(ins))) === 0n)))
        );
      })()))) {
      return mapPut(c2, 101n, (w | xavBit(xavI1(ins))));
    } else if ((w > 0n)) {
      if (((wmask & w) === 0n)) {
        return c2;
      } else {
        const nw = (w & (wmask ^ 1073741823n));
        if ((nw > 0n)) {
          return mapPut(c2, 101n, nw);
        } else if (c2.has(103n)) {
          return mapPut(mapDel(c2, 103n), 101n, (c2.get(103n) ?? null));
        } else {
          return xavA64DelDiscConsts(c2);
        }
      }
    } else if (((nsp > w) ||
      al_truthy((() => {
        const [isSt, base, lo, hi] = xavA64StoreSpan(ins);
        return (
          al_truthy(isSt)
            ? (() => {
              const [isStk, boff] = xavA64StkBaseOff(base, st);
              return (
                al_truthy(isStk)
                  ? (al_bool((al_wrap((boff + lo)) < al_wrap((w + 8n)))) && al_bool((al_wrap((boff + hi)) > w)))
                  : null
              );
            })()
            : null
        );
      })()))) {
      return xavA64DelDiscConsts(c2);
    } else {
      return c2;
    }
  }
}

/** Drop both `sa-m` halves for every register in `rm` and clear `eslots` bit 2 on `slot-w` (when `< 0`) on `st`. */
/** @param {readonly unknown[]} st @param {bigint} rm @param {bigint} slotW @returns {readonly unknown[]} */
function xavA64StDropSaMask(st, rm, slotW) {
  const sa = al_at(st, 25n);
  const m = (rm & 1073741823n);
  const k = (m ^ 1073741823n);
  const ns = (((sa === 0n) || (m === 0n)) ? sa : ((sa & k) | al_wrap((((sa >> 30n) & k) << 30n))));
  const es = al_at(st, 23n);
  const ov = ((slotW < 0n) ? al_map_get_or(es, slotW, 0n) : 0n);
  const clrEs = al_bool((!((ov & 18n) === 0n)));
  if (((ns === sa) && (!al_truthy(clrEs)))) {
    return st;
  } else {
    const st1 = mapPut(xavA64StClone(st), 25n, ns);
    const nv = (ov & 13n);
    const es1 = (al_truthy(clrEs) ? ((nv === 0n) ? mapDel(es, slotW) : mapPut(es, slotW, nv)) : es);
    return mapPut(st1, 23n, es1);
  }
}

/**
 * Scan backwards from `j` down to `lim` for the last `(bl tgt)` before a `cmp-r 0 rc` branch without any intervening
 * write to `x0` or `blr`; returns the `bl` index or -1.
 */
// local
/** @param {readonly unknown[]} imap @param {bigint} j @param {bigint} lim @returns {bigint} */
function xavA64SaDiscFindBl(imap, j, lim) {
  if ((j < lim)) {
    return -1n;
  } else {
    const ins = al_at(imap, j);
    const op = head(ins);
    if (al_eq(op, sym("bl"))) {
      return j;
    } else if ((al_eq(op, sym("blr")) || (!((xavA64GprWriteMask(ins) & 1n) === 0n)))) {
      return -1n;
    } else {
      return xavA64SaDiscFindBl(imap, al_wrap((j - 1n)), lim);
    }
  }
}

/**
 * Walk forward `imap[p..end)` after a discriminant-checked `(bl tgt)`, tracking `smask` (registers holding only `tgt`'s
 * `x1` return lane or clean constants), `cmask` (clean constants), and optional `x29` spill offset `soff < 0`.
 */
/** @param {readonly unknown[]} imap @param {bigint} p @param {bigint} end @param {bigint} smask @param {bigint} cmask @param {bigint} soff @returns {[bigint, bigint]} */
function xavA64SaDiscFwd(imap, p, end, smask, cmask, soff) {
  if (((p >= end) || ((smask === 0n) && (soff === 0n)))) {
    return [smask, soff];
  } else {
    const ins = al_at(imap, p);
    const op = head(ins);
    switch (op) {
      case sym("movz"):
      case sym("movn"):
      {
        const d = xavI1(ins);
        const b = ((al_truthy(fixnump(d)) && (d >= 0n) && (d < 30n)) ? xavBit(d) : 0n);
        return xavA64SaDiscFwd(imap, al_wrap((p + 1n)), end, (smask & (b ^ 1073741823n)), (cmask | b), soff);
      }
      case sym("mov-rr"):
      {
        const d = xavI1(ins);
        const sr = xavI2(ins);
        const b = ((al_truthy(fixnump(d)) && (d >= 0n) && (d < 30n)) ? xavBit(d) : 0n);
        const sb = ((al_truthy(fixnump(sr)) && (sr >= 0n) && (sr < 30n)) ? xavBit(sr) : 0n);
        const k = (b ^ 1073741823n);
        if ((!((smask & sb) === 0n))) {
          return xavA64SaDiscFwd(imap, al_wrap((p + 1n)), end, (smask | b), (cmask & k), soff);
        } else if ((!((cmask & sb) === 0n))) {
          return xavA64SaDiscFwd(imap, al_wrap((p + 1n)), end, (smask & k), (cmask | b), soff);
        } else {
          return xavA64SaDiscFwd(imap, al_wrap((p + 1n)), end, (smask & k), (cmask & k), soff);
        }
      }
      case sym("csel"):
      {
        const d = xavI1(ins);
        const a = xavI2(ins);
        const c = xavI3(ins);
        const b = ((al_truthy(fixnump(d)) && (d >= 0n) && (d < 30n)) ? xavBit(d) : 0n);
        const ab = ((al_truthy(fixnump(a)) && (a >= 0n) && (a < 30n)) ? xavBit(a) : 0n);
        const cb = ((al_truthy(fixnump(c)) && (c >= 0n) && (c < 30n)) ? xavBit(c) : 0n);
        const k = (b ^ 1073741823n);
        const as = al_bool((!((smask & ab) === 0n)));
        const ac = al_bool((!((cmask & ab) === 0n)));
        const cs = al_bool((!((smask & cb) === 0n)));
        const cc = al_bool((!((cmask & cb) === 0n)));
        if (((al_truthy(as) && al_truthy(cs)) ||
          (al_truthy(as) && al_truthy(cc)) ||
          (al_truthy(cs) && al_truthy(ac)))) {
          return xavA64SaDiscFwd(imap, al_wrap((p + 1n)), end, (smask | b), (cmask & k), soff);
        } else if ((al_truthy(ac) && al_truthy(cc))) {
          return xavA64SaDiscFwd(imap, al_wrap((p + 1n)), end, (smask & k), (cmask | b), soff);
        } else {
          return xavA64SaDiscFwd(imap, al_wrap((p + 1n)), end, (smask & k), (cmask & k), soff);
        }
      }
      case sym("stur-x"):
      case sym("str-x"):
      {
        const r = xavI1(ins);
        const b = xavI2(ins);
        const o = xavI3(ins);
        const rb = ((al_truthy(fixnump(r)) && (r >= 0n) && (r < 30n)) ? xavBit(r) : 0n);
        const ns = ((al_equal(b, 29n) && (o < 0n) && (!((smask & rb) === 0n))) ? o : ((al_equal(b, 29n) && (o === soff)) ? 0n : soff));
        return xavA64SaDiscFwd(imap, al_wrap((p + 1n)), end, smask, cmask, ns);
      }
      default:
      {
        const k = ((xavA64GprWriteMask(ins) & 1073741823n) ^ 1073741823n);
        return xavA64SaDiscFwd(imap, al_wrap((p + 1n)), end, (smask & k), (cmask & k), soff);
      }
    }
  }
}

/**
 * When `imap[s..e)` ends in `(cmp-r 0 rc) (bcond "eq"/"ne" _)` testing `x0 == k-test` against either a diamond
 * discriminant `(100 -> k-err, 101 -> w)` or a same-block `(bl tgt)` whose summary proves `x1` has generated static
 * taint only at `x0 == k-err != k-test` (with bit 25 `x1-gen-only` set), return `(values reg-mask slot-w)` to clear.
 */
/** @param {readonly unknown[]} imap @param {bigint} s @param {bigint} i0 @param {readonly unknown[]} st @param {ReadonlyMap<unknown, unknown>} sums @returns {[bigint, bigint]} */
function xavA64SaDiscClear(imap, s, i0, st, sums) {
  if ((i0 < al_wrap((s + 2n)))) {
    return [0n, 0n];
  } else {
    const ins1 = al_at(imap, al_wrap((i0 - 1n)));
    if ((!(al_eq(head(ins1), sym("cmp-r"))))) {
      return [0n, 0n];
    } else {
      const a = xavI1(ins1);
      const b = xavI2(ins1);
      const consts = al_at(st, 13n);
      const dmDr = (
        (consts.has(100n) && consts.has(101n))
          ? al_map_get_or(consts, 104n, xavBit(al_map_get_or(consts, 102n, 0n)))
          : 0n
      );
      const aDr = (
        al_truthy(fixnump(a))
          ? (al_bool((a >= 0n)) && (al_bool((a < 30n)) && al_bool((!((dmDr & xavBit(a)) === 0n)))))
          : null
      );
      const bDr = (
        al_truthy(fixnump(b))
          ? (al_bool((b >= 0n)) && (al_bool((b < 30n)) && al_bool((!((dmDr & xavBit(b)) === 0n)))))
          : null
      );
      const rc = (al_truthy(aDr) ? b : (al_truthy(bDr) ? a : (al_equal(a, 0n) ? b : (al_equal(b, 0n) ? a : -1n))));
      if (((rc < 0n) || (!consts.has(rc)) || (!(al_truthy(xavA64K48P((consts.get(rc) ?? null))))))) {
        return [0n, 0n];
      } else {
        const kTest = (consts.get(rc) ?? null);
        const fromC = (
          consts.has(100n)
            ? (
              consts.has(101n)
                ? (
                  al_truthy((al_truthy(aDr) ? aDr : bDr))
                    ? al_bool((!((consts.get(100n) ?? null) === kTest)))
                    : null
                )
                : null
            )
            : null
        );
        const t1 = (al_truthy(fromC) ? (consts.get(101n) ?? null) : 0n);
        const rm0 = ((al_truthy(fromC) && (t1 > 0n)) ? t1 : 0n);
        const so0 = ((al_truthy(fromC) && (t1 < 0n)) ? t1 : ((al_truthy(fromC) && consts.has(103n)) ? (consts.get(103n) ?? null) : 0n));
        if (((al_at(st, 25n) === 0n) && (al_len(al_at(st, 23n)) === 0n))) {
          return [0n, 0n];
        } else {
          const lim = ((al_wrap((i0 - 18n)) > s) ? al_wrap((i0 - 18n)) : s);
          const bi = xavA64SaDiscFindBl(imap, al_wrap((i0 - 2n)), lim);
          const tgt = ((bi >= 0n) ? xavI1(al_at(imap, bi)) : null);
          const sv = (stringp(tgt) ? al_map_get_or(sums, tgt, null) : null);
          if ((vecp(sv) &&
            (al_len(sv) >= 7n) &&
            al_truthy(xavA64K48P(al_at(sv, 6n))) &&
            (!(al_at(sv, 6n) === kTest)) &&
            (!((al_at(st, 20n) & 33554432n) === 0n)))) {
            const [rm, soff] = xavA64SaDiscFwd(imap, al_wrap((bi + 1n)), al_wrap((i0 - 1n)), 2n, 0n, 0n);
            return [(rm0 | rm), ((al_truthy(al_at(st, 1n)) && (soff < 0n)) ? al_wrap((al_at(st, 3n) + soff)) : so0)];
          } else {
            return [rm0, so0];
          }
        }
      }
    }
  }
}

/**
 * If `imap[j]` (or `imap[j-2]` across a single `cmp-i`/`bcond` guard with no intervening write to `r` or `[x29+off]`)
 * is `(ldur-x r 29 off)` / `(ldr-x r 29 off)` with `off < 0` and `st` is framed, drop `hi`-only taint (bit 16) -- or
 * both bits (`18`) when `both-p` -- from the corresponding `eslots` word `fpo + off`.
 */
/** @param {readonly unknown[]} st @param {readonly unknown[]} imap @param {bigint} j @param {bigint} r @param {boolean} bothP @returns {readonly unknown[]} */
function xavA64StDropSlotFromLd(st, imap, j, r, bothP) {
  if (((!(al_truthy(al_at(st, 1n)))) || (j < 0n) || (r < 0n) || (r >= 30n))) {
    return st;
  } else {
    const ins0 = al_at(imap, j);
    const ins = (((al_eq(head(ins0), sym("ldur-x")) || al_eq(head(ins0), sym("ldr-x"))) &&
      al_equal(xavI1(ins0), r) &&
      al_equal(xavI2(ins0), 29n)) ? ins0 : (((j >= 2n) &&
      al_eq(head(ins0), sym("bcond")) &&
      al_eq(head(al_at(imap, al_wrap((j - 1n)))), sym("cmp-i"))) ? al_at(imap, al_wrap((j - 2n))) : ins0));
    if (((al_eq(head(ins), sym("ldur-x")) || al_eq(head(ins), sym("ldr-x"))) &&
      al_equal(xavI1(ins), r) &&
      al_equal(xavI2(ins), 29n) &&
      al_truthy(fixnump(xavI3(ins))) &&
      (xavI3(ins) < 0n))) {
      const w = al_wrap((al_at(st, 3n) + xavI3(ins)));
      const es = al_at(st, 23n);
      const ov = al_map_get_or(es, w, 0n);
      const clr = (al_truthy(bothP) ? 18n : 16n);
      if (((ov & clr) === 0n)) {
        return st;
      } else {
        const nv = (ov & (clr ^ 31n));
        return mapPut(xavA64StClone(st), 23n, ((nv === 0n) ? mapDel(es, w) : mapPut(es, w, nv)));
      }
    } else {
      return st;
    }
  }
}

/**
 * Drop each spilled `4000+off` consts marker whose `x29` word `[off, off + 8)` store `ins` may overwrite (any span on a
 * stack base, every key on a frame pointer of unknown offset), skipping in O(1) when no `4000` spill sentinel is present.
 */
/** @param {XaiIntIntMap} c @param {readonly unknown[]} ins @param {readonly unknown[]} st @returns {XaiIntIntMap} */
function xavA64ConstsSlotInval(c, ins, st) {
  if ((!c.has(4000n))) {
    return c;
  } else {
    const [isSt, base, lo, hi] = xavA64StoreSpan(ins);
    if ((!al_truthy(isSt))) {
      return c;
    } else {
      const [isStk, boff] = xavA64StkBaseOff(base, st);
      const fpo = al_at(st, 3n);
      const alo = al_wrap((boff + lo));
      const ahi = al_wrap((boff + hi));
      const all = ((!al_truthy(isStk)) ? ((base < 31n) ? xavA64FramePtrRegP(base, st) : null) : null);
      if (((!al_truthy(isStk)) && (!al_truthy(all)))) {
        return c;
      } else {
        return al_map_fold(((m, k, _v) => {
          if (((k >= 3000n) &&
            (k < 4000n) &&
            (al_truthy(all) ||
              ((al_wrap((fpo + al_wrap((k - 4000n)))) < ahi) && (al_wrap((fpo + al_wrap((k - 3992n)))) > alo))))) {
            return mapDel(m, k);
          } else {
            return m;
          }
        }), c, c);
      }
    }
  }
}

/**
 * Track MV `:ok`/`:err` discriminant keys (`100..101`) and `rt_alloc_clo` exact target markers after `bl`, `cset`
 * unsigned-bound flags (`5000`), static-closure markers on `adr-lbl-add`, and `4000+off` frame spills/reloads.
 */
/** @param {string} op @param {readonly unknown[]} ins @param {readonly unknown[]} st @param {readonly unknown[]} ctx @param {bigint} csa @param {XaiIntIntMap} nconsts1 @param {bigint} idx @returns {XaiIntIntMap} */
function xavA64StepConstsExtra(op, ins, st, ctx, csa, nconsts1, idx) {
  switch (op) {
    case sym("bl"):
    {
      if ((al_equal(xavI1(ins), "rt_alloc_clo") && (idx > 0n) && vecp(al_at(ctx, 3n)))) {
        const cl = xavA64BlkRegSrc(al_at(ctx, 3n), al_wrap((idx - 1n)), 0n, 256n, true);
        if ((stringp(cl) && (al_at(ctx, 2n)).has(cl))) {
          const sv = al_map_get_or(al_at(al_at(ctx, 9n), 0n), cl, null);
          const sm = ((sv === null) ? 0n : (al_at(sv, 5n) & 1023n));
          return mapPut(nconsts1, 0n, al_wrap((-281474976711000n - sm)));
        } else {
          return nconsts1;
        }
      } else if ((stringp(xavI1(ins)) && (!((csa & 2199023255552n) === 0n)))) {
        const sv = al_map_get_or(al_at(al_at(ctx, 9n), 0n), xavI1(ins), null);
        if ((vecp(sv) && (al_len(sv) >= 7n) && al_truthy(xavA64K48P(al_at(sv, 6n))))) {
          return mapPut(mapPut(xavA64DelDiscConsts(nconsts1), 100n, al_at(sv, 6n)), 101n, 2n);
        } else {
          return nconsts1;
        }
      } else {
        return nconsts1;
      }
    }
    case sym("csel"):
    {
      return xavA64CselDiscConsts(ins, st, ctx, nconsts1, idx);
    }
    case sym("cset"):
    {
      const d = xavI1(ins);
      const cc = xavI2(ins);
      if ((al_truthy(fixnump(d)) &&
        (d >= 0n) &&
        (d < 30n) &&
        (al_equal(cc, "cc") || al_equal(cc, "lo") || al_equal(cc, "b")) &&
        (idx > 0n) &&
        vecp(al_at(ctx, 3n)))) {
        const p1 = al_at(al_at(ctx, 3n), al_wrap((idx - 1n)));
        if ((al_eq(head(p1), sym("cmp-i")) &&
          al_truthy(fixnump(xavI1(p1))) &&
          (xavI1(p1) >= 0n) &&
          (xavI1(p1) < 30n) &&
          (!(xavI1(p1) === d)) &&
          al_truthy(fixnump(xavI2(p1))) &&
          (xavI2(p1) >= 1n) &&
          (xavI2(p1) < 4096n))) {
          return mapPut(mapPut(nconsts1, al_wrap((5000n + d)), (al_wrap((xavI1(p1) << 12n)) | xavI2(p1))), 5030n, 1n);
        } else {
          return nconsts1;
        }
      } else {
        return nconsts1;
      }
    }
    case sym("stur-x"):
    case sym("str-x"):
    {
      if (((al_len(al_at(st, 13n)) > 0n) &&
        al_equal(xavI2(ins), 29n) &&
        al_truthy(fixnump(xavI3(ins))) &&
        (xavI3(ins) < 0n) &&
        (xavI3(ins) >= -1000n) &&
        al_truthy(fixnump(xavI1(ins))) &&
        (xavI1(ins) >= 0n) &&
        (xavI1(ins) < 30n))) {
        const k = al_wrap((4000n + xavI3(ins)));
        const v = al_map_get_or(al_at(st, 13n), xavI1(ins), 0n);
        if (al_truthy(xavA64RoMarkP(v))) {
          return mapPut(mapPut(nconsts1, k, v), 4000n, 1n);
        } else if (nconsts1.has(k)) {
          return mapDel(nconsts1, k);
        } else {
          return nconsts1;
        }
      } else {
        return nconsts1;
      }
    }
    case sym("ldur-x"):
    case sym("ldr-x"):
    {
      if ((nconsts1.has(4000n) &&
        al_equal(xavI2(ins), 29n) &&
        al_truthy(fixnump(xavI3(ins))) &&
        (xavI3(ins) < 0n) &&
        (xavI3(ins) >= -1000n) &&
        al_truthy(fixnump(xavI1(ins))) &&
        (xavI1(ins) >= 0n) &&
        (xavI1(ins) < 30n) &&
        nconsts1.has(al_wrap((4000n + xavI3(ins)))))) {
        return mapPut(nconsts1, xavI1(ins), (nconsts1.get(al_wrap((4000n + xavI3(ins)))) ?? null));
      } else {
        return nconsts1;
      }
    }
    case sym("stp-off"):
    {
      if (((al_len(al_at(st, 13n)) > 0n) &&
        al_equal(xavI3(ins), 29n) &&
        al_truthy(fixnump(xavI4(ins))) &&
        (xavI4(ins) < 0n) &&
        (xavI4(ins) >= -125n))) {
        const o1 = al_wrap((8n * xavI4(ins)));
        const o2 = al_wrap((o1 + 8n));
        const k1 = al_wrap((4000n + o1));
        const k2 = al_wrap((4000n + o2));
        const r1 = xavI1(ins);
        const r2 = xavI2(ins);
        const v1 = (
          (al_truthy(fixnump(r1)) && (r1 >= 0n) && (r1 < 30n))
            ? al_map_get_or(al_at(st, 13n), r1, 0n)
            : 0n
        );
        const v2 = (
          (al_truthy(fixnump(r2)) && (r2 >= 0n) && (r2 < 30n))
            ? al_map_get_or(al_at(st, 13n), r2, 0n)
            : 0n
        );
        const m1 = (al_truthy(xavA64RoMarkP(v1)) ? mapPut(mapPut(nconsts1, k1, v1), 4000n, 1n) : (nconsts1.has(k1) ? mapDel(nconsts1, k1) : nconsts1));
        if (al_truthy(xavA64RoMarkP(v2))) {
          return mapPut(mapPut(m1, k2, v2), 4000n, 1n);
        } else if (m1.has(k2)) {
          return mapDel(m1, k2);
        } else {
          return m1;
        }
      } else {
        return nconsts1;
      }
    }
    case sym("ldp-off"):
    {
      if (((al_len(nconsts1) > 0n) &&
        al_equal(xavI3(ins), 29n) &&
        al_truthy(fixnump(xavI4(ins))) &&
        (xavI4(ins) < 0n) &&
        (xavI4(ins) >= -125n))) {
        const o1 = al_wrap((8n * xavI4(ins)));
        const o2 = al_wrap((o1 + 8n));
        const k1 = al_wrap((4000n + o1));
        const k2 = al_wrap((4000n + o2));
        const r1 = xavI1(ins);
        const r2 = xavI2(ins);
        const m1 = (
          (al_truthy(fixnump(r1)) && (r1 >= 0n) && (r1 < 30n) && nconsts1.has(k1))
            ? mapPut(nconsts1, r1, (nconsts1.get(k1) ?? null))
            : nconsts1
        );
        if ((al_truthy(fixnump(r2)) && (r2 >= 0n) && (r2 < 30n) && m1.has(k2))) {
          return mapPut(m1, r2, (m1.get(k2) ?? null));
        } else {
          return m1;
        }
      } else {
        return nconsts1;
      }
    }
    case sym("adr-lbl-add"):
    {
      if ((al_equal(xavI3(ins), 4n) &&
        al_truthy(fixnump(xavI1(ins))) &&
        (xavI1(ins) >= 0n) &&
        (xavI1(ins) < 30n) &&
        stringp(xavI2(ins)) &&
        al_truthy(xavScloLblP(xavI2(ins))))) {
        const ls = xavScloCodeLbls(xavI2(ins));
        const fe = al_at(ctx, 5n);
        const sums = al_at(al_at(ctx, 9n), 0n);
        const ok = (
          pairp(ls)
            ? xavListFold(
              ((a, f) => {
                return (al_truthy(a) ? a : al_bool(fe.has(f)));
              }),
              null,
              ls
            )
            : null
        );
        if ((!al_truthy(ok))) {
          return nconsts1;
        } else {
          const sm = xavListFold(
            ((m, f) => {
              const sv = al_map_get_or(sums, f, null);
              if ((sv === null)) {
                return m;
              } else {
                return (m | (al_at(sv, 5n) & 1023n));
              }
            }),
            0n,
            ls
          );
          return mapPut(nconsts1, xavI1(ins), al_wrap((-281474976711000n - sm)));
        }
      } else {
        return nconsts1;
      }
    }
    default:
    {
      return nconsts1;
    }
  }
}

/** Insert block id `b` into ascending deduplicated list `q` (O(1) on 1-2 element diamond frontiers, zero HAMT overhead). */
/** @param {bigint} b @param {readonly unknown[]} q @returns {readonly unknown[]} */
function xavA64SaInsBlk(b, q) {
  if ((q === null)) {
    return [b];
  } else if ((b === head(q))) {
    return q;
  } else if ((b < head(q))) {
    return cons(b, q);
  } else {
    return cons(head(q), xavA64SaInsBlk(b, tail(q)));
  }
}

/** Test whether GPR `r` (`0..28`) has its unboxed `nt5` bit (bits `30..58` of `tcm`) set. */
/** @param {bigint} tcm @param {bigint} r @returns {boolean} */
function xavA64TcmNt5P(tcm, r) {
  return (al_bool((r >= 0n)) && (al_bool((r < 29n)) && al_bool((!(((tcm >> 30n) & xavBit(r)) === 0n)))));
}

/** Set or clear GPR `r`'s `nt5` bit (`30+r`) in packed `tcm` without altering low 30 TC-derived bits. */
/** @param {bigint} tcm @param {bigint} r @param {boolean} on @returns {bigint} */
function xavA64TcmSetNt5(tcm, r, on) {
  if (((r < 0n) || (r >= 29n))) {
    return tcm;
  } else {
    const b = al_wrap((1n << (al_wrap((30n + r)) & 63n)));
    if (al_truthy(on)) {
      return (tcm | b);
    } else {
      return (tcm & (b ^ 576460752303423487n));
    }
  }
}

/** Compute 5-bit non-zero lane mask of a 60-bit packed 5x12-bit provenance word `w` in O(1) without loops. */
// local
/** @param {bigint} w @returns {bigint} */
function xavA64P5Nz(w) {
  if ((w === 0n)) {
    return 0n;
  } else {
    return ((((w & 4095n) === 0n) ? 0n : 1n) | ((((w & 16773120n) === 0n) ? 0n : 2n) | ((((w & 68702699520n) === 0n) ? 0n : 4n) | ((((w & 281406257233920n) === 0n) ? 0n : 8n) | (((w & 1152640029630136320n) === 0n) ? 0n : 16n)))));
  }
}

/** Compute 29-bit mask of GPRs `0..28` with non-zero provenance in packed summary state `sv` in O(1). */
// local
/** @param {readonly unknown[]} sv @param {bigint} _r @param {bigint} _acc @returns {bigint} */
function xavA64SaNz29(sv, _r, _acc) {
  return (xavA64P5Nz(al_at(sv, 0n)) | (al_wrap((xavA64P5Nz(al_at(sv, 1n)) << 5n)) | (al_wrap((xavA64P5Nz(al_at(sv, 2n)) << 10n)) | (al_wrap((xavA64P5Nz(al_at(sv, 3n)) << 15n)) | (al_wrap((xavA64P5Nz(al_at(sv, 4n)) << 20n)) | al_wrap(((xavA64P5Nz(al_at(sv, 5n)) & 15n) << 25n)))))));
}

/** Join packed `tcm` (`bits 0..29` = OR of TC-derived GPRs; `bits 30..58` = `nt5` intersection with clean-reg vacuity). */
/** @param {readonly unknown[]} ov @param {readonly unknown[]} sv @returns {bigint} */
function xavA64TcmJoin(ov, sv) {
  const ta = al_at(ov, 10n);
  const tb = al_at(sv, 10n);
  const tlo = ((ta & 1073741823n) | (tb & 1073741823n));
  const na = (ta >> 30n);
  const nb = (tb >> 30n);
  if ((na === nb)) {
    return (tlo | al_wrap((na << 30n)));
  } else {
    const nza = xavA64SaNz29(ov, 0n, 0n);
    const nzb = xavA64SaNz29(sv, 0n, 0n);
    const nj = ((na | (nza ^ 536870911n)) & (nb | (nzb ^ 536870911n)));
    return (tlo | al_wrap((nj << 30n)));
  }
}

/** Update `sp-off` across `movk d imm hw` (maintaining 48-bit `x1` constant in key `390`). */
/** @param {readonly unknown[]} ins */
function xavA64SaMovkSpoff(ins, d, spOff) {
  const so0 = ((spOff === null) ? null : xavA64SpoffDel(spOff, d));
  if ((al_equal(d, 1n) && (!(spOff === null)) && spOff.has(390n) && (xavI3(ins) <= 2n))) {
    const ok = (spOff.get(390n) ?? null);
    const hw = xavI3(ins);
    const lo = (ok & 281474976710655n);
    const nk = ((lo & (al_wrap((65535n << (al_wrap((hw * 16n)) & 63n))) ^ 281474976710655n)) | al_wrap((xavI2(ins) << (al_wrap((hw * 16n)) & 63n))));
    return mapPut(((so0 === null) ? new Map() : so0), 390n, nk);
  } else {
    return so0;
  }
}

/**
 * Compute updated `nt5` bit for `d` on a 2-source ALU/csel op (preserving `nt5` on `csel` when both operands are clean
 * or `nt5`), returning updated packed `tcm`.
 */
/** @param {string} op @param {bigint} d @param {bigint} p0 @param {bigint} p1 @param {bigint} p2 @param {bigint} p3 @param {bigint} p4 @param {bigint} p5 @param {bigint} nt @returns {bigint} */
function xavA64SaCselTcm(op, d, s1, s2, p0, p1, p2, p3, p4, p5, nt) {
  const on = (
    al_eq(op, sym("csel"))
      ? (
        al_truthy((
          (xavA64PGet(s1, p0, p1, p2, p3, p4, p5) === 0n)
            ? true
            : (al_truthy(fixnump(s1)) ? xavA64TcmNt5P(nt, s1) : null)
        ))
          ? (
            (xavA64PGet(s2, p0, p1, p2, p3, p4, p5) === 0n)
              ? true
              : (al_truthy(fixnump(s2)) ? xavA64TcmNt5P(nt, s2) : null)
          )
          : null
      )
      : null
  );
  return xavA64TcmSetNt5(nt, d, on);
}

/** Update `tcm` across a 1-source ALU op (`mov-rr`, `and-bm`, `add-i`, etc.), preserving low TC bits and high `nt5` bits. */
/** @param {string} op @param {readonly unknown[]} ins @param {bigint} d @param {bigint} v @param {boolean} isBm @param {bigint} tcm @returns {bigint} */
function xavA64SaAlu1Tcm(op, ins, d, sr, v, isBm, tcm) {
  const db = xavBit(d);
  const k = (db ^ 2147483647n);
  const sb = ((al_truthy(fixnump(sr)) && (sr >= 0n) && (sr < 31n)) ? xavBit(sr) : 0n);
  const nt0 = (((tcm & 1073741823n) & k) | (268435456n | (tcm & 576460751229681664n)));
  const nt1 = (((!(((tcm & 1073741823n) & sb) === 0n)) && (!al_truthy(isBm))) ? (nt0 | db) : nt0);
  return xavA64TcmSetNt5(nt1, d, al_or(
    (al_eq(op, sym("mov-rr")) ? (al_truthy(fixnump(sr)) ? xavA64TcmNt5P(tcm, sr) : null) : null),
    () => (
      (al_eq(op, sym("and-bm")) && (al_equal(xavI3(ins), 61n) && al_equal(xavI4(ins), 60n))) ||
      al_bool((v === 0n))
    )
  ));
}

/** Refine `sp-off` after a 1-source ALU op: record 48-bit `x1` constant on `mov-rr 1 sr`. */
/** @param {string} op @param {readonly unknown[]} imap @param {bigint} i */
function xavA64SaAlu1Spoff(op, imap, i, d, sr, so1a) {
  if ((al_eq(op, sym("mov-rr")) &&
    al_equal(d, 1n) &&
    al_truthy(fixnump(sr)) &&
    (sr >= 0n) &&
    (sr < 30n))) {
    const k1 = xavA64SaFindK48(imap, al_wrap((i - 1n)), ((al_wrap((i - 12n)) > 0n) ? al_wrap((i - 12n)) : 0n), sr);
    if (al_truthy(xavA64K48P(k1))) {
      return mapPut(((so1a === null) ? new Map() : so1a), 390n, k1);
    } else {
      return so1a;
    }
  } else {
    return so1a;
  }
}

/**
 * Advance the AArch64 unwritten stack byte set (state slot 32, entry-SP-relative ascending disjoint ranges via `xav-us-*`):
 * lowering sp adds newly allocated bytes as unwritten, raising sp drops freed bytes, `stp-pre` writes `[nsp, nsp+16)`
 * (except the frame-record and catch-top spills, which stay protected separately) and any own-frame store cuts its span.
 */
/** @param {readonly unknown[]} ins @param {readonly unknown[]} st @param {bigint} nsp */
function xavA64StepUs(ins, st, nsp) {
  const op = head(ins);
  const oldSp = al_at(st, 0n);
  const u0 = al_at(st, 32n);
  if ((al_eq(op, sym("stp-pre")) && (xavI3(ins) === 31n))) {
    const u1 = ((al_wrap((nsp + 16n)) < oldSp) ? xavUsAdd(u0, al_wrap((nsp + 16n)), oldSp, null) : u0);
    if ((al_equal(ins, [sym("stp-pre"), 29n, 30n, 31n, -2n]) ||
      al_equal(ins, [sym("stp-pre"), 9n, 30n, 31n, -2n]))) {
      return u1;
    } else {
      return xavUsCut(u1, nsp, al_wrap((nsp + 16n)));
    }
  } else if ((nsp < oldSp)) {
    return xavUsAdd(u0, nsp, oldSp, null);
  } else if ((nsp > oldSp)) {
    return xavUsDropBelow(u0, nsp);
  } else if ((u0 === null)) {
    return null;
  } else {
    switch (op) {
      case sym("stur-x"):
      case sym("str-x"):
      case sym("stur-d"):
      case sym("str-d"):
      case sym("stur-w"):
      case sym("str-w"):
      case sym("stur-s"):
      case sym("str-s"):
      case sym("stur-h"):
      case sym("str-h"):
      case sym("stur-b"):
      case sym("str-b"):
      case sym("stur-q"):
      case sym("str-q"):
      case sym("stp-off"):
      case sym("stp-d-off"):
      case sym("stp-q-off"):
      {
        const [_s, base, lo, hi] = xavA64StoreSpan(ins);
        const [isStk, boff] = xavA64StkBaseOff(base, st);
        if (al_truthy(isStk)) {
          return xavUsCut(u0, al_wrap((boff + lo)), al_wrap((boff + hi)));
        } else {
          return u0;
        }
      }
      default:
      {
        return u0;
      }
    }
  }
}

/** Update `sp-off` across `ldp-off r1 r2 29 off` for spilled `4000+off` (`xstr_*` / `xba_dfk_*`) markers. */
/** @param {string} op @param {readonly unknown[]} ins @param {unknown} so0 @param {unknown} spOff */
function xavA64SaLdpSpoff(op, ins, so0, spOff) {
  if ((al_eq(op, sym("ldp-off")) &&
    (!(spOff === null)) &&
    al_equal(xavI3(ins), 29n) &&
    al_truthy(fixnump(xavI4(ins))) &&
    (xavI4(ins) < 0n) &&
    (xavI4(ins) >= -125n))) {
    const o1 = al_wrap((8n * xavI4(ins)));
    const o2 = al_wrap((o1 + 8n));
    const k1 = al_wrap((4000n + o1));
    const k2 = al_wrap((4000n + o2));
    const r1 = xavI1(ins);
    const r2 = xavI2(ins);
    const s1 = (
      (al_truthy(fixnump(r1)) && (r1 >= 0n) && (r1 < 30n) && spOff.has(k1))
        ? mapPut(((so0 === null) ? new Map() : so0), al_wrap((300n + r1)), (spOff.get(k1) ?? null))
        : so0
    );
    if ((al_truthy(fixnump(r2)) && (r2 >= 0n) && (r2 < 30n) && spOff.has(k2))) {
      return mapPut(((s1 === null) ? new Map() : s1), al_wrap((300n + r2)), (spOff.get(k2) ?? null));
    } else {
      return s1;
    }
  } else {
    return so0;
  }
}

/**
 * Update `(values sp-off spm tcm)` across a single-register load `(ldur-x/ldr-x/...)` into `d` from `(b, off)`,
 * preserving `100+d` alias slots (only when `has-wr`), `4000+off` `xstr_*` spills, and `380` `may-t5 == 0` spills.
 */
/** @param {string} op @param {readonly unknown[]} ins @param {bigint} d @param {bigint} off @param {bigint} spm1a @param {bigint} tcm1a @param {boolean} hasWr @returns {[unknown, bigint, bigint]} */
function xavA64SaLdSpoff(op, ins, d, off, spOff, spm1a, tcm1a, hasWr) {
  const isX = ((al_eq(op, sym("ldur-x")) || al_eq(op, sym("ldr-x"))) && al_equal(xavI2(ins), 29n));
  const so0 = ((spOff === null) ? null : xavA64SpoffDel(spOff, d));
  const so1a = (
    (al_truthy(hasWr) && al_truthy(isX) && (d < 19n) && (off < 0n))
      ? mapPut(((so0 === null) ? new Map() : so0), al_wrap((100n + d)), off)
      : so0
  );
  const so1 = (
    (al_truthy(isX) &&
      (off < 0n) &&
      (off >= -1000n) &&
      (!(spOff === null)) &&
      spOff.has(al_wrap((4000n + off))))
      ? mapPut(((so1a === null) ? new Map() : so1a), al_wrap((300n + d)), (spOff.get(al_wrap((4000n + off))) ?? null))
      : so1a
  );
  const hit380 = (
    al_truthy(isX)
      ? (
        al_bool((!(spOff === null))) &&
        (al_bool(spOff.has(380n)) && al_bool((off === (spOff.get(380n) ?? null))))
      )
      : null
  );
  const tcm1 = xavA64TcmSetNt5(tcm1a, d, hit380);
  const spm1 = ((al_truthy(hit380) && (d === 0n)) ? (spm1a | 8796093022208n) : ((al_truthy(hit380) && (d === 1n)) ? (spm1a | 17592186044416n) : spm1a));
  return [so1, spm1, tcm1];
}

/** Update `tcm[30..58]` across `(ldp-off/ldp-post r1 r2 b imm)`, clearing overwritten `r1`/`r2` bits and restoring `380`. */
/** @param {string} op @param {bigint} r1 @param {bigint} r2 @param {bigint} b @param {bigint} off @param {bigint} tcm0 @returns {bigint} */
function xavA64SaLdpTcm(op, r1, r2, b, off, spOff, tcm0) {
  const t1 = xavA64TcmSetNt5(xavA64TcmSetNt5(tcm0, r1, null), r2, null);
  if ((al_eq(op, sym("ldp-off")) && al_equal(b, 29n) && (!(spOff === null)) && spOff.has(380n))) {
    if (((spOff.get(380n) ?? null) === off)) {
      return xavA64TcmSetNt5(t1, r1, true);
    } else if (((spOff.get(380n) ?? null) === al_wrap((off + 8n)))) {
      return xavA64TcmSetNt5(t1, r2, true);
    } else {
      return t1;
    }
  } else {
    return t1;
  }
}

/**
 * Scan backward from `j` down to `s` (stopping at any label, call, or write to `x1`) to find a spill `(stur-x 1 29 off)`
 * matching `off < 0` so a `:ok`/`:err` MV-discriminant clearing `x1` also clears its spilled frame copy.
 */
/** @param {readonly unknown[]} imap @param {bigint} s @param {bigint} j @returns {bigint} */
function xavA64SaFindX1Spill(imap, s, j) {
  if ((j < s)) {
    return 0n;
  } else {
    const ins = al_at(imap, j);
    const op = head(ins);
    if (((al_eq(op, sym("stur-x")) || al_eq(op, sym("str-x"))) &&
      al_equal(xavI1(ins), 1n) &&
      al_equal(xavI2(ins), 29n) &&
      al_truthy(fixnump(xavI3(ins))) &&
      (xavI3(ins) < 0n))) {
      return xavI3(ins);
    } else if ((al_eq(op, sym("lbl")) ||
      al_eq(op, sym("bl")) ||
      al_eq(op, sym("blr")) ||
      al_eq(op, sym("b")) ||
      al_eq(op, sym("br")) ||
      al_eq(op, sym("ret")))) {
      return 0n;
    } else if ((!((xavA64GprWriteMask(ins) & 2n) === 0n))) {
      return 0n;
    } else {
      return xavA64SaFindX1Spill(imap, s, al_wrap((j - 1n)));
    }
  }
}

/**
 * Apply callee summary `sv` (returns, FP, TC-out, store sinks) to caller's provenance state, or runtime field-reader mask
 * `rt-pm`; when `staged-p` holds (`rt_call_clo`, `rt_b_funcall`, `rt_b_apply`), GPR args come from `sp-staged`.
 */
/** @param {bigint} rtPm @param {bigint} p0 @param {bigint} p1 @param {bigint} fp0 @param {bigint} fp1 @param {bigint} fph @param {boolean} stagedP @param {bigint} spStaged @param {bigint} tcProbe @returns {[bigint, bigint, bigint, bigint, bigint, unknown, bigint, bigint]} */
function xavA64SaCallEffect(sv, rtPm, p0, p1, fp0, fp1, fph, tc, stagedP, spStaged, tcProbe) {
  const d815 = (fp1 & 1152640029630136320n);
  if ((!(rtPm === 0n))) {
    return [xavA64SaApplyDep(rtPm, p0, p1, 0n, 0n), 0n, 0n, d815, 0n, tc, 0n, 0n];
  } else if ((sv === null)) {
    return [0n, 0n, 0n, d815, 0n, tc, 0n, 0n];
  } else {
    const afp = xavA64FpCallerUnion(fp0, fp1, fph);
    const trRaw = ((al_len(sv) >= 8n) ? al_at(sv, 7n) : 8589934591n);
    const tcrd = ((trRaw & 8589934591n) | al_wrap((((trRaw >> 51n) & 255n) << 51n)));
    const tsink = xavA64SaTsinkMask(trRaw);
    const [atc, ptcr] = xavA64SaTcArgFor(tc, tcrd, 0n, 0n, tcProbe);
    const [atcSt, _ps] = ((tsink === tcrd) ? [atc, ptcr] : xavA64SaTcArgFor(tc, tsink, 0n, 0n, tcProbe));
    const gen = al_at(sv, 0n);
    const g0 = al_at(sv, 1n);
    const g1 = al_at(sv, 2n);
    const f0 = al_at(sv, 3n);
    const f1 = al_at(sv, 4n);
    const meta = al_at(sv, 5n);
    const r0 = ((((gen & 1n) === 0n) ? 0n : 1024n) | xavA64SaApplyDep((g0 & 1023n), p0, p1, afp, atc));
    const r1 = ((((gen & 2n) === 0n) ? 0n : 1024n) | xavA64SaApplyDep(((g0 >> 10n) & 1023n), p0, p1, afp, atc));
    const r2 = ((((gen & 4n) === 0n) ? 0n : 1024n) | xavA64SaApplyDep(((g0 >> 20n) & 1023n), p0, p1, afp, atc));
    const r3 = ((((gen & 8n) === 0n) ? 0n : 1024n) | xavA64SaApplyDep(((g0 >> 30n) & 1023n), p0, p1, afp, atc));
    const r4 = ((((gen & 16n) === 0n) ? 0n : 1024n) | xavA64SaApplyDep((g1 & 1023n), p0, p1, afp, atc));
    const r5 = ((((gen & 32n) === 0n) ? 0n : 1024n) | xavA64SaApplyDep(((g1 >> 10n) & 1023n), p0, p1, afp, atc));
    const r6 = ((((gen & 64n) === 0n) ? 0n : 1024n) | xavA64SaApplyDep(((g1 >> 20n) & 1023n), p0, p1, afp, atc));
    const r7 = ((((gen & 128n) === 0n) ? 0n : 1024n) | xavA64SaApplyDep(((g1 >> 30n) & 1023n), p0, p1, afp, atc));
    const np0 = (r0 | (al_wrap((r1 << 12n)) | (al_wrap((r2 << 24n)) | (al_wrap((r3 << 36n)) | al_wrap((r4 << 48n))))));
    const np1 = (r5 | (al_wrap((r6 << 12n)) | al_wrap((r7 << 24n))));
    const d0 = ((((gen & 256n) === 0n) ? 0n : 1024n) | xavA64SaApplyDep((f0 & 1023n), p0, p1, afp, atc));
    const d1 = ((((gen & 512n) === 0n) ? 0n : 1024n) | xavA64SaApplyDep(((f0 >> 10n) & 1023n), p0, p1, afp, atc));
    const d2 = ((((gen & 1024n) === 0n) ? 0n : 1024n) | xavA64SaApplyDep(((f0 >> 20n) & 1023n), p0, p1, afp, atc));
    const d3 = ((((gen & 2048n) === 0n) ? 0n : 1024n) | xavA64SaApplyDep(((f0 >> 30n) & 1023n), p0, p1, afp, atc));
    const d4 = ((((gen & 4096n) === 0n) ? 0n : 1024n) | xavA64SaApplyDep((f1 & 1023n), p0, p1, afp, atc));
    const d5 = ((((gen & 8192n) === 0n) ? 0n : 1024n) | xavA64SaApplyDep(((f1 >> 10n) & 1023n), p0, p1, afp, atc));
    const d6 = ((((gen & 16384n) === 0n) ? 0n : 1024n) | xavA64SaApplyDep(((f1 >> 20n) & 1023n), p0, p1, afp, atc));
    const d7 = ((((gen & 32768n) === 0n) ? 0n : 1024n) | xavA64SaApplyDep(((f1 >> 30n) & 1023n), p0, p1, afp, atc));
    const nfp0 = (d0 | (al_wrap((d1 << 12n)) | (al_wrap((d2 << 24n)) | (al_wrap((d3 << 36n)) | al_wrap((d4 << 48n))))));
    const fhiG = ((gen >> 24n) & 65535n);
    const fhiM = ((meta >> 30n) & 65535n);
    const fhiP = xavA64SaApplyDep(((meta >> 20n) & 1023n), p0, p1, afp, atc);
    const fhiV = (((fhiG === 0n) ? 0n : 1024n) | fhiP);
    const nfph = (fhiG | ((fhiP === 0n) ? 0n : fhiM));
    const nfp1 = (d5 | (al_wrap((d6 << 12n)) | (al_wrap((d7 << 24n)) | (al_wrap((fhiV << 36n)) | d815))));
    const tcv = ((((gen & 1099511627776n) === 0n) ? 0n : 1024n) | xavA64SaApplyDep(((meta >> 10n) & 1023n), p0, p1, afp, atc));
    const ntc = xavA64SaTcOrUnk(tc, tcv);
    const m10 = (meta & 1023n);
    const nstin0 = (
      al_truthy(stagedP)
        ? (spStaged | xavA64SaApplyDep((m10 & 768n), 0n, 0n, afp, atcSt))
        : xavA64SaApplyDep(m10, p0, p1, afp, atcSt)
    );
    const nstin = ((nstin0 & 1023n) | (((nstin0 & 2048n) === 0n) ? 0n : 512n));
    const ptcr1 = (((nstin0 & 2048n) === 0n) ? ptcr : (ptcr | 4294967296n));
    return [np0, np1, nfp0, nfp1, nfph, ntc, nstin, ptcr1];
  }
}

/**
 * Remove `r` (its literal marker `300+r`, upper bound `500+r`, `cset` flag `5000`, and any `100+r` / `100+k -> r` alias)
 * from `sp-off`.
 */
/** @param {bigint} r */
function xavA64SpoffDel(so, r) {
  if ((so === null)) {
    return null;
  } else {
    const s0a = (so.has(al_wrap((300n + r))) ? mapDel(so, al_wrap((300n + r))) : so);
    const s0b0 = (s0a.has(al_wrap((500n + r))) ? mapDel(s0a, al_wrap((500n + r))) : s0a);
    const s0b1 = (
      (!s0b0.has(5030n))
        ? s0b0
        : al_map_fold(((m, k, v) => {
          if (((k >= 5000n) && (k < 5030n) && ((r === al_wrap((k - 5000n))) || (r === ((v >> 12n) & 31n))))) {
            return mapDel(m, k);
          } else {
            return m;
          }
        }), s0b0, s0b0)
    );
    const s0b = ((r === 1n) ? (s0b1.has(390n) ? mapDel(s0b1, 390n) : s0b1) : s0b1);
    const s0c = (
      (s0b.has(391n) && s0b.has(392n))
        ? (() => {
          const rm = (s0b.get(392n) ?? null);
          const rb = xavBit(r);
          if ((r === al_map_get_or(s0b, 393n, 1n))) {
            return mapDel(mapDel((s0b.has(393n) ? mapDel(s0b, 393n) : s0b), 391n), 392n);
          } else if ((!((rm & rb) === 0n))) {
            const rm1 = (rm & (rb ^ 1073741823n));
            if ((rm1 === 0n)) {
              return mapDel(mapDel((s0b.has(393n) ? mapDel(s0b, 393n) : s0b), 391n), 392n);
            } else {
              return mapPut(s0b, 392n, rm1);
            }
          } else {
            return s0b;
          }
        })()
        : s0b
    );
    const s1 = (s0c.has(r) ? mapDel(s0c, r) : s0c);
    const s2 = (((r < 19n) && s1.has(al_wrap((100n + r)))) ? mapDel(s1, al_wrap((100n + r))) : s1);
    const s3 = ((r === 0n) ? mapDel((s2.has(200n) ? mapDel(s2, 200n) : s2), 201n) : s2);
    const s4 = (
      ((r >= 19n) && (r <= 25n))
        ? al_map_fold(((m, k, v) => {
          if (((k >= 100n) && (k < 119n) && (v === r))) {
            return mapDel(m, k);
          } else {
            return m;
          }
        }), s3, s3)
        : s3
    );
    if ((al_len(s4) === 0n)) {
      return null;
    } else {
      return s4;
    }
  }
}

/**
 * Drop `sp-off` alias keys (`100..200`) and spilled-marker keys (`3000..3999`, encoding `4000+off`) whose `x29` word
 * overlaps `[lo, hi)` (or every such key when `drop-all` is set for an unknown-offset frame alias).
 */
/** @param {bigint} lo @param {bigint} hi @param {boolean} dropAll */
function xavA64SpoffInvalSlot(so, lo, hi, dropAll) {
  if ((so === null)) {
    return null;
  } else {
    const s1 = al_map_fold(((m, k, v) => {
      if (((k >= 3000n) &&
        (k < 4000n) &&
        (al_truthy(dropAll) || ((al_wrap((k - 4000n)) < hi) && (al_wrap((k - 3992n)) > lo))))) {
        return mapDel(m, k);
      } else if (((k >= 100n) &&
        (k < 210n) &&
        (v < 0n) &&
        (al_truthy(dropAll) || ((v < hi) && (al_wrap((v + 8n)) > lo))))) {
        return mapDel(m, k);
      } else {
        return m;
      }
    }), so, so);
    if ((al_len(s1) === 0n)) {
      return null;
    } else {
      return s1;
    }
  }
}

/** Remove all registers in 30-bit mask `wm` (and caller-saved `100..118`/`200` on calls) from `sp-off`. */
/** @param {bigint} wm */
function xavA64SpoffDelMask(so, wm) {
  if (((so === null) || (wm === 0n))) {
    return so;
  } else {
    const r = xavA64FirstBit(wm, 0n);
    return xavA64SpoffDelMask(xavA64SpoffDel(so, r), (wm & al_wrap((wm - 1n))));
  }
}

/** Join two `sp-off` maps: exact agreement on offsets/markers and `max` on `500..529` unsigned upper bounds. */
function xavA64SpoffJoin(a, b) {
  if (al_eq(a, b)) {
    return a;
  } else if (((a === null) || (b === null))) {
    return null;
  } else {
    const m = al_map_fold(((acc, k, v) => {
      if ((!b.has(k))) {
        return acc;
      } else {
        const vb = (b.get(k) ?? null);
        if ((vb === v)) {
          return mapPut(acc, k, v);
        } else if (((k >= 500n) && (k < 530n) && (v < 2147483648n) && (vb < 2147483648n))) {
          return mapPut(acc, k, ((v > vb) ? v : vb));
        } else {
          return acc;
        }
      }
    }), new Map(), a);
    if ((al_len(m) === 0n)) {
      return null;
    } else {
      return m;
    }
  }
}

/**
 * Extract the effective TC store-sink mask from summary slot `tr` (using probed `tsink[0..7]` when bit 41 is set,
 * probed `tsink[8..15]` when bit 50 is set, preserving high slot count `hi-n` in bits 51..58, and falling back otherwise).
 */
/** @param {bigint} tr @returns {bigint} */
function xavA64SaTsinkMask(tr) {
  const lo = ((!((tr & 2199023255552n) === 0n)) ? ((tr >> 33n) & 255n) : (tr & 255n));
  const hi = ((!((tr & 1125899906842624n) === 0n)) ? al_wrap((((tr >> 42n) & 255n) << 8n)) : (tr & 65280n));
  const hn = al_wrap((((tr >> 51n) & 255n) << 51n));
  return (lo | (hi | (hn | (tr & 8589869056n))));
}

/**
 * Update `sp-off` across generic `stp-off` frame-slot spills for `380` (`may-t5 == 0` slot), only recording `380` when
 * the spilled register actually carries `gen` (bit 10) AND `nt5` in `tcm`.
 */
/** @param {string} op @param {readonly unknown[]} ins @param {bigint} tcm @param {bigint} p0 @param {bigint} p1 @param {bigint} p2 @param {bigint} p3 @param {bigint} p4 @param {bigint} p5 */
function xavA64SaGenericSpoff(op, ins, spOff, tcm, p0, p1, p2, p3, p4, p5) {
  if ((al_eq(op, sym("stp-off")) &&
    al_equal(xavI3(ins), 29n) &&
    al_truthy(fixnump(xavI4(ins))) &&
    (xavI4(ins) < 0n))) {
    const o1 = al_wrap((8n * xavI4(ins)));
    const o2 = al_wrap((o1 + 8n));
    const r1 = xavI1(ins);
    const r2 = xavI2(ins);
    const k2 = (
      al_truthy(fixnump(r2))
        ? (
          al_truthy(xavA64TcmNt5P(tcm, r2))
            ? al_bool((!((xavA64PGet(r2, p0, p1, p2, p3, p4, p5) & 1024n) === 0n)))
            : null
        )
        : null
    );
    const k1 = (
      al_truthy(fixnump(r1))
        ? (
          al_truthy(xavA64TcmNt5P(tcm, r1))
            ? al_bool((!((xavA64PGet(r1, p0, p1, p2, p3, p4, p5) & 1024n) === 0n)))
            : null
        )
        : null
    );
    if (al_truthy(k2)) {
      return mapPut(((spOff === null) ? new Map() : spOff), 380n, o2);
    } else if (al_truthy(k1)) {
      return mapPut(((spOff === null) ? new Map() : spOff), 380n, o1);
    } else if (((!(spOff === null)) &&
      spOff.has(380n) &&
      (((spOff.get(380n) ?? null) === o1) || ((spOff.get(380n) ?? null) === o2)))) {
      return mapDel(spOff, 380n);
    } else {
      return spOff;
    }
  } else {
    return spOff;
  }
}

/**
 * When `eq-p` holds after `(cmp-i r k)` with `0 <= r < 30` and `0 <= k < 4096`, `r` equals small integer `k` and cannot
 * hold any static label or pointer: clear `r`'s provenance and set `tcm`'s unboxed `nt5` bit `30+r`.
 */
/** @param {readonly unknown[]} st @param {readonly unknown[]} imap @param {bigint} s @param {bigint} i0 @param {boolean} eqP @returns {readonly unknown[]} */
function xavA64SaEqSmallClear(st, imap, s, i0, eqP) {
  if (((!al_truthy(eqP)) || (i0 < al_wrap((s + 1n))))) {
    return st;
  } else {
    const p1 = al_at(imap, al_wrap((i0 - 1n)));
    if ((al_eq(head(p1), sym("cmp-i")) &&
      al_truthy(fixnump(xavI1(p1))) &&
      (xavI1(p1) >= 0n) &&
      (xavI1(p1) < 30n) &&
      al_truthy(fixnump(xavI2(p1))) &&
      (xavI2(p1) >= 0n) &&
      (xavI2(p1) < 4096n))) {
      const r = xavI1(p1);
      if (((xavA64PGet(
          r,
          al_at(st, 0n),
          al_at(st, 1n),
          al_at(st, 2n),
          al_at(st, 3n),
          al_at(st, 4n),
          al_at(st, 5n)
        ) === 0n) &&
        al_truthy(xavA64TcmNt5P(al_at(st, 10n), r)))) {
        return st;
      } else {
        const [q0, q1, q2, q3, q4, q5] = xavA64PSet(
  r,
  0n,
  al_at(st, 0n),
  al_at(st, 1n),
  al_at(st, 2n),
  al_at(st, 3n),
  al_at(st, 4n),
  al_at(st, 5n)
);
        return [
          q0,
          q1,
          q2,
          q3,
          q4,
          q5,
          al_at(st, 6n),
          al_at(st, 7n),
          al_at(st, 8n),
          al_at(st, 9n),
          xavA64TcmSetNt5(al_at(st, 10n), r, true),
          al_at(st, 11n),
          al_at(st, 12n),
          al_at(st, 13n),
          al_at(st, 14n),
          al_at(st, 15n),
          al_at(st, 16n)
        ];
      }
    } else {
      return st;
    }
  }
}

/**
 * Check whether every caller GPR `0..7` carrying `gen` (bit 10) into callee `dep0` (`0..1023`) has `nt5` set in `tcm`
 * (and neither FP nor TC `gen` enters `dep0`), so a callee with `may-t15 == 0` preserves `may-t15 == 0` on its result.
 */
/** @param {bigint} dep0 @param {bigint} p0 @param {bigint} p1 @param {bigint} fp0 @param {bigint} fp1 @param {bigint} fph @param {bigint} tcm @returns {boolean} */
function xavA64SaInNt5P(dep0, p0, p1, fp0, fp1, fph, tc, tcm) {
  if ((((!((dep0 & 256n) === 0n)) && (!((xavA64FpCallerUnion(fp0, fp1, fph) & 1024n) === 0n))) ||
    ((!((dep0 & 512n) === 0n)) && (!((xavA64SaTcOut(tc) & 1024n) === 0n))))) {
    return null;
  } else {
    const d8 = (dep0 & 255n);
    const nm = (tcm >> 30n);
    if ((d8 === 0n)) {
      return true;
    } else {
      return (
        (
          al_bool(((d8 & 1n) === 0n)) ||
          (al_bool(((p0 & 1024n) === 0n)) || al_bool((!((nm & 1n) === 0n))))
        ) &&
        (
          (
            al_bool(((d8 & 2n) === 0n)) ||
            (al_bool((((p0 >> 12n) & 1024n) === 0n)) || al_bool((!((nm & 2n) === 0n))))
          ) &&
          (
            (
              al_bool(((d8 & 4n) === 0n)) ||
              (al_bool((((p0 >> 24n) & 1024n) === 0n)) || al_bool((!((nm & 4n) === 0n))))
            ) &&
            (
              (
                al_bool(((d8 & 8n) === 0n)) ||
                (al_bool((((p0 >> 36n) & 1024n) === 0n)) || al_bool((!((nm & 8n) === 0n))))
              ) &&
              (
                (
                  al_bool(((d8 & 16n) === 0n)) ||
                  (al_bool((((p0 >> 48n) & 1024n) === 0n)) || al_bool((!((nm & 16n) === 0n))))
                ) &&
                (
                  (
                    al_bool(((d8 & 32n) === 0n)) ||
                    (al_bool(((p1 & 1024n) === 0n)) || al_bool((!((nm & 32n) === 0n))))
                  ) &&
                  (
                    (
                      al_bool(((d8 & 64n) === 0n)) ||
                      (al_bool((((p1 >> 12n) & 1024n) === 0n)) || al_bool((!((nm & 64n) === 0n))))
                    ) &&
                    (
                      al_bool(((d8 & 128n) === 0n)) ||
                      (al_bool((((p1 >> 24n) & 1024n) === 0n)) || al_bool((!((nm & 128n) === 0n))))
                    )
                  )
                )
              )
            )
          )
        )
      );
    }
  }
}

/** Compute 30-bit mask of GPRs `0..29` whose bit 10 (`gen`) is set in packed summary state `sv`. */
// local
/** @param {readonly unknown[]} sv @param {bigint} r @param {bigint} acc @returns {bigint} */
function xavA64SaGen30(sv, r, acc) {
  if ((r >= 30n)) {
    return acc;
  } else {
    const v = xavA64PGet(
      r,
      al_at(sv, 0n),
      al_at(sv, 1n),
      al_at(sv, 2n),
      al_at(sv, 3n),
      al_at(sv, 4n),
      al_at(sv, 5n)
    );
    return xavA64SaGen30(sv, al_wrap((r + 1n)), (((v & 1024n) === 0n) ? acc : (acc | xavBit(r))));
  }
}

/** Compute preserved `392` mask for `(k, rm, dr)` from one side against the other side's `(g-oth, h0-oth, x0-oth, h1-oth, x1-oth, p1-oth, so-oth)`. */
// local
/** @param {bigint} k @param {bigint} rm @param {bigint} dr @param {bigint} gOth @param {boolean} h0Oth @param {bigint} x0Oth @param {boolean} h1Oth @param {boolean} p1Oth @returns {bigint} */
function xavA64SaX1dKeep(k, rm, dr, gOth, h0Oth, x0Oth, h1Oth, p1Oth, soOth) {
  if (al_truthy((
    (dr === 0n)
      ? (al_truthy(h0Oth) ? al_bool((x0Oth === k)) : null)
      : ((dr === 1n) ? (al_truthy(h1Oth) ? al_bool(((soOth.get(390n) ?? null) === k)) : null) : null)
  ))) {
    return rm;
  } else if ((al_truthy(p1Oth) &&
    ((soOth.get(391n) ?? null) === k) &&
    (al_map_get_or(soOth, 393n, 1n) === dr))) {
    return (rm & ((soOth.get(392n) ?? null) | (gOth ^ 1073741823n)));
  } else {
    return (rm & (gOth ^ 1073741823n));
  }
}

/**
 * Preserve or create `x0`/`x1`-discriminant diamond correlation `(391 -> k-err, 392 -> gen-rm, 393 -> dreg)` in
 * `sp-off` across a summary CFG join of `ov` and `sv` (`soj` = key-wise join; a triple whose `393` disagreed is dropped).
 */
/** @param {readonly unknown[]} ov @param {readonly unknown[]} sv */
function xavA64SaMergeX1d(soj, soa, sob, ov, sv) {
  const so0 = (
    ((!(soj === null)) && soj.has(392n) && (!soj.has(393n)))
      ? (() => {
        const m = mapDel((soj.has(391n) ? mapDel(soj, 391n) : soj), 392n);
        if ((al_len(m) === 0n)) {
          return null;
        } else {
          return m;
        }
      })()
      : soj
  );
  const h0a = xavA64K48P(al_at(ov, 16n));
  const h0b = xavA64K48P(al_at(sv, 16n));
  const h1a = (al_bool((!(soa === null))) && al_bool(soa.has(390n)));
  const h1b = (al_bool((!(sob === null))) && al_bool(sob.has(390n)));
  const p1a = (al_bool((!(soa === null))) && (al_bool(soa.has(391n)) && al_bool(soa.has(392n))));
  const p1b = (al_bool((!(sob === null))) && (al_bool(sob.has(391n)) && al_bool(sob.has(392n))));
  if (((!(al_truthy(h0a) ||
      al_truthy(h0b) ||
      al_truthy(h1a) ||
      al_truthy(h1b) ||
      al_truthy(p1a) ||
      al_truthy(p1b))) ||
    (al_truthy(h0a) && al_truthy(h0b) && (al_at(ov, 16n) === al_at(sv, 16n))))) {
    return so0;
  } else {
    const ga = xavA64SaGen30(ov, 0n, 0n);
    const gb = xavA64SaGen30(sv, 0n, 0n);
    const ra = (ga & (gb ^ 1073741823n));
    const rb = (gb & (ga ^ 1073741823n));
    const ka = (
      al_truthy(p1a)
        ? (() => {
          const k = (soa.get(391n) ?? null);
          const dr = al_map_get_or(soa, 393n, 1n);
          const rm = (
            ((dr === 0n) && al_truthy(h0a) && (al_at(ov, 16n) === k))
              ? ((soa.get(392n) ?? null) | ga)
              : (soa.get(392n) ?? null)
          );
          return xavA64SaX1dKeep(k, rm, dr, gb, h0b, al_at(sv, 16n), h1b, p1b, sob);
        })()
        : 0n
    );
    const kb = (
      (al_truthy(p1b) && (ka === 0n))
        ? (() => {
          const k = (sob.get(391n) ?? null);
          const dr = al_map_get_or(sob, 393n, 1n);
          const rm = (
            ((dr === 0n) && al_truthy(h0b) && (al_at(sv, 16n) === k))
              ? ((sob.get(392n) ?? null) | gb)
              : (sob.get(392n) ?? null)
          );
          return xavA64SaX1dKeep(k, rm, dr, ga, h0a, al_at(ov, 16n), h1a, p1a, soa);
        })()
        : 0n
    );
    const base = ((so0 === null) ? new Map() : so0);
    if ((ka > 0n)) {
      return mapPut(mapPut(mapPut(base, 391n, (soa.get(391n) ?? null)), 392n, ka), 393n, al_map_get_or(soa, 393n, 1n));
    } else if ((kb > 0n)) {
      return mapPut(mapPut(mapPut(base, 391n, (sob.get(391n) ?? null)), 392n, kb), 393n, al_map_get_or(sob, 393n, 1n));
    } else if ((al_truthy(h0a) && (ra > 0n) && ((!al_truthy(h0b)) || (rb === 0n) || (!((ra & 2n) === 0n))))) {
      return mapPut(mapPut(mapPut(base, 391n, al_at(ov, 16n)), 392n, ra), 393n, 0n);
    } else if ((al_truthy(h0b) && (rb > 0n))) {
      return mapPut(mapPut(mapPut(base, 391n, al_at(sv, 16n)), 392n, rb), 393n, 0n);
    } else if ((al_truthy(h0a) && (ra > 0n))) {
      return mapPut(mapPut(mapPut(base, 391n, al_at(ov, 16n)), 392n, ra), 393n, 0n);
    } else if ((al_truthy(h1a) && (ra > 0n) && (rb === 0n))) {
      return mapPut(mapPut(mapPut(base, 391n, (soa.get(390n) ?? null)), 392n, ra), 393n, 1n);
    } else if ((al_truthy(h1b) && (rb > 0n) && (ra === 0n))) {
      return mapPut(mapPut(mapPut(base, 391n, (sob.get(390n) ?? null)), 392n, rb), 393n, 1n);
    } else {
      return so0;
    }
  }
}

/** Drop ONLY the high half (`clo-gen`, bits 30..59) of `sa-m` for register `r` (0..29) on `st`, keeping low `sa-m` intact. */
/** @param {readonly unknown[]} st @param {bigint} r @returns {readonly unknown[]} */
function xavA64StDropHi(st, r) {
  if (((r < 0n) || (r >= 30n))) {
    return st;
  } else {
    const sa = al_at(st, 25n);
    const b = xavBit(al_wrap((r + 30n)));
    if (((sa & b) === 0n)) {
      return st;
    } else {
      return mapPut(xavA64StClone(st), 25n, (sa & (b ^ 1152921504606846975n)));
    }
  }
}

/**
 * When `imap[s..i0]` ends in `(and-bm t r 0 2) (cmp-i t k) (bcond "eq"/"ne" _)` testing `(r & 7) == k`, return
 * `(values r k)`; else `(values -1 -1)`.
 * Scan backward up to 4 instructions from `j` (stopping at any label, call, or write to `tr`/`src`) to find
 * `(and-bm tr src 0 2)` feeding `(cmp-i tr k) (bcond ...)`.
 */
// local
/** @param {readonly unknown[]} imap @param {bigint} s @param {bigint} j @param {bigint} tr @param {bigint} rem @returns {bigint} */
function xavA64FindTagAnd(imap, s, j, tr, rem) {
  if (((j < s) || (rem < 0n))) {
    return -1n;
  } else {
    const ins = al_at(imap, j);
    const op = head(ins);
    if ((al_eq(op, sym("and-bm")) &&
      al_equal(xavI1(ins), tr) &&
      al_equal(xavI3(ins), 0n) &&
      al_equal(xavI4(ins), 2n) &&
      al_truthy(fixnump(xavI2(ins))))) {
      return xavI2(ins);
    } else if ((al_eq(op, sym("lbl")) ||
      al_eq(op, sym("bl")) ||
      al_eq(op, sym("blr")) ||
      al_eq(op, sym("b")) ||
      al_eq(op, sym("br")) ||
      al_eq(op, sym("ret")))) {
      return -1n;
    } else if ((!((xavA64GprWriteMask(ins) & xavBit(tr)) === 0n))) {
      return -1n;
    } else {
      const sr = xavA64FindTagAnd(imap, s, al_wrap((j - 1n)), tr, al_wrap((rem - 1n)));
      if (((sr >= 0n) && ((xavA64GprWriteMask(ins) & xavBit(sr)) === 0n))) {
        return sr;
      } else {
        return -1n;
      }
    }
  }
}

/**
 * If `(at imap i0)` is a `bcond` preceded by `(cmp-i tr k)` whose `tr` comes from `(and-bm tr src 0 2)` within 4
 * straight-line instructions (allowing fallthrough `bcond` with no intervening `lbl`, call, or write to `tr`/`src`),
 * return `(values src k)`, else `(values -1 -1)`.
 */
/** @param {readonly unknown[]} imap @param {bigint} s @param {bigint} i0 @returns {[bigint, bigint]} */
function xavA64TagTestInfo(imap, s, i0) {
  if ((i0 < al_wrap((s + 1n)))) {
    return [-1n, -1n];
  } else {
    const p1 = al_at(imap, al_wrap((i0 - 1n)));
    if ((al_eq(head(p1), sym("cmp-i")) &&
      al_truthy(fixnump(xavI1(p1))) &&
      (xavI1(p1) >= 0n) &&
      (xavI1(p1) < 30n) &&
      al_truthy(fixnump(xavI2(p1))))) {
      const sr = xavA64FindTagAnd(imap, 0n, al_wrap((i0 - 2n)), xavI1(p1), 4n);
      if ((sr >= 0n)) {
        return [sr, xavI2(p1)];
      } else {
        return [-1n, -1n];
      }
    } else {
      return [-1n, -1n];
    }
  }
}

/**
 * Per-register `sa-m` (both halves) reload transfer for `ldp-off` / `ldp-post` so taint on one 8-byte stack/TC word
 * never smears onto its pair neighbor and `eslots` bit 16 restores into `hi` half.
 */
/** @param {readonly unknown[]} ins @param {readonly unknown[]} st @param {bigint} sa0 @param {bigint} sa @param {bigint} hi0 @param {bigint} hi @param {bigint} w30 @returns {bigint} */
function xavA64StepSaLdp(ins, st, sa0, sa, hi0, hi, w30) {
  const op = head(ins);
  const b = xavI3(ins);
  const bb = (((b >= 0n) && (b < 30n)) ? xavBit(b) : 0n);
  const nhiB = ((!((bb & hi) === 0n)) ? (hi0 | w30) : hi0);
  if ((!((bb & sa) === 0n))) {
    return ((sa0 | w30) | al_wrap((nhiB << 30n)));
  } else {
    const r1 = xavI1(ins);
    const r2 = xavI2(ins);
    const m1 = (((r1 >= 0n) && (r1 < 30n)) ? xavBit(r1) : 0n);
    const m2 = (((r2 >= 0n) && (r2 < 30n)) ? xavBit(r2) : 0n);
    const off = (al_eq(op, sym("ldp-off")) ? al_wrap((8n * xavI4(ins))) : 0n);
    const [isStk, boff] = xavA64StkBaseOff(b, st);
    if (al_truthy(isStk)) {
      const lo = al_wrap((boff + off));
      const es = al_at(st, 23n);
      const s1 = ((lo < al_at(st, 0n)) ? true : xavA64WordBitOverlapP(es, lo, al_wrap((lo + 8n)), 2n));
      const s2 = (
        (al_wrap((lo + 8n)) < al_at(st, 0n))
          ? true
          : xavA64WordBitOverlapP(es, al_wrap((lo + 8n)), al_wrap((lo + 16n)), 2n)
      );
      const h1 = xavA64WordBitOverlapP(es, lo, al_wrap((lo + 8n)), 16n);
      const h2 = xavA64WordBitOverlapP(es, al_wrap((lo + 8n)), al_wrap((lo + 16n)), 16n);
      return ((sa0 | ((al_truthy(s1) ? m1 : 0n) | (al_truthy(s2) ? m2 : 0n))) | al_wrap(((nhiB | ((al_truthy(h1) ? m1 : 0n) | (al_truthy(h2) ? m2 : 0n))) << 30n)));
    } else {
      const [isTc, toff] = xavA64TcBaseOff(b, al_at(st, 14n));
      if (al_truthy(isTc)) {
        const lo = al_wrap((toff + off));
        const tcf = al_at(st, 24n);
        const sent = al_bool(tcf.has(-16n));
        const s1 = al_or(
          xavA64WordBitOverlapP(tcf, lo, al_wrap((lo + 8n)), 2n),
          () => (al_truthy(sent) ? xavA64TcWrOverlapP(lo, al_wrap((lo + 8n))) : null)
        );
        const s2 = al_or(
          xavA64WordBitOverlapP(tcf, al_wrap((lo + 8n)), al_wrap((lo + 16n)), 2n),
          () => (al_truthy(sent) ? xavA64TcWrOverlapP(al_wrap((lo + 8n)), al_wrap((lo + 16n))) : null)
        );
        return ((sa0 | ((al_truthy(s1) ? m1 : 0n) | (al_truthy(s2) ? m2 : 0n))) | al_wrap((nhiB << 30n)));
      } else {
        return (sa0 | al_wrap((nhiB << 30n)));
      }
    }
  }
}

/**
 * Evaluate a precomputed 6-element summary `sv` at a call site with caller's 10-bit `sa` input mask `in10` in O(1),
 * returning packed 41-bit `(g-ret-8 | (f-ret-32 << 8) | (tc-out << 40))`.
 */
// local
/** @param {readonly unknown[]} sv @param {bigint} in10 @returns {bigint} */
function xavA64SaEvalSum(sv, in10) {
  const gen = al_at(sv, 0n);
  if ((in10 === 0n)) {
    return gen;
  } else {
    const g0 = al_at(sv, 1n);
    const g1 = al_at(sv, 2n);
    const f0 = al_at(sv, 3n);
    const f1 = al_at(sv, 4n);
    const meta = al_at(sv, 5n);
    const gr = (((((g0 & 1023n) & in10) === 0n) ? 0n : 1n) | ((((((g0 >> 10n) & 1023n) & in10) === 0n) ? 0n : 2n) | ((((((g0 >> 20n) & 1023n) & in10) === 0n) ? 0n : 4n) | ((((((g0 >> 30n) & 1023n) & in10) === 0n) ? 0n : 8n) | (((((g1 & 1023n) & in10) === 0n) ? 0n : 16n) | ((((((g1 >> 10n) & 1023n) & in10) === 0n) ? 0n : 32n) | ((((((g1 >> 20n) & 1023n) & in10) === 0n) ? 0n : 64n) | (((((g1 >> 30n) & 1023n) & in10) === 0n) ? 0n : 128n))))))));
    const fr0 = (((((f0 & 1023n) & in10) === 0n) ? 0n : 1n) | ((((((f0 >> 10n) & 1023n) & in10) === 0n) ? 0n : 2n) | ((((((f0 >> 20n) & 1023n) & in10) === 0n) ? 0n : 4n) | ((((((f0 >> 30n) & 1023n) & in10) === 0n) ? 0n : 8n) | (((((f1 & 1023n) & in10) === 0n) ? 0n : 16n) | ((((((f1 >> 10n) & 1023n) & in10) === 0n) ? 0n : 32n) | ((((((f1 >> 20n) & 1023n) & in10) === 0n) ? 0n : 64n) | (((((f1 >> 30n) & 1023n) & in10) === 0n) ? 0n : 128n))))))));
    const fhi = (((((meta >> 20n) & 1023n) & in10) === 0n) ? 0n : al_wrap((((meta >> 30n) & 65535n) << 16n)));
    const tco = (((((meta >> 10n) & 1023n) & in10) === 0n) ? 0n : 1099511627776n);
    return (gen | (gr | (al_wrap(((fr0 | fhi) << 8n)) | tco)));
  }
}

