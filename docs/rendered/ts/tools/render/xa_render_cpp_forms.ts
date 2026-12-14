// [Alien pure view (ts) | 113 fns, 0 structs | 0 effectful]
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
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Compile a `(vec ...)` match pattern into a C++20 `al_is_vec` + length check conjoined with element predicates. */
export function xarCppPatVec(pats: unknown, idx: unknown, n: unknown, scrut: unknown, env: unknown, stbl: unknown, acc: unknown): unknown {
  if ((!pairp(pats))) {
    const hdr = ("al_is_vec(" + scrut + ") && (al_len(" + scrut + ") == " + xarCppIntLit(n) + ")");
    return ("(" + stringJoin(cons(hdr, reverse(acc)), " && ") + ")");
  } else {
    return xarCppPatVec(tail(pats), al_wrap((idx + 1n)), n, scrut, env, stbl, cons(xarCppPatCond(head(pats), ("al_at_c<" + al_str(idx) + ">(" + scrut + ")"), env, stbl), acc));
  }
}

/** Check whether a C++20 scrutinee variable has a known static `std::variant` ADT type owning variant `hn`. */
export function xarCppScrutIsVariantP(scrut: unknown, hn: unknown, env: unknown, stbl: unknown): unknown {
  if ((stbl === null)) {
    return null;
  } else {
    const [ak, _bk, _m, _tm] = xarResolveAdtVar(hn, env, stbl);
    const adtTname = ((ak === null) ? null : (stbl.get(("__cpp_vowner_" + ak)) ?? null));
    const lt = (stbl.get(("__cpp_ltype_" + scrut)) ?? null);
    return (
      stringp(adtTname)
        ? (
          stringp(lt)
            ? ((!(stbl.has(("__cpp_single_" + ak)))) ? xarCppTypeMatchesP(lt, adtTname) : null)
            : null
        )
        : null
    );
  }
}

/** Format a C++20 field access over a pointer `v->field` or value `v.field`. */
export function xarCppFieldAccess(base: unknown, isPtr: unknown, rawField: unknown, kw: unknown): unknown {
  return (base + (al_truthy(isPtr) ? "->" : ".") + xarCppSanitizeIdent(rawField, kw));
}

/** Test whether field `raw-field` on struct/variant `hn` was boxed in `AlBox<T>` during prescan. */
export function xarCppPatFieldBoxedP(hn: unknown, rawField: unknown, env: unknown, stbl: unknown): unknown {
  if (((stbl === null) || (hn === null))) {
    return null;
  } else {
    const bx = (stbl.get("__cpp_acc_boxed") ?? null);
    if ((bx === null)) {
      return null;
    } else {
      const flow = stringDowncase(rawField);
      const cm = xarEnvCurmod(env);
      const [tmod, mem] = xarResolveModSym(hn, true, env, stbl);
      const base = (
        (!(tmod === null))
          ? (tmod + "/" + stringDowncase(mem) + "-" + flow)
          : (stringDowncase(hn) + "-" + flow)
      );
      const cmKey = (((!(tmod === null)) || (cm === null)) ? null : (cm + "/" + base));
      return (al_bool(bx.has(base)) || (al_bool((!(cmKey === null))) && al_bool(bx.has(cmKey))));
    }
  }
}

/** Compile struct/ADT pattern sub-patterns into C++20 field predicates over a bound pointer or direct struct. */
export function xarCppPatStructFieldsDirect(fields: unknown, args: unknown, base: unknown, isPtr: unknown, env: unknown, stbl: unknown, acc: unknown): unknown {
  if (((!pairp(fields)) || (!pairp(args)))) {
    return reverse(acc);
  } else {
    const facc = xarCppFieldAccess(base, isPtr, al_str(head(fields)), xarCppStblKw(stbl));
    const sub = xarCppPatCond(head(args), facc, env, stbl);
    return xarCppPatStructFieldsDirect(tail(fields), tail(args), base, isPtr, env, stbl, (al_equal(sub, "true") ? acc : cons(sub, acc)));
  }
}

/** Compile a nested struct/ADT variant pattern into a C++20 `al_get_if<T>` predicate conjoined with field predicates. */
export function xarCppPatStruct(hn: unknown, fields: unknown, args: unknown, scrut: unknown, env: unknown, stbl: unknown): unknown {
  const kw = xarCppStblKw(stbl);
  const sname = xarCppPatStructName(hn, scrut, env, stbl, kw);
  const isSingle = xarCppSingleAdtP(hn, env, stbl);
  const direct = (al_truthy(isSingle) ? xarCppScrutIsStructP(scrut, sname, stbl) : null);
  const useStd = xarCppScrutIsVariantP(scrut, hn, env, stbl);
  const getExpr = (
    al_truthy(useStd)
      ? ("std::get_if<" + sname + ">(&" + scrut + ")")
      : ("al_get_if<" + sname + ">(" + scrut + ")")
  );
  const hdr = (al_truthy(direct) ? "true" : ("(" + getExpr + " != nullptr)"));
  const base = (al_truthy(direct) ? scrut : ("(*" + getExpr + ")"));
  const subs = xarCppPatStructFieldsDirect(fields, args, base, null, env, stbl, null);
  if ((subs === null)) {
    return hdr;
  } else if (al_truthy(direct)) {
    if ((tail(subs) === null)) {
      return head(subs);
    } else {
      return ("(" + stringJoin(subs, " && ") + ")");
    }
  } else {
    return ("(" + stringJoin(cons(hdr, subs), " && ") + ")");
  }
}

/** Compile a quoted literal pattern into a C++20 equality test. */
export function xarCppPatQuoteEq(q: unknown, scrut: unknown): unknown {
  if ((q === null)) {
    return ("al_is_null(" + scrut + ")");
  } else if (al_eq(q, true)) {
    return ("al_eq(" + scrut + ", true)");
  } else if ((numberp(q) || al_truthy(xarFiniteF64P(q)) || stringp(q) || symbolp(q))) {
    return ("al_eq(" + scrut + ", " + xarCppRenderQuote(q) + ")");
  } else {
    return ("al_equal(" + scrut + ", " + xarCppRenderQuote(q) + ")");
  }
}

/** Compile a single Alien `match` pattern into a C++20 boolean predicate expression over `scrut`, using `al_eq` for literal arms. */
export function xarCppPatCond(pat: unknown, scrut: unknown, env: unknown, stbl: unknown): unknown {
  const nullFn = (
    ((!(stbl === null)) && al_truthy((stbl.get(("__cpp_is_list_" + scrut)) ?? null)))
      ? "al_list_empty("
      : "al_is_null("
  );
  if ((pat === null)) {
    return (nullFn + scrut + ")");
  } else if (al_eq(pat, true)) {
    return ("al_eq(" + scrut + ", true)");
  } else if (numberp(pat)) {
    return ("al_eq(" + scrut + ", " + xarCppIntLit(pat) + ")");
  } else if (f64p(pat)) {
    if (al_truthy(xarFiniteF64P(pat))) {
      return ("al_eq(" + scrut + ", " + xarCppF64Lit(pat) + ")");
    } else {
      return ("al_equal(" + scrut + ", " + xarCppF64Lit(pat) + ")");
    }
  } else if (stringp(pat)) {
    return ("al_equal(" + scrut + ", " + xarCppEscapeStr(pat) + ")");
  } else if (symbolp(pat)) {
    const nm = al_str(pat);
    if (al_equal(nm, "nil")) {
      return (nullFn + scrut + ")");
    } else if (al_equal(nm, "t")) {
      return ("al_eq(" + scrut + ", true)");
    } else if (al_truthy(xarCppKeywordSymP(nm))) {
      return ("al_eq(" + scrut + ", al_sym(" + xarCppEscapeStr(nm) + "))");
    } else if (al_truthy(xarAdtZeroFieldInP(pat, env, stbl))) {
      return xarCppPatStruct(nm, null, null, scrut, env, stbl);
    } else {
      return "true";
    }
  } else if ((!pairp(pat))) {
    return "true";
  } else if ((symbolp(head(pat)) && al_eq(head(pat), sym("quote")))) {
    if ((head(tail(pat)) === null)) {
      return (nullFn + scrut + ")");
    } else {
      return xarCppPatQuoteEq(head(tail(pat)), scrut);
    }
  } else if ((symbolp(head(pat)) && al_eq(head(pat), sym("__xa_vec_lit")))) {
    return ("al_equal(" + scrut + ", " + xarCppRenderQuote(pat) + ")");
  } else if (symbolp(head(pat))) {
    const hn = al_str(head(pat));
    const args = tail(pat);
    if (al_equal(hn, "or")) {
      return xarCppPatOr(args, scrut, env, stbl, null);
    } else if (al_equal(hn, "cons")) {
      if ((xarProperListLen(args) === 2n)) {
        return ("(al_is_pair(" + scrut + ") && " + xarCppPatCond(head(args), ("al_head(" + scrut + ")"), env, stbl) + " && " + xarCppPatCond(head(tail(args)), ("al_tail(" + scrut + ")"), env, stbl) + ")");
      } else {
        return "false";
      }
    } else if (al_equal(hn, "list")) {
      return xarCppPatList(args, scrut, env, stbl);
    } else if (al_equal(hn, "vec")) {
      return xarCppPatVec(args, 0n, xarProperListLen(args), scrut, env, stbl, null);
    } else if (al_truthy(xarStblHasInP(hn, env, stbl))) {
      return xarCppPatStruct(hn, xarStblGetFieldsIn(hn, env, stbl), args, scrut, env, stbl);
    } else {
      return "false";
    }
  } else {
    return "false";
  }
}

/** Collect pattern variable bindings from a `(vec ...)` pattern using indexed `al_at_c<idx>(scrut)` accessors. */
export function xarCppPatCollectVecBinds(pats: unknown, idx: unknown, access: unknown, env: unknown, stbl: unknown, acc: unknown): unknown {
  if ((!pairp(pats))) {
    return acc;
  } else {
    return xarCppPatCollectVecBinds(tail(pats), al_wrap((idx + 1n)), access, env, stbl, xarCppPatCollectBinds(head(pats), ("al_at_c<" + al_str(idx) + ">(" + access + ")"), env, stbl, acc));
  }
}

/** Collect pattern variable bindings from struct/ADT fields over a bound pointer (`v->f`) or value (`v.f`), marking boxed fields. */
export function xarCppPatCollectStructBindsDirect(hn: unknown, fields: unknown, args: unknown, base: unknown, isPtr: unknown, env: unknown, stbl: unknown, acc: unknown): unknown {
  if (((!pairp(fields)) || (!pairp(args)))) {
    return acc;
  } else {
    const fraw = al_str(head(fields));
    const facc = xarCppFieldAccess(base, isPtr, fraw, xarCppStblKw(stbl));
    const p = head(args);
    const acc2 = (
      (symbolp(p) &&
        (!(al_equal(al_str(p), "_"))) &&
        (!(al_equal(al_str(p), "nil"))) &&
        (!(al_equal(al_str(p), "t"))) &&
        (!al_truthy(xarCppKeywordSymP(al_str(p)))) &&
        (!(al_truthy(xarAdtZeroFieldInP(p, env, stbl)))))
        ? cons([p, facc, xarCppPatFieldBoxedP(hn, fraw, env, stbl)], acc)
        : xarCppPatCollectBinds(p, facc, env, stbl, acc)
    );
    return xarCppPatCollectStructBindsDirect(hn, tail(fields), tail(args), base, isPtr, env, stbl, acc2);
  }
}

/** Walk a `match` pattern and accumulate `#(var access-expr is-boxed)` triples for every non-wildcard pattern variable. */
export function xarCppPatCollectBinds(pat: unknown, access: unknown, env: unknown, stbl: unknown, acc: unknown): unknown {
  if (((pat === null) || al_eq(pat, true) || numberp(pat) || f64p(pat) || stringp(pat))) {
    return acc;
  } else if (symbolp(pat)) {
    const nm = al_str(pat);
    if ((al_equal(nm, "_") ||
      al_equal(nm, "nil") ||
      al_equal(nm, "t") ||
      al_truthy(xarCppKeywordSymP(nm)) ||
      al_truthy(xarAdtZeroFieldInP(pat, env, stbl)))) {
      return acc;
    } else {
      return cons([pat, access, null], acc);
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
      return xarCppPatCollectBinds(head(tail(args)), ("al_tail(" + access + ")"), env, stbl, xarCppPatCollectBinds(head(args), ("al_head(" + access + ")"), env, stbl, acc));
    } else if (al_equal(hn, "list")) {
      return xarCppPatCollectListBinds(args, access, env, stbl, acc);
    } else if (al_equal(hn, "vec")) {
      return xarCppPatCollectVecBinds(args, 0n, access, env, stbl, acc);
    } else if (al_truthy(xarStblHasInP(hn, env, stbl))) {
      const sname = xarCppPatStructName(hn, access, env, stbl, xarCppStblKw(stbl));
      const isSingle = xarCppSingleAdtP(hn, env, stbl);
      const direct = (al_truthy(isSingle) ? xarCppScrutIsStructP(access, sname, stbl) : null);
      const useStd = xarCppScrutIsVariantP(access, hn, env, stbl);
      const base = (al_truthy(direct) ? access : (al_truthy(useStd) ? ("(*std::get_if<" + sname + ">(&" + access + "))") : ("(*al_get_if<" + sname + ">(" + access + "))")));
      return xarCppPatCollectStructBindsDirect(hn, xarStblGetFieldsIn(hn, env, stbl), args, base, null, env, stbl, acc);
    } else {
      return acc;
    }
  } else {
    return acc;
  }
}

/** Test whether raw symbol name starts with `_` (intentional unused binder convention) so C++20 emits `[[maybe_unused]]`. */
export function xarCppUnderPrefixedP(sym_2: unknown): unknown {
  return (
    symbolp(sym_2)
      ? (() => {
        const s = al_str(sym_2);
        return (al_bool((al_len(s) > 1n)) && al_bool((al_at(s, 0n) === 95n)));
      })()
      : null
  );
}

/** Emit pattern variable bindings for a C++20 `match` arm, unwrapping `AlBox<std::variant<...>>` via `al_unbox` and respecting `setq` mutability and `[[maybe_unused]]`. */
export function xarCppEmitPatBinds(bnds: unknown, lvl: unknown, env: unknown, stbl: unknown, bodyRefs: unknown, acc: unknown): unknown {
  if ((bnds === null)) {
    return [env, stbl, bytesConcat(reverse(acc))];
  } else {
    const b = head(bnds);
    const sym_2 = al_at(b, 0n);
    const rhs0 = al_at(b, 1n);
    const isBox = al_at(b, 2n);
    const rhs = (al_truthy(isBox) ? ("al_unbox(" + rhs0 + ")") : rhs0);
    const pad = xarCppIndent(lvl);
    const isMut = xarCppSymMutInP(sym_2, stbl);
    const isUnused = al_or(
      xarCppUnderPrefixedP(sym_2),
      () => (al_bool((!(bodyRefs === null))) && (symbolp(sym_2) && al_bool((!bodyRefs.has(al_str(sym_2))))))
    );
    const muPfx = (al_truthy(isUnused) ? "[[maybe_unused]] " : "");
    const cPfx = (al_truthy(isMut) ? "" : "const ");
    const [nm, env2] = xarCppEnvAlloc(sym_2, env);
    const stbl2 = (
      (al_truthy(isBox) && (!(stbl === null)))
        ? mapPut(stbl, ("__cpp_ltype_" + nm), "AlBox<>")
        : stbl
    );
    return xarCppEmitPatBinds(tail(bnds), lvl, env2, stbl2, bodyRefs, cons((pad + muPfx + cPfx + "auto " + nm + " = " + rhs + ";\n"), acc));
  }
}

/** Inspect whether a top-level `match` pattern is a direct struct or ADT variant pattern for `std::get_if`/`al_get_if`. */
export function xarCppMatchStructPatInfo(pat: unknown, scrut: unknown, env: unknown, stbl: unknown): unknown {
  const kw = xarCppStblKw(stbl);
  if ((symbolp(pat) && al_truthy(xarAdtZeroFieldInP(pat, env, stbl)))) {
    const hn = al_str(pat);
    const sname = xarCppPatStructName(hn, scrut, env, stbl, kw);
    const isSingle = xarCppSingleAdtP(hn, env, stbl);
    const direct = (al_truthy(isSingle) ? xarCppScrutIsStructP(scrut, sname, stbl) : null);
    const useStd = xarCppScrutIsVariantP(scrut, hn, env, stbl);
    return [true, hn, sname, null, null, direct, useStd];
  } else if ((pairp(pat) && symbolp(head(pat)) && al_truthy(xarStblHasInP(al_str(head(pat)), env, stbl)))) {
    const hn = al_str(head(pat));
    const sname = xarCppPatStructName(hn, scrut, env, stbl, kw);
    const fields = xarStblGetFieldsIn(hn, env, stbl);
    const isSingle = xarCppSingleAdtP(hn, env, stbl);
    const direct = (al_truthy(isSingle) ? xarCppScrutIsStructP(scrut, sname, stbl) : null);
    const useStd = xarCppScrutIsVariantP(scrut, hn, env, stbl);
    return [true, hn, sname, fields, tail(pat), direct, useStd];
  } else {
    return [null, null, null, null, null, null, null];
  }
}

/** Non-truncating whitespace flattener for inline C++20 guard lambdas that preserves spaces inside string literals. */
export function xarCppFlattenWsLoop(s: unknown, i: unknown, n: unknown, seg: unknown, inStr: unknown, esc: unknown, inWs: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    const acc2 = (((!al_truthy(inWs)) && (i > seg)) ? cons(al_sub(s, seg, i), acc) : acc);
    const acc3 = ((pairp(acc2) && al_equal(head(acc2), " ")) ? tail(acc2) : acc2);
    return bytesConcat(reverse(acc3));
  } else {
    const cc = al_at(s, i);
    if (al_truthy(inStr)) {
      if (al_truthy(esc)) {
        return xarCppFlattenWsLoop(s, al_wrap((i + 1n)), n, seg, true, null, null, acc);
      } else if ((cc === 92n)) {
        return xarCppFlattenWsLoop(s, al_wrap((i + 1n)), n, seg, true, true, null, acc);
      } else if ((cc === 34n)) {
        return xarCppFlattenWsLoop(s, al_wrap((i + 1n)), n, seg, null, null, null, acc);
      } else {
        return xarCppFlattenWsLoop(s, al_wrap((i + 1n)), n, seg, true, null, null, acc);
      }
    } else if ((cc === 34n)) {
      return xarCppFlattenWsLoop(s, al_wrap((i + 1n)), n, seg, true, null, null, acc);
    } else if (((cc === 10n) || (cc === 13n))) {
      const acc2 = (((!al_truthy(inWs)) && (i > seg)) ? cons(al_sub(s, seg, i), acc) : acc);
      const acc3 = ((al_truthy(inWs) || (acc2 === null)) ? acc2 : cons(" ", acc2));
      return xarCppFlattenWsLoop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), null, null, true, acc3);
    } else if ((al_truthy(inWs) && ((cc === 32n) || (cc === 9n)))) {
      return xarCppFlattenWsLoop(s, al_wrap((i + 1n)), n, al_wrap((i + 1n)), null, null, true, acc);
    } else {
      return xarCppFlattenWsLoop(s, al_wrap((i + 1n)), n, (al_truthy(inWs) ? i : seg), null, null, null, acc);
    }
  }
}

/** Flatten multi-line C++20 statements onto a single line without any length truncation. */
export function xarCppFlattenWs(s: unknown): unknown {
  return xarCppFlattenWsLoop(s, 0n, al_len(s), 0n, null, null, true, null);
}

/** Render a `:when` guard expression with pattern bindings available inside a non-truncating C++20 IIFE predicate. */
export function xarCppRenderGuardWithBinds(guard: unknown, bnds: unknown, env: unknown, stbl: unknown): unknown {
  if ((bnds === null)) {
    return xarCppRenderCond(guard, env, stbl);
  } else {
    const grefs = xarCppCollectFormRefs(guard, new Map());
    const cap = xarCppCapRef(stbl);
    const stblIn = xarCppStblInFn(stbl);
    const [env2, stbl2, bndS] = xarCppEmitPatBinds(bnds, 0n, env, stblIn, grefs, null);
    const gstr = xarCppRenderCond(guard, env2, stbl2);
    return (cap + "() -> bool { " + xarCppFlattenWs(bndS) + " return " + gstr + "; }()");
  }
}

/** Emit a C++20 fallback statement when a `match`, `cond`, or `if` block ends without matching in return mode. */
export function xarCppEmitNilFallback(mode: unknown, lvl: unknown, env: unknown, stbl: unknown, _multiRet: unknown): unknown {
  const pad = xarCppIndent(lvl);
  const rty0 = ((stbl === null) ? null : (stbl.get("__cpp_cur_ret_ty") ?? null));
  const rty = xarCppResolveAlias(rty0, env, stbl);
  if (al_equal(mode, "void")) {
    return "";
  } else if ((stringp(rty) && al_truthy(stringEqAt(rty, 0n, "std::optional<")))) {
    return (pad + "return std::nullopt;\n");
  } else if ((stringp(rty) && al_equal(rty, "bool"))) {
    return (pad + "return false;\n");
  } else if (al_equal(mode, "ret-typed")) {
    return (pad + "return {};\n");
  } else {
    return (pad + "return nullptr;\n");
  }
}

