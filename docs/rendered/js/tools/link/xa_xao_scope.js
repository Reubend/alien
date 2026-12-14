// [Alien pure view (js) | 52 fns, 0 structs | 2 effectful]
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

/** Lowercase symbols of a work list of forms (vectors included) added to `acc`. */
/** @param {readonly unknown[]} stk @param {XalStrset} acc @returns {XalStrset} */
function xalSymSetLoop(stk, acc) {
  if ((stk === null)) {
    return acc;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if (symbolp(x)) {
      return xalSymSetLoop(rem, ((x === null) ? acc : mapPut(acc, stringDowncase(al_str(x)), true)));
    } else if (pairp(x)) {
      return xalSymSetLoop(cons(head(x), cons(tail(x), rem)), acc);
    } else if (vecp(x)) {
      return xalSymSetLoop(xalVecOnto(x, al_wrap((al_len(x) - 1n)), rem), acc);
    } else {
      return xalSymSetLoop(rem, acc);
    }
  }
}

/** Elements `0..i` of vector `v` prepended in order onto `rem`. */
/** @param {readonly unknown[]} v @param {bigint} i @param {readonly unknown[]} rem @returns {readonly unknown[]} */
function xalVecOnto(v, i, rem) {
  if ((i < 0n)) {
    return rem;
  } else {
    return xalVecOnto(v, al_wrap((i - 1n)), cons(al_at(v, i), rem));
  }
}

/** Lowercase head name of a symbol-headed form, or "". */
/** @returns {string} */
function xalFormHead(f) {
  if ((pairp(f) && symbolp(head(f)) && (!(head(f) === null)))) {
    return stringDowncase(al_str(head(f)));
  } else {
    return "";
  }
}

/** True when `hn` is one of the two names. */
/** @param {string} hn @param {string} a @param {string} b @returns {boolean} */
function xalHead2P(hn, a, b) {
  return (al_equal(hn, a) || al_equal(hn, b));
}

/** Tail of `x` after `n` elements, or nil when the structure runs out (improper lists included). */
/** @param {bigint} n @returns {unknown} */
function xalListTail(x, n) {
  if ((!pairp(x))) {
    return null;
  } else if ((n <= 0n)) {
    return x;
  } else {
    return xalListTail(tail(x), al_wrap((n - 1n)));
  }
}

/** Element `n` of `x`, or nil when `x` is shorter or improper. */
/** @param {bigint} n @returns {unknown} */
function xalListNth(x, n) {
  const tl = xalListTail(x, n);
  if (pairp(tl)) {
    return head(tl);
  } else {
    return null;
  }
}

/** Adds the lowercase names a `let`-style binding list binds to `bnd`, typed binders `((name T) init)` included. */
/** @param {XalStrset} bnd @returns {XalStrset} */
function xalBindNames(bs, bnd) {
  if ((!pairp(bs))) {
    return bnd;
  } else {
    return xalBindNames(tail(bs), xalBindOne(xalBindName(head(bs)), bnd));
  }
}

/** The name one binding pair binds, plain `(name init)` or typed `((name T) init)`, or nil. */
/** @returns {unknown} */
function xalBindName(b) {
  if ((!pairp(b))) {
    return null;
  } else {
    const h = head(b);
    if ((symbolp(h) && (!(h === null)))) {
      return h;
    } else if ((pairp(h) && symbolp(head(h)) && (!(head(h) === null)))) {
      return head(h);
    } else {
      return null;
    }
  }
}

/** Adds one binder name to `bnd`. */
/** @param {XalStrset} bnd @returns {XalStrset} */
function xalBindOne(nm, bnd) {
  if ((nm === null)) {
    return bnd;
  } else {
    return mapPut(bnd, stringDowncase(al_str(nm)), true);
  }
}

/** Pushes each element of `xs` onto the call-head work stack under binder set `bnd`. */
/** @param {XalStrset} bnd @param {readonly unknown[]} stk @returns {readonly unknown[]} */
function xalUsesPush(xs, bnd, stk) {
  if ((!pairp(xs))) {
    return stk;
  } else {
    return xalUsesPush(tail(xs), bnd, cons(cons(head(xs), bnd), stk));
  }
}

/**
 * Pushes each clause body of a `match` (`patp`: under the pattern's variables, never its constructor head) or of a
 * `case` (its keys are data, and bind nothing).
 */
