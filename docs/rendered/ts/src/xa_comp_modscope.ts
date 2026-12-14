// [Alien pure view (ts) | 158 fns, 0 structs | 17 effectful]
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
function al_vec_ref(v: any, i: any): any { // negative i counts from the end; out of range is an error
  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= v.length) throw new Error("Index out of bounds");
  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Lowercase method names of the `(trait ...)` forms in a module body, as an AVL set. */
export function xaModOwnTraitMethods(body: unknown, acc: unknown): unknown {
  if ((pairp(body) === null)) {
    return acc;
  } else {
    return xaModOwnTraitMethods(tail(body), (
      al_equal(xaMpmHead(head(body)), "trait")
        ? xaMpmPutSyms(xaModSpecHeads(xaListTailSafe(head(body), 2n), null, null), acc)
        : acc
    ));
  }
}

/**
 * Method names a trait body declares: a signature names itself by its head, a default method by the name after
 * `def`, while a `:super` keyword and the supertrait spec that follows it name no method at all.
 */
export function xaModSpecHeads(ms: unknown, skip: unknown, acc: unknown): unknown {
  if ((pairp(ms) === null)) {
    return acc;
  } else {
    const x = head(ms);
    const kw = (symbolp(x) ? ((!(x === null)) ? xaModKwNameP(al_str(x)) : null) : null);
    const nm = ((al_truthy(skip) || al_truthy(kw)) ? null : xaModTraitElemName(x));
    return xaModSpecHeads(tail(ms), kw, ((nm === null) ? acc : cons(nm, acc)));
  }
}

/** Method name of one trait body element, or nil when it declares none. */
export function xaModTraitElemName(x: unknown): unknown {
  if ((pairp(x) === null)) {
    return null;
  } else if ((symbolp(head(x)) === null)) {
    return null;
  } else if (al_truthy(xaStrIn(stringDowncase(al_str(head(x))), "def", "def-", "defun", "defun-local"))) {
    return xaDefHdrName(xaListNthSafe(x, 1n));
  } else if ((stringFind(al_str(head(x)), "/", 0n) >= 0n)) {
    return null;
  } else {
    return head(x);
  }
}

/** Whether a symbol name is a keyword (`:super`). */
export function xaModKwNameP(s: unknown): unknown {
  return (al_bool((al_len(s) > 1n)) && al_equal(al_sub(s, 0n, 1n), ":"));
}

/** Tail of `x` after `n` elements, or nil when the structure runs out (improper lists included). */
export function xaListTailSafe(x: unknown, n: unknown): unknown {
  if ((pairp(x) === null)) {
    return null;
  } else if ((n <= 0n)) {
    return x;
  } else {
    return xaListTailSafe(tail(x), (n - 1n));
  }
}

/** Element `n` of `x`, or nil when `x` is shorter or improper. */
export function xaListNthSafe(x: unknown, n: unknown): unknown {
  const tl = xaListTailSafe(x, n);
  if (pairp(tl)) {
    return head(tl);
  } else {
    return null;
  }
}

/** Adds the lowercase names a `let`-style binding list binds to `bnd`, typed binders `((name T) init)` included. */
export function xaModUsesBindNames(bs: unknown, bnd: unknown): unknown {
  if ((pairp(bs) === null)) {
    return bnd;
  } else {
    return xaModUsesBindNames(tail(bs), xaModUsesBindOne(xaModUsesBindName(head(bs)), bnd));
  }
}

/** The name one binding pair binds, plain `(name init)` or typed `((name T) init)`, or nil. */
export function xaModUsesBindName(b: unknown): unknown {
  if ((pairp(b) === null)) {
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
export function xaModUsesBindOne(nm: unknown, bnd: unknown): unknown {
  if ((nm === null)) {
    return bnd;
  } else {
    return xaAvlPut(stringDowncase(al_str(nm)), true, bnd);
  }
}

/** Adds every lowercase symbol of a parameter list to `bnd`. */
export function xaModUsesPatNames(stk: unknown, bnd: unknown): unknown {
  if ((stk === null)) {
    return bnd;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if ((symbolp(x) && (!(x === null)))) {
      return xaModUsesPatNames(rem, xaAvlPut(stringDowncase(al_str(x)), true, bnd));
    } else if (pairp(x)) {
      return xaModUsesPatNames(cons(head(x), cons(tail(x), rem)), bnd);
    } else {
      return xaModUsesPatNames(rem, bnd);
    }
  }
}

/** Queues sub-patterns and adds record pun binders from record pattern field items `fs` without throwing on malformed input. */
export function xaModPatRecFields(fs: unknown, stk: unknown, bnd: unknown): unknown {
  if ((pairp(fs) === null)) {
    return cons(stk, bnd);
  } else {
    const it = head(fs);
    const n = ((pairp(it) && al_truthy(xaProperListP(it))) ? xaListLen(it) : 0n);
    if (al_equal(n, 1n)) {
      const ks = xaRecKwName(head(it));
      if ((ks === null)) {
        return xaModPatRecFields(tail(fs), stk, bnd);
      } else {
        const nm = stringDowncase(al_sub(ks, 1n, al_len(ks)));
        return xaModPatRecFields(tail(fs), stk, (al_truthy(xaStrIn(nm, "_", "nil", "t")) ? bnd : xaAvlPut(nm, true, bnd)));
      }
    } else if (al_equal(n, 2n)) {
      return xaModPatRecFields(tail(fs), cons(nth(1n, it), stk), bnd);
    } else if ((al_equal(n, 3n) || al_equal(n, 4n))) {
      return xaModPatRecFields(tail(fs), cons(nth(2n, it), stk), bnd);
    } else {
      return xaModPatRecFields(tail(fs), stk, bnd);
    }
  }
}

/**
 * Explicit-stack walk extracting every lowercase binder name of pattern worklist `stk` into AVL set `bnd`
 * (handling `record` puns/defaults, `(: p T)` type patterns, and skipping `quote`, `__xa_vec_lit`, and `_`/`nil`/`t`).
 */
export function xaModPatBindLoop(stk: unknown, bnd: unknown): unknown {
  if ((stk === null)) {
    return bnd;
  } else {
    const p = head(stk);
    const rem = tail(stk);
    if (((p === null) || al_eq(p, true) || numberp(p) || stringp(p))) {
      return xaModPatBindLoop(rem, bnd);
    } else if (symbolp(p)) {
      const sn = stringDowncase(al_str(p));
      return xaModPatBindLoop(rem, (al_truthy(xaStrIn(sn, "_", "nil", "t")) ? bnd : xaAvlPut(sn, true, bnd)));
    } else if (pairp(p)) {
      const hn = ((symbolp(head(p)) && (!(head(p) === null))) ? stringDowncase(al_str(head(p))) : "");
      if (al_truthy(xaStrIn(hn, "quote", "__xa_vec_lit"))) {
        return xaModPatBindLoop(rem, bnd);
      } else if (al_equal(hn, ":")) {
        return xaModPatBindLoop((pairp(tail(p)) ? cons(nth(1n, p), rem) : rem), bnd);
      } else if (al_equal(hn, "record")) {
        const pr = xaModPatRecFields(tail(p), rem, bnd);
        return xaModPatBindLoop(head(pr), tail(pr));
      } else {
        return xaModPatBindLoop(xaModPushAny(tail(p), rem), bnd);
      }
    } else {
      return xaModPatBindLoop(rem, bnd);
    }
  }
}

/** Adds the binder names of one match clause pattern `pat` to `bnd` (bare top-level `else` catch-all binds nothing). */
export function xaModClausePatBindAvl(pat: unknown, bnd: unknown): unknown {
  if ((symbolp(pat) && (!(pat === null)) && al_equal(stringDowncase(al_str(pat)), "else"))) {
    return bnd;
  } else {
    return xaModPatBindLoop([pat], bnd);
  }
}

/** Pushes each element of `xs` onto the call-head work stack under binder set `bnd`. */
export function xaModUsesPush(xs: unknown, bnd: unknown, stk: unknown): unknown {
  if ((pairp(xs) === null)) {
    return stk;
  } else {
    return xaModUsesPush(tail(xs), bnd, cons(cons(head(xs), bnd), stk));
  }
}

/**
 * Pushes each clause body of a `match` / `recv-match` (`patp`: under the pattern's variables, with `(:after ms)`
 * timeouts when `isrecv` and record defaults scanned under outer `bnd`) or of a `case` (keys are data).
 */
export function xaModUsesClauses(cs: unknown, bnd: unknown, patp: unknown, isrecv: unknown, stk: unknown): unknown {
  if ((pairp(cs) === null)) {
    return stk;
  } else {
    return xaModUsesClauses(tail(cs), bnd, patp, isrecv, (() => {
      const c = head(cs);
      if ((pairp(c) === null)) {
        return stk;
      } else if ((al_truthy(isrecv) &&
        pairp(head(c)) &&
        symbolp(head(head(c))) &&
        al_equal(stringDowncase(al_str(head(head(c)))), ":after") &&
        pairp(tail(head(c))))) {
        return xaModUsesPush(xaListTailSafe(c, 1n), bnd, cons(cons(nth(1n, head(c)), bnd), stk));
      } else {
        return xaModUsesPush(xaListTailSafe(c, 1n), (al_truthy(patp) ? xaModClausePatBindAvl(head(c), bnd) : bnd), (al_truthy(patp) ? xaModUsesPush(xaMpatDfltExprs(head(c)), bnd, stk) : stk));
      }
    })());
  }
}

/** Pushes `if-some` / `when-some` sequential initializers, then-branch (under new binders), and optional else (outer `bnd`). */
export function xaModUsesSome(x: unknown, hn: unknown, bnd: unknown, rem: unknown): unknown {
  const spec = xaListNthSafe(x, 1n);
  const bs = ((pairp(spec) && symbolp(head(spec))) ? [spec] : spec);
  const nb = xaModUsesBindNames(bs, bnd);
  const rest = xaListTailSafe(x, 2n);
  const s0 = (
    al_equal(hn, "if-some")
      ? (() => {
        const s1 = ((pairp(rest) && pairp(tail(rest))) ? cons(cons(nth(1n, rest), bnd), rem) : rem);
        if (pairp(rest)) {
          return cons(cons(head(rest), nb), s1);
        } else {
          return s1;
        }
      })()
      : xaModUsesPush(rest, nb, rem)
  );
  return xaModUsesLetInits(bs, true, bnd, s0);
}

/** Pushes `if-match` / `when-match` scrutinee, record defaults, then/body (under pattern binders), and optional else (outer `bnd`). */
export function xaModUsesIfmatch(x: unknown, hn: unknown, bnd: unknown, rem: unknown): unknown {
  const pat = xaListNthSafe(x, 1n);
  const scr = xaListNthSafe(x, 2n);
  const rest = xaListTailSafe(x, 3n);
  const nb = xaModPatBindLoop([pat], bnd);
  const s0 = (
    al_equal(hn, "if-match")
      ? (() => {
        const s1 = ((pairp(rest) && pairp(tail(rest))) ? cons(cons(nth(1n, rest), bnd), rem) : rem);
        if (pairp(rest)) {
          return cons(cons(head(rest), nb), s1);
        } else {
          return s1;
        }
      })()
      : xaModUsesPush(rest, nb, rem)
  );
  return cons(cons(scr, bnd), xaModUsesPush(xaMpatDfltExprs(pat), bnd, s0));
}

/**
 * Lowercase names called in head position by the work stack's expressions, as an AVL set. Lexically bound names
 * (parameters, `let` / `bind` / `lambda` / `match` / `if-some` / `if-match` binders) and quoted data never count:
 * only a call of a free name can be captured by a module-scope binding of that name. Threading steps (`->>`, `->`)
 * name functions in argument position, and `quasiquote` templates are code wherever they unquote, so both are scanned.
 */
export function xaModUsesLoop(stk: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else {
    const it = head(stk);
    const x = head(it);
    const bnd = tail(it);
    const rem = tail(stk);
    const hn = (pairp(x) ? xaMpmHead(x) : "");
    if ((pairp(x) === null)) {
      return xaModUsesLoop(rem, acc);
    } else if (al_truthy(xaStrIn(hn, "quote", "__xa_vec_lit"))) {
      return xaModUsesLoop(rem, acc);
    } else if (al_equal(hn, "quasiquote")) {
      return xaModUsesLoop(xaModUsesPush(xaChkPushQqUnqRaw([cons(xaListNthSafe(x, 1n), 0n)], null), bnd, rem), acc);
    } else if (al_truthy(xaStrIn(hn, "let", "let*", "par-let"))) {
      return xaModUsesLoop(xaModUsesLet(x, hn, bnd, rem), acc);
    } else if (al_truthy(xaStrIn(hn, "lambda", "bind", "mv-let"))) {
      return xaModUsesLoop(xaModUsesPush(xaListTailSafe(x, (al_equal(hn, "lambda") ? 2n : 3n)), xaModUsesPatNames([xaListNthSafe(x, 1n)], bnd), (al_equal(hn, "lambda") ? rem : xaModUsesPush([xaListNthSafe(x, 2n)], bnd, rem))), acc);
    } else if (al_equal(hn, "match")) {
      return xaModUsesLoop(xaModUsesClauses(xaListTailSafe(x, 2n), bnd, true, null, xaModUsesPush([xaListNthSafe(x, 1n)], bnd, rem)), acc);
    } else if (al_equal(hn, "recv-match")) {
      return xaModUsesLoop(xaModUsesClauses(xaListTailSafe(x, 1n), bnd, true, true, rem), acc);
    } else if (al_truthy(xaStrIn(hn, "if-some", "when-some"))) {
      return xaModUsesLoop(xaModUsesSome(x, hn, bnd, rem), acc);
    } else if (al_truthy(xaStrIn(hn, "if-match", "when-match"))) {
      return xaModUsesLoop(xaModUsesIfmatch(x, hn, bnd, rem), acc);
    } else if (al_equal(hn, "case")) {
      return xaModUsesLoop(xaModUsesClauses(xaListTailSafe(x, 2n), bnd, null, null, xaModUsesPush([xaListNthSafe(x, 1n)], bnd, rem)), acc);
    } else if (al_equal(hn, "cond")) {
      return xaModUsesLoop(xaModUsesCondClauses(xaListTailSafe(x, 1n), bnd, rem), acc);
    } else if (al_truthy(xaStrIn(hn, "->>", "->"))) {
      return xaModUsesLoop(xaModUsesSteps(xaListTailSafe(x, 1n), bnd, rem), acc);
    } else {
      const h = head(x);
      const nm = ((symbolp(h) && (!(h === null))) ? stringDowncase(al_str(h)) : null);
      const acc2 = (((nm === null) || (!(xaSbHasP(nm, bnd) === null))) ? acc : xaAvlPut(nm, true, acc));
      return xaModUsesLoop(xaModUsesPush((pairp(h) ? x : xaListTailSafe(x, 1n)), bnd, rem), acc2);
    }
  }
}

/**
 * Pushes a `let` family form: the body sees every binder, while a `let*` initializer sees only the binders before
 * it and a `let` or `par-let` initializer only the outer ones.
 */
export function xaModUsesLet(x: unknown, hn: unknown, bnd: unknown, rem: unknown): unknown {
  const bs = xaListNthSafe(x, 1n);
  const nb = xaModUsesBindNames(bs, bnd);
  return xaModUsesLetInits(bs, al_equal(hn, "let*"), bnd, xaModUsesPush(xaListTailSafe(x, 2n), nb, rem));
}

/** Pushes each initializer of a binding list under the binders in scope for it. */
export function xaModUsesLetInits(bs: unknown, seq: unknown, bnd: unknown, stk: unknown): unknown {
  if ((pairp(bs) === null)) {
    return stk;
  } else {
    return xaModUsesLetInits(tail(bs), seq, (al_truthy(seq) ? xaModUsesBindOne(xaModUsesBindName(head(bs)), bnd) : bnd), xaModUsesPush(xaListTailSafe(head(bs), 1n), bnd, stk));
  }
}

/** Pushes the steps of a `->>` / `->` chain: a bare symbol step names the function the chain calls. */
export function xaModUsesSteps(xs: unknown, bnd: unknown, stk: unknown): unknown {
  if ((pairp(xs) === null)) {
    return stk;
  } else {
    return xaModUsesSteps(tail(xs), bnd, (
      (symbolp(head(xs)) && (!(head(xs) === null)))
        ? cons(cons([head(xs)], bnd), stk)
        : cons(cons(head(xs), bnd), stk)
    ));
  }
}

/** Pushes every element of each `cond` clause: a clause is a test plus body forms, never a call. */
export function xaModUsesCondClauses(cs: unknown, bnd: unknown, stk: unknown): unknown {
  if ((pairp(cs) === null)) {
    return stk;
  } else {
    return xaModUsesCondClauses(tail(cs), bnd, (pairp(head(cs)) ? xaModUsesPush(head(cs), bnd, stk) : stk));
  }
}

/**
 * Body forms of a definition: the `-> <type>` return annotation and the effect tags that follow it name types and
 * effects, not calls, so the scanner starts after them.
 */
export function xaModDefBody(rest: unknown): unknown {
  if ((pairp(rest) === null)) {
    return null;
  } else if ((symbolp(head(rest)) && al_equal(al_str(head(rest)), "->"))) {
    return xaModDefBody(xaListTailSafe(rest, 2n));
  } else if (al_truthy(xaModEffFormP(head(rest)))) {
    return xaModDefBody(tail(rest));
  } else {
    return rest;
  }
}

/** Whether a form is an effect tag (`!io`) or a list of them. */
export function xaModEffFormP(x: unknown): unknown {
  if ((symbolp(x) && (!(x === null)))) {
    return xaModBangNameP(al_str(x));
  } else if ((pairp(x) && symbolp(head(x)) && (!(head(x) === null)))) {
    return xaModBangNameP(al_str(head(x)));
  } else {
    return null;
  }
}

/** Whether a symbol name starts with `!`. */
export function xaModBangNameP(s: unknown): unknown {
  return (al_bool((al_len(s) > 1n)) && al_equal(al_sub(s, 0n, 1n), "!"));
}

/** Adds the lowercase parameter names of a definition header's parameter list to `bnd`. */
export function xaModUsesParamNames(ps: unknown, bnd: unknown): unknown {
  if ((pairp(ps) === null)) {
    return bnd;
  } else {
    return xaModUsesParamNames(tail(ps), (() => {
      const p = head(ps);
      if ((symbolp(p) && (!(p === null)))) {
        return xaAvlPut(stringDowncase(al_str(p)), true, bnd);
      } else if ((pairp(p) && symbolp(head(p)) && (!(head(p) === null)))) {
        return xaAvlPut(stringDowncase(al_str(head(p))), true, bnd);
      } else {
        return bnd;
      }
    })());
  }
}

/**
 * Call heads of one module-body form: a definition's body under its parameter names, an impl block's methods, or a
 * top-level expression. A `defmacro` body is walked raw (every symbol of a template can become a call head), and
 * declarations and `import` / `export` clauses name nothing the body calls.
 */
export function xaModFormUses(f: unknown, acc: unknown): unknown {
  const hn = xaMpmHead(f);
  if (al_truthy(xaStrIn(hn, "import", "export", "type"))) {
    return acc;
  } else if (al_truthy(xaStrIn(hn, "struct", "defstruct"))) {
    return xaModUsesLoop(xaModUsesSpecs(xaListTailSafe(f, 2n), null, null), acc);
  } else if (al_equal(hn, "data")) {
    return xaModUsesLoop(xaModUsesVariantSpecs(xaListTailSafe(f, 2n), null), acc);
  } else if (al_equal(hn, "trait")) {
    return xaModTraitUses(xaListTailSafe(f, 2n), acc);
  } else if ((al_equal(hn, "defmacro") && pairp(tail(f)))) {
    return xaMpmSymSetLoop([xaListTailSafe(f, 2n)], acc);
  } else if ((al_truthy(xaStrIn(hn, "def", "def-", "defun", "defun-local")) && pairp(tail(f)))) {
    const bnd = xaModUsesParamNames(xaListNthSafe(f, 2n), null);
    return xaModUsesLoop(xaModUsesPush(xaModDefBody(xaListTailSafe(f, 3n)), bnd, xaModUsesSpecs(xaListNthSafe(f, 2n), bnd, null)), acc);
  } else if ((al_equal(hn, "impl") && pairp(tail(f)))) {
    return xaModImplUses(xaListTailSafe(f, 2n), acc);
  } else {
    return xaModUsesLoop([cons(f, null)], acc);
  }
}

/** Pushes the refinement predicate of each `(name type pred ...)` spec: a predicate is code, a type is not. */
export function xaModUsesSpecs(ps: unknown, bnd: unknown, stk: unknown): unknown {
  if ((pairp(ps) === null)) {
    return stk;
  } else {
    return xaModUsesSpecs(tail(ps), bnd, (pairp(head(ps)) ? xaModUsesPush(xaListTailSafe(head(ps), 2n), bnd, stk) : stk));
  }
}

/** Pushes the refinement predicates of every variant's fields in a `data` declaration. */
export function xaModUsesVariantSpecs(vs: unknown, stk: unknown): unknown {
  if ((pairp(vs) === null)) {
    return stk;
  } else {
    return xaModUsesVariantSpecs(tail(vs), (pairp(head(vs)) ? xaModUsesSpecs(xaListTailSafe(head(vs), 1n), null, stk) : stk));
  }
}

/** Call heads of the default method bodies a trait declaration carries; its signatures declare no calls. */
export function xaModTraitUses(ms: unknown, acc: unknown): unknown {
  if ((pairp(ms) === null)) {
    return acc;
  } else {
    return xaModTraitUses(tail(ms), (
      (pairp(head(ms)) &&
        symbolp(head(head(ms))) &&
        al_truthy(xaStrIn(stringDowncase(al_str(head(head(ms)))), "def", "def-", "defun", "defun-local")))
        ? xaModFormUses(head(ms), acc)
        : acc
    ));
  }
}

/** Call heads of an impl block's method definitions. */
export function xaModImplUses(ms: unknown, acc: unknown): unknown {
  if ((pairp(ms) === null)) {
    return acc;
  } else {
    return xaModImplUses(tail(ms), (pairp(head(ms)) ? xaModFormUses(head(ms), acc) : acc));
  }
}

/** Call heads of a whole module body. */
export function xaModBodyUses(body: unknown, acc: unknown): unknown {
  if ((pairp(body) === null)) {
    return acc;
  } else {
    return xaModBodyUses(tail(body), xaModFormUses(head(body), acc));
  }
}

/**
 * Adds each name of `ks` the module body calls to `acc` as `name -> "<what> in module <mname>"`, skipping the
 * methods of its own traits (`own`), which shadow a top-level trait's method of the same name by design; `pfx` is
 * nil for the body's own definitions and macros or the module an unqualified import binds `ks` from.
 */
export function xaModScopeBinds(ks: unknown, own: unknown, uses: unknown, pfx: unknown, mname: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    return xaModScopeBinds(tail(ks), own, uses, pfx, mname, (
      (al_truthy(xaSbHasP(head(ks), own)) || (xaSbHasP(head(ks), uses) === null))
        ? acc
        : xaAvlPut(
          head(ks),
          (((pfx === null) ? ("the definition of " + head(ks)) : ("imported " + (pfx + ("/" + head(ks))))) + (" in module " + mname)),
          acc
        )
    ));
  }
}

/**
 * Adds the names each unqualified `(import ...)` clause of a module body binds and calls (`:only` names, or every
 * export when there is neither `:as` nor `:only`) to `acc` through `xa-mod-scope-binds`.
 */
export function xaModImportBinds(body: unknown, modmap: unknown, uses: unknown, mname: unknown, acc: unknown): unknown {
  if ((pairp(body) === null)) {
    return acc;
  } else {
    const f = head(body);
    const tname = (
      (al_equal(xaMpmHead(f), "import") && pairp(tail(f)) && symbolp(nth(1n, f)))
        ? stringDowncase(al_str(nth(1n, f)))
        : null
    );
    const mhit = ((tname === null) ? null : xaAvlGet(tname, modmap));
    const expmap = ((mhit === null) ? null : nth(0n, tail(mhit)));
    const opts = ((mhit === null) ? null : xaModParseImpOpts(tail(tail(f)), tname, expmap, null, null, null));
    const ks = (
      ((opts === null) || (!(nth(0n, opts) === null)))
        ? null
        : xaAvlKeysStk([(al_truthy(nth(2n, opts)) ? nth(1n, opts) : expmap)], null)
    );
    return xaModImportBinds(tail(body), modmap, uses, mname, xaModScopeBinds(ks, null, uses, tname, mname, acc));
  }
}

/**
 * Every unqualified name the `(module ...)` bodies of `forms` bind and call, merged into one map
 * `name -> "<what> in module <m>"` for the trait-method capture checks.
 */
export function xaModScopeBindsAll(forms: unknown, modmap: unknown, acc: unknown): unknown {
  if ((pairp(forms) === null)) {
    return acc;
  } else {
    const f = head(forms);
    const mname = (
      (al_equal(xaMpmHead(f), "module") && pairp(tail(f)) && symbolp(nth(1n, f)))
        ? stringDowncase(al_str(nth(1n, f)))
        : null
    );
    const mhit = ((mname === null) ? null : xaAvlGet(mname, modmap));
    const body = ((mhit === null) ? null : tail(tail(f)));
    const uses = ((mhit === null) ? null : xaModBodyUses(body, null));
    return xaModScopeBindsAll(tail(forms), modmap, (
      (uses === null)
        ? acc
        : xaModImportBinds(body, modmap, uses, mname, xaModScopeBinds(xaAvlKeysStk([nth(1n, tail(mhit))], null), xaModOwnTraitMethods(body, null), uses, null, mname, acc))
    ));
  }
}

/**
 * Module-scope bindings of a unit's own modules, collected before macro expansion flattens them so every wave's
 * macro-generated top-level `(trait ...)` is checked against them too (`xa-umac-chk-scope-traits`).
 */
export function xaModScopeBindMap(forms: unknown, ifm: unknown): unknown {
  const outerTypes = xaModIfmTypes(ifm, null);
  const seedMods = xaModIfmMods(ifm, null);
  const globalTypes = xaModPrescanTypes(forms, outerTypes);
  const globalDecls = xaModPutTdecls(xaAvlKeysStk([globalTypes], null), globalTypes, null);
  const modExptyps = xaModPrescanModExptyps(forms, xaModSeedExptyps(xaAvlKeysStk([seedMods], null), seedMods, null));
  const col = xaModCollectLoop(forms, seedMods, null, null, null, globalDecls, modExptyps);
  return xaModScopeBindsAll(forms, nth(0n, col), null);
}

/**
 * A trait method visible in a module body (a top-level trait's, or one a sibling interface seeds) may not be called
 * there under a name an unqualified binding of that body takes (a definition, a macro or an unqualified import),
 * exactly as at the top level: the binding would silently capture the call.
 */
export function xaModChkScopeTraits(forms: unknown, ifm: unknown, modmap: unknown): unknown {
  const binds = ((modmap === null) ? null : xaModScopeBindsAll(forms, modmap, null));
  if ((binds === null)) {
    return true;
  } else {
    return xaUmacChkScopeTraits(((ifm === null) ? forms : xaAppendFast(forms, ifm)), binds);
  }
}

/**
 * Rejects any top-level trait of `forms`, written or emitted by a macro wave, whose method name a module-scope
 * binding of `binds` takes and calls.
 */
export function xaUmacChkScopeTraits(forms: unknown, binds: unknown): unknown {
  if ((binds === null)) {
    return true;
  } else {
    const hit = xaTrMacroHit(xaModTraitForms(forms, null), binds);
    if ((hit === null)) {
      return true;
    } else {
      throw new Error(("Trait error: method " + (head(hit) + (" of trait " + (tail(hit) + (" collides with " + tail(xaAvlGet(head(hit), binds))))))));
    }
  }
}

/** The top-level `(trait ...)` forms and seeded `__xa_trait_meta` records of `forms`, in order. */
export function xaModTraitForms(forms: unknown, acc: unknown): unknown {
  if ((pairp(forms) === null)) {
    return reverse(acc);
  } else {
    const hn = xaMpmHead(head(forms));
    return xaModTraitForms(tail(forms), (
      al_truthy(xaStrIn(hn, "trait", "__xa_trait_meta", "__xa_trait_meta2"))
        ? cons(head(forms), acc)
        : acc
    ));
  }
}

/** Union the unit's written module privacy with its authenticated expansion metadata; written ownership wins. */
export function xaModUnitPrivmap(forms: unknown, ifm: unknown, xme: unknown): unknown {
  const own = (al_truthy(xaModHasFormsP(forms)) ? tail(xaModUnitIface(forms, ifm)) : null);
  if ((xme === null)) {
    return own;
  } else {
    return xaModPrivUnion(xaAvlKeysStk([xme], null), xme, own);
  }
}

/** Adds the entries of `src` that `dst` does not already own. */
export function xaModPrivUnion(ks: unknown, src: unknown, dst: unknown): unknown {
  if ((ks === null)) {
    return dst;
  } else {
    return xaModPrivUnion(tail(ks), src, (
      (xaAvlGet(head(ks), dst) === null)
        ? xaAvlPut(head(ks), tail(xaAvlGet(head(ks), src)), dst)
        : dst
    ));
  }
}

/** Write privacy, optional vector aliases, and optional module interface metas in the authenticated XME payload. */
export function xaModPrivmetaSrcEx(privmap: unknown, aliases: unknown, modMetas: unknown): unknown {
  if (((privmap === null) && (aliases === null) && (modMetas === null))) {
    return null;
  } else {
    const pm = [sym("quote"), xaModPrivAlist(xaAvlKeysStk([privmap], null), privmap, null)];
    if ((!(modMetas === null))) {
      return [
        sym("__xa_mod_priv_meta"),
        pm,
        [sym("quote"), aliases],
        [sym("quote"), xaXaoModMetasToEntries(modMetas, null)]
      ];
    } else if ((aliases === null)) {
      return [sym("__xa_mod_priv_meta"), pm];
    } else {
      return [sym("__xa_mod_priv_meta"), pm, [sym("quote"), aliases]];
    }
  }
}

/** `((name . owner) ...)` of a privacy map, in canonical key order. */
export function xaModPrivAlist(ks: unknown, privmap: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return reverse(acc);
  } else {
    return xaModPrivAlist(tail(ks), privmap, cons(cons(head(ks), tail(xaAvlGet(head(ks), privmap))), acc));
  }
}

