// [Alien pure view (js) | 81 fns, 0 structs | 3 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s) => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_truthy = (x) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x) => (x ? true : null); // Alien predicates return true or null (nil)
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
function al_vec_ref(v, i) { // negative i counts from the end; out of range is an error
  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= v.length) throw new Error("Index out of bounds");
  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
function al_map_get_or(m, k, d) { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** True when byte `c` is a Lisp delimiter matching `xa-std-is-delim` in `src/xa_stdlib.aln`. */
// local
/** @param {bigint} c @returns {boolean} */
function xacWuDelimP(c) {
  return (
    al_bool((c === 9n)) ||
    (
      al_bool((c === 10n)) ||
      (
        al_bool((c === 13n)) ||
        (
          al_bool((c === 32n)) ||
          (
            al_bool((c === 34n)) ||
            (
              al_bool((c === 39n)) ||
              (
                al_bool((c === 40n)) ||
                (
                  al_bool((c === 41n)) ||
                  (al_bool((c === 44n)) || (al_bool((c === 59n)) || al_bool((c === 96n))))
                )
              )
            )
          )
        )
      )
    )
  );
}

/** Advance to the end of a bare atom starting at `i` in `s`, matching `xa-std-scan-atom`. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @returns {bigint} */
function xacWuTokEnd(s, i, n) {
  if (((i < n) && (!(al_truthy(xacWuDelimP(al_at(s, i))))))) {
    return xacWuTokEnd(s, al_wrap((i + 1n)), n);
  } else {
    return i;
  }
}

/** Skip a double-quoted string literal starting right after `"`, returning `(vec next-i next-ln next-ls)` or nil on EOF. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} ln @param {bigint} ls @returns {unknown} */
function xacWuSkipStr(s, i, n, ln, ls) {
  if ((i >= n)) {
    return null;
  } else if ((al_at(s, i) === 92n)) {
    if ((al_wrap((i + 1n)) >= n)) {
      return null;
    } else {
      const nc = al_at(s, al_wrap((i + 1n)));
      return xacWuSkipStr(s, al_wrap((i + 2n)), n, ((nc === 10n) ? al_wrap((ln + 1n)) : ln), ((nc === 10n) ? al_wrap((i + 2n)) : ls));
    }
  } else if ((al_at(s, i) === 34n)) {
    return [al_wrap((i + 1n)), ln, ls];
  } else if ((al_at(s, i) === 10n)) {
    return xacWuSkipStr(s, al_wrap((i + 1n)), n, al_wrap((ln + 1n)), al_wrap((i + 1n)));
  } else {
    return xacWuSkipStr(s, al_wrap((i + 1n)), n, ln, ls);
  }
}

/** Decode a single backslash escape character inside a `|...|` bar-quoted symbol, matching `xa-std-unesc`. */
// local
/** @param {bigint} c @returns {string} */
function xacWuUnesc(c) {
  if ((c === 110n)) {
    return "\n";
  } else if ((c === 116n)) {
    return "\t";
  } else if ((c === 114n)) {
    return "\r";
  } else if ((c === 34n)) {
    return "\"";
  } else if ((c === 92n)) {
    return "\\";
  } else {
    return bytesByte(c);
  }
}

/** Scan a `|...|` bar-quoted symbol starting right after `|`, returning `(vec next-i next-ln next-ls text)` or nil on EOF. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} ln @param {bigint} ls @param {XacStrlist} acc @returns {unknown} */
function xacWuReadBar(s, i, n, ln, ls, acc) {
  if ((i >= n)) {
    return null;
  } else {
    const c = al_at(s, i);
    if ((c === 92n)) {
      if ((al_wrap((i + 1n)) >= n)) {
        return null;
      } else {
        const nc = al_at(s, al_wrap((i + 1n)));
        const nln = ((nc === 10n) ? al_wrap((ln + 1n)) : ln);
        const nls = ((nc === 10n) ? al_wrap((i + 2n)) : ls);
        return xacWuReadBar(s, al_wrap((i + 2n)), n, nln, nls, cons(xacWuUnesc(nc), acc));
      }
    } else if ((c === 124n)) {
      return [al_wrap((i + 1n)), ln, ls, bytesConcat(reverse(acc))];
    } else if ((c === 10n)) {
      return xacWuReadBar(s, al_wrap((i + 1n)), n, al_wrap((ln + 1n)), al_wrap((i + 1n)), cons("\n", acc));
    } else {
      return xacWuReadBar(s, al_wrap((i + 1n)), n, ln, ls, cons(bytesByte(c), acc));
    }
  }
}

/** Advance past contiguous ASCII decimal digits in `s` starting at `i`. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @returns {bigint} */
function xacWuScanDigits(s, i, n) {
  if (((i < n) && (al_at(s, i) >= 48n) && (al_at(s, i) <= 57n))) {
    return xacWuScanDigits(s, al_wrap((i + 1n)), n);
  } else {
    return i;
  }
}

/** True when bare token `tok` matches Alien's base-10 integer or f64 literal grammar (`xa-std-parse-atom`). */
// local
/** @param {string} tok @returns {boolean} */
function xacWuNumTokP(tok) {
  const n = al_len(tok);
  if ((n === 0n)) {
    return null;
  } else {
    const c0 = al_at(tok, 0n);
    const signed = (al_bool((c0 === 45n)) || al_bool((c0 === 43n)));
    const i1 = (al_truthy(signed) ? 1n : 0n);
    const e1 = xacWuScanDigits(tok, i1, n);
    if ((e1 === i1)) {
      return null;
    } else if ((e1 === n)) {
      return al_bool((!(c0 === 43n)));
    } else {
      const dot = (al_bool((e1 < n)) && al_bool((al_at(tok, e1) === 46n)));
      const e2 = (al_truthy(dot) ? xacWuScanDigits(tok, al_wrap((e1 + 1n)), n) : e1);
      if ((al_truthy(dot) && (e2 === al_wrap((e1 + 1n))))) {
        return null;
      } else {
        const e3 = (
          ((e2 < n) && ((al_at(tok, e2) === 101n) || (al_at(tok, e2) === 69n)))
            ? (() => {
              const j = (
                ((al_wrap((e2 + 1n)) < n) &&
                  ((al_at(tok, al_wrap((e2 + 1n))) === 45n) || (al_at(tok, al_wrap((e2 + 1n))) === 43n)))
                  ? al_wrap((e2 + 2n))
                  : al_wrap((e2 + 1n))
              );
              const k = xacWuScanDigits(tok, j, n);
              if ((k === j)) {
                return -1n;
              } else {
                return k;
              }
            })()
            : e2
        );
        return ((e3 === n) ? (al_truthy(dot) ? dot : al_bool((e3 > e2))) : null);
      }
    }
  }
}

/** Convert any stray `'dot` marker node back to an ordinary `'sym` `"."` node. */
// local
/** @param {readonly unknown[]} nd @returns {readonly unknown[]} */
function xacWuUndot(nd) {
  if (al_eq(al_at(nd, 0n), sym("dot"))) {
    return [sym("sym"), ".", al_at(nd, 2n), al_at(nd, 3n), al_at(nd, 4n), al_at(nd, 5n)];
  } else {
    return nd;
  }
}

/** Reverse accumulated frame elements while normalizing any stray `'dot` markers to `'sym` `"."`. */
// local
/** @param {readonly (readonly unknown[])[]} rxs @param {readonly (readonly unknown[])[]} acc @returns {readonly (readonly unknown[])[]} */
function xacWuFixDots(rxs, acc) {
  if ((rxs === null)) {
    return acc;
  } else {
    return xacWuFixDots(tail(rxs), cons(xacWuUndot(head(rxs)), acc));
  }
}

/** True when reversed frame elements `rxs` have a bare `'dot` marker in penultimate position. */
// local
/** @param {readonly (readonly unknown[])[]} rxs @returns {boolean} */
function xacWuDotPenultP(rxs) {
  return (
    pairp(rxs) &&
    (pairp(tail(rxs)) && (pairp(tail(tail(rxs))) && al_eq(al_at(nth(1n, rxs), 0n), sym("dot"))))
  );
}

/** Attach finished spanned node `nd` onto pending prefix frames and the enclosing list/vector or top-level list. */
// local
/** @param {readonly unknown[]} nd @param {readonly (readonly unknown[])[]} open @param {readonly (readonly unknown[])[]} tops @returns {[readonly (readonly unknown[])[], readonly (readonly unknown[])[]]} */
function xacWuAttach(nd, open, tops) {
  if ((open === null)) {
    return cons(null, cons(nd, tops));
  } else if (al_eq(al_at(head(open), 0n), sym("pfx"))) {
    const pf = head(open);
    return xacWuAttach([al_at(pf, 1n), nd, al_at(pf, 2n), al_at(pf, 3n), al_at(pf, 4n), al_at(nd, 5n)], tail(open), tops);
  } else {
    const fr = head(open);
    return cons(
      cons(
        [al_at(fr, 0n), cons(nd, al_at(fr, 1n)), al_at(fr, 2n), al_at(fr, 3n), al_at(fr, 4n)],
        tail(open)
      ),
      tops
    );
  }
}

/** Close the active `'list` or `'vec` frame on `)` at byte `i`, returning `(cons open tops)` or nil on syntax error. */
// local
/** @param {bigint} i @param {readonly (readonly unknown[])[]} open @param {readonly (readonly unknown[])[]} tops @returns {unknown} */
function xacWuCloseParen(i, open, tops) {
  if (((open === null) || al_eq(al_at(head(open), 0n), sym("pfx")))) {
    return null;
  } else {
    const fr = head(open);
    const fkind = al_at(fr, 0n);
    const ritems = al_at(fr, 1n);
    const ln = al_at(fr, 2n);
    const col = al_at(fr, 3n);
    const s0 = al_at(fr, 4n);
    if (al_eq(fkind, sym("vec"))) {
      if (al_truthy(xacWuDotPenultP(ritems))) {
        return null;
      } else {
        return xacWuAttach([sym("vec"), xacWuFixDots(ritems, null), ln, col, s0, al_wrap((i + 1n))], tail(open), tops);
      }
    } else if (al_truthy(xacWuDotPenultP(ritems))) {
      const nd = [
        sym("dlist"),
        cons(xacWuFixDots(tail(tail(ritems)), null), xacWuUndot(head(ritems))),
        ln,
        col,
        s0,
        al_wrap((i + 1n))
      ];
      return xacWuAttach(nd, tail(open), tops);
    } else {
      return xacWuAttach([sym("list"), xacWuFixDots(ritems, null), ln, col, s0, al_wrap((i + 1n))], tail(open), tops);
    }
  }
}

/** Explicit-stack spanned S-expression reader matching `xa-std-parse-lisp` (shebang, `#(...)`, `|...|`, dotted pairs). */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} ln @param {bigint} ls @param {readonly (readonly unknown[])[]} open @param {readonly (readonly unknown[])[]} tops @returns {readonly (readonly unknown[])[]} */
function xacWuParseLoop(s, i, n, ln, ls, open, tops) {
  if ((i >= n)) {
    if ((open === null)) {
      return xacWuFixDots(tops, null);
    } else {
      return null;
    }
  } else {
    const c = al_at(s, i);
    if (((i === 0n) && (c === 35n) && (1n < n) && (al_at(s, 1n) === 33n))) {
      const nl = stringFind(s, "\n", 0n);
      if ((nl < 0n)) {
        return null;
      } else {
        return xacWuParseLoop(s, al_wrap((nl + 1n)), n, 2n, al_wrap((nl + 1n)), open, tops);
      }
    } else if ((c === 10n)) {
      return xacWuParseLoop(s, al_wrap((i + 1n)), n, al_wrap((ln + 1n)), al_wrap((i + 1n)), open, tops);
    } else if (((c === 32n) || (c === 9n) || (c === 13n))) {
      return xacWuParseLoop(s, al_wrap((i + 1n)), n, ln, ls, open, tops);
    } else if ((c === 59n)) {
      const nl = stringFind(s, "\n", i);
      if ((nl < 0n)) {
        if ((open === null)) {
          return xacWuFixDots(tops, null);
        } else {
          return null;
        }
      } else {
        return xacWuParseLoop(s, al_wrap((nl + 1n)), n, al_wrap((ln + 1n)), al_wrap((nl + 1n)), open, tops);
      }
    } else if ((c === 40n)) {
      return xacWuParseLoop(s, al_wrap((i + 1n)), n, ln, ls, cons([sym("list"), null, ln, al_wrap((al_wrap((i - ls)) + 1n)), i], open), tops);
    } else if (((c === 35n) && (al_wrap((i + 1n)) < n) && (al_at(s, al_wrap((i + 1n))) === 40n))) {
      return xacWuParseLoop(s, al_wrap((i + 2n)), n, ln, ls, cons([sym("vec"), null, ln, al_wrap((al_wrap((i - ls)) + 1n)), i], open), tops);
    } else if ((c === 41n)) {
      const atR = xacWuCloseParen(i, open, tops);
      if ((atR === null)) {
        return null;
      } else {
        return xacWuParseLoop(s, al_wrap((i + 1n)), n, ln, ls, head(atR), tail(atR));
      }
    } else if ((c === 39n)) {
      return xacWuParseLoop(s, al_wrap((i + 1n)), n, ln, ls, cons([sym("pfx"), sym("quote"), ln, al_wrap((al_wrap((i - ls)) + 1n)), i], open), tops);
    } else if ((c === 96n)) {
      return xacWuParseLoop(s, al_wrap((i + 1n)), n, ln, ls, cons([sym("pfx"), sym("qq"), ln, al_wrap((al_wrap((i - ls)) + 1n)), i], open), tops);
    } else if ((c === 44n)) {
      const sp = (al_bool((al_wrap((i + 1n)) < n)) && al_bool((al_at(s, al_wrap((i + 1n))) === 64n)));
      return xacWuParseLoop(s, al_wrap((i + (al_truthy(sp) ? 2n : 1n))), n, ln, ls, cons(
        [sym("pfx"), (al_truthy(sp) ? sym("unqs") : sym("unq")), ln, al_wrap((al_wrap((i - ls)) + 1n)), i],
        open
      ), tops);
    } else if ((c === 34n)) {
      const r = xacWuSkipStr(s, al_wrap((i + 1n)), n, ln, ls);
      if ((r === null)) {
        return null;
      } else {
        const atR = xacWuAttach([sym("str"), "", ln, al_wrap((al_wrap((i - ls)) + 1n)), i, al_at(r, 0n)], open, tops);
        return xacWuParseLoop(s, al_at(r, 0n), n, al_at(r, 1n), al_at(r, 2n), head(atR), tail(atR));
      }
    } else if ((c === 124n)) {
      const r = xacWuReadBar(s, al_wrap((i + 1n)), n, ln, ls, null);
      if ((r === null)) {
        return null;
      } else {
        const atR = xacWuAttach([sym("bsym"), al_at(r, 3n), ln, al_wrap((al_wrap((i - ls)) + 1n)), i, al_at(r, 0n)], open, tops);
        return xacWuParseLoop(s, al_at(r, 0n), n, al_at(r, 1n), al_at(r, 2n), head(atR), tail(atR));
      }
    } else {
      const e = xacWuTokEnd(s, al_wrap((i + 1n)), n);
      const tok = al_sub(s, i, e);
      const pfxP = (pairp(open) && al_eq(al_at(head(open), 0n), sym("pfx")));
      const kind = (((!al_truthy(pfxP)) && al_equal(tok, ".")) ? sym("dot") : (al_truthy(xacWuNumTokP(tok)) ? sym("num") : sym("sym")));
      const atR = xacWuAttach([kind, tok, ln, al_wrap((al_wrap((i - ls)) + 1n)), i, e], open, tops);
      return xacWuParseLoop(s, e, n, ln, ls, head(atR), tail(atR));
    }
  }
}

