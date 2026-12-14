// [Alien pure view (ts) | 54 fns, 0 structs | 0 effectful]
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
function al_map_get_or(m: any, k: any, d: any): any { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
function al_vec_get_or(v: any, i: any, d: any): any { // negative i counts from the end; out of range returns default
  if (!Array.isArray(v)) throw new TypeError("vec-get-or: expected vec");
  const idx = al_idx(i);
  const k = idx < 0 ? v.length + idx : idx;
  return (k >= 0 && k < v.length) ? v[k] : d;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Every capability, outside any `!dyn` region: the context of top-level code, `--call`, actors and jit units. */
export function xaeCapsAll(): bigint {
  return 767n;
}

/** Bit marking a `!dyn` trust region, in which calls keep the `!dyn` function's capabilities. */
export function xaeCapsDynBit(): bigint {
  return 256n;
}

/**
 * Mask of one capability name without its `!` (`io`=1, `fs-ro`=2, `fs-rw`=4, `fs`=6, `net`=8, `exec`=16, `actors`=32,
 * `jit`=64, `try`=128, `dyn`=256, `ffi`=512 and the composites), or -1 for a name it does not know.
 */
export function xaeCapNameMask(c: string): bigint {
  if (al_equal(c, "io")) {
    return 1n;
  } else if (al_equal(c, "fs-ro")) {
    return 2n;
  } else if (al_equal(c, "fs-rw")) {
    return 4n;
  } else if (al_equal(c, "fs")) {
    return 6n;
  } else if (al_equal(c, "net")) {
    return 8n;
  } else if (al_equal(c, "exec")) {
    return 16n;
  } else if (al_equal(c, "actors")) {
    return 32n;
  } else if (al_equal(c, "jit")) {
    return 64n;
  } else if (al_equal(c, "try")) {
    return 128n;
  } else if (al_equal(c, "dyn")) {
    return 256n;
  } else if (al_equal(c, "ffi")) {
    return 512n;
  } else if (al_equal(c, "io+ffi")) {
    return 513n;
  } else if (al_equal(c, "io+fs-ro")) {
    return 3n;
  } else if (al_equal(c, "io+fs-rw")) {
    return 5n;
  } else if (al_equal(c, "pure")) {
    return 0n;
  } else {
    return -1n;
  }
}

/** Mask of one capability-clause symbol: a capability, or -1 for an effect variable, an unknown name or a non-symbol. */
export function xaeCapSymMask(x: unknown, effset: unknown): bigint {
  if ((!(symbolp(x) && (!(x === null)) && al_truthy(xaeSymBangP(x))))) {
    return -1n;
  } else {
    const s = stringDowncase(al_str(x));
    if (effset.has(s)) {
      return -1n;
    } else {
      return xaeCapNameMask(al_sub(s, 1n, al_len(s)));
    }
  }
}

/** OR of the masks of a capability list, or -1 when any element is not a known capability. */
export function xaeCapListMask(xs: unknown, effset: unknown, acc: bigint): bigint {
  if ((xs === null)) {
    return acc;
  } else if ((!pairp(xs))) {
    return -1n;
  } else {
    const m = xaeCapSymMask(head(xs), effset);
    if ((m < 0n)) {
      return -1n;
    } else {
      return xaeCapListMask(tail(xs), effset, (acc | m));
    }
  }
}

/** True when some parameter of a parameter list carries a type annotation. */
export function xaeCapsTypedParamsP(ps: unknown): boolean {
  if ((!pairp(ps))) {
    return null;
  } else if ((pairp(head(ps)) && pairp(tail(head(ps))))) {
    return true;
  } else {
    return xaeCapsTypedParamsP(tail(ps));
  }
}

/**
 * Capability mask of a capability clause (a `!cap` symbol or a list of them), or `typed`'s default when there is no
 * clause: 0 (pure) for typed code, -1 (keep the caller's context) for wholly untyped code. A clause naming an effect
 * variable or an unknown capability is -1.
 */
export function xaeCapsSpecMask(spec: unknown, effset: unknown, typed: boolean): bigint {
  if ((spec === null)) {
    if (al_truthy(typed)) {
      return 0n;
    } else {
      return -1n;
    }
  } else if (symbolp(spec)) {
    return xaeCapSymMask(spec, effset);
  } else {
    return xaeCapListMask(spec, effset, 0n);
  }
}

/** Capability clause at the head of a definition tail (after any `-> RetType`), or nil. */
export function xaeCapsClause(after1: unknown): unknown {
  if ((pairp(after1) &&
    pairp(tail(after1)) &&
    (al_truthy(xaeSymBangP(head(after1))) ||
      (pairp(head(after1)) && al_truthy(xaeSymBangP(head(head(after1)))))))) {
    return head(after1);
  } else {
    return null;
  }
}

/** Subset of header effect variables `effset` that actually appear in capability clause list `xs`. */
export function xaeCapsSpecEffset(xs: unknown, effset: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return acc;
  } else if ((symbolp(head(xs)) && (!(head(xs) === null)))) {
    const s = stringDowncase(al_str(head(xs)));
    return xaeCapsSpecEffset(tail(xs), effset, (effset.has(s) ? mapPut(acc, s, true) : acc));
  } else {
    return xaeCapsSpecEffset(tail(xs), effset, acc);
  }
}

/**
 * Capability narrowing a `def` carries: its declared clause's mask, 0 (pure) for a typed or effect-polymorphic
 * definition without one, -1 (keep the caller's context) for a wholly untyped definition without one (gradual code,
 * which alien-eval runs without capability checks) or a clause naming an unknown capability. An effect-polymorphic
 * header yields `#(concrete-mask effect-param-indices)` restricted to the effect variables actually named in `spec`.
 */
export function xaeCapsOfDef(after1: unknown, effset: unknown, eps: unknown, typed: boolean, params: unknown, wcons: unknown): unknown {
  const spec = xaeCapsClause(after1);
  if ((eps === null)) {
    return xaeCapsSpecMask(spec, new Map(), typed);
  } else if ((spec === null)) {
    return 0n;
  } else {
    const conc = xaeCapsConcrete(spec, effset);
    const slist = (pairp(spec) ? spec : [spec]);
    const seff = xaeCapsSpecEffset(slist, effset, new Map());
    const idxs = xaeCapsEffIdxs(params, seff, 0n, null);
    if ((conc < 0n)) {
      return -1n;
    } else if (al_truthy(xaeCapsUnboundVarP(slist, params, seff))) {
      return [conc, idxs, xaeT18bCapsWspec(wcons, params, seff, null)];
    } else if ((idxs === null)) {
      return conc;
    } else {
      return [conc, idxs];
    }
  }
}

/**
 * True when a clause names an effect variable no parameter annotation mentions: one a Wave-T18 `:where` constraint
 * determines from the instance's effects (`(def (f a !e :where (Store a !e)) ...)`). The call then narrows to the
 * clause's concrete capabilities plus the effects of the instances the constraints select for the arguments
 * (`xae-t18b-caps-wspec-ub`), never to the caller's whole context.
 */
export function xaeCapsUnboundVarP(xs: unknown, params: unknown, effset: unknown): boolean {
  if ((!pairp(xs))) {
    return null;
  } else if ((symbolp(head(xs)) &&
    (!(head(xs) === null)) &&
    effset.has(stringDowncase(al_str(head(xs)))) &&
    (!(al_truthy(xaeCapsParamsMentionP(params, stringDowncase(al_str(head(xs))))))))) {
    return true;
  } else {
    return xaeCapsUnboundVarP(tail(xs), params, effset);
  }
}

/** True when some parameter annotation mentions the effect variable named `v`. */
export function xaeCapsParamsMentionP(ps: unknown, v: string): boolean {
  if ((!pairp(ps))) {
    return null;
  } else if ((pairp(head(ps)) &&
    pairp(tail(head(ps))) &&
    al_truthy(xaeCapsMentionsP([head(tail(head(ps)))], mapPut(new Map(), v, true))))) {
    return true;
  } else {
    return xaeCapsParamsMentionP(tail(ps), v);
  }
}

/** OR of the concrete capabilities of a clause, skipping its effect variables, or -1 for an unknown capability. */
export function xaeCapsConcrete(spec: unknown, effset: unknown): bigint {
  if ((spec === null)) {
    return 0n;
  } else if (symbolp(spec)) {
    if (effset.has(stringDowncase(al_str(spec)))) {
      return 0n;
    } else {
      return xaeCapSymMask(spec, effset);
    }
  } else {
    return xaeCapsConcreteList(spec, effset, 0n);
  }
}

/** Worker of `xae-caps-concrete` over a clause list. */
export function xaeCapsConcreteList(xs: unknown, effset: unknown, acc: bigint): bigint {
  if ((xs === null)) {
    return acc;
  } else if ((!pairp(xs))) {
    return -1n;
  } else if ((symbolp(head(xs)) && (!(head(xs) === null)) && effset.has(stringDowncase(al_str(head(xs)))))) {
    return xaeCapsConcreteList(tail(xs), effset, acc);
  } else {
    const m = xaeCapSymMask(head(xs), effset);
    if ((m < 0n)) {
      return -1n;
    } else {
      return xaeCapsConcreteList(tail(xs), effset, (acc | m));
    }
  }
}

/** Indices of the parameters whose annotation mentions one of the header's effect variables. */
export function xaeCapsEffIdxs(ps: unknown, effset: unknown, i: bigint, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return reverse(acc);
  } else if ((pairp(head(ps)) &&
    pairp(tail(head(ps))) &&
    al_truthy(xaeCapsMentionsP([head(tail(head(ps)))], effset)))) {
    return xaeCapsEffIdxs(tail(ps), effset, al_wrap((i + 1n)), cons(i, acc));
  } else {
    return xaeCapsEffIdxs(tail(ps), effset, al_wrap((i + 1n)), acc);
  }
}

