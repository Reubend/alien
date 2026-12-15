// [Alien pure view (ts) | 178 fns, 0 structs | 0 effectful]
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
function al_map_get_or(m: any, k: any, d: any): any { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
function al_map_fold(fn: any, init: any, m: any): any { // unordered fold calling fn(acc, k, v) for each entry
  if (typeof fn !== "function") throw new TypeError("map-fold: expected function");
  if (!(m instanceof Map)) throw new TypeError("map-fold: expected map");
  let acc = init;
  for (const [k, v] of m.entries()) acc = fn(acc, k, v);
  return acc;
}
function al_vec_get_or(v: any, i: any, d: any): any { // negative i counts from the end; out of range returns default
  if (!Array.isArray(v)) throw new TypeError("vec-get-or: expected vec");
  const idx = al_idx(i);
  const k = idx < 0 ? v.length + idx : idx;
  return (k >= 0 && k < v.length) ? v[k] : d;
}
function al_list_head_or(xs: any, d: any): any { // head of list or default
  if (xs === null || xs === undefined) return d;
  if (!Array.isArray(xs)) throw new TypeError("list-head-or: expected list");
  return xs.length === 0 ? d : xs[0];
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
function al_mod(a: any, b: any): any { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Return true when `x` equals any of the given string literals (evaluating `x` once). */
// macro
export function xarPjtrMStrIn(x: unknown, ...strs: readonly unknown[]): unknown {
  const go = ((self, v, xs, acc) => {
    if ((xs === null)) {
      return reverse(acc);
    } else {
      return self(self, v, tail(xs), cons([sym("equal"), v, head(xs)], acc));
    }
  });
  return [sym("let"), [[sym("x#"), x]], [sym("or"), ...(go(go, sym("x#"), strs, null))]];
}

/** Dispatch string `x` against `((s1 s2 ...) body...)`, `(s body...)`, or `(else body...)` clauses. */
// macro
export function xarPjtrMStrCase(x: unknown, ...clauses: readonly unknown[]): unknown {
  const mkTest = ((self, v, ks, acc) => {
    if ((ks === null)) {
      const rs = reverse(acc);
      if ((tail(rs) === null)) {
        return head(rs);
      } else {
        return [sym("or"), ...rs];
      }
    } else {
      return self(self, v, tail(ks), cons([sym("equal"), v, head(ks)], acc));
    }
  });
  const go = ((self, v, cls, acc) => {
    if ((cls === null)) {
      return reverse(acc);
    } else {
      const cl = head(cls);
      const k = head(cl);
      const body = tail(cl);
      const tst = (al_eq(k, sym("else")) ? true : (pairp(k) ? mkTest(mkTest, v, k, null) : [sym("equal"), v, k]));
      return self(self, v, tail(cls), cons([tst, ...body], acc));
    }
  });
  return [sym("let"), [[sym("x#"), x]], [sym("cond"), ...(go(go, sym("x#"), clauses, null))]];
}

/** Concatenate prelude snippets for each `(key code-expr)` whose `key` is present in `used`. */
// macro
export function xarPjtrMPrelude(used: unknown, ...pairs: readonly unknown[]): unknown {
  const go = ((self, u, ps, acc) => {
    if ((ps === null)) {
      return reverse(acc);
    } else {
      const p = head(ps);
      return self(self, u, tail(ps), cons([sym("if"), [sym("has"), u, head(p)], head(tail(p)), ""], acc));
    }
  });
  return [sym("let"), [[sym("u#"), used]], [sym("cat"), ...(go(go, sym("u#"), pairs, null))]];
}

/** Render Alien `nil` as `null` in JS/TS and `None` in Python/Rust. */
export function xarLitNil(lang: unknown): unknown {
  if (al_truthy(xarStrEq2(lang, "js", "ts"))) {
    return "null";
  } else {
    return "None";
  }
}

/** Render Alien `t` as `True` in Python and `true` in JS/TS/Rust. */
export function xarLitTrue(lang: unknown): unknown {
  if (al_equal(lang, "py")) {
    return "True";
  } else {
    return "true";
  }
}

/** Render boolean false as `False` in Python and `false` in JS/TS/Rust. */
export function xarLitFalse(lang: unknown): unknown {
  if (al_equal(lang, "py")) {
    return "False";
  } else {
    return "false";
  }
}

/**
 * Integer literal: exact in every target.  In JS/TS every Alien integer is a BigInt (`123n`) so arithmetic
 * never silently loses precision; in Rust a literal beyond i64 is an `i128` literal and one beyond i128 is a
 * `compile_error!`, so a too-wide literal never compiles to a wrong value.
 */
export function xarRenderIntLit(q: unknown, lang: unknown): unknown {
  if (al_truthy(xarStrEq2(lang, "js", "ts"))) {
    return (al_str(q) + "n");
  } else if (al_equal(lang, "rust")) {
    if (((q > 170141183460469231731687303715884105727n) ||
      (q < -170141183460469231731687303715884105728n))) {
      return ("compile_error!(\"Alien integer literal " + al_str(q) + " exceeds the Rust view's i128 range\")");
    } else if (((q > 9223372036854775807n) || (q < -9223372036854775808n))) {
      return (al_str(q) + "i128");
    } else {
      return al_str(q);
    }
  } else {
    return al_str(q);
  }
}

/** Identify Alien primitive heads guaranteed to yield booleans (`t`/`nil`) so `and`/`or` rendering can emit native boolean operators safely. */
export function xarBoolHeadP(hn: unknown): unknown {
  return xarPjtrMStrIn(hn, "<", "<=", ">", ">=", "=", "fx<", "fx<=", "fx>", "fx>=", "fx=", "f64<", "f64>", "f64<=", "f64>=", "f64=", "f64p", "f64-vecp", "f32-vecp", "eq", "equal", "null", "not", "numberp", "pairp", "symbolp", "stringp", "vecp", "mapp", "map-has", "has", "i64-vecp", "i32-vecp", "u8-vecp");
}

/** True when EXPR statically yields t/nil only (so host truthiness is faithful). */
export function xarStaticBoolP(expr: unknown, env: unknown): unknown {
  if (al_eq(expr, true)) {
    return al_bool(((xarEnvRmap(env).get("t") ?? null) === null));
  } else if ((!pairp(expr))) {
    return null;
  } else if ((!symbolp(head(expr)))) {
    return null;
  } else {
    const hn = al_str(head(expr));
    if ((!((xarEnvRmap(env).get(hn) ?? null) === null))) {
      return null;
    } else if (al_truthy(xarStrEq2(hn, "and", "or"))) {
      return (al_truthy(xarProperListP(tail(expr))) ? xarAllStaticBoolP(tail(expr), env) : null);
    } else {
      return xarBoolHeadP(hn);
    }
  }
}

/**
 * Wrap a rendered expression in `al_truthy(...)` to enforce Alien truthiness (only `nil` is false;
 * `0`, `""`, `[]` are truthy). Rust takes it by reference so the operand stays usable afterwards.
 */
export function xarTruthyCall(s: unknown, lang: unknown): unknown {
  if (al_equal(lang, "rust")) {
    return ("al_truthy(&(" + s + "))");
  } else {
    return ("al_truthy(" + s + ")");
  }
}

/** Negate a rendered boolean condition using Python `not` or JS/TS/Rust `!`. */
export function xarNotStr(s: unknown, lang: unknown): unknown {
  if (al_equal(lang, "py")) {
    return ("(not " + s + ")");
  } else {
    return ("(!" + xarWrapRecv(s) + ")");
  }
}

/** Map logical `and`/`or` to `and`/`or` in Python and `&&`/`||` in JS/TS/Rust. */
export function xarCondOp(hn: unknown, lang: unknown): unknown {
  if (al_equal(hn, "and")) {
    if (al_equal(lang, "py")) {
      return "and";
    } else {
      return "&&";
    }
  } else if (al_equal(lang, "py")) {
    return "or";
  } else {
    return "||";
  }
}

/** Render a list of operand expressions as host boolean conditions for short-circuit `and`/`or`. */
export function xarRenderCondList(xs: unknown, env: unknown, stbl: unknown, lang: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xarRenderCondList(tail(xs), env, stbl, lang, cons(xarRenderCond(head(xs), env, stbl, lang), acc));
  }
}

/** Return true when `hn` is a numeric/fixnum/f64 comparison operator. */
export function xarCmpHeadP(hn: unknown): unknown {
  return xarPjtrMStrIn(hn, "=", "fx=", "f64=", "<", "fx<", "f64<", "<=", "fx<=", "f64<=", ">", "fx>", "f64>", ">=", "fx>=", "f64>=");
}

/** Wrap a native boolean expression in `al_bool(...)` for Python/JS/TS so Alien predicates yield `True`/`None` or `true`/`null`. */
export function xarWrapAlBool(s: unknown, lang: unknown): unknown {
  if ((al_equal(lang, "py") || al_truthy(xarStrEq2(lang, "js", "ts")))) {
    return ("al_bool(" + s + ")");
  } else {
    return s;
  }
}

/** Return true when `(hn ...)` with arity `n` renders directly as a host boolean expression. */
export function xarRawBoolCallP(hn: unknown, n: unknown): unknown {
  return al_or(
    (al_truthy(xarStrEq2(hn, "not", "null")) ? al_bool((n === 1n)) : null),
    () => al_or(
      (al_truthy(xarStrEq2(hn, "map-has", "has")) ? al_bool((n === 2n)) : null),
      () => al_or(
        (
          al_truthy(xarPjtrMStrIn(hn, "i64-vecp", "f64-vecp", "f32-vecp", "i32-vecp", "u8-vecp"))
            ? al_bool((n === 1n))
            : null
        ),
        () => (al_truthy(xarCmpHeadP(hn)) ? al_bool((n >= 2n)) : null)
      )
    )
  );
}

export function xarPyNumEqChain(vals: unknown, acc: unknown): unknown {
  if (((vals === null) || (tail(vals) === null))) {
    if ((acc === null)) {
      return "True";
    } else if ((tail(acc) === null)) {
      return head(acc);
    } else {
      return ("(" + stringJoin(reverse(acc), " and ") + ")");
    }
  } else {
    return xarPyNumEqChain(tail(vals), cons(("al_num_eq(" + head(vals) + ", " + head(tail(vals)) + ")"), acc));
  }
}

/**
 * Render host-boolean primitive calls without al_bool(...) wrapper (returns nil if not such a call).
 * Used directly in condition position (xar-render-cond) and wrapped with al_bool(...) in value position
 * for py/js/ts so predicates return True/None (py) or true/null (js/ts) instead of False/false.
 */
export function xarRenderRawBoolCall(hn: unknown, args: unknown, n: unknown, env: unknown, stbl: unknown, lang: unknown): unknown {
  if ((al_equal(hn, "not") && (n === 1n))) {
    return xarNotStr(xarRenderCond(head(args), env, stbl, lang), lang);
  } else if ((al_equal(hn, "null") && (n === 1n))) {
    const a0 = xarRenderExpr(head(args), env, stbl, lang);
    if (al_equal(lang, "py")) {
      return ("(" + a0 + " is None)");
    } else if (al_truthy(xarStrEq2(lang, "js", "ts"))) {
      return ("(" + a0 + " === null)");
    } else {
      return (xarWrapRecv(a0) + ".is_none()");
    }
  } else if ((al_truthy(xarStrEq2(hn, "map-has", "has")) && (n === 2n))) {
    const m = xarRenderExpr(head(args), env, stbl, lang);
    const k = xarRenderExpr(head(tail(args)), env, stbl, lang);
    if (al_equal(lang, "py")) {
      return ("(" + k + " in " + m + ")");
    } else if (al_truthy(xarStrEq2(lang, "js", "ts"))) {
      return (xarWrapRecv(m) + ".has(" + k + ")");
    } else {
      return (xarWrapRecv(m) + ".contains_key(" + k + ")");
    }
  } else if (((al_equal(hn, "i64-vecp") ||
      al_equal(hn, "f64-vecp") ||
      al_equal(hn, "f32-vecp") ||
      al_equal(hn, "i32-vecp") ||
      al_equal(hn, "u8-vecp")) &&
    (n === 1n))) {
    const v = xarRenderExpr(head(args), env, stbl, lang);
    const jsCtor = (al_equal(hn, "f64-vecp") ? "Float64Array" : (al_equal(hn, "f32-vecp") ? "Float32Array" : (al_equal(hn, "i32-vecp") ? "Int32Array" : (al_equal(hn, "u8-vecp") ? "Uint8Array" : null))));
    if (al_equal(lang, "py")) {
      return ("isinstance(" + v + ", list)");
    } else if (al_truthy(xarStrEq2(lang, "js", "ts"))) {
      if ((jsCtor === null)) {
        return ("Array.isArray(" + v + ")");
      } else {
        return ("(" + v + " instanceof " + jsCtor + ")");
      }
    } else {
      return (xarSanitizeIdent(hn, "rust", xarEnvKw(env)) + "(" + v + ")");
    }
  } else if (((al_equal(hn, "=") || al_equal(hn, "fx=") || al_equal(hn, "f64=")) &&
    (n >= 2n) &&
    al_equal(lang, "py"))) {
    return xarPyNumEqChain(xarRenderExprList(args, env, stbl, lang, null), null);
  } else if ((al_truthy(xarCmpHeadP(hn)) && (n >= 2n))) {
    return xarRenderInfixRaw(hn, args, env, stbl, lang);
  } else {
    return null;
  }
}

/** Render EXPR as a host-language boolean condition with Alien truthiness. */
export function xarRenderCond(expr: unknown, env: unknown, stbl: unknown, lang: unknown): unknown {
  const hn = ((pairp(expr) && symbolp(head(expr))) ? al_str(head(expr)) : "");
  const local = al_bool((!((xarEnvRmap(env).get(hn) ?? null) === null)));
  const args = (pairp(expr) ? tail(expr) : null);
  const n = xarProperListLen(args);
  if (al_truthy(xarT18PredicateP(expr))) {
    return xarT18Expr(expr, env, stbl, lang);
  } else if (((!al_truthy(local)) && al_equal(hn, "not") && (n === 1n))) {
    return xarNotStr(xarRenderCond(head(args), env, stbl, lang), lang);
  } else if (((!al_truthy(local)) && al_truthy(xarStrEq2(hn, "and", "or")) && (n >= 2n))) {
    return xarFmtBinChain(
      xarRenderCondList(args, env, stbl, lang, null),
      xarCondOp(hn, lang),
      xarLangUnit(lang),
      96n
    );
  } else {
    const rb = (
      ((!al_truthy(local)) && pairp(expr) && symbolp(head(expr)))
        ? xarRenderRawBoolCall(hn, args, n, env, stbl, lang)
        : null
    );
    if ((!(rb === null))) {
      return rb;
    } else {
      const s = xarRenderExpr(expr, env, stbl, lang);
      if (al_truthy(xarStaticBoolP(expr, env))) {
        return s;
      } else {
        return xarTruthyCall(s, lang);
      }
    }
  }
}

/**
 * Return true for side-effect-free atomic expressions safe to duplicate in a conditional `or`
 * expression.
 */
export function xarAtomExprP(e: unknown): unknown {
  return (
    symbolp(e) ||
    (numberp(e) || (f64p(e) || (stringp(e) || (al_bool((e === null)) || al_eq(e, true)))))
  );
}

/** Check whether every operand of an `and`/`or` chain statically produces only `t`/`nil`. */
export function xarAllStaticBoolP(xs: unknown, env: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if (al_truthy(xarStaticBoolP(head(xs), env))) {
    return xarAllStaticBoolP(tail(xs), env);
  } else {
    return null;
  }
}

/** Format a single-branch conditional expression inline when short, or across indented lines when long or multi-line. */
export function xarFmtCondExpr(fc: string, thn: string, els: string, lang: string): string {
  const u = xarLangUnit(lang);
  const inline = xarLangCase(
    lang,
    ("(" + thn + " if " + fc + " else " + els + ")"),
    ("(" + fc + " ? " + thn + " : " + els + ")"),
    ("(if " + fc + " { " + thn + " } else { " + els + " })")
  );
  if (((al_len(inline) <= 96n) && (stringFind(inline, "\n", 0n) < 0n))) {
    return inline;
  } else {
    return xarLangCase(
      lang,
      ("(\n" + u + xarIndentCont(thn, u) + "\n" + u + "if " + xarIndentCont(fc, u) + "\n" + u + "else " + xarIndentCont(els, u) + "\n)"),
      ("(\n" + u + xarIndentCont(fc, u) + "\n" + u + u + "? " + xarIndentCont(thn, (u + u)) + "\n" + u + u + ": " + xarIndentCont(els, (u + u)) + "\n)"),
      ("if " + xarIndentCont(fc, u) + " {\n" + u + xarIndentCont(thn, u) + "\n} else {\n" + u + xarIndentCont(els, u) + "\n}")
    );
  }
}

/** Find the index right after the last non-static-bool operand in an `and`/`or` list (O(N), tail-recursive). */
// local
function xarAndorBoolTailStart(xs: unknown, env: unknown, idx: bigint, lastNb: bigint): bigint {
  if ((!pairp(xs))) {
    return al_wrap((lastNb + 1n));
  } else {
    const nxt = (al_truthy(xarStaticBoolP(head(xs), env)) ? lastNb : idx);
    return xarAndorBoolTailStart(tail(xs), env, al_wrap((idx + 1n)), nxt);
  }
}

/** Tail-recursively collect `and`/`or` wrapper frames left-to-right and assemble them in O(N). */
// local
function xarRenderAndorCollect(hn: unknown, args: unknown, env: unknown, stbl: unknown, lang: unknown, idx: bigint, btStart: bigint, frames: unknown): string {
  const first = head(args);
  const rest = tail(args);
  if ((!pairp(rest))) {
    return xarAndorChain(frames, xarRenderExpr(first, env, stbl, lang), lang);
  } else {
    const firstBool = xarStaticBoolP(first, env);
    const fr = ((idx >= btStart) ? [sym("bool"), xarRenderExpr(first, env, stbl, lang), xarCondOp(hn, lang)] : ((al_truthy(firstBool) && al_equal(hn, "and")) ? [sym("and"), xarRenderCond(first, env, stbl, lang), xarLitNil(lang)] : ((al_truthy(firstBool) && al_equal(hn, "or")) ? [sym("or-cond"), xarRenderCond(first, env, stbl, lang), xarLitTrue(lang)] : (al_equal(hn, "and") ? [sym("and"), xarTruthyCall(xarRenderExpr(first, env, stbl, lang), lang), xarLitNil(lang)] : (al_truthy(xarAtomExprP(first)) ? (() => {
      const fs = xarRenderExpr(first, env, stbl, lang);
      return [sym("or-cond"), xarTruthyCall(fs, lang), fs];
    })() : [
      sym("or-fn"),
      xarRenderExpr(first, env, stbl, lang),
      xarLangCase(lang, "lambda: ", "() => ", "|| ")
    ])))));
    return xarRenderAndorCollect(hn, rest, env, stbl, lang, al_wrap((idx + 1n)), btStart, cons(fr, frames));
  }
}

/** Render Alien `and`/`or` forms preserving short-circuiting and value-returning semantics for 0, 1, and multi-argument calls. */
export function xarRenderAndor(hn: unknown, args: unknown, env: unknown, stbl: unknown, lang: unknown): unknown {
  const fargs = xarFlattenAndorArgs(hn, args, env);
  if ((!pairp(fargs))) {
    if (al_equal(hn, "and")) {
      return xarLitTrue(lang);
    } else {
      return xarLitNil(lang);
    }
  } else if ((!pairp(tail(fargs)))) {
    return xarRenderExpr(head(fargs), env, stbl, lang);
  } else {
    return xarRenderAndorCollect(hn, fargs, env, stbl, lang, 0n, xarAndorBoolTailStart(fargs, env, 0n, -1n), null);
  }
}

/** Wrap a rendered integer expression to the 61-bit fixnum range. */
export function xarFxWrap(s: unknown): unknown {
  return ("al_wrap(" + s + ")");
}

/**
 * Identify fixnum arithmetic/shift ops (`fx+`, `fx-`, `fx*`, `fx/`, `fxshl`) whose result must wrap
 * to signed 61-bit range.
 */
export function xarFxWrapOpP(hn: unknown): unknown {
  return xarPjtrMStrIn(hn, "fx+", "fx-", "fx*", "fx/", "fxshl");
}

/**
 * Master list of `al_*` semantics helpers and `sym` whose calls trigger conditional prelude emission
 * and identifier reservation.
 */
export function xarHelperNames(): unknown {
  return [
    "al_truthy",
    "al_bool",
    "al_num_eq",
    "al_or",
    "al_eq",
    "al_equal",
    "al_at",
    "al_vec_ref",
    "al_map_get_or",
    "al_map_fold",
    "al_vec_get_or",
    "al_list_head_or",
    "al_f64_fma",
    "al_f32_fma",
    "al_f64_floor",
    "al_f64_ceil",
    "al_f64_trunc",
    "al_f16_widen",
    "al_f16_narrow",
    "al_soft_fma",
    "al_round_f32",
    "al_div",
    "al_mod",
    "al_wrap",
    "al_len",
    "al_sub",
    "al_bytes",
    "al_int",
    "al_idx",
    "al_str",
    "sym",
    "raise_err"
  ];
}

/**
 * Scan rendered output for `<helper>(` occurrences to emit only the prelude helpers actually
 * referenced.
 */
export function xarHelpersUsedLoop(hs: unknown, body: unknown, acc: unknown): unknown {
  if ((hs === null)) {
    return reverse(acc);
  } else {
    return xarHelpersUsedLoop(tail(hs), body, (al_truthy(xarStrContainsP(body, (head(hs) + "("))) ? cons(head(hs), acc) : acc));
  }
}

/**
 * Emit Python implementations of the referenced `al_*` and `sym` helpers preserving Alien truthiness,
 * byte strings, and 61-bit wrap.
 */
export function xarPreludePy(used: unknown): unknown {
  return xarPjtrMPrelude(used, "sym"(("class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)\n" + "    __slots__ = (\"name\",)\n" + "    def __init__(self, name): self.name = name\n" + "    def __repr__(self): return self.name\n" + "_al_syms = {}\n" + "def sym(s): return _al_syms.setdefault(s, _AlSym(s))\n")), "raise_err"("class AlienError(RuntimeError): pass\ndef raise_err(message): raise AlienError(message)\n"), "al_truthy"("def al_truthy(x): return x is not None and x is not False  # only nil is false (0, \"\", [] are true)\n"), "al_bool"("def al_bool(x): return True if x else None  # Alien predicates return True or None (nil)\n"), "al_num_eq"("def al_num_eq(a, b): return type(a) is type(b) and type(a) in (int, float) and a == b  # =: strict numeric equality (bool != int, int != float)\n"), "al_or"("def al_or(a, b): return a if al_truthy(a) else b()  # Alien `or`: first non-nil operand\n"), "al_eq"(("def al_eq(a, b):  # eq: identity (integers by value; bool != int, int != float); returns True or None\n" + "    if a is b: return True\n" + "    if (a is None or a is False) and (b is None or b is False): return True\n" + "    return True if (type(a) is int and type(b) is int and a == b) else None\n")), "al_equal"(("def al_equal(a, b):  # equal: structural (bool != int, int != float, NaN != NaN, type-exact dict keys); returns True or None\n" + "    if (a is None or a is False) and (b is None or b is False): return True\n" + "    if type(a) is not type(b): return None\n" + "    if type(a) is float: return True if a == b else None\n" + "    if isinstance(a, (list, tuple)): return True if len(a) == len(b) and all(al_equal(x, y) is True for x, y in zip(a, b)) else None\n" + "    if isinstance(a, dict):\n" + "        if len(a) != len(b): return None\n" + "        bm = {(type(bk), bk): (bk, bv) for bk, bv in b.items()}\n" + "        for k, v in a.items():\n" + "            hit = bm.get((type(k), k))\n" + "            if hit is None or al_equal(k, hit[0]) is not True or al_equal(v, hit[1]) is not True: return None\n" + "        return True\n" + "    if hasattr(a, \"__dataclass_fields__\"): return True if all(al_equal(getattr(a, f), getattr(b, f)) is True for f in a.__dataclass_fields__) else None\n" + "    return True if (a is b or a == b) else None\n")), "al_div"(("def al_div(a, b):  # integers: floored division; floats: IEEE 754 division; mixing int and float is an error\n" + "    if type(a) is int and type(b) is int: return a // b\n" + "    if type(a) is float and type(b) is float:\n" + "        if b == 0.0:\n" + "            if a == 0.0 or a != a: return float(\"nan\")\n" + "            return float(\"-inf\") if ((a < 0.0) != (str(b) == \"-0.0\")) else float(\"inf\")\n" + "        return a / b\n" + "    raise TypeError(\"Cannot mix integer and float operands\")\n")), "al_int"(("def al_int(x):  # int: integers unchanged, f64 truncated toward zero, strings parsed leniently (leading space/tab/CR/LF skipped; \"12abc\" -> 12, \"abc\" -> 0)\n" + "    if type(x) is int: return x\n" + "    if type(x) is float:\n" + "        if x != x or x == float(\"inf\") or x == float(\"-inf\"): raise ValueError(\"int of a non-finite float\")\n" + "        return int(x)\n" + "    if type(x) is str:\n" + "        i, n = 0, len(x)\n" + "        while i < n and x[i] in \" \\t\\n\\r\": i += 1\n" + "        j = i + 1 if i < n and x[i] in \"+-\" else i\n" + "        k = j\n" + "        while k < n and \"0\" <= x[k] <= \"9\": k += 1\n" + "        return int(x[i:k]) if k > j else 0\n" + "    raise TypeError(\"int: unsupported operand\")\n")), "al_at"(("def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)\n" + "    if v is None: return None\n" + "    return v.encode(\"utf-8\", \"surrogateescape\")[i] if isinstance(v, str) else v[i]\n")), "al_len"(("def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count\n" + "    return 0 if v is None else (len(v.encode(\"utf-8\", \"surrogateescape\")) if isinstance(v, str) else len(v))\n")), "al_sub"(("def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes\n" + "    if not isinstance(s, str): return s[i:j]\n" + "    return s.encode(\"utf-8\", \"surrogateescape\")[i:j].decode(\"utf-8\", \"surrogateescape\")\n")), "al_vec_ref"("def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error\n"), "al_map_get_or"(("def al_map_get_or(m, k, d):  # preserves nil values when key is present\n" + "    if not isinstance(m, dict): raise TypeError(\"map-get-or: expected map\")\n" + "    return m[k] if k in m else d\n")), "al_map_fold"(("def al_map_fold(fn, init, m):  # unordered fold calling fn(acc, k, v) for each entry\n" + "    if not callable(fn): raise TypeError(\"map-fold: expected function\")\n" + "    if not isinstance(m, dict): raise TypeError(\"map-fold: expected map\")\n" + "    acc = init\n" + "    for k, v in m.items(): acc = fn(acc, k, v)\n" + "    return acc\n")), "al_vec_get_or"(("def al_vec_get_or(v, i, d):  # negative i counts from the end; out of range returns default\n" + "    if not isinstance(v, list): raise TypeError(\"vec-get-or: expected vec\")\n" + "    if type(i) is not int: raise TypeError(\"index must be an integer\")\n" + "    k = i + len(v) if i < 0 else i\n" + "    return v[k] if 0 <= k < len(v) else d\n")), "al_list_head_or"(("def al_list_head_or(xs, d):  # head of list or default when empty\n" + "    if xs is None: return d\n" + "    if not isinstance(xs, (list, tuple)): raise TypeError(\"list-head-or: expected list\")\n" + "    return d if len(xs) == 0 else xs[0]\n")), "al_wrap"("def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits\n"));
}

/**
 * Emit JS or TypeScript implementations of the referenced `al_*` and `sym` helpers (BigInt
 * arithmetic, UTF-8 byte strings, structural `equal`).
 */
export function xarPreludeJs(used: unknown, ts: unknown): unknown {
  const a = (al_truthy(ts) ? ": any" : "");
  const r = (al_truthy(ts) ? ": any" : "");
  return ((
    used.has("sym")
      ? ("const sym = (s" + (al_truthy(ts) ? ": string" : "") + ")" + (al_truthy(ts) ? ": symbol" : "") + " => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name\n")
      : ""
  ) + (
    used.has("al_str")
      ? ("const al_str = (x" + a + ")" + (al_truthy(ts) ? ": string" : "") + " => (typeof x === \"symbol\" ? (Symbol.keyFor(x) ?? x.description ?? \"\") : (x === null ? \"nil\" : (x === true ? \"t\" : (x === false ? \"nil\" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n\n")
      : ""
  ) + (
    used.has("al_truthy")
      ? ("const al_truthy = (x" + a + ") => x !== null && x !== undefined && x !== false; // only nil is false (0, \"\", [] are true)\n")
      : ""
  ) + (
    used.has("al_bool")
      ? ("const al_bool = (x" + a + ")" + r + " => (x ? true : null); // Alien predicates return true or null (nil)\n")
      : ""
  ) + (
    used.has("al_or")
      ? ("const al_or = (a" + a + ", b" + a + ") => (al_truthy(a) ? a : b()); // Alien `or`: first non-nil operand\n")
      : ""
  ) + (
    used.has("al_eq")
      ? ("const al_eq = (a" + a + ", b" + a + ")" + r + " => (a === b ? true : null); // eq: identity (numbers by value; returns true or null)\n")
      : ""
  ) + (
    used.has("al_equal")
      ? ("function al_equal(a" + a + ", b" + a + ")" + r + " { // equal: structural (NaN != NaN even in shared containers); returns true or null\n" + "  if (a === null || typeof a !== \"object\") return a === b ? true : null;\n" + "  if (b === null || typeof b !== \"object\") return null;\n" + "  if (Array.isArray(a) !== Array.isArray(b)) return null;\n" + "  if (a instanceof Map && b instanceof Map) return (a.size === b.size && [...a].every(([k, v]) => b.has(k) && al_equal(k, k) === true && al_equal(v, b.get(k)) === true)) ? true : null;\n" + "  if (a.constructor !== b.constructor) return null;\n" + "  const ka = Object.keys(a), kb = Object.keys(b);\n" + "  return (ka.length === kb.length && ka.every((k) => Object.prototype.hasOwnProperty.call(b, k) && al_equal(a[k], b[k]) === true)) ? true : null;\n" + "}\n")
      : ""
  ) + (
    (used.has("al_at") || used.has("al_len") || used.has("al_sub"))
      ? ("function al_bytes(s" + a + ")" + r + " { // UTF-8 bytes of a string; a lone surrogate U+DC80..U+DCFF stands for the raw byte 0x80..0xFF\n" + "  const out" + (al_truthy(ts) ? ": number[]" : "") + " = [];\n" + "  for (const ch of s) {\n" + "    const c = ch.codePointAt(0)" + (al_truthy(ts) ? "!" : "") + ";\n" + "    if (c >= 0xDC80 && c <= 0xDCFF) out.push(c - 0xDC00);\n" + "    else for (const b of new TextEncoder().encode(ch)) out.push(b);\n" + "  }\n" + "  return Uint8Array.from(out);\n" + "}\n")
      : ""
  ) + (
    (used.has("al_idx") ||
      used.has("al_at") ||
      used.has("al_sub") ||
      used.has("al_vec_ref") ||
      used.has("al_vec_get_or"))
      ? ("function al_idx(i" + a + ")" + (al_truthy(ts) ? ": number" : "") + " { // integer index (BigInt) -> JS Number for array/string access; a float index is an error as in Alien\n" + "  if (typeof i !== \"bigint\") throw new TypeError(\"index must be an integer\");\n" + "  return Number(i);\n" + "}\n")
      : ""
  ) + (
    used.has("al_at")
      ? ("function al_at(v" + a + ", i" + a + ")" + r + " { // at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)\n" + "  if (v === null) return null;\n" + "  const b = typeof v === \"string\" ? al_bytes(v) : v; // strings are byte strings (UTF-8)\n" + "  const k = i < 0 ? b.length + al_idx(i) : al_idx(i);\n" + "  if (k < 0 || k >= b.length) throw new Error(\"Index out of bounds\");\n" + "  return (b instanceof Uint8Array || b instanceof Int32Array) ? BigInt(b[k]) : b[k]; // integer-typed arrays hold Numbers: widen to BigInt\n" + "}\n")
      : ""
  ) + (
    used.has("al_len")
      ? ("function al_len(v" + a + ")" + r + " { // len: nil -> 0n, strings are byte strings (UTF-8 byte count), vectors by element count (BigInt)\n" + "  if (v === null) return 0n;\n" + "  return BigInt(typeof v === \"string\" ? al_bytes(v).length : (v instanceof Map ? v.size : v.length));\n" + "}\n")
      : ""
  ) + (
    used.has("al_sub")
      ? ("function al_sub(s" + a + ", i" + a + ", j" + a + ")" + r + " { // sub: byte-string slice. APPROXIMATE: a cut inside a multi-byte character decodes to U+FFFD (JS strings cannot hold raw bytes)\n" + "  if (typeof s !== \"string\") return s.slice(al_idx(i), al_idx(j));\n" + "  return new TextDecoder().decode(al_bytes(s).slice(al_idx(i), al_idx(j)));\n" + "}\n")
      : ""
  ) + (
    used.has("al_vec_ref")
      ? ("function al_vec_ref(v" + a + ", i" + a + ")" + r + " { // negative i counts from the end; out of range is an error\n" + "  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);\n" + "  if (k < 0 || k >= v.length) throw new Error(\"Index out of bounds\");\n" + "  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt\n" + "}\n")
      : ""
  ) + (
    used.has("al_map_get_or")
      ? ("function al_map_get_or(m" + a + ", k" + a + ", d" + a + ")" + r + " { // preserves nil values when key is present\n" + "  if (!(m instanceof Map)) throw new TypeError(\"map-get-or: expected map\");\n" + "  return m.has(k) ? m.get(k) : d;\n" + "}\n")
      : ""
  ) + (
    used.has("al_map_fold")
      ? ("function al_map_fold(fn" + a + ", init" + a + ", m" + a + ")" + r + " { // unordered fold calling fn(acc, k, v) for each entry\n" + "  if (typeof fn !== \"function\") throw new TypeError(\"map-fold: expected function\");\n" + "  if (!(m instanceof Map)) throw new TypeError(\"map-fold: expected map\");\n" + "  let acc = init;\n" + "  for (const [k, v] of m.entries()) acc = fn(acc, k, v);\n" + "  return acc;\n" + "}\n")
      : ""
  ) + (
    used.has("al_vec_get_or")
      ? ("function al_vec_get_or(v" + a + ", i" + a + ", d" + a + ")" + r + " { // negative i counts from the end; out of range returns default\n" + "  if (!Array.isArray(v)) throw new TypeError(\"vec-get-or: expected vec\");\n" + "  const idx = al_idx(i);\n" + "  const k = idx < 0 ? v.length + idx : idx;\n" + "  return (k >= 0 && k < v.length) ? v[k] : d;\n" + "}\n")
      : ""
  ) + (
    used.has("al_list_head_or")
      ? ("function al_list_head_or(xs" + a + ", d" + a + ")" + r + " { // head of list or default\n" + "  if (xs === null || xs === undefined) return d;\n" + "  if (!Array.isArray(xs)) throw new TypeError(\"list-head-or: expected list\");\n" + "  return xs.length === 0 ? d : xs[0];\n" + "}\n")
      : ""
  ) + (
    used.has("al_int")
      ? ("function al_int(x" + a + ")" + r + " { // int: integers unchanged, f64 truncated toward zero, strings parsed leniently (leading space/tab/CR/LF skipped; \"12abc\" -> 12, \"abc\" -> 0)\n" + "  if (typeof x === \"bigint\") return x;\n" + "  if (typeof x === \"number\") { if (!Number.isFinite(x)) throw new RangeError(\"int of a non-finite float\"); return BigInt(Math.trunc(x)); }\n" + "  if (typeof x === \"string\") { const m = /^[ \\t\\n\\r]*([+-]?[0-9]+)/.exec(x); return m ? BigInt(m[1]) : 0n; }\n" + "  throw new TypeError(\"int: unsupported operand\");\n" + "}\n")
      : ""
  ) + (
    used.has("al_div")
      ? ("function al_div(a" + a + ", b" + a + ")" + r + " { // integers (BigInt): floored division (rounds toward -infinity); f64: true division; mixing is an error\n" + "  if (typeof a === \"bigint\" && typeof b === \"bigint\") {\n" + "    if (b === 0n) throw new Error(\"division by zero\");\n" + "    const q = a / b; return (a % b !== 0n && (a < 0n) !== (b < 0n)) ? q - 1n : q;\n" + "  }\n" + "  if (typeof a === \"number\" && typeof b === \"number\") return a / b;\n" + "  throw new TypeError(\"Cannot mix integer and float operands\");\n" + "}\n")
      : ""
  ) + (
    used.has("al_mod")
      ? ("function al_mod(a" + a + ", b" + a + ")" + r + " { // integer floored modulo: result has the sign of b\n" + "  if (typeof a !== \"bigint\" || typeof b !== \"bigint\") throw new TypeError(\"mod expects integer operands\");\n" + "  if (b === 0n) throw new Error(\"division by zero\");\n" + "  const m = a % b;\n" + "  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;\n" + "}\n")
      : ""
  ) + (
    used.has("al_wrap")
      ? ("const al_wrap = (x" + a + ")" + r + " => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)\n")
      : ""
  ));
}

/**
 * Emit Rust semantics comments, the `AlienTruthy` truthiness rule behind `al_truthy`/`al_or`, and the
 * `al_div`/`al_mod`/`al_wrap` helpers for any `al_*` calls present in the view.
 */
export function xarPreludeRust(used: unknown): unknown {
  return ((
    (used.has("al_truthy") ||
      used.has("al_or") ||
      used.has("al_eq") ||
      used.has("al_equal") ||
      used.has("al_at") ||
      used.has("al_vec_ref") ||
      used.has("al_map_get_or") ||
      used.has("al_map_fold") ||
      used.has("al_vec_get_or") ||
      used.has("al_list_head_or"))
      ? ("// al_truthy(v): false only for nil (0, \"\", empty vec are true); al_or(a, f): first non-nil\n" + "// al_eq(a, b): identity (numbers by value); al_equal: structural; al_at(v, i): string -> byte, i < 0 counts from the end\n" + "// al_vec_ref(v, i): negative i counts from the end, out of range is an error\n" + "// al_map_get_or(m, k, d): lookup preserving nil; al_map_fold(fn, init, m): unordered entry fold; al_vec_get_or(v, i, d): safe indexed get; al_list_head_or(xs, d): head or default\n")
      : ""
  ) + (
    used.has("al_truthy")
      ? ("pub trait AlienTruthy { fn is_alien_truthy(&self) -> bool; } // nil is the only false value\n" + "impl AlienTruthy for bool { fn is_alien_truthy(&self) -> bool { *self } }\n" + "impl<T> AlienTruthy for Option<T> { fn is_alien_truthy(&self) -> bool { self.is_some() } } // nil is spelled None\n" + "impl<T> AlienTruthy for Vec<T> { fn is_alien_truthy(&self) -> bool { true } } // an empty vec is true in Alien\n" + "impl<T> AlienTruthy for [T] { fn is_alien_truthy(&self) -> bool { true } }\n" + "impl<T: AlienTruthy + ?Sized> AlienTruthy for &T { fn is_alien_truthy(&self) -> bool { (**self).is_alien_truthy() } }\n" + "macro_rules! alien_truthy_always { ($($t:ty),+) => { $(impl AlienTruthy for $t { fn is_alien_truthy(&self) -> bool { true } })+ }; }\n" + "alien_truthy_always!(i8, i16, i32, i64, i128, isize, u8, u16, u32, u64, u128, usize, f32, f64, char, str, String);\n" + "fn al_truthy<T: AlienTruthy + ?Sized>(x: &T) -> bool { x.is_alien_truthy() }\n")
      : ""
  ) + (
    used.has("al_or")
      ? "fn al_or<T: AlienTruthy>(a: T, b: impl FnOnce() -> T) -> T { if a.is_alien_truthy() { a } else { b() } } // first non-nil operand\n"
      : ""
  ) + (
    used.has("al_vec_ref")
      ? "fn al_vec_ref<T: Clone>(v: impl AsRef<[T]>, i: i64) -> T { let s = v.as_ref(); let k = if i < 0 { (s.len() as i64) + i } else { i }; s[k as usize].clone() }\n"
      : ""
  ) + (
    used.has("al_div")
      ? "fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored\n"
      : ""
  ) + (
    used.has("al_mod")
      ? "fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored\n"
      : ""
  ) + (
    used.has("al_wrap")
      ? "fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits\n"
      : ""
  ));
}

/**
 * Definitions for exactly the al_* helpers that BODY calls (empty when none).
 * Remove a specific helper name from a used-helper list (used to omit `sym` from Rust preludes).
 */
export function xarDropName(xs: unknown, n: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_equal(head(xs), n)) {
    return xarDropName(tail(xs), n);
  } else {
    return cons(head(xs), xarDropName(tail(xs), n));
  }
}

/**
 * Emit the minimal prelude block defining every `al_*`/`sym` helper called in the rendered body,
 * including transitive dependencies.
 */
export function xarRenderPrelude(body: unknown, lang: unknown): unknown {
  const names0 = xarHelpersUsedLoop(xarHelperNames(), body, null);
  const names1 = (
    (al_equal(lang, "py") && al_truthy(xarStrContainsP(body, "_AlSym")))
      ? cons("sym", names0)
      : names0
  );
  const names = (al_equal(lang, "rust") ? xarDropName(names1, "sym") : names1);
  const t15Pre = xarT15PjtrPrelude(body, lang);
  const t21Pre = xarT21PjtrPrelude(body, lang);
  if ((names === null)) {
    return (t15Pre + t21Pre);
  } else {
    const nset = xarListToSet(names);
    const used0 = (nset.has("al_or") ? mapPut(nset, "al_truthy", true) : nset);
    const used = (
      (used0.has("al_at") ||
        used0.has("al_sub") ||
        used0.has("al_vec_ref") ||
        used0.has("al_vec_get_or"))
        ? mapPut(used0, "al_idx", true)
        : used0
    );
    const cmt = (al_equal(lang, "py") ? "# " : "// ");
    const code = (al_equal(lang, "py") ? xarPreludePy(used) : (al_equal(lang, "js") ? xarPreludeJs(used, null) : (al_equal(lang, "ts") ? xarPreludeJs(used, true) : xarPreludeRust(used))));
    return (t15Pre + t21Pre + cmt + "Alien semantics helpers used below\n" + code + xarPjtrFpxPrelude(used, lang));
  }
}

/**
 * Parenthesize negative literals or unbracketed compound expressions before attaching method/indexing
 * suffixes.
 */
export function xarWrapRecv(s: unknown): unknown {
  const n = al_len(s);
  if ((n === 0n)) {
    return "()";
  } else {
    const c0 = al_at(s, 0n);
    if (((c0 === 45n) ||
      (al_truthy(xarStrContainsP(s, " ")) &&
        (!(al_truthy(xarBalancedWrapP(s, 40n, 41n)))) &&
        (!(al_truthy(xarBalancedWrapP(s, 91n, 93n))))))) {
      return ("(" + s + ")");
    } else {
      return s;
    }
  }
}

/**
 * Host literal for an f64: finite values print as their shortest round-trip text; +-inf (an overflowing literal such
 * as 1e999) and NaN have no bare-text form in any target language.
 */
export function xarF64Lit(x: unknown, lang: unknown): unknown {
  const t0 = al_str(x);
  if ((!(x === x))) {
    return xarLangCase(lang, "float('nan')", "NaN", "f64::NAN");
  } else if (al_equal(t0, "inf")) {
    return xarLangCase(lang, "float('inf')", "Infinity", "f64::INFINITY");
  } else if (al_equal(t0, "-inf")) {
    return xarLangCase(lang, "(-float('inf'))", "(-Infinity)", "f64::NEG_INFINITY");
  } else {
    return t0;
  }
}

/**
 * Render an integer or f64 literal using BigInt `n` suffixes in JS/TS and finite/NaN/Inf host syntax
 * for floats.
 */
export function xarNumLit(x: unknown, lang: unknown): unknown {
  if (f64p(x)) {
    return xarF64Lit(x, lang);
  } else if ((al_equal(lang, "js") || al_equal(lang, "ts"))) {
    return xarRenderIntLit(x, lang);
  } else {
    return al_str(x);
  }
}

/**
 * Return true only for finite `f64` values (excluding NaN, `inf`, and `-inf`) that are valid in
 * native match/case patterns.
 */
export function xarFiniteF64P(x: unknown): unknown {
  return (
    f64p(x)
      ? (
        (x === x)
          ? (() => {
            const s = al_str(x);
            return (al_bool((!(al_equal(s, "inf")))) && al_bool((!(al_equal(s, "-inf")))));
          })()
          : null
      )
      : null
  );
}

/**
 * Render a quoted proper list as a host list/vec literal, or fold an improper dotted tail into nested
 * `cons(...)` calls.
 */
export function xarRenderQuoteList(xs: unknown, lang: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    const items = reverse(acc);
    return xarFmtDelim((al_equal(lang, "rust") ? "vec![" : "["), "]", items, xarLangUnit(lang), null, 100n);
  } else if ((pairp(xs) && (!(symbolp(head(xs)) && al_eq(head(xs), sym("__xa_vec_lit")))))) {
    return xarRenderQuoteList(tail(xs), lang, cons(xarRenderQuote(head(xs), lang), acc));
  } else {
    const rhead = xarRenderQuote(xs, lang);
    const rrev = acc;
    return xarFoldConsPair(rrev, rhead);
  }
}