/** @param {XalStrset} bnd @param {boolean} patp @param {readonly unknown[]} stk @returns {readonly unknown[]} */
function xalUsesClauses(cs, bnd, patp, stk) {
  if ((!pairp(cs))) {
    return stk;
  } else {
    return xalUsesClauses(tail(cs), bnd, patp, (() => {
      const c = head(cs);
      if ((!pairp(c))) {
        return stk;
      } else {
        return xalUsesPush(xalListTail(c, 1n), (al_truthy(patp) ? xalSymSetLoop(xalPatVars(head(c)), bnd) : bnd), stk);
      }
    })());
  }
}

/** The variable positions of a match pattern: every element but a constructor head, which names a data variant. */
/** @returns {unknown} */
function xalPatVars(p) {
  if ((pairp(p) && symbolp(head(p)) && (!(head(p) === null)))) {
    return xalListTail(p, 1n);
  } else {
    return [p];
  }
}

/**
 * Lowercase names called in head position, as the compiler's `xa-mod-uses-loop` collects them: lexically bound names
 * (parameters, `let` / `bind` / `lambda` / `match` binders) and quoted data never count, while threading steps and
 * the unquoted parts of a quasiquote template do.
 */
/** @param {readonly unknown[]} stk @param {XalStrset} acc @returns {XalStrset} */
function xalUsesLoop(stk, acc) {
  if ((stk === null)) {
    return acc;
  } else {
    const it = head(stk);
    const x = head(it);
    const bnd = tail(it);
    const rem = tail(stk);
    const hn = (pairp(x) ? xalFormHead(x) : "");
    if ((!pairp(x))) {
      return xalUsesLoop(rem, acc);
    } else if (al_truthy(xalHead2P(hn, "quote", "__xa_vec_lit"))) {
      return xalUsesLoop(rem, acc);
    } else if (al_equal(hn, "quasiquote")) {
      return xalUsesLoop(xalUsesUnquotes([cons(xalListNth(x, 1n), 0n)], bnd, rem), acc);
    } else if ((al_truthy(xalHead2P(hn, "let", "let*")) || al_equal(hn, "par-let"))) {
      return xalUsesLoop(xalUsesLet(x, hn, bnd, rem), acc);
    } else if ((al_truthy(xalHead2P(hn, "lambda", "bind")) || al_equal(hn, "mv-let"))) {
      return xalUsesLoop(xalUsesPush(xalListTail(x, (al_equal(hn, "lambda") ? 2n : 3n)), xalSymSetLoop([xalListNth(x, 1n)], bnd), (al_equal(hn, "lambda") ? rem : xalUsesPush([xalListNth(x, 2n)], bnd, rem))), acc);
    } else if (al_truthy(xalHead2P(hn, "match", "recv-match"))) {
      return xalUsesLoop(xalUsesClauses(xalListTail(x, 2n), bnd, true, xalUsesPush([xalListNth(x, 1n)], bnd, rem)), acc);
    } else if (al_equal(hn, "case")) {
      return xalUsesLoop(xalUsesClauses(xalListTail(x, 2n), bnd, null, xalUsesPush([xalListNth(x, 1n)], bnd, rem)), acc);
    } else if (al_equal(hn, "cond")) {
      return xalUsesLoop(xalUsesCondClauses(xalListTail(x, 1n), bnd, rem), acc);
    } else if (al_truthy(xalHead2P(hn, "->>", "->"))) {
      return xalUsesLoop(xalUsesSteps(xalListTail(x, 1n), bnd, rem), acc);
    } else {
      const h = head(x);
      const nm = ((symbolp(h) && (!(h === null))) ? stringDowncase(al_str(h)) : null);
      const acc2 = (((nm === null) || bnd.has(nm)) ? acc : mapPut(acc, nm, true));
      return xalUsesLoop(xalUsesPush((pairp(h) ? x : xalListTail(x, 1n)), bnd, rem), acc2);
    }
  }
}

/**
 * Pushes a `let` family form: the body sees every binder, while a `let*` initializer sees only the binders before
 * it and a `let` or `par-let` initializer only the outer ones.
 */
