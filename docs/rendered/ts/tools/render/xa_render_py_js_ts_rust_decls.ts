// [Alien pure view (ts) | 145 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
function cons<A, B>(a: A, b: B): [A, B] { return [a, b]; }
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

/** Parameter type each target falls back to when a trait method header leaves a parameter untyped. */
export function xarTraitDfltTy(lang: string): string {
  if (al_equal(lang, "py")) {
    return "object";
  } else if (al_equal(lang, "rust")) {
    return "Val";
  } else if (al_equal(lang, "ts")) {
    return "unknown";
  } else {
    return "any";
  }
}

/**
 * Render one trait method header into `(values name params-str ret-str)` under the trait's scoped
 * type variable, so every target formats the same resolved signature.
 */
export function xarTraitMethodSig(d: unknown, env: unknown, stblTp: unknown, lang: unknown, kw: unknown): unknown {
  const [mraw, params, hasRet, ret] = xarTraitMethodParts(d);
  const [pn, pt] = xarPrepStructFieldsIn(params, env, stblTp, lang, kw, null, null);
  return [xarSanitizeIdent(mraw, lang, kw), xarPjtrMFmtFields(pn, pt, xarTraitDfltTy(lang), "", "", ", ", null), (al_truthy(hasRet) ? xarRenderTypeIn(ret, lang, kw, env, stblTp) : null)];
}

/** Check whether any expression in a proper list mentions `tyvar` inside a compound type. */
export function xarTyListMentionsSymP(xs: unknown, tyvar: string): boolean {
  if ((!pairp(xs))) {
    return null;
  } else if (al_truthy(xarTyMentionsSymNestedP(head(xs), tyvar, null))) {
    return true;
  } else {
    return xarTyListMentionsSymP(tail(xs), tyvar);
  }
}

/**
 * Check whether a raw type expression mentions `tyvar` inside a compound type (not bare at top
 * level), the case where Rust requires `where Self: Sized` on a trait method item.
 */
export function xarTyMentionsSymNestedP(ty: unknown, tyvar: string, top: boolean): boolean {
  if (al_equal(tyvar, "")) {
    return null;
  } else if (symbolp(ty)) {
    if (al_truthy(top)) {
      return null;
    } else {
      const [_isb, nm] = xarStripBang(stringDowncase(al_str(ty)));
      return al_equal(nm, tyvar);
    }
  } else if ((pairp(ty) && symbolp(head(ty)))) {
    const [_isb, hn] = xarStripBang(stringDowncase(al_str(head(ty))));
    if (al_truthy(xarStrEq2(hn, "fn", "function"))) {
      const args = tail(ty);
      return al_or(
        (pairp(args) ? xarTyListMentionsSymP(head(args), tyvar) : null),
        () => (
          pairp(args)
            ? (pairp(tail(args)) ? xarTyMentionsSymNestedP(head(tail(args)), tyvar, null) : null)
            : null
        )
      );
    } else {
      return xarTyListMentionsSymP(tail(ty), tyvar);
    }
  } else if (pairp(ty)) {
    return xarTyListMentionsSymP(ty, tyvar);
  } else {
    return null;
  }
}

/** Check whether any parameter of a trait method header mentions `tyvar` inside a compound type. */
export function xarParamsMentionSymNestedP(params: unknown, tyvar: string): boolean {
  if ((!pairp(params))) {
    return null;
  } else {
    const [_ps, hasTy, ty] = xarSplitTypedItem(head(params));
    if ((al_truthy(hasTy) && al_truthy(xarTyMentionsSymNestedP(ty, tyvar, true)))) {
      return true;
    } else {
      return xarParamsMentionSymNestedP(tail(params), tyvar);
    }
  }
}

/**
 * True when a Rust trait method needs `where Self: Sized` because `Self` appears inside a compound
 * type such as `[Self; N]` or `impl Fn(Self, ...) -> R`.
 */
export function xarTraitMethodNeedsSizedP(d: unknown, tyvar: string): boolean {
  if (al_equal(tyvar, "")) {
    return null;
  } else {
    const [_m, params, hasRet, ret] = xarTraitMethodParts(d);
    return al_or(
      xarParamsMentionSymNestedP(params, tyvar),
      () => (al_truthy(hasRet) ? xarTyMentionsSymNestedP(ret, tyvar, true) : null)
    );
  }
}

/**
 * One-line note repeated on every rendered trait so a reviewer sees that dispatch is resolved at
 * compile time and costs nothing at run time.
 */
export function xarTraitNote(tname: string): string {
  return ("Alien trait " + tname + ": statically monomorphized, zero runtime dispatch.");
}

/**
 * Join one parameter's Wave-T9C constraints with a target separator, rendering each trait name in `env`
 * the way that target spells the trait itself.
 */
export function xarBoundsJoin(cs: unknown, env: unknown, stbl: unknown, kw: unknown, lang: string, sep: string, acc: XarStrlist): string {
  if ((cs === null)) {
    return stringJoin(reverse(acc), sep);
  } else {
    return xarBoundsJoin(tail(cs), env, stbl, kw, lang, sep, cons(xarTraitPascalIn(head(cs), env, stbl, kw, lang), acc));
  }
}

/**
 * Render a Python PEP 695 type-parameter list, carrying a single constraint as the parameter's bound
 * (Python has no intersection bound, so several constraints stay in the `requires` comment).
 */
export function xarPyTgen(tvars: unknown, bounds: unknown, env: unknown, stbl: unknown, kw: unknown, acc: XarStrlist): string {
  if ((tvars === null)) {
    if ((acc === null)) {
      return "";
    } else {
      return ("[" + stringJoin(reverse(acc), ", ") + "]");
    }
  } else {
    const cs = ((bounds === null) ? null : head(bounds));
    return xarPyTgen(tail(tvars), ((bounds === null) ? null : tail(bounds)), env, stbl, kw, cons(
      (
        ((!(cs === null)) && (tail(cs) === null))
          ? (head(tvars) + ": " + xarTraitPascalIn(head(cs), env, stbl, kw, "py"))
          : head(tvars)
      ),
      acc
    ));
  }
}

/**
 * Render a TypeScript (`A extends Ord & Eq`) or Rust (`A: Ord + Eq`) angle-bracket type-parameter
 * list from the declaration's constraints.
 */
export function xarBrTgen(tvars: unknown, bounds: unknown, env: unknown, stbl: unknown, kw: unknown, lang: string, acc: XarStrlist): string {
  if ((tvars === null)) {
    if ((acc === null)) {
      return "";
    } else {
      return ("<" + stringJoin(reverse(acc), ", ") + ">");
    }
  } else {
    const cs = ((bounds === null) ? null : head(bounds));
    const isTs = al_equal(lang, "ts");
    const txt = (
      (cs === null)
        ? head(tvars)
        : (head(tvars) + (al_truthy(isTs) ? " extends " : ": ") + xarBoundsJoin(cs, env, stbl, kw, lang, (al_truthy(isTs) ? " & " : " + "), null) + (al_truthy(isTs) ? "" : " + Clone"))
    );
    return xarBrTgen(tail(tvars), ((bounds === null) ? null : tail(bounds)), env, stbl, kw, lang, cons(txt, acc));
  }
}

/** Spell a declaration's constraints as `A: Ord, B: Show` in `env` for comment and JSDoc tags. */
export function xarBoundsNoteIn(tvars: unknown, bounds: unknown, env: unknown, stbl: unknown, kw: unknown, lang: string, acc: XarStrlist): string {
  if ((tvars === null)) {
    return stringJoin(reverse(acc), ", ");
  } else {
    const cs = ((bounds === null) ? null : head(bounds));
    return xarBoundsNoteIn(tail(tvars), ((bounds === null) ? null : tail(bounds)), env, stbl, kw, lang, (
      (cs === null)
        ? acc
        : cons((head(tvars) + ": " + xarBoundsJoin(cs, env, stbl, kw, lang, " + ", null)), acc)
    ));
  }
}

/** Spell a declaration's constraints as `A: Ord, B: Show` without module scope. */
export function xarBoundsNote(tvars: unknown, bounds: unknown, stbl: unknown, kw: unknown, acc: XarStrlist): string {
  return xarBoundsNoteIn(tvars, bounds, null, stbl, kw, "py", acc);
}

/**
 * True when some parameter carries more than one constraint, the case Python and TypeScript explain
 * in a comment instead of a single bound.
 */
export function xarMultiBoundP(bounds: unknown): boolean {
  if ((bounds === null)) {
    return null;
  } else if (((!(head(bounds) === null)) && (!(tail(head(bounds)) === null)))) {
    return true;
  } else {
    return xarMultiBoundP(tail(bounds));
  }
}

/**
 * Emit `export let <m>: any;` stubs inside a TS trait's namespace when its forwarder will be
 * assigned from another module's namespace (`(a as any).show = ...`), ensuring the namespace is
 * instantiated at runtime and `<m>` is a declared member.
 */
