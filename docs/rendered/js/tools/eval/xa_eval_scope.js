// [Alien pure view (js) | 38 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const al_str = (x) => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x) => (x ? true : null); // Alien predicates return true or null (nil)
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
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Tail of `x` after `n` elements, or nil when the structure runs out (improper lists included). */
/** @param {bigint} n @returns {unknown} */
function xaeListTail(x, n) {
  if ((!pairp(x))) {
    return null;
  } else if ((n <= 0n)) {
    return x;
  } else {
    return xaeListTail(tail(x), al_wrap((n - 1n)));
  }
}

/** Element `n` of `x`, or nil when `x` is shorter or improper. */
/** @param {bigint} n @returns {unknown} */
function xaeListNth(x, n) {
  const tl = xaeListTail(x, n);
  if (pairp(tl)) {
    return head(tl);
  } else {
    return null;
  }
}

/** Adds the lowercase names a `let`-style binding list binds to `bnd`, typed binders `((name T) init)` included. */
/** @param {XaeStrSet} bnd @returns {XaeStrSet} */
function xaeBindNames(bs, bnd) {
  if ((!pairp(bs))) {
    return bnd;
  } else {
    return xaeBindNames(tail(bs), xaeBindOne(xaeBindName(head(bs)), bnd));
  }
}