/** @param {string} hn @param {XalStrset} bnd @param {readonly unknown[]} rem @returns {readonly unknown[]} */
function xalUsesLet(x, hn, bnd, rem) {
  const bs = xalListNth(x, 1n);
  const nb = xalBindNames(bs, bnd);
  return xalUsesLetInits(bs, al_equal(hn, "let*"), bnd, xalUsesPush(xalListTail(x, 2n), nb, rem));
}

/** Pushes each initializer of a binding list under the binders in scope for it. */
/** @param {boolean} seq @param {XalStrset} bnd @param {readonly unknown[]} stk @returns {readonly unknown[]} */
function xalUsesLetInits(bs, seq, bnd, stk) {
  if ((!pairp(bs))) {
    return stk;
  } else {
    return xalUsesLetInits(tail(bs), seq, (al_truthy(seq) ? xalBindOne(xalBindName(head(bs)), bnd) : bnd), xalUsesPush(xalListTail(head(bs), 1n), bnd, stk));
  }
}

/** Pushes vector template elements at the current quote depth rather than interpreting their list spine as syntax. */
/** @param {bigint} depth @param {readonly unknown[]} stk @returns {readonly unknown[]} */
function xalUsesQqElems(xs, depth, stk) {
  if ((xs === null)) {
    return stk;
  } else if (pairp(xs)) {
    return xalUsesQqElems(tail(xs), depth, cons(cons(head(xs), depth), stk));
  } else {
    return cons(cons(xs, depth), stk);
  }
}

/** Pushes only live, depth-zero unquotes onto the call-head stack under the surrounding lexical bindings. */
/** @param {readonly unknown[]} stk @param {XalStrset} bnd @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xalUsesUnquotes(stk, bnd, acc) {
  if ((stk === null)) {
    return acc;
  } else {
    const it = head(stk);
    const x = head(it);
    const depth = tail(it);
    const rem = tail(stk);
    if (vecp(x)) {
      return xalUsesUnquotes(xalUsesQqElems(xalVecOnto(x, al_wrap((al_len(x) - 1n)), null), depth, rem), bnd, acc);
    } else if ((!pairp(x))) {
      return xalUsesUnquotes(rem, bnd, acc);
    } else {
      const hn = xalFormHead(x);
      const args = tail(x);
      const unary = (pairp(args) && al_bool((tail(args) === null)));
      if (al_equal(hn, "__xa_vec_lit")) {
        return xalUsesUnquotes(xalUsesQqElems(args, depth, rem), bnd, acc);
      } else if ((al_truthy(unary) && al_equal(hn, "quasiquote"))) {
        return xalUsesUnquotes(cons(cons(head(args), al_wrap((depth + 1n))), rem), bnd, acc);
      } else if ((al_truthy(unary) && al_truthy(xalHead2P(hn, "unquote", "unquote-splicing")))) {
        if ((depth === 0n)) {
          return xalUsesUnquotes(rem, bnd, cons(cons(head(args), bnd), acc));
        } else {
          return xalUsesUnquotes(cons(cons(head(args), al_wrap((depth - 1n))), rem), bnd, acc);
        }
      } else {
        return xalUsesUnquotes(cons(cons(head(x), depth), cons(cons(args, depth), rem)), bnd, acc);
      }
    }
  }
}

/** Pushes the steps of a `->>` / `->` chain: a bare symbol step names the function the chain calls. */
/** @param {XalStrset} bnd @param {readonly unknown[]} stk @returns {readonly unknown[]} */
function xalUsesSteps(xs, bnd, stk) {
  if ((!pairp(xs))) {
    return stk;
  } else {
    return xalUsesSteps(tail(xs), bnd, (
      (symbolp(head(xs)) && (!(head(xs) === null)))
        ? cons(cons([head(xs)], bnd), stk)
        : cons(cons(head(xs), bnd), stk)
    ));
  }
}

/** Pushes every element of each `cond` clause: a clause is a test plus body forms, never a call. */
/** @param {XalStrset} bnd @param {readonly unknown[]} stk @returns {readonly unknown[]} */
function xalUsesCondClauses(cs, bnd, stk) {
  if ((!pairp(cs))) {
    return stk;
  } else {
    return xalUsesCondClauses(tail(cs), bnd, (pairp(head(cs)) ? xalUsesPush(head(cs), bnd, stk) : stk));
  }
}