/** Emit C++20 `if` arms for expanded alternatives of a guarded `(or ...)` pattern. */
export function xarCppRenderMatchOrGuarded(scrut: unknown, alts: unknown, guard: unknown, body: unknown, rem: unknown, mode: unknown, lvl: unknown, env: unknown, stbl: unknown, first: unknown, isAdt: unknown, multiRet: unknown, doneVar: unknown, prevConds: unknown, acc: unknown): unknown {
  if ((alts === null)) {
    const acc2 = (al_truthy(first) ? acc : cons((xarCppIndent(lvl) + "}\n"), acc));
    return xarCppRenderMatchClausesLoop(scrut, rem, mode, lvl, env, stbl, isAdt, multiRet, doneVar, acc2);
  } else {
    const pat = head(alts);
    const isWild = (al_eq(pat, sym("_")) ? true : (al_truthy(isAdt) ? al_eq(pat, true) : null));
    const condBase = (al_truthy(isWild) ? "true" : xarCppPatCond(pat, scrut, env, stbl));
    const baseTrue = al_equal(condBase, "true");
    const pad = xarCppIndent(lvl);
    const bnds = (al_truthy(isWild) ? null : reverse(xarCppPatCollectBinds(pat, scrut, env, stbl, null)));
    const brefs = xarCppCollectFormRefs(body, new Map());
    const [env2, stbl2, bndS] = xarCppEmitPatBinds(bnds, al_wrap((lvl + 1n)), env, stbl, brefs, null);
    const gstr = xarCppRenderGuardWithBinds(guard, bnds, env, stbl);
    const c1 = (al_truthy(baseTrue) ? gstr : (condBase + " && " + gstr));
    const c2 = xarPrependPrevNegs(prevConds, c1, "go");
    const c3 = ((doneVar === null) ? c2 : ("!" + doneVar + " && (" + c2 + ")"));
    const condS = xarIndentCont(c3, pad);
    const mark = ((doneVar === null) ? "" : (xarCppIndent(al_wrap((lvl + 1n))) + doneVar + " = true;\n"));
    const bstr = xarCppRenderStmts(body, mode, al_wrap((lvl + 1n)), env2, stbl2, multiRet, null);
    const hdr = (pad + (al_truthy(first) ? "if (" : "} else if (") + condS + ") {\n");
    return xarCppRenderMatchOrGuarded(scrut, tail(alts), guard, body, rem, mode, lvl, env, stbl, null, isAdt, multiRet, doneVar, cons(condBase, prevConds), cons(bstr, cons(mark, cons(bndS, cons(hdr, acc)))));
  }
}

/** Check whether any clause in a `match` clause list carries a `:when` guard (used to add `done` flag in void mode). */
export function xarCppMatchHasGuardP(clauses: unknown): unknown {
  if ((!pairp(clauses))) {
    return null;
  } else if ((!pairp(head(clauses)))) {
    return xarCppMatchHasGuardP(tail(clauses));
  } else {
    const [_p, hasG, _g, _b] = xarSplitMatchClause(head(clauses));
    if (al_truthy(hasG)) {
      return true;
    } else {
      return xarCppMatchHasGuardP(tail(clauses));
    }
  }
}

/** Emit sequential C++20 `if` blocks for `match` clauses using `std::get_if<...>(&scrut)` / `al_get_if<...>(scrut)`. */
export function xarCppRenderMatchClausesLoop(scrut: unknown, clauses: unknown, mode: unknown, lvl: unknown, env: unknown, stbl: unknown, isAdt: unknown, multiRet: unknown, doneVar: unknown, acc: unknown): unknown {
  if ((!pairp(clauses))) {
    return bytesConcat(reverse(cons(xarCppEmitNilFallback(mode, lvl, env, stbl, multiRet), acc)));
  } else {
    const cl = head(clauses);
    const rem = tail(clauses);
    if ((!pairp(cl))) {
      return xarCppRenderMatchClausesLoop(scrut, rem, mode, lvl, env, stbl, isAdt, multiRet, doneVar, acc);
    } else {
      const [pat, hasG, guard, rawBody] = xarSplitMatchClause(cl);
      const body = ((rawBody === null) ? [null] : rawBody);
      if (al_truthy(xarPatHasOrBindsInP(pat, env, stbl))) {
        const alts = xarPatExpandOrsIn(pat, env, stbl);
        if (al_truthy(hasG)) {
          return xarCppRenderMatchOrGuarded(scrut, alts, guard, body, rem, mode, lvl, env, stbl, true, isAdt, multiRet, doneVar, null, acc);
        } else {
          return xarCppRenderMatchClausesLoop(scrut, xarOrPlainClauses(alts, body, rem), mode, lvl, env, stbl, isAdt, multiRet, doneVar, acc);
        }
      } else {
        const isWild = (al_eq(pat, sym("_")) ? true : (al_truthy(isAdt) ? al_eq(pat, true) : null));
        const pad = xarCppIndent(lvl);
        const pad1 = xarCppIndent(al_wrap((lvl + 1n)));
        const pad2 = xarCppIndent(al_wrap((lvl + 2n)));
        const mark1 = ((doneVar === null) ? "" : (pad1 + doneVar + " = true;\n"));
        const mark2 = ((doneVar === null) ? "" : (pad2 + doneVar + " = true;\n"));
        const donePfx = ((doneVar === null) ? "" : ("!" + doneVar + " && "));
        const brefs = (al_truthy(isWild) ? new Map() : (al_truthy(hasG) ? xarCppCollectFormRefs(guard, xarCppCollectFormRefs(body, new Map())) : xarCppCollectFormRefs(body, new Map())));
        const [isSp, spHn, sname, fields, pargs, direct, useStd] = (
  al_truthy(isWild)
    ? [null, null, null, null, null, null, null]
    : xarCppMatchStructPatInfo(pat, scrut, env, stbl)
);
        if (al_truthy(isSp)) {
          if (al_truthy(direct)) {
            const subConds = xarCppPatStructFieldsDirect(fields, pargs, scrut, null, env, stbl, null);
            const bnds = reverse(xarCppPatCollectStructBindsDirect(spHn, fields, pargs, scrut, null, env, stbl, null));
            if (((subConds === null) && (!al_truthy(hasG)) && (doneVar === null))) {
              const [env2, stbl2, bs0] = xarCppEmitPatBinds(bnds, lvl, env, stbl, brefs, null);
              const b0 = xarCppRenderStmts(body, mode, lvl, env2, stbl2, multiRet, null);
              return bytesConcat(reverse(cons(b0, cons(bs0, acc))));
            } else {
              const subC = ((subConds === null) ? "true" : stringJoin(subConds, " && "));
              const fullC = ((doneVar === null) ? subC : (al_equal(subC, "true") ? ("!" + doneVar) : ("!" + doneVar + " && (" + subC + ")")));
              const [env2, stbl2, bndS] = xarCppEmitPatBinds(bnds, al_wrap((lvl + 1n)), env, stbl, brefs, null);
              const inner = (
                al_truthy(hasG)
                  ? (() => {
                    const gstr = xarIndentCont(xarCppStripOuterParens(xarCppRenderCond(guard, env2, stbl2)), pad1);
                    const bstr = xarCppRenderStmts(body, mode, al_wrap((lvl + 2n)), env2, stbl2, multiRet, null);
                    return (bndS + pad1 + "if (" + gstr + ") {\n" + mark2 + bstr + pad1 + "}\n");
                  })()
                  : (bndS + mark1 + xarCppRenderStmts(body, mode, al_wrap((lvl + 1n)), env2, stbl2, multiRet, null))
              );
              const blk = (pad + "if (" + xarIndentCont(fullC, pad) + ") {\n" + inner + pad + "}\n");
              return xarCppRenderMatchClausesLoop(scrut, rem, mode, lvl, env, stbl, isAdt, multiRet, doneVar, cons(blk, acc));
            }
          } else {
            const [sv, envS] = xarCppEnvAlloc(sym("xar_v"), env);
            const getCall = (
              al_truthy(useStd)
                ? ("std::get_if<" + sname + ">(&" + scrut + ")")
                : ("al_get_if<" + sname + ">(" + scrut + ")")
            );
            const subConds = xarCppPatStructFieldsDirect(fields, pargs, sv, true, env, stbl, null);
            const bnds = reverse(xarCppPatCollectStructBindsDirect(spHn, fields, pargs, sv, true, env, stbl, null));
            const needVoid = (al_bool((subConds === null)) && al_bool((bnds === null)));
            const condTail = (((doneVar === null) && (subConds === null)) ? "" : ((subConds === null) ? ("; !" + doneVar + " && " + sv + " != nullptr") : ("; " + donePfx + sv + " != nullptr && " + ((tail(subConds) === null) ? head(subConds) : ("(" + stringJoin(subConds, " && ") + ")")))));
            const hdr = (pad + "if (const auto* " + sv + " = " + getCall + condTail + ") {\n");
            const [env2, stbl2, bndS] = xarCppEmitPatBinds(bnds, al_wrap((lvl + 1n)), envS, stbl, brefs, null);
            const vvoid = (al_truthy(needVoid) ? (pad1 + "(void)" + sv + ";\n") : "");
            const inner = (
              al_truthy(hasG)
                ? (() => {
                  const gstr = xarIndentCont(xarCppStripOuterParens(xarCppRenderCond(guard, env2, stbl2)), pad1);
                  const bstr = xarCppRenderStmts(body, mode, al_wrap((lvl + 2n)), env2, stbl2, multiRet, null);
                  return (vvoid + bndS + pad1 + "if (" + gstr + ") {\n" + mark2 + bstr + pad1 + "}\n");
                })()
                : (vvoid + bndS + mark1 + xarCppRenderStmts(body, mode, al_wrap((lvl + 1n)), env2, stbl2, multiRet, null))
            );
            const blk = (hdr + inner + pad + "}\n");
            return xarCppRenderMatchClausesLoop(scrut, rem, mode, lvl, env, stbl, isAdt, multiRet, doneVar, cons(blk, acc));
          }
        } else {
          const condBase = (al_truthy(isWild) ? "true" : xarCppPatCond(pat, scrut, env, stbl));
          const baseTrue = al_equal(condBase, "true");
          const bnds = (al_truthy(isWild) ? null : reverse(xarCppPatCollectBinds(pat, scrut, env, stbl, null)));
          if ((al_truthy(baseTrue) && (!al_truthy(hasG)) && (doneVar === null))) {
            const [env2, stbl2, bs0] = xarCppEmitPatBinds(bnds, lvl, env, stbl, brefs, null);
            const b0 = xarCppRenderStmts(body, mode, lvl, env2, stbl2, multiRet, null);
            return bytesConcat(reverse(cons(b0, cons(bs0, acc))));
          } else if ((al_truthy(baseTrue) && (!al_truthy(hasG)))) {
            const [env2, stbl2, bndS] = xarCppEmitPatBinds(bnds, al_wrap((lvl + 1n)), env, stbl, brefs, null);
            const bstr = xarCppRenderStmts(body, mode, al_wrap((lvl + 1n)), env2, stbl2, multiRet, null);
            const blk = (pad + "if (!" + doneVar + ") {\n" + bndS + mark1 + bstr + pad + "}\n");
            return bytesConcat(reverse(cons(blk, acc)));
          } else if (al_truthy(baseTrue)) {
            const [env2, stbl2, bndS] = xarCppEmitPatBinds(bnds, al_wrap((lvl + 1n)), env, stbl, brefs, null);
            const gstr = xarIndentCont(xarCppStripOuterParens(xarCppRenderCond(guard, env2, stbl2)), pad1);
            const bstr = xarCppRenderStmts(body, mode, al_wrap((lvl + 2n)), env2, stbl2, multiRet, null);
            const blk = (
              (doneVar === null)
                ? (pad + "{\n" + bndS + pad1 + "if (" + gstr + ") {\n" + bstr + pad1 + "}\n" + pad + "}\n")
                : (pad + "if (!" + doneVar + ") {\n" + bndS + pad1 + "if (" + gstr + ") {\n" + mark2 + bstr + pad1 + "}\n" + pad + "}\n")
            );
            return xarCppRenderMatchClausesLoop(scrut, rem, mode, lvl, env, stbl, isAdt, multiRet, doneVar, cons(blk, acc));
          } else {
            const fullC = ((doneVar === null) ? condBase : ("!" + doneVar + " && (" + condBase + ")"));
            const [env2, stbl2, bndS] = xarCppEmitPatBinds(bnds, al_wrap((lvl + 1n)), env, stbl, brefs, null);
            const inner = (
              al_truthy(hasG)
                ? (() => {
                  const gstr = xarIndentCont(xarCppStripOuterParens(xarCppRenderCond(guard, env2, stbl2)), pad1);
                  const bstr = xarCppRenderStmts(body, mode, al_wrap((lvl + 2n)), env2, stbl2, multiRet, null);
                  return (bndS + pad1 + "if (" + gstr + ") {\n" + mark2 + bstr + pad1 + "}\n");
                })()
                : (bndS + mark1 + xarCppRenderStmts(body, mode, al_wrap((lvl + 1n)), env2, stbl2, multiRet, null))
            );
            const blk = (pad + "if (" + xarIndentCont(xarCppStripOuterParens(fullC), pad) + ") {\n" + inner + pad + "}\n");
            return xarCppRenderMatchClausesLoop(scrut, rem, mode, lvl, env, stbl, isAdt, multiRet, doneVar, cons(blk, acc));
          }
        }
      }
    }
  }
}

/** Emit all clauses for a C++20 `match` statement, introducing a `done` flag when in void mode. */
export function xarCppRenderMatchClauses(scrut: unknown, clauses: unknown, mode: unknown, lvl: unknown, env: unknown, stbl: unknown, isAdt: unknown, multiRet: unknown): unknown {
  if ((al_equal(mode, "void") && (pairp(tail(clauses)) || al_truthy(xarCppMatchHasGuardP(clauses))))) {
    const [dv, env2] = xarCppEnvAlloc(sym("xar_mdone"), env);
    return (xarCppIndent(lvl) + "bool " + dv + " = false;\n" + xarCppRenderMatchClausesLoop(scrut, clauses, mode, lvl, env2, stbl, isAdt, multiRet, dv, null));
  } else {
    return xarCppRenderMatchClausesLoop(scrut, clauses, mode, lvl, env, stbl, isAdt, multiRet, null, null);
  }
}

/** Pre-scan an AST body once to collect every `(setq sym ...)` target symbol string into a HAMT map for O(1) mutability checks. */
export function xarCppCollectMuts(forms: unknown, acc: unknown): unknown {
  if ((!pairp(forms))) {
    return acc;
  } else {
    const a = head(forms);
    if (symbolp(a)) {
      if ((al_eq(a, sym("quote")) || al_eq(a, sym("quasiquote")))) {
        return acc;
      } else if ((al_eq(a, sym("setq")) && pairp(tail(forms)) && symbolp(head(tail(forms))))) {
        const s = al_str(head(tail(forms)));
        const acc1 = (acc.has(s) ? acc : mapPut(acc, s, true));
        return xarCppCollectMuts(tail(tail(forms)), acc1);
      } else {
        return xarCppCollectMuts(tail(forms), acc);
      }
    } else if (pairp(a)) {
      return xarCppCollectMuts(tail(forms), xarCppCollectMuts(a, acc));
    } else {
      return xarCppCollectMuts(tail(forms), acc);
    }
  }
}

/** O(1) mutability lookup against the function body's pre-scanned `setq` target map stored in `stbl`. */
export function xarCppSymMutInP(sym_2: unknown, stbl: unknown): unknown {
  return (
    symbolp(sym_2)
      ? (
        (!(stbl === null))
          ? (() => {
            const m = (stbl.get("__cpp_muts") ?? null);
            return (al_bool((!(m === null))) && al_bool(m.has(al_str(sym_2))));
          })()
          : null
      )
      : null
  );
}

/** Emit a rendered C++20 expression as a `return expr;` statement or a void statement. */
export function xarCppEmitRetStr(s: unknown, mode: unknown, lvl: unknown, _multiRet: unknown): unknown {
  const pad = xarCppIndent(lvl);
  const s2 = xarIndentCont(s, pad);
  if (al_equal(mode, "void")) {
    return (pad + "(void)(" + s2 + ");\n");
  } else {
    return (pad + "return " + s2 + ";\n");
  }
}

/** Format a single C++20 local binding, widening mutable `nullptr` to `AlVal` and marking `_`-prefixed bindings `[[maybe_unused]]`. */
export function xarCppEmitLetLine(nm: unknown, rstr: unknown, tyS: unknown, isMut: unknown, isU: unknown, isUnused: unknown, pad: unknown): unknown {
  const r2 = xarIndentCont(rstr, pad);
  const muPfx = (al_truthy(isUnused) ? "[[maybe_unused]] " : "");
  const cPfx = (al_truthy(isMut) ? "" : "const ");
  const ucmt = (al_truthy(isU) ? " // !unique" : "");
  if (al_equal(nm, "_")) {
    return (pad + "(void)(" + r2 + ");" + ucmt + "\n");
  } else if ((!(tyS === null))) {
    return (pad + muPfx + cPfx + tyS + " " + nm + " = " + r2 + ";" + ucmt + "\n");
  } else if ((al_truthy(isMut) && al_equal(rstr, "nullptr"))) {
    return (pad + muPfx + "AlVal " + nm + " = nullptr;" + ucmt + "\n");
  } else {
    return (pad + muPfx + cPfx + "auto " + nm + " = " + r2 + ";" + ucmt + "\n");
  }
}

/** Check whether an expression is a call to a prescanned `-> (? T)` function or a `__xar_t15_call` returning `(? T)` so unannotated `let` bindings track `std::optional<>` for narrowing. */
export function xarCppExprIsOptCallP(e: unknown, env: unknown, stbl: unknown): unknown {
  if (((stbl === null) || (!(pairp(e) && symbolp(head(e)))))) {
    return null;
  } else if ((al_equal(al_str(head(e)), "__xar_t15_call") && pairp(tail(e)) && pairp(head(tail(e))))) {
    return xarTyOptP(nth(5n, head(tail(e))));
  } else {
    const ofns = (stbl.get("__cpp_fn_opt") ?? null);
    if ((ofns === null)) {
      return null;
    } else {
      const hn = al_str(head(e));
      const cm = xarEnvCurmod(env);
      const low = stringDowncase(hn);
      return ((al_bool((!(cm === null))) && al_bool(ofns.has((cm + "/" + low)))) || al_bool(ofns.has(low)));
    }
  }
}

/** Evaluate parallel `let`/`par-let` RHS expressions in the outer scope before allocating fresh C++20 names. */
export function xarCppLetPrepLoop(bnds: unknown, _body: unknown, outerEnv: unknown, env: unknown, stbl: unknown, acc: unknown): unknown {
  if ((bnds === null)) {
    return [reverse(acc), env, stbl];
  } else {
    const b = head(bnds);
    const lhs = (pairp(b) ? head(b) : b);
    const rhs = ((pairp(b) && pairp(tail(b))) ? head(tail(b)) : null);
    const [sym_2, hasTy, ty] = xarSplitLetLhs(lhs);
    const tyS = (al_truthy(hasTy) ? xarCppRenderType(ty, xarEnvKw(env), outerEnv, stbl) : null);
    const rstr = (
      (!(tyS === null))
        ? xarCppRenderTypedExpr(rhs, tyS, outerEnv, stbl)
        : xarCppRenderExpr(rhs, outerEnv, stbl)
    );
    const isMut = xarCppSymMutInP(sym_2, stbl);
    const isU = (al_truthy(hasTy) ? xarTyIsUniqueP(ty) : null);
    const isUnused = xarCppUnderPrefixedP(sym_2);
    const isBx = ((tyS === null) ? xarCppExprIsBoxedP(rhs, outerEnv, stbl) : null);
    const isOpt = (
      (tyS === null)
        ? ((!al_truthy(isBx)) ? xarCppExprIsOptCallP(rhs, outerEnv, stbl) : null)
        : null
    );
    const isLst = (
      al_truthy(hasTy)
        ? xarCppAlienTyIsListP(ty, outerEnv, stbl)
        : xarCppExprIsListP(rhs, outerEnv, stbl)
    );
    const [nm, env2] = xarCppEnvAllocWild(sym_2, env);
    const stbl1 = (((!(al_equal(nm, "_"))) && stringp(tyS) && (!(stbl === null))) ? mapPut(stbl, ("__cpp_ltype_" + nm), tyS) : (((!(al_equal(nm, "_"))) && al_truthy(isBx) && (!(stbl === null))) ? mapPut(stbl, ("__cpp_ltype_" + nm), "AlBox<>") : (((!(al_equal(nm, "_"))) && al_truthy(isOpt) && (!(stbl === null))) ? mapPut(stbl, ("__cpp_ltype_" + nm), "std::optional<>") : stbl)));
    const stbl2 = (
      ((!(al_equal(nm, "_"))) && al_truthy(isLst) && (!(stbl1 === null)))
        ? mapPut(stbl1, ("__cpp_is_list_" + nm), true)
        : stbl1
    );
    return xarCppLetPrepLoop(tail(bnds), _body, outerEnv, env2, stbl2, cons([nm, rstr, tyS, isMut, isU, isUnused], acc));
  }
}

