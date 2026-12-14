// [Alien pure view (ts) | 227 fns, 0 structs | 2 effectful]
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

/** True when `texpr` is a `(dyn ...)` proper list form. */
export function xaeT18bDynFormP(texpr: unknown): boolean {
  return (
    pairp(texpr)
      ? (
        al_truthy(xaeCaseProperP(texpr))
          ? (
            symbolp(head(texpr)) &&
            (al_bool((!(head(texpr) === null))) && al_equal(stringDowncase(al_str(head(texpr))), "dyn"))
          )
          : null
      )
      : null
  );
}

/** True when `x` is a `!`-prefixed effect symbol (excluding FBIP uniqueness bases like `!vec`). */
export function xaeT18bEffAtomP(x: unknown): boolean {
  return xaeEffSymShapeP(x);
}

/** True when every element of a non-empty proper list `xs` is a `!`-prefixed effect atom (or nested effect list). */
// local
function xaeT18bEffListElemsP(xs: unknown): boolean {
  if ((xs === null)) {
    return true;
  } else if (pairp(xs)) {
    return (
      al_truthy(al_or(
        xaeT18bEffAtomP(head(xs)),
        () => (pairp(head(xs)) ? xaeT18bEffListElemsP(head(xs)) : null)
      ))
        ? xaeT18bEffListElemsP(tail(xs))
        : null
    );
  } else {
    return null;
  }
}

/** True when `x` has the syntactic shape of an effect argument: `!cap`, `!pure`, `!e`, or `(!cap ...)`. */
export function xaeT18bEffArgP(x: unknown): boolean {
  return al_or(xaeT18bEffAtomP(x), () => (pairp(x) ? xaeT18bEffListElemsP(x) : null));
}

/** Counts the non-effect type parameters in a raw trait header parameter list. */
export function xaeT18bHdrTpCount(ps: unknown): bigint {
  return xaeT18bHdrTpCountLoop(ps, 0n);
}

/** Tail-recursive counter skipping `!`-prefixed effect parameters in a trait header. */
// local
function xaeT18bHdrTpCountLoop(ps: unknown, acc: bigint): bigint {
  if ((!pairp(ps))) {
    return acc;
  } else {
    const p = head(ps);
    return xaeT18bHdrTpCountLoop(tail(ps), (
      (al_truthy(xaeSymBangP(p)) || (pairp(p) && al_truthy(xaeSymBangP(head(p)))))
        ? acc
        : al_wrap((acc + 1n))
    ));
  }
}

/** Extracts lowercased non-effect type parameter names from a trait header parameter list. */
export function xaeT18bStripEffSyms(ps: unknown): unknown {
  return xaeT18bStripEffSymsLoop(ps, null);
}

/** Accumulates lowercased non-effect symbols from `ps`. */
// local
function xaeT18bStripEffSymsLoop(ps: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return reverse(acc);
  } else {
    const p = head(ps);
    if ((symbolp(p) && (!(p === null)) && (!al_truthy(xaeSymBangP(p))))) {
      return xaeT18bStripEffSymsLoop(tail(ps), cons(stringDowncase(al_str(p)), acc));
    } else {
      return xaeT18bStripEffSymsLoop(tail(ps), acc);
    }
  }
}

/** Splits an impl target or `:where` argument list into `(values type-args eff-args bad-order-p)`. */
export function xaeT18bSplitEffArgs(xs: unknown): unknown {
  return xaeT18bSplitEffLoop(xs, null, null, null);
}

/** Walks `xs`, collecting leading type arguments and trailing effect arguments; flags any type after an effect. */
// local
function xaeT18bSplitEffLoop(xs: unknown, tacc: unknown, eacc: unknown, inEff: boolean): unknown {
  if ((!pairp(xs))) {
    return [reverse(tacc), reverse(eacc), null];
  } else {
    const x = head(xs);
    if (al_truthy(xaeT18bEffArgP(x))) {
      return xaeT18bSplitEffLoop(tail(xs), tacc, cons(x, eacc), true);
    } else if (al_truthy(inEff)) {
      return [reverse(tacc), reverse(eacc), true];
    } else {
      return xaeT18bSplitEffLoop(tail(xs), cons(x, tacc), eacc, null);
    }
  }
}

/** Strips trailing effect arguments from an impl target list or `:where` constraint argument list. */
export function xaeT18bStripEffArgs(xs: unknown): unknown {
  const [targs, _eargs, _bad] = xaeT18bSplitEffArgs(xs);
  return targs;
}

/** Returns the lowercase type-parameter name when `:where` trait constraint `w` has one bare type arg in `tpset`. */
export function xaeT18bUnaryWconTp(w: unknown, tpset: unknown): unknown {
  if ((!(al_eq(al_at(w, 0n), sym("trait"))))) {
    return null;
  } else {
    const targs = xaeT18bStripEffArgs(al_at(w, 2n));
    if ((pairp(targs) &&
      (tail(targs) === null) &&
      symbolp(head(targs)) &&
      (!(head(targs) === null)) &&
      tpset.has(stringDowncase(al_str(head(targs)))))) {
      return stringDowncase(al_str(head(targs)));
    } else {
      return null;
    }
  }
}

/** Lexicographic byte comparison `a < b` on strings for canonical effect sorting. */
// local
function xaeT18bStrLtLoop(a: string, b: string, i: bigint, na: bigint, nb: bigint): boolean {
  if (((i >= na) && (i >= nb))) {
    return null;
  } else if ((i >= na)) {
    return true;
  } else if ((i >= nb)) {
    return null;
  } else if ((al_at(a, i) < al_at(b, i))) {
    return true;
  } else if ((al_at(a, i) > al_at(b, i))) {
    return null;
  } else {
    return xaeT18bStrLtLoop(a, b, al_wrap((i + 1n)), na, nb);
  }
}

/** True when string `a` sorts strictly before string `b`. */
// local
function xaeT18bStrLtP(a: string, b: string): boolean {
  return xaeT18bStrLtLoop(a, b, 0n, al_len(a), al_len(b));
}

/** Inserts string `s` into a sorted, deduplicated list of strings. */
// local
function xaeT18bInsertSorted(s: string, xs: unknown): unknown {
  if ((xs === null)) {
    return [s];
  } else if (al_equal(s, head(xs))) {
    return xs;
  } else if (al_truthy(xaeT18bStrLtP(s, head(xs)))) {
    return cons(s, xs);
  } else {
    return cons(head(xs), xaeT18bInsertSorted(s, tail(xs)));
  }
}

/** Inserts every string from `items` into sorted deduplicated list `acc`. */
// local
function xaeT18bInsertAll(items: unknown, acc: unknown): unknown {
  if ((!pairp(items))) {
    return acc;
  } else {
    return xaeT18bInsertAll(tail(items), xaeT18bInsertSorted(head(items), acc));
  }
}

/** Flattens an effect expression with substitution map `sub` (`"!e"` -> list of cap/var strings) into raw strings. */
// local
function xaeT18bFlattenEff(e: unknown, sub: unknown, acc: unknown): unknown {
  if ((e === null)) {
    return acc;
  } else if (symbolp(e)) {
    const low = stringDowncase(al_str(e));
    if (al_equal(low, "!pure")) {
      return acc;
    } else if (sub.has(low)) {
      return xaeT18bInsertAll((sub.get(low) ?? null), acc);
    } else {
      return xaeT18bInsertSorted(low, acc);
    }
  } else if (pairp(e)) {
    return xaeT18bFlattenEff(tail(e), sub, xaeT18bFlattenEff(head(e), sub, acc));
  } else {
    return acc;
  }
}

/** Normalizes an effect specification under substitution `sub`: substituted, flattened, `!pure` dropped, deduped, sorted. */
export function xaeT18bNormEff(e: unknown, sub: unknown): unknown {
  return xaeT18bFlattenEff(e, sub, null);
}

/** Formats a normalized effect list (`nil` -> `"!pure"`, singleton -> `"!fs"`, multi -> `"(!fs !io)"`). */
export function xaeT18bFmtEff(nf: unknown): string {
  if ((nf === null)) {
    return "!pure";
  } else if ((tail(nf) === null)) {
    return head(nf);
  } else {
    return ("(" + stringJoin(nf, " ") + ")");
  }
}

/** Converts a normalized effect list back to surface syntax (`!pure`, `!cap`, or `(!cap1 !cap2)`). */
// local
function xaeT18bNfToSexp(nf: unknown): unknown {
  if ((nf === null)) {
    return sym("!pure");
  } else if ((tail(nf) === null)) {
    return stringToSymbol(head(nf));
  } else {
    return xaeSymsOf(nf, null);
  }
}

/** Checks whether normalized impl effects `eff-nf` satisfy required `req-nf` under variance `v` (`'co`, `'contra`, `'inv`). */
export function xaeT18bEffVarOkP(effNf: unknown, reqNf: unknown, v: string): boolean {
  if (al_eq(v, sym("co"))) {
    return xaeEffSubsetP(effNf, reqNf);
  } else if (al_eq(v, sym("contra"))) {
    return xaeEffSubsetP(reqNf, effNf);
  } else {
    return al_equal(effNf, reqNf);
  }
}

/** Renders variance symbol `'co` / `'contra` / `'inv` as diagnostic prose (`covariant` / `contravariant` / `invariant`). */
// local
function xaeT18bVarName(v: string): string {
  if (al_eq(v, sym("co"))) {
    return "covariant";
  } else if (al_eq(v, sym("contra"))) {
    return "contravariant";
  } else {
    return "invariant";
  }
}

/** Reads the Wave-T18B trait effect metadata `#(eps vars super-effs)` from `smap`, or nil if none. */
export function xaeT18bTraitEffRec(tname: string, smap: unknown): unknown {
  return (smap.get(stringToSymbol(("__trait_eff:" + tname))) ?? null);
}

/** Returns the declared effect parameter list of trait `tname` (or nil). */
export function xaeT18bTraitEps(tname: string, smap: unknown): unknown {
  const r = xaeT18bTraitEffRec(tname, smap);
  if ((r === null)) {
    return null;
  } else {
    return al_at(r, 0n);
  }
}

/** Returns the per-effect-parameter variance list of trait `tname` (or nil). */
export function xaeT18bTraitVars(tname: string, smap: unknown): unknown {
  const r = xaeT18bTraitEffRec(tname, smap);
  if ((r === null)) {
    return null;
  } else {
    return al_at(r, 1n);
  }
}

/** True when any element in normalized effect list `nf` is an effect variable (not a builtin capability). */
// local
function xaeT18bNfHasVarP(nf: unknown): boolean {
  if ((!pairp(nf))) {
    return null;
  } else if (al_truthy((() => {
    const s = head(nf);
    const b = ((al_len(s) > 1n) ? al_sub(s, 1n, al_len(s)) : "");
    return al_bool((!al_truthy(xaeCapNameValidP(b))));
  })())) {
    return true;
  } else {
    return xaeT18bNfHasVarP(tail(nf));
  }
}

/** Returns the first effect variable in a raw effect expression (not `!pure` and not a valid capability), or nil. */
// local
function xaeT18bFirstEffVar(e: unknown): unknown {
  if ((e === null)) {
    return null;
  } else if (symbolp(e)) {
    const low = stringDowncase(al_str(e));
    const base = (((al_len(low) > 1n) && (al_at(low, 0n) === 33n)) ? al_sub(low, 1n, al_len(low)) : "");
    if ((al_equal(base, "pure") || al_truthy(xaeCapNameValidP(base)))) {
      return null;
    } else {
      return low;
    }
  } else if (pairp(e)) {
    const h = xaeT18bFirstEffVar(head(e));
    if ((!(h === null))) {
      return h;
    } else {
      return xaeT18bFirstEffVar(tail(e));
    }
  } else {
    return null;
  }
}

/** Pads trailing missing effect arguments up to `want` with `'!pure`. */
// local
function xaeT18bPadEffs(es: unknown, want: bigint): unknown {
  const got = xaeProperListLenLoop(es, 0n);
  if ((got >= want)) {
    return es;
  } else {
    return append(es, xaeT18bRepeatPure(al_wrap((want - got)), null));
  }
}

/** Builds a list of `n` `'!pure` symbols. */
// local
function xaeT18bRepeatPure(n: bigint, acc: unknown): unknown {
  if ((n <= 0n)) {
    return acc;
  } else {
    return xaeT18bRepeatPure(al_wrap((n - 1n)), cons(sym("!pure"), acc));
  }
}

/** True when a raw `(trait (Name ...) ...)` header includes any `!`-prefixed effect parameter or `(!e ...)` form. */
export function xaeT18bTraitHasEffP(args: unknown): boolean {
  return (
    pairp(args)
      ? (
        pairp(head(args))
          ? (al_truthy(xaeCaseProperP(head(args))) ? xaeT18bListHasEffParamP(tail(head(args))) : null)
          : null
      )
      : null
  );
}

/** Scans header parameter list `ps` for any `!`-prefixed symbol or pair headed by one. */
// local
function xaeT18bListHasEffParamP(ps: unknown): boolean {
  if ((!pairp(ps))) {
    return null;
  } else if ((al_truthy(xaeSymBangP(head(ps))) ||
    (pairp(head(ps)) && al_truthy(xaeSymBangP(head(head(ps))))))) {
    return true;
  } else {
    return xaeT18bListHasEffParamP(tail(ps));
  }
}

/** Validates a single effect token in a trait method's effect clause against capabilities, `!pure`, and `effset`. */
// local
function xaeT18bChkMethodEffAtom(x: unknown, effset: unknown, mlow: string, tname: string): boolean {
  if ((!(symbolp(x) && (!(x === null)) && al_truthy(xaeSymBangP(x))))) {
    return xaeRaise(("Trait error: method " + mlow + " of trait " + tname + " has a malformed effect clause"));
  } else {
    const low = stringDowncase(al_str(x));
    const base = ((al_len(low) > 1n) ? al_sub(low, 1n, al_len(low)) : "");
    if ((al_equal(base, "pure") || al_truthy(xaeCapNameValidP(base)) || effset.has(low))) {
      return true;
    } else {
      return xaeRaise(("Trait error: undeclared effect variable " + low + " in method " + mlow + " of trait " + tname));
    }
  }
}

/** Validates every element of a parenthesized method effect list. */
// local
function xaeT18bChkMethodEffList(xs: unknown, effset: unknown, mlow: string, tname: string): boolean {
  if ((xs === null)) {
    return true;
  } else if ((!pairp(xs))) {
    return xaeRaise(("Trait error: method " + mlow + " of trait " + tname + " has a malformed effect clause"));
  } else {
    if (pairp(head(xs))) {
      xaeT18bChkMethodEffList(head(xs), effset, mlow, tname);
    } else {
      xaeT18bChkMethodEffAtom(head(xs), effset, mlow, tname);
    }
    return xaeT18bChkMethodEffList(tail(xs), effset, mlow, tname);
  }
}

/** Validates a trait method's effect clause for any trait (with or without effect parameters), rejecting undeclared `!e`. */
export function xaeT18bChkMethodEff(eff: unknown, effset: unknown, mlow: string, tname: string): boolean {
  if ((eff === null)) {
    return true;
  } else if (symbolp(eff)) {
    return xaeT18bChkMethodEffAtom(eff, effset, mlow, tname);
  } else if ((pairp(eff) && al_truthy(xaeCaseProperP(eff)))) {
    return xaeT18bChkMethodEffList(eff, effset, mlow, tname);
  } else {
    return xaeRaise(("Trait error: method " + mlow + " of trait " + tname + " has a malformed effect clause"));
  }
}

/** Partitions trait header parameters into `(values tps eps)` with Wave-T18B rule 1 diagnostics. */
// local
function xaeT18bParseTraitParams(ps: unknown, tname: string, seen: unknown, tpacc: unknown, epacc: unknown): unknown {
  if ((!pairp(ps))) {
    if ((tpacc === null)) {
      return xaeRaise(("Trait error: trait " + tname + " expects at least 1 type parameter"));
    } else {
      return [reverse(tpacc), reverse(epacc)];
    }
  } else {
    const p = head(ps);
    if ((pairp(p) && symbolp(head(p)) && (!(head(p) === null)) && al_truthy(xaeSymBangP(head(p))))) {
      return xaeRaise(("Trait error: effect parameter " + stringDowncase(al_str(head(p))) + " of trait " + tname + " cannot carry trait constraints"));
    } else if ((!(symbolp(p) && (!(p === null))))) {
      return xaeRaise(("Trait error: invalid type parameter in trait " + tname));
    } else {
      const raw = al_str(p);
      const low = stringDowncase(raw);
      if (al_truthy(xaeSymBangP(p))) {
        const base = ((al_len(low) > 1n) ? al_sub(low, 1n, al_len(low)) : "");
        if (((al_len(base) === 0n) ||
          al_equal(base, "pure") ||
          al_equal(base, "unique") ||
          al_truthy(xaeCapNameValidP(base)) ||
          al_truthy(xaeTypeFbipBaseP(base)) ||
          (stringFind(raw, "/", 0n) >= 0n))) {
          return xaeRaise(("Trait error: invalid effect parameter " + low + " in the header of trait " + tname));
        } else if (seen.has(low)) {
          return xaeRaise(("Trait error: trait " + tname + " declares effect parameter " + low + " twice"));
        } else {
          return xaeT18bParseTraitParams(tail(ps), tname, mapPut(seen, low, true), tpacc, cons(low, epacc));
        }
      } else if (al_truthy(xaeT15KwSymP(low))) {
        return xaeRaise(("Type error: keyword " + low + " is not a type parameter"));
      } else if ((al_truthy(xaeKnownTypeSymP(p)) || (stringFind(raw, "/", 0n) >= 0n))) {
        return xaeRaise(("Trait error: invalid type parameter " + low + " in trait " + tname));
      } else if (seen.has(low)) {
        return xaeRaise(("Trait error: trait " + tname + " declares type parameter " + low + " twice"));
      } else {
        return xaeT18bParseTraitParams(tail(ps), tname, mapPut(seen, low, true), cons(low, tpacc), epacc);
      }
    }
  }
}

/** Parses a Wave-T18B trait header `(Name tp ... ep ...)` into `(values tname tps eps)`. */
// local
function xaeT18bParseTraitHdr(hdr: unknown, smap: unknown): unknown {
  if (((!pairp(hdr)) ||
    (!al_truthy(xaeCaseProperP(hdr))) ||
    (!symbolp(head(hdr))) ||
    (head(hdr) === null) ||
    (!pairp(tail(hdr))))) {
    return xaeRaise("Trait error: expected (trait (Name a ...) ...)");
  } else {
    const raw = al_str(head(hdr));
    const _sp = xaeT15ChkNoLeadSpace(raw);
    const low = stringDowncase(raw);
    if ((al_truthy(xaeSymBangP(head(hdr))) ||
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
      const [tps, eps] = xaeT18bParseTraitParams(tail(hdr), low, new Map(), null, null);
      return [low, tps, eps];
    }
  }
}

/** Validates an effect argument expression against capabilities, `!pure`, and declared `effset`. */
// local
function xaeT18bChkEffArg(e: unknown, effset: unknown, ctx: string): boolean {
  if ((e === null)) {
    return true;
  } else if (symbolp(e)) {
    if ((!al_truthy(xaeT18bEffAtomP(e)))) {
      return xaeRaise(("Type error: invalid effect argument " + xaeFormatSexp(e) + " in " + ctx));
    } else {
      const low = stringDowncase(al_str(e));
      const base = al_sub(low, 1n, al_len(low));
      if ((al_equal(base, "pure") || al_truthy(xaeCapNameValidP(base)) || effset.has(low))) {
        return true;
      } else {
        return xaeRaise(("Type error: unknown effect " + low));
      }
    }
  } else if ((pairp(e) && al_truthy(xaeCaseProperP(e)))) {
    return xaeT18bChkEffArgList(e, effset, ctx);
  } else {
    return xaeRaise(("Type error: invalid effect argument " + xaeFormatSexp(e) + " in " + ctx));
  }
}

/** Validates each effect argument in a list against `effset`. */
// local
function xaeT18bChkEffArgList(es: unknown, effset: unknown, ctx: string): boolean {
  if ((!pairp(es))) {
    return true;
  } else {
    xaeT18bChkEffArg(head(es), effset, ctx);
    return xaeT18bChkEffArgList(tail(es), effset, ctx);
  }
}

/** Parses `:super` entries that may carry trailing effect arguments into `(values sups smaps seffs)`. */
// local
function xaeT18bParseSupers(es: unknown, tname: string, tps: unknown, effset: unknown, smap: unknown, seen: unknown, nacc: unknown, macc: unknown, eacc: unknown): unknown {
  if ((!pairp(es))) {
    return [reverse(nacc), reverse(macc), reverse(eacc)];
  } else {
    const e = head(es);
    if ((!(pairp(e) &&
      al_truthy(xaeCaseProperP(e)) &&
      symbolp(head(e)) &&
      (!(head(e) === null)) &&
      pairp(tail(e))))) {
      return xaeRaise(("Trait error: malformed supertrait " + xaeFormatSexp(e) + " in trait " + tname));
    } else {
      const sn = stringDowncase(al_str(head(e)));
      const strec = xaeLookupTrait(sn, smap);
      if (al_equal(sn, tname)) {
        return xaeRaise(("Trait error: supertrait cycle: " + tname + " -> " + tname));
      } else if ((strec === null)) {
        return xaeRaise(("Trait error: unknown supertrait " + sn + " of trait " + tname));
      } else {
        const [targs, eargs, bad] = xaeT18bSplitEffArgs(tail(e));
        const wantT = xaeProperListLenLoop(xaeT15TrecTps(strec), 0n);
        const gotT = xaeProperListLenLoop(targs, 0n);
        const wantE = xaeProperListLenLoop(xaeT18bTraitEps(sn, smap), 0n);
        const gotE = xaeProperListLenLoop(eargs, 0n);
        if (al_truthy(bad)) {
          return xaeRaise(("Trait error: malformed supertrait " + xaeFormatSexp(e) + " in trait " + tname));
        } else if ((!(wantT === gotT))) {
          return xaeRaise(("Type error: trait " + sn + " expects " + al_str(wantT) + " type arguments, got " + al_str(gotT)));
        } else if ((gotE > wantE)) {
          return xaeRaise(("Trait error: supertrait " + sn + " of trait " + tname + " expects at most " + al_str(wantE) + " effect arguments, got " + al_str(gotE)));
        } else {
          const _ec = xaeT18bChkEffArgList(eargs, effset, ("supertrait " + sn));
          const idxs = xaeT15SuperArgIdxs(targs, tps, sn, tname, null);
          const skey = (sn + ":" + xaeFormatSexp(idxs));
          const padded = xaeT18bPadEffs(eargs, wantE);
          if (seen.has(skey)) {
            return xaeRaise(("Trait error: duplicate supertrait " + sn + " in trait " + tname));
          } else {
            return xaeT18bParseSupers(tail(es), tname, tps, effset, smap, mapPut(seen, skey, true), (al_truthy(xaeEffMemberP(sn, nacc)) ? nacc : cons(sn, nacc)), cons(cons(sn, idxs), macc), cons(cons(sn, padded), eacc));
          }
        }
      }
    }
  }
}

/** Validates every `(name type)` entry of a trait method signature under both `tpset` and `effset`. */
// local
function xaeT18bChkMethodParams(ps: unknown, mlow: string, tname: string, smap: unknown, tpset: unknown, effset: unknown): boolean {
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
      xaeValidateAndExpandRetType(head(tail(p)), smap, tpset, effset);
      return xaeT18bChkMethodParams(tail(ps), mlow, tname, smap, tpset, effset);
    }
  }
}

/** Parses one method signature or default method of an effect-parameterized trait. */
// local
function xaeT18bParseTraitMethod(item: unknown, tname: string, tps: unknown, tpset: unknown, effset: unknown, amap: unknown, seen: unknown, smap: unknown): unknown {
  const isDef = (pairp(item) ? xaeImplDefHeadP(head(item)) : null);
  const msig = (al_truthy(isDef) ? tail(item) : item);
  const n = (pairp(msig) ? xaeProperListLenLoop(msig, 0n) : -1n);
  if (((!pairp(msig)) || (!symbolp(head(msig))) || (head(msig) === null))) {
    return xaeRaise(("Trait error: malformed method signature in trait " + tname));
  } else {
    const mraw = al_str(head(msig));
    const mlow = stringDowncase(mraw);
    const params0 = ((n >= 2n) ? head(tail(msig)) : null);
    const arrow = ((n >= 3n) ? nth(2n, msig) : null);
    const ret0 = ((n >= 4n) ? nth(3n, msig) : null);
    const tail_2 = ((n >= 4n) ? tail(tail(tail(tail(msig)))) : null);
    const hasEff = (pairp(tail_2) ? xaeTraitCapFormP(head(tail_2)) : null);
    const eff = (al_truthy(hasEff) ? head(tail_2) : null);
    const rest = (al_truthy(hasEff) ? tail(tail_2) : tail_2);
    const owner = xaeTraitOfMethod(mlow, smap);
    if (((al_len(mraw) === 0n) ||
      (!al_truthy(xaeQualNameOkP(mlow))) ||
      al_truthy(xaeSymBangP(head(msig))))) {
      return xaeRaise(("Trait error: invalid method name " + mlow + " in trait " + tname));
    } else if ((seen.has(mlow) ||
      (!(owner === null)) ||
      (!((smap.get(stringToSymbol(("__trait_at:" + mlow))) ?? null) === null)))) {
      return xaeRaise(("Trait error: method " + mlow + " of trait " + tname + " collides with an existing trait member"));
    } else if (((n < 4n) || (!symbolp(arrow)) || (!(al_equal(stringDowncase(al_str(arrow)), "->"))))) {
      return xaeRaise(("Trait error: method " + mlow + " of trait " + tname + " must declare a return type"));
    } else if ((xaeProperListLenLoop(params0, 0n) < 1n)) {
      return xaeRaise(("Trait error: method " + mlow + " of trait " + tname + " requires at least 1 parameter"));
    } else if (al_truthy(xaeParamsBindResultP(params0))) {
      return xaeRaise(("Trait error: method " + mlow + " of trait " + tname + " may not name a parameter result"));
    } else {
      const _rn = xaeChkReservedName(stringToSymbol(mlow));
      const _ef = xaeT18bChkMethodEff(eff, effset, mlow, tname);
      const params = xaeT15ExpandParamsAssoc(params0, amap, tps, null);
      const ret = xaeT15ExpandBareAssoc(ret0, amap, tps);
      const _uq = xaeTraitChkUnique(params, ret, mlow, tname);
      const _pc = xaeT18bChkMethodParams(params, mlow, tname, smap, tpset, effset);
      const _rc = xaeValidateAndExpandRetType(head(xaeSplitRetRefinement(ret, smap, tpset)), smap, tpset, effset);
      const _mn = xaeT15ChkMethodMentionsAll(tps, params, ret, mlow, tname, smap);
      const self = (() => {
        const si = xaeTraitSelfIdx(params, head(tps), 0n);
        if ((si < 0n)) {
          return 0n;
        } else {
          return si;
        }
      })();
      const ar = xaeProperListLenLoop(params, 0n);
      if (al_truthy(isDef)) {
        const [ctrs, body] = xaeTraitSplitCtrs(rest, null);
        if ((!pairp(body))) {
          return xaeRaise(("Trait error: default method " + mlow + " of trait " + tname + " has no body"));
        } else {
          const _bv = xaeValidateExprsTypes(body, smap, tpset, effset);
          return [mlow, params, ret, eff, self, ar, ctrs, [(al_truthy(hasEff) ? [eff] : null), body]];
        }
      } else {
        xaeTraitChkContracts(rest, mlow, tname);
        return [mlow, params, ret, eff, self, ar, rest];
      }
    }
  }
}