/**
 * Body forms of a definition: the `-> <type>` return annotation and the effect tags after it name types and effects,
 * not calls, so the scanner starts after them.
 */
/** @returns {unknown} */
function xalDefBody(rest) {
  if ((!pairp(rest))) {
    return null;
  } else if ((symbolp(head(rest)) && al_equal(al_str(head(rest)), "->"))) {
    return xalDefBody(xalListTail(rest, 2n));
  } else if (al_truthy(xalEffFormP(head(rest)))) {
    return xalDefBody(tail(rest));
  } else {
    return rest;
  }
}

/** Whether a form is an effect tag (`!io`) or a list of them. */
/** @returns {boolean} */
function xalEffFormP(x) {
  if ((symbolp(x) && (!(x === null)))) {
    return xalBangNameP(al_str(x));
  } else if ((pairp(x) && symbolp(head(x)) && (!(head(x) === null)))) {
    return xalBangNameP(al_str(head(x)));
  } else {
    return null;
  }
}

/** Whether a symbol name starts with `!`. */
/** @param {string} s @returns {boolean} */
function xalBangNameP(s) {
  return (al_bool((al_len(s) > 1n)) && al_equal(al_sub(s, 0n, 1n), "!"));
}

/** Adds the lowercase parameter names of a definition header's parameter list to `bnd`. */
/** @param {XalStrset} bnd @returns {XalStrset} */
function xalParamNames(ps, bnd) {
  if ((!pairp(ps))) {
    return bnd;
  } else {
    return xalParamNames(tail(ps), (() => {
      const p = head(ps);
      if ((symbolp(p) && (!(p === null)))) {
        return mapPut(bnd, stringDowncase(al_str(p)), true);
      } else if ((pairp(p) && symbolp(head(p)) && (!(head(p) === null)))) {
        return mapPut(bnd, stringDowncase(al_str(head(p))), true);
      } else {
        return bnd;
      }
    })());
  }
}

/**
 * Call heads of one module-body form (see the compiler's `xa-mod-form-uses`): a definition's body under its
 * parameter names, an impl block's methods, a `defmacro` body raw, or a top-level expression.
 */
/** @param {XalStrset} acc @returns {XalStrset} */
function xalFormUses(f, acc) {
  const hn = xalFormHead(f);
  if ((al_truthy(xalHead2P(hn, "import", "export")) || al_equal(hn, "type"))) {
    return acc;
  } else if (al_truthy(xalHead2P(hn, "struct", "defstruct"))) {
    return xalUsesLoop(xalUsesSpecs(xalListTail(f, 2n), new Map(), null), acc);
  } else if (al_equal(hn, "data")) {
    return xalUsesLoop(xalUsesVariantSpecs(xalListTail(f, 2n), null), acc);
  } else if (al_equal(hn, "trait")) {
    return xalTraitUses(xalListTail(f, 2n), acc);
  } else if ((al_equal(hn, "defmacro") && pairp(tail(f)))) {
    return xalSymSetLoop([xalListTail(f, 2n)], acc);
  } else if (((al_truthy(xalHead2P(hn, "def", "def-")) || al_truthy(xalHead2P(hn, "defun", "defun-local"))) &&
    pairp(tail(f)))) {
    const bnd = xalParamNames(xalListNth(f, 2n), new Map());
    return xalUsesLoop(xalUsesPush(xalDefBody(xalListTail(f, 3n)), bnd, xalUsesSpecs(xalListNth(f, 2n), bnd, null)), acc);
  } else if ((al_equal(hn, "impl") && pairp(tail(f)))) {
    return xalImplUses(xalListTail(f, 2n), acc);
  } else {
    return xalUsesLoop([cons(f, new Map())], acc);
  }
}

/** Pushes the refinement predicate of each `(name type pred ...)` spec: a predicate is code, a type is not. */
/** @param {XalStrset} bnd @param {readonly unknown[]} stk @returns {readonly unknown[]} */
function xalUsesSpecs(ps, bnd, stk) {
  if ((!pairp(ps))) {
    return stk;
  } else {
    return xalUsesSpecs(tail(ps), bnd, (pairp(head(ps)) ? xalUsesPush(xalListTail(head(ps), 2n), bnd, stk) : stk));
  }
}