export function xarTsExtFwdDecls(mlows: unknown, tkey: string, stbl: unknown, kw: unknown, acc: XarStrlist): string {
  if ((mlows === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const mlow = head(mlows);
    return xarTsExtFwdDecls(tail(mlows), tkey, stbl, kw, (
      al_truthy(xarTraitOwnsMethodP(tkey, mlow, stbl))
        ? cons(("export let " + xarSanitizeIdent(mlow, "ts", kw) + ": any;\n"), acc)
        : acc
    ));
  }
}

/**
 * Render a Wave-T9C `(trait (Ord a) ...)` declaration as a Python `Protocol`, a JSDoc typedef, a
 * TypeScript interface or a Rust trait, carrying Wave-T11 `:super` supertraits and default methods.
 */
export function xarRenderTraitEnv(f: unknown, env: unknown, stbl: unknown, lang: unknown): unknown {
  if ((al_equal(lang, "rust") && al_truthy(xarT18bTraitIsDynP(f)))) {
    return xarT18bRustDynTrait(f, env, stbl);
  } else if (al_truthy(xarT15TraitP(f))) {
    return (xarT18bTraitEffComment(f, (al_equal(lang, "py") ? "# " : "// ")) + xarT15PjtrTrait(f, env, stbl, lang) + (al_equal(lang, "ts") ? xarT18bTsDynIface(f, env, stbl) : ""));
  } else {
    const [traw, tyvar] = xarTraitHdr(f);
    const kw = xarEnvKw(env);
    const cm = xarEnvCurmod(env);
    const tkey = xarResolveTraitKeyEnv(traw, env, stbl);
    const tname = xarTraitPascalIn(traw, env, stbl, kw, lang);
    const ms = xarTraitMethods(f);
    const note = xarSanitizeComment(xarTraitNote(tname), true);
    const sups = xarMapList(
      xarTraitSuperRaws(f),
      ((r) => {
        return xarTraitPascalIn(r, env, stbl, kw, lang);
      })
    );
    const [stblTp0, tv] = xarTraitTpStbl(tyvar, lang, kw, stbl);
    const stblTp = mapPut(((stblTp0 === null) ? new Map() : stblTp0), "__cur_trait_form", f);
    const body = xarPjtrMTraitMethods(ms, tyvar, env, stblTp, lang, kw, null);
    const supApp = ((s) => {
      if (al_equal(tv, "")) {
        return s;
      } else {
        return (s + (al_equal(lang, "py") ? "[" : "<") + tv + (al_equal(lang, "py") ? "]" : ">"));
      }
    });
    const dcomp = xarTraitDefaultsCompanion(f, tname, env, stbl, lang, kw);
    if (al_equal(lang, "py")) {
      return ("# " + note + "\n" + xarT18bTraitEffComment(f, "# ") + "class " + tname + (al_equal(tv, "") ? "" : ("[" + tv + "]")) + "(" + ((sups === null) ? "" : (stringJoin(xarMapList(sups, supApp), ", ") + ", ")) + "Protocol):\n" + ((al_len(body) === 0n) ? "    pass\n" : body) + "\n");
    } else if (al_equal(lang, "js")) {
      return ("/**\n * " + note + "\n" + xarT18bTraitEffComment(f, " * ") + (al_equal(tv, "") ? "" : (" * @template " + tv + "\n")) + " * @typedef {Object} " + tname + "\n" + bytesConcat(
        xarMapList(
          sups,
          ((s) => {
            return (" * @see " + s + " supertrait: every " + tname + " impl also implements " + supApp(s) + "\n");
          })
        )
      ) + body + " */\n\n" + dcomp);
    } else if (al_equal(lang, "ts")) {
      const recs = xarTraitImplRecs(tkey, stbl);
      const lmod = ((recs === null) ? null : xarImplRecMod(xarListLast(recs)));
      const extDecls = (
        ((!(cm === null)) && (!(lmod === null)) && (!(al_equal(lmod, cm))))
          ? xarTsExtFwdDecls(xarTraitMethodLows(f, xarTraitImpls(tkey, stbl)), tkey, stbl, kw, null)
          : ""
      );
      return ("/** " + note + " */\n" + xarT18bTraitEffComment(f, "// ") + "export interface " + tname + (al_equal(tv, "") ? "" : ("<" + tv + " = unknown>")) + ((sups === null) ? "" : (" extends " + stringJoin(xarMapList(sups, supApp), ", "))) + " {\n" + body + "}\n\n" + xarT18bTsDynIface(f, env, stbl) + dcomp + ((al_len(extDecls) === 0n) ? "" : (extDecls + "\n")));
    } else {
      const recs = xarTraitImplRecs(tkey, stbl);
      const fwd = (
        ((!(recs === null)) && (!(al_truthy(xarTraitHasImplInModP(cm, recs)))))
          ? xarRustTraitForwarders(tkey, env, stbl)
          : ""
      );
      return ("// " + note + "\n" + xarT18bTraitEffComment(f, "// ") + "pub trait " + tname + ((sups === null) ? "" : (": " + stringJoin(sups, " + "))) + " {\n" + body + "}\n\n" + fwd);
    }
  }
}

/**
 * Identifier-safe label of an impl's concrete type resolved in `env`/`stbl` (`i64`, `m_pt`, `n_pt`),
 * keeping impl-record labels distinct across modules that implement one trait for same-named types.
 */
export function xarImplTyLabelIn(ty: unknown, env: unknown, stbl: unknown): string {
  return xarLabelIdent(xarTyExprLabelIn(ty, env, stbl));
}

/** Default method definition of trait method header `d` in the trait being rendered, or `nil`. */
export function xarTraitDfltOf(d: unknown, stbl: unknown): unknown {
  const tf = ((stbl === null) ? null : (stbl.get("__cur_trait_form") ?? null));
  if ((tf === null)) {
    return null;
  } else {
    const mlow = stringDowncase(al_str(head(d)));
    return head(xarFilter(
      xarTraitDefaults(tf),
      ((x) => {
        return al_equal(stringDowncase(al_str(head(tail(x)))), mlow);
      })
    ));
  }
}

/**
 * Render a default method inside its trait: a Rust default trait method carrying the real body, or a
 * concrete Python `Protocol` method delegating to the shared default function.
 */
export function xarTraitDefaultMethodCode(d: unknown, dd: unknown, nm: string, ps: string, rt: unknown, env: unknown, stbl: unknown, lang: string, kw: unknown): string {
  const tf = (stbl.get("__cur_trait_form") ?? null);
  const params = head(tail(d));
  const args = stringJoin(
    xarMapList(
      xarParamSyms(xarStripRestMarker(params, null), null),
      ((p) => {
        return xarSanitizeIdent(al_str(p), lang, kw);
      })
    ),
    ", "
  );
  const [traw, _tv] = xarTraitHdr(tf);
  if (al_equal(lang, "py")) {
    return ("    def " + nm + "(self" + ((al_len(ps) === 0n) ? "" : (", " + ps)) + ")" + ((rt === null) ? "" : (" -> " + rt)) + ":\n" + "        return " + xarRenderExpr(xarTraitDefaultRef(tf, stringDowncase(al_str(head(tail(dd))))), env, stbl, lang) + "(" + args + ")\n");
  } else {
    return ("    fn " + nm + "(" + ps + ") -> " + ((rt === null) ? "Val" : rt) + " where Self: Sized + Clone {\n" + xarRustDefaultBody(tf, dd, env, stbl) + "    }\n");
  }
}

/**
 * Real body of a Rust default trait method: render the default itself with the trait's type
 * variable scoped as `Self`, bounded by the trait and its transitive supertraits, so every trait call
 * resolves through `Self::`; only the generated header line is dropped, the body is kept verbatim.
 */
export function xarRustDefaultBody(tf: unknown, dd: unknown, env: unknown, stbl: unknown): string {
  const [_traw, tyvar] = xarTraitHdr(tf);
  const lookup = ((tl) => {
    return xarTraitFormOf(tl, stbl);
  });
  const st0 = mapDel(mapDel(stbl, "__cur_trait_form"), "__cur_tpset");
  const st1 = (
    al_equal(tyvar, "")
      ? mapPut(st0, "__in_trait_impl", true)
      : mapPut(mapPut(mapPut(st0, "__outer_tparams", [xarTraitSelfBound(tf, head(tail(head(tail(tf)))), lookup)]), "__outer_tp_names", mapPut(new Map(), tyvar, "Self")), "__in_trait_impl", true)
  );
  const code = xarRenderDefunEnv(cons(sym("def"), tail(dd)), null, env, st1, "rust");
  const open = stringFind(code, " {\n", 0n);
  const inner = ((open < 0n) ? "" : xarTrimTrailingBlank(al_sub(code, al_wrap((open + 3n)), al_len(code))));
  const n = al_len(inner);
  const inner2 = (
    ((n >= 2n) && al_equal(al_sub(inner, al_wrap((n - 2n)), n), "}\n"))
      ? al_sub(inner, 0n, al_wrap((n - 2n)))
      : inner
  );
  return xarIndentBlock(inner2, "    ");
}

/**
 * Companion object listing a trait's default methods in JavaScript and TypeScript, the base an impl
 * that omits a method reaches through its stub (TypeScript lists only defaults homed in the trait's own
 * namespace, since a module-private function in another namespace is not visible there).
 */
export function xarTraitDefaultsCompanion(f: unknown, tname: string, env: unknown, stbl: unknown, lang: string, kw: unknown): string {
  const ds = xarFilter(
    xarTraitDefaults(f),
    ((d) => {
      return al_bool((!(al_equal(lang, "ts") &&
        (stringFind(al_str(xarTraitDefaultRef(f, stringDowncase(al_str(head(tail(d)))))), "/", 0n) >= 0n))));
    })
  );
  if ((ds === null)) {
    return "";
  } else {
    const [traw, _tv] = xarTraitHdr(f);
    const tlow = stringDowncase(traw);
    const ents = stringJoin(
      xarMapList(
        ds,
        ((d) => {
          const ml = stringDowncase(al_str(head(tail(d))));
          return (xarSanitizeIdent(ml, lang, kw) + ": " + xarRenderExpr(xarTraitDefaultRef(f, ml), env, stbl, lang));
        })
      ),
      ", "
    );
    if (al_equal(lang, "ts")) {
      return ("/** Default methods of " + tname + ": an impl omitting one forwards here. */\n" + "export const " + xarT11Fresh((tname + "Defaults"), stbl) + " = { " + ents + " } as const;\n\n");
    } else {
      return ("/** Default methods of " + tname + ": an impl omitting one forwards here. */\n" + "const " + xarT11Fresh((tname + "Defaults"), stbl) + " = Object.freeze({ " + ents + " });\n\n");
    }
  }
}

/**
 * Identifier-safe label of an impl's concrete type (`i64`, `point`, `list_i64`), the stem that keeps
 * several impls of one trait distinct in every target namespace.
 */
export function xarImplTyLabel(ty: unknown): string {
  return xarLabelIdent(xarTyExprLabel(ty));
}

/** Name of the object, class or dictionary one impl renders to (`Ord_i64`, `M__Ord_i64`, `A__Show_m_pt`). */
export function xarImplLabelIn(tkey: string, tname: string, ty: unknown, env: unknown, stbl: unknown, kw: unknown, lang: string): string {
  const tmod = xarTraitKeyMod(tkey, stbl);
  const tbase = xarTraitKeyBase(tkey, stbl);
  const stem = (
    (al_equal(lang, "ts") && (!(tmod === null)) && (!(al_equal(xarEnvCurmod(env), tmod))))
      ? (() => {
        const hit = ((stbl === null) ? null : (stbl.get(("__trait_pascal_" + tkey)) ?? null));
        const pbase = xarFixIdentHead(((hit === null) ? xarPascalLoop(tbase, 0n, al_len(tbase), true, null) : hit), kw);
        return xarFixIdentHead((xarModPascalPfx(tmod, kw) + "__" + pbase), kw);
      })()
      : tname
  );
  return xarT11Fresh((stem + "_" + xarImplTyLabelIn(ty, env, stbl)), stbl);
}

/**
 * TypeScript getters exposing the supertrait methods an impl object owes its declared `extends`
 * interface: each reads the same type's supertrait impl object (or factory call) lazily, so the object
 * type-checks against `Sub<T>` regardless of declaration order.
 */
export function xarTsSuperGetters(f: unknown, tf: unknown, ty: unknown, tpset: unknown, env: unknown, stbl: unknown, kw: unknown): XarStrlist {
  const lab = xarTyExprLabel(ty);
  const lookup = ((tl) => {
    return xarTraitFormOf(tl, stbl);
  });
  return xarTsSuperGettersLoop(xarTraitSuperClosure(tf, lookup), lab, tpset, env, stbl, kw, null);
}

/**
 * Accumulate getters per supertrait of `xar-ts-super-getters`, resolving each supertrait and its
 * impl through `env` so a module-scoped supertrait is found under its canonical key.
 */
// local
function xarTsSuperGettersLoop(raws: unknown, lab: string, tpset: unknown, env: unknown, stbl: unknown, kw: unknown, acc: unknown): unknown {
  if ((raws === null)) {
    return reverse(acc);
  } else {
    const r = head(raws);
    const skey = xarResolveTraitKeyEnv(r, env, stbl);
    const sf = xarTraitFormOf(skey, stbl);
    const hit = head(xarFilter(
      xarTraitImpls(skey, stbl),
      ((i) => {
        const [_t, ity] = xarImplHdr(i);
        return al_equal(xarTyExprLabel(ity), lab);
      })
    ));
    if (((sf === null) || (hit === null))) {
      return xarTsSuperGettersLoop(tail(raws), lab, tpset, env, stbl, kw, acc);
    } else {
      const [_t, ity] = xarImplHdr(hit);
      const cs = xarImplCons(hit);
      const obj0 = xarImplLabelIn(skey, xarTraitPascalIn(r, env, stbl, kw, "ts"), ity, env, stbl, kw, "ts");
      const obj = (
        (cs === null)
          ? obj0
          : (obj0 + "<" + stringJoin(
            xarMapList(
              cs,
              ((c) => {
                const v = stringDowncase(al_str(head(c)));
                return al_map_get_or(tpset, v, xarPascalIdent(v, kw));
              })
            ),
            ", "
          ) + ">()")
      );
      const gets = xarMapList(
        xarTraitMethods(sf),
        ((d) => {
          const m = xarSanitizeIdent(stringDowncase(al_str(head(d))), "ts", kw);
          return ("get " + m + "() { return " + obj + "." + m + "; }");
        })
      );
      return xarTsSuperGettersLoop(tail(raws), lab, tpset, env, stbl, kw, xarRevAppend(gets, acc));
    }
  }
}

/**
 * Render the member definitions of an impl as ordinary top-level functions under their per-impl
 * names, which every target without overloading calls through.
 */
export function xarRenderImplBodies(ds: unknown, env: unknown, stbl: unknown, lang: unknown, acc: XarStrlist): string {
  if ((ds === null)) {
    return bytesConcat(reverse(acc));
  } else {
    return xarRenderImplBodies(tail(ds), env, stbl, lang, cons(xarRenderDefunEnv(head(ds), null, env, stbl, lang), acc));
  }
}

/**
 * Render the Rust `impl Trait for Type` items by emitting each member inside the block with its
 * source name, so calls through the trait bound resolve to these associated functions.
 */
export function xarRenderImplRustItems(ds: unknown, env: unknown, stbl: unknown, acc: XarStrlist): string {
  if ((ds === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const code = xarRenderDefunEnv(head(ds), null, env, mapPut(stbl, "__in_trait_impl", true), "rust");
    return xarRenderImplRustItems(tail(ds), env, stbl, cons(xarIndentBlock(code, "    "), acc));
  }
}

/** Rendered name of one per-impl function defined in `imod`, as referenced from `emit-mod`. */
export function xarImplFnNameFor(raw: string, imod: unknown, emitMod: unknown, lang: string, kw: unknown): string {
  const base = xarSanitizeIdent(raw, lang, kw);
  if ((al_truthy(xarStrEq2(lang, "py", "js")) && (!(imod === null)))) {
    return xarFixIdentHead((xarModFlatPfx(imod, lang, kw) + "__" + base), kw);
  } else if ((al_equal(lang, "ts") && (!(imod === null)) && (!(al_equal(imod, emitMod))))) {
    return (xarFmtModPath(imod, "ts", kw) + "." + base);
  } else {
    return base;
  }
}

/**
 * Rust items of one impl: user members only (an inherited default is reached through the trait's
 * own default method); a parameterized impl's type parameters are scoped and bounded around each
 * member without being redeclared on it, since the `impl<...>` line declares them.
 */
export function xarRenderImplRustItemsOf(f: unknown, env: unknown, stbl: unknown): string {
  const cs = xarImplCons(f);
  const ds = xarFilter(
    xarImplMembers(f),
    ((d) => {
      return al_bool((!(al_truthy(xarImplMemberStubP(f, d)))));
    })
  );
  const st = ((cs === null) ? stbl : mapPut(((stbl === null) ? new Map() : stbl), "__outer_tparams", cs));
  return xarRenderImplRustItems(ds, env, st, null);
}

/** Entries of a TypeScript impl object: lazy supertrait getters, then the impl's own members. */
export function xarTsImplEntries(f: unknown, ty: unknown, tbl: unknown, tpset: unknown, env: unknown, stbl: unknown, kw: unknown): string {
  const [traw, _ty] = xarImplHdr(f);
  const tf = xarTraitFormOf(xarResolveTraitKeyEnv(traw, env, stbl), stbl);
  const gets = ((tf === null) ? null : xarTsSuperGetters(f, tf, ty, tpset, env, stbl, kw));
  const own = ((tbl === null) ? null : [xarImplObjEntries(tbl, null)]);
  return stringJoin(xarAppendFast(gets, own), ", ");
}

/** Lowercased type-parameter names of a parameterized impl mapped to their rendered names. */
export function xarImplTpsetOf(tvars: unknown, f: unknown): unknown {
  return xarImplTpsetLoop(xarImplCons(f), tvars, new Map());
}

/**
 * Rendered type-parameter names and constraint lists of a parameterized impl, plus the symbol table
 * that resolves those parameters while its type and members render.
 */
export function xarImplTparams(f: unknown, stbl: unknown, lang: string, kw: unknown): unknown {
  const cs = xarImplCons(f);
  const tvars = xarMapList(
    cs,
    ((c) => {
      return xarPascalIdent(stringDowncase(al_str(head(c))), kw);
    })
  );
  const bounds = xarMapList(
    cs,
    ((c) => {
      return xarMapList(
        tail(c),
        ((b) => {
          return stringDowncase(al_str(b));
        })
      );
    })
  );
  const tpset = xarImplTpsetLoop(cs, tvars, new Map());
  return [tvars, bounds, ((cs === null) ? stbl : xarStblWithTpset(stbl, tpset))];
}

/** Map each lowercased impl type parameter to its rendered name. */
// local
function xarImplTpsetLoop(cs: unknown, tvars: unknown, m: unknown): unknown {
  if (((cs === null) || (tvars === null))) {
    return m;
  } else {
    return xarImplTpsetLoop(tail(cs), tail(tvars), mapPut(m, stringDowncase(al_str(head(head(cs)))), head(tvars)));
  }
}

/**
 * Rendered name of one per-impl function in a target, resolved through the active scope so a trait
 * inside an inline module gets the same flattened module prefix its definitions carry.
 */
export function xarImplFnName(raw: string, env: unknown, stbl: unknown, lang: unknown, kw: unknown): string {
  const cm = ((env === null) ? null : xarEnvCurmod(env));
  return xarImplFnNameFor(raw, cm, cm, lang, kw);
}

/** Pair every impl member with its canonical per-impl function name in `env` for the impl dictionary. */
export function xarImplMemberNamesIn(f: unknown, tkey: string, env: unknown, lang: unknown, kw: unknown): XarStrlist {
  const [_traw, ty] = xarImplHdr(f);
  const cm = ((env === null) ? null : xarEnvCurmod(env));
  const base = xarImplBaseRawIn(tkey, cm, ty);
  return xarMapList(
    xarImplMembers(f),
    ((d) => {
      return xarImplFnNameFor((base + "-" + stringDowncase(xarImplMemberName(d))), cm, cm, lang, kw);
    })
  );
}

/**
 * Format the `cmp: ord_i64_cmp` style member table one impl exposes, the shared body of the Python
 * class, the frozen JavaScript object and the TypeScript dictionary.
 */
export function xarImplMemberTable(ds: unknown, nms: unknown, lang: unknown, kw: unknown, acc: unknown): unknown {
  if ((ds === null)) {
    return reverse(acc);
  } else {
    const mn = xarSanitizeIdent(stringDowncase(xarImplMemberName(head(ds))), lang, kw);
    return xarImplMemberTable(tail(ds), tail(nms), lang, kw, cons(cons(mn, head(nms)), acc));
  }
}

/** Emit Python `name = staticmethod(fn)` bindings for one impl. */
export function xarImplPyBinds(tbl: unknown, acc: XarStrlist): string {
  if ((tbl === null)) {
    return bytesConcat(reverse(acc));
  } else {
    return xarImplPyBinds(tail(tbl), cons(("    " + head(head(tbl)) + " = staticmethod(" + tail(head(tbl)) + ")\n"), acc));
  }
}

/** Emit `name: fn` object entries for one impl (JavaScript and TypeScript). */
export function xarImplObjEntries(tbl: unknown, acc: XarStrlist): string {
  if ((tbl === null)) {
    return stringJoin(reverse(acc), ", ");
  } else {
    return xarImplObjEntries(tail(tbl), cons((head(head(tbl)) + ": " + tail(head(tbl))), acc));
  }
}

/**
 * True when `f` is the last registered impl of its trait, the point at which the monomorphic
 * forwarders covering every impl can be emitted.
 */
export function xarImplIsLastP(f: unknown, impls: unknown): boolean {
  if ((impls === null)) {
    return true;
  } else if ((tail(impls) === null)) {
    return al_equal(f, head(impls));
  } else {
    return xarImplIsLastP(f, tail(impls));
  }
}

/**
 * True when every byte of a rendered type name is identifier-safe, the condition for using it in a
 * generated `isinstance` or `instanceof` test.
 */
export function xarIdentLikeP(s: string): boolean {
  return (
    al_bool((al_len(s) > 0n)) &&
    (al_equal(s, xarLabelIdent(s)) && al_bool((!((al_at(s, 0n) >= 48n) && (al_at(s, 0n) <= 57n)))))
  );
}

/**
 * Clone the identifier arguments of a Rust call that goes through a trait bound: an Alien value
 * stays usable after it is passed, while Rust would move it out of the caller.
 */
export function xarRustCloneBoundArgs(vals: unknown, acc: XarStrlist): XarStrlist {
  if ((vals === null)) {
    return reverse(acc);
  } else {
    return xarRustCloneBoundArgs(tail(vals), cons((al_truthy(xarIdentLikeP(head(vals))) ? (head(vals) + ".clone()") : head(vals)), acc));
  }
}

/** Head label of a concrete impl type (`i64`, `list`, `point`), the part a runtime test keys on. */
export function xarTyHeadLabel(ty: unknown): string {
  if (symbolp(ty)) {
    return stringDowncase(al_str(ty));
  } else if ((pairp(ty) && symbolp(head(ty)))) {
    return stringDowncase(al_str(head(ty)));
  } else {
    return "";
  }
}

/**
 * Extract the lowercased element type head of a parameterized container (`(vec i64 3)` -> `"i64"`),
 * or `""` when untyped or not a sequence container.
 */
export function xarTyElemHead(ty: unknown): string {
  if ((pairp(ty) && symbolp(head(ty)) && pairp(tail(ty)))) {
    const [_isb, hn] = xarStripBang(stringDowncase(al_str(head(ty))));
    if ((al_equal(hn, "vec") || al_equal(hn, "pvec") || al_equal(hn, "list"))) {
      return xarTyHeadLabel(head(tail(ty)));
    } else {
      return "";
    }
  } else {
    return "";
  }
}

/**
 * Append a Python first-element type check for typed sequence containers so `(vec i64 4)` and
 * `(f64-vec 4)` stay disjoint regardless of impl declaration order.
 */
export function xarPyElemGuard(base: string, vn: string, elem: string): string {
  if (al_equal(elem, "f64")) {
    return (base + " and (len(" + vn + ") == 0 or isinstance(" + vn + "[0], float))");
  } else if (al_equal(elem, "i64")) {
    return (base + " and (len(" + vn + ") == 0 or (isinstance(" + vn + "[0], int) and not isinstance(" + vn + "[0], bool)))");
  } else if (al_equal(elem, "str")) {
    return (base + " and (len(" + vn + ") == 0 or isinstance(" + vn + "[0], str))");
  } else if (al_equal(elem, "bool")) {
    return (base + " and (len(" + vn + ") == 0 or " + vn + "[0] is None or isinstance(" + vn + "[0], bool))");
  } else if (al_equal(elem, "sym")) {
    return (base + " and (len(" + vn + ") == 0 or isinstance(" + vn + "[0], _AlSym))");
  } else {
    return base;
  }
}

/** Append an optional length guard for sized vector types in Python, JS, and TS dispatchers. */
export function xarImplLenGuard(base: string, vn: string, vlen: bigint, lang: string): string {
  if ((vlen < 0n)) {
    return base;
  } else if (al_equal(lang, "py")) {
    return (base + " and len(" + vn + ") == " + al_str(vlen));
  } else {
    return (base + " && " + vn + ".length === " + al_str(vlen));
  }
}

/**
 * Resolve a concrete impl type head label (`point`, `color`, `m/color`) to its canonical struct or
 * ADT key in `stbl` (handling current module, import aliases, and unqualified imports), or `nil`.
 */
export function xarImplResolveTkey(tlab: string, env: unknown, stbl: unknown): unknown {
  if (((stbl === null) || (al_len(tlab) === 0n))) {
    return null;
  } else {
    const n = al_len(tlab);
    const sl = xarLastSlashLoop(tlab, 0n, n, -1n);
    if (((sl > 0n) && (al_wrap((sl + 1n)) < n))) {
      const pfx = stringDowncase(al_sub(tlab, 0n, sl));
      const meml = stringDowncase(al_sub(tlab, al_wrap((sl + 1n)), n));
      const al = ((env === null) ? null : xarEnvAliases(env));
      const tm = ((al === null) ? pfx : al_map_get_or(al, pfx, pfx));
      const qk = (tm + "/" + meml);
      if ((stbl.has(("__is_struct_" + qk)) || stbl.has(("__adt_vraws_" + qk)))) {
        return qk;
      } else {
        return null;
      }
    } else {
      const cm = ((env === null) ? null : xarEnvCurmod(env));
      const uq = ((env === null) ? null : xarEnvUnqual(env));
      const tm = ((uq === null) ? null : (uq.get(tlab) ?? null));
      const ck = ((cm === null) ? null : (cm + "/" + tlab));
      const uk = ((tm === null) ? null : (tm + "/" + tlab));
      if (((!(ck === null)) && (stbl.has(("__is_struct_" + ck)) || stbl.has(("__adt_vraws_" + ck))))) {
        return ck;
      } else if (((!(uk === null)) && (stbl.has(("__is_struct_" + uk)) || stbl.has(("__adt_vraws_" + uk))))) {
        return uk;
      } else if ((stbl.has(("__is_struct_" + tlab)) || stbl.has(("__adt_vraws_" + tlab)))) {
        return tlab;
      } else {
        return null;
      }
    }
  }
}

/** Recognize primitive JS/TS type keywords that are never valid right-hand operands of `instanceof`. */
export function xarJsPrimTynameP(s: string): boolean {
  return (
    al_equal(s, "string") ||
    (
      al_equal(s, "number") ||
      (
        al_equal(s, "boolean") ||
        (
          al_equal(s, "bigint") ||
          (
            al_equal(s, "symbol") ||
            (
              al_equal(s, "object") ||
              (
                al_equal(s, "unknown") ||
                (
                  al_equal(s, "any") ||
                  (
                    al_equal(s, "void") ||
                    (al_equal(s, "never") || (al_equal(s, "null") || al_equal(s, "undefined")))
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
 * Extract the declaring module prefix of a resolved struct/ADT key (`geo/color` -> `"geo"`),
 * returning `nil` for top-level types (including bar-escaped slash names like `|V/a|`).
 */
export function xarTkeyMod(tkey: string, stbl: unknown): unknown {
  const sl = xarLastSlashLoop(tkey, 0n, al_len(tkey), -1n);
  if (((sl > 0n) &&
    (al_wrap((sl + 1n)) < al_len(tkey)) &&
    al_truthy(xarModHasTypeP(al_sub(tkey, 0n, sl), al_sub(tkey, al_wrap((sl + 1n)), al_len(tkey)), stbl)))) {
    return al_sub(tkey, 0n, sl);
  } else {
    return null;
  }
}

/** Render the Python class names of one ADT's variants for an `isinstance(x, (...))` guard. */
export function xarPyAdtVariantNames(vraws: unknown, tmod: unknown, env: unknown, stbl: unknown, kw: unknown, acc: unknown): unknown {
  if ((!pairp(vraws))) {
    return reverse(acc);
  } else {
    const vraw = head(vraws);
    const qname = ((tmod === null) ? vraw : (tmod + "/" + vraw));
    const nm = xarLookupPascalIn(qname, env, stbl, kw, "py");
    return xarPyAdtVariantNames(tail(vraws), tmod, env, stbl, kw, cons(nm, acc));
  }
}

/**
 * Build a JS/TS tag-discriminant test checking `vn.<dtag> === "<Variant>"` across every variant
 * of a declared ADT, honoring flattened module tags in JS and namespace-local tags in TS.
 */
export function xarJsAdtTagChecks(vraws: unknown, tmod: unknown, vn: string, dtag: string, lang: string, env: unknown, stbl: unknown, kw: unknown, acc: unknown): unknown {
  if ((!pairp(vraws))) {
    return reverse(acc);
  } else {
    const vraw = head(vraws);
    const cname = (
      al_equal(lang, "ts")
        ? (() => {
          const qlow = ((tmod === null) ? stringDowncase(vraw) : (tmod + "/" + stringDowncase(vraw)));
          const hit = ((stbl === null) ? null : (stbl.get(("__pascal_" + qlow)) ?? null));
          const base = ((hit === null) ? xarPascalLoop(vraw, 0n, al_len(vraw), true, null) : hit);
          return xarFixIdentHead(base, kw);
        })()
        : xarLookupPascalIn(((tmod === null) ? vraw : (tmod + "/" + vraw)), env, stbl, kw, lang)
    );
    return xarJsAdtTagChecks(tail(vraws), tmod, vn, dtag, lang, env, stbl, kw, cons((vn + "." + dtag + " === \"" + cname + "\""), acc));
  }
}

/** Lexicographical byte-order less-than comparison on strings, used to canonicalize TS struct field sets. */
export function xarStrLtLoop(a: string, b: string, i: bigint): boolean {
  if ((i >= al_len(b))) {
    return null;
  } else if ((i >= al_len(a))) {
    return true;
  } else if ((al_at(a, i) < al_at(b, i))) {
    return true;
  } else if ((al_at(a, i) > al_at(b, i))) {
    return null;
  } else {
    return xarStrLtLoop(a, b, al_wrap((i + 1n)));
  }
}

/** Insert a string into an ascending-sorted list without duplicates. */
export function xarStrInsertSorted(s: string, xs: unknown): unknown {
  if ((xs === null)) {
    return [s];
  } else if (al_equal(s, head(xs))) {
    return xs;
  } else if (al_truthy(xarStrLtLoop(s, head(xs), 0n))) {
    return cons(s, xs);
  } else {
    return cons(head(xs), xarStrInsertSorted(s, tail(xs)));
  }
}

/** Sort and deduplicate the sanitized TypeScript field names of a declared struct. */
export function xarTsSortFieldNames(fnames: unknown, kw: unknown, acc: unknown): unknown {
  if ((!pairp(fnames))) {
    return acc;
  } else {
    const raw = (symbolp(head(fnames)) ? al_str(head(fnames)) : head(fnames));
    const fnm = xarSanitizeIdent(raw, "ts", kw);
    return xarTsSortFieldNames(tail(fnames), kw, xarStrInsertSorted(fnm, acc));
  }
}

/**
 * Canonical sorted field-name set signature for a TypeScript struct entry (or `nil` for non-structs),
 * used to detect indistinguishable structural interfaces across multi-impl trait dispatchers.
 */
export function xarTsEntryStructSig(e: unknown, env: unknown, stbl: unknown): unknown {
  const eenv = al_vec_get_or(e, 5n, env);
  const tlab = al_at(e, 1n);
  const tkey = xarImplResolveTkey(tlab, eenv, stbl);
  if (((!(tkey === null)) && stbl.has(("__is_struct_" + tkey)))) {
    const kw = ((eenv === null) ? null : xarEnvKw(eenv));
    const fnames = (stbl.get(tkey) ?? null);
    const sorted = xarTsSortFieldNames(fnames, kw, null);
    return ("S:" + stringJoin(sorted, ","));
  } else {
    return null;
  }
}

/**
 * Map each TypeScript struct field-set signature across `entries` to the list of struct type names
 * sharing that exact structural shape.
 */
export function xarTsCollectStructSigs(entries: unknown, env: unknown, stbl: unknown, acc: unknown): unknown {
  if ((!pairp(entries))) {
    return acc;
  } else {
    const e = head(entries);
    const sig = xarTsEntryStructSig(e, env, stbl);
    return xarTsCollectStructSigs(tail(entries), env, stbl, ((sig === null) ? acc : mapPut(acc, sig, cons(al_at(e, 2n), al_map_get_or(acc, sig, null)))));
  }
}

/**
 * Partition TypeScript forwarder entries into unambiguous entries and deduplicated ambiguous struct
 * field-set groups `(vec representative-entry type-names)` so colliding structs never dispatch silently.
 */
export function xarTsSplitAmbigStructs(entries: unknown, sigmap: unknown, env: unknown, stbl: unknown, seen: unknown, accOk: unknown, accAmb: unknown): unknown {
  if ((!pairp(entries))) {
    return [reverse(accOk), reverse(accAmb)];
  } else {
    const e = head(entries);
    const sig = xarTsEntryStructSig(e, env, stbl);
    const hit = ((sig === null) ? null : (sigmap.get(sig) ?? null));
    const isAmb = (pairp(hit) && pairp(tail(hit)));
    if ((!al_truthy(isAmb))) {
      return xarTsSplitAmbigStructs(tail(entries), sigmap, env, stbl, seen, cons(e, accOk), accAmb);
    } else if (seen.has(sig)) {
      return xarTsSplitAmbigStructs(tail(entries), sigmap, env, stbl, seen, accOk, accAmb);
    } else {
      return xarTsSplitAmbigStructs(tail(entries), sigmap, env, stbl, mapPut(seen, sig, true), accOk, cons([e, reverse(hit)], accAmb));
    }
  }
}

/** Emit fail-closed TypeScript guards for struct impls sharing identical erased field-name sets. */
export function xarTsAmbigClauses(nm: string, ambigs: unknown, vn: string, env: unknown, stbl: unknown, acc: XarStrlist): string {
  if ((!pairp(ambigs))) {
    return bytesConcat(reverse(acc));
  } else {
    const g = head(ambigs);
    const e = al_at(g, 0n);
    const eenv = al_vec_get_or(e, 5n, env);
    const names = stringJoin(al_at(g, 1n), ", ");
    const test = xarImplTypeTestEx(al_at(e, 1n), al_at(e, 3n), al_at(e, 4n), vn, "ts", al_at(e, 2n), eenv, stbl);
    const msg = xarEscapeStr(("ambiguous TypeScript struct dispatch for " + nm + ": " + names + " share identical fields (Alien resolves this statically)"));
    return xarTsAmbigClauses(nm, tail(ambigs), vn, env, stbl, cons(("  if (" + test + ") {\n    throw new Error(" + msg + ");\n  }\n"), acc));
  }
}

/** Build TypeScript `"field" in x` property checks for every field of a declared struct interface. */
export function xarTsStructInChecks(fnames: unknown, vn: string, kw: unknown, acc: unknown): unknown {
  if ((!pairp(fnames))) {
    return reverse(acc);
  } else {
    const raw = (symbolp(head(fnames)) ? al_str(head(fnames)) : head(fnames));
    const fnm = xarSanitizeIdent(raw, "ts", kw);
    return xarTsStructInChecks(tail(fnames), vn, kw, cons(("\"" + fnm + "\" in " + vn), acc));
  }
}

/**
 * Runtime test a dispatching forwarder uses for one impl's concrete type (including primitives,
 * symbols, nil-inclusive booleans, structs, ADTs, primitive vectors, maps, and length-indexed
 * vectors), or `""` when the type has no cheap test and becomes the fallback clause.
 */
export function xarImplTypeTestEx(tlab: string, vlen: bigint, elem: string, vn: string, lang: string, tystr: string, env: unknown, stbl: unknown): string {
  const kw = ((env === null) ? null : xarEnvKw(env));
  const tkey = xarImplResolveTkey(tlab, env, stbl);
  const vraws = ((tkey === null) ? null : (stbl.get(("__adt_vraws_" + tkey)) ?? null));
  const isStruct_2 = (al_bool((!(tkey === null))) && al_bool(stbl.has(("__is_struct_" + tkey))));
  if (al_equal(lang, "py")) {
    if (al_truthy(xarPjtrMStrIn(tlab, "int", "num", "number"))) {
      if (al_truthy(xarStrEq2(tlab, "num", "number"))) {
        return ("isinstance(" + vn + ", (int, float)) and not isinstance(" + vn + ", bool)");
      } else {
        return ("isinstance(" + vn + ", int) and not isinstance(" + vn + ", bool)");
      }
    } else if (al_truthy(xarPjtrMStrIn(tlab, "bool", "i64", "f64", "str", "sym", "map"))) {
      return xarPjtrMStrCase(
        tlab,
        "bool"(("(" + vn + " is None or isinstance(" + vn + ", bool))")),
        "i64"(("isinstance(" + vn + ", int) and not isinstance(" + vn + ", bool)")),
        "f64"(("isinstance(" + vn + ", float)")),
        "str"(("isinstance(" + vn + ", str)")),
        "sym"(("isinstance(" + vn + ", _AlSym)")),
        else_(("isinstance(" + vn + ", dict)"))
      );
    } else if (al_truthy(xarPjtrMStrIn(tlab, "f64-vec", "f32-vec"))) {
      return xarPyElemGuard(xarImplLenGuard(("isinstance(" + vn + ", list)"), vn, vlen, "py"), vn, "f64");
    } else if (al_truthy(xarPjtrMStrIn(tlab, "i64-vec", "i32-vec", "u8-vec"))) {
      return xarPyElemGuard(xarImplLenGuard(("isinstance(" + vn + ", list)"), vn, vlen, "py"), vn, "i64");
    } else if (al_truthy(xarPjtrMStrIn(tlab, "list", "vec", "pvec"))) {
      return xarPyElemGuard(xarImplLenGuard(("isinstance(" + vn + ", list)"), vn, vlen, "py"), vn, elem);
    } else if ((!(vraws === null))) {
      const tmod = xarTkeyMod(tkey, stbl);
      const cls = xarPyAdtVariantNames(vraws, tmod, env, stbl, kw, null);
      if ((cls === null)) {
        return "";
      } else if ((tail(cls) === null)) {
        return ("isinstance(" + vn + ", " + head(cls) + ")");
      } else {
        return ("isinstance(" + vn + ", (" + stringJoin(cls, ", ") + "))");
      }
    } else if (al_truthy(xarIdentLikeP(tystr))) {
      return ("isinstance(" + vn + ", " + tystr + ")");
    } else {
      return "";
    }
  } else if (al_truthy(xarPjtrMStrIn(tlab, "int", "num", "number"))) {
    if (al_truthy(xarStrEq2(tlab, "num", "number"))) {
      return ("(typeof " + vn + " === \"bigint\" || typeof " + vn + " === \"number\")");
    } else {
      return ("typeof " + vn + " === \"bigint\"");
    }
  } else if (al_truthy(xarPjtrMStrIn(tlab, "bool", "i64", "f64", "str", "sym", "map"))) {
    return xarPjtrMStrCase(
      tlab,
      "bool"(("(" + vn + " === null || typeof " + vn + " === \"boolean\")")),
      "i64"(("typeof " + vn + " === \"bigint\"")),
      "f64"(("typeof " + vn + " === \"number\"")),
      "str"(("typeof " + vn + " === \"string\"")),
      "sym"(("typeof " + vn + " === \"symbol\"")),
      else_((vn + " instanceof Map"))
    );
  } else if (al_truthy(xarPjtrMStrIn(tlab, "f64-vec", "f32-vec", "i32-vec", "u8-vec"))) {
    const ct = xarPjtrMStrCase(
      tlab,
      "f64-vec"("Float64Array"),
      "f32-vec"("Float32Array"),
      "i32-vec"("Int32Array"),
      else_("Uint8Array")
    );
    return xarImplLenGuard((vn + " instanceof " + ct), vn, vlen, lang);
  } else if (al_truthy(xarPjtrMStrIn(tlab, "i64-vec", "list", "vec", "pvec"))) {
    return xarImplLenGuard(("Array.isArray(" + vn + ")"), vn, vlen, lang);
  } else if ((!(vraws === null))) {
    const tmod = xarTkeyMod(tkey, stbl);
    const dtag = al_map_get_or(stbl, ("__adt_dtag_" + tkey), "tag");
    const chks = xarJsAdtTagChecks(vraws, tmod, vn, dtag, lang, env, stbl, kw, null);
    if ((chks === null)) {
      return "";
    } else if ((tail(chks) === null)) {
      return ("(" + vn + " !== null && typeof " + vn + " === \"object\" && " + head(chks) + ")");
    } else {
      return ("(" + vn + " !== null && typeof " + vn + " === \"object\" && (" + stringJoin(chks, " || ") + "))");
    }
  } else if ((al_equal(lang, "ts") && al_truthy(isStruct_2))) {
    const fnames = (stbl.get(tkey) ?? null);
    const inchks = xarTsStructInChecks(fnames, vn, kw, null);
    const nf = xarProperListLen(fnames);
    if ((inchks === null)) {
      return ("(" + vn + " !== null && typeof " + vn + " === \"object\" && !Array.isArray(" + vn + ") && !(" + vn + " instanceof Map) && Object.keys(" + vn + ").length === 0)");
    } else {
      return ("(" + vn + " !== null && typeof " + vn + " === \"object\" && !Array.isArray(" + vn + ") && " + stringJoin(inchks, " && ") + " && Object.keys(" + vn + ").length === " + al_str(nf) + ")");
    }
  } else if ((al_equal(lang, "js") &&
    al_truthy(xarIdentLikeP(tystr)) &&
    (!al_truthy(xarJsPrimTynameP(tystr))))) {
    return (vn + " instanceof " + tystr);
  } else {
    return "";
  }
}

/** Split dispatcher entries into those carrying a cheap runtime test and those without one. */
export function xarSplitTestable(entries: unknown, lang: string, vn: string, env: unknown, stbl: unknown, accT: unknown, accU: unknown): unknown {
  if ((entries === null)) {
    return [reverse(accT), reverse(accU)];
  } else {
    const e = head(entries);
    const eenv = al_vec_get_or(e, 5n, env);
    const tst = xarImplTypeTestEx(al_at(e, 1n), al_at(e, 3n), al_at(e, 4n), vn, lang, al_at(e, 2n), eenv, stbl);
    if ((al_len(tst) === 0n)) {
      return xarSplitTestable(tail(entries), lang, vn, env, stbl, accT, cons(e, accU));
    } else {
      return xarSplitTestable(tail(entries), lang, vn, env, stbl, cons(e, accT), accU);
    }
  }
}

/**
 * Order dispatcher entries so every testable impl is checked before the single untestable impl that
 * becomes the catch-all clause (a catch-all must never shadow a guarded one), with a `num` impl tested
 * after the `int`/`i64`/`f64` impls whose values it also accepts.
 */
export function xarOrderEntries(entries: unknown, lang: string, vn: string, env: unknown, stbl: unknown): unknown {
  const [tst0, unt] = xarSplitTestable(entries, lang, vn, env, stbl, null, null);
  const tst = xarNumImplsLast(
    tst0,
    ((e) => {
      return al_at(e, 1n);
    })
  );
  if ((unt === null)) {
    return tst;
  } else {
    return xarAppendFast(tst, [head(unt)]);
  }
}

/** Check whether an impl defines a given trait method. */
export function xarImplHasMemberP(f: unknown, mlow: string): boolean {
  return al_bool((!(xarFilter(
    xarImplMembers(f),
    ((d) => {
      return al_equal(stringDowncase(xarImplMemberName(d)), mlow);
    })
  ) === null)));
}

/**
 * Collect `(function-name head-label rendered-type sized-len elem-head impl-env)` for every impl record
 * defining one trait method, using each impl's own module scope for function names and type guards.
 */
export function xarImplEntriesFor(mlow: string, tkey: string, recs: unknown, lang: unknown, kw: unknown, env: unknown, emitMod: unknown, stbl: unknown, acc: unknown): unknown {
  if ((recs === null)) {
    return reverse(acc);
  } else {
    const rec = head(recs);
    const f = xarImplRecForm(rec);
    const imod = xarImplRecMod(rec);
    const ienv = xarImplRecEnv(rec, env);
    const [_traw, ty] = xarImplHdr(f);
    return xarImplEntriesFor(mlow, tkey, tail(recs), lang, kw, env, emitMod, stbl, (
      al_truthy(xarImplHasMemberP(f, mlow))
        ? cons(
          [
            xarImplFnNameFor((xarImplBaseRawIn(tkey, imod, ty) + "-" + mlow), imod, emitMod, lang, kw),
            xarTyHeadLabel(ty),
            xarRenderTypeIn(ty, lang, kw, ienv, xarStblRustDyn(stbl, lang)),
            xarTySizedLen(ty),
            xarTyElemHead(ty),
            ienv
          ],
          acc
        )
        : acc
    ));
  }
}

/**
 * Index of the parameter a trait method dispatches on: the first one declared with the trait's own
 * type variable, or -1 when the header names none (such a method cannot be dispatched on).
 */
export function xarTraitDispatchIdxLoop(params: unknown, tyvar: string, i: bigint): bigint {
  if ((!pairp(params))) {
    return -1n;
  } else {
    const [_ps, hasTy, ty] = xarSplitTypedItem(head(params));
    if ((al_truthy(hasTy) && symbolp(ty) && al_equal(stringDowncase(al_str(ty)), tyvar))) {
      return i;
    } else {
      return xarTraitDispatchIdxLoop(tail(params), tyvar, al_wrap((i + 1n)));
    }
  }
}

/** Dispatch parameter index of one trait method, read from the trait declaration when it is in scope. */
export function xarTraitDispatchIdx(mlow: string, tf: unknown): bigint {
  if ((tf === null)) {
    return 0n;
  } else {
    const [_tr, tyvar] = xarTraitHdr(tf);
    const decls = xarFilter(
      xarTraitMethods(tf),
      ((d) => {
        return al_equal(stringDowncase(al_str(head(d))), mlow);
      })
    );
    if (((decls === null) || al_equal(tyvar, ""))) {
      return -1n;
    } else {
      return xarTraitDispatchIdxLoop(head(tail(head(decls))), tyvar, 0n);
    }
  }
}

/**
 * Parameter names a forwarder declares, read from the trait method header when it is in scope and
 * from the defining impl member otherwise.
 */
export function xarForwarderParams(mlow: string, tf: unknown, impls: unknown, env: unknown, stbl: unknown, lang: unknown, kw: unknown): unknown {
  const decls = (
    (tf === null)
      ? null
      : xarFilter(
        xarTraitMethods(tf),
        ((d) => {
          return al_equal(stringDowncase(al_str(head(d))), mlow);
        })
      )
  );
  const params = (
    (!(decls === null))
      ? head(tail(head(decls)))
      : (() => {
        const ds = (
          (impls === null)
            ? null
            : xarFilter(
              xarImplMembers(head(impls)),
              ((d) => {
                return al_equal(stringDowncase(xarImplMemberName(d)), mlow);
              })
            )
        );
        if ((ds === null)) {
          return null;
        } else {
          return head(tail(tail(head(ds))));
        }
      })()
  );
  const [pn, _pt] = xarPrepStructFieldsIn(params, env, stbl, lang, kw, null, null);
  return pn;
}

/**
 * Emit the dispatch clauses of a multi-impl forwarder; unless `force-guard` is set, the last entry
 * stays unguarded so the forwarder always resolves to some impl.
 */
export function xarForwarderClauses(entries: unknown, pstr: string, vn: string, lang: string, forceGuard: boolean, env: unknown, stbl: unknown, acc: XarStrlist): string {
  if ((entries === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const e = head(entries);
    const eenv = al_vec_get_or(e, 5n, env);
    const last = (al_bool((!al_truthy(forceGuard))) && al_bool((tail(entries) === null)));
    const test = (
      al_truthy(last)
        ? ""
        : xarImplTypeTestEx(al_at(e, 1n), al_at(e, 3n), al_at(e, 4n), vn, lang, al_at(e, 2n), eenv, stbl)
    );
    const call = (al_at(e, 0n) + "(" + pstr + ")");
    return xarForwarderClauses(tail(entries), pstr, vn, lang, forceGuard, env, stbl, cons(
      (al_equal(lang, "py") ? (
        (al_len(test) === 0n)
          ? ("    return " + call + "\n")
          : ("    if " + test + ":\n        return " + call + "\n")
      ) : (
        (al_len(test) === 0n)
          ? ("  return " + call + ";\n")
          : ("  if (" + test + ") {\n    return " + call + ";\n  }\n")
      )),
      acc
    ));
  }
}

/**
 * Render the monomorphic forwarder for one trait method: a direct alias when a single impl provides
 * it, a first-argument type dispatch when several do, and fail-closed errors in TypeScript whenever
 * multiple struct impls share identical erased field-name sets; `ts-lhs` when non-empty emits an
 * assignment `(mod as any).nm = ...` for cross-namespace TypeScript impls.
 */
export function xarRenderForwarderEx(nm: string, entries0: unknown, pns: XarStrlist, lang: string, didx: bigint, tsLhs: string, env: unknown, stbl: unknown): string {
  const note = "Alien resolves this trait method statically; this view forwards to the impls.";
  const vn = (((didx < 0n) || (didx >= xarProperListLen(pns))) ? "" : nth(didx, pns));
  const useAssign = (al_equal(lang, "ts") && al_bool((al_len(tsLhs) > 0n)));
  if ((al_equal(lang, "ts") && (!(al_equal(vn, ""))) && pairp(tail(entries0)))) {
    const sigmap = xarTsCollectStructSigs(entries0, env, stbl, new Map());
    const [okEntries, ambigs] = xarTsSplitAmbigStructs(entries0, sigmap, env, stbl, new Map(), null, null);
    if ((!(ambigs === null))) {
      const [tst, unt] = xarSplitTestable(okEntries, "ts", vn, env, stbl, null, null);
      const pstr = stringJoin(pns, ", ");
      const okCode = xarForwarderClauses(tst, pstr, vn, "ts", true, env, stbl, null);
      const ambCode = xarTsAmbigClauses(nm, ambigs, vn, env, stbl, null);
      const tailCode = (
        (unt === null)
          ? ("  throw new Error(" + xarEscapeStr(("no matching impl for " + nm)) + ");\n")
          : ("  return " + al_at(head(unt), 0n) + "(" + pstr + ");\n")
      );
      if (al_truthy(useAssign)) {
        return ("// " + note + "\n" + tsLhs + " = function(" + xarTsAnyParams(pns, null) + "): any {\n" + okCode + ambCode + tailCode + "};\n\n");
      } else {
        return ("// " + note + "\nexport function " + nm + "(" + xarTsAnyParams(pns, null) + "): any {\n" + okCode + ambCode + tailCode + "}\n\n");
      }
    } else {
      const entries = xarOrderEntries(entries0, lang, vn, env, stbl);
      if ((tail(entries) === null)) {
        if (al_truthy(useAssign)) {
          return ("// " + note + "\n" + tsLhs + " = " + al_at(head(entries), 0n) + ";\n\n");
        } else {
          return ("// " + note + "\nexport const " + nm + " = " + al_at(head(entries), 0n) + ";\n\n");
        }
      } else {
        const pstr = stringJoin(pns, ", ");
        const body = xarForwarderClauses(entries, pstr, vn, lang, null, env, stbl, null);
        if (al_truthy(useAssign)) {
          return ("// " + note + "\n" + tsLhs + " = function(" + xarTsAnyParams(pns, null) + "): any {\n" + body + "};\n\n");
        } else {
          return ("// " + note + "\nexport function " + nm + "(" + xarTsAnyParams(pns, null) + "): any {\n" + body + "}\n\n");
        }
      }
    }
  } else {
    const entries = (al_equal(vn, "") ? [head(entries0)] : xarOrderEntries(entries0, lang, vn, env, stbl));
    if ((tail(entries) === null)) {
      if (al_equal(lang, "py")) {
        return ("# " + note + "\n" + nm + " = " + al_at(head(entries), 0n) + "\n\n");
      } else if (al_truthy(useAssign)) {
        return ("// " + note + "\n" + tsLhs + " = " + al_at(head(entries), 0n) + ";\n\n");
      } else if (al_equal(lang, "ts")) {
        return ("// " + note + "\nexport const " + nm + " = " + al_at(head(entries), 0n) + ";\n\n");
      } else {
        return ("// " + note + "\nconst " + nm + " = " + al_at(head(entries), 0n) + ";\n\n");
      }
    } else {
      const pstr = stringJoin(pns, ", ");
      const body = xarForwarderClauses(entries, pstr, vn, lang, null, env, stbl, null);
      if (al_equal(lang, "py")) {
        return ("# " + note + "\ndef " + nm + "(" + pstr + "):\n" + body + "\n");
      } else if (al_truthy(useAssign)) {
        return ("// " + note + "\n" + tsLhs + " = function(" + xarTsAnyParams(pns, null) + "): any {\n" + body + "};\n\n");
      } else if (al_equal(lang, "ts")) {
        return ("// " + note + "\nexport function " + nm + "(" + xarTsAnyParams(pns, null) + "): any {\n" + body + "}\n\n");
      } else {
        return ("// " + note + "\nfunction " + nm + "(" + pstr + ") {\n" + body + "}\n\n");
      }
    }
  }
}

/** Type every forwarder parameter `any` in TypeScript, since one forwarder spans several impls. */
export function xarTsAnyParams(pns: XarStrlist, acc: XarStrlist): string {
  if ((pns === null)) {
    return stringJoin(reverse(acc), ", ");
  } else {
    return xarTsAnyParams(tail(pns), cons((head(pns) + ": any"), acc));
  }
}

/**
 * Method names a trait exposes, read from the declaration when it is in scope and from the first
 * impl otherwise.
 */
export function xarTraitMethodLows(tf: unknown, impls: unknown): unknown {
  if ((tf === null)) {
    if ((impls === null)) {
      return null;
    } else {
      return xarMapList(
        xarImplMembers(head(impls)),
        ((d) => {
          return stringDowncase(xarImplMemberName(d));
        })
      );
    }
  } else {
    return xarMapList(
      xarTraitMethods(tf),
      ((d) => {
        return stringDowncase(al_str(head(d)));
      })
    );
  }
}

/**
 * Qualified forwarder identifier for a trait method in Py/JS (`m__cmp` when declared in module `m`),
 * or bare identifier in TS/Rust where the enclosing namespace qualifies it.
 */
export function xarTraitFwdIdent(mlow: string, tmod: unknown, lang: string, kw: unknown): string {
  const base = xarSanitizeIdent(mlow, lang, kw);
  if (((!(tmod === null)) && al_truthy(xarStrEq2(lang, "py", "js")))) {
    return xarFixIdentHead((xarModFlatPfx(tmod, lang, kw) + "__" + base), kw);
  } else {
    return base;
  }
}

/**
 * Emit every monomorphic forwarder of a trait once all its impls are known, skipping any method
 * name the trait's module already defines as an ordinary function.
 */
export function xarRenderTraitForwardersLoop(mlows: unknown, tkey: string, tf: unknown, recs: unknown, impls: unknown, env: unknown, emitMod: unknown, tsAssign: boolean, stbl: unknown, lang: unknown, kw: unknown, acc: XarStrlist): string {
  if ((mlows === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const mlow = head(mlows);
    const tmod = xarTraitKeyMod(tkey, stbl);
    const entries = xarImplEntriesFor(mlow, tkey, recs, lang, kw, env, emitMod, stbl, null);
    const skip = (al_bool((entries === null)) || al_bool((!(al_truthy(xarTraitOwnsMethodP(tkey, mlow, stbl))))));
    const nm = xarTraitFwdIdent(mlow, tmod, lang, kw);
    const tsLhs = (
      (al_truthy(tsAssign) && (!(tmod === null)))
        ? ("(" + xarFmtModPath(tmod, "ts", kw) + " as any)." + nm)
        : ""
    );
    const code = (
      al_truthy(skip)
        ? ""
        : xarRenderForwarderEx(nm, entries, xarForwarderParams(mlow, tf, impls, env, stbl, lang, kw), lang, xarTraitDispatchIdx(mlow, tf), tsLhs, env, stbl)
    );
    return xarRenderTraitForwardersLoop(tail(mlows), tkey, tf, recs, impls, env, emitMod, tsAssign, stbl, lang, kw, ((al_len(code) === 0n) ? acc : cons(code, acc)));
  }
}

/**
 * Monomorphic forwarders for one trait, emitted beside its last impl so bare and qualified
 * trait-method calls resolve in Py/JS/TS across both same-module and cross-module impls.
 */
export function xarRenderTraitForwarders(tkey: string, env: unknown, stbl: unknown, lang: unknown): string {
  const tf = xarTraitFormOf(tkey, stbl);
  const recs = xarTraitImplRecs(tkey, stbl);
  const impls = xarTraitImpls(tkey, stbl);
  const kw = xarEnvKw(env);
  const tmod = xarTraitKeyMod(tkey, stbl);
  const cm = xarEnvCurmod(env);
  const tsWrapNs = (al_equal(lang, "ts") && (al_bool((cm === null)) && al_bool((!(tmod === null)))));
  const tsAssign = (
    al_equal(lang, "ts") &&
    (al_bool((!(cm === null))) && (al_bool((!(tmod === null))) && al_bool((!(al_equal(cm, tmod))))))
  );
  const emitMod = cm;
  const body = xarRenderTraitForwardersLoop(xarTraitMethodLows(tf, impls), tkey, tf, recs, impls, env, emitMod, tsAssign, stbl, lang, kw, null);
  if ((al_truthy(tsWrapNs) && (al_len(body) > 0n))) {
    return ("export namespace " + xarFmtModPath(tmod, "ts", kw) + " {\n" + xarIndentBlock(body, "  ") + "}\n\n");
  } else {
    return body;
  }
}

/**
 * Render the Rust forwarders of a trait: a generic free function per declared method, bounded by the
 * trait so a bare trait-method call resolves for every impl, and a concrete forwarder when only an
 * impl is in scope or a single impl provides a method no argument dispatches on (nothing could infer
 * the generic's type parameter at a call).
 */
export function xarRustTraitFwdLoop(mlows: unknown, tkey: string, tf: unknown, recs: unknown, env: unknown, stbl: unknown, kw: unknown, acc: XarStrlist): string {
  if ((mlows === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const mlow = head(mlows);
    const defs = xarFilter(
      recs,
      ((r) => {
        return xarImplHasMemberP(xarImplRecForm(r), mlow);
      })
    );
    const decls = (
      (tf === null)
        ? null
        : xarFilter(
          xarTraitMethods(tf),
          ((d) => {
            return al_equal(stringDowncase(al_str(head(d))), mlow);
          })
        )
    );
    return xarRustTraitFwdLoop(tail(mlows), tkey, tf, recs, env, stbl, kw, (((defs === null) || (!(al_truthy(xarTraitOwnsMethodP(tkey, mlow, stbl))))) ? acc : (((!(decls === null)) && (tail(defs) === null) && (xarTraitDispatchIdxs(mlow, tf) === null)) ? cons(xarRustConcreteForwarder(mlow, tkey, head(defs), env, stbl, kw), acc) : ((!(decls === null)) ? cons(xarRustGenericForwarder(mlow, head(decls), tf, tkey, env, stbl, kw), acc) : ((!(tail(defs) === null)) ? acc : cons(xarRustConcreteForwarder(mlow, tkey, head(defs), env, stbl, kw), acc))))));
  }
}

/**
 * Emit the generic Rust forwarder of one declared trait method, taking its implementing arguments as
 * a bounded type parameter and calling the method through that bound.
 */
export function xarRustGenericForwarder(mlow: string, decl: unknown, tf: unknown, tkey: string, env: unknown, stbl: unknown, kw: unknown): string {
  const [_tr, tyvar] = xarTraitHdr(tf);
  const tv = (al_equal(tyvar, "") ? "A" : xarPascalIdent(tyvar, kw));
  const tvlow = (al_equal(tyvar, "") ? "a" : tyvar);
  const stblTp = xarStblWithTpset(stbl, mapPut(new Map(), tvlow, tv));
  const tname = xarTraitPascalIn(tkey, env, stbl, kw, "rust");
  const nm = xarSanitizeIdent(mlow, "rust", kw);
  const [_m, params, hasRet, ret] = xarTraitMethodParts(decl);
  const [pn, pt] = xarPrepStructFieldsIn(params, env, stblTp, "rust", kw, null, null);
  return ("// " + xarSanitizeComment(
    ("Alien resolves trait method " + mlow + " statically; this view forwards through the trait bound."),
    true
  ) + "\n" + "pub fn " + nm + "<" + tv + ": " + tname + (al_truthy(xarStrInListP(mlow, xarTraitDefaultLows(tf))) ? " + Clone" : "") + ">(" + xarPjtrMFmtFields(pn, pt, "Val", "", "", ", ", null) + ") -> " + (al_truthy(hasRet) ? xarRenderTypeIn(ret, "rust", kw, env, stblTp) : "Val") + " {\n    " + xarT18bRustFwdCall(tf, tv, nm, pn) + "\n}\n\n");
}

/**
 * Emit a concrete Rust forwarder for a method whose trait declaration is not in scope: call the
 * per-impl free function when the trait was never declared, or `<T as Trait>::m` when it was.
 */
export function xarRustConcreteForwarder(mlow: string, tkey: string, rec: unknown, env: unknown, stbl: unknown, kw: unknown): string {
  const impl = xarImplRecForm(rec);
  const imod = xarImplRecMod(rec);
  const [_traw, ty] = xarImplHdr(impl);
  const hasTrait = al_bool((!(xarTraitFormOf(tkey, stbl) === null)));
  const d = head(xarFilter(
    xarImplMembers(impl),
    ((m) => {
      return al_equal(stringDowncase(xarImplMemberName(m)), mlow);
    })
  ));
  const tystr = xarRenderTypeIn(ty, "rust", kw, env, xarStblRustDyn(stbl, "rust"));
  const tname = xarTraitPascalIn(tkey, env, stbl, kw, "rust");
  const nm = xarSanitizeIdent(mlow, "rust", kw);
  const target = (
    al_truthy(hasTrait)
      ? ("<" + tystr + " as " + tname + ">::" + nm)
      : xarImplFnNameFor((xarImplBaseRawIn(tkey, imod, ty) + "-" + mlow), imod, imod, "rust", kw)
  );
  const [params, hasRet, ret] = xarDefSigParts(d);
  const [pn, pt] = xarPrepStructFieldsIn(params, env, stbl, "rust", kw, null, null);
  return ("// " + xarSanitizeComment(
    ("Alien resolves trait method " + mlow + " statically; this view forwards to the single impl."),
    true
  ) + "\n" + "pub fn " + nm + "(" + xarPjtrMFmtFields(pn, pt, "Val", "", "", ", ", null) + ") -> " + (al_truthy(hasRet) ? xarRenderTypeIn(ret, "rust", kw, env, stbl) : "Val") + " {\n    " + target + "(" + stringJoin(pn, ", ") + ")\n}\n\n");
}

/** Monomorphic Rust forwarders for one trait, emitted in the trait's declaring module. */
export function xarRustTraitForwarders(tkey: string, env: unknown, stbl: unknown): string {
  const tf = xarTraitFormOf(tkey, stbl);
  const recs = xarTraitImplRecs(tkey, stbl);
  const impls = xarTraitImpls(tkey, stbl);
  return xarRustTraitFwdLoop(xarTraitMethodLows(tf, impls), tkey, tf, recs, env, stbl, xarEnvKw(env), null);
}

/**
 * Drop the trailing blank lines a nested rendered block carries, so an enclosing `impl` or class
 * closes right after its last item.
 */
export function xarTrimTrailingBlank(s: string): string {
  const n = al_len(s);
  if (((n >= 2n) && (al_at(s, al_wrap((n - 1n))) === 10n) && (al_at(s, al_wrap((n - 2n))) === 10n))) {
    return xarTrimTrailingBlank(al_sub(s, 0n, al_wrap((n - 1n))));
  } else {
    return s;
  }
}

/**
 * Render a Wave-T9C `(impl (Ord i64) ...)` declaration: the member bodies plus the idiomatic impl
 * bundle each target uses (Python class, frozen JS object, typed TS dictionary, Rust impl block).
 * When a trait was never declared in this unit, Rust emits plain functions instead of inventing an
 * `impl` block and TypeScript omits the undeclared interface annotation. Parameterized impls become
 * constrained generic classes, factories or `impl<...>` blocks.
 */
export function xarRenderImplEnv(f: unknown, env: unknown, stbl: unknown, lang: unknown): unknown {
  if ((al_equal(lang, "rust") &&
    al_truthy(xarT18bTkeyIsDynP(xarResolveTraitKeyEnv(al_str(xarT15ImplTrait(f)), env, stbl), stbl)))) {
    return xarT18bRustDynImpl(f, env, stbl);
  } else if (al_truthy(xarT15ImplP(f, env, stbl))) {
    return xarT15PjtrImpl(f, env, stbl, lang);
  } else {
    const [traw, ty] = xarImplHdr(f);
    const kw = xarEnvKw(env);
    const cm = xarEnvCurmod(env);
    const tkey = xarResolveTraitKeyEnv(traw, env, stbl);
    const tmod = xarTraitKeyMod(tkey, stbl);
    const hasTrait = al_bool((!(xarTraitFormOf(tkey, stbl) === null)));
    const tname = xarTraitPascalIn(traw, env, stbl, kw, lang);
    const label = xarImplLabelIn(tkey, tname, ty, env, stbl, kw, lang);
    const ds = xarImplMembers(f);
    const renamed = xarImplRenamedMembersIn(f, tkey, cm);
    const nms = xarImplMemberNamesIn(f, tkey, env, lang, kw);
    const tbl = xarImplMemberTable(ds, nms, lang, kw, null);
    const note = xarSanitizeComment(("Alien impl (" + tname + " " + xarTyExprLabel(ty) + ")"), true);
    const recs = xarTraitImplRecs(tkey, stbl);
    const isLast = xarImplIsLastRecP(f, cm, recs);
    const rsEmitFwd = (
      al_truthy(hasTrait)
        ? (al_equal(cm, tmod) ? xarImplIsLastInModP(f, cm, tmod, recs) : null)
        : isLast
    );
    const fwd = (al_equal(lang, "rust") ? (al_truthy(rsEmitFwd) ? xarRustTraitForwarders(tkey, env, stbl) : "") : ((!al_truthy(isLast)) ? "" : xarRenderTraitForwarders(tkey, env, stbl, lang)));
    const [tvars, bounds, stblIp] = xarImplTparams(f, stbl, lang, kw);
    const tystr = xarRenderTypeIn(ty, lang, kw, env, xarStblRustDyn(stblIp, lang));
    const cnote = (
      (tvars === null)
        ? ""
        : (" requires " + xarBoundsNoteIn(tvars, bounds, env, stbl, kw, lang, null))
    );
    if (al_equal(lang, "py")) {
      const bodies = xarRenderImplBodies(renamed, env, stbl, lang, null);
      return (bodies + "# " + note + cnote + "\nclass " + label + xarPyTgen(tvars, bounds, env, stbl, kw, null) + ":\n" + ((tbl === null) ? "    pass\n" : xarImplPyBinds(tbl, null)) + "\n" + fwd);
    } else if (al_equal(lang, "js")) {
      const bodies = xarRenderImplBodies(renamed, env, stbl, lang, null);
      return (bodies + "/** " + note + xarSanitizeComment(cnote, true) + ((tvars === null) ? "" : (" @template " + stringJoin(tvars, ", "))) + " @type {" + tname + "<" + xarSanitizeComment(tystr, true) + ">} */\n" + "const " + label + " = Object.freeze({" + ((tbl === null) ? "" : (" " + xarImplObjEntries(tbl, null) + " ")) + "});\n\n" + fwd);
    } else if ((al_equal(lang, "ts") && (!(tvars === null)))) {
      const bodies = xarRenderImplBodies(renamed, env, stbl, lang, null);
      const ents = xarTsImplEntries(f, ty, tbl, xarImplTpsetOf(tvars, f), env, stbl, kw);
      return (bodies + "/** " + note + " */\n" + "const " + label + " = " + xarBrTgen(tvars, bounds, env, stbl, kw, "ts", null) + "()" + (al_truthy(hasTrait) ? (": " + tname + "<" + tystr + ">") : "") + " => ({" + ((al_len(ents) === 0n) ? "" : (" " + ents + " ")) + "});\n\n" + fwd);
    } else if (al_equal(lang, "ts")) {
      const bodies = xarRenderImplBodies(renamed, env, stbl, lang, null);
      const tann = (al_truthy(hasTrait) ? (": " + tname + "<" + tystr + ">") : "");
      const ents = xarTsImplEntries(f, ty, tbl, new Map(), env, stbl, kw);
      return (bodies + "/** " + note + " */\n" + "const " + label + tann + " = {" + ((al_len(ents) === 0n) ? "" : (" " + ents + " ")) + "};\n\n" + fwd);
    } else if (al_truthy(hasTrait)) {
      return ("// " + note + "\nimpl" + xarBrTgen(tvars, bounds, env, stbl, kw, "rust", null) + " " + tname + " for " + tystr + " {\n" + xarTrimTrailingBlank(xarRenderImplRustItemsOf(f, env, stbl)) + "}\n\n" + fwd);
    } else {
      return ("// " + note + " (trait " + tname + " not declared in this unit)\n" + xarRenderImplBodies(renamed, env, stbl, "rust", null) + fwd);
    }
  }
}

/** Emit `this.field = field;` constructor assignments for a frozen JS struct class. */
export function xarJsStructAssigns(fs: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return bytesConcat(reverse(acc));
  } else {
    return xarJsStructAssigns(tail(fs), cons(("    this." + head(fs) + " = " + head(fs) + ";\n"), acc));
  }
}

/** Render an `(export ...)` form as a sanitized target-language comment listing exported symbols. */
export function xarRenderExport(args: unknown, lang: unknown): unknown {
  const cmt = (al_equal(lang, "py") ? "# export: " : "// export: ");
  const names = xarExportNames(args, null);
  return (cmt + xarSanitizeComment(stringJoin(names, ", "), null) + "\n\n");
}

/** Stringify the symbol list of an `(export ...)` declaration for comment rendering, tolerating malformed dotted tails. */
export function xarExportNames(args: unknown, acc: XarStrlist): XarStrlist {
  if (pairp(args)) {
    const a = head(args);
    const s = (symbolp(a) ? al_str(a) : formatSexp(a));
    return xarExportNames(tail(args), cons(s, acc));
  } else if ((args === null)) {
    return reverse(acc);
  } else {
    const s = (symbolp(args) ? al_str(args) : formatSexp(args));
    return reverse(cons(s, acc));
  }
}

/**
 * Prepare ADT variant fields for target emission, wrapping self-referential Rust field types in
 * `Box<...>`.
 */
export function xarPrepDataFieldsIn(fields: unknown, env: unknown, stbl: unknown, lang: unknown, kw: unknown, tlow: unknown, accN: unknown, accT: unknown, accRt: unknown): unknown {
  if ((!pairp(fields))) {
    return [reverse(accN), reverse(accT), reverse(accRt)];
  } else {
    const [fsym, hasTy, ty] = xarSplitTypedItem(head(fields));
    const fnm = xarSanitizeIdent(al_str(fsym), lang, kw);
    const fty = (al_truthy(hasTy) ? xarRenderTypeIn(ty, lang, kw, env, stbl) : null);
    const isSelf = (
      al_truthy(hasTy)
        ? (
          (symbolp(ty) && al_equal(stringDowncase(al_str(ty)), tlow)) ||
          (pairp(ty) && (symbolp(head(ty)) && al_equal(stringDowncase(al_str(head(ty))), tlow)))
        )
        : null
    );
    const baseR = ((fty === null) ? "Val" : fty);
    const rty = (al_truthy(isSelf) ? ("Box<" + baseR + ">") : baseR);
    return xarPrepDataFieldsIn(tail(fields), env, stbl, lang, kw, tlow, cons(fnm, accN), cons(fty, accT), cons(rty, accRt));
  }
}

/** Emit a JSDoc `/ ** ... * /` signature comment for a JS ADT variant constructor function. */
export function xarJsDataJsdoc(fs: unknown, ts: unknown, retTy: unknown, tvars: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    const acc1 = ((tvars === null) ? acc : cons(("@template " + stringJoin(tvars, ", ")), acc));
    const acc2 = cons(("@returns {" + retTy + "}"), acc1);
    return ("/** " + xarSanitizeComment(stringJoin(reverse(acc2), " "), true) + " */\n");
  } else {
    const ty = ((head(ts) === null) ? "*" : head(ts));
    return xarJsDataJsdoc(tail(fs), tail(ts), retTy, tvars, cons(("@param {" + ty + "} " + head(fs)), acc));
  }
}

/** Check whether any variant alias entry in a Python ADT shares the ADT's own class name `tname`. */
export function xarPyDataHasSelfP(nms: unknown, tname: unknown, aliasGen: unknown): unknown {
  if ((nms === null)) {
    return null;
  } else if ((al_equal(head(nms), tname) || al_equal(head(nms), (tname + aliasGen)))) {
    return true;
  } else {
    return xarPyDataHasSelfP(tail(nms), tname, aliasGen);
  }
}

/**
 * Render an ADT as frozen Python dataclasses for each variant followed by a union type alias,
 * avoiding runtime clobbering of `class T` whenever any variant shares the ADT's exact class name.
 */
export function xarRenderDataPyIn(variants: unknown, env: unknown, tname: unknown, tlow: unknown, tvars: unknown, stbl: unknown, kw: unknown, accCls: unknown, accNm: unknown): unknown {
  const clsGen = ((tvars === null) ? "" : ("(Generic[" + stringJoin(tvars, ", ") + "])"));
  const aliasGen = ((tvars === null) ? "" : ("[" + stringJoin(tvars, ", ") + "]"));
  if ((variants === null)) {
    const hasSelf = xarPyDataHasSelfP(accNm, tname, aliasGen);
    const alias = ((accNm === null) ? (tname + " = object\n\n") : (((tail(accNm) === null) && al_truthy(hasSelf)) ? "" : (al_truthy(hasSelf) ? ("# union " + tname + " = " + stringJoin(reverse(accNm), " | ") + "\n\n") : (tname + " = " + stringJoin(reverse(accNm), " | ") + "\n\n"))));
    return (bytesConcat(reverse(accCls)) + alias);
  } else {
    const v = head(variants);
    const vraw = (pairp(v) ? al_str(head(v)) : al_str(v));
    const cname = xarLookupPascalIn(vraw, env, stbl, kw, "py");
    const fields = (pairp(v) ? tail(v) : null);
    const [fnames, ftypes, _rtypes] = xarPrepDataFieldsIn(fields, env, stbl, "py", kw, tlow, null, null, null);
    const flines = (
      (fnames === null)
        ? "    pass\n"
        : xarPjtrMFmtFields(fnames, ftypes, "object", "    ", "\n", "", null)
    );
    const cls = ("@dataclass(frozen=True)\nclass " + cname + clsGen + ":\n" + flines + "\n");
    return xarRenderDataPyIn(tail(variants), env, tname, tlow, tvars, stbl, kw, cons(cls, accCls), cons((cname + aliasGen), accNm));
  }
}

/** Render an ADT as a `#[derive(Debug, Clone, PartialEq)] pub enum` with `Box<T>` on recursive fields. */
export function xarRenderDataRustIn(variants: unknown, env: unknown, tname: unknown, tlow: unknown, tvars: unknown, stbl: unknown, kw: unknown, acc: unknown): unknown {
  const tgen = ((tvars === null) ? "" : ("<" + stringJoin(tvars, ", ") + ">"));
  if ((variants === null)) {
    return ("#[derive(Debug, Clone, PartialEq)]\npub enum " + tname + tgen + " {\n" + bytesConcat(reverse(acc)) + "}\n\n");
  } else {
    const v = head(variants);
    const vraw = (pairp(v) ? al_str(head(v)) : al_str(v));
    const cname = xarLookupPascalIn(vraw, env, stbl, kw, "rust");
    const fields = (pairp(v) ? tail(v) : null);
    const [_fn, _ft, rtypes] = xarPrepDataFieldsIn(fields, env, stbl, "rust", kw, tlow, null, null, null);
    const line = (
      (rtypes === null)
        ? ("    " + cname + ",\n")
        : ("    " + cname + "(" + stringJoin(rtypes, ", ") + "),\n")
    );
    return xarRenderDataRustIn(tail(variants), env, tname, tlow, tvars, stbl, kw, cons(line, acc));
  }
}

/**
 * Render an ADT as a discriminated TypeScript union type plus exported constructor functions using
 * the collision-free tag.
 */
export function xarRenderDataTsIn(variants: unknown, env: unknown, tname: unknown, tlow: unknown, tvars: unknown, stbl: unknown, kw: unknown, dtag: unknown, accTy: unknown, accFn: unknown): unknown {
  const tgen = ((tvars === null) ? "" : ("<" + stringJoin(tvars, ", ") + ">"));
  if ((variants === null)) {
    const tline = ("export type " + tname + tgen + " = " + ((accTy === null) ? "never" : stringJoin(reverse(accTy), " | ")) + ";\n");
    return (tline + bytesConcat(reverse(accFn)) + "\n");
  } else {
    const v = head(variants);
    const vraw = (pairp(v) ? al_str(head(v)) : al_str(v));
    const cname = xarLookupPascalIn(vraw, env, stbl, kw, "ts");
    const fields = (pairp(v) ? tail(v) : null);
    const [fnames, ftypes, _rt] = xarPrepDataFieldsIn(fields, env, stbl, "ts", kw, tlow, null, null, null);
    const vty = (
      (fnames === null)
        ? ("{ " + dtag + ": \"" + cname + "\" }")
        : ("{ " + dtag + ": \"" + cname + "\"; " + xarPjtrMFmtFields(fnames, ftypes, "unknown", "", "", "; ", null) + " }")
    );
    const fparams = xarFmtTsParams(fnames, ftypes, null);
    const retObj = (
      (fnames === null)
        ? ("{ " + dtag + ": \"" + cname + "\" }")
        : ("{ " + dtag + ": \"" + cname + "\", " + stringJoin(fnames, ", ") + " }")
    );
    const fn = ("export function " + cname + tgen + "(" + fparams + "): " + tname + tgen + " { return " + retObj + "; }\n");
    return xarRenderDataTsIn(tail(variants), env, tname, tlow, tvars, stbl, kw, dtag, cons(vty, accTy), cons(fn, accFn));
  }
}

/**
 * Render an ADT as a JSDoc `@typedef` tagged union plus constructor functions using the
 * collision-free discriminant tag.
 */
export function xarRenderDataJsIn(variants: unknown, env: unknown, tname: unknown, tlow: unknown, tvars: unknown, stbl: unknown, kw: unknown, dtag: unknown, accTy: unknown, accFn: unknown): unknown {
  const tmpl = ((tvars === null) ? "" : ("@template " + stringJoin(tvars, ", ") + " "));
  const retT = ((tvars === null) ? tname : (tname + "<" + stringJoin(tvars, ", ") + ">"));
  if ((variants === null)) {
    const tdef = ("/** " + tmpl + "@typedef {" + xarSanitizeComment(((accTy === null) ? "Object" : stringJoin(reverse(accTy), " | ")), true) + "} " + xarSanitizeComment(tname, true) + " */\n");
    return (tdef + bytesConcat(reverse(accFn)) + "\n");
  } else {
    const v = head(variants);
    const vraw = (pairp(v) ? al_str(head(v)) : al_str(v));
    const cname = xarLookupPascalIn(vraw, env, stbl, kw, "js");
    const fields = (pairp(v) ? tail(v) : null);
    const [fnames, ftypes, _rt] = xarPrepDataFieldsIn(fields, env, stbl, "js", kw, tlow, null, null, null);
    const vty = (
      (fnames === null)
        ? ("{ " + dtag + ": \"" + cname + "\" }")
        : ("{ " + dtag + ": \"" + cname + "\", " + xarPjtrMFmtFields(fnames, ftypes, "*", "", "", ", ", null) + " }")
    );
    const jsdoc = xarJsDataJsdoc(fnames, ftypes, retT, tvars, null);
    const fparams = stringJoin(fnames, ", ");
    const retObj = (
      (fnames === null)
        ? ("{ " + dtag + ": \"" + cname + "\" }")
        : ("{ " + dtag + ": \"" + cname + "\", " + stringJoin(fnames, ", ") + " }")
    );
    const fn = (jsdoc + "function " + cname + "(" + fparams + ") { return " + retObj + "; }\n");
    return xarRenderDataJsIn(tail(variants), env, tname, tlow, tvars, stbl, kw, dtag, cons(vty, accTy), cons(fn, accFn));
  }
}

/**
 * Dispatch a `(data ...)` ADT declaration to Python, JS, TS, or Rust using its precomputed
 * discriminant tag and type params.
 */
export function xarRenderDataEnv(form: unknown, env: unknown, stbl: unknown, lang: unknown): unknown {
  const [_tsym, tnameRaw, tparams] = xarSplitTypeHdr(head(tail(form)));
  const tlow = stringDowncase(tnameRaw);
  const kw = xarEnvKw(env);
  const tname = xarLookupPascalIn(tnameRaw, env, stbl, kw, lang);
  const [tvars, tpset] = xarDisambigTparams(tparams, kw, null);
  const stblTp = xarStblRustDyn(xarStblWithHdrParams(stbl, tpset, tparams), lang);
  const variants = tail(tail(form));
  const cm = xarEnvCurmod(env);
  const dkey = ((cm === null) ? tlow : (cm + "/" + tlow));
  const dt = ((stbl === null) ? null : (stbl.get(("__adt_dtag_" + dkey)) ?? null));
  const dtag = ((dt === null) ? "tag" : dt);
  if (al_equal(lang, "py")) {
    return xarRenderDataPyIn(variants, env, tname, tlow, tvars, stblTp, kw, null, null);
  } else if (al_equal(lang, "js")) {
    return xarRenderDataJsIn(variants, env, tname, tlow, tvars, stblTp, kw, dtag, null, null);
  } else if (al_equal(lang, "ts")) {
    return xarRenderDataTsIn(variants, env, tname, tlow, tvars, stblTp, kw, dtag, null, null);
  } else {
    return xarRenderDataRustIn(variants, env, tname, tlow, tvars, stblTp, kw, null);
  }
}

/**
 * Render a `(type Alias Target)` or generic `(type (Alias tp1 ...) Target)` alias declaration across
 * Python (PEP 695), JS (JSDoc `@typedef`), TypeScript (`export type`), and Rust (`pub type`).
 */
export function xarRenderTypeAliasEnv(form: unknown, env: unknown, stbl: unknown, lang: unknown): unknown {
  const [_tsym, tnameRaw, tparams] = xarSplitTypeHdr(head(tail(form)));
  const targetTy = head(tail(tail(form)));
  const kw = xarEnvKw(env);
  const cname = xarLookupPascalIn(tnameRaw, env, stbl, kw, lang);
  const [tvars, tpset] = xarDisambigTparams(tparams, kw, null);
  const stblTp = xarStblRustDyn(xarStblWithHdrParams(stbl, tpset, tparams), lang);
  const rhs = xarRenderTypeIn(targetTy, lang, kw, env, stblTp);
  if (al_equal(lang, "py")) {
    const tgen = ((tvars === null) ? "" : ("[" + stringJoin(tvars, ", ") + "]"));
    return ("type " + cname + tgen + " = " + rhs + "\n\n");
  } else if (al_equal(lang, "js")) {
    const tmpl = ((tvars === null) ? "" : ("@template " + stringJoin(tvars, ", ") + " "));
    return ("/** " + tmpl + "@typedef {" + xarSanitizeComment(rhs, true) + "} " + xarSanitizeComment(cname, true) + " */\n\n");
  } else if (al_equal(lang, "ts")) {
    const tgen = ((tvars === null) ? "" : ("<" + stringJoin(tvars, ", ") + ">"));
    return ("export type " + cname + tgen + " = " + rhs + ";\n\n");
  } else {
    const tgen = ((tvars === null) ? "" : ("<" + stringJoin(tvars, ", ") + ">"));
    return ("pub type " + cname + tgen + " = " + rhs + ";\n\n");
  }
}

/**
 * Tail-recursively prepend an indentation prefix to every non-empty line in a rendered multi-line
 * block.
 */
export function xarIndentLinesLoop(s: unknown, i: unknown, n: unknown, pad: unknown, start: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    if ((start < n)) {
      return bytesConcat(reverse(cons(al_sub(s, start, n), cons(pad, acc))));
    } else {
      return bytesConcat(reverse(acc));
    }
  } else if ((al_at(s, i) === 10n)) {
    const line = al_sub(s, start, al_wrap((i + 1n)));
    if ((i === start)) {
      return xarIndentLinesLoop(s, al_wrap((i + 1n)), n, pad, al_wrap((i + 1n)), cons("\n", acc));
    } else {
      return xarIndentLinesLoop(s, al_wrap((i + 1n)), n, pad, al_wrap((i + 1n)), cons(line, cons(pad, acc)));
    }
  } else {
    return xarIndentLinesLoop(s, al_wrap((i + 1n)), n, pad, start, acc);
  }
}

/**
 * Indent every non-blank line of a rendered code block (used when nesting TS namespaces and Rust `pub
 * mod` blocks).
 */
export function xarIndentBlock(s: unknown, pad: unknown): unknown {
  return xarIndentLinesLoop(s, 0n, al_len(s), pad, 0n, null);
}

/** Parse optional `:as <alias>` and `:only (<syms>)` modifiers from an `(import ...)` form. */
export function xarParseImportOpts(opts: unknown, hasAl: unknown, alias: unknown, hasOn: unknown, onlys: unknown): unknown {
  if ((!pairp(opts))) {
    return [hasAl, alias, hasOn, onlys];
  } else {
    const kw = head(opts);
    if ((symbolp(kw) && pairp(tail(opts)))) {
      const ks = stringDowncase(al_str(kw));
      if (al_equal(ks, ":as")) {
        return xarParseImportOpts(tail(tail(opts)), true, head(tail(opts)), hasOn, onlys);
      } else if (al_equal(ks, ":only")) {
        return xarParseImportOpts(tail(tail(opts)), hasAl, alias, true, head(tail(opts)));
      } else {
        return [hasAl, alias, hasOn, onlys];
      }
    } else {
      return [hasAl, alias, hasOn, onlys];
    }
  }
}

/** Sanitize a list of imported symbol names into target-language identifiers. */
export function xarSanSymList(xs: unknown, lang: unknown, kw: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if (pairp(xs)) {
    return xarSanSymList(tail(xs), lang, kw, cons(xarSanitizeIdent(al_str(head(xs)), lang, kw), acc));
  } else {
    return reverse(acc);
  }
}

/**
 * Format TypeScript `:only` ES import specifiers while filtering out `(module, chosen-id)` pairs
 * already emitted in `seen`, adding `as <alias>` when prescan disambiguated a colliding name.
 */
export function xarTsFmtOnlySpecsSeen(onlyL: unknown, mlow: unknown, stbl: unknown, seen: unknown, acc: unknown): unknown {
  if ((onlyL === null)) {
    return [reverse(acc), seen];
  } else {
    const symId = head(onlyL);
    const chosen = ((stbl === null) ? symId : al_map_get_or(stbl, ("__ts_ext_only_" + mlow + ":" + symId), symId));
    const skey = ("only:" + mlow + ":" + chosen);
    if (seen.has(skey)) {
      return xarTsFmtOnlySpecsSeen(tail(onlyL), mlow, stbl, seen, acc);
    } else {
      const spec = (al_equal(chosen, symId) ? symId : (symId + " as " + chosen));
      return xarTsFmtOnlySpecsSeen(tail(onlyL), mlow, stbl, mapPut(seen, skey, true), cons(spec, acc));
    }
  }
}

/** Format TypeScript `:only` ES import specifiers without prior-emission filtering. */
export function xarTsFmtOnlySpecs(onlyL: unknown, mlow: unknown, stbl: unknown, acc: unknown): unknown {
  const [specs, _seen] = xarTsFmtOnlySpecsSeen(onlyL, mlow, stbl, new Map(), acc);
  return stringJoin(specs, ", ");
}

/**
 * Render an external TypeScript ES `import` while deduplicating individual `:only` bindings and
 * namespace aliases against `seen` so overlapping hoisted/top-level imports never redeclare bindings.
 */
export function xarTsRenderExtImportSeen(args: unknown, stbl: unknown, seen: unknown): unknown {
  if (((args === null) || (!symbolp(head(args))))) {
    return ["", seen];
  } else {
    const mraw = al_str(head(args));
    const mlow = stringDowncase(mraw);
    const kw = xarStblKw(stbl, "ts");
    const mpath = ("./" + stringJoin(xarSplitDotLoop(mraw, 0n, al_len(mraw), 0n, null), "/"));
    const msan = xarSanitizeIdent(mraw, "ts", kw);
    const [hasAl, alias, hasOn, onlys] = xarParseImportOpts(tail(args), null, null, null, null);
    const onlyL = (
      (al_truthy(hasOn) && al_truthy(xarProperListP(onlys)))
        ? xarSanSymList(onlys, "ts", kw, null)
        : null
    );
    if ((!(onlyL === null))) {
      const [specs, seen2] = xarTsFmtOnlySpecsSeen(onlyL, mlow, stbl, seen, null);
      if ((specs === null)) {
        return ["", seen2];
      } else {
        const acmt = (al_truthy(hasAl) ? (" // as " + xarSanitizeComment(al_str(alias), null)) : "");
        return [("import { " + stringJoin(specs, ", ") + " } from " + xarEscapeStr(mpath) + ";" + acmt + "\n\n"), seen2];
      }
    } else {
      const wantId = (al_truthy(hasAl) ? xarSanitizeIdent(al_str(alias), "ts", kw) : msan);
      const chosen = ((stbl === null) ? wantId : al_map_get_or(stbl, ("__ts_ext_id_" + mlow + ":" + wantId), wantId));
      const skey = ("mod:" + mlow + ":" + chosen);
      if (seen.has(skey)) {
        return ["", seen];
      } else {
        return [("import * as " + chosen + " from " + xarEscapeStr(mpath) + ";\n\n"), mapPut(seen, skey, true)];
      }
    }
  }
}

/** Format `:only` import symbols for Rust, preserving PascalCase for traits declared in inline module `mlow`. */
export function xarRustOnlySyms(xs: unknown, mlow: string, stbl: unknown, kw: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return reverse(acc);
  } else {
    const raw = al_str(head(xs));
    const low = stringDowncase(raw);
    const tkey = (mlow + "/" + low);
    const nm = (
      ((!(stbl === null)) && stbl.has(("__trait_" + tkey)))
        ? (() => {
          const hit = (stbl.get(("__trait_pascal_" + tkey)) ?? null);
          return xarFixIdentHead(((hit === null) ? xarPascalLoop(raw, 0n, al_len(raw), true, null) : hit), kw);
        })()
        : xarSanitizeIdent(raw, "rust", kw)
    );
    return xarRustOnlySyms(tail(xs), mlow, stbl, kw, cons(nm, acc));
  }
}

/**
 * Render an `(import ...)` form per target (eliding flattened inline-module imports in Py/JS,
 * emitting `use crate::...` in Rust, and honoring disambiguated TS external import aliases).
 */
export function xarRenderImportIn(args: unknown, lang: unknown, stbl: unknown): unknown {
  if (((args === null) || (!symbolp(head(args))))) {
    return "";
  } else {
    const mraw = al_str(head(args));
    const mlow = stringDowncase(mraw);
    if ((al_truthy(xarStrEq2(lang, "py", "js")) && al_truthy(xarInlineModP(mlow, stbl)))) {
      return "";
    } else {
      const kw = xarStblKw(stbl, lang);
      const [hasAl, alias, hasOn, onlys] = xarParseImportOpts(tail(args), null, null, null, null);
      const onlyL = (
        (al_truthy(hasOn) && al_truthy(xarProperListP(onlys)))
          ? xarSanSymList(onlys, lang, kw, null)
          : null
      );
      if (al_equal(lang, "py")) {
        const mp = xarFmtModPath(mraw, "py", kw);
        if ((!(onlyL === null))) {
          const acmt = (al_truthy(hasAl) ? ("  # as " + xarSanitizeComment(al_str(alias), null)) : "");
          return ("from " + mp + " import " + stringJoin(onlyL, ", ") + acmt + "\n\n");
        } else if (al_truthy(hasAl)) {
          return ("import " + mp + " as " + xarSanitizeIdent(al_str(alias), "py", kw) + "\n\n");
        } else {
          return ("import " + mp + "\n\n");
        }
      } else if (al_equal(lang, "js")) {
        const ap = (al_truthy(hasAl) ? (" as " + al_str(alias)) : "");
        const op = ((!(onlyL === null)) ? (" (" + stringJoin(onlyL, ", ") + ")") : "");
        return ("// import " + xarSanitizeComment((mraw + ap + op), null) + "\n\n");
      } else if (al_equal(lang, "ts")) {
        if (al_truthy(xarInlineModP(mlow, stbl))) {
          const mp = xarFmtModPath(mraw, "ts", kw);
          if ((!(onlyL === null))) {
            const acmt = (al_truthy(hasAl) ? (" // as " + xarSanitizeComment(al_str(alias), null)) : "");
            return ("const { " + stringJoin(onlyL, ", ") + " } = " + mp + ";" + acmt + "\n\n");
          } else if (al_truthy(hasAl)) {
            const alLow = stringDowncase(al_str(alias));
            const alId = xarSanitizeIdent(al_str(alias), "ts", kw);
            if (al_truthy(xarInlineModRootP(alLow, stbl))) {
              return ("// local namespace alias " + xarSanitizeComment(al_str(alias), null) + " -> " + mp + "\n\n");
            } else {
              return ("import " + alId + " = " + mp + ";\n\n");
            }
          } else {
            return ("// local namespace " + mp + "\n\n");
          }
        } else {
          const mpath = ("./" + stringJoin(xarSplitDotLoop(mraw, 0n, al_len(mraw), 0n, null), "/"));
          const msan = xarSanitizeIdent(mraw, "ts", kw);
          if ((!(onlyL === null))) {
            const acmt = (al_truthy(hasAl) ? (" // as " + xarSanitizeComment(al_str(alias), null)) : "");
            return ("import { " + xarTsFmtOnlySpecs(onlyL, mlow, stbl, null) + " } from " + xarEscapeStr(mpath) + ";" + acmt + "\n\n");
          } else if (al_truthy(hasAl)) {
            const wantId = xarSanitizeIdent(al_str(alias), "ts", kw);
            const chosen = ((stbl === null) ? wantId : al_map_get_or(stbl, ("__ts_ext_id_" + mlow + ":" + wantId), wantId));
            return ("import * as " + chosen + " from " + xarEscapeStr(mpath) + ";\n\n");
          } else {
            const chosen = ((stbl === null) ? msan : al_map_get_or(stbl, ("__ts_ext_id_" + mlow + ":" + msan), msan));
            return ("import * as " + chosen + " from " + xarEscapeStr(mpath) + ";\n\n");
          }
        }
      } else {
        const mp0 = xarFmtModPath(mraw, "rust", kw);
        const mp = (al_truthy(xarInlineModP(mlow, stbl)) ? ("crate::" + mp0) : mp0);
        if ((!(onlyL === null))) {
          const acmt = (al_truthy(hasAl) ? (" // as " + xarSanitizeComment(al_str(alias), null)) : "");
          const rsOnly = (
            (al_truthy(xarInlineModP(mlow, stbl)) && (!(stbl === null)) && stbl.has("__has_traits"))
              ? xarRustOnlySyms(onlys, mlow, stbl, kw, null)
              : onlyL
          );
          return ("use " + mp + "::{" + stringJoin(rsOnly, ", ") + "};" + acmt + "\n\n");
        } else if (al_truthy(hasAl)) {
          return ("use " + mp + " as " + xarSanitizeIdent(al_str(alias), "rust", kw) + ";\n\n");
        } else {
          return ("use " + mp + "::*;\n\n");
        }
      }
    }
  }
}

/** Wrap a rendered module body in nested `pub mod seg { ... }` blocks for dotted module paths in Rust. */
export function xarWrapRustMods(segs: unknown, body: unknown, kw: unknown): unknown {
  if ((segs === null)) {
    return body;
  } else {
    const inner = xarWrapRustMods(tail(segs), body, kw);
    const nm = xarSanitizeIdent(head(segs), "rust", kw);
    return ("pub mod " + nm + " {\n" + xarIndentBlock(inner, "    ") + "}\n");
  }
}

/**
 * Pre-register flattened `mod__fn` names of an inline module's definitions in the `used` set for
 * Py/JS.
 */
export function xarCollectModFlatDefs(forms: unknown, lang: unknown, kw: unknown, mlow: unknown, used: unknown): unknown {
  if ((forms === null)) {
    return used;
  } else {
    const f = head(forms);
    const rem = tail(forms);
    if ((pairp(f) &&
      symbolp(head(f)) &&
      (xarProperListLen(f) >= 3n) &&
      (((al_equal(al_str(head(f)), "defun") ||
            al_equal(al_str(head(f)), "defun-local") ||
            al_equal(al_str(head(f)), "def") ||
            al_equal(al_str(head(f)), "def-")) &&
          al_truthy(xarFnHdrP(head(tail(f))))) ||
        (al_equal(al_str(head(f)), "defmacro") && symbolp(head(tail(f))))))) {
      const [_fsym, fraw, _tps] = xarSplitFnHdr(head(tail(f)));
      const baseFn = xarSanitizeIdent(fraw, lang, kw);
      const flatFn = xarFixIdentHead((xarModFlatPfx(mlow, lang, kw) + "__" + baseFn), kw);
      return xarCollectModFlatDefs(rem, lang, kw, mlow, mapPut(used, flatFn, true));
    } else {
      return xarCollectModFlatDefs(rem, lang, kw, mlow, used);
    }
  }
}

/**
 * Seed the `used` set with all top-level and flattened inline-module function names to prevent local
 * binder shadowing.
 */
export function xarCollectTopDefsLoop(forms: unknown, lang: unknown, kw: unknown, curmod: unknown, used: unknown): unknown {
  if ((forms === null)) {
    return used;
  } else {
    const f = head(forms);
    const rem = tail(forms);
    if ((!(pairp(f) && symbolp(head(f))))) {
      return xarCollectTopDefsLoop(rem, lang, kw, curmod, used);
    } else {
      const hn = al_str(head(f));
      const flen = xarProperListLen(f);
      if (((flen >= 3n) &&
        (((al_equal(hn, "defun") ||
              al_equal(hn, "defun-local") ||
              al_equal(hn, "def") ||
              al_equal(hn, "def-")) &&
            al_truthy(xarFnHdrP(head(tail(f))))) ||
          (al_equal(hn, "defmacro") && symbolp(head(tail(f))))))) {
        const [_fsym, fraw, _tps] = xarSplitFnHdr(head(tail(f)));
        const baseFn = xarSanitizeIdent(fraw, lang, kw);
        const u1 = mapPut(used, baseFn, true);
        const u2 = (
          ((!(curmod === null)) && al_truthy(xarStrEq2(lang, "py", "js")))
            ? mapPut(u1, xarFixIdentHead((xarModFlatPfx(curmod, lang, kw) + "__" + baseFn), kw), true)
            : u1
        );
        return xarCollectTopDefsLoop(rem, lang, kw, curmod, u2);
      } else if ((al_equal(hn, "module") &&
        (flen >= 2n) &&
        symbolp(head(tail(f))) &&
        al_truthy(xarStrEq2(lang, "py", "js")))) {
        const mlow = stringDowncase(al_str(head(tail(f))));
        const u1 = xarCollectModFlatDefs(tail(tail(f)), lang, kw, mlow, used);
        return xarCollectTopDefsLoop(rem, lang, kw, curmod, u1);
      } else {
        return xarCollectTopDefsLoop(rem, lang, kw, curmod, used);
      }
    }
  }
}

/**
 * Top-level (and module-level) defs shadow same-named builtins, as in the compiler: record every def's raw name in the
 * environment's rename map so heads/values with that name render as ordinary user calls, never as builtin helpers.
 */
export function xarSeedDefNamesLoop(forms: unknown, rmap: unknown, lang: unknown, kw: unknown, curmod: unknown): unknown {
  if ((forms === null)) {
    return rmap;
  } else {
    const f = head(forms);
    if ((pairp(f) &&
      symbolp(head(f)) &&
      (xarProperListLen(f) >= 3n) &&
      (((al_eq(head(f), sym("def")) ||
            al_eq(head(f), sym("defun")) ||
            al_eq(head(f), sym("def-")) ||
            al_eq(head(f), sym("defun-local"))) &&
          al_truthy(xarFnHdrP(head(tail(f))))) ||
        (al_eq(head(f), sym("defmacro")) && symbolp(head(tail(f))))))) {
      const [_fsym, raw, _tps] = xarSplitFnHdr(head(tail(f)));
      const base = xarSanitizeIdent(raw, lang, kw);
      const nm = (
        ((!(curmod === null)) && (al_equal(lang, "py") || al_equal(lang, "js")))
          ? xarFixIdentHead((xarModFlatPfx(curmod, lang, kw) + "__" + base), kw)
          : base
      );
      return xarSeedDefNamesLoop(tail(forms), mapPut(rmap, raw, nm), lang, kw, curmod);
    } else {
      return xarSeedDefNamesLoop(tail(forms), rmap, lang, kw, curmod);
    }
  }
}

/**
 * Populate a scope environment's `used` set and builtin-shadowing `rmap` from all definitions in a
 * form list, using canonical module-aware impl member names when `stbl` is supplied.
 */
export function xarEnvSeedTopDefsIn(forms0: unknown, env: unknown, stbl: unknown, lang: unknown): unknown {
  const forms = xarExpandImplFormsIn(forms0, env, stbl, null);
  const kw = xarEnvKw(env);
  const u1 = xarCollectTopDefsLoop(forms, lang, kw, xarEnvCurmod(env), xarEnvUsed(env));
  const rm = xarSeedDefNamesLoop(forms, xarEnvRmap(env), lang, kw, xarEnvCurmod(env));
  return [rm, u1, kw, xarEnvCurmod(env), xarEnvAliases(env), xarEnvUnqual(env)];
}

/** Populate a scope environment's `used` set and builtin-shadowing `rmap` without a symbol table. */
export function xarEnvSeedTopDefs(forms0: unknown, env: unknown, lang: unknown): unknown {
  return xarEnvSeedTopDefsIn(forms0, env, null, lang);
}

/** Decide whether a parsed declaration form accepts an attached docblock (`def*`, `struct`, `defstruct`, `data`, `type`, `module`, `defmacro`). */
export function xarDocblockFormP(f: unknown): unknown {
  if ((pairp(f) && symbolp(head(f)))) {
    const hn = al_str(head(f));
    return (
      al_equal(hn, "def") ||
      (
        al_equal(hn, "def-") ||
        (
          al_equal(hn, "defun") ||
          (
            al_equal(hn, "defun-local") ||
            (
              al_equal(hn, "struct") ||
              (
                al_equal(hn, "defstruct") ||
                (
                  al_equal(hn, "data") ||
                  (
                    al_equal(hn, "type") ||
                    (
                      al_equal(hn, "module") ||
                      (
                        al_equal(hn, "defmacro") ||
                        (
                          al_equal(hn, "extern-c") ||
                          (al_equal(hn, "export-c") || (al_equal(hn, "trait") || al_equal(hn, "impl")))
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
  } else {
    return null;
  }
}

/** Format sanitized docblock lines with a line-comment prefix (`# ` or `/// `), emitting bare prefixes on blank interior lines. */
export function xarRenderDocPrefixLoop(lines: unknown, pfx: unknown, emptyLine: unknown, acc: unknown): unknown {
  if ((lines === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const clean = xarSanitizeComment(head(lines), null);
    const ln = (al_truthy(xarDocBlankLineP(clean)) ? emptyLine : (pfx + clean + "\n"));
    return xarRenderDocPrefixLoop(tail(lines), pfx, emptyLine, cons(ln, acc));
  }
}

/** Format interior lines of a multi-line JSDoc comment with ` * ` prefixes while escaping embedded `* /` sequences. */
export function xarRenderDocJsdocBody(lines: unknown, acc: unknown): unknown {
  if ((lines === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const clean = xarSanitizeComment(head(lines), true);
    const ln = (al_truthy(xarDocBlankLineP(clean)) ? " *\n" : (" * " + clean + "\n"));
    return xarRenderDocJsdocBody(tail(lines), cons(ln, acc));
  }
}

/** Render extracted docblock lines into native comment syntax for Python (`#`), JS/TS (`/ ** ... * /`), Rust/C++20 (`///`), Go (`//`), or Erlang (`%%`). */
export function xarRenderDocblockLines(lines: unknown, lang: unknown): unknown {
  if ((lines === null)) {
    return "";
  } else if (al_equal(lang, "py")) {
    return xarRenderDocPrefixLoop(lines, "# ", "#\n", null);
  } else if ((al_equal(lang, "js") || al_equal(lang, "ts"))) {
    if ((tail(lines) === null)) {
      return ("/** " + xarSanitizeComment(head(lines), true) + " */\n");
    } else {
      return ("/**\n" + xarRenderDocJsdocBody(lines, null) + " */\n");
    }
  } else if ((al_equal(lang, "rust") || al_equal(lang, "cpp") || al_equal(lang, "swift"))) {
    return xarRenderDocPrefixLoop(lines, "/// ", "///\n", null);
  } else if (al_truthy(xarStrEq2(lang, "go", "kotlin"))) {
    return xarRenderDocPrefixLoop(lines, "// ", "//\n", null);
  } else if (al_equal(lang, "erl")) {
    return xarRenderDocPrefixLoop(lines, "%% ", "%%\n", null);
  } else {
    return "";
  }
}

/** Look up and render the scanned docblock for an indexed top-level or module-level declaration when present. */
export function xarRenderDocblockFor(f: unknown, docmap: unknown, docPfx: unknown, idx: unknown, lang: unknown): unknown {
  if (((docmap === null) || (al_len(docPfx) === 0n) || (!al_truthy(xarDocblockFormP(f))))) {
    return "";
  } else {
    const lines = (docmap.get((docPfx + al_str(idx))) ?? null);
    if ((lines === null)) {
      return "";
    } else {
      return xarRenderDocblockLines(lines, lang);
    }
  }
}

/**
 * Return true when a form is an external TypeScript `(import ...)` targeting a module not defined
 * inline in the current file (and therefore emitted as a top-level ES `import ... from "..."`).
 */
export function xarTsExtImportP(f: unknown, stbl: unknown): unknown {
  return (
    pairp(f) &&
    (
      symbolp(head(f)) &&
      (
        al_equal(al_str(head(f)), "import") &&
        (
          pairp(tail(f)) &&
          (
            symbolp(head(tail(f))) &&
            al_bool((!(al_truthy(xarInlineModP(stringDowncase(al_str(head(tail(f)))), stbl)))))
          )
        )
      )
    )
  );
}

/**
 * Recursively hoist external ES `import` declarations out of a TypeScript `(module ...)` (including
 * nested modules), deduplicating individual `:only` bindings and aliases against `seen`.
 */
export function xarTsHoistModImports(forms: unknown, stbl: unknown, annotate: unknown, seen: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return [bytesConcat(reverse(acc)), seen];
  } else {
    const f = head(forms);
    const rem = tail(forms);
    if (al_truthy(xarTsExtImportP(f, stbl))) {
      const [code, seen2] = xarTsRenderExtImportSeen(tail(f), stbl, seen);
      if ((al_len(code) === 0n)) {
        return xarTsHoistModImports(rem, stbl, annotate, seen2, acc);
      } else {
        const ann = (al_truthy(annotate) ? xarAnnotateLine(f, "ts") : "");
        return xarTsHoistModImports(rem, stbl, annotate, seen2, cons(code, cons(ann, acc)));
      }
    } else if ((pairp(f) &&
      symbolp(head(f)) &&
      al_equal(al_str(head(f)), "module") &&
      (xarProperListLen(f) >= 2n) &&
      symbolp(head(tail(f))))) {
      const [nested, seen2] = xarTsHoistModImports(tail(tail(f)), stbl, annotate, seen, null);
      return xarTsHoistModImports(rem, stbl, annotate, seen2, ((al_len(nested) === 0n) ? acc : cons(nested, acc)));
    } else {
      return xarTsHoistModImports(rem, stbl, annotate, seen, acc);
    }
  }
}

/**
 * Render a `(module ...)` block: comment-delimited flattened defs in Py/JS, `export namespace` in TS,
 * nested `pub mod` in Rust.
 */
export function xarRenderModuleEnv(form: unknown, env: unknown, stbl: unknown, lang: unknown, annotate: unknown, docmap: unknown, docPfx: unknown): unknown {
  const mname = al_str(head(tail(form)));
  const mlow = stringDowncase(mname);
  const body = tail(tail(form));
  const menv0 = xarEnvWithMod(xarEnvWithUsed(xarEnvEmptyS(lang, stbl), xarEnvUsed(env)), mlow, new Map(), new Map());
  const menv = xarEnvSeedTopDefsIn(body, menv0, stbl, lang);
  const bstr = xarRenderTopLoopEnv(body, stbl, lang, annotate, menv, docmap, docPfx, 0n, null);
  if (al_equal(lang, "py")) {
    return ("# module " + xarSanitizeComment(mname, null) + "\n\n" + bstr);
  } else if (al_equal(lang, "js")) {
    return ("// module " + xarSanitizeComment(mname, null) + "\n\n" + bstr);
  } else if (al_equal(lang, "ts")) {
    return ("export namespace " + xarFmtModPath(mname, "ts", xarStblKw(stbl, "ts")) + " {\n" + xarIndentBlock(bstr, "  ") + "}\n\n");
  } else {
    return (xarWrapRustMods(xarSplitDotLoop(mname, 0n, al_len(mname), 0n, null), bstr, xarStblKw(stbl, "rust")) + "\n");
  }
}

/** Pick the lowest unused `<base>_<k>` identifier for a disambiguated TypeScript external ES import. */
export function xarTsFreshImpId(base: unknown, k: unknown, taken: unknown): unknown {
  const cand = (base + "_" + al_str(k));
  if (taken.has(cand)) {
    return xarTsFreshImpId(base, al_wrap((k + 1n)), taken);
  } else {
    return cand;
  }
}

/** Seed a list of already-sanitized identifier strings into the TypeScript `taken` set. */
export function xarTsSeedIdList(ids: unknown, taken: unknown): unknown {
  if ((ids === null)) {
    return taken;
  } else {
    return xarTsSeedIdList(tail(ids), mapPut(taken, head(ids), true));
  }
}

/** Seed all variant constructor names of a top-level `(data ...)` declaration into TypeScript `taken`. */
export function xarTsSeedDataVariants(vs: unknown, kw: unknown, stbl: unknown, taken: unknown): unknown {
  if ((!pairp(vs))) {
    return taken;
  } else {
    const v = head(vs);
    const vraw = ((symbolp(v) && (!(v === null))) ? al_str(v) : ((pairp(v) && symbolp(head(v)) && (!(head(v) === null))) ? al_str(head(v)) : null));
    const t2 = ((vraw === null) ? taken : mapPut(taken, xarLookupPascal(vraw, stbl, kw), true));
    return xarTsSeedDataVariants(tail(vs), kw, stbl, t2);
  }
}

/**
 * Seed file-level TypeScript names already claimed by inline module roots, top-level declarations,
 * `data` variant constructors, and inline `(import ...)` aliases/bindings so external ES imports
 * never redeclare an existing file-scope binding.
 */
export function xarTsSeedTopTaken(forms: unknown, kw: unknown, stbl: unknown, taken: unknown): unknown {
  if ((forms === null)) {
    return taken;
  } else {
    const f = head(forms);
    const rem = tail(forms);
    if ((!(pairp(f) && symbolp(head(f))))) {
      return xarTsSeedTopTaken(rem, kw, stbl, taken);
    } else {
      const hn = al_str(head(f));
      const flen = xarProperListLen(f);
      if ((al_equal(hn, "module") && (flen >= 2n) && symbolp(head(tail(f))))) {
        const mraw = al_str(head(tail(f)));
        const r0 = head(xarSplitDotLoop(mraw, 0n, al_len(mraw), 0n, null));
        const rid = xarSanitizeIdent(r0, "ts", kw);
        return xarTsSeedTopTaken(rem, kw, stbl, mapPut(taken, rid, true));
      } else if ((al_equal(hn, "import") &&
        (flen >= 2n) &&
        symbolp(head(tail(f))) &&
        al_truthy(xarInlineModP(stringDowncase(al_str(head(tail(f)))), stbl)))) {
        const [hasAl, alias, hasOn, onlys] = xarParseImportOpts(tail(tail(f)), null, null, null, null);
        const t2 = ((al_truthy(hasOn) && al_truthy(xarProperListP(onlys))) ? xarTsSeedIdList(xarSanSymList(onlys, "ts", kw, null), taken) : (al_truthy(hasAl) ? mapPut(taken, xarSanitizeIdent(al_str(alias), "ts", kw), true) : taken));
        return xarTsSeedTopTaken(rem, kw, stbl, t2);
      } else if (((flen >= 3n) &&
        (((al_equal(hn, "defun") ||
              al_equal(hn, "defun-local") ||
              al_equal(hn, "def") ||
              al_equal(hn, "def-")) &&
            al_truthy(xarFnHdrP(head(tail(f))))) ||
          (al_equal(hn, "defmacro") && symbolp(head(tail(f))))))) {
        const [_fsym, fraw, _tps] = xarSplitFnHdr(head(tail(f)));
        return xarTsSeedTopTaken(rem, kw, stbl, mapPut(taken, xarSanitizeIdent(fraw, "ts", kw), true));
      } else if ((al_truthy(xarStrEq2(hn, "defstruct", "struct")) &&
        (flen >= 2n) &&
        (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f)))))))) {
        const [_ssym, sraw, _tps] = xarSplitTypeHdr(head(tail(f)));
        return xarTsSeedTopTaken(rem, kw, stbl, mapPut(taken, xarLookupPascal(sraw, stbl, kw), true));
      } else if ((al_equal(hn, "data") &&
        (flen >= 2n) &&
        (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f)))))))) {
        const [_dsym, draw, _tps] = xarSplitTypeHdr(head(tail(f)));
        const t1 = mapPut(taken, xarLookupPascal(draw, stbl, kw), true);
        return xarTsSeedTopTaken(rem, kw, stbl, xarTsSeedDataVariants(tail(tail(f)), kw, stbl, t1));
      } else if ((al_equal(hn, "type") &&
        (flen >= 3n) &&
        (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f)))))))) {
        const [_tsym, traw, _tps] = xarSplitTypeHdr(head(tail(f)));
        return xarTsSeedTopTaken(rem, kw, stbl, mapPut(taken, xarLookupPascal(traw, stbl, kw), true));
      } else {
        return xarTsSeedTopTaken(rem, kw, stbl, taken);
      }
    }
  }
}

/**
 * Assign unique file-level TypeScript names for each `:only` symbol of an external import, reusing
 * the same name for identical `(module, symbol)` pairs.
 */
export function xarTsPrescanOnlyIds(onlyL: unknown, mlow: unknown, stbl: unknown, taken: unknown): unknown {
  if ((onlyL === null)) {
    return [stbl, taken];
  } else {
    const symId = head(onlyL);
    const okey = ("__ts_ext_only_" + mlow + ":" + symId);
    if (stbl.has(okey)) {
      return xarTsPrescanOnlyIds(tail(onlyL), mlow, stbl, taken);
    } else {
      const chosen = (taken.has(symId) ? xarTsFreshImpId(symId, 2n, taken) : symId);
      return xarTsPrescanOnlyIds(tail(onlyL), mlow, mapPut(stbl, okey, chosen), mapPut(taken, chosen, true));
    }
  }
}

/**
 * Walk all top-level and nested module forms to pre-assign collision-free file-scope identifiers for
 * external TypeScript ES imports, preserving deduplication for identical imports.
 */
export function xarTsPrescanImportsLoop(forms: unknown, kw: unknown, stbl: unknown, taken: unknown): unknown {
  if ((forms === null)) {
    return [stbl, taken];
  } else {
    const f = head(forms);
    const rem = tail(forms);
    if (al_truthy(xarTsExtImportP(f, stbl))) {
      const mraw = al_str(head(tail(f)));
      const mlow = stringDowncase(mraw);
      const [hasAl, alias, hasOn, onlys] = xarParseImportOpts(tail(tail(f)), null, null, null, null);
      const onlyL = (
        (al_truthy(hasOn) && al_truthy(xarProperListP(onlys)))
          ? xarSanSymList(onlys, "ts", kw, null)
          : null
      );
      if ((!(onlyL === null))) {
        const [s1, t1] = xarTsPrescanOnlyIds(onlyL, mlow, stbl, taken);
        return xarTsPrescanImportsLoop(rem, kw, s1, t1);
      } else {
        const wantId = (
          al_truthy(hasAl)
            ? xarSanitizeIdent(al_str(alias), "ts", kw)
            : xarSanitizeIdent(mraw, "ts", kw)
        );
        const ikey = ("__ts_ext_id_" + mlow + ":" + wantId);
        if (stbl.has(ikey)) {
          return xarTsPrescanImportsLoop(rem, kw, stbl, taken);
        } else {
          const chosen = (taken.has(wantId) ? xarTsFreshImpId(wantId, 2n, taken) : wantId);
          return xarTsPrescanImportsLoop(rem, kw, mapPut(stbl, ikey, chosen), mapPut(taken, chosen, true));
        }
      }
    } else if ((pairp(f) &&
      symbolp(head(f)) &&
      al_equal(al_str(head(f)), "module") &&
      (xarProperListLen(f) >= 2n) &&
      symbolp(head(tail(f))))) {
      const [s1, t1] = xarTsPrescanImportsLoop(tail(tail(f)), kw, stbl, taken);
      return xarTsPrescanImportsLoop(rem, kw, s1, t1);
    } else {
      return xarTsPrescanImportsLoop(rem, kw, stbl, taken);
    }
  }
}

/** Precompute file-level disambiguated identifiers for all external TypeScript ES imports into `stbl`. */
export function xarTsPrescanImports(forms: unknown, stbl: unknown): unknown {
  const kw = xarStblKw(stbl, "ts");
  const taken0 = xarTsSeedTopTaken(forms, kw, stbl, new Map());
  const [stbl2, _t] = xarTsPrescanImportsLoop(forms, kw, stbl, taken0);
  return stbl2;
}

/**
 * Top-level wrapper rendering a `(module ...)` form with an empty scope environment (hoisting
 * external TypeScript ES imports above `export namespace`).
 */
export function xarRenderModule(form: unknown, stbl: unknown, lang: unknown, annotate: unknown): unknown {
  const stbl1 = (al_equal(lang, "ts") ? xarTsPrescanImports([form], stbl) : stbl);
  const body = xarRenderModuleEnv(form, xarEnvEmptyS(lang, stbl1), stbl1, lang, annotate, new Map(), "");
  if (al_equal(lang, "ts")) {
    const [hoisted, _seen] = xarTsHoistModImports(tail(tail(form)), stbl1, annotate, new Map(), null);
    return (hoisted + body);
  } else {
    return body;
  }
}

/** Map an Alien FFI boundary type name to its sanitized Rust C-ABI type string. */
export function xarFfiRustTy(tname: string, kw: unknown): string {
  if ((al_equal(tname, "i64") || al_equal(tname, "int"))) {
    return "i64";
  } else if (al_equal(tname, "u64")) {
    return "u64";
  } else if (al_equal(tname, "i32")) {
    return "i32";
  } else if (al_equal(tname, "u32")) {
    return "u32";
  } else if (al_equal(tname, "i16")) {
    return "i16";
  } else if (al_equal(tname, "u16")) {
    return "u16";
  } else if (al_equal(tname, "i8")) {
    return "i8";
  } else if (al_equal(tname, "u8")) {
    return "u8";
  } else if (al_equal(tname, "isize")) {
    return "isize";
  } else if (al_equal(tname, "usize")) {
    return "usize";
  } else if (al_equal(tname, "f64")) {
    return "f64";
  } else if (al_equal(tname, "f32")) {
    return "f32";
  } else if (al_equal(tname, "bool")) {
    return "bool";
  } else if (al_equal(tname, "c-ptr")) {
    return "*mut core::ffi::c_void";
  } else if (al_equal(tname, "c-str")) {
    return "*const core::ffi::c_char";
  } else if (al_equal(tname, "void")) {
    return "()";
  } else {
    return xarPascalIdent(tname, kw);
  }
}

/** Format typed FFI parameter list `((p1 t1) ...)` for Rust signatures or comment declarations. */
export function xarFfiFmtParamsLoop(ps: unknown, lang: unknown, kw: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return stringJoin(reverse(acc), ", ");
  } else {
    const p = head(ps);
    const pn = (
      (pairp(p) && symbolp(head(p)))
        ? xarSanitizeIdent(al_str(head(p)), lang, kw)
        : xarSanitizeIdent(al_str(p), lang, kw)
    );
    const pty = ((pairp(p) && pairp(tail(p))) ? head(tail(p)) : null);
    const ts = (al_truthy(xarFfiCfnTyP(pty)) ? xarFfiCfnText(pty, lang, kw) : ((pty === null) ? "i64" : (al_equal(lang, "rust") ? xarFfiRustTy(stringDowncase(al_str(pty)), kw) : stringDowncase(al_str(pty)))));
    return xarFfiFmtParamsLoop(tail(ps), lang, kw, cons((pn + ": " + ts), acc));
  }
}

/** Recognize a structured FFI v2 callback type `(c-fn ((p t) ...) -> ret)` in an extern-c parameter position. */
export function xarFfiCfnTyP(ty: unknown): boolean {
  return (
    pairp(ty) &&
    (
      symbolp(head(ty)) &&
      (
        al_equal(stringDowncase(al_str(head(ty))), "c-fn") &&
        (pairp(tail(ty)) && (pairp(tail(tail(ty))) && pairp(tail(tail(tail(ty))))))
      )
    )
  );
}

/** Collect the member type spellings of a `c-fn` parameter list (Rust C-ABI types for `rust`, Alien names otherwise). */
export function xarFfiCfnMemberTys(ps: unknown, lang: unknown, kw: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return reverse(acc);
  } else {
    const p = head(ps);
    const t0 = ((pairp(p) && pairp(tail(p))) ? stringDowncase(al_str(head(tail(p)))) : "i64");
    return xarFfiCfnMemberTys(tail(ps), lang, kw, cons((al_equal(lang, "rust") ? xarFfiRustTy(t0, kw) : t0), acc));
  }
}

/** Render a `c-fn` callback type: a Rust `extern "C" fn(..) -> R` pointer type, or `c-fn(..) -> R` text in comments. */
export function xarFfiCfnText(ty: unknown, lang: string, kw: unknown): string {
  const ps = head(tail(ty));
  const rty = stringDowncase(al_str(nth(3n, ty)));
  const mts = stringJoin(xarFfiCfnMemberTys(ps, lang, kw, null), ", ");
  if (al_equal(lang, "rust")) {
    return ("extern \"C\" fn(" + mts + ")" + (al_equal(rty, "void") ? "" : (" -> " + xarFfiRustTy(rty, kw))));
  } else {
    return ("c-fn(" + mts + ") -> " + rty);
  }
}

/** Render-side canonical callback signature text `t1,t2->ret` for an `ffi-callback` parameter list and return type. */
export function xarFfiCbSigText(ps: unknown, rty: unknown): string {
  return (stringJoin(xarFfiCfnMemberTys(ps, "alien", new Map(), null), ",") + "->" + stringDowncase(al_str(rty)));
}

/** Rewrite executable callbacks for target-language emitters, keeping syntax and data positions intact. */
export function xarFfiCbNormExpr(e: unknown): unknown {
  if ((!pairp(e))) {
    return e;
  } else {
    const hd = head(e);
    const args = tail(e);
    const hn = (symbolp(hd) ? stringDowncase(al_str(hd)) : "");
    if ((al_equal(hn, "quote") ||
      al_equal(hn, "__xa_vec_lit") ||
      al_equal(hn, "extern-c") ||
      al_equal(hn, "export-c"))) {
      return e;
    } else if ((al_equal(hn, "quasiquote") && pairp(args) && (tail(args) === null))) {
      return [hd, xarFfiCbNormQq(head(args), 1n)];
    } else if ((al_equal(hn, "ffi-callback") &&
      (xarProperListLen(e) === 5n) &&
      symbolp(head(tail(e))) &&
      symbolp(nth(3n, e)) &&
      al_equal(al_str(nth(3n, e)), "->"))) {
      return [hd, head(tail(e)), xarFfiCbSigText(nth(2n, e), nth(4n, e))];
    } else if (((al_equal(hn, "case") || al_equal(hn, "match")) && pairp(args))) {
      return cons(hd, cons(xarFfiCbNormExpr(head(args)), xarFfiCbNormItems(tail(args), null)));
    } else if (al_equal(hn, "recv-match")) {
      return cons(hd, xarFfiCbNormItems(args, null));
    } else if (al_equal(hn, "cond")) {
      return cons(hd, xarFfiCbNormClauses(args, null));
    } else if (((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) && pairp(args))) {
      return cons(hd, cons(xarFfiCbNormItems(head(args), null), xarFfiCbNormList(tail(args), null)));
    } else if (((al_equal(hn, "lambda") || al_equal(hn, "bind") || al_equal(hn, "mv-let")) && pairp(args))) {
      return cons(hd, cons(head(args), xarFfiCbNormList(tail(args), null)));
    } else if (((al_equal(hn, "def") ||
        al_equal(hn, "def-") ||
        al_equal(hn, "defun") ||
        al_equal(hn, "defun-local") ||
        al_equal(hn, "defmacro")) &&
      pairp(args) &&
      pairp(tail(args)))) {
      return cons(hd, cons(head(args), cons(head(tail(args)), xarFfiCbNormList(tail(tail(args)), null))));
    } else {
      return xarFfiCbNormList(e, null);
    }
  }
}

/** Walk quasiquoted data without rewriting it; only depth-one unquotes return to executable code. */
// local
function xarFfiCbNormQq(e: unknown, depth: bigint): unknown {
  if ((!pairp(e))) {
    return e;
  } else {
    const hd = head(e);
    const args = tail(e);
    const hn = ((symbolp(hd) && pairp(args) && (tail(args) === null)) ? stringDowncase(al_str(hd)) : "");
    if (al_equal(hn, "quasiquote")) {
      return [hd, xarFfiCbNormQq(head(args), al_wrap((depth + 1n)))];
    } else if ((al_equal(hn, "unquote") || al_equal(hn, "unquote-splicing"))) {
      return [
        hd,
        (
          (depth === 1n)
            ? xarFfiCbNormExpr(head(args))
            : xarFfiCbNormQq(head(args), al_wrap((depth - 1n)))
        )
      ];
    } else {
      return cons(xarFfiCbNormQq(hd, depth), xarFfiCbNormQq(args, depth));
    }
  }
}

/** Keep case keys, match patterns, and let binders opaque while normalizing each executable tail. */
// local
function xarFfiCbNormItems(xs: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return xarFfiCbRevOnto(acc, xs);
  } else {
    const it = head(xs);
    const item = (pairp(it) ? cons(head(it), xarFfiCbNormList(tail(it), null)) : it);
    return xarFfiCbNormItems(tail(xs), cons(item, acc));
  }
}

/** Normalize each executable test and body in a cond clause, not the clause spine itself. */
// local
function xarFfiCbNormClauses(xs: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return xarFfiCbRevOnto(acc, xs);
  } else {
    return xarFfiCbNormClauses(tail(xs), cons(xarFfiCbNormList(head(xs), null), acc));
  }
}

/** Rewrite each element of (possibly improper) list `xs` with `xar-ffi-cb-norm-expr`, preserving any dotted tail. */
export function xarFfiCbNormList(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if (pairp(xs)) {
    return xarFfiCbNormList(tail(xs), cons(xarFfiCbNormExpr(head(xs)), acc));
  } else {
    return xarFfiCbRevOnto(acc, xarFfiCbNormExpr(xs));
  }
}

/** Cons reversed accumulator `racc` back onto tail `tl`, rebuilding a dotted list in original order. */
export function xarFfiCbRevOnto(racc: unknown, tl: unknown): unknown {
  if ((racc === null)) {
    return tl;
  } else {
    return xarFfiCbRevOnto(tail(racc), cons(head(racc), tl));
  }
}

/** Test whether any `ffi-callback` head occurs in `stk` (iterative), so callback-free programs skip normalization. */
export function xarFfiCbAnyP(stk: unknown): boolean {
  if ((stk === null)) {
    return null;
  } else {
    const e = head(stk);
    if ((!pairp(e))) {
      return xarFfiCbAnyP(tail(stk));
    } else if ((symbolp(head(e)) && al_equal(stringDowncase(al_str(head(e))), "ffi-callback"))) {
      return true;
    } else {
      return xarFfiCbAnyP(cons(head(e), cons(tail(e), tail(stk))));
    }
  }
}

/** Normalize `ffi-callback` forms in a whole program before rendering (identity when the program has none). */
export function xarFfiCbNormForms(forms: unknown): unknown {
  if (al_truthy(xarFfiCbAnyP([forms]))) {
    return xarFfiCbNormList(forms, null);
  } else {
    return forms;
  }
}

/** Extract sanitized argument names from an FFI parameter list for Rust `export-c` forwarding calls. */
export function xarFfiArgNamesLoop(ps: unknown, lang: unknown, kw: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return stringJoin(reverse(acc), ", ");
  } else {
    const p = head(ps);
    const pn = (
      (pairp(p) && symbolp(head(p)))
        ? xarSanitizeIdent(al_str(head(p)), lang, kw)
        : xarSanitizeIdent(al_str(p), lang, kw)
    );
    return xarFfiArgNamesLoop(tail(ps), lang, kw, cons(pn, acc));
  }
}

/** Extract the lowercased return type name following optional `->` in an FFI declaration tail. */
export function xarFfiRetName(tail_2: unknown): string {
  if ((pairp(tail_2) &&
    symbolp(head(tail_2)) &&
    al_equal(al_str(head(tail_2)), "->") &&
    pairp(tail(tail_2)))) {
    return stringDowncase(al_str(head(tail(tail_2))));
  } else if (pairp(tail_2)) {
    return stringDowncase(al_str(head(tail_2)));
  } else {
    return "void";
  }
}

/** Sanitize one single-line FFI comment payload using C++20 rules (trailing `\` splice + trigraphs + bidi) when `lang` is `"cpp"`. */
// local
function xarFfiSanLine(s: string, lang: string): string {
  if (al_equal(lang, "cpp")) {
    return xarCppSanitizeComment(s, null);
  } else {
    return xarSanitizeComment(s, null);
  }
}

/** Render `(extern-c alien-name "c_sym" ((p t) ...) -> ret)` across Py, JS, TS, Rust, Go, C++20, Swift, Kotlin, and Erlang. */
export function xarRenderExternC(f: unknown, env: unknown, lang: unknown): string {
  const kw = xarEnvKw(env);
  const aname = (pairp(tail(f)) ? al_str(head(tail(f))) : "extern_fn");
  const csym = ((pairp(tail(f)) && pairp(tail(tail(f)))) ? al_str(nth(2n, f)) : aname);
  const ps = ((xarProperListLen(f) >= 4n) ? nth(3n, f) : null);
  const rtail = ((xarProperListLen(f) >= 5n) ? tail(tail(tail(tail(f)))) : null);
  const rname = xarFfiRetName(rtail);
  const san = xarSanitizeIdent(aname, lang, kw);
  const pstr = xarFfiFmtParamsLoop(ps, lang, kw, null);
  if (al_equal(lang, "rust")) {
    const retS = (al_equal(rname, "void") ? "" : (" -> " + xarFfiRustTy(rname, kw)));
    const lnk = (al_equal(san, csym) ? "" : ("    #[link_name = " + xarEscapeStr(csym) + "]\n"));
    return ("// !caps: !ffi\nextern \"C\" {\n" + lnk + "    pub fn " + san + "(" + pstr + ")" + retS + ";\n}\n\n");
  } else {
    const body = xarFfiSanLine((aname + " -> \"" + csym + "\"(" + pstr + ") -> " + rname), lang);
    if (al_equal(lang, "py")) {
      return ("# !caps: !ffi\n# extern-c: " + body + "\n\n");
    } else if (al_equal(lang, "erl")) {
      return ("% !caps: !ffi\n% extern-c: " + body + "\n\n");
    } else {
      return ("// !caps: !ffi\n// extern-c: " + body + "\n\n");
    }
  }
}

/** Render `(export-c "c_sym" alien-fn ((p t) ...) -> ret)` across Py, JS, TS, Rust, Go, C++20, Swift, Kotlin, and Erlang. */
export function xarRenderExportC(f: unknown, env: unknown, lang: unknown): string {
  const kw = xarEnvKw(env);
  const csym = (pairp(tail(f)) ? al_str(head(tail(f))) : "export_fn");
  const afn = ((pairp(tail(f)) && pairp(tail(tail(f)))) ? al_str(nth(2n, f)) : csym);
  const ps = ((xarProperListLen(f) >= 4n) ? nth(3n, f) : null);
  const rtail = ((xarProperListLen(f) >= 5n) ? tail(tail(tail(tail(f)))) : null);
  const rname = xarFfiRetName(rtail);
  const pstr = xarFfiFmtParamsLoop(ps, lang, kw, null);
  if (al_equal(lang, "rust")) {
    const cSan = xarSanitizeIdent(csym, "rust", kw);
    const attr = (al_equal(cSan, csym) ? "#[no_mangle]\n" : ("#[export_name = " + xarEscapeStr(csym) + "]\n"));
    const fnSan = xarSanitizeIdent(afn, "rust", kw);
    const argsS = xarFfiArgNamesLoop(ps, "rust", kw, null);
    const isVoid = al_equal(rname, "void");
    const retS = (al_truthy(isVoid) ? "" : (" -> " + xarFfiRustTy(rname, kw)));
    const callS = (fnSan + "(" + argsS + ")" + (al_truthy(isVoid) ? ";" : ""));
    return (attr + "pub extern \"C\" fn " + cSan + "(" + pstr + ")" + retS + " {\n    " + callS + "\n}\n\n");
  } else {
    const body = xarFfiSanLine(("\"" + csym + "\" -> " + afn + "(" + pstr + ") -> " + rname), lang);
    if (al_equal(lang, "py")) {
      return ("# export-c: " + body + "\n\n");
    } else if (al_equal(lang, "erl")) {
      return ("% export-c: " + body + "\n\n");
    } else {
      return ("// export-c: " + body + "\n\n");
    }
  }
}

/** Return true when a top-level or module form renders as a declaration item rather than a bare statement. */
export function xarTopDeclFormP(f: unknown): unknown {
  if ((pairp(f) && symbolp(head(f)))) {
    const hn = al_str(head(f));
    const flen = xarProperListLen(f);
    return al_or(
      (
        (al_equal(hn, "defun") ||
          al_equal(hn, "defun-local") ||
          al_equal(hn, "def") ||
          al_equal(hn, "def-"))
          ? ((flen >= 3n) ? xarFnHdrP(head(tail(f))) : null)
          : null
      ),
      () => (
        (al_equal(hn, "defmacro") && (flen >= 3n) && symbolp(head(tail(f))))
          ? true
          : al_or(
            (
              al_truthy(xarStrEq2(hn, "defstruct", "struct"))
                ? (
                  al_bool((flen >= 2n)) &&
                  (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f))))))
                )
                : null
            ),
            () => (
              (al_equal(hn, "data") &&
                (flen >= 2n) &&
                (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f)))))))
                ? true
                : (
                  (al_equal(hn, "type") &&
                    (flen >= 3n) &&
                    (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f)))))))
                    ? true
                    : al_or(
                      xarT21aNewtypeFormP(f),
                      () => (
                        al_equal(hn, "export")
                          ? true
                          : (
                            al_equal(hn, "import")
                              ? true
                              : (
                                al_equal(hn, "extern-c")
                                  ? true
                                  : (
                                    al_equal(hn, "export-c")
                                      ? true
                                      : (
                                        (al_equal(hn, "module") && (flen >= 2n) && symbolp(head(tail(f))))
                                          ? true
                                          : al_or(xarTraitFormP(f), () => xarImplFormP(f))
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
  } else {
    return null;
  }
}

/**
 * Dispatch a single top-level or module-level form
 * (`def`/`defmacro`/`struct`/`data`/`export`/`import`/`module`/statement) to its renderer.
 */
export function xarRenderTopFormEnv(f: unknown, env: unknown, stbl: unknown, lang: unknown, annotate: unknown, docmap: unknown, docPfx: unknown, idx: unknown): unknown {
  if ((pairp(f) && symbolp(head(f)))) {
    const hn = al_str(head(f));
    const flen = xarProperListLen(f);
    if (((al_equal(hn, "defun") ||
        al_equal(hn, "defun-local") ||
        al_equal(hn, "def") ||
        al_equal(hn, "def-")) &&
      (flen >= 3n) &&
      al_truthy(xarFnHdrP(head(tail(f)))))) {
      return xarRenderDefunEnv(f, xarStrEq2(hn, "defun-local", "def-"), env, stbl, lang);
    } else if ((al_equal(hn, "defmacro") && (flen >= 3n) && symbolp(head(tail(f))))) {
      return xarRenderDefunEnvEx(f, null, true, env, stbl, lang);
    } else if ((al_truthy(xarStrEq2(hn, "defstruct", "struct")) &&
      (flen >= 2n) &&
      (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f)))))))) {
      return xarRenderDefstructEnv(f, env, stbl, lang);
    } else if ((al_equal(hn, "data") &&
      (flen >= 2n) &&
      (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f)))))))) {
      return xarRenderDataEnv(f, env, stbl, lang);
    } else if ((al_equal(hn, "type") &&
      (flen >= 3n) &&
      (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f)))))))) {
      return xarRenderTypeAliasEnv(f, env, stbl, lang);
    } else if (al_truthy(xarT21aNewtypeFormP(f))) {
      return xarT21aRenderPjtrDecl(f, env, stbl, lang);
    } else if (al_equal(hn, "export")) {
      return xarRenderExport(tail(f), lang);
    } else if (al_equal(hn, "extern-c")) {
      return xarRenderExternC(f, env, lang);
    } else if (al_equal(hn, "export-c")) {
      return xarRenderExportC(f, env, lang);
    } else if (al_equal(hn, "import")) {
      if ((al_equal(lang, "ts") && (!(xarEnvCurmod(env) === null)) && al_truthy(xarTsExtImportP(f, stbl)))) {
        return "";
      } else {
        return xarRenderImportIn(tail(f), lang, stbl);
      }
    } else if ((al_equal(hn, "module") && (flen >= 2n) && symbolp(head(tail(f))))) {
      const cpfx = (al_equal(docPfx, "t:") ? ("m:" + al_str(idx) + ":") : "");
      return xarRenderModuleEnv(f, env, stbl, lang, annotate, docmap, cpfx);
    } else if (al_truthy(xarTraitFormP(f))) {
      return xarRenderTraitEnv(f, env, stbl, lang);
    } else if (al_truthy(xarImplFormP(f))) {
      return xarRenderImplEnv(f, env, stbl, lang);
    } else if (al_equal(lang, "rust")) {
      return ("pub fn al_toplevel() {\n" + xarRenderStmts([f], "void", 1n, env, stbl, "rust", null) + "}\n\n");
    } else if ((al_truthy(xarStrEq2(lang, "js", "ts")) && al_truthy(xarStmtNeedsBlockP(f, null)))) {
      return ("{\n" + xarRenderStmts([f], "void", 1n, env, stbl, lang, null) + "}\n\n");
    } else {
      return (xarRenderStmts([f], "void", 0n, env, stbl, lang, null) + "\n");
    }
  } else if (al_equal(lang, "rust")) {
    return ("pub fn al_toplevel() {\n" + xarRenderStmts([f], "void", 1n, env, stbl, "rust", null) + "}\n\n");
  } else {
    return (xarRenderStmts([f], "void", 0n, env, stbl, lang, null) + "\n");
  }
}

