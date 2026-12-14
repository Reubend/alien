// [Alien pure view (js) | 101 fns, 0 structs | 0 effectful]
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
function al_mod(a, b) { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/**
 * Scans a string slice for any ASCII uppercase byte (`A`–`Z`) so frontend and macro scanners can skip
 * `string-downcase` on already-lowercase identifiers.
 */
function xaStrHasUpperP(s, i, n) {
  if ((i >= n)) {
    return null;
  } else {
    const c = al_at(s, i);
    if (((c >= 65n) && (c <= 90n))) {
      return true;
    } else {
      return xaStrHasUpperP(s, al_wrap((i + 1n)), n);
    }
  }
}

/**
 * Records any `__xm_`, `__pl_`, or `__th_` symbol (case-insensitively) into the used-name AVL set so
 * macro gensyms never collide with user identifiers.
 */
function xaMacUsedSym(item, names) {
  const raw = al_str(item);
  const n = al_len(raw);
  if (((n >= 5n) && (al_at(raw, 0n) === 95n) && (al_at(raw, 1n) === 95n) && (al_at(raw, 4n) === 95n))) {
    const name = stringDowncase(raw);
    const pfx = al_sub(name, 0n, 5n);
    if ((al_equal(pfx, "__xm_") || al_equal(pfx, "__pl_") || al_equal(pfx, "__th_"))) {
      return xaAvlPut(name, true, names);
    } else {
      return names;
    }
  } else {
    return names;
  }
}

/** Inner list-walking step of `xa-mac-used-names` that checks the 5-char `__*_` prefix inline before calling `xa-mac-used-sym`. */
function xaMacUsedList(xs, rest, names) {
  if (pairp(xs)) {
    const hd = head(xs);
    const tl = tail(xs);
    if (symbolp(hd)) {
      const raw = al_str(hd);
      if (((al_len(raw) >= 5n) &&
        (al_at(raw, 0n) === 95n) &&
        (al_at(raw, 1n) === 95n) &&
        (al_at(raw, 4n) === 95n))) {
        return xaMacUsedList(tl, rest, xaMacUsedSym(hd, names));
      } else {
        return xaMacUsedList(tl, rest, names);
      }
    } else if (pairp(hd)) {
      return xaMacUsedList(tl, cons(hd, rest), names);
    } else {
      return xaMacUsedList(tl, rest, names);
    }
  } else if (symbolp(xs)) {
    const raw = al_str(xs);
    if (((al_len(raw) >= 5n) &&
      (al_at(raw, 0n) === 95n) &&
      (al_at(raw, 1n) === 95n) &&
      (al_at(raw, 4n) === 95n))) {
      return xaMacUsedNames(rest, xaMacUsedSym(xs, names));
    } else {
      return xaMacUsedNames(rest, names);
    }
  } else {
    return xaMacUsedNames(rest, names);
  }
}

/** Explicit-stack scan recording existing `__xm_`/`__pl_`/`__th_` user symbols so macro gensyms never collide. */
function xaMacUsedNames(stk, names) {
  if ((stk === null)) {
    return names;
  } else {
    const item = head(stk);
    const rest = tail(stk);
    if (pairp(item)) {
      return xaMacUsedList(item, rest, names);
    } else if (symbolp(item)) {
      const raw = al_str(item);
      if (((al_len(raw) >= 5n) &&
        (al_at(raw, 0n) === 95n) &&
        (al_at(raw, 1n) === 95n) &&
        (al_at(raw, 4n) === 95n))) {
        return xaMacUsedNames(rest, xaMacUsedSym(item, names));
      } else {
        return xaMacUsedNames(rest, names);
      }
    } else {
      return xaMacUsedNames(rest, names);
    }
  }
}

/** Generates a hygienic macro symbol with the requested prefix, realizing a lazy used-name set on first gensym. */
function xaMacGensymPfx(pfx, gid) {
  const u0 = tail(gid);
  const used = ((pairp(u0) && al_eq(head(u0), sym("lazy"))) ? xaMacUsedNames(tail(u0), null) : u0);
  const name = (pfx + al_str(head(gid)));
  const next = cons((head(gid) + 1n), used);
  if (al_truthy(xaAvlGet(name, used))) {
    return xaMacGensymPfx(pfx, next);
  } else {
    return cons(stringToSymbol(name), next);
  }
}

/** Generates a fresh `__xm_<n>` hygienic macro temporary symbol. */
function xaMacGensym(gid) {
  return xaMacGensymPfx("__xm_", gid);
}

/** Checks whether a `let`/`let*` binding list contains any typed `((x T) init)` binder needing desugaring. */
function xaMacBndsTypedP(bnds) {
  if ((pairp(bnds) === null)) {
    return null;
  } else if ((pairp(head(bnds)) && pairp(head(head(bnds))))) {
    return true;
  } else {
    return xaMacBndsTypedP(tail(bnds));
  }
}

/** Extracts the variable symbol from a plain `(x init)` or typed `((x T) init)` binding entry. */
function xaMacBndVar(b) {
  const v = head(b);
  if (pairp(v)) {
    return head(v);
  } else {
    return v;
  }
}

/** Tests even list length to recognize `(map k1 v1 ...)` map-literal sugar. */
function xaMacEvenLenP(xs) {
  if ((xs === null)) {
    return true;
  } else if ((pairp(xs) === null)) {
    return null;
  } else if ((pairp(tail(xs)) === null)) {
    return null;
  } else {
    return xaMacEvenLenP(tail(tail(xs)));
  }
}

/** Desugars alternating key/value pairs from `(map ...)` into shadow-proof nested `(__xa_b_map-put ...)` calls. */
function xaMacBuildMapPut(kvs, acc) {
  if (((kvs === null) || (tail(kvs) === null))) {
    return acc;
  } else {
    return xaMacBuildMapPut(tail(tail(kvs)), [sym("__xa_b_map-put"), acc, head(kvs), head(tail(kvs))]);
  }
}

/**
 * Case-normalized fallback for `xa-mac-has-match-loop` that detects macro-expandable forms on mixed-case
 * or `_`-prefixed heads and resumes the worklist scan.
 */
function xaMacHasMatchStr(hn, args, rem) {
  if ((al_equal(hn, "match") ||
    al_equal(hn, "bind") ||
    al_equal(hn, "recv-match") ||
    al_equal(hn, "par-let") ||
    al_equal(hn, "future") ||
    al_equal(hn, "->>") ||
    al_equal(hn, "quasiquote") ||
    al_equal(hn, "unquote") ||
    al_equal(hn, "unquote-splicing"))) {
    return true;
  } else if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
    return xaMacHasMatchLoop(rem);
  } else if ((al_equal(hn, "map") && al_truthy(xaMacEvenLenP(args)))) {
    return true;
  } else if ((al_equal(hn, "let") || al_equal(hn, "let*"))) {
    if ((pairp(args) === null)) {
      return xaMacHasMatchLoop(rem);
    } else if (al_truthy(xaMacBndsTypedP(head(args)))) {
      return true;
    } else {
      return xaMacHasMatchLoop(xaFfiPushAny(tail(args), xaPushMcRhssSafe(head(args), rem)));
    }
  } else if (al_equal(hn, "mv-let")) {
    if ((pairp(args) === null)) {
      return xaMacHasMatchLoop(rem);
    } else {
      return xaMacHasMatchLoop(xaFfiPushAny(tail(args), rem));
    }
  } else if (al_equal(hn, "lambda")) {
    if ((pairp(args) === null)) {
      return xaMacHasMatchLoop(rem);
    } else {
      return xaMacHasMatchLoop(xaFfiPushAny(nth(4n, xaParseLambdaHdr(args)), rem));
    }
  } else if (al_equal(hn, "case")) {
    if ((pairp(args) === null)) {
      return xaMacHasMatchLoop(rem);
    } else {
      return xaMacHasMatchLoop(cons(head(args), xaRefScanPushCase(tail(args), rem)));
    }
  } else if (al_equal(hn, "cond")) {
    return xaMacHasMatchLoop(xaLeafCondPush(args, rem));
  } else if (al_equal(hn, "__xa_setq")) {
    if ((pairp(args) && pairp(tail(args)))) {
      return xaMacHasMatchLoop(cons(nth(1n, args), rem));
    } else {
      return xaMacHasMatchLoop(rem);
    }
  } else {
    return xaMacHasMatchLoop(xaFfiPushAny(args, rem));
  }
}

/** Fast-path scan detecting whether an AST contains sugar forms (`match`, `bind`, `->>`, quasiquote, typed `let`, etc.). */
function xaMacHasMatchLoop(stk) {
  if ((stk === null)) {
    return null;
  } else {
    const expr = head(stk);
    const rem = tail(stk);
    if ((pairp(expr) === null)) {
      return xaMacHasMatchLoop(rem);
    } else {
      const hd = head(expr);
      const args = tail(expr);
      if ((symbolp(hd) === null)) {
        return xaMacHasMatchLoop(xaFfiPushAny(expr, rem));
      } else if (al_truthy(xaStrIn(al_str(hd), "if-some", "when-some", "if-match", "when-match"))) {
        return true;
      } else {
        switch (hd) {
          case sym("match"):
          case sym("bind"):
          case sym("recv-match"):
          case sym("par-let"):
          case sym("future"):
          case sym("->>"):
          case sym("quasiquote"):
          case sym("unquote"):
          case sym("unquote-splicing"):
          {
            return true;
          }
          case sym("quote"):
          {
            return xaMacHasMatchLoop(rem);
          }
          case sym("map"):
          {
            if (al_truthy(xaMacEvenLenP(args))) {
              return true;
            } else {
              return xaMacHasMatchLoop(xaFfiPushAny(args, rem));
            }
          }
          case sym("let"):
          case sym("let*"):
          {
            if ((pairp(args) === null)) {
              return xaMacHasMatchLoop(rem);
            } else if (al_truthy(xaMacBndsTypedP(head(args)))) {
              return true;
            } else {
              return xaMacHasMatchLoop(xaFfiPushAny(tail(args), xaPushMcRhssSafe(head(args), rem)));
            }
          }
          case sym("mv-let"):
          {
            if ((pairp(args) === null)) {
              return xaMacHasMatchLoop(rem);
            } else {
              return xaMacHasMatchLoop(xaFfiPushAny(tail(args), rem));
            }
          }
          case sym("lambda"):
          {
            if ((pairp(args) === null)) {
              return xaMacHasMatchLoop(rem);
            } else {
              return xaMacHasMatchLoop(xaFfiPushAny(nth(4n, xaParseLambdaHdr(args)), rem));
            }
          }
          case sym("case"):
          {
            if ((pairp(args) === null)) {
              return xaMacHasMatchLoop(rem);
            } else {
              return xaMacHasMatchLoop(cons(head(args), xaRefScanPushCase(tail(args), rem)));
            }
          }
          case sym("cond"):
          {
            return xaMacHasMatchLoop(xaLeafCondPush(args, rem));
          }
          default:
          {
            const raw = al_str(hd);
            const n = al_len(raw);
            if (((n < 3n) || (n > 16n))) {
              return xaMacHasMatchLoop(xaFfiPushAny(args, rem));
            } else {
              switch (al_at(raw, 0n)) {
                case 95n:
                case 66n:
                case 67n:
                case 70n:
                case 76n:
                case 77n:
                case 80n:
                case 81n:
                case 82n:
                case 85n:
                {
                  return xaMacHasMatchStr(stringDowncase(raw), args, rem);
                }
                case 98n:
                case 99n:
                case 102n:
                case 108n:
                case 109n:
                case 112n:
                case 113n:
                case 114n:
                case 117n:
                {
                  if (al_truthy(xaStrHasUpperP(raw, 1n, n))) {
                    return xaMacHasMatchStr(stringDowncase(raw), args, rem);
                  } else {
                    return xaMacHasMatchLoop(xaFfiPushAny(args, rem));
                  }
                }
                default:
                {
                  return xaMacHasMatchLoop(xaFfiPushAny(args, rem));
                }
              }
            }
          }
        }
      }
    }
  }
}

/** Checks whether a `defun` signature tail begins with `-> <ret-type>` followed by body forms. */
function xaDefunHasRetP(rest) {
  return (
    pairp(rest) &&
    (
      symbolp(head(rest)) &&
      (al_equal(al_str(head(rest)), "->") && (pairp(tail(rest)) && pairp(tail(tail(rest)))))
    )
  );
}

