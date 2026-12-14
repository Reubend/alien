// [Alien pure view (ts) | 170 fns, 0 structs | 0 effectful]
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
function al_sub(s: any, i: any, j: any): any { // sub: byte-string slice. APPROXIMATE: a cut inside a multi-byte character decodes to U+FFFD (JS strings cannot hold raw bytes)
  if (typeof s !== "string") return s.slice(al_idx(i), al_idx(j));
  return new TextDecoder().decode(al_bytes(s).slice(al_idx(i), al_idx(j)));
}

/** Lowercased head name of a compound pattern, or "" for an atom or a non-symbol head. */
export function xaMpatHn(p: unknown): unknown {
  if ((pairp(p) && symbolp(head(p)) && (!(head(p) === null)))) {
    return stringDowncase(al_str(head(p)));
  } else {
    return "";
  }
}

/** True for a `(record ...)` pattern. */
export function xaMpatRecP(p: unknown): unknown {
  return al_equal(xaMpatHn(p), "record");
}

/** True for a `(: p T)` type pattern. */
export function xaMpatTyP(p: unknown): unknown {
  return al_equal(xaMpatHn(p), ":");
}

/**
 * Wraps a compiler-generated pure read so the generic checker types it `any` without typing the read itself:
 * probe reads may touch keys or slots a member of the scrutinee type lacks, and binder types come from markers.
 */
export function xaMpatMany(e: unknown): unknown {
  return [sym("__xa_uniq"), null, e, null, [sym("quote"), [sym("__xa_many")]]];
}

/** Builds a 4-slot typing marker `(__xa_uniq nil e nil (quote spec))`. */
export function xaMpatMark(e: unknown, spec: unknown): unknown {
  return [sym("__xa_uniq"), null, e, null, [sym("quote"), spec]];
}

/** Splits record pattern items into `(items . open-p)`, rejecting an `&open` that is not the last item. */
export function xaMpatRecItems(args: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return cons(reverse(acc), null);
  } else if ((pairp(args) === null)) {
    throw new Error("Match error: &open must end a record pattern");
  } else if (al_truthy(xaRecSymIsP(head(args), "&open"))) {
    if ((tail(args) === null)) {
      return cons(reverse(acc), true);
    } else {
      throw new Error("Match error: &open must end a record pattern");
    }
  } else {
    return xaMpatRecItems(tail(args), cons(head(args), acc));
  }
}

/** Raises the malformed record field diagnostic for field item `it`. */
export function xaMpatBadField(it: unknown): unknown {
  throw new Error(("Match error: malformed record field pattern " + (formatSexp(it) + ", expected (:k), (:k p), (:k :opt p) or (:k :opt binder default)")));
}

/** True for `t` and `nil`, the literal patterns that may never bind. */
export function xaMpatTnilP(x: unknown): unknown {
  return (
    (x === null)
      ? true
      : (al_eq(x, true) ? true : (symbolp(x) ? xaStrIn(stringDowncase(al_str(x)), "t", "nil") : null))
  );
}

/** Rejects a pun or a defaulted binder that would bind `t` or `nil`. */
export function xaMpatTnilErr(it: unknown, kstr: unknown, nm: unknown): unknown {
  throw new Error(("Match error: record pattern pun " + (formatSexp(it) + (" cannot bind " + (nm + ("; write (" + (kstr + " name)")))))));
}

/** Parses the defaulted field `(:k :opt x dflt)`, whose binder slot must be a variable symbol or `_`. */
export function xaMpatParseDflt(it: unknown, kstr: unknown): unknown {
  const x = nth(2n, it);
  if (al_truthy(xaMpatTnilP(x))) {
    return xaMpatTnilErr(it, kstr, ((x === null) ? "nil" : stringDowncase(al_str(x))));
  } else if (symbolp(x)) {
    return [kstr, "dflt", x, nth(3n, it)];
  } else {
    throw new Error(("Match error: record pattern default for " + (kstr + " needs a binder or _ (a refutable pattern cannot follow a default)")));
  }
}

/**
 * Parses one record pattern field into `(key mode sub dflt [pun])` with mode "req", "opt" or "dflt"; a pun's
 * sub-pattern is the binder named after the key, flagged so validation can reject a pun naming a variant.
 */
export function xaMpatParseField(it: unknown): unknown {
  if (((pairp(it) === null) || (xaProperListP(it) === null))) {
    return xaMpatBadField(it);
  } else {
    const k = head(it);
    const kstr = xaRecKwName(k);
    const n = xaListLen(it);
    if ((kstr === null)) {
      throw new Error(("Match error: record pattern key must be a keyword symbol, got " + formatSexp(k)));
    } else if (al_equal(n, 1n)) {
      const nm = stringDowncase(al_sub(kstr, 1n, al_len(kstr)));
      if (al_truthy(xaStrIn(nm, "t", "nil"))) {
        return xaMpatTnilErr(it, kstr, nm);
      } else {
        return [kstr, "req", stringToSymbol(nm), null, true];
      }
    } else if ((al_equal(n, 2n) && (xaRecSymIsP(nth(1n, it), ":opt") === null))) {
      return [kstr, "req", nth(1n, it), null];
    } else if ((al_equal(n, 3n) && al_truthy(xaRecSymIsP(nth(1n, it), ":opt")))) {
      return [kstr, "opt", nth(2n, it), null];
    } else if ((al_equal(n, 4n) && al_truthy(xaRecSymIsP(nth(1n, it), ":opt")))) {
      return xaMpatParseDflt(it, kstr);
    } else {
      return xaMpatBadField(it);
    }
  }
}

/** Parses field items in written order, rejecting a repeated key. */
export function xaMpatParseFields(items: unknown, seen: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return reverse(acc);
  } else {
    const f = xaMpatParseField(head(items));
    const k = head(f);
    if ((!(xaSbHasP(k, seen) === null))) {
      throw new Error(("Match error: duplicate record pattern key " + k));
    } else {
      return xaMpatParseFields(tail(items), xaAvlPut(k, true, seen), cons(f, acc));
    }
  }
}

/** Parses a record pattern into `(fields open-p)`; fields keep their written order. */
export function xaMpatParseRec(p: unknown): unknown {
  const ir = xaMpatRecItems(tail(p), null);
  return [xaMpatParseFields(head(ir), null, null), tail(ir)];
}

/** Validates a type pattern `(: p T)` and returns `(p . T)`. */
export function xaMpatParseTy(p: unknown): unknown {
  if ((al_truthy(xaProperListP(p)) && al_equal(xaListLen(p), 3n))) {
    return cons(nth(1n, p), nth(2n, p));
  } else {
    throw new Error(("Match error: type pattern expects (: pattern type), got " + formatSexp(p)));
  }
}

/** Sub-patterns of parsed record fields in written order. */
export function xaMpatFieldSubs(fs: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return reverse(acc);
  } else {
    return xaMpatFieldSubs(tail(fs), cons(nth(2n, head(fs)), acc));
  }
}

/** True when a parsed field list holds a defaulted field. */
export function xaMpatHasDfltP(fs: unknown): unknown {
  if ((fs === null)) {
    return null;
  } else if (al_equal(nth(1n, head(fs)), "dflt")) {
    return true;
  } else {
    return xaMpatHasDfltP(tail(fs));
  }
}

/**
 * Sub-patterns of a pattern: a record's field patterns (never keys or defaults), a type pattern's inner pattern
 * (never its type), every argument of another compound pattern, and none for literals.
 */
export function xaMpatKids(p: unknown): unknown {
  const hn = xaMpatHn(p);
  if ((al_equal(hn, "") || al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
    return null;
  } else if (al_equal(hn, "record")) {
    return xaMpatFieldSubs(head(xaMpatParseRec(p)), null);
  } else if (al_equal(hn, ":")) {
    return [head(xaMpatParseTy(p))];
  } else if (al_truthy(xaProperListP(tail(p)))) {
    return tail(p);
  } else {
    return null;
  }
}

/** Pushes `(kid . flag)` frames so the first kid is processed first. */
export function xaMpatPushKids(rks: unknown, flag: unknown, rem: unknown): unknown {
  if ((rks === null)) {
    return rem;
  } else {
    return xaMpatPushKids(tail(rks), flag, cons(cons(head(rks), flag), rem));
  }
}

/**
 * Validates every record and type pattern inside a pattern: shapes, keys, defaults only on binders and never
 * under an `or`, and no pun or defaulted binder naming a variant. Frames are `(pattern . under-or-p)`.
 */
export function xaMpatValidateLoop(stk: unknown, stbl: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else {
    const p = head(head(stk));
    const inor = tail(head(stk));
    const rem = tail(stk);
    const hn = xaMpatHn(p);
    if (al_equal(hn, "record")) {
      const fs = head(xaMpatParseRec(p));
      const _vb = xaMpatChkVarBinders(fs, stbl);
      if ((al_truthy(inor) && al_truthy(xaMpatHasDfltP(fs)))) {
        throw new Error("Match error: record pattern defaults are not allowed inside an or pattern");
      } else {
        return xaMpatValidateLoop(xaMpatPushKids(reverse(xaMpatFieldSubs(fs, null)), inor, rem), stbl);
      }
    } else if (al_equal(hn, "or")) {
      return xaMpatValidateLoop(xaMpatPushKids(reverse(xaMpatKids(p)), true, rem), stbl);
    } else {
      return xaMpatValidateLoop(xaMpatPushKids(reverse(xaMpatKids(p)), inor, rem), stbl);
    }
  }
}

/**
 * Rejects a pun or a defaulted binder whose name is a variant: as a pattern symbol it would test the variant
 * instead of binding the field.
 */
export function xaMpatChkVarBinders(fs: unknown, stbl: unknown): unknown {
  if ((fs === null)) {
    return true;
  } else if (al_truthy((() => {
    const f = head(fs);
    return (
      al_truthy(al_or(nth(4n, f), () => al_equal(nth(1n, f), "dflt")))
        ? (
          symbolp(nth(2n, f)) &&
          (
            al_bool((!(nth(2n, f) === null))) &&
            pairp(xaSbGetVal(("__data_var:" + stringDowncase(al_str(nth(2n, f)))), stbl))
          )
        )
        : null
    );
  })())) {
    const f = head(fs);
    if (al_truthy(nth(4n, f))) {
      throw new Error(("Match error: record pattern pun (" + (head(f) + (") names a variant; write (" + (head(f) + " name)")))));
    } else {
      throw new Error(("Match error: record pattern default for " + (head(f) + " needs a binder or _ (a variant is not a binder)")));
    }
  } else {
    return xaMpatChkVarBinders(tail(fs), stbl);
  }
}

/**
 * Explicit-stack scan for a record pattern (`want-rec`) or for any record or type pattern; never parses, so it
 * is safe on malformed input.
 */
export function xaMpatHasLoop(stk: unknown, wantRec: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const p = head(stk);
    const rem = tail(stk);
    const hn = xaMpatHn(p);
    if (al_equal(hn, "record")) {
      return true;
    } else if (al_equal(hn, ":")) {
      if (al_truthy(wantRec)) {
        return xaMpatHasLoop((pairp(tail(p)) ? cons(nth(1n, p), rem) : rem), wantRec);
      } else {
        return true;
      }
    } else if ((al_equal(hn, "") || al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
      return xaMpatHasLoop(rem, wantRec);
    } else if (al_truthy(xaProperListP(tail(p)))) {
      return xaMpatHasLoop(xaRevPrepend(tail(p), rem), wantRec);
    } else {
      return xaMpatHasLoop(rem, wantRec);
    }
  }
}

/** True when a pattern contains a record or type pattern at any depth. */
export function xaMpatRichP(p: unknown): unknown {
  return xaMpatHasLoop([p], null);
}

/** True when a pattern contains a record pattern at any depth. */
export function xaMpatHasRecP(p: unknown): unknown {
  return xaMpatHasLoop([p], true);
}

/**
 * Explicit-stack rewrite of a pattern for the existing scanners. Mode "dup" keeps binders (a record becomes a
 * `vec` pattern over its field sub-patterns, a type pattern its inner pattern); mode "mat" replaces every record
 * and type pattern with a refutable literal, so the ADT matrix never counts them as covering.
 */
export function xaMpatViewEval(p: unknown, mode: unknown, kstk: unknown): unknown {
  const hn = xaMpatHn(p);
  if ((al_equal(hn, "") ||
    al_equal(hn, "quote") ||
    al_equal(hn, "__xa_vec_lit") ||
    (xaProperListP(p) === null))) {
    return xaMpatViewCont(p, mode, kstk);
  } else if ((al_equal(mode, "mat") && (al_equal(hn, "record") || al_equal(hn, ":")))) {
    return xaMpatViewCont([sym("quote"), sym("__xa_rich")], mode, kstk);
  } else if (al_equal(hn, ":")) {
    return xaMpatViewEval(head(xaMpatParseTy(p)), mode, kstk);
  } else if (al_equal(hn, "record")) {
    return xaMpatViewList(sym("vec"), xaMpatFieldSubs(head(xaMpatParseRec(p)), null), mode, kstk);
  } else {
    return xaMpatViewList(head(p), tail(p), mode, kstk);
  }
}

/** Starts the rewrite of the items of a compound pattern headed by `hd`. */
export function xaMpatViewList(hd: unknown, items: unknown, mode: unknown, kstk: unknown): unknown {
  if ((items === null)) {
    return xaMpatViewCont([hd], mode, kstk);
  } else {
    return xaMpatViewEval(head(items), mode, cons([[hd], tail(items)], kstk));
  }
}

/** Continuation of `xa-mpat-view-eval`, rebuilding each compound pattern once its items are rewritten. */
export function xaMpatViewCont(val: unknown, mode: unknown, kstk: unknown): unknown {
  if ((kstk === null)) {
    return val;
  } else {
    const fr = head(kstk);
    const ndone = cons(val, nth(0n, fr));
    const todo = nth(1n, fr);
    if (pairp(todo)) {
      return xaMpatViewEval(head(todo), mode, cons([ndone, tail(todo)], tail(kstk)));
    } else {
      return xaMpatViewCont(reverse(ndone), mode, tail(kstk));
    }
  }
}

/** Rewrites the pattern of every split clause `(pat hasg guard body)` into its legacy view. */
export function xaMpatViewScls(scls: unknown, mode: unknown, acc: unknown): unknown {
  if ((scls === null)) {
    return reverse(acc);
  } else {
    const cl = head(scls);
    return xaMpatViewScls(tail(scls), mode, cons(cons(xaMpatViewEval(head(cl), mode, null), tail(cl)), acc));
  }
}

/** Binder symbols of a pattern in a stable order (first `or` alternative), read from its binder-preserving view. */
export function xaMpatBinders(p: unknown, allowAdt: unknown, stbl: unknown): unknown {
  const vw = xaMpatViewEval(p, "dup", null);
  return xaMacStrsToSyms(
    reverse(xaMacAvlValsStk([xaMacPatFlatVarsLoop([vw], allowAdt, stbl, null)], null)),
    null
  );
}

/** Rebuilds a record field item around a rewritten sub-pattern `s`. */
export function xaMpatFieldItem(f: unknown, s: unknown): unknown {
  const k = stringToSymbol(head(f));
  const mode = nth(1n, f);
  if (al_equal(mode, "req")) {
    return [k, s];
  } else if (al_equal(mode, "opt")) {
    return [k, sym(":opt"), s];
  } else {
    return [k, sym(":opt"), s, nth(3n, f)];
  }
}

/** Rebuilds record field items from parsed fields and rewritten sub-patterns (same order). */
export function xaMpatFieldItems(fs: unknown, subs: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return reverse(acc);
  } else {
    return xaMpatFieldItems(tail(fs), tail(subs), cons(xaMpatFieldItem(head(fs), head(subs)), acc));
  }
}

/** Splits a compound pattern into `(data . kids)`: data is `("gen" hd)`, `(":" hd T)` or `("rec" hd fields open)`. */
export function xaMpatDecompose(p: unknown): unknown {
  const hn = xaMpatHn(p);
  if (al_equal(hn, ":")) {
    const pt = xaMpatParseTy(p);
    return cons([":", head(p), tail(pt)], [head(pt)]);
  } else if (al_equal(hn, "record")) {
    const pr = xaMpatParseRec(p);
    return cons(["rec", head(p), head(pr), nth(1n, pr)], xaMpatFieldSubs(head(pr), null));
  } else {
    return cons(["gen", head(p)], tail(p));
  }
}

/** Inverse of `xa-mpat-decompose` over rewritten kids. */
export function xaMpatRecompose(data: unknown, kids: unknown): unknown {
  const kind = head(data);
  if (al_equal(kind, ":")) {
    return [nth(1n, data), head(kids), nth(2n, data)];
  } else if (al_equal(kind, "rec")) {
    const items = xaMpatFieldItems(nth(2n, data), kids, null);
    return cons(nth(1n, data), (al_truthy(nth(3n, data)) ? xaAppendFast(items, [sym("&open")]) : items));
  } else {
    return cons(nth(1n, data), kids);
  }
}