/**
 * Render a sequence of top-level or module forms while threading `(import ...)` scope updates,
 * TypeScript ES import hoisting/deduplication, Rust top-level statement wrapping, and `--annotate`.
 */
export function xarRenderTopLoopEnvFull(forms: unknown, stbl: unknown, lang: unknown, annotate: unknown, env: unknown, docmap: unknown, docPfx: unknown, idx: unknown, seen: unknown, rustTops: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    if ((rustTops === null)) {
      return bytesConcat(reverse(acc));
    } else {
      const [tlNm, _e] = xarEnvAlloc(sym("al_toplevel"), env, "rust", true);
      const tlFn = ("pub fn " + tlNm + "() {\n" + bytesConcat(reverse(rustTops)) + "}\n\n");
      return bytesConcat(reverse(cons(tlFn, acc)));
    }
  } else {
    const f = head(forms);
    const isImp = (pairp(f) && (symbolp(head(f)) && al_equal(al_str(head(f)), "import")));
    const isTopTs = (al_equal(lang, "ts") && al_bool((xarEnvCurmod(env) === null)));
    const isTopTsMod = (
      al_truthy(isTopTs)
        ? (
          pairp(f) &&
          (
            symbolp(head(f)) &&
            (
              al_equal(al_str(head(f)), "module") &&
              (al_bool((xarProperListLen(f) >= 2n)) && symbolp(head(tail(f))))
            )
          )
        )
        : null
    );
    const env2 = (al_truthy(isImp) ? xarEnvApplyImport(env, f, stbl, lang) : env);
    if ((al_equal(lang, "rust") && (!al_truthy(xarTopDeclFormP(f))))) {
      const ann = (al_truthy(annotate) ? ("    " + xarAnnotateLine(f, "rust")) : "");
      const st0 = (
        al_truthy(xarStmtNeedsBlockP(f, null))
          ? ("    {\n" + xarRenderStmts([f], "void", 2n, env, stbl, "rust", null) + "    }\n")
          : xarRenderStmts([f], "void", 1n, env, stbl, "rust", null)
      );
      return xarRenderTopLoopEnvFull(tail(forms), stbl, lang, annotate, env2, docmap, docPfx, al_wrap((idx + 1n)), seen, cons((ann + st0), rustTops), acc);
    } else if ((al_truthy(isTopTs) && al_truthy(isImp) && al_truthy(xarTsExtImportP(f, stbl)))) {
      const [code, seen2] = xarTsRenderExtImportSeen(tail(f), stbl, seen);
      if ((al_len(code) === 0n)) {
        return xarRenderTopLoopEnvFull(tail(forms), stbl, lang, annotate, env2, docmap, docPfx, al_wrap((idx + 1n)), seen2, rustTops, acc);
      } else {
        const ann = (al_truthy(annotate) ? xarAnnotateLine(f, lang) : "");
        const doc = xarRenderDocblockFor(f, docmap, docPfx, idx, lang);
        return xarRenderTopLoopEnvFull(tail(forms), stbl, lang, annotate, env2, docmap, docPfx, al_wrap((idx + 1n)), seen2, rustTops, cons(code, cons(doc, cons(ann, acc))));
      }
    } else {
      const code = xarRenderTopFormEnv(f, env, stbl, lang, annotate, docmap, docPfx, idx);
      if ((al_truthy(isImp) && (al_len(code) === 0n))) {
        return xarRenderTopLoopEnvFull(tail(forms), stbl, lang, annotate, env2, docmap, docPfx, al_wrap((idx + 1n)), seen, rustTops, acc);
      } else if (al_truthy(isTopTsMod)) {
        const [hoisted, seen2] = xarTsHoistModImports(tail(tail(f)), stbl, annotate, seen, null);
        const ann = (al_truthy(annotate) ? xarAnnotateLine(f, lang) : "");
        const doc = xarRenderDocblockFor(f, docmap, docPfx, idx, lang);
        return xarRenderTopLoopEnvFull(tail(forms), stbl, lang, annotate, env2, docmap, docPfx, al_wrap((idx + 1n)), seen2, rustTops, cons(code, cons(doc, cons(ann, ((al_len(hoisted) === 0n) ? acc : cons(hoisted, acc))))));
      } else {
        const ann = (al_truthy(annotate) ? xarAnnotateLine(f, lang) : "");
        const doc = xarRenderDocblockFor(f, docmap, docPfx, idx, lang);
        return xarRenderTopLoopEnvFull(tail(forms), stbl, lang, annotate, env2, docmap, docPfx, al_wrap((idx + 1n)), seen, rustTops, cons(code, cons(doc, cons(ann, acc))));
      }
    }
  }
}