/** Parses a `lambda` argument tail `(params [-> RetType] body...)` into `(rawps pnames hasret rawret body)`. */
function xaParseLambdaHdr(args) {
  if ((pairp(args) === null)) {
    return [null, null, null, null, null];
  } else {
    const rawps = head(args);
    const pnames = xaPureParamNames(rawps, null);
    const rest = tail(args);
    const hasret = xaDefunHasRetP(rest);
    const rawret = (al_truthy(hasret) ? nth(1n, rest) : null);
    const body = (al_truthy(hasret) ? tail(tail(rest)) : rest);
    return [rawps, pnames, hasret, rawret, body];
  }
}

/** Tests whether a datum is a `!`-prefixed annotation symbol (capability or uniqueness). */
function xaSymBangP(x) {
  return (
    symbolp(x)
      ? (() => {
        const s = al_str(x);
        return (al_bool((al_len(s) > 0n)) && al_equal(al_at(s, 0n), 33n));
      })()
      : null
  );
}

/** Separates an optional `!cap` or `(!c1 !c2)` capability annotation from a `defun` body. */
function xaDefunSplitCap(rest) {
  if ((pairp(rest) && pairp(tail(rest)))) {
    const c0 = head(rest);
    if (al_truthy(xaSymBangP(c0))) {
      return [true, c0, tail(rest)];
    } else if ((pairp(c0) && al_truthy(xaSymBangP(head(c0))))) {
      return [true, c0, tail(rest)];
    } else {
      return [null, null, rest];
    }
  } else {
    return [null, null, rest];
  }
}

/** Parses a `defun` tail after its parameter list into `(has-ret raw-ret has-cap raw-cap body)`. */
function xaSplitDefunSig(rest) {
  const hasret = xaDefunHasRetP(rest);
  const rawret = (al_truthy(hasret) ? nth(1n, rest) : null);
  const afterret = (al_truthy(hasret) ? tail(tail(rest)) : rest);
  const cr = xaDefunSplitCap(afterret);
  return [hasret, rawret, head(cr), nth(1n, cr), nth(2n, cr)];
}

/**
 * Names a refinement predicate head (`(= result 1)`, `(and ...)`): the vocabulary that tells a refinement
 * apart from a nested type argument in a 2-element return spec.
 */
function xaRetPredHeadSymP(hd) {
  return (
    symbolp(hd)
      ? (
        (!(hd === null))
          ? xaStrIn(
            stringDowncase(al_str(hd)),
            "=",
            "<",
            ">",
            "<=",
            ">=",
            "fx=",
            "fx<",
            "fx>",
            "fx<=",
            "fx>=",
            "f64=",
            "f64<",
            "f64>",
            "and",
            "or",
            "not",
            "eq",
            "equal",
            "null",
            "pairp",
            "vecp",
            "pvecp",
            "mapp",
            "numberp",
            "stringp",
            "symbolp",
            "futurep"
          )
          : null
      )
      : null
  );
}

/**
 * Tests whether `hd` names a declared parameterized user type (a generic struct, ADT, or type alias) in the
 * caller's declaration context `ctx`: `(tbl stbl isstypes)` for the scanner's type table, `(env env)` for
 * module and template rewriting, `(ta sdmap tamap)` for the alias pass, or `nil` (no user types known).
 * The reader folds symbol case, so only the declarations can tell `(Box i64)` from a predicate call.
 */
function xaRetUserTypeHeadP(hd, ctx) {
  if (((ctx === null) || (hd === null) || (symbolp(hd) === null))) {
    return null;
  } else {
    const nm = stringDowncase(al_str(hd));
    const k = head(ctx);
    if (al_eq(k, sym("tbl"))) {
      const td = xaLookupTdeclInfo(nm, nth(1n, ctx), nth(2n, ctx));
      return (al_bool((!(td === null))) && (numberp(nth(1n, td)) && al_bool((nth(1n, td) > 0n))));
    } else if (al_eq(k, sym("env"))) {
      const ar = xaModTypeArity(hd, nth(1n, ctx));
      return (numberp(ar) && al_bool((ar > 0n)));
    } else if (al_eq(k, sym("ta"))) {
      const sh = xaAvlGet(nm, nth(1n, ctx));
      const ah = xaAvlGet(nm, nth(2n, ctx));
      return (
        (al_bool((!(sh === null))) && (numberp(tail(sh)) && al_bool((tail(sh) > 0n)))) ||
        (
          al_bool((!(ah === null))) &&
          (pairp(tail(ah)) && (numberp(nth(0n, tail(ah))) && al_bool((nth(0n, tail(ah)) > 0n))))
        )
      );
    } else {
      return null;
    }
  }
}

/** Recognizes the shape of a closed union form `(or T1 T2 ...)`: a proper list with at least two arguments. */
function xaRetOrUnionShapeP(p0) {
  return (
    pairp(p0)
      ? (
        symbolp(head(p0))
          ? (
            (!(head(p0) === null))
              ? (
                al_equal(stringDowncase(al_str(head(p0))), "or")
                  ? (al_truthy(xaAsmProperListP(p0)) ? al_bool((xaListLen(tail(p0)) >= 2n)) : null)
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
 * Explicit-stack check that every pending `(or ...)` argument reads as a type rather than as a predicate call: a bare
 * symbol (`i64`), a quoted symbol literal (`'get`), the nullable `nil` member, a builtin container application, an
 * application of a user type declared in `ctx` (see `xa-ret-user-type-head-p`), or a nested closed union, whose own
 * arguments are pushed in turn.
 */
function xaRetOrTypeArgsLoop(stk, ctx) {
  if ((stk === null)) {
    return true;
  } else {
    const a = head(stk);
    const rem = tail(stk);
    if (((a === null) || symbolp(a))) {
      return xaRetOrTypeArgsLoop(rem, ctx);
    } else if ((pairp(a) === null)) {
      return null;
    } else if ((symbolp(head(a)) === null)) {
      return null;
    } else if (al_truthy(xaRetOrUnionShapeP(a))) {
      return xaRetOrTypeArgsLoop(xaFfiPushAny(tail(a), rem), ctx);
    } else if (al_truthy(xaSymTypeQuoteP(a))) {
      return xaRetOrTypeArgsLoop(rem, ctx);
    } else if (al_truthy(xaRetPredHeadSymP(head(a)))) {
      return null;
    } else if ((al_truthy(xaRetUserTypeHeadP(head(a), ctx)) ||
      al_truthy(xaStrIn(
        stringDowncase(al_str(head(a))),
        "list",
        "vec",
        "pvec",
        "!vec",
        "map",
        "!map",
        "pair",
        "tuple",
        "fn",
        "?",
        "pid",
        "future",
        "slice",
        "i64-vec",
        "f64-vec",
        "f32-vec",
        "i32-vec",
        "u8-vec",
        "!i64-vec",
        "!f64-vec",
        "!f32-vec",
        "!i32-vec",
        "!u8-vec",
        "record",
        "!record"
      )))) {
      return xaRetOrTypeArgsLoop(rem, ctx);
    } else {
      return null;
    }
  }
}

/**
 * Recognizes a closed union TYPE argument `(or T1 T2 ...)` (nested unions and `nil` members included), so the `or`
 * refinement head never swallows the element type of `-> (<container> (or ...))`.
 */
function xaRetOrTypeUnionP(p0, ctx) {
  return (al_truthy(xaRetOrUnionShapeP(p0)) ? xaRetOrTypeArgsLoop(tail(p0), ctx) : null);
}

/**
 * Tests whether a 2-element return spec's second item starts with a known refinement predicate head,
 * distinguishing `(list (= x 999))` refinements from nested type arguments like `(list (or i64 str))` and
 * `(list (or (Box i64) str))` (whose user type `ctx` declares; see `xa-ret-user-type-head-p`).
 */
function xaRetPredHeadCtxP(p0, ctx) {
  return (
    pairp(p0)
      ? (al_truthy(xaRetPredHeadSymP(head(p0))) ? al_bool((xaRetOrTypeUnionP(p0, ctx) === null)) : null)
      : null
  );
}

/** Context-free `xa-ret-pred-head-ctx-p`, for callers that know no user type declarations. */
function xaRetPredHeadP(p0) {
  return xaRetPredHeadCtxP(p0, null);
}

/**
 * Splits a return refinement `(T (pred result ...))` under optional local `tpset` while leaving generic return types intact.
 * A quoted datum is a singleton type, never a predicate: split, `(Port 'foo)` dropped `Port`'s refinement for an
 * always-true `'foo`, and `(i64 'foo)` compiled while every `lambda` return of that shape was rejected.
 */
function xaSplitRetRefinementTp(rawret, stbl, isstypes, tpset) {
  if ((pairp(rawret) &&
    al_truthy(xaAsmProperListP(rawret)) &&
    pairp(tail(rawret)) &&
    (tail(tail(rawret)) === null))) {
    const t0 = head(rawret);
    const p0 = nth(1n, rawret);
    const resIsTp = (al_bool((!(tpset === null))) && al_bool((!(xaSbHasP("result", tpset) === null))));
    const mentRes = ((resIsTp === null) ? xaRetMentionsResultP(p0) : null);
    if (((pairp(p0) === null) || al_truthy(xaSymTypeQuoteP(p0)))) {
      return cons(rawret, null);
    } else if (symbolp(t0)) {
      const ts = stringDowncase(al_str(t0));
      if ((al_truthy(xaXifLenvecRetP(rawret)) ||
        al_equal(ts, "values") ||
        al_equal(ts, "fn") ||
        al_equal(ts, "struct") ||
        al_equal(ts, "?") ||
        al_equal(ts, "tuple") ||
        al_equal(ts, "record") ||
        al_equal(ts, "!record"))) {
        return cons(rawret, null);
      } else {
        const td = xaLookupTdeclInfo(ts, stbl, isstypes);
        if (((!(td === null)) && (nth(1n, td) > 0n))) {
          if ((al_equal(nth(1n, td), 1n) &&
            (mentRes === null) &&
            al_truthy(xaIsTypeExprLoop([cons(p0, true)], stbl, isstypes, tpset, true, true)))) {
            return cons(rawret, null);
          } else if (al_truthy(mentRes)) {
            return cons(t0, p0);
          } else {
            return cons(rawret, null);
          }
        } else if ((al_equal(ts, "list") ||
          al_equal(ts, "vec") ||
          al_equal(ts, "pvec") ||
          al_equal(ts, "!vec") ||
          al_equal(ts, "future") ||
          al_equal(ts, "pid"))) {
          if ((al_truthy(mentRes) || al_truthy(xaRetPredHeadCtxP(p0, [sym("tbl"), stbl, isstypes])))) {
            return cons(t0, p0);
          } else {
            return cons(rawret, null);
          }
        } else {
          return cons(t0, p0);
        }
      }
    } else {
      return cons(t0, p0);
    }
  } else {
    return cons(rawret, null);
  }
}

/** Splits a return refinement `(T (pred result ...))` while leaving generic return types like `(list T)` intact. */
function xaSplitRetRefinementIn(rawret, stbl, isstypes) {
  return xaSplitRetRefinementTp(rawret, stbl, isstypes, null);
}

/**
 * Whitelist of valid capability annotation names (`io`, `fs-ro`, `fs-rw`, `fs`, `net`, `exec`, `actors`,
 * `jit`, `try`, `dyn`, `ffi`).
 */
function xaCapNameValidP(low) {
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
                (
                  al_equal(low, "jit") ||
                  (al_equal(low, "try") || (al_equal(low, "dyn") || al_equal(low, "ffi")))
                )
              )
            )
          )
        )
      )
    )
  );
}

/** Formats a list of capability symbols into `(!c1 !c2)` syntax for diagnostics and metadata. */
function xaFmtCapListLoop(xs, acc) {
  if ((xs === null)) {
    return (acc + ")");
  } else {
    const sep = (al_equal(al_len(acc), 1n) ? "" : " ");
    return xaFmtCapListLoop(tail(xs), (acc + (sep + al_str(head(xs)))));
  }
}

