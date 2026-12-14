// [Alien pure view (js) | 181 fns, 0 structs | 24 effectful]
// effects: sys-exec=9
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
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Return the length of a proper list, or -1 if the list is dotted/improper. */
/** @param {unknown} xs @param {bigint} acc @returns {bigint} */
function xacProperListLenLoop(xs, acc) {
  if ((xs === null)) {
    return acc;
  } else if (pairp(xs)) {
    return xacProperListLenLoop(tail(xs), al_wrap((acc + 1n)));
  } else {
    return -1n;
  }
}

/** Test whether an AST node is a symbol beginning with '!' (capability annotation). */
/** @param {unknown} x @returns {boolean} */
function xacBangSymP(x) {
  return (
    symbolp(x)
      ? (() => {
        const s = al_str(x);
        return (al_bool((al_len(s) > 0n)) && al_bool((al_at(s, 0n) === 33n)));
      })()
      : null
  );
}

/** Lowercase a symbol name and strip a leading '!' if present. */
/** @param {string} sym_2 @returns {string} */
function xacUnbangStr(sym_2) {
  const s = stringDowncase(al_str(sym_2));
  if (((al_len(s) > 1n) && (al_at(s, 0n) === 33n))) {
    return al_sub(s, 1n, al_len(s));
  } else {
    return s;
  }
}

/** Test whether an AST node is the return-type arrow symbol '->'. */
/** @param {unknown} x @returns {boolean} */
function xacArrowSymP(x) {
  return (symbolp(x) && al_equal(stringDowncase(al_str(x)), "->"));
}

/** Check whether a lowercased capability name (including 'dyn') is recognized in function signatures. */
/** @param {string} low @returns {boolean} */
function xacValidCapNameP(low) {
  return (
    al_equal(low, "io") ||
    (
      al_equal(low, "fs-ro") ||
      (
        al_equal(low, "fs-rw") ||
        (
          al_equal(low, "fs") ||
          (
            al_equal(low, "net") ||
            (
              al_equal(low, "exec") ||
              (
                al_equal(low, "actors") ||
                (al_equal(low, "jit") || (al_equal(low, "try") || al_equal(low, "dyn")))
              )
            )
          )
        )
      )
    )
  );
}

/** Check whether an AST node is a valid '!cap' capability symbol. */
/** @param {unknown} x @returns {boolean} */
function xacValidCapSymP(x) {
  return (al_truthy(xacBangSymP(x)) ? xacValidCapNameP(xacUnbangStr(x)) : null);
}

/** Check whether an AST node is a non-empty proper list of valid '!cap' capability symbols. */
/** @param {unknown} xs @returns {boolean} */
function xacValidCapListP(xs) {
  if (((xs === null) || (!pairp(xs)))) {
    return null;
  } else if ((tail(xs) === null)) {
    return xacValidCapSymP(head(xs));
  } else {
    return (al_truthy(xacValidCapSymP(head(xs))) ? xacValidCapListP(tail(xs)) : null);
  }
}

/** Test whether an AST node is a valid capability annotation (single '!cap' or list of them). */
/** @param {unknown} x @returns {boolean} */
function xacCapFormP(x) {
  return al_or(xacValidCapSymP(x), () => xacValidCapListP(x));
}

/** Skip an optional leading capability annotation before a function's contract/body forms. */
/** @param {unknown} forms @returns {unknown} */
function xacSkipCapSpec(forms) {
  if ((pairp(forms) && al_truthy(xacCapFormP(head(forms))) && pairp(tail(forms)))) {
    return tail(forms);
  } else {
    return forms;
  }
}

