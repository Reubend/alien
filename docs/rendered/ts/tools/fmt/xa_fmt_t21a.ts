// [Alien pure view (ts) | 6 fns, 0 structs | 1 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
function mapPut(m: any, k: any, v: any): any { const out = new Map(m); out.set(k, v); return out; }
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x: any): any => (x ? true : null); // Alien predicates return true or null (nil)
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
function al_sub(s: any, i: any, j: any): any { // sub: byte-string slice. APPROXIMATE: a cut inside a multi-byte character decodes to U+FFFD (JS strings cannot hold raw bytes)
  if (typeof s !== "string") return s.slice(al_idx(i), al_idx(j));
  return new TextDecoder().decode(al_bytes(s).slice(al_idx(i), al_idx(j)));
}
function al_map_get_or(m: any, k: any, d: any): any { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Construct a rebuilt newtype CST list node tagged `'t21a-newtype` for custom layout emission. */
// local
function xafT21aMkNode(items: unknown, trail: unknown): unknown {
  return [sym("list"), items, trail, -1n, -1n, -1n, sym("t21a-newtype")];
}

/** Register a newtype's type name and generated helper names (`make-<n>`, `<n>-p`, `<n>-<field>`, `<n>-with-<field>`) in topdefs. */
export function xafT21aAddNewtypeDefs(sn: string, r2: unknown, topdefs: XafStrset): XafStrset {
  const fStr = (
    (pairp(r2) && pairp(tail(r2)))
      ? (() => {
        const fn = xafSymLow(xafItemNode(head(tail(r2))));
        if ((fn === null)) {
          return "val";
        } else {
          return fn;
        }
      })()
      : "val"
  );
  const t1 = mapPut(mapPut(mapPut(topdefs, sn, true), ("make-" + sn), true), (sn + "-p"), true);
  return mapPut(mapPut(t1, (sn + "-" + fStr), true), (sn + "-with-" + fStr), true);
}

/** Render a comment-free item inline at `col` within bounded single-line budget, or nil when multiline or over budget. */
// local
function xafT21aInlineItem(src: string, it: readonly unknown[], col: bigint): unknown {
  if (((!(xafItemTriv(it) === null)) || (al_len(xafItemEol(it)) > 0n))) {
    return null;
  } else {
    return xafTryEmitSingle(src, xafItemNode(it), col, -1n);
  }
}

/** Emit a `(newtype Hdr Base [field])` node: one line when it fits (<= 88 cols), else header + base then field. */
export function xafT21aEmitNewtype(src: string, nd: readonly unknown[], hdS: string, args: readonly (readonly unknown[])[], trail: unknown, col: bigint): string {
  const n = xafListLen(args);
  if (((n < 2n) || (n > 3n))) {
    return xafEmitClose(
      ("(" + hdS + ((args === null) ? "" : ("\n" + xafEmitLinesLoop(src, args, al_wrap((col + 2n)), null)))),
      trail,
      al_wrap((col + 2n))
    );
  } else {
    const hdrIt = head(args);
    const baseIt = head(tail(args));
    const hasF = al_bool((n === 3n));
    const fIt = (al_truthy(hasF) ? nth(2n, args) : null);
    const hcol = al_wrap((col + al_wrap((al_len(hdS) + 2n))));
    const hdrInl = xafT21aInlineItem(src, hdrIt, hcol);
    const bcol = ((hdrInl === null) ? al_wrap((col + 2n)) : al_wrap((hcol + al_wrap((al_len(hdrInl) + 1n)))));
    const baseInl = ((hdrInl === null) ? null : xafT21aInlineItem(src, baseIt, bcol));
    const fcol = ((baseInl === null) ? al_wrap((col + 2n)) : al_wrap((bcol + al_wrap((al_len(baseInl) + 1n)))));
    const fInl = ((al_truthy(hasF) && (!(baseInl === null))) ? xafT21aInlineItem(src, fIt, fcol) : null);
    const oneLine = ((!(trail === null)) ? null : (((hdrInl === null) || (baseInl === null)) ? null : ((al_truthy(hasF) && (fInl === null)) ? null : (() => {
      const s = (
        al_truthy(hasF)
          ? ("(" + hdS + " " + hdrInl + " " + baseInl + " " + fInl + ")")
          : ("(" + hdS + " " + hdrInl + " " + baseInl + ")")
      );
      if ((al_wrap((col + al_len(s))) <= 88n)) {
        return s;
      } else {
        return null;
      }
    })())));
    if ((!(oneLine === null))) {
      return oneLine;
    } else if ((al_truthy(hasF) &&
      (!(hdrInl === null)) &&
      (!(baseInl === null)) &&
      (al_wrap((col + al_wrap((al_len(hdS) + al_wrap((al_len(hdrInl) + al_wrap((al_len(baseInl) + 4n)))))))) <= 88n))) {
      return xafEmitClose(
        ("(" + hdS + " " + hdrInl + " " + baseInl + "\n" + xafEmitLinesLoop(src, [fIt], al_wrap((col + 2n)), null)),
        trail,
        al_wrap((col + 2n))
      );
    } else if ((!(hdrInl === null))) {
      return xafEmitClose(
        ("(" + hdS + " " + hdrInl + "\n" + xafEmitLinesLoop(src, tail(args), al_wrap((col + 2n)), null)),
        trail,
        al_wrap((col + 2n))
      );
    } else {
      return xafEmitClose(
        ("(" + hdS + "\n" + xafEmitLinesLoop(src, args, al_wrap((col + 2n)), null)),
        trail,
        al_wrap((col + 2n))
      );
    }
  }
}

/** Transform a `(newtype Hdr Base [field])` declaration: transform its base type and canonicalize layout when needed. */
export function xafT21aXformNewtype(nd: readonly unknown[], items: readonly (readonly unknown[])[], bound: ReadonlyMap<unknown, unknown>, flags: readonly unknown[]): unknown {
  const n = xafListLen(items);
  if (((n < 3n) || (n > 4n))) {
    return [null, nd];
  } else {
    const hdIt = head(items);
    const hdrIt = head(tail(items));
    const baseIt = nth(2n, items);
    const hdrNd = xafItemNode(hdrIt);
    const b1 = (
      (al_eq(al_at(hdrNd, 0n), sym("list")) &&
        pairp(al_at(hdrNd, 1n)) &&
        pairp(tail(al_at(hdrNd, 1n))))
        ? mapPut(bound, "__xaf_fn_tparams__", xafBindTparamsMap(tail(al_at(hdrNd, 1n)), al_map_get_or(bound, "__xaf_fn_tparams__", new Map())))
        : bound
    );
    const [bchg, bnd2] = xafXformTypeNode(xafItemNode(baseIt), b1, flags);
    const baseIt2 = (al_truthy(bchg) ? xafItemWithNode(baseIt, bnd2) : baseIt);
    const items2 = ((n === 4n) ? [hdIt, hdrIt, baseIt2, nth(3n, items)] : [hdIt, hdrIt, baseIt2]);
    const cand = xafT21aMkNode(items2, al_at(nd, 2n));
    const src = al_map_get_or(bound, "__xaf_src__", "");
    const st = xafNodeStart(nd);
    const en = xafNodeEnd(nd);
    if ((al_truthy(bchg) || (st < 0n) || (al_len(src) === 0n))) {
      return [true, cand];
    } else {
      const col = xafNodeCol(nd);
      const hdS = xafEmitNode(src, xafItemNode(hdIt), al_wrap((col + 1n)));
      const emitted = xafT21aEmitNewtype(src, cand, hdS, tail(items2), al_at(nd, 2n), col);
      if (al_equal(emitted, al_sub(src, st, en))) {
        return [null, nd];
      } else {
        return [true, cand];
      }
    }
  }
}

/** Exercise one-line fitting, header+base then field wrapping, module nesting, `->>` guard, and idempotence for newtype. */
/** @caps (!io !fs !exec) */
export function xafRunWaveT21aSelfTests(): unknown {
  const flags = [true, true, true, true, null, null];
  return xafAllPass(
    xafStCase(
      "t21a-newtype-collapse-short",
      ("(newtype UserId\n" + "  i64)\n" + "(newtype Price\n" + "  f64\n" + "  amount)\n"),
      ("(newtype UserId i64)\n" + "(newtype Price f64 amount)\n"),
      flags
    ),
    xafStUnchanged(
      "t21a-newtype-one-line-and-module",
      ("(newtype UserId i64)\n" + "(newtype (Id a) i64)\n" + "(newtype (Cb !e) (fn (i64) i64 !e))\n" + "(newtype Port (i64 p (and (>= p 1) (<= p 65535))))\n" + "(newtype Buf (!vec i64))\n" + "(module acct\n" + "  (export UserId make-userid userid-val)\n" + "  (newtype UserId i64))\n"),
      flags
    ),
    xafStCase(
      "t21a-newtype-wrap-field-over-88",
      "(newtype AccountTransactionIdentifier (i64 p (and (>= p 1) (<= p 999999999))) transaction-id)\n",
      ("(newtype AccountTransactionIdentifier (i64 p (and (>= p 1) (<= p 999999999)))\n" + "  transaction-id)\n"),
      flags
    ),
    xafStCase(
      "t21a-newtype-wrap-base-and-field-over-88",
      "(newtype VeryLongAccountTransactionIdentifier (i64 p (and (>= p 1) (<= p 999999999999))) transaction-id)\n",
      ("(newtype VeryLongAccountTransactionIdentifier\n" + "  (i64 p (and (>= p 1) (<= p 999999999999)))\n" + "  transaction-id)\n"),
      flags
    ),
    (() => {
      const s1 = ("(newtype AccountTransactionIdentifier (i64 p (and (>= p 1) (<= p 999999999)))\n" + "  transaction-id)\n");
      const okIdem = xafStUnchanged("t21a-newtype-wrap-idempotent", s1, flags);
      const okBad = xafThreadBadHeadP("newtype");
      print(((al_truthy(okBad) ? "  [PASS] " : "[FAIL] ") + "t21a-newtype-thread-bad-head"));
      return (al_truthy(okIdem) ? okBad : null);
    })()
  );
}

