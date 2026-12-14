// [Alien pure view (ts) | 51 fns, 0 structs | 0 effectful]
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
function al_f64_trunc(x: number): number { return Math.trunc(x); }

/** Render termination `(decreases ...)` measures as indented `% decreases:` comments inside Erlang function bodies. */
export function xarErlRenderDecreases(decs: unknown, env: unknown, stbl: unknown, acc: unknown): unknown {
  if ((decs === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const [es, _u] = xarErlExpr(head(decs), env, stbl, null, 0n);
    return xarErlRenderDecreases(tail(decs), env, stbl, cons(("    % decreases: " + xarSanitizeComment(es, null) + "\n"), acc));
  }
}

/** Format parameter type annotations into a comma-separated Erlang `-spec` argument list, defaulting untyped slots to `any()`. */
export function xarErlFmtSpecParams(ptypes: unknown, acc: unknown): unknown {
  if ((ptypes === null)) {
    return stringJoin(reverse(acc), ", ");
  } else {
    return xarErlFmtSpecParams(tail(ptypes), cons(((head(ptypes) === null) ? "any()" : head(ptypes)), acc));
  }
}

/** Check whether at least one parameter carries a type annotation so `-spec` comments are emitted only when typed. */
export function xarErlHasAnyTypeP(ptypes: unknown): unknown {
  if ((ptypes === null)) {
    return null;
  } else if ((!(head(ptypes) === null))) {
    return true;
  } else {
    return xarErlHasAnyTypeP(tail(ptypes));
  }
}

/** Render a `def`/`defun`/`def-`/`defmacro` as an Erlang function clause with docblocks, `-spec` comments, contracts, and `Result` postcondition checks. */
export function xarErlRenderDefun(form: unknown, isLocal: unknown, isMacro: unknown, env0: unknown, stbl: unknown, doc: unknown, annotate: unknown): unknown {
  const [_fnSym, rawFn, tparams0] = xarSplitFnHdr(head(tail(form)));
  const [tparamsAll, evars] = xarPartitionTparams(tparams0);
  const lenvs = xarT12LenTparams(form, tparamsAll);
  const tparams = xarT12StripLenTps(tparamsAll, lenvs, null);
  const rawPs = head(tail(tail(form)));
  const params = xarAppendFast(
    xarT15ErlWhereParams(head(tail(form))),
    (al_truthy(xarProperListP(rawPs)) ? rawPs : null)
  );
  const rest = tail(tail(tail(form)));
  const kw = xarErlEnvKw(env0);
  const cm = xarErlEnvCurmod(env0);
  const fnName = xarErlFlatFnName(rawFn, cm, kw, stbl);
  const modCtx = xarEnvToModCtx(xarEnvWithMod(xarEnvEmpty("py"), cm, xarErlEnvAliases(env0), xarErlEnvUnqual(env0)));
  const tpset = xarT12TpsetWithLens(((tparams === null) ? null : xarTparamStrsToSet(tparams, new Map())), lenvs);
  const evset = ((evars === null) ? null : xarTparamStrsToSet(evars, new Map()));
  const stblTp = xarStblWithEvset(xarStblWithTpset(stbl, tpset), evset);
  const ann = (al_truthy(annotate) ? xarErlAnnotateLine(form) : "");
  const [hasRet, rawRet, hasCap, capSpec, reqs0, ens0, decs, body] = xarSplitDefunPartsEv(rest, evset);
  const [retTyExpr, hasRpred, rpred] = (
  al_truthy(hasRet)
    ? xarSplitRetRefinementTp(rawRet, stblTp, tpset, modCtx)
    : [null, null, null]
);
  const fnEnv0 = xarErlEnvMake(
    new Map(),
    new Map(),
    kw,
    cm,
    xarErlEnvAliases(env0),
    xarErlEnvUnqual(env0),
    xarErlEnvFuns(env0),
    xarErlEnvVars(env0)
  );
  const [pnames, ptypes, paramReqs, uniqPs, env1] = xarErlBindParamsEx(params, isMacro, fnEnv0, stblTp, null, null, null, null);
  const reqs = xarAppendFast(paramReqs, reqs0);
  const ens = (al_truthy(hasRpred) ? cons(rpred, ens0) : ens0);
  const retTy = (al_truthy(hasRet) ? xarErlRenderType(retTyExpr, env1, stblTp, tpset) : null);
  const uniqAll = (
    (al_truthy(hasRet) && al_truthy(xarTyIsUniqueP(retTyExpr)))
      ? xarAppendFast(uniqPs, [("-> " + al_str(retTyExpr))])
      : uniqPs
  );
  const specCmt = (
    (al_truthy(hasRet) || al_truthy(xarErlHasAnyTypeP(ptypes)))
      ? ("% -spec " + fnName + "(" + xarErlFmtSpecParams(ptypes, null) + ") -> " + (al_truthy(hasRet) ? retTy : "any()") + ".\n")
      : ""
  );
  const bounds = xarTparamBounds(tparams, xarHdrConstraints(head(tail(form))), null);
  const benv = [new Map(), new Map(), kw, cm, xarErlEnvAliases(env0), xarErlEnvUnqual(env0)];
  const reqCmt = ((
    al_truthy(xarAnyBoundsP(bounds))
      ? ("% requires: " + xarSanitizeComment(
        xarBoundsNoteIn(xarPascalTparams(tparams, kw, null), bounds, benv, stbl, kw, "py", null),
        null
      ) + "\n")
      : ""
  ) + xarT15ErlWhereComment(head(tail(form)), env1, stblTp));
  const locCmt = (al_truthy(isMacro) ? "% @macro\n" : (al_truthy(isLocal) ? "% local\n" : ""));
  const capS = (al_truthy(hasCap) ? xarFmtCapSpec(capSpec) : ((!(evars === null)) ? stringJoin(evars, " ") : null));
  const capCmt = ((capS === null) ? "" : ("% !caps: " + xarSanitizeComment(capS, null) + "\n"));
  const uniqCmt = (
    (uniqAll === null)
      ? ""
      : ("% !unique: " + xarSanitizeComment(stringJoin(uniqAll, ", "), null) + "\n")
  );
  const borCmt = xarT21BorComment(params, pnames, "% &borrow: ");
  const decS = xarErlRenderDecreases(decs, env1, stblTp, null);
  const [reqLines, u1] = xarErlRenderAsserts(reqs, "requires", env1, stblTp, null);
  const env2 = xarErlEnvWithUsed(env1, u1);
  const reqPfx = ((reqLines === null) ? "" : (stringJoin(reqLines, ",\n") + ",\n"));
  if ((ens === null)) {
    const [bstr, _u2] = xarErlRenderBody(body, env2, stblTp, true, 1n);
    return (ann + doc + locCmt + capCmt + uniqCmt + borCmt + reqCmt + specCmt + fnName + "(" + stringJoin(pnames, ", ") + ") ->\n" + decS + reqPfx + "    " + bstr + ".\n\n");
  } else {
    const [rvar, env3] = xarErlFreshTmp("Result", env2);
    const [bstr, u2] = xarErlRenderBody(body, env3, stblTp, null, 1n);
    const ensEnv = xarErlEnvMake(
      mapPut(xarErlEnvRmap(env3), "result", rvar),
      u2,
      kw,
      cm,
      xarErlEnvAliases(env3),
      xarErlEnvUnqual(env3),
      xarErlEnvFuns(env3),
      xarErlEnvVars(env3)
    );
    const [ensLines, _u3] = xarErlRenderAsserts(ens, "ensures", ensEnv, stblTp, null);
    return (ann + doc + locCmt + capCmt + uniqCmt + borCmt + reqCmt + specCmt + fnName + "(" + stringJoin(pnames, ", ") + ") ->\n" + decS + reqPfx + "    " + rvar + " = " + bstr + ",\n" + stringJoin(ensLines, ",\n") + ",\n" + "    " + rvar + ".\n\n");
  }
}

/**
 * Struct -> -record(name, {f1, f2}). + non-colliding make_/p/getter/with_ helpers
 * Collect `(raw-field-str . mangled-field-atom)` pairs so getters/updaters derive names from raw
 * Alien field spellings while record patterns match the mangled Erlang field atoms.
 */
export function xarErlStructFieldPairs(fields: unknown, kw: unknown, acc: unknown): unknown {
  if ((!pairp(fields))) {
    return reverse(acc);
  } else {
    const [fsym, _ht, _ty] = xarSplitTypedItem(head(fields));
    const raw = al_str(fsym);
    return xarErlStructFieldPairs(tail(fields), kw, cons(cons(raw, xarErlAtomIdent(raw, kw)), acc));
  }
}

/** Extract the mangled Erlang field atom list from `(raw . atom)` struct field pairs. */
export function xarErlPairCdrs(ps: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    return xarErlPairCdrs(tail(ps), cons(tail(head(ps)), acc));
  }
}

/**
 * Build deduplicated Erlang constructor variable names and `field = Var` record initializer pairs from
 * a struct's field atoms so distinct fields like `a-1` and `a1` never collide in the head pattern.
 */
export function xarErlStructCtorArgs(fatoms: unknown, used: unknown, accV: unknown, accP: unknown): unknown {
  if ((fatoms === null)) {
    return [reverse(accV), reverse(accP)];
  } else {
    const fa = head(fatoms);
    const base = xarErlVarBase(fa);
    const vn = (used.has(base) ? xarErlFreshVarLoop(base, 1n, used) : base);
    return xarErlStructCtorArgs(tail(fatoms), mapPut(used, vn, true), cons(vn, accV), cons((fa + " = " + vn), accP));
  }
}

/**
 * Emit non-colliding per-field record getter and functional-update (`with_`) helper functions for an
 * Erlang `-record`, deriving function names from raw Alien field names and threading `seen`.
 */