/** Push paired `(cons span-elem real-elem)` entries for a proper list, returning updated worklist or nil on mismatch. */
// local
/** @param {readonly (readonly unknown[])[]} ses @param {unknown} r @param {readonly unknown[]} stk @returns {unknown} */
function xacWuPairList(ses, r, stk) {
  if ((ses === null)) {
    if ((r === null)) {
      return cons(true, stk);
    } else {
      return null;
    }
  } else if ((!pairp(r))) {
    return null;
  } else {
    return xacWuPairList(tail(ses), tail(r), cons(cons(head(ses), head(r)), stk));
  }
}

/** Push paired `(cons span-elem real-elem)` entries for a dotted list, returning `(cons t stk)` or nil on mismatch. */
// local
/** @param {readonly (readonly unknown[])[]} ses @param {readonly unknown[]} tl @param {unknown} r @param {readonly unknown[]} stk @returns {unknown} */
function xacWuPairDlist(ses, tl, r, stk) {
  if ((ses === null)) {
    return cons(true, cons(cons(tl, r), stk));
  } else if ((!pairp(r))) {
    return null;
  } else {
    return xacWuPairDlist(tail(ses), tl, tail(r), cons(cons(head(ses), head(r)), stk));
  }
}

/** Push paired `(cons span-elem real-elem)` entries for a vector literal, returning `(cons t stk)` or nil on mismatch. */
// local
/** @param {readonly (readonly unknown[])[]} ses @param {unknown} rv @param {bigint} idx @param {readonly unknown[]} stk @returns {unknown} */
function xacWuPairVec(ses, rv, idx, stk) {
  if ((ses === null)) {
    return cons(true, stk);
  } else {
    return xacWuPairVec(tail(ses), rv, al_wrap((idx + 1n)), cons(cons(head(ses), al_vec_ref(rv, idx)), stk));
  }
}

/** Iterative fail-closed structural parity check verifying a spanned AST matches `xa-std-parse-lisp` output exactly. */
// local
/** @param {readonly unknown[]} stk @returns {boolean} */
function xacWuParityStk(stk) {
  if ((stk === null)) {
    return true;
  } else {
    const it = head(stk);
    const nd = head(it);
    const r = tail(it);
    const rest = tail(stk);
    const k = al_at(nd, 0n);
    if (al_eq(k, sym("sym"))) {
      const low = stringDowncase(al_at(nd, 1n));
      if (al_equal(low, "nil")) {
        return ((r === null) ? xacWuParityStk(rest) : null);
      } else {
        return (
          symbolp(r)
            ? ((!(r === null)) ? (al_equal(symbolToString(r), low) ? xacWuParityStk(rest) : null) : null)
            : null
        );
      }
    } else if (al_eq(k, sym("bsym"))) {
      const low = stringDowncase(al_at(nd, 1n));
      return (
        symbolp(r)
          ? ((!(r === null)) ? (al_equal(symbolToString(r), low) ? xacWuParityStk(rest) : null) : null)
          : null
      );
    } else if (al_eq(k, sym("str"))) {
      return (stringp(r) ? xacWuParityStk(rest) : null);
    } else if (al_eq(k, sym("num"))) {
      return ((numberp(r) || f64p(r)) ? xacWuParityStk(rest) : null);
    } else if ((al_eq(k, sym("quote")) || al_eq(k, sym("qq")) || al_eq(k, sym("unq")) || al_eq(k, sym("unqs")))) {
      const qsym = (al_eq(k, sym("quote")) ? sym("quote") : (al_eq(k, sym("qq")) ? sym("quasiquote") : (al_eq(k, sym("unq")) ? sym("unquote") : sym("unquote-splicing"))));
      return (
        pairp(r)
          ? (
            al_eq(head(r), qsym)
              ? (
                pairp(tail(r))
                  ? ((tail(tail(r)) === null) ? xacWuParityStk(cons(cons(al_at(nd, 1n), nth(1n, r)), rest)) : null)
                  : null
              )
              : null
          )
          : null
      );
    } else if (al_eq(k, sym("vec"))) {
      return (
        vecp(r)
          ? (
            (al_len(al_at(nd, 1n)) === al_len(r))
              ? (() => {
                const pr = xacWuPairVec(al_at(nd, 1n), r, 0n, rest);
                return ((!(pr === null)) ? xacWuParityStk(tail(pr)) : null);
              })()
              : null
          )
          : null
      );
    } else if (al_eq(k, sym("list"))) {
      const pr = xacWuPairList(al_at(nd, 1n), r, rest);
      return ((!(pr === null)) ? xacWuParityStk(tail(pr)) : null);
    } else if (al_eq(k, sym("dlist"))) {
      const pr = xacWuPairDlist(head(al_at(nd, 1n)), tail(al_at(nd, 1n)), r, rest);
      return ((!(pr === null)) ? xacWuParityStk(tail(pr)) : null);
    } else {
      return null;
    }
  }
}

/** Keep only top-level spanned forms whose structure agrees 100% with the corresponding `xa-std-parse-lisp` form. */
// local
/** @param {readonly (readonly unknown[])[]} sfs @param {readonly unknown[]} rfs @param {readonly (readonly unknown[])[]} acc @returns {readonly (readonly unknown[])[]} */
function xacWuFilterParity(sfs, rfs, acc) {
  if (((sfs === null) && (rfs === null))) {
    return reverse(acc);
  } else if (((sfs === null) || (rfs === null))) {
    return null;
  } else if (al_truthy(xacWuParityStk([cons(head(sfs), head(rfs))]))) {
    return xacWuFilterParity(tail(sfs), tail(rfs), cons(head(sfs), acc));
  } else {
    return xacWuFilterParity(tail(sfs), tail(rfs), acc);
  }
}

/** Back up byte index `e` past any UTF-8 continuation bytes (`0x80..0xBF`) so truncation never splits a character. */
// local
/** @param {string} src @param {bigint} s0 @param {bigint} e @returns {bigint} */
function xacWuTrimUtf8(src, s0, e) {
  if (((e > s0) && (al_at(src, e) >= 128n) && (al_at(src, e) < 192n))) {
    return xacWuTrimUtf8(src, s0, al_wrap((e - 1n)));
  } else {
    return e;
  }
}

/** Extract a UTF-8-safe single-line source snippet (at most 64 bytes) for spanned node `nd`. */
// local
/** @param {string} src @param {readonly unknown[]} nd @returns {string} */
function xacWuSnippet(src, nd) {
  const s0 = al_at(nd, 4n);
  const e0 = al_at(nd, 5n);
  const nl = stringFind(src, "\n", s0);
  const e1 = (((nl >= 0n) && (nl < e0)) ? nl : e0);
  const e2 = (((e1 > s0) && (al_at(src, al_wrap((e1 - 1n))) === 13n)) ? al_wrap((e1 - 1n)) : e1);
  const e3 = ((al_wrap((e2 - s0)) > 64n) ? xacWuTrimUtf8(src, s0, al_wrap((s0 + 64n))) : e2);
  if ((e3 > s0)) {
    return al_sub(src, s0, e3);
  } else {
    return "";
  }
}

/** Lowercased symbol name of spanned node `nd`, or "" if not a `'sym` or `'bsym` node. */
// local
/** @param {readonly unknown[]} nd @returns {string} */
function xacWuSymLow(nd) {
  if ((al_eq(al_at(nd, 0n), sym("sym")) || al_eq(al_at(nd, 0n), sym("bsym")))) {
    return stringDowncase(al_at(nd, 1n));
  } else {
    return "";
  }
}

/** Lowercased head symbol of spanned `'list` node `nd`, or "". */
// local
/** @param {readonly unknown[]} nd @returns {string} */
function xacWuHead(nd) {
  if ((al_eq(al_at(nd, 0n), sym("list")) && pairp(al_at(nd, 1n)))) {
    return xacWuSymLow(head(al_at(nd, 1n)));
  } else {
    return "";
  }
}

/** Extract lowercased binder name from a spanned parameter or let-binding LHS node. */
// local
/** @param {readonly unknown[]} nd @returns {string} */
function xacWuBinderName(nd) {
  if ((al_eq(al_at(nd, 0n), sym("sym")) || al_eq(al_at(nd, 0n), sym("bsym")))) {
    return stringDowncase(al_at(nd, 1n));
  } else if ((al_eq(al_at(nd, 0n), sym("list")) && pairp(al_at(nd, 1n)))) {
    return xacWuSymLow(head(al_at(nd, 1n)));
  } else {
    return "";
  }
}

/** Bind all parameter names of a spanned parameter list node into `env`. */
// local
/** @param {unknown} ps @param {XacStrset} env @returns {XacStrset} */
function xacWuBindParams(ps, env) {
  if ((!pairp(ps))) {
    return env;
  } else {
    const nm = xacWuBinderName(head(ps));
    return xacWuBindParams(tail(ps), ((al_equal(nm, "") || al_equal(nm, "_")) ? env : mapPut(env, nm, true)));
  }
}

/** Skip optional `-> Type` and effect tag clauses at the start of a spanned body list. */
// local
/** @param {readonly (readonly unknown[])[]} body @returns {readonly (readonly unknown[])[]} */
function xacWuSkipRetEff(body) {
  const b1 = (
    (pairp(body) && al_equal(xacWuSymLow(head(body)), "->") && pairp(tail(body)))
      ? tail(tail(body))
      : body
  );
  const h = (pairp(b1) ? head(b1) : null);
  const hs = (al_truthy(h) ? xacWuSymLow(h) : "");
  const hcs = (al_truthy(h) ? xacWuHead(h) : "");
  if ((pairp(b1) &&
    pairp(tail(b1)) &&
    (al_truthy(xacStartsWithP(hs, "!")) || al_truthy(xacStartsWithP(hcs, "!"))))) {
    return tail(b1);
  } else {
    return b1;
  }
}

