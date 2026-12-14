// [Alien pure view (ts) | 237 fns, 0 structs | 0 effectful]
// effects: pmap=1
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
function al_mod(a: any, b: any): any { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Registry key of a declared trait record inside the struct/type metadata map. */
export function xaeTraitKey(nm: string): string {
  return stringToSymbol(("__trait:" + nm));
}

/** Registry key mapping one trait method name back to the trait that declares it. */
export function xaeTraitMKey(nm: string): string {
  return stringToSymbol(("__trait_m:" + nm));
}

/** Registry key of the method table of one (trait, concrete type) impl. */
export function xaeImplKey(tr: string, ty: string): string {
  return stringToSymbol(("__impl:" + tr + ":" + ty));
}

/** Reads a registered trait record #(name tparam methods), or nil when no trait owns the name. */
export function xaeLookupTrait(nm: string, smap: unknown): unknown {
  return (smap.get(xaeTraitKey(nm)) ?? null);
}

/** Reads the trait that declares a method name, or nil when the symbol is not a trait method. */
export function xaeTraitOfMethod(nm: string, smap: unknown): unknown {
  return (smap.get(xaeTraitMKey(nm)) ?? null);
}

/**
 * Global binding symbol holding one impl method's closure. The `__xae_b_` prefix is rejected in user source, so
 * the binding is unforgeable, and keeping the closure in the binding map (not in the type registry) leaves the
 * registry pure data that can cross an OS-thread actor snapshot.
 */
export function xaeImplFnSym(tr: string, ty: string, m: string): string {
  return stringToSymbol(("__xae_b_impl:" + tr + ":" + ty + ":" + m));
}

/** Reads the method-name set of one impl, or nil when the type does not implement the trait. */
export function xaeLookupImpl(tr: string, ty: string, smap: unknown): unknown {
  return (smap.get(xaeImplKey(tr, ty)) ?? null);
}

/** Finds one method record #(name params ret eff self-idx arity) of a trait by lowercase method name. */
export function xaeTraitMethodRec(ms: unknown, nm: string): unknown {
  if ((!pairp(ms))) {
    return null;
  } else if (al_equal(al_at(head(ms), 0n), nm)) {
    return head(ms);
  } else if (al_equal(xaeBaseName(al_at(head(ms), 0n)), xaeBaseName(nm))) {
    return head(ms);
  } else {
    return xaeTraitMethodRec(tail(ms), nm);
  }
}

/**
 * Impl targets are the five primitive type names, the Wave-T11 numeric types int and num, and any struct or data
 * type already declared.
 */
export function xaeImplTargetOkP(ty: string, smap: unknown): boolean {
  return (
    al_equal(ty, "i64") ||
    (
      al_equal(ty, "f64") ||
      (
        al_equal(ty, "str") ||
        (
          al_equal(ty, "sym") ||
          (
            al_equal(ty, "bool") ||
            (
              al_equal(ty, "int") ||
              (
                al_equal(ty, "num") ||
                (
                  al_bool((!((smap.get(stringToSymbol(("__stype:" + ty))) ?? null) === null))) ||
                  al_bool((!((smap.get(stringToSymbol(("__dtype:" + ty))) ?? null) === null)))
                )
              )
            )
          )
        )
      )
    )
  );
}

/** Maps a struct tag symbol or ADT variant tag integer back to the declared type name used for impl lookup. */
export function xaeTraitTagTyname(tg: unknown, smap: unknown): string {
  if (symbolp(tg)) {
    const s = stringDowncase(al_str(tg));
    if (((al_len(s) > 9n) && al_equal(al_sub(s, 0n, 9n), "__struct_"))) {
      return al_sub(s, 9n, al_len(s));
    } else {
      return "vec";
    }
  } else if ((numberp(tg) && (!f64p(tg)) && al_truthy(xaeFix61p(tg)) && (tg >= 1000n))) {
    const base = (tg - al_mod((tg - 1000n), 64n));
    const nm = (smap.get(stringToSymbol(("__data_base:" + al_str(base)))) ?? null);
    if (stringp(nm)) {
      return nm;
    } else {
      return "vec";
    }
  } else {
    return "vec";
  }
}

/**
 * Concrete type name a value dispatches on: the five primitives plus the declared struct/data type of a tagged
 * instance (a BigInt names int). t and nil dispatch as bool (never as sym), matching the typechecker's view of
 * boolean literals. A persistent vector names pvec, never vec, since the compiler types it `(pvec T)`.
 */
export function xaeTraitValTyname(v: unknown, smap: unknown): string {
  if ((v === null)) {
    return "bool";
  } else if (al_eq(v, true)) {
    return "bool";
  } else if (f64p(v)) {
    return "f64";
  } else if (numberp(v)) {
    if (al_truthy(xaeFix61p(v))) {
      return "i64";
    } else {
      return "int";
    }
  } else if (stringp(v)) {
    return "str";
  } else if (symbolp(v)) {
    return "sym";
  } else if (al_truthy(xaeRawStructP(v))) {
    const iv = xaeRawStructInner(v);
    if ((al_len(iv) >= 1n)) {
      return xaeTraitTagTyname(al_at(iv, 0n), smap);
    } else {
      return xaeTypeName(v);
    }
  } else if ((al_truthy(xaePlainVecP(v)) && al_truthy(pvecp(v)))) {
    return "pvec";
  } else if (al_truthy(xaePlainVecP(v))) {
    if ((al_len(v) >= 1n)) {
      return xaeTraitTagTyname(al_at(v, 0n), smap);
    } else {
      return xaeTypeName(v);
    }
  } else {
    return xaeTypeName(v);
  }
}

/**
 * Wave-T11 most-specific-impl rule. A value may dispatch to several impl keys; the candidates are listed most
 * specific first and the first registered impl wins: an exact i64 or f64 impl beats int, int beats num (a BigInt
 * starts at int and falls back to an i64 impl last, whose parameter guard then reports the i64 overflow as before),
 * nil is a bool before it is the empty list, and a cons is a list (only when it is a proper list, see
 * xae-trait-cand-ok-p) before it is a pair. A persistent vector is only a pvec: as in compiled code, an impl over
 * `(vec a)` never answers it.
 */
export function xaeTraitValCands(v: unknown, smap: unknown): unknown {
  if ((v === null)) {
    return ["bool", "list"];
  } else if (al_eq(v, true)) {
    return ["bool"];
  } else if (f64p(v)) {
    return ["f64", "num"];
  } else if (numberp(v)) {
    if (al_truthy(xaeFix61p(v))) {
      return ["i64", "int", "num"];
    } else {
      return ["int", "num", "i64"];
    }
  } else if (stringp(v)) {
    return ["str"];
  } else if (symbolp(v)) {
    return ["sym"];
  } else if (pairp(v)) {
    return ["list", "pair"];
  } else {
    return [xaeTraitValTyname(v, smap)];
  }
}

/**
 * Whether candidate key `c` really applies to the value: the list key takes nil and a cons whose cdr is nil or another
 * cons (one step, O(1), the same shallow view the `list` parameter guard takes), so a dotted `(cons 1 2)` is a pair.
 */
export function xaeTraitCandOkP(c: string, v: unknown): boolean {
  return (
    al_bool((!(al_equal(c, "list")))) ||
    (al_bool((!pairp(v))) || (al_bool((tail(v) === null)) || pairp(tail(v))))
  );
}

/** First candidate key with a registered impl of the trait that applies to the runtime value, or nil. */
export function xaeTraitPickImplVal(tr: string, cands: unknown, v: unknown, smap: unknown): unknown {
  if ((!pairp(cands))) {
    return null;
  } else if (((!(xaeLookupImpl(tr, head(cands), smap) === null)) &&
    al_truthy(xaeTraitCandOkP(head(cands), v)))) {
    return head(cands);
  } else {
    return xaeTraitPickImplVal(tr, tail(cands), v, smap);
  }
}

/** Static mirror of xae-trait-val-cands: the impl keys a value statically typed `ty` may select, most specific first. */
export function xaeTraitNameCands(ty: string): unknown {
  if (al_equal(ty, "i64")) {
    return ["i64", "int", "num"];
  } else if (al_equal(ty, "int")) {
    return ["int", "num"];
  } else if (al_equal(ty, "f64")) {
    return ["f64", "num"];
  } else {
    return [ty];
  }
}

/** First candidate key holding a registered impl of the trait, or nil when none does. */
export function xaeTraitPickImpl(tr: string, cands: unknown, smap: unknown): unknown {
  if ((!pairp(cands))) {
    return null;
  } else if ((!(xaeLookupImpl(tr, head(cands), smap) === null))) {
    return head(cands);
  } else {
    return xaeTraitPickImpl(tr, tail(cands), smap);
  }
}

/** Impl key a statically typed value selects for a trait under the most-specific rule, or nil. */
export function xaeTraitResolveName(tr: string, ty: string, smap: unknown): unknown {
  return xaeTraitPickImpl(tr, xaeTraitNameCands(ty), smap);
}

/** Impl key a runtime value selects for a trait under the most-specific rule, or nil. */
export function xaeTraitResolveVal(tr: string, v: unknown, smap: unknown): unknown {
  return xaeTraitPickImplVal(tr, xaeTraitValCands(v, smap), v, smap);
}

/** Static numeric subtype order of type names (i64 <: int <: num, f64 <: num); any other name is only itself. */
export function xaeTynameSubP(a: string, b: string): boolean {
  return (
    al_equal(a, b) ||
    (
      (al_equal(b, "int") && al_equal(a, "i64")) ||
      (al_equal(b, "num") && (al_equal(a, "i64") || (al_equal(a, "int") || al_equal(a, "f64"))))
    )
  );
}

/** Least upper bound of two type names in that order, or "" when they do not join (i64 and f64 stay a conflict). */
export function xaeTynameJoin(a: string, b: string): string {
  if (al_truthy(xaeTynameSubP(a, b))) {
    return b;
  } else if (al_truthy(xaeTynameSubP(b, a))) {
    return a;
  } else {
    return "";
  }
}

/**
 * Whether a runtime value may stand where a trait signature demands type key `want`. An i64 slot takes any exact
 * integer so the impl's own parameter guard still reports a BigInt with the i64 overflow message.
 */
export function xaeTraitValFitsP(v: unknown, want: string, smap: unknown): boolean {
  return al_or(
    (al_truthy(xaeEffMemberP(want, xaeTraitValCands(v, smap))) ? xaeTraitCandOkP(want, v) : null),
    () => (al_equal(want, "i64") && numberp(v))
  );
}

/** Impl key of one argument for a trait: the impl it selects, else its own runtime type name. */
export function xaeTraitArgKey(tr: string, v: unknown, smap: unknown): string {
  const k = xaeTraitResolveVal(tr, v, smap);
  if ((k === null)) {
    return xaeTraitValTyname(v, smap);
  } else {
    return k;
  }
}

/** Joins the impl keys of every argument a trait method declares with the trait's type variable, or "" on conflict. */
export function xaeTraitJoinKeys(ps: unknown, args: unknown, tp: string, tr: string, smap: unknown, acc: string): string {
  if (((!pairp(ps)) || (!pairp(args)))) {
    return acc;
  } else {
    const p = head(ps);
    if ((pairp(p) &&
      pairp(tail(p)) &&
      symbolp(head(tail(p))) &&
      (!(head(tail(p)) === null)) &&
      al_equal(stringDowncase(al_str(head(tail(p)))), tp))) {
      const k = xaeTraitArgKey(tr, head(args), smap);
      const j = (al_equal(acc, "") ? k : xaeTynameJoin(acc, k));
      if (al_equal(j, "")) {
        return "";
      } else {
        return xaeTraitJoinKeys(tail(ps), tail(args), tp, tr, smap, j);
      }
    } else {
      return xaeTraitJoinKeys(tail(ps), tail(args), tp, tr, smap, acc);
    }
  }
}

/**
 * Wave-T11 order-independent dispatch: the impl is chosen from every argument declared with the trait's type
 * variable, joining their keys with the most-specific join of xae-tcon-bind-loop (fixnum with BigInt selects int,
 * an int or i64 with an f64 under a num impl selects num). When the keys do not join (or the join has no impl) the
 * self argument decides, and the argument checks then report the mismatch. Returns nil when no impl applies.
 * Fast trait dispatch helper reusing pre-fetched `trec` to avoid duplicate trait registry lookups and symbol interning.
 */
export function xaeTraitDispKeyTrec(trec: unknown, tr: string, m: string, self: bigint, argVals: unknown, smap: unknown): unknown {
  const rec = ((trec === null) ? null : xaeTraitMethodRec(al_at(trec, 2n), m));
  const j = ((rec === null) ? "" : xaeTraitJoinKeys(al_at(rec, 1n), argVals, al_at(trec, 1n), tr, smap, ""));
  if (((!(al_equal(j, ""))) && (!(xaeLookupImpl(tr, j, smap) === null)))) {
    return j;
  } else {
    return xaeTraitResolveVal(tr, nth(self, argVals), smap);
  }
}

/** Resolves the concrete impl type name for a trait method call via `xae-lookup-trait` and `xae-trait-disp-key-trec`. */
export function xaeTraitDispKey(tr: string, m: string, self: bigint, argVals: unknown, smap: unknown): unknown {
  return xaeTraitDispKeyTrec(xaeLookupTrait(tr, smap), tr, m, self, argVals, smap);
}

/** Registry key of a parameterized impl's element constraints #(kind position-names position-traits). */
export function xaeImplParKey(tr: string, ty: string): string {
  return stringToSymbol(("__impl_par:" + tr + ":" + ty));
}

/**
 * Rejects a value at one parameterized-impl position whose type lacks an impl of a constraint trait, then checks the
 * selected impl's own element constraints, so `(list (list Point))` is validated down its head elements.
 */
export function xaeTraitSatChk(v: unknown, tpn: string, traits: unknown, tr: string, key: string, smap: unknown): boolean {
  if ((!pairp(traits))) {
    return true;
  } else {
    const k = xaeTraitResolveVal(head(traits), v, smap);
    if ((k === null)) {
      return xaeRaise(("Type error: type " + xaeTraitValTyname(v, smap) + " does not implement trait " + head(traits) + " (required by type parameter " + tpn + " of impl " + tr + " for " + key + ")"));
    } else {
      xaeTraitParChk(head(traits), k, v, smap);
      return xaeTraitSatChk(v, tpn, tail(traits), tr, key, smap);
    }
  }
}

/** First value of a host map or wrapped nan-map (enumerating its keys), or the unbound sentinel when it is empty. */
export function xaeMapFirstVal(m: unknown): unknown {
  const ks = mapKeys((al_truthy(xaeNanMapP(m)) ? xaeNanMapBase(m) : m));
  if (pairp(ks)) {
    return ((al_truthy(xaeNanMapP(m)) ? xaeNanMapBase(m) : m).get(head(ks)) ?? null);
  } else if ((al_truthy(xaeNanMapP(m)) && pairp(xaeNanMapEntries(m)))) {
    return tail(head(xaeNanMapEntries(m)));
  } else {
    return xaeUnboundSentinel;
  }
}

/**
 * Head element a container-shaped slot is probed through (list car, vec/pvec slot 0, first map value), or the unbound
 * sentinel for an empty or mis-shaped container.
 */
export function xaeTraitDescHead(kind: string, x: unknown): unknown {
  if (al_eq(kind, sym("list"))) {
    if (pairp(x)) {
      return head(x);
    } else {
      return xaeUnboundSentinel;
    }
  } else if (al_eq(kind, sym("map"))) {
    if (al_truthy(xaeMapp(x))) {
      return xaeMapFirstVal(x);
    } else {
      return xaeUnboundSentinel;
    }
  } else if (al_truthy(pvecp(x))) {
    return al_vec_get_or(x, 0n, xaeUnboundSentinel);
  } else if ((al_truthy(xaePlainVecP(x)) && (al_len(x) > 0n))) {
    return al_at(x, 0n);
  } else {
    return xaeUnboundSentinel;
  }
}

/**
 * Checks one slot value against its descriptor (see xae-gslot-desc). Directly typed positions (a bare parameter,
 * `(? u)`, the car and cdr of `(pair ...)`, tuple slots) are checked in full; a list/vec/pvec/map-valued position
 * probes only its head element (O(1) in its length); a later element is checked when dispatch reaches it.
 */
export function xaeTraitDescChk(x: unknown, d: unknown, names: unknown, trss: unknown, tr: string, key: string, smap: unknown): boolean {
  if ((numberp(d) && (d >= 0n))) {
    return xaeTraitSatChk(x, nth(d, names), nth(d, trss), tr, key, smap);
  } else if ((!pairp(d))) {
    return true;
  } else if (al_eq(head(d), sym("opt"))) {
    if ((x === null)) {
      return true;
    } else {
      return xaeTraitDescChk(x, tail(d), names, trss, tr, key, smap);
    }
  } else if (al_eq(head(d), sym("pair"))) {
    if (pairp(x)) {
      return (
        al_truthy(xaeTraitDescChk(head(x), head(tail(d)), names, trss, tr, key, smap))
          ? xaeTraitDescChk(tail(x), tail(tail(d)), names, trss, tr, key, smap)
          : null
      );
    } else {
      return true;
    }
  } else if (al_eq(head(d), sym("tup"))) {
    if (al_truthy(xaePlainVecP(x))) {
      return xaeTraitTupChk(x, 0n, tail(d), names, trss, tr, key, smap);
    } else {
      return true;
    }
  } else {
    const h = xaeTraitDescHead(head(d), x);
    if (al_eq(h, xaeUnboundSentinel)) {
      return true;
    } else {
      return xaeTraitDescChk(h, tail(d), names, trss, tr, key, smap);
    }
  }
}

/** Checks the slots of a tuple value against per-position descriptors. */
export function xaeTraitTupChk(x: unknown, i: bigint, ds: unknown, names: unknown, trss: unknown, tr: string, key: string, smap: unknown): boolean {
  if (((!pairp(ds)) || (i >= al_len(x)))) {
    return true;
  } else {
    return (
      al_truthy(xaeTraitDescChk(al_at(x, i), head(ds), names, trss, tr, key, smap))
        ? xaeTraitTupChk(x, al_wrap((i + 1n)), tail(ds), names, trss, tr, key, smap)
        : null
    );
  }
}

/** Checks the field slots of a generic struct/ADT instance from slot i against their descriptors. */
export function xaeTraitSlotsChk(v: unknown, descs: unknown, i: bigint, names: unknown, trss: unknown, tr: string, key: string, smap: unknown): boolean {
  if (((!pairp(descs)) || (i >= al_len(v)))) {
    return true;
  } else {
    return (
      al_truthy(xaeTraitDescChk(al_at(v, i), head(descs), names, trss, tr, key, smap))
        ? xaeTraitSlotsChk(v, tail(descs), al_wrap((i + 1n)), names, trss, tr, key, smap)
        : null
    );
  }
}

/** Element-constraint check of a generic struct or ADT value through its `__gslots:` descriptors. */
export function xaeTraitUserParChk(v: unknown, key: string, names: unknown, trss: unknown, tr: string, smap: unknown): boolean {
  const gs = (smap.get(stringToSymbol(("__gslots:" + key))) ?? null);
  if (((gs === null) || (!al_truthy(xaePlainVecP(v))) || (al_len(v) < 1n))) {
    return true;
  } else if (al_eq(al_at(gs, 0n), sym("struct"))) {
    return xaeTraitSlotsChk(v, al_at(gs, 1n), 1n, names, trss, tr, key, smap);
  } else {
    const tg = al_at(v, 0n);
    const dt = (smap.get(stringToSymbol(("__dtype:" + key))) ?? null);
    if ((numberp(tg) && (!f64p(tg)) && pairp(dt) && (tg >= head(dt)) && (tg < (head(dt) + tail(dt))))) {
      return xaeTraitSlotsChk(v, nth((tg - head(dt)), al_at(gs, 1n)), 1n, names, trss, tr, key, smap);
    } else {
      return true;
    }
  }
}

/**
 * Validates, for one value a trait dispatches through impl `key`, the element constraints of that impl and of the
 * impls the trait's supertraits select for the same value (so a `(Ord (list e))` call also meets the constraints of
 * the `(Eq (list e))` impl its supertrait needs). Wave-T11 rule: each dispatch to a parameterized impl checks the
 * values in directly typed positions in full and only the first element of each list, vector, pvec or map-valued
 * position (recursively through nested parameterized impls), so the check is O(1) in container length; any later
 * element of the wrong type is rejected when a trait method is dispatched on it. An empty container is vacuously valid.
 */
export function xaeTraitParChk(tr: string, key: string, v: unknown, smap: unknown): boolean {
  const par = (smap.get(xaeImplParKey(tr, key)) ?? null);
  if ((par === null)) {
    true;
  } else {
    const kind = al_at(par, 0n);
    const names = al_at(par, 1n);
    const trss = al_at(par, 2n);
    if (al_equal(kind, "list")) {
      xaeTraitDescChk(v, cons(sym("list"), 0n), names, trss, tr, key, smap);
    } else if ((al_equal(kind, "vec") || al_equal(kind, "pvec"))) {
      xaeTraitDescChk(v, cons(sym("vec"), 0n), names, trss, tr, key, smap);
    } else if (al_equal(kind, "?")) {
      xaeTraitDescChk(v, cons(sym("opt"), 0n), names, trss, tr, key, smap);
    } else if (al_equal(kind, "pair")) {
      xaeTraitDescChk(v, cons(sym("pair"), cons(0n, 1n)), names, trss, tr, key, smap);
    } else {
      xaeTraitUserParChk(v, key, names, trss, tr, smap);
    }
  }
  return xaeTraitSuperParChk(xaeTraitSupersOf(tr, smap), v, smap);
}

/** Direct supertraits of a declared trait (nil for an unknown one). */
export function xaeTraitSupersOf(tr: string, smap: unknown): unknown {
  const trec = xaeLookupTrait(tr, smap);
  if ((vecp(trec) && (al_len(trec) >= 4n))) {
    return al_at(trec, 3n);
  } else {
    return null;
  }
}

/**
 * Runs the element-constraint check of the impl each supertrait selects for the value (a missing supertrait impl is
 * reported by the end-of-program supertrait audit instead).
 */
export function xaeTraitSuperParChk(sups: unknown, v: unknown, smap: unknown): boolean {
  if ((!pairp(sups))) {
    return true;
  } else {
    const k = xaeTraitResolveVal(head(sups), v, smap);
    if ((k === null)) {
      true;
    } else {
      xaeTraitParChk(head(sups), k, v, smap);
    }
    return xaeTraitSuperParChk(tail(sups), v, smap);
  }
}

/**
 * Concrete type one trait method parameter demands at a dispatched call, or "" when the evaluator cannot compare
 * it against a runtime value: the trait's own type parameter resolves to the impl target, a bare primitive or
 * declared struct/data name stands for itself, and anything else (container, fn type, alias) is left to the
 * ordinary parameter guard.
 */
export function xaeTraitParamWant(pty: unknown, tp: string, ty: string, smap: unknown): string {
  if (((!symbolp(pty)) || (pty === null))) {
    return "";
  } else {
    const nm = stringDowncase(al_str(pty));
    if (al_equal(nm, tp)) {
      return ty;
    } else if ((!(xaeLookupAlias(nm, smap) === null))) {
      return "";
    } else if (al_truthy(xaeImplTargetOkP(nm, smap))) {
      return nm;
    } else {
      return "";
    }
  }
}

/**
 * Rejects an argument whose runtime type cannot stand where the trait signature demands at a dispatched call: one
 * argument picks the impl, every comparable parameter must then fit the instantiated signature, and every
 * argument at the impl's own type is checked against a parameterized impl's element constraints.
 */
export function xaeTraitChkArgLoop(ps: unknown, args: unknown, tp: string, ty: string, tr: string, m: string, i: bigint, smap: unknown): boolean {
  if (((!pairp(ps)) || (!pairp(args)))) {
    return true;
  } else {
    const p = head(ps);
    const v = head(args);
    const want = ((pairp(p) && pairp(tail(p))) ? xaeTraitParamWant(head(tail(p)), tp, ty, smap) : "");
    if (al_equal(want, "")) {
      return xaeTraitChkArgLoop(tail(ps), tail(args), tp, ty, tr, m, al_wrap((i + 1n)), smap);
    } else if ((!(al_truthy(xaeTraitValFitsP(v, want, smap))))) {
      return xaeRaise(("Type error: argument " + al_str(i) + " of trait method " + m + " expects " + want + " but got " + xaeTraitValTyname(v, smap)));
    } else {
      if (al_equal(want, ty)) {
        xaeTraitParChk(tr, ty, v, smap);
      } else {
        true;
      }
      return xaeTraitChkArgLoop(tail(ps), tail(args), tp, ty, tr, m, al_wrap((i + 1n)), smap);
    }
  }
}

/**
 * Gives a dispatched trait-method call the typechecker's argument-type diagnostic instead of the generic
 * parameter guard, so `alien-eval` rejects a mixed-type call with the same message the compiler emits.
 * Fast argument-type check reusing pre-fetched `trec` to skip redundant trait table interning.
 */
export function xaeTraitChkArgTysTrec(trec: unknown, tr: string, m: string, ty: string, argVals: unknown, smap: unknown): boolean {
  if ((trec === null)) {
    return true;
  } else {
    const rec = xaeTraitMethodRec(al_at(trec, 2n), m);
    if ((rec === null)) {
      return true;
    } else {
      return xaeTraitChkArgLoop(al_at(rec, 1n), argVals, al_at(trec, 1n), ty, tr, m, 1n, smap);
    }
  }
}

/** Checks dispatched trait-method arguments against the trait signature, delegating to `xae-trait-chk-arg-tys-trec`. */
export function xaeTraitChkArgTys(tr: string, m: string, ty: string, argVals: unknown, smap: unknown): boolean {
  return xaeTraitChkArgTysTrec(xaeLookupTrait(tr, smap), tr, m, ty, argVals, smap);
}

/** Wraps a trait method in a dispatcher descriptor closure with pre-interned trait registry key and method symbol. */
export function xaeMakeTraitDisp(tr: string, m: string, self: bigint, ar: bigint): XaeCallable {
  const desc = [sym("xae-trait-disp"), tr, m, self, ar, xaeTraitKey(tr), stringToSymbol(m)];
  return (() => {
    return desc;
  });
}

/** Validates the `(Name a)` header of a trait declaration, returning (values lowercase-name tparam). */
export function xaeParseTraitHdr(hdr: unknown, smap: unknown): unknown {
  if (((!pairp(hdr)) ||
    (!al_truthy(xaeProperListP(hdr))) ||
    (!symbolp(head(hdr))) ||
    (head(hdr) === null))) {
    return xaeRaise("Trait error: expected (trait (Name a) (method ((x a) ...) -> T) ...)");
  } else {
    const raw = al_str(head(hdr));
    const _sp = xaeT15ChkNoLeadSpace(raw);
    const low = stringDowncase(raw);
    const one = (
      al_bool((xaeProperListLenLoop(hdr, 0n) === 2n)) &&
      (symbolp(head(tail(hdr))) && al_bool((!(head(tail(hdr)) === null))))
    );
    const tplow = (al_truthy(one) ? stringDowncase(al_str(head(tail(hdr)))) : "");
    if ((!al_truthy(one))) {
      return xaeRaise(("Trait error: trait " + low + " expects exactly 1 type parameter"));
    } else if (al_truthy(xaeSymBangP(head(tail(hdr))))) {
      return xaeRaise(("Trait error: effect parameters are not supported in the header of trait " + low));
    } else if (al_truthy(xaeKnownTypeSymP(head(tail(hdr))))) {
      return xaeRaise(("Trait error: invalid type parameter " + tplow + " in trait " + low));
    } else if ((al_truthy(xaeSymBangP(head(hdr))) ||
      al_truthy(xaeUserTypeNameClashP(stringToSymbol(xaeBaseName(low)))) ||
      al_truthy(xaeT15KwSymP(xaeBaseName(low))) ||
      (!al_truthy(xaeQualNameOkP(low))))) {
      return xaeRaise(("Trait error: invalid trait name " + low));
    } else if ((!(xaeLookupTrait(low, smap) === null))) {
      return xaeRaise(("Trait error: duplicate trait " + low));
    } else if (((!((smap.get(stringToSymbol(("__stype:" + low))) ?? null) === null)) ||
      (!((smap.get(stringToSymbol(("__dtype:" + low))) ?? null) === null)) ||
      (!(xaeLookupAlias(low, smap) === null)))) {
      return xaeRaise(("Trait error: trait " + low + " conflicts with an existing type"));
    } else {
      return [low, tplow];
    }
  }
}

/** Index of the first parameter declared with the trait's own type parameter (the dispatch position), or -1. */
export function xaeTraitSelfIdx(ps: unknown, tp: string, i: bigint): bigint {
  if ((!pairp(ps))) {
    return -1n;
  } else if ((pairp(head(ps)) &&
    pairp(tail(head(ps))) &&
    symbolp(head(tail(head(ps)))) &&
    (!(head(tail(head(ps))) === null)) &&
    al_equal(stringDowncase(al_str(head(tail(head(ps))))), tp))) {
    return i;
  } else {
    return xaeTraitSelfIdx(tail(ps), tp, al_wrap((i + 1n)));
  }
}

/** Validates every `(name type)` entry of a trait method signature inside the trait's type-parameter scope. */
export function xaeTraitChkParams(ps: unknown, mlow: string, tname: string, smap: unknown, tpset: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else if ((!pairp(ps))) {
    return xaeRaise(("Trait error: malformed parameter list of method " + mlow + " in trait " + tname));
  } else {
    const p = head(ps);
    if (((!pairp(p)) ||
      (!(xaeProperListLenLoop(p, 0n) === 2n)) ||
      (!symbolp(head(p))) ||
      (head(p) === null))) {
      return xaeRaise(("Trait error: method " + mlow + " of trait " + tname + " requires typed parameters ((x a) ...)"));
    } else {
      xaeValidateAndExpandRetType(head(tail(p)), smap, tpset, new Map());
      return xaeTraitChkParams(tail(ps), mlow, tname, smap, tpset);
    }
  }
}

/** Tests whether a datum is a capability clause: a `!cap` symbol or a list headed by one. */
export function xaeTraitCapFormP(x: unknown): boolean {
  return al_or(xaeSymBangP(x), () => (pairp(x) ? xaeSymBangP(head(x)) : null));
}

/**
 * Validates the `(requires e)` / `(ensures e)` / `(decreases e ...)` clauses that may follow a trait method's return
 * type and effect clause, with the compiler's diagnostic for anything else.
 */
export function xaeTraitChkContracts(cs: unknown, mlow: string, tname: string): boolean {
  if ((!pairp(cs))) {
    return true;
  } else if ((pairp(head(cs)) &&
    al_truthy(xaeProperListP(head(cs))) &&
    symbolp(head(head(cs))) &&
    pairp(tail(head(cs))) &&
    al_truthy((() => {
      const h = stringDowncase(al_str(head(head(cs))));
      return (al_equal(h, "requires") || (al_equal(h, "ensures") || al_equal(h, "decreases")));
    })()))) {
    return xaeTraitChkContracts(tail(cs), mlow, tname);
  } else {
    return xaeRaise(("Trait error: method " + mlow + " of trait " + tname + " has a malformed effect clause"));
  }
}

/**
 * Parses one `(m ((x a) ...) -> T [!eff] [contracts ...])` trait method signature into
 * #(name params ret eff self-idx arity contracts), rejecting duplicates, names another trait already owns, and
 * signatures with no dispatchable parameter. Refined parameters and returns are kept at their base types with their
 * predicates moved into the contracts every impl inherits (`xae-t12-trait-sig`).
 */
export function xaeParseTraitMethod(msig: unknown, tname: string, tp: string, seen: unknown, smap: unknown): unknown {
  const n = xaeProperListLenLoop(msig, 0n);
  if (((!pairp(msig)) || (!symbolp(head(msig))) || (head(msig) === null))) {
    return xaeRaise(("Trait error: malformed method signature in trait " + tname));
  } else {
    const mraw = al_str(head(msig));
    const mlow = stringDowncase(mraw);
    const params = ((n >= 2n) ? head(tail(msig)) : null);
    const arrow = ((n >= 3n) ? nth(2n, msig) : null);
    const ret = ((n >= 4n) ? nth(3n, msig) : null);
    const tail_2 = ((n >= 4n) ? tail(tail(tail(tail(msig)))) : null);
    const hasEff = (pairp(tail_2) ? xaeTraitCapFormP(head(tail_2)) : null);
    const eff = (al_truthy(hasEff) ? head(tail_2) : null);
    const ctrs = (al_truthy(hasEff) ? tail(tail_2) : tail_2);
    const tpset = xaeTparamSet([tp], new Map());
    const owner = xaeTraitOfMethod(mlow, smap);
    if (((al_len(mraw) === 0n) ||
      (!al_truthy(xaeQualNameOkP(mlow))) ||
      al_truthy(xaeSymBangP(head(msig))))) {
      return xaeRaise(("Trait error: invalid method name " + mlow + " in trait " + tname));
    } else if (seen.has(mlow)) {
      return xaeRaise(("Trait error: duplicate method " + mlow + " in trait " + tname));
    } else if ((!(owner === null))) {
      return xaeRaise(("Trait error: method " + mlow + " of trait " + tname + " collides with trait " + owner));
    } else if (((n < 4n) || (!symbolp(arrow)) || (!(al_equal(stringDowncase(al_str(arrow)), "->"))))) {
      return xaeRaise(("Trait error: method " + mlow + " of trait " + tname + " must declare a return type"));
    } else if ((xaeProperListLenLoop(params, 0n) < 1n)) {
      return xaeRaise(("Trait error: method " + mlow + " of trait " + tname + " requires at least 1 parameter"));
    } else if (al_truthy(xaeParamsBindResultP(params))) {
      return xaeRaise(("Trait error: method " + mlow + " of trait " + tname + " may not name a parameter result (result names the return value in contracts)"));
    } else {
      const _rn = xaeChkReservedName(stringToSymbol(mlow));
      const _ct = xaeTraitChkContracts(ctrs, mlow, tname);
      const _ef = xaeT18bChkMethodEff(eff, new Map(), mlow, tname);
      const _uq = xaeTraitChkUnique(params, ret, mlow, tname);
      const _pc = xaeTraitChkParams(params, mlow, tname, smap, tpset);
      const _rt = xaeValidateAndExpandRetType(head(xaeSplitRetRefinement(ret, smap, tpset)), smap, tpset, new Map());
      const self = xaeTraitSelfIdx(params, tp, 0n);
      if ((self < 0n)) {
        return xaeRaise(("Trait error: method " + mlow + " of trait " + tname + " must take a parameter of type " + tp));
      } else {
        const ds = xaeT12TraitSig(params, ret, ctrs, smap, tpset);
        return [mlow, al_at(ds, 0n), al_at(ds, 1n), eff, self, xaeProperListLenLoop(params, 0n), al_at(ds, 2n)];
      }
    }
  }
}

/** Splits the leading `(requires e)` / `(ensures e)` / `(decreases e ...)` clauses off a default method's body. */
export function xaeTraitSplitCtrs(xs: unknown, acc: unknown): unknown {
  if ((pairp(xs) &&
    pairp(head(xs)) &&
    symbolp(head(head(xs))) &&
    (!(head(head(xs)) === null)) &&
    al_truthy((() => {
      const h = stringDowncase(al_str(head(head(xs))));
      return (al_equal(h, "requires") || (al_equal(h, "ensures") || al_equal(h, "decreases")));
    })()))) {
    return xaeTraitSplitCtrs(tail(xs), cons(head(xs), acc));
  } else {
    return [reverse(acc), xs];
  }
}

/**
 * Parses a Wave-T11 default method `(def m ((x a) ...) -> R [!eff] [contracts ...] body ...)`: its signature gets
 * every check a bodyless one gets, its body is validated in the trait's type scope, and the record gains slot 7
 * #(effect-clause-list body) that an impl omitting the method inherits. A capability form right after the return
 * type is always the effect clause, so `(def m ((x a)) -> i64 !io)` is a default with no body.
 */
export function xaeParseTraitDefault(dform: unknown, tname: string, tp: string, seen: unknown, smap: unknown): unknown {
  if (((xaeProperListLenLoop(dform, 0n) < 3n) ||
    (!symbolp(head(tail(dform)))) ||
    (head(tail(dform)) === null))) {
    return xaeRaise(("Trait error: default method of trait " + tname + " expects (def <method> ((x a) ...) -> R body ...)"));
  } else {
    const after = tail(tail(tail(dform)));
    const tail_2 = ((pairp(after) && pairp(tail(after))) ? tail(tail(after)) : null);
    const hasEff = (pairp(tail_2) ? xaeTraitCapFormP(head(tail_2)) : null);
    const effL = (al_truthy(hasEff) ? [head(tail_2)] : null);
    const rest = (al_truthy(hasEff) ? tail(tail_2) : tail_2);
    const [ctrs, body] = xaeTraitSplitCtrs(rest, null);
    const sig = append([head(tail(dform)), nth(2n, dform)], append(xaeListHead(after, 2n), append(effL, ctrs)));
    const rec = xaeParseTraitMethod(sig, tname, tp, seen, smap);
    if ((!pairp(body))) {
      return xaeRaise(("Trait error: default method " + al_at(rec, 0n) + " of trait " + tname + " has no body"));
    } else {
      const _bv = xaeValidateExprsTypes(body, smap, xaeTparamSet([tp], new Map()), new Map());
      return [
        al_at(rec, 0n),
        al_at(rec, 1n),
        al_at(rec, 2n),
        al_at(rec, 3n),
        al_at(rec, 4n),
        al_at(rec, 5n),
        al_at(rec, 6n),
        [effL, body]
      ];
    }
  }
}

/** First n elements of a list (fewer when it is shorter). */
export function xaeListHead(xs: unknown, n: bigint): unknown {
  if (((n <= 0n) || (!pairp(xs)))) {
    return null;
  } else {
    return cons(head(xs), xaeListHead(tail(xs), al_wrap((n - 1n))));
  }
}

/** Parses every method signature or default method of a trait declaration in order, threading the duplicate set. */
export function xaeParseTraitMethods(sigs: unknown, tname: string, tp: string, seen: unknown, smap: unknown, acc: unknown): unknown {
  if ((sigs === null)) {
    return reverse(acc);
  } else if ((!pairp(sigs))) {
    return xaeRaise(("Trait error: malformed method list in trait " + tname));
  } else {
    const rec = (
      (pairp(head(sigs)) && al_truthy(xaeImplDefHeadP(head(head(sigs)))))
        ? xaeParseTraitDefault(head(sigs), tname, tp, seen, smap)
        : xaeParseTraitMethod(head(sigs), tname, tp, seen, smap)
    );
    return xaeParseTraitMethods(tail(sigs), tname, tp, mapPut(seen, al_at(rec, 0n), true), smap, cons(rec, acc));
  }
}

/** Registers each method of a newly declared trait: its owning-trait metadata plus a global dispatcher binding. */
export function xaeTraitRegisterMethods(ms: unknown, tname: string, genv: unknown): unknown {
  if ((ms === null)) {
    return genv;
  } else {
    const rec = head(ms);
    const mlow = al_at(rec, 0n);
    const __th_1 = xaeGenvWithStructs(genv, mapPut(xaeGenvStructs(genv), xaeTraitMKey(mlow), tname));
    const __th_2 = xaeEnvDefineGlobal(
      stringToSymbol(mlow),
      xaeMakeTraitDisp(tname, mlow, al_at(rec, 4n), al_at(rec, 5n)),
      __th_1
    );
    return xaeTraitRegisterMethods(tail(ms), tname, __th_2);
  }
}

/**
 * Rejects a trait method that would take over a special form or an existing global binding (a builtin, a
 * definition, an FFI import, a struct or ADT helper): its dispatcher would silently replace the binding, the
 * capture the compiler refuses with the same diagnostics.
 */
export function xaeTraitChkFree(ms: unknown, tname: string, genv: unknown): unknown {
  if ((!pairp(ms))) {
    return true;
  } else {
    const mlow = al_at(head(ms), 0n);
    const mbase = xaeBaseName(mlow);
    const v = al_map_get_or(xaeGenvBindings(genv), stringToSymbol(mlow), xaeUnboundSentinel);
    const bv = al_map_get_or(xaeGenvBindings(genv), stringToSymbol(mbase), xaeUnboundSentinel);
    if ((al_truthy(xaeMacReservedP(mbase)) ||
      (al_truthy(functionp(bv)) &&
        (!(al_eq(bv, xaeUnboundSentinel))) &&
        al_eq(al_at(bv(), 0n), sym("xae-builtin"))) ||
      (al_truthy(functionp(v)) &&
        (!(al_eq(v, xaeUnboundSentinel))) &&
        al_eq(al_at(v(), 0n), sym("xae-builtin"))))) {
      return xaeRaise(("Trait error: method " + mlow + " of trait " + tname + " may not take the name of a builtin, special form or keyword"));
    } else if ((!(al_eq(v, xaeUnboundSentinel)))) {
      return xaeRaise(("Trait error: method " + mlow + " of trait " + tname + " collides with the definition of " + mlow + " in this unit"));
    } else {
      return xaeTraitChkFree(tail(ms), tname, genv);
    }
  }
}

/**
 * Fails closed when a trait method is not owned by the module declaring the trait: module flattening qualifies
 * every method of a trait declared inside `(module m ...)` with that module, so a method naming another one
 * could only come from a forged flattened form.
 */
export function xaeTraitChkMethodMods(ms: unknown, tname: string): boolean {
  if ((!pairp(ms))) {
    return true;
  } else if (al_equal(xaeNameMod(al_at(head(ms), 0n)), xaeNameMod(tname))) {
    return xaeTraitChkMethodMods(tail(ms), tname);
  } else {
    return xaeRaise(("Trait error: method " + al_at(head(ms), 0n) + " of trait " + tname + " is not owned by the module declaring the trait"));
  }
}

/** Recognizes the `:super` keyword that introduces a trait's supertrait clause. */
export function xaeSuperKwP(x: unknown): boolean {
  return (symbolp(x) && (al_bool((!(x === null))) && al_equal(stringDowncase(al_str(x)), ":super")));
}

/** Method items of a trait body with its leading `:super <spec>` clause removed. */
export function xaeTraitBodyItems(xs: unknown): unknown {
  if ((pairp(xs) && al_truthy(xaeSuperKwP(head(xs))))) {
    if (pairp(tail(xs))) {
      return tail(tail(xs));
    } else {
      return null;
    }
  } else {
    return xs;
  }
}

/**
 * Name symbol one trait body item declares: a signature's head, an associated type `(:type Name ...)`,
 * or a default `(def m ...)`'s method name, or nil.
 */
export function xaeTraitItemHead(m: unknown): unknown {
  if ((!pairp(m))) {
    return null;
  } else if ((symbolp(head(m)) &&
    (!(head(m) === null)) &&
    al_equal(stringDowncase(al_str(head(m))), ":type") &&
    pairp(tail(m)) &&
    symbolp(head(tail(m))) &&
    (!(head(tail(m)) === null)))) {
    return head(tail(m));
  } else if ((al_truthy(xaeImplDefHeadP(head(m))) &&
    pairp(tail(m)) &&
    symbolp(head(tail(m))) &&
    (!(head(tail(m)) === null)))) {
    return head(tail(m));
  } else if (symbolp(head(m))) {
    return head(m);
  } else {
    return null;
  }
}

/** Normalizes a `:super` spec, either one `(Eq a)` or a list `((Eq a) (Show a))`, into its list of entries. */
export function xaeSuperSpecEntries(spec: unknown): unknown {
  if ((pairp(spec) && symbolp(head(spec)) && (!(head(spec) === null)))) {
    return [spec];
  } else if ((pairp(spec) && al_truthy(xaeProperListP(spec)))) {
    return spec;
  } else {
    return null;
  }
}

/**
 * Validates each `(Name a)` supertrait entry (applied to the trait's own type parameter, no repeats) and returns the
 * lowercase supertrait names in declaration order.
 */
export function xaeParseSuperEntries(es: unknown, tname: string, tp: string, seen: unknown, acc: unknown): unknown {
  if ((!pairp(es))) {
    return reverse(acc);
  } else {
    const e = head(es);
    if ((!(pairp(e) &&
      (xaeProperListLenLoop(e, 0n) === 2n) &&
      symbolp(head(e)) &&
      (!(head(e) === null)) &&
      symbolp(head(tail(e))) &&
      (!(head(tail(e)) === null))))) {
      return xaeRaise(("Trait error: malformed supertrait " + xaeFormatSexp(e) + " in trait " + tname + " (expected (Super " + tp + "))"));
    } else {
      const sn = stringDowncase(al_str(head(e)));
      if ((!(al_equal(stringDowncase(al_str(head(tail(e)))), tp)))) {
        return xaeRaise(("Trait error: supertrait " + sn + " of trait " + tname + " must be applied to type parameter " + tp));
      } else if (seen.has(sn)) {
        return xaeRaise(("Trait error: duplicate supertrait " + sn + " in trait " + tname));
      } else {
        return xaeParseSuperEntries(tail(es), tname, tp, mapPut(seen, sn, true), cons(sn, acc));
      }
    }
  }
}

/** Splits a trait body into (values supertrait-names method-items), parsing its optional leading `:super` clause. */
export function xaeTraitSplitSuper(body: unknown, tname: string, tp: string): unknown {
  if ((pairp(body) && al_truthy(xaeSuperKwP(head(body))))) {
    if ((!pairp(tail(body)))) {
      return xaeRaise(("Trait error: :super of trait " + tname + " names no supertrait"));
    } else {
      const es = xaeSuperSpecEntries(head(tail(body)));
      if ((es === null)) {
        return xaeRaise(("Trait error: malformed :super clause in trait " + tname));
      } else {
        return [xaeParseSuperEntries(es, tname, tp, new Map(), null), tail(tail(body))];
      }
    }
  } else {
    return [null, body];
  }
}

/**
 * Rejects a supertrait naming the trait itself or a trait that is not declared. Declared traits form an acyclic
 * graph (each is registered after its supertraits), so a longer cycle is caught by xae-trait-order before any
 * trait runs and can only reach here as an undeclared name.
 */
export function xaeTraitChkSupers(sups: unknown, tname: string, smap: unknown): boolean {
  if ((!pairp(sups))) {
    return true;
  } else if (al_equal(head(sups), tname)) {
    return xaeRaise(("Trait error: supertrait cycle: " + tname + " -> " + tname));
  } else if ((xaeLookupTrait(head(sups), smap) === null)) {
    return xaeRaise(("Trait error: unknown supertrait " + head(sups) + " of trait " + tname));
  } else {
    return xaeTraitChkSupers(tail(sups), tname, smap);
  }
}

/**
 * Audits every default method body of a newly registered trait for trait calls on its type parameter: the trait
 * itself and its transitive supertraits are granted, any other trait's method is the unconstrained-call error.
 */
export function xaeTraitChkDefaults(ms: unknown, tname: string, tp: string, sups: unknown, smap: unknown): boolean {
  if ((!pairp(ms))) {
    return true;
  } else if (((al_len(head(ms)) >= 8n) && vecp(al_at(head(ms), 7n)))) {
    xaeTcallChkBody(al_at(al_at(head(ms), 7n), 1n), al_at(head(ms), 1n), xaeTparamSet([tp], new Map()), [cons(tp, cons(tname, sups))], smap);
    return xaeTraitChkDefaults(tail(ms), tname, tp, sups, smap);
  } else {
    return xaeTraitChkDefaults(tail(ms), tname, tp, sups, smap);
  }
}

/**
 * Evaluates a `(trait (Name a) [:super spec] (m ((x a) ...) -> T) (def d ((x a) ...) -> T body) ...)` declaration,
 * registering the trait record #(name tparam methods supertraits), its method signatures and default bodies, and
 * one dispatcher per method. A trait with supertraits may declare no methods of its own.
 */
export function xaeEvalTrait(args: unknown, genv: unknown): unknown {
  if (((!pairp(args)) || (!al_truthy(xaeProperListP(args))))) {
    return xaeRaise("Trait error: expected (trait (Name a) (method ((x a) ...) -> T) ...)");
  } else if (al_truthy(xaeT18bTraitHasEffP(args))) {
    return xaeT18bEvalTrait(args, genv);
  } else if (al_truthy(xaeT15TraitNeedsMpP(args))) {
    return xaeT15EvalTrait(args, genv);
  } else {
    const smap = xaeGenvStructs(genv);
    const [tname, tp] = xaeParseTraitHdr(head(args), smap);
    const [sups, items] = xaeTraitSplitSuper(tail(args), tname, tp);
    if (((!pairp(items)) && (sups === null))) {
      return xaeRaise(("Trait error: trait " + tname + " declares no methods"));
    } else {
      const _sp = xaeTraitChkSupers(sups, tname, smap);
      const ms = xaeParseTraitMethods(items, tname, tp, new Map(), smap, null);
      const _mm = xaeTraitChkMethodMods(ms, tname);
      const _fr = xaeTraitChkFree(ms, tname, genv);
      const g1 = xaeGenvWithStructs(
        genv,
        mapPut(mapPut(smap, sym("__xat_any_trait"), true), xaeTraitKey(tname), [tname, tp, ms, sups])
      );
      const g2 = xaeTraitRegisterMethods(ms, tname, g1);
      const _dc = xaeTraitChkDefaults(ms, tname, tp, sups, xaeGenvStructs(g2));
      return [stringToSymbol(tname), g2];
    }
  }
}

/** Substitutes a trait's type parameter with the impl's concrete type inside a surface type expression. */
export function xaeSubstTparam(texpr: unknown, tp: string, tysym: unknown): unknown {
  if ((symbolp(texpr) && (!(texpr === null)) && al_equal(stringDowncase(al_str(texpr)), tp))) {
    return tysym;
  } else if (pairp(texpr)) {
    return cons(xaeSubstTparam(head(texpr), tp, tysym), xaeSubstTparam(tail(texpr), tp, tysym));
  } else {
    return texpr;
  }
}

/** Flattens a capability specification into the list of effect names it mentions. */
export function xaeEffNames(c0: unknown, acc: unknown): unknown {
  if ((c0 === null)) {
    return acc;
  } else if (symbolp(c0)) {
    return cons(stringDowncase(al_str(c0)), acc);
  } else if (pairp(c0)) {
    return xaeEffNames(tail(c0), xaeEffNames(head(c0), acc));
  } else {
    return acc;
  }
}

/** Membership test over flattened effect names. */
export function xaeEffMemberP(e: string, xs: unknown): boolean {
  if ((!pairp(xs))) {
    return null;
  } else if (al_equal(e, head(xs))) {
    return true;
  } else {
    return xaeEffMemberP(e, tail(xs));
  }
}

/** Containment test over flattened effect names. */
export function xaeEffSubsetP(as: unknown, bs: unknown): boolean {
  if ((!pairp(as))) {
    return true;
  } else if ((!(al_truthy(xaeEffMemberP(head(as), bs))))) {
    return null;
  } else {
    return xaeEffSubsetP(tail(as), bs);
  }
}

/** Compares two capability specifications as sets, so declaration order never decides agreement. */
export function xaeEffSameP(a: unknown, b: unknown): boolean {
  const xs = xaeEffNames(a, null);
  const ys = xaeEffNames(b, null);
  return (al_truthy(xaeEffSubsetP(xs, ys)) ? xaeEffSubsetP(ys, xs) : null);
}

/**
 * Effect set of a capability specification or effect type argument: its effect names in source order with `!pure`
 * (no effect) dropped, so `!pure`, `()` and an absent clause all denote the empty set.
 */
export function xaeEffSet(c0: unknown): unknown {
  return xaeEffDropPure(reverse(xaeEffNames(c0, null)), null);
}

/** Removes `!pure` from a flattened effect-name list. */
export function xaeEffDropPure(xs: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return reverse(acc);
  } else if (al_equal(head(xs), "!pure")) {
    return xaeEffDropPure(tail(xs), acc);
  } else {
    return xaeEffDropPure(tail(xs), cons(head(xs), acc));
  }
}