export function xarErlStructFieldHelpers(rname: unknown, sraw: unknown, curmod: unknown, fentries: unknown, kw: unknown, stbl: unknown, seen: unknown, acc: unknown): unknown {
  if ((fentries === null)) {
    return [bytesConcat(reverse(acc)), seen];
  } else {
    const fraw = head(head(fentries));
    const fa = tail(head(fentries));
    const gfn = xarErlFlatFnName((sraw + "-" + fraw), curmod, kw, stbl);
    const wfn = xarErlFlatFnName((sraw + "-with-" + fraw), curmod, kw, stbl);
    const gkey = ("__def_" + gfn + "/1");
    const wkey = ("__def_" + wfn + "/2");
    const hasG = al_bool(seen.has(gkey));
    const gline = (al_truthy(hasG) ? "" : (gfn + "(#" + rname + "{" + fa + " = Val}) -> Val.\n"));
    const seen1 = (al_truthy(hasG) ? seen : mapPut(seen, gkey, true));
    const hasW = al_bool(seen1.has(wkey));
    const wline = (al_truthy(hasW) ? "" : (wfn + "(Rec, Val) -> Rec#" + rname + "{" + fa + " = Val}.\n"));
    const seen2 = (al_truthy(hasW) ? seen1 : mapPut(seen1, wkey, true));
    return xarErlStructFieldHelpers(rname, sraw, curmod, tail(fentries), kw, stbl, seen2, cons((gline + wline), acc));
  }
}

/**
 * Render `(struct ...)` / `(defstruct ...)` as an Erlang `-record(...)` declaration plus non-colliding
 * `make_*`, `*_p`, getter, and updater helpers (giving a field named `p` priority over `s_p/1` as in Alien).
 */
export function xarErlRenderStruct(form: unknown, env: unknown, stbl: unknown, doc: unknown, annotate: unknown): unknown {
  const [_ssym, snameRaw, tparams0] = xarSplitTypeHdr(head(tail(form)));
  const [tparams, _evs] = xarPartitionTparams(tparams0);
  const kw = xarErlEnvKw(env);
  const cm = xarErlEnvCurmod(env);
  const rname = xarErlFlatFnName(snameRaw, cm, kw, stbl);
  const modCtx = xarEnvToModCtx(xarEnvWithMod(xarEnvEmpty("py"), cm, xarErlEnvAliases(env), xarErlEnvUnqual(env)));
  const tpset = xarTparamStrsToSet(tparams, new Map());
  const stblTp = xarStblWithHdrParams(stbl, tpset, tparams0);
  const fields = xarStructFieldsCtx(form, stblTp, tpset, modCtx);
  const fentries = xarErlStructFieldPairs(fields, kw, null);
  const fatoms = xarErlPairCdrs(fentries, null);
  const ann = (al_truthy(annotate) ? xarErlAnnotateLine(form) : "");
  const recDecl = (ann + doc + "-record(" + rname + ", {" + stringJoin(fatoms, ", ") + "}).\n\n");
  const funs = xarErlEnvFuns(env);
  const nfields = xarProperListLen(fatoms);
  const mkFn = xarErlFlatFnName(("make-" + snameRaw), cm, kw, stbl);
  const pFn = xarErlFlatFnName((snameRaw + "-p"), cm, kw, stbl);
  const mkKey = ("__def_" + mkFn + "/" + al_str(nfields));
  const pKey = ("__def_" + pFn + "/1");
  const [vargs, fpairs] = xarErlStructCtorArgs(fatoms, new Map(), null, null);
  const hasMk = al_bool(funs.has(mkKey));
  const mkLine = (
    al_truthy(hasMk)
      ? ""
      : (mkFn + "(" + stringJoin(vargs, ", ") + ") -> #" + rname + "{" + stringJoin(fpairs, ", ") + "}.\n")
  );
  const seen1 = (al_truthy(hasMk) ? funs : mapPut(funs, mkKey, true));
  const [flines, seen2] = xarErlStructFieldHelpers(rname, snameRaw, cm, fentries, kw, stbl, seen1, null);
  const hasP = al_bool(seen2.has(pKey));
  const pLine = (al_truthy(hasP) ? "" : (pFn + "(X) -> is_record(X, " + rname + ").\n"));
  const seen3 = (al_truthy(hasP) ? seen2 : mapPut(seen2, pKey, true));
  const hblock = (mkLine + pLine + flines);
  return [recDecl, ((al_len(hblock) === 0n) ? "" : (hblock + "\n")), seen3];
}

/** Data ADT -> tagged tuple -type comment/spec */
export function xarErlDataVarType(v: unknown, env: unknown, stbl: unknown, tpset: unknown): unknown {
  const kw = xarErlEnvKw(env);
  if (symbolp(v)) {
    return ("{" + xarErlAdtTag(al_str(v), kw) + "}");
  } else if ((!pairp(v))) {
    return "any()";
  } else {
    const vraw = al_str(head(v));
    const tag = xarErlAdtTag(vraw, kw);
    const ftys = xarErlDataFieldTypes(tail(v), env, stbl, tpset, null);
    if ((ftys === null)) {
      return ("{" + tag + "}");
    } else {
      return ("{" + tag + ", " + stringJoin(ftys, ", ") + "}");
    }
  }
}

/** Render the field types of an ADT variant into Erlang Dialyzer type strings, defaulting untyped fields to `any()`. */
export function xarErlDataFieldTypes(fields: unknown, env: unknown, stbl: unknown, tpset: unknown, acc: unknown): unknown {
  if ((!pairp(fields))) {
    return reverse(acc);
  } else {
    const [_fsym, hasTy, ty] = xarSplitTypedItem(head(fields));
    return xarErlDataFieldTypes(tail(fields), env, stbl, tpset, cons((al_truthy(hasTy) ? xarErlRenderType(ty, env, stbl, tpset) : "any()"), acc));
  }
}

/** Render all variants of a `(data ...)` sum type into `{tag, ...}` Erlang tagged-tuple type expressions. */
export function xarErlDataVariantsTypes(vs: unknown, env: unknown, stbl: unknown, tpset: unknown, acc: unknown): unknown {
  if ((!pairp(vs))) {
    return reverse(acc);
  } else {
    return xarErlDataVariantsTypes(tail(vs), env, stbl, tpset, cons(xarErlDataVarType(head(vs), env, stbl, tpset), acc));
  }
}

/** Convert generic type parameter names into Erlang capitalized type variables for `%% -type` comments. */
export function xarErlTparamsVars(tps: unknown, acc: unknown): unknown {
  if ((tps === null)) {
    return reverse(acc);
  } else {
    return xarErlTparamsVars(tail(tps), cons(xarErlTvarName(head(tps)), acc));
  }
}

/** Render an algebraic `(data ...)` type as a `%% -type name(Params) :: {tag, ...} | ...` tagged-tuple specification comment. */
export function xarErlRenderData(form: unknown, env: unknown, stbl: unknown, doc: unknown, annotate: unknown): unknown {
  const [_tsym, tnameRaw, tparams0] = xarSplitTypeHdr(head(tail(form)));
  const [tparams, _evs] = xarPartitionTparams(tparams0);
  const kw = xarErlEnvKw(env);
  const cm = xarErlEnvCurmod(env);
  const tatom = xarErlFlatFnName(tnameRaw, cm, kw, stbl);
  const tpset = xarTparamStrsToSet(tparams, new Map());
  const stblTp = xarStblWithHdrParams(stbl, tpset, tparams0);
  const tvars = xarErlTparamsVars(tparams, null);
  const vstrs = xarErlDataVariantsTypes(tail(tail(form)), env, stblTp, tpset, null);
  const ann = (al_truthy(annotate) ? xarErlAnnotateLine(form) : "");
  const rhs = ((vstrs === null) ? "none()" : stringJoin(vstrs, " | "));
  return (ann + doc + "%% -type " + tatom + "(" + stringJoin(tvars, ", ") + ") :: " + rhs + ".\n\n");
}