/**
 * Fold reversed leading elements of a dotted pair onto a rendered tail string via nested `cons(head,
 * tail)`.
 */
export function xarFoldConsPair(ritems: unknown, tailStr: unknown): unknown {
  if ((ritems === null)) {
    return tailStr;
  } else {
    return xarFoldConsPair(tail(ritems), ("cons(" + head(ritems) + ", " + tailStr + ")"));
  }
}

/** Render a scalar quoted Alien datum into Py/JS/TS/Rust syntax. */
// local
function xarRenderQuoteAtom(q: unknown, lang: unknown): string {
  if ((q === null)) {
    return xarLitNil(lang);
  } else if (al_eq(q, true)) {
    return xarLitTrue(lang);
  } else if (numberp(q)) {
    return xarRenderIntLit(q, lang);
  } else if (f64p(q)) {
    return xarF64Lit(q, lang);
  } else if (stringp(q)) {
    return xarEscapeStr(q);
  } else if (symbolp(q)) {
    return ("sym(" + xarEscapeStr(al_str(q)) + ")");
  } else {
    return xarEscapeStr(formatSexp(q));
  }
}

/**
 * Render any quoted Alien datum (nil, bool, int, float, string, interned `sym(...)`, vector, list, or
 * dotted pair) into host syntax iteratively without stack overflow or O(D^3) indentation blowup.
 */
export function xarRenderQuote(q: unknown, lang: unknown): unknown {
  const opn = (al_equal(lang, "rust") ? "vec![" : "[");
  const u = xarLangUnit(lang);
  const cfg = [opn, "]", opn, "]", (opn + "]"), sym("cons"), "cons(", ", ", ")"];
  return xarRenderQuoteIter(
    q,
    ((a) => {
      return xarRenderQuoteAtom(a, lang);
    }),
    ((items, _isVec) => {
      return xarFmtDelim(opn, "]", items, u, null, 100n);
    }),
    cfg
  );
}

/**
 * Render a quasiquoted list into host list/vec syntax, expanding top-level splices as `*expr`/`...expr`
 * in Py/JS/TS or `unquote_splicing(expr)` in Rust and improper tails via `cons(...)`.
 */
export function xarRenderQqList(xs: unknown, env: unknown, stbl: unknown, lang: unknown, depth: unknown, proper: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    const inner = stringJoin(reverse(acc), ", ");
    if (al_equal(lang, "rust")) {
      return ("vec![" + inner + "]");
    } else {
      return ("[" + inner + "]");
    }
  } else if ((pairp(xs) && (!(symbolp(head(xs)) && al_eq(head(xs), sym("__xa_vec_lit")))))) {
    const it = head(xs);
    const el = (
      ((depth === 1n) &&
        al_truthy(proper) &&
        pairp(it) &&
        symbolp(head(it)) &&
        al_eq(head(it), sym("unquote-splicing")) &&
        pairp(tail(it)))
        ? (() => {
          const es = xarRenderExpr(head(tail(it)), env, stbl, lang);
          if (al_equal(lang, "py")) {
            return ("*" + xarWrapRecv(es));
          } else if (al_truthy(xarStrEq2(lang, "js", "ts"))) {
            return ("..." + xarWrapRecv(es));
          } else {
            return ("unquote_splicing(" + es + ")");
          }
        })()
        : xarRenderQq(it, env, stbl, lang, depth)
    );
    return xarRenderQqList(tail(xs), env, stbl, lang, depth, proper, cons(el, acc));
  } else {
    return xarFoldConsPair(acc, xarRenderQq(xs, env, stbl, lang, depth));
  }
}

/**
 * Render a quasiquoted template while tracking nesting depth so `unquote`/`unquote-splicing` evaluate
 * only at depth 1 and quoted data never gets misparsed as host code.
 */
export function xarRenderQq(q: unknown, env: unknown, stbl: unknown, lang: unknown, depth: unknown): unknown {
  if (((q === null) || al_eq(q, true) || numberp(q) || f64p(q) || stringp(q) || symbolp(q))) {
    return xarRenderQuote(q, lang);
  } else if (vecp(q)) {
    return xarRenderQqList(xarVecToList(q), env, stbl, lang, depth, true, null);
  } else if (pairp(q)) {
    if ((symbolp(head(q)) && al_eq(head(q), sym("unquote")) && pairp(tail(q)))) {
      if ((depth === 1n)) {
        return xarRenderExpr(head(tail(q)), env, stbl, lang);
      } else {
        const inner = xarRenderQq(head(tail(q)), env, stbl, lang, al_wrap((depth - 1n)));
        if (al_equal(lang, "rust")) {
          return ("vec![sym(\"unquote\"), " + inner + "]");
        } else {
          return ("[sym(\"unquote\"), " + inner + "]");
        }
      }
    } else if ((symbolp(head(q)) && al_eq(head(q), sym("unquote-splicing")) && pairp(tail(q)))) {
      if ((depth === 1n)) {
        return ("unquote_splicing(" + xarRenderExpr(head(tail(q)), env, stbl, lang) + ")");
      } else {
        const inner = xarRenderQq(head(tail(q)), env, stbl, lang, al_wrap((depth - 1n)));
        if (al_equal(lang, "rust")) {
          return ("vec![sym(\"unquote-splicing\"), " + inner + "]");
        } else {
          return ("[sym(\"unquote-splicing\"), " + inner + "]");
        }
      }
    } else if ((symbolp(head(q)) && al_eq(head(q), sym("quasiquote")) && pairp(tail(q)))) {
      const inner = xarRenderQq(head(tail(q)), env, stbl, lang, al_wrap((depth + 1n)));
      if (al_equal(lang, "rust")) {
        return ("vec![sym(\"quasiquote\"), " + inner + "]");
      } else {
        return ("[sym(\"quasiquote\"), " + inner + "]");
      }
    } else if ((symbolp(head(q)) && al_eq(head(q), sym("__xa_vec_lit")))) {
      return xarRenderQqList(tail(q), env, stbl, lang, depth, xarProperListP(tail(q)), null);
    } else {
      return xarRenderQqList(q, env, stbl, lang, depth, xarProperListP(q), null);
    }
  } else {
    return xarEscapeStr(formatSexp(q));
  }
}

