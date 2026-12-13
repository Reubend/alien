// [Alien pure view (ts) | 120 fns, 0 structs | 2 effectful]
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
function al_map_get_or(m: any, k: any, d: any): any { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
function al_vec_get_or(v: any, i: any, d: any): any { // negative i counts from the end; out of range returns default
  if (!Array.isArray(v)) throw new TypeError("vec-get-or: expected vec");
  const idx = al_idx(i);
  const k = idx < 0 ? v.length + idx : idx;
  return (k >= 0 && k < v.length) ? v[k] : d;
}
function al_int(x: any): any { // int: integers unchanged, f64 truncated toward zero, strings parsed leniently (leading space/tab/CR/LF skipped; "12abc" -> 12, "abc" -> 0)
  if (typeof x === "bigint") return x;
  if (typeof x === "number") { if (!Number.isFinite(x)) throw new RangeError("int of a non-finite float"); return BigInt(Math.trunc(x)); }
  if (typeof x === "string") { const m = /^[ \t\n\r]*([+-]?[0-9]+)/.exec(x); return m ? BigInt(m[1]) : 0n; }
  throw new TypeError("int: unsupported operand");
}
function al_div(a: any, b: any): any { // integers (BigInt): floored division (rounds toward -infinity); f64: true division; mixing is an error
  if (typeof a === "bigint" && typeof b === "bigint") {
    if (b === 0n) throw new Error("division by zero");
    const q = a / b; return (a % b !== 0n && (a < 0n) !== (b < 0n)) ? q - 1n : q;
  }
  if (typeof a === "number" && typeof b === "number") return a / b;
  throw new TypeError("Cannot mix integer and float operands");
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Lexicographically compare two strings byte-by-byte for deterministic candidate tie-breaking. */
export function xafDiscStrCmpLoop(a: string, b: string, i: bigint, na: bigint, nb: bigint): bigint {
  if (((i >= na) && (i >= nb))) {
    return 0n;
  } else if ((i >= na)) {
    return -1n;
  } else if ((i >= nb)) {
    return 1n;
  } else {
    const ca = al_at(a, i);
    const cb = al_at(b, i);
    if ((ca < cb)) {
      return -1n;
    } else if ((ca > cb)) {
      return 1n;
    } else {
      return xafDiscStrCmpLoop(a, b, al_wrap((i + 1n)), na, nb);
    }
  }
}

/** Compare two canonical template strings to guarantee deterministic MDL ranking order. */
export function xafDiscStrCmp(a: string, b: string): bigint {
  return xafDiscStrCmpLoop(a, b, 0n, al_len(a), al_len(b));
}

/** Check that a CLI argument consists solely of ASCII decimal digits. */
export function xafDiscAllDigitsP(s: string, i: bigint, n: bigint): boolean {
  if ((i >= n)) {
    return true;
  } else {
    const c = al_at(s, i);
    if (((c >= 48n) && (c <= 57n))) {
      return xafDiscAllDigitsP(s, al_wrap((i + 1n)), n);
    } else {
      return null;
    }
  }
}

/** Parse a bounded non-negative CLI integer (<= 9 digits, rejecting BigInt overflow). */
export function xafDiscParseNonnegInt(s: unknown): unknown {
  const n = al_len(s);
  if (((n > 0n) && (n <= 9n) && al_truthy(xafDiscAllDigitsP(s, 0n, n)))) {
    return [true, al_int(s)];
  } else {
    return [null, 0n];
  }
}

/** Verify that a `--discover-prefix` string contains only printable non-delimiter, non-slash ASCII bytes. */
export function xafDiscValidPrefixCharsP(s: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const c = al_at(s, i);
    if (((c > 32n) && (c < 127n) && (!al_truthy(xafDelimP(c))) && (!(c === 47n)))) {
      return xafDiscValidPrefixCharsP(s, al_wrap((i + 1n)), n);
    } else {
      return null;
    }
  }
}

/** Validate `--discover-prefix` so generated macro names are legal, non-reserved, non-gensym identifiers. */
export function xafDiscValidPrefixP(pfx: unknown): unknown {
  const n = al_len(pfx);
  if (((n === 0n) || (!(al_truthy(xafDiscValidPrefixCharsP(pfx, 0n, n)))))) {
    return null;
  } else {
    const sample = (pfx + "1");
    const low = stringDowncase(sample);
    return (
      (!al_truthy(xafAtomIsNumP(sample)))
        ? (
          al_truthy(xafValidMacroBinderP(low))
            ? (al_bool((!al_truthy(xafT2ReservedNameP(low)))) && al_bool((!al_truthy(xafIsGsSymP(low)))))
            : null
        )
        : null
    );
  }
}

/** Explicit-stack node counter that stops early once a subtree exceeds the size cap. */
export function xafDiscNodeCountLoop(stk: unknown, acc: unknown, cap: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else if ((acc > cap)) {
    return acc;
  } else {
    const nd = head(stk);
    const rem = tail(stk);
    const k = al_at(nd, 0n);
    const acc1 = al_wrap((acc + 1n));
    if (al_eq(k, sym("atom"))) {
      return xafDiscNodeCountLoop(rem, acc1, cap);
    } else if (al_eq(k, sym("quote"))) {
      return xafDiscNodeCountLoop(cons(xafItemNode(al_at(nd, 2n)), rem), acc1, cap);
    } else if ((al_eq(k, sym("list")) || al_eq(k, sym("vec")))) {
      return xafDiscNodeCountLoop(xafPushItemNodes(al_at(nd, 1n), rem), acc1, cap);
    } else if (al_eq(k, sym("dot"))) {
      return xafDiscNodeCountLoop(cons(xafItemNode(al_at(nd, 2n)), xafPushItemNodes(al_at(nd, 1n), rem)), acc1, cap);
    } else {
      return xafDiscNodeCountLoop(rem, acc1, cap);
    }
  }
}

/** Measure AST node count up to a cap to filter out tiny or oversized discovery sites quickly. */
export function xafDiscNodeCountCapped(nd: unknown, cap: unknown): unknown {
  return xafDiscNodeCountLoop([nd], 0n, cap);
}

/** Strip source spans and trivia from a list of CST items. */
export function xafDiscStripSpansItems(items: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return reverse(acc);
  } else {
    const nd2 = xafDiscStripSpans(xafItemNode(head(items)));
    return xafDiscStripSpansItems(tail(items), cons(xafMkItem(null, nd2, ""), acc));
  }
}

/** Remove original source spans and comments from a CST node to produce a clean synthetic template. */
export function xafDiscStripSpans(nd: unknown): unknown {
  const k = al_at(nd, 0n);
  if (al_eq(k, sym("atom"))) {
    return [sym("atom"), al_at(nd, 1n), al_at(nd, 2n), -1n, -1n, -1n, al_at(nd, 6n)];
  } else if (al_eq(k, sym("quote"))) {
    return [
      sym("quote"),
      al_at(nd, 1n),
      xafMkItem(null, xafDiscStripSpans(xafItemNode(al_at(nd, 2n))), ""),
      -1n,
      -1n,
      -1n
    ];
  } else if (al_eq(k, sym("list"))) {
    return xafMkListNode(xafDiscStripSpansItems(al_at(nd, 1n), null), null);
  } else if (al_eq(k, sym("vec"))) {
    return [sym("vec"), xafDiscStripSpansItems(al_at(nd, 1n), null), null, -1n, -1n, -1n];
  } else if (al_eq(k, sym("dot"))) {
    return [
      sym("dot"),
      xafDiscStripSpansItems(al_at(nd, 1n), null),
      xafMkItem(null, xafDiscStripSpans(xafItemNode(al_at(nd, 2n))), ""),
      null,
      -1n,
      -1n,
      -1n
    ];
  } else {
    return nd;
  }
}

/** Render list items into a canonical single-spaced string for template deduplication. */
export function xafDiscCanonItems(items: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const s = xafDiscCanonStr(xafItemNode(head(items)));
    const acc2 = ((acc === null) ? [s] : cons(s, cons(" ", acc)));
    return xafDiscCanonItems(tail(items), acc2);
  }
}

/** Serialize a normalized AST/template into a canonical string key for dedup and tie-breaking. */
export function xafDiscCanonStr(nd: unknown): unknown {
  const k = al_at(nd, 0n);
  if (al_eq(k, sym("atom"))) {
    return al_at(nd, 1n);
  } else if (al_eq(k, sym("quote"))) {
    return (al_at(nd, 1n) + xafDiscCanonStr(xafItemNode(al_at(nd, 2n))));
  } else if (al_eq(k, sym("list"))) {
    return ("(" + xafDiscCanonItems(al_at(nd, 1n), null) + ")");
  } else if (al_eq(k, sym("vec"))) {
    return ("#(" + xafDiscCanonItems(al_at(nd, 1n), null) + ")");
  } else if (al_eq(k, sym("dot"))) {
    return ("(" + xafDiscCanonItems(al_at(nd, 1n), null) + " . " + xafDiscCanonStr(xafItemNode(al_at(nd, 2n))) + ")");
  } else {
    return "";
  }
}

/** Remove a shadowed symbol from an alpha-renaming map if present. */
export function xafDiscDelIfHas(m: unknown, k: unknown): unknown {
  if (((!(k === null)) && m.has(k))) {
    return mapDel(m, k);
  } else {
    return m;
  }
}

/** Check whether a local binder node can be safely alpha-renamed to a fresh `vN#` auto-gensym. */
export function xafDiscFreshBinderP(nd: unknown, used: unknown): unknown {
  return (
    al_truthy(xafIsSymNode(nd))
      ? (
        al_truthy(xafValidMacroBinderP(al_at(nd, 2n)))
          ? (
            al_bool((!(al_truthy(xafIsCoreSymP(al_at(nd, 2n)))))) &&
            (al_bool((!al_truthy(xafIsGsNodeP(nd)))) && al_bool((!(used.has(al_at(nd, 2n))))))
          )
          : null
      )
      : null
  );
}

/** Alpha-normalize `lambda`/`bind` parameter lists (renaming binders when scoped discovery is active). */
export function xafDiscAlphaParams(pitems: unknown, rmap: unknown, used: unknown, gcnt: unknown, acc: unknown): unknown {
  if ((pitems === null)) {
    return [xafMkListNode(reverse(acc), null), rmap, used, gcnt];
  } else {
    const pn = xafItemNode(head(pitems));
    const nm = xafParamLhsSym(pn);
    if ((rmap.has(sym("scoped-binders")) && al_truthy(xafDiscFreshBinderP(pn, used)))) {
      const gs = ("v" + al_str(gcnt) + "#");
      return xafDiscAlphaParams(tail(pitems), mapPut(rmap, nm, gs), mapPut(used, nm, true), al_wrap((gcnt + 1n)), cons(xafMkSymItem(gs), acc));
    } else {
      return xafDiscAlphaParams(tail(pitems), xafDiscDelIfHas(rmap, nm), used, gcnt, cons(xafMkItem(null, xafDiscStripSpans(pn), ""), acc));
    }
  }
}

/** Drop pattern-bound symbols across a list of sub-patterns from the alpha-renaming map. */
export function xafDiscDelPatVarsItems(items: unknown, rmap: unknown): unknown {
  if ((items === null)) {
    return rmap;
  } else {
    return xafDiscDelPatVarsItems(tail(items), xafDiscDelPatVars(xafItemNode(head(items)), rmap));
  }
}

/** Remove `match` pattern binders from the alpha-renaming map so inner references stay unrenamed. */
export function xafDiscDelPatVars(patNd: unknown, rmap: unknown): unknown {
  const k = al_at(patNd, 0n);
  if (al_eq(k, sym("atom"))) {
    if (al_truthy(xafIsSymNode(patNd))) {
      const low = al_at(patNd, 2n);
      if ((al_equal(low, "_") || al_equal(low, "nil") || ((al_len(low) > 0n) && (al_at(low, 0n) === 58n)))) {
        return rmap;
      } else {
        return xafDiscDelIfHas(rmap, low);
      }
    } else {
      return rmap;
    }
  } else if (al_eq(k, sym("quote"))) {
    return rmap;
  } else if (al_eq(k, sym("vec"))) {
    return xafDiscDelPatVarsItems(al_at(patNd, 1n), rmap);
  } else if (al_eq(k, sym("dot"))) {
    return xafDiscDelPatVars(xafItemNode(al_at(patNd, 2n)), xafDiscDelPatVarsItems(al_at(patNd, 1n), rmap));
  } else if (al_eq(k, sym("list"))) {
    const items = al_at(patNd, 1n);
    if ((items === null)) {
      return rmap;
    } else {
      const hn = xafSymLow(xafItemNode(head(items)));
      if (al_equal(hn, "quote")) {
        return rmap;
      } else if ((al_equal(hn, ":") && pairp(tail(items)))) {
        return xafDiscDelPatVars(xafItemNode(head(tail(items))), rmap);
      } else if (al_equal(hn, "record")) {
        return xafT18DelRecPatVars(tail(items), rmap);
      } else {
        return xafDiscDelPatVarsItems(tail(items), rmap);
      }
    }
  } else {
    return rmap;
  }
}

/** Alpha-rename fresh `let`/`let*` binders to canonical `v0#`, `v1#`, ... auto-gensyms. */
export function xafDiscAlphaLetBnds(bitems: unknown, outerRmap: unknown, curRmap: unknown, usedOrig: unknown, gcnt: unknown, seqP: unknown, acc: unknown): unknown {
  if ((bitems === null)) {
    return [reverse(acc), curRmap, usedOrig, gcnt];
  } else {
    const bi = head(bitems);
    const bnd = xafItemNode(bi);
    if ((al_eq(al_at(bnd, 0n), sym("list")) && (xafListLen(al_at(bnd, 1n)) === 2n))) {
      const lhs = xafItemNode(head(al_at(bnd, 1n)));
      const rhs = xafItemNode(head(tail(al_at(bnd, 1n))));
      const evalRmap = (al_truthy(seqP) ? curRmap : outerRmap);
      const [rhs2, u1, g1] = xafDiscAlphaNode(rhs, evalRmap, usedOrig, gcnt);
      if (al_truthy(xafDiscFreshBinderP(lhs, u1))) {
        const sym_2 = al_at(lhs, 2n);
        const gs = ("v" + al_str(g1) + "#");
        const lhs2 = [sym("atom"), gs, gs, -1n, -1n, -1n, true];
        const nbnd = xafMkListNode([xafMkItem(null, lhs2, ""), xafMkItem(null, rhs2, "")], null);
        return xafDiscAlphaLetBnds(tail(bitems), outerRmap, mapPut(curRmap, sym_2, gs), mapPut(u1, sym_2, true), al_wrap((g1 + 1n)), seqP, cons(xafMkItem(null, nbnd, ""), acc));
      } else {
        const nm = xafBndLhsSym(bnd);
        const lhs2 = xafDiscStripSpans(lhs);
        const nbnd = xafMkListNode([xafMkItem(null, lhs2, ""), xafMkItem(null, rhs2, "")], null);
        return xafDiscAlphaLetBnds(tail(bitems), outerRmap, xafDiscDelIfHas(curRmap, nm), u1, g1, seqP, cons(xafMkItem(null, nbnd, ""), acc));
      }
    } else {
      return xafDiscAlphaLetBnds(tail(bitems), outerRmap, curRmap, usedOrig, gcnt, seqP, cons(xafMkItem(null, xafDiscStripSpans(bnd), ""), acc));
    }
  }
}

/** Alpha-normalize every item in a list, threading the fresh-gensym counter. */
export function xafDiscAlphaItems(items: unknown, rmap: unknown, usedOrig: unknown, gcnt: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return [reverse(acc), usedOrig, gcnt];
  } else {
    const [nd2, u1, g1] = xafDiscAlphaNode(xafItemNode(head(items)), rmap, usedOrig, gcnt);
    return xafDiscAlphaItems(tail(items), rmap, u1, g1, cons(xafMkItem(null, nd2, ""), acc));
  }
}

/** Alpha-normalize `case` clause bodies while preserving literal datum keys verbatim. */
export function xafDiscAlphaCaseCls(cls: unknown, rmap: unknown, usedOrig: unknown, gcnt: unknown, acc: unknown): unknown {
  if ((cls === null)) {
    return [reverse(acc), usedOrig, gcnt];
  } else {
    const cnd = xafItemNode(head(cls));
    if ((al_eq(al_at(cnd, 0n), sym("list")) && pairp(al_at(cnd, 1n)))) {
      const k2 = xafDiscStripSpans(xafItemNode(head(al_at(cnd, 1n))));
      const [b2, u1, g1] = xafDiscAlphaItems(tail(al_at(cnd, 1n)), rmap, usedOrig, gcnt, null);
      const nc = xafMkListNode(cons(xafMkItem(null, k2, ""), b2), null);
      return xafDiscAlphaCaseCls(tail(cls), rmap, u1, g1, cons(xafMkItem(null, nc, ""), acc));
    } else {
      return xafDiscAlphaCaseCls(tail(cls), rmap, usedOrig, gcnt, cons(xafMkItem(null, xafDiscStripSpans(cnd), ""), acc));
    }
  }
}