/** True when a type expression mentions a name of `effset`. */
export function xaeCapsMentionsP(stk: unknown, effset: unknown): boolean {
  if ((!pairp(stk))) {
    return null;
  } else if (symbolp(head(stk))) {
    if (((!(head(stk) === null)) && effset.has(stringDowncase(al_str(head(stk)))))) {
      return true;
    } else {
      return xaeCapsMentionsP(tail(stk), effset);
    }
  } else if (pairp(head(stk))) {
    return xaeCapsMentionsP(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), effset);
  } else {
    return xaeCapsMentionsP(tail(stk), effset);
  }
}

/**
 * Effective capabilities of a context: `!fs-rw` implies `!fs-ro`, as in the compiler's `xa-cap-allowed-p` and
 * `xa-air-cap-allowed-p`.
 */
export function xaeCapsEff(ctx: bigint): bigint {
  if (((ctx & 4n) === 0n)) {
    return ctx;
  } else {
    return (ctx | 2n);
  }
}

/**
 * Context a call runs in: unchanged for a callee that does not narrow (-1) and inside a `!dyn` region (whose dynamic
 * calls run with the `!dyn` function's own capabilities, the documented trust boundary), else the intersection of the
 * caller's effective context with the callee's capabilities, marked as a `!dyn` region when the callee declares
 * `!dyn`. A definition whose own body uses an undeclared capability is refused statically
 * (`xae-t12c-chk-direct`), so a `!dyn` region only runs what reaches it through first-class values.
 */