/** Check whether a symbol names a built-in primitive or container type in contract/refinement scanning. */
/** @param {unknown} sym_2 @returns {boolean} */
function xacKnownPrimTypeP(sym_2) {
  if ((!symbolp(sym_2))) {
    return null;
  } else {
    const s = xacUnbangStr(sym_2);
    return (
      al_equal(s, "i64") ||
      (
        al_equal(s, "int") ||
        (
          al_equal(s, "integer") ||
          (
            al_equal(s, "fixnum") ||
            (
              al_equal(s, "num") ||
              (
                al_equal(s, "number") ||
                (
                  al_equal(s, "f64") ||
                  (
                    al_equal(s, "float") ||
                    (
                      al_equal(s, "bool") ||
                      (
                        al_equal(s, "boolean") ||
                        (
                          al_equal(s, "str") ||
                          (
                            al_equal(s, "string") ||
                            (
                              al_equal(s, "sym") ||
                              (
                                al_equal(s, "symbol") ||
                                (
                                  al_equal(s, "slice") ||
                                  (
                                    al_equal(s, "f64-vec") ||
                                    (
                                      al_equal(s, "i64-vec") ||
                                      (
                                        al_equal(s, "f32-vec") ||
                                        (
                                          al_equal(s, "i32-vec") ||
                                          (
                                            al_equal(s, "u8-vec") ||
                                            (
                                              al_equal(s, "vec") ||
                                              (
                                                al_equal(s, "vector") ||
                                                (
                                                  al_equal(s, "pvec") ||
                                                  (
                                                    al_equal(s, "map") ||
                                                    (
                                                      al_equal(s, "pid") ||
                                                      (
                                                        al_equal(s, "any") ||
                                                        (
                                                          al_equal(s, "val") ||
                                                          (
                                                            al_equal(s, "list") ||
                                                            (
                                                              al_equal(s, "pair") ||
                                                              (
                                                                al_equal(s, "fn") ||
                                                                (
                                                                  al_equal(s, "function") ||
                                                                  (al_equal(s, "values") || (al_equal(s, "struct") || al_equal(s, "future")))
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
}

/** Count the number of type parameters declared on a struct or ADT header form. */
/** @param {unknown} hdr @returns {bigint} */
function xacTparamCnt(hdr) {
  if (symbolp(hdr)) {
    return 0n;
  } else if ((pairp(hdr) && symbolp(head(hdr)) && pairp(tail(hdr)))) {
    const n = xacProperListLenLoop(tail(hdr), 0n);
    if ((n > 0n)) {
      return n;
    } else {
      return 0n;
    }
  } else {
    return 0n;
  }
}

/** Extract the lowercased type name from a struct/data header symbol or parameterized list. */
/** @param {unknown} hdr @returns {unknown} */
function xacTypeHdrName(hdr) {
  if (symbolp(hdr)) {
    return stringDowncase(al_str(hdr));
  } else if ((pairp(hdr) && symbolp(head(hdr)))) {
    return stringDowncase(al_str(head(hdr)));
  } else {
    return null;
  }
}

/** Find the index of the final '/' byte in a string, scanning forward. */
/** @param {string} s @param {bigint} i @param {bigint} last @returns {bigint} */
function xacLastSlashIdx(s, i, last) {
  if ((i >= al_len(s))) {
    return last;
  } else {
    return xacLastSlashIdx(s, al_wrap((i + 1n)), ((al_at(s, i) === 47n) ? i : last));
  }
}

/** Parse optional :as alias and :only symbol-list clauses from an (import ...) form. */
/** @param {unknown} opts @param {unknown} alias @param {readonly unknown[]} onlys @param {boolean} hasOnly @returns {readonly unknown[]} */
function xacParseImpAliasOnly(opts, alias, onlys, hasOnly) {
  if ((opts === null)) {
    return [alias, onlys, hasOnly];
  } else if ((!pairp(opts))) {
    return [alias, onlys, hasOnly];
  } else {
    const kw = head(opts);
    if ((symbolp(kw) && pairp(tail(opts)))) {
      const ks = stringDowncase(al_str(kw));
      if (al_equal(ks, ":as")) {
        const al = (symbolp(head(tail(opts))) ? stringDowncase(al_str(head(tail(opts)))) : alias);
        return xacParseImpAliasOnly(tail(tail(opts)), al, onlys, hasOnly);
      } else if (al_equal(ks, ":only")) {
        const ol = ((xacProperListLenLoop(head(tail(opts)), 0n) >= 0n) ? head(tail(opts)) : onlys);
        return xacParseImpAliasOnly(tail(tail(opts)), alias, ol, true);
      } else {
        return [alias, onlys, hasOnly];
      }
    } else {
      return [alias, onlys, hasOnly];
    }
  }
}

/** Bind imported module type arities into the active type map under qualified and/or unqualified names. */
/** @param {XacStrlist} keys @param {string} tm @param {unknown} pfx @param {boolean} unqual @param {XacStrintmap} tmap @returns {XacStrintmap} */
function xacBindImportedTkeys(keys, tm, pfx, unqual, tmap) {
  if ((keys === null)) {
    return tmap;
  } else {
    const k = head(keys);
    const ar = (tmap.get((tm + "/" + k)) ?? null);
    if ((ar === null)) {
      return xacBindImportedTkeys(tail(keys), tm, pfx, unqual, tmap);
    } else {
      const t1 = ((!(pfx === null)) ? mapPut(tmap, (pfx + "/" + k), ar) : tmap);
      const t2 = (al_truthy(unqual) ? mapPut(t1, k, ar) : t1);
      return xacBindImportedTkeys(tail(keys), tm, pfx, unqual, t2);
    }
  }
}

/** Collect lowercased string names from a list of symbol AST nodes. */
/** @param {readonly unknown[]} xs @param {XacStrlist} acc @returns {XacStrlist} */
function xacSymNamesLoop(xs, acc) {
  if ((xs === null)) {
    return reverse(acc);
  } else if (symbolp(head(xs))) {
    return xacSymNamesLoop(tail(xs), cons(stringDowncase(al_str(head(xs))), acc));
  } else {
    return xacSymNamesLoop(tail(xs), acc);
  }
}

/** Apply an (import ...) form's exported type declarations into the current scope's type map. */
/** @param {[unknown, unknown]} f @param {unknown} curMod @param {XacStrintmap} tmap @param {XacOpts} mexps @param {XacModtypemap} mtyps @returns {XacStrintmap} */
function xacApplyImpTypes(f, curMod, tmap, mexps, mtyps) {
  if ((!(pairp(f[1]) && symbolp(head(tail(f)))))) {
    return tmap;
  } else {
    const tm = stringDowncase(al_str(head(tail(f))));
    const parsed = xacParseImpAliasOnly(tail(tail(f)), null, null, null);
    const al = al_at(parsed, 0n);
    const onlys = al_at(parsed, 1n);
    const hason = al_at(parsed, 2n);
    const allkeys = (() => {
      const mt = (mtyps.get(tm) ?? null);
      if ((mt === null)) {
        return null;
      } else {
        return mapKeys(mt);
      }
    })();
    const keys = (al_truthy(hason) ? xacSymNamesLoop(onlys, null) : allkeys);
    const pfx = ((al === null) ? tm : al);
    const t1 = xacBindImportedTkeys(allkeys, tm, pfx, null, tmap);
    if ((al === null)) {
      return xacBindImportedTkeys(keys, tm, null, true, t1);
    } else {
      return t1;
    }
  }
}

/** Apply top-level (import ...) type bindings to build the effective type map for a scope. */
/** @param {readonly unknown[]} forms @param {unknown} curMod @param {XacStrintmap} tmap @param {XacOpts} mexps @param {XacModtypemap} mtyps @returns {XacStrintmap} */
function xacResolveImpTmapLoop(forms, curMod, tmap, mexps, mtyps) {
  if ((forms === null)) {
    return tmap;
  } else {
    const f = head(forms);
    const rem = tail(forms);
    if ((!(pairp(f) && symbolp(head(f))))) {
      return xacResolveImpTmapLoop(rem, curMod, tmap, mexps, mtyps);
    } else {
      const hn = stringDowncase(al_str(head(f)));
      if ((al_equal(hn, "module") && pairp(tail(f)) && symbolp(head(tail(f))))) {
        const mname = stringDowncase(al_str(head(tail(f))));
        const mt = (mtyps.get(mname) ?? null);
        const modT = ((mt === null) ? tmap : xacBindImportedTkeys(mapKeys(mt), mname, null, true, tmap));
        const _sub = xacResolveImpTmapLoop(tail(tail(f)), mname, modT, mexps, mtyps);
        return xacResolveImpTmapLoop(rem, curMod, tmap, mexps, mtyps);
      } else if (al_equal(hn, "import")) {
        return xacResolveImpTmapLoop(rem, curMod, xacApplyImpTypes(f, curMod, tmap, mexps, mtyps), mexps, mtyps);
      } else {
        return xacResolveImpTmapLoop(rem, curMod, tmap, mexps, mtyps);
      }
    }
  }
}

/** Check whether every element of a list is a well-formed Alien type expression under tmap. */
/** @param {unknown} xs @param {XacStrintmap} tmap @returns {boolean} */
function xacTypeExprListP(xs, tmap) {
  if ((xs === null)) {
    return true;
  } else if ((pairp(xs) && al_truthy(xacTypeExprP(head(xs), tmap)))) {
    return xacTypeExprListP(tail(xs), tmap);
  } else {
    return null;
  }
}

/** Check closed-union members, where the nullable `nil` member is legal beside ordinary type expressions. */
/** @param {unknown} xs @param {XacStrintmap} tmap @returns {boolean} */
function xacUnionMemberListP(xs, tmap) {
  if ((xs === null)) {
    return true;
  } else if ((pairp(xs) && ((head(xs) === null) || al_truthy(xacTypeExprP(head(xs), tmap))))) {
    return xacUnionMemberListP(tail(xs), tmap);
  } else {
    return null;
  }
}

/** Recognize a well-formed closed union so `(list (or i64 str))` is read as a type, never as a refinement predicate. */
/** @param {unknown} p0 @param {XacStrintmap} tmap @returns {boolean} */
function xacOrTypeExprP(p0, tmap) {
  return (
    pairp(p0)
      ? (
        symbolp(head(p0))
          ? (
            (!(head(p0) === null))
              ? (al_equal(stringDowncase(al_str(head(p0))), "or") ? xacTypeExprP(p0, tmap) : null)
              : null
          )
          : null
      )
      : null
  );
}

/** Check whether an AST node is a syntactically valid `!cap` or `!e` effect symbol inside a 3-arg `fn` type. */
/** @param {unknown} x @param {boolean} allowPure @returns {boolean} */
function xacFnEffSymP(x, allowPure) {
  if ((!symbolp(x))) {
    return null;
  } else {
    const raw = al_str(x);
    return (
      (al_len(raw) > 1n)
        ? (
          (al_at(raw, 0n) === 33n)
            ? (
              (bytesFindByte(raw, 0n, 47n) < 0n)
                ? (() => {
                  const low = stringDowncase(al_sub(raw, 1n, al_len(raw)));
                  return (
                    al_truthy((al_truthy(allowPure) ? allowPure : al_bool((!(al_equal(low, "pure"))))))
                      ? (
                        al_equal(low, "pure")
                          ? true
                          : al_or(
                            xacValidCapNameP(low),
                            () => al_bool((!(al_equal(low, "vec") ||
                              al_equal(low, "map") ||
                              al_equal(low, "i64-vec") ||
                              al_equal(low, "f64-vec") ||
                              al_equal(low, "f32-vec") ||
                              al_equal(low, "i32-vec") ||
                              al_equal(low, "u8-vec"))))
                          )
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
}

/** Check whether a non-empty proper list contains only valid `!cap`/`!e` effect symbols (excluding `!pure`). */
/** @param {unknown} xs @returns {boolean} */
function xacFnEffListP(xs) {
  if (((xs === null) || (!pairp(xs)))) {
    return null;
  } else if ((tail(xs) === null)) {
    return xacFnEffSymP(head(xs), null);
  } else {
    return (al_truthy(xacFnEffSymP(head(xs), null)) ? xacFnEffListP(tail(xs)) : null);
  }
}

/** Check whether the 3rd argument of `(fn (A ...) R eff)` is a valid effect annotation (`()`, `!pure`, `!cap`/`!e`, or list). */
/** @param {unknown} eff @returns {boolean} */
function xacFnEffSyntaxP(eff) {
  if ((eff === null)) {
    return true;
  } else if (symbolp(eff)) {
    return xacFnEffSymP(eff, true);
  } else if (pairp(eff)) {
    return xacFnEffListP(eff);
  } else {
    return null;
  }
}

/** Largest element count a length-indexed vector type may declare, matching the compiler's static bound. */
/** @returns {bigint} */
function xacVecLenMax() {
  return 1048576n;
}

/** Check whether an AST node is a usable length index of `(vec T N)` / `(f64-vec N)`: an integer in `0..1048576`. */
/** @param {unknown} x @returns {boolean} */
function xacVecLenOkP(x) {
  return (numberp(x) && (al_bool((!f64p(x))) && (al_bool((x >= 0n)) && al_bool((x <= xacVecLenMax())))));
}

/** Recognize the five unboxed typed-array heads that accept a length index, e.g. `(f64-vec 4)`. */
/** @param {string} s @returns {boolean} */
function xacTypedVecHeadP(s) {
  return (
    al_equal(s, "f64-vec") ||
    (
      al_equal(s, "i64-vec") ||
      (al_equal(s, "f32-vec") || (al_equal(s, "i32-vec") || al_equal(s, "u8-vec")))
    )
  );
}

/**
 * Check whether every argument of a user-declared parameterized type parses, allowing effect arguments
 * (`(Router !io)`, `(Router !pure)`, `(Router !e)`, `(Handler ())`, `(Handler (!io !fs))`) where bound.
 */
/** @param {unknown} xs @param {XacStrintmap} tmap @returns {boolean} */
function xacTargListP(xs, tmap) {
  if ((xs === null)) {
    return true;
  } else if ((pairp(xs) && (al_truthy(xacFnEffSyntaxP(head(xs))) || al_truthy(xacTypeExprP(head(xs), tmap))))) {
    return xacTargListP(tail(xs), tmap);
  } else {
    return null;
  }
}

/** Validate whether an AST form is a recognized primitive, compound, or declared user type expression. */
/** @param {unknown} expr @param {XacStrintmap} tmap @returns {boolean} */
function xacTypeExprP(expr, tmap) {
  if (symbolp(expr)) {
    const ls = stringDowncase(al_str(expr));
    return al_or(xacKnownPrimTypeP(expr), () => al_bool((al_map_get_or(tmap, ls, -1n) === 0n)));
  } else if ((pairp(expr) &&
    (xacProperListLenLoop(expr, 0n) >= 0n) &&
    symbolp(head(expr)) &&
    (!(head(expr) === null)) &&
    (!(al_eq(head(expr), true))))) {
    const hd = head(expr);
    const args = tail(expr);
    const hs = stringDowncase(al_str(hd));
    const s = xacUnbangStr(hd);
    const n = xacProperListLenLoop(args, 0n);
    if (al_equal(s, "vec")) {
      return (
        al_truthy(((n === 1n) ? true : ((n === 2n) ? xacVecLenOkP(head(tail(args))) : null)))
          ? xacTypeExprP(head(args), tmap)
          : null
      );
    } else if (al_truthy(xacTypedVecHeadP(s))) {
      return ((n === 1n) ? xacVecLenOkP(head(args)) : null);
    } else if ((al_equal(hs, "list") || al_equal(hs, "pvec") || al_equal(hs, "?") || al_equal(hs, "future"))) {
      return ((n === 1n) ? xacTypeExprP(head(args), tmap) : null);
    } else if ((al_equal(hs, "pair") || al_equal(s, "map"))) {
      return ((n === 2n) ? xacTypeExprListP(args, tmap) : null);
    } else if (al_equal(hs, "pid")) {
      return ((n === 1n) ? xacTypeExprP(head(args), tmap) : null);
    } else if (al_equal(hs, "or")) {
      return ((n >= 2n) ? xacUnionMemberListP(args, tmap) : null);
    } else if (al_equal(hs, "values")) {
      return xacTypeExprListP(args, tmap);
    } else if (al_equal(hs, "tuple")) {
      return ((n >= 1n) ? xacTypeExprListP(args, tmap) : null);
    } else if (al_equal(hs, "struct")) {
      return ((n === 1n) ? xacTypeExprP(head(args), tmap) : null);
    } else if ((al_equal(hs, "fn") || al_equal(hs, "function"))) {
      return (
        al_truthy(((n === 2n) ? true : ((n === 3n) ? xacFnEffSyntaxP(nth(2n, args)) : null)))
          ? (
            (xacProperListLenLoop(head(args), 0n) >= 0n)
              ? (al_truthy(xacTypeExprListP(head(args), tmap)) ? xacTypeExprP(head(tail(args)), tmap) : null)
              : null
          )
          : null
      );
    } else {
      const nt = al_map_get_or(tmap, hs, 0n);
      return ((nt > 0n) ? ((n === nt) ? xacTargListP(args, tmap) : null) : null);
    }
  } else {
    return null;
  }
}

/**
 * Explicit-stack mirror of the compiler's xa-ret-mentions-result-loop: true when an unquoted `result`
 * symbol occurs anywhere in a form, call heads included (skips quote and __xa_vec_lit subforms).
 */
/** @param {readonly unknown[]} stk @returns {boolean} */
function xacRetMentionsResultLoop(stk) {
  if ((stk === null)) {
    return null;
  } else {
    const e = head(stk);
    const rem = tail(stk);
    if (symbolp(e)) {
      if (al_equal(stringDowncase(al_str(e)), "result")) {
        return true;
      } else {
        return xacRetMentionsResultLoop(rem);
      }
    } else if (pairp(e)) {
      const hd = head(e);
      if ((symbolp(hd) &&
        (al_equal(stringDowncase(al_str(hd)), "quote") || al_equal(al_str(hd), "__xa_vec_lit")))) {
        return xacRetMentionsResultLoop(rem);
      } else {
        return xacRetMentionsResultLoop(cons(head(e), cons(tail(e), rem)));
      }
    } else {
      return xacRetMentionsResultLoop(rem);
    }
  }
}

/** Mirror of the compiler's xa-ret-pred-head-p: does a return spec's second item start with a refinement predicate? */
/** @param {unknown} p0 @returns {boolean} */
function xacRetPredHeadP(p0) {
  return (
    pairp(p0)
      ? (
        symbolp(head(p0))
          ? (() => {
            const s = stringDowncase(al_str(head(p0)));
            return (
              al_equal(s, "=") ||
              (
                al_equal(s, "<") ||
                (
                  al_equal(s, ">") ||
                  (
                    al_equal(s, "<=") ||
                    (
                      al_equal(s, ">=") ||
                      (
                        al_equal(s, "fx=") ||
                        (
                          al_equal(s, "fx<") ||
                          (
                            al_equal(s, "fx>") ||
                            (
                              al_equal(s, "fx<=") ||
                              (
                                al_equal(s, "fx>=") ||
                                (
                                  al_equal(s, "f64=") ||
                                  (
                                    al_equal(s, "f64<") ||
                                    (
                                      al_equal(s, "f64>") ||
                                      (
                                        al_equal(s, "and") ||
                                        (
                                          al_equal(s, "or") ||
                                          (
                                            al_equal(s, "not") ||
                                            (
                                              al_equal(s, "eq") ||
                                              (
                                                al_equal(s, "equal") ||
                                                (
                                                  al_equal(s, "null") ||
                                                  (
                                                    al_equal(s, "pairp") ||
                                                    (
                                                      al_equal(s, "vecp") ||
                                                      (
                                                        al_equal(s, "pvecp") ||
                                                        (
                                                          al_equal(s, "mapp") ||
                                                          (
                                                            al_equal(s, "numberp") ||
                                                            (al_equal(s, "stringp") || (al_equal(s, "symbolp") || al_equal(s, "futurep")))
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
          })()
          : null
      )
      : null
  );
}

/**
 * Mirror the compiler's return splitter (xa-split-ret-refinement-tp): is a 2-element return spec `(T0 P0)` a
 * refinement (runtime ensures P0)? Keeps the anti-skip contract count >= the contracts the compiler emits.
 */
/** @param {unknown} rawret @param {XacStrintmap} tmap @param {boolean} resIsTp @returns {boolean} */
function xacRetHasRefinementP(rawret, tmap, resIsTp) {
  if ((pairp(rawret) && (xacProperListLenLoop(rawret, 0n) === 2n))) {
    const t0 = head(rawret);
    const p0 = head(tail(rawret));
    const ment = ((!al_truthy(resIsTp)) ? xacRetMentionsResultLoop([p0]) : null);
    if ((!pairp(p0))) {
      return null;
    } else if ((!symbolp(t0))) {
      return true;
    } else {
      const ts = stringDowncase(al_str(t0));
      const ar = al_map_get_or(tmap, ts, -1n);
      if ((al_equal(ts, "values") ||
        al_equal(ts, "fn") ||
        al_equal(ts, "struct") ||
        al_equal(ts, "?") ||
        al_equal(ts, "tuple"))) {
        return null;
      } else if ((al_equal(ts, "or") || al_equal(ts, "pid"))) {
        return al_bool((!(al_truthy(xacTypeExprP(rawret, tmap)))));
      } else if ((ar > 0n)) {
        return ment;
      } else if ((al_equal(ts, "list") ||
        al_equal(ts, "vec") ||
        al_equal(ts, "pvec") ||
        al_equal(ts, "!vec") ||
        al_equal(ts, "future"))) {
        return (
          al_truthy(ment)
            ? ment
            : (al_truthy(xacRetPredHeadP(p0)) ? al_bool((!(al_truthy(xacOrTypeExprP(p0, tmap))))) : null)
        );
      } else {
        return true;
      }
    }
  } else {
    return null;
  }
}

/** Return true when a function header's type-parameter list declares a parameter named `result` (case-insensitive). */
/** @param {unknown} hdr @returns {boolean} */
function xacHdrResultTparamP(hdr) {
  return (pairp(hdr) ? xacSymListHasResultP(tail(hdr)) : null);
}

/**
 * Scan a (possibly improper) list for a symbol spelled `result` in any letter case, looking inside Wave-T9C
 * `(a Trait ...)` constraint entries so a constrained type parameter named `result` is still seen.
 */
/** @param {unknown} xs @returns {boolean} */
function xacSymListHasResultP(xs) {
  if ((!pairp(xs))) {
    return null;
  } else if ((symbolp(head(xs)) && al_equal(stringDowncase(al_str(head(xs))), "result"))) {
    return true;
  } else if ((pairp(head(xs)) &&
    symbolp(head(head(xs))) &&
    al_equal(stringDowncase(al_str(head(head(xs)))), "result"))) {
    return true;
  } else {
    return xacSymListHasResultP(tail(xs));
  }
}

/** Accept a plain `name` or polymorphic `(name tp ...)` function header (the compiler emits contracts for both). */
/** @param {unknown} hdr @returns {boolean} */
function xacDefHeaderP(hdr) {
  return (symbolp(hdr) || (pairp(hdr) && symbolp(head(hdr))));
}

/** Scan leading requires/ensures/decreases contract clauses to check if any non-empty ensures clause is present. */
/** @param {unknown} forms @param {boolean} hasEns @returns {boolean} */
function xacSplitContractsHasEnsP(forms, hasEns) {
  if ((pairp(forms) && pairp(tail(forms)) && pairp(head(forms)) && symbolp(head(head(forms))))) {
    const hd = stringDowncase(al_str(head(head(forms))));
    if (al_equal(hd, "ensures")) {
      return xacSplitContractsHasEnsP(tail(forms), (al_truthy(hasEns) ? hasEns : pairp(tail(head(forms)))));
    } else if ((al_equal(hd, "requires") || al_equal(hd, "decreases"))) {
      return xacSplitContractsHasEnsP(tail(forms), hasEns);
    } else {
      return hasEns;
    }
  } else {
    return hasEns;
  }
}

/** Determine whether a top-level function definition (plain or polymorphic header) declares a return refinement or ensures postcondition. */
/** @param {unknown} f @param {XacStrintmap} tmap @returns {boolean} */
function xacDefunHasEnsuresWith(f, tmap) {
  if ((pairp(f) &&
    (al_eq(head(f), sym("defun")) ||
      al_eq(head(f), sym("defun-local")) ||
      al_eq(head(f), sym("def")) ||
      al_eq(head(f), sym("def-"))) &&
    (xacProperListLenLoop(f, 0n) >= 4n) &&
    al_truthy(xacDefHeaderP(head(tail(f)))))) {
    const after = tail(tail(tail(f)));
    const resTp = xacHdrResultTparamP(head(tail(f)));
    if ((pairp(after) && al_truthy(xacArrowSymP(head(after))))) {
      if ((xacProperListLenLoop(after, 0n) >= 3n)) {
        const rawret = head(tail(after));
        if (al_truthy(xacRetHasRefinementP(rawret, tmap, resTp))) {
          return true;
        } else {
          return xacSplitContractsHasEnsP(xacSkipCapSpec(tail(tail(after))), null);
        }
      } else {
        return null;
      }
    } else {
      return xacSplitContractsHasEnsP(xacSkipCapSpec(after), null);
    }
  } else {
    return null;
  }
}

/**
 * Test whether a top-level form is a Wave-T9C `(impl (Trait Type) (def m ...) ...)` declaration whose method
 * clauses hold ordinary def bodies the contract and spec scanners must still see.
 */
/** @param {unknown} f @returns {boolean} */
function xacIsImplFormP(f) {
  return (
    pairp(f) &&
    (
      symbolp(head(f)) &&
      (al_equal(stringDowncase(al_str(head(f))), "impl") && (pairp(tail(f)) && pairp(head(tail(f)))))
    )
  );
}

/** Ignore symbol and grouped effect arguments when counting value type targets in an impl application. */
// local
/** @param {unknown} args @returns {boolean} */
function xacImplHasTypeTargetP(args) {
  return (
    pairp(args)
      ? (
        ((head(args) === null) ||
          al_truthy(xacFnEffSymP(head(args), true)) ||
          (pairp(head(args)) && al_truthy(xacFnEffListP(head(args)))))
          ? xacImplHasTypeTargetP(tail(args))
          : true
      )
      : null
  );
}

/** Require a value target in a proper trait application, ignoring its trailing effects. */
/** @param {unknown} f @returns {boolean} */
function xacImplConstrainedP(f) {
  return (
    al_truthy(xacIsImplFormP(f))
      ? (
        pairp(tail(f))
          ? (
            pairp(tail(tail(f)))
              ? (() => {
                const y = head(tail(tail(f)));
                return (
                  pairp(y)
                    ? (
                      symbolp(head(y))
                        ? (
                          (!(head(y) === null))
                            ? (
                              (xacProperListLenLoop(y, 0n) >= 2n)
                                ? (
                                  al_truthy(xacImplHasTypeTargetP(tail(y)))
                                    ? (() => {
                                      const h = stringDowncase(al_str(head(y)));
                                      return al_bool((!(al_equal(h, "def") ||
                                        al_equal(h, "defun") ||
                                        al_equal(h, "def-") ||
                                        al_equal(h, "defun-local") ||
                                        ((al_len(h) > 0n) && (al_at(h, 0n) === 58n)))));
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
              })()
              : null
          )
          : null
      )
      : null
  );
}

/**
 * Method clauses of an impl declaration (its def forms), skipping a Wave-T11 leading constraint list, or nil
 * for any other form.
 */
/** @param {unknown} f @returns {unknown} */
function xacImplClauses(f) {
  if ((!al_truthy(xacIsImplFormP(f)))) {
    return null;
  } else if (al_truthy(xacImplConstrainedP(f))) {
    if (pairp(tail(tail(f)))) {
      return tail(tail(tail(f)));
    } else {
      return null;
    }
  } else {
    return tail(tail(f));
  }
}

/**
 * Test whether a form introduces a trait default method: the `def` and `defun` heads a `(trait ...)` body may
 * use. The private `def-` and `defun-local` heads are not among them (`xa-tr-trait-def-head-p` in
 * `src/xa_comp_traits.aln` is the compiler's own answer), so a trait entry written with one is never scanned
 * here as a default method the compiler then rejects.
 */
/** @param {unknown} m @returns {boolean} */
function xacDefClauseP(m) {
  return (
    pairp(m)
      ? (
        symbolp(head(m))
          ? (() => {
            const h = stringDowncase(al_str(head(m)));
            return (al_equal(h, "def") || al_equal(h, "defun"));
          })()
          : null
      )
      : null
  );
}

/** Test whether a trait body entry is the Wave-T11 `:super` keyword introducing a supertrait specification. */
/** @param {unknown} x @returns {boolean} */
function xacSuperKwP(x) {
  return (symbolp(x) && (al_bool((!(x === null))) && al_equal(stringDowncase(al_str(x)), ":super")));
}

/**
 * Test whether a top-level form is a `(trait (Ord a) ...)` declaration, whose Wave-T11 body may carry default
 * `(def ...)` methods the contract and spec scanners must still see.
 */
/** @param {unknown} f @returns {boolean} */
function xacIsTraitFormP(f) {
  return (
    pairp(f) &&
    (symbolp(head(f)) && (al_equal(stringDowncase(al_str(head(f))), "trait") && pairp(tail(f))))
  );
}

/**
 * Collect the default `(def ...)` methods of a trait body, skipping bare method signatures and every
 * `:super <spec>` pair.
 */
/** @param {unknown} ms @param {unknown} acc @returns {unknown} */
function xacTraitDefsLoop(ms, acc) {
  if ((!pairp(ms))) {
    return reverse(acc);
  } else if (al_truthy(xacSuperKwP(head(ms)))) {
    return xacTraitDefsLoop((pairp(tail(ms)) ? tail(tail(ms)) : null), acc);
  } else if (al_truthy(xacDefClauseP(head(ms)))) {
    return xacTraitDefsLoop(tail(ms), cons(head(ms), acc));
  } else {
    return xacTraitDefsLoop(tail(ms), acc);
  }
}

/** Default method clauses of a trait declaration, or nil for any other form. */
/** @param {unknown} f @returns {unknown} */
function xacTraitClauses(f) {
  if (al_truthy(xacIsTraitFormP(f))) {
    return xacTraitDefsLoop(tail(tail(f)), null);
  } else {
    return null;
  }
}

/** Count functions with ensures/refinement contracts across top-level and module forms to guard against silent proof skipping. */
/** @param {readonly unknown[]} forms @param {bigint} acc @param {unknown} curMod @param {XacStrintmap} baseTmap @param {XacStrintmap} tmap @param {XacOpts} mexps @param {XacModtypemap} mtyps @param {XacStrset} ra @returns {bigint} */
function xacCountContractsLoop(forms, acc, curMod, baseTmap, tmap, mexps, mtyps, ra) {
  if ((forms === null)) {
    return acc;
  } else {
    const f = head(forms);
    const rem = tail(forms);
    if ((pairp(f) &&
      al_eq(head(f), sym("module")) &&
      pairp(tail(f)) &&
      symbolp(head(tail(f))) &&
      pairp(tail(tail(f))))) {
      const mname = stringDowncase(al_str(head(tail(f))));
      const mt = (mtyps.get(mname) ?? null);
      const modT = ((mt === null) ? baseTmap : xacBindImportedTkeys(mapKeys(mt), mname, null, true, baseTmap));
      const subCnt = xacCountContractsLoop(tail(tail(f)), 0n, mname, modT, modT, mexps, mtyps, ra);
      return xacCountContractsLoop(rem, (acc + subCnt), curMod, baseTmap, tmap, mexps, mtyps, ra);
    } else if ((pairp(f) && al_eq(head(f), sym("import")))) {
      const nt = xacApplyImpTypes(f, curMod, tmap, mexps, mtyps);
      return xacCountContractsLoop(rem, acc, curMod, baseTmap, nt, mexps, mtyps, ra);
    } else if (al_truthy(xacIsImplFormP(f))) {
      const subCnt = xacCountContractsLoop(xacImplClauses(f), 0n, curMod, baseTmap, tmap, mexps, mtyps, ra);
      return xacCountContractsLoop(rem, (acc + subCnt), curMod, baseTmap, tmap, mexps, mtyps, ra);
    } else if (al_truthy(xacIsTraitFormP(f))) {
      const subCnt = xacCountContractsLoop(xacTraitClauses(f), 0n, curMod, baseTmap, tmap, mexps, mtyps, ra);
      return xacCountContractsLoop(rem, (acc + subCnt), curMod, baseTmap, tmap, mexps, mtyps, ra);
    } else {
      return xacCountContractsLoop(rem, (
        (al_truthy(xacDefunHasEnsuresWith(f, tmap)) || al_truthy(xacDefAliasRefinedP(f, ra, null)))
          ? (acc + 1n)
          : acc
      ), curMod, baseTmap, tmap, mexps, mtyps, ra);
    }
  }
}

/** Collect all declared struct/data/type-alias arities and per-module type sets across a parsed program. */
/** @param {readonly unknown[]} forms @param {unknown} curMod @param {XacStrintmap} tmap @param {XacModtypemap} mtyps @returns {[XacStrintmap, XacModtypemap]} */
function xacCollectModTdeclsState(forms, curMod, tmap, mtyps) {
  if ((forms === null)) {
    return cons(tmap, mtyps);
  } else {
    const f = head(forms);
    const rem = tail(forms);
    if ((!(pairp(f) && symbolp(head(f))))) {
      return xacCollectModTdeclsState(rem, curMod, tmap, mtyps);
    } else {
      const hn = stringDowncase(al_str(head(f)));
      if ((al_equal(hn, "module") && pairp(tail(f)) && symbolp(head(tail(f))))) {
        const mname = stringDowncase(al_str(head(tail(f))));
        const sub = xacCollectModTdeclsState(tail(tail(f)), mname, tmap, mtyps);
        return xacCollectModTdeclsState(rem, curMod, head(sub), tail(sub));
      } else if (((al_equal(hn, "struct") ||
          al_equal(hn, "defstruct") ||
          al_equal(hn, "data") ||
          al_equal(hn, "type")) &&
        pairp(tail(f)))) {
        const nm = xacTypeHdrName(head(tail(f)));
        if ((nm === null)) {
          return xacCollectModTdeclsState(rem, curMod, tmap, mtyps);
        } else {
          const ar = xacTparamCnt(head(tail(f)));
          const t1 = ((curMod === null) ? mapPut(tmap, nm, ar) : mapPut(tmap, (curMod + "/" + nm), ar));
          const mt1 = (
            (curMod === null)
              ? mtyps
              : mapPut(mtyps, curMod, mapPut(al_map_get_or(mtyps, curMod, new Map()), nm, true))
          );
          return xacCollectModTdeclsState(rem, curMod, t1, mt1);
        }
      } else {
        return xacCollectModTdeclsState(rem, curMod, tmap, mtyps);
      }
    }
  }
}

/** Parse a source file and count its declared postcondition contracts for --verify completeness checking. */
/** @param {string} path @caps !fs-ro @returns {XacResult<unknown>} */
function xacCountContractsFile(path) {
  return xacLetOkWith(
    e(cons(null, ("parse error in " + path + ": " + e))),
    forms(xacParseLisp(readFile(path)))(),
    (() => {
      const st = xacCollectModTdeclsState(forms, null, new Map(), new Map());
      const baseT = head(st);
      const mtyps = tail(st);
      return cons(
        true,
        xacCountContractsLoop(forms, 0n, null, baseT, baseT, new Map(), mtyps, xacRefinedAliasNames(forms))
      );
    })()
  );
}

/** Check whether any parameter binding in a function signature carries a refinement predicate. */
/** @param {unknown} params @returns {boolean} */
function xacParamsHaveRefinementP(params) {
  if ((!pairp(params))) {
    return null;
  } else {
    const p = head(params);
    if ((pairp(p) && (xacProperListLenLoop(p, 0n) >= 3n))) {
      return true;
    } else {
      return xacParamsHaveRefinementP(tail(params));
    }
  }
}

/** Scan leading contract clauses to check if any requires, ensures, or decreases specification is present. */
/** @param {unknown} forms @param {boolean} hasC @returns {boolean} */
function xacSplitContractsHasAnyP(forms, hasC) {
  if ((pairp(forms) && pairp(tail(forms)) && pairp(head(forms)) && symbolp(head(head(forms))))) {
    const hd = stringDowncase(al_str(head(head(forms))));
    if ((al_equal(hd, "ensures") || al_equal(hd, "requires") || al_equal(hd, "decreases"))) {
      return xacSplitContractsHasAnyP(tail(forms), (al_truthy(hasC) ? hasC : pairp(tail(head(forms)))));
    } else {
      return hasC;
    }
  } else {
    return hasC;
  }
}

/** Determine whether a function definition (plain or polymorphic header) carries any parameter/return refinement or contract clause. */
/** @param {unknown} f @param {XacStrintmap} tmap @returns {boolean} */
function xacDefunHasAnyContractWith(f, tmap) {
  if ((pairp(f) &&
    (al_eq(head(f), sym("defun")) ||
      al_eq(head(f), sym("defun-local")) ||
      al_eq(head(f), sym("def")) ||
      al_eq(head(f), sym("def-"))) &&
    (xacProperListLenLoop(f, 0n) >= 4n) &&
    al_truthy(xacDefHeaderP(head(tail(f)))))) {
    const params = nth(2n, f);
    const after = tail(tail(tail(f)));
    const resTp = xacHdrResultTparamP(head(tail(f)));
    if (al_truthy(xacParamsHaveRefinementP(params))) {
      return true;
    } else if ((pairp(after) && al_truthy(xacArrowSymP(head(after))))) {
      if ((xacProperListLenLoop(after, 0n) >= 3n)) {
        const rawret = head(tail(after));
        if (al_truthy(xacRetHasRefinementP(rawret, tmap, resTp))) {
          return true;
        } else {
          return xacSplitContractsHasAnyP(xacSkipCapSpec(tail(tail(after))), null);
        }
      } else {
        return null;
      }
    } else {
      return xacSplitContractsHasAnyP(xacSkipCapSpec(after), null);
    }
  } else {
    return null;
  }
}

/** Test whether an AST form is a proof law declaration (law, bidi-law, or verify-theorem). */
/** @param {unknown} f @returns {boolean} */
function xacIsLawFormP(f) {
  return (
    pairp(f) &&
    (
      symbolp(head(f)) &&
      (
        al_eq(head(f), sym("law")) ||
        (al_eq(head(f), sym("bidi-law")) || al_eq(head(f), sym("verify-theorem")))
      )
    )
  );
}

/** Validate that a law declaration's bound variable list consists of distinct non-boolean symbols. */
/** @param {unknown} vars @param {XacSymset} seen @returns {boolean} */
function xacLawBindersValidP(vars, seen) {
  if ((vars === null)) {
    return true;
  } else {
    return (
      pairp(vars)
        ? (() => {
          const v = head(vars);
          return (
            symbolp(v)
              ? (
                (!(v === null))
                  ? (
                    (!(al_eq(v, true)))
                      ? ((!seen.has(v)) ? xacLawBindersValidP(tail(vars), mapPut(seen, v, true)) : null)
                      : null
                  )
                  : null
              )
              : null
          );
        })()
        : null
    );
  }
}

/** Validate the 5-element shape, name, and distinct binder list of a law/bidi-law/verify-theorem form. */
/** @param {unknown} f @returns {boolean} */
function xacLawFormValidP(f) {
  return (
    (xacProperListLenLoop(f, 0n) === 5n)
      ? (
        symbolp(head(tail(f)))
          ? (
            (!(head(tail(f)) === null))
              ? ((!(al_eq(head(tail(f)), true))) ? xacLawBindersValidP(nth(2n, f), new Map()) : null)
              : null
          )
          : null
      )
      : null
  );
}

/**
 * Only verification treats top-level laws as proof declarations. Keep the
 * original source for the extractor, optimizer and source fingerprint.
 */
/** @param {readonly unknown[]} forms @param {readonly unknown[]} acc @param {bigint} laws @param {XacSymset} seen @returns {XacResult<unknown>} */
function xacVerifyProjectForms(forms, acc, laws, seen) {
  if ((forms === null)) {
    return cons(true, cons(reverse(acc), laws));
  } else {
    const f = head(forms);
    const rem = tail(forms);
    if (al_truthy(xacIsLawFormP(f))) {
      if ((!al_truthy(xacLawFormValidP(f)))) {
        return cons(
          null,
          ("Malformed " + al_str(head(f)) + ": expected (name (vars...) lhs rhs) with valid, distinct variables")
        );
      } else if (seen.has(head(tail(f)))) {
        return cons(null, ("Duplicate law name '" + al_str(head(tail(f))) + "'"));
      } else {
        return xacVerifyProjectForms(rem, acc, al_wrap((laws + 1n)), mapPut(seen, head(tail(f)), true));
      }
    } else if ((pairp(f) &&
      al_eq(head(f), sym("module")) &&
      (xacProperListLenLoop(f, 0n) >= 2n) &&
      symbolp(head(tail(f))))) {
      return xacLetOk(
        (projected(xacVerifyProjectForms(tail(tail(f)), null, 0n, new Map())))(),
        xacVerifyProjectForms(rem, cons(cons(head(f), cons(head(tail(f)), head(projected))), acc), al_wrap((laws + tail(projected))), seen)
      );
    } else {
      return xacVerifyProjectForms(rem, cons(f, acc), laws, seen);
    }
  }
}

/** Lowercased base name of a symbol after its last '/' module qualifier. */
/** @param {unknown} s @returns {string} */
function xacSymBaseName(s) {
  const low = stringDowncase(al_str(s));
  const i = xacLastSlashIdx(low, 0n, -1n);
  if ((i < 0n)) {
    return low;
  } else {
    return al_sub(low, al_wrap((i + 1n)), al_len(low));
  }
}

/** Push every element of a vector literal onto an explicit scan stack. */
/** @param {unknown} v @param {bigint} i @param {readonly unknown[]} stk @returns {readonly unknown[]} */
function xacPushVecElems(v, i, stk) {
  if ((i < 0n)) {
    return stk;
  } else {
    return xacPushVecElems(v, al_wrap((i - 1n)), cons(al_at(v, i), stk));
  }
}

/** Add the base name of every symbol occurring in a form (quoted data included, conservatively) to a set. */
/** @param {readonly unknown[]} stk @param {XacStrset} acc @returns {XacStrset} */
function xacPruneScanSyms(stk, acc) {
  if ((stk === null)) {
    return acc;
  } else {
    const e = head(stk);
    const rem = tail(stk);
    if (symbolp(e)) {
      return xacPruneScanSyms(rem, mapPut(acc, xacSymBaseName(e), true));
    } else if (pairp(e)) {
      return xacPruneScanSyms(cons(head(e), cons(tail(e), rem)), acc);
    } else if (vecp(e)) {
      return xacPruneScanSyms(xacPushVecElems(e, al_wrap((al_len(e) - 1n)), rem), acc);
    } else {
      return xacPruneScanSyms(rem, acc);
    }
  }
}

/** Base name of a def/def-/defun/defun-local form's (plain or polymorphic) header, or nil for other forms. */
/** @param {unknown} f @returns {unknown} */
function xacPruneDefName(f) {
  if ((pairp(f) &&
    (al_eq(head(f), sym("def")) ||
      al_eq(head(f), sym("def-")) ||
      al_eq(head(f), sym("defun")) ||
      al_eq(head(f), sym("defun-local"))) &&
    (xacProperListLenLoop(f, 0n) >= 4n))) {
    const hdr = head(tail(f));
    if (symbolp(hdr)) {
      return xacSymBaseName(hdr);
    } else if ((pairp(hdr) && symbolp(head(hdr)))) {
      return xacSymBaseName(head(hdr));
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Conservative test: could a def carry any contract (parameter refinement, return refinement, or a
 * requires/ensures/decreases clause)? Such defs are never pruned. The return check deliberately consults no user
 * type map: the compiler's splitter treats a `(type ...)` alias head, or a type its scope cannot see, as a
 * refinement head, so only builtin heads like `(? (list i64))` or `(tuple ...)` are ever judged contract-free.
 */
/** @param {unknown} f @returns {boolean} */
function xacPruneMaybeContractP(f) {
  const after = tail(tail(tail(f)));
  const resTp = xacHdrResultTparamP(head(tail(f)));
  return al_or(
    xacParamsHaveRefinementP(nth(2n, f)),
    () => al_or(
      (
        pairp(after)
          ? (
            al_truthy(xacArrowSymP(head(after)))
              ? (pairp(tail(after)) ? xacRetHasRefinementP(head(tail(after)), new Map(), resTp) : null)
              : null
          )
          : null
      ),
      () => xacSplitContractsHasAnyP(xacSkipCapSpec((
        (pairp(after) && al_truthy(xacArrowSymP(head(after))) && pairp(tail(after)))
          ? tail(tail(after))
          : after
      )), null)
    )
  );
}

/** Is a module-body form a prunable candidate (a contract-free def)? */
/** @param {unknown} f @returns {boolean} */
function xacPruneCandidateP(f) {
  return (al_bool((!(xacPruneDefName(f) === null))) && al_bool((!al_truthy(xacPruneMaybeContractP(f)))));
}

/** Gather every def form of a program: top level, module bodies, and impl and trait method clauses. */
/** @param {unknown} forms @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xacPruneAllDefs(forms, acc) {
  if ((!pairp(forms))) {
    return acc;
  } else {
    const f = head(forms);
    const rem = tail(forms);
    if ((!(xacPruneDefName(f) === null))) {
      return xacPruneAllDefs(rem, cons(f, acc));
    } else if ((pairp(f) && al_eq(head(f), sym("module")) && pairp(tail(f)))) {
      return xacPruneAllDefs(rem, xacPruneAllDefs(tail(tail(f)), acc));
    } else if (al_truthy(xacIsImplFormP(f))) {
      return xacPruneAllDefs(rem, xacPruneAllDefs(xacImplClauses(f), acc));
    } else if (al_truthy(xacIsTraitFormP(f))) {
      return xacPruneAllDefs(rem, xacPruneAllDefs(xacTraitClauses(f), acc));
    } else {
      return xacPruneAllDefs(rem, acc);
    }
  }
}

/** Is `f` a type declaration (struct, defstruct, data, type, enum or newtype) with a header? */
/** @param {unknown} f @returns {boolean} */
function xacPruneTdeclP(f) {
  return (
    pairp(f)
      ? (
        symbolp(head(f))
          ? (
            pairp(tail(f))
              ? (() => {
                const h = stringDowncase(al_str(head(f)));
                return (
                  al_equal(h, "struct") ||
                  (
                    al_equal(h, "defstruct") ||
                    (
                      al_equal(h, "data") ||
                      (al_equal(h, "type") || (al_equal(h, "enum") || al_equal(h, "newtype")))
                    )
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

/**
 * Add a declared name to `acc` both as written and with trailing '?'/'!' stripped, the two spellings
 * xac-prune-any-tname-p compares mentioned symbols against.
 */
/** @param {XacStrset} acc @param {string} nm @returns {XacStrset} */
function xacPrunePutName(acc, nm) {
  return mapPut(mapPut(acc, nm, true), xacPruneStripSuffix(nm, al_len(nm)), true);
}

/** Add the variant names of an ADT or enum body (bare symbols and clause heads) to `acc`. */
/** @param {unknown} vs @param {XacStrset} acc @returns {XacStrset} */
function xacPruneVariantNames(vs, acc) {
  if ((!pairp(vs))) {
    return acc;
  } else if (symbolp(head(vs))) {
    return xacPruneVariantNames(tail(vs), xacPrunePutName(acc, xacSymBaseName(head(vs))));
  } else if ((pairp(head(vs)) && symbolp(head(head(vs))))) {
    return xacPruneVariantNames(tail(vs), xacPrunePutName(acc, xacSymBaseName(head(head(vs)))));
  } else {
    return xacPruneVariantNames(tail(vs), acc);
  }
}

/**
 * Record one type declaration: an unparameterized `(type NAME body)` alias seen once goes to the alias map;
 * every other declared name (structs, ADTs, enums, newtypes, their variants, parameterized or repeated
 * aliases) goes to `others`. Returns (aliases . others).
 */
/** @param {unknown} f @param {ReadonlyMap<string, unknown>} al @param {XacStrset} others @returns {[ReadonlyMap<string, unknown>, XacStrset]} */
function xacPruneTdeclAdd(f, al, others) {
  const h = stringDowncase(al_str(head(f)));
  const raw = xacTypeHdrName(head(tail(f)));
  const nm = ((raw === null) ? null : xacSymBaseName(raw));
  const o1 = (
    (al_equal(h, "data") || al_equal(h, "enum"))
      ? xacPruneVariantNames(tail(tail(f)), others)
      : others
  );
  if ((nm === null)) {
    return cons(al, o1);
  } else if ((al_equal(h, "type") &&
    symbolp(head(tail(f))) &&
    (xacProperListLenLoop(f, 0n) === 3n) &&
    (!al.has(nm)))) {
    return cons(mapPut(al, nm, nth(2n, f)), o1);
  } else {
    return cons(al, xacPrunePutName(o1, nm));
  }
}

/** Collect the type declarations of a program at any nesting as (aliases . others) (xac-prune-tdecl-add). */
/** @param {unknown} forms @param {[ReadonlyMap<string, unknown>, XacStrset]} acc @returns {[ReadonlyMap<string, unknown>, XacStrset]} */
function xacPruneTdecls(forms, acc) {
  if ((!pairp(forms))) {
    return acc;
  } else {
    const f = head(forms);
    const rem = tail(forms);
    if ((pairp(f) && al_eq(head(f), sym("module")) && pairp(tail(f)))) {
      return xacPruneTdecls(rem, xacPruneTdecls(tail(tail(f)), acc));
    } else if (al_truthy(xacPruneTdeclP(f))) {
      return xacPruneTdecls(rem, xacPruneTdeclAdd(f, acc[0], acc[1]));
    } else {
      return xacPruneTdecls(rem, acc);
    }
  }
}

/**
 * Arity a compound plain type head takes: 1 for list/pvec/?/future/vec (a second `vec` argument is a
 * length index), 2 for pair/map, -1 (one or more) for tuple, -2 (two or more) for or, and 0 for every other
 * head (scalars, typed vectors, fn, values, user types), which is never plain.
 */
/** @param {unknown} h @returns {bigint} */
function xacPruneHeadArity(h) {
  if ((!symbolp(h))) {
    return 0n;
  } else {
    const s = xacUnbangStr(h);
    if ((al_equal(s, "list") ||
      al_equal(s, "pvec") ||
      al_equal(s, "?") ||
      al_equal(s, "future") ||
      al_equal(s, "vec") ||
      al_equal(s, "vector"))) {
      return 1n;
    } else if ((al_equal(s, "pair") || al_equal(s, "map"))) {
      return 2n;
    } else if (al_equal(s, "tuple")) {
      return -1n;
    } else if (al_equal(s, "or")) {
      return -2n;
    } else {
      return 0n;
    }
  }
}

/**
 * Is a type expression built purely from builtin type names, well-formed unions, lists, pairs, maps, tuples
 * and options of them, and the plain aliases `pa` (no refinement, struct, ADT, singleton symbol, literal,
 * function type or length index)?
 */
/** @param {unknown} ty @param {XacStrset} pa @returns {boolean} */
function xacPrunePlainTypeP(ty, pa) {
  if (symbolp(ty)) {
    return al_or(xacKnownPrimTypeP(ty), () => al_bool(pa.has(xacSymBaseName(ty))));
  } else if (pairp(ty)) {
    const ar = xacPruneHeadArity(head(ty));
    const n = xacProperListLenLoop(tail(ty), 0n);
    return (
      (!(ar === 0n))
        ? (
          al_truthy(((ar > 0n) ? al_bool((n === ar)) : al_bool((n >= al_wrap((0n - ar))))))
            ? xacPrunePlainTypesP(tail(ty), pa)
            : null
        )
        : null
    );
  } else {
    return null;
  }
}

/** Is every element of a proper list a plain type (xac-prune-plain-type-p)? */
/** @param {unknown} ts @param {XacStrset} pa @returns {boolean} */
function xacPrunePlainTypesP(ts, pa) {
  if ((ts === null)) {
    return true;
  } else if (pairp(ts)) {
    return (al_truthy(xacPrunePlainTypeP(head(ts), pa)) ? xacPrunePlainTypesP(tail(ts), pa) : null);
  } else {
    return null;
  }
}

/**
 * One pass of the plain-alias fixpoint: add each alias outside `others` whose body is plain under `pa`.
 * Returns (changed . pa).
 */
/** @param {readonly string[]} names @param {ReadonlyMap<string, unknown>} al @param {XacStrset} others @param {XacStrset} pa @param {boolean} changed @returns {[boolean, XacStrset]} */
function xacPrunePaPass(names, al, others, pa, changed) {
  if ((names === null)) {
    return cons(changed, pa);
  } else if (((!pa.has(head(names))) &&
    (!others.has(head(names))) &&
    al_truthy(xacPrunePlainTypeP((al.get(head(names)) ?? null), pa)))) {
    return xacPrunePaPass(tail(names), al, others, mapPut(pa, head(names), true), true);
  } else {
    return xacPrunePaPass(tail(names), al, others, pa, changed);
  }
}

/** Iterate xac-prune-pa-pass to its fixpoint: the aliases that only rename plain types. */
/** @param {ReadonlyMap<string, unknown>} al @param {XacStrset} others @param {XacStrset} pa @returns {XacStrset} */
function xacPrunePaFix(al, others, pa) {
  const r = xacPrunePaPass(mapKeys(al), al, others, pa, null);
  if (al_truthy(head(r))) {
    return xacPrunePaFix(al, others, tail(r));
  } else {
    return tail(r);
  }
}

/** Declared type names that may carry an obligation: every name in `others` plus each alias not in `pa`. */
/** @param {readonly string[]} names @param {XacStrset} pa @param {XacStrset} acc @returns {XacStrset} */
function xacPruneOblTnames(names, pa, acc) {
  if ((names === null)) {
    return acc;
  } else if (pa.has(head(names))) {
    return xacPruneOblTnames(tail(names), pa, acc);
  } else {
    return xacPruneOblTnames(tail(names), pa, xacPrunePutName(acc, head(names)));
  }
}

/** Is every parameter of a def either bare or a two-element `(name type)` with a plain type? */
/** @param {unknown} ps @param {XacStrset} pa @returns {boolean} */
function xacPruneParamsPlainP(ps, pa) {
  if ((ps === null)) {
    return true;
  } else if ((!pairp(ps))) {
    return null;
  } else if (symbolp(head(ps))) {
    return xacPruneParamsPlainP(tail(ps), pa);
  } else if ((pairp(head(ps)) && pairp(tail(head(ps))) && (tail(tail(head(ps))) === null))) {
    return (
      al_truthy(xacPrunePlainTypeP(head(tail(head(ps))), pa))
        ? xacPruneParamsPlainP(tail(ps), pa)
        : null
    );
  } else {
    return null;
  }
}

/** Are the parameter annotations and the declared return type (if any) of def `f` all plain? */
/** @param {unknown} f @param {XacStrset} pa @returns {boolean} */
function xacPruneSigPlainP(f, pa) {
  const after = tail(tail(tail(f)));
  return (
    al_truthy(xacPruneParamsPlainP(nth(2n, f), pa))
      ? (
        (!(pairp(after) && al_truthy(xacArrowSymP(head(after))) && pairp(tail(after))))
          ? true
          : xacPrunePlainTypeP(head(tail(after)), pa)
      )
      : null
  );
}

/** Drop trailing '?' and '!' bytes from the first `n` bytes of `s`. */
/** @param {string} s @param {bigint} n @returns {string} */
function xacPruneStripSuffix(s, n) {
  if (((n > 0n) && ((al_at(s, al_wrap((n - 1n))) === 63n) || (al_at(s, al_wrap((n - 1n))) === 33n)))) {
    return xacPruneStripSuffix(s, al_wrap((n - 1n)));
  } else {
    return al_sub(s, 0n, n);
  }
}

/** Is some run of '-'-separated components of `s` starting at byte `i` (ending at or after `j`) in `tn`? */
/** @param {string} s @param {bigint} i @param {bigint} j @param {bigint} n @param {XacStrset} tn @returns {boolean} */
function xacPruneTnameEnds(s, i, j, n, tn) {
  const d = stringFind(s, "-", j);
  if ((d < 0n)) {
    return al_bool(tn.has(al_sub(s, i, n)));
  } else {
    return (tn.has(al_sub(s, i, d)) ? true : xacPruneTnameEnds(s, i, al_wrap((d + 1n)), n, tn));
  }
}

/** Try every component start of `s` at or after byte `i` for xac-prune-tname-ends. */
/** @param {string} s @param {bigint} i @param {bigint} n @param {XacStrset} tn @returns {boolean} */
function xacPruneTnameStarts(s, i, n, tn) {
  if ((i > n)) {
    return null;
  } else if (al_truthy(xacPruneTnameEnds(s, i, i, n, tn))) {
    return true;
  } else {
    const d = stringFind(s, "-", i);
    if ((d < 0n)) {
      return null;
    } else {
      return xacPruneTnameStarts(s, al_wrap((d + 1n)), n, tn);
    }
  }
}

/**
 * Does any mentioned symbol name a declared type or contain one as a run of '-'-separated components (after
 * trailing '?'/'!'), the way struct/ADT constructors, accessors and predicates (make-s, s-a, s?) do?
 */
/** @param {readonly string[]} syms @param {XacStrset} tn @returns {boolean} */
function xacPruneAnyTnameP(syms, tn) {
  if ((syms === null)) {
    return null;
  } else if (al_truthy(xacPruneTnameStarts(head(syms), 0n, al_len(head(syms)), tn))) {
    return true;
  } else if (al_truthy((() => {
    const core = xacPruneStripSuffix(head(syms), al_len(head(syms)));
    return xacPruneTnameStarts(core, 0n, al_len(core), tn);
  })())) {
    return true;
  } else {
    return xacPruneAnyTnameP(tail(syms), tn);
  }
}

/** Is any string of `xs` in the set `s`? */
/** @param {readonly string[]} xs @param {XacStrset} s @returns {boolean} */
function xacPruneAnyInP(xs, s) {
  if ((xs === null)) {
    return null;
  } else if (s.has(head(xs))) {
    return true;
  } else {
    return xacPruneAnyInP(tail(xs), s);
  }
}

/** Is a `let`-family binding list free of non-plain `((name type) value)` annotations? */
/** @param {unknown} bs @param {XacStrset} pa @returns {boolean} */
function xacPruneBindsPlainP(bs, pa) {
  if ((!pairp(bs))) {
    return true;
  } else if ((pairp(head(bs)) && pairp(head(head(bs))))) {
    return (
      al_truthy(xacPruneParamsPlainP([head(head(bs))], pa))
        ? xacPruneBindsPlainP(tail(bs), pa)
        : null
    );
  } else {
    return xacPruneBindsPlainP(tail(bs), pa);
  }
}

/** Does a lambda/fn form carry a non-plain parameter or `-> type` annotation? */
/** @param {unknown} e @param {XacStrset} pa @returns {boolean} */
function xacPruneLambdaOblP(e, pa) {
  return (
    (!pairp(tail(e)))
      ? true
      : (
        (!(al_truthy(xacPruneParamsPlainP(head(tail(e)), pa))))
          ? true
          : (
            pairp(tail(tail(e)))
              ? (
                al_truthy(xacArrowSymP(head(tail(tail(e)))))
                  ? (
                    al_bool((!pairp(tail(tail(tail(e)))))) ||
                    al_bool((!(al_truthy(xacPrunePlainTypeP(head(tail(tail(tail(e)))), pa)))))
                  )
                  : null
              )
              : null
          )
      )
  );
}

/**
 * Does a def/def-/defun/defun-local form carry an own obligation: a possible contract, a generic header (type
 * or length parameters), or a non-plain signature?
 */
/** @param {unknown} e @param {XacStrset} pa @returns {boolean} */
function xacPruneDefOblP(e, pa) {
  return al_or(
    xacPruneMaybeContractP(e),
    () => (pairp(head(tail(e))) || al_bool((!(al_truthy(xacPruneSigPlainP(e, pa))))))
  );
}

/**
 * Does one subform of a def carry a Wave-T12 annotation: a non-plain lambda/let/bind/nested-def annotation,
 * a typed-vector head `(i64-vec ...)`, a `(vec T N)` whose element is a type name, or an `or` with a quoted
 * singleton symbol? Over-approximates on ordinary code (only keeps more defs).
 */
/** @param {unknown} e @param {XacStrset} pa @param {XacStrset} tn @returns {boolean} */
function xacPruneNodeOblP(e, pa, tn) {
  const h = (symbolp(head(e)) ? xacUnbangStr(head(e)) : "");
  if ((!(xacPruneDefName(e) === null))) {
    return xacPruneDefOblP(e, pa);
  } else if ((al_equal(h, "lambda") || al_equal(h, "fn"))) {
    return xacPruneLambdaOblP(e, pa);
  } else if ((al_equal(h, "let") || al_equal(h, "let*") || al_equal(h, "letrec") || al_equal(h, "letrec*"))) {
    return (pairp(tail(e)) && al_bool((!(al_truthy(xacPruneBindsPlainP(head(tail(e)), pa))))));
  } else if (al_equal(h, "bind")) {
    return (pairp(tail(e)) && al_bool((!(al_truthy(xacPruneParamsPlainP(head(tail(e)), pa))))));
  } else if ((al_equal(h, "i64-vec") ||
    al_equal(h, "f64-vec") ||
    al_equal(h, "f32-vec") ||
    al_equal(h, "i32-vec") ||
    al_equal(h, "u8-vec"))) {
    return true;
  } else if ((al_equal(h, "vec") || al_equal(h, "vector"))) {
    return (
      pairp(tail(e))
        ? (
          pairp(tail(tail(e)))
            ? (
              symbolp(head(tail(e)))
                ? al_or(
                  xacKnownPrimTypeP(head(tail(e))),
                  () => (
                    al_bool(pa.has(xacSymBaseName(head(tail(e))))) ||
                    al_bool(tn.has(xacSymBaseName(head(tail(e)))))
                  )
                )
                : null
            )
            : null
        )
        : null
    );
  } else if (al_equal(h, "or")) {
    return xacPruneHasQuotedSymP(tail(e));
  } else {
    return null;
  }
}

/** Does a list contain a quoted symbol element `'s`? */
/** @param {unknown} xs @returns {boolean} */
function xacPruneHasQuotedSymP(xs) {
  if ((!pairp(xs))) {
    return null;
  } else if ((pairp(head(xs)) &&
    al_eq(head(head(xs)), sym("quote")) &&
    pairp(tail(head(xs))) &&
    symbolp(head(tail(head(xs)))))) {
    return true;
  } else {
    return xacPruneHasQuotedSymP(tail(xs));
  }
}

/**
 * Walk every subform (lists, improper tails and vector literals) on an explicit stack, reporting whether any
 * carries a Wave-T12 annotation (xac-prune-node-obl-p).
 */
/** @param {readonly unknown[]} stk @param {XacStrset} pa @param {XacStrset} tn @returns {boolean} */
function xacPruneWalkOblP(stk, pa, tn) {
  if ((stk === null)) {
    return null;
  } else {
    const e = head(stk);
    const rem = tail(stk);
    if (pairp(e)) {
      if (al_truthy(xacPruneNodeOblP(e, pa, tn))) {
        return true;
      } else {
        return xacPruneWalkOblP(cons(head(e), cons(tail(e), rem)), pa, tn);
      }
    } else if (vecp(e)) {
      return xacPruneWalkOblP(xacPushVecElems(e, al_wrap((al_len(e) - 1n)), rem), pa, tn);
    } else {
      return xacPruneWalkOblP(rem, pa, tn);
    }
  }
}

/**
 * Per-def facts for the obligation fixpoint: (vec base-name mentioned-symbols self-obligated), where a def is
 * self-obligated when it or any subform carries an own obligation or annotation (xac-prune-walk-obl-p) or it
 * mentions an obligation-bearing declared type name `tn`.
 */
/** @param {readonly unknown[]} defs @param {XacStrset} pa @param {XacStrset} tn @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xacPruneDefInfos(defs, pa, tn, acc) {
  if ((defs === null)) {
    return acc;
  } else {
    const f = head(defs);
    const syms = mapKeys(xacPruneScanSyms([f], new Map()));
    const self = al_or(xacPruneWalkOblP([f], pa, tn), () => xacPruneAnyTnameP(syms, tn));
    return xacPruneDefInfos(tail(defs), pa, tn, cons([xacPruneDefName(f), syms, self], acc));
  }
}

/** One propagation pass: add each def that is self-obligated or mentions an obligated name. Returns (changed . set). */
/** @param {readonly unknown[]} infos @param {XacStrset} obl @param {boolean} changed @returns {[boolean, XacStrset]} */
function xacPruneOblPass(infos, obl, changed) {
  if ((infos === null)) {
    return cons(changed, obl);
  } else {
    const inf = head(infos);
    const nm = al_at(inf, 0n);
    if (((!obl.has(nm)) &&
      (al_truthy(al_at(inf, 2n)) || al_truthy(xacPruneAnyInP(al_at(inf, 1n), obl))))) {
      return xacPruneOblPass(tail(infos), mapPut(obl, nm, true), true);
    } else {
      return xacPruneOblPass(tail(infos), obl, changed);
    }
  }
}

/** Iterate xac-prune-obl-pass to its fixpoint. */
/** @param {readonly unknown[]} infos @param {XacStrset} obl @returns {XacStrset} */
function xacPruneOblFix(infos, obl) {
  const r = xacPruneOblPass(infos, obl, null);
  if (al_truthy(head(r))) {
    return xacPruneOblFix(infos, tail(r));
  } else {
    return tail(r);
  }
}

/** Base names of every def that carries, or reaches by mention, a contract or a derived Wave-T12 obligation. */
/** @param {readonly unknown[]} forms @returns {XacStrset} */
function xacPruneObligatedNames(forms) {
  const td = xacPruneTdecls(forms, cons(new Map(), new Map()));
  const pa = xacPrunePaFix(head(td), tail(td), new Map());
  const tn = xacPruneOblTnames(mapKeys(head(td)), pa, tail(td));
  return xacPruneOblFix(xacPruneDefInfos(xacPruneAllDefs(forms, null), pa, tn, null), new Map());
}

/**
 * Is an alias body a refinement `(base binder pred)` over a scalar base or a refined alias in `ra` (with a
 * comparison/logical predicate head), or a plain rename of a refined alias?
 */
/** @param {unknown} b @param {XacStrset} ra @returns {boolean} */
function xacRefinedAliasBodyP(b, ra) {
  if (symbolp(b)) {
    return al_bool(ra.has(xacSymBaseName(b)));
  } else if ((pairp(b) && (xacProperListLenLoop(b, 0n) === 3n) && symbolp(head(b)) && symbolp(head(tail(b))))) {
    const h = xacUnbangStr(head(b));
    return (
      (al_equal(h, "i64") ||
        al_equal(h, "int") ||
        al_equal(h, "integer") ||
        al_equal(h, "fixnum") ||
        al_equal(h, "num") ||
        al_equal(h, "number") ||
        al_equal(h, "f64") ||
        al_equal(h, "float") ||
        ra.has(xacSymBaseName(head(b))))
        ? xacRetPredHeadP(nth(2n, b))
        : null
    );
  } else {
    return null;
  }
}

/** One pass of the refined-alias fixpoint over the unique aliases outside `others`. Returns (changed . ra). */
/** @param {readonly string[]} names @param {ReadonlyMap<string, unknown>} al @param {XacStrset} others @param {XacStrset} ra @param {boolean} changed @returns {[boolean, XacStrset]} */
function xacRaPass(names, al, others, ra, changed) {
  if ((names === null)) {
    return cons(changed, ra);
  } else if (((!ra.has(head(names))) &&
    (!others.has(head(names))) &&
    al_truthy(xacRefinedAliasBodyP((al.get(head(names)) ?? null), ra)))) {
    return xacRaPass(tail(names), al, others, mapPut(ra, head(names), true), true);
  } else {
    return xacRaPass(tail(names), al, others, ra, changed);
  }
}

/** Iterate xac-ra-pass to its fixpoint. */
/** @param {ReadonlyMap<string, unknown>} al @param {XacStrset} others @param {XacStrset} ra @returns {XacStrset} */
function xacRaFix(al, others, ra) {
  const r = xacRaPass(mapKeys(al), al, others, ra, null);
  if (al_truthy(head(r))) {
    return xacRaFix(al, others, tail(r));
  } else {
    return tail(r);
  }
}

/**
 * Base names of the uniquely declared refined type aliases of a program (`(type Port (i64 p (>= p 1)))`,
 * chains of them, and renames of them), whose uses synthesize contracts the verifiers report as specs.
 */
/** @param {unknown} forms @returns {XacStrset} */
function xacRefinedAliasNames(forms) {
  const td = xacPruneTdecls(forms, cons(new Map(), new Map()));
  return xacRaFix(head(td), tail(td), new Map());
}

/** Does some `(name type)` parameter of a def use a refined alias in `ra` as its type? */
/** @param {unknown} ps @param {XacStrset} ra @returns {boolean} */
function xacParamsAliasP(ps, ra) {
  if ((!pairp(ps))) {
    return null;
  } else if ((pairp(head(ps)) &&
    pairp(tail(head(ps))) &&
    symbolp(head(tail(head(ps)))) &&
    ra.has(xacSymBaseName(head(tail(head(ps))))))) {
    return true;
  } else {
    return xacParamsAliasP(tail(ps), ra);
  }
}

/**
 * Does def `f` declare a refined alias (`ra`) as its return type or, when `params` is set, as a parameter
 * type? The counters add such defs so a verifier that silently drops their synthesized contract is caught.
 */
/** @param {unknown} f @param {XacStrset} ra @param {boolean} params @returns {boolean} */
function xacDefAliasRefinedP(f, ra, params) {
  return (
    (!(xacPruneDefName(f) === null))
      ? (() => {
        const after = tail(tail(tail(f)));
        return al_or(
          (
            pairp(after)
              ? (
                al_truthy(xacArrowSymP(head(after)))
                  ? (
                    pairp(tail(after)) &&
                    (symbolp(head(tail(after))) && al_bool(ra.has(xacSymBaseName(head(tail(after))))))
                  )
                  : null
              )
              : null
          ),
          () => (al_truthy(params) ? xacParamsAliasP(nth(2n, f), ra) : null)
        );
      })()
      : null
  );
}

/** Is a top-level form a `(module NAME ...)` bundled from an imported library (a member of `libs`)? */
/** @param {unknown} f @param {XacStrset} libs @returns {boolean} */
function xacPruneLibModP(f, libs) {
  return (
    pairp(f) &&
    (
      al_eq(head(f), sym("module")) &&
      (pairp(tail(f)) && (symbolp(head(tail(f))) && al_bool(libs.has(al_str(head(tail(f)))))))
    )
  );
}

/**
 * Is `f` prunable in its module: a contract-free def that, outside library modules, also carries no derived
 * obligation (its base name is not in the obligated-name set `obl`)?
 * Under both rules a def using a refined alias in its signature stays, like an inline refinement, so the
 * anti-skip counters (which count such defs) never exceed what the verifiers see.
 */
/** @param {unknown} f @param {boolean} lib @param {XacStrset} obl @param {XacStrset} ra @returns {boolean} */
function xacPruneCandInP(f, lib, obl, ra) {
  return (
    al_truthy(xacPruneCandidateP(f))
      ? (
        (!(al_truthy(xacDefAliasRefinedP(f, ra, true))))
          ? (al_truthy(lib) ? lib : al_bool((!obl.has(xacPruneDefName(f)))))
          : null
      )
      : null
  );
}

/**
 * Split top-level forms into (candidates . roots): candidates are the prunable defs directly inside
 * (module ...) forms (xac-prune-cand-in-p); roots are every other form (module export lists excluded).
 */
/** @param {readonly unknown[]} forms @param {XacStrset} libs @param {XacStrset} obl @param {XacStrset} ra @param {readonly unknown[]} cands @param {readonly unknown[]} roots @returns {[readonly unknown[], readonly unknown[]]} */
function xacPruneSplitLoop(forms, libs, obl, ra, cands, roots) {
  if ((forms === null)) {
    return cons(cands, roots);
  } else {
    const f = head(forms);
    if ((pairp(f) && al_eq(head(f), sym("module")) && pairp(tail(f)))) {
      const sub = xacPruneSplitBody(tail(tail(f)), xacPruneLibModP(f, libs), obl, ra, cands, roots);
      return xacPruneSplitLoop(tail(forms), libs, obl, ra, head(sub), tail(sub));
    } else {
      return xacPruneSplitLoop(tail(forms), libs, obl, ra, cands, cons(f, roots));
    }
  }
}

/** Classify the forms of one module body for xac-prune-split-loop. */
/** @param {unknown} body @param {boolean} lib @param {XacStrset} obl @param {XacStrset} ra @param {readonly unknown[]} cands @param {readonly unknown[]} roots @returns {[readonly unknown[], readonly unknown[]]} */
function xacPruneSplitBody(body, lib, obl, ra, cands, roots) {
  if ((!pairp(body))) {
    return cons(cands, roots);
  } else if (al_truthy(xacPruneCandInP(head(body), lib, obl, ra))) {
    return xacPruneSplitBody(tail(body), lib, obl, ra, cons(head(body), cands), roots);
  } else if ((pairp(head(body)) && al_eq(head(head(body)), sym("export")))) {
    return xacPruneSplitBody(tail(body), lib, obl, ra, cands, roots);
  } else {
    return xacPruneSplitBody(tail(body), lib, obl, ra, cands, cons(head(body), roots));
  }
}

/**
 * One pass of the reachability fixpoint over indexed candidates: keep (and scan) every candidate whose base
 * name is referenced. Returns (changed kept-ids names).
 */
/** @param {readonly unknown[]} cands @param {bigint} idx @param {ReadonlyMap<bigint, boolean>} keptIds @param {XacStrset} names @param {boolean} changed @returns {readonly unknown[]} */
function xacPrunePass(cands, idx, keptIds, names, changed) {
  if ((cands === null)) {
    return [changed, keptIds, names];
  } else {
    const f = head(cands);
    const nm = xacPruneDefName(f);
    if ((keptIds.has(idx) || (!names.has(nm)))) {
      return xacPrunePass(tail(cands), al_wrap((idx + 1n)), keptIds, names, changed);
    } else {
      return xacPrunePass(tail(cands), al_wrap((idx + 1n)), mapPut(keptIds, idx, true), xacPruneScanSyms([f], names), true);
    }
  }
}

/**
 * Iterate xac-prune-pass to a fixpoint; returns the final referenced-name set (kept candidates are exactly
 * those whose base name it contains).
 */
/** @param {readonly unknown[]} cands @param {ReadonlyMap<bigint, boolean>} keptIds @param {XacStrset} names @returns {XacStrset} */
function xacPruneFix(cands, keptIds, names) {
  const r = xacPrunePass(cands, 0n, keptIds, names, null);
  if (al_truthy(al_at(r, 0n))) {
    return xacPruneFix(cands, al_at(r, 1n), al_at(r, 2n));
  } else {
    return al_at(r, 2n);
  }
}

/** Base names of all candidates (kept or not) for export-list filtering. */
/** @param {readonly unknown[]} cands @param {XacStrset} acc @returns {XacStrset} */
function xacPruneCandNames(cands, acc) {
  if ((cands === null)) {
    return acc;
  } else {
    return xacPruneCandNames(tail(cands), mapPut(acc, xacPruneDefName(head(cands)), true));
  }
}

/** Drop exported names that only refer to pruned defs. */
/** @param {unknown} xs @param {XacStrset} dropped @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xacPruneExportSyms(xs, dropped, acc) {
  if ((!pairp(xs))) {
    return reverse(acc);
  } else if ((symbolp(head(xs)) && dropped.has(xacSymBaseName(head(xs))))) {
    return xacPruneExportSyms(tail(xs), dropped, acc);
  } else {
    return xacPruneExportSyms(tail(xs), dropped, cons(head(xs), acc));
  }
}

/** Rewrite one module body, dropping pruned candidate defs and their export entries. */
/** @param {unknown} body @param {boolean} lib @param {XacStrset} obl @param {XacStrset} ra @param {XacStrset} kept @param {XacStrset} dropped @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xacPruneBody(body, lib, obl, ra, kept, dropped, acc) {
  if ((!pairp(body))) {
    return reverse(acc);
  } else if ((al_truthy(xacPruneCandInP(head(body), lib, obl, ra)) &&
    (!kept.has(xacPruneDefName(head(body)))))) {
    return xacPruneBody(tail(body), lib, obl, ra, kept, dropped, acc);
  } else if ((pairp(head(body)) && al_eq(head(head(body)), sym("export")))) {
    return xacPruneBody(tail(body), lib, obl, ra, kept, dropped, cons(cons(sym("export"), xacPruneExportSyms(tail(head(body)), dropped, null)), acc));
  } else {
    return xacPruneBody(tail(body), lib, obl, ra, kept, dropped, cons(head(body), acc));
  }
}

/** Rewrite top-level forms with every module body pruned. */
/** @param {readonly unknown[]} forms @param {XacStrset} libs @param {XacStrset} obl @param {XacStrset} ra @param {XacStrset} kept @param {XacStrset} dropped @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xacPruneFormsLoop(forms, libs, obl, ra, kept, dropped, acc) {
  if ((forms === null)) {
    return reverse(acc);
  } else {
    const f = head(forms);
    return xacPruneFormsLoop(tail(forms), libs, obl, ra, kept, dropped, cons(
      (
        (pairp(f) && al_eq(head(f), sym("module")) && pairp(tail(f)))
          ? cons(
            sym("module"),
            cons(
              head(tail(f)),
              xacPruneBody(tail(tail(f)), xacPruneLibModP(f, libs), obl, ra, kept, dropped, null)
            )
          )
          : f
      ),
      acc
    ));
  }
}

/** Names of pruned (unreachable) candidates that no kept candidate shares a base name with. */
/** @param {readonly string[]} names @param {XacStrset} kept @param {XacStrset} acc @returns {XacStrset} */
function xacPruneDropped(names, kept, acc) {
  if ((names === null)) {
    return acc;
  } else if (kept.has(head(names))) {
    return xacPruneDropped(tail(names), kept, acc);
  } else {
    return xacPruneDropped(tail(names), kept, mapPut(acc, head(names), true));
  }
}

/** Prune a parsed program whose library modules are `libs`: returns (cons pruned-forms dropped-count). */
/** @param {readonly unknown[]} forms @param {XacStrset} libs @returns {[readonly unknown[], bigint]} */
function xacPruneVerifyForms(forms, libs) {
  const obl = xacPruneObligatedNames(forms);
  const ra = xacRefinedAliasNames(forms);
  const sp = xacPruneSplitLoop(forms, libs, obl, ra, null, null);
  const cands = head(sp);
  const names0 = xacPruneScanSyms(tail(sp), new Map());
  const kept = xacPruneFix(cands, new Map(), names0);
  const dropped = xacPruneDropped(mapKeys(xacPruneCandNames(cands, new Map())), kept, new Map());
  if ((mapKeys(dropped) === null)) {
    return cons(forms, 0n);
  } else {
    return cons(xacPruneFormsLoop(forms, libs, obl, ra, kept, dropped, null), al_len(mapKeys(dropped)));
  }
}

/** Library module names: declared in the bundle, imported by some bundled form, and not declared in the entry. */
/** @param {readonly string[]} mods @param {XacStrset} entryMods @param {XacStrset} imported @param {XacStrset} acc @returns {XacStrset} */
function xacPruneLibFilter(mods, entryMods, imported, acc) {
  if ((mods === null)) {
    return acc;
  } else if ((imported.has(head(mods)) && (!entryMods.has(head(mods))))) {
    return xacPruneLibFilter(tail(mods), entryMods, imported, mapPut(acc, head(mods), true));
  } else {
    return xacPruneLibFilter(tail(mods), entryMods, imported, acc);
  }
}

/** Set of the strings in a list. */
/** @param {readonly string[]} xs @param {XacStrset} acc @returns {XacStrset} */
function xacPruneStrSet(xs, acc) {
  if ((xs === null)) {
    return acc;
  } else {
    return xacPruneStrSet(tail(xs), mapPut(acc, head(xs), true));
  }
}

/**
 * The exact text the bundler appends for an entry file `raw`: a shebang line blanked to a newline and a
 * final newline added when missing (mirrors xac-concat-pair-contents-loop).
 */
/** @param {string} raw @returns {string} */
function xacPruneEntryPart(raw) {
  const n = al_len(raw);
  const sb = xacSkipShebang(raw, n);
  const txt = ((sb > 0n) ? ("\n" + al_sub(raw, sb, n)) : raw);
  const tn = al_len(txt);
  if (((tn > 0n) && (al_at(txt, al_wrap((tn - 1n))) === 10n))) {
    return txt;
  } else {
    return (txt + "\n");
  }
}

/**
 * Library module names from the bundle text and the entry part it ends with: declared in the bundle,
 * imported by some bundled form, and not declared by the entry part. Empty when either side fails to parse.
 */
/** @param {string} btxt @param {string} part @returns {XacStrset} */
function xacPruneLibModsText(btxt, part) {
  const er = xacParseLisp(part);
  const br = xacParseLisp(btxt);
  const es = (al_truthy(head(er)) ? xacScanAstModsImports(tail(er)) : cons(null, null));
  const bs = (al_truthy(head(br)) ? xacScanAstModsImports(tail(br)) : cons(null, null));
  if ((al_truthy(head(es)) && al_truthy(head(bs)))) {
    return xacPruneLibFilter(mapKeys(al_at(tail(bs), 0n)), al_at(tail(es), 0n), xacPruneStrSet(al_at(tail(bs), 1n), new Map()), new Map());
  } else {
    return new Map();
  }
}

/**
 * Names of the modules a bundled verification input took from imported library files. `bundle` is the
 * private staged bundle and `entry-raw` the entry source the bundler held in memory when it wrote that
 * bundle (slot 3 of its record), so no re-read of the entry file is involved. A bundle that does not end
 * with the entry part, an unreadable bundle, or a parse failure yields the empty set (no module is treated
 * as a library; every module gets the obligation-aware rule).
 */
/** @param {string} bundle @param {unknown} entryRaw @caps (!fs-ro !try) @returns {XacStrset} */
function xacPruneLibMods(bundle, entryRaw) {
  const rb = xaTry(
    (() => {
      return readFile(bundle);
    })
  );
  if ((al_eq(al_at(rb, 0n), sym("ok")) && stringp(al_at(rb, 1n)) && stringp(entryRaw))) {
    const btxt = al_at(rb, 1n);
    const part = xacPruneEntryPart(entryRaw);
    const lb = al_len(btxt);
    const lp = al_len(part);
    if (((lb >= lp) && al_equal(al_sub(btxt, al_wrap((lb - lp)), lb), part))) {
      return xacPruneLibModsText(btxt, part);
    } else {
      return new Map();
    }
  } else {
    return new Map();
  }
}

/**
 * Library module names for a verify run: empty for a self-contained entry (no bundle record), otherwise
 * xac-prune-lib-mods over the staged bundle and the bundler's in-memory entry text.
 */
/** @param {string} bundle @param {unknown} bpair @caps (!fs-ro !try) @returns {XacStrset} */
function xacVerifyLibMods(bundle, bpair) {
  if ((pairp(bpair) && vecp(head(bpair)) && (al_len(head(bpair)) >= 4n))) {
    return xacPruneLibMods(bundle, al_at(head(bpair), 3n));
  } else {
    return new Map();
  }
}

/**
 * Write the pruned extractor input next to `src` (or return `src` unchanged when nothing is pruned), with
 * `libs` the library module names (xac-prune-lib-mods), failing closed unless the pruned program
 * round-trips through the reader.
 */
/** @param {string} src @param {XacStrset} libs @param {string} dir @param {string} tag @caps !fs @returns {XacResult<unknown>} */
function xacPruneVerifyFile(src, libs, dir, tag) {
  return xacLetOkWith(
    e(cons(null, ("parse error in " + src + ": " + e))),
    forms(xacParseLisp(readFile(src)))(),
    (() => {
      const pr = xacPruneVerifyForms(forms, libs);
      if ((tail(pr) === 0n)) {
        return cons(true, src);
      } else {
        const text = formatProgram(head(pr));
        const dest = xacPathJoin(dir, (tag + "_pruned.aln"));
        return xacLetOk(
          roundtrip(xacParseLisp(text))(),
          (
            al_equal(roundtrip, head(pr))
              ? (() => {
                writeFile(dest, text);
                return cons(true, dest);
              })()
              : cons(null, "pruned verification source changed a kept form")
          )
        );
      }
    })()
  );
}

/** Strip top-level proof law declarations into a verified round-trippable runtime source file for pure compilation. */
/** @param {string} source @param {string} dir @caps !fs @returns {XacResult<unknown>} */
function xacVerifyRuntimeSource(source, dir) {
  return xacLetOkWith(
    e(cons(null, ("parse error in " + source + ": " + e))),
    forms(xacParseLisp(readFile(source)))(),
    xacLetOk(
      (projected(xacVerifyProjectForms(forms, null, 0n, new Map())))(),
      (() => {
        const laws = tail(projected);
        if ((laws === 0n)) {
          return cons(true, cons(source, laws));
        } else {
          const runtimeSrc = xacPathJoin(dir, "runtime.aln");
          const runtimeForms = head(projected);
          const runtimeText = formatProgram(runtimeForms);
          return xacLetOk(
            roundtrip(xacParseLisp(runtimeText))(),
            (
              al_equal(roundtrip, runtimeForms)
                ? (() => {
                  writeFile(runtimeSrc, runtimeText);
                  return cons(true, cons(runtimeSrc, laws));
                })()
                : cons(null, "runtime source projection changed an executable form")
            )
          );
        }
      })()
    )
  );
}

/** Count functions with any contract/refinement and top-level law declarations across a parsed program. */
/** @param {readonly unknown[]} forms @param {bigint} sAcc @param {bigint} lAcc @param {unknown} curMod @param {XacStrintmap} baseTmap @param {XacStrintmap} tmap @param {XacOpts} mexps @param {XacModtypemap} mtyps @param {XacStrset} ra @returns {[bigint, bigint]} */
function xacCountNativeLoop(forms, sAcc, lAcc, curMod, baseTmap, tmap, mexps, mtyps, ra) {
  if ((forms === null)) {
    return cons(sAcc, lAcc);
  } else {
    const f = head(forms);
    const rem = tail(forms);
    if ((pairp(f) &&
      al_eq(head(f), sym("module")) &&
      pairp(tail(f)) &&
      symbolp(head(tail(f))) &&
      pairp(tail(tail(f))))) {
      const mname = stringDowncase(al_str(head(tail(f))));
      const mt = (mtyps.get(mname) ?? null);
      const modT0 = ((mt === null) ? baseTmap : xacBindImportedTkeys(mapKeys(mt), mname, null, true, baseTmap));
      const modT = xacResolveImpTmapLoop(tail(tail(f)), mname, modT0, mexps, mtyps);
      const sub = xacCountNativeLoop(tail(tail(f)), 0n, 0n, mname, modT, modT, mexps, mtyps, ra);
      return xacCountNativeLoop(rem, (sAcc + head(sub)), (lAcc + tail(sub)), curMod, baseTmap, tmap, mexps, mtyps, ra);
    } else if ((pairp(f) && al_eq(head(f), sym("import")))) {
      const nt = xacApplyImpTypes(f, curMod, tmap, mexps, mtyps);
      return xacCountNativeLoop(rem, sAcc, lAcc, curMod, baseTmap, nt, mexps, mtyps, ra);
    } else if (al_truthy(xacIsLawFormP(f))) {
      return xacCountNativeLoop(rem, sAcc, (lAcc + 1n), curMod, baseTmap, tmap, mexps, mtyps, ra);
    } else if (al_truthy(xacIsImplFormP(f))) {
      const sub = xacCountNativeLoop(xacImplClauses(f), 0n, 0n, curMod, baseTmap, tmap, mexps, mtyps, ra);
      return xacCountNativeLoop(rem, (sAcc + head(sub)), (lAcc + tail(sub)), curMod, baseTmap, tmap, mexps, mtyps, ra);
    } else if (al_truthy(xacIsTraitFormP(f))) {
      const sub = xacCountNativeLoop(xacTraitClauses(f), 0n, 0n, curMod, baseTmap, tmap, mexps, mtyps, ra);
      return xacCountNativeLoop(rem, (sAcc + head(sub)), (lAcc + tail(sub)), curMod, baseTmap, tmap, mexps, mtyps, ra);
    } else {
      return xacCountNativeLoop(rem, (
        (al_truthy(xacDefunHasAnyContractWith(f, tmap)) || al_truthy(xacDefAliasRefinedP(f, ra, true)))
          ? (sAcc + 1n)
          : sAcc
      ), lAcc, curMod, baseTmap, tmap, mexps, mtyps, ra);
    }
  }
}

/** Parse a source file and count declared specs and laws for --verify-native completeness checks. */
/** @param {string} path @caps !fs-ro @returns {XacResult<unknown>} */
function xacCountNativeSpecsAndLawsFile(path) {
  return xacLetOkWith(
    e(cons(null, ("parse error in " + path + ": " + e))),
    forms(xacParseLisp(readFile(path)))(),
    (() => {
      const st = xacCollectModTdeclsState(forms, null, new Map(), new Map());
      const baseT = head(st);
      const mtyps = tail(st);
      const topT = xacResolveImpTmapLoop(forms, null, baseT, new Map(), mtyps);
      return cons(
        true,
        xacCountNativeLoop(forms, 0n, 0n, null, baseT, topT, new Map(), mtyps, xacRefinedAliasNames(forms))
      );
    })()
  );
}

/** Advance past consecutive ASCII decimal digits starting at index i. */
/** @param {string} s @param {bigint} i @param {bigint} n @returns {bigint} */
function xacScanDigitsEnd(s, i, n) {
  if (((i < n) && (al_at(s, i) >= 48n) && (al_at(s, i) <= 57n))) {
    return xacScanDigitsEnd(s, al_wrap((i + 1n)), n);
  } else {
    return i;
  }
}

/** Find the first whitespace-delimited key=<uint> metric in tool output. */
/** @param {string} text @param {string} key @param {bigint} klen @param {bigint} start @returns {unknown} */
function xacExtractStatUintLoop(text, key, klen, start) {
  const hit = xacStrFindFrom(text, key, start);
  if ((hit < 0n)) {
    return null;
  } else {
    const okBnd = ((hit === 0n) ? true : xacWsByteP(al_at(text, al_wrap((hit - 1n)))));
    const dstart = al_wrap((hit + klen));
    if (al_truthy(okBnd)) {
      const dend = xacScanDigitsEnd(text, dstart, al_len(text));
      const numS = al_sub(text, dstart, dend);
      if (((dend > dstart) && ((dend === al_len(text)) || al_truthy(xacWsByteP(al_at(text, dend)))))) {
        return xacParseUint(numS);
      } else {
        return xacExtractStatUintLoop(text, key, klen, dstart);
      }
    } else {
      return xacExtractStatUintLoop(text, key, klen, dstart);
    }
  }
}

/** Extract the first unsigned integer metric matching key from verifier or optimizer stats output. */
/** @param {string} text @param {string} key @returns {unknown} */
function xacExtractStatUint(text, key) {
  return xacExtractStatUintLoop(text, key, al_len(key), 0n);
}

/** Scan tool output for the last whitespace-delimited key=<uint> metric to resist forged earlier lines. */
/** @param {string} text @param {string} key @param {bigint} klen @param {bigint} start @param {unknown} lastV @returns {unknown} */
function xacExtractStatUintLastLoop(text, key, klen, start, lastV) {
  const hit = xacStrFindFrom(text, key, start);
  if ((hit < 0n)) {
    return lastV;
  } else {
    const okBnd = ((hit === 0n) ? true : xacWsByteP(al_at(text, al_wrap((hit - 1n)))));
    const dstart = al_wrap((hit + klen));
    if (al_truthy(okBnd)) {
      const dend = xacScanDigitsEnd(text, dstart, al_len(text));
      const numS = al_sub(text, dstart, dend);
      const v = (
        ((dend > dstart) && ((dend === al_len(text)) || al_truthy(xacWsByteP(al_at(text, dend)))))
          ? xacParseUint(numS)
          : null
      );
      return xacExtractStatUintLastLoop(text, key, klen, ((v === null) ? dstart : dend), ((v === null) ? lastV : v));
    } else {
      return xacExtractStatUintLastLoop(text, key, klen, dstart, lastV);
    }
  }
}

/** Extract the final unsigned integer metric matching key from verifier or optimizer stats output. */
/** @param {string} text @param {string} key @returns {unknown} */
function xacExtractStatUintLast(text, key) {
  return xacExtractStatUintLastLoop(text, key, al_len(key), 0n, null);
}

/** Return the first existing regular file path from a candidate list. */
/** @param {XacStrlist} paths @caps (!fs-ro !try) @returns {unknown} */
function xacProbeRegular(paths) {
  if ((paths === null)) {
    return null;
  } else if (al_truthy(xacRegularFileP(head(paths)))) {
    return head(paths);
  } else {
    return xacProbeRegular(tail(paths));
  }
}

/** Locate bench/verify/alien_opt_rules.lean relative to the running binary for --verify --opt certification. */
/** @param {string} selfDir @caps (!fs-ro !exec !try) @returns {unknown} */
function xacResolveOptRulesLean(selfDir) {
  const d = xacRealSelfDir(selfDir);
  if (al_truthy(xacAbsPathP(d))) {
    return xacProbeRegular([
      xacPathJoin(d, "../bench/verify/alien_opt_rules.lean"),
      xacPathJoin(d, "bench/verify/alien_opt_rules.lean")
    ]);
  } else {
    return null;
  }
}

/** Check whether a list of strings contains an exact match for needle. */
/** @param {XacStrlist} xs @param {string} needle @returns {boolean} */
function xacStrListContainsP(xs, needle) {
  return xacListContainsP(xs, needle);
}

/** Check whether string s ends with suffix suf. */
/** @param {string} s @param {string} suf @returns {boolean} */
function xacStrEndsWithP(s, suf) {
  const slen = al_len(s);
  const suflen = al_len(suf);
  return (al_bool((slen >= suflen)) && al_equal(al_sub(s, al_wrap((slen - suflen)), slen), suf));
}

/** Check whether string s starts with prefix pfx. */
/** @param {string} s @param {string} pfx @returns {boolean} */
function xacStrStartsWithP(s, pfx) {
  const slen = al_len(s);
  const plen = al_len(pfx);
  return (al_bool((slen >= plen)) && al_equal(al_sub(s, 0n, plen), pfx));
}

/** Tail-recursively count elements of a list matching a pure predicate. */
/** @template A @param {readonly A[]} xs @param {((a0: A) => boolean)} pred @param {bigint} acc @returns {bigint} */
function xacListCountP(xs, pred, acc) {
  if ((xs === null)) {
    return acc;
  } else {
    return xacListCountP(tail(xs), pred, (al_truthy(pred(head(xs))) ? (acc + 1n) : acc));
  }
}

/** Count optimizer soundness theorems matching the opt_*_sound naming convention. */
/** @param {XacStrlist} thmNames @param {bigint} acc @returns {bigint} */
function xacCountOptSoundThms(thmNames, acc) {
  return xacListCountP(thmNames, ((nm) => {
    return (al_truthy(xacStrStartsWithP(nm, "opt_")) ? xacStrEndsWithP(nm, "_sound") : null);
  }), acc);
}

/** Run alien-opt with --emit-lean-proof for --verify --opt, asserting rewritten == verified and disallowing --opt-laws. */
/** @param {XacOpts} opts @param {string} selfDir @param {string} srcPath @caps (!io !fs !exec !try) @returns {XacResult<unknown>} */
function xacRunOptForVerify(opts, selfDir, srcPath) {
  if ((!((opts.get("opt-laws") ?? null) === null))) {
    return cons(
      null,
      "--verify --opt does not allow --opt-laws (custom uncertified rewrite laws cannot be kernel-certified)"
    );
  } else {
    return xacLetOk(
      (optBin(xacResolveOptBin(opts, selfDir)))(tmpDir(xacMktempDir("xa_cli_opt"))),
      (() => {
        const tmpOpt = xacPathJoin(tmpDir, "opt.aln");
        const tmpCert = xacPathJoin(tmpDir, "opt_cert.lean");
        const wantStats = (opts.get("opt-stats") ?? null);
        const cmd = [optBin, "--file", srcPath, "--out", tmpOpt, "--emit-lean-proof", tmpCert, "--stats"];
        const ex = sysExec(cmd, "");
        const rc = nth(0n, ex);
        const out = nth(1n, ex);
        const err = nth(2n, ex);
        if (((!(rc === 0n)) ||
          (!al_truthy(xacRegularFileP(tmpOpt))) ||
          (!al_truthy(xacRegularFileP(tmpCert))))) {
          xacRmTempDir(tmpDir);
          if (((opts.get("json") ?? null) === null)) {
            xacForwardIo(out, err);
          }
          return cons(
            null,
            (
              al_truthy((opts.get("json") ?? null))
                ? xacPickErrMsg(out, err, "alien-opt proof-carrying optimization failed")
                : "alien-opt proof-carrying optimization failed"
            )
          );
        } else {
          const combined = (out + "\n" + err);
          const rw = xacExtractStatUint(combined, "rewritten=");
          const vf = xacExtractStatUint(combined, "verified=");
          if (((rw === null) || (vf === null) || (!(rw === vf)))) {
            xacSafeUnlink(tmpOpt);
            xacSafeUnlink(tmpCert);
            xacRmTempDir(tmpDir);
            return cons(
              null,
              ("alien-opt rewrite verification failed (rewritten=" + ((rw === null) ? "missing" : al_str(rw)) + ", verified=" + ((vf === null) ? "missing" : al_str(vf)) + ")")
            );
          } else {
            if ((al_truthy(wantStats) && ((opts.get("json") ?? null) === null))) {
              xacWriteStdout(out);
              xacWriteStderr(err);
            }
            return cons(true, [cons(tmpDir, tmpOpt), rw]);
          }
        }
      })()
    );
  }
}

/** Lex Lean 4 source (handling comments, raw/interpolated strings, and guillemets) to collect public theorems, namespace, and forbidden tokens. */
/** @param {string} s @param {bigint} i @param {bigint} n @param {bigint} thm @param {XacStrlist} thmNames @param {XacStrlist} forb @param {string} modName @param {bigint} expect @param {readonly bigint[]} istk @returns {readonly unknown[]} */
function xacLeanScanLoop(s, i, n, thm, thmNames, forb, modName, expect, istk) {
  if ((i >= n)) {
    return [thm, reverse(thmNames), reverse(forb), ((al_len(modName) === 0n) ? "AlienExtracted" : modName)];
  } else {
    const c = al_at(s, i);
    if (((c === 45n) && (al_wrap((i + 1n)) < n) && (al_at(s, al_wrap((i + 1n))) === 45n))) {
      return xacLeanScanLoop(s, xacLeanSkipLineComment(s, al_wrap((i + 2n)), n), n, thm, thmNames, forb, modName, expect, istk);
    } else if (((c === 47n) && (al_wrap((i + 1n)) < n) && (al_at(s, al_wrap((i + 1n))) === 45n))) {
      return xacLeanScanLoop(s, xacLeanSkipBlockComment(s, al_wrap((i + 2n)), n, 1n), n, thm, thmNames, forb, modName, expect, istk);
    } else if (((c === 194n) && (al_wrap((i + 1n)) < n) && (al_at(s, al_wrap((i + 1n))) === 171n))) {
      return xacLeanScanLoop(s, al_wrap((i + 2n)), n, thm, thmNames, forb, modName, expect, istk);
    } else if (((c === 194n) && (al_wrap((i + 1n)) < n) && (al_at(s, al_wrap((i + 1n))) === 187n))) {
      return xacLeanScanLoop(s, al_wrap((i + 2n)), n, thm, thmNames, forb, modName, 0n, istk);
    } else if (((c === 123n) && (!(istk === null)))) {
      return xacLeanScanLoop(s, al_wrap((i + 1n)), n, thm, thmNames, forb, modName, 0n, cons(al_wrap((head(istk) + 1n)), tail(istk)));
    } else if (((c === 125n) && (!(istk === null)))) {
      if ((head(istk) === 0n)) {
        const ir = xacLeanSkipInterpStr(s, al_wrap((i + 1n)), n);
        if (al_truthy(head(ir))) {
          return xacLeanScanLoop(s, tail(ir), n, thm, thmNames, forb, modName, 0n, istk);
        } else {
          return xacLeanScanLoop(s, tail(ir), n, thm, thmNames, forb, modName, 0n, tail(istk));
        }
      } else {
        return xacLeanScanLoop(s, al_wrap((i + 1n)), n, thm, thmNames, forb, modName, 0n, cons(al_wrap((head(istk) - 1n)), tail(istk)));
      }
    } else if (((c === 33n) &&
      (al_wrap((i + 1n)) < n) &&
      (al_at(s, al_wrap((i + 1n))) === 34n) &&
      (i > 0n) &&
      al_truthy(xacLeanIdentCharP(al_at(s, al_wrap((i - 1n))))))) {
      const ir = xacLeanSkipInterpStr(s, al_wrap((i + 2n)), n);
      if (al_truthy(head(ir))) {
        return xacLeanScanLoop(s, tail(ir), n, thm, thmNames, forb, modName, 0n, cons(0n, istk));
      } else {
        return xacLeanScanLoop(s, tail(ir), n, thm, thmNames, forb, modName, 0n, istk);
      }
    } else if (((c === 114n) && (al_wrap((i + 1n)) < n) && (al_at(s, al_wrap((i + 1n))) === 35n))) {
      const hr = xacLeanCountHashes(s, al_wrap((i + 1n)), n, 0n);
      const hashes = head(hr);
      const qpos = tail(hr);
      if (((hashes > 0n) && (qpos < n) && (al_at(s, qpos) === 34n))) {
        return xacLeanScanLoop(s, xacLeanSkipRawStr(s, al_wrap((qpos + 1n)), n, hashes), n, thm, thmNames, forb, modName, 0n, istk);
      } else {
        const end = xacLeanScanIdentEnd(s, al_wrap((i + 1n)), n);
        const tok = al_sub(s, i, end);
        const nforb = (al_truthy(xacLeanForbiddenTokP(tok)) ? cons(tok, forb) : forb);
        if ((expect === 1n)) {
          return xacLeanScanLoop(s, end, n, (thm + 1n), cons(tok, thmNames), nforb, modName, 0n, istk);
        } else if ((expect === 2n)) {
          const mn = ((al_len(modName) === 0n) ? tok : modName);
          return xacLeanScanLoop(s, end, n, thm, thmNames, nforb, mn, 0n, istk);
        } else {
          return xacLeanScanLoop(s, end, n, thm, thmNames, nforb, modName, 0n, istk);
        }
      }
    } else if ((c === 34n)) {
      return xacLeanScanLoop(s, xacLeanSkipStr(s, al_wrap((i + 1n)), n), n, thm, thmNames, forb, modName, 0n, istk);
    } else if ((c === 39n)) {
      return xacLeanScanLoop(s, xacLeanSkipChar(s, al_wrap((i + 1n)), n), n, thm, thmNames, forb, modName, 0n, istk);
    } else if (al_truthy(xacLeanIdentStartP(c))) {
      const end = xacLeanScanIdentEnd(s, al_wrap((i + 1n)), n);
      const tok = al_sub(s, i, end);
      const nforb = (al_truthy(xacLeanForbiddenTokP(tok)) ? cons(tok, forb) : forb);
      if ((expect === 1n)) {
        return xacLeanScanLoop(s, end, n, (thm + 1n), cons(tok, thmNames), nforb, modName, 0n, istk);
      } else if ((expect === 2n)) {
        const mn = ((al_len(modName) === 0n) ? tok : modName);
        return xacLeanScanLoop(s, end, n, thm, thmNames, nforb, mn, 0n, istk);
      } else if (al_equal(tok, "private")) {
        return xacLeanScanLoop(s, end, n, thm, thmNames, nforb, modName, 3n, istk);
      } else if (al_equal(tok, "theorem")) {
        return xacLeanScanLoop(s, end, n, thm, thmNames, nforb, modName, ((expect === 3n) ? 0n : 1n), istk);
      } else if (al_equal(tok, "namespace")) {
        return xacLeanScanLoop(s, end, n, thm, thmNames, nforb, modName, 2n, istk);
      } else {
        return xacLeanScanLoop(s, end, n, thm, thmNames, nforb, modName, 0n, istk);
      }
    } else if (al_truthy(xacWsByteP(c))) {
      return xacLeanScanLoop(s, al_wrap((i + 1n)), n, thm, thmNames, forb, modName, expect, istk);
    } else {
      return xacLeanScanLoop(s, al_wrap((i + 1n)), n, thm, thmNames, forb, modName, 0n, istk);
    }
  }
}

/**
 * A `<fn>_spec` theorem name: the extracted proof of a declared user contract. Such a theorem is never a
 * synthetic helper, whatever namespace its function lives in.
 */
/** @param {string} tname @returns {boolean} */
function xacSpecSuffixP(tname) {
  return ((al_len(tname) >= 6n) ? xacStrEndsWithP(tname, "_spec") : null);
}

/**
 * Identify built-in extracted Lean 4 prelude helper theorems, and the synthetic Wave-T9C `__xat_*`
 * monomorphized trait helpers, excluded from user theorem counts. A `*_spec` theorem is excluded from that
 * exclusion: `__xat_impl_<trait>_<ty>_<method>_spec` proves a contract the user declared on a trait impl
 * method, so dropping it would let the proof-count gate pass a program whose contract was never proved.
 */
/** @param {string} tname @returns {boolean} */
function xacPreludeThmP(tname) {
  return (
    al_equal(tname, "aTruth_aBool")
      ? true
      : (
        al_equal(tname, "aTruth_if_true_nil")
          ? true
          : al_or(
            xacStrStartsWithP(tname, "__xal_vlen_"),
            () => al_or(
              (
                al_truthy(xacStrStartsWithP(tname, "__xat_"))
                  ? al_bool((!al_truthy(xacSpecSuffixP(tname))))
                  : null
              ),
              () => (
                al_equal(tname, "aMapGetList_remove_ne")
                  ? true
                  : (
                    al_equal(tname, "aMapGetOrList_remove_ne")
                      ? true
                      : (
                        al_equal(tname, "aMapAnyDataTagCmp_sym")
                          ? true
                          : (
                            al_equal(tname, "aMapAnyDataTagCmp_str")
                              ? true
                              : (
                                al_equal(tname, "aMapAnyDataTagCmp_nil")
                                  ? true
                                  : (
                                    al_equal(tname, "aMapHasList_put_eq")
                                      ? true
                                      : (
                                        al_equal(tname, "aMapHasList_put_ne")
                                          ? true
                                          : (
                                            al_equal(tname, "aMapHasList_remove_eq")
                                              ? true
                                              : (
                                                al_equal(tname, "aMapHasList_remove_ne")
                                                  ? true
                                                  : (
                                                    al_equal(tname, "aI64VecLenTyped_set")
                                                      ? true
                                                      : (
                                                        al_equal(tname, "aI32VecLenTyped_set")
                                                          ? true
                                                          : (
                                                            al_equal(tname, "aU8VecLenTyped_set")
                                                              ? true
                                                              : (
                                                                al_equal(tname, "aF32VecLenTyped_set")
                                                                  ? true
                                                                  : (
                                                                    al_equal(tname, "aF32VecLenTyped_scale")
                                                                      ? true
                                                                      : al_or(
                                                                        xacStrStartsWithP(tname, "__xal_inv_"),
                                                                        () => al_or(xacPreludeT18AP(tname), () => al_or(xacPreludeT18BP(tname), () => xacPreludeT21cP(tname)))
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
 * Identify the Wave-T21C Lean 4 prelude length lemmas of the vector append/push/sub/take/drop/tail builtins,
 * emitted into every extraction and so excluded from user theorem counts.
 */
// local
/** @param {string} tname @returns {boolean} */
function xacPreludeT21cP(tname) {
  return (
    al_equal(tname, "aVecAppend_vec_len") ||
    (
      al_equal(tname, "aVecAppend_i64_len") ||
      (
        al_equal(tname, "aVecAppend_i32_len") ||
        (
          al_equal(tname, "aVecAppend_u8_len") ||
          (
            al_equal(tname, "aVecPush_vec_len") ||
            (
              al_equal(tname, "aVecPush_i64_len") ||
              (
                al_equal(tname, "aVecPush_i32_len") ||
                (
                  al_equal(tname, "aVecPush_u8_len") ||
                  (
                    al_equal(tname, "aVecSub_vec_len") ||
                    (
                      al_equal(tname, "aVecSub_i64_len") ||
                      (
                        al_equal(tname, "aVecAppendChecked_length") ||
                        (
                          al_equal(tname, "aVecPushChecked_length") ||
                          (
                            al_equal(tname, "aVecPushIntChecked_length") ||
                            (
                              al_equal(tname, "aVecSubChecked_length") ||
                              (
                                al_equal(tname, "aVecTakeChecked_length") ||
                                (al_equal(tname, "aVecDropChecked_length") || al_equal(tname, "aVecTailChecked_length"))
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

/** Identify Wave-T18D Lean 4 prelude helper theorems (first half) excluded from user theorem counts. */
// local
/** @param {string} tname @returns {boolean} */
function xacPreludeT18AP(tname) {
  return (
    al_equal(tname, "aAllElems_getElemOpt") ||
    (
      al_equal(tname, "aAllElems_mono") ||
      (
        al_equal(tname, "aAllElems_set") ||
        (
          al_equal(tname, "aAllList_append") ||
          (
            al_equal(tname, "aAllList_car") ||
            (
              al_equal(tname, "aAllList_cdr") ||
              (
                al_equal(tname, "aAllList_cons") ||
                (
                  al_equal(tname, "aAllList_headOr") ||
                  (
                    al_equal(tname, "aAllList_mono") ||
                    (
                      al_equal(tname, "aAllList_nth") ||
                      (
                        al_equal(tname, "aAllList_nthNat") ||
                        (
                          al_equal(tname, "aAllList_revAcc") ||
                          (
                            al_equal(tname, "aAllList_reverse") ||
                            (
                              al_equal(tname, "aAllMapPairs_getList") ||
                              (
                                al_equal(tname, "aAllMapPairs_getOrList") ||
                                (
                                  al_equal(tname, "aAllMapPairs_mono") ||
                                  (
                                    al_equal(tname, "aAllMapPairs_remove") ||
                                    (
                                      al_equal(tname, "aAllMapVals_del_isSym") ||
                                      (
                                        al_equal(tname, "aAllMapVals_del_str") ||
                                        (
                                          al_equal(tname, "aAllMapVals_del_sym") ||
                                          (
                                            al_equal(tname, "aAllMapVals_getOr_isSym") ||
                                            (
                                              al_equal(tname, "aAllMapVals_getOr_str") ||
                                              (
                                                al_equal(tname, "aAllMapVals_getOr_sym") ||
                                                (
                                                  al_equal(tname, "aAllMapVals_get_isSym") ||
                                                  (
                                                    al_equal(tname, "aAllMapVals_get_str") ||
                                                    (
                                                      al_equal(tname, "aAllMapVals_get_sym") ||
                                                      (
                                                        al_equal(tname, "aAllMapVals_mono") ||
                                                        (
                                                          al_equal(tname, "aAllMapVals_put_isSym") ||
                                                          (
                                                            al_equal(tname, "aAllMapVals_put_str") ||
                                                            (
                                                              al_equal(tname, "aAllMapVals_put_sym") ||
                                                              (
                                                                al_equal(tname, "aAllVec_getOr") ||
                                                                (
                                                                  al_equal(tname, "aAllVec_mono") ||
                                                                  (
                                                                    al_equal(tname, "aAllVec_ref") ||
                                                                    (al_equal(tname, "aAllVec_set") || al_equal(tname, "aFix61Pred_in61"))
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

/** Identify Wave-T18D Lean 4 prelude helper theorems (second half) excluded from user theorem counts. */
// local
/** @param {string} tname @returns {boolean} */
function xacPreludeT18BP(tname) {
  return (
    al_equal(tname, "aFix61Pred_noErr") ||
    (
      al_equal(tname, "aFix61Pred_unbox") ||
      (
        al_equal(tname, "aIntPred_noErr") ||
        (
          al_equal(tname, "aIntPred_unbox") ||
          (
            al_equal(tname, "aIsMap_del_sym") ||
            (
              al_equal(tname, "aIsMap_put_sym") ||
              (
                al_equal(tname, "aKeyEq_sym_disjoint") ||
                (
                  al_equal(tname, "aKeyEq_sym_iff") ||
                  (
                    al_equal(tname, "aLenAcc_shift") ||
                    (
                      al_equal(tname, "aMapGetOrList_of_has") ||
                      (
                        al_equal(tname, "aMapGetOrList_of_not_has") ||
                        (
                          al_equal(tname, "aMapGetOr_sym_of_has") ||
                          (
                            al_equal(tname, "aMapGetOr_sym_of_not_has") ||
                            (
                              al_equal(tname, "aMapGet_del_sym_ne") ||
                              (
                                al_equal(tname, "aMapGet_put_sym_ne") ||
                                (
                                  al_equal(tname, "aMapGet_put_sym_same") ||
                                  (
                                    al_equal(tname, "aMapHasB_del_sym_ne") ||
                                    (
                                      al_equal(tname, "aMapHasB_del_sym_same") ||
                                      (
                                        al_equal(tname, "aMapHasB_put_sym_ne") ||
                                        (
                                          al_equal(tname, "aMapHasB_put_sym_same") ||
                                          (
                                            al_equal(tname, "aMapHasList_remove_imp") ||
                                            (
                                              al_equal(tname, "aMapHasList_remove_sym_self") ||
                                              (
                                                al_equal(tname, "aMapLenN_del_sym") ||
                                                (
                                                  al_equal(tname, "aMapLenN_put_sym") ||
                                                  (
                                                    al_equal(tname, "aMapNoDupList_remove") ||
                                                    (
                                                      al_equal(tname, "aMapNoDup_del_sym") ||
                                                      (
                                                        al_equal(tname, "aMapNoDup_put_sym") ||
                                                        (
                                                          al_equal(tname, "aMapPutChecked_eq") ||
                                                          (
                                                            al_equal(tname, "aMapRemoveList_len_not_has") ||
                                                            (
                                                              al_equal(tname, "aMapRemoveList_len_sym_has") ||
                                                              (
                                                                al_equal(tname, "aStrPred_noErr") ||
                                                                (
                                                                  al_equal(tname, "aStrPred_unbox") ||
                                                                  (
                                                                    al_equal(tname, "aSymPred_noErr") ||
                                                                    (
                                                                      al_equal(tname, "aSymPred_val") ||
                                                                      (al_equal(tname, "aVecLen_set_vec") || al_equal(tname, "aVecSetChecked_eq"))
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

/** Identify non-prelude extracted Lean 4 contract specification theorems ending in '_spec'. */
/** @param {string} tname @returns {boolean} */
function xacSpecThmP(tname) {
  return (al_truthy(xacSpecSuffixP(tname)) ? al_bool((!al_truthy(xacPreludeThmP(tname)))) : null);
}

/** Count extracted user *_spec contract theorems in a scanned Lean 4 file. */
/** @param {XacStrlist} thmNames @param {bigint} acc @returns {bigint} */
function xacCountSpecThms(thmNames, acc) {
  return xacListCountP(thmNames, xacSpecThmP, acc);
}

/** Count non-prelude theorems in a scanned Lean 4 file. */
/** @param {XacStrlist} thmNames @param {bigint} acc @returns {bigint} */
function xacCountUserThms(thmNames, acc) {
  return xacListCountP(thmNames, ((nm) => {
    return al_bool((!al_truthy(xacPreludeThmP(nm))));
  }), acc);
}

/** Count extracted law_* theorems in a scanned Lean 4 file. */
/** @param {XacStrlist} thmNames @param {bigint} acc @returns {bigint} */
function xacCountLawThms(thmNames, acc) {
  return xacListCountP(thmNames, ((nm) => {
    return xacStrStartsWithP(nm, "law_");
  }), acc);
}

/**
 * Count theorems that are contract specs or laws, each ONCE (F4): a law named `foo-spec` (theorem `law_foo_spec`)
 * must not satisfy both counts and so mask a contract whose spec theorem the extractor dropped.
 */
/** @param {XacStrlist} thmNames @param {bigint} acc @returns {bigint} */
function xacCountSpecOrLawThms(thmNames, acc) {
  return xacListCountP(thmNames, ((nm) => {
    return al_or(xacSpecThmP(nm), () => xacStrStartsWithP(nm, "law_"));
  }), acc);
}

/** Scan a Lean 4 source buffer inside a fresh arena and return theorem list, forbidden tokens, and namespace. */
/** @param {unknown} s @returns {readonly unknown[]} */
function xacLeanScanTokens(s) {
  if ((s === null)) {
    return [0n, null, null, "AlienExtracted"];
  } else {
    {
      // with-arena
      return xacLeanScanLoop(s, 0n, al_len(s), 0n, null, null, "", 0n, null);
    }
  }
}

/** Generate '#print axioms <mod>.<thm>' lines for every theorem to be checked by the Lean 4 kernel. */
/** @param {string} modName @param {XacStrlist} thmNames @param {XacStrlist} acc @returns {string} */
function xacBuildPrintAxiomsLoop(modName, thmNames, acc) {
  if ((thmNames === null)) {
    return bytesConcat(reverse(acc));
  } else {
    return xacBuildPrintAxiomsLoop(modName, tail(thmNames), cons(("#print axioms " + modName + "." + head(thmNames) + "\n"), acc));
  }
}

/** Whitelist the three standard Lean 4 kernel axioms (propext, Classical.choice, Quot.sound). */
/** @param {string} ax @returns {boolean} */
function xacAllowedAxiomP(ax) {
  return (al_equal(ax, "propext") || (al_equal(ax, "Classical.choice") || al_equal(ax, "Quot.sound")));
}

/** Advance past LF, CR, or CRLF at nl to the start index of the following line. */
// local
/** @param {string} s @param {bigint} nl @param {bigint} n @returns {bigint} */
function xacNextLinePos(s, nl, n) {
  if ((nl >= n)) {
    return n;
  } else if (((al_at(s, nl) === 13n) && (al_wrap((nl + 1n)) < n) && (al_at(s, al_wrap((nl + 1n))) === 10n))) {
    return al_wrap((nl + 2n));
  } else {
    return al_wrap((nl + 1n));
  }
}

/** Verify every byte in a reported Lean theorem name is printable non-whitespace without brackets or double quotes. */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @returns {boolean} */
function xacAxiomThmNameOkLoop(s, i, n) {
  if ((i >= n)) {
    return true;
  } else {
    const c = al_at(s, i);
    if (((c <= 32n) || (c === 127n) || (c === 91n) || (c === 93n) || (c === 34n))) {
      return null;
    } else {
      return xacAxiomThmNameOkLoop(s, al_wrap((i + 1n)), n);
    }
  }
}

/** Check whether a continuation line starts with horizontal whitespace and holds non-whitespace content. */
// local
/** @param {string} line @returns {boolean} */
function xacAxiomContLineP(line) {
  return (
    al_bool((al_len(line) > 0n)) &&
    (
      (al_bool((al_at(line, 0n) === 32n)) || al_bool((al_at(line, 0n) === 9n))) &&
      al_bool((al_len(xacTrim(line)) > 0n))
    )
  );
}

/** Join bounded indented continuation lines from the opening '[' tail through the closing ']', failing closed on malformed wraps. */
// local
/** @param {string} text @param {string} seg @param {bigint} pos @param {bigint} n @param {bigint} contRem @param {string} tname @param {XacStrlist} acc @returns {XacResult<unknown>} */
function xacCollectAxiomBody(text, seg, pos, n, contRem, tname, acc) {
  const nestedLb = xacStrFindFrom(seg, "[", 0n);
  const rb = xacStrFindFrom(seg, "]", 0n);
  if ((nestedLb >= 0n)) {
    return cons(null, ("malformed Lean axiom report: nested '[' in " + tname));
  } else if ((rb >= 0n)) {
    if ((!(al_wrap((rb + 1n)) === al_len(seg)))) {
      return cons(null, ("malformed Lean axiom report: trailing text after ']' in " + tname));
    } else {
      const body = bytesConcat(reverse(cons(al_sub(seg, 0n, rb), acc)));
      return cons(true, cons(body, pos));
    }
  } else if ((contRem <= 0n)) {
    return cons(null, ("malformed Lean axiom report: too many continuation lines in " + tname));
  } else if ((pos >= n)) {
    return cons(null, ("malformed Lean axiom report: unclosed '[' in " + tname));
  } else {
    const nl2 = xacFindNl(text, pos, n);
    const cln = al_sub(text, pos, nl2);
    const nxt2 = xacNextLinePos(text, nl2, n);
    if ((!al_truthy(xacAxiomContLineP(cln)))) {
      return cons(null, ("malformed Lean axiom report: unclosed '[' in " + tname));
    } else {
      return xacCollectAxiomBody(text, cln, nxt2, n, al_wrap((contRem - 1n)), tname, cons("\n", cons(seg, acc)));
    }
  }
}

/** Check whether a trimmed axiom token contains embedded ASCII whitespace (e.g. a missing comma). */
// local
/** @param {string} s @param {bigint} i @param {bigint} n @returns {boolean} */
function xacHasWsLoop(s, i, n) {
  if ((i >= n)) {
    return null;
  } else if (al_truthy(xacWsByteP(al_at(s, i)))) {
    return true;
  } else {
    return xacHasWsLoop(s, al_wrap((i + 1n)), n);
  }
}

/** Parse and validate a non-empty comma-separated Lean 4 axiom list against the allowed axiom whitelist. */
/** @param {string} s @param {bigint} i @param {bigint} n @param {boolean} accOk @returns {unknown} */
function xacSplitCheckAxiomsLoop(s, i, n, accOk) {
  if ((i > n)) {
    return accOk;
  } else {
    const comma = xacStrFindFrom(s, ",", i);
    const end = ((comma < 0n) ? n : comma);
    const item = xacTrim(al_sub(s, i, end));
    const nxt = ((comma < 0n) ? al_wrap((n + 1n)) : al_wrap((comma + 1n)));
    if ((al_len(item) === 0n)) {
      return cons(null, "");
    } else if (al_truthy(xacHasWsLoop(item, 0n, al_len(item)))) {
      return cons(null, " ");
    } else if (al_truthy(xacAllowedAxiomP(item))) {
      return xacSplitCheckAxiomsLoop(s, nxt, n, true);
    } else {
      return cons(null, item);
    }
  }
}

/** Extract the column-0 single-quoted theorem name ending at pos from a Lean 4 '#print axioms' output line. */
/** @param {string} line @param {bigint} pos @returns {unknown} */
function xacExtractQuotedThm(line, pos) {
  if (((pos <= 1n) ||
    (pos >= al_len(line)) ||
    (!(al_at(line, 0n) === 39n)) ||
    (!(al_at(line, pos) === 39n)))) {
    return null;
  } else {
    const tname = al_sub(line, 1n, pos);
    if (al_truthy(xacAxiomThmNameOkLoop(tname, 0n, al_len(tname)))) {
      return tname;
    } else {
      return null;
    }
  }
}

/** Parse all '#print axioms' lines (including bounded multi-line wrapped lists) from Lean 4 output, rejecting malformed reports or forbidden axioms. */
/** @param {string} text @param {bigint} i @param {bigint} n @param {XacStrset} reported @returns {XacResult<unknown>} */
function xacScanAxiomLines(text, i, n, reported) {
  if ((i >= n)) {
    return cons(true, reported);
  } else {
    const nl = xacFindNl(text, i, n);
    const line = al_sub(text, i, nl);
    const nxt = xacNextLinePos(text, nl, n);
    const depPos = xacStrFindFrom(line, "' depends on axioms: [", 0n);
    const noaxPos = xacStrFindFrom(line, "' does not depend on any axioms", 0n);
    if ((al_len(xacTrim(line)) === 0n)) {
      return xacScanAxiomLines(text, nxt, n, reported);
    } else if ((depPos >= 0n)) {
      const tname = xacExtractQuotedThm(line, depPos);
      if ((tname === null)) {
        return cons(null, ("malformed Lean axiom report: " + line));
      } else {
        return xacLetOk(
          (collected(xacCollectAxiomBody(text, al_sub(line, al_wrap((depPos + 22n)), al_len(line)), nxt, n, 8n, tname, null)))(),
          (() => {
            const axBody = head(collected);
            const nextI = tail(collected);
            const chk = xacSplitCheckAxiomsLoop(axBody, 0n, al_len(axBody), null);
            if ((!(al_eq(chk, true)))) {
              if ((pairp(chk) && (al_len(tail(chk)) === 0n))) {
                return cons(null, ("malformed Lean axiom report: empty axiom entry in " + tname));
              } else if ((pairp(chk) && al_equal(tail(chk), " "))) {
                return cons(null, ("malformed Lean axiom report: missing comma in " + tname));
              } else {
                return cons(null, ("forbidden Lean axiom in " + tname + ": " + (pairp(chk) ? tail(chk) : axBody)));
              }
            } else {
              return xacScanAxiomLines(text, nextI, n, mapPut(reported, tname, true));
            }
          })()
        );
      }
    } else if ((noaxPos >= 0n)) {
      const tname = xacExtractQuotedThm(line, noaxPos);
      if (((tname === null) || (!(al_wrap((noaxPos + 31n)) === al_len(line))))) {
        return cons(null, ("malformed Lean axiom report: " + line));
      } else {
        return xacScanAxiomLines(text, nxt, n, mapPut(reported, tname, true));
      }
    } else {
      return cons(null, ("malformed Lean axiom report: " + line));
    }
  }
}

/** Verify that every expected theorem in mod-name appeared in Lean 4's '#print axioms' output. */
/** @param {string} modName @param {XacStrlist} thmNames @param {XacStrset} reported @returns {XacResult<unknown>} */
function xacCheckAllThmsReported(modName, thmNames, reported) {
  if ((thmNames === null)) {
    return cons(true, null);
  } else {
    const full = (modName + "." + head(thmNames));
    if (reported.has(full)) {
      return xacCheckAllThmsReported(modName, tail(thmNames), reported);
    } else {
      return cons(null, ("missing Lean #print axioms verification for " + full));
    }
  }
}

/** Confirm Lean 4 reported axioms for every theorem and depended only on whitelisted kernel axioms. */
/** @param {string} fullK @param {string} modName @param {XacStrlist} thmNames @returns {XacResult<unknown>} */
function xacVerifyAxiomsOutput(fullK, modName, thmNames) {
  return xacLetOk(
    (reported(xacScanAxiomLines(fullK, 0n, al_len(fullK), new Map())))(),
    xacCheckAllThmsReported(modName, thmNames, reported)
  );
}

/** Kernel-check alien_opt_rules.lean and the emitted AlienOptCert Lean certificate with zero sorry/warnings/forbidden axioms. */
/** @param {string} leanExe @param {string} optDir @param {string} selfDir @param {bigint} expectedRw @caps (!fs-ro !exec !try) @returns {XacResult<unknown>} */
function xacVerifyOptCert(leanExe, optDir, selfDir, expectedRw) {
  const certPath = xacPathJoin(optDir, "opt_cert.lean");
  if ((!al_truthy(xacRegularFileP(certPath)))) {
    return cons(null, "alien-opt did not emit Lean proof certificate");
  } else {
    const certTxt = readFile(certPath);
    const toks = xacLeanScanTokens(certTxt);
    const thmNames = al_at(toks, 1n);
    const thmCnt = xacProperListLenLoop(thmNames, 0n);
    const soundCnt = xacCountOptSoundThms(thmNames, 0n);
    const forb = al_at(toks, 2n);
    const modName = al_at(toks, 3n);
    if ((!(forb === null))) {
      return cons(null, ("alien-opt Lean certificate contains forbidden token (" + head(forb) + ")"));
    } else if ((!(al_equal(modName, "AlienOptCert")))) {
      return cons(null, ("alien-opt Lean certificate has unexpected namespace: " + modName));
    } else if (((!(al_truthy(xacStrListContainsP(thmNames, "opt_cert_laws_certified")))) ||
      (!(al_truthy(xacStrListContainsP(thmNames, "opt_cert_steps_certified")))))) {
      return cons(null, "alien-opt Lean certificate missing opt_cert_laws_certified / opt_cert_steps_certified");
    } else if (((thmCnt < (2n + expectedRw)) || (soundCnt < expectedRw))) {
      return cons(
        null,
        ("alien-opt Lean certificate incomplete: opt_theorems=" + al_str(thmCnt) + " (opt_*_sound=" + al_str(soundCnt) + "), required >= " + al_str((2n + expectedRw)) + " for rewritten=" + al_str(expectedRw))
      );
    } else {
      const rulesPath = xacResolveOptRulesLean(selfDir);
      if ((rulesPath === null)) {
        return cons(null, "bench/verify/alien_opt_rules.lean not found (required for --verify --opt)");
      } else {
        const rulesToks = xacLeanScanTokens(readFile(rulesPath));
        const rulesThms = al_at(rulesToks, 1n);
        const rulesForb = al_at(rulesToks, 2n);
        const rulesMod = al_at(rulesToks, 3n);
        if ((!(rulesForb === null))) {
          return cons(null, ("alien_opt_rules.lean contains forbidden token (" + head(rulesForb) + ")"));
        } else if (((!(al_equal(rulesMod, "AlienOptRules"))) || (rulesThms === null))) {
          return cons(null, ("alien_opt_rules.lean missing AlienOptRules theorems (mod=" + rulesMod + ")"));
        } else {
          const rulesDir = xacDirname(rulesPath);
          const oleanPath = xacPathJoin(optDir, "alien_opt_rules.olean");
          const exR = sysExec([leanExe, "-R", rulesDir, "-o", oleanPath, rulesPath], "");
          const rcR = nth(0n, exR);
          const outR = nth(1n, exR);
          const errR = nth(2n, exR);
          const fullR = (outR + "\n" + errR);
          const btSorry = ("uses " + bytesByte(96n) + "sorry" + bytesByte(96n));
          if (((!(rcR === 0n)) || (!al_truthy(xacRegularFileP(oleanPath))))) {
            return cons(null, xacPickLeanErrMsg(outR, errR, "Lean 4 compilation of alien_opt_rules.lean failed"));
          } else if ((al_truthy(xacStrContainsP(fullR, "sorryAx")) ||
            al_truthy(xacStrContainsP(fullR, "uses 'sorry'")) ||
            al_truthy(xacStrContainsP(fullR, btSorry)))) {
            return cons(null, "alien_opt_rules.lean output references sorryAx/sorry");
          } else if (al_truthy(xacHasLeanWarningP(fullR))) {
            return cons(null, xacPickLeanErrMsg(outR, errR, "alien_opt_rules.lean emitted a Lean 4 warning"));
          } else {
            return xacLetOkWith(
              e(cons(null, ("alien_opt_rules.lean axiom check failed: " + e))),
              (_rules(xacVerifyAxiomsOutput(fullR, rulesMod, rulesThms)))(),
              (() => {
                const exC = sysExec(["/usr/bin/env", ("LEAN_PATH=" + optDir), leanExe, certPath], "");
                const rcC = nth(0n, exC);
                const outC = nth(1n, exC);
                const errC = nth(2n, exC);
                const fullC = (outC + "\n" + errC);
                if ((!(rcC === 0n))) {
                  return cons(
                    null,
                    xacPickLeanErrMsg(outC, errC, "Lean 4 kernel verification of alien-opt certificate failed")
                  );
                } else if ((al_truthy(xacStrContainsP(fullC, "sorryAx")) ||
                  al_truthy(xacStrContainsP(fullC, "uses 'sorry'")) ||
                  al_truthy(xacStrContainsP(fullC, btSorry)))) {
                  return cons(null, "alien-opt Lean certificate output references sorryAx/sorry");
                } else if (al_truthy(xacHasLeanWarningP(fullC))) {
                  return cons(null, xacPickLeanErrMsg(outC, errC, "alien-opt Lean certificate emitted a Lean 4 warning"));
                } else {
                  return xacLetOkWith(
                    e(cons(null, ("alien-opt certificate axiom check failed: " + e))),
                    (_ax(xacVerifyAxiomsOutput(fullC, modName, thmNames)))(),
                    cons(true, thmCnt)
                  );
                }
              })()
            );
          }
        }
      }
    }
  }
}

/** Fingerprint the verified source with SHA-256 and print the --verify success report in JSON or text format. */
/** @param {XacOpts} opts @param {string} path @param {string} source @param {bigint} contracts @param {bigint} theorems @param {bigint} optThms @param {bigint} leanLines @param {bigint} t0 @caps (!io !fs !exec) @returns {bigint} */
function xacEmitVerifyOk(opts, path, source, contracts, theorems, optThms, leanLines, t0) {
  const hashLine = xacMacroDigest(readFile(source));
  const ms = xacFormatMs((sysTimeNs() - t0));
  if ((al_len(hashLine) < 64n)) {
    return xacErrOpts(opts, "verify", "could not fingerprint checked source", 1n, t0);
  } else {
    const digest = al_sub(hashLine, 0n, 64n);
    if (al_truthy((opts.get("json") ?? null))) {
      print(
        bytesConcat(
          [
            "{\"ok\":true,\"stage\":\"verify\",\"file\":",
            xacJsonStr(path),
            ",\"source_sha256\":",
            xacJsonStr(digest),
            ",\"optimized_contracts_checked\":",
            (al_truthy((opts.get("opt") ?? null)) ? "true" : "false"),
            ",\"pure\":true,\"caps\":\"none\",\"lean_exit\":0,\"contracts\":",
            al_str(contracts),
            ",\"theorems\":",
            al_str(theorems),
            ((optThms > 0n) ? (",\"opt_theorems\":" + al_str(optThms)) : ""),
            ",\"sorry\":0,\"lean_lines\":",
            al_str(leanLines),
            ",\"ms\":",
            ms,
            "}"
          ]
        )
      );
    } else {
      print(("[VERIFIED] " + path + " (SHA-256 " + digest + ")" + ": pure --caps none OK, Lean 4 kernel exit=0" + ", contracts=" + al_str(contracts) + ", theorems=" + al_str(theorems) + ((optThms > 0n) ? (", opt_theorems=" + al_str(optThms)) : "") + ", sorry=0 (" + al_str(leanLines) + " lines) in " + ms + " ms"));
    }
    return 0n;
  }
}

/** Extract the (module-helper-pruned) source via alien-lean, check forbidden tokens and theorem counts, append #print axioms, and run the Lean 4 kernel. */
/** @param {XacOpts} opts @param {string} fileP @param {string} leanBin @param {string} leanExe @param {string} workSrc @param {XacStrset} libs @param {bigint} contractsCnt @param {bigint} lawsCnt @param {bigint} optThms @param {bigint} t0 @param {boolean} emitOk @caps (!io !fs !exec !try) @returns {bigint} */
function xacVerifyLeanKernel(opts, fileP, leanBin, leanExe, workSrc, libs, contractsCnt, lawsCnt, optThms, t0, emitOk) {
  return xacLetOkWith(
    e(xacErrOpts(opts, "verify", e, 1n, t0)),
    leanDir(xacMktempDir("xa_ver_lean"))(),
    (() => {
      const tmpLean = xacPathJoin(leanDir, "verify.lean");
      const pr = xacPruneVerifyFile(workSrc, libs, leanDir, "lean_input");
      const exGen = (
        al_truthy(head(pr))
          ? sysExec([leanBin, "--file", tail(pr), "--out", tmpLean, "--stats"], "")
          : [1n, "", tail(pr)]
      );
      const rcGen = nth(0n, exGen);
      const outGen = nth(1n, exGen);
      const errGen = nth(2n, exGen);
      if (((!(rcGen === 0n)) || (!al_truthy(xacRegularFileP(tmpLean))))) {
        xacRmTempDir(leanDir);
        return xacErrOpts(
          opts,
          "verify",
          xacPickErrMsg(outGen, errGen, "alien-lean failed"),
          ((rcGen === 0n) ? 1n : xacNormRc(rcGen)),
          t0
        );
      } else {
        const leanTxt = readFile(tmpLean);
        const toks = xacLeanScanTokens(leanTxt);
        const thmNames = al_at(toks, 1n);
        const theorems = xacCountUserThms(thmNames, 0n);
        const specTheorems = xacCountSpecThms(thmNames, 0n);
        const lawTheorems = xacCountLawThms(thmNames, 0n);
        const specLawTheorems = xacCountSpecOrLawThms(thmNames, 0n);
        const forb = al_at(toks, 2n);
        const modName = al_at(toks, 3n);
        const leanLines = xacCountLines(leanTxt);
        if ((!(forb === null))) {
          xacRmTempDir(leanDir);
          return xacErrOpts(
            opts,
            "verify",
            ("Lean proof contains forbidden construct (" + head(forb) + "): sorry/admit/sorryAx/axiom/opaque/unsafe/implemented_by/extern/partial/native_decide are disallowed"),
            1n,
            t0
          );
        } else if ((specTheorems < contractsCnt)) {
          xacRmTempDir(leanDir);
          return xacErrOpts(
            opts,
            "verify",
            ("Lean proof count (" + al_str(specTheorems) + ") < declared contracts (" + al_str(contractsCnt) + ")"),
            1n,
            t0
          );
        } else if ((lawTheorems < lawsCnt)) {
          xacRmTempDir(leanDir);
          return xacErrOpts(
            opts,
            "verify",
            ("Lean law proof count (" + al_str(lawTheorems) + ") < declared laws (" + al_str(lawsCnt) + ")"),
            1n,
            t0
          );
        } else if ((specLawTheorems < (contractsCnt + lawsCnt))) {
          xacRmTempDir(leanDir);
          return xacErrOpts(
            opts,
            "verify",
            ("Lean spec+law proof count (" + al_str(specLawTheorems) + ") < declared contracts + laws (" + al_str((contractsCnt + lawsCnt)) + ")"),
            1n,
            t0
          );
        } else {
          if ((!(thmNames === null))) {
            const axCmds = xacBuildPrintAxiomsLoop(modName, thmNames, null);
            writeFile(tmpLean, (leanTxt + "\n" + axCmds));
          }
          const exK = sysExec([leanExe, tmpLean], "");
          const rcK = nth(0n, exK);
          const outK = nth(1n, exK);
          const errK = nth(2n, exK);
          xacRmTempDir(leanDir);
          if ((!(rcK === 0n))) {
            return xacErrOpts(
              opts,
              "verify",
              xacPickLeanErrMsg(outK, errK, "Lean 4 kernel verification failed"),
              xacNormRc(rcK),
              t0
            );
          } else {
            const btSorry = ("uses " + bytesByte(96n) + "sorry" + bytesByte(96n));
            const fullK = (outK + "\n" + errK);
            if ((al_truthy(xacStrContainsP(fullK, "sorryAx")) ||
              al_truthy(xacStrContainsP(fullK, "uses 'sorry'")) ||
              al_truthy(xacStrContainsP(fullK, btSorry)))) {
              return xacErrOpts(opts, "verify", "Lean 4 verification output references sorryAx/sorry", 1n, t0);
            } else if (al_truthy(xacHasLeanWarningP(fullK))) {
              return xacErrOpts(
                opts,
                "verify",
                xacPickLeanErrMsg(outK, errK, "Lean 4 verification emitted a warning"),
                1n,
                t0
              );
            } else {
              return xacLetOkWith(
                e(xacErrOpts(opts, "verify", e, 1n, t0)),
                (_ax(xacVerifyAxiomsOutput(fullK, modName, thmNames)))(),
                (
                  al_truthy(emitOk)
                    ? xacEmitVerifyOk(opts, fileP, workSrc, contractsCnt, theorems, optThms, leanLines, t0)
                    : 0n
                )
              );
            }
          }
        }
      }
    })()
  );
}

/** Project out proof laws, pure-compile with --caps none, and run Lean 4 kernel verification on a snapshot. */
/** @param {XacOpts} opts @param {string} compiler @param {string} leanBin @param {string} leanExe @param {string} source @param {XacStrset} libs @param {string} label @param {string} dir @param {bigint} contractsCnt @param {bigint} optThms @param {bigint} t0 @param {boolean} emitOk @caps (!io !fs !exec !try) @returns {bigint} */
function xacVerifyFile(opts, compiler, leanBin, leanExe, source, libs, label, dir, contractsCnt, optThms, t0, emitOk) {
  return xacLetOkWith(
    e(xacErrOpts(opts, "verify", e, 1n, t0)),
    (runtimeSource(xacVerifyRuntimeSource(source, dir)))(),
    (() => {
      const tmpBin = xacPathJoin(dir, "verify_bin");
      const optsPure = mapDel(mapPut(mapPut(opts, "caps", "none"), "file", head(runtimeSource)), "manifest");
      const _ = xacSafeUnlink(tmpBin);
      const ex = xacRunElfCompile(optsPure, compiler, tmpBin);
      const rc = head(ex);
      if (((!(rc === 0n)) || (!al_truthy(xacRegularFileP(tmpBin))))) {
        return xacErrOpts(
          opts,
          "verify",
          xacPickErrMsg(head(tail(ex)), nth(2n, ex), "pure compilation failed"),
          ((rc === 0n) ? 1n : xacNormRc(rc)),
          t0
        );
      } else {
        return xacVerifyLeanKernel(opts, label, leanBin, leanExe, source, libs, contractsCnt, tail(runtimeSource), optThms, t0, emitOk);
      }
    })()
  );
}

/** Snapshot input source, count contracts, and run --verify (certifying alien-opt + both optimized and original snapshots if --opt). */
/** @param {XacOpts} opts @param {string} selfDir @param {string} compiler @param {string} leanBin @param {string} leanExe @param {string} srcFile @param {XacStrset} libs @param {string} origLabel @param {string} dir @param {bigint} t0 @caps (!io !fs !exec !try) @returns {bigint} */
function xacVerifySnapshot(opts, selfDir, compiler, leanBin, leanExe, srcFile, libs, origLabel, dir, t0) {
  return xacLetOkWith(
    e(xacErrOpts(opts, "verify", e, 1n, t0)),
    srcBytes(xacTryReadFile(srcFile))(),
    (() => {
      const source = xacPathJoin(dir, "source.aln");
      const _ = writeFile(source, srcBytes);
      return xacLetOkWith(
        e(xacErrOpts(opts, "verify", e, 1n, t0)),
        contractsCnt(xacCountContractsFile(source))(),
        (
          ((opts.get("opt") ?? null) === null)
            ? xacVerifyFile(opts, compiler, leanBin, leanExe, source, libs, origLabel, dir, contractsCnt, 0n, t0, true)
            : xacLetOkWith(
              e(xacErrOpts(opts, "verify", e, 1n, t0)),
              (optInfo(xacRunOptForVerify(opts, selfDir, source)))(),
              (() => {
                const optPair = al_at(optInfo, 0n);
                const optRw = al_at(optInfo, 1n);
                return xacLetOkWith(
                  e(
                    (() => {
                      xacCleanupOptPair(optPair);
                      return xacErrOpts(opts, "verify", e, 1n, t0);
                    })()
                  ),
                  (optThms(xacVerifyOptCert(leanExe, head(optPair), selfDir, optRw)))(),
                  (() => {
                    const rc = xacVerifyFile(opts, compiler, leanBin, leanExe, tail(optPair), libs, origLabel, dir, contractsCnt, optThms, t0, null);
                    xacCleanupOptPair(optPair);
                    if ((rc === 0n)) {
                      return xacVerifyFile(opts, compiler, leanBin, leanExe, source, libs, origLabel, dir, contractsCnt, optThms, t0, true);
                    } else {
                      return rc;
                    }
                  })()
                );
              })()
            )
        )
      );
    })()
  );
}

/** Run alien-opt for --verify-native --opt and independently prove equivalence via alien-verify --equiv-orig. */
/** @param {XacOpts} opts @param {string} selfDir @param {string} verifyBin @param {string} srcPath @caps (!io !fs !exec !try) @returns {XacResult<unknown>} */
function xacRunOptForVerifyNative(opts, selfDir, verifyBin, srcPath) {
  if ((!((opts.get("opt-laws") ?? null) === null))) {
    return cons(
      null,
      "--verify-native --opt does not allow --opt-laws (custom uncertified rewrite laws are disallowed)"
    );
  } else {
    return xacLetOk(
      (optBin(xacResolveOptBin(opts, selfDir)))(tmpDir(xacMktempDir("xa_cli_optn"))),
      (() => {
        const tmpOpt = xacPathJoin(tmpDir, "opt.aln");
        const snapOpt = xacPathJoin(tmpDir, "opt_snap.aln");
        const wantStats = (opts.get("opt-stats") ?? null);
        const cmd = [optBin, "--file", srcPath, "--out", tmpOpt, "--stats", "--equiv-orig"];
        const ex = sysExec(cmd, "");
        const rc = nth(0n, ex);
        const out = nth(1n, ex);
        const err = nth(2n, ex);
        if (((!(rc === 0n)) || (!al_truthy(xacRegularFileP(tmpOpt))) || al_truthy(xacSymlinkP(tmpOpt)))) {
          xacRmTempDir(tmpDir);
          if (((opts.get("json") ?? null) === null)) {
            xacForwardIo(out, err);
          }
          return cons(
            null,
            (
              al_truthy((opts.get("json") ?? null))
                ? xacPickErrMsg(out, err, "alien-opt proof-carrying optimization failed")
                : "alien-opt proof-carrying optimization failed"
            )
          );
        } else {
          const _snap = writeFile(snapOpt, readFile(tmpOpt));
          const _unlk = xacSafeUnlink(tmpOpt);
          const combined = (out + "\n" + err);
          const rw = xacExtractStatUintLast(combined, "rewritten=");
          const vf = xacExtractStatUintLast(combined, "verified=");
          if (((rw === null) || (vf === null) || (!(rw === vf)))) {
            xacRmTempDir(tmpDir);
            return cons(
              null,
              ("alien-opt rewrite verification failed (rewritten=" + ((rw === null) ? "missing" : al_str(rw)) + ", verified=" + ((vf === null) ? "missing" : al_str(vf)) + ")")
            );
          } else {
            const exEq = sysExec([verifyBin, "--equiv-orig", srcPath, "--file", snapOpt, "--stats"], "");
            const rcEq = nth(0n, exEq);
            const outEq = nth(1n, exEq);
            const errEq = nth(2n, exEq);
            const combEq = (outEq + "\n" + errEq);
            const eqRw = xacExtractStatUintLast(combEq, "rewritten=");
            const eqCerts = xacExtractStatUintLast(combEq, "kernel_certs=");
            if (((!(rcEq === 0n)) || (eqRw === null) || (eqCerts === null))) {
              xacRmTempDir(tmpDir);
              return cons(null, xacPickErrMsg(outEq, errEq, "alien-verify optimizer equivalence proof failed"));
            } else if ((!(rw === eqRw))) {
              xacRmTempDir(tmpDir);
              return cons(
                null,
                ("alien-opt rewrite count mismatch (opt reported rewritten=" + al_str(rw) + ", verifier observed rewritten=" + al_str(eqRw) + ")")
              );
            } else if (((eqRw > 0n) && (eqCerts === 0n))) {
              xacRmTempDir(tmpDir);
              return cons(null, "alien-verify optimizer equivalence produced 0 kernel certificates for rewritten defuns");
            } else {
              if ((al_truthy(wantStats) && ((opts.get("json") ?? null) === null))) {
                xacWriteStdout(out);
                xacWriteStderr(err);
              }
              return cons(true, [cons(tmpDir, snapOpt), eqRw, eqCerts]);
            }
          }
        }
      })()
    );
  }
}

/** Fingerprint the verified source with SHA-256 and print the --verify-native success report in JSON or text format. */
/** @param {XacOpts} opts @param {string} path @param {string} source @param {bigint} contracts @param {bigint} specs @param {bigint} laws @param {bigint} vcs @param {bigint} certs @param {bigint} optRw @param {bigint} optCerts @param {bigint} t0 @caps (!io !fs !exec) @returns {bigint} */
function xacEmitVerifyNativeOk(opts, path, source, contracts, specs, laws, vcs, certs, optRw, optCerts, t0) {
  const hashLine = xacMacroDigest(readFile(source));
  const ms = xacFormatMs((sysTimeNs() - t0));
  if ((al_len(hashLine) < 64n)) {
    return xacErrOpts(opts, "verify-native", "could not fingerprint checked source", 1n, t0);
  } else {
    const digest = al_sub(hashLine, 0n, 64n);
    if (al_truthy((opts.get("json") ?? null))) {
      print(
        bytesConcat(
          [
            "{\"ok\":true,\"stage\":\"verify-native\",\"backend\":\"native\",\"file\":",
            xacJsonStr(path),
            ",\"source_sha256\":",
            xacJsonStr(digest),
            ",\"optimized_contracts_checked\":",
            (al_truthy((opts.get("opt") ?? null)) ? "true" : "false"),
            ",\"pure\":true,\"caps\":\"none\",\"contracts\":",
            al_str(contracts),
            ",\"specs\":",
            al_str(specs),
            ",\"laws\":",
            al_str(laws),
            ",\"vcs\":",
            al_str(vcs),
            ",\"kernel_certs\":",
            al_str(certs),
            ((optRw > 0n) ? (",\"opt_rewrites_verified\":" + al_str(optRw)) : ""),
            (
              al_truthy((opts.get("opt") ?? null))
                ? (",\"opt_equiv_verified\":true,\"opt_equiv_certs\":" + al_str(optCerts))
                : ""
            ),
            ",\"ms\":",
            ms,
            "}"
          ]
        )
      );
    } else {
      print(("[VERIFIED-NATIVE] " + path + " (SHA-256 " + digest + ")" + ": pure --caps none OK, native kernel exit=0" + ", contracts=" + al_str(contracts) + ", specs=" + al_str(specs) + ", laws=" + al_str(laws) + ", vcs=" + al_str(vcs) + ", kernel_certs=" + al_str(certs) + ((optRw > 0n) ? (", opt_verified=" + al_str(optRw)) : "") + (al_truthy((opts.get("opt") ?? null)) ? (", opt_equiv_certs=" + al_str(optCerts)) : "") + " in " + ms + " ms"));
    }
    return 0n;
  }
}

/** Pure-compile projected runtime source with --caps none and invoke alien-verify on the module-helper-pruned source, checking spec/law/VC/cert counts. */
/** @param {XacOpts} opts @param {string} compiler @param {string} verifyBin @param {string} source @param {XacStrset} libs @param {string} label @param {string} dir @param {bigint} contractsCnt @param {bigint} lawsCnt @param {bigint} optRw @param {bigint} optCerts @param {bigint} t0 @param {boolean} emitOk @caps (!io !fs !exec !try) @returns {bigint} */
function xacVerifyNativeFile(opts, compiler, verifyBin, source, libs, label, dir, contractsCnt, lawsCnt, optRw, optCerts, t0, emitOk) {
  return xacLetOkWith(
    e(xacErrOpts(opts, "verify-native", e, 1n, t0)),
    (runtimeSource(xacVerifyRuntimeSource(source, dir)))(),
    (() => {
      const tmpBin = xacPathJoin(dir, "verify_native_bin");
      const optsPure = mapDel(mapPut(mapPut(opts, "caps", "none"), "file", head(runtimeSource)), "manifest");
      const _ = xacSafeUnlink(tmpBin);
      const ex = xacRunElfCompile(optsPure, compiler, tmpBin);
      const rc = head(ex);
      if (((!(rc === 0n)) || (!al_truthy(xacRegularFileP(tmpBin))))) {
        return xacErrOpts(
          opts,
          "verify-native",
          xacPickErrMsg(head(tail(ex)), nth(2n, ex), "pure compilation failed"),
          ((rc === 0n) ? 1n : xacNormRc(rc)),
          t0
        );
      } else {
        const pr = xacPruneVerifyFile(source, libs, dir, "native_input");
        const exV = (
          al_truthy(head(pr))
            ? sysExec([verifyBin, "--file", tail(pr), "--stats"], "")
            : [1n, "", tail(pr)]
        );
        const rcV = nth(0n, exV);
        const outV = nth(1n, exV);
        const errV = nth(2n, exV);
        if ((!(rcV === 0n))) {
          return xacErrOpts(
            opts,
            "verify-native",
            xacPickErrMsg(outV, errV, "alien-verify failed"),
            xacNormRc(rcV),
            t0
          );
        } else {
          const combined = (outV + "\n" + errV);
          const specs = xacExtractStatUint(combined, "specs=");
          const laws = xacExtractStatUint(combined, "laws=");
          const vcs = xacExtractStatUint(combined, "vcs=");
          const certs = xacExtractStatUint(combined, "kernel_certs=");
          if (((specs === null) || (laws === null) || (vcs === null) || (certs === null))) {
            return xacErrOpts(opts, "verify-native", "alien-verify did not emit verifiable stats", 1n, t0);
          } else if ((specs < contractsCnt)) {
            return xacErrOpts(
              opts,
              "verify-native",
              ("native verifier spec count (" + al_str(specs) + ") < declared contracts (" + al_str(contractsCnt) + ")"),
              1n,
              t0
            );
          } else if ((laws < lawsCnt)) {
            return xacErrOpts(
              opts,
              "verify-native",
              ("native verifier law count (" + al_str(laws) + ") < declared laws (" + al_str(lawsCnt) + ")"),
              1n,
              t0
            );
          } else if (al_truthy(emitOk)) {
            return xacEmitVerifyNativeOk(opts, label, source, contractsCnt, specs, laws, vcs, certs, optRw, optCerts, t0);
          } else {
            return 0n;
          }
        }
      }
    })()
  );
}

/** Snapshot input source, count specs/laws, and run native certification (verifying both optimized and original when --opt is set). */
/** @param {XacOpts} opts @param {string} selfDir @param {string} compiler @param {string} verifyBin @param {string} srcFile @param {XacStrset} libs @param {string} origLabel @param {string} dir @param {bigint} t0 @caps (!io !fs !exec !try) @returns {bigint} */
function xacVerifyNativeSnapshot(opts, selfDir, compiler, verifyBin, srcFile, libs, origLabel, dir, t0) {
  return xacLetOkWith(
    e(xacErrOpts(opts, "verify-native", e, 1n, t0)),
    srcBytes(xacTryReadFile(srcFile))(),
    (() => {
      const source = xacPathJoin(dir, "source.aln");
      const _ = writeFile(source, srcBytes);
      return xacLetOkWith(
        e(xacErrOpts(opts, "verify-native", e, 1n, t0)),
        counts(xacCountNativeSpecsAndLawsFile(source))(),
        (() => {
          const contractsCnt = head(counts);
          const lawsCnt = tail(counts);
          if (((opts.get("opt") ?? null) === null)) {
            return xacVerifyNativeFile(opts, compiler, verifyBin, source, libs, origLabel, dir, contractsCnt, lawsCnt, 0n, 0n, t0, true);
          } else {
            return xacLetOkWith(
              e(xacErrOpts(opts, "verify-native", e, 1n, t0)),
              (optInfo(xacRunOptForVerifyNative(opts, selfDir, verifyBin, source)))(),
              (() => {
                const optPair = al_at(optInfo, 0n);
                const optRw = al_at(optInfo, 1n);
                const optCerts = al_at(optInfo, 2n);
                const rc = xacVerifyNativeFile(opts, compiler, verifyBin, tail(optPair), libs, origLabel, dir, contractsCnt, lawsCnt, optRw, optCerts, t0, null);
                xacCleanupOptPair(optPair);
                if ((rc === 0n)) {
                  return xacVerifyNativeFile(opts, compiler, verifyBin, source, libs, origLabel, dir, contractsCnt, lawsCnt, optRw, optCerts, t0, true);
                } else {
                  return rc;
                }
              })()
            );
          }
        })()
      );
    })()
  );
}

/** Whitelist option keys permitted alongside --verify-native. */
/** @param {string} k @returns {boolean} */
function xacVerifyNativeAllowedKeyP(k) {
  return (
    al_equal(k, "lean-out-flag") ||
    (
      al_equal(k, "verify-native") ||
      (
        al_equal(k, "verify") ||
        (
          al_equal(k, "native") ||
          (
            al_equal(k, "file") ||
            (
              al_equal(k, "orig-file") ||
              (
                al_equal(k, "caps") ||
                (
                  al_equal(k, "opt") ||
                  (
                    al_equal(k, "opt-bin") ||
                    (
                      al_equal(k, "opt-stats") ||
                      (
                        al_equal(k, "verify-bin") ||
                        (
                          al_equal(k, "compiler") ||
                          (
                            al_equal(k, "lib-dir") ||
                            (
                              al_equal(k, "no-macro-cache") ||
                              (
                                al_equal(k, "json") ||
                                (al_equal(k, "o2") || (al_equal(k, "o1-set") || al_equal(k, "strict-types")))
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

/** Find the first active CLI option key incompatible with --verify-native. */
/** @param {XacStrlist} ks @param {XacOpts} opts @returns {unknown} */
function xacVerifyNativeBadKey(ks, opts) {
  return xacFindBadOptKey(ks, opts, xacVerifyNativeAllowedKeyP);
}

/** Validate that --verify-native is not combined with disallowed laws, manifests, capabilities, or flags. */
/** @param {XacOpts} opts @returns {unknown} */
function xacVerifyNativeConflictErr(opts) {
  if (al_truthy((opts.get("no-typecheck") ?? null))) {
    return "--verify-native cannot be combined with --no-typecheck: closed-world and refinement proofs assume a typechecked program";
  } else if (al_truthy((opts.get("opt-laws") ?? null))) {
    return "--verify-native requires built-in optimizer laws";
  } else if ((!((opts.get("manifest") ?? null) === null))) {
    return "--verify-native does not support --aln-manifest (use --file <path>)";
  } else if (((!((opts.get("caps") ?? null) === null)) && (!(al_equal((opts.get("caps") ?? null), "none"))))) {
    return "--verify-native requires --caps none (or omit --caps)";
  } else if ((((opts.get("opt") ?? null) === null) &&
    ((!((opts.get("opt-bin") ?? null) === null)) || al_truthy((opts.get("opt-stats") ?? null))))) {
    return "--verify-native: --opt-bin and --opt-stats require --opt";
  } else {
    const badk = xacVerifyNativeBadKey(mapKeys(opts), opts);
    if ((badk === null)) {
      return null;
    } else {
      return ("--verify-native cannot be combined with " + xacFlagForKey(opts, badk));
    }
  }
}

/** Handle --verify-native / --verify --native: bundle imports, expand macros, resolve tools, and verify in a temp dir. */
/** @param {XacOpts} opts @param {string} selfDir @param {bigint} t0 @caps (!io !fs !exec !try) @returns {bigint} */
function xacDoVerifyNative(opts, selfDir, t0) {
  const fileP = (opts.get("file") ?? null);
  const confErr = xacVerifyNativeConflictErr(opts);
  if ((!(confErr === null))) {
    return xacErrOpts(opts, "verify-native", confErr, 1n, t0);
  } else if ((fileP === null)) {
    return xacErrOpts(opts, "verify-native", "--verify-native requires --file <path>", 1n, t0);
  } else if ((!al_truthy(xacRegularFileP(fileP)))) {
    return xacErrOpts(opts, "verify-native", ("input file not found: " + fileP), 1n, t0);
  } else {
    return xacLetTagged(
      e(xacErrOpts(opts, "verify-native", e, 1n, t0)),
      sym("bundled"),
      workSrc0,
      bpair,
      xacPrepareBundledFile(opts, fileP, selfDir),
      xacLetTagged(
        e(
          (() => {
            xacCleanupBundle(bpair);
            return xacErrOpts(opts, "verify-native", e, 1n, t0);
          })()
        ),
        sym("expanded"),
        workSrc,
        mpair,
        xacMaybeExpandMacros(opts, selfDir, workSrc0, bpair),
        xacLetOkWith(
          e(
            (() => {
              xacCleanupMac(mpair);
              xacCleanupBundle(bpair);
              return xacErrOpts(opts, "verify-native", e, 1n, t0);
            })()
          ),
          (compiler(xacResolveCompiler(opts, selfDir)))(
            verifyBin(xacResolveVerifyBin(opts, selfDir)),
            td(xacMktempDir("xa_verify_nat"))
          ),
          (() => {
            const rc = xacVerifyNativeSnapshot(opts, selfDir, compiler, verifyBin, workSrc, xacVerifyLibMods(workSrc0, bpair), xacOrigLabel(opts, "file"), td, t0);
            xacRmTempDir(td);
            xacCleanupMac(mpair);
            xacCleanupBundle(bpair);
            return rc;
          })()
        )
      )
    );
  }
}

/** Handle --verify: route --native to alien-verify, otherwise validate flags, locate Lean 4, and run full Lean kernel verification. */
/** @param {XacOpts} opts @param {string} selfDir @param {bigint} t0 @caps (!io !fs !exec !try) @returns {bigint} */
function xacDoVerify(opts, selfDir, t0) {
  if (al_truthy((opts.get("native") ?? null))) {
    return xacDoVerifyNative(opts, selfDir, t0);
  } else {
    const fileP = (opts.get("file") ?? null);
    if (al_truthy((opts.get("no-typecheck") ?? null))) {
      return xacErrOpts(
        opts,
        "verify",
        "--verify cannot be combined with --no-typecheck: closed-world and refinement proofs assume a typechecked program",
        1n,
        t0
      );
    } else if ((!((opts.get("manifest") ?? null) === null))) {
      return xacErrOpts(opts, "verify", "--verify does not support --aln-manifest (use --file <path>)", 1n, t0);
    } else if ((fileP === null)) {
      return xacErrOpts(opts, "verify", "--verify requires --file <path>", 1n, t0);
    } else if ((!al_truthy(xacRegularFileP(fileP)))) {
      return xacErrOpts(opts, "verify", ("input file not found: " + fileP), 1n, t0);
    } else if (al_truthy(xacNonX64TargetP(opts))) {
      return xacErrOpts(
        opts,
        "verify",
        ("--verify does not support --target " + (opts.get("target") ?? null)),
        1n,
        t0
      );
    } else if ((!((opts.get("xao-cache") ?? null) === null))) {
      return xacErrOpts(opts, "verify", "--verify does not support --xao-cache", 1n, t0);
    } else if (((!((opts.get("caps") ?? null) === null)) && (!(al_equal((opts.get("caps") ?? null), "none"))))) {
      return xacErrOpts(opts, "verify", "--verify requires --caps none (or omit --caps)", 1n, t0);
    } else if (al_truthy((opts.get("opt-laws") ?? null))) {
      return xacErrOpts(opts, "verify", "--verify requires built-in optimizer laws", 1n, t0);
    } else {
      return xacLetTagged(
        e(xacErrOpts(opts, "verify", e, 1n, t0)),
        sym("bundled"),
        workSrc0,
        bpair,
        xacPrepareBundledFile(opts, fileP, selfDir),
        xacLetTagged(
          e(
            (() => {
              xacCleanupBundle(bpair);
              return xacErrOpts(opts, "verify", e, 1n, t0);
            })()
          ),
          sym("expanded"),
          workSrc,
          mpair,
          xacMaybeExpandMacros(opts, selfDir, workSrc0, bpair),
          xacLetOkWith(
            e(
              (() => {
                xacCleanupMac(mpair);
                xacCleanupBundle(bpair);
                return xacErrOpts(opts, "verify", e, 1n, t0);
              })()
            ),
            (compiler(xacResolveCompiler(opts, selfDir)))(leanBin(xacResolveLeanBin(opts, selfDir))),
            (() => {
              const leanExe = xacProbeLeanExe();
              if ((leanExe === null)) {
                xacCleanupMac(mpair);
                xacCleanupBundle(bpair);
                return xacErrOpts(opts, "verify", "Lean 4 binary not found on PATH or $HOME/.local/lean4/bin/lean", 1n, t0);
              } else {
                return xacLetOkWith(
                  e(
                    (() => {
                      xacCleanupMac(mpair);
                      xacCleanupBundle(bpair);
                      return xacErrOpts(opts, "verify", e, 1n, t0);
                    })()
                  ),
                  td(xacMktempDir("xa_verify"))(),
                  (() => {
                    const rc = xacVerifySnapshot(opts, selfDir, compiler, leanBin, leanExe, workSrc, xacVerifyLibMods(workSrc0, bpair), xacOrigLabel(opts, "file"), td, t0);
                    xacRmTempDir(td);
                    xacCleanupMac(mpair);
                    xacCleanupBundle(bpair);
                    return rc;
                  })()
                );
              }
            })()
          )
        )
      );
    }
  }
}

/** Return the 16 MiB cap enforced when snapshotting non-regular stream inputs (pipes, FIFOs, /dev/fd). */
/** @returns {bigint} */
function xacInputCap() {
  return 16777216n;
}

/** Check whether a string is a 1..9-digit ASCII decimal file descriptor number. */
/** @param {string} s @returns {boolean} */
function xacAllDigitsP(s) {
  return ((al_len(s) > 0n) ? ((al_len(s) <= 9n) ? xacAllDigitsLoop(s, 0n, al_len(s)) : null) : null);
}

/** Tail-recursively verify every byte in a string is an ASCII digit ('0'..'9'). */
/** @param {string} s @param {bigint} i @param {bigint} n @returns {boolean} */
function xacAllDigitsLoop(s, i, n) {
  if ((i >= n)) {
    return true;
  } else if (((al_at(s, i) >= 48n) && (al_at(s, i) <= 57n))) {
    return xacAllDigitsLoop(s, al_wrap((i + 1n)), n);
  } else {
    return null;
  }
}

/** Test whether string s starts with literal prefix pfx. */
/** @param {string} s @param {string} pfx @returns {boolean} */
function xacHasPrefixP(s, pfx) {
  return (al_bool((al_len(s) >= al_len(pfx))) && al_equal(al_sub(s, 0n, al_len(pfx)), pfx));
}

/** Return (fd-or-nil . stat-or-nil) for p so callers can reuse the sys-stat tuple on ordinary regular files. */
// local
/** @param {string} p @caps (!fs-ro !try) @returns {[unknown, unknown]} */
function xacStreamFdWithStat(p) {
  if (al_equal(p, "/dev/stdin")) {
    return cons("0", null);
  } else if ((al_truthy(xacHasPrefixP(p, "/dev/fd/")) && al_truthy(xacAllDigitsP(al_sub(p, 8n, al_len(p)))))) {
    return cons(al_sub(p, 8n, al_len(p)), null);
  } else if ((al_truthy(xacHasPrefixP(p, "/proc/self/fd/")) &&
    al_truthy(xacAllDigitsP(al_sub(p, 14n, al_len(p)))))) {
    return cons(al_sub(p, 14n, al_len(p)), null);
  } else {
    const st = xacTryStat(p);
    if (((!(st === null)) &&
      (!(al_truthy(nth(3n, st)))) &&
      al_truthy((() => {
        const ty = (nth(2n, st) & 61440n);
        return (al_bool((ty === 4096n)) || (al_bool((ty === 8192n)) || al_bool((ty === 49152n))));
      })()))) {
      return cons("", st);
    } else {
      return cons(null, st);
    }
  }
}

/**
 * fd paths are read through /proc/<our pid>/fd/N (the child sees its own fds
 * on /dev/fd), everything is capped with head -c.
 */
/** @param {string} p @param {string} fdn @caps !exec @returns {XacResult<string>} */
function xacReadStream(p, fdn) {
  const cap = xacInputCap();
  const script = (
    (al_len(fdn) > 0n)
      ? "exec /usr/bin/head -c \"$1\" \"/proc/$PPID/fd/$2\""
      : "exec /usr/bin/head -c \"$1\" -- \"$2\""
  );
  const ex = sysExec(
    ["/bin/sh", "-c", script, "_", al_str(al_wrap((cap + 1n))), ((al_len(fdn) > 0n) ? fdn : p)],
    ""
  );
  const out = nth(1n, ex);
  if ((!(nth(0n, ex) === 0n))) {
    return cons(null, ("cannot read input " + p + ": " + xacTrim(nth(2n, ex))));
  } else if ((al_len(out) > cap)) {
    return cons(null, ("input " + p + " exceeds " + al_str(cap) + " byte limit"));
  } else {
    return cons(true, out);
  }
}

/**
 * -> (ok . #(opts tmpdir file-st)) | (nil . (msg . tmpdir))
 * Snapshot any non-regular stream inputs referenced by the listed CLI option keys into private temp files,
 * returning any cached stat tuple for ordinary --file paths separately so opts stays pure CLI flags.
 */
/** @param {XacStrlist} keys @param {XacOpts} opts @param {unknown} td @caps (!fs !exec !try) @returns {XacResult<unknown>} */
function xacMatKeys(keys, opts, td) {
  return xacMatKeysSeen(keys, opts, td, new Map(), null);
}

/**
 * seen: map from normalized stream key to snapshot path so each distinct stream is read once
 * and shared by every option that names it (a pipe cannot be read twice).
 */
/** @param {XacStrlist} keys @param {XacOpts} opts @param {unknown} td @param {XacStrmap} seen @param {unknown} fileSt @caps (!fs !exec !try) @returns {XacResult<unknown>} */
function xacMatKeysSeen(keys, opts, td, seen, fileSt) {
  if ((keys === null)) {
    return cons(true, [opts, td, fileSt]);
  } else {
    const k = head(keys);
    const p = (opts.get(k) ?? null);
    const sres = (
      ((!(p === null)) && stringp(p) && (al_len(p) > 0n))
        ? xacStreamFdWithStat(p)
        : cons(null, null)
    );
    const fdn = head(sres);
    const st = tail(sres);
    if ((fdn === null)) {
      const fst1 = ((al_equal(k, "file") && (!(st === null))) ? st : fileSt);
      return xacMatKeysSeen(tail(keys), opts, td, seen, fst1);
    } else if (seen.has(xacSeenKey(p, fdn))) {
      return xacMatKeysSeen(tail(keys), xacMatNote(k, p, mapPut(opts, k, (seen.get(xacSeenKey(p, fdn)) ?? null))), td, seen, fileSt);
    } else {
      return xacLetOkWith(
        e(cons(null, cons(e, td))),
        (bytes(xacReadStream(p, fdn)))(dir(((td === null) ? xacMktempDir("xa_cli_in") : cons(true, td)))),
        (() => {
          const dest = xacPathJoin(dir, (k + ".in"));
          const w = xaTry(
            (() => {
              return bytesWriteFile(bytes, dest, 384n);
            })
          );
          if (al_eq(al_at(w, 0n), sym("ok"))) {
            return xacMatKeysSeen(tail(keys), xacMatNote(k, p, mapPut(opts, k, dest)), dir, mapPut(seen, xacSeenKey(p, fdn), dest), fileSt);
          } else {
            return cons(null, cons(("cannot snapshot input " + p), dir));
          }
        })()
      );
    }
  }
}

/**
 * Remember the path the user typed (snapshot paths are temp files).
 * Normalize a stream path or numeric fd into a deduplication key so pipes are never read twice.
 */
/** @param {string} p @param {string} fdn @returns {string} */
function xacSeenKey(p, fdn) {
  if ((al_len(fdn) > 0n)) {
    return ("fd:" + fdn);
  } else {
    return p;
  }
}

/** Record the original user-supplied path under 'orig-<key>' before replacing it with a temp snapshot path. */
/** @param {string} k @param {string} p @param {XacOpts} opts @returns {XacOpts} */
function xacMatNote(k, p, opts) {
  return mapPut(opts, ("orig-" + k), p);
}

/** Return the user's original path label for an option key, falling back to its current value. */
/** @param {XacOpts} opts @param {string} k @returns {unknown} */
function xacOrigLabel(opts, k) {
  return al_map_get_or(opts, ("orig-" + k), (opts.get(k) ?? null));
}