/** Recognize Alien primitive/container names that translate directly to built-in Erlang Dialyzer types. */
export function xarErlPrimTypeP(nm: unknown): unknown {
  return (
    al_equal(nm, "i64") ||
    (
      al_equal(nm, "int") ||
      (
        al_equal(nm, "fixnum") ||
        (
          al_equal(nm, "num") ||
          (
            al_equal(nm, "f64") ||
            (
              al_equal(nm, "float") ||
              (
                al_equal(nm, "bool") ||
                (
                  al_equal(nm, "boolean") ||
                  (
                    al_equal(nm, "str") ||
                    (
                      al_equal(nm, "string") ||
                      (
                        al_equal(nm, "slice") ||
                        (
                          al_equal(nm, "sym") ||
                          (
                            al_equal(nm, "symbol") ||
                            (
                              al_equal(nm, "pid") ||
                              (
                                al_equal(nm, "any") ||
                                (
                                  al_equal(nm, "val") ||
                                  (
                                    al_equal(nm, "t") ||
                                    (
                                      al_equal(nm, "f64-vec") ||
                                      (
                                        al_equal(nm, "f32-vec") ||
                                        (
                                          al_equal(nm, "i64-vec") ||
                                          (
                                            al_equal(nm, "i32-vec") ||
                                            (
                                              al_equal(nm, "u8-vec") ||
                                              (
                                                al_equal(nm, "list") ||
                                                (
                                                  al_equal(nm, "vec") ||
                                                  (
                                                    al_equal(nm, "vector") ||
                                                    (
                                                      al_equal(nm, "pvec") ||
                                                      (
                                                        al_equal(nm, "map") ||
                                                        (al_equal(nm, "pair") || (al_equal(nm, "tuple") || al_equal(nm, "future")))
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

/** Return the set of built-in Erlang `name/arity` type keys that must not be redefined by user `-type` attributes. */
export function xarErlBuiltinTypeSet(): unknown {
  return xarListToSet(
    [
      "integer/0",
      "string/0",
      "list/0",
      "list/1",
      "map/0",
      "boolean/0",
      "term/0",
      "number/0",
      "node/0",
      "timeout/0",
      "byte/0",
      "char/0",
      "any/0",
      "none/0",
      "tuple/0",
      "atom/0",
      "float/0",
      "binary/0",
      "bitstring/0",
      "pid/0",
      "port/0",
      "reference/0",
      "function/0",
      "fun/0",
      "iolist/0",
      "iodata/0",
      "module/0",
      "mfa/0",
      "arity/0",
      "identifier/0",
      "no_return/0",
      "pos_integer/0",
      "neg_integer/0",
      "non_neg_integer/0",
      "nonempty_list/0",
      "nonempty_list/1",
      "maybe_improper_list/0",
      "maybe_improper_list/2",
      "nonempty_improper_list/2",
      "nonempty_maybe_improper_list/0",
      "nonempty_maybe_improper_list/2",
      "nonempty_string/0",
      "nonempty_binary/0",
      "nonempty_bitstring/0",
      "nil/0",
      "dynamic/0"
    ]
  );
}

/** Check whether a list of type parameter names contains duplicate Erlang variable spellings. */
export function xarErlTparamsDupP(tps: unknown, seen: unknown): unknown {
  if ((tps === null)) {
    return null;
  } else {
    const v = xarErlTvarName(head(tps));
    if (seen.has(v)) {
      return true;
    } else {
      return xarErlTparamsDupP(tail(tps), mapPut(seen, v, true));
    }
  }
}

/** Check whether a lowercased type parameter occurs anywhere inside a proper list of Alien type expressions. */
export function xarErlTvarUsedListP(tp: unknown, xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (pairp(xs)) {
    if (al_truthy(xarErlTvarUsedP(tp, head(xs)))) {
      return true;
    } else {
      return xarErlTvarUsedListP(tp, tail(xs));
    }
  } else {
    return null;
  }
}

/** Check whether a lowercased type parameter is actually emitted by `xar-erl-render-type` for `ty`, matching its exact arity rules so unused Erlang `-type` params get `_`-prefixed. */
export function xarErlTvarUsedP(tp: unknown, ty: unknown): unknown {
  if (al_truthy(xarT15RecordP(ty))) {
    return xarT15ErlRecordTvarUsedP(tp, ty);
  } else if (al_truthy(xarT18bDynTypeP(ty))) {
    return null;
  } else if (symbolp(ty)) {
    const [_isb, nm] = xarStripBang(stringDowncase(al_str(ty)));
    return al_equal(nm, tp);
  } else if ((pairp(ty) && symbolp(head(ty)))) {
    const [_isb, hn] = xarStripBang(stringDowncase(al_str(head(ty))));
    const args = tail(ty);
    if ((al_equal(hn, "list") || al_equal(hn, "vec") || al_equal(hn, "pvec") || al_equal(hn, "?"))) {
      return (pairp(args) ? xarErlTvarUsedP(tp, head(args)) : null);
    } else if (al_truthy(xarStrEq2(hn, "map", "pair"))) {
      return al_or(
        (pairp(args) ? xarErlTvarUsedP(tp, head(args)) : null),
        () => (pairp(args) ? (pairp(tail(args)) ? xarErlTvarUsedP(tp, head(tail(args))) : null) : null)
      );
    } else if (al_truthy(xarStrEq2(hn, "values", "tuple"))) {
      return (al_truthy(xarProperListP(args)) ? xarErlTvarUsedListP(tp, args) : null);
    } else if (al_equal(hn, "future")) {
      return null;
    } else if (al_truthy(xarStrEq2(hn, "fn", "function"))) {
      return al_or(
        (
          pairp(args)
            ? (al_truthy(xarProperListP(head(args))) ? xarErlTvarUsedListP(tp, head(args)) : null)
            : null
        ),
        () => (pairp(args) ? (pairp(tail(args)) ? xarErlTvarUsedP(tp, head(tail(args))) : null) : null)
      );
    } else if (al_equal(hn, "struct")) {
      return (pairp(args) ? ((tail(args) === null) ? xarErlTvarUsedP(tp, head(args)) : null) : null);
    } else if (al_equal(hn, "or")) {
      return (al_truthy(xarProperListP(args)) ? xarErlTvarUsedListP(tp, args) : null);
    } else if (al_equal(hn, "pid")) {
      return null;
    } else {
      return (al_truthy(xarProperListP(args)) ? xarErlTvarUsedListP(tp, args) : null);
    }
  } else {
    return null;
  }
}

/** Format generic type parameters for an Erlang `-type` header, mapping bare `_` to `_V` and prefixing `_` on parameters unused in the RHS so `erlc` accepts them. */
export function xarErlAliasTparamsVars(tps: unknown, ty: unknown, acc: unknown): unknown {
  if ((tps === null)) {
    return reverse(acc);
  } else {
    const tp = head(tps);
    const v0 = xarErlTvarName(tp);
    const v = (
      (al_truthy(xarErlTvarUsedP(tp, ty)) || ((al_len(v0) > 0n) && (al_at(v0, 0n) === 95n)))
        ? v0
        : ("_" + v0)
    );
    return xarErlAliasTparamsVars(tail(tps), ty, cons(v, acc));
  }
}

/** Validate that every type expression in a list is safe to emit inside a real Erlang `-type` attribute. */
export function xarErlTypeSafeListP(xs: unknown, env: unknown, stbl: unknown, tpset: unknown, safeSet: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if (pairp(xs)) {
    if (al_truthy(xarErlTypeSafeP(head(xs), env, stbl, tpset, safeSet))) {
      return xarErlTypeSafeListP(tail(xs), env, stbl, tpset, safeSet);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Check whether an Alien type expression references only built-in Erlang types, scoped type vars, and declared safe `-type` aliases. */
export function xarErlTypeSafeP(ty: unknown, env: unknown, stbl: unknown, tpset: unknown, safeSet: unknown): unknown {
  if (al_truthy(xarT15RecordP(ty))) {
    return xarT15ErlRecordSafeP(ty, env, stbl, tpset, safeSet);
  } else if (al_truthy(xarT18bDynTypeP(ty))) {
    return true;
  } else if (al_truthy(xarT15ProjectionTrait(ty, stbl))) {
    return true;
  } else if (symbolp(ty)) {
    const [isb, nm] = xarStripBang(stringDowncase(al_str(ty)));
    const rawSym = (al_truthy(isb) ? al_sub(al_str(ty), 1n, al_len(al_str(ty))) : al_str(ty));
    if (((!(tpset === null)) && tpset.has(nm))) {
      return true;
    } else if (al_truthy(xarErlPrimTypeP(nm))) {
      return true;
    } else {
      const [tatom, isRem] = xarErlResolveTypeAtom(rawSym, env, stbl);
      return (al_bool((!al_truthy(isRem))) && al_bool(safeSet.has((tatom + "/0"))));
    }
  } else if ((pairp(ty) && symbolp(head(ty)))) {
    const [isb, hn] = xarStripBang(stringDowncase(al_str(head(ty))));
    const args = tail(ty);
    const rawHd = (al_truthy(isb) ? al_sub(al_str(head(ty)), 1n, al_len(al_str(head(ty)))) : al_str(head(ty)));
    if ((al_equal(hn, "list") || al_equal(hn, "vec") || al_equal(hn, "pvec") || al_equal(hn, "?"))) {
      if (pairp(args)) {
        return xarErlTypeSafeP(head(args), env, stbl, tpset, safeSet);
      } else {
        return true;
      }
    } else if (al_truthy(xarStrEq2(hn, "map", "pair"))) {
      return (
        al_truthy((pairp(args) ? xarErlTypeSafeP(head(args), env, stbl, tpset, safeSet) : true))
          ? (
            (pairp(args) && pairp(tail(args)))
              ? xarErlTypeSafeP(head(tail(args)), env, stbl, tpset, safeSet)
              : true
          )
          : null
      );
    } else if (al_truthy(xarStrEq2(hn, "values", "tuple"))) {
      return (al_truthy(xarProperListP(args)) ? xarErlTypeSafeListP(args, env, stbl, tpset, safeSet) : null);
    } else if (al_equal(hn, "future")) {
      return true;
    } else if (al_truthy(xarStrEq2(hn, "fn", "function"))) {
      return (
        al_truthy((
          (pairp(args) && al_truthy(xarProperListP(head(args))))
            ? xarErlTypeSafeListP(head(args), env, stbl, tpset, safeSet)
            : true
        ))
          ? (
            (pairp(args) && pairp(tail(args)))
              ? xarErlTypeSafeP(head(tail(args)), env, stbl, tpset, safeSet)
              : true
          )
          : null
      );
    } else if (al_equal(hn, "struct")) {
      if ((pairp(args) && (tail(args) === null))) {
        return xarErlTypeSafeP(head(args), env, stbl, tpset, safeSet);
      } else {
        return true;
      }
    } else if (al_equal(hn, "or")) {
      return (al_truthy(xarProperListP(args)) ? xarErlTypeSafeListP(args, env, stbl, tpset, safeSet) : null);
    } else if (al_equal(hn, "pid")) {
      return true;
    } else if (al_truthy(xarPrimVecHeadP(hn))) {
      return al_bool((xarPrimVecLen(args) >= 0n));
    } else {
      const [tatom, isRem] = xarErlResolveTypeAtom(rawHd, env, stbl);
      const vargs = xarStripEffTypeArgs(args, stringDowncase(al_str(head(ty))), stbl, xarEnvToModCtx(env));
      const n = xarProperListLen(vargs);
      return (
        (!al_truthy(isRem))
          ? (
            (n >= 0n)
              ? (
                safeSet.has((tatom + "/" + al_str(n)))
                  ? xarErlTypeSafeListP(vargs, env, stbl, tpset, safeSet)
                  : null
              )
              : null
          )
          : null
      );
    }
  } else {
    return true;
  }
}

/** Collect all `(type ...)` alias declarations across top-level and module forms, skipping duplicates and built-in Erlang type keys. */
export function xarErlCollectTypeAliasesLoop(forms: unknown, env: unknown, stbl: unknown, posPfx: unknown, idx: unknown, builtins: unknown, seen: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return [reverse(acc), seen];
  } else {
    const f = head(forms);
    const rem = tail(forms);
    const nidx = al_wrap((idx + 1n));
    if ((!(pairp(f) && symbolp(head(f))))) {
      return xarErlCollectTypeAliasesLoop(rem, env, stbl, posPfx, nidx, builtins, seen, acc);
    } else {
      const hn = al_str(head(f));
      const flen = xarProperListLen(f);
      if (al_equal(hn, "import")) {
        return xarErlCollectTypeAliasesLoop(rem, xarErlEnvApplyImport(env, f, stbl), stbl, posPfx, nidx, builtins, seen, acc);
      } else if ((al_equal(hn, "module") && (flen >= 2n) && symbolp(head(tail(f))))) {
        const mlow = stringDowncase(al_str(head(tail(f))));
        const cpfx = (al_equal(posPfx, "t:") ? ("m:" + al_str(idx) + ":") : (posPfx + al_str(idx) + ":"));
        const menv = xarErlEnvWithMod(env, mlow, new Map(), new Map());
        const [subEntries, seen1] = xarErlCollectTypeAliasesLoop(tail(tail(f)), menv, stbl, cpfx, 0n, builtins, seen, null);
        return xarErlCollectTypeAliasesLoop(rem, env, stbl, posPfx, nidx, builtins, seen1, xarRevAppend(subEntries, acc));
      } else if (((al_equal(hn, "type") || al_equal(hn, "newtype")) &&
        (flen >= 3n) &&
        (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f)))))))) {
        const [_tsym, traw, tparams0] = xarSplitTypeHdr(head(tail(f)));
        const [tparams, _evs] = xarPartitionTparams(tparams0);
        const kw = xarErlEnvKw(env);
        const cm = xarErlEnvCurmod(env);
        const tatom = xarErlFlatFnName(traw, cm, kw, stbl);
        const arity = xarProperListLen(tparams);
        const taKey = (tatom + "/" + al_str(arity));
        const posKey = (posPfx + al_str(idx));
        const dupTp = xarErlTparamsDupP(tparams, new Map());
        const rawTgt = head(tail(tail(f)));
        const tgt = (
          al_equal(hn, "newtype")
            ? (() => {
              const [bc, _a] = xarT21aUnwrapBase(rawTgt, stbl, xarEnvToModCtx(env));
              return bc;
            })()
            : rawTgt
        );
        if ((al_truthy(dupTp) || seen.has(taKey) || builtins.has(taKey))) {
          return xarErlCollectTypeAliasesLoop(rem, env, stbl, posPfx, nidx, builtins, seen, acc);
        } else {
          return xarErlCollectTypeAliasesLoop(rem, env, stbl, posPfx, nidx, builtins, mapPut(seen, taKey, true), cons([taKey, posKey, tparams, tgt, env, tparams0], acc));
        }
      } else {
        return xarErlCollectTypeAliasesLoop(rem, env, stbl, posPfx, nidx, builtins, seen, acc);
      }
    }
  }
}

/** Run one filtering pass over collected Erlang type aliases, retaining only those whose RHS is `erlc`-safe under `safe-set`. */
export function xarErlFilterSafeOnce(entries: unknown, stbl: unknown, safeSet: unknown, nextSet: unknown, dropped: unknown): unknown {
  if ((entries === null)) {
    return [nextSet, dropped];
  } else {
    const e = head(entries);
    const taKey = al_at(e, 0n);
    const tparams = al_at(e, 2n);
    const target = al_at(e, 3n);
    const eenv = al_at(e, 4n);
    const tparams0 = ((al_len(e) > 5n) ? al_at(e, 5n) : tparams);
    if ((!safeSet.has(taKey))) {
      return xarErlFilterSafeOnce(tail(entries), stbl, safeSet, nextSet, dropped);
    } else {
      const tpset = ((tparams === null) ? null : xarTparamStrsToSet(tparams, new Map()));
      const stblTp = xarStblWithHdrParams(stbl, tpset, tparams0);
      if (al_truthy(xarErlTypeSafeP(target, eenv, stblTp, tpset, safeSet))) {
        return xarErlFilterSafeOnce(tail(entries), stbl, safeSet, mapPut(nextSet, taKey, true), dropped);
      } else {
        return xarErlFilterSafeOnce(tail(entries), stbl, safeSet, nextSet, true);
      }
    }
  }
}

/** Compute the greatest fixed point of mutually `erlc`-safe Erlang `-type` aliases. */
export function xarErlComputeSafeTypes(entries: unknown, stbl: unknown, safeSet: unknown): unknown {
  const [nextSet, dropped] = xarErlFilterSafeOnce(entries, stbl, safeSet, new Map(), null);
  if (al_truthy(dropped)) {
    return xarErlComputeSafeTypes(entries, stbl, nextSet);
  } else {
    return nextSet;
  }
}

/** Extract positional keys and ordered `atom/arity` export entries for all `erlc`-safe Erlang type aliases. */
export function xarErlFinalizeSafeTypes(entries: unknown, safeSet: unknown, safePos: unknown, expAcc: unknown): unknown {
  if ((entries === null)) {
    return [safePos, reverse(expAcc)];
  } else {
    const e = head(entries);
    const taKey = al_at(e, 0n);
    const posKey = al_at(e, 1n);
    if (safeSet.has(taKey)) {
      return xarErlFinalizeSafeTypes(tail(entries), safeSet, mapPut(safePos, posKey, true), cons(taKey, expAcc));
    } else {
      return xarErlFinalizeSafeTypes(tail(entries), safeSet, safePos, expAcc);
    }
  }
}

/** Render a `(type Alias Target)` or `(type (Alias tp1 ...) Target)` form as a real Erlang `-type` attribute when `erlc`-safe, or a `%% -type` comment otherwise. */
export function xarErlRenderTypeAlias(form: unknown, env: unknown, stbl: unknown, doc: unknown, annotate: unknown, posKey: unknown): unknown {
  const [_tsym, tnameRaw, tparams0] = xarSplitTypeHdr(head(tail(form)));
  const [tparams, _evs] = xarPartitionTparams(tparams0);
  const targetTy = head(tail(tail(form)));
  const kw = xarErlEnvKw(env);
  const cm = xarErlEnvCurmod(env);
  const tatom = xarErlFlatFnName(tnameRaw, cm, kw, stbl);
  const tpset = ((tparams === null) ? null : xarTparamStrsToSet(tparams, new Map()));
  const stblTp = xarStblWithHdrParams(stbl, tpset, tparams0);
  const tvars = xarErlAliasTparamsVars(tparams, targetTy, null);
  const rhs = xarErlRenderType(targetTy, env, stblTp, tpset);
  const ann = (al_truthy(annotate) ? xarErlAnnotateLine(form) : "");
  const note = (
    al_truthy(xarT12RefineP(targetTy, stbl, xarEnvToModCtx(env)))
      ? ("% " + xarT12RefineNote(targetTy) + "\n")
      : ""
  );
  const spos = ((stbl === null) ? null : (stbl.get("__erl_safe_pos") ?? null));
  const pfx = (((!(spos === null)) && spos.has(posKey)) ? "-type " : "%% -type ");
  return (ann + doc + note + pfx + tatom + "(" + stringJoin(tvars, ", ") + ") :: " + rhs + ".\n\n");
}

/** Apply (import ...) to Erlang env */
export function xarErlEnvApplyImport(env: unknown, f: unknown, stbl: unknown): unknown {
  if ((!(pairp(tail(f)) && symbolp(head(tail(f)))))) {
    return env;
  } else {
    const tm = stringDowncase(al_str(head(tail(f))));
    const [hasAl, alias, hasOn, onlys] = xarParseImportOpts(tail(tail(f)), null, null, null, null);
    const apfx = (al_truthy(hasAl) ? stringDowncase(al_str(alias)) : tm);
    const al1 = mapPut(xarErlEnvAliases(env), apfx, tm);
    const uq0 = xarErlEnvUnqual(env);
    const uq1 = ((al_truthy(hasOn) && al_truthy(xarProperListP(onlys))) ? xarEnvAddOnly(uq0, tm, onlys) : (al_truthy(hasAl) ? uq0 : (() => {
      const expAll = ((stbl === null) ? null : (stbl.get(("__mod_exp_all_" + tm)) ?? null));
      const exps = ((stbl === null) ? null : (stbl.get(("__mod_exps_" + tm)) ?? null));
      if (((!al_truthy(expAll)) && (!(exps === null)))) {
        return xarEnvAddKeys(uq0, tm, mapKeys(exps));
      } else {
        const defs = ((stbl === null) ? null : (stbl.get(("__mod_defs_" + tm)) ?? null));
        if ((defs === null)) {
          return uq0;
        } else {
          return xarEnvAddKeys(uq0, tm, mapKeys(defs));
        }
      }
    })()));
    return xarErlEnvWithMod(env, xarErlEnvCurmod(env), al1, uq1);
  }
}

/** Top-level walk collecting records, type specs, functions, and stray expressions with positional docblocks and recursive `pos-pfx` keys. */
export function xarErlRenderFormsLoop(forms: unknown, env: unknown, stbl: unknown, docs: unknown, docPfx: unknown, posPfx: unknown, idx: unknown, annotate: unknown, recAcc: unknown, typeAcc: unknown, fnAcc: unknown, topAcc: unknown): unknown {
  if ((forms === null)) {
    return [recAcc, typeAcc, fnAcc, topAcc];
  } else {
    const f = head(forms);
    const rem = tail(forms);
    const nidx = al_wrap((idx + 1n));
    if ((!(pairp(f) && symbolp(head(f))))) {
      return xarErlRenderFormsLoop(rem, env, stbl, docs, docPfx, posPfx, nidx, annotate, recAcc, typeAcc, fnAcc, cons(f, topAcc));
    } else {
      const hn = al_str(head(f));
      const flen = xarProperListLen(f);
      const doc = xarRenderDocblockFor(f, docs, docPfx, idx, "erl");
      if (((flen >= 3n) &&
        (((al_equal(hn, "def") ||
              al_equal(hn, "defun") ||
              al_equal(hn, "def-") ||
              al_equal(hn, "defun-local")) &&
            al_truthy(xarFnHdrP(head(tail(f))))) ||
          (al_equal(hn, "defmacro") && symbolp(head(tail(f))))))) {
        const code = xarErlRenderDefun(f, xarStrEq2(hn, "def-", "defun-local"), al_equal(hn, "defmacro"), env, stbl, doc, annotate);
        return xarErlRenderFormsLoop(rem, env, stbl, docs, docPfx, posPfx, nidx, annotate, recAcc, typeAcc, cons(code, fnAcc), topAcc);
      } else if ((al_truthy(xarStrEq2(hn, "struct", "defstruct")) &&
        (flen >= 2n) &&
        (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f)))))))) {
        const [rdecl, hcode, funs2] = xarErlRenderStruct(f, env, stbl, doc, annotate);
        const env2 = xarErlEnvMake(
          xarErlEnvRmap(env),
          xarErlEnvUsed(env),
          xarErlEnvKw(env),
          xarErlEnvCurmod(env),
          xarErlEnvAliases(env),
          xarErlEnvUnqual(env),
          funs2,
          xarErlEnvVars(env)
        );
        return xarErlRenderFormsLoop(rem, env2, stbl, docs, docPfx, posPfx, nidx, annotate, cons(rdecl, recAcc), typeAcc, ((al_len(hcode) === 0n) ? fnAcc : cons(hcode, fnAcc)), topAcc);
      } else if ((al_equal(hn, "data") &&
        (flen >= 2n) &&
        (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f)))))))) {
        const tdecl = xarErlRenderData(f, env, stbl, doc, annotate);
        return xarErlRenderFormsLoop(rem, env, stbl, docs, docPfx, posPfx, nidx, annotate, recAcc, cons(tdecl, typeAcc), fnAcc, topAcc);
      } else if ((al_equal(hn, "type") &&
        (flen >= 3n) &&
        (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f)))))))) {
        const tdecl = xarErlRenderTypeAlias(f, env, stbl, doc, annotate, (posPfx + al_str(idx)));
        return xarErlRenderFormsLoop(rem, env, stbl, docs, docPfx, posPfx, nidx, annotate, recAcc, cons(tdecl, typeAcc), fnAcc, topAcc);
      } else if (al_truthy(xarT21aNewtypeFormP(f))) {
        const tdecl = xarT21aRenderErlDecl(f, env, stbl, doc, annotate, (posPfx + al_str(idx)));
        return xarErlRenderFormsLoop(rem, env, stbl, docs, docPfx, posPfx, nidx, annotate, recAcc, cons(tdecl, typeAcc), fnAcc, topAcc);
      } else if ((al_equal(hn, "defvar") && (flen >= 2n) && symbolp(head(tail(f))))) {
        const raw = al_str(head(tail(f)));
        const kw = xarErlEnvKw(env);
        const cm = xarErlEnvCurmod(env);
        const vfn = xarErlFlatFnName(raw, cm, kw, stbl);
        const init = ((flen >= 3n) ? head(tail(tail(f))) : null);
        const ann = (al_truthy(annotate) ? xarErlAnnotateLine(f) : "");
        const [istr, _u] = xarErlExpr(init, env, stbl, true, 1n);
        const code = (ann + vfn + "() ->\n    " + istr + ".\n\n");
        return xarErlRenderFormsLoop(rem, env, stbl, docs, docPfx, posPfx, nidx, annotate, recAcc, typeAcc, cons(code, fnAcc), topAcc);
      } else if (al_truthy(xarTraitFormP(f))) {
        const tdecl = xarErlRenderTrait(f, env, stbl, doc, annotate);
        return xarErlRenderFormsLoop(rem, env, stbl, docs, docPfx, posPfx, nidx, annotate, recAcc, cons(tdecl, typeAcc), fnAcc, topAcc);
      } else if (al_truthy(xarImplFormP(f))) {
        const code = xarErlRenderImpl(f, env, stbl, doc, annotate);
        return xarErlRenderFormsLoop(rem, env, stbl, docs, docPfx, posPfx, nidx, annotate, recAcc, typeAcc, cons(code, fnAcc), topAcc);
      } else if (al_equal(hn, "export")) {
        return xarErlRenderFormsLoop(rem, env, stbl, docs, docPfx, posPfx, nidx, annotate, recAcc, typeAcc, fnAcc, topAcc);
      } else if (al_equal(hn, "extern-c")) {
        const code = (doc + xarRenderExternC(f, xarEnvEmptyS("erl", stbl), "erl"));
        return xarErlRenderFormsLoop(rem, env, stbl, docs, docPfx, posPfx, nidx, annotate, recAcc, typeAcc, cons(code, fnAcc), topAcc);
      } else if (al_equal(hn, "export-c")) {
        const code = (doc + xarRenderExportC(f, xarEnvEmptyS("erl", stbl), "erl"));
        return xarErlRenderFormsLoop(rem, env, stbl, docs, docPfx, posPfx, nidx, annotate, recAcc, typeAcc, cons(code, fnAcc), topAcc);
      } else if (al_equal(hn, "import")) {
        const env2 = xarErlEnvApplyImport(env, f, stbl);
        return xarErlRenderFormsLoop(rem, env2, stbl, docs, docPfx, posPfx, nidx, annotate, recAcc, typeAcc, fnAcc, topAcc);
      } else if ((al_equal(hn, "module") && (flen >= 2n) && symbolp(head(tail(f))))) {
        const mraw = al_str(head(tail(f)));
        const mlow = stringDowncase(mraw);
        const cpfx = (al_equal(docPfx, "t:") ? ("m:" + al_str(idx) + ":") : "");
        const pcpfx = (al_equal(posPfx, "t:") ? ("m:" + al_str(idx) + ":") : (posPfx + al_str(idx) + ":"));
        const mhdr = (doc + "% module " + xarSanitizeComment(mraw, null) + "\n\n");
        const menv = xarErlEnvWithMod(env, mlow, new Map(), new Map());
        const [r1, t1, f1, top1] = xarErlRenderFormsLoop(tail(tail(f)), menv, stbl, docs, cpfx, pcpfx, 0n, annotate, recAcc, typeAcc, cons(mhdr, fnAcc), topAcc);
        return xarErlRenderFormsLoop(rem, env, stbl, docs, docPfx, posPfx, nidx, annotate, r1, t1, f1, top1);
      } else {
        return xarErlRenderFormsLoop(rem, env, stbl, docs, docPfx, posPfx, nidx, annotate, recAcc, typeAcc, fnAcc, cons(f, topAcc));
      }
    }
  }
}

/** Scan rendered Erlang code for referenced `al_*` helpers and close transitive helper dependencies (`al_assert` -> `al_truthy`, `al_f64` -> `al_int`). */
export function xarErlHelpersUsed(body: unknown): unknown {
  const u0 = xarListToSet(xarHelpersUsedLoop(xarErlHelperNames(), body, null));
  const u1 = (u0.has("al_assert") ? mapPut(u0, "al_truthy", true) : u0);
  const u2 = (u1.has("al_f64") ? mapPut(u1, "al_int", true) : u1);
  return u2;
}

/** Emit minimal Erlang definitions for only the `al_*` Alien semantics helper functions referenced in the rendered module. */
export function xarErlRenderHelpers(body: unknown): unknown {
  const used = xarErlHelpersUsed(body);
  if ((mapKeys(used) === null)) {
    return "";
  } else {
    return ("%% Alien semantics helpers\n\n" + xarCgeMPrelude(
      used,
      "al_truthy"(
        "al_truthy(nil) -> false;\n",
        "al_truthy(false) -> false;\n",
        "al_truthy(_) -> true.\n\n"
      ),
      "al_assert"(
        "al_assert(Cond, Kind) ->\n",
        "    case al_truthy(Cond) of\n",
        "        true -> ok;\n",
        "        false -> erlang:error({contract_failed, Kind})\n",
        "    end.\n\n"
      ),
      "al_div"(
        "al_div(A, B) when is_integer(A), is_integer(B), B =/= 0 ->\n",
        "    Q = A div B,\n",
        "    case (A rem B =/= 0) andalso ((A < 0) =/= (B < 0)) of\n",
        "        true -> Q - 1;\n",
        "        false -> Q\n",
        "    end;\n",
        "al_div(A, B) when is_float(A), is_float(B) ->\n",
        "    A / B.\n\n"
      ),
      "al_mod"(
        "al_mod(A, B) when is_integer(A), is_integer(B), B =/= 0 ->\n",
        "    M = A rem B,\n",
        "    case (M =/= 0) andalso ((M < 0) =/= (B < 0)) of\n",
        "        true -> M + B;\n",
        "        false -> M\n",
        "    end.\n\n"
      ),
      "al_wrap"(
        "al_wrap(X) when is_integer(X) ->\n",
        "    ((X + (1 bsl 60)) band ((1 bsl 61) - 1)) - (1 bsl 60).\n\n"
      ),
      "al_equal"("al_equal(A, B) -> A =:= B.\n\n"),
      "al_eq"("al_eq(A, B) -> A =:= B.\n\n"),
      "al_vec"("al_vec(Xs) -> {al_vec, Xs}.\n\n"),
      "al_at"(
        "al_at(nil, _) -> nil;\n",
        "al_at({al_vec, L}, I) ->\n",
        "    Len = length(L),\n",
        "    K = case I < 0 of true -> Len + I; false -> I end,\n",
        "    lists:nth(K + 1, L);\n",
        "al_at(L, I) when is_list(L) ->\n",
        "    Len = length(L),\n",
        "    K = case I < 0 of true -> Len + I; false -> I end,\n",
        "    lists:nth(K + 1, L).\n\n"
      ),
      "al_map_get_or"(
        "al_map_get_or(M, K, D) when is_map(M) ->\n",
        "    case maps:find(K, M) of\n",
        "        {ok, V} -> V;\n",
        "        error -> D\n",
        "    end;\n",
        "al_map_get_or(_, _, _) -> erlang:error(badarg).\n\n"
      ),
      "al_map_fold"(
        "al_map_fold(Fn, Init, M) when is_function(Fn, 3), is_map(M) ->\n",
        "    maps:fold(fun(K, V, Acc) -> Fn(Acc, K, V) end, Init, M);\n",
        "al_map_fold(_, _, _) -> erlang:error(badarg).\n\n"
      ),
      "al_vec_get_or"(
        "al_vec_get_or({al_vec, L}, I, D) when is_integer(I) ->\n",
        "    Len = length(L),\n",
        "    K = case I < 0 of true -> Len + I; false -> I end,\n",
        "    case K >= 0 andalso K < Len of\n",
        "        true -> lists:nth(K + 1, L);\n",
        "        false -> D\n",
        "    end;\n",
        "al_vec_get_or(_, _, _) -> erlang:error(badarg).\n\n"
      ),
      "al_list_head_or"(
        "al_list_head_or(nil, D) -> D;\n",
        "al_list_head_or([], D) -> D;\n",
        "al_list_head_or([H | _], _) -> H;\n",
        "al_list_head_or(_, _) -> erlang:error(badarg).\n\n"
      ),
      "al_try_parse_lisp"(
        "al_try_parse_lisp(S) when is_list(S) -> alien_rt:try_parse_lisp(S);\n",
        "al_try_parse_lisp(_) -> erlang:error(badarg).\n\n"
      ),
      "al_put"(
        "al_put(M, K, V) when is_map(M) -> maps:put(K, V, M);\n",
        "al_put({al_vec, L}, I, V) ->\n",
        "    Len = length(L),\n",
        "    K = case I < 0 of true -> Len + I; false -> I end,\n",
        "    {Prefix, [_ | Suffix]} = lists:split(K, L),\n",
        "    {al_vec, Prefix ++ [V | Suffix]}.\n\n"
      ),
      "al_len"(
        "al_len(nil) -> 0;\n",
        "al_len({al_vec, L}) -> length(L);\n",
        "al_len(M) when is_map(M) -> map_size(M);\n",
        "al_len(L) when is_list(L) -> length(L);\n",
        "al_len(B) when is_binary(B) -> byte_size(B).\n\n"
      ),
      "al_sub"(
        "al_sub({al_vec, L}, I, J) -> {al_vec, lists:sublist(L, I + 1, J - I)};\n",
        "al_sub(L, I, J) when is_list(L) -> lists:sublist(L, I + 1, J - I).\n\n"
      ),
      "al_nth"(
        "al_nth(I, L) when is_list(L), I >= 0 ->\n",
        "    case I < length(L) of\n",
        "        true -> lists:nth(I + 1, L);\n",
        "        false -> nil\n",
        "    end;\n",
        "al_nth(_, _) -> nil.\n\n"
      ),
      "al_cons"("al_cons(H, nil) -> [H];\n", "al_cons(H, T) -> [H | T].\n\n"),
      "al_car"("al_car([H | _]) -> H;\n", "al_car(_) -> nil.\n\n"),
      "al_cdr"("al_cdr([_ | T]) -> T;\n", "al_cdr(_) -> nil.\n\n"),
      "al_str"(
        "al_str(X) when is_integer(X) -> integer_to_list(X);\n",
        "al_str(X) when is_float(X) -> float_to_list(X, [{decimals, 16}, compact]);\n",
        "al_str(X) when is_atom(X) -> atom_to_list(X);\n",
        "al_str(X) when is_list(X) -> X;\n",
        "al_str(X) -> lists:flatten(io_lib:format(\"~p\", [X])).\n\n"
      ),
      "al_int"(
        "al_int(X) when is_integer(X) -> X;\n",
        "al_int(X) when is_float(X) -> trunc(X);\n",
        "al_int(S) when is_list(S) ->\n",
        "    case string:to_integer(string:trim(S, leading)) of\n",
        "        {N, _} when is_integer(N) -> N;\n",
        "        _ -> 0\n",
        "    end.\n\n"
      ),
      "al_f64"(
        "al_f64(X) when is_float(X) -> X;\n",
        "al_f64(X) when is_integer(X) ->\n",
        "    try float(X)\n",
        "    catch\n",
        "        error:badarg -> case X < 0 of true -> al_neg_inf; false -> al_inf end;\n",
        "        error:badarith -> case X < 0 of true -> al_neg_inf; false -> al_inf end\n",
        "    end;\n",
        "al_f64(S) when is_list(S) ->\n",
        "    case string:to_float(S) of\n",
        "        {F, _} when is_float(F) -> F;\n",
        "        _ -> al_f64(al_int(S))\n",
        "    end.\n\n"
      ),
      "al_f64_trunc"(
        "al_f64_trunc(X) when X == 0.0 -> X;\n",
        "al_f64_trunc(X) when X < 0.0 -> math:ceil(X);\n",
        "al_f64_trunc(X) -> math:floor(X).\n\n"
      ),
      "al_sym"("al_sym(S) when is_list(S) -> list_to_atom(S);\n", "al_sym(A) when is_atom(A) -> A.\n\n"),
      "al_vec_sum"(
        "al_vec_sum({al_vec, L}) -> lists:sum(L);\n",
        "al_vec_sum(L) when is_list(L) -> lists:sum(L).\n\n"
      ),
      "al_apply"("al_apply(F, Args) when is_function(F) -> erlang:apply(F, Args).\n\n"),
      "al_future"(
        "al_future(Thunk) ->\n",
        "    Ref = make_ref(),\n",
        "    Parent = self(),\n",
        "    spawn(fun() -> Parent ! {Ref, Thunk()} end),\n",
        "    {al_future, Ref}.\n\n"
      ),
      "al_force"("al_force({al_future, Ref}) ->\n", "    receive {Ref, Val} -> Val end.\n\n"),
      "al_try"(
        "al_try(Thunk) ->\n",
        "    try {al_vec, [ok, Thunk()]}\n",
        "    catch _:Reason -> {al_vec, [err, Reason]}\n",
        "    end.\n\n"
      ),
      "al_while"(
        "al_while(Cond, Body) ->\n",
        "    case Cond() of\n",
        "        true -> Body(), al_while(Cond, Body);\n",
        "        false -> nil\n",
        "    end.\n\n"
      ),
      "al_pairp"("al_pairp([_ | _]) -> true;\n", "al_pairp(_) -> false.\n\n"),
      "al_null"("al_null(nil) -> true;\n", "al_null([]) -> true;\n", "al_null(_) -> false.\n\n"),
      "al_vecp"("al_vecp({al_vec, _}) -> true;\n", "al_vecp(_) -> false.\n\n"),
      "al_futurep"("al_futurep({al_future, _}) -> true;\n", "al_futurep(_) -> false.\n\n")
    ));
  }
}

/** Render the parameter types of a trait method header for an Erlang callback comment. */
export function xarErlTraitPtys(params: unknown, env: unknown, stbl: unknown, tpset: unknown, acc: XarStrlist): string {
  if ((!pairp(params))) {
    return stringJoin(reverse(acc), ", ");
  } else {
    const [_ps, hasTy, ty] = xarSplitTypedItem(head(params));
    return xarErlTraitPtys(tail(params), env, stbl, tpset, cons((al_truthy(hasTy) ? xarErlRenderType(ty, env, stbl, tpset) : "any()"), acc));
  }
}

/** Emit one `-callback` comment per trait method, the Erlang reading of the contract each impl meets. */
export function xarErlTraitCallbacks(ms: unknown, env: unknown, stbl: unknown, kw: unknown, tpset: unknown, acc: XarStrlist): string {
  if ((ms === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const [mraw, params, hasRet, ret] = xarTraitMethodParts(head(ms));
    return xarErlTraitCallbacks(tail(ms), env, stbl, kw, tpset, cons(
      ("% -callback " + xarErlFlatFnName(mraw, xarErlEnvCurmod(env), kw, stbl) + "(" + xarErlTraitPtys(params, env, stbl, tpset, null) + ") -> " + (al_truthy(hasRet) ? xarErlRenderType(ret, env, stbl, tpset) : "any()") + ".\n"),
      acc
    ));
  }
}

/**
 * Render a Wave-T9C trait in Erlang: a commented callback block with supertrait and default notes,
 * since the dispatch itself is resolved before any Erlang code exists.
 */
export function xarErlRenderTrait(f: unknown, env: unknown, stbl: unknown, doc: unknown, annotate: unknown): unknown {
  if (al_truthy(xarT15TraitP(f))) {
    return xarT15ErlRenderTrait(f, env, stbl, doc, annotate);
  } else {
    const [traw, tyvar] = xarTraitHdr(f);
    const kw = xarErlEnvKw(env);
    const cm = xarErlEnvCurmod(env);
    const tkey = xarResolveTraitKeyRaw(traw, cm, xarErlEnvAliases(env), xarErlEnvUnqual(env), stbl);
    const tbase = al_map_get_or(stbl, ("__trait_pascal_" + tkey), xarTraitKeyBase(tkey, stbl));
    const tname = (
      ((!(cm === null)) && (!(al_truthy(xarErlIsSingleModP(cm, stbl)))))
        ? (xarErlModAtom(cm, kw) + "__" + tbase)
        : tbase
    );
    const tpset = (al_equal(tyvar, "") ? null : xarTparamStrsToSet([tyvar], new Map()));
    const stblTp = xarStblWithTpset(stbl, tpset);
    const ann = (al_truthy(annotate) ? xarErlAnnotateLine(f) : "");
    return (doc + ann + "% " + xarSanitizeComment(xarTraitNote(tname), null) + "\n" + xarT18bTraitEffComment(f, "% ") + xarErlTraitSupersNote(f, tname, stbl) + xarErlTraitCallbacks(xarTraitMethods(f), env, stblTp, kw, tpset, null) + xarErlTraitDefaultsNote(f, kw, stbl) + "\n");
  }
}

/** Comment recording a trait's supertraits: every impl of the trait also implements each of them. */
export function xarErlTraitSupersNote(f: unknown, tname: string, stbl: unknown): string {
  const sups = xarMapList(
    xarTraitSuperRaws(f),
    ((r) => {
      return al_map_get_or(stbl, ("__trait_pascal_" + stringDowncase(r)), r);
    })
  );
  if ((sups === null)) {
    return "";
  } else {
    return ("% Supertraits: " + stringJoin(sups, ", ") + " (every " + tname + " impl also implements each).\n");
  }
}

/**
 * Comment marking a trait's default methods as optional callbacks and naming the shared default
 * function an impl that omits one falls back to.
 */
export function xarErlTraitDefaultsNote(f: unknown, kw: unknown, stbl: unknown): string {
  const ds = xarTraitDefaults(f);
  if ((ds === null)) {
    return "";
  } else {
    const [traw, _tv] = xarTraitHdr(f);
    const tlow = stringDowncase(traw);
    const arity = ((d) => {
      return al_str(xarProperListLen(xarStripRestMarker(head(tail(tail(d))), null)));
    });
    const opts = xarMapList(
      ds,
      ((d) => {
        return (xarErlFlatFnName(al_str(head(tail(d))), null, kw, stbl) + "/" + arity(d));
      })
    );
    const dfl = xarMapList(
      ds,
      ((d) => {
        return (xarErlFlatFnName(
          al_str(xarTraitDefaultRef(f, stringDowncase(al_str(head(tail(d)))))),
          null,
          kw,
          stbl
        ) + "/" + arity(d));
      })
    );
    return ("% -optional_callbacks([" + stringJoin(opts, ", ") + "]).\n" + "% Defaults: an impl omitting a method falls back to " + stringJoin(dfl, ", ") + ".\n");
  }
}

/**
 * Append an Erlang first-element guard on `{al_vec, L}` containers so `(vec i64 4)` and
 * `(f64-vec 4)` stay disjoint regardless of impl declaration order.
 */
export function xarErlVecElemGuard(base: string, vn: string, elem: string): string {
  if (al_equal(elem, "f64")) {
    return (base + ", (element(2, " + vn + ") =:= [] orelse is_float(hd(element(2, " + vn + "))))");
  } else if (al_equal(elem, "i64")) {
    return (base + ", (element(2, " + vn + ") =:= [] orelse is_integer(hd(element(2, " + vn + "))))");
  } else if (al_equal(elem, "bool")) {
    return (base + ", (element(2, " + vn + ") =:= [] orelse is_boolean(hd(element(2, " + vn + "))) orelse hd(element(2, " + vn + ")) =:= nil)");
  } else if (al_equal(elem, "str")) {
    return (base + ", (element(2, " + vn + ") =:= [] orelse is_list(hd(element(2, " + vn + "))))");
  } else {
    return base;
  }
}

/**
 * Resolve a concrete impl type head label (`point`, `color`, `m/color`) to its canonical struct or
 * ADT key in `stbl` using Erlang's module scope, aliases, and unqualified imports.
 */
export function xarErlImplResolveTkey(tlab: string, env: unknown, stbl: unknown): unknown {
  if (((stbl === null) || (al_len(tlab) === 0n))) {
    return null;
  } else {
    const n = al_len(tlab);
    const sl = xarLastSlashLoop(tlab, 0n, n, -1n);
    if (((sl > 0n) && (al_wrap((sl + 1n)) < n))) {
      const pfx = stringDowncase(al_sub(tlab, 0n, sl));
      const meml = stringDowncase(al_sub(tlab, al_wrap((sl + 1n)), n));
      const al = ((env === null) ? null : xarErlEnvAliases(env));
      const tm = ((al === null) ? pfx : al_map_get_or(al, pfx, pfx));
      const qk = (tm + "/" + meml);
      if ((stbl.has(("__is_struct_" + qk)) || stbl.has(("__adt_vraws_" + qk)))) {
        return qk;
      } else {
        return null;
      }
    } else {
      const cm = ((env === null) ? null : xarErlEnvCurmod(env));
      const uq = ((env === null) ? null : xarErlEnvUnqual(env));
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

/** Build `element(1, X) =:= <tag>` disjuncts for every variant of an Erlang ADT tuple guard. */
export function xarErlAdtTagChecks(vraws: unknown, vn: string, kw: unknown, acc: unknown): unknown {
  if ((!pairp(vraws))) {
    return reverse(acc);
  } else {
    const tag = xarErlAdtTag(head(vraws), kw);
    return xarErlAdtTagChecks(tail(vraws), vn, kw, cons(("element(1, " + vn + ") =:= " + tag), acc));
  }
}

/** Compute the Erlang record atom for a resolved struct key (`point` or `m/point`). */
export function xarErlStructKeyAtom(tkey: string, kw: unknown, stbl: unknown): string {
  const sl = xarLastSlashLoop(tkey, 0n, al_len(tkey), -1n);
  if (((sl > 0n) &&
    (al_wrap((sl + 1n)) < al_len(tkey)) &&
    al_truthy(xarModHasTypeP(al_sub(tkey, 0n, sl), al_sub(tkey, al_wrap((sl + 1n)), al_len(tkey)), stbl)))) {
    return xarErlFlatFnName(al_sub(tkey, al_wrap((sl + 1n)), al_len(tkey)), al_sub(tkey, 0n, sl), kw, stbl);
  } else {
    return xarErlFlatFnName(tkey, null, kw, stbl);
  }
}

/**
 * Erlang guard testing one impl's concrete type (including primitives, nil-inclusive booleans,
 * non-boolean symbols, structs, ADTs, `{al_vec, L}` vectors, and length-indexed vectors), or `""`
 * when the type has no cheap guard and becomes the catch-all.
 */
export function xarErlTypeGuard(ty: unknown, vn: string, env: unknown, stbl: unknown): string {
  const tlab = xarTyHeadLabel(ty);
  const vlen = xarTySizedLen(ty);
  const elem = xarTyElemHead(ty);
  const kw = ((env === null) ? null : xarErlEnvKw(env));
  const tkey = xarErlImplResolveTkey(tlab, env, stbl);
  const vraws = ((tkey === null) ? null : (stbl.get(("__adt_vraws_" + tkey)) ?? null));
  const isStruct_2 = (al_bool((!(tkey === null))) && al_bool(stbl.has(("__is_struct_" + tkey))));
  if (al_truthy(xarStrEq2(tlab, "i64", "int"))) {
    return ("is_integer(" + vn + ")");
  } else if (al_truthy(xarStrEq2(tlab, "num", "number"))) {
    return ("is_number(" + vn + ")");
  } else if (al_equal(tlab, "f64")) {
    return ("is_float(" + vn + ")");
  } else if (al_equal(tlab, "bool")) {
    return ("(is_boolean(" + vn + ") orelse " + vn + " =:= nil)");
  } else if ((al_equal(tlab, "f64-vec") || al_equal(tlab, "f32-vec"))) {
    const base = ("is_tuple(" + vn + "), tuple_size(" + vn + ") =:= 2, element(1, " + vn + ") =:= al_vec, is_list(element(2, " + vn + "))");
    const lchk = ((vlen >= 0n) ? (", length(element(2, " + vn + ")) =:= " + al_str(vlen)) : "");
    return xarErlVecElemGuard((base + lchk), vn, "f64");
  } else if ((al_equal(tlab, "i64-vec") || al_equal(tlab, "i32-vec") || al_equal(tlab, "u8-vec"))) {
    const base = ("is_tuple(" + vn + "), tuple_size(" + vn + ") =:= 2, element(1, " + vn + ") =:= al_vec, is_list(element(2, " + vn + "))");
    const lchk = ((vlen >= 0n) ? (", length(element(2, " + vn + ")) =:= " + al_str(vlen)) : "");
    return xarErlVecElemGuard((base + lchk), vn, "i64");
  } else if ((al_equal(tlab, "vec") || al_equal(tlab, "pvec"))) {
    const base = ("is_tuple(" + vn + "), tuple_size(" + vn + ") =:= 2, element(1, " + vn + ") =:= al_vec, is_list(element(2, " + vn + "))");
    const lchk = ((vlen >= 0n) ? (", length(element(2, " + vn + ")) =:= " + al_str(vlen)) : "");
    return xarErlVecElemGuard((base + lchk), vn, elem);
  } else if ((al_equal(tlab, "str") || al_equal(tlab, "list"))) {
    return ("is_list(" + vn + ")");
  } else if (al_equal(tlab, "sym")) {
    return ("is_atom(" + vn + ") andalso not is_boolean(" + vn + ") andalso " + vn + " =/= nil");
  } else if (al_equal(tlab, "map")) {
    return ("is_map(" + vn + ")");
  } else if (al_truthy(isStruct_2)) {
    const rname = xarErlStructKeyAtom(tkey, kw, stbl);
    return ("is_tuple(" + vn + "), tuple_size(" + vn + ") >= 1, element(1, " + vn + ") =:= " + rname);
  } else if ((!(vraws === null))) {
    const chks = xarErlAdtTagChecks(vraws, vn, kw, null);
    if ((chks === null)) {
      return "";
    } else if ((tail(chks) === null)) {
      return ("is_tuple(" + vn + "), tuple_size(" + vn + ") >= 1, " + head(chks));
    } else {
      return ("is_tuple(" + vn + "), tuple_size(" + vn + ") >= 1, (" + stringJoin(chks, " orelse ") + ")");
    }
  } else {
    return "";
  }
}

/**
 * Split Erlang impl records into those with a guard and those without, resolving each impl's target
 * type in its own module scope so the unguarded catch-all lands last.
 */
export function xarErlSplitGuarded(recs: unknown, vn: string, env: unknown, stbl: unknown, accG: unknown, accU: unknown): unknown {
  if ((recs === null)) {
    return [reverse(accG), reverse(accU)];
  } else {
    const rec = head(recs);
    const ienv = xarErlEnvWithMod(env, xarImplRecMod(rec), xarImplRecAl(rec), xarImplRecUq(rec));
    const [_tr, ty] = xarImplHdr(xarImplRecForm(rec));
    if ((al_len(xarErlTypeGuard(ty, vn, ienv, stbl)) === 0n)) {
      return xarErlSplitGuarded(tail(recs), vn, env, stbl, accG, cons(rec, accU));
    } else {
      return xarErlSplitGuarded(tail(recs), vn, env, stbl, cons(rec, accG), accU);
    }
  }
}

/**
 * Order Erlang dispatch impl records: every guarded clause first (a `num` impl after the `int`/`i64`/`f64`
 * impls it subsumes), then the single catch-all clause.
 */
export function xarErlOrderImpls(recs: unknown, vn: string, env: unknown, stbl: unknown): unknown {
  const [g, u] = xarErlSplitGuarded(recs, vn, env, stbl, null, null);
  const g2 = xarNumImplsLast(
    g,
    ((r) => {
      const [_tr, ty] = xarImplHdr(xarImplRecForm(r));
      return xarTyHeadLabel(ty);
    })
  );
  if ((u === null)) {
    return g2;
  } else {
    return xarAppendFast(g2, [head(u)]);
  }
}

/** Erlang variable names of a parameter list, the arguments a dispatch clause threads through. */
export function xarErlParamVars(params: unknown, acc: XarStrlist): XarStrlist {
  if ((!pairp(params))) {
    return reverse(acc);
  } else {
    const [psym, _ht, _ty] = xarSplitTypedItem(head(params));
    return xarErlParamVars(tail(params), cons(xarErlVarBase(al_str(psym)), acc));
  }
}

/**
 * Emit the guarded clauses of an Erlang trait-method dispatcher, resolving each impl record's guard
 * and helper function in that impl's own module scope.
 */
export function xarErlDispatchClauses(nm: string, tkey: string, mlow: string, recs: unknown, vars: XarStrlist, vn: string, env: unknown, kw: unknown, stbl: unknown, acc: XarStrlist): string {
  if ((recs === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const rec = head(recs);
    const f = xarImplRecForm(rec);
    const imod = xarImplRecMod(rec);
    const ienv = xarErlEnvWithMod(env, imod, xarImplRecAl(rec), xarImplRecUq(rec));
    const [_traw, ty] = xarImplHdr(f);
    const last = al_bool((tail(recs) === null));
    const g = (al_truthy(last) ? "" : xarErlTypeGuard(ty, vn, ienv, stbl));
    const call = (xarErlFlatFnName((xarImplBaseRawIn(tkey, imod, ty) + "-" + mlow), imod, kw, stbl) + "(" + stringJoin(vars, ", ") + ")");
    const head_2 = (nm + "(" + stringJoin(vars, ", ") + ")" + ((al_len(g) === 0n) ? "" : (" when " + g)) + " ->\n    " + call + (al_truthy(last) ? ".\n\n" : ";\n"));
    return xarErlDispatchClauses(nm, tkey, mlow, tail(recs), vars, vn, env, kw, stbl, cons(head_2, acc));
  }
}

/** Render the Erlang dispatchers of a trait's multi-impl methods under the trait's declaring module. */
export function xarErlTraitDispatchers(mlows: unknown, tkey: string, recs: unknown, env: unknown, stbl: unknown, acc: XarStrlist): string {
  if ((mlows === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const mlow = head(mlows);
    const tmod = xarTraitKeyMod(tkey, stbl);
    const kw = xarErlEnvKw(env);
    const defs = xarFilter(
      recs,
      ((r) => {
        return xarImplHasMemberP(xarImplRecForm(r), mlow);
      })
    );
    return xarErlTraitDispatchers(tail(mlows), tkey, recs, env, stbl, (
      ((defs === null) ||
        (tail(defs) === null) ||
        (!(al_truthy(xarTraitOwnsMethodP(tkey, mlow, stbl)))))
        ? acc
        : (() => {
          const d = head(xarFilter(
            xarImplMembers(xarImplRecForm(head(defs))),
            ((m) => {
              return al_equal(stringDowncase(xarImplMemberName(m)), mlow);
            })
          ));
          const [params, _hr, _rt] = xarDefSigParts(d);
          const vars = xarErlParamVars(params, null);
          const didx = xarTraitDispatchIdx(mlow, xarTraitFormOf(tkey, stbl));
          const vn = (((didx < 0n) || (didx >= xarProperListLen(vars))) ? "" : nth(didx, vars));
          const ordered = (al_equal(vn, "") ? [head(defs)] : xarErlOrderImpls(defs, vn, env, stbl));
          return cons(
            ("% " + xarSanitizeComment(
              ("Alien resolves trait method " + mlow + " statically; this view dispatches on the implementing argument."),
              null
            ) + "\n" + xarErlDispatchClauses(xarErlFlatFnName(mlow, tmod, kw, stbl), tkey, mlow, ordered, vars, (al_equal(vn, "") ? ((vars === null) ? "X" : head(vars)) : vn), env, kw, stbl, null)),
            acc
          );
        })()
    ));
  }
}

/** Render every definition one impl expands to with the ordinary Erlang function renderer. */
export function xarErlRenderImplDefs(ds: unknown, env: unknown, stbl: unknown, annotate: unknown, acc: XarStrlist): string {
  if ((ds === null)) {
    return bytesConcat(reverse(acc));
  } else {
    return xarErlRenderImplDefs(tail(ds), env, stbl, annotate, cons(
      xarErlRenderDefun(head(ds), null, null, env, stbl, "", (al_truthy(annotate) ? al_bool((!(al_truthy(xarErlStubDefP(head(ds), stbl))))) : null)),
      acc
    ));
  }
}

/**
 * True when an expanded impl member is a synthesized default stub (named after one of its impl's
 * inherited defaults), which `--annotate` must not present as user source.
 */
export function xarErlStubDefP(d: unknown, stbl: unknown): boolean {
  const nm = stringDowncase(xarImplMemberName(d));
  return al_map_get_or(((stbl === null) ? new Map() : stbl), ("__stub_def_" + nm), null);
}

/**
 * Render a Wave-T9C impl in Erlang: the per-impl functions in their own module plus, at the trait's
 * last impl, the monomorphic forwarders under the trait's declaring module.
 */
export function xarErlRenderImpl(f: unknown, env: unknown, stbl: unknown, doc: unknown, annotate: unknown): unknown {
  if (al_truthy(xarT15ImplP(f, env, stbl))) {
    const cm = xarErlEnvCurmod(env);
    const tkey = xarResolveTraitKeyRaw(
      al_str(xarT15ImplTrait(f)),
      cm,
      xarErlEnvAliases(env),
      xarErlEnvUnqual(env),
      stbl
    );
    const recs = xarTraitImplRecs(tkey, stbl);
    const ddisp = (
      al_truthy(xarImplIsLastRecP(f, cm, recs))
        ? xarT18bErlDynDispatchers(tkey, recs, env, stbl)
        : ""
    );
    return (xarT15ErlRenderImpl(f, env, stbl, doc, annotate) + ddisp);
  } else {
    const [traw, ty] = xarImplHdr(f);
    const cm = xarErlEnvCurmod(env);
    const kw = xarErlEnvKw(env);
    const tkey = xarResolveTraitKeyRaw(traw, cm, xarErlEnvAliases(env), xarErlEnvUnqual(env), stbl);
    const tmod = xarTraitKeyMod(tkey, stbl);
    const tbase = al_map_get_or(stbl, ("__trait_pascal_" + tkey), xarTraitKeyBase(tkey, stbl));
    const tname = (
      ((!(tmod === null)) && (!(al_truthy(xarErlIsSingleModP(tmod, stbl)))))
        ? (xarErlModAtom(tmod, kw) + "__" + tbase)
        : tbase
    );
    const recs = xarTraitImplRecs(tkey, stbl);
    const impls = xarTraitImpls(tkey, stbl);
    const isLast = xarImplIsLastRecP(f, cm, recs);
    const ann = (al_truthy(annotate) ? xarErlAnnotateLine(f) : "");
    const mems = xarImplRenamedMembersIn(f, tkey, cm);
    const fwds = (al_truthy(isLast) ? xarTraitForwarderDefs(tkey, stbl) : null);
    const fwdEnv = xarErlEnvWithMod(env, tmod, xarErlEnvAliases(env), xarErlEnvUnqual(env));
    const disp = (
      al_truthy(isLast)
        ? xarErlTraitDispatchers(xarTraitMethodLows(xarTraitFormOf(tkey, stbl), impls), tkey, recs, env, stbl, null)
        : ""
    );
    const ddisp = (al_truthy(isLast) ? xarT18bErlDynDispatchers(tkey, recs, env, stbl) : "");
    return (doc + ann + "% " + xarSanitizeComment(("Alien impl (" + tname + " " + xarTyExprLabel(ty) + ")"), null) + "\n" + xarErlRenderImplDefs(mems, env, stbl, annotate, null) + xarErlRenderImplDefs(fwds, fwdEnv, stbl, annotate, null) + disp + ddisp);
  }
}

/**
 * Full Erlang rendering pipeline combining the Wave-T11 preparation, prescan, injective mangling,
 * single-module naming, records, functions, `al_toplevel/0`, and selective (and checked `num`) helpers.
 */
export function xarRenderErlProgramDocs(forms0: unknown, annotate: unknown, cases: unknown, docs: unknown): unknown {
  const r = (() => {
    const [forms, info] = xarT11Prepare(forms0, "erl");
    const stats = xarPrescanWithCases(forms, cases);
    const df = al_at(stats, 0n);
    const st = al_at(stats, 1n);
    const ef = al_at(stats, 2n);
    const kw = xarErlBuildMangle(forms, al_at(stats, 7n));
    const smod = xarErlSingleMod(forms);
    const stbl0 = mapPut(al_at(stats, 7n), "__kw_erl", kw);
    const stbl = ((smod === null) ? stbl0 : mapPut(stbl0, "__erl_single_mod", smod));
    const modName = ((smod === null) ? "alien_mod" : xarErlModAtom(smod, kw));
    const eff = xarFormatEffects(stats);
    const banner = ("% [Alien pure view (erlang) | " + al_str(df) + " fns, " + al_str(st) + " structs | " + al_str(ef) + " effectful]\n" + ((eff === null) ? "" : ("% effects: " + eff + "\n")));
    const [funs, vars, exps] = xarErlCollectFunsLoop(
    forms,
    null,
    xarModCtxEmpty(null),
    kw,
    stbl,
    new Map(),
    new Map(),
    null,
    new Map()
  );
    const env0 = xarErlEnvMake(new Map(), new Map(), kw, null, new Map(), new Map(), funs, vars);
    const [taEntries, taSeen] = xarErlCollectTypeAliasesLoop(forms, env0, stbl, "t:", 0n, xarErlBuiltinTypeSet(), new Map(), null);
    const safeKeys = xarErlComputeSafeTypes(taEntries, stbl, taSeen);
    const [safePos, expTypes] = xarErlFinalizeSafeTypes(taEntries, safeKeys, new Map(), null);
    const stbl2 = mapPut(stbl, "__erl_safe_pos", safePos);
    const [recAcc, typeAcc, fnAcc, topAcc] = xarErlRenderFormsLoop(forms, env0, stbl2, docs, "t:", "t:", 0n, annotate, null, null, null, null);
    const topExprs = reverse(topAcc);
    const topFn = (
      (topExprs === null)
        ? ""
        : (() => {
          const [tb, _u] = xarErlRenderBody(topExprs, env0, stbl2, true, 1n);
          return ("al_toplevel() ->\n    " + tb + ".\n\n");
        })()
    );
    const expsAll = ((topExprs === null) ? exps : xarAppendFast(exps, ["al_toplevel/0"]));
    const expTypeLine = ((expTypes === null) ? "" : ("-export_type([" + stringJoin(expTypes, ", ") + "]).\n"));
    const modHdr = ("-module(" + modName + ").\n" + ((expsAll === null) ? "-export([]).\n" : ("-export([" + stringJoin(expsAll, ", ") + "]).\n")) + expTypeLine + "\n");
    const recStr = bytesConcat(reverse(recAcc));
    const typeStr = bytesConcat(reverse(typeAcc));
    const fnStr = (bytesConcat(reverse(fnAcc)) + topFn);
    const helperStr = (xarErlRenderHelpers(fnStr) + xarT11ErlNumHelpers(info) + xarT21ErlPrelude(fnStr));
    const out = xarGoFixUtf8((banner + modHdr + recStr + typeStr + fnStr + helperStr));
    return [out, df, st, ef, xarCountLines(out)];
  })();
  return [al_at(r, 0n), al_at(r, 1n), al_at(r, 2n), al_at(r, 3n), al_at(r, 4n)];
}

/** Render parsed Alien forms to Erlang without raw-source docblocks. */
export function xarRenderErlProgram(forms: unknown, annotate: unknown, cases: unknown): unknown {
  return xarRenderErlProgramDocs(forms, annotate, cases, new Map());
}