/** Parses all methods of an effect-parameterized trait in declaration order. */
// local
function xaeT18bParseTraitMethods(ms: unknown, tname: string, tps: unknown, tpset: unknown, effset: unknown, amap: unknown, seen: unknown, smap: unknown, acc: unknown): unknown {
  if ((!pairp(ms))) {
    return reverse(acc);
  } else {
    const rec = xaeT18bParseTraitMethod(head(ms), tname, tps, tpset, effset, amap, seen, smap);
    return xaeT18bParseTraitMethods(tail(ms), tname, tps, tpset, effset, amap, mapPut(seen, al_at(rec, 0n), true), smap, cons(rec, acc));
  }
}

/** True when any method in `ms` mentions effect parameter `ep` in its params, return type, or effect clause. */
// local
function xaeT18bMsUseEpP(ms: unknown, ep: string): boolean {
  if ((!pairp(ms))) {
    return null;
  } else if (al_truthy((() => {
    const m = head(ms);
    return al_or(
      xaeT12MentionsP(al_at(m, 3n), ep),
      () => al_or(xaeT12MentionsP(al_at(m, 2n), ep), () => xaeT12MentionsP(al_at(m, 1n), ep))
    );
  })())) {
    return true;
  } else {
    return xaeT18bMsUseEpP(tail(ms), ep);
  }
}

/** True when any supertrait effect argument list in `seffs` mentions effect parameter `ep`. */
// local
function xaeT18bSeffsUseEpP(seffs: unknown, ep: string): boolean {
  if ((!pairp(seffs))) {
    return null;
  } else if (al_truthy(xaeT12MentionsP(tail(head(seffs)), ep))) {
    return true;
  } else {
    return xaeT18bSeffsUseEpP(tail(seffs), ep);
  }
}

/** Rejects any declared trait effect parameter not mentioned by any method or supertrait effect argument. */
// local
function xaeT18bChkEparamsUsed(eps: unknown, ms: unknown, seffs: unknown, tname: string): boolean {
  if ((!pairp(eps))) {
    return true;
  } else if ((al_truthy(xaeT18bMsUseEpP(ms, head(eps))) || al_truthy(xaeT18bSeffsUseEpP(seffs, head(eps))))) {
    return xaeT18bChkEparamsUsed(tail(eps), ms, seffs, tname);
  } else {
    return xaeRaise(("Trait error: effect parameter " + head(eps) + " of trait " + tname + " is not used by any method"));
  }
}

/** Polarity walk for trait effect-parameter variance, supporting `fn`, `dyn`, `record`, containers, and user types. */
// local
function xaeT18bEvarWalk(ty: unknown, pol: bigint, effps: unknown, smap: unknown, acc: unknown): unknown {
  if (al_truthy(xaeSymBangP(ty))) {
    return xaeEvarMark(ty, pol, effps, acc);
  } else if ((!pairp(ty))) {
    return acc;
  } else if ((!al_truthy(xaeCaseProperP(ty)))) {
    return acc;
  } else if (al_truthy(xaeT18bEffArgP(ty))) {
    return xaeT18bEvarWalkList(ty, pol, effps, smap, acc);
  } else if ((!(symbolp(head(ty)) && (!(head(ty) === null))))) {
    return xaeT18bEvarWalkList(ty, 3n, effps, smap, acc);
  } else {
    const h = xaeUnbangTypeStr(head(ty));
    const as = tail(ty);
    if ((al_equal(h, "fn") || al_equal(h, "function"))) {
      const a1 = xaeT18bEvarWalkList(((pairp(as) && pairp(head(as))) ? head(as) : null), xaeEvarFlip(pol), effps, smap, acc);
      const a2 = ((pairp(as) && pairp(tail(as))) ? xaeT18bEvarWalk(head(tail(as)), pol, effps, smap, a1) : a1);
      if ((pairp(as) && pairp(tail(as)) && pairp(tail(tail(as))))) {
        return xaeT18bEvarWalk(nth(2n, as), pol, effps, smap, a2);
      } else {
        return a2;
      }
    } else if (al_equal(h, "dyn")) {
      return xaeT18bEvarWalkDyn(as, pol, effps, smap, acc);
    } else if (al_equal(h, "record")) {
      return xaeT18bEvarWalkRec(as, pol, effps, smap, acc);
    } else if ((al_equal(h, "vec") || al_equal(h, "map"))) {
      return xaeT18bEvarWalkList(as, 3n, effps, smap, acc);
    } else if (al_truthy(xaeBuiltinTypeCtorP(h))) {
      return xaeT18bEvarWalkList(as, pol, effps, smap, acc);
    } else {
      return xaeT18bEvarWalkUargs(as, (smap.get(xaeEvarKey(h)) ?? null), pol, effps, smap, acc);
    }
  }
}

/** Walks a list of type expressions at one polarity. */
// local
function xaeT18bEvarWalkList(ts: unknown, pol: bigint, effps: unknown, smap: unknown, acc: unknown): unknown {
  if ((!pairp(ts))) {
    return acc;
  } else {
    return xaeT18bEvarWalkList(tail(ts), pol, effps, smap, xaeT18bEvarWalk(head(ts), pol, effps, smap, acc));
  }
}

/** Walks user-type arguments using recorded variance list `vl`. */
// local
function xaeT18bEvarWalkUargs(as: unknown, vl: unknown, pol: bigint, effps: unknown, smap: unknown, acc: unknown): unknown {
  if ((!pairp(as))) {
    return acc;
  } else {
    const p = ((al_truthy(xaeT18bEffArgP(head(as))) && pairp(vl) && al_eq(head(vl), sym("co"))) ? pol : 3n);
    return xaeT18bEvarWalkUargs(tail(as), (pairp(vl) ? tail(vl) : null), pol, effps, smap, xaeT18bEvarWalk(head(as), p, effps, smap, acc));
  }
}

/** Walks `(record (:k T) ...)` field types at polarity `pol`. */
// local
function xaeT18bEvarWalkRec(as: unknown, pol: bigint, effps: unknown, smap: unknown, acc: unknown): unknown {
  if ((!pairp(as))) {
    return acc;
  } else {
    const f = head(as);
    const ft = ((pairp(f) && (xaeProperListLenLoop(f, 0n) === 2n)) ? head(tail(f)) : ((pairp(f) && (xaeProperListLenLoop(f, 0n) === 3n)) ? nth(2n, f) : null));
    return xaeT18bEvarWalkRec(tail(as), pol, effps, smap, ((ft === null) ? acc : xaeT18bEvarWalk(ft, pol, effps, smap, acc)));
  }
}

/** Walks `(dyn (Tr E ... (= (A) T) ...))` using `Tr`'s own effect variances and invariant associated types. */
// local
function xaeT18bEvarWalkDyn(as: unknown, pol: bigint, effps: unknown, smap: unknown, acc: unknown): unknown {
  if ((!pairp(as))) {
    return acc;
  } else {
    const sp = xaeT18bTryParseDynSpec(head(as));
    if ((sp === null)) {
      return acc;
    } else {
      const vars = xaeT18bTraitVars(al_at(sp, 0n), smap);
      const a1 = xaeT18bEvarWalkSeffArgs(al_at(sp, 1n), vars, pol, effps, smap, acc);
      return xaeT18bEvarWalkAssocBinds(al_at(sp, 2n), effps, smap, a1);
    }
  }
}

/** Walks effect arguments against a trait's variance list (`'co`, `'contra`, `'inv`). */
// local
function xaeT18bEvarWalkSeffArgs(es: unknown, vars: unknown, pol: bigint, effps: unknown, smap: unknown, acc: unknown): unknown {
  if ((!pairp(es))) {
    return acc;
  } else {
    const v = (pairp(vars) ? head(vars) : sym("inv"));
    const p = (al_eq(v, sym("co")) ? pol : (al_eq(v, sym("contra")) ? xaeEvarFlip(pol) : 3n));
    return xaeT18bEvarWalkSeffArgs(tail(es), (pairp(vars) ? tail(vars) : null), pol, effps, smap, xaeT18bEvarWalk(head(es), p, effps, smap, acc));
  }
}

/** Walks bound associated types in a `dyn` spec at invariant polarity `3`. */
// local
function xaeT18bEvarWalkAssocBinds(abinds: unknown, effps: unknown, smap: unknown, acc: unknown): unknown {
  if ((!pairp(abinds))) {
    return acc;
  } else {
    return xaeT18bEvarWalkAssocBinds(tail(abinds), effps, smap, xaeT18bEvarWalk(tail(head(abinds)), 3n, effps, smap, acc));
  }
}

/** Walks all methods of a trait to accumulate per-effect-parameter polarities. */
// local
function xaeT18bEvarWalkMethods(ms: unknown, effps: unknown, tpset: unknown, smap: unknown, acc: unknown): unknown {
  if ((!pairp(ms))) {
    return acc;
  } else {
    const m = head(ms);
    const ptys = xaeEvarExpand(xaeT15ParamTys(al_at(m, 1n), null), smap, tpset, null);
    const rty = xaeExpandType(al_at(m, 2n), smap, tpset, new Map(), new Map());
    const __th_1 = acc;
    const __th_2 = xaeT18bEvarWalkList(ptys, 2n, effps, smap, __th_1);
    const __th_3 = xaeT18bEvarWalk(rty, 1n, effps, smap, __th_2);
    const __th_4 = xaeT18bEvarWalk(al_at(m, 3n), 1n, effps, smap, __th_3);
    return xaeT18bEvarWalkMethods(tail(ms), effps, tpset, smap, __th_4);
  }
}

/** Propagates supertrait effect variances onto a subtrait's effect parameters. */
// local
function xaeT18bEvarWalkSupers(seffs: unknown, effps: unknown, smap: unknown, acc: unknown): unknown {
  if ((!pairp(seffs))) {
    return acc;
  } else {
    const se = head(seffs);
    const svars = xaeT18bTraitVars(head(se), smap);
    return xaeT18bEvarWalkSupers(tail(seffs), effps, smap, xaeT18bEvarWalkSeffArgs(tail(se), svars, 1n, effps, smap, acc));
  }
}

/** Converts recorded polarities (1 -> `'co`, 2 -> `'contra`, 3 -> `'inv`) into a variance list matching `eps`. */
// local
function xaeT18bPolsToVars(eps: unknown, pols: unknown, acc: unknown): unknown {
  if ((!pairp(eps))) {
    return reverse(acc);
  } else {
    const p = al_map_get_or(pols, head(eps), 0n);
    return xaeT18bPolsToVars(tail(eps), pols, cons(((p === 2n) ? sym("contra") : ((p === 3n) ? sym("inv") : sym("co"))), acc));
  }
}

/** Computes the variance list (`'co`, `'contra`, `'inv`) for each effect parameter of a trait. */
// local
function xaeT18bComputeTraitVars(eps: unknown, ms: unknown, seffs: unknown, tpset: unknown, smap: unknown): unknown {
  const effps = xaeTparamSet(eps, new Map());
  const p1 = xaeT18bEvarWalkMethods(ms, effps, tpset, smap, new Map());
  const p2 = xaeT18bEvarWalkSupers(seffs, effps, smap, p1);
  return xaeT18bPolsToVars(eps, p2, null);
}

/** Evaluates an effect-parameterized `(trait (Name tp ... !e ...) [:super ...] ...)` declaration. */
export function xaeT18bEvalTrait(args: unknown, genv: unknown): unknown {
  const smap = xaeGenvStructs(genv);
  const [tname, tps, eps] = xaeT18bParseTraitHdr(head(args), smap);
  const tpset = xaeTparamSet(tps, new Map());
  const effset = xaeTparamSet(eps, new Map());
  const body = tail(args);
  const hasSup = (pairp(body) ? xaeSuperKwP(head(body)) : null);
  const supEs = (
    al_truthy(hasSup)
      ? (
        (!pairp(tail(body)))
          ? xaeRaise(("Trait error: :super of trait " + tname + " names no supertrait"))
          : (() => {
            const es = xaeSuperSpecEntries(head(tail(body)));
            if ((es === null)) {
              return xaeRaise(("Trait error: malformed :super clause in trait " + tname));
            } else {
              return es;
            }
          })()
      )
      : null
  );
  const rawItems = (al_truthy(hasSup) ? tail(tail(body)) : body);
  const [sups, smaps, seffs] = xaeT18bParseSupers(supEs, tname, tps, effset, smap, new Map(), null, null, null);
  const [aes, mitems] = xaeT15SplitTraitItems(rawItems, null, null);
  if (((mitems === null) && (sups === null) && (aes === null))) {
    return xaeRaise(("Trait error: trait " + tname + " declares no methods"));
  } else {
    const assocs = xaeT15ParseAssocs(aes, tname, tps, tpset, smap, new Map(), null);
    const smap1 = xaeT15RegAssocs(assocs, tname, xaeProperListLenLoop(tps, 0n), smap);
    const amap = xaeT15AssocMap(assocs, new Map());
    const ms = xaeT18bParseTraitMethods(mitems, tname, tps, tpset, effset, amap, new Map(), smap1, null);
    const _eu = xaeT18bChkEparamsUsed(eps, ms, seffs, tname);
    const _mm = xaeTraitChkMethodMods(ms, tname);
    const _fr = xaeTraitChkFree(ms, tname, genv);
    const vars = xaeT18bComputeTraitVars(eps, ms, seffs, tpset, smap1);
    const trec = [tname, head(tps), ms, sups, tps, assocs, smaps];
    const smap2 = mapPut(mapPut(mapPut(smap1, sym("__xat_any_trait"), true), xaeTraitKey(tname), trec), stringToSymbol(("__trait_eff:" + tname)), [eps, vars, seffs]);
    const g1 = xaeGenvWithStructs(genv, smap2);
    const g2 = xaeTraitRegisterMethods(ms, tname, g1);
    const _dc = (
      (tail(tps) === null)
        ? xaeTraitChkDefaults(ms, tname, head(tps), sups, xaeGenvStructs(g2))
        : true
    );
    return [stringToSymbol(tname), g2];
  }
}

/** Rejects shorthand `(a Tr ...)` constraints on an effect-parameterized trait in a `def` or `impl` header. */
export function xaeT18bChkHdrShorthand(hdr: unknown, ctx: string, smap: unknown): boolean {
  if ((!pairp(hdr))) {
    return true;
  } else {
    const ps = ((symbolp(head(hdr)) && (!(head(hdr) === null))) ? tail(hdr) : hdr);
    return xaeT18bChkShorthandList(ps, ctx, smap);
  }
}

/** Walks raw header items before `:where`, rejecting `(a Tr)` when `Tr` declares effect parameters. */
// local
function xaeT18bChkShorthandList(ps: unknown, ctx: string, smap: unknown): boolean {
  if ((!pairp(ps))) {
    return true;
  } else {
    const p = head(ps);
    if ((symbolp(p) && (!(p === null)) && al_equal(stringDowncase(al_str(p)), ":where"))) {
      return true;
    } else if ((pairp(p) && symbolp(head(p)) && (!(head(p) === null)) && pairp(tail(p)))) {
      xaeT18bChkShorthandTraits(tail(p), stringDowncase(al_str(head(p))), ctx, smap);
      return xaeT18bChkShorthandList(tail(ps), ctx, smap);
    } else {
      return xaeT18bChkShorthandList(tail(ps), ctx, smap);
    }
  }
}

/** Rejects any trait in `trs` that declares effect parameters with the Section 3.2 rule 10 diagnostic. */
// local
function xaeT18bChkShorthandTraits(trs: unknown, tp: string, ctx: string, smap: unknown): boolean {
  if ((!pairp(trs))) {
    return true;
  } else {
    const tr = head(trs);
    if ((symbolp(tr) && (!(tr === null)) && pairp(xaeT18bTraitEps(stringDowncase(al_str(tr)), smap)))) {
      const tn = stringDowncase(al_str(tr));
      return xaeRaise(("Type error: constraint (" + tp + " " + tn + ") in " + ctx + " must give the effect arguments of trait " + tn + "; write :where (" + tn + " " + tp + " !e)"));
    } else {
      return xaeT18bChkShorthandTraits(tail(trs), tp, ctx, smap);
    }
  }
}

/** Validates `:where` constraints of a `def` or parameterized `impl` header, accepting trailing effect arguments. */
export function xaeT18bValidateWhereCons(wcons: unknown, ctx: string, tpset: unknown, effset: unknown, smap: unknown): boolean {
  if ((!pairp(wcons))) {
    return true;
  } else {
    const c = head(wcons);
    if (al_eq(al_at(c, 0n), sym("trait"))) {
      const tr = al_at(c, 1n);
      const trec = xaeLookupTrait(tr, smap);
      if ((trec === null)) {
        return xaeRaise(("Type error: unknown trait " + tr + " in :where of " + ctx));
      } else {
        const [targs, eargs, bad] = xaeT18bSplitEffArgs(al_at(c, 2n));
        const wantT = xaeProperListLenLoop(xaeT15TrecTps(trec), 0n);
        const gotT = xaeProperListLenLoop(targs, 0n);
        const wantE = xaeProperListLenLoop(xaeT18bTraitEps(tr, smap), 0n);
        const gotE = xaeProperListLenLoop(eargs, 0n);
        if (al_truthy(bad)) {
          return xaeRaise(("Type error: malformed :where constraint for trait " + tr + " in " + ctx));
        } else if ((!(gotT === wantT))) {
          return xaeRaise(("Type error: trait " + tr + " expects " + al_str(wantT) + " type arguments, got " + al_str(gotT)));
        } else if ((gotE > wantE)) {
          return xaeRaise(("Type error: trait " + tr + " expects at most " + al_str(wantE) + " effect arguments, got " + al_str(gotE)));
        } else {
          xaeT18bChkEffArgList(eargs, effset, ctx);
          return xaeT18bValidateWhereCons(tail(wcons), ctx, tpset, effset, smap);
        }
      }
    } else {
      const anm = al_at(c, 1n);
      const arec = xaeT15LookupAssoc(anm, smap);
      if ((arec === null)) {
        return xaeRaise(("Type error: unknown associated type " + anm + " in :where of " + ctx));
      } else {
        return xaeT18bValidateWhereCons(tail(wcons), ctx, tpset, effset, smap);
      }
    }
  }
}

/** True when an `(impl ...)` form involves Wave-T18B effect traits, impl effect args, impl effect params, or `:where`. */
export function xaeT18bImplNeedsP(args: unknown, smap: unknown): boolean {
  if ((!(pairp(args) && al_truthy(xaeCaseProperP(args))))) {
    return null;
  } else {
    const isp = (
      al_truthy(xaeT15ImplParFormP(args))
        ? al_bool((!(al_truthy(xaeImplPlainHdrP(head(args), smap)))))
        : null
    );
    const hdr = (al_truthy(isp) ? head(tail(args)) : head(args));
    const tname = (
      (pairp(hdr) && symbolp(head(hdr)) && (!(head(hdr) === null)))
        ? stringDowncase(al_str(head(hdr)))
        : ""
    );
    return (
      ((!(al_equal(tname, ""))) && (!(xaeT18bTraitEffRec(tname, smap) === null)))
        ? true
        : al_or(
          (pairp(hdr) ? xaeT18bListHasEffArgP(tail(hdr)) : null),
          () => (al_truthy(isp) ? (pairp(head(args)) ? xaeT18bParHdrHasT18bP(head(args)) : null) : null)
        )
    );
  }
}

/** True when `xs` contains any effect argument shape. */
// local
function xaeT18bListHasEffArgP(xs: unknown): boolean {
  if ((!pairp(xs))) {
    return null;
  } else if (al_truthy(xaeT18bEffArgP(head(xs)))) {
    return true;
  } else {
    return xaeT18bListHasEffArgP(tail(xs));
  }
}

/** True when a parameterized impl parameter list declares an `!e` effect parameter or a `:where` tail. */
// local
function xaeT18bParHdrHasT18bP(ps: unknown): boolean {
  if ((!pairp(ps))) {
    return null;
  } else if (al_truthy(xaeSymBangP(head(ps)))) {
    return true;
  } else if ((symbolp(head(ps)) &&
    (!(head(ps) === null)) &&
    al_equal(stringDowncase(al_str(head(ps))), ":where"))) {
    return true;
  } else {
    return xaeT18bParHdrHasT18bP(tail(ps));
  }
}

/** Builds an effect substitution map `ep_i -> norm(earg_i)`. */
// local
function xaeT18bBuildEsub(eps: unknown, eargs: unknown, acc: unknown): unknown {
  if (((!pairp(eps)) || (!pairp(eargs)))) {
    return acc;
  } else {
    return xaeT18bBuildEsub(tail(eps), tail(eargs), mapPut(acc, head(eps), xaeT18bNormEff(head(eargs), new Map())));
  }
}

/** Normalizes every effect argument in `eargs` into a list of sorted capability-name lists. */
// local
function xaeT18bNormEffList(eargs: unknown, acc: unknown): unknown {
  if ((!pairp(eargs))) {
    return reverse(acc);
  } else {
    return xaeT18bNormEffList(tail(eargs), cons(xaeT18bNormEff(head(eargs), new Map()), acc));
  }
}

/** Substitutes effect variables in `esub` inside `fn`, `dyn`, and user-type effect slots of surface type `texpr`. */
// local
function xaeT18bSubstEffType(texpr: unknown, esub: unknown): unknown {
  if ((al_len(esub) === 0n)) {
    return texpr;
  } else if (al_truthy(xaeSymBangP(texpr))) {
    const low = stringDowncase(al_str(texpr));
    if (esub.has(low)) {
      return xaeT18bNfToSexp((esub.get(low) ?? null));
    } else {
      return texpr;
    }
  } else if ((!pairp(texpr))) {
    return texpr;
  } else if ((!al_truthy(xaeCaseProperP(texpr)))) {
    return texpr;
  } else if (al_truthy(xaeT18bEffArgP(texpr))) {
    return xaeT18bNfToSexp(xaeT18bNormEff(texpr, esub));
  } else if ((symbolp(head(texpr)) && (!(head(texpr) === null)))) {
    const hs = stringDowncase(al_str(head(texpr)));
    const as = tail(texpr);
    if (((al_equal(hs, "fn") || al_equal(hs, "function")) && pairp(as) && pairp(tail(as)))) {
      const nps = xaeT18bSubstEffTypeList(head(as), esub, null);
      const nr = xaeT18bSubstEffType(head(tail(as)), esub);
      if (pairp(tail(tail(as)))) {
        const nf = xaeT18bNormEff(nth(2n, as), esub);
        if ((nf === null)) {
          return [head(texpr), nps, nr];
        } else {
          return [head(texpr), nps, nr, xaeT18bNfToSexp(nf)];
        }
      } else {
        return [head(texpr), nps, nr];
      }
    } else if (al_equal(hs, "dyn")) {
      return cons(head(texpr), xaeT18bSubstEffTypeList(as, esub, null));
    } else {
      return cons(head(texpr), xaeT18bSubstEffTypeList(as, esub, null));
    }
  } else {
    return xaeT18bSubstEffTypeList(texpr, esub, null);
  }
}

/** Maps `xae-t18b-subst-eff-type` across a list. */
// local
function xaeT18bSubstEffTypeList(xs: unknown, esub: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return reverse(acc);
  } else {
    return xaeT18bSubstEffTypeList(tail(xs), esub, cons(xaeT18bSubstEffType(head(xs), esub), acc));
  }
}

/** Checks that every effect variable in `eps` appears in the effect position of at least one `:where` trait constraint. */
// local
function xaeT18bChkImplDet(eps: unknown, wcons: unknown, tname: string): boolean {
  if ((!pairp(eps))) {
    return true;
  } else if (al_truthy(xaeT18bWconsDetEpP(wcons, head(eps)))) {
    return xaeT18bChkImplDet(tail(eps), wcons, tname);
  } else {
    return xaeRaise(("Impl error: effect parameter " + head(eps) + " of impl of trait " + tname + " is not determined by a :where constraint"));
  }
}