/** Emit prepared `let`/`par-let` variable declarations at the requested C++20 indentation level. */
export function xarCppEmitLetBnds(pbnds: unknown, lvl: unknown, acc: unknown): unknown {
  if ((pbnds === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const b = head(pbnds);
    const line = xarCppEmitLetLine(al_at(b, 0n), al_at(b, 1n), al_at(b, 2n), al_at(b, 3n), al_at(b, 4n), al_at(b, 5n), xarCppIndent(lvl));
    return xarCppEmitLetBnds(tail(pbnds), lvl, cons(line, acc));
  }
}

/** Emit sequential `let*` bindings in C++20, extending the lexical scope and local type table after each binding. */
export function xarCppLetstarEmitLoop(bnds: unknown, _body: unknown, lvl: unknown, env: unknown, stbl: unknown, acc: unknown): unknown {
  if ((bnds === null)) {
    return [env, stbl, bytesConcat(reverse(acc))];
  } else {
    const b = head(bnds);
    const lhs = (pairp(b) ? head(b) : b);
    const rhs = ((pairp(b) && pairp(tail(b))) ? head(tail(b)) : null);
    const [sym_2, hasTy, ty] = xarSplitLetLhs(lhs);
    const tyS = (al_truthy(hasTy) ? xarCppRenderType(ty, xarEnvKw(env), env, stbl) : null);
    const rstr = (
      (!(tyS === null))
        ? xarCppRenderTypedExpr(rhs, tyS, env, stbl)
        : xarCppRenderExpr(rhs, env, stbl)
    );
    const isMut = xarCppSymMutInP(sym_2, stbl);
    const isU = (al_truthy(hasTy) ? xarTyIsUniqueP(ty) : null);
    const isUnused = xarCppUnderPrefixedP(sym_2);
    const isBx = ((tyS === null) ? xarCppExprIsBoxedP(rhs, env, stbl) : null);
    const isOpt = ((tyS === null) ? ((!al_truthy(isBx)) ? xarCppExprIsOptCallP(rhs, env, stbl) : null) : null);
    const isLst = (al_truthy(hasTy) ? xarCppAlienTyIsListP(ty, env, stbl) : xarCppExprIsListP(rhs, env, stbl));
    const [nm, env2] = xarCppEnvAllocWild(sym_2, env);
    const stbl1 = (((!(al_equal(nm, "_"))) && stringp(tyS) && (!(stbl === null))) ? mapPut(stbl, ("__cpp_ltype_" + nm), tyS) : (((!(al_equal(nm, "_"))) && al_truthy(isBx) && (!(stbl === null))) ? mapPut(stbl, ("__cpp_ltype_" + nm), "AlBox<>") : (((!(al_equal(nm, "_"))) && al_truthy(isOpt) && (!(stbl === null))) ? mapPut(stbl, ("__cpp_ltype_" + nm), "std::optional<>") : stbl)));
    const stbl2 = (
      ((!(al_equal(nm, "_"))) && al_truthy(isLst) && (!(stbl1 === null)))
        ? mapPut(stbl1, ("__cpp_is_list_" + nm), true)
        : stbl1
    );
    const line = xarCppEmitLetLine(nm, rstr, tyS, isMut, isU, isUnused, xarCppIndent(lvl));
    return xarCppLetstarEmitLoop(tail(bnds), _body, lvl, env2, stbl2, cons(line, acc));
  }
}

/** Allocate unique C++20 target variable names for `mv-let`/`bind` structured bindings, tracking mutability and discarded `_` slots. */
export function xarCppMvletBindLoop(vars: unknown, env: unknown, stbl: unknown, accN: unknown, accM: unknown, accU: unknown, accDisc: unknown): unknown {
  if ((vars === null)) {
    return [reverse(accN), reverse(accM), reverse(accU), reverse(accDisc), env];
  } else {
    const [sym_2, _ht, _ty] = xarSplitLetLhs(head(vars));
    const isWild = (symbolp(sym_2) && al_equal(al_str(sym_2), "_"));
    const allocSym = (al_truthy(isWild) ? sym("xar_unused") : sym_2);
    const isMut = ((!al_truthy(isWild)) ? xarCppSymMutInP(sym_2, stbl) : null);
    const isUn = (al_truthy(isWild) ? isWild : xarCppUnderPrefixedP(sym_2));
    const [nm, env2] = xarCppEnvAlloc(allocSym, env);
    return xarCppMvletBindLoop(tail(vars), env2, stbl, cons(nm, accN), cons(isMut, accM), cons(isUn, accU), (al_truthy(isWild) ? cons(nm, accDisc) : accDisc));
  }
}

/** Check whether any boolean in a list is truthy. */
export function xarCppAnyTrueP(xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_truthy(head(xs))) {
    return true;
  } else {
    return xarCppAnyTrueP(tail(xs));
  }
}

/** Emit `(void)nm;` suppression lines for discarded `_` structured-binding slots so `-Werror=unused-variable` never triggers. */
export function xarCppEmitVoidLines(nms: unknown, pad: unknown, acc: unknown): unknown {
  if ((nms === null)) {
    return bytesConcat(reverse(acc));
  } else {
    return xarCppEmitVoidLines(tail(nms), pad, cons((pad + "(void)" + head(nms) + ";\n"), acc));
  }
}

/** Emit individual `const auto v = e;` (or `auto v = e;`) bindings when `mv-let`/`bind` unpacks a direct `(values ...)` producer, evaluating any surplus values for side effects. */
export function xarCppEmitMvletDirect(nms: unknown, muts: unknown, unuses: unknown, vars: unknown, exprs: unknown, pad: unknown, acc: unknown): unknown {
  if ((exprs === null)) {
    return bytesConcat(reverse(acc));
  } else if ((nms === null)) {
    return xarCppEmitMvletDirect(null, null, null, null, tail(exprs), pad, cons((pad + "(void)(" + xarIndentCont(head(exprs), pad) + ");\n"), acc));
  } else {
    const [sym_2, _ht, _ty] = xarSplitLetLhs(head(vars));
    const isWild = (symbolp(sym_2) && al_equal(al_str(sym_2), "_"));
    const e2 = xarIndentCont(head(exprs), pad);
    const line = (
      al_truthy(isWild)
        ? (pad + "(void)(" + e2 + ");\n")
        : (() => {
          const mu = (al_truthy(head(unuses)) ? "[[maybe_unused]] " : "");
          const cp = (al_truthy(head(muts)) ? "" : "const ");
          if ((al_truthy(head(muts)) && al_equal(head(exprs), "nullptr"))) {
            return (pad + mu + "AlVal " + head(nms) + " = nullptr;\n");
          } else {
            return (pad + mu + cp + "auto " + head(nms) + " = " + e2 + ";\n");
          }
        })()
    );
    return xarCppEmitMvletDirect(tail(nms), tail(muts), tail(unuses), tail(vars), tail(exprs), pad, cons(line, acc));
  }
}

/** Test whether `prod` is a scalar literal that can never evaluate to a multi-value `std::tuple`. */
export function xarCppScalarLitP(prod: unknown): unknown {
  return (
    al_bool((prod === null)) ||
    (al_eq(prod, true) || (numberp(prod) || (f64p(prod) || stringp(prod))))
  );
}

/** Emit a C++20 `bind`/`mv-let` binding: 1-var `bind` unwraps `std::tuple` via `al_first_val` while passing scalars through, direct bindings for `(values ...)`, or structured binding with `setq` mutability. */
export function xarCppEmitMvlet(vars: unknown, prod: unknown, lvl: unknown, env: unknown, stbl: unknown): unknown {
  const pad = xarCppIndent(lvl);
  if (((vars === null) || (!al_truthy(xarProperListP(vars))))) {
    return [env, stbl, xarCppEmitRetStr(xarCppRenderExpr(prod, env, stbl), "void", lvl, null)];
  } else if ((tail(vars) === null)) {
    const [sym_2, hasTy, ty] = xarSplitLetLhs(head(vars));
    const tyS = (al_truthy(hasTy) ? xarCppRenderType(ty, xarEnvKw(env), env, stbl) : null);
    const isMut = xarCppSymMutInP(sym_2, stbl);
    const isU = (al_truthy(hasTy) ? xarTyIsUniqueP(ty) : null);
    const isUn = xarCppUnderPrefixedP(sym_2);
    const [nm, env2] = xarCppEnvAllocWild(sym_2, env);
    const stbl2 = (
      ((!(al_equal(nm, "_"))) && stringp(tyS) && (!(stbl === null)))
        ? mapPut(stbl, ("__cpp_ltype_" + nm), tyS)
        : stbl
    );
    if ((pairp(prod) && symbolp(head(prod)) && al_eq(head(prod), sym("values")))) {
      const vargs = tail(prod);
      const e0 = (pairp(vargs) ? (
        (!(tyS === null))
          ? xarCppRenderTypedExpr(head(vargs), tyS, env, stbl)
          : xarCppRenderExpr(head(vargs), env, stbl)
      ) : ((!(tyS === null)) ? xarCppRenderTypedExpr(null, tyS, env, stbl) : "nullptr"));
      const extras = (
        (pairp(vargs) && pairp(tail(vargs)))
          ? xarCppEmitMvletDirect(null, null, null, null, xarCppRenderExprList(tail(vargs), env, stbl, null), pad, null)
          : ""
      );
      return [env2, stbl2, (xarCppEmitLetLine(nm, e0, tyS, isMut, isU, isUn, pad) + extras)];
    } else {
      const rstr0 = (
        (!(tyS === null))
          ? xarCppRenderTypedExpr(prod, tyS, env, stbl)
          : xarCppRenderExpr(prod, env, stbl)
      );
      const noWrap = al_or(xarCppScalarLitP(prod), () => (al_equal(rstr0, "{}") || al_equal(rstr0, "std::nullopt")));
      const rstr = (al_truthy(noWrap) ? rstr0 : ("al_first_val(" + rstr0 + ")"));
      return [env2, stbl2, xarCppEmitLetLine(nm, rstr, tyS, isMut, isU, isUn, pad)];
    }
  } else {
    const [nms, muts, unuses, discs, env2] = xarCppMvletBindLoop(vars, env, stbl, null, null, null, null);
    if ((pairp(prod) &&
      symbolp(head(prod)) &&
      al_eq(head(prod), sym("values")) &&
      (xarProperListLen(tail(prod)) >= xarProperListLen(nms)))) {
      return [env2, stbl, xarCppEmitMvletDirect(nms, muts, unuses, vars, xarCppRenderExprList(tail(prod), env, stbl, null), pad, null)];
    } else {
      const rawRhs = (
        al_truthy(xarCppCompoundFormP(prod))
          ? xarCppRenderIifeRet(prod, xarCppTupleAlvalLoop(xarProperListLen(nms), null), true, env, stbl)
          : xarCppRenderExpr(prod, env, stbl)
      );
      const rhs = xarIndentCont(rawRhs, pad);
      const anyMut = xarCppAnyTrueP(muts);
      const cPfx = (al_truthy(anyMut) ? "" : "const ");
      const voids = xarCppEmitVoidLines(discs, pad, null);
      return [env2, stbl, (pad + cPfx + "auto [" + stringJoin(nms, ", ") + "] = " + rhs + ";\n" + voids)];
    }
  }
}

/** Check whether an outer `(...)` pair spans the entire string `s` (matching depth stays > 0 until the final byte). */
export function xarCppWrappedParensLoop(s: unknown, i: unknown, last: unknown, depth: unknown, inStr: unknown, esc: unknown): unknown {
  if ((i >= last)) {
    return al_bool((depth === 1n));
  } else {
    const c = al_at(s, i);
    if (al_truthy(inStr)) {
      if (al_truthy(esc)) {
        return xarCppWrappedParensLoop(s, al_wrap((i + 1n)), last, depth, true, null);
      } else if ((c === 92n)) {
        return xarCppWrappedParensLoop(s, al_wrap((i + 1n)), last, depth, true, true);
      } else if ((c === 34n)) {
        return xarCppWrappedParensLoop(s, al_wrap((i + 1n)), last, depth, null, null);
      } else {
        return xarCppWrappedParensLoop(s, al_wrap((i + 1n)), last, depth, true, null);
      }
    } else if ((c === 34n)) {
      return xarCppWrappedParensLoop(s, al_wrap((i + 1n)), last, depth, true, null);
    } else if ((c === 40n)) {
      return xarCppWrappedParensLoop(s, al_wrap((i + 1n)), last, al_wrap((depth + 1n)), null, null);
    } else if ((c === 41n)) {
      const nd = al_wrap((depth - 1n));
      if ((nd <= 0n)) {
        return null;
      } else {
        return xarCppWrappedParensLoop(s, al_wrap((i + 1n)), last, nd, null, null);
      }
    } else {
      return xarCppWrappedParensLoop(s, al_wrap((i + 1n)), last, depth, null, null);
    }
  }
}

/** Strip redundant outermost `(...)` around an `if`/`while` condition so Clang `-Werror=parentheses-equality` never triggers. */
export function xarCppStripOuterParens(s: unknown): unknown {
  const n = al_len(s);
  if (((n >= 2n) &&
    (al_at(s, 0n) === 40n) &&
    (al_at(s, al_wrap((n - 1n))) === 41n) &&
    al_truthy(xarCppWrappedParensLoop(s, 1n, al_wrap((n - 1n)), 1n, null, null)))) {
    return xarCppStripOuterParens(al_sub(s, 1n, al_wrap((n - 1n))));
  } else {
    return s;
  }
}