export function xaeCapsNarrow(ctx: bigint, c: bigint): bigint {
  if ((c < 0n)) {
    return ctx;
  } else if ((!((ctx & xaeCapsDynBit()) === 0n))) {
    return ctx;
  } else if ((!((c & xaeCapsDynBit()) === 0n))) {
    return ((xaeCapsEff(ctx) & c) | xaeCapsDynBit());
  } else {
    return (xaeCapsEff(ctx) & c);
  }
}

/** True when a callee's capability narrowing `c` (an int, or an effect-polymorphic record) certainly keeps `ctx`. */
export function xaeCapsKeepsP(ctx: bigint, c: unknown): boolean {
  return (al_bool((!vecp(c))) && al_bool((xaeCapsNarrow(ctx, c) === ctx)));
}

/**
 * Narrowing of a call: an int stays itself; an effect-polymorphic record `#(concrete idxs)` becomes its concrete
 * capabilities plus the effect upper bounds of the arguments at `idxs`, or -1 when one of them is unknown.
 */
export function xaeCapsResolve(c: unknown, argVals: unknown, genv: unknown): bigint {
  if ((!vecp(c))) {
    return c;
  } else if ((al_len(c) > 2n)) {
    const u = xaeCapsResolveIdxs(al_at(c, 1n), argVals, 0n, genv, al_at(c, 0n));
    if ((u < 0n)) {
      return (al_at(c, 0n) | xaeT18bCapsWspecUb(al_at(c, 2n), argVals, genv));
    } else {
      return (u | xaeT18bCapsWspecUb(al_at(c, 2n), argVals, genv));
    }
  } else {
    return xaeCapsResolveIdxs(al_at(c, 1n), argVals, 0n, genv, al_at(c, 0n));
  }
}

/** Worker of `xae-caps-resolve` over the effect-parameter indices. */
export function xaeCapsResolveIdxs(idxs: unknown, args: unknown, i: bigint, genv: unknown, acc: bigint): bigint {
  if ((idxs === null)) {
    return acc;
  } else if ((!pairp(args))) {
    return -1n;
  } else if ((i < head(idxs))) {
    return xaeCapsResolveIdxs(idxs, tail(args), al_wrap((i + 1n)), genv, acc);
  } else {
    const u = xaeCapsValUb(head(args), genv);
    if ((u < 0n)) {
      return -1n;
    } else {
      return xaeCapsResolveIdxs(tail(idxs), tail(args), al_wrap((i + 1n)), genv, (acc | u));
    }
  }
}

/**
 * Upper bound on the capabilities calling a function value can use, or -1 when unknown: a builtin's table entry, 0
 * for a constructor, a typed definition's declared capabilities, a lambda's direct effects (`xae-caps-lam-ub`).
 */
export function xaeCapsValUb(v: unknown, genv: unknown): bigint {
  if ((!al_truthy(functionp(v)))) {
    return -1n;
  } else {
    const desc = v();
    const k = al_at(desc, 0n);
    if (al_eq(k, sym("xae-builtin"))) {
      return xaeCapsBiUb(al_str(al_at(desc, 1n)));
    } else if (al_eq(k, sym("xae-raw-ctor"))) {
      return 0n;
    } else if ((!(al_eq(k, sym("xae-clo"))))) {
      return -1n;
    } else {
      const c = al_vec_get_or(desc, 13n, -1n);
      if (vecp(c)) {
        return -1n;
      } else if ((c >= xaeCapsDynBit())) {
        if (((c & xaeCapsDynBit()) === 0n)) {
          return c;
        } else {
          return -1n;
        }
      } else if ((c >= 0n)) {
        return c;
      } else if (al_equal(al_at(desc, 5n), "<lambda>")) {
        return xaeCapsLamUb(desc, genv);
      } else {
        return -1n;
      }
    }
  }
}

/** Capability mask a builtin's call needs, or -1 for `funcall` / `apply` (which run another function). */
export function xaeCapsBiUb(nm: string): bigint {
  if ((al_equal(nm, "funcall") || al_equal(nm, "apply"))) {
    return -1n;
  } else {
    const cn = xaeBiCapName(nm);
    if ((cn === null)) {
      return 0n;
    } else {
      return xaeCapNameMask(cn);
    }
  }
}