/** True when `ep` occurs in the trailing effect arguments of some `:where` trait constraint in `wcons`. */
// local
function xaeT18bWconsDetEpP(wcons: unknown, ep: string): boolean {
  if ((!pairp(wcons))) {
    return null;
  } else {
    const c = head(wcons);
    if (al_eq(al_at(c, 0n), sym("trait"))) {
      const [_ta, ea, _b] = xaeT18bSplitEffArgs(al_at(c, 2n));
      if (al_truthy(xaeT12MentionsP(ea, ep))) {
        return true;
      } else {
        return xaeT18bWconsDetEpP(tail(wcons), ep);
      }
    } else {
      return xaeT18bWconsDetEpP(tail(wcons), ep);
    }
  }
}

/** Compiles and installs each `(def m ...)` of a Wave-T18B impl, enforcing normalized effect agreement under `esub`. */
// local
function xaeT18bInstallImplDefs(dfs: unknown, trec: unknown, tname: string, key: string, tpset: unknown, effset: unknown, esub: unknown, abinds: unknown, genv: unknown, tbl: unknown): unknown {
  if ((!pairp(dfs))) {
    return [tbl, genv];
  } else {
    const d = head(dfs);
    if ((!(pairp(d) &&
      al_truthy(xaeCaseProperP(d)) &&
      al_truthy(xaeImplDefHeadP(head(d))) &&
      pairp(tail(d)) &&
      symbolp(head(tail(d))) &&
      (!(head(tail(d)) === null))))) {
      return xaeRaise(("Impl error: malformed method definition in impl of trait " + tname));
    } else {
      const mlow = stringDowncase(al_str(head(tail(d))));
      const rec = xaeTraitMethodRec(al_at(trec, 2n), mlow);
      if ((rec === null)) {
        return xaeRaise(("Impl error: trait " + tname + " has no method " + mlow));
      } else if (tbl.has(stringToSymbol(al_at(rec, 0n)))) {
        return xaeRaise(("Impl error: duplicate method " + al_at(rec, 0n) + " in impl of trait " + tname + " for " + key));
      } else {
        const mnm = al_at(rec, 0n);
        const paramsRaw = nth(2n, d);
        const _ar = xaeImplChkArity(paramsRaw, rec, mnm, tname, key);
        const after = tail(tail(tail(d)));
        const hasRet = xaeReturnArrowP(after);
        const rawret = (al_truthy(hasRet) ? xaeReturnTypeWithBody(after, "impl") : null);
        const after1 = (al_truthy(hasRet) ? tail(tail(after)) : after);
        const implEff = xaeDefunCapSpec(after1);
        const rem = xaeSplitDefunCap(after1, effset);
        const expNf = xaeT18bNormEff(al_at(rec, 3n), esub);
        const gotNf = xaeT18bNormEff(implEff, new Map());
        const _ec = (
          al_equal(expNf, gotNf)
            ? true
            : xaeRaise(("Impl error: method " + mnm + " of trait " + tname + " for " + key + " declares effects that differ from the trait"))
        );
        const cinfo = xaeSplitContractsLoop(rem, null, null, null);
        const body = al_at(cinfo, 3n);
        const smap = xaeGenvStructs(genv);
        const pinfo = xaeParseParamsWithReqs(paramsRaw, "impl", smap, tpset, effset);
        const _rv = (
          (al_at(pinfo, 2n) >= 0n)
            ? xaeRaise(("Impl error: method " + mnm + " of trait " + tname + " cannot take &rest parameters"))
            : true
        );
        const _rtv = (
          al_truthy(hasRet)
            ? xaeValidateAndExpandRetType(head(xaeSplitRetRefinement(rawret, smap, tpset)), smap, tpset, effset)
            : true
        );
        const _bv = xaeValidateExprsTypes(body, smap, tpset, effset);
        const binds = xaeTraitCtrBinds(al_at(rec, 1n), paramsRaw, null);
        const tctrs = ((al_len(rec) >= 7n) ? al_at(rec, 6n) : null);
        const treqs = xaeTraitCtrPreds(tctrs, "requires", binds, null);
        const tens = xaeTraitCtrPreds(tctrs, "ensures", binds, null);
        const preqs = append(al_at(pinfo, 1n), append(treqs, al_at(cinfo, 0n)));
        const pens = append(tens, al_at(cinfo, 1n));
        const clenv = (
          ((al_len(tpset) > 0n) || (al_len(effset) > 0n))
            ? [cons(sym("__xa_tscope"), cons(tpset, effset))]
            : null
        );
        const clo = xaeMakeCloTr(
          al_at(pinfo, 0n),
          body,
          clenv,
          genv,
          (tname + ":" + key + ":" + mnm),
          preqs,
          pens,
          al_at(cinfo, 2n),
          xaeOptPts(xaeParamsPtypes(paramsRaw, tpset, smap)),
          (
            al_truthy(hasRet)
              ? xaeRetMarker(head(xaeSplitRetRefinement(rawret, smap, tpset)), tpset, smap)
              : null
          ),
          -1n
        );
        const ng = xaeEnvDefineGlobal(
          stringToSymbol(xaeXatImplName(tname, key, mnm)),
          clo,
          xaeEnvDefineGlobal(xaeImplFnSym(tname, key, mnm), clo, genv)
        );
        return xaeT18bInstallImplDefs(tail(dfs), trec, tname, key, tpset, effset, esub, abinds, ng, mapPut(tbl, stringToSymbol(mnm), true));
      }
    }
  }
}

/** Installs omitted default methods on a Wave-T18B impl after substituting type targets, assocs, and effects. */
// local
function xaeT18bFillDefaults(ms: unknown, tname: string, key: string, submap: unknown, esub: unknown, tpset: unknown, effset: unknown, genv: unknown, tbl: unknown): unknown {
  if ((!pairp(ms))) {
    return [tbl, genv];
  } else {
    const rec = head(ms);
    const mnm = al_at(rec, 0n);
    if (((!((tbl.get(stringToSymbol(mnm)) ?? null) === null)) ||
      (al_len(rec) < 8n) ||
      (!(vecp(al_at(rec, 7n)))))) {
      return xaeT18bFillDefaults(tail(ms), tname, key, submap, esub, tpset, effset, genv, tbl);
    } else {
      const dvec = al_at(rec, 7n);
      const paramsRaw = xaeT18bSubstEffType(xaeT15SubstMany(al_at(rec, 1n), submap), esub);
      const retRaw = xaeT18bSubstEffType(xaeT15SubstMany(al_at(rec, 2n), submap), esub);
      const smap = xaeGenvStructs(genv);
      const pinfo = xaeParseParamsWithReqs(paramsRaw, "impl", smap, tpset, effset);
      const clo = xaeMakeCloTr(
        al_at(pinfo, 0n),
        al_at(dvec, 1n),
        null,
        genv,
        (tname + ":" + key + ":" + mnm),
        al_at(pinfo, 1n),
        null,
        null,
        xaeOptPts(xaeParamsPtypes(paramsRaw, tpset, smap)),
        xaeRetMarker(retRaw, tpset, smap),
        -1n
      );
      const ng = xaeEnvDefineGlobal(
        stringToSymbol(xaeXatImplName(tname, key, mnm)),
        clo,
        xaeEnvDefineGlobal(xaeImplFnSym(tname, key, mnm), clo, genv)
      );
      return xaeT18bFillDefaults(tail(ms), tname, key, submap, esub, tpset, effset, ng, mapPut(tbl, stringToSymbol(mnm), true));
    }
  }
}

/** Evaluates a Wave-T18B concrete or parameterized `(impl ...)` with effect arguments and/or `:where`. */
export function xaeT18bEvalImpl(args: unknown, genv: unknown): unknown {
  const smap = xaeGenvStructs(genv);
  const isp = (
    al_truthy(xaeT15ImplParFormP(args))
      ? al_bool((!(al_truthy(xaeImplPlainHdrP(head(args), smap)))))
      : null
  );
  const hdr = (al_truthy(isp) ? head(tail(args)) : head(args));
  const items = (al_truthy(isp) ? tail(tail(args)) : tail(args));
  if ((!(pairp(hdr) && al_truthy(xaeCaseProperP(hdr)) && symbolp(head(hdr)) && (!(head(hdr) === null))))) {
    return xaeRaise("Impl error: expected (impl (Trait Type ...) ...)");
  } else {
    const tname = stringDowncase(al_str(head(hdr)));
    const trec = xaeLookupTrait(tname, smap);
    if ((trec === null)) {
      return xaeRaise(("Impl error: unknown trait " + tname));
    } else {
      const [targets, eargs, bad] = xaeT18bSplitEffArgs(tail(hdr));
      const tps = xaeT15TrecTps(trec);
      const eps = xaeT18bTraitEps(tname, smap);
      const wantT = xaeProperListLenLoop(tps, 0n);
      const gotT = xaeProperListLenLoop(targets, 0n);
      const wantE = xaeProperListLenLoop(eps, 0n);
      const gotE = xaeProperListLenLoop(eargs, 0n);
      if (al_truthy(bad)) {
        return xaeRaise(("Impl error: malformed impl header for trait " + tname));
      } else if ((!(wantT === gotT))) {
        return xaeRaise(("Type error: trait " + tname + " expects " + al_str(wantT) + " type arguments, got " + al_str(gotT)));
      } else if ((gotE > wantE)) {
        return xaeRaise(("Impl error: trait " + tname + " expects at most " + al_str(wantE) + " effect arguments, got " + al_str(gotE)));
      } else if (al_truthy(isp)) {
        return xaeT18bEvalImplPar(head(args), targets, xaeT18bPadEffs(eargs, wantE), items, trec, tname, eps, smap, genv);
      } else {
        return xaeT18bEvalImplConc(targets, xaeT18bPadEffs(eargs, wantE), items, trec, tname, eps, smap, genv);
      }
    }
  }
}

/** Checks concrete impl effect arguments for forbidden effect variables before normalizing. */
// local
function xaeT18bChkConcEffs(eargs: unknown, tname: string, key: string): boolean {
  if ((!pairp(eargs))) {
    return true;
  } else {
    const fv = xaeT18bFirstEffVar(head(eargs));
    if ((!(fv === null))) {
      return xaeRaise(("Impl error: concrete impl of trait " + tname + " for " + key + " cannot use effect variable " + fv));
    } else {
      return xaeT18bChkConcEffs(tail(eargs), tname, key);
    }
  }
}

/** Evaluates a concrete Wave-T18B impl `(impl (Trait T1 ... [E1 ...]) ...)`. */
// local
function xaeT18bEvalImplConc(targets: unknown, eargs: unknown, items: unknown, trec: unknown, tname: string, eps: unknown, smap: unknown, genv: unknown): unknown {
  const tys = xaeT15ChkConcTargets(targets, tname, smap, null);
  const key = xaeT15TupleKey(tys);
  const _ce = xaeT18bChkConcEffs(eargs, tname, key);
  const pats = xaeT15ConcPats(tys, null);
  const _ov = xaeT15ChkOverlap(pats, key, tname, smap);
  const _dp = (
    (xaeLookupImpl(tname, key, smap) === null)
      ? true
      : xaeRaise(("Impl error: duplicate impl of trait " + tname + " for " + key))
  );
  const esub = xaeT18bBuildEsub(eps, eargs, new Map());
  const neffs = xaeT18bNormEffList(eargs, null);
  const [abs_2, dfs] = xaeT15SplitTraitItems(items, null, null);
  const abinds = xaeT15ParseImplAssocs(abs_2, trec, tname, key, new Map(), smap, new Map());
  const submap = xaeT15BuildSubmap(xaeT15TrecTps(trec), targets, abinds, new Map());
  const [tbl1, g1] = xaeT18bInstallImplDefs(dfs, trec, tname, key, new Map(), new Map(), esub, abinds, genv, new Map());
  const [tbl2, g2] = xaeT18bFillDefaults(al_at(trec, 2n), tname, key, submap, esub, new Map(), new Map(), g1, tbl1);
  const _cm = xaeImplChkComplete(al_at(trec, 2n), tbl2, tname, key);
  const sm0 = xaeGenvStructs(g2);
  const oldPs = al_map_get_or(sm0, stringToSymbol(("__impl_pats:" + tname)), null);
  const ent = [key, pats, null, abinds, targets];
  const pend = [tname, key, targets, new Map(), null, abinds, trec];
  const sm1 = mapPut(mapPut(mapPut(mapPut(mapPut(sm0, xaeImplKey(tname, key), tbl2), stringToSymbol(("__impl_pats:" + tname)), cons(ent, oldPs)), stringToSymbol(("__impl_at:" + tname + ":" + key)), abinds), stringToSymbol(("__impl_eff:" + tname + ":" + key)), [sym("conc"), neffs]), sym("__xat_t15_pending"), cons(pend, al_map_get_or(sm0, sym("__xat_t15_pending"), null)));
  return [stringToSymbol((tname + ":" + key)), xaeGenvWithStructs(g2, sm1)];
}

/** Evaluates a parameterized Wave-T18B impl `(impl (iparam ... [:where ...]) (Trait P ... [E ...]) ...)`. */
// local
function xaeT18bEvalImplPar(tpdecls: unknown, targets: unknown, eargs: unknown, items: unknown, trec: unknown, tname: string, traitEps: unknown, smap: unknown, genv: unknown): unknown {
  const _sh = xaeT18bChkShorthandList(tpdecls, ("impl " + tname), smap);
  const [tps, eps, cns, wcons] = xaeParseFnTparamsLoop(tpdecls, ("impl " + tname), new Map(), null, null, null);
  if ((tps === null)) {
    return xaeRaise(("Impl error: parameterized impl of trait " + tname + " declares no type parameters"));
  } else {
    const tpset = xaeTparamSet(tps, new Map());
    const effset = xaeTparamSet(eps, new Map());
    const cns2 = xaeT15MergeUnaryWcons(wcons, tpset, cns);
    const _wc = xaeT18bValidateWhereCons(wcons, ("impl " + tname), tpset, effset, smap);
    const _dt = xaeT18bChkImplDet(eps, wcons, tname);
    const _ea = xaeT18bChkEffArgList(eargs, effset, ("impl " + tname));
    const [pats, _seen] = xaeT15ParsePatTuple(targets, tpset, tname, smap, new Map(), null, null);
    const key = xaeT15PatKey(pats, null);
    const _ov = xaeT15ChkOverlap(pats, key, tname, smap);
    const _dp = (
      (xaeLookupImpl(tname, key, smap) === null)
        ? true
        : xaeRaise(("Impl error: duplicate impl of trait " + tname + " for " + key))
    );
    const _cv = xaeImplParChkCons(cns2, tname, key, smap);
    const esub = xaeT18bBuildEsub(traitEps, eargs, new Map());
    const [abs_2, dfs] = xaeT15SplitTraitItems(items, null, null);
    const abinds = xaeT15ParseImplAssocs(abs_2, trec, tname, key, tpset, smap, new Map());
    const submap = xaeT15BuildSubmap(xaeT15TrecTps(trec), targets, abinds, new Map());
    const [tbl1, g1] = xaeT18bInstallImplDefs(dfs, trec, tname, key, tpset, effset, esub, abinds, genv, new Map());
    const [tbl2, g2] = xaeT18bFillDefaults(al_at(trec, 2n), tname, key, submap, esub, tpset, effset, g1, tbl1);
    const _cm = xaeImplChkComplete(al_at(trec, 2n), tbl2, tname, key);
    const sm0 = xaeGenvStructs(g2);
    const oldPs = al_map_get_or(sm0, stringToSymbol(("__impl_pats:" + tname)), null);
    const ent = [key, pats, cns2, abinds, targets];
    const pend = [tname, key, targets, tpset, cns2, abinds, trec];
    const sm1 = mapPut(mapPut(mapPut(mapPut(mapPut(sm0, xaeImplKey(tname, key), tbl2), stringToSymbol(("__impl_pats:" + tname)), cons(ent, oldPs)), stringToSymbol(("__impl_at:" + tname + ":" + key)), abinds), stringToSymbol(("__impl_eff:" + tname + ":" + key)), [sym("par"), tps, eps, wcons, eargs, pats]), sym("__xat_t15_pending"), cons(pend, al_map_get_or(sm0, sym("__xat_t15_pending"), null)));
    return [stringToSymbol((tname + ":" + key)), xaeGenvWithStructs(g2, sm1)];
  }
}

/** Rejects `!dyn` anywhere inside a `dyn` effect argument with the Section 4.2 diagnostic. */
// local
function xaeT18bChkNoDynEff(e: unknown, tname: string): boolean {
  if ((e === null)) {
    return true;
  } else if (symbolp(e)) {
    if (al_equal(stringDowncase(al_str(e)), "!dyn")) {
      return xaeRaise(("Type error: !dyn is not an effect argument of (dyn " + tname + ")"));
    } else {
      return true;
    }
  } else if (pairp(e)) {
    xaeT18bChkNoDynEff(head(e), tname);
    return xaeT18bChkNoDynEff(tail(e), tname);
  } else {
    return true;
  }
}

/** Parses `(= (Assoc) T)` inside a `dyn` spec into `(anm . T)`, or raises a malformed dyn diagnostic. */
// local
function xaeT18bParseDynAssoc(x: unknown, tname: string): unknown {
  if ((pairp(x) &&
    al_truthy(xaeCaseProperP(x)) &&
    (xaeProperListLenLoop(x, 0n) === 3n) &&
    symbolp(head(x)) &&
    (!(head(x) === null)) &&
    al_equal(stringDowncase(al_str(head(x))), "=") &&
    pairp(head(tail(x))) &&
    al_truthy(xaeCaseProperP(head(tail(x)))) &&
    (xaeProperListLenLoop(head(tail(x)), 0n) === 1n) &&
    symbolp(head(head(tail(x)))) &&
    (!(head(head(tail(x))) === null)))) {
    return cons(stringDowncase(al_str(head(head(tail(x))))), nth(2n, x));
  } else {
    return xaeRaise(("Type error: malformed dyn binding " + xaeFormatSexp(x) + " in (dyn " + tname + ")"));
  }
}

/** Walks `(cdr spec)` of `(Trait E ... (= (Assoc) T) ...)` into `(values eff-args assoc-binds)`. */
// local
function xaeT18bParseDynItems(xs: unknown, tname: string, eacc: unknown, aacc: unknown, seen: unknown, inAssoc: boolean): unknown {
  if ((!pairp(xs))) {
    return [reverse(eacc), reverse(aacc)];
  } else {
    const x = head(xs);
    if (((!al_truthy(inAssoc)) && al_truthy(xaeT18bEffArgP(x)))) {
      xaeT18bChkNoDynEff(x, tname);
      return xaeT18bParseDynItems(tail(xs), tname, cons(x, eacc), aacc, seen, null);
    } else if ((pairp(x) &&
      symbolp(head(x)) &&
      (!(head(x) === null)) &&
      al_equal(stringDowncase(al_str(head(x))), "="))) {
      const ab = xaeT18bParseDynAssoc(x, tname);
      if (seen.has(head(ab))) {
        return xaeRaise(("Type error: duplicate associated type binding " + head(ab) + " in (dyn " + tname + ")"));
      } else {
        return xaeT18bParseDynItems(tail(xs), tname, eacc, cons(ab, aacc), mapPut(seen, head(ab), true), true);
      }
    } else {
      return xaeRaise(("Type error: malformed dyn type (dyn (" + tname + " ...))"));
    }
  }
}

/** Parses a `dyn-spec` (`Trait` or `(Trait E ... (= (Assoc) T) ...)`) into `#(tname eff-args assoc-binds)`. */
export function xaeT18bParseDynSpec(spec: unknown): unknown {
  if ((symbolp(spec) && (!(spec === null)))) {
    return [stringDowncase(al_str(spec)), null, null];
  } else if ((pairp(spec) &&
    al_truthy(xaeCaseProperP(spec)) &&
    symbolp(head(spec)) &&
    (!(head(spec) === null)))) {
    const tname = stringDowncase(al_str(head(spec)));
    const [eargs, abinds] = xaeT18bParseDynItems(tail(spec), tname, null, null, new Map(), null);
    return [tname, eargs, abinds];
  } else {
    return xaeRaise(("Type error: malformed dyn type (dyn " + xaeFormatSexp(spec) + ")"));
  }
}

/** Non-throwing version of `xae-t18b-parse-dyn-spec` for predicate and variance walkers; returns nil if malformed. */
export function xaeT18bTryParseDynSpec(spec: unknown): unknown {
  if ((symbolp(spec) && (!(spec === null)))) {
    return [stringDowncase(al_str(spec)), null, null];
  } else if ((pairp(spec) &&
    al_truthy(xaeCaseProperP(spec)) &&
    symbolp(head(spec)) &&
    (!(head(spec) === null)))) {
    return xaeT18bTryDynItems(tail(spec), stringDowncase(al_str(head(spec))), null, null, null);
  } else {
    return null;
  }
}

/** Non-throwing parser for `dyn-spec` trailing items. */
// local
function xaeT18bTryDynItems(xs: unknown, tname: string, eacc: unknown, aacc: unknown, inAssoc: boolean): unknown {
  if ((!pairp(xs))) {
    return [tname, reverse(eacc), reverse(aacc)];
  } else {
    const x = head(xs);
    if (((!al_truthy(inAssoc)) && al_truthy(xaeT18bEffArgP(x)))) {
      return xaeT18bTryDynItems(tail(xs), tname, cons(x, eacc), aacc, null);
    } else if ((pairp(x) &&
      al_truthy(xaeCaseProperP(x)) &&
      (xaeProperListLenLoop(x, 0n) === 3n) &&
      symbolp(head(x)) &&
      (!(head(x) === null)) &&
      al_equal(stringDowncase(al_str(head(x))), "=") &&
      pairp(head(tail(x))) &&
      al_truthy(xaeCaseProperP(head(tail(x)))) &&
      (xaeProperListLenLoop(head(tail(x)), 0n) === 1n) &&
      symbolp(head(head(tail(x)))) &&
      (!(head(head(tail(x))) === null)))) {
      return xaeT18bTryDynItems(tail(xs), tname, eacc, cons(cons(stringDowncase(al_str(head(head(tail(x))))), nth(2n, x)), aacc), true);
    } else {
      return null;
    }
  }
}

/** Validates bangs inside `(dyn ...)` for `xae-validate-type-expr-bangs-in`. */
export function xaeT18bValidateDynBangs(texpr: unknown, args: unknown): boolean {
  if ((!(pairp(args) && (tail(args) === null)))) {
    return xaeRaise("Type error: dyn expects 1 type argument");
  } else {
    const sp = xaeT18bParseDynSpec(head(args));
    return xaeT18bValidateDynAbindsBangs(al_at(sp, 2n));
  }
}

/** Validates bangs on every bound associated type `T` of a `dyn` spec (disallowing `!` inside). */
// local
function xaeT18bValidateDynAbindsBangs(abinds: unknown): boolean {
  if ((!pairp(abinds))) {
    return true;
  } else {
    xaeValidateTypeExprBangsIn(tail(head(abinds)), null, null);
    return xaeT18bValidateDynAbindsBangs(tail(abinds));
  }
}

/** True when any bound associated type in `(dyn ...)` carries a `!` uniqueness annotation. */
export function xaeT18bDynHasUniqueP(texpr: unknown): boolean {
  if ((!(pairp(tail(texpr)) && (tail(tail(texpr)) === null)))) {
    return null;
  } else {
    const sp = xaeT18bTryParseDynSpec(head(tail(texpr)));
    if ((sp === null)) {
      return null;
    } else {
      return xaeT18bAbindsHaveUniqueP(al_at(sp, 2n));
    }
  }
}

/** Walks bound associated types checking `xae-type-has-unique-p`. */
// local
function xaeT18bAbindsHaveUniqueP(abinds: unknown): boolean {
  if ((!pairp(abinds))) {
    return null;
  } else if (al_truthy(xaeTypeHasUniqueP(tail(head(abinds))))) {
    return true;
  } else {
    return xaeT18bAbindsHaveUniqueP(tail(abinds));
  }
}

/** Shape check for `(dyn ...)` inside `xae-type-expr-p`. */
export function xaeT18bDynTypeExprP(args: unknown, smap: unknown, tpset: unknown): boolean {
  return (
    pairp(args)
      ? (
        (tail(args) === null)
          ? (() => {
            const sp = xaeT18bTryParseDynSpec(head(args));
            return ((!(sp === null)) ? xaeT18bAbindsTypeExprP(al_at(sp, 2n), smap, tpset) : null);
          })()
          : null
      )
      : null
  );
}

/** Checks every bound associated type in `abinds` satisfies `xae-type-expr-p`. */
// local
function xaeT18bAbindsTypeExprP(abinds: unknown, smap: unknown, tpset: unknown): boolean {
  if ((!pairp(abinds))) {
    return true;
  } else if (al_truthy(xaeTypeExprP(tail(head(abinds)), smap, tpset))) {
    return xaeT18bAbindsTypeExprP(tail(abinds), smap, tpset);
  } else {
    return null;
  }
}

/** Collects alias references inside bound associated types of `(dyn ...)`. */
export function xaeT18bAliasRefsDyn(texpr: unknown, tpset: unknown, smap: unknown, acc: unknown): unknown {
  if ((!(pairp(tail(texpr)) && (tail(tail(texpr)) === null)))) {
    return acc;
  } else {
    const sp = xaeT18bTryParseDynSpec(head(tail(texpr)));
    if ((sp === null)) {
      return acc;
    } else {
      return xaeT18bAliasRefsAbinds(al_at(sp, 2n), tpset, smap, acc);
    }
  }
}

/** Accumulates alias references across `abinds`. */
// local
function xaeT18bAliasRefsAbinds(abinds: unknown, tpset: unknown, smap: unknown, acc: unknown): unknown {
  if ((!pairp(abinds))) {
    return acc;
  } else {
    return xaeT18bAliasRefsAbinds(tail(abinds), tpset, smap, xaeAliasRefsLoop(tail(head(abinds)), tpset, smap, acc));
  }
}