/** Tail-recursively render arbitrarily deep nested C++20 `if`/`cond` statements in O(1) stack and O(N) time. */
// local
function xarCppIfcondLoop(work: unknown, mode: unknown, stbl: unknown, multiRet: unknown, acc: unknown): string {
  if ((work === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const fr = head(work);
    const rem = tail(work);
    const tag = al_at(fr, 0n);
    if (al_eq(tag, sym("raw"))) {
      return xarCppIfcondLoop(rem, mode, stbl, multiRet, cons(al_at(fr, 1n), acc));
    } else if (al_eq(tag, sym("stmts"))) {
      return xarCppIfcondLoop(rem, mode, stbl, multiRet, cons(
        xarCppRenderStmts(al_at(fr, 1n), mode, al_at(fr, 2n), al_at(fr, 3n), stbl, multiRet, null),
        acc
      ));
    } else if (al_eq(tag, sym("stmt"))) {
      const e = al_at(fr, 1n);
      const lvl = al_at(fr, 2n);
      const env = al_at(fr, 3n);
      const ip = xarIfParts(e);
      if ((!(ip === null))) {
        return xarCppIfcondLoop(cons([sym("if-chain"), al_at(ip, 0n), al_at(ip, 1n), al_at(ip, 2n), lvl, true, env], rem), mode, stbl, multiRet, acc);
      } else if ((pairp(e) && symbolp(head(e)) && al_eq(head(e), sym("cond")))) {
        return xarCppIfcondLoop(cons([sym("cond-chain"), tail(e), lvl, true, env], rem), mode, stbl, multiRet, acc);
      } else {
        return xarCppIfcondLoop(rem, mode, stbl, multiRet, cons(xarCppRenderStmts([e], mode, lvl, env, stbl, multiRet, null), acc));
      }
    } else if (al_eq(tag, sym("if-chain"))) {
      const tst = al_at(fr, 1n);
      const thn = al_at(fr, 2n);
      const els = al_at(fr, 3n);
      const lvl = al_at(fr, 4n);
      const isFirst = al_at(fr, 5n);
      const env = al_at(fr, 6n);
      const pad = xarCppIndent(lvl);
      const cstr = xarIndentCont(xarCppStripOuterParens(xarCppRenderCond(tst, env, stbl)), pad);
      const hdr = (pad + (al_truthy(isFirst) ? "if (" : "} else if (") + cstr + ") {\n");
      const eip = xarIfParts(els);
      const after = ((!(eip === null)) ? cons([sym("if-chain"), al_at(eip, 0n), al_at(eip, 1n), al_at(eip, 2n), lvl, null, env], rem) : (((els === null) && al_equal(mode, "void")) ? cons([sym("raw"), (pad + "}\n")], rem) : (((els === null) && al_equal(mode, "ret-typed")) ? cons(
        [
          sym("raw"),
          (pad + "} else {\n" + xarCppEmitNilFallback(mode, al_wrap((lvl + 1n)), env, stbl, multiRet) + pad + "}\n")
        ],
        rem
      ) : cons(
        [sym("raw"), (pad + "} else {\n")],
        cons([sym("stmt"), els, al_wrap((lvl + 1n)), env], cons([sym("raw"), (pad + "}\n")], rem))
      ))));
      return xarCppIfcondLoop(cons([sym("stmt"), thn, al_wrap((lvl + 1n)), env], after), mode, stbl, multiRet, cons(hdr, acc));
    } else {
      const clauses = al_at(fr, 1n);
      const lvl = al_at(fr, 2n);
      const isFirst = al_at(fr, 3n);
      const env = al_at(fr, 4n);
      if ((!pairp(clauses))) {
        const tail_2 = ((!(al_equal(mode, "void"))) ? (() => {
          const pad = xarCppIndent(lvl);
          if (al_truthy(isFirst)) {
            return xarCppEmitNilFallback(mode, lvl, env, stbl, multiRet);
          } else {
            return (pad + "} else {\n" + xarCppEmitNilFallback(mode, al_wrap((lvl + 1n)), env, stbl, multiRet) + pad + "}\n");
          }
        })() : (al_truthy(isFirst) ? "" : (xarCppIndent(lvl) + "}\n")));
        return xarCppIfcondLoop(rem, mode, stbl, multiRet, ((al_len(tail_2) === 0n) ? acc : cons(tail_2, acc)));
      } else {
        const cl = head(clauses);
        const crem = tail(clauses);
        if ((!pairp(cl))) {
          return xarCppIfcondLoop(cons([sym("cond-chain"), crem, lvl, isFirst, env], rem), mode, stbl, multiRet, acc);
        } else {
          const tst = head(cl);
          const noBody = al_bool((tail(cl) === null));
          const body = (al_truthy(noBody) ? [tst] : tail(cl));
          const isElse = (
            (al_eq(tst, true) && al_bool(((xarEnvRmap(env).get("t") ?? null) === null))) ||
            (pairp(tst) && (al_eq(head(tst), sym("quote")) && al_eq(head(tail(tst)), true)))
          );
          const pad = xarCppIndent(lvl);
          const bfr = (
            (pairp(body) && (tail(body) === null))
              ? [
                sym("stmt"),
                head(body),
                ((al_truthy(isElse) && al_truthy(isFirst)) ? lvl : al_wrap((lvl + 1n))),
                env
              ]
              : [sym("stmts"), body, ((al_truthy(isElse) && al_truthy(isFirst)) ? lvl : al_wrap((lvl + 1n))), env]
          );
          if (al_truthy(isElse)) {
            if (al_truthy(isFirst)) {
              return xarCppIfcondLoop(cons(bfr, rem), mode, stbl, multiRet, acc);
            } else {
              return xarCppIfcondLoop(cons(bfr, cons([sym("raw"), (pad + "}\n")], rem)), mode, stbl, multiRet, cons((pad + "} else {\n"), acc));
            }
          } else if (al_truthy(noBody)) {
            const [cv, env2] = xarCppEnvAlloc(sym("xar_cond"), env);
            const tstr = xarIndentCont(xarCppRenderExpr(tst, env, stbl), pad);
            const tchk = (
              al_truthy(xarCppExprIsListP(tst, env, stbl))
                ? ("!al_list_empty(" + cv + ")")
                : ("al_truthy(" + cv + ")")
            );
            const hdr = (pad + (al_truthy(isFirst) ? "if (" : "} else if (") + "const auto " + cv + " = " + tstr + "; " + tchk + ") {\n");
            const bstr = xarCppEmitRetStr(cv, mode, al_wrap((lvl + 1n)), multiRet);
            return xarCppIfcondLoop(cons([sym("cond-chain"), crem, lvl, null, env2], rem), mode, stbl, multiRet, cons(bstr, cons(hdr, acc)));
          } else {
            const cstr = xarIndentCont(xarCppStripOuterParens(xarCppRenderCond(tst, env, stbl)), pad);
            const hdr = (pad + (al_truthy(isFirst) ? "if (" : "} else if (") + cstr + ") {\n");
            return xarCppIfcondLoop(cons(bfr, cons([sym("cond-chain"), crem, lvl, null, env], rem)), mode, stbl, multiRet, cons(hdr, acc));
          }
        }
      }
    }
  }
}

/** Render nested `(if ...)` trees as flat C++20 `if (...) { ... } else if (...) { ... } else { ... }` chains. */
export function xarCppRenderIfChain(tst: unknown, thn: unknown, els: unknown, mode: unknown, lvl: unknown, env: unknown, stbl: unknown, isFirst: unknown, multiRet: unknown, acc: unknown): unknown {
  return xarCppIfcondLoop([[sym("if-chain"), tst, thn, els, lvl, isFirst, env]], mode, stbl, multiRet, acc);
}

/** Render `(cond ...)` clauses as C++20 `if / else if / else` statements, preserving single-eval test-only clauses. */
export function xarCppRenderCondChain(clauses: unknown, mode: unknown, lvl: unknown, env: unknown, stbl: unknown, isFirst: unknown, multiRet: unknown, acc: unknown): unknown {
  return xarCppIfcondLoop([[sym("cond-chain"), clauses, lvl, isFirst, env]], mode, stbl, multiRet, acc);
}

/** Check whether every non-default key in a `(case ...)` clause list is a unique 64-bit integer safe for C++ `switch`. */
export function xarCppCaseKeysIntP(ks: unknown, seen: unknown): unknown {
  if ((ks === null)) {
    return [true, seen];
  } else if ((!pairp(ks))) {
    return [null, seen];
  } else if ((numberp(head(ks)) &&
    (head(ks) <= 9223372036854775807n) &&
    (head(ks) >= -9223372036854775808n) &&
    (!seen.has(al_str(head(ks)))))) {
    return xarCppCaseKeysIntP(tail(ks), mapPut(seen, al_str(head(ks)), true));
  } else {
    return [null, seen];
  }
}

/** Check whether all clauses in a `(case ...)` expression can be lowered to a native C++ `switch`. */
export function xarCppCaseAllIntP(clauses: unknown, seen: unknown, hasKey: unknown): unknown {
  if ((!pairp(clauses))) {
    return hasKey;
  } else {
    const cl = head(clauses);
    if ((!pairp(cl))) {
      return xarCppCaseAllIntP(tail(clauses), seen, hasKey);
    } else {
      const kpat = head(cl);
      if (al_truthy(xarCaseDefaultP(kpat))) {
        return hasKey;
      } else {
        const keys = xarCaseKeys(kpat);
        const [ok, seen2] = xarCppCaseKeysIntP(keys, seen);
        if (al_truthy(ok)) {
          return xarCppCaseAllIntP(tail(clauses), seen2, (al_truthy(hasKey) ? hasKey : al_bool((!(keys === null)))));
        } else {
          return null;
        }
      }
    }
  }
}

/** Emit `case K:` labels for a list of integer keys inside a C++20 `switch` statement. */
export function xarCppSwitchCaseLabels(ks: unknown, pad: unknown, acc: unknown): unknown {
  if ((!pairp(ks))) {
    return bytesConcat(reverse(acc));
  } else {
    return xarCppSwitchCaseLabels(tail(ks), pad, cons((pad + "case " + xarCppIntLit(head(ks)) + ":\n"), acc));
  }
}

/** Split `(case ...)` clauses into non-default integer clauses and an optional default clause body. */
export function xarCppSplitCaseDefault(clauses: unknown, acc: unknown): unknown {
  if ((!pairp(clauses))) {
    return [reverse(acc), null, null];
  } else {
    const cl = head(clauses);
    if ((!pairp(cl))) {
      return xarCppSplitCaseDefault(tail(clauses), acc);
    } else if (al_truthy(xarCaseDefaultP(head(cl)))) {
      return [reverse(acc), true, ((tail(cl) === null) ? [null] : tail(cl))];
    } else {
      return xarCppSplitCaseDefault(tail(clauses), cons(cl, acc));
    }
  }
}

/** Emit C++20 `switch` `case`/`default` arms with `{ ... break; }` scoping and optional `hit-var` tracking. */
export function xarCppRenderSwitchClausesOpt(clauses: unknown, mode: unknown, lvl: unknown, env: unknown, stbl: unknown, hasDef: unknown, multiRet: unknown, hitVar: unknown, emitBreakDef: unknown, acc: unknown): unknown {
  if ((!pairp(clauses))) {
    const acc2 = (al_truthy(emitBreakDef) ? cons((xarCppIndent(lvl) + "default: break;\n"), acc) : (((!al_truthy(hasDef)) && (!(al_equal(mode, "void")))) ? cons(
      (xarCppIndent(lvl) + "default: {\n" + xarCppEmitNilFallback(mode, al_wrap((lvl + 1n)), env, stbl, multiRet) + xarCppIndent(lvl) + "}\n"),
      acc
    ) : acc));
    return bytesConcat(reverse(acc2));
  } else {
    const cl = head(clauses);
    const rem = tail(clauses);
    if ((!pairp(cl))) {
      return xarCppRenderSwitchClausesOpt(rem, mode, lvl, env, stbl, hasDef, multiRet, hitVar, emitBreakDef, acc);
    } else {
      const kpat = head(cl);
      const body = ((tail(cl) === null) ? [null] : tail(cl));
      const isElse = xarCaseDefaultP(kpat);
      const pad = xarCppIndent(lvl);
      const pad1 = xarCppIndent(al_wrap((lvl + 1n)));
      const keys = (al_truthy(isElse) ? null : xarCaseKeys(kpat));
      if (((!al_truthy(isElse)) && (keys === null))) {
        return xarCppRenderSwitchClausesOpt(rem, mode, lvl, env, stbl, hasDef, multiRet, hitVar, emitBreakDef, acc);
      } else if ((al_truthy(isElse) && al_truthy(hasDef))) {
        return xarCppRenderSwitchClausesOpt(null, mode, lvl, env, stbl, hasDef, multiRet, hitVar, emitBreakDef, acc);
      } else {
        const lbl = (
          al_truthy(isElse)
            ? (pad + "default: {\n")
            : (xarCppSwitchCaseLabels(keys, pad, null) + pad + "{\n")
        );
        const mark = ((hitVar === null) ? "" : (pad1 + hitVar + " = true;\n"));
        const bstr = xarCppRenderStmts(body, mode, al_wrap((lvl + 1n)), env, stbl, multiRet, null);
        const brk = (al_equal(mode, "void") ? (pad1 + "break;\n") : "");
        const arm = (lbl + mark + bstr + brk + pad + "}\n");
        return xarCppRenderSwitchClausesOpt((al_truthy(isElse) ? null : rem), mode, lvl, env, stbl, (al_truthy(hasDef) ? hasDef : isElse), multiRet, hitVar, emitBreakDef, cons(arm, acc));
      }
    }
  }
}

/** Build an `||`-joined C++20 equality test comparing `kv` against each non-integer `case` key. */
export function xarCppCaseIfCond(kv: unknown, keys: unknown, acc: unknown): unknown {
  if ((!pairp(keys))) {
    return stringJoin(reverse(acc), " || ");
  } else {
    return xarCppCaseIfCond(kv, tail(keys), cons(("al_equal(" + kv + ", " + xarCppRenderQuote(head(keys)) + ")"), acc));
  }
}

/** Emit C++20 `if / else if / else` arms for `(case ...)` forms with symbol, string, or mixed keys. */
export function xarCppRenderCaseIfClauses(kv: unknown, clauses: unknown, mode: unknown, lvl: unknown, env: unknown, stbl: unknown, isFirst: unknown, multiRet: unknown, acc: unknown): unknown {
  if ((!pairp(clauses))) {
    if ((!(al_equal(mode, "void")))) {
      const pad = xarCppIndent(lvl);
      const tail_2 = (
        al_truthy(isFirst)
          ? xarCppEmitNilFallback(mode, lvl, env, stbl, multiRet)
          : (pad + "} else {\n" + xarCppEmitNilFallback(mode, al_wrap((lvl + 1n)), env, stbl, multiRet) + pad + "}\n")
      );
      return bytesConcat(reverse(cons(tail_2, acc)));
    } else if (al_truthy(isFirst)) {
      return bytesConcat(reverse(acc));
    } else {
      return bytesConcat(reverse(cons((xarCppIndent(lvl) + "}\n"), acc)));
    }
  } else {
    const cl = head(clauses);
    const rem = tail(clauses);
    if ((!pairp(cl))) {
      return xarCppRenderCaseIfClauses(kv, rem, mode, lvl, env, stbl, isFirst, multiRet, acc);
    } else {
      const kpat = head(cl);
      const body = ((tail(cl) === null) ? [null] : tail(cl));
      const isElse = xarCaseDefaultP(kpat);
      const pad = xarCppIndent(lvl);
      const keys = (al_truthy(isElse) ? null : xarCaseKeys(kpat));
      if (((!al_truthy(isElse)) && (keys === null))) {
        return xarCppRenderCaseIfClauses(kv, rem, mode, lvl, env, stbl, isFirst, multiRet, acc);
      } else if (al_truthy(isElse)) {
        if (al_truthy(isFirst)) {
          return bytesConcat(reverse(cons(xarCppRenderStmts(body, mode, lvl, env, stbl, multiRet, null), acc)));
        } else {
          const hdr = (pad + "} else {\n");
          const bstr = xarCppRenderStmts(body, mode, al_wrap((lvl + 1n)), env, stbl, multiRet, null);
          return bytesConcat(reverse(cons((pad + "}\n"), cons(bstr, cons(hdr, acc)))));
        }
      } else {
        const cstr = xarCppCaseIfCond(kv, keys, null);
        const hdr = (pad + (al_truthy(isFirst) ? "if (" : "} else if (") + cstr + ") {\n");
        const bstr = xarCppRenderStmts(body, mode, al_wrap((lvl + 1n)), env, stbl, multiRet, null);
        return xarCppRenderCaseIfClauses(kv, rem, mode, lvl, env, stbl, null, multiRet, cons(bstr, cons(hdr, acc)));
      }
    }
  }
}

/** Check whether a `case` key expression is statically known to have a C++20 integral type (no `al_is_int` runtime guard needed). */
export function xarCppStaticIntKeyP(key: unknown, kstr: unknown, env: unknown, stbl: unknown): unknown {
  if (numberp(key)) {
    return true;
  } else if ((symbolp(key) && (!(stbl === null)))) {
    const lt = xarCppResolveAlias((stbl.get(("__cpp_ltype_" + kstr)) ?? null), env, stbl);
    return (
      al_equal(lt, "int64_t") ||
      (
        al_equal(lt, "int32_t") ||
        (al_equal(lt, "uint32_t") || (al_equal(lt, "uint64_t") || al_equal(lt, "uint8_t")))
      )
    );
  } else {
    return null;
  }
}

/** Render `(case ...)` as a native C++20 `switch` for integer keys (guarded by `al_is_int` on dynamic `AlVal` keys) or `if`/`else if`. */
export function xarCppRenderCaseStmt(key: unknown, clauses: unknown, mode: unknown, lvl: unknown, env: unknown, stbl: unknown, multiRet: unknown): unknown {
  const pad = xarCppIndent(lvl);
  const pad1 = xarCppIndent(al_wrap((lvl + 1n)));
  const kstr = xarIndentCont(xarCppRenderExpr(key, env, stbl), pad);
  const [kv, env2] = xarCppEnvAlloc(sym("xar_case_k"), env);
  if (al_truthy(xarCppCaseAllIntP(clauses, new Map(), null))) {
    if (al_truthy(xarCppStaticIntKeyP(key, kstr, env, stbl))) {
      return (pad + "const auto " + kv + " = " + kstr + ";\n" + pad + "switch (al_int(" + kv + ")) {\n" + xarCppRenderSwitchClausesOpt(clauses, mode, al_wrap((lvl + 1n)), env2, stbl, null, multiRet, null, null, null) + pad + "}\n");
    } else {
      const [intCls, hasDef, defBody] = xarCppSplitCaseDefault(clauses, null);
      if (al_equal(mode, "void")) {
        if (al_truthy(hasDef)) {
          const [hv, env3] = xarCppEnvAlloc(sym("xar_case_hit"), env2);
          return (pad + "const auto " + kv + " = " + kstr + ";\n" + pad + "bool " + hv + " = false;\n" + pad + "if (al_is_int(" + kv + ")) {\n" + pad1 + "switch (al_int(" + kv + ")) {\n" + xarCppRenderSwitchClausesOpt(intCls, mode, al_wrap((lvl + 2n)), env3, stbl, true, multiRet, hv, true, null) + pad1 + "}\n" + pad + "}\n" + pad + "if (!" + hv + ") {\n" + xarCppRenderStmts(defBody, mode, al_wrap((lvl + 1n)), env3, stbl, multiRet, null) + pad + "}\n");
        } else {
          return (pad + "const auto " + kv + " = " + kstr + ";\n" + pad + "if (al_is_int(" + kv + ")) {\n" + pad1 + "switch (al_int(" + kv + ")) {\n" + xarCppRenderSwitchClausesOpt(intCls, mode, al_wrap((lvl + 2n)), env2, stbl, true, multiRet, null, true, null) + pad1 + "}\n" + pad + "}\n");
        }
      } else {
        return (pad + "const auto " + kv + " = " + kstr + ";\n" + pad + "if (al_is_int(" + kv + ")) {\n" + pad1 + "switch (al_int(" + kv + ")) {\n" + xarCppRenderSwitchClausesOpt(intCls, mode, al_wrap((lvl + 2n)), env2, stbl, true, multiRet, null, true, null) + pad1 + "}\n" + pad + "}\n" + (
          al_truthy(hasDef)
            ? xarCppRenderStmts(defBody, mode, lvl, env2, stbl, multiRet, null)
            : xarCppEmitNilFallback(mode, lvl, env2, stbl, multiRet)
        ));
      }
    }
  } else {
    return (pad + "const auto " + kv + " = " + kstr + ";\n" + xarCppRenderCaseIfClauses(kv, clauses, mode, lvl, env2, stbl, true, multiRet, null));
  }
}

/** Render `(match ...)` in C++20 by binding the scrutinee once by value (`const auto`) and emitting `std::get_if`/`al_get_if` chains. */
export function xarCppRenderMatchStmt(scrut: unknown, clauses: unknown, mode: unknown, lvl: unknown, env: unknown, stbl: unknown, multiRet: unknown): unknown {
  const pad = xarCppIndent(lvl);
  const sstr = xarIndentCont(xarCppRenderExpr(scrut, env, stbl), pad);
  const isAdt = xarMatchAdtInP(clauses, env, stbl);
  const [mv, env2] = xarCppEnvAlloc(sym("xar_m"), env);
  const slt = ((symbolp(scrut) && (!(stbl === null))) ? (stbl.get(("__cpp_ltype_" + sstr)) ?? null) : null);
  const stbl1 = (stringp(slt) ? mapPut(stbl, ("__cpp_ltype_" + mv), slt) : stbl);
  const stbl2 = (
    ((!(stbl1 === null)) && al_truthy(xarCppExprIsListP(scrut, env, stbl)))
      ? mapPut(stbl1, ("__cpp_is_list_" + mv), true)
      : stbl1
  );
  const mstr = xarCppRenderMatchClauses(mv, clauses, mode, lvl, env2, stbl2, isAdt, multiRet);
  const bindS = (
    (!(al_truthy(xarStrContainsP(mstr, mv))))
      ? (pad + "(void)(" + sstr + ");\n")
      : (pad + "const auto " + mv + " = " + sstr + ";\n")
  );
  return (bindS + mstr);
}

/** Render `(recv-match ...)` in C++20 using `al_recv()` or `al_recv_timeout(...)`. */
export function xarCppRenderRecvMatchStmt(clauses: unknown, mode: unknown, lvl: unknown, env: unknown, stbl: unknown, multiRet: unknown): unknown {
  const [pcls, hasAfter, toE, abody] = xarSplitRecvClauses(clauses, null);
  const pad = xarCppIndent(lvl);
  const isAdt = xarMatchAdtInP(pcls, env, stbl);
  if ((!al_truthy(hasAfter))) {
    const [mv, env2] = xarCppEnvAlloc(sym("xar_msg"), env);
    return (pad + "const auto " + mv + " = al_recv(); // recv-match\n" + (
      (pcls === null)
        ? xarCppEmitNilFallback(mode, lvl, env, stbl, multiRet)
        : xarCppRenderMatchClauses(mv, pcls, mode, lvl, env2, stbl, isAdt, multiRet)
    ));
  } else {
    const [msgv, env1] = xarCppEnvAlloc(sym("xar_msg"), env);
    const [mv, env2] = xarCppEnvAlloc(sym("xar_m"), env1);
    const tstr = xarCppRenderExpr(toE, env, stbl);
    const pad1 = xarCppIndent(al_wrap((lvl + 1n)));
    const astr = xarCppRenderStmts(abody, mode, al_wrap((lvl + 1n)), env1, stbl, multiRet, null);
    const mstr = (
      (pcls === null)
        ? xarCppEmitNilFallback(mode, al_wrap((lvl + 1n)), env, stbl, multiRet)
        : xarCppRenderMatchClauses(mv, pcls, mode, al_wrap((lvl + 1n)), env2, stbl, isAdt, multiRet)
    );
    return (pad + "const auto " + msgv + " = al_recv_timeout(" + tstr + "); // recv-match\n" + pad + "if (al_is_null(" + msgv + ")) {\n" + astr + pad + "} else {\n" + ((pcls === null) ? "" : (pad1 + "const auto " + mv + " = al_at_c<1>(" + msgv + ");\n")) + mstr + pad + "}\n");
  }
}

/** Render a sequence of Alien body forms into C++20 statements in `ret`, `ret-typed`, or `void` mode. */
export function xarCppRenderStmts(stmts: unknown, mode: unknown, lvl: unknown, env: unknown, stbl: unknown, multiRet: unknown, acc: unknown): unknown {
  if ((!pairp(stmts))) {
    return bytesConcat(reverse(cons(xarCppEmitNilFallback(mode, lvl, env, stbl, multiRet), acc)));
  } else {
    const cur = head(stmts);
    const rem = tail(stmts);
    if (pairp(rem)) {
      const s1 = (
        al_truthy(xarStmtNeedsBlockP(cur, true))
          ? (() => {
            const pad = xarCppIndent(lvl);
            return (pad + "{\n" + xarCppRenderStmts([cur], "void", al_wrap((lvl + 1n)), env, stbl, null, null) + pad + "}\n");
          })()
          : xarCppRenderStmts([cur], "void", lvl, env, stbl, null, null)
      );
      return xarCppRenderStmts(rem, mode, lvl, env, stbl, multiRet, cons(s1, acc));
    } else if ((pairp(cur) && symbolp(head(cur)))) {
      const hn = al_str(head(cur));
      const args = tail(cur);
      if (al_equal(hn, "progn")) {
        if ((args === null)) {
          return bytesConcat(reverse(cons(xarCppEmitNilFallback(mode, lvl, env, stbl, multiRet), acc)));
        } else {
          return xarCppRenderStmts(args, mode, lvl, env, stbl, multiRet, acc);
        }
      } else if (al_equal(hn, "with-arena")) {
        const pad = xarCppIndent(lvl);
        const cbody = ((args === null) ? [null] : args);
        return bytesConcat(
          reverse(
            cons(
              (pad + "// with-arena\n" + xarCppRenderStmts(cbody, mode, lvl, env, stbl, multiRet, null)),
              acc
            )
          )
        );
      } else if ((al_truthy(xarStrEq2(hn, "let", "par-let")) && pairp(args))) {
        const bnds = head(args);
        const body = ((tail(args) === null) ? [null] : tail(args));
        const isPar = al_equal(hn, "par-let");
        const pad = xarCppIndent(lvl);
        if ((!al_truthy(xarProperListP(bnds)))) {
          return xarCppRenderStmts(body, mode, lvl, env, stbl, multiRet, acc);
        } else {
          const [pbnds, env2, stbl2] = xarCppLetPrepLoop(bnds, body, env, env, stbl, null);
          const cmt = (al_truthy(isPar) ? (pad + "// par-let\n") : "");
          const bstr = (cmt + xarCppEmitLetBnds(pbnds, lvl, null));
          return xarCppRenderStmts(body, mode, lvl, env2, stbl2, multiRet, cons(bstr, acc));
        }
      } else if ((al_equal(hn, "let*") && pairp(args))) {
        const bnds = head(args);
        const body = ((tail(args) === null) ? [null] : tail(args));
        if ((!al_truthy(xarProperListP(bnds)))) {
          return xarCppRenderStmts(body, mode, lvl, env, stbl, multiRet, acc);
        } else {
          const [env2, stbl2, bstr] = xarCppLetstarEmitLoop(bnds, body, lvl, env, stbl, null);
          return xarCppRenderStmts(body, mode, lvl, env2, stbl2, multiRet, cons(bstr, acc));
        }
      } else if ((al_truthy(xarStrEq2(hn, "mv-let", "bind")) && pairp(args) && pairp(tail(args)))) {
        const vars = head(args);
        const prod = head(tail(args));
        const body = ((tail(tail(args)) === null) ? [null] : tail(tail(args)));
        const [env2, stbl2, bstr] = xarCppEmitMvlet(vars, prod, lvl, env, stbl);
        return xarCppRenderStmts(body, mode, lvl, env2, stbl2, multiRet, cons(bstr, acc));
      } else if (al_equal(hn, "if")) {
        const n = xarProperListLen(args);
        if ((n < 2n)) {
          return bytesConcat(reverse(cons(xarCppEmitNilFallback(mode, lvl, env, stbl, multiRet), acc)));
        } else {
          const tst = head(args);
          const thn = head(tail(args));
          const els = ((n >= 3n) ? head(tail(tail(args))) : null);
          const s = xarCppRenderIfChain(tst, thn, els, mode, lvl, env, stbl, true, multiRet, null);
          return bytesConcat(reverse(cons(s, acc)));
        }
      } else if (al_equal(hn, "cond")) {
        return bytesConcat(reverse(cons(xarCppRenderCondChain(args, mode, lvl, env, stbl, true, multiRet, null), acc)));
      } else if (al_equal(hn, "->>")) {
        return xarCppRenderStmts([xarDesugarThread(args, env)], mode, lvl, env, stbl, multiRet, acc);
      } else if ((al_equal(hn, "case") && pairp(args))) {
        return bytesConcat(reverse(cons(xarCppRenderCaseStmt(head(args), tail(args), mode, lvl, env, stbl, multiRet), acc)));
      } else if ((al_equal(hn, "match") && pairp(args))) {
        return bytesConcat(reverse(cons(xarCppRenderMatchStmt(head(args), tail(args), mode, lvl, env, stbl, multiRet), acc)));
      } else if ((al_equal(hn, "recv-match") && pairp(args))) {
        return bytesConcat(reverse(cons(xarCppRenderRecvMatchStmt(args, mode, lvl, env, stbl, multiRet), acc)));
      } else if (al_equal(hn, "error")) {
        const pad = xarCppIndent(lvl);
        const vals = xarCppRenderExprList(args, env, stbl, null);
        const argS = al_list_head_or(vals, "\"error\"");
        return bytesConcat(reverse(cons((pad + "throw std::runtime_error(al_str(" + argS + "));\n"), acc)));
      } else if ((al_equal(hn, "setq") && (xarProperListLen(args) === 2n) && symbolp(head(args)))) {
        const pad = xarCppIndent(lvl);
        const vnm = xarCppEnvLookup(al_str(head(args)), env, stbl);
        const val = xarIndentCont(xarCppRenderExpr(head(tail(args)), env, stbl), pad);
        const asgn = (pad + vnm + " = " + val + ";\n");
        const tail_2 = (al_equal(mode, "void") ? "" : (pad + "return " + vnm + ";\n"));
        return bytesConcat(reverse(cons((asgn + tail_2), acc)));
      } else if ((al_equal(hn, "while") && pairp(args))) {
        const pad = xarCppIndent(lvl);
        const cstr = xarIndentCont(xarCppStripOuterParens(xarCppRenderCond(head(args), env, stbl)), pad);
        const bstr = xarCppRenderStmts(tail(args), "void", al_wrap((lvl + 1n)), env, stbl, null, null);
        const loopS = (pad + "while (" + cstr + ") {\n" + bstr + pad + "}\n");
        const tail_2 = (al_equal(mode, "void") ? "" : xarCppEmitNilFallback(mode, lvl, env, stbl, multiRet));
        return bytesConcat(reverse(cons((loopS + tail_2), acc)));
      } else if (al_equal(hn, "catch-return")) {
        const pad = xarCppIndent(lvl);
        const cap = xarCppCapRef(stbl);
        const cbody = ((args === null) ? [null] : args);
        const stblAny = mapPut(xarCppStblInFn(stbl), "__cpp_cur_ret_ty", null);
        const bstr = xarCppRenderStmts(cbody, "ret", al_wrap((lvl + 1n)), env, stblAny, null, null);
        const call = ("al_catch_return(" + cap + "() -> AlVal {\n" + bstr + pad + "})");
        return bytesConcat(reverse(cons(xarCppEmitRetStr(call, mode, lvl, multiRet), acc)));
      } else if (al_equal(hn, "return-val")) {
        const pad = xarCppIndent(lvl);
        const vstr = ((args === null) ? "nullptr" : xarIndentCont(xarCppRenderExpr(head(args), env, stbl), pad));
        return bytesConcat(reverse(cons((pad + "al_return_val(" + vstr + ");\n"), acc)));
      } else if (al_equal(hn, "values")) {
        const rtyCur = (
          ((!al_truthy(multiRet)) || (stbl === null))
            ? null
            : xarCppResolveAlias((stbl.get("__cpp_cur_ret_ty") ?? null), env, stbl)
        );
        const tupEts = xarCppTupleElemTys(rtyCur);
        const vals = (
          (al_truthy(multiRet) && (!(tupEts === null)))
            ? xarCppRenderTupleArgs(args, tupEts, env, stbl, null)
            : xarCppRenderExprList(args, env, stbl, null)
        );
        const n = xarProperListLen(vals);
        const pad = xarCppIndent(lvl);
        if (al_equal(mode, "void")) {
          return bytesConcat(reverse(cons((pad + "(void)al_values(" + xarIndentCont(stringJoin(vals, ", "), pad) + ");\n"), acc)));
        } else if ((n === 0n)) {
          return bytesConcat(reverse(cons(xarCppEmitNilFallback(mode, lvl, env, stbl, multiRet), acc)));
        } else if ((n === 1n)) {
          return bytesConcat(reverse(cons((pad + "return " + xarIndentCont(head(vals), pad) + ";\n"), acc)));
        } else if (al_truthy(multiRet)) {
          return bytesConcat(reverse(cons((pad + "return std::make_tuple(" + xarIndentCont(stringJoin(vals, ", "), pad) + ");\n"), acc)));
        } else {
          return bytesConcat(reverse(cons((pad + "return al_values(" + xarIndentCont(stringJoin(vals, ", "), pad) + ");\n"), acc)));
        }
      } else {
        const estr = (
          al_equal(mode, "void")
            ? xarCppRenderExpr(cur, env, stbl)
            : xarCppRenderRetExpr(cur, env, stbl)
        );
        return bytesConcat(reverse(cons(xarCppEmitRetStr(estr, mode, lvl, multiRet), acc)));
      }
    } else {
      const estr = (
        al_equal(mode, "void")
          ? xarCppRenderExpr(cur, env, stbl)
          : xarCppRenderRetExpr(cur, env, stbl)
      );
      return bytesConcat(reverse(cons(xarCppEmitRetStr(estr, mode, lvl, multiRet), acc)));
    }
  }
}

/** Extract raw parameter name strings matching `xar-cpp-bind-params-loop` order (its `&rest` tail binds one name, macro or not) for unused-parameter detection. */
export function xarCppRawParamNamesLoop(ps: unknown, isMacro: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else if ((pairp(ps) && symbolp(head(ps)) && al_equal(stringDowncase(al_str(head(ps))), "&rest"))) {
    if (pairp(tail(ps))) {
      const [sym_2, _ht, _ty, _hp, _pr] = xarSplitTypedParam(head(tail(ps)));
      return reverse(cons((symbolp(sym_2) ? al_str(sym_2) : "_"), acc));
    } else {
      return reverse(acc);
    }
  } else if (pairp(ps)) {
    const [sym_2, _ht, _ty, _hp, _pr] = xarSplitTypedParam(head(ps));
    return xarCppRawParamNamesLoop(tail(ps), isMacro, cons((symbolp(sym_2) ? al_str(sym_2) : "_"), acc));
  } else if (symbolp(ps)) {
    return reverse(cons(al_str(ps), acc));
  } else {
    return reverse(acc);
  }
}

/** Check whether any type expression in a list mentions a template parameter in `tpset`. */
export function xarTyListMentionsTpsetP(xs: unknown, tpset: unknown): boolean {
  if ((!pairp(xs))) {
    return null;
  } else if (al_truthy(xarTyMentionsTpsetP(head(xs), tpset))) {
    return true;
  } else {
    return xarTyListMentionsTpsetP(tail(xs), tpset);
  }
}

/**
 * Check whether a raw type expression mentions any template type parameter in `tpset`, used by
 * C++20 to wrap generic `std::function<...>` parameters in `std::type_identity_t<...>` so lambdas
 * do not block template argument deduction.
 */
export function xarTyMentionsTpsetP(ty: unknown, tpset: unknown): boolean {
  if ((tpset === null)) {
    return null;
  } else if (symbolp(ty)) {
    const [_isb, nm] = xarStripBang(stringDowncase(al_str(ty)));
    return al_bool(tpset.has(nm));
  } else if ((pairp(ty) && symbolp(head(ty)))) {
    const [_isb, hn] = xarStripBang(stringDowncase(al_str(head(ty))));
    if (al_truthy(xarStrEq2(hn, "fn", "function"))) {
      const args = tail(ty);
      return al_or(
        (pairp(args) ? xarTyListMentionsTpsetP(head(args), tpset) : null),
        () => (pairp(args) ? (pairp(tail(args)) ? xarTyMentionsTpsetP(head(tail(args)), tpset) : null) : null)
      );
    } else {
      return xarTyListMentionsTpsetP(tail(ty), tpset);
    }
  } else if (pairp(ty)) {
    return xarTyListMentionsTpsetP(ty, tpset);
  } else {
    return null;
  }
}

/**
 * Render a C++20 parameter type, wrapping `std::function<...>` in `std::type_identity_t<...>` when
 * it references an enclosing template parameter so callers can pass lambdas directly.
 */
export function xarCppRenderParamType(ty: unknown, kw: unknown, env: unknown, stbl: unknown): string {
  if (al_truthy(xarT21BorTypeP(ty))) {
    return xarT21BorViewCpp(ty, kw, env, stbl);
  } else {
    const base = xarCppRenderType(ty, kw, env, stbl);
    const tpset = xarEffTpset(null, stbl);
    if ((al_truthy(xarTyIsFnP(ty)) && (!(tpset === null)) && al_truthy(xarTyMentionsTpsetP(ty, tpset)))) {
      return ("std::type_identity_t<" + base + ">");
    } else {
      return base;
    }
  }
}

/** Record rendered C++20 parameter types in `stbl` so `match` knows static `std::variant` and struct scrutinees. */
export function xarCppRecordParamTypes(pnames: unknown, ptypes: unknown, stbl: unknown): unknown {
  if (((pnames === null) || (ptypes === null))) {
    return stbl;
  } else {
    const nm = head(pnames);
    const ty = head(ptypes);
    return xarCppRecordParamTypes(tail(pnames), tail(ptypes), (
      (stringp(ty) && (!(al_equal(nm, "_"))))
        ? (
          (al_equal(ty, "AlVal") || al_equal(ty, "auto"))
            ? mapPut(stbl, ("__cpp_vty_" + nm), ty)
            : mapPut(mapPut(stbl, ("__cpp_ltype_" + nm), ty), ("__cpp_vty_" + nm), ty)
        )
        : stbl
    ));
  }
}

/** Record which bound parameters have static Alien `list` types (including `&rest` tails) so `(null xs)` distinguishes empty lists from empty vectors. */
export function xarCppRecordParamLists(pnames: unknown, rawParams: unknown, isMacro: unknown, env: unknown, stbl: unknown): unknown {
  if (((pnames === null) || (rawParams === null))) {
    return stbl;
  } else if ((pairp(rawParams) &&
    symbolp(head(rawParams)) &&
    al_equal(stringDowncase(al_str(head(rawParams))), "&rest"))) {
    const nm = head(pnames);
    if (al_equal(nm, "_")) {
      return stbl;
    } else {
      return mapPut(stbl, ("__cpp_is_list_" + nm), true);
    }
  } else if (pairp(rawParams)) {
    const [_sym, hasTy, ty, _hp, _pr] = xarSplitTypedParam(head(rawParams));
    const nm = head(pnames);
    const st2 = (
      ((!(al_equal(nm, "_"))) && al_truthy(hasTy) && al_truthy(xarCppAlienTyIsListP(ty, env, stbl)))
        ? mapPut(stbl, ("__cpp_is_list_" + nm), true)
        : stbl
    );
    return xarCppRecordParamLists(tail(pnames), tail(rawParams), isMacro, env, st2);
  } else if ((symbolp(rawParams) && al_truthy(isMacro))) {
    const nm = head(pnames);
    if (al_equal(nm, "_")) {
      return stbl;
    } else {
      return mapPut(stbl, ("__cpp_is_list_" + nm), true);
    }
  } else {
    return stbl;
  }
}

/**
 * Format bound parameter names and C++20 types for forward prototypes, collecting a variadic `&rest`
 * tail into one `const std::vector<T>& nm` parameter (`T` is `AlVal` when the tail is untyped) and
 * emitting unnamed types for `_`.
 */
export function xarCppFmtParams(pnames: unknown, ptypes: unknown, hasRest: unknown, acc: unknown): unknown {
  if ((pnames === null)) {
    return stringJoin(reverse(acc), ", ");
  } else {
    const nm = head(pnames);
    const ty = head(ptypes);
    const isLast = al_bool((tail(pnames) === null));
    const restTy = (((ty === null) || al_equal(ty, "auto")) ? "AlVal" : ty);
    const entry = ((al_truthy(hasRest) && al_truthy(isLast)) ? ("const std::vector<" + restTy + ">&" + (al_equal(nm, "_") ? "" : (" " + nm))) : (al_equal(nm, "_") ? ty : (ty + " " + nm)));
    return xarCppFmtParams(tail(pnames), tail(ptypes), hasRest, cons(entry, acc));
  }
}

/** Format parameter declarations for function/lambda definitions, marking unused parameters `[[maybe_unused]]` for `-Werror=unused-parameter` and keeping the typed `&rest` element type the prototype declares. */
export function xarCppFmtParamsDefLoop(pnames: unknown, ptypes: unknown, raws: unknown, hasRest: unknown, usedSyms: unknown, acc: unknown): unknown {
  if ((pnames === null)) {
    return stringJoin(reverse(acc), ", ");
  } else {
    const nm = head(pnames);
    const ty = head(ptypes);
    const raw = (pairp(raws) ? head(raws) : "_");
    const remR = (pairp(raws) ? tail(raws) : null);
    const isLast = al_bool((tail(pnames) === null));
    const restTy = (((ty === null) || al_equal(ty, "auto")) ? "AlVal" : ty);
    const isUnused = (
      al_bool((!(al_equal(nm, "_")))) &&
      (al_bool((!(usedSyms === null))) && al_bool((!usedSyms.has(raw))))
    );
    const mu = (al_truthy(isUnused) ? "[[maybe_unused]] " : "");
    const elideWild = (al_equal(nm, "_") && (al_bool((usedSyms === null)) || al_bool((!usedSyms.has(raw)))));
    const entry = ((al_truthy(hasRest) && al_truthy(isLast)) ? ((al_truthy(elideWild) ? "" : mu) + "const std::vector<" + restTy + ">&" + (al_truthy(elideWild) ? "" : (" " + nm))) : (al_truthy(elideWild) ? ty : (mu + ty + " " + nm)));
    return xarCppFmtParamsDefLoop(tail(pnames), tail(ptypes), remR, hasRest, usedSyms, cons(entry, acc));
  }
}

/** Format function or lambda definition parameters with `[[maybe_unused]]` on parameters absent from `used-syms`. */
export function xarCppFmtParamsDef(pnames: unknown, ptypes: unknown, rawParams: unknown, hasRest: unknown, usedSyms: unknown, isMacro: unknown): unknown {
  const raws = xarCppRawParamNamesLoop(rawParams, isMacro, null);
  return xarCppFmtParamsDefLoop(pnames, ptypes, raws, hasRest, usedSyms, null);
}

/** Inspect a list of `cond`/`case`/`match` clauses for a multi-value `(values ...)` tail arity >= 2. */
export function xarCppClausesValuesArity(clauses: unknown, isMatch: unknown): unknown {
  if ((!pairp(clauses))) {
    return 0n;
  } else {
    const cl = head(clauses);
    const a = ((!pairp(cl)) ? 0n : (al_truthy(isMatch) ? (() => {
      const [_p, _hg, _g, b] = xarSplitMatchClause(cl);
      return xarCppBodyValuesArity(b);
    })() : (pairp(tail(cl)) ? xarCppBodyValuesArity(tail(cl)) : 0n)));
    if ((a >= 2n)) {
      return a;
    } else {
      return xarCppClausesValuesArity(tail(clauses), isMatch);
    }
  }
}

/** Inspect a single expression in tail position to infer multi-return `(values ...)` arity (including `cond`/`case`/`match`). */
export function xarCppExprValuesArity(e: unknown): unknown {
  if ((!(pairp(e) && symbolp(head(e))))) {
    return 0n;
  } else {
    const hn = al_str(head(e));
    const args = tail(e);
    if (al_equal(hn, "values")) {
      return xarProperListLen(args);
    } else if ((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let"))) {
      if ((pairp(args) && pairp(tail(args)))) {
        return xarCppBodyValuesArity(tail(args));
      } else {
        return 0n;
      }
    } else if ((al_equal(hn, "mv-let") || al_equal(hn, "bind"))) {
      if ((pairp(args) && pairp(tail(args)) && pairp(tail(tail(args))))) {
        return xarCppBodyValuesArity(tail(tail(args)));
      } else {
        return 0n;
      }
    } else if ((al_equal(hn, "progn") || al_equal(hn, "with-arena"))) {
      return xarCppBodyValuesArity(args);
    } else if ((al_equal(hn, "if") && (xarProperListLen(args) >= 2n))) {
      const a1 = xarCppExprValuesArity(head(tail(args)));
      if ((a1 >= 2n)) {
        return a1;
      } else if (pairp(tail(tail(args)))) {
        return xarCppExprValuesArity(head(tail(tail(args))));
      } else {
        return 0n;
      }
    } else if (al_equal(hn, "cond")) {
      return xarCppClausesValuesArity(args, null);
    } else if ((al_equal(hn, "case") && pairp(args))) {
      return xarCppClausesValuesArity(tail(args), null);
    } else if ((al_equal(hn, "match") && pairp(args))) {
      return xarCppClausesValuesArity(tail(args), true);
    } else {
      return 0n;
    }
  }
}

/** Render the prototype line for a C++20 function or macro, using concrete `std::tuple<AlVal, ...>` (never deduced `auto`) for inferred multi-return. */
export function xarCppRenderDefunProto(form: unknown, kindTag: unknown, env0: unknown, stbl: unknown): unknown {
  const [_fnSym, fnRaw, tparams0] = xarSplitFnHdr(head(tail(form)));
  const [tparamsAll, evars] = xarPartitionTparams(tparams0);
  const lenvs = xarT12LenTparams(form, tparamsAll);
  const tparams = xarT12StripLenTps(tparamsAll, lenvs, null);
  const params = head(tail(tail(form)));
  const rest = tail(tail(tail(form)));
  const kw = xarEnvKw(env0);
  const cm = xarEnvCurmod(env0);
  const fnName = xarCppFnNameFor(fnRaw, cm, kw);
  const modCtx = xarEnvToModCtx(env0);
  if ((!((params === null) || pairp(params) || symbolp(params)))) {
    return "";
  } else {
    const [tvars, tpset0] = xarCppDisambigTparams(tparams, kw, env0, stbl, null);
    const tpset = xarT12TpsetWithLens(tpset0, lenvs);
    const bounds = xarTparamBounds(tparams, xarHdrConstraints(head(tail(form))), null);
    const evset = ((evars === null) ? null : xarTparamStrsToSet(evars, new Map()));
    const stblTp = xarStblWithEvset(xarStblWithTpset(stbl, tpset), evset);
    const tdecl = ((!(xarT15Where(head(tail(form))) === null)) ? xarT15CppTparamsDecl(head(tail(form)), tvars, bounds, env0, stblTp, kw, tpset) : (al_truthy(xarAnyBoundsP(bounds)) ? xarCppTparamsDeclB(tvars, bounds, env0, stbl, kw, null, null) : xarCppFmtTparamsDeclOpts(tvars, true, null)));
    const [hasRet, rawRet, _hc, _cs, _rq, _en, _dc, body] = xarSplitDefunPartsEv(rest, evset);
    const [retTyExpr, _hrp, _rpred] = (
  al_truthy(hasRet)
    ? xarSplitRetRefinementTp(rawRet, stblTp, tpset, modCtx)
    : [null, null, null]
);
    const [pnames, ptypes, hasRest, _pr, _up, env1] = xarCppBindParams(params, al_equal(kindTag, "macro"), env0, stblTp);
    const inferredMv = (al_truthy(hasRet) ? 0n : xarCppBodyValuesArity(body));
    const retAnn = (al_truthy(hasRet) ? xarCppRenderRetTypeTp(retTyExpr, kw, env1, stblTp, tpset) : ((inferredMv >= 2n) ? xarCppTupleAlvalLoop(inferredMv, null) : "AlVal"));
    const pstr = xarCppFmtParams(pnames, ptypes, hasRest, null);
    return (tdecl + "[[nodiscard]] " + retAnn + " " + fnName + "(" + pstr + ");\n");
  }
}

/** Collect non-quoted symbols inside a quasiquote template matching `want` (or all when `want` is `nil`), skipping leaf atoms inline. */
export function xarCppCollectQqRefsIn(expr: unknown, depth: unknown, want: unknown, acc: unknown): unknown {
  if ((!pairp(expr))) {
    return acc;
  } else {
    const a = head(expr);
    if ((symbolp(a) &&
      (al_eq(a, sym("unquote")) || al_eq(a, sym("unquote-splicing"))) &&
      pairp(tail(expr)))) {
      if ((depth === 1n)) {
        return xarCppCollectFormRefsIn(head(tail(expr)), want, acc);
      } else {
        return xarCppCollectQqRefsIn(head(tail(expr)), al_wrap((depth - 1n)), want, acc);
      }
    } else if ((symbolp(a) && al_eq(a, sym("quasiquote")) && pairp(tail(expr)))) {
      return xarCppCollectQqRefsIn(head(tail(expr)), al_wrap((depth + 1n)), want, acc);
    } else if (pairp(a)) {
      return xarCppCollectQqRefsIn(tail(expr), depth, want, xarCppCollectQqRefsIn(a, depth, want, acc));
    } else {
      return xarCppCollectQqRefsIn(tail(expr), depth, want, acc);
    }
  }
}

/** Single-pass filtered symbol collector inserting referenced symbols matching `want` (or all when `nil`) into `acc`, handling leaf atoms inline. */
export function xarCppCollectFormRefsIn(expr: unknown, want: unknown, acc: unknown): unknown {
  if (pairp(expr)) {
    const a = head(expr);
    if (symbolp(a)) {
      if (al_eq(a, sym("quote"))) {
        return acc;
      } else if (al_eq(a, sym("quasiquote"))) {
        if (pairp(tail(expr))) {
          return xarCppCollectQqRefsIn(head(tail(expr)), 1n, want, acc);
        } else {
          return acc;
        }
      } else {
        const s = al_str(a);
        const acc1 = ((((want === null) || want.has(s)) && (!acc.has(s))) ? mapPut(acc, s, true) : acc);
        return xarCppCollectFormRefsIn(tail(expr), want, acc1);
      }
    } else if (pairp(a)) {
      return xarCppCollectFormRefsIn(tail(expr), want, xarCppCollectFormRefsIn(a, want, acc));
    } else {
      return xarCppCollectFormRefsIn(tail(expr), want, acc);
    }
  } else if (symbolp(expr)) {
    const s = al_str(expr);
    if ((((want === null) || want.has(s)) && (!acc.has(s)))) {
      return mapPut(acc, s, true);
    } else {
      return acc;
    }
  } else {
    return acc;
  }
}

/** Single-pass symbol collector inserting every referenced symbol name in `expr` into HAMT set `acc` (O(|expr|)). */
export function xarCppCollectFormRefs(expr: unknown, acc: unknown): unknown {
  return xarCppCollectFormRefsIn(expr, null, acc);
}

/** Fused single-pass AST walk collecting both `(setq sym ...)` targets and referenced symbols in `want` (when non-nil). */
export function xarCppCollectMutsAndUsed(expr: unknown, want: unknown, muts: unknown, used: unknown): unknown {
  if (pairp(expr)) {
    const a = head(expr);
    if (symbolp(a)) {
      if (al_eq(a, sym("quote"))) {
        return [muts, used];
      } else if (al_eq(a, sym("quasiquote"))) {
        if (((!(want === null)) && pairp(tail(expr)))) {
          return [muts, xarCppCollectQqRefsIn(head(tail(expr)), 1n, want, used)];
        } else {
          return [muts, used];
        }
      } else if ((al_eq(a, sym("setq")) && pairp(tail(expr)) && symbolp(head(tail(expr))))) {
        const sv = al_str(head(tail(expr)));
        const m1 = (muts.has(sv) ? muts : mapPut(muts, sv, true));
        const u1 = (((!(want === null)) && want.has(sv) && (!used.has(sv))) ? mapPut(used, sv, true) : used);
        const u2 = (((!(want === null)) && want.has("setq") && (!u1.has("setq"))) ? mapPut(u1, "setq", true) : u1);
        return xarCppCollectMutsAndUsed(tail(tail(expr)), want, m1, u2);
      } else {
        const u1 = (
          (!(want === null))
            ? (() => {
              const s = al_str(a);
              if ((want.has(s) && (!used.has(s)))) {
                return mapPut(used, s, true);
              } else {
                return used;
              }
            })()
            : used
        );
        return xarCppCollectMutsAndUsed(tail(expr), want, muts, u1);
      }
    } else if (pairp(a)) {
      const [m1, u1] = xarCppCollectMutsAndUsed(a, want, muts, used);
      return xarCppCollectMutsAndUsed(tail(expr), want, m1, u1);
    } else {
      return xarCppCollectMutsAndUsed(tail(expr), want, muts, used);
    }
  } else if (((!(want === null)) && symbolp(expr))) {
    const s = al_str(expr);
    if ((want.has(s) && (!used.has(s)))) {
      return [muts, mapPut(used, s, true)];
    } else {
      return [muts, used];
    }
  } else {
    return [muts, used];
  }
}

/** Check whether a form is a `def`/`defun`/`def-`/`defun-local`/`defmacro` callable declaration. */
export function xarCppIsFnOrMacroP(f: unknown): unknown {
  return (
    pairp(f)
      ? (
        symbolp(head(f))
          ? (
            (xarProperListLen(f) >= 3n)
              ? al_or(
                (
                  (al_eq(head(f), sym("def")) ||
                    al_eq(head(f), sym("defun")) ||
                    al_eq(head(f), sym("def-")) ||
                    al_eq(head(f), sym("defun-local")))
                    ? xarFnHdrP(head(tail(f)))
                    : null
                ),
                () => (al_eq(head(f), sym("defmacro")) && symbolp(head(tail(f))))
              )
              : null
          )
          : null
      )
      : null
  );
}

/** Extract the raw name and kind tag of a `def`/`defmacro` form, or `nil`. */
export function xarCppFnFormInfo(f: unknown): unknown {
  if ((!al_truthy(xarCppIsFnOrMacroP(f)))) {
    return [null, null];
  } else {
    const hn = head(f);
    if (al_eq(hn, sym("defmacro"))) {
      return [al_str(head(tail(f))), "macro"];
    } else {
      const [_fsym, fraw, _tps] = xarSplitFnHdr(head(tail(f)));
      return [fraw, ((al_eq(hn, sym("def-")) || al_eq(hn, sym("defun-local"))) ? "local" : "pub")];
    }
  }
}

/** Emit `struct Name;` forward declarations for surviving structs in `forms` right before function prototypes. */
export function xarCppCollectStructFwdsLoop(forms: unknown, idx: unknown, lastTy: unknown, env: unknown, stbl: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const f = head(forms);
    const rem = tail(forms);
    if ((pairp(f) &&
      symbolp(head(f)) &&
      (al_eq(head(f), sym("struct")) || al_eq(head(f), sym("defstruct"))) &&
      pairp(tail(f)) &&
      (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f)))))))) {
      const [_ssym, snameRaw, tparams] = xarSplitTypeHdr(head(tail(f)));
      const kw = xarEnvKw(env);
      const cm = xarEnvCurmod(env);
      const cname = xarCppDeclPascal(snameRaw, cm, stbl, kw);
      if ((!(al_equal((lastTy.get(cname) ?? null), idx)))) {
        return xarCppCollectStructFwdsLoop(rem, al_wrap((idx + 1n)), lastTy, env, stbl, acc);
      } else {
        const [tvars, _tpset] = xarCppDisambigTparams(tparams, kw, env, stbl, [cname]);
        const tdecl = xarCppFmtTparamsDecl(tvars, null);
        return xarCppCollectStructFwdsLoop(rem, al_wrap((idx + 1n)), lastTy, env, stbl, cons((tdecl + "struct " + cname + ";\n"), acc));
      }
    } else {
      return xarCppCollectStructFwdsLoop(rem, al_wrap((idx + 1n)), lastTy, env, stbl, acc);
    }
  }
}