/** Whether `forms` carry a top-level privacy record. */
export function xaModHasPrivmetaP(forms: unknown): unknown {
  if ((pairp(forms) === null)) {
    return null;
  } else if (al_equal(xaMpmHead(head(forms)), "__xa_mod_priv_meta")) {
    return true;
  } else {
    return xaModHasPrivmetaP(tail(forms));
  }
}

/** Decode authenticated XME records into `(list forms privmap mod-metas)` with shared vector identity restored. */
export function xaModXaoXmeMeta(forms: unknown): unknown {
  if ((xaModHasPrivmetaP(forms) === null)) {
    return [forms, null, null];
  } else {
    return xaModXaoPrivmetaLoop(forms, null, null, null, null);
  }
}

/** Decode the authenticated XME records, returning `(forms . privmap)` with shared vector identity restored. */
export function xaModXaoPrivmeta(forms: unknown): unknown {
  const r = xaModXaoXmeMeta(forms);
  return cons(nth(0n, r), nth(1n, r));
}

/** Separate metadata from code before restoring aliases; ordinary compiler entry points reject the record. */
export function xaModXaoPrivmetaLoop(forms: unknown, pm: unknown, aliases: unknown, mods: unknown, acc: unknown): unknown {
  if ((pairp(forms) === null)) {
    return [xaXmeRestoreAliases(reverse(acc), aliases), pm, mods];
  } else {
    const f = head(forms);
    if (al_equal(xaMpmHead(f), "__xa_mod_priv_meta")) {
      const a = xaListNthSafe(f, 2n);
      const m = xaListNthSafe(f, 3n);
      const nmods = (
        (pairp(m) && al_eq(head(m), sym("quote")))
          ? xaAppendFast(mods, xaXaoReadPreMods(xaListNthSafe(m, 1n), null))
          : mods
      );
      return xaModXaoPrivmetaLoop(tail(forms), xaModPrivFromSrc(xaListNthSafe(f, 1n), pm), ((pairp(a) && al_eq(head(a), sym("quote"))) ? xaListNthSafe(a, 1n) : aliases), nmods, acc);
    } else {
      return xaModXaoPrivmetaLoop(tail(forms), pm, aliases, mods, cons(f, acc));
    }
  }
}

/**
 * Rebuilds a privacy map from the `((name . owner) ...)` alist a printed record carries; entries of any other shape
 * are ignored, and a hand-written record can only make more names private, never fewer.
 */
export function xaModPrivFromSrc(x: unknown, pm: unknown): unknown {
  return xaModPrivPutAlist(((al_equal(xaMpmHead(x), "quote") && pairp(tail(x))) ? xaListNthSafe(x, 1n) : x), pm);
}

/** Accumulating half of `xa-mod-priv-from-src`. */
export function xaModPrivPutAlist(al: unknown, pm: unknown): unknown {
  if ((pairp(al) === null)) {
    return pm;
  } else {
    return xaModPrivPutAlist(tail(al), (() => {
      const e = head(al);
      if ((pairp(e) && stringp(head(e)) && stringp(tail(e)))) {
        return xaAvlPut(head(e), tail(e), pm);
      } else {
        throw new Error("Module error: malformed module privacy record");
      }
    })());
  }
}

/** Leading `(module ...)` forms of `forms` and the forms after them: `(mods . rest)`. */
export function xaMppSplit(forms: unknown, acc: unknown): unknown {
  if ((pairp(forms) && al_equal(xaMpmHead(head(forms)), "module"))) {
    return xaMppSplit(tail(forms), cons(head(forms), acc));
  } else {
    return cons(reverse(acc), forms);
  }
}

/** True when no form of `forms` is a `(module ...)` declaration. */
export function xaMppNoModsP(forms: unknown): unknown {
  if ((pairp(forms) === null)) {
    return true;
  } else if (al_equal(xaMpmHead(head(forms)), "module")) {
    return null;
  } else {
    return xaMppNoModsP(tail(forms));
  }
}

/**
 * Body forms of module `mname` without the definitions the reference expansion pruned (`mname/name` absent from
 * `rdefs`, e.g. helpers only its macros called).
 */
export function xaMppKeepDefs(body: unknown, mname: unknown, rdefs: unknown, acc: unknown): unknown {
  if ((pairp(body) === null)) {
    return reverse(acc);
  } else {
    const nm = xaUmacAnyDefName(head(body));
    return xaMppKeepDefs(tail(body), mname, rdefs, (
      ((!(nm === null)) && (xaAvlGet((mname + ("/" + nm)), rdefs) === null))
        ? acc
        : cons(head(body), acc)
    ));
  }
}

/** Header clauses with the macro names of `mset` dropped from every `(export ...)`: the expansion consumed the macros. */
export function xaMppHdrs(hdrs: unknown, mset: unknown, acc: unknown): unknown {
  if ((hdrs === null)) {
    return reverse(acc);
  } else {
    const f = head(hdrs);
    return xaMppHdrs(tail(hdrs), mset, cons(
      (al_equal(xaMpmHead(f), "export") ? cons(head(f), xaMppDropSyms(tail(f), mset, null)) : f),
      acc
    ));
  }
}

/** Elements of `syms` other than symbols naming a key of `mset`. */
export function xaMppDropSyms(syms: unknown, mset: unknown, acc: unknown): unknown {
  if ((pairp(syms) === null)) {
    return reverse(acc);
  } else {
    return xaMppDropSyms(tail(syms), mset, (
      (symbolp(head(syms)) &&
        (!(head(syms) === null)) &&
        (!(xaAvlGet(stringDowncase(al_str(head(syms))), mset) === null)))
        ? acc
        : cons(head(syms), acc)
    ));
  }
}

/**
 * Expands a module body's own macros in isolation, as Tier 1 does (`xa-mpm-body-prep`, the waves, `xa-mpm-body-post`),
 * returning `(t . expanded-body)`, or nil when any step rejects the body.
 */
/** @caps (!try !jit) */
export function xaMppExpandBody(body: unknown): unknown {
  const pr = xaTry(
    (() => {
      return xaMpmBodyPrep(body);
    })
  );
  if ((!(al_equal(al_at(pr, 0n), sym("ok"))))) {
    return null;
  } else {
    const res = xaUmacRunPassTryMpm(
      body,
      al_at(pr, 1n),
      0n,
      null,
      xaUmacTotalFuel(),
      null,
      null,
      xaMpmSymSetLoop([body], null)
    );
    if ((head(res) === null)) {
      return null;
    } else {
      const po = xaTry(
        (() => {
          return xaMpmBodyPost(head(tail(res)), tail(tail(res)));
        })
      );
      if (al_equal(al_at(po, 0n), sym("ok"))) {
        return cons(true, al_at(po, 1n));
      } else {
        return null;
      }
    }
  }
}

/**
 * Module form `mf` with its own macros expanded inside its body and the definitions the reference expansion pruned
 * dropped (`xa-mpp-keep-defs`), or nil when its body cannot be expanded on its own.
 */
/** @caps (!try !jit) */
export function xaMppModule(mf: unknown, rdefs: unknown): unknown {
  const sp = xaTry(
    (() => {
      return xaMpmSplitBody(tail(tail(mf)), null, null);
    })
  );
  if ((!(al_equal(al_at(sp, 0n), sym("ok"))))) {
    return null;
  } else {
    const hdrs = head(al_at(sp, 1n));
    const body = tail(al_at(sp, 1n));
    const mset = xaMpmMacroNames(body, null);
    const eb = ((mset === null) ? cons(true, body) : xaMppExpandBody(body));
    if ((eb === null)) {
      return null;
    } else {
      return cons(
        sym("module"),
        cons(
          nth(1n, mf),
          xaAppendFast(
            xaMppHdrs(hdrs, mset, null),
            xaMppKeepDefs(tail(eb), stringDowncase(al_str(nth(1n, mf))), rdefs, null)
          )
        )
      );
    }
  }
}

/** `xa-mpp-module` of every leading module form, `(t . modules)`, or nil if any of them fails. */
/** @caps (!try !jit) */
export function xaMppModules(mods: unknown, rdefs: unknown, acc: unknown): unknown {
  if ((mods === null)) {
    return cons(true, reverse(acc));
  } else {
    const m2 = xaMppModule(head(mods), rdefs);
    if ((m2 === null)) {
      return null;
    } else {
      return xaMppModules(tail(mods), rdefs, cons(m2, acc));
    }
  }
}

/** `(import <mod> :only ())` for each module of `mods`: canonical qualified access with no unqualified binding. */
export function xaMppImports(mods: unknown, acc: unknown): unknown {
  if ((mods === null)) {
    return reverse(acc);
  } else {
    return xaMppImports(tail(mods), cons([sym("import"), nth(1n, head(mods)), sym(":only"), null], acc));
  }
}