/** Prepends every alternative of one child to one partial reversed kid list. */
export function xaMpatCrossOne(part: unknown, alts: unknown, acc: unknown): unknown {
  if ((alts === null)) {
    return acc;
  } else {
    return xaMpatCrossOne(part, tail(alts), cons(cons(head(alts), part), acc));
  }
}

/** Cartesian step: extends every partial kid list with every alternative of the next child (capped at 128). */
export function xaMpatCross(parts: unknown, alts: unknown, acc: unknown): unknown {
  if ((xaListLen(acc) > 128n)) {
    throw new Error("Match error: or-pattern expansion exceeds 128 branches");
  } else if ((parts === null)) {
    return reverse(acc);
  } else {
    return xaMpatCross(tail(parts), alts, xaMpatCrossOne(head(parts), alts, acc));
  }
}

/** Recomposes every partial kid list into a full pattern. */
export function xaMpatRecomposeAll(data: unknown, parts: unknown, acc: unknown): unknown {
  if ((parts === null)) {
    return reverse(acc);
  } else {
    return xaMpatRecomposeAll(data, tail(parts), cons(xaMpatRecompose(data, reverse(head(parts))), acc));
  }
}

/**
 * Explicit-stack expansion of a pattern into its `or`-free alternatives, descending only into sub-pattern
 * positions (never types, keys or defaults).
 */
export function xaMpatAltsEval(p: unknown, kstk: unknown): unknown {
  const hn = xaMpatHn(p);
  if ((al_equal(hn, "") ||
    al_equal(hn, "quote") ||
    al_equal(hn, "__xa_vec_lit") ||
    (xaProperListP(p) === null))) {
    return xaMpatAltsCont([p], kstk);
  } else if (al_equal(hn, "or")) {
    if ((tail(p) === null)) {
      return xaMpatAltsCont(null, kstk);
    } else {
      return xaMpatAltsEval(nth(1n, p), cons(["or", null, tail(tail(p))], kstk));
    }
  } else {
    const dk = xaMpatDecompose(p);
    if ((tail(dk) === null)) {
      return xaMpatAltsCont([p], kstk);
    } else {
      return xaMpatAltsEval(head(tail(dk)), cons(["cmp", head(dk), [null], tail(tail(dk))], kstk));
    }
  }
}

/** Continuation of `xa-mpat-alts-eval` combining child alternatives. */
export function xaMpatAltsCont(val: unknown, kstk: unknown): unknown {
  if ((kstk === null)) {
    return val;
  } else {
    const fr = head(kstk);
    const rem = tail(kstk);
    if (al_equal(head(fr), "or")) {
      const acc = xaAppendFast(nth(1n, fr), val);
      const todo = nth(2n, fr);
      if ((xaListLen(acc) > 128n)) {
        throw new Error("Match error: or-pattern expansion exceeds 128 branches");
      } else if ((todo === null)) {
        return xaMpatAltsCont(acc, rem);
      } else {
        return xaMpatAltsEval(head(todo), cons(["or", acc, tail(todo)], rem));
      }
    } else {
      const parts = xaMpatCross(nth(2n, fr), val, null);
      const todo = nth(3n, fr);
      if ((todo === null)) {
        return xaMpatAltsCont(xaMpatRecomposeAll(nth(1n, fr), parts, null), rem);
      } else {
        return xaMpatAltsEval(head(todo), cons(["cmp", nth(1n, fr), parts, tail(todo)], rem));
      }
    }
  }
}

/** Raises the no-runtime-test diagnostic for a raw type (a type parameter, an unknown name, `values`, ...). */
export function xaMpatUntestable(rt: unknown): unknown {
  throw new Error(("Match error: type pattern cannot test " + formatSexp(rt)));
}

/** Shadow-proof 61-bit fixnum test, the `i64` spelling of `xa-inline-type-guard-base`. */
export function xaMpatFixTest(v: unknown): unknown {
  return [
    sym("and"),
    [sym("__xa_b_numberp"), v],
    [sym("__xa_b_not"), [sym("__xa_b_f64p"), v]],
    [sym("__xa_b_>="), v, -1152921504606846976n],
    [sym("__xa_b_<="), v, 1152921504606846975n]
  ];
}

/**
 * Test for a builtin type name (bare containers test their kind only); nil when `nm` is not a builtin. `bool` is
 * strict everywhere: exactly `t` or `nil`.
 */
export function xaMpatTtPrim(nm: unknown, v: unknown): unknown {
  if (al_equal(nm, "any")) {
    return true;
  } else if (al_truthy(xaStrIn(nm, "i64", "fixnum"))) {
    return xaMpatFixTest(v);
  } else if (al_truthy(xaStrIn(nm, "int", "integer"))) {
    return [sym("and"), [sym("__xa_b_numberp"), v], [sym("__xa_b_not"), [sym("__xa_b_f64p"), v]]];
  } else if (al_truthy(xaStrIn(nm, "num", "number"))) {
    return [sym("or"), [sym("__xa_b_numberp"), v], [sym("__xa_b_f64p"), v]];
  } else if (al_truthy(xaStrIn(nm, "f64", "float"))) {
    return [sym("__xa_b_f64p"), v];
  } else if (al_truthy(xaStrIn(nm, "str", "string"))) {
    return [sym("__xa_b_stringp"), v];
  } else if (al_truthy(xaStrIn(nm, "sym", "symbol"))) {
    return [sym("__xa_b_symbolp"), v];
  } else if (al_truthy(xaStrIn(nm, "bool", "boolean"))) {
    return [sym("or"), [sym("__xa_b_eq"), v, [sym("quote"), true]], [sym("__xa_b_null"), v]];
  } else if (al_equal(nm, "nil")) {
    return [sym("__xa_b_null"), v];
  } else if (al_equal(nm, "list")) {
    return [sym("or"), [sym("__xa_b_null"), v], [sym("__xa_b_pairp"), v]];
  } else if (al_equal(nm, "pair")) {
    return [sym("__xa_b_pairp"), v];
  } else if (al_truthy(xaStrIn(nm, "vec", "vector", "tuple"))) {
    return [sym("__xa_b_vecp"), v];
  } else if (al_equal(nm, "map")) {
    return [sym("__xa_b_mapp"), v];
  } else if (al_truthy(xaStrIn(nm, "fn", "function"))) {
    return [sym("__xa_b_functionp"), v];
  } else if (al_truthy(xaStrIn(
    nm,
    "slice",
    "strbuf",
    "ext-bytes",
    "mut-bytes",
    "pid",
    "future",
    "pvec",
    "i64-vec",
    "f64-vec",
    "f32-vec",
    "i32-vec",
    "u8-vec"
  ))) {
    return xaInlineTypeGuardBase(v, nm, null);
  } else {
    return null;
  }
}

/** A list of `n` wildcard patterns. */
export function xaMpatWilds(n: unknown, acc: unknown): unknown {
  if ((n <= 0n)) {
    return acc;
  } else {
    return xaMpatWilds((n - 1n), cons(sym("_"), acc));
  }
}

/** Disjunction of the header tests of every variant of a data type record `drec` over symbol `v`. */
export function xaMpatTtVariants(vmeta: unknown, v: unknown, stbl: unknown, gid: unknown, acc: unknown): unknown {
  if ((vmeta === null)) {
    return cons(xaMacMkOr(reverse(acc)), gid);
  } else {
    const ent = head(vmeta);
    const vs = stringToSymbol(head(ent));
    const nf = xaListLen(nth(2n, ent));
    const tr = xaMacPtEval((al_equal(nf, 0n) ? vs : cons(vs, xaMpatWilds(nf, null))), v, true, null, stbl, gid);
    return xaMpatTtVariants(tail(vmeta), v, stbl, tail(tr), cons(head(tr), acc));
  }
}

/**
 * Header test of a nominal named `nm` (data type: any variant; struct: its header, including raw unboxed
 * structs), or nil when `nm` names neither.
 */
export function xaMpatTtNominal(nm: unknown, v: unknown, stbl: unknown, gid: unknown): unknown {
  const drec = xaSbGetVal(("__data_type:" + nm), stbl);
  const shit = xaAvlGet(nm, stbl);
  if (pairp(drec)) {
    return xaMpatTtVariants(nth(2n, drec), v, stbl, gid, null);
  } else if (((!(shit === null)) &&
    pairp(tail(shit)) &&
    symbolp(head(tail(shit))) &&
    numberp(tail(tail(shit))))) {
    return xaMacPtEval(cons(stringToSymbol(nm), xaMpatWilds(tail(tail(shit)), null)), v, null, null, stbl, gid);
  } else {
    return null;
  }
}

/** Test of a type name: a declared nominal shadows only `num` / `number`; otherwise builtins first. */
export function xaMpatTtName(rt: unknown, v: unknown, stbl: unknown, gid: unknown): unknown {
  const nm = stringDowncase(al_str(rt));
  const nom = (
    ((xaBuiltinTypeNameP(nm) === null) || al_truthy(xaNumPrimNameP(nm)))
      ? xaMpatTtNominal(nm, v, stbl, gid)
      : null
  );
  if ((!(nom === null))) {
    return nom;
  } else {
    const pt = xaMpatTtPrim(nm, v);
    if ((pt === null)) {
      return xaMpatUntestable(rt);
    } else {
      return cons(pt, gid);
    }
  }
}