/** Collect forward declarations and the set of forward-declared C++ function names in O(N). */
export function xarCppCollectFwdDeclsLoop(forms: unknown, idx: unknown, lastVal: unknown, wantFns: unknown, seenRefs: unknown, env: unknown, stbl: unknown, acc: unknown, fwdSet: unknown): unknown {
  if ((forms === null)) {
    return [((acc === null) ? "" : (bytesConcat(reverse(acc)) + "\n")), fwdSet];
  } else {
    const f = head(forms);
    const rem = tail(forms);
    const skipSeen = (
      pairp(f) &&
      (symbolp(head(f)) && (al_eq(head(f), sym("export")) || al_eq(head(f), sym("import"))))
    );
    const kw = xarEnvKw(env);
    const cm = xarEnvCurmod(env);
    const [fraw, ktag] = xarCppFnFormInfo(f);
    const cn = ((fraw === null) ? null : xarCppFnNameFor(fraw, cm, kw));
    const isSurv = ((fraw === null) ? true : al_equal((lastVal.get(cn) ?? null), idx));
    const needsFwd = ((!(fraw === null)) ? (al_truthy(isSurv) ? al_bool(seenRefs.has(fraw)) : null) : null);
    const proto = (al_truthy(needsFwd) ? xarCppRenderDefunProto(f, ktag, env, stbl) : "");
    const hasP = al_bool((al_len(proto) > 0n));
    const acc2 = (al_truthy(hasP) ? cons(proto, acc) : acc);
    const fwd2 = (al_truthy(hasP) ? mapPut(fwdSet, cn, true) : fwdSet);
    const seen2 = (
      (al_truthy(skipSeen) || (!al_truthy(isSurv)))
        ? seenRefs
        : xarCppCollectFormRefsIn(f, wantFns, seenRefs)
    );
    return xarCppCollectFwdDeclsLoop(rem, al_wrap((idx + 1n)), lastVal, wantFns, seen2, env, stbl, acc2, fwd2);
  }
}