/**
 * Upper bound on the capabilities a lambda's body uses directly, or -1 when it calls anything this scan cannot bound
 * (a local or captured function, an unmodeled form) or is larger than the scan budget.
 */
export function xaeCapsLamUb(desc: unknown, genv: unknown): bigint {
  return xaeCapsScan(xaeCapsPushForms(al_at(desc, 2n), xaeCapsParamNames(al_at(desc, 1n), null), null), al_at(desc, 3n), genv, 0n, 0n);
}

/** Lowercase-insensitive names a parameter or binder list introduces. */
export function xaeCapsParamNames(ps: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return acc;
  } else if (symbolp(head(ps))) {
    return xaeCapsParamNames(tail(ps), cons(head(ps), acc));
  } else if ((pairp(head(ps)) && symbolp(head(head(ps))))) {
    return xaeCapsParamNames(tail(ps), cons(head(head(ps)), acc));
  } else {
    return xaeCapsParamNames(tail(ps), acc);
  }
}

/** Pushes each form of a body as a `(form . locals)` scan item. */
export function xaeCapsPushForms(fs: unknown, locals: unknown, rem: unknown): unknown {
  if ((!pairp(fs))) {
    return rem;
  } else {
    return xaeCapsPushForms(tail(fs), locals, cons(cons(head(fs), locals), rem));
  }
}

/** True when `h` names a local of the scan or a binding of the closure's captured environment. */
export function xaeCapsLocalP(h: unknown, locals: unknown, clenv: unknown): boolean {
  return al_or(xaeMemq(h, locals), () => al_bool((!(xaeLenvFind(h, clenv) === null))));
}

/** Special forms the lambda scan reads through (their operands are expressions). */
export function xaeCapsPlainFormP(s: string): boolean {
  return (
    al_equal(s, "if") ||
    (
      al_equal(s, "progn") ||
      (
        al_equal(s, "and") ||
        (
          al_equal(s, "or") ||
          (
            al_equal(s, "values") ||
            (
              al_equal(s, "with-arena") ||
              (
                al_equal(s, "catch-return") ||
                (al_equal(s, "return-val") || (al_equal(s, "__xa_vec_lit") || al_equal(s, "future")))
              )
            )
          )
        )
      )
    )
  );
}

/** Worklist scan of a lambda body for `xae-caps-lam-ub` (budget 64 compound forms). */
export function xaeCapsScan(stk: unknown, clenv: unknown, genv: unknown, n: bigint, acc: bigint): bigint {
  if ((!pairp(stk))) {
    return acc;
  } else if ((n > 64n)) {
    return -1n;
  } else {
    const e = head(head(stk));
    const locals = tail(head(stk));
    const rem = tail(stk);
    if ((!pairp(e))) {
      return xaeCapsScan(rem, clenv, genv, n, acc);
    } else if ((!(symbolp(head(e)) && (!(head(e) === null))))) {
      return -1n;
    } else if (al_truthy(xaeCapsLocalP(head(e), locals, clenv))) {
      return -1n;
    } else {
      return xaeCapsScanForm(head(e), stringDowncase(al_str(head(e))), e, locals, rem, clenv, genv, n, acc);
    }
  }
}

/** One compound form of the lambda scan, by head. */
export function xaeCapsScanForm(h: unknown, s: string, e: unknown, locals: unknown, rem: unknown, clenv: unknown, genv: unknown, n: bigint, acc: bigint): bigint {
  if (al_equal(s, "quote")) {
    return xaeCapsScan(rem, clenv, genv, al_wrap((n + 1n)), acc);
  } else if (al_truthy(xaeCapsPlainFormP(s))) {
    return xaeCapsScan(xaeCapsPushForms(tail(e), locals, rem), clenv, genv, al_wrap((n + 1n)), acc);
  } else if (al_equal(s, "cond")) {
    return xaeCapsScan(xaeCapsPushClauses(tail(e), locals, rem), clenv, genv, al_wrap((n + 1n)), acc);
  } else if ((al_equal(s, "lambda") && pairp(tail(e)))) {
    return xaeCapsScan(xaeCapsPushForms(xaeT12sBody(tail(tail(e))), xaeCapsParamNames(head(tail(e)), locals), rem), clenv, genv, al_wrap((n + 1n)), acc);
  } else if ((al_equal(s, "let") && pairp(tail(e)))) {
    const l2 = xaeCapsParamNames(head(tail(e)), locals);
    return xaeCapsScan(xaeCapsPushInits(head(tail(e)), locals, xaeCapsPushForms(tail(tail(e)), l2, rem)), clenv, genv, al_wrap((n + 1n)), acc);
  } else if ((al_equal(s, "let*") && pairp(tail(e)))) {
    const pr = xaeCapsPushLetstarInits(head(tail(e)), locals, rem);
    return xaeCapsScan(xaeCapsPushForms(tail(tail(e)), head(pr), tail(pr)), clenv, genv, al_wrap((n + 1n)), acc);
  } else {
    const g = (xaeGenvBindings(genv).get(h) ?? null);
    const u = ((g === null) ? -1n : (((al_equal(s, "funcall") || al_equal(s, "apply")) && pairp(tail(e))) ? xaeCapsCalleeUb(head(tail(e)), locals, clenv, genv) : xaeCapsValUbFlat(g)));
    if ((u < 0n)) {
      return -1n;
    } else {
      return xaeCapsScan(xaeCapsPushForms(((al_equal(s, "funcall") || al_equal(s, "apply")) ? tail(tail(e)) : tail(e)), locals, rem), clenv, genv, al_wrap((n + 1n)), (acc | u));
    }
  }
}