/** True for an inline refinement spec `(Base binder pred ...)` over a builtin base. */
export function xaMpatRefineFormP(rt: unknown): unknown {
  return (
    al_truthy(xaProperListP(rt))
      ? (
        (xaListLen(rt) >= 3n)
          ? (
            symbolp(head(rt))
              ? (
                symbolp(nth(1n, rt))
                  ? (
                    (!(nth(1n, rt) === null))
                      ? (
                        pairp(nth(2n, rt))
                          ? (() => {
                            const s = stringDowncase(al_str(head(rt)));
                            return ((xaRefParamHeadP(s) === null) ? al_or(xaBuiltinTypeNameP(s), () => xaNumPrimNameP(s)) : null);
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
}

/** Starts the record type test over symbol `v`: `(and (mapp v) (let* (probes) (and field-tests... count)))`. */
export function xaMpatTtRecStart(rt: unknown, v: unknown, stbl: unknown, gid: unknown, kstk: unknown): unknown {
  const pr = xaRecParse(rt);
  const fr = ["rec", v, nth(0n, pr), null, null, 0n, null, al_bool((!(al_truthy(nth(1n, pr))))), null];
  return xaMpatTtRecNext(fr, stbl, gid, kstk);
}

/** Emits the probes of the next record field and evaluates its type test, or finishes the record test. */
export function xaMpatTtRecNext(fr: unknown, stbl: unknown, gid: unknown, kstk: unknown): unknown {
  const v = nth(1n, fr);
  const fields = nth(2n, fr);
  if ((fields === null)) {
    return xaMpatTtCont(xaMpatTtRecDone(fr), stbl, gid, kstk);
  } else {
    const f = head(fields);
    const qk = [sym("quote"), stringToSymbol(head(f))];
    const g1 = xaMacGensym(gid);
    const g2 = xaMacGensym(tail(g1));
    const r = head(g1);
    const h = head(g2);
    const bnds = cons(
      [h, [sym("if"), r, true, xaMpatMany([sym("__xa_b_map-has"), v, qk])]],
      cons([r, xaMpatMany([sym("__xa_b_map-get"), v, qk])], nth(4n, fr))
    );
    const nfr = [
      "rec",
      v,
      tail(fields),
      nth(3n, fr),
      bnds,
      nth(5n, fr),
      nth(6n, fr),
      nth(7n, fr),
      [r, h, nth(1n, f)]
    ];
    return xaMpatTtEval(nth(2n, f), r, stbl, tail(g2), cons(nfr, kstk));
  }
}

/** Closes a record test frame into its final expression. */
export function xaMpatTtRecDone(fr: unknown): unknown {
  const v = nth(1n, fr);
  const conj = nth(3n, fr);
  const cnt = xaMpatCountExpr(nth(5n, fr), nth(6n, fr));
  const conj2 = (
    al_truthy(nth(7n, fr))
      ? cons([sym("__xa_b_fx="), xaMpatMany([sym("__xa_b_map-len"), v]), cnt], conj)
      : conj
  );
  const body = xaMacMkAnd(reverse(conj2));
  if (((nth(4n, fr) === null) && al_eq(body, true))) {
    return [sym("__xa_b_mapp"), v];
  } else {
    return [sym("and"), [sym("__xa_b_mapp"), v], [sym("let*"), reverse(nth(4n, fr)), body]];
  }
}

/** Expected `map-len` of a closed record: `nreq` plus one for each presence flag in `hs` that holds. */
export function xaMpatCountExpr(nreq: unknown, hs: unknown): unknown {
  if ((hs === null)) {
    return nreq;
  } else {
    return xaMpatCountExpr([sym("__xa_b_fx+"), nreq, [sym("if"), head(hs), 1n, 0n]], tail(hs));
  }
}

/** Explicit-stack builder of the runtime test of raw type `rt` over symbol `v`; returns `(expr . gid)`. */
export function xaMpatTtEval(rt: unknown, v: unknown, stbl: unknown, gid: unknown, kstk: unknown): unknown {
  if ((rt === null)) {
    return xaMpatTtCont([sym("__xa_b_null"), v], stbl, gid, kstk);
  } else if ((symbolp(rt) && al_truthy(xaTrdynNameP(stringDowncase(al_str(rt)))))) {
    return xaTrdynPatUntestable(stringDowncase(al_str(rt)));
  } else if ((pairp(rt) && symbolp(head(rt)) && al_truthy(xaTrdynNameP(stringDowncase(al_str(head(rt))))))) {
    return xaTrdynPatUntestable(stringDowncase(al_str(head(rt))));
  } else if ((!(xaNtStepName(rt, stbl) === null))) {
    return xaMpatTtCont(xaNtRepTest(v, head(xaNtRep(xaNtStepName(rt, stbl), stbl)), stbl), stbl, gid, kstk);
  } else if (symbolp(rt)) {
    const r = xaMpatTtName(rt, v, stbl, gid);
    return xaMpatTtCont(head(r), stbl, tail(r), kstk);
  } else if ((pairp(rt) && symbolp(head(rt)) && (!(head(rt) === null)))) {
    const hs = stringDowncase(al_str(head(rt)));
    if (al_equal(hs, "quote")) {
      return xaMpatTtCont(xaSymGuardAst(v, xaSymTypeQuoteName(rt)), stbl, gid, kstk);
    } else if (al_equal(hs, "or")) {
      if ((tail(rt) === null)) {
        return xaMpatTtCont(null, stbl, gid, kstk);
      } else {
        return xaMpatTtEval(nth(1n, rt), v, stbl, gid, cons(["or", null, tail(tail(rt)), v], kstk));
      }
    } else if (al_equal(hs, "?")) {
      if (pairp(tail(rt))) {
        return xaMpatTtEval(nth(1n, rt), v, stbl, gid, cons(["opt", v], kstk));
      } else {
        return xaMpatUntestable(rt);
      }
    } else if (al_truthy(xaRecTypeP(rt))) {
      return xaMpatTtRecStart(rt, v, stbl, gid, kstk);
    } else if (al_equal(hs, "__xa_refined")) {
      return xaMpatTtEval(nth(1n, rt), v, stbl, gid, kstk);
    } else if ((al_equal(hs, "struct") && pairp(tail(rt)) && symbolp(nth(1n, rt)) && (tail(tail(rt)) === null))) {
      return xaMpatTtEval(nth(1n, rt), v, stbl, gid, kstk);
    } else if ((!(xaVecnParse(rt) === null))) {
      const vk = nth(0n, xaVecnParse(rt));
      return xaMpatTtCont((al_equal(vk, "vec") ? [sym("__xa_b_vecp"), v] : xaMpatTtPrim(vk, v)), stbl, gid, kstk);
    } else if (al_truthy(xaTypeIsUniqueP(rt))) {
      return xaMpatTtEval(stringToSymbol(xaTypeUniqueBase(rt)), v, stbl, gid, kstk);
    } else if (al_truthy(xaMpatRefineFormP(rt))) {
      return xaMpatTtEval(head(rt), v, stbl, gid, kstk);
    } else if (al_truthy(xaStrIn(
      hs,
      "vec",
      "vector",
      "list",
      "map",
      "pvec",
      "pair",
      "tuple",
      "pid",
      "future",
      "fn",
      "function"
    ))) {
      return xaMpatTtCont(xaMpatTtPrim(hs, v), stbl, gid, kstk);
    } else {
      const nom = xaMpatTtNominal(hs, v, stbl, gid);
      if ((nom === null)) {
        return xaMpatUntestable(rt);
      } else {
        return xaMpatTtCont(head(nom), stbl, tail(nom), kstk);
      }
    }
  } else {
    return xaMpatUntestable(rt);
  }
}

/** Continuation of `xa-mpat-tt-eval`: `or` disjunctions, `?` wrappers and record field conjuncts. */
export function xaMpatTtCont(val: unknown, stbl: unknown, gid: unknown, kstk: unknown): unknown {
  if ((kstk === null)) {
    return cons(val, gid);
  } else {
    const fr = head(kstk);
    const rem = tail(kstk);
    const kind = head(fr);
    if (al_equal(kind, "or")) {
      const done = cons(val, nth(1n, fr));
      const todo = nth(2n, fr);
      if ((todo === null)) {
        return xaMpatTtCont(xaMacMkOr(reverse(done)), stbl, gid, rem);
      } else {
        return xaMpatTtEval(head(todo), nth(3n, fr), stbl, gid, cons(["or", done, tail(todo), nth(3n, fr)], rem));
      }
    } else if (al_equal(kind, "opt")) {
      return xaMpatTtCont((al_eq(val, true) ? true : [sym("or"), [sym("__xa_b_null"), nth(1n, fr)], val]), stbl, gid, rem);
    } else {
      const cur = nth(8n, fr);
      const h = nth(1n, cur);
      const req = nth(2n, cur);
      const conj = (al_truthy(req) ? cons((al_eq(val, true) ? h : [sym("and"), h, val]), nth(3n, fr)) : (al_eq(val, true) ? nth(3n, fr) : cons([sym("if"), h, val, true], nth(3n, fr))));
      const nreq = (al_truthy(req) ? (nth(5n, fr) + 1n) : nth(5n, fr));
      const hs = (al_truthy(req) ? nth(6n, fr) : cons(h, nth(6n, fr)));
      const nfr = ["rec", nth(1n, fr), nth(2n, fr), conj, nth(4n, fr), nreq, hs, nth(7n, fr), null];
      return xaMpatTtRecNext(nfr, stbl, gid, rem);
    }
  }
}

/** Runtime test of raw type `rt` over symbol `v`; returns `(expr . gid)`. */
export function xaMpatTypeTest(rt: unknown, v: unknown, stbl: unknown, gid: unknown): unknown {
  return xaMpatTtEval(rt, v, stbl, gid, null);
}

/** True for the wildcard symbol `_`. */
export function xaMpatWildP(p: unknown): unknown {
  return (symbolp(p) && (al_bool((!(p === null))) && al_equal(al_str(p), "_")));
}

/** Field descriptor marker: the static type of field `kstr` of the map described by `msdx` in `mode`, narrowed by `rsum`. */
export function xaMpatFsdx(msdx: unknown, kstr: unknown, mode: unknown, pri: unknown, rsum: unknown): unknown {
  return xaMpatMark(null, [sym("__xa_mfld"), msdx, stringToSymbol(kstr), mode, pri, rsum]);
}

/**
 * Pushes `(0 kid v sdx nil)` items for slot reads of kids (skipping wildcards), binding each read to a temporary;
 * `rd` builds the runtime read of slot `i` and `sd` its descriptor. Returns `(stk steps gid)`.
 */
export function xaMpatPcSlots(kids: unknown, i: unknown, v: unknown, sdx: unknown, rds: unknown, sds: unknown, stk: unknown, steps: unknown, gid: unknown): unknown {
  if ((kids === null)) {
    return [stk, steps, gid];
  } else {
    const k = head(kids);
    if (al_truthy(xaMpatWildP(k))) {
      return xaMpatPcSlots(tail(kids), (i + 1n), v, sdx, tail(rds), tail(sds), stk, steps, gid);
    } else {
      const gp = xaMacGensym(gid);
      const tmp = head(gp);
      return xaMpatPcSlots(tail(kids), (i + 1n), v, sdx, tail(rds), tail(sds), cons([0n, k, tmp, head(sds), null], stk), cons([sym("b"), tmp, xaMpatMany(head(rds))], steps), tail(gp));
    }
  }
}

/** Slot reads `(vec-ref v i)` for i from `i0` over `n` kids, plus their descriptors over `sdx`. */
export function xaMpatVrefReads(n: unknown, i: unknown, v: unknown, acc: unknown): unknown {
  if ((n <= 0n)) {
    return reverse(acc);
  } else {
    return xaMpatVrefReads((n - 1n), (i + 1n), v, cons([sym("__xa_b_vec-ref"), v, i], acc));
  }
}

/** Descriptors of variant field reads: `(let ((vs <sdx narrowed to D>)) <typed field read>)` per field. */
export function xaMpatVarSds(n: unknown, i: unknown, vs: unknown, nsdx: unknown, vname: unknown, stbl: unknown, acc: unknown): unknown {
  if ((n <= 0n)) {
    return reverse(acc);
  } else {
    return xaMpatVarSds((n - 1n), (i + 1n), vs, nsdx, vname, stbl, cons([sym("let"), [[vs, nsdx]], xaMacAdtFldProj(vs, i, vname, stbl)], acc));
  }
}

/** Reverses kid items so the first kid is processed first. */
export function xaMpatRevItems(stk0: unknown, stk: unknown): unknown {
  if ((stk0 === null)) {
    return stk;
  } else {
    return xaMpatRevItems(tail(stk0), cons(head(stk0), stk));
  }
}

/**
 * Compiles a struct or variant pattern: header test, then one temporary per non-wildcard field. The fields read a
 * value narrowed by a marker naming the variant (or the struct) and the priors `apri` of a top-level position, so the
 * checker decides its admissibility as it does a typed match's variant or struct arm (a vector forging the header, a
 * newtype over the nominal); a struct's fields then read that narrowed value.
 */
export function xaMpatPcNominal(p: unknown, v: unknown, sdx: unknown, apri: unknown, rem: unknown, steps: unknown, gid: unknown, ctx: unknown): unknown {
  const stbl = nth(3n, ctx);
  const hn = xaMpatHn(p);
  const args = tail(p);
  const shit = xaAvlGet(hn, stbl);
  const vrec = ((shit === null) ? xaSbGetVal(("__data_var:" + hn), stbl) : null);
  const nf = ((!(shit === null)) ? tail(tail(shit)) : (pairp(vrec) ? xaListLen(nth(3n, vrec)) : -1n));
  if (((nf < 0n) || (!(al_equal(nf, xaListLen(args)))))) {
    const _e = xaMacPtEval(p, v, true, null, stbl, gid);
    return [rem, steps, gid];
  } else {
    const hr = xaMacPtEval(cons(head(p), xaMpatWilds(nf, null)), v, true, null, stbl, gid);
    const steps1 = (al_eq(head(hr), true) ? steps : cons([true, head(hr)], steps));
    const gp = xaMacGensym(tail(hr));
    const rds = xaMpatVrefReads(nf, 1n, v, null);
    const sds = (
      (shit === null)
        ? xaMpatVarSds(nf, 1n, head(gp), xaMpatMark(sdx, [sym("__xa_mty"), stringToSymbol(nth(0n, vrec)), null, sym("variant"), stringToSymbol(hn), apri]), hn, stbl, null)
        : xaMpatVrefReads(nf, 1n, xaMpatMark(sdx, [sym("__xa_mty"), stringToSymbol(hn), null, sym("struct"), stringToSymbol(hn), apri]), null)
    );
    const r = xaMpatPcSlots(args, 1n, v, sdx, rds, sds, null, steps1, tail(gp));
    return [xaMpatRevItems(nth(0n, r), rem), nth(1n, r), nth(2n, r)];
  }
}

/** True when `nm` (lowercased) names a declared struct or ADT nominal in `stbl`. */
export function xaMpatNomInStblP(nm: unknown, stbl: unknown): unknown {
  const shit = xaAvlGet(nm, stbl);
  return (
    pairp(xaSbGetVal(("__data_type:" + nm), stbl)) ||
    (
      al_bool((!(shit === null))) &&
      (pairp(tail(shit)) && (symbolp(head(tail(shit))) && numberp(tail(tail(shit)))))
    )
  );
}

/**
 * Explicit-stack check: true when every raw type on `stk` has a runtime guard that provably rejects `nil`
 * (excludes `any`, `nil`, `bool`, `sym`, `list`, `?`, enclosing function type parameters and unknown names).
 */
export function xaMpatRawtNonnilLoop(stk: unknown, stbl: unknown, tps: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else {
    const rt = head(stk);
    const rem = tail(stk);
    if ((rt === null)) {
      return null;
    } else if (symbolp(rt)) {
      const nm = stringDowncase(al_str(rt));
      if ((((tps === null) || (xaSbHasP(nm, tps) === null)) &&
        (al_truthy(xaStrIn(
            nm,
            "i64",
            "fixnum",
            "int",
            "integer",
            "num",
            "number",
            "f64",
            "float",
            "str",
            "string",
            "pair",
            "vec",
            "vector",
            "tuple",
            "pvec",
            "map",
            "fn",
            "function",
            "slice",
            "strbuf",
            "ext-bytes",
            "mut-bytes",
            "pid",
            "future",
            "i64-vec",
            "f64-vec",
            "f32-vec",
            "i32-vec",
            "u8-vec"
          )) ||
          al_truthy(xaMpatNomInStblP(nm, stbl))))) {
        return xaMpatRawtNonnilLoop(rem, stbl, tps);
      } else {
        return null;
      }
    } else if ((pairp(rt) && al_truthy(xaProperListP(rt)) && symbolp(head(rt)) && (!(head(rt) === null)))) {
      const hs = stringDowncase(al_str(head(rt)));
      if (((!(tps === null)) && (!(xaSbHasP(hs, tps) === null)))) {
        return null;
      } else if (al_truthy(xaRecTypeP(rt))) {
        return xaMpatRawtNonnilLoop(rem, stbl, tps);
      } else if (al_equal(hs, "__xa_refined")) {
        if (pairp(tail(rt))) {
          return xaMpatRawtNonnilLoop(cons(nth(1n, rt), rem), stbl, tps);
        } else {
          return null;
        }
      } else if (al_equal(hs, "struct")) {
        if ((pairp(tail(rt)) && symbolp(nth(1n, rt)))) {
          return xaMpatRawtNonnilLoop(cons(nth(1n, rt), rem), stbl, tps);
        } else {
          return null;
        }
      } else if (al_equal(hs, "or")) {
        if (pairp(tail(rt))) {
          return xaMpatRawtNonnilLoop(xaAppendFast(tail(rt), rem), stbl, tps);
        } else {
          return null;
        }
      } else if (al_truthy(xaStrIn(
        hs,
        "vec",
        "vector",
        "map",
        "pvec",
        "pair",
        "tuple",
        "pid",
        "future",
        "fn",
        "function",
        "i64-vec",
        "f64-vec",
        "f32-vec",
        "i32-vec",
        "u8-vec",
        "!vec",
        "!map",
        "!i64-vec",
        "!f64-vec",
        "!f32-vec",
        "!i32-vec",
        "!u8-vec",
        "&vec",
        "&map",
        "&i64-vec",
        "&f64-vec",
        "&f32-vec",
        "&i32-vec",
        "&u8-vec"
      ))) {
        return xaMpatRawtNonnilLoop(rem, stbl, tps);
      } else if (al_truthy(xaMpatRefineFormP(rt))) {
        return xaMpatRawtNonnilLoop(cons(head(rt), rem), stbl, tps);
      } else if (al_truthy(xaMpatNomInStblP(hs, stbl))) {
        return xaMpatRawtNonnilLoop(rem, stbl, tps);
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** True when every runtime value passing raw type `rt`'s guard is provably non-`nil`. */
export function xaMpatRawtNonnilP(rt: unknown, stbl: unknown): unknown {
  return xaMpatRawtNonnilLoop([rt], stbl, xaSbGetVal("__fn_tparams", stbl));
}

/**
 * True when `or`-free pattern `p` can never match runtime value `nil`, allowing a `"req"` record field to skip its
 * `map-has` presence test without changing absent vs present-`nil` behavior.
 */
export function xaMpatRejectsNilP(p: unknown, allowAdt: unknown, stbl: unknown): unknown {
  if ((p === null)) {
    return null;
  } else if ((al_eq(p, true) || stringp(p) || numberp(p) || f64p(p))) {
    return true;
  } else if (symbolp(p)) {
    const s = stringDowncase(al_str(p));
    return (
      al_equal(s, "t")
        ? true
        : (
          al_truthy(allowAdt)
            ? (
              al_bool((!(al_truthy(xaStrIn(s, "nil", "_"))))) &&
              pairp(xaSbGetVal(("__data_var:" + s), stbl))
            )
            : null
        )
    );
  } else if (pairp(p)) {
    const hn = xaMpatHn(p);
    if (al_equal(hn, "quote")) {
      return (pairp(tail(p)) && al_bool((!(nth(1n, p) === null))));
    } else if ((al_equal(hn, "__xa_vec_lit") || al_truthy(xaStrIn(hn, "cons", "vec", "record")))) {
      return true;
    } else if (al_equal(hn, "list")) {
      return pairp(tail(p));
    } else if (al_equal(hn, ":")) {
      if ((al_truthy(xaProperListP(p)) && al_equal(xaListLen(p), 3n))) {
        if (al_truthy(xaMpatRawtNonnilP(nth(2n, p), stbl))) {
          return true;
        } else {
          return xaMpatRejectsNilP(nth(1n, p), allowAdt, stbl);
        }
      } else {
        return null;
      }
    } else {
      return xaMpatNomInStblP(hn, stbl);
    }
  } else {
    return null;
  }
}

/**
 * Safe non-throwing parser of a `(record ...)` parameter raw type into `((kstr req rawT) ...)` for static field
 * non-nil and presence proofs, returning `nil` on any non-record or malformed shape.
 */
export function xaMpatSrtFieldsLoop(items: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return reverse(acc);
  } else if ((!pairp(items))) {
    return null;
  } else if (al_truthy(xaRecSymIsP(head(items), "&open"))) {
    if (((tail(items) === null) || ((tail(tail(items)) === null) && symbolp(nth(1n, items))))) {
      return reverse(acc);
    } else {
      return null;
    }
  } else {
    const it = head(items);
    if ((pairp(it) && al_truthy(xaProperListP(it)))) {
      const kstr = xaRecKwName(head(it));
      const n = xaListLen(it);
      if ((kstr === null)) {
        return null;
      } else if (al_equal(n, 2n)) {
        return xaMpatSrtFieldsLoop(tail(items), cons([kstr, true, nth(1n, it)], acc));
      } else if ((al_equal(n, 3n) && al_truthy(xaRecSymIsP(nth(1n, it), ":opt")))) {
        return xaMpatSrtFieldsLoop(tail(items), cons([kstr, null, nth(2n, it)], acc));
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Parses `srt` when it is a `(record ...)` / `(!record ...)` / `(&record ...)` type into `(ok . fields)`, else nil. */
export function xaMpatSrtRec(srt: unknown): unknown {
  if ((al_truthy(xaRecTypeP(srt)) && al_truthy(xaProperListP(srt)))) {
    const fs = xaMpatSrtFieldsLoop(tail(srt), null);
    if (((!(fs === null)) || (tail(srt) === null) || al_truthy(xaRecSymIsP(head(tail(srt)), "&open")))) {
      return cons(true, fs);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Decides presence-check kind for one record field: `'always` (statically present), `'skip` (sub-pattern rejects nil),
 * `'rk` (`rk` itself is non-nil iff present), `'none` (unneeded), or `'has` (needs `map-has` when `rk` is nil).
 */
export function xaMpatFieldHkind(f: unknown, closed: unknown, top: unknown, ctx: unknown): unknown {
  const kstr = head(f);
  const mode = nth(1n, f);
  const rinfo = (al_truthy(top) ? nth(4n, ctx) : null);
  const rf = ((pairp(rinfo) && (!(tail(rinfo) === null))) ? xaRecFieldOf(tail(rinfo), kstr) : null);
  const fnn = ((!(rf === null)) ? xaMpatRawtNonnilP(nth(2n, rf), nth(3n, ctx)) : null);
  const freq = (al_truthy(fnn) ? nth(1n, rf) : null);
  if (al_equal(mode, "req")) {
    if (al_truthy(freq)) {
      return sym("always");
    } else if (al_truthy(xaMpatRejectsNilP(nth(2n, f), nth(2n, ctx), nth(3n, ctx)))) {
      return sym("skip");
    } else if (al_truthy(fnn)) {
      return sym("rk");
    } else {
      return sym("has");
    }
  } else if (al_equal(mode, "opt")) {
    if ((!al_truthy(closed))) {
      return sym("none");
    } else if (al_truthy(freq)) {
      return sym("always");
    } else if (al_truthy(fnn)) {
      return sym("rk");
    } else {
      return sym("has");
    }
  } else {
    if (al_truthy(fnn)) {
      return sym("rk");
    } else {
      return sym("has");
    }
  }
}

/** Allocates presence-flag work for a record pattern's fields; returns `(items hks nreq gid)` with items in order. */
export function xaMpatPcFields(fs: unknown, m: unknown, msdx: unknown, top: unknown, closed: unknown, rsum: unknown, ctx: unknown, items: unknown, hks: unknown, nreq: unknown, gid: unknown): unknown {
  if ((fs === null)) {
    return [reverse(items), hks, nreq, gid];
  } else {
    const f = head(fs);
    const kstr = head(f);
    const mode = nth(1n, f);
    const fcache = (al_truthy(top) ? nth(5n, ctx) : null);
    const cached = ((fcache === null) ? null : xaSbGetVal(kstr, fcache));
    const g1 = ((cached === null) ? xaMacGensym(gid) : cons(cached, gid));
    const rk = head(g1);
    const hkd = xaMpatFieldHkind(f, closed, top, ctx);
    const g2 = (al_eq(hkd, sym("has")) ? xaMacGensym(tail(g1)) : cons(null, tail(g1)));
    const h = head(g2);
    const deferP = (al_bool((!al_truthy(closed))) && (al_equal(mode, "dflt") && al_bool((cached === null))));
    const hks1 = (
      (al_truthy(closed) && (!(al_equal(mode, "req"))))
        ? (al_eq(hkd, sym("has")) ? cons(h, hks) : (al_eq(hkd, sym("rk")) ? cons(rk, hks) : hks))
        : hks
    );
    const nreq1 = (
      (al_equal(mode, "req") || (al_truthy(closed) && al_eq(hkd, sym("always"))))
        ? (nreq + 1n)
        : nreq
    );
    return xaMpatPcFields(tail(fs), m, msdx, top, closed, rsum, ctx, cons([1n, f, m, msdx, rk, h, top, cached, hkd, deferP, rsum], items), hks1, nreq1, tail(g2));
  }
}

/**
 * Compiles a record pattern over temporary `v`: optional `mapp` (elided when statically or previously proven), then
 * per-field probe items and the closed count test.
 */
export function xaMpatPcRecord(p: unknown, v: unknown, sdx: unknown, top: unknown, rem: unknown, steps: unknown, gid: unknown, ctx: unknown): unknown {
  const pr = xaMpatParseRec(p);
  const closed = al_bool((!(al_truthy(nth(1n, pr)))));
  const rsum = xaMpatSummary(p, nth(2n, ctx), nth(3n, ctx));
  const sm = (al_truthy(top) ? nth(6n, ctx) : null);
  const steps1 = (al_eq(sm, true) ? steps : ((symbolp(sm) && (!(sm === null))) ? cons([true, sm], steps) : cons([true, [sym("__xa_b_mapp"), v]], steps)));
  const fr = xaMpatPcFields(nth(0n, pr), v, sdx, top, closed, rsum, ctx, null, null, 0n, gid);
  const tail_2 = (al_truthy(closed) ? cons([2n, v, nth(2n, fr), reverse(nth(1n, fr))], rem) : rem);
  return [xaMpatRevItems(reverse(nth(0n, fr)), tail_2), steps1, nth(3n, fr)];
}

/**
 * Compiles one record field probe: reuses cached reads, skips redundant `map-has` when sound, and defers `&open`
 * defaulted field probes to Phase 2 so failing arms never touch them.
 */
export function xaMpatPcField(it: unknown, rem: unknown, steps: unknown, dflts: unknown, gid: unknown, ctx: unknown): unknown {
  const f = nth(1n, it);
  const m = nth(2n, it);
  const msdx = nth(3n, it);
  const rk = nth(4n, it);
  const hk = nth(5n, it);
  const pri = (al_truthy(nth(6n, it)) ? nth(1n, ctx) : null);
  const cached = nth(7n, it);
  const hkd = nth(8n, it);
  const deferP = nth(9n, it);
  const rsum = nth(10n, it);
  const kstr = head(f);
  const mode = nth(1n, f);
  const qk = [sym("quote"), stringToSymbol(kstr)];
  if (al_truthy(deferP)) {
    return [
      rem,
      steps,
      cons(
        [
          nth(2n, f),
          rk,
          hk,
          nth(3n, f),
          xaMpatFsdx(msdx, kstr, sym("dflt"), pri, rsum),
          msdx,
          kstr,
          pri,
          m,
          qk,
          hkd,
          rsum
        ],
        dflts
      ),
      gid
    ];
  } else {
    const s1 = (
      (!(cached === null))
        ? steps
        : cons([sym("b"), rk, xaMpatMany([sym("__xa_b_map-get"), m, qk])], steps)
    );
    const s2 = (
      al_eq(hkd, sym("has"))
        ? cons([sym("b"), hk, [sym("if"), rk, true, xaMpatMany([sym("__xa_b_map-has"), m, qk])]], s1)
        : s1
    );
    const pres = (al_eq(hkd, sym("has")) ? hk : (al_eq(hkd, sym("rk")) ? rk : null));
    if (al_equal(mode, "req")) {
      return [
        cons([0n, nth(2n, f), rk, xaMpatFsdx(msdx, kstr, sym("req"), pri, rsum), null], rem),
        ((pres === null) ? s2 : cons([true, pres], s2)),
        dflts,
        gid
      ];
    } else if (al_equal(mode, "opt")) {
      return [
        cons([0n, nth(2n, f), rk, xaMpatFsdx(msdx, kstr, sym("opt"), pri, rsum), null], rem),
        s2,
        dflts,
        gid
      ];
    } else {
      return [
        rem,
        s2,
        cons(
          [
            nth(2n, f),
            rk,
            pres,
            nth(3n, f),
            xaMpatFsdx(msdx, kstr, sym("dflt"), pri, rsum),
            msdx,
            kstr,
            pri,
            null,
            null,
            null,
            rsum
          ],
          dflts
        ),
        gid
      ];
    }
  }
}

/** Compiles one pattern item; returns `(stk steps outs gid)`. */
export function xaMpatPcPat(it: unknown, rem: unknown, steps: unknown, outs: unknown, gid: unknown, ctx: unknown): unknown {
  const p = nth(1n, it);
  const v = nth(2n, it);
  const sdx = nth(3n, it);
  const top = nth(4n, it);
  const allowAdt = nth(2n, ctx);
  const stbl = nth(3n, ctx);
  const hn = xaMpatHn(p);
  if (al_truthy(xaMacPatVarSymP(p, allowAdt, stbl))) {
    return [rem, steps, cons([p, v, sdx], outs), gid];
  } else if (al_truthy(xaMpatWildP(p))) {
    return [rem, steps, outs, gid];
  } else if ((al_equal(hn, "") || al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
    const tr = xaMacPtEval(p, v, allowAdt, null, stbl, gid);
    return [rem, (al_eq(head(tr), true) ? steps : cons([true, head(tr)], steps)), outs, tail(tr)];
  } else if (al_equal(hn, "list")) {
    return [cons([0n, xaMacDesugarList(tail(p)), v, sdx, top], rem), steps, outs, gid];
  } else if (al_equal(hn, "cons")) {
    if ((!(al_equal(xaListLen(tail(p)), 2n)))) {
      throw new Error("match: cons pattern expects 2 args");
    } else {
      const r = xaMpatPcSlots(tail(p), 0n, v, sdx, [[sym("__xa_b_car"), v], [sym("__xa_b_cdr"), v]], [[sym("__xa_b_car"), sdx], [sym("__xa_b_cdr"), sdx]], null, cons([true, [sym("__xa_b_pairp"), v]], steps), gid);
      return [xaMpatRevItems(nth(0n, r), rem), nth(1n, r), outs, nth(2n, r)];
    }
  } else if (al_equal(hn, "vec")) {
    const k = xaListLen(tail(p));
    const tst = [
      sym("and"),
      [sym("__xa_b_vecp"), v],
      [sym("__xa_b_fx="), xaMpatMany([sym("__xa_b_vec-len"), v]), k]
    ];
    const r = xaMpatPcSlots(tail(p), 0n, v, sdx, xaMpatVrefReads(k, 0n, v, null), xaMpatVrefReads(k, 0n, sdx, null), null, cons([true, tst], steps), gid);
    return [xaMpatRevItems(nth(0n, r), rem), nth(1n, r), outs, nth(2n, r)];
  } else if (al_equal(hn, "record")) {
    const r = xaMpatPcRecord(p, v, sdx, top, rem, steps, gid, ctx);
    return [nth(0n, r), nth(1n, r), outs, nth(2n, r)];
  } else if (al_equal(hn, ":")) {
    const pt = xaMpatParseTy(p);
    const pri = (al_truthy(top) ? nth(1n, ctx) : null);
    const tsdx = xaMpatMark(sdx, [sym("__xa_mty"), tail(pt), pri]);
    const tr = xaMpatTypeTest(tail(pt), v, stbl, gid);
    const chk = [true, xaMpatMark(true, [sym("__xa_mchk"), tsdx])];
    return [
      cons([0n, head(pt), v, tsdx, null], rem),
      (al_eq(head(tr), true) ? cons(chk, steps) : cons([true, head(tr)], cons(chk, steps))),
      outs,
      tail(tr)
    ];
  } else if (al_equal(hn, "or")) {
    throw new Error("Match error: internal: or pattern reached the probe compiler");
  } else {
    const r = xaMpatPcNominal(p, v, sdx, (al_truthy(top) ? nth(1n, ctx) : null), rem, steps, gid, ctx);
    return [nth(0n, r), nth(1n, r), outs, nth(2n, r)];
  }
}

/** Explicit-stack probe compiler over work items; returns `(steps dflts outs gid)` (steps and dflts newest first). */
export function xaMpatPcLoop(stk: unknown, steps: unknown, dflts: unknown, outs: unknown, gid: unknown, ctx: unknown): unknown {
  if ((stk === null)) {
    return [steps, dflts, outs, gid];
  } else {
    const it = head(stk);
    const rem = tail(stk);
    const kind = head(it);
    if (al_equal(kind, 0n)) {
      const r = xaMpatPcPat(it, rem, steps, outs, gid, ctx);
      return xaMpatPcLoop(nth(0n, r), nth(1n, r), dflts, nth(2n, r), nth(3n, r), ctx);
    } else if (al_equal(kind, 1n)) {
      const r = xaMpatPcField(it, rem, steps, dflts, gid, ctx);
      return xaMpatPcLoop(nth(0n, r), nth(1n, r), nth(2n, r), outs, nth(3n, r), ctx);
    } else {
      const tst = [
        sym("__xa_b_fx="),
        xaMpatMany([sym("__xa_b_map-len"), nth(1n, it)]),
        xaMpatCountExpr(nth(2n, it), nth(3n, it))
      ];
      return xaMpatPcLoop(rem, cons([true, tst], steps), dflts, outs, gid, ctx);
    }
  }
}

/**
 * Phase 2: binds every defaulted field in written order (emitting deferred `&open` probes first, then
 * `(if present value default)` with the default expanded and wrapped for the checker); returns `(binds outs gid)`.
 */
export function xaMpatPcDflts(ds: unknown, binds: unknown, outs: unknown, gid: unknown, stbl: unknown): unknown {
  if ((ds === null)) {
    return [reverse(binds), outs, gid];
  } else {
    const d = head(ds);
    const x = nth(0n, d);
    const rk = nth(1n, d);
    const pres0 = nth(2n, d);
    const dm = nth(8n, d);
    const dqk = nth(9n, d);
    const dhkd = nth(10n, d);
    const b1 = ((dm === null) ? binds : cons([rk, xaMpatMany([sym("__xa_b_map-get"), dm, dqk])], binds));
    const b2 = (
      ((!(dm === null)) && al_eq(dhkd, sym("has")))
        ? cons([pres0, [sym("if"), rk, true, xaMpatMany([sym("__xa_b_map-has"), dm, dqk])]], b1)
        : b1
    );
    const ptest = (((!(dm === null)) && al_eq(dhkd, sym("rk"))) ? rk : pres0);
    const rw = xaMacRwEval(nth(3n, d), null, stbl, gid);
    const wrapped = xaMpatMark(head(rw), [sym("__xa_mdflt"), nth(5n, d), stringToSymbol(nth(6n, d)), nth(7n, d), nth(11n, d)]);
    const gp = xaMacGensym(tail(rw));
    const tmp = head(gp);
    return xaMpatPcDflts(tail(ds), cons([tmp, [sym("if"), ptest, rk, wrapped]], b2), (al_truthy(xaMpatWildP(x)) ? outs : cons([x, tmp, nth(4n, d)], outs)), tail(gp), stbl);
  }
}

/** Compiles an `or`-free pattern against root `g`; returns `(steps p2binds outs gid)`. */
export function xaMpatProbe(pat: unknown, g: unknown, ctx: unknown, gid: unknown): unknown {
  const r = xaMpatPcLoop([[0n, pat, g, g, true]], null, null, null, gid, ctx);
  const d = xaMpatPcDflts(reverse(nth(1n, r)), null, nth(2n, r), nth(3n, r), nth(3n, ctx));
  return [nth(0n, r), nth(0n, d), nth(1n, d), nth(2n, d)];
}

/**
 * Folds newest-first steps around `acc`: temporaries become `let`s, tests `(and e acc)` when `fail` is `nil`
 * (avoiding `t`/`nil` materialization in truthiness probes) or `(if e acc fail)` otherwise.
 */
export function xaMpatFold(steps: unknown, acc: unknown, fail: unknown): unknown {
  if ((steps === null)) {
    return acc;
  } else if (al_eq(head(head(steps)), sym("b"))) {
    return xaMpatFold(tail(steps), [sym("let"), [[nth(1n, head(steps)), nth(2n, head(steps))]], acc], fail);
  } else {
    const e = nth(1n, head(steps));
    return xaMpatFold(tail(steps), (al_eq(e, true) ? acc : (((fail === null) && al_eq(acc, true)) ? e : ((fail === null) ? [sym("and"), e, acc] : [sym("if"), e, acc, fail]))), fail);
  }
}

/** `(tmp sdx)` an alternative recorded for binder `x`, matched case-insensitively. */
export function xaMpatOutOf(x: unknown, outs: unknown): unknown {
  if ((outs === null)) {
    throw new Error(("Match error: or-pattern alternatives must bind identical variables, missing " + al_str(x)));
  } else if (al_equal(stringDowncase(al_str(head(head(outs)))), stringDowncase(al_str(x)))) {
    return tail(head(outs));
  } else {
    return xaMpatOutOf(x, tail(outs));
  }
}

/** Temporaries (and descriptors) of every binder in `vnames` order: returns `(tmps . sdxs)`. */
export function xaMpatOutsFor(vnames: unknown, outs: unknown, tmps: unknown, sdxs: unknown): unknown {
  if ((vnames === null)) {
    return cons(reverse(tmps), reverse(sdxs));
  } else {
    const o = xaMpatOutOf(head(vnames), outs);
    return xaMpatOutsFor(tail(vnames), outs, cons(head(o), tmps), cons(nth(1n, o), sdxs));
  }
}

/** Success and failure results of an alternative's probe for `nv` binders. */
export function xaMpatSucc(nv: unknown, tmps: unknown): unknown {
  if (al_equal(nv, 0n)) {
    return true;
  } else if ((nv <= 7n)) {
    return cons(sym("values"), cons([sym("quote"), true], tmps));
  } else {
    return cons(sym("__xa_b_vec"), cons([sym("quote"), true], tmps));
  }
}

/** Failure result matching `xa-mpat-succ`. */
export function xaMpatFail(nv: unknown): unknown {
  if (((nv > 0n) && (nv <= 7n))) {
    return cons(sym("values"), xaMacMkNils((nv + 1n), null));
  } else {
    return null;
  }
}

/** Compiles every alternative into its probe expression; returns `(codes sdx-lists gid)` in order. */
export function xaMpatAltCodes(alts: unknown, vnames: unknown, nv: unknown, ctx: unknown, gid: unknown, codes: unknown, sdxl: unknown): unknown {
  if ((alts === null)) {
    return [reverse(codes), reverse(sdxl), gid];
  } else {
    const pr = xaMpatProbe(head(alts), nth(0n, ctx), ctx, gid);
    const ts = xaMpatOutsFor(vnames, nth(2n, pr), null, null);
    const succ = xaMpatSucc(nv, head(ts));
    const body = ((nth(1n, pr) === null) ? succ : [sym("let*"), nth(1n, pr), succ]);
    const code = xaMpatFold(nth(0n, pr), body, xaMpatFail(nv));
    return xaMpatAltCodes(tail(alts), vnames, nv, ctx, nth(3n, pr), cons(code, codes), cons(tail(ts), sdxl));
  }
}

/** Fresh gensyms, `n` of them; returns `(syms . gid)`. */
export function xaMpatGensyms(n: unknown, gid: unknown, acc: unknown): unknown {
  if ((n <= 0n)) {
    return cons(reverse(acc), gid);
  } else {
    const gp = xaMacGensym(gid);
    return xaMpatGensyms((n - 1n), tail(gp), cons(head(gp), acc));
  }
}

/** Chains alternative probes (reversed list) so the first that matches supplies the binder values. */
export function xaMpatChainAlts(rcodes: unknown, nv: unknown, acc: unknown, gid: unknown): unknown {
  if ((rcodes === null)) {
    return cons(acc, gid);
  } else {
    const c = head(rcodes);
    if (al_equal(nv, 0n)) {
      return xaMpatChainAlts(tail(rcodes), nv, [sym("if"), c, true, acc], gid);
    } else if ((nv <= 7n)) {
      const gs = xaMpatGensyms((nv + 1n), gid, null);
      const ok = head(head(gs));
      const ss = tail(head(gs));
      return xaMpatChainAlts(tail(rcodes), nv, [
        sym("mv-let"),
        head(gs),
        c,
        [sym("if"), ok, cons(sym("values"), cons([sym("quote"), true], ss)), acc]
      ], tail(gs));
    } else {
      const gp = xaMacGensym(gid);
      return xaMpatChainAlts(tail(rcodes), nv, [sym("let"), [[head(gp), c]], [sym("if"), head(gp), head(gp), acc]], tail(gp));
    }
  }
}

/** The i-th descriptor of every alternative, de-duplicated, as an `__xa_msrc` spec. */
export function xaMpatMsrc(sdxl: unknown, i: unknown, acc: unknown): unknown {
  if ((sdxl === null)) {
    return cons(sym("__xa_msrc"), reverse(acc));
  } else {
    const d = nth(i, head(sdxl));
    return xaMpatMsrc(tail(sdxl), i, (al_truthy(xaMpatMemberEqualP(d, acc)) ? acc : cons(d, acc)));
  }
}

/** True when `x` is `equal` to an element of `xs`. */
export function xaMpatMemberEqualP(x: unknown, xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_equal(x, head(xs))) {
    return true;
  } else {
    return xaMpatMemberEqualP(x, tail(xs));
  }
}

/** Binder bindings at the arm site: each binder reads its slot through an `__xa_msrc` typing marker. */
export function xaMpatSiteBinds(vnames: unknown, slots: unknown, sdxl: unknown, i: unknown, acc: unknown): unknown {
  if ((vnames === null)) {
    return reverse(acc);
  } else {
    return xaMpatSiteBinds(tail(vnames), tail(slots), sdxl, (i + 1n), cons([head(vnames), xaMpatMark(head(slots), xaMpatMsrc(sdxl, i, null))], acc));
  }
}

/** Slot reads of a packed binder vector `pk` (slot 0 is the success flag). */
export function xaMpatPkSlots(n: unknown, pk: unknown, i: unknown, acc: unknown): unknown {
  if ((i > n)) {
    return reverse(acc);
  } else {
    return xaMpatPkSlots(n, pk, (i + 1n), cons([sym("__xa_b_vec-ref"), pk, i], acc));
  }
}

/** Symbols occurring in an expression (explicit stack), added to an AVL set. */
export function xaMpatSymsIn(stk: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else if (pairp(head(stk))) {
    return xaMpatSymsIn(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), acc);
  } else if ((symbolp(head(stk)) && (!(head(stk) === null)))) {
    return xaMpatSymsIn(tail(stk), xaAvlPut(al_str(head(stk)), true, acc));
  } else {
    return xaMpatSymsIn(tail(stk), acc);
  }
}

/** Keeps the temporaries (newest-first steps) that binders need, transitively; returns binds in order. */
export function xaMpatNeededBinds(steps: unknown, need: unknown, acc: unknown): unknown {
  if ((steps === null)) {
    return acc;
  } else if ((al_eq(head(head(steps)), sym("b")) && al_truthy(xaSbHasP(al_str(nth(1n, head(steps))), need)))) {
    return xaMpatNeededBinds(tail(steps), xaMpatSymsIn([nth(2n, head(steps))], need), cons([nth(1n, head(steps)), nth(2n, head(steps))], acc));
  } else {
    return xaMpatNeededBinds(tail(steps), need, acc);
  }
}

/** Wraps `e` in `let*` over `bnds` when there are any. */
export function xaMpatLetStar(bnds: unknown, e: unknown): unknown {
  if ((bnds === null)) {
    return e;
  } else {
    return [sym("let*"), bnds, e];
  }
}

/**
 * Record-free single-alternative arm: a pure test, then the binders re-read their positions (pure projections)
 * inside the accepted branch, exactly like an ordinary pattern arm.
 */
export function xaMpatSimpleArm(alt: unknown, vnames: unknown, hasg: unknown, guard: unknown, body: unknown, next: unknown, ctx: unknown, gid: unknown): unknown {
  const pr = xaMpatProbe(alt, nth(0n, ctx), ctx, gid);
  const ts = xaMpatOutsFor(vnames, nth(2n, pr), null, null);
  const tst = xaMpatFold(nth(0n, pr), true, null);
  const need = xaMpatSymsIn(head(ts), null);
  const pb = xaMpatNeededBinds(nth(0n, pr), need, null);
  const sb = xaMpatSiteBinds(vnames, head(ts), [tail(ts)], 0n, null);
  const bnds = xaAppendFast(pb, sb);
  const gb = xaMpatLetStar(bnds, guard);
  const tb = xaMpatLetStar(bnds, body);
  return cons(
    ((al_eq(tst, true) && (hasg === null)) ? tb : (al_eq(tst, true) ? [sym("if"), gb, tb, next] : ((hasg === null) ? [sym("if"), tst, tb, next] : [sym("if"), [sym("if"), tst, gb, null], tb, next]))),
    nth(3n, pr)
  );
}

/** True when `e` is a tiny fallback expression safe to repeat across up to 4 test arms without code bloat. */
export function xaMpatTrivialFailP(e: unknown): unknown {
  return (al_bool((!pairp(e))) || al_equal(e, [sym("__xa_b_error"), "Match failure"]));
}

/** Number of non-trivial `'t` test steps in `steps`. */
export function xaMpatCountTests(steps: unknown, acc: unknown): unknown {
  if ((steps === null)) {
    return acc;
  } else if ((al_eq(head(head(steps)), true) && (!(al_eq(nth(1n, head(steps)), true))))) {
    return xaMpatCountTests(tail(steps), (acc + 1n));
  } else {
    return xaMpatCountTests(tail(steps), acc);
  }
}

/** True when AST `e` has at most `lim` cons/atom nodes (explicit-stack bounded counter for avoiding fallback bloat). */
export function xaMpatSmallExprLoop(stk: unknown, n: unknown, lim: unknown): unknown {
  if ((n > lim)) {
    return null;
  } else if ((stk === null)) {
    return true;
  } else if (pairp(head(stk))) {
    return xaMpatSmallExprLoop(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), (n + 1n), lim);
  } else {
    return xaMpatSmallExprLoop(tail(stk), (n + 1n), lim);
  }
}

/** True when `e` fits within `lim` AST nodes. */
export function xaMpatSmallExprP(e: unknown, lim: unknown): unknown {
  return xaMpatSmallExprLoop([e], 0n, lim);
}

/**
 * Single-alternative record arm with no guard and a trivial fallback: folds probe tests directly around Phase-2
 * defaults and binder bindings without `mv-let` / `values` scaffolding.
 */
export function xaMpatDirectRecArm(alt: unknown, vnames: unknown, body: unknown, next: unknown, ctx: unknown, gid: unknown): unknown {
  const pr = xaMpatProbe(alt, nth(0n, ctx), ctx, gid);
  const ts = xaMpatOutsFor(vnames, nth(2n, pr), null, null);
  if ((xaMpatCountTests(nth(0n, pr), 0n) <= 4n)) {
    const sb = xaMpatSiteBinds(vnames, head(ts), [tail(ts)], 0n, null);
    const armBody = xaMpatLetStar(xaAppendFast(nth(1n, pr), sb), body);
    return cons(xaMpatFold(nth(0n, pr), armBody, next), nth(3n, pr));
  } else {
    const nv = xaListLen(vnames);
    const succ = xaMpatSucc(nv, head(ts));
    const pbody = ((nth(1n, pr) === null) ? succ : [sym("let*"), nth(1n, pr), succ]);
    const code = xaMpatFold(nth(0n, pr), pbody, xaMpatFail(nv));
    const sdxl = [tail(ts)];
    return xaMpatMvWrap(code, sdxl, vnames, nv, null, null, body, next, nth(3n, pr));
  }
}

/** Wraps a compiled multi-value or packed-vector probe `code` into the arm dispatch expression. */
export function xaMpatMvWrap(code: unknown, sdxl: unknown, vnames: unknown, nv: unknown, hasg: unknown, guard: unknown, body: unknown, next: unknown, gid: unknown): unknown {
  if (al_equal(nv, 0n)) {
    return cons([sym("if"), (al_truthy(hasg) ? [sym("if"), code, guard, null] : code), body, next], gid);
  } else if ((nv <= 7n)) {
    const gs = xaMpatGensyms((nv + 1n), gid, null);
    const ok = head(head(gs));
    const binds = xaMpatSiteBinds(vnames, tail(head(gs)), sdxl, 0n, null);
    return cons(
      [sym("mv-let"), head(gs), code, xaMacOrSelectedArm(ok, binds, hasg, guard, body, next)],
      tail(gs)
    );
  } else {
    const gp = xaMacGensym(gid);
    const pk = head(gp);
    const binds = xaMpatSiteBinds(vnames, xaMpatPkSlots(nv, pk, 1n, null), sdxl, 0n, null);
    return cons([sym("let"), [[pk, code]], xaMacOrSelectedArm(pk, binds, hasg, guard, body, next)], tail(gp));
  }
}

/** Compiles one arm whose pattern holds record or type patterns. `ctx` is `(g priors allow-adt stbl rinfo fcache sm)`. */
export function xaMpatRichArm(pat: unknown, hasg: unknown, guard: unknown, body: unknown, next: unknown, ctx: unknown, gid: unknown): unknown {
  const allowAdt = nth(2n, ctx);
  const stbl = nth(3n, ctx);
  const _v = xaMpatValidateLoop([cons(pat, null)], stbl);
  const vnames = xaMpatBinders(pat, allowAdt, stbl);
  const nv = xaListLen(vnames);
  const alts = xaMpatAltsEval(pat, null);
  if ((alts === null)) {
    return cons(next, gid);
  } else if (((tail(alts) === null) && (xaMpatHasRecP(pat) === null))) {
    return xaMpatSimpleArm(head(alts), vnames, hasg, guard, body, next, ctx, gid);
  } else if (((tail(alts) === null) && (hasg === null) && (nv > 0n) && al_truthy(xaMpatTrivialFailP(next)))) {
    return xaMpatDirectRecArm(head(alts), vnames, body, next, ctx, gid);
  } else {
    return xaMpatMvArm(alts, vnames, nv, hasg, guard, body, next, ctx, gid);
  }
}

/**
 * Arm with records or several alternatives: one probe expression yields the success flag and binder values
 * (`mv-let` up to 7 binders, a packed vector beyond), so nothing is re-probed and no default runs twice.
 */
export function xaMpatMvArm(alts: unknown, vnames: unknown, nv: unknown, hasg: unknown, guard: unknown, body: unknown, next: unknown, ctx: unknown, gid: unknown): unknown {
  const ac = xaMpatAltCodes(alts, vnames, nv, ctx, gid, null, null);
  const rc = reverse(nth(0n, ac));
  const ch = xaMpatChainAlts(tail(rc), nv, head(rc), nth(2n, ac));
  return xaMpatMvWrap(head(ch), nth(1n, ac), vnames, nv, hasg, guard, body, next, tail(ch));
}

/** True for an irrefutable sub-pattern: a binder or `_`. */
export function xaMpatIrrefP(p: unknown, allowAdt: unknown, stbl: unknown): unknown {
  return al_or(xaMpatWildP(p), () => xaMacPatVarSymP(p, allowAdt, stbl));
}

/** True when every pattern of `ps` is irrefutable. */
export function xaMpatAllIrrefP(ps: unknown, allowAdt: unknown, stbl: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else if (al_truthy(xaMpatIrrefP(head(ps), allowAdt, stbl))) {
    return xaMpatAllIrrefP(tail(ps), allowAdt, stbl);
  } else {
    return null;
  }
}

/** Summary of a literal or quoted atom pattern. */
export function xaMpatSumAtom(p: unknown): unknown {
  if ((p === null)) {
    return ["nil"];
  } else if (al_eq(p, true)) {
    return ["t"];
  } else if (stringp(p)) {
    return ["lit", "str"];
  } else if (f64p(p)) {
    return ["lit", "f64"];
  } else if (numberp(p)) {
    return ["lit", (al_truthy(xaFixnumFits(p)) ? "fix" : "big")];
  } else if ((symbolp(p) && al_truthy(xaStrIn(stringDowncase(al_str(p)), "nil")))) {
    return ["nil"];
  } else if ((symbolp(p) && al_truthy(xaStrIn(stringDowncase(al_str(p)), "t")))) {
    return ["t"];
  } else if (al_equal(xaMpatHn(p), "quote")) {
    const qv = nth(1n, p);
    if ((qv === null)) {
      return ["nil"];
    } else if (al_eq(qv, true)) {
      return ["t"];
    } else if (symbolp(qv)) {
      return ["sym", al_str(qv)];
    } else if (stringp(qv)) {
      return ["lit", "str"];
    } else if (f64p(qv)) {
      return ["lit", "f64"];
    } else if (numberp(qv)) {
      return ["lit", (al_truthy(xaFixnumFits(qv)) ? "fix" : "big")];
    } else {
      return ["lit", "other"];
    }
  } else {
    return ["lit", "other"];
  }
}

/** Summary of a struct or variant pattern (`args` nil for a nullary variant symbol). */
export function xaMpatSumNominal(hn: unknown, args: unknown, allowAdt: unknown, stbl: unknown): unknown {
  const shit = xaAvlGet(hn, stbl);
  const vrec = xaSbGetVal(("__data_var:" + hn), stbl);
  if ((!(shit === null))) {
    return ["struct", hn, xaMpatAllIrrefP(args, allowAdt, stbl)];
  } else if (pairp(vrec)) {
    return ["var", nth(0n, vrec), hn, xaMpatAllIrrefP(args, allowAdt, stbl)];
  } else {
    return ["other"];
  }
}

/** Explicit-stack summary builder (records and `or` recurse through frames). */
export function xaMpatSumEval(p: unknown, allowAdt: unknown, stbl: unknown, kstk: unknown): unknown {
  const hn = xaMpatHn(p);
  if (al_truthy(xaMpatIrrefP(p, allowAdt, stbl))) {
    return xaMpatSumCont(["w"], allowAdt, stbl, kstk);
  } else if ((symbolp(p) &&
    (!(p === null)) &&
    (!(al_eq(p, true))) &&
    pairp(xaSbGetVal(("__data_var:" + stringDowncase(al_str(p))), stbl)) &&
    (xaStrIn(stringDowncase(al_str(p)), "t", "nil") === null))) {
    return xaMpatSumCont(xaMpatSumNominal(stringDowncase(al_str(p)), null, allowAdt, stbl), allowAdt, stbl, kstk);
  } else if ((al_equal(hn, "") || al_equal(hn, "quote"))) {
    return xaMpatSumCont(xaMpatSumAtom(p), allowAdt, stbl, kstk);
  } else if (al_equal(hn, "__xa_vec_lit")) {
    return xaMpatSumCont(["lit", "vec"], allowAdt, stbl, kstk);
  } else if ((xaProperListP(p) === null)) {
    return xaMpatSumCont(["other"], allowAdt, stbl, kstk);
  } else if (al_equal(hn, "list")) {
    return xaMpatSumCont(((tail(p) === null) ? ["nil"] : ["pair", null]), allowAdt, stbl, kstk);
  } else if (al_equal(hn, "cons")) {
    return xaMpatSumCont(["pair", xaMpatAllIrrefP(tail(p), allowAdt, stbl)], allowAdt, stbl, kstk);
  } else if (al_equal(hn, "vec")) {
    return xaMpatSumCont(["vec"], allowAdt, stbl, kstk);
  } else if (al_equal(hn, ":")) {
    const pt = xaMpatParseTy(p);
    return xaMpatSumCont(["ty", tail(pt), xaMpatIrrefP(head(pt), allowAdt, stbl)], allowAdt, stbl, kstk);
  } else if (al_equal(hn, "record")) {
    const pr = xaMpatParseRec(p);
    if ((head(pr) === null)) {
      return xaMpatSumCont(["rec", al_bool((!(al_truthy(nth(1n, pr))))), null], allowAdt, stbl, kstk);
    } else {
      return xaMpatSumEval(nth(2n, head(head(pr))), allowAdt, stbl, cons(["rec", al_bool((!(al_truthy(nth(1n, pr))))), null, head(pr)], kstk));
    }
  } else if (al_equal(hn, "or")) {
    if ((tail(p) === null)) {
      return xaMpatSumCont(["or", null], allowAdt, stbl, kstk);
    } else {
      return xaMpatSumEval(nth(1n, p), allowAdt, stbl, cons(["or", null, tail(tail(p))], kstk));
    }
  } else {
    return xaMpatSumCont(xaMpatSumNominal(hn, tail(p), allowAdt, stbl), allowAdt, stbl, kstk);
  }
}

/** Continuation of `xa-mpat-sum-eval`. */
export function xaMpatSumCont(val: unknown, allowAdt: unknown, stbl: unknown, kstk: unknown): unknown {
  if ((kstk === null)) {
    return val;
  } else {
    const fr = head(kstk);
    const rem = tail(kstk);
    if (al_equal(head(fr), "or")) {
      const done = cons(val, nth(1n, fr));
      const todo = nth(2n, fr);
      if ((todo === null)) {
        return xaMpatSumCont(["or", reverse(done)], allowAdt, stbl, rem);
      } else {
        return xaMpatSumEval(head(todo), allowAdt, stbl, cons(["or", done, tail(todo)], rem));
      }
    } else {
      const f = head(nth(3n, fr));
      const done = cons([head(f), nth(1n, f), val], nth(2n, fr));
      const todo = tail(nth(3n, fr));
      if ((todo === null)) {
        return xaMpatSumCont(["rec", nth(1n, fr), reverse(done)], allowAdt, stbl, rem);
      } else {
        return xaMpatSumEval(nth(2n, head(todo)), allowAdt, stbl, cons(["rec", nth(1n, fr), done, todo], rem));
      }
    }
  }
}

/** Summary of a top-level arm pattern. */
export function xaMpatSummary(p: unknown, allowAdt: unknown, stbl: unknown): unknown {
  return xaMpatSumEval(p, allowAdt, stbl, null);
}

/** Data type of a top-level variant summary (a variant, or an `or` of variants of one data type), else nil. */
export function xaMpatSumData(s: unknown): unknown {
  return xaMpatSumDataLoop([s], null);
}

/** Worklist of `xa-mpat-sum-data`: every leaf must be a variant summary of the same data type. */
export function xaMpatSumDataLoop(stk: unknown, d: unknown): unknown {
  if ((stk === null)) {
    return d;
  } else if (al_equal(head(head(stk)), "var")) {
    if (((d === null) || al_equal(d, nth(1n, head(stk))))) {
      return xaMpatSumDataLoop(tail(stk), nth(1n, head(stk)));
    } else {
      return null;
    }
  } else if ((al_equal(head(head(stk)), "or") && pairp(nth(1n, head(stk))))) {
    return xaMpatSumDataLoop(xaAppendFast(nth(1n, head(stk)), tail(stk)), d);
  } else {
    return null;
  }
}

/** Distinct data types of top-level variant summaries. */
export function xaMpatSumDatas(sums: unknown, acc: unknown): unknown {
  if ((sums === null)) {
    return reverse(acc);
  } else {
    const d = xaMpatSumData(head(sums));
    return xaMpatSumDatas(tail(sums), (((d === null) || al_truthy(xaMpatMemberEqualP(d, acc))) ? acc : cons(d, acc)));
  }
}

/** Matrix-view clauses whose top-level summary is a variant arm of data type `d`. */
export function xaMpatDataScls(mscls: unknown, sums: unknown, d: unknown, acc: unknown): unknown {
  if ((mscls === null)) {
    return reverse(acc);
  } else {
    return xaMpatDataScls(tail(mscls), tail(sums), d, (al_equal(xaMpatSumData(head(sums)), d) ? cons(head(mscls), acc) : acc));
  }
}

/** Variants of `vmeta` that the unguarded variant arms `dscls` do not cover (Maranget matrix per variant). */
export function xaMpatMissingVars(vmeta: unknown, drec: unknown, dscls: unknown, stbl: unknown, acc: unknown): unknown {
  if ((vmeta === null)) {
    return reverse(acc);
  } else {
    const vent = head(vmeta);
    const vn = head(vent);
    const rows = xaMacAdtUngVrows(dscls, vn, null);
    const raw = tail(assoc(vn, nth(5n, drec)));
    const types = xaMacMatFieldDomains(nth(3n, vent), raw, nth(4n, drec), null, null);
    const ok = ((!(rows === null)) ? xaMacMatExhaustLoop([cons(rows, types)], stbl) : null);
    return xaMpatMissingVars(tail(vmeta), drec, dscls, stbl, (al_truthy(ok) ? acc : cons(vn, acc)));
  }
}

/** Variant names of a data type record. */
export function xaMpatVnames(vmeta: unknown, acc: unknown): unknown {
  if ((vmeta === null)) {
    return reverse(acc);
  } else {
    return xaMpatVnames(tail(vmeta), cons(head(head(vmeta)), acc));
  }
}

/** Per data type of the arms: `(data (variants ...) (uncovered-by-variant-arms ...))`. */
export function xaMpatAdtInfo(datas: unknown, mscls: unknown, sums: unknown, stbl: unknown, acc: unknown): unknown {
  if ((datas === null)) {
    return reverse(acc);
  } else {
    const d = head(datas);
    const drec = xaSbGetVal(("__data_type:" + d), stbl);
    const vmeta = (pairp(drec) ? nth(2n, drec) : null);
    const dscls = xaMpatDataScls(mscls, sums, d, null);
    return xaMpatAdtInfo(tail(datas), mscls, sums, stbl, cons([d, xaMpatVnames(vmeta, null), xaMpatMissingVars(vmeta, drec, dscls, stbl, null)], acc));
  }
}

/** True for the synthetic wildcard `__xa_msyn` that `if-match` / `when-match` place in their fallback arm. */
export function xaMpatSynP(p: unknown): unknown {
  return (symbolp(p) && (al_bool((!(p === null))) && al_equal(al_str(p), "__xa_msyn")));
}

/** Data type of a top-level variant pattern (a variant, a nullary variant symbol or an `or` of them), else nil. */
export function xaMpatTopData(p: unknown, stbl: unknown): unknown {
  const hn = ((symbolp(p) && (!(p === null)) && (!(al_eq(p, true)))) ? stringDowncase(al_str(p)) : (al_truthy(xaMpatRecP(p)) ? "" : xaMpatHn(p)));
  if (al_equal(hn, "or")) {
    if (pairp(tail(p))) {
      return xaMpatTopData(nth(1n, p), stbl);
    } else {
      return null;
    }
  } else if (al_equal(hn, "")) {
    return null;
  } else {
    const vrec = xaSbGetVal(("__data_var:" + hn), stbl);
    if (pairp(vrec)) {
      return nth(0n, vrec);
    } else {
      return null;
    }
  }
}

/** Top-level alternatives of a clause pattern: the leaves of nested top-level `or` patterns, else the pattern. */
export function xaMpatTopAlts(stk: unknown, acc: unknown, n: unknown): unknown {
  if (((stk === null) || (n > 4096n))) {
    return reverse(acc);
  } else if ((al_equal(xaMpatHn(head(stk)), "or") && al_truthy(xaProperListP(tail(head(stk)))))) {
    return xaMpatTopAlts(xaAppendFast(tail(head(stk)), tail(stk)), acc, (n + 1n));
  } else {
    return xaMpatTopAlts(tail(stk), cons(head(stk), acc), (n + 1n));
  }
}

/** Scans split clauses for the typed-match triggers; returns `(rich-any rich-top nil-arm datas)`. */
export function xaMpatScanScls(scls: unknown, stbl: unknown, rich: unknown, top: unknown, nilp: unknown, datas: unknown): unknown {
  if ((scls === null)) {
    return [rich, top, nilp, datas];
  } else {
    const p = head(head(scls));
    return xaMpatScanAlts(tail(scls), stbl, (al_truthy(rich) ? rich : xaMpatRichP(p)), top, nilp, datas, xaMpatTopAlts([p], null, 0n));
  }
}

/** Folds the top-level alternatives of one clause into the scan state, then continues with the next clause. */
export function xaMpatScanAlts(scls: unknown, stbl: unknown, rich: unknown, top: unknown, nilp: unknown, datas: unknown, alts: unknown): unknown {
  if ((alts === null)) {
    return xaMpatScanScls(scls, stbl, rich, top, nilp, datas);
  } else {
    const p = head(alts);
    const d = xaMpatTopData(p, stbl);
    return xaMpatScanAlts(scls, stbl, rich, (al_truthy(top) ? top : al_or(xaMpatRecP(p), () => xaMpatTyP(p))), (
      al_truthy(nilp)
        ? nilp
        : (al_bool((p === null)) || (symbolp(p) && al_equal(stringDowncase(al_str(p)), "nil")))
    ), (((d === null) || al_truthy(xaMpatMemberEqualP(d, datas))) ? datas : cons(d, datas)), tail(alts));
  }
}

/**
 * Classifies a match: "typed" (a top-level record or type arm, a `nil` arm beside variants, variants of two
 * data types, or variants plus a nested record or type pattern), "rich" (only nested ones), or nil (unchanged).
 */
export function xaMpatMatchKind(scls: unknown, stbl: unknown): unknown {
  const sc = xaMpatScanScls(scls, stbl, null, null, null, null);
  const rich = nth(0n, sc);
  const datas = nth(3n, sc);
  if (al_truthy(nth(1n, sc))) {
    return "typed";
  } else if ((al_truthy(nth(2n, sc)) && (!(datas === null)))) {
    return "typed";
  } else if ((pairp(datas) && pairp(tail(datas)))) {
    return "typed";
  } else if ((al_truthy(rich) && (!(datas === null)))) {
    return "typed";
  } else if (al_truthy(rich)) {
    return "rich";
  } else {
    return null;
  }
}

/** Replaces a final synthetic `__xa_msyn` clause head with `_` in raw clauses (for the unchanged expansion). */
export function xaMpatDesynClauses(clauses: unknown, acc: unknown): unknown {
  if ((clauses === null)) {
    return reverse(acc);
  } else if (((tail(clauses) === null) && pairp(head(clauses)) && al_truthy(xaMpatSynP(head(head(clauses)))))) {
    return reverse(cons(cons(sym("_"), tail(head(clauses))), acc));
  } else {
    return xaMpatDesynClauses(tail(clauses), cons(head(clauses), acc));
  }
}

/** Untyped chain over reversed split clauses: rich arms through the probe compiler, others as before. */
export function xaMpatRichLoop(rscls: unknown, g: unknown, allowAdt: unknown, stbl: unknown, rinfo: unknown, fcache: unknown, sm: unknown, gid: unknown, acc: unknown): unknown {
  if ((rscls === null)) {
    return cons(acc, gid);
  } else {
    const scl = head(rscls);
    const pat = nth(0n, scl);
    const body = xaMacMkProgn(nth(3n, scl));
    const mr = (
      al_truthy(xaMpatRichP(pat))
        ? xaMpatRichArm(pat, nth(1n, scl), nth(2n, scl), body, acc, [g, null, allowAdt, stbl, rinfo, fcache, sm], gid)
        : xaMacMatchClauseOne(pat, nth(1n, scl), nth(2n, scl), body, g, allowAdt, stbl, gid, acc)
    );
    const _chk = xaMacSbxChk(head(mr), stbl);
    return xaMpatRichLoop(tail(rscls), g, allowAdt, stbl, rinfo, fcache, sm, tail(mr), head(mr));
  }
}

/** Summaries of the unguarded arms before each arm (priors), per arm in order (order-independent shared-tail list). */
export function xaMpatPriors(scls: unknown, sums: unknown, acc: unknown, out: unknown): unknown {
  if ((scls === null)) {
    return reverse(out);
  } else {
    return xaMpatPriors(tail(scls), tail(sums), (al_truthy(nth(1n, head(scls))) ? acc : cons(head(sums), acc)), cons(acc, out));
  }
}

/**
 * One arm of a typed match. Variant arms read their fields from a gensym narrowed to their data type; a final
 * binder arm binds the residual; record and type arms go through the probe compiler.
 */
export function xaMpatTypedArm(scl: unknown, sum_2: unknown, pri: unknown, g: unknown, allowAdt: unknown, stbl: unknown, rinfo: unknown, fcache: unknown, sm: unknown, gid: unknown, next: unknown): unknown {
  const pat = nth(0n, scl);
  const hasg = nth(1n, scl);
  const guard = nth(2n, scl);
  const body = xaMacMkProgn(nth(3n, scl));
  const d = xaMpatSumData(sum_2);
  if (al_truthy(xaMpatRichP(pat))) {
    return xaMpatRichArm(pat, hasg, guard, body, next, [g, pri, allowAdt, stbl, rinfo, fcache, sm], gid);
  } else if ((!(d === null))) {
    const gp = xaMacGensym(gid);
    const vn = head(gp);
    const mr = xaMacMatchClauseOne(pat, hasg, guard, body, vn, true, stbl, tail(gp), next);
    return cons(
      [
        sym("let"),
        [[vn, xaMpatMark(g, [sym("__xa_mty"), stringToSymbol(d), null, sym("variant")])]],
        head(mr)
      ],
      tail(mr)
    );
  } else if (al_truthy(xaMacPatVarSymP(pat, allowAdt, stbl))) {
    const b = [[pat, xaMpatMark(g, [sym("__xa_mty"), sym("any"), pri])]];
    return cons(
      (
        al_truthy(hasg)
          ? [sym("if"), [sym("let"), b, guard], [sym("let"), b, body], next]
          : [sym("let"), b, body]
      ),
      gid
    );
  } else {
    return xaMacMatchClauseOne(pat, hasg, guard, body, g, allowAdt, stbl, gid, next);
  }
}

/** Typed chain over reversed clauses with their summaries and priors (all reversed). */
export function xaMpatTypedLoop(rscls: unknown, rsums: unknown, rpris: unknown, g: unknown, allowAdt: unknown, stbl: unknown, rinfo: unknown, fcache: unknown, sm: unknown, gid: unknown, acc: unknown): unknown {
  if ((rscls === null)) {
    return cons(acc, gid);
  } else {
    const mr = xaMpatTypedArm(head(rscls), head(rsums), head(rpris), g, allowAdt, stbl, rinfo, fcache, sm, gid, acc);
    const _chk = xaMacSbxChk(head(mr), stbl);
    return xaMpatTypedLoop(tail(rscls), tail(rsums), tail(rpris), g, allowAdt, stbl, rinfo, fcache, sm, tail(mr), head(mr));
  }
}

/** Records the field keys of one record pattern into `(fset cnts order)` for multi-arm hoisting. */
export function xaMpatCountRecFields(fs: unknown, firstP: unknown, fset: unknown, cnts: unknown, order: unknown): unknown {
  if ((fs === null)) {
    return [fset, cnts, order];
  } else {
    const k = head(head(fs));
    const prev = xaSbGetVal(k, cnts);
    const nc = ((prev === null) ? 1n : (prev + 1n));
    const norder = ((prev === null) ? cons(k, order) : order);
    const nfset = (al_truthy(firstP) ? xaAvlPut(k, true, fset) : fset);
    return xaMpatCountRecFields(tail(fs), firstP, nfset, xaAvlPut(k, nc, cnts), norder);
  }
}

/** Counts top-level field-key occurrences across a consecutive run of `(record ...)` clauses (forward order). */
export function xaMpatRunKeyStats(scls: unknown, firstP: unknown, fset: unknown, cnts: unknown, order: unknown): unknown {
  if ((scls === null)) {
    return [fset, cnts, reverse(order)];
  } else {
    const fs = head(xaMpatParseRec(nth(0n, head(scls))));
    const st = xaMpatCountRecFields(fs, firstP, fset, cnts, order);
    return xaMpatRunKeyStats(tail(scls), null, nth(0n, st), nth(1n, st), nth(2n, st));
  }
}

/** Picks up to `lim` repeated keys to hoist: any key probed in >= 2 arms and in the first arm (or >= 3 arms). */
export function xaMpatSelectHoist(order: unknown, fset: unknown, cnts: unknown, lim: unknown, acc: unknown): unknown {
  if (((order === null) || (lim <= 0n))) {
    return reverse(acc);
  } else {
    const k = head(order);
    const c = xaSbGetVal(k, cnts);
    if (((c >= 2n) && (al_truthy(xaSbHasP(k, fset)) || (c >= 3n)))) {
      return xaMpatSelectHoist(tail(order), fset, cnts, (lim - 1n), cons(k, acc));
    } else {
      return xaMpatSelectHoist(tail(order), fset, cnts, lim, acc);
    }
  }
}

/** Allocates hoisted `map-get` temporaries for `keys`; returns `(fcache binds gid)` with binds in forward order. */
export function xaMpatAllocFcache(keys: unknown, g: unknown, mok: unknown, gid: unknown, fcache: unknown, binds: unknown): unknown {
  if ((keys === null)) {
    return [fcache, reverse(binds), gid];
  } else {
    const k = head(keys);
    const gp = xaMacGensym(gid);
    const ck = head(gp);
    const rd = xaMpatMany([sym("__xa_b_map-get"), g, [sym("quote"), stringToSymbol(k)]]);
    const rhs = ((mok === null) ? rd : [sym("if"), mok, rd, null]);
    return xaMpatAllocFcache(tail(keys), g, mok, tail(gp), xaAvlPut(k, ck, fcache), cons([ck, rhs], binds));
  }
}

/**
 * Splits forward clauses/summaries/priors into chunks: `('rec-run rscls rsums rpris fwd-scls)` for >= 2 consecutive
 * top-level `(record ...)` arms, or `('one scl sum pri)` otherwise; returns chunks in reversed order.
 */
export function xaMpatChunkArms(scls: unknown, sums: unknown, pris: unknown, rScls: unknown, rSums: unknown, rPris: unknown, acc: unknown): unknown {
  if ((scls === null)) {
    return xaMpatFlushRun(rScls, rSums, rPris, acc);
  } else if (al_truthy(xaMpatRecP(nth(0n, head(scls))))) {
    return xaMpatChunkArms(tail(scls), ((sums === null) ? null : tail(sums)), ((pris === null) ? null : tail(pris)), cons(head(scls), rScls), ((sums === null) ? null : cons(head(sums), rSums)), ((pris === null) ? null : cons(head(pris), rPris)), acc);
  } else {
    const acc1 = xaMpatFlushRun(rScls, rSums, rPris, acc);
    return xaMpatChunkArms(tail(scls), ((sums === null) ? null : tail(sums)), ((pris === null) ? null : tail(pris)), null, null, null, cons(
      [
        sym("one"),
        head(scls),
        ((sums === null) ? null : head(sums)),
        ((pris === null) ? null : head(pris))
      ],
      acc1
    ));
  }
}

/** Flushes an accumulated reversed record run onto `acc` (a 1-arm run stays `'one`, >= 2 becomes `'rec-run`). */
export function xaMpatFlushRun(rScls: unknown, rSums: unknown, rPris: unknown, acc: unknown): unknown {
  if ((rScls === null)) {
    return acc;
  } else if ((tail(rScls) === null)) {
    return cons(
      [
        sym("one"),
        head(rScls),
        ((rSums === null) ? null : head(rSums)),
        ((rPris === null) ? null : head(rPris))
      ],
      acc
    );
  } else {
    return cons([sym("rec-run"), rScls, rSums, rPris, reverse(rScls)], acc);
  }
}

/** Compiles one consecutive record-arm run with one hoisted `mapp` test and one hoisted `map-get` per repeated key. */
export function xaMpatCompileRecRun(ch: unknown, g: unknown, allowAdt: unknown, stbl: unknown, rinfo: unknown, typedP: unknown, gid: unknown, acc: unknown): unknown {
  const rscls = nth(1n, ch);
  const rsums = nth(2n, ch);
  const rpris = nth(3n, ch);
  const st = xaMpatRunKeyStats(nth(4n, ch), true, null, null, null);
  const hkeys = xaMpatSelectHoist(nth(2n, st), nth(0n, st), nth(1n, st), 8n, null);
  const knownRec = al_bool((!(rinfo === null)));
  const smallAcc = ((!al_truthy(knownRec)) ? xaMpatSmallExprP(acc, 24n) : null);
  const mgp = ((al_truthy(knownRec) || al_truthy(smallAcc)) ? cons(null, gid) : xaMacGensym(gid));
  const mok = head(mgp);
  const fc = xaMpatAllocFcache(hkeys, g, mok, tail(mgp), null, null);
  const sm = ((mok === null) ? true : mok);
  const inner = (
    al_truthy(typedP)
      ? xaMpatTypedLoop(rscls, rsums, rpris, g, allowAdt, stbl, rinfo, nth(0n, fc), sm, nth(2n, fc), acc)
      : xaMpatRichLoop(rscls, g, allowAdt, stbl, rinfo, nth(0n, fc), sm, nth(2n, fc), acc)
  );
  const wrapped = (al_truthy(knownRec) ? xaMpatLetStar(nth(1n, fc), head(inner)) : (al_truthy(smallAcc) ? [sym("if"), [sym("__xa_b_mapp"), g], xaMpatLetStar(nth(1n, fc), head(inner)), acc] : [sym("let*"), cons([mok, [sym("__xa_b_mapp"), g]], nth(1n, fc)), head(inner)]));
  const _chk = xaMacSbxChk(wrapped, stbl);
  return cons(wrapped, tail(inner));
}

/** Compiles reversed arm chunks bottom-up, sharing `mapp` and repeated field probes across consecutive record arms. */
export function xaMpatCompileChunks(rchunks: unknown, g: unknown, allowAdt: unknown, stbl: unknown, rinfo: unknown, typedP: unknown, gid: unknown, acc: unknown): unknown {
  if ((rchunks === null)) {
    return cons(acc, gid);
  } else {
    const ch = head(rchunks);
    const sm = ((!(rinfo === null)) ? true : null);
    const mr = (
      al_eq(head(ch), sym("rec-run"))
        ? xaMpatCompileRecRun(ch, g, allowAdt, stbl, rinfo, typedP, gid, acc)
        : (() => {
          const r1 = (
            al_truthy(typedP)
              ? xaMpatTypedArm(nth(1n, ch), nth(2n, ch), nth(3n, ch), g, allowAdt, stbl, rinfo, null, sm, gid, acc)
              : (() => {
                const scl = nth(1n, ch);
                const pat = nth(0n, scl);
                const body = xaMacMkProgn(nth(3n, scl));
                if (al_truthy(xaMpatRichP(pat))) {
                  return xaMpatRichArm(pat, nth(1n, scl), nth(2n, scl), body, acc, [g, null, allowAdt, stbl, rinfo, null, sm], gid);
                } else {
                  return xaMacMatchClauseOne(pat, nth(1n, scl), nth(2n, scl), body, g, allowAdt, stbl, gid, acc);
                }
              })()
          );
          const _chk = xaMacSbxChk(head(r1), stbl);
          return r1;
        })()
    );
    return xaMpatCompileChunks(tail(rchunks), g, allowAdt, stbl, rinfo, typedP, tail(mr), head(mr));
  }
}

/** Summaries of every clause. */
export function xaMpatSummaries(scls: unknown, allowAdt: unknown, stbl: unknown, acc: unknown): unknown {
  if ((scls === null)) {
    return reverse(acc);
  } else {
    return xaMpatSummaries(tail(scls), allowAdt, stbl, cons(xaMpatSummary(head(head(scls)), allowAdt, stbl), acc));
  }
}

/** `(pat summary guarded-p synthetic-p)` per arm for the `__xa_mexh` marker. */
export function xaMpatMexhArms(scls: unknown, sums: unknown, synidx: unknown, i: unknown, acc: unknown): unknown {
  if ((scls === null)) {
    return reverse(acc);
  } else {
    return xaMpatMexhArms(tail(scls), tail(sums), synidx, (i + 1n), cons([head(head(scls)), head(sums), nth(1n, head(scls)), al_equal(i, synidx)], acc));
  }
}

/** Index of a final synthetic arm, or -1; and the clauses with its head replaced by `_`. */
export function xaMpatSynSplit(scls: unknown): unknown {
  const n = xaListLen(scls);
  if (((n > 0n) && al_truthy(xaMpatSynP(head(nth((n - 1n), scls)))))) {
    return cons((n - 1n), xaMpatDesynClauses(scls, null));
  } else {
    return cons(-1n, scls);
  }
}

/** Expands a typed or rich match (`kind` from `xa-mpat-match-kind`) over split clauses. */
export function xaMpatExpandMatch(scrut: unknown, scls0: unknown, stbl0: unknown, gid0: unknown, kind: unknown): unknown {
  const ss = xaMpatSynSplit(scls0);
  const scls = tail(ss);
  const _v = xaMpatValidateAll(scls, stbl0);
  const view = xaMpatViewScls(scls, "dup", null);
  const adt = xaMacAdtDetect(view, stbl0);
  const allowAdt = ((!(adt === null)) ? true : xaMacHasAnyAdtP(view, stbl0));
  const _dup = xaMacCheckClauseDups(view, allowAdt, stbl0);
  const gp = xaMacGensym(gid0);
  const g = head(gp);
  const srt = xaMacScrutRawt(scrut, stbl0);
  const rinfo = xaMpatSrtRec(srt);
  const stbl = ((srt === null) ? stbl0 : xaAvlPut((" ?mvty:" + al_str(g)), srt, stbl0));
  if (al_equal(kind, "rich")) {
    const rchunks = xaMpatChunkArms(scls, null, null, null, null, null, null);
    const cr = xaMpatCompileChunks(rchunks, g, allowAdt, stbl, rinfo, null, tail(gp), null);
    return cons([sym("let"), [[g, scrut]], head(cr)], tail(cr));
  } else {
    const sums = xaMpatSummaries(scls, allowAdt, stbl, null);
    const pris = xaMpatPriors(scls, sums, null, null);
    const rchunks = xaMpatChunkArms(scls, sums, pris, null, null, null, null);
    const cr = xaMpatCompileChunks(rchunks, g, allowAdt, stbl, rinfo, true, tail(gp), [sym("__xa_b_error"), "Match failure"]);
    const mscls = xaMpatViewScls(scls, "mat", null);
    const info = xaMpatAdtInfo(xaMpatSumDatas(sums, null), mscls, sums, stbl, null);
    const spec = [sym("__xa_mexh"), g, xaMpatMexhArms(scls, sums, head(ss), 0n, null), info];
    return cons([sym("let"), [[g, scrut]], xaMpatMark(head(cr), spec)], tail(cr));
  }
}

/** Validates the record and type patterns of every clause. */
export function xaMpatValidateAll(scls: unknown, stbl: unknown): unknown {
  if ((scls === null)) {
    return true;
  } else {
    const _v = xaMpatValidateLoop([cons(head(head(scls)), null)], stbl);
    return xaMpatValidateAll(tail(scls), stbl);
  }
}

/** True for the name of one of the four binding forms (the frontend scan sets its macro-expansion flag for them). */
export function xaMpatBformNameP(s: unknown): unknown {
  return xaStrIn(s, "if-some", "when-some", "if-match", "when-match");
}

/** True for a symbol usable as a binder: not `nil`, `t`, `_`, a keyword or empty. */
export function xaMpatVarOkP(x: unknown): unknown {
  return (
    symbolp(x)
      ? (
        (!(x === null))
          ? (
            (!(al_eq(x, true)))
              ? (() => {
                const s = al_str(x);
                return (
                  al_bool((al_len(s) > 0n)) &&
                  (
                    al_bool((!(al_equal(al_at(s, 0n), 58n)))) &&
                    al_bool((xaStrIn(stringDowncase(s), "nil", "t", "_") === null))
                  )
                );
              })()
              : null
          )
          : null
      )
      : null
  );
}

/** True for a binding entry `(x e)` or `((x T) e)`. */
export function xaMpatBndOkP(b: unknown): unknown {
  return (
    pairp(b)
      ? (
        al_truthy(xaProperListP(b))
          ? (
            al_equal(xaListLen(b), 2n)
              ? al_or(
                xaMpatVarOkP(head(b)),
                () => (
                  pairp(head(b))
                    ? (
                      al_truthy(xaProperListP(head(b)))
                        ? (al_equal(xaListLen(head(b)), 2n) ? xaMpatVarOkP(head(head(b))) : null)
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
  );
}

/** True when every entry of a binding list is well formed. */
export function xaMpatBndsOkP(bs: unknown): unknown {
  if ((bs === null)) {
    return true;
  } else if ((pairp(bs) === null)) {
    return null;
  } else if (al_truthy(xaMpatBndOkP(head(bs)))) {
    return xaMpatBndsOkP(tail(bs));
  } else {
    return null;
  }
}

/** Normalizes the binding spec of `if-some` / `when-some` into a binding list, or raises the shape diagnostic. */
export function xaMpatSomeBnds(nm: unknown, spec: unknown): unknown {
  if ((pairp(spec) && symbolp(head(spec)) && al_truthy(xaMpatBndOkP(spec)))) {
    return [spec];
  } else if ((pairp(spec) && pairp(head(spec)) && al_truthy(xaMpatBndsOkP(spec)))) {
    return spec;
  } else {
    throw new Error((nm + ": expected (var expr) or ((var expr) ...) with valid variable symbols"));
  }
}

/** Binder of entry `b` as written (`x` or `(x T)`) bound to `e` in a `let` binding. */
export function xaMpatBndAs(b: unknown, e: unknown): unknown {
  return [head(b), e];
}

/**
 * `let` bindings of entries `bs` to gensyms `gs`: every binder reads its gensym through an `__xa_nn` (non-nil)
 * marker, which both the generic checker and Pass B's local inferencer type as the non-`nil` part.
 */
export function xaMpatSomeBinds(bs: unknown, gs: unknown, acc: unknown): unknown {
  if ((bs === null)) {
    return reverse(acc);
  } else {
    return xaMpatSomeBinds(tail(bs), tail(gs), cons(xaMpatBndAs(head(bs), xaMpatMark(head(gs), [sym("__xa_nn")])), acc));
  }
}

/** The `let*` chain of gensyms: g1 = e1, gi = (if (null g{i-1}) nil (let (<b1..b{i-1}>) ei)). */
export function xaMpatSomeChain(bs: unknown, gs: unknown, done: unknown, dgs: unknown, acc: unknown): unknown {
  if ((bs === null)) {
    return reverse(acc);
  } else {
    const b = head(bs);
    const g = head(gs);
    const init = (
      (done === null)
        ? nth(1n, b)
        : [
          sym("if"),
          [sym("__xa_b_null"), head(dgs)],
          null,
          [sym("let*"), xaMpatSomeBinds(reverse(done), reverse(dgs), null), nth(1n, b)]
        ]
    );
    return xaMpatSomeChain(tail(bs), tail(gs), cons(b, done), cons(g, dgs), cons([g, init], acc));
  }
}

/** Expands `if-some` (and `when-some` via `then`): one `else`, typed binders at every placement. */
export function xaMpatIfSome(nm: unknown, spec: unknown, then: unknown, else_: unknown, gid: unknown): unknown {
  const bs = xaMpatSomeBnds(nm, spec);
  const gsr = xaMpatGensyms(xaListLen(bs), gid, null);
  const gs = head(gsr);
  const chain = xaMpatSomeChain(bs, gs, null, null, null);
  const last = nth((xaListLen(gs) - 1n), gs);
  return cons(
    [
      sym("let*"),
      chain,
      [sym("if"), [sym("__xa_b_null"), last], else_, [sym("let*"), xaMpatSomeBinds(bs, gs, null), then]]
    ],
    tail(gsr)
  );
}

/** Rewrites one of the four binding forms into core forms (`let*` / `if` / `match`); returns `(form . gid)`. */
export function xaMpatBindingForm(hn: unknown, args: unknown, gid: unknown): unknown {
  const n = xaChkPlen(args, 0n);
  if (al_equal(hn, "if-some")) {
    if ((n < 2n)) {
      throw new Error("if-some: expected (var expr) or ((var expr) ...) with valid variable symbols");
    } else if ((n > 3n)) {
      throw new Error("if-some: expected at most 1 else expression");
    } else {
      return xaMpatIfSome("if-some", head(args), nth(1n, args), (al_equal(n, 3n) ? nth(2n, args) : null), gid);
    }
  } else if (al_equal(hn, "when-some")) {
    if ((n < 2n)) {
      throw new Error("when-some: expected (var expr) or ((var expr) ...) with valid variable symbols");
    } else {
      return xaMpatIfSome("when-some", head(args), xaMacMkProgn(tail(args)), null, gid);
    }
  } else if (al_equal(hn, "if-match")) {
    if (((n < 3n) || (n > 4n))) {
      throw new Error("if-match: expected (if-match pattern expr then [else])");
    } else {
      return cons(
        [
          sym("match"),
          nth(1n, args),
          [head(args), nth(2n, args)],
          [sym("__xa_msyn"), (al_equal(n, 4n) ? nth(3n, args) : null)]
        ],
        gid
      );
    }
  } else {
    if ((n < 3n)) {
      throw new Error("when-match: expected (when-match pattern expr body ...)");
    } else {
      return cons(
        [
          sym("match"),
          nth(1n, args),
          [head(args), xaMacMkProgn(tail(tail(args)))],
          [sym("__xa_msyn"), null]
        ],
        gid
      );
    }
  }
}

/** True when a pattern holds a type or a record pattern (so it may carry slots). */
export function xaMpatPslotsP(p: unknown): unknown {
  return xaMpatRichP(p);
}

/** Pushes record field items as `(item . "f")` frames, first item on top. */
export function xaMpatPushItems(ritems: unknown, rem: unknown): unknown {
  if ((ritems === null)) {
    return rem;
  } else {
    return xaMpatPushItems(tail(ritems), cons(cons(head(ritems), "f"), rem));
  }
}

/**
 * Slot of one record field item: a default `("D" e)` (also pushing its binder sub-pattern in full mode), a pun
 * `("B" sym)` in full mode, or nil after pushing the field's sub-pattern; returns `(slot . stk)`.
 */
export function xaMpatPslotItem(it: unknown, rem: unknown, full: unknown): unknown {
  if ((xaProperListP(it) === null)) {
    return cons(null, rem);
  } else if (al_equal(xaListLen(it), 4n)) {
    return cons(["D", nth(3n, it)], (al_truthy(full) ? cons(cons(nth(2n, it), "p"), rem) : rem));
  } else if (al_equal(xaListLen(it), 3n)) {
    return cons(null, cons(cons(nth(2n, it), "p"), rem));
  } else if (al_equal(xaListLen(it), 2n)) {
    return cons(null, cons(cons(nth(1n, it), "p"), rem));
  } else if ((al_truthy(full) && al_equal(xaListLen(it), 1n) && al_truthy(xaRecKwName(head(it))))) {
    return cons(["B", stringToSymbol(al_sub(xaRecKwName(head(it)), 1n, al_len(xaRecKwName(head(it)))))], rem);
  } else {
    return cons(null, rem);
  }
}

/**
 * Explicit-stack pre-order collection of the type and default slots of a pattern; in `full` mode every maximal
 * record-and-type-free sub-pattern is a `("P" p)` slot (not descended) and every pun a `("B" sym)` slot.
 */
export function xaMpatPslotsLoop(stk: unknown, acc: unknown, full: unknown): unknown {
  if ((stk === null)) {
    return reverse(acc);
  } else {
    const top = head(stk);
    const rem = tail(stk);
    if (al_equal(tail(top), "f")) {
      const r = xaMpatPslotItem(head(top), rem, full);
      return xaMpatPslotsLoop(tail(r), ((head(r) === null) ? acc : cons(head(r), acc)), full);
    } else {
      const p = head(top);
      const hn = xaMpatHn(p);
      if ((al_truthy(full) && (xaMpatRichP(p) === null))) {
        return xaMpatPslotsLoop(rem, cons(["P", p], acc), full);
      } else if ((al_equal(hn, "") ||
        al_equal(hn, "quote") ||
        al_equal(hn, "__xa_vec_lit") ||
        (xaProperListP(p) === null))) {
        return xaMpatPslotsLoop(rem, acc, full);
      } else if (al_equal(hn, ":")) {
        if (al_equal(xaListLen(p), 3n)) {
          return xaMpatPslotsLoop(cons(cons(nth(1n, p), "p"), rem), cons(["T", nth(2n, p)], acc), full);
        } else {
          return xaMpatPslotsLoop(rem, acc, full);
        }
      } else if (al_equal(hn, "record")) {
        return xaMpatPslotsLoop(xaMpatPushItems(reverse(tail(p)), rem), acc, full);
      } else {
        return xaMpatPslotsLoop(xaMpatPushKids(reverse(tail(p)), "p", rem), acc, full);
      }
    }
  }
}

/** Type and default slots of a pattern, pre-order. */
export function xaMpatPslots(p: unknown): unknown {
  return xaMpatPslotsLoop([cons(p, "p")], null, null);
}

/** Full slots of a pattern (types, defaults, puns and maximal plain sub-patterns), pre-order. */
export function xaMpatPslotsFull(p: unknown): unknown {
  return xaMpatPslotsLoop([cons(p, "p")], null, true);
}

/**
 * Rebuilds a record field item, taking a new default (and its binder sub-pattern in full mode) or a pun slot in full
 * mode from `vals`, or rebuilding its sub-pattern; returns `(item . vals)`.
 */
export function xaMpatPfillItem(it: unknown, vals: unknown, full: unknown): unknown {
  if ((xaProperListP(it) === null)) {
    return cons(it, vals);
  } else if (al_equal(xaListLen(it), 4n)) {
    if (al_truthy(full)) {
      const r = xaMpatPfillEval(nth(2n, it), tail(vals), null, full);
      return cons([nth(0n, it), nth(1n, it), head(r), head(vals)], tail(r));
    } else {
      return cons([nth(0n, it), nth(1n, it), nth(2n, it), head(vals)], tail(vals));
    }
  } else if (al_equal(xaListLen(it), 3n)) {
    const r = xaMpatPfillEval(nth(2n, it), vals, null, full);
    return cons([nth(0n, it), nth(1n, it), head(r)], tail(r));
  } else if (al_equal(xaListLen(it), 2n)) {
    const r = xaMpatPfillEval(nth(1n, it), vals, null, full);
    return cons([nth(0n, it), head(r)], tail(r));
  } else if ((al_truthy(full) && al_equal(xaListLen(it), 1n) && al_truthy(xaRecKwName(head(it))))) {
    return cons(it, tail(vals));
  } else {
    return cons(it, vals);
  }
}

/** Rebuilds record items in order; returns `(items . vals)`. */
export function xaMpatPfillItems(items: unknown, vals: unknown, acc: unknown, full: unknown): unknown {
  if ((items === null)) {
    return cons(reverse(acc), vals);
  } else {
    const r = xaMpatPfillItem(head(items), vals, full);
    return xaMpatPfillItems(tail(items), tail(r), cons(head(r), acc), full);
  }
}

/** Explicit-stack pattern rebuild consuming new slot values in pre-order; returns `(pattern . vals)`. */
export function xaMpatPfillEval(p: unknown, vals: unknown, kstk: unknown, full: unknown): unknown {
  const hn = xaMpatHn(p);
  if ((al_truthy(full) && (xaMpatRichP(p) === null))) {
    return xaMpatPfillCont(head(vals), tail(vals), kstk, full);
  } else if ((al_equal(hn, "") ||
    al_equal(hn, "quote") ||
    al_equal(hn, "__xa_vec_lit") ||
    (xaProperListP(p) === null))) {
    return xaMpatPfillCont(p, vals, kstk, full);
  } else if (al_equal(hn, ":")) {
    if (al_equal(xaListLen(p), 3n)) {
      return xaMpatPfillEval(nth(1n, p), tail(vals), cons([":", head(p), head(vals)], kstk), full);
    } else {
      return xaMpatPfillCont(p, vals, kstk, full);
    }
  } else if (al_equal(hn, "record")) {
    const r = xaMpatPfillItems(tail(p), vals, null, full);
    return xaMpatPfillCont(cons(head(p), head(r)), tail(r), kstk, full);
  } else if ((tail(p) === null)) {
    return xaMpatPfillCont(p, vals, kstk, full);
  } else {
    return xaMpatPfillEval(nth(1n, p), vals, cons(["l", [head(p)], tail(tail(p))], kstk), full);
  }
}

/** Continuation of `xa-mpat-pfill-eval`. */
export function xaMpatPfillCont(val: unknown, vals: unknown, kstk: unknown, full: unknown): unknown {
  if ((kstk === null)) {
    return cons(val, vals);
  } else {
    const fr = head(kstk);
    const rem = tail(kstk);
    if (al_equal(head(fr), ":")) {
      return xaMpatPfillCont([nth(1n, fr), val, nth(2n, fr)], vals, rem, full);
    } else {
      const ndone = cons(val, nth(1n, fr));
      const todo = nth(2n, fr);
      if (pairp(todo)) {
        return xaMpatPfillEval(head(todo), vals, cons(["l", ndone, tail(todo)], rem), full);
      } else {
        return xaMpatPfillCont(reverse(ndone), vals, rem, full);
      }
    }
  }
}

/** Rebuilds pattern `p` with new slot values `vals` (same order as `xa-mpat-pslots`). */
export function xaMpatPfill(p: unknown, vals: unknown): unknown {
  return head(xaMpatPfillEval(p, vals, null, null));
}

/** Rebuilds pattern `p` with new full-slot values (same order as `xa-mpat-pslots-full`). */
export function xaMpatPfillFull(p: unknown, vals: unknown): unknown {
  return head(xaMpatPfillEval(p, vals, null, true));
}

/** Default expressions of a pattern's record fields (pre-order), for walkers that only need the expressions. */
export function xaMpatDfltExprs(p: unknown): unknown {
  if ((xaMpatPslotsP(p) === null)) {
    return null;
  } else {
    return xaMpatDfltExprsLoop(xaMpatPslots(p), null);
  }
}

/** Keeps the values of `("D" e)` slots. */
export function xaMpatDfltExprsLoop(slots: unknown, acc: unknown): unknown {
  if ((slots === null)) {
    return reverse(acc);
  } else if (al_equal(head(head(slots)), "D")) {
    return xaMpatDfltExprsLoop(tail(slots), cons(nth(1n, head(slots)), acc));
  } else {
    return xaMpatDfltExprsLoop(tail(slots), acc);
  }
}

/** Values of slots, without their tags. */
export function xaMpatSlotVals(slots: unknown, acc: unknown): unknown {
  if ((slots === null)) {
    return reverse(acc);
  } else {
    return xaMpatSlotVals(tail(slots), cons(nth(1n, head(slots)), acc));
  }
}

/**
 * Refined-alias marking for `xa-ref-desugar`: wraps the type of every type pattern that names a refined alias in
 * `(__xa_refined T)`, since refined aliases are erased to their base type before the checker sees the pattern.
 */
export function xaMpatRefMarkSlots(slots: unknown, rtab: unknown, acc: unknown): unknown {
  if ((slots === null)) {
    return reverse(acc);
  } else {
    const s = head(slots);
    const v = nth(1n, s);
    return xaMpatRefMarkSlots(tail(slots), rtab, cons(
      (
        (al_equal(head(s), "T") && al_truthy(xaMpatNamesRefinedP([v], rtab)))
          ? [sym("__xa_refined"), v, formatSexp(v)]
          : v
      ),
      acc
    ));
  }
}

/** True when a raw type mentions a refined alias name of `rtab` (outside quotes). */
export function xaMpatNamesRefinedP(stk: unknown, rtab: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else if ((symbolp(head(stk)) &&
    (!(head(stk) === null)) &&
    (!(xaAvlGet(stringDowncase(al_str(head(stk))), rtab) === null)))) {
    return true;
  } else if ((pairp(head(stk)) && al_equal(xaMpatHn(head(stk)), "quote"))) {
    return xaMpatNamesRefinedP(tail(stk), rtab);
  } else if (pairp(head(stk))) {
    return xaMpatNamesRefinedP(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), rtab);
  } else {
    return xaMpatNamesRefinedP(tail(stk), rtab);
  }
}

/** Marks refined-alias pattern types in the clauses of every `match` in `forms` (explicit-stack tree rebuild). */
export function xaMpatRefMarkEval(e: unknown, rtab: unknown, kstk: unknown): unknown {
  if ((pairp(e) === null)) {
    return xaMpatRefMarkCont(e, rtab, kstk);
  } else if (al_equal(xaMpatHn(e), "quote")) {
    return xaMpatRefMarkCont(e, rtab, kstk);
  } else if ((al_equal(xaMpatHn(e), "match") && pairp(tail(e)) && al_truthy(xaProperListP(e)))) {
    return xaMpatRefMarkEval(cons(sym("__xa_mrm_match"), cons(nth(1n, e), xaMpatRefMarkCls(tail(tail(e)), rtab, null))), rtab, kstk);
  } else if ((al_truthy(xaStrIn(xaMpatHn(e), "if-match", "when-match")) &&
    pairp(tail(e)) &&
    al_truthy(xaProperListP(e)))) {
    const p = nth(1n, e);
    return xaMpatRefMarkEval(cons(
      (al_equal(xaMpatHn(e), "if-match") ? sym("__xa_mrm_if_match") : sym("__xa_mrm_when_match")),
      cons(
        (
          al_truthy(xaMpatPslotsP(p))
            ? xaMpatPfill(p, xaMpatRefMarkSlots(xaMpatPslots(p), rtab, null))
            : p
        ),
        tail(tail(e))
      )
    ), rtab, kstk);
  } else {
    return xaMpatRefMarkEval(head(e), rtab, cons([null, tail(e)], kstk));
  }
}

/** Continuation of `xa-mpat-ref-mark-eval`; restores the `match` head after its clauses were marked. */
export function xaMpatRefMarkCont(val: unknown, rtab: unknown, kstk: unknown): unknown {
  if ((kstk === null)) {
    return val;
  } else {
    const fr = head(kstk);
    const ndone = cons(val, nth(0n, fr));
    const todo = nth(1n, fr);
    if (pairp(todo)) {
      return xaMpatRefMarkEval(head(todo), rtab, cons([ndone, tail(todo)], tail(kstk)));
    } else {
      const r = xaRevPrepend(ndone, todo);
      return xaMpatRefMarkCont(xaMpatRefUnsentinel(r), rtab, tail(kstk));
    }
  }
}

/** Restores the head a marking sentinel stands for. */
export function xaMpatRefUnsentinel(r: unknown): unknown {
  if (al_eq(head(r), sym("__xa_mrm_match"))) {
    return cons(sym("match"), tail(r));
  } else if (al_eq(head(r), sym("__xa_mrm_if_match"))) {
    return cons(sym("if-match"), tail(r));
  } else if (al_eq(head(r), sym("__xa_mrm_when_match"))) {
    return cons(sym("when-match"), tail(r));
  } else {
    return r;
  }
}

/** Marks the patterns of match clauses. */
export function xaMpatRefMarkCls(cls: unknown, rtab: unknown, acc: unknown): unknown {
  if ((pairp(cls) === null)) {
    return xaRevPrepend(acc, cls);
  } else if ((pairp(head(cls)) && al_truthy(xaMpatPslotsP(head(head(cls)))))) {
    const p = head(head(cls));
    return xaMpatRefMarkCls(tail(cls), rtab, cons(cons(xaMpatPfill(p, xaMpatRefMarkSlots(xaMpatPslots(p), rtab, null)), tail(head(cls))), acc));
  } else {
    return xaMpatRefMarkCls(tail(cls), rtab, cons(head(cls), acc));
  }
}

/**
 * Entry point used by `xa-ref-desugar` when the unit declares refined aliases; aliases whose bodies mention a
 * refined alias (`(type PosRec (record (:x Pos)))`) count as refined too.
 */
export function xaMpatRefMark(forms: unknown, rtab: unknown): unknown {
  if ((rtab === null)) {
    return forms;
  } else {
    return xaMpatRefMarkEval(forms, xaMpatRefClosure(xaMpatAliasDefs(forms, null, 0n), rtab, 0n), null);
  }
}

/**
 * `(name . target)` of every plain or generic `(type Name Target)` / `(type (Name a ...) Target)` alias at top level
 * or in a module body.
 */
export function xaMpatAliasDefs(stk: unknown, acc: unknown, n: unknown): unknown {
  if (((stk === null) || (n > 1000000n))) {
    return acc;
  } else {
    const f = head(stk);
    if ((pairp(f) &&
      al_equal(xaMpatHn(f), "type") &&
      pairp(tail(f)) &&
      pairp(tail(tail(f))) &&
      al_truthy((() => {
        const nm = xaDefHdrName(nth(1n, f));
        return (symbolp(nm) && al_bool((!(nm === null))));
      })()))) {
      return xaMpatAliasDefs(tail(stk), cons(cons(stringDowncase(al_str(xaDefHdrName(nth(1n, f)))), nth(2n, f)), acc), (n + 1n));
    } else if ((pairp(f) && al_equal(xaMpatHn(f), "module") && al_truthy(xaProperListP(f)))) {
      return xaMpatAliasDefs(xaAppendFast(tail(f), tail(stk)), acc, (n + 1n));
    } else {
      return xaMpatAliasDefs(tail(stk), acc, (n + 1n));
    }
  }
}

/** Fixpoint: adds every alias whose target mentions a refined name until nothing changes. */
export function xaMpatRefClosure(defs: unknown, rtab: unknown, n: unknown): unknown {
  const r = xaMpatRefClosureStep(defs, rtab, null);
  if (((tail(r) === null) || (n > 256n))) {
    return head(r);
  } else {
    return xaMpatRefClosure(defs, head(r), (n + 1n));
  }
}

/** One closure pass; returns `(rtab . changed-p)`. */
export function xaMpatRefClosureStep(defs: unknown, rtab: unknown, changed: unknown): unknown {
  if ((defs === null)) {
    return cons(rtab, changed);
  } else if (((xaAvlGet(head(head(defs)), rtab) === null) &&
    al_truthy(xaMpatNamesRefinedP([tail(head(defs))], rtab)))) {
    return xaMpatRefClosureStep(tail(defs), xaAvlPut(head(head(defs)), true, rtab), true);
  } else {
    return xaMpatRefClosureStep(tail(defs), rtab, changed);
  }
}