/** Pushes the refinement predicates of every variant's fields in a `data` declaration. */
/** @param {readonly unknown[]} stk @returns {readonly unknown[]} */
function xalUsesVariantSpecs(vs, stk) {
  if ((!pairp(vs))) {
    return stk;
  } else {
    return xalUsesVariantSpecs(tail(vs), (pairp(head(vs)) ? xalUsesSpecs(xalListTail(head(vs), 1n), new Map(), stk) : stk));
  }
}

/** Call heads of the default method bodies a trait declaration carries; its signatures declare no calls. */
/** @param {XalStrset} acc @returns {XalStrset} */
function xalTraitUses(ms, acc) {
  if ((!pairp(ms))) {
    return acc;
  } else {
    return xalTraitUses(tail(ms), (
      (pairp(head(ms)) &&
        symbolp(head(head(ms))) &&
        al_truthy((() => {
          const h = stringDowncase(al_str(head(head(ms))));
          return al_or(xalHead2P(h, "def", "def-"), () => xalHead2P(h, "defun", "defun-local"));
        })()))
        ? xalFormUses(head(ms), acc)
        : acc
    ));
  }
}

/** Call heads of an impl block's method definitions. */
/** @param {XalStrset} acc @returns {XalStrset} */
function xalImplUses(ms, acc) {
  if ((!pairp(ms))) {
    return acc;
  } else {
    return xalImplUses(tail(ms), (pairp(head(ms)) ? xalFormUses(head(ms), acc) : acc));
  }
}

/** Call heads of a whole module body. */
/** @param {XalStrset} acc @returns {XalStrset} */
function xalModBodyUses(body, acc) {
  if ((!pairp(body))) {
    return acc;
  } else {
    return xalModBodyUses(tail(body), xalFormUses(head(body), acc));
  }
}

/** Lowercase method names of the `(trait ...)` forms of a module body. */
/** @param {XalStrset} acc @returns {XalStrset} */
function xalModOwnMethods(body, acc) {
  if ((!pairp(body))) {
    return acc;
  } else {
    return xalModOwnMethods(tail(body), (
      al_equal(xalFormHead(head(body)), "trait")
        ? xalSymSetLoop(xalSpecHeads(xalListTail(head(body), 2n), null, null), acc)
        : acc
    ));
  }
}

/**
 * Method names a trait body declares: a signature names itself by its head, a default method by the name after
 * `def`, while a `:super` keyword and the supertrait spec that follows it name no method at all.
 */
/** @param {boolean} skip @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xalSpecHeads(ms, skip, acc) {
  if ((!pairp(ms))) {
    return acc;
  } else {
    const x = head(ms);
    const kw = (symbolp(x) ? ((!(x === null)) ? xalKwNameP(al_str(x)) : null) : null);
    const nm = ((al_truthy(skip) || al_truthy(kw)) ? null : xalTraitElemName(x));
    return xalSpecHeads(tail(ms), kw, ((nm === null) ? acc : cons(nm, acc)));
  }
}

/** Method name of one trait body element, or nil when it declares none. */
/** @returns {unknown} */
function xalTraitElemName(x) {
  if ((!pairp(x))) {
    return null;
  } else if ((!symbolp(head(x)))) {
    return null;
  } else if (al_truthy((() => {
    const h = stringDowncase(al_str(head(x)));
    return al_or(xalHead2P(h, "def", "def-"), () => xalHead2P(h, "defun", "defun-local"));
  })())) {
    const hdr = xalListNth(x, 1n);
    if (pairp(hdr)) {
      return head(hdr);
    } else {
      return hdr;
    }
  } else if ((stringFind(al_str(head(x)), "/", 0n) >= 0n)) {
    return null;
  } else {
    return head(x);
  }
}

/** Whether a symbol name is a keyword (`:super`). */
/** @param {string} s @returns {boolean} */
function xalKwNameP(s) {
  return (al_bool((al_len(s) > 1n)) && al_equal(al_sub(s, 0n, 1n), ":"));
}

/**
 * `(name . description)` of each definition, macro, struct, data or type a module body declares, generated struct
 * and ADT helpers included (`make-<s>`, `<s>-p`, `<s>-<field>`, `<s>-with-<field>`, variant constructors and their
 * accessors), matching the compiler's `xa-mod-scan-body` names.
 */