/** Render a top-level or namespace `def`/`defun`/`def-`/`defmacro` as a clean C++20 function or `inline const auto`. */
export function xarCppRenderDefunEnv(form: unknown, kindTag: unknown, env0: unknown, stbl: unknown): unknown {
  const [_fnSym, fnRaw, tparams0] = xarSplitFnHdr(head(tail(form)));
  const [tparamsAll, evars] = xarPartitionTparams(tparams0);
  const lenvs = xarT12LenTparams(form, tparamsAll);
  const tparams = xarT12StripLenTps(tparamsAll, lenvs, null);
  const params = head(tail(tail(form)));
  const rest = tail(tail(tail(form)));
  const kw = xarEnvKw(env0);
  const cm = xarEnvCurmod(env0);
  const fnName = xarCppFnNameFor(fnRaw, cm, kw);
  const modCtx = xarEnvToModCtx(env0);
  const fwdFns = (stbl.get("__cpp_fwd_fns") ?? null);
  const wasFwd = (al_bool((!(fwdFns === null))) && al_bool(fwdFns.has(fnName)));
  const [tvars, tpset0] = xarCppDisambigTparams(tparams, kw, env0, stbl, null);
  const tpset = xarT12TpsetWithLens(tpset0, lenvs);
  const bounds = xarTparamBounds(tparams, xarHdrConstraints(head(tail(form))), null);
  const evset = ((evars === null) ? null : xarTparamStrsToSet(evars, new Map()));
  const stblTp = xarStblWithEvset(xarStblWithTpset(stbl, tpset), evset);
  const tdecl = ((!(xarT15Where(head(tail(form))) === null)) ? xarT15CppTparamsDecl(head(tail(form)), tvars, bounds, env0, stblTp, kw, tpset) : (al_truthy(xarAnyBoundsP(bounds)) ? xarCppTparamsDeclB(tvars, bounds, env0, stbl, kw, null, null) : xarCppFmtTparamsDeclOpts(tvars, al_bool((!al_truthy(wasFwd))), null)));
  if ((!((params === null) || pairp(params) || symbolp(params)))) {
    return ("inline const auto " + fnName + " = " + xarCppRenderExpr(params, env0, stbl) + ";\n\n");
  } else {
    const [hasRet, rawRet, hasCap, capSpec, reqs0, ens0, decs, body] = xarSplitDefunPartsEv(rest, evset);
    const [retTyExpr, hasRpred, rpred] = (
  al_truthy(hasRet)
    ? xarSplitRetRefinementTp(rawRet, stblTp, tpset, modCtx)
    : [null, null, null]
);
    const [pnames, ptypes, hasRest, paramReqs, uniqPs, env1] = xarCppBindParams(params, al_equal(kindTag, "macro"), env0, stblTp);
    const isMac = al_equal(kindTag, "macro");
    const reqs = xarAppendFast(paramReqs, reqs0);
    const ens = (al_truthy(hasRpred) ? cons(rpred, ens0) : ens0);
    const wantPs = ((params === null) ? null : xarCppParamRawSet(params, isMac, new Map()));
    const [muts0, used0] = xarCppCollectMutsAndUsed(body, wantPs, new Map(), new Map());
    const muts = ((al_len(mapKeys(muts0)) === 0n) ? null : muts0);
    const stblIn = mapPut(mapPut(xarCppStblInFn(stblTp), "__cpp_muts", muts), "__cpp_cur_ret_ty", null);
    const stblFn0 = xarCppRecordParamTypes(pnames, ptypes, stblIn);
    const stblFn = xarCppRecordParamLists(pnames, params, isMac, env1, stblFn0);
    const inferredMv = (al_truthy(hasRet) ? 0n : xarCppBodyValuesArity(body));
    const multiRet = al_or(
      (al_truthy(hasRet) ? xarCppMultiRetTyP(retTyExpr) : null),
      () => al_bool((inferredMv >= 2n))
    );
    const retAnn = (al_truthy(hasRet) ? xarCppRenderRetTypeTp(retTyExpr, kw, env1, stblFn, tpset) : ((inferredMv >= 2n) ? xarCppTupleAlvalLoop(inferredMv, null) : "AlVal"));
    const retMode = ((al_equal(retAnn, "AlVal") || (al_len(retAnn) === 0n)) ? "ret" : "ret-typed");
    const stblBody = (
      al_equal(retMode, "ret-typed")
        ? mapPut(stblFn, "__cpp_cur_ret_ty", retAnn)
        : mapPut(stblFn, "__cpp_cur_ret_ty", null)
    );
    const uniqAll = (
      (al_truthy(hasRet) && al_truthy(xarTyIsUniqueP(retTyExpr)))
        ? xarAppendFast(uniqPs, [("-> " + al_str(retTyExpr))])
        : uniqPs
    );
    const capS = (al_truthy(hasCap) ? xarFmtCapSpec(capSpec) : ((!(evars === null)) ? stringJoin(evars, " ") : null));
    const kindCmt = (al_equal(kindTag, "local") ? "// local\n" : (al_truthy(isMac) ? "// macro\n" : ""));
    const capCmt = ((capS === null) ? "" : ("// effects: " + xarCppSanitizeComment(capS, null) + "\n"));
    const uniqCmt = (
      (uniqAll === null)
        ? ""
        : ("// !unique: " + xarCppSanitizeComment(stringJoin(uniqAll, ", "), null) + "\n")
    );
    const used1 = (((wantPs === null) || (reqs === null)) ? used0 : xarCppCollectFormRefsIn(reqs, wantPs, used0));
    const used2 = (((wantPs === null) || (ens === null)) ? used1 : xarCppCollectFormRefsIn(ens, wantPs, used1));
    const usedSyms = (((wantPs === null) || (decs === null)) ? used2 : xarCppCollectFormRefsIn(decs, wantPs, used2));
    const decS = xarCppRenderContractComments(decs, "decreases", env1, stblFn, null);
    const reqS = xarCppRenderContractAsserts(reqs, "requires", env1, stblFn, null);
    const pstr = xarCppFmtParamsDef(pnames, ptypes, params, hasRest, usedSyms, isMac);
    const bstr = ((ens === null) ? xarCppRenderStmts(body, retMode, 1n, env1, stblBody, multiRet, null) : (al_truthy(multiRet) ? (xarCppRenderContractComments(ens, "ensures", env1, stblFn, null) + xarCppRenderStmts(body, retMode, 1n, env1, stblBody, multiRet, null)) : (() => {
      const [resNm, envEns] = xarCppEnvAlloc(sym("result"), env1);
      const stblEns = (
        (stringp(retAnn) && (!(al_equal(retAnn, "AlVal"))))
          ? mapPut(stblFn, ("__cpp_ltype_" + resNm), retAnn)
          : stblFn
      );
      const resBind = (
        (pairp(body) && (tail(body) === null) && (!al_truthy(xarCppCompoundFormP(head(body)))))
          ? ("  const " + retAnn + " " + resNm + " = " + xarCppRenderRetExpr(head(body), env1, stblBody) + ";\n")
          : ("  const " + retAnn + " " + resNm + " = [&]() -> " + retAnn + " {\n" + xarCppRenderStmts(body, retMode, 2n, env1, stblBody, null, null) + "  }();\n")
      );
      return (resBind + xarCppRenderContractAsserts(ens, "ensures", envEns, stblEns, null) + "  return " + resNm + ";\n");
    })()));
    return (kindCmt + capCmt + uniqCmt + tdecl + "[[nodiscard]] " + retAnn + " " + fnName + "(" + pstr + ") {\n" + decS + reqS + bstr + "}\n\n");
  }
}

/** Prepare deduplicated C++20 struct field names, constructor param names, and field types (boxing recursive/incomplete types in `AlBox<T>`). */
export function xarCppPrepStructFields(fields: unknown, env: unknown, stbl: unknown, kw: unknown, tpset: unknown, boxSet: unknown, accFn: unknown, accPn: unknown, accT: unknown, seenF: unknown): unknown {
  if ((!pairp(fields))) {
    return [reverse(accFn), reverse(accPn), reverse(accT)];
  } else {
    const [fsym, hasTy, ty] = xarSplitTypedItem(head(fields));
    const fbase = xarCppSanitizeIdent(al_str(fsym), kw);
    const fnm = (seenF.has(fbase) ? xarMangleFresh(fbase, 2n, seenF, seenF) : fbase);
    const pnm = fnm;
    const stblB = (((boxSet === null) || (stbl === null)) ? stbl : mapPut(stbl, "__cpp_box_types", boxSet));
    const fty = (al_truthy(hasTy) ? xarCppRenderTypeTp(ty, kw, env, stblB, tpset) : "AlVal");
    return xarCppPrepStructFields(tail(fields), env, stbl, kw, tpset, boxSet, cons(fnm, accFn), cons(pnm, accPn), cons(fty, accT), mapPut(seenF, fnm, true));
  }
}

/** Format C++20 struct member declarations as 2-space indented `Type field;` lines. */
export function xarCppStructFieldLines(fnames: unknown, ftypes: unknown, acc: unknown): unknown {
  if ((fnames === null)) {
    return bytesConcat(reverse(acc));
  } else {
    return xarCppStructFieldLines(tail(fnames), tail(ftypes), cons(("  " + head(ftypes) + " " + head(fnames) + ";\n"), acc));
  }
}

/** Format brace-initializer arguments as comma-separated `std::move(param)` items for C++20 constructors. */
export function xarCppCtorInits(pnames: unknown, acc: unknown): unknown {
  if ((pnames === null)) {
    return stringJoin(reverse(acc), ", ");
  } else {
    return xarCppCtorInits(tail(pnames), cons(("std::move(" + head(pnames) + ")"), acc));
  }
}

/** Render `(struct ...)` / `(defstruct ...)` as a C++20 `struct Name { ... };` plus an inline `make_name` constructor unless user-defined. */
export function xarCppRenderDefstructEnv(form: unknown, env: unknown, stbl: unknown, fwdTypes: unknown, boxSet: unknown): unknown {
  const [_ssym, snameRaw, tparams] = xarSplitTypeHdr(head(tail(form)));
  const kw = xarEnvKw(env);
  const cm = xarEnvCurmod(env);
  const slow = stringDowncase(snameRaw);
  const cname = xarCppDeclPascal(snameRaw, cm, stbl, kw);
  const wasFwd = (al_bool((!(fwdTypes === null))) && al_bool(fwdTypes.has(slow)));
  const [tvars, tpset] = xarCppDisambigTparams(tparams, kw, env, stbl, [cname]);
  const tdecl = xarCppFmtTparamsDeclOpts(tvars, al_bool((!al_truthy(wasFwd))), null);
  const tdeclCtor = xarCppFmtTparamsDecl(tvars, null);
  const tuse = xarCppFmtTparamsUse(tvars);
  const stblTp = xarStblWithHdrParams(stbl, tpset, tparams);
  const fields = xarStructFieldsCtx(form, stblTp, ((tpset === null) ? new Map() : tpset), xarEnvToModCtx(env));
  const bset = mapPut(((boxSet === null) ? new Map() : boxSet), slow, true);
  const [fnames, pnames, ftypes] = xarCppPrepStructFields(fields, env, stblTp, kw, tpset, bset, null, null, null, new Map());
  const sdef = (
    (fnames === null)
      ? (tdecl + "struct " + cname + " {};\n\n")
      : (tdecl + "struct " + cname + " {\n" + xarCppStructFieldLines(fnames, ftypes, null) + "};\n\n")
  );
  const makeRaw = ("make-" + snameRaw);
  const userHasMake = al_bool((!((xarEnvRmap(env).get(makeRaw) ?? null) === null)));
  const makeFn = xarCppSanitizeIdent(makeRaw, kw);
  const ctor = (
    al_truthy(userHasMake)
      ? ""
      : (tdeclCtor + "[[nodiscard]] inline " + cname + tuse + " " + makeFn + "(" + xarCppCtorParams(pnames, ftypes, null) + ") {\n" + "  return " + cname + tuse + "{" + xarCppCtorInits(pnames, null) + "};\n" + "}\n\n")
  );
  return (sdef + ctor);
}

/** Collect PascalCase names of a `data`/`deftype` ADT and all its variants for seeding template-parameter disambiguation. */
export function xarCppDataDeclNames(variants: unknown, tname: unknown, cm: unknown, stbl: unknown, kw: unknown, singleSame: unknown, acc: unknown): unknown {
  if ((variants === null)) {
    return cons(tname, acc);
  } else {
    const v = head(variants);
    const vraw = (pairp(v) ? al_str(head(v)) : al_str(v));
    const vname0 = xarCppDeclPascal(vraw, cm, stbl, kw);
    const vname = (((!al_truthy(singleSame)) && al_equal(vname0, tname)) ? (vname0 + "Variant") : vname0);
    return xarCppDataDeclNames(tail(variants), tname, cm, stbl, kw, singleSame, cons(vname, cons(vname0, acc)));
  }
}

