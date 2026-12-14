// [Alien pure view (js) | 84 fns, 0 structs | 0 effectful]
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
function al_sub(s, i, j) { // sub: byte-string slice. APPROXIMATE: a cut inside a multi-byte character decodes to U+FFFD (JS strings cannot hold raw bytes)
  if (typeof s !== "string") return s.slice(al_idx(i), al_idx(j));
  return new TextDecoder().decode(al_bytes(s).slice(al_idx(i), al_idx(j)));
}
function al_map_get_or(m, k, d) { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
function al_vec_get_or(v, i, d) { // negative i counts from the end; out of range returns default
  if (!Array.isArray(v)) throw new TypeError("vec-get-or: expected vec");
  const idx = al_idx(i);
  const k = idx < 0 ? v.length + idx : idx;
  return (k >= 0 && k < v.length) ? v[k] : d;
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/**
 * Scan string literal state across [i, end)
 * Tail-recursive counter for leading ASCII spaces on a line.
 */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} acc @returns {bigint} */
function xafCountLeadSpacesLoop(s, i, n, acc) {
  if ((i >= n)) {
    return acc;
  } else if ((al_at(s, i) === 32n)) {
    return xafCountLeadSpacesLoop(s, al_wrap((i + 1n)), n, al_wrap((acc + 1n)));
  } else {
    return acc;
  }
}

/** Count leading ASCII space characters on a line to compute relative indentation shifts. */
function xafCountLeadSpaces(s, i, n) {
  return xafCountLeadSpacesLoop(s, i, n, 0n);
}

/**
 * Shift indentation of subsequent lines in a verbatim span while leaving multi-line string/|symbol| bodies
 * and blank/whitespace-only (including CRLF) lines untouched.
 */
function xafReindentLines(s, i, n, delta, instr, acc) {
  if ((i >= n)) {
    return bytesConcat(reverse(acc));
  } else {
    const nl = bytesFindByte(s, i, 10n);
    const lend = ((nl < 0n) ? n : nl);
    const nxt = ((nl < 0n) ? n : al_wrap((nl + 1n)));
    const line = al_sub(s, i, lend);
    const nlS = ((nl < 0n) ? "" : "\n");
    const instr2 = xafScanMode(s, i, lend, instr, null);
    const hwsEnd = xafSkipHorizWs(s, i, lend);
    if ((al_truthy(xafLitP(instr)) || (hwsEnd >= lend))) {
      return xafReindentLines(s, nxt, n, delta, instr2, cons((line + nlS), acc));
    } else {
      const lsp = xafCountLeadSpaces(s, i, lend);
      const nind = al_wrap((lsp + delta));
      const cind = ((nind < 0n) ? 0n : nind);
      const rest = al_sub(s, al_wrap((i + lsp)), lend);
      return xafReindentLines(s, nxt, n, delta, instr2, cons((xafSpaces(cind) + rest + nlS), acc));
    }
  }
}

/** Emit an untouched source span verbatim, reindenting continuation lines only when its starting column changed. */
function xafReindentSpan(src, st, en, oldCol, newCol) {
  const raw = al_sub(src, st, en);
  if (((oldCol === newCol) || (!al_truthy(xafHasNl(raw))))) {
    return raw;
  } else {
    const nl = bytesFindByte(raw, 0n, 10n);
    const first = al_sub(raw, 0n, al_wrap((nl + 1n)));
    const instr1 = xafScanMode(raw, 0n, nl, null, null);
    const delta = al_wrap((newCol - oldCol));
    return (first + xafReindentLines(raw, al_wrap((nl + 1n)), al_len(raw), delta, instr1, null));
  }
}

/** Push a non-empty fragment onto reversed output list `acc`. */
// local
/** @param {string} s @param {XafStrlist} acc @returns {XafStrlist} */
function xafPush(s, acc) {
  if ((al_len(s) > 0n)) {
    return cons(s, acc);
  } else {
    return acc;
  }
}

/** True when the last non-empty fragment in `acc` ends with a live `;` line comment (O(1) leaf check). */
// local
/** @returns {boolean} */
function xafAccEndsWithCmtP(acc) {
  return ((!(acc === null)) ? xafHasTrailingLineCmt(head(acc)) : null);
}

/** Stream leading blank lines and `;` comments aligned to `col` directly onto reversed fragment list `acc`. */
// local
function xafEmitTrivAcc(triv, col, acc) {
  if ((triv === null)) {
    return acc;
  } else {
    const t0 = head(triv);
    if (al_eq(head(t0), sym("blank"))) {
      return xafEmitTrivAcc(tail(triv), col, cons("\n", acc));
    } else {
      return xafEmitTrivAcc(tail(triv), col, cons("\n", cons(tail(t0), xafPush(xafSpaces(col), acc))));
    }
  }
}

/** Render leading blank lines and `;` comments aligned to the target column. */
function xafEmitTriv(triv, col, acc) {
  return bytesConcat(reverse(xafEmitTrivAcc(triv, col, acc)));
}

/** Close a streamed S-expression in `acc`, breaking onto a new indented line if trailing comments are present. */
// local
function xafEmitCloseAcc(acc, trail, col) {
  const tr = xafStripBlankTriv(trail, null);
  const needNl = ((!(tr === null)) ? true : xafAccEndsWithCmtP(acc));
  if (al_truthy(needNl)) {
    return cons(")", xafPush(xafSpaces(col), xafEmitTrivAcc(tr, col, cons("\n", acc))));
  } else {
    return cons(")", acc);
  }
}

/** Close a formatted S-expression, breaking onto a new indented line if trailing comments are present. */
function xafEmitClose(bodyS, trail, col) {
  return bytesConcat(reverse(xafEmitCloseAcc(xafPush(bodyS, null), trail, col)));
}

/** Stream a CST item's node followed by any attached same-line EOL comment onto `acc`. */
// local
function xafEmitItemBodyAcc(src, it, col, acc) {
  const acc1 = xafEmitNodeAcc(src, xafItemNode(it), col, acc);
  const eol = xafItemEol(it);
  if ((al_len(eol) > 0n)) {
    return cons(eol, cons(" ", acc1));
  } else {
    return acc1;
  }
}

/** Emit a CST item's node followed by any attached same-line EOL comment. */
function xafEmitItemBody(src, it, col) {
  return bytesConcat(reverse(xafEmitItemBodyAcc(src, it, col, null)));
}

/** Stream a sequence of CST items one per line aligned to `col` onto `acc` without quadratic string copying. */
// local
function xafEmitLinesAcc(src, items, col, acc) {
  if ((items === null)) {
    return acc;
  } else {
    const it = head(items);
    const acc1 = xafPush(xafSpaces(col), xafEmitTrivAcc(xafItemTriv(it), col, acc));
    const acc2 = xafEmitItemBodyAcc(src, it, col, acc1);
    const acc3 = ((tail(items) === null) ? acc2 : cons("\n", acc2));
    return xafEmitLinesAcc(src, tail(items), col, acc3);
  }
}

/** Render a sequence of CST items one per line aligned to a common column. */
function xafEmitLinesLoop(src, items, col, acc) {
  return bytesConcat(reverse(xafEmitLinesAcc(src, items, col, acc)));
}

/** Stream `let`/`let*` binding pairs aligned under the opening binding paren onto `acc`, keeping comments intact. */
// local
function xafEmitLetBndsAcc(src, bitems, bcol, acc, firstp) {
  if ((bitems === null)) {
    return acc;
  } else {
    const it = head(bitems);
    const tr = xafItemTriv(it);
    const acc1 = (
      (al_truthy(firstp) && (tr === null))
        ? acc
        : xafPush(xafSpaces(bcol), xafEmitTrivAcc(tr, bcol, (al_truthy(firstp) ? cons("\n", acc) : acc)))
    );
    const acc2 = xafEmitItemBodyAcc(src, it, bcol, acc1);
    const acc3 = ((tail(bitems) === null) ? acc2 : cons("\n", acc2));
    return xafEmitLetBndsAcc(src, tail(bitems), bcol, acc3, null);
  }
}

/** Return the tighter of two column caps, where a negative cap means unbounded. */
// local
/** @param {bigint} a @param {bigint} b @returns {bigint} */
function xafMinEnd(a, b) {
  if ((a < 0n)) {
    return b;
  } else if ((b < 0n)) {
    return a;
  } else if ((a < b)) {
    return a;
  } else {
    return b;
  }
}

/** Return true when `end-col` fits within optional column cap `max-end` (negative means unbounded). */
// local
/** @param {bigint} endCol @param {bigint} maxEnd @returns {boolean} */
function xafFitsEndP(endCol, maxEnd) {
  return (al_bool((maxEnd < 0n)) || al_bool((endCol <= maxEnd)));
}

/** Render a single CST item onto one line within `max-end`, or nil if multiline, over budget, or disallowed EOL comment. */
/** @param {bigint} col @param {bigint} maxEnd @param {boolean} allowEol */
function xafTryEmitItemSingle(src, it, col, maxEnd, allowEol) {
  const eol = xafItemEol(it);
  const el = al_len(eol);
  if (((!al_truthy(allowEol)) && (el > 0n))) {
    return null;
  } else {
    const ndMax = (((maxEnd < 0n) || (el === 0n)) ? maxEnd : al_wrap((maxEnd - al_wrap((el + 1n)))));
    const s = xafTryEmitSingle(src, xafItemNode(it), col, ndMax);
    if ((s === null)) {
      return null;
    } else if ((el > 0n)) {
      return (s + " " + eol);
    } else {
      return s;
    }
  }
}

/** Render call arguments onto one line with bounded column budget `max-end`, returning nil in O(1) once exceeded. */
/** @param {bigint} col @param {bigint} maxEnd */
function xafTryEmitInlineArgs(src, items, col, maxEnd, acc) {
  if ((items === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const it = head(items);
    const tr = xafItemTriv(it);
    const eol = xafItemEol(it);
    if (((!(tr === null)) || (al_len(eol) > 0n) || ((maxEnd >= 0n) && (col >= maxEnd)))) {
      return null;
    } else {
      const itemMax = ((maxEnd < 0n) ? -1n : al_wrap((maxEnd - 1n)));
      const s = xafTryEmitSingle(src, xafItemNode(it), col, itemMax);
      if ((s === null)) {
        return null;
      } else {
        return xafTryEmitInlineArgs(src, tail(items), (col + 1n + al_len(s)), maxEnd, cons((" " + s), acc));
      }
    }
  }
}

/** True when a synthetic list node's special-form layout always emits at least one newline. */
// local
/** @returns {boolean} */
function xafListAlwaysMlP(hn, args) {
  if ((hn === null)) {
    return null;
  } else if (((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) &&
    pairp(args) &&
    pairp(tail(args)) &&
    al_eq(al_at(xafItemNode(head(args)), 0n), sym("list")))) {
    return true;
  } else if ((al_equal(hn, "->>") && pairp(args) && pairp(tail(args)))) {
    return true;
  } else if ((al_equal(hn, "cond") && pairp(args))) {
    return true;
  } else if ((al_equal(hn, "if") && (xafListLen(args) >= 2n))) {
    return true;
  } else if ((al_truthy(xafDefunHeadP(hn)) &&
    (xafListLen(args) >= 3n) &&
    (!al_truthy(xafItemHasCmtsP(head(args)))) &&
    (!al_truthy(xafItemHasCmtsP(head(tail(args))))))) {
    return true;
  } else if (((al_equal(hn, "mv-let") || al_equal(hn, "bind")) &&
    (xafListLen(args) >= 3n) &&
    (!al_truthy(xafItemHasCmtsP(head(args)))))) {
    return true;
  } else if ((al_equal(hn, "lambda") && pairp(args) && (!al_truthy(xafItemHasCmtsP(head(args)))))) {
    const [_lhdr, lbody] = xafSkipLambdaHeader(tail(args));
    return al_bool((!(lbody === null)));
  } else if ((pairp(args) &&
    pairp(tail(args)) &&
    (al_equal(hn, "case") || al_equal(hn, "match") || al_equal(hn, "module")) &&
    (!al_truthy(xafItemHasCmtsP(head(args)))))) {
    return true;
  } else if ((pairp(args) &&
    al_truthy(xafTraitImplHeadP(hn)) &&
    al_eq(al_at(xafItemNode(head(args)), 0n), sym("list")))) {
    const [_hdr, members] = xafSplitTraitImplHdr(hn, args);
    return al_bool((!(members === null)));
  } else if ((pairp(args) &&
    (al_equal(hn, "progn") || al_equal(hn, "with-arena") || al_equal(hn, "recv-match")))) {
    return true;
  } else if (al_truthy((() => {
    const bn = xafBaseSymName(hn);
    return (
      pairp(args) &&
      (
        al_bool((xafListLen(args) >= 3n)) &&
        (
          al_equal(bn, "if-let") ||
          (al_equal(bn, "when") || (al_equal(bn, "unless") || al_equal(bn, "when-let")))
        )
      )
    );
  })())) {
    return true;
  } else {
    return null;
  }
}

/** Emit a synthetic `(hd arg ...)` list onto one line within `lim`, or nil if it wraps or exceeds budget. */
// local
/** @param {bigint} col @param {bigint} lim */
function xafTryEmitListInline(src, hdNd, args, trail, col, lim) {
  if (((lim >= 0n) && (al_wrap((col + 2n)) >= lim))) {
    return null;
  } else {
    const hdMax = ((lim < 0n) ? -1n : al_wrap((lim - ((args === null) ? 1n : 2n))));
    const hdS = xafTryEmitSingle(src, hdNd, al_wrap((col + 1n)), hdMax);
    if ((hdS === null)) {
      return null;
    } else if ((args === null)) {
      if (((!(xafStripBlankTriv(trail, null) === null)) ||
        al_truthy(xafHasTrailingLineCmt(hdS)) ||
        (!(al_truthy(xafFitsEndP((col + 2n + al_len(hdS)), lim)))))) {
        return null;
      } else {
        return ("(" + hdS + ")");
      }
    } else if ((!(trail === null))) {
      return null;
    } else {
      const inl = xafTryEmitInlineArgs(src, args, (col + 1n + al_len(hdS)), ((lim < 0n) ? -1n : al_wrap((lim - 1n))), null);
      if (((!(inl === null)) && al_truthy(xafFitsEndP((col + 2n + al_len(hdS) + al_len(inl)), lim)))) {
        return ("(" + hdS + inl + ")");
      } else {
        return null;
      }
    }
  }
}

/** Emit a synthetic list CST node onto one line within `max-end`, returning nil in O(1) when multiline. */
// local
/** @param {bigint} col @param {bigint} maxEnd */
function xafTryEmitListSingle(src, nd, col, maxEnd) {
  const items = al_at(nd, 1n);
  const trail = al_at(nd, 2n);
  if ((items === null)) {
    if (((xafStripBlankTriv(trail, null) === null) &&
      al_truthy(xafFitsEndP(al_wrap((col + 2n)), maxEnd)))) {
      return "()";
    } else {
      return null;
    }
  } else {
    const hdIt = head(items);
    const hdNd = xafItemNode(hdIt);
    const hn = xafSymLow(hdNd);
    const args = tail(items);
    const tag = al_vec_get_or(nd, 6n, null);
    if ((al_truthy(xafItemHasCmtsP(hdIt)) || al_truthy(xafListAlwaysMlP(hn, args)))) {
      return null;
    } else if ((al_equal(hn, "->>") && pairp(args))) {
      const initIt = head(args);
      if (((!(xafStripBlankTriv(xafItemTriv(initIt), null) === null)) ||
        (!(xafStripBlankTriv(trail, null) === null)))) {
        return null;
      } else {
        const is = xafTryEmitItemSingle(src, initIt, al_wrap((col + 5n)), ((maxEnd < 0n) ? -1n : al_wrap((maxEnd - 1n))), null);
        if (((!(is === null)) &&
          (!al_truthy(xafHasTrailingLineCmt(is))) &&
          al_truthy(xafFitsEndP((col + 6n + al_len(is)), maxEnd)))) {
          return ("(->> " + is + ")");
        } else {
          return null;
        }
      }
    } else if ((al_equal(hn, "cond") && (args === null))) {
      if (((xafStripBlankTriv(trail, null) === null) &&
        al_truthy(xafFitsEndP(al_wrap((col + 6n)), maxEnd)))) {
        return "(cond)";
      } else {
        return null;
      }
    } else if (((al_equal(hn, "progn") || al_equal(hn, "with-arena") || al_equal(hn, "recv-match")) &&
      (args === null))) {
      return xafTryEmitListInline(src, hdNd, null, trail, col, maxEnd);
    } else if ((pairp(args) &&
      (tail(args) === null) &&
      (al_equal(hn, "case") ||
        al_equal(hn, "match") ||
        al_equal(hn, "module") ||
        al_equal(hn, "lambda")) &&
      (!al_truthy(xafItemHasCmtsP(head(args)))))) {
      if ((!(xafStripBlankTriv(trail, null) === null))) {
        return null;
      } else {
        const hdS = xafTryEmitSingle(src, hdNd, al_wrap((col + 1n)), ((maxEnd < 0n) ? -1n : al_wrap((maxEnd - 2n))));
        const a0S = (
          (hdS === null)
            ? null
            : xafTryEmitItemSingle(src, head(args), (col + al_len(hn) + 2n), ((maxEnd < 0n) ? -1n : al_wrap((maxEnd - 1n))), null)
        );
        if (((!(a0S === null)) &&
          (!al_truthy(xafHasTrailingLineCmt(a0S))) &&
          al_truthy(xafFitsEndP((col + 3n + al_len(hdS) + al_len(a0S)), maxEnd)))) {
          return ("(" + hdS + " " + a0S + ")");
        } else {
          return null;
        }
      }
    } else if ((pairp(args) &&
      al_truthy(xafTraitImplHeadP(hn)) &&
      al_eq(al_at(xafItemNode(head(args)), 0n), sym("list")))) {
      return null;
    } else if (al_eq(tag, sym("type-rec"))) {
      return xafTryEmitListInline(src, hdNd, args, trail, col, xafMinEnd(maxEnd, 88n));
    } else if (al_eq(tag, sym("t15-where-hdr"))) {
      const lim = xafMinEnd(maxEnd, 80n);
      const flat = xafT18bFlatEffectHeader(src, nd, col);
      if (((!(flat === null)) &&
        (!al_truthy(xafHasNl(flat))) &&
        al_truthy(xafFitsEndP(al_wrap((col + al_len(flat))), lim)))) {
        return flat;
      } else if ((!(trail === null))) {
        return null;
      } else {
        const inl = xafTryEmitInlineArgs(src, items, al_wrap((col + 1n)), lim, null);
        if (((!(inl === null)) && al_truthy(xafFitsEndP((col + 1n + al_len(inl)), lim)))) {
          return ("(" + al_sub(inl, 1n, al_len(inl)) + ")");
        } else {
          return null;
        }
      }
    } else if (al_eq(tag, sym("t18-ty-pat"))) {
      return xafTryEmitListInline(src, hdNd, args, trail, col, maxEnd);
    } else if (al_eq(tag, sym("t18-bind-form"))) {
      return xafTryEmitListInline(src, hdNd, args, trail, col, xafMinEnd(maxEnd, 80n));
    } else if (al_eq(tag, sym("t21-len"))) {
      const flat = xafT21FlatLenNode(src, nd, col);
      if ((!(flat === null))) {
        if (((!al_truthy(xafHasNl(flat))) && al_truthy(xafFitsEndP(al_wrap((col + al_len(flat))), maxEnd)))) {
          return flat;
        } else {
          return null;
        }
      } else {
        return xafTryEmitListInline(src, hdNd, args, trail, col, xafMinEnd(maxEnd, 80n));
      }
    } else if (al_eq(tag, sym("t21a-newtype"))) {
      const lim = xafMinEnd(maxEnd, 88n);
      const n = xafListLen(args);
      if (((trail === null) && ((n === 2n) || (n === 3n)))) {
        return xafTryEmitListInline(src, hdNd, args, null, col, lim);
      } else {
        return null;
      }
    } else {
      const budget = (al_eq(tag, sym("type-or")) ? 88n : 80n);
      return xafTryEmitListInline(src, hdNd, args, trail, col, xafMinEnd(maxEnd, budget));
    }
  }
}

/** Emit a synthetic dotted-pair CST node onto one line within `max-end`, or nil if multiline or over budget. */
// local
/** @param {bigint} col @param {bigint} maxEnd */
function xafTryEmitDotSingle(src, nd, col, maxEnd) {
  const items = al_at(nd, 1n);
  const tailIt = al_at(nd, 2n);
  const trail = al_at(nd, 3n);
  if (((!(trail === null)) || (!(xafItemTriv(tailIt) === null)) || (al_len(xafItemEol(tailIt)) > 0n))) {
    return null;
  } else {
    const dotLim = xafMinEnd(((maxEnd < 0n) ? 80n : al_wrap((maxEnd + 1n))), 80n);
    const inlHd = xafTryEmitInlineArgs(src, items, al_wrap((col + 1n)), al_wrap((dotLim - 4n)), null);
    if ((inlHd === null)) {
      return null;
    } else {
      const tCol = (col + 4n + al_len(inlHd));
      const tS = xafTryEmitSingle(src, xafItemNode(tailIt), tCol, al_wrap((dotLim - 1n)));
      if (((!(tS === null)) &&
        ((col + 5n + al_len(inlHd) + al_len(tS)) <= 80n) &&
        al_truthy(xafFitsEndP((col + 4n + al_len(inlHd) + al_len(tS)), maxEnd)))) {
        return ("(" + al_sub(inlHd, 1n, al_len(inlHd)) + " . " + tS + ")");
      } else {
        return null;
      }
    }
  }
}

/** Emit a CST node onto a single line within optional column cap `max-end`, or return nil in O(<=88) steps. */
/** @param {bigint} col @param {bigint} maxEnd */
function xafTryEmitSingle(src, nd, col, maxEnd) {
  const st = xafNodeStart(nd);
  if ((st >= 0n)) {
    const en = xafNodeEnd(nd);
    const n = al_wrap((en - st));
    if (((!(al_truthy(xafFitsEndP(al_wrap((col + n)), maxEnd)))) ||
      (bytesFindByteIn(src, st, en, 10n) >= 0n))) {
      return null;
    } else {
      return al_sub(src, st, en);
    }
  } else {
    const k = al_at(nd, 0n);
    if (al_eq(k, sym("atom"))) {
      const raw = al_at(nd, 1n);
      if (((!(al_truthy(xafFitsEndP(al_wrap((col + al_len(raw))), maxEnd)))) || al_truthy(xafHasNl(raw)))) {
        return null;
      } else {
        return raw;
      }
    } else if (al_eq(k, sym("quote"))) {
      const qi = al_at(nd, 2n);
      const qstr = al_at(nd, 1n);
      const qtr = xafStripBlankTriv(xafItemTriv(qi), null);
      if ((!(qtr === null))) {
        return null;
      } else {
        const s = xafTryEmitItemSingle(src, qi, al_wrap((col + al_len(qstr))), maxEnd, true);
        if ((s === null)) {
          return null;
        } else {
          return (qstr + s);
        }
      }
    } else if (al_eq(k, sym("dot"))) {
      return xafTryEmitDotSingle(src, nd, col, maxEnd);
    } else if (al_eq(k, sym("vec"))) {
      const items = al_at(nd, 1n);
      const trail = al_at(nd, 2n);
      if ((items === null)) {
        if (((xafStripBlankTriv(trail, null) === null) &&
          al_truthy(xafFitsEndP(al_wrap((col + 3n)), maxEnd)))) {
          return "#()";
        } else {
          return null;
        }
      } else if ((!(trail === null))) {
        return null;
      } else {
        const lim = xafMinEnd(maxEnd, 78n);
        const inl = xafTryEmitInlineArgs(src, items, al_wrap((col + 2n)), lim, null);
        if (((!(inl === null)) && al_truthy(xafFitsEndP((col + 2n + al_len(inl)), lim)))) {
          return ("#(" + al_sub(inl, 1n, al_len(inl)) + ")");
        } else {
          return null;
        }
      }
    } else if (al_eq(k, sym("list"))) {
      return xafTryEmitListSingle(src, nd, col, maxEnd);
    } else {
      return null;
    }
  }
}

/** Stream one `cond` clause inline if short and comment-free, otherwise as a multi-line indented block onto `acc`. */
// local
function xafEmitCondClauseAcc(src, ci, col, acc) {
  const cnd = xafItemNode(ci);
  const acc0 = xafPush(xafSpaces(col), xafEmitTrivAcc(xafItemTriv(ci), col, acc));
  const eol = xafItemEol(ci);
  const addEol = ((a) => {
    if ((al_len(eol) > 0n)) {
      return cons(eol, cons(" ", a));
    } else {
      return a;
    }
  });
  if ((!(al_eq(al_at(cnd, 0n), sym("list"))))) {
    return addEol(xafEmitNodeAcc(src, cnd, col, acc0));
  } else {
    const citems = al_at(cnd, 1n);
    if (((citems === null) || (xafNodeStart(cnd) >= 0n))) {
      return addEol(xafEmitNodeAcc(src, cnd, col, acc0));
    } else if ((xafListLen(citems) === 2n)) {
      const tIt = head(citems);
      const bIt = head(tail(citems));
      const tTr = xafStripBlankTriv(xafItemTriv(tIt), null);
      const bTr = xafItemTriv(bIt);
      const tsInl = (
        ((tTr === null) && (bTr === null) && (al_at(cnd, 2n) === null))
          ? xafTryEmitItemSingle(src, tIt, al_wrap((col + 1n)), 77n, null)
          : null
      );
      const bsInline = (
        ((!(tsInl === null)) && (!al_truthy(xafHasTrailingLineCmt(tsInl))))
          ? xafTryEmitItemSingle(src, bIt, (col + 2n + al_len(tsInl)), 77n, null)
          : null
      );
      if (((!(bsInline === null)) &&
        (!al_truthy(xafHasTrailingLineCmt(bsInline))) &&
        ((col + 3n + al_len(tsInl) + al_len(bsInline)) <= 78n))) {
        return addEol(cons(")", cons(bsInline, cons(" ", cons(tsInl, cons("(", acc0))))));
      } else {
        const bcol = al_wrap((col + 1n));
        const acc1 = (
          (tTr === null)
            ? xafEmitItemBodyAcc(src, tIt, bcol, cons("(", acc0))
            : xafEmitItemBodyAcc(src, tIt, bcol, xafPush(xafSpaces(bcol), xafEmitTrivAcc(tTr, bcol, cons("(\n", acc0))))
        );
        const acc2 = xafPush(xafSpaces(bcol), xafEmitTrivAcc(bTr, bcol, cons("\n", acc1)));
        const acc3 = xafEmitItemBodyAcc(src, bIt, bcol, acc2);
        return addEol(xafEmitCloseAcc(acc3, al_at(cnd, 2n), bcol));
      }
    } else {
      const tIt = head(citems);
      const tTr = xafStripBlankTriv(xafItemTriv(tIt), null);
      const bcol = al_wrap((col + 1n));
      const acc1 = (
        (tTr === null)
          ? xafEmitItemBodyAcc(src, tIt, bcol, cons("(", acc0))
          : xafEmitItemBodyAcc(src, tIt, bcol, xafPush(xafSpaces(bcol), xafEmitTrivAcc(tTr, bcol, cons("(\n", acc0))))
      );
      const acc2 = xafEmitLinesAcc(src, tail(citems), bcol, cons("\n", acc1));
      return addEol(xafEmitCloseAcc(acc2, al_at(cnd, 2n), bcol));
    }
  }
}

/** Stream all clauses of a `cond` form separated by newlines onto `acc`. */
// local
function xafEmitCondClausesAcc(src, cls, col, acc) {
  if ((cls === null)) {
    return acc;
  } else {
    const acc1 = xafEmitCondClauseAcc(src, head(cls), col, acc);
    const acc2 = ((tail(cls) === null) ? acc1 : cons("\n", acc1));
    return xafEmitCondClausesAcc(src, tail(cls), col, acc2);
  }
}

/** Scan backward for `/` to separate module prefixes from base symbol names. */
function xafFindLastSlash(s, i) {
  if ((i < 0n)) {
    return -1n;
  } else if ((al_at(s, i) === 47n)) {
    return i;
  } else {
    return xafFindLastSlash(s, al_wrap((i - 1n)));
  }
}

/** Strip any `mod/` qualifier from a symbol to recognize aliased Tier 1 layout forms. */
function xafBaseSymName(hn) {
  if ((hn === null)) {
    return null;
  } else {
    const sl = xafFindLastSlash(hn, al_wrap((al_len(hn) - 1n)));
    if ((sl < 0n)) {
      return hn;
    } else {
      return al_sub(hn, al_wrap((sl + 1n)), al_len(hn));
    }
  }
}

/** Compute the ending column of the final line of a rendered string that starts at `start-col`. */
// local
/** @param {string} s @param {bigint} startCol @returns {bigint} */
function xafLastLineCol(s, startCol) {
  const nl = xafFindLastNl(s, al_wrap((al_len(s) - 1n)));
  if ((nl < 0n)) {
    return al_wrap((startCol + al_len(s)));
  } else {
    return al_wrap((al_wrap((al_len(s) - nl)) - 1n));
  }
}

/** Stream a function definition's optional `-> RetType` and `!cap` annotations onto `acc`. */
// local
function xafEmitDefunHdrAcc(src, hdr, col, hdrCol, acc) {
  if ((hdr === null)) {
    return acc;
  } else {
    const lim = (al_eq(al_vec_get_or(xafItemNode(head(hdr)), 7n, null), sym("t12-ret")) ? 88n : -1n);
    const hs = xafTryEmitInlineArgs(src, hdr, hdrCol, lim, null);
    if (((!(hs === null)) && ((lim < 0n) || (al_wrap((hdrCol + al_len(hs))) <= 88n)))) {
      return xafPush(hs, acc);
    } else {
      const hcol = al_wrap((col + 2n));
      const aIt = head(hdr);
      if ((pairp(tail(hdr)) &&
        al_equal(xafSymLow(xafItemNode(aIt)), "->") &&
        (al_len(xafItemEol(aIt)) === 0n) &&
        (xafItemTriv(head(tail(hdr))) === null))) {
        const acc1 = cons("-> ", xafPush(xafSpaces(hcol), xafEmitTrivAcc(xafItemTriv(aIt), hcol, cons("\n", acc))));
        const acc2 = xafEmitItemBodyAcc(src, head(tail(hdr)), al_wrap((hcol + 3n)), acc1);
        const rest = tail(tail(hdr));
        if ((rest === null)) {
          return acc2;
        } else {
          return xafEmitLinesAcc(src, rest, hcol, cons("\n", acc2));
        }
      } else {
        return xafEmitLinesAcc(src, hdr, hcol, cons("\n", acc));
      }
    }
  }
}

/**
 * Render additional `trait` (`:super <arg>`) or parameterized `impl` (`<trait-app>`) header items
 * on the opening line when comment-free, breaking to `col + 2` only for leading trivia or prior EOL comments.
 */
// local
/** @param {string} src @param {readonly (readonly unknown[])[]} items @param {bigint} col @param {bigint} curCol @param {XafStrlist} acc @returns {string} */
function xafEmitTraitHdrRest(src, items, col, curCol, acc) {
  if ((items === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const it = head(items);
    const tr = xafItemTriv(it);
    const eol = xafItemEol(it);
    const needNl = (al_bool((curCol < 0n)) || al_bool((!(tr === null))));
    const icol = (al_truthy(needNl) ? al_wrap((col + 2n)) : al_wrap((curCol + 1n)));
    const pfx = (al_truthy(needNl) ? ("\n" + xafEmitTriv(tr, icol, null) + xafSpaces(icol)) : " ");
    const bs = xafT18bEmitTraitHdrItem(src, it, icol);
    const nextCol = (((al_len(eol) > 0n) || al_truthy(xafHasNl(bs))) ? -1n : al_wrap((icol + al_len(bs))));
    return xafEmitTraitHdrRest(src, tail(items), col, nextCol, cons((pfx + bs), acc));
  }
}

/** Wave-T11 trait and impl arm of `xaf-emit-node-acc`: streams a `trait`/`impl` form's header and members onto `acc`. */
// local
function xafEmitTraitImplAcc(src, hn, args, hdS, trail, col, acc) {
  const [hdr, members] = xafSplitTraitImplHdr(hn, args);
  const a0 = head(hdr);
  const hdrS = (
    (xafItemTriv(a0) === null)
      ? (() => {
        const a0Col = (col + al_len(hn) + 2n);
        const a0S = xafT18bEmitTraitHdrItem(src, a0, a0Col);
        const endCol = (
          ((al_len(xafItemEol(a0)) > 0n) || al_truthy(xafHasNl(a0S)))
            ? -1n
            : al_wrap((a0Col + al_len(a0S)))
        );
        return (" " + a0S + xafEmitTraitHdrRest(src, tail(hdr), col, endCol, null));
      })()
      : xafEmitTraitHdrRest(src, hdr, col, -1n, null)
  );
  const acc1 = xafPush(hdrS, xafPush(hdS, cons("(", acc)));
  const acc2 = (
    (members === null)
      ? acc1
      : xafEmitLinesAcc(src, members, al_wrap((col + 2n)), cons("\n", acc1))
  );
  return xafEmitCloseAcc(acc2, trail, al_wrap((col + 2n)));
}

/** Stream a dotted-pair CST node inline when short and comment-free, else multi-line onto `acc`. */
// local
function xafEmitDotNodeAcc(src, nd, col, acc) {
  const inl = xafTryEmitDotSingle(src, nd, col, 80n);
  if ((!(inl === null))) {
    return cons(inl, acc);
  } else {
    const items = al_at(nd, 1n);
    const tailIt = al_at(nd, 2n);
    const trail = al_at(nd, 3n);
    const bcol = al_wrap((col + 2n));
    const acc1 = xafEmitLinesAcc(src, items, bcol, cons("(\n", acc));
    const acc2 = cons(". ", xafPush(xafSpaces(bcol), xafEmitTrivAcc(xafItemTriv(tailIt), bcol, cons("\n", acc1))));
    const acc3 = xafEmitItemBodyAcc(src, tailIt, al_wrap((bcol + 2n)), acc2);
    return xafEmitCloseAcc(acc3, trail, bcol);
  }
}

/** Stream a `let`/`let*`/`par-let` list node with aligned bindings and body lines onto `acc`. */
// local
function xafEmitListLetAcc(src, hdS, hn, args, trail, col, acc) {
  const bndsIt = head(args);
  const bndsNd = xafItemNode(bndsIt);
  const bitems = al_at(bndsNd, 1n);
  const bndsTr = xafStripBlankTriv(xafItemTriv(bndsIt), null);
  const bndsEol = xafItemEol(bndsIt);
  const bcol = ((bndsTr === null) ? (col + al_len(hn) + 3n) : al_wrap((col + 3n)));
  const acc1 = (
    (bndsTr === null)
      ? cons(" ", xafPush(hdS, cons("(", acc)))
      : xafPush(xafSpaces(al_wrap((col + 2n))), xafEmitTrivAcc(bndsTr, al_wrap((col + 2n)), cons("\n", xafPush(hdS, cons("(", acc)))))
  );
  const acc2 = (
    (bitems === null)
      ? xafEmitCloseAcc(cons("(", acc1), al_at(bndsNd, 2n), bcol)
      : xafEmitCloseAcc(xafEmitLetBndsAcc(src, bitems, bcol, cons("(", acc1), true), al_at(bndsNd, 2n), bcol)
  );
  const acc3 = ((al_len(bndsEol) > 0n) ? cons("\n", cons(bndsEol, cons(" ", acc2))) : cons("\n", acc2));
  const acc4 = xafEmitLinesAcc(src, tail(args), al_wrap((col + 2n)), acc3);
  return xafEmitCloseAcc(acc4, trail, al_wrap((col + 2n)));
}

/** Stream a `(->> init step ...)` thread form with one step per indented line onto `acc`. */
// local
function xafEmitListThreadAcc(src, args, trail, col, acc) {
  const initIt = head(args);
  const steps = tail(args);
  const initTr = xafStripBlankTriv(xafItemTriv(initIt), null);
  if ((steps === null)) {
    const acc1 = (
      (initTr === null)
        ? xafEmitItemBodyAcc(src, initIt, al_wrap((col + 5n)), cons("(->> ", acc))
        : xafEmitItemBodyAcc(src, initIt, al_wrap((col + 2n)), xafPush(xafSpaces(al_wrap((col + 2n))), xafEmitTrivAcc(initTr, al_wrap((col + 2n)), cons("(->>\n", acc))))
    );
    return xafEmitCloseAcc(acc1, trail, al_wrap((col + 2n)));
  } else {
    const initInl = ((initTr === null) ? xafTryEmitItemSingle(src, initIt, al_wrap((col + 5n)), -1n, true) : null);
    const acc1 = (
      (!(initInl === null))
        ? cons("\n", cons(initInl, cons("(->> ", acc)))
        : cons(
          "\n",
          xafEmitItemBodyAcc(src, initIt, al_wrap((col + 2n)), xafPush(xafSpaces(al_wrap((col + 2n))), xafEmitTrivAcc(initTr, al_wrap((col + 2n)), cons("(->>\n", acc))))
        )
    );
    const acc2 = xafEmitLinesAcc(src, steps, al_wrap((col + 2n)), acc1);
    return xafEmitCloseAcc(acc2, trail, al_wrap((col + 2n)));
  }
}

/** Stream a `def`/`def-`/`defun`/`defun-local` form with its header, return type, and body onto `acc`. */
// local
function xafEmitListDefunAcc(src, hdS, hn, args, trail, col, acc) {
  const [hdr, body] = xafSkipDefunHeader(tail(tail(args)));
  const nmCol = (col + al_len(hn) + 2n);
  const nmS = xafEmitItemBody(src, head(args), nmCol);
  const nmMl = xafHasNl(nmS);
  const psCol = (al_truthy(nmMl) ? al_wrap((col + 2n)) : al_wrap((al_wrap((nmCol + al_len(nmS))) + 1n)));
  const psSep = (al_truthy(nmMl) ? ("\n" + xafSpaces(psCol)) : " ");
  const psS = xafEmitItemBody(src, head(tail(args)), psCol);
  const hdrCol = al_wrap((xafLastLineCol(psS, psCol) + 1n));
  const acc1 = xafPush(psS, xafPush(psSep, xafPush(nmS, cons(" ", xafPush(hdS, cons("(", acc))))));
  const acc2 = xafEmitDefunHdrAcc(src, hdr, col, hdrCol, acc1);
  const acc3 = xafEmitLinesAcc(src, body, al_wrap((col + 2n)), cons("\n", acc2));
  return xafEmitCloseAcc(acc3, trail, al_wrap((col + 2n)));
}

/** Stream a `mv-let` or `bind` form onto `acc`, breaking the producer onto its own line when wide. */
// local
function xafEmitListMvletAcc(src, hdS, hn, args, trail, col, acc) {
  const vsS = xafEmitItemBody(src, head(args), (col + al_len(hn) + 2n));
  const prIt = head(tail(args));
  const prCol = (col + al_len(hn) + 3n + al_len(vsS));
  const prInl = ((xafItemTriv(prIt) === null) ? xafTryEmitItemSingle(src, prIt, prCol, 83n, true) : null);
  const acc0 = xafPush(vsS, cons(" ", xafPush(hdS, cons("(", acc))));
  const acc1 = (
    ((!(prInl === null)) && ((prCol + 1n + al_len(prInl)) <= 84n))
      ? cons("\n", cons(prInl, cons(" ", acc0)))
      : cons(
        "\n",
        xafEmitItemBodyAcc(src, prIt, al_wrap((col + 2n)), xafPush(xafSpaces(al_wrap((col + 2n))), xafEmitTrivAcc(xafItemTriv(prIt), al_wrap((col + 2n)), cons("\n", acc0))))
      )
  );
  const acc2 = xafEmitLinesAcc(src, tail(tail(args)), al_wrap((col + 2n)), acc1);
  return xafEmitCloseAcc(acc2, trail, al_wrap((col + 2n)));
}

/**
 * Stream a general call list inline when within budget (88 cols for tagged type-position singleton unions, 80 otherwise),
 * else one arg per line onto `acc`, streaming deep non-atom heads directly without materializing quadratic copies.
 */
// local
function xafEmitListDefaultAcc(src, nd, hdNd, args, trail, col, acc) {
  const budget = (al_eq(al_vec_get_or(nd, 6n, null), sym("type-or")) ? 88n : 80n);
  const hdInl = xafTryEmitSingle(src, hdNd, al_wrap((col + 1n)), al_wrap((budget - 1n)));
  const hdS = ((!(hdInl === null)) ? hdInl : (((args === null) || (col >= 73n)) ? null : xafEmitNode(src, hdNd, al_wrap((col + 1n)))));
  if ((hdS === null)) {
    const acc1 = xafEmitNodeAcc(src, hdNd, al_wrap((col + 1n)), cons("(", acc));
    const acc2 = ((args === null) ? acc1 : xafEmitLinesAcc(src, args, al_wrap((col + 2n)), cons("\n", acc1)));
    return xafEmitCloseAcc(acc2, trail, al_wrap((col + 2n)));
  } else {
    const inl = (
      ((trail === null) && (!al_truthy(xafHasNl(hdS))))
        ? xafTryEmitInlineArgs(src, args, (col + 1n + al_len(hdS)), al_wrap((budget - 1n)), null)
        : null
    );
    if (((!(inl === null)) && ((col + 2n + al_len(hdS) + al_len(inl)) <= budget))) {
      return cons(")", xafPush(inl, xafPush(hdS, cons("(", acc))));
    } else if ((args === null)) {
      return xafEmitCloseAcc(xafPush(hdS, cons("(", acc)), trail, al_wrap((col + 2n)));
    } else {
      const a0It = head(args);
      const a0Col = (col + 2n + al_len(hdS));
      const a0S = ((xafItemTriv(a0It) === null) ? xafTryEmitItemSingle(src, a0It, a0Col, 75n, true) : null);
      if (((!(a0S === null)) && ((col + 3n + al_len(hdS) + al_len(a0S)) <= 76n))) {
        const acc1 = cons(a0S, cons(" ", xafPush(hdS, cons("(", acc))));
        const acc2 = (
          (tail(args) === null)
            ? acc1
            : xafEmitLinesAcc(src, tail(args), al_wrap((col + 2n)), cons("\n", acc1))
        );
        return xafEmitCloseAcc(acc2, trail, al_wrap((col + 2n)));
      } else {
        return xafEmitCloseAcc(xafEmitLinesAcc(src, args, al_wrap((col + 2n)), cons("\n", xafPush(hdS, cons("(", acc)))), trail, al_wrap((col + 2n)));
      }
    }
  }
}

/** Render a general call list using the streaming accumulator emitter (compatibility wrapper for shard callers). */
function xafEmitListDefault(src, nd, hdS, args, trail, col) {
  const hdNd = [sym("atom"), hdS, stringDowncase(hdS), -1n, -1n, -1n, null];
  return bytesConcat(reverse(xafEmitListDefaultAcc(src, nd, hdNd, args, trail, col, null)));
}

/** Stream a tagged special-layout list node (`type-rec`, `t15-where-hdr`, `t18-*`, `t21*`) onto `acc`. */
// local
function xafEmitListTaggedAcc(src, nd, hdNd, hn, args, trail, col, acc) {
  const tag = al_vec_get_or(nd, 6n, null);
  if (al_eq(tag, sym("t15-where-hdr"))) {
    return xafPush(xafT15EmitWhereHdr(src, nd, col), acc);
  } else if (al_eq(tag, sym("t21-len"))) {
    const flat = xafT21FlatLenNode(src, nd, col);
    if ((!(flat === null))) {
      return xafPush(flat, acc);
    } else {
      return xafEmitListDefaultAcc(src, nd, hdNd, args, trail, col, acc);
    }
  } else if ((al_eq(tag, sym("type-rec")) ||
    al_eq(tag, sym("t18-ty-pat")) ||
    al_eq(tag, sym("t18-bind-form")) ||
    al_eq(tag, sym("t21a-newtype")))) {
    const hdS = xafEmitNode(src, hdNd, al_wrap((col + 1n)));
    return xafPush((al_eq(tag, sym("type-rec")) ? xafT15EmitRecord(src, nd, hdS, args, trail, col) : (al_eq(tag, sym("t18-ty-pat")) ? xafT18EmitTyPat(src, nd, hdS, args, trail, col) : (al_eq(tag, sym("t18-bind-form")) ? xafT18EmitBindForm(src, nd, hdS, hn, args, trail, col) : xafT21aEmitNewtype(src, nd, hdS, args, trail, col)))), acc);
  } else {
    return xafEmitListDefaultAcc(src, nd, hdNd, args, trail, col, acc);
  }
}

/** Stream a list CST node onto `acc` by dispatching special forms and macro layouts to focused streaming emitters. */
// local
function xafEmitListNodeAcc(src, nd, col, acc) {
  const items = al_at(nd, 1n);
  const trail = al_at(nd, 2n);
  if ((items === null)) {
    return xafEmitCloseAcc(cons("(", acc), trail, al_wrap((col + 2n)));
  } else {
    const hdIt = head(items);
    const hdNd = xafItemNode(hdIt);
    const hn = xafSymLow(hdNd);
    const args = tail(items);
    if (al_truthy(xafItemHasCmtsP(hdIt))) {
      const hdTr = xafStripBlankTriv(xafItemTriv(hdIt), null);
      const acc1 = (
        (hdTr === null)
          ? xafEmitItemBodyAcc(src, hdIt, al_wrap((col + 1n)), cons("(", acc))
          : xafEmitItemBodyAcc(src, hdIt, al_wrap((col + 2n)), xafPush(xafSpaces(al_wrap((col + 2n))), xafEmitTrivAcc(hdTr, al_wrap((col + 2n)), cons("(\n", acc))))
      );
      const acc2 = ((args === null) ? acc1 : xafEmitLinesAcc(src, args, al_wrap((col + 2n)), cons("\n", acc1)));
      return xafEmitCloseAcc(acc2, trail, al_wrap((col + 2n)));
    } else if ((hn === null)) {
      return xafEmitListTaggedAcc(src, nd, hdNd, hn, args, trail, col, acc);
    } else if (((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) &&
      pairp(args) &&
      pairp(tail(args)) &&
      al_eq(al_at(xafItemNode(head(args)), 0n), sym("list")))) {
      return xafEmitListLetAcc(src, al_at(hdNd, 1n), hn, args, trail, col, acc);
    } else if ((al_equal(hn, "->>") && pairp(args))) {
      return xafEmitListThreadAcc(src, args, trail, col, acc);
    } else if (al_equal(hn, "cond")) {
      if ((args === null)) {
        return xafEmitCloseAcc(cons("(cond", acc), trail, al_wrap((col + 2n)));
      } else {
        return xafEmitCloseAcc(xafEmitCondClausesAcc(src, args, al_wrap((col + 2n)), cons("(cond\n", acc)), trail, al_wrap((col + 2n)));
      }
    } else if ((al_equal(hn, "if") && (xafListLen(args) >= 2n))) {
      const tIt = head(args);
      const tTr = xafStripBlankTriv(xafItemTriv(tIt), null);
      const acc1 = (
        (tTr === null)
          ? cons("\n", xafEmitItemBodyAcc(src, tIt, al_wrap((col + 4n)), cons("(if ", acc)))
          : cons(
            "\n",
            xafEmitItemBodyAcc(src, tIt, al_wrap((col + 2n)), xafPush(xafSpaces(al_wrap((col + 2n))), xafEmitTrivAcc(tTr, al_wrap((col + 2n)), cons("(if\n", acc))))
          )
      );
      const acc2 = xafEmitLinesAcc(src, tail(args), al_wrap((col + 2n)), acc1);
      return xafEmitCloseAcc(acc2, trail, al_wrap((col + 2n)));
    } else if ((al_truthy(xafDefunHeadP(hn)) &&
      (xafListLen(args) >= 3n) &&
      (!al_truthy(xafItemHasCmtsP(head(args)))) &&
      (!al_truthy(xafItemHasCmtsP(head(tail(args))))))) {
      return xafEmitListDefunAcc(src, al_at(hdNd, 1n), hn, args, trail, col, acc);
    } else if (((al_equal(hn, "mv-let") || al_equal(hn, "bind")) &&
      (xafListLen(args) >= 3n) &&
      (!al_truthy(xafItemHasCmtsP(head(args)))))) {
      return xafEmitListMvletAcc(src, al_at(hdNd, 1n), hn, args, trail, col, acc);
    } else if ((al_equal(hn, "lambda") && pairp(args) && (!al_truthy(xafItemHasCmtsP(head(args)))))) {
      const [lhdr, lbody] = xafSkipLambdaHeader(tail(args));
      const psCol = (col + al_len(hn) + 2n);
      const psS = xafEmitItemBody(src, head(args), psCol);
      const hdrCol = al_wrap((xafLastLineCol(psS, psCol) + 1n));
      const acc1 = xafPush(psS, cons(" ", xafPush(al_at(hdNd, 1n), cons("(", acc))));
      const acc2 = xafEmitDefunHdrAcc(src, lhdr, col, hdrCol, acc1);
      const acc3 = ((lbody === null) ? acc2 : xafEmitLinesAcc(src, lbody, al_wrap((col + 2n)), cons("\n", acc2)));
      return xafEmitCloseAcc(acc3, trail, al_wrap((col + 2n)));
    } else if ((pairp(args) &&
      (al_equal(hn, "case") || al_equal(hn, "match") || al_equal(hn, "module")) &&
      (!al_truthy(xafItemHasCmtsP(head(args)))))) {
      const acc1 = xafEmitItemBodyAcc(src, head(args), (col + al_len(hn) + 2n), cons(" ", xafPush(al_at(hdNd, 1n), cons("(", acc))));
      const acc2 = (
        (tail(args) === null)
          ? acc1
          : xafEmitLinesAcc(src, tail(args), al_wrap((col + 2n)), cons("\n", acc1))
      );
      return xafEmitCloseAcc(acc2, trail, al_wrap((col + 2n)));
    } else if ((pairp(args) &&
      al_truthy(xafTraitImplHeadP(hn)) &&
      al_eq(al_at(xafItemNode(head(args)), 0n), sym("list")))) {
      return xafEmitTraitImplAcc(src, hn, args, al_at(hdNd, 1n), trail, col, acc);
    } else if ((al_equal(hn, "progn") || al_equal(hn, "with-arena") || al_equal(hn, "recv-match"))) {
      if ((args === null)) {
        return xafEmitCloseAcc(xafPush(al_at(hdNd, 1n), cons("(", acc)), trail, al_wrap((col + 2n)));
      } else {
        return xafEmitCloseAcc(xafEmitLinesAcc(src, args, al_wrap((col + 2n)), cons("\n", xafPush(al_at(hdNd, 1n), cons("(", acc)))), trail, al_wrap((col + 2n)));
      }
    } else if (al_truthy((() => {
      const bn = xafBaseSymName(hn);
      return (
        pairp(args) &&
        (
          al_bool((xafListLen(args) >= 3n)) &&
          (
            al_equal(bn, "if-let") ||
            (al_equal(bn, "when") || (al_equal(bn, "unless") || al_equal(bn, "when-let")))
          )
        )
      );
    })())) {
      const hdS = al_at(hdNd, 1n);
      const a0It = head(args);
      const a0S = (
        (xafItemTriv(a0It) === null)
          ? xafTryEmitItemSingle(src, a0It, (col + 2n + al_len(hdS)), 75n, true)
          : null
      );
      if (((!(a0S === null)) && ((col + 3n + al_len(hdS) + al_len(a0S)) <= 76n))) {
        return xafEmitCloseAcc(xafEmitLinesAcc(src, tail(args), al_wrap((col + 2n)), cons("\n", cons(a0S, cons(" ", xafPush(hdS, cons("(", acc)))))), trail, al_wrap((col + 2n)));
      } else {
        return xafEmitCloseAcc(xafEmitLinesAcc(src, args, al_wrap((col + 2n)), cons("\n", xafPush(hdS, cons("(", acc)))), trail, al_wrap((col + 2n)));
      }
    } else {
      return xafEmitListTaggedAcc(src, nd, hdNd, hn, args, trail, col, acc);
    }
  }
}

/** Stream a CST node onto `acc`: verbatim-reindent unmodified spans and lay out rewritten forms in O(output_size). */
// local
function xafEmitNodeAcc(src, nd, col, acc) {
  const st = xafNodeStart(nd);
  if ((st >= 0n)) {
    return xafPush(xafReindentSpan(src, st, xafNodeEnd(nd), xafNodeCol(nd), col), acc);
  } else {
    const k = al_at(nd, 0n);
    if (al_eq(k, sym("atom"))) {
      return xafPush(al_at(nd, 1n), acc);
    } else if (al_eq(k, sym("quote"))) {
      const qi = al_at(nd, 2n);
      const qtr = xafStripBlankTriv(xafItemTriv(qi), null);
      if ((qtr === null)) {
        return xafEmitItemBodyAcc(src, qi, al_wrap((col + al_len(al_at(nd, 1n)))), xafPush(al_at(nd, 1n), acc));
      } else {
        return xafEmitItemBodyAcc(src, qi, col, xafPush(xafSpaces(col), xafEmitTrivAcc(qtr, col, cons("\n", xafPush(al_at(nd, 1n), acc)))));
      }
    } else if (al_eq(k, sym("dot"))) {
      return xafEmitDotNodeAcc(src, nd, col, acc);
    } else if (al_eq(k, sym("vec"))) {
      const items = al_at(nd, 1n);
      const trail = al_at(nd, 2n);
      if ((items === null)) {
        return xafEmitCloseAcc(cons("#(", acc), trail, al_wrap((col + 2n)));
      } else {
        const inl = ((trail === null) ? xafTryEmitInlineArgs(src, items, al_wrap((col + 2n)), 78n, null) : null);
        if (((!(inl === null)) && ((col + 2n + al_len(inl)) <= 78n))) {
          return cons(")", xafPush(al_sub(inl, 1n, al_len(inl)), cons("#(", acc)));
        } else {
          return xafEmitCloseAcc(xafEmitLinesAcc(src, items, al_wrap((col + 2n)), cons("#(\n", acc)), trail, al_wrap((col + 2n)));
        }
      }
    } else if (al_eq(k, sym("list"))) {
      return xafEmitListNodeAcc(src, nd, col, acc);
    } else {
      return acc;
    }
  }
}

/** Pretty-print a CST node: verbatim-reindent unmodified spans and lay out rewritten forms cleanly. */
function xafEmitNode(src, nd, col) {
  return bytesConcat(reverse(xafEmitNodeAcc(src, nd, col, null)));
}

/** Render top-level CST items directly onto reversed fragment list `acc` for a single final `bytes-concat`. */
function xafEmitTopLoop(src, items, acc) {
  if ((items === null)) {
    return acc;
  } else {
    const it = head(items);
    const acc1 = xafEmitTrivAcc(xafItemTriv(it), 0n, acc);
    const acc2 = xafEmitItemBodyAcc(src, it, 0n, acc1);
    return xafEmitTopLoop(src, tail(items), cons("\n", acc2));
  }
}

/** Join formatted fragments once before checking the output against the compiler reader. */
/** @param {string} src @param {string} sbPfx */
function xafEmitChecked(src, sbPfx, items, trail) {
  const gitems = xafGuardLeadShebang(sbPfx, items);
  const body = xafEmitTopLoop(src, gitems, [sbPfx]);
  const tailS = xafEmitTriv(trail, 0n, null);
  return xafCheckedOut(sbPfx, bytesConcat(reverse(cons(tailS, body))));
}

/**
 * The compiler's own reader (pure builtin try-parse-lisp) is the oracle for what is valid source. Run it inside
 * an arena and drop the parsed AST immediately on ok so large files never pin tens of MB on the GC heap.
 */
/** @param {string} src @returns {XafParseres} */
function xafRefParse(src) {
  {
    // with-arena
    const r = tryParseLisp(src);
    if (al_eq(al_at(r, 0n), sym("ok"))) {
      return cons(true, null);
    } else {
      return cons(null, al_at(r, 1n));
    }
  }
}

/** Bar-quote a bare atom (escaping '|' and '\') so a leading `#!` symbol cannot become a byte-0 shebang. */
/** @param {string} s @param {bigint} i @param {bigint} n @param {XafStrlist} acc @returns {string} */
function xafBarEscapeAtom(s, i, n, acc) {
  if ((i >= n)) {
    return bytesConcat(reverse(cons("|", acc)));
  } else {
    const c = al_at(s, i);
    if ((c === 124n)) {
      return xafBarEscapeAtom(s, al_wrap((i + 1n)), n, cons("\\|", acc));
    } else if ((c === 92n)) {
      return xafBarEscapeAtom(s, al_wrap((i + 1n)), n, cons("\\\\", acc));
    } else {
      return xafBarEscapeAtom(s, al_wrap((i + 1n)), n, cons(al_sub(s, i, al_wrap((i + 1n))), acc));
    }
  }
}

/** Guard the first top-level item against starting at byte offset 0 with `#!` when the input had no shebang. */
/** @param {string} sbPfx */
function xafGuardLeadShebang(sbPfx, items) {
  if (((al_len(sbPfx) > 0n) || (items === null))) {
    return items;
  } else {
    const it = head(items);
    const nd = xafItemNode(it);
    if (((xafItemTriv(it) === null) &&
      al_eq(al_at(nd, 0n), sym("atom")) &&
      al_truthy((() => {
        const raw = al_at(nd, 1n);
        return (
          al_bool((al_len(raw) >= 2n)) &&
          (al_bool((al_at(raw, 0n) === 35n)) && al_bool((al_at(raw, 1n) === 33n)))
        );
      })()))) {
      const raw = al_at(nd, 1n);
      const qraw = xafBarEscapeAtom(raw, 0n, al_len(raw), ["|"]);
      const nnd = [sym("atom"), qraw, al_at(nd, 2n), -1n, -1n, 0n, true];
      return cons(xafMkItem(null, nnd, xafItemEol(it)), tail(items));
    } else {
      return items;
    }
  }
}

/** Advance past ASCII whitespace and `;`-to-newline comments during zero-CST raw prescanning. */
// local
/** @param {string} src @param {bigint} i @param {bigint} n @returns {bigint} */
function xafRawSkipWs(src, i, n) {
  const p = bytesSkipWs(src, i);
  if ((p >= n)) {
    return n;
  } else if ((al_at(src, p) === 59n)) {
    const nl = bytesFindByte(src, al_wrap((p + 1n)), 10n);
    if ((nl < 0n)) {
      return n;
    } else {
      return xafRawSkipWs(src, al_wrap((nl + 1n)), n);
    }
  } else {
    return p;
  }
}

/** Skip a balanced S-expression starting with `depth >= 1`, returning `(values 'fb p)` early if it passes `limit`. */
// local
/** @param {string} src @param {bigint} i @param {bigint} n @param {bigint} limit @param {bigint} depth */
function xafRawSkipBalancedLim(src, i, n, limit, depth) {
  if ((i >= n)) {
    return [null, n];
  } else {
    const c0 = al_at(src, i);
    const p = (((c0 === 41n) || (c0 === 40n)) ? i : ((c0 === 32n) ? (() => {
      const j = al_wrap((i + 1n));
      if (((j < n) &&
        al_truthy((() => {
          const c1 = al_at(src, j);
          return (al_bool((c1 > 32n)) && al_bool((!(c1 === 59n))));
        })()))) {
        return j;
      } else {
        return xafRawSkipWs(src, j, n);
      }
    })() : (((c0 > 32n) && (!(c0 === 59n))) ? i : xafRawSkipWs(src, i, n))));
    if ((p >= n)) {
      return [null, n];
    } else if ((p > limit)) {
      return [sym("fb"), p];
    } else {
      const c = al_at(src, p);
      if ((c === 41n)) {
        if ((depth <= 1n)) {
          return [true, al_wrap((p + 1n))];
        } else {
          return xafRawSkipBalancedLim(src, al_wrap((p + 1n)), n, limit, al_wrap((depth - 1n)));
        }
      } else if ((c === 40n)) {
        return xafRawSkipBalancedLim(src, al_wrap((p + 1n)), n, limit, al_wrap((depth + 1n)));
      } else if (((c === 35n) && (al_wrap((p + 1n)) < n) && (al_at(src, al_wrap((p + 1n))) === 40n))) {
        return xafRawSkipBalancedLim(src, al_wrap((p + 2n)), n, limit, al_wrap((depth + 1n)));
      } else if (((c === 34n) || (c === 124n))) {
        const [ok, endPos, _ls] = xafSkipLitLoop(src, al_wrap((p + 1n)), n, c, -1n);
        if ((ok === null)) {
          return [null, n];
        } else {
          return xafRawSkipBalancedLim(src, endPos, n, limit, depth);
        }
      } else if (((c === 39n) || (c === 96n))) {
        return xafRawSkipBalancedLim(src, al_wrap((p + 1n)), n, limit, depth);
      } else if ((c === 44n)) {
        const step = (((al_wrap((p + 1n)) < n) && (al_at(src, al_wrap((p + 1n))) === 64n)) ? 2n : 1n);
        return xafRawSkipBalancedLim(src, al_wrap((p + step)), n, limit, depth);
      } else {
        const end = bytesScanAtom(src, p);
        return xafRawSkipBalancedLim(src, ((end <= p) ? al_wrap((p + 1n)) : end), n, limit, depth);
      }
    }
  }
}

/** Skip a balanced S-expression starting with `depth >= 1` after `(` or `#(`, returning `(values ok next-pos)` without CST allocation. */
// local
/** @param {string} src @param {bigint} i @param {bigint} n @param {bigint} depth */
function xafRawSkipBalanced(src, i, n, depth) {
  if ((i >= n)) {
    return [null, n];
  } else {
    const c0 = al_at(src, i);
    const p = (((c0 === 41n) || (c0 === 40n)) ? i : ((c0 === 32n) ? (() => {
      const j = al_wrap((i + 1n));
      if (((j < n) &&
        al_truthy((() => {
          const c1 = al_at(src, j);
          return (al_bool((c1 > 32n)) && al_bool((!(c1 === 59n))));
        })()))) {
        return j;
      } else {
        return xafRawSkipWs(src, j, n);
      }
    })() : (((c0 > 32n) && (!(c0 === 59n))) ? i : xafRawSkipWs(src, i, n))));
    if ((p >= n)) {
      return [null, n];
    } else {
      const c = al_at(src, p);
      if ((c === 41n)) {
        if ((depth <= 1n)) {
          return [true, al_wrap((p + 1n))];
        } else {
          return xafRawSkipBalanced(src, al_wrap((p + 1n)), n, al_wrap((depth - 1n)));
        }
      } else if ((c === 40n)) {
        return xafRawSkipBalanced(src, al_wrap((p + 1n)), n, al_wrap((depth + 1n)));
      } else if (((c === 35n) && (al_wrap((p + 1n)) < n) && (al_at(src, al_wrap((p + 1n))) === 40n))) {
        return xafRawSkipBalanced(src, al_wrap((p + 2n)), n, al_wrap((depth + 1n)));
      } else if (((c === 34n) || (c === 124n))) {
        const [ok, endPos, _ls] = xafSkipLitLoop(src, al_wrap((p + 1n)), n, c, -1n);
        if ((ok === null)) {
          return [null, n];
        } else {
          return xafRawSkipBalanced(src, endPos, n, depth);
        }
      } else if (((c === 39n) || (c === 96n))) {
        return xafRawSkipBalanced(src, al_wrap((p + 1n)), n, depth);
      } else if ((c === 44n)) {
        const step = (((al_wrap((p + 1n)) < n) && (al_at(src, al_wrap((p + 1n))) === 64n)) ? 2n : 1n);
        return xafRawSkipBalanced(src, al_wrap((p + step)), n, depth);
      } else {
        const end = bytesScanAtom(src, p);
        return xafRawSkipBalanced(src, ((end <= p) ? al_wrap((p + 1n)) : end), n, depth);
      }
    }
  }
}

/** Skip one single raw datum (used for quoted forms that `xaf-items-have-uq-or-imp-loop` does not descend into). */
// local
/** @param {string} src @param {bigint} i @param {bigint} n */
function xafRawSkipDatum(src, i, n) {
  const p = xafRawSkipWs(src, i, n);
  if ((p >= n)) {
    return [null, n];
  } else {
    const c = al_at(src, p);
    if ((c === 41n)) {
      return [null, p];
    } else if ((c === 40n)) {
      return xafRawSkipBalanced(src, al_wrap((p + 1n)), n, 1n);
    } else if (((c === 35n) && (al_wrap((p + 1n)) < n) && (al_at(src, al_wrap((p + 1n))) === 40n))) {
      return xafRawSkipBalanced(src, al_wrap((p + 2n)), n, 1n);
    } else if (((c === 34n) || (c === 124n))) {
      const [ok, endPos, _ls] = xafSkipLitLoop(src, al_wrap((p + 1n)), n, c, -1n);
      if ((ok === null)) {
        return [null, n];
      } else {
        return [true, endPos];
      }
    } else if (((c === 39n) || (c === 96n))) {
      return xafRawSkipDatum(src, al_wrap((p + 1n)), n);
    } else if ((c === 44n)) {
      const step = (((al_wrap((p + 1n)) < n) && (al_at(src, al_wrap((p + 1n))) === 64n)) ? 2n : 1n);
      return xafRawSkipDatum(src, al_wrap((p + step)), n);
    } else {
      const end = bytesScanAtom(src, p);
      return [true, ((end <= p) ? al_wrap((p + 1n)) : end)];
    }
  }
}

/** Scan a balanced list body (`depth >= 1`) without building CST nodes, tracking whether any unquoted `(import ...)` or non-cap `!Type` appears. */
// local
/** @param {string} src @param {bigint} i @param {bigint} n @param {bigint} depth @param {boolean} atHead @param {boolean} hasUq */
function xafScanUqAndSkip(src, i, n, depth, atHead, hasUq) {
  const p = xafRawSkipWs(src, i, n);
  if ((p >= n)) {
    return [null, n, hasUq];
  } else {
    const c = al_at(src, p);
    if ((c === 41n)) {
      if ((depth <= 1n)) {
        return [true, al_wrap((p + 1n)), hasUq];
      } else {
        return xafScanUqAndSkip(src, al_wrap((p + 1n)), n, al_wrap((depth - 1n)), null, hasUq);
      }
    } else if ((c === 40n)) {
      if (al_truthy(hasUq)) {
        const [ok, end] = xafRawSkipBalanced(src, al_wrap((p + 1n)), n, al_wrap((depth + 1n)));
        return [ok, end, true];
      } else {
        return xafScanUqAndSkip(src, al_wrap((p + 1n)), n, al_wrap((depth + 1n)), true, null);
      }
    } else if (((c === 35n) && (al_wrap((p + 1n)) < n) && (al_at(src, al_wrap((p + 1n))) === 40n))) {
      const [ok, end] = xafRawSkipBalanced(src, al_wrap((p + 2n)), n, 1n);
      if ((ok === null)) {
        return [null, n, hasUq];
      } else {
        return xafScanUqAndSkip(src, end, n, depth, null, hasUq);
      }
    } else if (((c === 39n) || (c === 96n) || (c === 44n))) {
      const step = (((c === 44n) && (al_wrap((p + 1n)) < n) && (al_at(src, al_wrap((p + 1n))) === 64n)) ? 2n : 1n);
      const [ok, end] = xafRawSkipDatum(src, al_wrap((p + step)), n);
      if ((ok === null)) {
        return [null, n, hasUq];
      } else {
        return xafScanUqAndSkip(src, end, n, depth, null, hasUq);
      }
    } else if ((c === 34n)) {
      const [ok, end, _ls] = xafSkipLitLoop(src, al_wrap((p + 1n)), n, 34n, -1n);
      if ((ok === null)) {
        return [null, n, hasUq];
      } else {
        return xafScanUqAndSkip(src, end, n, depth, null, hasUq);
      }
    } else if ((c === 124n)) {
      const [ok, end, _ls] = xafSkipLitLoop(src, al_wrap((p + 1n)), n, 124n, -1n);
      if ((ok === null)) {
        return [null, n, hasUq];
      } else {
        const nuq = (
          al_truthy(hasUq)
            ? true
            : (() => {
              const low = xafBarLow(al_sub(src, p, end));
              return al_or(
                (al_truthy(atHead) ? al_equal(low, "import") : null),
                () => (
                  al_bool((al_len(low) > 1n)) &&
                  (al_bool((al_at(low, 0n) === 33n)) && al_bool((!al_truthy(xafCapSymP(low)))))
                )
              );
            })()
        );
        if (al_truthy(nuq)) {
          const [ok2, end2] = xafRawSkipBalanced(src, end, n, depth);
          return [ok2, end2, true];
        } else {
          return xafScanUqAndSkip(src, end, n, depth, null, null);
        }
      }
    } else {
      const end = bytesScanAtom(src, p);
      const nuq = (al_truthy(hasUq) ? true : (((c === 33n) && (al_wrap((end - p)) > 1n)) ? al_bool((!(al_truthy(xafCapSymP(stringDowncase(al_sub(src, p, end))))))) : ((al_truthy(atHead) && (al_wrap((end - p)) === 6n) && ((c === 105n) || (c === 73n))) ? al_equal(stringDowncase(al_sub(src, p, end)), "import") : null)));
      if (al_truthy(nuq)) {
        const [ok2, end2] = xafRawSkipBalanced(src, end, n, depth);
        return [ok2, end2, true];
      } else {
        return xafScanUqAndSkip(src, end, n, depth, null, null);
      }
    }
  }
}

/** Extract the lowercased function name (second token or `(name ...)` head) from a raw `(def* ...)` header. */
// local
/** @param {string} src @param {bigint} i @param {bigint} n @returns {unknown} */
function xafRawPeekDefunName(src, i, n) {
  const p0 = xafRawSkipWs(src, i, n);
  if ((p0 >= n)) {
    return null;
  } else {
    const c0 = al_at(src, p0);
    const p = ((c0 === 40n) ? xafRawSkipWs(src, al_wrap((p0 + 1n)), n) : p0);
    if ((p >= n)) {
      return null;
    } else {
      const c = al_at(src, p);
      if (((c === 40n) || (c === 41n) || (c === 34n) || (c === 39n) || (c === 96n) || (c === 44n))) {
        return null;
      } else if ((c === 124n)) {
        const [ok, end, _ls] = xafSkipLitLoop(src, al_wrap((p + 1n)), n, 124n, -1n);
        if (al_truthy(ok)) {
          return xafBarLow(al_sub(src, p, end));
        } else {
          return null;
        }
      } else {
        const end = bytesScanAtom(src, p);
        const raw = al_sub(src, p, end);
        if (((c <= 57n) && ((c >= 48n) || (c === 45n) || (c === 43n)) && al_truthy(xafAtomIsNumP(raw)))) {
          return null;
        } else {
          return stringDowncase(raw);
        }
      }
    }
  }
}

/** Confirm a raw `has-uq` hit on one top-level form at offset `p` via exact CST `xaf-items-have-uq-or-imp-loop` inside an arena. */
// local
/** @param {string} src @param {bigint} p @param {bigint} n @returns {string} */
function xafStreamConfirmUq(src, p, n) {
  {
    // with-arena
    const [st, it, _end, _ls] = xafParseOneLoop(src, p, n, 0n, null, null, null);
    if ((!(al_eq(st, sym("ok"))))) {
      return sym("err");
    } else if (al_truthy(xafItemsHaveUqOrImpLoop([it], null))) {
      return sym("yes");
    } else {
      return sym("no");
    }
  }
}

/** Preserve declarations for scope analysis instead of skipping them as raw data. */
// local
/** @param {string} src @param {bigint} pos @param {bigint} n @param {readonly (readonly unknown[])[]} decls @param {ReadonlyMap<unknown, unknown>} ldefs @param {boolean} hasUq */
function xafPrescanDecl(src, pos, n, decls, ldefs, hasUq) {
  const [st, item, end, _ls] = xafParseOneLoop(src, pos, n, 0n, null, null, null);
  if (al_eq(st, sym("ok"))) {
    return xafStreamPrescan(src, end, n, cons(item, decls), ldefs, hasUq);
  } else {
    return [sym("err"), null, ldefs, hasUq];
  }
}

/** Skip a non-declaration list, confirming the first suspected unique type or import against exact CST syntax. */
// local
/** @param {string} src @param {bigint} start @param {bigint} body @param {bigint} n @param {readonly (readonly unknown[])[]} decls @param {ReadonlyMap<unknown, unknown>} ldefs @param {boolean} hasUq @param {boolean} scanUq */
function xafPrescanListBody(src, start, body, n, decls, ldefs, hasUq, scanUq) {
  if (al_truthy(scanUq)) {
    const [ok, end] = xafRawSkipBalanced(src, body, n, 1n);
    if ((ok === null)) {
      return [sym("err"), null, ldefs, hasUq];
    } else if ((!al_truthy(hasUq))) {
      const cf = xafStreamConfirmUq(src, start, n);
      if (al_eq(cf, sym("err"))) {
        return [sym("err"), null, ldefs, hasUq];
      } else {
        return xafStreamPrescan(src, end, n, decls, ldefs, al_eq(cf, sym("yes")));
      }
    } else {
      return xafStreamPrescan(src, end, n, decls, ldefs, true);
    }
  } else {
    const [ok, end, foundUq] = xafScanUqAndSkip(src, body, n, 1n, null, null);
    if ((ok === null)) {
      return [sym("err"), null, ldefs, hasUq];
    } else if (((!al_truthy(hasUq)) && al_truthy(foundUq))) {
      const cf = xafStreamConfirmUq(src, start, n);
      if (al_eq(cf, sym("err"))) {
        return [sym("err"), null, ldefs, hasUq];
      } else {
        return xafStreamPrescan(src, end, n, decls, ldefs, al_eq(cf, sym("yes")));
      }
    } else {
      return xafStreamPrescan(src, end, n, decls, ldefs, hasUq);
    }
  }
}

/** Pass 1 of streaming formatter: scan top-level forms collecting declaration CST items, local def names, and `!Type`/`import` presence. */
// local
/** @param {string} src @param {bigint} i @param {bigint} n @param {readonly (readonly unknown[])[]} decls @param {ReadonlyMap<unknown, unknown>} ldefs @param {boolean} hasUq */
function xafStreamPrescan(src, i, n, decls, ldefs, hasUq) {
  const p = xafRawSkipWs(src, i, n);
  if ((p >= n)) {
    return [sym("ok"), reverse(decls), ldefs, hasUq];
  } else {
    const c = al_at(src, p);
    if ((c === 41n)) {
      return [sym("err"), null, ldefs, hasUq];
    } else if (((c === 39n) || (c === 96n) || (c === 44n))) {
      const step = (((c === 44n) && (al_wrap((p + 1n)) < n) && (al_at(src, al_wrap((p + 1n))) === 64n)) ? 2n : 1n);
      const [ok, end] = xafRawSkipDatum(src, al_wrap((p + step)), n);
      if ((ok === null)) {
        return [sym("err"), null, ldefs, hasUq];
      } else {
        return xafStreamPrescan(src, end, n, decls, ldefs, hasUq);
      }
    } else if (((c === 35n) && (al_wrap((p + 1n)) < n) && (al_at(src, al_wrap((p + 1n))) === 40n))) {
      const [ok, end] = xafRawSkipBalanced(src, al_wrap((p + 2n)), n, 1n);
      if ((ok === null)) {
        return [sym("err"), null, ldefs, hasUq];
      } else {
        return xafStreamPrescan(src, end, n, decls, ldefs, hasUq);
      }
    } else if ((c === 34n)) {
      const [ok, end, _ls] = xafSkipLitLoop(src, al_wrap((p + 1n)), n, 34n, -1n);
      if ((ok === null)) {
        return [sym("err"), null, ldefs, hasUq];
      } else {
        return xafStreamPrescan(src, end, n, decls, ldefs, hasUq);
      }
    } else if ((c === 124n)) {
      const [ok, end, _ls] = xafSkipLitLoop(src, al_wrap((p + 1n)), n, 124n, -1n);
      if ((ok === null)) {
        return [sym("err"), null, ldefs, hasUq];
      } else {
        const nuq = (
          al_truthy(hasUq)
            ? hasUq
            : (() => {
              const low = xafBarLow(al_sub(src, p, end));
              return (
                al_bool((al_len(low) > 1n)) &&
                (al_bool((al_at(low, 0n) === 33n)) && al_bool((!al_truthy(xafCapSymP(low)))))
              );
            })()
        );
        return xafStreamPrescan(src, end, n, decls, ldefs, nuq);
      }
    } else if ((c === 40n)) {
      const hp = xafRawSkipWs(src, al_wrap((p + 1n)), n);
      if ((hp >= n)) {
        return [sym("err"), null, ldefs, hasUq];
      } else {
        const hc = al_at(src, hp);
        if ((hc === 41n)) {
          return xafStreamPrescan(src, al_wrap((hp + 1n)), n, decls, ldefs, hasUq);
        } else if ((hc === 124n)) {
          return xafPrescanDecl(src, p, n, decls, ldefs, hasUq);
        } else if (((hc === 40n) ||
          (hc === 34n) ||
          (hc === 39n) ||
          (hc === 96n) ||
          (hc === 44n) ||
          ((hc === 35n) && (al_wrap((hp + 1n)) < n) && (al_at(src, al_wrap((hp + 1n))) === 40n)))) {
          return xafPrescanListBody(src, p, hp, n, decls, ldefs, hasUq, hasUq);
        } else {
          const hend = bytesScanAtom(src, hp);
          const hlen = al_wrap((hend - hp));
          const hn = stringDowncase(al_sub(src, hp, hend));
          if (al_equal(hn, "module")) {
            const [ok, end] = xafRawSkipBalancedLim(src, hend, n, al_wrap((p + (n >> 2n))), 1n);
            if ((ok === null)) {
              return [sym("err"), null, ldefs, hasUq];
            } else if ((al_eq(ok, sym("fb")) || (al_wrap((al_wrap((end - p)) * 4n)) > n))) {
              return [sym("fallback"), null, ldefs, hasUq];
            } else {
              return xafPrescanDecl(src, p, n, decls, ldefs, hasUq);
            }
          } else if ((al_equal(hn, "defmacro") ||
            al_equal(hn, "import") ||
            al_equal(hn, "type") ||
            al_equal(hn, "struct") ||
            al_equal(hn, "defstruct") ||
            al_equal(hn, "data") ||
            al_equal(hn, "newtype") ||
            al_equal(hn, "trait") ||
            al_equal(hn, "impl"))) {
            return xafPrescanDecl(src, p, n, decls, ldefs, hasUq);
          } else if (al_truthy(xafDefunHeadP(hn))) {
            const hp2 = xafRawSkipWs(src, hend, n);
            const polyHdr = (al_bool((hp2 < n)) && al_bool((al_at(src, hp2) === 40n)));
            const fn = xafRawPeekDefunName(src, hend, n);
            const ldefs2 = ((fn === null) ? ldefs : mapPut(ldefs, fn, true));
            if (al_truthy(polyHdr)) {
              return xafPrescanDecl(src, p, n, decls, ldefs2, hasUq);
            } else {
              return xafPrescanListBody(src, p, hend, n, decls, ldefs2, hasUq, hasUq);
            }
          } else {
            const nuq0 = (
              al_truthy(hasUq)
                ? hasUq
                : (al_bool((hc === 33n)) && (al_bool((hlen > 1n)) && al_bool((!al_truthy(xafCapSymP(hn))))))
            );
            return xafPrescanListBody(src, p, hend, n, decls, ldefs, hasUq, nuq0);
          }
        }
      }
    } else {
      const end = bytesScanAtom(src, p);
      const nuq = (
        al_truthy(hasUq)
          ? hasUq
          : (
            al_bool((c === 33n)) &&
            (
              al_bool((al_wrap((end - p)) > 1n)) &&
              al_bool((!(al_truthy(xafCapSymP(stringDowncase(al_sub(src, p, end)))))))
            )
          )
      );
      return xafStreamPrescan(src, end, n, decls, ldefs, nuq);
    }
  }
}

/** Pass 2 of streaming formatter: parse, check structural indentation (when `chk-ind`), and check flattening one top-level form at a time inside its own arena. */
// local
/** @param {string} src @param {bigint} pos @param {bigint} n @param {bigint} ls @param {ReadonlyMap<unknown, unknown>} b0 @param {readonly unknown[]} flags @param {boolean} chkInd @returns {string} */
function xafStreamCheckLoop(src, pos, n, ls, b0, flags, chkInd) {
  const step = (() => {
    const [st, it, nextPos, nextLs] = xafParseOneLoop(src, pos, n, ls, null, null, null);
    if (al_eq(st, sym("eof"))) {
      if ((al_truthy(chkInd) && (!(xafIndGapEdits(src, pos, n, 0n, 0n, null) === null)))) {
        return [sym("changed"), nextPos, nextLs];
      } else {
        return [sym("eof"), nextPos, nextLs];
      }
    } else if (al_eq(st, sym("err"))) {
      return [sym("err"), 0n, 0n];
    } else {
      const nd = xafItemNode(it);
      if ((al_truthy(chkInd) &&
        ((!(xafIndGapEdits(src, pos, xafNodeStart(nd), 0n, 0n, null) === null)) ||
          (!(xafIndTopEdits(src, nd) === null))))) {
        return [sym("changed"), nextPos, nextLs];
      } else if (al_truthy(xafNodeDepthGtP(nd, 2048n))) {
        return [sym("ok"), nextPos, nextLs];
      } else if (al_equal(xafListHeadLow(nd), "type")) {
        const [chg, _nd2] = xafXformTypeDeclNode(nd, b0, flags);
        return [(al_truthy(chg) ? sym("changed") : sym("ok")), nextPos, nextLs];
      } else {
        const [chg, _nd2] = xafXformNode(nd, b0, flags);
        return [(al_truthy(chg) ? sym("changed") : sym("ok")), nextPos, nextLs];
      }
    }
  })();
  const st = al_at(step, 0n);
  if (al_eq(st, sym("ok"))) {
    return xafStreamCheckLoop(src, al_at(step, 1n), n, al_at(step, 2n), b0, flags, chkInd);
  } else if (al_eq(st, sym("eof"))) {
    return sym("clean");
  } else if (al_eq(st, sym("changed"))) {
    return sym("changed");
  } else {
    return sym("err");
  }
}

/** Format already-parsed CST items (building scope tables, transforming, emitting, and checking rewritten output). */
// local
/** @param {string} src @param {readonly unknown[]} flags */
function xafFormatParsed(src, flags, items, trail) {
  const sbPfx = al_sub(src, 0n, xafShebangEnd(src));
  const hasUq = xafItemsHaveUqOrImpLoop(items, null);
  const initB0 = mapPut(new Map(), "__xaf_src__", src);
  const initB = (al_truthy(hasUq) ? mapPut(initB0, "__xaf_uq_file__", true) : initB0);
  const [b0, mmods, mexports] = xafCollectMacrosWithMods(items, initB);
  if (al_truthy(al_vec_get_or(flags, 4n, null))) {
    const fctx0 = xafBuildFoldCtxInit(items, null, null);
    const aconf = xafCollectAliasConflicts(items, mmods, new Map());
    const tim = xafCollectTraitImplDefs(items, new Map());
    const b0t = ((al_len(tim) === 0n) ? b0 : mapPut(b0, "__xaf_tim_defs__", tim));
    const b1 = mapPut(mapPut(mapPut(mapPut(b0t, "__xaf_mmods__", mmods), "__xaf_mexports__", mexports), "__xaf_file_topdefs__", al_at(fctx0, 2n)), "__xaf_fold_ctx__", fctx0);
    const [chg, items2] = xafXformScopeItems(items, b1, flags, mmods, mexports, aconf, null, null);
    if ((!al_truthy(chg))) {
      return [true, null, src];
    } else {
      return xafEmitChecked(src, sbPfx, items2, trail);
    }
  } else {
    const [chg, items2] = xafXformDeclItems(items, b0, flags, null, null);
    if ((!al_truthy(chg))) {
      return [true, null, src];
    } else {
      return xafEmitChecked(src, sbPfx, items2, trail);
    }
  }
}

/**
 * Re-run formatting up to `rem` times on rewritten output so any Wave-T12 type shifted past 88 cols
 * by an outer rewrite (such as `let` -> `let*`) wraps in the same call and guarantees fixed-point idempotence.
 */
// local
/** @param {string} orig @param {string} cur @param {readonly unknown[]} flags @param {bigint} rem */
function xafStabilizeOut(orig, cur, flags, rem) {
  if (((rem <= 0n) || al_truthy(al_vec_get_or(flags, 5n, null)))) {
    return [true, al_bool((!(al_equal(orig, cur)))), cur];
  } else {
    const res = (() => {
      const [ok, items, trail] = xafParseCst(cur);
      if ((ok === null)) {
        return [sym("err"), items, null];
      } else {
        const [fok, chg, out] = xafFormatParsed(cur, flags, items, trail);
        return [fok, chg, out];
      }
    })();
    if ((al_eq(al_at(res, 0n), sym("err")) || (al_at(res, 0n) === null))) {
      return [null, al_at(res, 1n), null];
    } else if ((al_at(res, 1n) === null)) {
      return [true, al_bool((!(al_equal(orig, cur)))), cur];
    } else {
      return xafStabilizeOut(orig, al_at(res, 2n), flags, al_wrap((rem - 1n)));
    }
  }
}

/** Run full-file CST formatting inside an arena, deferring `xaf-ref-parse` to syntax-error fallback and rewritten-output validation. */
// local
/** @param {string} src @param {readonly unknown[]} flags */
function xafFormatFull(src, flags) {
  const res = (() => {
    const [ok, items, trail] = xafParseCst(src);
    if ((ok === null)) {
      return [sym("parse-err"), items, null];
    } else {
      const [fok, chg, out] = xafFormatParsed(src, flags, items, trail);
      return [fok, chg, out];
    }
  })();
  if (al_eq(al_at(res, 0n), sym("parse-err"))) {
    const ref = xafRefParse(src);
    if (al_truthy(head(ref))) {
      return [null, ("internal reader disagreement (parse-lisp accepts this source): " + al_at(res, 1n)), null];
    } else {
      return [null, tail(ref), null];
    }
  } else if ((al_truthy(al_at(res, 0n)) && al_truthy(al_at(res, 1n)))) {
    return xafStabilizeOut(src, al_at(res, 2n), flags, 3n);
  } else {
    return [al_at(res, 0n), al_at(res, 1n), al_at(res, 2n)];
  }
}

/** Verify rewritten output still parses and preserves the exact byte-0 shebang prefix (fail closed). */
/** @param {string} sbPfx @param {string} out */
function xafCheckedOut(sbPfx, out) {
  const chk = xafRefParse(out);
  const outSb = al_sub(out, 0n, xafShebangEnd(out));
  if ((head(chk) === null)) {
    return [null, ("internal error: rewritten output does not parse: " + tail(chk)), null];
  } else if ((!(al_equal(outSb, sbPfx)))) {
    return [null, "internal error: rewritten output altered byte-0 shebang prefix", null];
  } else {
    return [true, true, out];
  }
}

/** Leading horizontal whitespace bytes (space, tab, CR) that indentation replaces. */
// local
/** @param {bigint} c @returns {boolean} */
function xafIndHwsP(c) {
  return (al_bool((c === 32n)) || (al_bool((c === 9n)) || al_bool((c === 13n))));
}

/** True when only horizontal whitespace separates offset `pos` from the start of its line. */
// local
/** @param {string} src @param {bigint} pos @returns {boolean} */
function xafIndLeadP(src, pos) {
  if ((pos <= 0n)) {
    return true;
  } else if ((al_at(src, al_wrap((pos - 1n))) === 10n)) {
    return true;
  } else if (al_truthy(xafIndHwsP(al_at(src, al_wrap((pos - 1n)))))) {
    return xafIndLeadP(src, al_wrap((pos - 1n)));
  } else {
    return null;
  }
}

/** First offset in [i, end) that is not horizontal whitespace, or `end`. */
// local
/** @param {string} src @param {bigint} i @param {bigint} end @returns {bigint} */
function xafIndSkipHws(src, i, end) {
  if (((i < end) && al_truthy(xafIndHwsP(al_at(src, i))))) {
    return xafIndSkipHws(src, al_wrap((i + 1n)), end);
  } else {
    return i;
  }
}

/** Return column of `pos` when only horizontal whitespace precedes it on its line, or -1 otherwise. */
// local
/** @param {string} src @param {bigint} i @param {bigint} pos @returns {bigint} */
function xafIndLeadColLoop(src, i, pos) {
  if ((i <= 0n)) {
    return pos;
  } else if ((al_at(src, al_wrap((i - 1n))) === 10n)) {
    return al_wrap((pos - i));
  } else if (al_truthy(xafIndHwsP(al_at(src, al_wrap((i - 1n)))))) {
    return xafIndLeadColLoop(src, al_wrap((i - 1n)), pos);
  } else {
    return -1n;
  }
}

/**
 * Shift spans for the line-leading `;` comments in the gap [i, end) between items: each moves to `target` unless the
 * shift `pd` of the enclosing span already puts it there. Uses bounded SIMD scan to skip comment-free gaps immediately.
 */
// local
/** @param {string} src @param {bigint} i @param {bigint} end @param {bigint} target @param {bigint} pd @param {readonly (readonly unknown[])[]} acc @returns {readonly (readonly unknown[])[]} */
function xafIndGapEdits(src, i, end, target, pd, acc) {
  const p = bytesFindByteIn(src, i, end, 59n);
  if ((p < 0n)) {
    if ((acc === null)) {
      return null;
    } else {
      return reverse(acc);
    }
  } else {
    const nl = bytesFindByteIn(src, p, end, 10n);
    const eol = ((nl < 0n) ? end : nl);
    const col = xafIndLeadColLoop(src, p, p);
    const delta = al_wrap((target - col));
    const rec = (al_bool((col >= 0n)) && al_bool((!(delta === pd))));
    return xafIndGapEdits(src, eol, end, target, pd, (al_truthy(rec) ? cons([p, eol, delta], acc) : acc));
  }
}

/**
 * Shift spans for the body items of a module (`mod-p`) or definition and the comments around them, in source order:
 * each line-leading item goes to `target` unless the enclosing shift `pd` already puts it there, and a module's
 * definitions recurse with their own shift. `prev` ends the preceding item; `close` is the closing paren.
 */
// local
/** @param {string} src @param {bigint} prev @param {bigint} close @param {bigint} target @param {bigint} pd @param {boolean} modP @param {readonly (readonly unknown[])[]} acc @returns {readonly (readonly unknown[])[]} */
function xafIndItemsLoop(src, items, prev, close, target, pd, modP, acc) {
  if ((items === null)) {
    return xafRevAppend(acc, xafIndGapEdits(src, prev, close, target, pd, null));
  } else {
    const nd = xafItemNode(head(items));
    const st = xafNodeStart(nd);
    const cm = xafIndGapEdits(src, prev, st, target, pd, null);
    const lead = xafIndLeadP(src, st);
    const delta = al_wrap((target - xafNodeCol(nd)));
    const own = ((al_truthy(lead) && (!(delta === pd))) ? [[st, xafNodeEnd(nd), delta]] : null);
    const inner = ((al_truthy(lead) && al_truthy(modP)) ? xafIndBodyEdits(src, nd, target, delta, null) : null);
    return xafIndItemsLoop(src, tail(items), xafNodeEnd(nd), close, target, pd, modP, xafRevAppend(xafAppend(own, inner), xafRevAppend(cm, acc)));
  }
}

/**
 * Shift spans for the body of a definition, or of a `(module ...)` when `top-p`, whose head now starts at column
 * `ncol` after its own lines moved by `pd`; any other form yields none.
 */
// local
/** @param {string} src @param {readonly unknown[]} nd @param {bigint} ncol @param {bigint} pd @param {boolean} topP @returns {readonly (readonly unknown[])[]} */
function xafIndBodyEdits(src, nd, ncol, pd, topP) {
  const hn = xafListHeadLow(nd);
  const items = ((hn === null) ? null : al_at(nd, 1n));
  const close = al_wrap((xafNodeEnd(nd) - 1n));
  if (((items === null) || (tail(items) === null) || (tail(tail(items)) === null))) {
    return null;
  } else if (al_equal(hn, "module")) {
    if (al_truthy(topP)) {
      return xafIndItemsLoop(src, tail(tail(items)), xafNodeEnd(xafItemNode(head(tail(items)))), close, al_wrap((ncol + 2n)), pd, true, null);
    } else {
      return null;
    }
  } else if ((al_truthy(xafDefunHeadP(hn)) || al_equal(hn, "defmacro"))) {
    const params = head(tail(tail(items)));
    const rest = tail(tail(tail(items)));
    const [hdr, body] = (al_equal(hn, "defmacro") ? [null, rest] : xafSkipDefunHeader(rest));
    const lastHdr = ((hdr === null) ? params : head(reverse(hdr)));
    return xafIndItemsLoop(src, body, xafNodeEnd(xafItemNode(lastHdr)), close, al_wrap((ncol + 2n)), pd, null, null);
  } else {
    return null;
  }
}

/**
 * Shift spans for one top-level item that starts its line: the item moves to column 0, then its body is checked. An
 * atom on the first line that starts with `#!` stays put, since at byte 0 it would become a shebang.
 */
// local
/** @param {string} src @param {readonly unknown[]} nd @returns {readonly (readonly unknown[])[]} */
function xafIndTopEdits(src, nd) {
  const st = xafNodeStart(nd);
  const col = xafNodeCol(nd);
  if (((!(al_truthy(xafIndLeadP(src, st)))) ||
    ((st === col) &&
      (al_wrap((st + 1n)) < al_len(src)) &&
      (al_at(src, st) === 35n) &&
      (al_at(src, al_wrap((st + 1n))) === 33n)))) {
    return null;
  } else {
    return xafAppend(
      ((col === 0n) ? null : [[st, xafNodeEnd(nd), al_wrap((0n - col))]]),
      xafIndBodyEdits(src, nd, 0n, al_wrap((0n - col)), true)
    );
  }
}

/** Record `delta` for every line that starts in [ls, end). */
// local
/** @param {string} src @param {bigint} ls @param {bigint} end @param {bigint} delta @param {ReadonlyMap<bigint, bigint>} m @returns {ReadonlyMap<bigint, bigint>} */
function xafIndMarkLines(src, ls, end, delta, m) {
  if ((ls >= end)) {
    return m;
  } else {
    const nl = bytesFindByte(src, ls, 10n);
    if ((nl < 0n)) {
      return mapPut(m, ls, delta);
    } else {
      return xafIndMarkLines(src, al_wrap((nl + 1n)), end, delta, mapPut(m, ls, delta));
    }
  }
}

/** Fold shift spans (outer before inner, so a nested span wins) into a map from line start offset to delta. */
// local
/** @param {string} src @param {readonly (readonly unknown[])[]} spans @param {ReadonlyMap<bigint, bigint>} m @returns {ReadonlyMap<bigint, bigint>} */
function xafIndLineMap(src, spans, m) {
  if ((spans === null)) {
    return m;
  } else {
    const sp = head(spans);
    return xafIndLineMap(src, tail(spans), xafIndMarkLines(src, al_wrap((xafFindLastNl(src, al_wrap((al_at(sp, 0n) - 1n))) + 1n)), al_at(sp, 1n), al_at(sp, 2n), m));
  }
}

/**
 * Collect the line deltas of every top-level form and comment, parsing one form at a time inside its own arena so
 * large files never hold a whole CST; the symbol err on a reader error.
 */
// local
/** @param {string} src @param {bigint} pos @param {bigint} n @param {bigint} ls @param {ReadonlyMap<bigint, bigint>} m @returns {unknown} */
function xafIndScanLoop(src, pos, n, ls, m) {
  const step = (() => {
    const [st, it, nextPos, nextLs] = xafParseOneLoop(src, pos, n, ls, null, null, null);
    if (al_eq(st, sym("eof"))) {
      return [sym("eof"), xafIndGapEdits(src, pos, n, 0n, 0n, null), 0n, 0n];
    } else if (al_eq(st, sym("err"))) {
      return [sym("err"), null, 0n, 0n];
    } else {
      const nd = xafItemNode(it);
      return [
        sym("ok"),
        xafAppend(xafIndGapEdits(src, pos, xafNodeStart(nd), 0n, 0n, null), xafIndTopEdits(src, nd)),
        nextPos,
        nextLs
      ];
    }
  })();
  if (al_eq(al_at(step, 0n), sym("err"))) {
    return sym("err");
  } else if (al_eq(al_at(step, 0n), sym("eof"))) {
    return xafIndLineMap(src, al_at(step, 1n), m);
  } else {
    return xafIndScanLoop(src, al_at(step, 2n), n, al_at(step, 3n), xafIndLineMap(src, al_at(step, 1n), m));
  }
}

/**
 * Rewrite the leading whitespace of each line in `m` by its delta (clamped at column 0). Lines that start inside a
 * multi-line string or |symbol| literal and whitespace-only lines stay byte-identical.
 */
// local
/** @param {string} src @param {bigint} i @param {bigint} n @param {ReadonlyMap<bigint, bigint>} m @param {XafStrlist} acc @returns {string} */
function xafIndApplyLoop(src, i, n, m, instr, acc) {
  if ((i >= n)) {
    return bytesConcat(reverse(acc));
  } else {
    const nl = bytesFindByte(src, i, 10n);
    const lend = ((nl < 0n) ? n : nl);
    const nxt = ((nl < 0n) ? n : al_wrap((nl + 1n)));
    const instr2 = xafScanMode(src, i, lend, instr, null);
    const d = (al_truthy(xafLitP(instr)) ? 0n : al_map_get_or(m, i, 0n));
    const p = ((d === 0n) ? lend : xafIndSkipHws(src, i, lend));
    if ((p >= lend)) {
      return xafIndApplyLoop(src, nxt, n, m, instr2, cons(al_sub(src, i, nxt), acc));
    } else {
      const w = al_wrap((al_wrap((p - i)) + d));
      return xafIndApplyLoop(src, nxt, n, m, instr2, cons((xafSpaces(((w < 0n) ? 0n : w)) + al_sub(src, p, nxt)), acc));
    }
  }
}

/** Push element pairs of equal-length vectors `a` and `b` onto explicit structural-equality worklist `stk`. */
// local
/** @param {bigint} i @param {bigint} n */
function xafAstEqPushVec(a, b, i, n, stk) {
  if ((i >= n)) {
    return stk;
  } else {
    return xafAstEqPushVec(a, b, al_wrap((i + 1n)), n, cons(cons(al_at(a, i), al_at(b, i)), stk));
  }
}

/** Explicit-stack O(1)-call-stack structural equality over reader ASTs (pairs, vectors, atoms) so deep nesting never traps. */
// local
/** @returns {boolean} */
function xafAstEqLoop(stk) {
  if ((stk === null)) {
    return true;
  } else {
    const pr = head(stk);
    const a = head(pr);
    const b = tail(pr);
    const rem = tail(stk);
    if (al_eq(a, b)) {
      return xafAstEqLoop(rem);
    } else if ((pairp(a) && pairp(b))) {
      return xafAstEqLoop(cons(cons(head(a), head(b)), cons(cons(tail(a), tail(b)), rem)));
    } else if ((vecp(a) && vecp(b))) {
      const na = al_len(a);
      if ((!(na === al_len(b)))) {
        return null;
      } else {
        return xafAstEqLoop(xafAstEqPushVec(a, b, 0n, na, rem));
      }
    } else if ((pairp(a) || pairp(b) || vecp(a) || vecp(b))) {
      return null;
    } else {
      if (al_equal(a, b)) {
        return xafAstEqLoop(rem);
      } else {
        return null;
      }
    }
  }
}

/**
 * One-Reader backstop for Section 5c: true when the re-indented text reads to exactly the forms of the source under the
 * builtin reader (both parse, same AST), so a scanner/reader disagreement can never silently change a literal.
 */
/** @param {string} a @param {string} b @returns {boolean} */
function xafIndSameFormsP(a, b) {
  {
    // with-arena
    const ra = tryParseLisp(a);
    const rb = tryParseLisp(b);
    return (
      al_eq(al_at(ra, 0n), sym("ok"))
        ? (al_eq(al_at(rb, 0n), sym("ok")) ? xafAstEqLoop([cons(al_at(ra, 1n), al_at(rb, 1n))]) : null)
        : null
    );
  }
}

/**
 * Canonicalize structural indentation: nil when `src` already conforms (no byte would change), the symbol err when it
 * does not parse, the symbol drift when re-indenting would change what the reader sees (fail closed), else the
 * re-indented text (identical tokens, comments and literals; only line-leading whitespace changes).
 */
/** @param {string} src @returns {unknown} */
function xafIndentNormalize(src) {
  const n = al_len(src);
  const sbEnd = xafShebangEnd(src);
  const start = (((sbEnd > 0n) && (al_at(src, al_wrap((sbEnd - 1n))) === 10n)) ? al_wrap((sbEnd - 1n)) : sbEnd);
  const m = xafIndScanLoop(src, start, n, sbEnd, new Map());
  if (al_eq(m, sym("err"))) {
    return sym("err");
  } else if ((al_len(m) === 0n)) {
    return null;
  } else {
    const out = xafIndApplyLoop(src, sbEnd, n, m, null, [al_sub(src, 0n, sbEnd)]);
    if (al_equal(out, src)) {
      return null;
    } else if (al_truthy(xafIndSameFormsP(src, out))) {
      return out;
    } else {
      return sym("drift");
    }
  }
}

/** Check whether every top-level item and comment gap in already-parsed `items` already conforms to structural indentation. */
// local
/** @param {string} src @param {bigint} pos @param {bigint} n @param {readonly (readonly unknown[])[]} items @returns {boolean} */
function xafIndItemsCleanP(src, pos, n, items) {
  if ((items === null)) {
    return al_bool((xafIndGapEdits(src, pos, n, 0n, 0n, null) === null));
  } else {
    const nd = xafItemNode(head(items));
    if (((!(xafIndGapEdits(src, pos, xafNodeStart(nd), 0n, 0n, null) === null)) ||
      (!(xafIndTopEdits(src, nd) === null)))) {
      return null;
    } else {
      return xafIndItemsCleanP(src, xafNodeEnd(nd), n, tail(items));
    }
  }
}

/** Full two-phase fallback: canonicalize structural indentation, then flatten the normalized text. */
// local
/** @param {string} src @param {readonly unknown[]} flags */
function xafFormatSourceSlow(src, flags) {
  const norm = xafIndentNormalize(src);
  if (al_eq(norm, sym("drift"))) {
    return [null, "internal error: indentation normalization would change the program (scanner/reader disagreement)", null];
  } else if (((norm === null) || al_eq(norm, sym("err")))) {
    return xafFormatFlatten(src, flags);
  } else {
    const [ok, chg, out] = xafFormatFlatten(norm, flags);
    if ((ok === null)) {
      return [ok, chg, out];
    } else {
      return [true, al_bool((!(al_equal(src, out)))), out];
    }
  }
}

/** Single-parse fast path for small or `--fold-macros` inputs: check indentation on the parsed CST before formatting. */
// local
/** @param {string} src @param {readonly unknown[]} flags */
function xafFormatSourceSmall(src, flags) {
  const n = al_len(src);
  const sbEnd = xafShebangEnd(src);
  const start = (((sbEnd > 0n) && (al_at(src, al_wrap((sbEnd - 1n))) === 10n)) ? al_wrap((sbEnd - 1n)) : sbEnd);
  const res = (() => {
    const [ok, items, trail] = xafParseCst(src);
    if ((ok === null)) {
      return [sym("parse-err"), items, null];
    } else if ((!(al_truthy(xafIndItemsCleanP(src, start, n, items))))) {
      return [sym("ind-dirty"), null, null];
    } else {
      const [fok, chg, out] = xafFormatParsed(src, flags, items, trail);
      return [fok, chg, out];
    }
  })();
  if (al_eq(al_at(res, 0n), sym("ind-dirty"))) {
    return xafFormatSourceSlow(src, flags);
  } else if (al_eq(al_at(res, 0n), sym("parse-err"))) {
    const ref = xafRefParse(src);
    if (al_truthy(head(ref))) {
      return [null, ("internal reader disagreement (parse-lisp accepts this source): " + al_at(res, 1n)), null];
    } else {
      return [null, tail(ref), null];
    }
  } else if ((al_truthy(al_at(res, 0n)) && al_truthy(al_at(res, 1n)))) {
    return xafStabilizeOut(src, al_at(res, 2n), flags, 3n);
  } else {
    return [al_at(res, 0n), al_at(res, 1n), al_at(res, 2n)];
  }
}

/**
 * Public formatting pipeline: fuse structural indentation checks with the single streaming/full CST pass on clean inputs,
 * falling back to full two-phase indent normalization + flattening whenever any indentation or flattening edit triggers.
 */
/** @param {string} src @param {readonly unknown[]} flags */
function xafFormatSource(src, flags) {
  const n = al_len(src);
  if ((al_truthy(al_vec_get_or(flags, 4n, null)) || (n <= 4096n))) {
    return xafFormatSourceSmall(src, flags);
  } else {
    const sbEnd = xafShebangEnd(src);
    const start = (((sbEnd > 0n) && (al_at(src, al_wrap((sbEnd - 1n))) === 10n)) ? al_wrap((sbEnd - 1n)) : sbEnd);
    const [pst, decls, ldefs, hasUq0] = xafStreamPrescan(src, sbEnd, n, null, new Map(), null);
    if (al_eq(pst, sym("fallback"))) {
      return xafFormatSourceSmall(src, flags);
    } else if (al_eq(pst, sym("err"))) {
      return xafFormatSourceSlow(src, flags);
    } else {
      const hasUq = (al_truthy(hasUq0) ? hasUq0 : xafItemsHaveUqOrImpLoop(decls, null));
      const initB00 = mapPut(new Map(), "__xaf_src__", src);
      const initB0 = (al_truthy(hasUq) ? mapPut(initB00, "__xaf_uq_file__", true) : initB00);
      const initB = ((al_len(ldefs) > 0n) ? mapPut(initB0, "__xaf_ldef_set__", ldefs) : initB0);
      const [b0, _mm, _me] = xafCollectMacrosWithMods(decls, initB);
      const res = xafStreamCheckLoop(src, start, n, sbEnd, b0, flags, true);
      if (al_eq(res, sym("clean"))) {
        return [true, null, src];
      } else {
        return xafFormatSourceSlow(src, flags);
      }
    }
  }
}

/** Flattening pipeline: use per-form arena streaming on large standard-mode inputs, falling back to full-file CST emit on edits or `try-parse-lisp` on parse errors. */
// local
/** @param {string} src @param {readonly unknown[]} flags */
function xafFormatFlatten(src, flags) {
  const n = al_len(src);
  if ((al_truthy(al_vec_get_or(flags, 4n, null)) || (n <= 4096n))) {
    return xafFormatFull(src, flags);
  } else {
    const sbEnd = xafShebangEnd(src);
    const start = (((sbEnd > 0n) && (al_at(src, al_wrap((sbEnd - 1n))) === 10n)) ? al_wrap((sbEnd - 1n)) : sbEnd);
    const [pst, decls, ldefs, hasUq0] = xafStreamPrescan(src, sbEnd, n, null, new Map(), null);
    if (al_eq(pst, sym("err"))) {
      return xafFormatFull(src, flags);
    } else if (al_eq(pst, sym("fallback"))) {
      return xafFormatFull(src, flags);
    } else {
      const hasUq = (al_truthy(hasUq0) ? hasUq0 : xafItemsHaveUqOrImpLoop(decls, null));
      const initB00 = mapPut(new Map(), "__xaf_src__", src);
      const initB0 = (al_truthy(hasUq) ? mapPut(initB00, "__xaf_uq_file__", true) : initB00);
      const initB = ((al_len(ldefs) > 0n) ? mapPut(initB0, "__xaf_ldef_set__", ldefs) : initB0);
      const [b0, _mm, _me] = xafCollectMacrosWithMods(decls, initB);
      const res = xafStreamCheckLoop(src, start, n, sbEnd, b0, flags, null);
      if (al_eq(res, sym("clean"))) {
        return [true, null, src];
      } else {
        return xafFormatFull(src, flags);
      }
    }
  }
}