/**
 * Wave-T11 covariant effects: whether effect argument `a` (a value's) performs no effect outside `b` (the expected
 * position's).
 */
export function xaeEffSubSpecP(a: unknown, b: unknown): boolean {
  return xaeEffSubsetP(xaeEffSet(a), xaeEffSet(b));
}

/** Case-insensitive structural identity of two type expressions (the pre-T11 impl signature comparison). */
export function xaeTySameP(a: unknown, b: unknown): boolean {
  return al_equal(stringDowncase(xaeFormatSexp(a)), stringDowncase(xaeFormatSexp(b)));
}

/** Pairwise xae-ty-flows-p over two type-argument lists of equal length. */
export function xaeTyListFlowsP(xs: unknown, ys: unknown, smap: unknown): boolean {
  if (((xs === null) && (ys === null))) {
    return true;
  } else if ((pairp(xs) && pairp(ys))) {
    return (
      al_truthy(xaeTyFlowsP(head(xs), head(ys), smap))
        ? xaeTyListFlowsP(tail(xs), tail(ys), smap)
        : null
    );
  } else {
    return null;
  }
}

/**
 * Registry key of the per-type-parameter variance list of a struct or data type ('co for an effect parameter that
 * occurs only in positive positions of its fields, 'inv otherwise; value type parameters are always 'inv).
 */