/** Insert variant constructor names from one `(data ...)` variant list into `acc`. */
// local
/** @param {readonly (readonly unknown[])[]} vs @param {XacStrset} acc @returns {XacStrset} */
function xacWuAddDataVariants(vs, acc) {
  if ((vs === null)) {
    return acc;
  } else {
    const v = head(vs);
    const nm = ((al_eq(al_at(v, 0n), sym("sym")) || al_eq(al_at(v, 0n), sym("bsym"))) ? stringDowncase(al_at(v, 1n)) : ((al_eq(al_at(v, 0n), sym("list")) && pairp(al_at(v, 1n))) ? xacWuSymLow(head(al_at(v, 1n))) : ""));
    return xacWuAddDataVariants(tail(vs), (al_equal(nm, "") ? acc : mapPut(acc, nm, true)));
  }
}

/** Insert symbol names from an `(import mod :only (...))` list into `acc`. */
// local
/** @param {readonly (readonly unknown[])[]} xs @param {XacStrset} acc @returns {XacStrset} */
function xacWuAddOnlySyms(xs, acc) {
  if ((xs === null)) {
    return acc;
  } else {
    const nm = xacWuSymLow(head(xs));
    return xacWuAddOnlySyms(tail(xs), (al_equal(nm, "") ? acc : mapPut(acc, nm, true)));
  }
}

/** Scan `(import mod opts...)` clauses, adding `:only` names to `dvars` and flagging unqualified imports. */
// local
/** @param {readonly (readonly unknown[])[]} opts @param {XacStrset} dvars @param {boolean} hasAs @param {boolean} hasOnly @returns {[XacStrset, boolean]} */
function xacWuScanImportOpts(opts, dvars, hasAs, hasOnly) {
  if ((opts === null)) {
    return cons(dvars, al_bool((!(al_truthy(hasAs) || al_truthy(hasOnly)))));
  } else {
    const kw = xacWuSymLow(head(opts));
    if ((al_equal(kw, ":as") && pairp(tail(opts)))) {
      return xacWuScanImportOpts(tail(tail(opts)), dvars, true, hasOnly);
    } else if ((al_equal(kw, ":only") && pairp(tail(opts)) && al_eq(al_at(nth(1n, opts), 0n), sym("list")))) {
      return xacWuScanImportOpts(tail(tail(opts)), xacWuAddOnlySyms(al_at(nth(1n, opts), 1n), dvars), hasAs, true);
    } else {
      return cons(dvars, true);
    }
  }
}

/** Collect `(vec dvars has-unqual-imp macs)` across top-level and `(module ...)` forms. */
// local
/** @param {readonly (readonly unknown[])[]} forms @param {XacStrset} dvars @param {boolean} unqual @param {XacStrset} macs @returns {readonly unknown[]} */
function xacWuCollectTopInfo(forms, dvars, unqual, macs) {
  if ((forms === null)) {
    return [dvars, unqual, macs];
  } else {
    const f = head(forms);
    const h = xacWuHead(f);
    if ((al_equal(h, "module") && pairp(al_at(f, 1n)) && pairp(tail(al_at(f, 1n))))) {
      return xacWuCollectTopInfo(append(tail(tail(al_at(f, 1n))), tail(forms)), dvars, unqual, macs);
    } else if ((al_equal(h, "data") && pairp(al_at(f, 1n)) && pairp(tail(al_at(f, 1n))))) {
      return xacWuCollectTopInfo(tail(forms), xacWuAddDataVariants(tail(tail(al_at(f, 1n))), dvars), unqual, macs);
    } else if ((al_equal(h, "import") && pairp(al_at(f, 1n)) && pairp(tail(al_at(f, 1n))))) {
      const ir = xacWuScanImportOpts(tail(tail(al_at(f, 1n))), dvars, null, null);
      return xacWuCollectTopInfo(tail(forms), head(ir), (al_truthy(unqual) ? unqual : tail(ir)), macs);
    } else if ((al_equal(h, "defmacro") && pairp(al_at(f, 1n)) && pairp(tail(al_at(f, 1n))))) {
      const mn = xacWuSymLow(nth(1n, al_at(f, 1n)));
      return xacWuCollectTopInfo(tail(forms), dvars, unqual, (al_equal(mn, "") ? macs : mapPut(macs, mn, true)));
    } else {
      return xacWuCollectTopInfo(tail(forms), dvars, unqual, macs);
    }
  }
}

/** Bind pattern variables from a spanned `match` pattern (list, dotted pair, or vector) into `env`. */
// local
/** @param {readonly (readonly unknown[])[]} stk @param {XacStrset} env @returns {XacStrset} */
function xacWuBindPatStk(stk, env) {
  if ((stk === null)) {
    return env;
  } else {
    const p = head(stk);
    const rest = tail(stk);
    if ((al_eq(al_at(p, 0n), sym("sym")) || al_eq(al_at(p, 0n), sym("bsym")))) {
      const nm = stringDowncase(al_at(p, 1n));
      return xacWuBindPatStk(rest, (
        (al_equal(nm, "_") ||
          al_equal(nm, "nil") ||
          al_equal(nm, "t") ||
          al_equal(nm, ".") ||
          al_truthy(xacStartsWithP(nm, ":")))
          ? env
          : mapPut(env, nm, true)
      ));
    } else if (al_eq(al_at(p, 0n), sym("list"))) {
      const h = xacWuHead(p);
      if ((al_equal(h, "quote") || al_equal(h, "quasiquote"))) {
        return xacWuBindPatStk(rest, env);
      } else {
        return xacWuBindPatStk((pairp(al_at(p, 1n)) ? append(tail(al_at(p, 1n)), rest) : rest), env);
      }
    } else if (al_eq(al_at(p, 0n), sym("dlist"))) {
      return xacWuBindPatStk(append(head(al_at(p, 1n)), cons(tail(al_at(p, 1n)), rest)), env);
    } else if (al_eq(al_at(p, 0n), sym("vec"))) {
      return xacWuBindPatStk(append(al_at(p, 1n), rest), env);
    } else {
      return xacWuBindPatStk(rest, env);
    }
  }
}

/** True when spanned `cond` test node `tst` is an unshadowed unconditional catch-all (`t`, `else`, or `otherwise`). */
// local
/** @param {readonly unknown[]} tst @param {XacStrset} env @returns {boolean} */
function xacWuCondCatchallP(tst, env) {
  if ((!(al_eq(al_at(tst, 0n), sym("sym")) || al_eq(al_at(tst, 0n), sym("bsym"))))) {
    return null;
  } else {
    const nm = stringDowncase(al_at(tst, 1n));
    return (
      (al_equal(nm, "t") || (al_equal(nm, "else") || al_equal(nm, "otherwise"))) &&
      al_bool((!env.has(nm)))
    );
  }
}

/** True when any pattern in worklist `ps` (expanding `(or ...)` iteratively) is an unconditional catch-all. */
// local
/** @param {readonly (readonly unknown[])[]} ps @param {XacStrset} dvars @param {boolean} unqual @returns {boolean} */
function xacWuAnyCatchallP(ps, dvars, unqual) {
  if ((ps === null)) {
    return null;
  } else {
    const pat = head(ps);
    const rest = tail(ps);
    const pk = al_at(pat, 0n);
    if ((al_eq(pk, sym("sym")) || al_eq(pk, sym("bsym")))) {
      const raw = al_at(pat, 1n);
      const low = stringDowncase(raw);
      const c0 = ((al_len(raw) > 0n) ? al_at(raw, 0n) : 0n);
      if ((al_equal(low, "_") || al_equal(low, "else"))) {
        return true;
      } else if ((al_equal(low, "nil") || al_equal(low, "t") || al_equal(low, "."))) {
        return xacWuAnyCatchallP(rest, dvars, unqual);
      } else if ((al_truthy(xacStartsWithP(low, ":")) || (stringFind(raw, "/", 0n) >= 0n))) {
        return xacWuAnyCatchallP(rest, dvars, unqual);
      } else if (dvars.has(low)) {
        return xacWuAnyCatchallP(rest, dvars, unqual);
      } else if (((c0 >= 65n) && (c0 <= 90n))) {
        return xacWuAnyCatchallP(rest, dvars, unqual);
      } else if (al_truthy(unqual)) {
        return xacWuAnyCatchallP(rest, dvars, unqual);
      } else {
        return true;
      }
    } else if ((al_eq(pk, sym("list")) && al_equal(xacWuHead(pat), "or"))) {
      return xacWuAnyCatchallP(append(tail(al_at(pat, 1n)), rest), dvars, unqual);
    } else {
      return xacWuAnyCatchallP(rest, dvars, unqual);
    }
  }
}

/** True when a spanned `match` pattern is an unconditional catch-all (`_`, `else`, safe bare variable, or `or` with one). */
// local
/** @param {readonly unknown[]} pat @param {XacStrset} dvars @param {boolean} unqual @returns {boolean} */
function xacWuMatchCatchallP(pat, dvars, unqual) {
  return xacWuAnyCatchallP([pat], dvars, unqual);
}

/** Push `(vec node env qq)` frames for reversed spanned nodes `rxs` onto `stk`. */
// local
/** @param {readonly (readonly unknown[])[]} rxs @param {XacStrset} env @param {bigint} qq @param {readonly (readonly unknown[])[]} stk @returns {readonly (readonly unknown[])[]} */
function xacWuPushNodesRev(rxs, env, qq, stk) {
  if ((rxs === null)) {
    return stk;
  } else {
    return xacWuPushNodesRev(tail(rxs), env, qq, cons([head(rxs), env, qq], stk));
  }
}

/** Push `(vec node env qq)` frames for spanned nodes `xs` onto `stk` preserving source order. */
// local
/** @param {readonly (readonly unknown[])[]} xs @param {XacStrset} env @param {bigint} qq @param {readonly (readonly unknown[])[]} stk @returns {readonly (readonly unknown[])[]} */
function xacWuPushNodes(xs, env, qq, stk) {
  return xacWuPushNodesRev(reverse(xs), env, qq, stk);
}

/** Check `cond` clauses for arms after an unconditional catch-all, pushing reachable arms onto `stk`. */
// local
/** @param {readonly (readonly unknown[])[]} cls @param {boolean} seen @param {string} src @param {XacStrset} env @param {readonly (readonly unknown[])[]} stk @param {readonly (readonly unknown[])[]} ws @returns {readonly unknown[]} */
function xacWuCheckCond(cls, seen, src, env, stk, ws) {
  if ((cls === null)) {
    return [stk, ws];
  } else {
    const cl = head(cls);
    if (al_truthy(seen)) {
      const w = [
        "unreachable",
        xacWuSnippet(src, cl),
        "unreachable cond arm after unconditional catch-all",
        al_at(cl, 2n),
        al_at(cl, 3n)
      ];
      return xacWuCheckCond(tail(cls), true, src, env, stk, cons(w, ws));
    } else if ((al_eq(al_at(cl, 0n), sym("list")) && pairp(al_at(cl, 1n)))) {
      const elems = al_at(cl, 1n);
      const tst = head(elems);
      const ca = xacWuCondCatchallP(tst, env);
      const stk2 = xacWuPushNodes(elems, env, 0n, stk);
      return xacWuCheckCond(tail(cls), ca, src, env, stk2, ws);
    } else {
      return xacWuCheckCond(tail(cls), null, src, env, stk, ws);
    }
  }
}

/** Check `match` clauses for arms after an unguarded catch-all, pushing reachable guards/bodies onto `stk`. */
// local
/** @param {readonly (readonly unknown[])[]} cls @param {boolean} seen @param {string} src @param {XacStrset} env @param {XacStrset} dvars @param {boolean} unqual @param {readonly (readonly unknown[])[]} stk @param {readonly (readonly unknown[])[]} ws @returns {readonly unknown[]} */
function xacWuCheckMatch(cls, seen, src, env, dvars, unqual, stk, ws) {
  if ((cls === null)) {
    return [stk, ws];
  } else {
    const cl = head(cls);
    if (al_truthy(seen)) {
      const w = [
        "unreachable",
        xacWuSnippet(src, cl),
        "unreachable match arm after unguarded catch-all pattern",
        al_at(cl, 2n),
        al_at(cl, 3n)
      ];
      return xacWuCheckMatch(tail(cls), true, src, env, dvars, unqual, stk, cons(w, ws));
    } else if ((al_eq(al_at(cl, 0n), sym("list")) && pairp(al_at(cl, 1n)))) {
      const elems = al_at(cl, 1n);
      const pat = head(elems);
      const crest = tail(elems);
      const guarded = (pairp(crest) && al_equal(xacWuSymLow(head(crest)), ":when"));
      const env2 = (al_equal(xacWuSymLow(pat), "else") ? env : xacWuBindPatStk([pat], env));
      const bodyNodes = (al_truthy(guarded) ? tail(crest) : crest);
      const stk2 = xacWuPushNodes(bodyNodes, env2, 0n, stk);
      const ca = ((!al_truthy(guarded)) ? xacWuMatchCatchallP(pat, dvars, unqual) : null);
      return xacWuCheckMatch(tail(cls), ca, src, env, dvars, unqual, stk2, ws);
    } else {
      return xacWuCheckMatch(tail(cls), null, src, env, dvars, unqual, stk, ws);
    }
  }
}