/** Render a list of argument expressions into host syntax strings in evaluation order. */
export function xarRenderExprList(xs: unknown, env: unknown, stbl: unknown, lang: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if (pairp(xs)) {
    return xarRenderExprList(tail(xs), env, stbl, lang, cons(xarRenderExpr(head(xs), env, stbl, lang), acc));
  } else {
    return reverse(cons(xarRenderExpr(xs, env, stbl, lang), acc));
  }
}

/**
 * Map arithmetic, bitwise, comparison, and boolean builtins to their target-language infix operator
 * token.
 */
export function xarInfixOp(hn: unknown, lang: unknown): unknown {
  return xarPjtrMStrCase(hn, ("+"("fx+", "f64+"))("+"), ("-"("fx-", "f64-"))("-"), ("*"("fx*", "f64*"))("*"), "/"("fx/")((al_equal(lang, "py") ? "//" : "/")), "f64/"("/"), "mod"("fxmod")("%"), "fxand"("&"), "fxor"("|"), "fxxor"("^"), "fxshl"("<<"), "fxshr"(">>"), ("<"("fx<", "f64<"))("<"), ("<="("fx<=", "f64<="))("<="), (">"("fx>", "f64>"))(">"), (">="("fx>=", "f64>="))(">="), ("="("fx=", "f64=", "eq", "equal"))((al_truthy(xarStrEq2(lang, "js", "ts")) ? "===" : "==")), "and"((al_equal(lang, "py") ? "and" : "&&")), "or"((al_equal(lang, "py") ? "or" : "||")), else_(null));
}

/**
 * Render an infix operator expression and apply 61-bit `al_wrap` when the head is a wrapping fixnum
 * op.
 */
export function xarRenderInfix(hn: unknown, args: unknown, env: unknown, stbl: unknown, lang: unknown): unknown {
  const s = xarRenderInfixRaw(hn, args, env, stbl, lang);
  if ((al_truthy(xarFxWrapOpP(hn)) && (xarProperListLen(args) >= 1n))) {
    return xarFxWrap(s);
  } else {
    return s;
  }
}

/** Left-fold a floored helper call: (/ a b c) -> al_div(al_div(a, b), c) */
export function xarRenderHelperFold(fn: unknown, vals: unknown, acc: unknown): unknown {
  if ((vals === null)) {
    return acc;
  } else {
    return xarRenderHelperFold(fn, tail(vals), (fn + "(" + acc + ", " + head(vals) + ")"));
  }
}

/** Expand a 3+ operand comparison into pairwise `&&` conjunctions for JS/TS/Rust (Rust forbids chained `<`; JS/TS mis-evaluate them). */
// local
function xarRenderCmpChain(op: string, vals: unknown, acc: unknown): string {
  if (((vals === null) || (tail(vals) === null))) {
    return ("(" + stringJoin(reverse(acc), " && ") + ")");
  } else {
    return xarRenderCmpChain(op, tail(vals), cons(("(" + head(vals) + " " + op + " " + head(tail(vals)) + ")"), acc));
  }
}

/**
 * Render 0-ary identity, unary negation/pass-through, or n-ary parenthesized infix chains for
 * operator builtins.
 */
export function xarRenderInfixRaw(hn: unknown, args: unknown, env: unknown, stbl: unknown, lang: unknown): unknown {
  const op = xarInfixOp(hn, lang);
  const n = xarProperListLen(args);
  if ((n === 0n)) {
    return xarPjtrMStrCase(hn, "+"("fx+")(xarRenderIntLit(0n, lang)), "f64+"("0.0"), "*"("fx*")(xarRenderIntLit(1n, lang)), "f64*"("1.0"), "and"(xarLitTrue(lang)), "or"(xarLitNil(lang)), else_((xarSanitizeIdent(hn, lang, xarEnvKw(env)) + "()")));
  } else if ((n === 1n)) {
    const a0 = xarRenderExpr(head(args), env, stbl, lang);
    if (al_truthy(xarPjtrMStrIn(hn, "-", "fx-", "f64-"))) {
      return ("(-" + xarWrapRecv(a0) + ")");
    } else if (al_truthy(xarPjtrMStrIn(hn, "+", "fx+", "f64+", "*", "fx*", "f64*", "and", "or"))) {
      return a0;
    } else {
      return (xarSanitizeIdent(hn, lang, xarEnvKw(env)) + "(" + a0 + ")");
    }
  } else if ((al_truthy(xarStrEq2(hn, "fxshl", "fxshr")) && (n === 2n))) {
    const a0 = xarRenderExpr(head(args), env, stbl, lang);
    const a1Ast = head(tail(args));
    const a1 = xarRenderExpr(a1Ast, env, stbl, lang);
    const rhs = (
      (numberp(a1Ast) && (a1Ast >= 0n) && (a1Ast <= 63n))
        ? a1
        : ("(" + a1 + " & " + xarRenderIntLit(63n, lang) + ")")
    );
    return ("(" + a0 + " " + op + " " + rhs + ")");
  } else if ((al_truthy(xarCmpHeadP(hn)) && (n >= 3n) && (!(al_equal(lang, "py"))))) {
    return xarRenderCmpChain(op, xarRenderExprList(args, env, stbl, lang, null), null);
  } else {
    return ("(" + stringJoin(xarRenderExprList(args, env, stbl, lang, null), (" " + op + " ")) + ")");
  }
}

/** Tail-recursively lower a value-position `(cond ...)` into O(N)-assembled host ternary/if-expressions. */
// local
function xarRenderCondExprTail(clauses: unknown, env: unknown, stbl: unknown, lang: unknown, revPfxs: XarStrlist, sfxs: XarStrlist): string {
  if ((!pairp(clauses))) {
    return bytesConcat(xarChainRevAppend(revPfxs, cons(xarLitNil(lang), sfxs)));
  } else {
    const cl = head(clauses);
    const rem = tail(clauses);
    if ((!pairp(cl))) {
      return xarRenderCondExprTail(rem, env, stbl, lang, revPfxs, sfxs);
    } else {
      const test = head(cl);
      const body = tail(cl);
      const bexpr = ((body === null) ? xarRenderExpr(test, env, stbl, lang) : ((tail(body) === null) ? xarRenderExpr(head(body), env, stbl, lang) : xarRenderPrognExpr(body, env, stbl, lang)));
      if (((al_eq(test, true) && ((xarEnvRmap(env).get("t") ?? null) === null)) ||
        (pairp(test) && al_eq(head(test), sym("quote")) && al_eq(head(tail(test)), true)))) {
        return bytesConcat(xarChainRevAppend(revPfxs, cons(bexpr, sfxs)));
      } else {
        const tc = xarRenderCond(test, env, stbl, lang);
        const pfx = xarLangCase(
          lang,
          ("(" + bexpr + " if " + tc + " else "),
          ("(" + tc + " ? " + bexpr + " : "),
          ("(if " + tc + " { " + bexpr + " } else { ")
        );
        const sfx = xarLangCase(lang, ")", ")", " })");
        return xarRenderCondExprTail(rem, env, stbl, lang, cons(pfx, revPfxs), cons(sfx, sfxs));
      }
    }
  }
}

/** Lower a value-position `(cond ...)` into nested host ternary/if-expressions with Alien truthiness. */
export function xarRenderCondExprLoop(clauses: unknown, env: unknown, stbl: unknown, lang: unknown): unknown {
  return xarRenderCondExprTail(clauses, env, stbl, lang, null, null);
}

/**
 * Lower a value-position `(progn ...)` into a Python tuple-slice `(...)[-1]`, JS IIFE, or Rust block
 * expression.
 */
export function xarRenderPrognExpr(exprs: unknown, env: unknown, stbl: unknown, lang: unknown): unknown {
  if ((exprs === null)) {
    return xarLitNil(lang);
  } else if ((tail(exprs) === null)) {
    return xarRenderExpr(head(exprs), env, stbl, lang);
  } else {
    return xarLangCase(
      lang,
      (() => {
        const vals = xarRenderExprList(exprs, env, stbl, lang, null);
        return ("(" + stringJoin(vals, ", ") + ")[-1]");
      })(),
      (() => {
        const bstr = xarRenderStmts(exprs, "ret", 1n, env, stbl, lang, null);
        return ("(() => {\n" + bstr + "})()");
      })(),
      (() => {
        const bstr = xarRenderStmts(exprs, "ret", 1n, env, stbl, lang, null);
        return ("{\n" + bstr + "}");
      })()
    );
  }
}

/**
 * Allocate unique Python lambda parameter names for `mv-let`/`bind` targets so duplicate binders stay
 * valid Python.
 */
export function xarPyBindUnique(syms: unknown, env: unknown, lang: unknown, acc: unknown): unknown {
  if ((syms === null)) {
    return [reverse(acc), env];
  } else {
    const [sym_2, _ht, _ty] = xarSplitLetLhs(head(syms));
    const [nm, env2] = xarEnvAllocWild(sym_2, env, lang, true);
    return xarPyBindUnique(tail(syms), env2, lang, cons(nm, acc));
  }
}

/**
 * Evaluate `let` RHS expressions against the outer scope while allocating fresh Python lambda
 * parameters for parallel binding.
 */
export function xarPyLetExprPrep(bnds: unknown, outerEnv: unknown, env: unknown, stbl: unknown, accPs: unknown, accAs: unknown): unknown {
  if ((bnds === null)) {
    return [reverse(accPs), reverse(accAs), env];
  } else {
    const b = head(bnds);
    const lhs = (pairp(b) ? head(b) : b);
    const rhs = ((pairp(b) && pairp(tail(b))) ? head(tail(b)) : null);
    const rstr = xarRenderExpr(rhs, outerEnv, stbl, "py");
    const [sym_2, _ht, _ty] = xarSplitLetLhs(lhs);
    const [nm, env2] = xarEnvAllocWild(sym_2, env, "py", true);
    return xarPyLetExprPrep(tail(bnds), outerEnv, env2, stbl, cons(nm, accPs), cons(rstr, accAs));
  }
}

/** Format an immediately invoked Python lambda inline when short, or across indented lines when long. */
export function xarPyFmtIifeLambda(psS: string, bodyS: string, argS: string): string {
  const inline = ("(lambda " + psS + ": " + bodyS + ")(" + argS + ")");
  if (((al_len(inline) <= 96n) && (stringFind(inline, "\n", 0n) < 0n))) {
    return inline;
  } else {
    return ("(\n    lambda " + psS + ":\n        " + xarIndentCont(bodyS, "        ") + "\n)(" + xarIndentCont(argS, "    ") + ")");
  }
}

/** Tail-recursively peel nested single-form Python expression `(let ...)`/`(let* ...)` chains into O(N) IIFE frames. */
// local
function xarPyLetChainBody(body: unknown, env: unknown, stbl: unknown, frames: unknown): string {
  if ((pairp(body) &&
    (tail(body) === null) &&
    pairp(head(body)) &&
    symbolp(caar(body)) &&
    pairp(cdar(body)) &&
    ((xarEnvRmap(env).get(al_str(caar(body))) ?? null) === null))) {
    const e = head(body);
    const hn = al_str(head(e));
    const args = tail(e);
    const bnds = head(args);
    const ebody = ((tail(args) === null) ? [null] : tail(args));
    if (al_equal(hn, "let")) {
      return xarPyLetExprTail(bnds, ebody, env, stbl, frames);
    } else if (al_equal(hn, "let*")) {
      return xarPyLetstarExprTail(bnds, ebody, env, stbl, frames);
    } else {
      return xarPyIifeChain(frames, xarRenderPrognExpr(body, env, stbl, "py"));
    }
  } else {
    return xarPyIifeChain(frames, xarRenderPrognExpr(body, env, stbl, "py"));
  }
}

/** Tail-recursively lower Python expression `(let ...)` onto accumulated IIFE frames. */
// local
function xarPyLetExprTail(bnds: unknown, body: unknown, env: unknown, stbl: unknown, frames: unknown): string {
  if (((!al_truthy(xarProperListP(bnds))) || (bnds === null))) {
    return xarPyLetChainBody(body, env, stbl, frames);
  } else {
    const [ps, as, env2] = xarPyLetExprPrep(bnds, env, env, stbl, null, null);
    return xarPyLetChainBody(body, env2, stbl, cons([stringJoin(ps, ", "), stringJoin(as, ", ")], frames));
  }
}

/**
 * Lower expression-position `(let ...)` in Python to an immediately invoked lambda preserving
 * parallel binding semantics.
 */
export function xarPyLetExpr(bnds: unknown, body: unknown, env: unknown, stbl: unknown): unknown {
  return xarPyLetExprTail(bnds, body, env, stbl, null);
}

/** Tail-recursively lower Python expression `(let* ...)` bindings onto accumulated IIFE frames. */
// local
function xarPyLetstarExprTail(bnds: unknown, body: unknown, env: unknown, stbl: unknown, frames: unknown): string {
  if (((bnds === null) || (!pairp(bnds)))) {
    return xarPyLetChainBody(body, env, stbl, frames);
  } else {
    const b = head(bnds);
    const lhs = (pairp(b) ? head(b) : b);
    const rhs = ((pairp(b) && pairp(tail(b))) ? head(tail(b)) : null);
    const rstr = xarRenderExpr(rhs, env, stbl, "py");
    const [sym_2, _ht, _ty] = xarSplitLetLhs(lhs);
    const [nm, env2] = xarEnvAllocWild(sym_2, env, "py", true);
    return xarPyLetstarExprTail(tail(bnds), body, env2, stbl, cons([nm, rstr], frames));
  }
}

/**
 * Lower expression-position `(let* ...)` in Python to nested immediately invoked lambdas preserving
 * sequential scoping.
 */
export function xarPyLetstarExpr(bnds: unknown, body: unknown, env: unknown, stbl: unknown): unknown {
  return xarPyLetstarExprTail(bnds, body, env, stbl, null);
}

/** Lower expression-position `(mv-let ...)`/`(bind ...)` in Python via direct call for 1-var or starred tuple unpacking for multi-var. */
export function xarPyMvletExpr(vars: unknown, prod: unknown, body: unknown, env: unknown, stbl: unknown): unknown {
  const pstr = xarRenderExpr(prod, env, stbl, "py");
  if (((vars === null) || (!al_truthy(xarProperListP(vars))))) {
    return ("(" + pstr + ", " + xarRenderPrognExpr(body, env, stbl, "py") + ")[-1]");
  } else {
    const [ps, env2] = xarPyBindUnique(vars, env, "py", null);
    const bstr = xarRenderPrognExpr(body, env2, stbl, "py");
    if ((tail(ps) === null)) {
      return xarPyFmtIifeLambda(head(ps), bstr, pstr);
    } else {
      return xarPyFmtIifeLambda(stringJoin(ps, ", "), bstr, ("*(" + pstr + ")"));
    }
  }
}

/** The default clause of `case` is keyed `else` or `t` (`otherwise` is an ordinary key in Alien). */
export function xarCaseDefaultP(kpat: unknown): unknown {
  return (al_eq(kpat, sym("else")) || al_eq(kpat, true));
}

/**
 * A clause key of nil is an empty key list: it never matches (Alien `case`). Reject improper key
 * lists cleanly instead of crashing downstream iterators.
 */
export function xarCaseKeys(kpat: unknown): unknown {
  if ((kpat === null)) {
    return null;
  } else if (pairp(kpat)) {
    if (al_truthy(xarProperListP(kpat))) {
      return kpat;
    } else {
      throw new Error("case clause key list must be a proper list");
    }
  } else {
    return [kpat];
  }
}

/**
 * Build a Python `or`-chain comparing a `case` key temporary against all keys in a clause (or `False`
 * for an empty key list).
 */
export function xarPyCaseKeyCond(kvar: unknown, keys: unknown, env: unknown): unknown {
  if ((!pairp(keys))) {
    return "False";
  } else {
    const checks = xarPyCaseKeyChecks(kvar, keys, env, null);
    return stringJoin(checks, " or ");
  }
}

/** Build individual `kvar == <quoted-key>` equality checks for a Python expression-mode `case` clause. */
export function xarPyCaseKeyChecks(kvar: unknown, keys: unknown, env: unknown, acc: unknown): unknown {
  if ((!pairp(keys))) {
    return reverse(acc);
  } else {
    const kstr = xarRenderQuote(head(keys), "py");
    return xarPyCaseKeyChecks(kvar, tail(keys), env, cons(("al_equal(" + kvar + ", " + kstr + ")"), acc));
  }
}

/** Tail-recursively lower expression-position `(case ...)` in Python into O(N)-assembled ternary chains. */
// local
function xarPyCaseExprTail(kvar: unknown, clauses: unknown, env: unknown, stbl: unknown, revPfxs: XarStrlist, sfxs: XarStrlist): string {
  if ((!pairp(clauses))) {
    return bytesConcat(xarChainRevAppend(revPfxs, cons("None", sfxs)));
  } else {
    const cl = head(clauses);
    const rem = tail(clauses);
    if ((!pairp(cl))) {
      return xarPyCaseExprTail(kvar, rem, env, stbl, revPfxs, sfxs);
    } else {
      const kpat = head(cl);
      const body = tail(cl);
      const bstr = xarRenderPrognExpr(body, env, stbl, "py");
      if (al_truthy(xarCaseDefaultP(kpat))) {
        return bytesConcat(xarChainRevAppend(revPfxs, cons(bstr, sfxs)));
      } else {
        const keys = xarCaseKeys(kpat);
        const condS = xarPyCaseKeyCond(kvar, keys, env);
        return xarPyCaseExprTail(kvar, rem, env, stbl, cons(("(" + bstr + " if " + condS + " else "), revPfxs), cons(")", sfxs));
      }
    }
  }
}

/**
 * Lower expression-position `(case ...)` in Python to nested ternary expressions respecting
 * `else`/`t` defaults.
 */
export function xarPyCaseExprLoop(kvar: unknown, clauses: unknown, env: unknown, stbl: unknown): unknown {
  return xarPyCaseExprTail(kvar, clauses, env, stbl, null, null);
}

/** Format untyped lambda parameters with target-native variadic prefixes (`*xs` in Py, `...xs` in JS/TS). */
export function xarFmtUntypedParams(ps: unknown, hasRest: unknown, lang: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return stringJoin(reverse(acc), ", ");
  } else {
    const nm = head(ps);
    const isLast = al_bool((tail(ps) === null));
    const entry = ((al_truthy(hasRest) && al_truthy(isLast) && al_equal(lang, "py")) ? ("*" + nm) : ((al_truthy(hasRest) && al_truthy(isLast) && al_truthy(xarStrEq2(lang, "js", "ts"))) ? ("..." + nm) : nm));
    return xarFmtUntypedParams(tail(ps), hasRest, lang, cons(entry, acc));
  }
}

/** Format TypeScript typed lambda parameters, defaulting untyped parameters to `any` and handling trailing `&rest`. */
export function xarFmtTsLambdaParams(pnames: unknown, ptypes: unknown, hasRest: unknown, acc: unknown): unknown {
  if ((pnames === null)) {
    return stringJoin(reverse(acc), ", ");
  } else {
    const nm = head(pnames);
    const ty = head(ptypes);
    const et = ((ty === null) ? "any" : ty);
    const isRest = (al_truthy(hasRest) ? al_bool((tail(pnames) === null)) : null);
    const entry = (
      al_truthy(isRest)
        ? (() => {
          const arr = (
            (al_truthy(xarStrContainsP(et, "=>")) ||
              al_truthy(xarStrContainsP(et, " | ")) ||
              ((al_len(et) >= 9n) && al_equal(al_sub(et, 0n, 9n), "readonly ")))
              ? ("readonly (" + et + ")[]")
              : ("readonly " + et + "[]")
          );
          return ("..." + nm + ": " + arr);
        })()
        : (nm + ": " + et)
    );
    return xarFmtTsLambdaParams(tail(pnames), tail(ptypes), hasRest, cons(entry, acc));
  }
}

/** Format Rust closure parameters with optional `: Type` annotations, leaving untyped parameters inferred. */
export function xarFmtRustLambdaParams(pnames: unknown, ptypes: unknown, hasRest: unknown, acc: unknown): unknown {
  if ((pnames === null)) {
    return stringJoin(reverse(acc), ", ");
  } else {
    const nm = head(pnames);
    const ty = head(ptypes);
    const isRest = (al_truthy(hasRest) ? al_bool((tail(pnames) === null)) : null);
    const entry = ((ty === null) ? nm : (al_truthy(isRest) ? (nm + ": Vec<" + ty + ">") : (nm + ": " + ty)));
    return xarFmtRustLambdaParams(tail(pnames), tail(ptypes), hasRest, cons(entry, acc));
  }
}

/** Render an anonymous `(lambda ((x T) y) [-> RetType] body...)` as a Python lambda, JS/TS arrow function, or Rust closure. */
export function xarRenderLambdaExpr(params: unknown, rest: unknown, env: unknown, stbl: unknown, lang: unknown): unknown {
  const [hasRet, rawRet, body] = xarSplitDefunBody(rest);
  const stblP = xarStblRustDyn(stbl, lang);
  const [ps, ptys, hasRest, env2] = xarBindTypedParamsLoop(params, env, stblP, lang, null, null);
  const [retTyExpr, _hrp, _rpred] = (
  al_truthy(hasRet)
    ? xarSplitRetRefinementTp(rawRet, stblP, xarEffTpset(null, stblP), xarEnvToModCtx(env))
    : [null, null, null]
);
  if (al_equal(lang, "py")) {
    const pstr = xarFmtUntypedParams(ps, hasRest, lang, null);
    const bstr = xarRenderPrognExpr(body, env2, stbl, lang);
    return ("(lambda " + pstr + ": " + bstr + ")");
  } else if (al_equal(lang, "js")) {
    const pstr = xarFmtUntypedParams(ps, hasRest, lang, null);
    const b1 = ((body === null) ? [null] : body);
    const bstr = xarRenderStmts(b1, "ret", 1n, env2, stbl, lang, null);
    return ("((" + pstr + ") => {\n" + bstr + "})");
  } else if (al_equal(lang, "ts")) {
    const typed = (al_truthy(hasRet) ? hasRet : xarAnyBoundsP(ptys));
    const pstr = (
      al_truthy(typed)
        ? xarFmtTsLambdaParams(ps, ptys, hasRest, null)
        : xarFmtUntypedParams(ps, hasRest, lang, null)
    );
    const rstr = (al_truthy(hasRet) ? (": " + xarRenderTypeIn(retTyExpr, "ts", xarEnvKw(env), env2, stbl)) : "");
    const b1 = ((body === null) ? [null] : body);
    const bstr = xarRenderStmts(b1, "ret", 1n, env2, xarT15PjtrLambdaTys(stbl, params, "ts"), lang, null);
    return ("((" + pstr + ")" + rstr + " => {\n" + bstr + "})");
  } else {
    const typed = (al_truthy(hasRet) ? hasRet : xarAnyBoundsP(ptys));
    const pstr = (
      al_truthy(typed)
        ? xarFmtRustLambdaParams(ps, ptys, hasRest, null)
        : xarFmtUntypedParams(ps, hasRest, lang, null)
    );
    const rstr = (
      al_truthy(hasRet)
        ? (" -> " + xarRenderTypeIn(retTyExpr, "rust", xarEnvKw(env), env2, stblP))
        : ""
    );
    const stblB = xarStblLambdaTys(stbl, params, "rust");
    const b1 = ((body === null) ? [null] : body);
    const bstr = xarRenderStmts(b1, "ret", 1n, env2, stblB, lang, null);
    return ("(|" + pstr + "|" + rstr + " {\n" + bstr + "})");
  }
}

/**
 * Lower compound special forms (`let`, `let*`, `mv-let`, `case`, `match`, `recv-match`, `progn`,
 * `cond`, `lambda`, `error`, `catch-return`) in expression position.
 */