/**
 * Render a sequence of top-level or module forms while threading `(import ...)` scope updates,
 * TypeScript ES import hoisting/deduplication, and optional `--annotate` comments.
 */
export function xarRenderTopLoopEnvSeen(forms: unknown, stbl: unknown, lang: unknown, annotate: unknown, env: unknown, docmap: unknown, docPfx: unknown, idx: unknown, seen: unknown, acc: unknown): unknown {
  return xarRenderTopLoopEnvFull(forms, stbl, lang, annotate, env, docmap, docPfx, idx, seen, null, acc);
}

/**
 * Render a sequence of top-level forms while threading `(import ...)` scope updates and optional
 * `--annotate` comments.
 */
export function xarRenderTopLoopEnv(forms: unknown, stbl: unknown, lang: unknown, annotate: unknown, env: unknown, docmap: unknown, docPfx: unknown, idx: unknown, acc: unknown): unknown {
  if ((al_equal(lang, "ts") && (xarEnvCurmod(env) === null))) {
    const stbl2 = xarT15PjtrSeedTsStbl(forms, stbl);
    const body = xarRenderTopLoopEnvSeen(forms, stbl2, lang, annotate, env, docmap, docPfx, idx, new Map(), acc);
    const accs = xarT15PjtrTsAccessors(forms, env, stbl2);
    return (body + accs);
  } else if ((al_equal(lang, "rust") && (xarEnvCurmod(env) === null))) {
    return xarRenderTopLoopEnvSeen(forms, xarT15PjtrSeedRustStbl(forms, stbl), lang, annotate, env, docmap, docPfx, idx, new Map(), acc);
  } else {
    return xarRenderTopLoopEnvSeen(forms, stbl, lang, annotate, env, docmap, docPfx, idx, new Map(), acc);
  }
}