/** Check `(if test then [else])` for constant `nil`/`t` conditions with dead branches. */
// local
/** @param {readonly (readonly unknown[])[]} args @param {string} src @param {XacStrset} env @param {readonly (readonly unknown[])[]} stk @param {readonly (readonly unknown[])[]} ws @returns {readonly unknown[]} */
function xacWuCheckIf(args, src, env, stk, ws) {
  if (((args === null) || (tail(args) === null))) {
    return [xacWuPushNodes(args, env, 0n, stk), ws];
  } else {
    const tst = head(args);
    const thn = nth(1n, args);
    const hasEls = pairp(tail(tail(args)));
    const els = (al_truthy(hasEls) ? nth(2n, args) : null);
    const tlow = xacWuSymLow(tst);
    if ((al_eq(al_at(tst, 0n), sym("sym")) && al_equal(tlow, "nil") && (!env.has("nil")))) {
      const w = [
        "unreachable",
        xacWuSnippet(src, thn),
        "dead then-branch in constant (if nil ...)",
        al_at(thn, 2n),
        al_at(thn, 3n)
      ];
      return [(al_truthy(hasEls) ? cons([els, env, 0n], stk) : stk), cons(w, ws)];
    } else if (((al_eq(al_at(tst, 0n), sym("sym")) || al_eq(al_at(tst, 0n), sym("bsym"))) &&
      al_equal(tlow, "t") &&
      (!env.has("t")))) {
      const stk2 = cons([thn, env, 0n], stk);
      if (al_truthy(hasEls)) {
        return [
          stk2,
          cons(
            [
              "unreachable",
              xacWuSnippet(src, els),
              "dead else-branch in constant (if t ...)",
              al_at(els, 2n),
              al_at(els, 3n)
            ],
            ws
          )
        ];
      } else {
        return [stk2, ws];
      }
    } else {
      return [xacWuPushNodes(args, env, 0n, stk), ws];
    }
  }
}

/** Push `let` binding init expressions and body onto `stk` with bound names added to `benv`. */
// local
/** @param {readonly (readonly unknown[])[]} bnds @param {readonly (readonly unknown[])[]} body @param {XacStrset} env @param {XacStrset} benv @param {readonly (readonly unknown[])[]} stk @returns {readonly (readonly unknown[])[]} */
function xacWuPushLet(bnds, body, env, benv, stk) {
  if ((bnds === null)) {
    return xacWuPushNodes(body, benv, 0n, stk);
  } else {
    const b = head(bnds);
    if ((al_eq(al_at(b, 0n), sym("list")) && pairp(al_at(b, 1n)) && pairp(tail(al_at(b, 1n))))) {
      const nm = xacWuBinderName(head(al_at(b, 1n)));
      const benv2 = ((al_equal(nm, "") || al_equal(nm, "_")) ? benv : mapPut(benv, nm, true));
      return xacWuPushLet(tail(bnds), body, env, benv2, cons([nth(1n, al_at(b, 1n)), env, 0n], stk));
    } else {
      return xacWuPushLet(tail(bnds), body, env, benv, stk);
    }
  }
}

/** Push `let*` (or `let-some`/`let-result`) binding init expressions sequentially and body onto `stk`. */
// local
/** @param {readonly (readonly unknown[])[]} bnds @param {readonly (readonly unknown[])[]} body @param {XacStrset} env @param {readonly (readonly unknown[])[]} stk @returns {readonly (readonly unknown[])[]} */
function xacWuPushLetstar(bnds, body, env, stk) {
  if ((bnds === null)) {
    return xacWuPushNodes(body, env, 0n, stk);
  } else {
    const b = head(bnds);
    if ((al_eq(al_at(b, 0n), sym("list")) && pairp(al_at(b, 1n)) && pairp(tail(al_at(b, 1n))))) {
      const nm = xacWuBinderName(head(al_at(b, 1n)));
      const env2 = ((al_equal(nm, "") || al_equal(nm, "_")) ? env : mapPut(env, nm, true));
      return xacWuPushLetstar(tail(bnds), body, env2, cons([nth(1n, al_at(b, 1n)), env, 0n], stk));
    } else {
      return xacWuPushLetstar(tail(bnds), body, env, stk);
    }
  }
}

/** Push executable bodies of `(case scrut ((d1 ...) body...) (else body...))` without walking datum lists. */
// local
/** @param {readonly (readonly unknown[])[]} cls @param {XacStrset} env @param {readonly (readonly unknown[])[]} stk @returns {readonly (readonly unknown[])[]} */
function xacWuPushCase(cls, env, stk) {
  if ((cls === null)) {
    return stk;
  } else {
    const cl = head(cls);
    if ((al_eq(al_at(cl, 0n), sym("list")) && pairp(al_at(cl, 1n)))) {
      return xacWuPushCase(tail(cls), env, xacWuPushNodes(tail(al_at(cl, 1n)), env, 0n, stk));
    } else {
      return xacWuPushCase(tail(cls), env, stk);
    }
  }
}

/** Dispatch one live (`qq == 0`) spanned `'list` node for unreachable-branch analysis. */
// local
/** @param {readonly unknown[]} nd @param {string} src @param {XacStrset} env @param {readonly unknown[]} info @param {readonly (readonly unknown[])[]} rest @param {readonly (readonly unknown[])[]} ws @returns {readonly unknown[]} */
function xacWuStepList(nd, src, env, info, rest, ws) {
  const elems = al_at(nd, 1n);
  const h = (pairp(elems) ? xacWuSymLow(head(elems)) : "");
  const args = (pairp(elems) ? tail(elems) : null);
  const dvars = al_at(info, 0n);
  const unqual = al_at(info, 1n);
  const macs = al_at(info, 2n);
  if ((al_equal(h, "quote") ||
    al_equal(h, "type") ||
    al_equal(h, "struct") ||
    al_equal(h, "defstruct") ||
    al_equal(h, "data") ||
    al_equal(h, "newtype") ||
    al_equal(h, "import") ||
    al_equal(h, "export") ||
    al_equal(h, "trait") ||
    al_equal(h, "extern-c") ||
    al_equal(h, "export-c") ||
    macs.has(h))) {
    return [rest, ws];
  } else if (al_equal(h, "quasiquote")) {
    return [xacWuPushNodes(args, env, 1n, rest), ws];
  } else if ((al_equal(h, "case") && pairp(args))) {
    return [xacWuPushCase(tail(args), env, cons([head(args), env, 0n], rest)), ws];
  } else if (al_equal(h, "cond")) {
    return xacWuCheckCond(args, null, src, env, rest, ws);
  } else if ((al_equal(h, "match") && pairp(args))) {
    return xacWuCheckMatch(tail(args), null, src, env, dvars, unqual, cons([head(args), env, 0n], rest), ws);
  } else if (al_equal(h, "if")) {
    return xacWuCheckIf(args, src, env, rest, ws);
  } else if ((al_equal(h, "module") && pairp(args))) {
    return [xacWuPushNodes(tail(args), env, 0n, rest), ws];
  } else if ((al_equal(h, "impl") && pairp(args))) {
    return [xacWuPushNodes(tail(args), env, 0n, rest), ws];
  } else if (((al_equal(h, "def") ||
      al_equal(h, "def-") ||
      al_equal(h, "defun") ||
      al_equal(h, "defun-local") ||
      al_equal(h, "defmacro")) &&
    pairp(args) &&
    pairp(tail(args)) &&
    al_eq(al_at(nth(1n, args), 0n), sym("list")))) {
    const env2 = xacWuBindParams(al_at(nth(1n, args), 1n), new Map());
    const body = xacWuSkipRetEff(tail(tail(args)));
    return [xacWuPushNodes(body, env2, 0n, rest), ws];
  } else if ((al_equal(h, "lambda") && pairp(args) && al_eq(al_at(head(args), 0n), sym("list")))) {
    const env2 = xacWuBindParams(al_at(head(args), 1n), env);
    const body = xacWuSkipRetEff(tail(args));
    return [xacWuPushNodes(body, env2, 0n, rest), ws];
  } else if ((al_equal(h, "let") && pairp(args))) {
    const named = (
      (al_eq(al_at(head(args), 0n), sym("sym")) || al_eq(al_at(head(args), 0n), sym("bsym"))) &&
      (pairp(tail(args)) && al_eq(al_at(nth(1n, args), 0n), sym("list")))
    );
    const bndsNd = (al_truthy(named) ? nth(1n, args) : head(args));
    const body = (al_truthy(named) ? tail(tail(args)) : tail(args));
    const benv0 = (al_truthy(named) ? mapPut(env, xacWuSymLow(head(args)), true) : env);
    if (al_eq(al_at(bndsNd, 0n), sym("list"))) {
      return [xacWuPushLet(al_at(bndsNd, 1n), body, env, benv0, rest), ws];
    } else {
      return [xacWuPushNodes(args, env, 0n, rest), ws];
    }
  } else if (((al_equal(h, "let*") || al_equal(h, "and-let*")) &&
    pairp(args) &&
    al_eq(al_at(head(args), 0n), sym("list")))) {
    return [xacWuPushLetstar(al_at(head(args), 1n), tail(args), env, rest), ws];
  } else if (((al_equal(h, "let-some") || al_equal(h, "let-result")) &&
    pairp(args) &&
    al_eq(al_at(head(args), 0n), sym("list")))) {
    const a0 = al_at(head(args), 1n);
    const hasCtors = (
      pairp(a0) &&
      (
        al_bool((!(al_eq(al_at(head(a0), 0n), sym("list"))))) &&
        (pairp(tail(args)) && al_eq(al_at(nth(1n, args), 0n), sym("list")))
      )
    );
    const bnds = (al_truthy(hasCtors) ? al_at(nth(1n, args), 1n) : a0);
    const body = (al_truthy(hasCtors) ? tail(tail(args)) : tail(args));
    return [xacWuPushLetstar(bnds, body, env, rest), ws];
  } else if (((al_equal(h, "if-some") || al_equal(h, "if-let") || al_equal(h, "when-let")) &&
    pairp(args) &&
    pairp(tail(args)) &&
    al_eq(al_at(head(args), 0n), sym("list")) &&
    pairp(al_at(head(args), 1n)) &&
    pairp(tail(al_at(head(args), 1n))))) {
    const spec = al_at(head(args), 1n);
    const nm = xacWuBinderName(head(spec));
    const env2 = ((al_equal(nm, "") || al_equal(nm, "_")) ? env : mapPut(env, nm, true));
    const s1 = (pairp(tail(tail(args))) ? cons([nth(2n, args), env, 0n], rest) : rest);
    return [cons([nth(1n, spec), env, 0n], cons([nth(1n, args), env2, 0n], s1)), ws];
  } else if (((al_equal(h, "dolist") || al_equal(h, "dotimes")) &&
    pairp(args) &&
    al_eq(al_at(head(args), 0n), sym("list")) &&
    pairp(al_at(head(args), 1n)) &&
    pairp(tail(al_at(head(args), 1n))))) {
    const spec = al_at(head(args), 1n);
    const nm = xacWuBinderName(head(spec));
    const env2 = ((al_equal(nm, "") || al_equal(nm, "_")) ? env : mapPut(env, nm, true));
    return [cons([nth(1n, spec), env, 0n], xacWuPushNodes(tail(args), env2, 0n, rest)), ws];
  } else if (((al_equal(h, "bind") || al_equal(h, "mv-let")) &&
    pairp(args) &&
    pairp(tail(args)) &&
    al_eq(al_at(head(args), 0n), sym("list")))) {
    const env2 = xacWuBindParams(al_at(head(args), 1n), env);
    return [cons([nth(1n, args), env, 0n], xacWuPushNodes(tail(tail(args)), env2, 0n, rest)), ws];
  } else {
    return [xacWuPushNodes(elems, env, 0n, rest), ws];
  }
}