/** The name one binding pair binds, plain `(name init)` or typed `((name T) init)`, or nil. */
/** @returns {unknown} */
function xaeBindName(b) {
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
/** @param {XaeStrSet} bnd @returns {XaeStrSet} */
function xaeBindOne(nm, bnd) {
  if ((nm === null)) {
    return bnd;
  } else {
    return mapPut(bnd, stringDowncase(al_str(nm)), true);
  }
}

/** Pushes each element of `xs` onto the call-head work stack under binder set `bnd`. */
/** @param {XaeStrSet} bnd @param {readonly unknown[]} stk @returns {readonly unknown[]} */
function xaeUsesPush(xs, bnd, stk) {
  if ((!pairp(xs))) {
    return stk;
  } else {
    return xaeUsesPush(tail(xs), bnd, cons(cons(head(xs), bnd), stk));
  }
}

/**
 * Pushes each clause body of a `match` (`patp`: under the pattern's variables, never its constructor head) or of a
 * `case` (its keys are data, and bind nothing).
 */
/** @param {XaeStrSet} bnd @param {boolean} patp @param {readonly unknown[]} stk @returns {readonly unknown[]} */
function xaeUsesClauses(cs, bnd, patp, stk) {
  if ((!pairp(cs))) {
    return stk;
  } else {
    return xaeUsesClauses(tail(cs), bnd, patp, (() => {
      const c = head(cs);
      if ((!pairp(c))) {
        return stk;
      } else {
        return xaeUsesPush(xaeListTail(c, 1n), (al_truthy(patp) ? xaeSymSetLoop(xaePatVars(head(c)), bnd) : bnd), stk);
      }
    })());
  }
}

/** The variable positions of a match pattern: every element but a constructor head, which names a data variant. */
/** @returns {unknown} */
function xaePatVars(p) {
  if ((pairp(p) && symbolp(head(p)) && (!(head(p) === null)))) {
    return xaeListTail(p, 1n);
  } else {
    return [p];
  }
}

/**
 * Lowercase names called in head position, as the compiler's `xa-mod-uses-loop` collects them: lexically bound names
 * (parameters, `let` / `bind` / `lambda` / `match` binders) and quoted data never count, while threading steps and
 * the unquoted parts of a quasiquote template do.
 */
/** @param {readonly unknown[]} stk @param {XaeStrSet} acc @returns {XaeStrSet} */
function xaeUsesLoop(stk, acc) {
  if ((stk === null)) {
    return acc;
  } else {
    const it = head(stk);
    const x = head(it);
    const bnd = tail(it);
    const rem = tail(stk);
    const hn = (pairp(x) ? xaeTopHead(x) : "");
    if ((!pairp(x))) {
      return xaeUsesLoop(rem, acc);
    } else if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
      return xaeUsesLoop(rem, acc);
    } else if (al_equal(hn, "quasiquote")) {
      return xaeUsesLoop(xaeUsesUnquotes([cons(xaeListNth(x, 1n), 0n)], bnd, rem), acc);
    } else if ((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let"))) {
      return xaeUsesLoop(xaeUsesLet(x, hn, bnd, rem), acc);
    } else if ((al_equal(hn, "lambda") || al_equal(hn, "bind") || al_equal(hn, "mv-let"))) {
      return xaeUsesLoop(xaeUsesPush(xaeListTail(x, (al_equal(hn, "lambda") ? 2n : 3n)), xaeSymSetLoop([xaeListNth(x, 1n)], bnd), (al_equal(hn, "lambda") ? rem : xaeUsesPush([xaeListNth(x, 2n)], bnd, rem))), acc);
    } else if ((al_equal(hn, "match") || al_equal(hn, "recv-match"))) {
      return xaeUsesLoop(xaeUsesClauses(xaeListTail(x, 2n), bnd, true, xaeUsesPush([xaeListNth(x, 1n)], bnd, rem)), acc);
    } else if (al_equal(hn, "case")) {
      return xaeUsesLoop(xaeUsesClauses(xaeListTail(x, 2n), bnd, null, xaeUsesPush([xaeListNth(x, 1n)], bnd, rem)), acc);
    } else if (al_equal(hn, "cond")) {
      return xaeUsesLoop(xaeUsesCondClauses(xaeListTail(x, 1n), bnd, rem), acc);
    } else if ((al_equal(hn, "->>") || al_equal(hn, "->"))) {
      return xaeUsesLoop(xaeUsesSteps(xaeListTail(x, 1n), bnd, rem), acc);
    } else {
      const h = head(x);
      const nm = ((symbolp(h) && (!(h === null))) ? stringDowncase(al_str(h)) : null);
      const acc2 = (((nm === null) || bnd.has(nm)) ? acc : mapPut(acc, nm, true));
      return xaeUsesLoop(xaeUsesPush((pairp(h) ? x : xaeListTail(x, 1n)), bnd, rem), acc2);
    }
  }
}

/**
 * Pushes a `let` family form: the body sees every binder, while a `let*` initializer sees only the binders before
 * it and a `let` or `par-let` initializer only the outer ones.
 */
/** @param {string} hn @param {XaeStrSet} bnd @param {readonly unknown[]} rem @returns {readonly unknown[]} */
function xaeUsesLet(x, hn, bnd, rem) {
  const bs = xaeListNth(x, 1n);
  const nb = xaeBindNames(bs, bnd);
  return xaeUsesLetInits(bs, al_equal(hn, "let*"), bnd, xaeUsesPush(xaeListTail(x, 2n), nb, rem));
}

/** Pushes each initializer of a binding list under the binders in scope for it. */
/** @param {boolean} seq @param {XaeStrSet} bnd @param {readonly unknown[]} stk @returns {readonly unknown[]} */
function xaeUsesLetInits(bs, seq, bnd, stk) {
  if ((!pairp(bs))) {
    return stk;
  } else {
    return xaeUsesLetInits(tail(bs), seq, (al_truthy(seq) ? xaeBindOne(xaeBindName(head(bs)), bnd) : bnd), xaeUsesPush(xaeListTail(head(bs), 1n), bnd, stk));
  }
}

/** Pushes vector template elements at the current quote depth rather than interpreting their list spine as syntax. */
/** @param {bigint} depth @param {readonly unknown[]} stk @returns {readonly unknown[]} */
function xaeUsesQqElems(xs, depth, stk) {
  if ((xs === null)) {
    return stk;
  } else if (pairp(xs)) {
    return xaeUsesQqElems(tail(xs), depth, cons(cons(head(xs), depth), stk));
  } else {
    return cons(cons(xs, depth), stk);
  }
}

/** Pushes only live, depth-zero unquotes onto the call-head stack under the surrounding lexical bindings. */
/** @param {readonly unknown[]} stk @param {XaeStrSet} bnd @param {readonly unknown[]} acc @returns {readonly unknown[]} */
function xaeUsesUnquotes(stk, bnd, acc) {
  if ((stk === null)) {
    return acc;
  } else {
    const it = head(stk);
    const x = head(it);
    const depth = tail(it);
    const rem = tail(stk);
    if (vecp(x)) {
      return xaeUsesUnquotes(xaeMflPushVec(x, al_wrap((al_len(x) - 1n)), depth, rem), bnd, acc);
    } else if ((!pairp(x))) {
      return xaeUsesUnquotes(rem, bnd, acc);
    } else {
      const hn = xaeTopHead(x);
      const args = tail(x);
      const unary = (pairp(args) && al_bool((tail(args) === null)));
      if (al_equal(hn, "__xa_vec_lit")) {
        return xaeUsesUnquotes(xaeUsesQqElems(args, depth, rem), bnd, acc);
      } else if ((al_truthy(unary) && al_equal(hn, "quasiquote"))) {
        return xaeUsesUnquotes(cons(cons(head(args), al_wrap((depth + 1n))), rem), bnd, acc);
      } else if ((al_truthy(unary) && (al_equal(hn, "unquote") || al_equal(hn, "unquote-splicing")))) {
        if ((depth === 0n)) {
          return xaeUsesUnquotes(rem, bnd, cons(cons(head(args), bnd), acc));
        } else {
          return xaeUsesUnquotes(cons(cons(head(args), al_wrap((depth - 1n))), rem), bnd, acc);
        }
      } else {
        return xaeUsesUnquotes(cons(cons(head(x), depth), cons(cons(args, depth), rem)), bnd, acc);
      }
    }
  }
}

/** Pushes the steps of a `->>` / `->` chain: a bare symbol step names the function the chain calls. */
/** @param {XaeStrSet} bnd @param {readonly unknown[]} stk @returns {readonly unknown[]} */
function xaeUsesSteps(xs, bnd, stk) {
  if ((!pairp(xs))) {
    return stk;
  } else {
    return xaeUsesSteps(tail(xs), bnd, (
      (symbolp(head(xs)) && (!(head(xs) === null)))
        ? cons(cons([head(xs)], bnd), stk)
        : cons(cons(head(xs), bnd), stk)
    ));
  }
}

/** Pushes every element of each `cond` clause: a clause is a test plus body forms, never a call. */
/** @param {XaeStrSet} bnd @param {readonly unknown[]} stk @returns {readonly unknown[]} */
function xaeUsesCondClauses(cs, bnd, stk) {
  if ((!pairp(cs))) {
    return stk;
  } else {
    return xaeUsesCondClauses(tail(cs), bnd, (pairp(head(cs)) ? xaeUsesPush(head(cs), bnd, stk) : stk));
  }
}

/**
 * Body forms of a definition: the `-> <type>` return annotation and the effect tags after it name types and effects,
 * not calls, so the scanner starts after them.
 */
/** @returns {unknown} */
function xaeDefBody(rest) {
  if ((!pairp(rest))) {
    return null;
  } else if ((symbolp(head(rest)) && al_equal(al_str(head(rest)), "->"))) {
    return xaeDefBody(xaeListTail(rest, 2n));
  } else if (al_truthy(xaeEffFormP(head(rest)))) {
    return xaeDefBody(tail(rest));
  } else {
    return rest;
  }
}

/** Whether a form is an effect tag (`!io`) or a list of them. */
/** @returns {boolean} */
function xaeEffFormP(x) {
  if ((symbolp(x) && (!(x === null)))) {
    return xaeBangNameP(al_str(x));
  } else if ((pairp(x) && symbolp(head(x)) && (!(head(x) === null)))) {
    return xaeBangNameP(al_str(head(x)));
  } else {
    return null;
  }
}

/** Whether a symbol name starts with `!`. */
/** @param {string} s @returns {boolean} */
function xaeBangNameP(s) {
  return (al_bool((al_len(s) > 1n)) && al_equal(al_sub(s, 0n, 1n), "!"));
}

/** Adds the lowercase parameter names of a definition header's parameter list to `bnd`. */
/** @param {XaeStrSet} bnd @returns {XaeStrSet} */
function xaeParamNames(ps, bnd) {
  if ((!pairp(ps))) {
    return bnd;
  } else {
    return xaeParamNames(tail(ps), (() => {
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
 * Call heads of one module-body form (the compiler's `xa-mod-form-uses`): a definition's body under its parameter
 * names, an impl block's methods, a `defmacro` body raw, or a top-level expression.
 */
/** @param {XaeStrSet} acc @returns {XaeStrSet} */
function xaeFormUses(f, acc) {
  const hn = xaeTopHead(f);
  if ((al_equal(hn, "import") || al_equal(hn, "export") || al_equal(hn, "type"))) {
    return acc;
  } else if ((al_equal(hn, "struct") || al_equal(hn, "defstruct"))) {
    return xaeUsesLoop(xaeUsesSpecs(xaeListTail(f, 2n), new Map(), null), acc);
  } else if (al_equal(hn, "data")) {
    return xaeUsesLoop(xaeUsesVariantSpecs(xaeListTail(f, 2n), null), acc);
  } else if (al_equal(hn, "trait")) {
    return xaeTraitUses(xaeListTail(f, 2n), acc);
  } else if ((al_equal(hn, "defmacro") && pairp(tail(f)))) {
    return xaeSymSetLoop([xaeListTail(f, 2n)], acc);
  } else if (((al_equal(hn, "def") ||
      al_equal(hn, "def-") ||
      al_equal(hn, "defun") ||
      al_equal(hn, "defun-local")) &&
    pairp(tail(f)))) {
    const bnd = xaeParamNames(xaeListNth(f, 2n), new Map());
    return xaeUsesLoop(xaeUsesPush(xaeDefBody(xaeListTail(f, 3n)), bnd, xaeUsesSpecs(xaeListNth(f, 2n), bnd, null)), acc);
  } else if ((al_equal(hn, "impl") && pairp(tail(f)))) {
    return xaeModImplUses(xaeListTail(f, 2n), acc);
  } else {
    return xaeUsesLoop([cons(f, new Map())], acc);
  }
}

/** Pushes the refinement predicate of each `(name type pred ...)` spec: a predicate is code, a type is not. */
/** @param {XaeStrSet} bnd @param {readonly unknown[]} stk @returns {readonly unknown[]} */
function xaeUsesSpecs(ps, bnd, stk) {
  if ((!pairp(ps))) {
    return stk;
  } else {
    return xaeUsesSpecs(tail(ps), bnd, (pairp(head(ps)) ? xaeUsesPush(xaeListTail(head(ps), 2n), bnd, stk) : stk));
  }
}

/** Pushes the refinement predicates of every variant's fields in a `data` declaration. */
/** @param {readonly unknown[]} stk @returns {readonly unknown[]} */
function xaeUsesVariantSpecs(vs, stk) {
  if ((!pairp(vs))) {
    return stk;
  } else {
    return xaeUsesVariantSpecs(tail(vs), (pairp(head(vs)) ? xaeUsesSpecs(xaeListTail(head(vs), 1n), new Map(), stk) : stk));
  }
}

/** Call heads of the default method bodies a trait declaration carries; its signatures declare no calls. */
/** @param {XaeStrSet} acc @returns {XaeStrSet} */
function xaeTraitUses(ms, acc) {
  if ((!pairp(ms))) {
    return acc;
  } else {
    return xaeTraitUses(tail(ms), (
      (pairp(head(ms)) &&
        symbolp(head(head(ms))) &&
        al_truthy((() => {
          const h = stringDowncase(al_str(head(head(ms))));
          return (
            al_equal(h, "def") ||
            (al_equal(h, "def-") || (al_equal(h, "defun") || al_equal(h, "defun-local")))
          );
        })()))
        ? xaeFormUses(head(ms), acc)
        : acc
    ));
  }
}

/** Call heads of an impl block's method definitions. */
/** @param {XaeStrSet} acc @returns {XaeStrSet} */
function xaeModImplUses(ms, acc) {
  if ((!pairp(ms))) {
    return acc;
  } else {
    return xaeModImplUses(tail(ms), (pairp(head(ms)) ? xaeFormUses(head(ms), acc) : acc));
  }
}

/** Call heads of a whole module body. */
/** @param {XaeStrSet} acc @returns {XaeStrSet} */
function xaeModBodyUses(body, acc) {
  if ((!pairp(body))) {
    return acc;
  } else {
    return xaeModBodyUses(tail(body), xaeFormUses(head(body), acc));
  }
}

/** Lowercase method names of the `(trait ...)` forms in a module body, as a set. */
/** @param {XaeStrSet} acc @returns {XaeStrSet} */
function xaeModOwnTraitMethods(body, acc) {
  if ((!pairp(body))) {
    return acc;
  } else {
    return xaeModOwnTraitMethods(tail(body), (
      al_equal(xaeTopHead(head(body)), "trait")
        ? xaeModSpecHeadSet(xaeListTail(head(body), 2n), null, acc)
        : acc
    ));
  }
}

/**
 * Method names a trait body declares: a signature names itself by its head, a default method by the name after
 * `def`, while a `:super` keyword and the supertrait spec that follows it name no method at all.
 */
/** @param {boolean} skip @param {XaeStrSet} acc @returns {XaeStrSet} */
function xaeModSpecHeadSet(ms, skip, acc) {
  if ((!pairp(ms))) {
    return acc;
  } else {
    const x = head(ms);
    const kw = (symbolp(x) ? ((!(x === null)) ? xaeKwNameP(al_str(x)) : null) : null);
    const nm = ((al_truthy(skip) || al_truthy(kw)) ? null : xaeTraitElemName(x));
    return xaeModSpecHeadSet(tail(ms), kw, ((nm === null) ? acc : mapPut(acc, stringDowncase(al_str(nm)), true)));
  }
}

/** Method name of one trait body element, or nil when it declares none. */
/** @returns {unknown} */
function xaeTraitElemName(x) {
  if ((!pairp(x))) {
    return null;
  } else if ((!symbolp(head(x)))) {
    return null;
  } else if (al_truthy((() => {
    const h = stringDowncase(al_str(head(x)));
    return (
      al_equal(h, "def") ||
      (al_equal(h, "def-") || (al_equal(h, "defun") || al_equal(h, "defun-local")))
    );
  })())) {
    const hdr = xaeListNth(x, 1n);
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
function xaeKwNameP(s) {
  return (al_bool((al_len(s) > 1n)) && al_equal(al_sub(s, 0n, 1n), ":"));
}

/**
 * Adds each name of `ks` the body calls to `acc` as `name -> "<what> in module <mname>"`, skipping its own trait
 * methods (`own`); `pfx` is nil for the body's own definitions and macros or the module an import binds `ks` from.
 */
/** @param {XaeStrList} ks @param {XaeStrSet} own @param {XaeStrSet} uses @param {string} mname @param {XaeStrMap} acc @returns {XaeStrMap} */
function xaeModScopeBinds(ks, own, uses, pfx, mname, acc) {
  if ((ks === null)) {
    return acc;
  } else {
    return xaeModScopeBinds(tail(ks), own, uses, pfx, mname, (
      (own.has(head(ks)) || (!uses.has(head(ks))))
        ? acc
        : mapPut(acc, head(ks), (((pfx === null) ? ("the definition of " + head(ks)) : ("imported " + pfx + "/" + head(ks))) + " in module " + mname))
    ));
  }
}

/**
 * Adds the names each unqualified `(import ...)` clause of a module body binds and calls (`:only` names, or every
 * export when there is neither `:as` nor `:only`) to `acc` through `xae-mod-scope-binds`.
 */
/** @param {ReadonlyMap<string, readonly unknown[]>} modmap @param {XaeStrSet} uses @param {string} mname @param {XaeStrMap} acc @returns {XaeStrMap} */
function xaeModImportBinds(body, modmap, uses, mname, acc) {
  if ((!pairp(body))) {
    return acc;
  } else {
    const f = head(body);
    const tname = (
      (al_equal(xaeTopHead(f), "import") &&
        pairp(tail(f)) &&
        symbolp(head(tail(f))) &&
        (!(head(tail(f)) === null)))
        ? stringDowncase(al_str(head(tail(f))))
        : null
    );
    const mrec = ((tname === null) ? null : (modmap.get(tname) ?? null));
    const opts = (
      (mrec === null)
        ? null
        : xaeModParseImpOpts(tail(tail(f)), tname, al_at(mrec, 0n), null, new Map(), null)
    );
    const ks = (
      ((opts === null) || (!(al_at(opts, 0n) === null)))
        ? null
        : mapKeys((al_truthy(al_at(opts, 2n)) ? al_at(opts, 1n) : al_at(mrec, 0n)))
    );
    return xaeModImportBinds(tail(body), modmap, uses, mname, xaeModScopeBinds(ks, new Map(), uses, tname, mname, acc));
  }
}

/**
 * Every unqualified name the `(module ...)` bodies of `forms` bind and call, merged into one map
 * `name -> "<what> in module <m>"` for the trait-method capture checks.
 */
/** @param {ReadonlyMap<string, readonly unknown[]>} modmap @param {XaeStrMap} acc @returns {XaeStrMap} */
function xaeModScopeBindsAll(forms, modmap, acc) {
  if ((!pairp(forms))) {
    return acc;
  } else {
    const f = head(forms);
    const mname = (
      (al_equal(xaeTopHead(f), "module") &&
        pairp(tail(f)) &&
        symbolp(head(tail(f))) &&
        (!(head(tail(f)) === null)))
        ? stringDowncase(al_str(head(tail(f))))
        : null
    );
    const mrec = ((mname === null) ? null : (modmap.get(mname) ?? null));
    const body = ((mrec === null) ? null : tail(tail(f)));
    const uses = ((mrec === null) ? new Map() : xaeModBodyUses(body, new Map()));
    return xaeModScopeBindsAll(tail(forms), modmap, (
      (mrec === null)
        ? acc
        : xaeModImportBinds(body, modmap, uses, mname, xaeModScopeBinds(mapKeys(al_at(mrec, 1n)), xaeModOwnTraitMethods(body, new Map()), uses, null, mname, acc))
    ));
  }
}

/** First `(method . trait)` of the top-level traits of `forms` whose method name is a key of `binds`, or nil. */
/** @param {XaeStrMap} binds @returns {unknown} */
function xaeModTraitBindHit(forms, binds) {
  if ((!pairp(forms))) {
    return null;
  } else {
    const f = xaeUnwrapModTop(head(forms));
    const hit = (
      (al_equal(xaeTopHead(f), "trait") &&
        pairp(tail(f)) &&
        pairp(head(tail(f))) &&
        symbolp(head(head(tail(f)))))
        ? xaeTraitMacroHitMs(tail(tail(f)), stringDowncase(al_str(head(head(tail(f))))), binds)
        : null
    );
    if ((hit === null)) {
      return xaeModTraitBindHit(tail(forms), binds);
    } else {
      return hit;
    }
  }
}

/**
 * Rejects any top-level trait of `forms`, written or emitted by a macro wave, whose method name a module-scope
 * binding of `binds` takes and calls.
 */
/** @param {XaeStrMap} binds @returns {boolean} */
function xaeModChkScopeBinds(forms, binds) {
  if ((al_len(binds) === 0n)) {
    return true;
  } else {
    const hit = xaeModTraitBindHit(forms, binds);
    if ((hit === null)) {
      return true;
    } else {
      return xaeRaise(("Trait error: method " + head(hit) + " of trait " + tail(hit) + " collides with " + (binds.get(head(hit)) ?? null)));
    }
  }
}

/**
 * The private `(name . owning-module)` a lowercase name resolves to in `privmap`, or nil: an impl helper is as private
 * as the trait it implements and a `<mod>/<fn>__xat_<suffix>` specialization as `<mod>/<fn>` (`xa-mod-priv-hit`).
 */
/** @param {string} low @param {XaeStrMap} privmap @returns {unknown} */
function xaeModPrivHit(low, privmap) {
  const pmod = (privmap.get(low) ?? null);
  if ((!(pmod === null))) {
    return cons(low, pmod);
  } else {
    const tr = xaeXatHelperTrait(low);
    const cut = ((tr === null) ? xaeXatRfind(low, "__xat_") : -1n);
    if ((!(tr === null))) {
      if ((stringFind(tr, "/", 0n) >= 0n)) {
        return xaeModPrivHit(tr, privmap);
      } else {
        return null;
      }
    } else if (((cut > 0n) && (stringFind(low, "/", 0n) >= 0n))) {
      return xaeModPrivHit(al_sub(low, 0n, cut), privmap);
    } else {
      return null;
    }
  }
}

/** Pre-macro privacy audit checking that no form (including defmacro bodies) references another module's private symbols. */
function xaeModChkAllPrivsPre(forms, privmap) {
  if (((al_len(privmap) === 0n) || (forms === null))) {
    return true;
  } else {
    const f = head(forms);
    if ((pairp(f) && symbolp(head(f)))) {
      const hn = stringDowncase(al_str(head(f)));
      if ((al_equal(hn, "__xa_mod_top") &&
        pairp(tail(f)) &&
        pairp(tail(tail(f))) &&
        (tail(tail(tail(f))) === null))) {
        xaeModChkPrivStk([nth(2n, f)], privmap, head(tail(f)));
        return xaeModChkAllPrivsPre(tail(forms), privmap);
      } else if (((al_equal(hn, "def") ||
          al_equal(hn, "defun") ||
          al_equal(hn, "def-") ||
          al_equal(hn, "defun-local") ||
          al_equal(hn, "defmacro")) &&
        pairp(tail(f)) &&
        (!(xaeDefHdrName(head(tail(f))) === null)))) {
        const chk = (pairp(head(tail(f))) ? cons(tail(head(tail(f))), tail(tail(f))) : tail(tail(f)));
        xaeModChkPrivStk([chk], privmap, xaeModPrivOfFn(al_str(xaeDefHdrName(head(tail(f))))));
        return xaeModChkAllPrivsPre(tail(forms), privmap);
      } else if (((al_equal(hn, "struct") ||
          al_equal(hn, "defstruct") ||
          al_equal(hn, "data") ||
          al_equal(hn, "type")) &&
        pairp(tail(f)) &&
        (!(xaeDefHdrName(head(tail(f))) === null)))) {
        xaeModChkPrivStk([tail(tail(f))], privmap, xaeModPrivOfFn(al_str(xaeDefHdrName(head(tail(f))))));
        return xaeModChkAllPrivsPre(tail(forms), privmap);
      } else if (al_equal(hn, "export")) {
        xaeModChkExportPriv(tail(f), privmap);
        return xaeModChkAllPrivsPre(tail(forms), privmap);
      } else {
        xaeModChkPrivStk([f], privmap, null);
        return xaeModChkAllPrivsPre(tail(forms), privmap);
      }
    } else {
      xaeModChkPrivStk([f], privmap, null);
      return xaeModChkAllPrivsPre(tail(forms), privmap);
    }
  }
}

/**
 * Rejects a top-level `trait` (a macro-generated one included) whose name an unqualified top-level import binds,
 * exactly as module flattening rejects a written one (the compiler's `xa-umac-chk-trait-names`).
 */
/** @returns {boolean} */
function xaeTraitChkUnqualNames(forms, unqual) {
  if (((!pairp(forms)) || (al_len(unqual) === 0n))) {
    return true;
  } else {
    const f = xaeUnwrapModTop(head(forms));
    const tn = (
      (al_equal(xaeTopHead(f), "trait") &&
        pairp(tail(f)) &&
        pairp(head(tail(f))) &&
        symbolp(head(head(tail(f)))) &&
        (!(head(head(tail(f))) === null)))
        ? stringDowncase(al_str(head(head(tail(f)))))
        : null
    );
    const hit = ((tn === null) ? null : (unqual.get(tn) ?? null));
    if ((hit === null)) {
      return xaeTraitChkUnqualNames(tail(forms), unqual);
    } else {
      return xaeRaise(("Module error: top-level definition of " + tn + " conflicts with imported " + tail(hit)));
    }
  }
}

/** Extracts the owning module prefix from a qualified function name, or nil for top-level definitions. */
/** @param {string} fnm */
function xaeModPrivOfFn(fnm) {
  const low = stringDowncase(fnm);
  const sl = xaeModLastSlash(low, 0n, -1n);
  if ((sl < 0n)) {
    return null;
  } else {
    return al_sub(low, 0n, sl);
  }
}