/** Validates one `!cap` or declared `!e` effect variable annotation against `effset`, returning `('cap . low)` or `('evar . low)`. */
function xaParseOneCapIn(sym_2, effset) {
  if ((symbolp(sym_2) === null)) {
    throw new Error(("Unknown capability annotation: " + al_str(sym_2)));
  } else {
    const raw = al_str(sym_2);
    if (((al_len(raw) < 2n) || (!(al_equal(al_at(raw, 0n), 33n))))) {
      throw new Error(("Unknown capability annotation: " + raw));
    } else {
      const low = stringDowncase(al_sub(raw, 1n, al_len(raw)));
      if (al_equal(low, "pure")) {
        throw new Error("Capability error: functions are pure by default; !pure is removed");
      } else if (al_truthy(xaCapNameValidP(low))) {
        return cons(sym("cap"), low);
      } else if (((!(effset === null)) && al_truthy(xaSbHasP(low, effset)))) {
        return cons(sym("evar"), low);
      } else {
        throw new Error(("Unknown capability annotation: " + raw));
      }
    }
  }
}

/** Validates a list of `!cap`/`!e` capability annotations against `effset`, partitioning them into `(caps evars)`. */
function xaParseCapListIn(xs, effset, caps, evs) {
  if ((xs === null)) {
    return [reverse(caps), reverse(evs)];
  } else if ((pairp(xs) === null)) {
    throw new Error("Unknown capability annotation: invalid capability list");
  } else {
    const pr = xaParseOneCapIn(head(xs), effset);
    if (al_eq(head(pr), sym("evar"))) {
      return xaParseCapListIn(tail(xs), effset, caps, cons(tail(pr), evs));
    } else {
      return xaParseCapListIn(tail(xs), effset, cons(tail(pr), caps), evs);
    }
  }
}

/** Parses a `defun` capability annotation allowing declared effect variables in `effset`, returning `(list (cons caps rawstr) evars)`. */
function xaParseFnCapSpecIn(c0, effset) {
  if (symbolp(c0)) {
    const pr = xaParseOneCapIn(c0, effset);
    if (al_eq(head(pr), sym("evar"))) {
      return [cons(null, al_str(c0)), [tail(pr)]];
    } else {
      return [cons([tail(pr)], al_str(c0)), null];
    }
  } else if (pairp(c0)) {
    const res = xaParseCapListIn(c0, effset, null, null);
    const caps = nth(0n, res);
    const evs = nth(1n, res);
    if (((caps === null) && (evs === null))) {
      throw new Error("Unknown capability annotation: empty capability list");
    } else {
      return [cons(caps, xaFmtCapListLoop(c0, "(")), evs];
    }
  } else {
    throw new Error("Unknown capability annotation: invalid capability spec");
  }
}

/** Peels leading `requires`, `ensures`, and `decreases` contract clauses off a function body. */
function xaSplitDefunContracts(body, reqs, enss, decs) {
  if ((pairp(body) && pairp(tail(body)))) {
    const form = head(body);
    if ((pairp(form) && symbolp(head(form)))) {
      const hn = stringDowncase(al_str(head(form)));
      if (al_equal(hn, "requires")) {
        return xaSplitDefunContracts(tail(body), xaAppendFast(reqs, tail(form)), enss, decs);
      } else if (al_equal(hn, "ensures")) {
        return xaSplitDefunContracts(tail(body), reqs, xaAppendFast(enss, tail(form)), decs);
      } else if (al_equal(hn, "decreases")) {
        return xaSplitDefunContracts(tail(body), reqs, enss, xaAppendFast(decs, tail(form)));
      } else {
        return [reqs, enss, decs, body];
      }
    } else {
      return [reqs, enss, decs, body];
    }
  } else {
    return [reqs, enss, decs, body];
  }
}

/** Wraps a return expression in runtime `ensures` checks triggering `__xa_contract_fail` on failure. */
function xaWrapEnsuresLoop(revs, fname, acc) {
  if ((revs === null)) {
    return acc;
  } else {
    const msg = ("Contract violation: ensures in " + fname);
    const nacc = [sym("if"), head(revs), acc, [sym("__xa_contract_fail"), msg]];
    return xaWrapEnsuresLoop(tail(revs), fname, nacc);
  }
}

/** Wraps a function body in runtime `requires` precondition checks triggering `__xa_contract_fail`. */
function xaWrapRequiresLoop(revs, fname, acc) {
  if ((revs === null)) {
    return acc;
  } else {
    const msg = ("Contract violation: requires in " + fname);
    const nacc = [sym("if"), head(revs), acc, [sym("__xa_contract_fail"), msg]];
    return xaWrapRequiresLoop(tail(revs), fname, nacc);
  }
}

/** Wraps a function body in runtime non-negativity checks for `decreases` termination measures. */
function xaWrapDecreasesLoop(revs, fname, acc) {
  if ((revs === null)) {
    return acc;
  } else {
    const msg = ("Contract violation: decreases < 0 in " + fname);
    const nacc = [
      sym("if"),
      [sym("__xa_contract_nonnegative"), head(revs), 0n],
      acc,
      [sym("__xa_contract_fail"), msg]
    ];
    return xaWrapDecreasesLoop(tail(revs), fname, nacc);
  }
}

/** Generates `(result __xa_cr1 ... __xa_cr<N-1>)` binder names for multi-value `ensures` contract checks. */
function xaContractResultNames(n, idx, acc) {
  if ((idx >= n)) {
    return reverse(acc);
  } else {
    return xaContractResultNames(n, al_wrap((idx + 1n)), cons(((idx === 0n) ? sym("result") : stringToSymbol(("__xa_cr" + al_str(idx)))), acc));
  }
}

/**
 * Emits a persistent vector update through the builtin closure, never the FBIP updater.
 * The predicate and nonempty guard make the same-element update total on valid input.
 * A `strbuf` has no `-ref`/`-set` pair and stays appendable when empty, so it is always cloned into a fresh builder
 * from a `strbuf-to-str` snapshot taken through the builtin closure (never the consuming FBIP `strbuf-to-str`).
 */
function xaCcCopyVec(v, base) {
  if (al_equal(base, "strbuf")) {
    return [
      sym("if"),
      [sym("__xa_b_strbufp"), v],
      [
        sym("__xa_b_strbuf-push-str!"),
        [sym("__xa_b_strbuf-new"), 0n],
        [sym("__xa_b_funcall"), sym("__xa_b_strbuf-to-str"), v]
      ],
      v
    ];
  } else {
    const pred = stringToSymbol(("__xa_b_" + (base + "p")));
    const lenop = stringToSymbol(("__xa_b_" + (base + "-len")));
    const refop = stringToSymbol(("__xa_b_" + (base + "-ref")));
    const setop = stringToSymbol(("__xa_b_" + (base + "-set")));
    const idx = (al_equal(base, "vec") ? [sym("if"), [sym("__xa_b_fx>"), [lenop, v], 1n], 1n, 0n] : 0n);
    return [
      sym("if"),
      [sym("and"), [pred, v], [sym("__xa_b_fx>"), [lenop, v], 0n]],
      [sym("__xa_b_funcall"), setop, v, idx, [refop, v, idx]],
      v
    ];
  }
}

/**
 * Copy the body input, leaving the original handle in scope for `ensures`. Persistent insertion and
 * deletion of a fresh identity key give the body a new HAMT header; its older shared nodes are not FBIP-owned.
 */
function xaCcCopyMap(v) {
  const key = sym("__xa_cc_key");
  return [
    sym("if"),
    [sym("__xa_b_mapp"), v],
    [
      sym("let"),
      [[key, [sym("lambda"), null, null]]],
      [sym("__xa_b_map-del"), [sym("__xa_b_funcall"), sym("__xa_b_map-put"), v, key, null], key]
    ],
    v
  ];
}

/** Recognizes a contract snapshot wrapper tag `(cc-copy <param-sym>)` carrying the original parameter symbol. */
function xaCcCopyTagP(tag) {
  return (
    pairp(tag) &&
    (al_eq(head(tag), sym("cc-copy")) && (pairp(tail(tag)) && symbolp(nth(1n, tag))))
  );
}

/**
 * Recognizes a contract wrapper's shared read `(__xa_uniq nil <param> cc-borrow)` of a `!T` parameter
 * (xa-cc-copy-bind, xa-cc-shared-binds). A `!T` cast of it is a non-copying rebind of the very object an `ensures`
 * reads after the body, so neither the type-annotation strip nor AIR lowering lets that rebind update it in place.
 */
function xaCcBorrowReadP(e) {
  return (
    pairp(e) &&
    (
      al_eq(head(e), sym("__xa_uniq")) &&
      (
        pairp(tail(e)) &&
        (
          al_bool((nth(1n, e) === null)) &&
          (
            pairp(tail(tail(e))) &&
            (
              symbolp(nth(2n, e)) &&
              (
                pairp(tail(tail(tail(e)))) &&
                (al_eq(nth(3n, e), sym("cc-borrow")) && al_bool((tail(tail(tail(tail(e)))) === null)))
              )
            )
          )
        )
      )
    )
  );
}

/** Unions two parameter-provenance string lists without duplicates. */
function xaCcPsetUnion(a, b) {
  if ((a === null)) {
    return b;
  } else if ((b === null)) {
    return a;
  } else if (al_truthy(xaAirDualStrMemP(head(a), b))) {
    return xaCcPsetUnion(tail(a), b);
  } else {
    return xaCcPsetUnion(tail(a), cons(head(a), b));
  }
}

/** Initializes provenance env mapping each `!T` parameter name to `(name)` and non-unique params to `nil`. */
function xaCcMutInitEnv(params, pu, env) {
  if ((params === null)) {
    return env;
  } else {
    const nm = al_str(head(params));
    const u = (pairp(pu) ? head(pu) : null);
    const rpu = (pairp(pu) ? tail(pu) : null);
    return xaCcMutInitEnv(tail(params), rpu, xaAvlPut(nm, (al_truthy(u) ? [nm] : null), env));
  }
}

/** Shadows a list of local binder symbols in provenance `env` by mapping each to `nil`. */
function xaCcMutShadowSyms(syms, env) {
  if ((syms === null)) {
    return env;
  } else {
    return xaCcMutShadowSyms(tail(syms), xaAvlPut(al_str(head(syms)), null, env));
  }
}

/** Marks parameter provenances for every argument passed to a callee's `!T` parameter slot. */
function xaCcMutMarkCall(pvals, pu, mut) {
  if (((pvals === null) || (pu === null))) {
    return mut;
  } else {
    const mut1 = (stringp(head(pu)) ? xaStrListToAvl(head(pvals), mut) : mut);
    return xaCcMutMarkCall(tail(pvals), tail(pu), mut1);
  }
}

/** Evaluates a sequence of forms in the contract mutation-provenance scan, forwarding only the final provenance. */
function xaCcMutSeq(forms, env, mut, kstk, state) {
  if ((forms === null)) {
    return xaCcMutCont(null, mut, kstk, state);
  } else if ((tail(forms) === null)) {
    return xaCcMutEval(head(forms), env, mut, kstk, state);
  } else {
    return xaCcMutEval(head(forms), env, mut, cons([sym("seq"), tail(forms), env], kstk), state);
  }
}

/** Starts parallel `let` provenance evaluation, binding all evaluated RHS provenances before scanning `body`. */
function xaCcMutEvalLet(bnds, body, oenv, cenv, mut, kstk, state) {
  if ((bnds === null)) {
    return xaCcMutSeq(body, cenv, mut, kstk, state);
  } else {
    const b0 = head(bnds);
    if (((pairp(b0) === null) || (pairp(tail(b0)) === null))) {
      return xaCcMutEvalLet(tail(bnds), body, oenv, cenv, mut, kstk, state);
    } else {
      return xaCcMutEval(nth(1n, b0), oenv, mut, cons([sym("let-bnd"), al_str(xaMacBndVar(b0)), tail(bnds), body, oenv, cenv], kstk), state);
    }
  }
}

/** Starts sequential `let*` provenance evaluation, extending `cenv` after each binding RHS. */
function xaCcMutEvalLetstar(bnds, body, cenv, mut, kstk, state) {
  if ((bnds === null)) {
    return xaCcMutSeq(body, cenv, mut, kstk, state);
  } else {
    const b0 = head(bnds);
    if (((pairp(b0) === null) || (pairp(tail(b0)) === null))) {
      return xaCcMutEvalLetstar(tail(bnds), body, cenv, mut, kstk, state);
    } else {
      return xaCcMutEval(nth(1n, b0), cenv, mut, cons([sym("letstar-bnd"), al_str(xaMacBndVar(b0)), tail(bnds), body, cenv], kstk), state);
    }
  }
}