export function xaeEvarKey(nm: string): string {
  return stringToSymbol(("__eff_var:" + nm));
}

/**
 * Type-argument lists of one constructor under its variance list `vl`: an effect argument at a 'co position may widen
 * (subset), any other effect argument and every value type argument must match exactly.
 */
export function xaeTyArgsFlowsP(xs: unknown, ys: unknown, vl: unknown): boolean {
  if (((xs === null) && (ys === null))) {
    return true;
  } else if ((pairp(xs) && pairp(ys))) {
    return (
      al_truthy((
        (al_truthy(xaeEffArgShapeP(head(xs))) && al_truthy(xaeEffArgShapeP(head(ys))))
          ? (
            (pairp(vl) && al_eq(head(vl), sym("co")))
              ? xaeEffSubSpecP(head(xs), head(ys))
              : (al_truthy(xaeEffSubSpecP(head(xs), head(ys))) ? xaeEffSubSpecP(head(ys), head(xs)) : null)
          )
          : xaeTySameP(head(xs), head(ys))
      ))
        ? xaeTyArgsFlowsP(tail(xs), tail(ys), (pairp(vl) ? tail(vl) : null))
        : null
    );
  } else {
    return null;
  }
}

/**
 * Flow check of `(fn (A ...) R [eff])` bodies: parameters are contravariant, the result covariant, and the effect
 * clause covariant (an absent clause is the empty effect set).
 */