/** Upper bound of a global function value without scanning further lambdas. */
export function xaeCapsValUbFlat(g: unknown): bigint {
  if ((al_truthy(functionp(g)) &&
    al_eq(al_at(g(), 0n), sym("xae-clo")) &&
    (vecp(al_vec_get_or(g(), 13n, -1n)) || (al_vec_get_or(g(), 13n, -1n) < 0n)))) {
    return -1n;
  } else {
    return xaeCapsValUb(g, null);
  }
}

/** Upper bound of the callee operand of `funcall` / `apply` in a lambda scan: a global function name, else unknown. */
export function xaeCapsCalleeUb(f: unknown, locals: unknown, clenv: unknown, genv: unknown): bigint {
  if ((symbolp(f) && (!(f === null)) && (!(al_truthy(xaeCapsLocalP(f, locals, clenv)))))) {
    const g = (xaeGenvBindings(genv).get(f) ?? null);
    if ((g === null)) {
      return -1n;
    } else {
      return xaeCapsValUbFlat(g);
    }
  } else {
    return -1n;
  }
}

/** Pushes the elements of every `cond` clause. */
export function xaeCapsPushClauses(cls: unknown, locals: unknown, rem: unknown): unknown {
  if ((!pairp(cls))) {
    return rem;
  } else {
    return xaeCapsPushClauses(tail(cls), locals, (pairp(head(cls)) ? xaeCapsPushForms(head(cls), locals, rem) : rem));
  }
}

/** Pushes every binding initializer of a `let` binding list. */
export function xaeCapsPushInits(bnds: unknown, locals: unknown, rem: unknown): unknown {
  if ((!pairp(bnds))) {
    return rem;
  } else {
    return xaeCapsPushInits(tail(bnds), locals, (
      (pairp(head(bnds)) && pairp(tail(head(bnds))))
        ? cons(cons(head(tail(head(bnds))), locals), rem)
        : rem
    ));
  }
}

/** Pushes `let*` binding initializers sequentially, each seeing only earlier bindings, returning `(final-locals . stk)`. */
export function xaeCapsPushLetstarInits(bnds: unknown, locals: unknown, rem: unknown): unknown {
  if ((!pairp(bnds))) {
    return cons(locals, rem);
  } else {
    const b = head(bnds);
    const nrem = ((pairp(b) && pairp(tail(b))) ? cons(cons(head(tail(b)), locals), rem) : rem);
    const nl = xaeCapsParamNames([b], locals);
    return xaeCapsPushLetstarInits(tail(bnds), nl, nrem);
  }
}

/**
 * Capability a builtin requires, mirroring `xa-op-required-cap` in src/xa_comp_traits_prepass.aln (keep in sync), or
 * nil for a pure builtin.
 */
export function xaeBiCapName(nm: string): unknown {
  if ((al_len(nm) < 4n)) {
    return null;
  } else if ((al_equal(nm, "print") ||
    al_equal(nm, "print-err") ||
    al_equal(nm, "read-line") ||
    al_equal(nm, "cli-args") ||
    al_equal(nm, "sys-argv") ||
    al_equal(nm, "sys-time-ns") ||
    al_equal(nm, "sys-wall-seconds") ||
    al_equal(nm, "write-stdout"))) {
    return "io";
  } else if ((al_equal(nm, "read-file") ||
    al_equal(nm, "mmap-file") ||
    al_equal(nm, "sys-stat") ||
    al_equal(nm, "sys-readdir") ||
    al_equal(nm, "sys-lstat") ||
    al_equal(nm, "sys-readlink") ||
    al_equal(nm, "sys-getcwd") ||
    al_equal(nm, "sys-random-bytes"))) {
    return "fs-ro";
  } else if ((al_equal(nm, "write-file") ||
    al_equal(nm, "append-file") ||
    al_equal(nm, "bytes-write-file") ||
    al_equal(nm, "sys-mkdir") ||
    al_equal(nm, "sys-rename") ||
    al_equal(nm, "sys-unlink") ||
    al_equal(nm, "xa-write-elf-raw"))) {
    return "fs-rw";
  } else if ((al_equal(nm, "spawn") ||
    al_equal(nm, "self") ||
    al_equal(nm, "send") ||
    al_equal(nm, "recv") ||
    al_equal(nm, "recv-timeout") ||
    al_equal(nm, "monitor") ||
    al_equal(nm, "pmap"))) {
    return "actors";
  } else if ((al_equal(nm, "make-pid") || al_equal(nm, "node-listen") || al_equal(nm, "node-connect"))) {
    return "net";
  } else if ((al_equal(nm, "sys-exec") ||
    al_equal(nm, "proc-spawn") ||
    al_equal(nm, "proc-write") ||
    al_equal(nm, "proc-read-line") ||
    al_equal(nm, "proc-wait"))) {
    return "exec";
  } else if (al_equal(nm, "xa-try")) {
    return "try";
  } else if ((al_equal(nm, "xa-jit-call") ||
    al_equal(nm, "xa-jit-sandbox") ||
    al_equal(nm, "xa-jit-sandbox-stats") ||
    al_equal(nm, "xa-jit-sandbox-isolated"))) {
    return "jit";
  } else {
    return xaeBiCapName2(nm);
  }
}

