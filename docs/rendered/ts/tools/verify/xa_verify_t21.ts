// [Alien pure view (ts) | 282 fns, 0 structs | 0 effectful]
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

/** Short-circuiting Result binder `(cons ok val)` local to this shard, so it depends on no tool's macro. */
// macro
export function xat21LetOk(bnds: unknown, ...body: readonly unknown[]): unknown {
  if ((bnds === null)) {
    if ((tail(body) === null)) {
      return head(body);
    } else {
      return [sym("progn"), ...body];
    }
  } else {
    const b = head(bnds);
    return [sym("let"), [[sym("res#"), nth(1n, b)]], [sym("if"), [sym("null"), [sym("car"), sym("res#")]], sym("res#"), [sym("let"), [[head(b), [sym("cdr"), sym("res#")]]], [sym("xat21-let-ok"), tail(bnds), ...body]]]];
  }
}

/** Canonical lowercase spelling of a symbol or type, the key of every table in this shard. */
export function xat21Lc(x: unknown): unknown {
  return stringDowncase((symbolp(x) ? al_str(x) : formatSexp(x)));
}

/** Length of a proper list, or -1 for an improper one. */
export function xat21PlenLoop(xs: unknown, n: bigint): bigint {
  if ((xs === null)) {
    return n;
  } else if (pairp(xs)) {
    return xat21PlenLoop(tail(xs), al_wrap((n + 1n)));
  } else {
    return -1n;
  }
}

/** Length of a proper list, or -1. */
export function xat21Plen(xs: unknown): bigint {
  return xat21PlenLoop(xs, 0n);
}

/** True for a proper list (nil included). */
export function xat21PlistP(xs: unknown): boolean {
  return al_bool((xat21Plen(xs) >= 0n));
}

/** True for a non-nil symbol other than `t`. */
export function xat21NameP(x: unknown): boolean {
  return (symbolp(x) && (al_bool((!(x === null))) && al_bool((!(al_eq(x, true))))));
}

/** True when `x` is the symbol spelled `name` (case-insensitively). */
export function xat21Is(x: unknown, name: string): boolean {
  return (al_truthy(xat21NameP(x)) ? al_equal(xat21Lc(x), name) : null);
}

/** True when a form is a proper list headed by the symbol spelled `name`. */
export function xat21FormP(f: unknown, name: string): boolean {
  return (pairp(f) ? (al_truthy(xat21PlistP(f)) ? xat21Is(head(f), name) : null) : null);
}

/** True for a `def`-family head. */
export function xat21DefHeadP(h: unknown): boolean {
  return al_or(
    xat21Is(h, "def"),
    () => al_or(xat21Is(h, "defun"), () => al_or(xat21Is(h, "def-"), () => xat21Is(h, "defun-local")))
  );
}

/**
 * True for an effect symbol `!e` / `!io` (never the unique sigil `!T` of a type: those are lists or longer names
 * the caller never passes here).
 */
export function xat21EffSymP(x: unknown): boolean {
  return (al_truthy(xat21NameP(x)) ? stringEqAt(xat21Lc(x), 0n, "!") : null);
}

/** True for an effect clause: an effect symbol or a non-empty proper list of them. */
export function xat21EffClauseP(x: unknown): boolean {
  if (al_truthy(xat21EffSymP(x))) {
    return true;
  } else if ((pairp(x) && al_truthy(xat21PlistP(x)))) {
    return xat21AllEffP(x);
  } else {
    return null;
  }
}

/** True when every element of a proper list is an effect symbol. */
export function xat21AllEffP(xs: unknown): boolean {
  if ((xs === null)) {
    return true;
  } else if (al_truthy(xat21EffSymP(head(xs)))) {
    return xat21AllEffP(tail(xs));
  } else {
    return null;
  }
}

/** True when an effect clause names only `!pure`. */
export function xat21PureClauseP(x: unknown): boolean {
  if ((x === null)) {
    return true;
  } else if (al_truthy(xat21EffSymP(x))) {
    return al_equal(xat21Lc(x), "!pure");
  } else if (pairp(x)) {
    return (al_truthy(xat21PureClauseP(head(x))) ? xat21PureClauseP(tail(x)) : null);
  } else {
    return null;
  }
}

/** Append two proper lists. */
export function xat21App(a: unknown, b: unknown): unknown {
  if ((a === null)) {
    return b;
  } else {
    return append(a, b);
  }
}

/** Membership of a string in a list of strings. */
export function xat21SmemP(s: string, xs: unknown): boolean {
  if ((xs === null)) {
    return null;
  } else if (al_equal(s, head(xs))) {
    return true;
  } else {
    return xat21SmemP(s, tail(xs));
  }
}

/** Add a string to a list unless present, keeping first-seen order (the list is built reversed). */
export function xat21Sadd(s: string, xs: unknown): unknown {
  if (al_truthy(xat21SmemP(s, xs))) {
    return xs;
  } else {
    return cons(s, xs);
  }
}

/** Hex digit of a nibble. */
export function xat21Hex(v: bigint): string {
  return al_sub("0123456789abcdef", v, al_wrap((v + 1n)));
}

/** Injective z-encoding loop: `[a-y0-9]` kept, every other byte (`z` included) written `z` plus two hex digits. */
export function xat21ZencLoop(s: string, i: bigint, n: bigint, acc: string): string {
  if ((i >= n)) {
    return acc;
  } else {
    const c = al_at(s, i);
    return xat21ZencLoop(s, al_wrap((i + 1n)), n, (acc + (
      (((c >= 97n) && (c <= 121n)) || ((c >= 48n) && (c <= 57n)))
        ? al_sub(s, i, al_wrap((i + 1n)))
        : ("z" + xat21Hex(al_wrap(al_div(c, 16n))) + xat21Hex(al_mod(c, 16n)))
    )));
  }
}

/** Module-qualified z-encoding of a lowercased name or type key (`a/Point` and `b/Point` never collide). */
export function xat21Zenc(s: string): string {
  return xat21ZencLoop(s, 0n, al_len(s), "");
}

/** Leading clauses `(requires ...)` / `(ensures ...)` / `(decreases ...)` of a body, as a list. */
export function xat21Contracts(body: unknown, acc: unknown): unknown {
  if ((pairp(body) &&
    pairp(head(body)) &&
    (al_truthy(xat21Is(head(head(body)), "requires")) ||
      al_truthy(xat21Is(head(head(body)), "ensures")) ||
      al_truthy(xat21Is(head(head(body)), "decreases"))))) {
    return xat21Contracts(tail(body), cons(head(body), acc));
  } else {
    return reverse(acc);
  }
}

/** Requires/ensures clauses only (a wrapper re-states them; termination stays with the impl). */
export function xat21ReqEns(cs: unknown, acc: unknown): unknown {
  if ((cs === null)) {
    return reverse(acc);
  } else if (al_truthy(xat21Is(head(head(cs)), "decreases"))) {
    return xat21ReqEns(tail(cs), acc);
  } else {
    return xat21ReqEns(tail(cs), cons(head(cs), acc));
  }
}

/** True when a contract list carries a `decreases` clause. */
export function xat21HasDecreasesP(cs: unknown): boolean {
  if ((cs === null)) {
    return null;
  } else if (al_truthy(xat21Is(head(head(cs)), "decreases"))) {
    return true;
  } else {
    return xat21HasDecreasesP(tail(cs));
  }
}

/** Split a `def` form `(def name params [-> R] [effects] body...)` into `(vec name params ret effects body)`. */
export function xat21SplitDef(f: unknown): unknown {
  const nm = (pairp(nth(1n, f)) ? head(nth(1n, f)) : nth(1n, f));
  const r0 = tail(tail(tail(f)));
  const hasRet = (pairp(r0) ? (al_truthy(xat21Is(head(r0), "->")) ? pairp(tail(r0)) : null) : null);
  const ret = (al_truthy(hasRet) ? head(tail(r0)) : null);
  const r1 = (al_truthy(hasRet) ? tail(tail(r0)) : r0);
  const hasEff = (pairp(r1) ? (pairp(tail(r1)) ? xat21EffClauseP(head(r1)) : null) : null);
  const eff = (al_truthy(hasEff) ? head(r1) : null);
  const body = (al_truthy(hasEff) ? tail(r1) : r1);
  return [nm, nth(2n, f), ret, eff, body];
}

/**
 * Header type variables of a generic def `(def (name a b :where ...) ...)`: the symbols before any keyword,
 * effect variables excluded.
 */
export function xat21HdrTvs(hdr: unknown, acc: unknown): unknown {
  if ((!pairp(hdr))) {
    return reverse(acc);
  } else if ((al_truthy(xat21NameP(head(hdr))) && al_truthy(stringEqAt(xat21Lc(head(hdr)), 0n, ":")))) {
    return reverse(acc);
  } else if (al_truthy(xat21EffSymP(head(hdr)))) {
    return xat21HdrTvs(tail(hdr), acc);
  } else if (al_truthy(xat21NameP(head(hdr)))) {
    return xat21HdrTvs(tail(hdr), cons(xat21Lc(head(hdr)), acc));
  } else if ((pairp(head(hdr)) && al_truthy(xat21NameP(head(head(hdr)))))) {
    return xat21HdrTvs(tail(hdr), cons(xat21Lc(head(head(hdr))), acc));
  } else {
    return xat21HdrTvs(tail(hdr), acc);
  }
}

/** Name and type of one parameter spec: `x`, `(x T)` or `(x T pred)`; `(cons name type-or-nil)`. */
export function xat21Param(p: unknown): unknown {
  if (al_truthy(xat21NameP(p))) {
    return cons(p, null);
  } else if ((pairp(p) && al_truthy(xat21NameP(head(p))) && pairp(tail(p)))) {
    return cons(head(p), head(tail(p)));
  } else if ((pairp(p) && al_truthy(xat21NameP(head(p))))) {
    return cons(head(p), null);
  } else {
    return cons(null, null);
  }
}

/** Symbols mentioned anywhere in a tree (quoted data included: freshness must avoid every spelling). */
export function xat21SymsLoop(stk: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else if (pairp(head(stk))) {
    return xat21SymsLoop(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), acc);
  } else if (al_truthy(xat21NameP(head(stk)))) {
    return xat21SymsLoop(tail(stk), mapPut(acc, xat21Lc(head(stk)), true));
  } else {
    return xat21SymsLoop(tail(stk), acc);
  }
}

/** Set (map) of every lowercased symbol spelling in a tree. */
export function xat21Syms(tree: unknown): unknown {
  return xat21SymsLoop([tree], new Map());
}

/** Fresh name `<base><k>` absent from a symbol set. */
export function xat21Fresh(base: string, used: unknown, k: bigint): string {
  const s = (base + al_str(k));
  if (used.has(s)) {
    return xat21Fresh(base, used, al_wrap((k + 1n)));
  } else {
    return s;
  }
}

/**
 * Method record of a trait signature item `(m params -> R [effects] contracts...)`:
 * `(vec name params ret effects contracts default-p)`.
 */
export function xat21ParseSig(it: unknown): unknown {
  const r0 = tail(tail(it));
  const hasRet = (pairp(r0) ? (al_truthy(xat21Is(head(r0), "->")) ? pairp(tail(r0)) : null) : null);
  const ret = (al_truthy(hasRet) ? head(tail(r0)) : null);
  const r1 = (al_truthy(hasRet) ? tail(tail(r0)) : r0);
  const hasEff = (pairp(r1) ? xat21EffClauseP(head(r1)) : null);
  const eff = (al_truthy(hasEff) ? head(r1) : null);
  const cs = (al_truthy(hasEff) ? tail(r1) : r1);
  return [head(it), nth(1n, it), ret, eff, xat21Contracts(cs, null), null];
}

/** Method record of a trait default method `(def m params ...)`. */
export function xat21ParseDefault(it: unknown): unknown {
  const sd = xat21SplitDef(it);
  return [
    al_at(sd, 0n),
    al_at(sd, 1n),
    al_at(sd, 2n),
    al_at(sd, 3n),
    xat21Contracts(al_at(sd, 4n), null),
    true
  ];
}

/** Walk trait items, accumulating `(vec supers methods assocs)`; `in-super` consumes super specs after `:super`. */
export function xat21TraitItems(its: unknown, inSuper: unknown, sups: unknown, ms: unknown, asc: unknown): unknown {
  if ((!pairp(its))) {
    return [reverse(sups), reverse(ms), reverse(asc)];
  } else {
    const it = head(its);
    if (al_truthy(xat21Is(it, ":super"))) {
      return xat21TraitItems(tail(its), true, sups, ms, asc);
    } else if ((pairp(it) && al_truthy(xat21Is(head(it), ":type")) && pairp(tail(it)))) {
      return xat21TraitItems(tail(its), null, sups, ms, cons(xat21Lc(head(tail(it))), asc));
    } else if ((pairp(it) && al_truthy(xat21DefHeadP(head(it))))) {
      return xat21TraitItems(tail(its), null, sups, cons(xat21ParseDefault(it), ms), asc);
    } else if ((al_truthy(inSuper) &&
      pairp(it) &&
      al_truthy(xat21NameP(head(it))) &&
      pairp(tail(it)) &&
      al_truthy(xat21NameP(head(tail(it)))))) {
      return xat21TraitItems(tail(its), true, cons(xat21Lc(head(it)), sups), ms, asc);
    } else if ((pairp(it) &&
      al_truthy(xat21NameP(head(it))) &&
      pairp(tail(it)) &&
      al_truthy(xat21PlistP(head(tail(it)))))) {
      return xat21TraitItems(tail(its), null, sups, cons(xat21ParseSig(it), ms), asc);
    } else {
      return xat21TraitItems(tail(its), null, sups, ms, asc);
    }
  }
}

/** Trait record `(vec name tvar-lc effect-params supers methods assocs form)` of `(trait (Name a !e ...) ...)`. */
export function xat21ParseTrait(f: unknown): unknown {
  const hdr = nth(1n, f);
  const r = xat21TraitItems(tail(tail(f)), null, null, null, null);
  return [
    head(hdr),
    xat21Lc(head(tail(hdr))),
    xat21EffsOf(tail(tail(hdr)), null),
    al_at(r, 0n),
    al_at(r, 1n),
    al_at(r, 2n),
    f
  ];
}

/** Lowercased effect symbols of a header tail. */
export function xat21EffsOf(xs: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return reverse(acc);
  } else if (al_truthy(xat21EffSymP(head(xs)))) {
    return xat21EffsOf(tail(xs), cons(xat21Lc(head(xs)), acc));
  } else {
    return xat21EffsOf(tail(xs), acc);
  }
}

/** Impl items: `(cons assoc-map method-defs)`. */
export function xat21ImplItems(its: unknown, am: unknown, ds: unknown): unknown {
  if ((!pairp(its))) {
    return cons(am, reverse(ds));
  } else if ((pairp(head(its)) &&
    al_truthy(xat21Is(head(head(its)), ":type")) &&
    (xat21Plen(head(its)) >= 3n))) {
    return xat21ImplItems(tail(its), mapPut(am, xat21Lc(nth(1n, head(its))), nth(2n, head(its))), ds);
  } else if ((pairp(head(its)) && al_truthy(xat21DefHeadP(head(head(its)))))) {
    return xat21ImplItems(tail(its), am, cons(head(its), ds));
  } else {
    return xat21ImplItems(tail(its), am, ds);
  }
}

/** True when an impl method definition declares a non-pure effect clause. */
export function xat21DefsImpureP(ds: unknown): boolean {
  if ((ds === null)) {
    return null;
  } else if ((!(al_truthy(xat21PureClauseP(al_at(xat21SplitDef(head(ds)), 3n)))))) {
    return true;
  } else {
    return xat21DefsImpureP(tail(ds));
  }
}

/**
 * Impl record `(vec trait-lc type type-key effect-args assoc-map defs pimpl-p form impure-p)`, or nil when the
 * form names no known trait. A parameterized impl `(impl (a :where ...) (T (Bx a)) ...)` is flagged pimpl.
 */
export function xat21ParseImpl(f: unknown, traits: unknown): unknown {
  const h1 = nth(1n, f);
  const conc = (
    pairp(h1)
      ? (al_truthy(xat21NameP(head(h1))) ? al_bool(traits.has(xat21Lc(head(h1)))) : null)
      : null
  );
  const hdr = (al_truthy(conc) ? h1 : nth(2n, f));
  const its = (al_truthy(conc) ? tail(tail(f)) : tail(tail(tail(f))));
  if ((!(pairp(hdr) &&
    al_truthy(xat21NameP(head(hdr))) &&
    traits.has(xat21Lc(head(hdr))) &&
    pairp(tail(hdr))))) {
    return null;
  } else {
    const ia = xat21ImplItems(its, new Map(), null);
    const effs = tail(tail(hdr));
    return [
      xat21Lc(head(hdr)),
      head(tail(hdr)),
      xat21Lc(head(tail(hdr))),
      effs,
      head(ia),
      tail(ia),
      al_bool((!al_truthy(conc))),
      f,
      ((!al_truthy(xat21PureClauseP(effs))) ? true : xat21DefsImpureP(tail(ia)))
    ];
  }
}

/** Name and type parameters of a declaration header `Name` or `(Name a ...)`. */
export function xat21DeclHdr(h: unknown): unknown {
  if (pairp(h)) {
    return cons(head(h), xat21HdrTvs(tail(h), null));
  } else {
    return cons(h, null);
  }
}

/** Field types of struct fields (`(f T)` or a bare `f`, typed `any`). */
export function xat21FieldTys(fs: unknown, acc: unknown): unknown {
  if ((!pairp(fs))) {
    return reverse(acc);
  } else if ((pairp(head(fs)) && pairp(tail(head(fs))))) {
    return xat21FieldTys(tail(fs), cons(head(tail(head(fs))), acc));
  } else if (al_truthy(xat21NameP(head(fs)))) {
    return xat21FieldTys(tail(fs), cons(sym("any"), acc));
  } else {
    return xat21FieldTys(tail(fs), acc);
  }
}

/** Variant table of a `data` declaration: ctor-lc -> field types. */
export function xat21Variants(vs: unknown, acc: unknown): unknown {
  if ((!pairp(vs))) {
    return acc;
  } else if (al_truthy(xat21NameP(head(vs)))) {
    return xat21Variants(tail(vs), mapPut(acc, xat21Lc(head(vs)), null));
  } else if ((pairp(head(vs)) && al_truthy(xat21NameP(head(head(vs)))))) {
    return xat21Variants(tail(vs), mapPut(acc, xat21Lc(head(head(vs))), xat21FieldTys(tail(head(vs)), null)));
  } else {
    return xat21Variants(tail(vs), acc);
  }
}

/**
 * Candidate maker names of a struct: `make-S`, plus `<q>/make-<s>` and `<q>__make-<s>` at every qualifier split,
 * covering both module flatteners (`m/S` in alien-lean, `m__S` in alien-verify). A user def of the same name wins in
 * `xat21-tyof-call`, so a candidate never overrides a declared return type.
 */
export function xat21MakerNames(nlc: string, i: bigint, acc: unknown): unknown {
  if ((i >= al_len(nlc))) {
    return acc;
  } else if ((al_at(nlc, i) === 47n)) {
    return xat21MakerNames(nlc, al_wrap((i + 1n)), cons(
      (al_sub(nlc, 0n, al_wrap((i + 1n))) + "make-" + al_sub(nlc, al_wrap((i + 1n)), al_len(nlc))),
      acc
    ));
  } else if ((al_truthy(stringEqAt(nlc, i, "__")) && (i > 0n) && (al_wrap((i + 2n)) < al_len(nlc)))) {
    return xat21MakerNames(nlc, al_wrap((i + 1n)), cons(
      (al_sub(nlc, 0n, al_wrap((i + 2n))) + "make-" + al_sub(nlc, al_wrap((i + 2n)), al_len(nlc))),
      acc
    ));
  } else {
    return xat21MakerNames(nlc, al_wrap((i + 1n)), acc);
  }
}

/** Register maker candidates. */
export function xat21AddMakers(ns: unknown, nlc: unknown, acc: unknown): unknown {
  if ((ns === null)) {
    return acc;
  } else {
    return xat21AddMakers(tail(ns), nlc, mapPut(acc, head(ns), nlc));
  }
}

/** Index of the last `/` in a string, or -1. */
export function xat21LastSlash(s: string, i: bigint, last: bigint): bigint {
  if ((i >= al_len(s))) {
    return last;
  } else if ((al_at(s, i) === 47n)) {
    return xat21LastSlash(s, al_wrap((i + 1n)), i);
  } else {
    return xat21LastSlash(s, al_wrap((i + 1n)), last);
  }
}

/**
 * Fresh empty declaration table:
 * 0 traits, 1 impls (list), 2 structs, 3 datas, 4 aliases, 5 defs, 6 makers, 7 ctors, 8 method->trait,
 * 9 nominal aliases (Wave-T21 newtypes over a scalar, kept as their own type keys).
 */
export function xat21EmptySt(): unknown {
  return [
    new Map(),
    null,
    new Map(),
    new Map(),
    new Map(),
    new Map(),
    new Map(),
    new Map(),
    new Map(),
    new Map()
  ];
}

/** Register one trait and its method names. */
export function xat21AddTrait(st: unknown, f: unknown): unknown {
  const tr = xat21ParseTrait(f);
  const tlc = xat21Lc(al_at(tr, 0n));
  return mapPut(mapPut(st, 0n, mapPut(al_at(st, 0n), tlc, tr)), 8n, xat21AddMnames(al_at(tr, 4n), tlc, al_at(st, 8n)));
}

/** Map each method name of a trait to the trait. */
export function xat21AddMnames(ms: unknown, tlc: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    return acc;
  } else {
    return xat21AddMnames(tail(ms), tlc, mapPut(acc, xat21Lc(al_at(head(ms), 0n)), tlc));
  }
}

/** Register one struct, data or alias declaration. */
export function xat21AddType(st: unknown, f: unknown): unknown {
  const hd = xat21DeclHdr(nth(1n, f));
  const nlc = xat21Lc(head(hd));
  if ((al_truthy(xat21Is(head(f), "struct")) || al_truthy(xat21Is(head(f), "defstruct")))) {
    return mapPut(mapPut(st, 2n, mapPut(al_at(st, 2n), nlc, [head(hd), tail(hd), xat21FieldTys(tail(tail(f)), null)])), 6n, xat21AddMakers(xat21MakerNames(nlc, 0n, [("make-" + nlc)]), nlc, al_at(st, 6n)));
  } else if (al_truthy(xat21Is(head(f), "data"))) {
    const vm = xat21Variants(tail(tail(f)), new Map());
    return mapPut(mapPut(st, 3n, mapPut(al_at(st, 3n), nlc, [head(hd), tail(hd), vm])), 7n, xat21AddCtors(mapKeys(vm), nlc, al_at(st, 7n)));
  } else {
    return mapPut(st, 4n, mapPut(al_at(st, 4n), nlc, [head(hd), tail(hd), nth(2n, f)]));
  }
}

/** Map every constructor of a data type to the type. */
export function xat21AddCtors(ks: unknown, nlc: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    return xat21AddCtors(tail(ks), nlc, mapPut(acc, head(ks), nlc));
  }
}

/** Register one top-level def: `(vec name tvars params ret)`. */
export function xat21AddDef(st: unknown, f: unknown): unknown {
  const sd = xat21SplitDef(f);
  const tvs = (pairp(nth(1n, f)) ? xat21HdrTvs(tail(nth(1n, f)), null) : null);
  if (al_truthy(xat21NameP(al_at(sd, 0n)))) {
    return mapPut(st, 5n, mapPut(al_at(st, 5n), xat21Lc(al_at(sd, 0n)), [al_at(sd, 0n), tvs, al_at(sd, 1n), al_at(sd, 2n)]));
  } else {
    return st;
  }
}

/** First pass: traits and types (impls need the trait table). */
export function xat21CollectA(forms: unknown, st: unknown): unknown {
  if ((forms === null)) {
    return st;
  } else {
    const f = head(forms);
    return xat21CollectA(tail(forms), ((!(pairp(f) && al_truthy(xat21PlistP(f)) && pairp(tail(f)))) ? st : ((al_truthy(xat21Is(head(f), "trait")) &&
      pairp(nth(1n, f)) &&
      al_truthy(xat21NameP(head(nth(1n, f))))) ? xat21AddTrait(st, f) : ((al_truthy(xat21Is(head(f), "struct")) ||
      al_truthy(xat21Is(head(f), "defstruct")) ||
      al_truthy(xat21Is(head(f), "data")) ||
      (al_truthy(xat21Is(head(f), "type")) && (xat21Plen(f) === 3n))) ? xat21AddType(st, f) : (al_truthy(xat21DefHeadP(head(f))) ? xat21AddDef(st, f) : st)))));
  }
}

/** Second pass: impls. */
export function xat21CollectB(forms: unknown, st: unknown): unknown {
  if ((forms === null)) {
    return mapPut(st, 1n, reverse(al_at(st, 1n)));
  } else {
    const f = head(forms);
    const ir = (al_truthy(xat21FormP(f, "impl")) ? xat21ParseImpl(f, al_at(st, 0n)) : null);
    return xat21CollectB(tail(forms), ((ir === null) ? st : mapPut(st, 1n, cons(ir, al_at(st, 1n)))));
  }
}

/** Declaration table of a flattened program. */
export function xat21Collect(forms: unknown): unknown {
  return xat21CollectNt(forms, new Map());
}

/**
 * Declaration table of a flattened program whose 0-arity aliases named in `nts` are nominal newtypes: they keep
 * their own type key (never expanded to the base) and count as ground, so dispatch matches the compiler's.
 */
export function xat21CollectNt(forms: unknown, nts: unknown): unknown {
  return xat21CollectB(forms, xat21CollectA(forms, mapPut(xat21EmptySt(), 9n, nts)));
}

/** Base of an inline-refined spelling: `(T pred)` and `(T b pred ...)` read as `T`; anything else unchanged. */
export function xat21Unrefine(ty: unknown): unknown {
  if ((!(pairp(ty) && al_truthy(xat21PlistP(ty)) && al_truthy(xat21NameP(head(ty))) && pairp(tail(ty))))) {
    return ty;
  } else if (((xat21Plen(ty) === 2n) &&
    pairp(head(tail(ty))) &&
    al_truthy(xat21NameP(head(head(tail(ty))))) &&
    (!al_truthy(xat21TypeHeadP(head(head(tail(ty)))))))) {
    return head(ty);
  } else if (((xat21Plen(ty) >= 3n) && al_truthy(xat21NameP(head(tail(ty)))) && pairp(nth(2n, ty)))) {
    return head(ty);
  } else {
    return ty;
  }
}