/** Explicit-stack walker collecting located unreachable warnings across spanned AST nodes. */
// local
/** @param {readonly (readonly unknown[])[]} stk @param {string} src @param {readonly unknown[]} info @param {readonly (readonly unknown[])[]} ws @returns {readonly (readonly unknown[])[]} */
function xacWuWalk(stk, src, info, ws) {
  if ((stk === null)) {
    return reverse(ws);
  } else {
    const fr = head(stk);
    const nd = al_at(fr, 0n);
    const env = al_at(fr, 1n);
    const qq = al_at(fr, 2n);
    const rest = tail(stk);
    const k = al_at(nd, 0n);
    if ((al_eq(k, sym("sym")) ||
      al_eq(k, sym("bsym")) ||
      al_eq(k, sym("str")) ||
      al_eq(k, sym("num")) ||
      al_eq(k, sym("quote")))) {
      return xacWuWalk(rest, src, info, ws);
    } else if (al_eq(k, sym("vec"))) {
      if ((qq > 0n)) {
        return xacWuWalk(xacWuPushNodes(al_at(nd, 1n), env, qq, rest), src, info, ws);
      } else {
        return xacWuWalk(rest, src, info, ws);
      }
    } else if (al_eq(k, sym("dlist"))) {
      if ((qq > 0n)) {
        return xacWuWalk(xacWuPushNodes(head(al_at(nd, 1n)), env, qq, cons([tail(al_at(nd, 1n)), env, qq], rest)), src, info, ws);
      } else {
        return xacWuWalk(rest, src, info, ws);
      }
    } else if (al_eq(k, sym("qq"))) {
      return xacWuWalk(cons([al_at(nd, 1n), env, al_wrap((qq + 1n))], rest), src, info, ws);
    } else if ((al_eq(k, sym("unq")) || al_eq(k, sym("unqs")))) {
      if ((qq > 0n)) {
        return xacWuWalk(cons([al_at(nd, 1n), env, al_wrap((qq - 1n))], rest), src, info, ws);
      } else {
        return xacWuWalk(rest, src, info, ws);
      }
    } else if ((qq > 0n)) {
      const h = xacWuHead(nd);
      if (al_equal(h, "quasiquote")) {
        return xacWuWalk(xacWuPushNodes(tail(al_at(nd, 1n)), env, al_wrap((qq + 1n)), rest), src, info, ws);
      } else if ((al_equal(h, "unquote") || al_equal(h, "unquote-splicing"))) {
        return xacWuWalk(xacWuPushNodes(tail(al_at(nd, 1n)), env, al_wrap((qq - 1n)), rest), src, info, ws);
      } else {
        return xacWuWalk(xacWuPushNodes(al_at(nd, 1n), env, qq, rest), src, info, ws);
      }
    } else {
      const r = xacWuStepList(nd, src, env, info, rest, ws);
      return xacWuWalk(al_at(r, 0n), src, info, al_at(r, 1n));
    }
  }
}

/** Run `--warn=unreachable` analysis directly on user source `src` with fail-closed `xa-std-parse-lisp` parity checking. */
/** @param {string} src @caps !try @returns {readonly (readonly unknown[])[]} */
function xacWarnAnalyzeUnreachable(src) {
  const pr = xaTry(
    (() => {
      return xaStdParseLisp(src);
    })
  );
  if ((!(al_eq(al_at(pr, 0n), sym("ok"))))) {
    return null;
  } else {
    const rtops = al_at(pr, 1n);
    const stops = xacWuParseLoop(src, 0n, al_len(src), 1n, 0n, null, null);
    const verified = (
      ((stops === null) || (!(al_len(stops) === al_len(rtops))))
        ? null
        : xacWuFilterParity(stops, rtops, null)
    );
    if ((verified === null)) {
      return null;
    } else {
      const info = xacWuCollectTopInfo(stops, new Map(), null, new Map());
      return xacWuWalk(xacWuPushNodes(verified, new Map(), 0n, null), src, info, null);
    }
  }
}

/** Extract declared lowercased field type names (`""` when untyped or non-atomic) from variant field specs `fs`. */
// local
/** @param {readonly (readonly unknown[])[]} fs @param {readonly string[]} acc @returns {readonly string[]} */
function xacWneFieldTypes(fs, acc) {
  if ((fs === null)) {
    return reverse(acc);
  } else {
    const f = head(fs);
    const ft = (
      (al_eq(al_at(f, 0n), sym("list")) && pairp(al_at(f, 1n)) && pairp(tail(al_at(f, 1n))))
        ? xacWuSymLow(nth(1n, al_at(f, 1n)))
        : ""
    );
    return xacWneFieldTypes(tail(fs), cons(ft, acc));
  }
}

/**
 * Extract constructor descriptors `(vec low-name orig-name arity ftypes)` from `(data TypeName (Ctor ...) ...)`,
 * skipping `:keyword` option pairs (e.g. `:derive (...)`).
 */
// local
/** @param {readonly (readonly unknown[])[]} vs @param {readonly (readonly unknown[])[]} acc @returns {readonly (readonly unknown[])[]} */
function xacWneDataCtors(vs, acc) {
  if ((vs === null)) {
    return reverse(acc);
  } else {
    const v = head(vs);
    const k = al_at(v, 0n);
    if (((al_eq(k, sym("sym")) || al_eq(k, sym("bsym"))) &&
      (al_len(al_at(v, 1n)) > 0n) &&
      (al_at(al_at(v, 1n), 0n) === 58n))) {
      return xacWneDataCtors((pairp(tail(vs)) ? tail(tail(vs)) : null), acc);
    } else if ((al_eq(k, sym("list")) &&
      pairp(al_at(v, 1n)) &&
      (al_eq(al_at(head(al_at(v, 1n)), 0n), sym("sym")) ||
        al_eq(al_at(head(al_at(v, 1n)), 0n), sym("bsym"))) &&
      (al_len(al_at(head(al_at(v, 1n)), 1n)) > 0n) &&
      (al_at(al_at(head(al_at(v, 1n)), 1n), 0n) === 58n))) {
      return xacWneDataCtors(tail(vs), acc);
    } else if ((al_eq(k, sym("sym")) || al_eq(k, sym("bsym")))) {
      const orig = al_at(v, 1n);
      return xacWneDataCtors(tail(vs), ((al_len(orig) > 0n) ? cons([stringDowncase(orig), orig, 0n, null], acc) : acc));
    } else if ((al_eq(k, sym("list")) &&
      pairp(al_at(v, 1n)) &&
      (al_eq(al_at(head(al_at(v, 1n)), 0n), sym("sym")) ||
        al_eq(al_at(head(al_at(v, 1n)), 0n), sym("bsym"))))) {
      const elems = al_at(v, 1n);
      const orig = al_at(head(elems), 1n);
      const ar = al_len(tail(elems));
      const fts = xacWneFieldTypes(tail(elems), null);
      return xacWneDataCtors(tail(vs), ((al_len(orig) > 0n) ? cons([stringDowncase(orig), orig, ar, fts], acc) : acc));
    } else {
      return xacWneDataCtors(tail(vs), acc);
    }
  }
}

/** Register lowercased constructor names from `ctors` for `tlow` into `ctor-adt` (marking collisions as `""`). */
// local
/** @param {readonly (readonly unknown[])[]} ctors @param {string} tlow @param {ReadonlyMap<unknown, unknown>} m @returns {ReadonlyMap<unknown, unknown>} */
function xacWneRegCtors(ctors, tlow, m) {
  if ((ctors === null)) {
    return m;
  } else {
    const c = al_at(head(ctors), 0n);
    const prev = (m.get(c) ?? null);
    const val = ((prev === null) ? tlow : (al_equal(prev, tlow) ? tlow : ""));
    return xacWneRegCtors(tail(ctors), tlow, mapPut(m, c, val));
  }
}

/** Explicit-stack collector over top-level and `(module ...)` forms building `(cons adt-m c2a)` in O(1) call stack. */
// local
/** @param {readonly (readonly unknown[])[]} forms @param {readonly (readonly (readonly unknown[])[])[]} stk @param {ReadonlyMap<unknown, unknown>} adtM @param {ReadonlyMap<unknown, unknown>} c2a @returns {[ReadonlyMap<unknown, unknown>, ReadonlyMap<unknown, unknown>]} */
function xacWneCollectAdtsStk(forms, stk, adtM, c2a) {
  if ((forms === null)) {
    if ((stk === null)) {
      return cons(adtM, c2a);
    } else {
      return xacWneCollectAdtsStk(head(stk), tail(stk), adtM, c2a);
    }
  } else {
    const nd = head(forms);
    const rem = tail(forms);
    const h = xacWuHead(nd);
    if ((al_equal(h, "module") && al_eq(al_at(nd, 0n), sym("list")) && pairp(tail(al_at(nd, 1n))))) {
      return xacWneCollectAdtsStk(tail(tail(al_at(nd, 1n))), ((rem === null) ? stk : cons(rem, stk)), adtM, c2a);
    } else if ((al_equal(h, "data") &&
      al_eq(al_at(nd, 0n), sym("list")) &&
      pairp(tail(al_at(nd, 1n))) &&
      pairp(tail(tail(al_at(nd, 1n)))))) {
      const tnNd = nth(1n, al_at(nd, 1n));
      const orig = ((al_eq(al_at(tnNd, 0n), sym("sym")) || al_eq(al_at(tnNd, 0n), sym("bsym"))) ? al_at(tnNd, 1n) : ((al_eq(al_at(tnNd, 0n), sym("list")) &&
        pairp(al_at(tnNd, 1n)) &&
        (al_eq(al_at(head(al_at(tnNd, 1n)), 0n), sym("sym")) ||
          al_eq(al_at(head(al_at(tnNd, 1n)), 0n), sym("bsym")))) ? al_at(head(al_at(tnNd, 1n)), 1n) : ""));
      const tlow = stringDowncase(orig);
      const ctors = xacWneDataCtors(tail(tail(al_at(nd, 1n))), null);
      if (((al_len(tlow) > 0n) && pairp(ctors))) {
        const dup = al_bool(adtM.has(tlow));
        return xacWneCollectAdtsStk(rem, stk, mapPut(adtM, tlow, (al_truthy(dup) ? null : [orig, ctors])), xacWneRegCtors(ctors, (al_truthy(dup) ? "" : tlow), c2a));
      } else {
        return xacWneCollectAdtsStk(rem, stk, adtM, c2a);
      }
    } else {
      return xacWneCollectAdtsStk(rem, stk, adtM, c2a);
    }
  }
}

/**
 * Collect `(cons adt-m c2a)` from top-level `(data ...)` forms (descending into `(module ...)` bodies);
 * `adt-m` maps lowercased type name -> `(vec orig-tname ctors)` (or `nil` on cross-module duplicate).
 */
// local
/** @param {readonly (readonly unknown[])[]} forms @param {ReadonlyMap<unknown, unknown>} adtM @param {ReadonlyMap<unknown, unknown>} c2a @returns {[ReadonlyMap<unknown, unknown>, ReadonlyMap<unknown, unknown>]} */
function xacWneCollectAdts(forms, adtM, c2a) {
  return xacWneCollectAdtsStk(forms, null, adtM, c2a);
}

/** True when match arm `elems` carries a `:when` guard keyword (case-insensitive) at position 1. */
// local
/** @param {readonly (readonly unknown[])[]} elems @returns {boolean} */
function xacWneGuardedP(elems) {
  return (pairp(tail(elems)) && al_equal(xacWuSymLow(nth(1n, elems)), ":when"));
}

/** True when spanned pattern `pat` is an irrefutable wildcard or variable binder (not a literal, keyword, bool, or ADT ctor). */
// local
/** @param {readonly unknown[]} pat @param {ReadonlyMap<unknown, unknown>} c2a @returns {boolean} */
function xacWneIrrefutP(pat, c2a) {
  const pk = al_at(pat, 0n);
  if ((!(al_eq(pk, sym("sym")) || al_eq(pk, sym("bsym"))))) {
    return null;
  } else {
    const nm = stringDowncase(al_at(pat, 1n));
    if ((al_equal(nm, "_") || al_equal(nm, "else") || al_equal(nm, "otherwise"))) {
      return true;
    } else if ((!((c2a.get(nm) ?? null) === null))) {
      return null;
    } else if ((al_equal(nm, "nil") ||
      al_equal(nm, "t") ||
      al_equal(nm, "true") ||
      al_equal(nm, "false") ||
      ((al_len(nm) > 0n) && (al_at(nm, 0n) === 58n)))) {
      return null;
    } else {
      return true;
    }
  }
}

/** True when every subpattern in `ps` is irrefutable. */
// local
/** @param {readonly (readonly unknown[])[]} ps @param {ReadonlyMap<unknown, unknown>} c2a @returns {boolean} */
function xacWneAllIrrefutP(ps, c2a) {
  if ((ps === null)) {
    return true;
  } else if (al_truthy(xacWneIrrefutP(head(ps), c2a))) {
    return xacWneAllIrrefutP(tail(ps), c2a);
  } else {
    return null;
  }
}