/**
 * Second half of `xae-bi-cap-name`: the prefix families (`ffi-`, `fd-`, `unix-`, `uring-`, `shm-ring-`) and the
 * raw-fd builtins.
 */
export function xaeBiCapName2(nm: string): unknown {
  if (al_equal(nm, "sys-fd-read-bytes")) {
    return "io+fs-ro";
  } else if (al_equal(nm, "sys-fd-write-bytes")) {
    return "io+fs-rw";
  } else if ((al_equal(nm, "sys-fd-read-ptr") ||
    al_equal(nm, "sys-fd-read-exact-ptr") ||
    al_equal(nm, "sys-fd-write-ptr"))) {
    return "io+ffi";
  } else if ((al_truthy(xaeStrPfxP(nm, "ffi-")) &&
    (!(al_equal(nm, "ffi-null-ptr"))) &&
    (!(al_equal(nm, "ffi-ptr-null?"))) &&
    (!(al_equal(nm, "ffi-callback"))))) {
    return "ffi";
  } else if ((al_equal(nm, "fd-pread") ||
    al_equal(nm, "fd-pread-u8") ||
    al_equal(nm, "fd-size") ||
    al_truthy(xaeStrPfxP(nm, "fd-mmap")) ||
    al_equal(nm, "fd-munmap"))) {
    return "fs-ro";
  } else if (al_truthy(xaeStrPfxP(nm, "fd-"))) {
    return "fs-rw";
  } else if ((al_truthy(xaeStrPfxP(nm, "unix-")) || al_truthy(xaeStrPfxP(nm, "shm-ring-")))) {
    return "net";
  } else if ((al_equal(nm, "uring-batch-pwrite-sync") || al_equal(nm, "uring-ring-pwrite-sync"))) {
    return "fs-rw";
  } else if (al_truthy(xaeStrPfxP(nm, "uring-"))) {
    return "fs-ro";
  } else {
    return null;
  }
}

/**
 * True for a raw-fd byte builtin call on a literal stdio fd (0, 1 or 2), which needs only `io`, as the compiler's
 * `xa-op-call-required-cap` reads it.
 */
export function xaeBiStdioCallP(nm: string, args: unknown): boolean {
  return (
    (al_equal(nm, "sys-fd-read-bytes") || al_equal(nm, "sys-fd-write-bytes")) &&
    (
      pairp(args) &&
      (
        numberp(head(args)) &&
        (al_bool((!f64p(head(args)))) && (al_bool((head(args) >= 0n)) && al_bool((head(args) <= 2n))))
      )
    )
  );
}

/**
 * Raises the capability error when the running function's context does not allow builtin `bname`'s capability, so
 * the effect never runs; returns t otherwise. Pure builtins and an unrestricted context pass at once; `!fs-rw`
 * grants `!fs-ro` (`xae-caps-eff`).
 */
export function xaeCapsCheck(bname: unknown, args: unknown, genv: unknown): unknown {
  const ctx = xaeCapsEff(xaeGenvCaps(genv));
  if ((ctx === xaeCapsAll())) {
    return true;
  } else {
    const nm = al_str(bname);
    const cn = (al_truthy(xaeBiStdioCallP(nm, args)) ? "io" : xaeBiCapName(nm));
    const m = ((cn === null) ? 0n : xaeCapNameMask(cn));
    if (((m <= 0n) || ((ctx & m) === m))) {
      return true;
    } else {
      return xaeRaise(("Capability error: " + nm + " requires !" + cn + ", which the running function does not declare (functions are pure by default; an effect" + " reached through a first-class value is charged to the function that runs it)"));
    }
  }
}

/** Display of a capability clause as the compiler prints it (`!dyn`, `(!actors !try)`). */
export function xaeT12cClauseDisp(spec: unknown): string {
  return stringDowncase(xaeFormatSexp(spec));
}

/** Raises the compiler's capability diagnostic for a definition whose own body needs capability `cn`. */
export function xaeT12cFail(fname: string, cn: string, spec: unknown): unknown {
  return xaeRaise(
    (
      (spec === null)
        ? ("Capability error in " + fname + ": requires !" + cn + " (functions are pure by default; annotate !" + cn + " if intended)")
        : ("Capability error in " + fname + ": requires !" + cn + " not in " + xaeT12cClauseDisp(spec))
    )
  );
}

/**
 * First part of capability name `cn` (`io`, or the parts of a composite such as `io+fs-rw`) that effective mask
 * `m` does not grant, or nil when it grants every part.
 */
export function xaeT12cMissingPart(cn: string, m: bigint): unknown {
  const parts = xaeT12eCapParts(cn, 0n, 0n, null);
  return xaeT12cMissingLoop(parts, m);
}