/** @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xalModLocalNames(body, acc) {
  if ((!pairp(body))) {
    return acc;
  } else {
    const f = head(body);
    const hn = xalFormHead(f);
    return xalModLocalNames(tail(body), (((al_truthy(xalHead2P(hn, "def", "def-")) ||
        al_truthy(xalHead2P(hn, "defun", "defun-local")) ||
        al_equal(hn, "defmacro")) &&
      pairp(tail(f))) ? xalNamedDef((pairp(head(tail(f))) ? head(head(tail(f))) : head(tail(f))), acc) : ((al_truthy(xalHead2P(hn, "struct", "defstruct")) && pairp(tail(f))) ? xalStructNames(xalDeclName(head(tail(f))), xalListTail(f, 2n), acc) : ((al_equal(hn, "data") && pairp(tail(f))) ? xalDataNames(xalDeclName(head(tail(f))), xalListTail(f, 2n), acc) : ((al_equal(hn, "type") && pairp(tail(f))) ? xalNamedDef(xalDeclSym(head(tail(f))), acc) : acc)))));
  }
}

/** Lowercase name of a `struct` / `data` / `type` header, which may carry type parameters. */
/** @returns {string} */
function xalDeclName(hdr) {
  const s = xalDeclSym(hdr);
  if (symbolp(s)) {
    return stringDowncase(al_str(s));
  } else {
    return "";
  }
}

/** Head symbol of a declaration header, plain or parameterized. */
function xalDeclSym(hdr) {
  if ((pairp(hdr) && symbolp(head(hdr)))) {
    return head(hdr);
  } else {
    return hdr;
  }
}

/** Records one declared name with its description, skipping anything that is not a symbol. */
/** @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xalNamedDef(s, acc) {
  if (((!symbolp(s)) || (s === null))) {
    return acc;
  } else {
    const nm = stringDowncase(al_str(s));
    return cons(cons(nm, ("the definition of " + nm)), acc);
  }
}

/** Records a struct's own name plus every helper its expansion generates. */
/** @param {string} nm @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xalStructNames(nm, fields, acc) {
  if ((al_len(nm) === 0n)) {
    return acc;
  } else {
    return xalFieldNames(nm, fields, cons(
      cons(nm, ("the definition of " + nm)),
      cons(
        cons(("make-" + nm), ("the definition of make-" + nm)),
        cons(cons((nm + "-p"), ("the definition of " + (nm + "-p"))), acc)
      )
    ));
  }
}

/** Records the accessor and updater of each struct field. */
/** @param {string} nm @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xalFieldNames(nm, fields, acc) {
  if ((!pairp(fields))) {
    return acc;
  } else {
    return xalFieldNames(nm, tail(fields), (() => {
      const fn = xalDeclName(head(fields));
      if ((al_len(fn) === 0n)) {
        return acc;
      } else {
        return cons(
          cons((nm + ("-" + fn)), ("the definition of " + (nm + ("-" + fn)))),
          cons(cons((nm + ("-with-" + fn)), ("the definition of " + (nm + ("-with-" + fn)))), acc)
        );
      }
    })());
  }
}

/** Records an ADT's own name, its predicate and every variant constructor, predicate and field accessor. */
/** @param {string} nm @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xalDataNames(nm, vars, acc) {
  if ((al_len(nm) === 0n)) {
    return acc;
  } else {
    return xalVariantNames(vars, cons(
      cons(nm, ("the definition of " + nm)),
      cons(cons((nm + "-p"), ("the definition of " + (nm + "-p"))), acc)
    ));
  }
}

/** Records one ADT variant's constructor, predicate and field accessors. */
/** @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xalVariantNames(vars, acc) {
  if ((!pairp(vars))) {
    return acc;
  } else {
    return xalVariantNames(tail(vars), (() => {
      const vn = (pairp(head(vars)) ? xalDeclName(head(head(vars))) : xalDeclName(head(vars)));
      if ((al_len(vn) === 0n)) {
        return acc;
      } else {
        return xalVariantFields(vn, xalListTail(head(vars), 1n), cons(
          cons(vn, ("the definition of " + vn)),
          cons(cons((vn + "-p"), ("the definition of " + (vn + "-p"))), acc)
        ));
      }
    })());
  }
}

/** Records the accessor of each ADT variant field; a variant has no `-with-` updater, unlike a struct field. */
/** @param {string} nm @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xalVariantFields(nm, fields, acc) {
  if ((!pairp(fields))) {
    return acc;
  } else {
    return xalVariantFields(nm, tail(fields), (() => {
      const fn = xalDeclName(head(fields));
      if ((al_len(fn) === 0n)) {
        return acc;
      } else {
        return cons(cons((nm + ("-" + fn)), ("the definition of " + (nm + ("-" + fn)))), acc);
      }
    })());
  }
}

/**
 * Owner map of module-scope captures across all unit sources: each name a `(module ...)` body binds unqualified (an
 * import, a definition or a macro, not its own trait methods) and also uses, as `name -> (unit . description)`, so a
 * top-level trait method of any unit named like it is rejected as the compiler's `xa-mod-chk-scope-traits` rejects it
 * within one unit. Read only when some unit declares a trait.
 */