/** `xs` without its first `n` elements. */
export function xaMppDrop(xs: unknown, n: unknown): unknown {
  if (((n <= 0n) || (pairp(xs) === null))) {
    return xs;
  } else {
    return xaMppDrop(tail(xs), (n - 1n));
  }
}

/**
 * Module-preserving source of `forms0` equal (up to gensym numbering) to its flattened reference expansion `ref`, or
 * nil: the leading modules stay `(module ...)` forms (own macros expanded inside, as in Tier 1), the rest comes from
 * `ref`. Flattened text loses the privacy only `__xa_mod_priv_meta` gives struct/data/trait helpers, so a Tier-2
 * cached build of it would export what the direct build keeps private; macro-free programs print the same way, so a
 * Tier-1 pre-expanded bundle and its uncached original give identical `--expand-macros` text.
 */
/** @caps (!try !jit) */
export function xaMppSource(forms0: unknown, ref: unknown): unknown {
  const forms = xaNormVecLits(forms0);
  const sp = xaMppSplit(forms, null);
  const mods = head(sp);
  const mr = (
    ((mods === null) || (xaMppNoModsP(tail(sp)) === null))
      ? null
      : xaMppModules(mods, xaMpmDefNames(ref, null), null)
  );
  const fr = (
    (mr === null)
      ? null
      : xaTry(
        (() => {
          return xaMpmFlatten(tail(mr));
        })
      )
  );
  if (((fr === null) || (!(al_equal(al_at(fr, 0n), sym("ok")))))) {
    return null;
  } else {
    const cand = xaAppendFast(
      tail(mr),
      xaAppendFast(xaMppImports(mods, null), xaMppDrop(ref, xaListLen(al_at(fr, 1n))))
    );
    const txt = xaFmtSrcProgLoop(cand, null, xaStdLparen(), xaStdRparen());
    const chk = xaTry(
      (() => {
        const back = xaNormVecLits(xaStdParseLisp(txt));
        if (al_truthy(xaUmacHasDefmacroP(back))) {
          return null;
        } else {
          return xaExpandProgram(back);
        }
      })
    );
    if ((al_equal(al_at(chk, 0n), sym("ok")) &&
      (!(al_at(chk, 1n) === null)) &&
      al_truthy(xaMpmAlphaEq(xaNormVecLits(ref), xaNormVecLits(al_at(chk, 1n)))))) {
      return txt;
    } else {
      return null;
    }
  }
}

/**
 * The private `(name . owning-module)` a lowercase name resolves to in `privmap`, or nil. An impl helper
 * `__xat_impl_*` is as private as the trait it implements, and a specialization or check copy
 * `<mod>/<fn>__xat_<suffix>` as its template `<mod>/<fn>`, so a macro synthesizing such a name reaches nothing
 * the module keeps private.
 */
export function xaModPrivHit(low: unknown, privmap: unknown): unknown {
  const hit = xaAvlGet(low, privmap);
  if ((!(hit === null))) {
    return cons(low, tail(hit));
  } else {
    const tr = xaTrHelperTrait(low);
    const cut = ((tr === null) ? xaTrLastXat(low, 0n, -1n) : -1n);
    if ((!(tr === null))) {
      if ((stringFind(tr, "/", 0n) < 0n)) {
        return null;
      } else {
        return xaModPrivHit(tr, privmap);
      }
    } else if (((cut > 0n) && (stringFind(low, "/", 0n) >= 0n))) {
      return xaModPrivHit(al_sub(low, 0n, cut), privmap);
    } else {
      return null;
    }
  }
}

/**
 * Drops the `__xa_trait_meta` / impl records of traits a module keeps private, so a sibling unit never sees (or can
 * name) a trait its owner does not export. A private trait named in a public signature stays visible so that
 * signature keeps typechecking, matched by its full `<module>/<trait>` name: an unrelated public type of the same
 * base name must not republish it.
 */
export function xaXifPubTraitMetas(metas: unknown, privmap: unknown, sigTypes: unknown, acc: unknown): unknown {
  if ((privmap === null)) {
    return metas;
  } else if ((pairp(metas) === null)) {
    return reverse(acc);
  } else {
    const m = head(metas);
    const nm = ((pairp(m) && pairp(tail(m)) && stringp(nth(1n, m))) ? stringDowncase(nth(1n, m)) : null);
    const keep = (
      al_bool((nm === null)) ||
      (al_bool((xaModPrivHit(nm, privmap) === null)) || al_bool((!(xaSbHasP(nm, sigTypes) === null))))
    );
    return xaXifPubTraitMetas(tail(metas), privmap, sigTypes, (al_truthy(keep) ? cons(m, acc) : acc));
  }
}

/** Print the canonical macro expansion for tooling, preserving module structure when possible. */
/** @caps (!try !jit) */
export function xaExpandProgramSource(forms0: unknown): unknown {
  return xaExpandProgramSourceMode(forms0, null);
}

/** Return only the nocache marker when the expansion cannot be safely read back for compilation. */
/** @caps (!try !jit) */
export function xaExpandProgramSourceCacheable(forms0: unknown): unknown {
  return xaExpandProgramSourceMode(forms0, true);
}

/** Share the source printer, but let tooling request text even when flattening loses privacy or vector identity. */
/** @caps (!try !jit) */
export function xaExpandProgramSourceMode(forms0: unknown, cacheable: unknown): unknown {
  const fp = xaExpandProgramPm(forms0, null);
  const forms = head(fp);
  if ((forms === null)) {
    return "";
  } else if ((al_truthy(cacheable) && al_truthy(xaEsqLoop(forms, new Map())))) {
    return ";; xa-nocache: shared vector literal\n";
  } else {
    const mp = xaMppSource(forms0, forms);
    if (stringp(mp)) {
      return mp;
    } else {
      const losesP = xaModFlatDropsPrivacyP(forms, tail(fp));
      if ((al_truthy(cacheable) && al_truthy(losesP))) {
        return ";; xa-nocache: flattened module privacy\n";
      } else {
        return ((al_truthy(losesP) ? xaModNocacheMarker() : "") + xaFmtSrcProgLoop(forms, null, xaStdLparen(), xaStdRparen()));
      }
    }
  }
}

/**
 * Whether flattening `forms` loses privacy the expansion knew: a definition keeps it as `defun-local`, but a
 * `struct`, `data`, `trait` or `impl` declaration of a module with private names expands into helpers only the
 * privacy map can mark, so text carrying one is not reusable.
 */
export function xaModFlatDropsPrivacyP(forms: unknown, privmap: unknown): unknown {
  if ((privmap === null)) {
    return null;
  } else {
    return xaModFlatDeclP(forms, xaModPrivOwners(xaAvlKeysStk([privmap], null), privmap, null));
  }
}

/** The set of modules that own a private name. */
export function xaModPrivOwners(ks: unknown, privmap: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    return xaModPrivOwners(tail(ks), privmap, xaAvlPut(tail(xaAvlGet(head(ks), privmap)), true, acc));
  }
}

/** Whether any flattened declaration belongs to a module of `owners`. */
export function xaModFlatDeclP(forms: unknown, owners: unknown): unknown {
  if ((pairp(forms) === null)) {
    return null;
  } else if (al_truthy(xaModDeclOwnerP(head(forms), owners))) {
    return true;
  } else {
    return xaModFlatDeclP(tail(forms), owners);
  }
}

/** Whether one form declares a `struct`, `data`, `trait` or `impl` owned by a module of `owners`. */
export function xaModDeclOwnerP(f: unknown, owners: unknown): unknown {
  const hn = xaMpmHead(f);
  const hdr = (
    al_truthy(xaStrIn(hn, "struct", "defstruct", "data", "trait", "impl"))
      ? xaListNthSafe(f, 1n)
      : null
  );
  const nm0 = (pairp(hdr) ? head(hdr) : hdr);
  const nm = ((symbolp(nm0) && (!(nm0 === null))) ? stringDowncase(al_str(nm0)) : null);
  const sl = ((nm === null) ? -1n : xaModLastSlash(nm, 0n, -1n));
  return (al_bool((sl > 0n)) && al_bool((!(xaSbHasP(al_sub(nm, 0n, sl), owners) === null))));
}

/** Leading comment line marking printed source whose module privacy the flattening dropped: the CLI never caches it. */
export function xaModNocacheMarker(): unknown {
  return ";; xa-mod-flat: module privacy is not preserved in this flattened expansion; not cacheable\n";
}

/**
 * Checks a symbol against `privmap` (through `xa-mod-priv-hit`) and raises a privacy error if referenced from
 * outside its owning module.
 */
export function xaModPrivFail(low: unknown, privmap: unknown, ownmod: unknown): unknown {
  const hit = xaModPrivHit(low, privmap);
  if (((hit === null) || ((!(ownmod === null)) && al_equal(tail(hit), ownmod)))) {
    return true;
  } else {
    const nm = head(hit);
    const sl = xaModLastSlash(nm, 0n, -1n);
    const mem = ((sl < 0n) ? nm : al_sub(nm, (sl + 1n), al_len(nm)));
    throw new Error(("Module error: symbol " + (mem + (" is not exported by module " + tail(hit)))));
  }
}

/**
 * Program frontend expansion returning `(forms . privmap)`: the privacy map of this unit's `(module ...)` forms, or
 * the one a cached or cross-unit expansion carried in its `(__xa_mod_priv_meta ...)` record, so the caller can
 * localize the struct, data and trait helpers that `xa-prep-forms-opts` generates after this point.
 */
/** @caps !jit */
export function xaExpandProgramPm(forms0: unknown, ifm: unknown): unknown {
  if (al_truthy(xaUmacHasDefmacroP(forms0))) {
    return xaExpandUserMacrosPm(forms0, null, ifm);
  } else {
    const forms = xaNormVecLits(forms0);
    const spm = null;
    const _chk = xaCheckNoInternalOps(forms);
    const _chkx = xaUmacChkNoXamDefs(forms);
    const _nchk = xaModChkNestedModimp(forms);
    const hasm = xaModHasFormsP(forms);
    if ((hasm === null)) {
      return cons(xaNtDesugarForms(forms), spm);
    } else {
      const ex = xaExpandModulesIf(xaNtDesugarForms(forms), ifm);
      const pm = nth(1n, xaModFindPrivmeta(ex, null, null, null, null));
      return cons(xaModEnforcePrivs(ex), ((pm === null) ? spm : pm));
    }
  }
}

/** Shares the frontend with standalone builds while keeping XIF type names visible during module flattening. */
/** @caps !jit */
export function xaExpandProgramIf(forms0: unknown, ifm: unknown): unknown {
  return head(xaExpandProgramPm(forms0, ifm));
}

/**
 * Rejects a top-level `(trait (Name ...) ...)` that a macro wave produced (or a module macro left in a `__xa_mod_top`
 * wrapper) whose name an unqualified top-level import binds, exactly as module flattening rejects a written one.
 */
export function xaUmacChkTraitNames(forms: unknown, unqual: unknown): unknown {
  if (((unqual === null) || (pairp(forms) === null))) {
    return true;
  } else {
    const f0 = head(forms);
    const f = (
      (al_equal(xaMpmHead(f0), "__xa_mod_top") && pairp(tail(f0)) && pairp(tail(tail(f0))))
        ? nth(2n, f0)
        : f0
    );
    const hdr = ((al_equal(xaMpmHead(f), "trait") && pairp(tail(f))) ? nth(1n, f) : null);
    const tn = (
      (pairp(hdr) && symbolp(head(hdr)) && (!(head(hdr) === null)))
        ? stringDowncase(al_str(head(hdr)))
        : null
    );
    const hit = ((tn === null) ? null : xaAvlGet(tn, unqual));
    if ((hit === null)) {
      return xaUmacChkTraitNames(tail(forms), unqual);
    } else {
      throw new Error(("Module error: top-level definition of " + (tn + (" conflicts with imported " + tail(tail(hit))))));
    }
  }
}

/**
 * The `.xme` variant `alien-link` calls for a unit it compiles from the authenticated macro-expansion cache: only
 * here is a `(__xa_mod_priv_meta ...)` record read, carrying the privacy of the modules that expansion flattened.
 */
/** @caps (!jit !io !try) */
export function xaCompileXaoA64Xme(forms: unknown, objid: unknown, extforms: unknown): unknown {
  const u = xaXaoUnpackExtforms(extforms);
  return xaCompileXaoA64CoreFmt(forms, objid, head(u), null, tail(u), null, true);
}

/** `XAO7` sibling of `xa-compile-xao-a64-xme`. */
/** @caps (!jit !io !try) */
export function xaCompileXao7A64Xme(forms: unknown, objid: unknown, extforms: unknown): unknown {
  const u = xaXaoUnpackExtforms(extforms);
  return xaCompileXaoA64CoreFmt(forms, objid, head(u), null, tail(u), true, true);
}

/**
 * The `.xme` variant `alien-link` calls for a unit it compiles from the authenticated macro-expansion cache: only
 * here is a `(__xa_mod_priv_meta ...)` record read, carrying the privacy of the modules that expansion flattened.
 */
/** @caps (!jit !io !try) */
export function xaCompileXaoAirX64Xme(forms: unknown, objid: unknown, extforms: unknown): unknown {
  const u = xaXaoUnpackExtforms(extforms);
  return xaCompileXaoAirX64CoreFmt(forms, objid, head(u), null, tail(u), null, true);
}

/** `XAO7` sibling of `xa-compile-xao-air-x64-xme`. */
/** @caps (!jit !io !try) */
export function xaCompileXao7AirX64Xme(forms: unknown, objid: unknown, extforms: unknown): unknown {
  const u = xaXaoUnpackExtforms(extforms);
  return xaCompileXaoAirX64CoreFmt(forms, objid, head(u), null, tail(u), true, true);
}

/** The `.xme` variant of `xa-xao-iface-with`: reads the privacy record of an authenticated macro expansion. */
/** @caps (!jit !try) */
export function xaXaoIfaceWithXme(forms0: unknown, extforms: unknown): unknown {
  const _shape = (
    ((extforms === null) || (pairp(extforms) && (tail(extforms) === null)))
      ? true
      : (() => { throw new Error("Malformed XAO extforms"); })()
  );
  const items0 = (pairp(extforms) ? head(extforms) : null);
  const _ok = xaXaoChkIfitems(items0);
  const items = xaNteItems(items0);
  const _t18 = xaTrefChkItemsT18(items, null, null);
  const ifm = xaXifPickItemMetas(items, null);
  return xaXaoIfaceCore(forms0, ifm, xaXifPickDbasePins(items, null), al_bool((ifm === null)), true);
}

/** The `.xme` variant of `xa-xao-iface`: reads the privacy record of an authenticated macro expansion. */
/** @caps (!jit !try) */
export function xaXaoIfaceXme(forms0: unknown): unknown {
  return xaXaoIfaceCore(forms0, null, null, true, true);
}

/**
 * Expanded source contains every vector in print order, plus a sparse list of `(use prior)` aliases for source
 * objects seen twice. Do not intern equal contents: they only select a bounded identity-lookup bucket.
 */
export function xaXmeVecAliases(forms: unknown): unknown {
  return xaXmeAliasScan([forms], new Map(), 0n, null);
}

/** Match the source printer's raw and normalized vector forms, including quoted and nested data. */
export function xaXmeVecP(x: unknown): unknown {
  return (vecp(x) ? true : xaFmtSrcIsVeclitP(x));
}

/** Return the vector's elements in source order regardless of its representation. */
export function xaXmeVecElems(x: unknown): unknown {
  if (vecp(x)) {
    return xaXmeRawElems(x, al_wrap((al_len(x) - 1n)), null);
  } else {
    return tail(x);
  }
}

/** Build the sequence of children without recursion on vector depth. */
export function xaXmeRawElems(x: unknown, i: unknown, acc: unknown): unknown {
  if ((i < 0n)) {
    return acc;
  } else {
    return xaXmeRawElems(x, al_wrap((i - 1n)), cons(al_vec_ref(x, i), acc));
  }
}

/** Search only as far as AIR's identity bucket window, keeping the cost bounded even for identical contents. */
export function xaXmeAliasFind(entries: unknown, x: unknown, fuel: unknown): unknown {
  if (((entries === null) || (fuel === 0n))) {
    return null;
  } else if (al_eq(head(head(entries)), x)) {
    return tail(head(entries));
  } else {
    return xaXmeAliasFind(tail(entries), x, al_wrap((fuel - 1n)));
  }
}

/** Walk the syntax in the same preorder as the source printer: vector before its children, then left to right. */
export function xaXmeAliasScan(stk: unknown, seen: unknown, i: unknown, aliases: unknown): unknown {
  if ((stk === null)) {
    return reverse(aliases);
  } else {
    const x = head(stk);
    const rest = tail(stk);
    if (al_truthy(xaXmeVecP(x))) {
      const key = xaEsqKey(x);
      const ents = (seen.get(key) ?? null);
      const hit = xaXmeAliasFind(ents, x, 256n);
      const kids = xaAppendFast(xaXmeVecElems(x), rest);
      if ((hit === null)) {
        return xaXmeAliasScan(kids, mapPut(seen, key, cons(cons(x, i), ents)), al_wrap((i + 1n)), aliases);
      } else {
        return xaXmeAliasScan(kids, seen, al_wrap((i + 1n)), cons([i, hit], aliases));
      }
    } else if (pairp(x)) {
      return xaXmeAliasScan(cons(head(x), cons(tail(x), rest)), seen, i, aliases);
    } else {
      return xaXmeAliasScan(rest, seen, i, aliases);
    }
  }
}

/** Index the sparse alias records and mark their referenced ordinals as canonical values to retain during re-read. */
export function xaXmeAliasIndex(aliases: unknown, idx: unknown, prev: unknown): unknown {
  if ((aliases === null)) {
    return idx;
  } else {
    const a = (pairp(aliases) ? head(aliases) : null);
    if ((pairp(a) &&
      pairp(tail(a)) &&
      (tail(tail(a)) === null) &&
      numberp(head(a)) &&
      (!f64p(head(a))) &&
      numberp(nth(1n, a)) &&
      (!(f64p(nth(1n, a)))) &&
      (head(a) > prev) &&
      (nth(1n, a) >= 0n) &&
      (nth(1n, a) < head(a)))) {
      const prior = nth(1n, a);
      return xaXmeAliasIndex(tail(aliases), mapPut(mapPut(idx, prior, prior), head(a), prior), head(a));
    } else {
      throw new Error("Malformed XME vector identity metadata");
    }
  }
}

/** Normalize first: normalizing two shared raw vectors separately would rebuild two distinct literal forms again. */
export function xaXmeRestoreAliases(forms: unknown, aliases: unknown): unknown {
  if ((aliases === null)) {
    return forms;
  } else {
    return xaXmeRestoreLoop([cons(0n, xaNormVecLits(forms))], null, 0n, xaXmeAliasIndex(aliases, new Map(), -1n), new Map());
  }
}

/** Schedule vector children from right to left so the explicit worklist visits them in source order. */
export function xaXmeRestoreKids(rev: unknown, stk: unknown): unknown {
  if ((rev === null)) {
    return stk;
  } else {
    return xaXmeRestoreKids(tail(rev), cons(cons(0n, head(rev)), stk));
  }
}