/** Evaluates `cond` clauses in the mutation-provenance scan, unioning all arm provenances. */
function xaCcMutEvalCond(cls, env, acc, mut, kstk, state) {
  if ((cls === null)) {
    return xaCcMutCont(acc, mut, kstk, state);
  } else {
    const cl = head(cls);
    if ((pairp(cl) === null)) {
      return xaCcMutEvalCond(tail(cls), env, acc, mut, kstk, state);
    } else {
      return xaCcMutEval(head(cl), env, mut, cons([sym("cond-tst"), cl, tail(cls), env, acc], kstk), state);
    }
  }
}

/** Evaluates `case` clauses in the mutation-provenance scan, unioning all arm provenances. */
function xaCcMutEvalCase(cls, env, acc, mut, kstk, state) {
  if ((cls === null)) {
    return xaCcMutCont(acc, mut, kstk, state);
  } else {
    const cl = head(cls);
    if (((pairp(cl) === null) || (pairp(tail(cl)) === null))) {
      return xaCcMutEvalCase(tail(cls), env, acc, mut, kstk, state);
    } else {
      return xaCcMutSeq(tail(cl), env, mut, cons([sym("case-cl"), tail(cls), env, acc], kstk), state);
    }
  }
}

/** Evaluates `or` operands left-to-right in the mutation-provenance scan, unioning their provenances. */
function xaCcMutEvalOr(args, env, acc, mut, kstk, state) {
  if ((args === null)) {
    return xaCcMutCont(acc, mut, kstk, state);
  } else {
    return xaCcMutEval(head(args), env, mut, cons([sym("or-arg"), tail(args), env, acc], kstk), state);
  }
}

/**
 * Applies callee `!T` parameter and FBIP updater mutation effects once all call arguments are evaluated. The updated
 * container of an in-place SIMD/beam builtin (xa-uq-ro-upd-idx) counts as mutated like a `put`/`*-set` target.
 */
function xaCcMutFinishCall(hn, pvals, env, mut, kstk, state) {
  const isBi = xaBiAliasP(hn);
  const bhn = (al_truthy(isBi) ? xaBiName(hn) : hn);
  const funs = nth(0n, state);
  if (((isBi === null) && (!(xaSbHasP(hn, env) === null)))) {
    return xaCcMutCont(null, mut, kstk, state);
  } else {
    const frec = (
      al_truthy(isBi)
        ? null
        : (() => {
          const fh0 = xaSbGetVal(hn, funs);
          if ((fh0 === null)) {
            return xaSbGetVal(stringDowncase(hn), funs);
          } else {
            return fh0;
          }
        })()
    );
    if ((!(frec === null))) {
      const utbl = nth(1n, state);
      const uhit = xaUqUtblGet(hn, utbl);
      const pu = (((uhit === null) || (tail(uhit) === null)) ? null : head(tail(uhit)));
      const mut1 = xaCcMutMarkCall(pvals, pu, mut);
      return xaCcMutCont(null, mut1, kstk, state);
    } else {
      const argc = xaListLen(pvals);
      const tidx0 = xaUqUpdTargetIdx(bhn, argc);
      const tidx = ((tidx0 >= 0n) ? tidx0 : xaUqRoUpdIdx(bhn, argc));
      if ((tidx >= 0n)) {
        const tp = nth(tidx, pvals);
        return xaCcMutCont(tp, xaStrListToAvl(tp, mut), kstk, state);
      } else if ((al_equal(bhn, "send") && al_equal(xaListLen(pvals), 2n))) {
        return xaCcMutCont(null, xaStrListToAvl(nth(1n, pvals), mut), kstk, state);
      } else {
        return xaCcMutCont(null, mut, kstk, state);
      }
    }
  }
}

/** Explicit-stack provenance evaluator tracking which `!T` parameters reach an FBIP updater or `!T` callee slot. */
function xaCcMutEval(expr, env, mut, kstk, state) {
  if (((expr === null) || numberp(expr) || stringp(expr) || al_eq(expr, true))) {
    return xaCcMutCont(null, mut, kstk, state);
  } else if (symbolp(expr)) {
    return xaCcMutCont(xaSbGetVal(al_str(expr), env), mut, kstk, state);
  } else if ((pairp(expr) === null)) {
    return xaCcMutCont(null, mut, kstk, state);
  } else {
    const hd = head(expr);
    const args = tail(expr);
    if ((symbolp(hd) === null)) {
      return xaCcMutSeq(expr, env, mut, cons([sym("discard-nil")], kstk), state);
    } else {
      const hn = al_str(hd);
      if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit") || al_equal(hn, "function"))) {
        return xaCcMutCont(null, mut, kstk, state);
      } else if (al_equal(hn, "__xa_uniq")) {
        if (pairp(tail(args))) {
          return xaCcMutEval(nth(1n, args), env, mut, kstk, state);
        } else {
          return xaCcMutCont(null, mut, kstk, state);
        }
      } else if ((al_equal(hn, "progn") || al_equal(hn, "with-arena") || al_equal(hn, "and"))) {
        return xaCcMutSeq(args, env, mut, kstk, state);
      } else if (al_equal(hn, "or")) {
        return xaCcMutEvalOr(args, env, null, mut, kstk, state);
      } else if (al_equal(hn, "let")) {
        if (((pairp(args) === null) || (pairp(tail(args)) === null))) {
          return xaCcMutCont(null, mut, kstk, state);
        } else {
          return xaCcMutEvalLet(head(args), tail(args), env, env, mut, kstk, state);
        }
      } else if (al_equal(hn, "let*")) {
        if (((pairp(args) === null) || (pairp(tail(args)) === null))) {
          return xaCcMutCont(null, mut, kstk, state);
        } else {
          return xaCcMutEvalLetstar(head(args), tail(args), env, mut, kstk, state);
        }
      } else if (al_equal(hn, "mv-let")) {
        if (((pairp(args) === null) || (pairp(tail(args)) === null) || (pairp(tail(tail(args))) === null))) {
          return xaCcMutCont(null, mut, kstk, state);
        } else {
          return xaCcMutEval(nth(1n, args), env, mut, cons([sym("mvlet"), head(args), tail(tail(args)), env], kstk), state);
        }
      } else if (al_equal(hn, "lambda")) {
        if ((pairp(args) === null)) {
          return xaCcMutCont(null, mut, kstk, state);
        } else {
          const lh = xaParseLambdaHdr(args);
          const lenv = xaCcMutShadowSyms(nth(1n, lh), env);
          return xaCcMutSeq(nth(4n, lh), lenv, mut, cons([sym("discard-nil")], kstk), state);
        }
      } else if (al_equal(hn, "__xa_while")) {
        return xaCcMutSeq(args, env, mut, cons([sym("discard-nil")], kstk), state);
      } else if (al_equal(hn, "__xa_setq")) {
        if (pairp(tail(args))) {
          return xaCcMutEval(nth(1n, args), env, mut, kstk, state);
        } else {
          return xaCcMutCont(null, mut, kstk, state);
        }
      } else if (al_equal(hn, "if")) {
        const argc = xaListLen(args);
        if (((argc < 2n) || (argc > 3n))) {
          return xaCcMutSeq(args, env, mut, cons([sym("discard-nil")], kstk), state);
        } else {
          return xaCcMutEval(head(args), env, mut, cons(
            [sym("if-thn"), nth(1n, args), (al_equal(argc, 3n) ? nth(2n, args) : null), al_equal(argc, 3n), env],
            kstk
          ), state);
        }
      } else if (al_equal(hn, "cond")) {
        return xaCcMutEvalCond(args, env, null, mut, kstk, state);
      } else if (al_equal(hn, "case")) {
        if ((pairp(args) === null)) {
          return xaCcMutCont(null, mut, kstk, state);
        } else {
          return xaCcMutEval(head(args), env, mut, cons([sym("case-key"), tail(args), env], kstk), state);
        }
      } else if ((al_equal(hn, "catch-return") ||
        al_equal(hn, "return-val") ||
        al_equal(hn, "values") ||
        al_equal(hn, "__xa_par_run") ||
        al_equal(hn, "__xa_future") ||
        al_equal(hn, "__xa_par_vec") ||
        al_equal(hn, "__xa_par_ref"))) {
        return xaCcMutSeq(args, env, mut, cons([sym("discard-nil")], kstk), state);
      } else if ((args === null)) {
        return xaCcMutFinishCall(hn, null, env, mut, kstk, state);
      } else {
        return xaCcMutEval(head(args), env, mut, cons([sym("call-arg"), hn, null, tail(args), env], kstk), state);
      }
    }
  }
}

/** Continuation machine for `xa-cc-mut-eval`, returning `(provenance . mutated-param-set)` when `kstk` empties. */
function xaCcMutCont(pval, mut, kstk, state) {
  if ((kstk === null)) {
    return cons(pval, mut);
  } else {
    const fr = head(kstk);
    const rem = tail(kstk);
    const kind = head(fr);
    if (al_eq(kind, sym("seq"))) {
      return xaCcMutSeq(nth(1n, fr), nth(2n, fr), mut, rem, state);
    } else if (al_eq(kind, sym("discard-nil"))) {
      return xaCcMutCont(null, mut, rem, state);
    } else if (al_eq(kind, sym("let-bnd"))) {
      const nenv = xaAvlPut(nth(1n, fr), pval, nth(5n, fr));
      return xaCcMutEvalLet(nth(2n, fr), nth(3n, fr), nth(4n, fr), nenv, mut, rem, state);
    } else if (al_eq(kind, sym("letstar-bnd"))) {
      const nenv = xaAvlPut(nth(1n, fr), pval, nth(4n, fr));
      return xaCcMutEvalLetstar(nth(2n, fr), nth(3n, fr), nenv, mut, rem, state);
    } else if (al_eq(kind, sym("mvlet"))) {
      const nenv = xaCcMutShadowSyms(nth(1n, fr), nth(3n, fr));
      return xaCcMutSeq(nth(2n, fr), nenv, mut, rem, state);
    } else if (al_eq(kind, sym("if-thn"))) {
      return xaCcMutEval(nth(1n, fr), nth(4n, fr), mut, cons([sym("if-els"), nth(2n, fr), nth(3n, fr), nth(4n, fr)], rem), state);
    } else if (al_eq(kind, sym("if-els"))) {
      if (al_truthy(nth(2n, fr))) {
        return xaCcMutEval(nth(1n, fr), nth(3n, fr), mut, cons([sym("if-done"), pval], rem), state);
      } else {
        return xaCcMutCont(pval, mut, rem, state);
      }
    } else if (al_eq(kind, sym("if-done"))) {
      return xaCcMutCont(xaCcPsetUnion(nth(1n, fr), pval), mut, rem, state);
    } else if (al_eq(kind, sym("cond-tst"))) {
      const cl = nth(1n, fr);
      if (pairp(tail(cl))) {
        return xaCcMutSeq(tail(cl), nth(3n, fr), mut, cons([sym("cond-arm"), nth(2n, fr), nth(3n, fr), nth(4n, fr)], rem), state);
      } else {
        return xaCcMutEvalCond(nth(2n, fr), nth(3n, fr), xaCcPsetUnion(nth(4n, fr), pval), mut, rem, state);
      }
    } else if (al_eq(kind, sym("cond-arm"))) {
      return xaCcMutEvalCond(nth(1n, fr), nth(2n, fr), xaCcPsetUnion(nth(3n, fr), pval), mut, rem, state);
    } else if (al_eq(kind, sym("case-key"))) {
      return xaCcMutEvalCase(nth(1n, fr), nth(2n, fr), null, mut, rem, state);
    } else if (al_eq(kind, sym("case-cl"))) {
      return xaCcMutEvalCase(nth(1n, fr), nth(2n, fr), xaCcPsetUnion(nth(3n, fr), pval), mut, rem, state);
    } else if (al_eq(kind, sym("or-arg"))) {
      return xaCcMutEvalOr(nth(1n, fr), nth(2n, fr), xaCcPsetUnion(nth(3n, fr), pval), mut, rem, state);
    } else {
      const ndone = cons(pval, nth(2n, fr));
      const todo = nth(3n, fr);
      const env = nth(4n, fr);
      if ((todo === null)) {
        return xaCcMutFinishCall(nth(1n, fr), reverse(ndone), env, mut, rem, state);
      } else {
        return xaCcMutEval(head(todo), env, mut, cons([sym("call-arg"), nth(1n, fr), ndone, tail(todo), env], rem), state);
      }
    }
  }
}