/** Alpha-normalize `match`/`recv-match` clause guards and bodies while respecting pattern shadowing. */
export function xafDiscAlphaMatchCls(cls: unknown, rmap: unknown, usedOrig: unknown, gcnt: unknown, acc: unknown): unknown {
  if ((cls === null)) {
    return [reverse(acc), usedOrig, gcnt];
  } else {
    const cnd = xafItemNode(head(cls));
    if ((al_eq(al_at(cnd, 0n), sym("list")) && pairp(al_at(cnd, 1n)) && pairp(tail(al_at(cnd, 1n))))) {
      const pat = xafItemNode(head(al_at(cnd, 1n)));
      const rmap2 = xafDiscDelPatVars(pat, rmap);
      const rest = tail(al_at(cnd, 1n));
      const [pat2, u0, gc0] = xafT18DiscAlphaPat(pat, rmap, usedOrig, gcnt);
      if ((al_equal(xafSymLow(xafItemNode(head(rest))), ":when") &&
        pairp(tail(rest)) &&
        pairp(tail(tail(rest))))) {
        const [g2, u1, gc1] = xafDiscAlphaNode(xafItemNode(head(tail(rest))), rmap2, u0, gc0);
        const [bd2, u2, gc2] = xafDiscAlphaItems(tail(tail(rest)), rmap2, u1, gc1, null);
        const nc = xafMkListNode(
          cons(xafMkItem(null, pat2, ""), cons(xafMkSymItem(":when"), cons(xafMkItem(null, g2, ""), bd2))),
          null
        );
        return xafDiscAlphaMatchCls(tail(cls), rmap, u2, gc2, cons(xafMkItem(null, nc, ""), acc));
      } else {
        const [bd2, u1, gc1] = xafDiscAlphaItems(rest, rmap2, u0, gc0, null);
        const nc = xafMkListNode(cons(xafMkItem(null, pat2, ""), bd2), null);
        return xafDiscAlphaMatchCls(tail(cls), rmap, u1, gc1, cons(xafMkItem(null, nc, ""), acc));
      }
    } else {
      return xafDiscAlphaMatchCls(tail(cls), rmap, usedOrig, gcnt, cons(xafMkItem(null, xafDiscStripSpans(cnd), ""), acc));
    }
  }
}

/** Normalize local binders to canonical `vN#` names so structurally identical expressions cluster together. */
export function xafDiscAlphaNode(nd: unknown, rmap: unknown, usedOrig: unknown, gcnt: unknown): unknown {
  const k = al_at(nd, 0n);
  if (al_eq(k, sym("atom"))) {
    if ((al_truthy(xafIsSymNode(nd)) && rmap.has(al_at(nd, 2n)))) {
      const gs = (rmap.get(al_at(nd, 2n)) ?? null);
      return [[sym("atom"), gs, gs, -1n, -1n, -1n, true], usedOrig, gcnt];
    } else {
      return [[sym("atom"), al_at(nd, 1n), al_at(nd, 2n), -1n, -1n, -1n, al_at(nd, 6n)], usedOrig, gcnt];
    }
  } else if (al_eq(k, sym("quote"))) {
    return [xafDiscStripSpans(nd), usedOrig, gcnt];
  } else if (al_eq(k, sym("list"))) {
    const items = al_at(nd, 1n);
    if ((items === null)) {
      return [xafMkListNode(null, null), usedOrig, gcnt];
    } else {
      const hn = xafSymLow(xafItemNode(head(items)));
      if (al_equal(hn, "quote")) {
        return [xafDiscStripSpans(nd), usedOrig, gcnt];
      } else if (((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) &&
        (xafListLen(items) >= 3n) &&
        al_eq(al_at(xafItemNode(head(tail(items))), 0n), sym("list")))) {
        const [b2, r2, u1, g1] = xafDiscAlphaLetBnds(al_at(xafItemNode(head(tail(items))), 1n), rmap, rmap, usedOrig, gcnt, al_equal(hn, "let*"), null);
        const [bd2, u2, g2] = xafDiscAlphaItems(tail(tail(items)), r2, u1, g1, null);
        return [xafMkListNode(
          cons(
            xafMkItem(null, xafDiscStripSpans(xafItemNode(head(items))), ""),
            cons(xafMkItem(null, xafMkListNode(b2, null), ""), bd2)
          ),
          null
        ), u2, g2];
      } else if ((al_equal(hn, "lambda") &&
        (xafListLen(items) >= 3n) &&
        al_eq(al_at(xafItemNode(head(tail(items))), 0n), sym("list")))) {
        const [ps2, rmap2, u1, g1] = xafDiscAlphaParams(al_at(xafItemNode(head(tail(items))), 1n), rmap, usedOrig, gcnt, null);
        const [lhdr, lbody] = xafSkipLambdaHeader(tail(tail(items)));
        const lhdr2 = xafDiscStripSpansItems(lhdr, null);
        const [bd2, u2, g2] = xafDiscAlphaItems(lbody, rmap2, u1, g1, null);
        return [xafMkListNode(
          cons(
            xafMkItem(null, xafDiscStripSpans(xafItemNode(head(items))), ""),
            cons(xafMkItem(null, ps2, ""), xafAppend(lhdr2, bd2))
          ),
          null
        ), u2, g2];
      } else if (((al_equal(hn, "mv-let") || al_equal(hn, "bind")) &&
        (xafListLen(items) >= 4n) &&
        al_eq(al_at(xafItemNode(head(tail(items))), 0n), sym("list")))) {
        const [p2, u1, g1] = xafDiscAlphaNode(xafItemNode(nth(2n, items)), rmap, usedOrig, gcnt);
        const [vs2, rmap2, u2, g2] = xafDiscAlphaParams(al_at(xafItemNode(head(tail(items))), 1n), rmap, u1, g1, null);
        const [bd2, u3, g3] = xafDiscAlphaItems(tail(tail(tail(items))), rmap2, u2, g2, null);
        return [xafMkListNode(
          cons(
            xafMkItem(null, xafDiscStripSpans(xafItemNode(head(items))), ""),
            cons(xafMkItem(null, vs2, ""), cons(xafMkItem(null, p2, ""), bd2))
          ),
          null
        ), u3, g3];
      } else if ((al_equal(hn, "case") && (xafListLen(items) >= 2n))) {
        const [k2, u1, g1] = xafDiscAlphaNode(xafItemNode(head(tail(items))), rmap, usedOrig, gcnt);
        const [c2, u2, g2] = xafDiscAlphaCaseCls(tail(tail(items)), rmap, u1, g1, null);
        return [xafMkListNode(
          cons(
            xafMkItem(null, xafDiscStripSpans(xafItemNode(head(items))), ""),
            cons(xafMkItem(null, k2, ""), c2)
          ),
          null
        ), u2, g2];
      } else if ((al_equal(hn, "match") && (xafListLen(items) >= 2n))) {
        const [s2, u1, g1] = xafDiscAlphaNode(xafItemNode(head(tail(items))), rmap, usedOrig, gcnt);
        const [c2, u2, g2] = xafDiscAlphaMatchCls(tail(tail(items)), rmap, u1, g1, null);
        return [xafMkListNode(
          cons(
            xafMkItem(null, xafDiscStripSpans(xafItemNode(head(items))), ""),
            cons(xafMkItem(null, s2, ""), c2)
          ),
          null
        ), u2, g2];
      } else if (al_equal(hn, "recv-match")) {
        const [c2, u1, g1] = xafDiscAlphaMatchCls(tail(items), rmap, usedOrig, gcnt, null);
        return [xafMkListNode(cons(xafMkItem(null, xafDiscStripSpans(xafItemNode(head(items))), ""), c2), null), u1, g1];
      } else if ((al_equal(hn, "if-some") ||
        al_equal(hn, "when-some") ||
        al_equal(hn, "if-match") ||
        al_equal(hn, "when-match"))) {
        return xafT18DiscAlphaForm(hn, items, rmap, usedOrig, gcnt);
      } else {
        const [xs2, u1, g1] = xafDiscAlphaItems(items, rmap, usedOrig, gcnt, null);
        return [xafMkListNode(xs2, null), u1, g1];
      }
    }
  } else {
    return [xafDiscStripSpans(nd), usedOrig, gcnt];
  }
}

/** Entry point for alpha-normalizing a candidate site (optionally renaming lambda/bind parameters in scoped mode). */
export function xafDiscAlphaNorm(nd: unknown, scopedP: unknown): unknown {
  const [nd2, u, g] = xafDiscAlphaNode(nd, (al_truthy(scopedP) ? mapPut(new Map(), sym("scoped-binders"), true) : new Map()), new Map(), 0n);
  return nd2;
}

/** Push reversed items as `'enter` frames onto the discovery DFS stack in source order. */
export function xafDiscPushRevFrames(ritems: unknown, bound: unknown, fctx: unknown, stk: unknown): unknown {
  if ((ritems === null)) {
    return stk;
  } else {
    return xafDiscPushRevFrames(tail(ritems), bound, fctx, cons([sym("enter"), xafItemNode(head(ritems)), bound, fctx], stk));
  }
}

/** Schedule a list of expression items for left-to-right preorder DFS site extraction. */
export function xafDiscPushItems(items: unknown, bound: unknown, fctx: unknown, stk: unknown): unknown {
  return xafDiscPushRevFrames(reverse(items), bound, fctx, stk);
}

/** Collect `(rhs . eval-bound)` pairs and the body scope for `let`/`let*`/`par-let` during site extraction. */
export function xafDiscPrepLetBnds(bitems: unknown, evalBound: unknown, curBound: unknown, seqP: unknown, acc: unknown): unknown {
  if ((bitems === null)) {
    return [reverse(acc), curBound];
  } else {
    const bnd = xafItemNode(head(bitems));
    if ((al_eq(al_at(bnd, 0n), sym("list")) && (xafListLen(al_at(bnd, 1n)) === 2n))) {
      const lhsIt = head(al_at(bnd, 1n));
      const rhsNd = xafItemNode(head(tail(al_at(bnd, 1n))));
      const nm = xafBndLhsSym(bnd);
      const tag = (al_truthy(xafLhsIsUniqP(xafItemNode(lhsIt), curBound)) ? sym("uniq") : true);
      const eb = (al_truthy(seqP) ? curBound : evalBound);
      const nb = ((nm === null) ? curBound : mapPut(curBound, nm, tag));
      return xafDiscPrepLetBnds(tail(bitems), evalBound, nb, seqP, cons(cons(rhsNd, eb), acc));
    } else {
      return xafDiscPrepLetBnds(tail(bitems), evalBound, curBound, seqP, acc);
    }
  }
}

/** Push reversed `(node . bound)` pairs onto the discovery DFS stack. */
export function xafDiscPushPairsRev(rpairs: unknown, fctx: unknown, stk: unknown): unknown {
  if ((rpairs === null)) {
    return stk;
  } else {
    const p = head(rpairs);
    return xafDiscPushPairsRev(tail(rpairs), fctx, cons([sym("enter"), head(p), tail(p), fctx], stk));
  }
}

/** Schedule `case` clause body expressions onto the discovery DFS stack. */
export function xafDiscPushCaseCls(rcls: unknown, bound: unknown, fctx: unknown, stk: unknown): unknown {
  if ((rcls === null)) {
    return stk;
  } else {
    const cnd = xafItemNode(head(rcls));
    if ((al_eq(al_at(cnd, 0n), sym("list")) && pairp(al_at(cnd, 1n)))) {
      return xafDiscPushCaseCls(tail(rcls), bound, fctx, xafDiscPushItems(tail(al_at(cnd, 1n)), bound, fctx, stk));
    } else {
      return xafDiscPushCaseCls(tail(rcls), bound, fctx, stk);
    }
  }
}

/** Schedule `match`/`recv-match` clause guards and bodies with pattern variables bound. */
export function xafDiscPushMatchCls(rcls: unknown, bound: unknown, fctx: unknown, stk: unknown): unknown {
  if ((rcls === null)) {
    return stk;
  } else {
    const cnd = xafItemNode(head(rcls));
    if ((al_eq(al_at(cnd, 0n), sym("list")) && pairp(al_at(cnd, 1n)) && pairp(tail(al_at(cnd, 1n))))) {
      const patNd = xafItemNode(head(al_at(cnd, 1n)));
      const b1 = xafBindPatSpecials(patNd, bound);
      const b2 = xafBindPatVars(patNd, b1);
      const dflts = reverse(xafT18PatDfltItems(patNd, null));
      const rest = tail(al_at(cnd, 1n));
      if ((al_equal(xafSymLow(xafItemNode(head(rest))), ":when") &&
        pairp(tail(rest)) &&
        pairp(tail(tail(rest))))) {
        const __th_1 = stk;
        const __th_2 = xafDiscPushItems(tail(tail(rest)), b2, fctx, __th_1);
        const __th_3 = cons([sym("enter"), xafItemNode(head(tail(rest))), b2, fctx], __th_2);
        const __th_4 = xafDiscPushItems(dflts, bound, fctx, __th_3);
        return xafDiscPushMatchCls(tail(rcls), bound, fctx, __th_4);
      } else {
        return xafDiscPushMatchCls(tail(rcls), bound, fctx, xafDiscPushItems(dflts, bound, fctx, xafDiscPushItems(rest, b2, fctx, stk)));
      }
    } else {
      return xafDiscPushMatchCls(tail(rcls), bound, fctx, stk);
    }
  }
}

/** Schedule all test and body expressions of `cond` clauses onto the discovery DFS stack. */
export function xafDiscPushCondCls(rcls: unknown, bound: unknown, fctx: unknown, stk: unknown): unknown {
  if ((rcls === null)) {
    return stk;
  } else {
    const cnd = xafItemNode(head(rcls));
    if (al_eq(al_at(cnd, 0n), sym("list"))) {
      return xafDiscPushCondCls(tail(rcls), bound, fctx, xafDiscPushItems(al_at(cnd, 1n), bound, fctx, stk));
    } else {
      return xafDiscPushCondCls(tail(rcls), bound, fctx, stk);
    }
  }
}

/**
 * ->> steps: the expander never macro-expands a symbol step head, so never record
 * the step node itself as a fold site; only its argument subtrees.
 */
export function xafDiscPushThreadSteps(rsteps: unknown, bound: unknown, fctx: unknown, stk: unknown): unknown {
  if ((rsteps === null)) {
    return stk;
  } else {
    const snd = xafItemNode(head(rsteps));
    if ((al_eq(al_at(snd, 0n), sym("list")) &&
      pairp(al_at(snd, 1n)) &&
      al_truthy(xafIsSymNode(xafItemNode(head(al_at(snd, 1n))))))) {
      return xafDiscPushThreadSteps(tail(rsteps), bound, fctx, xafDiscPushItems(tail(al_at(snd, 1n)), bound, fctx, stk));
    } else if (al_eq(al_at(snd, 0n), sym("list"))) {
      return xafDiscPushThreadSteps(tail(rsteps), bound, fctx, cons([sym("enter"), snd, bound, fctx], stk));
    } else {
      return xafDiscPushThreadSteps(tail(rsteps), bound, fctx, stk);
    }
  }
}