/** Rebuild just the paths to aliases, retaining the first vector object for each referenced ordinal. */
export function xaXmeRestoreLoop(stk: unknown, vals: unknown, i: unknown, pending: unknown, saved: unknown): unknown {
  if ((stk === null)) {
    if ((al_len(pending) === 0n)) {
      return head(vals);
    } else {
      throw new Error("Unresolved XME vector identity metadata");
    }
  } else {
    const fr = head(stk);
    const kind = head(fr);
    const x = tail(fr);
    const rest = tail(stk);
    if (al_eq(kind, 1n)) {
      const a = nth(1n, vals);
      const d = head(vals);
      return xaXmeRestoreLoop(rest, cons(((al_eq(a, head(x)) && al_eq(d, tail(x))) ? x : cons(a, d)), tail(tail(vals))), i, pending, saved);
    } else if (al_eq(kind, 2n)) {
      const ord = nth(0n, x);
      const orig = nth(1n, x);
      const kids = nth(2n, x);
      const p = xaNvlPopN(xaListLen(kids), vals, null);
      const elems = head(p);
      const prior = (pending.get(ord) ?? null);
      if (((!(prior === null)) && (!(al_eq(ord, prior))))) {
        const v = (saved.get(prior) ?? null);
        if ((v === null)) {
          throw new Error("Missing XME vector identity target");
        } else {
          return xaXmeRestoreLoop(rest, cons(v, tail(p)), i, mapDel(pending, ord), saved);
        }
      } else {
        const v = (al_truthy(xaNvlSameP(elems, kids)) ? orig : (vecp(orig) ? vec(...elems) : cons(sym("__xa_vec_lit"), elems)));
        if ((prior === null)) {
          return xaXmeRestoreLoop(rest, cons(v, tail(p)), i, pending, saved);
        } else {
          return xaXmeRestoreLoop(rest, cons(v, tail(p)), i, mapDel(pending, ord), mapPut(saved, ord, v));
        }
      }
    } else if (al_truthy(xaXmeVecP(x))) {
      const kids = xaXmeVecElems(x);
      const resume = cons(cons(2n, [i, x, kids]), rest);
      return xaXmeRestoreLoop(xaXmeRestoreKids(reverse(kids), resume), vals, al_wrap((i + 1n)), pending, saved);
    } else if (pairp(x)) {
      return xaXmeRestoreLoop(cons(cons(0n, head(x)), cons(cons(0n, tail(x)), cons(cons(1n, x), rest))), vals, i, pending, saved);
    } else {
      return xaXmeRestoreLoop(rest, cons(x, vals), i, pending, saved);
    }
  }
}

/** Expand one XAO unit. Attach literal aliases alongside privacy metadata, leaving its source readable by the linker. */
/** @caps !jit */
export function xaXaoExpandUnitXme(unitForms: unknown, preludeItems: unknown, unitIdxStr: unknown): unknown {
  const res = xaXaoExpandUnitCore(unitForms, preludeItems, unitIdxStr);
  const forms = xaNormVecLits(nth(0n, res));
  const hdr = (";; xao-xme-meta: " + (xaStdFormatSexp([nth(1n, res), nth(2n, res)]) + "\n"));
  const meta = xaModPrivmetaSrcEx(nth(3n, res), xaXmeVecAliases(forms), nth(4n, res));
  const out = ((meta === null) ? forms : xaAppendFast(forms, [meta]));
  const body = ((out === null) ? "" : xaFmtSrcProgLoop(out, null, xaStdLparen(), xaStdRparen()));
  return (hdr + body);
}

/** Find identical vector datum `d` in bucket `ents`, returning `'hit`, `'miss`, or `'full` after `lim` entries. */
export function xaEsqFind(ents: unknown, d: unknown, lim: unknown): unknown {
  if ((ents === null)) {
    return sym("miss");
  } else if ((lim <= 0n)) {
    return sym("full");
  } else if (al_eq(head(ents), d)) {
    return sym("hit");
  } else {
    return xaEsqFind(tail(ents), d, al_wrap((lim - 1n)));
  }
}

/** Count the pairs on `x`'s spine (improper tails allowed) for large-vector bucket keys. */
export function xaEsqPlen(x: unknown, n: unknown): unknown {
  if (pairp(x)) {
    return xaEsqPlen(tail(x), al_wrap((n + 1n)));
  } else {
    return n;
  }
}

/** Bucket key for a vector datum: compact printed text when <=128 nodes, else element count or spine length. */
export function xaEsqKey(d: unknown): unknown {
  if (al_truthy(xaAirLSmallSexpP(d, null, 128n))) {
    return ("C:" + xaStdFormatSexp(d));
  } else if (vecp(d)) {
    return ("V:" + numberToString(al_len(d)));
  } else {
    return ("L:" + numberToString(xaEsqPlen(d, 0n)));
  }
}

/** Check whether `d` is a vector datum (raw vector or `(__xa_vec_lit ...)` form). */
export function xaEsqVecP(d: unknown): unknown {
  return (
    vecp(d) ||
    (pairp(d) && (symbolp(head(d)) && al_equal(symbolToString(head(d)), "__xa_vec_lit")))
  );
}

/** Record vector datum `d` in `seen`, failing closed (nil) on a duplicate object or a >256-entry equal-content bucket. */
export function xaEsqNote(d: unknown, seen: unknown): unknown {
  const k = xaEsqKey(d);
  const ents = (seen.get(k) ?? null);
  if (al_eq(xaEsqFind(ents, d, 256n), sym("miss"))) {
    return mapPut(seen, k, cons(d, ents));
  } else {
    return null;
  }
}

/** Walk worklist `stk`; t when one quoted or code-position vector datum object is reached from two sites (or hits cap). */
export function xaEsqLoop(stk: unknown, seen: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const x = head(stk);
    const rest = tail(stk);
    if (vecp(x)) {
      const s1 = xaEsqNote(x, seen);
      if ((s1 === null)) {
        return true;
      } else {
        return xaEsqLoop(rest, s1);
      }
    } else if ((!pairp(x))) {
      return xaEsqLoop(rest, seen);
    } else if ((symbolp(head(x)) && al_equal(symbolToString(head(x)), "quote") && pairp(tail(x)))) {
      const d = head(tail(x));
      if (al_truthy(xaEsqVecP(d))) {
        const s1 = xaEsqNote(d, seen);
        if ((s1 === null)) {
          return true;
        } else {
          return xaEsqLoop(rest, s1);
        }
      } else {
        return xaEsqLoop(rest, seen);
      }
    } else if (al_truthy(xaEsqVecP(x))) {
      const s1 = xaEsqNote(x, seen);
      if ((s1 === null)) {
        return true;
      } else {
        return xaEsqLoop(rest, s1);
      }
    } else {
      return xaEsqLoop(cons(head(x), cons(tail(x), rest)), seen);
    }
  }
}

/** Enforces module privacy on `(__xa_uniq kind expr (quote T))`, checking the type quote only when `chk-types-p` is set. */
export function xaModChkPrivUniq(args: unknown, rem: unknown, privmap: unknown, ownmod: unknown, chkTypesP: unknown): unknown {
  const _tok = (
    (al_truthy(chkTypesP) && pairp(args) && pairp(tail(args)) && pairp(tail(tail(args))))
      ? xaModChkPrivQuote([nth(2n, args)], privmap, ownmod)
      : true
  );
  const next = ((pairp(args) && pairp(tail(args))) ? cons(nth(1n, args), rem) : rem);
  return xaModChkPrivLoopEx(next, privmap, ownmod, chkTypesP);
}

/** True when `insts[i..n-1]` contains only `h.const` instructions. */
// local
function xaObjFsOnlyConstP(insts: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else if (al_equal(al_str(xaAirInstOp(al_vec_ref(insts, i))), "h.const")) {
    return xaObjFsOnlyConstP(insts, al_wrap((i + 1n)), n);
  } else {
    return null;
  }
}

/** True when `fn` (optional module init top-fn) is trivial: 1 block with only `h.const` and `ret`. */
// local
function xaObjFsFnTrivialP(fn: unknown): unknown {
  const blks = xaAirFnBlocks(fn);
  if ((!(al_len(blks) === 1n))) {
    return null;
  } else {
    const b0 = al_vec_ref(blks, 0n);
    const tm = xaAirBlkTerm(b0);
    const insts = xaAirBlkInsts(b0);
    return (
      (!(tm === null))
        ? (al_equal(al_str(xaAirTermOp(tm)), "ret") ? xaObjFsOnlyConstP(insts, 0n, al_len(insts)) : null)
        : null
    );
  }
}

/** Find AIR-L function by name in `fns`, or nil. */
// local
function xaObjFsFindFn(fns: unknown, nm: unknown): unknown {
  if ((fns === null)) {
    return null;
  } else if (al_equal(al_str(xaAirFnName(head(fns))), nm)) {
    return head(fns);
  } else {
    return xaObjFsFindFn(tail(fns), nm);
  }
}

/** Fail-closed pre-check for `--freestanding` native `--lib --out-obj`. */
// local
function xaObjFsValidate(lmod: unknown, cmod0: unknown, topFn: unknown, exps: unknown, exts: unknown, cbs: unknown): unknown {
  const tf = (stringp(topFn) ? xaObjFsFindFn(xaAirModFuncs(lmod), topFn) : null);
  if ((exps === null)) {
    throw new Error("--freestanding requires at least one export-c declaration");
  } else if (pairp(exts)) {
    throw new Error("--freestanding forbids extern-c host imports");
  } else if (pairp(cbs)) {
    throw new Error("--freestanding forbids callback trampolines");
  } else if (pairp(xaCmodXcmglobord(cmod0))) {
    throw new Error("--freestanding forbids mutable/global runtime state");
  } else if (((!(tf === null)) && (!al_truthy(xaObjFsFnTrivialP(tf))))) {
    throw new Error("--freestanding forbids non-trivial top-level module initialization");
  } else {
    return true;
  }
}

/** Shared static data IR (`8 B` single atomic guard word + `rt_val_t` + 3 NUL-terminated error strings). */
// local
function xaObjFsDataX64(): unknown {
  return [
    [50n],
    [0n, "rt_lib_fs_guard"],
    [46n, 1n],
    [0n, "rt_val_t"],
    [46n, 11n],
    [0n, "rt_fs_msg_uninit"],
    [48n, "alien: library not initialized"],
    [49n, 1n],
    [50n],
    [0n, "rt_fs_msg_ovf"],
    [48n, "alien: integer argument out of fixnum range"],
    [49n, 1n],
    [50n],
    [0n, "rt_fs_msg_shut"],
    [48n, "alien: library already shut down"],
    [49n, 1n],
    [50n]
  ];
}

/** Emit x86-64 freestanding error return sequence for return type `ret-ty` and sentinel `on-err`. */
// local
function xaObjFsX64RetErr(retTy: unknown, onErr: unknown, acc: unknown): unknown {
  const v = (numberp(onErr) ? onErr : 0n);
  if (al_equal(retTy, "void")) {
    return cons([21n], acc);
  } else if ((al_equal(retTy, "f64") || al_equal(retTy, "f32"))) {
    return cons([21n], cons([168n, 0n, 0n], acc));
  } else if ((v === 0n)) {
    return cons([21n], cons([27n, 0n, 0n], acc));
  } else {
    return cons([21n], cons([4n, 0n, v], acc));
  }
}

/** Emit the 5 x86-64 freestanding lifecycle exports using one linearizable 7-state atomic word (`rt_lib_fs_guard`). */
// local
function xaObjFsX64Lifecycle(libPfx: unknown): unknown {
  const pfx = (stringp(libPfx) ? libPfx : "");
  return [
    [0n, (pfx + "alien_abi_version")],
    [4n, 0n, 1n],
    [21n],
    [0n, (pfx + "alien_lib_thread_detach")],
    [27n, 0n, 0n],
    [21n],
    [0n, (pfx + "alien_last_error")],
    [16n, 11n, "rt_lib_fs_guard"],
    [10n, 11n, 2n],
    [5n, "e", ".Lfs_le_ovf"],
    [10n, 11n, 5n],
    [5n, "e", ".Lfs_le_shut"],
    [10n, 11n, 4n],
    [5n, "e", ".Lfs_le_un"],
    [10n, 11n, 6n],
    [5n, "e", ".Lfs_le_un"],
    [27n, 0n, 0n],
    [21n],
    [0n, ".Lfs_le_ovf"],
    [15n, 0n, "rt_fs_msg_ovf"],
    [21n],
    [0n, ".Lfs_le_shut"],
    [15n, 0n, "rt_fs_msg_shut"],
    [21n],
    [0n, ".Lfs_le_un"],
    [15n, 0n, "rt_fs_msg_uninit"],
    [21n],
    [0n, (pfx + "alien_lib_shutdown")],
    [15n, 10n, "rt_lib_fs_guard"],
    [4n, 11n, 3n],
    [73n, 10n, 0n, 11n],
    [27n, 0n, 0n],
    [21n],
    [0n, (pfx + "alien_lib_init")],
    [15n, 10n, "rt_lib_fs_guard"],
    [0n, ".Lfs_init_lp"],
    [2n, 0n, 10n, 0n],
    [10n, 0n, 1n],
    [5n, "e", ".Lfs_init_go"],
    [10n, 0n, 4n],
    [5n, "e", ".Lfs_init_go"],
    [10n, 0n, 0n],
    [5n, "e", ".Lfs_init_ok"],
    [10n, 0n, 2n],
    [5n, "e", ".Lfs_init_ok"],
    [4n, 11n, 5n],
    [74n, 10n, 0n, 11n],
    [5n, "ne", ".Lfs_init_lp"],
    [4n, 0n, -1n],
    [21n],
    [0n, ".Lfs_init_go"],
    [27n, 11n, 11n],
    [74n, 10n, 0n, 11n],
    [5n, "ne", ".Lfs_init_lp"],
    [0n, ".Lfs_init_ok"],
    [27n, 0n, 0n],
    [21n]
  ];
}

/** True when export param list `ps` has at least one 64-bit integer param whose range check sets ZF on `%r11`. */
// local
function xaObjFsX64HasChk64P(ps: unknown): unknown {
  if ((ps === null)) {
    return null;
  } else if (al_truthy((() => {
    const fty = xaBeX64ParamFty(head(ps));
    return (
      al_equal(fty, "i64") ||
      (al_equal(fty, "int") || (al_equal(fty, "u64") || al_equal(fty, "c-ptr")))
    );
  })())) {
    return true;
  } else {
    return xaObjFsX64HasChk64P(tail(ps));
  }
}

/** Scan AIR-L instructions `i..n-1` of a freestanding pure-scalar helper; returns `(cons ok callees)`. */
// local
function xaObjFsAirInstsCallees(insts: unknown, i: unknown, n: unknown, fnLblMap: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return cons(true, acc);
  } else {
    const ins = al_vec_ref(insts, i);
    const op0 = xaAirInstOp(ins);
    const op = (stringp(op0) ? op0 : al_str(op0));
    const args = xaAirInstArgs(ins);
    if ((al_equal(op, "call") || al_equal(op, "call.u"))) {
      const cnm = xaAirVCalleeName(args);
      const clbl = (stringp(cnm) ? xaObjResolveFnLbl(cnm, fnLblMap) : null);
      if (stringp(clbl)) {
        return xaObjFsAirInstsCallees(insts, al_wrap((i + 1n)), n, fnLblMap, cons(cons(clbl, null), acc));
      } else {
        return cons(null, null);
      }
    } else if ((!al_truthy(xaBeX64LeafAirOpOkP(op)))) {
      return cons(null, null);
    } else if ((al_equal(op, "h.const") &&
      al_truthy((() => {
        const a0 = (pairp(args) ? head(args) : null);
        return al_bool((!(pairp(a0) &&
          (al_eq(head(a0), sym("imm-i")) ||
            al_eq(head(a0), sym("imm-nil")) ||
            al_eq(head(a0), sym("imm-t"))))));
      })()))) {
      return cons(null, null);
    } else {
      return xaObjFsAirInstsCallees(insts, al_wrap((i + 1n)), n, fnLblMap, acc);
    }
  }
}

/** Scan AIR-L blocks `b..nb-1` of a freestanding pure-scalar helper; propagates `req-fix` along tailcall edges. */
// local
function xaObjFsAirBlksCallees(blks: unknown, b: unknown, nb: unknown, fnLblMap: unknown, vt: unknown, reqFix: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return cons(true, acc);
  } else {
    const blk = al_vec_ref(blks, b);
    const insts = xaAirBlkInsts(blk);
    const ir = xaObjFsAirInstsCallees(insts, 0n, al_len(insts), fnLblMap, acc);
    const tm = xaAirBlkTerm(blk);
    const top0 = ((tm === null) ? "" : xaAirTermOp(tm));
    const top = (stringp(top0) ? top0 : al_str(top0));
    const targs = ((tm === null) ? null : xaAirTermArgs(tm));
    if ((head(ir) === null)) {
      return cons(null, null);
    } else if ((al_equal(top, "ret") && pairp(targs) && (tail(targs) === null))) {
      const rv = head(targs);
      const rvOk = (
        (reqFix === null)
          ? true
          : al_or(
            (al_eq(xaAirVOpTag(rv), sym("imm-i")) ? xaAirLFixnumFits(xaAirVOpArg1(rv)) : null),
            () => (
              al_eq(xaAirVOpTag(rv), sym("var"))
                ? xaAirVHasFactP(xaAirVValFacts(xaAirVOpArg1(rv), vt), "fix")
                : null
            )
          )
      );
      if (al_truthy(rvOk)) {
        return xaObjFsAirBlksCallees(blks, al_wrap((b + 1n)), nb, fnLblMap, vt, reqFix, tail(ir));
      } else {
        return cons(null, null);
      }
    } else if ((al_equal(top, "jump") || al_equal(top, "br"))) {
      return xaObjFsAirBlksCallees(blks, al_wrap((b + 1n)), nb, fnLblMap, vt, reqFix, tail(ir));
    } else if ((al_equal(top, "tailcall") || al_equal(top, "tailcall.u"))) {
      const cnm = xaAirVCalleeName(targs);
      const clbl = (stringp(cnm) ? xaObjResolveFnLbl(cnm, fnLblMap) : null);
      if (stringp(clbl)) {
        return xaObjFsAirBlksCallees(blks, al_wrap((b + 1n)), nb, fnLblMap, vt, reqFix, cons(cons(clbl, reqFix), tail(ir)));
      } else {
        return cons(null, null);
      }
    } else {
      return cons(null, null);
    }
  }
}

/** Per-export transitive closure of zero-GC pure-scalar helpers; `todo` holds `(lbl . req-fix)` pairs. */
// local
function xaObjFsAirClosure(todo: unknown, idx: unknown, fnLblMap: unknown, vis: unknown): unknown {
  if ((todo === null)) {
    return vis;
  } else {
    const item = head(todo);
    const lbl = head(item);
    const rfx = tail(item);
    const prev = (vis.get(lbl) ?? null);
    if ((al_eq(prev, sym("fix")) || ((!(prev === null)) && (rfx === null)))) {
      return xaObjFsAirClosure(tail(todo), idx, fnLblMap, vis);
    } else {
      const hit = (idx.get(lbl) ?? null);
      if (((hit === null) || (!(xaListLen(xaAirFnRets(head(hit))) === 1n)))) {
        return null;
      } else {
        const fn = head(hit);
        const blks = xaAirFnBlocks(fn);
        const r = xaObjFsAirBlksCallees(blks, 0n, al_len(blks), fnLblMap, xaAirFnValtbl(fn), rfx, null);
        if ((head(r) === null)) {
          return null;
        } else {
          return xaObjFsAirClosure(xaAppendFast(tail(r), tail(todo)), idx, fnLblMap, mapPut(vis, lbl, (al_truthy(rfx) ? sym("fix") : true)));
        }
      }
    }
  }
}

// local
function xaObjFsMergeKeys(ks: unknown, dst: unknown): unknown {
  if ((ks === null)) {
    return dst;
  } else {
    return xaObjFsMergeKeys(tail(ks), mapPut(dst, head(ks), true));
  }
}