/** Expands type aliases and effect-parameter substitutions inside `(dyn ...)` for `xae-expand-type-in`. */
export function xaeT18bExpandDynIn(texpr: unknown, smap: unknown, tpset: unknown, submap: unknown, visiting: unknown, budget: bigint): unknown {
  const args = tail(texpr);
  if ((!(pairp(args) && (tail(args) === null)))) {
    return [texpr, 1n, budget];
  } else {
    const spec = head(args);
    if (symbolp(spec)) {
      return [texpr, 1n, budget];
    } else if ((!(pairp(spec) && al_truthy(xaeCaseProperP(spec)) && symbolp(head(spec))))) {
      return [texpr, 1n, budget];
    } else {
      const [nitems, sz, b1] = xaeT18bExpandDynItems(tail(spec), smap, tpset, submap, visiting, budget, null, 1n);
      return [[head(texpr), cons(head(spec), nitems)], al_wrap((1n + sz)), b1];
    }
  }
}

/** Expands effect arguments and `(= (A) T)` entries inside a `dyn` spec. */
// local
function xaeT18bExpandDynItems(xs: unknown, smap: unknown, tpset: unknown, submap: unknown, visiting: unknown, budget: bigint, acc: unknown, sz: bigint): unknown {
  if ((!pairp(xs))) {
    return [reverse(acc), sz, budget];
  } else {
    const x = head(xs);
    if (al_truthy(xaeT18bEffArgP(x))) {
      const se0 = (symbolp(x) ? xaeSubstEff(x, submap) : xaeSubstEffElems(x, submap, null));
      const se = ((se0 === null) ? sym("!pure") : se0);
      return xaeT18bExpandDynItems(tail(xs), smap, tpset, submap, visiting, budget, cons(se, acc), al_wrap((sz + 1n)));
    } else if ((pairp(x) &&
      (xaeProperListLenLoop(x, 0n) === 3n) &&
      symbolp(head(x)) &&
      al_equal(stringDowncase(al_str(head(x))), "="))) {
      const [et, esz, b1] = xaeExpandTypeIn(nth(2n, x), smap, tpset, submap, visiting, budget);
      return xaeT18bExpandDynItems(tail(xs), smap, tpset, submap, visiting, b1, cons([head(x), head(tail(x)), et], acc), al_wrap((sz + esz)));
    } else {
      return xaeT18bExpandDynItems(tail(xs), smap, tpset, submap, visiting, budget, cons(x, acc), al_wrap((sz + 1n)));
    }
  }
}

/** Module-flattens a `dyn-spec` (`Trait` or `(Trait E ... (= (Assoc) T) ...)`). */
export function xaeT18bModRwDynSpec(spec: unknown, tpset: unknown, env: unknown): unknown {
  if ((symbolp(spec) && (!(spec === null)))) {
    return xaeModRwSym(spec, new Map(), null, env);
  } else if ((pairp(spec) &&
    al_truthy(xaeCaseProperP(spec)) &&
    symbolp(head(spec)) &&
    (!(head(spec) === null)))) {
    return cons(
      xaeModRwSym(head(spec), new Map(), null, env),
      xaeT18bModRwDynItems(tail(spec), tpset, env, null)
    );
  } else {
    return spec;
  }
}

/** Module-flattens the effect and associated-type binding items of a `dyn-spec`. */
// local
function xaeT18bModRwDynItems(xs: unknown, tpset: unknown, env: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return reverse(acc);
  } else {
    const x = head(xs);
    return xaeT18bModRwDynItems(tail(xs), tpset, env, cons(
      (
        (pairp(x) &&
          (xaeProperListLenLoop(x, 0n) === 3n) &&
          symbolp(head(x)) &&
          al_equal(stringDowncase(al_str(head(x))), "=") &&
          pairp(head(tail(x))) &&
          symbolp(head(head(tail(x)))))
          ? [
            head(x),
            [xaeModRwSym(head(head(tail(x))), new Map(), null, env)],
            xaeModRwType(nth(2n, x), tpset, env)
          ]
          : x
      ),
      acc
    ));
  }
}

/** Module-flattens a `(dyn ...)` type expression. */
export function xaeT18bModRwDynType(texpr: unknown, tpset: unknown, env: unknown): unknown {
  if ((pairp(tail(texpr)) && (tail(tail(texpr)) === null))) {
    return [head(texpr), xaeT18bModRwDynSpec(head(tail(texpr)), tpset, env)];
  } else {
    return texpr;
  }
}

/** Module-flattens a `(pack-dyn spec expr)` expression. */
export function xaeT18bModRwPackDyn(hd: unknown, args: unknown, lex: unknown, env: unknown): unknown {
  if ((pairp(args) && pairp(tail(args)) && (tail(tail(args)) === null))) {
    return [
      hd,
      xaeT18bModRwDynSpec(head(args), xaeModEnvTpset(env), env),
      xaeModRwExpr(head(tail(args)), lex, env)
    ];
  } else {
    return cons(hd, xaeModRwExprs(args, lex, env));
  }
}

/** True when `texpr` mentions type parameter `tp` outside direct `(Assoc tp)` associated-type projections. */
// local
function xaeT18bMentionsSelfP(texpr: unknown, tp: string, smap: unknown): boolean {
  if ((symbolp(texpr) && (!(texpr === null)))) {
    return al_equal(stringDowncase(al_str(texpr)), tp);
  } else if ((al_truthy(xaeT12QuoteTypeP(texpr)) || al_truthy(xaeSymBangP(texpr)))) {
    return null;
  } else if ((pairp(texpr) && symbolp(head(texpr)) && (!(head(texpr) === null)))) {
    const hs = stringDowncase(al_str(head(texpr)));
    if (((!(xaeT15LookupAssoc(hs, smap) === null)) &&
      pairp(tail(texpr)) &&
      (tail(tail(texpr)) === null) &&
      symbolp(head(tail(texpr))) &&
      (!(head(tail(texpr)) === null)) &&
      al_equal(stringDowncase(al_str(head(tail(texpr)))), tp))) {
      return null;
    } else if (al_truthy(xaeT15RecordHeadP(hs))) {
      return xaeT18bRecMentionsSelfP(tail(texpr), tp, smap);
    } else if ((al_equal(hs, "fn") || al_equal(hs, "function"))) {
      return al_or(
        (pairp(tail(texpr)) ? xaeT18bListMentionsSelfP(head(tail(texpr)), tp, smap) : null),
        () => (
          pairp(tail(texpr))
            ? (pairp(tail(tail(texpr))) ? xaeT18bMentionsSelfP(nth(2n, texpr), tp, smap) : null)
            : null
        )
      );
    } else {
      return xaeT18bListMentionsSelfP(tail(texpr), tp, smap);
    }
  } else if (pairp(texpr)) {
    return al_or(
      xaeT18bMentionsSelfP(head(texpr), tp, smap),
      () => xaeT18bMentionsSelfP(tail(texpr), tp, smap)
    );
  } else {
    return null;
  }
}

/** Checks whether any field type in a raw `(record ...)` body mentions `tp`. */
// local
function xaeT18bRecMentionsSelfP(xs: unknown, tp: string, smap: unknown): boolean {
  if ((!pairp(xs))) {
    return null;
  } else {
    const f = head(xs);
    const ft = ((pairp(f) && (xaeProperListLenLoop(f, 0n) === 2n)) ? head(tail(f)) : ((pairp(f) && (xaeProperListLenLoop(f, 0n) === 3n)) ? nth(2n, f) : null));
    if (((!(ft === null)) && al_truthy(xaeT18bMentionsSelfP(ft, tp, smap)))) {
      return true;
    } else {
      return xaeT18bRecMentionsSelfP(tail(xs), tp, smap);
    }
  }
}

/** Checks whether any element in `xs` mentions `tp` outside direct associated-type projections. */
// local
function xaeT18bListMentionsSelfP(xs: unknown, tp: string, smap: unknown): boolean {
  if ((!pairp(xs))) {
    return null;
  } else if (al_truthy(xaeT18bMentionsSelfP(head(xs), tp, smap))) {
    return true;
  } else {
    return xaeT18bListMentionsSelfP(tail(xs), tp, smap);
  }
}

/** Returns nil when trait `tname` is object safe, or the exact Section 4.2 reason string when it is not. */
// local
function xaeT18bObjSafeReason(tname: string, smap: unknown, seen: unknown): unknown {
  const trec = xaeLookupTrait(tname, smap);
  if ((trec === null)) {
    return null;
  } else if (seen.has(tname)) {
    return null;
  } else {
    const own = xaeT18bOwnSafeReason(trec, smap);
    if ((!(own === null))) {
      return own;
    } else {
      return xaeT18bSupersObjSafeReason(al_at(trec, 3n), smap, mapPut(seen, tname, true));
    }
  }
}

/**
 * Rules O1 to O3 for one trait record alone (one type parameter, every method dispatching on Self and mentioning it
 * nowhere else), or nil when it passes them.
 */
// local
function xaeT18bOwnSafeReason(trec: unknown, smap: unknown): unknown {
  const tps = xaeT15TrecTps(trec);
  const ntps = xaeProperListLenLoop(tps, 0n);
  if ((!(ntps === 1n))) {
    return ("it has " + al_str(ntps) + " type parameters (dyn needs exactly one)");
  } else {
    return xaeT18bMethodsObjSafeReason(al_at(trec, 2n), head(tps), smap);
  }
}

/** Checks rules O2 and O3 across every method of a 1-parameter trait, returning the first failure reason or nil. */
// local
function xaeT18bMethodsObjSafeReason(ms: unknown, tp: string, smap: unknown): unknown {
  if ((!pairp(ms))) {
    return null;
  } else {
    const m = head(ms);
    const mnm = al_at(m, 0n);
    const ps = al_at(m, 1n);
    const ret = al_at(m, 2n);
    const p0ok = (
      pairp(ps) &&
      (
        pairp(head(ps)) &&
        (
          pairp(tail(head(ps))) &&
          (
            symbolp(head(tail(head(ps)))) &&
            (
              al_bool((!(head(tail(head(ps))) === null))) &&
              al_equal(stringDowncase(al_str(head(tail(head(ps))))), tp)
            )
          )
        )
      )
    );
    const restPtys = (pairp(ps) ? xaeT15ParamTys(tail(ps), null) : null);
    if ((!al_truthy(p0ok))) {
      return ("method " + mnm + " does not take Self as its first parameter");
    } else if ((al_truthy(xaeT18bListMentionsSelfP(restPtys, tp, smap)) ||
      al_truthy(xaeT18bMentionsSelfP(ret, tp, smap)))) {
      return ("method " + mnm + " mentions Self outside its receiver");
    } else {
      return xaeT18bMethodsObjSafeReason(tail(ms), tp, smap);
    }
  }
}

/**
 * Checks rule O4 as the compiler does (`xa-trdyn-chk-supers`): every transitive supertrait, breadth-first with first-visit
 * de-duplication, must take no effect parameters and pass O1 to O3 itself; the reason names the first one that fails.
 */
// local
function xaeT18bSupersObjSafeReason(sups: unknown, smap: unknown, seen: unknown): unknown {
  if ((!pairp(sups))) {
    return null;
  } else {
    const s = head(sups);
    const trec = xaeLookupTrait(s, smap);
    if (seen.has(s)) {
      return xaeT18bSupersObjSafeReason(tail(sups), smap, seen);
    } else if ((pairp(xaeT18bTraitEps(s, smap)) ||
      (al_truthy(trec) && (!(xaeT18bOwnSafeReason(trec, smap) === null))))) {
      return ("supertrait " + s + " is not object safe");
    } else {
      return xaeT18bSupersObjSafeReason(append(tail(sups), ((trec === null) ? null : al_at(trec, 3n))), smap, mapPut(seen, s, true));
    }
  }
}

/** Enforces Section 4.2 object safety (O1-O4) on trait `tname`, raising the exact Trait error on failure. */
export function xaeT18bChkObjectSafe(tname: string, smap: unknown): boolean {
  const trec = xaeLookupTrait(tname, smap);
  if ((trec === null)) {
    return xaeRaise(("Type error: unknown trait " + tname + " in a dyn type"));
  } else {
    const reason = xaeT18bObjSafeReason(tname, smap, new Map());
    if ((reason === null)) {
      return true;
    } else {
      return xaeRaise(("Trait error: trait " + tname + " is not object safe: " + reason));
    }
  }
}

/** Returns canonical DFS pre-order trait list with first-visit deduplication starting from `tname`. */
// local
function xaeT18bDfsTraits(tname: string, smap: unknown): unknown {
  const [ord, _vis] = xaeT18bDfsVisit(tname, smap, new Map(), null);
  return reverse(ord);
}

/** Recursive DFS pre-order visitor collecting trait names in `acc` (reversed) with visited set `vis`. */
// local
function xaeT18bDfsVisit(tname: string, smap: unknown, vis: unknown, acc: unknown): unknown {
  if (vis.has(tname)) {
    return [acc, vis];
  } else {
    const trec = xaeLookupTrait(tname, smap);
    if ((trec === null)) {
      return [acc, vis];
    } else {
      return xaeT18bDfsVisitList(al_at(trec, 3n), smap, mapPut(vis, tname, true), cons(tname, acc));
    }
  }
}

/** Visits each supertrait in `:super` declaration order, threading `vis` and `acc`. */
// local
function xaeT18bDfsVisitList(sups: unknown, smap: unknown, vis: unknown, acc: unknown): unknown {
  if ((!pairp(sups))) {
    return [acc, vis];
  } else {
    const [a1, v1] = xaeT18bDfsVisit(head(sups), smap, vis, acc);
    return xaeT18bDfsVisitList(tail(sups), smap, v1, a1);
  }
}

/** Returns canonical DFS pre-order vtable method slots `#(owner-tr mname arity)` for `(dyn tname)`. */
export function xaeT18bDynSlots(tname: string, smap: unknown): unknown {
  return xaeT18bCollectSlots(xaeT18bDfsTraits(tname, smap), smap, null);
}

/** Appends each trait's methods in declaration order across canonical trait list `trs`. */
// local
function xaeT18bCollectSlots(trs: unknown, smap: unknown, acc: unknown): unknown {
  if ((!pairp(trs))) {
    return reverse(acc);
  } else {
    const trec = xaeLookupTrait(head(trs), smap);
    return xaeT18bCollectSlots(tail(trs), smap, ((trec === null) ? acc : xaeT18bAppendMslots(head(trs), al_at(trec, 2n), acc)));
  }
}

/** Prepends `#(owner-tr mname arity)` for each method record in `ms` onto `acc`. */
// local
function xaeT18bAppendMslots(tr: string, ms: unknown, acc: unknown): unknown {
  if ((!pairp(ms))) {
    return acc;
  } else {
    const m = head(ms);
    return xaeT18bAppendMslots(tr, tail(ms), cons([tr, al_at(m, 0n), al_at(m, 5n)], acc));
  }
}

/** Finds the 0-based vtable slot index of method `(want-tr, mname)` in `(dyn dyn-tr)`, or -1 if absent. */
export function xaeT18bDynMethodSlot(dynTr: string, wantTr: string, mname: string, smap: unknown): bigint {
  return xaeT18bFindSlot(xaeT18bDynSlots(dynTr, smap), wantTr, mname, 0n);
}

/** Linear search over canonical vtable slots for `(want-tr, mname)`. */
// local
function xaeT18bFindSlot(slots: unknown, wantTr: string, mname: string, idx: bigint): bigint {
  if ((!pairp(slots))) {
    return -1n;
  } else {
    const s = head(slots);
    if ((al_equal(al_at(s, 0n), wantTr) && al_equal(al_at(s, 1n), mname))) {
      return idx;
    } else {
      return xaeT18bFindSlot(tail(slots), wantTr, mname, al_wrap((idx + 1n)));
    }
  }
}

/** Collects map `anm -> owner-tr` of all associated types declared by `tname` and its transitive supertraits. */
// local
function xaeT18bAllDynAssocs(tname: string, smap: unknown): unknown {
  return xaeT18bAllAssocsLoop(xaeT18bDfsTraits(tname, smap), smap, new Map());
}

/** Inserts each trait's associated types into `acc`. */
// local
function xaeT18bAllAssocsLoop(trs: unknown, smap: unknown, acc: unknown): unknown {
  if ((!pairp(trs))) {
    return acc;
  } else {
    const trec = xaeLookupTrait(head(trs), smap);
    return xaeT18bAllAssocsLoop(tail(trs), smap, ((trec === null) ? acc : xaeT18bPutAssocs(xaeT15TrecAssocs(trec), head(trs), acc)));
  }
}

/** Records each associated type vector `#(anm bounds)` under `anm -> owner-tr`. */
// local
function xaeT18bPutAssocs(as: unknown, tr: string, acc: unknown): unknown {
  if ((!pairp(as))) {
    return acc;
  } else {
    return xaeT18bPutAssocs(tail(as), tr, mapPut(acc, al_at(head(as), 0n), tr));
  }
}

/** Builds lowercase lookup map from `((anm . T) ...)` assoc bindings. */
// local
function xaeT18bAbindMap(abinds: unknown, acc: unknown): unknown {
  if ((!pairp(abinds))) {
    return acc;
  } else {
    return xaeT18bAbindMap(tail(abinds), mapPut(acc, head(head(abinds)), tail(head(abinds))));
  }
}

/** Checks that every associated type in `abinds` belongs to `amap` and every used associated type is bound. */
export function xaeT18bChkDynAssocs(tname: string, abinds: unknown, smap: unknown): boolean {
  const amap = xaeT18bAllDynAssocs(tname, smap);
  const bmap = xaeT18bAbindMap(abinds, new Map());
  xaeT18bChkAbindsKnown(abinds, amap, tname);
  return xaeT18bChkDynAssocsTrs(xaeT18bDfsTraits(tname, smap), tname, amap, bmap, smap);
}

/** Rejects any `(= (Assoc) T)` binding in `(dyn tname)` whose `Assoc` is not declared by `tname` or a supertrait. */
// local
function xaeT18bChkAbindsKnown(abinds: unknown, amap: unknown, tname: string): boolean {
  if ((!pairp(abinds))) {
    return true;
  } else if ((!amap.has(head(head(abinds))))) {
    return xaeRaise(("Type error: trait " + tname + " has no associated type " + head(head(abinds))));
  } else {
    return xaeT18bChkAbindsKnown(tail(abinds), amap, tname);
  }
}

/** Checks every method across `trs` binds every associated type it mentions in `bmap`. */
// local
function xaeT18bChkDynAssocsTrs(trs: unknown, root: string, amap: unknown, bmap: unknown, smap: unknown): boolean {
  if ((!pairp(trs))) {
    return true;
  } else {
    const trec = xaeLookupTrait(head(trs), smap);
    if ((trec === null)) {
      true;
    } else {
      xaeT18bChkDynAssocsMs(al_at(trec, 2n), root, amap, bmap);
    }
    return xaeT18bChkDynAssocsTrs(tail(trs), root, amap, bmap, smap);
  }
}

/** Checks every method record in `ms` for unbound associated types referenced in params or return type. */
// local
function xaeT18bChkDynAssocsMs(ms: unknown, root: string, amap: unknown, bmap: unknown): boolean {
  if ((!pairp(ms))) {
    return true;
  } else {
    const m = head(ms);
    const mnm = al_at(m, 0n);
    const u1 = xaeT18bFirstUnboundAssoc(xaeT15ParamTys(al_at(m, 1n), null), amap, bmap);
    const u2 = ((u1 === null) ? xaeT18bFirstUnboundAssoc(al_at(m, 2n), amap, bmap) : u1);
    if ((!(u2 === null))) {
      return xaeRaise(("Type error: (dyn " + root + ") must bind associated type " + u2 + " used by method " + mnm + "; write (dyn (" + root + " (= (" + u2 + ") T)))"));
    } else {
      return xaeT18bChkDynAssocsMs(tail(ms), root, amap, bmap);
    }
  }
}

/** Finds the first associated type in `amap` referenced in `x` that is absent from `bmap`. */
// local
function xaeT18bFirstUnboundAssoc(x: unknown, amap: unknown, bmap: unknown): unknown {
  if ((symbolp(x) && (!(x === null)))) {
    const low = stringDowncase(al_str(x));
    if ((amap.has(low) && (!bmap.has(low)))) {
      return low;
    } else {
      return null;
    }
  } else if (pairp(x)) {
    const h = xaeT18bFirstUnboundAssoc(head(x), amap, bmap);
    if ((!(h === null))) {
      return h;
    } else {
      return xaeT18bFirstUnboundAssoc(tail(x), amap, bmap);
    }
  } else {
    return null;
  }
}

/**
 * Validates a `(dyn ...)` type expression (syntax, `!dyn` ban, effect vars, bound types, and when traits are loaded,
 * object safety, effect arg count, and associated type bindings).
 */
export function xaeT18bValidateDynType(args: unknown, smap: unknown, tpset: unknown, effset: unknown): boolean {
  if ((!(pairp(args) && (tail(args) === null)))) {
    return xaeRaise("Type error: dyn expects 1 type argument");
  } else {
    const sp = xaeT18bParseDynSpec(head(args));
    const tname = al_at(sp, 0n);
    const eargs = al_at(sp, 1n);
    const abinds = al_at(sp, 2n);
    const _ea = xaeT18bChkEffArgList(eargs, effset, ("(dyn " + tname + ")"));
    const _ab = xaeT18bValidateAbindTys(abinds, smap, tpset, effset);
    const trec = xaeLookupTrait(tname, smap);
    if ((trec === null)) {
      return true;
    } else {
      const wantE = xaeProperListLenLoop(xaeT18bTraitEps(tname, smap), 0n);
      const gotE = xaeProperListLenLoop(eargs, 0n);
      if ((gotE > wantE)) {
        return xaeRaise(("Type error: (dyn " + tname + ") expects at most " + al_str(wantE) + " effect arguments, got " + al_str(gotE)));
      } else {
        xaeT18bChkObjectSafe(tname, smap);
        return xaeT18bChkDynAssocs(tname, abinds, smap);
      }
    }
  }
}

/** Validates each bound type `T` in `abinds` with `xae-validate-type-expr`. */
// local
function xaeT18bValidateAbindTys(abinds: unknown, smap: unknown, tpset: unknown, effset: unknown): boolean {
  if ((!pairp(abinds))) {
    return true;
  } else {
    xaeValidateTypeExpr(tail(head(abinds)), smap, tpset, effset, true, null);
    return xaeT18bValidateAbindTys(tail(abinds), smap, tpset, effset);
  }
}

/** Validates a `(pack-dyn spec expr)` expression during `xae-validate-expr-types` (a T21A.6 impl-key marker may follow). */
export function xaeT18bValidatePackDynExpr(args: unknown, smap: unknown, tpset: unknown, effset: unknown): boolean {
  if ((!(pairp(args) &&
    pairp(tail(args)) &&
    ((tail(tail(args)) === null) || (!(al_equal(xaeT21nPackOkey(args), ""))))))) {
    return xaeRaise("Type error: pack-dyn expects (pack-dyn dyn-spec expr)");
  } else {
    xaeT18bValidateDynType([head(args)], smap, tpset, effset);
    return xaeValidateExprTypes(head(tail(args)), smap, tpset, effset);
  }
}

/** Normalizes `(dyn spec)` into runtime guard descriptor `"dyn:<tname>"`. */
export function xaeT18bNormDyn(typ: unknown, smap: unknown): string {
  if ((pairp(tail(typ)) && (tail(tail(typ)) === null))) {
    const sp = xaeT18bTryParseDynSpec(head(tail(typ)));
    if ((sp === null)) {
      return "vec";
    } else {
      return ("dyn:" + al_at(sp, 0n));
    }
  } else {
    return "vec";
  }
}

/**
 * Tag text after `__struct_ dyn:` of a dyn over trait `tname`, the compiler's nominal (`xa-trdyn-nom-name`): a plain
 * name (non-empty, not `|`-led, no `|(`) as is, any other length-prefixed as `|<len>:<tname>`, so a printed dyn value
 * is identical in both engines.
 */
export function xaeT18bDynNom(tname: string): string {
  if (((al_len(tname) > 0n) && (!(al_at(tname, 0n) === 124n)) && (stringFind(tname, "|(", 0n) < 0n))) {
    return tname;
  } else {
    return ("|" + al_str(al_len(tname)) + ":" + tname);
  }
}

/** Trait name of the tag text after `__struct_ dyn:` (`xae-t18b-dyn-nom` inverted). */
export function xaeT18bDynUnnom(s: string): string {
  const c = (((al_len(s) > 2n) && (al_at(s, 0n) === 124n)) ? stringFind(s, ":", 1n) : -1n);
  const n = ((c > 1n) ? xaeParseUintLoop(s, 1n, c, 0n) : -1n);
  if (((n >= 0n) && (n <= al_wrap((al_len(s) - al_wrap((c + 1n))))))) {
    return al_sub(s, al_wrap((c + 1n)), al_wrap((c + al_wrap((1n + n)))));
  } else {
    return s;
  }
}

/**
 * Runtime guard for `"dyn:<tname>"`: plain vector of length `N + 2` with exact slot-0 tag
 * `|__struct_ dyn:<nom>|`, `<nom>` the `xae-t18b-dyn-nom` spelling of `tname`.
 */
export function xaeT18bDynOkP(pt: string, v: unknown, smap: unknown): boolean {
  const tname = al_sub(pt, 4n, al_len(pt));
  const slots = xaeT18bDynSlots(tname, smap);
  const tag = stringToSymbol(("__struct_ dyn:" + xaeT18bDynNom(tname)));
  return (
    al_truthy(xaePlainVecP(v))
      ? (
        al_bool((al_len(v) === al_wrap((xaeProperListLenLoop(slots, 0n) + 2n)))) &&
        al_eq(al_at(v, 0n), tag)
      )
      : null
  );
}