/** Prepend a field-pattern row `row` onto constructor `cn`'s row list in `rows-m`. */
// local
/** @param {ReadonlyMap<unknown, unknown>} rowsM @param {string} cn @param {readonly (readonly unknown[])[]} row @returns {ReadonlyMap<unknown, unknown>} */
function xacWneAddRow(rowsM, cn, row) {
  return mapPut(rowsM, cn, cons(row, al_map_get_or(rowsM, cn, null)));
}

/**
 * Fold pattern worklist `pats` (expanding `(or ...)` case-insensitively) into `(vec wild refs seen rows-m)`.
 * When `guarded` is true, only `refs` is updated so guarded arms identify the ADT without claiming coverage.
 */
// local
/** @param {readonly (readonly unknown[])[]} pats @param {ReadonlyMap<unknown, unknown>} c2a @param {boolean} guarded @param {boolean} wild @param {ReadonlyMap<unknown, unknown>} refs @param {ReadonlyMap<unknown, unknown>} seen @param {ReadonlyMap<unknown, unknown>} rowsM @returns {readonly unknown[]} */
function xacWneScanPats(pats, c2a, guarded, wild, refs, seen, rowsM) {
  if (((pats === null) || ((!al_truthy(guarded)) && al_truthy(wild)))) {
    return [wild, refs, seen, rowsM];
  } else {
    const pat = head(pats);
    const pk = al_at(pat, 0n);
    if ((al_eq(pk, sym("sym")) || al_eq(pk, sym("bsym")))) {
      const nm = stringDowncase(al_at(pat, 1n));
      if ((al_equal(nm, "_") || al_equal(nm, "else") || al_equal(nm, "otherwise"))) {
        return xacWneScanPats(tail(pats), c2a, guarded, (al_truthy(guarded) ? wild : true), refs, seen, rowsM);
      } else if ((!((c2a.get(nm) ?? null) === null))) {
        return xacWneScanPats(tail(pats), c2a, guarded, wild, mapPut(refs, nm, true), (al_truthy(guarded) ? seen : mapPut(seen, nm, true)), rowsM);
      } else if ((al_equal(nm, "nil") ||
        al_equal(nm, "t") ||
        al_equal(nm, "true") ||
        al_equal(nm, "false") ||
        ((al_len(nm) > 0n) && (al_at(nm, 0n) === 58n)))) {
        return xacWneScanPats(tail(pats), c2a, guarded, wild, refs, seen, rowsM);
      } else {
        return xacWneScanPats(tail(pats), c2a, guarded, (al_truthy(guarded) ? wild : true), refs, seen, rowsM);
      }
    } else if ((al_eq(pk, sym("list")) &&
      pairp(al_at(pat, 1n)) &&
      (al_eq(al_at(head(al_at(pat, 1n)), 0n), sym("sym")) ||
        al_eq(al_at(head(al_at(pat, 1n)), 0n), sym("bsym"))))) {
      const elems = al_at(pat, 1n);
      const cn = stringDowncase(al_at(head(elems), 1n));
      const fargs = tail(elems);
      if (al_equal(cn, "or")) {
        return xacWneScanPats(append(fargs, tail(pats)), c2a, guarded, wild, refs, seen, rowsM);
      } else if ((!((c2a.get(cn) ?? null) === null))) {
        const refs1 = mapPut(refs, cn, true);
        const irref = ((!al_truthy(guarded)) ? xacWneAllIrrefutP(fargs, c2a) : null);
        const seen1 = (al_truthy(irref) ? mapPut(seen, cn, true) : seen);
        const rows1 = ((al_truthy(guarded) || al_truthy(irref)) ? rowsM : xacWneAddRow(rowsM, cn, fargs));
        return xacWneScanPats(tail(pats), c2a, guarded, wild, refs1, seen1, rows1);
      } else {
        return xacWneScanPats(tail(pats), c2a, guarded, wild, refs, seen, rowsM);
      }
    } else {
      return xacWneScanPats(tail(pats), c2a, guarded, wild, refs, seen, rowsM);
    }
  }
}

/** True when spanned top-level arm pattern `pat` is bare `t` (an ADT match catch-all wildcard in Alien). */
// local
/** @param {readonly unknown[]} pat @returns {boolean} */
function xacWneTopTP(pat) {
  return (
    (al_eq(al_at(pat, 0n), sym("sym")) || al_eq(al_at(pat, 0n), sym("bsym"))) &&
    al_equal(stringDowncase(al_at(pat, 1n)), "t")
  );
}

/** Scan match arms `(pat [:when g] body...)` returning `(vec has-catchall refs seen rows-m)`. */
// local
/** @param {readonly (readonly unknown[])[]} arms @param {ReadonlyMap<unknown, unknown>} c2a @param {boolean} wild @param {ReadonlyMap<unknown, unknown>} refs @param {ReadonlyMap<unknown, unknown>} seen @param {ReadonlyMap<unknown, unknown>} rowsM @returns {readonly unknown[]} */
function xacWneScanArms(arms, c2a, wild, refs, seen, rowsM) {
  if (((arms === null) || al_truthy(wild))) {
    return [wild, refs, seen, rowsM];
  } else {
    const arm = head(arms);
    if (((!(al_eq(al_at(arm, 0n), sym("list")))) || (al_at(arm, 1n) === null))) {
      return xacWneScanArms(tail(arms), c2a, wild, refs, seen, rowsM);
    } else {
      const elems = al_at(arm, 1n);
      const guarded = xacWneGuardedP(elems);
      const pat0 = head(elems);
      if (((!al_truthy(guarded)) && al_truthy(xacWneTopTP(pat0)))) {
        return [true, refs, seen, rowsM];
      } else {
        const st = xacWneScanPats([pat0], c2a, guarded, wild, refs, seen, rowsM);
        return xacWneScanArms(tail(arms), c2a, al_at(st, 0n), al_at(st, 1n), al_at(st, 2n), al_at(st, 3n));
      }
    }
  }
}

/** Return element at 0-based index `idx` of pattern row `row`, or nil. */
// local
/** @param {readonly (readonly unknown[])[]} row @param {bigint} idx @returns {unknown} */
function xacWneRowAt(row, idx) {
  if ((row === null)) {
    return null;
  } else if ((idx === 0n)) {
    return head(row);
  } else {
    return xacWneRowAt(tail(row), al_wrap((idx - 1n)));
  }
}

/** Find the first column index in `row` holding a refutable pattern, or -1 if all irrefutable. */
// local
/** @param {readonly (readonly unknown[])[]} row @param {ReadonlyMap<unknown, unknown>} c2a @param {bigint} idx @returns {bigint} */
function xacWneRowRefutCol(row, c2a, idx) {
  if ((row === null)) {
    return -1n;
  } else if ((!(al_truthy(xacWneIrrefutP(head(row), c2a))))) {
    return idx;
  } else {
    return xacWneRowRefutCol(tail(row), c2a, al_wrap((idx + 1n)));
  }
}

/** True when any row in `rows` has all irrefutable patterns. */
// local
/** @param {readonly (readonly (readonly unknown[])[])[]} rows @param {ReadonlyMap<unknown, unknown>} c2a @returns {boolean} */
function xacWneAnyWildRowP(rows, c2a) {
  if ((rows === null)) {
    return null;
  } else if (al_truthy(xacWneAllIrrefutP(head(rows), c2a))) {
    return true;
  } else {
    return xacWneAnyWildRowP(tail(rows), c2a);
  }
}

/** Find the smallest column index across `rows` holding a refutable pattern, or -1. */
// local
/** @param {readonly (readonly (readonly unknown[])[])[]} rows @param {ReadonlyMap<unknown, unknown>} c2a @param {bigint} best @returns {bigint} */
function xacWneFirstRefutCol(rows, c2a, best) {
  if ((rows === null)) {
    return best;
  } else {
    const c = xacWneRowRefutCol(head(rows), c2a, 0n);
    return xacWneFirstRefutCol(tail(rows), c2a, (((c >= 0n) && ((best < 0n) || (c < best))) ? c : best));
  }
}

/** Inspect pattern `p` (expanding `(or ...)`) to update `(vec adt-name has-bool has-other)` for column classification. */
// local
/** @param {readonly (readonly unknown[])[]} ps @param {ReadonlyMap<unknown, unknown>} c2a @param {string} adt @param {boolean} hbool @param {boolean} hoth @returns {readonly unknown[]} */
function xacWnePatColInfo(ps, c2a, adt, hbool, hoth) {
  if (((ps === null) || al_truthy(hoth))) {
    return [adt, hbool, hoth];
  } else {
    const p = head(ps);
    const pk = al_at(p, 0n);
    if (al_truthy(xacWneIrrefutP(p, c2a))) {
      return xacWnePatColInfo(tail(ps), c2a, adt, hbool, hoth);
    } else if ((al_eq(pk, sym("sym")) || al_eq(pk, sym("bsym")))) {
      const nm = stringDowncase(al_at(p, 1n));
      if ((al_equal(nm, "t") || al_equal(nm, "true") || al_equal(nm, "nil") || al_equal(nm, "false"))) {
        return xacWnePatColInfo(tail(ps), c2a, adt, true, hoth);
      } else if ((!((c2a.get(nm) ?? null) === null))) {
        const tn = al_map_get_or(c2a, nm, "");
        if ((al_equal(tn, "") || ((!(al_equal(adt, ""))) && (!(al_equal(adt, tn)))))) {
          return ["", hbool, true];
        } else {
          return xacWnePatColInfo(tail(ps), c2a, tn, hbool, hoth);
        }
      } else {
        return ["", hbool, true];
      }
    } else if ((al_eq(pk, sym("list")) &&
      pairp(al_at(p, 1n)) &&
      (al_eq(al_at(head(al_at(p, 1n)), 0n), sym("sym")) ||
        al_eq(al_at(head(al_at(p, 1n)), 0n), sym("bsym"))))) {
      const cn = stringDowncase(al_at(head(al_at(p, 1n)), 1n));
      if (al_equal(cn, "or")) {
        return xacWnePatColInfo(append(tail(al_at(p, 1n)), tail(ps)), c2a, adt, hbool, hoth);
      } else if ((!((c2a.get(cn) ?? null) === null))) {
        const tn = al_map_get_or(c2a, cn, "");
        if ((al_equal(tn, "") || ((!(al_equal(adt, ""))) && (!(al_equal(adt, tn)))))) {
          return ["", hbool, true];
        } else {
          return xacWnePatColInfo(tail(ps), c2a, tn, hbool, hoth);
        }
      } else {
        return ["", hbool, true];
      }
    } else {
      return ["", hbool, true];
    }
  }
}

/** Classify column `col` across all `rows` as `(vec adt-name has-bool has-other)`. */
// local
/** @param {readonly (readonly (readonly unknown[])[])[]} rows @param {bigint} col @param {ReadonlyMap<unknown, unknown>} c2a @param {string} adt @param {boolean} hbool @param {boolean} hoth @returns {readonly unknown[]} */
function xacWneColInfo(rows, col, c2a, adt, hbool, hoth) {
  if (((rows === null) || al_truthy(hoth))) {
    return [adt, hbool, hoth];
  } else {
    const p = xacWneRowAt(head(rows), col);
    if ((p === null)) {
      return xacWneColInfo(tail(rows), col, c2a, adt, hbool, hoth);
    } else {
      const st = xacWnePatColInfo([p], c2a, adt, hbool, hoth);
      return xacWneColInfo(tail(rows), col, c2a, al_at(st, 0n), al_at(st, 1n), al_at(st, 2n));
    }
  }
}

/** Build `n` synthetic wildcard pattern nodes. */
// local
/** @param {bigint} n @param {readonly (readonly unknown[])[]} acc @returns {readonly (readonly unknown[])[]} */
function xacWneWildN(n, acc) {
  if ((n <= 0n)) {
    return acc;
  } else {
    return xacWneWildN(al_wrap((n - 1n)), cons([sym("sym"), "_", 0n, 0n, 0n, 0n], acc));
  }
}

/** Replace column `col` in `row` with replacement pattern list `rep`. */
// local
/** @param {readonly (readonly unknown[])[]} row @param {bigint} col @param {readonly (readonly unknown[])[]} rep @param {readonly (readonly unknown[])[]} acc @returns {readonly (readonly unknown[])[]} */
function xacWneSpliceCol(row, col, rep, acc) {
  if ((row === null)) {
    return reverse(acc);
  } else if ((col === 0n)) {
    return append(reverse(acc), append(rep, tail(row)));
  } else {
    return xacWneSpliceCol(tail(row), al_wrap((col - 1n)), rep, cons(head(row), acc));
  }
}

/**
 * Collect subpattern lists matching constructor `(clow, arity)` from pattern worklist `ps` (expanding `(or ...)`),
 * deduplicating 0-arity matches and returning `'overflow` if expansion exceeds `cap` to prevent exponential DoS.
 */