/** Worker of `xae-t12c-missing-part` over `!`-prefixed part names. */
export function xaeT12cMissingLoop(ps: unknown, m: bigint): unknown {
  if ((!pairp(ps))) {
    return null;
  } else {
    const nm = al_sub(head(ps), 1n, al_len(head(ps)));
    const pm = xaeCapNameMask(nm);
    if (((pm >= 0n) && ((m & pm) === pm))) {
      return xaeT12cMissingLoop(tail(ps), m);
    } else {
      return nm;
    }
  }
}

/** Capability an unshadowed call head needs (with the stdio raw-fd rule), or nil. */
export function xaeT12cHeadCap(hn: string, args: unknown, shadow: unknown, cx: unknown): unknown {
  if ((shadow.has(hn) ||
    (al_map_get_or(xaeT12sCxCounts(cx), hn, 0n) > 0n) ||
    xaeT12sCxSigs(cx).has(hn))) {
    return null;
  } else if (al_truthy(xaeBiStdioCallP(hn, args))) {
    return "io";
  } else if (((al_equal(hn, "funcall") || al_equal(hn, "apply")) &&
    pairp(args) &&
    symbolp(head(args)) &&
    (!(head(args) === null)))) {
    return xaeT12cHeadCap(stringDowncase(al_str(head(args))), null, shadow, cx);
  } else {
    return xaeBiCapName(hn);
  }
}

/** Scope extended with every name a binder list introduces. */
export function xaeT12cShadowBinders(bs: unknown, shadow: unknown): unknown {
  if ((!pairp(bs))) {
    return shadow;
  } else if (al_truthy(xaeT12sNm(head(bs)))) {
    return xaeT12cShadowBinders(tail(bs), mapPut(shadow, xaeT12sNm(head(bs)), true));
  } else if (pairp(head(bs))) {
    return xaeT12cShadowBinders(tail(bs), xaeT12sBindAllSyms([head(head(bs))], shadow));
  } else {
    return xaeT12cShadowBinders(tail(bs), shadow);
  }
}

/** Pushes each form with scope `shadow` onto the direct-effect scan worklist. */
export function xaeT12cPush(fs: unknown, shadow: unknown, rem: unknown): unknown {
  if ((!pairp(fs))) {
    return rem;
  } else {
    return xaeT12cPush(tail(fs), shadow, cons(cons(head(fs), shadow), rem));
  }
}

/** Pushes the bodies of `case` / `match` clauses (never `case` keys); `pat` binds each clause's pattern symbols. */
export function xaeT12cPushArms(cls: unknown, shadow: unknown, pat: boolean, rem: unknown): unknown {
  if ((!pairp(cls))) {
    return rem;
  } else {
    return xaeT12cPushArms(tail(cls), shadow, pat, (
      pairp(head(cls))
        ? xaeT12cPush(tail(head(cls)), (al_truthy(pat) ? xaeT12sBindAllSyms([head(head(cls))], shadow) : shadow), rem)
        : rem
    ));
  }
}

/**
 * Worklist scan of a definition body for the capabilities it needs directly (lambda bodies and `xa-try` thunks
 * included, as the compiler charges them to the enclosing definition); calls the checker `k` on each one.
 */
export function xaeT12cScan(stk: unknown, cx: unknown, fname: string, m: bigint, spec: unknown): unknown {
  if ((!pairp(stk))) {
    return true;
  } else {
    const e = head(head(stk));
    const sh = tail(head(stk));
    const rem = tail(stk);
    const hn = xaeT12sHd(e);
    if ((!pairp(e))) {
      return xaeT12cScan(rem, cx, fname, m, spec);
    } else if ((hn === null)) {
      return xaeT12cScan(xaeT12cPush(e, sh, rem), cx, fname, m, spec);
    } else if (sh.has(hn)) {
      return xaeT12cScan(xaeT12cPush(tail(e), sh, rem), cx, fname, m, spec);
    } else {
      return xaeT12cScan(xaeT12cStep(hn, e, sh, rem, cx, fname, m, spec), cx, fname, m, spec);
    }
  }
}

