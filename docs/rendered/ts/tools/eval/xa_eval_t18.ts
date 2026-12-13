// [Alien pure view (ts) | 114 fns, 0 structs | 10 effectful]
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

/** Unique sentinel marking pending Phase 2 record defaults inside a Phase 1 lenv prefix. */
export function xaeT18DfltTag(): unknown {
  return null;
}

/** True when `pat` is a `(record ...)` pattern form. */
export function xaeT18RecPatP(pat: unknown): boolean {
  return (
    pairp(pat) &&
    (
      symbolp(head(pat)) &&
      (al_bool((!(head(pat) === null))) && al_equal(stringDowncase(al_str(head(pat))), "record"))
    )
  );
}

/** True when `pat` is a `(: ...)` type pattern form. */
export function xaeT18TyPatP(pat: unknown): boolean {
  return (
    pairp(pat) &&
    (
      symbolp(head(pat)) &&
      (al_bool((!(head(pat) === null))) && al_equal(stringDowncase(al_str(head(pat))), ":"))
    )
  );
}

/** True when `x` is a valid non-nil, non-t, non-`_`, non-keyword variable symbol for binding forms. */
export function xaeT18ValidVarSymP(x: unknown): boolean {
  if (((x === null) || al_eq(x, true) || (!symbolp(x)))) {
    return null;
  } else {
    const s = stringDowncase(al_str(x));
    return (
      al_bool((!(al_equal(s, "nil")))) &&
      (
        al_bool((!(al_equal(s, "t")))) &&
        (al_bool((!(al_equal(s, "_")))) && al_bool((!al_truthy(xaeT15KwSymP(s)))))
      )
    );
  }
}