// local
function xaObjFsCallSigOkP(params: unknown, retTy: unknown): unknown {
  return (
    al_truthy(xaBeX64LeafSigOkTdP(params, retTy, null, 0n, 0n))
      ? (
        al_bool((!al_truthy(xaBeLeafHasF64P(params)))) &&
        (
          al_equal(retTy, "i64") ||
          (al_equal(retTy, "int") || (al_equal(retTy, "bool") || al_equal(retTy, "void")))
        )
      )
      : null
  );
}

/** Positive opcode allowlist for x86-64 freestanding helper MIR (no indexed heap loads/stores `40..45/190`, no XMM `220`, no `%gs:`, no syscall, no indirect call/jmp). */
// local
function xaObjFsX64OpOkP(op: unknown): unknown {
  switch (op) {
    case 0n:
    case 1n:
    case 2n:
    case 3n:
    case 4n:
    case 5n:
    case 6n:
    case 7n:
    case 8n:
    case 9n:
    case 10n:
    case 11n:
    case 12n:
    case 13n:
    case 14n:
    case 15n:
    case 16n:
    case 18n:
    case 19n:
    case 20n:
    case 21n:
    case 22n:
    case 23n:
    case 24n:
    case 25n:
    case 26n:
    case 27n:
    case 28n:
    case 29n:
    case 30n:
    case 31n:
    case 32n:
    case 33n:
    case 34n:
    case 35n:
    case 36n:
    case 37n:
    case 38n:
    case 39n:
    case 51n:
    case 52n:
    case 56n:
    case 57n:
    case 58n:
    case 61n:
    case 62n:
    case 63n:
    case 64n:
    case 65n:
    case 66n:
    case 67n:
    case 69n:
    case 76n:
    case 77n:
    case 78n:
    case 137n:
    case 138n:
    case 139n:
    case 140n:
    case 141n:
    case 142n:
    case 143n:
    case 144n:
    case 145n:
    case 148n:
    case 163n:
    case 183n:
    case 189n:
    case 191n:
    case 207n:
    case 261n:
    case 263n:
    {
      return true;
    }
    case sym("otherwise"):
    {
      return null;
    }
    default: {
      return null;
    }
  }
}

// local
function xaObjFsX64CsaveP(r: unknown): unknown {
  return (
    numberp(r) &&
    (al_bool((r === 3n)) || (al_bool((r === 5n)) || (al_bool((r >= 12n)) && al_bool((r <= 15n)))))
  );
}

// local
function xaObjFsX64LocalDefs(xs: unknown, m: unknown): unknown {
  if ((xs === null)) {
    return m;
  } else {
    const ins = head(xs);
    return xaObjFsX64LocalDefs(tail(xs), ((pairp(ins) && al_equal(head(ins), 0n)) ? mapPut(m, nth(1n, ins), true) : m));
  }
}

/** Split control-transfer vs data targets on x86-64 (prevents jumping to `rt_val_t` or loading code labels). */
// local
function xaObjFsX64CtlTarget(ins: unknown): unknown {
  const op = (pairp(ins) ? head(ins) : -1n);
  if (((op === 5n) || (op === 6n))) {
    return nth(2n, ins);
  } else if (((op === 7n) || (op === 8n) || (op === 9n))) {
    return nth(1n, ins);
  } else {
    return null;
  }
}

// local
function xaObjFsX64DataTarget(ins: unknown): unknown {
  const op = (pairp(ins) ? head(ins) : -1n);
  if (((op === 15n) || (op === 16n))) {
    return nth(2n, ins);
  } else if ((op === 17n)) {
    return nth(1n, ins);
  } else {
    return null;
  }
}

// local
function xaObjFsX64DstReg(ins: unknown): unknown {
  const op = (pairp(ins) ? head(ins) : -1n);
  if (((op === 1n) ||
    (op === 2n) ||
    (op === 4n) ||
    (op === 11n) ||
    (op === 12n) ||
    (op === 14n) ||
    (op === 15n) ||
    (op === 16n) ||
    (op === 23n) ||
    (op === 24n) ||
    (op === 25n) ||
    (op === 26n) ||
    (op === 27n) ||
    (op === 29n) ||
    (op === 30n) ||
    (op === 31n) ||
    (op === 32n) ||
    (op === 33n) ||
    (op === 34n) ||
    (op === 35n) ||
    (op === 36n) ||
    (op === 37n) ||
    (op === 38n) ||
    (op === 56n) ||
    (op === 57n) ||
    (op === 58n) ||
    (op === 61n) ||
    (op === 62n) ||
    (op === 63n) ||
    (op === 64n) ||
    (op === 67n) ||
    (op === 69n) ||
    (op === 77n) ||
    (op === 78n) ||
    (op === 137n) ||
    (op === 138n) ||
    (op === 139n) ||
    (op === 141n) ||
    (op === 143n) ||
    (op === 148n) ||
    (op === 163n) ||
    (op === 183n) ||
    (op === 189n) ||
    (op === 207n) ||
    (op === 261n))) {
    return nth(1n, ins);
  } else if (((op === 76n) || (op === 140n) || (op === 145n))) {
    return nth(2n, ins);
  } else {
    return -1n;
  }
}

/**
 * Parse contiguous x86-64 canonical prologue starting at `(18 5) (1 5 4)` with NO interior labels.
 * Records exact `[rbp + off]` save slot per callee-saved register; forbids any `push` after `sub rsp, N`
 * and requires every prologue store strictly below saved `rbp` (`off <= -8`) and disjoint from prior slots.
 */
// local
function xaObjFsX64ParseProlSaves(xs: unknown, slotM: unknown, sOffs: unknown, pushOff: unknown, subSeen: unknown): unknown {
  if ((xs === null)) {
    return [slotM, sOffs, null];
  } else {
    const ins = head(xs);
    const op = (pairp(ins) ? head(ins) : -1n);
    if (((!al_truthy(subSeen)) && (op === 20n) && (!(al_truthy(xaObjFsOffHitsSlotP(pushOff, sOffs)))))) {
      return xaObjFsX64ParseProlSaves(tail(xs), slotM, cons(pushOff, sOffs), al_wrap((pushOff - 8n)), null);
    } else if (((!al_truthy(subSeen)) && (op === 18n) && (!(al_truthy(xaObjFsOffHitsSlotP(pushOff, sOffs)))))) {
      return xaObjFsX64ParseProlSaves(tail(xs), mapPut(slotM, nth(1n, ins), pushOff), cons(pushOff, sOffs), al_wrap((pushOff - 8n)), null);
    } else if (((op === 12n) && al_equal(nth(1n, ins), 4n))) {
      return xaObjFsX64ParseProlSaves(tail(xs), slotM, sOffs, pushOff, true);
    } else if (((op === 3n) &&
      al_equal(nth(1n, ins), 5n) &&
      al_truthy(xaObjFsX64CsaveP(nth(3n, ins))) &&
      numberp(nth(2n, ins)) &&
      (nth(2n, ins) <= -8n) &&
      (!(al_truthy(xaObjFsOffHitsSlotP(nth(2n, ins), sOffs)))))) {
      return xaObjFsX64ParseProlSaves(tail(xs), mapPut(slotM, nth(3n, ins), nth(2n, ins)), cons(nth(2n, ins), sOffs), pushOff, subSeen);
    } else {
      return [slotM, sOffs, xs];
    }
  }
}

// local
function xaObjFsX64ParseProl(fr: unknown): unknown {
  if ((pairp(fr) &&
    pairp(tail(fr)) &&
    al_equal(head(fr), [18n, 5n]) &&
    al_equal(nth(1n, fr), [1n, 5n, 4n]))) {
    return xaObjFsX64ParseProlSaves(tail(tail(fr)), new Map(), null, -8n, null);
  } else {
    return null;
  }
}

/** Walk backwards from epilogue teardown; first-seen (last-before-ret) load per register is its final architectural value. */
// local
function xaObjFsX64CollectRestores(revPrev: unknown, m: unknown): unknown {
  if ((revPrev === null)) {
    return m;
  } else {
    const ins = head(revPrev);
    const op = (pairp(ins) ? head(ins) : -1n);
    if (((op === 2n) && al_equal(nth(2n, ins), 5n) && al_truthy(xaObjFsX64CsaveP(nth(1n, ins))))) {
      const r = nth(1n, ins);
      return xaObjFsX64CollectRestores(tail(revPrev), (m.has(r) ? m : mapPut(m, r, nth(3n, ins))));
    } else {
      return m;
    }
  }
}

// local
function xaObjFsSlotsMatchP(ks: unknown, slotM: unknown, restM: unknown): unknown {
  if ((ks === null)) {
    return true;
  } else if (al_equal((restM.get(head(ks)) ?? null), (slotM.get(head(ks)) ?? null))) {
    return xaObjFsSlotsMatchP(tail(ks), slotM, restM);
  } else {
    return null;
  }
}

/** Check overlap of an 8-byte slot `[off, off+8)` against accumulated saved slot offsets `offs`. */
// local
function xaObjFsOffHitsSlotP(off: unknown, offs: unknown): unknown {
  if ((offs === null)) {
    return null;
  } else if (((off < al_wrap((head(offs) + 8n))) && (al_wrap((off + 8n)) > head(offs)))) {
    return true;
  } else {
    return xaObjFsOffHitsSlotP(off, tail(offs));
  }
}

/**
 * Truncate an audited block's instructions immediately after its first `ret` or unconditional `jmp`/`b`
 * so zero dead trailing instructions after a terminator can ever enter `.text` unaudited.
 */
// local
function xaObjFsTrimBlock(xs: unknown, isA64: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const op = (pairp(ins) ? head(ins) : null);
    const termP = (
      al_truthy(isA64)
        ? (al_eq(op, sym("ret")) || al_eq(op, sym("b")))
        : (numberp(op) && (al_bool((op === 21n)) || (al_bool((op === 7n)) || al_bool((op === 8n)))))
    );
    if (al_truthy(termP)) {
      return reverse(cons(ins, acc));
    } else {
      return xaObjFsTrimBlock(tail(xs), isA64, cons(ins, acc));
    }
  }
}

/** Re-emit ONLY CFG-audited reachable blocks (trimmed at their audited terminator) in layout order. */
// local
function xaObjFsKeepSeenBlks(blks: unknown, seen: unknown, isA64: unknown, acc: unknown): unknown {
  if ((blks === null)) {
    return xaObjFlattenIrsRev(reverse(acc), null);
  } else {
    const b = head(blks);
    const lbl = head(b);
    if (seen.has(lbl)) {
      const hdr = (al_truthy(isA64) ? [sym("lbl"), lbl] : [0n, lbl]);
      return xaObjFsKeepSeenBlks(tail(blks), seen, isA64, cons(cons(hdr, xaObjFsTrimBlock(tail(b), isA64, null)), acc));
    } else {
      return xaObjFsKeepSeenBlks(tail(blks), seen, isA64, acc);
    }
  }
}

/**
 * 2-state CFG frame proof for x86-64 helpers: every reachable block has a unique frame state (`'pre` or `'framed`).
 * Pre-frame blocks may not write callee-saved GPRs or call; entering canonical prologue transitions `'pre -> 'framed`;
 * framed blocks preserve `rbp` and saved `[rbp+off]` slots immutably, allow `call` only to `need`, and restore exact slots on exit.
 */
// local
function xaObjFsX64BlkStep(xs: unknown, st: unknown, slotM: unknown, sOffs: unknown, codeOk: unknown, need: unknown, prev: unknown, succs: unknown): unknown {
  if ((xs === null)) {
    return [true, st, slotM, sOffs, succs];
  } else {
    const ins = head(xs);
    const op = (pairp(ins) ? head(ins) : -1n);
    if ((al_eq(st, sym("pre")) && al_equal(ins, [18n, 5n]))) {
      const pr = xaObjFsX64ParseProl(xs);
      if ((pr === null)) {
        return [null, "non-canonical x86-64 prologue"];
      } else {
        return xaObjFsX64BlkStep(nth(2n, pr), sym("framed"), nth(0n, pr), nth(1n, pr), codeOk, need, null, succs);
      }
    } else {
      const ctl = xaObjFsX64CtlTarget(ins);
      const dat = xaObjFsX64DataTarget(ins);
      const dst = xaObjFsX64DstReg(ins);
      const isJcc = (al_bool((op === 5n)) || al_bool((op === 6n)));
      const isJmp = (al_bool((op === 7n)) || al_bool((op === 8n)));
      const isCall = al_bool((op === 9n));
      const isTail = (al_truthy(isJmp) ? (stringp(ctl) && al_bool(need.has(ctl))) : null);
      const isExit = ((op === 21n) ? true : isTail);
      const isStore = (
        al_bool((op === 3n)) ||
        (al_bool((op === 39n)) || (al_bool((op === 142n)) || al_bool((op === 144n))))
      );
      const badStore = (
        al_truthy(isStore)
          ? (
            (!(al_eq(st, sym("framed"))))
              ? true
              : (
                (!(al_equal(nth(1n, ins), 5n)))
                  ? true
                  : (
                    (!(numberp(nth(2n, ins))))
                      ? true
                      : ((nth(2n, ins) > -8n) ? true : xaObjFsOffHitsSlotP(nth(2n, ins), sOffs))
                  )
              )
          )
          : null
      );
      const isEpilMovRsp = (
        al_eq(st, sym("framed")) &&
        (al_equal(ins, [1n, 4n, 5n]) && (pairp(tail(xs)) && al_equal(head(tail(xs)), [19n, 5n])))
      );
      const isEpilPop = (
        al_eq(st, sym("framed"))
          ? (
            al_equal(ins, [19n, 5n])
              ? (
                pairp(tail(xs))
                  ? (() => {
                    const nx = head(tail(xs));
                    const nop = (pairp(nx) ? head(nx) : -1n);
                    return (
                      al_bool((nop === 21n)) ||
                      (
                        (al_bool((nop === 7n)) || al_bool((nop === 8n))) &&
                        (stringp(nth(1n, nx)) && al_bool(need.has(nth(1n, nx))))
                      )
                    );
                  })()
                  : null
              )
              : null
          )
          : null
      );
      const epilOk = (
        ((!(al_eq(st, sym("framed")))) || (!al_truthy(isExit)))
          ? true
          : (
            pairp(prev)
              ? (
                pairp(tail(prev))
                  ? (
                    al_equal(head(prev), [19n, 5n])
                      ? (
                        al_equal(nth(1n, prev), [1n, 4n, 5n])
                          ? xaObjFsSlotsMatchP(mapKeys(slotM), slotM, xaObjFsX64CollectRestores(tail(tail(prev)), new Map()))
                          : null
                      )
                      : null
                  )
                  : null
              )
              : null
          )
      );
      const err = ((!al_truthy(xaObjFsX64OpOkP(op))) ? ("disallowed opcode " + al_str(op)) : ((al_truthy(isCall) && ((!stringp(ctl)) || (!need.has(ctl)))) ? "call target outside audited helpers" : (((!al_truthy(isCall)) && stringp(ctl) && (!codeOk.has(ctl))) ? ("disallowed ctl target " + ctl) : ((stringp(dat) && (!((op === 16n) && al_equal(dat, "rt_val_t")))) ? ("disallowed data target " + dat) : ((al_eq(st, sym("pre")) && ((op === 18n) || (op === 19n) || (op === 20n) || al_truthy(isCall))) ? "stack/call before prologue" : ((al_eq(st, sym("pre")) && al_equal(dst, 4n)) ? "clobbered rsp before prologue" : ((al_eq(st, sym("pre")) && al_truthy(xaObjFsX64CsaveP(dst))) ? ("pre-frame csave write " + al_str(dst)) : ((al_eq(st, sym("framed")) &&
        ((op === 18n) || (op === 20n) || ((op === 19n) && (!al_truthy(isEpilPop))))) ? "unbalanced push/pop" : ((al_eq(st, sym("framed")) && al_equal(dst, 5n)) ? "clobbered rbp" : ((al_eq(st, sym("framed")) && al_equal(dst, 4n) && (!al_truthy(isEpilMovRsp))) ? "clobbered rsp" : (al_truthy(badStore) ? "store outside framed local spill slots" : ((al_eq(st, sym("framed")) && al_truthy(xaObjFsX64CsaveP(dst)) && (!slotM.has(dst))) ? ("unsaved csave reg " + al_str(dst)) : ((!al_truthy(epilOk)) ? "missing/mismatched epilogue restore" : null)))))))))))));
      if ((!(err === null))) {
        return [null, (err + " in " + al_str(ins))];
      } else if (al_truthy(isExit)) {
        return [true, st, slotM, sOffs, succs];
      } else if ((al_truthy(isJmp) && (!(ctl === null)))) {
        return [true, st, slotM, sOffs, cons([ctl, st, slotM, sOffs], succs)];
      } else if ((al_truthy(isJcc) && (!(ctl === null)))) {
        return xaObjFsX64BlkStep(tail(xs), st, slotM, sOffs, codeOk, need, cons(ins, prev), cons([ctl, st, slotM, sOffs], succs));
      } else {
        return xaObjFsX64BlkStep(tail(xs), st, slotM, sOffs, codeOk, need, cons(ins, prev), succs);
      }
    }
  }
}

// local
function xaObjFsX64CfgAudit(wl: unknown, bmap: unknown, nmap: unknown, codeOk: unknown, need: unknown, seen: unknown): unknown {
  if ((wl === null)) {
    return cons(true, seen);
  } else {
    const it = head(wl);
    const lbl = nth(0n, it);
    const st = nth(1n, it);
    const sm = nth(2n, it);
    const so = nth(3n, it);
    const prev = (seen.get(lbl) ?? null);
    if ((!(prev === null))) {
      if ((al_eq(nth(0n, prev), st) && al_equal(nth(1n, prev), sm) && al_equal(nth(2n, prev), so))) {
        return xaObjFsX64CfgAudit(tail(wl), bmap, nmap, codeOk, need, seen);
      } else {
        return cons(null, ("frame-state conflict at block " + al_str(lbl)));
      }
    } else if ((!bmap.has(lbl))) {
      return cons(null, ("missing local block " + al_str(lbl)));
    } else {
      const ins = (bmap.get(lbl) ?? null);
      const r = xaObjFsX64BlkStep(ins, st, sm, so, codeOk, need, null, null);
      if ((head(r) === null)) {
        return cons(null, nth(1n, r));
      } else {
        const ftP = (() => {
          const rv = reverse(ins);
          return (
            (rv === null)
              ? true
              : (() => {
                const op = (pairp(head(rv)) ? head(head(rv)) : -1n);
                return (al_bool((!(op === 21n))) && (al_bool((!(op === 7n))) && al_bool((!(op === 8n)))));
              })()
          );
        })();
        const nxt = (al_truthy(ftP) ? (nmap.get(lbl) ?? null) : null);
        const wl1 = ((nxt === null) ? tail(wl) : cons([nxt, nth(1n, r), nth(2n, r), nth(3n, r)], tail(wl)));
        return xaObjFsX64CfgAudit(xaAppendFast(nth(4n, r), wl1), bmap, nmap, codeOk, need, mapPut(seen, lbl, [st, sm, so]));
      }
    }
  }
}

// local
function xaObjFsX64StripLoop(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if (al_truthy(xaBeX64LeafStackChkP(xs))) {
    return xaObjFsX64StripLoop(tail(tail(tail(xs))), acc);
  } else if (al_equal(head(xs), [150n, 224n, 0n])) {
    return xaObjFsX64StripLoop(tail(xs), acc);
  } else {
    return xaObjFsX64StripLoop(tail(xs), cons(head(xs), acc));
  }
}