/** True when runtime value `v` is a plain vector carrying a `|__struct_ dyn:<trait>|` tag in slot 0. */
export function xaeT18bDynValP(v: unknown): boolean {
  return (
    al_truthy(xaePlainVecP(v))
      ? (
        (al_len(v) >= 2n)
          ? (
            symbolp(al_at(v, 0n))
              ? xaeStrPfxP(stringDowncase(al_str(al_at(v, 0n))), "__struct_ dyn:")
              : null
          )
          : null
      )
      : null
  );
}

/** Runtime dispatch for calling trait method `(tr, m)` on a `dyn` value `dval`. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeT18bDispDyn(dval: unknown, tr: string, m: string, argVals: unknown, smap: unknown, genv: unknown, d: bigint): unknown {
  const tags = stringDowncase(al_str(al_at(dval, 0n)));
  const dynTr = xaeT18bDynUnnom(al_sub(tags, 14n, al_len(tags)));
  const sidx = xaeT18bDynMethodSlot(dynTr, tr, m, smap);
  if ((sidx < 0n)) {
    return xaeRaise(("Type error: type (dyn " + dynTr + ") does not implement trait " + tr + " (calling trait method " + m + ")"));
  } else if ((al_wrap((2n + sidx)) >= al_len(dval))) {
    return xaeRaise("Runtime type error");
  } else {
    return xaeApplyTailD(al_at(dval, al_wrap((2n + sidx))), argVals, genv, d);
  }
}

/** Generates thunk parameter symbols `(_a1 _a2 ...)` for the `k` non-receiver parameters of a method. */
// local
function xaeT18bThunkArgSyms(k: bigint, i: bigint, acc: unknown): unknown {
  if ((i > k)) {
    return reverse(acc);
  } else {
    return xaeT18bThunkArgSyms(k, al_wrap((i + 1n)), cons(stringToSymbol(("_a" + al_str(i))), acc));
  }
}

/** Generates a list of `k` zeros (unconstrained parameter guard slots for thunk extra args). */
// local
function xaeT18bZeroList(k: bigint, acc: unknown): unknown {
  if ((k <= 0n)) {
    return acc;
  } else {
    return xaeT18bZeroList(al_wrap((k - 1n)), cons(0n, acc));
  }
}

/**
 * Builds the interpreter closure thunks for every canonical DFS vtable slot of `(dyn tname)` on receiver `self-val`;
 * a non-empty `okey` (the static impl key of a newtype operand, T21A.6) replaces run-time impl resolution, and a slot
 * whose parameterized-impl method has a specialization in `ospecs` (xae-t21n-pack-slot-fn) calls it instead of the
 * generic impl method. Such a slot runs only the run-time element check of its check marker (xae-t21n-pack-slot-chk,
 * the positions bound to bare template variables): the static pass emits the specialization list only after checking
 * every constraint of the instantiation at the operand's static type (xae-t21n-chk-pack) at a closed binding or over
 * an erased element (xae-t21n-pack-tr-specs), while the erased value would show a run-time check only the newtype's
 * base type (wrongly rejecting `(pack-dyn W (list u))` for a `UserId` u when only `UserId`, not `i64`, implements W).
 */
// local
function xaeT18bBuildThunks(slots: unknown, tname: string, selfVal: unknown, smap: unknown, genv: unknown, okey: string, ospecs: unknown, acc: unknown): unknown {
  if ((!pairp(slots))) {
    return reverse(acc);
  } else {
    const sl = head(slots);
    const otr = al_at(sl, 0n);
    const mnm = al_at(sl, 1n);
    const ar = al_at(sl, 2n);
    const rkey = (al_equal(okey, "") ? xaeTraitResolveVal(otr, selfVal, smap) : okey);
    const sfn = (((rkey === null) || (!pairp(ospecs))) ? null : xaeT21nPackSlotFn(ospecs, otr, rkey, mnm));
    if ((rkey === null)) {
      return xaeRaise(("Type error: type " + xaeTraitValTyname(selfVal, smap) + " does not implement trait " + otr));
    } else {
      const _pc = (
        (sfn === null)
          ? xaeTraitParChk(otr, rkey, selfVal, smap)
          : xaeT21nPackSlotChk(ospecs, otr, rkey, selfVal, smap)
      );
      const callee = ((sfn === null) ? xaeImplFnSym(otr, rkey, mnm) : sfn);
      const fn = (xaeGenvBindings(genv).get(callee) ?? null);
      if ((!al_truthy(functionp(fn)))) {
        return xaeRaise(("Type error: impl of trait " + otr + " for type " + rkey + " defines no method " + mnm));
      } else {
        const extras = xaeT18bThunkArgSyms(al_wrap((ar - 1n)), 1n, null);
        const params = cons(sym("_d"), extras);
        const body = [cons(callee, cons([sym("__xae_b_vec-ref"), sym("_d"), 1n], extras))];
        const ptypes = cons(("dyn:" + tname), xaeT18bZeroList(al_wrap((ar - 1n)), null));
        const clo = xaeMakeCloT(
          params,
          body,
          null,
          genv,
          ("__xat_dyn_" + tname + "_" + rkey + "_" + mnm),
          null,
          null,
          null,
          ptypes,
          null
        );
        return xaeT18bBuildThunks(tail(slots), tname, selfVal, smap, genv, okey, ospecs, cons(clo, acc));
      }
    }
  }
}

/** Runtime check on concrete impl effects and associated types at `pack-dyn` (catches top-level mismatches pre-call). */
// local
function xaeT18bRtChkPack(tname: string, spec: unknown, eargs: unknown, abinds: unknown, selfVal: unknown, smap: unknown, okey: string): boolean {
  const rkey = (al_equal(okey, "") ? xaeTraitResolveVal(tname, selfVal, smap) : okey);
  const eps = xaeT18bTraitEps(tname, smap);
  const vars = xaeT18bTraitVars(tname, smap);
  const padded = xaeT18bPadEffs(eargs, xaeProperListLenLoop(eps, 0n));
  const ierec = (
    (rkey === null)
      ? null
      : (smap.get(stringToSymbol(("__impl_eff:" + tname + ":" + rkey))) ?? null)
  );
  const specStr = stringDowncase(xaeFormatSexp([sym("dyn"), spec]));
  if (((!(ierec === null)) && al_eq(al_at(ierec, 0n), sym("conc")))) {
    xaeT18bChkPackEffsLoop(eps, vars, al_at(ierec, 1n), padded, tname, rkey, specStr);
  } else {
    true;
  }
  if (((!(rkey === null)) && pairp(abinds))) {
    const amap = xaeT18bAllDynAssocs(tname, smap);
    return xaeT18bRtChkPackAssocs(abinds, amap, tname, rkey, specStr, smap);
  } else {
    return true;
  }
}

/** Checks concrete impl associated-type bindings against `abinds` at runtime `pack-dyn`. */
// local
function xaeT18bRtChkPackAssocs(abinds: unknown, amap: unknown, tname: string, rkey: string, specStr: string, smap: unknown): boolean {
  if ((!pairp(abinds))) {
    return true;
  } else {
    const anm = head(head(abinds));
    const reqTy = xaeExpandType(tail(head(abinds)), smap, new Map(), new Map(), new Map());
    const otr = al_map_get_or(amap, anm, tname);
    const ikey = xaeTraitResolveName(otr, rkey, smap);
    const im = ((ikey === null) ? null : (smap.get(stringToSymbol(("__impl_at:" + otr + ":" + ikey))) ?? null));
    const gotRaw = ((im === null) ? null : (im.get(anm) ?? null));
    if (((!(gotRaw === null)) && (!(al_truthy(xaeT15HasOpenTyP(gotRaw, new Map(), smap)))))) {
      const gotTy = xaeExpandType(gotRaw, smap, new Map(), new Map(), new Map());
      if ((!(al_equal(stringDowncase(xaeFormatSexp(gotTy)), stringDowncase(xaeFormatSexp(reqTy)))))) {
        return xaeRaise(("Type error: pack-dyn: impl " + tname + " for " + rkey + " binds " + anm + " to " + stringDowncase(xaeFormatSexp(gotTy)) + ", but " + specStr + " requires " + stringDowncase(xaeFormatSexp(reqTy))));
      } else {
        return xaeT18bRtChkPackAssocs(tail(abinds), amap, tname, rkey, specStr, smap);
      }
    } else {
      return xaeT18bRtChkPackAssocs(tail(abinds), amap, tname, rkey, specStr, smap);
    }
  }
}

/**
 * Evaluates `(pack-dyn dyn-spec expr)` into `#(|__struct_ dyn:<trait>| self th1 ... thN)`; the T21A.6 pass may
 * append an unforgeable impl-key marker for a newtype operand (`xae-t21n-pack-okey`).
 */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeT18bEvalPackDynD(args: unknown, lenv: unknown, genv: unknown, d: bigint): unknown {
  if ((!(pairp(args) &&
    pairp(tail(args)) &&
    ((tail(tail(args)) === null) || (!(al_equal(xaeT21nPackOkey(args), ""))))))) {
    return xaeRaise("Type error: pack-dyn expects (pack-dyn dyn-spec expr)");
  } else {
    const smap = xaeGenvStructs(genv);
    const spec = head(args);
    const sp = xaeT18bParseDynSpec(spec);
    const tname = al_at(sp, 0n);
    const eargs = al_at(sp, 1n);
    const abinds = al_at(sp, 2n);
    const _os = xaeT18bChkObjectSafe(tname, smap);
    const _ab = xaeT18bChkDynAssocs(tname, abinds, smap);
    const wantE = xaeProperListLenLoop(xaeT18bTraitEps(tname, smap), 0n);
    if ((xaeProperListLenLoop(eargs, 0n) > wantE)) {
      return xaeRaise(("Type error: (dyn " + tname + ") expects at most " + al_str(wantE) + " effect arguments"));
    } else {
      const [selfVal, ng1] = xaeEvalNtD(head(tail(args)), lenv, genv, d);
      const smap1 = xaeGenvStructs(ng1);
      const slots = xaeT18bDynSlots(tname, smap1);
      const okey = xaeT21nPackOkey(args);
      const thunks = xaeT18bBuildThunks(slots, tname, selfVal, smap1, ng1, okey, xaeT21nPackOspecs(args), null);
      const _rc = xaeT18bRtChkPack(tname, spec, eargs, abinds, selfVal, smap1, okey);
      const tag = stringToSymbol(("__struct_ dyn:" + xaeT18bDynNom(tname)));
      return [vec(...(cons(tag, cons(selfVal, thunks)))), ng1];
    }
  }
}

/** Checks impl effect list `got-nfs` against required `req-es` per effect parameter and variance for `pack-dyn`. */
// local
function xaeT18bChkPackEffsLoop(eps: unknown, vars: unknown, gotNfs: unknown, reqEs: unknown, tname: string, cstr: string, specStr: string): boolean {
  if (((!pairp(eps)) || (!pairp(reqEs)))) {
    return true;
  } else {
    const ep = head(eps);
    const v = (pairp(vars) ? head(vars) : sym("inv"));
    const gnf = (pairp(gotNfs) ? head(gotNfs) : null);
    const rnf = xaeT18bNormEff(head(reqEs), new Map());
    if ((al_truthy(xaeT18bNfHasVarP(gnf)) ||
      al_truthy(xaeT18bNfHasVarP(rnf)) ||
      al_truthy(xaeT18bEffVarOkP(gnf, rnf, v)))) {
      return xaeT18bChkPackEffsLoop(tail(eps), (pairp(vars) ? tail(vars) : null), (pairp(gotNfs) ? tail(gotNfs) : null), tail(reqEs), tname, cstr, specStr);
    } else {
      return xaeRaise(("Type error: pack-dyn: impl " + tname + " for " + cstr + " has effects " + xaeT18bFmtEff(gnf) + " incompatible with " + specStr + " (" + xaeT18bVarName(v) + " effect parameter " + ep + ")"));
    }
  }
}

/** Checks impl effect list `got-nfs` against required `req-es` for a `:where` call constraint (Section 3.2 rule 12). */
// local
function xaeT18bChkWhereEffsLoop(eps: unknown, vars: unknown, gotNfs: unknown, reqEs: unknown, tname: string, cstr: string, fnm: string): boolean {
  if (((!pairp(eps)) || (!pairp(reqEs)))) {
    return true;
  } else {
    const ep = head(eps);
    const v = (pairp(vars) ? head(vars) : sym("inv"));
    const gnf = (pairp(gotNfs) ? head(gotNfs) : null);
    const rnf = xaeT18bNormEff(head(reqEs), new Map());
    if ((al_truthy(xaeT18bNfHasVarP(gnf)) ||
      al_truthy(xaeT18bNfHasVarP(rnf)) ||
      al_truthy(xaeT18bEffVarOkP(gnf, rnf, v)))) {
      return xaeT18bChkWhereEffsLoop(tail(eps), (pairp(vars) ? tail(vars) : null), (pairp(gotNfs) ? tail(gotNfs) : null), tail(reqEs), tname, cstr, fnm);
    } else {
      return xaeRaise(("Type error: impl " + tname + " for " + cstr + " has effects " + xaeT18bFmtEff(gnf) + " incompatible with " + xaeT18bFmtEff(rnf) + " required by " + fnm + " (" + xaeT18bVarName(v) + " effect parameter " + ep + ")"));
    }
  }
}

/** Matches concrete raw type `cty` against a single impl pattern `pat`, returning `(values ok binds)`. */
// local
function xaeT18bMatchPat(pat: unknown, cty: unknown, binds: unknown): unknown {
  const k = al_at(pat, 0n);
  if (al_eq(k, sym("var"))) {
    return [true, mapPut(binds, al_at(pat, 1n), cty)];
  } else if (al_eq(k, sym("conc"))) {
    if ((symbolp(cty) && (!(cty === null)) && al_equal(stringDowncase(al_str(cty)), al_at(pat, 1n)))) {
      return [true, binds];
    } else {
      return [null, binds];
    }
  } else if (al_eq(k, sym("ctor"))) {
    if ((pairp(cty) &&
      symbolp(head(cty)) &&
      (!(head(cty) === null)) &&
      al_equal(stringDowncase(al_str(head(cty))), al_at(pat, 1n)) &&
      (xaeProperListLenLoop(tail(cty), 0n) === xaeProperListLenLoop(al_at(pat, 2n), 0n)))) {
      return [true, xaeT18bZipBinds(al_at(pat, 2n), tail(cty), binds)];
    } else {
      return [null, binds];
    }
  } else {
    return [null, binds];
  }
}

/** Binds each pattern variable name in `vars` to the corresponding concrete type argument in `args`. */
export function xaeT18bZipBinds(vars: unknown, args: unknown, binds: unknown): unknown {
  if (((!pairp(vars)) || (!pairp(args)))) {
    return binds;
  } else {
    return xaeT18bZipBinds(tail(vars), tail(args), mapPut(binds, head(vars), head(args)));
  }
}

/** Matches a tuple of concrete types `ctys` against pattern tuple `pats`. */
// local
function xaeT18bMatchPats(pats: unknown, ctys: unknown, binds: unknown): unknown {
  if (((pats === null) && (ctys === null))) {
    return [true, binds];
  } else if (((pats === null) || (ctys === null))) {
    return [null, binds];
  } else {
    const [ok, b1] = xaeT18bMatchPat(head(pats), head(ctys), binds);
    if (al_truthy(ok)) {
      return xaeT18bMatchPats(tail(pats), tail(ctys), b1);
    } else {
      return [null, binds];
    }
  }
}

/** Finds the matching registered impl entry `(values key binds abinds)` for `(tname, ctys)` in `smap`. */
// local
function xaeT18bFindImplEntry(tname: string, ctys: unknown, smap: unknown): unknown {
  const hit = xaeT18bFindInPats(al_map_get_or(smap, stringToSymbol(("__impl_pats:" + tname)), null), ctys);
  if ((!(hit === null))) {
    return hit;
  } else if ((pairp(ctys) && (tail(ctys) === null) && symbolp(head(ctys)) && (!(head(ctys) === null)))) {
    const rk = xaeTraitResolveName(tname, stringDowncase(al_str(head(ctys))), smap);
    if ((rk === null)) {
      return null;
    } else {
      return [rk, new Map(), al_map_get_or(smap, stringToSymbol(("__impl_at:" + tname + ":" + rk)), new Map())];
    }
  } else if ((pairp(ctys) && (tail(ctys) === null) && pairp(head(ctys)) && symbolp(head(head(ctys))))) {
    const hd = stringDowncase(al_str(head(head(ctys))));
    const rk = xaeTraitResolveName(tname, hd, smap);
    if ((rk === null)) {
      return null;
    } else {
      return [rk, new Map(), al_map_get_or(smap, stringToSymbol(("__impl_at:" + tname + ":" + rk)), new Map())];
    }
  } else {
    return null;
  }
}

/** Scans `__impl_pats` entries for one matching `ctys`, returning `#(key binds abinds)` or nil. */
// local
function xaeT18bFindInPats(entries: unknown, ctys: unknown): unknown {
  if ((!pairp(entries))) {
    return null;
  } else {
    const e = head(entries);
    const [ok, b] = xaeT18bMatchPats(al_at(e, 1n), ctys, new Map());
    if (al_truthy(ok)) {
      return [al_at(e, 0n), b, al_at(e, 3n)];
    } else {
      return xaeT18bFindInPats(tail(entries), ctys);
    }
  }
}

/** Resolves `Eff(tname, ctys)` as `(t . norm-eff-list)` when an impl matches, or `nil` when no impl exists. */
export function xaeT18bEffOf(tname: string, ctys: unknown, smap: unknown, depth: bigint): unknown {
  if ((depth > 16n)) {
    return null;
  } else {
    const hit = xaeT18bFindImplEntry(tname, ctys, smap);
    if ((hit === null)) {
      return null;
    } else {
      const key = al_at(hit, 0n);
      const tbinds = al_at(hit, 1n);
      const ierec = (smap.get(stringToSymbol(("__impl_eff:" + tname + ":" + key))) ?? null);
      const want = xaeProperListLenLoop(xaeT18bTraitEps(tname, smap), 0n);
      if ((ierec === null)) {
        return cons(true, xaeT18bEmptyEffLists(want, null));
      } else if (al_eq(al_at(ierec, 0n), sym("conc"))) {
        return cons(true, al_at(ierec, 1n));
      } else {
        const wcons = al_at(ierec, 3n);
        const rawEa = al_at(ierec, 4n);
        const esub = xaeT18bSolveParEsub(wcons, tbinds, smap, al_wrap((depth + 1n)), new Map());
        return cons(true, xaeT18bEvalEffList(rawEa, esub, null));
      }
    }
  }
}

/** Builds a list of `n` empty (`!pure`) normalized effect lists. */
// local
function xaeT18bEmptyEffLists(n: bigint, acc: unknown): unknown {
  if ((n <= 0n)) {
    return acc;
  } else {
    return xaeT18bEmptyEffLists(al_wrap((n - 1n)), cons(null, acc));
  }
}

/** Evaluates each effect argument in `eargs` under `esub` into normalized cap lists. */
// local
function xaeT18bEvalEffList(eargs: unknown, esub: unknown, acc: unknown): unknown {
  if ((!pairp(eargs))) {
    return reverse(acc);
  } else {
    return xaeT18bEvalEffList(tail(eargs), esub, cons(xaeT18bNormEff(head(eargs), esub), acc));
  }
}

/** Solves determined effect parameters of a parameterized impl from its `:where` constraints via `xae-t18b-eff-of`. */
// local
function xaeT18bSolveParEsub(wcons: unknown, tbinds: unknown, smap: unknown, depth: bigint, acc: unknown): unknown {
  if ((!pairp(wcons))) {
    return acc;
  } else {
    const c = head(wcons);
    if ((!(al_eq(al_at(c, 0n), sym("trait"))))) {
      return xaeT18bSolveParEsub(tail(wcons), tbinds, smap, depth, acc);
    } else {
      const [targs, eargs, _b] = xaeT18bSplitEffArgs(al_at(c, 2n));
      const tr = al_at(c, 1n);
      const subTargs = xaeT15SubstManyList(targs, tbinds, null);
      const effs = xaeT18bEffOf(tr, subTargs, smap, depth);
      return xaeT18bSolveParEsub(tail(wcons), tbinds, smap, depth, ((effs === null) ? acc : xaeT18bBindEffVars(eargs, tail(effs), acc)));
    }
  }
}

/** Unions resolved effect lists into `acc` for each bare effect variable in `eargs`. */
// local
function xaeT18bBindEffVars(eargs: unknown, effs: unknown, acc: unknown): unknown {
  if (((!pairp(eargs)) || (!pairp(effs)))) {
    return acc;
  } else {
    const ea = head(eargs);
    return xaeT18bBindEffVars(tail(eargs), tail(effs), (
      al_truthy(xaeT18bEffAtomP(ea))
        ? (() => {
          const low = stringDowncase(al_str(ea));
          const base = al_sub(low, 1n, al_len(low));
          if ((al_equal(base, "pure") || al_truthy(xaeCapNameValidP(base)))) {
            return acc;
          } else {
            return mapPut(acc, low, xaeT18bInsertAll(head(effs), al_map_get_or(acc, low, null)));
          }
        })()
        : acc
    ));
  }
}

/** Audits a parameterized or plain `impl` during `xae-xat-audit-top-form`, passing the impl's `effset` to its methods. */
export function xaeT18bAuditTopImpl(args: unknown, smap: unknown): boolean {
  if ((!pairp(args))) {
    return true;
  } else {
    const isp = (
      al_truthy(xaeT15ImplParFormP(args))
        ? al_bool((!(al_truthy(xaeImplPlainHdrP(head(args), smap)))))
        : null
    );
    const items = (al_truthy(isp) ? tail(tail(args)) : tail(args));
    if (al_truthy(isp)) {
      const [_tps, eps, _cns, _wc] = xaeParseFnTparamsLoop(head(args), "impl", new Map(), null, null, null);
      return xaeT18bAuditImplDefs(items, xaeTparamSet(eps, new Map()), smap);
    } else {
      return xaeT18bAuditImplDefs(items, new Map(), smap);
    }
  }
}

/** Audits each `(def ...)` inside an impl using the enclosing impl's `effset`. */
// local
function xaeT18bAuditImplDefs(dfs: unknown, effset: unknown, smap: unknown): boolean {
  if ((!pairp(dfs))) {
    return true;
  } else {
    const d = head(dfs);
    if ((pairp(d) &&
      al_truthy(xaeImplDefHeadP(head(d))) &&
      pairp(tail(d)) &&
      pairp(tail(tail(d))) &&
      pairp(tail(tail(tail(d)))))) {
      const dargs = tail(d);
      const params = head(tail(dargs));
      const tpset = xaeImplicitTpset(smap);
      const after = tail(tail(dargs));
      const hasRet = xaeReturnArrowP(after);
      const rpair = (al_truthy(hasRet) ? xaeSplitRetRefinement(head(tail(after)), smap, tpset) : cons(null, null));
      const rty = (al_truthy(hasRet) ? xaeXatDeclTyname(head(rpair), tpset, smap) : "");
      const after1 = (al_truthy(hasRet) ? tail(tail(after)) : after);
      const rem = xaeSplitDefunCap(after1, effset);
      const cinfo = xaeSplitContractsLoop(rem, null, null, null);
      const reqs = append(xaeXatParamPreds(params, null), al_at(cinfo, 0n));
      const ens = ((tail(rpair) === null) ? al_at(cinfo, 1n) : cons(tail(rpair), al_at(cinfo, 1n)));
      const sh0 = xaeXatShadowParams(params, new Map(), tpset, smap);
      xaeXatAuditDefParts(al_at(cinfo, 3n), reqs, ens, al_at(cinfo, 2n), sh0, rty, smap, true);
    } else {
      true;
    }
    return xaeT18bAuditImplDefs(tail(dfs), effset, smap);
  }
}

/** Fast-path gate: true only when the program mentions `dyn`, `pack-dyn`, or any effect-parameterized trait. */
// local
function xaeT18bProgNeedsAuditP(forms: unknown, smap: unknown): boolean {
  return al_or(xaeT18bSmapHasEffTraitP(mapKeys(smap)), () => xaeT18bFormsMentionDynP(forms));
}

/** Checks whether `smap` holds any `__trait_eff:*` key. */
// local
function xaeT18bSmapHasEffTraitP(ks: unknown): boolean {
  if ((!pairp(ks))) {
    return null;
  } else if (al_truthy(xaeStrPfxP(al_str(head(ks)), "__trait_eff:"))) {
    return true;
  } else {
    return xaeT18bSmapHasEffTraitP(tail(ks));
  }
}

/** Scans forms for any `dyn`, `pack-dyn`, or `|__struct_ dyn:...|` symbol (inside pairs or vectors). */
// local
function xaeT18bFormsMentionDynP(x: unknown): boolean {
  if ((symbolp(x) && (!(x === null)))) {
    const low = stringDowncase(al_str(x));
    return (
      al_equal(low, "dyn")
        ? true
        : (al_equal(low, "pack-dyn") ? true : xaeStrPfxP(low, "__struct_ dyn:"))
    );
  } else if (vecp(x)) {
    return xaeT18bVecMentionDynP(x, 0n, al_len(x));
  } else if (pairp(x)) {
    if ((symbolp(head(x)) &&
      (!(head(x) === null)) &&
      al_truthy((() => {
        const h = stringDowncase(al_str(head(x)));
        return (al_equal(h, "quote") || al_equal(h, "quasiquote"));
      })()))) {
      return xaeT18bHasForgedDynP(tail(x));
    } else {
      return al_or(xaeT18bFormsMentionDynP(head(x)), () => xaeT18bFormsMentionDynP(tail(x)));
    }
  } else {
    return null;
  }
}

