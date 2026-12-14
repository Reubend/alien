// [Alien pure view (js) | 173 fns, 0 structs | 0 effectful]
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

/** Symbol or string name of evidence head `x` ("" for anything else). */
// local
/** @param {unknown} x @returns {string} */
function xavA64CspHead(x) {
  if (pairp(x)) {
    const h = head(x);
    if ((symbolp(h) || stringp(h))) {
      return al_str(h);
    } else {
      return "";
    }
  } else {
    return "";
  }
}

/** Name of an atom (symbol or string), else "". */
// local
/** @param {unknown} x @returns {string} */
function xavA64CspAtom(x) {
  if ((symbolp(x) || stringp(x))) {
    return al_str(x);
  } else {
    return "";
  }
}

/** The unique `(csp-v1 ...)` section of evidence sections `secs`, or a diagnostic string (unknown or duplicate section). */
// local
/** @param {unknown} secs @param {unknown} found @returns {unknown} */
function xavA64CspFindSec(secs, found) {
  if ((secs === null)) {
    if ((found === null)) {
      return "evidence lacks its (csp-v1 ...) section";
    } else {
      return found;
    }
  } else if ((!pairp(secs))) {
    return "malformed evidence section list";
  } else if (al_equal(xavA64CspHead(head(secs)), "csp-v1")) {
    if ((found === null)) {
      return xavA64CspFindSec(tail(secs), head(secs));
    } else {
      return "duplicate (csp-v1 ...) evidence section";
    }
  } else if (al_truthy((() => {
    const h = xavA64CspHead(head(secs));
    return (al_equal(h, "tier2-v1") || (al_equal(h, "air-fn") || al_equal(h, "rodata")));
  })())) {
    return xavA64CspFindSec(tail(secs), found);
  } else {
    return ("unknown evidence section: " + xavA64CspHead(head(secs)));
  }
}

/**
 * Canonical path name of an imap / def / origin path form: "main", "fast", "slow", "rt-cold", "dup" (`(dup K)`, the
 * K-th duplicate of an instruction's hot code a pass copied, K >= 1) or "pro" (`(pro)`, a shrink-wrapped frame push
 * between a prefix and the body), else "".
 */
// local
/** @param {unknown} p @returns {string} */
function xavA64CspPath(p) {
  const s = (pairp(p) ? xavA64CspHead(p) : xavA64CspAtom(p));
  if ((pairp(p) && al_equal(s, "rt-cold") && (xavListLen(p) === 2n) && al_truthy(fixnump(nth(1n, p))))) {
    return "rt-cold";
  } else if ((pairp(p) &&
    al_equal(s, "dup") &&
    (xavListLen(p) === 2n) &&
    al_truthy(fixnump(nth(1n, p))) &&
    (nth(1n, p) >= 1n))) {
    return "dup";
  } else if ((pairp(p) && al_equal(s, "pro") && (tail(p) === null))) {
    return "pro";
  } else if (pairp(p)) {
    return "";
  } else if ((al_equal(s, "main") || al_equal(s, "fast") || al_equal(s, "slow"))) {
    return s;
  } else {
    return "";
  }
}

/** Diagnostic for a malformed `(BLK IDX PATH START END)` imap entry list, or nil. */
// local
/** @param {unknown} es @returns {(string | null)} */
function xavA64CspImapShapeErr(es) {
  if ((es === null)) {
    return null;
  } else if ((!pairp(es))) {
    return "malformed (imap ...) section";
  } else if (al_truthy((() => {
    const e = head(es);
    return al_bool((!(pairp(e) &&
      (xavListLen(e) === 5n) &&
      al_truthy(fixnump(nth(0n, e))) &&
      al_truthy(fixnump(nth(1n, e))) &&
      (!(al_equal(xavA64CspPath(nth(2n, e)), ""))) &&
      al_truthy(fixnump(nth(3n, e))) &&
      al_truthy(fixnump(nth(4n, e))))));
  })())) {
    return ("malformed imap range: " + al_str(head(es)));
  } else {
    return xavA64CspImapShapeErr(tail(es));
  }
}

/** True when `as` is a non-empty list of `(PATH MACH-IDX RES-POS)` anchors. */
// local
/** @param {unknown} as @returns {boolean} */
function xavA64CspAnchorsP(as) {
  return (
    pairp(as)
      ? xavListFold(
        ((ok, a) => {
          return (
            al_truthy(ok)
              ? (
                pairp(a)
                  ? (
                    al_truthy((
                      ((xavListLen(a) === 3n) && (!(al_equal(xavA64CspPath(nth(0n, a)), ""))))
                        ? true
                        : (
                          (xavListLen(a) === 4n)
                            ? (al_truthy(xavA64CspDupAnchorP(a)) ? stringp(nth(3n, a)) : null)
                            : null
                        )
                    ))
                      ? (al_truthy(fixnump(nth(1n, a))) ? fixnump(nth(2n, a)) : null)
                      : null
                  )
                  : null
              )
              : null
          );
        }),
        true,
        as
      )
      : null
  );
}

/**
 * True for a duplicate-range anchor `(dup J POS LOC)` (the value computed again by a copy of its position's code, in
 * register LOC of its own).
 */
// local
/** @param {unknown} a @returns {boolean} */
function xavA64CspDupAnchorP(a) {
  return (pairp(a) && (al_bool((xavListLen(a) === 4n)) && al_equal(xavA64CspAtom(nth(0n, a)), "dup")));
}

/** Location of anchor `a` of a def record of location `loc`: its own for a duplicate-range anchor. */
// local
/** @param {readonly unknown[]} a @param {string} loc @returns {string} */
function xavA64CspAnchorLoc(a, loc) {
  if (al_truthy(xavA64CspDupAnchorP(a))) {
    return nth(3n, a);
  } else {
    return loc;
  }
}

/** Diagnostic for a malformed `(VID ((PATH J RES) | (dup J RES LOC) ...) LOC)` def list, or nil. */
// local
/** @param {unknown} ds @returns {(string | null)} */
function xavA64CspDefShapeErr(ds) {
  if ((ds === null)) {
    return null;
  } else if ((!pairp(ds))) {
    return "malformed (def ...) section";
  } else if (al_truthy((() => {
    const d = head(ds);
    return al_bool((!(pairp(d) &&
      (xavListLen(d) === 3n) &&
      stringp(nth(0n, d)) &&
      al_truthy(xavA64CspAnchorsP(nth(1n, d))) &&
      stringp(nth(2n, d)))));
  })())) {
    return ("malformed def record: " + al_str(head(ds)));
  } else {
    return xavA64CspDefShapeErr(tail(ds));
  }
}

/** Diagnostic for a malformed `(IDX ORIGIN SP)` call record list, or nil. */
// local
/** @param {unknown} recs @returns {(string | null)} */
function xavA64CspCallsShapeErr(recs) {
  if ((recs === null)) {
    return null;
  } else if ((!pairp(recs))) {
    return "malformed (calls ...) section";
  } else if (al_truthy((() => {
    const r = head(recs);
    return al_bool((!(pairp(r) &&
      (xavListLen(r) === 3n) &&
      al_truthy(fixnump(nth(0n, r))) &&
      pairp(nth(1n, r)) &&
      al_truthy(fixnump(nth(2n, r))))));
  })())) {
    return ("malformed call record: " + al_str(head(recs)));
  } else {
    return xavA64CspCallsShapeErr(tail(recs));
  }
}

/**
 * Diagnostic for a malformed `(site IDX (plan (REG CLASS OFF) ...))` record list, or nil (an empty plan is legal: a
 * converted call with nothing live in caller-saved registers).
 */
// local
/** @param {unknown} sites @returns {(string | null)} */
function xavA64CspSitesShapeErr(sites) {
  if ((sites === null)) {
    return null;
  } else if ((!pairp(sites))) {
    return "malformed site list";
  } else if (al_truthy((() => {
    const s = head(sites);
    return al_bool((!(al_equal(xavA64CspHead(s), "site") &&
      (xavListLen(s) === 3n) &&
      al_truthy(fixnump(nth(1n, s))) &&
      al_equal(xavA64CspHead(nth(2n, s)), "plan") &&
      al_truthy(xavA64CspPlanShapeP(tail(nth(2n, s)))))));
  })())) {
    return ("malformed site record: " + al_str(head(sites)));
  } else {
    return xavA64CspSitesShapeErr(tail(sites));
  }
}

/** True when every plan entry is `("xN"|"dN" val|raw|fp OFF)`. */
// local
/** @param {unknown} ents @returns {boolean} */
function xavA64CspPlanShapeP(ents) {
  if ((ents === null)) {
    return true;
  } else if ((!pairp(ents))) {
    return null;
  } else if (al_truthy((() => {
    const e = head(ents);
    return (
      pairp(e)
        ? (
          (xavListLen(e) === 3n)
            ? (
              stringp(nth(0n, e))
                ? (
                  al_truthy(fixnump(nth(2n, e)))
                    ? (() => {
                      const c = xavA64CspAtom(nth(1n, e));
                      return (al_equal(c, "val") || (al_equal(c, "raw") || al_equal(c, "fp")));
                    })()
                    : null
                )
                : null
            )
            : null
        )
        : null
    );
  })())) {
    return xavA64CspPlanShapeP(tail(ents));
  } else {
    return null;
  }
}

/** `xs` without its first `k` elements. */
// local
/** @param {unknown} xs @param {bigint} k @returns {unknown} */
function xavA64CspDrop(xs, k) {
  if (((k <= 0n) || (!pairp(xs)))) {
    return xs;
  } else {
    return xavA64CspDrop(tail(xs), al_wrap((k - 1n)));
  }
}