/** Checks whether any unique parameter appearing free in `ensures` was consumed in the body. */
function xaCcAnyConsumedFreeP(params, pu, dead, free, uid) {
  if (((params === null) || (pu === null))) {
    return null;
  } else if ((al_truthy(head(pu)) &&
    al_truthy(xaUqDeadHasP(uid, dead)) &&
    al_truthy(xaSbHasP(al_str(head(params)), free)))) {
    return true;
  } else {
    return xaCcAnyConsumedFreeP(tail(params), tail(pu), dead, free, al_wrap((uid + 1n)));
  }
}

/**
 * Give the body a private input when it may mutate a handle, keeping the original alive for `ensures`.
 * Non-mutating moves only rebind ownership so pointer identity `(eq result p)` is preserved.
 */
function xaCcCopyBind(p, base, copyP) {
  const v = sym("__xa_cc_input");
  const borrow = [sym("__xa_uniq"), null, p, sym("cc-borrow")];
  const input = (
    al_truthy(copyP)
      ? [sym("let"), [[v, borrow]], (al_equal(base, "map") ? xaCcCopyMap(v) : xaCcCopyVec(v, base))]
      : borrow
  );
  return [p, [sym("__xa_uniq"), base, input, [sym("cc-copy"), p]]];
}

/**
 * Rebind postcondition inputs as shared. Even an update in a predicate must not mutate the original
 * handle or any HAMT nodes the body retained from it.
 */
function xaCcSharedBinds(copies, acc) {
  if ((copies === null)) {
    return reverse(acc);
  } else {
    const p = head(head(copies));
    return xaCcSharedBinds(tail(copies), cons([p, [sym("__xa_uniq"), null, p, sym("cc-borrow")]], acc));
  }
}

/**
 * Copies only array/map values that may be mutated in place; non-mutating moves and direct returns only rebind ownership.
 * Postconditions still see the entry value and run after the body, in their original order.
 */
function xaCcCopyBindsLoop(params, pu, dead, val, free, mut, uid, acc) {
  if (((params === null) || (pu === null))) {
    return reverse(acc);
  } else {
    const p = head(params);
    const base = head(pu);
    const ps = al_str(p);
    const consumed = xaUqDeadHasP(uid, dead);
    const returned = (pairp(val) && (al_eq(head(val), sym("uvar")) && al_equal(uid, nth(2n, val))));
    const copyP = al_bool((!(xaSbHasP(ps, mut) === null)));
    const next = (
      (al_truthy(base) &&
        (al_truthy(consumed) || al_truthy(returned)) &&
        al_truthy(xaSbHasP(ps, free)))
        ? cons(xaCcCopyBind(p, base, copyP), acc)
        : acc
    );
    return xaCcCopyBindsLoop(tail(params), tail(pu), dead, val, free, mut, al_wrap((uid + 1n)), next);
  }
}

/**
 * Reuse the affine checker (including lexical shadowing and callee ownership) to detect moves and
 * potential in-place mutations in the body.
 */
function xaCcCopyBinds(fname, params, pu0, enss, body, results, state) {
  const pu = xaBorUniqOnly(pu0);
  return xaCcCopyBindsU(fname, params, pu, enss, body, results, state);
}

/**
 * Worker of `xa-cc-copy-binds` over the owned (`!T`) slots only: a `&` borrow parameter is never mutated by its
 * callee, so a postcondition reading it needs no pre-state copy.
 */
function xaCcCopyBindsU(fname, params, pu, enss, body, results, state) {
  if ((pu === null)) {
    return null;
  } else {
    const pset = xaO2UniqParamNames(params, pu, null);
    const bnd = xaSymSetAddList(results, null);
    const free = head(xaFreeVarsLoop(xaPushExprsWith(bnd, null, enss), pset, null, null));
    if ((xaCcAnyFreeP(params, pu, free) === null)) {
      return null;
    } else {
      const bp = xaUqBindParams(params, pu, null, 1n);
      const env = [head(bp), 0n, 0n, 0n];
      const r = xaUqEvalSeq(
        body,
        env,
        cons(null, null),
        tail(bp),
        null,
        [nth(0n, state), nth(1n, state), nth(2n, state), fname, nth(3n, state)]
      );
      const dead = nth(1n, r);
      const mut = (
        al_truthy(xaCcAnyConsumedFreeP(params, pu, dead, free, 1n))
          ? tail(xaCcMutSeq(body, xaCcMutInitEnv(params, pu, null), null, null, state))
          : null
      );
      return xaCcCopyBindsLoop(params, pu, dead, head(r), free, mut, 1n, null);
    }
  }
}

/** Skip the ownership walk when no unique parameter appears free in a postcondition. */
function xaCcAnyFreeP(params, pu, free) {
  if (((params === null) || (pu === null))) {
    return null;
  } else if ((al_truthy(head(pu)) && al_truthy(xaSbHasP(al_str(head(params)), free)))) {
    return true;
  } else {
    return xaCcAnyFreeP(tail(params), tail(pu), free);
  }
}

/** Lower runtime checks without moving postcondition evaluation across the body, guards, or earlier clauses. */
function xaWrapContractsMvUq(fname, reqs, enss, decs, body, retcnt, copies, runiq) {
  const body1 = (
    (enss === null)
      ? body
      : (() => {
        const bexpr0 = ((tail(body) === null) ? head(body) : cons(sym("let"), cons(null, body)));
        const ncap = ((retcnt > 8n) ? 8n : retcnt);
        const results = ((ncap <= 1n) ? null : xaContractResultNames(ncap, 0n, null));
        const input = ((copies === null) ? bexpr0 : [sym("let"), copies, bexpr0]);
        const bexpr = (((ncap <= 1n) && (!(runiq === null))) ? [sym("__xa_uniq"), runiq, input] : input);
        const retExpr = ((ncap <= 1n) ? sym("result") : cons(sym("values"), results));
        const checks0 = xaWrapEnsuresLoop(reverse(enss), fname, retExpr);
        const checks = ((copies === null) ? checks0 : [sym("let"), xaCcSharedBinds(copies, null), checks0]);
        if ((ncap <= 1n)) {
          return [[sym("let"), [[sym("result"), bexpr]], checks]];
        } else {
          return [[sym("mv-let"), results, bexpr, checks]];
        }
      })()
  );
  const body2 = (
    (decs === null)
      ? body1
      : (() => {
        const inner1 = ((tail(body1) === null) ? head(body1) : cons(sym("let"), cons(null, body1)));
        return [xaWrapDecreasesLoop(reverse(decs), fname, inner1)];
      })()
  );
  if ((reqs === null)) {
    return body2;
  } else {
    const inner2 = ((tail(body2) === null) ? head(body2) : cons(sym("let"), cons(null, body2)));
    return [xaWrapRequiresLoop(reverse(reqs), fname, inner2)];
  }
}

/** Checks whether any typed parameter default expression contains macro/sugar forms needing expansion. */
function xaMacParamsNeedP(ps) {
  if ((ps === null)) {
    return null;
  } else {
    const p = head(ps);
    if ((pairp(p) && pairp(tail(p)) && pairp(tail(tail(p))))) {
      if (al_truthy(xaMacHasMatchLoop([nth(2n, p)]))) {
        return true;
      } else {
        return xaMacParamsNeedP(tail(ps));
      }
    } else {
      return xaMacParamsNeedP(tail(ps));
    }
  }
}

/** Checks whether a compound return-type or refinement expression contains sugar forms needing expansion. */
function xaMacRetNeedsP(hasret, rawret) {
  if ((hasret === null)) {
    return null;
  } else if (pairp(rawret)) {
    return xaMacHasMatchLoop([rawret]);
  } else {
    return null;
  }
}

/**
 * Whole-program fast path deciding whether the struct/data/match/sugar expansion pass can be skipped. A `defun` /
 * `defun-local` carrying refinement syntax (`xa-ref-needs-p`) needs it too: the pass runs `xa-ref-desugar`, and a
 * module a user-macro expansion had already flattened into `defun`s skipped it, so every inline spec failed.
 */
function xaMacTopNeedsP(forms) {
  if ((forms === null)) {
    return null;
  } else {
    const f = head(forms);
    if ((pairp(f) && symbolp(head(f)))) {
      const hn = stringDowncase(al_str(head(f)));
      if ((al_equal(hn, "defstruct") ||
        al_equal(hn, "struct") ||
        al_equal(hn, "data") ||
        al_equal(hn, "type") ||
        al_equal(hn, "trait") ||
        al_equal(hn, "impl") ||
        al_equal(hn, "def") ||
        al_equal(hn, "def-") ||
        al_equal(hn, "__xa_mod_priv_meta") ||
        al_equal(hn, "__xa_mod_top"))) {
        return true;
      } else if ((al_equal(hn, "export") ||
        al_equal(hn, "extern-c") ||
        al_equal(hn, "export-c") ||
        al_equal(hn, "__xa_type_meta") ||
        al_equal(hn, "__xa_struct_meta") ||
        al_equal(hn, "__xa_data_meta") ||
        al_equal(hn, "__xa_newtype_meta"))) {
        return xaMacTopNeedsP(tail(forms));
      } else if ((al_equal(hn, "defun") || al_equal(hn, "defun-local"))) {
        const sig = xaSplitDefunSig(tail(tail(tail(f))));
        if ((pairp(nth(1n, f)) ||
          al_truthy(xaMacHasMatchLoop(nth(4n, sig))) ||
          al_truthy(nth(2n, sig)) ||
          al_truthy(xaMacParamsNeedP(nth(2n, f))) ||
          al_truthy(xaMacRetNeedsP(head(sig), nth(1n, sig))) ||
          al_truthy(xaRefNeedsP([f])))) {
          return true;
        } else {
          return xaMacTopNeedsP(tail(forms));
        }
      } else if (al_truthy(xaMacHasMatchLoop([f]))) {
        return true;
      } else if (al_truthy(xaRefNeedsP([f]))) {
        return true;
      } else {
        return xaMacTopNeedsP(tail(forms));
      }
    } else if (al_truthy(xaMacHasMatchLoop([f]))) {
      return true;
    } else {
      return xaMacTopNeedsP(tail(forms));
    }
  }
}

/** Extracts the field name symbol from a bare `f` or typed `(f T)` struct/variant field specification. */
function xaMacFieldName(spec) {
  if (pairp(spec)) {
    return head(spec);
  } else {
    return spec;
  }
}

/** Extracts and normalizes a field's optional type annotation within the active type and generic scope. */
function xaMacFieldTypeIn(spec, stbl, tpset) {
  if ((pairp(spec) && pairp(tail(spec)))) {
    const _vchk = xaChkNotValuesType(nth(1n, spec));
    return xaNormTypeIn(nth(1n, spec), stbl, null, tpset, null);
  } else {
    return 0n;
  }
}

/** Rejects a `(values ...)` annotation on a parameter, binder or field: it is only valid as a function return type. */
function xaChkNotValuesType(rawt) {
  if ((pairp(rawt) && symbolp(head(rawt)) && al_equal(stringDowncase(al_str(head(rawt))), "values"))) {
    throw new Error(("Type error: (values ...) is only allowed as a return type, got " + formatSexp(rawt)));
  } else {
    return true;
  }
}

/**
 * Heuristic identifying type expressions in 2-element lists to disambiguate `(defstruct S (x T))` vs
 * `(defstruct S (x y))`.
 */