/** Scans vector elements for `dyn`, `pack-dyn`, or `|__struct_ dyn:...|`. */
// local
function xaeT18bVecMentionDynP(v: unknown, i: bigint, n: bigint): boolean {
  if ((i >= n)) {
    return null;
  } else if (al_truthy(xaeT18bFormsMentionDynP(al_at(v, i)))) {
    return true;
  } else {
    return xaeT18bVecMentionDynP(v, al_wrap((i + 1n)), n);
  }
}

/** True when `x` (symbol, vector, or pair tree) contains a forged `|__struct_ dyn:...|` tag symbol. */
export function xaeT18bHasForgedDynP(x: unknown): boolean {
  if ((symbolp(x) && (!(x === null)))) {
    return xaeStrPfxP(stringDowncase(al_str(x)), "__struct_ dyn:");
  } else if (vecp(x)) {
    return xaeT18bVecForgedDynP(x, 0n, al_len(x));
  } else if (pairp(x)) {
    return al_or(xaeT18bHasForgedDynP(head(x)), () => xaeT18bHasForgedDynP(tail(x)));
  } else {
    return null;
  }
}

/** Scans vector elements for a forged `|__struct_ dyn:...|` tag symbol. */
// local
function xaeT18bVecForgedDynP(v: unknown, i: bigint, n: bigint): boolean {
  if ((i >= n)) {
    return null;
  } else if (al_truthy(xaeT18bHasForgedDynP(al_at(v, i)))) {
    return true;
  } else {
    return xaeT18bVecForgedDynP(v, al_wrap((i + 1n)), n);
  }
}

/** Collects function signatures, struct constructors/accessors, and ADT constructors into `#(smap fsigs sctors saccs)`. */
// local
function xaeT18bCollectCtx(forms: unknown, smap: unknown): unknown {
  return xaeT18bCollectCtxLoop(forms, smap, new Map(), new Map(), new Map());
}

/** Spine loop populating static audit context maps from top-level forms. */
// local
function xaeT18bCollectCtxLoop(forms: unknown, smap: unknown, fsigs: unknown, sctors: unknown, saccs: unknown): unknown {
  if ((!pairp(forms))) {
    return [smap, fsigs, sctors, saccs, null];
  } else {
    const f = head(forms);
    const h = ((pairp(f) && symbolp(head(f)) && (!(head(f) === null))) ? stringDowncase(al_str(head(f))) : "");
    if (al_equal(h, "progn")) {
      return xaeT18bCollectCtxLoop(append(tail(f), tail(forms)), smap, fsigs, sctors, saccs);
    } else if (((al_equal(h, "struct") || al_equal(h, "defstruct")) && pairp(tail(f)))) {
      const hi = xaeParseTypeHdr(head(tail(f)), "Struct error");
      const sn = al_at(hi, 0n);
      const tps = al_at(hi, 2n);
      const mp = xaeSplitModPrefix(sn);
      const mk = (head(mp) + "make-" + tail(mp));
      const rfs = xaeDefstructRawFields(tail(tail(f)), xaeTparamSet(tps, new Map()), smap);
      const ftys = xaeT18bStructFtys(rfs, null);
      const sa2 = xaeT18bAddStructAccs(sn, tps, rfs, saccs);
      return xaeT18bCollectCtxLoop(tail(forms), smap, fsigs, mapPut(sctors, mk, [sn, tps, ftys]), sa2);
    } else if ((al_equal(h, "data") && pairp(tail(f)))) {
      const hi = xaeParseTypeHdr(head(tail(f)), "Data error");
      const dn = al_at(hi, 0n);
      const tps = al_at(hi, 2n);
      const sc2 = xaeT18bAddDataCtors(tail(tail(f)), dn, tps, sctors);
      return xaeT18bCollectCtxLoop(tail(forms), smap, fsigs, sc2, saccs);
    } else if ((al_truthy(xaeImplDefHeadP((pairp(f) ? head(f) : null))) &&
      pairp(tail(f)) &&
      pairp(tail(tail(f))))) {
      const hi = xaeParseFnHdr(head(tail(f)));
      const fnm = stringDowncase(al_str(al_at(hi, 0n)));
      const ptys = xaeT15ParamTys(nth(2n, f), null);
      const after = tail(tail(tail(f)));
      const rty = (al_truthy(xaeReturnArrowP(after)) ? head(tail(after)) : null);
      return xaeT18bCollectCtxLoop(tail(forms), smap, mapPut(fsigs, fnm, [fnm, al_at(hi, 1n), al_at(hi, 3n), ptys, rty, al_at(hi, 5n), al_vec_get_or(hi, 6n, null)]), sctors, saccs);
    } else {
      return xaeT18bCollectCtxLoop(tail(forms), smap, fsigs, sctors, saccs);
    }
  }
}

/** Extracts raw field types (defaulting untyped fields to `nil`) from normalized struct raw fields. */
// local
function xaeT18bStructFtys(rfs: unknown, acc: unknown): unknown {
  if ((!pairp(rfs))) {
    return reverse(acc);
  } else {
    const f = head(rfs);
    return xaeT18bStructFtys(tail(rfs), cons(((pairp(f) && pairp(tail(f))) ? head(tail(f)) : null), acc));
  }
}

/** Registers struct field accessors `<sn>-<field>` -> `#(sn tps fty)` in `saccs`. */
// local
function xaeT18bAddStructAccs(sn: string, tps: unknown, rfs: unknown, acc: unknown): unknown {
  if ((!pairp(rfs))) {
    return acc;
  } else {
    const f = head(rfs);
    const fnm = (pairp(f) ? stringDowncase(al_str(head(f))) : stringDowncase(al_str(f)));
    const fty = ((pairp(f) && pairp(tail(f))) ? head(tail(f)) : null);
    return xaeT18bAddStructAccs(sn, tps, tail(rfs), ((fty === null) ? acc : mapPut(acc, (sn + "-" + fnm), [sn, tps, fty])));
  }
}

/** Registers ADT variant constructors into `sctors`. */
// local
function xaeT18bAddDataCtors(vs: unknown, dn: string, tps: unknown, acc: unknown): unknown {
  if ((!pairp(vs))) {
    return acc;
  } else {
    const v = head(vs);
    if ((symbolp(v) && (!(v === null)))) {
      return xaeT18bAddDataCtors(tail(vs), dn, tps, mapPut(acc, stringDowncase(al_str(v)), [dn, tps, null]));
    } else if ((pairp(v) && symbolp(head(v)) && (!(head(v) === null)))) {
      const ftys = xaeT18bStructFtys(tail(v), null);
      return xaeT18bAddDataCtors(tail(vs), dn, tps, mapPut(acc, stringDowncase(al_str(head(v))), [dn, tps, ftys]));
    } else {
      return xaeT18bAddDataCtors(tail(vs), dn, tps, acc);
    }
  }
}

/** Walks any surface type expression and validates every nested `(dyn ...)` against loaded traits in `smap`. */
// local
function xaeT18bAuditTyExpr(texpr: unknown, smap: unknown, tpset: unknown, effset: unknown): boolean {
  if ((!pairp(texpr))) {
    return true;
  } else if (al_truthy(xaeT18bDynFormP(texpr))) {
    xaeT18bValidateDynType(tail(texpr), smap, tpset, effset);
    const sp = xaeT18bTryParseDynSpec(head(tail(texpr)));
    if ((sp === null)) {
      return true;
    } else {
      return xaeT18bAuditAbindTys(al_at(sp, 2n), smap, tpset, effset);
    }
  } else if (al_truthy(xaeT12QuoteTypeP(texpr))) {
    return true;
  } else {
    return xaeT18bAuditTyList(texpr, smap, tpset, effset);
  }
}

/** Walks a list of type subexpressions checking nested `(dyn ...)` forms. */
// local
function xaeT18bAuditTyList(xs: unknown, smap: unknown, tpset: unknown, effset: unknown): boolean {
  if ((!pairp(xs))) {
    return true;
  } else {
    xaeT18bAuditTyExpr(head(xs), smap, tpset, effset);
    return xaeT18bAuditTyList(tail(xs), smap, tpset, effset);
  }
}

/** Walks bound types in `abinds` for nested `(dyn ...)` checks. */
// local
function xaeT18bAuditAbindTys(abinds: unknown, smap: unknown, tpset: unknown, effset: unknown): boolean {
  if ((!pairp(abinds))) {
    return true;
  } else {
    xaeT18bAuditTyExpr(tail(head(abinds)), smap, tpset, effset);
    return xaeT18bAuditAbindTys(tail(abinds), smap, tpset, effset);
  }
}

/** Infers a conservative raw surface type for expression `e` under `env`, `tpset`, and audit `ctx`. */
export function xaeT18bInferTy(e: unknown, env: unknown, tpset: unknown, ctx: unknown): unknown {
  if ((e === null)) {
    return null;
  } else if (al_eq(e, true)) {
    return sym("bool");
  } else if (stringp(e)) {
    return sym("str");
  } else if (f64p(e)) {
    return sym("f64");
  } else if (numberp(e)) {
    if (al_truthy(xaeFix61p(e))) {
      return sym("i64");
    } else {
      return sym("int");
    }
  } else if (symbolp(e)) {
    return al_map_get_or(env, stringDowncase(al_str(e)), null);
  } else if ((pairp(e) && al_truthy(xaeCaseProperP(e)) && symbolp(head(e)) && (!(head(e) === null)))) {
    return xaeT18bInferCall(stringDowncase(al_str(head(e))), tail(e), env, tpset, ctx);
  } else {
    return null;
  }
}

/**
 * Joins two branch types, preserving an `(or ...)` union whenever either branch carries a `(dyn Trait)` type so
 * opacity checks still see dyn values flowing through mixed-type conditionals.
 */
// local
function xaeT18bJoinDyn(t1: unknown, t2: unknown, smap: unknown, tpset: unknown): unknown {
  if (((!(t1 === null)) &&
    (!(t2 === null)) &&
    al_equal(stringDowncase(xaeFormatSexp(t1)), stringDowncase(xaeFormatSexp(t2))))) {
    return t1;
  } else if (((!(xaeT18bDynTraitIn(t1, smap, tpset, 0n) === null)) ||
    (!(xaeT18bDynTraitIn(t2, smap, tpset, 0n) === null)))) {
    return [sym("or"), ((t1 === null) ? sym("any") : t1), ((t2 === null) ? sym("any") : t2)];
  } else {
    return null;
  }
}

/** Infers the shared raw surface type of an exhaustive `cond` under `xae-t18b-infer-ty`, keeping dyn unions. */
// local
function xaeT18bInferCond(cls: unknown, env: unknown, tpset: unknown, ctx: unknown, first: unknown): unknown {
  if ((!pairp(cls))) {
    return null;
  } else {
    const cl = head(cls);
    const rem = tail(cls);
    if ((!(pairp(cl) && al_truthy(xaeCaseProperP(cl)) && pairp(tail(cl))))) {
      return null;
    } else {
      const ty = xaeT18bInferSeq(tail(cl), env, tpset, ctx);
      const acc = ((first === null) ? ty : xaeT18bJoinDyn(first, ty, al_at(ctx, 0n), tpset));
      if ((acc === null)) {
        return null;
      } else if ((rem === null)) {
        if ((symbolp(head(cl)) &&
          (!(head(cl) === null)) &&
          al_truthy((() => {
            const s = stringDowncase(al_str(head(cl)));
            return ((al_equal(s, "t") || al_equal(s, "else")) && al_bool((!env.has(s))));
          })()))) {
          return acc;
        } else if ((!(xaeT18bDynTraitIn(acc, al_at(ctx, 0n), tpset, 0n) === null))) {
          return [sym("?"), acc];
        } else {
          return null;
        }
      } else {
        return xaeT18bInferCond(rem, env, tpset, ctx, acc);
      }
    }
  }
}

/** Infers the shared raw surface type of a `match` under `xae-t18b-infer-ty`, keeping dyn unions. */
// local
function xaeT18bInferMatch(cls: unknown, env: unknown, tpset: unknown, ctx: unknown, first: unknown): unknown {
  if ((!pairp(cls))) {
    return first;
  } else {
    const cl = head(cls);
    if ((!(pairp(cl) && al_truthy(xaeCaseProperP(cl)) && pairp(tail(cl))))) {
      return null;
    } else {
      const env2 = xaeT18bShadowPat(head(cl), env);
      const rest = tail(cl);
      const body = (
        (pairp(rest) &&
          symbolp(head(rest)) &&
          (!(head(rest) === null)) &&
          al_equal(stringDowncase(al_str(head(rest))), ":when") &&
          pairp(tail(rest)))
          ? tail(tail(rest))
          : rest
      );
      const ty = xaeT18bInferSeq(body, env2, tpset, ctx);
      const acc = ((first === null) ? ty : xaeT18bJoinDyn(first, ty, al_at(ctx, 0n), tpset));
      if ((acc === null)) {
        return null;
      } else {
        return xaeT18bInferMatch(tail(cls), env, tpset, ctx, acc);
      }
    }
  }
}

/** Infers the joined raw surface type of a `case` form under `xae-t18b-infer-ty`, keeping dyn unions. */
// local
function xaeT18bInferCase(cls: unknown, env: unknown, tpset: unknown, ctx: unknown, first: unknown): unknown {
  if ((!pairp(cls))) {
    return first;
  } else {
    const cl = head(cls);
    if ((!(pairp(cl) && al_truthy(xaeCaseProperP(cl)) && pairp(tail(cl))))) {
      return null;
    } else {
      const ty = xaeT18bInferSeq(tail(cl), env, tpset, ctx);
      const acc = ((first === null) ? ty : xaeT18bJoinDyn(first, ty, al_at(ctx, 0n), tpset));
      if ((acc === null)) {
        return null;
      } else {
        return xaeT18bInferCase(tail(cls), env, tpset, ctx, acc);
      }
    }
  }
}

/** Infers the raw surface type of a call or special form for `pack-dyn` and `:where` auditing. */
// local
function xaeT18bInferCall(h: string, args: unknown, env: unknown, tpset: unknown, ctx: unknown): unknown {
  const smap = al_at(ctx, 0n);
  if (al_equal(h, "quote")) {
    if ((!pairp(args))) {
      return null;
    } else if (al_eq(head(args), true)) {
      return sym("bool");
    } else if ((symbolp(head(args)) && (!(head(args) === null)))) {
      return sym("sym");
    } else if (f64p(head(args))) {
      return sym("f64");
    } else if (stringp(head(args))) {
      return sym("str");
    } else if ((numberp(head(args)) && al_truthy(xaeFix61p(head(args))))) {
      return sym("i64");
    } else {
      return null;
    }
  } else if ((al_equal(h, "pack-dyn") && pairp(args))) {
    return [sym("dyn"), head(args)];
  } else if ((al_equal(h, "let") || al_equal(h, "let*") || al_equal(h, "par-let"))) {
    if (pairp(args)) {
      return xaeT18bInferSeq(tail(args), xaeT18bBindLetEnv(head(args), env, env, al_equal(h, "let*"), tpset, ctx), tpset, ctx);
    } else {
      return null;
    }
  } else if ((al_equal(h, "progn") || al_equal(h, "with-arena") || al_equal(h, "catch-return"))) {
    return xaeT18bInferSeq(args, env, tpset, ctx);
  } else if ((al_equal(h, "if") && (xaeProperListLenLoop(args, 0n) === 3n))) {
    const t1 = xaeT18bInferTy(head(tail(args)), env, tpset, ctx);
    const t2 = xaeT18bInferTy(nth(2n, args), env, tpset, ctx);
    if (((!(t1 === null)) && (nth(2n, args) === null))) {
      return [sym("?"), t1];
    } else if (((head(tail(args)) === null) && (!(t2 === null)))) {
      return [sym("?"), t2];
    } else {
      return xaeT18bJoinDyn(t1, t2, smap, tpset);
    }
  } else if ((al_equal(h, "if") && (xaeProperListLenLoop(args, 0n) === 2n))) {
    const t1 = xaeT18bInferTy(head(tail(args)), env, tpset, ctx);
    if ((!(xaeT18bDynTraitIn(t1, smap, tpset, 0n) === null))) {
      return [sym("?"), t1];
    } else {
      return null;
    }
  } else if (al_equal(h, "cond")) {
    return xaeT18bInferCond(args, env, tpset, ctx, null);
  } else if ((al_equal(h, "case") && pairp(args) && pairp(tail(args)))) {
    return xaeT18bInferCase(tail(args), env, tpset, ctx, null);
  } else if ((al_equal(h, "match") && pairp(args) && pairp(tail(args)))) {
    return xaeT18bInferMatch(tail(args), env, tpset, ctx, null);
  } else if ((al_equal(h, "car") ||
    al_equal(h, "first") ||
    al_equal(h, "list-head-or") ||
    al_equal(h, "cadr") ||
    al_equal(h, "cdr") ||
    al_equal(h, "rest") ||
    al_equal(h, "cddr") ||
    al_equal(h, "at") ||
    al_equal(h, "vec-ref") ||
    al_equal(h, "vec-get-or") ||
    al_equal(h, "elt") ||
    al_equal(h, "nth") ||
    al_equal(h, "pvec-ref") ||
    al_equal(h, "pvec-get") ||
    al_equal(h, "pvec-get-or") ||
    al_equal(h, "get") ||
    al_equal(h, "map-get") ||
    al_equal(h, "get-or") ||
    al_equal(h, "map-get-or") ||
    al_equal(h, "vec-set") ||
    al_equal(h, "pvec-set") ||
    al_equal(h, "pvec-push") ||
    al_equal(h, "put") ||
    al_equal(h, "map-put"))) {
    if (env.has(h)) {
      return null;
    } else {
      return xaeT18bInferColl(h, args, env, tpset, ctx);
    }
  } else if (env.has(h)) {
    return null;
  } else if ((al_at(ctx, 2n)).has(h)) {
    return xaeT18bInferCtor(((al_at(ctx, 2n)).get(h) ?? null), args, env, tpset, ctx);
  } else if ((al_at(ctx, 3n)).has(h)) {
    return xaeT18bInferAcc(((al_at(ctx, 3n)).get(h) ?? null), args, env, tpset, ctx);
  } else if ((al_at(ctx, 1n)).has(h)) {
    return xaeT18bInferFnCall(((al_at(ctx, 1n)).get(h) ?? null), args, env, tpset, ctx);
  } else {
    return xaeT18bInferBi(h, args, env, tpset, ctx);
  }
}

/**
 * Result type of an unshadowed builtin call, the table of the compiler's `xa-tr-builtin-ty` (trait Pass B), so a
 * `pack-dyn` operand such as `(+ n 1)` or `(< a b)` (one a macro template often splices in) resolves the same
 * receiver in both engines; nil for any other builtin.
 */