export function xarRenderCompoundExpr(expr: unknown, env: unknown, stbl: unknown, lang: unknown): unknown {
  const hd = head(expr);
  const args = tail(expr);
  const hn = al_str(hd);
  if ((al_truthy(xarPjtrMStrIn(hn, "let", "par-let", "let*", "mv-let", "bind", "case", "match", "recv-match")) ||
    al_truthy(xarMonadicFormP(expr)))) {
    const badArity = (
      (!al_truthy(xarMonadicFormP(expr)))
        ? (
          al_truthy(xarStrEq2(hn, "mv-let", "bind"))
            ? al_bool((!(pairp(args) && pairp(tail(args)))))
            : al_bool((!pairp(args)))
        )
        : null
    );
    if (al_truthy(badArity)) {
      return xarLitNil(lang);
    } else if (al_truthy(xarStrEq2(lang, "js", "ts"))) {
      const bstr = xarRenderStmts([expr], "ret", 1n, env, stbl, lang, null);
      return ("(() => {\n" + bstr + "})()");
    } else if (al_equal(lang, "rust")) {
      const bstr = xarRenderStmts([expr], "ret", 1n, env, stbl, lang, null);
      return ("{\n" + bstr + "}");
    } else if (al_truthy(xarMonadicFormP(expr))) {
      return xarPyMonadicExpr(expr, env, stbl);
    } else if (al_truthy(xarStrEq2(hn, "let", "par-let"))) {
      return xarPyLetExpr(head(args), tail(args), env, stbl);
    } else if (al_equal(hn, "let*")) {
      return xarPyLetstarExpr(head(args), tail(args), env, stbl);
    } else if (al_truthy(xarStrEq2(hn, "mv-let", "bind"))) {
      return xarPyMvletExpr(head(args), head(tail(args)), tail(tail(args)), env, stbl);
    } else if (al_equal(hn, "case")) {
      const [kv, env2] = xarEnvAlloc(sym("__xar_k"), env, "py", true);
      const kstr = xarRenderExpr(head(args), env, stbl, "py");
      const bodyS = xarPyCaseExprLoop(kv, tail(args), env2, stbl);
      return ("(lambda " + kv + ": " + bodyS + ")(" + kstr + ")");
    } else if (al_equal(hn, "match")) {
      const isAdt = xarMatchAdtInP(tail(args), env, stbl);
      const [mv, env2] = xarEnvAlloc(sym("__xar_m"), env, "py", true);
      const mstr = xarRenderExpr(head(args), env, stbl, "py");
      const bodyS = xarPyMatchExprLoop(mv, tail(args), env2, stbl, isAdt);
      return ("(lambda " + mv + ": " + bodyS + ")(" + mstr + ")");
    } else {
      return xarPyRecvMatchExpr(args, env, stbl);
    }
  } else if (al_truthy(xarStrEq2(hn, "progn", "with-arena"))) {
    return xarRenderPrognExpr(args, env, stbl, lang);
  } else if (al_equal(hn, "cond")) {
    return xarRenderCondExprLoop(args, env, stbl, lang);
  } else if (al_equal(hn, "lambda")) {
    if (pairp(args)) {
      return xarRenderLambdaExpr(head(args), tail(args), env, stbl, lang);
    } else {
      return xarRenderLambdaExpr(null, null, env, stbl, lang);
    }
  } else if (al_equal(hn, "error")) {
    const vals = xarRenderExprList(args, env, stbl, lang, null);
    const argS = ((vals === null) ? "\"error\"" : stringJoin(vals, ", "));
    if (al_equal(lang, "py")) {
      return ("raise_err(" + argS + ")");
    } else if (al_truthy(xarStrEq2(lang, "js", "ts"))) {
      return ("(() => { throw new Error(" + argS + "); })()");
    } else {
      return ("panic!(\"{}\", " + al_list_head_or(vals, "\"error\"") + ")");
    }
  } else if (al_equal(hn, "catch-return")) {
    if (al_truthy(xarStrEq2(lang, "js", "ts"))) {
      const bstr = xarRenderStmts([expr], "ret", 1n, env, stbl, lang, null);
      return ("(() => {\n" + bstr + "})()");
    } else {
      const bstr = xarRenderPrognExpr(args, env, stbl, lang);
      if (al_equal(lang, "py")) {
        return ("catch_return(lambda: " + bstr + ")");
      } else {
        return ("catch_return(|| " + bstr + ")");
      }
    }
  } else if (al_equal(hn, "return-val")) {
    const vstr = ((args === null) ? xarLitNil(lang) : xarRenderExpr(head(args), env, stbl, lang));
    return ("return_val(" + vstr + ")");
  } else {
    return xarLitNil(lang);
  }
}

/**
 * Group flat `(map k1 v1 k2 v2 ...)` arguments into Python `k: v`, JS `[k, v]`, or Rust `(k, v)` map
 * literal entries.
 */
export function xarRenderMapPairs(vals: XarStrlist, lang: string, acc: XarStrlist): XarStrlist {
  if ((vals === null)) {
    return reverse(acc);
  } else {
    const k = head(vals);
    const v = al_list_head_or(tail(vals), xarLitNil(lang));
    const rem = (pairp(tail(vals)) ? tail(tail(vals)) : null);
    const pairS = xarLangCase(lang, (k + ": " + v), ("[" + k + ", " + v + "]"), ("(" + k + ", " + v + ")"));
    return xarRenderMapPairs(rem, lang, cons(pairS, acc));
  }
}

/**
 * Render a `(map ...)` constructor as a Python dict, JS/TS `new Map(...)`, or Rust
 * `HashMap::from(...)`.
 */
export function xarRenderMapExpr(args: unknown, env: unknown, stbl: unknown, lang: unknown): unknown {
  if ((args === null)) {
    return xarLangCase(lang, "{}", "new Map()", "HashMap::new()");
  } else {
    const vals = xarRenderExprList(args, env, stbl, lang, null);
    const pairs = xarRenderMapPairs(vals, lang, null);
    const u = xarLangUnit(lang);
    return xarLangCase(
      lang,
      xarFmtDelim("{", "}", pairs, u, null, 96n),
      xarFmtDelim((al_equal(lang, "ts") ? "new Map<any, any>([" : "new Map(["), "])", pairs, u, null, 96n),
      xarFmtDelim("HashMap::from([", "])", pairs, u, null, 96n)
    );
  }
}

/**
 * Wrap recursive ADT constructor arguments in `Box::new(...)` for Rust enum variants that
 * self-reference.
 */
export function xarWrapRustBoxArgs(vals: unknown, selfFlags: unknown, acc: unknown): unknown {
  if ((vals === null)) {
    return reverse(acc);
  } else {
    const v = head(vals);
    const isSelf = (pairp(selfFlags) ? head(selfFlags) : null);
    const nv = (al_truthy(isSelf) ? ("Box::new(" + v + ")") : v);
    const remFlags = (pairp(selfFlags) ? tail(selfFlags) : null);
    return xarWrapRustBoxArgs(tail(vals), remFlags, cons(nv, acc));
  }
}