/** Container and type-constructor heads, which never start a refinement. */
export function xat21TypeHeadP(h: unknown): boolean {
  const s = xat21Lc(h);
  return (
    al_equal(s, "list") ||
    (
      al_equal(s, "vec") ||
      (
        al_equal(s, "map") ||
        (
          al_equal(s, "pvec") ||
          (
            al_equal(s, "set") ||
            (
              al_equal(s, "?") ||
              (
                al_equal(s, "or") ||
                (
                  al_equal(s, "fn") ||
                  (
                    al_equal(s, "dyn") ||
                    (
                      al_equal(s, "record") ||
                      (
                        al_equal(s, "tuple") ||
                        (
                          al_equal(s, "values") ||
                          (
                            al_equal(s, "pair") ||
                            (
                              al_equal(s, "i64-vec") ||
                              (al_equal(s, "f64-vec") || (al_equal(s, "u8-vec") || al_equal(s, "and")))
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

/** Normalize a type: expand 0-arity aliases (refined aliases to their base), recursively, with bounded fuel. */
export function xat21NormTy(ty: unknown, st: unknown, fuel: bigint): unknown {
  if ((fuel <= 0n)) {
    return ty;
  } else if (al_truthy(xat21NameP(ty))) {
    const a = al_map_get_or(al_at(st, 4n), xat21Lc(ty), null);
    if (((!(a === null)) && (al_at(a, 1n) === null) && (!((al_at(st, 9n)).has(xat21Lc(ty)))))) {
      return xat21NormTy(xat21Unrefine(al_at(a, 2n)), st, al_wrap((fuel - 1n)));
    } else {
      return ty;
    }
  } else if ((pairp(ty) &&
    al_truthy(xat21PlistP(ty)) &&
    al_truthy(xat21NameP(head(ty))) &&
    (al_at(st, 4n)).has(xat21Lc(head(ty))) &&
    (!(al_at(((al_at(st, 4n)).get(xat21Lc(head(ty))) ?? null), 1n) === null)))) {
    const a = ((al_at(st, 4n)).get(xat21Lc(head(ty))) ?? null);
    return xat21NormTy(xat21SubstTy(xat21Unrefine(al_at(a, 2n)), xat21ZipSm(al_at(a, 1n), tail(ty), new Map())), st, al_wrap((fuel - 1n)));
  } else if ((pairp(ty) && al_truthy(xat21PlistP(ty)) && (!(al_truthy(xat21Is(head(ty), "dyn")))))) {
    return xat21NormList(ty, st, al_wrap((fuel - 1n)), null);
  } else {
    return ty;
  }
}

/** Normalize every element of a type list. */
export function xat21NormList(xs: unknown, st: unknown, fuel: bigint, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xat21NormList(tail(xs), st, fuel, cons(xat21NormTy(head(xs), st, fuel), acc));
  }
}

/** Canonical key of a type after alias normalization. */
export function xat21TyKey(ty: unknown, st: unknown): string {
  return xat21Lc(xat21NormTy(ty, st, 16n));
}

/** First symbol of a type that is a type variable in `tvs` (a map of lowercased names), or nil. */
export function xat21TyTvar(ty: unknown, tvs: unknown): unknown {
  if (al_truthy(xat21NameP(ty))) {
    if (tvs.has(xat21Lc(ty))) {
      return xat21Lc(ty);
    } else {
      return null;
    }
  } else if (pairp(ty)) {
    const a = xat21TyTvar(head(ty), tvs);
    if ((a === null)) {
      return xat21TyTvar(tail(ty), tvs);
    } else {
      return a;
    }
  } else {
    return null;
  }
}

/** Map of a list of lowercased names. */
export function xat21SetOf(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xat21SetOf(tail(xs), mapPut(acc, head(xs), true));
  }
}

/** Substitute type variables (lowercased keys of `sm`) in a type. */
export function xat21SubstTy(ty: unknown, sm: unknown): unknown {
  if (al_truthy(xat21NameP(ty))) {
    return al_map_get_or(sm, xat21Lc(ty), ty);
  } else if (pairp(ty)) {
    return cons(xat21SubstTy(head(ty), sm), xat21SubstTy(tail(ty), sm));
  } else {
    return ty;
  }
}

/** Zip type parameters with arguments into a substitution map. */
export function xat21ZipSm(ps: unknown, as: unknown, acc: unknown): unknown {
  if (((ps === null) || (!pairp(as)))) {
    return acc;
  } else {
    return xat21ZipSm(tail(ps), tail(as), mapPut(acc, head(ps), head(as)));
  }
}

/**
 * D5 scan: the first of "dyn", "fn" or "any" a packed type mentions through its fields, elements, aliases and
 * nested declarations (bounded), or nil.
 */
export function xat21TyBad(ty: unknown, st: unknown, seen: unknown, fuel: bigint): unknown {
  if ((fuel <= 0n)) {
    return "any";
  } else if ((ty === null)) {
    return null;
  } else if (al_truthy(xat21NameP(ty))) {
    return xat21NameBad(xat21Lc(ty), null, st, seen, fuel);
  } else if ((!pairp(ty))) {
    return null;
  } else if (al_truthy(xat21Is(head(ty), "dyn"))) {
    return "dyn";
  } else if (al_truthy(xat21Is(head(ty), "fn"))) {
    return "fn";
  } else if ((al_truthy(xat21NameP(head(ty))) &&
    ((al_at(st, 2n)).has(xat21Lc(head(ty))) ||
      (al_at(st, 3n)).has(xat21Lc(head(ty))) ||
      (al_at(st, 4n)).has(xat21Lc(head(ty)))))) {
    const a = xat21ListBad(tail(ty), st, seen, fuel);
    if ((a === null)) {
      return xat21NameBad(xat21Lc(head(ty)), tail(ty), st, seen, fuel);
    } else {
      return a;
    }
  } else {
    return xat21ListBad(ty, st, seen, fuel);
  }
}

/** D5 scan of a list of types. */
export function xat21ListBad(xs: unknown, st: unknown, seen: unknown, fuel: bigint): unknown {
  if ((!pairp(xs))) {
    return null;
  } else {
    const a = xat21TyBad(head(xs), st, seen, al_wrap((fuel - 1n)));
    if ((a === null)) {
      return xat21ListBad(tail(xs), st, seen, fuel);
    } else {
      return a;
    }
  }
}

/** D5 scan of a declared name applied to `args`: struct fields, data variant fields and alias targets. */
export function xat21NameBad(nlc: string, args: unknown, st: unknown, seen: unknown, fuel: bigint): unknown {
  if (al_equal(nlc, "any")) {
    return "any";
  } else if (al_equal(nlc, "fn")) {
    return "fn";
  } else if (seen.has(nlc)) {
    return null;
  } else if ((al_at(st, 2n)).has(nlc)) {
    const s = ((al_at(st, 2n)).get(nlc) ?? null);
    return xat21ListBad(xat21SubstTy(al_at(s, 2n), xat21ZipSm(al_at(s, 1n), args, new Map())), st, mapPut(seen, nlc, true), al_wrap((fuel - 1n)));
  } else if ((al_at(st, 3n)).has(nlc)) {
    const d = ((al_at(st, 3n)).get(nlc) ?? null);
    return xat21VarsBad(mapKeys(al_at(d, 2n)), al_at(d, 2n), xat21ZipSm(al_at(d, 1n), args, new Map()), st, mapPut(seen, nlc, true), al_wrap((fuel - 1n)));
  } else if ((al_at(st, 4n)).has(nlc)) {
    const a = ((al_at(st, 4n)).get(nlc) ?? null);
    return xat21TyBad(xat21SubstTy(xat21Unrefine(al_at(a, 2n)), xat21ZipSm(al_at(a, 1n), args, new Map())), st, mapPut(seen, nlc, true), al_wrap((fuel - 1n)));
  } else {
    return null;
  }
}

/** D5 scan of data variants. */
export function xat21VarsBad(ks: unknown, vm: unknown, sm: unknown, st: unknown, seen: unknown, fuel: bigint): unknown {
  if ((ks === null)) {
    return null;
  } else {
    const a = xat21ListBad(xat21SubstTy((vm.get(head(ks)) ?? null), sm), st, seen, fuel);
    if ((a === null)) {
      return xat21VarsBad(tail(ks), vm, sm, st, seen, fuel);
    } else {
      return a;
    }
  }
}

/** Supertrait closure of a trait in depth-first pre-order with first-visit de-duplication (Wave-T18 B8). */
export function xat21Closure(stk: unknown, st: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return reverse(acc);
  } else if (al_truthy(xat21SmemP(head(stk), acc))) {
    return xat21Closure(tail(stk), st, acc);
  } else {
    const tr = al_map_get_or(al_at(st, 0n), head(stk), null);
    return xat21Closure(xat21App(((tr === null) ? null : al_at(tr, 3n)), tail(stk)), st, cons(head(stk), acc));
  }
}

/** Associated-type names of a trait closure, in walk order. */
export function xat21ClosureAssocs(tls: unknown, st: unknown, acc: unknown): unknown {
  if ((tls === null)) {
    return reverse(acc);
  } else {
    const tr = al_map_get_or(al_at(st, 0n), head(tls), null);
    return xat21ClosureAssocs(tail(tls), st, ((tr === null) ? acc : xat21App(reverse(al_at(tr, 5n)), acc)));
  }
}

/** Parse a dyn spec `T` or `(T E ... (= (A) Ty) ...)` into `(vec trait-lc effects assoc-map)`. */
export function xat21Spec(spec: unknown): unknown {
  if (pairp(spec)) {
    return [xat21Lc(head(spec)), xat21SpecEffs(tail(spec), null), xat21SpecAssocs(tail(spec), new Map())];
  } else {
    return [xat21Lc(spec), null, new Map()];
  }
}

/**
 * Effect arguments of a dyn spec tail, one per effect parameter and kept raw: every tail element that is not an
 * associated-type binding `(= (A) T)`, so a nested effect list such as `((!fs))` is never dropped.
 */
export function xat21SpecEffs(xs: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return reverse(acc);
  } else if ((pairp(head(xs)) && al_truthy(xat21Is(head(head(xs)), "=")))) {
    return xat21SpecEffs(tail(xs), acc);
  } else {
    return xat21SpecEffs(tail(xs), cons(head(xs), acc));
  }
}

/** Concrete effect names the variance filter understands (`!pure` included). */
export function xat21KnownEffectP(s: string): boolean {
  return (
    al_equal(s, "!pure") ||
    (
      al_equal(s, "!io") ||
      (
        al_equal(s, "!fs") ||
        (
          al_equal(s, "!fs-ro") ||
          (
            al_equal(s, "!fs-rw") ||
            (
              al_equal(s, "!net") ||
              (
                al_equal(s, "!exec") ||
                (
                  al_equal(s, "!actors") ||
                  (al_equal(s, "!jit") || (al_equal(s, "!try") || (al_equal(s, "!dyn") || al_equal(s, "!ffi"))))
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
 * True when an effect argument is provably `!pure`: absent, or (nested lists of) `!pure` only. An effect variable,
 * an unknown name or any other shape is not provably pure, so the variance filter then excludes nothing.
 */
export function xat21ProvablyPureP(x: unknown): boolean {
  if ((x === null)) {
    return true;
  } else if (al_truthy(xat21NameP(x))) {
    return al_equal(xat21Lc(x), "!pure");
  } else if (stringp(x)) {
    return al_equal(x, "!pure");
  } else if (pairp(x)) {
    return (al_truthy(xat21ProvablyPureP(head(x))) ? xat21ProvablyPureP(tail(x)) : null);
  } else {
    return null;
  }
}

/** True when an impl effect argument names a concrete non-pure effect (anywhere in a nested list). */
export function xat21ConcreteEffectP(x: unknown): boolean {
  if ((x === null)) {
    return null;
  } else if (al_truthy(xat21NameP(x))) {
    return (al_truthy(xat21KnownEffectP(xat21Lc(x))) ? al_bool((!(al_equal(xat21Lc(x), "!pure")))) : null);
  } else if (pairp(x)) {
    return al_or(xat21ConcreteEffectP(head(x)), () => xat21ConcreteEffectP(tail(x)));
  } else {
    return null;
  }
}

/** Associated-type bindings `(= (A) Ty)` of a dyn spec tail. */
export function xat21SpecAssocs(xs: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return acc;
  } else if ((pairp(head(xs)) && al_truthy(xat21Is(head(head(xs)), "=")) && (xat21Plen(head(xs)) === 3n))) {
    const a = nth(1n, head(xs));
    return xat21SpecAssocs(tail(xs), mapPut(acc, xat21Lc((pairp(a) ? head(a) : a)), nth(2n, head(xs))));
  } else {
    return xat21SpecAssocs(tail(xs), acc);
  }
}

/** Canonical associated-type key of a binding map over a trait's closure assocs (declaration order). */
export function xat21Akey(names: unknown, am: unknown, st: unknown, acc: string): string {
  if ((names === null)) {
    return acc;
  } else {
    return xat21Akey(tail(names), am, st, (
      am.has(head(names))
        ? (acc + ";" + head(names) + "=" + xat21TyKey((am.get(head(names)) ?? null), st))
        : acc
    ));
  }
}

/** Group key `trait|assocs` of a parsed spec. */
export function xat21Gkey(sp: unknown, st: unknown): string {
  return (al_at(sp, 0n) + "|" + xat21Akey(xat21ClosureAssocs(xat21Closure([al_at(sp, 0n)], st, null), st, null), al_at(sp, 2n), st, ""));
}

/** Bind one name to a type (nil = unknown) in a scope map. */
export function xat21EnvBind(env: unknown, nm: unknown, ty: unknown): unknown {
  if (al_truthy(xat21NameP(nm))) {
    return mapPut(env, xat21Lc(nm), [ty]);
  } else {
    return env;
  }
}

/** Type stored for a declared parameter or binder type: a `(vec 'tp a)` marker for a type variable in scope. */
export function xat21DeclTy(ty: unknown, tvs: unknown): unknown {
  if ((ty === null)) {
    return null;
  } else if ((al_truthy(xat21NameP(ty)) && tvs.has(xat21Lc(ty)))) {
    return [sym("tp"), xat21Lc(ty)];
  } else {
    return xat21Unrefine(ty);
  }
}

/** Scope of a parameter list. */
export function xat21ParamEnv(ps: unknown, env: unknown, tvs: unknown): unknown {
  if ((!pairp(ps))) {
    return env;
  } else {
    const p = xat21Param(head(ps));
    return xat21ParamEnv(tail(ps), xat21EnvBind(env, head(p), xat21DeclTy(tail(p), tvs)), tvs);
  }
}

/** Forget every variable a `match` pattern binds, typing `(: v T)` binders with `T` and skipping constructor heads. */
export function xat21PatEnv(pat: unknown, env: unknown, tvs: unknown, st: unknown): unknown {
  if ((pairp(pat) &&
    al_truthy(xat21Is(head(pat), ":")) &&
    (xat21Plen(pat) === 3n) &&
    al_truthy(xat21NameP(nth(1n, pat))))) {
    return xat21EnvBind(env, nth(1n, pat), xat21DeclTy(nth(2n, pat), tvs));
  } else if ((pairp(pat) && al_truthy(xat21Is(head(pat), "quote")))) {
    return env;
  } else if ((pairp(pat) && al_truthy(xat21NameP(head(pat))))) {
    return xat21PatListEnv(tail(pat), env, tvs, st);
  } else if (pairp(pat)) {
    return xat21PatEnv(tail(pat), xat21PatEnv(head(pat), env, tvs, st), tvs, st);
  } else if ((al_truthy(xat21NameP(pat)) &&
    (!(al_equal(xat21Lc(pat), "_"))) &&
    (!((al_at(st, 7n)).has(xat21Lc(pat)))))) {
    return xat21EnvBind(env, pat, null);
  } else {
    return env;
  }
}

/** Bind variables across sub-patterns of a compound `match` pattern. */
export function xat21PatListEnv(ps: unknown, env: unknown, tvs: unknown, st: unknown): unknown {
  if ((!pairp(ps))) {
    return env;
  } else {
    return xat21PatListEnv(tail(ps), xat21PatEnv(head(ps), env, tvs, st), tvs, st);
  }
}

/** Bind every name of an `mv-let` / `bind` binder list (with optional `(: v T)` or `(v T)` annotations). */
export function xat21VarsEnv(vs: unknown, env: unknown, tvs: unknown): unknown {
  if ((!pairp(vs))) {
    return env;
  } else if ((pairp(head(vs)) &&
    al_truthy(xat21Is(head(head(vs)), ":")) &&
    (xat21Plen(head(vs)) === 3n) &&
    al_truthy(xat21NameP(nth(1n, head(vs)))))) {
    return xat21VarsEnv(tail(vs), xat21EnvBind(env, nth(1n, head(vs)), xat21DeclTy(nth(2n, head(vs)), tvs)), tvs);
  } else if ((pairp(head(vs)) && al_truthy(xat21NameP(head(head(vs)))) && pairp(tail(head(vs))))) {
    return xat21VarsEnv(tail(vs), xat21EnvBind(env, head(head(vs)), xat21DeclTy(head(tail(head(vs))), tvs)), tvs);
  } else if (al_truthy(xat21NameP(head(vs)))) {
    return xat21VarsEnv(tail(vs), xat21EnvBind(env, head(vs), null), tvs);
  } else {
    return xat21VarsEnv(tail(vs), env, tvs);
  }
}

/** Element type of a `(list T)`, `(vec T)` or `(pvec T)` type, or nil. */
export function xat21ElemTy(ty: unknown): unknown {
  if ((pairp(ty) &&
    (xat21Plen(ty) === 2n) &&
    (al_truthy(xat21Is(head(ty), "list")) ||
      al_truthy(xat21Is(head(ty), "vec")) ||
      al_truthy(xat21Is(head(ty), "pvec"))))) {
    return head(tail(ty));
  } else {
    return null;
  }
}

/**
 * Infer type parameters of a generic constructor from argument types: `(S T1 ...)`, or a `(vec 'tp a)` marker
 * naming the first parameter left unresolved.
 */
export function xat21GenApp(nm: unknown, tps: unknown, ftys: unknown, args: unknown, env: unknown, cx: unknown): unknown {
  const sm = xat21InferTps(ftys, args, env, cx, new Map());
  return xat21GenAppLoop(nm, tps, sm, null);
}

/** Build the instance type or the unresolved marker. */
export function xat21GenAppLoop(nm: unknown, tps: unknown, sm: unknown, acc: unknown): unknown {
  if ((tps === null)) {
    return cons(nm, reverse(acc));
  } else if (sm.has(head(tps))) {
    return xat21GenAppLoop(nm, tail(tps), sm, cons((sm.get(head(tps)) ?? null), acc));
  } else {
    return [sym("tp-unres"), head(tps)];
  }
}

/** Bind a field type that is exactly a type parameter to the argument's concrete type. */
export function xat21InferTps(ftys: unknown, args: unknown, env: unknown, cx: unknown, sm: unknown): unknown {
  if (((!pairp(ftys)) || (!pairp(args)))) {
    return sm;
  } else {
    const at1 = xat21Tyof(head(args), env, cx);
    return xat21InferTps(tail(ftys), tail(args), env, cx, (
      (al_truthy(xat21NameP(head(ftys))) &&
        (!(at1 === null)) &&
        (!vecp(at1)) &&
        (!sm.has(xat21Lc(head(ftys)))))
        ? mapPut(sm, xat21Lc(head(ftys)), at1)
        : sm
    ));
  }
}

/** Static type of an expression, nil when unknown, or a `(vec 'tp a)` marker for a type variable. */
export function xat21Tyof(e: unknown, env: unknown, cx: unknown): unknown {
  const st = al_at(cx, 0n);
  if (al_truthy(integerp(e))) {
    return sym("i64");
  } else if (stringp(e)) {
    return sym("str");
  } else if (al_eq(e, true)) {
    return sym("bool");
  } else if (al_truthy(xat21NameP(e))) {
    const b = al_map_get_or(env, xat21Lc(e), null);
    if ((!(b === null))) {
      return head(b);
    } else if ((al_at(st, 7n)).has(xat21Lc(e))) {
      return xat21CtorTy(xat21Lc(e), null, env, cx);
    } else {
      return null;
    }
  } else if ((!(pairp(e) && al_truthy(xat21PlistP(e)) && al_truthy(xat21NameP(head(e)))))) {
    return null;
  } else {
    return xat21TyofCall(e, env, cx);
  }
}

/** Static type of a call form (see `xat21-tyof`). */
export function xat21TyofCall(e: unknown, env: unknown, cx: unknown): unknown {
  const st = al_at(cx, 0n);
  const h = xat21Lc(head(e));
  const lhs = (al_truthy(xat21SpecialHeadP(head(e))) ? null : al_map_get_or(env, h, null));
  if ((!(lhs === null))) {
    return null;
  } else if ((al_equal(h, "pack-dyn") && pairp(tail(e)))) {
    return [sym("dyn"), head(tail(e))];
  } else if ((al_at(st, 5n)).has(h)) {
    const d = ((al_at(st, 5n)).get(h) ?? null);
    if (((al_at(d, 3n) === null) ||
      (!(xat21TyTvar(al_at(d, 3n), xat21SetOf(al_at(d, 1n), new Map())) === null)))) {
      return null;
    } else {
      return xat21Unrefine(al_at(d, 3n));
    }
  } else if ((al_at(st, 6n)).has(h)) {
    const s = ((al_at(st, 2n)).get(((al_at(st, 6n)).get(h) ?? null)) ?? null);
    if ((al_at(s, 1n) === null)) {
      return al_at(s, 0n);
    } else {
      return xat21GenApp(al_at(s, 0n), al_at(s, 1n), al_at(s, 2n), tail(e), env, cx);
    }
  } else if ((al_at(st, 7n)).has(h)) {
    return xat21CtorTy(h, tail(e), env, cx);
  } else if ((al_equal(h, "car") || al_equal(h, "first"))) {
    return xat21ElemTy(xat21Tyof(nth(1n, e), env, cx));
  } else if (al_equal(h, "nth")) {
    return xat21ElemTy(xat21Tyof(nth(2n, e), env, cx));
  } else if (al_equal(h, "cdr")) {
    const t1 = xat21Tyof(nth(1n, e), env, cx);
    if ((xat21ElemTy(t1) === null)) {
      return null;
    } else {
      return t1;
    }
  } else if (al_equal(h, "progn")) {
    return xat21Tyof(xat21Last(tail(e)), env, cx);
  } else if (((al_equal(h, "let") || al_equal(h, "let*")) && pairp(tail(e)))) {
    return xat21Tyof(xat21Last(tail(tail(e))), head(xat21BindsEnv(head(tail(e)), env, cx, al_equal(h, "let*"), null)), cx);
  } else if ((al_equal(h, "if") && (xat21Plen(e) === 4n))) {
    const a = xat21Tyof(nth(2n, e), env, cx);
    const b = xat21Tyof(nth(3n, e), env, cx);
    if (((!(a === null)) &&
      (!vecp(a)) &&
      (!(b === null)) &&
      al_equal(xat21TyKey(a, st), xat21TyKey(b, st)))) {
      return a;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Last element of a proper list. */
export function xat21Last(xs: unknown): unknown {
  if ((!pairp(xs))) {
    return null;
  } else if ((tail(xs) === null)) {
    return head(xs);
  } else {
    return xat21Last(tail(xs));
  }
}

/** Type of a data constructor application (generic data types infer their parameters). */
export function xat21CtorTy(clc: string, args: unknown, env: unknown, cx: unknown): unknown {
  const st = al_at(cx, 0n);
  const d = ((al_at(st, 3n)).get(((al_at(st, 7n)).get(clc) ?? null)) ?? null);
  if ((al_at(d, 1n) === null)) {
    return al_at(d, 0n);
  } else {
    return xat21GenApp(al_at(d, 0n), al_at(d, 1n), ((al_at(d, 2n)).get(clc) ?? null), args, env, cx);
  }
}

/**
 * Extend a scope with `let` bindings; `seq` threads earlier binders into later initializers (`let*`).
 * Returns `(cons env' inner-env-for-inits)` where the second is unused by callers that walk separately.
 */
export function xat21BindsEnv(bs: unknown, env: unknown, cx: unknown, seq: unknown, acc: unknown): unknown {
  if ((!pairp(bs))) {
    return cons(xat21BindAll(reverse(acc), env), null);
  } else {
    const b = head(bs);
    const nm = ((pairp(b) && pairp(head(b))) ? head(head(b)) : (pairp(b) ? head(b) : b));
    const dty = ((pairp(b) && pairp(head(b)) && pairp(tail(head(b)))) ? head(tail(head(b))) : null);
    const srcEnv = (al_truthy(seq) ? xat21BindAll(reverse(acc), env) : env);
    const ty = (
      (dty === null)
        ? ((pairp(b) && pairp(tail(b))) ? xat21Tyof(nth(1n, b), srcEnv, cx) : null)
        : xat21DeclTy(dty, al_at(cx, 2n))
    );
    return xat21BindsEnv(tail(bs), env, cx, seq, cons(cons(nm, ty), acc));
  }
}

/** Apply `(name . type)` pairs to a scope in order. */
export function xat21BindAll(ps: unknown, env: unknown): unknown {
  if ((ps === null)) {
    return env;
  } else {
    return xat21BindAll(tail(ps), xat21EnvBind(env, head(head(ps)), tail(head(ps))));
  }
}

/** Walk a list of expressions under one scope. */
export function xat21WalkList(es: unknown, env: unknown, cx: unknown, acc: unknown, out: unknown): unknown {
  if ((es === null)) {
    return cons(reverse(out), acc);
  } else if ((!pairp(es))) {
    return cons(xat21App(reverse(out), es), acc);
  } else {
    const r = xat21Walk(head(es), env, cx, acc);
    return xat21WalkList(tail(es), env, cx, tail(r), cons(head(r), out));
  }
}

/** Walk `let` / `let*` / `par-let`: initializers in the outer (or threaded) scope, bodies in the extended one. */
export function xat21WalkLet(e: unknown, env: unknown, cx: unknown, acc: unknown): unknown {
  const seq = xat21Is(head(e), "let*");
  const be = xat21BindsEnv(head(tail(e)), env, cx, seq, null);
  const ri = xat21WalkBinds(head(tail(e)), env, cx, acc, seq, null);
  const rb = xat21WalkList(tail(tail(e)), head(be), cx, tail(ri), null);
  return cons(cons(head(e), cons(head(ri), head(rb))), tail(rb));
}

/** Walk binding initializers, threading the scope for `let*`. */
export function xat21WalkBinds(bs: unknown, env: unknown, cx: unknown, acc: unknown, seq: unknown, out: unknown): unknown {
  if ((!pairp(bs))) {
    return cons(reverse(out), acc);
  } else {
    const b = head(bs);
    if ((pairp(b) && pairp(tail(b)))) {
      const r = xat21Walk(nth(1n, b), env, cx, acc);
      const env2 = (al_truthy(seq) ? head(xat21BindsEnv([b], env, cx, null, null)) : env);
      return xat21WalkBinds(tail(bs), env2, cx, tail(r), seq, cons(cons(head(b), cons(head(r), tail(tail(b)))), out));
    } else {
      return xat21WalkBinds(tail(bs), env, cx, acc, seq, cons(b, out));
    }
  }
}

/** Walk `mv-let` / `bind`: `(head (vars) init body...)`, vars unknown-typed in the body. */
export function xat21WalkMv(e: unknown, env: unknown, cx: unknown, acc: unknown): unknown {
  const ri = xat21Walk(nth(2n, e), env, cx, acc);
  const env2 = xat21VarsEnv(nth(1n, e), env, al_at(cx, 2n));
  const rb = xat21WalkList(tail(tail(tail(e))), env2, cx, tail(ri), null);
  return cons(cons(head(e), cons(nth(1n, e), cons(head(ri), head(rb)))), tail(rb));
}

/** Walk `lambda`: typed or untyped parameters shadow the enclosing scope. */
export function xat21WalkLambda(e: unknown, env: unknown, cx: unknown, acc: unknown): unknown {
  const penv = xat21ParamEnv(head(tail(e)), env, al_at(cx, 2n));
  const rp = xat21WalkParams(head(tail(e)), penv, cx, acc, null);
  const rb = xat21WalkList(tail(tail(e)), penv, cx, tail(rp), null);
  return cons(cons(head(e), cons(head(rp), head(rb))), tail(rb));
}

/**
 * Walk the predicates of `(x T pred ...)` parameter specs (code under the parameter scope: a pack site may hide in
 * a parameter refinement), keeping names and types as written.
 */
export function xat21WalkParams(ps: unknown, env: unknown, cx: unknown, acc: unknown, out: unknown): unknown {
  if ((!pairp(ps))) {
    return cons(xat21App(reverse(out), ps), acc);
  } else if ((pairp(head(ps)) && al_truthy(xat21PlistP(head(ps))) && (xat21Plen(head(ps)) >= 3n))) {
    const r = xat21WalkList(tail(tail(head(ps))), env, cx, acc, null);
    return xat21WalkParams(tail(ps), env, cx, tail(r), cons(cons(head(head(ps)), cons(head(tail(head(ps))), head(r))), out));
  } else {
    return xat21WalkParams(tail(ps), env, cx, acc, cons(head(ps), out));
  }
}

/** Walk `match`-family clauses: pattern variables shadow; `(: v T)` binders carry `T`. */
export function xat21WalkClauses(cs: unknown, env: unknown, cx: unknown, acc: unknown, out: unknown): unknown {
  if ((!pairp(cs))) {
    return cons(reverse(out), acc);
  } else if ((!(pairp(head(cs)) && al_truthy(xat21PlistP(head(cs)))))) {
    return xat21WalkClauses(tail(cs), env, cx, acc, cons(head(cs), out));
  } else {
    const rb = xat21WalkList(tail(head(cs)), xat21PatEnv(head(head(cs)), env, al_at(cx, 2n), al_at(cx, 0n)), cx, acc, null);
    return xat21WalkClauses(tail(cs), env, cx, tail(rb), cons(cons(head(head(cs)), head(rb)), out));
  }
}

/** Walk `case` clauses: keys are data, bodies are code. */
export function xat21WalkCase(cs: unknown, env: unknown, cx: unknown, acc: unknown, out: unknown): unknown {
  if ((!pairp(cs))) {
    return cons(reverse(out), acc);
  } else if ((!pairp(head(cs)))) {
    return xat21WalkCase(tail(cs), env, cx, acc, cons(head(cs), out));
  } else {
    const rb = xat21WalkList(tail(head(cs)), env, cx, acc, null);
    return xat21WalkCase(tail(cs), env, cx, tail(rb), cons(cons(head(head(cs)), head(rb)), out));
  }
}

/** Add a site or factor record to the accumulator. */
export function xat21AccSite(acc: unknown, s: unknown): unknown {
  return [cons(s, al_at(acc, 0n)), al_at(acc, 1n)];
}

export function xat21AccFactor(acc: unknown, f: unknown): unknown {
  return [al_at(acc, 0n), cons(f, al_at(acc, 1n))];
}

/** Walk one expression. */
export function xat21Walk(e: unknown, env: unknown, cx: unknown, acc: unknown): unknown {
  if ((!(pairp(e) && al_truthy(xat21PlistP(e))))) {
    return cons(e, acc);
  } else if ((!al_truthy(xat21NameP(head(e))))) {
    return xat21WalkList(e, env, cx, acc, null);
  } else if (al_truthy(xat21SpecialHeadP(head(e)))) {
    return xat21WalkForm(e, env, cx, acc);
  } else if (env.has(xat21Lc(head(e)))) {
    return xat21WalkList(e, env, cx, acc, null);
  } else {
    return xat21WalkForm(e, env, cx, acc);
  }
}

/**
 * Special forms the compiler keeps special even when a local binder takes their name (a parameter named `let` or
 * `pack-dyn` does not turn `(let ...)` or `(pack-dyn ...)` into a call), so the walk never lets a binder shadow them.
 */
export function xat21SpecialHeadP(h: unknown): boolean {
  const s = xat21Lc(h);
  return (
    al_equal(s, "quote") ||
    (
      al_equal(s, "pack-dyn") ||
      (
        al_equal(s, "let") ||
        (
          al_equal(s, "let*") ||
          (
            al_equal(s, "par-let") ||
            (
              al_equal(s, "mv-let") ||
              (
                al_equal(s, "bind") ||
                (
                  al_equal(s, "lambda") ||
                  (
                    al_equal(s, "match") ||
                    (
                      al_equal(s, "recv-match") ||
                      (
                        al_equal(s, "case") ||
                        (
                          al_equal(s, "progn") ||
                          (al_equal(s, "if") || (al_equal(s, "cond") || (al_equal(s, "and") || al_equal(s, "or"))))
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

/** Walk a form headed by a symbol that is not a local binder. */
export function xat21WalkForm(e: unknown, env: unknown, cx: unknown, acc: unknown): unknown {
  const h = xat21Lc(head(e));
  if (al_equal(h, "quote")) {
    return cons(e, acc);
  } else if ((al_equal(h, "pack-dyn") && (xat21Plen(e) === 3n))) {
    return xat21WalkPack(e, env, cx, acc);
  } else if (((al_equal(h, "let") || al_equal(h, "let*") || al_equal(h, "par-let")) &&
    (xat21Plen(e) >= 2n) &&
    al_truthy(xat21PlistP(head(tail(e)))))) {
    return xat21WalkLet(e, env, cx, acc);
  } else if (((al_equal(h, "mv-let") || al_equal(h, "bind")) && (xat21Plen(e) >= 3n))) {
    return xat21WalkMv(e, env, cx, acc);
  } else if ((al_equal(h, "lambda") && (xat21Plen(e) >= 2n))) {
    return xat21WalkLambda(e, env, cx, acc);
  } else if (((al_equal(h, "match") || al_equal(h, "recv-match")) && (xat21Plen(e) >= 2n))) {
    const rs = xat21Walk(head(tail(e)), env, cx, acc);
    const rc = xat21WalkClauses(tail(tail(e)), env, cx, tail(rs), null);
    return cons(cons(head(e), cons(head(rs), head(rc))), tail(rc));
  } else if ((al_equal(h, "case") && (xat21Plen(e) >= 2n))) {
    const rs = xat21Walk(head(tail(e)), env, cx, acc);
    const rc = xat21WalkCase(tail(tail(e)), env, cx, tail(rs), null);
    return cons(cons(head(e), cons(head(rs), head(rc))), tail(rc));
  } else if (((al_at(al_at(cx, 0n), 8n)).has(h) && pairp(tail(e)))) {
    const r = xat21WalkList(tail(e), env, cx, xat21AccFactor(acc, [al_at(cx, 1n), ((al_at(al_at(cx, 0n), 8n)).get(h) ?? null), xat21Tyof(head(tail(e)), env, cx)]), null);
    return cons(cons(head(e), head(r)), tail(r));
  } else {
    const r = xat21WalkList(tail(e), env, cx, acc, null);
    return cons(cons(head(e), head(r)), tail(r));
  }
}

/**
 * Resolve one pack site: its group, kind (`conc` or `tparam`), concrete type key or type variable, or a
 * D1/D2/D5 diagnostic, and rewrite it through the table when the group is generated.
 */
export function xat21WalkPack(e: unknown, env: unknown, cx: unknown, acc: unknown): unknown {
  const st = al_at(cx, 0n);
  const rx = xat21Walk(nth(2n, e), env, cx, acc);
  const sp = xat21Spec(nth(1n, e));
  const gk = xat21Gkey(sp, st);
  const ty = xat21Tyof(nth(2n, e), env, cx);
  const site = xat21SiteOf(e, sp, gk, ty, cx);
  const g = al_map_get_or(al_at(cx, 3n), gk, null);
  const out = (((g === null) || (!(al_at(site, 5n) === null))) ? [head(e), nth(1n, e), head(rx)] : (al_eq(al_at(site, 2n), sym("tparam")) ? [al_at(g, 2n), head(rx)] : (() => {
    const c = al_map_get_or(al_at(g, 1n), al_at(site, 3n), null);
    if ((c === null)) {
      return [head(e), nth(1n, e), head(rx)];
    } else {
      return [c, head(rx)];
    }
  })()));
  return cons(out, xat21AccSite(tail(rx), site));
}

/** Site record `(vec group trait kind value ctx error type)`. */
export function xat21SiteOf(e: unknown, sp: unknown, gk: unknown, ty: unknown, cx: unknown): unknown {
  const st = al_at(cx, 0n);
  const txt = ("(pack-dyn " + formatSexp(nth(1n, e)) + " ...)");
  const ctx = al_at(cx, 1n);
  const nty = (((ty === null) || vecp(ty)) ? ty : xat21NormTy(ty, st, 16n));
  const tv = (((nty === null) || vecp(nty)) ? null : xat21TyTvar(nty, al_at(cx, 2n)));
  if ((nty === null)) {
    return [gk, al_at(sp, 0n), sym("err"), null, ctx, xat21MsgD1(txt, ctx), null, txt];
  } else if ((vecp(nty) && al_eq(al_at(nty, 0n), sym("tp")) && (al_at(cx, 2n)).has(al_at(nty, 1n)))) {
    return [gk, al_at(sp, 0n), sym("tparam"), al_at(nty, 1n), ctx, null, null, txt];
  } else if (vecp(nty)) {
    return [gk, al_at(sp, 0n), sym("err"), null, ctx, xat21MsgD2(txt, ctx, al_at(nty, 1n)), null, txt];
  } else if ((!(tv === null))) {
    return [gk, al_at(sp, 0n), sym("err"), null, ctx, xat21MsgD2(txt, ctx, tv), null, txt];
  } else if ((!(xat21TyBadDyn(nty) === null))) {
    return [
      gk,
      al_at(sp, 0n),
      sym("err"),
      null,
      ctx,
      xat21MsgD5(al_at(sp, 0n), xat21Lc(nty), "dyn"),
      null,
      txt
    ];
  } else {
    return [gk, al_at(sp, 0n), sym("conc"), xat21Lc(nty), ctx, null, nty, txt];
  }
}

/** True when a type mentions `(dyn ...)` syntactically (packing a dyn value). */
export function xat21TyBadDyn(ty: unknown): unknown {
  if ((!pairp(ty))) {
    return null;
  } else if (al_truthy(xat21Is(head(ty), "dyn"))) {
    return true;
  } else {
    return al_or(xat21TyBadDyn(head(ty)), () => xat21TyBadDyn(tail(ty)));
  }
}

/** D1: the packed operand's concrete type is not statically determined. */
export function xat21MsgD1(txt: string, ctx: string): string {
  return ("Unmodelled dyn pack site: cannot determine the concrete type packed at " + txt + " in " + ctx);
}

/** D2: a type parameter is left unresolved (or the instance set has no match). */
export function xat21MsgD2(txt: string, ctx: string, a: string): string {
  return ("Unmodelled dyn pack site: " + txt + " in " + ctx + " leaves type parameter " + a + " unresolved within the instance budget");
}

/** D3: a reached `(dyn T)` has an empty closed set. */
export function xat21MsgD3(tn: string, ctx: string): string {
  return ("Unmodelled dyn value: (dyn " + tn + ") has no pack site in the verified program (needed by " + ctx + ")");
}

/** D4: a packed type's method is impure. */
export function xat21MsgD4(tn: string, ty: string, m: string): string {
  return ("Unmodelled dyn value: (dyn " + tn + ") packs " + ty + ", whose method " + m + " is impure");
}

/** D5: a packed type contains a dyn, fn or any value. */
export function xat21MsgD5(tn: string, ty: string, what: string): string {
  return ("Unmodelled dyn value: (dyn " + tn + ") packs " + ty + ", which contains a " + what + " value");
}

/** D6: an exported trait in a partial program. */
export function xat21MsgD6(tn: string): string {
  return ("Unmodelled dyn value: (dyn " + tn + ") is exported and the verified input is not a whole program, so its pack sites are not closed");
}

/** D7: a precompiled unit may pack the trait. */
export function xat21MsgD7(tn: string, u: string): string {
  return ("Unmodelled dyn value: (dyn " + tn + ") may be packed by precompiled unit " + u);
}

/** D8: recursion through a dispatcher without a measure on every member. */
export function xat21MsgD8(f: string, tn: string): string {
  return ("Unmodelled dyn recursion: " + f + " reaches itself through (dyn " + tn + ") with no termination measure");
}

/** D9: case-split budget or instance cap exceeded. */
export function xat21MsgD9(tn: string, ctx: string, n: bigint): string {
  return ("Unmodelled dyn value: (dyn " + tn + ") in " + ctx + " exceeds the closed-world budget (" + al_str(n) + " cases)");
}

/** Closed-world budgets: case splits per context (D9) and packed types per trait (instance fixpoint cap). */
export function xat21SplitCap(): bigint {
  return 256n;
}

export function xat21InstCap(): bigint {
  return 64n;
}

/**
 * Module information of the pre-flattening program: `(vec exported-traits module-names imports meta-forms)`,
 * exported traits as qualified lowercase `m/t` names.
 */
export function xat21ModInfo(forms: unknown, ex: unknown, mods: unknown, imps: unknown, metas: unknown): unknown {
  if ((!pairp(forms))) {
    return [ex, mods, imps, metas];
  } else {
    const f = head(forms);
    if ((al_truthy(xat21FormP(f, "module")) && pairp(tail(f)) && al_truthy(xat21NameP(head(tail(f)))))) {
      const r = xat21ModInfo(tail(tail(f)), null, null, imps, metas);
      return xat21ModInfo(tail(forms), xat21App(xat21ModExports(xat21Lc(head(tail(f))), tail(tail(f)), xat21ModTraits(tail(tail(f)), null)), ex), cons(xat21Lc(head(tail(f))), mods), al_at(r, 2n), al_at(r, 3n));
    } else if ((al_truthy(xat21FormP(f, "import")) && pairp(tail(f)) && al_truthy(xat21NameP(head(tail(f)))))) {
      return xat21ModInfo(tail(forms), ex, mods, cons(xat21Lc(head(tail(f))), imps), metas);
    } else if ((al_truthy(xat21FormP(f, "__xa_impl_meta")) || al_truthy(xat21FormP(f, "__xa_impl_meta2")))) {
      return xat21ModInfo(tail(forms), ex, mods, imps, cons(f, metas));
    } else {
      return xat21ModInfo(tail(forms), ex, mods, imps, metas);
    }
  }
}

/** Lowercased base names of the traits a module body declares. */
export function xat21ModTraits(body: unknown, acc: unknown): unknown {
  if ((!pairp(body))) {
    return acc;
  } else if ((al_truthy(xat21FormP(head(body), "trait")) && pairp(nth(1n, head(body))))) {
    return xat21ModTraits(tail(body), cons(xat21Lc(head(nth(1n, head(body)))), acc));
  } else {
    return xat21ModTraits(tail(body), acc);
  }
}

/** Qualified names of the module's traits listed in its `(export ...)` clauses. */
export function xat21ModExports(m: string, body: unknown, trs: unknown): unknown {
  if ((!pairp(body))) {
    return null;
  } else if (al_truthy(xat21FormP(head(body), "export"))) {
    return xat21App(xat21ExpHits(m, tail(head(body)), trs, null), xat21ModExports(m, tail(body), trs));
  } else {
    return xat21ModExports(m, tail(body), trs);
  }
}

/** Exported names that are traits of the module. */
export function xat21ExpHits(m: string, xs: unknown, trs: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return acc;
  } else if ((al_truthy(xat21NameP(head(xs))) && al_truthy(xat21SmemP(xat21Lc(head(xs)), trs)))) {
    return xat21ExpHits(m, tail(xs), trs, cons((m + "/" + xat21Lc(head(xs))), cons((m + "__" + xat21Lc(head(xs))), acc)));
  } else {
    return xat21ExpHits(m, tail(xs), trs, acc);
  }
}

/** True when the flattened program defines `main` or `xa-cli-main` (a whole program). */
export function xat21WholeP(forms: unknown): boolean {
  if ((forms === null)) {
    return null;
  } else if ((pairp(head(forms)) &&
    al_truthy(xat21DefHeadP(head(head(forms)))) &&
    pairp(tail(head(forms))) &&
    (al_truthy(xat21Is(nth(1n, head(forms)), "main")) ||
      al_truthy(xat21Is(nth(1n, head(forms)), "xa-cli-main"))))) {
    return true;
  } else {
    return xat21WholeP(tail(forms));
  }
}

/** Base name of a qualified trait name (`m/t` -> `t`). */
export function xat21Base(s: string): string {
  const i = xat21LastSlash(s, 0n, -1n);
  if ((i < 0n)) {
    return s;
  } else {
    return al_sub(s, al_wrap((i + 1n)), al_len(s));
  }
}

/** Unit label of an impl metadata record: its first symbol or string, or `unknown`. */
export function xat21MetaUnit(f: unknown): string {
  if ((pairp(tail(f)) && stringp(head(tail(f))))) {
    return head(tail(f));
  } else if ((pairp(tail(f)) && al_truthy(xat21NameP(head(tail(f)))))) {
    return xat21Lc(head(tail(f)));
  } else {
    return "unknown";
  }
}

/** D7 (impl records): the first metadata record mentioning the trait's name. */
export function xat21MetaHit(tn: string, metas: unknown): unknown {
  if ((metas === null)) {
    return null;
  } else if (al_truthy((() => {
    const ss = xat21Syms(head(metas));
    return (
      ss.has(tn)
        ? true
        : (ss.has(xat21Base(tn)) ? true : xat21StrMentionP([head(metas)], xat21Base(tn)))
    );
  })())) {
    return xat21MetaUnit(head(metas));
  } else {
    return xat21MetaHit(tn, tail(metas));
  }
}

/** True when a string literal in a tree mentions a name (impl records may carry names as strings). */
export function xat21StrMentionP(stk: unknown, nm: string): boolean {
  if ((stk === null)) {
    return null;
  } else if (pairp(head(stk))) {
    return xat21StrMentionP(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), nm);
  } else if ((stringp(head(stk)) && (stringFind(stringDowncase(head(stk)), nm, 0n) >= 0n))) {
    return true;
  } else {
    return xat21StrMentionP(tail(stk), nm);
  }
}

/** First import of a module the input does not define (a precompiled unit), or nil. */
export function xat21ExtImport(imps: unknown, mods: unknown): unknown {
  if ((imps === null)) {
    return null;
  } else if (al_truthy(xat21SmemP(head(imps), mods))) {
    return xat21ExtImport(tail(imps), mods);
  } else {
    return head(imps);
  }
}

/** D6 / D7 for one trait: nil when closed, else the diagnostic. */
export function xat21ClosedErr(tn: string, mi: unknown, whole: unknown): unknown {
  const exported = xat21SmemP(tn, al_at(mi, 0n));
  const mh = xat21MetaHit(tn, al_at(mi, 3n));
  if ((!(mh === null))) {
    return xat21MsgD7(tn, mh);
  } else if ((al_truthy(exported) && (!al_truthy(whole)))) {
    return xat21MsgD6(tn);
  } else if ((al_truthy(exported) && (!(xat21ExtImport(al_at(mi, 2n), al_at(mi, 1n)) === null)))) {
    return xat21MsgD7(tn, xat21ExtImport(al_at(mi, 2n), al_at(mi, 1n)));
  } else {
    return null;
  }
}

/** Occurrences `(vec group trait ctx effects assoc-map)` of every `(dyn spec)` and `(pack-dyn spec ...)` in a tree. */
export function xat21Occ(stk: unknown, ctx: string, st: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else if ((!(pairp(head(stk)) && al_truthy(xat21PlistP(head(stk)))))) {
    return xat21Occ(tail(stk), ctx, st, acc);
  } else if (al_truthy(xat21Is(head(head(stk)), "quote"))) {
    return xat21Occ(tail(stk), ctx, st, acc);
  } else if (((al_truthy(xat21Is(head(head(stk)), "dyn")) && (xat21Plen(head(stk)) === 2n)) ||
    (al_truthy(xat21Is(head(head(stk)), "pack-dyn")) && (xat21Plen(head(stk)) === 3n)))) {
    const sp = xat21Spec(nth(1n, head(stk)));
    return xat21Occ(xat21App(tail(tail(head(stk))), tail(stk)), ctx, st, cons([xat21Gkey(sp, st), al_at(sp, 0n), ctx, al_at(sp, 1n), al_at(sp, 2n)], acc));
  } else {
    return xat21Occ(xat21App(head(stk), tail(stk)), ctx, st, acc);
  }
}

/** True when a parameter list mentions a `dyn` type (a law quantifying over dyn keeps the Wave-T18 message). */
export function xat21ParamsDynP(ps: unknown): boolean {
  return al_bool((!(xat21Occ([ps], "", xat21EmptySt(), null) === null)));
}

/** Walk a def-like form `(head name params tail...)`: the tail is walked under the parameter scope. */
export function xat21WalkDef(f: unknown, st: unknown, ctx: string, tvs: unknown, table: unknown, acc: unknown): unknown {
  const cx = [st, ctx, tvs, table];
  const penv = xat21ParamEnv(nth(2n, f), new Map(), tvs);
  const rp = xat21WalkParams(nth(2n, f), penv, cx, acc, null);
  const r = xat21WalkList(tail(tail(tail(f))), penv, cx, tail(rp), null);
  return cons(cons(head(f), cons(nth(1n, f), cons(head(rp), head(r)))), tail(r));
}

/** Walk the defs of an impl body (type variables of a parameterized impl header in scope). */
export function xat21WalkImplItems(its: unknown, st: unknown, ctx: string, tvs: unknown, table: unknown, acc: unknown, out: unknown): unknown {
  if ((!pairp(its))) {
    return cons(reverse(out), acc);
  } else if ((pairp(head(its)) && al_truthy(xat21DefHeadP(head(head(its)))) && (xat21Plen(head(its)) >= 3n))) {
    const r = xat21WalkDef(head(its), st, ctx, tvs, table, acc);
    return xat21WalkImplItems(tail(its), st, ctx, tvs, table, tail(r), cons(head(r), out));
  } else if ((pairp(head(its)) &&
    al_truthy(xat21NameP(head(head(its)))) &&
    pairp(tail(head(its))) &&
    al_truthy(xat21PlistP(head(tail(head(its))))))) {
    const penv = xat21ParamEnv(head(tail(head(its))), new Map(), tvs);
    const rp = xat21WalkParams(head(tail(head(its))), penv, [st, ctx, tvs, table], acc, null);
    const r = xat21WalkList(tail(tail(head(its))), penv, [st, ctx, tvs, table], tail(rp), null);
    return xat21WalkImplItems(tail(its), st, ctx, tvs, table, tail(r), cons(cons(head(head(its)), cons(head(rp), head(r))), out));
  } else {
    return xat21WalkImplItems(tail(its), st, ctx, tvs, table, acc, cons(head(its), out));
  }
}

/** Walk one impl form. */
export function xat21WalkImpl(f: unknown, st: unknown, table: unknown, acc: unknown): unknown {
  const ir = xat21ParseImpl(f, al_at(st, 0n));
  const conc = (al_bool((!(ir === null))) && al_bool((!(al_truthy(al_at(ir, 6n))))));
  const nhead = (al_truthy(conc) ? 2n : 3n);
  const tvs = (
    ((ir === null) || al_truthy(conc))
      ? new Map()
      : xat21SetOf(xat21HdrTvs(nth(1n, f), null), new Map())
  );
  const ctx = ((ir === null) ? "impl" : ("impl " + al_at(ir, 0n) + " for " + al_at(ir, 2n)));
  const r = xat21WalkImplItems(xat21Drop(f, nhead), st, ctx, tvs, table, acc, null);
  return cons(xat21App(xat21Take(f, nhead, null), head(r)), tail(r));
}

/** First `n` elements of a list. */
export function xat21Take(xs: unknown, n: bigint, acc: unknown): unknown {
  if (((n <= 0n) || (!pairp(xs)))) {
    return reverse(acc);
  } else {
    return xat21Take(tail(xs), al_wrap((n - 1n)), cons(head(xs), acc));
  }
}

/** List without its first `n` elements. */
export function xat21Drop(xs: unknown, n: bigint): unknown {
  if (((n <= 0n) || (!pairp(xs)))) {
    return xs;
  } else {
    return xat21Drop(tail(xs), al_wrap((n - 1n)));
  }
}

/** Walk the default methods of a trait (its type variable in scope). */
export function xat21WalkTrait(f: unknown, st: unknown, table: unknown, acc: unknown): unknown {
  const hdr = nth(1n, f);
  const tvs = xat21SetOf([xat21Lc(head(tail(hdr)))], new Map());
  const r = xat21WalkImplItems(tail(tail(f)), st, ("trait " + xat21Lc(head(hdr))), tvs, table, acc, null);
  return cons(cons(head(f), cons(hdr, head(r))), tail(r));
}

/**
 * Walk one top-level form: `(vec new-form acc skipped-p occurrences)`. Unreached effect-only defs are kept as
 * written (Wave-T18 scrubs them later) but their pack sites still join the closed set; a law over a dyn
 * parameter is kept so the Wave-T18 message reports it.
 */
export function xat21WalkTop(f: unknown, st: unknown, reach: unknown, table: unknown, acc: unknown): unknown {
  if ((!(pairp(f) && al_truthy(xat21PlistP(f)) && al_truthy(xat21NameP(head(f)))))) {
    return [f, acc, null, null];
  } else if ((al_truthy(xat21DefHeadP(head(f))) && (xat21Plen(f) >= 3n))) {
    const nm = (pairp(nth(1n, f)) ? head(nth(1n, f)) : nth(1n, f));
    const lc = xat21Lc(nm);
    const tvs = (pairp(nth(1n, f)) ? xat21SetOf(xat21HdrTvs(tail(nth(1n, f)), null), new Map()) : new Map());
    const r = xat21WalkDef(f, st, ("defun " + lc), tvs, table, acc);
    const reached = (al_bool((reach === null)) || al_bool(reach.has(lc)));
    if (al_truthy(reached)) {
      return [head(r), tail(r), null, xat21Occ([f], ("defun " + lc), st, null)];
    } else {
      return [f, [al_at(tail(r), 0n), al_at(acc, 1n)], true, null];
    }
  } else if (al_truthy(xat21Is(head(f), "impl"))) {
    const r = xat21WalkImpl(f, st, table, acc);
    const ir = xat21ParseImpl(f, al_at(st, 0n));
    const ctx = ((ir === null) ? "impl" : ("impl " + al_at(ir, 0n) + " for " + al_at(ir, 2n)));
    return [head(r), tail(r), null, xat21Occ([f], ctx, st, null)];
  } else if ((al_truthy(xat21Is(head(f), "trait")) && pairp(nth(1n, f)) && pairp(tail(nth(1n, f))))) {
    const r = xat21WalkTrait(f, st, table, acc);
    return [head(r), tail(r), null, xat21Occ([f], ("trait " + xat21Lc(head(nth(1n, f)))), st, null)];
  } else if (((al_truthy(xat21Is(head(f), "law")) ||
      al_truthy(xat21Is(head(f), "bidi-law")) ||
      al_truthy(xat21Is(head(f), "verify-theorem"))) &&
    (xat21Plen(f) >= 3n))) {
    if (al_truthy(xat21ParamsDynP(nth(2n, f)))) {
      return [f, acc, true, null];
    } else {
      const r = xat21WalkDef(f, st, ("law " + xat21Lc(nth(1n, f))), new Map(), table, acc);
      return [head(r), tail(r), null, xat21Occ([f], ("law " + xat21Lc(nth(1n, f))), st, null)];
    }
  } else if ((al_truthy(xat21Is(head(f), "struct")) ||
    al_truthy(xat21Is(head(f), "defstruct")) ||
    al_truthy(xat21Is(head(f), "data")) ||
    al_truthy(xat21Is(head(f), "type")))) {
    const ctx = ("type " + xat21Lc((pairp(nth(1n, f)) ? head(nth(1n, f)) : nth(1n, f))));
    const r = xat21WalkList(tail(f), new Map(), [st, ctx, new Map(), table], acc, null);
    return [cons(head(f), head(r)), tail(r), null, xat21Occ([f], ctx, st, null)];
  } else {
    const r = xat21Walk(f, new Map(), [st, "top-level", new Map(), table], acc);
    return [head(r), tail(r), null, xat21Occ([f], "top-level", st, null)];
  }
}

/** Walk every form: `(vec new-forms acc skipped-flags occurrences)` in source order. */
export function xat21WalkAll(forms: unknown, st: unknown, reach: unknown, table: unknown, acc: unknown, out: unknown, skips: unknown, occs: unknown): unknown {
  if ((forms === null)) {
    return [reverse(out), acc, reverse(skips), occs];
  } else {
    const r = xat21WalkTop(head(forms), st, reach, table, acc);
    return xat21WalkAll(tail(forms), st, reach, table, al_at(r, 1n), cons(al_at(r, 0n), out), cons(al_at(r, 2n), skips), xat21App(reverse(al_at(r, 3n)), occs));
  }
}

/** Replace every `(dyn spec)` outside quoted data by its generated ADT name (groups absent from the table stay). */
export function xat21RwDyn(e: unknown, st: unknown, table: unknown): unknown {
  if ((!pairp(e))) {
    return e;
  } else if ((!al_truthy(xat21PlistP(e)))) {
    return e;
  } else if (al_truthy(xat21Is(head(e), "quote"))) {
    return e;
  } else if ((al_truthy(xat21Is(head(e), "dyn")) && (xat21Plen(e) === 2n))) {
    const g = al_map_get_or(table, xat21Gkey(xat21Spec(nth(1n, e)), st), null);
    if ((g === null)) {
      return e;
    } else {
      return al_at(g, 0n);
    }
  } else {
    return xat21RwDynList(e, st, table, null);
  }
}

/** `xat21-rw-dyn` over a list. */
export function xat21RwDynList(xs: unknown, st: unknown, table: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xat21RwDynList(tail(xs), st, table, cons(xat21RwDyn(head(xs), st, table), acc));
  }
}

/** Groups of reached occurrences: group key -> `(vec trait first-ctx effect-lists assoc-map)`. */
export function xat21Groups(occs: unknown, acc: unknown): unknown {
  if ((occs === null)) {
    return acc;
  } else {
    const o = head(occs);
    const g = al_map_get_or(acc, al_at(o, 0n), null);
    return xat21Groups(tail(occs), mapPut(acc, al_at(o, 0n), (
      (g === null)
        ? [al_at(o, 1n), al_at(o, 2n), [al_at(o, 3n)], al_at(o, 4n)]
        : [al_at(g, 0n), al_at(g, 1n), cons(al_at(o, 3n), al_at(g, 2n)), al_at(g, 3n)]
    )));
  }
}

/** Concrete impls of a trait (`pimpl` false), in source order. */
export function xat21ImplsOf(tn: string, irs: unknown, acc: unknown): unknown {
  if ((irs === null)) {
    return reverse(acc);
  } else if ((al_equal(al_at(head(irs), 0n), tn) && (!(al_truthy(al_at(head(irs), 6n)))))) {
    return xat21ImplsOf(tn, tail(irs), cons(head(irs), acc));
  } else {
    return xat21ImplsOf(tn, tail(irs), acc);
  }
}

/** True when a trait has a parameterized impl. */
export function xat21HasPimplP(tn: string, irs: unknown): boolean {
  if ((irs === null)) {
    return null;
  } else if ((al_equal(al_at(head(irs), 0n), tn) && al_truthy(al_at(head(irs), 6n)))) {
    return true;
  } else {
    return xat21HasPimplP(tn, tail(irs));
  }
}

/** One-way match of a parameterized impl type pattern against a concrete type: a substitution map or nil. */
export function xat21PatMatch(pat: unknown, ty: unknown, tvs: unknown, sm: unknown): unknown {
  if ((sm === null)) {
    return null;
  } else if ((al_truthy(xat21NameP(pat)) && tvs.has(xat21Lc(pat)))) {
    const b = al_map_get_or(sm, xat21Lc(pat), null);
    if ((b === null)) {
      return mapPut(sm, xat21Lc(pat), ty);
    } else if (al_equal(xat21Lc(b), xat21Lc(ty))) {
      return sm;
    } else {
      return null;
    }
  } else if ((pairp(pat) && pairp(ty))) {
    return xat21PatMatch(tail(pat), tail(ty), tvs, xat21PatMatch(head(pat), head(ty), tvs, sm));
  } else if (((pat === null) && (ty === null))) {
    return sm;
  } else if ((al_truthy(xat21NameP(pat)) && al_truthy(xat21NameP(ty)) && al_equal(xat21Lc(pat), xat21Lc(ty)))) {
    return sm;
  } else {
    return null;
  }
}

/**
 * Impl serving trait `tn` at concrete type `ty` (key `ck`): an exact concrete impl, else a matching
 * parameterized impl (its instance), else nil.
 */
export function xat21FindImpl(tn: string, ck: string, ty: unknown, st: unknown, irs: unknown): unknown {
  if ((irs === null)) {
    return null;
  } else if ((!(al_equal(al_at(head(irs), 0n), tn)))) {
    return xat21FindImpl(tn, ck, ty, st, tail(irs));
  } else if (((!(al_truthy(al_at(head(irs), 6n)))) && al_equal(xat21TyKey(al_at(head(irs), 1n), st), ck))) {
    return head(irs);
  } else if ((al_truthy(al_at(head(irs), 6n)) &&
    (!(xat21PatMatch(al_at(head(irs), 1n), ty, xat21SetOf(xat21HdrTvs(nth(1n, al_at(head(irs), 7n)), null), new Map()), mapPut(new Map(), "", true)) === null)))) {
    return head(irs);
  } else {
    return xat21FindImpl(tn, ck, ty, st, tail(irs));
  }
}

/** Associated-type filter (O-M2): drop an impl only when one of its bindings provably differs from the group's. */
export function xat21AssocOkP(ks: unknown, am: unknown, ir: unknown, st: unknown): boolean {
  if ((ks === null)) {
    return true;
  } else if (al_truthy(al_at(ir, 6n))) {
    return true;
  } else if ((!((al_at(ir, 4n)).has(head(ks))))) {
    return xat21AssocOkP(tail(ks), am, ir, st);
  } else if (((!(al_equal(xat21TyKey(((al_at(ir, 4n)).get(head(ks)) ?? null), st), xat21TyKey((am.get(head(ks)) ?? null), st)))) &&
    al_truthy(xat21GroundP(xat21NormTy(((al_at(ir, 4n)).get(head(ks)) ?? null), st, 16n), st)) &&
    al_truthy(xat21GroundP(xat21NormTy((am.get(head(ks)) ?? null), st, 16n), st)))) {
    return null;
  } else {
    return xat21AssocOkP(tail(ks), am, ir, st);
  }
}

/**
 * True when a normalized type mentions only builtin scalar names, container heads and declared struct / data names,
 * so two such types with different keys are provably different (no alias, type variable or unknown name left).
 */
export function xat21GroundP(ty: unknown, st: unknown): boolean {
  if ((ty === null)) {
    return true;
  } else if (al_truthy(integerp(ty))) {
    return true;
  } else if (al_truthy(xat21NameP(ty))) {
    const s = xat21Lc(ty);
    return (
      al_equal(s, "i64")
        ? true
        : (
          al_equal(s, "int")
            ? true
            : (
              al_equal(s, "str")
                ? true
                : (
                  al_equal(s, "bool")
                    ? true
                    : (
                      al_equal(s, "sym")
                        ? true
                        : (
                          al_equal(s, "f64")
                            ? true
                            : (
                              al_equal(s, "num")
                                ? true
                                : (
                                  al_equal(s, "any")
                                    ? true
                                    : al_or(
                                      xat21TypeHeadP(ty),
                                      () => (
                                        al_bool((al_at(st, 2n)).has(s)) ||
                                        (al_bool((al_at(st, 3n)).has(s)) || al_bool((al_at(st, 9n)).has(s)))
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
  } else if (pairp(ty)) {
    return (al_truthy(xat21GroundP(head(ty), st)) ? xat21GroundP(tail(ty), st) : null);
  } else {
    return null;
  }
}

/** True when effect parameter `e` of a trait is covariant: it occurs in no method parameter or return type. */
export function xat21CovariantP(e: string, tr: unknown): boolean {
  return xat21CovLoop(e, al_at(tr, 4n));
}

/** Covariance scan over method records. */
export function xat21CovLoop(e: string, ms: unknown): boolean {
  if ((ms === null)) {
    return true;
  } else if (al_truthy((() => {
    const ss = xat21Syms([al_at(head(ms), 1n), al_at(head(ms), 2n)]);
    return al_bool(ss.has(e));
  })())) {
    return null;
  } else {
    return xat21CovLoop(e, tail(ms));
  }
}

/**
 * Effect-variance filter (Wave-T18 rule B10), applied only where it is provable: an impl with a concrete non-pure
 * effect argument at a covariant parameter can never be packed into a `dyn` type whose argument there is `!pure`.
 * Every other combination (effect variables, the `!fs` lattice, nested lists) keeps the impl (a larger closed set).
 */
export function xat21VarianceOkP(ps: unknown, ia: unknown, oa: unknown, tr: unknown, ir: unknown): boolean {
  if ((ps === null)) {
    return true;
  } else if ((al_truthy(xat21CovariantP(head(ps), tr)) &&
    (!(al_truthy(al_at(ir, 6n)))) &&
    al_truthy(xat21ProvablyPureP((pairp(oa) ? head(oa) : null))) &&
    al_truthy(xat21ConcreteEffectP((pairp(ia) ? head(ia) : null))))) {
    return null;
  } else {
    return xat21VarianceOkP(tail(ps), (pairp(ia) ? tail(ia) : null), (pairp(oa) ? tail(oa) : null), tr, ir);
  }
}

/** True when some occurrence of the group admits the impl by variance. */
export function xat21AnyOccOkP(effls: unknown, tr: unknown, ir: unknown): boolean {
  if ((effls === null)) {
    return null;
  } else if (al_truthy(xat21VarianceOkP(al_at(tr, 2n), al_at(ir, 3n), head(effls), tr, ir))) {
    return true;
  } else {
    return xat21AnyOccOkP(tail(effls), tr, ir);
  }
}

/** Add a variant `(vec type-key type impl)` unless already present. */
export function xat21AddVariant(vs: unknown, ck: unknown, ty: unknown, ir: unknown): unknown {
  if (al_truthy(xat21HasVariantP(vs, ck))) {
    return vs;
  } else {
    return cons([ck, ty, ir], vs);
  }
}

/** True when a variant list holds a type key. */
export function xat21HasVariantP(vs: unknown, ck: string): boolean {
  if ((vs === null)) {
    return null;
  } else if (al_equal(al_at(head(vs), 0n), ck)) {
    return true;
  } else {
    return xat21HasVariantP(tail(vs), ck);
  }
}

/**
 * Variants of a group from the concrete and type-parameter sites of its trait:
 * `(cons t (cons variants tparam-p))` or `(cons nil err)` (site diagnostics D1/D2/D5 first).
 */
export function xat21VariantsOf(sites: unknown, tn: unknown, g: unknown, st: unknown, vs: unknown, tp: unknown): unknown {
  if ((sites === null)) {
    return cons(true, cons(reverse(vs), tp));
  } else {
    const s = head(sites);
    const tr = ((al_at(st, 0n)).get(tn) ?? null);
    if ((!(al_equal(al_at(s, 1n), tn)))) {
      return xat21VariantsOf(tail(sites), tn, g, st, vs, tp);
    } else if ((!(al_at(s, 5n) === null))) {
      return cons(null, al_at(s, 5n));
    } else if (al_eq(al_at(s, 2n), sym("tparam"))) {
      if (al_truthy(xat21HasPimplP(tn, al_at(st, 1n)))) {
        return cons(null, xat21MsgD2(al_at(s, 7n), al_at(s, 4n), al_at(s, 3n)));
      } else {
        return xat21VariantsOf(tail(sites), tn, g, st, xat21AddImpls(xat21ImplsOf(tn, al_at(st, 1n), null), g, tr, st, vs), true);
      }
    } else {
      const ir = xat21FindImpl(tn, al_at(s, 3n), al_at(s, 6n), st, al_at(st, 1n));
      if ((ir === null)) {
        return cons(null, xat21MsgD2(al_at(s, 7n), al_at(s, 4n), al_at(s, 3n)));
      } else if ((al_truthy(xat21AssocOkP(mapKeys(al_at(g, 3n)), al_at(g, 3n), ir, st)) &&
        al_truthy(xat21AnyOccOkP(al_at(g, 2n), tr, ir)))) {
        return xat21VariantsOf(tail(sites), tn, g, st, xat21AddVariant(vs, al_at(s, 3n), al_at(s, 6n), ir), tp);
      } else {
        return xat21VariantsOf(tail(sites), tn, g, st, vs, tp);
      }
    }
  }
}

/** Add every concrete impl of the trait that passes the filters (a pack at a type parameter, O-H2). */
export function xat21AddImpls(irs: unknown, g: unknown, tr: unknown, st: unknown, vs: unknown): unknown {
  if ((irs === null)) {
    return vs;
  } else if ((al_truthy(xat21AssocOkP(mapKeys(al_at(g, 3n)), al_at(g, 3n), head(irs), st)) &&
    al_truthy(xat21AnyOccOkP(al_at(g, 2n), tr, head(irs))))) {
    return xat21AddImpls(tail(irs), g, tr, st, xat21AddVariant(vs, xat21TyKey(al_at(head(irs), 1n), st), al_at(head(irs), 1n), head(irs)));
  } else {
    return xat21AddImpls(tail(irs), g, tr, st, vs);
  }
}

/** Name of the first impure method of an impl (for D4), falling back to the trait's first method. */
export function xat21ImpureMethod(ir: unknown, tr: unknown): string {
  const d = xat21FirstEffDef(al_at(ir, 5n));
  if ((!(d === null))) {
    return xat21Lc(d);
  } else if (pairp(al_at(tr, 4n))) {
    return xat21Lc(al_at(head(al_at(tr, 4n)), 0n));
  } else {
    return "?";
  }
}

/** Name of the first impl def declaring a non-pure effect clause, or nil. */
export function xat21FirstEffDef(ds: unknown): unknown {
  if ((ds === null)) {
    return null;
  } else if ((!(al_truthy(xat21PureClauseP(al_at(xat21SplitDef(head(ds)), 3n)))))) {
    return al_at(xat21SplitDef(head(ds)), 0n);
  } else {
    return xat21FirstEffDef(tail(ds));
  }
}

/** D4 / D5 over the variants of one group: nil when every variant is pure and dyn/fn/any-free. */
export function xat21VariantErr(tn: string, vs: unknown, st: unknown): unknown {
  if ((vs === null)) {
    return null;
  } else if (al_truthy(al_at(al_at(head(vs), 2n), 8n))) {
    return xat21MsgD4(tn, al_at(head(vs), 0n), xat21ImpureMethod(al_at(head(vs), 2n), ((al_at(st, 0n)).get(tn) ?? null)));
  } else if ((!(xat21TyBad(al_at(head(vs), 1n), st, new Map(), 24n) === null))) {
    return xat21MsgD5(tn, al_at(head(vs), 0n), xat21TyBad(al_at(head(vs), 1n), st, new Map(), 24n));
  } else {
    return xat21VariantErr(tn, tail(vs), st);
  }
}

/**
 * Check one group: `(cons t (cons variants tparam-p))` or `(cons nil diagnostic)`, in rule order
 * site diagnostics, D6/D7, D3, D9 (instance cap), D4, D5.
 */
export function xat21CheckGroup(g: unknown, sites: unknown, st: unknown, mi: unknown, whole: unknown): unknown {
  const tn = al_at(g, 0n);
  if ((!((al_at(st, 0n)).has(tn)))) {
    return cons(null, xat21MsgD3(tn, al_at(g, 1n)));
  } else {
    return xat21LetOk((vr(xat21VariantsOf(reverse(sites), tn, g, st, null, null)))(), (() => {
      const vs = head(vr);
      const ce = xat21ClosedErr(tn, mi, whole);
      if ((!(ce === null))) {
        return cons(null, ce);
      } else if ((vs === null)) {
        return cons(null, xat21MsgD3(tn, al_at(g, 1n)));
      } else if ((xat21Plen(vs) > xat21InstCap())) {
        return cons(null, xat21MsgD9(tn, al_at(g, 1n), xat21Plen(vs)));
      } else if ((!(xat21VariantErr(tn, vs, st) === null))) {
        return cons(null, xat21VariantErr(tn, vs, st));
      } else {
        return cons(true, vr);
      }
    })());
  }
}

/**
 * Data type name of a group: `__xa_dyn_<trait>` plus `_<assoc-key>` when associated types are bound, each part
 * module-qualified and z-encoded (z-encoding never emits `_`, so the separator keeps the name injective).
 */
export function xat21Dname(gk: string): string {
  return ("__xa_dyn_" + xat21Gpart(gk));
}

/** Encoded group part `<trait>` or `<trait>_<assoc-key>`. */
export function xat21Gpart(gk: string): string {
  const i = stringFind(gk, "|", 0n);
  const tn = ((i < 0n) ? gk : al_sub(gk, 0n, i));
  const ak = ((i < 0n) ? "" : al_sub(gk, al_wrap((i + 1n)), al_len(gk)));
  if ((al_len(ak) === 0n)) {
    return xat21Zenc(tn);
  } else {
    return (xat21Zenc(tn) + "_" + xat21Zenc(ak));
  }
}

/** Variant constructor of one packed type in a group. */
export function xat21Cname(gk: string, ck: string): string {
  return stringToSymbol(("__xa_dync_" + xat21Gpart(gk) + "__" + xat21Zenc(ck)));
}

/** Receiver wrapper name for one (group, packed type, trait, method). */
export function xat21Wname(gk: string, ck: string, tn: string, m: string): string {
  return stringToSymbol(("__xa_dynw_" + xat21Gpart(gk) + "__" + xat21Zenc(ck) + "__" + xat21Zenc(tn) + "__" + xat21Zenc(m)));
}

/** Constructor table `type-key -> ctor` of a variant list. */
export function xat21CtorMap(gk: string, vs: unknown, acc: unknown): unknown {
  if ((vs === null)) {
    return acc;
  } else {
    return xat21CtorMap(gk, tail(vs), mapPut(acc, al_at(head(vs), 0n), xat21Cname(gk, al_at(head(vs), 0n))));
  }
}

/** `(data D (ctor (__xa_self C)) ...)`. */
export function xat21GenData(gk: string, vs: unknown): unknown {
  return cons(sym("data"), cons(stringToSymbol(xat21Dname(gk)), xat21GenVars(gk, vs, null)));
}

/** Variant specs of the generated data type. */
export function xat21GenVars(gk: string, vs: unknown, acc: unknown): unknown {
  if ((vs === null)) {
    return reverse(acc);
  } else {
    return xat21GenVars(gk, tail(vs), cons([xat21Cname(gk, al_at(head(vs), 0n)), [sym("__xa_self"), al_at(head(vs), 1n)]], acc));
  }
}

/** Substitute associated types in a method type: a bare `A` or `(A tv)` becomes its binding. */
export function xat21AssocSubst(ty: unknown, am: unknown): unknown {
  if ((al_truthy(xat21NameP(ty)) && am.has(xat21Lc(ty)))) {
    return (am.get(xat21Lc(ty)) ?? null);
  } else if ((pairp(ty) &&
    (xat21Plen(ty) === 2n) &&
    al_truthy(xat21NameP(head(ty))) &&
    am.has(xat21Lc(head(ty))) &&
    al_truthy(xat21NameP(head(tail(ty)))))) {
    return (am.get(xat21Lc(head(ty))) ?? null);
  } else if (pairp(ty)) {
    return cons(xat21AssocSubst(head(ty), am), xat21AssocSubst(tail(ty), am));
  } else {
    return ty;
  }
}

/** Parameter list with the receiver retyped to `rty` and the rest assoc-substituted. */
export function xat21SubParams(ps: unknown, rty: unknown, am: unknown, first: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return reverse(acc);
  } else {
    const p = head(ps);
    const pr = xat21Param(p);
    return xat21SubParams(tail(ps), rty, am, null, cons(
      (al_truthy(first) ? [head(pr), rty] : (pairp(p) ? cons(head(p), xat21AssocSubst(tail(p), am)) : p)),
      acc
    ));
  }
}

/** Argument names of a parameter list. */
export function xat21ArgNames(ps: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return reverse(acc);
  } else {
    return xat21ArgNames(tail(ps), cons(head(xat21Param(head(ps))), acc));
  }
}

/** Merge two assoc maps, the first winning. */
export function xat21AmMerge(a: unknown, b: unknown): unknown {
  return xat21AmMergeLoop(mapKeys(a), a, b);
}

export function xat21AmMergeLoop(ks: unknown, a: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    return xat21AmMergeLoop(tail(ks), a, mapPut(acc, head(ks), (a.get(head(ks)) ?? null)));
  }
}

/** Assoc bindings a packed type supplies for trait `u`, merged over the group's. */
export function xat21VarAm(v: unknown, u: string, gam: unknown, st: unknown): unknown {
  const ir = xat21FindImpl(u, al_at(v, 0n), al_at(v, 1n), st, al_at(st, 1n));
  return xat21AmMerge(((ir === null) ? new Map() : al_at(ir, 4n)), gam);
}

/** `(def name params [-> R] [contracts] body)`. */
export function xat21MkDef(nm: unknown, ps: unknown, ret: unknown, cs: unknown, body: unknown): unknown {
  return cons(
    sym("def"),
    cons(nm, cons(ps, xat21App(((ret === null) ? null : [sym("->"), ret]), xat21App(cs, [body]))))
  );
}

/** Receiver wrappers of one method across a group's variants. */
export function xat21GenWrappers(gk: string, vs: unknown, u: string, mr: unknown, gam: unknown, st: unknown, acc: unknown): unknown {
  if ((vs === null)) {
    return acc;
  } else {
    const v = head(vs);
    const am = xat21VarAm(v, u, gam, st);
    const ps = xat21SubParams(al_at(mr, 1n), al_at(v, 1n), am, true, null);
    const w = xat21MkDef(xat21Wname(gk, al_at(v, 0n), u, xat21Lc(al_at(mr, 0n))), ps, xat21AssocSubst(al_at(mr, 2n), am), xat21ReqEns(al_at(mr, 4n), null), cons(al_at(mr, 0n), xat21ArgNames(ps, null)));
    return xat21GenWrappers(gk, tail(vs), u, mr, gam, st, cons(w, acc));
  }
}

/** Match clauses of a dispatcher: one arm per variant calling its wrapper on the receiver. */
export function xat21GenArms(gk: string, vs: unknown, u: string, mr: unknown, rest: unknown, acc: unknown): unknown {
  if ((vs === null)) {
    return reverse(acc);
  } else {
    const v = head(vs);
    return xat21GenArms(gk, tail(vs), u, mr, rest, cons(
      [
        [xat21Cname(gk, al_at(v, 0n)), sym("__xa_r")],
        cons(xat21Wname(gk, al_at(v, 0n), u, xat21Lc(al_at(mr, 0n))), cons(sym("__xa_r"), rest))
      ],
      acc
    ));
  }
}

/** Dispatcher def of one method: a total `match` over the closed set. */
export function xat21GenDispatch(gk: string, vs: unknown, u: string, mr: unknown, gam: unknown, dsym: unknown): unknown {
  const ps = xat21SubParams(al_at(mr, 1n), dsym, gam, true, null);
  const names = xat21ArgNames(ps, null);
  return xat21MkDef(al_at(mr, 0n), ps, xat21AssocSubst(al_at(mr, 2n), gam), null, cons(sym("match"), cons(head(names), xat21GenArms(gk, vs, u, mr, tail(names), null))));
}

/** `(:type A T)` items an impl of trait `u` for the data type carries. */
export function xat21GenAssocItems(as: unknown, gam: unknown, vs: unknown, u: unknown, st: unknown, acc: unknown): unknown {
  if ((as === null)) {
    return reverse(acc);
  } else {
    const b = (gam.has(head(as)) ? (gam.get(head(as)) ?? null) : ((vs === null) ? null : al_map_get_or(xat21VarAm(head(vs), u, new Map(), st), head(as), null)));
    return xat21GenAssocItems(tail(as), gam, vs, u, st, ((b === null) ? acc : cons([sym(":type"), stringToSymbol(head(as)), b], acc)));
  }
}

/** Dispatchers and wrappers for every method of one trait of the closure: `(cons impl-form wrappers)`. */
export function xat21GenTraitImpl(gk: string, vs: unknown, u: string, gam: unknown, dsym: unknown, pk: unknown, st: unknown): unknown {
  const tr = ((al_at(st, 0n)).get(u) ?? null);
  const ms = al_at(tr, 4n);
  const ws = xat21GenAllWrappers(gk, vs, u, ms, gam, st, null);
  const ds = xat21GenAllDispatch(gk, vs, u, ms, gam, dsym, null);
  const pkd = ((pk === null) ? null : [xat21MkDef(pk, [[sym("__xa_v"), dsym]], dsym, null, sym("__xa_v"))]);
  const its = xat21App(xat21GenAssocItems(al_at(tr, 5n), gam, vs, u, st, null), xat21App(ds, pkd));
  return cons(cons(sym("impl"), cons([al_at(tr, 0n), dsym], its)), ws);
}

/** Wrappers of every method. */
export function xat21GenAllWrappers(gk: string, vs: unknown, u: string, ms: unknown, gam: unknown, st: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    return acc;
  } else {
    return xat21GenAllWrappers(gk, vs, u, tail(ms), gam, st, xat21GenWrappers(gk, vs, u, head(ms), gam, st, acc));
  }
}

/** Dispatchers of every method. */
export function xat21GenAllDispatch(gk: string, vs: unknown, u: string, ms: unknown, gam: unknown, dsym: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    return reverse(acc);
  } else {
    return xat21GenAllDispatch(gk, vs, u, tail(ms), gam, dsym, cons(xat21GenDispatch(gk, vs, u, head(ms), gam, dsym), acc));
  }
}

/** Generated forms of one group: `(vec data-form impls wrappers)`; the packer goes on the group trait's impl. */
export function xat21GenGroup(gk: string, g: unknown, vs: unknown, pk: unknown, st: unknown): unknown {
  const dsym = stringToSymbol(xat21Dname(gk));
  return xat21GenClosure(gk, vs, xat21Closure([al_at(g, 0n)], st, null), al_at(g, 3n), dsym, pk, al_at(g, 0n), st, [xat21GenData(gk, vs), null, null]);
}

/** Walk the supertrait closure generating one impl per trait. */
export function xat21GenClosure(gk: string, vs: unknown, tls: unknown, gam: unknown, dsym: unknown, pk: unknown, tn: string, st: unknown, acc: unknown): unknown {
  if ((tls === null)) {
    return acc;
  } else {
    const r = xat21GenTraitImpl(gk, vs, head(tls), gam, dsym, (al_equal(head(tls), tn) ? pk : null), st);
    return xat21GenClosure(gk, vs, tail(tls), gam, dsym, pk, tn, st, [al_at(acc, 0n), cons(head(r), al_at(acc, 1n)), xat21App(tail(r), al_at(acc, 2n))]);
  }
}

/** True when a trait has a type-parameter pack site. */
export function xat21TparamSiteP(tn: string, sites: unknown): unknown {
  if ((sites === null)) {
    return null;
  } else if ((al_equal(al_at(head(sites), 1n), tn) && al_eq(al_at(head(sites), 2n), sym("tparam")))) {
    return head(sites);
  } else {
    return xat21TparamSiteP(tn, tail(sites));
  }
}

/** Concrete impl of the trait missing from the variants (a type-parameter pack must cover every impl), or nil. */
export function xat21UncoveredImpl(irs: unknown, vs: unknown, st: unknown): unknown {
  if ((irs === null)) {
    return null;
  } else if (al_truthy(xat21HasVariantP(vs, xat21TyKey(al_at(head(irs), 1n), st)))) {
    return xat21UncoveredImpl(tail(irs), vs, st);
  } else {
    return head(irs);
  }
}

/**
 * Build the rewrite table over all groups: `(cons t (vec table gens pk-map))` or the first diagnostic.
 * table: group key -> `(vec data-sym ctor-map packer size closure)`; pk-map: trait -> `(vec packer data-sym ctor-map)`.
 */
export function xat21BuildTable(gks: unknown, groups: unknown, sites: unknown, st: unknown, mi: unknown, whole: unknown, used: unknown, table: unknown, gens: unknown, pkm: unknown): unknown {
  if ((gks === null)) {
    return cons(true, [table, reverse(gens), pkm]);
  } else {
    const gk = head(gks);
    const g = (groups.get(gk) ?? null);
    const tn = al_at(g, 0n);
    return xat21LetOk((vr(xat21CheckGroup(g, sites, st, mi, whole)))(), (() => {
      const vs = head(vr);
      const tps = xat21TparamSiteP(tn, sites);
      const unc = ((tps === null) ? null : xat21UncoveredImpl(xat21ImplsOf(tn, al_at(st, 1n), null), vs, st));
      const pk = (
        (tps === null)
          ? null
          : stringToSymbol(xat21Fresh(("xadynpack-" + xat21Zenc(tn) + "-"), used, 0n))
      );
      const cm = xat21CtorMap(gk, vs, new Map());
      const dsym = stringToSymbol(xat21Dname(gk));
      if ((!(unc === null))) {
        return cons(null, xat21MsgD2(al_at(tps, 7n), al_at(tps, 4n), al_at(tps, 3n)));
      } else if (((!(tps === null)) && pkm.has(tn))) {
        return cons(null, xat21MsgD2(al_at(tps, 7n), al_at(tps, 4n), al_at(tps, 3n)));
      } else {
        return xat21BuildTable(tail(gks), groups, sites, st, mi, whole, ((pk === null) ? used : mapPut(used, al_str(pk), true)), mapPut(table, gk, [dsym, cm, pk, xat21Plen(vs), xat21Closure([tn], st, null)]), cons(xat21GenGroup(gk, g, vs, pk, st), gens), ((pk === null) ? pkm : mapPut(pkm, tn, [pk, dsym, cm])));
      }
    })());
  }
}

/** Add the packer signature to a trait form and packer defs to its concrete impls. */
export function xat21WirePk(f: unknown, st: unknown, pkm: unknown): unknown {
  if ((al_truthy(xat21FormP(f, "trait")) && pairp(nth(1n, f)) && pkm.has(xat21Lc(head(nth(1n, f)))))) {
    const p = (pkm.get(xat21Lc(head(nth(1n, f)))) ?? null);
    return xat21App(f, [[al_at(p, 0n), [[sym("__xa_v"), head(tail(nth(1n, f)))]], sym("->"), al_at(p, 1n)]]);
  } else if (al_truthy(xat21FormP(f, "impl"))) {
    const ir = xat21ParseImpl(f, al_at(st, 0n));
    if (((ir === null) || al_truthy(al_at(ir, 6n)) || (!(pkm.has(al_at(ir, 0n)))))) {
      return f;
    } else {
      const p = (pkm.get(al_at(ir, 0n)) ?? null);
      const c = al_map_get_or(al_at(p, 2n), xat21TyKey(al_at(ir, 1n), st), null);
      return xat21App(f, [xat21MkDef(al_at(p, 0n), [[sym("__xa_v"), al_at(ir, 1n)]], al_at(p, 1n), null, [c, sym("__xa_v")])]);
    }
  } else {
    return f;
  }
}

/** Rewrite pass output: dyn types replaced and packers wired, skipped forms untouched. */
export function xat21FinishForms(fs: unknown, skips: unknown, st: unknown, table: unknown, pkm: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return reverse(acc);
  } else {
    return xat21FinishForms(tail(fs), tail(skips), st, table, pkm, cons(
      (al_truthy(head(skips)) ? head(fs) : xat21WirePk(xat21RwDyn(head(fs), st, table), st, pkm)),
      acc
    ));
  }
}

/**
 * Call-graph node index of a program: `(cons nodes targets)`. nodes: label -> `(vec body user-p decreases-p)`;
 * targets: symbol -> labels it may call (a trait method name reaches every impl and default of that method).
 */
export function xat21CgIndex(forms: unknown, st: unknown, nodes: unknown, tg: unknown): unknown {
  if ((forms === null)) {
    return cons(nodes, tg);
  } else {
    const f = head(forms);
    if ((pairp(f) &&
      al_truthy(xat21DefHeadP(head(f))) &&
      (xat21Plen(f) >= 3n) &&
      al_truthy(xat21NameP((pairp(nth(1n, f)) ? head(nth(1n, f)) : nth(1n, f)))))) {
      const sd = xat21SplitDef(f);
      const lc = xat21Lc(al_at(sd, 0n));
      const lb = ("def:" + lc);
      return xat21CgIndex(tail(forms), st, mapPut(nodes, lb, [
        al_at(sd, 4n),
        al_bool((!(al_truthy(stringEqAt(lc, 0n, "__xa_dyn"))))),
        xat21HasDecreasesP(xat21Contracts(al_at(sd, 4n), null))
      ]), mapPut(tg, lc, [lb]));
    } else if (al_truthy(xat21FormP(f, "impl"))) {
      const ir = xat21ParseImpl(f, al_at(st, 0n));
      if ((ir === null)) {
        return xat21CgIndex(tail(forms), st, nodes, tg);
      } else {
        const r = xat21CgMethods(al_at(ir, 5n), ("m:" + al_at(ir, 0n) + "|" + al_at(ir, 2n) + "|"), al_bool((!(al_truthy(stringEqAt(al_at(ir, 2n), 0n, "__xa_dyn"))))), ((al_at(st, 0n)).get(al_at(ir, 0n)) ?? null), nodes, tg);
        return xat21CgIndex(tail(forms), st, head(r), tail(r));
      }
    } else if ((al_truthy(xat21FormP(f, "trait")) && pairp(nth(1n, f)))) {
      const r = xat21CgMethods(xat21TraitDefaults(tail(tail(f)), null), ("dm:" + xat21Lc(head(nth(1n, f))) + "|"), true, al_map_get_or(al_at(st, 0n), xat21Lc(head(nth(1n, f))), null), nodes, tg);
      return xat21CgIndex(tail(forms), st, head(r), tail(r));
    } else {
      return xat21CgIndex(tail(forms), st, nodes, tg);
    }
  }
}

/** Default method defs of trait items. */
export function xat21TraitDefaults(its: unknown, acc: unknown): unknown {
  if ((!pairp(its))) {
    return reverse(acc);
  } else if ((pairp(head(its)) && al_truthy(xat21DefHeadP(head(head(its)))))) {
    return xat21TraitDefaults(tail(its), cons(head(its), acc));
  } else {
    return xat21TraitDefaults(tail(its), acc);
  }
}

/** Register method nodes; a method counts as measured when its def or the trait signature has `decreases`. */
export function xat21CgMethods(ds: unknown, pfx: string, user: unknown, tr: unknown, nodes: unknown, tg: unknown): unknown {
  if ((ds === null)) {
    return cons(nodes, tg);
  } else {
    const sd = xat21SplitDef(head(ds));
    const mlc = xat21Lc(al_at(sd, 0n));
    const lb = (pfx + mlc);
    const dec = al_or(xat21HasDecreasesP(xat21Contracts(al_at(sd, 4n), null)), () => xat21SigDecP(tr, mlc));
    return xat21CgMethods(tail(ds), pfx, user, tr, mapPut(nodes, lb, [al_at(sd, 4n), user, dec]), mapPut(tg, mlc, cons(lb, al_map_get_or(tg, mlc, null))));
  }
}

/** True when the trait signature of a method carries `decreases`. */
export function xat21SigDecP(tr: unknown, mlc: string): boolean {
  if ((tr === null)) {
    return null;
  } else {
    return xat21SigDecLoop(al_at(tr, 4n), mlc);
  }
}

export function xat21SigDecLoop(ms: unknown, mlc: string): boolean {
  if ((ms === null)) {
    return null;
  } else if (al_equal(xat21Lc(al_at(head(ms), 0n)), mlc)) {
    return xat21HasDecreasesP(al_at(head(ms), 4n));
  } else {
    return xat21SigDecLoop(tail(ms), mlc);
  }
}

/** Successor labels of a node. */
export function xat21Succ(lb: string, idx: unknown): unknown {
  const n = al_map_get_or(head(idx), lb, null);
  if ((n === null)) {
    return null;
  } else {
    return xat21SuccLoop(mapKeys(xat21Syms(al_at(n, 0n))), tail(idx), null);
  }
}

export function xat21SuccLoop(ks: unknown, tg: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    return xat21SuccLoop(tail(ks), tg, xat21App(al_map_get_or(tg, head(ks), null), acc));
  }
}

/** Reachable labels from a stack (excluding nothing; `seen` is the visited set). */
export function xat21Bfs(stk: unknown, idx: unknown, seen: unknown): unknown {
  if ((stk === null)) {
    return seen;
  } else if (seen.has(head(stk))) {
    return xat21Bfs(tail(stk), idx, seen);
  } else {
    return xat21Bfs(xat21App(xat21Succ(head(stk), idx), tail(stk)), idx, mapPut(seen, head(stk), true));
  }
}

/** D8: for every dispatcher on a cycle, every user member of its cycle needs a `decreases` clause. */
export function xat21ChkD8(lbs: unknown, idx: unknown): unknown {
  if ((lbs === null)) {
    return cons(true, null);
  } else if ((!(al_truthy(stringEqAt(head(lbs), 0n, "m:")) && (stringFind(head(lbs), "|__xa_dyn", 0n) >= 0n)))) {
    return xat21ChkD8(tail(lbs), idx);
  } else {
    const fwd = xat21Bfs(xat21Succ(head(lbs), idx), idx, new Map());
    if ((!fwd.has(head(lbs)))) {
      return xat21ChkD8(tail(lbs), idx);
    } else {
      const bad = xat21D8Member(mapKeys(fwd), head(lbs), idx);
      if ((bad === null)) {
        return xat21ChkD8(tail(lbs), idx);
      } else {
        return cons(null, xat21MsgD8(bad, xat21LabelTrait(head(lbs))));
      }
    }
  }
}

/** First unmeasured user member of the cycle through `disp`, by display name, or nil. */
export function xat21D8Member(ls: unknown, disp: string, idx: unknown): unknown {
  if ((ls === null)) {
    return null;
  } else if (al_truthy((() => {
    const n = al_map_get_or(head(idx), head(ls), null);
    return (
      (!(n === null))
        ? (
          al_truthy(al_at(n, 1n))
            ? (
              al_bool((!(al_truthy(al_at(n, 2n))))) &&
              al_bool((xat21Bfs(xat21Succ(head(ls), idx), idx, new Map())).has(disp))
            )
            : null
        )
        : null
    );
  })())) {
    return xat21LabelName(head(ls));
  } else {
    return xat21D8Member(tail(ls), disp, idx);
  }
}

/** Display name of a node label (`def:f` -> `f`, `m:t|c|m` -> `m`). */
export function xat21LabelName(lb: string): string {
  const i = xat21LastBar(lb, 0n, -1n);
  if ((i >= 0n)) {
    return al_sub(lb, al_wrap((i + 1n)), al_len(lb));
  } else {
    return al_sub(lb, al_wrap((stringFind(lb, ":", 0n) + 1n)), al_len(lb));
  }
}

/** Index of the last `|`. */
export function xat21LastBar(s: string, i: bigint, last: bigint): bigint {
  if ((i >= al_len(s))) {
    return last;
  } else if ((al_at(s, i) === 124n)) {
    return xat21LastBar(s, al_wrap((i + 1n)), i);
  } else {
    return xat21LastBar(s, al_wrap((i + 1n)), last);
  }
}

/** Trait of a method label `m:t|c|m`. */
export function xat21LabelTrait(lb: string): string {
  return al_sub(lb, 2n, stringFind(lb, "|", 0n));
}

/**
 * Closed-set size a dispatch factor may split on: its own group, or the largest group whose closure holds the
 * method's trait when the receiver type is unknown; 0 for a statically known non-dyn receiver.
 */
export function xat21FactorSize(f: unknown, table: unknown, st: unknown): unknown {
  const raw = (
    ((al_at(f, 2n) === null) || vecp(al_at(f, 2n)))
      ? al_at(f, 2n)
      : xat21NormTy(al_at(f, 2n), st, 16n)
  );
  const ty = (() => {
    const uq = xat21Unq(raw);
    if ((uq === null)) {
      return raw;
    } else {
      return uq;
    }
  })();
  if ((pairp(ty) && al_truthy(xat21Is(head(ty), "dyn")))) {
    const g = al_map_get_or(table, xat21Gkey(xat21Spec(head(tail(ty))), st), null);
    if ((g === null)) {
      return 0n;
    } else {
      return al_at(g, 3n);
    }
  } else if ((ty === null)) {
    return xat21MaxSize(mapKeys(table), table, al_at(f, 1n), 0n);
  } else {
    return 0n;
  }
}

/** Largest group size whose supertrait closure contains a trait. */
export function xat21MaxSize(ks: unknown, table: unknown, tn: string, m: bigint): bigint {
  if ((ks === null)) {
    return m;
  } else {
    const g = (table.get(head(ks)) ?? null);
    return xat21MaxSize(tail(ks), table, tn, ((al_truthy(xat21SmemP(tn, al_at(g, 4n))) && (al_at(g, 3n) > m)) ? al_at(g, 3n) : m));
  }
}

/** D9: the product of dispatch splits within one context stays within the case-split budget. */
export function xat21ChkD9(fs: unknown, table: unknown, st: unknown, prods: unknown): unknown {
  if ((fs === null)) {
    return cons(true, null);
  } else {
    const f = head(fs);
    const n = xat21FactorSize(f, table, st);
    if ((n <= 1n)) {
      return xat21ChkD9(tail(fs), table, st, prods);
    } else {
      const p = al_wrap((al_map_get_or(prods, al_at(f, 0n), 1n) * n));
      if ((p > xat21SplitCap())) {
        return cons(null, xat21MsgD9(al_at(f, 1n), al_at(f, 0n), p));
      } else {
        return xat21ChkD9(tail(fs), table, st, mapPut(prods, al_at(f, 0n), p));
      }
    }
  }
}

/** True when any `dyn` or `pack-dyn` form occurs outside quoted data. */
export function xat21HasDynP(stk: unknown): boolean {
  if ((stk === null)) {
    return null;
  } else if ((!pairp(head(stk)))) {
    return xat21HasDynP(tail(stk));
  } else if (al_truthy(xat21Is(head(head(stk)), "quote"))) {
    return xat21HasDynP(tail(stk));
  } else if ((al_truthy(xat21Is(head(head(stk)), "dyn")) || al_truthy(xat21Is(head(head(stk)), "pack-dyn")))) {
    return true;
  } else {
    return xat21HasDynP(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))));
  }
}

/** Generated forms flattened: data types first, then the rewritten program, then wrappers and impls. */
export function xat21GenForms(gens: unknown, datas: unknown, rest: unknown): unknown {
  if ((gens === null)) {
    return cons(reverse(datas), rest);
  } else {
    return xat21GenForms(tail(gens), cons(al_at(head(gens), 0n), datas), xat21App(al_at(head(gens), 2n), xat21App(reverse(al_at(head(gens), 1n)), rest)));
  }
}

/**
 * Closed-world `dyn` elimination over a module-flattened, thread-expanded program. `pre` is the program before
 * module flattening (exports, imports and impl records for D6/D7); `reach` maps the lowercased names of reached
 * defs (nil: every def is reached). Returns `(cons t forms)` or `(cons nil diagnostic)`; a program with no reached
 * `dyn` is returned unchanged so the Wave-T18 checks keep their messages for unmodelled shapes.
 */
export function xat21DynDesugar(forms: unknown, pre: unknown, reach: unknown): unknown {
  return xat21DynDesugarNt(forms, pre, reach, new Map());
}

/** `xat21-dyn-desugar` with the nominal newtype aliases `nts` (lowercased names) kept as distinct packed types. */
export function xat21DynDesugarNt(forms: unknown, pre: unknown, reach: unknown, nts: unknown): unknown {
  if ((!al_truthy(xat21HasDynP([forms])))) {
    return cons(true, forms);
  } else {
    const st = xat21CollectNt(forms, nts);
    const w1 = xat21WalkAll(forms, st, reach, new Map(), [null, null], null, null, null);
    if ((al_at(w1, 3n) === null)) {
      return cons(true, forms);
    } else {
      return xat21LetOk((tab(xat21BuildTable(mapKeys(xat21Groups(al_at(w1, 3n), new Map())), xat21Groups(al_at(w1, 3n), new Map()), al_at(al_at(w1, 1n), 0n), st, xat21ModInfo(pre, null, null, null, null), xat21WholeP(forms), xat21Syms(forms), new Map(), null, new Map())))(_d9(xat21ChkD9(al_at(al_at(w1, 1n), 1n), al_at(tab, 0n), st, new Map()))), (() => {
        const w2 = xat21WalkAll(forms, st, reach, al_at(tab, 0n), [null, null], null, null, null);
        const body = xat21FinishForms(al_at(w2, 0n), al_at(w2, 2n), st, al_at(tab, 0n), al_at(tab, 2n), null);
        const gf = xat21GenForms(al_at(tab, 1n), null, null);
        const out = xat21App(head(gf), xat21App(body, xat21RwDynList(tail(gf), st, al_at(tab, 0n), null)));
        const idx = xat21CgIndex(out, xat21CollectNt(out, nts), new Map(), new Map());
        return xat21LetOk((_d8(xat21ChkD8(mapKeys(head(idx)), idx)))(), cons(true, out));
      })());
    }
  }
}

/**
 * `alien-verify` entry (Section 5.1): closed-world dyn elimination before the Wave-T18 pass; `nts` names the Wave-T21
 * newtypes over a scalar, which `alien-verify` models as 0-arity aliases but packs as their own nominal types.
 */
export function xanT21DynDesugar(forms: unknown, pre: unknown, reach: unknown, nts: unknown): unknown {
  return xat21DynDesugarNt(forms, pre, reach, nts);
}

/** R1: an inline refinement type in a position that is not modelled. */
export function xat21MsgR1(ty: unknown, ctx: string): string {
  return ("Unmodelled refinement: inline refinement type " + formatSexp(ty) + " nested inside " + ctx + " is not supported; declare a (type ...) alias");
}

/** R2: a lambda outside `(funcall (lambda ...) args)`. */
export function xat21MsgR2(ctx: string): string {
  return ("Unmodelled refinement predicate in " + ctx + ": a lambda is supported only as (funcall (lambda ...) args)");
}

/** R3: an impure or unmodelled operation in a predicate. */
export function xat21MsgR3(ctx: string, op: unknown): string {
  return ("Unmodelled refinement predicate in " + ctx + ": " + xat21Lc(op) + " is not a pure modelled operation");
}

/** Free name in an inline refinement predicate (the binder-only rule's message, widened to the inline scope). */
export function xat21MsgFree(ctx: string, n: unknown): string {
  return ("Refinement predicate in " + ctx + " uses the free name '" + xat21Lc(n) + "'; an inline refinement may mention only its binder, the parameters, result and its own let-bound names");
}

/** Reserved binder spelling. */
export function xat21MsgReserved(b: unknown): string {
  return ("Invalid binder " + xat21Lc(b) + ": the __xa_ prefix is reserved");
}

/** Duplicate binder in a predicate `let` or `lambda`. */
export function xat21MsgDup(what: string, nm: unknown, form: string, ctx: string): string {
  return ("Duplicate " + what + " " + xat21Lc(nm) + " in " + form + " in " + ctx);
}

/** True for a user binder spelled with the reserved `__xa_` prefix. */
export function xat21ReservedP(b: unknown): boolean {
  return (al_truthy(xat21NameP(b)) ? stringEqAt(xat21Lc(b), 0n, "__xa_") : null);
}

/**
 * True for a binder name the compiler refuses with "Forbidden internal compiler op" (a refinement binder, a `let`,
 * `let*` or `par-let` name, a lambda, `mv-let` or `bind` binder, a pattern variable): a reserved name, or `quote`,
 * which it cannot bind, so both tools would otherwise verify a program that never builds.
 */
export function xat21PredBinderBadP(b: unknown): boolean {
  return al_or(
    xat21ReservedP(b),
    () => (al_truthy(xat21NameP(b)) ? al_equal(xat21Lc(b), "quote") : null)
  );
}

/** Refusal text for xat21-pred-binder-bad-p. */
export function xat21MsgPredBinder(b: unknown): string {
  if (al_truthy(xat21ReservedP(b))) {
    return xat21MsgReserved(b);
  } else {
    return "Invalid binder quote: the compiler cannot bind the name of the quote form";
  }
}

/** True for a two-element `(quote x)` form, which the compiler's declaration check reads as a quoted type. */
export function xat21QuoteFormP(x: unknown): boolean {
  return (
    pairp(x)
      ? (
        al_truthy(xat21Is(head(x), "quote"))
          ? (pairp(tail(x)) && al_bool((tail(tail(x)) === null)))
          : null
      )
      : null
  );
}

/**
 * True when the symbol `quote` occurs in a declaration (a parameter spec or a return type) outside a two-element
 * `(quote x)` form: the compiler refuses it there, while a plain `(quote T)` parameter passes as a quoted type.
 */
export function xat21DeclQuoteP(d: unknown): boolean {
  if (al_truthy(xat21NameP(d))) {
    return xat21Is(d, "quote");
  } else if (((!pairp(d)) || al_truthy(xat21QuoteFormP(d)))) {
    return null;
  } else {
    return xat21DeclQuoteListP(d);
  }
}

/**
 * `xat21-decl-quote-p` over each element of a list (a dotted tail included); a tail such as the `(quote 0)` of
 * `(> quote 0)` is never read as a quoted form.
 */
export function xat21DeclQuoteListP(xs: unknown): boolean {
  if (pairp(xs)) {
    return al_or(xat21DeclQuoteP(head(xs)), () => xat21DeclQuoteListP(tail(xs)));
  } else {
    return xat21DeclQuoteP(xs);
  }
}

/** Refusal text for a signature that uses `quote` where the compiler's declaration check refuses it. */
export function xat21MsgDeclQuote(ctx: string): string {
  return ("Invalid quote in the signature of " + ctx + ": the compiler refuses the quote symbol in a parameter or return type");
}

/** Declared parameterized type names (lowercased) of a program, modules included. */
export function xat21ParamTypes(forms: unknown, acc: unknown): unknown {
  if ((!pairp(forms))) {
    return acc;
  } else if ((pairp(head(forms)) && al_truthy(xat21Is(head(head(forms)), "module")))) {
    return xat21ParamTypes(tail(forms), xat21ParamTypes(tail(tail(head(forms))), acc));
  } else if ((pairp(head(forms)) &&
    pairp(tail(head(forms))) &&
    pairp(nth(1n, head(forms))) &&
    (al_truthy(xat21Is(head(head(forms)), "struct")) ||
      al_truthy(xat21Is(head(head(forms)), "defstruct")) ||
      al_truthy(xat21Is(head(head(forms)), "data")) ||
      al_truthy(xat21Is(head(head(forms)), "type"))) &&
    al_truthy(xat21NameP(head(nth(1n, head(forms))))))) {
    return xat21ParamTypes(tail(forms), mapPut(acc, xat21Lc(head(nth(1n, head(forms)))), true));
  } else {
    return xat21ParamTypes(tail(forms), acc);
  }
}

/** Builtin and syntax type names a refinement binder may not take. */
export function xat21BuiltinTyP(x: unknown): boolean {
  const s = xat21Lc(x);
  return al_or(
    xat21TypeHeadP(x),
    () => (
      al_equal(s, "i64") ||
      (
        al_equal(s, "int") ||
        (
          al_equal(s, "num") ||
          (
            al_equal(s, "number") ||
            (
              al_equal(s, "f64") ||
              (
                al_equal(s, "str") ||
                (
                  al_equal(s, "bool") ||
                  (
                    al_equal(s, "sym") ||
                    (al_equal(s, "any") || (al_equal(s, "fixnum") || (al_equal(s, "nil") || al_equal(s, "t"))))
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
 * True for the inline refinement shape `(T b p1 ... pk)`: an atomic base (never a container head or a declared
 * parameterized type), a binder symbol that is not a type name, and one or more predicate lists.
 */
export function xat21RefineShapeP(ty: unknown, ptys: unknown): boolean {
  return (
    pairp(ty)
      ? (
        al_truthy(xat21PlistP(ty))
          ? (
            (xat21Plen(ty) >= 3n)
              ? (
                al_truthy(xat21NameP(head(ty)))
                  ? (
                    (!al_truthy(xat21TypeHeadP(head(ty))))
                      ? (
                        (!ptys.has(xat21Lc(head(ty))))
                          ? (
                            (!ptys.has(xat21Base(xat21Lc(head(ty)))))
                              ? (
                                (!(al_truthy(stringEqAt(xat21Lc(head(ty)), 0n, "!"))))
                                  ? (
                                    al_truthy(xat21NameP(head(tail(ty))))
                                      ? ((!al_truthy(xat21BuiltinTyP(head(tail(ty))))) ? xat21AllListsP(tail(tail(ty))) : null)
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
              )
              : null
          )
          : null
      )
      : null
  );
}

/** True when every element is a non-empty proper list. */
export function xat21AllListsP(xs: unknown): boolean {
  if ((xs === null)) {
    return true;
  } else if ((pairp(head(xs)) && al_truthy(xat21PlistP(head(xs))))) {
    return xat21AllListsP(tail(xs));
  } else {
    return null;
  }
}

/** First inline refinement nested anywhere inside a type (below its top), or nil. */
export function xat21NestedRefine(ty: unknown, ptys: unknown): unknown {
  if ((!pairp(ty))) {
    return null;
  } else if ((!al_truthy(xat21PlistP(ty)))) {
    return null;
  } else {
    return xat21NestedList(tail(ty), ptys);
  }
}

export function xat21NestedList(xs: unknown, ptys: unknown): unknown {
  if ((!pairp(xs))) {
    return null;
  } else if (al_truthy(xat21RefineShapeP(head(xs), ptys))) {
    return head(xs);
  } else {
    const a = xat21NestedRefine(head(xs), ptys);
    if ((a === null)) {
      return xat21NestedList(tail(xs), ptys);
    } else {
      return a;
    }
  }
}

/** Heads a refinement predicate may never use (effects, mutation, dynamic calls): R3. */
export function xat21ImpureHeadP(h: unknown): boolean {
  const s = xat21Lc(h);
  return (
    al_equal(s, "setq") ||
    (
      al_equal(s, "set!") ||
      (
        al_equal(s, "while") ||
        (
          al_equal(s, "funcall") ||
          (
            al_equal(s, "apply") ||
            (
              al_equal(s, "print") ||
              (
                al_equal(s, "println") ||
                (
                  al_equal(s, "prin1") ||
                  (
                    al_equal(s, "write-file") ||
                    (
                      al_equal(s, "read-file") ||
                      (
                        al_equal(s, "sys-exec") ||
                        (
                          al_equal(s, "spawn") ||
                          (
                            al_equal(s, "send") ||
                            (
                              al_equal(s, "recv") ||
                              (
                                al_equal(s, "future") ||
                                (
                                  al_equal(s, "await") ||
                                  (
                                    al_equal(s, "defvar") ||
                                    (
                                      al_equal(s, "error") ||
                                      (
                                        al_equal(s, "xa-try") ||
                                        (al_equal(s, "vec-set!") || (al_equal(s, "put!") || al_equal(s, "push!")))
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
 * Binding builtins outside the Section 5.5 predicate grammar: the renamer never freshens their binders, so a
 * substituted subject or a renamed `let` name could land inside one and read the wrong binding (R3).
 */
export function xat21BinderHeadP(h: unknown): boolean {
  const s = xat21Lc(h);
  return (
    al_equal(s, "if-some") ||
    (
      al_equal(s, "when-some") ||
      (al_equal(s, "if-match") || (al_equal(s, "when-match") || al_equal(s, "recv-match")))
    )
  );
}

/** Kind test of a typed lambda parameter (the compiler's parameter guard), or nil for an unsupported type (R2). */
export function xat21KindTest(ty: unknown, v: unknown): unknown {
  const s = (al_truthy(xat21NameP(ty)) ? xat21Lc(ty) : "");
  if ((al_equal(s, "i64") || al_equal(s, "fixnum"))) {
    return [sym("fixnump"), v];
  } else if (al_equal(s, "int")) {
    return [sym("integerp"), v];
  } else if ((al_equal(s, "num") || al_equal(s, "number"))) {
    return [sym("numberp"), v];
  } else if (al_equal(s, "str")) {
    return [sym("stringp"), v];
  } else if (al_equal(s, "sym")) {
    return [sym("symbolp"), v];
  } else if (al_equal(s, "any")) {
    return true;
  } else {
    return null;
  }
}

/**
 * Rename/reduce state: `(vec used counter param-types)` (param-types: lowercased parameter -> type key, used to
 * drop a kind test the parameter guard already established); results are `(cons t (cons expr state))` or `(cons nil msg)`.
 */
export function xat21FreshSym(rs: unknown): unknown {
  const s = xat21Fresh("__xa_rf", al_at(rs, 0n), al_at(rs, 1n));
  return cons(
    stringToSymbol(s),
    [mapPut(al_at(rs, 0n), s, true), al_wrap((al_at(rs, 1n) + 1n)), al_at(rs, 2n)]
  );
}

/** Beta-reduce, rename and purity-check a predicate under renaming map `ren` (lowercased old -> new symbol). */
export function xat21Rp(e: unknown, ren: unknown, rs: unknown, ctx: string): unknown {
  if (al_truthy(xat21NameP(e))) {
    return cons(true, cons(al_map_get_or(ren, xat21Lc(e), e), rs));
  } else if ((!(pairp(e) && al_truthy(xat21PlistP(e))))) {
    return cons(true, cons(e, rs));
  } else if (al_truthy(xat21Is(head(e), "quote"))) {
    return cons(true, cons(e, rs));
  } else if (pairp(head(e))) {
    if (al_truthy(xat21FormP(head(e), "lambda"))) {
      return cons(null, xat21MsgR2(ctx));
    } else {
      return xat21RpList(e, ren, rs, ctx, null);
    }
  } else if (al_truthy(xat21Is(head(e), "lambda"))) {
    return cons(null, xat21MsgR2(ctx));
  } else if ((al_truthy(xat21Is(head(e), "funcall")) &&
    pairp(tail(e)) &&
    al_truthy(xat21FormP(head(tail(e)), "lambda")))) {
    return xat21RpBeta(e, ren, rs, ctx);
  } else if (al_truthy(xat21ImpureHeadP(head(e)))) {
    return cons(null, xat21MsgR3(ctx, head(e)));
  } else if (((al_truthy(xat21Is(head(e), "let")) || al_truthy(xat21Is(head(e), "let*"))) &&
    (xat21Plen(e) >= 3n) &&
    al_truthy(xat21PlistP(head(tail(e)))))) {
    return xat21RpLet(e, ren, rs, ctx);
  } else if ((al_truthy(xat21Is(head(e), "par-let")) ||
    al_truthy(xat21Is(head(e), "mv-let")) ||
    al_truthy(xat21Is(head(e), "bind")) ||
    al_truthy(xat21Is(head(e), "match")) ||
    al_truthy(xat21Is(head(e), "case")) ||
    al_truthy(xat21BinderHeadP(head(e))))) {
    return cons(null, xat21MsgR3(ctx, head(e)));
  } else if (al_truthy(xat21Is(head(e), "cond"))) {
    return xat21RpCond(tail(e), ren, rs, ctx, null);
  } else {
    return xat21LetOk((r(xat21RpList(tail(e), ren, rs, ctx, null)))(), (() => {
      const hd = (
        (al_truthy(xat21NameP(head(e))) && (!al_truthy(xat21SpecialHeadP(head(e)))))
          ? al_map_get_or(ren, xat21Lc(head(e)), head(e))
          : head(e)
      );
      return cons(true, cons(cons(hd, head(r)), tail(r)));
    })());
  }
}

/** `xat21-rp` over a list. */
export function xat21RpList(es: unknown, ren: unknown, rs: unknown, ctx: string, acc: unknown): unknown {
  if ((es === null)) {
    return cons(true, cons(reverse(acc), rs));
  } else {
    return xat21LetOk((r(xat21Rp(head(es), ren, rs, ctx)))(), xat21RpList(tail(es), ren, tail(r), ctx, cons(head(r), acc)));
  }
}

/** `cond` clauses: every clause element, its test included, is a value position (renamed like any other). */
export function xat21RpCond(cs: unknown, ren: unknown, rs: unknown, ctx: string, acc: unknown): unknown {
  if ((cs === null)) {
    return cons(true, cons(cons(sym("cond"), reverse(acc)), rs));
  } else if ((pairp(head(cs)) && al_truthy(xat21PlistP(head(cs))))) {
    return xat21LetOk((r(xat21RpList(head(cs), ren, rs, ctx, null)))(), xat21RpCond(tail(cs), ren, tail(r), ctx, cons(head(r), acc)));
  } else {
    return cons(null, xat21MsgR3(ctx, sym("cond")));
  }
}

/** Rename `let` / `let*` binders: initializers under the outer (let) or growing (let*) map, bodies under the new one. */
export function xat21RpLet(e: unknown, ren: unknown, rs: unknown, ctx: string): unknown {
  return xat21LetOk((bs(xat21RpBinds(head(tail(e)), ren, ren, rs, ctx, xat21Is(head(e), "let*"), new Map(), null)))(), (() => {
    const ren2 = al_at(bs, 1n);
    const rs2 = al_at(bs, 2n);
    return xat21LetOk((body(xat21RpList(tail(tail(e)), ren2, rs2, ctx, null)))(), cons(true, cons(cons(head(e), cons(al_at(bs, 0n), head(body))), tail(body))));
  })());
}

/** Binding list renaming: `(cons t (vec binds new-map state))`. */
export function xat21RpBinds(bs: unknown, ren0: unknown, ren: unknown, rs: unknown, ctx: string, seq: unknown, seen: unknown, acc: unknown): unknown {
  if ((bs === null)) {
    return cons(true, [reverse(acc), ren, rs]);
  } else {
    const b = head(bs);
    const nm = ((pairp(b) && pairp(head(b))) ? head(head(b)) : (pairp(b) ? head(b) : b));
    if ((!(pairp(b) && al_truthy(xat21NameP(nm)) && pairp(tail(b))))) {
      return cons(null, xat21MsgR3(ctx, sym("let")));
    } else if (al_truthy(xat21PredBinderBadP(nm))) {
      return cons(null, xat21MsgPredBinder(nm));
    } else if (((!al_truthy(seq)) && seen.has(xat21Lc(nm)))) {
      return cons(null, xat21MsgDup("binding", nm, "let", ctx));
    } else if ((pairp(head(b)) &&
      pairp(tail(head(b))) &&
      al_truthy(xat21RefineShapeP(head(tail(head(b))), new Map())))) {
      return cons(null, xat21MsgR1(head(tail(head(b))), ctx));
    } else {
      return xat21LetOk((iv(xat21Rp(nth(1n, b), (al_truthy(seq) ? ren : ren0), rs, ctx)))(), (() => {
        const fr = xat21FreshSym(tail(iv));
        const nb = (pairp(head(b)) ? [cons(head(fr), tail(head(b))), head(iv)] : [head(fr), head(iv)]);
        return xat21RpBinds(tail(bs), ren0, mapPut(ren, xat21Lc(nm), head(fr)), tail(fr), ctx, seq, mapPut(seen, xat21Lc(nm), true), cons(nb, acc));
      })());
    }
  }
}

/**
 * Reduce `(funcall (lambda (p ...) body...) a ...)` to `let`, typed parameters keeping their kind test (R2 for
 * arity mismatch, `&rest`, a return annotation, a refined or unsupported parameter type).
 */
export function xat21RpBeta(e: unknown, ren: unknown, rs: unknown, ctx: string): unknown {
  const lam = head(tail(e));
  const ps = nth(1n, lam);
  const args = tail(tail(e));
  const body = tail(tail(lam));
  if (((!al_truthy(xat21PlistP(ps))) ||
    (!(xat21Plen(ps) === xat21Plen(args))) ||
    (body === null) ||
    (pairp(body) && al_truthy(xat21Is(head(body), "->"))))) {
    return cons(null, xat21MsgR2(ctx));
  } else {
    return xat21LetOk((ra(xat21RpList(args, ren, rs, ctx, null)))(bs(xat21BetaBinds(ps, head(ra), null, null, ctx, al_at(tail(ra), 2n), new Map()))), xat21RpBetaBind(head(bs), xat21AndTests(tail(bs), ((tail(body) === null) ? head(body) : cons(sym("progn"), body))), ren, tail(ra), ctx, null));
  }
}

/**
 * Bind the already-renamed arguments of a reduced lambda to fresh names (the arguments are never walked twice) and
 * rename, reduce and check the body under the extended map: `(cons t (cons (let ...) rs))`.
 */
export function xat21RpBetaBind(binds: unknown, body: unknown, ren: unknown, rs: unknown, ctx: string, acc: unknown): unknown {
  if ((binds === null)) {
    return xat21LetOk((rb(xat21Rp(body, ren, rs, ctx)))(), cons(true, cons([sym("let"), reverse(acc), head(rb)], tail(rb))));
  } else {
    const fr = xat21FreshSym(rs);
    return xat21RpBetaBind(tail(binds), body, mapPut(ren, xat21Lc(head(head(binds))), head(fr)), tail(fr), ctx, cons([head(fr), head(tail(head(binds)))], acc));
  }
}

/** Let bindings and kind tests of a reduced lambda: `(cons t (cons binds tests))`. */
export function xat21BetaBinds(ps: unknown, args: unknown, bs: unknown, ts: unknown, ctx: string, pts: unknown, seen: unknown): unknown {
  if ((ps === null)) {
    return cons(true, cons(reverse(bs), reverse(ts)));
  } else {
    const p = head(ps);
    const nm = ((pairp(p) && (xat21Plen(p) === 2n)) ? head(p) : p);
    const ty = ((pairp(p) && (xat21Plen(p) === 2n)) ? head(tail(p)) : null);
    if (((!al_truthy(xat21NameP(nm))) || al_truthy(xat21Is(nm, "&rest")))) {
      return cons(null, xat21MsgR2(ctx));
    } else if (al_truthy(xat21PredBinderBadP(nm))) {
      return cons(null, xat21MsgPredBinder(nm));
    } else if (seen.has(xat21Lc(nm))) {
      return cons(null, xat21MsgDup("parameter", nm, "lambda", ctx));
    } else if ((!pairp(p))) {
      return xat21BetaBinds(tail(ps), tail(args), cons([nm, head(args)], bs), ts, ctx, pts, mapPut(seen, xat21Lc(nm), true));
    } else if ((!(xat21KindTest(ty, nm) === null))) {
      return xat21BetaBinds(tail(ps), tail(args), cons([nm, head(args)], bs), (() => {
        const k = xat21KindTest(ty, nm);
        if ((al_eq(k, true) || al_truthy(xat21GuardedP(head(args), ty, pts)))) {
          return ts;
        } else {
          return cons(k, ts);
        }
      })(), ctx, pts, mapPut(seen, xat21Lc(nm), true));
    } else {
      return cons(null, xat21MsgR2(ctx));
    }
  }
}

/** `(and tests... body)` or `body` alone. */
export function xat21AndTests(ts: unknown, body: unknown): unknown {
  if ((ts === null)) {
    return body;
  } else {
    return cons(sym("and"), xat21App(ts, [body]));
  }
}

/**
 * Scope-aware free-name scan (Section 5.5 rule 1): the first symbol in a value position (never a call head,
 * never quoted data, never a keyword) that is neither in `bound` nor bound by an enclosing predicate `let` /
 * `let*` (whose initializers are checked outside their own binding), or nil.
 */
export function xat21PredFree(e: unknown, bound: unknown): unknown {
  if (al_truthy(xat21NameP(e))) {
    if ((bound.has(xat21Lc(e)) || al_truthy(stringEqAt(xat21Lc(e), 0n, ":")))) {
      return null;
    } else {
      return e;
    }
  } else if ((!(pairp(e) && al_truthy(xat21PlistP(e))))) {
    return null;
  } else if (al_truthy(xat21Is(head(e), "quote"))) {
    return null;
  } else if (((al_truthy(xat21Is(head(e), "let")) || al_truthy(xat21Is(head(e), "let*"))) &&
    (xat21Plen(e) >= 3n) &&
    al_truthy(xat21PlistP(head(tail(e)))))) {
    return xat21PredFreeLet(head(tail(e)), tail(tail(e)), bound, bound, xat21Is(head(e), "let*"));
  } else if (al_truthy(xat21Is(head(e), "cond"))) {
    return xat21PredFreeCond(tail(e), bound);
  } else if (pairp(head(e))) {
    return xat21PredFreeList(e, bound);
  } else {
    return xat21PredFreeList(tail(e), bound);
  }
}

/** Free-name scan over a list. */
export function xat21PredFreeList(xs: unknown, bound: unknown): unknown {
  if ((!pairp(xs))) {
    return null;
  } else {
    const a = xat21PredFree(head(xs), bound);
    if ((a === null)) {
      return xat21PredFreeList(tail(xs), bound);
    } else {
      return a;
    }
  }
}

/** Free-name scan over `cond` clauses: clause tests and bodies are all value positions. */
export function xat21PredFreeCond(cs: unknown, bound: unknown): unknown {
  if ((!pairp(cs))) {
    return null;
  } else if ((pairp(head(cs)) && al_truthy(xat21PlistP(head(cs))))) {
    const a = xat21PredFreeList(head(cs), bound);
    if ((a === null)) {
      return xat21PredFreeCond(tail(cs), bound);
    } else {
      return a;
    }
  } else {
    const a = xat21PredFree(head(cs), bound);
    if ((a === null)) {
      return xat21PredFreeCond(tail(cs), bound);
    } else {
      return a;
    }
  }
}

/** Free-name scan of a `let` / `let*`. */
export function xat21PredFreeLet(bs: unknown, body: unknown, outer: unknown, bound: unknown, seq: unknown): unknown {
  if ((bs === null)) {
    return xat21PredFreeList(body, bound);
  } else {
    const b = head(bs);
    const nm = ((pairp(b) && pairp(head(b))) ? head(head(b)) : (pairp(b) ? head(b) : b));
    const a = (
      (pairp(b) && pairp(tail(b)))
        ? xat21PredFree(nth(1n, b), (al_truthy(seq) ? bound : outer))
        : null
    );
    if ((!(a === null))) {
      return a;
    } else {
      return xat21PredFreeLet(tail(bs), body, outer, xat21EnvBindSet(bound, nm), seq);
    }
  }
}

/** Add a name to a bound set. */
export function xat21EnvBindSet(bound: unknown, nm: unknown): unknown {
  if (al_truthy(xat21NameP(nm))) {
    return mapPut(bound, xat21Lc(nm), true);
  } else {
    return bound;
  }
}

/**
 * Delegation target of the binder-only alias / field checks: the first free name of a predicate list closed over
 * `binders` (a list of symbols), with predicate-local `let` names bound in their bodies.
 */
export function xat21PredFreeBad(preds: unknown, binders: unknown): unknown {
  return xat21PredFreeList(preds, xat21NamesSet(binders, new Map()));
}

export function xat21NamesSet(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xat21NamesSet(tail(xs), xat21EnvBindSet(acc, head(xs)));
  }
}

/** Substitute a symbol in value positions of an expression, preserving special-form heads, quotes, and let/let* shadowing. */
export function xat21SubstSym(e: unknown, from: unknown, to_2: unknown): unknown {
  if ((al_truthy(xat21NameP(e)) && al_equal(xat21Lc(e), xat21Lc(from)))) {
    return to_2;
  } else if ((!(pairp(e) && al_truthy(xat21PlistP(e))))) {
    return e;
  } else if (al_truthy(xat21Is(head(e), "quote"))) {
    return e;
  } else if (((al_truthy(xat21Is(head(e), "let")) || al_truthy(xat21Is(head(e), "let*"))) &&
    (xat21Plen(e) >= 3n) &&
    al_truthy(xat21PlistP(head(tail(e)))))) {
    const isStar = xat21Is(head(e), "let*");
    const br = xat21SubstBinds(head(tail(e)), from, to_2, isStar, null, null);
    const nbs = head(br);
    const shad = tail(br);
    const nbody = (al_truthy(shad) ? tail(tail(e)) : xat21SubstList(tail(tail(e)), from, to_2, null));
    return cons(head(e), cons(nbs, nbody));
  } else if (al_truthy(xat21Is(head(e), "cond"))) {
    return cons(head(e), xat21SubstCond(tail(e), from, to_2, null));
  } else if ((al_truthy(xat21NameP(head(e))) && al_truthy(xat21SpecialHeadP(head(e))))) {
    return cons(head(e), xat21SubstList(tail(e), from, to_2, null));
  } else {
    return xat21SubstList(e, from, to_2, null);
  }
}

/** Value-position substitution over `cond` clauses: every clause element (test included) is a value expression. */
export function xat21SubstCond(cs: unknown, from: unknown, to_2: unknown, acc: unknown): unknown {
  if ((cs === null)) {
    return reverse(acc);
  } else if ((pairp(head(cs)) && al_truthy(xat21PlistP(head(cs))))) {
    return xat21SubstCond(tail(cs), from, to_2, cons(xat21SubstList(head(cs), from, to_2, null), acc));
  } else {
    return xat21SubstCond(tail(cs), from, to_2, cons(xat21SubstSym(head(cs), from, to_2), acc));
  }
}

/** Value-position substitution over a list of expressions. */
export function xat21SubstList(xs: unknown, from: unknown, to_2: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xat21SubstList(tail(xs), from, to_2, cons(xat21SubstSym(head(xs), from, to_2), acc));
  }
}

/** Binder symbol name of a `let` / `let*` entry (`x` or `(x T)`), or nil. */
export function xat21BindLhsName(lhs: unknown): unknown {
  if (al_truthy(xat21NameP(lhs))) {
    return lhs;
  } else if ((pairp(lhs) && al_truthy(xat21NameP(head(lhs))))) {
    return head(lhs);
  } else {
    return null;
  }
}

/**
 * Value-position substitution over `let` / `let*` binding initializers, stopping when `let*` shadows `from`.
 * Returns `(cons rewritten-binds shadowed-p)`.
 */
export function xat21SubstBinds(bs: unknown, from: unknown, to_2: unknown, isStar: unknown, shad: unknown, acc: unknown): unknown {
  if ((bs === null)) {
    return cons(reverse(acc), shad);
  } else {
    const b = head(bs);
    const nb = (
      (pairp(b) && pairp(tail(b)) && (!(al_truthy(isStar) && al_truthy(shad))))
        ? cons(head(b), cons(xat21SubstSym(nth(1n, b), from, to_2), tail(tail(b))))
        : b
    );
    const bn = (pairp(b) ? xat21BindLhsName(head(b)) : null);
    const nshad = (al_truthy(shad) ? shad : (al_bool((!(bn === null))) && al_equal(xat21Lc(bn), xat21Lc(from))));
    return xat21SubstBinds(tail(bs), from, to_2, isStar, nshad, cons(nb, acc));
  }
}

/** Rename, reduce and substitute an inline refinement's predicates into one conjunction: `(cons t (cons q rs))`. */
export function xat21RfConj(preds: unknown, binder: unknown, subj: unknown, base: unknown, rs: unknown, ctx: string): unknown {
  return xat21LetOk((r(xat21RpList(preds, new Map(), xat21RsWith(rs, xat21Lc(binder), base), ctx, null)))(), (() => {
    const ps = xat21SubstList(head(r), binder, subj, null);
    return cons(
      true,
      cons(
        ((tail(ps) === null) ? head(ps) : cons(sym("and"), ps)),
        [al_at(tail(r), 0n), al_at(tail(r), 1n), al_at(rs, 2n)]
      )
    );
  })());
}

/**
 * State with one name's static type (lowercased) set in the parameter-type map, or removed when the type is not a
 * plain name, so a stale outer type never vouches for a kind test.
 */
export function xat21RsWith(rs: unknown, nm: string, ty: unknown): unknown {
  const m = ((al_at(rs, 2n) === null) ? new Map() : al_at(rs, 2n));
  return [
    al_at(rs, 0n),
    al_at(rs, 1n),
    (al_truthy(xat21NameP(ty)) ? mapPut(m, nm, xat21Lc(ty)) : mapDel(m, nm))
  ];
}

/**
 * Rewrite one parameter spec: inline / nullable inline refinements to the binder form, binder-form predicates
 * renamed and reduced (a refused binder-form name rejected); R1 for a refinement nested below a container.
 * `(cons t (cons spec rs))`.
 */
export function xat21RfParam(p: unknown, ptys: unknown, bound: unknown, rs: unknown, ctx: string): unknown {
  const nm = head(xat21Param(p));
  if (al_truthy(xat21ReservedP(nm))) {
    return cons(null, xat21MsgReserved(nm));
  } else if ((!(pairp(p) && pairp(tail(p))))) {
    return cons(true, cons(p, rs));
  } else if (((tail(tail(p)) === null) && al_truthy(xat21RefineShapeP(head(tail(p)), ptys)))) {
    return xat21RfChecked(nm, head(head(tail(p))), tail(tail(head(tail(p)))), head(tail(head(tail(p)))), null, ptys, bound, rs, ctx);
  } else if (((tail(tail(p)) === null) &&
    pairp(head(tail(p))) &&
    al_truthy(xat21Is(head(head(tail(p))), "?")) &&
    (xat21Plen(head(tail(p))) === 2n) &&
    al_truthy(xat21RefineShapeP(nth(1n, head(tail(p))), ptys)))) {
    const ty = nth(1n, head(tail(p)));
    return xat21RfChecked(nm, [sym("?"), head(ty)], tail(tail(ty)), head(tail(ty)), true, ptys, bound, rs, ctx);
  } else if ((!(xat21NestedRefine(head(tail(p)), ptys) === null))) {
    return cons(null, xat21MsgR1(xat21NestedRefine(head(tail(p)), ptys), ctx));
  } else if ((pairp(tail(tail(p))) && al_truthy(xat21PredBinderBadP(nm)))) {
    return cons(null, xat21MsgPredBinder(nm));
  } else if (pairp(tail(tail(p)))) {
    return xat21LetOk((r(xat21RpList(tail(tail(p)), new Map(), rs, ctx, null)))(), cons(true, cons(cons(head(p), cons(head(tail(p)), head(r))), tail(r))));
  } else {
    return cons(true, cons(p, rs));
  }
}

/** Build `(x T q)` (or the nullable form), checking reserved binders and predicate scope. */
export function xat21RfChecked(nm: unknown, base: unknown, preds: unknown, binder: unknown, nullable: unknown, ptys: unknown, bound: unknown, rs: unknown, ctx: string): unknown {
  if (al_truthy(xat21PredBinderBadP(binder))) {
    return cons(null, xat21MsgPredBinder(binder));
  } else {
    return xat21LetOk((c(xat21RfConj(preds, binder, nm, (pairp(base) ? null : base), rs, ctx)))(), (() => {
      const free = xat21PredFree(head(c), bound);
      if ((!(free === null))) {
        return cons(null, xat21MsgFree(ctx, free));
      } else {
        return cons(
          true,
          cons([nm, base, (al_truthy(nullable) ? [sym("or"), [sym("null"), nm], head(c)] : head(c))], tail(c))
        );
      }
    })());
  }
}

/** Rewrite a parameter list. */
export function xat21RfParams(ps: unknown, ptys: unknown, bound: unknown, rs: unknown, ctx: string, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return cons(true, cons(xat21App(reverse(acc), ps), rs));
  } else {
    return xat21LetOk((r(xat21RfParam(head(ps), ptys, bound, rs, ctx)))(), xat21RfParams(tail(ps), ptys, bound, tail(r), ctx, cons(head(r), acc)));
  }
}

/** Rewrite a return type: `(T r p ...)` to `(T q)` with `r := result`; `(T pred)` predicates renamed; R1 nested. */
export function xat21RfRet(rt: unknown, ptys: unknown, bound: unknown, rs: unknown, ctx: string): unknown {
  if (al_truthy(xat21RefineShapeP(rt, ptys))) {
    if (al_truthy(xat21PredBinderBadP(head(tail(rt))))) {
      return cons(null, xat21MsgPredBinder(head(tail(rt))));
    } else {
      return xat21LetOk((c(xat21RfConj(tail(tail(rt)), head(tail(rt)), sym("result"), head(rt), rs, ctx)))(), (() => {
        const free = xat21PredFree(head(c), mapPut(bound, "result", true));
        if ((!(free === null))) {
          return cons(null, xat21MsgFree(ctx, free));
        } else {
          return cons(true, cons([head(rt), head(c)], tail(c)));
        }
      })());
    }
  } else if ((pairp(rt) &&
    (xat21Plen(rt) === 2n) &&
    al_truthy(xat21NameP(head(rt))) &&
    (!al_truthy(xat21TypeHeadP(head(rt)))) &&
    (!ptys.has(xat21Lc(head(rt)))) &&
    pairp(head(tail(rt))) &&
    al_truthy(xat21NameP(head(head(tail(rt))))) &&
    (!al_truthy(xat21TypeHeadP(head(head(tail(rt)))))))) {
    return xat21LetOk((r(xat21Rp(head(tail(rt)), new Map(), rs, ctx)))(), cons(true, cons([head(rt), head(r)], tail(r))));
  } else if ((!(xat21NestedRefine(rt, ptys) === null))) {
    return cons(null, xat21MsgR1(xat21NestedRefine(rt, ptys), ctx));
  } else if (al_truthy(xat21RefineShapeP(xat21Unq(rt), ptys))) {
    return cons(null, xat21MsgR1(rt, ctx));
  } else {
    return cons(true, cons(rt, rs));
  }
}

/** Inner type of a nullable `(? T)`, else nil. */
export function xat21Unq(ty: unknown): unknown {
  if ((pairp(ty) && al_truthy(xat21Is(head(ty), "?")) && (xat21Plen(ty) === 2n))) {
    return head(tail(ty));
  } else {
    return null;
  }
}

/** Body scan: reserved binders, refined `let` / `lambda` / `match` annotations (R1). */
export function xat21RfScan(stk: unknown, ptys: unknown, ctx: string): unknown {
  if ((stk === null)) {
    return null;
  } else if ((!(pairp(head(stk)) && al_truthy(xat21PlistP(head(stk)))))) {
    return xat21RfScan(tail(stk), ptys, ctx);
  } else if (al_truthy(xat21Is(head(head(stk)), "quote"))) {
    return xat21RfScan(tail(stk), ptys, ctx);
  } else {
    const e = head(stk);
    const bad = (((al_truthy(xat21Is(head(e), "let")) ||
        al_truthy(xat21Is(head(e), "let*")) ||
        al_truthy(xat21Is(head(e), "par-let"))) &&
      pairp(tail(e)) &&
      al_truthy(xat21PlistP(head(tail(e))))) ? xat21BindsBad(head(tail(e)), ptys, ctx) : ((al_truthy(xat21Is(head(e), "lambda")) &&
      pairp(tail(e)) &&
      al_truthy(xat21PlistP(head(tail(e))))) ? xat21ParamsBad(head(tail(e)), ptys, ctx) : (((al_truthy(xat21Is(head(e), "mv-let")) || al_truthy(xat21Is(head(e), "bind"))) &&
      pairp(tail(e)) &&
      al_truthy(xat21PlistP(head(tail(e))))) ? xat21ParamsBad(head(tail(e)), ptys, ctx) : (((al_truthy(xat21Is(head(e), "match")) || al_truthy(xat21Is(head(e), "recv-match"))) &&
      (xat21Plen(e) >= 2n)) ? xat21ClausesBad(tail(tail(e)), ptys, ctx) : null))));
    if ((!(bad === null))) {
      return bad;
    } else {
      return xat21RfScan(xat21App(e, tail(stk)), ptys, ctx);
    }
  }
}

/** Reserved or refined binders in `match` / `recv-match` clause patterns. */
export function xat21ClausesBad(cs: unknown, ptys: unknown, ctx: string): unknown {
  if ((!pairp(cs))) {
    return null;
  } else if ((pairp(head(cs)) && al_truthy(xat21PlistP(head(cs))))) {
    const b = xat21PatBad(head(head(cs)), ptys, ctx);
    if ((!(b === null))) {
      return b;
    } else {
      return xat21ClausesBad(tail(cs), ptys, ctx);
    }
  } else {
    return xat21ClausesBad(tail(cs), ptys, ctx);
  }
}

/** Refused (reserved or `quote`) or refined binders in one `match` pattern. */
export function xat21PatBad(pat: unknown, ptys: unknown, ctx: string): unknown {
  if ((pairp(pat) &&
    al_truthy(xat21Is(head(pat), ":")) &&
    (xat21Plen(pat) === 3n) &&
    al_truthy(xat21NameP(nth(1n, pat))))) {
    const ty = nth(2n, pat);
    if (al_truthy(xat21PredBinderBadP(nth(1n, pat)))) {
      return xat21MsgPredBinder(nth(1n, pat));
    } else if ((al_truthy(xat21RefineShapeP(ty, ptys)) || (!(xat21NestedRefine(ty, ptys) === null)))) {
      return xat21MsgR1(ty, ctx);
    } else {
      return null;
    }
  } else if ((pairp(pat) && al_truthy(xat21Is(head(pat), "quote")))) {
    return null;
  } else if ((pairp(pat) && al_truthy(xat21NameP(head(pat))))) {
    return xat21PatListBad(tail(pat), ptys, ctx);
  } else if (pairp(pat)) {
    const a = xat21PatBad(head(pat), ptys, ctx);
    if ((!(a === null))) {
      return a;
    } else {
      return xat21PatBad(tail(pat), ptys, ctx);
    }
  } else if (al_truthy(xat21PredBinderBadP(pat))) {
    return xat21MsgPredBinder(pat);
  } else {
    return null;
  }
}

/** Scan sub-patterns of a compound `match` pattern. */
export function xat21PatListBad(ps: unknown, ptys: unknown, ctx: string): unknown {
  if ((!pairp(ps))) {
    return null;
  } else {
    const a = xat21PatBad(head(ps), ptys, ctx);
    if ((!(a === null))) {
      return a;
    } else {
      return xat21PatListBad(tail(ps), ptys, ctx);
    }
  }
}

/**
 * Refused (reserved or `quote`) or refined `let` / `let*` / `par-let` binders: the compiler refuses such a name
 * plain or typed.
 */
export function xat21BindsBad(bs: unknown, ptys: unknown, ctx: string): unknown {
  if ((!pairp(bs))) {
    return null;
  } else {
    const b = head(bs);
    const nm = ((pairp(b) && pairp(head(b))) ? head(head(b)) : (pairp(b) ? head(b) : b));
    const ty = ((pairp(b) && pairp(head(b)) && pairp(tail(head(b)))) ? head(tail(head(b))) : null);
    if (al_truthy(xat21PredBinderBadP(nm))) {
      return xat21MsgPredBinder(nm);
    } else if (((!(ty === null)) &&
      (al_truthy(xat21RefineShapeP(ty, ptys)) || (!(xat21NestedRefine(ty, ptys) === null))))) {
      return xat21MsgR1(ty, ctx);
    } else {
      return xat21BindsBad(tail(bs), ptys, ctx);
    }
  }
}

/**
 * Refused or refined lambda / `mv-let` / `bind` binders; a two-element `(quote T)` binder passes, as the compiler
 * reads it as a quoted type.
 */
export function xat21ParamsBad(ps: unknown, ptys: unknown, ctx: string): unknown {
  if ((!pairp(ps))) {
    return null;
  } else {
    const p = xat21Param(head(ps));
    if ((al_truthy(xat21PredBinderBadP(head(p))) && (!al_truthy(xat21QuoteFormP(head(ps)))))) {
      return xat21MsgPredBinder(head(p));
    } else if (((!(tail(p) === null)) &&
      (al_truthy(xat21RefineShapeP(tail(p), ptys)) || (!(xat21NestedRefine(tail(p), ptys) === null))))) {
      return xat21MsgR1(tail(p), ctx);
    } else {
      return xat21ParamsBad(tail(ps), ptys, ctx);
    }
  }
}

/** Names of a parameter list as a bound set. */
export function xat21ParamSet(ps: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return acc;
  } else {
    return xat21ParamSet(tail(ps), xat21EnvBindSet(acc, head(xat21Param(head(ps)))));
  }
}

/**
 * Rewrite a def-like form `(head name params [-> R] tail...)` (also trait signatures `(m params -> R ...)`, where
 * `off` is 1 instead of 2): parameters, return type, the compiler's `quote` declaration check and a body scan.
 */
export function xat21RfDef(f: unknown, off: bigint, ptys: unknown, rs0: unknown): unknown {
  const nm = nth(al_wrap((off - 1n)), f);
  const ctx = xat21Lc((pairp(nm) ? head(nm) : nm));
  const ps = nth(off, f);
  const rest = xat21Drop(f, al_wrap((off + 1n)));
  const rt = (
    (pairp(rest) && al_truthy(xat21Is(head(rest), "->")) && pairp(tail(rest)))
      ? head(tail(rest))
      : null
  );
  const rs = [
    al_at(rs0, 0n),
    al_at(rs0, 1n),
    (al_truthy(xat21PlistP(ps)) ? xat21ParamTypesMap(ps, new Map()) : null)
  ];
  const bound = xat21ParamSet(ps, new Map());
  if ((!al_truthy(xat21PlistP(ps)))) {
    return cons(true, cons(f, rs));
  } else {
    return xat21LetOk((pr(xat21RfParams(ps, ptys, bound, rs, ctx, null)))(
      rr(
        (
          (pairp(rest) && al_truthy(xat21Is(head(rest), "->")) && pairp(tail(rest)))
            ? xat21RfRet(head(tail(rest)), ptys, bound, xat21RsWith(tail(pr), "result", xat21Unrefine(rt)), ctx)
            : cons(true, cons(null, tail(pr)))
        )
      )
    ), (() => {
      const bad = (
        (al_truthy(xat21DeclQuoteListP(ps)) || al_truthy(xat21DeclQuoteP(rt)))
          ? xat21MsgDeclQuote(ctx)
          : xat21RfScan([rest], ptys, ctx)
      );
      const rest2 = (
        (pairp(rest) && al_truthy(xat21Is(head(rest), "->")) && pairp(tail(rest)))
          ? cons(sym("->"), cons(head(rr), tail(tail(rest))))
          : rest
      );
      if ((!(bad === null))) {
        return cons(null, bad);
      } else {
        return cons(true, cons(xat21App(xat21Take(f, off, null), cons(head(pr), rest2)), tail(rr)));
      }
    })());
  }
}

/** Rename the predicates of a refinement-shaped type in a declaration (aliases, fields), keeping its binder. */
export function xat21RfDeclTy(ty: unknown, ptys: unknown, rs: unknown, ctx: string): unknown {
  if ((!(al_truthy(xat21RefineShapeP(ty, ptys))))) {
    return cons(true, cons(ty, rs));
  } else if (al_truthy(xat21PredBinderBadP(head(tail(ty))))) {
    return cons(null, xat21MsgPredBinder(head(tail(ty))));
  } else {
    return xat21LetOk((r(xat21RpList(tail(tail(ty)), new Map(), rs, ctx, null)))(), cons(true, cons(cons(head(ty), cons(head(tail(ty)), head(r))), tail(r))));
  }
}

/** Rename field refinements of a struct field list or a data variant's fields. */
export function xat21RfFields(fs: unknown, ptys: unknown, rs: unknown, ctx: string, acc: unknown): unknown {
  if ((!pairp(fs))) {
    return cons(true, cons(xat21App(reverse(acc), fs), rs));
  } else if ((pairp(head(fs)) && (xat21Plen(head(fs)) === 2n))) {
    return xat21LetOk((r(xat21RfDeclTy(head(tail(head(fs))), ptys, rs, ctx)))(), xat21RfFields(tail(fs), ptys, tail(r), ctx, cons([head(head(fs)), head(r)], acc)));
  } else {
    return xat21RfFields(tail(fs), ptys, rs, ctx, cons(head(fs), acc));
  }
}

/** Rename field refinements of every data variant. */
export function xat21RfVariants(vs: unknown, ptys: unknown, rs: unknown, ctx: string, acc: unknown): unknown {
  if ((!pairp(vs))) {
    return cons(true, cons(xat21App(reverse(acc), vs), rs));
  } else if ((pairp(head(vs)) && al_truthy(xat21NameP(head(head(vs)))))) {
    return xat21LetOk((r(xat21RfFields(tail(head(vs)), ptys, rs, ctx, null)))(), xat21RfVariants(tail(vs), ptys, tail(r), ctx, cons(cons(head(head(vs)), head(r)), acc)));
  } else {
    return xat21RfVariants(tail(vs), ptys, rs, ctx, cons(head(vs), acc));
  }
}

/** Rewrite trait or impl items: defs, and (traits) method signatures. */
export function xat21RfItems(its: unknown, ptys: unknown, rs: unknown, sigOk: unknown, acc: unknown): unknown {
  if ((!pairp(its))) {
    return cons(true, cons(xat21App(reverse(acc), its), rs));
  } else if ((pairp(head(its)) && al_truthy(xat21DefHeadP(head(head(its)))) && (xat21Plen(head(its)) >= 3n))) {
    return xat21LetOk((r(xat21RfDef(head(its), 2n, ptys, rs)))(), xat21RfItems(tail(its), ptys, tail(r), sigOk, cons(head(r), acc)));
  } else if ((al_truthy(sigOk) &&
    pairp(head(its)) &&
    al_truthy(xat21NameP(head(head(its)))) &&
    pairp(tail(head(its))) &&
    al_truthy(xat21PlistP(head(tail(head(its))))) &&
    (!(al_truthy(stringEqAt(xat21Lc(head(head(its))), 0n, ":")))))) {
    return xat21LetOk((r(xat21RfDef(head(its), 1n, ptys, rs)))(), xat21RfItems(tail(its), ptys, tail(r), sigOk, cons(head(r), acc)));
  } else {
    return xat21RfItems(tail(its), ptys, rs, sigOk, cons(head(its), acc));
  }
}

/** Rewrite one top-level or module form. */
export function xat21RfForm(f: unknown, ptys: unknown, rs: unknown): unknown {
  if ((!(pairp(f) && al_truthy(xat21PlistP(f)) && al_truthy(xat21NameP(head(f))) && pairp(tail(f))))) {
    return cons(true, cons(f, rs));
  } else if (al_truthy(xat21Is(head(f), "module"))) {
    return xat21LetOk((r(xat21RfForms(tail(tail(f)), ptys, rs, null)))(), cons(true, cons(cons(head(f), cons(head(tail(f)), head(r))), tail(r))));
  } else if ((al_truthy(xat21DefHeadP(head(f))) && (xat21Plen(f) >= 3n))) {
    return xat21RfDef(f, 2n, ptys, rs);
  } else if (al_truthy(xat21Is(head(f), "trait"))) {
    return xat21LetOk((r(xat21RfItems(tail(tail(f)), ptys, rs, true, null)))(), cons(true, cons(cons(head(f), cons(head(tail(f)), head(r))), tail(r))));
  } else if (al_truthy(xat21Is(head(f), "impl"))) {
    return xat21LetOk((r(xat21RfItems(tail(f), ptys, rs, null, null)))(), cons(true, cons(cons(head(f), head(r)), tail(r))));
  } else if ((al_truthy(xat21Is(head(f), "type")) && (xat21Plen(f) === 3n))) {
    return xat21LetOk((r(xat21RfDeclTy(nth(2n, f), ptys, rs, ("type " + xat21Lc((pairp(nth(1n, f)) ? head(nth(1n, f)) : nth(1n, f)))))))(), cons(true, cons([head(f), nth(1n, f), head(r)], tail(r))));
  } else if ((al_truthy(xat21Is(head(f), "struct")) || al_truthy(xat21Is(head(f), "defstruct")))) {
    return xat21LetOk((r(xat21RfFields(tail(tail(f)), ptys, rs, "struct", null)))(), cons(true, cons(cons(head(f), cons(head(tail(f)), head(r))), tail(r))));
  } else if (al_truthy(xat21Is(head(f), "data"))) {
    return xat21LetOk((r(xat21RfVariants(tail(tail(f)), ptys, rs, "data", null)))(), cons(true, cons(cons(head(f), cons(head(tail(f)), head(r))), tail(r))));
  } else {
    const bad = xat21RfScan([f], ptys, "top-level");
    if ((bad === null)) {
      return cons(true, cons(f, rs));
    } else {
      return cons(null, bad);
    }
  }
}

/** Rewrite a form list. */
export function xat21RfForms(fs: unknown, ptys: unknown, rs: unknown, acc: unknown): unknown {
  if ((!pairp(fs))) {
    return cons(true, cons(reverse(acc), rs));
  } else {
    return xat21LetOk((r(xat21RfForm(head(fs), ptys, rs)))(), xat21RfForms(tail(fs), ptys, tail(r), cons(head(r), acc)));
  }
}

/** Refinement front end over a raw program (modules included): `(cons t forms)` or `(cons nil diagnostic)`. */
export function xat21RefineDesugar(forms: unknown): unknown {
  return xat21LetOk((r(xat21RfForms(forms, xat21ParamTypes(forms, new Map()), [xat21Syms(forms), 0n, null], null)))(), cons(true, head(r)));
}

/** `alien-verify` entry for Sections 5.4 and 5.5. */
export function xanT21RefineDesugar(forms: unknown): unknown {
  return xat21RefineDesugar(forms);
}

/** `alien-verify` delegation target of the binder-only free-name checks (Section 5.5 rule 1). */
export function xanT21PredFree(preds: unknown, binder: unknown): unknown {
  return xat21PredFreeBad(preds, [binder]);
}

/**
 * True when a lambda argument is a parameter whose own declared type is exactly the lambda parameter's type, so
 * the parameter guard already established the kind test.
 */
export function xat21GuardedP(a: unknown, ty: unknown, pts: unknown): boolean {
  return (
    al_truthy(xat21NameP(a))
      ? (
        (!(pts === null))
          ? (
            pts.has(xat21Lc(a))
              ? (al_truthy(xat21NameP(ty)) ? al_equal((pts.get(xat21Lc(a)) ?? null), xat21Lc(ty)) : null)
              : null
          )
          : null
      )
      : null
  );
}

/** Parameter type map of a parameter list, for `xat21-guarded-p` (a return predicate adds `result` separately). */
export function xat21ParamTypesMap(ps: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return acc;
  } else {
    const p = xat21Param(head(ps));
    return xat21ParamTypesMap(tail(ps), (
      (al_truthy(xat21NameP(head(p))) && al_truthy(xat21NameP(tail(p))))
        ? mapPut(acc, xat21Lc(head(p)), xat21Lc(tail(p)))
        : acc
    ));
  }
}

/** Closed-world dyn and refinement programs that must verify: `(vec name source)`. */
export function xat21StGood(): unknown {
  return [
    [
      "t21_d4_variance_ok",
      "(trait (Source s !e) (read-key ((x s) (k str)) -> i64 !e)) (struct Mem (v i64)) (struct Disk (v i64)) (impl (Source Mem) (def read-key ((x Mem) (k str)) -> i64 1)) (impl (Source Disk !fs) (def read-key ((x Disk) (k str)) -> i64 !fs (progn (read-file k) 0))) (def run ((d (dyn Source))) -> i64 (ensures (>= result 1)) (read-key d \"k\")) (def io-shell ((d Disk)) -> i64 !fs (progn (read-key (pack-dyn (Source !fs) d) \"k\") 0)) (def main () -> i64 (run (pack-dyn Source (make-Mem 1))))"
    ],
    [
      "t21_eff_refined_ret",
      "(trait (Source s !e) (read-key ((x s)) -> i64 !e)) (struct Mem (v i64)) (impl (Source Mem) (def read-key ((x Mem)) -> i64 2)) (def run ((d (dyn Source))) -> (i64 (>= result 1)) (read-key d)) (def main () -> i64 (run (pack-dyn Source (make-Mem 1))))"
    ],
    [
      "t21_pos_assoc",
      "(trait (Seq c) (:type Elem) (first ((x c)) -> (Elem c))) (struct Nums (n i64)) (struct Ones (n i64)) (impl (Seq Nums) (:type Elem i64) (def first ((x Nums)) -> i64 5)) (impl (Seq Ones) (:type Elem i64) (def first ((x Ones)) -> i64 1)) (def head2 ((d (dyn (Seq (= (Elem) i64))))) -> (i64 (>= result 1)) (first d)) (def main () -> i64 (+ (head2 (pack-dyn (Seq (= (Elem) i64)) (make-Nums 4))) (head2 (pack-dyn (Seq (= (Elem) i64)) (make-Ones 4)))))"
    ],
    [
      "t21_dyn_closed_ok",
      "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (>= result 1)) (get-val d)) (def main () -> i64 (+ (run (pack-dyn Get (make-One 3))) (run (pack-dyn Get (make-Two 0)))))"
    ],
    [
      "t21_pos_dead_pack",
      "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def main () -> i64 (run (pack-dyn Get (make-One 3))))"
    ],
    [
      "t21_pos_default",
      "(trait (Greet s) (who ((x s)) -> i64) (def hello ((x s)) -> i64 (if (> (who x) 1) 12 11))) (struct P (n i64)) (struct Q (n i64)) (impl (Greet P) (def who ((x P)) -> i64 1)) (impl (Greet Q) (def who ((x Q)) -> i64 2) (def hello ((x Q)) -> i64 30)) (def hi ((g (dyn Greet))) -> (i64 (>= result 11)) (hello g)) (def main () -> i64 (hi (pack-dyn Greet (make-Q 1)))) (def dead () -> i64 (hi (pack-dyn Greet (make-P 1))))"
    ],
    [
      "t21_pos_generic_pack",
      "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def (wrap a :where (Get a)) ((x a)) -> (dyn Get) (pack-dyn Get x)) (def run ((d (dyn Get))) -> (i64 (>= result 1)) (get-val d)) (def main () -> i64 (run (wrap (make-One 3))))"
    ],
    [
      "t21_pos_module",
      "(module a (export Get get-val Pt make-Pt) (trait (Get s) (get-val ((x s)) -> i64)) (struct Pt (v i64)) (impl (Get Pt) (def get-val ((x Pt)) -> i64 1))) (module b (export Pt make-Pt) (import a :as aa) (struct Pt (v i64)) (impl (aa/Get Pt) (def get-val ((x Pt)) -> i64 2))) (import a) (import b :as bb) (def run ((d (dyn a/Get))) -> (i64 (>= result 1)) (a/get-val d)) (def main () -> i64 (+ (run (pack-dyn a/Get (a/make-Pt 1))) (run (pack-dyn a/Get (bb/make-Pt 1)))))"
    ],
    [
      "t21_pos_offset",
      "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 (if (> (One-v x) 0) 1 0))) (impl (Get Two) (def get-val ((x Two)) -> i64 (if (> (Two-v x) 0) 1 0))) (def run ((d (dyn Get))) -> (i64 (>= result 0)) (get-val d)) (def main () -> (list i64) (list (run (pack-dyn Get (make-One 3))) (run (pack-dyn Get (make-Two 0)))))"
    ],
    [
      "t21_pos_super",
      "(trait (Named s) (nm ((x s)) -> i64)) (trait (Shape s) :super (Named s) (area ((x s)) -> i64)) (struct Sq (w i64)) (struct Ci (r i64)) (impl (Named Sq) (def nm ((x Sq)) -> i64 1)) (impl (Named Ci) (def nm ((x Ci)) -> i64 2)) (impl (Shape Sq) (def area ((x Sq)) -> i64 4)) (impl (Shape Ci) (def area ((x Ci)) -> i64 3)) (def show ((d (dyn Shape))) -> (i64 (>= result 4)) (+ (nm d) (area d))) (def main () -> i64 (+ (show (pack-dyn Shape (make-Sq 4))) (show (pack-dyn Shape (make-Ci 1)))))"
    ],
    [
      "t21_rf_pos_beta_let_arg",
      "(def f ((x i64 (funcall (lambda (q) (> q 0)) (let ((y x)) (+ y 1))))) -> (i64 (>= result 0)) x)"
    ],
    [
      "t21_rf_pos_capture",
      "(type Small (i64 x (let ((y 5)) (< x y)))) (def f ((y Small)) -> (i64 (< result 5)) y)"
    ],
    [
      "t21_rf_pos_inline",
      "(def half ((x (i64 p (and (> p 0) (< p 1000))))) -> (i64 r (>= r 0)) (/ x 2))"
    ],
    ["t21_rf_pos_lambda", "(def g ((x i64 (funcall (lambda (q) (> q 0)) x))) -> (i64 (> result 0)) x)"],
    [
      "t21_rf_pos_lambda_typed",
      "(def g ((x i64 (funcall (lambda ((q i64)) (> q 0)) x))) -> (i64 (> result 0)) x)"
    ],
    [
      "t21_rf_pos_let_alias",
      "(type Pos (i64 x (let ((y (- x 1))) (>= y 0)))) (def f ((a Pos)) -> (i64 (> result 0)) a)"
    ],
    [
      "t21_rf_pos_mod_param_type",
      "(module m (export MyPair make-MyPair MyPair-a) (struct (MyPair a b) (a a) (b b))) (import m) (struct Foo (v i64)) (def f ((p (m/MyPair Foo (list i64)))) -> (i64 (>= result 0)) 1)"
    ],
    [
      "t21_rf_pos_params",
      "(def sub2 ((a (i64 q (and (> q 0) (< q 1000)))) (b (i64 p (and (< p a) (> p 0))))) -> (i64 r (> r 0)) (- a b))"
    ],
    [
      "t21_pos_cross_dyn",
      "(trait (Get a) (get-val ((x a)) -> i64 (ensures (>= result 1)))) (trait (Use a) (use-it ((x a) (g (dyn Get))) -> i64 (ensures (>= result 1)))) (struct One (v i64)) (struct U1 (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Use U1) (def use-it ((x U1) (g (dyn Get))) -> i64 (get-val g))) (def run ((u (dyn Use)) (g (dyn Get))) -> (i64 (>= result 1)) (use-it u g)) (def main () -> i64 (run (pack-dyn Use (make-U1 0)) (pack-dyn Get (make-One 1))))"
    ],
    [
      "t21_pos_match_ctor_pack",
      "(trait (Get a) (get-val ((x a)) -> i64)) (data Opt (Non) (Som (v i64))) (impl (Get Opt) (def get-val ((x Opt)) -> i64 (match x ((Som v) 1) (Non 0)))) (def run ((d (dyn Get))) -> (i64 (>= result 0)) (get-val d)) (def f ((o Opt)) -> i64 (match o ((Som v) (run (pack-dyn Get (Som 1)))) (Non 0))) (def main () -> i64 (f (Som 1)))"
    ],
    [
      "t21_rf_pos_callhead_let",
      "(def f ((x (i64 let (let ((y let)) (> y 0))))) -> (i64 (> result 0)) x)"
    ],
    ["t21_rf_pos_callhead_if", "(def f ((x (i64 if (if (> if 0) t nil)))) -> (i64 (> result 0)) x)"],
    [
      "t21_rf_pos_quote_param",
      "(def f ((quote i64)) -> (i64 (> result 0)) (requires (> quote 0)) quote)"
    ],
    ["t21_rf_pos_quote_param_inline", "(def f ((quote (i64 v (> v 0)))) -> (i64 (> result 0)) quote)"]
  ];
}

/**
 * Kernel negatives `(vec name source spec witness)`: the false contract must be refuted at theorem `spec`; a
 * non-nil `witness` is a Lean proposition (the claim's negation on a concrete packed value) proved by `decide`.
 */
export function xat21StRefuted(): unknown {
  return [
    [
      "t21_neg_alias_pred_pack",
      "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (type Sneaky (i64 x (> (run (pack-dyn Get (make-Two 0))) x))) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
      "run_spec",
      "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)"
    ],
    [
      "t21_neg_assoc_palias",
      "(type (Id a) a) (trait (Seq c) (:type Elem) (first ((x c)) -> (Elem c))) (struct One (v i64)) (struct Two (v i64)) (impl (Seq One) (:type Elem i64) (def first ((x One)) -> i64 1)) (impl (Seq Two) (:type Elem (Id i64)) (def first ((x Two)) -> (Id i64) 2)) (def run ((d (dyn (Seq (= (Elem) i64))))) -> (i64 (= result 1)) (first d)) (def main () -> i64 (+ (run (pack-dyn (Seq (= (Elem) i64)) (make-One 0))) (run (pack-dyn (Seq (= (Elem) i64)) (make-Two 0)))))",
      "run_spec",
      null
    ],
    [
      "t21_neg_dyn_const",
      "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def main () -> i64 (+ (run (pack-dyn Get (make-One 3))) (run (pack-dyn Get (make-Two 0)))))",
      "run_spec",
      "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)"
    ],
    [
      "t21_neg_eff_refined_ret",
      "(trait (Source s !e) (read-key ((x s)) -> i64 !e)) (struct Mem (v i64)) (impl (Source Mem) (def read-key ((x Mem)) -> i64 2)) (def run ((d (dyn Source))) -> (i64 (>= result 3)) (read-key d)) (def main () -> i64 (run (pack-dyn Source (make-Mem 1))))",
      "run_spec",
      "¬ (run_typed (XaDynSource.__xa_dync_source__mem (Mem.mk 1)) ≥ 3)"
    ],
    [
      "t21_neg_dyn_dead_pack",
      "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def dead () -> i64 (run (pack-dyn Get (make-Two 0)))) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
      "run_spec",
      "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)"
    ],
    [
      "t21_neg_default",
      "(trait (Greet s) (who ((x s)) -> i64) (def hello ((x s)) -> i64 (if (> (who x) 1) 12 11))) (struct P (n i64)) (struct Q (n i64)) (impl (Greet P) (def who ((x P)) -> i64 1)) (impl (Greet Q) (def who ((x Q)) -> i64 2) (def hello ((x Q)) -> i64 30)) (def hi ((g (dyn Greet))) -> (i64 (<= result 20)) (hello g)) (def main () -> i64 (hi (pack-dyn Greet (make-Q 1)))) (def dead () -> i64 (hi (pack-dyn Greet (make-P 1))))",
      "hi_spec",
      "¬ (hi_typed (XaDynGreet.__xa_dync_greet__q (Q.mk 1)) ≤ 20)"
    ],
    [
      "t21_neg_dyn_default_method_pack",
      "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (trait (Mk a) (mk ((x a)) -> i64) (def mk2 ((x a)) -> i64 (get-val (pack-dyn Get (make-Two 0))))) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (impl (Mk One) (def mk ((x One)) -> i64 0)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
      "run_spec",
      "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)"
    ],
    [
      "t21_neg_dyn_generic_pack",
      "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def (wrap a :where (Get a)) ((x a)) -> (dyn Get) (pack-dyn Get x)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def main () -> i64 (run (wrap (make-One 3))))",
      "run_spec",
      "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)"
    ],
    [
      "t21_neg_dyn_impl_body_pack",
      "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (trait (Mk a) (mk ((x a)) -> i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (impl (Mk One) (def mk ((x One)) -> i64 (get-val (pack-dyn Get (make-Two 0))))) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
      "run_spec",
      "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)"
    ],
    [
      "t21_neg_module",
      "(module a (export Get get-val Pt make-Pt) (trait (Get s) (get-val ((x s)) -> i64)) (struct Pt (v i64)) (impl (Get Pt) (def get-val ((x Pt)) -> i64 1))) (module b (export Pt make-Pt) (import a :as aa) (struct Pt (v i64)) (impl (aa/Get Pt) (def get-val ((x Pt)) -> i64 2))) (import a) (import b :as bb) (def run ((d (dyn a/Get))) -> (i64 (= result 1)) (a/get-val d)) (def main () -> i64 (+ (run (pack-dyn a/Get (a/make-Pt 1))) (run (pack-dyn a/Get (bb/make-Pt 1)))))",
      "run_spec",
      null
    ],
    [
      "t21_neg_dyn_offset",
      "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 (if (> (One-v x) 0) 1 0))) (impl (Get Two) (def get-val ((x Two)) -> i64 (if (> (Two-v x) 0) 1 -1))) (def run ((d (dyn Get))) -> (i64 (>= result 0)) (get-val d)) (def main () -> (list i64) (list (run (pack-dyn Get (make-One 3))) (run (pack-dyn Get (make-Two 0)))))",
      "run_spec",
      "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) ≥ 0)"
    ],
    [
      "t21_neg_shadow_lambda",
      "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def hide ((x One)) -> i64 !io (funcall (lambda ((x Two)) -> i64 (run (pack-dyn Get x))) (make-Two 0))) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
      "run_spec",
      "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)"
    ],
    [
      "t21_neg_dyn_shadow_let",
      "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def hide ((x One)) -> i64 (let ((x (make-Two 0))) (run (pack-dyn Get x)))) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
      "run_spec",
      "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)"
    ],
    [
      "t21_neg_shadow_letstar",
      "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def hide ((y i64)) -> i64 (let* ((x (make-One 1)) (x (make-Two 1))) (run (pack-dyn Get x)))) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
      "run_spec",
      "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)"
    ],
    [
      "t21_neg_super",
      "(trait (Named s) (nm ((x s)) -> i64)) (trait (Shape s) :super (Named s) (area ((x s)) -> i64)) (struct Sq (w i64)) (struct Ci (r i64)) (impl (Named Sq) (def nm ((x Sq)) -> i64 1)) (impl (Named Ci) (def nm ((x Ci)) -> i64 2)) (impl (Shape Sq) (def area ((x Sq)) -> i64 4)) (impl (Shape Ci) (def area ((x Ci)) -> i64 3)) (def show ((d (dyn Shape))) -> (i64 (= result 6)) (+ (nm d) (area d))) (def main () -> i64 (+ (show (pack-dyn Shape (make-Sq 4))) (show (pack-dyn Shape (make-Ci 1)))))",
      "show_v_spec",
      "¬ (show_v_typed (XaDynShape.__xa_dync_shape__sq (Sq.mk 4)) = 6)"
    ],
    [
      "t21_neg_dyn_two_values",
      "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d1 (dyn Get)) (d2 (dyn Get))) -> (i64 (= result 0)) (- (get-val d1) (get-val d2))) (def main () -> i64 (run (pack-dyn Get (make-One 3)) (pack-dyn Get (make-Two 0))))",
      "run_spec",
      "¬ (run_typed (XaDynGet.__xa_dync_get__one (One.mk 0)) (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 0)"
    ],
    [
      "t21_neg_refine_capture",
      "(type Small (i64 x (let ((y 5)) (< x y)))) (def f ((y Small)) -> (i64 (> result 100)) y)",
      "f_spec",
      "¬ (f_typed 0 (by decide) > 100)"
    ],
    [
      "t21_rf_neg_inline",
      "(def half ((x (i64 p (and (> p 0) (< p 1000))))) -> (i64 r (>= r 10)) (/ x 2))",
      "half_spec",
      "¬ (half_typed 1 (by decide) ≥ 10)"
    ],
    [
      "t21_rf_neg_lambda",
      "(def g ((x i64 (funcall (lambda (q) (> q 0)) x))) -> (i64 (> result 1)) x)",
      "g_spec",
      "¬ (g_typed 1 (by decide) > 1)"
    ],
    [
      "t21_rf_neg_lambda_typed",
      "(def g ((x i64 (funcall (lambda ((q i64)) (> q 0)) x))) -> (i64 (> result 1)) x)",
      "g_spec",
      "¬ (g_typed 1 (by decide) > 1)"
    ],
    [
      "t21_rf_neg_let_alias",
      "(type Pos (i64 x (let ((y (- x 1))) (>= y 0)))) (def f ((a Pos)) -> (i64 (> result 1)) a)",
      "f_spec",
      "¬ (f_typed 1 (by decide) > 1)"
    ],
    [
      "t21_neg_default_self_dyn",
      "(trait (Get a) (get-val ((x a)) -> i64) (def as-dyn ((x a)) -> (dyn Get) (pack-dyn Get x))) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def main () -> i64 (run (as-dyn (make-One 1))))",
      "run_spec",
      "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)"
    ],
    [
      "t21_neg_bind_typed_shadow",
      "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (def f ((a One)) -> i64 (bind ((a Two) (n i64)) (values (make-Two 0) 0) (run (pack-dyn Get a)))) (def main () -> i64 (+ (run (pack-dyn Get (make-One 1))) (f (make-One 1))))",
      "run_spec",
      "¬ (run_typed (XaDynGet.__xa_dync_get__two (Two.mk 0)) = 1)"
    ]
  ];
}

/** Fail-closed programs `(vec name source expected-substring)` (D1 to D9, R1 to R3, reserved binders, free names). */
export function xat21StBad(): unknown {
  return [
    [
      "t21_d1_match_shadow",
      "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (= result 1)) (get-val d)) (data Opt (Non) (Som (v Two))) (def hide ((o Opt) (x One)) -> i64 (match o ((Som x) (run (pack-dyn Get x))) (_ 0))) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
      "cannot determine the concrete type"
    ],
    [
      "t21_d1_untyped",
      "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def mk (x) (pack-dyn Get x)) (def run ((d (dyn Get))) -> (i64 (>= result 1)) (get-val d)) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
      "Unmodelled dyn pack site: cannot determine the concrete type packed at (pack-dyn get ...) in defun mk"
    ],
    [
      "t21_d2_generic_struct",
      "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (struct (Bx a) (v a)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (impl (a :where (Get a)) (Get (Bx a)) (def get-val ((x (Bx a))) -> i64 (get-val (Bx-v x)))) (def (mk a :where (Get a)) ((x a)) -> (dyn Get) (pack-dyn Get (make-Bx x))) (def run ((d (dyn Get))) -> (i64 (>= result 1)) (get-val d)) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
      "leaves type parameter a unresolved within the instance budget"
    ],
    [
      "t21_d2_pimpl_tparam",
      "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (struct (Bx a) (v a)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (impl (a :where (Get a)) (Get (Bx a)) (def get-val ((x (Bx a))) -> i64 (get-val (Bx-v x)))) (def (wrap a :where (Get a)) ((x a)) -> (dyn Get) (pack-dyn Get x)) (def run ((d (dyn Get))) -> (i64 (>= result 1)) (get-val d)) (def main () -> i64 (run (wrap (make-One 3))))",
      "leaves type parameter a unresolved within the instance budget"
    ],
    [
      "t21_d3_nopack",
      "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (>= result 1)) (get-val d))",
      "Unmodelled dyn value: (dyn get) has no pack site in the verified program (needed by defun run)"
    ],
    [
      "t21_d4_impure",
      "(trait (Source s !e) (read-key ((x s) (k str)) -> i64 !e)) (struct Mem (v i64)) (struct Disk (v i64)) (impl (Source Mem) (def read-key ((x Mem) (k str)) -> i64 1)) (impl (Source Disk !fs) (def read-key ((x Disk) (k str)) -> i64 !fs (progn (read-file k) 0))) (def run ((d (dyn (Source !fs)))) -> i64 !fs (read-key d \"k\")) (def pure-run ((d (dyn (Source !fs)))) -> (i64 (>= result 0)) 0) (def main () -> i64 !fs (+ (run (pack-dyn (Source !fs) (make-Disk 1))) (run (pack-dyn (Source !fs) (make-Mem 1)))))",
      "Unmodelled dyn value: (dyn source) packs disk, whose method read-key is impure"
    ],
    [
      "t21_d4_nested_effect_list",
      "(trait (Tag s) (tag ((x s)) -> i64)) (trait (Source s !e) :super (Tag s) (read-key ((x s) (k str)) -> i64 !e)) (struct Mem (v i64)) (struct Disk (v i64)) (impl (Tag Mem) (def tag ((x Mem)) -> i64 1)) (impl (Tag Disk) (def tag ((x Disk)) -> i64 2)) (impl (Source Mem) (def read-key ((x Mem) (k str)) -> i64 1)) (impl (Source Disk !fs) (def read-key ((x Disk) (k str)) -> i64 !fs (progn (read-file k) 2))) (def run ((d (dyn (Source ((!fs)))))) -> (i64 (= result 1)) (tag d)) (def main () -> i64 !io (+ (run (pack-dyn (Source ((!fs))) (make-Mem 1))) (run (pack-dyn (Source ((!fs))) (make-Disk 1)))))",
      "Unmodelled dyn value: (dyn source) packs disk, whose method read-key is impure"
    ],
    [
      "t21_d5_any_field",
      "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (struct ABox (f any)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get ABox) (def get-val ((x ABox)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (>= result 1)) (get-val d)) (def main () -> i64 (+ (run (pack-dyn Get (make-One 3))) (run (pack-dyn Get (make-ABox 1)))))",
      "which contains a any value"
    ],
    [
      "t21_d5_fn_field",
      "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (struct FBox (f (fn (i64) i64))) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get FBox) (def get-val ((x FBox)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (>= result 1)) (get-val d)) (def main () -> i64 (+ (run (pack-dyn Get (make-One 3))) (run (pack-dyn Get (make-FBox (lambda ((v i64)) -> i64 v))))))",
      "Unmodelled dyn value: (dyn get) packs fbox, which contains a fn value"
    ],
    [
      "t21_d6_exported",
      "(module a (export Get get-val Pt make-Pt) (trait (Get s) (get-val ((x s)) -> i64)) (struct Pt (v i64)) (impl (Get Pt) (def get-val ((x Pt)) -> i64 1))) (import a) (def run ((d (dyn a/Get))) -> (i64 (>= result 1)) (a/get-val d)) (def lib-use () -> i64 (run (pack-dyn a/Get (a/make-Pt 1))))",
      "is exported and the verified input is not a whole program, so its pack sites are not closed"
    ],
    [
      "t21_d7_meta",
      "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (__xa_impl_meta \"other_unit\" get three) (def run ((d (dyn Get))) -> (i64 (>= result 1)) (get-val d)) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
      "Unmodelled dyn value: (dyn get) may be packed by precompiled unit"
    ],
    [
      "t21_d8_rec",
      "(trait (Get a) (get-val ((x a) (n i64)) -> i64)) (struct One (v i64)) (def walk ((n i64)) -> i64 (if (<= n 0) 0 (get-val (pack-dyn Get (make-One 1)) (- n 1)))) (impl (Get One) (def get-val ((x One) (n i64)) -> i64 (walk n))) (def run ((d (dyn Get))) -> (i64 (>= result 0)) (get-val d 3)) (def main () -> i64 (run (pack-dyn Get (make-One 3))))",
      "Unmodelled dyn recursion: walk reaches itself through (dyn get) with no termination measure"
    ],
    [
      "t21_d9_budget",
      "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (def run ((d (dyn Get))) -> (i64 (>= result 0)) (+ (get-val d) (get-val d) (get-val d) (get-val d) (get-val d) (get-val d) (get-val d) (get-val d) (get-val d))) (def main () -> i64 (+ (run (pack-dyn Get (make-One 3))) (run (pack-dyn Get (make-Two 3)))))",
      "exceeds the closed-world budget (512 cases)"
    ],
    [
      "t21_thread_bad_pack_dyn",
      "(def f ((x i64)) -> i64 (ensures (= result x)) (->> x (pack-dyn Foo)))",
      "Invalid ->> step:"
    ],
    [
      "t21_thread_bad_if_some",
      "(def f ((x (? i64))) -> i64 (->> x (if-some (v 1) v)))",
      "Invalid ->> step:"
    ],
    [
      "t21_law_dyn",
      "(trait (Get a) (get-val ((x a)) -> i64)) (struct One (v i64)) (struct Two (v i64)) (impl (Get One) (def get-val ((x One)) -> i64 1)) (impl (Get Two) (def get-val ((x Two)) -> i64 2)) (law lget ((d (dyn Get))) (get-val d) (get-val d)) (def bad ((d (dyn Get))) -> i64 0) (def main () -> i64 (bad (pack-dyn Get (make-One 3))))",
      "(dyn get) in law lget"
    ],
    ["t21_rf_free", "(def f ((x (i64 p (> p z)))) -> i64 x)", "uses the free name 'z'"],
    [
      "t21_rf_r1_container",
      "(def f ((xs (list (i64 p (> p 0))))) -> i64 0)",
      "Unmodelled refinement: inline refinement type"
    ],
    [
      "t21_rf_r1_let",
      "(def f ((x i64)) -> i64 (let (((y (i64 p (> p 0))) x)) y))",
      "Unmodelled refinement: inline refinement type"
    ],
    [
      "t21_rf_r2",
      "(def f ((x i64 (let ((g (lambda (q) q))) (> x 0)))) -> i64 x)",
      "a lambda is supported only as (funcall (lambda ...) args)"
    ],
    [
      "t21_rf_r3",
      "(def f ((x i64 (let ((y 1)) (setq y 2) (> x y)))) -> i64 x)",
      "setq is not a pure modelled operation"
    ],
    [
      "t21_rf_r3_if_some",
      "(def f ((o (? i64)) (x (i64 b (if-some (x o) (< b x) t)))) -> (i64 (= result 0)) (if (null o) 0 1))",
      "if-some is not a pure modelled operation"
    ],
    [
      "t21_rf_r3_when_some_let",
      "(def g ((o (? i64)) (x i64 (let ((y 100)) (or (null o) (when-some (y o) (< x y)))))) -> (i64 (< result 100)) (if (null o) 0 x))",
      "when-some is not a pure modelled operation"
    ],
    [
      "t21_rf_r3_if_match",
      "(data Opt (Som (v i64)) (Non)) (def f ((o Opt) (x (i64 b (if-match (Som x) o (< b x) t)))) -> (i64 (= result 0)) (match o ((Som v) 1) (_ 0)))",
      "if-match is not a pure modelled operation"
    ],
    [
      "t21_rf_reserved",
      "(def f ((x i64)) -> i64 (let ((__xa_q x)) __xa_q))",
      "Invalid binder __xa_q: the __xa_ prefix is reserved"
    ],
    [
      "t21_rf_reserved_inline",
      "(def f ((x (i64 __xa_p (> __xa_p 0)))) -> i64 x)",
      "Invalid binder __xa_p: the __xa_ prefix is reserved"
    ],
    [
      "t21_rf_reserved_type",
      "(type Bad (i64 __xa_v (> __xa_v 0))) (def f ((x Bad)) -> i64 x)",
      "Invalid binder __xa_v: the __xa_ prefix is reserved"
    ],
    [
      "t21_rf_reserved_match",
      "(data Opt (Non) (Som (v i64))) (def f ((o Opt)) -> i64 (match o ((Som __xa_v) __xa_v) (_ 0)))",
      "Invalid binder __xa_v: the __xa_ prefix is reserved"
    ],
    [
      "t21_rf_dup_let",
      "(def f ((x i64 (let ((y x) (y 5)) (> y 0)))) -> i64 x)",
      "Duplicate binding y in let"
    ],
    [
      "t21_rf_dup_lambda",
      "(def f ((x i64 (funcall (lambda (q q) (> q 0)) x 5))) -> i64 x)",
      "Duplicate parameter q in lambda"
    ],
    [
      "t21_rf_free_cond",
      "(def f ((x (i64 p (cond (z (> p 0)) (t (> p 1)))))) -> i64 x)",
      "uses the free name 'z'"
    ],
    [
      "t21_rf_quote_binder",
      "(def f ((x (i64 quote (> quote 0)))) -> (i64 (> result 0)) x)",
      "Invalid binder quote: the compiler cannot bind the name of the quote form"
    ],
    [
      "t21_rf_quote_let",
      "(def f ((x (i64 p (let ((QUOTE (> p 0))) quote)))) -> (i64 (> result 0)) x)",
      "Invalid binder quote: the compiler cannot bind the name of the quote form"
    ],
    [
      "t21_rf_quote_ret",
      "(def f ((x i64)) -> (i64 quote (> quote 0)) (if (> x 0) x 1))",
      "Invalid binder quote: the compiler cannot bind the name of the quote form"
    ],
    [
      "t21_rf_quote_lambda",
      "(def f ((x (i64 p (funcall (lambda (quote) (> quote 0)) p)))) -> (i64 (> result 0)) x)",
      "Invalid binder quote: the compiler cannot bind the name of the quote form"
    ],
    xat21StQbind("t21_rf_quote_requires_let", "(def f ((x i64)) -> (i64 (> result 0)) (requires (let ((quote (> x 0))) quote)) x)"),
    xat21StQbind("t21_rf_quote_requires_let_uc", "(def f ((x i64)) -> (i64 (> result 0)) (requires (let ((QUOTE (> x 0))) quote)) x)"),
    xat21StQbind("t21_rf_quote_ensures_let", "(def f ((x i64)) -> i64 (ensures (let ((quote (> result 0))) quote)) (if (> x 0) x 1))"),
    xat21StQbind("t21_rf_quote_ensures_letstar", "(def f ((x i64)) -> i64 (ensures (let* ((a (> result 0)) (quote a)) quote)) (if (> x 0) x 1))"),
    xat21StQbind("t21_rf_quote_decreases_let", "(def f ((n i64)) -> i64 (requires (>= n 0)) (decreases (let ((quote n)) quote)) (if (= n 0) 0 (f (- n 1))))"),
    xat21StQbind("t21_rf_quote_body_let", "(def f ((x i64)) -> (i64 (> result 0)) (let ((quote 1)) (if (> x 0) x quote)))"),
    xat21StQbind("t21_rf_quote_body_letstar", "(def f ((x i64)) -> (i64 (> result 0)) (let* ((quote 1)) (if (> x 0) x quote)))"),
    xat21StQbind("t21_rf_quote_body_parlet", "(def f ((x i64)) -> (i64 (> result 0)) (par-let ((quote 1)) (if (> x 0) x quote)))"),
    xat21StQbind("t21_rf_quote_body_typed_let", "(def f ((x i64)) -> (i64 (> result 0)) (let (((quote i64) 1)) (if (> x 0) x quote)))"),
    xat21StQbind("t21_rf_quote_param_binder", "(def f ((quote i64 (> quote 0))) -> (i64 (> result 0)) quote)"),
    xat21StQbind("t21_rf_quote_param_binder_uc", "(def f ((QUOTE i64 (> quote 0))) -> (i64 (> result 0)) quote)"),
    xat21StQbind("t21_rf_quote_mv_let", "(def f ((x i64)) -> (i64 (> result 0)) (mv-let (quote b) (values 1 2) (if (> x 0) x quote)))"),
    xat21StQbind("t21_rf_quote_bind", "(def f ((x i64)) -> (i64 (> result 0)) (bind (quote b) (values 1 2) (if (> x 0) x quote)))"),
    xat21StQbind("t21_rf_quote_match", "(data Opt (Non) (Som (v i64))) (def f ((o Opt)) -> (i64 (>= result 0)) (match o ((Som quote) (if (> quote 0) quote 0)) (_ 0)))"),
    [
      "t21_rf_quote_sig_param_pred",
      "(def f ((quote i64) (y i64 (> y quote))) -> (i64 (> result 0)) (requires (> quote 0)) y)",
      "Invalid quote in the signature of f: the compiler refuses the quote symbol in a parameter or return type"
    ],
    [
      "t21_rf_quote_sig_inline_pred",
      "(def f ((quote i64) (y (i64 v (> v quote)))) -> (i64 (> result 0)) (requires (> quote 0)) y)",
      "Invalid quote in the signature of f: the compiler refuses the quote symbol in a parameter or return type"
    ],
    [
      "t21_rf_quote_sig_ret_pred",
      "(def f ((quote i64)) -> (i64 (>= result quote)) quote)",
      "Invalid quote in the signature of f: the compiler refuses the quote symbol in a parameter or return type"
    ]
  ];
}

/** Fail-closed case `(vec name source text)` expecting the exact refused `quote` binder diagnostic. */
export function xat21StQbind(name: string, src: string): unknown {
  return [name, src, "Invalid binder quote: the compiler cannot bind the name of the quote form"];
}