// local
function xaeT18bInferBi(h: string, args: unknown, env: unknown, tpset: unknown, ctx: unknown): unknown {
  if ((xaeStrIndex(h, ["len", "fx+", "fx-", "fx*", "fx/", "string-find", "int", "byte"], 0n) >= 0n)) {
    return sym("i64");
  } else if ((xaeStrIndex(h, ["cat", "str", "sub", "string-downcase", "string-upcase", "format-sexp"], 0n) >= 0n)) {
    return sym("str");
  } else if (al_equal(h, "sym")) {
    return sym("sym");
  } else if ((xaeStrIndex(
    h,
    [
      "null",
      "pairp",
      "vecp",
      "mapp",
      "numberp",
      "stringp",
      "symbolp",
      "f64p",
      "not",
      "equal",
      "eq",
      "<",
      ">",
      "<=",
      ">=",
      "=",
      "fx<",
      "fx>",
      "fx<=",
      "fx>=",
      "fx=",
      "f64<",
      "f64>",
      "f64="
    ],
    0n
  ) >= 0n)) {
    return sym("bool");
  } else if ((xaeStrIndex(h, ["f64+", "f64-", "f64*", "f64/", "float"], 0n) >= 0n)) {
    return sym("f64");
  } else if (al_equal(h, "list")) {
    return xaeT18bUniformListTy(xaeT18bInferList(args, env, tpset, ctx, null), null);
  } else if ((xaeStrIndex(h, ["+", "-", "*"], 0n) >= 0n)) {
    const tys = xaeT18bInferList(args, env, tpset, ctx, null);
    if (al_truthy(xaeT18bAllNamedP(tys, "i64"))) {
      return sym("i64");
    } else if (al_truthy(xaeT18bAllNamedP(tys, "f64"))) {
      return sym("f64");
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** True when every inferred type of `tys` is the named type `want` (case-insensitive), as `xa-tr-all-ty-p`. */
// local
function xaeT18bAllNamedP(tys: unknown, want: string): boolean {
  if ((tys === null)) {
    return true;
  } else if ((symbolp(head(tys)) &&
    (!(head(tys) === null)) &&
    al_equal(stringDowncase(al_str(head(tys))), want))) {
    return xaeT18bAllNamedP(tail(tys), want);
  } else {
    return null;
  }
}

/** `(list T)` when every element type of `tys` is known and they all agree, else nil, as `xa-tr-uniform-ty`. */
// local
function xaeT18bUniformListTy(tys: unknown, first: unknown): unknown {
  if ((tys === null)) {
    if ((first === null)) {
      return null;
    } else {
      return [sym("list"), first];
    }
  } else if ((head(tys) === null)) {
    return null;
  } else if ((first === null)) {
    return xaeT18bUniformListTy(tail(tys), head(tys));
  } else if (al_equal(stringDowncase(xaeFormatSexp(head(tys))), stringDowncase(xaeFormatSexp(first)))) {
    return xaeT18bUniformListTy(tail(tys), first);
  } else {
    return null;
  }
}

/** Looks up the field type of keyword `klow` in a parsed `(record ...)` field list, wrapping optional fields when `wrap-opt`. */
export function xaeT18bRecFty(fields: unknown, klow: string, wrapOpt: boolean): unknown {
  if ((!pairp(fields))) {
    return null;
  } else if (al_equal(al_at(head(fields), 0n), klow)) {
    if ((al_truthy(wrapOpt) && al_truthy(al_at(head(fields), 1n)))) {
      return [sym("?"), al_at(head(fields), 2n)];
    } else {
      return al_at(head(fields), 2n);
    }
  } else {
    return xaeT18bRecFty(tail(fields), klow, wrapOpt);
  }
}

/** Extracts a lowercase keyword string from a literal `':k` or `:k` expression, or "". */
// local
function xaeT18bLitKw(e: unknown): string {
  const k = (
    (pairp(e) &&
      symbolp(head(e)) &&
      al_equal(stringDowncase(al_str(head(e))), "quote") &&
      pairp(tail(e)) &&
      (tail(tail(e)) === null))
      ? head(tail(e))
      : e
  );
  if ((symbolp(k) && (!(k === null)) && al_truthy(xaeT15KwSymP(stringDowncase(al_str(k)))))) {
    return stringDowncase(al_str(k));
  } else {
    return "";
  }
}

/** Infers element/container result type for standard collection read/update builtins after expanding aliases. */
// local
function xaeT18bInferColl(h: string, args: unknown, env: unknown, tpset: unknown, ctx: unknown): unknown {
  if ((!pairp(args))) {
    return null;
  } else {
    const ct0 = xaeT18bInferTy(head(args), env, tpset, ctx);
    const ct = ((ct0 === null) ? null : xaeExpandType(ct0, al_at(ctx, 0n), tpset, new Map(), new Map()));
    const ch = ((pairp(ct) && symbolp(head(ct)) && (!(head(ct) === null))) ? xaeUnbangTypeStr(head(ct)) : "");
    if ((ct === null)) {
      return null;
    } else if ((al_equal(h, "car") ||
      al_equal(h, "first") ||
      al_equal(h, "list-head-or") ||
      al_equal(h, "cadr"))) {
      if (((al_equal(ch, "list") || al_equal(ch, "pair")) && pairp(tail(ct)))) {
        return head(tail(ct));
      } else {
        return null;
      }
    } else if ((al_equal(h, "cdr") || al_equal(h, "rest") || al_equal(h, "cddr"))) {
      if (al_equal(ch, "list")) {
        return ct;
      } else if ((al_equal(ch, "pair") && pairp(tail(tail(ct))))) {
        return nth(2n, ct);
      } else {
        return null;
      }
    } else if ((al_equal(h, "at") ||
      al_equal(h, "vec-ref") ||
      al_equal(h, "vec-get-or") ||
      al_equal(h, "elt") ||
      al_equal(h, "nth") ||
      al_equal(h, "pvec-ref") ||
      al_equal(h, "pvec-get") ||
      al_equal(h, "pvec-get-or"))) {
      if (((al_equal(ch, "vec") || al_equal(ch, "vector") || al_equal(ch, "pvec") || al_equal(ch, "list")) &&
        pairp(tail(ct)))) {
        return head(tail(ct));
      } else if (((al_equal(ch, "tuple") || al_equal(ch, "pair")) &&
        pairp(tail(args)) &&
        al_truthy(integerp(head(tail(args)))) &&
        (head(tail(args)) >= 0n))) {
        const slots = tail(ct);
        if ((head(tail(args)) < xaeProperListLenLoop(slots, 0n))) {
          return nth(head(tail(args)), slots);
        } else {
          return null;
        }
      } else {
        return null;
      }
    } else if ((al_equal(h, "get") ||
      al_equal(h, "map-get") ||
      al_equal(h, "get-or") ||
      al_equal(h, "map-get-or"))) {
      const isOr = (al_equal(h, "get-or") || al_equal(h, "map-get-or"));
      if ((al_equal(ch, "map") && pairp(tail(tail(ct))))) {
        if (al_truthy(isOr)) {
          return nth(2n, ct);
        } else {
          return [sym("?"), nth(2n, ct)];
        }
      } else if ((al_truthy(xaeT15RecordHeadP(ch)) && pairp(tail(args)))) {
        const kw = xaeT18bLitKw(head(tail(args)));
        if (al_equal(kw, "")) {
          return null;
        } else {
          return xaeT18bRecFty(al_at(xaeT15ParseRecord(ct), 1n), kw, al_bool((!al_truthy(isOr))));
        }
      } else {
        return null;
      }
    } else if ((al_equal(h, "vec-set") ||
      al_equal(h, "pvec-set") ||
      al_equal(h, "pvec-push") ||
      al_equal(h, "put") ||
      al_equal(h, "map-put"))) {
      return ct0;
    } else {
      return null;
    }
  }
}

// local
function xaeT18bInferCtor(crec: unknown, args: unknown, env: unknown, tpset: unknown, ctx: unknown): unknown {
  const sn = al_at(crec, 0n);
  const tps = al_at(crec, 1n);
  const ftys = al_at(crec, 2n);
  if ((tps === null)) {
    return stringToSymbol(sn);
  } else {
    const ctpset = xaeTparamSet(tps, new Map());
    const atys = xaeT18bInferList(args, env, tpset, ctx, null);
    const [ok, b] = xaeT15MatchTyList(ftys, atys, ctpset, al_at(ctx, 0n), new Map());
    if ((al_truthy(ok) && al_truthy(xaeT12sSubsetMapP(tps, b)))) {
      return cons(stringToSymbol(sn), xaeT18bLookupTps(tps, b, null));
    } else {
      return null;
    }
  }
}

/** Infers the field type of a struct accessor call `(Box-v b)`. */
// local
function xaeT18bInferAcc(arec: unknown, args: unknown, env: unknown, tpset: unknown, ctx: unknown): unknown {
  if ((!(pairp(args) && (tail(args) === null)))) {
    return null;
  } else {
    const sn = al_at(arec, 0n);
    const tps = al_at(arec, 1n);
    const fty = al_at(arec, 2n);
    if ((tps === null)) {
      return fty;
    } else {
      const vt = xaeT18bInferTy(head(args), env, tpset, ctx);
      if ((pairp(vt) &&
        symbolp(head(vt)) &&
        al_equal(stringDowncase(al_str(head(vt))), sn) &&
        (xaeProperListLenLoop(tail(vt), 0n) === xaeProperListLenLoop(tps, 0n)))) {
        return xaeT15SubstMany(fty, xaeT18bZipBinds(tps, tail(vt), new Map()));
      } else {
        return null;
      }
    }
  }
}

/** Infers the return type of a call to a top-level typed `def`. */
// local
function xaeT18bInferFnCall(sig: unknown, args: unknown, env: unknown, tpset: unknown, ctx: unknown): unknown {
  const tps = al_at(sig, 1n);
  const rty = al_at(sig, 4n);
  if ((rty === null)) {
    return null;
  } else if ((tps === null)) {
    return rty;
  } else {
    const ftpset = xaeTparamSet(tps, new Map());
    const atys = xaeT18bInferList(args, env, tpset, ctx, null);
    const [ok, b] = xaeT15MatchTyList(al_at(sig, 3n), atys, ftpset, al_at(ctx, 0n), new Map());
    if ((al_truthy(ok) && al_truthy(xaeT12sSubsetMapP(tps, b)))) {
      return xaeT15SubstMany(rty, b);
    } else {
      return null;
    }
  }
}

/** Looks up each type parameter in `b`, preserving order. */
// local
function xaeT18bLookupTps(tps: unknown, b: unknown, acc: unknown): unknown {
  if ((!pairp(tps))) {
    return reverse(acc);
  } else {
    return xaeT18bLookupTps(tail(tps), b, cons((b.get(head(tps)) ?? null), acc));
  }
}

/** Infers raw types across an argument list. */
// local
function xaeT18bInferList(es: unknown, env: unknown, tpset: unknown, ctx: unknown, acc: unknown): unknown {
  if ((!pairp(es))) {
    return reverse(acc);
  } else {
    return xaeT18bInferList(tail(es), env, tpset, ctx, cons(xaeT18bInferTy(head(es), env, tpset, ctx), acc));
  }
}

/** Infers the type of the last expression in a sequence. */
// local
function xaeT18bInferSeq(es: unknown, env: unknown, tpset: unknown, ctx: unknown): unknown {
  if ((!pairp(es))) {
    return null;
  } else if ((tail(es) === null)) {
    return xaeT18bInferTy(head(es), env, tpset, ctx);
  } else {
    return xaeT18bInferSeq(tail(es), env, tpset, ctx);
  }
}

/** Extends `env` with raw types from `let`/`let*`/`par-let` bindings. */
// local
function xaeT18bBindLetEnv(bnds: unknown, outer: unknown, cur: unknown, isStar: boolean, tpset: unknown, ctx: unknown): unknown {
  if ((!pairp(bnds))) {
    return cur;
  } else {
    const b = head(bnds);
    const renv = (al_truthy(isStar) ? cur : outer);
    if ((!(pairp(b) && pairp(tail(b))))) {
      return xaeT18bBindLetEnv(tail(bnds), outer, cur, isStar, tpset, ctx);
    } else {
      const lhs = head(b);
      if ((pairp(lhs) && symbolp(head(lhs)) && (!(head(lhs) === null)) && pairp(tail(lhs)))) {
        return xaeT18bBindLetEnv(tail(bnds), outer, mapPut(cur, stringDowncase(al_str(head(lhs))), head(tail(lhs))), isStar, tpset, ctx);
      } else if ((symbolp(lhs) && (!(lhs === null)))) {
        return xaeT18bBindLetEnv(tail(bnds), outer, mapPut(cur, stringDowncase(al_str(lhs)), xaeT18bInferTy(head(tail(b)), renv, tpset, ctx)), isStar, tpset, ctx);
      } else {
        return xaeT18bBindLetEnv(tail(bnds), outer, cur, isStar, tpset, ctx);
      }
    }
  }
}

/** Extends `env` with parameter types from a `((x T) ...)` parameter list (untyped params shadow with `nil`). */
// local
function xaeT18bBindParamsEnv(ps: unknown, env: unknown): unknown {
  if ((!pairp(ps))) {
    return env;
  } else {
    const p = head(ps);
    if ((pairp(p) && symbolp(head(p)) && (!(head(p) === null)) && pairp(tail(p)))) {
      return xaeT18bBindParamsEnv(tail(ps), mapPut(env, stringDowncase(al_str(head(p))), head(tail(p))));
    } else if ((symbolp(p) && (!(p === null)))) {
      return xaeT18bBindParamsEnv(tail(ps), mapPut(env, stringDowncase(al_str(p)), null));
    } else {
      return xaeT18bBindParamsEnv(tail(ps), env);
    }
  }
}

/** Checks whether generic type variable `tp` is constrained by trait `want-tr` (directly or via supertrait). */
// local
function xaeT18bTpHasTraitP(tp: string, wantTr: string, cns: unknown, wcons: unknown, smap: unknown): boolean {
  return al_or(
    xaeT18bTraitsCoverP(xaeTconTraitsOf(cns, tp), wantTr, smap, 0n),
    () => xaeT18bWconsCoverP(wcons, tp, wantTr, smap)
  );
}

/** True when any trait in `trs` equals `want` or inherits `want` as a supertrait. */
// local
function xaeT18bTraitsCoverP(trs: unknown, want: string, smap: unknown, depth: bigint): boolean {
  if (((!pairp(trs)) || (depth > 16n))) {
    return null;
  } else if (al_equal(head(trs), want)) {
    return true;
  } else {
    const trec = xaeLookupTrait(head(trs), smap);
    const sups = ((trec === null) ? null : al_at(trec, 3n));
    if (al_truthy(xaeT18bTraitsCoverP(sups, want, smap, al_wrap((depth + 1n))))) {
      return true;
    } else {
      return xaeT18bTraitsCoverP(tail(trs), want, smap, depth);
    }
  }
}

/** True when any `:where` trait constraint on bare `tp` covers `want-tr`. */
// local
function xaeT18bWconsCoverP(wcons: unknown, tp: string, wantTr: string, smap: unknown): boolean {
  if ((!pairp(wcons))) {
    return null;
  } else {
    const c = head(wcons);
    if ((al_eq(al_at(c, 0n), sym("trait")) &&
      al_truthy((() => {
        const ta = xaeT18bStripEffArgs(al_at(c, 2n));
        return (
          pairp(ta) &&
          (
            al_bool((tail(ta) === null)) &&
            (symbolp(head(ta)) && al_equal(stringDowncase(al_str(head(ta))), tp))
          )
        );
      })()) &&
      al_truthy(xaeT18bTraitsCoverP([al_at(c, 1n)], wantTr, smap, 0n)))) {
      return true;
    } else {
      return xaeT18bWconsCoverP(tail(wcons), tp, wantTr, smap);
    }
  }
}

/** Finds concrete `:where (tname tp E ...)` effect args for generic type variable `tp`, or nil if none. */
// local
function xaeT18bWconEffsOf(wcons: unknown, tp: string, tname: string): unknown {
  if ((!pairp(wcons))) {
    return null;
  } else {
    const c = head(wcons);
    if ((al_eq(al_at(c, 0n), sym("trait")) && al_equal(al_at(c, 1n), tname))) {
      const [ta, ea, _b] = xaeT18bSplitEffArgs(al_at(c, 2n));
      if ((pairp(ta) &&
        (tail(ta) === null) &&
        symbolp(head(ta)) &&
        al_equal(stringDowncase(al_str(head(ta))), tp))) {
        return cons(true, ea);
      } else {
        return xaeT18bWconEffsOf(tail(wcons), tp, tname);
      }
    } else {
      return xaeT18bWconEffsOf(tail(wcons), tp, tname);
    }
  }
}

/** Checks static `pack-dyn` rules (known receiver type, impl existence, effect variance, assoc type equality). */
// local
function xaeT18bAuditPackDyn(args: unknown, env: unknown, tpset: unknown, effset: unknown, cns: unknown, wcons: unknown, ctx: unknown): boolean {
  if ((!(pairp(args) && pairp(tail(args)) && (tail(tail(args)) === null)))) {
    return xaeRaise("Type error: pack-dyn expects (pack-dyn dyn-spec expr)");
  } else {
    const smap = al_at(ctx, 0n);
    const spec = head(args);
    const sp = xaeT18bParseDynSpec(spec);
    const tname = al_at(sp, 0n);
    const eargs = al_at(sp, 1n);
    const abinds = al_at(sp, 2n);
    const _kt = (
      (xaeLookupTrait(tname, smap) === null)
        ? xaeRaise(("Type error: unknown trait " + tname + " in a dyn type"))
        : true
    );
    const _vd = xaeT18bValidateDynType([spec], smap, tpset, effset);
    const _ea = xaeT18bAuditExpr(head(tail(args)), env, tpset, effset, cns, wcons, ctx);
    const cty0 = xaeT18bInferTy(head(tail(args)), env, tpset, ctx);
    if (((cty0 === null) || (symbolp(cty0) && al_equal(stringDowncase(al_str(cty0)), "any")))) {
      return xaeRaise(("Type error: pack-dyn needs a statically known receiver type for trait " + tname + "; annotate the operand"));
    } else {
      const cty = xaeExpandType(cty0, smap, tpset, new Map(), new Map());
      if ((symbolp(cty) && tpset.has(stringDowncase(al_str(cty))))) {
        const tp = stringDowncase(al_str(cty));
        if ((!(al_truthy(xaeT18bTpHasTraitP(tp, tname, cns, wcons, smap))))) {
          return xaeRaise(("Type error: type " + tp + " does not implement trait " + tname));
        } else {
          const wres = xaeT18bWconEffsOf(wcons, tp, tname);
          if ((wres === null)) {
            return true;
          } else {
            const eps = xaeT18bTraitEps(tname, smap);
            const vars = xaeT18bTraitVars(tname, smap);
            const want = xaeProperListLenLoop(eps, 0n);
            const gnfs = xaeT18bNormEffList(xaeT18bPadEffs(tail(wres), want), null);
            const req = xaeT18bPadEffs(eargs, want);
            const specStr = stringDowncase(xaeFormatSexp([sym("dyn"), spec]));
            return xaeT18bChkPackEffsLoop(eps, vars, gnfs, req, tname, tp, specStr);
          }
        }
      } else {
        return xaeT18bChkPackConc(tname, spec, eargs, abinds, cty, smap);
      }
    }
  }
}

/** Checks concrete receiver type `cty` against `(dyn spec)`: impls (incl. supers), effect variance, and assoc types. */
// local
function xaeT18bChkPackConc(tname: string, spec: unknown, eargs: unknown, abinds: unknown, cty: unknown, smap: unknown): boolean {
  const cstr = stringDowncase(xaeFormatSexp(cty));
  const specStr = stringDowncase(xaeFormatSexp([sym("dyn"), spec]));
  const eps = xaeT18bTraitEps(tname, smap);
  const vars = xaeT18bTraitVars(tname, smap);
  const padded = xaeT18bPadEffs(eargs, xaeProperListLenLoop(eps, 0n));
  const effs = xaeT18bEffOf(tname, [cty], smap, 0n);
  if ((effs === null)) {
    return xaeRaise(("Type error: type " + cstr + " does not implement trait " + tname));
  } else {
    xaeT18bChkPackEffsLoop(eps, vars, tail(effs), padded, tname, cstr, specStr);
    xaeT18bChkPackSupers(xaeT18bDfsTraits(tname, smap), cty, cstr, smap);
    return xaeT18bChkPackAssocs(abinds, xaeT18bAllDynAssocs(tname, smap), tname, cty, cstr, specStr, smap);
  }
}

/** Checks that concrete type `cty` implements every supertrait in `trs`. */
// local
function xaeT18bChkPackSupers(trs: unknown, cty: unknown, cstr: string, smap: unknown): boolean {
  if ((!pairp(trs))) {
    return true;
  } else if ((xaeT18bFindImplEntry(head(trs), [cty], smap) === null)) {
    return xaeRaise(("Type error: type " + cstr + " does not implement trait " + head(trs)));
  } else {
    return xaeT18bChkPackSupers(tail(trs), cty, cstr, smap);
  }
}

/** Checks every `(= (A) T)` binding in `abinds` matches `cty`'s impl binding for `A`. */
// local
function xaeT18bChkPackAssocs(abinds: unknown, amap: unknown, tname: string, cty: unknown, cstr: string, specStr: string, smap: unknown): boolean {
  if ((!pairp(abinds))) {
    return true;
  } else {
    const anm = head(head(abinds));
    const reqTy = xaeExpandType(tail(head(abinds)), smap, new Map(), new Map(), new Map());
    const otr = al_map_get_or(amap, anm, tname);
    const hit = xaeT18bFindImplEntry(otr, [cty], smap);
    const rawGot = ((hit === null) ? null : ((al_at(hit, 2n)).get(anm) ?? null));
    if ((rawGot === null)) {
      return xaeT18bChkPackAssocs(tail(abinds), amap, tname, cty, cstr, specStr, smap);
    } else {
      const subGot = xaeT15SubstMany(rawGot, al_at(hit, 1n));
      const gotTy = xaeExpandType(subGot, smap, new Map(), new Map(), new Map());
      const gs = stringDowncase(xaeFormatSexp(gotTy));
      const rs = stringDowncase(xaeFormatSexp(reqTy));
      if ((!(al_equal(gs, rs)))) {
        return xaeRaise(("Type error: pack-dyn: impl " + tname + " for " + cstr + " binds " + anm + " to " + gs + ", but " + specStr + " requires " + rs));
      } else {
        return xaeT18bChkPackAssocs(tail(abinds), amap, tname, cty, cstr, specStr, smap);
      }
    }
  }
}

/** Checks concrete `:where (Tr ... E ...)` effect bounds on a call to a constrained generic `fnm`. */
// local
function xaeT18bAuditWhereCall(fnm: string, sig: unknown, args: unknown, env: unknown, tpset: unknown, ctx: unknown): boolean {
  const wcons = al_at(sig, 6n);
  if ((wcons === null)) {
    return true;
  } else {
    const smap = al_at(ctx, 0n);
    const ftps = al_at(sig, 1n);
    const ftpset = xaeTparamSet(ftps, new Map());
    const atys = xaeT18bInferList(args, env, tpset, ctx, null);
    const [ok, b] = xaeT15MatchTyList(al_at(sig, 3n), atys, ftpset, smap, new Map());
    if ((!al_truthy(ok))) {
      return true;
    } else {
      return xaeT18bChkWhereList(wcons, b, fnm, tpset, smap);
    }
  }
}

/** Walks `:where` constraints checking each trait constraint whose target types are concrete against concrete `E`. */
// local
function xaeT18bChkWhereList(wcons: unknown, binds: unknown, fnm: string, outerTpset: unknown, smap: unknown): boolean {
  if ((!pairp(wcons))) {
    return true;
  } else {
    const c = head(wcons);
    if (al_eq(al_at(c, 0n), sym("trait"))) {
      const [targs, eargs, _b] = xaeT18bSplitEffArgs(al_at(c, 2n));
      const tr = al_at(c, 1n);
      const eps = xaeT18bTraitEps(tr, smap);
      const vars = xaeT18bTraitVars(tr, smap);
      if (pairp(eps)) {
        const stargs = xaeT15SubstManyList(targs, binds, null);
        const ctys = xaeT18bExpandTyList(stargs, smap, outerTpset, null);
        if (al_truthy(xaeT18bAllConcTysP(ctys, outerTpset))) {
          const padded = xaeT18bPadEffs(eargs, xaeProperListLenLoop(eps, 0n));
          const effs = xaeT18bEffOf(tr, ctys, smap, 0n);
          const cstr = (
            (pairp(ctys) && (tail(ctys) === null))
              ? stringDowncase(xaeFormatSexp(head(ctys)))
              : stringDowncase(xaeFormatSexp(ctys))
          );
          if ((effs === null)) {
            true;
          } else {
            xaeT18bChkWhereEffsLoop(eps, vars, tail(effs), padded, tr, cstr, fnm);
          }
        } else {
          true;
        }
      } else {
        true;
      }
    } else {
      true;
    }
    return xaeT18bChkWhereList(tail(wcons), binds, fnm, outerTpset, smap);
  }
}

/** Expands aliases across a list of types for concrete `:where` checking. */
// local
function xaeT18bExpandTyList(xs: unknown, smap: unknown, tpset: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return reverse(acc);
  } else {
    return xaeT18bExpandTyList(tail(xs), smap, tpset, cons(xaeExpandType(head(xs), smap, tpset, new Map(), new Map()), acc));
  }
}

/** True when every type in `xs` is non-nil and not an open type parameter in `tpset`. */
// local
function xaeT18bAllConcTysP(xs: unknown, tpset: unknown): boolean {
  if ((!pairp(xs))) {
    return true;
  } else if (((head(xs) === null) || (symbolp(head(xs)) && tpset.has(stringDowncase(al_str(head(xs))))))) {
    return null;
  } else {
    return xaeT18bAllConcTysP(tail(xs), tpset);
  }
}

/** Conservatively shadows pattern-bound variable symbols in `env` so a match arm body never inherits a shadowed outer type. */
// local
function xaeT18bShadowPat(pat: unknown, env: unknown): unknown {
  if ((symbolp(pat) && (!(pat === null)))) {
    const s = stringDowncase(al_str(pat));
    if ((al_equal(s, "_") || al_equal(s, "t") || al_equal(s, "nil") || al_truthy(xaeT15KwSymP(s)))) {
      return env;
    } else {
      return mapPut(env, s, null);
    }
  } else if ((!(pairp(pat) && symbolp(head(pat)) && (!(head(pat) === null))))) {
    return env;
  } else {
    const hn = stringDowncase(al_str(head(pat)));
    if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
      return env;
    } else if ((al_equal(hn, ":") && pairp(tail(pat)))) {
      return xaeT18bShadowPat(head(tail(pat)), env);
    } else if (al_equal(hn, "record")) {
      const it = xaeT18RecExtractItems(tail(pat), null, null);
      return xaeT18bShadowPatList(tail(it), xaeT18bShadowPatList(head(it), env));
    } else {
      return xaeT18bShadowPatList(tail(pat), env);
    }
  }
}

/** Applies `xae-t18b-shadow-pat` across a list of sub-patterns or binder symbols. */
// local
function xaeT18bShadowPatList(ps: unknown, env: unknown): unknown {
  if ((!pairp(ps))) {
    return env;
  } else {
    return xaeT18bShadowPatList(tail(ps), xaeT18bShadowPat(head(ps), env));
  }
}

/** Audits `if-some`/`when-some` bindings and branches in `xae-t18b-audit-expr`, peeling `(? T)` on bound values. */
// local
function xaeT18bAuditSome(h: string, args: unknown, env: unknown, tpset: unknown, effset: unknown, cns: unknown, wcons: unknown, ctx: unknown): boolean {
  if ((!(pairp(args) && pairp(tail(args))))) {
    return true;
  } else {
    const sp = xaeT18ParseSome(h, args);
    const env2 = xaeT18bAuditSomeBnds(al_at(sp, 0n), env, tpset, effset, cns, wcons, ctx);
    if (al_equal(h, "if-some")) {
      xaeT18bAuditExpr(al_at(sp, 1n), env2, tpset, effset, cns, wcons, ctx);
      if (al_truthy(al_at(sp, 2n))) {
        return xaeT18bAuditExpr(al_at(sp, 3n), env, tpset, effset, cns, wcons, ctx);
      } else {
        return true;
      }
    } else {
      return xaeT18bAuditExprs(al_at(sp, 1n), env2, tpset, effset, cns, wcons, ctx);
    }
  }
}

/** Audits sequential `if-some`/`when-some` bindings and extends `env` with non-nil inferred or declared types. */
// local
function xaeT18bAuditSomeBnds(bnds: unknown, env: unknown, tpset: unknown, effset: unknown, cns: unknown, wcons: unknown, ctx: unknown): unknown {
  if ((!pairp(bnds))) {
    return env;
  } else {
    const b = head(bnds);
    const var_ = stringDowncase(al_str(al_at(b, 0n)));
    const dty = al_at(b, 1n);
    const init = al_at(b, 2n);
    const _a = ((dty === null) ? true : xaeT18bAuditTyExpr(dty, al_at(ctx, 0n), tpset, effset));
    const _e = xaeT18bAuditExpr(init, env, tpset, effset, cns, wcons, ctx);
    const ity = ((!(dty === null)) ? dty : xaeT18bInferTy(init, env, tpset, ctx));
    const nt = (
      (pairp(ity) &&
        symbolp(head(ity)) &&
        (!(head(ity) === null)) &&
        al_equal(stringDowncase(al_str(head(ity))), "?") &&
        pairp(tail(ity)))
        ? head(tail(ity))
        : ity
    );
    return xaeT18bAuditSomeBnds(tail(bnds), mapPut(env, var_, nt), tpset, effset, cns, wcons, ctx);
  }
}

/** Audits `if-match`/`when-match` scrutinee, pattern opacity, record defaults, and branches. */
// local
function xaeT18bAuditIfmatch(h: string, args: unknown, env: unknown, tpset: unknown, effset: unknown, cns: unknown, wcons: unknown, ctx: unknown): boolean {
  if ((!(pairp(args) && pairp(tail(args)) && pairp(tail(tail(args)))))) {
    return true;
  } else {
    const sp = xaeT18ParseIfmatch(h, args);
    const pat = al_at(sp, 0n);
    const scrut = al_at(sp, 1n);
    const _s = xaeT18bAuditExpr(scrut, env, tpset, effset, cns, wcons, ctx);
    const sty = xaeT18bInferTy(scrut, env, tpset, ctx);
    const _op = xaeT18bChkPatOpaque(pat, sty, 1n, al_at(ctx, 0n), tpset, ctx);
    const _df = xaeT18WalkPatDflts(
      pat,
      ((de) => {
        return xaeT18bAuditExpr(de, env, tpset, effset, cns, wcons, ctx);
      })
    );
    const env2 = xaeT18bShadowPat(pat, env);
    if (al_equal(h, "if-match")) {
      xaeT18bAuditExpr(al_at(sp, 2n), env2, tpset, effset, cns, wcons, ctx);
      if (al_truthy(al_at(sp, 3n))) {
        return xaeT18bAuditExpr(al_at(sp, 4n), env, tpset, effset, cns, wcons, ctx);
      } else {
        return true;
      }
    } else {
      return xaeT18bAuditExprs(al_at(sp, 2n), env2, tpset, effset, cns, wcons, ctx);
    }
  }
}

/**
 * Walks one expression checking `(pack-dyn ...)`, forged `|__struct_ dyn:...|` tags (quoted or quasiquoted data
 * included, as the compiler's `xa-trdyn-chk-forge`), opacity, `:where` calls, nested `(dyn ...)` and quasiquote holes.
 */
// local
function xaeT18bAuditExpr(e: unknown, env: unknown, tpset: unknown, effset: unknown, cns: unknown, wcons: unknown, ctx: unknown): boolean {
  if (vecp(e)) {
    if (al_truthy(xaeT18bHasForgedDynP(e))) {
      return xaeRaise("Type error: dyn values are built only by pack-dyn");
    } else {
      return true;
    }
  } else if ((!(pairp(e) && al_truthy(xaeCaseProperP(e))))) {
    return true;
  } else {
    const hd = head(e);
    const args = tail(e);
    if ((!(symbolp(hd) && (!(hd === null))))) {
      return xaeT18bAuditExprs(e, env, tpset, effset, cns, wcons, ctx);
    } else {
      const h = stringDowncase(al_str(hd));
      if ((al_equal(h, "quote") || al_equal(h, "quasiquote"))) {
        if (al_truthy(xaeT18bHasForgedDynP(args))) {
          return xaeRaise("Type error: dyn values are built only by pack-dyn");
        } else if (al_equal(h, "quasiquote")) {
          return xaeT18bAuditExprs(xaeT12QqCode(e), env, tpset, effset, cns, wcons, ctx);
        } else {
          return true;
        }
      } else if (al_equal(h, "__xa_vec_lit")) {
        if (al_truthy(xaeT18bHasForgedDynP(args))) {
          return xaeRaise("Type error: dyn values are built only by pack-dyn");
        } else {
          return true;
        }
      } else if (al_equal(h, "pack-dyn")) {
        return xaeT18bAuditPackDyn(args, env, tpset, effset, cns, wcons, ctx);
      } else if ((al_equal(h, "vec") &&
        pairp(args) &&
        pairp(head(args)) &&
        symbolp(head(head(args))) &&
        al_equal(stringDowncase(al_str(head(head(args)))), "quote") &&
        pairp(tail(head(args))) &&
        symbolp(head(tail(head(args)))) &&
        al_truthy(xaeStrPfxP(stringDowncase(al_str(head(tail(head(args))))), "__struct_ dyn:")))) {
        return xaeRaise("Type error: dyn values are built only by pack-dyn");
      } else if ((al_equal(h, "let") || al_equal(h, "let*") || al_equal(h, "par-let"))) {
        if (pairp(args)) {
          const env2 = xaeT18bAuditLetBnds(head(args), env, env, al_equal(h, "let*"), tpset, effset, cns, wcons, ctx);
          return xaeT18bAuditExprs(tail(args), env2, tpset, effset, cns, wcons, ctx);
        } else {
          return true;
        }
      } else if (al_equal(h, "lambda")) {
        return xaeT18bAuditLambda(args, env, tpset, effset, cns, wcons, ctx);
      } else if ((al_equal(h, "bind") || al_equal(h, "mv-let"))) {
        if ((pairp(args) && pairp(tail(args)))) {
          xaeT18bAuditParamTys(head(args), al_at(ctx, 0n), tpset, effset);
          xaeT18bAuditExpr(head(tail(args)), env, tpset, effset, cns, wcons, ctx);
          return xaeT18bAuditExprs(tail(tail(args)), xaeT18bBindParamsEnv(head(args), env), tpset, effset, cns, wcons, ctx);
        } else {
          return true;
        }
      } else if (al_equal(h, "cond")) {
        return xaeT18bAuditCond(args, env, tpset, effset, cns, wcons, ctx);
      } else if (al_equal(h, "case")) {
        if (pairp(args)) {
          xaeT18bAuditExpr(head(args), env, tpset, effset, cns, wcons, ctx);
          return xaeT18bAuditCaseCls(tail(args), env, tpset, effset, cns, wcons, ctx);
        } else {
          return true;
        }
      } else if (al_equal(h, "match")) {
        if (pairp(args)) {
          const _s = xaeT18bAuditExpr(head(args), env, tpset, effset, cns, wcons, ctx);
          const sty = xaeT18bInferTy(head(args), env, tpset, ctx);
          return xaeT18bAuditMatchCls(tail(args), sty, 1n, env, tpset, effset, cns, wcons, ctx);
        } else {
          return true;
        }
      } else if (al_equal(h, "recv-match")) {
        return xaeT18bAuditMatchCls(args, null, 1n, env, tpset, effset, cns, wcons, ctx);
      } else if ((al_equal(h, "if-some") || al_equal(h, "when-some"))) {
        return xaeT18bAuditSome(h, args, env, tpset, effset, cns, wcons, ctx);
      } else if ((al_equal(h, "if-match") || al_equal(h, "when-match"))) {
        return xaeT18bAuditIfmatch(h, args, env, tpset, effset, cns, wcons, ctx);
      } else {
        xaeT18bAuditExprs(args, env, tpset, effset, cns, wcons, ctx);
        xaeT18bChkBiOpaque(h, args, env, tpset, ctx);
        if (((!env.has(h)) && (al_at(ctx, 1n)).has(h))) {
          return xaeT18bAuditWhereCall(h, ((al_at(ctx, 1n)).get(h) ?? null), args, env, tpset, ctx);
        } else {
          return true;
        }
      }
    }
  }
}

/** Audits a sequence of expressions. */
// local
function xaeT18bAuditExprs(es: unknown, env: unknown, tpset: unknown, effset: unknown, cns: unknown, wcons: unknown, ctx: unknown): boolean {
  if ((!pairp(es))) {
    return true;
  } else {
    xaeT18bAuditExpr(head(es), env, tpset, effset, cns, wcons, ctx);
    return xaeT18bAuditExprs(tail(es), env, tpset, effset, cns, wcons, ctx);
  }
}

/** Audits `let`/`let*`/`par-let` binding annotations and initializers, returning the extended type env. */
// local
function xaeT18bAuditLetBnds(bnds: unknown, outer: unknown, cur: unknown, isStar: boolean, tpset: unknown, effset: unknown, cns: unknown, wcons: unknown, ctx: unknown): unknown {
  if ((!pairp(bnds))) {
    return cur;
  } else {
    const b = head(bnds);
    const renv = (al_truthy(isStar) ? cur : outer);
    if ((!(pairp(b) && pairp(tail(b))))) {
      return xaeT18bAuditLetBnds(tail(bnds), outer, cur, isStar, tpset, effset, cns, wcons, ctx);
    } else {
      const lhs = head(b);
      if ((pairp(lhs) && pairp(tail(lhs)))) {
        xaeT18bAuditTyExpr(head(tail(lhs)), al_at(ctx, 0n), tpset, effset);
      } else {
        true;
      }
      xaeT18bAuditExprs(tail(b), renv, tpset, effset, cns, wcons, ctx);
      const next = ((pairp(lhs) && symbolp(head(lhs)) && (!(head(lhs) === null)) && pairp(tail(lhs))) ? mapPut(cur, stringDowncase(al_str(head(lhs))), head(tail(lhs))) : ((symbolp(lhs) && (!(lhs === null))) ? mapPut(cur, stringDowncase(al_str(lhs)), xaeT18bInferTy(head(tail(b)), renv, tpset, ctx)) : cur));
      return xaeT18bAuditLetBnds(tail(bnds), outer, next, isStar, tpset, effset, cns, wcons, ctx);
    }
  }
}

/** Audits a `lambda` form's parameter/return type annotations and body expressions. */
// local
function xaeT18bAuditLambda(args: unknown, env: unknown, tpset: unknown, effset: unknown, cns: unknown, wcons: unknown, ctx: unknown): boolean {
  if ((!pairp(args))) {
    return true;
  } else {
    const ps = head(args);
    const after = tail(args);
    const hasRet = xaeReturnArrowP(after);
    const body = (al_truthy(hasRet) ? tail(tail(after)) : after);
    xaeT18bAuditParamTys(ps, al_at(ctx, 0n), tpset, effset);
    if (al_truthy(hasRet)) {
      xaeT18bAuditTyExpr(head(tail(after)), al_at(ctx, 0n), tpset, effset);
    } else {
      true;
    }
    return xaeT18bAuditExprs(body, xaeT18bBindParamsEnv(ps, env), tpset, effset, cns, wcons, ctx);
  }
}

/** Audits `cond` clause lists. */
// local
function xaeT18bAuditCond(cls: unknown, env: unknown, tpset: unknown, effset: unknown, cns: unknown, wcons: unknown, ctx: unknown): boolean {
  if ((!pairp(cls))) {
    return true;
  } else {
    if (pairp(head(cls))) {
      xaeT18bAuditExprs(head(cls), env, tpset, effset, cns, wcons, ctx);
    } else {
      true;
    }
    return xaeT18bAuditCond(tail(cls), env, tpset, effset, cns, wcons, ctx);
  }
}

/** Audits `case` clause bodies. */
// local
function xaeT18bAuditCaseCls(cls: unknown, env: unknown, tpset: unknown, effset: unknown, cns: unknown, wcons: unknown, ctx: unknown): boolean {
  if ((!pairp(cls))) {
    return true;
  } else {
    if (pairp(head(cls))) {
      xaeT18bAuditExprs(tail(head(cls)), env, tpset, effset, cns, wcons, ctx);
    } else {
      true;
    }
    return xaeT18bAuditCaseCls(tail(cls), env, tpset, effset, cns, wcons, ctx);
  }
}

/** Audits `match` / `recv-match` clause patterns (for dyn opacity), record defaults, guards, and bodies. */
// local
function xaeT18bAuditMatchCls(cls: unknown, sty: unknown, armIdx: bigint, env: unknown, tpset: unknown, effset: unknown, cns: unknown, wcons: unknown, ctx: unknown): boolean {
  if ((!pairp(cls))) {
    return true;
  } else {
    const cl = head(cls);
    if (pairp(cl)) {
      const pat = head(cl);
      const _op = xaeT18bChkPatOpaque(pat, sty, armIdx, al_at(ctx, 0n), tpset, ctx);
      const _df = xaeT18WalkPatDflts(
        pat,
        ((de) => {
          return xaeT18bAuditExpr(de, env, tpset, effset, cns, wcons, ctx);
        })
      );
      const aenv = xaeT18bShadowPat(pat, env);
      const rest = tail(cl);
      if ((pairp(rest) &&
        symbolp(head(rest)) &&
        al_equal(stringDowncase(al_str(head(rest))), ":when") &&
        pairp(tail(rest)))) {
        xaeT18bAuditExpr(head(tail(rest)), aenv, tpset, effset, cns, wcons, ctx);
        xaeT18bAuditExprs(tail(tail(rest)), aenv, tpset, effset, cns, wcons, ctx);
      } else {
        xaeT18bAuditExprs(rest, aenv, tpset, effset, cns, wcons, ctx);
      }
    } else {
      true;
    }
    return xaeT18bAuditMatchCls(tail(cls), sty, al_wrap((armIdx + 1n)), env, tpset, effset, cns, wcons, ctx);
  }
}

/** Audits parameter type annotations in `((x T) ...)` for nested `(dyn ...)` types. */
// local
function xaeT18bAuditParamTys(ps: unknown, smap: unknown, tpset: unknown, effset: unknown): boolean {
  if ((!pairp(ps))) {
    return true;
  } else {
    const p = head(ps);
    if ((pairp(p) && pairp(tail(p)))) {
      xaeT18bAuditTyExpr(head(tail(p)), smap, tpset, effset);
    } else {
      true;
    }
    return xaeT18bAuditParamTys(tail(ps), smap, tpset, effset);
  }
}

/** Audits one top-level `def` or impl method form under extra `tpset`/`effset`/`cns`/`wcons`. */
// local
function xaeT18bAuditDef(f: unknown, extraTpset: unknown, extraEffset: unknown, extraCns: unknown, extraWcons: unknown, ctx: unknown): boolean {
  if (((!pairp(tail(f))) || (!pairp(tail(tail(f)))) || (!pairp(tail(tail(tail(f))))))) {
    return true;
  } else {
    const smap = al_at(ctx, 0n);
    const hinfo = xaeParseFnHdr(head(tail(f)));
    const tpset = mapMerge(extraTpset, al_at(hinfo, 2n));
    const effset = mapMerge(extraEffset, al_at(hinfo, 4n));
    const cns = append(extraCns, al_at(hinfo, 5n));
    const wcons = append(extraWcons, al_vec_get_or(hinfo, 6n, null));
    const ps = nth(2n, f);
    const after = tail(tail(tail(f)));
    const hasRet = xaeReturnArrowP(after);
    const after1 = (al_truthy(hasRet) ? tail(tail(after)) : after);
    const hasCap = (pairp(after1) ? (pairp(tail(after1)) ? xaeTraitCapFormP(head(after1)) : null) : null);
    const rem = (al_truthy(hasCap) ? tail(after1) : after1);
    const cinfo = xaeSplitContractsLoop(rem, null, null, null);
    const env0 = xaeT18bBindParamsEnv(ps, new Map());
    const fnm = stringDowncase(al_str(al_at(hinfo, 0n)));
    const ctx1 = mapPut(ctx, 4n, fnm);
    xaeT18bAuditParamTys(ps, smap, tpset, effset);
    if (al_truthy(hasRet)) {
      xaeT18bAuditTyExpr(head(tail(after)), smap, tpset, effset);
    } else {
      true;
    }
    return xaeT18bAuditExprs(al_at(cinfo, 3n), env0, tpset, effset, cns, wcons, ctx1);
  }
}

/** Audits one top-level form for Wave-T18B static rules (`dyn` object safety in decls, `pack-dyn`, `:where` effects). */
// local
function xaeT18bAuditTop(f: unknown, ctx: unknown): boolean {
  if ((!(pairp(f) && symbolp(head(f)) && (!(head(f) === null))))) {
    return xaeT18bAuditExpr(f, new Map(), new Map(), new Map(), null, null, ctx);
  } else {
    const h = stringDowncase(al_str(head(f)));
    const smap = al_at(ctx, 0n);
    if (al_equal(h, "progn")) {
      return xaeT18bAuditForms(tail(f), ctx);
    } else if ((al_equal(h, "struct") || al_equal(h, "defstruct"))) {
      const hi = xaeParseTypeHdr(head(tail(f)), "Struct error");
      const tpset = xaeTparamSet(al_at(hi, 2n), new Map());
      const effset = xaeEvarEffps(al_at(hi, 2n), new Map());
      return xaeT18bAuditTyList(tail(tail(f)), smap, tpset, effset);
    } else if (al_equal(h, "data")) {
      const hi = xaeParseTypeHdr(head(tail(f)), "Data error");
      const tpset = xaeTparamSet(al_at(hi, 2n), new Map());
      const effset = xaeEvarEffps(al_at(hi, 2n), new Map());
      return xaeT18bAuditTyList(tail(tail(f)), smap, tpset, effset);
    } else if (al_equal(h, "type")) {
      if ((pairp(tail(f)) && pairp(tail(tail(f))))) {
        const hi = xaeParseTypeAliasHdr(head(tail(f)));
        const tps = al_at(hi, 2n);
        const tpset = xaeTparamSet(tps, new Map());
        const effset = xaeEvarEffps(tps, new Map());
        return xaeT18bAuditTyExpr(nth(2n, f), smap, tpset, effset);
      } else {
        return true;
      }
    } else if (al_equal(h, "trait")) {
      return true;
    } else if (al_equal(h, "impl")) {
      return xaeT18bAuditImpl(tail(f), ctx);
    } else if (al_truthy(xaeImplDefHeadP(head(f)))) {
      return xaeT18bAuditDef(f, new Map(), new Map(), null, null, ctx);
    } else if ((al_equal(h, "export") ||
      al_equal(h, "extern-c") ||
      al_equal(h, "export-c") ||
      al_equal(h, "defmacro") ||
      al_equal(h, "__xa_mod_priv_meta") ||
      al_equal(h, "__xa_type_meta"))) {
      return true;
    } else {
      return xaeT18bAuditExpr(f, new Map(), new Map(), new Map(), null, null, ctx);
    }
  }
}

/** Audits all method definitions inside an `impl` form under its impl-level type/effect parameters and constraints. */
// local
function xaeT18bAuditImpl(args: unknown, ctx: unknown): boolean {
  if ((!pairp(args))) {
    return true;
  } else {
    const smap = al_at(ctx, 0n);
    const isp = (
      al_truthy(xaeT15ImplParFormP(args))
        ? al_bool((!(al_truthy(xaeImplPlainHdrP(head(args), smap)))))
        : null
    );
    const items = (al_truthy(isp) ? tail(tail(args)) : tail(args));
    if (al_truthy(isp)) {
      const [tps, eps, cns, wcons] = xaeParseFnTparamsLoop(head(args), "impl", new Map(), null, null, null);
      const tpset = xaeTparamSet(tps, new Map());
      const effset = xaeTparamSet(eps, new Map());
      const cns2 = xaeT15MergeUnaryWcons(wcons, tpset, cns);
      return xaeT18bAuditImplItems(items, tpset, effset, cns2, wcons, ctx);
    } else {
      return xaeT18bAuditImplItems(items, new Map(), new Map(), null, null, ctx);
    }
  }
}

/** Audits each `(def ...)` and `(:type ...)` entry inside an `impl` block. */
// local
function xaeT18bAuditImplItems(items: unknown, tpset: unknown, effset: unknown, cns: unknown, wcons: unknown, ctx: unknown): boolean {
  if ((!pairp(items))) {
    return true;
  } else {
    const it = head(items);
    if ((pairp(it) && al_truthy(xaeImplDefHeadP(head(it))))) {
      xaeT18bAuditDef(it, tpset, effset, cns, wcons, ctx);
    } else if ((al_truthy(xaeT15AssocFormP(it)) && (xaeProperListLenLoop(it, 0n) === 3n))) {
      xaeT18bAuditTyExpr(nth(2n, it), al_at(ctx, 0n), tpset, effset);
    } else {
      true;
    }
    return xaeT18bAuditImplItems(tail(items), tpset, effset, cns, wcons, ctx);
  }
}

/** Audits every top-level form in `forms`. */
// local
function xaeT18bAuditForms(forms: unknown, ctx: unknown): boolean {
  if ((!pairp(forms))) {
    return true;
  } else {
    xaeT18bAuditTop(head(forms), ctx);
    return xaeT18bAuditForms(tail(forms), ctx);
  }
}

/** Registers both plain and generic struct constructors into `smap` for Wave-T15 raw type inference. */
export function xaeT18bRegStructCtor(f: unknown, smap: unknown): unknown {
  const hdr = head(tail(f));
  if ((symbolp(hdr) && (!(hdr === null)))) {
    const sn = stringDowncase(al_str(hdr));
    const mp = xaeSplitModPrefix(sn);
    const mk = (head(mp) + "make-" + tail(mp));
    return mapPut(smap, stringToSymbol(("__t15_ctor:" + mk)), stringToSymbol(sn));
  } else if ((pairp(hdr) && symbolp(head(hdr)) && (!(head(hdr) === null)))) {
    const hi = xaeParseTypeHdr(hdr, "Struct error");
    const sn = al_at(hi, 0n);
    const tps = al_at(hi, 2n);
    const mp = xaeSplitModPrefix(sn);
    const mk = (head(mp) + "make-" + tail(mp));
    const rfs = xaeDefstructRawFields(tail(tail(f)), xaeTparamSet(tps, new Map()), smap);
    const ftys = xaeT18bStructFtys(rfs, null);
    return mapPut(smap, stringToSymbol(("__t15_gctor:" + mk)), [sn, tps, ftys]);
  } else {
    return smap;
  }
}

/** Infers an instantiated generic struct type for `(make-S arg ...)` during Wave-T15 raw type inference. */
export function xaeT18bInferT15Gctor(grec: unknown, args: unknown, env: unknown, ctx: unknown): unknown {
  const sn = al_at(grec, 0n);
  const tps = al_at(grec, 1n);
  const ftys = al_at(grec, 2n);
  const ctpset = xaeTparamSet(tps, new Map());
  const atys = xaeT15InferArgTys(args, env, ctx, null);
  const [ok, b] = xaeT15MatchTyList(ftys, atys, ctpset, al_at(ctx, 0n), new Map());
  if ((al_truthy(ok) && al_truthy(xaeT12sSubsetMapP(tps, b)))) {
    return cons(stringToSymbol(sn), xaeT18bLookupTps(tps, b, null));
  } else {
    return null;
  }
}

/** Post-load Wave-T18B static audit over `forms` once all traits and impls are registered in `smap`. */
export function xaeT18bAuditProgram(forms: unknown, smap: unknown): boolean {
  if ((!(al_truthy(xaeT18bProgNeedsAuditP(forms, smap))))) {
    return true;
  } else {
    return xaeT18bAuditForms(forms, xaeT18bCollectCtx(forms, smap));
  }
}

/**
 * Constraint entries `#(trait param-index)` of a definition's `:where` clause that determine an effect variable
 * of its capability clause: the constraint's first type argument must be the declared type of a parameter
 * (index -1 when none is, so the call is charged the trait's upper bound).
 */
export function xaeT18bCapsWspec(wcons: unknown, params: unknown, effset: unknown, acc: unknown): unknown {
  if ((!pairp(wcons))) {
    return reverse(acc);
  } else {
    const c = head(wcons);
    if ((vecp(c) &&
      al_eq(al_at(c, 0n), sym("trait")) &&
      pairp(al_at(c, 2n)) &&
      al_truthy(xaeCapsMentionsP(tail(al_at(c, 2n)), effset)))) {
      return xaeT18bCapsWspec(tail(wcons), params, effset, cons(
        [stringDowncase(al_str(al_at(c, 1n))), xaeT18bParamOfType(params, head(al_at(c, 2n)), 0n)],
        acc
      ));
    } else {
      return xaeT18bCapsWspec(tail(wcons), params, effset, acc);
    }
  }
}

/** Index of the first parameter annotated exactly with type `ty`, or -1. */
export function xaeT18bParamOfType(ps: unknown, ty: unknown, i: bigint): bigint {
  if ((!pairp(ps))) {
    return -1n;
  } else if ((pairp(head(ps)) &&
    pairp(tail(head(ps))) &&
    al_equal(xaeFormatSexp(head(tail(head(ps)))), xaeFormatSexp(ty)))) {
    return i;
  } else {
    return xaeT18bParamOfType(tail(ps), ty, al_wrap((i + 1n)));
  }
}

/**
 * Capabilities the instances selected by constraint entries may use: the exact effects of the impl a concrete
 * argument selects, else the trait's upper bound (every capability any of its impls names), which bounds every
 * instance, parameterized impls included.
 */
export function xaeT18bCapsWspecUb(ws: unknown, argVals: unknown, genv: unknown): bigint {
  if ((!pairp(ws))) {
    return 0n;
  } else {
    const w = head(ws);
    const tr = al_at(w, 0n);
    const i = al_at(w, 1n);
    const smap = xaeGenvStructs(genv);
    const v = (((i >= 0n) && (i < xaeProperListLenLoop(argVals, 0n))) ? nth(i, argVals) : null);
    const ty = ((i >= 0n) ? xaeTraitValTyname(v, smap) : null);
    const r = ((ty === null) ? null : xaeT18bEffOf(tr, [stringToSymbol(ty)], smap, 0n));
    const m = (
      (al_truthy(r) && al_truthy(xaeT18bCapsListsConcreteP(tail(r))))
        ? xaeT18bCapsListsMask(tail(r), 0n)
        : xaeT18bTraitCapsUb(tr, smap)
    );
    return (m | xaeT18bCapsWspecUb(tail(ws), argVals, genv));
  }
}

/** True when normalized effect lists name only capabilities (no effect variable left open). */
export function xaeT18bCapsListsConcreteP(ls: unknown): boolean {
  if ((!pairp(ls))) {
    return true;
  } else if (al_truthy(xaeT18bCapsNamesP(head(ls)))) {
    return xaeT18bCapsListsConcreteP(tail(ls));
  } else {
    return null;
  }
}

/** True when every `"!cap"` of a normalized effect list is a capability name. */
export function xaeT18bCapsNamesP(xs: unknown): boolean {
  if ((!pairp(xs))) {
    return true;
  } else if ((stringp(head(xs)) &&
    (al_len(head(xs)) > 1n) &&
    al_truthy(xaeCapNameValidP(al_sub(head(xs), 1n, al_len(head(xs))))))) {
    return xaeT18bCapsNamesP(tail(xs));
  } else {
    return null;
  }
}

/** OR of the capability masks of normalized effect lists. */
export function xaeT18bCapsListsMask(ls: unknown, acc: bigint): bigint {
  if ((!pairp(ls))) {
    return acc;
  } else {
    return xaeT18bCapsListsMask(tail(ls), (acc | xaeT18bCapsNamesMask(head(ls), 0n)));
  }
}

/** OR of the capability masks of one normalized effect list. */
export function xaeT18bCapsNamesMask(xs: unknown, acc: bigint): bigint {
  if ((!pairp(xs))) {
    return acc;
  } else if ((stringp(head(xs)) && (al_len(head(xs)) > 1n))) {
    const m = xaeCapNameMask(al_sub(head(xs), 1n, al_len(head(xs))));
    return xaeT18bCapsNamesMask(tail(xs), ((m > 0n) ? (acc | m) : acc));
  } else {
    return xaeT18bCapsNamesMask(tail(xs), acc);
  }
}

/** Upper bound on any instance's effects for trait `tr`: every capability named in an effect argument of any impl. */
export function xaeT18bTraitCapsUb(tr: string, smap: unknown): bigint {
  return xaeT18bImplEffsUb(mapKeys(smap), ("__impl_eff:" + (tr + ":")), smap, 0n);
}

/** Worker of `xae-t18b-trait-caps-ub` over the type registry keys. */
export function xaeT18bImplEffsUb(ks: unknown, pfx: string, smap: unknown, acc: bigint): bigint {
  if ((!pairp(ks))) {
    return acc;
  } else {
    const k = head(ks);
    const ks2 = (symbolp(k) ? al_str(k) : "");
    const hit = (al_bool((al_len(ks2) >= al_len(pfx))) && al_equal(al_sub(ks2, 0n, al_len(pfx)), pfx));
    const rec = (al_truthy(hit) ? (smap.get(k) ?? null) : null);
    const m = ((!vecp(rec)) ? 0n : (al_eq(al_at(rec, 0n), sym("conc")) ? xaeT18bCapsListsMask(al_at(rec, 1n), 0n) : xaeT18bCapsRawMask(al_at(rec, 4n), 0n)));
    return xaeT18bImplEffsUb(tail(ks), pfx, smap, (acc | m));
  }
}

/** Capability mask of the concrete capabilities in raw impl effect arguments (variables skipped). */
export function xaeT18bCapsRawMask(xs: unknown, acc: bigint): bigint {
  if ((!pairp(xs))) {
    return acc;
  } else if ((symbolp(head(xs)) && (!(head(xs) === null)))) {
    const s = stringDowncase(al_str(head(xs)));
    const m = ((al_len(s) > 1n) ? xaeCapNameMask(al_sub(s, 1n, al_len(s))) : 0n);
    return xaeT18bCapsRawMask(tail(xs), ((m > 0n) ? (acc | m) : acc));
  } else if (pairp(head(xs))) {
    return xaeT18bCapsRawMask(tail(xs), xaeT18bCapsRawMask(head(xs), acc));
  } else {
    return xaeT18bCapsRawMask(tail(xs), acc);
  }
}