// local
function xaObjFsX64StripFn(ir: unknown, need: unknown): unknown {
  if (((ir === null) || (!pairp(head(ir))) || (!(al_equal(head(head(ir)), 0n))))) {
    return cons(null, "missing entry label");
  } else {
    const hdr = head(ir);
    const flbl = nth(1n, hdr);
    const b0 = xaBeX64LeafStripDbg(tail(ir), null);
    const b1 = xaObjFsX64StripLoop(b0, null);
    const codeOk = xaObjFsX64LocalDefs(ir, need);
    const blks = xaBeX64LeafSplit(b1, flbl, null, null);
    const bmap = xaBeX64LeafBlkMap(blks, new Map());
    const nmap = xaBeX64LeafNextMap(blks, new Map());
    const ar = (
      (b1 === null)
        ? cons(null, "empty body")
        : xaObjFsX64CfgAudit([[flbl, sym("pre"), new Map(), null]], bmap, nmap, codeOk, need, new Map())
    );
    if (al_truthy(head(ar))) {
      return cons(true, xaObjFsKeepSeenBlks(blks, tail(ar), null, null));
    } else {
      return ar;
    }
  }
}

// local
function xaObjFsX64ExtRefs(insts: unknown, defM: unknown, acc: unknown): unknown {
  if ((insts === null)) {
    return acc;
  } else {
    const ins = head(insts);
    const c = xaObjFsX64CtlTarget(ins);
    const d = xaObjFsX64DataTarget(ins);
    const lbl = (stringp(c) ? c : d);
    return xaObjFsX64ExtRefs(tail(insts), defM, ((stringp(lbl) && ((defM.get(lbl) ?? null) === null)) ? cons(lbl, acc) : acc));
  }
}

/**
 * Drop trailing `(141 0)` (`movzbl %al, %eax`) before `(21)` (`ret`) in a straight-line body when `%rax` is already 0 on entry
 * and untouched before `(140 cc 0)` (proven by `nn-fast-p` + `nnz-p` where every edge to `l-tag` has `%rax == 0`).
 */
// local
function xaObjFsX64DropRax0Zext(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (((head(head(xs)) === 140n) &&
    (nth(2n, head(xs)) === 0n) &&
    pairp(tail(xs)) &&
    al_equal(head(tail(xs)), [141n, 0n]) &&
    pairp(tail(tail(xs))) &&
    al_equal(head(tail(tail(xs))), [21n]) &&
    (tail(tail(tail(xs))) === null))) {
    return reverse(cons([21n], cons(head(xs), acc)));
  } else if (al_truthy((() => {
    const op = head(head(xs));
    return (
      al_bool((op === 0n)) ||
      (
        al_bool((op === 5n)) ||
        (
          al_bool((op === 6n)) ||
          (
            al_bool((op === 7n)) ||
            (al_bool((op === 8n)) || (al_bool((op === 9n)) || al_bool((op === 21n))))
          )
        )
      )
    );
  })())) {
    return null;
  } else {
    const m = xaBeX64CcwInsGprMask(head(xs));
    if (((m >= 0n) && ((m & 1n) === 0n))) {
      return xaObjFsX64DropRax0Zext(tail(xs), cons(head(xs), acc));
    } else {
      return null;
    }
  }
}

/**
 * Reuse entry-proven `%r11 == 0` in straight-line freestanding leaf body: replace `(163 u u)` + `(76 cc d u)` with `(76 cc d 11)`
 * when `r11` is otherwise unused and `u` is only read by `(76 cc d u)`. Returns rewritten body or original `body`.
 */
// local
function xaObjFsX64R11OkP(xs: unknown, u: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if (al_equal(head(xs), [21n])) {
    return al_bool((tail(xs) === null));
  } else if (al_truthy((() => {
    const op = head(head(xs));
    return (
      al_bool((op === 0n)) ||
      (
        al_bool((op === 5n)) ||
        (
          al_bool((op === 6n)) ||
          (
            al_bool((op === 7n)) ||
            (al_bool((op === 8n)) || (al_bool((op === 9n)) || al_bool((op === 21n))))
          )
        )
      )
    );
  })())) {
    return null;
  } else if (((head(head(xs)) === 76n) &&
    (nth(3n, head(xs)) === u) &&
    (!(nth(2n, head(xs)) === u)) &&
    (!(nth(2n, head(xs)) === 11n)))) {
    return xaObjFsX64R11OkP(tail(xs), u);
  } else {
    const m = xaBeX64CcwInsGprMask(head(xs));
    if (((m >= 0n) && ((m & al_wrap((1n << 11n))) === 0n) && ((m & al_wrap((1n << (u & 63n)))) === 0n))) {
      return xaObjFsX64R11OkP(tail(xs), u);
    } else {
      return null;
    }
  }
}

// local
function xaObjFsX64R11Rw(xs: unknown, u: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    return xaObjFsX64R11Rw(tail(xs), u, cons(
      (((head(ins) === 76n) && (nth(3n, ins) === u)) ? [76n, nth(1n, ins), nth(2n, ins), 11n] : ins),
      acc
    ));
  }
}

// local
function xaObjFsX64ReuseR11Zero(xs: unknown, pre: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (((head(head(xs)) === 163n) &&
    (nth(1n, head(xs)) === nth(2n, head(xs))) &&
    (!(nth(1n, head(xs)) === 0n)) &&
    (!(nth(1n, head(xs)) === 11n)) &&
    al_truthy(xaObjFsX64R11OkP(tail(xs), nth(1n, head(xs)))))) {
    return xaRevPrepend(pre, xaObjFsX64R11Rw(tail(xs), nth(1n, head(xs)), null));
  } else if (((head(head(xs)) === 4n) && (!(nth(1n, head(xs)) === 11n)))) {
    return xaObjFsX64ReuseR11Zero(tail(xs), cons(head(xs), pre));
  } else {
    return null;
  }
}

/** Emit one x86-64 freestanding export trampoline: single-load fast path + linearizable single-word atomic CAS slow path. */
// local
function xaObjFsX64Tramp(d: unknown, flbl: unknown, idx: unknown, fnLblMap: unknown, td: unknown, need: unknown): unknown {
  const cSym = xaFfiExpCSym(d);
  const params = xaFfiExpParams(d);
  const retTy = al_str(xaFfiExpRet(d));
  const onErr = xaFfiExpOnError(d);
  const untagR = xaBeX64LeafUntagCloneTryEx(d, flbl, idx, td);
  const untag0 = ((untagR === null) ? null : head(untagR));
  const nnzP = ((!(untagR === null)) ? tail(untagR) : null);
  const clone0 = ((untag0 === null) ? xaBeX64LeafCloneTry(d, flbl, idx, td) : untag0);
  const untagP = al_bool((!(untag0 === null)));
  const clRes = ((!(clone0 === null)) ? cons(clone0, need) : ((!(al_truthy(xaObjFsCallSigOkP(params, retTy)))) ? null : (() => {
    const reqFx = (al_equal(retTy, "i64") || al_equal(retTy, "int"));
    const cl = xaObjFsAirClosure([cons(flbl, reqFx)], idx, fnLblMap, new Map());
    if ((cl === null)) {
      return null;
    } else {
      return cons(
        xaAppendFast([[18n, 5n], [9n, flbl], [19n, 5n]], xaAppendFast(xaBeX64LeafRetConv(retTy), [[21n]])),
        xaObjFsMergeKeys(mapKeys(cl), need)
      );
    }
  })()));
  if ((clRes === null)) {
    throw new Error(("--freestanding requires zero-GC pure-scalar exports (failed on " + cSym + ")"));
  } else {
    const body0 = head(clRes);
    const need1 = tail(clRes);
    const has64 = xaObjFsX64HasChk64P(params);
    const nnFastP = (al_truthy(untagP) ? (al_truthy(has64) ? al_bool((xaListLen(params) <= 5n)) : null) : null);
    const body1 = (
      (al_truthy(nnFastP) && al_truthy(nnzP) && pairp(body0) && (head(head(body0)) === 0n))
        ? (() => {
          const dz = xaObjFsX64DropRax0Zext(tail(body0), null);
          if ((dz === null)) {
            return body0;
          } else {
            return cons(head(body0), dz);
          }
        })()
        : body0
    );
    const body = (
      (al_truthy(nnFastP) && pairp(body1) && (head(head(body1)) === 0n))
        ? (() => {
          const rz = xaObjFsX64ReuseR11Zero(tail(body1), null);
          if ((rz === null)) {
            return body1;
          } else {
            return cons(head(body1), rz);
          }
        })()
        : body1
    );
    const lSlow = (".Lfs_slow_" + cSym);
    const lOvf = (".Lfs_ovf_" + cSym);
    const lTag = (".Lfs_tag_" + cSym);
    const lOk = (al_truthy(nnzP) ? (".Lfs_ok_" + cSym) : lTag);
    const lUninit = (".Lfs_uninit_" + cSym);
    const lSh = (".Lfs_sh_" + cSym);
    const lRetu = (".Lfs_retu_" + cSym);
    const g0a = cons([16n, 11n, "rt_lib_fs_guard"], cons([0n, cSym], [[51n]]));
    const g0 = (al_truthy(has64) ? g0a : cons([10n, 11n, 0n], g0a));
    const g1 = cons(
      [5n, "ne", lSlow],
      (al_truthy(nnFastP) ? xaBeX64LeafChkNnArgs(params, g0) : xaBeX64LeafChkArgsTd(params, null, g0))
    );
    const g2 = (
      al_truthy(untagP)
        ? cons([0n, lTag], g1)
        : xaBeX64LeafTagArgsTd(params, 0n, 0n, 0n, null, cons([0n, lTag], g1))
    );
    const s0 = cons([27n, 11n, 11n], [[0n, lSlow]]);
    const s1 = (al_truthy(has64) ? cons([5n, "ne", lOvf], xaBeX64LeafChkArgsTd(params, null, s0)) : s0);
    const s1b = (
      al_truthy(nnFastP)
        ? (() => {
          const __th_1 = s1;
          const __th_2 = cons([16n, 0n, "rt_lib_fs_guard"], __th_1);
          const __th_3 = cons([10n, 0n, 0n], __th_2);
          return cons([5n, "e", lOk], __th_3);
        })()
        : s1
    );
    const s1c = (() => {
      const __th_1 = s1b;
      const __th_2 = cons([15n, 10n, "rt_lib_fs_guard"], __th_1);
      const __th_3 = cons([4n, 0n, 2n], __th_2);
      const __th_4 = cons([27n, 11n, 11n], __th_3);
      const __th_5 = cons([74n, 10n, 0n, 11n], __th_4);
      const __th_6 = cons([5n, "e", lOk], __th_5);
      const __th_7 = cons([10n, 0n, 0n], __th_6);
      const __th_8 = cons([5n, "e", lOk], __th_7);
      return cons([7n, lUninit], __th_8);
    })();
    const s1d = (
      al_truthy(nnzP)
        ? (() => {
          const __th_1 = s1c;
          const __th_2 = cons([0n, lOk], __th_1);
          const __th_3 = xaBeX64LeafNnTestRax(params, 0n, null, __th_2);
          const __th_4 = cons([5n, "e", lTag], __th_3);
          const __th_5 = cons([27n, 0n, 0n], __th_4);
          return cons([21n], __th_5);
        })()
        : s1c
    );
    const s2 = (() => {
      const __th_1 = s1d;
      const __th_2 = cons([0n, lOvf], __th_1);
      const __th_3 = cons([15n, 10n, "rt_lib_fs_guard"], __th_2);
      const __th_4 = cons([27n, 0n, 0n], __th_3);
      const __th_5 = cons([4n, 11n, 2n], __th_4);
      const __th_6 = cons([74n, 10n, 0n, 11n], __th_5);
      const __th_7 = cons([5n, "e", lRetu], __th_6);
      const __th_8 = cons([10n, 0n, 2n], __th_7);
      const __th_9 = cons([5n, "e", lRetu], __th_8);
      const __th_10 = cons([0n, lUninit], __th_9);
      const __th_11 = cons([10n, 0n, 1n], __th_10);
      const __th_12 = cons([5n, "ne", lSh], __th_11);
      const __th_13 = cons([4n, 11n, 4n], __th_12);
      const __th_14 = cons([74n, 10n, 0n, 11n], __th_13);
      const __th_15 = cons([5n, "ne", lSlow], __th_14);
      const __th_16 = cons([7n, lRetu], __th_15);
      const __th_17 = cons([0n, lSh], __th_16);
      const __th_18 = cons([10n, 0n, 3n], __th_17);
      const __th_19 = cons([5n, "e", (lSh + "_w")], __th_18);
      const __th_20 = cons([10n, 0n, 5n], __th_19);
      const __th_21 = cons([5n, "ne", lRetu], __th_20);
      const __th_22 = cons([0n, (lSh + "_w")], __th_21);
      const __th_23 = cons([4n, 11n, 6n], __th_22);
      const __th_24 = cons([74n, 10n, 0n, 11n], __th_23);
      const __th_25 = cons([5n, "ne", lSlow], __th_24);
      const __th_26 = cons([0n, lRetu], __th_25);
      return xaObjFsX64RetErr(retTy, onErr, __th_26);
    })();
    return cons(xaRevPrepend(g2, xaAppendFast(body, reverse(s2))), need1);
  }
}

// local
function xaObjFsX64EmitHelpers(uIrs: unknown, need: unknown, acc: unknown): unknown {
  if ((uIrs === null)) {
    return xaObjFlattenIrsRev(reverse(acc), null);
  } else {
    const ir = head(uIrs);
    const lbl = ((pairp(ir) && pairp(head(ir)) && al_equal(head(head(ir)), 0n)) ? nth(1n, head(ir)) : null);
    if ((stringp(lbl) && need.has(lbl))) {
      const st = xaObjFsX64StripFn(ir, need);
      if ((head(st) === null)) {
        throw new Error(("--freestanding rejected non-freestanding x86-64 helper " + (lbl + (": " + tail(st)))));
      } else {
        return xaObjFsX64EmitHelpers(tail(uIrs), need, cons(tail(st), acc));
      }
    } else {
      return xaObjFsX64EmitHelpers(tail(uIrs), need, acc);
    }
  }
}

// local
function xaObjFsX64TrampsLoop(exps: unknown, fnLblMap: unknown, idx: unknown, td: unknown, need: unknown, acc: unknown): unknown {
  if ((exps === null)) {
    return cons(xaObjFlattenIrsRev(reverse(acc), null), need);
  } else {
    const d = head(exps);
    const flbl = xaObjResolveFnLbl(xaFfiExpAlienFn(d), fnLblMap);
    const r = xaObjFsX64Tramp(d, flbl, idx, fnLblMap, td, need);
    return xaObjFsX64TrampsLoop(tail(exps), fnLblMap, idx, td, tail(r), cons(head(r), acc));
  }
}

/** Emit a freestanding zero-GC, zero-libc, `0`-undefined-symbol x86-64-linux ELF64 `.o` object. */
/** @caps (!fs-ro !try) */
export function xaObjEmitX64Freestanding(lmod1: unknown, cmod0: unknown, topFn: unknown, exps: unknown, exts: unknown, cbs: unknown, libPfx: unknown, tgtDesc: unknown, fnLblMap: unknown, uIrs: unknown): unknown {
  const _v = xaObjFsValidate(lmod1, cmod0, topFn, exps, exts, cbs);
  const idx = xaBeX64LeafIndex(xaAirModFuncs(lmod1), uIrs, new Map());
  const lifeIr = xaObjFsX64Lifecycle(libPfx);
  const tr = xaObjFsX64TrampsLoop(exps, fnLblMap, idx, tgtDesc, new Map(), null);
  const helpIr = xaObjFsX64EmitHelpers(uIrs, tail(tr), null);
  const ncode = xaNormInsts(xaAppendFast(lifeIr, xaAppendFast(head(tr), helpIr)));
  const ndata = xaNormInsts(xaObjFsDataX64());
  const defM = (() => {
    const __th_1 = new Map();
    const __th_2 = xaObjX64CollectDefs(ncode, __th_1);
    return xaObjX64CollectDefs(ndata, __th_2);
  })();
  const extSyms = xaObjFsX64ExtRefs(ncode, defM, null);
  const _z = (
    (extSyms === null)
      ? true
      : (() => { throw new Error(("--freestanding internal error: unresolved external symbols: " + al_str(extSyms))); })()
  );
  const gdefs = xaAppendFast(xaObjLifeNamesOpt(libPfx, null), xaObjExportCSyms(exps, null));
  const bopts = [
    cons(sym("lib-p"), true),
    cons(sym("lib-pfx"), (stringp(libPfx) ? libPfx : "")),
    cons(sym("rt-bss-labels"), null),
    cons(sym("tc-r15"), null),
    cons(sym("win64"), null),
    cons(sym("target"), tgtDesc)
  ];
  const bundle = xaEmitX64ObjBundleOpts(ncode, ndata, 0n, gdefs, null, bopts);
  return xaObjEmitElfWithDbg(bundle, cmod0, tgtDesc);
}

/** Emit AArch64 freestanding error return sequence for return type `ret-ty` and sentinel `on-err`. */
// local
function xaObjFsA64RetErr(retTy: unknown, onErr: unknown, acc: unknown): unknown {
  const v = (numberp(onErr) ? onErr : 0n);
  if (al_equal(retTy, "void")) {
    return cons([sym("ret")], acc);
  } else if ((al_equal(retTy, "f64") || al_equal(retTy, "f32"))) {
    return cons([sym("ret")], cons([sym("fmov-dx"), 0n, 0n], cons([sym("movz"), 0n, 0n, 0n], acc)));
  } else {
    return cons([sym("ret")], xaBeA64EmitImm64Onto(0n, v, acc));
  }
}

/** Emit the 5 AArch64 freestanding lifecycle exports using one linearizable 7-state atomic word (`rt_lib_fs_guard`). */
// local
function xaObjFsA64Lifecycle(libPfx: unknown): unknown {
  const pfx = (stringp(libPfx) ? libPfx : "");
  return [
    [sym("lbl"), (pfx + "alien_abi_version")],
    [sym("movz"), 0n, 1n, 0n],
    [sym("ret")],
    [sym("lbl"), (pfx + "alien_lib_thread_detach")],
    [sym("movz"), 0n, 0n, 0n],
    [sym("ret")],
    [sym("lbl"), (pfx + "alien_last_error")],
    [sym("adr-lbl"), 9n, "rt_lib_fs_guard"],
    [sym("ldar-x"), 10n, 9n],
    [sym("cmp-i"), 10n, 2n],
    [sym("bcond"), "eq", ".Lfs_a64_le_ovf"],
    [sym("cmp-i"), 10n, 5n],
    [sym("bcond"), "eq", ".Lfs_a64_le_shut"],
    [sym("cmp-i"), 10n, 4n],
    [sym("bcond"), "eq", ".Lfs_a64_le_un"],
    [sym("cmp-i"), 10n, 6n],
    [sym("bcond"), "eq", ".Lfs_a64_le_un"],
    [sym("movz"), 0n, 0n, 0n],
    [sym("ret")],
    [sym("lbl"), ".Lfs_a64_le_ovf"],
    [sym("adr-lbl"), 0n, "rt_fs_msg_ovf"],
    [sym("ret")],
    [sym("lbl"), ".Lfs_a64_le_shut"],
    [sym("adr-lbl"), 0n, "rt_fs_msg_shut"],
    [sym("ret")],
    [sym("lbl"), ".Lfs_a64_le_un"],
    [sym("adr-lbl"), 0n, "rt_fs_msg_uninit"],
    [sym("ret")],
    [sym("lbl"), (pfx + "alien_lib_shutdown")],
    [sym("adr-lbl"), 9n, "rt_lib_fs_guard"],
    [sym("movz"), 10n, 3n, 0n],
    [sym("stlr-x"), 10n, 9n],
    [sym("movz"), 0n, 0n, 0n],
    [sym("ret")],
    [sym("lbl"), (pfx + "alien_lib_init")],
    [sym("adr-lbl"), 9n, "rt_lib_fs_guard"],
    [sym("lbl"), ".Lfs_a64_init_lp"],
    [sym("ldaxr-x"), 10n, 9n],
    [sym("cmp-i"), 10n, 1n],
    [sym("bcond"), "eq", ".Lfs_a64_init_go"],
    [sym("cmp-i"), 10n, 4n],
    [sym("bcond"), "eq", ".Lfs_a64_init_go"],
    [sym("cbz"), 10n, ".Lfs_a64_init_ok"],
    [sym("cmp-i"), 10n, 2n],
    [sym("bcond"), "eq", ".Lfs_a64_init_ok"],
    [sym("movz"), 11n, 5n, 0n],
    [sym("stlxr-x"), 12n, 11n, 9n],
    [sym("cbnz"), 12n, ".Lfs_a64_init_lp"],
    [sym("movn"), 0n, 0n, 0n],
    [sym("ret")],
    [sym("lbl"), ".Lfs_a64_init_go"],
    [sym("movz"), 11n, 0n, 0n],
    [sym("stlxr-x"), 12n, 11n, 9n],
    [sym("cbnz"), 12n, ".Lfs_a64_init_lp"],
    [sym("lbl"), ".Lfs_a64_init_ok"],
    [sym("movz"), 0n, 0n, 0n],
    [sym("ret")]
  ];
}