// local
/** @param {readonly (readonly unknown[])[]} ps @param {string} clow @param {bigint} arity @param {ReadonlyMap<unknown, unknown>} c2a @param {bigint} cap @param {bigint} cnt @param {readonly (readonly (readonly unknown[])[])[]} acc @returns {unknown} */
function xacWneMatchCtorPats(ps, clow, arity, c2a, cap, cnt, acc) {
  if ((cnt > cap)) {
    return sym("overflow");
  } else if ((ps === null)) {
    return reverse(acc);
  } else {
    const p = head(ps);
    const pk = al_at(p, 0n);
    if (al_truthy(xacWneIrrefutP(p, c2a))) {
      if (((arity === 0n) && pairp(acc))) {
        return xacWneMatchCtorPats(tail(ps), clow, arity, c2a, cap, cnt, acc);
      } else {
        return xacWneMatchCtorPats(tail(ps), clow, arity, c2a, cap, al_wrap((cnt + 1n)), cons(xacWneWildN(arity, null), acc));
      }
    } else if ((al_eq(pk, sym("sym")) || al_eq(pk, sym("bsym")))) {
      const nm = stringDowncase(al_at(p, 1n));
      if ((al_equal(nm, clow) && (arity === 0n))) {
        if (pairp(acc)) {
          return xacWneMatchCtorPats(tail(ps), clow, arity, c2a, cap, cnt, acc);
        } else {
          return xacWneMatchCtorPats(tail(ps), clow, arity, c2a, cap, al_wrap((cnt + 1n)), cons(null, acc));
        }
      } else {
        return xacWneMatchCtorPats(tail(ps), clow, arity, c2a, cap, cnt, acc);
      }
    } else if ((al_eq(pk, sym("list")) &&
      pairp(al_at(p, 1n)) &&
      (al_eq(al_at(head(al_at(p, 1n)), 0n), sym("sym")) ||
        al_eq(al_at(head(al_at(p, 1n)), 0n), sym("bsym"))))) {
      const elems = al_at(p, 1n);
      const cn = stringDowncase(al_at(head(elems), 1n));
      const fargs = tail(elems);
      if (al_equal(cn, "or")) {
        return xacWneMatchCtorPats(append(fargs, tail(ps)), clow, arity, c2a, cap, cnt, acc);
      } else if ((al_equal(cn, clow) && (al_len(fargs) === arity))) {
        if (((arity === 0n) && pairp(acc))) {
          return xacWneMatchCtorPats(tail(ps), clow, arity, c2a, cap, cnt, acc);
        } else {
          return xacWneMatchCtorPats(tail(ps), clow, arity, c2a, cap, al_wrap((cnt + 1n)), cons(fargs, acc));
        }
      } else {
        return xacWneMatchCtorPats(tail(ps), clow, arity, c2a, cap, cnt, acc);
      }
    } else {
      return xacWneMatchCtorPats(tail(ps), clow, arity, c2a, cap, cnt, acc);
    }
  }
}

/** Append spliced rows for each replacement subpattern list in `reps`, tracking row count against `cap`. */
// local
/** @param {readonly (readonly unknown[])[]} row @param {bigint} col @param {readonly (readonly (readonly unknown[])[])[]} reps @param {bigint} cap @param {bigint} cnt @param {readonly (readonly (readonly unknown[])[])[]} acc @returns {unknown} */
function xacWnePushSpliced(row, col, reps, cap, cnt, acc) {
  if ((cnt > cap)) {
    return sym("overflow");
  } else if ((reps === null)) {
    return cons(cnt, acc);
  } else {
    return xacWnePushSpliced(row, col, tail(reps), cap, al_wrap((cnt + 1n)), cons(xacWneSpliceCol(row, col, head(reps), null), acc));
  }
}

/** Specialize pattern matrix `rows` on column `col` for ADT constructor `(clow, arity)`, returning `'overflow` past `cap` rows. */
// local
/** @param {readonly (readonly (readonly unknown[])[])[]} rows @param {bigint} col @param {string} clow @param {bigint} arity @param {ReadonlyMap<unknown, unknown>} c2a @param {bigint} cap @param {bigint} cnt @param {readonly (readonly (readonly unknown[])[])[]} acc @returns {unknown} */
function xacWneSpecCtor(rows, col, clow, arity, c2a, cap, cnt, acc) {
  if ((cnt > cap)) {
    return sym("overflow");
  } else if ((rows === null)) {
    return reverse(acc);
  } else {
    const row = head(rows);
    const p = xacWneRowAt(row, col);
    const reps = ((p === null) ? null : xacWneMatchCtorPats([p], clow, arity, c2a, cap, 0n, null));
    if (al_eq(reps, sym("overflow"))) {
      return sym("overflow");
    } else {
      const pr = xacWnePushSpliced(row, col, reps, cap, cnt, acc);
      if (al_eq(pr, sym("overflow"))) {
        return sym("overflow");
      } else {
        return xacWneSpecCtor(tail(rows), col, clow, arity, c2a, cap, head(pr), tail(pr));
      }
    }
  }
}

/** True when pattern worklist `ps` (expanding `(or ...)`) matches boolean value `want-t`. */
// local
/** @param {readonly (readonly unknown[])[]} ps @param {boolean} wantT @param {ReadonlyMap<unknown, unknown>} c2a @returns {boolean} */
function xacWneMatchBoolP(ps, wantT, c2a) {
  if ((ps === null)) {
    return null;
  } else {
    const p = head(ps);
    const pk = al_at(p, 0n);
    if (al_truthy(xacWneIrrefutP(p, c2a))) {
      return true;
    } else if ((al_eq(pk, sym("sym")) || al_eq(pk, sym("bsym")))) {
      const nm = stringDowncase(al_at(p, 1n));
      if (al_truthy((
        al_truthy(wantT)
          ? (al_equal(nm, "t") || al_equal(nm, "true"))
          : (al_equal(nm, "nil") || al_equal(nm, "false"))
      ))) {
        return true;
      } else {
        return xacWneMatchBoolP(tail(ps), wantT, c2a);
      }
    } else if ((al_eq(pk, sym("list")) &&
      pairp(al_at(p, 1n)) &&
      al_equal(xacWuSymLow(head(al_at(p, 1n))), "or"))) {
      return xacWneMatchBoolP(append(tail(al_at(p, 1n)), tail(ps)), wantT, c2a);
    } else {
      return xacWneMatchBoolP(tail(ps), wantT, c2a);
    }
  }
}

/** Specialize pattern matrix `rows` on column `col` for boolean `want-t`, returning `'overflow` past `cap` rows. */
// local
/** @param {readonly (readonly (readonly unknown[])[])[]} rows @param {bigint} col @param {boolean} wantT @param {ReadonlyMap<unknown, unknown>} c2a @param {bigint} cap @param {bigint} cnt @param {readonly (readonly (readonly unknown[])[])[]} acc @returns {unknown} */
function xacWneSpecBool(rows, col, wantT, c2a, cap, cnt, acc) {
  if ((cnt > cap)) {
    return sym("overflow");
  } else if ((rows === null)) {
    return reverse(acc);
  } else {
    const row = head(rows);
    const p = xacWneRowAt(row, col);
    if (((!(p === null)) && al_truthy(xacWneMatchBoolP([p], wantT, c2a)))) {
      return xacWneSpecBool(tail(rows), col, wantT, c2a, cap, al_wrap((cnt + 1n)), cons(xacWneSpliceCol(row, col, null, null), acc));
    } else {
      return xacWneSpecBool(tail(rows), col, wantT, c2a, cap, cnt, acc);
    }
  }
}

/** Return string element at 0-based index `idx` of `xs`, or "". */
// local
/** @param {readonly string[]} xs @param {bigint} idx @returns {string} */
function xacWneStrAt(xs, idx) {
  if ((xs === null)) {
    return "";
  } else if ((idx === 0n)) {
    return head(xs);
  } else {
    return xacWneStrAt(tail(xs), al_wrap((idx - 1n)));
  }
}

/** Replace column `col` in field-type list `fts` with replacement type list `rep`. */
// local
/** @param {readonly string[]} fts @param {bigint} col @param {readonly string[]} rep @param {readonly string[]} acc @returns {readonly string[]} */
function xacWneSpliceFts(fts, col, rep, acc) {
  if ((fts === null)) {
    return reverse(acc);
  } else if ((col === 0n)) {
    return append(reverse(acc), append(rep, tail(fts)));
  } else {
    return xacWneSpliceFts(tail(fts), al_wrap((col - 1n)), rep, cons(head(fts), acc));
  }
}

/** Check whether all ADT constructors `ctors` are exhausted by `rows` at column `col`, threading work `fuel`. */
// local
/** @param {readonly (readonly unknown[])[]} ctors @param {readonly (readonly (readonly unknown[])[])[]} rows @param {readonly string[]} fts @param {bigint} col @param {ReadonlyMap<unknown, unknown>} adtM @param {ReadonlyMap<unknown, unknown>} c2a @param {bigint} depth @param {bigint} fuel @returns {[boolean, bigint]} */
function xacWneCtorsExhaustP(ctors, rows, fts, col, adtM, c2a, depth, fuel) {
  if ((ctors === null)) {
    return cons(true, fuel);
  } else if ((fuel <= 0n)) {
    return cons(null, 0n);
  } else {
    const cd = head(ctors);
    const spec = xacWneSpecCtor(rows, col, al_at(cd, 0n), al_at(cd, 2n), c2a, 256n, 0n, null);
    if ((al_eq(spec, sym("overflow")) || (!pairp(spec)))) {
      return cons(null, al_wrap((fuel - 1n)));
    } else {
      const fts1 = xacWneSpliceFts(fts, col, al_at(cd, 3n), null);
      const r1 = xacWneRowsExhaustP(spec, fts1, adtM, c2a, al_wrap((depth - 1n)), al_wrap((fuel - 1n)));
      if ((!al_truthy(head(r1)))) {
        return r1;
      } else {
        return xacWneCtorsExhaustP(tail(ctors), rows, fts, col, adtM, c2a, depth, tail(r1));
      }
    }
  }
}

/**
 * Bounded Maranget matrix exhaustiveness check over unguarded refutable field-pattern rows for one variant,
 * returning `(cons exhausted-p rem-fuel)` capped at 256 rows/step and bounded total work `fuel`.
 */
// local
/** @param {readonly (readonly (readonly unknown[])[])[]} rows @param {readonly string[]} fts @param {ReadonlyMap<unknown, unknown>} adtM @param {ReadonlyMap<unknown, unknown>} c2a @param {bigint} depth @param {bigint} fuel @returns {[boolean, bigint]} */
function xacWneRowsExhaustP(rows, fts, adtM, c2a, depth, fuel) {
  if ((rows === null)) {
    return cons(null, fuel);
  } else if (al_truthy(xacWneAnyWildRowP(rows, c2a))) {
    return cons(true, fuel);
  } else if (((depth <= 0n) || (fuel <= 0n))) {
    return cons(null, 0n);
  } else {
    const col = xacWneFirstRefutCol(rows, c2a, -1n);
    if ((col < 0n)) {
      return cons(true, fuel);
    } else {
      const ci = xacWneColInfo(rows, col, c2a, "", null, null);
      const adt = al_at(ci, 0n);
      const hbool = al_at(ci, 1n);
      const hoth = al_at(ci, 2n);
      const ft = xacWneStrAt(fts, col);
      if (al_truthy(hoth)) {
        return cons(null, al_wrap((fuel - 1n)));
      } else if (((!(al_equal(adt, ""))) && (!al_truthy(hbool)) && al_equal(ft, adt))) {
        const rec = al_map_get_or(adtM, adt, null);
        if ((rec === null)) {
          return cons(null, al_wrap((fuel - 1n)));
        } else {
          return xacWneCtorsExhaustP(al_at(rec, 1n), rows, fts, col, adtM, c2a, depth, al_wrap((fuel - 1n)));
        }
      } else if ((al_truthy(hbool) && al_equal(adt, "") && al_equal(ft, "bool"))) {
        const fts1 = xacWneSpliceFts(fts, col, null, null);
        const st = xacWneSpecBool(rows, col, true, c2a, 256n, 0n, null);
        if (al_eq(st, sym("overflow"))) {
          return cons(null, 0n);
        } else {
          const r1 = xacWneRowsExhaustP(st, fts1, adtM, c2a, al_wrap((depth - 1n)), al_wrap((fuel - 1n)));
          if ((!al_truthy(head(r1)))) {
            return r1;
          } else {
            const sf = xacWneSpecBool(rows, col, null, c2a, 256n, 0n, null);
            if (al_eq(sf, sym("overflow"))) {
              return cons(null, 0n);
            } else {
              return xacWneRowsExhaustP(sf, fts1, adtM, c2a, al_wrap((depth - 1n)), tail(r1));
            }
          }
        }
      } else {
        return cons(null, al_wrap((fuel - 1n)));
      }
    }
  }
}

