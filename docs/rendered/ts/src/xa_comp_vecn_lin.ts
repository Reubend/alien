// [Alien pure view (ts) | 120 fns, 0 structs | 0 effectful]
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
function al_len(v: any): any { // len: nil -> 0n, strings are byte strings (UTF-8 byte count), vectors by element count (BigInt)
  if (v === null) return 0n;
  return BigInt(typeof v === "string" ? al_bytes(v).length : (v instanceof Map ? v.size : v.length));
}
function al_sub(s: any, i: any, j: any): any { // sub: byte-string slice. APPROXIMATE: a cut inside a multi-byte character decodes to U+FFFD (JS strings cannot hold raw bytes)
  if (typeof s !== "string") return s.slice(al_idx(i), al_idx(j));
  return new TextDecoder().decode(al_bytes(s).slice(al_idx(i), al_idx(j)));
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Identifies the compound slot; atomic counts and type parameter terms are unchanged. */
export function xaVlinP(x: unknown): unknown {
  return (pairp(x) && al_equal(head(x), "lin"));
}

/** Gives every variable an identity independent of its diagnostic spelling. */
export function xaVlinKey(v: unknown): unknown {
  if (al_truthy(xaVecnLenVarP(v))) {
    const k = xaGtypUvKey(nth(1n, v));
    return ((numberp(k) ? "un:" : "us:") + al_str(k));
  } else if (al_truthy(xaVecnLenRigidP(v))) {
    return ("r:" + xaStdFormatSexp(nth(1n, v)));
  } else {
    return ("s:" + v);
  }
}

/** Expands a valid slot into its constant and coefficient list for bounded arithmetic. */
export function xaVlinParts(x: unknown): unknown {
  if (al_truthy(xaVlinP(x))) {
    return tail(x);
  } else if (al_truthy(xaVecnIntLitP(x))) {
    return [x, null];
  } else if ((stringp(x) || al_truthy(xaVecnLenVarP(x)) || al_truthy(xaVecnLenRigidP(x)))) {
    return [0n, [cons(x, 1n)]];
  } else {
    return null;
  }
}

/** Checks signed bounds without negating an arbitrary input first. */
export function xaVlinInBoundP(x: unknown, lim: unknown): unknown {
  return (al_truthy(xaVecnIntLitP(x)) ? (al_bool((x >= (0n - lim))) && al_bool((x <= lim))) : null);
}

/**
 * Adds signed coefficients by identity and drops zero terms immediately; `vk` is `v`'s identity key, computed once
 * per insertion by the caller rather than on every step of the sorted walk.
 */
export function xaVlinInsert(v: unknown, vk: unknown, c: unknown, ts: unknown, acc: unknown): unknown {
  if (al_equal(c, 0n)) {
    return cons(true, xaAppendFast(reverse(acc), ts));
  } else if ((ts === null)) {
    return cons(true, reverse(cons(cons(v, c), acc)));
  } else {
    const e = head(ts);
    const ek = xaVlinKey(head(e));
    if (al_truthy(xaRecStrLt(vk, ek))) {
      return cons(true, xaAppendFast(reverse(cons(cons(v, c), acc)), ts));
    } else if (al_truthy(xaRecStrLt(ek, vk))) {
      return xaVlinInsert(v, vk, c, tail(ts), cons(e, acc));
    } else {
      const n = (c + tail(e));
      if ((xaVlinInBoundP(n, 1073741824n) === null)) {
        return null;
      } else if (al_equal(n, 0n)) {
        return cons(true, xaAppendFast(reverse(acc), tail(ts)));
      } else {
        return cons(true, xaAppendFast(reverse(cons(cons(v, n), acc)), tail(ts)));
      }
    }
  }
}

/** Merges a bounded list of terms; a tagged result distinguishes cancellation from overflow. */
export function xaVlinInsertAll(xs: unknown, ts: unknown): unknown {
  if ((xs === null)) {
    return cons(true, ts);
  } else {
    const v = head(head(xs));
    const c = tail(head(xs));
    const r = (al_truthy(xaVlinInBoundP(c, 1073741824n)) ? xaVlinInsert(v, xaVlinKey(v), c, ts, null) : null);
    if ((r === null)) {
      return null;
    } else {
      return xaVlinInsertAll(tail(xs), tail(r));
    }
  }
}

/** Checks the canonical coefficient budget after cancellations have been folded. */
export function xaVlinCoeffsInBoundP(ts: unknown, lim: unknown): unknown {
  if ((ts === null)) {
    return true;
  } else if (al_truthy(xaVlinInBoundP(tail(head(ts)), lim))) {
    return xaVlinCoeffsInBoundP(tail(ts), lim);
  } else {
    return null;
  }
}

/** Collapses a canonical coefficient list to an atomic slot whenever possible. */
export function xaVlinCollapse(c: unknown, ts: unknown): unknown {
  if ((ts === null)) {
    return c;
  } else if ((al_equal(c, 0n) && (tail(ts) === null) && al_equal(tail(head(ts)), 1n))) {
    return head(head(ts));
  } else {
    return ["lin", c, ts];
  }
}

/** Canonicalizes a sum, widening rather than returning an over-budget inferred slot. */
export function xaVlinPack(c: unknown, terms: unknown): unknown {
  if ((al_truthy(xaVlinInBoundP(c, 1048576n)) && (xaListLen(terms) <= 16n))) {
    const r = xaVlinInsertAll(terms, null);
    if ((al_truthy(r) && al_truthy(xaVlinCoeffsInBoundP(tail(r), 1048576n)))) {
      return xaVlinCollapse(c, tail(r));
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Scales already bounded work terms; no unchecked wide multiplication can reach the compiler. */
export function xaVlinScaleTerms(ts: unknown, k: unknown, acc: unknown): unknown {
  if ((ts === null)) {
    return cons(true, reverse(acc));
  } else {
    const n = (k * tail(head(ts)));
    if (al_truthy(xaVlinInBoundP(n, 1073741824n))) {
      return xaVlinScaleTerms(tail(ts), k, (al_equal(n, 0n) ? acc : cons(cons(head(head(ts)), n), acc)));
    } else {
      return null;
    }
  }
}

/** Combines work forms before imposing the final canonical scale limit. */
export function xaVlinWorkAdd(a: unknown, b: unknown): unknown {
  if ((al_truthy(a) && al_truthy(b))) {
    const c = (head(a) + head(b));
    const r = xaVlinInsertAll(nth(1n, b), nth(1n, a));
    if ((al_truthy(r) && al_truthy(xaVlinInBoundP(c, 1073741824n)) && (xaListLen(tail(r)) <= 16n))) {
      return [c, tail(r)];
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Scales a work form within the intermediate limit, not the final declaration limit. */
export function xaVlinWorkScale(a: unknown, k: unknown): unknown {
  if ((al_truthy(a) && al_truthy(xaVlinInBoundP(k, 1073741824n)))) {
    const c = (head(a) * k);
    const r = xaVlinScaleTerms(nth(1n, a), k, null);
    if ((al_truthy(r) && al_truthy(xaVlinInBoundP(c, 1073741824n)))) {
      return [c, tail(r)];
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Reifies a work result only when it is small enough to remain a static slot. */
export function xaVlinWorkSlot(w: unknown): unknown {
  if ((al_truthy(w) &&
    al_truthy(xaVlinInBoundP(head(w), 1048576n)) &&
    al_truthy(xaVlinCoeffsInBoundP(nth(1n, w), 1048576n)))) {
    return xaVlinCollapse(head(w), nth(1n, w));
  } else {
    return null;
  }
}

/** Computes a bounded affine sum for length inference. */
export function xaVlinAdd(a: unknown, b: unknown): unknown {
  return xaVlinWorkSlot(xaVlinWorkAdd(xaVlinParts(a), xaVlinParts(b)));
}

/** Computes a bounded affine difference for inference and entailment. */
export function xaVlinSub(a: unknown, b: unknown): unknown {
  return xaVlinWorkSlot(xaVlinWorkAdd(xaVlinParts(a), xaVlinWorkScale(xaVlinParts(b), -1n)));
}

/** Computes a bounded affine multiple for length inference. */
export function xaVlinScale(a: unknown, k: unknown): unknown {
  return xaVlinWorkSlot(xaVlinWorkScale(xaVlinParts(a), k));
}

/** C7 keeps budget failures identical across the parser and canonicalizer. */
export function xaVlinBudgetError(expr: unknown): unknown {
  throw new Error(("Type error: length " + (xaStdFormatSexp(expr) + " exceeds the length budget")));
}

/** Names a negative literal or folded constant in a C1 diagnostic. */
export function xaVlinNegativeError(n: unknown): unknown {
  throw new Error(("Type error: length " + (al_str(n) + " is negative")));
}

/** Scans operand nodes and source variable names, even variables that later cancel. */
export function xaVlinScan(pending: unknown, count: unknown, names: unknown, expr: unknown, signed: unknown): unknown {
  if ((pending === null)) {
    const ks = xaAvlKeysStk([names], null);
    if ((xaListLen(ks) > 8n)) {
      return xaVlinBudgetError(expr);
    } else {
      return ks;
    }
  } else if (((count >= 32n) || (tail(head(pending)) > 8n))) {
    return xaVlinBudgetError(expr);
  } else {
    const node = head(head(pending));
    const depth = tail(head(pending));
    const r = tail(pending);
    const nm = xaVecnLenSymName(node);
    if ((pairp(node) && al_truthy(xaProperListP(node)))) {
      return xaVlinScan(xaVlinPushNodes(tail(node), (depth + 1n), r), (count + 1n), names, expr, signed);
    } else if ((al_truthy(xaVecnIntLitP(node)) && (!al_truthy(signed)) && (node < 0n))) {
      return xaVlinNegativeError(node);
    } else {
      return xaVlinScan(r, (count + 1n), (al_truthy(nm) ? xaAvlPut(nm, true, names) : names), expr, signed);
    }
  }
}

/** Adds the operands of one application to the bounded parser worklist. */
export function xaVlinPushNodes(xs: unknown, depth: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xaVlinPushNodes(tail(xs), depth, cons(cons(head(xs), depth), acc));
  }
}

/** Normalizes a subexpression while preserving the larger intermediate limit. */
export function xaVlinParseWork(x: unknown, expr: unknown, signed: unknown): unknown {
  const nm = xaVecnLenSymName(x);
  if (al_truthy(xaVlinInBoundP(x, 1048576n))) {
    return [x, null];
  } else if (al_truthy(xaVecnIntLitP(x))) {
    return xaVlinBudgetError(expr);
  } else if (al_truthy(nm)) {
    return [0n, [cons(nm, 1n)]];
  } else if ((pairp(x) && al_truthy(xaProperListP(x)))) {
    return xaVlinParseOp(x, expr, signed);
  } else {
    throw new Error(("Type error: " + (xaStdFormatSexp(x) + " is not a length operator; lengths use +, - and * by an integer literal")));
  }
}

/** Reduces a variadic sum after syntactic arity has been checked. */
export function xaVlinParseSum(xs: unknown, w: unknown, expr: unknown, signed: unknown): unknown {
  if (((xs === null) || (w === null))) {
    return w;
  } else {
    return xaVlinParseSum(tail(xs), xaVlinWorkAdd(w, xaVlinParseWork(head(xs), expr, signed)), expr, signed);
  }
}

/** Enforces the only three operations permitted in a vector length expression. */
export function xaVlinParseOp(x: unknown, expr: unknown, signed: unknown): unknown {
  const op = al_str(head(x));
  const xs = tail(x);
  const n = xaListLen(xs);
  if (al_equal(op, "+")) {
    if (((n >= 2n) && (n <= 8n))) {
      return xaVlinParseSum(xs, [0n, null], expr, signed);
    } else {
      return xaVlinBudgetError(expr);
    }
  } else if (al_equal(op, "-")) {
    if (al_equal(n, 2n)) {
      return xaVlinWorkAdd(xaVlinParseWork(head(xs), expr, signed), xaVlinWorkScale(xaVlinParseWork(nth(1n, xs), expr, signed), -1n));
    } else {
      return xaVlinBudgetError(expr);
    }
  } else if (al_equal(op, "*")) {
    if ((!(al_equal(n, 2n)))) {
      return xaVlinBudgetError(expr);
    } else if (al_truthy(xaVlinInBoundP(head(xs), 1048576n))) {
      return xaVlinWorkScale(xaVlinParseWork(nth(1n, xs), expr, signed), head(xs));
    } else if (al_truthy(xaVlinInBoundP(nth(1n, xs), 1048576n))) {
      return xaVlinWorkScale(xaVlinParseWork(head(xs), expr, signed), nth(1n, xs));
    } else if ((al_truthy(xaVecnIntLitP(head(xs))) || al_truthy(xaVecnIntLitP(nth(1n, xs))))) {
      return xaVlinBudgetError(expr);
    } else {
      throw new Error(("Type error: nonlinear length " + (xaStdFormatSexp(x) + ": a length may multiply a variable only by a non-negative integer literal")));
    }
  } else {
    throw new Error(("Type error: " + (op + " is not a length operator; lengths use +, - and * by an integer literal")));
  }
}

/** Parses a declaration and retains its original variables for declaration and role checks. */
export function xaVlinParseData(expr: unknown, signed: unknown): unknown {
  const names = xaVlinScan([cons(expr, 1n)], 0n, null, expr, signed);
  const slot = xaVlinWorkSlot(xaVlinParseWork(expr, expr, signed));
  if ((slot === null)) {
    return xaVlinBudgetError(expr);
  } else if (((!al_truthy(signed)) && numberp(slot) && (slot < 0n))) {
    return xaVlinNegativeError(slot);
  } else {
    return [slot, names];
  }
}

/** Normalizes a surface length with the declaration grammar and work budget. */
export function xaVlinParse(expr: unknown): unknown {
  return head(xaVlinParseData(expr, null));
}

/** Prints the stable name of a term; flexible ids without a source name stay anonymous. */
export function xaVlinName(v: unknown): unknown {
  if (stringp(v)) {
    return v;
  } else if ((al_truthy(xaVecnLenRigidP(v)) && stringp(nth(1n, v)))) {
    return nth(1n, v);
  } else {
    return "_";
  }
}

/** Builds a sum of at most eight operands per node via right-associated chunks of seven. */
export function xaVlinSumTail(xs: unknown, n: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if (al_equal(n, 0n)) {
    return reverse(cons(xaVlinSumTree(xs), acc));
  } else {
    return xaVlinSumTail(tail(xs), (n - 1n), cons(head(xs), acc));
  }
}

/** Gives zero and singleton sums their atomic spelling. */
export function xaVlinSumTree(xs: unknown): unknown {
  if ((xs === null)) {
    return 0n;
  } else if ((tail(xs) === null)) {
    return head(xs);
  } else if ((xaListLen(xs) <= 8n)) {
    return cons(sym("+"), xs);
  } else {
    return cons(sym("+"), xaVlinSumTail(xs, 7n, null));
  }
}

/** Generates one of the signed, positive or negated-negative term lists. */
export function xaVlinPrintTerms(ts: unknown, sign: unknown, acc: unknown): unknown {
  if ((ts === null)) {
    return reverse(acc);
  } else {
    const it = head(ts);
    const c = tail(it);
    const v = stringToSymbol(xaVlinName(head(it)));
    const k = (al_equal(sign, -1n) ? (0n - c) : c);
    return xaVlinPrintTerms(tail(ts), sign, ((al_equal(sign, 0n) || (k > 0n)) ? cons((al_equal(k, 1n) ? v : [sym("*"), k, v]), acc) : acc));
  }
}

/** Separates negative terms so all surface literals and multipliers stay non-negative. */
export function xaVlinUserTree(x: unknown): unknown {
  const w = xaVlinParts(x);
  const c = head(w);
  const ts = nth(1n, w);
  const ps = xaVlinPrintTerms(ts, 1n, ((c > 0n) ? [c] : null));
  const ns = xaVlinPrintTerms(ts, -1n, ((c < 0n) ? [(0n - c)] : null));
  if ((ns === null)) {
    return xaVlinSumTree(ps);
  } else {
    return [sym("-"), xaVlinSumTree(ps), xaVlinSumTree(ns)];
  }
}

/** Produces parser-valid diagnostic and XIF text without exposing the descriptor format. */
export function xaVlinFmtUser(x: unknown): unknown {
  return xaStdFormatSexp(xaVlinUserTree(x));
}

/** Encodes a canonical slot using the uppercase prefix unreachable by lowercase names. */
export function xaVlinDescSuffix(x: unknown): unknown {
  const c = nth(1n, x);
  const ts = nth(2n, x);
  const xs = xaVlinPrintTerms(ts, 0n, (al_equal(c, 0n) ? null : [c]));
  return ("#L:" + xaStdFormatSexp(xaVlinSumTree(xs)));
}

/** Detects the compound encoding without confusing it with a bar-quoted length name. */
export function xaVlinDescSuffixP(s: unknown): unknown {
  return (stringp(s) ? ((al_len(s) >= 3n) ? stringEqAt(s, 0n, "#L:") : null) : null);
}

/** Reads only a compound descriptor's suffix, never source text supplied by a user. */
export function xaVlinDescParse(s: unknown): unknown {
  if (al_truthy(xaVlinDescSuffixP(s))) {
    return head(xaVlinParseData(head(xaStdParseLisp(al_sub(s, 3n, al_len(s)))), true));
  } else {
    return null;
  }
}

/** Recognizes a sum whose constant and every coefficient are non-negative. */
export function xaVlinWorkNonnegP(w: unknown): unknown {
  return (al_truthy(w) ? ((head(w) >= 0n) ? xaVlinTermsNonnegP(nth(1n, w)) : null) : null);
}

/** Tests positivity over length variables, all of which denote non-negative integers. */
export function xaVlinTermsNonnegP(ts: unknown): unknown {
  if ((ts === null)) {
    return true;
  } else if ((tail(head(ts)) > 0n)) {
    return xaVlinTermsNonnegP(tail(ts));
  } else {
    return null;
  }
}

/** Tests a length for non-negativity without any other signature hypothesis. */
export function xaVlinNonnegSynP(x: unknown): unknown {
  return xaVlinWorkNonnegP(xaVlinParts(x));
}

/** Uses one signature fact at a time, avoiding optimistic combinations of inequalities. */
export function xaVlinNonnegFacts(w: unknown, fs: unknown): unknown {
  if ((fs === null)) {
    return null;
  } else if (al_truthy(xaVlinWorkNonnegP(xaVlinWorkAdd(w, xaVlinWorkScale(xaVlinParts(head(fs)), -1n))))) {
    return true;
  } else {
    return xaVlinNonnegFacts(w, tail(fs));
  }
}

/** Entails non-negativity from the orthant or one already established signature fact. */
export function xaVlinNonnegP(x: unknown, facts: unknown): unknown {
  const w = xaVlinParts(x);
  return al_or(xaVlinWorkNonnegP(w), () => xaVlinNonnegFacts(w, facts));
}

/** Rejects a compound length anywhere inside a record field before record metadata is normalized. */
export function xaVlinCheckRecordFields(pending: unknown): unknown {
  if ((pending === null)) {
    return true;
  } else {
    const x = head(pending);
    const r = tail(pending);
    const p = xaVecnParse(x);
    if ((al_truthy(p) && pairp(nth(2n, p)))) {
      throw new Error(("Type error: record field length " + (xaStdFormatSexp(nth(2n, p)) + " must be a length variable or a literal")));
    } else if (pairp(x)) {
      return xaVlinCheckRecordFields(cons(head(x), cons(tail(x), r)));
    } else {
      return xaVlinCheckRecordFields(r);
    }
  }
}

/** Validates every source variable, including one cancelled by canonicalization. */
export function xaVlinCheckNames(ns: unknown, typ: unknown, stbl: unknown, isstypes: unknown, tpset: unknown, allow_alltp: unknown): unknown {
  if ((ns === null)) {
    return true;
  } else if (al_truthy(xaVecnLenDeclaredP(head(ns), stbl, isstypes, tpset, allow_alltp))) {
    return xaVlinCheckNames(tail(ns), typ, stbl, isstypes, tpset, allow_alltp);
  } else {
    throw new Error(("Type error: undeclared length parameter " + (head(ns) + (" in " + xaStdFormatSexp(typ)))));
  }
}

/** Encodes the normalized surface length with the old encodings for atomic results. */
export function xaVlinNormLen(expr: unknown, typ: unknown, stbl: unknown, isstypes: unknown, tpset: unknown, allow_alltp: unknown): unknown {
  const parsed = xaVlinParseData(expr, null);
  const x = head(parsed);
  const _ = xaVlinCheckNames(nth(1n, parsed), typ, stbl, isstypes, tpset, allow_alltp);
  if (al_truthy(xaVlinP(x))) {
    return xaVlinDescSuffix(x);
  } else if (stringp(x)) {
    return xaVecnSymSuffix(x);
  } else {
    return x;
  }
}

/** Pushes all names of a compound length into the existing type-parameter role scan. */
export function xaVlinRoleItems(names: unknown, rem: unknown): unknown {
  if ((names === null)) {
    return rem;
  } else {
    return xaVlinRoleItems(tail(names), cons(cons(stringToSymbol(head(names)), true), rem));
  }
}

/** Converts a canonical surface name to the enclosing unifier's rigid or flexible identity. */
export function xaVlinRawName(nm: unknown, rawt: unknown, tmap: unknown, st0: unknown): unknown {
  const hit = xaGtypLrGet(nm, tmap);
  if (al_truthy(hit)) {
    return tail(hit);
  } else if (al_truthy(xaSbHasP(nm, xaSbGetVal(" ?all_tparams", st0)))) {
    return ["tp", nm];
  } else {
    throw new Error(("Type error: undeclared length parameter " + (nm + (" in " + xaStdFormatSexp(rawt)))));
  }
}

/** Maps each declared coefficient onto a unifier term before sorting by identity again. */
export function xaVlinRawTerms(ts: unknown, rawt: unknown, tmap: unknown, st0: unknown, acc: unknown): unknown {
  if ((ts === null)) {
    return acc;
  } else {
    const it = head(ts);
    return xaVlinRawTerms(tail(ts), rawt, tmap, st0, cons(cons(xaVlinRawName(head(it), rawt, tmap, st0), tail(it)), acc));
  }
}

/** Normalizes a raw length in the generic checker and looks up all its source names. */
export function xaVlinRawLen(expr: unknown, rawt: unknown, tmap: unknown, st0: unknown): unknown {
  const parsed = xaVlinParseData(expr, null);
  const x = head(parsed);
  if (al_truthy(xaVlinP(x))) {
    return xaVlinPack(nth(1n, x), xaVlinRawTerms(nth(2n, x), rawt, tmap, st0, null));
  } else if (stringp(x)) {
    return xaVlinRawName(x, rawt, tmap, st0);
  } else {
    return x;
  }
}

/** Recovers a compound slot from a normalized vector kind, looking through nullability. */
export function xaVlinPtypeLin(pt: unknown): unknown {
  return xaVlinDescParse(xaVecnDescSuffix((al_truthy(xaVecnPtypeOptP(pt)) ? al_sub(pt, 4n, al_len(pt)) : pt)));
}

/** Recognizes normalized unions, including nullable unions represented as a pair. */
export function xaVlinPtypeUnionP(pt: unknown): unknown {
  return al_or(xaAirLTyOrP(pt), () => xaAirLTyOptP(pt));
}

/** Collects normalized compound members from a type with runtime union dispatch. */
export function xaVlinUnionSlots(members: unknown, acc: unknown): unknown {
  if ((members === null)) {
    return reverse(acc);
  } else {
    const x = xaVlinPtypeLin(head(members));
    return xaVlinUnionSlots(tail(members), (al_truthy(x) ? cons(x, acc) : acc));
  }
}

/** Lists all vector lengths directly guarded by a normalized parameter or return type. */
export function xaVlinPtypeSlots(pt: unknown): unknown {
  const x = xaVlinPtypeLin(pt);
  if (al_truthy(x)) {
    return [x];
  } else if (al_truthy(xaVlinPtypeUnionP(pt))) {
    return xaVlinUnionSlots(tail(xaAirLTyFlatten(pt)), null);
  } else {
    return null;
  }
}

/** Marks union occurrences as conditional so they cannot anchor an unrelated comparison. */
export function xaVlinUnionOccs(slots: unknown, p: unknown, acc: unknown): unknown {
  if ((slots === null)) {
    return acc;
  } else {
    return xaVlinUnionOccs(tail(slots), p, cons([p, head(slots), true, sym("union")], acc));
  }
}

/** Validates all variables before dead function elimination, with the declared type in diagnostics. */
export function xaVlinChkAnchored(slots: unknown, tbl: unknown, raw: unknown): unknown {
  if ((slots === null)) {
    return true;
  } else {
    const _ = xaVlinChkAnchorNames(nth(2n, head(slots)), tbl, raw);
    return xaVlinChkAnchored(tail(slots), tbl, raw);
  }
}

/** Verifies each variable in one signature length has a guaranteed-present anchor. */
export function xaVlinChkAnchorNames(terms: unknown, tbl: unknown, raw: unknown): unknown {
  if ((terms === null)) {
    return true;
  } else {
    const v = head(head(terms));
    if (al_truthy(xaAvlGet(v, tbl))) {
      return xaVlinChkAnchorNames(tail(terms), tbl, raw);
    } else {
      throw new Error(("Type error: length parameter " + (v + (" in " + (xaStdFormatSexp(raw) + (" has no guaranteed-present anchor; give some non-nullable parameter the length " + v))))));
    }
  }
}

/** Walks the parameter list with raw syntax for any missing-anchor diagnostic. */
export function xaVlinChkParamAnchors(pts: unknown, rawpts: unknown, tbl: unknown): unknown {
  if ((pts === null)) {
    return true;
  } else {
    const _ = xaVlinChkAnchored(xaVlinPtypeSlots(head(pts)), tbl, (al_truthy(rawpts) ? head(rawpts) : head(pts)));
    return xaVlinChkParamAnchors(tail(pts), (al_truthy(rawpts) ? tail(rawpts) : null), tbl);
  }
}

/** Checks the complete declared signature even if a private function is never called. */
export function xaVlinCheckSignature(params: unknown, pts: unknown, rtype: unknown, rawpts: unknown, rawret: unknown): unknown {
  const rl = xaVlinPtypeSlots(rtype);
  if ((al_truthy(rl) || al_truthy(xaVlinParamsP(pts)))) {
    const rp = xaAirLCmodRevParamTypes(params, pts, null, null);
    const tbl = xaVlinAnchorMap(params, pts, xaVecnPrefixOccs(head(rp), tail(rp), null));
    const _ = xaVlinChkParamAnchors(pts, rawpts, tbl);
    const rn = xaVecnPtypeSym(rtype);
    if (al_truthy(rn)) {
      return xaVlinChkAnchorNames([cons(rn, 1n)], tbl, rawret);
    } else {
      return xaVlinChkAnchored(rl, tbl, rawret);
    }
  } else {
    return true;
  }
}

/** Distinguishes direct record fields from nested reads that cannot introduce an anchor. */
export function xaVlinDirectP(exp: unknown, param: unknown): unknown {
  return (
    al_equal(exp, param) ||
    (pairp(exp) && (al_eq(head(exp), sym("__xa_b_map-get")) && al_equal(nth(1n, exp), param)))
  );
}

/** Collects the leftmost guaranteed atomic anchor for each name. */
export function xaVlinAtomicAnchors(occs: unknown, p: unknown, tbl: unknown): unknown {
  if ((occs === null)) {
    return tbl;
  } else {
    const o = head(occs);
    const v = nth(1n, o);
    const e = nth(0n, o);
    return xaVlinAtomicAnchors(tail(occs), p, (
      (stringp(v) &&
        (nth(2n, o) === null) &&
        al_truthy(xaVlinDirectP(e, p)) &&
        (xaAvlGet(v, tbl) === null))
        ? xaAvlPut(v, [[sym("__xa_b_len"), e], null, null], tbl)
        : tbl
    ));
  }
}

/** Counts occurrences in the other parameters, excluding the potential self-anchor. */
export function xaVlinMentionedP(v: unknown, occs: unknown): unknown {
  if ((occs === null)) {
    return null;
  } else {
    const x = nth(1n, head(occs));
    return (
      al_equal(v, x)
        ? true
        : al_or(
          (al_truthy(xaVlinP(x)) ? assoc(v, nth(2n, x)) : null),
          () => xaVlinMentionedP(v, tail(occs))
        )
    );
  }
}

/** Installs a self-anchor only for a sole positive multiple of a single name. */
export function xaVlinSelfAnchor(o: unknown, os: unknown, tbl: unknown): unknown {
  const x = nth(1n, o);
  const ts = (al_truthy(xaVlinP(x)) ? nth(2n, x) : null);
  if ((pairp(ts) &&
    (tail(ts) === null) &&
    (nth(2n, o) === null) &&
    (tail(head(ts)) > 0n) &&
    (xaAvlGet(head(head(ts)), tbl) === null) &&
    (xaVlinMentionedP(head(head(ts)), os) === null))) {
    const v = head(head(ts));
    const k = tail(head(ts));
    const c = nth(1n, x);
    const p = nth(0n, o);
    const n = [sym("__xa_b_len"), p];
    const d = [sym("__xa_b_fx-"), n, c];
    const g = [sym("__xa_b_fx>="), n, c];
    const test = (al_equal(k, 1n) ? g : [sym("and"), g, [sym("__xa_b_fx="), [sym("__xa_b_fxmod"), d, k], 0n]]);
    const value = (al_equal(k, 1n) ? d : [sym("__xa_b_fx/"), d, k]);
    return xaAvlPut(v, [value, p, test], tbl);
  } else {
    return tbl;
  }
}

/** Scans the full signature for required atomic anchors before considering self-anchors. */
export function xaVlinAnchorAtoms(params: unknown, pts: unknown, tbl: unknown): unknown {
  if (((params === null) || (pts === null))) {
    return tbl;
  } else {
    return xaVlinAnchorAtoms(tail(params), tail(pts), xaVlinAtomicAnchors(xaVecnOccsOf(head(params), head(pts)), head(params), tbl));
  }
}

/** Looks for self-anchors in source order and excludes every other signature occurrence. */
export function xaVlinAnchorSelves(os: unknown, before: unknown, tbl: unknown): unknown {
  if ((os === null)) {
    return tbl;
  } else {
    const o = head(os);
    const tbl1 = (
      al_truthy(xaVlinP(nth(1n, o)))
        ? xaVlinSelfAnchor(o, xaAppendFast(before, tail(os)), tbl)
        : tbl
    );
    return xaVlinAnchorSelves(tail(os), cons(o, before), tbl1);
  }
}

/** Maps each established length name to (value, self-anchor parameter, prerequisite guard). */
export function xaVlinAnchorMap(params: unknown, pts: unknown, os: unknown): unknown {
  return xaVlinAnchorSelves(os, null, xaVlinAnchorAtoms(params, pts, null));
}

/** Reports C3 rather than letting any nullable or missing parameter fabricate a length. */
export function xaVlinAnchorValue(v: unknown, tbl: unknown, x: unknown): unknown {
  const entry = xaAvlGet(v, tbl);
  if (al_truthy(entry)) {
    return nth(1n, entry);
  } else {
    throw new Error(("Type error: length parameter " + (v + (" in " + (xaVlinFmtUser(x) + (" has no guaranteed-present anchor; give some non-nullable parameter the length " + v))))));
  }
}

/** Expands each product with exact integer arithmetic, never wrapping fixnum multiplication. */
export function xaVlinGuardTerms(ts: unknown, tbl: unknown, x: unknown, acc: unknown): unknown {
  if ((ts === null)) {
    return reverse(acc);
  } else {
    const it = head(ts);
    const v = xaVlinAnchorValue(head(it), tbl, x);
    const k = tail(it);
    return xaVlinGuardTerms(tail(ts), tbl, x, cons((al_equal(k, 1n) ? v : [sym("__xa_b_*"), k, v]), acc));
  }
}

/** Builds binary exact addition so the lowering can recognize every runtime relation. */
export function xaVlinGuardSum(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xaVlinGuardSum(tail(xs), (al_equal(acc, 0n) ? head(xs) : [sym("__xa_b_+"), acc, head(xs)]));
  }
}

/** Substitutes the established anchors into a canonical runtime length relation. */
export function xaVlinGuardExpr(x: unknown, tbl: unknown): unknown {
  const w = xaVlinParts(x);
  return xaVlinGuardSum(xaVlinGuardTerms(nth(1n, w), tbl, x, null), head(w));
}

/** Finds the prerequisite of a self-anchor, if this occurrence introduced one. */
export function xaVlinSelfGuard(o: unknown, tbl: unknown): unknown {
  const x = nth(1n, o);
  const ts = (al_truthy(xaVlinP(x)) ? nth(2n, x) : null);
  const ent = ((al_truthy(ts) && (tail(ts) === null)) ? xaAvlGet(head(head(ts)), tbl) : null);
  if ((al_truthy(ent) && al_equal(nth(2n, ent), nth(0n, o)))) {
    return nth(3n, ent);
  } else {
    return null;
  }
}

/** Keeps bounds comparisons behind their vector kind and any nullable presence check. */
export function xaVlinParamRelation(o: unknown, tbl: unknown): unknown {
  const p = nth(0n, o);
  const x = nth(1n, o);
  const e = xaVlinGuardExpr(x, tbl);
  const eqg = [sym("__xa_b_="), [sym("__xa_b_len"), p], e];
  const g = (al_truthy(nth(2n, o)) ? [sym("or"), [sym("__xa_b_null"), p], eqg] : eqg);
  if (al_truthy(xaVlinNonnegSynP(x))) {
    return g;
  } else {
    return [sym("and"), [sym("__xa_b_>="), e, 0n], g];
  }
}

/** Adds return-only non-negativity after validating that all its variables are anchored. */
export function xaVlinReturnPre(x: unknown, tbl: unknown): unknown {
  if ((x === null)) {
    return null;
  } else {
    const e = xaVlinGuardExpr(x, tbl);
    if (al_truthy(xaVlinNonnegSynP(x))) {
      return null;
    } else {
      return [sym("__xa_b_>="), e, 0n];
    }
  }
}

/** Accumulates the two phases separately so source parameter order cannot affect anchors. */
export function xaVlinParamGuards(os: unknown, tbl: unknown, as: unknown, rs: unknown): unknown {
  if ((os === null)) {
    return cons(reverse(as), reverse(rs));
  } else {
    const o = head(os);
    const x = nth(1n, o);
    const s = xaVlinSelfGuard(o, tbl);
    if (al_truthy(s)) {
      return xaVlinParamGuards(tail(os), tbl, cons(s, as), rs);
    } else if (al_eq(xaNthSafe(3n, o), sym("union"))) {
      return xaVlinParamGuards(tail(os), tbl, as, rs);
    } else if (al_truthy(xaVlinP(x))) {
      return xaVlinParamGuards(tail(os), tbl, as, cons(xaVlinParamRelation(o, tbl), rs));
    } else {
      return xaVlinParamGuards(tail(os), tbl, as, rs);
    }
  }
}

/** Wraps a phase's checks around the body without evaluating it on failure. */
export function xaVlinWrapCheck(gs: unknown, body: unknown): unknown {
  const g = xaVecnConjList(gs);
  if ((g === null)) {
    return body;
  } else {
    return [[sym("if"), g, xaAirLCmodBodyExpr(body), [sym("__xa_b_error"), "Runtime type error\n"]]];
  }
}

/** Tests whether any normalized parameter type carries a compound length. */
export function xaVlinParamsP(pts: unknown): unknown {
  return (al_truthy(pts) ? al_or(xaVlinPtypeSlots(head(pts)), () => xaVlinParamsP(tail(pts))) : null);
}

/** Guards a union alternative's kind before reading a vector length for that alternative. */
export function xaVlinUnionGuards(p: unknown, ms: unknown, tbl: unknown, captures: unknown, cmod: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    return reverse(acc);
  } else {
    const m = head(ms);
    const x = xaVlinPtypeLin(m);
    const g = xaAirLCmodMemberGuardExpr(p, m, cmod);
    if ((g === null)) {
      return [true];
    } else {
      const e = ((x === null) ? null : (al_truthy(captures) ? tail(xaAvlGet(xaVlinDescSuffix(x), captures)) : xaVlinGuardExpr(x, tbl)));
      const h = ((e === null) ? g : [sym("and"), g, [sym("__xa_b_="), [sym("__xa_b_len"), p], e]]);
      return xaVlinUnionGuards(p, tail(ms), tbl, captures, cmod, cons(h, acc));
    }
  }
}

/** Retains nullable short-circuiting and the normal union member order. */
export function xaVlinUnionGuard(p: unknown, pt: unknown, tbl: unknown, captures: unknown, cmod: unknown): unknown {
  const fl = xaAirLTyFlatten(pt);
  const gs = xaVlinUnionGuards(p, tail(fl), tbl, captures, cmod, null);
  return cons(sym("or"), (al_truthy(head(fl)) ? cons([sym("__xa_b_null"), p], gs) : gs));
}

/** Builds the entry checks for compound lengths nested in guarded union alternatives. */
export function xaVlinUnionParamGuards(ps: unknown, pts: unknown, tbl: unknown, cmod: unknown, acc: unknown): unknown {
  if (((ps === null) || (pts === null))) {
    return reverse(acc);
  } else {
    const pt = head(pts);
    const xs = (al_truthy(xaVlinPtypeUnionP(pt)) ? xaVlinPtypeSlots(pt) : null);
    return xaVlinUnionParamGuards(tail(ps), tail(pts), tbl, cmod, (
      al_truthy(xs)
        ? cons(
          xaVlinUnionGuard(head(ps), pt, tbl, null, cmod),
          xaAppendFast(reverse(xaVlinReturnPres(xs, tbl, null)), acc)
        )
        : acc
    ));
  }
}

/** Builds a non-negative precondition for each required return length. */
export function xaVlinReturnPres(xs: unknown, tbl: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const g = xaVlinReturnPre(head(xs), tbl);
    return xaVlinReturnPres(tail(xs), tbl, (al_truthy(g) ? cons(g, acc) : acc));
  }
}

/** Wraps a whole mixed signature in kind, anchor and relational checks, in that order. */
export function xaVlinWrapParamGuards(rparams: unknown, rptypes: unknown, body: unknown, cmod: unknown, rtype: unknown): unknown {
  const rl = xaVlinPtypeSlots(rtype);
  if ((!(al_truthy(rl) || al_truthy(xaVlinParamsP(rptypes))))) {
    return xaAirLCmodWrapParamGuardsRev(rparams, rptypes, body, cmod);
  } else {
    const ps = reverse(rparams);
    const pts = reverse(rptypes);
    const os = xaVecnPrefixOccs(rparams, rptypes, null);
    const tbl = xaVlinAnchorMap(ps, pts, os);
    const phases = xaVlinParamGuards(os, tbl, null, null);
    const unions = xaVlinUnionParamGuards(ps, pts, tbl, cmod, null);
    const relations = xaAppendFast(tail(phases), xaAppendFast(unions, xaVlinReturnPres(rl, tbl, null)));
    return xaAirLCmodWrapParamGuardsRev(
      rparams,
      rptypes,
      xaVlinWrapCheck(head(phases), xaVlinWrapCheck(relations, body)),
      cmod
    );
  }
}

/** Snapshots the expected lengths once before any union-returning body can rebind its arguments. */
export function xaVlinUnionCaptures(xs: unknown, tbl: unknown, gid: unknown, bindings: unknown, captures: unknown): unknown {
  if ((xs === null)) {
    return cons(reverse(bindings), captures);
  } else {
    const x = head(xs);
    const key = xaVlinDescSuffix(x);
    const sym_2 = stringToSymbol(("__xa_vlin_expected_" + al_str(gid)));
    return xaVlinUnionCaptures(tail(xs), tbl, (gid + 1n), cons([sym_2, xaVlinGuardExpr(x, tbl)], bindings), xaAvlPut(key, sym_2, captures));
  }
}

/** Enforces a compound length on the chosen return alternative, keeping the value single-evaluated. */
export function xaVlinWrapRetUnion(body: unknown, rtype: unknown, params: unknown, pts: unknown, cmod: unknown): unknown {
  const xs = (al_truthy(xaVlinPtypeUnionP(rtype)) ? xaVlinPtypeSlots(rtype) : null);
  if ((xs === null)) {
    return body;
  } else {
    const rp = xaAirLCmodRevParamTypes(params, pts, null, null);
    const tbl = xaVlinAnchorMap(params, pts, xaVecnPrefixOccs(head(rp), tail(rp), null));
    const lns = xaVlinUnionCaptures(xs, tbl, 0n, null, null);
    const guard = xaVlinUnionGuard(sym("__air_ret"), rtype, tbl, tail(lns), cmod);
    return [
      [
        sym("let"),
        head(lns),
        [
          sym("let"),
          [[sym("__air_ret"), xaAirLCmodBodyExpr(body)]],
          [sym("if"), guard, sym("__air_ret"), [sym("__xa_b_error"), "Runtime type error\n"]]
        ]
      ]
    ];
  }
}

/** Finds the expected return length even when its atomic name was introduced by a self-anchor. */
export function xaVlinRetExpected(rtype: unknown, params: unknown, pts: unknown): unknown {
  const rl = xaVlinPtypeLin(rtype);
  const rn = xaVecnPtypeSym(rtype);
  if ((al_truthy(rl) || (al_truthy(rn) && al_truthy(xaVlinParamsP(pts))))) {
    const rp = xaAirLCmodRevParamTypes(params, pts, null, null);
    const tbl = xaVlinAnchorMap(params, pts, xaVecnPrefixOccs(head(rp), tail(rp), null));
    const ent = (al_truthy(rn) ? xaAvlGet(rn, tbl) : null);
    if (al_truthy(rl)) {
      return xaVlinGuardExpr(rl, tbl);
    } else if (al_truthy(ent)) {
      return nth(1n, ent);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Captures the expected return length before the body could rebind an input parameter. */
export function xaVlinWrapRetExpected(body: unknown, rtype: unknown, expected: unknown): unknown {
  const pt = (al_truthy(xaVecnPtypeOptP(rtype)) ? al_sub(rtype, 4n, al_len(rtype)) : rtype);
  const kind = xaTypVecnKind(pt);
  const kguard = (
    al_equal(kind, "vec")
      ? [sym("__xa_plain_vec_p"), sym("__air_ret")]
      : [stringToSymbol(("__xa_b_" + (kind + "p"))), sym("__air_ret")]
  );
  const g0 = [
    sym("and"),
    kguard,
    [sym("__xa_b_="), [sym("__xa_b_len"), sym("__air_ret")], sym("__xa_vlin_expected")]
  ];
  const g = (
    al_truthy(xaVecnPtypeOptP(rtype))
      ? [sym("or"), [sym("__xa_b_null"), sym("__air_ret")], g0]
      : g0
  );
  return [
    [
      sym("let"),
      [[sym("__xa_vlin_expected"), expected]],
      [
        sym("let"),
        [[sym("__air_ret"), xaAirLCmodBodyExpr(body)]],
        [sym("if"), g, sym("__air_ret"), [sym("__xa_b_error"), "Runtime type error\n"]]
      ]
    ]
  ];
}

/** Maps a vector family name to its heap header subtag, or nil for non-vector kinds. */
export function xaVlinSvKindSubtag(k: unknown): unknown {
  if (al_equal(k, "f64-vec")) {
    return 56n;
  } else if (al_equal(k, "i64-vec")) {
    return 136n;
  } else if (al_equal(k, "f32-vec")) {
    return 88n;
  } else if (al_equal(k, "i32-vec")) {
    return 184n;
  } else if (al_equal(k, "u8-vec")) {
    return 248n;
  } else if (al_equal(k, "vec")) {
    return 104n;
  } else {
    return null;
  }
}

/** Maps a vector family header subtag back to its AIR kind name, or nil. */
export function xaVlinSvSubtagKind(sub: unknown): unknown {
  if ((sub === 56n)) {
    return "f64-vec";
  } else if ((sub === 136n)) {
    return "i64-vec";
  } else if ((sub === 88n)) {
    return "f32-vec";
  } else if ((sub === 184n)) {
    return "i32-vec";
  } else if ((sub === 248n)) {
    return "u8-vec";
  } else if ((sub === 104n)) {
    return "vec";
  } else {
    return null;
  }
}

/** Returns the byte stride per lane for a vector family header subtag. */
export function xaVlinSvSubtagStride(sub: unknown): unknown {
  if (((sub === 56n) || (sub === 136n) || (sub === 104n))) {
    return 8n;
  } else if (((sub === 88n) || (sub === 184n))) {
    return 4n;
  } else {
    return 1n;
  }
}

/** Returns the runtime maximum element count enforced by vec-append/vec-sub for subtag `sub`. */
export function xaVlinSvMaxLen(sub: unknown): unknown {
  if (((sub === 56n) || (sub === 136n) || (sub === 104n))) {
    return 33554432n;
  } else if (((sub === 88n) || (sub === 184n))) {
    return 134217724n;
  } else {
    return 268435456n;
  }
}

/** Maps a `rt_b_*_vec_make` constructor routine to its vector family subtag, or nil. */
export function xaVlinSvMakeSubtag(rtn: unknown): unknown {
  if (al_equal(rtn, "rt_b_f64_vec_make")) {
    return 56n;
  } else if (al_equal(rtn, "rt_b_i64_vec_make")) {
    return 136n;
  } else if (al_equal(rtn, "rt_b_f32_vec_make")) {
    return 88n;
  } else if (al_equal(rtn, "rt_b_i32_vec_make")) {
    return 184n;
  } else if (al_equal(rtn, "rt_b_u8_vec_make")) {
    return 248n;
  } else if (al_equal(rtn, "rt_b_vec_make")) {
    return 104n;
  } else {
    return null;
  }
}

/** Maps a `rt_{b,fbip}_*_vec_set` updater routine to its vector family subtag, or nil. */
export function xaVlinSvSetSubtag(rtn: unknown): unknown {
  if ((al_equal(rtn, "rt_b_f64_vec_set") || al_equal(rtn, "rt_fbip_f64_vec_set"))) {
    return 56n;
  } else if ((al_equal(rtn, "rt_b_i64_vec_set") ||
    al_equal(rtn, "rt_fbip_i64_vec_set") ||
    al_equal(rtn, "rt_b_i64_vec_jpeg_fdct8x8") ||
    al_equal(rtn, "rt_fbip_i64_vec_jpeg_fdct8x8"))) {
    return 136n;
  } else if ((al_equal(rtn, "rt_b_f32_vec_set") || al_equal(rtn, "rt_fbip_f32_vec_set"))) {
    return 88n;
  } else if ((al_equal(rtn, "rt_b_i32_vec_set") ||
    al_equal(rtn, "rt_fbip_i32_vec_set") ||
    al_equal(rtn, "rt_b_u8_vec_resample_h") ||
    al_equal(rtn, "rt_fbip_u8_vec_resample_h") ||
    al_equal(rtn, "rt_b_i32_vec_argon2_fill_block") ||
    al_equal(rtn, "rt_fbip_i32_vec_argon2_fill_block") ||
    al_equal(rtn, "rt_b_i32_vec_vp8l_xform") ||
    al_equal(rtn, "rt_fbip_i32_vec_vp8l_xform") ||
    al_equal(rtn, "rt_b_i32_vec_jpeg_idct8x8") ||
    al_equal(rtn, "rt_fbip_i32_vec_jpeg_idct8x8"))) {
    return 184n;
  } else if ((al_equal(rtn, "rt_b_u8_vec_set") ||
    al_equal(rtn, "rt_fbip_u8_vec_set") ||
    al_equal(rtn, "rt_b_u8_vec_set_u16") ||
    al_equal(rtn, "rt_fbip_u8_vec_set_u16") ||
    al_equal(rtn, "rt_b_u8_vec_set_u32") ||
    al_equal(rtn, "rt_fbip_u8_vec_set_u32") ||
    al_equal(rtn, "rt_b_u8_vec_set_u56") ||
    al_equal(rtn, "rt_fbip_u8_vec_set_u56") ||
    al_equal(rtn, "rt_b_u8_vec_copy") ||
    al_equal(rtn, "rt_fbip_u8_vec_copy") ||
    al_equal(rtn, "rt_b_u8_vec_fill") ||
    al_equal(rtn, "rt_fbip_u8_vec_fill") ||
    al_equal(rtn, "rt_b_secret_slot_aead_seal_into") ||
    al_equal(rtn, "rt_fbip_secret_slot_aead_seal_into") ||
    al_equal(rtn, "rt_b_u8_vec_lut256") ||
    al_equal(rtn, "rt_fbip_u8_vec_lut256") ||
    al_equal(rtn, "rt_b_u8_vec_swizzle4") ||
    al_equal(rtn, "rt_fbip_u8_vec_swizzle4") ||
    al_equal(rtn, "rt_b_u8_vec_deinterleave") ||
    al_equal(rtn, "rt_fbip_u8_vec_deinterleave") ||
    al_equal(rtn, "rt_b_u8_vec_interleave") ||
    al_equal(rtn, "rt_fbip_u8_vec_interleave") ||
    al_equal(rtn, "rt_b_u8_vec_macc_u8") ||
    al_equal(rtn, "rt_fbip_u8_vec_macc_u8") ||
    al_equal(rtn, "rt_b_u8_vec_resample_v16") ||
    al_equal(rtn, "rt_fbip_u8_vec_resample_v16") ||
    al_equal(rtn, "rt_b_u8_vec_png_unfilter_row") ||
    al_equal(rtn, "rt_fbip_u8_vec_png_unfilter_row") ||
    (stringp(rtn) &&
      (al_truthy(stringEqAt(rtn, 0n, "rt_b_r5_")) || al_truthy(stringEqAt(rtn, 0n, "rt_fbip_r5_")))) ||
    al_equal(rtn, "rt_b_u8_vec_vp8_lpf") ||
    al_equal(rtn, "rt_fbip_u8_vec_vp8_lpf"))) {
    return 248n;
  } else if ((al_equal(rtn, "rt_b_vec_set") || al_equal(rtn, "rt_fbip_vec_set"))) {
    return 104n;
  } else {
    return null;
  }
}

/** Returns the lowering state's known-shape map (FBIP slot 2), or nil when absent. */
export function xaVlinSvKm(st: unknown): unknown {
  return xaAirLNthOrNil(xaAirLStFbip(st), 2n);
}

/** True when lowering runs under `--no-typecheck`, disabling the small-vector fast path completely. */
export function xaVlinSvNotcP(st: unknown): unknown {
  const km = xaVlinSvKm(st);
  return ((!(km === null)) ? xaSbHasP(" ?notc", km) : null);
}

/** Builds the known-shape map key storing an SSA value's proven `(subtag . len)` pair. */
export function xaVlinSvVsKey(v: unknown): unknown {
  return (v + " vs");
}

/** Builds the known-shape map key storing an SSA value's proven constant fixnum value. */
export function xaVlinSvCiKey(v: unknown): unknown {
  return (v + " ci");
}

/** Stores a key-value entry into the lowering state's known-shape map (FBIP slot 2). */
export function xaVlinSvPutKm(k: unknown, val: unknown, st: unknown): unknown {
  const km = xaVlinSvKm(st);
  return xaAirLStSetFbipAt(st, 2n, xaSbPut(k, val, ((km === null) ? new Map() : km)));
}

/** Looks up the first dominating `(subtag . len)` proof of SSA value `v` in `ps`, returning `(pair-or-nil . st)`. */
export function xaVlinSvFindVsLoop(ps: unknown, st: unknown): unknown {
  if ((!pairp(ps))) {
    return cons(null, st);
  } else {
    const p = head(ps);
    const dom = nth(2n, p);
    if ((dom === null)) {
      return cons(cons(nth(0n, p), nth(1n, p)), st);
    } else {
      const dr = xaAirOptKbSpDomP(null, dom, st);
      if (al_truthy(head(dr))) {
        return cons(cons(nth(0n, p), nth(1n, p)), tail(dr));
      } else {
        return xaVlinSvFindVsLoop(tail(ps), tail(dr));
      }
    }
  }
}

/** Looks up the proven `(subtag . len)` pair of SSA value `v`, or nil under `--no-typecheck` or when unproven. */
export function xaVlinSvGetVs(v: unknown, st: unknown): unknown {
  if (((!stringp(v)) || al_truthy(xaVlinSvNotcP(st)))) {
    return null;
  } else {
    const km = xaVlinSvKm(st);
    const hit = ((km === null) ? null : xaSbGetVal(xaVlinSvVsKey(v), km));
    if ((!pairp(hit))) {
      return null;
    } else if (numberp(head(hit))) {
      if (numberp(tail(hit))) {
        return hit;
      } else {
        return null;
      }
    } else {
      return head(xaVlinSvFindVsLoop(hit, st));
    }
  }
}

/** Records a proven `(subtag . len)` pair for SSA value `v` (globally when `dom` is nil, else dominated by block `dom`). */
export function xaVlinSvPutVsDom(v: unknown, sub: unknown, n: unknown, dom: unknown, st: unknown): unknown {
  if (((!stringp(v)) ||
    (!numberp(sub)) ||
    (!numberp(n)) ||
    f64p(n) ||
    (n < 0n) ||
    (n > xaVlinSvMaxLen(sub)) ||
    al_truthy(xaVlinSvNotcP(st)))) {
    return st;
  } else if ((dom === null)) {
    return xaVlinSvPutKm(xaVlinSvVsKey(v), cons(sub, n), st);
  } else {
    const km = xaVlinSvKm(st);
    const k = xaVlinSvVsKey(v);
    const old = ((km === null) ? null : xaSbGetVal(k, km));
    const ent = [sub, n, dom];
    if ((pairp(old) && numberp(head(old)))) {
      return st;
    } else {
      return xaVlinSvPutKm(k, cons(ent, xaAirOptKbSpTake(old, 7n, null)), st);
    }
  }
}

/** Records a globally proven `(subtag . len)` pair for SSA value `v` when typechecking is active. */
export function xaVlinSvPutVs(v: unknown, sub: unknown, n: unknown, st: unknown): unknown {
  return xaVlinSvPutVsDom(v, sub, n, null, st);
}

/** Records a constant fixnum value for SSA value `v` when typechecking is active. */
export function xaVlinSvPutCi(v: unknown, n: unknown, st: unknown): unknown {
  if (((!stringp(v)) || (!numberp(n)) || f64p(n) || al_truthy(xaVlinSvNotcP(st)))) {
    return st;
  } else {
    return xaVlinSvPutKm(xaVlinSvCiKey(v), n, st);
  }
}

/** Looks up the constant fixnum value recorded for SSA value `v`, or nil when unknown or under `--no-typecheck`. */
export function xaVlinSvGetCi(v: unknown, st: unknown): unknown {
  if (((!stringp(v)) || al_truthy(xaVlinSvNotcP(st)))) {
    return null;
  } else {
    const km = xaVlinSvKm(st);
    const hit = ((km === null) ? null : xaSbGetVal(xaVlinSvCiKey(v), km));
    if ((numberp(hit) && (!f64p(hit)))) {
      return hit;
    } else {
      return null;
    }
  }
}

/** Copies any globally proven `(sub . N)` vector-shape fact from SSA value `v` to its refinement `nv`. */
export function xaVlinSvCopyVs(v: unknown, nv: unknown, st: unknown): unknown {
  const km = xaVlinSvKm(st);
  if (((km === null) || (!stringp(v)) || (!stringp(nv)))) {
    return st;
  } else {
    const vs = xaSbGetVal(xaVlinSvVsKey(v), km);
    if ((pairp(vs) && numberp(head(vs)))) {
      return xaAirLStSetFbipAt(st, 2n, xaSbPut(xaVlinSvVsKey(nv), vs, km));
    } else {
      return st;
    }
  }
}

/** Marks every definition in `defs` with a `'notc` kst sentinel so `--no-typecheck` propagates into every worker. */
export function xaVlinSvMarkNotcDefs(defs: unknown, acc: unknown): unknown {
  if ((defs === null)) {
    return reverse(acc);
  } else {
    const d = head(defs);
    const d12 = xaAirLCwFirstN(d, 12n, null);
    const nd = xaAppendFast(
      xaAirLCwFirstN(d12, 10n, null),
      xaAirLCwAppendKst(xaAirLDefTail(d12, 10n), [[" ?notc", sym("notc"), true]])
    );
    return xaVlinSvMarkNotcDefs(tail(defs), cons(xaDwsDefKeep(d, nd), acc));
  }
}

/** Strips closed-world metadata from `defs` and attaches the `'notc` sentinel when `--no-typecheck` is set. */
export function xaVlinSvStripDefs(defs: unknown, cmod: unknown): unknown {
  const ds = xaAirLCwStripDefs(defs, null);
  if (al_truthy(xaCmodNoTypecheckP(cmod))) {
    return xaVlinSvMarkNotcDefs(ds, null);
  } else {
    return ds;
  }
}

/** Adds a `'vs` kst entry for a CW-dropped length-indexed typed vector parameter `(S tvec kind N)`. */
export function xaVlinSvCwDroppedVs(pn: unknown, g: unknown, ok: unknown, acc: unknown): unknown {
  if ((al_truthy(ok) &&
    stringp(pn) &&
    al_truthy(xaAirLCwStP(g)) &&
    al_eq(head(g), sym("s")) &&
    al_eq(nth(1n, g), sym("tvec")) &&
    numberp(nth(3n, g)))) {
    const sub = xaVlinSvKindSubtag(nth(2n, g));
    if (numberp(sub)) {
      return cons([pn, sym("vs"), cons(sub, nth(3n, g))], acc);
    } else {
      return acc;
    }
  } else {
    return acc;
  }
}

/** Resolves a predicate head symbol to the exact vector subtag it enforces (never `vecp`, which accepts raw structs). */
export function xaVlinSvPredHeadSubtag(hd: unknown, env: unknown, fnSigs: unknown): unknown {
  if ((!symbolp(hd))) {
    return null;
  } else {
    const raw = symbolToString(hd);
    const isAlias = xaBiAliasP(raw);
    const bn = (al_truthy(isAlias) ? xaBiName(raw) : raw);
    if (al_equal(raw, "__xa_plain_vec_p")) {
      return 104n;
    } else if (((!al_truthy(isAlias)) && (!(al_truthy(xaAirLKwFreeP(raw, env, fnSigs)))))) {
      return null;
    } else if (al_equal(bn, "f64-vecp")) {
      return 56n;
    } else if (al_equal(bn, "i64-vecp")) {
      return 136n;
    } else if (al_equal(bn, "f32-vecp")) {
      return 88n;
    } else if (al_equal(bn, "i32-vecp")) {
      return 184n;
    } else if (al_equal(bn, "u8-vecp")) {
      return 248n;
    } else {
      return null;
    }
  }
}

/** True when `e` is a call reading the exact element count of symbol `p` for vector family `sub`. */
export function xaVlinSvLenCallP(e: unknown, p: unknown, sub: unknown, env: unknown, fnSigs: unknown): unknown {
  return (
    pairp(e)
      ? (
        al_truthy(xaAirProperListP(e))
          ? (
            (xaListLen(e) === 2n)
              ? (
                symbolp(head(e))
                  ? (
                    al_eq(nth(1n, e), p)
                      ? (() => {
                        const raw = symbolToString(head(e));
                        const isAlias = xaBiAliasP(raw);
                        const bn = (al_truthy(isAlias) ? xaBiName(raw) : raw);
                        const ks = xaVlinSvSubtagKind(sub);
                        return (
                          al_truthy((al_truthy(isAlias) ? isAlias : xaAirLKwFreeP(raw, env, fnSigs)))
                            ? (al_equal(bn, "len") || (stringp(ks) && al_equal(bn, (ks + "-len"))))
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
}

/** Extracts constant non-negative length `N` from `(fx= (len p) N)` or `(= (len p) N)` (either operand order). */
export function xaVlinSvLenEqN(e: unknown, p: unknown, sub: unknown, env: unknown, fnSigs: unknown): unknown {
  if ((!(pairp(e) && al_truthy(xaAirProperListP(e)) && (xaListLen(e) === 3n) && symbolp(head(e))))) {
    return null;
  } else {
    const raw = symbolToString(head(e));
    const isAlias = xaBiAliasP(raw);
    const bn = (al_truthy(isAlias) ? xaBiName(raw) : raw);
    const a1 = nth(1n, e);
    const a2 = nth(2n, e);
    if (((al_truthy(isAlias) || al_truthy(xaAirLKwFreeP(raw, env, fnSigs))) &&
      (al_equal(bn, "fx=") || al_equal(bn, "=")))) {
      if ((al_truthy(xaVlinSvLenCallP(a1, p, sub, env, fnSigs)) &&
        numberp(a2) &&
        (!f64p(a2)) &&
        (a2 >= 0n) &&
        (a2 <= xaVlinSvMaxLen(sub)))) {
        return a2;
      } else if ((al_truthy(xaVlinSvLenCallP(a2, p, sub, env, fnSigs)) &&
        numberp(a1) &&
        (!f64p(a1)) &&
        (a1 >= 0n) &&
        (a1 <= xaVlinSvMaxLen(sub)))) {
        return a1;
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Recognizes an `if` test `(and (PRED p) (fx= (len p) N))` on an immutable local `p`, returning `(pname sub N)` or nil. */
export function xaVlinSvIfGuard(tst: unknown, env: unknown, fnSigs: unknown, st: unknown): unknown {
  if ((al_truthy(xaVlinSvNotcP(st)) ||
    (!(pairp(tst) &&
      al_truthy(xaAirProperListP(tst)) &&
      (xaListLen(tst) === 3n) &&
      symbolp(head(tst)) &&
      al_equal(symbolToString(head(tst)), "and") &&
      al_truthy(xaAirLKwFreeP("and", env, fnSigs)))))) {
    return null;
  } else {
    const g1 = nth(1n, tst);
    const g2 = nth(2n, tst);
    if ((!(pairp(g1) &&
      al_truthy(xaAirProperListP(g1)) &&
      (xaListLen(g1) === 2n) &&
      symbolp(nth(1n, g1)) &&
      (!(nth(1n, g1) === null)) &&
      (!(al_eq(nth(1n, g1), true)))))) {
      return null;
    } else {
      const p = nth(1n, g1);
      const pn = symbolToString(p);
      const vh = xaSbGetVal(pn, env);
      const sub = (stringp(vh) ? xaVlinSvPredHeadSubtag(head(g1), env, fnSigs) : null);
      const n = (numberp(sub) ? xaVlinSvLenEqN(g2, p, sub, env, fnSigs) : null);
      if (numberp(n)) {
        return [pn, sub, n];
      } else {
        return null;
      }
    }
  }
}

/** Installs a block-dominated `(sub . N)` proof at the entry of an `if` true branch without emitting extra IR. */
export function xaVlinSvApplyIfGuard(vg: unknown, env: unknown, st: unknown): unknown {
  const b = xaAirLStBname(st);
  if (((vg === null) || (!stringp(b)) || al_truthy(xaVlinSvNotcP(st)))) {
    return cons(env, st);
  } else {
    const curV = xaSbGetVal(nth(0n, vg), env);
    if ((!stringp(curV))) {
      return cons(env, st);
    } else {
      return cons(env, xaVlinSvPutVsDom(curV, nth(1n, vg), nth(2n, vg), b, st));
    }
  }
}

/** Notes a proven vector shape from a direct callee's single return-guard descriptor `(tvec kind N)` or `(tup N)`. */
export function xaVlinSvNoteRetguard(v: unknown, rg0: unknown, st: unknown): unknown {
  if (((!stringp(v)) || (!pairp(rg0)) || al_truthy(xaVlinSvNotcP(st)))) {
    return st;
  } else if ((al_eq(head(rg0), sym("tvec")) && numberp(nth(2n, rg0)))) {
    return xaVlinSvPutVs(v, xaVlinSvKindSubtag(nth(1n, rg0)), nth(2n, rg0), st);
  } else if ((al_eq(head(rg0), sym("tup")) && numberp(nth(1n, rg0)))) {
    return xaVlinSvPutVs(v, 104n, nth(1n, rg0), st);
  } else {
    return st;
  }
}

/** Notes proven vector shapes produced by `rt_b_*_vec_make` (constant length) and `rt_{b,fbip}_*_vec_set` (preserved). */
export function xaVlinSvNoteRtRes(rtName: unknown, vnames: unknown, resV: unknown, st: unknown): unknown {
  const rlen = (stringp(rtName) ? al_len(rtName) : 0n);
  if (((rlen < 12n) ||
    (!stringp(resV)) ||
    al_truthy(xaVlinSvNotcP(st)) ||
    (vnames === null) ||
    (!(al_truthy(stringEqAt(rtName, al_wrap((rlen - 9n)), "_vec_make")) ||
      al_truthy(stringEqAt(rtName, al_wrap((rlen - 8n)), "_vec_set")))))) {
    return st;
  } else {
    const msub = xaVlinSvMakeSubtag(rtName);
    if (numberp(msub)) {
      const n = xaVlinSvGetCi(head(vnames), st);
      if ((numberp(n) && (n >= 0n) && (n <= xaVlinSvMaxLen(msub)))) {
        return xaVlinSvPutVs(resV, msub, n, st);
      } else {
        return st;
      }
    } else {
      const ssub = xaVlinSvSetSubtag(rtName);
      if (numberp(ssub)) {
        const sv = xaVlinSvGetVs(head(vnames), st);
        if ((pairp(sv) && (head(sv) === ssub))) {
          return xaVlinSvPutVs(resV, ssub, tail(sv), st);
        } else {
          return st;
        }
      } else {
        return st;
      }
    }
  }
}

/** Loads boxed `val` elements `[idx, end)` from plain vector SSA `src`, prepending them in reverse onto `acc`. */
export function xaVlinSvLoadValElems(src: unknown, idx: unknown, end: unknown, acc: unknown, st: unknown): unknown {
  if ((idx >= end)) {
    return cons(acc, st);
  } else {
    const r = xaAirLEmit1(
      "ve",
      "val",
      "l.load",
      [[sym("imm-type"), "val"], [sym("var"), src], [sym("imm-i"), al_wrap((11n + al_wrap((8n * idx))))]],
      st
    );
    return xaVlinSvLoadValElems(src, al_wrap((idx + 1n)), end, cons([sym("var"), head(r)], acc), tail(r));
  }
}

/** Loads boxed `val` elements across `(src lo hi)` segments and constructs a fresh plain vector via `h.vec.new`. */
export function xaVlinSvEmitBoxedSegs(out: unknown, segs: unknown, acc: unknown, st: unknown): unknown {
  if ((segs === null)) {
    const r = xaAirLEmit1("vn", "val", "h.vec.new", reverse(acc), st);
    return cons(head(r), xaVlinSvPutVs(head(r), 104n, out, tail(r)));
  } else {
    const seg = head(segs);
    const lr = xaVlinSvLoadValElems(nth(0n, seg), nth(1n, seg), nth(2n, seg), acc, st);
    return xaVlinSvEmitBoxedSegs(out, tail(segs), head(lr), tail(lr));
  }
}

/** Copies `nbytes` from tagged vector `src` at `src-off` to untagged alloc `p` at `dst-off` using 8/4/1-byte moves. */
export function xaVlinSvCopyBytes(p: unknown, dstOff: unknown, src: unknown, srcOff: unknown, nbytes: unknown, st: unknown): unknown {
  if ((nbytes <= 0n)) {
    return st;
  } else if ((nbytes >= 8n)) {
    const lr = xaAirLEmit1(
      "vw",
      "i64",
      "l.load",
      [[sym("imm-type"), "i64"], [sym("var"), src], [sym("imm-i"), srcOff]],
      st
    );
    const st1 = xaAirLEmit0(
      "l.store",
      [[sym("imm-type"), "i64"], [sym("var"), p], [sym("imm-i"), dstOff], [sym("var"), head(lr)]],
      tail(lr)
    );
    return xaVlinSvCopyBytes(p, al_wrap((dstOff + 8n)), src, al_wrap((srcOff + 8n)), al_wrap((nbytes - 8n)), st1);
  } else if ((nbytes >= 4n)) {
    const lr = xaAirLEmit1(
      "vd",
      "i32",
      "l.load",
      [[sym("imm-type"), "i32"], [sym("var"), src], [sym("imm-i"), srcOff]],
      st
    );
    const st1 = xaAirLEmit0(
      "l.store",
      [[sym("imm-type"), "i32"], [sym("var"), p], [sym("imm-i"), dstOff], [sym("var"), head(lr)]],
      tail(lr)
    );
    return xaVlinSvCopyBytes(p, al_wrap((dstOff + 4n)), src, al_wrap((srcOff + 4n)), al_wrap((nbytes - 4n)), st1);
  } else {
    const lr = xaAirLEmit1(
      "vb",
      "i8",
      "l.load",
      [[sym("imm-type"), "i8"], [sym("var"), src], [sym("imm-i"), srcOff]],
      st
    );
    const st1 = xaAirLEmit0(
      "l.store",
      [[sym("imm-type"), "i8"], [sym("var"), p], [sym("imm-i"), dstOff], [sym("var"), head(lr)]],
      tail(lr)
    );
    return xaVlinSvCopyBytes(p, al_wrap((dstOff + 1n)), src, al_wrap((srcOff + 1n)), al_wrap((nbytes - 1n)), st1);
  }
}

/** Copies packed `(src byte-off nbytes)` segments sequentially into untagged alloc `p` starting at `dst-off`. */
export function xaVlinSvCopySegs(p: unknown, dstOff: unknown, segs: unknown, st: unknown): unknown {
  if ((segs === null)) {
    return st;
  } else {
    const seg = head(segs);
    const nb = nth(2n, seg);
    const st1 = xaVlinSvCopyBytes(p, dstOff, nth(0n, seg), nth(1n, seg), nb, st);
    return xaVlinSvCopySegs(p, al_wrap((dstOff + nb)), tail(segs), st1);
  }
}

/** Allocates a packed vector of `(sub . out)`, zeros any trailing padding word, copies `segs`, and tags with `(kind K)`. */
export function xaVlinSvEmitPackedSegs(sub: unknown, out: unknown, segs: unknown, st: unknown): unknown {
  const stride = xaVlinSvSubtagStride(sub);
  const kindStr = xaVlinSvSubtagKind(sub);
  const rawb = al_wrap((16n + al_wrap((out * stride))));
  const totb = (al_wrap((rawb + 7n)) & -8n);
  const hdr = al_wrap((al_wrap((totb * 256n)) + sub));
  const pr = xaAirLEmit1("vp", "ptr", "l.alloc", [[sym("imm-i"), totb], [sym("imm-i"), hdr]], st);
  const p = head(pr);
  const st1 = xaAirLEmit0(
    "l.store",
    [[sym("imm-type"), "i64"], [sym("var"), p], [sym("imm-i"), 8n], [sym("imm-i"), out]],
    tail(pr)
  );
  const st2 = (
    (rawb < totb)
      ? xaAirLEmit0(
        "l.store",
        [
          [sym("imm-type"), "i64"],
          [sym("var"), p],
          [sym("imm-i"), al_wrap((totb - 8n))],
          [sym("imm-i"), 0n]
        ],
        st1
      )
      : st1
  );
  const st3 = xaVlinSvCopySegs(p, 16n, segs, st2);
  const tr = xaAirLEmit1Facts(
    "vr",
    "val",
    "l.tag",
    [[sym("var"), p], [sym("imm-i"), 5n]],
    [["kind", kindStr]],
    st3
  );
  return cons(head(tr), xaVlinSvPutVs(head(tr), sub, out, tail(tr)));
}

/** Emits a small constant-length slice `[lo, hi)` of proven vector `(v, sub, n)` when within the inline cap, else nil. */
export function xaVlinSvTrySlice(v: unknown, sub: unknown, n: unknown, lo: unknown, hi: unknown, st: unknown): unknown {
  const out = ((numberp(lo) && numberp(hi)) ? (hi - lo) : -1n);
  const cap = ((sub === 104n) ? 12n : 16n);
  if ((numberp(lo) &&
    numberp(hi) &&
    (lo >= 0n) &&
    (lo <= hi) &&
    (hi <= n) &&
    (out >= 0n) &&
    (out <= cap))) {
    if ((sub === 104n)) {
      return xaVlinSvEmitBoxedSegs(out, [[v, lo, hi]], null, st);
    } else {
      const stride = xaVlinSvSubtagStride(sub);
      return xaVlinSvEmitPackedSegs(sub, out, [[v, al_wrap((11n + al_wrap((lo * stride)))), al_wrap((out * stride))]], st);
    }
  } else {
    return null;
  }
}

/** Attempts inline AIR-H lowering for small constant-length `vec-append`, `vec-sub`, `vec-take`, `vec-drop`, `vec-tail`. */
export function xaVlinSvTryCallRt(rtName: unknown, vnames: unknown, st: unknown): unknown {
  if ((al_truthy(xaVlinSvNotcP(st)) || (vnames === null))) {
    return null;
  } else if ((al_equal(rtName, "rt_b_vecx_append") && (xaListLen(vnames) === 2n))) {
    const va = nth(0n, vnames);
    const vb = nth(1n, vnames);
    const sa = xaVlinSvGetVs(va, st);
    const sb = xaVlinSvGetVs(vb, st);
    if ((pairp(sa) && pairp(sb) && (head(sa) === head(sb)) && (al_wrap((tail(sa) + tail(sb))) <= 12n))) {
      const sub = head(sa);
      const m = tail(sa);
      const n = tail(sb);
      const out = al_wrap((m + n));
      if ((sub === 104n)) {
        return xaVlinSvEmitBoxedSegs(out, [[va, 0n, m], [vb, 0n, n]], null, st);
      } else {
        const stride = xaVlinSvSubtagStride(sub);
        return xaVlinSvEmitPackedSegs(sub, out, [[va, 11n, al_wrap((m * stride))], [vb, 11n, al_wrap((n * stride))]], st);
      }
    } else {
      return null;
    }
  } else if ((al_equal(rtName, "rt_b_vecx_sub") && (xaListLen(vnames) === 3n))) {
    const sv = xaVlinSvGetVs(nth(0n, vnames), st);
    if (pairp(sv)) {
      return xaVlinSvTrySlice(nth(0n, vnames), head(sv), tail(sv), xaVlinSvGetCi(nth(1n, vnames), st), xaVlinSvGetCi(nth(2n, vnames), st), st);
    } else {
      return null;
    }
  } else if ((al_equal(rtName, "rt_b_vecx_take") && (xaListLen(vnames) === 2n))) {
    const sv = xaVlinSvGetVs(nth(0n, vnames), st);
    if (pairp(sv)) {
      return xaVlinSvTrySlice(nth(0n, vnames), head(sv), tail(sv), 0n, xaVlinSvGetCi(nth(1n, vnames), st), st);
    } else {
      return null;
    }
  } else if ((al_equal(rtName, "rt_b_vecx_drop") && (xaListLen(vnames) === 2n))) {
    const sv = xaVlinSvGetVs(nth(0n, vnames), st);
    if (pairp(sv)) {
      return xaVlinSvTrySlice(nth(0n, vnames), head(sv), tail(sv), xaVlinSvGetCi(nth(1n, vnames), st), tail(sv), st);
    } else {
      return null;
    }
  } else if ((al_equal(rtName, "rt_b_vecx_tail") && (xaListLen(vnames) === 1n))) {
    const sv = xaVlinSvGetVs(nth(0n, vnames), st);
    if (pairp(sv)) {
      return xaVlinSvTrySlice(nth(0n, vnames), head(sv), tail(sv), 1n, tail(sv), st);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Builds a closed-world frame `'vop` for constant-length vector append/slice builtins, or nil for other builtins. */
export function xaVlinSvCwFrame(bn: unknown, args: unknown, argc: unknown): unknown {
  if ((al_equal(bn, "vec-append") && (argc === 2n))) {
    return [sym("vop"), sym("append"), 0n, 0n, 2n];
  } else if ((al_equal(bn, "vec-tail") && (argc === 1n))) {
    return [sym("vop"), sym("tail"), 1n, 0n, 1n];
  } else if ((al_equal(bn, "vec-sub") &&
    (argc === 3n) &&
    numberp(nth(1n, args)) &&
    (!(f64p(nth(1n, args)))) &&
    numberp(nth(2n, args)) &&
    (!(f64p(nth(2n, args)))))) {
    return [sym("vop"), sym("sub"), nth(1n, args), nth(2n, args), 3n];
  } else if ((al_equal(bn, "vec-take") &&
    (argc === 2n) &&
    numberp(nth(1n, args)) &&
    (!(f64p(nth(1n, args)))))) {
    return [sym("vop"), sym("take"), 0n, nth(1n, args), 2n];
  } else if ((al_equal(bn, "vec-drop") &&
    (argc === 2n) &&
    numberp(nth(1n, args)) &&
    (!(f64p(nth(1n, args)))))) {
    return [sym("vop"), sym("drop"), nth(1n, args), 0n, 2n];
  } else {
    return null;
  }
}

/** Extracts `(air-kind . N)` from a closed-world fixed-length vector kind `(S tvec k N)` or plain-vec kind, else nil. */
export function xaVlinSvCwVecShape(k: unknown): unknown {
  if ((al_truthy(xaAirLCwStP(k)) &&
    al_eq(head(k), sym("s")) &&
    al_eq(nth(1n, k), sym("tvec")) &&
    numberp(nth(3n, k)))) {
    return cons(nth(2n, k), nth(3n, k));
  } else {
    const pl = xaAirLCwStPlainLen(k);
    if (numberp(pl)) {
      return cons("vec", pl);
    } else {
      return null;
    }
  }
}

/** Builds a closed-world fixed-length vector kind `(S tvec k N)` or `(S tup N)` for valid length `n`, else `'none`. */
export function xaVlinSvCwMkKind(k: unknown, n: unknown): unknown {
  const sub = xaVlinSvKindSubtag(k);
  if (((sub === null) || (n < 0n) || (n > xaVlinSvMaxLen(sub)))) {
    return sym("none");
  } else if (al_equal(k, "vec")) {
    return [sym("s"), sym("tup"), n];
  } else {
    return [sym("s"), sym("tvec"), k, n];
  }
}

/** Evaluates a `'vop` closed-world frame over kind stack `vs`, preserving exact `(S tvec k N)`/`(S tup N)` shapes. */
export function xaVlinSvCwStep(fr: unknown, vs: unknown, ctx: unknown): unknown {
  const op = nth(1n, fr);
  const a = nth(2n, fr);
  const b = nth(3n, fr);
  const pr = xaAirLCwTake(vs, nth(4n, fr), null);
  const ks = xaAirLCwK1All(head(pr), null);
  const k0 = head(ks);
  const s0 = xaVlinSvCwVecShape(k0);
  const res = (al_eq(k0, sym("bot")) ? sym("bot") : ((s0 === null) ? sym("none") : (al_eq(op, sym("append")) ? (() => {
    const s1 = xaVlinSvCwVecShape(nth(1n, ks));
    if ((pairp(s1) && al_equal(head(s0), head(s1)))) {
      return xaVlinSvCwMkKind(head(s0), (tail(s0) + tail(s1)));
    } else {
      return sym("none");
    }
  })() : (al_eq(op, sym("sub")) ? (((a >= 0n) && (a <= b) && (b <= tail(s0))) ? xaVlinSvCwMkKind(head(s0), (b - a)) : sym("none")) : (al_eq(op, sym("take")) ? (((b >= 0n) && (b <= tail(s0))) ? xaVlinSvCwMkKind(head(s0), b) : sym("none")) : ((al_eq(op, sym("drop")) || al_eq(op, sym("tail"))) ? (((a >= 0n) && (a <= tail(s0))) ? xaVlinSvCwMkKind(head(s0), (tail(s0) - a)) : sym("none")) : sym("none")))))));
  return cons(cons(res, tail(pr)), ctx);
}