/** True for an instruction that ends a straight-line run: a label, branch, call, return or trap. */
// local
/** @param {readonly unknown[]} ins @returns {boolean} */
function xavA64CspCutP(ins) {
  switch (head(ins)) {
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
    case sym("ret"):
    case sym("br"):
    case sym("bl"):
    case sym("blr"):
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

/** True for a branch or return that ends a machine basic block (calls do not). */
// local
/** @param {readonly unknown[]} ins @returns {boolean} */
function xavA64CspBrP(ins) {
  switch (head(ins)) {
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
}

/** True for an unconditional transfer (no fallthrough successor). */
// local
/** @param {readonly unknown[]} ins @returns {boolean} */
function xavA64CspUncondP(ins) {
  switch (head(ins)) {
    case sym("b"):
    case sym("b-far"):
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
}

/** Branch target label of `ins` (the last label-like operand of a branch), or nil. */
// local
/** @param {readonly unknown[]} ins @returns {unknown} */
function xavA64CspBrTgt(ins) {
  switch (head(ins)) {
    case sym("b"):
    case sym("b-far"):
    {
      return xavI1(ins);
    }
    case sym("bcond"):
    case sym("bcond-far"):
    case sym("cbz"):
    case sym("cbz-far"):
    case sym("cbnz"):
    case sym("cbnz-far"):
    {
      return xavI2(ins);
    }
    case sym("tbz"):
    case sym("tbz-far"):
    case sym("tbnz"):
    case sym("tbnz-far"):
    {
      return xavI3(ins);
    }
    default:
    {
      return null;
    }
  }
}

/**
 * Verifier noreturn routine set (`bl` of one is followed by `brk #0`): every `rt_err_*` except returning `rt_err_i64_msg`,
 * plus the bounds, divide, stack, fuel, capability and out-of-memory traps.
 */
/** @param {unknown} lbl @returns {boolean} */
function xavA64CspNoreturnP(lbl) {
  return (
    stringp(lbl)
      ? (
        (!(al_equal(lbl, "rt_err_i64_msg")))
          ? al_or(
            xavStrStartsWithP(lbl, "rt_err_"),
            () => (
              al_equal(lbl, "rt_prim_oob") ||
              (
                al_equal(lbl, "rt_prim_oob_val") ||
                (
                  al_equal(lbl, "rt_div_zero") ||
                  (
                    al_equal(lbl, "rt_sb_stack_err") ||
                    (
                      al_equal(lbl, "rt_sandbox_fuel_err") ||
                      (
                        al_equal(lbl, "rt_sb_cap_err") ||
                        (al_equal(lbl, "rt_gc_oom") || al_equal(lbl, "rt_fatal_str"))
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

/** GPR read mask of `ins`: value sources plus the base (and index) register of every memory access. */
// local
/** @param {readonly unknown[]} ins @returns {bigint} */
function xavA64CspGprReads(ins) {
  const base = (() => {
    switch (head(ins)) {
      case sym("ldur-x"):
      case sym("ldr-x"):
      case sym("ldur-w"):
      case sym("ldr-w"):
      case sym("ldur-h"):
      case sym("ldr-h"):
      case sym("ldur-b"):
      case sym("ldr-b"):
      case sym("ldursw-x"):
      case sym("ldrsw-x"):
      case sym("ldursh-x"):
      case sym("ldrsh-x"):
      case sym("ldursb-x"):
      case sym("ldrsb-x"):
      case sym("ldur-d"):
      case sym("ldr-d"):
      case sym("ldur-s"):
      case sym("ldr-s"):
      case sym("ldur-q"):
      case sym("ldr-q"):
      case sym("stur-x"):
      case sym("str-x"):
      case sym("stur-w"):
      case sym("str-w"):
      case sym("stur-h"):
      case sym("str-h"):
      case sym("stur-b"):
      case sym("str-b"):
      case sym("stur-d"):
      case sym("str-d"):
      case sym("stur-s"):
      case sym("str-s"):
      case sym("stur-q"):
      case sym("str-q"):
      case sym("ldr-rx"):
      case sym("ldr-rd"):
      case sym("str-rx"):
      case sym("str-rd"):
      case sym("ldar-x"):
      case sym("ldar-w"):
      case sym("ldaxr-x"):
      case sym("ldaxr-w"):
      {
        return xavI2(ins);
      }
      case sym("ldp-off"):
      case sym("ldp-d-off"):
      case sym("ldp-q-off"):
      case sym("stp-off"):
      case sym("stp-d-off"):
      case sym("stp-q-off"):
      case sym("ldp-post"):
      case sym("stp-pre"):
      {
        return xavI3(ins);
      }
      default:
      {
        return -1n;
      }
    }
  })();
  const dyn = xavA64DynIndex(ins);
  return ((xavA64GprValReadMask(ins) | ((al_truthy(fixnump(base)) && (base >= 0n) && (base < 31n)) ? xavBit(base) : 0n)) | (
    (al_truthy(fixnump(dyn)) && (dyn >= 0n) && (dyn < 31n) && (!(al_equal(dyn, base))))
      ? xavBit(dyn)
      : 0n
  ));
}

/** FP/SIMD read mask of `ins`: compute sources plus the stored registers of FP and Q stores. */
// local
/** @param {readonly unknown[]} ins @returns {bigint} */
function xavA64CspFpReads(ins) {
  switch (head(ins)) {
    case sym("stur-d"):
    case sym("str-d"):
    case sym("stur-s"):
    case sym("str-s"):
    case sym("stur-q"):
    case sym("str-q"):
    case sym("str-rd"):
    {
      return xavA64Vbit(xavI1(ins));
    }
    case sym("stp-d-off"):
    case sym("stp-q-off"):
    {
      return (xavA64Vbit(xavI1(ins)) | xavA64Vbit(xavI2(ins)));
    }
    default:
    {
      return xavA64FpSrcMask(ins);
    }
  }
}

/** `(base . (lo . hi))` of a store to `[base + off]` (single, pair, partial or FP), or nil. */
// local
/** @param {readonly unknown[]} ins @returns {unknown} */
function xavA64CspStoreSpan(ins) {
  const [isSt, base, lo, hi] = xavA64StoreSpan(ins);
  if ((al_truthy(isSt) && (!(al_eq(head(ins), sym("stp-pre")))))) {
    return cons(base, cons(lo, hi));
  } else {
    return null;
  }
}

/** `(base . (lo . width))` of an immediate-offset load (single or pair), or nil. */
// local
/** @param {readonly unknown[]} ins @returns {unknown} */
function xavA64CspLoadSpan(ins) {
  const op = head(ins);
  const w = xavA64LoadWidth(op);
  const pairP = member(op, [sym("ldp-off"), sym("ldp-d-off"), sym("ldp-q-off")]);
  if (((w === 0n) || al_eq(op, sym("ldp-post")) || (xavA64DynIndex(ins) >= 0n))) {
    return null;
  } else {
    return cons((al_truthy(pairP) ? xavI3(ins) : xavI2(ins)), cons(xavA64LoadOff(ins), w));
  }
}

/** True when op stores a full 8-byte X register word (single or pair). */
// local
/** @returns {boolean} */
function xavA64CspXstoreP(op) {
  switch (op) {
    case sym("stur-x"):
    case sym("str-x"):
    case sym("stp-off"):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** Constant held by GPR `r` at index `k` from a `movz`/`movk` chain in v[i, k), or -1 when unknown (xzr counts as 0). */
// local
/** @param {readonly unknown[]} v @param {bigint} i @param {bigint} k @param {bigint} r @param {bigint} acc @returns {bigint} */
function xavA64CspConst(v, i, k, r, acc) {
  if ((r === 31n)) {
    return 0n;
  } else if ((i >= k)) {
    return acc;
  } else {
    const ins = al_at(v, i);
    return xavA64CspConst(v, al_wrap((i + 1n)), k, r, ((al_eq(head(ins), sym("movz")) && al_equal(xavI1(ins), r)) ? al_wrap((xavI2(ins) << (al_wrap((16n * xavI3(ins))) & 63n))) : ((al_eq(head(ins), sym("movk")) && al_equal(xavI1(ins), r) && (acc >= 0n)) ? (al_wrap((acc - (acc & al_wrap((65535n << (al_wrap((16n * xavI3(ins))) & 63n)))))) | al_wrap((xavI2(ins) << (al_wrap((16n * xavI3(ins))) & 63n)))) : ((!((xavA64GprWriteMask(ins) & xavBit(r)) === 0n)) ? -1n : acc))));
  }
}

/** First index of the frame push `(stp-pre 29 30 31 -2)` in v[i, n), or -1. */
// local
/** @param {readonly unknown[]} v @param {bigint} i @param {bigint} n @returns {bigint} */
function xavA64CspPush(v, i, n) {
  if ((i >= n)) {
    return -1n;
  } else if (al_equal(al_at(v, i), [sym("stp-pre"), 29n, 30n, 31n, -2n])) {
    return i;
  } else {
    return xavA64CspPush(v, al_wrap((i + 1n)), n);
  }
}

/** Association lookup of `k` in alist `xs`, or nil. */
// local
/** @param {unknown} k @param {unknown} xs @returns {unknown} */
function xavA64CspAlist(k, xs) {
  if ((xs === null)) {
    return null;
  } else if (al_equal(head(head(xs)), k)) {
    return head(xs);
  } else {
    return xavA64CspAlist(k, tail(xs));
  }
}

/** `xb` without register `r` when the write mask `wm` (-1: unconditionally) covers it. */
// local
/** @param {bigint} r @param {unknown} xb @param {bigint} wm @returns {unknown} */
function xavA64CspXbDrop(r, xb, wm) {
  if (((wm & xavBit(r)) === 0n)) {
    return xb;
  } else {
    return xavListFold(
      ((acc, e) => {
        if (al_equal(head(e), r)) {
          return acc;
        } else {
          return append(acc, [e]);
        }
      }),
      null,
      xb
    );
  }
}

/**
 * Straight-line x29-relative address registers `xb` (`(reg . off)`, `off` nil when x29-derived with an unknown
 * offset) after `ins`, over every GPR: moves, `add`/`sub` immediates (`i12` forms shifted by 12) and register adds of
 * a known `movz` constant (`kb`: constant registers) keep exact offsets; any other write of an x29-derived source makes
 * the destination unknown; other writes drop the register.
 */
// local
/** @param {readonly unknown[]} ins @param {unknown} xb @param {unknown} kb @returns {unknown} */
function xavA64CspXbStep(ins, xb, kb) {
  const op = head(ins);
  const wm = xavA64GprWriteMask(ins);
  const d = xavI1(ins);
  const src = xavA64GprValReadMask(ins);
  const b2 = xavA64CspFb(xavI2(ins), xb);
  const b3 = xavA64CspFb(xavI3(ins), xb);
  const subP = member(op, [sym("sub-i"), sym("sub-i12"), sym("sub-r")]);
  const off = (() => {
    switch (op) {
      case sym("mov-rr"):
      {
        return b2;
      }
      case sym("add-i"):
      case sym("sub-i"):
      case sym("add-i12"):
      case sym("sub-i12"):
      {
        if (al_truthy(fixnump(b2))) {
          const k = (
            al_truthy(member(op, [sym("add-i12"), sym("sub-i12")]))
              ? al_wrap((xavI3(ins) * 4096n))
              : xavI3(ins)
          );
          if (al_truthy(subP)) {
            return al_wrap((b2 - k));
          } else {
            return al_wrap((b2 + k));
          }
        } else {
          return b2;
        }
      }
      case sym("add-r"):
      case sym("sub-r"):
      {
        const c3 = xavA64CspAlist(xavI3(ins), kb);
        if ((al_truthy(fixnump(b2)) && pairp(c3))) {
          if (al_truthy(subP)) {
            return al_wrap((b2 - tail(c3)));
          } else {
            return al_wrap((b2 + tail(c3)));
          }
        } else if (((!(b2 === null)) || (!(b3 === null)))) {
          return sym("unk");
        } else {
          return null;
        }
      }
      default:
      {
        if (al_truthy(xavA64CspAnyFbP(src, xb))) {
          return sym("unk");
        } else {
          return null;
        }
      }
    }
  })();
  if ((al_eq(op, sym("bl")) || al_eq(op, sym("blr")))) {
    return xavA64CspXbDropMask(xb, wm);
  } else if (((wm === 0n) || (!al_truthy(fixnump(d))) || (d >= 31n))) {
    return xb;
  } else if ((off === null)) {
    return xavA64CspXbDrop(d, xb, -1n);
  } else {
    return cons(cons(d, (al_eq(off, sym("unk")) ? null : off)), xavA64CspXbDrop(d, xb, -1n));
  }
}

/**
 * x29 offset of address register `r` under `xb`: 0 for x29 itself, the recorded offset, `unk` for an x29-derived
 * register of unknown offset, else nil.
 */
// local
/** @param {unknown} r @param {unknown} xb @returns {unknown} */
function xavA64CspFb(r, xb) {
  if (al_equal(r, 29n)) {
    return 0n;
  } else if ((!al_truthy(fixnump(r)))) {
    return null;
  } else if (pairp(xavA64CspAlist(r, xb))) {
    const o = tail(xavA64CspAlist(r, xb));
    if ((o === null)) {
      return sym("unk");
    } else {
      return o;
    }
  } else {
    return null;
  }
}

/** True when a register of read mask `m` is x29 or x29-derived under `xb`. */
// local
/** @param {bigint} m @param {unknown} xb @returns {boolean} */
function xavA64CspAnyFbP(m, xb) {
  return (
    (!((m & xavBit(29n)) === 0n))
      ? true
      : xavListFold(
        ((acc, e) => {
          return (al_truthy(acc) ? acc : al_bool((!((m & xavBit(head(e))) === 0n))));
        }),
        null,
        xb
      )
  );
}

/** `xb` without the registers of write mask `wm`. */
// local
/** @param {unknown} xb @param {bigint} wm @returns {unknown} */
function xavA64CspXbDropMask(xb, wm) {
  return xavListFold(
    ((acc, e) => {
      if (((wm & xavBit(head(e))) === 0n)) {
        return append(acc, [e]);
      } else {
        return acc;
      }
    }),
    null,
    xb
  );
}

/** Constant registers `kb` (`(reg . value)`) after `ins`: `movz` defines, `movk` updates, any other write drops. */
// local
/** @param {readonly unknown[]} ins @param {unknown} kb @returns {unknown} */
function xavA64CspKbStep(ins, kb) {
  const op = head(ins);
  const d = xavI1(ins);
  const wm = xavA64GprWriteMask(ins);
  const old = (al_truthy(fixnump(d)) ? xavA64CspAlist(d, kb) : null);
  const kb1 = xavA64CspXbDropMask(kb, wm);
  if (al_eq(op, sym("movz"))) {
    return cons(cons(d, al_wrap((xavI2(ins) << (al_wrap((16n * xavI3(ins))) & 63n)))), kb1);
  } else if ((al_eq(op, sym("movk")) && pairp(old))) {
    const acc = tail(old);
    return cons(
      cons(
        d,
        (al_wrap((acc - (acc & al_wrap((65535n << (al_wrap((16n * xavI3(ins))) & 63n)))))) | al_wrap((xavI2(ins) << (al_wrap((16n * xavI3(ins))) & 63n))))
      ),
      kb1
    );
  } else {
    return kb1;
  }
}

/**
 * `(lo . hi)` x29-relative byte span of store `ins` under the address registers `xb`, `unk` for a store through an
 * x29-derived register of unknown offset, or nil for a non-frame store.
 */
// local
/** @param {readonly unknown[]} ins @param {unknown} xb @returns {unknown} */
function xavA64CspFspan(ins, xb) {
  const sp = xavA64CspStoreSpan(ins);
  const adj = (pairp(sp) ? xavA64CspFb(head(sp), xb) : null);
  if ((adj === null)) {
    return null;
  } else if (al_eq(adj, sym("unk"))) {
    return sym("unk");
  } else {
    return cons(al_wrap((adj + head(tail(sp)))), al_wrap((adj + tail(tail(sp)))));
  }
}

/** True when vector register `r` holds a nil vector at `j`: its last write in v(p, j] is `v-dup-gpr` of a GPR holding 7. */
// local
/** @param {readonly unknown[]} v @param {bigint} p @param {bigint} j @param {unknown} r @returns {boolean} */
function xavA64CspVnilP(v, p, j, r) {
  if ((j <= p)) {
    return null;
  } else if ((!((xavA64FpDestMask(al_at(v, j)) & xavA64Vbit(r)) === 0n))) {
    const ins = al_at(v, j);
    return (
      al_eq(head(ins), sym("v-dup-gpr")) &&
      al_bool((xavA64CspConst(v, al_wrap((p + 1n)), j, xavI3(ins), -1n) === 7n))
    );
  } else {
    return xavA64CspVnilP(v, p, al_wrap((j - 1n)), r);
  }
}

/**
 * True when GPR `r` may source the prologue word at x29 offset `woff` (nil when unknown) at index `i` (push at `p`):
 * `xzr`, a callee-saved GPR `x19..x25`, or `x16`/`x17` holding nil (7), or any known constant for the header word.
 * The GC footprint words are restricted further by xav-a64-csp-pro-store-err.
 */
// local
/** @param {readonly unknown[]} v @param {bigint} p @param {bigint} i @param {unknown} r @param {unknown} woff @returns {boolean} */
function xavA64CspProSrcOk(v, p, i, r, woff) {
  if ((!al_truthy(fixnump(r)))) {
    return null;
  } else if (((r === 31n) || ((r >= 19n) && (r <= 25n)))) {
    return true;
  } else if (((r === 16n) || (r === 17n))) {
    const c = xavA64CspConst(v, al_wrap((p + 1n)), i, r, -1n);
    if (al_equal(woff, -8n)) {
      return al_bool((c >= 0n));
    } else {
      return al_bool((c === 7n));
    }
  } else {
    return null;
  }
}

/**
 * True for the instruction at `i` of the frame-setup sequence after the push at `p` (`xb`: x29-derived address
 * registers): frame pointer and stack adjustments, `x16`/`x17` constants and frame addresses, the nil vector, stores of
 * prologue sources (xav-a64-csp-pro-src-ok, `d8..d15`, nil vectors) and the uncounted `stp Rt, xzr, [x29, #-16]` raw
 * save with its zero count. The first other instruction ends it.
 */
/** @param {readonly unknown[]} v @param {bigint} p @param {bigint} i @param {unknown} xb @returns {boolean} */
function xavA64CspProP(v, p, i, xb) {
  const ins = al_at(v, i);
  const op = head(ins);
  const fs = xavA64CspFspan(ins, xb);
  const w0 = (pairp(fs) ? head(fs) : null);
  const w1 = (pairp(fs) ? al_wrap((head(fs) + 8n)) : null);
  switch (op) {
    case sym("mov-rr"):
    {
      return al_equal(ins, [sym("mov-rr"), 29n, 31n]);
    }
    case sym("sub-i"):
    case sym("sub-i12"):
    {
      return (
        (al_equal(xavI1(ins), 31n) && al_equal(xavI2(ins), 31n)) ||
        ((al_equal(xavI1(ins), 16n) || al_equal(xavI1(ins), 17n)) && al_equal(xavI2(ins), 29n))
      );
    }
    case sym("add-i"):
    {
      return ((al_equal(xavI1(ins), 16n) || al_equal(xavI1(ins), 17n)) && al_equal(xavI2(ins), 29n));
    }
    case sym("sub-ext"):
    {
      return (al_equal(xavI1(ins), 31n) && al_equal(xavI2(ins), 31n));
    }
    case sym("movz"):
    case sym("movk"):
    {
      return (al_equal(xavI1(ins), 16n) || al_equal(xavI1(ins), 17n));
    }
    case sym("v-dup-gpr"):
    {
      return (al_equal(xavI3(ins), 16n) || al_equal(xavI3(ins), 17n));
    }
    case sym("stur-x"):
    case sym("str-x"):
    {
      return (pairp(fs) ? xavA64CspProSrcOk(v, p, i, xavI1(ins), w0) : null);
    }
    case sym("stp-off"):
    {
      return (
        pairp(fs)
          ? (
            (al_equal(xavI2(ins), 31n) && al_equal(xavI3(ins), 29n) && al_equal(xavI4(ins), -2n))
              ? true
              : (
                al_truthy(xavA64CspProSrcOk(v, p, i, xavI1(ins), w0))
                  ? xavA64CspProSrcOk(v, p, i, xavI2(ins), w1)
                  : null
              )
          )
          : null
      );
    }
    case sym("stur-d"):
    case sym("str-d"):
    {
      return (
        pairp(fs)
          ? (
            al_truthy(fixnump(xavI1(ins)))
              ? (al_bool((xavI1(ins) >= 8n)) && al_bool((xavI1(ins) <= 15n)))
              : null
          )
          : null
      );
    }
    case sym("stp-d-off"):
    {
      return (
        pairp(fs)
          ? (
            al_truthy(fixnump(xavI1(ins)))
              ? (
                (xavI1(ins) >= 8n)
                  ? (
                    (xavI1(ins) <= 15n)
                      ? (
                        al_truthy(fixnump(xavI2(ins)))
                          ? (al_bool((xavI2(ins) >= 8n)) && al_bool((xavI2(ins) <= 15n)))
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
    case sym("stur-q"):
    case sym("str-q"):
    {
      return (pairp(fs) ? xavA64CspVnilP(v, p, al_wrap((i - 1n)), xavI1(ins)) : null);
    }
    case sym("stp-q-off"):
    {
      return (
        pairp(fs)
          ? (
            al_truthy(xavA64CspVnilP(v, p, al_wrap((i - 1n)), xavI1(ins)))
              ? xavA64CspVnilP(v, p, al_wrap((i - 1n)), xavI2(ins))
              : null
          )
          : null
      );
    }
    default:
    {
      return null;
    }
  }
}

/** First index at or after `i` outside the prologue region of the push at `p`, or n. */
/** @param {readonly unknown[]} v @param {bigint} p @param {bigint} i @param {bigint} n @param {unknown} xb @returns {bigint} */
function xavA64CspProEnd(v, p, i, n, xb) {
  if ((i >= n)) {
    return n;
  } else if (al_truthy(xavA64CspProP(v, p, i, xb))) {
    return xavA64CspProEnd(v, p, al_wrap((i + 1n)), n, xavA64CspXbStep(al_at(v, i), xb, null));
  } else {
    return i;
  }
}

/** Index of the count-header store (span covering `[x29 - 8, x29)`) in the region v[i, e), or -1. */
// local
/** @param {readonly unknown[]} v @param {bigint} i @param {bigint} e @param {unknown} xb @returns {bigint} */
function xavA64CspHdr(v, i, e, xb) {
  if ((i >= e)) {
    return -1n;
  } else {
    const fs = xavA64CspFspan(al_at(v, i), xb);
    if ((pairp(fs) && (head(fs) < 0n) && (tail(fs) > -8n))) {
      return i;
    } else {
      return xavA64CspHdr(v, al_wrap((i + 1n)), e, xavA64CspXbStep(al_at(v, i), xb, null));
    }
  }
}

/** Last index in the region v[i, e) of a store overlapping `[x29 - 8*(N+1), x29)`, at least `last`. */
// local
/** @param {readonly unknown[]} v @param {bigint} i @param {bigint} e @param {bigint} nn @param {bigint} last @param {unknown} xb @returns {bigint} */
function xavA64CspLastFpStore(v, i, e, nn, last, xb) {
  if ((i >= e)) {
    return last;
  } else {
    const fs = xavA64CspFspan(al_at(v, i), xb);
    return xavA64CspLastFpStore(v, al_wrap((i + 1n)), e, nn, ((pairp(fs) && (head(fs) < 0n) && (tail(fs) > al_wrap((-8n * al_wrap((nn + 1n)))))) ? i : last), xavA64CspXbStep(al_at(v, i), xb, null));
  }
}

/**
 * Slot count written by the header store `h` of the region of the push at `p`: the constant of `Rt2` of
 * `stp Rt1, Rt2, [x29, #-16]` or of `Rt` of `stur Rt, [x29, #-8]`; 0 for any other shape.
 */
// local
/** @param {readonly unknown[]} v @param {bigint} p @param {bigint} h @returns {bigint} */
function xavA64CspHdrCount(v, p, h) {
  const ins = al_at(v, h);
  if ((al_eq(head(ins), sym("stp-off")) && al_equal(xavI3(ins), 29n) && al_equal(xavI4(ins), -2n))) {
    return xavA64CspConst(v, al_wrap((p + 1n)), h, xavI2(ins), -1n);
  } else if ((al_eq(head(ins), sym("stur-x")) && al_equal(xavI2(ins), 29n) && al_equal(xavI3(ins), -8n))) {
    return xavA64CspConst(v, al_wrap((p + 1n)), h, xavI1(ins), -1n);
  } else {
    return 0n;
  }
}

/**
 * `(N . PEND)` of the first counted prologue region of v[i, n): the count its header writes and the index of its last
 * footprint store, or `(0 . -1)` when no frame-push region writes a count (frameless, uncounted, bare trap pads).
 */
// local
/** @param {readonly unknown[]} v @param {bigint} i @param {bigint} n @returns {unknown} */
function xavA64CspFrameFrom(v, i, n) {
  const p = xavA64CspPush(v, i, n);
  const e = ((p < 0n) ? -1n : xavA64CspProEnd(v, p, al_wrap((p + 1n)), n, null));
  const h = ((p < 0n) ? -1n : xavA64CspHdr(v, al_wrap((p + 1n)), e, null));
  const nn = ((h < 0n) ? 0n : xavA64CspHdrCount(v, p, h));
  if ((p < 0n)) {
    return cons(0n, -1n);
  } else if ((nn > 0n)) {
    return cons(nn, xavA64CspLastFpStore(v, al_wrap((p + 1n)), e, nn, h, null));
  } else {
    return xavA64CspFrameFrom(v, al_wrap((p + 1n)), n);
  }
}

/** `(N . PEND)` re-derived from the prologue regions of `v` (xav-a64-csp-frame-from). */
/** @param {readonly unknown[]} v @returns {unknown} */
function xavA64CspFrame(v) {
  return xavA64CspFrameFrom(v, 0n, al_len(v));
}

/**
 * Prologue-region map of `v`: a vector holding, at every index inside a frame-push region, the index of its push
 * (-1 elsewhere).
 */
// local
/** @param {readonly unknown[]} v @param {bigint} i @param {bigint} n @param {readonly unknown[]} acc @param {bigint} p @param {bigint} pe @returns {readonly unknown[]} */
function xavA64CspProMap(v, i, n, acc, p, pe) {
  if ((i >= n)) {
    return vec(...reverse(acc));
  } else {
    const pushP = al_equal(al_at(v, i), [sym("stp-pre"), 29n, 30n, 31n, -2n]);
    const p1 = (al_truthy(pushP) ? i : p);
    const pe1 = (al_truthy(pushP) ? xavA64CspProEnd(v, i, al_wrap((i + 1n)), n, null) : ((i >= pe) ? -1n : pe));
    return xavA64CspProMap(v, al_wrap((i + 1n)), n, cons((((!al_truthy(pushP)) && (pe1 >= 0n) && (i < pe1)) ? p1 : -1n), acc), p1, pe1);
  }
}

/** True when GPR `r` holds `7` at index `i` (region from `p`) or is a root register `x19..x22`. */
// local
/** @param {readonly unknown[]} v @param {bigint} p @param {bigint} i @param {unknown} r @returns {boolean} */
function xavA64CspRootOrNilP(v, p, i, r) {
  return (
    al_truthy(fixnump(r))
      ? (
        (al_bool((r >= 19n)) && al_bool((r <= 22n))) ||
        al_bool((xavA64CspConst(v, al_wrap((p + 1n)), i, r, -1n) === 7n))
      )
      : null
  );
}

/**
 * Diagnostic for a prologue-region store `ins` at `i` writing the count header (count `nn`, push at `p`), or nil:
 * `stp Rt1, Rt2, [x29, #-16]` with `Rt2` the count and `Rt1` nil or a root register, `stur Rt, [x29, #-8]` with the
 * count, or a zero count in an uncounted frame.
 */
// local
/** @param {readonly unknown[]} v @param {bigint} p @param {bigint} i @param {bigint} nn @param {readonly unknown[]} ins @returns {(string | null)} */
function xavA64CspProHdrErr(v, p, i, nn, ins) {
  const stpP = (al_eq(head(ins), sym("stp-off")) && (al_equal(xavI3(ins), 29n) && al_equal(xavI4(ins), -2n)));
  const sturP = (al_eq(head(ins), sym("stur-x")) && (al_equal(xavI2(ins), 29n) && al_equal(xavI3(ins), -8n)));
  if ((!(al_truthy(stpP) || al_truthy(sturP)))) {
    return ("@" + al_str(i) + ": count header written by a store that is no counted header shape");
  } else if ((!(xavA64CspHdrCount(v, p, i) === nn))) {
    return ("@" + al_str(i) + ": prologue count header does not store the slot count " + al_str(nn));
  } else if ((al_truthy(stpP) && (nn > 0n) && (!(al_truthy(xavA64CspRootOrNilP(v, p, i, xavI1(ins))))))) {
    return ("@" + al_str(i) + ": counted prologue stp slot 0 holds neither nil nor a root register");
  } else {
    return null;
  }
}

/** True when the word at x29 offset `w` lies in the GC slot footprint `[x29 - 8*(N+1), x29 - 8)`. */
// local
/** @param {bigint} w @param {bigint} nn @returns {boolean} */
function xavA64CspInFpP(w, nn) {
  return (
    al_bool((nn > 0n)) &&
    (al_bool((w < -8n)) && al_bool((w >= al_wrap((-8n * al_wrap((nn + 1n)))))))
  );
}

/**
 * Diagnostic for one prologue-region store at `i` (fs its x29 span, count `nn`, push at `p`), or nil: a header store
 * must have a counted header shape (xav-a64-csp-pro-hdr-err); every GC slot word is written by an aligned 8-byte X
 * store of nil or a root register `x19..x22` (never a D register, a raw callee-saved `x23..x25` or `xzr`) or by a
 * nil Q vector.
 */
// local
/** @param {readonly unknown[]} v @param {bigint} p @param {bigint} i @param {bigint} nn @param {unknown} fs @returns {(string | null)} */
function xavA64CspProStoreErr(v, p, i, nn, fs) {
  const ins = al_at(v, i);
  const op = head(ins);
  const w0 = (pairp(fs) ? head(fs) : 0n);
  if ((!(pairp(fs) && (head(fs) < 0n) && (tail(fs) > al_wrap((-8n * al_wrap((nn + 1n)))))))) {
    return null;
  } else if ((tail(fs) > -8n)) {
    return xavA64CspProHdrErr(v, p, i, nn, ins);
  } else if ((!((al_wrap((0n - w0)) & 7n) === 0n))) {
    return ("@" + al_str(i) + ": prologue stores a misaligned word into a GC slot");
  } else if (al_truthy((() => {
    switch (op) {
      case sym("stur-x"):
      case sym("str-x"):
      {
        return xavA64CspProWordOkP(v, p, i, nn, xavI1(ins), w0);
      }
      case sym("stp-off"):
      {
        return (
          al_truthy(xavA64CspProWordOkP(v, p, i, nn, xavI1(ins), w0))
            ? xavA64CspProWordOkP(v, p, i, nn, xavI2(ins), al_wrap((w0 + 8n)))
            : null
        );
      }
      case sym("stur-q"):
      case sym("str-q"):
      {
        return true;
      }
      case sym("stp-q-off"):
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
  } else {
    return ("@" + al_str(i) + ": prologue " + al_str(op) + " writes a raw, FP or non-root word into the GC slot footprint");
  }
}

/**
 * True when GPR `r` may source the prologue word at x29 offset `w`: any prologue source outside the GC footprint, nil or
 * a root register `x19..x22` inside it.
 */
// local
/** @param {readonly unknown[]} v @param {bigint} p @param {bigint} i @param {bigint} nn @param {unknown} r @param {bigint} w @returns {boolean} */
function xavA64CspProWordOkP(v, p, i, nn, r, w) {
  return ((!(al_truthy(xavA64CspInFpP(w, nn)))) ? true : xavA64CspRootOrNilP(v, p, i, r));
}

/**
 * Runtime routines the compiler lowers as non-safepoint `call.rt` (the verifier's copy of xa-be-a64-rt-nogc-p, its word
 * builtins and the portable FFI helpers).
 */
// local
/** @returns {readonly unknown[]} */
function xavA64CspRtNogcNames() {
  return [
    "rt_cmp",
    "rt_b_eq",
    "rt_b_lt",
    "rt_b_gt",
    "rt_b_le",
    "rt_b_ge",
    "rt_b_not",
    "rt_cmp_i",
    "rt_b_len",
    "rt_b_nth",
    "rt_b_fxor",
    "rt_b_null",
    "rt_b_vecp",
    "rt_b_mapp",
    "rt_b_pidp",
    "rt_b_f64p",
    "rt_b_fx_lt",
    "rt_b_fx_gt",
    "rt_b_fx_le",
    "rt_b_fx_ge",
    "rt_b_fx_eq",
    "rt_b_fxand",
    "rt_b_fxxor",
    "rt_b_fxshl",
    "rt_b_fxshr",
    "rt_b_pairp",
    "rt_b_equal",
    "rt_el_core",
    "rt_b_fx_add",
    "rt_b_fx_sub",
    "rt_b_fx_mul",
    "rt_b_fx_div",
    "rt_b_fx_mod",
    "rt_b_slicep",
    "rt_b_length",
    "rt_b_f64_lt",
    "rt_b_f64_gt",
    "rt_b_f64_eq",
    "rt_rem_slot",
    "rt_b_num_eq",
    "rt_f64_both",
    "rt_b_symbolp",
    "rt_b_stringp",
    "rt_b_numberp",
    "rt_b_futurep",
    "rt_b_u8_vecp",
    "rt_b_vec_len",
    "rt_b_map_len",
    "rt_slice_chk",
    "rt_b_map_has",
    "rt_b_map_get",
    "rt_f64_unbox",
    "rt_f64_from_i64_u",
    "rt_crc32c_hw",
    "rt_b_fx_sub_v",
    "rt_b_f64_vecp",
    "rt_b_i64_vecp",
    "rt_b_f32_vecp",
    "rt_b_i32_vecp",
    "rt_equal_bool",
    "rt_b_slice_eq",
    "rt_val_to_i64",
    "rt_ryu_ent_mv",
    "rt_ryu_format",
    "rt_err_u8_rng",
    "rt_err_i32_rng",
    "rt_b_functionp",
    "rt_b_slice_len",
    "rt_b_char_code",
    "rt_b_slice_ref",
    "rt_arena_enter",
    "rt_big_cmp_abs",
    "rt_b_u8_vec_len",
    "rt_b_u8_vec_ref",
    "rt_b_u8_vec_sum",
    "rt_str_range_eq",
    "rt_b_bytes_byte",
    "rt_b_unix_close",
    "rt_b_f64_vec_len",
    "rt_b_i64_vec_len",
    "rt_b_f32_vec_len",
    "rt_b_i32_vec_len",
    "rt_b_string_find",
    "rt_b_i32_vec_ref",
    "rt_b_u8_vec_find",
    "rt_b_map_get_raw",
    "rt_b_map_has_raw",
    "rt_arena_exit_mv",
    "rt_b_char_code_at",
    "rt_b_string_eq_at",
    "rt_b_bytes_u32_at",
    "rt_val_to_raw_i64",
    "rt_w1d_in_nursery",
    "rt_b_string_length",
    "rt_b_bytes_skip_ws",
    "rt_arena_unwind_to",
    "rt_b_recv_deadline",
    "rt_b_f64_vec_sum_u",
    "rt_b_f64_vec_dot_u",
    "rt_b_recv_stash_put",
    "rt_b_shm_ring_close",
    "rt_w1d_vec_writable",
    "rt_w1d_hash_seed",
    "rt_map_get_str_range",
    "rt_b_map_get_sym_raw",
    "rt_b_map_has_sym_raw",
    "rt_b_map_get_id_sub",
    "rt_b_map_get_str_sub",
    "rt_b_bytes_find_byte",
    "rt_b_recv_stash_take",
    "rt_b_shm_ring_attach",
    "rt_sha1_blocks_shani",
    "rt_sha256_blocks_shani",
    "rt_arena_unwind_to_depth",
    "rt_b_bytes_find_non_ascii",
    "rt_b_bytes_find_html_special",
    "rt_b_i64_popcnt",
    "rt_b_i64_ctz",
    "rt_b_i64_clz",
    "rt_b_bytes_u16_at",
    "rt_b_bytes_u56_at",
    "rt_b_bytes_u16be_at",
    "rt_b_bytes_u32be_at",
    "rt_b_u8_vec_u16_at",
    "rt_b_u8_vec_u32_at",
    "rt_b_u8_vec_u56_at",
    "rt_b_fxmulhi",
    "rt_b_i64_bit_raw",
    "rt_w1d_strbuf_writable",
    "rt_aead_hw_probe",
    "rt_w1d_val_to_low_u64",
    "rt_b_u64_add_carry",
    "rt_b_u64_sub_borrow",
    "rt_b_u64_eq",
    "rt_b_u64_lt",
    "rt_b_u64_le",
    "rt_b_u64_gt",
    "rt_b_u64_ge",
    "rt_aead_aes128_ecb_hw",
    "rt_aead_aes_ecb_hw",
    "rt_aead_aes128_cbcmac_hw",
    "rt_aead_aes128_ctr_hw",
    "rt_aead_aes128_gcm_hw",
    "rt_aead_aes256_gcm_hw",
    "rt_aead_chacha20_avx2",
    "rt_aead_chacha20_avx512",
    "rt_aead_aes256_gcm_siv_hw",
    "rt_argon2_fill_block_avx512",
    "rt_argon2_fill_block_avx2",
    "rt_media_hw_probe",
    "rt_crc32_ieee_hw",
    "rt_adler32_hw",
    "rt_r4_byte_op_hw",
    "rt_r4_swizzle4_hw",
    "rt_r4_deinterleave_hw",
    "rt_r4_interleave_hw",
    "rt_r4_macc_u8_hw",
    "rt_r4_resample_h_hw",
    "rt_r4_resample_v16_hw",
    "rt_b_crc32_ieee_str",
    "rt_b_crc32_ieee_u8_vec",
    "rt_b_adler32_update",
    "rt_b_adler32_combine",
    "rt_ext_bytes_len",
    "rt_ext_bytes_u8_at",
    "rt_ext_bytes_u16_at",
    "rt_ext_bytes_u32_at",
    "rt_ext_bytes_eq",
    "rt_ext_bytes_eq_str_at",
    "rt_ext_bytes_cmp_str_range",
    "rt_ext_bytes_crc32c",
    "rt_mut_bytes_len",
    "rt_mut_bytes_u8_at",
    "rt_mut_bytes_u16_at",
    "rt_mut_bytes_u32_at",
    "rt_mut_bytes_set_u8",
    "rt_mut_bytes_set_u16",
    "rt_mut_bytes_set_u32",
    "rt_mut_bytes_set_i64",
    "rt_mut_bytes_fill",
    "rt_mut_bytes_copy_from",
    "rt_mut_bytes_swizzle4",
    "rt_mut_bytes_color_conv",
    "rt_mut_bytes_png_unfilter",
    "rt_mut_bytes_yuv420_to_rgba",
    "rt_ffi_find_json_special",
    "rt_ffi_skip_json_ws",
    "rt_ffi_span_eq",
    "rt_ffi_memeq",
    "rt_ffi_copy_at",
    "rt_ffi_memcpy",
    "rt_ffi_memset",
    "rt_ffi_read_u8",
    "rt_ffi_write_u8",
    "rt_ffi_read_i64_fx",
    "rt_ffi_read_i32",
    "rt_ffi_read_u32",
    "rt_ffi_write_i32",
    "rt_ffi_write_i64",
    "rt_ffi_write_f64",
    "rt_ffi_write_f32",
    "rt_ffi_read_u32_be",
    "rt_ffi_write_u32_be",
    "rt_ffi_write_u64_be",
    "rt_ffi_f64_dot_ptr_u",
    "rt_ffi_scan_copy_json_str",
    "rt_ffi_parse_i64_to",
    "rt_ffi_parse_f64_to",
    "rt_ffi_read_leb128_to",
    "rt_ffi_read_zigzag_to",
    "rt_ffi_read_zigzag_array",
    "rt_ffi_write_leb128",
    "rt_ffi_write_zigzag",
    "rt_ffi_write_zigzag_from",
    "rt_ffi_write_zigzag_array",
    "rt_ffi_write_bytes",
    "rt_ffi_write_i64_dec",
    "rt_ffi_zc_aes128_gcm_seal",
    "rt_ffi_zc_aes128_gcm_open",
    "rt_ffi_zc_aes256_gcm_seal",
    "rt_ffi_zc_aes256_gcm_open",
    "rt_ffi_zc_chacha20_poly1305_seal",
    "rt_ffi_zc_chacha20_poly1305_open",
    "rt_ffi_zc_sha256",
    "rt_ffi_zc_hmac_sha256",
    "rt_ext_bytes_f32_dot_at_u",
    "rt_ext_bytes_f32_l2_at_u",
    "rt_r5_fdct8x8_hw",
    "rt_r5_idct8x8_hw",
    "rt_r5_png_unfilter_hw",
    "rt_r5_media_ext_hw",
    "rt_r5_inflate_hw",
    "rt_r5_color_hw",
    "rt_r5_jdec_hw",
    "rt_r5_jenc_hw",
    "rt_r5_vp8_lpf_hw",
    "rt_r5_vp8l_xform_hw",
    "rt_ffi_memcpy_raw"
  ];
}

/**
 * nogc runtime routines that are still no no-heap-regs callees (arena, variadic argv, GC metadata and the fixnum
 * helpers that may promote), the verifier's copy of xa-be-a64-rt-nhr-p's exclusions.
 */
// local
/** @param {string} c @returns {boolean} */
function xavA64CspRtNhrExclP(c) {
  return al_or(
    xavStrStartsWithP(c, "rt_arena_"),
    () => member(
      c,
      [
        "rt_b_vec",
        "rt_b_add",
        "rt_b_sub",
        "rt_b_mul",
        "rt_b_list",
        "rt_b_print",
        "rt_b_apply",
        "rt_b_error",
        "rt_b_append",
        "rt_b_funcall",
        "rt_b_map_new",
        "rt_b_fx_sub_v",
        "rt_b_print_err",
        "rt_b_string_append",
        "rt_b_xa_jit_sandbox",
        "rt_b_xa_jit_sandbox_stats",
        "rt_b_xa_jit_sandbox_isolated",
        "rt_rem_slot",
        "rt_b_recv_stash_put",
        "rt_ffi_memset",
        "rt_fatal_str",
        "rt_w1d_in_nursery",
        "rt_w1d_vec_writable",
        "rt_w1d_hash_seed",
        "rt_w1d_strbuf_writable",
        "rt_b_fx_add",
        "rt_b_fx_sub",
        "rt_b_fx_mul",
        "rt_b_fx_div",
        "rt_b_fx_mod"
      ]
    )
  );
}

/**
 * AIR-L `l.*` opcodes no no-heap-regs function may contain (allocation, polls, syscalls, barriers, heap and
 * thread-context registers, arenas).
 */
// local
/** @param {string} op @returns {boolean} */
function xavA64CspNhrLBadP(op) {
  return al_or(
    member(
      op,
      [
        "l.alloc",
        "l.alloc.fill",
        "l.gc.poll",
        "l.sys",
        "l.store.wb",
        "l.fp.get",
        "l.hp.get",
        "l.hp.set",
        "l.hl.get",
        "l.hl.set",
        "l.tc.load",
        "l.tc.store"
      ]
    ),
    () => xavStrStartsWithP(op, "l.arena")
  );
}

/** Callee name of a call's operands (`(sym NAME)`, a string or a symbol first operand), or "". */
// local
/** @param {unknown} args @returns {string} */
function xavA64CspCallee(args) {
  if ((!pairp(args))) {
    return "";
  } else {
    const a0 = head(args);
    if ((pairp(a0) && al_truthy(member(xavA64CspHead(a0), ["sym", "str"])) && pairp(tail(a0)))) {
      return xavA64CspAtom(nth(1n, a0));
    } else {
      return xavA64CspAtom(a0);
    }
  }
}

/**
 * No-heap-regs dependency state after one call (the verifier's copy of xa-be-a64-nhr-call-deps): `deps` (t: none yet,
 * a list: module callees) or nil when the call is not provably heap-register free.
 */
// local
/** @param {string} op @param {unknown} args @param {unknown} cls @param {unknown} deps @param {ReadonlyMap<unknown, unknown>} nogc @returns {unknown} */
function xavA64CspNhrCall(op, args, cls, deps, nogc) {
  const c = xavA64CspCallee(args);
  if ((al_equal(c, "") || al_truthy(xavAirClausesHasAttrP(cls, "safepoint")))) {
    return null;
  } else if (al_truthy(member(op, ["call", "call.u", "tailcall", "tailcall.u"]))) {
    return cons(c, (al_eq(deps, true) ? null : deps));
  } else if ((nogc.has(c) && (!al_truthy(xavA64CspRtNhrExclP(c))))) {
    return deps;
  } else {
    return null;
  }
}

/** Dependency state of one parsed instruction `pi` = `(dsts op args clauses)`. */
// local
/** @param {readonly unknown[]} pi @param {unknown} deps @param {ReadonlyMap<unknown, unknown>} nogc @returns {unknown} */
function xavA64CspNhrInst(pi, deps, nogc) {
  const op = nth(1n, pi);
  if ((deps === null)) {
    return null;
  } else if ((al_truthy(member(op, ["call", "call.u", "tailcall", "tailcall.u"])) ||
    al_equal(op, "call.rt") ||
    al_equal(op, "tailcall.rt"))) {
    return xavA64CspNhrCall(op, nth(2n, pi), nth(3n, pi), deps, nogc);
  } else if ((al_equal(op, "h.const") || al_equal(op, "h.refine") || al_truthy(xavStrStartsWithP(op, "v.")))) {
    return deps;
  } else if ((al_truthy(xavStrStartsWithP(op, "l.")) && (!al_truthy(xavA64CspNhrLBadP(op))))) {
    return deps;
  } else if (al_truthy(member(op, ["ret", "jump", "br", "switch", "unreachable"]))) {
    return deps;
  } else if ((al_equal(op, "trap") && (!(al_equal(xavA64CspCallee(nth(2n, pi)), "user"))))) {
    return deps;
  } else {
    return null;
  }
}

/** No-heap-regs dependency state of the parsed AIR function model `af` (xav-a64-csp-air-fn). */
// local
/** @param {readonly unknown[]} af @param {ReadonlyMap<unknown, unknown>} nogc @returns {unknown} */
function xavA64CspNhrFnDeps(af, nogc) {
  if (al_truthy(al_at(af, 9n))) {
    return null;
  } else {
    return xavListFold(
      ((deps, b) => {
        return xavA64CspNhrInst(al_at(b, 4n), xavListFold(
          ((d, pi) => {
            return xavA64CspNhrInst(pi, d, nogc);
          }),
          deps,
          al_at(b, 3n)
        ), nogc);
      }),
      true,
      al_at(af, 1n)
    );
  }
}

/** Greatest no-heap-regs fixpoint over `cands` (name -> deps): drop every candidate with a callee outside the set. */
// local
/** @param {ReadonlyMap<unknown, unknown>} cands @returns {ReadonlyMap<unknown, unknown>} */
function xavA64CspNhrFix(cands) {
  const next = al_map_fold(((acc, k, deps) => {
    if ((pairp(deps) &&
      (!(al_truthy(xavListFold(
        ((ok, c) => {
          return (al_truthy(ok) ? al_bool(cands.has(c)) : null);
        }),
        true,
        deps
      )))))) {
      return acc;
    } else {
      return mapPut(acc, k, deps);
    }
  }), new Map(), cands);
  if ((al_len(next) === al_len(cands))) {
    return cands;
  } else {
    return xavA64CspNhrFix(next);
  }
}

/**
 * Prepared module of a dump for the csp shard: `(vec 'csp-prep lmod fns nhr legacy-p labels nogc)` with `fns` the parsed
 * AIR function models by name, `nhr` the no-heap-regs function set, `labels` AIR name -> entry label from the entries'
 * `(imap (fn NAME))` claims. A nil `lmod` prepares an AIR-free dump.
 */
/** @param {readonly unknown[]} rtTbls @returns {readonly unknown[]} */
function xavA64CspPrep(lmod, mirFns, rtTbls) {
  const nogc = xavListFold(
    ((m, s) => {
      return mapPut(m, s, true);
    }),
    new Map(),
    xavA64CspRtNogcNames()
  );
  const items = ((pairp(lmod) && pairp(tail(lmod))) ? tail(tail(lmod)) : null);
  const fns = xavListFold(
    ((m, it) => {
      if ((pairp(it) && al_equal(xavA64CspHead(it), "func") && (xavListLen(it) >= 6n))) {
        const af = xavA64CspAirFn(it);
        if (vecp(af)) {
          return mapPut(m, al_at(af, 0n), af);
        } else {
          return m;
        }
      } else {
        return m;
      }
    }),
    new Map(),
    ((xavListLen(items) >= 0n) ? items : null)
  );
  const cands = al_map_fold(((m, k, af) => {
    const d = xavA64CspNhrFnDeps(af, nogc);
    if ((d === null)) {
      return m;
    } else {
      return mapPut(m, k, d);
    }
  }), new Map(), fns);
  return [
    sym("csp-prep"),
    lmod,
    fns,
    xavA64CspNhrFix(cands),
    xavA64CspLegacyP(rtTbls),
    xavA64CspLabels(mirFns, new Map()),
    nogc,
    xavA64GcAirGfpFixret(lmod)
  ];
}

/** Like xav-a64-csp-prep, recording whether `form` uses a historical `-v1` root under `--legacy-dump`. */
/** @param {readonly unknown[]} rtTbls @returns {readonly unknown[]} */
function xavA64CspPrepForm(form, lmod, mirFns, rtTbls) {
  const p = xavA64CspPrep(lmod, mirFns, rtTbls);
  return mapPut(p, 4n, (al_truthy(al_at(p, 4n)) ? al_equal(nth(1n, xavMirDumpRootOf(form, "a64")), 1n) : null));
}

/** `rt-tbls` for `--strict-binding`, kept for command-line compatibility: every binding inconsistency is fatal by default. */
/** @param {readonly unknown[]} rtTbls @returns {readonly unknown[]} */
function xavA64CspStrictTbls(rtTbls) {
  return rtTbls;
}

/** AIR name -> entry label map of the entries `fents` (their `(imap (fn NAME) ...)` claims). */
// local
/** @param {unknown} fents @param {ReadonlyMap<unknown, unknown>} m @returns {ReadonlyMap<unknown, unknown>} */
function xavA64CspLabels(fents, m) {
  if ((!pairp(fents))) {
    return m;
  } else {
    const fe = head(fents);
    const sec = (
      (pairp(fe) && (xavListLen(fe) === 7n) && pairp(nth(6n, fe)))
        ? xavA64CspFindSec(tail(tail(nth(6n, fe))), null)
        : null
    );
    const im = ((pairp(sec) && (xavListLen(sec) >= 4n)) ? nth(3n, sec) : null);
    const fnf = ((pairp(im) && pairp(tail(im))) ? nth(1n, im) : null);
    return xavA64CspLabels(tail(fents), (
      (pairp(fnf) && al_equal(xavA64CspHead(fnf), "fn") && pairp(tail(fnf)) && stringp(nth(0n, fe)))
        ? mapPut(m, xavA64CspAtom(nth(1n, fnf)), nth(0n, fe))
        : m
    ));
  }
}

/** The raw AIR-L module behind a prepared module (or `x` itself), for shards that read the dump's own AIR-L. */
/** @returns {unknown} */
function xavA64CspRawLmod(x) {
  if ((vecp(x) && (al_len(x) > 1n) && al_eq(al_at(x, 0n), sym("csp-prep")))) {
    return al_at(x, 1n);
  } else {
    return x;
  }
}

/** `rt-tbls` marked to accept historical `-v1` dump roots (`--legacy-dump`). */
/** @param {readonly unknown[]} rtTbls @returns {readonly unknown[]} */
function xavA64CspLegacyTbls(rtTbls) {
  return append(rtTbls, [sym("legacy-dump")]);
}

/** True when `rt-tbls` carries the `--legacy-dump` mark. */
/** @param {readonly unknown[]} rtTbls @returns {boolean} */
function xavA64CspLegacyP(rtTbls) {
  return xavListFold(
    ((acc, x) => {
      return (al_truthy(acc) ? acc : al_eq(x, sym("legacy-dump")));
    }),
    null,
    rtTbls
  );
}

/** Raw `(attrs ...)` clause list of a raw block form (its 4th element when it is an attrs form), else nil. */
// local
/** @param {unknown} bf @returns {unknown} */
function xavA64CspBattrs(bf) {
  const b0 = xavA64CspDrop(bf, 3n);
  if ((pairp(b0) && pairp(head(b0)) && al_equal(xavA64CspHead(head(b0)), "attrs"))) {
    return tail(head(b0));
  } else {
    return null;
  }
}

/**
 * Parsed model of a `(func NAME PARAMS -> RETS [attrs] blocks...)` form, or a diagnostic string:
 * `(vec name blocks b2i val-ty fparams fattrs nblk succs fn-ok handler-p bvec fix-names)` with each block
 * `(vec bid bname bparams insts term battrs insts-vec cold-p)` (instructions parsed `(dsts op args clauses)`).
 */
/** @returns {unknown} */
function xavA64CspAirFn(form) {
  const name = xavA64CspAtom(nth(1n, form));
  const body0 = xavA64CspDrop(form, 5n);
  const hasA = (pairp(body0) && (pairp(head(body0)) && al_equal(xavA64CspHead(head(body0)), "attrs")));
  const bforms = (al_truthy(hasA) ? tail(body0) : body0);
  const [okP, fparams, errP] = ((nth(2n, form) === null) ? [true, null, null] : xavAirParseParamsLoop(nth(2n, form), null));
  const [okB, blks, b2i, b2a, b2h, errB] = (
  al_truthy(okP)
    ? xavAirParseBlocksLoop(bforms, 0n, null, new Map(), new Map(), new Map(), name)
    : [null, null, null, null, null, errP]
);
  if ((!al_truthy(okB))) {
    return ("unparsable AIR-L function " + name + ": " + al_str(errB));
  } else {
    return xavA64CspAirFnMk(name, blks, bforms, b2i, fparams, (al_truthy(hasA) ? tail(head(body0)) : null), xavA64CspFixNames(form, new Map()));
  }
}

/**
 * Set of the value names form `x` (a raw AIR-L function) declares fixnums: a parameter `(NAME val (... fix ...))` and the
 * single destination of an instruction carrying `(facts ... fix ...)` (the facts the register allocator keeps a value
 * out of the roots by: a fixnum is no heap pointer).
 */
// local
/** @param {ReadonlyMap<unknown, unknown>} m @returns {ReadonlyMap<unknown, unknown>} */
function xavA64CspFixNames(x, m) {
  if ((!pairp(x))) {
    return m;
  } else if (((xavListLen(x) === 3n) &&
    (symbolp(nth(0n, x)) || stringp(nth(0n, x))) &&
    al_equal(xavA64CspAtom(nth(1n, x)), "val") &&
    pairp(nth(2n, x)) &&
    al_truthy(xavListFold(
      ((a, f) => {
        return (al_truthy(a) ? a : al_equal(xavA64CspAtom(f), "fix"));
      }),
      null,
      nth(2n, x)
    )))) {
    return mapPut(m, xavA64CspAtom(nth(0n, x)), true);
  } else if ((al_equal(xavA64CspHead(x), "=") &&
    pairp(tail(x)) &&
    pairp(nth(1n, x)) &&
    (xavListLen(nth(1n, x)) === 2n) &&
    al_truthy(xavListFold(
      ((acc, c) => {
        return (
          al_truthy(acc)
            ? acc
            : (
              pairp(c)
                ? (
                  al_equal(xavA64CspHead(c), "facts")
                    ? xavListFold(
                      ((a, f) => {
                        return (al_truthy(a) ? a : al_equal(xavA64CspAtom(f), "fix"));
                      }),
                      null,
                      tail(c)
                    )
                    : null
                )
                : null
            )
        );
      }),
      null,
      xavA64CspDrop(x, 3n)
    )))) {
    return mapPut(m, xavA64CspAtom(nth(0n, nth(1n, x))), true);
  } else {
    return xavListFold(
      ((acc, y) => {
        return xavA64CspFixNames(y, acc);
      }),
      m,
      x
    );
  }
}

/** Assemble the model of xav-a64-csp-air-fn from its parsed blocks. */
// local
/** @param {string} name @param {readonly unknown[]} blks @param {readonly unknown[]} bforms @param {ReadonlyMap<unknown, unknown>} b2i @param {readonly unknown[]} fparams @param {unknown} fattrs @param {ReadonlyMap<unknown, unknown>} fixm @returns {readonly unknown[]} */
function xavA64CspAirFnMk(name, blks, bforms, b2i, fparams, fattrs, fixm) {
  const bl = xavA64CspBlkModels(blks, bforms, null);
  const vt = xavListFold(
    ((m, b) => {
      return xavA64CspBlkTypes(b, m);
    }),
    xavListFold(
      ((m, p) => {
        return mapPut(m, head(p), tail(p));
      }),
      new Map(),
      fparams
    ),
    bl
  );
  const hp = xavListFold(
    ((acc, b) => {
      return (al_truthy(acc) ? acc : xavAirListHasIdP(al_at(b, 5n), "handler"));
    }),
    null,
    bl
  );
  const bad = xavListFold(
    ((acc, b) => {
      return (
        al_truthy(acc)
          ? acc
          : xavListFold(
            ((a, pi) => {
              return (al_truthy(a) ? a : member(nth(1n, pi), ["h.catch.enter", "h.arena.enter", "h.arena.exit"]));
            }),
            null,
            al_at(b, 3n)
          )
      );
    }),
    null,
    bl
  );
  const ok = (
    al_bool((!al_truthy(hp))) &&
    (
      al_bool((!al_truthy(bad))) &&
      (
        al_bool((!(al_truthy(xavAirListHasIdP(fattrs, "isr"))))) &&
        al_bool((!(al_truthy(xavAirListHasIdP(fattrs, "acr-preempt")))))
      )
    )
  );
  return [
    name,
    bl,
    b2i,
    vt,
    fparams,
    fattrs,
    xavListLen(bl),
    xavA64CspSuccs(bl, b2i),
    ok,
    hp,
    vec(...bl),
    fixm
  ];
}

/** Block models of the parsed blocks `blks` with their raw forms `bfs`, on `acc`. */
// local
/** @param {readonly unknown[]} blks @param {readonly unknown[]} bfs @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavA64CspBlkModels(blks, bfs, acc) {
  if (((blks === null) || (!pairp(bfs)))) {
    return reverse(acc);
  } else {
    const b = head(blks);
    const ba = xavA64CspBattrs(head(bfs));
    return xavA64CspBlkModels(tail(blks), tail(bfs), cons(
      [
        nth(0n, b),
        nth(1n, b),
        nth(2n, b),
        nth(3n, b),
        nth(4n, b),
        ba,
        vec(...(nth(3n, b))),
        xavAirListHasIdP(ba, "cold")
      ],
      acc
    ));
  }
}

/** `val-ty` extended with the types of block model `b`'s parameters and destinations. */
// local
/** @param {readonly unknown[]} b @param {ReadonlyMap<unknown, unknown>} m @returns {ReadonlyMap<unknown, unknown>} */
function xavA64CspBlkTypes(b, m) {
  return xavListFold(
    ((acc, pi) => {
      return xavListFold(
        ((a, d) => {
          return mapPut(a, head(d), tail(d));
        }),
        acc,
        nth(0n, pi)
      );
    }),
    xavListFold(
      ((acc, p) => {
        return mapPut(acc, head(p), tail(p));
      }),
      m,
      al_at(b, 2n)
    ),
    al_at(b, 3n)
  );
}

/**
 * Successor vector of the block models `bl`: per block the `(target-bid . args)` edges of its terminator and of the
 * `(blk ...)` operands of its instructions.
 */
// local
/** @param {readonly unknown[]} bl @param {ReadonlyMap<unknown, unknown>} b2i @returns {readonly unknown[]} */
function xavA64CspSuccs(bl, b2i) {
  return vec(...(xavA64CspRevFold(((acc, b) => {
    const [ok, tg, vs, er] = xavAirTermInfo(al_at(b, 4n));
    const edges = append(
      (al_truthy(ok) ? tg : null),
      xavListFold(
        ((a, pi) => {
          return append(a, xavAirCollectBlkOpndsLoop(nth(2n, pi), null));
        }),
        null,
        al_at(b, 3n)
      )
    );
    return cons(
      reverse(
        xavListFold(
          ((a, e) => {
            if (b2i.has(head(e))) {
              return cons(cons((b2i.get(head(e)) ?? null), tail(e)), a);
            } else {
              return a;
            }
          }),
          null,
          edges
        )
      ),
      acc
    );
  }), null, bl)));
}

/** Value names an instruction or terminator `pi` reads (its operands, edge arguments included). */
// local
/** @param {readonly unknown[]} pi @param {boolean} termP @returns {readonly unknown[]} */
function xavA64CspUses(pi, termP) {
  if (al_truthy(termP)) {
    const [ok, tg, vs, er] = xavAirTermInfo(pi);
    if (al_truthy(ok)) {
      return vs;
    } else {
      return xavAirOpndsVarsLoop(nth(2n, pi), null);
    }
  } else {
    return xavAirOpndsVarsLoop(nth(2n, pi), null);
  }
}

/** `fold` of `f` over `xs` consing onto a list, reversed at the end (linear in the length of `xs`). */
// local
/** @param {unknown} f @param {readonly unknown[]} acc @param {readonly unknown[]} xs @returns {readonly unknown[]} */
function xavA64CspRevFold(f, acc, xs) {
  return reverse(xavListFold(f, acc, xs));
}

/**
 * Live-in sets (vector of maps) of the AIR blocks of `af`, each block's live parameters included: backward SSA
 * liveness to a fixpoint (an edge argument is a use of the predecessor's terminator when its target parameter is live,
 * block parameters are definitions of the successor). The sweeps keep the sets in a `bid -> set` map, so one sweep is
 * linear in the function size.
 */
// local
/** @param {readonly unknown[]} af @returns {readonly unknown[]} */
function xavA64CspLiveIn(af) {
  const m = xavA64CspLiveIter(af, new Map(), 0n);
  return vec(...(xavA64CspMapList(m, al_wrap((al_at(af, 6n) - 1n)), new Map(), null)));
}

/** Values of map `m` at keys 0 .. `i` in order (`dflt` for an absent key), onto `acc`. */
// local
/** @param {ReadonlyMap<unknown, unknown>} m @param {bigint} i @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavA64CspMapList(m, i, dflt, acc) {
  if ((i < 0n)) {
    return acc;
  } else {
    return xavA64CspMapList(m, al_wrap((i - 1n)), dflt, cons(al_map_get_or(m, i, dflt), acc));
  }
}

/** One backward sweep of xav-a64-csp-live-in, repeated until no set grows (bounded by the block count plus 2). */
// local
/** @param {readonly unknown[]} af @param {ReadonlyMap<unknown, unknown>} li @param {bigint} it @returns {ReadonlyMap<unknown, unknown>} */
function xavA64CspLiveIter(af, li, it) {
  const nl = xavA64CspLiveSweep(af, li, al_wrap((al_at(af, 6n) - 1n)));
  if (((it > al_wrap((al_at(af, 6n) + 2n))) ||
    al_truthy(xavA64CspLiveSameP(nl, li, al_wrap((al_at(af, 6n) - 1n)))))) {
    return nl;
  } else {
    return xavA64CspLiveIter(af, nl, al_wrap((it + 1n)));
  }
}

/** True when the live-in maps `a` and `b` hold sets of equal sizes for blocks `i` down to 0 (sets only grow). */
// local
/** @param {ReadonlyMap<unknown, unknown>} a @param {ReadonlyMap<unknown, unknown>} b @param {bigint} i @returns {boolean} */
function xavA64CspLiveSameP(a, b, i) {
  if ((i < 0n)) {
    return true;
  } else if ((!(al_len(al_map_get_or(a, i, new Map())) === al_len(al_map_get_or(b, i, new Map()))))) {
    return null;
  } else {
    return xavA64CspLiveSameP(a, b, al_wrap((i - 1n)));
  }
}

/** Backward sweep over blocks `i` down to 0 updating their live-in sets. */
// local
/** @param {readonly unknown[]} af @param {ReadonlyMap<unknown, unknown>} li @param {bigint} i @returns {ReadonlyMap<unknown, unknown>} */
function xavA64CspLiveSweep(af, li, i) {
  if ((i < 0n)) {
    return li;
  } else {
    return xavA64CspLiveSweep(af, mapPut(li, i, xavA64CspLiveEntry(af, li, i)), al_wrap((i - 1n)));
  }
}

/** Values live at the entry of block `bid`, its live parameters included. */
// local
/** @param {readonly unknown[]} af @param {bigint} bid @returns {ReadonlyMap<unknown, unknown>} */
function xavA64CspLiveEntry(af, li, bid) {
  const iv = al_at(al_at(al_at(af, 10n), bid), 6n);
  return xavA64CspLiveBack(iv, al_wrap((al_len(iv) - 1n)), -1n, xavA64CspLiveTerm(af, li, bid));
}

/** Values live just before the terminator of block `bid`: its live-out set and the terminator's reads. */
// local
/** @param {readonly unknown[]} af @param {bigint} bid @returns {ReadonlyMap<unknown, unknown>} */
function xavA64CspLiveTerm(af, li, bid) {
  return xavListFold(
    ((m, u) => {
      return mapPut(m, u, true);
    }),
    xavA64CspLiveOut(af, li, bid),
    xavA64CspTermUses(af, li, al_at(al_at(al_at(af, 10n), bid), 4n))
  );
}

/**
 * Value names terminator `term` reads under the live-in sets `li`: its operands outside its edges and every edge
 * argument whose target parameter is live (an argument of a dead parameter is no use, the register allocator drops it).
 */
// local
/** @param {readonly unknown[]} af @param {readonly unknown[]} term @returns {readonly unknown[]} */
function xavA64CspTermUses(af, li, term) {
  const [ok, tg, vs, er] = xavAirTermInfo(term);
  if ((!al_truthy(ok))) {
    return xavAirOpndsVarsLoop(nth(2n, term), null);
  } else {
    return xavListFold(
      ((acc, e) => {
        const sb = al_map_get_or(al_at(af, 2n), head(e), -1n);
        const ps = ((sb >= 0n) ? al_at(al_at(al_at(af, 10n), sb), 2n) : null);
        const lv = ((sb >= 0n) ? xavA64CspLiAt(li, sb) : new Map());
        return xavA64CspEdgeUses(tail(e), ps, lv, al_bool((sb < 0n)), acc);
      }),
      xavListFold(
        ((acc, e) => {
          return xavA64CspMsub(acc, xavAirOpndsVarsLoop(tail(e), null));
        }),
        vs,
        tg
      ),
      tg
    );
  }
}

/** `acc` with the variables of the edge arguments `as` whose parameter of `ps` is live in `lv` (all when `all-p`). */
// local
/** @param {readonly unknown[]} ps @param {ReadonlyMap<unknown, unknown>} lv @param {boolean} allP @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavA64CspEdgeUses(as, ps, lv, allP, acc) {
  if ((!pairp(as))) {
    return acc;
  } else {
    return xavA64CspEdgeUses(tail(as), (pairp(ps) ? tail(ps) : null), lv, allP, (
      (al_truthy(allP) || (!pairp(ps)) || lv.has(head(head(ps))))
        ? append(xavAirOpndVars(head(as), null), acc)
        : acc
    ));
  }
}

/** `xs` without one occurrence of each element of `ys`. */
// local
/** @param {readonly unknown[]} xs @param {readonly unknown[]} ys @returns {readonly unknown[]} */
function xavA64CspMsub(xs, ys) {
  if ((ys === null)) {
    return xs;
  } else {
    return xavA64CspMsub(xavA64CspDel1(xs, head(ys)), tail(ys));
  }
}

/** `xs` without its first occurrence of `y`. */
// local
/** @param {readonly unknown[]} xs @returns {readonly unknown[]} */
function xavA64CspDel1(xs, y) {
  if ((xs === null)) {
    return null;
  } else if (al_equal(head(xs), y)) {
    return tail(xs);
  } else {
    return cons(head(xs), xavA64CspDel1(tail(xs), y));
  }
}

/** Live-in set of block `i` from the live-in sets `li` (the final vector, or the sweep's map). */
// local
/** @param {bigint} i @returns {ReadonlyMap<unknown, unknown>} */
function xavA64CspLiAt(li, i) {
  if (vecp(li)) {
    return al_at(li, i);
  } else {
    return al_map_get_or(li, i, new Map());
  }
}

/** Live-out set of block `bid`: the union of its successors' live-in sets without their parameters. */
// local
/** @param {readonly unknown[]} af @param {bigint} bid @returns {ReadonlyMap<unknown, unknown>} */
function xavA64CspLiveOut(af, li, bid) {
  return xavListFold(
    ((m, e) => {
      const ps = al_at(al_at(al_at(af, 10n), head(e)), 2n);
      return al_map_fold(((a, k, v) => {
        if (al_truthy(xavA64CspAlist(k, ps))) {
          return a;
        } else {
          return mapPut(a, k, true);
        }
      }), m, xavA64CspLiAt(li, head(e)));
    }),
    new Map(),
    al_at(al_at(af, 7n), bid)
  );
}

/** Values live just after instruction `idx` of block `bid` (-1: the block entry, block parameters removed). */
// local
/** @param {readonly unknown[]} af @param {bigint} bid @param {bigint} idx @returns {ReadonlyMap<unknown, unknown>} */
function xavA64CspLiveBefore(af, li, bid, idx) {
  const b = al_at(al_at(af, 10n), bid);
  const iv = al_at(b, 6n);
  const l0 = xavA64CspLiveTerm(af, li, bid);
  const l1 = xavA64CspLiveBack(iv, al_wrap((al_len(iv) - 1n)), idx, l0);
  if ((idx < 0n)) {
    return xavListFold(
      ((m, p) => {
        return mapDel(m, head(p));
      }),
      l1,
      al_at(b, 2n)
    );
  } else {
    return l1;
  }
}

/** Backward liveness over instructions iv[k] down to (excluding) `stop`. */
// local
/** @param {readonly unknown[]} iv @param {bigint} k @param {bigint} stop @param {ReadonlyMap<unknown, unknown>} live @returns {ReadonlyMap<unknown, unknown>} */
function xavA64CspLiveBack(iv, k, stop, live) {
  if ((k <= stop)) {
    return live;
  } else {
    const pi = al_at(iv, k);
    const l1 = xavListFold(
      ((m, d) => {
        return mapDel(m, head(d));
      }),
      live,
      nth(0n, pi)
    );
    return xavA64CspLiveBack(iv, al_wrap((k - 1n)), stop, xavListFold(
      ((m, u) => {
        return mapPut(m, u, true);
      }),
      l1,
      xavA64CspUses(pi, null)
    ));
  }
}

/** `L(c)`: names of the values live across instruction `idx` of block `bid` (live after it, its own results removed). */
/** @param {readonly unknown[]} af @param {readonly unknown[]} li @param {bigint} bid @param {bigint} idx @returns {readonly unknown[]} */
function xavA64CspLiveAcross(af, li, bid, idx) {
  if (((bid < 0n) || (idx < 0n) || (idx >= al_len(al_at(al_at(al_at(af, 10n), bid), 6n))))) {
    return null;
  } else {
    return xavA64CspLiveAcrossIns(af, li, bid, idx);
  }
}

/** xav-a64-csp-live-across of an instruction (not a terminator) position. */
// local
/** @param {readonly unknown[]} af @param {readonly unknown[]} li @param {bigint} bid @param {bigint} idx @returns {readonly unknown[]} */
function xavA64CspLiveAcrossIns(af, li, bid, idx) {
  const b = al_at(al_at(af, 10n), bid);
  const pi = al_at(al_at(b, 6n), idx);
  const l = xavListFold(
    ((m, d) => {
      return mapDel(m, head(d));
    }),
    xavA64CspLiveBefore(af, li, bid, idx),
    nth(0n, pi)
  );
  return mapKeys(l);
}

/** Parsed AIR instruction `idx` of block `bid` (the terminator when `idx` is the instruction count), or nil. */
// local
/** @param {readonly unknown[]} af @param {bigint} bid @param {bigint} idx @returns {unknown} */
function xavA64CspAirIns(af, bid, idx) {
  if (((bid < 0n) || (bid >= al_at(af, 6n)))) {
    return null;
  } else {
    const b = al_at(al_at(af, 10n), bid);
    if ((idx < 0n)) {
      return null;
    } else if ((idx < al_len(al_at(b, 6n)))) {
      return al_at(al_at(b, 6n), idx);
    } else if ((idx === al_len(al_at(b, 6n)))) {
      return al_at(b, 4n);
    } else {
      return null;
    }
  }
}

/** True for the AIR call opcodes with a machine call per lowering path. */
// local
/** @param {unknown} op @returns {boolean} */
function xavA64CspCallOpP(op) {
  return member(op, ["call", "call.u", "call.rt", "call.clo", "h.mv.call", "call.ext", "call.ext.raw"]);
}

/**
 * Recomputed safepoint bit of AIR call `pi` (the verifier's copy of the MIR rules): `call.ext*` none; `call.rt` none
 * for a nogc routine or a pure `(nogc ...)` attribute without `safepoint`; `call` / `call.u` none for a no-heap-regs
 * callee without `safepoint`; every other call one.
 */
/** @param {readonly unknown[]} prep @param {readonly unknown[]} pi @returns {bigint} */
function xavA64CspAirSp(prep, pi) {
  const op = nth(1n, pi);
  const c = xavA64CspCallee(nth(2n, pi));
  const spAttr = xavAirClausesHasAttrP(nth(3n, pi), "safepoint");
  if (al_truthy(member(op, ["call.ext", "call.ext.raw"]))) {
    return 0n;
  } else if (al_equal(op, "call.rt")) {
    if (((!al_truthy(spAttr)) &&
      ((al_at(prep, 6n)).has(c) || al_truthy(xavA64CspPureNogcP(nth(3n, pi)))))) {
      return 0n;
    } else {
      return 1n;
    }
  } else if (al_truthy(member(op, ["call", "call.u"]))) {
    if (((!al_truthy(spAttr)) && (al_at(prep, 3n)).has(c))) {
      return 0n;
    } else {
      return 1n;
    }
  } else {
    return 1n;
  }
}

/**
 * True when the instruction clauses `cls` carry a non-empty `(attr nogc ...)` whose effect masks clear alloc, move
 * and hp (bits 4, 8 and 16, as xa-air-v-attr-eff-mask reads them).
 */
// local
/** @param {unknown} cls @returns {boolean} */
function xavA64CspPureNogcP(cls) {
  const ng = xavListFold(
    ((acc, c) => {
      if (((acc === null) &&
        pairp(c) &&
        al_equal(xavA64CspHead(c), "attr") &&
        pairp(tail(c)) &&
        al_equal(xavA64CspAtom(nth(1n, c)), "nogc") &&
        pairp(tail(tail(c))))) {
        return tail(tail(c));
      } else {
        return acc;
      }
    }),
    null,
    (pairp(cls) ? cls : null)
  );
  return (
    pairp(ng) &&
    (al_bool((!(head(ng) === null))) && al_bool(((xavA64CspEffMask(cls, 0n) & 28n) === 0n)))
  );
}

/** Union of the numeric effect masks of an attribute list: `(eff N)` / `(effects N)` and `(attr eff N)` clauses. */
// local
/** @param {unknown} xs @param {bigint} acc @returns {bigint} */
function xavA64CspEffMask(xs, acc) {
  if ((!pairp(xs))) {
    return acc;
  } else if (al_truthy((() => {
    const c = head(xs);
    return (
      pairp(c)
        ? (
          al_truthy(member(xavA64CspHead(c), ["eff", "effects"]))
            ? (pairp(tail(c)) ? fixnump(nth(1n, c)) : null)
            : null
        )
        : null
    );
  })())) {
    return xavA64CspEffMask(tail(xs), (acc | nth(1n, head(xs))));
  } else if (al_truthy((() => {
    const c = head(xs);
    return (
      pairp(c)
        ? (
          al_equal(xavA64CspHead(c), "attr")
            ? (
              (xavListLen(c) === 3n)
                ? (al_truthy(member(xavA64CspAtom(nth(1n, c)), ["eff", "effects"])) ? fixnump(nth(2n, c)) : null)
                : null
            )
            : null
        )
        : null
    );
  })())) {
    return xavA64CspEffMask(tail(xs), (acc | nth(2n, head(xs))));
  } else {
    return xavA64CspEffMask(tail(xs), acc);
  }
}

/**
 * True when AIR instruction `(bid, idx)` of `af` is an eligible A1 cold safepoint call: `call`, `call.u` or `call.rt`
 * with a recomputed safepoint, in a cold block of a function without handler, catch or arena region (or `isr` /
 * `acr-preempt` attribute).
 */
/** @param {readonly unknown[]} prep @param {readonly unknown[]} af @param {bigint} bid @param {bigint} idx @returns {boolean} */
function xavA64CspEligibleP(prep, af, bid, idx) {
  const pi = xavA64CspAirIns(af, bid, idx);
  return (
    al_truthy(al_at(af, 8n))
      ? (
        pairp(pi)
          ? (
            (idx < al_len(al_at(al_at(al_at(af, 10n), bid), 6n)))
              ? (
                al_truthy(member(nth(1n, pi), ["call", "call.u", "call.rt"]))
                  ? (
                    al_truthy(al_at(al_at(al_at(af, 10n), bid), 7n))
                      ? al_bool((xavA64CspAirSp(prep, pi) === 1n))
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

/** True for a frame address token `(f . OFF)` or `fpu`. */
// local
/** @returns {boolean} */
function xavA64CspFrameTokP(x) {
  return (al_eq(x, sym("fpu")) || (pairp(x) && al_eq(head(x), sym("f"))));
}

/**
 * Join of two tokens: equal tokens stay, two value tokens keep the names they share (weak unless both are strong), `clob` and
 * `undef` dominate, mixing a frame address with anything else gives `fpu` (a store through it fails closed), two
 * different words no path makes a heap pointer (xav-a64-csp-fxk-p) join to `fxk`, two other GC-safe words
 * (xav-a64-csp-gc-safe-p over the GC-safe value names `gcs`) join to `gcok` (a word the
 * collector may scan, of no known value), any other mix `unk`.
 */
// local
/** @param {ReadonlyMap<unknown, unknown>} gcs @returns {unknown} */
function xavA64CspTjoin(a, b, gcs) {
  if (al_equal(a, b)) {
    return a;
  } else if ((pairp(xavA64CspTnames(a)) &&
    pairp(xavA64CspTnames(b)) &&
    pairp(xavA64CspTinter(xavA64CspTnames(a), xavA64CspTnames(b))))) {
    const inter = xavA64CspTinter(xavA64CspTnames(a), xavA64CspTnames(b));
    const res = xavA64CspTmk(((al_truthy(xavA64CspTag0P(a, gcs)) &&
      al_truthy(xavA64CspTag0P(b, gcs)) &&
      (al_eq(head(a), sym("f0")) ||
        al_eq(head(b), sym("f0")) ||
        (!(al_truthy(xavA64CspTag0P(xavA64CspTmk(sym("w"), inter), gcs)))))) ? sym("f0") : ((al_eq(head(a), sym("v")) && al_eq(head(b), sym("v"))) ? sym("v") : sym("w"))), inter);
    if (((al_truthy(xavA64CspDpJoinP(a, gcs)) || al_truthy(xavA64CspDpJoinP(b, gcs))) &&
      (!(al_truthy(xavA64CspDpJoinP(res, gcs)))))) {
      if ((al_truthy(xavA64CspGcSafeP(a, gcs)) && al_truthy(xavA64CspGcSafeP(b, gcs)))) {
        return sym("gcok");
      } else {
        return sym("dp");
      }
    } else {
      return res;
    }
  } else if ((al_eq(a, sym("clob")) || al_eq(b, sym("clob")))) {
    return sym("clob");
  } else if ((al_eq(a, sym("stale")) || al_eq(b, sym("stale")))) {
    return sym("stale");
  } else if ((al_eq(a, sym("undef")) || al_eq(b, sym("undef")))) {
    return sym("undef");
  } else if ((al_truthy(xavA64CspFrameTokP(a)) || al_truthy(xavA64CspFrameTokP(b)))) {
    return sym("fpu");
  } else if ((al_truthy(xavA64CspTcTokP(a)) || al_truthy(xavA64CspTcTokP(b)))) {
    return sym("tcu");
  } else if ((al_truthy(xavA64CspTag0P(a, gcs)) && al_truthy(xavA64CspTag0P(b, gcs)))) {
    return sym("tag0");
  } else if ((al_truthy(xavA64CspFxkP(a, gcs)) && al_truthy(xavA64CspFxkP(b, gcs)))) {
    return sym("fxk");
  } else if ((al_truthy(xavA64CspGcSafeP(a, gcs)) && al_truthy(xavA64CspGcSafeP(b, gcs)))) {
    return sym("gcok");
  } else if (((al_truthy(xavA64CspGcSafeP(a, gcs)) ||
      al_eq(a, sym("eroot")) ||
      (pairp(a) && al_eq(head(a), sym("e")) && (tail(a) >= 19n) && (tail(a) <= 22n))) &&
    (al_truthy(xavA64CspGcSafeP(b, gcs)) ||
      al_eq(b, sym("eroot")) ||
      (pairp(b) && al_eq(head(b), sym("e")) && (tail(b) >= 19n) && (tail(b) <= 22n))))) {
    return sym("eroot");
  } else if ((al_truthy(xavA64CspDpJoinP(a, gcs)) || al_truthy(xavA64CspDpJoinP(b, gcs)))) {
    return sym("dp");
  } else {
    return sym("unk");
  }
}

/**
 * True for a word no path makes a heap pointer: nil, t, a fixnum constant, a `b1` value or tag-0 fixnum (`gcs` maps
 * their names to `b1`/`tag0`, xav-a64-csp-gc-names), `tag0`, or `fxk` (a join of such words).
 */
// local
/** @param {ReadonlyMap<unknown, unknown>} gcs @returns {boolean} */
function xavA64CspFxkP(x, gcs) {
  if ((al_eq(x, sym("fxk")) || al_eq(x, sym("tag0")))) {
    return true;
  } else if ((!pairp(x))) {
    return null;
  } else if (al_eq(head(x), sym("f0"))) {
    return true;
  } else if (al_eq(head(x), sym("csel"))) {
    return (al_truthy(xavA64CspFxkP(nth(1n, x), gcs)) ? xavA64CspFxkP(nth(2n, x), gcs) : null);
  } else if (al_eq(head(x), sym("k"))) {
    return (al_bool((tail(x) === 7n)) || (al_bool((tail(x) === 15n)) || al_bool(((tail(x) & 7n) === 0n))));
  } else if (al_truthy(member(head(x), [sym("v"), sym("w")]))) {
    const ns = xavA64CspTnames(x);
    return (
      pairp(ns)
        ? (
          al_truthy(xavListFold(
            ((acc, nm) => {
              return (
                al_truthy(acc)
                  ? acc
                  : al_bool((!(member(al_map_get_or(gcs, nm, null), [sym("b1"), sym("tag0")]) === null)))
              );
            }),
            null,
            ns
          ))
            ? xavListFold(
              ((acc, nm) => {
                return (al_truthy(acc) ? al_bool((!(al_eq(al_map_get_or(gcs, nm, null), true)))) : null);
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
 * True for a token a GC slot may hold: nil or a fixnum constant, `gcok`, `fxk`, `tag0`, or a value whose name is in `gcs`
 * (`val`, `b1`, and `tag0` values by identity class, xav-a64-csp-gc-names).
 */
// local
/** @param {ReadonlyMap<unknown, unknown>} gcs @returns {boolean} */
function xavA64CspGcSafeP(x, gcs) {
  if ((al_eq(x, sym("gcok")) || al_eq(x, sym("fxk")) || al_eq(x, sym("tag0")))) {
    return true;
  } else if ((!pairp(x))) {
    return null;
  } else if (al_eq(head(x), sym("f0"))) {
    return true;
  } else if (al_eq(head(x), sym("csel"))) {
    return (al_truthy(xavA64CspGcSafeP(nth(1n, x), gcs)) ? xavA64CspGcSafeP(nth(2n, x), gcs) : null);
  } else if (al_eq(head(x), sym("k"))) {
    return (al_bool((tail(x) === 7n)) || (al_bool((tail(x) === 15n)) || al_bool(((tail(x) & 7n) === 0n))));
  } else if (al_truthy(member(head(x), [sym("v"), sym("w")]))) {
    return xavListFold(
      ((acc, nm) => {
        return (al_truthy(acc) ? acc : al_bool(gcs.has(nm)));
      }),
      null,
      xavA64CspTnames(x)
    );
  } else {
    return null;
  }
}

/**
 * Value names of a value token: `(v . NAME)` / `(w . NAME)` / `(f0 . NAME)` (strong / weak / tag-000), or
 * `(kind . (NAME ...))` for the several SSA values whose bits one word holds; nil for any other token.
 */
// local
/** @returns {readonly unknown[]} */
function xavA64CspTnames(x) {
  if ((!(pairp(x) &&
    (al_eq(head(x), sym("v")) || al_eq(head(x), sym("w")) || al_eq(head(x), sym("f0")))))) {
    return null;
  } else if (stringp(tail(x))) {
    return [tail(x)];
  } else {
    return tail(x);
  }
}

/**
 * Value token of kind `kind` over the names `ns` (deduplicated and sorted, so equal sets are equal tokens), `unk` when
 * empty.
 */
// local
/** @param {readonly unknown[]} ns @returns {unknown} */
function xavA64CspTmk(kind, ns) {
  const ss = xavListFold(
    ((acc, nm) => {
      return xavA64CspSins(acc, nm);
    }),
    null,
    ns
  );
  if ((ss === null)) {
    return sym("unk");
  } else if ((tail(ss) === null)) {
    return cons(kind, head(ss));
  } else {
    return cons(kind, ss);
  }
}

/** Sorted string list `xs` with `nm` inserted once. */
// local
/** @param {readonly unknown[]} xs @returns {readonly unknown[]} */
function xavA64CspSins(xs, nm) {
  if ((xs === null)) {
    return [nm];
  } else if (al_equal(head(xs), nm)) {
    return xs;
  } else if (al_truthy(xavA64CspStrLt(nm, head(xs), 0n))) {
    return cons(nm, xs);
  } else {
    return cons(head(xs), xavA64CspSins(tail(xs), nm));
  }
}

/** True when string `a` sorts before `b` (bytewise from `i`, a prefix first). */
// local
/** @param {string} a @param {string} b @param {bigint} i @returns {boolean} */
function xavA64CspStrLt(a, b, i) {
  if ((i >= al_len(b))) {
    return null;
  } else if ((i >= al_len(a))) {
    return true;
  } else if ((al_at(a, i) < al_at(b, i))) {
    return true;
  } else if ((al_at(a, i) > al_at(b, i))) {
    return null;
  } else {
    return xavA64CspStrLt(a, b, al_wrap((i + 1n)));
  }
}

/** Names of `a` also in `b`. */
// local
/** @param {readonly unknown[]} a @param {readonly unknown[]} b @returns {readonly unknown[]} */
function xavA64CspTinter(a, b) {
  return xavListFold(
    ((acc, nm) => {
      if (al_truthy(member(nm, b))) {
        return cons(nm, acc);
      } else {
        return acc;
      }
    }),
    null,
    a
  );
}

/** True when value token `x` names `nm`. */
// local
/** @returns {boolean} */
function xavA64CspTokHasP(x, nm) {
  return al_bool((!(member(nm, xavA64CspTnames(x)) === null)));
}

/** Entry state of a function: registers hold their entry values, x28 the TC base, x29 the frame base, frame unwritten. */
// local
/** @returns {readonly unknown[]} */
function xavA64CspStEntry() {
  return xavA64CspStFill(0n, [new Map(), sym("undef"), new Map()], ((r) => {
    if ((r === 29n)) {
      return cons(sym("f"), 0n);
    } else if ((r === 28n)) {
      return cons(sym("tc"), 0n);
    } else if ((r === 31n)) {
      return sym("unk");
    } else {
      return cons(sym("e"), r);
    }
  }));
}

/** State of a block reached only by the unwinder or an address (no CFG predecessor): every token unknown. */
// local
/** @returns {readonly unknown[]} */
function xavA64CspStUnknown() {
  return xavA64CspStFill(0n, [new Map(), sym("unk"), new Map()], ((r) => {
    if ((r === 29n)) {
      return cons(sym("f"), 0n);
    } else if ((r === 28n)) {
      return cons(sym("tc"), 0n);
    } else {
      return sym("unk");
    }
  }));
}

/** 67-slot state with register `r < 64` set by `f` and the three trailing slots `tail`, built from index `r`. */
// local
/** @param {bigint} r @param {readonly unknown[]} tail_2 @param {((a0: bigint) => unknown)} f @returns {readonly unknown[]} */
function xavA64CspStFill(r, tail_2, f) {
  return vec(...(append(xavA64CspStRegs(63n, f, null), tail_2)));
}

/** Register tokens `f(0) .. f(r)` as a list. */
// local
/** @param {bigint} r @param {((a0: bigint) => unknown)} f @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xavA64CspStRegs(r, f, acc) {
  if ((r < 0n)) {
    return acc;
  } else {
    return xavA64CspStRegs(al_wrap((r - 1n)), f, cons(f(r), acc));
  }
}

/** Join of two states (slot by slot; frame words absent on one side read as its absent-word token; `kmap` intersected). */
// local
/** @param {readonly unknown[]} a @param {readonly unknown[]} b @param {ReadonlyMap<unknown, unknown>} gcs @returns {readonly unknown[]} */
function xavA64CspStJoin(a, b, gcs) {
  const da = al_at(a, 65n);
  const db = al_at(b, 65n);
  const fa = al_at(a, 64n);
  const fb = al_at(b, 64n);
  const ka = al_at(a, 66n);
  const kb = al_at(b, 66n);
  const tda = al_map_get_or(fa, 1000000n, sym("unk"));
  const tdb = al_map_get_or(fb, 1000000n, sym("unk"));
  const fm = ((al_eq(fa, fb) && al_equal(da, db)) ? fa : al_map_fold(((m, k, t1) => {
    if (fb.has(k)) {
      return m;
    } else {
      const j1 = xavA64CspTjoin(t1, ((k >= 1000000n) ? tdb : db), gcs);
      if (al_equal(j1, t1)) {
        return m;
      } else {
        return mapPut(m, k, j1);
      }
    }
  }), al_map_fold(((m, k, t2) => {
    const t1 = al_map_get_or(fa, k, ((k >= 1000000n) ? tda : da));
    const j1 = xavA64CspTjoin(t1, t2, gcs);
    if ((fa.has(k) && al_equal(j1, t1))) {
      return m;
    } else {
      return mapPut(m, k, j1);
    }
  }), fa, fb), fa));
  const km = (al_eq(ka, kb) ? ka : (((al_len(ka) === 0n) || (al_len(kb) === 0n)) ? new Map() : al_map_fold(((m, r, c1) => {
    if ((kb.has(r) && (c1 === (kb.get(r) ?? null)))) {
      return mapPut(m, r, c1);
    } else {
      return m;
    }
  }), new Map(), ka)));
  return mapPut(mapPut(mapPut(xavA64CspRegJoin(a, b, 0n, a, gcs), 64n, fm), 65n, xavA64CspTjoin(da, db, gcs)), 66n, km);
}

/** `acc` with registers [r, 64) joined from `a` and `b`. */
// local
/** @param {readonly unknown[]} a @param {readonly unknown[]} b @param {bigint} r @param {readonly unknown[]} acc @param {ReadonlyMap<unknown, unknown>} gcs @returns {readonly unknown[]} */
function xavA64CspRegJoin(a, b, r, acc, gcs) {
  if ((r >= 64n)) {
    return acc;
  } else if (al_equal(al_at(a, r), al_at(b, r))) {
    return xavA64CspRegJoin(a, b, al_wrap((r + 1n)), acc, gcs);
  } else {
    return xavA64CspRegJoin(a, b, al_wrap((r + 1n)), mapPut(acc, r, xavA64CspTjoin(al_at(a, r), al_at(b, r), gcs)), gcs);
  }
}

/** True when states `a` and `b` are equal. */
// local
/** @param {readonly unknown[]} a @param {readonly unknown[]} b @returns {boolean} */
function xavA64CspStEqP(a, b) {
  return (
    al_truthy(xavA64CspRegEqP(a, b, 0n))
      ? (
        al_equal(al_at(a, 65n), al_at(b, 65n))
          ? (
            (al_len(al_at(a, 64n)) === al_len(al_at(b, 64n)))
              ? (
                (al_len(al_at(a, 66n)) === al_len(al_at(b, 66n)))
                  ? (
                    al_truthy(al_map_fold(((ok, k, t1) => {
                      return (al_truthy(ok) ? al_equal(t1, al_map_get_or(al_at(b, 64n), k, sym("none"))) : null);
                    }), true, al_at(a, 64n)))
                      ? al_map_fold(((ok, r, c1) => {
                        return (
                          al_truthy(ok)
                            ? (al_bool((al_at(b, 66n)).has(r)) && al_bool((c1 === ((al_at(b, 66n)).get(r) ?? null))))
                            : null
                        );
                      }), true, al_at(a, 66n))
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

/** True when the register slots [r, 64) of `a` and `b` are equal. */
// local
/** @param {readonly unknown[]} a @param {readonly unknown[]} b @param {bigint} r @returns {boolean} */
function xavA64CspRegEqP(a, b, r) {
  if ((r >= 64n)) {
    return true;
  } else if ((!(al_equal(al_at(a, r), al_at(b, r))))) {
    return null;
  } else {
    return xavA64CspRegEqP(a, b, al_wrap((r + 1n)));
  }
}

/**
 * State `st` renamed by the alist `pairs`, all at once. A `(from . to)` entry of value tokens adds the name of `to` to
 * every word holding `from`'s name (the edge argument keeps its own: it may still be live); a token entry (`(e . r)`,
 * the entry registers) replaces the token. A `(slot from . to)` entry names only register `slot`, when it holds
 * `from`'s name or, for `from` = `(c . gc-names)` (a constant `val` argument, which the allocator may take from any
 * register known to hold it), any GC-safe word, or, for `(sel . 0)`, a fresh word (the branchless select of two edges);
 * else, the parameter not in its register, it acts like a plain entry. Every parameter name is first dropped from
 * every word (it is redefined on this edge).
 */
// local
/** @param {readonly unknown[]} st @param {readonly unknown[]} pairs @param {ReadonlyMap<unknown, unknown>} gcs @returns {readonly unknown[]} */
function xavA64CspRename(st, pairs, gcs) {
  if ((pairs === null)) {
    return st;
  } else {
    const tn = ((pr) => {
      if (al_truthy(fixnump(head(pr)))) {
        return tail(tail(tail(pr)));
      } else {
        return tail(tail(pr));
      }
    });
    const hits = xavListFold(
      ((m, pr) => {
        const x = ((!al_truthy(fixnump(head(pr)))) ? null : ((head(pr) >= 0n) ? al_at(st, head(pr)) : al_map_get_or(al_at(st, 64n), head(pr), al_at(st, 65n))));
        const fr = (al_truthy(fixnump(head(pr))) ? head(tail(pr)) : null);
        if ((!al_truthy(fixnump(head(pr))))) {
          return m;
        } else if ((pairp(xavA64CspTnames(fr)) && al_truthy(xavA64CspTokHasP(x, head(xavA64CspTnames(fr)))))) {
          return mapPut(m, head(pr), tn(pr));
        } else if ((pairp(fr) && al_eq(head(fr), sym("k")) && al_equal(x, fr))) {
          return mapPut(m, head(pr), tn(pr));
        } else if ((pairp(fr) && al_eq(head(fr), sym("c")) && al_truthy(xavA64CspGcSafeP(x, tail(fr))))) {
          return mapPut(m, head(pr), tn(pr));
        } else if ((pairp(fr) && al_eq(head(fr), sym("c0")) && al_truthy(xavA64CspTag0P(x, tail(fr))))) {
          return mapPut(m, head(pr), tn(pr));
        } else if ((pairp(fr) && al_eq(head(fr), sym("cf")) && al_truthy(xavA64CspFxkP(x, tail(fr))))) {
          return mapPut(m, head(pr), tn(pr));
        } else if ((pairp(fr) && al_eq(head(fr), sym("sel")) && al_truthy(xavA64CspSelMatchP(x, tail(fr), gcs)))) {
          return mapPut(m, head(pr), tn(pr));
        } else {
          return m;
        }
      }),
      new Map(),
      pairs
    );
    const ph = al_map_fold(((m, k, x) => {
      return mapPut(m, x, true);
    }), new Map(), hits);
    const ent = xavListFold(
      ((acc, pr) => {
        const fr = (al_truthy(fixnump(head(pr))) ? head(tail(pr)) : head(pr));
        const to_2 = (al_truthy(fixnump(head(pr))) ? tail(tail(pr)) : tail(pr));
        const fn = xavA64CspTnames(fr);
        if (((!al_truthy(fixnump(head(pr)))) &&
          pairp(fr) &&
          al_truthy(member(head(fr), [sym("e"), sym("k")])))) {
          const tm = al_at(acc, 1n);
          const t1 = (
            (tm.has(fr) && pairp(to_2) && stringp(tail(to_2)))
              ? xavA64CspTokAdd((tm.get(fr) ?? null), tail(to_2))
              : to_2
          );
          return [al_at(acc, 0n), mapPut(tm, fr, t1), al_at(acc, 2n)];
        } else if ((fn === null)) {
          return [
            al_at(acc, 0n),
            al_at(acc, 1n),
            (pairp(to_2) ? mapPut(al_at(acc, 2n), tail(to_2), true) : al_at(acc, 2n))
          ];
        } else if ((al_truthy(fixnump(head(pr))) && ph.has(tail(to_2)))) {
          return [al_at(acc, 0n), al_at(acc, 1n), mapPut(al_at(acc, 2n), tail(to_2), true)];
        } else {
          return [
            mapPut(al_at(acc, 0n), head(fn), xavA64CspSins(al_map_get_or(al_at(acc, 0n), head(fn), null), tail(to_2))),
            al_at(acc, 1n),
            mapPut(al_at(acc, 2n), tail(to_2), true)
          ];
        }
      }),
      [new Map(), new Map(), new Map()],
      pairs
    );
    const rn = ((x) => {
      return xavA64CspRenTok(x, al_at(ent, 0n), al_at(ent, 1n), al_at(ent, 2n), gcs);
    });
    const s1 = mapPut(xavA64CspStMapRegs(st, 0n, rn), 64n, al_map_fold(((m, k, t1) => {
      return mapPut(m, k, rn(t1));
    }), new Map(), al_at(st, 64n)));
    return al_map_fold(((s2, k, nm) => {
      if ((k >= 0n)) {
        return mapPut(s2, k, xavA64CspTokAdd(al_at(s2, k), nm));
      } else {
        return mapPut(s2, 64n, mapPut(al_at(s2, 64n), k, xavA64CspTokAdd(al_map_get_or(al_at(s2, 64n), k, sym("unk")), nm)));
      }
    }), s1, hits);
  }
}

/**
 * Token `x` renamed (xav-a64-csp-rename): a replaced entry token, or a value token without the redefined names `tos`
 * and with every name `gm` maps one of its names to (preserving `fxk`/`gcok` if the last name of a GC-safe word is
 * dropped); any other token unchanged.
 */
// local
/** @param {ReadonlyMap<unknown, unknown>} gm @param {ReadonlyMap<unknown, unknown>} tm @param {ReadonlyMap<unknown, unknown>} tos @param {ReadonlyMap<unknown, unknown>} gcs @returns {unknown} */
function xavA64CspRenTok(x, gm, tm, tos, gcs) {
  const ns = xavA64CspTnames(x);
  if ((pairp(x) && tm.has(x))) {
    return (tm.get(x) ?? null);
  } else if ((ns === null)) {
    return x;
  } else {
    const r = xavA64CspTmk(head(x), xavListFold(
      ((acc, nm) => {
        return append(al_map_get_or(gm, nm, null), (tos.has(nm) ? acc : cons(nm, acc)));
      }),
      null,
      ns
    ));
    if (((!(al_eq(r, sym("unk")))) &&
      ((!(al_truthy(xavA64CspDpJoinP(x, gcs)))) || al_truthy(xavA64CspDpJoinP(r, gcs))))) {
      return r;
    } else if (al_truthy(xavA64CspTag0P(x, gcs))) {
      return sym("tag0");
    } else if (al_truthy(xavA64CspFxkP(x, gcs))) {
      return sym("fxk");
    } else if (al_truthy(xavA64CspGcSafeP(x, gcs))) {
      return sym("gcok");
    } else {
      return sym("unk");
    }
  }
}

/** Token `x` with the name `nm` added (a weak token of `nm` when `x` names no value). */
// local
/** @returns {unknown} */
function xavA64CspTokAdd(x, nm) {
  if (pairp(xavA64CspTnames(x))) {
    return xavA64CspTmk(head(x), cons(nm, xavA64CspTnames(x)));
  } else {
    return cons(sym("w"), nm);
  }
}

/** `st` with every register token [r, 64) mapped through `f`, skipping vector copy when unchanged. */
// local
/** @param {readonly unknown[]} st @param {bigint} r @param {((a0: unknown) => unknown)} f @returns {readonly unknown[]} */
function xavA64CspStMapRegs(st, r, f) {
  if ((r >= 64n)) {
    return st;
  } else {
    const v = al_at(st, r);
    const nv = f(v);
    return xavA64CspStMapRegs((al_eq(nv, v) ? st : mapPut(st, r, nv)), al_wrap((r + 1n)), f);
  }
}

/** Token of GPR operand `r` (`sp-p`: register 31 is sp, else the zero register). */
// local
/** @param {readonly unknown[]} st @param {unknown} r @param {boolean} spP @returns {unknown} */
function xavA64CspGtok(st, r, spP) {
  if ((!al_truthy(fixnump(r)))) {
    return sym("unk");
  } else if ((r === 31n)) {
    if (al_truthy(spP)) {
      return al_at(st, 31n);
    } else {
      return cons(sym("k"), 0n);
    }
  } else if ((r < 0n)) {
    return sym("unk");
  } else {
    return al_at(st, r);
  }
}

/** `st` with GPR `r` set to `x` (writes to register 31 as the zero register are dropped). */
// local
/** @param {readonly unknown[]} st @param {unknown} r @param {unknown} x @returns {readonly unknown[]} */
function xavA64CspGset(st, r, x) {
  if ((al_truthy(fixnump(r)) && (r >= 0n) && (r < 31n))) {
    return mapPut(st, r, x);
  } else {
    return st;
  }
}

/**
 * Token of `a + k` for a token `a`: frame addresses and constants offset exactly, `fpu` stays, tag-000 words plus a
 * multiple of 8 stay `tag0`, others become fresh.
 */
// local
/** @param {bigint} k @param {unknown} fresh @returns {unknown} */
function xavA64CspTadd(a, k, fresh) {
  if ((pairp(a) && al_eq(head(a), sym("f")))) {
    return cons(sym("f"), al_wrap((tail(a) + k)));
  } else if (al_eq(a, sym("fpu"))) {
    return sym("fpu");
  } else if ((pairp(a) && al_eq(head(a), sym("tc")))) {
    return cons(sym("tc"), al_wrap((tail(a) + k)));
  } else if (al_eq(a, sym("tcu"))) {
    return sym("tcu");
  } else if ((pairp(a) && al_eq(head(a), sym("k")))) {
    return cons(sym("k"), al_wrap((tail(a) + k)));
  } else if ((al_eq(a, sym("tag0")) && ((k & 7n) === 0n))) {
    return sym("tag0");
  } else {
    return fresh;
  }
}

/**
 * Token of a register add / subtract of tokens `a` and `b`: frame/TC address plus constant exact, any other mix with a
 * frame/TC address `fpu`/`tcu`, two constants folded, two tag-000 words stay `tag0`, anything else fresh.
 */
// local
/** @param {boolean} subP @param {unknown} fresh @param {ReadonlyMap<unknown, unknown>} gcs @returns {unknown} */
function xavA64CspTaddR(a, b, subP, fresh, gcs) {
  const kc = ((x) => {
    return (pairp(x) && al_eq(head(x), sym("k")));
  });
  if ((al_truthy(kc(b)) && (!al_truthy(kc(a))))) {
    return xavA64CspTadd(a, (al_truthy(subP) ? al_wrap((0n - tail(b))) : tail(b)), (al_truthy(xavA64CspFrameTokP(a)) ? sym("fpu") : (al_truthy(xavA64CspTcTokP(a)) ? sym("tcu") : fresh)));
  } else if ((al_truthy(kc(a)) &&
    (!al_truthy(subP)) &&
    (al_truthy(xavA64CspFrameTokP(b)) || al_truthy(xavA64CspTcTokP(b))))) {
    return xavA64CspTadd(b, tail(a), (al_truthy(xavA64CspFrameTokP(b)) ? sym("fpu") : sym("tcu")));
  } else if ((al_truthy(kc(a)) && al_truthy(kc(b)))) {
    return cons(sym("k"), (al_truthy(subP) ? al_wrap((tail(a) - tail(b))) : al_wrap((tail(a) + tail(b)))));
  } else if ((al_truthy(xavA64CspFrameTokP(a)) || al_truthy(xavA64CspFrameTokP(b)))) {
    return sym("fpu");
  } else if ((al_truthy(xavA64CspTcTokP(a)) || al_truthy(xavA64CspTcTokP(b)))) {
    return sym("tcu");
  } else if ((al_truthy(xavA64CspTag0P(a, gcs)) && al_truthy(xavA64CspTag0P(b, gcs)))) {
    return sym("tag0");
  } else {
    return fresh;
  }
}

/**
 * State after a fresh write of every GPR of mask `wm` and FP register of mask `fm` by instruction `j`, fresh tokens
 * becoming `fpu`/`tcu` when a source operand (`src` GPR mask) is a frame/TC address or `(dp . j)` when `dp-p` holds.
 */
// local
/** @param {readonly unknown[]} st @param {bigint} wm @param {bigint} fm @param {bigint} j @param {bigint} src @param {boolean} dpP @returns {readonly unknown[]} */
function xavA64CspWriteFresh(st, wm, fm, j, src, dpP) {
  const x = (al_truthy(xavA64CspMaskFrameP(st, src, 0n)) ? sym("fpu") : (al_truthy(xavA64CspMaskTcP(st, src, 0n)) ? sym("tcu") : (al_truthy(dpP) ? cons(sym("dp"), j) : cons(sym("i"), j))));
  return xavA64CspFreshLoop(xavA64CspFreshLoop(st, wm, 0n, 31n, 0n, x), fm, 0n, 32n, 32n, (al_truthy(dpP) ? cons(sym("dp"), j) : cons(sym("i"), j)));
}

/** True when a GPR of mask `m` (from `r`) holds a frame address token. */
// local
/** @param {readonly unknown[]} st @param {bigint} m @param {bigint} r @returns {boolean} */
function xavA64CspMaskFrameP(st, m, r) {
  if ((r >= 31n)) {
    return null;
  } else if (((!((m & xavBit(r)) === 0n)) && al_truthy(xavA64CspFrameTokP(al_at(st, r))))) {
    return true;
  } else {
    return xavA64CspMaskFrameP(st, m, al_wrap((r + 1n)));
  }
}

/**
 * `st` with slot `base + r` set to `x` for every bit `r < lim` of mask `m` (a fresh `(i . J)` / `(dp . J)` made
 * distinct per slot, `(tag . 64 J + slot)`, since the written registers hold different words).
 */
// local
/** @param {readonly unknown[]} st @param {bigint} m @param {bigint} r @param {bigint} lim @param {bigint} base @returns {readonly unknown[]} */
function xavA64CspFreshLoop(st, m, r, lim, base, x) {
  if (((r >= lim) || (m === 0n))) {
    return st;
  } else if (((m & xavBit(r)) === 0n)) {
    return xavA64CspFreshLoop(st, m, al_wrap((r + 1n)), lim, base, x);
  } else {
    return xavA64CspFreshLoop(mapPut(st, al_wrap((base + r)), (
      (pairp(x) && (al_eq(head(x), sym("i")) || al_eq(head(x), sym("dp"))))
        ? cons(head(x), al_wrap((al_wrap((tail(x) * 64n)) + al_wrap((base + r)))))
        : x
    )), al_wrap((m - xavBit(r))), al_wrap((r + 1n)), lim, base, x);
  }
}

/**
 * Frame word map `fm` after a store of bytes [lo, hi): every overlapped word dropped, then the aligned 8-byte words
 * of `ws` (`(off . token)`) written.
 */
// local
/** @param {ReadonlyMap<unknown, unknown>} fm @param {bigint} lo @param {bigint} hi @param {readonly unknown[]} ws @returns {ReadonlyMap<unknown, unknown>} */
function xavA64CspFmStore(fm, lo, hi, ws) {
  const m1 = (
    (al_len(fm) < al_wrap((hi - lo)))
      ? al_map_fold(((m, k, t1) => {
        if (((k < hi) && (al_wrap((k + 8n)) > lo))) {
          return m;
        } else {
          return mapPut(m, k, t1);
        }
      }), new Map(), fm)
      : xavA64CspFmDel(fm, al_wrap((lo - 7n)), hi)
  );
  return xavListFold(
    ((m, w) => {
      return mapPut(m, head(w), tail(w));
    }),
    m1,
    ws
  );
}

/** `m` without the word keys [k, hi) (the words a store of [k + 7, hi) overlaps). */
// local
/** @param {ReadonlyMap<unknown, unknown>} m @param {bigint} k @param {bigint} hi @returns {ReadonlyMap<unknown, unknown>} */
function xavA64CspFmDel(m, k, hi) {
  if ((k >= hi)) {
    return m;
  } else {
    return xavA64CspFmDel((m.has(k) ? mapDel(m, k) : m), al_wrap((k + 1n)), hi);
  }
}

/**
 * State after store `ins` at `j` through a frame base of offset `o` (its span from xav-a64-csp-store-span): 8-byte X
 * and D words take their source tokens, nil-vector Q words the vector's constant, partial and other words fresh.
 */
// local
/** @param {readonly unknown[]} st @param {readonly unknown[]} ins @param {bigint} j @param {bigint} o @param {readonly unknown[]} cx @returns {readonly unknown[]} */
function xavA64CspStepStore(st, ins, j, o, cx) {
  const sp = xavA64CspStoreSpan(ins);
  const lo = al_wrap((o + head(tail(sp))));
  const hi = al_wrap((o + tail(tail(sp))));
  const op = head(ins);
  const fr = cons(sym("i"), al_wrap((al_wrap((j * 64n)) + 62n)));
  const ws = (() => {
    switch (op) {
      case sym("stur-x"):
      case sym("str-x"):
      {
        return [cons(lo, xavA64CspGtok(st, xavI1(ins), null))];
      }
      case sym("stur-d"):
      case sym("str-d"):
      {
        return [cons(lo, al_at(st, al_wrap((32n + xavI1(ins)))))];
      }
      case sym("stp-off"):
      {
        return [
          cons(lo, xavA64CspGtok(st, xavI1(ins), null)),
          cons(al_wrap((lo + 8n)), xavA64CspGtok(st, xavI2(ins), null))
        ];
      }
      case sym("stp-d-off"):
      {
        return [
          cons(lo, al_at(st, al_wrap((32n + xavI1(ins))))),
          cons(al_wrap((lo + 8n)), al_at(st, al_wrap((32n + xavI2(ins)))))
        ];
      }
      case sym("stur-q"):
      case sym("str-q"):
      {
        const q = xavA64CspQtok(al_at(st, al_wrap((32n + xavI1(ins)))), fr, al_at(cx, 2n), al_at(cx, 6n));
        return [cons(lo, q), cons(al_wrap((lo + 8n)), q)];
      }
      case sym("stp-q-off"):
      {
        const q1 = xavA64CspQtok(al_at(st, al_wrap((32n + xavI1(ins)))), fr, al_at(cx, 2n), al_at(cx, 6n));
        const q2 = xavA64CspQtok(al_at(st, al_wrap((32n + xavI2(ins)))), fr, al_at(cx, 2n), al_at(cx, 6n));
        return [
          cons(lo, q1),
          cons(al_wrap((lo + 8n)), q1),
          cons(al_wrap((lo + 16n)), q2),
          cons(al_wrap((lo + 24n)), q2)
        ];
      }
      default:
      {
        return xavA64CspFreshWords(lo, hi, fr);
      }
    }
  })();
  return mapPut(st, 64n, xavA64CspFmStore(al_at(st, 64n), lo, hi, ws));
}

/** Fresh tokens for the aligned words of a partial store of [lo, hi) that lie fully inside it (none for a sub-word). */
// local
/** @param {bigint} lo @param {bigint} hi @returns {readonly unknown[]} */
function xavA64CspFreshWords(lo, hi, fr) {
  if ((((al_wrap((0n - lo)) & 7n) === 0n) && (al_wrap((hi - lo)) >= 8n))) {
    return [cons(lo, fr)];
  } else {
    return null;
  }
}

/**
 * State after a call at `j`: the result registers `x0 .. x(g-1)` and `d0 .. d(f-1)` fresh, every other caller-saved
 * register (`x0..x18`, `x30`, `d0..d7`, `d16..d31`) clobbered; at a safepoint (`sp-p`) every `val` token outside the
 * root registers and the GC footprint (`nn` slots) turns stale.
 */
// local
/** @param {readonly unknown[]} st @param {bigint} j @param {bigint} g @param {bigint} f @param {boolean} spP @param {unknown} vt @param {bigint} nn @param {ReadonlyMap<unknown, unknown>} raw @returns {readonly unknown[]} */
function xavA64CspStepCall(st, j, g, f, spP, vt, nn, raw) {
  const s1 = xavA64CspClobRange(st, 0n, 19n, g, j);
  const s2a = mapPut(xavA64CspClobRange(xavA64CspClobRange(s1, 32n, 40n, al_wrap((32n + f)), j), 48n, 64n, 0n, j), 30n, sym("clob"));
  const td = ((al_truthy(spP) && mapp(vt)) ? sym("stale") : sym("clob"));
  const s2 = mapPut(s2a, 64n, mapPut(al_map_fold(((m, k, t1) => {
    return mapPut(m, k, ((k >= 1000000n) ? td : t1));
  }), new Map(), al_at(s2a, 64n)), 1000000n, td));
  if ((al_truthy(spP) && mapp(vt))) {
    return xavA64CspStale(s2, vt, nn, raw);
  } else {
    return s2;
  }
}

/**
 * `st` with slots [r, e) clobbered, except the slots below `keep`, which become fresh results of `j` (one distinct
 * token per result register).
 */
// local
/** @param {readonly unknown[]} st @param {bigint} r @param {bigint} e @param {bigint} keep @param {bigint} j @returns {readonly unknown[]} */
function xavA64CspClobRange(st, r, e, keep, j) {
  if ((r >= e)) {
    return st;
  } else {
    return xavA64CspClobRange(mapPut(st, r, ((r < keep) ? cons(sym("i"), al_wrap((al_wrap((j * 64n)) + r))) : sym("clob"))), al_wrap((r + 1n)), e, keep, j);
  }
}

/**
 * True for a value token naming a value whose AIR type (`vt`) is `val`, unless a name of it is in `raw` (an identity
 * class only raw members of which, `l.val.bits` copies, live across the call, or a pointer-free one: the token's bits,
 * which all its names share, stay a raw word).
 */
// local
/** @param {ReadonlyMap<unknown, unknown>} vt @param {ReadonlyMap<unknown, unknown>} raw @returns {boolean} */
function xavA64CspValTokP(x, vt, raw) {
  return (
    (!(pairp(x) && al_eq(head(x), sym("f0"))))
      ? xavListFold(
        ((acc, nm) => {
          return (
            al_truthy(acc)
              ? acc
              : (al_equal(al_map_get_or(vt, nm, "val"), "val") && al_bool((!raw.has(nm))))
          );
        }),
        null,
        xavA64CspTnames(x)
      )
      : null
  );
}

/**
 * Safepoint invalidation: `val` tokens and GC-safe words of unknown value (`gcok`, a `val` a join lost the name of) in
 * `x23..x25`, FP registers and frame words outside the GC footprint become `stale` (the collector moves the object and
 * updates only roots and GC slots); reading a stale word is rejected like a clobbered one (xav-a64-csp-clob-read-err).
 */
// local
/** @param {readonly unknown[]} st @param {ReadonlyMap<unknown, unknown>} vt @param {bigint} nn @param {ReadonlyMap<unknown, unknown>} raw @returns {readonly unknown[]} */
function xavA64CspStale(st, vt, nn, raw) {
  const s1 = xavA64CspStaleRegs(st, vt, 23n, 26n, raw);
  const s2 = xavA64CspStaleDpRegs(xavA64CspStaleRegs(s1, vt, 32n, 64n, raw), 19n, 23n);
  return mapPut(s2, 64n, al_map_fold(((m, k, t1) => {
    return mapPut(m, k, (
      (al_truthy(xavA64CspStaleTokP(t1, vt, raw)) &&
        (!(al_truthy(xavA64CspInFpP(k, nn)))) &&
        (k < 1000000n))
        ? sym("stale")
        : t1
    ));
  }), new Map(), al_at(s2, 64n)));
}

/** `st` with the `val`, `gcok`, and entry-root tokens of slots [r, e) stale. */
// local
/** @param {readonly unknown[]} st @param {ReadonlyMap<unknown, unknown>} vt @param {bigint} r @param {bigint} e @param {ReadonlyMap<unknown, unknown>} raw @returns {readonly unknown[]} */
function xavA64CspStaleRegs(st, vt, r, e, raw) {
  if ((r >= e)) {
    return st;
  } else if (al_truthy(xavA64CspStaleTokP(al_at(st, r), vt, raw))) {
    return xavA64CspStaleRegs(mapPut(st, r, sym("stale")), vt, al_wrap((r + 1n)), e, raw);
  } else {
    return xavA64CspStaleRegs(st, vt, al_wrap((r + 1n)), e, raw);
  }
}

/** Step `csinc`/`csinv` in A-CSP using either an explicit `(k . C)` token or exact machine-computed `kmap` entry (slot 66). */
// local
/** @param {string} op @param {readonly unknown[]} st @param {readonly unknown[]} ins @param {unknown} d @param {bigint} j @param {readonly unknown[]} cx @returns {readonly unknown[]} */
function xavA64CspStepCsop(op, st, ins, d, j, cx) {
  const a = xavA64CspGtok(st, xavI2(ins), null);
  const r2 = xavI3(ins);
  const b = xavA64CspGtok(st, r2, null);
  const kb = ((pairp(b) && al_eq(head(b), sym("k")) && al_truthy(fixnump(tail(b)))) ? tail(b) : ((al_truthy(fixnump(r2)) && (r2 >= 0n) && (r2 < 31n) && (al_at(st, 66n)).has(r2)) ? ((al_at(st, 66n)).get(r2) ?? null) : null));
  if ((al_truthy(fixnump(kb)) && (kb >= -140737488355328n) && (kb < 140737488355327n))) {
    return xavA64CspGset(st, d, xavA64CspCselTok(
      a,
      cons(sym("k"), (al_eq(op, sym("csinc")) ? al_wrap((kb + 1n)) : (kb ^ -1n))),
      al_at(cx, 6n)
    ));
  } else {
    return xavA64CspStepMem(st, ins, j, cx);
  }
}

/**
 * State after instruction `ins` at `j` (`cx` = `(vec defs calls vt nn names raw)`: def anchors `j -> ((name . slot)
 * ...)`, call facts `j -> (g f sp-p)`, fresh-word names of xav-a64-csp-move-names, the raw roots of each safepoint call,
 * xav-a64-csp-raw-roots), before its def anchors are applied (xav-a64-csp-step).
 */
// local
/** @param {readonly unknown[]} st @param {readonly unknown[]} ins @param {bigint} j @param {readonly unknown[]} cx @returns {readonly unknown[]} */
function xavA64CspStepRaw(st, ins, j, cx) {
  const op = head(ins);
  const d = xavI1(ins);
  const fr = cons(sym("i"), al_wrap((al_wrap((j * 64n)) + 63n)));
  switch (op) {
    case sym("lbl"):
    {
      if ((al_at(cx, 2n) === null)) {
        return st;
      } else {
        return mapPut(mapPut(st, 16n, sym("clob")), 17n, sym("clob"));
      }
    }
    case sym("mov-rr"):
    {
      if ((al_equal(d, 29n) && al_equal(xavI2(ins), 31n))) {
        return mapPut(mapPut(st, 29n, cons(sym("f"), 0n)), 31n, cons(sym("f"), 0n));
      } else if (al_equal(d, 31n)) {
        return mapPut(st, 31n, xavA64CspGtok(st, xavI2(ins), true));
      } else {
        return xavA64CspGset(st, d, xavA64CspGtok(st, xavI2(ins), true));
      }
    }
    case sym("add-i"):
    case sym("sub-i"):
    case sym("add-i12"):
    case sym("sub-i12"):
    case sym("adds-i"):
    case sym("subs-i"):
    {
      const k = (
        al_truthy(member(op, [sym("add-i12"), sym("sub-i12")]))
          ? al_wrap((xavI3(ins) * 4096n))
          : xavI3(ins)
      );
      const src = xavA64CspGtok(st, xavI2(ins), true);
      const x0 = xavA64CspTadd(src, (al_truthy(member(op, [sym("sub-i"), sym("sub-i12"), sym("subs-i")])) ? al_wrap((0n - k)) : k), fr);
      const x = ((al_equal(x0, fr) && ((k & 7n) === 0n) && al_truthy(xavA64CspTag0P(src, al_at(cx, 6n)))) ? sym("tag0") : ((al_equal(x0, fr) && al_truthy(xavA64CspPtrSrcP(src, al_at(cx, 2n), al_at(cx, 6n)))) ? cons(sym("dp"), tail(fr)) : x0));
      if (al_equal(d, 31n)) {
        return mapPut(st, 31n, x);
      } else {
        return xavA64CspGset(st, d, x);
      }
    }
    case sym("add-r"):
    case sym("sub-r"):
    case sym("adds-r"):
    case sym("subs-r"):
    {
      const a = xavA64CspGtok(st, xavI2(ins), null);
      const b = xavA64CspGtok(st, xavI3(ins), null);
      const x0 = xavA64CspTaddR(a, b, member(op, [sym("sub-r"), sym("subs-r")]), fr, al_at(cx, 6n));
      const x = (
        (al_equal(x0, fr) &&
          (al_truthy(xavA64CspPtrSrcP(a, al_at(cx, 2n), al_at(cx, 6n))) ||
            al_truthy(xavA64CspPtrSrcP(b, al_at(cx, 2n), al_at(cx, 6n)))))
          ? cons(sym("dp"), tail(fr))
          : x0
      );
      return xavA64CspGset(st, d, x);
    }
    case sym("mul"):
    {
      const a = xavA64CspGtok(st, xavI2(ins), null);
      const b = xavA64CspGtok(st, xavI3(ins), null);
      if (((!al_truthy(xavA64CspFrameTokP(a))) &&
        (!al_truthy(xavA64CspFrameTokP(b))) &&
        (!al_truthy(xavA64CspTcTokP(a))) &&
        (!al_truthy(xavA64CspTcTokP(b))) &&
        (!(al_truthy(xavA64CspPtrSrcP(a, al_at(cx, 2n), al_at(cx, 6n))))) &&
        (!(al_truthy(xavA64CspPtrSrcP(b, al_at(cx, 2n), al_at(cx, 6n))))) &&
        (al_truthy(xavA64CspTag0P(a, al_at(cx, 6n))) || al_truthy(xavA64CspTag0P(b, al_at(cx, 6n)))))) {
        return xavA64CspGset(st, d, sym("tag0"));
      } else {
        return xavA64CspStepMem(st, ins, j, cx);
      }
    }
    case sym("adr-ldr-x"):
    {
      const sym_2 = xavI2(ins);
      if (al_equal(sym_2, "rt_val_t")) {
        return xavA64CspGset(st, d, cons(sym("k"), 15n));
      } else if ((stringp(sym_2) &&
        (al_equal(sym_2, "rt_val_empty_str") ||
          al_truthy(xavStrStartsWithP(sym_2, "xsym_")) ||
          al_truthy(xavStrStartsWithP(sym_2, "xq_")) ||
          al_truthy(xavStrStartsWithP(sym_2, "xbig_"))))) {
        return xavA64CspGset(st, d, sym("gcok"));
      } else {
        return xavA64CspStepMem(st, ins, j, cx);
      }
    }
    case sym("adr-lbl-add"):
    {
      const sym_2 = xavI2(ins);
      if ((stringp(sym_2) && al_truthy(xavStrStartsWithP(sym_2, "xstr_")) && al_equal(xavI3(ins), 2n))) {
        return xavA64CspGset(st, d, sym("gcok"));
      } else {
        return xavA64CspStepMem(st, ins, j, cx);
      }
    }
    case sym("movz"):
    {
      return xavA64CspGset(st, d, cons(sym("k"), al_wrap((xavI2(ins) << (al_wrap((16n * xavI3(ins))) & 63n)))));
    }
    case sym("movn"):
    {
      return xavA64CspGset(st, d, cons(sym("k"), al_wrap((-1n - al_wrap((xavI2(ins) << (al_wrap((16n * xavI3(ins))) & 63n)))))));
    }
    case sym("ubfm"):
    {
      const c = xavA64CspGtok(st, xavI2(ins), null);
      if (((!al_truthy(xavA64CspFrameTokP(c))) &&
        (!al_truthy(xavA64CspTcTokP(c))) &&
        (!(al_truthy(xavA64CspPtrSrcP(c, al_at(cx, 2n), al_at(cx, 6n))))) &&
        al_truthy(fixnump(xavI3(ins))) &&
        al_truthy(fixnump(xavI4(ins))) &&
        (xavI3(ins) >= 1n) &&
        (xavI3(ins) <= 61n) &&
        (xavI4(ins) >= 0n) &&
        (xavI4(ins) < xavI3(ins)))) {
        return xavA64CspGset(st, d, sym("tag0"));
      } else {
        return xavA64CspStepMem(st, ins, j, cx);
      }
    }
    case sym("csel"):
    {
      return xavA64CspGset(st, d, xavA64CspCselTok(
        xavA64CspGtok(st, xavI2(ins), null),
        xavA64CspGtok(st, xavI3(ins), null),
        al_at(cx, 6n)
      ));
    }
    case sym("csneg"):
    {
      const a = xavA64CspGtok(st, xavI2(ins), null);
      const b = xavA64CspGtok(st, xavI3(ins), null);
      if (((!al_truthy(xavA64CspFrameTokP(b))) &&
        (!al_truthy(xavA64CspTcTokP(b))) &&
        (!(al_truthy(xavA64CspPtrSrcP(b, al_at(cx, 2n), al_at(cx, 6n))))) &&
        al_truthy(xavA64CspTag0P(b, al_at(cx, 6n))))) {
        return xavA64CspGset(st, d, xavA64CspCselTok(a, sym("tag0"), al_at(cx, 6n)));
      } else {
        return xavA64CspStepMem(st, ins, j, cx);
      }
    }
    case sym("csinc"):
    case sym("csinv"):
    {
      return xavA64CspStepCsop(op, st, ins, d, j, cx);
    }
    case sym("orr-r-lsl"):
    case sym("add-r-lsl"):
    case sym("sub-r-lsl"):
    case sym("eor-r-lsl"):
    case sym("and-r-lsl"):
    {
      const a = xavA64CspGtok(st, xavI2(ins), null);
      const b = xavA64CspGtok(st, xavI3(ins), null);
      const sh = xavI4(ins);
      if (((!al_truthy(xavA64CspFrameTokP(a))) &&
        (!al_truthy(xavA64CspFrameTokP(b))) &&
        (!al_truthy(xavA64CspTcTokP(a))) &&
        (!al_truthy(xavA64CspTcTokP(b))) &&
        (!(al_truthy(xavA64CspPtrSrcP(a, al_at(cx, 2n), al_at(cx, 6n))))) &&
        (!(al_truthy(xavA64CspPtrSrcP(b, al_at(cx, 2n), al_at(cx, 6n))))) &&
        al_truthy(fixnump(sh)) &&
        (sh >= 0n) &&
        (sh < 64n))) {
        if (((al_eq(op, sym("add-r-lsl")) || al_eq(op, sym("sub-r-lsl"))) &&
          pairp(a) &&
          al_eq(head(a), sym("k")) &&
          pairp(b) &&
          al_eq(head(b), sym("k")) &&
          (sh < 60n))) {
          return xavA64CspGset(st, d, cons(
            sym("k"),
            (
              al_eq(op, sym("add-r-lsl"))
                ? al_wrap((tail(a) + al_wrap((tail(b) << (sh & 63n)))))
                : al_wrap((tail(a) - al_wrap((tail(b) << (sh & 63n)))))
            )
          ));
        } else if ((((sh >= 3n) || al_truthy(xavA64CspTag0P(b, al_at(cx, 6n)))) &&
          (al_eq(op, sym("and-r-lsl")) || al_truthy(xavA64CspTag0P(a, al_at(cx, 6n)))))) {
          return xavA64CspGset(st, d, sym("tag0"));
        } else {
          return xavA64CspStepMem(st, ins, j, cx);
        }
      } else {
        return xavA64CspStepMem(st, ins, j, cx);
      }
    }
    case sym("and-bm"):
    case sym("orr-bm"):
    case sym("eor-bm"):
    {
      const c = xavA64CspGtok(st, xavI2(ins), null);
      const m8 = (
        al_truthy(fixnump(xavI3(ins)))
          ? (
            al_truthy(fixnump(xavI4(ins)))
              ? (
                al_bool((xavI3(ins) > 0n)) &&
                (
                  al_bool((xavI3(ins) <= 61n)) &&
                  (al_bool((xavI4(ins) >= 0n)) && al_bool((xavI4(ins) < xavI3(ins))))
                )
              )
              : null
          )
          : null
      );
      if ((al_truthy(m8) &&
        (!al_truthy(xavA64CspFrameTokP(c))) &&
        (!al_truthy(xavA64CspTcTokP(c))) &&
        (!(al_truthy(xavA64CspPtrSrcP(c, al_at(cx, 2n), al_at(cx, 6n))))) &&
        (al_eq(op, sym("and-bm")) || al_truthy(xavA64CspTag0P(c, al_at(cx, 6n)))))) {
        return xavA64CspGset(st, d, sym("tag0"));
      } else if ((pairp(c) &&
        al_eq(head(c), sym("k")) &&
        al_equal(xavI3(ins), 0n) &&
        al_truthy(fixnump(xavI4(ins))) &&
        (xavI4(ins) >= 0n) &&
        (xavI4(ins) < 60n))) {
        const m = al_wrap((al_wrap((1n << (al_wrap((xavI4(ins) + 1n)) & 63n))) - 1n));
        return xavA64CspGset(st, d, cons(
          sym("k"),
          (() => {
            switch (op) {
              case sym("and-bm"):
              {
                return (tail(c) & m);
              }
              case sym("orr-bm"):
              {
                return ((tail(c) & al_wrap((-1n - m))) | m);
              }
              default:
              {
                return (tail(c) ^ m);
              }
            }
          })()
        ));
      } else {
        return xavA64CspStepMem(st, ins, j, cx);
      }
    }
    case sym("and-bm0"):
    case sym("orr-bm0"):
    case sym("eor-bm0"):
    {
      const c = xavA64CspGtok(st, xavI2(ins), null);
      if ((al_truthy(fixnump(xavI3(ins))) &&
        al_truthy(fixnump(xavI4(ins))) &&
        al_truthy(xavA64GcBm0FixP(xavI3(ins), xavI4(ins))) &&
        (!al_truthy(xavA64CspFrameTokP(c))) &&
        (!al_truthy(xavA64CspTcTokP(c))) &&
        (!(al_truthy(xavA64CspPtrSrcP(c, al_at(cx, 2n), al_at(cx, 6n))))) &&
        (al_eq(op, sym("and-bm0")) || al_truthy(xavA64CspTag0P(c, al_at(cx, 6n)))))) {
        return xavA64CspGset(st, d, sym("tag0"));
      } else {
        return xavA64CspStepMem(st, ins, j, cx);
      }
    }
    case sym("orr-r"):
    case sym("eor-r"):
    case sym("and-r"):
    case sym("madd"):
    case sym("msub"):
    case sym("neg-r"):
    case sym("lslv"):
    {
      const s1 = xavA64CspStepTag0(st, ins, d, al_at(cx, 2n), al_at(cx, 6n));
      if ((s1 === null)) {
        return xavA64CspStepMem(st, ins, j, cx);
      } else {
        return s1;
      }
    }
    case sym("movk"):
    {
      const c = xavA64CspGtok(st, d, null);
      return xavA64CspGset(st, d, ((pairp(c) && al_eq(head(c), sym("k"))) ? cons(
        sym("k"),
        (al_wrap((tail(c) - (tail(c) & al_wrap((65535n << (al_wrap((16n * xavI3(ins))) & 63n)))))) | al_wrap((xavI2(ins) << (al_wrap((16n * xavI3(ins))) & 63n))))
      ) : (al_truthy(xavA64CspFrameTokP(c)) ? sym("fpu") : (al_truthy(xavA64CspTcTokP(c)) ? sym("tcu") : (al_truthy(xavA64CspPtrSrcP(c, al_at(cx, 2n), al_at(cx, 6n))) ? cons(sym("dp"), tail(fr)) : fr)))));
    }
    case sym("fmov-dd"):
    case sym("v-mov"):
    {
      return mapPut(st, al_wrap((32n + d)), al_at(st, al_wrap((32n + xavI2(ins)))));
    }
    case sym("fmov-xd"):
    {
      return xavA64CspGset(st, d, al_at(st, al_wrap((32n + xavI2(ins)))));
    }
    case sym("fmov-dx"):
    {
      return mapPut(st, al_wrap((32n + d)), xavA64CspGtok(st, xavI2(ins), null));
    }
    case sym("v-dup-gpr"):
    {
      return mapPut(st, al_wrap((32n + xavI2(ins))), (() => {
        const c = xavA64CspGtok(st, xavI3(ins), null);
        if ((pairp(c) && al_eq(head(c), sym("k")))) {
          return c;
        } else if (al_truthy(xavA64CspFrameTokP(c))) {
          return sym("fpu");
        } else if (al_truthy(xavA64CspTcTokP(c))) {
          return sym("tcu");
        } else if (al_truthy(xavA64CspPtrSrcP(c, al_at(cx, 2n), al_at(cx, 6n)))) {
          return cons(sym("dp"), tail(fr));
        } else {
          return fr;
        }
      })());
    }
    case sym("bl"):
    case sym("blr"):
    {
      const ci = al_map_get_or(al_at(cx, 1n), j, [8n, 8n, true]);
      const s3 = xavA64CspStepCall(st, j, nth(0n, ci), nth(1n, ci), nth(2n, ci), al_at(cx, 2n), al_at(cx, 3n), al_map_get_or(al_at(cx, 5n), j, new Map()));
      if ((al_eq(op, sym("bl")) && stringp(xavI1(ins)) && al_truthy(xavA64GcRtFixRetP(xavI1(ins))))) {
        return mapPut(s3, 0n, sym("tag0"));
      } else if ((al_eq(op, sym("bl")) && al_truthy(xavA64CspRtValRetP(xavI1(ins))))) {
        return mapPut(s3, 0n, sym("gcok"));
      } else {
        return s3;
      }
    }
    case sym("stp-pre"):
    {
      return xavA64CspStepStpPre(st, ins);
    }
    case sym("ldp-post"):
    {
      return xavA64CspStepLdpPost(st, ins, j, cx);
    }
    case sym("add-ext"):
    case sym("sub-ext"):
    {
      if (al_equal(d, 31n)) {
        return mapPut(st, 31n, xavA64CspTaddR(xavA64CspGtok(st, xavI2(ins), true), xavA64CspGtok(st, xavI3(ins), null), al_eq(op, sym("sub-ext")), sym("unk"), al_at(cx, 6n)));
      } else {
        const src = xavA64GprValReadMask(ins);
        return xavA64CspWriteFresh(st, xavA64GprWriteMask(ins), 0n, j, src, xavA64CspMaskPtrP(st, src, 0n, al_at(cx, 2n), al_at(cx, 6n)));
      }
    }
    default:
    {
      return xavA64CspStepMem(st, ins, j, cx);
    }
  }
}

/**
 * Apply one checked `l.select` def anchor `(sl tk)` onto `s` using `s0[sl]` and arm `specs`: accepts a matching `csel`
 * or valid arm copy, clobbers a pure-variable heap-`val` `csel` with a definite wrong operand, and drops non-selects.
 */
// local
/** @param {readonly unknown[]} s @param {readonly unknown[]} s0 @param {bigint} sl @param {readonly unknown[]} specs @param {ReadonlyMap<unknown, unknown>} gcs @returns {readonly unknown[]} */
function xavA64CspApplyLsel(s, s0, sl, tk, src, specs, gcs, nm, killP) {
  const cur = al_at(s0, sl);
  const s1 = xavA64CspKillIf(s, nm, killP, gcs);
  if ((pairp(cur) && al_eq(head(cur), sym("csel")))) {
    if (al_truthy(xavA64CspSelMatchP(cur, specs, gcs))) {
      return mapPut(s1, sl, tk);
    } else if (((!al_truthy(xavA64CspSpecsHasKP(specs))) &&
      (al_truthy(xavA64CspDefWrongSelOpP(nth(1n, cur), specs, gcs)) ||
        al_truthy(xavA64CspDefWrongSelOpP(nth(2n, cur), specs, gcs))))) {
      return mapPut(s1, sl, sym("clob"));
    } else {
      return s1;
    }
  } else if (((!(src === null)) && al_truthy(xavA64CspSelOpOkP(cur, specs, gcs)))) {
    return mapPut(s1, sl, tk);
  } else if (((!al_truthy(xavA64CspSpecsHasKP(specs))) &&
    ((pairp(cur) && al_eq(head(cur), sym("i"))) || al_truthy(xavA64CspDpTokP(cur))))) {
    return mapPut(s1, sl, sym("clob"));
  } else {
    return s1;
  }
}

/**
 * State after instruction `ins` at `j` with its checked def anchors applied: each `(token slot . root-p)` writes the token
 * into the slot (the anchor of an identity-class root first drops the name from every older copy).
 * An anchor on a register move or frame reload (xav-a64-csp-copy-src) also names the copied bits: when the source held a fresh word `(i . J)`, every copy of
 * that word takes the value's token (a pass may compute a value into a scratch register and move it to the RA's
 * register later, keeping a copy); when the source holds another AIR value, the move copies that value and the anchor
 * claim is dropped (conservative: the claimed value is then just not held there).
 * Exact machine-computed constant map `kmap` (GPR 0..30 -> 64-bit constant) after `ins` stepped `st` -> `s0`.
 * Clears every GPR written by `ins` (plus x0..x18/x30 on calls and x16/x17 on labels), then records exact `(k . c)`
 * constants computed by `xav-a64-csp-step-raw` or copied via `mov-rr`.
 */
// local
/** @param {readonly unknown[]} st @param {readonly unknown[]} s0 @param {readonly unknown[]} ins @returns {ReadonlyMap<unknown, unknown>} */
function xavA64CspStepKmap(st, s0, ins) {
  const km0 = al_at(st, 66n);
  const op = head(ins);
  const wm = (al_truthy(member(op, [sym("bl"), sym("blr")])) ? 1074266111n : (al_eq(op, sym("lbl")) ? 196608n : xavA64GprWriteMask(ins)));
  const km1 = (
    ((al_len(km0) === 0n) || (wm === 0n))
      ? km0
      : al_map_fold(((m, r, c) => {
        if ((!((wm & xavBit(r)) === 0n))) {
          return m;
        } else {
          return mapPut(m, r, c);
        }
      }), new Map(), km0)
  );
  const d = xavI1(ins);
  if ((al_truthy(fixnump(d)) &&
    (d >= 0n) &&
    (d < 31n) &&
    (!(al_truthy(member(op, [sym("bl"), sym("blr"), sym("lbl")])))) &&
    (!((wm & xavBit(d)) === 0n)))) {
    const t0 = al_at(s0, d);
    if ((pairp(t0) && al_eq(head(t0), sym("k")) && al_truthy(fixnump(tail(t0))))) {
      return mapPut(km1, d, tail(t0));
    } else if ((al_eq(op, sym("mov-rr")) && al_truthy(fixnump(xavI2(ins))) && km0.has(xavI2(ins)))) {
      return mapPut(km1, d, (km0.get(xavI2(ins)) ?? null));
    } else {
      return km1;
    }
  } else {
    return km1;
  }
}

// local
/** @param {readonly unknown[]} st @param {readonly unknown[]} ins @param {bigint} j @param {readonly unknown[]} cx @returns {readonly unknown[]} */
function xavA64CspStep(st, ins, j, cx) {
  const s0 = xavA64CspStepRaw(st, ins, j, cx);
  const nm = al_map_get_or(al_at(cx, 4n), j, null);
  const s1 = (
    (nm === null)
      ? s0
      : xavListFold(
        ((s, pr) => {
          return xavA64CspSubstTok(xavA64CspKill(s, tail(tail(pr)), al_at(cx, 6n)), head(pr), tail(pr));
        }),
        s0,
        nm
      )
  );
  const s2 = xavListFold(
    ((s, d) => {
      const sl = head(tail(d));
      const src = xavA64CspCopySrc(st, ins, sl);
      const tk = (
        (al_truthy(xavA64CspTag0P(al_at(s0, sl), al_at(cx, 6n))) &&
          pairp(head(d)) &&
          al_truthy(member(head(head(d)), [sym("v"), sym("w")])))
          ? cons(sym("f0"), tail(head(d)))
          : head(d)
      );
      const specs = (
        ((al_len(cx) > 7n) && pairp(head(d)))
          ? al_map_get_or(al_at(cx, 7n), tail(head(d)), null)
          : null
      );
      if ((al_truthy(xavA64CspFrameTokP(al_at(s0, sl))) || al_truthy(xavA64CspTcTokP(al_at(s0, sl))))) {
        return s;
      } else if (pairp(specs)) {
        return xavA64CspApplyLsel(s, s0, sl, tk, src, specs, al_at(cx, 6n), tail(head(d)), tail(tail(d)));
      } else if (pairp(xavA64CspTnames(src))) {
        return s;
      } else if ((pairp(src) && al_eq(head(src), sym("i")))) {
        return xavA64CspSubstTok(mapPut(xavA64CspKillIf(s, tail(head(d)), tail(tail(d)), al_at(cx, 6n)), sl, tk), src, tk);
      } else {
        return mapPut(xavA64CspKillIf(s, tail(head(d)), tail(tail(d)), al_at(cx, 6n)), sl, tk);
      }
    }),
    s1,
    al_map_get_or(al_at(cx, 0n), j, null)
  );
  const km = xavA64CspStepKmap(st, s0, ins);
  if (al_eq(km, al_at(s2, 66n))) {
    return s2;
  } else {
    return mapPut(s2, 66n, km);
  }
}

/**
 * `st` with the value name `nm` dropped from every word (a def anchor of `nm` redefines it: older copies hold an older
 * instance's bits, preserving `fxk`/`gcok` GC-safety when the last name of a GC-safe token is dropped).
 */
// local
/** @param {readonly unknown[]} st @param {ReadonlyMap<unknown, unknown>} gcs @returns {readonly unknown[]} */
function xavA64CspKill(st, nm, gcs) {
  const rn = ((x) => {
    if (al_truthy(xavA64CspTokHasP(x, nm))) {
      const r = xavA64CspTmk(head(x), xavListFold(
        ((a, n) => {
          if (al_equal(n, nm)) {
            return a;
          } else {
            return cons(n, a);
          }
        }),
        null,
        xavA64CspTnames(x)
      ));
      if (((!(al_eq(r, sym("unk")))) &&
        ((!(al_truthy(xavA64CspDpJoinP(x, gcs)))) || al_truthy(xavA64CspDpJoinP(r, gcs))))) {
        return r;
      } else if (al_truthy(xavA64CspTag0P(x, gcs))) {
        return sym("tag0");
      } else if (al_truthy(xavA64CspFxkP(x, gcs))) {
        return sym("fxk");
      } else if (al_truthy(xavA64CspGcSafeP(x, gcs))) {
        return sym("gcok");
      } else {
        return sym("unk");
      }
    } else {
      return x;
    }
  });
  const s1 = xavA64CspStMapRegs(st, 0n, rn);
  const m0 = al_at(s1, 64n);
  const m1 = al_map_fold(((m, k, t1) => {
    const t2 = rn(t1);
    if (al_eq(t2, t1)) {
      return m;
    } else {
      return mapPut(m, k, t2);
    }
  }), m0, m0);
  if (al_eq(m1, m0)) {
    return s1;
  } else {
    return mapPut(s1, 64n, m1);
  }
}

/**
 * `st` with `nm` dropped (xav-a64-csp-kill) when `kill-p` (an anchor of the identity class's root itself; a copy's
 * anchor names the same bits).
 */
// local
/** @param {readonly unknown[]} st @param {ReadonlyMap<unknown, unknown>} gcs @returns {readonly unknown[]} */
function xavA64CspKillIf(st, nm, killP, gcs) {
  if (al_truthy(killP)) {
    return xavA64CspKill(st, nm, gcs);
  } else {
    return st;
  }
}

/** `st` with every word holding token `from` set to `to`. */
// local
/** @param {readonly unknown[]} st @returns {readonly unknown[]} */
function xavA64CspSubstTok(st, from, to_2) {
  const rn = ((x) => {
    if (al_equal(x, from)) {
      return to_2;
    } else {
      return x;
    }
  });
  const s1 = xavA64CspStMapRegs(st, 0n, rn);
  const m0 = al_at(s1, 64n);
  const m1 = al_map_fold(((m, k, t1) => {
    const t2 = rn(t1);
    if (al_eq(t2, t1)) {
      return m;
    } else {
      return mapPut(m, k, t2);
    }
  }), m0, m0);
  if (al_eq(m1, m0)) {
    return s1;
  } else {
    return mapPut(s1, 64n, m1);
  }
}

/**
 * Token a copying instruction `ins` copies in state `st`: the source of a register move, or the frame word of an 8-byte
 * load through a frame address (a reload); nil for any other instruction.
 */
// local
/** @param {readonly unknown[]} st @param {readonly unknown[]} ins @param {bigint} sl @returns {unknown} */
function xavA64CspCopySrc(st, ins, sl) {
  switch (head(ins)) {
    case sym("mov-rr"):
    {
      return xavA64CspGtok(st, xavI2(ins), true);
    }
    case sym("fmov-xd"):
    case sym("fmov-dd"):
    case sym("v-mov"):
    {
      return al_at(st, al_wrap((32n + xavI2(ins))));
    }
    case sym("fmov-dx"):
    {
      return xavA64CspGtok(st, xavI2(ins), null);
    }
    case sym("ldur-x"):
    case sym("ldr-x"):
    case sym("ldur-d"):
    case sym("ldr-d"):
    {
      const b = xavA64CspGtok(st, xavI2(ins), true);
      if ((pairp(b) && al_eq(head(b), sym("f")) && al_truthy(fixnump(xavI3(ins))))) {
        return al_map_get_or(al_at(st, 64n), al_wrap((tail(b) + head(tail(xavA64CspLoadSpan(ins))))), al_at(st, 65n));
      } else {
        return null;
      }
    }
    case sym("ldp-off"):
    {
      const b = xavA64CspGtok(st, xavI3(ins), true);
      if ((pairp(b) && al_eq(head(b), sym("f")) && al_truthy(fixnump(xavI4(ins))))) {
        const lo = al_wrap((tail(b) + head(tail(xavA64CspLoadSpan(ins)))));
        if (al_equal(sl, xavI1(ins))) {
          return al_map_get_or(al_at(st, 64n), lo, al_at(st, 65n));
        } else if (al_equal(sl, xavI2(ins))) {
          return al_map_get_or(al_at(st, 64n), al_wrap((lo + 8n)), al_at(st, 65n));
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

/** True when runtime helper `tgt` always returns a tagged fixnum (`(w & 7) == 0`) in `x0`. */
/** @param {string} tgt @returns {boolean} */
function xavA64GcRtFixRetP(tgt) {
  return (
    al_equal(tgt, "rt_b_len")
      ? true
      : (
        al_equal(tgt, "rt_b_length")
          ? true
          : (
            al_equal(tgt, "rt_b_string_length")
              ? true
              : (
                al_equal(tgt, "rt_b_vec_len")
                  ? true
                  : (
                    al_equal(tgt, "rt_b_u8_vec_len")
                      ? true
                      : (
                        al_equal(tgt, "rt_b_i64_vec_len")
                          ? true
                          : (
                            al_equal(tgt, "rt_b_f64_vec_len")
                              ? true
                              : (
                                al_equal(tgt, "rt_b_i32_vec_len")
                                  ? true
                                  : (
                                    al_equal(tgt, "rt_b_f32_vec_len")
                                      ? true
                                      : (
                                        al_equal(tgt, "rt_b_map_len")
                                          ? true
                                          : (
                                            al_equal(tgt, "rt_b_slice_len")
                                              ? true
                                              : (
                                                al_equal(tgt, "rt_b_strbuf_len")
                                                  ? true
                                                  : (
                                                    al_equal(tgt, "rt_b_u8_vec_ref")
                                                      ? true
                                                      : (
                                                        al_equal(tgt, "rt_b_i32_vec_ref")
                                                          ? true
                                                          : (
                                                            al_equal(tgt, "rt_b_char_code")
                                                              ? true
                                                              : (
                                                                al_equal(tgt, "rt_b_char_code_at")
                                                                  ? true
                                                                  : (
                                                                    al_equal(tgt, "rt_b_bytes_byte")
                                                                      ? true
                                                                      : (
                                                                        al_equal(tgt, "rt_b_bytes_u16_at")
                                                                          ? true
                                                                          : (
                                                                            al_equal(tgt, "rt_b_bytes_u32_at")
                                                                              ? true
                                                                              : (
                                                                                al_equal(tgt, "rt_b_bytes_find_byte")
                                                                                  ? true
                                                                                  : (
                                                                                    al_equal(tgt, "rt_b_bytes_find_byte_in")
                                                                                      ? true
                                                                                      : (
                                                                                        al_equal(tgt, "rt_b_bytes_find_json_special")
                                                                                          ? true
                                                                                          : (
                                                                                            al_equal(tgt, "rt_b_bytes_find_html_special")
                                                                                              ? true
                                                                                              : (
                                                                                                al_equal(tgt, "rt_b_bytes_skip_ws")
                                                                                                  ? true
                                                                                                  : (
                                                                                                    al_equal(tgt, "rt_b_bytes_skip_json_ws")
                                                                                                      ? true
                                                                                                      : (
                                                                                                        al_equal(tgt, "rt_b_bytes_scan_atom")
                                                                                                          ? true
                                                                                                          : (
                                                                                                            al_equal(tgt, "rt_b_bytes_crc32c")
                                                                                                              ? true
                                                                                                              : (
                                                                                                                al_equal(tgt, "rt_b_string_find")
                                                                                                                  ? true
                                                                                                                  : (
                                                                                                                    al_equal(tgt, "rt_b_string_index_of")
                                                                                                                      ? true
                                                                                                                      : (
                                                                                                                        al_equal(tgt, "rt_ext_bytes_len")
                                                                                                                          ? true
                                                                                                                          : (
                                                                                                                            al_equal(tgt, "rt_ext_bytes_u8_at")
                                                                                                                              ? true
                                                                                                                              : (
                                                                                                                                al_equal(tgt, "rt_ext_bytes_u16_at")
                                                                                                                                  ? true
                                                                                                                                  : (
                                                                                                                                    al_equal(tgt, "rt_ext_bytes_u32_at")
                                                                                                                                      ? true
                                                                                                                                      : (
                                                                                                                                        al_equal(tgt, "rt_ext_bytes_crc32c")
                                                                                                                                          ? true
                                                                                                                                          : (
                                                                                                                                            al_equal(tgt, "rt_ext_bytes_cmp_str_range")
                                                                                                                                              ? true
                                                                                                                                              : (
                                                                                                                                                al_equal(tgt, "rt_mut_bytes_len")
                                                                                                                                                  ? true
                                                                                                                                                  : (
                                                                                                                                                    al_equal(tgt, "rt_mut_bytes_u8_at")
                                                                                                                                                      ? true
                                                                                                                                                      : (
                                                                                                                                                        al_equal(tgt, "rt_mut_bytes_u16_at")
                                                                                                                                                          ? true
                                                                                                                                                          : (
                                                                                                                                                            al_equal(tgt, "rt_mut_bytes_u32_at")
                                                                                                                                                              ? true
                                                                                                                                                              : (
                                                                                                                                                                al_equal(tgt, "rt_b_i64_popcnt")
                                                                                                                                                                  ? true
                                                                                                                                                                  : (
                                                                                                                                                                    al_equal(tgt, "rt_b_i64_ctz")
                                                                                                                                                                      ? true
                                                                                                                                                                      : (al_equal(tgt, "rt_b_i64_clz") ? true : xavStrStartsWithP(tgt, "rt_b_fx_"))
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

/** Mark multi-value `call`/`call.u` destinations `dsts[i]` whose lane `i < 8` is set in callee fixnum mask `cm`. */
/** @param {bigint} i @param {bigint} cm @param {XaiStrSet} acc @returns {XaiStrSet} */
function xavA64GcMvCallFix(dsts, i, cm, acc) {
  if (((!pairp(dsts)) || (i >= 8n) || (cm === 0n))) {
    return acc;
  } else {
    const d = head(dsts);
    const dnm = (pairp(d) ? xavAirId(head(d)) : null);
    const dty = ((pairp(d) && pairp(tail(d))) ? xavAirId(nth(1n, d)) : "");
    const hit = (stringp(dnm) && (al_equal(dty, "val") && al_bool((!((cm & xavBit(i)) === 0n)))));
    return xavA64GcMvCallFix(tail(dsts), al_wrap((i + 1n)), cm, (al_truthy(hit) ? mapPut(acc, dnm, true) : acc));
  }
}

/**
 * Scan prologue/preheader `imap[k..lim)` tracking regs/slots holding `rstr` (`sp` set: reg `0..29` or `1000-off` for
 * `[x29+off]`) and regs/slots holding `sat_sub([rstr + 6], slack)` (`lm` map: key -> slack `>= 0`).
 */
// local
/** @param {readonly unknown[]} imap @param {bigint} k @param {bigint} lim @param {XaiIntIntMap} sp @param {XaiIntIntMap} lm @returns {XaiIntIntMap} */
function xavA64BcsScanLen(imap, k, lim, sp, lm) {
  if ((k >= lim)) {
    return lm;
  } else {
    const ins = al_at(imap, k);
    const op = head(ins);
    if ((al_eq(op, sym("ldur-x")) &&
      al_equal(xavI3(ins), 6n) &&
      al_truthy(fixnump(xavI1(ins))) &&
      al_truthy(fixnump(xavI2(ins))) &&
      sp.has(xavI2(ins)))) {
      return xavA64BcsScanLen(imap, al_wrap((k + 1n)), lim, mapDel(sp, xavI1(ins)), mapPut(lm, xavI1(ins), 0n));
    } else if ((al_eq(op, sym("ldur-x")) &&
      al_equal(xavI2(ins), 29n) &&
      al_truthy(fixnump(xavI1(ins))) &&
      al_truthy(fixnump(xavI3(ins))) &&
      (xavI3(ins) < 0n))) {
      const d = xavI1(ins);
      const sk = al_wrap((1000n - xavI3(ins)));
      const sp1 = (sp.has(sk) ? mapPut(sp, d, 1n) : mapDel(sp, d));
      const lm1 = (lm.has(sk) ? mapPut(lm, d, (lm.get(sk) ?? null)) : mapDel(lm, d));
      return xavA64BcsScanLen(imap, al_wrap((k + 1n)), lim, sp1, lm1);
    } else if ((al_eq(op, sym("stur-x")) &&
      al_equal(xavI2(ins), 29n) &&
      al_truthy(fixnump(xavI1(ins))) &&
      al_truthy(fixnump(xavI3(ins))) &&
      (xavI3(ins) < 0n))) {
      const s = xavI1(ins);
      const sk = al_wrap((1000n - xavI3(ins)));
      const sp1 = (sp.has(s) ? mapPut(sp, sk, 1n) : mapDel(sp, sk));
      const lm1 = (lm.has(s) ? mapPut(lm, sk, (lm.get(s) ?? null)) : mapDel(lm, sk));
      return xavA64BcsScanLen(imap, al_wrap((k + 1n)), lim, sp1, lm1);
    } else if ((al_eq(op, sym("ldp-off")) &&
      al_equal(xavI3(ins), 29n) &&
      al_truthy(fixnump(xavI4(ins))) &&
      (xavI4(ins) < 0n))) {
      const r0 = xavI1(ins);
      const r1 = xavI2(ins);
      const o0 = al_wrap((8n * xavI4(ins)));
      const k0 = al_wrap((1000n - o0));
      const k1 = al_wrap((1000n - al_wrap((o0 + 8n))));
      const sp0 = (sp.has(k0) ? mapPut(sp, r0, 1n) : mapDel(sp, r0));
      const sp1 = (sp.has(k1) ? mapPut(sp0, r1, 1n) : mapDel(sp0, r1));
      const lm0 = (lm.has(k0) ? mapPut(lm, r0, (lm.get(k0) ?? null)) : mapDel(lm, r0));
      const lm1 = (lm.has(k1) ? mapPut(lm0, r1, (lm.get(k1) ?? null)) : mapDel(lm0, r1));
      return xavA64BcsScanLen(imap, al_wrap((k + 1n)), lim, sp1, lm1);
    } else if ((al_eq(op, sym("stp-off")) &&
      al_equal(xavI3(ins), 29n) &&
      al_truthy(fixnump(xavI4(ins))) &&
      (xavI4(ins) < 0n))) {
      const r0 = xavI1(ins);
      const r1 = xavI2(ins);
      const o0 = al_wrap((8n * xavI4(ins)));
      const k0 = al_wrap((1000n - o0));
      const k1 = al_wrap((1000n - al_wrap((o0 + 8n))));
      const sp0 = (sp.has(r0) ? mapPut(sp, k0, 1n) : mapDel(sp, k0));
      const sp1 = (sp.has(r1) ? mapPut(sp0, k1, 1n) : mapDel(sp0, k1));
      const lm0 = (lm.has(r0) ? mapPut(lm, k0, (lm.get(r0) ?? null)) : mapDel(lm, k0));
      const lm1 = (lm.has(r1) ? mapPut(lm0, k1, (lm.get(r1) ?? null)) : mapDel(lm0, k1));
      return xavA64BcsScanLen(imap, al_wrap((k + 1n)), lim, sp1, lm1);
    } else if ((al_eq(op, sym("mov-rr")) && al_truthy(fixnump(xavI1(ins))) && al_truthy(fixnump(xavI2(ins))))) {
      const d = xavI1(ins);
      const s = xavI2(ins);
      const sp1 = (sp.has(s) ? mapPut(sp, d, 1n) : mapDel(sp, d));
      const lm1 = (lm.has(s) ? mapPut(lm, d, (lm.get(s) ?? null)) : mapDel(lm, d));
      return xavA64BcsScanLen(imap, al_wrap((k + 1n)), lim, sp1, lm1);
    } else if ((al_eq(op, sym("csel")) &&
      al_equal(xavI3(ins), 31n) &&
      ((al_equal(xavI4(ins), "cs") &&
          (k >= 2n) &&
          al_truthy((() => {
            const i1 = al_at(imap, al_wrap((k - 1n)));
            const i2 = al_at(imap, al_wrap((k - 2n)));
            return (
              al_eq(head(i1), sym("sub-i"))
                ? (
                  al_equal(xavI1(i1), xavI2(ins))
                    ? (
                      al_truthy(fixnump(xavI3(i1)))
                        ? (
                          al_bool((xavI3(i1) > 0n)) &&
                          (
                            al_eq(head(i2), sym("cmp-i")) &&
                            (
                              al_equal(xavI1(i2), xavI2(i1)) &&
                              (al_equal(xavI2(i2), xavI3(i1)) && al_bool(lm.has(xavI2(i1))))
                            )
                          )
                        )
                        : null
                    )
                    : null
                )
                : null
            );
          })())) ||
        (al_equal(xavI4(ins), "ne") &&
          (k >= 4n) &&
          al_truthy((() => {
            const i1 = al_at(imap, al_wrap((k - 1n)));
            const i2 = al_at(imap, al_wrap((k - 2n)));
            const i3 = al_at(imap, al_wrap((k - 3n)));
            const i4 = al_at(imap, al_wrap((k - 4n)));
            return (
              al_eq(head(i1), sym("cmp-i"))
                ? (
                  al_equal(xavI2(i1), 0n)
                    ? (
                      al_eq(head(i3), sym("cset"))
                        ? (
                          al_equal(xavI1(i3), xavI1(i1))
                            ? (
                              al_equal(xavI2(i3), "cs")
                                ? (
                                  al_eq(head(i2), sym("sub-i"))
                                    ? (
                                      al_equal(xavI1(i2), xavI2(ins))
                                        ? (
                                          al_truthy(fixnump(xavI3(i2)))
                                            ? (
                                              al_bool((xavI3(i2) > 0n)) &&
                                              (
                                                al_eq(head(i4), sym("cmp-i")) &&
                                                (
                                                  al_equal(xavI1(i4), xavI2(i2)) &&
                                                  (al_equal(xavI2(i4), xavI3(i2)) && al_bool(lm.has(xavI2(i2))))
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
                )
                : null
            );
          })()))))) {
      const d = xavI1(ins);
      const subi = al_at(imap, (al_equal(xavI4(ins), "cs") ? al_wrap((k - 1n)) : al_wrap((k - 2n))));
      const sl = al_wrap(((lm.get(xavI2(subi)) ?? null) + xavI3(subi)));
      return xavA64BcsScanLen(imap, al_wrap((k + 1n)), lim, mapDel(sp, d), mapPut(lm, d, sl));
    } else if (al_truthy((() => {
      switch (op) {
        case sym("bl"):
        case sym("blr"):
        {
          return true;
        }
        default:
        {
          return null;
        }
      }
    })())) {
      return xavA64BcsScanLen(imap, al_wrap((k + 1n)), lim, xavA64BcsDelCaller(sp, 0n), xavA64BcsDelCaller(lm, 0n));
    } else {
      const wm = xavA64GprWriteMask(ins);
      return xavA64BcsScanLen(imap, al_wrap((k + 1n)), lim, xavA64BcsDelMask(sp, wm, 0n), xavA64BcsDelMask(lm, wm, 0n));
    }
  }
}

/** Delete caller-saved GPR keys `0..18` from `m`. */
// local
/** @param {XaiIntIntMap} m @param {bigint} r @returns {XaiIntIntMap} */
function xavA64BcsDelCaller(m, r) {
  if ((r >= 19n)) {
    return m;
  } else {
    return xavA64BcsDelCaller((m.has(r) ? mapDel(m, r) : m), al_wrap((r + 1n)));
  }
}

/** Delete GPR keys `0..29` set in bitmask `wm` from `m`. */
// local
/** @param {XaiIntIntMap} m @param {bigint} wm @param {bigint} r @returns {XaiIntIntMap} */
function xavA64BcsDelMask(m, wm, r) {
  if (((wm === 0n) || (r >= 30n))) {
    return m;
  } else if ((!((wm & xavBit(r)) === 0n))) {
    return xavA64BcsDelMask((m.has(r) ? mapDel(m, r) : m), wm, al_wrap((r + 1n)));
  } else {
    return xavA64BcsDelMask(m, wm, al_wrap((r + 1n)));
  }
}

/** Scan backward `imap[j..lim)` (stopping on any write to `rlen`, label, or call) for `(ldur-x rlen 29 off)` in `lm`. */
// local
/** @param {readonly unknown[]} imap @param {bigint} j @param {bigint} lim @param {bigint} rlen @param {XaiIntIntMap} lm @returns {bigint} */
function xavA64BcsFindRlenLd(imap, j, lim, rlen, lm) {
  if ((j < lim)) {
    return -1n;
  } else {
    const p = al_at(imap, j);
    const op = head(p);
    if ((al_eq(op, sym("ldur-x")) &&
      al_equal(xavI1(p), rlen) &&
      al_equal(xavI2(p), 29n) &&
      al_truthy(fixnump(xavI3(p))) &&
      (xavI3(p) < 0n) &&
      lm.has(al_wrap((1000n - xavI3(p)))))) {
      return (lm.get(al_wrap((1000n - xavI3(p)))) ?? null);
    } else if (al_truthy((() => {
      switch (op) {
        case sym("lbl"):
        case sym("bl"):
        case sym("blr"):
        case sym("b"):
        case sym("b-far"):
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
    })())) {
      return -1n;
    } else if ((!((xavA64GprWriteMask(p) & xavBit(rlen)) === 0n))) {
      return -1n;
    } else {
      return xavA64BcsFindRlenLd(imap, al_wrap((j - 1n)), lim, rlen, lm);
    }
  }
}

/** Resolve string-length slack (`>= 0`) of register `rlen` at `imap[k]` using `lm` (directly or via `(ldur-x rlen 29 off)`). */
// local
/** @param {readonly unknown[]} imap @param {bigint} k @param {bigint} rlen @param {XaiIntIntMap} lm @returns {bigint} */
function xavA64BcsRlenSlack(imap, k, rlen, lm) {
  if (lm.has(rlen)) {
    return (lm.get(rlen) ?? null);
  } else {
    return xavA64BcsFindRlenLd(imap, al_wrap((k - 1n)), ((al_wrap((k - 10n)) > 0n) ? al_wrap((k - 10n)) : 0n), rlen, lm);
  }
}

/** Find the tagged fixnum source register `rfix` of `(sbfm didx rfix 3 63)` in `imap[j..lim)` without overwriting `didx`. */
// local
/** @param {readonly unknown[]} imap @param {bigint} j @param {bigint} lim @param {bigint} didx @returns {bigint} */
function xavA64BcsFixSrc(imap, j, lim, didx) {
  if ((j < lim)) {
    return -1n;
  } else {
    const ins = al_at(imap, j);
    const op = head(ins);
    if ((al_eq(op, sym("sbfm")) &&
      al_equal(xavI1(ins), didx) &&
      al_equal(xavI3(ins), 3n) &&
      al_equal(xavI4(ins), 63n) &&
      al_truthy(fixnump(xavI2(ins))) &&
      (xavI2(ins) >= 0n) &&
      (xavI2(ins) < 28n))) {
      return xavI2(ins);
    } else if (al_truthy((() => {
      switch (op) {
        case sym("lbl"):
        case sym("bl"):
        case sym("blr"):
        case sym("b"):
        case sym("b-far"):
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
    })())) {
      return -1n;
    } else if ((!((xavA64GprWriteMask(ins) & xavBit(didx)) === 0n))) {
      return -1n;
    } else {
      return xavA64BcsFixSrc(imap, al_wrap((j - 1n)), lim, didx);
    }
  }
}

/** Find sole branch targeting `lbl` in `imap[k..n)` (`-1` if none, `-2` if multiple). */
// local
/** @param {readonly unknown[]} imap @param {bigint} k @param {bigint} n @param {unknown} lbl @param {bigint} found @returns {bigint} */
function xavA64BcsSoleBr(imap, k, n, lbl, found) {
  if ((k >= n)) {
    return found;
  } else {
    const ins = al_at(imap, k);
    const op = head(ins);
    const tg = (() => {
      switch (op) {
        case sym("b"):
        case sym("b-far"):
        {
          return xavI1(ins);
        }
        case sym("bcond"):
        case sym("bcond-far"):
        case sym("cbz"):
        case sym("cbnz"):
        {
          return xavI2(ins);
        }
        case sym("tbz"):
        case sym("tbnz"):
        {
          return xavI3(ins);
        }
        default:
        {
          return null;
        }
      }
    })();
    if (((!(tg === null)) && al_equal(tg, lbl))) {
      if ((found >= 0n)) {
        return -2n;
      } else {
        return xavA64BcsSoleBr(imap, al_wrap((k + 1n)), n, lbl, k);
      }
    } else {
      return xavA64BcsSoleBr(imap, al_wrap((k + 1n)), n, lbl, found);
    }
  }
}

/**
 * Scan backward `j..lim` for `(cmp-r didx rlen); (bcond "cs" _)` (and optional `+M` high-byte check) proving
 * `0 <= didx` and `didx + req < len(rstr)`. `has-lo` tracks `didx < len`, `max-m` tracks proved margin `>= req`.
 */
// local
/** @param {readonly unknown[]} imap @param {bigint} j @param {bigint} lim @param {bigint} didx @param {bigint} rfix @param {bigint} req @param {XaiIntIntMap} lm @param {boolean} hasLo @param {bigint} maxM @param {boolean} allowLbl @returns {boolean} */
function xavA64BcsFindChk(imap, j, lim, didx, rfix, req, lm, hasLo, maxM, allowLbl) {
  if ((al_truthy(hasLo) && (maxM >= req))) {
    return true;
  } else if ((j < lim)) {
    return null;
  } else {
    const ins = al_at(imap, j);
    const op = head(ins);
    if ((al_eq(op, sym("bcond")) &&
      al_equal(xavI1(ins), "cs") &&
      (j > 0n) &&
      al_eq(head(al_at(imap, al_wrap((j - 1n)))), sym("cmp-r")) &&
      al_truthy(fixnump(xavI2(al_at(imap, al_wrap((j - 1n)))))))) {
      const ci = al_at(imap, al_wrap((j - 1n)));
      const r1 = xavI1(ci);
      const sl = xavA64BcsRlenSlack(imap, al_wrap((j - 1n)), xavI2(ci), lm);
      const ak = (
        ((j >= 3n) &&
          al_eq(head(al_at(imap, al_wrap((j - 2n)))), sym("ldur-x")) &&
          al_equal(xavI1(al_at(imap, al_wrap((j - 2n)))), xavI2(ci)))
          ? al_wrap((j - 3n))
          : al_wrap((j - 2n))
      );
      if (((sl >= 0n) && al_equal(r1, didx))) {
        return xavA64BcsFindChk(imap, al_wrap((j - 2n)), lim, didx, rfix, req, lm, true, ((sl > maxM) ? sl : maxM), allowLbl);
      } else if (((sl >= 0n) &&
        (ak >= 0n) &&
        al_eq(head(al_at(imap, ak)), sym("add-i")) &&
        al_equal(xavI1(al_at(imap, ak)), r1) &&
        al_equal(xavI2(al_at(imap, ak)), didx) &&
        al_truthy(fixnump(xavI3(al_at(imap, ak)))) &&
        (xavI3(al_at(imap, ak)) > 0n))) {
        const m1 = al_wrap((sl + xavI3(al_at(imap, ak))));
        return xavA64BcsFindChk(imap, al_wrap((ak - 1n)), lim, didx, rfix, req, lm, hasLo, ((m1 > maxM) ? m1 : maxM), allowLbl);
      } else if (((sl >= 0n) &&
        (rfix >= 0n) &&
        (j >= 3n) &&
        al_eq(head(al_at(imap, al_wrap((j - 2n)))), sym("sbfm")) &&
        al_equal(xavI1(al_at(imap, al_wrap((j - 2n)))), r1) &&
        al_equal(xavI3(al_at(imap, al_wrap((j - 2n)))), 3n) &&
        al_equal(xavI4(al_at(imap, al_wrap((j - 2n)))), 63n) &&
        al_eq(head(al_at(imap, al_wrap((j - 3n)))), sym("add-i")) &&
        al_equal(xavI1(al_at(imap, al_wrap((j - 3n)))), xavI2(al_at(imap, al_wrap((j - 2n))))) &&
        al_equal(xavI2(al_at(imap, al_wrap((j - 3n)))), rfix) &&
        al_truthy(fixnump(xavI3(al_at(imap, al_wrap((j - 3n)))))) &&
        (xavI3(al_at(imap, al_wrap((j - 3n)))) > 0n) &&
        ((xavI3(al_at(imap, al_wrap((j - 3n)))) & 7n) === 0n))) {
        const m1 = al_wrap((sl + (xavI3(al_at(imap, al_wrap((j - 3n)))) >> 3n)));
        return xavA64BcsFindChk(imap, al_wrap((j - 4n)), lim, didx, rfix, req, lm, hasLo, ((m1 > maxM) ? m1 : maxM), allowLbl);
      } else {
        return xavA64BcsFindChk(imap, al_wrap((j - 1n)), lim, didx, rfix, req, lm, hasLo, maxM, allowLbl);
      }
    } else if ((al_eq(op, sym("lbl")) && al_truthy(allowLbl) && (req === 0n))) {
      return xavA64BcsFindChk(imap, al_wrap((j - 1n)), lim, didx, rfix, req, lm, hasLo, maxM, null);
    } else if ((al_eq(op, sym("lbl")) &&
      al_truthy(allowLbl) &&
      (!al_truthy(hasLo)) &&
      (maxM >= req) &&
      (j > 0n) &&
      al_truthy((() => {
        switch (head(al_at(imap, al_wrap((j - 1n))))) {
          case sym("b"):
          case sym("b-far"):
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
      })()))) {
      const pj = xavA64BcsSoleBr(imap, 0n, al_len(imap), xavI1(ins), -1n);
      return (
        (pj > 0n)
          ? xavA64BcsFindChk(imap, al_wrap((pj - 1n)), ((al_wrap((pj - 12n)) > 0n) ? al_wrap((pj - 12n)) : 0n), didx, -1n, 0n, lm, null, -1n, null)
          : null
      );
    } else if (al_truthy((() => {
      switch (op) {
        case sym("lbl"):
        case sym("bl"):
        case sym("blr"):
        case sym("b"):
        case sym("b-far"):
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
    })())) {
      return null;
    } else if ((!((xavA64GprWriteMask(ins) & xavBit(didx)) === 0n))) {
      if (((req === 0n) &&
        al_eq(op, sym("add-i")) &&
        al_equal(xavI1(ins), didx) &&
        al_truthy(fixnump(xavI2(ins))) &&
        al_truthy(fixnump(xavI3(ins))) &&
        (xavI3(ins) >= 1n) &&
        (xavI3(ins) <= 8n))) {
        return xavA64BcsFindChk(imap, al_wrap((j - 1n)), lim, xavI2(ins), -1n, xavI3(ins), lm, null, -1n, null);
      } else {
        return null;
      }
    } else {
      return xavA64BcsFindChk(imap, al_wrap((j - 1n)), lim, didx, rfix, req, lm, hasLo, maxM, allowLbl);
    }
  }
}

/** Find `(add-i base rstr 13/14)` in `imap[j..lim)` without intervening write to `base` or call, returning `(values pos rstr off)`. */
// local
/** @param {readonly unknown[]} imap @param {bigint} j @param {bigint} lim @param {bigint} base @param {bigint} w @returns {[bigint, bigint, bigint]} */
function xavA64BcsFindBase(imap, j, lim, base, w) {
  if ((j < lim)) {
    return [-1n, -1n, 0n];
  } else {
    const ins = al_at(imap, j);
    const op = head(ins);
    if ((al_eq(op, sym("add-i")) &&
      al_equal(xavI1(ins), base) &&
      al_truthy(fixnump(xavI2(ins))) &&
      (xavI2(ins) >= 0n) &&
      (xavI2(ins) < 28n) &&
      (al_equal(xavI3(ins), 14n) || (al_equal(xavI3(ins), 13n) && (w === 8n))))) {
      return [j, xavI2(ins), xavI3(ins)];
    } else if (al_truthy((() => {
      switch (op) {
        case sym("bl"):
        case sym("blr"):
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
    })())) {
      return [-1n, -1n, 0n];
    } else if ((!((xavA64GprWriteMask(ins) & xavBit(base)) === 0n))) {
      return [-1n, -1n, 0n];
    } else {
      return xavA64BcsFindBase(imap, al_wrap((j - 1n)), lim, base, w);
    }
  }
}

/** Find the entry register `s` copied into `rstr` via `(mov-rr rstr s)` or `(stur-x s 29 ssl)` in `imap[k..lim)`. */
// local
/** @param {readonly unknown[]} imap @param {bigint} k @param {bigint} lim @param {bigint} rstr @param {bigint} ssl @returns {bigint} */
function xavA64BcsOrigReg(imap, k, lim, rstr, ssl) {
  if ((k >= lim)) {
    return -1n;
  } else {
    const ins = al_at(imap, k);
    const op = head(ins);
    if (((ssl === 0n) &&
      al_eq(op, sym("mov-rr")) &&
      al_equal(xavI1(ins), rstr) &&
      al_truthy(fixnump(xavI2(ins))) &&
      (xavI2(ins) < 8n))) {
      return xavI2(ins);
    } else if (((ssl < 0n) &&
      al_eq(op, sym("stur-x")) &&
      al_equal(xavI2(ins), 29n) &&
      al_equal(xavI3(ins), ssl) &&
      al_truthy(fixnump(xavI1(ins))) &&
      (xavI1(ins) < 8n))) {
      return xavI1(ins);
    } else if (((ssl < 0n) &&
      al_eq(op, sym("stp-off")) &&
      al_equal(xavI3(ins), 29n) &&
      al_truthy(fixnump(xavI4(ins))))) {
      const o0 = al_wrap((8n * xavI4(ins)));
      const sr = ((o0 === ssl) ? xavI1(ins) : ((al_wrap((o0 + 8n)) === ssl) ? xavI2(ins) : -1n));
      if ((al_truthy(fixnump(sr)) && (sr >= 0n) && (sr < 8n))) {
        return sr;
      } else if ((al_truthy(fixnump(sr)) &&
        (sr >= 8n) &&
        (k > 0n) &&
        al_eq(head(al_at(imap, al_wrap((k - 1n)))), sym("ldur-x")) &&
        al_equal(xavI1(al_at(imap, al_wrap((k - 1n)))), sr) &&
        al_equal(xavI2(al_at(imap, al_wrap((k - 1n)))), 29n) &&
        al_truthy(fixnump(xavI3(al_at(imap, al_wrap((k - 1n)))))) &&
        (xavI3(al_at(imap, al_wrap((k - 1n)))) < 0n))) {
        return xavA64BcsOrigReg(imap, 0n, k, rstr, xavI3(al_at(imap, al_wrap((k - 1n)))));
      } else {
        return xavA64BcsOrigReg(imap, al_wrap((k + 1n)), lim, rstr, ssl);
      }
    } else {
      return xavA64BcsOrigReg(imap, al_wrap((k + 1n)), lim, rstr, ssl);
    }
  }
}

/** True when `sub` is a tag-5 vector subtype whose `[rb + 3]` word is an immutable 64-bit integer element count. */
// local
/** @param {unknown} sub @returns {boolean} */
function xavA64SaVecSubP(sub) {
  return (
    al_truthy(fixnump(sub))
      ? (
        al_bool((sub === 56n)) ||
        (
          al_bool((sub === 88n)) ||
          (
            al_bool((sub === 104n)) ||
            (al_bool((sub === 136n)) || (al_bool((sub === 184n)) || al_bool((sub === 248n))))
          )
        )
      )
      : null
  );
}

/**
 * Backward scan in `[lo, k]` confirming straight-line dominating `(and-bm t2 rb 0 2; cmp-i t2 5; bcond ne)` and
 * `(ldur-x t rb -5; and-bm t t 61 4; cmp-i t vec-sub; bcond ne)` guards on `rb` with no intervening label, call,
 * store, or write to `rb`.
 */
// local
/** @param {readonly unknown[]} imap @param {bigint} k @param {bigint} lo @param {bigint} rb @param {boolean} subOk @returns {boolean} */
function xavA64SaVecLenGuardP(imap, k, lo, rb, subOk) {
  if ((k < lo)) {
    return null;
  } else {
    const ins = al_at(imap, k);
    const op = head(ins);
    if (al_truthy((() => {
      switch (op) {
        case sym("lbl"):
        case sym("b"):
        case sym("b-far"):
        case sym("bl"):
        case sym("blr"):
        case sym("br"):
        case sym("ret"):
        case sym("brk"):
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
          return true;
        }
        default:
        {
          return null;
        }
      }
    })())) {
      return null;
    } else if ((!((xavA64GprWriteMask(ins) & xavBit(rb)) === 0n))) {
      return null;
    } else if (((!al_truthy(subOk)) &&
      (k >= 3n) &&
      al_eq(op, sym("bcond")) &&
      al_equal(xavI1(ins), "ne") &&
      al_truthy((() => {
        const i1 = al_at(imap, al_wrap((k - 1n)));
        const i2 = al_at(imap, al_wrap((k - 2n)));
        const i3 = al_at(imap, al_wrap((k - 3n)));
        return (
          al_eq(head(i1), sym("cmp-i"))
            ? (
              al_truthy(xavA64SaVecSubP(xavI2(i1)))
                ? (() => {
                  const t1 = xavI1(i1);
                  return (
                    al_truthy(fixnump(t1))
                      ? (
                        al_bool((t1 >= 0n)) &&
                        (
                          al_bool((t1 < 30n)) &&
                          (
                            al_bool((!(t1 === rb))) &&
                            (
                              al_eq(head(i2), sym("and-bm")) &&
                              (
                                al_equal(xavI1(i2), t1) &&
                                (
                                  al_equal(xavI2(i2), t1) &&
                                  (
                                    al_equal(xavI3(i2), 61n) &&
                                    (
                                      al_equal(xavI4(i2), 4n) &&
                                      (
                                        al_eq(head(i3), sym("ldur-x")) &&
                                        (al_equal(xavI1(i3), t1) && (al_equal(xavI2(i3), rb) && al_equal(xavI3(i3), -5n)))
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
                  );
                })()
                : null
            )
            : null
        );
      })()))) {
      return xavA64SaVecLenGuardP(imap, al_wrap((k - 4n)), lo, rb, true);
    } else if ((al_truthy(subOk) &&
      (k >= 2n) &&
      al_eq(op, sym("bcond")) &&
      al_equal(xavI1(ins), "ne") &&
      al_truthy((() => {
        const i1 = al_at(imap, al_wrap((k - 1n)));
        const i2 = al_at(imap, al_wrap((k - 2n)));
        return (
          al_eq(head(i1), sym("cmp-i"))
            ? (
              al_equal(xavI2(i1), 5n)
                ? (() => {
                  const t2 = xavI1(i1);
                  return (
                    al_truthy(fixnump(t2))
                      ? (
                        al_bool((t2 >= 0n)) &&
                        (
                          al_bool((t2 < 30n)) &&
                          (
                            al_bool((!(t2 === rb))) &&
                            (
                              al_eq(head(i2), sym("and-bm")) &&
                              (
                                al_equal(xavI1(i2), t2) &&
                                (al_equal(xavI2(i2), rb) && (al_equal(xavI3(i2), 0n) && al_equal(xavI4(i2), 2n)))
                              )
                            )
                          )
                        )
                      )
                      : null
                  );
                })()
                : null
            )
            : null
        );
      })()))) {
      return true;
    } else {
      return xavA64SaVecLenGuardP(imap, al_wrap((k - 1n)), lo, rb, subOk);
    }
  }
}

/**
 * True when `(ldur-x d rb 6)` reads a verified-AIR-L string length word, or `(ldur-x d rb 3)` reads a length word
 * of a straight-line tag-5 vector-subtype-guarded register (never frame/TCB/sp-off).
 */
/** @param {string} op @param {bigint} off @param {XaiStrIntMap} xlens @param {bigint} spm @param {bigint} tcm @param {readonly unknown[]} imap @param {bigint} idx @returns {boolean} */
function xavA64SaStrLenLdP(op, off, rb, xlens, spm, tcm, spOff, imap, idx) {
  return (
    al_eq(op, sym("ldur-x"))
      ? (
        al_truthy(fixnump(rb))
          ? (
            (rb >= 0n)
              ? (
                (rb < 28n)
                  ? (
                    (((spm | tcm) & xavBit(rb)) === 0n)
                      ? (
                        ((spOff === null) || (!spOff.has(rb)))
                          ? (
                            ((off === 6n) && (al_len(xlens) > 0n))
                              ? true
                              : (
                                (off === 3n)
                                  ? (
                                    (idx > 5n)
                                      ? xavA64SaVecLenGuardP(imap, al_wrap((idx - 1n)), ((al_wrap((idx - 24n)) > 0n) ? al_wrap((idx - 24n)) : 0n), rb, null)
                                      : null
                                  )
                                  : null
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
  );
}

/**
 * Compute tag-7 fixnum-proven mask for `(and-bm rd rn 0 2)`: for in-place `rd == rn`, expand live copies of `rn`
 * before `rd` is overwritten and clear `rd`'s own bit.
 */
/** @param {bigint} rd @param {bigint} rn @param {XaiIntIntMap} om @param {bigint} expM @returns {bigint} */
function xavA64GcAndbmT7Mask(rd, rn, om, expM) {
  const b = (((rd === rn) ? expM : xavBit(rn)) | al_map_get_or(om, rn, 0n));
  if (((rd >= 0n) && (rd < 31n))) {
    return (b & (xavBit(rd) ^ -1n));
  } else {
    return b;
  }
}

/**
 * Drop or narrow `orr-m` entries affected by GPR write mask `wm` (narrowing `700..780` tag-test bitmasks when only
 * a subset of tested registers is overwritten, and deleting when the tag/boolean register itself is written).
 */
/** @param {readonly unknown[]} ks @param {XaiIntIntMap} om @param {bigint} wm @returns {XaiIntIntMap} */
function xavA64GcOrrmKill(ks, om, wm) {
  if ((ks === null)) {
    return om;
  } else {
    const k = head(ks);
    const v = (om.get(k) ?? null);
    if ((((k >= 700n) && (k < 731n)) || ((k >= 750n) && (k < 781n)))) {
      const r = ((k >= 750n) ? al_wrap((k - 750n)) : al_wrap((k - 700n)));
      if ((!((wm & xavBit(r)) === 0n))) {
        return xavA64GcOrrmKill(tail(ks), mapDel(om, k), wm);
      } else if ((!((wm & v) === 0n))) {
        const nv = (v & (wm ^ -1n));
        return xavA64GcOrrmKill(tail(ks), ((nv === 0n) ? mapDel(om, k) : mapPut(om, k, nv)), wm);
      } else {
        return xavA64GcOrrmKill(tail(ks), om, wm);
      }
    } else {
      const hit = (((k >= 600n) && (k < 631n)) ? (
        al_bool((!((wm & xavBit(al_wrap((k - 600n)))) === 0n))) ||
        (
          (
            al_bool((v >= 10n)) &&
            (al_bool((v <= 40n)) && al_bool((!((wm & xavBit(al_wrap((v - 10n)))) === 0n))))
          ) ||
          (
            al_bool((v >= 50n)) &&
            (al_bool((v <= 80n)) && al_bool((!((wm & xavBit(al_wrap((v - 50n)))) === 0n))))
          )
        )
      ) : ((k === 640n) ? (al_bool((!((wm & xavBit((v >> 5n))) === 0n))) || al_bool((!((wm & xavBit((v & 31n))) === 0n)))) : (((k >= 512n) && (k < 543n)) ? al_bool((!((wm & xavBit(al_wrap((k - 512n)))) === 0n))) : (((k >= 800n) && (k < 831n)) ? al_bool((!((wm & xavBit(al_wrap((k - 800n)))) === 0n))) : (((k >= 256n) && (k < 287n)) ? (
        al_bool((!((wm & xavBit(al_wrap((k - 256n)))) === 0n))) ||
        al_bool((!((wm & xavBit(v)) === 0n)))
      ) : (((k >= 64n) && (k < 95n)) ? al_bool((!((wm & xavBit(al_wrap((k - 64n)))) === 0n))) : (((k === 130n) || (k === 132n)) ? al_bool((!((wm & xavBit(v)) === 0n))) : (((k >= 0n) && (k < 31n)) ? (al_bool((!((wm & xavBit(k)) === 0n))) || al_bool((!((wm & v) === 0n)))) : null))))))));
      return xavA64GcOrrmKill(tail(ks), (al_truthy(hit) ? mapDel(om, k) : om), wm);
    }
  }
}

/** Intersect two `orr-m` maps at a CFG join: bitmask-intersect `700..780` tag-proof sets, exact-match all other keys. */
/** @param {readonly unknown[]} ks @param {XaiIntIntMap} a @param {XaiIntIntMap} b @param {XaiIntIntMap} acc @returns {XaiIntIntMap} */
function xavA64GcOmInter(ks, a, b, acc) {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    if ((!b.has(k))) {
      return xavA64GcOmInter(tail(ks), a, b, acc);
    } else {
      const va = (a.get(k) ?? null);
      const vb = (b.get(k) ?? null);
      if ((((k >= 700n) && (k < 731n)) || ((k >= 750n) && (k < 781n)))) {
        const nv = (va & vb);
        return xavA64GcOmInter(tail(ks), a, b, ((nv === 0n) ? acc : mapPut(acc, k, nv)));
      } else if ((va === vb)) {
        return xavA64GcOmInter(tail(ks), a, b, mapPut(acc, k, va));
      } else {
        return xavA64GcOmInter(tail(ks), a, b, acc);
      }
    }
  }
}

/**
 * Preserve callee-saved (`x19..x25`, mask `66584576`) `700..780` tag-proof entries across a call (ABI preserves
 * `x19..x25`, and GC relocation preserves low 3 tag bits of `x19..x22`).
 */
/** @param {readonly unknown[]} ks @param {XaiIntIntMap} om @param {XaiIntIntMap} acc @returns {XaiIntIntMap} */
function xavA64GcOmCallKeep(ks, om, acc) {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    if ((((k >= 719n) && (k <= 725n)) || ((k >= 769n) && (k <= 775n)))) {
      const nv = ((om.get(k) ?? null) & 66584576n);
      return xavA64GcOmCallKeep(tail(ks), om, ((nv === 0n) ? acc : mapPut(acc, k, nv)));
    } else {
      return xavA64GcOmCallKeep(tail(ks), om, acc);
    }
  }
}

/**
 * Record `cset rd eq/ne` tag-test boolean provenance in `om[750+rd]` (`eq`) or `om[700+rd]` (`ne`) when `st0` holds
 * an active NZCV fixnum test (`cinv == -1`, `cfxm != 0`), clearing `rd`'s own bit from the proven register mask.
 */
/** @param {readonly unknown[]} st0 @param {readonly unknown[]} s1 @param {bigint} rd @param {unknown} cc @returns {readonly unknown[]} */
function xavA64GcCsetOm(st0, s1, rd, cc) {
  const cfxm = al_at(st0, 12n);
  const cinv = al_at(st0, 13n);
  if (((cinv === -1n) && (!(cfxm === 0n)) && (rd >= 0n) && (rd < 31n) && stringp(cc))) {
    const fm = (cfxm & (xavBit(rd) ^ -1n));
    if ((fm === 0n)) {
      return s1;
    } else if ((al_equal(cc, "eq") || al_equal(cc, "e"))) {
      return mapPut(s1, 15n, mapPut(al_at(s1, 15n), al_wrap((750n + rd)), fm));
    } else if (al_equal(cc, "ne")) {
      return mapPut(s1, 15n, mapPut(al_at(s1, 15n), al_wrap((700n + rd)), fm));
    } else {
      return s1;
    }
  } else {
    return s1;
  }
}

/** Upgrade a proven-tagged stack slot `[x29 + w]` (`sl[w] == 1`) to `3` (`pfix`) on a proven `(slot & 7) == 0` edge. */
/** @param {readonly unknown[]} st @param {bigint} w @returns {readonly unknown[]} */
function xavA64GcRefineSlotPfix(st, w) {
  if (((w <= -16n) && ((w & 7n) === 0n) && (al_map_get_or(al_at(st, 8n), w, 2n) === 1n))) {
    return mapPut(st, 8n, mapPut(al_at(st, 8n), w, 3n));
  } else {
    return st;
  }
}

/** Refine an NZCV stack-slot tag-test (`om[850] == w`) to `pfix` on a matching `bcond` edge (`eq` taken / `ne` fallthrough). */
/** @param {readonly unknown[]} st @param {string} top @param {boolean} okP @returns {readonly unknown[]} */
function xavA64GcBcondSlotPfix(st, top, okP) {
  if ((al_eq(top, sym("bcond")) && al_truthy(okP) && (al_at(st, 15n)).has(850n))) {
    return xavA64GcRefineSlotPfix(st, ((al_at(st, 15n)).get(850n) ?? null));
  } else {
    return st;
  }
}

/** Record GPR tag-test (`om[700+rd] = fm`) and stack-slot tag-test (`om[800+rd] = w` from `om[512+rn]`) after `and-bm rd rn 0 2`. */
/** @param {readonly unknown[]} s1 @param {XaiIntIntMap} om @param {boolean} isT7 @param {bigint} rd @param {bigint} rn @param {bigint} fm @returns {readonly unknown[]} */
function xavA64GcAndbmSlotOm(s1, om, isT7, rd, rn, fm) {
  if ((!((rd >= 0n) && (rd < 31n)))) {
    return s1;
  } else {
    const m0 = al_at(s1, 15n);
    const m1 = ((!(fm === 0n)) ? mapPut(m0, al_wrap((700n + rd)), fm) : m0);
    const sw = (
      (al_truthy(isT7) && (rn >= 0n) && (rn < 31n) && om.has(al_wrap((512n + rn))))
        ? (om.get(al_wrap((512n + rn))) ?? null)
        : 0n
    );
    const m2 = (((sw <= -16n) && ((sw & 7n) === 0n)) ? mapPut(m1, al_wrap((800n + rd)), sw) : m1);
    if (al_eq(m2, m0)) {
      return s1;
    } else {
      return mapPut(s1, 15n, m2);
    }
  }
}

/** Update NZCV stack-slot tag-test `om[850]` on a flag-setting instruction: bind `om[800+r]` on `cmp-i r 0`, else clear. */
/** @param {XaiIntIntMap} om @param {string} op @param {unknown} r @param {unknown} imm @returns {XaiIntIntMap} */
function xavA64GcCmpSlotOm(om, op, r, imm) {
  if ((al_eq(op, sym("cmp-i")) &&
    al_equal(imm, 0n) &&
    al_truthy(fixnump(r)) &&
    (r >= 0n) &&
    (r < 31n) &&
    om.has(al_wrap((800n + r))))) {
    return mapPut(om, 850n, (om.get(al_wrap((800n + r))) ?? null));
  } else if (om.has(850n)) {
    return mapDel(om, 850n);
  } else {
    return om;
  }
}

/** True when `ins` at `imap[i]` is either an `ro` string load or a verified-AIR-L in-bounds tag-2 string payload read. */
/** @param {string} op @param {readonly unknown[]} ins @param {readonly unknown[]} imap @param {bigint} i @param {XaiStrIntMap} xlens @returns {boolean} */
function xavA64SaStrPayLdP(op, ins, imap, i, spOff, xlens) {
  return (
    (al_eq(op, sym("ldr-rb")) ||
      al_eq(op, sym("ldr-rx")) ||
      al_eq(op, sym("ldr-rw")) ||
      al_eq(op, sym("ldr-rh")))
      ? al_or(
        xavA64RoSaLoadOkP(ins, spOff),
        () => (
          (al_len(xlens) > 0n)
            ? (
              al_equal(xavI4(ins), 0n)
                ? xavA64SaBcStrReadP(imap, i, xavI2(ins), xavI3(ins), xavA64LoadWidth(op))
                : null
            )
            : null
        )
      )
      : null
  );
}

/**
 * True when `(ldr-r{b,h,w,x} d base didx 0)` at `imap[idx]` is a proven in-bounds read of a tag-2 string's UTF-8 payload
 * (`base = rstr + 14` with `didx + w - 1 < [rstr + 6]`, or `base = rstr + 13` with `w == 8` and `didx + 6 < [rstr + 6]`).
 */
/** @param {readonly unknown[]} imap @param {bigint} idx @param {bigint} base @param {bigint} didx @param {bigint} w @returns {boolean} */
function xavA64SaBcStrReadP(imap, idx, base, didx, w) {
  if (((idx < 3n) || (base < 0n) || (base >= 28n) || (didx < 0n) || (didx >= 30n) || (base === didx))) {
    return null;
  } else {
    const [jb, rstr, off] = xavA64BcsFindBase(imap, al_wrap((idx - 1n)), ((al_wrap((idx - 80n)) > 0n) ? al_wrap((idx - 80n)) : 0n), base, w);
    if ((jb < 1n)) {
      return null;
    } else {
      const req = ((off === 13n) ? 6n : al_wrap((w - 1n)));
      const pv = al_at(imap, al_wrap((jb - 1n)));
      const ssl = (
        (al_eq(head(pv), sym("ldur-x")) &&
          al_equal(xavI1(pv), rstr) &&
          al_equal(xavI2(pv), 29n) &&
          al_truthy(fixnump(xavI3(pv))) &&
          (xavI3(pv) < 0n))
          ? xavI3(pv)
          : 0n
      );
      const oreg = xavA64BcsOrigReg(imap, 0n, ((40n < idx) ? 40n : idx), rstr, ssl);
      const sp0a = ((ssl < 0n) ? mapPut(new Map(), al_wrap((1000n - ssl)), 1n) : mapPut(new Map(), rstr, 1n));
      const sp0 = ((oreg >= 0n) ? mapPut(sp0a, oreg, 1n) : sp0a);
      const lm = xavA64BcsScanLen(imap, 0n, ((100n < idx) ? 100n : idx), sp0, new Map());
      if ((al_len(lm) === 0n)) {
        return null;
      } else {
        const lim = ((al_wrap((idx - 16n)) > 0n) ? al_wrap((idx - 16n)) : 0n);
        const rfix = xavA64BcsFixSrc(imap, al_wrap((idx - 1n)), ((al_wrap((idx - 16n)) > 0n) ? al_wrap((idx - 16n)) : 0n), didx);
        return xavA64BcsFindChk(imap, al_wrap((idx - 1n)), lim, didx, rfix, req, lm, null, -1n, true);
      }
    }
  }
}

/** True when an `N=0` AArch64 logical bitmask immediate `(immr, imms)` clears all low 3 bits `(w & 7) == 0`. */
/** @param {bigint} immr @param {bigint} imms @returns {boolean} */
function xavA64GcBm0FixP(immr, imms) {
  if (((immr < 0n) || (immr > 63n) || (imms < 0n) || (imms > 59n))) {
    return null;
  } else {
    const es = ((imms < 32n) ? 32n : ((imms < 48n) ? 16n : ((imms < 56n) ? 8n : 4n)));
    const m = al_wrap((es - 1n));
    const r = (immr & m);
    const s = (imms & m);
    return (al_bool((r >= 1n)) && (al_bool((r <= al_wrap((es - 3n)))) && al_bool((s < r))));
  }
}

/** True when `(add-r rd r1 r2)` computes `v + 8*k` for verified all-fixnum quote vector `v` and bounds-checked byte offset `8*k`. */
/** @param {XaiIntIntMap} om @param {bigint} r1 @param {bigint} r2 @returns {boolean} */
function xavA64GcFxvAddrP(om, r1, r2) {
  return (
    al_bool((r1 >= 0n)) &&
    (
      al_bool((r1 < 31n)) &&
      (
        al_bool((r2 >= 0n)) &&
        (
          al_bool((r2 < 31n)) &&
          (
            (
              al_bool((al_map_get_or(om, al_wrap((600n + r1)), 0n) === 1n)) &&
              al_bool((al_map_get_or(om, al_wrap((600n + r2)), 0n) === al_wrap((50n + r1))))
            ) ||
            (
              al_bool((al_map_get_or(om, al_wrap((600n + r2)), 0n) === 1n)) &&
              al_bool((al_map_get_or(om, al_wrap((600n + r1)), 0n) === al_wrap((50n + r2))))
            )
          )
        )
      )
    )
  );
}

/** Update pending verified-fixvec bounds check `om[640]` on a flag-setting instruction (`cmp-r-lsl ridx rlen 3` sets `ridx*32+rv`; others clear). */
/** @param {readonly unknown[]} ins @param {XaiIntIntMap} om @param {bigint} pfix @returns {XaiIntIntMap} */
function xavA64GcFxvFlagOm(ins, om, pfix) {
  const om0 = (om.has(640n) ? mapDel(om, 640n) : om);
  const op = head(ins);
  if ((al_eq(op, sym("cmp-r-lsl")) &&
    al_equal(xavI3(ins), 3n) &&
    al_truthy(fixnump(xavI1(ins))) &&
    al_truthy(fixnump(xavI2(ins))))) {
    const ri = xavI1(ins);
    const rl = xavI2(ins);
    const lv = (((rl >= 0n) && (rl < 31n)) ? al_map_get_or(om0, al_wrap((600n + rl)), 0n) : 0n);
    if (((lv >= 10n) &&
      (lv <= 40n) &&
      (ri >= 0n) &&
      (ri < 31n) &&
      (!(ri === al_wrap((lv - 10n)))) &&
      (!((pfix & xavBit(ri)) === 0n)))) {
      return mapPut(om0, 640n, (al_wrap((ri << 5n)) | al_wrap((lv - 10n))));
    } else {
      return om0;
    }
  } else {
    return om0;
  }
}

/** Refine `st` on `bcond cc` (`taken-p`: branch taken vs fallthrough) using pending `om[640]` (`ridx < len(rv)*8` unsigned). */
/** @param {readonly unknown[]} st @param {string} cc @param {boolean} takenP @returns {readonly unknown[]} */
function xavA64GcFxvBcond(st, cc, takenP) {
  const om = al_at(st, 15n);
  if ((!om.has(640n))) {
    return st;
  } else {
    const p = (om.get(640n) ?? null);
    const ri = (p >> 5n);
    const rv = (p & 31n);
    const om0 = mapDel(om, 640n);
    const ok = (
      al_truthy(takenP)
        ? (al_equal(cc, "cc") || (al_equal(cc, "lo") || al_equal(cc, "b")))
        : (al_equal(cc, "cs") || (al_equal(cc, "hs") || al_equal(cc, "ae")))
    );
    return mapPut(st, 15n, (
      (al_truthy(ok) && (al_map_get_or(om0, al_wrap((600n + rv)), 0n) === 1n))
        ? mapPut(om0, al_wrap((600n + ri)), al_wrap((50n + rv)))
        : om0
    ));
  }
}

/** Evaluate AArch64 condition code `cc` against 4-bit NZCV flags (`N=8, Z=4, C=2, V=1`): 1=true, 0=false, -1=unknown. */
/** @param {string} cc @param {bigint} nzcv @returns {bigint} */
function xavA64NzcvCcEval(cc, nzcv) {
  const n = al_bool((!((nzcv & 8n) === 0n)));
  const z = al_bool((!((nzcv & 4n) === 0n)));
  const c = al_bool((!((nzcv & 2n) === 0n)));
  const v = al_bool((!((nzcv & 1n) === 0n)));
  const nv = al_eq(n, v);
  if ((al_equal(cc, "eq") || al_equal(cc, "e"))) {
    if (al_truthy(z)) {
      return 1n;
    } else {
      return 0n;
    }
  } else if (al_equal(cc, "ne")) {
    if (al_truthy(z)) {
      return 0n;
    } else {
      return 1n;
    }
  } else if ((al_equal(cc, "cs") || al_equal(cc, "hs") || al_equal(cc, "ae"))) {
    if (al_truthy(c)) {
      return 1n;
    } else {
      return 0n;
    }
  } else if ((al_equal(cc, "cc") || al_equal(cc, "lo") || al_equal(cc, "b"))) {
    if (al_truthy(c)) {
      return 0n;
    } else {
      return 1n;
    }
  } else if (al_equal(cc, "mi")) {
    if (al_truthy(n)) {
      return 1n;
    } else {
      return 0n;
    }
  } else if (al_equal(cc, "pl")) {
    if (al_truthy(n)) {
      return 0n;
    } else {
      return 1n;
    }
  } else if (al_equal(cc, "vs")) {
    if (al_truthy(v)) {
      return 1n;
    } else {
      return 0n;
    }
  } else if (al_equal(cc, "vc")) {
    if (al_truthy(v)) {
      return 0n;
    } else {
      return 1n;
    }
  } else if ((al_equal(cc, "hi") || al_equal(cc, "a"))) {
    if ((al_truthy(c) && (!al_truthy(z)))) {
      return 1n;
    } else {
      return 0n;
    }
  } else if ((al_equal(cc, "ls") || al_equal(cc, "be"))) {
    if (((!al_truthy(c)) || al_truthy(z))) {
      return 1n;
    } else {
      return 0n;
    }
  } else if (al_equal(cc, "ge")) {
    if (al_truthy(nv)) {
      return 1n;
    } else {
      return 0n;
    }
  } else if ((al_equal(cc, "lt") || al_equal(cc, "l"))) {
    if (al_truthy(nv)) {
      return 0n;
    } else {
      return 1n;
    }
  } else if ((al_equal(cc, "gt") || al_equal(cc, "g"))) {
    if (((!al_truthy(z)) && al_truthy(nv))) {
      return 1n;
    } else {
      return 0n;
    }
  } else if (al_equal(cc, "le")) {
    if ((al_truthy(z) || (!al_truthy(nv)))) {
      return 1n;
    } else {
      return 0n;
    }
  } else {
    return -1n;
  }
}