/** Identify core special forms whose heads must never be intercepted as shadowed local calls. */
export function xarSpecialHeadP(hn: unknown): unknown {
  return (
    al_equal(hn, "quote") ||
    (
      al_equal(hn, "quasiquote") ||
      (
        al_equal(hn, "__xa_vec_lit") ||
        (
          al_equal(hn, "if") ||
          (
            al_equal(hn, "and") ||
            (
              al_equal(hn, "or") ||
              (
                al_equal(hn, "let") ||
                (
                  al_equal(hn, "par-let") ||
                  (
                    al_equal(hn, "let*") ||
                    (
                      al_equal(hn, "cond") ||
                      (
                        al_equal(hn, "case") ||
                        (
                          al_equal(hn, "match") ||
                          (
                            al_equal(hn, "lambda") ||
                            (
                              al_equal(hn, "progn") ||
                              (
                                al_equal(hn, "setq") ||
                                (
                                  al_equal(hn, "while") ||
                                  (
                                    al_equal(hn, "with-arena") ||
                                    (
                                      al_equal(hn, "mv-let") ||
                                      (
                                        al_equal(hn, "bind") ||
                                        (al_equal(hn, "recv-match") || (al_equal(hn, "future") || al_equal(hn, "->>")))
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
 * Reject special forms and declarations as `->>` pipeline steps, matching the compiler's thread-last
 * expansion rules.
 */
export function xarThreadBadHeadP(hn: unknown): unknown {
  return (
    al_equal(hn, "quote")
      ? true
      : (
        al_equal(hn, "__xa_vec_lit")
          ? true
          : (
            al_equal(hn, "if")
              ? true
              : (
                al_equal(hn, "cond")
                  ? true
                  : (
                    al_equal(hn, "case")
                      ? true
                      : (
                        al_equal(hn, "match")
                          ? true
                          : (
                            al_equal(hn, "recv-match")
                              ? true
                              : (
                                al_equal(hn, "let")
                                  ? true
                                  : (
                                    al_equal(hn, "let*")
                                      ? true
                                      : (
                                        al_equal(hn, "par-let")
                                          ? true
                                          : (
                                            al_equal(hn, "mv-let")
                                              ? true
                                              : (
                                                al_equal(hn, "bind")
                                                  ? true
                                                  : (
                                                    al_equal(hn, "lambda")
                                                      ? true
                                                      : (
                                                        al_equal(hn, "progn")
                                                          ? true
                                                          : (
                                                            al_equal(hn, "and")
                                                              ? true
                                                              : (
                                                                al_equal(hn, "or")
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
                                                                                                al_equal(hn, "newtype")
                                                                                                  ? true
                                                                                                  : (
                                                                                                    al_equal(hn, "module")
                                                                                                      ? true
                                                                                                      : (
                                                                                                        al_equal(hn, "import")
                                                                                                          ? true
                                                                                                          : (
                                                                                                            al_equal(hn, "export")
                                                                                                              ? true
                                                                                                              : (
                                                                                                                al_equal(hn, "setq")
                                                                                                                  ? true
                                                                                                                  : (
                                                                                                                    al_equal(hn, "defvar")
                                                                                                                      ? true
                                                                                                                      : (
                                                                                                                        al_equal(hn, "while")
                                                                                                                          ? true
                                                                                                                          : (
                                                                                                                            al_equal(hn, "with-arena")
                                                                                                                              ? true
                                                                                                                              : (
                                                                                                                                al_equal(hn, "catch-return")
                                                                                                                                  ? true
                                                                                                                                  : (
                                                                                                                                    al_equal(hn, "return-val")
                                                                                                                                      ? true
                                                                                                                                      : (
                                                                                                                                        al_equal(hn, "values")
                                                                                                                                          ? true
                                                                                                                                          : (
                                                                                                                                            al_equal(hn, "future")
                                                                                                                                              ? true
                                                                                                                                              : (
                                                                                                                                                al_equal(hn, "map")
                                                                                                                                                  ? true
                                                                                                                                                  : (
                                                                                                                                                    al_equal(hn, "->>")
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
                                                                                                                                                                      : (al_equal(hn, "pack-dyn") ? true : xarT18BindingP(stringToSymbol(hn)))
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
 * Validate that a `->>` step is a callable symbol or proper call list whose head is not a disallowed
 * special form.
 */
export function xarThreadStepOkP(st: unknown): unknown {
  if (symbolp(st)) {
    return (
      al_bool((!(st === null))) &&
      (
        al_bool((!(al_eq(st, true)))) &&
        al_bool((!al_truthy(xarThreadBadHeadP(stringDowncase(al_str(st))))))
      )
    );
  } else if ((pairp(st) && al_truthy(xarProperListP(st)))) {
    const shd = head(st);
    return (
      pairp(shd) ||
      (
        symbolp(shd) &&
        (
          al_bool((!(shd === null))) &&
          (
            al_bool((!(al_eq(shd, true)))) &&
            al_bool((!al_truthy(xarThreadBadHeadP(stringDowncase(al_str(shd))))))
          )
        )
      )
    );
  } else {
    return null;
  }
}

/**
 * Collect all symbols occurring in a `->>` form so synthetic `__th_N` temporaries never capture user
 * variables.
 */
export function xarThreadUsedLoop(stk: unknown, used: unknown): unknown {
  if ((stk === null)) {
    return used;
  } else {
    const e = head(stk);
    const rem = tail(stk);
    if (symbolp(e)) {
      return xarThreadUsedLoop(rem, mapPut(used, stringDowncase(al_str(e)), true));
    } else if (pairp(e)) {
      return xarThreadUsedLoop(cons(head(e), cons(tail(e), rem)), used);
    } else {
      return xarThreadUsedLoop(rem, used);
    }
  }
}

/**
 * Generate a hygienic `__th_N` temporary symbol unused by both the `->>` AST and the current scope
 * rename map.
 */
export function xarThreadFresh(n: unknown, used: unknown, env: unknown): unknown {
  const nm = ("__th_" + al_str(n));
  if ((used.has(nm) || ((!(env === null)) && (!((xarEnvRmap(env).get(nm) ?? null) === null))))) {
    return xarThreadFresh(al_wrap((n + 1n)), used, env);
  } else {
    return [stringToSymbol(nm), al_wrap((n + 1n)), mapPut(used, nm, true)];
  }
}

/**
 * Append the threaded temporary as the last argument of one `->>` step, raising on invalid step
 * syntax.
 */
export function xarThreadApplyStep(st: unknown, tsym: unknown): unknown {
  if ((!al_truthy(xarThreadStepOkP(st)))) {
    throw new Error(("Invalid ->> step: " + formatSexp(st)));
  } else if (symbolp(st)) {
    return [st, tsym];
  } else {
    return append(st, [tsym]);
  }
}

/**
 * Desugar `->>` steps into a sequential `let*` chain of hygienic `__th_N` bindings matching the
 * compiler.
 */
export function xarDesugarThreadSteps(steps: unknown, prev: unknown, n: unknown, used: unknown, env: unknown, acc: unknown): unknown {
  const applied = xarThreadApplyStep(head(steps), prev);
  if ((tail(steps) === null)) {
    return [sym("let*"), reverse(acc), applied];
  } else {
    const [nsym, n1, u1] = xarThreadFresh(n, used, env);
    return xarDesugarThreadSteps(tail(steps), nsym, n1, u1, env, cons([nsym, applied], acc));
  }
}

/**
 * Expand a thread-last `(->> init step ...)` pipeline into an equivalent `let*` form before
 * rendering.
 */
export function xarDesugarThread(args: unknown, env: unknown): unknown {
  if (((args === null) || (!al_truthy(xarProperListP(args))))) {
    throw new Error("Syntax error: ->> requires at least 1 argument");
  } else if ((tail(args) === null)) {
    return head(args);
  } else {
    const used = xarThreadUsedLoop([args], new Map());
    const [tsym, n1, u1] = xarThreadFresh(1n, used, env);
    return xarDesugarThreadSteps(tail(args), tsym, n1, u1, env, [[tsym, head(args)]]);
  }
}

/**
 * Wrap non-float-literal rendered operands in `float(...)` so Python `f64/` always takes the
 * IEEE-754 float division path inside `al_div` even on integer operands.
 */
export function xarPyFloatVals(args: unknown, vals: unknown, acc: unknown): unknown {
  if (((args === null) || (vals === null))) {
    return reverse(acc);
  } else {
    const a = head(args);
    const v = head(vals);
    return xarPyFloatVals(tail(args), tail(vals), cons((f64p(a) ? v : ("float(" + v + ")")), acc));
  }
}

/** Render `fn(arg1, arg2, ...)` from an Alien argument list. */
// local
function xarPjtrMCallList(fn: string, args: unknown, env: unknown, stbl: unknown, lang: unknown): string {
  return (fn + "(" + stringJoin(xarRenderExprList(args, env, stbl, lang, null), ", ") + ")");
}

/** Render typed arrays, indexing, maps and scalar conversions for the shared targets. */
// local
function xarRenderPrimitiveCall(expr: unknown, hd: unknown, hn: string, args: unknown, n: bigint, env: unknown, stbl: unknown, lang: string): string {
  if ((al_truthy(xarPjtrMStrIn(hn, "vec-ref", "at", "i64-vec-ref", "f64-vec-ref", "f32-vec-ref", "i32-vec-ref", "u8-vec-ref")) &&
    (n === 2n))) {
    const v0 = xarRenderExpr(head(args), env, stbl, lang);
    const i = xarRenderExpr(head(tail(args)), env, stbl, lang);
    const litOk = (
      numberp(head(tail(args)))
        ? ((head(tail(args)) >= 0n) ? xarStrEq2(lang, "py", "rust") : null)
        : null
    );
    if (al_equal(hn, "at")) {
      return ("al_at(" + v0 + ", " + i + ")");
    } else if (al_truthy(litOk)) {
      return (xarWrapRecv(v0) + "[" + i + "]");
    } else {
      return ("al_vec_ref(" + v0 + ", " + i + ")");
    }
  } else if ((al_truthy(xarPjtrMStrIn(hn, "vec-make", "i64-vec-make", "f64-vec-make", "f32-vec-make", "i32-vec-make", "u8-vec-make")) &&
    (n === 2n))) {
    const cnt = xarRenderExpr(head(args), env, stbl, lang);
    const fill = xarRenderExpr(head(tail(args)), env, stbl, lang);
    const jsCtor = xarPjtrMStrCase(hn, "f64-vec-make"("Float64Array"), "f32-vec-make"("Float32Array"), "i32-vec-make"("Int32Array"), "u8-vec-make"("Uint8Array"), else_(null));
    return xarLangCase(
      lang,
      ("([" + (al_equal(hn, "f64-vec-make") ? ("float(" + fill + ")") : fill) + "] * " + xarWrapRecv(cnt) + ")"),
      (
        (jsCtor === null)
          ? ("new Array(al_idx(" + cnt + ")).fill(" + fill + ")")
          : ("new " + jsCtor + "(al_idx(" + cnt + ")).fill(" + (
            al_truthy(xarPjtrMStrIn(hn, "u8-vec-make", "i32-vec-make", "f64-vec-make"))
              ? ("Number(" + fill + ")")
              : fill
          ) + ")")
      ),
      ("vec![" + (al_equal(hn, "f64-vec-make") ? ("(" + fill + ") as f64") : fill) + "; (" + cnt + ") as usize]")
    );
  } else if ((al_truthy(xarPjtrMStrIn(hn, "i64-vec-from-list", "f64-vec-from-list", "f32-vec-from-list", "i32-vec-from-list", "u8-vec-from-list")) &&
    (n === 1n))) {
    const xs = xarRenderExpr(head(args), env, stbl, lang);
    const jsCtor = xarPjtrMStrCase(hn, "f64-vec-from-list"("Float64Array"), "f32-vec-from-list"("Float32Array"), "i32-vec-from-list"("Int32Array"), "u8-vec-from-list"("Uint8Array"), else_(null));
    return xarLangCase(
      lang,
      (
        al_equal(hn, "f64-vec-from-list")
          ? ("[float(_x) for _x in " + xs + "]")
          : ("list(" + xs + ")")
      ),
      ((jsCtor === null) ? ("[..." + xs + "]") : (al_truthy(xarPjtrMStrIn(hn, "f64-vec-from-list", "u8-vec-from-list", "i32-vec-from-list")) ? (jsCtor + ".from(" + xs + ", Number)") : ("new " + jsCtor + "(" + xs + ")"))),
      (xarWrapRecv(xs) + ".clone()")
    );
  } else if ((al_truthy(xarPjtrMStrIn(hn, "i64-vec-sum", "f64-vec-sum", "f32-vec-sum", "i32-vec-sum", "u8-vec-sum")) &&
    (n === 1n))) {
    const v = xarRenderExpr(head(args), env, stbl, lang);
    return xarLangCase(
      lang,
      ("sum(" + v + ")"),
      (al_equal(hn, "i64-vec-sum") ? (xarWrapRecv(v) + ".reduce((a, b) => a + b, 0n)") : (al_truthy(xarStrEq2(hn, "i32-vec-sum", "u8-vec-sum")) ? (xarWrapRecv(v) + ".reduce((a, b) => a + BigInt(b), 0n)") : (xarWrapRecv(v) + ".reduce((a, b) => a + b, 0)"))),
      (al_equal(hn, "i64-vec-sum") ? (xarWrapRecv(v) + ".iter().copied().sum::<i64>()") : (al_equal(hn, "f64-vec-sum") ? (xarWrapRecv(v) + ".iter().copied().sum::<f64>()") : (al_equal(hn, "f32-vec-sum") ? (xarWrapRecv(v) + ".iter().copied().sum::<f32>()") : (xarWrapRecv(v) + ".iter().map(|&x| x as i64).sum::<i64>()"))))
    );
  } else if ((al_truthy(xarStrEq2(hn, "map-get", "get")) && (n === 2n))) {
    return xarT15PjtrRenderGet(args, env, stbl, lang);
  } else if ((al_truthy(xarStrEq2(hn, "map-get-or", "get-or")) && (n === 3n))) {
    return xarPjtrMCallList("al_map_get_or", args, env, stbl, lang);
  } else if ((al_equal(hn, "map-fold") && (n === 3n))) {
    return xarPjtrMCallList("al_map_fold", args, env, stbl, lang);
  } else if ((al_truthy(xarStrEq2(hn, "vec-get-or", "pvec-get-or")) && (n === 3n))) {
    return xarPjtrMCallList("al_vec_get_or", args, env, stbl, lang);
  } else if ((al_equal(hn, "list-head-or") && (n === 2n))) {
    return xarPjtrMCallList("al_list_head_or", args, env, stbl, lang);
  } else if ((al_truthy(xarStrEq2(hn, "map-put", "put")) && (n === 3n))) {
    return xarPjtrMCallList(xarEnvLookupStr("map-put", env, lang), args, env, stbl, lang);
  } else if ((al_truthy(xarStrEq2(hn, "map-del", "del")) && (n === 2n))) {
    return xarPjtrMCallList(xarEnvLookupStr("map-del", env, lang), args, env, stbl, lang);
  } else if ((al_truthy(xarPjtrMStrIn(hn, "slice", "substring", "sub")) && (n === 3n))) {
    const s = xarWrapRecv(xarRenderExpr(head(args), env, stbl, lang));
    const i = xarRenderExpr(head(tail(args)), env, stbl, lang);
    const j = xarRenderExpr(head(tail(tail(args))), env, stbl, lang);
    if (al_equal(lang, "rust")) {
      return ("(&" + s + "[" + i + ".." + j + "] /* approximate: byte-string sub, panics off a UTF-8 boundary */)");
    } else {
      return ("al_sub(" + s + ", " + i + ", " + j + ")");
    }
  } else if ((al_truthy(xarStrEq2(hn, "char-code-at", "byte")) && (n === 2n))) {
    return ("al_at(" + xarRenderExpr(head(args), env, stbl, lang) + ", " + xarRenderExpr(head(tail(args)), env, stbl, lang) + ")");
  } else if ((al_truthy(xarPjtrMStrIn(hn, "string-length", "vec-len", "map-len", "length", "slice-len", "i64-vec-len", "f64-vec-len", "f32-vec-len", "i32-vec-len", "u8-vec-len", "len")) &&
    (n === 1n))) {
    const x = xarRenderExpr(head(args), env, stbl, lang);
    if (al_equal(lang, "rust")) {
      return (xarWrapRecv(x) + ".len()");
    } else {
      return ("al_len(" + x + ")");
    }
  } else if (al_truthy(xarStrEq2(hn, "string-append", "cat"))) {
    const vals = xarRenderExprList(args, env, stbl, lang, null);
    if (al_equal(lang, "rust")) {
      return ("concat(" + stringJoin(vals, ", ") + ")");
    } else if ((vals === null)) {
      return "\"\"";
    } else if ((tail(vals) === null)) {
      return head(vals);
    } else {
      return ("(" + stringJoin(vals, " + ") + ")");
    }
  } else if ((al_equal(hn, "str") && (n === 1n))) {
    const x = xarRenderExpr(head(args), env, stbl, lang);
    return xarLangCase(lang, ("str(" + x + ")"), ("al_str(" + x + ")"), (xarWrapRecv(x) + ".to_string()"));
  } else if ((al_truthy(xarStrEq2(hn, "string-to-symbol", "sym")) && (n === 1n))) {
    return (xarEnvLookupStr("string-to-symbol", env, lang) + "(" + xarRenderExpr(head(args), env, stbl, lang) + ")");
  } else if ((al_equal(hn, "int") && (n === 1n))) {
    const x = xarRenderExpr(head(args), env, stbl, lang);
    if (al_equal(lang, "rust")) {
      return ("(" + xarWrapRecv(x) + " as i64)");
    } else {
      return ("al_int(" + x + ")");
    }
  } else {
    return xarRenderCompoundCall(expr, hd, hn, args, n, env, stbl, lang);
  }
}

/** Render compound and constructor calls before falling back to the scoped function. */
// local
function xarRenderCompoundCall(expr: unknown, hd: unknown, hn: string, args: unknown, n: bigint, env: unknown, stbl: unknown, lang: string): string {
  if ((al_truthy(xarStrEq2(hn, "car", "cdr")) && (n === 1n))) {
    return xarT15PjtrRenderCarcdr(hn, head(args), env, stbl, lang);
  } else if ((al_equal(hn, "cadr") && (n === 1n))) {
    return ("head(tail(" + xarRenderExpr(head(args), env, stbl, lang) + "))");
  } else if ((al_equal(hn, "cddr") && (n === 1n))) {
    return ("tail(tail(" + xarRenderExpr(head(args), env, stbl, lang) + "))");
  } else if ((al_equal(hn, "list") && (n === 0n))) {
    return xarLitNil(lang);
  } else if (al_truthy(xarStrEq2(hn, "list", "vec"))) {
    return xarFmtDelim(
      (al_equal(lang, "rust") ? "vec![" : "["),
      "]",
      xarRenderExprList(args, env, stbl, lang, null),
      xarLangUnit(lang),
      null,
      100n
    );
  } else if ((al_equal(hn, "make-map") && (n === 0n))) {
    return xarLangCase(lang, "{}", "new Map()", "Map::new()");
  } else if (al_equal(hn, "map")) {
    return xarRenderMapExpr(args, env, stbl, lang);
  } else if ((al_equal(hn, "funcall") && (n >= 1n))) {
    const f = xarWrapRecv(xarRenderExpr(head(args), env, stbl, lang));
    const vals0 = xarRenderExprList(tail(args), env, stbl, lang, null);
    const restVals = (al_equal(lang, "rust") ? xarRustPackArgs(vals0, xarLamvarCallK(head(args), stbl)) : vals0);
    return (f + "(" + stringJoin(restVals, ", ") + ")");
  } else if ((al_equal(hn, "apply") && (n === 2n))) {
    const f = xarWrapRecv(xarRenderExpr(head(args), env, stbl, lang));
    const a = xarRenderExpr(head(tail(args)), env, stbl, lang);
    return xarLangCase(
      lang,
      (f + "(*" + xarWrapRecv(a) + ")"),
      (f + "(..." + xarWrapRecv(a) + ")"),
      ("apply(" + f + ", " + a + ")")
    );
  } else if (al_equal(hn, "values")) {
    const vals = xarRenderExprList(args, env, stbl, lang, null);
    if ((xarProperListLen(vals) === 1n)) {
      return head(vals);
    } else if (al_truthy(xarStrEq2(lang, "js", "ts"))) {
      return ("[" + stringJoin(vals, ", ") + "]");
    } else {
      return ("(" + stringJoin(vals, ", ") + ")");
    }
  } else if ((al_truthy(xarPjtrMStrIn(hn, "let", "par-let", "let*", "mv-let", "bind", "progn", "with-arena", "cond", "case", "match", "recv-match", "lambda", "error", "catch-return", "return-val")) ||
    al_truthy(xarMonadicFormP(expr)))) {
    return xarRenderCompoundExpr(expr, env, stbl, lang);
  } else if (al_truthy(xarPjtrMStrIn(hn, "mmap-file", "f64-vec-axpy", "f64-vec-set", "f32-vec-set", "f32-vec-dot", "f32-vec-add", "f32-vec-scale", "i32-vec-set", "i32-vec-add", "i32-vec-dot", "u8-vec-set", "u8-vec-find", "xa-jit-sandbox-stats", "xa-jit-sandbox-isolated", "unix-listen", "unix-accept", "unix-connect", "unix-read-line", "unix-write", "unix-close"))) {
    return xarPjtrMCallList(xarEnvLookupStr(hn, env, lang), args, env, stbl, lang);
  } else if (al_truthy(xarT21aCallP(hn, env, stbl))) {
    return xarT21aPjtrCall(hn, args, env, stbl, lang);
  } else if (al_truthy(xarAdtCtorHeadP(hn, env, stbl))) {
    const [adtKey, baseKey, vmem, tmod] = xarResolveAdtVar(hn, env, stbl);
    const kw = xarEnvKw(env);
    const vname = xarLookupPascalIn(hn, env, stbl, kw, lang);
    const enumRaw = (stbl.get(adtKey) ?? null);
    const enumKey = ((tmod === null) ? enumRaw : (tmod + "/" + enumRaw));
    const ctor = (
      al_equal(lang, "rust")
        ? (xarLookupPascalIn(enumKey, env, stbl, kw, lang) + "::" + vname)
        : vname
    );
    const vals0 = xarRenderExprList(args, env, stbl, lang, null);
    const vals = (
      al_equal(lang, "rust")
        ? xarWrapRustBoxArgs(vals0, (stbl.get(("__adt_self_" + baseKey)) ?? null), null)
        : vals0
    );
    if ((al_equal(lang, "rust") && (vals === null))) {
      return ctor;
    } else {
      return xarFmtDelim((ctor + "("), ")", vals, xarLangUnit(lang), null, 100n);
    }
  } else {
    const rawHd = al_str(hd);
    const btv = (al_equal(lang, "rust") ? xarRustCallBoundTvIn(rawHd, args, env, stbl) : null);
    const fn = (
      (!(btv === null))
        ? (btv + "::" + xarSanitizeIdent(xarKeyBase(rawHd), "rust", xarEnvKw(env)))
        : xarEnvLookupInOpt(rawHd, env, stbl, lang, null)
    );
    const vals0 = xarRenderExprList(args, env, stbl, lang, null);
    const vals1 = (
      al_equal(lang, "rust")
        ? (() => {
          const vp = xarRustPackArgs(vals0, xarVarfnCallK(rawHd, env, stbl, lang));
          const bslots = xarT21RustBorSlots(rawHd, env, stbl);
          if ((bslots === null)) {
            return vp;
          } else {
            return xarT21RustBorCallArgs(args, vp, bslots, stbl, null);
          }
        })()
        : vals0
    );
    const vals = ((!(btv === null)) ? xarT18bRustBoundArgs(rawHd, xarRustCloneBoundArgsTyped(args, vals1, stbl, null), env, stbl) : ((al_equal(lang, "rust") &&
      (!(stbl === null)) &&
      ((xarEnvRmap(env).get(rawHd) ?? null) === null) &&
      ((stbl.has("__has_traits") &&
          al_truthy((() => {
            const [tl, mlow] = xarMethodTraitIn(rawHd, env, stbl);
            return ((!(tl === null)) ? xarTraitOwnsMethodP(tl, mlow, stbl) : null);
          })())) ||
        al_truthy(xarT15PjtrRustWhereFnP(rawHd, env, stbl)))) ? xarRustCoerceTraitStrArgs(args, vals1, stbl, null) : vals1));
    return xarFmtDelim((fn + "("), ")", vals, xarLangUnit(lang), null, 100n);
  }
}

/** Resolve local call shadowing, syntax and operators before dispatching other shared-backend calls. */
export function xarRenderBuiltinExpr(expr: unknown, env: unknown, stbl: unknown, lang: unknown): unknown {
  const hd = head(expr);
  const args = tail(expr);
  const hn = al_str(hd);
  const n = xarProperListLen(args);
  if (al_equal(hn, "__xar_t15_call")) {
    return xarT15PjtrCall(args, env, stbl, lang);
  } else if ((al_equal(lang, "rust") && al_equal(hn, "__xar_t15_clone"))) {
    return (xarRenderExpr(head(args), env, stbl, lang) + ".clone()");
  } else if (al_equal(hn, "__xar_t15_generic")) {
    return xarT15PjtrGeneric(args, env, stbl, lang);
  } else if (al_equal(hn, "__xar_t18b_dyn_pack")) {
    return xarT18bPjtrDynPack(args, env, stbl, lang);
  } else if (al_equal(hn, "__xar_t18b_dyn_call")) {
    return xarT18bPjtrDynCall(args, env, stbl, lang);
  } else if (al_equal(hn, "__xar_t21_vecop")) {
    return xarT21RenderPjtr(args, env, stbl, lang);
  } else if (((!al_truthy(xarSpecialHeadP(hn))) && (!((xarEnvRmap(env).get(hn) ?? null) === null)))) {
    const vals0 = xarRenderExprList(args, env, stbl, lang, null);
    const vals1 = (
      al_equal(lang, "rust")
        ? (() => {
          const vp = xarRustPackArgs(vals0, xarVarfnCallK(hn, env, stbl, lang));
          const bslots = xarT21RustBorSlots(hn, env, stbl);
          if ((bslots === null)) {
            return vp;
          } else {
            return xarT21RustBorCallArgs(args, vp, bslots, stbl, null);
          }
        })()
        : vals0
    );
    const vals = (
      (al_equal(lang, "rust") && al_truthy(xarT15PjtrRustWhereFnP(hn, env, stbl)))
        ? xarRustCoerceTraitStrArgs(args, vals1, stbl, null)
        : vals1
    );
    const fn = xarEnvLookupInOpt(hn, env, stbl, lang, null);
    return (fn + "(" + stringJoin(vals, ", ") + ")");
  } else if (al_truthy(xarFpxBuiltinP(hn))) {
    return xarPjtrMCallList(xarFpxHelper(hn, n, lang), args, env, stbl, lang);
  } else if (al_equal(hn, "quote")) {
    if (pairp(args)) {
      return xarRenderQuote(head(args), lang);
    } else {
      return xarLitNil(lang);
    }
  } else if (al_equal(hn, "quasiquote")) {
    if (pairp(args)) {
      return xarRenderQq(head(args), env, stbl, lang, 1n);
    } else {
      return xarLitNil(lang);
    }
  } else if ((al_equal(hn, "unquote") && (n === 1n))) {
    return ("unquote(" + xarRenderExpr(head(args), env, stbl, lang) + ")");
  } else if ((al_equal(hn, "unquote-splicing") && (n === 1n))) {
    return ("unquote_splicing(" + xarRenderExpr(head(args), env, stbl, lang) + ")");
  } else if (al_equal(hn, "->>")) {
    return xarRenderExpr(xarDesugarThread(args, env), env, stbl, lang);
  } else if (al_equal(hn, "__xa_vec_lit")) {
    const [cnt, inner] = xarPeelSingletonVec(expr, 0n);
    if ((cnt >= 2n)) {
      return xarRepeatWrap(
        (al_equal(lang, "rust") ? "vec![" : "["),
        "]",
        cnt,
        xarRenderExpr(inner, env, stbl, lang)
      );
    } else {
      const innerS = stringJoin(xarRenderExprList(args, env, stbl, lang, null), ", ");
      if (al_equal(lang, "rust")) {
        return ("vec![" + innerS + "]");
      } else {
        return ("[" + innerS + "]");
      }
    }
  } else if ((al_equal(hn, "cons") && (n === 2n) && ((xarEnvRmap(env).get("cons") ?? null) === null))) {
    const [cnt, hs, tail_2] = xarPeelConsChain(expr, env, null, 0n);
    if ((cnt >= 16n)) {
      return xarWrapConsChain(
        "cons(",
        ", ",
        ")",
        xarRenderExprList(hs, env, stbl, lang, null),
        xarRenderExpr(tail_2, env, stbl, lang)
      );
    } else {
      return xarRenderPrimitiveCall(expr, hd, hn, args, n, env, stbl, lang);
    }
  } else if (al_truthy(xarStrEq2(hn, "and", "or"))) {
    return xarRenderAndor(hn, args, env, stbl, lang);
  } else if ((al_equal(hn, "eq") && (n === 2n))) {
    return xarPjtrMCallList("al_eq", args, env, stbl, lang);
  } else if ((al_equal(hn, "equal") &&
    (n === 2n) &&
    (al_equal(lang, "py") || al_truthy(xarStrEq2(lang, "js", "ts"))))) {
    return xarPjtrMCallList("al_equal", args, env, stbl, lang);
  } else if ((al_equal(hn, "f64/") && al_equal(lang, "py") && (n >= 2n))) {
    const vals = xarPyFloatVals(args, xarRenderExprList(args, env, stbl, lang, null), null);
    return xarRenderHelperFold("al_div", tail(vals), head(vals));
  } else if ((al_equal(hn, "/") && (n >= 2n))) {
    const vals = xarRenderExprList(args, env, stbl, lang, null);
    return xarRenderHelperFold("al_div", tail(vals), head(vals));
  } else if ((al_equal(hn, "fx/") && (n >= 2n) && (!(al_equal(lang, "py"))))) {
    const vals = xarRenderExprList(args, env, stbl, lang, null);
    return xarFxWrap(xarRenderHelperFold("al_div", tail(vals), head(vals)));
  } else if ((al_truthy(xarStrEq2(hn, "mod", "fxmod")) && (n >= 2n) && (!(al_equal(lang, "py"))))) {
    const vals = xarRenderExprList(args, env, stbl, lang, null);
    return xarRenderHelperFold("al_mod", tail(vals), head(vals));
  } else if (al_truthy(xarRawBoolCallP(hn, n))) {
    return xarWrapAlBool(xarRenderRawBoolCall(hn, args, n, env, stbl, lang), lang);
  } else if (al_truthy(xarInfixOp(hn, lang))) {
    return xarRenderInfix(hn, args, env, stbl, lang);
  } else if ((al_equal(hn, "if") && (n >= 2n))) {
    return xarRenderIfExprChain(args, env, stbl, lang, null);
  } else {
    return xarRenderPrimitiveCall(expr, hd, hn, args, n, env, stbl, lang);
  }
}

/** Tail-recursively peel an expression-position `if`-`else` chain into O(N)-assembled conditional frames. */
// local
function xarRenderIfExprChain(args: unknown, env: unknown, stbl: unknown, lang: unknown, frames: unknown): string {
  const fc = xarRenderCond(head(args), env, stbl, lang);
  const thn = xarRenderExpr(head(tail(args)), env, stbl, lang);
  const hasEls = pairp(tail(tail(args)));
  const elsE = (al_truthy(hasEls) ? head(tail(tail(args))) : null);
  const frames1 = cons([sym("or-cond"), fc, thn], frames);
  if ((al_truthy(hasEls) &&
    pairp(elsE) &&
    symbolp(head(elsE)) &&
    al_equal(al_str(head(elsE)), "if") &&
    ((xarEnvRmap(env).get("if") ?? null) === null) &&
    (xarProperListLen(tail(elsE)) >= 2n))) {
    return xarRenderIfExprChain(tail(elsE), env, stbl, lang, frames1);
  } else {
    return xarAndorChain(
      frames1,
      (al_truthy(hasEls) ? xarRenderExpr(elsE, env, stbl, lang) : xarLitNil(lang)),
      lang
    );
  }
}

/**
 * Resolve a call head to the fixed leading parameter count of a variadic `&rest` function in scope
 * (qualified, module-local, unqualified import, or top level), or -1 when the callee is not variadic.
 */
export function xarVarfnFixedK(hn: unknown, env: unknown, stbl: unknown): unknown {
  if (((stbl === null) || (!stringp(hn)))) {
    return -1n;
  } else {
    const n = al_len(hn);
    const sl = (
      (al_equal(hn, "/") || al_equal(hn, "fx/") || al_equal(hn, "f64/"))
        ? -1n
        : xarLastSlashLoop(hn, 0n, n, -1n)
    );
    if (((sl > 0n) && (al_wrap((sl + 1n)) < n))) {
      const pfx = stringDowncase(al_sub(hn, 0n, sl));
      const meml = stringDowncase(al_sub(hn, al_wrap((sl + 1n)), n));
      const al = ((env === null) ? null : xarEnvAliases(env));
      const tm = ((al === null) ? pfx : al_map_get_or(al, pfx, pfx));
      const hit = (stbl.get(("__varfn_" + tm + "/" + meml)) ?? null);
      if ((hit === null)) {
        return -1n;
      } else {
        return hit;
      }
    } else {
      const low = stringDowncase(hn);
      const cm = ((env === null) ? null : xarEnvCurmod(env));
      const hitCm = ((cm === null) ? null : (stbl.get(("__varfn_" + cm + "/" + low)) ?? null));
      if ((!(hitCm === null))) {
        return hitCm;
      } else {
        const uq = ((env === null) ? null : xarEnvUnqual(env));
        const tm = ((uq === null) ? null : (uq.get(low) ?? null));
        const hitUq = ((tm === null) ? null : (stbl.get(("__varfn_" + tm + "/" + low)) ?? null));
        const hit = ((hitUq === null) ? (stbl.get(("__varfn_" + low)) ?? null) : hitUq);
        if ((hit === null)) {
          return -1n;
        } else {
          return hit;
        }
      }
    }
  }
}

/**
 * Split rendered Rust call arguments into `k` fixed leading arguments plus one `vec![...]` tail, so a
 * call to a variadic `&rest` function matches the `xs: Vec<T>` parameter Rust renders for it.
 */
export function xarRustPackArgsLoop(vals: unknown, k: unknown, acc: unknown): unknown {
  if ((k <= 0n)) {
    return reverse(cons(("vec![" + stringJoin(vals, ", ") + "]"), acc));
  } else {
    return xarRustPackArgsLoop(tail(vals), al_wrap((k - 1n)), cons(head(vals), acc));
  }
}

/**
 * Pack a Rust call's variadic tail, leaving the arguments untouched for fixed-arity callees and for
 * calls that supply fewer arguments than the callee's fixed parameters.
 */
export function xarRustPackArgs(vals: unknown, k: unknown): unknown {
  if (((k < 0n) || (xarProperListLen(vals) < k))) {
    return vals;
  } else {
    return xarRustPackArgsLoop(vals, k, null);
  }
}

/**
 * Fixed parameter count of a variadic callee for a Rust call site, or -1 when the target is not a
 * variadic function or when a lexical binding shadows it (a shadowing binder renders under a
 * deduplicated name, so an unchanged spelling proves the call still reaches the global function).
 */
export function xarVarfnCallK(hn: unknown, env: unknown, stbl: unknown, lang: unknown): unknown {
  const k = xarVarfnFixedK(hn, env, stbl);
  if (((k < 0n) ||
    ((!(env === null)) &&
      al_truthy((() => {
        const u = xarEnvUsed(env);
        return (al_bool((!(u === null))) && al_bool(u.has(("__xar_loc_" + hn))));
      })())))) {
    return -1n;
  } else {
    return k;
  }
}

/**
 * Resolve a bare variant symbol against the enclosing module, unqualified imports, and top-level ADT
 * entries, returning nil keys when the symbol names no variant.
 */
export function xarResolveAdtVarBare(raw: unknown, env: unknown, stbl: unknown): unknown {
  const low = stringDowncase(raw);
  const cm = ((env === null) ? null : xarEnvCurmod(env));
  if (((!(cm === null)) && stbl.has(("__adt_" + cm + "/" + low)))) {
    const bk = (cm + "/" + low);
    return [("__adt_" + bk), bk, raw, cm];
  } else {
    const uq = ((env === null) ? null : xarEnvUnqual(env));
    const tm = ((uq === null) ? null : (uq.get(low) ?? null));
    if (((!(tm === null)) && stbl.has(("__adt_" + tm + "/" + low)))) {
      const bk = (tm + "/" + low);
      return [("__adt_" + bk), bk, raw, tm];
    } else {
      const ak = ("__adt_" + low);
      if (stbl.has(ak)) {
        return [ak, low, raw, null];
      } else {
        return [null, null, raw, null];
      }
    }
  }
}

/**
 * Decide whether a slash-bearing variant symbol is a real `module/variant` reference, so a top-level
 * variant whose own name contains a slash (`|V/a|`) is never split at that slash.
 */
export function xarAdtVarQualP(raw: unknown, tm: unknown, meml: unknown, stbl: unknown): unknown {
  if (al_truthy(xarModHasTypeP(tm, meml, stbl))) {
    return true;
  } else {
    return al_bool((!(al_truthy(xarTopTypeP(raw, stbl)))));
  }
}

/**
 * Resolve a variant constructor symbol across qualified, module-local, imported, and top-level ADT
 * entries in the symbol table.
 */
export function xarResolveAdtVar(raw: unknown, env: unknown, stbl: unknown): unknown {
  if (((stbl === null) || stbl.has("__no_adt") || (!stringp(raw)))) {
    return [null, null, raw, null];
  } else {
    const n = al_len(raw);
    const sl = (
      (al_equal(raw, "/") || al_equal(raw, "fx/") || al_equal(raw, "f64/"))
        ? -1n
        : xarLastSlashLoop(raw, 0n, n, -1n)
    );
    if (((sl > 0n) && (al_wrap((sl + 1n)) < n))) {
      const pfx = stringDowncase(al_sub(raw, 0n, sl));
      const mem = al_sub(raw, al_wrap((sl + 1n)), n);
      const meml = stringDowncase(mem);
      const al = ((env === null) ? null : xarEnvAliases(env));
      const tm = ((al === null) ? pfx : al_map_get_or(al, pfx, pfx));
      const bk = (tm + "/" + meml);
      const ak = ("__adt_" + bk);
      if ((stbl.has(ak) && al_truthy(xarAdtVarQualP(raw, tm, meml, stbl)))) {
        return [ak, bk, mem, tm];
      } else {
        return xarResolveAdtVarBare(raw, env, stbl);
      }
    } else {
      return xarResolveAdtVarBare(raw, env, stbl);
    }
  }
}

/** Test whether a call head resolves to a declared ADT variant constructor. */
export function xarAdtCtorHeadP(hn: unknown, env: unknown, stbl: unknown): unknown {
  const [ak, _bk, _m, _tm] = xarResolveAdtVar(hn, env, stbl);
  return al_bool((!(ak === null)));
}

/** Test whether a bare symbol resolves to a 0-field (unit) ADT variant in the active module scope. */
export function xarAdtZeroFieldInP(pat: unknown, env: unknown, stbl: unknown): unknown {
  if ((symbolp(pat) && (!(stbl === null)))) {
    const [ak, bk, _m, _tm] = xarResolveAdtVar(al_str(pat), env, stbl);
    return (al_bool((!(ak === null))) && al_bool(((stbl.get(bk) ?? null) === null)));
  } else {
    return null;
  }
}

/**
 * Resolve a struct or ADT variant name to its canonical symbol-table key across module aliases,
 * current module, and imports.
 */
export function xarStblResolveKey(hn: unknown, env: unknown, stbl: unknown): unknown {
  if ((stbl === null)) {
    return null;
  } else {
    const n = al_len(hn);
    const sl = (
      (al_equal(hn, "/") || al_equal(hn, "fx/") || al_equal(hn, "f64/"))
        ? -1n
        : xarLastSlashLoop(hn, 0n, n, -1n)
    );
    if (((sl > 0n) && (al_wrap((sl + 1n)) < n))) {
      const pfx = stringDowncase(al_sub(hn, 0n, sl));
      const meml = stringDowncase(al_sub(hn, al_wrap((sl + 1n)), n));
      const al = ((env === null) ? null : xarEnvAliases(env));
      const tm = ((al === null) ? pfx : al_map_get_or(al, pfx, pfx));
      const qk = (tm + "/" + meml);
      if (stbl.has(qk)) {
        return qk;
      } else {
        return null;
      }
    } else {
      const low = stringDowncase(hn);
      const cm = ((env === null) ? null : xarEnvCurmod(env));
      if (((!(cm === null)) && stbl.has((cm + "/" + low)))) {
        return (cm + "/" + low);
      } else {
        const uq = ((env === null) ? null : xarEnvUnqual(env));
        const tm = ((uq === null) ? null : (uq.get(low) ?? null));
        if (((!(tm === null)) && stbl.has((tm + "/" + low)))) {
          return (tm + "/" + low);
        } else if (stbl.has(hn)) {
          return hn;
        } else if (stbl.has(low)) {
          return low;
        } else {
          return null;
        }
      }
    }
  }
}

/** Return true if a struct or variant name is registered in the symbol table within the current scope. */
export function xarStblHasInP(hn: unknown, env: unknown, stbl: unknown): unknown {
  return al_bool((!(xarStblResolveKey(hn, env, stbl) === null)));
}

/** Fetch the ordered field-name list for a resolved struct or ADT variant from the symbol table. */
export function xarStblGetFieldsIn(hn: unknown, env: unknown, stbl: unknown): unknown {
  const k = xarStblResolveKey(hn, env, stbl);
  if ((k === null)) {
    return null;
  } else {
    return (stbl.get(k) ?? null);
  }
}

/** Fetch the ordered raw field-type list (`nil` entries for untyped fields) for a resolved struct or ADT variant. */
export function xarStblGetFieldTysIn(hn: unknown, env: unknown, stbl: unknown): unknown {
  const k = xarStblResolveKey(hn, env, stbl);
  if ((k === null)) {
    return null;
  } else {
    return (stbl.get(("__ftys_" + stringDowncase(k))) ?? null);
  }
}

/**
 * Top-level expression renderer handling literals, symbols, zero-field ADT constructors, vectors,
 * builtin forms, and indirect calls.
 */
export function xarRenderExpr(expr: unknown, env: unknown, stbl: unknown, lang: unknown): unknown {
  if (al_truthy(xarT18MarkerP(expr))) {
    return xarT18Expr(expr, env, stbl, lang);
  } else if ((expr === null)) {
    return xarLitNil(lang);
  } else if ((al_eq(expr, true) && ((xarEnvRmap(env).get("t") ?? null) === null))) {
    return xarLitTrue(lang);
  } else if (numberp(expr)) {
    return xarRenderIntLit(expr, lang);
  } else if (f64p(expr)) {
    return xarF64Lit(expr, lang);
  } else if (stringp(expr)) {
    return xarEscapeStr(expr);
  } else if (symbolp(expr)) {
    if ((((xarEnvRmap(env).get(al_str(expr)) ?? null) === null) &&
      al_truthy(xarAdtZeroFieldInP(expr, env, stbl)))) {
      const [ak, _bk, _m, tmod] = xarResolveAdtVar(al_str(expr), env, stbl);
      const kw = xarEnvKw(env);
      const vname = xarLookupPascalIn(al_str(expr), env, stbl, kw, lang);
      if (al_equal(lang, "rust")) {
        const enumRaw = (stbl.get(ak) ?? null);
        const enumKey = ((tmod === null) ? enumRaw : (tmod + "/" + enumRaw));
        return (xarLookupPascalIn(enumKey, env, stbl, kw, lang) + "::" + vname);
      } else {
        return (vname + "()");
      }
    } else {
      return xarEnvLookupIn(al_str(expr), env, stbl, lang);
    }
  } else if (vecp(expr)) {
    const [cnt, inner] = xarPeelSingletonVec(expr, 0n);
    if ((cnt >= 2n)) {
      return xarRepeatWrap(
        (al_equal(lang, "rust") ? "vec![" : "["),
        "]",
        cnt,
        xarRenderExpr(inner, env, stbl, lang)
      );
    } else {
      const vals = xarRenderExprList(xarVecToList(expr), env, stbl, lang, null);
      return xarFmtDelim((al_equal(lang, "rust") ? "vec![" : "["), "]", vals, xarLangUnit(lang), null, 100n);
    }
  } else if (pairp(expr)) {
    const hd = head(expr);
    if (symbolp(hd)) {
      return xarRenderBuiltinExpr(expr, env, stbl, lang);
    } else {
      const fn = xarWrapRecv(xarRenderExpr(hd, env, stbl, lang));
      const vals = xarRenderExprList(tail(expr), env, stbl, lang, null);
      return xarFmtDelim((fn + "("), ")", vals, xarLangUnit(lang), null, 100n);
    }
  } else {
    return xarLitNil(lang);
  }
}

/**
 * Expression-mode helper for (match ...) in Python
 * Compile an Alien match pattern into an inline Python boolean test expression for expression-mode
 * `(match ...)`.
 * Compile an Alien match pattern into a host boolean condition expression for Py, JS/TS, or Rust.
 */
// local
function xarPjtrMPatCondIn(pat: unknown, scrut: unknown, env: unknown, stbl: unknown, lang: unknown): unknown {
  const isPy = al_equal(lang, "py");
  const isRs = al_equal(lang, "rust");
  const tLit = (al_truthy(isPy) ? "True" : "true");
  const fLit = (al_truthy(isPy) ? "False" : "false");
  const eqOp = ((al_truthy(isPy) || al_truthy(isRs)) ? " == " : " === ");
  const nilChk = (al_truthy(isPy) ? ("(" + scrut + " is None)") : (al_truthy(isRs) ? (xarWrapRecv(scrut) + ".is_none()") : ("(" + scrut + " === null)")));
  const trueChk = (al_truthy(isPy) ? ("(" + scrut + " is True)") : (al_truthy(isRs) ? ("(" + scrut + " == true)") : ("(" + scrut + " === true)")));
  if ((pat === null)) {
    return nilChk;
  } else if (al_eq(pat, true)) {
    return trueChk;
  } else if ((numberp(pat) || f64p(pat))) {
    if (al_truthy(isPy)) {
      return ("al_equal(" + scrut + ", " + xarNumLit(pat, "py") + ")");
    } else {
      return ("(" + scrut + eqOp + xarNumLit(pat, lang) + ")");
    }
  } else if (stringp(pat)) {
    return ("(" + scrut + eqOp + xarEscapeStr(pat) + ")");
  } else if (symbolp(pat)) {
    const nm = al_str(pat);
    if (al_equal(nm, "nil")) {
      return nilChk;
    } else if (al_equal(nm, "t")) {
      return trueChk;
    } else if (al_truthy(xarAdtZeroFieldInP(pat, env, stbl))) {
      return xarPjtrMPatStructIn(nm, null, null, scrut, env, stbl, lang);
    } else {
      return tLit;
    }
  } else if ((!pairp(pat))) {
    return tLit;
  } else if ((symbolp(head(pat)) && al_eq(head(pat), sym("quote")))) {
    const qv = head(tail(pat));
    if (al_truthy(isPy)) {
      return ("al_equal(" + scrut + ", " + xarRenderQuote(qv, "py") + ")");
    } else if (((!al_truthy(isRs)) && (pairp(qv) || vecp(qv)))) {
      return ("(al_equal(" + scrut + ", " + xarRenderQuote(qv, lang) + ") === true)");
    } else {
      return ("(" + scrut + eqOp + xarRenderQuote(qv, lang) + ")");
    }
  } else if ((symbolp(head(pat)) && al_eq(head(pat), sym("__xa_vec_lit")))) {
    if (al_truthy(isPy)) {
      return ("al_equal(" + scrut + ", " + xarRenderQuote(pat, "py") + ")");
    } else if (al_truthy(isRs)) {
      return ("(" + scrut + " == " + xarRenderQuote(pat, "rust") + ")");
    } else {
      return ("(al_equal(" + scrut + ", " + xarRenderQuote(pat, lang) + ") === true)");
    }
  } else if (symbolp(head(pat))) {
    const hn = al_str(head(pat));
    const args = tail(pat);
    if (al_equal(hn, "or")) {
      return xarPjtrMPatOrIn(args, scrut, env, stbl, lang, null);
    } else if (al_equal(hn, "cons")) {
      if ((xarProperListLen(args) === 2n)) {
        return xarPjtrMPatPairIn(scrut, xarPjtrMPatCondIn(head(args), ("head(" + scrut + ")"), env, stbl, lang), xarPjtrMPatCondIn(head(tail(args)), ("tail(" + scrut + ")"), env, stbl, lang), lang);
      } else {
        return fLit;
      }
    } else if (al_equal(hn, "list")) {
      return xarPjtrMPatListIn(args, scrut, env, stbl, lang);
    } else if (al_equal(hn, "vec")) {
      return xarPjtrMPatVecIn(args, 0n, xarProperListLen(args), scrut, env, stbl, lang, null);
    } else if (al_truthy(xarStblHasInP(hn, env, stbl))) {
      return xarPjtrMPatStructIn(hn, xarStblGetFieldsIn(hn, env, stbl), args, scrut, env, stbl, lang);
    } else {
      return fLit;
    }
  } else {
    return fLit;
  }
}

/** Combine `is_pair`/`isPair` with head and tail sub-conditions for Py, JS/TS, or Rust. */
// local
function xarPjtrMPatPairIn(scrut: unknown, c0: unknown, c1: unknown, lang: unknown): unknown {
  return xarLangCase(
    lang,
    ("(is_pair(" + scrut + ") and " + c0 + " and " + c1 + ")"),
    ("(isPair(" + scrut + ") && " + c0 + " && " + c1 + ")"),
    xarRustAndParts(xarRustKeepNontrivial([("is_pair(" + scrut + ")"), c0, c1], null))
  );
}

/** Combine sub-pattern tests of an `(or ...)` pattern into a host disjunction. */
// local
function xarPjtrMPatOrIn(pats: unknown, scrut: unknown, env: unknown, stbl: unknown, lang: unknown, acc: unknown): unknown {
  if ((!pairp(pats))) {
    if ((acc === null)) {
      if (al_equal(lang, "py")) {
        return "False";
      } else {
        return "false";
      }
    } else {
      return ("(" + stringJoin(reverse(acc), (al_equal(lang, "py") ? " or " : " || ")) + ")");
    }
  } else {
    return xarPjtrMPatOrIn(tail(pats), scrut, env, stbl, lang, cons(xarPjtrMPatCondIn(head(pats), scrut, env, stbl, lang), acc));
  }
}

/** Compile a `(list ...)` pattern into nested pair checks terminated by nil check. */
// local
function xarPjtrMPatListIn(pats: unknown, scrut: unknown, env: unknown, stbl: unknown, lang: unknown): unknown {
  if ((!pairp(pats))) {
    return xarLangCase(
      lang,
      ("(" + scrut + " is None)"),
      ("(" + scrut + " === null)"),
      (xarWrapRecv(scrut) + ".is_none()")
    );
  } else {
    return xarPjtrMPatPairIn(scrut, xarPjtrMPatCondIn(head(pats), ("head(" + scrut + ")"), env, stbl, lang), xarPjtrMPatListIn(tail(pats), ("tail(" + scrut + ")"), env, stbl, lang), lang);
  }
}

/** Compile a `(vec ...)` pattern into a host vector/array type + length + per-index conjunction. */
// local
function xarPjtrMPatVecIn(pats: unknown, idx: unknown, n: unknown, scrut: unknown, env: unknown, stbl: unknown, lang: unknown, acc: unknown): unknown {
  if ((!pairp(pats))) {
    const hdr = xarLangCase(
      lang,
      ("isinstance(" + scrut + ", list) and len(" + scrut + ") == " + al_str(n)),
      ("Array.isArray(" + scrut + ") && " + scrut + ".length === " + al_str(n)),
      ("is_vec(" + scrut + ") && " + xarWrapRecv(scrut) + ".len() == " + al_str(n))
    );
    const rev = reverse(acc);
    const subs = (al_equal(lang, "rust") ? xarRustKeepNontrivial(rev, null) : rev);
    const sep = (al_equal(lang, "py") ? " and " : " && ");
    return ("(" + stringJoin(cons(hdr, subs), sep) + ")");
  } else {
    return xarPjtrMPatVecIn(tail(pats), al_wrap((idx + 1n)), n, scrut, env, stbl, lang, cons(xarPjtrMPatCondIn(head(pats), (scrut + "[" + al_str(idx) + "]"), env, stbl, lang), acc));
  }
}

/** Build field-access sub-conditions for every non-trivial field pattern of a struct or ADT match. */
// local
function xarPjtrMPatStructFieldsIn(fields: unknown, args: unknown, scrut: unknown, env: unknown, stbl: unknown, lang: unknown, acc: unknown): unknown {
  if (((!pairp(fields)) || (!pairp(args)))) {
    return reverse(acc);
  } else {
    const f = xarSanitizeIdent(al_str(head(fields)), lang, xarStblKw(stbl, lang));
    const sub = xarPjtrMPatCondIn(head(args), (scrut + "." + f), env, stbl, lang);
    const tLit = (al_equal(lang, "py") ? "True" : "true");
    return xarPjtrMPatStructFieldsIn(tail(fields), tail(args), scrut, env, stbl, lang, (al_equal(sub, tLit) ? acc : cons(sub, acc)));
  }
}

/** Compile a struct or ADT variant test with all non-trivial field sub-conditions. */
export function xarPjtrMPatStructIn(hn: unknown, fields: unknown, args: unknown, scrut: unknown, env: unknown, stbl: unknown, lang: unknown): unknown {
  const kw = xarStblKw(stbl, lang);
  const hdr = xarLangCase(
    lang,
    ("isinstance(" + scrut + ", " + xarLookupPascalIn(hn, env, stbl, kw, "py") + ")"),
    (() => {
      const [adtKey, _bk, vmem, tmod] = xarResolveAdtVar(hn, env, stbl);
      if ((!(adtKey === null))) {
        const tlow = (stbl.get(adtKey) ?? null);
        const dkey = ((tmod === null) ? tlow : (tmod + "/" + tlow));
        const dt = (stbl.get(("__adt_dtag_" + dkey)) ?? null);
        const dtag = ((dt === null) ? "tag" : dt);
        const tagS = (
          al_equal(lang, "ts")
            ? (() => {
              const qlow = ((tmod === null) ? stringDowncase(vmem) : (tmod + "/" + stringDowncase(vmem)));
              const hit = ((stbl === null) ? null : (stbl.get(("__pascal_" + qlow)) ?? null));
              const base = ((hit === null) ? xarPascalLoop(vmem, 0n, al_len(vmem), true, null) : hit);
              return xarFixIdentHead(base, kw);
            })()
            : xarLookupPascalIn(hn, env, stbl, kw, lang)
        );
        return ("(" + scrut + " !== null && typeof " + scrut + " === \"object\" && " + scrut + "." + dtag + " === " + xarEscapeStr(tagS) + ")");
      } else {
        return ("isStruct(" + scrut + ", " + xarEscapeStr(xarLookupPascalIn(hn, env, stbl, kw, lang)) + ")");
      }
    })(),
    (() => {
      const [adtKey, _bk, _m, tmod] = xarResolveAdtVar(hn, env, stbl);
      if ((!(adtKey === null))) {
        const enumRaw = (stbl.get(adtKey) ?? null);
        const enumKey = ((tmod === null) ? enumRaw : (tmod + "/" + enumRaw));
        const vname = xarLookupPascalIn(hn, env, stbl, kw, "rust");
        const ename = xarLookupPascalIn(enumKey, env, stbl, kw, "rust");
        if ((fields === null)) {
          return ("matches!(" + scrut + ", " + ename + "::" + vname + ")");
        } else {
          return ("matches!(" + scrut + ", " + ename + "::" + vname + "(..))");
        }
      } else {
        return ("is_struct(" + scrut + ", " + xarEscapeStr(xarLookupPascalIn(hn, env, stbl, kw, "rust")) + ")");
      }
    })()
  );
  const subs = xarPjtrMPatStructFieldsIn(fields, args, scrut, env, stbl, lang, null);
  const sep = (al_equal(lang, "py") ? " and " : " && ");
  if ((subs === null)) {
    return hdr;
  } else {
    return ("(" + stringJoin(cons(hdr, subs), sep) + ")");
  }
}

/** Compile an Alien match pattern into a Python boolean condition expression. */
export function xarPatExprCondIn(pat: unknown, scrut: unknown, env: unknown, stbl: unknown): unknown {
  return xarPjtrMPatCondIn(pat, scrut, env, stbl, "py");
}

/**
 * Extract `(var-sym . access-expr)` bindings from a pattern for expression-mode `match` or `if`-chain
 * lowering.
 */
export function xarPatCollectBindsIn(pat: unknown, access: unknown, env: unknown, stbl: unknown, lang: unknown, acc: unknown): unknown {
  if (((pat === null) || al_eq(pat, true) || numberp(pat) || f64p(pat) || stringp(pat))) {
    return acc;
  } else if (symbolp(pat)) {
    const nm = al_str(pat);
    if ((al_equal(nm, "_") ||
      al_equal(nm, "nil") ||
      al_equal(nm, "t") ||
      al_truthy(xarAdtZeroFieldInP(pat, env, stbl)))) {
      return acc;
    } else {
      return cons(cons(pat, access), acc);
    }
  } else if ((!pairp(pat))) {
    return acc;
  } else if ((symbolp(head(pat)) &&
    (al_eq(head(pat), sym("quote")) ||
      al_eq(head(pat), sym("__xa_vec_lit")) ||
      al_eq(head(pat), sym("or"))))) {
    return acc;
  } else if (symbolp(head(pat))) {
    const hn = al_str(head(pat));
    const args = tail(pat);
    if ((al_equal(hn, "cons") && (xarProperListLen(args) === 2n))) {
      const hacc = ("head(" + access + ")");
      const tacc = ("tail(" + access + ")");
      return xarPatCollectBindsIn(head(tail(args)), tacc, env, stbl, lang, xarPatCollectBindsIn(head(args), hacc, env, stbl, lang, acc));
    } else if (al_equal(hn, "list")) {
      return xarPatCollectListBindsIn(args, access, env, stbl, lang, acc);
    } else if (al_equal(hn, "vec")) {
      return xarPatCollectVecBindsIn(args, 0n, access, env, stbl, lang, acc);
    } else if (al_truthy(xarStblHasInP(hn, env, stbl))) {
      return xarPatCollectStructBindsIn(xarStblGetFieldsIn(hn, env, stbl), args, access, env, stbl, lang, acc);
    } else {
      return acc;
    }
  } else {
    return acc;
  }
}

/**
 * Recursively collect variable bindings from each element of a `(list ...)` pattern via `head`/`tail`
 * chains.
 */
export function xarPatCollectListBindsIn(pats: unknown, access: unknown, env: unknown, stbl: unknown, lang: unknown, acc: unknown): unknown {
  if ((!pairp(pats))) {
    return acc;
  } else {
    return xarPatCollectListBindsIn(tail(pats), ("tail(" + access + ")"), env, stbl, lang, xarPatCollectBindsIn(head(pats), ("head(" + access + ")"), env, stbl, lang, acc));
  }
}

/** Recursively collect variable bindings from each indexed slot of a `(vec ...)` pattern. */
export function xarPatCollectVecBindsIn(pats: unknown, idx: unknown, access: unknown, env: unknown, stbl: unknown, lang: unknown, acc: unknown): unknown {
  if ((!pairp(pats))) {
    return acc;
  } else {
    return xarPatCollectVecBindsIn(tail(pats), al_wrap((idx + 1n)), access, env, stbl, lang, xarPatCollectBindsIn(head(pats), (access + "[" + al_str(idx) + "]"), env, stbl, lang, acc));
  }
}

/** Recursively collect variable bindings from each named field of a struct/variant pattern. */
export function xarPatCollectStructBindsIn(fields: unknown, args: unknown, access: unknown, env: unknown, stbl: unknown, lang: unknown, acc: unknown): unknown {
  if (((!pairp(fields)) || (!pairp(args)))) {
    return acc;
  } else {
    const f = xarSanitizeIdent(al_str(head(fields)), lang, xarStblKw(stbl, lang));
    const facc = (access + "." + f);
    return xarPatCollectStructBindsIn(tail(fields), tail(args), access, env, stbl, lang, xarPatCollectBindsIn(head(args), facc, env, stbl, lang, acc));
  }
}

/** Pattern variable set helpers (for `or`-pattern shared bindings & expansion) */
export function xarPatBindVarsIn(pat: unknown, env: unknown, stbl: unknown, acc: unknown): unknown {
  if (((pat === null) || al_eq(pat, true) || numberp(pat) || f64p(pat) || stringp(pat))) {
    return acc;
  } else if (symbolp(pat)) {
    const nm = al_str(pat);
    if ((al_equal(nm, "_") ||
      al_equal(nm, "nil") ||
      al_equal(nm, "t") ||
      al_truthy(xarAdtZeroFieldInP(pat, env, stbl)))) {
      return acc;
    } else {
      return mapPut(acc, nm, true);
    }
  } else if ((!pairp(pat))) {
    return acc;
  } else if ((symbolp(head(pat)) &&
    (al_eq(head(pat), sym("quote")) || al_eq(head(pat), sym("__xa_vec_lit"))))) {
    return acc;
  } else if (symbolp(head(pat))) {
    return xarPatsBindVarsIn(tail(pat), env, stbl, acc);
  } else {
    return acc;
  }
}

export function xarPatsBindVarsIn(ps: unknown, env: unknown, stbl: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return acc;
  } else {
    return xarPatsBindVarsIn(tail(ps), env, stbl, xarPatBindVarsIn(head(ps), env, stbl, acc));
  }
}

export function xarMapSameKeysLoop(ks: unknown, b: unknown): unknown {
  if ((ks === null)) {
    return true;
  } else if ((!b.has(head(ks)))) {
    return null;
  } else {
    return xarMapSameKeysLoop(tail(ks), b);
  }
}

export function xarMapSameKeysP(a: unknown, b: unknown): unknown {
  return ((al_len(a) === al_len(b)) ? xarMapSameKeysLoop(mapKeys(a), b) : null);
}

export function xarOrSameVarsLoop(ps: unknown, v0: unknown, env: unknown, stbl: unknown): unknown {
  if ((!pairp(ps))) {
    return al_bool((ps === null));
  } else if ((!(al_truthy(xarMapSameKeysP(v0, xarPatBindVarsIn(head(ps), env, stbl, new Map())))))) {
    return null;
  } else {
    return xarOrSameVarsLoop(tail(ps), v0, env, stbl);
  }
}

export function xarOrSameVarsInP(ps: unknown, env: unknown, stbl: unknown): unknown {
  if ((!pairp(ps))) {
    return null;
  } else {
    const v0 = xarPatBindVarsIn(head(ps), env, stbl, new Map());
    return xarOrSameVarsLoop(tail(ps), v0, env, stbl);
  }
}

export function xarSharedAddVars(ks: unknown, rmap: unknown, shared: unknown): unknown {
  if ((ks === null)) {
    return shared;
  } else {
    const k = head(ks);
    const v = (rmap.get(k) ?? null);
    return xarSharedAddVars(tail(ks), rmap, ((v === null) ? shared : mapPut(shared, k, v)));
  }
}

export function xarPatHasOrBindsInP(pat: unknown, env: unknown, stbl: unknown): unknown {
  if (((!pairp(pat)) || (!symbolp(head(pat))))) {
    return null;
  } else if ((al_eq(head(pat), sym("quote")) || al_eq(head(pat), sym("__xa_vec_lit")))) {
    return null;
  } else if (al_equal(al_str(head(pat)), "or")) {
    return al_bool((al_len(xarPatsBindVarsIn(tail(pat), env, stbl, new Map())) > 0n));
  } else {
    return xarPatsHasOrBindsInP(tail(pat), env, stbl);
  }
}

export function xarPatsHasOrBindsInP(ps: unknown, env: unknown, stbl: unknown): unknown {
  if ((!pairp(ps))) {
    return null;
  } else if (al_truthy(xarPatHasOrBindsInP(head(ps), env, stbl))) {
    return true;
  } else {
    return xarPatsHasOrBindsInP(tail(ps), env, stbl);
  }
}

export function xarPatCartPrependOne(h: unknown, tails: unknown, acc: unknown): unknown {
  if ((tails === null)) {
    return reverse(acc);
  } else {
    return xarPatCartPrependOne(h, tail(tails), cons(cons(h, head(tails)), acc));
  }
}

export function xarPatCartPrepend(heads: unknown, tails: unknown, acc: unknown): unknown {
  if ((heads === null)) {
    return acc;
  } else {
    return xarPatCartPrepend(tail(heads), tails, xarAppendFast(acc, xarPatCartPrependOne(head(heads), tails, null)));
  }
}

export function xarPatExpandArgs(args: unknown, env: unknown, stbl: unknown): unknown {
  if ((!pairp(args))) {
    return [null];
  } else {
    const hAlts = xarPatExpandOrsIn(head(args), env, stbl);
    const tAlts = xarPatExpandArgs(tail(args), env, stbl);
    return xarPatCartPrepend(hAlts, tAlts, null);
  }
}

export function xarPatWrapHead(hd: unknown, combos: unknown, acc: unknown): unknown {
  if ((combos === null)) {
    return reverse(acc);
  } else {
    return xarPatWrapHead(hd, tail(combos), cons(cons(hd, head(combos)), acc));
  }
}

export function xarPatExpandOrList(ps: unknown, env: unknown, stbl: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return acc;
  } else {
    return xarPatExpandOrList(tail(ps), env, stbl, xarAppendFast(acc, xarPatExpandOrsIn(head(ps), env, stbl)));
  }
}

export function xarPatExpandOrsIn(pat: unknown, env: unknown, stbl: unknown): unknown {
  if ((!(al_truthy(xarPatHasOrBindsInP(pat, env, stbl))))) {
    return [pat];
  } else if (al_equal(al_str(head(pat)), "or")) {
    return xarPatExpandOrList(tail(pat), env, stbl, null);
  } else {
    return xarPatWrapHead(head(pat), xarPatExpandArgs(tail(pat), env, stbl), null);
  }
}

export function xarOrPlainClauses(alts: unknown, body: unknown, rem: unknown): unknown {
  if ((alts === null)) {
    return rem;
  } else {
    return cons(cons(head(alts), body), xarOrPlainClauses(tail(alts), body, rem));
  }
}

export function xarNegateCondList(conds: unknown, lang: unknown, acc: unknown): unknown {
  if ((conds === null)) {
    return reverse(acc);
  } else {
    const c = head(conds);
    const nc = (al_equal(lang, "py") ? ("(not " + c + ")") : ("(!" + xarWrapRecv(c) + ")"));
    return xarNegateCondList(tail(conds), lang, cons(nc, acc));
  }
}

export function xarPrependPrevNegs(prevConds: unknown, condS: unknown, lang: unknown): unknown {
  if ((prevConds === null)) {
    return condS;
  } else {
    const negs = xarNegateCondList(reverse(prevConds), lang, null);
    const sep = (al_equal(lang, "py") ? " and " : " && ");
    return ("(" + stringJoin(xarAppendFast(negs, [condS]), sep) + ")");
  }
}

/**
 * Split a `match` clause into `(values pattern has-guard guard-expr body-forms)`, handling optional
 * `:when` guards.
 */
export function xarSplitMatchClause(cl: unknown): unknown {
  if ((pairp(cl) &&
    pairp(tail(cl)) &&
    pairp(tail(tail(cl))) &&
    symbolp(head(tail(cl))) &&
    al_equal(stringDowncase(al_str(head(tail(cl)))), ":when") &&
    pairp(tail(tail(tail(cl)))))) {
    return [head(cl), true, head(tail(tail(cl))), tail(tail(tail(cl)))];
  } else {
    return [(pairp(cl) ? head(cl) : sym("_")), null, null, (pairp(cl) ? tail(cl) : [null])];
  }
}

/**
 * Separate a `recv-match` clause list into pattern clauses plus an optional `(:after timeout ...)`
 * fallback.
 */
export function xarSplitRecvClauses(clauses: unknown, accP: unknown): unknown {
  if ((!pairp(clauses))) {
    return [reverse(accP), null, null, null];
  } else {
    const cl = head(clauses);
    if ((pairp(cl) &&
      pairp(head(cl)) &&
      symbolp(head(head(cl))) &&
      al_equal(stringDowncase(al_str(head(head(cl)))), ":after"))) {
      const a0 = head(cl);
      const toE = (pairp(tail(a0)) ? head(tail(a0)) : 0n);
      const abody = ((tail(cl) === null) ? [null] : tail(cl));
      return [reverse(accP), true, toE, abody];
    } else {
      return xarSplitRecvClauses(tail(clauses), cons(cl, accP));
    }
  }
}

export function xarPatIsAdtInP(pat: unknown, env: unknown, stbl: unknown): unknown {
  if ((pairp(pat) && symbolp(head(pat)) && al_equal(al_str(head(pat)), "or"))) {
    return xarPatsAnyAdtInP(tail(pat), env, stbl);
  } else if ((pairp(pat) && symbolp(head(pat)) && al_truthy(xarAdtCtorHeadP(al_str(head(pat)), env, stbl)))) {
    return true;
  } else if ((symbolp(pat) &&
    al_truthy((() => {
      const sn = stringDowncase(al_str(pat));
      return (
        (!(al_equal(sn, "_")))
          ? (
            (!(al_equal(sn, "else")))
              ? (
                (!(al_equal(sn, "t")))
                  ? ((!(al_equal(sn, "nil"))) ? xarAdtCtorHeadP(al_str(pat), env, stbl) : null)
                  : null
              )
              : null
          )
          : null
      );
    })()))) {
    return true;
  } else {
    return null;
  }
}

export function xarPatsAnyAdtInP(ps: unknown, env: unknown, stbl: unknown): unknown {
  if ((!pairp(ps))) {
    return null;
  } else if (al_truthy(xarPatIsAdtInP(head(ps), env, stbl))) {
    return true;
  } else {
    return xarPatsAnyAdtInP(tail(ps), env, stbl);
  }
}

/**
 * Detect whether any clause in a `match` discriminates on an ADT variant (so bare `t` acts as a
 * wildcard fallback rather than boolean true).
 */
export function xarMatchAdtInP(clauses: unknown, env: unknown, stbl: unknown): unknown {
  if (((!pairp(clauses)) || (stbl === null))) {
    return null;
  } else {
    const cl = head(clauses);
    if ((!pairp(cl))) {
      return xarMatchAdtInP(tail(clauses), env, stbl);
    } else if (al_truthy(xarPatIsAdtInP(head(cl), env, stbl))) {
      return true;
    } else {
      return xarMatchAdtInP(tail(clauses), env, stbl);
    }
  }
}

export function xarPyWrapPatGuard(bnds: unknown, guard: unknown, env: unknown, stbl: unknown): unknown {
  if ((bnds === null)) {
    return xarRenderCond(guard, env, stbl, "py");
  } else {
    const [ps, as, env2] = xarPyPatBindsPrep(bnds, env, null, null);
    const gstr = xarRenderCond(guard, env2, stbl, "py");
    return ("(lambda " + stringJoin(ps, ", ") + ": " + gstr + ")(" + stringJoin(as, ", ") + ")");
  }
}

export function xarPyMatchExprOrAlts(mv: unknown, alts: unknown, guard: unknown, body: unknown, rem: unknown, env: unknown, stbl: unknown, isAdt: unknown, prevConds: unknown): unknown {
  if ((alts === null)) {
    return xarPyMatchExprLoop(mv, rem, env, stbl, isAdt);
  } else {
    const pat = head(alts);
    const isWild = (al_eq(pat, sym("_")) ? true : (al_truthy(isAdt) ? al_eq(pat, true) : null));
    const condS = (al_truthy(isWild) ? "True" : xarPatExprCondIn(pat, mv, env, stbl));
    const bnds = (al_truthy(isWild) ? null : reverse(xarPatCollectBindsIn(pat, mv, env, stbl, "py", null)));
    const bExpr = xarPyWrapPatBinds(bnds, body, env, stbl);
    const gExpr = xarPyWrapPatGuard(bnds, guard, env, stbl);
    const c1 = (al_equal(condS, "True") ? gExpr : ("(" + condS + " and " + gExpr + ")"));
    const fullCond = xarPrependPrevNegs(prevConds, c1, "py");
    return ("(" + bExpr + " if " + fullCond + " else " + xarPyMatchExprOrAlts(mv, tail(alts), guard, body, rem, env, stbl, isAdt, cons(condS, prevConds)) + ")");
  }
}

/** Tail-recursively lower expression-position `(match ...)` in Python into O(N)-assembled conditional frames. */
// local
function xarPyMatchExprTail(mv: unknown, clauses: unknown, env: unknown, stbl: unknown, isAdt: unknown, frames: unknown): string {
  if ((!pairp(clauses))) {
    return xarAndorChain(frames, "None", "py");
  } else {
    const cl = head(clauses);
    const rem = tail(clauses);
    if ((!pairp(cl))) {
      return xarPyMatchExprTail(mv, rem, env, stbl, isAdt, frames);
    } else {
      const [pat, hasG, guard, rawBody] = xarSplitMatchClause(cl);
      const body = ((rawBody === null) ? [null] : rawBody);
      if (al_truthy(xarPatHasOrBindsInP(pat, env, stbl))) {
        const alts = xarPatExpandOrsIn(pat, env, stbl);
        if (al_truthy(hasG)) {
          return xarAndorChain(
            frames,
            xarPyMatchExprOrAlts(mv, alts, guard, body, rem, env, stbl, isAdt, null),
            "py"
          );
        } else {
          return xarPyMatchExprTail(mv, xarOrPlainClauses(alts, body, rem), env, stbl, isAdt, frames);
        }
      } else {
        const isWild = (al_eq(pat, sym("_")) ? true : (al_truthy(isAdt) ? al_eq(pat, true) : null));
        const condS = (al_truthy(isWild) ? "True" : xarPatExprCondIn(pat, mv, env, stbl));
        const bnds = (al_truthy(isWild) ? null : reverse(xarPatCollectBindsIn(pat, mv, env, stbl, "py", null)));
        const bExpr = xarPyWrapPatBinds(bnds, body, env, stbl);
        const gExpr = (al_truthy(hasG) ? xarPyWrapPatGuard(bnds, guard, env, stbl) : null);
        const fullCond = ((!al_truthy(hasG)) ? condS : (al_equal(condS, "True") ? gExpr : ("(" + condS + " and " + gExpr + ")")));
        if (((!al_truthy(hasG)) && al_equal(condS, "True"))) {
          return xarAndorChain(frames, bExpr, "py");
        } else {
          return xarPyMatchExprTail(mv, rem, env, stbl, isAdt, cons([sym("or-cond"), fullCond, bExpr], frames));
        }
      }
    }
  }
}

/**
 * Lower expression-position `(match ...)` in Python into nested ternary expressions with optional
 * `:when` guards and pattern bindings.
 */
export function xarPyMatchExprLoop(mv: unknown, clauses: unknown, env: unknown, stbl: unknown, isAdt: unknown): unknown {
  return xarPyMatchExprTail(mv, clauses, env, stbl, isAdt, null);
}

/**
 * Lower expression-position `(recv-match ...)` in Python using `recv()` or `recv_timeout(...)` with
 * an `:after` timeout branch.
 */
export function xarPyRecvMatchExpr(args: unknown, env: unknown, stbl: unknown): unknown {
  const [pcls, hasAfter, toE, abody] = xarSplitRecvClauses(args, null);
  const isAdt = xarMatchAdtInP(pcls, env, stbl);
  if ((!al_truthy(hasAfter))) {
    const [mv, env2] = xarEnvAlloc(sym("__xar_m"), env, "py", true);
    const bodyS = xarPyMatchExprLoop(mv, pcls, env2, stbl, isAdt);
    return xarPyFmtIifeLambda(mv, bodyS, "recv()");
  } else {
    const [msgv, env1] = xarEnvAlloc(sym("__xar_msg"), env, "py", true);
    const [mv, env2] = xarEnvAlloc(sym("__xar_m"), env1, "py", true);
    const tstr = xarRenderExpr(toE, env, stbl, "py");
    const aExpr = xarRenderPrognExpr(abody, env1, stbl, "py");
    const mExpr = ((pcls === null) ? "None" : xarPyMatchExprLoop(mv, pcls, env2, stbl, isAdt));
    const valExpr = ((pcls === null) ? "None" : xarPyFmtIifeLambda(mv, mExpr, (msgv + "[1]")));
    const condBody = xarFmtCondExpr(("(" + msgv + " is None)"), aExpr, valExpr, "py");
    return xarPyFmtIifeLambda(msgv, condBody, ("recv_timeout(" + tstr + ")"));
  }
}

/**
 * Wrap a Python expression-mode match body or guard in an immediately invoked lambda binding
 * extracted pattern variables.
 */
export function xarPyWrapPatBinds(bnds: unknown, body: unknown, env: unknown, stbl: unknown): unknown {
  if ((bnds === null)) {
    return xarRenderPrognExpr(body, env, stbl, "py");
  } else {
    const [ps, as, env2] = xarPyPatBindsPrep(bnds, env, null, null);
    const bstr = xarRenderPrognExpr(body, env2, stbl, "py");
    return ("(lambda " + stringJoin(ps, ", ") + ": " + bstr + ")(" + stringJoin(as, ", ") + ")");
  }
}

/** Allocate fresh Python parameter names for extracted `(sym . access-expr)` pattern bindings. */
export function xarPyPatBindsPrep(bnds: unknown, env: unknown, accPs: unknown, accAs: unknown): unknown {
  if ((bnds === null)) {
    return [reverse(accPs), reverse(accAs), env];
  } else {
    const sym_2 = head(head(bnds));
    const aexpr = tail(head(bnds));
    const [nm, env2] = xarEnvAlloc(sym_2, env, "py", true);
    return xarPyPatBindsPrep(tail(bnds), env2, cons(nm, accPs), cons(aexpr, accAs));
  }
}

/**
 * Python 3.10+ native `match` statement pattern compiler
 * Test whether a pattern symbol is a variable binder rather than `_`, `nil`, `t`, or a 0-field ADT variant (a
 * top-level `else` head was already normalized to `_`).
 */
export function xarPyPatIsVarInP(pat: unknown, env: unknown, stbl: unknown): unknown {
  return (
    symbolp(pat)
      ? (() => {
        const nm = al_str(pat);
        return (
          al_bool((!(al_equal(nm, "_")))) &&
          (
            al_bool((!(al_equal(nm, "nil")))) &&
            (al_bool((!(al_equal(nm, "t")))) && al_bool((!(al_truthy(xarAdtZeroFieldInP(pat, env, stbl))))))
          )
        );
      })()
      : null
  );
}

/**
 * Flatten nested (cons p1 (cons p2 ... tail)) for Python PEP 634 sequence patterns.
 * Returns (values heads-list tail-pat ok-p). Valid PEP 634 tails: nil, 'nil, (list ...), _, else, or bare var.
 */
export function xarPyConsFlatten(pat: unknown, env: unknown, stbl: unknown, acc: unknown): unknown {
  if ((pairp(pat) &&
    symbolp(head(pat)) &&
    al_equal(al_str(head(pat)), "cons") &&
    (xarProperListLen(tail(pat)) === 2n))) {
    return xarPyConsFlatten(head(tail(tail(pat))), env, stbl, cons(head(tail(pat)), acc));
  } else if (((pat === null) ||
    (symbolp(pat) && al_equal(al_str(pat), "nil")) ||
    (pairp(pat) &&
      symbolp(head(pat)) &&
      al_eq(head(pat), sym("quote")) &&
      (head(tail(pat)) === null)))) {
    return [reverse(acc), null, true];
  } else if ((pairp(pat) &&
    symbolp(head(pat)) &&
    al_equal(al_str(head(pat)), "list") &&
    al_truthy(xarProperListP(tail(pat))))) {
    return [xarAppendFast(reverse(acc), tail(pat)), null, true];
  } else if ((symbolp(pat) && al_equal(al_str(pat), "_"))) {
    return [reverse(acc), sym("_"), true];
  } else if (al_truthy(xarPyPatIsVarInP(pat, env, stbl))) {
    return [reverse(acc), pat, true];
  } else {
    return [null, null, null];
  }
}

/**
 * Python PEP 634 `case 0:` / `case 1:` / `case 1.0:` uses `==`, conflating bool/int/float.
 * Reject bare and quoted numeric literals here so Python falls back to the `al_equal` if-chain!
 * Check whether a pattern can be compiled directly to a Python 3.10+ `match`/`case` pattern without
 * losing semantics or PEP 634 irrefutability rules (`_` and `else` are only valid when `is-last`).
 */
export function xarPyPatCanMatchInP(pat: unknown, env: unknown, stbl: unknown, isLast: unknown): unknown {
  if (((pat === null) || al_eq(pat, true) || stringp(pat))) {
    return true;
  } else if ((numberp(pat) || f64p(pat))) {
    return null;
  } else if (symbolp(pat)) {
    const nm = al_str(pat);
    return (
      al_equal(nm, "nil")
        ? true
        : (al_equal(nm, "t") ? true : al_or(xarAdtZeroFieldInP(pat, env, stbl), () => isLast))
    );
  } else if ((!pairp(pat))) {
    return null;
  } else if ((symbolp(head(pat)) && al_eq(head(pat), sym("quote")))) {
    return (
      symbolp(head(tail(pat))) ||
      (
        al_bool((head(tail(pat)) === null)) ||
        (al_eq(head(tail(pat)), true) || stringp(head(tail(pat))))
      )
    );
  } else if ((symbolp(head(pat)) && al_eq(head(pat), sym("__xa_vec_lit")))) {
    return null;
  } else if (symbolp(head(pat))) {
    const hn = al_str(head(pat));
    const args = tail(pat);
    if (al_equal(hn, "or")) {
      return (
        al_truthy(xarOrSameVarsInP(args, env, stbl))
          ? (al_truthy(xarPyPatsNoQuoteP(args)) ? xarPyPatsCanMatchOrInP(args, env, stbl, isLast) : null)
          : null
      );
    } else if (al_equal(hn, "cons")) {
      if ((xarProperListLen(args) === 2n)) {
        const [heads, _tail, okF] = xarPyConsFlatten(pat, env, stbl, null);
        return (al_truthy(okF) ? xarPyPatsCanMatchInP(heads, env, stbl, true) : null);
      } else {
        return null;
      }
    } else if (al_truthy(xarStrEq2(hn, "list", "vec"))) {
      return xarPyPatsCanMatchInP(args, env, stbl, true);
    } else if (al_truthy(xarStblHasInP(hn, env, stbl))) {
      return (
        (xarProperListLen(args) === xarProperListLen(xarStblGetFieldsIn(hn, env, stbl)))
          ? xarPyPatsCanMatchInP(args, env, stbl, true)
          : null
      );
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Verify that every sub-pattern in a list is eligible for Python native `match`/`case` compilation. */
export function xarPyPatsCanMatchInP(ps: unknown, env: unknown, stbl: unknown, isLast: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else if ((!pairp(ps))) {
    return null;
  } else if (al_truthy(xarPyPatCanMatchInP(head(ps), env, stbl, isLast))) {
    return xarPyPatsCanMatchInP(tail(ps), env, stbl, isLast);
  } else {
    return null;
  }
}

/**
 * Verify `or` sub-patterns under PEP 634: irrefutable patterns are only allowed in the final alternative
 * when the `or` itself is in final/guarded position.
 */
export function xarPyPatsCanMatchOrInP(ps: unknown, env: unknown, stbl: unknown, isLast: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else if ((!pairp(ps))) {
    return null;
  } else if ((tail(ps) === null)) {
    return xarPyPatCanMatchInP(head(ps), env, stbl, isLast);
  } else if (al_truthy(xarPyPatCanMatchInP(head(ps), env, stbl, null))) {
    return xarPyPatsCanMatchOrInP(tail(ps), env, stbl, isLast);
  } else {
    return null;
  }
}

/**
 * Reject quoted symbols inside Python `or` patterns since they require guard temporaries unsupported
 * across `|` alternatives.
 */
export function xarPyPatsNoQuoteP(ps: unknown): unknown {
  if ((!pairp(ps))) {
    return al_bool((ps === null));
  } else {
    const p = head(ps);
    if ((pairp(p) &&
      symbolp(head(p)) &&
      al_eq(head(p), sym("quote")) &&
      pairp(tail(p)) &&
      symbolp(head(tail(p))))) {
      return null;
    } else if (pairp(p)) {
      return (al_truthy(xarPyPatsNoQuoteP(p)) ? xarPyPatsNoQuoteP(tail(ps)) : null);
    } else {
      return xarPyPatsNoQuoteP(tail(ps));
    }
  }
}

/**
 * Check every clause of a `(match ...)` for Python native `match`/`case` eligibility, rejecting
 * non-final unguarded wildcards (including ADT `t` catch-alls).
 */
export function xarPyMatchAllOkLoop(clauses: unknown, env: unknown, stbl: unknown, isAdt: unknown): unknown {
  if ((clauses === null)) {
    return true;
  } else if ((!pairp(clauses))) {
    return null;
  } else {
    const cl = head(clauses);
    const rem = tail(clauses);
    if ((!pairp(cl))) {
      return null;
    } else {
      const [pat, hasG, _g, _b] = xarSplitMatchClause(cl);
      const allowWild = ((rem === null) ? true : hasG);
      if ((al_truthy(isAdt) && al_eq(pat, true) && (!al_truthy(allowWild)))) {
        return null;
      } else if (al_truthy(xarPyPatCanMatchInP(pat, env, stbl, allowWild))) {
        return xarPyMatchAllOkLoop(rem, env, stbl, isAdt);
      } else {
        return null;
      }
    }
  }
}

/**
 * Determine whether an entire `(match ...)` can use Python 3.10+ native `match`/`case`, falling back
 * to `if`/`elif` otherwise.
 */
export function xarPyMatchAllOkInP(clauses: unknown, env: unknown, stbl: unknown): unknown {
  return xarPyMatchAllOkLoop(clauses, env, stbl, xarMatchAdtInP(clauses, env, stbl));
}

/**
 * Allocate an unused `_xa_mN` temporary identifier for guarding quoted-symbol patterns in Python
 * `match`.
 */
export function xarPyFreshTemp(gid: unknown, env: unknown): unknown {
  const used = xarEnvUsed(env);
  const cand = ("_xa_m" + al_str(gid));
  if (used.has(cand)) {
    return xarPyFreshTemp(al_wrap((gid + 1n)), env);
  } else {
    const nenv = [
      xarEnvRmap(env),
      mapPut(used, cand, true),
      xarEnvKw(env),
      xarEnvCurmod(env),
      xarEnvAliases(env),
      xarEnvUnqual(env)
    ];
    return [cand, nenv, al_wrap((gid + 1n))];
  }
}

export function xarStrListHasP(xs: unknown, s: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_equal(head(xs), s)) {
    return true;
  } else {
    return xarStrListHasP(tail(xs), s);
  }
}

export function xarPyStarNormLines(svs: unknown, lvl: unknown, acc: unknown): unknown {
  if ((svs === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const v = head(svs);
    return xarPyStarNormLines(tail(svs), lvl, cons((xarIndent(lvl) + v + " = " + v + " or None\n"), acc));
  }
}

export function xarPyStarGuardArgs(svs: unknown, acc: unknown): unknown {
  if ((svs === null)) {
    return reverse(acc);
  } else {
    return xarPyStarGuardArgs(tail(svs), cons(("(" + head(svs) + " or None)"), acc));
  }
}

/**
 * Compile Python `match` pattern -> (values pat-str guards-rev star-vars-rev env gid)
 * `shared` maps bound symbol names from earlier `or` alternatives to their already-allocated rendered names.
 * `stars` collects capture variable names bound via `*rest` so empty `[]` is normalized to `None` (Alien `nil`).
 */
export function xarPyCompilePatIn(pat: unknown, env: unknown, stbl: unknown, guards: unknown, stars: unknown, gid: unknown, shared: unknown): unknown {
  if ((pat === null)) {
    return ["None", guards, stars, env, gid];
  } else if (al_eq(pat, true)) {
    return ["True", guards, stars, env, gid];
  } else if ((numberp(pat) || f64p(pat))) {
    return [xarNumLit(pat, "py"), guards, stars, env, gid];
  } else if (stringp(pat)) {
    return [xarEscapeStr(pat), guards, stars, env, gid];
  } else if (symbolp(pat)) {
    const nm = al_str(pat);
    if (al_equal(nm, "_")) {
      return ["_", guards, stars, env, gid];
    } else if (al_equal(nm, "nil")) {
      return ["None", guards, stars, env, gid];
    } else if (al_equal(nm, "t")) {
      return ["True", guards, stars, env, gid];
    } else if (al_truthy(xarAdtZeroFieldInP(pat, env, stbl))) {
      return [(xarLookupPascalIn(nm, env, stbl, xarStblKw(stbl, "py"), "py") + "()"), guards, stars, env, gid];
    } else if (((!(shared === null)) && shared.has(nm))) {
      return [(shared.get(nm) ?? null), guards, stars, env, gid];
    } else {
      const [vn, env2] = xarEnvAlloc(pat, env, "py", true);
      return [vn, guards, stars, env2, gid];
    }
  } else if ((pairp(pat) && symbolp(head(pat)) && al_eq(head(pat), sym("quote")))) {
    const qv = head(tail(pat));
    if ((qv === null)) {
      return ["None", guards, stars, env, gid];
    } else if (al_eq(qv, true)) {
      return ["True", guards, stars, env, gid];
    } else if ((numberp(qv) || f64p(qv))) {
      return [xarNumLit(qv, "py"), guards, stars, env, gid];
    } else if (stringp(qv)) {
      return [xarEscapeStr(qv), guards, stars, env, gid];
    } else {
      const [gv, env2, gid2] = xarPyFreshTemp(gid, env);
      const gcond = (gv + " == " + xarRenderQuote(qv, "py"));
      return [gv, cons(gcond, guards), stars, env2, gid2];
    }
  } else if ((pairp(pat) && symbolp(head(pat)))) {
    const hn = al_str(head(pat));
    const args = tail(pat);
    if (al_equal(hn, "or")) {
      if ((args === null)) {
        return ["_", guards, stars, env, gid];
      } else {
        const [p0, g1, s1, env1, gid1] = xarPyCompilePatIn(head(args), env, stbl, guards, stars, gid, shared);
        const v0 = xarPatBindVarsIn(head(args), env, stbl, new Map());
        const orSh = xarSharedAddVars(mapKeys(v0), xarEnvRmap(env1), ((shared === null) ? new Map() : shared));
        const [ps, g2, s2, env2, gid2] = xarPyCompilePatListIn(tail(args), env1, stbl, g1, s1, gid1, orSh, [p0]);
        return [stringJoin(ps, " | "), g2, s2, env2, gid2];
      }
    } else if (al_equal(hn, "cons")) {
      const [heads, tailPat, _ok] = xarPyConsFlatten(pat, env, stbl, null);
      const [ps, g1, s1, env1, gid1] = xarPyCompilePatListIn(heads, env, stbl, guards, stars, gid, shared, null);
      if ((tailPat === null)) {
        return [("[" + stringJoin(ps, ", ") + "]"), g1, s1, env1, gid1];
      } else {
        const [tstr, g2, s2, env2, gid2] = xarPyCompilePatIn(tailPat, env1, stbl, g1, s1, gid1, shared);
        const isW = al_equal(tstr, "_");
        const restP = (al_truthy(isW) ? "*_" : ("*" + tstr));
        const s3 = ((al_truthy(isW) || al_truthy(xarStrListHasP(s2, tstr))) ? s2 : cons(tstr, s2));
        return [("[" + stringJoin(xarAppendFast(ps, [restP]), ", ") + "]"), g2, s3, env2, gid2];
      }
    } else if (al_equal(hn, "list")) {
      if ((args === null)) {
        return ["None", guards, stars, env, gid];
      } else {
        const [ps, g2, s2, env2, gid2] = xarPyCompilePatListIn(args, env, stbl, guards, stars, gid, shared, null);
        return [("[" + stringJoin(ps, ", ") + "]"), g2, s2, env2, gid2];
      }
    } else if (al_equal(hn, "vec")) {
      const [ps, g2, s2, env2, gid2] = xarPyCompilePatListIn(args, env, stbl, guards, stars, gid, shared, null);
      return [("[" + stringJoin(ps, ", ") + "]"), g2, s2, env2, gid2];
    } else {
      const sname = xarLookupPascalIn(hn, env, stbl, xarStblKw(stbl, "py"), "py");
      const [ps, g2, s2, env2, gid2] = xarPyCompilePatListIn(args, env, stbl, guards, stars, gid, shared, null);
      return [(sname + "(" + stringJoin(ps, ", ") + ")"), g2, s2, env2, gid2];
    }
  } else {
    return ["_", guards, stars, env, gid];
  }
}

/**
 * Compile a list of sub-patterns for Python native `match`, threading guard expressions, lexical env,
 * and temp IDs.
 */
export function xarPyCompilePatListIn(pats: unknown, env: unknown, stbl: unknown, guards: unknown, stars: unknown, gid: unknown, shared: unknown, acc: unknown): unknown {
  if ((!pairp(pats))) {
    return [reverse(acc), guards, stars, env, gid];
  } else {
    const [ps, g2, s2, env2, gid2] = xarPyCompilePatIn(head(pats), env, stbl, guards, stars, gid, shared);
    return xarPyCompilePatListIn(tail(pats), env2, stbl, g2, s2, gid2, shared, cons(ps, acc));
  }
}

export function xarPyCompilePat(pat: unknown, env: unknown, stbl: unknown, guards: unknown, gid: unknown): unknown {
  return xarPyCompilePatIn(pat, env, stbl, guards, null, gid, null);
}

/**
 * Emit Python 3.10+ `case <pat> [if <guards>]:` blocks for every clause of a native `match`
 * statement.
 */
export function xarRenderPyMatchClauses(clauses: unknown, mode: unknown, lvl: unknown, env: unknown, stbl: unknown, isAdt: unknown, acc: unknown): unknown {
  if ((!pairp(clauses))) {
    return bytesConcat(reverse(acc));
  } else {
    const cl = head(clauses);
    const rem = tail(clauses);
    if ((!pairp(cl))) {
      return xarRenderPyMatchClauses(rem, mode, lvl, env, stbl, isAdt, acc);
    } else {
      const [pat, hasG, guard, rawBody] = xarSplitMatchClause(cl);
      const isWild = (al_eq(pat, sym("_")) ? true : (al_truthy(isAdt) ? al_eq(pat, true) : null));
      const [pstr, guards0, stars0, env2, _gid] = (al_truthy(isWild) ? ["_", null, null, env, 0n] : xarPyCompilePat(pat, env, stbl, null, 0n));
      const svs = reverse(stars0);
      const g0 = (al_truthy(hasG) ? xarRenderCond(guard, env2, stbl, "py") : null);
      const g1 = (
        (al_truthy(hasG) && (!(svs === null)))
          ? ("(lambda " + stringJoin(svs, ", ") + ": " + g0 + ")(" + stringJoin(xarPyStarGuardArgs(svs, null), ", ") + ")")
          : g0
      );
      const guards = (al_truthy(hasG) ? cons(g1, guards0) : guards0);
      const pad = xarIndent(lvl);
      const graw = (
        (guards === null)
          ? ""
          : (() => {
            const gs = reverse(guards);
            if ((tail(gs) === null)) {
              return head(gs);
            } else {
              return xarFmtBinChain(gs, "and", "    ", 96n);
            }
          })()
      );
      const gstr = ((guards === null) ? "" : (" if " + xarIndentCont(xarWrapPyCond(graw), pad)));
      const hdr = (pad + "case " + pstr + gstr + ":\n");
      const normS = xarPyStarNormLines(svs, al_wrap((lvl + 1n)), null);
      const b1 = ((rawBody === null) ? [null] : rawBody);
      const bstr = (normS + xarRenderStmts(b1, mode, al_wrap((lvl + 1n)), env2, stbl, "py", null));
      return xarRenderPyMatchClauses(rem, mode, lvl, env, stbl, isAdt, cons(bstr, cons(hdr, acc)));
    }
  }
}

/**
 * JS/TS/Py-fallback `match` via clean if/else if/else chain
 * Join non-empty Rust boolean conjunction parts with ` && ` (or `"true"` when empty).
 */
export function xarRustAndParts(parts: unknown): unknown {
  if ((parts === null)) {
    return "true";
  } else if ((tail(parts) === null)) {
    return head(parts);
  } else {
    return ("(" + stringJoin(parts, " && ") + ")");
  }
}

/** Filter out trivial `"true"` conditions from a Rust conjunction list. */
export function xarRustKeepNontrivial(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xarRustKeepNontrivial(tail(xs), (al_equal(head(xs), "true") ? acc : cons(head(xs), acc)));
  }
}

/**
 * Emit local variable binding statements (`nm = expr` / `const nm = expr` / `let nm = expr`) for a
 * matched branch's extracted fields.
 */
export function xarEmitPatBinds(bnds: unknown, lvl: unknown, env: unknown, lang: unknown, acc: unknown): unknown {
  if ((bnds === null)) {
    return [env, bytesConcat(reverse(acc))];
  } else {
    const sym_2 = head(head(bnds));
    const aexpr = tail(head(bnds));
    const pad = xarLangIndent(lang, lvl);
    const [nm, env2] = xarEnvAlloc(sym_2, env, lang, true);
    const line = (al_equal(lang, "py") ? (pad + nm + " = " + aexpr + "\n") : (al_truthy(xarStrEq2(lang, "js", "ts")) ? (pad + "const " + nm + " = " + aexpr + ";\n") : (pad + "let " + nm + " = " + aexpr + ";\n")));
    return xarEmitPatBinds(tail(bnds), lvl, env2, lang, cons(line, acc));
  }
}

/**
 * Pair bound guard parameter names with their scrutinee access expressions for inline guard
 * evaluation.
 */
export function xarCollectGuardBindParts(bnds: unknown, env2: unknown, lang: unknown, accP: unknown, accA: unknown): unknown {
  if ((bnds === null)) {
    return [reverse(accP), reverse(accA)];
  } else {
    const b = head(bnds);
    const nm = xarEnvLookup(head(b), env2, lang);
    const ax = tail(b);
    return xarCollectGuardBindParts(tail(bnds), env2, lang, cons(nm, accP), cons(ax, accA));
  }
}

/**
 * Render a `:when` guard expression, wrapping it in an immediately invoked lambda/closure when the
 * guard references pattern binders.
 */
export function xarRenderGuardWithBinds(guard: unknown, bnds: unknown, env2: unknown, stbl: unknown, lang: unknown): unknown {
  const gstr = xarRenderCond(guard, env2, stbl, lang);
  if ((bnds === null)) {
    return gstr;
  } else {
    const [pnames, accs] = xarCollectGuardBindParts(bnds, env2, lang, null, null);
    if (al_equal(lang, "py")) {
      return ("(lambda " + stringJoin(pnames, ", ") + ": " + gstr + ")(" + stringJoin(accs, ", ") + ")");
    } else if (al_truthy(xarStrEq2(lang, "js", "ts"))) {
      return ("((" + stringJoin(pnames, ", ") + ") => " + gstr + ")(" + stringJoin(accs, ", ") + ")");
    } else {
      return ("(|" + stringJoin(pnames, ", ") + "| " + gstr + ")(" + stringJoin(accs, ", ") + ")");
    }
  }
}

/** Compile an `if`-chain pattern condition for any target language (returning true literal on wildcards). */
export function xarIfPatCond(pat: unknown, scrut: unknown, env: unknown, stbl: unknown, lang: unknown, isWild: unknown): unknown {
  if (al_truthy(isWild)) {
    if (al_equal(lang, "py")) {
      return "True";
    } else {
      return "true";
    }
  } else {
    return xarPjtrMPatCondIn(pat, scrut, env, stbl, lang);
  }
}

export function xarRenderIfMatchOrGuarded(scrut: unknown, alts: unknown, guard: unknown, body: unknown, rem: unknown, mode: unknown, lvl: unknown, env: unknown, stbl: unknown, lang: unknown, first: unknown, isAdt: unknown, prevConds: unknown, acc: unknown): unknown {
  if ((alts === null)) {
    return xarRenderIfMatchClauses(scrut, rem, mode, lvl, env, stbl, lang, first, isAdt, acc);
  } else {
    const pat = head(alts);
    const isWild = (al_eq(pat, sym("_")) ? true : (al_truthy(isAdt) ? al_eq(pat, true) : null));
    const condBase = xarIfPatCond(pat, scrut, env, stbl, lang, isWild);
    const baseTrue = xarStrEq2(condBase, "True", "true");
    const pad = xarLangIndent(lang, lvl);
    const bnds = (al_truthy(isWild) ? null : reverse(xarPatCollectBindsIn(pat, scrut, env, stbl, lang, null)));
    const [env2, bndS] = xarEmitPatBinds(bnds, al_wrap((lvl + 1n)), env, lang, null);
    const stbl2 = (al_truthy(isWild) ? xarStblClearMatchScrut(stbl) : xarStblPatTys(stbl, pat, env, lang));
    const gstr = xarRenderGuardWithBinds(guard, bnds, env2, stbl2, lang);
    const c1 = (al_truthy(baseTrue) ? gstr : (al_equal(lang, "py") ? (condBase + " and " + gstr) : (condBase + " && " + gstr)));
    const condS = xarPrependPrevNegs(prevConds, c1, lang);
    const bstr = xarRenderStmts(body, mode, al_wrap((lvl + 1n)), env2, stbl2, lang, null);
    const hdr = xarFmtIfHdr(pad, (al_truthy(first) ? "if" : (al_equal(lang, "py") ? "elif" : "} else if")), condS, lang);
    return xarRenderIfMatchOrGuarded(scrut, tail(alts), guard, body, rem, mode, lvl, env, stbl, lang, null, isAdt, cons(condBase, prevConds), cons(bstr, cons(bndS, cons(hdr, acc))));
  }
}

/** Format a JS/TS/Python/Rust `if` or `else if` header line, indenting multi-line conditions cleanly. */
export function xarFmtIfHdr(pad: string, kw: string, cstr: string, lang: string): string {
  if (al_equal(lang, "py")) {
    const wc = xarIndentCont(xarWrapPyCond(cstr), pad);
    return (pad + kw + " " + wc + ":\n");
  } else if (al_truthy(xarStrEq2(lang, "js", "ts"))) {
    return (pad + kw + " (" + xarIndentCont(cstr, pad) + ") {\n");
  } else {
    return (pad + kw + " " + xarIndentCont(cstr, pad) + " {\n");
  }
}

/**
 * Emit sequential return-mode `if` blocks for JS/TS `match` clauses so `:when` guards use bound
 * local `const` declarations instead of giant inline arrow-function IIFEs.
 */
export function xarRenderJsRetMatchClauses(scrut: unknown, clauses: unknown, lvl: unknown, env: unknown, stbl: unknown, lang: unknown, isAdt: unknown, acc: unknown): unknown {
  if ((!pairp(clauses))) {
    return bytesConcat(reverse(cons((xarLangIndent(lang, lvl) + "return null;\n"), acc)));
  } else {
    const cl = head(clauses);
    const rem = tail(clauses);
    if ((!pairp(cl))) {
      return xarRenderJsRetMatchClauses(scrut, rem, lvl, env, stbl, lang, isAdt, acc);
    } else {
      const [pat, hasG, guard, rawBody] = xarSplitMatchClause(cl);
      const body = ((rawBody === null) ? [null] : rawBody);
      if (al_truthy(xarPatHasOrBindsInP(pat, env, stbl))) {
        const alts = xarPatExpandOrsIn(pat, env, stbl);
        if (al_truthy(hasG)) {
          return xarRenderIfMatchOrGuarded(scrut, alts, guard, body, rem, "ret", lvl, env, stbl, lang, true, isAdt, null, acc);
        } else {
          return xarRenderJsRetMatchClauses(scrut, xarOrPlainClauses(alts, body, rem), lvl, env, stbl, lang, isAdt, acc);
        }
      } else {
        const isWild = (al_eq(pat, sym("_")) ? true : (al_truthy(isAdt) ? al_eq(pat, true) : null));
        const condBase = xarIfPatCond(pat, scrut, env, stbl, lang, isWild);
        const baseTrue = al_equal(condBase, "true");
        const isElse = ((!al_truthy(hasG)) ? baseTrue : null);
        const pad = xarLangIndent(lang, lvl);
        const pad1 = xarLangIndent(lang, al_wrap((lvl + 1n)));
        const bnds = (al_truthy(isWild) ? null : reverse(xarPatCollectBindsIn(pat, scrut, env, stbl, lang, null)));
        if (al_truthy(isElse)) {
          const [env2, bs0] = xarEmitPatBinds(bnds, lvl, env, lang, null);
          const b0 = xarRenderStmts(body, "ret", lvl, env2, stbl, lang, null);
          return bytesConcat(reverse(cons(b0, cons(bs0, acc))));
        } else if ((al_truthy(baseTrue) && al_truthy(hasG))) {
          if ((bnds === null)) {
            const gstr = xarRenderCond(guard, env, stbl, lang);
            const hdr = xarFmtIfHdr(pad, "if", gstr, lang);
            const bstr = xarRenderStmts(body, "ret", al_wrap((lvl + 1n)), env, stbl, lang, null);
            const blk = (hdr + bstr + pad + "}\n");
            return xarRenderJsRetMatchClauses(scrut, rem, lvl, env, stbl, lang, isAdt, cons(blk, acc));
          } else {
            const [env2, bndS] = xarEmitPatBinds(bnds, al_wrap((lvl + 1n)), env, lang, null);
            const gstr = xarRenderCond(guard, env2, stbl, lang);
            const ghdr = xarFmtIfHdr(pad1, "if", gstr, lang);
            const bstr = xarRenderStmts(body, "ret", al_wrap((lvl + 2n)), env2, stbl, lang, null);
            const blk = (pad + "{\n" + bndS + ghdr + bstr + pad1 + "}\n" + pad + "}\n");
            return xarRenderJsRetMatchClauses(scrut, rem, lvl, env, stbl, lang, isAdt, cons(blk, acc));
          }
        } else {
          const [env2, bndS] = xarEmitPatBinds(bnds, al_wrap((lvl + 1n)), env, lang, null);
          const hdr = xarFmtIfHdr(pad, "if", condBase, lang);
          const inner = (
            al_truthy(hasG)
              ? (() => {
                const gstr = xarRenderCond(guard, env2, stbl, lang);
                const ghdr = xarFmtIfHdr(pad1, "if", gstr, lang);
                const bstr = xarRenderStmts(body, "ret", al_wrap((lvl + 2n)), env2, stbl, lang, null);
                return (bndS + ghdr + bstr + pad1 + "}\n");
              })()
              : (bndS + xarRenderStmts(body, "ret", al_wrap((lvl + 1n)), env2, stbl, lang, null))
          );
          const blk = (hdr + inner + pad + "}\n");
          return xarRenderJsRetMatchClauses(scrut, rem, lvl, env, stbl, lang, isAdt, cons(blk, acc));
        }
      }
    }
  }
}

/**
 * Lower a `match` into an `if`/`elif`/`else` (or `if`/`else if`/`else`) statement chain across Python
 * fallback, JS/TS, and Rust fallback.
 */
export function xarRenderIfMatchClauses(scrut: unknown, clauses: unknown, mode: unknown, lvl: unknown, env: unknown, stbl: unknown, lang: unknown, first: unknown, isAdt: unknown, acc: unknown): unknown {
  if ((al_truthy(first) &&
    (acc === null) &&
    al_truthy(xarStrEq2(lang, "js", "ts")) &&
    al_equal(mode, "ret"))) {
    return xarRenderJsRetMatchClauses(scrut, clauses, lvl, env, stbl, lang, isAdt, null);
  } else if ((!pairp(clauses))) {
    if ((!(al_equal(mode, "void")))) {
      const pad = xarLangIndent(lang, lvl);
      const retNil = (al_equal(lang, "py") ? (
        al_truthy(first)
          ? xarEmitRetStr("None", mode, lvl, lang)
          : (pad + "else:\n" + xarEmitRetStr("None", mode, al_wrap((lvl + 1n)), lang))
      ) : (al_truthy(xarStrEq2(lang, "js", "ts")) ? (
        al_truthy(first)
          ? (pad + "return null;\n")
          : (pad + "} else {\n" + xarLangIndent(lang, al_wrap((lvl + 1n))) + "return null;\n" + pad + "}\n")
      ) : (
        al_truthy(first)
          ? (pad + "None\n")
          : (pad + "} else {\n" + xarLangIndent(lang, al_wrap((lvl + 1n))) + "None\n" + pad + "}\n")
      )));
      return bytesConcat(reverse(cons(retNil, acc)));
    } else {
      const cls = (
        ((!al_truthy(first)) && (!(al_equal(lang, "py"))))
          ? cons((xarLangIndent(lang, lvl) + "}\n"), acc)
          : acc
      );
      return bytesConcat(reverse(cls));
    }
  } else {
    const cl = head(clauses);
    const rem = tail(clauses);
    if ((!pairp(cl))) {
      return xarRenderIfMatchClauses(scrut, rem, mode, lvl, env, stbl, lang, first, isAdt, acc);
    } else {
      const [pat, hasG, guard, rawBody] = xarSplitMatchClause(cl);
      const body = ((rawBody === null) ? [null] : rawBody);
      if (al_truthy(xarPatHasOrBindsInP(pat, env, stbl))) {
        const alts = xarPatExpandOrsIn(pat, env, stbl);
        if (al_truthy(hasG)) {
          return xarRenderIfMatchOrGuarded(scrut, alts, guard, body, rem, mode, lvl, env, stbl, lang, first, isAdt, null, acc);
        } else {
          return xarRenderIfMatchClauses(scrut, xarOrPlainClauses(alts, body, rem), mode, lvl, env, stbl, lang, first, isAdt, acc);
        }
      } else {
        const isWild = (al_eq(pat, sym("_")) ? true : (al_truthy(isAdt) ? al_eq(pat, true) : null));
        const condBase = xarIfPatCond(pat, scrut, env, stbl, lang, isWild);
        const baseTrue = xarStrEq2(condBase, "True", "true");
        const isElse = ((!al_truthy(hasG)) ? baseTrue : null);
        const pad = xarLangIndent(lang, lvl);
        const bnds = (al_truthy(isWild) ? null : reverse(xarPatCollectBindsIn(pat, scrut, env, stbl, lang, null)));
        const [env2, bndS] = xarEmitPatBinds(bnds, al_wrap((lvl + 1n)), env, lang, null);
        const stbl2 = (al_truthy(isWild) ? xarStblClearMatchScrut(stbl) : xarStblPatTys(stbl, pat, env, lang));
        const gstr = (al_truthy(hasG) ? xarRenderGuardWithBinds(guard, bnds, env2, stbl2, lang) : null);
        const condS = ((!al_truthy(hasG)) ? condBase : (al_truthy(baseTrue) ? gstr : (al_equal(lang, "py") ? xarFmtBinChain([condBase, gstr], "and", "    ", 96n) : xarFmtBinChain([condBase, gstr], "&&", xarLangUnit(lang), 96n))));
        const bstr = xarRenderStmts(body, mode, al_wrap((lvl + 1n)), env2, stbl2, lang, null);
        if (al_equal(lang, "py")) {
          const hdr = ((al_truthy(first) && al_truthy(isElse)) ? null : (al_truthy(first) ? xarFmtIfHdr(pad, "if", condS, "py") : (al_truthy(isElse) ? (pad + "else:\n") : xarFmtIfHdr(pad, "elif", condS, "py"))));
          if ((hdr === null)) {
            const b0 = xarRenderStmts(body, mode, lvl, env2, stbl2, lang, null);
            const [_e, bs0] = xarEmitPatBinds(bnds, lvl, env, lang, null);
            return bytesConcat(reverse(cons(b0, cons(bs0, acc))));
          } else if (al_truthy(isElse)) {
            return bytesConcat(reverse(cons(bstr, cons(bndS, cons(hdr, acc)))));
          } else {
            return xarRenderIfMatchClauses(scrut, rem, mode, lvl, env, stbl, lang, null, isAdt, cons(bstr, cons(bndS, cons(hdr, acc))));
          }
        } else if ((al_truthy(first) && al_truthy(isElse))) {
          const [_e, bs0] = xarEmitPatBinds(bnds, lvl, env, lang, null);
          const b0 = xarRenderStmts(body, mode, lvl, env2, stbl2, lang, null);
          return bytesConcat(reverse(cons(b0, cons(bs0, acc))));
        } else {
          const hdr = (al_truthy(first) ? xarFmtIfHdr(pad, "if", condS, lang) : (al_truthy(isElse) ? (pad + "} else {\n") : xarFmtIfHdr(pad, "} else if", condS, lang)));
          if (al_truthy(isElse)) {
            const endb = (pad + "}\n");
            return bytesConcat(reverse(cons(endb, cons(bstr, cons(bndS, cons(hdr, acc))))));
          } else {
            return xarRenderIfMatchClauses(scrut, rem, mode, lvl, env, stbl, lang, null, isAdt, cons(bstr, cons(bndS, cons(hdr, acc))));
          }
        }
      }
    }
  }
}

/**
 * Rust native `match` pattern check & compiler
 * Check whether a pattern can be lowered to a native Rust `match` arm (literals, wildcards, `or`,
 * structs/ADT variants).
 */
export function xarRustPatOkInP(pat: unknown, env: unknown, stbl: unknown, isLast: unknown): unknown {
  if (((pat === null) ||
    al_eq(pat, true) ||
    numberp(pat) ||
    al_truthy(xarFiniteF64P(pat)) ||
    stringp(pat))) {
    return true;
  } else if (symbolp(pat)) {
    const nm = al_str(pat);
    return (
      al_equal(nm, "_")
        ? true
        : (
          al_equal(nm, "nil")
            ? true
            : (al_equal(nm, "t") ? true : al_or(xarAdtZeroFieldInP(pat, env, stbl), () => isLast))
        )
    );
  } else if ((!pairp(pat))) {
    return null;
  } else if ((symbolp(head(pat)) &&
    (al_eq(head(pat), sym("quote")) || al_eq(head(pat), sym("__xa_vec_lit"))))) {
    return null;
  } else if (symbolp(head(pat))) {
    const hn = al_str(head(pat));
    const args = tail(pat);
    if (al_equal(hn, "or")) {
      return (
        al_truthy(xarOrSameVarsInP(args, env, stbl))
          ? xarRustPatsOkInP(args, env, stbl, isLast)
          : null
      );
    } else if (al_truthy(xarStblHasInP(hn, env, stbl))) {
      return (
        (xarProperListLen(args) === xarProperListLen(xarStblGetFieldsIn(hn, env, stbl)))
          ? xarRustPatsOkInP(args, env, stbl, true)
          : null
      );
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Verify that every sub-pattern in a list is eligible for native Rust `match` compilation. */
export function xarRustPatsOkInP(ps: unknown, env: unknown, stbl: unknown, isLast: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else if ((!pairp(ps))) {
    return null;
  } else if (al_truthy(xarRustPatOkInP(head(ps), env, stbl, isLast))) {
    return xarRustPatsOkInP(tail(ps), env, stbl, isLast);
  } else {
    return null;
  }
}

/**
 * Determine whether all clauses of a `match` can use native Rust `match` syntax rather than an
 * `if`/`else if` fallback.
 */
export function xarRustMatchAllOkInP(clauses: unknown, env: unknown, stbl: unknown): unknown {
  if ((clauses === null)) {
    return true;
  } else if ((!pairp(clauses))) {
    return null;
  } else {
    const cl = head(clauses);
    const rem = tail(clauses);
    if ((!pairp(cl))) {
      return null;
    } else {
      const [pat, hasG, _g, _b] = xarSplitMatchClause(cl);
      if (al_truthy(xarRustPatOkInP(pat, env, stbl, ((rem === null) ? true : hasG)))) {
        return xarRustMatchAllOkInP(rem, env, stbl);
      } else {
        return null;
      }
    }
  }
}

/**
 * Compile a pattern into native Rust `match` pattern syntax, qualifying ADT variants with
 * `Enum::Variant`.
 */
export function xarRustCompilePatIn(pat: unknown, env: unknown, stbl: unknown, shared: unknown): unknown {
  if ((pat === null)) {
    return ["None", env];
  } else if (al_eq(pat, true)) {
    return ["true", env];
  } else if ((numberp(pat) || f64p(pat))) {
    return [xarNumLit(pat, "rust"), env];
  } else if (stringp(pat)) {
    return [xarEscapeStr(pat), env];
  } else if (symbolp(pat)) {
    const nm = al_str(pat);
    if (al_equal(nm, "_")) {
      return ["_", env];
    } else if (al_equal(nm, "nil")) {
      return ["None", env];
    } else if (al_equal(nm, "t")) {
      return ["true", env];
    } else if (al_truthy(xarAdtZeroFieldInP(pat, env, stbl))) {
      const [ak, _bk, _m, tmod] = xarResolveAdtVar(nm, env, stbl);
      const kw = xarStblKw(stbl, "rust");
      const sname = xarLookupPascalIn(nm, env, stbl, kw, "rust");
      const enumRaw = (stbl.get(ak) ?? null);
      const enumKey = ((tmod === null) ? enumRaw : (tmod + "/" + enumRaw));
      return [(xarLookupPascalIn(enumKey, env, stbl, kw, "rust") + "::" + sname), env];
    } else if (((!(shared === null)) && shared.has(nm))) {
      return [(shared.get(nm) ?? null), env];
    } else {
      const [vn, env2] = xarEnvAlloc(pat, env, "rust", true);
      return [vn, env2];
    }
  } else if ((pairp(pat) && symbolp(head(pat)))) {
    const hn = al_str(head(pat));
    const args = tail(pat);
    if (al_equal(hn, "or")) {
      if ((args === null)) {
        return ["_", env];
      } else {
        const [p0, env1] = xarRustCompilePatIn(head(args), env, stbl, shared);
        const v0 = xarPatBindVarsIn(head(args), env, stbl, new Map());
        const orSh = xarSharedAddVars(mapKeys(v0), xarEnvRmap(env1), ((shared === null) ? new Map() : shared));
        const [ps, env2] = xarRustCompilePatListIn(tail(args), env1, stbl, orSh, [p0]);
        return [stringJoin(ps, " | "), env2];
      }
    } else {
      const [ak, _bk, _m, tmod] = xarResolveAdtVar(hn, env, stbl);
      const kw = xarStblKw(stbl, "rust");
      const sname = xarLookupPascalIn(hn, env, stbl, kw, "rust");
      const ctor = (
        (!(ak === null))
          ? (() => {
            const enumRaw = (stbl.get(ak) ?? null);
            const enumKey = ((tmod === null) ? enumRaw : (tmod + "/" + enumRaw));
            return (xarLookupPascalIn(enumKey, env, stbl, kw, "rust") + "::" + sname);
          })()
          : sname
      );
      if (((ak === null) && al_truthy(xarStblHasInP(hn, env, stbl)))) {
        return xarRustCompileStructPat(sname, xarStblGetFieldsIn(hn, env, stbl), args, env, stbl, shared, kw);
      } else {
        const [ps, env2] = xarRustCompilePatListIn(args, env, stbl, shared, null);
        if (((!(ak === null)) && (ps === null))) {
          return [ctor, env2];
        } else {
          return [(ctor + "(" + stringJoin(ps, ", ") + ")"), env2];
        }
      }
    }
  } else {
    return ["_", env];
  }
}

/**
 * Compile the `field: subpattern` items of a Rust braced struct pattern, threading lexical variable
 * allocations across sub-patterns.
 */
export function xarRustStructPatItems(fields: unknown, args: unknown, env: unknown, stbl: unknown, shared: unknown, kw: unknown, acc: unknown): unknown {
  if (((!pairp(fields)) || (!pairp(args)))) {
    return [reverse(acc), env];
  } else {
    const [ps, env2] = xarRustCompilePatIn(head(args), env, stbl, shared);
    const fnm = xarSanitizeIdent(al_str(head(fields)), "rust", kw);
    const item = (al_equal(fnm, ps) ? fnm : (fnm + ": " + ps));
    return xarRustStructPatItems(tail(fields), tail(args), env2, stbl, shared, kw, cons(item, acc));
  }
}

/**
 * Render a declared struct as a Rust braced `Name { field: pat, .. }` pattern, since rendered Alien
 * structs are named-field structs and never tuple structs.
 */
export function xarRustCompileStructPat(sname: unknown, fields: unknown, args: unknown, env: unknown, stbl: unknown, shared: unknown, kw: unknown): unknown {
  const [items, env2] = xarRustStructPatItems(fields, args, env, stbl, shared, kw, null);
  const partial = al_bool((xarProperListLen(args) < xarProperListLen(fields)));
  const all = (al_truthy(partial) ? append(items, [".."]) : items);
  if ((all === null)) {
    return [(sname + " {}"), env2];
  } else {
    return [(sname + " { " + stringJoin(all, ", ") + " }"), env2];
  }
}

/** Compile a list of sub-patterns for Rust `match`, threading lexical variable allocations. */
export function xarRustCompilePatListIn(pats: unknown, env: unknown, stbl: unknown, shared: unknown, acc: unknown): unknown {
  if ((!pairp(pats))) {
    return [reverse(acc), env];
  } else {
    const [ps, env2] = xarRustCompilePatIn(head(pats), env, stbl, shared);
    return xarRustCompilePatListIn(tail(pats), env2, stbl, shared, cons(ps, acc));
  }
}

export function xarRustCompilePat(pat: unknown, env: unknown, stbl: unknown): unknown {
  return xarRustCompilePatIn(pat, env, stbl, null);
}

/**
 * Emit Rust `match` arms with optional `if` guards and an exhaustive `_ => ...` fallback when the
 * last arm is guarded.
 */
export function xarRenderRustMatchClauses(clauses: unknown, mode: unknown, lvl: unknown, env: unknown, stbl: unknown, isAdt: unknown, lastGuarded: unknown, acc: unknown): unknown {
  if ((!pairp(clauses))) {
    const acc2 = (
      al_truthy(lastGuarded)
        ? cons((xarIndent(lvl) + "_ => " + (al_equal(mode, "void") ? "{}\n" : "None\n")), acc)
        : acc
    );
    return bytesConcat(reverse(acc2));
  } else {
    const cl = head(clauses);
    const rem = tail(clauses);
    if ((!pairp(cl))) {
      return xarRenderRustMatchClauses(rem, mode, lvl, env, stbl, isAdt, lastGuarded, acc);
    } else {
      const [pat, hasG, guard, rawBody] = xarSplitMatchClause(cl);
      const isWild = (al_eq(pat, sym("_")) ? true : (al_truthy(isAdt) ? al_eq(pat, true) : null));
      const [pstr, env2] = (al_truthy(isWild) ? ["_", env] : xarRustCompilePat(pat, env, stbl));
      const stbl2 = (al_truthy(isWild) ? xarStblClearMatchScrut(stbl) : xarStblPatTys(stbl, pat, env, "rust"));
      const pad = xarIndent(lvl);
      const gpart = (al_truthy(hasG) ? (" if " + xarRenderCond(guard, env2, stbl2, "rust")) : "");
      const hdr = (pad + pstr + gpart + " => {\n");
      const b1 = ((rawBody === null) ? [null] : rawBody);
      const bstr = xarRenderStmts(b1, mode, al_wrap((lvl + 1n)), env2, stbl2, "rust", null);
      const endb = (pad + "}\n");
      return xarRenderRustMatchClauses(rem, mode, lvl, env, stbl, isAdt, hasG, cons(endb, cons(bstr, cons(hdr, acc))));
    }
  }
}