/** Check whether a type AST expression references any type name in `tset` (for recursive or forward-referenced types). */
export function xarCppTyRefsSetP(ty: unknown, tset: unknown): unknown {
  if ((tset === null)) {
    return null;
  } else if (symbolp(ty)) {
    const [_isb, nm] = xarStripBang(stringDowncase(al_str(ty)));
    return al_bool(tset.has(nm));
  } else if ((pairp(ty) && symbolp(head(ty)))) {
    const [_isb, hn] = xarStripBang(stringDowncase(al_str(head(ty))));
    if (tset.has(hn)) {
      return true;
    } else if ((al_equal(hn, "?") || al_equal(hn, "tuple") || al_equal(hn, "pair") || al_equal(hn, "struct"))) {
      return xarCppTyListRefsSetP(tail(ty), tset);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Check whether any type expression in a list references a type in `tset`. */
export function xarCppTyListRefsSetP(tys: unknown, tset: unknown): unknown {
  if ((!pairp(tys))) {
    return null;
  } else if (al_truthy(xarCppTyRefsSetP(head(tys), tset))) {
    return true;
  } else {
    return xarCppTyListRefsSetP(tail(tys), tset);
  }
}

/** Collect into `acc` every type name from `cand-set` referenced directly (or inside `?`/`pair`/`tuple`) by `ty`. */
export function xarCppCollectTyRefs(ty: unknown, candSet: unknown, acc: unknown): unknown {
  if ((candSet === null)) {
    return acc;
  } else if (symbolp(ty)) {
    const [_isb, nm] = xarStripBang(stringDowncase(al_str(ty)));
    if (candSet.has(nm)) {
      return mapPut(acc, nm, true);
    } else {
      return acc;
    }
  } else if ((pairp(ty) && symbolp(head(ty)))) {
    const [_isb, hn] = xarStripBang(stringDowncase(al_str(head(ty))));
    const a1 = (candSet.has(hn) ? mapPut(acc, hn, true) : acc);
    return xarCppCollectTyListRefs(tail(ty), candSet, a1);
  } else {
    return acc;
  }
}

/** Collect type references across a list of type expressions. */
export function xarCppCollectTyListRefs(tys: unknown, candSet: unknown, acc: unknown): unknown {
  if ((!pairp(tys))) {
    return acc;
  } else {
    return xarCppCollectTyListRefs(tail(tys), candSet, xarCppCollectTyRefs(head(tys), candSet, acc));
  }
}

/** Collect type references from a list of struct/variant field descriptors. */
export function xarCppCollectFieldsTyRefs(fields: unknown, candSet: unknown, acc: unknown): unknown {
  if ((!pairp(fields))) {
    return acc;
  } else {
    const [_fs, hasTy, ty] = xarSplitTypedItem(head(fields));
    return xarCppCollectFieldsTyRefs(tail(fields), candSet, (al_truthy(hasTy) ? xarCppCollectTyRefs(ty, candSet, acc) : acc));
  }
}

/** Collect type references across all variants of a `(data ...)` / `(deftype ...)` form. */
export function xarCppCollectVariantsTyRefs(vs: unknown, candSet: unknown, acc: unknown): unknown {
  if ((!pairp(vs))) {
    return acc;
  } else {
    const v = head(vs);
    return xarCppCollectVariantsTyRefs(tail(vs), candSet, (pairp(v) ? xarCppCollectFieldsTyRefs(tail(v), candSet, acc) : acc));
  }
}

/** Test whether any variant field in a `(data ...)` / `(deftype ...)` form references `tlow` (self-recursive ADT). */
export function xarCppFieldsRefSelfP(fields: unknown, tlow: unknown): unknown {
  if ((!pairp(fields))) {
    return null;
  } else {
    const [_fs, hasTy, ty] = xarSplitTypedItem(head(fields));
    if ((al_truthy(hasTy) && al_truthy(xarCppTyRefsSetP(ty, mapPut(new Map(), tlow, true))))) {
      return true;
    } else {
      return xarCppFieldsRefSelfP(tail(fields), tlow);
    }
  }
}

/** Test whether any variant of an ADT is self-recursive. */
export function xarCppDataIsSelfRecP(variants: unknown, tlow: unknown): unknown {
  if ((!pairp(variants))) {
    return null;
  } else {
    const v = head(variants);
    if ((pairp(v) && al_truthy(xarCppFieldsRefSelfP(tail(v), tlow)))) {
      return true;
    } else {
      return xarCppDataIsSelfRecP(tail(variants), tlow);
    }
  }
}

/** Collect variant type expressions (`Variant` or `Variant<A>`) for `using Name = std::variant<...>;`. */
export function xarCppDataVariantTypes(variants: unknown, tname: unknown, tvars: unknown, cm: unknown, stbl: unknown, kw: unknown, singleSame: unknown, acc: unknown): unknown {
  if ((variants === null)) {
    return reverse(acc);
  } else {
    const v = head(variants);
    const vraw = (pairp(v) ? al_str(head(v)) : al_str(v));
    const vname0 = xarCppDeclPascal(vraw, cm, stbl, kw);
    const vname = (((!al_truthy(singleSame)) && al_equal(vname0, tname)) ? (vname0 + "Variant") : vname0);
    const tuse = xarCppFmtTparamsUse(tvars);
    return xarCppDataVariantTypes(tail(variants), tname, tvars, cm, stbl, kw, singleSame, cons((vname + tuse), acc));
  }
}

/** Emit forward `struct Variant;` declarations (with `= AlVal` defaults on first decl) for recursive or forward-referenced C++20 ADTs. */
export function xarCppRenderDataFwdDecls(variants: unknown, tname: unknown, tvars: unknown, cm: unknown, stbl: unknown, kw: unknown, singleSame: unknown, acc: unknown): unknown {
  if ((variants === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const v = head(variants);
    const vraw = (pairp(v) ? al_str(head(v)) : al_str(v));
    const vname0 = xarCppDeclPascal(vraw, cm, stbl, kw);
    const vname = (((!al_truthy(singleSame)) && al_equal(vname0, tname)) ? (vname0 + "Variant") : vname0);
    const tdecl = xarCppFmtTparamsDeclOpts(tvars, true, null);
    return xarCppRenderDataFwdDecls(tail(variants), tname, tvars, cm, stbl, kw, singleSame, cons((tdecl + "struct " + vname + ";\n"), acc));
  }
}

/** Render each `(data ...)` / `(deftype ...)` ADT variant as a C++20 `struct` definition. */
export function xarCppRenderDataVariants(variants: unknown, env: unknown, tname: unknown, tvars: unknown, tpset: unknown, stbl: unknown, kw: unknown, singleSame: unknown, withDefs: unknown, boxSet: unknown, acc: unknown): unknown {
  if ((variants === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const v = head(variants);
    const vraw = (pairp(v) ? al_str(head(v)) : al_str(v));
    const vname0 = xarCppDeclPascal(vraw, xarEnvCurmod(env), stbl, kw);
    const vname = (((!al_truthy(singleSame)) && al_equal(vname0, tname)) ? (vname0 + "Variant") : vname0);
    const fields = (pairp(v) ? tail(v) : null);
    const tdecl = xarCppFmtTparamsDeclOpts(tvars, withDefs, null);
    const [fnames, _pnames, ftypes] = xarCppPrepStructFields(fields, env, stbl, kw, tpset, boxSet, null, null, null, new Map());
    const vdef = (
      (fnames === null)
        ? (tdecl + "struct " + vname + " {};\n\n")
        : (tdecl + "struct " + vname + " {\n" + xarCppStructFieldLines(fnames, ftypes, null) + "};\n\n")
    );
    return xarCppRenderDataVariants(tail(variants), env, tname, tvars, tpset, stbl, kw, singleSame, withDefs, boxSet, cons(vdef, acc));
  }
}

/** Render an algebraic `(data ...)` / `(deftype ...)` type as variant structs + `using Name = std::variant<...>;` (or `std::monostate` when empty). */
export function xarCppRenderDataEnv(form: unknown, env: unknown, stbl: unknown, fwdTypes: unknown, boxSet: unknown): unknown {
  const [_tsym, tnameRaw, tparams] = xarSplitTypeHdr(head(tail(form)));
  const kw = xarEnvKw(env);
  const cm = xarEnvCurmod(env);
  const tlow = stringDowncase(tnameRaw);
  const tname = xarCppDeclPascal(tnameRaw, cm, stbl, kw);
  const vs = tail(tail(form));
  const singleSame = (
    pairp(vs)
      ? (
        (tail(vs) === null)
          ? (() => {
            const v0 = head(vs);
            const vraw = (pairp(v0) ? al_str(head(v0)) : al_str(v0));
            return al_equal(xarCppDeclPascal(vraw, cm, stbl, kw), tname);
          })()
          : null
      )
      : null
  );
  const declNames = xarCppDataDeclNames(vs, tname, cm, stbl, kw, singleSame, null);
  const wasFwd = (al_bool((!(fwdTypes === null))) && al_bool(fwdTypes.has(tlow)));
  const [tvars, tpset] = xarCppDisambigTparams(tparams, kw, env, stbl, declNames);
  const stblTp = xarStblWithHdrParams(stbl, tpset, tparams);
  const tdeclDef = xarCppFmtTparamsDeclOpts(tvars, true, null);
  const isRec = ((!al_truthy(singleSame)) ? ((!(vs === null)) ? xarCppDataIsSelfRecP(vs, tlow) : null) : null);
  const vtypes = xarCppDataVariantTypes(vs, tname, tvars, cm, stbl, kw, singleSame, null);
  const bset = mapPut(((boxSet === null) ? new Map() : boxSet), tlow, true);
  const aliasDef = (al_truthy(singleSame) ? "" : ((vtypes === null) ? (tdeclDef + "using " + tname + " = std::monostate;\n\n") : (tdeclDef + "using " + tname + " = std::variant<" + stringJoin(vtypes, ", ") + ">;\n\n")));
  if (al_truthy(wasFwd)) {
    return xarCppRenderDataVariants(vs, env, tname, tvars, tpset, stblTp, kw, singleSame, null, bset, null);
  } else if (al_truthy(isRec)) {
    return (xarCppRenderDataFwdDecls(vs, tname, tvars, cm, stbl, kw, singleSame, null) + aliasDef + xarCppRenderDataVariants(vs, env, tname, tvars, tpset, stblTp, kw, singleSame, null, bset, null));
  } else {
    return (xarCppRenderDataVariants(vs, env, tname, tvars, tpset, stblTp, kw, singleSame, true, bset, null) + aliasDef);
  }
}

/** Render a `(type Alias Target)` or generic `(type (Alias tp1 ...) Target)` declaration as a C++20 `using` alias. */
export function xarCppRenderTypeAliasEnv(form: unknown, env: unknown, stbl: unknown): unknown {
  const [_tsym, tnameRaw, tparams] = xarSplitTypeHdr(head(tail(form)));
  const kw = xarEnvKw(env);
  const cname = xarCppDeclPascal(tnameRaw, xarEnvCurmod(env), stbl, kw);
  const [tvars, tpset] = xarCppDisambigTparams(tparams, kw, env, stbl, [cname]);
  const tdecl = xarCppFmtTparamsDeclOpts(tvars, true, null);
  const stblTp = xarStblWithHdrParams(stbl, tpset, tparams);
  const rhs = xarCppRenderTypeTp(head(tail(tail(form))), kw, env, stblTp, tpset);
  return (tdecl + "using " + cname + " = " + rhs + ";\n\n");
}

/** Render `(import ...)` forms as clean C++20 `// using ...` / `// namespace ...` comments. */
export function xarCppRenderImport(args: unknown, kw: unknown): unknown {
  if (((args === null) || (!symbolp(head(args))))) {
    return "";
  } else {
    const mraw = al_str(head(args));
    const ns = xarCppFmtModPath(mraw, kw);
    const [hasAl, alias, hasOn, onlys] = xarParseImportOpts(tail(args), null, null, null, null);
    if ((al_truthy(hasOn) && al_truthy(xarProperListP(onlys)))) {
      return ("// using " + xarCppSanitizeComment((ns + "::{" + stringJoin(xarExportNames(onlys, null), ", ") + "}"), null) + "\n");
    } else if (al_truthy(hasAl)) {
      return ("// namespace " + xarCppSanitizeComment((xarCppSanitizeIdent(al_str(alias), kw) + " = " + ns), null) + "  (import " + xarCppSanitizeComment(mraw, null) + ")\n");
    } else {
      return ("// using namespace " + xarCppSanitizeComment(ns, null) + "  (import " + xarCppSanitizeComment(mraw, null) + ")\n");
    }
  }
}

/** Compute last-definition indices for value/type deduplication plus the set of raw value names defined in this scope. */
export function xarCppScopeLastDefs(forms: unknown, idx: unknown, env: unknown, stbl: unknown, lastVal: unknown, lastTy: unknown, allTys: unknown, rawVals: unknown): unknown {
  if ((forms === null)) {
    return [lastVal, lastTy, allTys, rawVals];
  } else {
    const f = head(forms);
    const rem = tail(forms);
    const kw = xarEnvKw(env);
    const cm = xarEnvCurmod(env);
    if ((!(pairp(f) && symbolp(head(f))))) {
      return xarCppScopeLastDefs(rem, al_wrap((idx + 1n)), env, stbl, lastVal, lastTy, allTys, rawVals);
    } else {
      const hn = al_str(head(f));
      const flen = xarProperListLen(f);
      if (al_truthy(xarCppIsFnOrMacroP(f))) {
        const [fraw, _kt] = xarCppFnFormInfo(f);
        const cn = xarCppFnNameFor(fraw, cm, kw);
        return xarCppScopeLastDefs(rem, al_wrap((idx + 1n)), env, stbl, mapPut(lastVal, cn, idx), lastTy, allTys, mapPut(rawVals, fraw, true));
      } else if ((al_equal(hn, "defvar") && (flen >= 2n) && symbolp(head(tail(f))))) {
        const raw = al_str(head(tail(f)));
        const vn = xarCppSanitizeIdent(raw, kw);
        return xarCppScopeLastDefs(rem, al_wrap((idx + 1n)), env, stbl, mapPut(lastVal, vn, idx), lastTy, allTys, mapPut(rawVals, raw, true));
      } else if (((al_truthy(xarStrEq2(hn, "struct", "defstruct")) ||
          al_truthy(xarStrEq2(hn, "data", "deftype")) ||
          al_equal(hn, "type") ||
          al_equal(hn, "newtype")) &&
        (flen >= 2n) &&
        (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f)))))))) {
        const [_ts, traw, _tps] = xarSplitTypeHdr(head(tail(f)));
        const cn = xarCppDeclPascal(traw, cm, stbl, kw);
        const tlow = stringDowncase(traw);
        return xarCppScopeLastDefs(rem, al_wrap((idx + 1n)), env, stbl, lastVal, mapPut(lastTy, cn, idx), (al_equal(hn, "type") ? allTys : mapPut(allTys, tlow, true)), rawVals);
      } else {
        return xarCppScopeLastDefs(rem, al_wrap((idx + 1n)), env, stbl, lastVal, lastTy, allTys, rawVals);
      }
    }
  }
}

/** Collect raw names of functions, macros, and `defvar`s directly defined inside a module body. */
export function xarCppModLocalVals(forms: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return acc;
  } else {
    const f = head(forms);
    const rem = tail(forms);
    if (al_truthy(xarCppIsFnOrMacroP(f))) {
      const [fraw, _kt] = xarCppFnFormInfo(f);
      return xarCppModLocalVals(rem, mapPut(acc, fraw, true));
    } else if ((pairp(f) &&
      symbolp(head(f)) &&
      al_eq(head(f), sym("defvar")) &&
      pairp(tail(f)) &&
      symbolp(head(tail(f))))) {
      return xarCppModLocalVals(rem, mapPut(acc, al_str(head(tail(f))), true));
    } else {
      return xarCppModLocalVals(rem, acc);
    }
  }
}

/** Check whether an expression references any symbol in `outer-vals` that is not shadowed by `local-vals`. */
export function xarCppExprRefsOuterP(expr: unknown, outerVals: unknown, localVals: unknown): unknown {
  if (symbolp(expr)) {
    const s = al_str(expr);
    return (al_bool(outerVals.has(s)) && al_bool((!localVals.has(s))));
  } else if ((!pairp(expr))) {
    return null;
  } else if ((symbolp(head(expr)) &&
    (al_eq(head(expr), sym("quote")) || al_eq(head(expr), sym("quasiquote"))))) {
    return null;
  } else {
    return al_or(
      xarCppExprRefsOuterP(head(expr), outerVals, localVals),
      () => xarCppExprRefsOuterP(tail(expr), outerVals, localVals)
    );
  }
}

/** Check whether an inline `(module ...)` body references any enclosing-scope `def`/`defmacro`/`defvar`. */
export function xarCppModRefsOuterP(modBody: unknown, rawVals: unknown): unknown {
  if ((al_len(mapKeys(rawVals)) === 0n)) {
    return null;
  } else {
    const lvals = xarCppModLocalVals(modBody, new Map());
    return xarCppExprRefsOuterP(modBody, rawVals, lvals);
  }
}

/** Test whether a top-level/module form is a type declaration (`struct`/`defstruct`/`data`/`deftype`/`type`). */
export function xarCppTypeDeclFormP(f: unknown): unknown {
  return (
    pairp(f)
      ? (
        symbolp(head(f))
          ? (() => {
            const hn = al_str(head(f));
            const flen = xarProperListLen(f);
            return al_or(
              (
                al_truthy(al_or(xarStrEq2(hn, "struct", "defstruct"), () => xarStrEq2(hn, "data", "deftype")))
                  ? (
                    al_bool((flen >= 2n)) &&
                    (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f))))))
                  )
                  : null
              ),
              () => (
                (al_equal(hn, "type") || al_equal(hn, "newtype")) &&
                (
                  al_bool((flen >= 3n)) &&
                  (symbolp(head(tail(f))) || (pairp(head(tail(f))) && symbolp(head(head(tail(f))))))
                )
              )
            );
          })()
          : null
      )
      : null
  );
}

/** Collect type references from an impl's member parameter and return annotations for C++20 forward decls. */
export function xarCppImplTyRefsLoop(ds: unknown, allTys: unknown, acc: unknown): unknown {
  if ((ds === null)) {
    return acc;
  } else {
    const [params, hasRet, ret] = xarDefSigParts(head(ds));
    const a1 = xarCppCollectFieldsTyRefs(params, allTys, acc);
    const a2 = (al_truthy(hasRet) ? xarCppCollectTyRefs(ret, allTys, a1) : a1);
    return xarCppImplTyRefsLoop(tail(ds), allTys, a2);
  }
}

/**
 * Identify sibling `struct`/`data` types referenced before their definition (including top-level types
 * used in caller-side impl prototypes hoisted into an earlier module namespace) so they get forward decls.
 */
export function xarCppFindFwdTypes(forms: unknown, idx: unknown, lastTy: unknown, allTys: unknown, defined: unknown, env: unknown, stbl: unknown, needFwd: unknown): unknown {
  if ((forms === null)) {
    return needFwd;
  } else {
    const f = head(forms);
    const rem = tail(forms);
    const kw = xarEnvKw(env);
    const cm = xarEnvCurmod(env);
    if ((pairp(f) && symbolp(head(f)) && al_equal(al_str(head(f)), "import"))) {
      return xarCppFindFwdTypes(rem, al_wrap((idx + 1n)), lastTy, allTys, defined, xarCppEnvApplyImport(env, f, stbl), stbl, needFwd);
    } else if (al_truthy(xarImplFormP(f))) {
      const [traw, ty] = xarImplHdr(f);
      const tkey = xarResolveTraitKeyEnv(traw, env, stbl);
      const tmod = xarTraitKeyMod(tkey, stbl);
      const hoisted = (
        (al_bool((cm === null)) && al_bool((!(tmod === null)))) ||
        (al_equal(cm, tmod) && al_bool((!(xarTraitFormOf(tkey, stbl) === null))))
      );
      const nf2 = (
        al_truthy(hoisted)
          ? (() => {
            const refs = xarCppImplTyRefsLoop(xarImplMembers(f), allTys, xarCppCollectTyRefs(ty, allTys, new Map()));
            return xarCppMarkUndefRefs(mapKeys(refs), new Map(), "", needFwd);
          })()
          : needFwd
      );
      return xarCppFindFwdTypes(rem, al_wrap((idx + 1n)), lastTy, allTys, defined, env, stbl, nf2);
    } else if ((!al_truthy(xarCppTypeDeclFormP(f)))) {
      return xarCppFindFwdTypes(rem, al_wrap((idx + 1n)), lastTy, allTys, defined, env, stbl, needFwd);
    } else {
      const hn = al_str(head(f));
      const [_ts, traw, _tps] = xarSplitTypeHdr(head(tail(f)));
      const cn = xarCppDeclPascal(traw, cm, stbl, kw);
      const tlow = stringDowncase(traw);
      if ((!(al_equal((lastTy.get(cn) ?? null), idx)))) {
        return xarCppFindFwdTypes(rem, al_wrap((idx + 1n)), lastTy, allTys, defined, env, stbl, needFwd);
      } else {
        const refs = (al_truthy(xarStrEq2(hn, "struct", "defstruct")) ? (() => {
          const fields = xarStructFieldsCtx(f, stbl, new Map(), xarEnvToModCtx(env));
          return xarCppCollectFieldsTyRefs(fields, allTys, new Map());
        })() : (al_truthy(xarStrEq2(hn, "data", "deftype")) ? xarCppCollectVariantsTyRefs(tail(tail(f)), allTys, new Map()) : ((al_equal(hn, "type") || al_equal(hn, "newtype")) ? xarCppCollectTyRefs(head(tail(tail(f))), allTys, new Map()) : new Map())));
        const nf2 = xarCppMarkUndefRefs(mapKeys(refs), defined, tlow, needFwd);
        return xarCppFindFwdTypes(rem, al_wrap((idx + 1n)), lastTy, allTys, mapPut(defined, tlow, true), env, stbl, nf2);
      }
    }
  }
}

/** Add any referenced type in `ks` that is neither already defined nor equal to `self-low` into `need-fwd`. */
export function xarCppMarkUndefRefs(ks: unknown, defined: unknown, selfLow: unknown, needFwd: unknown): unknown {
  if ((ks === null)) {
    return needFwd;
  } else {
    const k = head(ks);
    return xarCppMarkUndefRefs(tail(ks), defined, selfLow, ((al_equal(k, selfLow) || defined.has(k)) ? needFwd : mapPut(needFwd, k, true)));
  }
}

/** Emit forward declarations (`struct B;` or variant structs + `using B = std::variant<...>;`) for sibling types referenced before definition. */
export function xarCppEmitFwdTypesLoop(forms: unknown, idx: unknown, lastTy: unknown, needFwd: unknown, env: unknown, stbl: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    if ((acc === null)) {
      return "";
    } else {
      return (bytesConcat(reverse(acc)) + "\n");
    }
  } else {
    const f = head(forms);
    const rem = tail(forms);
    const kw = xarEnvKw(env);
    const cm = xarEnvCurmod(env);
    if ((!al_truthy(xarCppTypeDeclFormP(f)))) {
      return xarCppEmitFwdTypesLoop(rem, al_wrap((idx + 1n)), lastTy, needFwd, env, stbl, acc);
    } else {
      const hn = al_str(head(f));
      const [_ts, traw, tparams] = xarSplitTypeHdr(head(tail(f)));
      const cn = xarCppDeclPascal(traw, cm, stbl, kw);
      const tlow = stringDowncase(traw);
      if (((!(al_equal((lastTy.get(cn) ?? null), idx))) || (!needFwd.has(tlow)))) {
        return xarCppEmitFwdTypesLoop(rem, al_wrap((idx + 1n)), lastTy, needFwd, env, stbl, acc);
      } else if (al_truthy(xarStrEq2(hn, "struct", "defstruct"))) {
        const [tvars, _tpset] = xarCppDisambigTparams(tparams, kw, env, stbl, [cn]);
        const tdecl = xarCppFmtTparamsDeclOpts(tvars, true, null);
        return xarCppEmitFwdTypesLoop(rem, al_wrap((idx + 1n)), lastTy, needFwd, env, stbl, cons((tdecl + "struct " + cn + ";\n"), acc));
      } else if (al_truthy(xarStrEq2(hn, "data", "deftype"))) {
        const vs = tail(tail(f));
        const singleSame = (
          pairp(vs)
            ? (
              (tail(vs) === null)
                ? (() => {
                  const v0 = head(vs);
                  const vraw = (pairp(v0) ? al_str(head(v0)) : al_str(v0));
                  return al_equal(xarCppDeclPascal(vraw, cm, stbl, kw), cn);
                })()
                : null
            )
            : null
        );
        const declNames = xarCppDataDeclNames(vs, cn, cm, stbl, kw, singleSame, null);
        const [tvars, _tpset] = xarCppDisambigTparams(tparams, kw, env, stbl, declNames);
        const tdecl = xarCppFmtTparamsDeclOpts(tvars, true, null);
        const vtypes = xarCppDataVariantTypes(vs, cn, tvars, cm, stbl, kw, singleSame, null);
        const vfwds = xarCppRenderDataFwdDecls(vs, cn, tvars, cm, stbl, kw, singleSame, null);
        const alias = (al_truthy(singleSame) ? "" : ((vtypes === null) ? (tdecl + "using " + cn + " = std::monostate;\n") : (tdecl + "using " + cn + " = std::variant<" + stringJoin(vtypes, ", ") + ">;\n")));
        return xarCppEmitFwdTypesLoop(rem, al_wrap((idx + 1n)), lastTy, needFwd, env, stbl, cons((vfwds + alias), acc));
      } else {
        return xarCppEmitFwdTypesLoop(rem, al_wrap((idx + 1n)), lastTy, needFwd, env, stbl, acc);
      }
    }
  }
}

/** Partition `forms` into Pass 1 (exports, imports, types, and modules in source order) and Pass 2 (`def`/`defmacro`/`defvar`/split module values/exprs). */
export function xarCppPartitionScope(forms: unknown, idx: unknown, rawVals: unknown, p1: unknown, p2: unknown, splitMods: unknown): unknown {
  if ((forms === null)) {
    return [reverse(p1), reverse(p2), splitMods];
  } else {
    const f = head(forms);
    const rem = tail(forms);
    const isPair = (pairp(f) && symbolp(head(f)));
    const hn = (al_truthy(isPair) ? al_str(head(f)) : "");
    const flen = (al_truthy(isPair) ? xarProperListLen(f) : 0n);
    const isMod = (
      al_truthy(isPair)
        ? (al_equal(hn, "module") && (al_bool((flen >= 2n)) && symbolp(head(tail(f)))))
        : null
    );
    if (al_truthy(isMod)) {
      if (al_truthy(xarCppModRefsOuterP(tail(tail(f)), rawVals))) {
        return xarCppPartitionScope(rem, al_wrap((idx + 1n)), rawVals, cons(cons(idx, f), p1), cons(cons(idx, f), p2), mapPut(splitMods, idx, true));
      } else {
        return xarCppPartitionScope(rem, al_wrap((idx + 1n)), rawVals, cons(cons(idx, f), p1), p2, splitMods);
      }
    } else if ((al_truthy(xarCppTypeDeclFormP(f)) ||
      al_truthy(xarTraitFormP(f)) ||
      (al_truthy(isPair) &&
        (al_equal(hn, "import") ||
          al_equal(hn, "export") ||
          al_equal(hn, "extern-c") ||
          al_equal(hn, "export-c"))))) {
      return xarCppPartitionScope(rem, al_wrap((idx + 1n)), rawVals, cons(cons(idx, f), p1), p2, splitMods);
    } else {
      return xarCppPartitionScope(rem, al_wrap((idx + 1n)), rawVals, p1, cons(cons(idx, f), p2), splitMods);
    }
  }
}