/** @param {XalStrlist} paths @param {ReadonlyMap<string, XalStrlist>} modExps @param {bigint} i @param {ReadonlyMap<string, unknown>} acc @caps !fs-ro */
function xalScopeOwnerMap(paths, modExps, i, acc) {
  if ((paths === null)) {
    return acc;
  } else {
    const src = readFile(head(paths));
    const n = (stringp(src) ? al_len(src) : 0n);
    const r = (
      ((n > 0n) && (stringFind(stringDowncase(src), "module", 0n) >= 0n))
        ? tryParseLisp(al_sub(src, xalSkipShebang(src, n), n))
        : null
    );
    return xalScopeOwnerMap(tail(paths), modExps, al_wrap((i + 1n)), (
      ((!(r === null)) && al_eq(al_at(r, 0n), sym("ok")))
        ? xalUnitScopeOwners(al_at(r, 1n), modExps, i, acc)
        : acc
    ));
  }
}

/** Adds the module-scope bindings of each `(module ...)` form of one parsed unit to `acc` (see `xal-scope-owner-map`). */
/** @param {readonly unknown[]} forms @param {ReadonlyMap<string, XalStrlist>} modExps @param {bigint} i @param {ReadonlyMap<string, unknown>} acc @returns {ReadonlyMap<string, unknown>} */
function xalUnitScopeOwners(forms, modExps, i, acc) {
  if ((!pairp(forms))) {
    return acc;
  } else {
    const f = head(forms);
    return xalUnitScopeOwners(tail(forms), modExps, i, (
      (al_equal(xalFormHead(f), "module") &&
        pairp(tail(f)) &&
        symbolp(head(tail(f))) &&
        (!(head(tail(f)) === null)))
        ? (() => {
          const body = tail(tail(f));
          return xalPutScopeOwners(xalModImportNames(body, modExps, xalModLocalNames(body, null)), xalModBodyUses(body, new Map()), xalModOwnMethods(body, new Map()), stringDowncase(al_str(head(tail(f)))), i, acc);
        })()
        : acc
    ));
  }
}

/**
 * Records `name -> (unit . "<description> in module <m>")` for every binding of `binds` the module body uses and
 * that is not one of its own trait methods.
 */
/** @param {readonly unknown[]} binds @param {XalStrset} uses @param {XalStrset} own @param {string} mname @param {bigint} i @param {ReadonlyMap<string, unknown>} acc @returns {ReadonlyMap<string, unknown>} */
function xalPutScopeOwners(binds, uses, own, mname, i, acc) {
  if ((binds === null)) {
    return acc;
  } else {
    return xalPutScopeOwners(tail(binds), uses, own, mname, i, (() => {
      const nm = head(head(binds));
      if ((uses.has(nm) && (!own.has(nm)))) {
        return mapPut(acc, nm, cons(i, (tail(head(binds)) + " in module " + mname)));
      } else {
        return acc;
      }
    })());
  }
}