/** One form of `xae-t12c-scan`: returns the new worklist, raising on a capability the definition does not declare. */
export function xaeT12cStep(hn: string, e: unknown, sh: unknown, rem: unknown, cx: unknown, fname: string, m: bigint, spec: unknown): unknown {
  if ((al_truthy(xaeT12sOpaqueP(hn)) ||
    al_truthy(xaeT12sDefHeadP(hn)) ||
    al_equal(hn, "requires") ||
    al_equal(hn, "ensures") ||
    al_equal(hn, "decreases"))) {
    return rem;
  } else if ((al_equal(hn, "lambda") && pairp(tail(e)))) {
    return xaeT12cPush(xaeT12sBody(tail(tail(e))), xaeT12cShadowBinders(head(tail(e)), sh), rem);
  } else if (((al_equal(hn, "let") || al_equal(hn, "par-let")) && pairp(tail(e)))) {
    const s2 = xaeT12cShadowBinders(head(tail(e)), sh);
    return xaeT12cPush(tail(tail(e)), s2, xaeT12cPush(xaeT12cInits(head(tail(e)), null), sh, rem));
  } else if ((al_equal(hn, "let*") && pairp(tail(e)))) {
    const pr = xaeT12cPushLetstarInits(head(tail(e)), sh, rem);
    return xaeT12cPush(tail(tail(e)), head(pr), tail(pr));
  } else if (((al_equal(hn, "bind") || al_equal(hn, "mv-let")) && pairp(tail(e)) && pairp(tail(tail(e))))) {
    return cons(
      cons(nth(2n, e), sh),
      xaeT12cPush(tail(tail(tail(e))), xaeT12cShadowBinders(head(tail(e)), sh), rem)
    );
  } else if ((al_equal(hn, "case") && pairp(tail(e)))) {
    return cons(cons(head(tail(e)), sh), xaeT12cPushArms(tail(tail(e)), sh, null, rem));
  } else if ((al_equal(hn, "match") && pairp(tail(e)))) {
    return cons(cons(head(tail(e)), sh), xaeT12cPushArms(tail(tail(e)), sh, true, rem));
  } else if (al_equal(hn, "recv-match")) {
    return xaeT12cPushArms(tail(e), sh, true, rem);
  } else {
    const cn = xaeT12cHeadCap(hn, tail(e), sh, cx);
    const miss = ((cn === null) ? null : xaeT12cMissingPart(cn, m));
    if ((miss === null)) {
      return xaeT12cPush(tail(e), sh, rem);
    } else {
      return xaeT12cFail(fname, miss, spec);
    }
  }
}

/** Initializer expressions of a binding list. */
export function xaeT12cInits(bnds: unknown, acc: unknown): unknown {
  if ((!pairp(bnds))) {
    return acc;
  } else {
    return xaeT12cInits(tail(bnds), ((pairp(head(bnds)) && pairp(tail(head(bnds)))) ? cons(head(tail(head(bnds))), acc) : acc));
  }
}

/** Pushes `let*` initializers sequentially so each initializer sees only earlier binders, returning `(final-sh . stk)`. */
export function xaeT12cPushLetstarInits(bnds: unknown, sh: unknown, rem: unknown): unknown {
  if ((!pairp(bnds))) {
    return cons(sh, rem);
  } else {
    const b = head(bnds);
    const nrem = ((pairp(b) && pairp(tail(b))) ? cons(cons(head(tail(b)), sh), rem) : rem);
    const nsh = xaeT12cShadowBinders([b], sh);
    return xaeT12cPushLetstarInits(tail(bnds), nsh, nrem);
  }
}

/**
 * Static check of one definition's own body: a typed or capability-annotated definition that directly uses an
 * effectful builtin its clause does not grant (effect variables grant nothing concrete, `!dyn` grants no
 * capability, `!fs-rw` grants `!fs-ro`) is refused with the compiler's diagnostic. Wholly untyped definitions
 * without a clause (gradual code), names defined more than once and clauses naming unknown capabilities are skipped.
 */
export function xaeT12cChkDef(fname: string, params: unknown, tail_2: unknown, effset: unknown, typed: boolean, cx: unknown): unknown {
  const rest = xaeT12sBody(tail_2);
  const spec = xaeCapsClause(rest);
  const conc = xaeCapsConcrete(spec, effset);
  if ((((spec === null) && (!al_truthy(typed))) ||
    (conc < 0n) ||
    (al_map_get_or(xaeT12sCxCounts(cx), stringDowncase(fname), 0n) > 1n))) {
    return true;
  } else {
    return xaeT12cScan(xaeT12cPush(((spec === null) ? rest : tail(rest)), xaeT12cShadowBinders(params, new Map()), null), cx, fname, xaeCapsEff((conc & (xaeCapsAll() ^ xaeCapsDynBit()))), spec);
  }
}

/**
 * Static check of a concrete single-type `(impl (Trait Type) (def m ...) ...)`: each method's own body, named as
 * the compiler names the lowered method (`__xat_impl_<trait>_<type>_<m>`).
 */
export function xaeT12cChkImpl(args: unknown, cx: unknown): unknown {
  const hdr = (pairp(args) ? head(args) : null);
  if ((pairp(hdr) &&
    al_truthy(xaeT12sNm(head(hdr))) &&
    pairp(tail(hdr)) &&
    al_truthy(xaeT12sNm(head(tail(hdr)))) &&
    (tail(tail(hdr)) === null))) {
    return xaeT12cChkImplDefs(tail(args), ("__xat_impl_" + xaeT12sNm(head(hdr)) + "_" + xaeT12sNm(head(tail(hdr))) + "_"), cx);
  } else {
    return true;
  }
}

/** Checks every `def` member of an impl body. */
export function xaeT12cChkImplDefs(ds: unknown, pfx: string, cx: unknown): unknown {
  if ((!pairp(ds))) {
    return true;
  } else {
    const d = head(ds);
    if ((al_truthy(xaeT12sDefHeadP(xaeT12sHd(d))) &&
      pairp(tail(d)) &&
      al_truthy(xaeT12sNm(head(tail(d)))) &&
      pairp(tail(tail(d))))) {
      xaeT12cChkDef((pfx + xaeT12sNm(head(tail(d)))), nth(2n, d), tail(tail(tail(d))), new Map(), true, cx);
    } else {
      true;
    }
    return xaeT12cChkImplDefs(tail(ds), pfx, cx);
  }
}