/** Build the set of `all-tys` minus `defined` (i.e. types in this scope not yet defined at the current Pass-1 point). */
export function xarCppDiffSets(ks: unknown, defined: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    return xarCppDiffSets(tail(ks), defined, (defined.has(k) ? acc : mapPut(acc, k, true)));
  }
}

/** Render the Pass 1 (type/import/export) half of a split `(module ...)` and return saved state for its Pass 2 half. */
export function xarCppRenderModuleP1(form: unknown, env: unknown, stbl: unknown, annotate: unknown, docmap: unknown, docPfx: unknown): unknown {
  const mname = al_str(head(tail(form)));
  const mlow = stringDowncase(mname);
  const kw = xarEnvKw(env);
  const ns = xarCppFmtModPath(mname, kw);
  const body = tail(tail(form));
  const menv0 = xarEnvWithMod(xarEnvWithUsed(xarCppEnvEmpty(stbl), xarEnvUsed(env)), mlow, new Map(), new Map());
  const menv = xarCppEnvSeedTopDefs(body, menv0);
  const [lastVal, lastTy, allTys, rawVals] = xarCppScopeLastDefs(body, 0n, menv, stbl, new Map(), new Map(), new Map(), new Map());
  const [mp1, mp2, msplit] = xarCppPartitionScope(body, 0n, rawVals, null, null, new Map());
  const needFwd = xarCppFindFwdTypes(body, 0n, lastTy, allTys, new Map(), menv, stbl, new Map());
  const typeFwds = xarCppEmitFwdTypesLoop(body, 0n, lastTy, needFwd, menv, stbl, null);
  const [menv1, mp1Str, msplitSt] = xarCppRenderPass1(mp1, lastTy, allTys, needFwd, new Map(), msplit, new Map(), stbl, annotate, menv, docmap, docPfx, null);
  const p1Inner = (typeFwds + mp1Str);
  const p1Code = (
    (al_len(p1Inner) === 0n)
      ? ""
      : ("namespace " + ns + " {\n\n" + p1Inner + "}  // namespace " + ns + "\n\n")
  );
  const state = [ns, body, menv1, lastVal, mp2, msplit, msplitSt, docPfx, al_bool((al_len(p1Code) > 0n))];
  return [p1Code, state];
}

/** Render Pass 1 forms (exports, imports, types, and modules in source order) before function forward decls. */
export function xarCppRenderPass1(items: unknown, lastTy: unknown, allTys: unknown, fwdTypes: unknown, defined: unknown, splitMods: unknown, splitStates: unknown, stbl: unknown, annotate: unknown, env: unknown, docmap: unknown, docPfx: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return [env, bytesConcat(reverse(acc)), splitStates];
  } else {
    const item = head(items);
    const idx = head(item);
    const f = tail(item);
    const rem = tail(items);
    const hn = ((pairp(f) && symbolp(head(f))) ? al_str(head(f)) : "");
    const kw = xarEnvKw(env);
    const cm = xarEnvCurmod(env);
    if (al_equal(hn, "import")) {
      const env2 = xarCppEnvApplyImport(env, f, stbl);
      const code = xarCppRenderImport(tail(f), kw);
      const nextIsImp = (
        pairp(rem) &&
        (
          pairp(tail(head(rem))) &&
          (symbolp(head(tail(head(rem)))) && al_equal(al_str(head(tail(head(rem)))), "import"))
        )
      );
      const code2 = (((!al_truthy(nextIsImp)) && (al_len(code) > 0n)) ? (code + "\n") : code);
      const ann = (al_truthy(annotate) ? xarCppAnnotateLine(f) : "");
      return xarCppRenderPass1(rem, lastTy, allTys, fwdTypes, defined, splitMods, splitStates, stbl, annotate, env2, docmap, docPfx, cons(code2, cons(ann, acc)));
    } else if (al_equal(hn, "export")) {
      const code = ("// export: " + xarCppSanitizeComment(stringJoin(xarExportNames(tail(f), null), ", "), null) + "\n\n");
      const ann = (al_truthy(annotate) ? xarCppAnnotateLine(f) : "");
      return xarCppRenderPass1(rem, lastTy, allTys, fwdTypes, defined, splitMods, splitStates, stbl, annotate, env, docmap, docPfx, cons(code, cons(ann, acc)));
    } else if (al_equal(hn, "extern-c")) {
      const code = xarRenderExternC(f, env, "cpp");
      const ann = (al_truthy(annotate) ? xarCppAnnotateLine(f) : "");
      return xarCppRenderPass1(rem, lastTy, allTys, fwdTypes, defined, splitMods, splitStates, stbl, annotate, env, docmap, docPfx, cons(code, cons(ann, acc)));
    } else if (al_equal(hn, "export-c")) {
      const code = xarRenderExportC(f, env, "cpp");
      const ann = (al_truthy(annotate) ? xarCppAnnotateLine(f) : "");
      return xarCppRenderPass1(rem, lastTy, allTys, fwdTypes, defined, splitMods, splitStates, stbl, annotate, env, docmap, docPfx, cons(code, cons(ann, acc)));
    } else if (al_truthy(xarTraitFormP(f))) {
      const code = xarCppRenderTraitEnv(f, env, stbl);
      const ann = (al_truthy(annotate) ? xarCppAnnotateLine(f) : "");
      const doc = xarCppRenderDocblockFor(f, docmap, docPfx, idx);
      return xarCppRenderPass1(rem, lastTy, allTys, fwdTypes, defined, splitMods, splitStates, stbl, annotate, env, docmap, docPfx, cons(code, cons(doc, cons(ann, acc))));
    } else if (al_equal(hn, "module")) {
      const cpfx = (al_equal(docPfx, "t:") ? ("m:" + al_str(idx) + ":") : "");
      if (splitMods.has(idx)) {
        const [p1Code, mstate] = xarCppRenderModuleP1(f, env, stbl, annotate, docmap, cpfx);
        const ann = ((al_truthy(annotate) && (al_len(p1Code) > 0n)) ? xarCppAnnotateLine(f) : "");
        const doc = ((al_len(p1Code) > 0n) ? xarCppRenderDocblockFor(f, docmap, docPfx, idx) : "");
        const acc2 = ((al_len(p1Code) > 0n) ? cons(p1Code, cons(doc, cons(ann, acc))) : acc);
        return xarCppRenderPass1(rem, lastTy, allTys, fwdTypes, defined, splitMods, mapPut(splitStates, idx, mstate), stbl, annotate, env, docmap, docPfx, acc2);
      } else {
        const code = xarCppRenderModuleEnv(f, env, stbl, annotate, docmap, cpfx);
        const ann = (al_truthy(annotate) ? xarCppAnnotateLine(f) : "");
        const doc = xarCppRenderDocblockFor(f, docmap, docPfx, idx);
        return xarCppRenderPass1(rem, lastTy, allTys, fwdTypes, defined, splitMods, splitStates, stbl, annotate, env, docmap, docPfx, cons(code, cons(doc, cons(ann, acc))));
      }
    } else {
      const [_ts, traw, _tps] = xarSplitTypeHdr(head(tail(f)));
      const cn = xarCppDeclPascal(traw, cm, stbl, kw);
      const tlow = stringDowncase(traw);
      if ((!(al_equal((lastTy.get(cn) ?? null), idx)))) {
        return xarCppRenderPass1(rem, lastTy, allTys, fwdTypes, defined, splitMods, splitStates, stbl, annotate, env, docmap, docPfx, acc);
      } else {
        const undefSet = xarCppDiffSets(mapKeys(allTys), defined, new Map());
        const code = (al_truthy(xarStrEq2(hn, "struct", "defstruct")) ? xarCppRenderDefstructEnv(f, env, stbl, fwdTypes, undefSet) : (al_truthy(xarStrEq2(hn, "data", "deftype")) ? xarCppRenderDataEnv(f, env, stbl, fwdTypes, undefSet) : (al_equal(hn, "newtype") ? xarT21aRenderCppDecl(f, env, stbl) : xarCppRenderTypeAliasEnv(f, env, stbl))));
        const ann = (al_truthy(annotate) ? xarCppAnnotateLine(f) : "");
        const doc = xarCppRenderDocblockFor(f, docmap, docPfx, idx);
        return xarCppRenderPass1(rem, lastTy, allTys, fwdTypes, mapPut(defined, tlow, true), splitMods, splitStates, stbl, annotate, env, docmap, docPfx, cons(code, cons(doc, cons(ann, acc))));
      }
    }
  }
}

/** Add both bare symbol and trailing `/member` suffix into `acc` so cross-module references match split-module forward decls. */
export function xarCppAddMemberRefs(ks: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const s = head(ks);
    const sl = xarLastSlashLoop(s, 0n, al_len(s), -1n);
    const a1 = mapPut(acc, s, true);
    const a2 = (
      ((sl > 0n) && (al_wrap((sl + 1n)) < al_len(s)))
        ? mapPut(a1, al_sub(s, al_wrap((sl + 1n)), al_len(s)), true)
        : a1
    );
    return xarCppAddMemberRefs(tail(ks), a2);
  }
}

/** Collect prototypes for functions inside a split module referenced by any earlier form in the enclosing scope. */
export function xarCppCollectModNeededProtos(body: unknown, idx: unknown, lastVal: unknown, wantRefs: unknown, menv: unknown, stbl: unknown, acc: unknown): unknown {
  if ((body === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const f = head(body);
    const kw = xarEnvKw(menv);
    const cm = xarEnvCurmod(menv);
    const [fraw, ktag] = xarCppFnFormInfo(f);
    const isSurv = (
      al_bool((!(fraw === null))) &&
      al_equal((lastVal.get(xarCppFnNameFor(fraw, cm, kw)) ?? null), idx)
    );
    const proto = ((al_truthy(isSurv) && wantRefs.has(fraw)) ? xarCppRenderDefunProto(f, ktag, menv, stbl) : "");
    const acc2 = ((al_len(proto) > 0n) ? cons(proto, acc) : acc);
    return xarCppCollectModNeededProtos(tail(body), al_wrap((idx + 1n)), lastVal, wantRefs, menv, stbl, acc2);
  }
}

/** Emit `namespace M { protos... }` forward decls for split modules whose functions are referenced by earlier enclosing forms. */
export function xarCppEmitSplitModFwds(forms: unknown, idx: unknown, splitMods: unknown, splitStates: unknown, seenRefs: unknown, stbl: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const f = head(forms);
    const rem = tail(forms);
    if (splitMods.has(idx)) {
      const st = (splitStates.get(idx) ?? null);
      const ns = al_at(st, 0n);
      const body = al_at(st, 1n);
      const menv1 = al_at(st, 2n);
      const mlastVal = al_at(st, 3n);
      const want = xarCppAddMemberRefs(mapKeys(seenRefs), new Map());
      const protos = xarCppCollectModNeededProtos(body, 0n, mlastVal, want, menv1, stbl, null);
      const blk = (
        (al_len(protos) === 0n)
          ? ""
          : ("namespace " + ns + " {\n" + protos + "}  // namespace " + ns + "\n\n")
      );
      const seen2 = xarCppCollectFormRefs(f, seenRefs);
      return xarCppEmitSplitModFwds(rem, al_wrap((idx + 1n)), splitMods, splitStates, seen2, stbl, ((al_len(blk) > 0n) ? cons(blk, acc) : acc));
    } else {
      const skip = (
        pairp(f) &&
        (symbolp(head(f)) && (al_eq(head(f), sym("export")) || al_eq(head(f), sym("import"))))
      );
      const seen2 = (al_truthy(skip) ? seenRefs : xarCppCollectFormRefs(f, seenRefs));
      return xarCppEmitSplitModFwds(rem, al_wrap((idx + 1n)), splitMods, splitStates, seen2, stbl, acc);
    }
  }
}

/** Render the Pass 2 (value definitions, internal forward decls, and init blocks) half of a split `(module ...)`. */
export function xarCppRenderModuleP2(mstate: unknown, stbl: unknown, annotate: unknown, docmap: unknown): unknown {
  const ns = al_at(mstate, 0n);
  const body = al_at(mstate, 1n);
  const menv1 = al_at(mstate, 2n);
  const mlastVal = al_at(mstate, 3n);
  const mp2 = al_at(mstate, 4n);
  const msplit = al_at(mstate, 5n);
  const msplitSt = al_at(mstate, 6n);
  const cpfx = al_at(mstate, 7n);
  const [mfnFwds, mfwdSet] = xarCppCollectFwdDeclsLoop(body, 0n, mlastVal, null, new Map(), menv1, stbl, null, new Map());
  const msplitFwds = (
    (al_len(mapKeys(msplit)) === 0n)
      ? ""
      : xarCppEmitSplitModFwds(body, 0n, msplit, msplitSt, new Map(), stbl, null)
  );
  const mp2Str = xarCppRenderPass2(mp2, mlastVal, msplitSt, mapPut(stbl, "__cpp_fwd_fns", mfwdSet), annotate, menv1, docmap, cpfx, null);
  const inner = (mfnFwds + msplitFwds + mp2Str);
  if ((al_len(inner) === 0n)) {
    return "";
  } else {
    return ("namespace " + ns + " {\n\n" + inner + "}  // namespace " + ns + "\n\n");
  }
}

/** Render Pass 2 forms (`def`/`defmacro`/`defvar`/split module values/top-level exprs) skipping shadowed redefinitions. */
export function xarCppRenderPass2(items: unknown, lastVal: unknown, splitStates: unknown, stbl: unknown, annotate: unknown, env: unknown, docmap: unknown, docPfx: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const item = head(items);
    const idx = head(item);
    const f = tail(item);
    const rem = tail(items);
    const kw = xarEnvKw(env);
    const cm = xarEnvCurmod(env);
    if (al_truthy(xarImplFormP(f))) {
      const code = xarCppRenderImplEnv(f, env, stbl);
      const ann = (al_truthy(annotate) ? xarCppAnnotateLine(f) : "");
      const doc = xarCppRenderDocblockFor(f, docmap, docPfx, idx);
      return xarCppRenderPass2(rem, lastVal, splitStates, stbl, annotate, env, docmap, docPfx, cons(code, cons(doc, cons(ann, acc))));
    } else if (al_truthy(xarCppIsFnOrMacroP(f))) {
      const [fraw, ktag] = xarCppFnFormInfo(f);
      const cn = xarCppFnNameFor(fraw, cm, kw);
      if ((!(al_equal((lastVal.get(cn) ?? null), idx)))) {
        return xarCppRenderPass2(rem, lastVal, splitStates, stbl, annotate, env, docmap, docPfx, acc);
      } else {
        const code = xarCppRenderDefunEnv(f, ktag, env, stbl);
        const ann = (al_truthy(annotate) ? xarCppAnnotateLine(f) : "");
        const doc = xarCppRenderDocblockFor(f, docmap, docPfx, idx);
        return xarCppRenderPass2(rem, lastVal, splitStates, stbl, annotate, env, docmap, docPfx, cons(code, cons(doc, cons(ann, acc))));
      }
    } else if ((pairp(f) &&
      symbolp(head(f)) &&
      al_equal(al_str(head(f)), "defvar") &&
      (xarProperListLen(f) >= 2n) &&
      symbolp(head(tail(f))))) {
      const vn = xarCppSanitizeIdent(al_str(head(tail(f))), kw);
      if ((!(al_equal((lastVal.get(vn) ?? null), idx)))) {
        return xarCppRenderPass2(rem, lastVal, splitStates, stbl, annotate, env, docmap, docPfx, acc);
      } else {
        const vval = ((xarProperListLen(f) >= 3n) ? xarCppRenderExpr(head(tail(tail(f))), env, stbl) : "nullptr");
        const ann = (al_truthy(annotate) ? xarCppAnnotateLine(f) : "");
        const doc = xarCppRenderDocblockFor(f, docmap, docPfx, idx);
        return xarCppRenderPass2(rem, lastVal, splitStates, stbl, annotate, env, docmap, docPfx, cons(("inline auto " + vn + " = " + vval + ";\n\n"), cons(doc, cons(ann, acc))));
      }
    } else if ((pairp(f) &&
      symbolp(head(f)) &&
      al_equal(al_str(head(f)), "module") &&
      (xarProperListLen(f) >= 2n) &&
      symbolp(head(tail(f))))) {
      const mstate = ((splitStates === null) ? null : (splitStates.get(idx) ?? null));
      if ((!(mstate === null))) {
        const code = xarCppRenderModuleP2(mstate, stbl, annotate, docmap);
        const hadP1 = al_at(mstate, 8n);
        const ann = (
          (al_truthy(annotate) && (!al_truthy(hadP1)) && (al_len(code) > 0n))
            ? xarCppAnnotateLine(f)
            : ""
        );
        const doc = (
          ((!al_truthy(hadP1)) && (al_len(code) > 0n))
            ? xarCppRenderDocblockFor(f, docmap, docPfx, idx)
            : ""
        );
        const acc2 = ((al_len(code) > 0n) ? cons(code, cons(doc, cons(ann, acc))) : acc);
        return xarCppRenderPass2(rem, lastVal, splitStates, stbl, annotate, env, docmap, docPfx, acc2);
      } else {
        const cpfx = (al_equal(docPfx, "t:") ? ("m:" + al_str(idx) + ":") : "");
        const code = xarCppRenderModuleEnv(f, env, stbl, annotate, docmap, cpfx);
        const ann = (al_truthy(annotate) ? xarCppAnnotateLine(f) : "");
        const doc = xarCppRenderDocblockFor(f, docmap, docPfx, idx);
        return xarCppRenderPass2(rem, lastVal, splitStates, stbl, annotate, env, docmap, docPfx, cons(code, cons(doc, cons(ann, acc))));
      }
    } else {
      const muts0 = xarCppCollectMuts(f, new Map());
      const muts = ((al_len(mapKeys(muts0)) === 0n) ? null : muts0);
      const stblIn = mapPut(xarCppStblInFn(stbl), "__cpp_muts", muts);
      const code = ("[[maybe_unused]] static const int xar_init_" + al_str(idx) + " = []() -> int {\n" + xarCppRenderStmts([f], "void", 1n, env, stblIn, null, null) + "  return 0;\n}();\n\n");
      const ann = (al_truthy(annotate) ? xarCppAnnotateLine(f) : "");
      return xarCppRenderPass2(rem, lastVal, splitStates, stbl, annotate, env, docmap, docPfx, cons(code, cons(ann, acc)));
    }
  }
}

/** Render a full C++20 scope (top-level or namespace): type forward decls -> Pass 1 types/imports/modules -> O(N) struct/fn/macro/split-mod forward decls -> Pass 2 defs/inits. */
export function xarCppRenderScope(forms: unknown, env: unknown, stbl: unknown, annotate: unknown, docmap: unknown, docPfx: unknown): unknown {
  const [lastVal, lastTy, allTys, rawVals] = xarCppScopeLastDefs(forms, 0n, env, stbl, new Map(), new Map(), new Map(), new Map());
  const [p1, p2, splitMods] = xarCppPartitionScope(forms, 0n, rawVals, null, null, new Map());
  const needFwd = xarCppFindFwdTypes(forms, 0n, lastTy, allTys, new Map(), env, stbl, new Map());
  const typeFwds = xarCppEmitFwdTypesLoop(forms, 0n, lastTy, needFwd, env, stbl, null);
  const [env1, p1Str, splitStates] = xarCppRenderPass1(p1, lastTy, allTys, needFwd, new Map(), splitMods, new Map(), stbl, annotate, env, docmap, docPfx, null);
  const t15Specs = xarT15CppCollectImplDecls(forms, env1, stbl, null);
  const [fnFwds0, fwdSet] = xarCppCollectFwdDeclsLoop(forms, 0n, lastVal, rawVals, new Map(), env1, stbl, null, new Map());
  const fnFwds = (
    (al_len(fnFwds0) === 0n)
      ? ""
      : (xarCppCollectStructFwdsLoop(forms, 0n, lastTy, env1, stbl, null) + fnFwds0)
  );
  const splitFwds = (
    (al_len(mapKeys(splitMods)) === 0n)
      ? ""
      : xarCppEmitSplitModFwds(forms, 0n, splitMods, splitStates, new Map(), stbl, null)
  );
  const p2Str = xarCppRenderPass2(p2, lastVal, splitStates, mapPut(stbl, "__cpp_fwd_fns", fwdSet), annotate, env1, docmap, docPfx, null);
  return (typeFwds + p1Str + t15Specs + fnFwds + splitFwds + p2Str);
}

/** Render a `(module ...)` block as a C++20 `namespace mod::path { ... }  // namespace mod::path` block. */
export function xarCppRenderModuleEnv(form: unknown, env: unknown, stbl: unknown, annotate: unknown, docmap: unknown, docPfx: unknown): unknown {
  const mname = al_str(head(tail(form)));
  const mlow = stringDowncase(mname);
  const kw = xarEnvKw(env);
  const ns = xarCppFmtModPath(mname, kw);
  const body = tail(tail(form));
  const menv0 = xarEnvWithMod(xarEnvWithUsed(xarCppEnvEmpty(stbl), xarEnvUsed(env)), mlow, new Map(), new Map());
  const menv = xarCppEnvSeedTopDefs(body, menv0);
  const bstr = xarCppRenderScope(body, menv, stbl, annotate, docmap, docPfx);
  return ("namespace " + ns + " {\n\n" + bstr + "}  // namespace " + ns + "\n\n");
}