export function xaeFnTyFlowsP(sa: unknown, da: unknown, smap: unknown): boolean {
  return (
    pairp(sa)
      ? (
        pairp(da)
          ? (
            pairp(tail(sa))
              ? (
                pairp(tail(da))
                  ? (
                    ((head(sa) === null) || pairp(head(sa)))
                      ? (
                        ((head(da) === null) || pairp(head(da)))
                          ? (
                            (xaeProperListLenLoop(sa, 0n) <= 3n)
                              ? (
                                (xaeProperListLenLoop(da, 0n) <= 3n)
                                  ? (
                                    al_truthy(xaeTyListFlowsP(head(da), head(sa), smap))
                                      ? (
                                        al_truthy(xaeTyFlowsP(head(tail(sa)), head(tail(da)), smap))
                                          ? xaeEffSubSpecP((pairp(tail(tail(sa))) ? head(tail(tail(sa))) : null), (pairp(tail(tail(da))) ? head(tail(tail(da))) : null))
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
      )
      : null
  );
}

/**
 * Wave-T11 covariant `!e`: whether a value of type `src` may flow where type `dst` is expected. Types agree by
 * case-insensitive structure except that an effect argument may widen (src's effect set a subset of dst's) only at a
 * position the declared type's variance marks 'co (its effect parameter occurs only positively, xae-evar-of), and a
 * fn type is contravariant in its parameters and covariant in its result and effects; every other effect argument
 * and every value type argument stays invariant. A narrower effect set flows into a wider position, never the reverse.
 */
export function xaeTyFlowsP(src: unknown, dst: unknown, smap: unknown): boolean {
  if ((pairp(src) &&
    pairp(dst) &&
    symbolp(head(src)) &&
    symbolp(head(dst)) &&
    (!(head(src) === null)) &&
    (!(head(dst) === null)) &&
    al_truthy(xaeProperListP(src)) &&
    al_truthy(xaeProperListP(dst)) &&
    al_equal(stringDowncase(al_str(head(src))), stringDowncase(al_str(head(dst)))))) {
    const h = stringDowncase(al_str(head(src)));
    if ((al_equal(h, "fn") || al_equal(h, "function"))) {
      return xaeFnTyFlowsP(tail(src), tail(dst), smap);
    } else {
      return xaeTyArgsFlowsP(tail(src), tail(dst), (smap.get(xaeEvarKey(h)) ?? null));
    }
  } else {
    return xaeTySameP(src, dst);
  }
}

/** Union of two effect sets as an effect argument: `!pure` when empty, the single effect, or the effect list. */
export function xaeEffUnionArg(a: unknown, b: unknown): unknown {
  const xs = xaePtDedup(append(xaeEffSet(a), xaeEffSet(b)), null);
  if ((xs === null)) {
    return sym("!pure");
  } else if ((tail(xs) === null)) {
    return stringToSymbol(head(xs));
  } else {
    return xaeSymsOf(xs, null);
  }
}

/** Interns a list of effect-name strings as symbols. */
export function xaeSymsOf(xs: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return reverse(acc);
  } else {
    return xaeSymsOf(tail(xs), cons(stringToSymbol(head(xs)), acc));
  }
}

/**
 * Joins the type arguments of one constructor under its variance list: effect arguments at 'co positions union
 * their sets, every other argument must be identical (equal effect sets for an invariant effect argument);
 * returns the marker 'xae-no-join when one argument pair has no join.
 */
export function xaeTyListJoin(xs: unknown, ys: unknown, vl: unknown, acc: unknown): unknown {
  if (((xs === null) && (ys === null))) {
    return reverse(acc);
  } else if ((pairp(xs) && pairp(ys))) {
    const co = (pairp(vl) && al_eq(head(vl), sym("co")));
    const j = ((al_truthy(xaeEffArgShapeP(head(xs))) && al_truthy(xaeEffArgShapeP(head(ys)))) ? (
      (al_truthy(co) ||
        (al_truthy(xaeEffSubSpecP(head(xs), head(ys))) && al_truthy(xaeEffSubSpecP(head(ys), head(xs)))))
        ? xaeEffUnionArg(head(xs), head(ys))
        : sym("xae-no-join")
    ) : (al_truthy(xaeTySameP(head(xs), head(ys))) ? head(xs) : sym("xae-no-join")));
    if (al_eq(j, sym("xae-no-join"))) {
      return j;
    } else {
      return xaeTyListJoin(tail(xs), tail(ys), (pairp(vl) ? tail(vl) : null), cons(j, acc));
    }
  } else {
    return sym("xae-no-join");
  }
}

/**
 * Wave-T11 join of two effect-parameterized types under covariant `!e`: effect arguments of a shared constructor
 * join to the union of their effect sets where the constructor's variance allows it ('co), value type arguments must
 * agree (invariant), and anything else (fn types included) joins only when identical. Returns 'xae-no-join when the
 * types have no join.
 */
export function xaeTyJoin(a: unknown, b: unknown, smap: unknown): unknown {
  if (al_truthy(xaeTySameP(a, b))) {
    return a;
  } else if ((pairp(a) &&
    pairp(b) &&
    symbolp(head(a)) &&
    symbolp(head(b)) &&
    (!(head(a) === null)) &&
    (!(head(b) === null)) &&
    al_truthy(xaeProperListP(a)) &&
    al_truthy(xaeProperListP(b)) &&
    al_equal(stringDowncase(al_str(head(a))), stringDowncase(al_str(head(b)))) &&
    (!(al_truthy((() => {
      const h = stringDowncase(al_str(head(a)));
      return (al_equal(h, "fn") || al_equal(h, "function"));
    })()))))) {
    const js = xaeTyListJoin(tail(a), tail(b), (smap.get(xaeEvarKey(stringDowncase(al_str(head(a))))) ?? null), null);
    if (al_eq(js, sym("xae-no-join"))) {
      return js;
    } else {
      return cons(head(a), js);
    }
  } else {
    return sym("xae-no-join");
  }
}

/** Combines a recorded polarity (0 none, 1 positive, 2 negative, 3 both) with a new occurrence. */
export function xaeEvarPolOr(old: bigint, pol: bigint): bigint {
  if (((old === 0n) || (old === pol))) {
    return pol;
  } else {
    return 3n;
  }
}

/** Opposite polarity of a contravariant position (both stays both). */
export function xaeEvarFlip(pol: bigint): bigint {
  if ((pol === 1n)) {
    return 2n;
  } else if ((pol === 2n)) {
    return 1n;
  } else {
    return 3n;
  }
}

/** Records one occurrence of an effect symbol at a polarity when it is one of the declaration's effect parameters. */
export function xaeEvarMark(x: unknown, pol: bigint, effps: unknown, acc: unknown): unknown {
  const low = stringDowncase(al_str(x));
  if (effps.has(low)) {
    return mapPut(acc, low, xaeEvarPolOr(al_map_get_or(acc, low, 0n), pol));
  } else {
    return acc;
  }
}

/** Walks a list of type expressions at one polarity. */
export function xaeEvarWalkL(ts: unknown, pol: bigint, effps: unknown, self: string, smap: unknown, acc: unknown): unknown {
  if ((!pairp(ts))) {
    return acc;
  } else {
    return xaeEvarWalkL(tail(ts), pol, effps, self, smap, xaeEvarWalk(head(ts), pol, effps, self, smap, acc));
  }
}

/**
 * Walks the arguments of a user type application: an effect argument at a 'co position of that type keeps the
 * polarity (the declaration being registered, `self`, is assumed covariant: positivity is then checked by its own
 * fields), any other effect argument and every value argument occur both ways (invariant).
 */
export function xaeEvarWalkArgs(as: unknown, vl: unknown, pol: bigint, effps: unknown, self: string, isself: boolean, smap: unknown, acc: unknown): unknown {
  if ((!pairp(as))) {
    return acc;
  } else {
    const p = (
      (al_truthy(xaeEffArgShapeP(head(as))) &&
        (al_truthy(isself) || (pairp(vl) && al_eq(head(vl), sym("co")))))
        ? pol
        : 3n
    );
    return xaeEvarWalkArgs(tail(as), (pairp(vl) ? tail(vl) : null), pol, effps, self, isself, smap, xaeEvarWalk(head(as), p, effps, self, smap, acc));
  }
}

/**
 * Polarity walk of one alias-expanded field type for effect-parameter variance: fn parameters are negative, a fn
 * result and effect clause keep the polarity, the mutable vec/map containers are invariant, the other builtin
 * constructors keep it, and user type arguments follow that type's own variance.
 */
export function xaeEvarWalk(ty: unknown, pol: bigint, effps: unknown, self: string, smap: unknown, acc: unknown): unknown {
  if (al_truthy(xaeSymBangP(ty))) {
    return xaeEvarMark(ty, pol, effps, acc);
  } else if ((!pairp(ty))) {
    return acc;
  } else if ((!al_truthy(xaeProperListP(ty)))) {
    return acc;
  } else if (al_truthy(xaeEffArgShapeP(ty))) {
    return xaeEvarWalkL(ty, pol, effps, self, smap, acc);
  } else if ((!(symbolp(head(ty)) && (!(head(ty) === null))))) {
    return xaeEvarWalkL(ty, 3n, effps, self, smap, acc);
  } else {
    const h = xaeUnbangTypeStr(head(ty));
    const as = tail(ty);
    if ((al_equal(h, "fn") || al_equal(h, "function"))) {
      const a1 = xaeEvarWalkL(((pairp(as) && pairp(head(as))) ? head(as) : null), xaeEvarFlip(pol), effps, self, smap, acc);
      const a2 = ((pairp(as) && pairp(tail(as))) ? xaeEvarWalk(head(tail(as)), pol, effps, self, smap, a1) : a1);
      if ((pairp(as) && pairp(tail(as)) && pairp(tail(tail(as))))) {
        return xaeEvarWalk(head(tail(tail(as))), pol, effps, self, smap, a2);
      } else {
        return a2;
      }
    } else if ((al_equal(h, "vec") || al_equal(h, "map"))) {
      return xaeEvarWalkL(as, 3n, effps, self, smap, acc);
    } else if (al_truthy(xaeBuiltinTypeCtorP(h))) {
      return xaeEvarWalkL(as, pol, effps, self, smap, acc);
    } else {
      return xaeEvarWalkArgs(as, (smap.get(xaeEvarKey(h)) ?? null), pol, effps, self, al_equal(h, self), smap, acc);
    }
  }
}

/** Variance list of a declaration's type parameters from the polarities recorded for its effect parameters. */
export function xaeEvarList(tparams: unknown, pols: unknown, acc: unknown): unknown {
  if ((!pairp(tparams))) {
    return reverse(acc);
  } else {
    return xaeEvarList(tail(tparams), pols, cons(
      (
        ((al_len(head(tparams)) > 0n) &&
          (al_at(head(tparams), 0n) === 33n) &&
          (al_map_get_or(pols, head(tparams), 0n) <= 1n))
          ? sym("co")
          : sym("inv")
      ),
      acc
    ));
  }
}

/**
 * Registers the variance of a struct/data declaration's effect parameters (nothing for one without any): an effect
 * parameter is covariant only when every occurrence in the alias-expanded field types is positive, and invariant as
 * soon as one occurrence is negative (a fn parameter) or under a mutable container (conservative, never inferred
 * partially).
 */
export function xaeEvarRegister(smap: unknown, nm: string, tparams: unknown, ftypes: unknown): unknown {
  const effps = xaeEvarEffps(tparams, new Map());
  if ((al_len(effps) === 0n)) {
    return smap;
  } else {
    const pols = xaeEvarWalkL(xaeEvarExpand(ftypes, smap, xaeTparamSet(tparams, new Map()), null), 1n, effps, nm, smap, new Map());
    return mapPut(smap, xaeEvarKey(nm), xaeEvarList(tparams, pols, null));
  }
}

/** The `!`-prefixed effect parameters of a declaration header as a set. */
export function xaeEvarEffps(tparams: unknown, acc: unknown): unknown {
  if ((!pairp(tparams))) {
    return acc;
  } else if (((al_len(head(tparams)) > 0n) && (al_at(head(tparams), 0n) === 33n))) {
    return xaeEvarEffps(tail(tparams), mapPut(acc, head(tparams), true));
  } else {
    return xaeEvarEffps(tail(tparams), acc);
  }
}

/** Alias-expands each field type so an alias such as `(Cb !e)` contributes its fn type's polarities. */
export function xaeEvarExpand(ts: unknown, smap: unknown, tpset: unknown, acc: unknown): unknown {
  if ((!pairp(ts))) {
    return reverse(acc);
  } else {
    return xaeEvarExpand(tail(ts), smap, tpset, cons(xaeExpandType(head(ts), smap, tpset, new Map(), new Map()), acc));
  }
}

/** Declared field types of a struct's or variant's raw field list (untyped fields contribute nothing). */
export function xaeFieldTypes(fields: unknown, acc: unknown): unknown {
  if ((!pairp(fields))) {
    return acc;
  } else {
    return xaeFieldTypes(tail(fields), ((pairp(head(fields)) && pairp(tail(head(fields)))) ? cons(head(tail(head(fields))), acc) : acc));
  }
}

/** Declared field types of every variant of a data declaration. */
export function xaeVariantFieldTypes(vs: unknown, acc: unknown): unknown {
  if ((!pairp(vs))) {
    return acc;
  } else {
    return xaeVariantFieldTypes(tail(vs), (pairp(head(vs)) ? xaeFieldTypes(tail(head(vs)), acc) : acc));
  }
}

/** Reads back the optional capability specification xae-split-defun-cap consumes, without validating it twice. */
export function xaeDefunCapSpec(rest: unknown): unknown {
  if ((pairp(rest) && pairp(tail(rest)))) {
    const c0 = head(rest);
    if ((al_truthy(xaeSymBangP(c0)) || (pairp(c0) && al_truthy(xaeSymBangP(head(c0)))))) {
      return c0;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Tests whether a surface type expression mentions a `!` uniqueness annotation anywhere inside it. Any `!` type in a
 * type position (`!io` or `!vec` as a whole type, a `(!vec T)` head) counts, as in the compiler; only an effect
 * argument of a user-declared type (`(Router !io)`, `(Router (!io !fs))`) and a fn effect clause are not annotations.
 */
export function xaeTypeHasUniqueP(texpr: unknown): boolean {
  if (al_truthy(xaeSymBangP(texpr))) {
    return true;
  } else if ((!pairp(texpr))) {
    return null;
  } else if ((!al_truthy(xaeProperListP(texpr)))) {
    return al_or(xaeTypeHasUniqueP(head(texpr)), () => xaeTypeHasUniqueP(tail(texpr)));
  } else if (al_truthy(xaeSymBangP(head(texpr)))) {
    return true;
  } else if (al_truthy(xaeT18bDynFormP(texpr))) {
    return xaeT18bDynHasUniqueP(texpr);
  } else if ((symbolp(head(texpr)) &&
    (!(head(texpr) === null)) &&
    al_truthy((() => {
      const h = stringDowncase(al_str(head(texpr)));
      return (al_equal(h, "fn") || al_equal(h, "function"));
    })()))) {
    return al_or(
      xaeTypeListHasUniqueP((pairp(tail(texpr)) ? head(tail(texpr)) : null), null),
      () => (
        pairp(tail(texpr))
          ? (pairp(tail(tail(texpr))) ? xaeTypeHasUniqueP(head(tail(tail(texpr)))) : null)
          : null
      )
    );
  } else if ((symbolp(head(texpr)) &&
    (!(head(texpr) === null)) &&
    (!al_truthy(xaeBuiltinTypeCtorP(stringDowncase(al_str(head(texpr)))))))) {
    return xaeTypeListHasUniqueP(tail(texpr), true);
  } else {
    return xaeTypeListHasUniqueP(texpr, null);
  }
}

/**
 * Tests whether any `(name type)` entry of a signature parameter list has a uniqueness annotation in its type (a
 * malformed entry is checked as a whole, as before).
 */
export function xaeParamsHaveUniqueP(ps: unknown): boolean {
  if ((!pairp(ps))) {
    return xaeTypeHasUniqueP(ps);
  } else if ((pairp(head(ps)) && symbolp(head(head(ps))) && pairp(tail(head(ps))))) {
    return al_or(xaeTypeHasUniqueP(tail(head(ps))), () => xaeParamsHaveUniqueP(tail(ps)));
  } else {
    return al_or(xaeTypeHasUniqueP(head(ps)), () => xaeParamsHaveUniqueP(tail(ps)));
  }
}

/** Element walk of xae-type-has-unique-p; with `eff-ok` an effect-argument element (a user type's `!e` slot) is skipped. */
export function xaeTypeListHasUniqueP(xs: unknown, effOk: boolean): boolean {
  if ((!pairp(xs))) {
    return xaeTypeHasUniqueP(xs);
  } else if ((al_truthy(effOk) && al_truthy(xaeEffArgShapeP(head(xs))))) {
    return xaeTypeListHasUniqueP(tail(xs), effOk);
  } else if (al_truthy(xaeTypeHasUniqueP(head(xs)))) {
    return true;
  } else {
    return xaeTypeListHasUniqueP(tail(xs), effOk);
  }
}

/**
 * Rejects a uniqueness annotation in a trait method signature: a trait method is dispatched, so no impl could
 * honour the affine ownership transfer the annotation promises.
 */
export function xaeTraitChkUnique(params: unknown, ret: unknown, mlow: string, tname: string): boolean {
  if ((al_truthy(xaeParamsHaveUniqueP(params)) || al_truthy(xaeTypeHasUniqueP(ret)))) {
    return xaeRaise(("Trait error: uniqueness annotation ! is not supported in the signature of method " + mlow + " of trait " + tname));
  } else {
    return true;
  }
}

/** Recognizes the def spellings accepted for an impl method clause. */
export function xaeImplDefHeadP(hd: unknown): boolean {
  return (
    symbolp(hd)
      ? (
        (!(hd === null))
          ? (() => {
            const s = stringDowncase(al_str(hd));
            return (
              al_equal(s, "def") ||
              (al_equal(s, "def-") || (al_equal(s, "defun") || al_equal(s, "defun-local")))
            );
          })()
          : null
      )
      : null
  );
}

/** Rejects an impl method whose parameter count differs from the trait signature. */
export function xaeImplChkArity(params: unknown, rec: unknown, mlow: string, tname: string, ty: string): unknown {
  const n = xaeProperListLenLoop(params, 0n);
  if ((n === al_at(rec, 5n))) {
    return true;
  } else {
    return xaeRaise(("Impl error: method " + mlow + " of trait " + tname + " for " + ty + " has the wrong parameter count (takes " + al_str(n) + ", trait declares " + al_str(al_at(rec, 5n)) + ")"));
  }
}

/**
 * Tests whether every list in a worklist of type annotation trees is proper: the alias expander walks nested lists
 * with car/cdr, so an unvalidated annotation holding a dotted pair anywhere must not reach it.
 */
export function xaeTypeTreeProperP(stk: unknown): boolean {
  if ((!pairp(stk))) {
    return true;
  } else if ((!pairp(head(stk)))) {
    return xaeTypeTreeProperP(tail(stk));
  } else if ((xaeProperListLenLoop(head(stk), 0n) < 0n)) {
    return null;
  } else {
    return xaeTypeTreeProperP(append(head(stk), tail(stk)));
  }
}

/** Recognizes a `(struct X)` reference, the spelling alias expansion writes for a struct type. */
export function xaeStructRefTypeP(ty: unknown): boolean {
  return (
    pairp(ty) &&
    (
      symbolp(head(ty)) &&
      (
        al_bool((!(head(ty) === null))) &&
        (
          al_equal(stringDowncase(al_str(head(ty))), "struct") &&
          (
            pairp(tail(ty)) &&
            (
              al_bool((tail(tail(ty)) === null)) &&
              (symbolp(head(tail(ty))) && al_bool((!(head(tail(ty)) === null))))
            )
          )
        )
      )
    )
  );
}

/**
 * Replaces every `(struct X)` reference inside a type expression with `X`, as the compiler's xa-tr-unstruct does
 * before it compares signature types (a dotted tail is kept as it is).
 */
export function xaeTypeUnstruct(ty: unknown): unknown {
  if (al_truthy(xaeStructRefTypeP(ty))) {
    return head(tail(ty));
  } else if (pairp(ty)) {
    return xaeTypeUnstructList(ty, null);
  } else {
    return ty;
  }
}

/** Spine walk of xae-type-unstruct over the elements of one type expression. */
export function xaeTypeUnstructList(xs: unknown, acc: unknown): unknown {
  if (pairp(xs)) {
    return xaeTypeUnstructList(tail(xs), cons(xaeTypeUnstruct(head(xs)), acc));
  } else {
    return xaeRevOnto(acc, xs);
  }
}

/**
 * Alias-expanded, struct-unwrapped and refinement-stripped form of one side of an impl signature check, the type the
 * compiler's xa-tr-exp-ty gives it after desugaring refinements into contracts, with record fields in canonical key
 * order (records are field-order insensitive). A malformed annotation comes back unexpanded (the expander leaves it
 * to validation). The variables of `tpset` (a parameterized impl's own) shadow aliases of the same name, as in the
 * compiler.
 */
export function xaeImplSigType(texpr: unknown, smap: unknown, tpset: unknown): unknown {
  return xaeT15CanonTy(xaeT12Unrefine(xaeTypeUnstruct(xaeExpandType(texpr, smap, tpset, new Map(), new Map())), smap));
}

/**
 * Rejects an impl parameter or return type that is not the trait signature type with the type parameter bound
 * to the impl's concrete type. Both sides are compared as the compiler's xa-tr-ty-key compares them, by the
 * case-insensitive structure of their alias-expanded, struct-unwrapped forms: aliases and `(struct X)` spellings
 * agree, while a different type and a malformed one (`(fn i64 str)`, `(fn i64)`, `(list Bogus 1 2)`, `(1 2)`, an
 * annotation holding a dotted pair) never equal the validated trait type and are the compiler's mismatch, reported
 * before any later parameter validation. An alias arity error in the annotation is raised by the expansion, as
 * in the compiler. `pre` names the offending position and `verb` carries the compiler's wording for it. Wave-T11
 * makes positively occurring effect arguments covariant: an impl return may narrow the trait's effects and an impl
 * parameter may widen them (xae-ty-flows-p), so only the unsound direction is the mismatch. As in the compiler, the
 * trait type is alias-expanded with its own parameter shadowing aliases before the target is substituted, and the
 * impl's variables `btp` shadow aliases on the impl side.
 */
export function xaeImplChkType(actual: unknown, expected: unknown, pre: string, verb: string, tname: string, ty: string, tp: string, tysym: unknown, smap: unknown, isRet: boolean, btp: unknown): unknown {
  const want = xaeImplSigType(xaeSubstTparam(xaeExpandType(
    xaeT15rStripRefine(expected, smap, mapPut(new Map(), tp, true)),
    smap,
    mapPut(new Map(), tp, true),
    new Map(),
    new Map()
  ), tp, tysym), smap, btp);
  if ((al_truthy(xaeTypeTreeProperP([actual])) &&
    al_truthy((() => {
      const got = xaeImplSigType(xaeT15rStripRefine(actual, smap, btp), smap, btp);
      if (al_truthy(isRet)) {
        return xaeTyFlowsP(got, want, smap);
      } else {
        return xaeTyFlowsP(want, got, smap);
      }
    })()))) {
    return true;
  } else {
    return xaeRaise(("Impl error: " + pre + " of trait " + tname + " for " + ty + " " + verb + " " + xaeFormatSexp(want) + ", got " + xaeFormatSexp(actual)));
  }
}

/**
 * Checks each parameter type of an impl method against the substituted trait signature in declaration order.
 * A `(name type pred)` entry is an inline parameter refinement (Wave-T11): its type is checked here and the
 * predicate becomes a `requires` of the lowered method, exactly as it does on a plain typed `def`.
 */
export function xaeImplChkParamTypes(ps: unknown, sigs: unknown, mlow: string, tname: string, ty: string, tp: string, tysym: unknown, smap: unknown, btp: unknown): unknown {
  if (((!pairp(ps)) || (!pairp(sigs)))) {
    return true;
  } else if (((!pairp(head(ps))) ||
    (!(al_truthy((() => {
      const pn = xaeProperListLenLoop(head(ps), 0n);
      return (al_bool((pn === 2n)) || (al_bool((pn === 3n)) && pairp(nth(2n, head(ps)))));
    })()))) ||
    (!symbolp(head(head(ps)))) ||
    (head(head(ps)) === null))) {
    return xaeRaise(("Impl error: method " + mlow + " of trait " + tname + " for " + ty + " requires typed parameters"));
  } else {
    xaeImplChkType(head(tail(head(ps))), head(tail(head(sigs))), ("parameter " + stringDowncase(al_str(head(head(ps)))) + " of method " + mlow), "must have type", tname, ty, tp, tysym, smap, null, btp);
    return xaeImplChkParamTypes(tail(ps), tail(sigs), mlow, tname, ty, tp, tysym, smap, btp);
  }
}

/**
 * Tests whether a parameter list binds the name `result`, the name contracts give the return value: a trait or impl
 * method parameter so named would be read by every `ensures` clause instead of the return value.
 */
export function xaeParamsBindResultP(ps: unknown): boolean {
  if ((!pairp(ps))) {
    return null;
  } else if ((symbolp(head(ps)) &&
    (!(head(ps) === null)) &&
    al_equal(stringDowncase(al_str(head(ps))), "result"))) {
    return true;
  } else if ((pairp(head(ps)) &&
    symbolp(head(head(ps))) &&
    (!(head(head(ps)) === null)) &&
    al_equal(stringDowncase(al_str(head(head(ps)))), "result"))) {
    return true;
  } else {
    return xaeParamsBindResultP(tail(ps));
  }
}

/**
 * Positional `let` bindings carrying a trait method's parameters onto one impl's: `(x n)` binds the trait's name
 * `x` to the impl parameter `n` in the same slot. Slots whose names agree, and `result`, need no binding.
 */
export function xaeTraitCtrBinds(tps: unknown, ips: unknown, acc: unknown): unknown {
  if (((!pairp(tps)) || (!pairp(ips)))) {
    return reverse(acc);
  } else {
    const tq = head(tps);
    const iq = head(ips);
    const tn = ((pairp(tq) && symbolp(head(tq)) && (!(head(tq) === null))) ? head(tq) : null);
    const in_ = ((pairp(iq) && symbolp(head(iq)) && (!(head(iq) === null))) ? head(iq) : null);
    return xaeTraitCtrBinds(tail(tps), tail(ips), (
      ((tn === null) ||
        (in_ === null) ||
        al_equal(stringDowncase(al_str(tn)), stringDowncase(al_str(in_))) ||
        al_equal(stringDowncase(al_str(tn)), "result"))
        ? acc
        : cons([tn, in_], acc)
    ));
  }
}

/** Wraps each contract predicate in the `let` of `binds` (when there is any). */
export function xaeTraitWrapPreds(ps: unknown, binds: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return reverse(acc);
  } else {
    return xaeTraitWrapPreds(tail(ps), binds, cons(((binds === null) ? head(ps) : [sym("let"), binds, head(ps)]), acc));
  }
}

/**
 * The predicates of every `requires` (kind "requires") or `ensures` clause of a trait method, in order, each in
 * scope of the trait's parameter names bound to the impl's: capture-free by construction, the meaning the
 * compiler and alien-lean's capture-avoiding substitution give the same contract.
 */
export function xaeTraitCtrPreds(cs: unknown, kind: string, binds: unknown, acc: unknown): unknown {
  if ((!pairp(cs))) {
    return reverse(acc);
  } else if ((pairp(head(cs)) &&
    symbolp(head(head(cs))) &&
    al_equal(stringDowncase(al_str(head(head(cs)))), kind))) {
    return xaeTraitCtrPreds(tail(cs), kind, binds, xaeRevAppend(xaeTraitWrapPreds(tail(head(cs)), binds, null), acc));
  } else {
    return xaeTraitCtrPreds(tail(cs), kind, binds, acc);
  }
}

/**
 * Rejects an impl whose return does not carry exactly the signature predicate of the trait method's return, as the
 * compiler's signature check does: a plain two-element `-> (T pred)` predicate is part of a method signature, never
 * carried onto an impl, so an impl declared `-> T` was accepted with the trait's predicate silently dropped, and an impl
 * declared `-> (i64 (> result 0))` against a trait's `-> i64` or `-> Even` was accepted though every compiled build
 * refuses it. A refinement (`-> Even`, `-> (i64 r (> r 0))`) is an `ensures`, never part of the signature. The trait's
 * return is read in the trait's own type scope, where its parameter `a` never names a refined alias `A`.
 */
export function xaeImplChkRetPred(rawret: unknown, tret: unknown, mlow: string, tname: string, ty: string, tp: string, tysym: unknown, smap: unknown, btp: unknown): unknown {
  if (al_equal(xaeT12SigPred(rawret, smap, btp), xaeT12SigPred(tret, smap, mapPut(btp, tp, true)))) {
    return true;
  } else {
    return xaeRaise(("Impl error: method " + mlow + " of trait " + tname + " for " + ty + " must return " + xaeFormatSexp(xaeSubstTparam(tret, tp, tysym)) + ", got " + xaeFormatSexp(rawret)));
  }
}

/**
 * The predicate a `->` return keeps in a method signature: that of the plain two-element Wave-T11 `(T pred)` shape,
 * nil for a refinement the compiler carries as an `ensures` instead (`xae-t12-trait-ret`) and for any other return.
 */
export function xaeT12SigPred(rawret: unknown, smap: unknown, tpset: unknown): unknown {
  if ((xaeT12TraitRet(rawret, smap, tpset) === null)) {
    return tail(xaeSplitRetRefinementTp(rawret, smap, tpset));
  } else {
    return null;
  }
}

/**
 * Rejects an impl method parameter named like a function the trait's carried `requires` / `ensures` clauses call, or
 * like any other free name they read, with the compiler's diagnostic (`xa-tr-chk-ctr-capture`): the clauses run inside
 * the impl, where that parameter shadows the name, so a trait method refined with `Even` (or written `(requires (even-p
 * y))` or `(requires (funcall even-p y))`) reached an impl parameter `even-p` instead. A trait parameter's name is
 * exempt: the carried clause rebinds it to the impl argument in its slot.
 */
export function xaeTraitChkCtrCapture(cs: unknown, tps: unknown, ips: unknown, mlow: string, tname: string, ty: string, smap: unknown): unknown {
  const tset = xaeT12FvAddNames(tps, new Map());
  const iset = xaeT12FvAddNames(ips, new Map());
  const hit = xaeTraitCaptureHit(cs, tset, iset, smap, null);
  const vhit = ((hit === null) ? xaeTraitCaptureHit(cs, tset, iset, smap, true) : null);
  if (((hit === null) && (vhit === null))) {
    return true;
  } else {
    return xaeRaise(("Impl error: a contract of method " + mlow + " of trait " + tname + " carried onto its impl for " + ty + ((hit === null) ? " references " : " calls ") + ((hit === null) ? vhit : hit) + ", which an impl parameter of the same name shadows there; rename that parameter"));
  }
}

/**
 * First function name a `requires` / `ensures` clause of `cs` calls (or, with `refs`, first free name it calls or reads)
 * that `iset` binds and `tset` does not, or nil.
 */
export function xaeTraitCaptureHit(cs: unknown, tset: unknown, iset: unknown, smap: unknown, refs: boolean): unknown {
  if ((!pairp(cs))) {
    return null;
  } else if ((pairp(head(cs)) &&
    symbolp(head(head(cs))) &&
    (!(head(head(cs)) === null)) &&
    al_truthy((() => {
      const h = stringDowncase(al_str(head(head(cs))));
      return (al_equal(h, "requires") || al_equal(h, "ensures"));
    })()))) {
    const ns = (
      al_truthy(refs)
        ? xaeT12FreeRefs(tail(head(cs)), smap, new Map())
        : xaeT12HyHeads(tail(head(cs)), smap, new Map())
    );
    const hit = xaeTraitCaptureKey(mapKeys(ns), tset, iset);
    if ((hit === null)) {
      return xaeTraitCaptureHit(tail(cs), tset, iset, smap, refs);
    } else {
      return hit;
    }
  } else {
    return xaeTraitCaptureHit(tail(cs), tset, iset, smap, refs);
  }
}

/** First key of `ks` that `iset` binds and `tset` does not, or nil. */
export function xaeTraitCaptureKey(ks: unknown, tset: unknown, iset: unknown): unknown {
  if ((!pairp(ks))) {
    return null;
  } else if ((iset.has(head(ks)) && (!tset.has(head(ks))))) {
    return head(ks);
  } else {
    return xaeTraitCaptureKey(tail(ks), tset, iset);
  }
}

/**
 * Builds the closure of one `(def m ((x T) ...) -> R body ...)` impl clause after checking it against the trait
 * signature, giving it the same runtime parameter and return guards an ordinary typed def gets. `btp` is the type
 * scope of a parameterized impl's type parameters (and a default body's trait parameter). Its declared effects must
 * equal the trait method's as a set (compiler parity; covariance applies to effect type arguments only). Its own
 * `requires`/`ensures`/`decreases` clauses are split off like a def's, and the trait's contracts (renamed onto the
 * impl's parameters) precede them, so `--check-contracts` checks an impl exactly as the compiler does.
 */
export function xaeImplBuildMethod(dform: unknown, rec: unknown, tname: string, ty: string, tysym: unknown, tp: string, btp: unknown, genv: unknown): unknown {
  const n = xaeProperListLenLoop(dform, 0n);
  if (((n < 4n) || (!al_truthy(xaeImplDefHeadP(head(dform)))))) {
    return xaeRaise(("Impl error: impl of trait " + tname + " for " + ty + " expects (def <method> ((x T) ...) -> R body ...)"));
  } else {
    const hdr = head(tail(dform));
    const params = nth(2n, dform);
    const after = tail(tail(tail(dform)));
    const mlow = al_at(rec, 0n);
    if (((!symbolp(hdr)) || (hdr === null))) {
      return xaeRaise(("Impl error: impl method of trait " + tname + " for " + ty + " must have a plain name"));
    } else if ((!(al_equal(xaeBaseName(stringDowncase(al_str(hdr))), xaeBaseName(mlow))))) {
      return xaeRaise(("Impl error: expected method " + mlow + " of trait " + tname));
    } else if (al_truthy(xaeParamsBindResultP(params))) {
      return xaeRaise(("Impl error: method " + mlow + " of trait " + tname + " for " + ty + " may not name a parameter result (result names the return value in contracts)"));
    } else if ((!(pairp(after) &&
      symbolp(head(after)) &&
      al_equal(stringDowncase(al_str(head(after))), "->") &&
      pairp(tail(after)) &&
      pairp(tail(tail(after)))))) {
      return xaeRaise(("Impl error: method " + mlow + " of trait " + tname + " for " + ty + " requires a -> return type and a body"));
    } else {
      const smap = xaeGenvStructs(genv);
      const rawret = head(tail(after));
      const rpair = xaeSplitRetRefinement(rawret, smap, btp);
      const ret = head(rpair);
      const rpred = tail(rpair);
      const rem = xaeSplitDefunCap(tail(tail(after)), new Map());
      const cinfo = xaeSplitContractsLoop(rem, null, null, null);
      const body = al_at(cinfo, 3n);
      const binds = xaeTraitCtrBinds(al_at(rec, 1n), params, null);
      const tctrs = ((al_len(rec) >= 7n) ? al_at(rec, 6n) : null);
      const _cc = xaeTraitChkCtrCapture(tctrs, al_at(rec, 1n), params, mlow, tname, ty, smap);
      const treqs = xaeTraitCtrPreds(tctrs, "requires", binds, null);
      const tens = xaeTraitCtrPreds(tctrs, "ensures", binds, null);
      const _ar = xaeImplChkArity(params, rec, mlow, tname, ty);
      const _pt = xaeImplChkParamTypes(params, al_at(rec, 1n), mlow, tname, ty, tp, tysym, smap, btp);
      const _rt = xaeImplChkType(ret, head(xaeSplitRetRefinement(al_at(rec, 2n), smap, btp)), ("method " + mlow), "must return", tname, ty, tp, tysym, smap, true, btp);
      const _r2 = xaeImplChkRetPred(rawret, al_at(rec, 2n), mlow, tname, ty, tp, tysym, smap, btp);
      const _ec = (
        al_truthy(xaeEffSameP(xaeDefunCapSpec(tail(tail(after))), al_at(rec, 3n)))
          ? true
          : xaeRaise(("Impl error: method " + mlow + " of trait " + tname + " for " + ty + " declares effects that differ from the trait"))
      );
      const pinfo = xaeParseParamsWithReqs(params, "impl method", smap, btp, new Map());
      const _rv = (
        (al_at(pinfo, 2n) >= 0n)
          ? xaeRaise(("Impl error: method " + mlow + " of trait " + tname + " cannot take &rest parameters"))
          : true
      );
      const reqs = append(al_at(pinfo, 1n), append(treqs, al_at(cinfo, 0n)));
      const ens = append(tens, append(al_at(cinfo, 1n), ((rpred === null) ? null : [rpred])));
      const decs = al_at(cinfo, 2n);
      const _bv = xaeValidateExprsTypes(body, smap, btp, new Map());
      const _qv = xaeValidateExprsTypes(reqs, smap, btp, new Map());
      const _ev = xaeValidateExprsTypes(ens, smap, btp, new Map());
      const _dv = xaeValidateExprsTypes(decs, smap, btp, new Map());
      const sh0 = xaeXatShadowParams(params, new Map(), btp, smap);
      const _au = xaeXatAuditDefParts(body, reqs, ens, decs, sh0, xaeXatDeclTyname(ret, btp, smap), smap, null);
      return xaeMakeCloTrc(
        al_at(pinfo, 0n),
        body,
        ((al_len(btp) === 0n) ? null : [cons(sym("__xa_tscope"), cons(btp, new Map()))]),
        genv,
        mlow,
        reqs,
        ens,
        decs,
        xaeOptPts(xaeParamsPtypes(params, btp, smap)),
        xaeRetMarker(ret, btp, smap),
        -1n,
        xaeCapsSpecMask(xaeDefunCapSpec(tail(tail(after))), new Map(), true)
      );
    }
  }
}

/**
 * Builds the method-name set of an impl and defines each method closure in the global binding map, rejecting
 * unknown method names and duplicate definitions.
 */
export function xaeImplMethodsLoop(dfs: unknown, trec: unknown, tname: string, ty: string, tysym: unknown, tp: string, btp: unknown, genv: unknown, acc: unknown): unknown {
  if ((dfs === null)) {
    return [acc, genv];
  } else if ((!pairp(dfs))) {
    return xaeRaise(("Impl error: malformed impl of trait " + tname + " for " + ty));
  } else {
    const dform = head(dfs);
    const mraw = (
      (pairp(dform) &&
        pairp(tail(dform)) &&
        symbolp(head(tail(dform))) &&
        (!(head(tail(dform)) === null)))
        ? stringDowncase(al_str(head(tail(dform))))
        : ""
    );
    const rec = (al_equal(mraw, "") ? null : xaeTraitMethodRec(al_at(trec, 2n), mraw));
    const mnm = ((rec === null) ? mraw : al_at(rec, 0n));
    if (al_equal(mraw, "")) {
      return xaeRaise(("Impl error: malformed method clause in impl of trait " + tname + " for " + ty));
    } else if ((rec === null)) {
      return xaeRaise(("Impl error: trait " + tname + " has no method " + mraw));
    } else if (acc.has(stringToSymbol(mnm))) {
      return xaeRaise(("Impl error: duplicate method " + mnm + " in impl of trait " + tname + " for " + ty));
    } else {
      const clo = xaeImplBuildMethod(dform, rec, tname, ty, tysym, tp, btp, genv);
      return xaeImplMethodsLoop(tail(dfs), trec, tname, ty, tysym, tp, btp, xaeEnvDefineGlobal(
        stringToSymbol(xaeXatImplName(tname, ty, mnm)),
        clo,
        xaeEnvDefineGlobal(xaeImplFnSym(tname, ty, mnm), clo, genv)
      ), mapPut(acc, stringToSymbol(mnm), true));
    }
  }
}

/** Substitutes the trait's type parameter inside the type of every `(name type)` parameter (never inside a name). */
export function xaeSubstParamTypes(ps: unknown, tp: string, tysym: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return reverse(acc);
  } else {
    const p = head(ps);
    return xaeSubstParamTypes(tail(ps), tp, tysym, cons(
      (
        (pairp(p) && pairp(tail(p)))
          ? cons(head(p), cons(xaeSubstTparam(head(tail(p)), tp, tysym), tail(tail(p))))
          : p
      ),
      acc
    ));
  }
}

/**
 * The impl clause a trait's default method stands for at one impl: `(def m <params> -> <ret> [eff] body ...)` with
 * the trait's type parameter bound to the impl target in its signature.
 */
export function xaeTraitDefaultForm(rec: unknown, tp: string, tysym: unknown): unknown {
  const dflt = al_at(rec, 7n);
  return append(
    [
      sym("def"),
      stringToSymbol(al_at(rec, 0n)),
      xaeSubstParamTypes(al_at(rec, 1n), tp, tysym, null),
      sym("->"),
      xaeSubstTparam(al_at(rec, 2n), tp, tysym)
    ],
    append(al_at(dflt, 0n), al_at(dflt, 1n))
  );
}

/**
 * Inherits every default method an impl omits: each is built as the impl's own clause (same checks, guards and
 * published names), and a method the impl defines overrides its default.
 */
export function xaeImplFillDefaults(ms: unknown, tname: string, ty: string, tysym: unknown, tp: string, btp: unknown, genv: unknown, tbl: unknown): unknown {
  if ((!pairp(ms))) {
    return [tbl, genv];
  } else {
    const rec = head(ms);
    const mnm = al_at(rec, 0n);
    if ((tbl.has(stringToSymbol(mnm)) || (al_len(rec) < 8n) || (!(vecp(al_at(rec, 7n)))))) {
      return xaeImplFillDefaults(tail(ms), tname, ty, tysym, tp, btp, genv, tbl);
    } else {
      const clo = xaeImplBuildMethod(xaeT21nDefaultForm(rec, tp, tysym, tname, ty, xaeGenvStructs(genv)), rec, tname, ty, tysym, tp, mapPut(btp, tp, true), genv);
      return xaeImplFillDefaults(tail(ms), tname, ty, tysym, tp, btp, xaeEnvDefineGlobal(
        stringToSymbol(xaeXatImplName(tname, ty, mnm)),
        clo,
        xaeEnvDefineGlobal(xaeImplFnSym(tname, ty, mnm), clo, genv)
      ), mapPut(tbl, stringToSymbol(mnm), true));
    }
  }
}

/** True when every method of a trait carries a default body, so an impl block may define none of them. */
export function xaeTraitAllDefaultP(ms: unknown): boolean {
  if ((!pairp(ms))) {
    return true;
  } else if (((al_len(head(ms)) >= 8n) && vecp(al_at(head(ms), 7n)))) {
    return xaeTraitAllDefaultP(tail(ms));
  } else {
    return null;
  }
}

/**
 * Rejects an impl whose target lacks an impl of a direct supertrait (each supertrait impl is itself checked against
 * its own supertraits, so the whole chain holds).
 */
export function xaeImplChkSupers(sups: unknown, tname: string, ty: string, smap: unknown): boolean {
  if ((!pairp(sups))) {
    return true;
  } else if ((xaeTraitResolveName(head(sups), ty, smap) === null)) {
    return xaeRaise(("Impl error: impl of trait " + tname + " for " + ty + " requires an impl of supertrait " + head(sups) + " for " + ty));
  } else {
    return xaeImplChkSupers(tail(sups), tname, ty, smap);
  }
}

/**
 * Records an impl whose supertraits must have impls once every top-level impl is registered (impls are evaluated in
 * source order, so the check is deferred to xae-impl-chk-pending and declaration order never matters).
 */
export function xaeImplDeferSupers(sups: unknown, tname: string, ty: string, smap: unknown): unknown {
  if ((!pairp(sups))) {
    return smap;
  } else {
    return mapPut(smap, sym("__xat_pending_sup"), cons([tname, ty, sups], al_map_get_or(smap, sym("__xat_pending_sup"), null)));
  }
}

/** End-of-load supertrait audit over every deferred impl, in source order. */
export function xaeImplChkPending(ps: unknown, smap: unknown): boolean {
  if ((!pairp(ps))) {
    return true;
  } else {
    xaeImplChkSupers(al_at(head(ps), 2n), al_at(head(ps), 0n), al_at(head(ps), 1n), smap);
    return xaeImplChkPending(tail(ps), smap);
  }
}

/** Picks elements from `xs` at 0-based indices `idxs` in order for index-mapped supertrait obligations. */
// local
function xaeT15PickIdxs(xs: unknown, idxs: unknown, acc: unknown): unknown {
  if ((!pairp(idxs))) {
    return reverse(acc);
  } else {
    return xaeT15PickIdxs(xs, tail(idxs), cons(xaeListNth(xs, head(idxs)), acc));
  }
}

/** True when `want` is in `trs` or in the transitive supertraits of any trait in `trs`. */
// local
function xaeT15TraitsCoverP(trs: unknown, want: string, smap: unknown, depth: bigint): boolean {
  if (((!pairp(trs)) || (depth > 16n))) {
    return null;
  } else if (al_equal(head(trs), want)) {
    return true;
  } else {
    const trec = xaeLookupTrait(head(trs), smap);
    const sups = (((!(trec === null)) && (al_len(trec) >= 4n)) ? al_at(trec, 3n) : null);
    if (al_truthy(xaeT15TraitsCoverP(sups, want, smap, al_wrap((depth + 1n))))) {
      return true;
    } else {
      return xaeT15TraitsCoverP(tail(trs), want, smap, depth);
    }
  }
}

/** Expands non-variable type aliases on a single target expression while leaving impl variables intact. */
// local
function xaeT15ExpandReqTy(ty: unknown, tpset: unknown, smap: unknown): unknown {
  if ((symbolp(ty) && (!(ty === null)) && tpset.has(stringDowncase(al_str(ty))))) {
    return ty;
  } else {
    return xaeExpandType(ty, smap, tpset, new Map(), new Map());
  }
}

/** Expands non-variable elements across a target tuple. */
// local
function xaeT15ExpandReqTuple(xs: unknown, tpset: unknown, smap: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return reverse(acc);
  } else {
    return xaeT15ExpandReqTuple(tail(xs), tpset, smap, cons(xaeT15ExpandReqTy(head(xs), tpset, smap), acc));
  }
}

/** True when every element of `xs` is a concrete symbol not in `tpset`. */
// local
function xaeT15AllConcSymsP(xs: unknown, tpset: unknown): boolean {
  if ((!pairp(xs))) {
    return true;
  } else if ((symbolp(head(xs)) && (!(head(xs) === null)) && (!tpset.has(stringDowncase(al_str(head(xs))))))) {
    return xaeT15AllConcSymsP(tail(xs), tpset);
  } else {
    return null;
  }
}

/** Binds constructor pattern variables `vars` to argument types `args` in `sub`. */
// local
function xaeT15BindPatVars(vars: unknown, args: unknown, sub: unknown): unknown {
  if (((!pairp(vars)) || (!pairp(args)))) {
    return sub;
  } else {
    return xaeT15BindPatVars(tail(vars), tail(args), mapPut(sub, head(vars), head(args)));
  }
}

/** Matches a registered impl pattern tuple `epats` against `req`, returning `(values ok sub)`. */
// local
function xaeT15MatchEpats(epats: unknown, req: unknown, tpset: unknown, smap: unknown, sub: unknown): unknown {
  if (((epats === null) && (req === null))) {
    return [true, sub];
  } else if (((epats === null) || (req === null))) {
    return [null, sub];
  } else {
    const pat = head(epats);
    const k = al_at(pat, 0n);
    const a = xaeT15ExpandReqTy(head(req), tpset, smap);
    if (al_eq(k, sym("var"))) {
      return xaeT15MatchEpats(tail(epats), tail(req), tpset, smap, mapPut(sub, al_at(pat, 1n), a));
    } else if (al_eq(k, sym("conc"))) {
      if ((symbolp(a) &&
        (!(a === null)) &&
        (!tpset.has(stringDowncase(al_str(a)))) &&
        al_equal(stringDowncase(al_str(a)), al_at(pat, 1n)))) {
        return xaeT15MatchEpats(tail(epats), tail(req), tpset, smap, sub);
      } else {
        return [null, sub];
      }
    } else if (al_eq(k, sym("ctor"))) {
      if ((pairp(a) &&
        al_truthy(xaeProperListP(a)) &&
        symbolp(head(a)) &&
        (!(head(a) === null)) &&
        al_equal(stringDowncase(al_str(head(a))), al_at(pat, 1n)) &&
        (xaeProperListLenLoop(tail(a), 0n) === xaeProperListLenLoop(al_at(pat, 2n), 0n)))) {
        return xaeT15MatchEpats(tail(epats), tail(req), tpset, smap, xaeT15BindPatVars(al_at(pat, 2n), tail(a), sub));
      } else {
        return [null, sub];
      }
    } else {
      return [null, sub];
    }
  }
}

/** Checks every trait in `trs` is entailed for single type `ty` under `tpset`/`cns`. */
// local
function xaeT15EntailTyTraitsP(trs: unknown, ty: unknown, tpset: unknown, cns: unknown, smap: unknown, depth: bigint): boolean {
  if ((!pairp(trs))) {
    return true;
  } else if (al_truthy(xaeT15EntailTupleP(head(trs), [ty], tpset, cns, smap, depth))) {
    return xaeT15EntailTyTraitsP(tail(trs), ty, tpset, cns, smap, depth);
  } else {
    return null;
  }
}

/** Checks every element constraint `(var tr ...)` of a matched parameterized impl against `sub`. */
// local
function xaeT15EntailCnsP(ecns: unknown, sub: unknown, tpset: unknown, cns: unknown, smap: unknown, depth: bigint): boolean {
  if ((!pairp(ecns))) {
    return true;
  } else if (al_truthy(xaeT15EntailTyTraitsP(tail(head(ecns)), (sub.get(head(head(ecns))) ?? null), tpset, cns, smap, depth))) {
    return xaeT15EntailCnsP(tail(ecns), sub, tpset, cns, smap, depth);
  } else {
    return null;
  }
}

/** Checks Wave-T11 parameterized impl element trait lists against constructor argument types. */
// local
function xaeT15EntailParArgsP(args: unknown, traitsList: unknown, tpset: unknown, cns: unknown, smap: unknown, depth: bigint): boolean {
  if (((!pairp(args)) || (!pairp(traitsList)))) {
    return true;
  } else if (al_truthy(xaeT15EntailTyTraitsP(head(traitsList), head(args), tpset, cns, smap, depth))) {
    return xaeT15EntailParArgsP(tail(args), tail(traitsList), tpset, cns, smap, depth);
  } else {
    return null;
  }
}

/** Searches T15 `__impl_pats` entries for a matching impl whose own element constraints hold under `tpset`/`cns`. */
// local
function xaeT15EntailPatsLoop(entries: unknown, req: unknown, tpset: unknown, cns: unknown, smap: unknown, depth: bigint): boolean {
  if ((!pairp(entries))) {
    return null;
  } else {
    const e = head(entries);
    const [ok, sub] = xaeT15MatchEpats(al_at(e, 1n), req, tpset, smap, new Map());
    if ((al_truthy(ok) &&
      al_truthy(xaeT15EntailCnsP(al_at(e, 2n), sub, tpset, cns, smap, al_wrap((depth + 1n)))))) {
      return true;
    } else {
      return xaeT15EntailPatsLoop(tail(entries), req, tpset, cns, smap, depth);
    }
  }
}

/** Lowercases concrete symbol elements into a list of strings for tuple-key lookup. */
// local
function xaeT15ReqSymStrs(xs: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return reverse(acc);
  } else {
    return xaeT15ReqSymStrs(tail(xs), cons(stringDowncase(al_str(head(xs))), acc));
  }
}

/** True when target tuple `req` implements trait `tr` under impl variables `tpset` and bounds `cns`. */
// local
function xaeT15EntailTupleP(tr: string, req: unknown, tpset: unknown, cns: unknown, smap: unknown, depth: bigint): boolean {
  if (((depth > 16n) || (!pairp(req)))) {
    return null;
  } else if ((tail(req) === null)) {
    const ty = xaeT15ExpandReqTy(head(req), tpset, smap);
    if ((symbolp(ty) && (!(ty === null)) && tpset.has(stringDowncase(al_str(ty))))) {
      return xaeT15TraitsCoverP(xaeTconTraitsOf(cns, stringDowncase(al_str(ty))), tr, smap, 0n);
    } else if ((symbolp(ty) && (!(ty === null)))) {
      return (
        (!(xaeTraitResolveName(tr, stringDowncase(al_str(ty)), smap) === null))
          ? true
          : xaeT15EntailPatsLoop(al_map_get_or(smap, stringToSymbol(("__impl_pats:" + tr)), null), [ty], tpset, cns, smap, depth)
      );
    } else if ((pairp(ty) && al_truthy(xaeProperListP(ty)) && symbolp(head(ty)) && (!(head(ty) === null)))) {
      const ctor = stringDowncase(al_str(head(ty)));
      const par = (smap.get(xaeImplParKey(tr, ctor)) ?? null);
      if (((!(par === null)) &&
        (xaeProperListLenLoop(al_at(par, 1n), 0n) === xaeProperListLenLoop(tail(ty), 0n)) &&
        al_truthy(xaeT15EntailParArgsP(tail(ty), al_at(par, 2n), tpset, cns, smap, al_wrap((depth + 1n)))))) {
        return true;
      } else {
        return xaeT15EntailPatsLoop(al_map_get_or(smap, stringToSymbol(("__impl_pats:" + tr)), null), [ty], tpset, cns, smap, depth);
      }
    } else {
      return null;
    }
  } else {
    const ereq = xaeT15ExpandReqTuple(req, tpset, smap, null);
    return al_or(
      (
        al_truthy(xaeT15AllConcSymsP(ereq, tpset))
          ? al_bool((!(xaeLookupImpl(tr, xaeT15TupleKey(xaeT15ReqSymStrs(ereq, null)), smap) === null)))
          : null
      ),
      () => xaeT15EntailPatsLoop(al_map_get_or(smap, stringToSymbol(("__impl_pats:" + tr)), null), ereq, tpset, cns, smap, depth)
    );
  }
}

/** Checks all index-mapped supertrait obligations of one Wave-T15 impl. */
// local
function xaeT15ChkPendingSupers(smaps: unknown, tname: string, targets: unknown, tpset: unknown, cns: unknown, smap: unknown): boolean {
  if ((!pairp(smaps))) {
    return true;
  } else {
    const sm = head(smaps);
    const slow = head(sm);
    const req = xaeT15PickIdxs(targets, tail(sm), null);
    if (al_truthy(xaeT15EntailTupleP(slow, req, tpset, cns, smap, 0n))) {
      return xaeT15ChkPendingSupers(tail(smaps), tname, targets, tpset, cns, smap);
    } else {
      return xaeRaise(("Impl error: " + ((tail(req) === null) ? ("type " + xaeFormatSexp(head(req))) : ("types " + xaeFormatSexp(req))) + " must implement supertrait " + slow + " required by " + tname));
    }
  }
}

/** Checks one associated type's declared trait bounds against the type an impl bound it to. */
// local
function xaeT15ChkOneAbound(bnds: unknown, anm: string, tname: string, key: string, bty: unknown, tpset: unknown, cns: unknown, smap: unknown): boolean {
  if ((!pairp(bnds))) {
    return true;
  } else if (al_truthy(xaeT15EntailTupleP(head(bnds), [bty], tpset, cns, smap, 0n))) {
    return xaeT15ChkOneAbound(tail(bnds), anm, tname, key, bty, tpset, cns, smap);
  } else {
    return xaeRaise(("Impl error: associated type " + anm + " of impl of trait " + tname + " for " + key + " is bound to " + xaeFormatSexp(bty) + ", which does not implement its bound " + head(bnds)));
  }
}

/** Checks all declared associated-type bounds for one Wave-T15 impl. */
// local
function xaeT15ChkPendingAbounds(assocs: unknown, tname: string, key: string, abinds: unknown, tpset: unknown, cns: unknown, smap: unknown): boolean {
  if ((!pairp(assocs))) {
    return true;
  } else {
    const a = head(assocs);
    const anm = al_at(a, 0n);
    const bnds = al_at(a, 1n);
    const bty = (abinds.has(anm) ? (abinds.get(anm) ?? null) : (abinds.get(xaeBaseName(anm)) ?? null));
    if ((pairp(bnds) && (!(bty === null)))) {
      xaeT15ChkOneAbound(bnds, anm, tname, key, bty, tpset, cns, smap);
    } else {
      true;
    }
    return xaeT15ChkPendingAbounds(tail(assocs), tname, key, abinds, tpset, cns, smap);
  }
}

/** End-of-load audit verifying index-mapped supertraits and associated-type bounds for every Wave-T15 impl. */
export function xaeT15ChkPending(ps: unknown, smap: unknown): boolean {
  if ((!pairp(ps))) {
    return true;
  } else {
    const p = head(ps);
    const tname = al_at(p, 0n);
    const key = al_at(p, 1n);
    const targets = al_at(p, 2n);
    const tpset = al_at(p, 3n);
    const cns = al_at(p, 4n);
    const abinds = al_at(p, 5n);
    const trec = al_at(p, 6n);
    const smaps = ((al_len(trec) >= 7n) ? al_at(trec, 6n) : null);
    const assocs = xaeT15TrecAssocs(trec);
    xaeT15ChkPendingSupers(smaps, tname, targets, tpset, cns, smap);
    xaeT15ChkPendingAbounds(assocs, tname, key, abinds, tpset, cns, smap);
    return xaeT15ChkPending(tail(ps), smap);
  }
}

/**
 * Shared tail of plain and parameterized impls: method clauses, inherited defaults, completeness, then registration
 * of the method table (and of a parameterized impl's element constraints `par`) plus the deferred supertrait audit.
 */
export function xaeImplFinish(dfs: unknown, trec: unknown, tname: string, ty: string, tysym: unknown, btp: unknown, par: unknown, genv: unknown): unknown {
  const smap = xaeGenvStructs(genv);
  const _nm = (
    ((!pairp(dfs)) && (!(al_truthy(xaeTraitAllDefaultP(al_at(trec, 2n))))))
      ? xaeRaise(("Impl error: impl of trait " + tname + " for " + ty + " defines no methods"))
      : true
  );
  const [tbl, g1] = xaeImplMethodsLoop(dfs, trec, tname, ty, tysym, al_at(trec, 1n), btp, genv, new Map());
  const [tbl2, g2] = xaeImplFillDefaults(al_at(trec, 2n), tname, ty, tysym, al_at(trec, 1n), btp, g1, tbl);
  const _cc = xaeImplChkComplete(al_at(trec, 2n), tbl2, tname, ty);
  const s2 = xaeImplDeferSupers(((al_len(trec) >= 4n) ? al_at(trec, 3n) : null), tname, ty, mapPut(xaeGenvStructs(g2), xaeImplKey(tname, ty), tbl2));
  return [stringToSymbol((tname + "/" + ty)), xaeGenvWithStructs(g2, ((par === null) ? s2 : mapPut(s2, xaeImplParKey(tname, ty), par)))];
}

/** Rejects an impl that omits any method the trait declares. */
export function xaeImplChkComplete(ms: unknown, tbl: unknown, tname: string, ty: string): unknown {
  if ((!pairp(ms))) {
    return true;
  } else if ((!(tbl.has(stringToSymbol(al_at(head(ms), 0n)))))) {
    return xaeRaise(("Impl error: impl of trait " + tname + " for " + ty + " is missing method " + al_at(head(ms), 0n)));
  } else {
    return xaeImplChkComplete(tail(ms), tbl, tname, ty);
  }
}

/**
 * Evaluates an `(impl (Trait Type) (def m ...) ...)` declaration: validates the target type, rejects duplicate or
 * unknown traits, checks every method against the trait signature, and registers the impl for dispatch. The
 * parameterized `(impl ((a Ord) ...) (Trait (Ctor a ...)) ...)` shape is handled by xae-eval-impl-par. A structural
 * record target is rejected first, with the compiler's wording, whichever shape the impl has.
 */
export function xaeEvalImpl(args: unknown, genv: unknown): unknown {
  if (al_truthy((() => {
    xaeT15rChkRecTargets(args, xaeGenvStructs(genv));
    return null;
  })())) {
    return null;
  } else if (al_truthy(xaeT18bImplNeedsP(args, xaeGenvStructs(genv)))) {
    return xaeT18bEvalImpl(args, genv);
  } else if (al_truthy(xaeT15ImplNeedsMpP(args, xaeGenvStructs(genv)))) {
    return xaeT15EvalImpl(args, genv);
  } else if ((al_truthy(xaeImplParFormP(args)) &&
    (!(al_truthy(xaeImplPlainHdrP(head(args), xaeGenvStructs(genv))))))) {
    return xaeEvalImplPar(args, genv);
  } else if (((!pairp(args)) ||
    (!al_truthy(xaeProperListP(args))) ||
    (!pairp(head(args))) ||
    (!(xaeProperListLenLoop(head(args), 0n) === 2n)) ||
    (!symbolp(head(head(args)))) ||
    (head(head(args)) === null))) {
    return xaeRaise("Impl error: expected (impl (Trait Type) (def method ((x Type) ...) -> R body ...) ...)");
  } else {
    const smap = xaeGenvStructs(genv);
    const tname = stringDowncase(al_str(head(head(args))));
    const tysym = head(tail(head(args)));
    const tyok = (symbolp(tysym) && al_bool((!(tysym === null))));
    const ty = (al_truthy(tyok) ? stringDowncase(al_str(tysym)) : "");
    const trec = xaeLookupTrait(tname, smap);
    if ((trec === null)) {
      return xaeRaise(("Impl error: unknown trait " + tname));
    } else if ((!al_truthy(tyok))) {
      return xaeRaise(("Impl error: invalid target type " + xaeFormatSexp(tysym) + " for trait " + tname));
    } else if ((!(al_truthy(xaeImplTargetOkP(ty, smap))))) {
      return xaeRaise(("Impl error: invalid target type " + ty + " for trait " + tname));
    } else if ((!(xaeLookupImpl(tname, ty, smap) === null))) {
      return xaeRaise(("Impl error: duplicate impl of trait " + tname + " for " + ty));
    } else {
      return xaeImplFinish(tail(args), trec, tname, ty, tysym, new Map(), null, genv);
    }
  }
}

/**
 * Recognizes a parameterized impl using the shared Section 2.2 rule: the second element is a proper list
 * whose head is a symbol whose base name is none of def/defun/def-/defun-local and is not a keyword.
 */
export function xaeImplParFormP(args: unknown): boolean {
  return xaeT15ImplParFormP(args);
}

/**
 * Recognizes a plain `(KnownTrait Type)` impl header, so a malformed plain impl whose first method clause happens to
 * look like a `(Trait (Ctor a))` header still reports the plain impl's own diagnostic.
 */
export function xaeImplPlainHdrP(h: unknown, smap: unknown): boolean {
  return (
    pairp(h) &&
    (
      al_bool((xaeProperListLenLoop(h, 0n) === 2n)) &&
      (
        symbolp(head(h)) &&
        (
          al_bool((!(head(h) === null))) &&
          (
            symbolp(head(tail(h))) &&
            (
              al_bool((!(head(tail(h)) === null))) &&
              al_bool((!(xaeLookupTrait(stringDowncase(al_str(head(h))), smap) === null)))
            )
          )
        )
      )
    )
  );
}

/**
 * Kind and type-argument count of a parameterized impl's type constructor: list, vec, pvec, the option `?` and pair
 * are built in (the compiler's `xa-tr-ctor-arity`), any other name must be a declared generic struct or data type;
 * (values "" 0) when it is none of them.
 */
export function xaeImplParCtor(ctor: string, smap: unknown): unknown {
  if ((al_equal(ctor, "list") ||
    al_equal(ctor, "vec") ||
    al_equal(ctor, "pvec") ||
    al_equal(ctor, "?"))) {
    return [ctor, 1n];
  } else if (al_equal(ctor, "pair")) {
    return [ctor, 2n];
  } else if ((((!((smap.get(stringToSymbol(("__stype:" + ctor))) ?? null) === null)) ||
      (!((smap.get(stringToSymbol(("__dtype:" + ctor))) ?? null) === null))) &&
    numberp(xaeLookupTdeclArity(ctor, smap)) &&
    (xaeLookupTdeclArity(ctor, smap) > 0n))) {
    return ["user", xaeLookupTdeclArity(ctor, smap)];
  } else {
    return ["", 0n];
  }
}

/** Rejects a constraint naming an undeclared trait in a parameterized impl's type-parameter list. */
export function xaeImplParChkCons(cns: unknown, tname: string, key: string, smap: unknown): boolean {
  if ((!pairp(cns))) {
    return true;
  } else {
    const bad = xaeImplFirstUnknownTrait(tail(head(cns)), smap);
    if ((bad === null)) {
      return xaeImplParChkCons(tail(cns), tname, key, smap);
    } else {
      return xaeRaise(("Impl error: unknown trait " + bad + " in constraint on type parameter " + head(head(cns)) + " of impl " + tname + " for " + key));
    }
  }
}

/** First trait of a list that is not declared, or nil. */
export function xaeImplFirstUnknownTrait(trs: unknown, smap: unknown): unknown {
  if ((!pairp(trs))) {
    return null;
  } else if ((xaeLookupTrait(head(trs), smap) === null)) {
    return head(trs);
  } else {
    return xaeImplFirstUnknownTrait(tail(trs), smap);
  }
}

/**
 * Validates the type arguments of a parameterized impl target, each a distinct impl type parameter (an effect
 * argument such as `!e` is erased and binds nothing), returning the per-position parameter names ("" for effects).
 */
export function xaeImplParTargs(targs: unknown, tpset: unknown, tname: string, key: string, seen: unknown, acc: unknown): unknown {
  if ((!pairp(targs))) {
    return reverse(acc);
  } else {
    const a = head(targs);
    if (al_truthy(xaeEffSymShapeP(a))) {
      return xaeImplParTargs(tail(targs), tpset, tname, key, seen, cons("", acc));
    } else if ((symbolp(a) &&
      (!(a === null)) &&
      tpset.has(stringDowncase(al_str(a))) &&
      (!seen.has(stringDowncase(al_str(a)))))) {
      const nm = stringDowncase(al_str(a));
      return xaeImplParTargs(tail(targs), tpset, tname, key, mapPut(seen, nm, true), cons(nm, acc));
    } else {
      return xaeRaise(("Impl error: type argument " + xaeFormatSexp(a) + " of the target of impl " + tname + " for " + key + " must be a distinct type parameter of the impl"));
    }
  }
}

/** Rejects a parameterized impl type parameter that its target type never mentions (nothing could bind it). */
export function xaeImplParChkUsed(tps: unknown, names: unknown, tname: string, key: string): boolean {
  if ((!pairp(tps))) {
    return true;
  } else if (al_truthy(xaeEffMemberP(head(tps), names))) {
    return xaeImplParChkUsed(tail(tps), names, tname, key);
  } else {
    return xaeRaise(("Impl error: type parameter " + head(tps) + " of impl " + tname + " for " + key + " does not appear in its target type"));
  }
}

/** Constraint traits of each target position (nil for an unconstrained parameter or an effect argument). */
export function xaeImplParTraits(names: unknown, cns: unknown, acc: unknown): unknown {
  if ((!pairp(names))) {
    return reverse(acc);
  } else {
    return xaeImplParTraits(tail(names), cns, cons((al_equal(head(names), "") ? null : xaeTconTraitsOf(cns, head(names))), acc));
  }
}

/**
 * Evaluates a Wave-T11 parameterized impl `(impl ((a Ord) ...) (Trait (Ctor a ...)) defs ...)`. The impl is keyed by
 * its type constructor (list, vec, pair or a generic struct/ADT), so a second impl of the same trait for the same
 * constructor (parameterized or not) is the duplicate-impl coherence error. Each dispatch validates the elements
 * the constrained positions hold against their traits (xae-trait-par-chk); an empty container is vacuously valid.
 */
export function xaeEvalImplPar(args: unknown, genv: unknown): unknown {
  const smap = xaeGenvStructs(genv);
  const hdr = head(tail(args));
  const tname = stringDowncase(al_str(head(hdr)));
  const tysym = head(tail(hdr));
  const trec = xaeLookupTrait(tname, smap);
  if ((trec === null)) {
    return xaeRaise(("Impl error: unknown trait " + tname));
  } else if (((!al_truthy(xaeProperListP(tysym))) || (!symbolp(head(tysym))) || (head(tysym) === null))) {
    return xaeRaise(("Impl error: invalid target type " + xaeFormatSexp(tysym) + " for trait " + tname));
  } else {
    const key = stringDowncase(al_str(head(tysym)));
    const [kind, arity] = xaeImplParCtor(key, smap);
    const [tps, eps, cns, _wc] = xaeParseFnTparamsLoop(head(args), ("impl " + tname), new Map(), null, null, null);
    if (al_equal(kind, "")) {
      return xaeRaise(("Impl error: invalid target type " + xaeFormatSexp(tysym) + " for trait " + tname));
    } else if (pairp(eps)) {
      return xaeRaise(("Impl error: effect parameters are not supported in the type parameters of impl " + tname + " for " + key));
    } else if ((tps === null)) {
      return xaeRaise(("Impl error: parameterized impl of trait " + tname + " for " + key + " declares no type parameters"));
    } else if ((!(xaeProperListLenLoop(tail(tysym), 0n) === arity))) {
      return xaeRaise(("Impl error: target type " + xaeFormatSexp(tysym) + " of impl " + tname + " expects " + al_str(arity) + " type arguments"));
    } else if ((!(xaeLookupImpl(tname, key, smap) === null))) {
      return xaeRaise(("Impl error: duplicate impl of trait " + tname + " for " + key));
    } else {
      const _cv = xaeImplParChkCons(cns, tname, key, smap);
      const tpset = xaeTparamSet(tps, new Map());
      const names = xaeImplParTargs(tail(tysym), tpset, tname, key, new Map(), null);
      const _us = xaeImplParChkUsed(tps, names, tname, key);
      const par = [kind, names, xaeImplParTraits(names, cns, null)];
      return xaeImplFinish(tail(tail(args)), trec, tname, key, tysym, tpset, par, genv);
    }
  }
}

/** Collects the parameter names a constrained generic header declares with exactly one type parameter. */
export function xaeTconParamsOf(ps: unknown, tp: string, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return reverse(acc);
  } else {
    const p = head(ps);
    return xaeTconParamsOf(tail(ps), tp, (
      (pairp(p) &&
        symbolp(head(p)) &&
        (!(head(p) === null)) &&
        pairp(tail(p)) &&
        symbolp(head(tail(p))) &&
        (!(head(tail(p)) === null)) &&
        al_equal(stringDowncase(al_str(head(tail(p)))), tp))
        ? cons(head(p), acc)
        : acc
    ));
  }
}

/**
 * Builds the runtime spec `((tp (trait ...) (param ...)) ...)` a constrained generic checks on entry, skipping
 * constraints whose type parameter types no parameter (nothing observable to check).
 */
export function xaeTconSpec(cs: unknown, params: unknown, acc: unknown): unknown {
  if ((!pairp(cs))) {
    return reverse(acc);
  } else {
    const c = head(cs);
    const names = xaeTconParamsOf(params, head(c), null);
    return xaeTconSpec(tail(cs), params, ((names === null) ? acc : cons([head(c), tail(c), names], acc)));
  }
}

/** Rejects a constrained generic header naming a trait that is not declared. */
export function xaeValidateConstraintTraits(traits: unknown, tp: string, fname: string, smap: unknown): unknown {
  if ((!pairp(traits))) {
    return true;
  } else if ((xaeLookupTrait(head(traits), smap) === null)) {
    return xaeRaise(("Type error: unknown trait " + head(traits) + " in constraint on type parameter " + tp + " of " + fname));
  } else {
    return xaeValidateConstraintTraits(tail(traits), tp, fname, smap);
  }
}

/** Validates every trait constraint of a def/defun header against the declared traits. */
export function xaeValidateConstraints(cs: unknown, fname: string, smap: unknown): unknown {
  if ((!pairp(cs))) {
    return true;
  } else {
    xaeValidateConstraintTraits(tail(head(cs)), head(head(cs)), fname, smap);
    return xaeValidateConstraints(tail(cs), fname, smap);
  }
}

/**
 * Rejects a constrained generic call whose concrete type implements none of the required traits (an int or num
 * impl covers a narrower numeric type under the most-specific-impl rule).
 */
export function xaeTconChkTraits(traits: unknown, tp: string, ty: string, smap: unknown): unknown {
  if ((!pairp(traits))) {
    return true;
  } else if ((xaeTraitResolveName(head(traits), ty, smap) === null)) {
    return xaeRaise(("Type error: type " + ty + " does not implement trait " + head(traits) + " (required by type parameter " + tp + ")"));
  } else {
    return xaeTconChkTraits(tail(traits), tp, ty, smap);
  }
}

/** Collects the values the calling frame binds to the parameters declared with one constrained type parameter. */
export function xaeTconArgVals(names: unknown, lenv: unknown, acc: unknown): unknown {
  if ((!pairp(names))) {
    return reverse(acc);
  } else {
    const ent = xaeLenvFind(head(names), lenv);
    return xaeTconArgVals(tail(names), lenv, ((ent === null) ? acc : cons(tail(ent), acc)));
  }
}

/**
 * Type key one argument binds a constrained type parameter to: the impl its first trait selects, else its own
 * runtime type name.
 */
export function xaeTconBindKey(v: unknown, traits: unknown, smap: unknown): string {
  const k = (pairp(traits) ? xaeTraitResolveVal(head(traits), v, smap) : null);
  if ((k === null)) {
    return xaeTraitValTyname(v, smap);
  } else {
    return k;
  }
}

/**
 * Resolves the single type a constrained type parameter is bound to in this call, joining fixnum and BigInt
 * arguments to int and rejecting a call that binds the parameter to two types that do not join.
 */
export function xaeTconBindLoop(vals: unknown, traits: unknown, tp: string, smap: unknown, found: string): string {
  if ((!pairp(vals))) {
    return found;
  } else {
    const k = xaeTconBindKey(head(vals), traits, smap);
    const j = (al_equal(found, "") ? k : xaeTynameJoin(found, k));
    if (al_equal(j, "")) {
      return xaeRaise(("Type error: type parameter " + tp + " is bound to both " + found + " and " + k + " in the same call"));
    } else {
      return xaeTconBindLoop(tail(vals), traits, tp, smap, j);
    }
  }
}

/**
 * Checks every argument bound to one constrained type parameter against each required trait, including the
 * element constraints of a parameterized impl it selects.
 */
export function xaeTconValsChk(vals: unknown, traits: unknown, tp: string, smap: unknown): boolean {
  if ((!pairp(vals))) {
    return true;
  } else {
    xaeTconValTraitsChk(head(vals), traits, tp, smap);
    return xaeTconValsChk(tail(vals), traits, tp, smap);
  }
}

/** Checks one argument against each trait a constrained type parameter requires. */
export function xaeTconValTraitsChk(v: unknown, traits: unknown, tp: string, smap: unknown): boolean {
  if ((!pairp(traits))) {
    return true;
  } else {
    const k = xaeTraitResolveVal(head(traits), v, smap);
    if ((k === null)) {
      return xaeRaise(("Type error: type " + xaeTraitValTyname(v, smap) + " does not implement trait " + head(traits) + " (required by type parameter " + tp + ")"));
    } else {
      xaeTraitParChk(head(traits), k, v, smap);
      return xaeTconValTraitsChk(v, tail(traits), tp, smap);
    }
  }
}

/** Checks one constrained type parameter of the calling frame: a consistent binding first, then its traits. */
export function xaeTconCheckOne(ent: unknown, lenv: unknown, genv: unknown): unknown {
  const smap = xaeGenvStructs(genv);
  const vals = xaeTconArgVals(nth(2n, ent), lenv, null);
  const _b = xaeTconBindLoop(vals, head(tail(ent)), head(ent), smap, "");
  return xaeTconValsChk(vals, head(tail(ent)), head(ent), smap);
}

/** Verifies every trait constraint of a constrained generic call before its body runs. */
export function xaeTconCheck(spec: unknown, lenv: unknown, genv: unknown): unknown {
  if ((!pairp(spec))) {
    return true;
  } else {
    xaeTconCheckOne(head(spec), lenv, genv);
    return xaeTconCheck(tail(spec), lenv, genv);
  }
}

/** Reads the trait list of one type parameter from a parsed constraint list. */
export function xaeTconTraitsOf(cs: unknown, tp: string): unknown {
  if ((!pairp(cs))) {
    return null;
  } else if (al_equal(head(head(cs)), tp)) {
    return tail(head(cs));
  } else {
    return xaeTconTraitsOf(tail(cs), tp);
  }
}

/** Tests whether a trait name appears in a constraint's trait list. */
export function xaeTconHasTraitP(tr: string, xs: unknown): boolean {
  if ((!pairp(xs))) {
    return null;
  } else if (al_equal(head(xs), tr)) {
    return true;
  } else {
    return xaeTconHasTraitP(tr, tail(xs));
  }
}

/** Transitive supertrait closure of a trait list, deduplicated: a `(a Ord)` constraint grants every trait Ord inherits. */
export function xaeTraitClosure(todo: unknown, smap: unknown, acc: unknown): unknown {
  if ((!pairp(todo))) {
    return reverse(acc);
  } else if (al_truthy(xaeEffMemberP(head(todo), acc))) {
    return xaeTraitClosure(tail(todo), smap, acc);
  } else {
    const trec = xaeLookupTrait(head(todo), smap);
    return xaeTraitClosure(append(((vecp(trec) && (al_len(trec) >= 4n)) ? al_at(trec, 3n) : null), tail(todo)), smap, cons(head(todo), acc));
  }
}

/**
 * Maps each parameter whose declared type is a generic type parameter to `(tparam . traits)` for the audit below,
 * the traits being the transitive supertrait closure of the declared constraints.
 */
export function xaeTcallPmap(ps: unknown, tpset: unknown, cs: unknown, smap: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return acc;
  } else {
    const p = head(ps);
    return xaeTcallPmap(tail(ps), tpset, cs, smap, (
      (pairp(p) &&
        symbolp(head(p)) &&
        (!(head(p) === null)) &&
        pairp(tail(p)) &&
        symbolp(head(tail(p))) &&
        (!(head(tail(p)) === null)) &&
        tpset.has(stringDowncase(al_str(head(tail(p))))))
        ? (() => {
          const tp = stringDowncase(al_str(head(tail(p))));
          return mapPut(acc, stringDowncase(al_str(head(p))), cons(tp, xaeTraitClosure(xaeTconTraitsOf(cs, tp), smap, null)));
        })()
        : acc
    ));
  }
}

/** Removes let/let* /par-let binder names from the trait-call audit scope. */
export function xaeTcallDropLet(bnds: unknown, pmap: unknown): unknown {
  if ((!pairp(bnds))) {
    return pmap;
  } else {
    const b = head(bnds);
    return xaeTcallDropLet(tail(bnds), ((!pairp(b)) ? pmap : ((symbolp(head(b)) && (!(head(b) === null))) ? mapDel(pmap, stringDowncase(al_str(head(b)))) : ((pairp(head(b)) && symbolp(head(head(b))) && (!(head(head(b)) === null))) ? mapDel(pmap, stringDowncase(al_str(head(head(b))))) : pmap))));
  }
}

/** Removes lambda/bind/mv-let binder names from the trait-call audit scope. */
export function xaeTcallDropParams(ps: unknown, pmap: unknown): unknown {
  if ((!pairp(ps))) {
    return pmap;
  } else {
    const p = head(ps);
    return xaeTcallDropParams(tail(ps), ((symbolp(p) && (!(p === null))) ? mapDel(pmap, stringDowncase(al_str(p))) : ((pairp(p) && symbolp(head(p)) && (!(head(p) === null))) ? mapDel(pmap, stringDowncase(al_str(head(p)))) : pmap)));
  }
}

/**
 * Rejects a trait method applied to a value whose declared type is a type parameter the header does not constrain
 * with that trait: no instantiation could pick an impl, so the typechecker rejects it and so does the evaluator.
 */
export function xaeTcallChkArgs(args: unknown, hn: string, tr: string, pmap: unknown): unknown {
  if ((!pairp(args))) {
    return true;
  } else {
    const a = head(args);
    const ent = ((symbolp(a) && (!(a === null))) ? (pmap.get(stringDowncase(al_str(a))) ?? null) : null);
    if (((!(ent === null)) && (xaeTconHasTraitP(tr, tail(ent)) === null))) {
      return xaeRaise(("Type error: type parameter " + head(ent) + " lacks required trait constraint " + tr));
    } else {
      return xaeTcallChkArgs(tail(args), hn, tr, pmap);
    }
  }
}

/** Audits one call head: only a registered trait method can make its arguments an unconstrained trait call. */
export function xaeTcallChkCall(hn: string, args: unknown, pmap: unknown, smap: unknown): unknown {
  const tr = xaeTraitOfMethod(hn, smap);
  if ((tr === null)) {
    return true;
  } else {
    return xaeTcallChkArgs(args, hn, tr, pmap);
  }
}

/** Walks a list of body forms for unconstrained trait calls. */
export function xaeTcallWalk(forms: unknown, pmap: unknown, smap: unknown): unknown {
  if ((!pairp(forms))) {
    return true;
  } else {
    xaeTcallWalkOne(head(forms), pmap, smap);
    return xaeTcallWalk(tail(forms), pmap, smap);
  }
}

/** Walks `let` / `par-let` binding RHS forms under outer `pmap`, then returns `pmap` with bound names dropped. */
export function xaeTcallWalkLetBnds(bnds: unknown, pmap: unknown, bmap: unknown, isStar: unknown, smap: unknown): unknown {
  if ((!pairp(bnds))) {
    return bmap;
  } else {
    const b = head(bnds);
    const rhs = ((pairp(b) && pairp(tail(b))) ? tail(b) : null);
    const _r = ((rhs === null) ? true : xaeTcallWalk(rhs, (al_truthy(isStar) ? bmap : pmap), smap));
    const nbmap = xaeTcallDropLet([b], bmap);
    return xaeTcallWalkLetBnds(tail(bnds), pmap, nbmap, isStar, smap);
  }
}

/** Walks `cond` clauses as expression lists rather than calls. */
export function xaeTcallWalkCond(cls: unknown, pmap: unknown, smap: unknown): unknown {
  if ((!pairp(cls))) {
    return true;
  } else {
    if (pairp(head(cls))) {
      xaeTcallWalk(head(cls), pmap, smap);
    } else {
      true;
    }
    return xaeTcallWalkCond(tail(cls), pmap, smap);
  }
}

/** Walks `case` clause bodies without mistaking datum keys for calls. */
export function xaeTcallWalkCase(cls: unknown, pmap: unknown, smap: unknown): unknown {
  if ((!pairp(cls))) {
    return true;
  } else {
    if (pairp(head(cls))) {
      xaeTcallWalk(tail(head(cls)), pmap, smap);
    } else {
      true;
    }
    return xaeTcallWalkCase(tail(cls), pmap, smap);
  }
}

/** Removes every pattern-bound variable (skipping quoted data, wildcards, and ADT constructors) from `pmap`. */
export function xaeTcallDropPatLoop(pat: unknown, pmap: unknown, smap: unknown): unknown {
  if (((pat === null) || al_eq(pat, true) || numberp(pat) || stringp(pat))) {
    return pmap;
  } else if (symbolp(pat)) {
    const s = stringDowncase(al_str(pat));
    if ((al_equal(s, "_") ||
      al_equal(s, "nil") ||
      al_equal(s, "t") ||
      (!(xaeDvarLookup(pat, smap) === null)))) {
      return pmap;
    } else {
      return mapDel(pmap, s);
    }
  } else if (pairp(pat)) {
    if ((symbolp(head(pat)) &&
      (!(head(pat) === null)) &&
      al_truthy((() => {
        const h = stringDowncase(al_str(head(pat)));
        return (al_equal(h, "quote") || (al_equal(h, "quasiquote") || al_equal(h, "__xa_vec_lit")));
      })()))) {
      return pmap;
    } else {
      return xaeTcallDropPatLoop(tail(pat), xaeTcallDropPatLoop(head(pat), pmap, smap), smap);
    }
  } else {
    return pmap;
  }
}

/** Drops pattern-bound names of a match/recv-match arm (`else` catch-all binds nothing). */
export function xaeTcallDropPat(pat: unknown, pmap: unknown, smap: unknown): unknown {
  if ((symbolp(pat) && (!(pat === null)) && al_equal(stringDowncase(al_str(pat)), "else"))) {
    return pmap;
  } else {
    return xaeTcallDropPatLoop(pat, pmap, smap);
  }
}

/** Audits `match` / `recv-match` arms, dropping each clause's pattern binders for its guard and body. */
export function xaeTcallWalkMatchCls(cls: unknown, isRecv: boolean, pmap: unknown, smap: unknown): unknown {
  if ((!pairp(cls))) {
    return true;
  } else {
    const c = head(cls);
    if (pairp(c)) {
      const pat = head(c);
      const crem = tail(c);
      if ((al_truthy(isRecv) &&
        pairp(pat) &&
        symbolp(head(pat)) &&
        (!(head(pat) === null)) &&
        al_equal(stringDowncase(al_str(head(pat))), ":after"))) {
        xaeTcallWalk(tail(pat), pmap, smap);
        xaeTcallWalk(crem, pmap, smap);
      } else {
        const pm2 = xaeTcallDropPat(pat, pmap, smap);
        if ((pairp(crem) &&
          symbolp(head(crem)) &&
          (!(head(crem) === null)) &&
          al_equal(stringDowncase(al_str(head(crem))), ":when") &&
          pairp(tail(crem)))) {
          xaeTcallWalkOne(head(tail(crem)), pm2, smap);
          xaeTcallWalk(tail(tail(crem)), pm2, smap);
        } else {
          xaeTcallWalk(crem, pm2, smap);
        }
      }
    } else {
      true;
    }
    return xaeTcallWalkMatchCls(tail(cls), isRecv, pmap, smap);
  }
}

/** Audits depth-0 unquote holes inside a quasiquote template for unconstrained trait-method calls. */
export function xaeTcallWalkQq(q: unknown, depth: bigint, pmap: unknown, smap: unknown): unknown {
  if ((!pairp(q))) {
    return true;
  } else if ((symbolp(head(q)) && (!(head(q) === null)) && pairp(tail(q)) && (tail(tail(q)) === null))) {
    const hn = stringDowncase(al_str(head(q)));
    if ((al_equal(hn, "unquote") || al_equal(hn, "unquote-splicing"))) {
      if ((depth === 0n)) {
        return xaeTcallWalkOne(head(tail(q)), pmap, smap);
      } else {
        return xaeTcallWalkQq(head(tail(q)), al_wrap((depth - 1n)), pmap, smap);
      }
    } else if (al_equal(hn, "quasiquote")) {
      return xaeTcallWalkQq(head(tail(q)), al_wrap((depth + 1n)), pmap, smap);
    } else {
      xaeTcallWalkQq(head(q), depth, pmap, smap);
      return xaeTcallWalkQq(tail(q), depth, pmap, smap);
    }
  } else {
    xaeTcallWalkQq(head(q), depth, pmap, smap);
    return xaeTcallWalkQq(tail(q), depth, pmap, smap);
  }
}

/**
 * Walks one body form, auditing initializers, RHSes, scrutinees, and unquoted quasiquote holes in their true
 * lexical scope and dropping names rebound by let/let* /par-let/lambda/bind/mv-let/match/recv-match.
 */
export function xaeTcallWalkOne(f: unknown, pmap: unknown, smap: unknown): unknown {
  if ((al_len(pmap) === 0n)) {
    return true;
  } else if ((!pairp(f))) {
    return true;
  } else if ((!al_truthy(xaeProperListP(f)))) {
    return true;
  } else if ((!(symbolp(head(f)) && (!(head(f) === null))))) {
    return xaeTcallWalk(f, pmap, smap);
  } else {
    const hn = stringDowncase(al_str(head(f)));
    const rest = tail(f);
    if (al_equal(hn, "quote")) {
      return true;
    } else if (al_equal(hn, "pack-dyn")) {
      if ((pairp(rest) && pairp(tail(rest)))) {
        return xaeTcallWalkOne(head(tail(rest)), pmap, smap);
      } else {
        return true;
      }
    } else if (al_equal(hn, "quasiquote")) {
      if (pairp(rest)) {
        return xaeTcallWalkQq(head(rest), 0n, pmap, smap);
      } else {
        return true;
      }
    } else if (al_equal(hn, "match")) {
      if (pairp(rest)) {
        xaeTcallWalkOne(head(rest), pmap, smap);
        return xaeTcallWalkMatchCls(tail(rest), null, pmap, smap);
      } else {
        return true;
      }
    } else if (al_equal(hn, "recv-match")) {
      return xaeTcallWalkMatchCls(rest, true, pmap, smap);
    } else if (al_equal(hn, "case")) {
      if (pairp(rest)) {
        xaeTcallWalkOne(head(rest), pmap, smap);
        return xaeTcallWalkCase(tail(rest), pmap, smap);
      } else {
        return true;
      }
    } else if (al_equal(hn, "cond")) {
      return xaeTcallWalkCond(rest, pmap, smap);
    } else if ((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let"))) {
      if (pairp(rest)) {
        const bmap = xaeTcallWalkLetBnds(head(rest), pmap, pmap, al_equal(hn, "let*"), smap);
        return xaeTcallWalk(tail(rest), bmap, smap);
      } else {
        return true;
      }
    } else if ((al_equal(hn, "bind") || al_equal(hn, "mv-let"))) {
      if ((pairp(rest) && pairp(tail(rest)))) {
        xaeTcallWalkOne(head(tail(rest)), pmap, smap);
        return xaeTcallWalk(tail(tail(rest)), xaeTcallDropParams(head(rest), pmap), smap);
      } else {
        return true;
      }
    } else if (al_equal(hn, "lambda")) {
      if (pairp(rest)) {
        return xaeTcallWalk(tail(rest), xaeTcallDropParams(head(rest), pmap), smap);
      } else {
        return true;
      }
    } else {
      xaeTcallChkCall(hn, rest, pmap, smap);
      return xaeTcallWalk(rest, pmap, smap);
    }
  }
}

/** Audits a generic def body for trait calls on unconstrained type parameters (a no-op without type parameters). */
export function xaeTcallChkBody(body: unknown, params: unknown, tpset: unknown, cs: unknown, smap: unknown): unknown {
  const pmap = xaeTcallPmap(params, tpset, cs, smap, new Map());
  if ((al_len(pmap) === 0n)) {
    return true;
  } else {
    return xaeTcallWalk(body, pmap, smap);
  }
}

/**
 * Rejects a top-level definition that would replace a trait method's dispatcher with an ordinary function, with
 * the compiler's diagnostic for the same collision.
 */
export function xaeChkNotTraitMethod(nm: string, smap: unknown): boolean {
  const low = stringDowncase(al_str(nm));
  const tr = xaeTraitOfMethod(low, smap);
  if ((tr === null)) {
    return true;
  } else {
    return xaeRaise(("Trait error: method " + low + " of trait " + tr + " collides with the definition of " + low + " in this unit"));
  }
}

/** Lowercase hex digit of one nibble, the alphabet of the `z<hh>` byte escape. */
export function xaeXatHex(v: bigint): string {
  return al_sub("0123456789abcdef", v, al_wrap((v + 1n)));
}

/** Z-encodes one already lowercased name component in O(N) time using chunk accumulation and `bytes-concat`. */
// local
function xaeXatSanitizeChunks(s: string, i: bigint, n: bigint, seg: bigint, acc: unknown): string {
  if ((i >= n)) {
    if (((acc === null) && (seg === 0n))) {
      return s;
    } else {
      return bytesConcat(reverse(((seg < n) ? cons(al_sub(s, seg, n), acc) : acc)));
    }
  } else {
    const c = al_at(s, i);
    if (((!(c === 122n)) && (((c >= 97n) && (c <= 122n)) || ((c >= 48n) && (c <= 57n))))) {
      return xaeXatSanitizeChunks(s, al_wrap((i + 1n)), n, seg, acc);
    } else {
      const acc1 = ((i > seg) ? cons(al_sub(s, seg, i), acc) : acc);
      const esc = ((c === 122n) ? "zz" : ("z" + xaeXatHex((c >> 4n)) + xaeXatHex((c & 15n))));
      return xaeXatSanitizeChunks(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), cons(esc, acc1));
    }
  }
}

/** Z-encodes one already lowercased name component, the compiler's shared mangling contract (`xa-tr-zenc`). */
export function xaeXatSanitizeLoop(s: string, i: bigint, n: bigint, acc: string): string {
  const body = xaeXatSanitizeChunks(s, i, n, i, null);
  if ((al_len(acc) === 0n)) {
    return body;
  } else {
    return (acc + body);
  }
}

/** Lowercases and z-encodes a trait, type or method component of a generated name. */
export function xaeXatSanitize(s: string): string {
  const low = stringDowncase(s);
  return xaeXatSanitizeChunks(low, 0n, al_len(low), 0n, null);
}

/** Value of one lowercase hex digit of a `z<hh>` escape, or -1 for any other byte. */
export function xaeXatHexVal(c: bigint): bigint {
  if (((c >= 48n) && (c <= 57n))) {
    return al_wrap((c - 48n));
  } else if (((c >= 97n) && (c <= 102n))) {
    return al_wrap((c - 87n));
  } else {
    return -1n;
  }
}

/** Decodes one z-encoded component left to right in O(N) time using chunk accumulation; nil on malformed input. */
// local
function xaeXatUnsanitizeChunks(s: string, i: bigint, n: bigint, seg: bigint, acc: unknown): unknown {
  if ((i >= n)) {
    if (((acc === null) && (seg === 0n))) {
      return s;
    } else {
      return bytesConcat(reverse(((seg < n) ? cons(al_sub(s, seg, n), acc) : acc)));
    }
  } else if ((!(al_at(s, i) === 122n))) {
    return xaeXatUnsanitizeChunks(s, al_wrap((i + 1n)), n, seg, acc);
  } else if (((al_wrap((i + 1n)) < n) && (al_at(s, al_wrap((i + 1n))) === 122n))) {
    const acc1 = ((i > seg) ? cons(al_sub(s, seg, i), acc) : acc);
    return xaeXatUnsanitizeChunks(s, al_wrap((i + 2n)), n, al_wrap((i + 2n)), cons("z", acc1));
  } else if ((al_wrap((i + 2n)) >= n)) {
    return null;
  } else {
    const hi = xaeXatHexVal(al_at(s, al_wrap((i + 1n))));
    const lo = xaeXatHexVal(al_at(s, al_wrap((i + 2n))));
    if (((hi < 0n) || (lo < 0n))) {
      return null;
    } else {
      const acc1 = ((i > seg) ? cons(al_sub(s, seg, i), acc) : acc);
      return xaeXatUnsanitizeChunks(s, al_wrap((i + 3n)), n, al_wrap((i + 3n)), cons(bytesByte(al_wrap((al_wrap((hi * 16n)) + lo))), acc1));
    }
  }
}

/**
 * Decodes one z-encoded component left to right, the inverse of `xae-xat-sanitize-loop` (the compiler's
 * `xa-tr-zdec-loop`); nil when the component is not a well-formed encoding.
 */
export function xaeXatUnsanitizeLoop(s: string, i: bigint, n: bigint, acc: string): unknown {
  const body = xaeXatUnsanitizeChunks(s, i, n, i, null);
  if ((body === null)) {
    return null;
  } else if ((al_len(acc) === 0n)) {
    return body;
  } else {
    return (acc + body);
  }
}

/**
 * Trait an impl helper `__xat_impl_<trait>_<type>_<method>` implements a method of (`mz2ford` -> `m/ord`), or nil for
 * any other name; module privacy checks a helper reference as this trait (the compiler's `xa-tr-helper-trait`).
 */
export function xaeXatHelperTrait(nm: string): unknown {
  if (((al_len(nm) > 11n) &&
    (al_at(nm, 0n) === 95n) &&
    (al_at(nm, 4n) === 116n) &&
    al_equal(al_sub(nm, 0n, 11n), "__xat_impl_"))) {
    const e = stringFind(nm, "_", 11n);
    if ((e < 12n)) {
      return null;
    } else {
      return xaeXatUnsanitizeLoop(al_sub(nm, 11n, e), 0n, al_wrap((e - 11n)), "");
    }
  } else {
    return null;
  }
}

/**
 * Builds the impl helper name `__xat_impl_<trait>_<type>_<method>` an impl method is also bound to. The method
 * component is the trait's base name: a trait declared inside `(module m ...)` names its methods `m/cmp` and an
 * impl written in another module defines them under its own prefix, while both describe the one method `cmp`
 * of the one trait `m/Ord`, whose qualified name already keeps the helper apart from every other trait's.
 */
export function xaeXatImplName(tr: string, ty: string, m: string): string {
  return ("__xat_impl_" + xaeXatSanitize(tr) + "_" + xaeXatSanitize(ty) + "_" + xaeXatSanitize(xaeBaseName(m)));
}

/** Last start index of `pat` in `s`, or -1: the split point of a `<fn>__xat_<type>` specialization name. */
export function xaeXatRfindLoop(s: string, pat: string, i: bigint, best: bigint): bigint {
  if ((i < 0n)) {
    return best;
  } else {
    return xaeXatRfindLoop(s, pat, stringFind(s, pat, al_wrap((i + 1n))), i);
  }
}

/** Entry point of the reverse search, seeded with the first occurrence. */
export function xaeXatRfind(s: string, pat: string): bigint {
  return xaeXatRfindLoop(s, pat, stringFind(s, pat, 0n), -1n);
}

/** Splits a mangled type suffix on `_`, one component per constrained type parameter of the specialization. */
export function xaeXatSplitUs(s: string, i: bigint, st: bigint, acc: unknown): unknown {
  if ((i >= al_len(s))) {
    return reverse(cons(al_sub(s, st, i), acc));
  } else if ((al_at(s, i) === 95n)) {
    return xaeXatSplitUs(s, al_wrap((i + 1n)), al_wrap((i + 1n)), cons(al_sub(s, st, i), acc));
  } else {
    return xaeXatSplitUs(s, al_wrap((i + 1n)), st, acc);
  }
}

/** Tests that a concrete type implements every trait one constrained type parameter requires. */
export function xaeXatImplsAllP(traits: unknown, ty: string, smap: unknown): boolean {
  if ((!pairp(traits))) {
    return true;
  } else if ((xaeTraitResolveName(head(traits), ty, smap) === null)) {
    return null;
  } else {
    return xaeXatImplsAllP(tail(traits), ty, smap);
  }
}

/** Tests that the type components of a specialization name match the generic's constraints one for one. */
export function xaeXatSpecTysOkP(cns: unknown, tys: unknown, smap: unknown): boolean {
  if (((!pairp(cns)) && (!pairp(tys)))) {
    return true;
  } else if (((!pairp(cns)) || (!pairp(tys)))) {
    return null;
  } else if ((!(al_truthy(xaeXatImplsAllP(tail(head(cns)), head(tys), smap))))) {
    return null;
  } else {
    return xaeXatSpecTysOkP(tail(cns), tail(tys), smap);
  }
}

/**
 * Concrete type one z-encoded component of a specialization name denotes: a primitive or a declared struct or data
 * type whose encoded name equals it (the encoding is injective, so at most one does), or nil.
 */
export function xaeXatCompType(comp: string, smap: unknown): unknown {
  const prim = xaeXatCompPrim(comp, ["i64", "f64", "str", "sym", "bool", "int", "num"]);
  if ((prim === null)) {
    return xaeXatCompDecl(comp, mapKeys(smap));
  } else {
    return prim;
  }
}

/** Primitive type whose encoded name equals a component, or nil. */
export function xaeXatCompPrim(comp: string, cands: unknown): unknown {
  if ((!pairp(cands))) {
    return null;
  } else if (al_equal(xaeXatSanitize(head(cands)), comp)) {
    return head(cands);
  } else {
    return xaeXatCompPrim(comp, tail(cands));
  }
}

/** Declared struct or data type (an `__stype:` / `__dtype:` registry key) whose encoded name equals a component. */
export function xaeXatCompDecl(comp: string, ks: unknown): unknown {
  if ((!pairp(ks))) {
    return null;
  } else {
    const k = al_str(head(ks));
    const ty = (
      ((al_len(k) > 8n) &&
        (al_equal(al_sub(k, 0n, 8n), "__stype:") || al_equal(al_sub(k, 0n, 8n), "__dtype:")))
        ? al_sub(k, 8n, al_len(k))
        : null
    );
    if (((!(ty === null)) && al_equal(xaeXatSanitize(ty), comp))) {
      return ty;
    } else {
      return xaeXatCompDecl(comp, tail(ks));
    }
  }
}

/** Concrete types of every component of a specialization suffix, or nil when one denotes no type. */
export function xaeXatCompTypes(comps: unknown, smap: unknown, acc: unknown): unknown {
  if ((!pairp(comps))) {
    return reverse(acc);
  } else {
    const ty = xaeXatCompType(head(comps), smap);
    if ((ty === null)) {
      return null;
    } else {
      return xaeXatCompTypes(tail(comps), smap, cons(ty, acc));
    }
  }
}

/**
 * Resolves a `<fn>__xat_<type>...` specialization name to the constrained generic it instantiates, so source
 * written against the compiler's naming contract runs unchanged. The last `__xat_` splits the name (z-encoded
 * components never contain `_`, so a suffix never holds another marker), and only a name whose components all
 * denote types satisfying the generic's constraints resolves; anything else stays an unbound symbol.
 */
export function xaeXatSpecLookup(s: string, genv: readonly unknown[]): unknown {
  const nm = stringDowncase(al_str(s));
  const i = xaeXatRfind(nm, "__xat_");
  if ((i <= 0n)) {
    return null;
  } else {
    const fnm = al_sub(nm, 0n, i);
    const sfx = al_sub(nm, al_wrap((i + 6n)), al_len(nm));
    const smap = xaeGenvStructs(genv);
    const cns = (smap.get(stringToSymbol(("__xat_gcons:" + fnm))) ?? null);
    const clo = al_map_get_or(xaeGenvBindings(genv), stringToSymbol(fnm), xaeUnboundSentinel);
    const tys = ((cns === null) ? null : xaeXatCompTypes(xaeXatSplitUs(sfx, 0n, 0n, null), smap, null));
    if (((cns === null) ||
      al_eq(clo, xaeUnboundSentinel) ||
      (!(al_truthy(xaeXatSpecTysOkP(cns, tys, smap)))))) {
      return null;
    } else {
      return clo;
    }
  }
}

/** Collects the head name of every call form in one expression, leaving quoted data alone. */
export function xaeXatHeads(f: unknown, acc: unknown): unknown {
  if ((!pairp(f))) {
    return acc;
  } else if ((!al_truthy(xaeProperListP(f)))) {
    return acc;
  } else if ((!(symbolp(head(f)) && (!(head(f) === null))))) {
    return xaeXatHeadsL(f, acc);
  } else {
    const hn = stringDowncase(al_str(head(f)));
    if ((al_equal(hn, "quote") || al_equal(hn, "quasiquote"))) {
      return acc;
    } else {
      return xaeXatHeadsL(tail(f), cons(hn, acc));
    }
  }
}

/** Walks a list of forms for call heads. */
export function xaeXatHeadsL(fs: unknown, acc: unknown): unknown {
  if ((!pairp(fs))) {
    return acc;
  } else {
    return xaeXatHeadsL(tail(fs), xaeXatHeads(head(fs), acc));
  }
}

/**
 * All call heads of a def body, the raw edge list the specialization-depth audit filters later (a callee defined
 * after this def is still an edge, so the list is kept unfiltered).
 */
export function xaeXatHeadsAll(body: unknown): unknown {
  return xaeXatHeadsL(body, null);
}

/**
 * Tests whether the compiler can see a static type for one argument expression. Only a call to a user def that
 * declares no return type is opaque; literals, variables, builtins and typed defs all carry a type.
 */
export function xaeXatTyKnownP(e: unknown, smap: unknown): boolean {
  if ((!pairp(e))) {
    return true;
  } else if ((!al_truthy(xaeProperListP(e)))) {
    return true;
  } else if ((!(symbolp(head(e)) && (!(head(e) === null))))) {
    return true;
  } else {
    return al_bool(((smap.get(stringToSymbol(("__xat_noret:" + stringDowncase(al_str(head(e)))))) ?? null) === null));
  }
}

/** Tests whether some argument sitting at a parameter declared with type parameter `tp` has a visible type. */
export function xaeXatTpInferableP(ps: unknown, args: unknown, tp: string, smap: unknown): boolean {
  if (((!pairp(ps)) || (!pairp(args)))) {
    return null;
  } else if ((pairp(head(ps)) &&
    pairp(tail(head(ps))) &&
    symbolp(head(tail(head(ps)))) &&
    (!(head(tail(head(ps))) === null)) &&
    al_equal(stringDowncase(al_str(head(tail(head(ps))))), tp) &&
    al_truthy(xaeXatTyKnownP(head(args), smap)))) {
    return true;
  } else {
    return xaeXatTpInferableP(tail(ps), tail(args), tp, smap);
  }
}

/**
 * Rejects a call that leaves a constrained type parameter undetermined: with no call-site type to unify against,
 * the monomorphizer has no instance to emit, so this is a compile-time error and never a run-time dispatch.
 */
export function xaeXatChkCons(cns: unknown, ps: unknown, args: unknown, hn: string, smap: unknown): unknown {
  if ((!pairp(cns))) {
    return true;
  } else {
    const tp = head(head(cns));
    const pos = xaeTconParamsOf(ps, tp, null);
    if (((pos === null) || al_truthy(xaeXatTpInferableP(ps, args, tp, smap)))) {
      return xaeXatChkCons(tail(cns), ps, args, hn, smap);
    } else {
      return xaeRaise(("Type error: cannot infer type argument " + tp + " of constrained generic " + hn));
    }
  }
}

/**
 * Resolves a declared type expression to a concrete impl target type name (expanding aliases and ignoring active
 * type parameters), or "" when the type is generic, container-shaped, unknown, or not well formed. The prescan and
 * the audits read unvalidated annotations, so a malformed one (dotted, bad arity) is left to the def's own check.
 */
export function xaeXatDeclTyname(texpr: unknown, tpset: unknown, smap: unknown): string {
  if (((texpr === null) || (!(al_truthy(xaeTypeExprP(texpr, smap, tpset)))))) {
    return "";
  } else {
    const typ = xaeExpandType(texpr, smap, tpset, new Map(), new Map());
    if ((symbolp(typ) && (!(typ === null)))) {
      const nm = stringDowncase(al_str(typ));
      if (tpset.has(nm)) {
        return "";
      } else if (al_equal(nm, "fixnum")) {
        return "i64";
      } else if (al_equal(nm, "number")) {
        return "num";
      } else if (al_equal(nm, "float")) {
        return "f64";
      } else if (al_equal(nm, "string")) {
        return "str";
      } else if (al_equal(nm, "symbol")) {
        return "sym";
      } else if (al_equal(nm, "boolean")) {
        return "bool";
      } else if (al_truthy(xaeImplTargetOkP(nm, smap))) {
        return nm;
      } else if (((xaeLookupAlias(nm, smap) === null) &&
        al_equal((smap.get(stringToSymbol(("__typ_decl:" + nm))) ?? null), 0n))) {
        return nm;
      } else {
        return "";
      }
    } else {
      return "";
    }
  }
}

/** Returns the owning ADT type name of a registered variant symbol, or "" when `s` is not an ADT variant. */
export function xaeXatDvarOwner(s: string, smap: unknown): string {
  const hit = xaeDvarLookup(s, smap);
  if ((hit === null)) {
    return "";
  } else {
    const tg = head(hit);
    const base = (
      (numberp(tg) && (!f64p(tg)) && al_truthy(xaeFix61p(tg)) && (tg >= 1000n))
        ? (tg - al_mod((tg - 1000n), 64n))
        : -1n
    );
    const nm = ((base >= 0n) ? (smap.get(stringToSymbol(("__data_base:" + al_str(base)))) ?? null) : null);
    if (stringp(nm)) {
      return nm;
    } else {
      return "";
    }
  }
}

/** Concrete type of a quoted literal datum, matching xa-tr-quote-ty in src/xa_comp_traits.aln. */
export function xaeXatQuoteTy(args: unknown): string {
  if ((!pairp(args))) {
    return "";
  } else {
    const q = head(args);
    if ((q === null)) {
      return "";
    } else if (stringp(q)) {
      return "str";
    } else if (f64p(q)) {
      return "f64";
    } else if (numberp(q)) {
      if (al_truthy(xaeFix61p(q))) {
        return "i64";
      } else {
        return "";
      }
    } else if (symbolp(q)) {
      return "sym";
    } else {
      return "";
    }
  }
}

/** Tests whether every inferred type in a non-empty list equals `want`. */
export function xaeXatAllTyP(tys: unknown, want: string): boolean {
  if ((!pairp(tys))) {
    return true;
  } else if (al_equal(head(tys), want)) {
    return xaeXatAllTyP(tail(tys), want);
  } else {
    return null;
  }
}

/**
 * Conservative static return type of an ordinary call: checks user-defined functions first (including
 * untyped/forward definitions that shadow builtins), then constructors, ADT variants, and core builtins.
 */
export function xaeXatCallRetTy(hn: string, atys: unknown, smap: unknown): string {
  const fk = stringToSymbol(("__xat_fn:" + hn));
  if (smap.has(fk)) {
    const ret = (smap.get(fk) ?? null);
    if (stringp(ret)) {
      return ret;
    } else {
      return "";
    }
  } else if (((al_len(hn) > 5n) &&
    al_equal(al_sub(hn, 0n, 5n), "make-") &&
    (!((smap.get(stringToSymbol(("__stype:" + al_sub(hn, 5n, al_len(hn))))) ?? null) === null)))) {
    return al_sub(hn, 5n, al_len(hn));
  } else {
    const own = xaeXatDvarOwner(stringToSymbol(hn), smap);
    if ((!(al_equal(own, "")))) {
      return own;
    } else if ((al_equal(hn, "len") ||
      al_equal(hn, "fx+") ||
      al_equal(hn, "fx-") ||
      al_equal(hn, "fx*") ||
      al_equal(hn, "fx/") ||
      al_equal(hn, "string-find") ||
      al_equal(hn, "int") ||
      al_equal(hn, "byte"))) {
      return "i64";
    } else if ((al_equal(hn, "cat") ||
      al_equal(hn, "str") ||
      al_equal(hn, "sub") ||
      al_equal(hn, "string-downcase") ||
      al_equal(hn, "string-upcase") ||
      al_equal(hn, "format-sexp"))) {
      return "str";
    } else if (al_equal(hn, "sym")) {
      return "sym";
    } else if ((al_equal(hn, "f64+") ||
      al_equal(hn, "f64-") ||
      al_equal(hn, "f64*") ||
      al_equal(hn, "f64/") ||
      al_equal(hn, "float"))) {
      return "f64";
    } else if ((al_equal(hn, "null") ||
      al_equal(hn, "pairp") ||
      al_equal(hn, "vecp") ||
      al_equal(hn, "mapp") ||
      al_equal(hn, "numberp") ||
      al_equal(hn, "stringp") ||
      al_equal(hn, "symbolp") ||
      al_equal(hn, "f64p") ||
      al_equal(hn, "not") ||
      al_equal(hn, "equal") ||
      al_equal(hn, "eq") ||
      al_equal(hn, "<") ||
      al_equal(hn, ">") ||
      al_equal(hn, "<=") ||
      al_equal(hn, ">=") ||
      al_equal(hn, "=") ||
      al_equal(hn, "fx<") ||
      al_equal(hn, "fx>") ||
      al_equal(hn, "fx<=") ||
      al_equal(hn, "fx>=") ||
      al_equal(hn, "fx=") ||
      al_equal(hn, "f64<") ||
      al_equal(hn, "f64>") ||
      al_equal(hn, "f64="))) {
      return "bool";
    } else if (((al_equal(hn, "+") || al_equal(hn, "-") || al_equal(hn, "*")) && pairp(atys))) {
      if (al_truthy(xaeXatAllTyP(atys, "i64"))) {
        return "i64";
      } else if (al_truthy(xaeXatAllTyP(atys, "f64"))) {
        return "f64";
      } else {
        return "";
      }
    } else {
      return "";
    }
  }
}

/** Adds the names a def/lambda/bind/mv-let parameter list introduces to the shadow/type map (skipping &rest). */
export function xaeXatShadowParams(ps: unknown, sh: unknown, tpset: unknown, smap: unknown): unknown {
  if ((!pairp(ps))) {
    return sh;
  } else {
    const p = head(ps);
    return xaeXatShadowParams(tail(ps), (al_truthy(xaeRestMarkerP(p)) ? sh : ((symbolp(p) && (!(p === null))) ? mapPut(sh, stringDowncase(al_str(p)), "") : ((pairp(p) && symbolp(head(p)) && (!(head(p) === null))) ? (() => {
      const ty = (pairp(tail(p)) ? xaeXatDeclTyname(head(tail(p)), tpset, smap) : "");
      return mapPut(sh, stringDowncase(al_str(head(p))), ty);
    })() : sh))), tpset, smap);
  }
}

/** Pushes every element (and dotted tail) of a sub-pattern list onto the pattern-binder extraction stack. */
export function xaeXatPatPush(xs: unknown, stk: unknown): unknown {
  if ((xs === null)) {
    return stk;
  } else if (pairp(xs)) {
    return xaeXatPatPush(tail(xs), cons(head(xs), stk));
  } else {
    return cons(xs, stk);
  }
}

/**
 * Extracts pattern-bound variable names into `sh` (mapped to unknown type "") so match/recv-match binders
 * shadow generics, trait methods, and outer typed bindings without treating constructors or literals as binders.
 */
export function xaeXatShadowPatLoop(stk: unknown, sh: unknown, smap: unknown): unknown {
  if ((stk === null)) {
    return sh;
  } else {
    const p = head(stk);
    const rem = tail(stk);
    if (((p === null) || al_eq(p, true) || numberp(p) || stringp(p))) {
      return xaeXatShadowPatLoop(rem, sh, smap);
    } else if (symbolp(p)) {
      const s = stringDowncase(al_str(p));
      if ((al_equal(s, "_") ||
        al_equal(s, "nil") ||
        al_equal(s, "t") ||
        (!(xaeDvarLookup(p, smap) === null)))) {
        return xaeXatShadowPatLoop(rem, sh, smap);
      } else {
        return xaeXatShadowPatLoop(rem, mapPut(sh, s, ""), smap);
      }
    } else if (pairp(p)) {
      if ((symbolp(head(p)) &&
        al_truthy((() => {
          const hn = stringDowncase(al_str(head(p)));
          return (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"));
        })()))) {
        return xaeXatShadowPatLoop(rem, sh, smap);
      } else {
        return xaeXatShadowPatLoop(xaeXatPatPush(tail(p), rem), sh, smap);
      }
    } else {
      return xaeXatShadowPatLoop(rem, sh, smap);
    }
  }
}

/** Shadowing scope of one match/recv-match arm pattern: a bare top-level `else` catch-all binds nothing. */
export function xaeXatShadowPat(pat: unknown, sh: unknown, smap: unknown): unknown {
  if ((symbolp(pat) && (!(pat === null)) && al_equal(stringDowncase(al_str(pat)), "else"))) {
    return sh;
  } else {
    return xaeXatShadowPatLoop([pat], sh, smap);
  }
}

/** Concrete type one trait parameter or return demands at a statically known dispatch type `dty`, or "". */
export function xaeXatTraitParamWant(pty: unknown, tp: string, dty: string, smap: unknown): string {
  if ((symbolp(pty) && (!(pty === null)) && al_equal(stringDowncase(al_str(pty)), tp))) {
    return dty;
  } else {
    return xaeXatDeclTyname(pty, new Map(), smap);
  }
}

/** Rejects a trait-method call whose statically known arguments disagree with the trait signature at `dty`. */
export function xaeXatChkTraitArgs(ps: unknown, atys: unknown, tp: string, dty: string, hn: string, i: bigint, smap: unknown): unknown {
  if (((!pairp(ps)) || (!pairp(atys)))) {
    return true;
  } else {
    const p = head(ps);
    const want = ((pairp(p) && pairp(tail(p))) ? xaeXatTraitParamWant(head(tail(p)), tp, dty, smap) : "");
    const got = head(atys);
    if (((!(al_equal(want, ""))) && (!(al_equal(got, ""))) && (!(al_truthy(xaeTynameSubP(got, want)))))) {
      return xaeRaise(("Type error: argument " + al_str(i) + " of trait method " + hn + " expects " + want + " but got " + got));
    } else {
      return xaeXatChkTraitArgs(tail(ps), tail(atys), tp, dty, hn, al_wrap((i + 1n)), smap);
    }
  }
}

/**
 * Resolves the unique type a constrained generic type parameter is bound to by statically typed args, each argument
 * standing for the impl key its type selects under the first constraint trait (as at run time), joined up the
 * i64 <: int <: num order; two keys that do not join (i64 and f64 impls both present) are the conflict error.
 */
export function xaeXatChkGenTpTy(ps: unknown, atys: unknown, tp: string, traits: unknown, smap: unknown, found: string): string {
  if (((!pairp(ps)) || (!pairp(atys)))) {
    return found;
  } else {
    const p = head(ps);
    const matches = (
      pairp(p) &&
      (
        pairp(tail(p)) &&
        (
          symbolp(head(tail(p))) &&
          (al_bool((!(head(tail(p)) === null))) && al_equal(stringDowncase(al_str(head(tail(p)))), tp))
        )
      )
    );
    const got = ((al_truthy(matches) && pairp(traits)) ? xaeXatArgKey(head(traits), head(atys), smap) : (al_truthy(matches) ? head(atys) : ""));
    if (al_equal(got, "")) {
      return xaeXatChkGenTpTy(tail(ps), tail(atys), tp, traits, smap, found);
    } else if (al_equal(found, "")) {
      return xaeXatChkGenTpTy(tail(ps), tail(atys), tp, traits, smap, got);
    } else if ((!(al_equal(xaeTynameJoin(found, got), "")))) {
      return xaeXatChkGenTpTy(tail(ps), tail(atys), tp, traits, smap, xaeTynameJoin(found, got));
    } else {
      return xaeRaise(("Type error: type parameter " + tp + " is bound to both " + found + " and " + got + " in the same call"));
    }
  }
}

/** Checks statically known type-parameter bindings of a constrained generic call for conflicts and missing impls. */
export function xaeXatChkGenImpls(cns: unknown, ps: unknown, atys: unknown, smap: unknown, chkImpls: boolean): unknown {
  if ((!pairp(cns))) {
    return true;
  } else {
    const tp = head(head(cns));
    const ty = xaeXatChkGenTpTy(ps, atys, tp, tail(head(cns)), smap, "");
    if ((al_truthy(chkImpls) && (!(al_equal(ty, ""))))) {
      xaeTconChkTraits(tail(head(cns)), tp, ty, smap);
    } else {
      true;
    }
    return xaeXatChkGenImpls(tail(cns), ps, atys, smap, chkImpls);
  }
}

/** Static impl key of one statically typed argument: the impl its type selects, else the type itself ("" unknown). */
export function xaeXatArgKey(tr: string, ty: string, smap: unknown): string {
  if (al_equal(ty, "")) {
    return "";
  } else {
    const k = xaeTraitResolveName(tr, ty, smap);
    if ((k === null)) {
      return ty;
    } else {
      return k;
    }
  }
}

/**
 * Joins the static impl keys of the arguments declared with the trait's type variable (unknown ones skipped), or ""
 * on conflict; the static mirror of xae-trait-join-keys.
 */
export function xaeXatJoinKeys(ps: unknown, atys: unknown, tp: string, tr: string, smap: unknown, acc: string): string {
  if (((!pairp(ps)) || (!pairp(atys)))) {
    return acc;
  } else {
    const p = head(ps);
    const k = (
      (pairp(p) &&
        pairp(tail(p)) &&
        symbolp(head(tail(p))) &&
        (!(head(tail(p)) === null)) &&
        al_equal(stringDowncase(al_str(head(tail(p)))), tp))
        ? xaeXatArgKey(tr, head(atys), smap)
        : ""
    );
    if (al_equal(k, "")) {
      return xaeXatJoinKeys(tail(ps), tail(atys), tp, tr, smap, acc);
    } else if (al_equal(acc, "")) {
      return xaeXatJoinKeys(tail(ps), tail(atys), tp, tr, smap, k);
    } else if (al_equal(xaeTynameJoin(acc, k), "")) {
      return "";
    } else {
      return xaeXatJoinKeys(tail(ps), tail(atys), tp, tr, smap, xaeTynameJoin(acc, k));
    }
  }
}

/**
 * Static dispatch type of a trait call, mirroring xae-trait-disp-key: the joined key of the type-variable arguments
 * when it joins, else the self argument's static type ("" when unknown).
 */
export function xaeXatDispTy(ps: unknown, atys: unknown, tp: string, tr: string, self: bigint, got: bigint, smap: unknown): string {
  const j = xaeXatJoinKeys(ps, atys, tp, tr, smap, "");
  if ((!(al_equal(j, "")))) {
    return j;
  } else if (((self >= 0n) && (self < got))) {
    return nth(self, atys);
  } else {
    return "";
  }
}

/**
 * Audits one call head: checks unshadowed trait methods (arity, missing impl when `chk-impls`, arg types) and
 * constrained generics (arity, inferability, conflicting/missing impls), returning the inferred concrete type.
 */
export function xaeXatAuditCall(hn: string, args: unknown, atys: unknown, sh: unknown, smap: unknown, chkImpls: boolean): string {
  if (sh.has(hn)) {
    return "";
  } else {
    const tr = xaeTraitOfMethod(hn, smap);
    if ((!(tr === null))) {
      const trec = xaeLookupTrait(tr, smap);
      const mrec = ((trec === null) ? null : xaeTraitMethodRec(al_at(trec, 2n), hn));
      if ((mrec === null)) {
        return "";
      } else {
        const ps = al_at(mrec, 1n);
        const ret = al_at(mrec, 2n);
        const self = al_at(mrec, 4n);
        const ar = al_at(mrec, 5n);
        const tp = al_at(trec, 1n);
        const got = xaeProperListLenLoop(args, 0n);
        if ((!(got === ar))) {
          return xaeRaise(("Type error: trait method " + hn + " expects " + al_str(ar) + " arguments"));
        } else if (al_truthy(xaeT15MpTraitP(trec))) {
          return "";
        } else {
          const dty = xaeXatDispTy(ps, atys, tp, tr, self, got, smap);
          if ((al_truthy(chkImpls) && (!(al_equal(dty, ""))) && (xaeTraitResolveName(tr, dty, smap) === null))) {
            xaeRaise(("Type error: type " + dty + " does not implement trait " + tr + " (calling trait method " + hn + ")"));
          } else {
            true;
          }
          xaeXatChkTraitArgs(ps, atys, tp, dty, hn, 1n, smap);
          return xaeXatTraitParamWant(ret, tp, dty, smap);
        }
      }
    } else {
      const cns = (smap.get(stringToSymbol(("__xat_gcons:" + hn))) ?? null);
      if ((cns === null)) {
        return xaeXatCallRetTy(hn, atys, smap);
      } else {
        const ps = (smap.get(stringToSymbol(("__xat_gparams:" + hn))) ?? null);
        const declared = xaeProperListLenLoop(ps, 0n);
        const got = xaeProperListLenLoop(args, 0n);
        if ((!(declared === got))) {
          return xaeRaise(("Type error: constrained generic " + hn + " expects " + al_str(declared) + " arguments"));
        } else {
          xaeXatChkCons(cns, ps, args, hn, smap);
          xaeXatChkGenImpls(cns, ps, atys, smap, chkImpls);
          const ret = (smap.get(stringToSymbol(("__xat_fn:" + hn))) ?? null);
          if (stringp(ret)) {
            return ret;
          } else {
            return "";
          }
        }
      }
    }
  }
}

/** Audits a list of call arguments in order, returning their inferred static type names. */
export function xaeXatAuditArgs(fs: unknown, sh: unknown, smap: unknown, chkImpls: boolean, acc: unknown): unknown {
  if ((!pairp(fs))) {
    return reverse(acc);
  } else {
    const ty = xaeXatAuditForm(head(fs), sh, smap, chkImpls);
    return xaeXatAuditArgs(tail(fs), sh, smap, chkImpls, cons(ty, acc));
  }
}

/**
 * Audits the steps of a `->>` pipeline, including bare-symbol steps, threading the prior expression and type as
 * each step's trailing argument.
 */
export function xaeXatAuditThread(steps: unknown, curExpr: unknown, curTy: string, sh: unknown, smap: unknown, chkImpls: boolean): string {
  if ((!pairp(steps))) {
    return curTy;
  } else {
    const s = head(steps);
    if ((symbolp(s) && (!(s === null)))) {
      const hn = stringDowncase(al_str(s));
      const nt = xaeXatAuditCall(hn, [curExpr], [curTy], sh, smap, chkImpls);
      return xaeXatAuditThread(tail(steps), [s, curExpr], nt, sh, smap, chkImpls);
    } else if ((pairp(s) && al_truthy(xaeProperListP(s)) && symbolp(head(s)) && (!(head(s) === null)))) {
      const hn = stringDowncase(al_str(head(s)));
      if ((al_equal(hn, "quote") || al_equal(hn, "quasiquote"))) {
        return xaeXatAuditThread(tail(steps), s, "", sh, smap, chkImpls);
      } else {
        const atys0 = xaeXatAuditArgs(tail(s), sh, smap, chkImpls, null);
        const args = append(tail(s), [curExpr]);
        const atys = append(atys0, [curTy]);
        const nt = xaeXatAuditCall(hn, args, atys, sh, smap, chkImpls);
        return xaeXatAuditThread(tail(steps), cons(head(s), args), nt, sh, smap, chkImpls);
      }
    } else {
      xaeXatAuditForm(s, sh, smap, chkImpls);
      return xaeXatAuditThread(tail(steps), s, "", sh, smap, chkImpls);
    }
  }
}

/** Audits `case` clause bodies while leaving each clause's literal datum key list alone. */
export function xaeXatAuditCaseCls(cls: unknown, sh: unknown, smap: unknown, chkImpls: boolean): unknown {
  if ((!pairp(cls))) {
    return true;
  } else {
    if (pairp(head(cls))) {
      xaeXatAuditSeq(tail(head(cls)), sh, smap, chkImpls);
    } else {
      "";
    }
    return xaeXatAuditCaseCls(tail(cls), sh, smap, chkImpls);
  }
}

/** Audits `cond` clauses as expression lists rather than calls, returning the common type if all arms agree. */
export function xaeXatAuditCondCls(cls: unknown, sh: unknown, smap: unknown, chkImpls: boolean, cur: string, first: boolean): string {
  if ((!pairp(cls))) {
    if (al_truthy(first)) {
      return "";
    } else {
      return cur;
    }
  } else {
    const cl = head(cls);
    const ty = (pairp(cl) ? xaeXatAuditSeq(cl, sh, smap, chkImpls) : "");
    const next = (al_truthy(first) ? ty : (((!(al_equal(cur, ""))) && al_equal(cur, ty)) ? cur : ""));
    return xaeXatAuditCondCls(tail(cls), sh, smap, chkImpls, next, null);
  }
}

/**
 * Audits `match` / `recv-match` arms (including `:when` guards and `recv-match` `(:after ms)` timeouts) with
 * per-arm pattern-bound variables shadowing outer generics, trait methods, and typed locals.
 */
export function xaeXatAuditMatchCls(cls: unknown, isRecv: boolean, sh: unknown, smap: unknown, chkImpls: boolean): unknown {
  if ((!pairp(cls))) {
    return true;
  } else {
    const cl = head(cls);
    if (pairp(cl)) {
      const pat = head(cl);
      const crem = tail(cl);
      if ((al_truthy(isRecv) &&
        pairp(pat) &&
        symbolp(head(pat)) &&
        al_equal(stringDowncase(al_str(head(pat))), ":after") &&
        pairp(tail(pat)))) {
        xaeXatAuditForm(head(tail(pat)), sh, smap, chkImpls);
        xaeXatAuditSeq(crem, sh, smap, chkImpls);
      } else {
        const sh2 = xaeXatShadowPat(pat, sh, smap);
        if ((pairp(crem) &&
          symbolp(head(crem)) &&
          al_equal(stringDowncase(al_str(head(crem))), ":when") &&
          pairp(tail(crem)))) {
          xaeXatAuditForm(head(tail(crem)), sh2, smap, chkImpls);
          xaeXatAuditSeq(tail(tail(crem)), sh2, smap, chkImpls);
        } else {
          xaeXatAuditSeq(crem, sh2, smap, chkImpls);
        }
      }
    } else {
      "";
    }
    return xaeXatAuditMatchCls(tail(cls), isRecv, sh, smap, chkImpls);
  }
}

/**
 * Audits `let` / `par-let` / `let*` bindings: `let` and `par-let` audit every RHS under `outer-sh` before adding
 * any new name, while `let*` adds each name sequentially after auditing its own RHS.
 */
export function xaeXatAuditLetBnds(bnds: unknown, outerSh: unknown, curSh: unknown, isStar: boolean, smap: unknown, chkImpls: boolean): unknown {
  if ((!pairp(bnds))) {
    return curSh;
  } else {
    const b = head(bnds);
    if ((!pairp(b))) {
      return xaeXatAuditLetBnds(tail(bnds), outerSh, curSh, isStar, smap, chkImpls);
    } else {
      const lhs = head(b);
      const nm = ((symbolp(lhs) && (!(lhs === null))) ? stringDowncase(al_str(lhs)) : ((pairp(lhs) && symbolp(head(lhs)) && (!(head(lhs) === null))) ? stringDowncase(al_str(head(lhs))) : ""));
      const dty = ((pairp(lhs) && pairp(tail(lhs))) ? xaeXatDeclTyname(head(tail(lhs)), new Map(), smap) : "");
      const rhsSh = (al_truthy(isStar) ? curSh : outerSh);
      const rhsTy = (pairp(tail(b)) ? xaeXatAuditSeq(tail(b), rhsSh, smap, chkImpls) : "");
      const vty = ((!(al_equal(dty, ""))) ? dty : rhsTy);
      const nextSh = (al_equal(nm, "") ? curSh : mapPut(curSh, nm, vty));
      return xaeXatAuditLetBnds(tail(bnds), outerSh, nextSh, isStar, smap, chkImpls);
    }
  }
}

/** Walks depth-0 unquote holes inside a quasiquote template for static trait/generic checks. */
export function xaeXatAuditQq(q: unknown, depth: bigint, sh: unknown, smap: unknown, chkImpls: boolean): unknown {
  if ((!pairp(q))) {
    return true;
  } else if ((symbolp(head(q)) && pairp(tail(q)) && (tail(tail(q)) === null))) {
    const hn = stringDowncase(al_str(head(q)));
    if ((al_equal(hn, "unquote") || al_equal(hn, "unquote-splicing"))) {
      if ((depth === 0n)) {
        xaeXatAuditForm(head(tail(q)), sh, smap, chkImpls);
        return true;
      } else {
        return xaeXatAuditQq(head(tail(q)), al_wrap((depth - 1n)), sh, smap, chkImpls);
      }
    } else if (al_equal(hn, "quasiquote")) {
      return xaeXatAuditQq(head(tail(q)), al_wrap((depth + 1n)), sh, smap, chkImpls);
    } else {
      xaeXatAuditQq(head(q), depth, sh, smap, chkImpls);
      return xaeXatAuditQq(tail(q), depth, sh, smap, chkImpls);
    }
  } else {
    xaeXatAuditQq(head(q), depth, sh, smap, chkImpls);
    return xaeXatAuditQq(tail(q), depth, sh, smap, chkImpls);
  }
}

/**
 * Walks one body form for static trait/generic checks (bare trait/generic values, wrong arity, arg-type
 * mismatches, uninferable generics, and missing impls) while respecting every lexical binding scope.
 */
export function xaeXatAuditForm(f: unknown, sh: unknown, smap: unknown, chkImpls: boolean): string {
  if ((f === null)) {
    return "";
  } else if (al_eq(f, true)) {
    return "bool";
  } else if (stringp(f)) {
    return "str";
  } else if (f64p(f)) {
    return "f64";
  } else if (numberp(f)) {
    if (al_truthy(xaeFix61p(f))) {
      return "i64";
    } else {
      return "";
    }
  } else if (symbolp(f)) {
    const s = stringDowncase(al_str(f));
    if (sh.has(s)) {
      return al_map_get_or(sh, s, "");
    } else if ((!(xaeTraitOfMethod(s, smap) === null))) {
      return xaeRaise(("Unbound variable: " + al_str(f)));
    } else if ((!((smap.get(stringToSymbol(("__xat_gcons:" + s))) ?? null) === null))) {
      return xaeRaise(("Unbound variable: " + al_str(f)));
    } else {
      return "";
    }
  } else if ((!pairp(f))) {
    return "";
  } else if ((!al_truthy(xaeProperListP(f)))) {
    return "";
  } else if ((!(symbolp(head(f)) && (!(head(f) === null))))) {
    xaeXatAuditSeq(f, sh, smap, chkImpls);
    return "";
  } else {
    const hn = stringDowncase(al_str(head(f)));
    const rest = tail(f);
    if (al_equal(hn, "quote")) {
      return xaeXatQuoteTy(rest);
    } else if (al_equal(hn, "pack-dyn")) {
      if ((pairp(rest) && pairp(tail(rest)))) {
        xaeXatAuditForm(head(tail(rest)), sh, smap, chkImpls);
      } else {
        "";
      }
      return "";
    } else if ((al_equal(hn, "__xa_vec_lit") || al_equal(hn, "ffi-callback"))) {
      return "";
    } else if (al_equal(hn, "quasiquote")) {
      if (pairp(rest)) {
        xaeXatAuditQq(head(rest), 0n, sh, smap, chkImpls);
      } else {
        true;
      }
      return "";
    } else if (al_equal(hn, "match")) {
      if (pairp(rest)) {
        xaeXatAuditForm(head(rest), sh, smap, chkImpls);
        xaeXatAuditMatchCls(tail(rest), null, sh, smap, chkImpls);
      } else {
        true;
      }
      return "";
    } else if (al_equal(hn, "recv-match")) {
      xaeXatAuditMatchCls(rest, true, sh, smap, chkImpls);
      return "";
    } else if (al_equal(hn, "case")) {
      if (pairp(rest)) {
        xaeXatAuditForm(head(rest), sh, smap, chkImpls);
        xaeXatAuditCaseCls(tail(rest), sh, smap, chkImpls);
      } else {
        true;
      }
      return "";
    } else if (al_equal(hn, "cond")) {
      return xaeXatAuditCondCls(rest, sh, smap, chkImpls, "", true);
    } else if ((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let"))) {
      if (pairp(rest)) {
        const sh2 = xaeXatAuditLetBnds(head(rest), sh, sh, al_equal(hn, "let*"), smap, chkImpls);
        return xaeXatAuditSeq(tail(rest), sh2, smap, chkImpls);
      } else {
        return "";
      }
    } else if ((al_equal(hn, "bind") || al_equal(hn, "mv-let"))) {
      if ((pairp(rest) && pairp(tail(rest)))) {
        xaeXatAuditForm(head(tail(rest)), sh, smap, chkImpls);
        return xaeXatAuditSeq(tail(tail(rest)), xaeXatShadowParams(head(rest), sh, new Map(), smap), smap, chkImpls);
      } else {
        return "";
      }
    } else if (al_equal(hn, "lambda")) {
      if (pairp(rest)) {
        const after = tail(rest);
        const body = (
          (pairp(after) &&
            symbolp(head(after)) &&
            al_equal(stringDowncase(al_str(head(after))), "->") &&
            pairp(tail(after)))
            ? tail(tail(after))
            : after
        );
        xaeXatAuditSeq(body, xaeXatShadowParams(head(rest), sh, new Map(), smap), smap, chkImpls);
      } else {
        "";
      }
      return "";
    } else if (al_equal(hn, "->>")) {
      if (pairp(rest)) {
        const t0 = xaeXatAuditForm(head(rest), sh, smap, chkImpls);
        return xaeXatAuditThread(tail(rest), head(rest), t0, sh, smap, chkImpls);
      } else {
        return "";
      }
    } else if (al_equal(hn, "if")) {
      const atys = xaeXatAuditArgs(rest, sh, smap, chkImpls, null);
      if (((xaeProperListLenLoop(atys, 0n) === 3n) &&
        (!(al_equal(head(tail(atys)), ""))) &&
        al_equal(head(tail(atys)), nth(2n, atys)))) {
        return head(tail(atys));
      } else {
        return "";
      }
    } else if ((al_equal(hn, "progn") || al_equal(hn, "with-arena") || al_equal(hn, "catch-return"))) {
      return xaeXatAuditSeq(rest, sh, smap, chkImpls);
    } else if ((al_equal(hn, "and") || al_equal(hn, "or"))) {
      xaeXatAuditSeq(rest, sh, smap, chkImpls);
      return "";
    } else {
      const atys = xaeXatAuditArgs(rest, sh, smap, chkImpls, null);
      return xaeXatAuditCall(hn, rest, atys, sh, smap, chkImpls);
    }
  }
}

/** Walks a sequence of expression forms, returning the inferred static type of the last expression (or ""). */
export function xaeXatAuditSeq(fs: unknown, sh: unknown, smap: unknown, chkImpls: boolean): string {
  if ((!pairp(fs))) {
    return "";
  } else {
    const ty = xaeXatAuditForm(head(fs), sh, smap, chkImpls);
    if (pairp(tail(fs))) {
      return xaeXatAuditSeq(tail(fs), sh, smap, chkImpls);
    } else {
      return ty;
    }
  }
}

/** Audits the body and contract clauses of one def or impl method under its parameter shadow/type map. */
export function xaeXatAuditDefParts(body: unknown, reqs: unknown, ens: unknown, decs: unknown, sh: unknown, rty: string, smap: unknown, chkImpls: boolean): unknown {
  xaeXatAuditSeq(reqs, sh, smap, chkImpls);
  xaeXatAuditSeq(decs, sh, smap, chkImpls);
  xaeXatAuditSeq(body, sh, smap, chkImpls);
  if (pairp(ens)) {
    xaeXatAuditSeq(ens, mapPut(sh, "result", rty), smap, chkImpls);
  } else {
    "";
  }
  return true;
}