function xaMacFieldTexprPIn(texpr, stbl, tpset) {
  if (al_truthy(xaIsTypeExprLoop([cons(texpr, null)], stbl, null, tpset, null, true))) {
    return true;
  } else if ((pairp(texpr) && al_truthy(xaAsmProperListP(texpr)) && symbolp(head(texpr)))) {
    return true;
  } else if (symbolp(texpr)) {
    const nm = stringDowncase(al_str(texpr));
    if ((stringFind(nm, "/", 0n) >= 0n)) {
      return true;
    } else if ((!(stbl === null))) {
      return (
        al_bool((!(xaSbHasP(nm, stbl) === null))) ||
        (
          al_bool((!(xaSbHasP(("__data_type:" + nm), stbl) === null))) ||
          al_bool((!(xaSbHasP(("__typ_decl:" + nm), stbl) === null)))
        )
      );
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Extracts field specs from either `(defstruct S (f1 f2))` or `(defstruct S (f1 T1) (f2 T2))` syntax. */
function xaMacStructFieldsInWith(form, stbl, tpset) {
  const r2 = tail(tail(form));
  if ((r2 === null)) {
    return null;
  } else {
    const f0 = head(r2);
    if ((tail(r2) === null)) {
      if ((f0 === null)) {
        return null;
      } else if (pairp(f0)) {
        if ((symbolp(head(f0)) &&
          pairp(tail(f0)) &&
          al_truthy(xaRefFieldTailOkP(tail(tail(f0)))) &&
          al_truthy(xaMacFieldTexprPIn(nth(1n, f0), stbl, tpset)))) {
          return r2;
        } else {
          return f0;
        }
      } else {
        return r2;
      }
    } else {
      return r2;
    }
  }
}

/** Deterministic polynomial hash (mod 100000) seeding an ADT's variant discriminant base tag. */
function xaDataStrHash(s, i, n, acc) {
  if ((i >= n)) {
    return acc;
  } else {
    return xaDataStrHash(s, (i + 1n), n, al_mod(((acc * 31n) + al_at(s, i)), 100000n));
  }
}

/** Linear-probing allocator assigning each ADT a collision-free 64-tag discriminant range starting at 1000. */
function xaDataAllocBaseLoop(h, cnt, stbl) {
  if ((cnt >= 100000n)) {
    throw new Error("Data error: exhausted ADT tag space");
  } else {
    const base = (1000n + (h * 64n));
    if ((xaSbHasP(("__data_base:" + al_str(base)), stbl) === null)) {
      return base;
    } else {
      return xaDataAllocBaseLoop(al_mod((h + 1n), 100000n), (cnt + 1n), stbl);
    }
  }
}

/**
 * Allocates a unique base integer tag for an ADT from its lowercased name. Under separate compilation the linker pins
 * the base (`__data_base_pin:<name>`, seeded from `__xa_data_base`) to the whole-program allocation, failing closed if
 * another type already holds that base in this unit.
 */
function xaDataAllocBaseTag(tname, stbl) {
  const low = stringDowncase(tname);
  const pin = xaAvlGet(("__data_base_pin:" + low), stbl);
  if ((pin === null)) {
    return xaDataAllocBaseLoop(xaDataStrHash(low, 0n, al_len(low), 7n), 0n, stbl);
  } else {
    const owner = xaAvlGet(("__data_base:" + al_str(tail(pin))), stbl);
    if ((owner === null)) {
      return tail(pin);
    } else {
      throw new Error(("Data error: pinned ADT tag base " + (al_str(tail(pin)) + (" of " + (low + (" is taken by " + tail(owner)))))));
    }
  }
}

/** Collects and validates normalized field types for a struct or ADT variant. */
function xaMacStructFtypesIn(fields, stbl, tpset, acc) {
  if ((fields === null)) {
    return reverse(acc);
  } else {
    return xaMacStructFtypesIn(tail(fields), stbl, tpset, cons(xaMacFieldTypeIn(head(fields), stbl, tpset), acc));
  }
}

/** Collects raw surface field type expressions for generic instantiation and static typechecking. */
function xaMacStructRawftypes(fields, acc) {
  if ((fields === null)) {
    return reverse(acc);
  } else {
    const sp = head(fields);
    const rt = ((pairp(sp) && pairp(tail(sp))) ? nth(1n, sp) : 0n);
    return xaMacStructRawftypes(tail(fields), cons(rt, acc));
  }
}

/**
 * Validates that every struct/variant field spec is either a bare symbol or a 2-element
 * proper list `(field type)` with a symbol name, rejecting malformed or duplicate fields.
 */
function xaMacValidateFields(fields, pfx, ctx, seen) {
  if ((fields === null)) {
    return true;
  } else if ((!pairp(fields))) {
    throw new Error((pfx + (": malformed field list in " + ctx)));
  } else {
    const sp = head(fields);
    if ((!(symbolp(sp) ||
      (pairp(sp) &&
        symbolp(head(sp)) &&
        pairp(tail(sp)) &&
        al_truthy(xaRefFieldTailOkP(tail(tail(sp)))))))) {
      throw new Error((pfx + (": invalid field specification in " + ctx)));
    } else {
      const fnm = stringDowncase(al_str((pairp(sp) ? head(sp) : sp)));
      const _b = (pairp(sp) ? xaBorChkNotHere(nth(1n, sp)) : true);
      if ((!(xaSbHasP(fnm, seen) === null))) {
        throw new Error((pfx + (": duplicate field name " + (fnm + (" in " + ctx)))));
      } else {
        return xaMacValidateFields(tail(fields), pfx, ctx, xaSbPut(fnm, true, seen));
      }
    }
  }
}

/**
 * Recognizes nullary builtin/scalar value type names eligible for bare-field auto-promotion,
 * excluding form-head keywords and compound-only type constructors (`?`, `tuple`, `or`, `record`, `dyn`).
 */
function xaMacPromotableBuiltinP(s) {
  return (
    al_truthy(al_or(xaBuiltinTypeNameP(s), () => xaNumericTypeNameP(s)))
      ? al_bool((xaStrIn(
        s,
        "type",
        "module",
        "import",
        "struct",
        "data",
        "values",
        "_",
        "t",
        "nil",
        "?",
        "tuple",
        "or",
        "record",
        "dyn"
      ) === null))
      : null
  );
}

/**
 * Opus-R479 / Neon-R479b: Auto-promotes a bare-symbol field spec whose name is a 0-arity declared type
 * (newtype, struct, data, or type alias), an in-scope value generic type parameter, or a nullary builtin value
 * type to the equivalent `(name type)` spec with the lowercase type as the field name. A bare-symbol spec in
 * `(struct Box (OrderId))`, `(data MyBox (B OrderId))` or `(data (Box a) (B a))` otherwise reads as the FIELD
 * NAME with NO type annotation, so the generated constructor's parameter `(def mkbox (OrderId) ...)` accepts
 * ANY value and a later read casts into `OrderId` under gradual typing - a silent newtype forgery
 * (`(take (B 42))` of the sort R434 sealed for `apply`). Form-head keywords, compound-only type constructors,
 * parameterized (arity > 0) declared types, and non-type names keep their untyped field meaning, and improper
 * field-list tails are preserved verbatim so `xa-mac-validate-fields` still rejects malformed dotted lists.
 */
function xaMacRewriteFieldsTypePromote(fields, stbl, tpset, acc) {
  if ((fields === null)) {
    return reverse(acc);
  } else if ((!pairp(fields))) {
    return xaRevPrepend(acc, fields);
  } else {
    const sp = head(fields);
    const bare = (symbolp(sp) && (al_bool((!(sp === null))) && al_bool((!(al_eq(sp, true))))));
    if ((bare === null)) {
      return xaMacRewriteFieldsTypePromote(tail(fields), stbl, tpset, cons(sp, acc));
    } else {
      const fnm = stringDowncase(al_str(sp));
      const td = xaAvlGet(("__typ_decl:" + fnm), stbl);
      const nt = ((td === null) ? xaAvlGet((" ?ntmeta:" + fnm), stbl) : null);
      const prom = ((!(td === null)) ? al_equal(nth(1n, tail(td)), 0n) : ((!(nt === null)) ? al_equal(nth(1n, tail(nt)), 0n) : (((!(xaSbHasP(fnm, tpset) === null)) && (al_len(fnm) > 0n) && (!(al_equal(al_at(fnm, 0n), 33n)))) ? true : xaMacPromotableBuiltinP(fnm))));
      return xaMacRewriteFieldsTypePromote(tail(fields), stbl, tpset, cons((al_truthy(prom) ? [stringToSymbol(fnm), sp] : sp), acc));
    }
  }
}

/** Validates up to 64 ADT variants (forbidding `nil`/`t`/`_`) and constructs variant tag and field metadata. */
function xaMacDataBuildVmetaIn(tname, vars, base, idx, acc, racc, stbl, tpset) {
  if ((vars === null)) {
    return cons(reverse(acc), reverse(racc));
  } else if ((!pairp(vars))) {
    throw new Error(("Data error: malformed data declaration in " + tname));
  } else if ((idx >= 64n)) {
    throw new Error(("Data error: too many variants (max 64) in " + tname));
  } else {
    const v = head(vars);
    if ((!(symbolp(v) || (pairp(v) && al_truthy(xaAsmProperListP(v)) && symbolp(head(v)))))) {
      throw new Error(("Data error: invalid variant spec in " + tname));
    } else {
      const vname = (symbolp(v) ? stringDowncase(al_str(v)) : stringDowncase(al_str(head(v))));
      if (al_truthy(xaStrIn(vname, "nil", "t", "_", "record", ":"))) {
        throw new Error(("Data error: reserved variant name " + vname));
      } else {
        const fspecs0 = (pairp(v) ? tail(v) : null);
        const fspecs = xaMacRewriteFieldsTypePromote(fspecs0, stbl, tpset, null);
        const _fchk = xaMacValidateFields(fspecs, "Data error", (tname + ("/" + vname)), null);
        const fnames = xaMacStructFnames(fspecs, null);
        const ftypes = xaMacStructFtypesIn(fspecs, stbl, tpset, null);
        const rawftypes = xaMacStructRawftypes(fspecs, null);
        const entry = [vname, (base + idx), fnames, ftypes];
        return xaMacDataBuildVmetaIn(tname, tail(vars), base, (idx + 1n), cons(entry, acc), cons(cons(vname, rawftypes), racc), stbl, tpset);
      }
    }
  }
}

/** Registers every ADT variant in the macro table under `"__data_var:<vname>"`, rejecting duplicate variant names. */
function xaMacDataPutVars(vmeta, tname, base, allv, stbl) {
  if ((vmeta === null)) {
    return stbl;
  } else {
    const ent = head(vmeta);
    const vname = head(ent);
    const vkey = ("__data_var:" + vname);
    if ((!(xaSbHasP(vkey, stbl) === null))) {
      throw new Error(("Data error: duplicate variant name " + vname));
    } else {
      const tagk = nth(1n, ent);
      const fnames = nth(2n, ent);
      const ftypes = nth(3n, ent);
      const vrec = [tname, base, tagk, fnames, ftypes, allv];
      return xaMacDataPutVars(tail(vmeta), tname, base, allv, xaAvlPut(vkey, vrec, stbl));
    }
  }
}

/**
 * Rejects a user `struct`/`data` name that is empty, starts with `!`, or is a builtin type name, which annotations
 * would never resolve to (`i64` stays the builtin) yet generated constructors and guards would silently use.
 */
function xaChkUserTypeName(nm, pfx) {
  if ((al_equal(al_len(nm), 0n) || al_equal(al_at(nm, 0n), 33n) || al_truthy(xaBuiltinTypeNameP(nm)))) {
    throw new Error((pfx + (": cannot redefine builtin type " + nm)));
  } else {
    const _b = xaBorChkTypeName(nm);
    return xaRecChkDeclName(nm);
  }
}

/** Recognizes builtin names used in compiler-generated struct/ADT helpers that must switch to `__xa_b_*` if shadowed. */
function xaMacShadBiP(nm) {
  return xaStrIn(
    nm,
    "vec",
    "vecp",
    "vec-len",
    "vec-ref",
    "vec-set",
    "eq",
    "fx=",
    "numberp",
    ">=",
    "<",
    "error"
  );
}

/** Marks a shadowed builtin name inside `stbl` so generated struct/ADT helpers emit its unshadowable `__xa_b_` alias. */
function xaMacMarkShadBi(nm, stbl) {
  if (((!(nm === null)) && al_truthy(xaMacShadBiP(nm)))) {
    return xaAvlPut(("__shad_bi:" + nm), true, stbl);
  } else {
    return stbl;
  }
}

/** Records accessor and updater names that can shadow builtins in generated helpers. */
function xaMacMarkFieldShad(owner, fields, isstruct, stbl) {
  if ((pairp(fields) === null)) {
    return stbl;
  } else {
    const field = xaMacFieldName(head(fields));
    const name = (symbolp(field) ? stringDowncase(al_str(field)) : null);
    const s1 = ((name === null) ? stbl : xaMacMarkShadBi((owner + ("-" + name)), stbl));
    const s2 = (
      (al_truthy(isstruct) && al_truthy(name))
        ? xaMacMarkShadBi((owner + ("-with-" + name)), s1)
        : s1
    );
    return xaMacMarkFieldShad(owner, tail(fields), isstruct, s2);
  }
}

/** Records variant constructor, predicate and accessor names that shadow generated helper builtins. */
function xaMacMarkDataShad(vars, stbl) {
  if ((pairp(vars) === null)) {
    return stbl;
  } else {
    const v = head(vars);
    const vs = (symbolp(v) ? stringDowncase(al_str(v)) : ((pairp(v) && symbolp(head(v))) ? stringDowncase(al_str(head(v))) : null));
    const s1 = xaMacMarkShadBi(vs, stbl);
    const s2 = ((vs === null) ? s1 : xaMacMarkShadBi((vs + "-p"), s1));
    const s3 = ((al_truthy(vs) && pairp(v)) ? xaMacMarkFieldShad(vs, tail(v), null, s2) : s2);
    return xaMacMarkDataShad(tail(vars), s3);
  }
}

/** Returns the builtin symbol `nm`, or its unshadowable `__xa_b_<nm>` alias whenever user code shadows `nm`. */
function xaMacBiSym(nm, stbl) {
  if ((!(xaSbHasP(("__shad_bi:" + nm), stbl) === null))) {
    return stringToSymbol(("__xa_b_" + nm));
  } else {
    return stringToSymbol(nm);
  }
}

/**
 * Pass 1 of type collection: registers struct/data headers, cross-module metas, and generic type params for
 * mutual recursion.
 */
function xaMacCollectHdrs(forms, stbl, alltp) {
  if ((forms === null)) {
    return xaAvlPut("__all_tparams", alltp, stbl);
  } else {
    const f = head(forms);
    if ((pairp(f) && symbolp(head(f)))) {
      const hn = al_str(head(f));
      if ((al_equal(hn, "defstruct") || al_equal(hn, "struct"))) {
        if ((pairp(tail(f)) === null)) {
          throw new Error("Struct error: expected struct name");
        } else {
          const hinfo = xaParseTypeHdr(nth(1n, f), "Struct error");
          const nstr = nth(0n, hinfo);
          const _bchk = xaChkUserTypeName(nstr, "Struct error");
          const _dupchk = ((!(xaSbHasP(("__data_type:" + nstr), stbl) === null)) ? (() => { throw new Error(("Struct error: type " + (nstr + " conflicts with existing data type"))); })() : ((!(xaSbHasP(("__typ_decl:" + nstr), stbl) === null)) ? (() => { throw new Error(("Struct error: duplicate struct type " + nstr)); })() : true));
          const ntparams = nth(1n, hinfo);
          const tparams = nth(2n, hinfo);
          const st1 = xaAvlPut(("__typ_decl:" + nstr), [null, ntparams, tparams], stbl);
          return xaMacCollectHdrs(tail(forms), st1, xaStrListToAvl(tparams, alltp));
        }
      } else if (al_equal(hn, "data")) {
        if ((pairp(tail(f)) === null)) {
          throw new Error("Data error: expected type name");
        } else {
          const hinfo = xaParseTypeHdr(nth(1n, f), "Data error");
          const tname = nth(0n, hinfo);
          const _bchk = xaChkUserTypeName(tname, "Data error");
          const ntparams = nth(1n, hinfo);
          const tparams = nth(2n, hinfo);
          if ((!(xaSbHasP(("__data_type:" + tname), stbl) === null))) {
            throw new Error(("Data error: duplicate data type " + tname));
          } else if ((!(xaSbHasP(("__typ_decl:" + tname), stbl) === null))) {
            throw new Error(("Data error: type " + (tname + " conflicts with existing struct type")));
          } else {
            const base = xaDataAllocBaseTag(tname, stbl);
            const st0 = xaAvlPut(("__data_base:" + al_str(base)), tname, stbl);
            const st1 = xaAvlPut(("__data_type:" + tname), [tname, base, null, ntparams, tparams, null], st0);
            const st2 = xaAvlPut(("__typ_decl:" + tname), [true, ntparams, tparams], st1);
            const st3 = xaMacMarkDataShad(tail(tail(f)), st2);
            return xaMacCollectHdrs(tail(forms), st3, xaStrListToAvl(tparams, alltp));
          }
        }
      } else if ((al_equal(hn, "def") ||
        al_equal(hn, "defun") ||
        al_equal(hn, "def-") ||
        al_equal(hn, "defun-local"))) {
        const fnm = (pairp(tail(f)) ? xaDefHdrName(nth(1n, f)) : null);
        const st1 = ((fnm === null) ? stbl : xaMacMarkShadBi(stringDowncase(al_str(fnm)), stbl));
        return xaMacCollectHdrs(tail(forms), st1, alltp);
      } else if (al_equal(hn, "__xa_struct_meta")) {
        const nstr = nth(1n, f);
        const ntparams = ((pairp(tail(tail(tail(tail(f))))) && numberp(nth(4n, f))) ? nth(4n, f) : 0n);
        const tparams = (pairp(tail(tail(tail(tail(tail(tail(f))))))) ? nth(6n, f) : null);
        const st1 = xaAvlPut(("__typ_decl:" + nstr), [null, ntparams, tparams], stbl);
        return xaMacCollectHdrs(tail(forms), st1, xaStrListToAvl(tparams, alltp));
      } else if ((al_equal(hn, "__xa_newtype_meta") && al_truthy(xaNtMetaFormP(f)))) {
        const st1 = xaAvlPut(("__typ_decl:" + nth(1n, f)), [null, nth(2n, f), nth(3n, f)], stbl);
        return xaMacCollectHdrs(tail(forms), st1, xaStrListToAvl(xaNtPlainTps(nth(3n, f), null), alltp));
      } else if (al_equal(hn, "__xa_data_meta")) {
        const tname = nth(1n, f);
        const ntparams = ((pairp(tail(tail(tail(tail(f))))) && numberp(nth(4n, f))) ? nth(4n, f) : 0n);
        const tparams = (pairp(tail(tail(tail(tail(tail(f)))))) ? nth(5n, f) : null);
        const st1 = xaAvlPut(("__typ_decl:" + tname), [true, ntparams, tparams], stbl);
        return xaMacCollectHdrs(tail(forms), st1, xaStrListToAvl(tparams, alltp));
      } else {
        return xaMacCollectHdrs(tail(forms), stbl, alltp);
      }
    } else {
      return xaMacCollectHdrs(tail(forms), stbl, alltp);
    }
  }
}

/** Pass 2 of type collection: validates struct fields and ADT variants against all headers and fills the macro table. */
function xaMacCollectBodies(forms, stbl) {
  if ((forms === null)) {
    return stbl;
  } else {
    const f = head(forms);
    if ((pairp(f) && symbolp(head(f)))) {
      const hn = al_str(head(f));
      if (al_truthy(xaNtCarrierP(f))) {
        return xaMacCollectBodies(tail(forms), stbl);
      } else if ((al_equal(hn, "defstruct") || al_equal(hn, "struct"))) {
        const _pchk = (
          (al_truthy(xaAsmProperListP(f)) && pairp(tail(f)))
            ? true
            : (() => { throw new Error("Struct error: malformed struct form"); })()
        );
        const hinfo = xaParseTypeHdr(nth(1n, f), "Struct error");
        const nstr = nth(0n, hinfo);
        const ntparams = nth(1n, hinfo);
        const tparams = nth(2n, hinfo);
        const tpset = xaStrListToAvl(tparams, null);
        const fields0 = xaMacStructFieldsInWith(f, stbl, tpset);
        const fields = xaMacRewriteFieldsTypePromote(fields0, stbl, tpset, null);
        const _fchk = xaMacValidateFields(fields, "Struct error", nstr, null);
        const ftypes = xaMacStructFtypesIn(fields, stbl, tpset, null);
        const isf64raw = (al_equal(ntparams, 0n) ? xaTypAllF64FieldsP(ftypes) : null);
        const isi64raw = (al_truthy(isf64raw) ? null : (al_equal(ntparams, 0n) ? xaTypAllI64FieldsP(ftypes) : null));
        const rk = (al_truthy(isf64raw) ? sym("f64") : (al_truthy(isi64raw) ? sym("i64") : null));
        const tag = stringToSymbol(("__struct_" + nstr));
        const nf = xaListLen(fields);
        const st1 = xaMacMarkFieldShad(nstr, fields, true, stbl);
        const st2 = ((rk === null) ? st1 : xaAvlPut(("__struct_raw:" + nstr), rk, st1));
        return xaMacCollectBodies(tail(forms), xaAvlPut(nstr, cons(tag, nf), st2));
      } else if (al_equal(hn, "data")) {
        const hinfo = xaParseTypeHdr(nth(1n, f), "Data error");
        const tname = nth(0n, hinfo);
        const ntparams = nth(1n, hinfo);
        const tparams = nth(2n, hinfo);
        const tpset = xaStrListToAvl(tparams, null);
        const drec = tail(xaAvlGet(("__data_type:" + tname), stbl));
        const base = nth(1n, drec);
        const vres = xaMacDataBuildVmetaIn(tname, tail(tail(f)), base, 0n, null, null, stbl, tpset);
        const vmeta = head(vres);
        const rawvars = tail(vres);
        const __th_1 = stbl;
        const __th_2 = xaAvlPut(("__data_type:" + tname), [tname, base, vmeta, ntparams, tparams, rawvars], __th_1);
        const __th_3 = xaMacDataPutVars(vmeta, tname, base, vmeta, __th_2);
        return xaMacCollectBodies(tail(forms), __th_3);
      } else {
        return xaMacCollectBodies(tail(forms), stbl);
      }
    } else {
      return xaMacCollectBodies(tail(forms), stbl);
    }
  }
}

/** Two-pass entry point collecting all `defstruct`/`struct`/`data` declarations before macro expansion. */
function xaMacCollectStructs(forms, stbl) {
  const st1 = xaMacCollectHdrs(forms, stbl, null);
  return xaNtCollectBodies(forms, xaNtCollectBases(forms, st1));
}

/** Extracts the ordered list of field name symbols from a struct or variant field-spec list. */
function xaMacStructFnames(fields, acc) {
  if ((fields === null)) {
    return reverse(acc);
  } else {
    return xaMacStructFnames(tail(fields), cons(xaMacFieldName(head(fields)), acc));
  }
}

/** Converts struct/variant field specs into typed formal parameters for the generated constructor. */
function xaMacStructMkParams(fields, acc) {
  if ((fields === null)) {
    return reverse(acc);
  } else {
    const sp = head(fields);
    const item = xaRefMkParam(sp);
    return xaMacStructMkParams(tail(fields), cons(item, acc));
  }
}

/**
 * Rebuilds a struct around one replacement field so a functional updater never stores into a struct value,
 * which keeps the Wave-T12 write seal absolute: every `vec-set` / `put` into a declared type is rejected.
 */
function xaMacStructUpdateFields(i, count, updated, refop, fts, stbl, acc) {
  if ((i > count)) {
    return reverse(acc);
  } else {
    return xaMacStructUpdateFields((i + 1n), count, updated, refop, (pairp(fts) ? tail(fts) : null), stbl, cons(
      (
        al_equal(i, updated)
          ? sym("__xa_snv")
          : xaNtRawRead(refop, i, (pairp(fts) ? head(fts) : null), stbl)
      ),
      acc
    ));
  }
}

/** Wraps a generated struct/ADT function name with generic type parameters when `tpsyms` is non-empty. */
function xaMacGenHdr(sym0, tpsyms) {
  if ((tpsyms === null)) {
    return sym0;
  } else {
    return cons(sym0, tpsyms);
  }
}

/** Collects the `!e` effect-parameter symbols of a generated type header, in declaration order. */
function xaMacGenEffSyms(tpsyms, acc) {
  if ((tpsyms === null)) {
    return reverse(acc);
  } else {
    return xaMacGenEffSyms(tail(tpsyms), (stringp(xaEffTokenName(head(tpsyms))) ? cons(head(tpsyms), acc) : acc));
  }
}

/**
 * Capability annotation a generated struct/ADT helper carries: the type's own effect parameters, so an
 * effect-carrying field may be constructed, read, or updated without `!dyn`; `nil` when there are none.
 */
function xaMacGenCaps(tpsyms) {
  const es = xaMacGenEffSyms(tpsyms, null);
  if ((es === null)) {
    return null;
  } else if ((tail(es) === null)) {
    return head(es);
  } else {
    return es;
  }
}

/**
 * Builds one generated struct/ADT helper `defun` with a return type, inserting the effect-parameter
 * capability annotation only when the type declares effect parameters. Used for the helpers that BIND an
 * effect-carrying field value (constructors and updaters), whose parameter would otherwise escape into the
 * built value without a declared effect variable.
 */
function xaMacGenDefun(sym0, tpsyms, params, rett, body) {
  const caps = xaMacGenCaps(tpsyms);
  if ((caps === null)) {
    return [sym("defun"), xaMacGenHdr(sym0, tpsyms), params, sym("->"), rett, body];
  } else {
    return [sym("defun"), xaMacGenHdr(sym0, tpsyms), params, sym("->"), rett, caps, body];
  }
}

/**
 * Builds one generated struct/ADT READER `defun` (a field accessor) with a return type and no capability
 * annotation: reading a field is pure even when the type carries effect parameters, so
 * `(def get-name ((r (Router !io))) -> str (Router-name r))` stays a pure function. The `!e` parameters stay
 * in the header so the field type may still name them, which keeps CALLING the extracted callback checked.
 */
function xaMacGenDefunPure(sym0, tpsyms, params, rett, body) {
  return [sym("defun"), xaMacGenHdr(sym0, tpsyms), params, sym("->"), rett, body];
}

/**
 * Generates typed `<struct>-<field>` accessor and `<struct>-with-<field>` updater `defun`s using raw or boxed
 * ops; the updater rebuilds the value with the type's constructor op rather than storing into it.
 */
function xaMacStructFieldFns(nstr, ptsym, tpsyms, fields, idx, accop, mkop, tag, nf, allf, stbl, acc) {
  if ((fields === null)) {
    return acc;
  } else {
    const sp = head(fields);
    const fstr = stringDowncase(al_str(xaMacFieldName(sp)));
    const accsym = stringToSymbol((nstr + ("-" + fstr)));
    const updsym = stringToSymbol((nstr + ("-with-" + fstr)));
    const hastyp = (pairp(sp) && pairp(tail(sp)));
    const accfn = (
      al_truthy(hastyp)
        ? xaMacGenDefunPure(accsym, tpsyms, [[sym("__xa_sv"), ptsym]], xaRefAccRet(sp), xaNtRawRead(accop, idx, sp, stbl))
        : [sym("defun"), xaMacGenHdr(accsym, tpsyms), [[sym("__xa_sv"), ptsym]], [accop, sym("__xa_sv"), idx]]
    );
    const updBody = cons(mkop, cons([sym("quote"), tag], xaMacStructUpdateFields(1n, nf, idx, accop, allf, stbl, null)));
    const updfn = (
      al_truthy(hastyp)
        ? xaMacGenDefun(updsym, tpsyms, [[sym("__xa_sv"), ptsym], xaRefUpdParam(sp, sym("__xa_snv"))], ptsym, updBody)
        : [
          sym("defun"),
          xaMacGenHdr(updsym, tpsyms),
          [[sym("__xa_sv"), ptsym], sym("__xa_snv")],
          sym("->"),
          ptsym,
          updBody
        ]
    );
    return xaMacStructFieldFns(nstr, ptsym, tpsyms, tail(fields), (idx + 1n), accop, mkop, tag, nf, allf, stbl, cons(updfn, cons(accfn, acc)));
  }
}

/**
 * Expands `defstruct`/`struct` into `__xa_struct_meta`, constructor (raw-f64/raw-i64 when eligible),
 * predicate, and accessors.
 */
function xaMacExpandDefstruct(form, stbl, acc) {
  const hdr = nth(1n, form);
  const hinfo = xaParseTypeHdr(hdr, "Struct error");
  const nstr = nth(0n, hinfo);
  const ntparams = nth(1n, hinfo);
  const tparams = nth(2n, hinfo);
  const tpsyms = (pairp(hdr) ? tail(hdr) : null);
  const tpset = xaStrListToAvl(tparams, null);
  const fields0 = xaMacStructFieldsInWith(form, stbl, tpset);
  const fields = xaMacRewriteFieldsTypePromote(fields0, stbl, tpset, null);
  const tag = stringToSymbol(("__struct_" + nstr));
  const nf = xaListLen(fields);
  const fnames = xaMacStructFnames(fields, null);
  const ftypes = xaMacStructFtypesIn(fields, stbl, tpset, null);
  const rawftypes = xaMacStructRawftypes(fields, null);
  const ptsym = hdr;
  const isf64raw = (al_equal(ntparams, 0n) ? xaTypAllF64FieldsP(ftypes) : null);
  const isi64raw = (al_truthy(isf64raw) ? null : (al_equal(ntparams, 0n) ? xaTypAllI64FieldsP(ftypes) : null));
  const vrefop = xaMacBiSym("vec-ref", stbl);
  const accop = (al_truthy(isf64raw) ? sym("__xa_raw_f64_ref") : (al_truthy(isi64raw) ? sym("__xa_raw_i64_ref") : vrefop));
  const mkop = (al_truthy(isf64raw) ? sym("__xa_raw_f64_struct") : (al_truthy(isi64raw) ? sym("__xa_raw_i64_struct") : xaMacBiSym("vec", stbl)));
  const metafn = [sym("__xa_struct_meta"), nstr, nf, ftypes, ntparams, rawftypes, tparams];
  const mp = xaSplitModPrefix(nstr);
  const mksym = stringToSymbol((head(mp) + ("make-" + tail(mp))));
  const predsym = stringToSymbol((nstr + "-p"));
  const mkparams = xaMacStructMkParams(fields, null);
  const mkbody = cons(mkop, cons([sym("quote"), tag], fnames));
  const mkfn = xaMacGenDefun(mksym, tpsyms, mkparams, ptsym, mkbody);
  const predbody = (al_truthy(isf64raw) ? [sym("__xa_raw_f64_struct_p"), sym("v"), nf, [sym("quote"), tag]] : (al_truthy(isi64raw) ? [sym("__xa_raw_i64_struct_p"), sym("v"), nf, [sym("quote"), tag]] : [
    sym("and"),
    [sym("__xa_plain_vec_p"), sym("v")],
    [
      sym("and"),
      [xaMacBiSym("fx=", stbl), [xaMacBiSym("vec-len", stbl), sym("v")], (nf + 1n)],
      [xaMacBiSym("eq", stbl), [vrefop, sym("v"), 0n], [sym("quote"), tag]]
    ]
  ]));
  const predfn = [sym("defun"), predsym, [sym("v")], sym("->"), sym("bool"), predbody];
  return xaMacStructFieldFns(nstr, ptsym, tpsyms, fields, 1n, accop, mkop, tag, nf, fields, stbl, cons(predfn, cons(mkfn, cons(metafn, acc))));
}

/** Generates tag-and-length-checked `<variant>-<field>` accessor `defun`s for each field of an ADT variant. */
function xaMacDataFieldFns(vname, tsym, tpsyms, tagk, nf, fspecs, idx, tpset, stbl, acc) {
  if ((fspecs === null)) {
    return acc;
  } else {
    const sp = head(fspecs);
    const fstr = stringDowncase(al_str(xaMacFieldName(sp)));
    const accsym = stringToSymbol((vname + ("-" + fstr)));
    const ftyp = xaMacFieldTypeIn(sp, null, tpset);
    const rawt = ((pairp(sp) && pairp(tail(sp))) ? nth(1n, sp) : null);
    const istv = (
      al_bool((!(tpset === null))) &&
      (symbolp(rawt) && al_bool((!(xaSbHasP(stringDowncase(al_str(rawt)), tpset) === null))))
    );
    const hastyp = (
      pairp(sp)
        ? (
          pairp(tail(sp))
            ? ((!(al_equal(ftyp, 0n))) ? true : (al_truthy(istv) ? istv : pairp(rawt)))
            : null
        )
        : null
    );
    const vrefop = xaMacBiSym("vec-ref", stbl);
    const chk = [
      sym("if"),
      [
        sym("and"),
        [xaMacBiSym("vecp", stbl), sym("__xa_sx")],
        [
          sym("and"),
          [xaMacBiSym("fx=", stbl), [xaMacBiSym("vec-len", stbl), sym("__xa_sx")], (nf + 1n)],
          [xaMacBiSym("eq", stbl), [vrefop, sym("__xa_sx"), 0n], tagk]
        ]
      ],
      [vrefop, sym("__xa_sx"), idx],
      [sym("__xa_b_error"), ("ADT accessor tag mismatch: " + (vname + ("-" + fstr)))]
    ];
    const accfn = (
      al_truthy(hastyp)
        ? xaMacGenDefunPure(accsym, tpsyms, [[sym("__xa_sx"), tsym]], xaRefAccRet(sp), chk)
        : [sym("defun"), xaMacGenHdr(accsym, tpsyms), [[sym("__xa_sx"), tsym]], chk]
    );
    return xaMacDataFieldFns(vname, tsym, tpsyms, tagk, nf, tail(fspecs), (idx + 1n), tpset, stbl, cons(accfn, acc));
  }
}

/** Generates variant constructors, `<variant>-p` predicates, and field accessors for all variants of an ADT. */
function xaMacDataExpandVars(vars, tsym, tpsyms, base, idx, tpset, stbl, acc) {
  if ((vars === null)) {
    return acc;
  } else {
    const v = head(vars);
    const vname = (symbolp(v) ? stringDowncase(al_str(v)) : stringDowncase(al_str(head(v))));
    const fspecs0 = (symbolp(v) ? null : tail(v));
    const fspecs = xaMacRewriteFieldsTypePromote(fspecs0, stbl, tpset, null);
    const tagk = (base + idx);
    const m = xaListLen(fspecs);
    const fnames = xaMacStructFnames(fspecs, null);
    const mkparams = xaMacStructMkParams(fspecs, null);
    const vsym = stringToSymbol(vname);
    const vpredsym = stringToSymbol((vname + "-p"));
    const mkbody = ((m === 0n) ? [sym("__xa_vec_lit"), tagk] : cons(xaMacBiSym("vec", stbl), cons(tagk, fnames)));
    const mkfn = xaMacGenDefun(vsym, tpsyms, mkparams, tsym, mkbody);
    const vpredfn = [
      sym("defun"),
      vpredsym,
      [sym("x")],
      sym("->"),
      sym("bool"),
      [
        sym("if"),
        [xaMacBiSym("vecp", stbl), sym("x")],
        [
          sym("if"),
          [xaMacBiSym("fx=", stbl), [xaMacBiSym("vec-len", stbl), sym("x")], (m + 1n)],
          [xaMacBiSym("eq", stbl), [xaMacBiSym("vec-ref", stbl), sym("x"), 0n], tagk],
          null
        ],
        null
      ]
    ];
    const acc1 = xaMacDataFieldFns(vname, tsym, tpsyms, tagk, m, fspecs, 1n, tpset, stbl, cons(vpredfn, cons(mkfn, acc)));
    return xaMacDataExpandVars(tail(vars), tsym, tpsyms, base, (idx + 1n), tpset, stbl, acc1);
  }
}

/** Expands a `data` ADT declaration into `__xa_data_meta`, tag-range predicate `<type>-p`, and all variant helpers. */
function xaMacExpandData(form, stbl, acc) {
  const hdr = nth(1n, form);
  const hinfo = xaParseTypeHdr(hdr, "Data error");
  const tname = nth(0n, hinfo);
  const dhit = xaAvlGet(("__data_type:" + tname), stbl);
  const drec = tail(dhit);
  const base = nth(1n, drec);
  const vmeta = nth(2n, drec);
  const ntparams = nth(3n, drec);
  const tparams = nth(4n, drec);
  const tpsyms = (pairp(hdr) ? tail(hdr) : null);
  const rawvars = nth(5n, drec);
  const tpset = xaStrListToAvl(tparams, null);
  const nvars = xaListLen(vmeta);
  const tsym = hdr;
  const predsym = stringToSymbol((tname + "-p"));
  const metafn = [sym("__xa_data_meta"), tname, base, vmeta, ntparams, tparams, rawvars];
  const geop = xaMacBiSym(">=", stbl);
  const predfn = [
    sym("defun"),
    predsym,
    [sym("x")],
    sym("->"),
    sym("bool"),
    [
      sym("if"),
      [xaMacBiSym("vecp", stbl), sym("x")],
      [
        sym("if"),
        [geop, [xaMacBiSym("vec-len", stbl), sym("x")], 1n],
        [
          sym("let"),
          [[sym("__dt"), [xaMacBiSym("vec-ref", stbl), sym("x"), 0n]]],
          [
            sym("if"),
            [xaMacBiSym("numberp", stbl), sym("__dt")],
            [sym("if"), [geop, sym("__dt"), base], [xaMacBiSym("<", stbl), sym("__dt"), (base + nvars)], null],
            null
          ]
        ],
        null
      ],
      null
    ]
  ];
  return xaMacDataExpandVars(tail(tail(form)), tsym, tpsyms, base, 0n, tpset, stbl, cons(predfn, cons(metafn, acc)));
}