/** Positive AArch64 helper MIR audit: opcode allowlist + no `x28` + split code/data target + path/slot-sound frame proof. */
// local
function xaObjFsA64InstOkP(ins: unknown): unknown {
  const op = (pairp(ins) ? head(ins) : null);
  switch (op) {
    case sym("lbl"):
    case sym("b"):
    case sym("bl"):
    case sym("bcond"):
    case sym("bcond-far"):
    case sym("ret"):
    case sym("nop"):
    case sym("align8"):
    case sym("align16"):
    case sym("align32"):
    {
      return true;
    }
    case sym("movz"):
    case sym("movk"):
    case sym("movn"):
    case sym("cmp-i"):
    case sym("cmn-i"):
    case sym("cmp-i12"):
    case sym("cmn-i12"):
    case sym("tst-bm"):
    case sym("tst-bm0"):
    case sym("cbz"):
    case sym("cbnz"):
    case sym("cbz-far"):
    case sym("cbnz-far"):
    case sym("tbz"):
    case sym("tbnz"):
    case sym("tbz-far"):
    case sym("tbnz-far"):
    case sym("cset"):
    case sym("ccmp-i"):
    case sym("adr-lbl"):
    case sym("adr-ldr-x"):
    case sym("adrp-ldr-lbl"):
    {
      return al_bool((!(al_equal(nth(1n, ins), 28n))));
    }
    case sym("mov-rr"):
    case sym("mov-sp"):
    case sym("add-sp"):
    case sym("sub-sp"):
    case sym("cmp-r"):
    case sym("cmp-r-asr63"):
    case sym("tst-r"):
    case sym("cmp-r-lsl"):
    case sym("cmp-r-lsr"):
    case sym("cmp-r-asr"):
    case sym("tst-r-lsl"):
    case sym("tst-r-lsr"):
    case sym("tst-r-asr"):
    case sym("add-i"):
    case sym("sub-i"):
    case sym("add-i12"):
    case sym("sub-i12"):
    case sym("adds-i"):
    case sym("subs-i"):
    case sym("adds-i12"):
    case sym("subs-i12"):
    case sym("ror-i32"):
    case sym("ubfm"):
    case sym("sbfm"):
    case sym("and-bm"):
    case sym("orr-bm"):
    case sym("eor-bm"):
    case sym("and-bm0"):
    case sym("orr-bm0"):
    case sym("eor-bm0"):
    case sym("ldr-x"):
    case sym("str-x"):
    case sym("ldur-x"):
    case sym("stur-x"):
    case sym("ldr-w"):
    case sym("str-w"):
    case sym("ldur-w"):
    case sym("stur-w"):
    case sym("ldr-b"):
    case sym("str-b"):
    case sym("ldur-b"):
    case sym("stur-b"):
    case sym("neg-r"):
    case sym("mvn-r"):
    case sym("clz"):
    case sym("rbit"):
    case sym("rev"):
    case sym("rev32"):
    {
      return (al_bool((!(al_equal(nth(1n, ins), 28n)))) && al_bool((!(al_equal(nth(2n, ins), 28n)))));
    }
    case sym("add-r"):
    case sym("sub-r"):
    case sym("adds-r"):
    case sym("subs-r"):
    case sym("add-ext"):
    case sym("sub-ext"):
    case sym("add-r-lsl"):
    case sym("add-r-lsr"):
    case sym("add-r-asr"):
    case sym("sub-r-lsl"):
    case sym("sub-r-lsr"):
    case sym("sub-r-asr"):
    case sym("and-r"):
    case sym("bic-r"):
    case sym("orr-r"):
    case sym("orn-r"):
    case sym("eor-r"):
    case sym("and-r-lsl"):
    case sym("and-r-lsr"):
    case sym("and-r-asr"):
    case sym("orr-r-lsl"):
    case sym("orr-r-lsr"):
    case sym("orr-r-asr"):
    case sym("eor-r-lsl"):
    case sym("eor-r-lsr"):
    case sym("eor-r-asr"):
    case sym("mul"):
    case sym("smulh"):
    case sym("umulh"):
    case sym("lslv"):
    case sym("lsrv"):
    case sym("asrv"):
    case sym("rorv"):
    case sym("rorv32"):
    case sym("csel"):
    case sym("csinc"):
    case sym("csinv"):
    case sym("csneg"):
    case sym("stp-pre"):
    case sym("ldp-post"):
    case sym("stp-off"):
    case sym("ldp-off"):
    {
      return (
        al_bool((!(al_equal(nth(1n, ins), 28n)))) &&
        (al_bool((!(al_equal(nth(2n, ins), 28n)))) && al_bool((!(al_equal(nth(3n, ins), 28n)))))
      );
    }
    case sym("madd"):
    case sym("msub"):
    {
      return (
        al_bool((!(al_equal(nth(1n, ins), 28n)))) &&
        (
          al_bool((!(al_equal(nth(2n, ins), 28n)))) &&
          (al_bool((!(al_equal(nth(3n, ins), 28n)))) && al_bool((!(al_equal(nth(4n, ins), 28n)))))
        )
      );
    }
    case sym("otherwise"):
    {
      return null;
    }
    default: {
      return null;
    }
  }
}

// local
function xaObjFsA64LocalDefs(xs: unknown, m: unknown): unknown {
  if ((xs === null)) {
    return m;
  } else {
    const ins = head(xs);
    return xaObjFsA64LocalDefs(tail(xs), ((pairp(ins) && al_eq(head(ins), sym("lbl"))) ? mapPut(m, nth(1n, ins), true) : m));
  }
}

// local
function xaObjFsA64CtlTarget(ins: unknown): unknown {
  if ((!pairp(ins))) {
    return null;
  } else {
    switch (head(ins)) {
      case sym("b"):
      case sym("bl"):
      {
        return nth(1n, ins);
      }
      case sym("bcond"):
      case sym("bcond-far"):
      case sym("cbz"):
      case sym("cbnz"):
      case sym("cbz-far"):
      case sym("cbnz-far"):
      {
        return nth(2n, ins);
      }
      case sym("tbz"):
      case sym("tbnz"):
      case sym("tbz-far"):
      case sym("tbnz-far"):
      {
        return nth(3n, ins);
      }
      case sym("otherwise"):
      {
        return null;
      }
      default: {
        return null;
      }
    }
  }
}

// local
function xaObjFsA64DataTarget(ins: unknown): unknown {
  if ((!pairp(ins))) {
    return null;
  } else {
    switch (head(ins)) {
      case sym("adr-lbl"):
      case sym("adr-ldr-x"):
      case sym("adrp-ldr-lbl"):
      {
        return nth(2n, ins);
      }
      case sym("otherwise"):
      {
        return null;
      }
      default: {
        return null;
      }
    }
  }
}

// local
function xaObjFsA64CsaveP(r: unknown): unknown {
  return (
    numberp(r) &&
    ((al_bool((r >= 19n)) && al_bool((r <= 27n))) || (al_bool((r === 29n)) || al_bool((r === 30n))))
  );
}

// local
function xaObjFsA64WrReg(ins: unknown): unknown {
  const op = (pairp(ins) ? head(ins) : null);
  switch (op) {
    case sym("movz"):
    case sym("movk"):
    case sym("movn"):
    case sym("cset"):
    case sym("adr-lbl"):
    case sym("adr-ldr-x"):
    case sym("adrp-ldr-lbl"):
    case sym("mov-rr"):
    case sym("mov-sp"):
    case sym("add-sp"):
    case sym("sub-sp"):
    case sym("neg-r"):
    case sym("mvn-r"):
    case sym("clz"):
    case sym("rbit"):
    case sym("rev"):
    case sym("rev32"):
    case sym("add-i"):
    case sym("sub-i"):
    case sym("add-i12"):
    case sym("sub-i12"):
    case sym("adds-i"):
    case sym("subs-i"):
    case sym("adds-i12"):
    case sym("subs-i12"):
    case sym("ror-i32"):
    case sym("ubfm"):
    case sym("sbfm"):
    case sym("and-bm"):
    case sym("orr-bm"):
    case sym("eor-bm"):
    case sym("and-bm0"):
    case sym("orr-bm0"):
    case sym("eor-bm0"):
    case sym("add-r"):
    case sym("sub-r"):
    case sym("adds-r"):
    case sym("subs-r"):
    case sym("add-ext"):
    case sym("sub-ext"):
    case sym("add-r-lsl"):
    case sym("add-r-lsr"):
    case sym("add-r-asr"):
    case sym("sub-r-lsl"):
    case sym("sub-r-lsr"):
    case sym("sub-r-asr"):
    case sym("and-r"):
    case sym("bic-r"):
    case sym("orr-r"):
    case sym("orn-r"):
    case sym("eor-r"):
    case sym("and-r-lsl"):
    case sym("and-r-lsr"):
    case sym("and-r-asr"):
    case sym("orr-r-lsl"):
    case sym("orr-r-lsr"):
    case sym("orr-r-asr"):
    case sym("eor-r-lsl"):
    case sym("eor-r-lsr"):
    case sym("eor-r-asr"):
    case sym("mul"):
    case sym("smulh"):
    case sym("umulh"):
    case sym("lslv"):
    case sym("lsrv"):
    case sym("asrv"):
    case sym("rorv"):
    case sym("rorv32"):
    case sym("csel"):
    case sym("csinc"):
    case sym("csinv"):
    case sym("csneg"):
    case sym("madd"):
    case sym("msub"):
    case sym("ldr-x"):
    case sym("ldur-x"):
    case sym("ldr-w"):
    case sym("ldur-w"):
    case sym("ldr-b"):
    case sym("ldur-b"):
    case sym("ldar-x"):
    {
      return nth(1n, ins);
    }
    case sym("otherwise"):
    {
      return -1n;
    }
    default: {
      return null;
    }
  }
}

/** Split AArch64 helper body into layout-ordered blocks `(lbl . insts)`. */
// local
function xaObjFsA64SplitBlks(xs: unknown, cur: unknown, insts: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(cons(cons(cur, reverse(insts)), acc));
  } else if ((pairp(head(xs)) && al_eq(head(head(xs)), sym("lbl")))) {
    return xaObjFsA64SplitBlks(tail(xs), nth(1n, head(xs)), null, cons(cons(cur, reverse(insts)), acc));
  } else {
    return xaObjFsA64SplitBlks(tail(xs), cur, cons(head(xs), insts), acc);
  }
}

/**
 * Parse contiguous AArch64 canonical prologue starting at `(stp-pre 29 30 31 -2) (mov-rr 29 31)` with NO interior labels.
 * Requires every prologue store strictly below saved `x29`/`x30` (`off <= -8`, `stp-off <= -16`) and disjoint from prior slots.
 */
// local
function xaObjFsA64ParseProlSaves(xs: unknown, slotM: unknown, sOffs: unknown): unknown {
  if ((xs === null)) {
    return [slotM, sOffs, null];
  } else {
    const ins = head(xs);
    const op = (pairp(ins) ? head(ins) : null);
    if (((al_eq(op, sym("sub-i")) || al_eq(op, sym("sub-i12")) || al_eq(op, sym("sub-ext"))) &&
      al_equal(nth(1n, ins), 31n) &&
      al_equal(nth(2n, ins), 31n))) {
      return xaObjFsA64ParseProlSaves(tail(xs), slotM, sOffs);
    } else if ((al_eq(op, sym("stp-off")) &&
      al_equal(nth(3n, ins), 29n) &&
      numberp(nth(4n, ins)) &&
      al_truthy((() => {
        const b0 = al_wrap((nth(4n, ins) * 8n));
        return (
          al_bool((b0 <= -16n)) &&
          (
            al_bool((!(al_truthy(xaObjFsOffHitsSlotP(b0, sOffs))))) &&
            al_bool((!(al_truthy(xaObjFsOffHitsSlotP(al_wrap((b0 + 8n)), sOffs)))))
          )
        );
      })()))) {
      const r1 = nth(1n, ins);
      const r2 = nth(2n, ins);
      const b0 = al_wrap((nth(4n, ins) * 8n));
      const b1 = al_wrap((b0 + 8n));
      const m1 = (((r1 >= 19n) && (r1 <= 27n)) ? mapPut(slotM, r1, b0) : slotM);
      const m2 = (((r2 >= 19n) && (r2 <= 27n)) ? mapPut(m1, r2, b1) : m1);
      return xaObjFsA64ParseProlSaves(tail(xs), m2, cons(b1, cons(b0, sOffs)));
    } else if (((al_eq(op, sym("stur-x")) || al_eq(op, sym("str-x"))) &&
      al_equal(nth(2n, ins), 29n) &&
      numberp(nth(3n, ins)) &&
      (nth(3n, ins) <= -8n) &&
      (!(al_truthy(xaObjFsOffHitsSlotP(nth(3n, ins), sOffs)))))) {
      const r1 = nth(1n, ins);
      const off = nth(3n, ins);
      return xaObjFsA64ParseProlSaves(tail(xs), (((r1 >= 19n) && (r1 <= 27n)) ? mapPut(slotM, r1, off) : slotM), cons(off, sOffs));
    } else if ((al_eq(op, sym("movz")) || al_eq(op, sym("movk")) || al_eq(op, sym("nop")))) {
      if (al_equal(nth(1n, ins), 16n)) {
        return xaObjFsA64ParseProlSaves(tail(xs), slotM, sOffs);
      } else {
        return [slotM, sOffs, xs];
      }
    } else {
      return [slotM, sOffs, xs];
    }
  }
}

// local
function xaObjFsA64ParseProl(fr: unknown): unknown {
  if ((pairp(fr) &&
    pairp(tail(fr)) &&
    al_equal(head(fr), [sym("stp-pre"), 29n, 30n, 31n, -2n]) &&
    al_equal(nth(1n, fr), [sym("mov-rr"), 29n, 31n]))) {
    return xaObjFsA64ParseProlSaves(tail(tail(fr)), new Map(), null);
  } else {
    return null;
  }
}

/** Walk backwards from epilogue teardown; first-seen (last-before-ret) restore per reg is its final architectural value. */
// local
function xaObjFsA64CollectRestores(revPrev: unknown, m: unknown): unknown {
  if ((revPrev === null)) {
    return m;
  } else {
    const ins = head(revPrev);
    const op = (pairp(ins) ? head(ins) : null);
    if ((al_eq(op, sym("ldp-off")) && al_equal(nth(3n, ins), 29n))) {
      const r1 = nth(1n, ins);
      const r2 = nth(2n, ins);
      const b0 = al_wrap((nth(4n, ins) * 8n));
      const m1 = (((r1 >= 19n) && (r1 <= 27n) && (!m.has(r1))) ? mapPut(m, r1, b0) : m);
      const m2 = (((r2 >= 19n) && (r2 <= 27n) && (!m1.has(r2))) ? mapPut(m1, r2, al_wrap((b0 + 8n))) : m1);
      return xaObjFsA64CollectRestores(tail(revPrev), m2);
    } else if (((al_eq(op, sym("ldur-x")) || al_eq(op, sym("ldr-x"))) &&
      al_equal(nth(2n, ins), 29n) &&
      (nth(1n, ins) >= 19n) &&
      (nth(1n, ins) <= 27n))) {
      const r = nth(1n, ins);
      return xaObjFsA64CollectRestores(tail(revPrev), (m.has(r) ? m : mapPut(m, r, nth(3n, ins))));
    } else {
      return m;
    }
  }
}