/** Skip non-expression forms, quotes, contracts, defs, trait/impl declarations, and user/Tier-1 macros during discovery site extraction. */
export function xafDiscSkipFormP(hn: unknown, bound: unknown): unknown {
  return (
    al_equal(hn, "quote")
      ? true
      : (
        al_equal(hn, "quasiquote")
          ? true
          : (
            al_equal(hn, "unquote")
              ? true
              : (
                al_equal(hn, "unquote-splicing")
                  ? true
                  : (
                    al_equal(hn, "defmacro")
                      ? true
                      : (
                        al_equal(hn, "__xa_vec_lit")
                          ? true
                          : (
                            al_equal(hn, "struct")
                              ? true
                              : (
                                al_equal(hn, "defstruct")
                                  ? true
                                  : (
                                    al_equal(hn, "data")
                                      ? true
                                      : (
                                        al_equal(hn, "export")
                                          ? true
                                          : (
                                            al_equal(hn, "import")
                                              ? true
                                              : (
                                                al_equal(hn, "extern-c")
                                                  ? true
                                                  : (
                                                    al_equal(hn, "export-c")
                                                      ? true
                                                      : (
                                                        al_equal(hn, "law")
                                                          ? true
                                                          : (
                                                            al_equal(hn, "bidi-law")
                                                              ? true
                                                              : (
                                                                al_equal(hn, "verify-theorem")
                                                                  ? true
                                                                  : (
                                                                    al_equal(hn, "requires")
                                                                      ? true
                                                                      : (
                                                                        al_equal(hn, "ensures")
                                                                          ? true
                                                                          : (
                                                                            al_equal(hn, "decreases")
                                                                              ? true
                                                                              : (
                                                                                al_equal(hn, "invariant")
                                                                                  ? true
                                                                                  : (
                                                                                    al_equal(hn, "def")
                                                                                      ? true
                                                                                      : (
                                                                                        al_equal(hn, "defun")
                                                                                          ? true
                                                                                          : (
                                                                                            al_equal(hn, "def-")
                                                                                              ? true
                                                                                              : (
                                                                                                al_equal(hn, "defun-local")
                                                                                                  ? true
                                                                                                  : al_or(
                                                                                                    (al_truthy(xafTraitImplHeadP(hn)) ? al_bool(((bound.get(hn) ?? null) === null)) : null),
                                                                                                    () => al_or(xafIsUserMacP(hn, bound), () => xafIsT1ActiveHeadP(hn, bound))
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

/**
 * Explicit-stack DFS over expressions inside a file.
 * Records raw sites #(file-idx in-id nd bound fctx fn-has-cmts file-has-int) in sites-rev and out-id in out-map[in-id].
 */
export function xafDiscWalkLoop(stk: unknown, fileIdx: unknown, fnHasCmts: unknown, fileHasInt: unknown, seq: unknown, sitesRev: unknown, outMap: unknown): unknown {
  if ((stk === null)) {
    return [seq, sitesRev, outMap];
  } else {
    const fr = head(stk);
    const rem = tail(stk);
    const tag = al_at(fr, 0n);
    if (al_eq(tag, sym("exit"))) {
      return xafDiscWalkLoop(rem, fileIdx, fnHasCmts, fileHasInt, seq, sitesRev, mapPut(outMap, al_at(fr, 1n), seq));
    } else {
      const nd = al_at(fr, 1n);
      const bound = al_at(fr, 2n);
      const fctx = al_at(fr, 3n);
      const k = al_at(nd, 0n);
      if ((!(al_eq(k, sym("list"))))) {
        return xafDiscWalkLoop(rem, fileIdx, fnHasCmts, fileHasInt, seq, sitesRev, outMap);
      } else {
        const items = al_at(nd, 1n);
        if ((items === null)) {
          return xafDiscWalkLoop(rem, fileIdx, fnHasCmts, fileHasInt, seq, sitesRev, outMap);
        } else {
          const hd = xafItemNode(head(items));
          const hn = xafSymLow(hd);
          if (al_truthy(xafDiscSkipFormP(hn, bound))) {
            return xafDiscWalkLoop(rem, fileIdx, fnHasCmts, fileHasInt, seq, sitesRev, outMap);
          } else {
            const inId = al_wrap((seq + 1n));
            const recOk = (al_bool((!(hn === null))) && al_bool((!al_truthy(xafT2BadTmplHeadP(hd)))));
            const sites2 = (
              al_truthy(recOk)
                ? cons([fileIdx, inId, nd, bound, fctx, fnHasCmts, fileHasInt], sitesRev)
                : sitesRev
            );
            const rem1 = cons([sym("exit"), inId], rem);
            const stk2 = (((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) &&
              (xafListLen(items) >= 3n) &&
              al_eq(al_at(xafItemNode(head(tail(items))), 0n), sym("list"))) ? (() => {
              const [rhsPairs, nb] = xafDiscPrepLetBnds(al_at(xafItemNode(head(tail(items))), 1n), bound, bound, al_equal(hn, "let*"), null);
              const s1 = xafDiscPushItems(tail(tail(items)), nb, fctx, rem1);
              return xafDiscPushPairsRev(reverse(rhsPairs), fctx, s1);
            })() : (((al_equal(hn, "mv-let") || al_equal(hn, "bind")) &&
              (xafListLen(items) >= 4n) &&
              al_eq(al_at(xafItemNode(head(tail(items))), 0n), sym("list"))) ? (() => {
              const b2 = xafBindParamsMap(al_at(xafItemNode(head(tail(items))), 1n), bound);
              const s1 = xafDiscPushItems(tail(tail(tail(items))), b2, fctx, rem1);
              return cons([sym("enter"), xafItemNode(nth(2n, items)), bound, fctx], s1);
            })() : ((al_equal(hn, "lambda") &&
              (xafListLen(items) >= 3n) &&
              al_truthy(xafParamSpecNodeP(xafItemNode(head(tail(items)))))) ? (() => {
              const b2 = xafBindParamSpec(xafItemNode(head(tail(items))), bound);
              const [_lhdr, lbody] = xafSkipLambdaHeader(tail(tail(items)));
              return xafDiscPushItems(lbody, b2, fctx, rem1);
            })() : ((al_equal(hn, "case") && (xafListLen(items) >= 2n)) ? (() => {
              const s1 = xafDiscPushCaseCls(reverse(tail(tail(items))), bound, fctx, rem1);
              return cons([sym("enter"), xafItemNode(head(tail(items))), bound, fctx], s1);
            })() : ((al_equal(hn, "match") && (xafListLen(items) >= 2n)) ? (() => {
              const s1 = xafDiscPushMatchCls(reverse(tail(tail(items))), bound, fctx, rem1);
              return cons([sym("enter"), xafItemNode(head(tail(items))), bound, fctx], s1);
            })() : (al_equal(hn, "recv-match") ? xafDiscPushMatchCls(reverse(tail(items)), bound, fctx, rem1) : ((al_equal(hn, "if-some") ||
              al_equal(hn, "when-some") ||
              al_equal(hn, "if-match") ||
              al_equal(hn, "when-match")) ? xafT18DiscPushForm(hn, items, bound, fctx, rem1) : (al_equal(hn, "cond") ? xafDiscPushCondCls(reverse(tail(items)), bound, fctx, rem1) : ((al_equal(hn, "->>") && pairp(tail(items))) ? (() => {
              const s1 = xafDiscPushThreadSteps(reverse(tail(tail(items))), bound, fctx, rem1);
              return cons([sym("enter"), xafItemNode(head(tail(items))), bound, fctx], s1);
            })() : xafDiscPushItems(((hn === null) ? items : tail(items)), bound, fctx, rem1))))))))));
            return xafDiscWalkLoop(stk2, fileIdx, fnHasCmts, fileHasInt, inId, sites2, outMap);
          }
        }
      }
    }
  }
}

/** Attach each site's DFS exit timestamp (`out-id`) for O(1) non-overlapping match skipping. */
export function xafDiscFinalizeSites(rawSites: unknown, outMap: unknown, acc: unknown): unknown {
  if ((rawSites === null)) {
    return acc;
  } else {
    const s = head(rawSites);
    const inId = al_at(s, 1n);
    const outId = (outMap.get(inId) ?? null);
    return xafDiscFinalizeSites(tail(rawSites), outMap, cons(
      [
        al_at(s, 0n),
        inId,
        ((outId === null) ? inId : outId),
        al_at(s, 2n),
        al_at(s, 3n),
        al_at(s, 4n),
        al_at(s, 5n),
        al_at(s, 6n),
        0n
      ],
      acc
    ));
  }
}

/** Collect every symbol occurring anywhere in a file so generated macro names never collide. */
export function xafDiscCollectSymsLoop(stk: unknown, used: unknown): unknown {
  if ((stk === null)) {
    return used;
  } else {
    const nd = head(stk);
    const rem = tail(stk);
    const k = al_at(nd, 0n);
    if (al_eq(k, sym("atom"))) {
      if (al_truthy(xafIsSymNode(nd))) {
        return xafDiscCollectSymsLoop(rem, mapPut(used, al_at(nd, 2n), true));
      } else {
        return xafDiscCollectSymsLoop(rem, used);
      }
    } else if (al_eq(k, sym("quote"))) {
      return xafDiscCollectSymsLoop(cons(xafItemNode(al_at(nd, 2n)), rem), used);
    } else if ((al_eq(k, sym("list")) || al_eq(k, sym("vec")))) {
      return xafDiscCollectSymsLoop(xafPushItemNodes(al_at(nd, 1n), rem), used);
    } else if (al_eq(k, sym("dot"))) {
      return xafDiscCollectSymsLoop(xafPushItemNodes(al_at(nd, 1n), cons(xafItemNode(al_at(nd, 2n)), rem)), used);
    } else {
      return xafDiscCollectSymsLoop(rem, used);
    }
  }
}

/** Walk top-level definitions in a file, updating import fold contexts and extracting expression sites from function bodies. */
export function xafDiscCollectTopForms(items: unknown, bound: unknown, fctx: unknown, mmods: unknown, mexports: unknown, aconf: unknown, fileIdx: unknown, seq: unknown, sitesRev: unknown, outMap: unknown): unknown {
  if ((items === null)) {
    return [seq, sitesRev, outMap];
  } else {
    const nd = xafItemNode(head(items));
    if ((al_eq(al_at(nd, 0n), sym("list")) && pairp(al_at(nd, 1n)))) {
      const xs = al_at(nd, 1n);
      const hn = xafSymLow(xafItemNode(head(xs)));
      if (al_equal(hn, "import")) {
        const fctx2 = xafApplyImportToFctx(nd, fctx, mmods, mexports, aconf);
        const b2 = mapPut(bound, "__xaf_fold_ctx__", fctx2);
        return xafDiscCollectTopForms(tail(items), b2, fctx2, mmods, mexports, aconf, fileIdx, seq, sitesRev, outMap);
      } else if ((al_truthy(xafDefunHeadP(hn)) &&
        (xafListLen(xs) >= 4n) &&
        al_truthy(xafParamSpecNodeP(xafItemNode(nth(2n, xs)))))) {
        const hdrNd = xafItemNode(head(tail(xs)));
        const pNd = xafItemNode(nth(2n, xs));
        const b1 = (
          al_eq(al_at(hdrNd, 0n), sym("list"))
            ? mapPut(bound, "__xaf_fn_tparams__", xafTypeHdrTparams(hdrNd))
            : bound
        );
        const b2 = xafBindParamSpec(pNd, b1);
        const fnHasCmts = xafCstHasCmtsP(nd);
        const fnHasInt = xafHasInternalSymLoop([nd]);
        const [hdr, rest1] = xafSkipDefunHeader(tail(tail(tail(xs))));
        const [ctrs, body] = xafSkipDefunContracts(rest1, null);
        const stk0 = xafDiscPushItems(body, b2, fctx, null);
        const [seq2, sites2, om2] = xafDiscWalkLoop(stk0, fileIdx, fnHasCmts, fnHasInt, seq, sitesRev, outMap);
        return xafDiscCollectTopForms(tail(items), bound, fctx, mmods, mexports, aconf, fileIdx, seq2, sites2, om2);
      } else {
        return xafDiscCollectTopForms(tail(items), bound, fctx, mmods, mexports, aconf, fileIdx, seq, sitesRev, outMap);
      }
    } else {
      return xafDiscCollectTopForms(tail(items), bound, fctx, mmods, mexports, aconf, fileIdx, seq, sitesRev, outMap);
    }
  }
}

/** Parse all input files, extract expression sites with lexical contexts, and collect all used symbol names. */
export function xafDiscParseAllFiles(srcPairs: unknown, fileIdx: unknown, accSites: unknown, used: unknown): unknown {
  if ((srcPairs === null)) {
    return [true, reverse(accSites), used];
  } else {
    const pair = head(srcPairs);
    const path = head(pair);
    const src = tail(pair);
    const [ok, items, trail] = xafParseCst(src);
    if ((ok === null)) {
      return [null, ("alien-fmt parse error in " + path + ": " + items), used];
    } else {
      const hasUq = xafItemsHaveUqOrImpLoop(items, null);
      const initB = (al_truthy(hasUq) ? mapPut(new Map(), "__xaf_uq_file__", true) : new Map());
      const [b0, mmods, mexports] = xafCollectMacrosWithMods(items, initB);
      const fctx0 = xafBuildFoldCtxInit(items, null, null);
      const aconf = xafCollectAliasConflicts(items, mmods, new Map());
      const b1 = mapPut(mapPut(mapPut(mapPut(b0, "__xaf_mmods__", mmods), "__xaf_mexports__", mexports), "__xaf_file_topdefs__", al_at(fctx0, 2n)), "__xaf_fold_ctx__", fctx0);
      const u1 = xafPutStrList(
        mapKeys(al_at(fctx0, 2n)),
        xafPutStrList(mapKeys(al_at(fctx0, 3n)), xafPutStrList(mapKeys(mmods), used))
      );
      const u2 = xafDiscCollectSymsLoop(xafPushItemNodes(items, null), u1);
      const [seq, sitesRev, outMap] = xafDiscCollectTopForms(items, b1, fctx0, mmods, mexports, aconf, fileIdx, 0n, null, new Map());
      const fsites = xafDiscFinalizeSites(sitesRev, outMap, null);
      const acc2 = xafRevAppend(fsites, accSites);
      return xafDiscParseAllFiles(tail(srcPairs), al_wrap((fileIdx + 1n)), acc2, u2);
    }
  }
}

/** Produce the skeleton token for an atom (preserving gensyms, booleans, keywords, and optionally short literals). */
export function xafDiscSkelAtom(nd: unknown, exactLitP: unknown): unknown {
  const raw = al_at(nd, 1n);
  const low = al_at(nd, 2n);
  if (al_truthy(xafIsGsNodeP(nd))) {
    return low;
  } else if ((al_equal(low, "nil") || al_equal(low, "t"))) {
    return low;
  } else if (((al_len(raw) > 0n) && (al_at(raw, 0n) === 58n))) {
    return low;
  } else if (((al_len(raw) > 0n) && (al_at(raw, 0n) === 34n))) {
    if ((al_truthy(exactLitP) && (al_len(raw) <= 18n))) {
      return raw;
    } else {
      return "$S";
    }
  } else if (al_truthy(xafAtomIsNumP(raw))) {
    if (al_truthy(exactLitP)) {
      return raw;
    } else {
      return "$N";
    }
  } else {
    return "_";
  }
}

/** Build the skeleton string for a `let`/`let*` binding header. */
export function xafDiscSkelLetBnds(bitems: unknown, d: unknown, exactLitP: unknown, maskRhsP: unknown, acc: unknown): unknown {
  if ((bitems === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const bnd = xafItemNode(head(bitems));
    const s = (
      (al_eq(al_at(bnd, 0n), sym("list")) && (xafListLen(al_at(bnd, 1n)) === 2n))
        ? (() => {
          const lhs = xafItemNode(head(al_at(bnd, 1n)));
          const rhs = xafItemNode(head(tail(al_at(bnd, 1n))));
          const ls = (al_truthy(xafIsGsNodeP(lhs)) ? al_at(lhs, 2n) : "_");
          const rs = (al_truthy(maskRhsP) ? "_" : xafDiscSkel(rhs, al_wrap((d - 1n)), exactLitP));
          return ("(" + ls + " " + rs + ")");
        })()
        : "_"
    );
    const acc2 = ((acc === null) ? [s] : cons(s, cons(" ", acc)));
    return xafDiscSkelLetBnds(tail(bitems), d, exactLitP, maskRhsP, acc2);
  }
}

/** Build the skeleton string for `cond` clauses at a bounded depth. */
export function xafDiscSkelCondCls(cls: unknown, d: unknown, exactLitP: unknown, acc: unknown): unknown {
  if ((cls === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const cnd = xafItemNode(head(cls));
    const s = (
      al_eq(al_at(cnd, 0n), sym("list"))
        ? ("(" + xafDiscSkelItems(al_at(cnd, 1n), al_wrap((d - 1n)), exactLitP, null) + ")")
        : "_"
    );
    const acc2 = ((acc === null) ? [s] : cons(s, cons(" ", acc)));
    return xafDiscSkelCondCls(tail(cls), d, exactLitP, acc2);
  }
}

/** Build the space-separated skeleton string for a sequence of CST items. */
export function xafDiscSkelItems(items: unknown, d: unknown, exactLitP: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const s = xafDiscSkel(xafItemNode(head(items)), d, exactLitP);
    const acc2 = ((acc === null) ? [s] : cons(s, cons(" ", acc)));
    return xafDiscSkelItems(tail(items), d, exactLitP, acc2);
  }
}

/** Compute a depth-bounded structural skeleton key to bucket potentially anti-unifiable sites. */
export function xafDiscSkel(nd: unknown, d: unknown, exactLitP: unknown): unknown {
  const k = al_at(nd, 0n);
  if ((d <= 0n)) {
    if (al_eq(k, sym("atom"))) {
      const low = al_at(nd, 2n);
      if ((al_truthy(xafIsGsNodeP(nd)) || al_equal(low, "nil") || al_equal(low, "t"))) {
        return low;
      } else {
        return "_";
      }
    } else if ((al_eq(k, sym("quote")) && al_equal(al_at(nd, 1n), "'"))) {
      return "'_";
    } else {
      return "_";
    }
  } else if (al_eq(k, sym("atom"))) {
    return xafDiscSkelAtom(nd, exactLitP);
  } else if (al_eq(k, sym("quote"))) {
    if (al_equal(al_at(nd, 1n), "'")) {
      const in_ = xafItemNode(al_at(nd, 2n));
      if ((al_eq(al_at(in_, 0n), sym("atom")) && (al_truthy(exactLitP) || (d >= 2n)))) {
        return ("'" + al_at(in_, 1n));
      } else {
        return "'_";
      }
    } else {
      return "_";
    }
  } else if (al_eq(k, sym("list"))) {
    const items = al_at(nd, 1n);
    if ((items === null)) {
      return "()";
    } else {
      const hd = xafItemNode(head(items));
      const hn = xafSymLow(hd);
      if (al_equal(hn, "quote")) {
        if (((xafListLen(items) === 2n) && al_eq(al_at(xafItemNode(head(tail(items))), 0n), sym("atom")))) {
          return ("'" + al_at(xafItemNode(head(tail(items))), 1n));
        } else {
          return "'_";
        }
      } else if (((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) &&
        (xafListLen(items) >= 3n) &&
        al_eq(al_at(xafItemNode(head(tail(items))), 0n), sym("list")))) {
        const bs = xafDiscSkelLetBnds(al_at(xafItemNode(head(tail(items))), 1n), d, exactLitP, null, null);
        const bds = xafDiscSkelItems(tail(tail(items)), al_wrap((d - 1n)), exactLitP, null);
        return ("(" + hn + " (" + bs + ") " + bds + ")");
      } else if ((al_equal(hn, "cond") && pairp(tail(items)))) {
        return ("(cond " + xafDiscSkelCondCls(tail(items), d, exactLitP, null) + ")");
      } else {
        const hs = ((hn === null) ? xafDiscSkel(hd, al_wrap((d - 1n)), exactLitP) : al_at(hd, 1n));
        const as = (
          (tail(items) === null)
            ? ""
            : (" " + xafDiscSkelItems(tail(items), al_wrap((d - 1n)), exactLitP, null))
        );
        return ("(" + hs + as + ")");
      }
    }
  } else {
    return "_";
  }
}

/** Coarse skeleton focusing on let-body or first-child/if-guard shape. */
export function xafDiscSkelCoarse(nd: unknown): unknown {
  const items = al_at(nd, 1n);
  const hd = xafItemNode(head(items));
  const hn = xafSymLow(hd);
  const n = xafListLen(items);
  if (((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) &&
    (n >= 3n) &&
    al_eq(al_at(xafItemNode(head(tail(items))), 0n), sym("list")))) {
    const bs = xafDiscSkelLetBnds(al_at(xafItemNode(head(tail(items))), 1n), 1n, null, true, null);
    const bds = xafDiscSkelItems(tail(tail(items)), 2n, null, null);
    return ("1:(" + hn + " (" + bs + ") " + bds + ")");
  } else if ((al_equal(hn, "if") && (n === 4n))) {
    const ts = xafDiscSkel(xafItemNode(head(tail(items))), 1n, null);
    const s1 = xafDiscSkel(xafItemNode(nth(2n, items)), 0n, null);
    const s2 = xafDiscSkel(xafItemNode(nth(3n, items)), 0n, null);
    return ("1:(if " + ts + " " + s1 + " " + s2 + ")");
  } else if ((n >= 2n)) {
    const a0 = xafDiscSkel(xafItemNode(head(tail(items))), 1n, null);
    return ("1:(" + al_at(hd, 1n) + "/" + al_str(n) + " " + a0 + ")");
  } else {
    return null;
  }
}

/** Compute an extra shallow skeleton key capturing `let`/`let*` shape and `if`-with-nil/t idioms. */
export function xafDiscSkelExtra(nd: unknown): unknown {
  const items = al_at(nd, 1n);
  const hd = xafItemNode(head(items));
  const hn = xafSymLow(hd);
  const n = xafListLen(items);
  if (((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) &&
    (n >= 3n) &&
    al_eq(al_at(xafItemNode(head(tail(items))), 0n), sym("list")))) {
    const bs = xafDiscSkelLetBnds(al_at(xafItemNode(head(tail(items))), 1n), 1n, null, true, null);
    const bds = xafDiscSkelItems(tail(tail(items)), 1n, null, null);
    return ("4:(" + hn + " (" + bs + ") " + bds + ")");
  } else if ((al_equal(hn, "if") && (n === 4n))) {
    const s1 = xafDiscSkel(xafItemNode(nth(2n, items)), 0n, null);
    const s2 = xafDiscSkel(xafItemNode(nth(3n, items)), 0n, null);
    if ((al_equal(s1, "nil") || al_equal(s2, "nil") || al_equal(s1, "t") || al_equal(s2, "t"))) {
      return ("4:(if _ " + s1 + " " + s2 + ")");
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Repeated-arg equality-class key for lists with 2..6 args (catches (* e e) etc.).
 * Find the earliest index of a structurally equal argument to assign repetition equivalence classes.
 */
export function xafDiscFindEqArg(nd: unknown, seen: unknown, idx: unknown): unknown {
  if ((seen === null)) {
    return -1n;
  } else if (al_truthy(xafNodeStructEq(nd, head(seen)))) {
    return idx;
  } else {
    return xafDiscFindEqArg(nd, tail(seen), al_wrap((idx + 1n)));
  }
}

/** Encode repeated-argument positions (e.g., `0,0`) for calls with 2-6 arguments, or nil if none repeat. */
export function xafDiscRepClasses(args: unknown, seen: unknown, nextC: unknown, hasDup: unknown, acc: unknown): unknown {
  if ((args === null)) {
    if (al_truthy(hasDup)) {
      return bytesConcat(reverse(acc));
    } else {
      return null;
    }
  } else {
    const nd = xafItemNode(head(args));
    const found = xafDiscFindEqArg(nd, seen, 0n);
    const sep = ((acc === null) ? "" : ",");
    if ((found >= 0n)) {
      return xafDiscRepClasses(tail(args), seen, nextC, true, cons((sep + al_str(found)), acc));
    } else {
      return xafDiscRepClasses(tail(args), xafAppend(seen, [nd]), al_wrap((nextC + 1n)), hasDup, cons((sep + al_str(nextC)), acc));
    }
  }
}

/** Build a repeated-argument bucket key (catching patterns like `(* e e)` across distinct subtrees). */
export function xafDiscSkelRep(nd: unknown): unknown {
  const items = al_at(nd, 1n);
  const n = xafListLen(items);
  if (((n >= 3n) && (n <= 7n))) {
    const cls = xafDiscRepClasses(tail(items), null, 0n, null, null);
    if ((cls === null)) {
      return null;
    } else {
      return ("R:" + al_at(xafItemNode(head(items)), 1n) + "/" + al_str(n) + ":" + cls);
    }
  } else {
    return null;
  }
}

/** Insert an expression instance into a skeleton bucket while preserving first-seen key order. */
export function xafDiscAddBucket(bmap: unknown, bkeys: unknown, key: unknown, inst: unknown): unknown {
  if ((key === null)) {
    return [bmap, bkeys];
  } else if (bmap.has(key)) {
    return [mapPut(bmap, key, cons(inst, (bmap.get(key) ?? null))), bkeys];
  } else {
    return [mapPut(bmap, key, [inst]), cons(key, bkeys)];
  }
}

/** Build a `head#arity` index key to narrow whole-program match counting to compatible sites. */
export function xafDiscHeadArityKey(nd: unknown): unknown {
  const items = al_at(nd, 1n);
  const hn = xafSymLow(xafItemNode(head(items)));
  return (hn + "#" + al_str(xafListLen(items)));
}

/** Reverse each accumulated candidate-site list into source order and prepend its count for O(1) bucket pruning during discovery. */
export function xafDiscFinalizeSiteIdx(ks: unknown, siteIdx: unknown): unknown {
  if ((ks === null)) {
    return siteIdx;
  } else {
    const k = head(ks);
    const rs = (siteIdx.get(k) ?? null);
    const fs = reverse(rs);
    return xafDiscFinalizeSiteIdx(tail(ks), mapPut(siteIdx, k, cons(xafListLen(fs), fs)));
  }
}

/** Secondary exact index key for sites whose child-1 is a non-empty list with symbol head or an atom. */
export function xafDiscSiteSubkey(hak: unknown, nd: unknown): unknown {
  const its = al_at(nd, 1n);
  if ((!pairp(tail(its)))) {
    return null;
  } else {
    const c1 = xafItemNode(head(tail(its)));
    const k = al_at(c1, 0n);
    if (al_eq(k, sym("atom"))) {
      return (hak + ":A:" + al_at(c1, 2n));
    } else if ((al_eq(k, sym("list")) && pairp(al_at(c1, 1n)))) {
      const hd = xafItemNode(head(al_at(c1, 1n)));
      if (al_truthy(xafIsSymNode(hd))) {
        return (hak + ":L:" + al_str(xafListLen(al_at(c1, 1n))) + ":" + al_at(hd, 2n));
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Index extracted sites by `head#arity` and assign medium-sized sites to multi-depth skeleton buckets. */
export function xafDiscIndexSites(sites: unknown, scopedP: unknown, siteIdx: unknown, bmap: unknown, bkeys: unknown): unknown {
  if ((sites === null)) {
    return [xafDiscFinalizeSiteIdx(mapKeys(siteIdx), siteIdx), bmap, reverse(bkeys)];
  } else {
    const s = head(sites);
    const nd = al_at(s, 3n);
    const bound = al_at(s, 4n);
    const fctx = al_at(s, 5n);
    const sz = xafDiscNodeCountCapped(nd, 81n);
    const s2 = (
      (sz <= 80n)
        ? [al_at(s, 0n), al_at(s, 1n), al_at(s, 2n), nd, bound, fctx, al_at(s, 6n), al_at(s, 7n), sz]
        : s
    );
    const hak = xafDiscHeadArityKey(nd);
    const siteIdx1 = mapPut(siteIdx, hak, cons(s2, al_map_get_or(siteIdx, hak, null)));
    const subk = xafDiscSiteSubkey(hak, nd);
    const siteIdx2 = (
      (subk === null)
        ? siteIdx1
        : mapPut(siteIdx1, subk, cons(s2, al_map_get_or(siteIdx1, subk, null)))
    );
    if (((sz < 5n) || (sz > 80n))) {
      return xafDiscIndexSites(tail(sites), scopedP, siteIdx2, bmap, bkeys);
    } else {
      const anorm = xafDiscAlphaNorm(nd, scopedP);
      const inst = [anorm, bound, fctx];
      const k1 = xafDiscSkelCoarse(anorm);
      const k2 = ("2:" + xafDiscSkel(anorm, 2n, null));
      const k3 = ("3:" + xafDiscSkel(anorm, 3n, true));
      const k4 = xafDiscSkelExtra(anorm);
      const kr = xafDiscSkelRep(anorm);
      const [bm1, bk1] = xafDiscAddBucket(bmap, bkeys, k1, inst);
      const [bm2, bk2] = xafDiscAddBucket(bm1, bk1, k2, inst);
      const [bm3, bk3] = xafDiscAddBucket(bm2, bk2, k3, inst);
      const [bm4, bk4] = xafDiscAddBucket(bm3, bk3, k4, inst);
      const [bm5, bk5] = xafDiscAddBucket(bm4, bk4, kr, inst);
      return xafDiscIndexSites(tail(sites), scopedP, siteIdx2, bm5, bk5);
    }
  }
}

/** Compare two item lists for exact raw-text and structure equality during LGG computation. */
export function xafDiscExactEqList(xs: unknown, ys: unknown): unknown {
  if (((xs === null) && (ys === null))) {
    return true;
  } else if (((xs === null) || (ys === null))) {
    return null;
  } else if (al_truthy(xafDiscExactEq(xafItemNode(head(xs)), xafItemNode(head(ys))))) {
    return xafDiscExactEqList(tail(xs), tail(ys));
  } else {
    return null;
  }
}

/** Compare two CST nodes for exact raw-text and tag equality (stricter than case-insensitive structural equality). */
export function xafDiscExactEq(a: unknown, b: unknown): unknown {
  const ka = al_at(a, 0n);
  const kb = al_at(b, 0n);
  if ((!(al_eq(ka, kb)))) {
    return null;
  } else if (al_eq(ka, sym("atom"))) {
    return (al_eq(xafIsSymNode(a), xafIsSymNode(b)) && al_equal(al_at(a, 1n), al_at(b, 1n)));
  } else if (al_eq(ka, sym("quote"))) {
    return (
      al_equal(al_at(a, 1n), al_at(b, 1n))
        ? xafDiscExactEq(xafItemNode(al_at(a, 2n)), xafItemNode(al_at(b, 2n)))
        : null
    );
  } else if ((al_eq(ka, sym("list")) || al_eq(ka, sym("vec")))) {
    return xafDiscExactEqList(al_at(a, 1n), al_at(b, 1n));
  } else if (al_eq(ka, sym("dot"))) {
    return (
      al_truthy(xafDiscExactEqList(al_at(a, 1n), al_at(b, 1n)))
        ? xafDiscExactEq(xafItemNode(al_at(a, 2n)), xafItemNode(al_at(b, 2n)))
        : null
    );
  } else {
    return null;
  }
}

/** Check whether a generalized LGG node is a placeholder `hole`. */
export function xafDiscIsHoleP(nd: unknown): unknown {
  return al_eq(al_at(nd, 0n), sym("hole"));
}

/** Identify AST nodes (vectors, dotted pairs, quotes/unquotes) that cannot appear literally inside a template. */
export function xafDiscNonTmplNodeP(nd: unknown): unknown {
  const k = al_at(nd, 0n);
  return (
    al_eq(k, sym("vec"))
      ? true
      : (
        al_eq(k, sym("dot"))
          ? true
          : al_or(
            xafIsAnyQqP(nd),
            () => al_or(
              xafIsUnqSpliceP(nd),
              () => (
                al_bool((!(xafUnqInner(nd) === null))) ||
                (
                  al_eq(k, sym("quote")) &&
                  al_bool((!(al_equal(al_at(nd, 1n), "'") && al_truthy(xafT2QuoteLiteralOkP(nd)))))
                )
              )
            )
          )
      )
  );
}

/** Sanitize a list of CST items by replacing non-template nodes with holes. */
export function xafDiscSanitizeItems(items: unknown, hcnt: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return [reverse(acc), hcnt];
  } else {
    const [nd2, hc2] = xafDiscSanitizeInit(xafItemNode(head(items)), hcnt);
    return xafDiscSanitizeItems(tail(items), hc2, cons(xafMkItem(null, nd2, ""), acc));
  }
}

/** Sanitize `let`/`let*` bindings before starting LGG folding, failing on non-template LHS nodes. */
export function xafDiscSanitizeLetBnds(bitems: unknown, hcnt: unknown, acc: unknown): unknown {
  if ((bitems === null)) {
    return [true, reverse(acc), hcnt];
  } else {
    const bnd = xafItemNode(head(bitems));
    if ((al_eq(al_at(bnd, 0n), sym("list")) && (xafListLen(al_at(bnd, 1n)) === 2n))) {
      const lhs = xafItemNode(head(al_at(bnd, 1n)));
      const rhs = xafItemNode(head(tail(al_at(bnd, 1n))));
      if (al_truthy(xafDiscNonTmplNodeP(lhs))) {
        return [null, null, hcnt];
      } else {
        const [rhs2, hc2] = xafDiscSanitizeInit(rhs, hcnt);
        const nb = xafMkListNode([xafMkItem(null, xafDiscStripSpans(lhs), ""), xafMkItem(null, rhs2, "")], null);
        return xafDiscSanitizeLetBnds(tail(bitems), hc2, cons(xafMkItem(null, nb, ""), acc));
      }
    } else {
      return [null, null, hcnt];
    }
  }
}

/** Convert a bucket's first instance into an initial LGG template with non-template subtrees replaced by holes. */
export function xafDiscSanitizeInit(nd: unknown, hcnt: unknown): unknown {
  if (al_truthy(xafDiscNonTmplNodeP(nd))) {
    return [[sym("hole"), hcnt], al_wrap((hcnt + 1n))];
  } else if (al_eq(al_at(nd, 0n), sym("atom"))) {
    return [[sym("atom"), al_at(nd, 1n), al_at(nd, 2n), -1n, -1n, -1n, al_at(nd, 6n)], hcnt];
  } else if (al_eq(al_at(nd, 0n), sym("quote"))) {
    return [xafDiscStripSpans(nd), hcnt];
  } else if (al_eq(al_at(nd, 0n), sym("list"))) {
    const items = al_at(nd, 1n);
    if ((items === null)) {
      return [xafMkListNode(null, null), hcnt];
    } else {
      const hn = xafSymLow(xafItemNode(head(items)));
      if (al_equal(hn, "quote")) {
        if (((xafListLen(items) === 2n) && al_truthy(xafT2QuoteLiteralOkP(xafItemNode(head(tail(items))))))) {
          return [xafDiscStripSpans(nd), hcnt];
        } else {
          return [[sym("hole"), hcnt], al_wrap((hcnt + 1n))];
        }
      } else if (((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) &&
        (xafListLen(items) >= 3n) &&
        al_eq(al_at(xafItemNode(head(tail(items))), 0n), sym("list")))) {
        const [okb, b2, hc1] = xafDiscSanitizeLetBnds(al_at(xafItemNode(head(tail(items))), 1n), hcnt, null);
        if ((okb === null)) {
          return [[sym("hole"), hcnt], al_wrap((hcnt + 1n))];
        } else {
          const [bd2, hc2] = xafDiscSanitizeItems(tail(tail(items)), hc1, null);
          return [xafMkListNode(
            cons(
              xafMkItem(null, xafDiscStripSpans(xafItemNode(head(items))), ""),
              cons(xafMkItem(null, xafMkListNode(b2, null), ""), bd2)
            ),
            null
          ), hc2];
        }
      } else {
        const [xs2, hc1] = xafDiscSanitizeItems(items, hcnt, null);
        return [xafMkListNode(xs2, null), hc1];
      }
    }
  } else {
    return [[sym("hole"), hcnt], al_wrap((hcnt + 1n))];
  }
}

/** Compute pairwise LGG across two equal-length item lists, aborting if holes exceed 16. */
export function xafDiscLggItems(aitems: unknown, bitems: unknown, hcnt: unknown, acc: unknown): unknown {
  if ((hcnt > 16n)) {
    return [null, null, hcnt];
  } else if (((aitems === null) && (bitems === null))) {
    return [true, reverse(acc), hcnt];
  } else if (((aitems === null) || (bitems === null))) {
    return [null, null, hcnt];
  } else {
    const [n2, hc2] = xafDiscLggPair(xafItemNode(head(aitems)), xafItemNode(head(bitems)), hcnt);
    if ((hc2 > 16n)) {
      return [null, null, hc2];
    } else {
      return xafDiscLggItems(tail(aitems), tail(bitems), hc2, cons(xafMkItem(null, n2, ""), acc));
    }
  }
}

/** Compute pairwise LGG across `let`/`let*` bindings, requiring identical binder symbols on the LHS. */
export function xafDiscLggLetBnds(aitems: unknown, bitems: unknown, hcnt: unknown, acc: unknown): unknown {
  if ((hcnt > 16n)) {
    return [null, null, hcnt];
  } else if (((aitems === null) && (bitems === null))) {
    return [true, reverse(acc), hcnt];
  } else if (((aitems === null) || (bitems === null))) {
    return [null, null, hcnt];
  } else {
    const ab = xafItemNode(head(aitems));
    const bb = xafItemNode(head(bitems));
    if (((!(al_eq(al_at(ab, 0n), sym("list")))) ||
      (!(al_eq(al_at(bb, 0n), sym("list")))) ||
      (!(xafListLen(al_at(ab, 1n)) === 2n)) ||
      (!(xafListLen(al_at(bb, 1n)) === 2n)))) {
      return [null, null, hcnt];
    } else {
      const alhs = xafItemNode(head(al_at(ab, 1n)));
      const arhs = xafItemNode(head(tail(al_at(ab, 1n))));
      const blhs = xafItemNode(head(al_at(bb, 1n)));
      const brhs = xafItemNode(head(tail(al_at(bb, 1n))));
      if ((!(al_eq(al_at(alhs, 0n), sym("atom")) &&
        al_eq(al_at(blhs, 0n), sym("atom")) &&
        al_eq(xafIsSymNode(alhs), xafIsSymNode(blhs)) &&
        al_equal(al_at(alhs, 1n), al_at(blhs, 1n))))) {
        return [null, null, hcnt];
      } else {
        const [rhs2, hc2] = xafDiscLggPair(arhs, brhs, hcnt);
        if ((hc2 > 16n)) {
          return [null, null, hc2];
        } else {
          const nb = xafMkListNode(
            [
              xafMkItem(null, [sym("atom"), al_at(alhs, 1n), al_at(alhs, 2n), -1n, -1n, -1n, al_at(alhs, 6n)], ""),
              xafMkItem(null, rhs2, "")
            ],
            null
          );
          return xafDiscLggLetBnds(tail(aitems), tail(bitems), hc2, cons(xafMkItem(null, nb, ""), acc));
        }
      }
    }
  }
}

/** Compute pairwise LGG across `cond` clauses of matching length. */
export function xafDiscLggCondCls(acls: unknown, bcls: unknown, hcnt: unknown, acc: unknown): unknown {
  if ((hcnt > 16n)) {
    return [null, null, hcnt];
  } else if (((acls === null) && (bcls === null))) {
    return [true, reverse(acc), hcnt];
  } else if (((acls === null) || (bcls === null))) {
    return [null, null, hcnt];
  } else {
    const ac = xafItemNode(head(acls));
    const bc = xafItemNode(head(bcls));
    if (((!(al_eq(al_at(ac, 0n), sym("list")))) ||
      (!(al_eq(al_at(bc, 0n), sym("list")))) ||
      (!(xafListLen(al_at(ac, 1n)) === xafListLen(al_at(bc, 1n)))))) {
      return [null, null, hcnt];
    } else {
      const [okc, xs2, hc2] = xafDiscLggItems(al_at(ac, 1n), al_at(bc, 1n), hcnt, null);
      if ((okc === null)) {
        return [null, null, hc2];
      } else {
        return xafDiscLggCondCls(tail(acls), tail(bcls), hc2, cons(xafMkItem(null, xafMkListNode(xs2, null), ""), acc));
      }
    }
  }
}

/** Compute pairwise LGG across `case` clauses, requiring identical datum keys. */
export function xafDiscLggCaseCls(acls: unknown, bcls: unknown, hcnt: unknown, acc: unknown): unknown {
  if ((hcnt > 16n)) {
    return [null, null, hcnt];
  } else if (((acls === null) && (bcls === null))) {
    return [true, reverse(acc), hcnt];
  } else if (((acls === null) || (bcls === null))) {
    return [null, null, hcnt];
  } else {
    const ac = xafItemNode(head(acls));
    const bc = xafItemNode(head(bcls));
    if (((!(al_eq(al_at(ac, 0n), sym("list")))) ||
      (!(al_eq(al_at(bc, 0n), sym("list")))) ||
      (!(xafListLen(al_at(ac, 1n)) === xafListLen(al_at(bc, 1n)))) ||
      (al_at(ac, 1n) === null) ||
      (!(al_truthy(xafDiscExactEq(xafItemNode(head(al_at(ac, 1n))), xafItemNode(head(al_at(bc, 1n))))))))) {
      return [null, null, hcnt];
    } else {
      const [okb, b2, hc2] = xafDiscLggItems(tail(al_at(ac, 1n)), tail(al_at(bc, 1n)), hcnt, null);
      if ((okb === null)) {
        return [null, null, hc2];
      } else {
        const nc = xafMkListNode(cons(head(al_at(ac, 1n)), b2), null);
        return xafDiscLggCaseCls(tail(acls), tail(bcls), hc2, cons(xafMkItem(null, nc, ""), acc));
      }
    }
  }
}

/** Compute Plotkin's least general generalization (anti-unification) of two AST nodes with a 16-hole cap. */
export function xafDiscLggPair(a: unknown, b: unknown, hcnt: unknown): unknown {
  if (al_truthy(xafDiscIsHoleP(a))) {
    return [a, hcnt];
  } else if ((al_truthy(xafDiscNonTmplNodeP(a)) || al_truthy(xafDiscNonTmplNodeP(b)))) {
    return [[sym("hole"), hcnt], al_wrap((hcnt + 1n))];
  } else if ((!(al_eq(al_at(a, 0n), al_at(b, 0n))))) {
    return [[sym("hole"), hcnt], al_wrap((hcnt + 1n))];
  } else if (al_eq(al_at(a, 0n), sym("atom"))) {
    if ((al_eq(xafIsSymNode(a), xafIsSymNode(b)) && al_equal(al_at(a, 1n), al_at(b, 1n)))) {
      return [[sym("atom"), al_at(a, 1n), al_at(a, 2n), -1n, -1n, -1n, al_at(a, 6n)], hcnt];
    } else {
      return [[sym("hole"), hcnt], al_wrap((hcnt + 1n))];
    }
  } else if (al_eq(al_at(a, 0n), sym("quote"))) {
    if ((al_equal(al_at(a, 1n), "'") &&
      al_equal(al_at(b, 1n), "'") &&
      al_truthy(xafT2QuoteLiteralOkP(a)) &&
      al_truthy(xafDiscExactEq(a, b)))) {
      return [xafDiscStripSpans(a), hcnt];
    } else {
      return [[sym("hole"), hcnt], al_wrap((hcnt + 1n))];
    }
  } else if (al_eq(al_at(a, 0n), sym("list"))) {
    const aitems = al_at(a, 1n);
    const bitems = al_at(b, 1n);
    if (((aitems === null) && (bitems === null))) {
      return [xafMkListNode(null, null), hcnt];
    } else if (((aitems === null) || (bitems === null) || (!(xafListLen(aitems) === xafListLen(bitems))))) {
      return [[sym("hole"), hcnt], al_wrap((hcnt + 1n))];
    } else {
      const ahd = xafItemNode(head(aitems));
      const bhd = xafItemNode(head(bitems));
      const ahn = xafSymLow(ahd);
      const bhn = xafSymLow(bhd);
      if (((ahn === null) || (bhn === null) || (!(al_equal(al_at(ahd, 1n), al_at(bhd, 1n)))))) {
        return [[sym("hole"), hcnt], al_wrap((hcnt + 1n))];
      } else if (al_equal(ahn, "quote")) {
        if (((xafListLen(aitems) === 2n) &&
          al_truthy(xafT2QuoteLiteralOkP(xafItemNode(head(tail(aitems))))) &&
          al_truthy(xafDiscExactEq(a, b)))) {
          return [xafDiscStripSpans(a), hcnt];
        } else {
          return [[sym("hole"), hcnt], al_wrap((hcnt + 1n))];
        }
      } else if (((al_equal(ahn, "let") || al_equal(ahn, "let*") || al_equal(ahn, "par-let")) &&
        (xafListLen(aitems) >= 3n) &&
        al_eq(al_at(xafItemNode(head(tail(aitems))), 0n), sym("list")) &&
        al_eq(al_at(xafItemNode(head(tail(bitems))), 0n), sym("list")))) {
        const [okb, b2, hc1] = xafDiscLggLetBnds(al_at(xafItemNode(head(tail(aitems))), 1n), al_at(xafItemNode(head(tail(bitems))), 1n), hcnt, null);
        if ((okb === null)) {
          return [[sym("hole"), hcnt], al_wrap((hcnt + 1n))];
        } else {
          const [okbd, bd2, hc2] = xafDiscLggItems(tail(tail(aitems)), tail(tail(bitems)), hc1, null);
          if ((okbd === null)) {
            return [[sym("hole"), hcnt], al_wrap((hcnt + 1n))];
          } else {
            return [xafMkListNode(
              cons(
                xafMkItem(null, [sym("atom"), al_at(ahd, 1n), ahn, -1n, -1n, -1n, true], ""),
                cons(xafMkItem(null, xafMkListNode(b2, null), ""), bd2)
              ),
              null
            ), hc2];
          }
        }
      } else if ((al_equal(ahn, "cond") && pairp(tail(aitems)))) {
        const [okc, c2, hc1] = xafDiscLggCondCls(tail(aitems), tail(bitems), hcnt, null);
        if ((okc === null)) {
          return [[sym("hole"), hcnt], al_wrap((hcnt + 1n))];
        } else {
          return [xafMkListNode(
            cons(xafMkItem(null, [sym("atom"), al_at(ahd, 1n), ahn, -1n, -1n, -1n, true], ""), c2),
            null
          ), hc1];
        }
      } else if ((al_equal(ahn, "lambda") &&
        (xafListLen(aitems) >= 3n) &&
        al_truthy(xafDiscExactEq(xafItemNode(head(tail(aitems))), xafItemNode(head(tail(bitems))))))) {
        const [lhdrA, lbodyA] = xafSkipLambdaHeader(tail(tail(aitems)));
        const [lhdrB, lbodyB] = xafSkipLambdaHeader(tail(tail(bitems)));
        if ((!(al_truthy(xafDiscExactEqList(lhdrA, lhdrB))))) {
          return [[sym("hole"), hcnt], al_wrap((hcnt + 1n))];
        } else {
          const [okbd, bd2, hc1] = xafDiscLggItems(lbodyA, lbodyB, hcnt, null);
          if ((okbd === null)) {
            return [[sym("hole"), hcnt], al_wrap((hcnt + 1n))];
          } else {
            return [xafMkListNode(
              cons(
                xafMkItem(null, [sym("atom"), al_at(ahd, 1n), ahn, -1n, -1n, -1n, true], ""),
                cons(head(tail(aitems)), xafAppend(lhdrA, bd2))
              ),
              null
            ), hc1];
          }
        }
      } else if (((al_equal(ahn, "mv-let") || al_equal(ahn, "bind")) &&
        (xafListLen(aitems) >= 4n) &&
        al_truthy(xafDiscExactEq(xafItemNode(head(tail(aitems))), xafItemNode(head(tail(bitems))))))) {
        const [p2, hc1] = xafDiscLggPair(xafItemNode(nth(2n, aitems)), xafItemNode(nth(2n, bitems)), hcnt);
        if ((hc1 > 16n)) {
          return [[sym("hole"), hcnt], al_wrap((hcnt + 1n))];
        } else {
          const [okbd, bd2, hc2] = xafDiscLggItems(tail(tail(tail(aitems))), tail(tail(tail(bitems))), hc1, null);
          if ((okbd === null)) {
            return [[sym("hole"), hcnt], al_wrap((hcnt + 1n))];
          } else {
            return [xafMkListNode(
              cons(
                xafMkItem(null, [sym("atom"), al_at(ahd, 1n), ahn, -1n, -1n, -1n, true], ""),
                cons(head(tail(aitems)), cons(xafMkItem(null, p2, ""), bd2))
              ),
              null
            ), hc2];
          }
        }
      } else if (((al_equal(ahn, "case") || al_equal(ahn, "match")) && (xafListLen(aitems) >= 2n))) {
        const [k2, hc1] = xafDiscLggPair(xafItemNode(head(tail(aitems))), xafItemNode(head(tail(bitems))), hcnt);
        if ((hc1 > 16n)) {
          return [[sym("hole"), hcnt], al_wrap((hcnt + 1n))];
        } else {
          const [okc, c2, hc2] = xafDiscLggCaseCls(tail(tail(aitems)), tail(tail(bitems)), hc1, null);
          if ((okc === null)) {
            return [[sym("hole"), hcnt], al_wrap((hcnt + 1n))];
          } else {
            return [xafMkListNode(
              cons(
                xafMkItem(null, [sym("atom"), al_at(ahd, 1n), ahn, -1n, -1n, -1n, true], ""),
                cons(xafMkItem(null, k2, ""), c2)
              ),
              null
            ), hc2];
          }
        }
      } else if ((al_equal(ahn, "lambda") ||
        al_equal(ahn, "mv-let") ||
        al_equal(ahn, "bind") ||
        al_equal(ahn, "case") ||
        al_equal(ahn, "match") ||
        al_equal(ahn, "recv-match"))) {
        return [[sym("hole"), hcnt], al_wrap((hcnt + 1n))];
      } else {
        const [oka, as2, hc1] = xafDiscLggItems(tail(aitems), tail(bitems), hcnt, null);
        if ((oka === null)) {
          return [[sym("hole"), hcnt], al_wrap((hcnt + 1n))];
        } else {
          return [xafMkListNode(
            cons(xafMkItem(null, [sym("atom"), al_at(ahd, 1n), ahn, -1n, -1n, -1n, true], ""), as2),
            null
          ), hc1];
        }
      }
    }
  } else {
    return [[sym("hole"), hcnt], al_wrap((hcnt + 1n))];
  }
}

/** Re-index holes in deterministic left-to-right DFS order so hole IDs are contiguous 0..H-1. */
export function xafDiscReindexHolesItems(items: unknown, hcnt: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return [reverse(acc), hcnt];
  } else {
    const [nd2, hc2] = xafDiscReindexHoles(xafItemNode(head(items)), hcnt);
    return xafDiscReindexHolesItems(tail(items), hc2, cons(xafMkItem(null, nd2, ""), acc));
  }
}

/** Relabel LGG holes sequentially (0..H-1) in deterministic left-to-right DFS order. */
export function xafDiscReindexHoles(nd: unknown, hcnt: unknown): unknown {
  if (al_truthy(xafDiscIsHoleP(nd))) {
    return [[sym("hole"), hcnt], al_wrap((hcnt + 1n))];
  } else if (al_eq(al_at(nd, 0n), sym("list"))) {
    const [xs2, hc2] = xafDiscReindexHolesItems(al_at(nd, 1n), hcnt, null);
    return [xafMkListNode(xs2, null), hc2];
  } else {
    return [nd, hcnt];
  }
}

/** Fold pairwise LGG over all instances in a bucket and reindex the resulting holes. */
export function xafDiscLggFold(cur: unknown, rest: unknown, hcnt: unknown): unknown {
  if ((al_truthy(xafDiscIsHoleP(cur)) || (hcnt > 16n))) {
    return [null, null, 0n];
  } else if ((rest === null)) {
    const [cur2, hc2] = xafDiscReindexHoles(cur, 0n);
    if (((hc2 >= 1n) && (hc2 <= 16n) && al_eq(al_at(cur2, 0n), sym("list")) && pairp(al_at(cur2, 1n)))) {
      return [true, cur2, hc2];
    } else {
      return [null, null, 0n];
    }
  } else {
    const [nxt, hc2] = xafDiscLggPair(cur, al_at(head(rest), 0n), hcnt);
    return xafDiscLggFold(nxt, tail(rest), hc2);
  }
}

/** Generalize a bucket of alpha-normalized instances into a single hole-bearing template. */
export function xafDiscLggBucket(insts: unknown): unknown {
  const [t0, hc0] = xafDiscSanitizeInit(al_at(head(insts), 0n), 0n);
  return xafDiscLggFold(t0, tail(insts), hc0);
}

/**
 * Track enclosing binding dependencies and exact lexical scope for purity checks.
 * Extract hole values and track enclosing gensym/lexical scopes across `let`/`let*` bindings.
 */
export function xafDiscExtractLetBnds(titems: unknown, nitems: unknown, gsMap: unknown, outerB: unknown, curB: unknown, seqP: unknown, newGs: unknown, hmap: unknown): unknown {
  if (((titems === null) && (nitems === null))) {
    return [true, hmap, (al_truthy(seqP) ? gsMap : newGs), curB];
  } else if (((titems === null) || (nitems === null))) {
    return [null, null, null, null];
  } else {
    const tb = xafItemNode(head(titems));
    const nb = xafItemNode(head(nitems));
    if (((!(al_eq(al_at(tb, 0n), sym("list")))) ||
      (!(al_eq(al_at(nb, 0n), sym("list")))) ||
      (!(xafListLen(al_at(tb, 1n)) === 2n)) ||
      (!(xafListLen(al_at(nb, 1n)) === 2n)))) {
      return [null, null, null, null];
    } else {
      const tlhs = xafItemNode(head(al_at(tb, 1n)));
      const trhs = xafItemNode(head(tail(al_at(tb, 1n))));
      const nrhs = xafItemNode(head(tail(al_at(nb, 1n))));
      const evalB = (al_truthy(seqP) ? curB : outerB);
      const bnm = xafBndLhsSym(nb);
      const curB2 = ((bnm === null) ? curB : mapPut(curB, bnm, true));
      const [ok1, hm1] = xafDiscExtractHoles(trhs, nrhs, gsMap, evalB, hmap);
      if ((ok1 === null)) {
        return [null, null, null, null];
      } else if (al_truthy(xafIsGsNodeP(tlhs))) {
        const gs = al_at(tlhs, 2n);
        return xafDiscExtractLetBnds(tail(titems), tail(nitems), (al_truthy(seqP) ? mapPut(gsMap, gs, true) : gsMap), outerB, curB2, seqP, mapPut(newGs, gs, true), hm1);
      } else {
        return xafDiscExtractLetBnds(tail(titems), tail(nitems), gsMap, outerB, curB2, seqP, newGs, hm1);
      }
    }
  }
}

/** Recursively extract concrete hole expressions across parallel template and instance item lists. */
export function xafDiscExtractItems(titems: unknown, nitems: unknown, gsMap: unknown, curB: unknown, hmap: unknown): unknown {
  if (((titems === null) && (nitems === null))) {
    return [true, hmap];
  } else if (((titems === null) || (nitems === null))) {
    return [null, null];
  } else {
    const [ok1, hm1] = xafDiscExtractHoles(xafItemNode(head(titems)), xafItemNode(head(nitems)), gsMap, curB, hmap);
    if ((ok1 === null)) {
      return [null, null];
    } else {
      return xafDiscExtractItems(tail(titems), tail(nitems), gsMap, curB, hm1);
    }
  }
}

/** Record auto-gensym parameter names from a template `lambda`/`bind` header into the active gensym map. */
export function xafDiscParamGensyms(items: unknown, gsMap: unknown): unknown {
  if ((items === null)) {
    return gsMap;
  } else {
    const param = xafItemNode(head(items));
    return xafDiscParamGensyms(tail(items), (al_truthy(xafIsGsNodeP(param)) ? mapPut(gsMap, al_at(param, 2n), true) : gsMap));
  }
}

/** Record any enclosing template gensym symbols referenced inside a hole's concrete expression. */
export function xafDiscNoteCaptures(names: unknown, nd: unknown, captures: unknown): unknown {
  if ((names === null)) {
    return captures;
  } else {
    const name = head(names);
    return xafDiscNoteCaptures(tail(names), nd, (
      (captures.has(name) || (!(al_truthy(xafMentionsSym(nd, name)))))
        ? captures
        : mapPut(captures, name, true)
    ));
  }
}

/** Extract concrete hole expressions across `match` clauses while extending lexical scope with pattern variables. */
export function xafDiscExtractMatchCls(tcls: unknown, ncls: unknown, gsMap: unknown, curB: unknown, hmap: unknown): unknown {
  if (((tcls === null) && (ncls === null))) {
    return [true, hmap];
  } else if (((tcls === null) || (ncls === null))) {
    return [null, null];
  } else {
    const tc = xafItemNode(head(tcls));
    const nc = xafItemNode(head(ncls));
    if (((!(al_eq(al_at(tc, 0n), sym("list")))) ||
      (!(al_eq(al_at(nc, 0n), sym("list")))) ||
      (al_at(tc, 1n) === null) ||
      (al_at(nc, 1n) === null) ||
      (!(xafListLen(al_at(tc, 1n)) === xafListLen(al_at(nc, 1n)))))) {
      return [null, null];
    } else {
      const tpat = xafItemNode(head(al_at(tc, 1n)));
      const npat = xafItemNode(head(al_at(nc, 1n)));
      const b2 = xafBindPatVars(npat, curB);
      const [ok0, hm0] = xafT18DiscExtractPat(tpat, npat, gsMap, curB, hmap);
      if ((ok0 === null)) {
        return [null, null];
      } else {
        const [ok1, hm1] = xafDiscExtractItems(tail(al_at(tc, 1n)), tail(al_at(nc, 1n)), gsMap, b2, hm0);
        if ((ok1 === null)) {
          return [null, null];
        } else {
          return xafDiscExtractMatchCls(tail(tcls), tail(ncls), gsMap, curB, hm1);
        }
      }
    }
  }
}

/** Map each template hole ID to its concrete subtree and lexical bound map, recording any captured template gensyms. */
export function xafDiscExtractHoles(tnd: unknown, nd: unknown, gsMap: unknown, curB: unknown, hmap: unknown): unknown {
  if (al_truthy(xafDiscIsHoleP(tnd))) {
    const next = mapPut(hmap, al_at(tnd, 1n), cons(nd, curB));
    const captures = (hmap.get(sym("captures")) ?? null);
    return [true, (
      al_truthy(xafMentionsAny(nd, gsMap))
        ? mapPut(next, sym("captures"), xafDiscNoteCaptures(mapKeys(gsMap), nd, captures))
        : next
    )];
  } else if ((al_eq(al_at(tnd, 0n), sym("list")) && al_eq(al_at(nd, 0n), sym("list")))) {
    const tits = al_at(tnd, 1n);
    const nits = al_at(nd, 1n);
    if (((tits === null) || (!(xafListLen(tits) === xafListLen(nits))))) {
      if (((tits === null) && (nits === null))) {
        return [true, hmap];
      } else {
        return [null, null];
      }
    } else {
      const thn = xafSymLow(xafItemNode(head(tits)));
      if (al_equal(thn, "quote")) {
        return [true, hmap];
      } else if (((al_equal(thn, "let") || al_equal(thn, "let*") || al_equal(thn, "par-let")) &&
        (xafListLen(tits) >= 3n) &&
        al_eq(al_at(xafItemNode(head(tail(tits))), 0n), sym("list")) &&
        al_eq(al_at(xafItemNode(head(tail(nits))), 0n), sym("list")))) {
        const [okb, hm1, gs2, b2] = xafDiscExtractLetBnds(al_at(xafItemNode(head(tail(tits))), 1n), al_at(xafItemNode(head(tail(nits))), 1n), gsMap, curB, curB, al_equal(thn, "let*"), gsMap, hmap);
        if ((okb === null)) {
          return [null, null];
        } else {
          return xafDiscExtractItems(tail(tail(tits)), tail(tail(nits)), gs2, b2, hm1);
        }
      } else if ((al_equal(thn, "lambda") &&
        (xafListLen(tits) >= 3n) &&
        al_eq(al_at(xafItemNode(head(tail(nits))), 0n), sym("list")))) {
        const b2 = xafBindParamsMap(al_at(xafItemNode(head(tail(nits))), 1n), curB);
        const gs2 = xafDiscParamGensyms(al_at(xafItemNode(head(tail(tits))), 1n), gsMap);
        const [_lhdrT, lbodyT] = xafSkipLambdaHeader(tail(tail(tits)));
        const [_lhdrN, lbodyN] = xafSkipLambdaHeader(tail(tail(nits)));
        return xafDiscExtractItems(lbodyT, lbodyN, gs2, b2, hmap);
      } else if (((al_equal(thn, "mv-let") || al_equal(thn, "bind")) &&
        (xafListLen(tits) >= 4n) &&
        al_eq(al_at(xafItemNode(head(tail(nits))), 0n), sym("list")))) {
        const [okp, hm1] = xafDiscExtractHoles(xafItemNode(nth(2n, tits)), xafItemNode(nth(2n, nits)), gsMap, curB, hmap);
        if ((okp === null)) {
          return [null, null];
        } else {
          const b2 = xafBindParamsMap(al_at(xafItemNode(head(tail(nits))), 1n), curB);
          const gs2 = xafDiscParamGensyms(al_at(xafItemNode(head(tail(tits))), 1n), gsMap);
          return xafDiscExtractItems(tail(tail(tail(tits))), tail(tail(tail(nits))), gs2, b2, hm1);
        }
      } else if ((al_equal(thn, "match") && (xafListLen(tits) >= 2n))) {
        const [ok1, hm1] = xafDiscExtractHoles(xafItemNode(head(tail(tits))), xafItemNode(head(tail(nits))), gsMap, curB, hmap);
        if ((ok1 === null)) {
          return [null, null];
        } else {
          return xafDiscExtractMatchCls(tail(tail(tits)), tail(tail(nits)), gsMap, curB, hm1);
        }
      } else if ((al_equal(thn, "if-some") ||
        al_equal(thn, "when-some") ||
        al_equal(thn, "if-match") ||
        al_equal(thn, "when-match"))) {
        return xafT18DiscExtractForm(thn, tits, nits, gsMap, curB, hmap);
      } else {
        return xafDiscExtractItems(tits, nits, gsMap, curB, hmap);
      }
    }
  } else {
    return [true, hmap];
  }
}

/**
 * Purity-safe repeated-param collapsing across all instances in the bucket.
 * Intersect hole purity flags across instances so only holes pure at every site can be merged.
 */
export function xafDiscUpdatePurity(i: unknown, hcnt: unknown, hmap: unknown, fctx: unknown, pmap: unknown): unknown {
  if ((i >= hcnt)) {
    return pmap;
  } else {
    const prev = (pmap.get(i) ?? null);
    const ent = (hmap.get(i) ?? null);
    const keep = (al_truthy(prev) ? xafExprPureP(head(ent), tail(ent), fctx) : null);
    return xafDiscUpdatePurity(al_wrap((i + 1n)), hcnt, hmap, fctx, mapPut(pmap, i, keep));
  }
}

/** Initialize all hole purity flags to `t` before intersecting across bucket instances. */
/** @unique pmap: (!map i64 bool), -> (!map i64 bool) */
export function xafDiscInitPureMap(i: bigint, hcnt: bigint, pmap: ReadonlyMap<bigint, boolean>): ReadonlyMap<bigint, boolean> {
  if ((i >= hcnt)) {
    return pmap;
  } else {
    return xafDiscInitPureMap(al_wrap((i + 1n)), hcnt, mapPut(pmap, i, true));
  }
}

/** Seed candidate mergeable hole pairs `(i . j)` from the first instance where both holes are pure and identical. */
export function xafDiscInitPairsInner(i: unknown, j: unknown, hcnt: unknown, hmap: unknown, pmap: unknown, acc: unknown): unknown {
  if ((j >= hcnt)) {
    return acc;
  } else {
    const ok = (
      al_truthy((pmap.get(i) ?? null))
        ? (
          al_truthy((pmap.get(j) ?? null))
            ? xafDiscExactEq(head((hmap.get(i) ?? null)), head((hmap.get(j) ?? null)))
            : null
        )
        : null
    );
    return xafDiscInitPairsInner(i, al_wrap((j + 1n)), hcnt, hmap, pmap, (al_truthy(ok) ? cons(cons(i, j), acc) : acc));
  }
}

/** Collect all initial pure identical hole pairs `(i . j)` across `0 <= i < j < hcnt`. */
export function xafDiscInitPairsOuter(i: unknown, hcnt: unknown, hmap: unknown, pmap: unknown, acc: unknown): unknown {
  if ((i >= hcnt)) {
    return reverse(acc);
  } else {
    return xafDiscInitPairsOuter(al_wrap((i + 1n)), hcnt, hmap, pmap, xafDiscInitPairsInner(i, al_wrap((i + 1n)), hcnt, hmap, pmap, acc));
  }
}

/** Retain only hole pairs that remain pure and structurally identical in the current instance. */
export function xafDiscFilterPairs(pairs: unknown, hmap: unknown, pmap: unknown, acc: unknown): unknown {
  if ((pairs === null)) {
    return reverse(acc);
  } else {
    const pr = head(pairs);
    const h1 = head(pr);
    const h2 = tail(pr);
    const keep = (
      al_truthy((pmap.get(h1) ?? null))
        ? (
          al_truthy((pmap.get(h2) ?? null))
            ? xafDiscExactEq(head((hmap.get(h1) ?? null)), head((hmap.get(h2) ?? null)))
            : null
        )
        : null
    );
    return xafDiscFilterPairs(tail(pairs), hmap, pmap, (al_truthy(keep) ? cons(pr, acc) : acc));
  }
}

/** Extract holes across every bucket instance to compute mergeable pure pairs and captured binders. */
export function xafDiscCheckBucketLoop(tnd: unknown, insts: unknown, hcnt: unknown, firstP: unknown, pmap: unknown, pairs: unknown, captures: unknown, scopedP: unknown): unknown {
  if ((insts === null)) {
    return [true, pairs, captures];
  } else {
    const inst = head(insts);
    const nd = al_at(inst, 0n);
    const bound = al_at(inst, 1n);
    const fctx = al_at(inst, 2n);
    const [ok, hmap] = xafDiscExtractHoles(tnd, nd, new Map(), bound, mapPut(new Map(), sym("captures"), captures));
    if (((ok === null) ||
      ((!al_truthy(scopedP)) && (!(mapKeys((hmap.get(sym("captures")) ?? null)) === null))))) {
      return [null, null, null];
    } else {
      const pmap2 = xafDiscUpdatePurity(0n, hcnt, hmap, fctx, pmap);
      const pairs2 = (
        al_truthy(firstP)
          ? xafDiscInitPairsOuter(0n, hcnt, hmap, pmap2, null)
          : xafDiscFilterPairs(pairs, hmap, pmap2, null)
      );
      return xafDiscCheckBucketLoop(tnd, tail(insts), hcnt, null, pmap2, pairs2, (hmap.get(sym("captures")) ?? null), scopedP);
    }
  }
}

/** Find the earliest canonical hole ID that a repeated pure hole merges into, or -1 if distinct. */
export function xafDiscFindMergeParent(h: unknown, pairs: unknown): unknown {
  if ((pairs === null)) {
    return -1n;
  } else if ((tail(head(pairs)) === h)) {
    return head(head(pairs));
  } else {
    return xafDiscFindMergeParent(h, tail(pairs));
  }
}

/** Assign parameter names `p0..p5` to unique/merged holes, rejecting templates outside 1..6 parameters. */
export function xafDiscAssignParamsLoop(h: unknown, hcnt: unknown, pairs: unknown, hToP: unknown, pcnt: unknown, paramsRev: unknown): unknown {
  if ((h >= hcnt)) {
    if (((pcnt >= 1n) && (pcnt <= 6n))) {
      return [true, hToP, reverse(paramsRev)];
    } else {
      return [null, null, null];
    }
  } else {
    const par = xafDiscFindMergeParent(h, pairs);
    if ((par >= 0n)) {
      return xafDiscAssignParamsLoop(al_wrap((h + 1n)), hcnt, pairs, mapPut(hToP, h, (hToP.get(par) ?? null)), pcnt, paramsRev);
    } else if ((pcnt >= 6n)) {
      return [null, null, null];
    } else {
      const pname = ("p" + al_str(pcnt));
      return xafDiscAssignParamsLoop(al_wrap((h + 1n)), hcnt, pairs, mapPut(hToP, h, pname), al_wrap((pcnt + 1n)), cons(pname, paramsRev));
    }
  }
}

/**
 * Expose a binder as a syntax argument only when a hole uses it. The macro
 * reuses the caller's binder and splices its dependent fragment verbatim.
 */
export function xafDiscBinderParams(names: unknown, idx: unknown, lifted: unknown, params: unknown): unknown {
  if ((names === null)) {
    return [lifted, params];
  } else {
    const pname = ("b" + al_str(idx));
    return xafDiscBinderParams(tail(names), al_wrap((idx + 1n)), mapPut(lifted, head(names), pname), cons(pname, params));
  }
}

/** Build a synthetic `,param` unquote node for inserting a macro parameter into a quasiquote template. */
export function xafDiscUnquoteParam(name: unknown): unknown {
  return [sym("quote"), ",", xafMkSymItem(name), -1n, -1n, -1n];
}

/** Replace holes and lifted binders with unquoted parameters across a list of template items. */
export function xafDiscFillHolesItems(items: unknown, hToP: unknown, lifted: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return reverse(acc);
  } else {
    const nd2 = xafDiscFillHoles(xafItemNode(head(items)), hToP, lifted);
    return xafDiscFillHolesItems(tail(items), hToP, lifted, cons(xafMkItem(null, nd2, ""), acc));
  }
}

/** Substitute LGG holes and captured scoped binders with `,pN` / `,bN` unquotes to form a macro template. */
export function xafDiscFillHoles(nd: unknown, hToP: unknown, lifted: unknown): unknown {
  if (al_truthy(xafDiscIsHoleP(nd))) {
    return xafDiscUnquoteParam((hToP.get(al_at(nd, 1n)) ?? null));
  } else if ((al_truthy(xafIsGsNodeP(nd)) && lifted.has(al_at(nd, 2n)))) {
    return xafDiscUnquoteParam((lifted.get(al_at(nd, 2n)) ?? null));
  } else if ((al_eq(al_at(nd, 0n), sym("list")) && (!(al_equal(xafListHeadLow(nd), "quote"))))) {
    return xafMkListNode(xafDiscFillHolesItems(al_at(nd, 1n), hToP, lifted, null), null);
  } else {
    return nd;
  }
}

/**
 * Canonical renumbering of surviving auto-gensyms to v0#, v1#, ...
 * Renumber surviving auto-gensym binders inside `let`/`let*` headers to canonical `v0#`, `v1#`, ... order.
 */
export function xafDiscRenumLetBnds(bitems: unknown, outerRen: unknown, curRen: unknown, gcnt: unknown, seqP: unknown, acc: unknown): unknown {
  if ((bitems === null)) {
    return [reverse(acc), curRen, gcnt];
  } else {
    const bnd = xafItemNode(head(bitems));
    if ((al_eq(al_at(bnd, 0n), sym("list")) && (xafListLen(al_at(bnd, 1n)) === 2n))) {
      const lhs = xafItemNode(head(al_at(bnd, 1n)));
      const rhs = xafItemNode(head(tail(al_at(bnd, 1n))));
      const evalRen = (al_truthy(seqP) ? curRen : outerRen);
      const [rhs2, g1] = xafDiscRenumGs(rhs, evalRen, gcnt);
      if (al_truthy(xafIsGsNodeP(lhs))) {
        const old = al_at(lhs, 2n);
        const ngs = ("v" + al_str(g1) + "#");
        const lhs2 = [sym("atom"), ngs, ngs, -1n, -1n, -1n, true];
        const nb = xafMkListNode([xafMkItem(null, lhs2, ""), xafMkItem(null, rhs2, "")], null);
        return xafDiscRenumLetBnds(tail(bitems), outerRen, mapPut(curRen, old, ngs), al_wrap((g1 + 1n)), seqP, cons(xafMkItem(null, nb, ""), acc));
      } else {
        const nb = xafMkListNode([xafMkItem(null, lhs, ""), xafMkItem(null, rhs2, "")], null);
        return xafDiscRenumLetBnds(tail(bitems), outerRen, curRen, g1, seqP, cons(xafMkItem(null, nb, ""), acc));
      }
    } else {
      return xafDiscRenumLetBnds(tail(bitems), outerRen, curRen, gcnt, seqP, cons(head(bitems), acc));
    }
  }
}

/** Apply canonical auto-gensym renumbering across a list of template items. */
export function xafDiscRenumItems(items: unknown, ren: unknown, gcnt: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return [reverse(acc), gcnt];
  } else {
    const [nd2, g1] = xafDiscRenumGs(xafItemNode(head(items)), ren, gcnt);
    return xafDiscRenumItems(tail(items), ren, g1, cons(xafMkItem(null, nd2, ""), acc));
  }
}

/** Renumber surviving auto-gensym parameters in `lambda`/`bind` headers to canonical `vN#` names. */
export function xafDiscRenumParams(items: unknown, ren: unknown, gcnt: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return [xafMkListNode(reverse(acc), null), ren, gcnt];
  } else {
    const param = xafItemNode(head(items));
    if (al_truthy(xafIsGsNodeP(param))) {
      const gs = ("v" + al_str(gcnt) + "#");
      return xafDiscRenumParams(tail(items), mapPut(ren, al_at(param, 2n), gs), al_wrap((gcnt + 1n)), cons(xafMkSymItem(gs), acc));
    } else {
      return xafDiscRenumParams(tail(items), ren, gcnt, cons(head(items), acc));
    }
  }
}

/** Walk a template to canonically renumber remaining auto-gensyms in deterministic DFS order. */
export function xafDiscRenumGs(nd: unknown, ren: unknown, gcnt: unknown): unknown {
  if ((!(xafUnqInner(nd) === null))) {
    return [nd, gcnt];
  } else if (al_eq(al_at(nd, 0n), sym("atom"))) {
    if ((al_truthy(xafIsGsNodeP(nd)) && ren.has(al_at(nd, 2n)))) {
      const ngs = (ren.get(al_at(nd, 2n)) ?? null);
      return [[sym("atom"), ngs, ngs, -1n, -1n, -1n, true], gcnt];
    } else {
      return [nd, gcnt];
    }
  } else if (al_eq(al_at(nd, 0n), sym("quote"))) {
    return [nd, gcnt];
  } else if (al_eq(al_at(nd, 0n), sym("list"))) {
    const items = al_at(nd, 1n);
    if ((items === null)) {
      return [nd, gcnt];
    } else {
      const hn = xafSymLow(xafItemNode(head(items)));
      if (al_equal(hn, "quote")) {
        return [nd, gcnt];
      } else if (((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) &&
        (xafListLen(items) >= 3n) &&
        al_eq(al_at(xafItemNode(head(tail(items))), 0n), sym("list")))) {
        const [b2, ren2, g1] = xafDiscRenumLetBnds(al_at(xafItemNode(head(tail(items))), 1n), ren, ren, gcnt, al_equal(hn, "let*"), null);
        const [bd2, g2] = xafDiscRenumItems(tail(tail(items)), ren2, g1, null);
        return [xafMkListNode(cons(head(items), cons(xafMkItem(null, xafMkListNode(b2, null), ""), bd2)), null), g2];
      } else if ((al_equal(hn, "lambda") &&
        (xafListLen(items) >= 3n) &&
        al_eq(al_at(xafItemNode(head(tail(items))), 0n), sym("list")))) {
        const [params, ren2, g1] = xafDiscRenumParams(al_at(xafItemNode(head(tail(items))), 1n), ren, gcnt, null);
        const [lhdr, lbody] = xafSkipLambdaHeader(tail(tail(items)));
        const [body, g2] = xafDiscRenumItems(lbody, ren2, g1, null);
        return [xafMkListNode(cons(head(items), cons(xafMkItem(null, params, ""), xafAppend(lhdr, body))), null), g2];
      } else if (((al_equal(hn, "mv-let") || al_equal(hn, "bind")) &&
        (xafListLen(items) >= 4n) &&
        al_eq(al_at(xafItemNode(head(tail(items))), 0n), sym("list")))) {
        const [producer, g1] = xafDiscRenumGs(xafItemNode(nth(2n, items)), ren, gcnt);
        const [params, ren2, g2] = xafDiscRenumParams(al_at(xafItemNode(head(tail(items))), 1n), ren, g1, null);
        const [body, g3] = xafDiscRenumItems(tail(tail(tail(items))), ren2, g2, null);
        return [xafMkListNode(
          cons(head(items), cons(xafMkItem(null, params, ""), cons(xafMkItem(null, producer, ""), body))),
          null
        ), g3];
      } else {
        const [xs2, g1] = xafDiscRenumItems(items, ren, gcnt, null);
        return [xafMkListNode(xs2, null), g1];
      }
    }
  } else {
    return [nd, gcnt];
  }
}

/** Build a lookup map of a candidate template's declared parameter names. */
export function xafDiscMakePset(params: unknown, acc: unknown): unknown {
  if ((params === null)) {
    return acc;
  } else {
    return xafDiscMakePset(tail(params), mapPut(acc, head(params), true));
  }
}

/** Certify a discovered `(params, tmpl)` pair using the same Tier 2 validator used by `--fold-macros`. */
export function xafDiscValidateCand(params: unknown, tmpl: unknown): unknown {
  const k = xafListLen(params);
  if (((k < 1n) ||
    (k > 6n) ||
    (!(al_eq(al_at(tmpl, 0n), sym("list")))) ||
    (al_at(tmpl, 1n) === null) ||
    al_truthy(xafT2BadTmplHeadP(xafItemNode(head(al_at(tmpl, 1n))))))) {
    return null;
  } else {
    const pset = xafDiscMakePset(params, new Map());
    const fctx0 = [new Map(), null, new Map(), new Map(), null, new Map(), new Map(), null, new Map()];
    const [okt, used] = xafT2ValidateTmpl(tmpl, pset, null, new Map(), fctx0);
    return (al_truthy(okt) ? xafT2AllParamsUsedP(params, used) : null);
  }
}

/**
 * Collect free literal symbols in a candidate template (for non-anaphoric check)
 * Collect free literal symbols from `let`/`let*` binding RHSs while adding LHS binders to template-local scope.
 */
export function xafDiscTmplFreeLetBnds(bitems: unknown, outerL: unknown, curL: unknown, seqP: unknown, acc: unknown): unknown {
  if ((bitems === null)) {
    return [curL, acc];
  } else {
    const bnd = xafItemNode(head(bitems));
    if ((al_eq(al_at(bnd, 0n), sym("list")) && (xafListLen(al_at(bnd, 1n)) === 2n))) {
      const lhs = xafItemNode(head(al_at(bnd, 1n)));
      const rhs = xafItemNode(head(tail(al_at(bnd, 1n))));
      const acc1 = xafDiscTmplFreeSyms(rhs, (al_truthy(seqP) ? curL : outerL), acc);
      const bnm = xafBndLhsSym(bnd);
      const curL2 = ((bnm === null) ? curL : mapPut(curL, bnm, true));
      return xafDiscTmplFreeLetBnds(tail(bitems), outerL, curL2, seqP, acc1);
    } else {
      return xafDiscTmplFreeLetBnds(tail(bitems), outerL, curL, seqP, acc);
    }
  }
}

/** Accumulate free literal symbols across a list of template items. */
export function xafDiscTmplFreeItems(items: unknown, tloc: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return acc;
  } else {
    return xafDiscTmplFreeItems(tail(items), tloc, xafDiscTmplFreeSyms(xafItemNode(head(items)), tloc, acc));
  }
}

/** Collect all free literal symbols in a candidate template to filter out anaphoric captures. */
export function xafDiscTmplFreeSyms(nd: unknown, tloc: unknown, acc: unknown): unknown {
  if ((!(xafUnqInner(nd) === null))) {
    return acc;
  } else if (al_eq(al_at(nd, 0n), sym("quote"))) {
    return acc;
  } else if (al_eq(al_at(nd, 0n), sym("atom"))) {
    if ((al_truthy(xafIsSymNode(nd)) && (!al_truthy(xafIsGsNodeP(nd))))) {
      const low = al_at(nd, 2n);
      if ((al_equal(low, "nil") ||
        al_equal(low, "t") ||
        (al_at(low, 0n) === 58n) ||
        (al_at(low, 0n) === 33n) ||
        tloc.has(low))) {
        return acc;
      } else {
        return cons(low, acc);
      }
    } else {
      return acc;
    }
  } else if (al_eq(al_at(nd, 0n), sym("list"))) {
    const items = al_at(nd, 1n);
    if ((items === null)) {
      return acc;
    } else {
      const hn = xafSymLow(xafItemNode(head(items)));
      if (al_equal(hn, "quote")) {
        return acc;
      } else if (((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) &&
        (xafListLen(items) >= 3n) &&
        al_eq(al_at(xafItemNode(head(tail(items))), 0n), sym("list")))) {
        const [tloc2, acc1] = xafDiscTmplFreeLetBnds(al_at(xafItemNode(head(tail(items))), 1n), tloc, tloc, al_equal(hn, "let*"), acc);
        return xafDiscTmplFreeItems(tail(tail(items)), tloc2, acc1);
      } else if ((al_equal(hn, "lambda") &&
        (xafListLen(items) >= 3n) &&
        al_eq(al_at(xafItemNode(head(tail(items))), 0n), sym("list")))) {
        const [_lhdr, lbody] = xafSkipLambdaHeader(tail(tail(items)));
        return xafDiscTmplFreeItems(lbody, xafBindParamsMap(al_at(xafItemNode(head(tail(items))), 1n), tloc), acc);
      } else if (((al_equal(hn, "mv-let") || al_equal(hn, "bind")) &&
        (xafListLen(items) >= 4n) &&
        al_eq(al_at(xafItemNode(head(tail(items))), 0n), sym("list")))) {
        const acc1 = xafDiscTmplFreeSyms(xafItemNode(nth(2n, items)), tloc, acc);
        return xafDiscTmplFreeItems(tail(tail(tail(items))), xafBindParamsMap(al_at(xafItemNode(head(tail(items))), 1n), tloc), acc1);
      } else {
        return xafDiscTmplFreeItems(items, tloc, acc);
      }
    }
  } else {
    return acc;
  }
}

/** Test whether any free literal symbol in a template is shadowed by a site's lexical bindings. */
export function xafDiscCapturesBoundP(fsyms: unknown, bound: unknown): unknown {
  if ((fsyms === null)) {
    return null;
  } else if (bound.has(head(fsyms))) {
    return true;
  } else {
    return xafDiscCapturesBoundP(tail(fsyms), bound);
  }
}

/**
 * Exact O(1) structural pre-filter on child 1 & child 2 of a template list.
 * Returns nil (wildcard) or #(list len head-low) / #(list-len len) / #(atom low).
 */
export function xafDiscChildFlt(tc: unknown): unknown {
  if ((!(xafUnqInner(tc) === null))) {
    return null;
  } else if (al_eq(al_at(tc, 0n), sym("atom"))) {
    if (al_truthy(xafIsGsNodeP(tc))) {
      return null;
    } else {
      return [sym("atom"), al_at(tc, 2n)];
    }
  } else if (al_eq(al_at(tc, 0n), sym("list"))) {
    const its = al_at(tc, 1n);
    if ((its === null)) {
      return [sym("list-len"), 0n];
    } else {
      const hd = xafItemNode(head(its));
      if (((xafUnqInner(hd) === null) && al_truthy(xafIsSymNode(hd)) && (!al_truthy(xafIsGsNodeP(hd))))) {
        return [sym("list"), xafListLen(its), al_at(hd, 2n)];
      } else {
        return [sym("list-len"), xafListLen(its)];
      }
    }
  } else {
    return null;
  }
}

/** Evaluate a precomputed O(1) structural child filter (`'atom`, `'list`, or `'list-len`) against a candidate CST child node. */
export function xafDiscChildMatchP(flt: unknown, nc: unknown): unknown {
  if ((flt === null)) {
    return true;
  } else {
    const fk = al_at(flt, 0n);
    if (al_eq(fk, sym("atom"))) {
      return (al_eq(al_at(nc, 0n), sym("atom")) && al_equal(al_at(nc, 2n), al_at(flt, 1n)));
    } else if (al_eq(fk, sym("list"))) {
      return (
        al_eq(al_at(nc, 0n), sym("list"))
          ? (() => {
            const its = al_at(nc, 1n);
            return (
              pairp(its)
                ? (() => {
                  const hd = xafItemNode(head(its));
                  return (
                    al_truthy(xafIsSymNode(hd))
                      ? (al_equal(al_at(hd, 2n), al_at(flt, 2n)) && al_bool((xafListLen(its) === al_at(flt, 1n))))
                      : null
                  );
                })()
                : null
            );
          })()
          : null
      );
    } else {
      return (al_eq(al_at(nc, 0n), sym("list")) && al_bool((xafListLen(al_at(nc, 1n)) === al_at(flt, 1n))));
    }
  }
}

/** Apply child-1 and child-2 structural pre-filters to reject non-matching macro sites before running the full Tier 2 matcher. */
export function xafDiscNodeFltOk(f1: unknown, f2: unknown, nd: unknown): unknown {
  const its = al_at(nd, 1n);
  return (
    al_truthy(((f1 === null) ? true : xafDiscChildMatchP(f1, xafItemNode(head(tail(its))))))
      ? ((f2 === null) ? true : xafDiscChildMatchP(f2, xafItemNode(nth(2n, its))))
      : null
  );
}

/** Count non-overlapping Tier 2 foldable matches and exact AST node savings across candidate sites. */
export function xafDiscCountMatchesLoop(spec: unknown, fsyms: unknown, f1: unknown, f2: unknown, sites: unknown, remCnt: unknown, minNeed: unknown, curFile: unknown, skipUntil: unknown, cnt: unknown, savings: unknown): unknown {
  if ((sites === null)) {
    return [cnt, savings];
  } else if ((al_wrap((cnt + remCnt)) < minNeed)) {
    return [0n, 0n];
  } else {
    const s = head(sites);
    const fidx = al_at(s, 0n);
    const inId = al_at(s, 1n);
    const outId = al_at(s, 2n);
    const nd = al_at(s, 3n);
    const bound = al_at(s, 4n);
    const fctx = al_at(s, 5n);
    const sk = ((fidx === curFile) ? skipUntil : -1n);
    if (((inId <= sk) ||
      (!(al_truthy(xafDiscNodeFltOk(f1, f2, nd)))) ||
      al_truthy(xafDiscCapturesBoundP(fsyms, bound)))) {
      return xafDiscCountMatchesLoop(spec, fsyms, f1, f2, tail(sites), al_wrap((remCnt - 1n)), minNeed, fidx, sk, cnt, savings);
    } else {
      const [ok, callNd, ncnt] = xafTryOneT2Core(spec, nd, bound, fctx, true, al_at(s, 7n), al_at(s, 6n), al_at(s, 8n));
      if (al_truthy(ok)) {
        const oldSz = ((al_at(s, 8n) > 0n) ? al_at(s, 8n) : xafAstNodeCount(nd));
        return xafDiscCountMatchesLoop(spec, fsyms, f1, f2, tail(sites), al_wrap((remCnt - 1n)), minNeed, fidx, outId, al_wrap((cnt + 1n)), al_wrap((savings + al_wrap((oldSz - ncnt)))));
      } else {
        return xafDiscCountMatchesLoop(spec, fsyms, f1, f2, tail(sites), al_wrap((remCnt - 1n)), minNeed, fidx, sk, cnt, savings);
      }
    }
  }
}

/** Build the secondary site-index key (`:A:<atom>` or `:L:<len>:<head>`) from a template's child-1 filter to narrow candidate site lookups. */
export function xafDiscTmplSubkey(hak: unknown, f1: unknown): unknown {
  if ((f1 === null)) {
    return null;
  } else if (al_eq(al_at(f1, 0n), sym("atom"))) {
    return (hak + ":A:" + al_at(f1, 1n));
  } else if (al_eq(al_at(f1, 0n), sym("list"))) {
    return (hak + ":L:" + al_str(al_at(f1, 1n)) + ":" + al_at(f1, 2n));
  } else {
    return null;
  }
}

/** Measure true non-overlapping match count and AST savings for a candidate template using the Tier 2 matcher. */
export function xafDiscCountMatches(params: unknown, tmpl: unknown, siteIdx: unknown, minNeed: unknown): unknown {
  const hak = xafDiscHeadArityKey(tmpl);
  const tits = al_at(tmpl, 1n);
  const f1 = (pairp(tail(tits)) ? xafDiscChildFlt(xafItemNode(head(tail(tits)))) : null);
  const subk = xafDiscTmplSubkey(hak, f1);
  const ent = (siteIdx.get(((subk === null) ? hak : subk)) ?? null);
  if (((ent === null) || (head(ent) < minNeed) || al_truthy(xafHasInternalSymLoop([tmpl])))) {
    return [0n, 0n];
  } else {
    const tot = head(ent);
    const sites = tail(ent);
    const f1Chk = ((subk === null) ? f1 : null);
    const f2 = (
      (pairp(tail(tits)) && pairp(tail(tail(tits))))
        ? xafDiscChildFlt(xafItemNode(nth(2n, tits)))
        : null
    );
    const fsyms = xafDiscTmplFreeSyms(tmpl, new Map(), null);
    const spec = ["__xaf_disc_cand__", "__xaf_disc_cand__", params, tmpl];
    return xafDiscCountMatchesLoop(spec, fsyms, f1Chk, f2, sites, tot, minNeed, -1n, -1n, 0n, 0n);
  }
}

/** Validate, deduplicate, and score a candidate template by MDL net node gain (`savings - def_overhead`). */
export function xafDiscScoreTemplate(params: unknown, tmpl: unknown, siteIdx: unknown, minGain: unknown, scopedP: unknown, seen: unknown, cands: unknown): unknown {
  if ((!(al_truthy(xafDiscValidateCand(params, tmpl))))) {
    return [seen, cands];
  } else {
    const canon = xafDiscCanonStr(tmpl);
    if (seen.has(canon)) {
      return [seen, cands];
    } else {
      const seen2 = mapPut(seen, canon, true);
      const arity = xafListLen(params);
      const tmplSz = xafAstNodeCount(tmpl);
      const unitSavings = al_wrap((tmplSz - al_wrap((1n + arity))));
      const defOv = al_wrap(((al_truthy(scopedP) ? 5n : 4n) + al_wrap((arity + tmplSz))));
      if (((!al_truthy(scopedP)) && (unitSavings <= 0n))) {
        return [seen2, cands];
      } else {
        const needGain = al_wrap((minGain + defOv));
        const minNeed = (
          (al_truthy(scopedP) || (needGain <= 0n))
            ? 3n
            : (() => {
              const ceilM = al_wrap(al_div(al_wrap((needGain + al_wrap((unitSavings - 1n)))), unitSavings));
              if ((ceilM > 3n)) {
                return ceilM;
              } else {
                return 3n;
              }
            })()
        );
        const [matches, savings] = xafDiscCountMatches(params, tmpl, siteIdx, minNeed);
        const gain = al_wrap(((al_truthy(scopedP) ? savings : al_wrap((matches * unitSavings))) - defOv));
        if (((matches >= 3n) && (gain >= minGain))) {
          return [seen2, cons([gain, matches, arity, tmplSz, canon, params, tmpl], cands)];
        } else {
          return [seen2, cands];
        }
      }
    }
  }
}

/** Generalize a family of instances via LGG, collapse pure repeated holes, renumber gensyms, and score the candidate. */
export function xafDiscEvalFamily(insts: unknown, siteIdx: unknown, minGain: unknown, scopedP: unknown, seen: unknown, cands: unknown): unknown {
  const [okl, tnd, hcnt] = xafDiscLggBucket(insts);
  if ((okl === null)) {
    return [seen, cands];
  } else {
    const [okp, pairs, captures] = xafDiscCheckBucketLoop(tnd, insts, hcnt, true, xafDiscInitPureMap(0n, hcnt, new Map()), null, new Map(), scopedP);
    if ((okp === null)) {
      return [seen, cands];
    } else {
      const [oka, hToP, params] = xafDiscAssignParamsLoop(0n, hcnt, pairs, new Map(), 0n, null);
      if ((oka === null)) {
        return [seen, cands];
      } else {
        const [lifted, binders] = xafDiscBinderParams(mapKeys(captures), 0n, new Map(), null);
        const tmpl0 = xafDiscFillHoles(tnd, hToP, lifted);
        const allParams = xafRevAppend(binders, params);
        const [tmpl, gfin] = xafDiscRenumGs(tmpl0, new Map(), 0n);
        return xafDiscScoreTemplate(allParams, tmpl, siteIdx, minGain, scopedP, seen, cands);
      }
    }
  }
}

/**
 * Use at most five evenly spaced seeds, including the endpoints. Each pair
 * proposes a template whose support is checked against all eligible sites.
 */
export function xafDiscSampleSeeds(insts: unknown, last: unknown, pos: unknown, picked: unknown, acc: unknown): unknown {
  if ((picked === 5n)) {
    return reverse(acc);
  } else if ((pos === al_wrap(al_div(al_wrap((last * picked)), 4n)))) {
    return xafDiscSampleSeeds(tail(insts), last, al_wrap((pos + 1n)), al_wrap((picked + 1n)), cons(head(insts), acc));
  } else {
    return xafDiscSampleSeeds(tail(insts), last, al_wrap((pos + 1n)), picked, acc);
  }
}

/** Propose pairwise higher-order templates between one seed and remaining seeds to overcome noisy buckets. */
export function xafDiscEvalSeedPairs(seed: unknown, rest: unknown, siteIdx: unknown, minGain: unknown, seen: unknown, cands: unknown): unknown {
  if ((rest === null)) {
    return [seen, cands];
  } else {
    const [seen2, cands2] = xafDiscEvalFamily([seed, head(rest)], siteIdx, minGain, true, seen, cands);
    return xafDiscEvalSeedPairs(seed, tail(rest), siteIdx, minGain, seen2, cands2);
  }
}

/** Evaluate all unordered pairs of sampled bucket seeds in higher-order discovery mode. */
export function xafDiscEvalSeeds(seeds: unknown, siteIdx: unknown, minGain: unknown, seen: unknown, cands: unknown): unknown {
  if ((tail(seeds) === null)) {
    return [seen, cands];
  } else {
    const [seen2, cands2] = xafDiscEvalSeedPairs(head(seeds), tail(seeds), siteIdx, minGain, seen, cands);
    return xafDiscEvalSeeds(tail(seeds), siteIdx, minGain, seen2, cands2);
  }
}

/** Run template generalization and scoring over every skeleton bucket with at least 3 instances. */
export function xafDiscEvalBuckets(bkeys: unknown, bmap: unknown, siteIdx: unknown, minGain: unknown, scopedP: unknown, seen: unknown, cands: unknown): unknown {
  if ((bkeys === null)) {
    return cands;
  } else {
    const rinsts = (bmap.get(head(bkeys)) ?? null);
    if (((rinsts === null) || (tail(rinsts) === null) || (tail(tail(rinsts)) === null))) {
      return xafDiscEvalBuckets(tail(bkeys), bmap, siteIdx, minGain, scopedP, seen, cands);
    } else {
      const insts = reverse(rinsts);
      const [seen2, cands2] = xafDiscEvalFamily(insts, siteIdx, minGain, scopedP, seen, cands);
      if ((al_truthy(scopedP) && pairp(tail(tail(tail(insts)))))) {
        const size = xafListLen(insts);
        const seeds = ((size <= 5n) ? insts : xafDiscSampleSeeds(insts, al_wrap((size - 1n)), 0n, 0n, null));
        const [seen3, cands3] = xafDiscEvalSeeds(seeds, siteIdx, minGain, seen2, cands2);
        return xafDiscEvalBuckets(tail(bkeys), bmap, siteIdx, minGain, scopedP, seen3, cands3);
      } else {
        return xafDiscEvalBuckets(tail(bkeys), bmap, siteIdx, minGain, scopedP, seen2, cands2);
      }
    }
  }
}

/** Total order comparator ranking candidates by MDL gain DESC, match count DESC, then canonical string ASC. */
export function xafDiscCandBetterP(a: readonly unknown[], b: readonly unknown[]): boolean {
  const ga = al_at(a, 0n);
  const gb = al_at(b, 0n);
  if ((ga > gb)) {
    return true;
  } else if ((ga < gb)) {
    return null;
  } else {
    const ma = al_at(a, 1n);
    const mb = al_at(b, 1n);
    if ((ma > mb)) {
      return true;
    } else if ((ma < mb)) {
      return null;
    } else {
      return al_bool((xafDiscStrCmp(al_at(a, 4n), al_at(b, 4n)) < 0n));
    }
  }
}

/** Split a list into two alternating halves for deterministic merge sort. */
export function xafDiscSplitLoop<A>(xs: readonly A[], left: readonly A[], right: readonly A[], toggle: boolean): unknown {
  if ((xs === null)) {
    return [left, right];
  } else if (al_truthy(toggle)) {
    return xafDiscSplitLoop(tail(xs), cons(head(xs), left), right, null);
  } else {
    return xafDiscSplitLoop(tail(xs), left, cons(head(xs), right), true);
  }
}

/** Merge two sorted lists under a checked binary comparator. */
export function xafDiscMergeLoop<A>(xs: readonly A[], ys: readonly A[], cmp: XafCmp<A>, acc: readonly A[]): readonly A[] {
  if ((xs === null)) {
    return xafRevAppend(acc, ys);
  } else if ((ys === null)) {
    return xafRevAppend(acc, xs);
  } else if (al_truthy(cmp(head(xs), head(ys)))) {
    return xafDiscMergeLoop(tail(xs), ys, cmp, cons(head(xs), acc));
  } else {
    return xafDiscMergeLoop(xs, tail(ys), cmp, cons(head(ys), acc));
  }
}

/** Generic deterministic merge sort parameterized by a checked binary comparator. */
export function xafDiscMergeSort<A>(xs: readonly A[], cmp: XafCmp<A>): readonly A[] {
  if (((xs === null) || (tail(xs) === null))) {
    return xs;
  } else {
    const [l, r] = xafDiscSplitLoop(xs, null, null, true);
    return xafDiscMergeLoop(xafDiscMergeSort(l, cmp), xafDiscMergeSort(r, cmp), cmp, null);
  }
}

/** Deterministically merge-sort discovered macro candidates. */
export function xafDiscSortCands(xs: readonly (readonly unknown[])[]): readonly (readonly unknown[])[] {
  return xafDiscMergeSort(xs, xafDiscCandBetterP);
}

/** Take the top-N highest-ranked items from a list. */
export function xafDiscTakeLoop<A>(xs: readonly A[], n: bigint, acc: readonly A[]): readonly A[] {
  if (((xs === null) || (n <= 0n))) {
    return reverse(acc);
  } else {
    return xafDiscTakeLoop(tail(xs), al_wrap((n - 1n)), cons(head(xs), acc));
  }
}

/** Format a macro parameter list as space-separated names. */
export function xafDiscJoinParams(params: XafStrlist, acc: XafStrlist): string {
  if ((params === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const acc2 = ((acc === null) ? [head(params)] : cons(head(params), cons(" ", acc)));
    return xafDiscJoinParams(tail(params), acc2);
  }
}

/** Allocate the next `<prefix><idx>` macro name unused anywhere in the input files. */
export function xafDiscNextFreeName(prefix: string, idx: bigint, used: XafStrset): unknown {
  const cand = (prefix + al_str(idx));
  const low = stringDowncase(cand);
  if (used.has(low)) {
    return xafDiscNextFreeName(prefix, al_wrap((idx + 1n)), used);
  } else {
    return [cand, al_wrap((idx + 1n)), mapPut(used, low, true)];
  }
}

/** Pretty-print ranked macro candidates as ready-to-paste `(defmacro ...)` blocks with MDL stats. */
export function xafDiscFormatCands(cands: unknown, prefix: unknown, rank: unknown, nameIdx: unknown, used: unknown, acc: unknown): unknown {
  if ((cands === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const c = head(cands);
    const gain = al_at(c, 0n);
    const matches = al_at(c, 1n);
    const arity = al_at(c, 2n);
    const tmplSz = al_at(c, 3n);
    const params = al_at(c, 5n);
    const tmpl = al_at(c, 6n);
    const [mname, nextIdx, used2] = xafDiscNextFreeName(prefix, nameIdx, used);
    const pstr = xafDiscJoinParams(params, null);
    const qqNd = [sym("quote"), "`", xafMkItem(null, tmpl, ""), -1n, -1n, -1n];
    const bodyS = xafEmitNode("", qqNd, 2n);
    const block = ("\n\n;; [" + al_str(rank) + "] gain=" + al_str(gain) + " matches=" + al_str(matches) + " arity=" + al_str(arity) + " tmpl_nodes=" + al_str(tmplSz) + "\n(defmacro " + mname + " (" + pstr + ")\n  " + bodyS + ")");
    return xafDiscFormatCands(tail(cands), prefix, al_wrap((rank + 1n)), nextIdx, used2, cons(block, acc));
  }
}

/** End-to-end macro discovery pipeline over `(path . src)` pairs returning formatted `defmacro` suggestions. */
export function xafDiscoverSources(srcPairs: readonly [string, string][], dcfg: readonly unknown[]): unknown {
  const prefix = al_vec_get_or(dcfg, 1n, "auto-mac-");
  const minGain = al_vec_get_or(dcfg, 2n, 25n);
  const maxCnt = al_vec_get_or(dcfg, 3n, 15n);
  const scopedP = al_vec_get_or(dcfg, 4n, null);
  if ((!al_truthy(xafDiscValidPrefixP(prefix)))) {
    return [null, ("alien-fmt: invalid --discover-prefix: " + prefix), null];
  } else {
    const [ok, sites, used] = xafDiscParseAllFiles(srcPairs, 0n, null, new Map());
    if ((ok === null)) {
      return [null, sites, null];
    } else {
      const [siteIdx, bmap, bkeys] = xafDiscIndexSites(sites, scopedP, new Map(), new Map(), null);
      const rawCands = xafDiscEvalBuckets(bkeys, bmap, siteIdx, minGain, scopedP, new Map(), null);
      const sorted = xafDiscSortCands(rawCands);
      const top = xafDiscTakeLoop(sorted, maxCnt, null);
      const mode = (al_truthy(scopedP) ? "--discover-higher-order" : "--discover-macros");
      const hdr = (";; alien-fmt " + mode + ": " + al_str(xafListLen(top)) + " candidate(s) (files=" + al_str(xafListLen(srcPairs)) + " min_gain=" + al_str(minGain) + " max=" + al_str(maxCnt) + ")");
      const out = (hdr + xafDiscFormatCands(top, prefix, 1n, 1n, used, null));
      return [true, out, top];
    }
  }
}

/** Read all input file paths into `(path . content)` pairs for multi-file macro discovery, failing cleanly on I/O errors. */
/** @caps (!fs-ro !try) */
export function xafDiscReadFiles(files: XafStrlist, acc: readonly [string, string][]): unknown {
  if ((files === null)) {
    return [true, reverse(acc)];
  } else {
    const path = head(files);
    const [rok, src] = xafReadSourceSafe(path);
    if ((rok === null)) {
      return [null, src];
    } else {
      return xafDiscReadFiles(tail(files), cons(cons(path, src), acc));
    }
  }
}

/** CLI runner for `--discover-macros` / `--discover-higher-order` that reads files and prints candidates. */
/** @caps (!io !fs-ro !try) */
export function xafDiscoverFiles(files: XafStrlist, dcfg: readonly unknown[]): bigint {
  const [rok, srcPairs] = xafDiscReadFiles(files, null);
  if ((rok === null)) {
    printErr(("alien-fmt: " + srcPairs));
    return 1n;
  } else {
    const [ok, out, top] = xafDiscoverSources(srcPairs, dcfg);
    if ((ok === null)) {
      printErr(out);
      return 1n;
    } else {
      print(out);
      return 0n;
    }
  }
}