/** Resolve referenced constructor keys to a single unambiguous lowercased ADT type name, or "". */
// local
/** @param {readonly string[]} ks @param {ReadonlyMap<unknown, unknown>} c2a @param {string} cur @returns {string} */
function xacWneMatchAdt(ks, c2a, cur) {
  if ((ks === null)) {
    return cur;
  } else {
    const tn = al_map_get_or(c2a, head(ks), "");
    if (al_equal(tn, "")) {
      return "";
    } else if (al_equal(cur, "")) {
      return xacWneMatchAdt(tail(ks), c2a, tn);
    } else if (al_equal(cur, tn)) {
      return xacWneMatchAdt(tail(ks), c2a, cur);
    } else {
      return "";
    }
  }
}

/** Filter ADT constructor descriptors `ctors` keeping original names of variants not exhausted by `seen` or `rows-m`. */
// local
/** @param {readonly (readonly unknown[])[]} ctors @param {ReadonlyMap<unknown, unknown>} seen @param {ReadonlyMap<unknown, unknown>} rowsM @param {ReadonlyMap<unknown, unknown>} adtM @param {ReadonlyMap<unknown, unknown>} c2a @param {readonly string[]} acc @returns {readonly string[]} */
function xacWneMissing(ctors, seen, rowsM, adtM, c2a, acc) {
  if ((ctors === null)) {
    return reverse(acc);
  } else {
    const cd = head(ctors);
    const clow = al_at(cd, 0n);
    const orig = al_at(cd, 1n);
    const cov = (
      (!((seen.get(clow) ?? null) === null))
        ? true
        : (() => {
          const rs = al_map_get_or(rowsM, clow, null);
          return (pairp(rs) ? head(xacWneRowsExhaustP(rs, al_at(cd, 3n), adtM, c2a, 8n, 1024n)) : null);
        })()
    );
    return xacWneMissing(tail(ctors), seen, rowsM, adtM, c2a, (al_truthy(cov) ? acc : cons(orig, acc)));
  }
}

/** Push executable bodies of `(case scrut ((d1 ...) body...) ...)` onto the non-exhaustive walk stack without datum lists. */
// local
/** @param {readonly (readonly unknown[])[]} cls @param {readonly (readonly unknown[])[]} stk @returns {readonly (readonly unknown[])[]} */
function xacWnePushCase(cls, stk) {
  if ((cls === null)) {
    return stk;
  } else {
    const cl = head(cls);
    if ((al_eq(al_at(cl, 0n), sym("list")) && pairp(al_at(cl, 1n)))) {
      return xacWnePushCase(tail(cls), append(tail(al_at(cl, 1n)), stk));
    } else {
      return xacWnePushCase(tail(cls), stk);
    }
  }
}

/** Walk spanned AST stack checking `(match ...)` forms for non-exhaustive ADT coverage (skipping quoted/decl/case datum bodies). */
// local
/** @param {readonly (readonly unknown[])[]} stk @param {ReadonlyMap<unknown, unknown>} adtM @param {ReadonlyMap<unknown, unknown>} c2a @param {readonly (readonly unknown[])[]} ws @returns {readonly (readonly unknown[])[]} */
function xacWneWalk(stk, adtM, c2a, ws) {
  if ((stk === null)) {
    return reverse(ws);
  } else {
    const nd = head(stk);
    const rest = tail(stk);
    const k = al_at(nd, 0n);
    if ((!(al_eq(k, sym("list"))))) {
      return xacWneWalk(rest, adtM, c2a, ws);
    } else {
      const elems = al_at(nd, 1n);
      const h = xacWuHead(nd);
      if ((al_equal(h, "quote") ||
        al_equal(h, "quasiquote") ||
        al_equal(h, "defmacro") ||
        al_equal(h, "type") ||
        al_equal(h, "struct") ||
        al_equal(h, "defstruct") ||
        al_equal(h, "data") ||
        al_equal(h, "newtype") ||
        al_equal(h, "trait") ||
        al_equal(h, "import") ||
        al_equal(h, "export") ||
        al_equal(h, "extern-c") ||
        al_equal(h, "export-c"))) {
        return xacWneWalk(rest, adtM, c2a, ws);
      } else if ((al_equal(h, "case") && pairp(tail(elems)))) {
        return xacWneWalk(cons(head(tail(elems)), xacWnePushCase(tail(tail(elems)), rest)), adtM, c2a, ws);
      } else {
        const ws1 = (
          (al_equal(h, "match") && pairp(tail(elems)) && pairp(tail(tail(elems))))
            ? (() => {
              const sr = xacWneScanArms(tail(tail(elems)), c2a, null, new Map(), new Map(), new Map());
              const tlow = (al_truthy(al_at(sr, 0n)) ? "" : xacWneMatchAdt(mapKeys(al_at(sr, 1n)), c2a, ""));
              const rec = (al_equal(tlow, "") ? null : al_map_get_or(adtM, tlow, null));
              const miss = (
                (rec === null)
                  ? null
                  : xacWneMissing(al_at(rec, 1n), al_at(sr, 2n), al_at(sr, 3n), adtM, c2a, null)
              );
              if (pairp(miss)) {
                return cons(
                  [
                    "non-exhaustive",
                    al_at(rec, 0n),
                    ("non-exhaustive match on " + al_at(rec, 0n) + ": missing " + stringJoin(miss, ", ")),
                    al_at(nd, 2n),
                    al_at(nd, 3n)
                  ],
                  ws
                );
              } else {
                return ws;
              }
            })()
            : ws
        );
        return xacWneWalk(append(elems, rest), adtM, c2a, ws1);
      }
    }
  }
}

/** Run `--warn=non-exhaustive` static ADT match exhaustiveness check on user source `src`. */
/** @param {string} src @caps !try @returns {readonly (readonly unknown[])[]} */
function xacWarnAnalyzeNonExhaustive(src) {
  const pr = xaTry(
    (() => {
      return xaStdParseLisp(src);
    })
  );
  if ((!(al_eq(al_at(pr, 0n), sym("ok"))))) {
    return null;
  } else {
    const rtops = al_at(pr, 1n);
    const stops = xacWuParseLoop(src, 0n, al_len(src), 1n, 0n, null, null);
    const verified = (
      ((stops === null) || (!(al_len(stops) === al_len(rtops))))
        ? null
        : xacWuFilterParity(stops, rtops, null)
    );
    if ((verified === null)) {
      return null;
    } else {
      const adts = xacWneCollectAdts(verified, new Map(), new Map());
      if ((al_len(head(adts)) === 0n)) {
        return null;
      } else {
        return xacWneWalk(verified, head(adts), tail(adts), null);
      }
    }
  }
}

/** Check parameter list `ps` of function `fname` for untyped or explicit `any` parameters (case-insensitive). */
// local
/** @param {readonly (readonly unknown[])[]} ps @param {string} fname @param {readonly (readonly unknown[])[]} ws @returns {readonly (readonly unknown[])[]} */
function xacWiaParams(ps, fname, ws) {
  if ((ps === null)) {
    return ws;
  } else {
    const p = head(ps);
    const pk = al_at(p, 0n);
    if ((al_eq(pk, sym("sym")) || al_eq(pk, sym("bsym")))) {
      const nm = al_at(p, 1n);
      const low = stringDowncase(nm);
      if ((al_equal(low, "&rest") ||
        al_equal(low, "&optional") ||
        al_equal(low, "&key") ||
        al_equal(low, "&body") ||
        ((al_len(nm) > 0n) && (al_at(nm, 0n) === 95n)))) {
        return xacWiaParams(tail(ps), fname, ws);
      } else {
        return xacWiaParams(tail(ps), fname, cons(
          [
            "implicit-any",
            nm,
            ("parameter '" + nm + "' in '" + fname + "' has implicit any type"),
            al_at(p, 2n),
            al_at(p, 3n)
          ],
          ws
        ));
      }
    } else if ((al_eq(pk, sym("list")) &&
      pairp(al_at(p, 1n)) &&
      pairp(tail(al_at(p, 1n))) &&
      (al_eq(al_at(head(al_at(p, 1n)), 0n), sym("sym")) ||
        al_eq(al_at(head(al_at(p, 1n)), 0n), sym("bsym"))))) {
      const nm = al_at(head(al_at(p, 1n)), 1n);
      const ty = nth(1n, al_at(p, 1n));
      const isAny = al_equal(xacWuSymLow(ty), "any");
      return xacWiaParams(tail(ps), fname, (
        al_truthy(isAny)
          ? cons(
            [
              "implicit-any",
              nm,
              ("parameter '" + nm + "' in '" + fname + "' has explicit any type"),
              al_at(ty, 2n),
              al_at(ty, 3n)
            ],
            ws
          )
          : ws
      ));
    } else {
      return xacWiaParams(tail(ps), fname, ws);
    }
  }
}

/** Check top-level `def`/`def-` forms (descending into `(module ...)` bodies) for implicit/explicit `any` signatures. */
// local
/** @param {readonly (readonly unknown[])[]} forms @param {readonly (readonly unknown[])[]} ws @returns {readonly (readonly unknown[])[]} */
function xacWiaWalk(forms, ws) {
  if ((forms === null)) {
    return reverse(ws);
  } else {
    const nd = head(forms);
    const h = xacWuHead(nd);
    if ((al_equal(h, "module") && al_eq(al_at(nd, 0n), sym("list")) && pairp(tail(al_at(nd, 1n))))) {
      return xacWiaWalk(append(tail(tail(al_at(nd, 1n))), tail(forms)), ws);
    } else if (((al_equal(h, "def") || al_equal(h, "def-")) &&
      al_eq(al_at(nd, 0n), sym("list")) &&
      pairp(tail(al_at(nd, 1n))) &&
      pairp(tail(tail(al_at(nd, 1n)))) &&
      pairp(tail(tail(tail(al_at(nd, 1n))))))) {
      const elems = al_at(nd, 1n);
      const nmNd = nth(1n, elems);
      const fname = ((al_eq(al_at(nmNd, 0n), sym("sym")) || al_eq(al_at(nmNd, 0n), sym("bsym"))) ? al_at(nmNd, 1n) : ((al_eq(al_at(nmNd, 0n), sym("list")) &&
        pairp(al_at(nmNd, 1n)) &&
        (al_eq(al_at(head(al_at(nmNd, 1n)), 0n), sym("sym")) ||
          al_eq(al_at(head(al_at(nmNd, 1n)), 0n), sym("bsym")))) ? al_at(head(al_at(nmNd, 1n)), 1n) : ""));
      const pNd = nth(2n, elems);
      const after = tail(tail(tail(elems)));
      if ((al_equal(fname, "") || (al_at(fname, 0n) === 95n) || (!(al_eq(al_at(pNd, 0n), sym("list")))))) {
        return xacWiaWalk(tail(forms), ws);
      } else {
        const ws1 = xacWiaParams(al_at(pNd, 1n), fname, ws);
        const hasArrow = (pairp(after) && (pairp(tail(after)) && al_equal(xacWuSymLow(head(after)), "->")));
        const retAny = (al_truthy(hasArrow) ? al_equal(xacWuSymLow(nth(1n, after)), "any") : null);
        const ws2 = ((!al_truthy(hasArrow)) ? cons(
          [
            "implicit-any",
            fname,
            ("function '" + fname + "' omits return type annotation (implicit any)"),
            al_at(nd, 2n),
            al_at(nd, 3n)
          ],
          ws1
        ) : (al_truthy(retAny) ? cons(
          [
            "implicit-any",
            fname,
            ("function '" + fname + "' returns explicit any"),
            al_at(nth(1n, after), 2n),
            al_at(nth(1n, after), 3n)
          ],
          ws1
        ) : ws1));
        return xacWiaWalk(tail(forms), ws2);
      }
    } else {
      return xacWiaWalk(tail(forms), ws);
    }
  }
}

/** Run `--warn=implicit-any` static check on user source `src` with fail-closed `xa-std-parse-lisp` parity checking. */
/** @param {string} src @caps !try @returns {readonly (readonly unknown[])[]} */
function xacWarnAnalyzeImplicitAny(src) {
  const pr = xaTry(
    (() => {
      return xaStdParseLisp(src);
    })
  );
  if ((!(al_eq(al_at(pr, 0n), sym("ok"))))) {
    return null;
  } else {
    const rtops = al_at(pr, 1n);
    const stops = xacWuParseLoop(src, 0n, al_len(src), 1n, 0n, null, null);
    const verified = (
      ((stops === null) || (!(al_len(stops) === al_len(rtops))))
        ? null
        : xacWuFilterParity(stops, rtops, null)
    );
    if ((verified === null)) {
      return null;
    } else {
      return xacWiaWalk(verified, null);
    }
  }
}

