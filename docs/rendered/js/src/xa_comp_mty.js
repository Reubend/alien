// [Alien pure view (js) | 158 fns, 0 structs | 0 effectful]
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
function al_vec_ref(v, i) { // negative i counts from the end; out of range is an error
  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= v.length) throw new Error("Index out of bounds");
  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt
}

/** Marker spec heads the checker types itself. */
function xaMtySpecP(q) {
  return (
    pairp(q)
      ? (
        symbolp(head(q))
          ? (
            (!(head(q) === null))
              ? xaStrIn(
                al_str(head(q)),
                "__xa_many",
                "__xa_mty",
                "__xa_msrc",
                "__xa_mexh",
                "__xa_nn",
                "__xa_mdflt",
                "__xa_mfld",
                "__xa_mchk",
                "__xa_mor"
              )
              : null
          )
          : null
      )
      : null
  );
}

/** Spec of a Wave-T18 marker `(__xa_uniq nil e nil (quote spec))` given its argument list, else nil. */
function xaMtyMarkerSpec(args) {
  if ((pairp(args) &&
    (head(args) === null) &&
    pairp(tail(args)) &&
    pairp(tail(tail(args))) &&
    (nth(2n, args) === null) &&
    pairp(tail(tail(tail(args)))) &&
    (tail(tail(tail(tail(args)))) === null))) {
    const q = nth(3n, args);
    if ((pairp(q) &&
      al_equal(head(q), sym("quote")) &&
      pairp(tail(q)) &&
      al_truthy(xaMtySpecP(nth(1n, q))))) {
      return nth(1n, q);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * True for a marker whose wrapped code the legacy mono pass types as written (a typed match chain, a field
 * default, or an or-pattern binder cascade); the other markers wrap compiler reads the legacy pass leaves unknown.
 */
function xaMtyLegacyInnerP(args) {
  const spec = xaMtyMarkerSpec(args);
  return (pairp(spec) ? xaStrIn(al_str(head(spec)), "__xa_mexh", "__xa_mdflt", "__xa_mor") : null);
}

/**
 * Explicit-stack flattening of a type into its members: `or`, `?` and the two-sided fold union `("u" init ret)` (whose
 * value is either side) are spread, `?` adds `"nil"`; `any` is nil.
 */
function xaMtyMembersLoop(stk, subst, acc) {
  if ((stk === null)) {
    return reverse(acc);
  } else {
    const d = xaGtypDeref(head(stk), subst);
    const rem = tail(stk);
    if ((pairp(d) && al_equal(head(d), "?"))) {
      return xaMtyMembersLoop(cons(nth(1n, d), cons("nil", rem)), subst, acc);
    } else if ((pairp(d) && al_equal(head(d), "or") && pairp(nth(1n, d)))) {
      return xaMtyMembersLoop(xaAppendFast(nth(1n, d), rem), subst, acc);
    } else if ((pairp(d) && al_equal(head(d), "u"))) {
      return xaMtyMembersLoop(cons(nth(1n, d), cons(nth(2n, d), rem)), subst, acc);
    } else if (al_truthy(xaAirH2lBceMemP(d, acc))) {
      return xaMtyMembersLoop(rem, subst, acc);
    } else {
      return xaMtyMembersLoop(rem, subst, cons(d, acc));
    }
  }
}

/** Members of type `t0`. */
function xaMtyMembers(t0, subst) {
  return xaMtyMembersLoop([t0], subst, null);
}

/** Nominal (struct or ADT) name a member denotes, else nil. */
function xaMtyNom(m) {
  if ((stringp(m) && al_truthy(xaTypIsStructP(m)))) {
    return al_sub(m, 7n, al_len(m));
  } else if ((pairp(m) &&
    al_equal(head(m), "g") &&
    stringp(nth(1n, m)) &&
    (xaGtrecNameP(nth(1n, m)) === null) &&
    (xaStrIn(nth(1n, m), "vec", "list", "pvec", "map", "pair", "tuple", "pid", "future") === null))) {
    return nth(1n, m);
  } else {
    return null;
  }
}

/** Variant classes `"D:<variant>"` of an ADT's raw variant list. */
function xaMtyVarClasses(rawvars, acc) {
  if ((rawvars === null)) {
    return reverse(acc);
  } else {
    const v = head(rawvars);
    return xaMtyVarClasses(tail(rawvars), cons(("D:" + stringDowncase(al_str((pairp(v) ? head(v) : v)))), acc));
  }
}

/** Classes of a nominal: one per variant for an ADT, `"S"` for a struct. */
function xaMtyNomClasses(nm, st0) {
  const tm = xaSbGetVal((" ?typmeta:" + nm), st0);
  if ((pairp(tm) && al_truthy(nth(3n, tm)))) {
    return xaMtyVarClasses(nth(2n, tm), null);
  } else {
    return ["S"];
  }
}

/** Classes a base-type string occupies (`"__unk__"` is an opaque unknown value of any runtime class). */
function xaMtyBaseClasses(m, st0) {
  if (al_equal(m, "__unk__")) {
    return ["ANY"];
  } else if (al_truthy(xaNtCodeP(m))) {
    return xaMtyNtClasses(xaNtCodeName(m), st0);
  } else if (al_truthy(xaStrIn(m, "i64", "fixnum"))) {
    return ["FIX"];
  } else if (al_truthy(xaStrIn(m, "int", "integer"))) {
    return ["FIX", "BIG"];
  } else if (al_truthy(xaStrIn(m, "num", "number"))) {
    return ["FIX", "BIG", "F64"];
  } else if (al_equal(m, "f64")) {
    return ["F64"];
  } else if (al_equal(m, "str")) {
    return ["STR"];
  } else if (al_equal(m, "sym")) {
    return ["SYM", "T"];
  } else if (al_truthy(xaSymLitP(m))) {
    return [("SYM:" + xaSymLitName(m))];
  } else if (al_equal(m, "bool")) {
    return ["T", "NIL"];
  } else if (al_equal(m, "nil")) {
    return ["NIL"];
  } else if (al_equal(m, "list")) {
    return ["NIL", "PAIR"];
  } else if (al_equal(m, "pair")) {
    return ["PAIR"];
  } else if (al_truthy(xaStrIn(m, "vec", "tuple"))) {
    return ["VEC"];
  } else if (al_equal(m, "pvec")) {
    return ["PVEC"];
  } else if (al_equal(m, "map")) {
    return ["MAP"];
  } else if (al_truthy(xaTypIsStructP(m))) {
    return xaMtyNomClasses(al_sub(m, 7n, al_len(m)), st0);
  } else {
    return [("K:" + m)];
  }
}

/**
 * Classes of a newtype member: those of its erased base (a newtype has no runtime identity of its own), member by
 * member (`xa-nt-members` spreads a nullable or union base), so a newtype over a record is a map.
 */
function xaMtyNtClasses(n, st0) {
  return xaMtyNtClsLoop(xaNtMembers(xaNteNameCode(n, st0)), st0, null);
}

/** Classes of erased base member codes `cs`; an unknown, parametric or compound member is `"ANY"`. */
function xaMtyNtClsLoop(cs, st0, acc) {
  if ((cs === null)) {
    return acc;
  } else {
    const s = xaMtyNtBaseStr(head(cs));
    return xaMtyNtClsLoop(tail(cs), st0, ((s === null) ? cons("ANY", acc) : xaAppendFast(xaMtyBaseClasses(s, st0), acc)));
  }
}

/**
 * Base-type string the class and kind tables read for one erased newtype base member (a mono code): `i64` for the
 * fixnum code, `map` for a record, `tuple` for a tuple, the kind of a length-indexed vector; nil when unknown,
 * parametric, nullable or compound.
 */
function xaMtyNtBaseStr(c) {
  if (al_equal(c, 1n)) {
    return "i64";
  } else if ((stringp(c) === null)) {
    return null;
  } else if (al_truthy(xaTypRecCodeP(c))) {
    return "map";
  } else if (al_truthy(xaTypIsTupP(c))) {
    return "tuple";
  } else if (al_truthy(xaTypIsVecnP(c))) {
    return xaTypVecnKind(c);
  } else if (al_truthy(xaTypIsOptP(c))) {
    return null;
  } else {
    return c;
  }
}

/**
 * Whether newtype pattern member `n` may accept class `cls`: exactly when its erased base's test does. The base test
 * sees the member's runtime value, so a newtype member is read through its own erased base; a base the runtime test
 * cannot check (`xa-mty-nt-test-all-p`) passes every value.
 */
function xaMtyNtMayP(n, m, cls, cx) {
  const c = xaNteNameCode(n, nth(1n, cx));
  const rm = xaMtyNtRtMember(m, nth(1n, cx));
  if (al_truthy(xaMtyNtTestAllP(c))) {
    return true;
  } else if (al_equal(c, 1n)) {
    return xaMtyStrMayP("i64", rm, cls, cx);
  } else {
    return xaMtyStrMayP(c, rm, cls, cx);
  }
}

/**
 * True when the runtime test of a newtype over erased base code `c` (`xa-nt-rep-test`) is `t`: the base has no
 * primitive guard and is no struct or ADT (a record, tuple, `bool`, nullable, union or parametric base).
 */
function xaMtyNtTestAllP(c) {
  if (al_equal(c, 1n)) {
    return null;
  } else if (stringp(c)) {
    return (
      al_bool((xaAirLCmodPrimGuardExpr(sym("v"), c) === null)) &&
      al_bool((xaTypIsStructP(c) === null))
    );
  } else {
    return true;
  }
}

/**
 * Runtime view of a member for a base test: a newtype member (nominal code or generic term) carries no identity of
 * its own, so it reads as its erased base code (`P2` over struct `Pt` reads as `struct:pt`); other members are kept.
 */
function xaMtyNtRtMember(m, st0) {
  if (al_truthy(xaMtyNtMemberP(m, st0))) {
    return xaNteNameCode((stringp(m) ? xaNtCodeName(m) : nth(1n, m)), st0);
  } else {
    return m;
  }
}

/**
 * True when a value of member `m` may carry the runtime identity of struct or ADT `nm`, the member read through its
 * runtime view (`xa-mty-nt-rt-member`) with every nullable or union member of it spread (`xa-nt-members`), so a
 * newtype over `(? Pt)` or `(or Pt str)` carries `Pt` exactly as one over `Pt` does; an unknown base (`0`, a
 * parametric one included) may carry any.
 */
function xaMtyRtNomP(m, nm, st0) {
  return xaMtyRtNomLoop(xaNtMembers(xaMtyNtRtMember(m, st0)), nm);
}

/** True when some member code of `cs` denotes the struct or ADT `nm` or is unknown. */
function xaMtyRtNomLoop(cs, nm) {
  if ((cs === null)) {
    return null;
  } else if ((al_equal(head(cs), 0n) || al_equal(xaMtyNom(head(cs)), nm))) {
    return true;
  } else {
    return xaMtyRtNomLoop(tail(cs), nm);
  }
}

/**
 * True for a newtype member, a nominal code or a generic newtype term: it is erased to its base, so every test of
 * that base (a type, struct or variant pattern, a predicate) passes its values as it passes the base's own.
 */
function xaMtyNtMemberP(m, st0) {
  return al_or(
    xaNtCodeP(m),
    () => (
      pairp(m) &&
      (
        al_equal(head(m), "g") &&
        (stringp(nth(1n, m)) && al_bool((!(xaNtRep(nth(1n, m), st0) === null))))
      )
    )
  );
}

/** Runtime classes of one member; unknown and parametric members are `"ANY"`. */
function xaMtyClasses(m, st0) {
  if ((m === null)) {
    return ["ANY"];
  } else if (stringp(m)) {
    return xaMtyBaseClasses(m, st0);
  } else if ((pairp(m) && (al_equal(head(m), "g") || al_equal(head(m), "m")))) {
    const nm = nth(1n, m);
    if ((!(xaNtRep(nm, st0) === null))) {
      return xaMtyNtClasses(nm, st0);
    } else if (al_truthy(xaGtrecNameP(nm))) {
      return ["R"];
    } else if (al_equal(nm, "list")) {
      return ["NIL", "PAIR"];
    } else if (al_equal(nm, "pair")) {
      return ["PAIR"];
    } else if (al_truthy(xaStrIn(nm, "vec", "tuple"))) {
      return ["VEC"];
    } else if (al_equal(nm, "pvec")) {
      return ["PVEC"];
    } else if (al_equal(nm, "map")) {
      return ["MAP"];
    } else if (al_truthy(xaStrIn(nm, "pid", "future"))) {
      return [("K:" + nm)];
    } else {
      return xaMtyNomClasses(nm, st0);
    }
  } else if ((pairp(m) && al_equal(head(m), "h"))) {
    if (al_equal(nth(1n, m), "vec")) {
      return ["VEC"];
    } else {
      return ["NIL", "PAIR"];
    }
  } else if ((pairp(m) && al_equal(head(m), "vn"))) {
    if (al_equal(nth(1n, m), "vec")) {
      return ["VEC"];
    } else {
      return [("K:" + nth(1n, m))];
    }
  } else if ((pairp(m) && al_equal(head(m), "fn"))) {
    return ["K:fn"];
  } else {
    return ["ANY"];
  }
}

/** Atoms `(index . class)` of members `ms`. */
function xaMtyAtoms(ms, i, st0, acc) {
  if ((ms === null)) {
    return reverse(acc);
  } else {
    return xaMtyAtoms(tail(ms), (i + 1n), st0, xaAirRtQvalPushElems(xaMtyClasses(head(ms), st0), i, acc));
  }
}

/** True when an atom list holds an `"ANY"` atom. */
function xaMtyHasAnyP(atoms) {
  if ((atoms === null)) {
    return null;
  } else if (al_equal(tail(head(atoms)), "ANY")) {
    return true;
  } else {
    return xaMtyHasAnyP(tail(atoms));
  }
}

/** True when string `s` starts with `pfx`. */
function xaMtyPfxP(s, pfx) {
  return (stringp(s) ? ((al_len(s) >= al_len(pfx)) ? stringEqAt(s, 0n, pfx) : null) : null);
}

/** True when any raw type on worklist `stk` (outside quotes) contains an inline refinement spec `(Base binder pred ...)`. */
function xaMtyHasInlineRefP(stk) {
  if ((stk === null)) {
    return null;
  } else if ((pairp(head(stk)) === null)) {
    return xaMtyHasInlineRefP(tail(stk));
  } else if (al_equal(xaMpatHn(head(stk)), "quote")) {
    return xaMtyHasInlineRefP(tail(stk));
  } else if (al_truthy(xaMpatRefineFormP(head(stk)))) {
    return true;
  } else if (al_truthy(xaAsmProperListP(head(stk)))) {
    return xaMtyHasInlineRefP(xaAppendFast(tail(head(stk)), tail(stk)));
  } else {
    return xaMtyHasInlineRefP(tail(stk));
  }
}

/** Explicit-stack stripper replacing inline refinement specs `(Base binder pred ...)` with `Base` (outside quotes). */
function xaMtyStripIrefEval(rt, kstk) {
  if ((pairp(rt) === null)) {
    return xaMtyStripIrefCont(rt, kstk);
  } else if (al_equal(xaMpatHn(rt), "quote")) {
    return xaMtyStripIrefCont(rt, kstk);
  } else if (al_truthy(xaMpatRefineFormP(rt))) {
    return xaMtyStripIrefCont(head(rt), kstk);
  } else if ((al_truthy(xaAsmProperListP(rt)) && pairp(tail(rt)))) {
    return xaMtyStripIrefEval(nth(1n, rt), cons([[head(rt)], tail(tail(rt))], kstk));
  } else {
    return xaMtyStripIrefCont(rt, kstk);
  }
}

/** Continuation step of `xa-mty-strip-iref-eval` rebuilding stripped compound raw types. */
function xaMtyStripIrefCont(val, kstk) {
  if ((kstk === null)) {
    return val;
  } else {
    const fr = head(kstk);
    const ndone = cons(val, nth(0n, fr));
    const todo = nth(1n, fr);
    if (pairp(todo)) {
      return xaMtyStripIrefEval(head(todo), cons([ndone, tail(todo)], tail(kstk)));
    } else {
      return xaMtyStripIrefCont(reverse(ndone), tail(kstk));
    }
  }
}

/**
 * Evaluates a raw pattern type into `(term . refined-p)`; the expander wraps types naming a refined alias in
 * `(__xa_refined T)`, and inline refinement specs `(Base binder pred ...)` strip to `Base` while marking `refined-p`.
 */
function xaMtyTyTerm(rawt, cx) {
  if (al_equal(xaMpatHn(rawt), "__xa_refined")) {
    return cons(xaGtypDeref(xaGtypRawEval(nth(1n, rawt), nth(2n, cx), nth(1n, cx), null), null), true);
  } else if (al_truthy(xaMtyHasInlineRefP([rawt]))) {
    return cons(
      xaGtypDeref(xaGtypRawEval(xaMtyStripIrefEval(rawt, null), nth(2n, cx), nth(1n, cx), null), null),
      true
    );
  } else {
    return cons(xaGtypDeref(xaGtypRawEval(rawt, nth(2n, cx), nth(1n, cx), null), null), null);
  }
}

/**
 * True when member `m` is statically a subtype of `tm`. `any` is never a subtype of a narrower type, and neither is a
 * member with an `any` hole (`(vec any)`, `(fn (any) i64)`) unless it equals `tm`: gradual unification would accept
 * it, but the runtime test checks no element, so the pattern would launder `any` into the narrower type.
 */
function xaMtySubP(m, tm, cx) {
  if (((tm === null) || al_truthy(xaGtypEaP(tm)))) {
    return true;
  } else if (((m === null) || al_truthy(xaGtypEaP(m)) || al_equal(m, "__unk__"))) {
    return null;
  } else if (al_equal(m, tm)) {
    return true;
  } else if (al_truthy(xaMtyHolesP([m], nth(0n, cx), 0n))) {
    return null;
  } else {
    return al_bool((!(head(xaGtypUnifyOne(m, tm, nth(3n, cx))) === null)));
  }
}

/**
 * True when a type term holds an `any` (nil), heterogeneous (`"__het__"`) or unresolved variable slot below its top
 * level (a length-indexed vector's element included), or is a bare container (`vec`, `list`, `map`, `fn`, ...)
 * whose elements are unknown.
 */
function xaMtyHolesP(stk, subst, n) {
  if (((stk === null) || (n > 4096n))) {
    return null;
  } else {
    const d = xaGtypDeref(head(stk), subst);
    const rem = tail(stk);
    if (((n > 0n) && (d === null))) {
      return true;
    } else if ((pairp(d) &&
      al_truthy(xaStrIn(head(d), "g", "h", "m")) &&
      pairp(tail(d)) &&
      pairp(tail(tail(d))))) {
      if ((al_truthy(xaAirDualStrMemP(null, nth(2n, d))) ||
        al_truthy(xaAirDualStrMemP("__het__", nth(2n, d))))) {
        return true;
      } else {
        return xaMtyHolesP(xaAppendFast(nth(2n, d), rem), subst, (n + 1n));
      }
    } else if ((pairp(d) && al_equal(head(d), "fn"))) {
      if ((al_truthy(xaAirDualStrMemP(null, nth(1n, d))) || (nth(2n, d) === null))) {
        return true;
      } else {
        return xaMtyHolesP(cons(nth(2n, d), xaAppendFast(nth(1n, d), rem)), subst, (n + 1n));
      }
    } else if (al_truthy(xaGtypVnP(d))) {
      if (((xaGtypDeref(nth(2n, d), subst) === null) || al_equal(nth(2n, d), "__het__"))) {
        return true;
      } else {
        return xaMtyHolesP(cons(nth(2n, d), rem), subst, (n + 1n));
      }
    } else if ((pairp(d) && al_truthy(xaStrIn(head(d), "?", "or", "u")))) {
      return xaMtyHolesP(xaAppendFast(xaMtyMembers(d, subst), rem), subst, (n + 1n));
    } else if ((pairp(d) && al_equal(head(d), "uv"))) {
      return true;
    } else if ((stringp(d) &&
      al_truthy(xaStrIn(d, "vec", "list", "map", "pvec", "pair", "tuple", "fn", "pid", "future")))) {
      return true;
    } else {
      return xaMtyHolesP(rem, subst, (n + 1n));
    }
  }
}

/** True when a type carries an effect claim of either polarity (what a runtime test cannot check). */
function xaMtyClaimP(t0, subst) {
  return al_or(
    xaGtypEffClaimPolP([cons(t0, true)], subst, 0n),
    () => xaGtypEffClaimPolP([cons(t0, null)], subst, 0n)
  );
}

/**
 * Explicit-stack exactness: passing the emitted test implies membership. Scalars, strict `bool`, singletons,
 * `any`, bare containers and monomorphic nominals are exact; records are exact when closed or anonymously open
 * with exact fields; parameterized types and row-variable records are not. A nominal's header test still passes a
 * plain vector or tuple forging its header, judged member by member (`xa-mty-forge-p`).
 */
function xaMtyExactLoop(stk, cx) {
  if ((stk === null)) {
    return true;
  } else {
    const d = xaGtypDeref(head(stk), nth(0n, cx));
    const rem = tail(stk);
    if ((d === null)) {
      return xaMtyExactLoop(rem, cx);
    } else if ((pairp(d) && al_truthy(xaStrIn(head(d), "?", "or", "u")))) {
      return xaMtyExactLoop(xaAppendFast(xaMtyMembers(d, nth(0n, cx)), rem), cx);
    } else if (al_truthy(xaNtCodeP(d))) {
      return null;
    } else if ((pairp(d) && al_equal(head(d), "g") && (!(xaNtRep(nth(1n, d), nth(1n, cx)) === null)))) {
      return null;
    } else if (stringp(d)) {
      if (al_truthy(xaTypIsStructP(d))) {
        const tm = xaSbGetVal((" ?typmeta:" + al_sub(d, 7n, al_len(d))), nth(1n, cx));
        if (((tm === null) || al_equal(nth(0n, tm), 0n))) {
          return xaMtyExactLoop(rem, cx);
        } else {
          return null;
        }
      } else {
        return xaMtyExactLoop(rem, cx);
      }
    } else if ((pairp(d) && al_equal(head(d), "g") && al_truthy(xaGtrecNameP(nth(1n, d))))) {
      const fv = xaGtrecFlat(d, nth(0n, cx));
      if ((xaGtrecFRow(fv) === null)) {
        return xaMtyExactLoop(xaMtyFieldTypes(xaGtrecFFields(fv), rem), cx);
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Pushes the types of record fields onto a worklist. */
function xaMtyFieldTypes(fs, rem) {
  if ((fs === null)) {
    return rem;
  } else {
    return xaMtyFieldTypes(tail(fs), cons(nth(2n, head(fs)), rem));
  }
}

/** Exactness of a pattern type term (claims make any type inexact). */
function xaMtyExactP(tm, refined, cx) {
  return (
    (refined === null)
      ? ((xaMtyClaimP(tm, nth(0n, cx)) === null) ? xaMtyExactLoop([tm], cx) : null)
      : null
  );
}

/** Classes the plain-vector predicate `vecp` passes. */
function xaMtyVecpClsP(cls) {
  return (
    al_equal(cls, "VEC")
      ? true
      : (al_equal(cls, "S") ? true : (al_equal(cls, "PVEC") ? true : xaMtyPfxP(cls, "D:")))
  );
}

/**
 * True when a vector member's slot 0 may hold the header of a nominal of header kind `hk` (`xa-mty-hdr-kind`), so a
 * forged value of it may hide in it: some member of the slot's type has a runtime class such a header may occupy
 * (`xa-mty-hdr-cls-p`), an erased newtype (`Tag0` over `i64`, `(Wrap i64)`, one over `(? i64)`) read through its base
 * as `xa-mty-classes` reads it, since its values are the base's own. A newtype member over a vector carries type
 * arguments, not slots, so it may hold one.
 */
function xaMtyVecSymP(m, hk, cx) {
  if ((pairp(m) &&
    al_equal(head(m), "g") &&
    pairp(nth(2n, m)) &&
    (xaMtyNtMemberP(m, nth(1n, cx)) === null))) {
    return xaMtyHdrMemsP(xaMtyMembers(head(nth(2n, m)), nth(0n, cx)), hk, nth(1n, cx));
  } else if ((pairp(m) && al_equal(head(m), "vn") && al_equal(nth(1n, m), "vec"))) {
    return xaMtyHdrMemsP(xaMtyMembers(nth(2n, m), nth(0n, cx)), hk, nth(1n, cx));
  } else {
    return true;
  }
}

/** True when some member of `ms` may hold a header of kind `hk`: a heterogeneous slot, or one whose runtime classes may. */
function xaMtyHdrMemsP(ms, hk, st0) {
  if ((ms === null)) {
    return null;
  } else if ((al_equal(head(ms), "__het__") || al_truthy(xaMtyHdrClsP(xaMtyClasses(head(ms), st0), hk)))) {
    return true;
  } else {
    return xaMtyHdrMemsP(tail(ms), hk, st0);
  }
}

/**
 * True when class list `cs` holds a class a header of kind `hk` may occupy: an unknown value, a symbol (`t` and
 * singletons included) for a struct's tag (`"S"`), an integer for an ADT's variant tag (`"D"`), either for `"B"`.
 */
function xaMtyHdrClsP(cs, hk) {
  if ((cs === null)) {
    return null;
  } else if ((al_equal(head(cs), "ANY") ||
    ((!(al_equal(hk, "D"))) &&
      (al_truthy(xaStrIn(head(cs), "SYM", "T")) || al_truthy(xaMtyPfxP(head(cs), "SYM:")))) ||
    ((!(al_equal(hk, "S"))) && al_truthy(xaStrIn(head(cs), "FIX", "BIG"))))) {
    return true;
  } else {
    return xaMtyHdrClsP(tail(cs), hk);
  }
}

/**
 * Header kind of nominal `nm`, as its emitted tests compare slot 0 with `eq`: `"S"` for a struct (its tag symbol),
 * `"D"` for an ADT (an integer variant tag), `"B"` (both) when the nominal is unknown.
 */
function xaMtyHdrKind(nm, cx) {
  const tm = xaSbGetVal((" ?typmeta:" + nm), nth(1n, cx));
  if ((pairp(tm) === null)) {
    return "B";
  } else if (al_truthy(nth(3n, tm))) {
    return "D";
  } else {
    return "S";
  }
}

/**
 * Nominal predicate inclusion: the nominal's own atoms (a newtype member read through its erased base, as the
 * runtime test sees it), plus plain vectors that may hold its header (forgeries).
 */
function xaMtyNomMayP(nm, m, cls, cx) {
  return al_or(
    (al_equal(cls, "VEC") ? xaMtyVecSymP(m, xaMtyHdrKind(nm, cx), cx) : null),
    () => (
      al_truthy(xaMtyRtNomP(m, nm, nth(1n, cx)))
        ? (al_equal(cls, "S") ? true : xaMtyPfxP(cls, "D:"))
        : null
    )
  );
}

/** Predicate inclusion for a base-type string member `tm` of a pattern type. */
function xaMtyStrMayP(tm, m, cls, cx) {
  if (al_truthy(xaNtCodeP(tm))) {
    return xaMtyNtMayP(xaNtCodeName(tm), m, cls, cx);
  } else if (al_truthy(xaStrIn(tm, "i64", "fixnum"))) {
    return al_equal(cls, "FIX");
  } else if (al_truthy(xaStrIn(tm, "int", "integer"))) {
    return xaStrIn(cls, "FIX", "BIG");
  } else if (al_truthy(xaStrIn(tm, "num", "number"))) {
    return xaStrIn(cls, "FIX", "BIG", "F64");
  } else if (al_equal(tm, "f64")) {
    return al_equal(cls, "F64");
  } else if (al_equal(tm, "str")) {
    return al_equal(cls, "STR");
  } else if (al_equal(tm, "sym")) {
    return (al_equal(cls, "SYM") ? true : (al_equal(cls, "T") ? true : xaMtyPfxP(cls, "SYM:")));
  } else if (al_truthy(xaSymLitP(tm))) {
    return (al_equal(cls, "SYM") || al_equal(cls, ("SYM:" + xaSymLitName(tm))));
  } else if (al_equal(tm, "bool")) {
    return xaStrIn(cls, "T", "NIL");
  } else if (al_equal(tm, "nil")) {
    return al_equal(cls, "NIL");
  } else if (al_equal(tm, "list")) {
    return xaStrIn(cls, "NIL", "PAIR");
  } else if (al_equal(tm, "pair")) {
    return al_equal(cls, "PAIR");
  } else if (al_truthy(xaStrIn(tm, "vec", "tuple"))) {
    return xaMtyVecpClsP(cls);
  } else if (al_equal(tm, "pvec")) {
    return al_equal(cls, "PVEC");
  } else if (al_equal(tm, "map")) {
    return xaStrIn(cls, "MAP", "R");
  } else if (al_truthy(xaTypIsStructP(tm))) {
    return xaMtyNomMayP(al_sub(tm, 7n, al_len(tm)), m, cls, cx);
  } else {
    return al_equal(cls, ("K:" + tm));
  }
}

/**
 * True when a record type member `tm` and a record member `m` are provably disjoint: a closed side lacks a key the
 * other requires, or a shared key carries two different singleton symbol types.
 */
function xaMtyRecsDisjointP(tm, m, cx) {
  const a = xaGtrecFlat(tm, nth(0n, cx));
  const b = xaGtrecFlat(m, nth(0n, cx));
  return al_or(
    xaMtyLacksReqP(xaGtrecFFields(a), b),
    () => al_or(
      xaMtyLacksReqP(xaGtrecFFields(b), a),
      () => xaMtySingClashP(xaGtrecFFields(a), xaGtrecFFields(b), nth(0n, cx))
    )
  );
}

/** True when closed record view `fv` lacks a key that field list `fs` requires. */
function xaMtyLacksReqP(fs, fv) {
  if (al_truthy(xaGtrecFOpen(fv))) {
    return null;
  } else if ((fs === null)) {
    return null;
  } else if ((al_truthy(nth(1n, head(fs))) &&
    (xaAirOptBwHeadGroup(xaGtrecFFields(fv), head(head(fs))) === null))) {
    return true;
  } else {
    return xaMtyLacksReqP(tail(fs), fv);
  }
}

/** True when some key of `as` and `bs` has two different singleton symbol types. */
function xaMtySingClashP(as, bs, subst) {
  if ((as === null)) {
    return null;
  } else {
    const f = head(as);
    const g = xaAirOptBwHeadGroup(bs, head(f));
    const x = xaGtypDeref(nth(2n, f), subst);
    const y = ((g === null) ? null : xaGtypDeref(nth(2n, g), subst));
    if ((al_truthy(xaSymLitP(x)) && al_truthy(xaSymLitP(y)) && (!(al_equal(x, y))))) {
      return true;
    } else {
      return xaMtySingClashP(tail(as), bs, subst);
    }
  }
}

/** Predicate inclusion for one member `tm` of a pattern type against atom `(m . cls)`. */
function xaMtyTmMayP(tm, m, cls, cx) {
  if (al_truthy(xaTrdynMtyOpaqueP(tm, m))) {
    return xaMtyErr(cx, ("dyn values are opaque; call a trait method of " + xaTrdynMtyTrait(m)));
  } else if ((tm === null)) {
    return true;
  } else if (al_equal(cls, "ANY")) {
    return true;
  } else if (stringp(tm)) {
    return xaMtyStrMayP(tm, m, cls, cx);
  } else if ((pairp(tm) && al_equal(head(tm), "g"))) {
    const nm = nth(1n, tm);
    if (al_truthy(xaGtrecNameP(nm))) {
      return (
        al_equal(cls, "MAP") ||
        (al_equal(cls, "R") && al_bool((xaMtyRecsDisjointP(tm, m, cx) === null)))
      );
    } else if (al_equal(nm, "list")) {
      return xaStrIn(cls, "NIL", "PAIR");
    } else if (al_equal(nm, "pair")) {
      return al_equal(cls, "PAIR");
    } else if (al_truthy(xaStrIn(nm, "vec", "tuple"))) {
      return xaMtyVecpClsP(cls);
    } else if (al_equal(nm, "pvec")) {
      return al_equal(cls, "PVEC");
    } else if (al_equal(nm, "map")) {
      return xaStrIn(cls, "MAP", "R");
    } else if (al_truthy(xaStrIn(nm, "pid", "future"))) {
      return al_equal(cls, ("K:" + nm));
    } else if ((!(xaNtRep(nm, nth(1n, cx)) === null))) {
      return xaMtyNtMayP(nm, m, cls, cx);
    } else {
      return xaMtyNomMayP(nm, m, cls, cx);
    }
  } else if ((pairp(tm) && al_equal(head(tm), "vn"))) {
    if (al_equal(nth(1n, tm), "vec")) {
      return xaMtyVecpClsP(cls);
    } else {
      return al_equal(cls, ("K:" + nth(1n, tm)));
    }
  } else if ((pairp(tm) && al_equal(head(tm), "fn"))) {
    return al_equal(cls, "K:fn");
  } else {
    return true;
  }
}

/**
 * True when every value of atom `(m . cls)` passes member `tm`'s test and is a value of `tm` (`ex`: `t` exact,
 * `nil` non-refined inexact, `'ref` refined alias or inline refinement). Exactness never covers a newtype member,
 * and a refined pattern whose predicate was erased never covers any atom.
 */
function xaMtyTmCoversP(tm, m, cls, ex, cx) {
  if (al_eq(ex, sym("ref"))) {
    return null;
  } else if ((tm === null)) {
    return true;
  } else if (al_equal(cls, "ANY")) {
    return null;
  } else if ((xaMtyTmMayP(tm, m, cls, cx) === null)) {
    return null;
  } else if (al_equal(cls, "R")) {
    return xaMtySubP(m, tm, cx);
  } else if ((al_equal(cls, "SYM") && al_truthy(xaSymLitP(tm)))) {
    return null;
  } else if ((al_equal(cls, "VEC") && (!(xaMtyNom(tm) === null)))) {
    return null;
  } else if ((al_equal(cls, "MAP") &&
    pairp(tm) &&
    al_equal(head(tm), "g") &&
    al_truthy(xaGtrecNameP(nth(1n, tm))))) {
    return null;
  } else {
    return ((al_eq(ex, true) && (xaMtyNtMemberP(m, nth(1n, cx)) === null)) ? true : xaMtySubP(m, tm, cx));
  }
}

/** True when some member of `tms` satisfies `xa-mty-tm-may-p`. */
function xaMtyTmsMayP(tms, m, cls, cx) {
  if ((tms === null)) {
    return null;
  } else if (al_truthy(xaMtyTmMayP(head(tms), m, cls, cx))) {
    return true;
  } else {
    return xaMtyTmsMayP(tail(tms), m, cls, cx);
  }
}

/** True when some member of `tms` covers the atom. */
function xaMtyTmsCoversP(tms, m, cls, ex, cx) {
  if ((tms === null)) {
    return null;
  } else if (al_truthy(xaMtyTmCoversP(head(tms), m, cls, ex, cx))) {
    return true;
  } else {
    return xaMtyTmsCoversP(tail(tms), m, cls, ex, cx);
  }
}

/** `(members . exactness)` of a raw pattern type (`'ref` when refined, else `t`/`nil`). */
function xaMtyTyInfo(rawt, cx) {
  const tr = xaMtyTyTerm(rawt, cx);
  return cons(
    xaMtyMembers(head(tr), nth(0n, cx)),
    (al_truthy(tail(tr)) ? sym("ref") : xaMtyExactP(head(tr), null, cx))
  );
}

/** True when a record pattern summary (fields `fs`, closed flag) can never match record member `m`. */
function xaMtyPatRecDisjointP(closed, fs, m, cx) {
  const fv = xaGtrecFlat(m, nth(0n, cx));
  return al_or(
    (al_truthy(closed) ? xaMtyOmitsReqP(xaGtrecFFields(fv), fs) : null),
    () => xaMtyPatKeyClashP(fs, fv, cx)
  );
}

/** True when a closed pattern's field summaries `fs` omit a required key of record fields `rfs`. */
function xaMtyOmitsReqP(rfs, fs) {
  if ((rfs === null)) {
    return null;
  } else if ((al_truthy(nth(1n, head(rfs))) && (assoc(head(head(rfs)), fs) === null))) {
    return true;
  } else {
    return xaMtyOmitsReqP(tail(rfs), fs);
  }
}

/**
 * True when a required pattern key is missing from a closed record, or a singleton literal sub-pattern meets a
 * different singleton field type.
 */
function xaMtyPatKeyClashP(fs, fv, cx) {
  if ((fs === null)) {
    return null;
  } else {
    const pf = head(fs);
    const rf = xaAirOptBwHeadGroup(xaGtrecFFields(fv), head(pf));
    const sub = nth(2n, pf);
    const ft = ((rf === null) ? null : xaGtypDeref(nth(2n, rf), nth(0n, cx)));
    if (((rf === null) && (xaGtrecFOpen(fv) === null) && al_equal(nth(1n, pf), "req"))) {
      return true;
    } else if ((al_equal(head(sub), "sym") &&
      al_truthy(xaSymLitP(ft)) &&
      (!(al_equal(ft, ("sym:" + nth(1n, sub))))))) {
      return true;
    } else {
      return xaMtyPatKeyClashP(tail(fs), fv, cx);
    }
  }
}

/** Raises a checker diagnostic in the current function. */
function xaMtyErr(cx, msg) {
  throw new Error(("Type error in " + (nth(4n, cx) + (": " + msg))));
}

/** Display of a raw pattern type (a refined alias shows its own name). */
function xaMtyRawDisp(rawt) {
  if ((al_equal(xaMpatHn(rawt), "__xa_refined") && pairp(tail(tail(rawt))) && stringp(nth(2n, rawt)))) {
    return nth(2n, rawt);
  } else {
    return formatSexp(rawt);
  }
}

/** Display of a checker type term. */
function xaMtyFmt(t0, cx) {
  if ((t0 === null)) {
    return "any";
  } else {
    return xaGtypFmtEval(t0, nth(0n, cx), null);
  }
}

/** Predicate inclusion for a literal pattern of kind `k`. */
function xaMtyLitMayP(k, cls) {
  if (al_equal(k, "str")) {
    return al_equal(cls, "STR");
  } else if (al_equal(k, "fix")) {
    return al_equal(cls, "FIX");
  } else if (al_equal(k, "big")) {
    return al_equal(cls, "BIG");
  } else if (al_equal(k, "f64")) {
    return al_equal(cls, "F64");
  } else if (al_equal(k, "vec")) {
    return xaMtyVecpClsP(cls);
  } else {
    return true;
  }
}

/** True when some summary of `ss` may match the atom. */
function xaMtySumsMayP(ss, m, cls, cx) {
  if ((ss === null)) {
    return null;
  } else if (al_truthy(xaMtySumMayP(head(ss), m, cls, cx))) {
    return true;
  } else {
    return xaMtySumsMayP(tail(ss), m, cls, cx);
  }
}

/** True when a value of atom `(m . cls)` may match an arm with summary `s`. */
function xaMtySumMayP(s, m, cls, cx) {
  const k = head(s);
  if (al_equal(k, "or")) {
    return xaMtySumsMayP(nth(1n, s), m, cls, cx);
  } else if (al_equal(k, "w")) {
    return true;
  } else if (al_equal(cls, "ANY")) {
    return true;
  } else if (al_equal(k, "nil")) {
    return al_equal(cls, "NIL");
  } else if (al_equal(k, "t")) {
    return al_equal(cls, "T");
  } else if (al_equal(k, "sym")) {
    return (al_equal(cls, "SYM") || al_equal(cls, ("SYM:" + nth(1n, s))));
  } else if (al_equal(k, "lit")) {
    return xaMtyLitMayP(nth(1n, s), cls);
  } else if (al_equal(k, "pair")) {
    return al_equal(cls, "PAIR");
  } else if (al_equal(k, "vec")) {
    return xaMtyVecpClsP(cls);
  } else if (al_equal(k, "ty")) {
    return xaMtyTmsMayP(head(xaMtyTyInfo(nth(1n, s), cx)), m, cls, cx);
  } else if (al_equal(k, "rec")) {
    return (
      al_equal(cls, "MAP") ||
      (al_equal(cls, "R") && al_bool((xaMtyPatRecDisjointP(nth(1n, s), nth(2n, s), m, cx) === null)))
    );
  } else if (al_equal(k, "var")) {
    return al_or(
      (al_equal(cls, "VEC") ? xaMtyVecSymP(m, "D", cx) : null),
      () => (al_equal(cls, ("D:" + nth(2n, s))) ? xaMtyRtNomP(m, nth(1n, s), nth(1n, cx)) : null)
    );
  } else if (al_equal(k, "struct")) {
    return al_or(
      (al_equal(cls, "VEC") ? xaMtyVecSymP(m, "S", cx) : null),
      () => (al_equal(cls, "S") ? xaMtyRtNomP(m, nth(1n, s), nth(1n, cx)) : null)
    );
  } else {
    return true;
  }
}

/** True when some summary of `ss` covers the atom. */
function xaMtySumsCoversP(ss, m, cls, cx) {
  if ((ss === null)) {
    return null;
  } else if (al_truthy(xaMtySumCoversP(head(ss), m, cls, cx))) {
    return true;
  } else {
    return xaMtySumsCoversP(tail(ss), m, cls, cx);
  }
}

/** True when every value of atom `(m . cls)` matches an (unguarded) arm with summary `s`. */
function xaMtySumCoversP(s, m, cls, cx) {
  const k = head(s);
  if (al_equal(k, "or")) {
    return xaMtySumsCoversP(nth(1n, s), m, cls, cx);
  } else if (al_equal(k, "w")) {
    return true;
  } else if (al_equal(k, "nil")) {
    return al_equal(cls, "NIL");
  } else if (al_equal(k, "t")) {
    return al_equal(cls, "T");
  } else if (al_equal(k, "sym")) {
    return al_equal(cls, ("SYM:" + nth(1n, s)));
  } else if (al_equal(k, "pair")) {
    return (al_truthy(nth(1n, s)) ? al_equal(cls, "PAIR") : null);
  } else if (al_equal(k, "ty")) {
    return (
      al_truthy(nth(2n, s))
        ? (() => {
          const ti = xaMtyTyInfo(nth(1n, s), cx);
          return xaMtyTmsCoversP(head(ti), m, cls, tail(ti), cx);
        })()
        : null
    );
  } else if (al_equal(k, "rec")) {
    return xaMtyRecCoversP(nth(1n, s), nth(2n, s), m, cls, cx);
  } else if (al_equal(k, "var")) {
    return (
      al_truthy(nth(3n, s))
        ? (al_equal(cls, ("D:" + nth(2n, s))) && al_equal(xaMtyNom(m), nth(1n, s)))
        : null
    );
  } else if (al_equal(k, "struct")) {
    return (al_truthy(nth(2n, s)) ? (al_equal(cls, "S") && al_equal(xaMtyNom(m), nth(1n, s))) : null);
  } else {
    return null;
  }
}

/** True when a record field sub-pattern summary accepts every value of field type `ft`. */
function xaMtySubOkP(sub, ft, cx) {
  const d = xaGtypDeref(ft, nth(0n, cx));
  if (al_equal(head(sub), "w")) {
    return true;
  } else if (al_equal(head(sub), "sym")) {
    return al_equal(d, ("sym:" + nth(1n, sub)));
  } else if (al_equal(head(sub), "nil")) {
    return al_equal(d, "nil");
  } else if (al_equal(head(sub), "rec")) {
    return (al_truthy(xaGtrecTermP(d)) ? xaMtyRecCoversP(nth(1n, sub), nth(2n, sub), d, "R", cx) : null);
  } else if (al_equal(head(sub), "ty")) {
    return (al_truthy(nth(2n, sub)) ? xaMtyTyCoversAllP(nth(1n, sub), d, cx) : null);
  } else {
    return null;
  }
}

/** True when type pattern `rawt` covers every atom of type `d` (a nested type pattern on a record field). */
function xaMtyTyCoversAllP(rawt, d, cx) {
  const ti = xaMtyTyInfo(rawt, cx);
  const ms = xaMtyMembers(d, nth(0n, cx));
  return xaMtyCoversAtomsP(xaMtyAtoms(ms, 0n, nth(1n, cx), null), ms, head(ti), tail(ti), cx);
}

/** True when every atom is covered by some member of `tms`. */
function xaMtyCoversAtomsP(atoms, ms, tms, ex, cx) {
  if ((atoms === null)) {
    return true;
  } else if (al_truthy(xaMtyTmsCoversP(tms, nth(head(head(atoms)), ms), tail(head(atoms)), ex, cx))) {
    return xaMtyCoversAtomsP(tail(atoms), ms, tms, ex, cx);
  } else {
    return null;
  }
}

/** True when every pattern field summary matches every value of record view `fv`. */
function xaMtyRecFieldsOkP(fs, fv, cx) {
  if ((fs === null)) {
    return true;
  } else {
    const pf = head(fs);
    const mode = nth(1n, pf);
    const rf = xaAirOptBwHeadGroup(xaGtrecFFields(fv), head(pf));
    const ok = ((rf === null) ? (
      al_equal(mode, "dflt") ||
      (
        al_equal(mode, "opt") &&
        (
          al_equal(head(nth(2n, pf)), "w") ||
          (al_equal(head(nth(2n, pf)), "nil") && al_bool((xaGtrecFOpen(fv) === null)))
        )
      )
    ) : (al_truthy(nth(1n, rf)) ? xaMtySubOkP(nth(2n, pf), nth(2n, rf), cx) : (al_equal(mode, "req") ? null : (al_equal(mode, "dflt") ? true : (al_equal(head(nth(2n, pf)), "w") && true)))));
    return (al_truthy(ok) ? xaMtyRecFieldsOkP(tail(fs), fv, cx) : null);
  }
}

/** True when every key of record fields `rfs` is listed in pattern fields `fs`. */
function xaMtyAllListedP(rfs, fs) {
  if ((rfs === null)) {
    return true;
  } else if ((assoc(head(head(rfs)), fs) === null)) {
    return null;
  } else {
    return xaMtyAllListedP(tail(rfs), fs);
  }
}

/**
 * Record pattern coverage: a closed pattern listing every key of a closed record, or an open pattern listing only
 * keys the record declares, with irrefutable (or the field's singleton) sub-patterns; `(record &open)` covers maps.
 */
function xaMtyRecCoversP(closed, fs, m, cls, cx) {
  if (al_equal(cls, "MAP")) {
    return (al_bool((!al_truthy(closed))) && al_bool((fs === null)));
  } else if (al_equal(cls, "R")) {
    const fv = xaGtrecFlat(m, nth(0n, cx));
    return (
      al_truthy((
        (!al_truthy(closed))
          ? true
          : ((xaGtrecFOpen(fv) === null) ? xaMtyAllListedP(xaGtrecFFields(fv), fs) : null)
      ))
        ? xaMtyRecFieldsOkP(fs, fv, cx)
        : null
    );
  } else {
    return null;
  }
}

/** Atoms of `atoms` not covered by any summary of `sums`. */
function xaMtyUncovered(atoms, sums, ms, cx, acc) {
  if ((atoms === null)) {
    return reverse(acc);
  } else {
    const a = head(atoms);
    return xaMtyUncovered(tail(atoms), sums, ms, cx, (al_truthy(xaMtySumsCoversP(sums, nth(head(a), ms), tail(a), cx)) ? acc : cons(a, acc)));
  }
}

/** True when summary `s` may match some atom of `atoms`. */
function xaMtyAnyMayP(s, atoms, ms, cx) {
  if ((atoms === null)) {
    return null;
  } else if (al_truthy(xaMtySumMayP(s, nth(head(head(atoms)), ms), tail(head(atoms)), cx))) {
    return true;
  } else {
    return xaMtyAnyMayP(s, tail(atoms), ms, cx);
  }
}

/** Display of an atom for the exhaustiveness diagnostic. */
function xaMtyAtomDisp(a, ms, cx) {
  const cls = tail(a);
  const m = nth(head(a), ms);
  if (al_equal(cls, "FIX")) {
    return "i64";
  } else if (al_equal(cls, "BIG")) {
    return "int outside i64";
  } else if (al_equal(cls, "F64")) {
    return "f64";
  } else if (al_equal(cls, "STR")) {
    return "str";
  } else if (al_equal(cls, "SYM")) {
    return "sym";
  } else if (al_equal(cls, "T")) {
    return "t";
  } else if (al_equal(cls, "NIL")) {
    return "nil";
  } else if (al_equal(cls, "PAIR")) {
    return "non-empty list";
  } else if (al_truthy(xaMtyPfxP(cls, "SYM:"))) {
    return ("'" + al_sub(cls, 4n, al_len(cls)));
  } else if (al_truthy(xaMtyPfxP(cls, "D:"))) {
    return ("variant " + (al_sub(cls, 2n, al_len(cls)) + (" of " + xaMtyFmt(m, cx))));
  } else {
    return xaMtyFmt(m, cx);
  }
}

/** Admissibility (rule 2) of a top-level type pattern against the residual atoms. */
function xaMtyChkAdmissible(s, res, ms, st, cx) {
  const tr = xaMtyTyTerm(nth(1n, s), cx);
  const tms = xaMtyMembers(head(tr), nth(0n, cx));
  const ex = (al_truthy(tail(tr)) ? sym("ref") : xaMtyExactP(head(tr), null, cx));
  return xaMtyAdmLoop(res, tms, head(tr), ex, nth(1n, s), ms, st, cx);
}

/**
 * Walks the residual atoms for `xa-mty-chk-admissible`; an exact pattern decides every member but a newtype one,
 * whose erased values pass the test without being values of the pattern type, and a forgery of a nominal member of
 * the pattern (`xa-mty-tms-forge-p`).
 */
function xaMtyAdmLoop(res, tms, term, ex, rawt, ms, st, cx) {
  if ((res === null)) {
    return true;
  } else {
    const a = head(res);
    const m = nth(head(a), ms);
    const cls = tail(a);
    if (al_truthy(xaMtyAdmBadP(m, cls, tms, term, ex, cx))) {
      return xaMtyErr(cx, ("type pattern " + (xaMtyRawDisp(rawt) + (" cannot be decided against " + (xaMtyFmt(st, cx) + (": " + (xaMtyFmt(m, cx) + (" passes the same runtime test" + xaMtyAdmHint(m, al_or(xaMtyNtMemberP(m, nth(1n, cx)), () => xaMtyNtTmsMayP(tms, m, cls, cx)), cx)))))))));
    } else {
      return xaMtyAdmLoop(tail(res), tms, term, ex, rawt, ms, st, cx);
    }
  }
}

/**
 * True when atom `(m . cls)` passes the test of pattern members `tms` (of type `term`, exact when `ex` is `t`,
 * refined when `ex` is `'ref`) without being a value of it: an erased refined pattern never decides any passing atom.
 */
function xaMtyAdmBadP(m, cls, tms, term, ex, cx) {
  return (
    al_truthy(xaMtyTmsMayP(tms, m, cls, cx))
      ? (
        (al_eq(ex, sym("ref")) || al_equal(cls, "ANY") || (xaMtySubP(m, term, cx) === null))
          ? (
            (!(al_eq(ex, true)))
              ? true
              : al_or(xaMtyNtMemberP(m, nth(1n, cx)), () => xaMtyTmsForgeP(tms, m, cls, cx))
          )
          : null
      )
      : null
  );
}

/**
 * True when atom `(m . cls)` passes the test of a struct or ADT member of pattern members `tms` as a forgery of it
 * (`xa-mty-forge-p`, every variant of an ADT considered), which no exactness of the pattern decides, or the test of a
 * record member holding such a field (`xa-mty-rec-fld-bad-p`).
 */
function xaMtyTmsForgeP(tms, m, cls, cx) {
  if ((tms === null)) {
    return null;
  } else if (al_truthy(xaMtyTmForgeP(head(tms), m, cls, cx))) {
    return true;
  } else {
    return xaMtyTmsForgeP(tail(tms), m, cls, cx);
  }
}

/** `xa-mty-tms-forge-p` for one pattern member `tm` whose test the atom may pass: a nominal (no newtype), or a record. */
function xaMtyTmForgeP(tm, m, cls, cx) {
  const nm = xaMtyNom(tm);
  if (al_truthy(xaMtyNtMemberP(tm, nth(1n, cx)))) {
    return null;
  } else if ((xaMtyTmMayP(tm, m, cls, cx) === null)) {
    return null;
  } else if ((!(nm === null))) {
    return xaMtyForgeP(nm, null, m, cls, cx);
  } else if ((pairp(tm) && al_equal(head(tm), "g") && al_truthy(xaGtrecNameP(nth(1n, tm))))) {
    return xaMtyRecFldBadP(tm, m, cx);
  } else {
    return null;
  }
}

/**
 * True when the record type pattern member `tm` (exact, so every field type is) would read a field of member `m` its
 * test does not decide: the field's type is not admissible (`xa-mty-adm-bad-p`) against the type `m` gives the key
 * (`xa-mty-key-type`), so `(: r (record (:d DO)))` cannot read a forging `(tuple i64 UserId)`, a type parameter or a
 * newtype over `DO` under `:d` as a `DO`, exactly as `(record (:d (: d DO)))` cannot.
 */
function xaMtyRecFldBadP(tm, m, cx) {
  return xaMtyRecFldLoop(xaGtrecFFields(xaGtrecFlat(tm, nth(0n, cx))), m, cx);
}

/** Worker of `xa-mty-rec-fld-bad-p` over the pattern's fields `(key required type)`. */
function xaMtyRecFldLoop(fs, m, cx) {
  if ((fs === null)) {
    return null;
  } else if (al_truthy((() => {
    const kt = xaMtyKeyType(m, head(head(fs)), cx);
    return ((!(al_eq(kt, sym("none")))) ? xaMtyTypeAdmBadP(nth(2n, head(fs)), kt, cx) : null);
  })())) {
    return true;
  } else {
    return xaMtyRecFldLoop(tail(fs), m, cx);
  }
}

/**
 * Value type member `m` gives key `k` under a record test: a record's declared field type (`'none` when a closed one
 * lacks the key or `m` is a length-indexed vector, never a map), a typed map's value type, a rigid member itself, and
 * for a key an open record does not declare a rigid unknown (its value may be anything, as `xa-mty-open-field` has
 * it, never a gradual `any`), else `any`.
 */
function xaMtyKeyType(m, k, cx) {
  if ((m === null)) {
    return null;
  } else if ((pairp(m) && al_equal(head(m), "g") && al_truthy(xaGtrecNameP(nth(1n, m))))) {
    const fv = xaGtrecFlat(m, nth(0n, cx));
    const rf = xaAirOptBwHeadGroup(xaGtrecFFields(fv), k);
    if ((!(rf === null))) {
      return nth(2n, rf);
    } else if (al_truthy(xaGtrecFOpen(fv))) {
      return ["tp", "__xa_open_key"];
    } else {
      return sym("none");
    }
  } else if ((pairp(m) &&
    al_truthy(xaStrIn(head(m), "g", "m")) &&
    al_equal(nth(1n, m), "map") &&
    pairp(tail(nth(2n, m))))) {
    if (al_equal(xaGtypDeref(nth(1n, nth(2n, m)), nth(0n, cx)), "__het__")) {
      return null;
    } else {
      return nth(1n, nth(2n, m));
    }
  } else if ((pairp(m) && al_equal(head(m), "vn"))) {
    return sym("none");
  } else if (al_truthy(xaMtyRigidP(m))) {
    return m;
  } else {
    return null;
  }
}

/** True when pattern type `tk` is not admissible against some atom of type `kt` (`xa-mty-adm-bad-p`). */
function xaMtyTypeAdmBadP(tk, kt, cx) {
  const ms = xaMtyMembers(kt, nth(0n, cx));
  return xaMtyAtomsAdmBadP(xaMtyAtoms(ms, 0n, nth(1n, cx), null), ms, xaMtyMembers(tk, nth(0n, cx)), tk, xaMtyExactP(tk, null, cx), cx);
}

/** Worker of `xa-mty-type-adm-bad-p` over the atoms of `ms`. */
function xaMtyAtomsAdmBadP(atoms, ms, tms, tk, ex, cx) {
  if ((atoms === null)) {
    return null;
  } else if (al_truthy(xaMtyAdmBadP(nth(head(head(atoms)), ms), tail(head(atoms)), tms, tk, ex, cx))) {
    return true;
  } else {
    return xaMtyAtomsAdmBadP(tail(atoms), ms, tms, tk, ex, cx);
  }
}

/**
 * Advice closing an admissibility diagnostic for member `m`: a newtype on either side (`nt`) shares its base's
 * representation, so no runtime test separates them; a type parameter or a length-indexed vector may hold any
 * representation (`xa-mty-rigid-p`); an `any` value may be a vector forging the header; otherwise an earlier arm or an
 * element test does.
 */
function xaMtyAdmHint(m, nt, cx) {
  if (al_truthy(nt)) {
    return " (a newtype is erased to its base representation, so no runtime test tells them apart)";
  } else if (al_truthy(xaMtyRigidP(m))) {
    return " (its values may have any representation, so no runtime test tells them apart)";
  } else if (((m === null) || al_equal(m, "__unk__"))) {
    return " (an any value may be a vector forging its header, so no runtime test decides it; give the value a precise type)";
  } else {
    return (" (match " + (xaMtyFmt(m, cx) + " first or test the elements)"));
  }
}

/** True when a newtype member of pattern members `tms` may accept atom `(m . cls)`. */
function xaMtyNtTmsMayP(tms, m, cls, cx) {
  if ((tms === null)) {
    return null;
  } else if ((al_truthy(xaMtyNtMemberP(head(tms), nth(1n, cx))) &&
    al_truthy(xaMtyTmMayP(head(tms), m, cls, cx)))) {
    return true;
  } else {
    return xaMtyNtTmsMayP(tail(tms), m, cls, cx);
  }
}

/**
 * Admissibility of a struct, variant or record arm (summary `s`, an `or` of them included) against the residual atoms
 * `res`: a newtype member over that nominal (`(or P2 Pt)` for `(Pt a b)`, `(or Sh Shape)` for `(Circle r)`), or over a
 * map, record or unknown base for a record arm (`(or FakeRec (record (:f Port)))`), passes the arm's test exactly as
 * the base's own values do, so the arm could neither tell them apart nor keep its identity; a plain vector or an
 * unknown value forging the nominal's header is refused as a type pattern of that nominal is (`xa-mty-nom-forge-p`).
 */
function xaMtyChkNomAdm(s, pat, res, ms, st, cx) {
  const a = xaMtyNomNtHit([s], res, ms, cx);
  if ((a === null)) {
    return true;
  } else {
    const m = nth(head(a), ms);
    return xaMtyErr(cx, ("pattern " + (formatSexp(pat) + (" cannot be decided against " + (xaMtyFmt(st, cx) + (": " + (xaMtyFmt(m, cx) + (" passes the same runtime test" + xaMtyAdmHint(m, xaMtyNtMemberP(m, nth(1n, cx)), cx)))))))));
  }
}

/**
 * First residual atom a struct, variant or record summary on the worklist `stk` (an `or` spread) cannot decide (a
 * newtype member matching through its erased base, or a forgery), else nil; an atom, so an `any` member is a hit too.
 */
function xaMtyNomNtHit(stk, res, ms, cx) {
  if ((stk === null)) {
    return null;
  } else if ((al_equal(head(head(stk)), "or") && pairp(nth(1n, head(stk))))) {
    return xaMtyNomNtHit(xaAppendFast(nth(1n, head(stk)), tail(stk)), res, ms, cx);
  } else if (al_truthy(xaStrIn(head(head(stk)), "struct", "var", "rec"))) {
    const a = (
      al_equal(head(head(stk)), "rec")
        ? xaMtyRecNtAtom(head(stk), res, ms, cx)
        : xaMtyNomNtAtom(head(stk), res, ms, cx)
    );
    if ((a === null)) {
      return xaMtyNomNtHit(tail(stk), res, ms, cx);
    } else {
      return a;
    }
  } else {
    return xaMtyNomNtHit(tail(stk), res, ms, cx);
  }
}

/**
 * First atom of `res` with a newtype member that record summary `s` may match (its erased base is a map, a record or
 * unknown, `xa-mty-nt-classes`), else nil.
 */
function xaMtyRecNtAtom(s, res, ms, cx) {
  if ((res === null)) {
    return null;
  } else {
    const m = nth(head(head(res)), ms);
    if ((al_truthy(xaMtyNtMemberP(m, nth(1n, cx))) &&
      al_truthy(xaMtySumMayP(s, m, tail(head(res)), cx)))) {
      return head(res);
    } else {
      return xaMtyRecNtAtom(s, tail(res), ms, cx);
    }
  }
}

/**
 * First atom of `res` that struct or variant summary `s` cannot decide: a newtype member whose erased base is the
 * nominal of `s` at the atom class `s` tests (`"S"`, or `"D:<variant>"`) or is unknown (an `"ANY"` atom: a parametric
 * base, a generic newtype over `(? (D a))` included), or a forgery of the nominal (`xa-mty-nom-forge-p`), else nil.
 */
function xaMtyNomNtAtom(s, res, ms, cx) {
  if ((res === null)) {
    return null;
  } else {
    const m = nth(head(head(res)), ms);
    const cls = tail(head(res));
    if (((al_truthy(xaMtyNtMemberP(m, nth(1n, cx))) &&
        (al_equal(cls, "ANY") ||
          (al_truthy(xaMtyRtNomP(m, nth(1n, s), nth(1n, cx))) &&
            al_truthy((al_equal(head(s), "var") ? al_equal(cls, ("D:" + nth(2n, s))) : al_equal(cls, "S")))))) ||
      al_truthy(xaMtyNomForgeP(s, m, cls, cx)))) {
      return head(res);
    } else {
      return xaMtyNomNtAtom(s, tail(res), ms, cx);
    }
  }
}

/**
 * True when atom `(m . cls)` may forge the nominal of struct or variant summary `s` (`xa-mty-forge-p`, for the
 * summary's own variant).
 */
function xaMtyNomForgeP(s, m, cls, cx) {
  return xaMtyForgeP(nth(1n, s), (al_equal(head(s), "var") ? nth(2n, s) : null), m, cls, cx);
}

/**
 * True when atom `(m . cls)` may pass the header test of struct or ADT `nm` (of its variant `v`, of any variant when
 * `v` is nil) without being a value of it, so a pattern of `nm` would type what it reads as the declared fields: a
 * plain vector that may hold the header (`xa-mty-vec-sym-p`) when `nm` is inexact (parameterized, or holding a refined
 * newtype or an effect claim) or its slots do not soundly fill the fields (`xa-mty-vec-forge-bad-p`; the header test
 * checks the tag and the length, never a field, while no plain vector passes the test of a raw unboxed struct,
 * `xa-mty-raw-struct-p`), a value of a known type whose classes are unknown (`xa-mty-rigid-p`), or an `any` / `"__unk__"`
 * value when no unknown value may be cast to `nm` (`xa-gtyp-eff-cast-bad-p`), when `m` is `"__unk__"` on a boxed nominal,
 * or under `--strict-types` when a boxed nominal pattern would type a declared field (`xa-mty-payload-p`). Unboxed raw
 * structs are exempt for both `any` and `"__unk__"` because their module-qualified raw tag cannot be forged by a vector.
 */
function xaMtyForgeP(nm, v, m, cls, cx) {
  const nt = xaMtyOpenAdt(("struct:" + nm), cx);
  if (al_equal(cls, "VEC")) {
    return (
      al_truthy(xaMtyVecSymP(m, xaMtyHdrKind(nm, cx), cx))
        ? (
          (xaMtyExactP(nt, null, cx) === null)
            ? true
            : ((xaMtyRawStructP(nm, cx) === null) ? xaMtyVecForgeBadP(nm, v, m, cx) : null)
        )
        : null
    );
  } else if (al_equal(cls, "ANY")) {
    return al_or(
      xaMtyRigidP(m),
      () => (
        (al_equal(m, "__unk__") && (xaMtyRawStructP(nm, cx) === null))
          ? true
          : al_or(
            xaGtypEffCastBadP(nt, nth(0n, cx)),
            () => (
              (m === null)
                ? (
                  (xaMtyRawStructP(nm, cx) === null)
                    ? (al_truthy(xaGtypSubstStrictP(nth(0n, cx))) ? xaMtyPayloadP(nm, v, cx) : null)
                    : null
                )
                : null
            )
          )
      )
    );
  } else {
    return null;
  }
}

/**
 * True when a pattern of nominal `nm` types a declared field: its variant `v` has one (an unknown variant fails
 * closed), some variant has one when `v` is nil, the struct has one; an unknown nominal fails closed.
 */
function xaMtyPayloadP(nm, v, cx) {
  const tm = xaSbGetVal((" ?typmeta:" + nm), nth(1n, cx));
  if ((pairp(tm) === null)) {
    return true;
  } else if (al_truthy(nth(3n, tm))) {
    return xaMtyVarsPayloadP(nth(2n, tm), v);
  } else {
    return pairp(nth(2n, tm));
  }
}

/** Worker of `xa-mty-payload-p` over an ADT's raw variants `(name T ...)` (a nullary one lists no type). */
function xaMtyVarsPayloadP(vs, v) {
  if ((vs === null)) {
    return al_bool((!(v === null)));
  } else if (((!(v === null)) &&
    (!(al_equal(stringDowncase(al_str((pairp(head(vs)) ? head(head(vs)) : head(vs)))), v))))) {
    return xaMtyVarsPayloadP(tail(vs), v);
  } else if ((pairp(head(vs)) && pairp(tail(head(vs))))) {
    return true;
  } else if ((v === null)) {
    return xaMtyVarsPayloadP(tail(vs), v);
  } else {
    return null;
  }
}

/**
 * True when struct `nm` has the unboxed raw `f64` or `i64` representation codegen picks (a monomorphic struct of one to
 * six such fields, `xa-typ-all-f64-fields-p`, `xa-typ-all-i64-fields-p`), whose header test no plain vector passes.
 */
function xaMtyRawStructP(nm, cx) {
  const rec = xaSbGetVal(("struct:" + nm), nth(1n, cx));
  return (
    pairp(rec)
      ? (
        numberp(head(rec))
          ? (
            (head(rec) >= 0n)
              ? (
                (xaTypStypesGenericP(("struct:" + nm), nth(1n, cx)) === null)
                  ? al_or(xaTypAllF64FieldsP(tail(rec)), () => xaTypAllI64FieldsP(tail(rec)))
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
 * True for a member of a known type whose runtime classes are unknown (a rigid type parameter `("tp" a)`, a
 * length-indexed vector): unlike `any`, which casts gradually, its values are never values of a nominal, yet any of
 * them may pass the nominal's test (a type parameter may stand for a forging tuple, or for the nominal at other type
 * arguments). An unbound inference variable is gradual; applications, heterogeneous vectors and functions have
 * classes of their own (`xa-mty-classes`).
 */
function xaMtyRigidP(m) {
  return (pairp(m) && al_bool((!(al_truthy(xaStrIn(head(m), "uv", "g", "m", "h", "fn", "vn"))))));
}

/**
 * True when vector member `m` may pass the header test of a variant `v` of the claim-free monomorphic nominal `nm` (of
 * every variant when `v` is nil, of the struct itself) holding slots that do not soundly fill the variant's declared
 * fields (`xa-mty-slots-ok-p`), which a pattern of it would read at their declared types; an unknown nominal fails
 * closed.
 */
function xaMtyVecForgeBadP(nm, v, m, cx) {
  const tm = xaSbGetVal((" ?typmeta:" + nm), nth(1n, cx));
  if ((pairp(tm) === null)) {
    return true;
  } else if (al_truthy(nth(3n, tm))) {
    return xaMtyVarsBadP(nth(2n, tm), v, nth(1n, tm), m, cx, null);
  } else {
    return xaMtyFldsBadP(nth(2n, tm), nth(1n, tm), m, cx);
  }
}

/**
 * Worker of `xa-mty-vec-forge-bad-p` over an ADT's raw variants `(name T ...)` (a nullary one lists no type); `hit`
 * records that variant `v` was met, so a variant missing from the declaration fails closed.
 */
function xaMtyVarsBadP(vs, v, tps, m, cx, hit) {
  if ((vs === null)) {
    return (al_bool((!(v === null))) && al_bool((hit === null)));
  } else if ((pairp(head(vs)) && ((v === null) || al_equal(stringDowncase(al_str(head(head(vs)))), v)))) {
    if (al_truthy(xaMtyFldsBadP(tail(head(vs)), tps, m, cx))) {
      return true;
    } else {
      return xaMtyVarsBadP(tail(vs), v, tps, m, cx, true);
    }
  } else {
    return xaMtyVarsBadP(tail(vs), v, tps, m, cx, hit);
  }
}

/**
 * True when vector member `m` may hold `n + 1` slots for the `n` raw field types `raws` (declared under parameters
 * `tps`, read as the claim tables read declarations) and its slots do not soundly fill them.
 */
function xaMtyFldsBadP(raws, tps, m, cx) {
  const ss = xaMtyVecSlots(m, xaListLen(raws), cx);
  if (al_eq(ss, sym("none"))) {
    return null;
  } else if (al_eq(ss, sym("bad"))) {
    return true;
  } else {
    return al_bool((xaMtySlotsOkP(ss, xaGtypRawList(raws, xaGtypClaimTmap(tps, null), nth(1n, cx), null), cx) === null));
  }
}

/**
 * Types of slots 1..`n` of a value of vector member `m` with the `n + 1` slots a header test for `n` fields requires:
 * a `(vec T)` repeats `T`, a tuple or a heterogeneous vector gives its own slots (an unknown one, and every slot of a
 * bare vector, is `any`); `'none` when no value of `m` has that length (a tuple of another arity), `'bad` for an erased
 * newtype, whose base slots are not read here.
 */
function xaMtyVecSlots(m, n, cx) {
  if (al_truthy(xaMtyNtMemberP(m, nth(1n, cx)))) {
    return sym("bad");
  } else if ((pairp(m) &&
    al_truthy(xaStrIn(head(m), "g", "m")) &&
    al_equal(nth(1n, m), "vec") &&
    pairp(nth(2n, m)))) {
    return xaMtyRepN(head(nth(2n, m)), n, null);
  } else if ((pairp(m) &&
    al_truthy(xaStrIn(head(m), "g", "m")) &&
    al_equal(nth(1n, m), "tuple") &&
    pairp(nth(2n, m)))) {
    if (al_equal(xaListLen(nth(2n, m)), (n + 1n))) {
      return tail(nth(2n, m));
    } else {
      return sym("none");
    }
  } else if ((pairp(m) && al_equal(head(m), "vn") && al_equal(nth(1n, m), "vec"))) {
    const ln = xaVluDerefLen(nth(3n, m), nth(0n, cx));
    if ((numberp(ln) && (!(al_equal(ln, (n + 1n)))))) {
      return sym("none");
    } else {
      return xaMtyRepN(nth(2n, m), n, null);
    }
  } else if ((pairp(m) && al_equal(head(m), "h"))) {
    return xaMtyHetSlots((pairp(tail(tail(m))) ? nth(2n, m) : null), 1n, n, null);
  } else {
    return xaMtyRepN(null, n, null);
  }
}

/** A list of `n` copies of `x`. */
function xaMtyRepN(x, n, acc) {
  if ((n > 0n)) {
    return xaMtyRepN(x, (n - 1n), cons(x, acc));
  } else {
    return acc;
  }
}

/** Slots `i`..`n` of heterogeneous slot types `ds` (`any` past its end). */
function xaMtyHetSlots(ds, i, n, acc) {
  if ((i > n)) {
    return reverse(acc);
  } else {
    return xaMtyHetSlots(ds, (i + 1n), n, cons(xaNthSafe(i, ds), acc));
  }
}

/** True when slot types `ss` soundly fill field types `fs`, position by position (`xa-mty-slot-ok-p`). */
function xaMtySlotsOkP(ss, fs, cx) {
  if (((ss === null) || (fs === null))) {
    return true;
  } else if (al_truthy(xaMtySlotOkP(head(ss), head(fs), cx))) {
    return xaMtySlotsOkP(tail(ss), tail(fs), cx);
  } else {
    return null;
  }
}

/**
 * True when every value of slot type `s` is a value of field type `f` (`xa-mty-sub-p`), or, outside `--strict-types`,
 * `s` is unknown or holds an `any` hole and unifies with `f` gradually (refused for a field making a claim, as an `any`
 * value cast to the nominal itself is).
 */
function xaMtySlotOkP(s, f, cx) {
  return al_or(
    xaMtySubP(s, f, cx),
    () => (
      (xaGtypSubstStrictP(nth(0n, cx)) === null)
        ? (
          al_truthy(((xaGtypDeref(s, nth(0n, cx)) === null) ? true : xaMtyHolesP([s], nth(0n, cx), 0n)))
            ? al_bool((!(head(xaGtypUnifyOne(s, f, nth(3n, cx))) === null)))
            : null
        )
        : null
    )
  );
}

/** Record members of `ms`. */
function xaMtyRecMembers(ms, acc) {
  if ((ms === null)) {
    return reverse(acc);
  } else if ((pairp(head(ms)) && al_equal(head(head(ms)), "g") && al_truthy(xaGtrecNameP(nth(1n, head(ms)))))) {
    return xaMtyRecMembers(tail(ms), cons(head(ms), acc));
  } else {
    return xaMtyRecMembers(tail(ms), acc);
  }
}

/**
 * Record pattern rules (rule 5) against a scrutinee with exactly one record member `r`: unknown keys and
 * `:opt` on a required key.
 */
function xaMtyChkRecSingle(fs, r, cx) {
  if ((fs === null)) {
    return true;
  } else {
    const pf = head(fs);
    const fv = xaGtrecFlat(r, nth(0n, cx));
    const rf = xaAirOptBwHeadGroup(xaGtrecFFields(fv), head(pf));
    if (((rf === null) && (xaGtrecFOpen(fv) === null))) {
      return xaMtyErr(cx, ("record pattern key " + (head(pf) + (" is not a key of " + xaMtyFmt(r, cx)))));
    } else if (((!(rf === null)) && al_truthy(nth(1n, rf)) && (!(al_equal(nth(1n, pf), "req"))))) {
      return xaMtyErr(cx, ("key " + (head(pf) + (" is required in " + (xaMtyFmt(r, cx) + "; drop :opt")))));
    } else {
      return xaMtyChkRecSingle(tail(fs), r, cx);
    }
  }
}

/** Rule 5 for a top-level record arm `i`. */
function xaMtyChkRecArm(s, pat, i, atoms, ms, st, cx) {
  const rms = xaMtyRecMembers(ms, null);
  if ((pairp(rms) &&
    (tail(rms) === null) &&
    (xaMtyHasAnyP(atoms) === null) &&
    al_equal(xaListLen(ms), 1n))) {
    return xaMtyChkRecSingle(nth(2n, s), head(rms), cx);
  } else if ((pairp(rms) && (tail(rms) === null))) {
    return xaMtyChkRecOptOnly(nth(2n, s), head(rms), cx);
  } else {
    return true;
  }
}

/** `:opt` on a key the single record member requires. */
function xaMtyChkRecOptOnly(fs, r, cx) {
  if ((fs === null)) {
    return true;
  } else {
    const pf = head(fs);
    const rf = xaAirOptBwHeadGroup(xaGtrecFFields(xaGtrecFlat(r, nth(0n, cx))), head(pf));
    if (((!(rf === null)) && al_truthy(nth(1n, rf)) && (!(al_equal(nth(1n, pf), "req"))))) {
      return xaMtyErr(cx, ("key " + (head(pf) + (" is required in " + (xaMtyFmt(r, cx) + "; drop :opt")))));
    } else {
      return xaMtyChkRecOptOnly(tail(fs), r, cx);
    }
  }
}

/** Reachability (rule 8) and the never-matching arm diagnostic (rule 5). */
function xaMtyChkReach(s, pat, i, res, atoms, ms, st, cx) {
  if (al_truthy(xaMtyAnyMayP(s, res, ms, cx))) {
    return true;
  } else if ((xaMtyAnyMayP(s, atoms, ms, cx) === null)) {
    return xaMtyErr(cx, ("match arm " + (al_str(i) + (" (" + (formatSexp(pat) + (") can never match " + xaMtyFmt(st, cx)))))));
  } else {
    return xaMtyErr(cx, ("unreachable match arm " + (al_str(i) + (" (" + (formatSexp(pat) + "): every value it matches is matched by an earlier arm")))));
  }
}

/** Missing variants recorded by the expander's matrix for data type `d`, or `'all` when `d` has no entry. */
function xaMtyInfoMissing(d, info) {
  if ((info === null)) {
    return sym("all");
  } else if (al_equal(head(head(info)), d)) {
    return nth(2n, head(info));
  } else {
    return xaMtyInfoMissing(d, tail(info));
  }
}

/**
 * True when an atom list holds a gradual `any` member (plain `any`, explicit `("ea")`, or an unbound inference
 * variable) rather than a rigid type parameter `("tp" ...)` or opaque `"__unk__"`.
 */
function xaMtyGradualAnyP(atoms, ms) {
  if ((atoms === null)) {
    return null;
  } else if ((al_equal(tail(head(atoms)), "ANY") &&
    al_truthy((() => {
      const m = nth(head(head(atoms)), ms);
      return ((m === null) ? true : al_or(xaGtypEaP(m), () => (pairp(m) && al_equal(head(m), "uv"))));
    })()))) {
    return true;
  } else {
    return xaMtyGradualAnyP(tail(atoms), ms);
  }
}

/**
 * Exhaustiveness (rule 7): every residual atom must be covered by the variant matrix, unless a gradual `any` atom
 * exists outside `--strict-types` (rigid type parameters `("tp" ...)` and opaque `"__unk__"` always require coverage).
 */
function xaMtyChkExhaust(res, atoms, ms, st, info, cx) {
  if (((xaGtypSubstStrictP(nth(0n, cx)) === null) && al_truthy(xaMtyGradualAnyP(atoms, ms)))) {
    return true;
  } else if ((res === null)) {
    return true;
  } else {
    const a = head(res);
    const cls = tail(a);
    const miss = (
      al_truthy(xaMtyPfxP(cls, "D:"))
        ? xaMtyInfoMissing(xaMtyNom(nth(head(a), ms)), info)
        : sym("all")
    );
    if (((!(al_eq(miss, sym("all")))) &&
      (xaAirDualStrMemP(al_sub(cls, 2n, al_len(cls)), miss) === null))) {
      return xaMtyChkExhaust(tail(res), atoms, ms, st, info, cx);
    } else {
      return xaMtyErr(cx, ("non-exhaustive match on " + (xaMtyFmt(st, cx) + (": missing " + xaMtyAtomDisp(a, ms, cx)))));
    }
  }
}

/** Applies rule 5 (`xa-mty-chk-rec-arm`) to a top-level record summary and every record leaf inside a top-level `or`. */
function xaMtyChkRecArms(stk, pat, i, atoms, ms, st, cx) {
  if ((stk === null)) {
    return true;
  } else if ((al_equal(head(head(stk)), "or") && pairp(nth(1n, head(stk))))) {
    return xaMtyChkRecArms(xaAppendFast(nth(1n, head(stk)), tail(stk)), pat, i, atoms, ms, st, cx);
  } else if (al_equal(head(head(stk)), "rec")) {
    const _ok = xaMtyChkRecArm(head(stk), pat, i, atoms, ms, st, cx);
    return xaMtyChkRecArms(tail(stk), pat, i, atoms, ms, st, cx);
  } else {
    return xaMtyChkRecArms(tail(stk), pat, i, atoms, ms, st, cx);
  }
}

/** Walks the arms of a typed match: admissibility, record rules, reachability, then exhaustiveness. */
function xaMtyArmLoop(arms, i, res, atoms, ms, st, info, cx) {
  if ((arms === null)) {
    return xaMtyChkExhaust(res, atoms, ms, st, info, cx);
  } else {
    const a = head(arms);
    const pat = nth(0n, a);
    const s = nth(1n, a);
    const _adm = (al_equal(head(s), "ty") ? xaMtyChkAdmissible(s, res, ms, st, cx) : true);
    const _nom = (
      al_truthy(xaStrIn(head(s), "struct", "var", "or", "rec"))
        ? xaMtyChkNomAdm(s, pat, res, ms, st, cx)
        : true
    );
    const _rec = (
      al_truthy(xaStrIn(head(s), "rec", "or"))
        ? xaMtyChkRecArms([s], pat, i, atoms, ms, st, cx)
        : true
    );
    const _reach = (al_truthy(nth(3n, a)) ? true : xaMtyChkReach(s, pat, i, res, atoms, ms, st, cx));
    const nres = (al_truthy(nth(2n, a)) ? res : xaMtyUncovered(res, [s], ms, cx, null));
    return xaMtyArmLoop(tail(arms), (i + 1n), nres, atoms, ms, st, info, cx);
  }
}

/** Analysis of a typed match over scrutinee type `st`. */
function xaMtyAnalyze(st, arms, info, cx) {
  const ms = xaMtyMembers(st, nth(0n, cx));
  const atoms = xaMtyAtoms(ms, 0n, nth(1n, cx), null);
  return xaMtyArmLoop(arms, 1n, atoms, atoms, ms, st, info, cx);
}

/**
 * First newtype member of type `t0` erased to the struct or ADT named `nm` (its values pass every pattern of `nm`),
 * else nil.
 */
function xaMtyNtOverNom(t0, nm, cx) {
  return xaMtyNtOverLoop(xaMtyMembers(t0, nth(0n, cx)), nm, cx);
}

/** Worker of `xa-mty-nt-over-nom` over the members `ms`. */
function xaMtyNtOverLoop(ms, nm, cx) {
  if ((ms === null)) {
    return null;
  } else if ((al_truthy(xaMtyNtMemberP(head(ms), nth(1n, cx))) &&
    al_truthy(xaMtyRtNomP(head(ms), nm, nth(1n, cx))))) {
    return head(ms);
  } else {
    return xaMtyNtOverLoop(tail(ms), nm, cx);
  }
}

/**
 * Admissibility of a plain variant `match` arm of data type `nm` over a value of static type `t0` (the legacy match a
 * typed one is not, read at its field binders): a newtype over `nm` among the members passes the arm's test like the
 * base's own values, so the arm is refused as `xa-mty-chk-nom-adm` refuses one in a typed match.
 */
function xaMtyChkNomMember(t0, nm, cx) {
  const m = xaMtyNtOverNom(t0, nm, cx);
  if ((m === null)) {
    return true;
  } else {
    return xaMtyErr(cx, ("a " + (nm + (" variant pattern cannot be decided against " + (xaMtyFmt(t0, cx) + (": " + (xaMtyFmt(m, cx) + (" passes the same runtime test" + xaMtyAdmHint(m, true, cx)))))))));
  }
}

/** Resolves an ADT discriminant integer `tagk` to `(adt-name . variant-name)` via `st0`, or nil when unknown. */
function xaMtyTagVarInfo(tagk, st0) {
  const dt = xaSbGetVal(("datatag:" + al_str(tagk)), st0);
  if ((stringp(dt) && al_truthy(xaTypIsStructP(dt)))) {
    const adt = al_sub(dt, 7n, al_len(dt));
    const dhit = xaSbGetVal(("data:" + adt), st0);
    const tm = xaSbGetVal((" ?typmeta:" + adt), st0);
    if ((pairp(dhit) && numberp(head(dhit)) && pairp(tm) && pairp(nth(2n, tm)))) {
      const idx = (tagk - head(dhit));
      const rvs = nth(2n, tm);
      if (((idx >= 0n) && (idx < xaListLen(rvs)))) {
        const v = nth(idx, rvs);
        return cons(adt, stringDowncase(al_str((pairp(v) ? head(v) : v))));
      } else {
        return null;
      }
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Runs `xa-mty-chk-nom-adm` for a legacy struct/variant pattern when local `vnm` contains opaque `"__unk__"`. */
function xaMtyChkLegacyUnkNom(vnm, sum_2, pat, env, state, dyn) {
  const hit = xaAvlGet(vnm, head(env));
  if ((hit === null)) {
    return true;
  } else {
    const st = xaGtypDeref(tail(hit), head(dyn));
    const ms = xaMtyMembers(st, head(dyn));
    if ((xaAirDualStrMemP("__unk__", ms) === null)) {
      return true;
    } else {
      const cx = xaMtyCx(state, dyn);
      const atoms = xaMtyAtoms(ms, 0n, nth(1n, cx), null);
      return xaMtyChkNomAdm(sum_2, pat, atoms, ms, st, cx);
    }
  }
}

/**
 * Admissibility check for a legacy `match` boxed-struct or ADT-variant header `and`-test against `"__unk__"`,
 * emitting the clean typed-match diagnostic before the lowered `vec-len`/`vec-ref` checks run.
 */
function xaMtyChkLegacyAnd(expr, env, state, dyn) {
  const spr = xaStructMatchTestPair(expr);
  if ((!(spr === null))) {
    return xaMtyChkLegacyUnkNom(head(spr), ["struct", tail(spr), true], stringToSymbol(tail(spr)), env, state, dyn);
  } else if ((al_equal(xaListLen(tail(expr)), 2n) &&
    pairp(nth(1n, expr)) &&
    al_equal(xaListLen(tail(nth(1n, expr))), 1n) &&
    symbolp(nth(1n, nth(1n, expr))) &&
    pairp(nth(2n, expr)) &&
    symbolp(head(nth(2n, expr))) &&
    al_equal(al_str(head(nth(2n, expr))), "and") &&
    al_equal(xaListLen(tail(nth(2n, expr))), 2n))) {
    const p2b = nth(2n, nth(2n, expr));
    if ((pairp(p2b) &&
      symbolp(head(p2b)) &&
      al_equal(al_str(head(p2b)), "__xa_b_eq") &&
      al_equal(xaListLen(tail(p2b)), 2n) &&
      numberp(nth(2n, p2b)))) {
      const vi = xaMtyTagVarInfo(nth(2n, p2b), al_vec_ref(state, 3n));
      if ((vi === null)) {
        return true;
      } else {
        return xaMtyChkLegacyUnkNom(al_str(nth(1n, nth(1n, expr))), ["var", head(vi), tail(vi), true], stringToSymbol(tail(vi)), env, state, dyn);
      }
    } else {
      return true;
    }
  } else {
    return true;
  }
}

/** Tail-recursive arm loop for `xa-mty-chk-legacy-case` checking each numeric ADT tag clause against `"__unk__"`. */
function xaMtyChkLegacyCaseArms(cls, atoms, ms, st, cx) {
  if ((cls === null)) {
    return true;
  } else {
    const cl = head(cls);
    const ks = (pairp(cl) ? head(cl) : null);
    if ((pairp(ks) && (tail(ks) === null) && numberp(head(ks)))) {
      const vi = xaMtyTagVarInfo(head(ks), nth(1n, cx));
      const _c = (
        (vi === null)
          ? true
          : xaMtyChkNomAdm(["var", head(vi), tail(vi), true], stringToSymbol(tail(vi)), atoms, ms, st, cx)
      );
      return xaMtyChkLegacyCaseArms(tail(cls), atoms, ms, st, cx);
    } else {
      return xaMtyChkLegacyCaseArms(tail(cls), atoms, ms, st, cx);
    }
  }
}

/**
 * Admissibility check for a legacy `match` ADT jump-table `case` against `"__unk__"`, emitting the clean typed-match
 * diagnostic before the lowered `vec-len`/`vec-ref` tag probe runs.
 */
function xaMtyChkLegacyCase(scrut, cls, env, state, dyn) {
  if ((pairp(scrut) &&
    al_equal(head(scrut), sym("if")) &&
    al_equal(xaListLen(tail(scrut)), 3n) &&
    al_equal(nth(3n, scrut), -1n))) {
    const vref = nth(2n, scrut);
    if ((pairp(vref) &&
      symbolp(head(vref)) &&
      al_equal(al_str(head(vref)), "__xa_b_vec-ref") &&
      al_equal(xaListLen(tail(vref)), 2n) &&
      symbolp(nth(1n, vref)) &&
      al_equal(nth(2n, vref), 0n))) {
      const hit = xaAvlGet(al_str(nth(1n, vref)), head(env));
      if ((hit === null)) {
        return true;
      } else {
        const st = xaGtypDeref(tail(hit), head(dyn));
        const ms = xaMtyMembers(st, head(dyn));
        if ((xaAirDualStrMemP("__unk__", ms) === null)) {
          return true;
        } else {
          const cx = xaMtyCx(state, dyn);
          const atoms = xaMtyAtoms(ms, 0n, nth(1n, cx), null);
          return xaMtyChkLegacyCaseArms(cls, atoms, ms, st, cx);
        }
      }
    } else {
      return true;
    }
  } else {
    return true;
  }
}

/** Analysis context from the checker state and the current `dyn`. */
function xaMtyCx(state, dyn) {
  return [head(dyn), al_vec_ref(state, 3n), al_vec_ref(state, 7n), dyn, al_vec_ref(state, 0n)];
}

/** Distinct member indices of `atoms` whose atom passes `pred` over `(m cls)` (`kind` selects the predicate). */
function xaMtyResIdx(atoms, ms, tms, cx, acc) {
  if ((atoms === null)) {
    return reverse(acc);
  } else {
    const a = head(atoms);
    return xaMtyResIdx(tail(atoms), ms, tms, cx, (
      ((xaAirDualStrMemP(head(a), acc) === null) &&
        al_truthy(xaMtyTmsMayP(tms, nth(head(a), ms), tail(a), cx)))
        ? cons(head(a), acc)
        : acc
    ));
  }
}

/**
 * Join of candidate types; a `nil` candidate makes the join of the others optional (`str` + `nil` = `(? str)`)
 * rather than leaving it to the gradual join.
 */
function xaMtyJoinAll(ts, dflt, dyn) {
  if (al_truthy(xaAirDualStrMemP("nil", ts))) {
    const r = xaMtyJoinRaw(xaGtypDropNilLoop(ts, null), "nil", dyn);
    return cons((al_equal(head(r), "nil") ? "nil" : xaGtypMkOpt(head(r))), tail(r));
  } else {
    return xaMtyJoinRaw(ts, dflt, dyn);
  }
}

/**
 * Joins a list of types into one `(type . dyn)`; an empty list yields `dflt`. The gradual join stands only when it
 * keeps every candidate's precision; a lossy one (`xa-mty-join-lossy-p`) gives way to the closed union of the
 * candidates, so a later pattern, field read or call still sees each member (a tuple forging a nominal, a type
 * parameter, an erased newtype, a field type) instead of an `any` it would admit. When some candidate is already `any`,
 * the full gradual fold runs without early bailout so a negative-obligation candidate still keeps its obligation.
 */
function xaMtyJoinRaw(ts, dflt, dyn) {
  if ((ts === null)) {
    return cons(dflt, dyn);
  } else if ((tail(ts) === null)) {
    return cons(head(ts), dyn);
  } else if (al_truthy(xaGtypAnyNilP(ts, head(dyn)))) {
    return xaMtyJoinFold(ts, dyn, null);
  } else {
    const r = xaMtyJoinFold(ts, dyn, true);
    if (al_truthy(xaMtyJoinLossyP(head(r), ts, head(tail(r))))) {
      return cons(xaGtypMkOr(ts), dyn);
    } else {
      return r;
    }
  }
}

/**
 * Gradual join (`xa-gtyp-join2`) of two or more candidates, left to right; returns `(type . dyn)`. When `bail-p` holds
 * (no input candidate is `any`), an `any` or loose partial join (`xa-mty-loose-p`) with candidates left gives `any`, so
 * the caller keeps their closed union: a later step can drop the loose mark (an inferred `(vec T 2)` joined with
 * `(vec T 3)` or `(vec T)` is a plain `(vec T)`) or wash `any` into a negative-obligation candidate
 * (`xa-gtyp-join-any-claim`).
 */
function xaMtyJoinFold(ts, dyn, bailP) {
  if ((tail(ts) === null)) {
    return cons(head(ts), dyn);
  } else {
    const r = xaGtypJoin2(head(ts), nth(1n, ts), dyn);
    if ((al_truthy(bailP) &&
      pairp(tail(tail(ts))) &&
      ((xaGtypDeref(head(r), head(tail(r))) === null) ||
        al_truthy(xaMtyLooseP(head(r), head(tail(r))))))) {
      return cons(null, tail(r));
    } else {
      return xaMtyJoinFold(cons(head(r), tail(tail(ts))), tail(r), bailP);
    }
  }
}

/**
 * True when the gradual join `r` of candidates `ts`, none of them `any`, loses precision: `r` is `any`, or is loose
 * (`xa-mty-loose-p`: an `any` slot or field, a bare container, an open record tail, an inferred vector index) while
 * some candidate is not that same type (`(tuple i64 UserId)` with `DO` is `any`, `(record (:d UserId))` with
 * `(record (:d i64))` is `(record (:d any))`, `(vec i64)` with a bare `vec` is `any`, `(vec OrderId 2)` with a bare
 * `vec` is the inferred `(vec OrderId 2)` the bare member never promised).
 */
function xaMtyJoinLossyP(r, ts, subst) {
  if (al_truthy(xaGtypAnyNilP(ts, subst))) {
    return null;
  } else if ((xaGtypDeref(r, subst) === null)) {
    return true;
  } else if ((xaMtyLooseP(r, subst) === null)) {
    return null;
  } else {
    return al_bool((!(al_truthy(xaMtyAllSameP(ts, xaGtypResolveEval(r, subst, null), subst)))));
  }
}

/** True when every candidate of `ts` resolves to the resolved type `rr`. */
function xaMtyAllSameP(ts, rr, subst) {
  if ((ts === null)) {
    return true;
  } else if (al_equal(xaGtypResolveEval(head(ts), subst, null), rr)) {
    return xaMtyAllSameP(tail(ts), rr, subst);
  } else {
    return null;
  }
}

/**
 * True when type `t0` is loose: it holds a hole (`xa-mty-holes-p`), an open record or an inferred vector index at any
 * depth (`xa-mty-open-or-inf-p`).
 */
function xaMtyLooseP(t0, subst) {
  return al_or(xaMtyHolesP([t0], subst, 0n), () => xaMtyOpenOrInfP([t0], subst, 0n));
}

/**
 * True when a type term holds an open record (an anonymous tail or a row variable) or an inferred length-indexed
 * vector (`("vn" kind elem len 'inf)`): a record join with an open side drops into the tail every key one side alone
 * declares (`xa-gtrec-join-common`), and a later pattern reads it untyped; a join of `(vec T N)` with its bare kind
 * gives the bare side `T` and `N` (`xa-gtyp-join-vn-one`), which no runtime test checks for an erased `T`.
 */
function xaMtyOpenOrInfP(stk, subst, n) {
  if (((stk === null) || (n > 4096n))) {
    return null;
  } else {
    const d = xaGtypDeref(head(stk), subst);
    const rem = tail(stk);
    if ((al_truthy(xaGtrecTermP(d)) && al_truthy(xaGtrecFOpen(xaGtrecFlat(d, subst))))) {
      return true;
    } else if (al_truthy(xaGtypVnP(d))) {
      if (al_truthy(xaGtypVnInferredP(d))) {
        return true;
      } else {
        return xaMtyOpenOrInfP(cons(nth(2n, d), rem), subst, (n + 1n));
      }
    } else if ((pairp(d) &&
      al_truthy(xaStrIn(head(d), "g", "h", "m")) &&
      pairp(tail(d)) &&
      pairp(tail(tail(d))) &&
      pairp(nth(2n, d)))) {
      return xaMtyOpenOrInfP(xaAppendFast(nth(2n, d), rem), subst, (n + 1n));
    } else if ((pairp(d) && al_equal(head(d), "fn") && pairp(tail(d)) && pairp(tail(tail(d))))) {
      return xaMtyOpenOrInfP(cons(nth(2n, d), xaAppendFast(nth(1n, d), rem)), subst, (n + 1n));
    } else if ((pairp(d) && al_truthy(xaStrIn(head(d), "?", "or", "u")))) {
      return xaMtyOpenOrInfP(xaAppendFast(xaMtyMembers(d, subst), rem), subst, (n + 1n));
    } else {
      return xaMtyOpenOrInfP(rem, subst, (n + 1n));
    }
  }
}

/**
 * Clips each candidate member to the pattern type: a member already a subtype keeps its type, an opaque `"__unk__"`
 * keeps unknown payloads on bare containers/callables/pids, else the type must keep every obligation the member owes.
 */
function xaMtyClip(idxs, ms, term, cx, acc) {
  if ((idxs === null)) {
    return reverse(acc);
  } else {
    const m = nth(head(idxs), ms);
    return xaMtyClip(tail(idxs), ms, term, cx, cons(
      ((al_truthy(xaMtySubP(m, term, cx)) || al_truthy(xaMtySameAdtP(m, term, cx))) ? m : (al_equal(m, "__unk__") ? xaMtyClipUnkEval(term, nth(0n, cx), null) : xaMtyChkWiden(m, term, cx))),
      acc
    ));
  }
}

/**
 * Explicit-stack specialization of pattern type `t0` when clipping opaque `"__unk__"`: preserves `"__unk__"` inside
 * bare containers (`vec`/`tuple`/`pair`/`list`/`map`/`pvec`/`future`), record `any` fields, `fn`, and `pid`.
 */
function xaMtyClipUnkEval(t0, subst, kstk) {
  const d = xaGtypDeref(t0, subst);
  if ((d === null)) {
    return xaMtyClipUnkCont("__unk__", subst, kstk);
  } else if (al_truthy(xaStrIn(d, "vec", "tuple"))) {
    return xaMtyClipUnkCont(["g", "vec", ["__unk__"]], subst, kstk);
  } else if (al_equal(d, "pair")) {
    return xaMtyClipUnkCont(["g", "pair", ["__unk__", "__unk__"]], subst, kstk);
  } else if (al_equal(d, "list")) {
    return xaMtyClipUnkCont(["g", "list", ["__unk__"]], subst, kstk);
  } else if (al_equal(d, "map")) {
    return xaMtyClipUnkCont(["g", "map", ["__unk__", "__unk__"]], subst, kstk);
  } else if (al_equal(d, "pvec")) {
    return xaMtyClipUnkCont(["g", "pvec", ["__unk__"]], subst, kstk);
  } else if (al_equal(d, "future")) {
    return xaMtyClipUnkCont(["g", "future", ["__unk__"]], subst, kstk);
  } else if (al_truthy(xaStrIn(d, "fn", "pid"))) {
    return xaMtyClipUnkCont("__unk__", subst, kstk);
  } else if ((pairp(d) && al_equal(head(d), "?") && pairp(tail(d)))) {
    return xaMtyClipUnkEval(nth(1n, d), subst, cons([sym("opt")], kstk));
  } else if ((pairp(d) && al_equal(head(d), "or") && pairp(tail(d)) && pairp(nth(1n, d)))) {
    const ms = nth(1n, d);
    return xaMtyClipUnkEval(head(ms), subst, cons([sym("or"), null, tail(ms)], kstk));
  } else if (al_truthy(xaGtrecTermP(d))) {
    const fv = xaGtrecFlat(d, subst);
    const fs = xaGtrecFFields(fv);
    if ((fs === null)) {
      return xaMtyClipUnkCont(d, subst, kstk);
    } else {
      return xaMtyClipUnkEval(nth(2n, head(fs)), subst, cons([sym("rec"), head(fs), null, tail(fs), fv], kstk));
    }
  } else {
    return xaMtyClipUnkCont(d, subst, kstk);
  }
}

/** Continuation for `xa-mty-clip-unk-eval` rebuilding optional, union, and record pattern types over `"__unk__"`. */
function xaMtyClipUnkCont(val, subst, kstk) {
  if ((kstk === null)) {
    return val;
  } else {
    const fr = head(kstk);
    const rem = tail(kstk);
    const kind = head(fr);
    if (al_eq(kind, sym("opt"))) {
      return xaMtyClipUnkCont(xaGtypMkOpt(val), subst, rem);
    } else if (al_eq(kind, sym("or"))) {
      const ndone = cons(val, nth(1n, fr));
      const todo = nth(2n, fr);
      if ((todo === null)) {
        return xaMtyClipUnkCont(xaGtypMkOr(reverse(ndone)), subst, rem);
      } else {
        return xaMtyClipUnkEval(head(todo), subst, cons([sym("or"), ndone, tail(todo)], rem));
      }
    } else {
      const f0 = nth(1n, fr);
      const nf = [nth(0n, f0), nth(1n, f0), val];
      const ndone = cons(nf, nth(2n, fr));
      const todo = nth(3n, fr);
      const fv = nth(4n, fr);
      if ((todo === null)) {
        return xaMtyClipUnkCont(xaGtrecMk(reverse(ndone), nth(1n, fv), nth(2n, fv), nth(3n, fv)), subst, rem);
      } else {
        return xaMtyClipUnkEval(nth(2n, head(todo)), subst, cons([sym("rec"), head(todo), ndone, tail(todo), fv], rem));
      }
    }
  }
}

/**
 * Pattern type `term` bound for a known member `m` it does not contain. An exact pattern (`fn`, `vec`, `list`, `map`,
 * `(record (:f any))`, ...) widens `m`, so a function inside `m` expecting a refined newtype would then take any value
 * (message 18) and a value owing a negative effect obligation would lose it; both are refused.
 */
function xaMtyChkWiden(m, term, cx) {
  if (((m === null) || al_truthy(xaGtypEaP(m)))) {
    return term;
  } else {
    const _nt = xaNtGchkRefinedIn(m, term, nth(1n, cx), nth(0n, cx));
    if ((al_truthy(xaGtypEffClaimNegP(m, nth(0n, cx))) &&
      (xaGtypEffClaimNegP(term, nth(0n, cx)) === null))) {
      return xaMtyErr(cx, ("type pattern " + (xaMtyFmt(term, cx) + (" would widen " + (xaMtyFmt(m, cx) + ", dropping the effect obligation it owes (match it at its own type)")))));
    } else {
      return term;
    }
  }
}

/**
 * True when member `m` applies the parameterized nominal that a bare `"struct:<n>"` pattern type names (the variant
 * arm of a `(D T)` member): the bare name unifies with no instance, so the member keeps its own type arguments.
 */
function xaMtySameAdtP(m, term, cx) {
  const d = xaGtypDeref(m, nth(0n, cx));
  return (
    stringp(term) &&
    (
      pairp(d) &&
      (
        al_equal(head(d), "g") &&
        (pairp(tail(d)) && (stringp(nth(1n, d)) && al_equal(term, ("struct:" + nth(1n, d)))))
      )
    )
  );
}

/** Residual atoms of type `st` after the prior unguarded arm summaries `pri`, with its members: `(atoms . ms)`. */
function xaMtyResidual(st, pri, cx) {
  const ms = xaMtyMembers(st, nth(0n, cx));
  const atoms = xaMtyAtoms(ms, 0n, nth(1n, cx), null);
  return cons(((pri === null) ? atoms : xaMtyUncovered(atoms, pri, ms, cx, null)), ms);
}

/**
 * Admissibility (rule 2) of a type-pattern marker over the static type `st` of the value it reads (the residual
 * after `priors` at the top of an arm, the projection's type when nested); variant narrowing markers carry a fourth
 * element and are exempt, since their arm's header test decides them.
 */
function xaMtyChkAdmAt(st, spec, cx) {
  const rs = xaMtyResidual(st, nth(2n, spec), cx);
  return xaMtyChkAdmissible(["ty", nth(1n, spec), true], head(rs), tail(rs), st, cx);
}

/**
 * Admissibility of a variant or struct pattern inside another pattern, read through the marker `(__xa_mty D nil variant
 * V priors)` (`(__xa_mty S nil struct S priors)` for a struct) over the static type `st` of the value it matches: a
 * typed match's variant or struct arm rule (`xa-mty-chk-nom-adm`) against the residual after `priors`, which only a
 * top-level position carries.
 */
function xaMtyChkVarAt(st, spec, cx) {
  const rs = xaMtyResidual(st, xaNthSafe(5n, spec), cx);
  const s = (
    al_equal(al_str(nth(3n, spec)), "struct")
      ? ["struct", al_str(nth(1n, spec)), true]
      : ["var", al_str(nth(1n, spec)), al_str(nth(4n, spec)), true]
  );
  return xaMtyChkNomAdm(s, nth(4n, spec), head(rs), tail(rs), st, cx);
}

/**
 * Rule 4 binder type under `(: x T)`: the join of the residual members whose atoms may pass `T`, each clipped to
 * `T`; returns `(type . dyn)`.
 */
function xaMtyBinderType(st, rawt, pri, cx) {
  const tr = xaMtyTyTerm(rawt, cx);
  const term = xaMtyOpenAdt(head(tr), cx);
  const rs = xaMtyResidual(st, pri, cx);
  const tms = xaMtyMembers(term, nth(0n, cx));
  const idxs = xaMtyResIdx(head(rs), tail(rs), tms, cx, null);
  return xaMtyJoinAll(xaMtyClip(idxs, tail(rs), term, cx, null), term, nth(3n, cx));
}

/**
 * A bare `"struct:<n>"` naming a parameterized ADT with no effect parameter becomes `(n ? ...)`, so an `any` member
 * clipped to a variant arm's type still reaches that ADT's accessors; any other type is returned unchanged.
 */
function xaMtyOpenAdt(term, cx) {
  const n = (
    (stringp(term) && (al_len(term) > 7n) && al_equal(al_sub(term, 0n, 7n), "struct:"))
      ? al_sub(term, 7n, al_len(term))
      : ""
  );
  const tm = (al_equal(n, "") ? null : xaSbGetVal((" ?typmeta:" + n), nth(1n, cx)));
  if ((pairp(tm) && (nth(0n, tm) > 0n) && al_truthy(xaMtyNoEffParamsP(nth(1n, tm))))) {
    return ["g", n, xaMtyNils(nth(0n, tm), null)];
  } else {
    return term;
  }
}

/** True when no declared parameter name carries the effect `!` prefix. */
function xaMtyNoEffParamsP(ps) {
  if ((ps === null)) {
    return true;
  } else if ((stringp(head(ps)) && (al_len(head(ps)) > 0n) && al_equal(al_at(head(ps), 0n), 33n))) {
    return null;
  } else {
    return xaMtyNoEffParamsP(tail(ps));
  }
}

/** A list of `n` gradual (`nil`) type arguments. */
function xaMtyNils(n, acc) {
  if ((n > 0n)) {
    return xaMtyNils((n - 1n), cons(null, acc));
  } else {
    return acc;
  }
}

/**
 * Field type of key `k` (mode `req`, `opt`, `dflt`) contributed by one member, or `'none` when no value of it reaches
 * the read (a closed record lacking the key under `req`/`dflt`, a member never a map); under `opt` such a record adds
 * `nil`, and an open record lacking the key is refused (`xa-mty-open-field`). A typed or inferred map gives its value
 * type; a member a map may hide in without one is `any` or refused.
 */
function xaMtyMemberField(m, k, mode, cx) {
  if ((m === null)) {
    return null;
  } else if (al_equal(m, "__unk__")) {
    if (al_equal(mode, "opt")) {
      return xaGtypMkOpt("__unk__");
    } else {
      return "__unk__";
    }
  } else if ((pairp(m) && al_equal(head(m), "g") && al_truthy(xaGtrecNameP(nth(1n, m))))) {
    const fv = xaGtrecFlat(m, nth(0n, cx));
    const rf = xaAirOptBwHeadGroup(xaGtrecFFields(fv), k);
    if ((rf === null)) {
      if (al_truthy(xaGtrecFOpen(fv))) {
        return xaMtyOpenField(m, k, cx);
      } else if (al_equal(mode, "opt")) {
        return "nil";
      } else {
        return sym("none");
      }
    } else if ((al_equal(mode, "opt") && (nth(1n, rf) === null))) {
      return xaGtypMkOpt(nth(2n, rf));
    } else {
      return nth(2n, rf);
    }
  } else if ((pairp(m) &&
    al_truthy(xaStrIn(head(m), "g", "m")) &&
    al_equal(nth(1n, m), "map") &&
    pairp(tail(nth(2n, m))))) {
    const v = nth(1n, nth(2n, m));
    if (al_equal(xaGtypDeref(v, nth(0n, cx)), "__het__")) {
      return xaMtyUnkField(m, cx);
    } else if (al_equal(mode, "opt")) {
      return xaGtypMkOpt(v);
    } else {
      return v;
    }
  } else if (al_equal(m, "map")) {
    return null;
  } else if (al_truthy(xaMtyNtMemberP(m, nth(1n, cx)))) {
    return xaMtyNtField(m, cx);
  } else if ((pairp(m) && al_equal(head(m), "tp"))) {
    return xaMtyTpField(m, mode, cx);
  } else if (al_truthy(xaMtyMayMapP(m, cx))) {
    return xaMtyUnkField(m, cx);
  } else {
    return sym("none");
  }
}

/**
 * An open record (an anonymous tail or a row variable) gives no type to a key it does not declare, while its values may
 * hold that key with any value, so a record pattern reading it is refused, in every mode, as `get` refuses it.
 */
function xaMtyOpenField(m, k, cx) {
  return xaMtyErr(cx, ("record pattern key " + (k + (" is not a key of " + (xaMtyFmt(m, cx) + " (an open record leaves its other keys untyped; declare the key, with :opt when it may be absent)")))));
}

/**
 * True when a value of member `m` may pass a record pattern's `mapp` test: a runtime class of it is a map, a record
 * or unknown (a length-indexed vector, which `xa-mty-classes` leaves unknown, is always a vector).
 */
function xaMtyMayMapP(m, cx) {
  return (
    ((pairp(m) && al_equal(head(m), "vn")) === null)
      ? xaMtyClsMapP(xaMtyClasses(m, nth(1n, cx)))
      : null
  );
}

/** True when class list `cs` holds a map, record or unknown class. */
function xaMtyClsMapP(cs) {
  if ((cs === null)) {
    return null;
  } else if (al_truthy(xaStrIn(head(cs), "MAP", "R", "ANY"))) {
    return true;
  } else {
    return xaMtyClsMapP(tail(cs));
  }
}

/**
 * Field type `any` of member `m`, a map whose value type is unknown (a `"__het__"` slot, a type parameter, an unknown
 * member); refused when `m` owes a negative effect obligation, as `xa-gtyp-vecref-neg-chk` refuses an `any` element.
 */
function xaMtyUnkField(m, cx) {
  if (al_truthy(xaGtypEffClaimNegP(m, nth(0n, cx)))) {
    return xaMtyErr(cx, ("record pattern cannot type a field of " + (xaMtyFmt(m, cx) + ", which holds a value owing an effect obligation (give it a precise record or map type)")));
  } else {
    return null;
  }
}

/**
 * Field type a type parameter contributes: none once a predicate refined it to a kind never a map; under
 * `--strict-types` the opaque element `get` reads (`<a#v>`, nullable under `opt`); else `any` (`xa-mty-unk-field`).
 */
function xaMtyTpField(m, mode, cx) {
  const rk = xaGtypTpRefKind(m);
  if ((stringp(rk) && (!(al_equal(rk, "map"))))) {
    return sym("none");
  } else if (al_truthy(xaGtypSubstStrictP(nth(0n, cx)))) {
    const e = xaGtypTpElem(m, "#v");
    if (al_equal(mode, "opt")) {
      return xaGtypMkOpt(e);
    } else {
      return e;
    }
  } else {
    return xaMtyUnkField(m, cx);
  }
}

/**
 * A newtype member a record pattern may match (its erased base is a map, a record or unknown) is refused: the pattern
 * would read its representation without its accessor, stripping its identity; one never a map contributes nothing.
 */
function xaMtyNtField(m, cx) {
  if (al_truthy(xaMtyMayMapP(m, cx))) {
    return xaMtyErr(cx, ("record pattern cannot read a field of " + (xaMtyFmt(m, cx) + " (a newtype is erased to its base representation; unwrap it with its accessor first)")));
  } else {
    return sym("none");
  }
}

/** Field types of the residual members (distinct indices) of a record position. */
function xaMtyFieldCands(atoms, ms, k, mode, cx, seen, acc) {
  if ((atoms === null)) {
    return reverse(acc);
  } else {
    const i = head(head(atoms));
    if (al_truthy(xaAirDualStrMemP(i, seen))) {
      return xaMtyFieldCands(tail(atoms), ms, k, mode, cx, seen, acc);
    } else {
      const ft = xaMtyMemberField(nth(i, ms), k, mode, cx);
      return xaMtyFieldCands(tail(atoms), ms, k, mode, cx, cons(i, seen), (al_eq(ft, sym("none")) ? acc : cons(ft, acc)));
    }
  }
}

/** Residual atoms of `atoms` that may match the enclosing record pattern summary `rsum`. */
function xaMtyFilterRec(atoms, ms, rsum, cx, acc) {
  if ((atoms === null)) {
    return reverse(acc);
  } else {
    const a = head(atoms);
    return xaMtyFilterRec(tail(atoms), ms, rsum, cx, (al_truthy(xaMtySumMayP(rsum, nth(head(a), ms), tail(a), cx)) ? cons(a, acc) : acc));
  }
}

/** Rule 4 field type over every matching record, map and `any` member the position may hold; returns `(type . dyn)`. */
function xaMtyFieldType(st, k, mode, pri, rsum, cx) {
  const rs = xaMtyResidual(st, pri, cx);
  const atoms = ((rsum === null) ? head(rs) : xaMtyFilterRec(head(rs), tail(rs), rsum, cx, null));
  return xaMtyJoinAll(xaMtyFieldCands(atoms, tail(rs), al_str(k), stringDowncase(al_str(mode)), cx, null, null), null, nth(3n, cx));
}

/** Non-`nil` part of a type (for `__xa_nn`). */
function xaMtyNonnil(t0, subst) {
  const d = xaGtypDeref(t0, subst);
  if ((pairp(d) && al_equal(head(d), "?"))) {
    return nth(1n, d);
  } else {
    return d;
  }
}

/** Synchronously types expression `e` in `env`; returns `(type . dyn)`. */
function xaMtySync(e, env, state, dyn) {
  return xaGtypEval(e, env, null, state, dyn);
}

/** Joins the types of several static descriptors (one per `or` alternative); returns `(type . dyn)`. */
function xaMtyMsrc(sdxs, env, state, dyn, acc) {
  if ((sdxs === null)) {
    return xaMtyJoinAll(reverse(acc), null, dyn);
  } else {
    const r = xaMtySync(head(sdxs), env, state, dyn);
    return xaMtyMsrc(tail(sdxs), env, state, tail(r), cons(head(r), acc));
  }
}

/**
 * Types a defaulted field's default against the field type (rule 5 default diagnostic, unguarded record-cast ban,
 * and message 18: an `any` default never binds as a refined newtype); returns `(type . dyn)`.
 */
function xaMtyEvalDflt(spec, e, env, state, dyn) {
  const mr = xaMtySync(nth(1n, spec), env, state, dyn);
  const fr = xaMtyFieldType(head(mr), nth(2n, spec), sym("dflt"), nth(3n, spec), xaNthSafe(4n, spec), xaMtyCx(state, tail(mr)));
  const exp = head(fr);
  const dr = xaMtySync(e, env, state, tail(fr));
  const _bc = (
    ((exp === null) || al_equal(head(dr), "__err__"))
      ? true
      : xaGtrecChkBinderCast(head(dr), exp, head(tail(dr)), "record pattern default")
  );
  const _nt = ((exp === null) ? true : xaNtGchkRefined(head(dr), exp, state, tail(dr)));
  if ((exp === null)) {
    return dr;
  } else if (al_truthy(head(xaGtypUnifyOne(head(dr), exp, tail(dr))))) {
    return cons(exp, tail(dr));
  } else {
    return xaMtyErr(xaMtyCx(state, tail(dr)), ("record pattern default for " + (al_str(nth(2n, spec)) + (" expected " + (xaMtyFmt(exp, xaMtyCx(state, tail(dr))) + (", got " + xaMtyFmt(head(dr), xaMtyCx(state, tail(dr)))))))));
  }
}

/** Extracts the `nv` binder slot types from one `or`-pattern disjunct result (`'mv` or `'vec`), or `'skip` on bottom. */
function xaMtyMorSlots(atyp, mode, nv, subst) {
  const d = xaGtypDerefRaw(atyp, subst);
  if (al_equal(d, "__err__")) {
    return sym("skip");
  } else if (al_eq(mode, sym("mv"))) {
    if ((pairp(d) &&
      al_equal(head(d), "values") &&
      pairp(nth(1n, d)) &&
      al_equal(xaListLen(tail(nth(1n, d))), nv))) {
      return tail(nth(1n, d));
    } else {
      return xaMtyNils(nv, null);
    }
  } else if ((pairp(d) &&
    al_equal(head(d), "h") &&
    al_equal(nth(1n, d), "vec") &&
    pairp(nth(2n, d)) &&
    al_equal(xaListLen(tail(nth(2n, d))), nv))) {
    return tail(nth(2n, d));
  } else if ((pairp(d) &&
    al_equal(head(d), "g") &&
    al_equal(nth(1n, d), "vec") &&
    pairp(tail(tail(tail(d)))) &&
    pairp(nth(3n, d)) &&
    al_equal(xaListLen(tail(nth(3n, d))), nv))) {
    return tail(nth(3n, d));
  } else {
    return xaMtyNils(nv, null);
  }
}

/** Prepends each reachable (non-`"__err__"`) binder slot type onto its per-binder candidate list. */
function xaMtyMorAddCols(slots, cols, acc) {
  if (al_eq(slots, sym("skip"))) {
    return cols;
  } else if ((cols === null)) {
    return reverse(acc);
  } else {
    const s = head(slots);
    const c = head(cols);
    return xaMtyMorAddCols(tail(slots), tail(cols), cons((al_equal(s, "__err__") ? c : cons(s, c)), acc));
  }
}

/** True when `cur` is the unmatched failure fallback emitted by `xa-mac-or-bind-once`. */
function xaMtyMorFailP(cur, mode) {
  if (al_eq(mode, sym("vec"))) {
    return al_bool((cur === null));
  } else {
    return (
      pairp(cur) &&
      (
        symbolp(head(cur)) &&
        (
          al_equal(al_str(head(cur)), "values") &&
          (pairp(tail(cur)) && al_bool((nth(1n, cur) === null)))
        )
      )
    );
  }
}

/** Walks the `if`-cascade of an `or`-pattern binder producer, collecting per-binder types from each reachable disjunct. */
function xaMtyMorLoop(cur, mode, nv, env, state, dyn, cols) {
  if ((pairp(cur) &&
    symbolp(head(cur)) &&
    al_equal(al_str(head(cur)), "if") &&
    pairp(tail(cur)) &&
    pairp(tail(tail(cur))) &&
    pairp(tail(tail(tail(cur)))))) {
    const tst = nth(1n, cur);
    const arm = nth(2n, cur);
    const rest = nth(3n, cur);
    const dyn1 = tail(xaMtySync(tst, env, state, dyn));
    const yes = xaGtypF64TestEnv(tst, true, env, state, head(dyn1));
    const no = xaGtypF64TestEnv(tst, null, env, state, head(dyn1));
    const tenv = (al_truthy(yes) ? xaGtypIfThenEnv(tst, tail(yes), state, dyn1) : null);
    const eenv = (al_truthy(no) ? xaGtypIfElseEnv(tst, tail(no), state, dyn1) : null);
    const ar = (al_truthy(yes) ? xaMtySync(arm, tenv, state, dyn1) : null);
    const dyn2 = (al_truthy(yes) ? tail(ar) : dyn1);
    const cols1 = (
      al_truthy(yes)
        ? xaMtyMorAddCols(xaMtyMorSlots(head(ar), mode, nv, head(dyn2)), cols, null)
        : cols
    );
    if (al_truthy(no)) {
      return xaMtyMorLoop(rest, mode, nv, eenv, state, dyn2, cols1);
    } else {
      return cons(cols1, dyn2);
    }
  } else if (al_truthy(xaMtyMorFailP(cur, mode))) {
    return cons(cols, dyn);
  } else {
    const ar = xaMtySync(cur, env, state, dyn);
    const cols1 = xaMtyMorAddCols(xaMtyMorSlots(head(ar), mode, nv, head(tail(ar))), cols, null);
    return cons(cols1, tail(ar));
  }
}

/** Joins per-binder candidate lists with exact closed-union fallback (`xa-mty-join-all`) so incompatible alternatives never wash to `any`. */
function xaMtyMorJoinCols(cols, dyn, acc) {
  if ((cols === null)) {
    return cons(reverse(acc), dyn);
  } else {
    const col = head(cols);
    if ((col === null)) {
      return xaMtyMorJoinCols(tail(cols), dyn, cons("__err__", acc));
    } else {
      const jr = xaMtyJoinAll(reverse(col), null, dyn);
      return xaMtyMorJoinCols(tail(cols), tail(jr), cons(head(jr), acc));
    }
  }
}

/** Types an `(__xa_mor mode nv)` `or`-pattern binder cascade without `nil`-fallback poisoning or `any` erasure. */
function xaMtyEvalMor(spec, e, env, state, dyn) {
  const mode = nth(1n, spec);
  const nv = nth(2n, spec);
  const cr = xaMtyMorLoop(e, mode, nv, env, state, dyn, xaMtyNils(nv, null));
  const jr = xaMtyMorJoinCols(head(cr), tail(cr), null);
  const res = (
    al_eq(mode, sym("mv"))
      ? ["values", cons("bool", head(jr))]
      : ["?", ["g", "tuple", cons("bool", head(jr))]]
  );
  return cons(res, tail(jr));
}

/**
 * Evaluates a Wave-T18 marker for the generic checker (dispatched from `xa-gtyp-eval-uniq` before any ADT field
 * marker): binder types come from the spec, never from the wrapped probe read.
 */
function xaMtyEval(spec, args, env, kstk, state, dyn) {
  const hd = al_str(head(spec));
  const e = nth(1n, args);
  if (al_equal(hd, "__xa_many")) {
    return xaGtypCont(null, env, kstk, state, dyn);
  } else if (al_equal(hd, "__xa_nn")) {
    const r = xaMtySync(e, env, state, dyn);
    return xaGtypCont(xaMtyNonnil(head(r), head(tail(r))), env, kstk, state, tail(r));
  } else if (al_equal(hd, "__xa_mty")) {
    const r = xaMtySync(e, env, state, dyn);
    const cx = xaMtyCx(state, tail(r));
    const _adm = ((pairp(tail(tail(tail(spec)))) === null) ? xaMtyChkAdmAt(head(r), spec, cx) : (pairp(tail(tail(tail(tail(spec))))) ? xaMtyChkVarAt(head(r), spec, cx) : true));
    const bt = xaMtyBinderType(head(r), nth(1n, spec), nth(2n, spec), cx);
    return xaGtypCont(head(bt), env, kstk, state, tail(bt));
  } else if (al_equal(hd, "__xa_msrc")) {
    const r = xaMtyMsrc(tail(spec), env, state, dyn, null);
    return xaGtypCont(head(r), env, kstk, state, tail(r));
  } else if (al_equal(hd, "__xa_mor")) {
    const r = xaMtyEvalMor(spec, e, env, state, dyn);
    return xaGtypCont(head(r), env, kstk, state, tail(r));
  } else if (al_equal(hd, "__xa_mfld")) {
    const r = xaMtySync(nth(1n, spec), env, state, dyn);
    const ft = xaMtyFieldType(head(r), nth(2n, spec), nth(3n, spec), nth(4n, spec), xaNthSafe(5n, spec), xaMtyCx(state, tail(r)));
    return xaGtypCont(head(ft), env, kstk, state, tail(ft));
  } else if (al_equal(hd, "__xa_mdflt")) {
    const r = xaMtyEvalDflt(spec, e, env, state, dyn);
    return xaGtypCont(head(r), env, kstk, state, tail(r));
  } else if (al_equal(hd, "__xa_mchk")) {
    const r = xaMtySync(nth(1n, spec), env, state, dyn);
    return xaGtypCont("bool", env, kstk, state, tail(r));
  } else {
    const r = xaMtySync(nth(1n, spec), env, state, dyn);
    const _a = xaMtyAnalyze(head(r), nth(2n, spec), nth(3n, spec), xaMtyCx(state, tail(r)));
    return xaGtypEval(e, env, kstk, state, tail(r));
  }
}