/** Collects unqualified names bound by top-level `(import ...)` forms using `mod-exps`. */
/** @param {readonly unknown[]} forms @param {ReadonlyMap<string, XalStrlist>} modExps @param {XalStrlist} acc @returns {XalStrlist} */
function xalImportNamesLoop(forms, modExps, acc) {
  if ((!pairp(forms))) {
    return acc;
  } else {
    const f = head(forms);
    if ((pairp(f) &&
      symbolp(head(f)) &&
      (!(head(f) === null)) &&
      al_equal(stringDowncase(al_str(head(f))), "import") &&
      pairp(tail(f)) &&
      symbolp(head(tail(f))) &&
      (!(head(tail(f)) === null)))) {
      const tname = stringDowncase(al_str(head(tail(f))));
      const op = xalImportOpts(tail(tail(f)), null, null, null);
      const hasAs = head(op);
      const hasOnly = head(tail(op));
      const onlySyms = tail(tail(op));
      if (al_truthy(hasAs)) {
        return xalImportNamesLoop(tail(forms), modExps, acc);
      } else if (al_truthy(hasOnly)) {
        return xalImportNamesLoop(tail(forms), modExps, xalSymNamesLower(onlySyms, acc));
      } else {
        return xalImportNamesLoop(tail(forms), modExps, xalStrPrepend(al_map_get_or(modExps, tname, null), acc));
      }
    } else {
      return xalImportNamesLoop(tail(forms), modExps, acc);
    }
  }
}

/** Unqualified imported names of one unit source (handles uppercase `IMPORT` and `|...|`-escaped spellings). */
/** @param {string} src @param {ReadonlyMap<string, XalStrlist>} modExps @returns {XalStrlist} */
function xalSrcUnqualImportNames(src, modExps) {
  if ((!((bytesFindByte(src, 0n, 124n) >= 0n) || (stringFind(stringDowncase(src), "import", 0n) >= 0n)))) {
    return null;
  } else {
    const n = al_len(src);
    const r = tryParseLisp(al_sub(src, xalSkipShebang(src, n), n));
    if (al_eq(al_at(r, 0n), sym("ok"))) {
      return xalImportNamesLoop(al_at(r, 1n), modExps, null);
    } else {
      return null;
    }
  }
}

/** Owner map of unqualified top-level imported names across all unit sources. Read only when some unit declares a trait. */
/** @param {XalStrlist} paths @param {ReadonlyMap<string, XalStrlist>} modExps @param {bigint} i @param {ReadonlyMap<string, bigint>} acc @caps !fs-ro */
function xalImportOwnerMap(paths, modExps, i, acc) {
  if ((paths === null)) {
    return acc;
  } else {
    const src = readFile(head(paths));
    return xalImportOwnerMap(tail(paths), modExps, al_wrap((i + 1n)), (stringp(src) ? xalPutOwner(xalSrcUnqualImportNames(src, modExps), i, acc) : acc));
  }
}

/** Records unit `i` as the owner of every name in `names`. */
/** @param {XalStrlist} names @param {bigint} i @param {ReadonlyMap<string, bigint>} acc @returns {ReadonlyMap<string, bigint>} */
function xalPutOwner(names, i, acc) {
  if ((names === null)) {
    return acc;
  } else {
    return xalPutOwner(tail(names), i, mapPut(acc, head(names), i));
  }
}

/**
 * Whether a unit's effective source is an authenticated `.xme` macro expansion rather than a user source file: only
 * those carry the compiler's module privacy record, and only their compile and interface entry points read one.
 */
/** @param {string} path @returns {boolean} */
function xalXmeSourceP(path) {
  const n = al_len(path);
  return ((n > 4n) ? stringEqAt(path, al_wrap((n - 4n)), ".xme") : null);
}

/** The `-xme` entry name for an authenticated macro expansion, or `fn` unchanged for a user source file. */
/** @param {string} fn @param {string} path @returns {string} */
function xalXmeCallFn(fn, path) {
  if (al_truthy(xalXmeSourceP(path))) {
    return (fn + "-xme");
  } else {
    return fn;
  }
}

/** Copies `(name -> unit-idx)` entries for `ks` from `src` into `dst`. */
/** @param {XalStrlist} ks @param {ReadonlyMap<string, bigint>} src @param {ReadonlyMap<string, bigint>} dst @returns {ReadonlyMap<string, bigint>} */
function xalMergeOwnerKeys(ks, src, dst) {
  if ((ks === null)) {
    return dst;
  } else {
    return xalMergeOwnerKeys(tail(ks), src, mapPut(dst, head(ks), (src.get(head(ks)) ?? null)));
  }
}