/** 2-state CFG frame proof for AArch64 helpers (`'pre` vs `'framed`, `bl` restricted to `need`, immutable saved slots, reachable-only emit). */
// local
function xaObjFsA64BlkStep(xs: unknown, st: unknown, slotM: unknown, sOffs: unknown, codeOk: unknown, need: unknown, prev: unknown, succs: unknown): unknown {
  if ((xs === null)) {
    return [true, st, slotM, sOffs, succs];
  } else {
    const ins = head(xs);
    const op = (pairp(ins) ? head(ins) : null);
    if ((al_eq(st, sym("pre")) && al_equal(ins, [sym("stp-pre"), 29n, 30n, 31n, -2n]))) {
      const pr = xaObjFsA64ParseProl(xs);
      if ((pr === null)) {
        return [null, null, null, null, null];
      } else {
        return xaObjFsA64BlkStep(nth(2n, pr), sym("framed"), nth(0n, pr), nth(1n, pr), codeOk, need, null, succs);
      }
    } else {
      const ctl = xaObjFsA64CtlTarget(ins);
      const dat = xaObjFsA64DataTarget(ins);
      const wr1 = (al_eq(op, sym("ldp-off")) ? nth(1n, ins) : xaObjFsA64WrReg(ins));
      const wr2 = (al_eq(op, sym("ldp-off")) ? nth(2n, ins) : -1n);
      const isB = al_eq(op, sym("b"));
      const isBl = al_eq(op, sym("bl"));
      const isTail = (al_truthy(isB) ? (stringp(ctl) && al_bool(need.has(ctl))) : null);
      const isExit = (al_eq(op, sym("ret")) ? true : isTail);
      const isCond = (
        al_eq(op, sym("bcond")) ||
        (
          al_eq(op, sym("bcond-far")) ||
          (
            al_eq(op, sym("cbz")) ||
            (
              al_eq(op, sym("cbnz")) ||
              (
                al_eq(op, sym("cbz-far")) ||
                (
                  al_eq(op, sym("cbnz-far")) ||
                  (
                    al_eq(op, sym("tbz")) ||
                    (al_eq(op, sym("tbnz")) || (al_eq(op, sym("tbz-far")) || al_eq(op, sym("tbnz-far"))))
                  )
                )
              )
            )
          )
        )
      );
      const isStp = al_eq(op, sym("stp-off"));
      const isStr = (
        al_eq(op, sym("stur-x")) ||
        (
          al_eq(op, sym("str-x")) ||
          (
            al_eq(op, sym("stur-w")) ||
            (al_eq(op, sym("str-w")) || (al_eq(op, sym("stur-b")) || al_eq(op, sym("str-b"))))
          )
        )
      );
      const badStore = al_or(
        (
          al_truthy(isStp)
            ? (
              (!(al_eq(st, sym("framed"))))
                ? true
                : (
                  (!(al_equal(nth(3n, ins), 29n)))
                    ? true
                    : (
                      (!(numberp(nth(4n, ins))))
                        ? true
                        : (
                          (al_wrap((nth(4n, ins) * 8n)) > -16n)
                            ? true
                            : al_or(
                              xaObjFsOffHitsSlotP(al_wrap((nth(4n, ins) * 8n)), sOffs),
                              () => xaObjFsOffHitsSlotP(al_wrap((al_wrap((nth(4n, ins) * 8n)) + 8n)), sOffs)
                            )
                        )
                    )
                )
            )
            : null
        ),
        () => (
          al_truthy(isStr)
            ? (
              (!(al_eq(st, sym("framed"))))
                ? true
                : (
                  (!(al_equal(nth(2n, ins), 29n)))
                    ? true
                    : (
                      (!(numberp(nth(3n, ins))))
                        ? true
                        : ((nth(3n, ins) > -8n) ? true : xaObjFsOffHitsSlotP(nth(3n, ins), sOffs))
                    )
                )
            )
            : null
        )
      );
      const isEpilMovSp = (
        al_eq(st, sym("framed")) &&
        (
          al_equal(ins, [sym("mov-rr"), 31n, 29n]) &&
          (pairp(tail(xs)) && al_equal(head(tail(xs)), [sym("ldp-post"), 29n, 30n, 31n, 2n]))
        )
      );
      const isEpilLdp = (
        al_eq(st, sym("framed"))
          ? (
            al_equal(ins, [sym("ldp-post"), 29n, 30n, 31n, 2n])
              ? (
                pairp(tail(xs))
                  ? (() => {
                    const nx = head(tail(xs));
                    const nop = (pairp(nx) ? head(nx) : null);
                    return (
                      al_eq(nop, sym("ret")) ||
                      (al_eq(nop, sym("b")) && (stringp(nth(1n, nx)) && al_bool(need.has(nth(1n, nx)))))
                    );
                  })()
                  : null
              )
              : null
          )
          : null
      );
      const epilOk = (
        ((!(al_eq(st, sym("framed")))) || (!al_truthy(isExit)))
          ? true
          : (
            pairp(prev)
              ? (
                pairp(tail(prev))
                  ? (
                    al_equal(head(prev), [sym("ldp-post"), 29n, 30n, 31n, 2n])
                      ? (
                        al_equal(nth(1n, prev), [sym("mov-rr"), 31n, 29n])
                          ? xaObjFsSlotsMatchP(mapKeys(slotM), slotM, xaObjFsA64CollectRestores(tail(tail(prev)), new Map()))
                          : null
                      )
                      : null
                  )
                  : null
              )
              : null
          )
      );
      const wrOk = (
        al_eq(st, sym("pre"))
          ? (
            al_bool((!(al_equal(wr1, 31n)))) &&
            (
              al_bool((!(al_equal(wr2, 31n)))) &&
              (al_bool((!al_truthy(xaObjFsA64CsaveP(wr1)))) && al_bool((!al_truthy(xaObjFsA64CsaveP(wr2)))))
            )
          )
          : (
            al_truthy(((!(al_equal(wr1, 31n))) ? true : isEpilMovSp))
              ? (
                al_bool((!(al_equal(wr2, 31n)))) &&
                (
                  al_bool((!(al_equal(wr1, 29n)))) &&
                  (
                    al_bool((!(al_equal(wr1, 30n)))) &&
                    (
                      al_bool((!(al_equal(wr2, 29n)))) &&
                      (
                        al_bool((!(al_equal(wr2, 30n)))) &&
                        (
                          (al_bool((!al_truthy(xaObjFsA64CsaveP(wr1)))) || al_bool(slotM.has(wr1))) &&
                          (al_bool((!al_truthy(xaObjFsA64CsaveP(wr2)))) || al_bool(slotM.has(wr2)))
                        )
                      )
                    )
                  )
                )
              )
              : null
          )
      );
      const ok = (
        al_truthy(xaObjFsA64InstOkP(ins))
          ? (
            ((!al_truthy(isBl)) || (stringp(ctl) && need.has(ctl)))
              ? (
                al_truthy((
                  al_truthy(isBl)
                    ? isBl
                    : (al_bool((ctl === null)) || (al_bool((!stringp(ctl))) || al_bool(codeOk.has(ctl))))
                ))
                  ? (
                    ((dat === null) || (al_eq(op, sym("adr-ldr-x")) && al_equal(dat, "rt_val_t")))
                      ? (
                        (al_eq(st, sym("framed")) ||
                          ((!al_truthy(isBl)) && (!(al_eq(op, sym("stp-pre")))) && (!(al_eq(op, sym("ldp-post"))))))
                          ? (
                            al_truthy((
                              al_eq(st, sym("pre"))
                                ? true
                                : ((!(al_eq(op, sym("stp-pre")))) ? ((!(al_eq(op, sym("ldp-post")))) ? true : isEpilLdp) : null)
                            ))
                              ? ((!al_truthy(badStore)) ? (al_truthy(wrOk) ? epilOk : null) : null)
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
      if ((!al_truthy(ok))) {
        return [null, null, null, null, null];
      } else if (al_truthy(isExit)) {
        return [true, st, slotM, sOffs, succs];
      } else if ((al_truthy(isB) && (!(ctl === null)))) {
        return [true, st, slotM, sOffs, cons([ctl, st, slotM, sOffs], succs)];
      } else if ((al_truthy(isCond) && (!(ctl === null)))) {
        return xaObjFsA64BlkStep(tail(xs), st, slotM, sOffs, codeOk, need, cons(ins, prev), cons([ctl, st, slotM, sOffs], succs));
      } else {
        return xaObjFsA64BlkStep(tail(xs), st, slotM, sOffs, codeOk, need, cons(ins, prev), succs);
      }
    }
  }
}

// local
function xaObjFsA64CfgAudit(wl: unknown, bmap: unknown, nmap: unknown, codeOk: unknown, need: unknown, seen: unknown): unknown {
  if ((wl === null)) {
    return seen;
  } else {
    const it = head(wl);
    const lbl = nth(0n, it);
    const st = nth(1n, it);
    const sm = nth(2n, it);
    const so = nth(3n, it);
    const prev = (seen.get(lbl) ?? null);
    if ((!(prev === null))) {
      if ((al_eq(nth(0n, prev), st) && al_equal(nth(1n, prev), sm) && al_equal(nth(2n, prev), so))) {
        return xaObjFsA64CfgAudit(tail(wl), bmap, nmap, codeOk, need, seen);
      } else {
        return null;
      }
    } else if ((!bmap.has(lbl))) {
      return null;
    } else {
      const ins = (bmap.get(lbl) ?? null);
      const r = xaObjFsA64BlkStep(ins, st, sm, so, codeOk, need, null, null);
      if ((head(r) === null)) {
        return null;
      } else {
        const ftP = (() => {
          const rv = reverse(ins);
          return (
            (rv === null)
              ? true
              : (() => {
                const op = (pairp(head(rv)) ? head(head(rv)) : null);
                return (al_bool((!(al_eq(op, sym("ret"))))) && al_bool((!(al_eq(op, sym("b"))))));
              })()
          );
        })();
        const nxt = (al_truthy(ftP) ? (nmap.get(lbl) ?? null) : null);
        const wl1 = ((nxt === null) ? tail(wl) : cons([nxt, nth(1n, r), nth(2n, r), nth(3n, r)], tail(wl)));
        return xaObjFsA64CfgAudit(xaAppendFast(nth(4n, r), wl1), bmap, nmap, codeOk, need, mapPut(seen, lbl, [st, sm, so]));
      }
    }
  }
}

// local
function xaObjFsA64StripLoop(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((pairp(tail(xs)) &&
    pairp(tail(tail(xs))) &&
    al_equal(head(xs), [sym("ldr-x"), 16n, 28n, 504n]) &&
    al_equal(nth(1n, xs), [sym("cmp-sp"), 31n, 16n]) &&
    al_equal(nth(2n, xs), [sym("bcond"), "ls", "rt_sb_stack_err"]))) {
    return xaObjFsA64StripLoop(tail(tail(tail(xs))), acc);
  } else if (al_equal(head(xs), [sym("str-x"), 31n, 28n, 224n])) {
    return xaObjFsA64StripLoop(tail(xs), acc);
  } else {
    return xaObjFsA64StripLoop(tail(xs), cons(head(xs), acc));
  }
}

// local
function xaObjFsA64StripFn(ir: unknown, need: unknown): unknown {
  if (((ir === null) || (!pairp(head(ir))) || (!(al_eq(head(head(ir)), sym("lbl")))))) {
    return null;
  } else {
    const flbl = nth(1n, head(ir));
    const body = xaObjFsA64StripLoop(tail(ir), null);
    const codeOk = xaObjFsA64LocalDefs(ir, need);
    const blks = xaObjFsA64SplitBlks(body, flbl, null, null);
    const bmap = xaBeX64LeafBlkMap(blks, new Map());
    const nmap = xaBeX64LeafNextMap(blks, new Map());
    const seen = (
      (body === null)
        ? null
        : xaObjFsA64CfgAudit([[flbl, sym("pre"), new Map(), null]], bmap, nmap, codeOk, need, new Map())
    );
    if ((seen === null)) {
      return null;
    } else {
      return xaObjFsKeepSeenBlks(blks, seen, true, null);
    }
  }
}

/** Emit one AArch64 freestanding export trampoline: single acquire load fast path + linearizable single-word LL/SC CAS slow path. */
// local
function xaObjFsA64Tramp(d: unknown, flbl: unknown, idx: unknown, fnLblMap: unknown, need: unknown): unknown {
  const cSym = xaFfiExpCSym(d);
  const params = xaFfiExpParams(d);
  const retTy = al_str(xaFfiExpRet(d));
  const onErr = xaFfiExpOnError(d);
  const untag0 = xaBeA64LeafUntagCloneTry(d, flbl, idx);
  const clone0 = ((untag0 === null) ? xaBeA64LeafCloneTry(d, flbl, idx) : untag0);
  const untagP = al_bool((!(untag0 === null)));
  const clRes = ((!(clone0 === null)) ? cons(clone0, need) : ((!(al_truthy(xaObjFsCallSigOkP(params, retTy)))) ? null : (() => {
    const reqFx = (al_equal(retTy, "i64") || al_equal(retTy, "int"));
    const cl = xaObjFsAirClosure([cons(flbl, reqFx)], idx, fnLblMap, new Map());
    const rc = ((al_equal(retTy, "i64") || al_equal(retTy, "int")) ? [[sym("sbfm"), 0n, 0n, 3n, 63n], [sym("ret")]] : (al_equal(retTy, "bool") ? [[sym("cmp-i"), 0n, 7n], [sym("cset"), 0n, "ne"], [sym("ret")]] : [[sym("ret")]]));
    if ((cl === null)) {
      return null;
    } else {
      return cons(
        xaAppendFast(
          [[sym("stp-pre"), 29n, 30n, 31n, -2n], [sym("bl"), flbl], [sym("ldp-post"), 29n, 30n, 31n, 2n]],
          rc
        ),
        xaObjFsMergeKeys(mapKeys(cl), need)
      );
    }
  })()));
  if ((clRes === null)) {
    throw new Error(("--freestanding requires zero-GC pure-scalar exports (failed on " + cSym + ")"));
  } else {
    const body = head(clRes);
    const need1 = tail(clRes);
    const lSlow = (".Lfs_a64_slow_" + cSym);
    const lCas = (".Lfs_a64_cas_" + cSym);
    const lTag = (".Lfs_a64_tag_" + cSym);
    const lOvf = (".Lfs_a64_ovf_" + cSym);
    const lOcas = (".Lfs_a64_ocas_" + cSym);
    const lUninit = (".Lfs_a64_un_" + cSym);
    const lSh = (".Lfs_a64_sh_" + cSym);
    const lShw = (".Lfs_a64_shw_" + cSym);
    const lRetu = (".Lfs_a64_ru_" + cSym);
    const g0 = (() => {
      const __th_1 = [[sym("lbl"), cSym]];
      const __th_2 = cons([sym("adr-lbl"), 9n, "rt_lib_fs_guard"], __th_1);
      const __th_3 = cons([sym("ldar-x"), 9n, 9n], __th_2);
      return cons([sym("cbnz"), 9n, lSlow], __th_3);
    })();
    const g1 = xaBeA64LeafCheckArgs(params, 0n, lSlow, g0);
    const g2 = (
      al_truthy(untagP)
        ? cons([sym("lbl"), lTag], g1)
        : xaBeA64LeafTagArgs(params, 0n, cons([sym("lbl"), lTag], g1))
    );
    const s0 = xaBeA64LeafCheckArgs(params, 0n, lOvf, [[sym("lbl"), lSlow]]);
    const s1 = (() => {
      const __th_1 = s0;
      const __th_2 = cons([sym("adr-lbl"), 9n, "rt_lib_fs_guard"], __th_1);
      const __th_3 = cons([sym("lbl"), lCas], __th_2);
      const __th_4 = cons([sym("ldaxr-x"), 10n, 9n], __th_3);
      const __th_5 = cons([sym("cbz"), 10n, lTag], __th_4);
      const __th_6 = cons([sym("cmp-i"), 10n, 2n], __th_5);
      const __th_7 = cons([sym("bcond"), "ne", lUninit], __th_6);
      const __th_8 = cons([sym("movz"), 11n, 0n, 0n], __th_7);
      const __th_9 = cons([sym("stlxr-x"), 12n, 11n, 9n], __th_8);
      const __th_10 = cons([sym("cbnz"), 12n, lCas], __th_9);
      const __th_11 = cons([sym("b"), lTag], __th_10);
      const __th_12 = cons([sym("lbl"), lOvf], __th_11);
      const __th_13 = cons([sym("adr-lbl"), 9n, "rt_lib_fs_guard"], __th_12);
      const __th_14 = cons([sym("lbl"), lOcas], __th_13);
      const __th_15 = cons([sym("ldaxr-x"), 10n, 9n], __th_14);
      const __th_16 = cons([sym("cmp-i"), 10n, 2n], __th_15);
      const __th_17 = cons([sym("bcond"), "eq", lRetu], __th_16);
      const __th_18 = cons([sym("cbnz"), 10n, lUninit], __th_17);
      const __th_19 = cons([sym("movz"), 11n, 2n, 0n], __th_18);
      const __th_20 = cons([sym("stlxr-x"), 12n, 11n, 9n], __th_19);
      const __th_21 = cons([sym("cbnz"), 12n, lOcas], __th_20);
      const __th_22 = cons([sym("b"), lRetu], __th_21);
      const __th_23 = cons([sym("lbl"), lUninit], __th_22);
      const __th_24 = cons([sym("cmp-i"), 10n, 1n], __th_23);
      const __th_25 = cons([sym("bcond"), "ne", lSh], __th_24);
      const __th_26 = cons([sym("movz"), 11n, 4n, 0n], __th_25);
      const __th_27 = cons([sym("stlxr-x"), 12n, 11n, 9n], __th_26);
      const __th_28 = cons([sym("cbnz"), 12n, lSlow], __th_27);
      const __th_29 = cons([sym("b"), lRetu], __th_28);
      const __th_30 = cons([sym("lbl"), lSh], __th_29);
      const __th_31 = cons([sym("cmp-i"), 10n, 3n], __th_30);
      const __th_32 = cons([sym("bcond"), "eq", lShw], __th_31);
      const __th_33 = cons([sym("cmp-i"), 10n, 5n], __th_32);
      const __th_34 = cons([sym("bcond"), "ne", lRetu], __th_33);
      const __th_35 = cons([sym("lbl"), lShw], __th_34);
      const __th_36 = cons([sym("movz"), 11n, 6n, 0n], __th_35);
      const __th_37 = cons([sym("stlxr-x"), 12n, 11n, 9n], __th_36);
      const __th_38 = cons([sym("cbnz"), 12n, lSlow], __th_37);
      const __th_39 = cons([sym("lbl"), lRetu], __th_38);
      return xaObjFsA64RetErr(retTy, onErr, __th_39);
    })();
    return cons(xaRevPrepend(g2, xaAppendFast(body, reverse(s1))), need1);
  }
}

// local
function xaObjFsA64EmitHelpers(uIrs: unknown, need: unknown, acc: unknown): unknown {
  if ((uIrs === null)) {
    return xaObjFlattenIrsRev(reverse(acc), null);
  } else {
    const ir = head(uIrs);
    const lbl = ((pairp(ir) && pairp(head(ir)) && al_eq(head(head(ir)), sym("lbl"))) ? nth(1n, head(ir)) : null);
    if ((stringp(lbl) && need.has(lbl))) {
      const st = xaObjFsA64StripFn(ir, need);
      if ((st === null)) {
        throw new Error(("--freestanding rejected non-freestanding AArch64 helper " + lbl));
      } else {
        return xaObjFsA64EmitHelpers(tail(uIrs), need, cons(st, acc));
      }
    } else {
      return xaObjFsA64EmitHelpers(tail(uIrs), need, acc);
    }
  }
}

// local
function xaObjFsA64TrampsLoop(exps: unknown, fnLblMap: unknown, idx: unknown, need: unknown, acc: unknown): unknown {
  if ((exps === null)) {
    return cons(xaObjFlattenIrsRev(reverse(acc), null), need);
  } else {
    const d = head(exps);
    const flbl = xaObjResolveFnLbl(xaFfiExpAlienFn(d), fnLblMap);
    const r = xaObjFsA64Tramp(d, flbl, idx, fnLblMap, need);
    return xaObjFsA64TrampsLoop(tail(exps), fnLblMap, idx, tail(r), cons(head(r), acc));
  }
}

/** Collect any control/data label referenced in AArch64 freestanding IR that is missing from `def-m`. */
// local
function xaObjFsA64ExtRefs(insts: unknown, defM: unknown, acc: unknown): unknown {
  if ((insts === null)) {
    return acc;
  } else {
    const ins = head(insts);
    const c = xaObjFsA64CtlTarget(ins);
    const d = xaObjFsA64DataTarget(ins);
    const lbl = (stringp(c) ? c : d);
    return xaObjFsA64ExtRefs(tail(insts), defM, ((stringp(lbl) && ((defM.get(lbl) ?? null) === null)) ? cons(lbl, acc) : acc));
  }
}

/** Build freestanding zero-GC, zero-libc, `0`-undefined-symbol AArch64 IR payload for `xa-obj-a64-build-bundle`. */
export function xaObjBuildA64FreestandingIr(lmod1: unknown, cmod0: unknown, topFn: unknown, exps: unknown, exts: unknown, cbs: unknown, libPfx: unknown, fnLblMap: unknown, uIrs: unknown): unknown {
  const _v = xaObjFsValidate(lmod1, cmod0, topFn, exps, exts, cbs);
  const idx = xaBeA64LeafIndex(xaAirModFuncs(lmod1), uIrs, new Map());
  const tr = xaObjFsA64TrampsLoop(exps, fnLblMap, idx, new Map(), null);
  const helpIr = xaObjFsA64EmitHelpers(uIrs, tail(tr), null);
  const codeAll = xaAppendFast(xaObjFsA64Lifecycle(libPfx), xaAppendFast(head(tr), helpIr));
  const dataAll = xaBeA64X86dataToA64Loop(xaObjFsDataX64(), null);
  const defM = xaObjFsA64LocalDefs(dataAll, xaObjFsA64LocalDefs(codeAll, new Map()));
  const extSyms = xaObjFsA64ExtRefs(codeAll, defM, null);
  const _z = (
    (extSyms === null)
      ? true
      : (() => { throw new Error(("--freestanding internal error: unresolved AArch64 external symbols: " + al_str(extSyms))); })()
  );
  const gdefs = xaAppendFast(xaObjLifeNamesOpt(libPfx, null), xaObjExportCSyms(exps, null));
  return [codeAll, dataAll, 0n, gdefs, null, xaCmodXcmdbg(cmod0)];
}