/** True when `x` is the symbol `t` or `nil` (returns "t", "nil", or nil). */
// local
function xaeT18BoolLitName(x: unknown): unknown {
  if ((x === null)) {
    return "nil";
  } else if (al_eq(x, true)) {
    return "t";
  } else if (symbolp(x)) {
    const s = stringDowncase(al_str(x));
    if (al_equal(s, "nil")) {
      return "nil";
    } else if (al_equal(s, "t")) {
      return "t";
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Validates the binder slot of `(:k :opt x dflt)`, rejecting t/nil (pun diagnostic) and refutable patterns. */
// local
function xaeT18ChkDfltBinder(fp: unknown, k: unknown, x: unknown, allowAdt: unknown, dvarP: unknown): boolean {
  const bl = xaeT18BoolLitName(x);
  if ((!(bl === null))) {
    return xaeRaise(("Match error: record pattern pun " + xaeFormatSexp(fp) + " cannot bind " + bl + "; write (" + xaeFormatSexp(k) + " name)"));
  } else if ((!symbolp(x))) {
    return xaeRaise(("Match error: record pattern default for " + xaeFormatSexp(k) + " needs a binder or _ (a refutable pattern cannot follow a default)"));
  } else if (al_truthy((() => {
    const low = stringDowncase(al_str(x));
    return ((!(al_equal(low, "_"))) ? dvarP(low) : null);
  })())) {
    return xaeRaise(("Match error: record pattern default for " + stringDowncase(al_str(k)) + " needs a binder or _ (a variant is not a binder)"));
  } else {
    return true;
  }
}

/** Raises the canonical malformed record field pattern diagnostic for `fp`. */
// local
function xaeT18BadFpat(fp: unknown): unknown {
  return xaeRaise(("Match error: malformed record field pattern " + xaeFormatSexp(fp) + ", expected (:k), (:k p), (:k :opt p) or (:k :opt binder default)"));
}

/** True when `x` is the keyword symbol `:opt` (case-insensitive). */
// local
function xaeT18OptKwP(x: unknown): boolean {
  return (symbolp(x) && (al_bool((!(x === null))) && al_equal(stringDowncase(al_str(x)), ":opt")));
}

/** Parses one record field pattern into `#(klow ksym mode subpat dflt fp)` with exact Section 6 diagnostics. */
// local
function xaeT18ParseFpat(fp: unknown, seen: unknown, inOr: boolean, allowAdt: boolean, dvarP: unknown): unknown {
  const n = (pairp(fp) ? xaeProperListLenLoop(fp, 0n) : -1n);
  if (((n < 1n) || (n > 4n))) {
    return xaeT18BadFpat(fp);
  } else {
    const k = head(fp);
    const klow = ((symbolp(k) && (!(k === null))) ? stringDowncase(al_str(k)) : "");
    if ((!al_truthy(xaeT15KwSymP(klow)))) {
      return xaeRaise(("Match error: record pattern key must be a keyword symbol, got " + xaeFormatSexp(k)));
    } else if (seen.has(klow)) {
      return xaeRaise(("Match error: duplicate record pattern key " + xaeFormatSexp(k)));
    } else if ((n === 1n)) {
      const ks = al_str(k);
      const bstr = al_sub(ks, 1n, al_len(ks));
      const blow = stringDowncase(bstr);
      if ((al_equal(blow, "t") || al_equal(blow, "nil"))) {
        return xaeRaise(("Match error: record pattern pun " + xaeFormatSexp(fp) + " cannot bind " + blow + "; write (" + xaeFormatSexp(k) + " name)"));
      } else if (((!(al_equal(blow, "_"))) && al_truthy(dvarP(blow)))) {
        return xaeRaise(("Match error: record pattern pun (" + klow + ") names a variant; write (" + klow + " name)"));
      } else {
        return [klow, stringToSymbol(klow), sym("pun"), stringToSymbol(bstr), null, fp];
      }
    } else if ((n === 2n)) {
      if (al_truthy(xaeT18OptKwP(head(tail(fp))))) {
        return xaeT18BadFpat(fp);
      } else {
        return [klow, stringToSymbol(klow), sym("req"), head(tail(fp)), null, fp];
      }
    } else if ((n === 3n)) {
      if ((!al_truthy(xaeT18OptKwP(head(tail(fp)))))) {
        return xaeT18BadFpat(fp);
      } else {
        return [klow, stringToSymbol(klow), sym("opt"), nth(2n, fp), null, fp];
      }
    } else {
      if ((!al_truthy(xaeT18OptKwP(head(tail(fp)))))) {
        return xaeT18BadFpat(fp);
      } else if (al_truthy(inOr)) {
        return xaeRaise("Match error: record pattern defaults are not allowed inside an or pattern");
      } else {
        xaeT18ChkDfltBinder(fp, k, nth(2n, fp), allowAdt, dvarP);
        return [klow, stringToSymbol(klow), sym("dflt"), nth(2n, fp), nth(3n, fp), fp];
      }
    }
  }
}

/** Walks `(cdr pat)` of a `(record ...)` pattern into `#(closed fields)` in written order. */
// local
function xaeT18ParseRecLoop(xs: unknown, seen: unknown, acc: unknown, inOr: boolean, allowAdt: boolean, dvarP: unknown): unknown {
  if ((xs === null)) {
    return [true, reverse(acc)];
  } else {
    const el = head(xs);
    const rest = tail(xs);
    if ((symbolp(el) && (!(el === null)) && al_equal(stringDowncase(al_str(el)), "&open"))) {
      if ((rest === null)) {
        return [null, reverse(acc)];
      } else {
        return xaeRaise("Match error: &open must end a record pattern");
      }
    } else {
      const fld = xaeT18ParseFpat(el, seen, inOr, allowAdt, dvarP);
      return xaeT18ParseRecLoop(rest, mapPut(seen, al_at(fld, 0n), true), cons(fld, acc), inOr, allowAdt, dvarP);
    }
  }
}

/** Validates and parses `(record fpat ... [&open])` into `#(closed fields)`. */
export function xaeT18ParseRecPat(pat: unknown, inOr: boolean, allowAdt: boolean, dvarP: unknown): unknown {
  if ((!al_truthy(xaeProperListP(tail(pat))))) {
    return xaeRaise("match: invalid pattern list");
  } else {
    return xaeT18ParseRecLoop(tail(pat), new Map(), null, inOr, allowAdt, dvarP);
  }
}

/** Validates and parses `(: p T)` into `(p . T)`, raising the exact Section 6 diagnostic if malformed. */
export function xaeT18ParseTyPat(pat: unknown): unknown {
  if ((pairp(pat) &&
    al_truthy(xaeProperListP(tail(pat))) &&
    (xaeProperListLenLoop(tail(pat), 0n) === 2n))) {
    return cons(head(tail(pat)), nth(2n, pat));
  } else {
    return xaeRaise(("Match error: type pattern expects (: pattern type), got " + xaeFormatSexp(pat)));
  }
}

/** Extracts the active generic type-parameter map from an evaluator lexical environment, or an empty map. */
export function xaeT18LenvTpset(lenv: unknown): unknown {
  const hit = xaeLenvFind(sym("__xa_tscope"), lenv);
  if ((pairp(hit) && pairp(tail(hit)))) {
    return head(tail(hit));
  } else {
    return new Map();
  }
}

/** Evaluates a builtin leaf type name against `val`, returning `(ok . bool)` or `'unknown` if not a builtin leaf. */
// local
function xaeT18LeafTest(s: string, val: unknown): unknown {
  if ((al_equal(s, "i64") || al_equal(s, "fixnum"))) {
    return cons(sym("ok"), (numberp(val) ? ((!f64p(val)) ? xaeFix61p(val) : null) : null));
  } else if ((al_equal(s, "int") || al_equal(s, "integer"))) {
    return cons(sym("ok"), (numberp(val) && al_bool((!f64p(val)))));
  } else if ((al_equal(s, "num") || al_equal(s, "number"))) {
    return cons(sym("ok"), (numberp(val) || f64p(val)));
  } else if ((al_equal(s, "f64") || al_equal(s, "float"))) {
    return cons(sym("ok"), f64p(val));
  } else if ((al_equal(s, "str") || al_equal(s, "string"))) {
    return cons(sym("ok"), stringp(val));
  } else if ((al_equal(s, "sym") || al_equal(s, "symbol"))) {
    return cons(sym("ok"), (symbolp(val) && al_bool((!(val === null)))));
  } else if ((al_equal(s, "bool") || al_equal(s, "boolean"))) {
    return cons(sym("ok"), (al_eq(val, true) || al_bool((val === null))));
  } else if (al_equal(s, "nil")) {
    return cons(sym("ok"), al_bool((val === null)));
  } else if (al_equal(s, "any")) {
    return cons(sym("ok"), true);
  } else if (al_equal(s, "list")) {
    return cons(sym("ok"), (al_bool((val === null)) || pairp(val)));
  } else if (al_equal(s, "pair")) {
    return cons(sym("ok"), pairp(val));
  } else if ((al_equal(s, "vec") || al_equal(s, "vector") || al_equal(s, "tuple"))) {
    return cons(sym("ok"), xaeVecp(val));
  } else if (al_equal(s, "pvec")) {
    return cons(sym("ok"), (al_truthy(xaePlainVecP(val)) ? pvecp(val) : null));
  } else if (al_equal(s, "map")) {
    return cons(sym("ok"), xaeMapp(val));
  } else if (al_equal(s, "strbuf")) {
    return cons(sym("ok"), strbufp(val));
  } else if (al_equal(s, "slice")) {
    return cons(sym("ok"), slicep(val));
  } else if ((al_equal(s, "fn") || al_equal(s, "function"))) {
    return cons(sym("ok"), (al_truthy(functionp(val)) ? al_bool((!al_truthy(xaeFuturep(val)))) : null));
  } else if (al_equal(s, "pid")) {
    return cons(sym("ok"), pidp(val));
  } else if (al_equal(s, "future")) {
    return cons(sym("ok"), xaeFuturep(val));
  } else if (al_equal(s, "i64-vec")) {
    return cons(sym("ok"), al_bool(Array.isArray(val)));
  } else if (al_equal(s, "f64-vec")) {
    return cons(sym("ok"), al_bool((val instanceof Float64Array)));
  } else if (al_equal(s, "f32-vec")) {
    return cons(sym("ok"), al_bool((val instanceof Float32Array)));
  } else if (al_equal(s, "i32-vec")) {
    return cons(sym("ok"), al_bool((val instanceof Int32Array)));
  } else if (al_equal(s, "u8-vec")) {
    return cons(sym("ok"), al_bool((val instanceof Uint8Array)));
  } else {
    return sym("unknown");
  }
}

/** True when `s` is a testable builtin leaf type name. */
// local
function xaeT18BuiltinLeafP(s: string): boolean {
  return pairp(xaeT18LeafTest(s, null));
}

/** Tests `val` against a nominal struct, newtype, or ADT name in `smap`, returning `(ok . bool)` or `'unknown`. */
// local
function xaeT18NominalTest(nm: unknown, val: unknown, smap: unknown): unknown {
  const st = xaeStructLookup(nm, smap);
  if ((!(st === null))) {
    return cons(
      sym("ok"),
      al_bool((!(xaePatternPayload(val, head(st), al_wrap((tail(st) + 1n)), smap) === null)))
    );
  } else {
    const low = stringDowncase(al_str(nm));
    const dt = (smap.get(stringToSymbol(("__dtype:" + low))) ?? null);
    if (al_truthy(xaeT21aIsNewtypeP(low, smap))) {
      return cons(sym("ok"), xaeT21aTypePatTest(low, val, smap));
    } else if ((dt === null)) {
      return sym("unknown");
    } else {
      return cons(
        sym("ok"),
        (
          al_truthy(xaePlainVecP(val))
            ? (
              (al_len(val) >= 1n)
                ? (() => {
                  const tg = al_at(val, 0n);
                  return (
                    numberp(tg)
                      ? (
                        (!f64p(tg))
                          ? (
                            al_truthy(xaeFix61p(tg))
                              ? (al_bool((tg >= head(dt))) && al_bool((tg < al_wrap((head(dt) + tail(dt))))))
                              : null
                          )
                          : null
                      )
                      : null
                  );
                })()
                : null
            )
            : null
        )
      );
    }
  }
}

/** Tests every field of a parsed record type against map value `val` using strict T18 field tests. */
// local
function xaeT18RectypeFieldsTest(fields: unknown, val: unknown, smap: unknown, tpset: unknown, presentCnt: bigint): unknown {
  if ((fields === null)) {
    return [true, presentCnt];
  } else {
    const f = head(fields);
    const ksym = stringToSymbol(al_at(f, 0n));
    const optp = al_at(f, 1n);
    const ft = al_at(f, 2n);
    const fv = (val.get(ksym) ?? null);
    const pres = (al_truthy(fv) ? true : al_bool(val.has(ksym)));
    if (((!al_truthy(optp)) && (!al_truthy(pres)))) {
      return [null, 0n];
    } else if ((!al_truthy(pres))) {
      return xaeT18RectypeFieldsTest(tail(fields), val, smap, tpset, presentCnt);
    } else if ((!(al_truthy(xaeT18TypeTestP(ft, fv, smap, tpset))))) {
      return [null, 0n];
    } else {
      return xaeT18RectypeFieldsTest(tail(fields), val, smap, tpset, al_wrap((presentCnt + 1n)));
    }
  }
}

/** Tests an `(or T1 ...)` type pattern member list against `val`. */
// local
function xaeT18OrTypeTest(ts: unknown, val: unknown, smap: unknown, tpset: unknown): boolean {
  if ((ts === null)) {
    return null;
  } else if (al_truthy(xaeT18TypeTestP(head(ts), val, smap, tpset))) {
    return true;
  } else {
    return xaeT18OrTypeTest(tail(ts), val, smap, tpset);
  }
}

/** Tests a compound expanded type `(hs ...)` against `val` per Contract Section 3. */
// local
function xaeT18CompoundTypeTest(ty: unknown, rawTy: unknown, val: unknown, smap: unknown, tpset: unknown): boolean {
  const hd = head(ty);
  const args = tail(ty);
  const hs = stringDowncase(al_str(hd));
  const n = xaeProperListLenLoop(args, 0n);
  if ((n < 0n)) {
    return xaeRaise(("Match error: type pattern cannot test " + xaeFormatSexp(rawTy)));
  } else if ((al_equal(hs, "quote") && (n === 1n))) {
    const qv = head(args);
    if ((symbolp(qv) && (!(qv === null)) && (!(al_eq(qv, true))) && (al_len(al_str(qv)) > 0n))) {
      return al_eq(val, qv);
    } else {
      return xaeRaise(("Type error: invalid quoted type '" + xaeFormatSexp(qv) + ", expected a symbol literal"));
    }
  } else if ((al_equal(hs, "?") && (n === 1n))) {
    return ((val === null) ? true : xaeT18TypeTestP(head(args), val, smap, tpset));
  } else if ((al_equal(hs, "or") && (n >= 1n))) {
    return xaeT18OrTypeTest(args, val, smap, tpset);
  } else if (al_truthy(xaeT15RecordHeadP(hs))) {
    if ((!al_truthy(xaeMapp(val)))) {
      return null;
    } else {
      const rec = xaeT15ParseRecord(ty);
      const bv = (al_truthy(xaeNanMapP(val)) ? xaeNanMapBase(val) : val);
      const [ok, pcnt] = xaeT18RectypeFieldsTest(al_at(rec, 1n), bv, smap, tpset, 0n);
      return (
        al_truthy(ok)
          ? (al_bool((!(al_truthy(al_at(rec, 0n))))) || al_bool((xaeMapLenVal(val) === pcnt)))
          : null
      );
    }
  } else if ((al_equal(hs, "struct") && (n === 1n) && symbolp(head(args)))) {
    return xaeT18TypeTestP(head(args), val, smap, tpset);
  } else if ((al_equal(hs, "list") && (n === 1n))) {
    return (al_bool((val === null)) || pairp(val));
  } else if ((al_equal(hs, "pair") && (n === 2n))) {
    return pairp(val);
  } else if (((al_equal(hs, "vec") || al_equal(hs, "vector")) && ((n === 1n) || (n === 2n)))) {
    return xaeVecp(val);
  } else if ((al_equal(hs, "tuple") && (n >= 1n))) {
    return xaeVecp(val);
  } else if ((al_equal(hs, "pvec") && (n === 1n))) {
    return (al_truthy(xaePlainVecP(val)) ? pvecp(val) : null);
  } else if ((al_equal(hs, "map") && (n === 2n))) {
    return xaeMapp(val);
  } else if (((al_equal(hs, "fn") || al_equal(hs, "function")) && ((n === 2n) || (n === 3n)))) {
    return (al_truthy(functionp(val)) ? al_bool((!al_truthy(xaeFuturep(val)))) : null);
  } else if ((al_equal(hs, "pid") && (n === 1n))) {
    return pidp(val);
  } else if ((al_equal(hs, "future") && (n === 1n))) {
    return xaeFuturep(val);
  } else if ((al_equal(hs, "i64-vec") && (n === 1n))) {
    return al_bool(Array.isArray(val));
  } else if ((al_equal(hs, "f64-vec") && (n === 1n))) {
    return al_bool((val instanceof Float64Array));
  } else if ((al_equal(hs, "f32-vec") && (n === 1n))) {
    return al_bool((val instanceof Float32Array));
  } else if ((al_equal(hs, "i32-vec") && (n === 1n))) {
    return al_bool((val instanceof Int32Array));
  } else if ((al_equal(hs, "u8-vec") && (n === 1n))) {
    return al_bool((val instanceof Uint8Array));
  } else if ((al_equal(hs, "dyn") && (n === 1n))) {
    const sp = xaeT18bTryParseDynSpec(head(args));
    return xaeRaise(("Match error: type pattern cannot test (dyn " + ((sp === null) ? xaeFormatSexp(head(args)) : al_at(sp, 0n)) + "); call a trait method instead"));
  } else if (al_truthy(xaeT12RefineP(ty, smap, tpset))) {
    return xaeT18TypeTestP(head(ty), val, smap, tpset);
  } else {
    const nr = xaeT18NominalTest(hd, val, smap);
    if (pairp(nr)) {
      return tail(nr);
    } else {
      return xaeRaise(("Match error: type pattern cannot test " + xaeFormatSexp(rawTy)));
    }
  }
}

/** Evaluates runtime type test `test(T, val)` for `(: p T)` after expanding type aliases. */
export function xaeT18TypeTestP(rawTy: unknown, val: unknown, smap: unknown, tpset: unknown): boolean {
  const ty = xaeExpandType(rawTy, smap, tpset, new Map(), new Map());
  if ((ty === null)) {
    return al_bool((val === null));
  } else if (symbolp(ty)) {
    const low = stringDowncase(al_str(ty));
    if (tpset.has(low)) {
      return xaeRaise(("Match error: type pattern cannot test " + xaeFormatSexp(rawTy)));
    } else {
      const lr = xaeT18LeafTest(low, val);
      if (pairp(lr)) {
        return tail(lr);
      } else {
        const nr = xaeT18NominalTest(ty, val, smap);
        if (pairp(nr)) {
          return tail(nr);
        } else {
          return xaeRaise(("Match error: type pattern cannot test " + xaeFormatSexp(rawTy)));
        }
      }
    }
  } else if ((pairp(ty) && symbolp(head(ty)) && (!(head(ty) === null)))) {
    return xaeT18CompoundTypeTest(ty, rawTy, val, smap, tpset);
  } else {
    return xaeRaise(("Match error: type pattern cannot test " + xaeFormatSexp(rawTy)));
  }
}

/** Validates every field type of a parsed record type using `chk-fn`. */
// local
function xaeT18ChkRecFtypes(fields: unknown, chkFn: unknown): boolean {
  if ((fields === null)) {
    return true;
  } else {
    chkFn(al_at(head(fields), 2n));
    return xaeT18ChkRecFtypes(tail(fields), chkFn);
  }
}

/** Validates every member of a type list using `chk-fn`. */
// local
function xaeT18ChkTyList(ts: unknown, chkFn: unknown): boolean {
  if ((ts === null)) {
    return true;
  } else {
    chkFn(head(ts));
    return xaeT18ChkTyList(tail(ts), chkFn);
  }
}

/** Validates a compound expanded type is testable, parameterized by nominal-exists predicate and recursive checker. */
// local
function xaeT18ChkCompoundTy(ty: unknown, rawTy: unknown, nomP: unknown, refineP: unknown, recChk: unknown): boolean {
  const hd = head(ty);
  const args = tail(ty);
  const hs = stringDowncase(al_str(hd));
  const n = xaeProperListLenLoop(args, 0n);
  if ((n < 0n)) {
    return xaeRaise(("Match error: type pattern cannot test " + xaeFormatSexp(rawTy)));
  } else if ((al_equal(hs, "quote") && (n === 1n))) {
    const qv = head(args);
    if ((symbolp(qv) && (!(qv === null)) && (!(al_eq(qv, true))) && (al_len(al_str(qv)) > 0n))) {
      return true;
    } else {
      return xaeRaise(("Type error: invalid quoted type '" + xaeFormatSexp(qv) + ", expected a symbol literal"));
    }
  } else if ((al_equal(hs, "?") && (n === 1n))) {
    return recChk(head(args));
  } else if ((al_equal(hs, "or") && (n >= 1n))) {
    return xaeT18ChkTyList(args, recChk);
  } else if (al_truthy(xaeT15RecordHeadP(hs))) {
    return xaeT18ChkRecFtypes(al_at(xaeT15ParseRecord(ty), 1n), recChk);
  } else if ((al_equal(hs, "struct") && (n === 1n) && symbolp(head(args)))) {
    return recChk(head(args));
  } else if (((al_equal(hs, "list") && (n === 1n)) ||
    (al_equal(hs, "pair") && (n === 2n)) ||
    ((al_equal(hs, "vec") || al_equal(hs, "vector")) && ((n === 1n) || (n === 2n))) ||
    (al_equal(hs, "tuple") && (n >= 1n)) ||
    (al_equal(hs, "pvec") && (n === 1n)) ||
    (al_equal(hs, "map") && (n === 2n)) ||
    ((al_equal(hs, "fn") || al_equal(hs, "function")) && ((n === 2n) || (n === 3n))) ||
    (al_equal(hs, "pid") && (n === 1n)) ||
    (al_equal(hs, "future") && (n === 1n)) ||
    ((al_equal(hs, "i64-vec") ||
        al_equal(hs, "f64-vec") ||
        al_equal(hs, "f32-vec") ||
        al_equal(hs, "i32-vec") ||
        al_equal(hs, "u8-vec")) &&
      (n === 1n)))) {
    return true;
  } else if ((al_equal(hs, "dyn") && (n === 1n))) {
    const sp = xaeT18bTryParseDynSpec(head(args));
    return xaeRaise(("Match error: type pattern cannot test (dyn " + ((sp === null) ? xaeFormatSexp(head(args)) : al_at(sp, 0n)) + "); call a trait method instead"));
  } else if (al_truthy(refineP(ty))) {
    return recChk(head(ty));
  } else if (al_truthy(nomP(hs))) {
    return true;
  } else {
    return xaeRaise(("Match error: type pattern cannot test " + xaeFormatSexp(rawTy)));
  }
}

/** Validates at runtime that `raw-ty` in `(: p T)` is a testable type (even when an arm is not reached). */
export function xaeT18RtTypeValidP(rawTy: unknown, smap: unknown, tpset: unknown): boolean {
  const ty = xaeExpandType(rawTy, smap, tpset, new Map(), new Map());
  if ((ty === null)) {
    return true;
  } else if (symbolp(ty)) {
    const low = stringDowncase(al_str(ty));
    if (tpset.has(low)) {
      return xaeRaise(("Match error: type pattern cannot test " + xaeFormatSexp(rawTy)));
    } else if (al_truthy(xaeT18BuiltinLeafP(low))) {
      return true;
    } else if (((!(xaeStructLookup(ty, smap) === null)) ||
      al_truthy(xaeT21aIsNewtypeP(low, smap)) ||
      (!((smap.get(stringToSymbol(("__dtype:" + low))) ?? null) === null)))) {
      return true;
    } else {
      return xaeRaise(("Match error: type pattern cannot test " + xaeFormatSexp(rawTy)));
    }
  } else if ((pairp(ty) && symbolp(head(ty)) && (!(head(ty) === null)))) {
    return xaeT18ChkCompoundTy(ty, rawTy, ((hs) => {
      return (
        (!(xaeStructLookup(stringToSymbol(hs), smap) === null))
          ? true
          : al_or(
            xaeT21aIsNewtypeP(hs, smap),
            () => al_bool((!((smap.get(stringToSymbol(("__dtype:" + hs))) ?? null) === null)))
          )
      );
    }), ((x) => {
      return xaeT12RefineP(x, smap, tpset);
    }), ((sub) => {
      return xaeT18RtTypeValidP(sub, smap, tpset);
    }));
  } else {
    return xaeRaise(("Match error: type pattern cannot test " + xaeFormatSexp(rawTy)));
  }
}

/** Static-audit counterpart checking that `raw-ty` in `(: p T)` is testable using `tbl` and enclosing `fntps`. */
export function xaeT18SmvTypeValidP(rawTy: unknown, tbl: unknown, fntps: unknown): boolean {
  const smap = al_map_get_or(tbl, " smap", new Map());
  const sub = xaeSmvIdSub(mapKeys(fntps), new Map());
  const ty0 = xaeSmvExpandType(rawTy, sub, tbl);
  const ty = (
    (al_equal(ty0, rawTy) && (al_len(smap) > 0n))
      ? xaeExpandType(rawTy, smap, fntps, new Map(), new Map())
      : ty0
  );
  if ((ty === null)) {
    return true;
  } else if (symbolp(ty)) {
    const low = stringDowncase(al_str(ty));
    if (fntps.has(low)) {
      return xaeRaise(("Match error: type pattern cannot test " + xaeFormatSexp(rawTy)));
    } else if (al_truthy(xaeT18BuiltinLeafP(low))) {
      return true;
    } else if (((!((tbl.get(("s:" + low)) ?? null) === null)) ||
      (!((tbl.get(("d:" + low)) ?? null) === null)) ||
      (!(xaeStructLookup(ty, smap) === null)) ||
      al_truthy(xaeT21aIsNewtypeP(low, smap)) ||
      (!((smap.get(stringToSymbol(("__dtype:" + low))) ?? null) === null)))) {
      return true;
    } else {
      return xaeRaise(("Match error: type pattern cannot test " + xaeFormatSexp(rawTy)));
    }
  } else if ((pairp(ty) && symbolp(head(ty)) && (!(head(ty) === null)))) {
    return xaeT18ChkCompoundTy(ty, rawTy, ((hs) => {
      return (
        (!((tbl.get(("s:" + hs)) ?? null) === null))
          ? true
          : (
            (!((tbl.get(("d:" + hs)) ?? null) === null))
              ? true
              : (
                (!(xaeStructLookup(stringToSymbol(hs), smap) === null))
                  ? true
                  : al_or(
                    xaeT21aIsNewtypeP(hs, smap),
                    () => al_bool((!((smap.get(stringToSymbol(("__dtype:" + hs))) ?? null) === null)))
                  )
              )
          )
      );
    }), ((x) => {
      return ((al_len(smap) > 0n) ? xaeT12RefineP(x, smap, fntps) : null);
    }), ((subt) => {
      return xaeT18SmvTypeValidP(subt, tbl, fntps);
    }));
  } else {
    return xaeRaise(("Match error: type pattern cannot test " + xaeFormatSexp(rawTy)));
  }
}

/** Matches parsed record fields left-to-right in Phase 1 against host map `bv` (total key count `mlen`), deferring absent defaults into `lenv`. */
// local
function xaeT18MatchRecFields(fields: unknown, bv: unknown, mlen: bigint, lenv: unknown, genv: unknown, pcnt: bigint, closed: boolean): unknown {
  if ((fields === null)) {
    if ((al_truthy(closed) && (!(mlen === pcnt)))) {
      return null;
    } else {
      return cons(true, lenv);
    }
  } else {
    const f = head(fields);
    const ksym = al_at(f, 1n);
    const mode = al_at(f, 2n);
    const sub = al_at(f, 3n);
    const dflt = al_at(f, 4n);
    const rv = (bv.get(ksym) ?? null);
    const pres = (al_truthy(rv) ? true : al_bool(bv.has(ksym)));
    const np = (al_truthy(pres) ? al_wrap((pcnt + 1n)) : pcnt);
    if (al_eq(mode, sym("pun"))) {
      if ((!al_truthy(pres))) {
        return null;
      } else {
        const nl = (al_eq(sub, sym("_")) ? lenv : cons(cons(sub, rv), lenv));
        return xaeT18MatchRecFields(tail(fields), bv, mlen, nl, genv, np, closed);
      }
    } else if (al_eq(mode, sym("req"))) {
      if ((!al_truthy(pres))) {
        return null;
      } else {
        const r1 = xaeMatchPat(sub, rv, lenv, genv);
        if ((r1 === null)) {
          return null;
        } else {
          return xaeT18MatchRecFields(tail(fields), bv, mlen, tail(r1), genv, np, closed);
        }
      }
    } else if (al_eq(mode, sym("opt"))) {
      const r1 = xaeMatchPat(sub, (al_truthy(pres) ? rv : null), lenv, genv);
      if ((r1 === null)) {
        return null;
      } else {
        return xaeT18MatchRecFields(tail(fields), bv, mlen, tail(r1), genv, np, closed);
      }
    } else {
      if (al_truthy(pres)) {
        const nl = (al_eq(sub, sym("_")) ? lenv : cons(cons(sub, rv), lenv));
        return xaeT18MatchRecFields(tail(fields), bv, mlen, nl, genv, np, closed);
      } else {
        const nl = cons(cons(xaeT18DfltTag, cons(sub, dflt)), lenv);
        return xaeT18MatchRecFields(tail(fields), bv, mlen, nl, genv, np, closed);
      }
    }
  }
}

/** Phase 1 match handler for `(record fpat ... [&open])`. */
export function xaeT18MatchRecord(pat: unknown, val: unknown, lenv: unknown, genv: unknown): unknown {
  const smap = xaeGenvStructs(genv);
  const rec = xaeT18ParseRecPat(pat, null, true, ((low) => {
    return al_bool((!(xaeDvarLookup(stringToSymbol(low), smap) === null)));
  }));
  if ((!al_truthy(xaeMapp(val)))) {
    return null;
  } else {
    const bv = (al_truthy(xaeNanMapP(val)) ? xaeNanMapBase(val) : val);
    return xaeT18MatchRecFields(al_at(rec, 1n), bv, xaeMapLenVal(val), lenv, genv, 0n, al_at(rec, 0n));
  }
}

/** Phase 1 match handler for `(: p T)`. */
export function xaeT18MatchType(pat: unknown, val: unknown, lenv: unknown, genv: unknown): unknown {
  const pr = xaeT18ParseTyPat(pat);
  const sub = head(pr);
  const rawTy = tail(pr);
  const smap = xaeGenvStructs(genv);
  const tpset = xaeT18LenvTpset(lenv);
  if (al_truthy(xaeT18TypeTestP(rawTy, val, smap, tpset))) {
    return xaeMatchPat(sub, val, lenv, genv);
  } else {
    return null;
  }
}

/** Returns true iff any entry between `cur` and `base` (by pointer identity) is a deferred Phase 2 default. */
// local
function xaeT18HasDfltP(cur: unknown, base: unknown): boolean {
  if (((cur === null) || al_eq(cur, base))) {
    return null;
  } else if ((pairp(head(cur)) && al_eq(head(head(cur)), xaeT18DfltTag))) {
    return true;
  } else {
    return xaeT18HasDfltP(tail(cur), base);
  }
}

/** Splits the Phase 1 prefix `cur..base` into `(regular-bindings . written-order-defaults)`. */
// local
function xaeT18SplitArmEnv(cur: unknown, base: unknown, reg: unknown, dflts: unknown): unknown {
  if (((cur === null) || al_eq(cur, base))) {
    return cons(reg, dflts);
  } else if ((pairp(head(cur)) && al_eq(head(head(cur)), xaeT18DfltTag))) {
    return xaeT18SplitArmEnv(tail(cur), base, reg, cons(tail(head(cur)), dflts));
  } else {
    return xaeT18SplitArmEnv(tail(cur), base, cons(head(cur), reg), dflts);
  }
}

/** Prepends reversed regular bindings onto `base` while preserving original binding order. */
// local
function xaeT18PrependReg(reg: unknown, base: unknown): unknown {
  if ((reg === null)) {
    return base;
  } else {
    return xaeT18PrependReg(tail(reg), cons(head(reg), base));
  }
}

/** Evaluates pending absent defaults in written order in the enclosing `base-lenv`, adding non-_ binders. */
// local
/** @caps (!io !fs !net !exec !actors !jit !try) */
function xaeT18EvalDfltsD(dflts: unknown, baseLenv: unknown, outLenv: unknown, genv: unknown, d: bigint): unknown {
  if ((dflts === null)) {
    return [outLenv, genv];
  } else {
    const entry = head(dflts);
    const bsym = head(entry);
    const dexpr = tail(entry);
    const [dv, ng] = xaeEvalNtD(dexpr, baseLenv, genv, d);
    const nl = (al_eq(bsym, sym("_")) ? outLenv : cons(cons(bsym, dv), outLenv));
    return xaeT18EvalDfltsD(tail(dflts), baseLenv, nl, ng, d);
  }
}

/** Runs Phase 2 for a matched arm: evaluates any deferred record defaults in enclosing `base-lenv`. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeT18FinishArmD(armLenv: unknown, baseLenv: unknown, genv: unknown, d: bigint): unknown {
  if ((!(al_truthy(xaeT18HasDfltP(armLenv, baseLenv))))) {
    return [armLenv, genv];
  } else {
    const sp = xaeT18SplitArmEnv(armLenv, baseLenv, null, null);
    const regLenv = xaeT18PrependReg(head(sp), baseLenv);
    return xaeT18EvalDfltsD(tail(sp), baseLenv, regLenv, genv, d);
  }
}

/** Scans top-level pattern alternatives (flattening top-level `or`), tracking record/type arms, nil arms, and ADT owners. */
// local
function xaeT18ScanTopPats(stk: unknown, dtFn: unknown, hasNil: unknown, firstDt: unknown): boolean {
  if ((stk === null)) {
    return null;
  } else {
    const p = head(stk);
    const rem = tail(stk);
    if (((p === null) || (symbolp(p) && al_equal(stringDowncase(al_str(p)), "nil")))) {
      if ((!(firstDt === null))) {
        return true;
      } else {
        return xaeT18ScanTopPats(rem, dtFn, true, firstDt);
      }
    } else if ((pairp(p) && symbolp(head(p)) && (!(head(p) === null)))) {
      const hn = stringDowncase(al_str(head(p)));
      if ((al_equal(hn, "record") || al_equal(hn, ":"))) {
        return true;
      } else if (al_equal(hn, "or")) {
        return xaeT18ScanTopPats(append((al_truthy(xaeProperListP(tail(p))) ? tail(p) : null), rem), dtFn, hasNil, firstDt);
      } else {
        const dt = dtFn(hn);
        if ((dt === null)) {
          return xaeT18ScanTopPats(rem, dtFn, hasNil, firstDt);
        } else if (al_truthy(hasNil)) {
          return true;
        } else if ((firstDt === null)) {
          return xaeT18ScanTopPats(rem, dtFn, hasNil, dt);
        } else if ((!(al_equal(dt, firstDt)))) {
          return true;
        } else {
          return xaeT18ScanTopPats(rem, dtFn, hasNil, firstDt);
        }
      }
    } else if (symbolp(p)) {
      const sn = stringDowncase(al_str(p));
      if ((al_equal(sn, "_") || al_equal(sn, "else") || al_equal(sn, "t"))) {
        return xaeT18ScanTopPats(rem, dtFn, hasNil, firstDt);
      } else {
        const dt = dtFn(sn);
        if ((dt === null)) {
          return xaeT18ScanTopPats(rem, dtFn, hasNil, firstDt);
        } else if (al_truthy(hasNil)) {
          return true;
        } else if ((firstDt === null)) {
          return xaeT18ScanTopPats(rem, dtFn, hasNil, dt);
        } else if ((!(al_equal(dt, firstDt)))) {
          return true;
        } else {
          return xaeT18ScanTopPats(rem, dtFn, hasNil, firstDt);
        }
      }
    } else {
      return xaeT18ScanTopPats(rem, dtFn, hasNil, firstDt);
    }
  }
}

/** Collects raw top-level arm patterns from raw match clauses. */
// local
function xaeT18ClsPats(cls: unknown, acc: unknown): unknown {
  if ((!pairp(cls))) {
    return reverse(acc);
  } else if (pairp(head(cls))) {
    return xaeT18ClsPats(tail(cls), cons(head(head(cls)), acc));
  } else {
    return xaeT18ClsPats(tail(cls), acc);
  }
}

/** Collects top-level arm patterns from split SMV clauses `#(pat hasg guard body)`. */
// local
function xaeT18SclsPats(scls: unknown, acc: unknown): unknown {
  if ((scls === null)) {
    return reverse(acc);
  } else {
    return xaeT18SclsPats(tail(scls), cons(al_at(head(scls), 0n), acc));
  }
}

/** Runtime typed-match detector per Contract Section 4 (record/: arm, nil beside variant, or >=2 data types). */
export function xaeT18TypedMatchP(cls: unknown, smap: unknown): boolean {
  return xaeT18ScanTopPats(xaeT18ClsPats(cls, null), ((hn) => {
    return (smap.get(stringToSymbol(("__dvar_dt:" + hn))) ?? null);
  }), null, null);
}

/** Static-audit typed-match detector using `tbl`'s `"v:<name>"` variant-to-ADT map. */
export function xaeT18SmvTypedMatchP(scls: unknown, tbl: unknown): boolean {
  return xaeT18ScanTopPats(xaeT18SclsPats(scls, null), ((hn) => {
    const v = xaeSmvVar(tbl, hn);
    if ((v === null)) {
      return null;
    } else {
      return al_at(v, 0n);
    }
  }), null, null);
}

/** Adds a binder symbol (skipping `_`) to a runtime duplicate-check `seen` map. */
// local
function xaeT18RtAddBinder(sym0: unknown, seen: unknown): unknown {
  if (((sym0 === null) || al_eq(sym0, sym("_")))) {
    return seen;
  } else if (seen.has(sym0)) {
    return xaeRaise(("Match error: duplicate pattern variable " + al_str(sym0)));
  } else {
    return mapPut(seen, sym0, true);
  }
}

/** Runtime duplicate-variable checker for `(record ...)` patterns. */
export function xaeT18PatDupsRec(pat: unknown, genv: unknown, seen: unknown): unknown {
  const smap = xaeGenvStructs(genv);
  const rec = xaeT18ParseRecPat(pat, null, true, ((low) => {
    return al_bool((!(xaeDvarLookup(stringToSymbol(low), smap) === null)));
  }));
  return xaeT18PatDupsRecLoop(al_at(rec, 1n), genv, seen);
}

/** Helper folding runtime duplicate checks across parsed record fields. */
// local
function xaeT18PatDupsRecLoop(fields: unknown, genv: unknown, seen: unknown): unknown {
  if ((fields === null)) {
    return seen;
  } else {
    const f = head(fields);
    const mode = al_at(f, 2n);
    const sub = al_at(f, 3n);
    const ns = (
      (al_eq(mode, sym("pun")) || al_eq(mode, sym("dflt")))
        ? xaeT18RtAddBinder(sub, seen)
        : xaePatCheckDups(sub, genv, seen)
    );
    return xaeT18PatDupsRecLoop(tail(fields), genv, ns);
  }
}

/** Runtime `or`-variable collector for `(record ...)` patterns. */
export function xaeT18PatOrVarsRec(pat: unknown, genv: unknown, acc: unknown): unknown {
  const smap = xaeGenvStructs(genv);
  const rec = xaeT18ParseRecPat(pat, null, true, ((low) => {
    return al_bool((!(xaeDvarLookup(stringToSymbol(low), smap) === null)));
  }));
  return xaeT18PatOrVarsRecLoop(al_at(rec, 1n), genv, acc);
}

/** Helper collecting bound variables across parsed record fields. */
// local
function xaeT18PatOrVarsRecLoop(fields: unknown, genv: unknown, acc: unknown): unknown {
  if ((fields === null)) {
    return acc;
  } else {
    const f = head(fields);
    const mode = al_at(f, 2n);
    const sub = al_at(f, 3n);
    const na = ((al_eq(mode, sym("pun")) || al_eq(mode, sym("dflt"))) ? (((sub === null) || al_eq(sub, sym("_"))) ? acc : mapPut(acc, sub, true)) : xaePatOrVars(sub, genv, acc));
    return xaeT18PatOrVarsRecLoop(tail(fields), genv, na);
  }
}

/** Runtime validator for record patterns, type patterns, and defaults-inside-or across any pattern tree. */
export function xaeT18ValidatePatRt(pat: unknown, smap: unknown, tpset: unknown, inOr: boolean): boolean {
  if (((!pairp(pat)) || (!symbolp(head(pat))))) {
    return true;
  } else if ((al_eq(head(pat), sym("quote")) || al_eq(head(pat), sym("__xa_vec_lit")))) {
    return true;
  } else if (al_truthy(xaeT18TyPatP(pat))) {
    const pr = xaeT18ParseTyPat(pat);
    xaeT18RtTypeValidP(tail(pr), smap, tpset);
    return xaeT18ValidatePatRt(head(pr), smap, tpset, inOr);
  } else if (al_truthy(xaeT18RecPatP(pat))) {
    const rec = xaeT18ParseRecPat(pat, inOr, true, ((low) => {
      return al_bool((!(xaeDvarLookup(stringToSymbol(low), smap) === null)));
    }));
    return xaeT18ValidateRecSubsRt(al_at(rec, 1n), smap, tpset, inOr);
  } else if (al_eq(head(pat), sym("or"))) {
    return xaeT18ValidatePatsRt(tail(pat), smap, tpset, true);
  } else {
    return xaeT18ValidatePatsRt(tail(pat), smap, tpset, inOr);
  }
}

/** Applies `xae-t18-validate-pat-rt` to each sub-pattern of a list. */
// local
function xaeT18ValidatePatsRt(pats: unknown, smap: unknown, tpset: unknown, inOr: boolean): boolean {
  if (pairp(pats)) {
    xaeT18ValidatePatRt(head(pats), smap, tpset, inOr);
    return xaeT18ValidatePatsRt(tail(pats), smap, tpset, inOr);
  } else {
    return true;
  }
}

/** Applies `xae-t18-validate-pat-rt` to each `req`/`opt` field sub-pattern of a parsed record pattern. */
// local
function xaeT18ValidateRecSubsRt(fields: unknown, smap: unknown, tpset: unknown, inOr: boolean): boolean {
  if ((fields === null)) {
    return true;
  } else {
    const f = head(fields);
    if ((al_eq(al_at(f, 2n), sym("req")) || al_eq(al_at(f, 2n), sym("opt")))) {
      xaeT18ValidatePatRt(al_at(f, 3n), smap, tpset, inOr);
    } else {
      true;
    }
    return xaeT18ValidateRecSubsRt(tail(fields), smap, tpset, inOr);
  }
}

/** Rejects any record pattern default nested inside an `or` pattern (checked before `or`-distribution strips `or`). */
export function xaeT18ChkNoDfltInOr(pat: unknown, inOr: boolean): boolean {
  if (((!pairp(pat)) || (!symbolp(head(pat))))) {
    return true;
  } else if ((al_eq(head(pat), sym("quote")) || al_eq(head(pat), sym("__xa_vec_lit")))) {
    return true;
  } else if (al_truthy(xaeT18TyPatP(pat))) {
    if ((pairp(tail(pat)) && pairp(tail(tail(pat))))) {
      return xaeT18ChkNoDfltInOr(head(tail(pat)), inOr);
    } else {
      return true;
    }
  } else if (al_truthy(xaeT18RecPatP(pat))) {
    return xaeT18ChkRecNoDfltInOr(tail(pat), inOr);
  } else if (al_equal(stringDowncase(al_str(head(pat))), "or")) {
    return xaeT18ChkListNoDfltInOr(tail(pat), true);
  } else {
    return xaeT18ChkListNoDfltInOr(tail(pat), inOr);
  }
}

/** Helper rejecting defaults inside record fields when `in-or` is true and recursing on sub-patterns. */
// local
function xaeT18ChkRecNoDfltInOr(args: unknown, inOr: boolean): boolean {
  if ((!pairp(args))) {
    return true;
  } else {
    const el = head(args);
    if ((pairp(el) && al_truthy(xaeProperListP(el)))) {
      const n = xaeProperListLenLoop(el, 0n);
      if (((n === 2n) && (!al_truthy(xaeT18OptKwP(head(tail(el))))))) {
        xaeT18ChkNoDfltInOr(head(tail(el)), inOr);
      } else if (((n === 3n) && al_truthy(xaeT18OptKwP(head(tail(el)))))) {
        xaeT18ChkNoDfltInOr(nth(2n, el), inOr);
      } else if (((n === 4n) && al_truthy(xaeT18OptKwP(head(tail(el)))) && al_truthy(inOr))) {
        xaeRaise("Match error: record pattern defaults are not allowed inside an or pattern");
      } else {
        true;
      }
    } else {
      true;
    }
    return xaeT18ChkRecNoDfltInOr(tail(args), inOr);
  }
}

/** Helper mapping `xae-t18-chk-no-dflt-in-or` over a sub-pattern list. */
// local
function xaeT18ChkListNoDfltInOr(ps: unknown, inOr: boolean): boolean {
  if (pairp(ps)) {
    xaeT18ChkNoDfltInOr(head(ps), inOr);
    return xaeT18ChkListNoDfltInOr(tail(ps), inOr);
  } else {
    return true;
  }
}

/** Static-audit `xae-smv-pt-chk` handler for `(record ...)` and `(: ...)` patterns (with `in-or` tracking). */
export function xaeT18SmvPtChkRec(pat: unknown, allowAdt: unknown, tbl: unknown, inOr: boolean): boolean {
  const rec = xaeT18ParseRecPat(pat, inOr, allowAdt, ((low) => {
    return al_bool((!(xaeSmvVar(tbl, low) === null)));
  }));
  return xaeT18SmvPtChkRecSubs(al_at(rec, 1n), allowAdt, tbl, inOr);
}

/** Recursively checks `req`/`opt` sub-patterns of a parsed record pattern in static audit. */
// local
function xaeT18SmvPtChkRecSubs(fields: unknown, allowAdt: unknown, tbl: unknown, inOr: boolean): boolean {
  if ((fields === null)) {
    return true;
  } else {
    const f = head(fields);
    if ((al_eq(al_at(f, 2n), sym("req")) || al_eq(al_at(f, 2n), sym("opt")))) {
      xaeT18SmvPtChkOr(al_at(f, 3n), allowAdt, tbl, inOr);
    } else {
      true;
    }
    return xaeT18SmvPtChkRecSubs(tail(fields), allowAdt, tbl, inOr);
  }
}

/** Static-audit `xae-smv-pt-chk` handler for `(: p T)` patterns. */
export function xaeT18SmvPtChkTy(pat: unknown, allowAdt: unknown, tbl: unknown, inOr: boolean): boolean {
  const pr = xaeT18ParseTyPat(pat);
  const fntps = al_map_get_or(tbl, " fntps", new Map());
  xaeT18SmvTypeValidP(tail(pr), tbl, fntps);
  return xaeT18SmvPtChkOr(head(pr), allowAdt, tbl, inOr);
}

/** In-or-aware static pattern checker delegating back to `xae-smv-pt-chk` outside `or` contexts. */
export function xaeT18SmvPtChkOr(pat: unknown, allowAdt: unknown, tbl: unknown, inOr: boolean): boolean {
  if ((!al_truthy(inOr))) {
    return xaeSmvPtChk(pat, allowAdt, tbl);
  } else if ((!pairp(pat))) {
    return xaeSmvPtChk(pat, allowAdt, tbl);
  } else if ((!symbolp(head(pat)))) {
    return xaeRaise("match: invalid pattern");
  } else {
    const hn = stringDowncase(al_str(head(pat)));
    if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
      return true;
    } else if (al_equal(hn, "record")) {
      return xaeT18SmvPtChkRec(pat, allowAdt, tbl, true);
    } else if (al_equal(hn, ":")) {
      return xaeT18SmvPtChkTy(pat, allowAdt, tbl, true);
    } else if ((al_equal(hn, "list") || al_equal(hn, "vec") || al_equal(hn, "or"))) {
      return xaeT18SmvPtChkOrList(tail(pat), allowAdt, tbl, true);
    } else if (al_equal(hn, "cons")) {
      if ((xaeProperListLenLoop(tail(pat), 0n) === 2n)) {
        return xaeT18SmvPtChkOrList(tail(pat), allowAdt, tbl, true);
      } else {
        return xaeRaise("match: cons pattern expects 2 args");
      }
    } else if ((!((tbl.get(("s:" + hn)) ?? null) === null))) {
      if ((xaeProperListLenLoop(tail(pat), 0n) === (tbl.get(("s:" + hn)) ?? null))) {
        return xaeT18SmvPtChkOrList(tail(pat), allowAdt, tbl, true);
      } else {
        return xaeRaise(("match: wrong arity for struct " + hn));
      }
    } else {
      const v = xaeSmvVar(tbl, hn);
      if ((v === null)) {
        return xaeRaise(("match: unknown pattern head: " + hn));
      } else {
        xaeSmvChkArity(hn, v, xaeProperListLenLoop(tail(pat), 0n));
        return xaeT18SmvPtChkOrList(tail(pat), allowAdt, tbl, true);
      }
    }
  }
}

/** Maps `xae-t18-smv-pt-chk-or` across a sub-pattern list. */
export function xaeT18SmvPtChkOrList(xs: unknown, allowAdt: unknown, tbl: unknown, inOr: boolean): boolean {
  if (pairp(xs)) {
    xaeT18SmvPtChkOr(head(xs), allowAdt, tbl, inOr);
    return xaeT18SmvPtChkOrList(tail(xs), allowAdt, tbl, inOr);
  } else {
    return true;
  }
}

/** Extracts binders and sub-patterns from raw record pattern args leniently (syntax errors checked by pt-chk). */
export function xaeT18RecExtractItems(args: unknown, bindersAcc: unknown, subpatsAcc: unknown): unknown {
  if ((!pairp(args))) {
    return cons(reverse(bindersAcc), reverse(subpatsAcc));
  } else {
    const el = head(args);
    if ((pairp(el) && al_truthy(xaeProperListP(el)))) {
      const n = xaeProperListLenLoop(el, 0n);
      const k = head(el);
      if (((n === 1n) &&
        symbolp(k) &&
        (!(k === null)) &&
        al_truthy(xaeT15KwSymP(stringDowncase(al_str(k)))))) {
        const ks = al_str(k);
        const bstr = al_sub(ks, 1n, al_len(ks));
        const blow = stringDowncase(bstr);
        if ((al_equal(blow, "_") || al_equal(blow, "t") || al_equal(blow, "nil"))) {
          return xaeT18RecExtractItems(tail(args), bindersAcc, subpatsAcc);
        } else {
          return xaeT18RecExtractItems(tail(args), cons(stringToSymbol(bstr), bindersAcc), subpatsAcc);
        }
      } else if (((n === 2n) && (!al_truthy(xaeT18OptKwP(head(tail(el))))))) {
        return xaeT18RecExtractItems(tail(args), bindersAcc, cons(head(tail(el)), subpatsAcc));
      } else if (((n === 3n) && al_truthy(xaeT18OptKwP(head(tail(el)))))) {
        return xaeT18RecExtractItems(tail(args), bindersAcc, cons(nth(2n, el), subpatsAcc));
      } else if (((n === 4n) &&
        al_truthy(xaeT18OptKwP(head(tail(el)))) &&
        symbolp(nth(2n, el)) &&
        (!(nth(2n, el) === null)))) {
        const bx = nth(2n, el);
        const blow = stringDowncase(al_str(bx));
        if ((al_equal(blow, "_") || al_equal(blow, "t") || al_equal(blow, "nil"))) {
          return xaeT18RecExtractItems(tail(args), bindersAcc, subpatsAcc);
        } else {
          return xaeT18RecExtractItems(tail(args), cons(bx, bindersAcc), subpatsAcc);
        }
      } else {
        return xaeT18RecExtractItems(tail(args), bindersAcc, subpatsAcc);
      }
    } else {
      return xaeT18RecExtractItems(tail(args), bindersAcc, subpatsAcc);
    }
  }
}

/** Adds extracted record-pattern binders (puns and default binders) into a duplicate-check `seen` set. */
export function xaeT18SmvAddBindersDup(bs: unknown, seen: unknown): unknown {
  if ((bs === null)) {
    return seen;
  } else {
    const low = stringDowncase(al_str(head(bs)));
    if (seen.has(low)) {
      return xaeRaise(("Match error: duplicate pattern variable " + al_str(head(bs))));
    } else {
      return xaeT18SmvAddBindersDup(tail(bs), mapPut(seen, low, true));
    }
  }
}

/** Adds extracted record-pattern binders into a lowercase string set without duplicate errors. */
export function xaeT18AddBindersSet(bs: unknown, acc: unknown): unknown {
  if ((bs === null)) {
    return acc;
  } else {
    return xaeT18AddBindersSet(tail(bs), mapPut(acc, stringDowncase(al_str(head(bs))), true));
  }
}

/** Walks default expressions inside any record pattern nested in `pat`, invoking `walk-fn` on each default. */
export function xaeT18WalkPatDflts(pat: unknown, walkFn: unknown): boolean {
  if (((!pairp(pat)) || (!symbolp(head(pat))))) {
    return true;
  } else if ((al_eq(head(pat), sym("quote")) || al_eq(head(pat), sym("__xa_vec_lit")))) {
    return true;
  } else if (al_truthy(xaeT18TyPatP(pat))) {
    if ((pairp(tail(pat)) && pairp(tail(tail(pat))))) {
      return xaeT18WalkPatDflts(head(tail(pat)), walkFn);
    } else {
      return true;
    }
  } else if (al_truthy(xaeT18RecPatP(pat))) {
    return xaeT18WalkRecDfltsLoop(tail(pat), walkFn);
  } else {
    return xaeT18WalkPatsDfltsLoop(tail(pat), walkFn);
  }
}

/** Helper walking record field patterns for default expressions and nested sub-pattern defaults. */
// local
function xaeT18WalkRecDfltsLoop(args: unknown, walkFn: unknown): boolean {
  if ((!pairp(args))) {
    return true;
  } else {
    const el = head(args);
    if ((pairp(el) && al_truthy(xaeProperListP(el)))) {
      const n = xaeProperListLenLoop(el, 0n);
      if ((n === 2n)) {
        xaeT18WalkPatDflts(head(tail(el)), walkFn);
      } else if (((n === 3n) && al_truthy(xaeT18OptKwP(head(tail(el)))))) {
        xaeT18WalkPatDflts(nth(2n, el), walkFn);
      } else if (((n === 4n) && al_truthy(xaeT18OptKwP(head(tail(el)))))) {
        walkFn(nth(3n, el));
      } else {
        true;
      }
    } else {
      true;
    }
    return xaeT18WalkRecDfltsLoop(tail(args), walkFn);
  }
}

/** Helper walking a list of sub-patterns for nested record defaults. */
// local
function xaeT18WalkPatsDfltsLoop(ps: unknown, walkFn: unknown): boolean {
  if (pairp(ps)) {
    xaeT18WalkPatDflts(head(ps), walkFn);
    return xaeT18WalkPatsDfltsLoop(tail(ps), walkFn);
  } else {
    return true;
  }
}

/** Walks default expressions across all match clauses (called from SMV, prevalidation, and type validation). */
export function xaeT18WalkClsDflts(cls: unknown, walkFn: unknown): boolean {
  if ((!pairp(cls))) {
    return true;
  } else {
    if (pairp(head(cls))) {
      xaeT18WalkPatDflts(head(head(cls)), walkFn);
    } else {
      true;
    }
    return xaeT18WalkClsDflts(tail(cls), walkFn);
  }
}

/** Validates and parses one multi-binding entry `(x e)` or `((x T) e)` into `#(x raw-ty init)`. */
// local
function xaeT18ParseOneSomeBnd(b: unknown, hn: string): unknown {
  const n = (pairp(b) ? xaeProperListLenLoop(b, 0n) : -1n);
  if ((!(n === 2n))) {
    return xaeRaise((hn + ": expected (var expr) or ((var expr) ...) with valid variable symbols"));
  } else {
    const lhs = head(b);
    const init = head(tail(b));
    if (al_truthy(xaeT18ValidVarSymP(lhs))) {
      return [lhs, null, init];
    } else if ((pairp(lhs) &&
      (xaeProperListLenLoop(lhs, 0n) === 2n) &&
      al_truthy(xaeT18ValidVarSymP(head(lhs))))) {
      return [head(lhs), head(tail(lhs)), init];
    } else {
      return xaeRaise((hn + ": expected (var expr) or ((var expr) ...) with valid variable symbols"));
    }
  }
}

/** Parses a multi-binding list `((x e) ...)` of `if-some`/`when-some`. */
// local
function xaeT18ParseSomeBndsList(bnds: unknown, hn: string, acc: unknown): unknown {
  if ((bnds === null)) {
    return reverse(acc);
  } else {
    return xaeT18ParseSomeBndsList(tail(bnds), hn, cons(xaeT18ParseOneSomeBnd(head(bnds), hn), acc));
  }
}

/** Parses `(if-some bnds then [else])` or `(when-some bnds body ...)` into `#(bnds then/body has-else else)`. */
export function xaeT18ParseSome(hn: string, args: unknown): unknown {
  const n = xaeProperListLenLoop(args, 0n);
  const isIf = al_equal(hn, "if-some");
  if ((n < 2n)) {
    return xaeRaise((hn + ": expected (var expr) or ((var expr) ...) with valid variable symbols"));
  } else if ((al_truthy(isIf) && (n > 3n))) {
    return xaeRaise("if-some: expected at most 1 else expression");
  } else {
    const bnds = head(args);
    if (((!pairp(bnds)) || (!al_truthy(xaeProperListP(bnds))))) {
      return xaeRaise((hn + ": expected (var expr) or ((var expr) ...) with valid variable symbols"));
    } else {
      const pb = (symbolp(head(bnds)) ? (
        ((xaeProperListLenLoop(bnds, 0n) === 2n) && al_truthy(xaeT18ValidVarSymP(head(bnds))))
          ? [[head(bnds), null, head(tail(bnds))]]
          : xaeRaise((hn + ": expected (var expr) or ((var expr) ...) with valid variable symbols"))
      ) : (pairp(head(bnds)) ? xaeT18ParseSomeBndsList(bnds, hn, null) : xaeRaise((hn + ": expected (var expr) or ((var expr) ...) with valid variable symbols"))));
      if (al_truthy(isIf)) {
        return [pb, head(tail(args)), al_bool((n === 3n)), ((n === 3n) ? nth(2n, args) : null)];
      } else {
        return [pb, tail(args), null, null];
      }
    }
  }
}

/** Parses `(if-match pat e then [else])` or `(when-match pat e body ...)` into `#(pat e then/body has-else else)`. */
export function xaeT18ParseIfmatch(hn: string, args: unknown): unknown {
  const n = xaeProperListLenLoop(args, 0n);
  const isIf = al_equal(hn, "if-match");
  if ((al_truthy(isIf) && ((n < 3n) || (n > 4n)))) {
    return xaeRaise("if-match: expected (if-match pattern expr then [else])");
  } else if (((!al_truthy(isIf)) && (n < 3n))) {
    return xaeRaise("when-match: expected (when-match pattern expr body ...)");
  } else if (al_truthy(isIf)) {
    return [
      head(args),
      head(tail(args)),
      nth(2n, args),
      al_bool((n === 4n)),
      ((n === 4n) ? nth(3n, args) : null)
    ];
  } else {
    return [head(args), head(tail(args)), tail(tail(args)), null, null];
  }
}

/** Evaluates sequential `if-some`/`when-some` bindings, short-circuiting to `else` (or nil) on the first nil. */
// local
/** @caps (!io !fs !net !exec !actors !jit !try) */
function xaeT18EvalSomeLoop(bnds: unknown, curLenv: unknown, baseLenv: unknown, genv: unknown, isIf: boolean, body: unknown, hasElse: boolean, elseE: unknown, d: bigint): unknown {
  if ((bnds === null)) {
    const mg = (
      ((xaeGenvHotRedef(genv) === 0n) && al_truthy(xaeLenvHasHotBiP(curLenv, baseLenv)))
        ? mapPut(genv, 16n, 1n)
        : genv
    );
    if (al_truthy(isIf)) {
      return xaeEvalRawD(body, curLenv, mg, d);
    } else {
      return xaeEvalSeqD(body, curLenv, mg, d);
    }
  } else {
    const b = head(bnds);
    const var_ = al_at(b, 0n);
    const rawt = al_at(b, 1n);
    const init = al_at(b, 2n);
    const [v, ng] = xaeEvalNtD(init, curLenv, genv, d);
    if ((v === null)) {
      if ((al_truthy(isIf) && al_truthy(hasElse))) {
        return xaeEvalRawD(elseE, baseLenv, ng, d);
      } else {
        return [null, ng];
      }
    } else {
      const nl = cons(cons(var_, v), curLenv);
      const ng2 = (((xaeGenvHotRedef(ng) === 0n) && al_truthy(xaeHotBiP(var_))) ? mapPut(ng, 16n, 1n) : ng);
      if ((rawt === null)) {
        return xaeT18EvalSomeLoop(tail(bnds), nl, baseLenv, ng2, isIf, body, hasElse, elseE, d);
      } else {
        const [_ok, ng3] = xaeT12CheckTypedBinder([var_, rawt], nl, ng2, (al_truthy(isIf) ? "if-some" : "when-some"));
        return xaeT18EvalSomeLoop(tail(bnds), nl, baseLenv, ng3, isIf, body, hasElse, elseE, d);
      }
    }
  }
}

/** Evaluates `(if-some ...)` or `(when-some ...)` in tail position. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeT18EvalSomeD(hn: string, args: unknown, lenv: unknown, genv: unknown, d: bigint): unknown {
  const sp = xaeT18ParseSome(hn, args);
  return xaeT18EvalSomeLoop(al_at(sp, 0n), lenv, lenv, genv, al_equal(hn, "if-some"), al_at(sp, 1n), al_at(sp, 2n), al_at(sp, 3n), d);
}

/** Evaluates `(if-match ...)` or `(when-match ...)` in tail position with two-phase record defaults. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeT18EvalIfmatchD(hn: string, args: unknown, lenv: unknown, genv: unknown, d: bigint): unknown {
  const sp = xaeT18ParseIfmatch(hn, args);
  const npat = xaeNormTopPat(al_at(sp, 0n), null);
  const isIf = al_equal(hn, "if-match");
  const smap = xaeGenvStructs(genv);
  const tpset = xaeT18LenvTpset(lenv);
  xaePatCheckDups(npat, genv, new Map());
  xaePatCheckOrs(npat, genv);
  xaeT18ValidatePatRt(npat, smap, tpset, null);
  const [scrut, ng1] = xaeEvalNtD(al_at(sp, 1n), lenv, genv, d);
  const res = xaeMatchPat(npat, scrut, lenv, ng1);
  if ((res === null)) {
    if ((al_truthy(isIf) && al_truthy(al_at(sp, 3n)))) {
      return xaeEvalRawD(al_at(sp, 4n), lenv, ng1, d);
    } else {
      return [null, ng1];
    }
  } else {
    const [alenv, ng2] = xaeT18FinishArmD(tail(res), lenv, ng1, d);
    const mg = (
      ((xaeGenvHotRedef(ng2) === 0n) && al_truthy(xaeLenvHasHotBiP(alenv, lenv)))
        ? mapPut(ng2, 16n, 1n)
        : ng2
    );
    if (al_truthy(isIf)) {
      return xaeEvalRawD(al_at(sp, 2n), alenv, mg, d);
    } else {
      return xaeEvalSeqD(al_at(sp, 2n), alenv, mg, d);
    }
  }
}

/** Validates `if-some`/`when-some` bindings and bodies in `xae-smv-walk`. */
export function xaeT18SmvWalkSome(hn: string, args: unknown, ctx: unknown): boolean {
  const sp = xaeT18ParseSome(hn, args);
  xaeT18SmvWalkSomeBnds(al_at(sp, 0n), ctx);
  if (al_equal(hn, "if-some")) {
    xaeSmvWalk(al_at(sp, 1n), ctx);
    if (al_truthy(al_at(sp, 2n))) {
      return xaeSmvWalk(al_at(sp, 3n), ctx);
    } else {
      return true;
    }
  } else {
    return xaeSmvWalkList(al_at(sp, 1n), ctx);
  }
}

/** Walks initializers of parsed `if-some`/`when-some` bindings in `xae-smv-walk`. */
// local
function xaeT18SmvWalkSomeBnds(bnds: unknown, ctx: unknown): boolean {
  if ((bnds === null)) {
    return true;
  } else {
    xaeSmvWalk(al_at(head(bnds), 2n), ctx);
    return xaeT18SmvWalkSomeBnds(tail(bnds), ctx);
  }
}

/** Validates `if-match`/`when-match` expressions and patterns in `xae-smv-walk`. */
export function xaeT18SmvWalkIfmatch(hn: string, args: unknown, ctx: unknown): boolean {
  const sp = xaeT18ParseIfmatch(hn, args);
  const npat = xaeNormTopPat(al_at(sp, 0n), null);
  const tbl = mapPut(al_at(ctx, 0n), " fntps", al_at(ctx, 1n));
  const allowAdt = xaeSmvAnyAdtPat([npat], tbl);
  xaeSmvWalk(al_at(sp, 1n), ctx);
  xaeT18WalkPatDflts(npat, ((e) => {
    return xaeSmvWalk(e, ctx);
  }));
  if (al_equal(hn, "if-match")) {
    xaeSmvWalk(al_at(sp, 2n), ctx);
    if (al_truthy(al_at(sp, 3n))) {
      xaeSmvWalk(al_at(sp, 4n), ctx);
    } else {
      true;
    }
  } else {
    xaeSmvWalkList(al_at(sp, 2n), ctx);
  }
  xaeSmvDupLoop([npat], new Map(), null, allowAdt, tbl, 1n, 0n, 0n);
  xaeSmvCheckOrVars(npat, allowAdt, tbl);
  return xaeSmvArmChk(npat, allowAdt, tbl);
}

/** Collects binder names from `if-some`/`when-some` for `xae-smv-binders`. */
export function xaeT18SmvSomeBinders(args: unknown, acc: unknown): unknown {
  if ((pairp(args) && pairp(head(args)))) {
    const bnds = head(args);
    if (symbolp(head(bnds))) {
      return mapPut(acc, stringDowncase(al_str(head(bnds))), true);
    } else {
      return xaeSmvBndNames(bnds, acc);
    }
  } else {
    return acc;
  }
}

/** Prevalidates `if-some`/`when-some` bindings and bodies for forbidden symbols. */
export function xaeT18PvSome(hn: string, args: unknown): boolean {
  const sp = xaeT18ParseSome(hn, args);
  xaeT18PvSomeBnds(al_at(sp, 0n));
  if (al_equal(hn, "if-some")) {
    xaePvExpr(al_at(sp, 1n), null);
    if (al_truthy(al_at(sp, 2n))) {
      return xaePvExpr(al_at(sp, 3n), null);
    } else {
      return true;
    }
  } else {
    return xaePvExprs(al_at(sp, 1n), null);
  }
}

/** Checks forbidden binder names and initializer expressions in `if-some`/`when-some`. */
// local
function xaeT18PvSomeBnds(bnds: unknown): boolean {
  if ((bnds === null)) {
    return true;
  } else {
    const b = head(bnds);
    const v = al_at(b, 0n);
    if (al_truthy(xaePvBadBindP(al_str(v), true))) {
      xaePvForbid(al_str(v));
    } else {
      true;
    }
    if ((!(al_at(b, 1n) === null))) {
      xaePvDecl(al_at(b, 1n));
    } else {
      true;
    }
    xaePvExpr(al_at(b, 2n), null);
    return xaeT18PvSomeBnds(tail(bnds));
  }
}

/** Prevalidates `if-match`/`when-match` expressions and record defaults (leaving patterns unwalked as calls). */
export function xaeT18PvIfmatch(hn: string, args: unknown): boolean {
  const sp = xaeT18ParseIfmatch(hn, args);
  xaePvExpr(al_at(sp, 1n), null);
  xaeT18WalkPatDflts(al_at(sp, 0n), ((e) => {
    return xaePvExpr(e, null);
  }));
  if (al_equal(hn, "if-match")) {
    xaePvExpr(al_at(sp, 2n), null);
    if (al_truthy(al_at(sp, 3n))) {
      return xaePvExpr(al_at(sp, 4n), null);
    } else {
      return true;
    }
  } else {
    return xaePvExprs(al_at(sp, 2n), null);
  }
}

/** Validates type annotations in `if-some`/`when-some` (typed binders and sub-expressions). */
export function xaeT18ValidateSomeTypes(hn: string, args: unknown, smap: unknown, tpset: unknown, effset: unknown): boolean {
  const sp = xaeT18ParseSome(hn, args);
  xaeT18ValidateSomeBndsTypes(al_at(sp, 0n), smap, tpset, effset);
  if (al_equal(hn, "if-some")) {
    xaeValidateExprTypes(al_at(sp, 1n), smap, tpset, effset);
    if (al_truthy(al_at(sp, 2n))) {
      return xaeValidateExprTypes(al_at(sp, 3n), smap, tpset, effset);
    } else {
      return true;
    }
  } else {
    return xaeValidateExprsTypes(al_at(sp, 1n), smap, tpset, effset);
  }
}

/** Validates optional type annotations and initializers of `if-some`/`when-some` bindings. */
// local
function xaeT18ValidateSomeBndsTypes(bnds: unknown, smap: unknown, tpset: unknown, effset: unknown): boolean {
  if ((bnds === null)) {
    return true;
  } else {
    const b = head(bnds);
    if ((!(al_at(b, 1n) === null))) {
      xaeChkNotValuesType(xaeValidateAndExpandType(al_at(b, 1n), smap, tpset, effset));
    } else {
      true;
    }
    xaeValidateExprTypes(al_at(b, 2n), smap, tpset, effset);
    return xaeT18ValidateSomeBndsTypes(tail(bnds), smap, tpset, effset);
  }
}

/** Validates type annotations in `if-match`/`when-match` expressions and pattern defaults. */
export function xaeT18ValidateIfmatchTypes(hn: string, args: unknown, smap: unknown, tpset: unknown, effset: unknown): boolean {
  const sp = xaeT18ParseIfmatch(hn, args);
  xaeValidateExprTypes(al_at(sp, 1n), smap, tpset, effset);
  xaeT18WalkPatDflts(al_at(sp, 0n), ((e) => {
    return xaeValidateExprTypes(e, smap, tpset, effset);
  }));
  if (al_equal(hn, "if-match")) {
    xaeValidateExprTypes(al_at(sp, 2n), smap, tpset, effset);
    if (al_truthy(al_at(sp, 3n))) {
      return xaeValidateExprTypes(al_at(sp, 4n), smap, tpset, effset);
    } else {
      return true;
    }
  } else {
    return xaeValidateExprsTypes(al_at(sp, 2n), smap, tpset, effset);
  }
}

/** Module-rewrites a `(record ...)` pattern: qualifies defaults in enclosing `base-lex`, leaves keys literal, binds puns/vars. */
export function xaeT18ModRwRecPat(args: unknown, baseLex: unknown, env: unknown, pvars: unknown, acc: unknown): unknown {
  if ((!pairp(args))) {
    return cons(reverse(acc), pvars);
  } else {
    const el = head(args);
    if ((pairp(el) && al_truthy(xaeProperListP(el)))) {
      const n = xaeProperListLenLoop(el, 0n);
      const k = head(el);
      if (((n === 1n) &&
        symbolp(k) &&
        (!(k === null)) &&
        al_truthy(xaeT15KwSymP(stringDowncase(al_str(k)))))) {
        const ks = al_str(k);
        const blow = stringDowncase(al_sub(ks, 1n, al_len(ks)));
        return xaeT18ModRwRecPat(tail(args), baseLex, env, (
          (al_equal(blow, "_") || al_equal(blow, "t") || al_equal(blow, "nil"))
            ? pvars
            : mapPut(pvars, blow, true)
        ), cons(el, acc));
      } else if (((n === 2n) && (!al_truthy(xaeT18OptKwP(head(tail(el))))))) {
        const r1 = xaeModSubpatEval(head(tail(el)), null, env, pvars, baseLex);
        return xaeT18ModRwRecPat(tail(args), baseLex, env, tail(r1), cons([k, head(r1)], acc));
      } else if (((n === 3n) && al_truthy(xaeT18OptKwP(head(tail(el)))))) {
        const r1 = xaeModSubpatEval(nth(2n, el), null, env, pvars, baseLex);
        return xaeT18ModRwRecPat(tail(args), baseLex, env, tail(r1), cons([k, head(tail(el)), head(r1)], acc));
      } else if (((n === 4n) && al_truthy(xaeT18OptKwP(head(tail(el)))))) {
        const bx = nth(2n, el);
        const ndflt = xaeModRwExpr(nth(3n, el), baseLex, env);
        const np = (
          (symbolp(bx) && (!(bx === null)))
            ? (() => {
              const blow = stringDowncase(al_str(bx));
              if ((al_equal(blow, "_") || al_equal(blow, "t") || al_equal(blow, "nil"))) {
                return pvars;
              } else {
                return mapPut(pvars, blow, true);
              }
            })()
            : pvars
        );
        return xaeT18ModRwRecPat(tail(args), baseLex, env, np, cons([k, head(tail(el)), bx, ndflt], acc));
      } else {
        return xaeT18ModRwRecPat(tail(args), baseLex, env, pvars, cons(el, acc));
      }
    } else {
      return xaeT18ModRwRecPat(tail(args), baseLex, env, pvars, cons(el, acc));
    }
  }
}

/** Module-rewrites `if-some`/`when-some` bindings sequentially and scopes binders over then/body only (not else). */
export function xaeT18ModRwSome(hd: unknown, hn: string, args: unknown, lex: unknown, env: unknown): unknown {
  const bnds = head(args);
  const isIf = al_equal(hn, "if-some");
  if ((!(pairp(bnds) && al_truthy(xaeProperListP(bnds))))) {
    return cons(hd, xaeModRwExprs(args, lex, env));
  } else if (symbolp(head(bnds))) {
    if ((xaeProperListLenLoop(bnds, 0n) === 2n)) {
      const ne = xaeModRwExpr(head(tail(bnds)), lex, env);
      const nlex = mapPut(lex, stringDowncase(al_str(head(bnds))), true);
      const nb = [head(bnds), ne];
      if (al_truthy(isIf)) {
        const nt = xaeModRwExpr(head(tail(args)), nlex, env);
        if (pairp(tail(tail(args)))) {
          return [hd, nb, nt, xaeModRwExpr(nth(2n, args), lex, env)];
        } else {
          return [hd, nb, nt];
        }
      } else {
        return cons(hd, cons(nb, xaeModRwExprs(tail(args), nlex, env)));
      }
    } else {
      return cons(hd, xaeModRwExprs(args, lex, env));
    }
  } else {
    const br = xaeModRwLetBnds(bnds, lex, lex, true, env, null);
    const rbnds = head(br);
    const blex = tail(br);
    if (al_truthy(isIf)) {
      const nt = xaeModRwExpr(head(tail(args)), blex, env);
      if (pairp(tail(tail(args)))) {
        return [hd, rbnds, nt, xaeModRwExpr(nth(2n, args), lex, env)];
      } else {
        return [hd, rbnds, nt];
      }
    } else {
      return cons(hd, cons(rbnds, xaeModRwExprs(tail(args), blex, env)));
    }
  }
}

/** Module-rewrites `if-match`/`when-match` (pat binders scope over then/body only, never else). */
export function xaeT18ModRwIfmatch(hd: unknown, hn: string, args: unknown, lex: unknown, env: unknown): unknown {
  const isIf = al_equal(hn, "if-match");
  const pr = xaeModPatEval(head(args), null, env, lex);
  const npat = head(pr);
  const clex = tail(pr);
  const ne = xaeModRwExpr(head(tail(args)), lex, env);
  if (al_truthy(isIf)) {
    const nt = xaeModRwExpr(nth(2n, args), clex, env);
    if (pairp(tail(tail(tail(args))))) {
      return [hd, npat, ne, nt, xaeModRwExpr(nth(3n, args), lex, env)];
    } else {
      return [hd, npat, ne, nt];
    }
  } else {
    return cons(hd, cons(npat, cons(ne, xaeModRwExprs(tail(tail(args)), clex, env))));
  }
}

/** Macro-expands record pattern defaults in `pat` under enclosing `lex` without touching keys or types. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeT18MacExpPat(pat: unknown, mmap: unknown, lex: unknown, mid: unknown, tot: unknown, menv: unknown): unknown {
  if (((!pairp(pat)) || (!symbolp(head(pat))))) {
    return [pat, mid, tot];
  } else if ((al_eq(head(pat), sym("quote")) || al_eq(head(pat), sym("__xa_vec_lit")))) {
    return [pat, mid, tot];
  } else if (al_truthy(xaeT18TyPatP(pat))) {
    if ((pairp(tail(pat)) && pairp(tail(tail(pat))))) {
      const [np, m1, t1] = xaeT18MacExpPat(head(tail(pat)), mmap, lex, mid, tot, menv);
      return [cons(head(pat), cons(np, tail(tail(pat)))), m1, t1];
    } else {
      return [pat, mid, tot];
    }
  } else if (al_truthy(xaeT18RecPatP(pat))) {
    const [nf, m1, t1] = xaeT18MacExpRecArgs(tail(pat), mmap, lex, mid, tot, menv, null);
    return [cons(head(pat), nf), m1, t1];
  } else {
    const [ns, m1, t1] = xaeT18MacExpPatList(tail(pat), mmap, lex, mid, tot, menv, null);
    return [cons(head(pat), ns), m1, t1];
  }
}

/** Helper macro-expanding record field sub-patterns and default expressions. */
// local
/** @caps (!io !fs !net !exec !actors !jit !try) */
function xaeT18MacExpRecArgs(args: unknown, mmap: unknown, lex: unknown, mid: unknown, tot: unknown, menv: unknown, acc: unknown): unknown {
  if ((!pairp(args))) {
    return [reverse(acc), mid, tot];
  } else {
    const el = head(args);
    if ((pairp(el) && al_truthy(xaeProperListP(el)))) {
      const n = xaeProperListLenLoop(el, 0n);
      if (((n === 2n) && (!al_truthy(xaeT18OptKwP(head(tail(el))))))) {
        const [np, m1, t1] = xaeT18MacExpPat(head(tail(el)), mmap, lex, mid, tot, menv);
        return xaeT18MacExpRecArgs(tail(args), mmap, lex, m1, t1, menv, cons([head(el), np], acc));
      } else if (((n === 3n) && al_truthy(xaeT18OptKwP(head(tail(el)))))) {
        const [np, m1, t1] = xaeT18MacExpPat(nth(2n, el), mmap, lex, mid, tot, menv);
        return xaeT18MacExpRecArgs(tail(args), mmap, lex, m1, t1, menv, cons([head(el), head(tail(el)), np], acc));
      } else if (((n === 4n) && al_truthy(xaeT18OptKwP(head(tail(el)))))) {
        const [nd, m1, t1] = xaeMacExpExpr(nth(3n, el), mmap, lex, 0n, mid, tot, menv);
        return xaeT18MacExpRecArgs(tail(args), mmap, lex, m1, t1, menv, cons([head(el), head(tail(el)), nth(2n, el), nd], acc));
      } else {
        return xaeT18MacExpRecArgs(tail(args), mmap, lex, mid, tot, menv, cons(el, acc));
      }
    } else {
      return xaeT18MacExpRecArgs(tail(args), mmap, lex, mid, tot, menv, cons(el, acc));
    }
  }
}

/** Helper macro-expanding a list of sub-patterns. */
// local
/** @caps (!io !fs !net !exec !actors !jit !try) */
function xaeT18MacExpPatList(ps: unknown, mmap: unknown, lex: unknown, mid: unknown, tot: unknown, menv: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return [reverse(acc), mid, tot];
  } else {
    const [np, m1, t1] = xaeT18MacExpPat(head(ps), mmap, lex, mid, tot, menv);
    return xaeT18MacExpPatList(tail(ps), mmap, lex, m1, t1, menv, cons(np, acc));
  }
}

/** Macro-expands `if-some`/`when-some` bindings and branches with proper sequential lexical shadowing. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeT18MacExpSome(hd: unknown, hn: string, args: unknown, mmap: unknown, lex: unknown, mid: unknown, tot: unknown, menv: unknown): unknown {
  const bnds = head(args);
  const isIf = al_equal(hn, "if-some");
  if ((!(pairp(bnds) && al_truthy(xaeProperListP(bnds))))) {
    const [na, m1, t1] = xaeMacExpList(args, mmap, lex, mid, tot, menv, null);
    return [cons(hd, na), m1, t1];
  } else if ((symbolp(head(bnds)) && (xaeProperListLenLoop(bnds, 0n) === 2n))) {
    const [ne, m1, t1] = xaeMacExpExpr(head(tail(bnds)), mmap, lex, 0n, mid, tot, menv);
    const nlex = mapPut(lex, stringDowncase(al_str(head(bnds))), true);
    const nb = [head(bnds), ne];
    if (al_truthy(isIf)) {
      const [nt, m2, t2] = xaeMacExpExpr(head(tail(args)), mmap, nlex, 0n, m1, t1, menv);
      if (pairp(tail(tail(args)))) {
        const [nel, m3, t3] = xaeMacExpExpr(nth(2n, args), mmap, lex, 0n, m2, t2, menv);
        return [[hd, nb, nt, nel], m3, t3];
      } else {
        return [[hd, nb, nt], m2, t2];
      }
    } else {
      const [nbody, m2, t2] = xaeMacExpList(tail(args), mmap, nlex, m1, t1, menv, null);
      return [cons(hd, cons(nb, nbody)), m2, t2];
    }
  } else {
    const [nb, blex, m1, t1] = xaeMacExpLetBnds(bnds, mmap, lex, lex, true, mid, tot, menv, null);
    if (al_truthy(isIf)) {
      const [nt, m2, t2] = xaeMacExpExpr(head(tail(args)), mmap, blex, 0n, m1, t1, menv);
      if (pairp(tail(tail(args)))) {
        const [nel, m3, t3] = xaeMacExpExpr(nth(2n, args), mmap, lex, 0n, m2, t2, menv);
        return [[hd, nb, nt, nel], m3, t3];
      } else {
        return [[hd, nb, nt], m2, t2];
      }
    } else {
      const [nbody, m2, t2] = xaeMacExpList(tail(args), mmap, blex, m1, t1, menv, null);
      return [cons(hd, cons(nb, nbody)), m2, t2];
    }
  }
}

/** Macro-expands `if-match`/`when-match` scrutinee, pattern defaults, and branches under pattern shadowing. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeT18MacExpIfmatch(hd: unknown, hn: string, args: unknown, mmap: unknown, lex: unknown, mid: unknown, tot: unknown, menv: unknown): unknown {
  const isIf = al_equal(hn, "if-match");
  const [npat, m0, t0] = xaeT18MacExpPat(head(args), mmap, lex, mid, tot, menv);
  const [ne, m1, t1] = xaeMacExpExpr(head(tail(args)), mmap, lex, 0n, m0, t0, menv);
  const nlex = xaeMacClausePatLex(npat, lex);
  if (al_truthy(isIf)) {
    const [nt, m2, t2] = xaeMacExpExpr(nth(2n, args), mmap, nlex, 0n, m1, t1, menv);
    if (pairp(tail(tail(tail(args))))) {
      const [nel, m3, t3] = xaeMacExpExpr(nth(3n, args), mmap, lex, 0n, m2, t2, menv);
      return [[hd, npat, ne, nt, nel], m3, t3];
    } else {
      return [[hd, npat, ne, nt], m2, t2];
    }
  } else {
    const [nbody, m2, t2] = xaeMacExpList(tail(tail(args)), mmap, nlex, m1, t1, menv, null);
    return [cons(hd, cons(npat, cons(ne, nbody))), m2, t2];
  }
}

/** Pushes macro-use work items for record defaults nested in `pat` onto `stk` under enclosing `lex`. */
export function xaeT18MacUsesPatDflts(pat: unknown, lex: unknown, stk: unknown): unknown {
  if (((!pairp(pat)) || (!symbolp(head(pat))))) {
    return stk;
  } else if ((al_eq(head(pat), sym("quote")) || al_eq(head(pat), sym("__xa_vec_lit")))) {
    return stk;
  } else if (al_truthy(xaeT18TyPatP(pat))) {
    if ((pairp(tail(pat)) && pairp(tail(tail(pat))))) {
      return xaeT18MacUsesPatDflts(head(tail(pat)), lex, stk);
    } else {
      return stk;
    }
  } else if (al_truthy(xaeT18RecPatP(pat))) {
    return xaeT18MacUsesRecDflts(tail(pat), lex, stk);
  } else {
    return xaeT18MacUsesPatsDflts(tail(pat), lex, stk);
  }
}

/** Helper pushing default expressions from record field patterns onto the macro-use stack. */
// local
function xaeT18MacUsesRecDflts(args: unknown, lex: unknown, stk: unknown): unknown {
  if ((!pairp(args))) {
    return stk;
  } else {
    const el = head(args);
    const s1 = (
      (pairp(el) && al_truthy(xaeProperListP(el)))
        ? (() => {
          const n = xaeProperListLenLoop(el, 0n);
          if (((n === 2n) && (!al_truthy(xaeT18OptKwP(head(tail(el))))))) {
            return xaeT18MacUsesPatDflts(head(tail(el)), lex, stk);
          } else if (((n === 3n) && al_truthy(xaeT18OptKwP(head(tail(el)))))) {
            return xaeT18MacUsesPatDflts(nth(2n, el), lex, stk);
          } else if (((n === 4n) && al_truthy(xaeT18OptKwP(head(tail(el)))))) {
            return cons(cons(nth(3n, el), lex), stk);
          } else {
            return stk;
          }
        })()
        : stk
    );
    return xaeT18MacUsesRecDflts(tail(args), lex, s1);
  }
}

/** Helper pushing default expressions from a list of sub-patterns onto the macro-use stack. */
// local
function xaeT18MacUsesPatsDflts(ps: unknown, lex: unknown, stk: unknown): unknown {
  if ((!pairp(ps))) {
    return stk;
  } else {
    return xaeT18MacUsesPatsDflts(tail(ps), lex, xaeT18MacUsesPatDflts(head(ps), lex, stk));
  }
}

/** Pushes macro-use work items for `if-some`/`when-some` onto `rem`. */
export function xaeT18MacUsesSome(hn: string, tl: unknown, lex: unknown, rem: unknown): unknown {
  const bnds = head(tl);
  const isIf = al_equal(hn, "if-some");
  if ((!(pairp(bnds) && al_truthy(xaeProperListP(bnds))))) {
    return xaeMacPushLex(tl, lex, rem);
  } else if ((symbolp(head(bnds)) && (xaeProperListLenLoop(bnds, 0n) === 2n))) {
    const nlex = mapPut(lex, stringDowncase(al_str(head(bnds))), true);
    const r1 = cons(cons(head(tail(bnds)), lex), rem);
    if (al_truthy(isIf)) {
      const r2 = cons(cons(head(tail(tl)), nlex), r1);
      if (pairp(tail(tail(tl)))) {
        return cons(cons(nth(2n, tl), lex), r2);
      } else {
        return r2;
      }
    } else {
      return xaeMacPushLex(tail(tl), nlex, r1);
    }
  } else {
    const pr = xaeMacUsesLetBnds(bnds, lex, lex, true, rem);
    if (al_truthy(isIf)) {
      const r1 = cons(cons(head(tail(tl)), tail(pr)), head(pr));
      if (pairp(tail(tail(tl)))) {
        return cons(cons(nth(2n, tl), lex), r1);
      } else {
        return r1;
      }
    } else {
      return xaeMacPushLex(tail(tl), tail(pr), head(pr));
    }
  }
}

/** Pushes macro-use work items for `if-match`/`when-match` (including record defaults) onto `rem`. */
export function xaeT18MacUsesIfmatch(hn: string, tl: unknown, lex: unknown, rem: unknown): unknown {
  const pat = head(tl);
  const isIf = al_equal(hn, "if-match");
  const nlex = xaeMacClausePatLex(pat, lex);
  const r0 = xaeT18MacUsesPatDflts(pat, lex, cons(cons(head(tail(tl)), lex), rem));
  if (al_truthy(isIf)) {
    const r1 = cons(cons(nth(2n, tl), nlex), r0);
    if (pairp(tail(tail(tail(tl))))) {
      return cons(cons(nth(3n, tl), lex), r1);
    } else {
      return r1;
    }
  } else {
    return xaeMacPushLex(tail(tail(tl)), nlex, r0);
  }
}

/** Maps `xae-smv-plug` over expanded `or` alternatives of a `(: p T)` sub-pattern without touching `T`. */
// local
function xaeT18PlugTyAlts(hd: unknown, alts: unknown, tail_2: unknown, ctx: unknown, acc: unknown): unknown {
  if ((alts === null)) {
    return reverse(acc);
  } else {
    return xaeT18PlugTyAlts(hd, tail(alts), tail_2, ctx, cons(xaeSmvPlug(cons(hd, cons(head(alts), tail_2)), ctx), acc));
  }
}

/** Finds the leftmost `or` inside `(: p T)`'s `p` only (ignoring `T`), else continues `xae-smv-find-or-cont`. */
export function xaeT18SmvFindOrTy(cur: unknown, ctx: unknown): unknown {
  if ((pairp(tail(cur)) && pairp(tail(tail(cur))))) {
    const alts = xaeSmvFindOr(head(tail(cur)), null);
    if ((alts === null)) {
      return xaeSmvFindOrCont(cur, ctx);
    } else {
      return xaeT18PlugTyAlts(head(cur), alts, tail(tail(cur)), ctx, null);
    }
  } else {
    return xaeSmvFindOrCont(cur, ctx);
  }
}

/** Rebuilds a record pattern for each expanded `or` alternative in one field slot and plugs into `ctx`. */
// local
function xaeT18PlugRecAlts(hd: unknown, prevRev: unknown, fieldFn: unknown, alts: unknown, rest: unknown, ctx: unknown, acc: unknown): unknown {
  if ((alts === null)) {
    return reverse(acc);
  } else {
    const nrec = cons(hd, xaeRevOnto(prevRev, cons(fieldFn(head(alts)), rest)));
    return xaeT18PlugRecAlts(hd, prevRev, fieldFn, tail(alts), rest, ctx, cons(xaeSmvPlug(nrec, ctx), acc));
  }
}

/** Searches `req`/`opt` sub-patterns of a `(record ...)` pattern for a leftmost `or`, skipping keys and defaults. */
// local
function xaeT18SmvFindOrRecLoop(hd: unknown, xs: unknown, prevRev: unknown, cur: unknown, ctx: unknown): unknown {
  if ((!pairp(xs))) {
    return xaeSmvFindOrCont(cur, ctx);
  } else {
    const el = head(xs);
    const rest = tail(xs);
    if ((pairp(el) && al_truthy(xaeProperListP(el)))) {
      const n = xaeProperListLenLoop(el, 0n);
      if (((n === 2n) && (!al_truthy(xaeT18OptKwP(head(tail(el))))))) {
        const alts = xaeSmvFindOr(head(tail(el)), null);
        if ((alts === null)) {
          return xaeT18SmvFindOrRecLoop(hd, rest, cons(el, prevRev), cur, ctx);
        } else {
          return xaeT18PlugRecAlts(hd, prevRev, ((a) => {
            return [head(el), a];
          }), alts, rest, ctx, null);
        }
      } else if (((n === 3n) && al_truthy(xaeT18OptKwP(head(tail(el)))))) {
        const alts = xaeSmvFindOr(nth(2n, el), null);
        if ((alts === null)) {
          return xaeT18SmvFindOrRecLoop(hd, rest, cons(el, prevRev), cur, ctx);
        } else {
          return xaeT18PlugRecAlts(hd, prevRev, ((a) => {
            return [head(el), head(tail(el)), a];
          }), alts, rest, ctx, null);
        }
      } else {
        return xaeT18SmvFindOrRecLoop(hd, rest, cons(el, prevRev), cur, ctx);
      }
    } else {
      return xaeT18SmvFindOrRecLoop(hd, rest, cons(el, prevRev), cur, ctx);
    }
  }
}

/** Entry point for `xae-smv-find-or` on `(record ...)` patterns. */
export function xaeT18SmvFindOrRec(cur: unknown, ctx: unknown): unknown {
  return xaeT18SmvFindOrRecLoop(head(cur), tail(cur), null, cur, ctx);
}

/** Finds the first dyn trait name inside `raw-ty`, looking through type aliases, `?`, `or`, and `u` (never into containers). */
export function xaeT18bDynTraitIn(rawTy: unknown, smap: unknown, tpset: unknown, depth: bigint): unknown {
  if (((rawTy === null) || (depth > 32n))) {
    return null;
  } else {
    const ty = xaeExpandType(rawTy, smap, tpset, new Map(), new Map());
    if (al_truthy(xaeT18bDynFormP(ty))) {
      const sp = (pairp(tail(ty)) ? xaeT18bTryParseDynSpec(head(tail(ty))) : null);
      if ((sp === null)) {
        return null;
      } else {
        return al_at(sp, 0n);
      }
    } else if ((pairp(ty) && symbolp(head(ty)) && (!(head(ty) === null)))) {
      const hs = stringDowncase(al_str(head(ty)));
      if ((al_equal(hs, "?") && pairp(tail(ty)))) {
        return xaeT18bDynTraitIn(head(tail(ty)), smap, tpset, al_wrap((depth + 1n)));
      } else if ((al_equal(hs, "or") || al_equal(hs, "u"))) {
        return xaeT18bDynTraitInList(tail(ty), smap, tpset, al_wrap((depth + 1n)));
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Scans union member types for the first dyn trait name. */
// local
function xaeT18bDynTraitInList(ts: unknown, smap: unknown, tpset: unknown, depth: bigint): unknown {
  if ((!pairp(ts))) {
    return null;
  } else {
    const hit = xaeT18bDynTraitIn(head(ts), smap, tpset, depth);
    if ((!(hit === null))) {
      return hit;
    } else {
      return xaeT18bDynTraitInList(tail(ts), smap, tpset, depth);
    }
  }
}

/** Returns the trait name when `raw-ty` is purely `(dyn T)` (or nullable `(? (dyn T))`), never a multi-member union. */
// local
function xaeT18bPureDynTrait(rawTy: unknown, smap: unknown, tpset: unknown, depth: bigint): unknown {
  if (((rawTy === null) || (depth > 32n))) {
    return null;
  } else {
    const ty = xaeExpandType(rawTy, smap, tpset, new Map(), new Map());
    if (al_truthy(xaeT18bDynFormP(ty))) {
      const sp = (pairp(tail(ty)) ? xaeT18bTryParseDynSpec(head(tail(ty))) : null);
      if ((sp === null)) {
        return null;
      } else {
        return al_at(sp, 0n);
      }
    } else if ((pairp(ty) &&
      symbolp(head(ty)) &&
      (!(head(ty) === null)) &&
      al_equal(stringDowncase(al_str(head(ty))), "?") &&
      pairp(tail(ty)))) {
      return xaeT18bPureDynTrait(head(tail(ty)), smap, tpset, al_wrap((depth + 1n)));
    } else {
      return null;
    }
  }
}

/** Raises the compiler-parity static opacity diagnostic naming the current function (when inside one) and trait `tn`. */
// local
function xaeT18bOpaqueErr(tn: string, ctx: unknown): unknown {
  const fnm = al_vec_get_or(ctx, 4n, null);
  return xaeRaise(("Type error" + ((fnm === null) ? "" : (" in " + fnm)) + ": dyn values are opaque; call a trait method of " + tn));
}

/** Checks that no argument at index `i < lim` has a statically dyn type. */
// local
function xaeT18bChkOpaqueArgs(args: unknown, i: bigint, lim: bigint, env: unknown, tpset: unknown, ctx: unknown): boolean {
  if (((!pairp(args)) || (i >= lim))) {
    return true;
  } else {
    const ty = xaeT18bInferTy(head(args), env, tpset, ctx);
    const tn = xaeT18bDynTraitIn(ty, al_at(ctx, 0n), tpset, 0n);
    if ((!(tn === null))) {
      return xaeT18bOpaqueErr(tn, ctx);
    } else {
      return xaeT18bChkOpaqueArgs(tail(args), al_wrap((i + 1n)), lim, env, tpset, ctx);
    }
  }
}

/** Checks that no key argument (even positions) of a `(map k v ...)` literal has a statically dyn type. */
// local
function xaeT18bChkOpaqueKeys(args: unknown, env: unknown, tpset: unknown, ctx: unknown): boolean {
  if ((!pairp(args))) {
    return true;
  } else {
    const ty = xaeT18bInferTy(head(args), env, tpset, ctx);
    const tn = xaeT18bDynTraitIn(ty, al_at(ctx, 0n), tpset, 0n);
    if ((!(tn === null))) {
      return xaeT18bOpaqueErr(tn, ctx);
    } else {
      return xaeT18bChkOpaqueKeys((pairp(tail(args)) ? tail(tail(args)) : null), env, tpset, ctx);
    }
  }
}

/** Enforces `(dyn Trait)` opacity on builtin calls, mirroring the compiler's `xa-trdyn-bi-opaque`. */
export function xaeT18bChkBiOpaque(h: string, args: unknown, env: unknown, tpset: unknown, ctx: unknown): boolean {
  if ((env.has(h) ||
    (al_at(ctx, 1n)).has(h) ||
    (al_at(ctx, 2n)).has(h) ||
    (al_at(ctx, 3n)).has(h) ||
    (!(xaeTraitOfMethod(h, al_at(ctx, 0n)) === null)))) {
    return true;
  } else if ((al_equal(h, "funcall") && pairp(args) && symbolp(head(args)) && (!(head(args) === null)))) {
    return xaeT18bChkBiOpaque(stringDowncase(al_str(head(args))), tail(args), env, tpset, ctx);
  } else if ((al_equal(h, "at") ||
    al_equal(h, "vec-ref") ||
    al_equal(h, "elt") ||
    al_equal(h, "nth") ||
    al_equal(h, "len") ||
    al_equal(h, "vec-len") ||
    al_equal(h, "length") ||
    al_equal(h, "equal") ||
    al_equal(h, "eq") ||
    al_equal(h, "=") ||
    al_equal(h, "hash") ||
    al_equal(h, "vec->list") ||
    al_equal(h, "vec-slice") ||
    al_equal(h, "vec-sub") ||
    al_equal(h, "vec-append") ||
    al_equal(h, "vec-take") ||
    al_equal(h, "vec-drop") ||
    al_equal(h, "vec-tail") ||
    al_equal(h, "vec-copy") ||
    al_equal(h, "vec-concat") ||
    al_equal(h, "pvec-ref") ||
    al_equal(h, "pvec-get") ||
    al_equal(h, "pvec-get-or") ||
    al_equal(h, "pvec-len") ||
    al_equal(h, "slice") ||
    al_equal(h, "sub") ||
    al_equal(h, "car") ||
    al_equal(h, "cdr") ||
    al_equal(h, "first") ||
    al_equal(h, "rest") ||
    al_equal(h, "reverse") ||
    al_equal(h, "string-length") ||
    al_equal(h, "aref"))) {
    return xaeT18bChkOpaqueArgs(args, 0n, 1000n, env, tpset, ctx);
  } else if ((al_equal(h, "put") ||
    al_equal(h, "get") ||
    al_equal(h, "get-or") ||
    al_equal(h, "map-get") ||
    al_equal(h, "map-get-or") ||
    al_equal(h, "map-put") ||
    al_equal(h, "has") ||
    al_equal(h, "map-has") ||
    al_equal(h, "del") ||
    al_equal(h, "map-del") ||
    al_equal(h, "vec-set") ||
    al_equal(h, "vec-get-or"))) {
    return xaeT18bChkOpaqueArgs(args, 0n, 2n, env, tpset, ctx);
  } else if ((al_equal(h, "vec-push") || al_equal(h, "pvec-push") || al_equal(h, "pvec-set"))) {
    return xaeT18bChkOpaqueArgs(args, 0n, 1n, env, tpset, ctx);
  } else if (al_equal(h, "pmap-vec")) {
    if ((pairp(args) && pairp(tail(args)))) {
      return xaeT18bChkOpaqueArgs(tail(args), 0n, 1n, env, tpset, ctx);
    } else {
      return true;
    }
  } else if (al_equal(h, "pfold")) {
    if ((pairp(args) && pairp(tail(args)) && pairp(tail(tail(args))) && pairp(tail(tail(tail(args)))))) {
      return xaeT18bChkOpaqueArgs(tail(tail(tail(args))), 0n, 1n, env, tpset, ctx);
    } else {
      return true;
    }
  } else if (al_equal(h, "map")) {
    return xaeT18bChkOpaqueKeys(args, env, tpset, ctx);
  } else {
    return true;
  }
}

/** True when `raw-ty` (expanded, peeling `?` and `or`) contains a `vec`, `vector`, or `tuple` type pattern member. */
// local
function xaeT18bTyVecLikeP(rawTy: unknown, smap: unknown, tpset: unknown, depth: bigint): boolean {
  if (((rawTy === null) || (depth > 32n))) {
    return null;
  } else {
    const ty = xaeExpandType(rawTy, smap, tpset, new Map(), new Map());
    if ((symbolp(ty) && (!(ty === null)))) {
      const s = stringDowncase(al_str(ty));
      return (al_equal(s, "vec") || (al_equal(s, "vector") || al_equal(s, "tuple")));
    } else if ((pairp(ty) && symbolp(head(ty)) && (!(head(ty) === null)))) {
      const hs = stringDowncase(al_str(head(ty)));
      if ((al_equal(hs, "vec") || al_equal(hs, "vector") || al_equal(hs, "tuple"))) {
        return true;
      } else if ((al_equal(hs, "?") && pairp(tail(ty)))) {
        return xaeT18bTyVecLikeP(head(tail(ty)), smap, tpset, al_wrap((depth + 1n)));
      } else if (al_equal(hs, "or")) {
        return xaeT18bTyVecLikeListP(tail(ty), smap, tpset, al_wrap((depth + 1n)));
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Scans a union member list for any vec/vector/tuple member. */
// local
function xaeT18bTyVecLikeListP(ts: unknown, smap: unknown, tpset: unknown, depth: bigint): boolean {
  if ((!pairp(ts))) {
    return null;
  } else if (al_truthy(xaeT18bTyVecLikeP(head(ts), smap, tpset, depth))) {
    return true;
  } else {
    return xaeT18bTyVecLikeListP(tail(ts), smap, tpset, depth);
  }
}

/** True when `raw-ty` expands to a structural `(record ...)` or `map` type that can never match a pure `(dyn T)`. */
// local
function xaeT18bTyRecOrMapP(rawTy: unknown, smap: unknown, tpset: unknown): boolean {
  const ty = xaeExpandType(rawTy, smap, tpset, new Map(), new Map());
  if ((symbolp(ty) && (!(ty === null)))) {
    return al_equal(stringDowncase(al_str(ty)), "map");
  } else if ((pairp(ty) && symbolp(head(ty)) && (!(head(ty) === null)))) {
    const hs = stringDowncase(al_str(head(ty)));
    return al_or(xaeT15RecordHeadP(hs), () => al_equal(hs, "map"));
  } else {
    return null;
  }
}

/**
 * Recursively checks `pat` against scrutinee type `sty` for forged dyn tags, opaque vector/literal patterns,
 * impossible record patterns, and nested sub-pattern opacity (`cons`, `list`, `vec`, `record`, struct/ADT, `:`, `or`).
 */
export function xaeT18bChkPatOpaque(pat: unknown, sty: unknown, armIdx: bigint, smap: unknown, tpset: unknown, ctx: unknown): boolean {
  const dynTn = xaeT18bDynTraitIn(sty, smap, tpset, 0n);
  const pureTn = xaeT18bPureDynTrait(sty, smap, tpset, 0n);
  if (vecp(pat)) {
    if (al_truthy(xaeT18bHasForgedDynP(pat))) {
      return xaeRaise("Type error: dyn values are built only by pack-dyn");
    } else if ((!(dynTn === null))) {
      return xaeT18bOpaqueErr(dynTn, ctx);
    } else {
      return true;
    }
  } else if ((!(pairp(pat) && symbolp(head(pat)) && (!(head(pat) === null))))) {
    return true;
  } else {
    const hn = stringDowncase(al_str(head(pat)));
    const fnm = al_vec_get_or(ctx, 4n, null);
    if (al_equal(hn, "quote")) {
      if (al_truthy(xaeT18bHasForgedDynP(tail(pat)))) {
        return xaeRaise("Type error: dyn values are built only by pack-dyn");
      } else {
        return true;
      }
    } else if (al_equal(hn, "__xa_vec_lit")) {
      if (al_truthy(xaeT18bHasForgedDynP(tail(pat)))) {
        return xaeRaise("Type error: dyn values are built only by pack-dyn");
      } else if ((!(dynTn === null))) {
        return xaeT18bOpaqueErr(dynTn, ctx);
      } else {
        return true;
      }
    } else if (al_equal(hn, "or")) {
      return xaeT18bChkPatsOpaque(tail(pat), sty, armIdx, smap, tpset, ctx);
    } else if (al_equal(hn, "vec")) {
      if ((!(dynTn === null))) {
        return xaeT18bOpaqueErr(dynTn, ctx);
      } else {
        return xaeT18bChkVecSubpats(tail(pat), sty, armIdx, smap, tpset, ctx);
      }
    } else if ((al_equal(hn, ":") && pairp(tail(pat)) && pairp(tail(tail(pat))))) {
      const sub = head(tail(pat));
      const rty = nth(2n, pat);
      if (((!(dynTn === null)) && al_truthy(xaeT18bTyVecLikeP(rty, smap, tpset, 0n)))) {
        return xaeT18bOpaqueErr(dynTn, ctx);
      } else if (((!(pureTn === null)) && al_truthy(xaeT18bTyRecOrMapP(rty, smap, tpset)))) {
        return xaeRaise(("Type error" + ((fnm === null) ? "" : (" in " + fnm)) + ": match arm " + al_str(armIdx) + " (" + xaeFormatSexp(pat) + ") can never match struct: dyn:" + xaeT18bDynNom(pureTn)));
      } else {
        return xaeT18bChkPatOpaque(sub, sty, armIdx, smap, tpset, ctx);
      }
    } else if (al_equal(hn, "record")) {
      if ((!(pureTn === null))) {
        return xaeRaise(("Type error" + ((fnm === null) ? "" : (" in " + fnm)) + ": match arm " + al_str(armIdx) + " (" + xaeFormatSexp(pat) + ") can never match struct: dyn:" + xaeT18bDynNom(pureTn)));
      } else {
        return xaeT18bChkRecSubpats(tail(pat), sty, armIdx, smap, tpset, ctx);
      }
    } else {
      return xaeT18bChkNestedPat(hn, tail(pat), sty, armIdx, smap, tpset, ctx);
    }
  }
}

/** Applies `xae-t18b-chk-pat-opaque` across every alternative of an `or` pattern. */
// local
function xaeT18bChkPatsOpaque(ps: unknown, sty: unknown, armIdx: bigint, smap: unknown, tpset: unknown, ctx: unknown): boolean {
  if ((!pairp(ps))) {
    return true;
  } else {
    xaeT18bChkPatOpaque(head(ps), sty, armIdx, smap, tpset, ctx);
    return xaeT18bChkPatsOpaque(tail(ps), sty, armIdx, smap, tpset, ctx);
  }
}

/** Checks paired sub-patterns against corresponding element types (or nil when the type list ends). */
// local
function xaeT18bChkZipPats(ps: unknown, ts: unknown, armIdx: bigint, smap: unknown, tpset: unknown, ctx: unknown): boolean {
  if ((!pairp(ps))) {
    return true;
  } else {
    xaeT18bChkPatOpaque(head(ps), (pairp(ts) ? head(ts) : null), armIdx, smap, tpset, ctx);
    return xaeT18bChkZipPats(tail(ps), (pairp(ts) ? tail(ts) : null), armIdx, smap, tpset, ctx);
  }
}

/** Checks every sub-pattern in `ps` against one uniform element type `ety`. */
// local
function xaeT18bChkAllPats(ps: unknown, ety: unknown, armIdx: bigint, smap: unknown, tpset: unknown, ctx: unknown): boolean {
  if ((!pairp(ps))) {
    return true;
  } else {
    xaeT18bChkPatOpaque(head(ps), ety, armIdx, smap, tpset, ctx);
    return xaeT18bChkAllPats(tail(ps), ety, armIdx, smap, tpset, ctx);
  }
}

/** Descends into `(vec p ...)` sub-patterns using element/tuple types from expanded `sty`. */
// local
function xaeT18bChkVecSubpats(ps: unknown, sty: unknown, armIdx: bigint, smap: unknown, tpset: unknown, ctx: unknown): boolean {
  const u = ((sty === null) ? null : xaeExpandType(xaeT12UnwrapOpt(sty), smap, tpset, new Map(), new Map()));
  const ch = ((pairp(u) && symbolp(head(u)) && (!(head(u) === null))) ? xaeUnbangTypeStr(head(u)) : "");
  if (((al_equal(ch, "vec") || al_equal(ch, "vector")) && pairp(tail(u)))) {
    return xaeT18bChkAllPats(ps, head(tail(u)), armIdx, smap, tpset, ctx);
  } else if (al_equal(ch, "tuple")) {
    return xaeT18bChkZipPats(ps, tail(u), armIdx, smap, tpset, ctx);
  } else {
    return xaeT18bChkAllPats(ps, null, armIdx, smap, tpset, ctx);
  }
}

/** Descends into `(record f ...)` field sub-patterns using field types from an expanded record or map `sty`. */
// local
function xaeT18bChkRecSubpats(fargs: unknown, sty: unknown, armIdx: bigint, smap: unknown, tpset: unknown, ctx: unknown): boolean {
  if ((!pairp(fargs))) {
    return true;
  } else {
    const u = ((sty === null) ? null : xaeExpandType(xaeT12UnwrapOpt(sty), smap, tpset, new Map(), new Map()));
    const ch = ((pairp(u) && symbolp(head(u)) && (!(head(u) === null))) ? xaeUnbangTypeStr(head(u)) : "");
    const rfs = (al_truthy(xaeT15RecordHeadP(ch)) ? al_at(xaeT15ParseRecord(u), 1n) : null);
    const mvt = ((al_equal(ch, "map") && pairp(tail(tail(u)))) ? [sym("?"), nth(2n, u)] : null);
    return xaeT18bChkRecFargs(fargs, rfs, mvt, armIdx, smap, tpset, ctx);
  }
}

/** Walks raw record pattern entries checking `(:k sub)` and `(:k :opt sub)` sub-patterns against their field types. */
// local
function xaeT18bChkRecFargs(fargs: unknown, rfs: unknown, mvt: unknown, armIdx: bigint, smap: unknown, tpset: unknown, ctx: unknown): boolean {
  if ((!pairp(fargs))) {
    return true;
  } else {
    const el = head(fargs);
    if ((pairp(el) && al_truthy(xaeProperListP(el)) && symbolp(head(el)) && (!(head(el) === null)))) {
      const n = xaeProperListLenLoop(el, 0n);
      const kw = stringDowncase(al_str(head(el)));
      const ft0 = ((rfs === null) ? mvt : xaeT18bRecFty(rfs, kw, null));
      if (((n === 2n) && (!al_truthy(xaeT18OptKwP(head(tail(el))))))) {
        xaeT18bChkPatOpaque(head(tail(el)), ft0, armIdx, smap, tpset, ctx);
      } else if (((n === 3n) && al_truthy(xaeT18OptKwP(head(tail(el)))))) {
        xaeT18bChkPatOpaque(nth(2n, el), ((ft0 === null) ? null : [sym("?"), ft0]), armIdx, smap, tpset, ctx);
      } else {
        true;
      }
    } else {
      true;
    }
    return xaeT18bChkRecFargs(tail(fargs), rfs, mvt, armIdx, smap, tpset, ctx);
  }
}

/** Descends into `cons`, `list`, and struct/ADT constructor sub-patterns using component types from expanded `sty`. */
// local
function xaeT18bChkNestedPat(hn: string, args: unknown, sty: unknown, armIdx: bigint, smap: unknown, tpset: unknown, ctx: unknown): boolean {
  const u = ((sty === null) ? null : xaeExpandType(xaeT12UnwrapOpt(sty), smap, tpset, new Map(), new Map()));
  const ch = ((pairp(u) && symbolp(head(u)) && (!(head(u) === null))) ? xaeUnbangTypeStr(head(u)) : "");
  if ((al_equal(hn, "cons") && pairp(args) && pairp(tail(args)))) {
    if ((al_equal(ch, "list") && pairp(tail(u)))) {
      xaeT18bChkPatOpaque(head(args), head(tail(u)), armIdx, smap, tpset, ctx);
      return xaeT18bChkPatOpaque(head(tail(args)), u, armIdx, smap, tpset, ctx);
    } else if ((al_equal(ch, "pair") && pairp(tail(tail(u))))) {
      xaeT18bChkPatOpaque(head(args), head(tail(u)), armIdx, smap, tpset, ctx);
      return xaeT18bChkPatOpaque(head(tail(args)), nth(2n, u), armIdx, smap, tpset, ctx);
    } else {
      return xaeT18bChkAllPats(args, null, armIdx, smap, tpset, ctx);
    }
  } else if (al_equal(hn, "list")) {
    return xaeT18bChkAllPats(args, ((al_equal(ch, "list") && pairp(tail(u))) ? head(tail(u)) : null), armIdx, smap, tpset, ctx);
  } else {
    const sctors = al_at(ctx, 2n);
    const mp = xaeSplitModPrefix(hn);
    const crec = al_or((sctors.get((head(mp) + "make-" + tail(mp))) ?? null), () => (sctors.get(hn) ?? null));
    const ftys = ((crec === null) ? null : ((pairp(al_at(crec, 1n)) &&
      pairp(u) &&
      al_equal(ch, al_at(crec, 0n)) &&
      (xaeProperListLenLoop(al_at(crec, 1n), 0n) === xaeProperListLenLoop(tail(u), 0n))) ? xaeT15SubstManyList(al_at(crec, 2n), xaeT18bZipBinds(al_at(crec, 1n), tail(u), new Map()), null) : al_at(crec, 2n)));
    return xaeT18bChkZipPats(args, ftys, armIdx, smap, tpset, ctx);
  }
}

