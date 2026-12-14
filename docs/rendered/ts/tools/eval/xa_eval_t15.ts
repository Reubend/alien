// [Alien pure view (ts) | 228 fns, 0 structs | 1 effectful]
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

/** True when `s` is a keyword symbol name (`:foo`, length >= 2). */
export function xaeT15KwSymP(s: string): boolean {
  return (al_bool((al_len(s) > 1n)) && al_bool((al_at(s, 0n) === 58n)));
}

/** True when `s` is a structural record type head (`record` or `!record`). */
export function xaeT15RecordHeadP(s: string): boolean {
  return (al_equal(s, "record") || al_equal(s, "!record"));
}

/** True when `texpr` is a `(record ...)` or `(!record ...)` list form. */
export function xaeT15RecordFormP(texpr: unknown): boolean {
  return (
    pairp(texpr)
      ? (
        symbolp(head(texpr))
          ? ((!(head(texpr) === null)) ? xaeT15RecordHeadP(stringDowncase(al_str(head(texpr)))) : null)
          : null
      )
      : null
  );
}

/** True when `x` is a `(:type ...)` associated-type declaration or binding entry. */
export function xaeT15AssocFormP(x: unknown): boolean {
  return (
    pairp(x) &&
    (
      symbolp(head(x)) &&
      (al_bool((!(head(x) === null))) && al_equal(stringDowncase(al_str(head(x))), ":type"))
    )
  );
}

/** Rejects a declared type, trait, or associated-type name whose raw spelling (or module base name) starts with a space. */
export function xaeT15ChkNoLeadSpace(raw: string): boolean {
  const base = tail(xaeSplitModPrefix(raw));
  if ((((al_len(raw) > 0n) && (al_at(raw, 0n) === 32n)) ||
    ((al_len(base) > 0n) && (al_at(base, 0n) === 32n)))) {
    return xaeRaise(("Type error: type name |" + raw + "| is reserved: names may not start with a space"));
  } else {
    return true;
  }
}

/** Validates a struct/data declared type name against leading spaces, keywords, and the reserved `record` builtin. */
export function xaeT15ChkDeclTypeName(raw: string, errpfx: string): boolean {
  const _sp = xaeT15ChkNoLeadSpace(raw);
  const low = stringDowncase(raw);
  const base = tail(xaeSplitModPrefix(low));
  if ((al_equal(base, "record") || al_equal(base, "dyn") || al_truthy(xaeT15KwSymP(base)))) {
    return xaeRaise((errpfx + ": invalid type name " + raw));
  } else {
    return true;
  }
}

/**
 * Shared Section 2.2 parameterized-impl predicate: parameterized iff the second element is a proper list
 * whose head is a symbol whose base name is none of def/defun/def-/defun-local and is not a keyword.
 */
export function xaeT15ImplParFormP(args: unknown): boolean {
  return (
    pairp(args)
      ? (
        pairp(tail(args))
          ? (
            al_truthy(xaeProperListP(args))
              ? (
                al_truthy(xaeProperListP(head(args)))
                  ? (() => {
                    const y = head(tail(args));
                    return (
                      pairp(y)
                        ? (
                          al_truthy(xaeProperListP(y))
                            ? (
                              pairp(tail(y))
                                ? (
                                  symbolp(head(y))
                                    ? (
                                      (!(head(y) === null))
                                        ? (() => {
                                          const bn = xaeBaseName(stringDowncase(al_str(head(y))));
                                          return (
                                            al_bool((!al_truthy(xaeImplDefHeadP(stringToSymbol(bn))))) &&
                                            al_bool((!al_truthy(xaeT15KwSymP(bn))))
                                          );
                                        })()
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
                  })()
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
}

/** Parses one constraint inside a `:where` tail: `(Trait T1 ... Tn)` or `(= (Assoc T1 ... Tn) T)`. */
// local
function xaeT15ParseWhereOne(c: unknown, nstr: string): unknown {
  if ((!(pairp(c) && al_truthy(xaeProperListP(c)) && symbolp(head(c)) && (!(head(c) === null))))) {
    return xaeRaise(("Type error: malformed :where constraint " + xaeFormatSexp(c) + " in " + nstr));
  } else {
    const hd = stringDowncase(al_str(head(c)));
    const n = xaeProperListLenLoop(c, 0n);
    if (al_equal(hd, "=")) {
      if (((n === 3n) &&
        pairp(head(tail(c))) &&
        al_truthy(xaeProperListP(head(tail(c)))) &&
        symbolp(head(head(tail(c)))) &&
        (!(head(head(tail(c))) === null)) &&
        pairp(tail(head(tail(c)))))) {
        return [sym("eq"), stringDowncase(al_str(head(head(tail(c))))), tail(head(tail(c))), nth(2n, c)];
      } else {
        return xaeRaise(("Type error: malformed equality constraint " + xaeFormatSexp(c) + " in " + nstr));
      }
    } else if (((n < 2n) || al_truthy(xaeSymBangP(head(c))) || al_truthy(xaeT15KwSymP(hd)))) {
      return xaeRaise(("Type error: malformed :where constraint " + xaeFormatSexp(c) + " in " + nstr));
    } else {
      return [sym("trait"), hd, tail(c)];
    }
  }
}

/** Parses a non-empty `:where` tail inside a generic function header. */
export function xaeT15ParseWhereTail(ps: unknown, nstr: string, seen: unknown): unknown {
  if ((!pairp(ps))) {
    return xaeRaise("Type error: :where needs at least one constraint");
  } else {
    return xaeT15ParseWhereLoop(ps, nstr, null);
  }
}

/** Merges single-parameter `:where (Trait a)` constraints on header type variables into the shorthand constraint alist `cns`. */
export function xaeT15MergeUnaryWcons(wcons: unknown, tpset: unknown, cns: unknown): unknown {
  if ((!pairp(wcons))) {
    return cns;
  } else {
    const w = head(wcons);
    const tp = xaeT18bUnaryWconTp(w, tpset);
    return xaeT15MergeUnaryWcons(tail(wcons), tpset, ((tp === null) ? cns : xaeT15AddCnsTrait(tp, al_at(w, 1n), cns)));
  }
}

/** Adds trait `tr` to `tp`'s constraint list inside `cns`. */
// local
function xaeT15AddCnsTrait(tp: string, tr: string, cns: unknown): unknown {
  if ((!pairp(cns))) {
    return [[tp, tr]];
  } else if (al_equal(head(head(cns)), tp)) {
    if (al_truthy(xaeEffMemberP(tr, tail(head(cns))))) {
      return cns;
    } else {
      return cons(cons(tp, cons(tr, tail(head(cns)))), tail(cns));
    }
  } else {
    return cons(head(cns), xaeT15AddCnsTrait(tp, tr, tail(cns)));
  }
}

/** Accumulates parsed `:where` constraints in declaration order. */
// local
function xaeT15ParseWhereLoop(ps: unknown, nstr: string, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return reverse(acc);
  } else {
    return xaeT15ParseWhereLoop(tail(ps), nstr, cons(xaeT15ParseWhereOne(head(ps), nstr), acc));
  }
}

/** Lexicographic byte comparison `a < b` on strings. */
// local
function xaeT15StrLtLoop(a: string, b: string, i: bigint, na: bigint, nb: bigint): boolean {
  if ((i >= na)) {
    return al_bool((i < nb));
  } else if ((i >= nb)) {
    return null;
  } else if ((al_at(a, i) === al_at(b, i))) {
    return xaeT15StrLtLoop(a, b, al_wrap((i + 1n)), na, nb);
  } else {
    return al_bool((al_at(a, i) < al_at(b, i)));
  }
}

/** True when string `a` sorts lexicographically before string `b`. */
// local
function xaeT15StrLtP(a: string, b: string): boolean {
  return xaeT15StrLtLoop(a, b, 0n, al_len(a), al_len(b));
}

/** Inserts one parsed field `#(key opt-p ftype)` into an ascending-by-key sorted list. */
// local
function xaeT15InsertField(fld: unknown, sorted: unknown): unknown {
  if ((sorted === null)) {
    return [fld];
  } else if (al_truthy(xaeT15StrLtP(al_at(fld, 0n), al_at(head(sorted), 0n)))) {
    return cons(fld, sorted);
  } else {
    return cons(head(sorted), xaeT15InsertField(fld, tail(sorted)));
  }
}

/** Parses one field spec `(:key T)` or `(:key :opt T)` into `#(key-str opt-p ftype)`. */
// local
function xaeT15ParseRecField(f: unknown): unknown {
  const n = (pairp(f) ? xaeProperListLenLoop(f, 0n) : -1n);
  if (((n === 2n) && symbolp(head(f)) && (!(head(f) === null)))) {
    const ks = stringDowncase(al_str(head(f)));
    if ((!al_truthy(xaeT15KwSymP(ks)))) {
      return xaeRaise(("Type error: record key must be a keyword symbol, got " + al_str(head(f))));
    } else {
      return [ks, null, head(tail(f))];
    }
  } else if (((n === 3n) &&
    symbolp(head(f)) &&
    (!(head(f) === null)) &&
    symbolp(head(tail(f))) &&
    (!(head(tail(f)) === null)) &&
    al_equal(stringDowncase(al_str(head(tail(f)))), ":opt"))) {
    const ks = stringDowncase(al_str(head(f)));
    if ((!al_truthy(xaeT15KwSymP(ks)))) {
      return xaeRaise(("Type error: record key must be a keyword symbol, got " + al_str(head(f))));
    } else {
      return [ks, true, nth(2n, f)];
    }
  } else {
    return xaeRaise(("Type error: malformed record field " + xaeFormatSexp(f) + ", expected (:key T) or (:key :opt T)"));
  }
}

/** Walks record arguments after `record`/`!record`, collecting sorted fields, openness, and optional row variable. */
// local
function xaeT15ParseRecArgs(args: unknown, seen: unknown, sorted: unknown): unknown {
  if ((args === null)) {
    return [true, sorted, null];
  } else if ((!pairp(args))) {
    return xaeRaise(("Type error: malformed record type tail " + xaeFormatSexp(args)));
  } else {
    const a = head(args);
    const rest = tail(args);
    if ((symbolp(a) && (!(a === null)) && al_equal(stringDowncase(al_str(a)), "&open"))) {
      if ((rest === null)) {
        return [null, sorted, null];
      } else if ((pairp(rest) && (tail(rest) === null) && symbolp(head(rest)) && (!(head(rest) === null)))) {
        return [null, sorted, stringDowncase(al_str(head(rest)))];
      } else {
        return xaeRaise("Type error: &open must end a record type");
      }
    } else if (pairp(a)) {
      const fld = xaeT15ParseRecField(a);
      const ks = al_at(fld, 0n);
      if (seen.has(ks)) {
        return xaeRaise(("Type error: duplicate record key " + ks));
      } else {
        return xaeT15ParseRecArgs(rest, mapPut(seen, ks, true), xaeT15InsertField(fld, sorted));
      }
    } else {
      return xaeRaise(("Type error: malformed record field " + xaeFormatSexp(a) + ", expected (:key T) or (:key :opt T)"));
    }
  }
}

/** Parses a `(record ...)` or `(!record ...)` form into `#(closed fields rowvar is-bang)`. */
export function xaeT15ParseRecord(texpr: unknown): unknown {
  const hd = head(texpr);
  const isb = xaeSymBangP(hd);
  const [closed, fields, rvar] = xaeT15ParseRecArgs(tail(texpr), new Map(), null);
  return [closed, fields, rvar, isb];
}

/** Checks record nesting depth (including through expanded aliases) against the 16-level cap. */
// local
function xaeT15ChkRecDepth(texpr: unknown, smap: unknown, tpset: unknown, depth: bigint): boolean {
  if ((depth > 16n)) {
    return xaeRaise("Type error: record type nests deeper than 16 levels");
  } else {
    const et = xaeExpandType(texpr, smap, tpset, new Map(), new Map());
    if (al_truthy(xaeT15RecordFormP(et))) {
      if ((depth >= 16n)) {
        return xaeRaise("Type error: record type nests deeper than 16 levels");
      } else {
        const rec = xaeT15ParseRecord(et);
        return xaeT15ChkRecFieldsDepth(al_at(rec, 1n), smap, tpset, al_wrap((depth + 1n)));
      }
    } else if (al_truthy(xaeT12RefineP(et, smap, tpset))) {
      return xaeT15ChkRecDepth(head(et), smap, tpset, depth);
    } else if (al_truthy(xaeT12QuoteTypeP(et))) {
      return true;
    } else if ((pairp(et) &&
      al_truthy(xaeProperListP(et)) &&
      symbolp(head(et)) &&
      (!(head(et) === null)) &&
      al_truthy((() => {
        const hs = stringDowncase(al_str(head(et)));
        return (al_equal(hs, "fn") || al_equal(hs, "function"));
      })()))) {
      if ((pairp(tail(et)) && pairp(tail(tail(et))))) {
        if ((pairp(head(tail(et))) && al_truthy(xaeProperListP(head(tail(et)))))) {
          xaeT15ChkListDepth(head(tail(et)), smap, tpset, depth);
        } else {
          true;
        }
        return xaeT15ChkRecDepth(nth(2n, et), smap, tpset, depth);
      } else {
        return true;
      }
    } else if ((pairp(et) && al_truthy(xaeProperListP(et)))) {
      return xaeT15ChkListDepth(tail(et), smap, tpset, depth);
    } else {
      return true;
    }
  }
}

/** Checks nesting depth across all parsed field types of a record. */
// local
function xaeT15ChkRecFieldsDepth(fields: unknown, smap: unknown, tpset: unknown, depth: bigint): boolean {
  if ((fields === null)) {
    return true;
  } else {
    xaeT15ChkRecDepth(al_at(head(fields), 2n), smap, tpset, depth);
    return xaeT15ChkRecFieldsDepth(tail(fields), smap, tpset, depth);
  }
}

/** Checks nesting depth across elements of a compound non-record type expression. */
// local
function xaeT15ChkListDepth(xs: unknown, smap: unknown, tpset: unknown, depth: bigint): boolean {
  if ((xs === null)) {
    return true;
  } else {
    xaeT15ChkRecDepth(head(xs), smap, tpset, depth);
    return xaeT15ChkListDepth(tail(xs), smap, tpset, depth);
  }
}

/** Validates every field type inside a parsed record field list. */
// local
function xaeT15ValidateRecFields(fields: unknown, smap: unknown, tpset: unknown, effset: unknown, depth: bigint): boolean {
  if ((fields === null)) {
    return true;
  } else {
    const ft = al_at(head(fields), 2n);
    xaeT21ChkRecFieldNoLin(ft);
    xaeValidateTypeExpr(ft, smap, tpset, effset, true, null);
    xaeT15ChkRecDepth(ft, smap, tpset, al_wrap((depth + 1n)));
    return xaeT15ValidateRecFields(tail(fields), smap, tpset, effset, depth);
  }
}

/** Validates `(record ...)` and `(!record ...)` syntax, uniqueness placement, row variable scope, field types, and depth. */
export function xaeT15ValidateRecord(texpr: unknown, smap: unknown, tpset: unknown, effset: unknown, intarg: unknown, isb: unknown, depth: bigint): boolean {
  if ((al_truthy(isb) && al_truthy(intarg))) {
    return xaeRaise("Type error: uniqueness annotation ! is only allowed at top level");
  } else {
    const rec = xaeT15ParseRecord(texpr);
    const fields = al_at(rec, 1n);
    const rvar = al_at(rec, 2n);
    if (((!(rvar === null)) && (!(al_truthy(xaeLrTpP(tpset, rvar)))))) {
      return xaeRaise(("Type error: row variable " + rvar + " is not declared in the header"));
    } else {
      return xaeT15ValidateRecFields(fields, smap, tpset, effset, depth);
    }
  }
}

/** Shape predicate for `xae-type-expr-p` recognizing `(record ...)` and `(!record ...)` without raising. */
export function xaeT15RecordTypeExprP(expr: unknown, smap: unknown, tpset: unknown): boolean {
  return xaeT15RecArgsShapeP(tail(expr));
}

/** Checks whether record argument items have the syntactic shape of field specs plus optional trailing `&open [r]`. */
// local
function xaeT15RecArgsShapeP(args: unknown): boolean {
  if ((args === null)) {
    return true;
  } else if ((symbolp(head(args)) &&
    (!(head(args) === null)) &&
    al_equal(stringDowncase(al_str(head(args))), "&open"))) {
    return (
      al_bool((tail(args) === null)) ||
      (
        al_bool((tail(tail(args)) === null)) &&
        (symbolp(head(tail(args))) && al_bool((!(head(tail(args)) === null))))
      )
    );
  } else if ((pairp(head(args)) &&
    al_truthy(xaeProperListP(head(args))) &&
    symbolp(head(head(args))) &&
    (!(head(head(args)) === null)) &&
    al_truthy(xaeT15KwSymP(stringDowncase(al_str(head(head(args)))))))) {
    const n = xaeProperListLenLoop(head(args), 0n);
    return (
      ((n === 2n) ||
        ((n === 3n) &&
          symbolp(head(tail(head(args)))) &&
          al_equal(stringDowncase(al_str(head(tail(head(args))))), ":opt")))
        ? xaeT15RecArgsShapeP(tail(args))
        : null
    );
  } else {
    return null;
  }
}

/** Collects alias references inside a `(record ...)` / `(!record ...)` type expression for cycle checks. */
export function xaeT15AliasRefsRecord(texpr: unknown, tpset: unknown, smap: unknown, acc: unknown): unknown {
  return xaeT15AliasRefsRecArgs(tail(texpr), tpset, smap, acc);
}

/** Walks record field specs collecting alias names from field value types. */
// local
function xaeT15AliasRefsRecArgs(args: unknown, tpset: unknown, smap: unknown, acc: unknown): unknown {
  if ((!pairp(args))) {
    return acc;
  } else {
    const a = head(args);
    if ((pairp(a) && al_truthy(xaeProperListP(a)))) {
      const n = xaeProperListLenLoop(a, 0n);
      if ((n === 2n)) {
        return xaeT15AliasRefsRecArgs(tail(args), tpset, smap, xaeAliasRefsLoop(head(tail(a)), tpset, smap, acc));
      } else if ((n === 3n)) {
        return xaeT15AliasRefsRecArgs(tail(args), tpset, smap, xaeAliasRefsLoop(nth(2n, a), tpset, smap, acc));
      } else {
        return xaeT15AliasRefsRecArgs(tail(args), tpset, smap, acc);
      }
    } else {
      return xaeT15AliasRefsRecArgs(tail(args), tpset, smap, acc);
    }
  }
}

/** Expands type aliases inside the field types of `(record ...)` / `(!record ...)` while keeping keys and `&open` intact. */
export function xaeT15ExpandRecordIn(texpr: unknown, smap: unknown, tpset: unknown, submap: unknown, visiting: unknown, budget: unknown): unknown {
  const [eargs, asz, b1] = xaeT15ExpandRecArgs(tail(texpr), smap, tpset, submap, visiting, budget, null, 0n);
  return [cons(head(texpr), eargs), al_wrap((1n + asz)), b1];
}

/** Expands field types across the argument list of a record type expression. */
// local
function xaeT15ExpandRecArgs(args: unknown, smap: unknown, tpset: unknown, submap: unknown, visiting: unknown, budget: unknown, acc: unknown, sz: unknown): unknown {
  if ((!pairp(args))) {
    return [reverse(acc), sz, budget];
  } else {
    const a = head(args);
    if ((pairp(a) &&
      al_truthy(xaeProperListP(a)) &&
      symbolp(head(a)) &&
      (!(head(a) === null)) &&
      al_truthy(xaeT15KwSymP(stringDowncase(al_str(head(a))))))) {
      const n = xaeProperListLenLoop(a, 0n);
      if ((n === 2n)) {
        const [et, esz, b1] = xaeExpandTypeIn(head(tail(a)), smap, tpset, submap, visiting, budget);
        return xaeT15ExpandRecArgs(tail(args), smap, tpset, submap, visiting, b1, cons([head(a), et], acc), al_wrap((sz + al_wrap((1n + esz)))));
      } else if (((n === 3n) &&
        symbolp(head(tail(a))) &&
        al_equal(stringDowncase(al_str(head(tail(a)))), ":opt"))) {
        const [et, esz, b1] = xaeExpandTypeIn(nth(2n, a), smap, tpset, submap, visiting, budget);
        return xaeT15ExpandRecArgs(tail(args), smap, tpset, submap, visiting, b1, cons([head(a), head(tail(a)), et], acc), al_wrap((sz + al_wrap((2n + esz)))));
      } else {
        return xaeT15ExpandRecArgs(tail(args), smap, tpset, submap, visiting, budget, cons(a, acc), al_wrap((sz + 1n)));
      }
    } else {
      return xaeT15ExpandRecArgs(tail(args), smap, tpset, submap, visiting, budget, cons(a, acc), al_wrap((sz + 1n)));
    }
  }
}

/** Converts a normalized field descriptor into a canonical printable type token for `"rec:..."` encoding. */
// local
function xaeT15PtToSexp(pt: unknown): unknown {
  if (al_equal(pt, 0n)) {
    return sym("any");
  } else if (al_equal(pt, 1n)) {
    return sym("i64");
  } else if (al_truthy(xaeOrPtP(pt))) {
    return cons(sym("or"), xaeT15PtsToSexp(tail(pt), null));
  } else if (al_truthy(xaeOptPtP(pt))) {
    return [sym("?"), xaeT15PtToSexp(tail(pt))];
  } else if (pairp(pt)) {
    return [sym("struct"), head(pt)];
  } else if (al_truthy(xaeStrPfxP(pt, "rec:"))) {
    return head(parseLisp(al_sub(pt, 4n, al_len(pt))));
  } else if (al_truthy(xaeStrPfxP(pt, "sym:"))) {
    return [sym("quote"), stringToSymbol(al_sub(pt, 4n, al_len(pt)))];
  } else if (al_truthy(xaeStrPfxP(pt, "tup:"))) {
    return cons(sym("tuple"), xaeT15RepeatAny(xaeParseUintLoop(pt, 4n, al_len(pt), 0n), null));
  } else if (al_truthy(xaeStrPfxP(pt, "vecn:"))) {
    return [sym("vec"), sym("any"), xaeParseUintLoop(pt, 5n, al_len(pt), 0n)];
  } else if (al_truthy(xaeStrPfxP(pt, "f64vn:"))) {
    return [sym("f64-vec"), xaeParseUintLoop(pt, 6n, al_len(pt), 0n)];
  } else if (al_truthy(xaeStrPfxP(pt, "i64vn:"))) {
    return [sym("i64-vec"), xaeParseUintLoop(pt, 6n, al_len(pt), 0n)];
  } else if (al_truthy(xaeStrPfxP(pt, "f32vn:"))) {
    return [sym("f32-vec"), xaeParseUintLoop(pt, 6n, al_len(pt), 0n)];
  } else if (al_truthy(xaeStrPfxP(pt, "i32vn:"))) {
    return [sym("i32-vec"), xaeParseUintLoop(pt, 6n, al_len(pt), 0n)];
  } else if (al_truthy(xaeStrPfxP(pt, "u8vn:"))) {
    return [sym("u8-vec"), xaeParseUintLoop(pt, 5n, al_len(pt), 0n)];
  } else if (al_truthy(xaeT12LenvarPtP(pt))) {
    return xaeT21LenvarToSexp(pt);
  } else if (al_truthy(xaeStrPfxP(pt, "opt:"))) {
    const inn = xaeOptInnerPt(pt);
    return [sym("?"), xaeT15PtToSexp(inn)];
  } else if (stringp(pt)) {
    return stringToSymbol(pt);
  } else {
    return sym("any");
  }
}

/** Builds a list of `n` `'any` symbols for canonical `(tuple any ...)` field guard reconstruction. */
// local
function xaeT15RepeatAny(n: bigint, acc: unknown): unknown {
  if ((n <= 0n)) {
    return acc;
  } else {
    return xaeT15RepeatAny(al_wrap((n - 1n)), cons(sym("any"), acc));
  }
}

/** Maps `xae-t15-pt-to-sexp` over a list of union member descriptors. */
// local
function xaeT15PtsToSexp(pts: unknown, acc: unknown): unknown {
  if ((pts === null)) {
    return reverse(acc);
  } else {
    return xaeT15PtsToSexp(tail(pts), cons(xaeT15PtToSexp(head(pts)), acc));
  }
}

/** Builds canonical sorted field sexps from parsed record fields for `"rec:<canon>"` runtime guard descriptors. */
// local
function xaeT15NormRecFields(fields: unknown, tpset: unknown, smap: unknown, acc: unknown): unknown {
  if ((fields === null)) {
    return reverse(acc);
  } else {
    const f = head(fields);
    const ksym = stringToSymbol(al_at(f, 0n));
    const optp = al_at(f, 1n);
    const fpt = xaeNormType(al_at(f, 2n), tpset, smap);
    const fsexp = xaeT15PtToSexp(fpt);
    const entry = (al_truthy(optp) ? [ksym, sym(":opt"), fsexp] : [ksym, fsexp]);
    return xaeT15NormRecFields(tail(fields), tpset, smap, cons(entry, acc));
  }
}

/** Normalizes `(record ...)` / `(!record ...)` to its canonical runtime guard descriptor `"rec:(record ...)"`. */
export function xaeT15NormRecord(typ: unknown, tpset: unknown, smap: unknown): string {
  const rec = xaeT15ParseRecord(typ);
  const closed = al_at(rec, 0n);
  const fsexps = xaeT15NormRecFields(al_at(rec, 1n), tpset, smap, null);
  const body = (al_truthy(closed) ? fsexps : append(fsexps, [sym("&open")]));
  return ("rec:" + xaeFormatSexp(cons(sym("record"), body)));
}

/** Checks all fields of a canonical record guard against map value `v`, counting required and present optional keys. */
// local
function xaeT15RecFieldsOkP(fields: unknown, v: unknown, smap: unknown, nreq: bigint, nopt: bigint): unknown {
  if ((fields === null)) {
    return [true, nreq, nopt];
  } else {
    const f = head(fields);
    const ksym = stringToSymbol(al_at(f, 0n));
    const optp = al_at(f, 1n);
    const fpt = xaeNormType(al_at(f, 2n), new Map(), smap);
    const present = al_bool(v.has(ksym));
    if (((!al_truthy(optp)) && (!al_truthy(present)))) {
      return [null, 0n, 0n];
    } else if ((!al_truthy(present))) {
      return xaeT15RecFieldsOkP(tail(fields), v, smap, nreq, nopt);
    } else if ((!(al_truthy(xaeTypeOkP(fpt, (v.get(ksym) ?? null), smap))))) {
      return [null, 0n, 0n];
    } else if (al_truthy(optp)) {
      return xaeT15RecFieldsOkP(tail(fields), v, smap, nreq, al_wrap((nopt + 1n)));
    } else {
      return xaeT15RecFieldsOkP(tail(fields), v, smap, al_wrap((nreq + 1n)), nopt);
    }
  }
}

/**
 * Evaluates a `"rec:(record ...)"` runtime guard against `v`: checks `mapp`, required keys, present optional keys,
 * and exact key count for closed records (handling both host maps and wrapped nan-maps).
 */
export function xaeT15RecOkP(pt: string, v: unknown, smap: unknown): boolean {
  if ((!al_truthy(xaeMapp(v)))) {
    return null;
  } else {
    const parsed = parseLisp(al_sub(pt, 4n, al_len(pt)));
    const rec = (
      (pairp(parsed) && al_truthy(xaeT15RecordFormP(head(parsed))))
        ? xaeT15ParseRecord(head(parsed))
        : null
    );
    if ((rec === null)) {
      return null;
    } else {
      const bv = (al_truthy(xaeNanMapP(v)) ? xaeNanMapBase(v) : v);
      const [ok, nreq, nopt] = xaeT15RecFieldsOkP(al_at(rec, 1n), bv, smap, 0n, 0n);
      return (
        al_truthy(ok)
          ? (
            al_bool((!(al_truthy(al_at(rec, 0n))))) ||
            al_bool((xaeMapLenVal(v) === al_wrap((nreq + nopt))))
          )
          : null
      );
    }
  }
}

/** Collects refinement predicates for every required and optional field of a record type bound to expression `to`. */
// local
function xaeT15RecFieldPreds(fields: unknown, smap: unknown, tpset: unknown, to_2: unknown, acc: unknown): unknown {
  if ((fields === null)) {
    return reverse(acc);
  } else {
    const f = head(fields);
    const ksym = stringToSymbol(al_at(f, 0n));
    const optp = al_at(f, 1n);
    const ft = al_at(f, 2n);
    const getE = [sym("map-get"), to_2, [sym("quote"), ksym]];
    const fps = xaeT12PredsFor(ft, smap, tpset, getE);
    if ((fps === null)) {
      return xaeT15RecFieldPreds(tail(fields), smap, tpset, to_2, acc);
    } else if (al_truthy(optp)) {
      const guarded = [sym("or"), [sym("not"), [sym("map-has"), to_2, [sym("quote"), ksym]]], xaeT12Conj(fps)];
      return xaeT15RecFieldPreds(tail(fields), smap, tpset, to_2, cons(guarded, acc));
    } else {
      return xaeT15RecFieldPreds(tail(fields), smap, tpset, to_2, xaeRevAppend(fps, acc));
    }
  }
}

/** True when `texpr` can expand to a record type without raising on an under-applied generic alias. */
// local
function xaeT15MaybeRecP(texpr: unknown, smap: unknown, tpset: unknown): boolean {
  if (al_truthy(xaeT15RecordFormP(texpr))) {
    return true;
  } else if ((symbolp(texpr) && (!(texpr === null)))) {
    const low = stringDowncase(al_str(texpr));
    const arec = (tpset.has(low) ? null : xaeLookupAlias(low, smap));
    return (al_bool((!(arec === null))) && al_bool((al_at(arec, 0n) === null)));
  } else if ((pairp(texpr) &&
    symbolp(head(texpr)) &&
    (!(head(texpr) === null)) &&
    al_truthy(xaeProperListP(texpr)))) {
    const low = stringDowncase(al_str(head(texpr)));
    const arec = xaeLookupAlias(low, smap);
    return (
      al_bool((!(arec === null))) &&
      al_bool((xaeProperListLenLoop(al_at(arec, 0n), 0n) === xaeProperListLenLoop(tail(texpr), 0n)))
    );
  } else {
    return null;
  }
}

/** Extracts `--check-contracts` refinement predicates from a record type (including plain and nullable record aliases). */
export function xaeT15RecRefinePreds(texpr: unknown, smap: unknown, tpset: unknown, to_2: unknown): unknown {
  if ((!(al_truthy(xaeT15MaybeRecP(texpr, smap, tpset))))) {
    return null;
  } else {
    const et = xaeExpandType(texpr, smap, tpset, new Map(), new Map());
    if (al_truthy(xaeT15RecordFormP(et))) {
      const rec = xaeT15ParseRecord(et);
      return xaeT15RecFieldPreds(al_at(rec, 1n), smap, tpset, to_2, null);
    } else if ((al_truthy(xaeT12OptTypeP(et)) && al_truthy(xaeT15RecordFormP(xaeT12UnwrapOpt(et))))) {
      const rec = xaeT15ParseRecord(xaeT12UnwrapOpt(et));
      const fps = xaeT15RecFieldPreds(al_at(rec, 1n), smap, tpset, to_2, null);
      if ((fps === null)) {
        return null;
      } else {
        return [[sym("if"), [sym("null"), to_2], true, xaeT12Conj(fps)]];
      }
    } else {
      return null;
    }
  }
}

/**
 * Registers a module trait's associated type names in `typmap` (with the trait's arity) so module type rewriting
 * qualifies both bare `Elem` and `(Elem c)` projections to `m/Elem` inside and outside the module.
 */
export function xaeT15ModAddTraitAssocs(f: unknown, typmap: unknown): unknown {
  const hdr = (pairp(tail(f)) ? head(tail(f)) : null);
  const ar = ((pairp(hdr) && al_truthy(xaeProperListP(hdr))) ? xaeT18bHdrTpCount(tail(hdr)) : 1n);
  const items = (pairp(tail(f)) ? xaeTraitBodyItems(tail(tail(f))) : null);
  return xaeT15ModAddAssocsLoop(items, ar, typmap);
}

/** Spine loop registering each `(:type Name ...)` entry into `typmap`. */
// local
function xaeT15ModAddAssocsLoop(items: unknown, ar: bigint, typmap: unknown): unknown {
  if ((!pairp(items))) {
    return typmap;
  } else {
    const it = head(items);
    if ((al_truthy(xaeT15AssocFormP(it)) &&
      pairp(tail(it)) &&
      symbolp(head(tail(it))) &&
      (!(head(tail(it)) === null)))) {
      return xaeT15ModAddAssocsLoop(tail(items), ar, mapPut(typmap, stringDowncase(al_str(head(tail(it)))), ar));
    } else {
      return xaeT15ModAddAssocsLoop(tail(items), ar, typmap);
    }
  }
}

/**
 * Rewrites field types inside `(record ...)` / `(!record ...)` during module flattening, each through
 * `xae-mod-rw-type-lex` under the lexical scope `lex` the record's own check sees (a parameter `lim` stays the local).
 */
export function xaeT15ModRwRecord(texpr: unknown, tpset: unknown, env: unknown, lex: unknown): unknown {
  return cons(head(texpr), xaeT15ModRwRecArgs(tail(texpr), tpset, env, lex, null));
}

/** Rewrites each record field entry while leaving keyword names, `:opt`, `&open`, and row variables unqualified. */
// local
function xaeT15ModRwRecArgs(args: unknown, tpset: unknown, env: unknown, lex: unknown, acc: unknown): unknown {
  if ((!pairp(args))) {
    return reverse(acc);
  } else {
    const a = head(args);
    if ((pairp(a) && al_truthy(xaeProperListP(a)))) {
      const n = xaeProperListLenLoop(a, 0n);
      if ((n === 2n)) {
        return xaeT15ModRwRecArgs(tail(args), tpset, env, lex, cons([head(a), xaeModRwTypeLex(head(tail(a)), tpset, env, lex)], acc));
      } else if (((n === 3n) &&
        symbolp(head(tail(a))) &&
        al_equal(stringDowncase(al_str(head(tail(a)))), ":opt"))) {
        return xaeT15ModRwRecArgs(tail(args), tpset, env, lex, cons([head(a), head(tail(a)), xaeModRwTypeLex(nth(2n, a), tpset, env, lex)], acc));
      } else {
        return xaeT15ModRwRecArgs(tail(args), tpset, env, lex, cons(a, acc));
      }
    } else {
      return xaeT15ModRwRecArgs(tail(args), tpset, env, lex, cons(a, acc));
    }
  }
}

/** Rewrites a trait associated-type declaration `(:type Name Bound ...)` in module scope. */
export function xaeT15ModRwAssocDecl(m: unknown, curmod: unknown, env: unknown, tdisp: string): unknown {
  if ((!(al_truthy(xaeProperListP(m)) &&
    pairp(tail(m)) &&
    symbolp(head(tail(m))) &&
    (!(head(tail(m)) === null))))) {
    return m;
  } else {
    const nm = xaeModQualifyTraitBinder(head(tail(m)), curmod, tdisp);
    const bnds = xaeModRwHdrTnames(tail(tail(m)), env, null);
    return cons(head(m), cons(nm, bnds));
  }
}

/** Rewrites an impl associated-type binding `(:type Name T)` in module scope. */
export function xaeT15ModRwAssocBind(d: unknown, env: unknown): unknown {
  if ((!(al_truthy(xaeProperListP(d)) &&
    (xaeProperListLenLoop(d, 0n) === 3n) &&
    symbolp(head(tail(d))) &&
    (!(head(tail(d)) === null))))) {
    return d;
  } else {
    const nm = xaeModRwSym(head(tail(d)), new Map(), null, env);
    const ty = xaeModRwType(nth(2n, d), xaeModEnvTpset(env), env);
    return [head(d), nm, ty];
  }
}

/** Rewrites constraints after `:where` in a generic `def` header during module flattening. */
export function xaeT15ModRwWhereList(cs: unknown, env: unknown, acc: unknown): unknown {
  if ((!pairp(cs))) {
    return reverse(acc);
  } else {
    const c = head(cs);
    return xaeT15ModRwWhereList(tail(cs), env, cons(
      (
        (pairp(c) && al_truthy(xaeProperListP(c)) && symbolp(head(c)) && (!(head(c) === null)))
          ? (() => {
            const h = stringDowncase(al_str(head(c)));
            if ((al_equal(h, "=") &&
              (xaeProperListLenLoop(c, 0n) === 3n) &&
              pairp(head(tail(c))) &&
              symbolp(head(head(tail(c)))))) {
              return [
                head(c),
                cons(
                  xaeModRwSym(head(head(tail(c))), new Map(), null, env),
                  xaeModRwTypeList(tail(head(tail(c))), xaeModEnvTpset(env), env, null)
                ),
                xaeModRwType(nth(2n, c), xaeModEnvTpset(env), env)
              ];
            } else {
              return cons(
                xaeModRwSym(head(c), new Map(), null, env),
                xaeModRwTypeList(tail(c), xaeModEnvTpset(env), env, null)
              );
            }
          })()
          : c
      ),
      acc
    ));
  }
}

/** True when a trait record has >= 2 type parameters (multi-parameter trait). */
export function xaeT15MpTraitP(trec: unknown): boolean {
  return (al_bool((al_len(trec) >= 5n)) && (pairp(al_at(trec, 4n)) && pairp(tail(al_at(trec, 4n)))));
}

/** Returns the full type parameter list of a trait record (compatible with Wave-T11 4-slot records). */
export function xaeT15TrecTps(trec: unknown): unknown {
  if ((al_len(trec) >= 5n)) {
    return al_at(trec, 4n);
  } else {
    return [al_at(trec, 1n)];
  }
}

/** Returns the associated type declarations list of a trait record, or nil. */
export function xaeT15TrecAssocs(trec: unknown): unknown {
  if ((al_len(trec) >= 6n)) {
    return al_at(trec, 5n);
  } else {
    return null;
  }
}

/** Returns true when a trait body list contains any `(:type ...)` entry. */
// local
function xaeT15HasAssocEntryP(xs: unknown): boolean {
  if ((!pairp(xs))) {
    return null;
  } else if (al_truthy(xaeT15AssocFormP(head(xs)))) {
    return true;
  } else {
    return xaeT15HasAssocEntryP(tail(xs));
  }
}

/** True when a `(trait ...)` declaration uses Wave-T15 features (N >= 2 params, `(:type ...)`, or N-ary supertraits). */
export function xaeT15TraitNeedsMpP(args: unknown): boolean {
  const hdr = (pairp(args) ? head(args) : null);
  const body = (pairp(args) ? tail(args) : null);
  const hasSup = (pairp(body) ? (al_truthy(xaeSuperKwP(head(body))) ? pairp(tail(body)) : null) : null);
  const items = (al_truthy(hasSup) ? tail(tail(body)) : body);
  return al_or(
    (
      pairp(hdr)
        ? (al_truthy(xaeProperListP(hdr)) ? al_bool((xaeProperListLenLoop(hdr, 0n) >= 3n)) : null)
        : null
    ),
    () => xaeT15HasAssocEntryP(items)
  );
}

/** True when an `(impl ...)` declaration must be handled by the Wave-T15 N-ary / associated-type impl evaluator. */
export function xaeT15ImplNeedsMpP(args: unknown, smap: unknown): boolean {
  if ((!(pairp(args) && al_truthy(xaeProperListP(args))))) {
    return null;
  } else {
    const isp = (
      al_truthy(xaeT15ImplParFormP(args))
        ? al_bool((!(al_truthy(xaeImplPlainHdrP(head(args), smap)))))
        : null
    );
    const hdr = (al_truthy(isp) ? head(tail(args)) : head(args));
    const body = (al_truthy(isp) ? tail(tail(args)) : tail(args));
    const tname = (
      (pairp(hdr) && symbolp(head(hdr)) && (!(head(hdr) === null)))
        ? stringDowncase(al_str(head(hdr)))
        : ""
    );
    const trec = (al_equal(tname, "") ? null : xaeLookupTrait(tname, smap));
    return al_or(
      (
        pairp(hdr)
          ? (al_truthy(xaeProperListP(hdr)) ? al_bool((xaeProperListLenLoop(hdr, 0n) >= 3n)) : null)
          : null
      ),
      () => al_or(
        xaeT15HasAssocEntryP(body),
        () => al_or(
          (
            (!(trec === null))
              ? al_or(xaeT15MpTraitP(trec), () => al_bool((!(xaeT15TrecAssocs(trec) === null))))
              : null
          ),
          () => (
            (!al_truthy(isp))
              ? (
                pairp(hdr)
                  ? (
                    pairp(tail(hdr))
                      ? (() => {
                        const et = xaeExpandType(head(tail(hdr)), smap, new Map(), new Map(), new Map());
                        return xaeT15RecordFormP(et);
                      })()
                      : null
                  )
                  : null
              )
              : null
          )
        )
      )
    );
  }
}

/** Prescans all `(:type Name ...)` declarations inside top-level traits so type validation knows projection heads. */
export function xaeT15PrescanAssocs(forms: unknown, smap: unknown): unknown {
  if ((!pairp(forms))) {
    return smap;
  } else {
    const f = head(forms);
    if ((pairp(f) &&
      symbolp(head(f)) &&
      al_equal(stringDowncase(al_str(head(f))), "trait") &&
      pairp(tail(f)) &&
      pairp(head(tail(f))) &&
      symbolp(head(head(tail(f)))))) {
      const tname = stringDowncase(al_str(head(head(tail(f)))));
      const ar = xaeT18bHdrTpCount(tail(head(tail(f))));
      const items = xaeTraitBodyItems(tail(tail(f)));
      return xaeT15PrescanAssocs(tail(forms), xaeT15PrescanTraitAssocs(items, tname, ar, smap));
    } else {
      return xaeT15PrescanAssocs(tail(forms), smap);
    }
  }
}

/** Registers prescanned associated-type projection arities in `smap` under `__trait_at_pre:<name>`. */
// local
function xaeT15PrescanTraitAssocs(items: unknown, tname: string, ar: bigint, smap: unknown): unknown {
  if ((!pairp(items))) {
    return smap;
  } else {
    const it = head(items);
    if ((al_truthy(xaeT15AssocFormP(it)) &&
      pairp(tail(it)) &&
      symbolp(head(tail(it))) &&
      (!(head(tail(it)) === null)))) {
      const anm = stringDowncase(al_str(head(tail(it))));
      return xaeT15PrescanTraitAssocs(tail(items), tname, ar, mapPut(smap, stringToSymbol(("__trait_at_pre:" + anm)), [tname, ar]));
    } else {
      return xaeT15PrescanTraitAssocs(tail(items), tname, ar, smap);
    }
  }
}

/** Looks up an associated-type projection record from live or prescanned metadata. */
export function xaeT15LookupAssoc(nm: string, smap: unknown): unknown {
  const r = (smap.get(stringToSymbol(("__trait_at:" + nm))) ?? null);
  if ((!(r === null))) {
    return r;
  } else {
    return (smap.get(stringToSymbol(("__trait_at_pre:" + nm))) ?? null);
  }
}

/** Validates an associated-type projection `(Assoc T1 ... Tn)` in `xae-validate-type-expr`. */
export function xaeT15AssocProjValidP(s: string, args: unknown, smap: unknown, tpset: unknown, effset: unknown): boolean {
  const arec = xaeT15LookupAssoc(s, smap);
  if ((arec === null)) {
    return null;
  } else {
    const ar = al_at(arec, 1n);
    const n = xaeProperListLenLoop(args, 0n);
    if ((!(n === ar))) {
      return xaeRaise(("Type error: associated type " + s + " expects " + al_str(ar) + " arguments, got " + al_str(n)));
    } else if ((al_len(tpset) === 0n)) {
      return xaeRaise(("Type error: projection " + xaeFormatSexp(cons(stringToSymbol(s), args)) + " used outside a trait-constrained scope"));
    } else {
      xaeValidateTypeList(args, smap, tpset, effset, true);
      return true;
    }
  }
}

/** Shape check for associated-type projections inside `xae-type-expr-p`. */
export function xaeT15AssocProjShapeP(s: string, args: unknown, smap: unknown, tpset: unknown): boolean {
  const arec = xaeT15LookupAssoc(s, smap);
  return (
    (!(arec === null))
      ? (
        (xaeProperListLenLoop(args, 0n) === al_at(arec, 1n))
          ? xaeTypeExprListP(args, smap, tpset)
          : null
      )
      : null
  );
}

/** Parses N >= 1 trait type parameters, rejecting duplicates, keywords, `!`-effects, builtins, and slashes. */
// local
function xaeT15ParseTraitTparams(ps: unknown, tname: string, seen: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return reverse(acc);
  } else {
    const p = head(ps);
    if ((!(symbolp(p) && (!(p === null))))) {
      return xaeRaise(("Trait error: invalid type parameter in trait " + tname));
    } else {
      const raw = al_str(p);
      const low = stringDowncase(raw);
      if (al_truthy(xaeSymBangP(p))) {
        return xaeRaise(("Trait error: effect parameters are not supported in the header of trait " + tname));
      } else if (al_truthy(xaeT15KwSymP(low))) {
        return xaeRaise(("Type error: keyword " + low + " is not a type parameter"));
      } else if ((al_truthy(xaeKnownTypeSymP(p)) || (stringFind(raw, "/", 0n) >= 0n))) {
        return xaeRaise(("Trait error: invalid type parameter " + low + " in trait " + tname));
      } else if (seen.has(low)) {
        return xaeRaise(("Trait error: trait " + tname + " declares type parameter " + low + " twice"));
      } else {
        return xaeT15ParseTraitTparams(tail(ps), tname, mapPut(seen, low, true), cons(low, acc));
      }
    }
  }
}

/** Parses a multi-parameter trait header `(Name tp1 tp2 ...)` into `(values tname tps)`. */
// local
function xaeT15ParseTraitHdr(hdr: unknown, smap: unknown): unknown {
  if (((!pairp(hdr)) ||
    (!al_truthy(xaeProperListP(hdr))) ||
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
      return [low, xaeT15ParseTraitTparams(tail(hdr), low, new Map(), null)];
    }
  }
}

/** Maps each argument symbol of a supertrait entry `(Super tp1 ...)` to its 0-based index in `tps`. */
// local
function xaeT15SuperArgIdxs(args: unknown, tps: unknown, sn: string, tname: string, acc: unknown): unknown {
  if ((!pairp(args))) {
    return reverse(acc);
  } else {
    const a = head(args);
    const alow = ((symbolp(a) && (!(a === null))) ? stringDowncase(al_str(a)) : "");
    const idx = xaeStrIndex(alow, tps, 0n);
    if ((idx < 0n)) {
      return xaeRaise(("Trait error: supertrait " + sn + " of trait " + tname + " must be applied to type parameters of " + tname));
    } else {
      return xaeT15SuperArgIdxs(tail(args), tps, sn, tname, cons(idx, acc));
    }
  }
}

/** Parses multi-parameter `:super` entries into `(values super-names super-maps)` where each map is `(super . idx-list)`. */
// local
function xaeT15ParseSupers(es: unknown, tname: string, tps: unknown, smap: unknown, seen: unknown, nacc: unknown, macc: unknown): unknown {
  if ((!pairp(es))) {
    return [reverse(nacc), reverse(macc)];
  } else {
    const e = head(es);
    if ((!(pairp(e) &&
      al_truthy(xaeProperListP(e)) &&
      symbolp(head(e)) &&
      (!(head(e) === null)) &&
      pairp(tail(e))))) {
      return xaeRaise(("Trait error: malformed supertrait " + xaeFormatSexp(e) + " in trait " + tname));
    } else {
      const sn = stringDowncase(al_str(head(e)));
      const strec = xaeLookupTrait(sn, smap);
      const want = ((strec === null) ? 0n : xaeProperListLenLoop(xaeT15TrecTps(strec), 0n));
      const got = xaeProperListLenLoop(tail(e), 0n);
      if (al_equal(sn, tname)) {
        return xaeRaise(("Trait error: supertrait cycle: " + tname + " -> " + tname));
      } else if ((strec === null)) {
        return xaeRaise(("Trait error: unknown supertrait " + sn + " of trait " + tname));
      } else if ((!(want === got))) {
        return xaeRaise(("Type error: trait " + sn + " expects " + al_str(want) + " type arguments, got " + al_str(got)));
      } else {
        const idxs = xaeT15SuperArgIdxs(tail(e), tps, sn, tname, null);
        const skey = (sn + ":" + xaeFormatSexp(idxs));
        if (seen.has(skey)) {
          return xaeRaise(("Trait error: duplicate supertrait " + sn + " in trait " + tname));
        } else {
          return xaeT15ParseSupers(tail(es), tname, tps, smap, mapPut(seen, skey, true), (al_truthy(xaeEffMemberP(sn, nacc)) ? nacc : cons(sn, nacc)), cons(cons(sn, idxs), macc));
        }
      }
    }
  }
}

/** Splits a trait's body items into `(values assoc-entries method-entries)`. */
// local
function xaeT15SplitTraitItems(items: unknown, aacc: unknown, macc: unknown): unknown {
  if ((!pairp(items))) {
    return [reverse(aacc), reverse(macc)];
  } else if (al_truthy(xaeT15AssocFormP(head(items)))) {
    return xaeT15SplitTraitItems(tail(items), cons(head(items), aacc), macc);
  } else {
    return xaeT15SplitTraitItems(tail(items), aacc, cons(head(items), macc));
  }
}

/** Parses and validates `(:type Name Bound ...)` entries against the program-wide trait member namespace. */
// local
function xaeT15ParseAssocs(aes: unknown, tname: string, tps: unknown, tpset: unknown, smap: unknown, seen: unknown, acc: unknown): unknown {
  if ((!pairp(aes))) {
    return reverse(acc);
  } else {
    const a = head(aes);
    if ((!(al_truthy(xaeProperListP(a)) &&
      pairp(tail(a)) &&
      symbolp(head(tail(a))) &&
      (!(head(tail(a)) === null))))) {
      return xaeRaise(("Trait error: malformed associated type " + xaeFormatSexp(a) + " in trait " + tname));
    } else {
      const raw = al_str(head(tail(a)));
      const _sp = xaeT15ChkNoLeadSpace(raw);
      const anm = stringDowncase(raw);
      const base = xaeBaseName(anm);
      const bnds = xaeT15ParseAssocBounds(tail(tail(a)), anm, tname, smap, null);
      if ((al_truthy(xaeSymBangP(head(tail(a)))) ||
        al_truthy(xaeT15KwSymP(base)) ||
        (!al_truthy(xaeQualNameOkP(anm))))) {
        return xaeRaise(("Trait error: invalid associated type name " + anm + " in trait " + tname));
      } else if ((!(al_truthy(xaeT15rAssocClash(anm, tname, tpset, smap, seen))))) {
        return null;
      } else {
        return xaeT15ParseAssocs(tail(aes), tname, tps, tpset, smap, mapPut(seen, anm, true), cons([anm, bnds], acc));
      }
    }
  }
}

/** Validates single-parameter trait bounds listed on `(:type Name Bound ...)`. */
// local
function xaeT15ParseAssocBounds(bs: unknown, anm: string, tname: string, smap: unknown, acc: unknown): unknown {
  if ((!pairp(bs))) {
    return reverse(acc);
  } else {
    const b = head(bs);
    if ((!(symbolp(b) && (!(b === null))))) {
      return xaeRaise(("Trait error: invalid bound on associated type " + anm + " in trait " + tname));
    } else {
      const bn = stringDowncase(al_str(b));
      const btrec = xaeLookupTrait(bn, smap);
      if (((btrec === null) || al_truthy(xaeT15MpTraitP(btrec)))) {
        return xaeRaise(("Trait error: associated type bound " + bn + " on " + anm + " must be a 1-parameter trait"));
      } else {
        return xaeT15ParseAssocBounds(tail(bs), anm, tname, smap, cons(bn, acc));
      }
    }
  }
}

/** Rewrites bare associated type names `Elem` inside a trait into explicit projections `(Elem tp1 ... tpN)`. */
// local
function xaeT15ExpandBareAssoc(texpr: unknown, amap: unknown, tps: unknown): unknown {
  if ((symbolp(texpr) && (!(texpr === null)) && amap.has(stringDowncase(al_str(texpr))))) {
    return cons(texpr, xaeT15SymsOfStrs(tps, null));
  } else if ((pairp(texpr) && al_truthy(xaeProperListP(texpr)))) {
    const h = head(texpr);
    if ((symbolp(h) && (!(h === null)) && amap.has(stringDowncase(al_str(h))))) {
      return cons(h, xaeT15ExpandBareAssocList(tail(texpr), amap, tps, null));
    } else {
      return cons(xaeT15ExpandBareAssoc(h, amap, tps), xaeT15ExpandBareAssocList(tail(texpr), amap, tps, null));
    }
  } else {
    return texpr;
  }
}

/** Helper mapping `xae-t15-expand-bare-assoc` over a list. */
// local
function xaeT15ExpandBareAssocList(xs: unknown, amap: unknown, tps: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return reverse(acc);
  } else {
    return xaeT15ExpandBareAssocList(tail(xs), amap, tps, cons(xaeT15ExpandBareAssoc(head(xs), amap, tps), acc));
  }
}

/** Converts a list of lowercase strings into symbols. */
// local
function xaeT15SymsOfStrs(ss: unknown, acc: unknown): unknown {
  if ((ss === null)) {
    return reverse(acc);
  } else {
    return xaeT15SymsOfStrs(tail(ss), cons(stringToSymbol(head(ss)), acc));
  }
}

/** Builds a lowercase-name map of associated types declared by a trait (plus its supertraits). */
// local
function xaeT15AssocMap(assocs: unknown, acc: unknown): unknown {
  if ((!pairp(assocs))) {
    return acc;
  } else {
    return xaeT15AssocMap(tail(assocs), mapPut(acc, al_at(head(assocs), 0n), true));
  }
}

/** True when `tp` appears in `texpr` outside associated-type projection arguments. */
// local
function xaeT15MentionsTpOutsideProjP(texpr: unknown, tp: string, smap: unknown): boolean {
  if ((symbolp(texpr) && (!(texpr === null)))) {
    return al_equal(stringDowncase(al_str(texpr)), tp);
  } else if (al_truthy(xaeT15QuoteOrEffP(texpr))) {
    return null;
  } else if ((pairp(texpr) && symbolp(head(texpr)) && (!(head(texpr) === null)))) {
    const hs = stringDowncase(al_str(head(texpr)));
    if ((!(xaeT15LookupAssoc(hs, smap) === null))) {
      return null;
    } else if (al_truthy(xaeT15RecordHeadP(hs))) {
      return xaeT15RecFieldsMentionTpP(al_at(xaeT15ParseRecord(texpr), 1n), tp, smap);
    } else {
      return xaeT15ListMentionsTpP(tail(texpr), tp, smap);
    }
  } else if (pairp(texpr)) {
    return al_or(
      xaeT15MentionsTpOutsideProjP(head(texpr), tp, smap),
      () => xaeT15MentionsTpOutsideProjP(tail(texpr), tp, smap)
    );
  } else {
    return null;
  }
}

/** True for a quoted singleton or capability list that carries no type variables. */
// local
function xaeT15QuoteOrEffP(x: unknown): boolean {
  return al_or(xaeT12QuoteTypeP(x), () => xaeSymBangP(x));
}

/** Checks whether any field type of a parsed record mentions `tp` outside projections. */
// local
function xaeT15RecFieldsMentionTpP(fields: unknown, tp: string, smap: unknown): boolean {
  if ((fields === null)) {
    return null;
  } else if (al_truthy(xaeT15MentionsTpOutsideProjP(al_at(head(fields), 2n), tp, smap))) {
    return true;
  } else {
    return xaeT15RecFieldsMentionTpP(tail(fields), tp, smap);
  }
}

/** Checks whether any element of `xs` mentions `tp` outside projections. */
// local
function xaeT15ListMentionsTpP(xs: unknown, tp: string, smap: unknown): boolean {
  if ((!pairp(xs))) {
    return null;
  } else if (al_truthy(xaeT15MentionsTpOutsideProjP(head(xs), tp, smap))) {
    return true;
  } else {
    return xaeT15ListMentionsTpP(tail(xs), tp, smap);
  }
}

/** Checks that a trait method mentions every trait type parameter outside projection arguments. */
// local
function xaeT15ChkMethodMentionsAll(tps: unknown, params: unknown, ret: unknown, mlow: string, tname: string, smap: unknown): boolean {
  if ((!pairp(tps))) {
    return true;
  } else {
    const tp = head(tps);
    const ptys = xaeT15ParamTys(params, null);
    const ok = al_or(xaeT15ListMentionsTpP(ptys, tp, smap), () => xaeT15MentionsTpOutsideProjP(ret, tp, smap));
    if ((!al_truthy(ok))) {
      return xaeRaise(("Trait error: method " + mlow + " of trait " + tname + " does not mention type parameter " + tp));
    } else {
      return xaeT15ChkMethodMentionsAll(tail(tps), params, ret, mlow, tname, smap);
    }
  }
}

/** Extracts raw parameter type expressions from `((x T) ...)`. */
// local
function xaeT15ParamTys(ps: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return reverse(acc);
  } else {
    return xaeT15ParamTys(tail(ps), cons(((pairp(head(ps)) && pairp(tail(head(ps)))) ? head(tail(head(ps))) : sym("any")), acc));
  }
}

/** Rewrites bare associated type names across a `((x T) ...)` parameter list. */
// local
function xaeT15ExpandParamsAssoc(ps: unknown, amap: unknown, tps: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return reverse(acc);
  } else {
    const p = head(ps);
    return xaeT15ExpandParamsAssoc(tail(ps), amap, tps, cons(
      ((pairp(p) && pairp(tail(p))) ? [head(p), xaeT15ExpandBareAssoc(head(tail(p)), amap, tps)] : p),
      acc
    ));
  }
}

/** Parses one Wave-T15 trait method (signature or default body) under N >= 1 type parameters and associated types. */
// local
function xaeT15ParseTraitMethod(item: unknown, tname: string, tps: unknown, tpset: unknown, amap: unknown, seen: unknown, smap: unknown): unknown {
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
      const _ef = xaeT18bChkMethodEff(eff, new Map(), mlow, tname);
      const params = xaeT15ExpandParamsAssoc(params0, amap, tps, null);
      const ret = xaeT15ExpandBareAssoc(ret0, amap, tps);
      const _pc = xaeTraitChkParams(params, mlow, tname, smap, tpset);
      const _rc = xaeValidateAndExpandRetType(ret, smap, tpset, new Map());
      const _uq = xaeTraitChkUnique(params, ret, mlow, tname);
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
          return xaeRaise(("Trait error: default method " + mlow + " of trait " + tname + " has an empty body"));
        } else {
          return [mlow, params, ret, eff, self, ar, ctrs, [head(item), body]];
        }
      } else {
        xaeTraitChkContracts(rest, mlow, tname);
        return [mlow, params, ret, eff, self, ar, rest];
      }
    }
  }
}

/** Parses all method entries of a Wave-T15 trait. */
// local
function xaeT15ParseTraitMethods(ms: unknown, tname: string, tps: unknown, tpset: unknown, amap: unknown, seen: unknown, smap: unknown, acc: unknown): unknown {
  if ((!pairp(ms))) {
    return reverse(acc);
  } else {
    const rec = xaeT15ParseTraitMethod(head(ms), tname, tps, tpset, amap, seen, smap);
    return xaeT15ParseTraitMethods(tail(ms), tname, tps, tpset, amap, mapPut(seen, al_at(rec, 0n), true), smap, cons(rec, acc));
  }
}

/** Registers each associated type of a trait in `smap` under `__trait_at:<name>`. */
// local
function xaeT15RegAssocs(assocs: unknown, tname: string, ar: bigint, smap: unknown): unknown {
  if ((!pairp(assocs))) {
    return smap;
  } else {
    const a = head(assocs);
    return xaeT15RegAssocs(tail(assocs), tname, ar, mapPut(smap, stringToSymbol(("__trait_at:" + al_at(a, 0n))), [tname, ar, al_at(a, 1n)]));
  }
}

/** Evaluates a Wave-T15 multi-parameter or associated-type `(trait (Name tp1 ...) [:super ...] ...)` declaration. */
export function xaeT15EvalTrait(args: unknown, genv: unknown): unknown {
  const smap = xaeGenvStructs(genv);
  const [tname, tps] = xaeT15ParseTraitHdr(head(args), smap);
  const tpset = xaeTparamSet(tps, new Map());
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
  const [sups, smaps] = xaeT15ParseSupers(supEs, tname, tps, smap, new Map(), null, null);
  const [aes, mitems] = xaeT15SplitTraitItems(rawItems, null, null);
  if (((mitems === null) && (sups === null) && (aes === null))) {
    return xaeRaise(("Trait error: trait " + tname + " declares no methods"));
  } else {
    const assocs = xaeT15ParseAssocs(aes, tname, tps, tpset, smap, new Map(), null);
    const smap1 = xaeT15RegAssocs(assocs, tname, xaeProperListLenLoop(tps, 0n), smap);
    const amap = xaeT15AssocMap(assocs, new Map());
    const ms = xaeT15ParseTraitMethods(mitems, tname, tps, tpset, amap, new Map(), smap1, null);
    const _mm = xaeTraitChkMethodMods(ms, tname);
    const _fr = xaeTraitChkFree(ms, tname, genv);
    const trec = [tname, head(tps), ms, sups, tps, assocs, smaps];
    const g1 = xaeGenvWithStructs(
      genv,
      mapPut(mapPut(smap1, sym("__xat_any_trait"), true), xaeTraitKey(tname), trec)
    );
    const g2 = xaeTraitRegisterMethods(ms, tname, g1);
    return [stringToSymbol(tname), g2];
  }
}

/** Canonical tuple key string for an N-ary concrete impl target tuple (`(i64 str)` -> `"(i64 str)"`). */
export function xaeT15TupleKey(tys: unknown): string {
  if ((pairp(tys) && (tail(tys) === null))) {
    return head(tys);
  } else {
    return ("(" + stringJoin(tys, " ") + ")");
  }
}

/** Splits an impl's member forms into `(values assoc-bindings def-forms)`. */
// local
function xaeT15SplitImplItems(items: unknown, bacc: unknown, dacc: unknown): unknown {
  if ((!pairp(items))) {
    return [reverse(bacc), reverse(dacc)];
  } else if (al_truthy(xaeT15AssocFormP(head(items)))) {
    return xaeT15SplitImplItems(tail(items), cons(head(items), bacc), dacc);
  } else {
    return xaeT15SplitImplItems(tail(items), bacc, cons(head(items), dacc));
  }
}

/** True when `texpr` contains any `!`-prefixed uniqueness annotation (ignoring concrete effects in `(fn ... eff)`). */
// local
function xaeT15HasUniqBangP(texpr: unknown): boolean {
  if (symbolp(texpr)) {
    return (
      al_truthy(xaeSymBangP(texpr))
        ? (
          al_bool((!(al_truthy(xaeCapNameValidP(al_sub(stringDowncase(al_str(texpr)), 1n, al_len(al_str(texpr)))))))) &&
          al_bool((!(al_equal(stringDowncase(al_str(texpr)), "!pure"))))
        )
        : null
    );
  } else if ((pairp(texpr) && symbolp(head(texpr)) && (!(head(texpr) === null)))) {
    const hs = stringDowncase(al_str(head(texpr)));
    if (al_truthy(xaeSymBangP(head(texpr)))) {
      return true;
    } else if ((al_equal(hs, "fn") || al_equal(hs, "function"))) {
      return (
        pairp(tail(texpr))
          ? (
            pairp(tail(tail(texpr)))
              ? al_or(xaeT15ListHasUniqP(head(tail(texpr))), () => xaeT15HasUniqBangP(nth(2n, texpr)))
              : null
          )
          : null
      );
    } else if (al_equal(hs, "quote")) {
      return null;
    } else {
      return xaeT15ListHasUniqP(tail(texpr));
    }
  } else if (pairp(texpr)) {
    return al_or(xaeT15HasUniqBangP(head(texpr)), () => xaeT15HasUniqBangP(tail(texpr)));
  } else {
    return null;
  }
}

/** Checks `xae-t15-has-uniq-bang-p` over a list of type expressions. */
// local
function xaeT15ListHasUniqP(xs: unknown): boolean {
  if ((!pairp(xs))) {
    return null;
  } else if (al_truthy(xaeT15HasUniqBangP(head(xs)))) {
    return true;
  } else {
    return xaeT15ListHasUniqP(tail(xs));
  }
}

/** Rejects any refined alias or inline refinement inside an associated type binding. */
// local
function xaeT15ChkAssocNoRefine(texpr: unknown, anm: string, smap: unknown, tpset: unknown): boolean {
  if (symbolp(texpr)) {
    const low = stringDowncase(al_str(texpr));
    if (((!tpset.has(low)) && (!(xaeT12RefineOf(texpr, smap, tpset) === null)))) {
      return xaeRaise(("Type error: associated type " + anm + " cannot be bound to the refined alias " + al_str(texpr) + "; bind its base type"));
    } else {
      return true;
    }
  } else if (al_truthy(xaeT12RefineP(texpr, smap, tpset))) {
    return xaeRaise(("Type error: associated type " + anm + " cannot be bound to a refined type; bind its base type"));
  } else if (pairp(texpr)) {
    xaeT15ChkAssocNoRefine(head(texpr), anm, smap, tpset);
    return xaeT15ChkAssocNoRefine(tail(texpr), anm, smap, tpset);
  } else {
    return true;
  }
}

/** Validates and collects `(:type Name T)` bindings for an impl, checking completeness, no `!`, no undeclared vars, no refinements. */
// local
function xaeT15ParseImplAssocs(bs: unknown, trec: unknown, tname: string, key: string, tpset: unknown, smap: unknown, acc: unknown): unknown {
  if ((!pairp(bs))) {
    return xaeT15ChkAllAssocsBound(xaeT15TrecAssocs(trec), acc, tname, key);
  } else {
    const b = head(bs);
    if ((!(al_truthy(xaeProperListP(b)) &&
      (xaeProperListLenLoop(b, 0n) === 3n) &&
      symbolp(head(tail(b))) &&
      (!(head(tail(b)) === null))))) {
      return xaeRaise(("Impl error: malformed associated type binding " + xaeFormatSexp(b) + " in impl " + tname));
    } else {
      const anm = stringDowncase(al_str(head(tail(b))));
      const ty = nth(2n, b);
      const decl = xaeT15FindAssoc(xaeT15TrecAssocs(trec), anm);
      if ((decl === null)) {
        return xaeRaise(("Impl error: trait " + tname + " has no associated type " + anm));
      } else if (acc.has(anm)) {
        return xaeRaise(("Impl error: duplicate binding for associated type " + anm + " in impl " + tname));
      } else if ((al_truthy(xaeT15rChkBinding(ty, ty, smap)) && al_truthy(xaeT15HasUniqBangP(ty)))) {
        return xaeRaise(("Type error: associated type " + anm + " cannot be bound to a unique type"));
      } else {
        xaeValidateTypeExpr(ty, smap, tpset, new Map(), null, null);
        xaeT15ChkAssocNoRefine(ty, anm, smap, tpset);
        return xaeT15ParseImplAssocs(tail(bs), trec, tname, key, tpset, smap, mapPut(acc, anm, ty));
      }
    }
  }
}

/** Finds an associated type record `#(name bounds)` in a trait's assoc list, or nil. */
// local
function xaeT15FindAssoc(assocs: unknown, nm: string): unknown {
  if ((!pairp(assocs))) {
    return null;
  } else if ((al_equal(al_at(head(assocs), 0n), nm) ||
    al_equal(xaeBaseName(al_at(head(assocs), 0n)), xaeBaseName(nm)))) {
    return head(assocs);
  } else {
    return xaeT15FindAssoc(tail(assocs), nm);
  }
}

/** Verifies every associated type declared by `tname` is bound in `bmap`. */
// local
function xaeT15ChkAllAssocsBound(assocs: unknown, bmap: unknown, tname: string, key: string): unknown {
  if ((!pairp(assocs))) {
    return bmap;
  } else {
    const anm = al_at(head(assocs), 0n);
    if ((bmap.has(anm) || bmap.has(xaeBaseName(anm)))) {
      return xaeT15ChkAllAssocsBound(tail(assocs), bmap, tname, key);
    } else {
      return xaeRaise(("Impl error: impl of trait " + tname + " for " + key + " does not bind associated type " + anm));
    }
  }
}

/** Validates concrete impl target types `T1 ... Tn`, rejecting structural records and unknown types. */
// local
function xaeT15ChkConcTargets(ts: unknown, tname: string, smap: unknown, acc: unknown): unknown {
  if ((!pairp(ts))) {
    return reverse(acc);
  } else {
    const t0 = head(ts);
    const et = xaeExpandType(t0, smap, new Map(), new Map(), new Map());
    if (al_truthy(xaeT15RecordFormP(et))) {
      return xaeRaise("Impl error: a structural record type cannot be an impl target; wrap it in a struct");
    } else if ((!(symbolp(t0) && (!(t0 === null))))) {
      return xaeRaise(("Impl error: invalid target type " + xaeFormatSexp(t0) + " for trait " + tname));
    } else {
      const ty = stringDowncase(al_str(t0));
      if ((!(al_truthy(xaeImplTargetOkP(ty, smap))))) {
        return xaeRaise(("Impl error: invalid target type " + ty + " for trait " + tname));
      } else {
        return xaeT15ChkConcTargets(tail(ts), tname, smap, cons(ty, acc));
      }
    }
  }
}

/** Parses one position of a parameterized impl target tuple into `(conc ty)`, `(ctor head vars)`, or `(var v)`. */
// local
function xaeT15ParsePatPos(p: unknown, tpset: unknown, tname: string, smap: unknown, seen: unknown): unknown {
  if ((symbolp(p) && (!(p === null)))) {
    const low = stringDowncase(al_str(p));
    if (tpset.has(low)) {
      if (seen.has(low)) {
        return xaeRaise(("Impl error: impl variable " + low + " occurs twice in the target of trait " + tname));
      } else {
        return [[sym("var"), low], mapPut(seen, low, true), null];
      }
    } else if (al_truthy(xaeT15RecordFormP(xaeExpandType(p, smap, new Map(), new Map(), new Map())))) {
      return xaeRaise("Impl error: a structural record type cannot be an impl target; wrap it in a struct");
    } else if (al_truthy(xaeImplTargetOkP(low, smap))) {
      return [[sym("conc"), low], seen, true];
    } else {
      return xaeRaise(("Impl error: invalid target type " + low + " for trait " + tname));
    }
  } else if ((pairp(p) && al_truthy(xaeProperListP(p)) && symbolp(head(p)) && (!(head(p) === null)))) {
    const ctor = stringDowncase(al_str(head(p)));
    if (al_truthy(xaeT15RecordHeadP(ctor))) {
      return xaeRaise("Impl error: a structural record type cannot be an impl target; wrap it in a struct");
    } else {
      const [kind, arity] = xaeImplParCtor(ctor, smap);
      if (al_equal(kind, "")) {
        return xaeRaise(("Impl error: invalid target type " + xaeFormatSexp(p) + " for trait " + tname));
      } else if ((!(xaeProperListLenLoop(tail(p), 0n) === arity))) {
        return xaeRaise(("Impl error: target type " + xaeFormatSexp(p) + " of impl " + tname + " expects " + al_str(arity) + " type arguments"));
      } else {
        const [vars, seen2] = xaeT15ParseCtorVars(tail(p), tpset, tname, seen, null);
        return [[sym("ctor"), ctor, vars], seen2, true];
      }
    }
  } else {
    return xaeRaise(("Impl error: invalid target type " + xaeFormatSexp(p) + " for trait " + tname));
  }
}

/** Validates constructor pattern arguments are distinct impl type variables. */
// local
function xaeT15ParseCtorVars(args: unknown, tpset: unknown, tname: string, seen: unknown, acc: unknown): unknown {
  if ((!pairp(args))) {
    return [reverse(acc), seen];
  } else {
    const a = head(args);
    if ((!(symbolp(a) && (!(a === null))))) {
      return xaeRaise(("Impl error: invalid pattern argument " + xaeFormatSexp(a) + " in impl " + tname));
    } else {
      const low = stringDowncase(al_str(a));
      if ((!tpset.has(low))) {
        return xaeRaise(("Impl error: undeclared impl variable " + low + " in target of trait " + tname));
      } else if (seen.has(low)) {
        return xaeRaise(("Impl error: impl variable " + low + " occurs twice in the target of trait " + tname));
      } else {
        return xaeT15ParseCtorVars(tail(args), tpset, tname, mapPut(seen, low, true), cons(low, acc));
      }
    }
  }
}

/** Parses all target positions of a parameterized impl, verifying linearity and at least one anchored position. */
// local
function xaeT15ParsePatTuple(ps: unknown, tpset: unknown, tname: string, smap: unknown, seen: unknown, anchored: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    if ((!al_truthy(anchored))) {
      return xaeRaise(("Impl error: impl of " + tname + " must anchor at least one position"));
    } else {
      return [reverse(acc), seen];
    }
  } else {
    const [pat, seen2, anch2] = xaeT15ParsePatPos(head(ps), tpset, tname, smap, seen);
    return xaeT15ParsePatTuple(tail(ps), tpset, tname, smap, seen2, (al_truthy(anchored) ? anchored : anch2), cons(pat, acc));
  }
}

/** True when two target pattern positions unify (var with anything, conc with equal conc, ctor with equal head). */
// local
function xaeT15PatPosOverlapP(p1: unknown, p2: unknown): boolean {
  const k1 = al_at(p1, 0n);
  const k2 = al_at(p2, 0n);
  if ((al_eq(k1, sym("var")) || al_eq(k2, sym("var")))) {
    return true;
  } else if ((al_eq(k1, sym("conc")) && al_eq(k2, sym("conc")))) {
    return al_equal(al_at(p1, 1n), al_at(p2, 1n));
  } else if ((al_eq(k1, sym("ctor")) && al_eq(k2, sym("ctor")))) {
    return al_equal(al_at(p1, 1n), al_at(p2, 1n));
  } else {
    return null;
  }
}

/** True when two target pattern tuples of equal arity overlap position-wise. */
// local
function xaeT15PatTupleOverlapP(ts1: unknown, ts2: unknown): boolean {
  if (((ts1 === null) && (ts2 === null))) {
    return true;
  } else if (((ts1 === null) || (ts2 === null))) {
    return null;
  } else if (al_truthy(xaeT15PatPosOverlapP(head(ts1), head(ts2)))) {
    return xaeT15PatTupleOverlapP(tail(ts1), tail(ts2));
  } else {
    return null;
  }
}

/**
 * Checks that a new impl's pattern tuple does not overlap any previously registered impl of `tname` (`key` is the
 * new impl's target display, used only in the diagnostic).
 */
// local
function xaeT15ChkOverlap(pats: unknown, key: string, tname: string, smap: unknown): boolean {
  return xaeT15ChkOverlapLoop(al_map_get_or(smap, stringToSymbol(("__impl_pats:" + tname)), null), pats, key, tname);
}

/** Walks existing registered impl entries `#(key pats ...)` checking for position-wise overlap. */
// local
function xaeT15ChkOverlapLoop(entries: unknown, pats: unknown, key: string, tname: string): boolean {
  if ((!pairp(entries))) {
    return true;
  } else {
    const e = head(entries);
    if (al_truthy(xaeT15PatTupleOverlapP(pats, al_at(e, 1n)))) {
      return xaeRaise(("Impl error: overlapping impls of trait " + tname + " for " + xaeT15rTgtDisp(al_at(e, 4n)) + " and " + key));
    } else {
      return xaeT15ChkOverlapLoop(tail(entries), pats, key, tname);
    }
  }
}

/** Formats a pattern tuple into a unique canonical key string (N = 1 constructor uses bare head for Wave-T11 parity). */
// local
function xaeT15PatKey(pats: unknown, acc: unknown): string {
  if (((acc === null) &&
    pairp(pats) &&
    (tail(pats) === null) &&
    al_eq(al_at(head(pats), 0n), sym("ctor")))) {
    return al_at(head(pats), 1n);
  } else if ((!pairp(pats))) {
    return xaeT15TupleKey(reverse(acc));
  } else {
    const p = head(pats);
    return xaeT15PatKey(tail(pats), cons(
      (al_eq(al_at(p, 0n), sym("conc")) ? al_at(p, 1n) : (al_eq(al_at(p, 0n), sym("var")) ? "_" : ("(" + al_at(p, 1n) + ")"))),
      acc
    ));
  }
}

/** Substitutes multiple trait type parameters and associated type bindings inside a surface type expression. */
// local
function xaeT15SubstMany(texpr: unknown, submap: unknown): unknown {
  if ((symbolp(texpr) && (!(texpr === null)))) {
    const low = stringDowncase(al_str(texpr));
    if (submap.has(low)) {
      return (submap.get(low) ?? null);
    } else {
      return texpr;
    }
  } else if ((pairp(texpr) && symbolp(head(texpr)) && (!(head(texpr) === null)))) {
    const h = stringDowncase(al_str(head(texpr)));
    if (submap.has(("at:" + h))) {
      return (submap.get(("at:" + h)) ?? null);
    } else {
      return cons(head(texpr), xaeT15SubstManyList(tail(texpr), submap, null));
    }
  } else if (pairp(texpr)) {
    return cons(xaeT15SubstMany(head(texpr), submap), xaeT15SubstMany(tail(texpr), submap));
  } else {
    return texpr;
  }
}

/** Helper mapping `xae-t15-subst-many` over a list. */
// local
function xaeT15SubstManyList(xs: unknown, submap: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return reverse(acc);
  } else {
    return xaeT15SubstManyList(tail(xs), submap, cons(xaeT15SubstMany(head(xs), submap), acc));
  }
}

/** Builds a substitution map from trait parameter names + associated type bindings to target types. */
// local
function xaeT15BuildSubmap(tps: unknown, targets: unknown, abinds: unknown, acc: unknown): unknown {
  if (((!pairp(tps)) || (!pairp(targets)))) {
    return xaeT15AddAssocSubs(mapKeys(abinds), abinds, acc);
  } else {
    return xaeT15BuildSubmap(tail(tps), tail(targets), abinds, mapPut(acc, head(tps), head(targets)));
  }
}

/** Adds `at:<assoc>` and bare `<assoc>` entries from an impl's associated type binding map. */
// local
function xaeT15AddAssocSubs(ks: unknown, abinds: unknown, acc: unknown): unknown {
  if ((!pairp(ks))) {
    return acc;
  } else {
    const k = head(ks);
    const v = (abinds.get(k) ?? null);
    const b = xaeBaseName(k);
    return xaeT15AddAssocSubs(tail(ks), abinds, mapPut(mapPut(mapPut(mapPut(acc, k, v), ("at:" + k), v), b, v), ("at:" + b), v));
  }
}

/** Compiles and installs each `(def m ...)` method of a Wave-T15 impl into `genv`, returning `(values tbl genv)`. */
// local
function xaeT15InstallImplDefs(dfs: unknown, trec: unknown, tname: string, key: string, btp: unknown, abinds: unknown, genv: unknown, tbl: unknown): unknown {
  if ((!pairp(dfs))) {
    return [tbl, genv];
  } else {
    const d = head(dfs);
    if ((!(pairp(d) &&
      al_truthy(xaeProperListP(d)) &&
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
      } else {
        const mnm = al_at(rec, 0n);
        const paramsRaw = nth(2n, d);
        const after = tail(tail(tail(d)));
        const hasRet = xaeReturnArrowP(after);
        const rawret = (al_truthy(hasRet) ? xaeReturnTypeWithBody(after, "impl") : null);
        const after1 = (al_truthy(hasRet) ? tail(tail(after)) : after);
        const rem = xaeSplitDefunCap(after1, new Map());
        const cinfo = xaeSplitContractsLoop(rem, null, null, null);
        const body = al_at(cinfo, 3n);
        const smap = xaeGenvStructs(genv);
        const pinfo = xaeParseParamsWithReqs(paramsRaw, "impl", smap, btp, new Map());
        const params = al_at(pinfo, 0n);
        const preqs = append(al_at(pinfo, 1n), al_at(cinfo, 0n));
        const clo = xaeMakeCloTrc(
          params,
          body,
          null,
          genv,
          (tname + ":" + key + ":" + mnm),
          preqs,
          al_at(cinfo, 1n),
          al_at(cinfo, 2n),
          xaeOptPts(xaeParamsPtypes(paramsRaw, btp, smap)),
          (al_truthy(hasRet) ? xaeRetMarker(rawret, btp, smap) : null),
          al_at(pinfo, 2n),
          xaeCapsOfDef(
            after1,
            new Map(),
            null,
            (al_truthy(hasRet) ? hasRet : xaeCapsTypedParamsP(paramsRaw)),
            paramsRaw,
            null
          )
        );
        const ng = xaeEnvDefineGlobal(xaeImplFnSym(tname, key, mnm), clo, genv);
        return xaeT15InstallImplDefs(tail(dfs), trec, tname, key, btp, abinds, ng, mapPut(tbl, stringToSymbol(mnm), true));
      }
    }
  }
}

/** Installs trait default methods omitted by a Wave-T15 impl after substituting target types and associated bindings. */
// local
function xaeT15FillDefaults(ms: unknown, tname: string, key: string, submap: unknown, btp: unknown, genv: unknown, tbl: unknown): unknown {
  if ((!pairp(ms))) {
    return [tbl, genv];
  } else {
    const rec = head(ms);
    const mnm = al_at(rec, 0n);
    if (((!((tbl.get(stringToSymbol(mnm)) ?? null) === null)) ||
      (al_len(rec) < 8n) ||
      (!(vecp(al_at(rec, 7n)))))) {
      return xaeT15FillDefaults(tail(ms), tname, key, submap, btp, genv, tbl);
    } else {
      const dvec = al_at(rec, 7n);
      const paramsRaw = xaeT15SubstMany(al_at(rec, 1n), submap);
      const retRaw = xaeT15SubstMany(al_at(rec, 2n), submap);
      const smap = xaeGenvStructs(genv);
      const pinfo = xaeParseParamsWithReqs(paramsRaw, "impl", smap, btp, new Map());
      const clo = xaeMakeCloTrc(
        al_at(pinfo, 0n),
        al_at(dvec, 1n),
        null,
        genv,
        (tname + ":" + key + ":" + mnm),
        al_at(pinfo, 1n),
        null,
        null,
        xaeOptPts(xaeParamsPtypes(paramsRaw, btp, smap)),
        xaeRetMarker(retRaw, btp, smap),
        al_at(pinfo, 2n),
        xaeCapsSpecMask((pairp(al_at(dvec, 0n)) ? head(al_at(dvec, 0n)) : null), new Map(), true)
      );
      const ng = xaeEnvDefineGlobal(xaeImplFnSym(tname, key, mnm), clo, genv);
      return xaeT15FillDefaults(tail(ms), tname, key, submap, btp, ng, mapPut(tbl, stringToSymbol(mnm), true));
    }
  }
}

/** Evaluates a Wave-T15 concrete or parameterized N-ary / associated-type `(impl ...)` declaration. */
export function xaeT15EvalImpl(args: unknown, genv: unknown): unknown {
  const smap = xaeGenvStructs(genv);
  const isp = (
    al_truthy(xaeT15ImplParFormP(args))
      ? al_bool((!(al_truthy(xaeImplPlainHdrP(head(args), smap)))))
      : null
  );
  const hdr = (al_truthy(isp) ? head(tail(args)) : head(args));
  const items = (al_truthy(isp) ? tail(tail(args)) : tail(args));
  if ((!(pairp(hdr) && al_truthy(xaeProperListP(hdr)) && symbolp(head(hdr)) && (!(head(hdr) === null))))) {
    return xaeRaise("Impl error: expected (impl (Trait Type ...) ...)");
  } else {
    const tname = stringDowncase(al_str(head(hdr)));
    const trec = xaeLookupTrait(tname, smap);
    if ((trec === null)) {
      return xaeRaise(("Impl error: unknown trait " + tname));
    } else {
      const tps = xaeT15TrecTps(trec);
      const want = xaeProperListLenLoop(tps, 0n);
      const got = xaeProperListLenLoop(tail(hdr), 0n);
      if ((!(want === got))) {
        return xaeRaise(("Type error: trait " + tname + " expects " + al_str(want) + " type arguments, got " + al_str(got)));
      } else if (al_truthy(isp)) {
        return xaeT15EvalImplPar(head(args), tail(hdr), items, trec, tname, smap, genv);
      } else {
        return xaeT15EvalImplConc(tail(hdr), items, trec, tname, smap, genv);
      }
    }
  }
}

/** Evaluates a concrete Wave-T15 impl `(impl (Trait T1 ... Tn) [:type ...] (def ...) ...)`. */
// local
function xaeT15EvalImplConc(targets: unknown, items: unknown, trec: unknown, tname: string, smap: unknown, genv: unknown): unknown {
  const tys = xaeT15ChkConcTargets(targets, tname, smap, null);
  const key = xaeT15TupleKey(tys);
  const pats = xaeT15ConcPats(tys, null);
  const _ov = xaeT15ChkOverlap(pats, xaeT15rTgtDisp(targets), tname, smap);
  const [abs_2, dfs] = xaeT15SplitImplItems(items, null, null);
  const abinds = xaeT15ParseImplAssocs(abs_2, trec, tname, key, new Map(), smap, new Map());
  const submap = xaeT15BuildSubmap(xaeT15TrecTps(trec), targets, abinds, new Map());
  const _sg = xaeT15rChkMpSigs(dfs, trec, tname, xaeT15rTgtDisp(targets), submap, new Map(), smap);
  const [tbl1, g1] = xaeT15InstallImplDefs(dfs, trec, tname, key, new Map(), abinds, genv, new Map());
  const [tbl2, g2] = xaeT15FillDefaults(al_at(trec, 2n), tname, key, submap, new Map(), g1, tbl1);
  const _cm = xaeImplChkComplete(al_at(trec, 2n), tbl2, tname, key);
  const sm0 = xaeGenvStructs(g2);
  const oldPs = al_map_get_or(sm0, stringToSymbol(("__impl_pats:" + tname)), null);
  const ent = [key, pats, null, abinds, targets];
  const pend = [tname, key, targets, new Map(), null, abinds, trec];
  const sm1 = mapPut(mapPut(mapPut(mapPut(sm0, xaeImplKey(tname, key), tbl2), stringToSymbol(("__impl_pats:" + tname)), cons(ent, oldPs)), stringToSymbol(("__impl_at:" + tname + ":" + key)), abinds), sym("__xat_t15_pending"), cons(pend, al_map_get_or(sm0, sym("__xat_t15_pending"), null)));
  return [stringToSymbol((tname + ":" + key)), xaeGenvWithStructs(g2, sm1)];
}

/** Wraps each concrete type name as a `(conc ty)` pattern entry for overlap checking. */
// local
function xaeT15ConcPats(tys: unknown, acc: unknown): unknown {
  if ((!pairp(tys))) {
    return reverse(acc);
  } else {
    return xaeT15ConcPats(tail(tys), cons([sym("conc"), head(tys)], acc));
  }
}

/** Evaluates a parameterized Wave-T15 impl `(impl (tpdecl ...) (Trait P1 ... Pn) [:type ...] (def ...) ...)`. */
// local
function xaeT15EvalImplPar(tpdecls: unknown, targets: unknown, items: unknown, trec: unknown, tname: string, smap: unknown, genv: unknown): unknown {
  const [tps, eps, cns, _wc] = xaeParseFnTparamsLoop(tpdecls, ("impl " + tname), new Map(), null, null, null);
  if (pairp(eps)) {
    return xaeRaise(("Impl error: effect parameters are not supported in impl " + tname));
  } else if ((tps === null)) {
    return xaeRaise(("Impl error: parameterized impl of trait " + tname + " declares no type parameters"));
  } else {
    const tpset = xaeTparamSet(tps, new Map());
    const [pats, _seen] = xaeT15ParsePatTuple(targets, tpset, tname, smap, new Map(), null, null);
    const key = xaeT15PatKey(pats, null);
    const _ov = xaeT15ChkOverlap(pats, xaeT15rTgtDisp(targets), tname, smap);
    const _cv = xaeImplParChkCons(cns, tname, key, smap);
    const [abs_2, dfs] = xaeT15SplitImplItems(items, null, null);
    const abinds = xaeT15ParseImplAssocs(abs_2, trec, tname, xaeT15rTgtDisp(targets), tpset, smap, new Map());
    const submap = xaeT15BuildSubmap(xaeT15TrecTps(trec), targets, abinds, new Map());
    const _sg = xaeT15rChkMpSigs(dfs, trec, tname, xaeT15rTgtDisp(targets), submap, tpset, smap);
    const [tbl1, g1] = xaeT15InstallImplDefs(dfs, trec, tname, key, tpset, abinds, genv, new Map());
    const [tbl2, g2] = xaeT15FillDefaults(al_at(trec, 2n), tname, key, submap, tpset, g1, tbl1);
    const _cm = xaeImplChkComplete(al_at(trec, 2n), tbl2, tname, key);
    const sm0 = xaeGenvStructs(g2);
    const oldPs = al_map_get_or(sm0, stringToSymbol(("__impl_pats:" + tname)), null);
    const ent = [key, pats, cns, abinds, targets];
    const pend = [tname, key, targets, tpset, cns, abinds, trec];
    const sm1 = mapPut(mapPut(mapPut(mapPut(sm0, xaeImplKey(tname, key), tbl2), stringToSymbol(("__impl_pats:" + tname)), cons(ent, oldPs)), stringToSymbol(("__impl_at:" + tname + ":" + key)), abinds), sym("__xat_t15_pending"), cons(pend, al_map_get_or(sm0, sym("__xat_t15_pending"), null)));
    return [stringToSymbol((tname + ":" + key)), xaeGenvWithStructs(g2, sm1)];
  }
}

/** Runtime dispatch for multi-parameter trait methods whose trait parameters are determined by argument values. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeT15DispMp(trec: unknown, tr: string, m: string, argVals: unknown, smap: unknown, genv: unknown, d: bigint): unknown {
  const tps = xaeT15TrecTps(trec);
  const mrec = xaeTraitMethodRec(al_at(trec, 2n), m);
  const ps = ((mrec === null) ? null : al_at(mrec, 1n));
  const vmap = xaeT15RtBindArgs(ps, argVals, tps, smap, new Map());
  const entries = al_map_get_or(smap, stringToSymbol(("__impl_pats:" + tr)), null);
  const hit = xaeT15RtFindImpl(entries, tps, vmap, smap);
  if ((hit === null)) {
    return xaeRaise(("Type error: types " + xaeT15RtTupleStr(tps, vmap, smap, null) + " do not implement trait " + tr));
  } else {
    const key = al_at(hit, 0n);
    const fn = (xaeGenvBindings(genv).get(xaeImplFnSym(tr, key, m)) ?? null);
    if ((!al_truthy(functionp(fn)))) {
      return xaeRaise(("Type error: impl of trait " + tr + " for " + key + " defines no method " + m));
    } else {
      return xaeApplyTailD(fn, argVals, genv, d);
    }
  }
}

/** Maps each trait type parameter that directly types a parameter to its runtime argument value. */
// local
function xaeT15RtBindArgs(ps: unknown, args: unknown, tps: unknown, smap: unknown, acc: unknown): unknown {
  if (((!pairp(ps)) || (!pairp(args)))) {
    return acc;
  } else {
    const pty = head(tail(head(ps)));
    const v = head(args);
    if ((symbolp(pty) &&
      (!(pty === null)) &&
      al_truthy(xaeEffMemberP(stringDowncase(al_str(pty)), tps)))) {
      return xaeT15RtBindArgs(tail(ps), tail(args), tps, smap, mapPut(acc, stringDowncase(al_str(pty)), v));
    } else {
      return xaeT15RtBindArgs(tail(ps), tail(args), tps, smap, acc);
    }
  }
}

/** Formats runtime argument type names for a multi-parameter missing-impl diagnostic. */
// local
function xaeT15RtTupleStr(tps: unknown, vmap: unknown, smap: unknown, acc: unknown): string {
  if ((!pairp(tps))) {
    return ("(" + stringJoin(reverse(acc), " ") + ")");
  } else {
    const tp = head(tps);
    return xaeT15RtTupleStr(tail(tps), vmap, smap, cons((vmap.has(tp) ? xaeTraitValTyname((vmap.get(tp) ?? null), smap) : "?"), acc));
  }
}

/**
 * Scores how specifically runtime value `v` matches pattern position `pat` (-1 = no match, higher = more specific:
 * exact concrete 4 > proper list/vec/pvec/struct 3 > pair 2 > nullable `?` 1 > blanket var 0).
 */
// local
function xaeT15RtPosScore(pat: unknown, v: unknown, smap: unknown): bigint {
  const k = al_at(pat, 0n);
  if (al_eq(k, sym("var"))) {
    return 0n;
  } else if (al_eq(k, sym("conc"))) {
    if (al_equal(xaeTraitValTyname(v, smap), al_at(pat, 1n))) {
      return 4n;
    } else {
      return -1n;
    }
  } else if (al_eq(k, sym("ctor"))) {
    const c = al_at(pat, 1n);
    if (al_equal(c, "list")) {
      if (((v === null) || (pairp(v) && al_truthy(xaeProperListP(v))))) {
        return 3n;
      } else {
        return -1n;
      }
    } else if (al_equal(c, "pair")) {
      if (pairp(v)) {
        return 2n;
      } else {
        return -1n;
      }
    } else if (al_equal(c, "vec")) {
      if (al_truthy(xaeVecp(v))) {
        return 3n;
      } else {
        return -1n;
      }
    } else if (al_equal(c, "pvec")) {
      if ((al_truthy(xaePlainVecP(v)) && al_truthy(pvecp(v)))) {
        return 3n;
      } else {
        return -1n;
      }
    } else if (al_equal(c, "?")) {
      return 1n;
    } else {
      if (al_equal(xaeTraitValTyname(v, smap), c)) {
        return 3n;
      } else {
        return -1n;
      }
    }
  } else {
    return -1n;
  }
}

/** Sums per-position specificity scores for an impl entry, returning -1 if any position fails to match. */
// local
function xaeT15RtEntryScore(pats: unknown, tps: unknown, vmap: unknown, smap: unknown, acc: bigint): bigint {
  if (((!pairp(pats)) || (!pairp(tps)))) {
    return acc;
  } else if ((!vmap.has(head(tps)))) {
    return -1n;
  } else {
    const sc = xaeT15RtPosScore(head(pats), (vmap.get(head(tps)) ?? null), smap);
    if ((sc < 0n)) {
      return -1n;
    } else {
      return xaeT15RtEntryScore(tail(pats), tail(tps), vmap, smap, al_wrap((acc + sc)));
    }
  }
}

/** Finds the most-specific registered impl entry matching all bound argument positions of a multi-parameter call. */
// local
function xaeT15RtFindImpl(entries: unknown, tps: unknown, vmap: unknown, smap: unknown): unknown {
  return xaeT15RtFindBest(entries, tps, vmap, smap, null, -1n);
}

/** Tracks the highest-scoring matching impl entry across `entries`. */
// local
function xaeT15RtFindBest(entries: unknown, tps: unknown, vmap: unknown, smap: unknown, best: unknown, bestSc: bigint): unknown {
  if ((!pairp(entries))) {
    return best;
  } else {
    const sc = xaeT15RtEntryScore(al_at(head(entries), 1n), tps, vmap, smap, 0n);
    if ((sc > bestSc)) {
      return xaeT15RtFindBest(tail(entries), tps, vmap, smap, head(entries), sc);
    } else {
      return xaeT15RtFindBest(tail(entries), tps, vmap, smap, best, bestSc);
    }
  }
}

/** Validates `:where` constraints of a `def` header against declared traits and associated types in `smap`. */
export function xaeT15ValidateWhereCons(wcons: unknown, fname: string, tpset: unknown, smap: unknown): boolean {
  if ((!pairp(wcons))) {
    return true;
  } else {
    const c = head(wcons);
    if (al_eq(al_at(c, 0n), sym("trait"))) {
      const tr = al_at(c, 1n);
      const args = al_at(c, 2n);
      const trec = xaeLookupTrait(tr, smap);
      if ((trec === null)) {
        return xaeRaise(("Type error: unknown trait " + tr + " in :where of " + fname));
      } else if ((!(xaeProperListLenLoop(args, 0n) === xaeProperListLenLoop(xaeT15TrecTps(trec), 0n)))) {
        return xaeRaise(("Type error: trait " + tr + " expects " + al_str(xaeProperListLenLoop(xaeT15TrecTps(trec), 0n)) + " type arguments, got " + al_str(xaeProperListLenLoop(args, 0n))));
      } else {
        return xaeT15ValidateWhereCons(tail(wcons), fname, tpset, smap);
      }
    } else {
      const anm = al_at(c, 1n);
      const arec = xaeT15LookupAssoc(anm, smap);
      if ((arec === null)) {
        return xaeRaise(("Type error: unknown associated type " + anm + " in :where of " + fname));
      } else {
        return xaeT15ValidateWhereCons(tail(wcons), fname, tpset, smap);
      }
    }
  }
}

/** Rejects any constrained generic header variable that appears only in `:where` or inside projection arguments. */
export function xaeT15ChkDefHdrAndBody(fname: string, tps: unknown, cns: unknown, wcons: unknown, params: unknown, hasRet: unknown, rawret: unknown, body: unknown, smap: unknown): boolean {
  const ptys = xaeT15ParamTys(params, null);
  return xaeT15ChkHdrDetLoop(tps, fname, ptys, (al_truthy(hasRet) ? rawret : null), smap);
}

/** Checks each header type variable is determined by parameter types or return type outside projections. */
// local
function xaeT15ChkHdrDetLoop(tps: unknown, fname: string, ptys: unknown, rawret: unknown, smap: unknown): boolean {
  if ((!pairp(tps))) {
    return true;
  } else {
    const tp = head(tps);
    if ((al_truthy(xaeT15ListMentionsTpP(ptys, tp, smap)) ||
      ((!(rawret === null)) && al_truthy(xaeT15MentionsTpOutsideProjP(rawret, tp, smap))))) {
      return xaeT15ChkHdrDetLoop(tail(tps), fname, ptys, rawret, smap);
    } else {
      return xaeRaise(("Type error: type parameter " + tp + " of " + fname + " is not determined by its parameters or result (it appears only in :where or inside projections)"));
    }
  }
}

/** Fast-path gate: true only when the program contains Wave-T15 traits, `:where`, `:type`, or `record`/`!record`. */
// local
function xaeT15FormsNeedP(forms: unknown): boolean {
  if ((!pairp(forms))) {
    return null;
  } else if (al_truthy(xaeT15FormUsesP(head(forms)))) {
    return true;
  } else {
    return xaeT15FormsNeedP(tail(forms));
  }
}

/** Bounded recursive scan for any Wave-T15 construct in one top-level form. */
// local
function xaeT15FormUsesP(x: unknown): boolean {
  if (symbolp(x)) {
    const low = stringDowncase(al_str(x));
    return (
      al_equal(low, "record") ||
      (al_equal(low, "!record") || (al_equal(low, ":where") || al_equal(low, ":type")))
    );
  } else if (pairp(x)) {
    const h = ((symbolp(head(x)) && (!(head(x) === null))) ? stringDowncase(al_str(head(x))) : "");
    if ((al_equal(h, "trait") &&
      pairp(tail(x)) &&
      pairp(head(tail(x))) &&
      (xaeProperListLenLoop(head(tail(x)), 0n) >= 3n))) {
      return true;
    } else if ((al_equal(h, "quote") || al_equal(h, "quasiquote"))) {
      return null;
    } else {
      return al_or(xaeT15FormUsesP(head(x)), () => xaeT15FormUsesP(tail(x)));
    }
  } else {
    return null;
  }
}

/**
 * Runs the Wave-T15 static record audit and return-only trait call resolution / stamping pass.
 * Programs using no Wave-T15 features bypass this pass immediately with zero overhead.
 */
export function xaeT15StaticAndRewrite(forms: unknown, smap: unknown): unknown {
  if ((!al_truthy(xaeT15FormsNeedP(forms)))) {
    return forms;
  } else {
    const ctx = xaeT15CollectProgCtx(forms, smap);
    const _ra = xaeT15RecAuditForms(forms, ctx);
    const rw = xaeT15StampForms(forms, ctx, null);
    return rw;
  }
}

/** Indexes traits, impls, associated-type bindings, and function signatures for the Wave-T15 static pass. */
// local
function xaeT15CollectProgCtx(forms: unknown, smap: unknown): unknown {
  return xaeT15CollectLoop(forms, smap, new Map(), new Map(), new Map(), new Map());
}

/** Spine walk collecting top-level traits, impls, and typed function signatures into `#(smap traits impls methods fsigs)`. */
// local
function xaeT15CollectLoop(forms: unknown, smap: unknown, traits: unknown, impls: unknown, methods: unknown, fsigs: unknown): unknown {
  if ((!pairp(forms))) {
    return [smap, traits, impls, methods, fsigs];
  } else {
    const f = head(forms);
    const h = ((pairp(f) && symbolp(head(f)) && (!(head(f) === null))) ? stringDowncase(al_str(head(f))) : "");
    if ((al_equal(h, "trait") && pairp(tail(f)) && pairp(head(tail(f))) && symbolp(head(head(tail(f)))))) {
      const tnm = stringDowncase(al_str(head(head(tail(f)))));
      const tps = xaeT18bStripEffSyms(tail(head(tail(f))));
      const body = tail(tail(f));
      const hasSup = (pairp(body) ? (al_truthy(xaeSuperKwP(head(body))) ? pairp(tail(body)) : null) : null);
      const supEs = (al_truthy(hasSup) ? xaeSuperSpecEntries(head(tail(body))) : null);
      const items = (al_truthy(hasSup) ? tail(tail(body)) : body);
      const amap = xaeT15ScanTraitAssocs(items, new Map());
      const ms = xaeT15ScanTraitMs(items, tnm, tps, amap, null);
      const dflts = xaeT15ScanTraitDflts(items, null);
      const mm2 = xaeT15RegMethodSigs(ms, tnm, methods);
      return xaeT15CollectLoop(tail(forms), smap, mapPut(traits, tnm, [tnm, tps, ms, supEs, dflts]), impls, mm2, fsigs);
    } else if ((al_equal(h, "impl") && pairp(tail(f)))) {
      const ni = xaeT15ScanImplRec(xaeT15rChkRecTargets(tail(f), smap), smap, impls);
      return xaeT15CollectLoop(tail(forms), smap, traits, ni, methods, fsigs);
    } else if (((al_equal(h, "struct") || al_equal(h, "defstruct")) && pairp(tail(f)))) {
      return xaeT15CollectLoop(tail(forms), xaeT15rRegStruct(f, xaeT18bRegStructCtor(f, smap)), traits, impls, methods, fsigs);
    } else if ((al_equal(h, "data") && pairp(tail(f)))) {
      return xaeT15CollectLoop(tail(forms), xaeT15RegDataForm(f, smap), traits, impls, methods, fsigs);
    } else if ((al_truthy(xaeImplDefHeadP((pairp(f) ? head(f) : null))) &&
      pairp(tail(f)) &&
      pairp(tail(tail(f))))) {
      const hinfo = xaeParseFnHdr(head(tail(f)));
      const fnm = stringDowncase(al_str(al_at(hinfo, 0n)));
      const ptys = xaeT15ParamTys(nth(2n, f), null);
      const after = tail(tail(tail(f)));
      const rty = (al_truthy(xaeReturnArrowP(after)) ? head(tail(after)) : null);
      return xaeT15CollectLoop(tail(forms), smap, traits, impls, methods, mapPut(fsigs, fnm, [fnm, al_at(hinfo, 1n), ptys, rty, al_vec_get_or(hinfo, 6n, null), f, al_at(hinfo, 5n)]));
    } else {
      return xaeT15CollectLoop(tail(forms), smap, traits, impls, methods, fsigs);
    }
  }
}

/** Collects lowercase associated-type names declared by `(:type Name ...)` in a raw trait body. */
// local
function xaeT15ScanTraitAssocs(items: unknown, acc: unknown): unknown {
  if ((!pairp(items))) {
    return acc;
  } else {
    const it = head(items);
    return xaeT15ScanTraitAssocs(tail(items), (
      (al_truthy(xaeT15AssocFormP(it)) &&
        pairp(tail(it)) &&
        symbolp(head(tail(it))) &&
        (!(head(tail(it)) === null)))
        ? mapPut(acc, stringDowncase(al_str(head(tail(it)))), true)
        : acc
    ));
  }
}

/** Lowercases a list of symbols into strings. */
// local
function xaeT15SymsLow(xs: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return reverse(acc);
  } else {
    return xaeT15SymsLow(tail(xs), (
      (symbolp(head(xs)) && (!(head(xs) === null)))
        ? cons(stringDowncase(al_str(head(xs))), acc)
        : acc
    ));
  }
}

/** Extracts lightweight `#(mname ptys ret)` method descriptors from raw trait body items, expanding bare assocs. */
// local
function xaeT15ScanTraitMs(items: unknown, tnm: string, tps: unknown, amap: unknown, acc: unknown): unknown {
  if ((!pairp(items))) {
    return reverse(acc);
  } else {
    const it = head(items);
    if (al_truthy(xaeT15AssocFormP(it))) {
      return xaeT15ScanTraitMs(tail(items), tnm, tps, amap, acc);
    } else if ((pairp(it) && al_truthy(xaeImplDefHeadP(head(it))) && pairp(tail(it)) && pairp(tail(tail(it))))) {
      const mlow = stringDowncase(al_str(head(tail(it))));
      const ptys = xaeT15ExpandBareAssocList(xaeT15ParamTys(nth(2n, it), null), amap, tps, null);
      const after = tail(tail(tail(it)));
      const rty = (al_truthy(xaeReturnArrowP(after)) ? xaeT15ExpandBareAssoc(head(tail(after)), amap, tps) : null);
      return xaeT15ScanTraitMs(tail(items), tnm, tps, amap, cons([mlow, ptys, rty], acc));
    } else if ((pairp(it) && symbolp(head(it)) && (!(head(it) === null)) && pairp(tail(it)))) {
      const mlow = stringDowncase(al_str(head(it)));
      const ptys = xaeT15ExpandBareAssocList(xaeT15ParamTys(head(tail(it)), null), amap, tps, null);
      const after = tail(tail(it));
      const rty = (al_truthy(xaeReturnArrowP(after)) ? xaeT15ExpandBareAssoc(head(tail(after)), amap, tps) : null);
      return xaeT15ScanTraitMs(tail(items), tnm, tps, amap, cons([mlow, ptys, rty], acc));
    } else {
      return xaeT15ScanTraitMs(tail(items), tnm, tps, amap, acc);
    }
  }
}

/** Collects raw default `(def ...)` method forms from a trait's body items for impl-time stamping. */
// local
function xaeT15ScanTraitDflts(items: unknown, acc: unknown): unknown {
  if ((!pairp(items))) {
    return reverse(acc);
  } else {
    const it = head(items);
    return xaeT15ScanTraitDflts(tail(items), ((pairp(it) && al_truthy(xaeImplDefHeadP(head(it)))) ? cons(it, acc) : acc));
  }
}

/** Registers each method descriptor under its lowercase method name in `methods`. */
// local
function xaeT15RegMethodSigs(ms: unknown, tnm: string, methods: unknown): unknown {
  if ((!pairp(ms))) {
    return methods;
  } else {
    const m = head(ms);
    return xaeT15RegMethodSigs(tail(ms), tnm, mapPut(methods, al_at(m, 0n), [tnm, al_at(m, 0n), al_at(m, 1n), al_at(m, 2n)]));
  }
}

/** Indexes one raw `(impl ...)` form into `impls` under its lowercase trait name, recording its exact impl tyvar set. */
// local
function xaeT15ScanImplRec(args: unknown, smap: unknown, impls: unknown): unknown {
  const isp = xaeT15ImplParFormP(args);
  const hdr = (al_truthy(isp) ? head(tail(args)) : head(args));
  const items = (al_truthy(isp) ? tail(tail(args)) : tail(args));
  const itpset = (al_truthy(isp) ? xaeModCsTpSet(head(args), new Map()) : new Map());
  if ((!(pairp(hdr) && symbolp(head(hdr)) && (!(head(hdr) === null))))) {
    return impls;
  } else {
    const tnm = stringDowncase(al_str(head(hdr)));
    const targs = xaeT18bStripEffArgs(tail(hdr));
    const abinds = xaeT15ScanAssocBinds(items, new Map());
    const key = xaeT15RawImplKey(targs, itpset, null);
    const old = al_map_get_or(impls, tnm, null);
    return mapPut(impls, tnm, cons([key, targs, isp, abinds, itpset], old));
  }
}

/** Computes the canonical key string for a scanned impl target tuple (matching `xae-t15-eval-impl` exactly). */
// local
function xaeT15RawImplKey(targs: unknown, itpset: unknown, acc: unknown): string {
  if (((acc === null) &&
    pairp(targs) &&
    (tail(targs) === null) &&
    pairp(head(targs)) &&
    symbolp(head(head(targs))))) {
    return stringDowncase(al_str(head(head(targs))));
  } else if ((!pairp(targs))) {
    return xaeT15TupleKey(reverse(acc));
  } else {
    const a = head(targs);
    return xaeT15RawImplKey(tail(targs), itpset, cons(
      ((pairp(a) && symbolp(head(a))) ? ("(" + stringDowncase(al_str(head(a))) + ")") : ((symbolp(a) && (!(a === null))) ? (() => {
        const low = stringDowncase(al_str(a));
        if (itpset.has(low)) {
          return "_";
        } else {
          return low;
        }
      })() : "_")),
      acc
    ));
  }
}

/** Extracts `(:type Name T)` bindings from raw impl items into a lowercase map. */
// local
function xaeT15ScanAssocBinds(items: unknown, acc: unknown): unknown {
  if ((!pairp(items))) {
    return acc;
  } else {
    const it = head(items);
    if ((al_truthy(xaeT15AssocFormP(it)) &&
      (xaeProperListLenLoop(it, 0n) === 3n) &&
      symbolp(head(tail(it))))) {
      return xaeT15ScanAssocBinds(tail(items), mapPut(acc, stringDowncase(al_str(head(tail(it)))), nth(2n, it)));
    } else {
      return xaeT15ScanAssocBinds(tail(items), acc);
    }
  }
}

/** Audits top-level forms for Feature B structural record typing rules (R-list and Section 4.8 diagnostics). */
// local
function xaeT15RecAuditForms(forms: unknown, ctx: unknown): boolean {
  if ((!pairp(forms))) {
    return true;
  } else {
    xaeT15RecAuditTop(head(forms), ctx);
    return xaeT15RecAuditForms(tail(forms), ctx);
  }
}

/** Audits one top-level form under an empty local type environment. */
// local
function xaeT15RecAuditTop(f: unknown, ctx: unknown): boolean {
  if ((!(pairp(f) && symbolp(head(f)) && (!(head(f) === null))))) {
    xaeT15RecExprTy(f, new Map(), null, ctx);
    return true;
  } else {
    const h = stringDowncase(al_str(head(f)));
    if ((al_equal(h, "type") ||
      al_equal(h, "struct") ||
      al_equal(h, "defstruct") ||
      al_equal(h, "data") ||
      al_equal(h, "trait"))) {
      return true;
    } else if (al_equal(h, "impl")) {
      const isp = xaeT15ImplParFormP(tail(f));
      const items = (al_truthy(isp) ? tail(tail(tail(f))) : tail(tail(f)));
      return xaeT15RecAuditImplItems(items, xaeT15rCtxIvs(ctx, (al_truthy(isp) ? head(tail(f)) : null)));
    } else if (al_truthy(xaeImplDefHeadP(head(f)))) {
      return xaeT15RecAuditDef(f, ctx);
    } else {
      xaeT15RecExprTy(f, new Map(), null, ctx);
      return true;
    }
  }
}

/** Audits method bodies inside an `impl` form. */
// local
function xaeT15RecAuditImplItems(items: unknown, ctx: unknown): boolean {
  if ((!pairp(items))) {
    return true;
  } else {
    if ((pairp(head(items)) && al_truthy(xaeImplDefHeadP(head(head(items)))))) {
      xaeT15RecAuditDef(head(items), ctx);
    } else {
      true;
    }
    return xaeT15RecAuditImplItems(tail(items), ctx);
  }
}

/**
 * Converts a surface type expression into a lightweight static record/map/scalar descriptor.
 * Records become `#(rec closed fields-map rowvar rigidp)`; maps become `#(map k v)`; unknown/any is `'any`.
 */
// local
function xaeT15StaticTy(texpr: unknown, smap: unknown, tpset: unknown): unknown {
  if ((texpr === null)) {
    return sym("any");
  } else {
    const et = xaeExpandType(texpr, smap, tpset, new Map(), new Map());
    if (al_truthy(xaeT15RecordFormP(et))) {
      const r = xaeT15ParseRecord(et);
      const fmap = xaeT15FieldsToMap(al_at(r, 1n), smap, tpset, new Map());
      return [sym("rec"), al_at(r, 0n), fmap, al_at(r, 2n), true];
    } else if ((pairp(et) && symbolp(head(et)) && (!(head(et) === null)))) {
      const hs = xaeUnbangTypeStr(head(et));
      if (al_truthy(xaeT12RefineP(et, smap, tpset))) {
        return xaeT15StaticTy(head(et), smap, tpset);
      } else if ((al_equal(hs, "map") && (xaeProperListLenLoop(tail(et), 0n) === 2n))) {
        return [sym("map"), xaeT15StaticTy(head(tail(et)), smap, tpset), xaeT15StaticTy(nth(2n, et), smap, tpset)];
      } else if ((al_equal(hs, "list") || al_equal(hs, "vec") || al_equal(hs, "pvec"))) {
        return [sym("cont"), hs, (pairp(tail(et)) ? xaeT15StaticTy(head(tail(et)), smap, tpset) : sym("any"))];
      } else if (al_equal(hs, "?")) {
        return [sym("opt"), (pairp(tail(et)) ? xaeT15StaticTy(head(tail(et)), smap, tpset) : sym("any"))];
      } else if ((al_equal(hs, "fn") || al_equal(hs, "function"))) {
        return [
          sym("fn"),
          (al_bool((xaeProperListLenLoop(tail(et), 0n) === 3n)) && al_bool((!(nth(3n, et) === null))))
        ];
      } else {
        return sym("any");
      }
    } else if (symbolp(et)) {
      const s = stringDowncase(al_str(et));
      if (al_equal(s, "map")) {
        return sym("bare-map");
      } else if (al_equal(s, "any")) {
        return sym("any");
      } else if ((al_equal(s, "i64") ||
        al_equal(s, "int") ||
        al_equal(s, "f64") ||
        al_equal(s, "num") ||
        al_equal(s, "str") ||
        al_equal(s, "bool") ||
        al_equal(s, "sym"))) {
        return s;
      } else {
        return sym("any");
      }
    } else {
      return sym("any");
    }
  }
}

/** Builds a key -> `#(optp fty)` map from parsed record field records. */
// local
function xaeT15FieldsToMap(fields: unknown, smap: unknown, tpset: unknown, acc: unknown): unknown {
  if ((fields === null)) {
    return acc;
  } else {
    const f = head(fields);
    return xaeT15FieldsToMap(tail(fields), smap, tpset, mapPut(acc, al_at(f, 0n), [al_at(f, 1n), xaeT15StaticTy(al_at(f, 2n), smap, tpset)]));
  }
}

/** True when `st` is a static record type `#(rec ...)`. */
// local
function xaeT15RecTyP(st: unknown): boolean {
  return (vecp(st) && (al_bool((al_len(st) >= 5n)) && al_eq(al_at(st, 0n), sym("rec"))));
}

/** True when `st` (or any field of `st`) carries a definite function effect claim (`!pure`, `!io`, ...). */
// local
function xaeT15TyHasEffClaimP(st: unknown): boolean {
  if ((vecp(st) && al_eq(al_at(st, 0n), sym("fn")))) {
    return al_at(st, 1n);
  } else if (al_truthy(xaeT15RecTyP(st))) {
    return xaeT15RecFieldsHaveEffP(mapKeys(al_at(st, 2n)), al_at(st, 2n));
  } else {
    return null;
  }
}

/** Checks whether any field in a record's field map has an effect claim. */
// local
function xaeT15RecFieldsHaveEffP(ks: unknown, fmap: unknown): boolean {
  if ((ks === null)) {
    return null;
  } else if (al_truthy(xaeT15TyHasEffClaimP(al_at((fmap.get(head(ks)) ?? null), 1n)))) {
    return true;
  } else {
    return xaeT15RecFieldsHaveEffP(tail(ks), fmap);
  }
}

/** True when `st` is a container `(list ...)` / `(vec ...)` / `(pvec ...)` / `(map K V)` containing a record type. */
// local
function xaeT15NestedRecContP(st: unknown): boolean {
  if ((vecp(st) && al_eq(al_at(st, 0n), sym("cont")))) {
    return al_or(xaeT15RecTyP(al_at(st, 2n)), () => xaeT15NestedRecContP(al_at(st, 2n)));
  } else if ((vecp(st) && al_eq(al_at(st, 0n), sym("map")))) {
    return al_or(xaeT15RecTyP(al_at(st, 2n)), () => xaeT15NestedRecContP(al_at(st, 2n)));
  } else {
    return null;
  }
}

/** Formats declared keys of a record field map as `:a, :b, :c`. */
// local
function xaeT15DeclaredKeysStr(fmap: unknown): string {
  return stringJoin(mapKeys(fmap), ", ");
}

/** Checks whether static type `act` flows into expected type `exp` (`ctx-kind` is `'let`, `'setq`, or `'boundary`). */
// local
function xaeT15ChkFlow(act: unknown, exp: unknown, ctxKind: string): boolean {
  if (((exp === null) || al_eq(exp, sym("any")))) {
    return true;
  } else if (al_truthy(xaeT15NestedRecContP(exp))) {
    if ((al_eq(act, sym("any")) || al_eq(act, sym("bare-map")))) {
      return xaeRaise("Type error: cannot cast an untyped value into a container holding a record");
    } else {
      return true;
    }
  } else if (al_truthy(xaeT15RecTyP(exp))) {
    if (al_truthy(xaeT15RecTyP(act))) {
      return xaeT15ChkRecSub(act, exp);
    } else if ((vecp(act) && al_eq(al_at(act, 0n), sym("map")))) {
      return xaeRaise("Type error: (map ...) does not prove the keys of (record ...)");
    } else if ((al_eq(act, sym("any")) || al_eq(act, sym("bare-map")))) {
      if ((al_eq(ctxKind, sym("let")) || al_eq(ctxKind, sym("setq")) || al_eq(ctxKind, sym("bind")))) {
        return xaeRaise(("Type error: cannot cast an untyped value into (record ...) at a " + xaeT15rBinderWord(ctxKind) + "; pass it through a typed function parameter"));
      } else if ((!(al_at(exp, 3n) === null))) {
        return xaeRaise("Type error: cannot cast an untyped value into a record with a named row variable");
      } else if (al_truthy(xaeT15TyHasEffClaimP(exp))) {
        return xaeRaise("Type error: cannot cast an untyped value into (record ...), whose fields make an effect claim");
      } else {
        return true;
      }
    } else {
      return xaeRaise("Type error: expected (record ...)");
    }
  } else if ((stringp(act) && stringp(exp))) {
    if ((al_equal(act, exp) ||
      (al_equal(act, "i64") && (al_equal(exp, "int") || al_equal(exp, "num"))) ||
      (al_equal(act, "int") && al_equal(exp, "num")) ||
      (al_equal(act, "f64") && al_equal(exp, "num")))) {
      return true;
    } else {
      return xaeRaise(("Type error: expected " + exp + ", got " + act));
    }
  } else {
    return true;
  }
}

/**
 * Checks record subtyping `act <: exp` per Section 4.3 (closed/open, required/optional, field covariance), raising
 * the first failure in the compiler's order (`xa-gtrec-why-rr`): optional-for-required, missing or open-ambiguous keys,
 * extra keys of a closed expectation, an open actual into a closed expectation, then field types.
 */
// local
function xaeT15ChkRecSub(act: unknown, exp: unknown): boolean {
  const aCl = al_at(act, 1n);
  const aFm = al_at(act, 2n);
  const eCl = al_at(exp, 1n);
  const eFm = al_at(exp, 2n);
  xaeT15rChkOptreq(mapKeys(eFm), aFm, eFm);
  xaeT15rChkMissing(mapKeys(eFm), aCl, aFm, eFm);
  if (al_truthy(eCl)) {
    xaeT15ChkRecNoExtra(mapKeys(aFm), eFm);
  } else {
    true;
  }
  if ((al_truthy(eCl) && (!al_truthy(aCl)))) {
    xaeRaise("Type error: open record does not fit a closed record");
  } else {
    true;
  }
  return xaeT15ChkRecExpKeys(mapKeys(eFm), aCl, aFm, eFm);
}

/** Checks every expected key against actual record `a-fm` (requiredness, optional absent-on-open, field types). */
// local
function xaeT15ChkRecExpKeys(ks: unknown, aCl: unknown, aFm: unknown, eFm: unknown): boolean {
  if ((ks === null)) {
    return true;
  } else {
    const k = head(ks);
    const ef = (eFm.get(k) ?? null);
    const eOpt = al_at(ef, 0n);
    const eTy = al_at(ef, 1n);
    const af = (aFm.get(k) ?? null);
    if ((af === null)) {
      if ((!al_truthy(eOpt))) {
        return xaeRaise(("Type error: record is missing required key " + k));
      } else if ((!al_truthy(aCl))) {
        return xaeRaise(("Type error: open record may hold key " + k + " at another type"));
      } else {
        return xaeT15ChkRecExpKeys(tail(ks), aCl, aFm, eFm);
      }
    } else if ((al_truthy(al_at(af, 0n)) && (!al_truthy(eOpt)))) {
      return xaeRaise(("Type error: optional record key " + k + " cannot satisfy required key " + k));
    } else {
      {
        const aty = al_at(af, 1n);
        if ((stringp(aty) &&
          stringp(eTy) &&
          (!(al_equal(aty, eTy) ||
            (al_equal(aty, "i64") && (al_equal(eTy, "int") || al_equal(eTy, "num"))) ||
            (al_equal(aty, "int") && al_equal(eTy, "num")) ||
            (al_equal(aty, "f64") && al_equal(eTy, "num")))))) {
          xaeRaise(("Type error: record key " + k + " expects " + eTy + ", got " + aty));
        } else {
          xaeT15ChkFlow(aty, eTy, sym("boundary"));
        }
      }
      return xaeT15ChkRecExpKeys(tail(ks), aCl, aFm, eFm);
    }
  }
}

/** Rejects any extra key present in `a-fm` that is not declared in closed expected record `e-fm`. */
// local
function xaeT15ChkRecNoExtra(ks: unknown, eFm: unknown): boolean {
  if ((ks === null)) {
    return true;
  } else if ((!eFm.has(head(ks)))) {
    return xaeRaise(("Type error: closed record does not accept key " + head(ks)));
  } else {
    return xaeT15ChkRecNoExtra(tail(ks), eFm);
  }
}

/** Extracts a lowercase keyword string from a quoted literal key `':kw`, or nil if not a literal keyword. */
// local
function xaeT15LitKw(e: unknown): unknown {
  if ((pairp(e) &&
    symbolp(head(e)) &&
    al_equal(stringDowncase(al_str(head(e))), "quote") &&
    pairp(tail(e)) &&
    (tail(tail(e)) === null) &&
    symbolp(head(tail(e))) &&
    (!(head(tail(e)) === null)))) {
    const ks = stringDowncase(al_str(head(tail(e))));
    if (al_truthy(xaeT15KwSymP(ks))) {
      return ks;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Infers a closed literal-mode record type for `(map ':k1 v1 ... ':kn vn)` when all keys are distinct quoted keywords. */
// local
function xaeT15InferMapLit(args: unknown, env: unknown, want: unknown, ctx: unknown): unknown {
  if ((!pairp(args))) {
    return sym("bare-map");
  } else {
    return xaeT15InferMapLitLoop(args, env, (al_truthy(xaeT15RecTyP(want)) ? al_at(want, 2n) : null), ctx, new Map());
  }
}

/** Walks key/value pairs of a `map` literal, building a literal-mode record field map or falling back to `'bare-map`. */
// local
function xaeT15InferMapLitLoop(args: unknown, env: unknown, wfmap: unknown, ctx: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return [sym("rec"), true, acc, null, null];
  } else if ((!pairp(tail(args)))) {
    return sym("bare-map");
  } else {
    const k = xaeT15LitKw(head(args));
    if (((k === null) || acc.has(k))) {
      return sym("bare-map");
    } else {
      const fwant = (((!(wfmap === null)) && wfmap.has(k)) ? al_at((wfmap.get(k) ?? null), 1n) : null);
      const vty = xaeT15RecExprTy(head(tail(args)), env, fwant, ctx);
      return xaeT15InferMapLitLoop(tail(tail(args)), env, wfmap, ctx, mapPut(acc, k, [null, vty]));
    }
  }
}

/** Audits one `def` form's body with its declared parameter types and expected return type. */
// local
function xaeT15RecAuditDef(f: unknown, ctx: unknown): boolean {
  const smap = al_at(ctx, 0n);
  const hinfo = xaeParseFnHdr(head(tail(f)));
  const tpset = xaeT15rDefTpset(al_at(hinfo, 2n), ctx);
  const ps = nth(2n, f);
  const env0 = xaeT15BindRecParams(ps, smap, tpset, new Map());
  const after = tail(tail(tail(f)));
  const hasRet = xaeReturnArrowP(after);
  const want = (al_truthy(hasRet) ? xaeT15StaticTy(head(tail(after)), smap, tpset) : null);
  const after1 = (al_truthy(hasRet) ? tail(tail(after)) : after);
  const rem = (
    (pairp(after1) && pairp(tail(after1)) && al_truthy(xaeTraitCapFormP(head(after1))))
      ? tail(after1)
      : after1
  );
  const cinfo = xaeSplitContractsLoop(rem, null, null, null);
  const body = al_at(cinfo, 3n);
  {
    const bty = xaeT15RecSeqTy(body, env0, want, ctx);
    if ((al_truthy(xaeT15RecTyP(want)) && al_truthy(xaeT15RecTyP(bty)))) {
      xaeT15ChkFlow(bty, want, sym("boundary"));
    } else {
      xaeT15rChkRigidRet(want, body, env0, tpset, ctx);
    }
  }
  return true;
}

/** Records `vn -> rty` (or deletes `vn` when `rty` is nil) in the shadow-safe raw-type map stored inside `env`. */
// local
function xaeT15EnvPutRaw(env: unknown, vn: string, rty: unknown): unknown {
  const re = al_map_get_or(env, sym("__raw_env"), new Map());
  return mapPut(env, sym("__raw_env"), ((rty === null) ? mapDel(re, vn) : mapPut(re, vn, rty)));
}

/** Binds parameter static types and declared raw surface types from `((x T) ...)` into `env`. */
// local
function xaeT15BindRecParams(ps: unknown, smap: unknown, tpset: unknown, env: unknown): unknown {
  if ((!pairp(ps))) {
    return env;
  } else {
    const p = head(ps);
    if ((pairp(p) && symbolp(head(p)) && (!(head(p) === null)) && pairp(tail(p)))) {
      const vn = stringDowncase(al_str(head(p)));
      return xaeT15BindRecParams(tail(ps), smap, tpset, xaeT15EnvPutRaw(mapPut(env, vn, xaeT15StaticTy(head(tail(p)), smap, tpset)), vn, head(tail(p))));
    } else {
      return xaeT15BindRecParams(tail(ps), smap, tpset, (
        (symbolp(p) && (!(p === null)))
          ? (() => {
            const vn = stringDowncase(al_str(p));
            return xaeT15EnvPutRaw(mapPut(env, vn, sym("any")), vn, null);
          })()
          : env
      ));
    }
  }
}

/** Audits a sequence of expressions, threading expected type `want` only to the final expression. */
// local
function xaeT15RecSeqTy(es: unknown, env: unknown, want: unknown, ctx: unknown): unknown {
  if ((!pairp(es))) {
    return sym("any");
  } else if ((tail(es) === null)) {
    return xaeT15RecExprTy(head(es), env, want, ctx);
  } else {
    xaeT15RecExprTy(head(es), env, null, ctx);
    return xaeT15RecSeqTy(tail(es), env, want, ctx);
  }
}

/** Detects `(has r ':k)` / `(map-has r ':k)` on a local record binder `r`, returning `(r-name . key-str)` or nil. */
// local
function xaeT15HasCondPair(c: unknown, env: unknown): unknown {
  if ((pairp(c) &&
    (xaeProperListLenLoop(c, 0n) === 3n) &&
    symbolp(head(c)) &&
    al_truthy((() => {
      const h = stringDowncase(al_str(head(c)));
      return (al_equal(h, "has") || al_equal(h, "map-has"));
    })()) &&
    symbolp(head(tail(c))) &&
    (!(head(tail(c)) === null)))) {
    const rn = stringDowncase(al_str(head(tail(c))));
    const rt = al_map_get_or(env, rn, sym("any"));
    const ks = xaeT15LitKw(nth(2n, c));
    if ((al_truthy(xaeT15RecTyP(rt)) && (!(ks === null)) && (al_at(rt, 2n)).has(ks))) {
      return cons(rn, ks);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Narrows optional key `ks` on local record binder `rn` to required inside the true branch of `(if (has r ':k) ...)`. */
// local
function xaeT15NarrowHasEnv(pair: unknown, env: unknown): unknown {
  if ((pair === null)) {
    return env;
  } else {
    const rn = head(pair);
    const ks = tail(pair);
    const rt = (env.get(rn) ?? null);
    const fmap = al_at(rt, 2n);
    const fld = (fmap.get(ks) ?? null);
    return mapPut(env, rn, [sym("rec"), al_at(rt, 1n), mapPut(fmap, ks, [null, al_at(fld, 1n)]), al_at(rt, 3n), al_at(rt, 4n)]);
  }
}

/** Audits one expression for structural record rules, returning its lightweight static type. */
// local
function xaeT15RecExprTy(e: unknown, env: unknown, want: unknown, ctx: unknown): unknown {
  if ((e === null)) {
    return "bool";
  } else if (al_eq(e, true)) {
    return "bool";
  } else if (stringp(e)) {
    return "str";
  } else if (f64p(e)) {
    return "f64";
  } else if (numberp(e)) {
    if (al_truthy(xaeFix61p(e))) {
      return "i64";
    } else {
      return "int";
    }
  } else if (symbolp(e)) {
    return al_map_get_or(env, stringDowncase(al_str(e)), sym("any"));
  } else if ((!(pairp(e) && al_truthy(xaeProperListP(e)) && symbolp(head(e)) && (!(head(e) === null))))) {
    return sym("any");
  } else {
    const h = stringDowncase(al_str(head(e)));
    const args = tail(e);
    if (al_equal(h, "quote")) {
      return "sym";
    } else if (al_equal(h, "pack-dyn")) {
      if ((pairp(args) && pairp(tail(args)))) {
        xaeT15RecExprTy(head(tail(args)), env, null, ctx);
      } else {
        sym("any");
      }
      return sym("any");
    } else if ((al_equal(h, "quasiquote") || al_equal(h, "__xa_vec_lit"))) {
      return sym("any");
    } else if (al_equal(h, "map")) {
      const lt = xaeT15InferMapLit(args, env, want, ctx);
      if ((al_truthy(xaeT15RecTyP(want)) && al_truthy(xaeT15RecTyP(lt)))) {
        xaeT15ChkFlow(lt, want, sym("boundary"));
        return lt;
      } else {
        return lt;
      }
    } else if ((al_equal(h, "let") || al_equal(h, "let*") || al_equal(h, "par-let"))) {
      if (pairp(args)) {
        const env2 = xaeT15RecLetBnds(head(args), env, env, al_equal(h, "let*"), ctx);
        return xaeT15RecSeqTy(tail(args), env2, want, ctx);
      } else {
        return sym("any");
      }
    } else if ((al_equal(h, "bind") || al_equal(h, "mv-let"))) {
      if ((pairp(args) && pairp(tail(args)))) {
        const vs = head(args);
        const prod = head(tail(args));
        const ptys = xaeT15RecMvProdTys(prod, env, ctx);
        const env2 = xaeT15RecBindVars(vs, ptys, env, ctx);
        return xaeT15RecSeqTy(tail(tail(args)), env2, want, ctx);
      } else {
        return sym("any");
      }
    } else if (al_equal(h, "setq")) {
      if ((xaeProperListLenLoop(args, 0n) === 2n)) {
        const vn = (symbolp(head(args)) ? stringDowncase(al_str(head(args))) : "");
        const vt = al_map_get_or(env, vn, sym("any"));
        const rt = xaeT15RecExprTy(head(tail(args)), env, vt, ctx);
        if (al_truthy(xaeT15RecTyP(vt))) {
          xaeT15ChkFlow(rt, vt, sym("setq"));
        } else {
          true;
        }
        return rt;
      } else {
        return sym("any");
      }
    } else if (al_equal(h, "if")) {
      if ((xaeProperListLenLoop(args, 0n) >= 2n)) {
        const _c = xaeT15RecExprTy(head(args), env, null, ctx);
        const hp = xaeT15HasCondPair(head(args), env);
        const tTy = xaeT15RecExprTy(head(tail(args)), xaeT15NarrowHasEnv(hp, env), want, ctx);
        const eTy = (pairp(tail(tail(args))) ? xaeT15RecExprTy(nth(2n, args), env, want, ctx) : "bool");
        if (al_equal(tTy, eTy)) {
          return tTy;
        } else {
          return sym("any");
        }
      } else {
        return sym("any");
      }
    } else if (al_equal(h, "progn")) {
      return xaeT15RecSeqTy(args, env, want, ctx);
    } else if ((al_equal(h, "get") || al_equal(h, "map-get"))) {
      return xaeT15RecOpGet(args, env, ctx);
    } else if ((al_equal(h, "get-or") || al_equal(h, "map-get-or"))) {
      return xaeT15RecOpGetOr(args, env, ctx);
    } else if ((al_equal(h, "put") || al_equal(h, "map-put"))) {
      return xaeT15RecOpPut(args, env, ctx);
    } else if ((al_equal(h, "del") || al_equal(h, "map-del"))) {
      return xaeT15RecOpDel(args, env, ctx);
    } else if (al_equal(h, "map-merge")) {
      return xaeT15RecOpMerge(args, env, ctx);
    } else if ((al_equal(h, "has") || al_equal(h, "map-has"))) {
      xaeT15RecWalkArgs(args, env, ctx);
      return "bool";
    } else if ((al_equal(h, "len") || al_equal(h, "map-len"))) {
      xaeT15RecWalkArgs(args, env, ctx);
      return "i64";
    } else if (((al_equal(h, "list") || al_equal(h, "vec") || al_equal(h, "pvec")) &&
      vecp(want) &&
      al_eq(al_at(want, 0n), sym("cont")) &&
      al_equal(al_at(want, 1n), h) &&
      al_truthy(xaeT15RecTyP(al_at(want, 2n))) &&
      al_truthy(xaeT15BuiltinHeadP(h, env, ctx)))) {
      return xaeT15RecContLit(args, env, want, ctx);
    } else if (al_truthy(xaeT15rStaticHookP(h, env, ctx))) {
      return xaeT15rStaticHook(h, args, env, ctx);
    } else {
      return xaeT15RecAuditCall(h, args, env, ctx);
    }
  }
}

/** True when a call head names the builtin itself: neither a local binding nor a user definition shadows it. */
// local
function xaeT15BuiltinHeadP(h: string, env: unknown, ctx: unknown): boolean {
  return (al_bool((!env.has(h))) && al_bool((!((al_at(ctx, 4n)).has(h)))));
}

/**
 * A `(list e ...)` / `(vec ...)` / `(pvec ...)` literal checked against an expected container of records: every
 * element must itself be a record that flows into the element type (as the compiler's bidirectional check reads
 * it), giving the expected container type; any untyped element leaves the literal untyped (`'any`), which the
 * caller's container flow check then rejects.
 */
// local
function xaeT15RecContLit(args: unknown, env: unknown, want: unknown, ctx: unknown): unknown {
  if ((!pairp(args))) {
    return want;
  } else {
    const aty = xaeT15RecExprTy(head(args), env, al_at(want, 2n), ctx);
    if (al_truthy(xaeT15RecTyP(aty))) {
      xaeT15ChkFlow(aty, al_at(want, 2n), sym("boundary"));
      return xaeT15RecContLit(tail(args), env, want, ctx);
    } else {
      xaeT15RecWalkArgs(tail(args), env, ctx);
      return sym("any");
    }
  }
}

/** Infers per-slot static types for a `bind`/`mv-let` producer (`(values e1 e2 ...)` or single expression). */
// local
function xaeT15RecMvProdTys(prod: unknown, env: unknown, ctx: unknown): unknown {
  if ((pairp(prod) && symbolp(head(prod)) && al_equal(stringDowncase(al_str(head(prod))), "values"))) {
    return xaeT15RecExprListTys(tail(prod), env, ctx, null);
  } else {
    return [xaeT15RecExprTy(prod, env, null, ctx)];
  }
}

/** Audits a list of expressions returning their static types in order. */
// local
function xaeT15RecExprListTys(es: unknown, env: unknown, ctx: unknown, acc: unknown): unknown {
  if ((!pairp(es))) {
    return reverse(acc);
  } else {
    return xaeT15RecExprListTys(tail(es), env, ctx, cons(xaeT15RecExprTy(head(es), env, null, ctx), acc));
  }
}

/** Checks each `bind`/`mv-let` binder against its producer slot type using `'let` (no-unguarded-cast) context. */
// local
function xaeT15RecBindVars(vs: unknown, ptys: unknown, env: unknown, ctx: unknown): unknown {
  if ((!pairp(vs))) {
    return env;
  } else {
    const v = head(vs);
    const pty = (pairp(ptys) ? head(ptys) : sym("any"));
    const restPtys = (pairp(ptys) ? tail(ptys) : null);
    if ((pairp(v) && symbolp(head(v)) && pairp(tail(v)))) {
      const vn = stringDowncase(al_str(head(v)));
      const want = xaeT15StaticTy(head(tail(v)), al_at(ctx, 0n), new Map());
      xaeT15ChkFlow(pty, want, sym("bind"));
      return xaeT15RecBindVars(tail(vs), restPtys, xaeT15EnvPutRaw(mapPut(env, vn, want), vn, head(tail(v))), ctx);
    } else {
      const vn = ((symbolp(v) && (!(v === null))) ? stringDowncase(al_str(v)) : "");
      return xaeT15RecBindVars(tail(vs), restPtys, (al_equal(vn, "") ? env : xaeT15EnvPutRaw(mapPut(env, vn, pty), vn, null)), ctx);
    }
  }
}

/** Audits `let`/`let*`/`par-let` binders, enforcing the Section 4.3 no-unguarded-cast rule on typed record binders. */
// local
function xaeT15RecLetBnds(bnds: unknown, outer: unknown, cur: unknown, isStar: boolean, ctx: unknown): unknown {
  if ((!pairp(bnds))) {
    return cur;
  } else {
    const b = head(bnds);
    const rhsEnv = (al_truthy(isStar) ? cur : outer);
    if ((!(pairp(b) && pairp(tail(b))))) {
      return xaeT15RecLetBnds(tail(bnds), outer, cur, isStar, ctx);
    } else {
      const lhs = head(b);
      const rhs = head(tail(b));
      if ((pairp(lhs) && symbolp(head(lhs)) && pairp(tail(lhs)))) {
        const vn = stringDowncase(al_str(head(lhs)));
        const want = xaeT15StaticTy(head(tail(lhs)), al_at(ctx, 0n), new Map());
        const rty = xaeT15RecExprTy(rhs, rhsEnv, want, ctx);
        xaeT15ChkFlow(rty, want, sym("let"));
        return xaeT15RecLetBnds(tail(bnds), outer, xaeT15EnvPutRaw(mapPut(cur, vn, want), vn, head(tail(lhs))), isStar, ctx);
      } else {
        const vn = (symbolp(lhs) ? stringDowncase(al_str(lhs)) : "");
        const rty = xaeT15RecExprTy(rhs, rhsEnv, null, ctx);
        const rawTy = (
          al_equal(vn, "")
            ? null
            : xaeT15InferRawTy(rhs, al_map_get_or(rhsEnv, sym("__raw_env"), new Map()), ctx)
        );
        return xaeT15RecLetBnds(tail(bnds), outer, (al_equal(vn, "") ? cur : xaeT15EnvPutRaw(mapPut(cur, vn, rty), vn, rawTy)), isStar, ctx);
      }
    }
  }
}

/** Audits `(get r k)` / `(map-get r k)` on rigid and literal record types. */
// local
function xaeT15RecOpGet(args: unknown, env: unknown, ctx: unknown): unknown {
  if ((!(xaeProperListLenLoop(args, 0n) === 2n))) {
    return sym("any");
  } else {
    const rt = xaeT15RecExprTy(head(args), env, null, ctx);
    const k = xaeT15LitKw(head(tail(args)));
    if ((al_truthy(xaeT15RecTyP(rt)) && (!(k === null)))) {
      const fmap = al_at(rt, 2n);
      if (fmap.has(k)) {
        const fld = (fmap.get(k) ?? null);
        if (al_truthy(al_at(fld, 0n))) {
          return [sym("opt"), al_at(fld, 1n)];
        } else {
          return al_at(fld, 1n);
        }
      } else if (al_truthy(al_at(rt, 4n))) {
        return xaeRaise(("Type error: record has no key " + k + " (declared keys: " + xaeT15DeclaredKeysStr(fmap) + ")"));
      } else {
        return "bool";
      }
    } else {
      return sym("any");
    }
  }
}

/** Audits `(get-or r k d)` / `(map-get-or r k d)` on rigid and literal record types. */
// local
function xaeT15RecOpGetOr(args: unknown, env: unknown, ctx: unknown): unknown {
  if ((!(xaeProperListLenLoop(args, 0n) === 3n))) {
    return sym("any");
  } else {
    const rt = xaeT15RecExprTy(head(args), env, null, ctx);
    const k = xaeT15LitKw(head(tail(args)));
    const dty = xaeT15RecExprTy(nth(2n, args), env, null, ctx);
    if ((al_truthy(xaeT15RecTyP(rt)) && (!(k === null)))) {
      const fmap = al_at(rt, 2n);
      if (fmap.has(k)) {
        const fty = al_at((fmap.get(k) ?? null), 1n);
        if (((!(nth(2n, args) === null)) && stringp(fty) && stringp(dty) && (!(al_equal(fty, dty))))) {
          return xaeRaise(("Type error: default for record key " + k + " expects " + fty + ", got " + dty));
        } else {
          return fty;
        }
      } else if (al_truthy(al_at(rt, 4n))) {
        return xaeRaise(("Type error: record has no key " + k + " (declared keys: " + xaeT15DeclaredKeysStr(fmap) + ")"));
      } else {
        return dty;
      }
    } else {
      return sym("any");
    }
  }
}

/** Audits `(put r k v)` / `(map-put r k v)` on rigid and literal record types. */
// local
function xaeT15RecOpPut(args: unknown, env: unknown, ctx: unknown): unknown {
  if ((!(xaeProperListLenLoop(args, 0n) === 3n))) {
    return sym("any");
  } else {
    const rt = xaeT15RecExprTy(head(args), env, null, ctx);
    const k = xaeT15LitKw(head(tail(args)));
    const vty = xaeT15RecExprTy(nth(2n, args), env, null, ctx);
    if ((al_truthy(xaeT15RecTyP(rt)) && (!(k === null)))) {
      const fmap = al_at(rt, 2n);
      if (fmap.has(k)) {
        const fty = al_at((fmap.get(k) ?? null), 1n);
        if (al_truthy(al_at(rt, 4n))) {
          if ((stringp(fty) && stringp(vty) && (!(al_equal(fty, vty))))) {
            xaeRaise(("Type error: record key " + k + " expects " + fty + ", got " + vty));
          } else {
            xaeT15ChkFlow(vty, fty, sym("boundary"));
          }
          return rt;
        } else {
          return [sym("rec"), al_at(rt, 1n), mapPut(fmap, k, [null, vty]), al_at(rt, 3n), null];
        }
      } else if (al_truthy(al_at(rt, 4n))) {
        return xaeRaise(("Type error: record has no key " + k + " (declared keys: " + xaeT15DeclaredKeysStr(fmap) + ")"));
      } else {
        return [sym("rec"), al_at(rt, 1n), mapPut(fmap, k, [null, vty]), al_at(rt, 3n), null];
      }
    } else {
      return sym("any");
    }
  }
}

/** Audits `(del r k)` / `(map-del r k)` on rigid and literal record types, rejecting deletion of required rigid keys. */
// local
function xaeT15RecOpDel(args: unknown, env: unknown, ctx: unknown): unknown {
  if ((!(xaeProperListLenLoop(args, 0n) === 2n))) {
    return sym("any");
  } else {
    const rt = xaeT15RecExprTy(head(args), env, null, ctx);
    const k = xaeT15LitKw(head(tail(args)));
    if ((al_truthy(xaeT15RecTyP(rt)) && (!(k === null)))) {
      const fmap = al_at(rt, 2n);
      if ((!fmap.has(k))) {
        if (al_truthy(al_at(rt, 4n))) {
          return xaeRaise(("Type error: record has no key " + k + " (declared keys: " + xaeT15DeclaredKeysStr(fmap) + ")"));
        } else {
          return rt;
        }
      } else if ((al_truthy(al_at(rt, 4n)) && (!(al_truthy(al_at((fmap.get(k) ?? null), 0n)))))) {
        return xaeRaise(("Type error: cannot delete required record key " + k));
      } else if (al_truthy(al_at(rt, 4n))) {
        return rt;
      } else {
        return [sym("rec"), al_at(rt, 1n), mapDel(fmap, k), al_at(rt, 3n), null];
      }
    } else {
      return sym("any");
    }
  }
}

/** Audits `(map-merge r1 r2)` on two closed records per Section 4.4. */
// local
function xaeT15RecOpMerge(args: unknown, env: unknown, ctx: unknown): unknown {
  if ((!(xaeProperListLenLoop(args, 0n) === 2n))) {
    return sym("any");
  } else {
    const r1 = xaeT15RecExprTy(head(args), env, null, ctx);
    const r2 = xaeT15RecExprTy(head(tail(args)), env, null, ctx);
    if ((al_truthy(xaeT15RecTyP(r1)) &&
      al_truthy(xaeT15RecTyP(r2)) &&
      al_truthy(al_at(r1, 1n)) &&
      al_truthy(al_at(r2, 1n)))) {
      return [
        sym("rec"),
        true,
        xaeT15MergeFmaps(mapKeys(al_at(r2, 2n)), al_at(r1, 2n), al_at(r2, 2n)),
        null,
        (al_truthy(al_at(r1, 4n)) ? al_at(r2, 4n) : null)
      ];
    } else {
      return sym("bare-map");
    }
  }
}

/** Merges two closed record field maps with right-hand precedence for required keys and join for optional right keys. */
// local
function xaeT15MergeFmaps(ks: unknown, f1: unknown, f2: unknown): unknown {
  if ((ks === null)) {
    return f1;
  } else {
    const k = head(ks);
    const fld2 = (f2.get(k) ?? null);
    if (((!f1.has(k)) || (!(al_truthy(al_at(fld2, 0n)))))) {
      return xaeT15MergeFmaps(tail(ks), mapPut(f1, k, fld2), f2);
    } else {
      const fld1 = (f1.get(k) ?? null);
      const opt = (al_truthy(al_at(fld1, 0n)) ? al_at(fld2, 0n) : null);
      const ty = (al_equal(al_at(fld1, 1n), al_at(fld2, 1n)) ? al_at(fld1, 1n) : sym("any"));
      return xaeT15MergeFmaps(tail(ks), mapPut(f1, k, [opt, ty]), f2);
    }
  }
}

/** Walks argument expressions without expecting a specific record type. */
// local
function xaeT15RecWalkArgs(args: unknown, env: unknown, ctx: unknown): unknown {
  if ((!pairp(args))) {
    return true;
  } else {
    xaeT15RecExprTy(head(args), env, null, ctx);
    return xaeT15RecWalkArgs(tail(args), env, ctx);
  }
}

/** Removes bound keys of `binds` from `tpset`, leaving only still-open variables (such as row variables). */
// local
function xaeT15RemTpset(tpset: unknown, binds: unknown): unknown {
  return xaeT15RemKeys(mapKeys(binds), tpset);
}

/** Deletes each key of `ks` from map `m`. */
// local
function xaeT15RemKeys(ks: unknown, m: unknown): unknown {
  if ((!pairp(ks))) {
    return m;
  } else {
    return xaeT15RemKeys(tail(ks), mapDel(m, head(ks)));
  }
}

/**
 * Audits a call to a known top-level function or trait method, substituting type vars and associated-type
 * projections in formal parameter and return types before checking record flows and instantiating row variables.
 */
// local
function xaeT15RecAuditCall(h: string, args: unknown, env: unknown, ctx: unknown): unknown {
  if (env.has(h)) {
    xaeT15RecWalkArgs(args, env, ctx);
    return sym("any");
  } else {
    const smap = al_at(ctx, 0n);
    const renv = al_map_get_or(env, sym("__raw_env"), new Map());
    const sig = ((al_at(ctx, 4n)).get(h) ?? null);
    const msig = ((sig === null) ? ((al_at(ctx, 3n)).get(h) ?? null) : null);
    if ((!(sig === null))) {
      const tps = al_at(sig, 1n);
      const tpset = xaeTparamSet(tps, new Map());
      const ptys = al_at(sig, 2n);
      const rtyRaw = al_at(sig, 3n);
      if ((!pairp(tps))) {
        const rmap = xaeT15RecAuditCallArgs(args, ptys, env, smap, tpset, ctx, new Map());
        const rty = xaeT15StaticTy(rtyRaw, smap, tpset);
        return xaeT15SubstRowRet(rty, rmap);
      } else {
        const atys = xaeT15InferArgTys(args, renv, ctx, null);
        const [_ok, b1] = xaeT15MatchTyList(ptys, atys, tpset, smap, new Map());
        const ptys2 = ((al_len(b1) > 0n) ? xaeT15SubstProjList(ptys, b1, ctx, 0n, null) : ptys);
        const rty2 = (((!(rtyRaw === null)) && (al_len(b1) > 0n)) ? xaeT15SubstAndProj(rtyRaw, b1, ctx, 0n) : rtyRaw);
        const tpset2 = xaeT15RemTpset(tpset, b1);
        const rmap = xaeT15RecAuditCallArgs(args, ptys2, env, smap, tpset2, ctx, new Map());
        const rty = xaeT15StaticTy(rty2, smap, tpset2);
        return xaeT15SubstRowRet(rty, rmap);
      }
    } else if ((!(msig === null))) {
      const trec = ((al_at(ctx, 1n)).get(al_at(msig, 0n)) ?? null);
      const tps = ((trec === null) ? null : al_at(trec, 1n));
      const tpset = xaeTparamSet(tps, new Map());
      const ptys = al_at(msig, 2n);
      const rtyRaw = al_at(msig, 3n);
      const atys = xaeT15InferArgTys(args, renv, ctx, null);
      const [_ok, b1] = xaeT15MatchTyList(ptys, atys, tpset, smap, new Map());
      const ptys2 = ((al_len(b1) > 0n) ? xaeT15SubstProjList(ptys, b1, ctx, 0n, null) : ptys);
      const rty2 = (((!(rtyRaw === null)) && (al_len(b1) > 0n)) ? xaeT15SubstAndProj(rtyRaw, b1, ctx, 0n) : rtyRaw);
      const tpset2 = xaeT15RemTpset(tpset, b1);
      xaeT15RecAuditCallArgs(args, ptys2, env, smap, tpset2, ctx, new Map());
      return xaeT15StaticTy(rty2, smap, tpset2);
    } else {
      xaeT15RecWalkArgs(args, env, ctx);
      return sym("any");
    }
  }
}

/** Collects fields of `a-fm` not declared in `e-fm` into a row binding `#(closed rem-fmap)` for row variable `rvar`. */
// local
function xaeT15RowRemFields(ks: unknown, aFm: unknown, eFm: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    return xaeT15RowRemFields(tail(ks), aFm, eFm, (eFm.has(k) ? acc : mapPut(acc, k, (aFm.get(k) ?? null))));
  }
}

/** Instantiates a row variable on a record return type from `rmap`, reconstructing the caller's exact record shape. */
// local
function xaeT15SubstRowRet(rty: unknown, rmap: unknown): unknown {
  if ((al_truthy(xaeT15RecTyP(rty)) && (!(al_at(rty, 3n) === null)) && rmap.has(al_at(rty, 3n)))) {
    const rb = (rmap.get(al_at(rty, 3n)) ?? null);
    const rCl = al_at(rb, 0n);
    const rFm = al_at(rb, 1n);
    const merged = xaeT15AddRowFields(mapKeys(rFm), rFm, al_at(rty, 2n));
    return [sym("rec"), rCl, merged, null, al_at(rty, 4n)];
  } else {
    return rty;
  }
}

/** Copies disjoint row fields `r-fm` into declared output record field map `out-fm`. */
// local
function xaeT15AddRowFields(ks: unknown, rFm: unknown, outFm: unknown): unknown {
  if ((ks === null)) {
    return outFm;
  } else {
    const k = head(ks);
    return xaeT15AddRowFields(tail(ks), rFm, (outFm.has(k) ? outFm : mapPut(outFm, k, (rFm.get(k) ?? null))));
  }
}

/** Checks each actual argument against its formal parameter static type and records row variable bindings in `rmap`. */
// local
function xaeT15RecAuditCallArgs(args: unknown, ptys: unknown, env: unknown, smap: unknown, tpset: unknown, ctx: unknown, rmap: unknown): unknown {
  if ((!pairp(args))) {
    return rmap;
  } else {
    const want = (pairp(ptys) ? xaeT15StaticTy(head(ptys), smap, tpset) : null);
    const aty = xaeT15RecExprTy(head(args), env, want, ctx);
    const _ok = ((!(want === null)) ? xaeT15ChkFlow(aty, want, sym("boundary")) : true);
    const rmap2 = (
      (al_truthy(xaeT15RecTyP(want)) && (!(al_at(want, 3n) === null)) && al_truthy(xaeT15RecTyP(aty)))
        ? mapPut(rmap, al_at(want, 3n), [
          al_at(aty, 1n),
          xaeT15RowRemFields(mapKeys(al_at(aty, 2n)), al_at(aty, 2n), al_at(want, 2n), new Map())
        ])
        : rmap
    );
    return xaeT15RecAuditCallArgs(tail(args), (pairp(ptys) ? tail(ptys) : null), env, smap, tpset, ctx, rmap2);
  }
}

/** Walks top-level forms stamping resolved multi-parameter / return-only trait calls with their `__xae_b_impl:` helper. */
// local
function xaeT15StampForms(forms: unknown, ctx: unknown, acc: unknown): unknown {
  if ((!pairp(forms))) {
    return reverse(acc);
  } else {
    return xaeT15StampForms(tail(forms), ctx, cons(xaeT15StampTop(head(forms), ctx), acc));
  }
}

/** Stamps calls inside one top-level form (skipping type/trait declarations and rewriting def/impl bodies). */
// local
function xaeT15StampTop(f: unknown, ctx: unknown): unknown {
  if ((!(pairp(f) && symbolp(head(f)) && (!(head(f) === null))))) {
    return xaeT15StampExpr(f, new Map(), null, null, ctx);
  } else {
    const h = stringDowncase(al_str(head(f)));
    if ((al_equal(h, "type") ||
      al_equal(h, "struct") ||
      al_equal(h, "defstruct") ||
      al_equal(h, "data") ||
      al_equal(h, "trait"))) {
      return f;
    } else if (al_equal(h, "impl")) {
      const isp = xaeT15ImplParFormP(tail(f));
      const hdrPart = (al_truthy(isp) ? [head(f), head(tail(f)), nth(2n, f)] : [head(f), head(tail(f))]);
      const ihdr = (al_truthy(isp) ? nth(2n, f) : head(tail(f)));
      const items = (al_truthy(isp) ? tail(tail(tail(f))) : tail(tail(f)));
      const dflts = ((!al_truthy(isp)) ? xaeT15ImplSynthDflts(ihdr, items, ctx) : null);
      if (al_truthy(isp)) {
        return f;
      } else {
        return append(hdrPart, xaeT15StampImplItems(append(items, dflts), ctx, null));
      }
    } else if (al_truthy(xaeImplDefHeadP(head(f)))) {
      return xaeT15StampDef(f, ctx);
    } else {
      return xaeT15StampExpr(f, new Map(), null, null, ctx);
    }
  }
}

/** Synthesizes stamped concrete default methods omitted by a concrete multi-parameter impl (e.g. Bijection). */
// local
function xaeT15ImplSynthDflts(ihdr: unknown, items: unknown, ctx: unknown): unknown {
  if ((!(pairp(ihdr) && symbolp(head(ihdr)) && (!(head(ihdr) === null))))) {
    return null;
  } else {
    const tnm = stringDowncase(al_str(head(ihdr)));
    const trec = ((al_at(ctx, 1n)).get(tnm) ?? null);
    if (((trec === null) || (!(pairp(tail(al_at(trec, 1n))))) || (al_at(trec, 4n) === null))) {
      return null;
    } else {
      const tps = al_at(trec, 1n);
      const submap = xaeT15BuildSubmap(tps, tail(ihdr), xaeT15ScanAssocBinds(items, new Map()), new Map());
      const scope = xaeT15SubstSupers(al_at(trec, 3n), submap, null);
      const defined = xaeT15ImplDefNames(items, new Map());
      return xaeT15SynthDfltsLoop(al_at(trec, 4n), defined, submap, scope, ctx, null);
    }
  }
}

/** Collects lowercase names of `def` members already present in an impl body. */
// local
function xaeT15ImplDefNames(items: unknown, acc: unknown): unknown {
  if ((!pairp(items))) {
    return acc;
  } else {
    const it = head(items);
    return xaeT15ImplDefNames(tail(items), (
      (pairp(it) &&
        al_truthy(xaeImplDefHeadP(head(it))) &&
        pairp(tail(it)) &&
        symbolp(head(tail(it))))
        ? mapPut(acc, stringDowncase(al_str(head(tail(it)))), true)
        : acc
    ));
  }
}

/** Substitutes target types into a trait's `:super` specs to build concrete in-scope `(trait name args)` entries. */
// local
function xaeT15SubstSupers(sups: unknown, submap: unknown, acc: unknown): unknown {
  if ((!pairp(sups))) {
    return reverse(acc);
  } else {
    const s = head(sups);
    if ((pairp(s) && symbolp(head(s)))) {
      return xaeT15SubstSupers(tail(sups), submap, cons(
        [sym("trait"), stringDowncase(al_str(head(s))), xaeT15SubstManyList(tail(s), submap, null)],
        acc
      ));
    } else {
      return xaeT15SubstSupers(tail(sups), submap, acc);
    }
  }
}

/** Instantiates each omitted default method with concrete parameter/return types and stamped body. */
// local
function xaeT15SynthDfltsLoop(dflts: unknown, defined: unknown, submap: unknown, scope: unknown, ctx: unknown, acc: unknown): unknown {
  if ((!pairp(dflts))) {
    return reverse(acc);
  } else {
    const d = head(dflts);
    const mnm = stringDowncase(al_str(head(tail(d))));
    if (defined.has(mnm)) {
      return xaeT15SynthDfltsLoop(tail(dflts), defined, submap, scope, ctx, acc);
    } else {
      const ps = xaeT15SubstParamSpecs(nth(2n, d), submap, null);
      const after = tail(tail(tail(d)));
      const hasRet = xaeReturnArrowP(after);
      const ret = (al_truthy(hasRet) ? xaeT15SubstMany(head(tail(after)), submap) : null);
      const body = (al_truthy(hasRet) ? tail(tail(after)) : after);
      const env0 = xaeT15StampBindParams(ps, new Map());
      const sbody = xaeT15StampSeq(body, env0, ret, scope, ctx, null);
      const nd = cons(
        head(d),
        cons(head(tail(d)), cons(ps, (al_truthy(hasRet) ? cons(sym("->"), cons(ret, sbody)) : sbody)))
      );
      return xaeT15SynthDfltsLoop(tail(dflts), defined, submap, scope, ctx, cons(nd, acc));
    }
  }
}

/** Substitutes type variables inside a `((x T) ...)` parameter list without renaming parameter identifiers. */
// local
function xaeT15SubstParamSpecs(ps: unknown, submap: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return reverse(acc);
  } else {
    const p = head(ps);
    return xaeT15SubstParamSpecs(tail(ps), submap, cons(((pairp(p) && pairp(tail(p))) ? [head(p), xaeT15SubstMany(head(tail(p)), submap)] : p), acc));
  }
}

/** Splits raw `(requires ...)` / `(ensures ...)` / `(decreases ...)` contract forms without stripping their heads. */
// local
function xaeT15SplitRawContracts(forms: unknown, cacc: unknown): unknown {
  if ((pairp(forms) &&
    pairp(tail(forms)) &&
    pairp(head(forms)) &&
    symbolp(head(head(forms))) &&
    al_truthy((() => {
      const h = stringDowncase(al_str(head(head(forms))));
      return (al_equal(h, "requires") || (al_equal(h, "ensures") || al_equal(h, "decreases")));
    })()))) {
    return xaeT15SplitRawContracts(tail(forms), cons(head(forms), cacc));
  } else {
    return [reverse(cacc), forms];
  }
}

/** Stamps calls inside each `def` member of an `impl` form. */
// local
function xaeT15StampImplItems(items: unknown, ctx: unknown, acc: unknown): unknown {
  if ((!pairp(items))) {
    return reverse(acc);
  } else {
    const it = head(items);
    return xaeT15StampImplItems(tail(items), ctx, cons(((pairp(it) && al_truthy(xaeImplDefHeadP(head(it)))) ? xaeT15StampDef(it, ctx) : it), acc));
  }
}

/**
 * Stamps calls inside a `def` body using its parameter types and declared return type as `" ?want"`,
 * preserving all `(requires ...)` / `(ensures ...)` / `(decreases ...)` contract wrappers intact.
 */
// local
function xaeT15StampDef(f: unknown, ctx: unknown): unknown {
  const hinfo = xaeParseFnHdr(head(tail(f)));
  const tps = al_at(hinfo, 1n);
  const wcons = al_vec_get_or(hinfo, 6n, null);
  const ps = nth(2n, f);
  const env0 = xaeT15StampBindParams(ps, new Map());
  const after = tail(tail(tail(f)));
  const hasRet = xaeReturnArrowP(after);
  const want = (al_truthy(hasRet) ? head(tail(after)) : null);
  const after1 = (al_truthy(hasRet) ? tail(tail(after)) : after);
  const hasCap = (pairp(after1) ? (pairp(tail(after1)) ? xaeTraitCapFormP(head(after1)) : null) : null);
  const rem = (al_truthy(hasCap) ? tail(after1) : after1);
  if (pairp(tps)) {
    return f;
  } else {
    const [rawCtrs, body] = xaeT15SplitRawContracts(rem, null);
    const nbody = xaeT15StampSeq(body, env0, want, wcons, ctx, null);
    const tail_2 = append(rawCtrs, nbody);
    const tail2 = (al_truthy(hasCap) ? cons(head(after1), tail_2) : tail_2);
    const tail3 = (al_truthy(hasRet) ? cons(head(after), cons(want, tail2)) : tail2);
    return cons(head(f), cons(head(tail(f)), cons(ps, tail3)));
  }
}

/** Binds parameter raw surface type expressions into `env` (mapping untyped params to nil so they still shadow globals). */
// local
function xaeT15StampBindParams(ps: unknown, env: unknown): unknown {
  if ((!pairp(ps))) {
    return env;
  } else {
    const p = head(ps);
    if (al_truthy(xaeRestMarkerP(p))) {
      return xaeT15StampBindParams(tail(ps), env);
    } else if ((pairp(p) && symbolp(head(p)) && (!(head(p) === null)) && pairp(tail(p)))) {
      return xaeT15StampBindParams(tail(ps), mapPut(env, stringDowncase(al_str(head(p))), head(tail(p))));
    } else if ((symbolp(p) && (!(p === null)))) {
      return xaeT15StampBindParams(tail(ps), mapPut(env, stringDowncase(al_str(p)), null));
    } else {
      return xaeT15StampBindParams(tail(ps), env);
    }
  }
}

/** Threads expected type `want` through a sequence of expressions. */
// local
function xaeT15StampSeq(es: unknown, env: unknown, want: unknown, scope: unknown, ctx: unknown, acc: unknown): unknown {
  if ((!pairp(es))) {
    return reverse(acc);
  } else if ((tail(es) === null)) {
    return reverse(cons(xaeT15StampExpr(head(es), env, want, scope, ctx), acc));
  } else {
    return xaeT15StampSeq(tail(es), env, want, scope, ctx, cons(xaeT15StampExpr(head(es), env, null, scope, ctx), acc));
  }
}

/** Lowercase normalized string key for comparing two surface type expressions. */
export function xaeT15TyNormStr(t0: unknown): string {
  return stringDowncase(xaeFormatSexp(xaeT15CanonTy(t0)));
}

/**
 * Canonical spelling of a type for comparison: every `(record ...)` / `(!record ...)` inside it lists its fields
 * sorted by key (records are field-order insensitive, as in the compiler), keeping `&open` and its row variable last.
 */
// local
function xaeT15CanonTy(t0: unknown): unknown {
  if (al_truthy(xaeT15RecordFormP(t0))) {
    const r = xaeT15ParseRecord(t0);
    return cons(
      head(t0),
      append(
        xaeT15CanonFields(al_at(r, 1n), null),
        (al_truthy(al_at(r, 0n)) ? null : ((al_at(r, 2n) === null) ? [sym("&open")] : [sym("&open"), stringToSymbol(al_at(r, 2n))]))
      )
    );
  } else if ((pairp(t0) && al_truthy(xaeProperListP(t0)))) {
    return xaeT15CanonList(t0, null);
  } else {
    return t0;
  }
}

/** Canonicalizes each element of a proper list type form. */
// local
function xaeT15CanonList(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaeT15CanonList(tail(xs), cons(xaeT15CanonTy(head(xs)), acc));
  }
}

/** Rebuilds sorted parsed record fields `#(key opt-p ftype)` as `(:key [:opt] T)` forms with canonical field types. */
// local
function xaeT15CanonFields(fields: unknown, acc: unknown): unknown {
  if ((fields === null)) {
    return reverse(acc);
  } else {
    const f = head(fields);
    const ft = xaeT15CanonTy(al_at(f, 2n));
    const form = (
      al_truthy(al_at(f, 1n))
        ? [stringToSymbol(al_at(f, 0n)), sym(":opt"), ft]
        : [stringToSymbol(al_at(f, 0n)), ft]
    );
    return xaeT15CanonFields(tail(fields), cons(form, acc));
  }
}

/** Finds the unique registered impl matching concrete type tuple `targets` for `tnm` (with 1-arg numeric widening). */
// local
function xaeT15SelectImpl(tnm: unknown, targets: unknown, ctx: unknown): unknown {
  const entries = al_map_get_or(al_at(ctx, 2n), tnm, null);
  const hit = xaeT15SelectImplLoop(entries, targets);
  if (((!(hit === null)) ||
    (!pairp(targets)) ||
    (!(tail(targets) === null)) ||
    (!symbolp(head(targets))))) {
    return hit;
  } else {
    const s = stringDowncase(al_str(head(targets)));
    if (al_equal(s, "i64")) {
      const h1 = xaeT15SelectImplLoop(entries, [sym("int")]);
      if ((!(h1 === null))) {
        return h1;
      } else {
        return xaeT15SelectImplLoop(entries, [sym("num")]);
      }
    } else if ((al_equal(s, "int") || al_equal(s, "f64"))) {
      return xaeT15SelectImplLoop(entries, [sym("num")]);
    } else {
      return null;
    }
  }
}

/** Searches scanned impl entries for an exact concrete or parameterized pattern match using each impl's exact `itpset`. */
// local
function xaeT15SelectImplLoop(entries: unknown, targets: unknown): unknown {
  if ((!pairp(entries))) {
    return null;
  } else {
    const e = head(entries);
    const itargs = al_at(e, 1n);
    const itpset = al_at(e, 4n);
    if (al_truthy(xaeT15ImplTupleMatchP(itargs, targets, itpset))) {
      return e;
    } else {
      return xaeT15SelectImplLoop(tail(entries), targets);
    }
  }
}

/** True when impl target tuple `itargs` matches concrete tuple `targets` (only declared impl tyvars act as wildcards). */
// local
function xaeT15ImplTupleMatchP(itargs: unknown, targets: unknown, itpset: unknown): boolean {
  if (((itargs === null) && (targets === null))) {
    return true;
  } else if (((itargs === null) || (targets === null))) {
    return null;
  } else {
    const p = head(itargs);
    const a = head(targets);
    if ((pairp(p) &&
      pairp(a) &&
      symbolp(head(p)) &&
      symbolp(head(a)) &&
      al_equal(stringDowncase(al_str(head(p))), stringDowncase(al_str(head(a)))))) {
      return xaeT15ImplTupleMatchP(tail(itargs), tail(targets), itpset);
    } else if ((symbolp(p) && symbolp(a) && al_equal(stringDowncase(al_str(p)), stringDowncase(al_str(a))))) {
      return xaeT15ImplTupleMatchP(tail(itargs), tail(targets), itpset);
    } else if ((symbolp(p) && (!(p === null)) && itpset.has(stringDowncase(al_str(p))))) {
      return xaeT15ImplTupleMatchP(tail(itargs), tail(targets), itpset);
    } else {
      return null;
    }
  }
}

/** Resolves still-unbound trait parameters from a unique matching in-scope constraint (Section 2.6 step 3). */
// local
function xaeT15ScopeFillBinds(scope: unknown, tnm: string, tps: unknown, binds: unknown): unknown {
  const hits = xaeT15ScopeMatches(scope, tnm, tps, binds, null);
  if ((pairp(hits) && (tail(hits) === null))) {
    return xaeT15BindTuple(tps, head(hits), binds);
  } else {
    return binds;
  }
}

/** Collects all in-scope constraint tuples for `tnm` whose already-bound positions agree with `binds`. */
// local
function xaeT15ScopeMatches(scope: unknown, tnm: string, tps: unknown, binds: unknown, acc: unknown): unknown {
  if ((!pairp(scope))) {
    return acc;
  } else {
    const c = head(scope);
    if ((al_eq(al_at(c, 0n), sym("trait")) &&
      al_equal(al_at(c, 1n), tnm) &&
      al_truthy(xaeT15TupleAgreesP(tps, al_at(c, 2n), binds)))) {
      return xaeT15ScopeMatches(tail(scope), tnm, tps, binds, cons(al_at(c, 2n), acc));
    } else {
      return xaeT15ScopeMatches(tail(scope), tnm, tps, binds, acc);
    }
  }
}

/** True when every already-bound parameter in `tps` matches the corresponding position of `cargs`. */
// local
function xaeT15TupleAgreesP(tps: unknown, cargs: unknown, binds: unknown): boolean {
  if (((tps === null) && (cargs === null))) {
    return true;
  } else if (((tps === null) || (cargs === null))) {
    return null;
  } else if ((binds.has(head(tps)) &&
    (!(al_equal(xaeT15TyNormStr((binds.get(head(tps)) ?? null)), xaeT15TyNormStr(head(cargs))))))) {
    return null;
  } else {
    return xaeT15TupleAgreesP(tail(tps), tail(cargs), binds);
  }
}

/** Copies all positions of `cargs` into `binds` for each parameter in `tps`. */
// local
function xaeT15BindTuple(tps: unknown, cargs: unknown, binds: unknown): unknown {
  if (((!pairp(tps)) || (!pairp(cargs)))) {
    return binds;
  } else {
    return xaeT15BindTuple(tail(tps), tail(cargs), mapPut(binds, head(tps), head(cargs)));
  }
}

/** Collects bound types for each trait parameter in `tps`, reporting the Section 2.9 determinacy error if any is unbound. */
// local
function xaeT15ExtractBoundTuple(tps: unknown, binds: unknown, tnm: string, m: string, acc: unknown): unknown {
  if ((!pairp(tps))) {
    return reverse(acc);
  } else {
    const tp = head(tps);
    if ((!binds.has(tp))) {
      return xaeRaise(("Type error: cannot determine type parameter " + tp + " of trait " + tnm + " at call to " + m + "; annotate the expected result type"));
    } else {
      return xaeT15ExtractBoundTuple(tail(tps), binds, tnm, m, cons((binds.get(tp) ?? null), acc));
    }
  }
}

/**
 * Resolves a multi-parameter trait call using argument types, expected type `want`, and in-scope constraints,
 * stamping the selected impl helper.
 */
// local
function xaeT15StampTraitCall(h: string, args: unknown, env: unknown, want: unknown, scope: unknown, ctx: unknown): unknown {
  const smap = al_at(ctx, 0n);
  const msig = ((al_at(ctx, 3n)).get(h) ?? null);
  const tnm = al_at(msig, 0n);
  const trec = ((al_at(ctx, 1n)).get(tnm) ?? null);
  const tps = al_at(trec, 1n);
  const tpset = xaeTparamSet(tps, new Map());
  const ptys = al_at(msig, 2n);
  const rty = al_at(msig, 3n);
  const sargs = xaeT15StampCallArgs(args, null, env, scope, ctx, null);
  const atys = xaeT15InferArgTys(sargs, env, ctx, null);
  const [ok1, b1] = xaeT15MatchTyList(ptys, atys, tpset, smap, new Map());
  if ((!al_truthy(ok1))) {
    return xaeRaise(("Type error: argument mismatch in call to trait method " + h));
  } else {
    const [ok2, b2] = (
  ((!(want === null)) && (!(rty === null)))
    ? xaeT15MatchTy(rty, want, tpset, smap, b1)
    : [true, b1]
);
    if ((!al_truthy(ok2))) {
      return xaeRaise(("Type error: expected result type " + xaeFormatSexp(want) + " does not match trait method " + h));
    } else {
      const b3 = xaeT15ScopeFillBinds(scope, tnm, tps, b2);
      const targets = xaeT15ExtractBoundTuple(tps, b3, tnm, h, null);
      const hit = xaeT15SelectImpl(tnm, targets, ctx);
      if ((hit === null)) {
        return xaeRaise(("Type error: types " + xaeFormatSexp(targets) + " do not implement trait " + tnm));
      } else {
        return cons(xaeImplFnSym(tnm, al_at(hit, 0n), h), sargs);
      }
    }
  }
}

/** Infers surface types for a list of stamped call argument expressions. */
export function xaeT15InferArgTys(args: unknown, env: unknown, ctx: unknown, acc: unknown): unknown {
  if ((!pairp(args))) {
    return reverse(acc);
  } else {
    return xaeT15InferArgTys(tail(args), env, ctx, cons(xaeT15InferRawTy(head(args), env, ctx), acc));
  }
}

/** Stamps call arguments, threading declared callee parameter types as expected types. */
// local
function xaeT15StampCallArgs(args: unknown, ptys: unknown, env: unknown, scope: unknown, ctx: unknown, acc: unknown): unknown {
  if ((!pairp(args))) {
    return reverse(acc);
  } else {
    const w = (pairp(ptys) ? head(ptys) : null);
    return xaeT15StampCallArgs(tail(args), (pairp(ptys) ? tail(ptys) : null), env, scope, ctx, cons(xaeT15StampExpr(head(args), env, w, scope, ctx), acc));
  }
}

/** Extracts element expected type from `(? T)` or `(list T)` or `(vec T)`. */
// local
function xaeT15UnwrapOptWant(want: unknown): unknown {
  if ((pairp(want) &&
    symbolp(head(want)) &&
    al_equal(stringDowncase(al_str(head(want))), "?") &&
    pairp(tail(want)))) {
    return head(tail(want));
  } else {
    return want;
  }
}

/** Stamps `cond` clauses, threading expected type `want` into each clause's tail expression. */
// local
function xaeT15StampCondCls(cls: unknown, env: unknown, want: unknown, scope: unknown, ctx: unknown, acc: unknown): unknown {
  if ((!pairp(cls))) {
    return reverse(acc);
  } else {
    const cl = head(cls);
    return xaeT15StampCondCls(tail(cls), env, want, scope, ctx, cons(
      (
        (pairp(cl) && pairp(tail(cl)))
          ? cons(
            xaeT15StampExpr(head(cl), env, null, scope, ctx),
            xaeT15StampSeq(tail(cl), env, want, scope, ctx, null)
          )
          : cl
      ),
      acc
    ));
  }
}

/** Stamps `case` arms, threading expected type `want` into each arm's body while leaving key heads untouched. */
// local
function xaeT15StampCaseCls(cls: unknown, env: unknown, want: unknown, scope: unknown, ctx: unknown, acc: unknown): unknown {
  if ((!pairp(cls))) {
    return reverse(acc);
  } else {
    const cl = head(cls);
    return xaeT15StampCaseCls(tail(cls), env, want, scope, ctx, cons(
      (
        (pairp(cl) && pairp(tail(cl)))
          ? cons(head(cl), xaeT15StampSeq(tail(cl), env, want, scope, ctx, null))
          : cl
      ),
      acc
    ));
  }
}

/** Stamps `match`/`recv-match` arms, binding pattern variables against `scr-ty` and threading `want` into each arm body. */
// local
function xaeT15StampMatchCls(scrTy: unknown, cls: unknown, env: unknown, want: unknown, scope: unknown, ctx: unknown, acc: unknown): unknown {
  if ((!pairp(cls))) {
    return reverse(acc);
  } else {
    const cl = head(cls);
    return xaeT15StampMatchCls(scrTy, tail(cls), env, want, scope, ctx, cons(
      (
        (pairp(cl) && pairp(tail(cl)))
          ? (() => {
            const env2 = xaeT15BindPatEnv(head(cl), scrTy, env, ctx);
            return cons(head(cl), xaeT15StampSeq(tail(cl), env2, want, scope, ctx, null));
          })()
          : cl
      ),
      acc
    ));
  }
}

/** Shadows pattern-bound variable names in `env` as untyped so outer types or globals do not leak inside match arms. */
// local
function xaeT15ShadowPatVars(pat: unknown, env: unknown): unknown {
  if ((symbolp(pat) && (!(pat === null)))) {
    return mapPut(env, stringDowncase(al_str(pat)), null);
  } else if (pairp(pat)) {
    return xaeT15ShadowPatVars(tail(pat), xaeT15ShadowPatVars(head(pat), env));
  } else {
    return env;
  }
}

/** Extracts `(values T1 ...)` expected producer type and extended `env` from `bind`/`mv-let` binders. */
// local
function xaeT15StampBindVars(vs: unknown, env: unknown, tacc: unknown): unknown {
  if ((!pairp(vs))) {
    return [cons(sym("values"), reverse(tacc)), env];
  } else {
    const v = head(vs);
    if ((pairp(v) && symbolp(head(v)) && pairp(tail(v)))) {
      return xaeT15StampBindVars(tail(vs), mapPut(env, stringDowncase(al_str(head(v))), head(tail(v))), cons(head(tail(v)), tacc));
    } else {
      const vn = ((symbolp(v) && (!(v === null))) ? stringDowncase(al_str(v)) : "");
      return xaeT15StampBindVars(tail(vs), (al_equal(vn, "") ? env : mapPut(env, vn, null)), cons(sym("any"), tacc));
    }
  }
}

/** Evaluates a projection `(Assoc T1 ... Tn)` at concrete argument tuple `cargs`, returning the bound type or nil. */
export function xaeT15EvalAssocProj(anm: string, cargs: unknown, ctx: unknown): unknown {
  const smap = al_at(ctx, 0n);
  const arec = xaeT15LookupAssoc(anm, smap);
  if ((arec === null)) {
    return null;
  } else {
    const tnm = al_at(arec, 0n);
    const hit = xaeT15SelectImpl(tnm, cargs, ctx);
    if ((hit === null)) {
      return null;
    } else {
      const abinds = al_at(hit, 3n);
      const rawB = (abinds.has(anm) ? (abinds.get(anm) ?? null) : (abinds.get(xaeBaseName(anm)) ?? null));
      const itpset = al_at(hit, 4n);
      if ((rawB === null)) {
        return null;
      } else if ((al_len(itpset) === 0n)) {
        return rawB;
      } else {
        const [_ok, sub] = xaeT15MatchTyList(al_at(hit, 1n), cargs, itpset, smap, new Map());
        return xaeT15SubstMany(rawB, sub);
      }
    }
  }
}

/** Checks all `:where` equality constraints `(= (Assoc ...) T)` and trait constraints for a concrete generic call. */
// local
function xaeT15ChkWhereCall(wcons: unknown, binds: unknown, fnm: string, ctx: unknown): boolean {
  if ((!pairp(wcons))) {
    return true;
  } else {
    const c = head(wcons);
    if (al_eq(al_at(c, 0n), sym("eq"))) {
      const anm = al_at(c, 1n);
      const cargs = xaeT15SubstProjList(al_at(c, 2n), binds, ctx, 0n, null);
      const wantTy = xaeT15SubstAndProj(al_at(c, 3n), binds, ctx, 0n);
      const gotTy = xaeT15EvalAssocProj(anm, cargs, ctx);
      if (((!(gotTy === null)) && (!(al_equal(xaeT15TyNormStr(gotTy), xaeT15TyNormStr(wantTy)))))) {
        return xaeRaise(("Type error: (" + anm + " " + xaeFormatSexp(head(cargs)) + ") is " + xaeFormatSexp(gotTy) + ", but " + fnm + " requires " + xaeFormatSexp(wantTy)));
      } else {
        return xaeT15ChkWhereCall(tail(wcons), binds, fnm, ctx);
      }
    } else {
      const tnm = al_at(c, 1n);
      const cargs = xaeT15SubstProjList(xaeT18bStripEffArgs(al_at(c, 2n)), binds, ctx, 0n, null);
      const hit = xaeT15SelectImpl(tnm, cargs, ctx);
      if ((hit === null)) {
        return xaeRaise(("Type error: types " + xaeFormatSexp(cargs) + " do not implement trait " + tnm));
      } else {
        return xaeT15ChkWhereCall(tail(wcons), binds, fnm, ctx);
      }
    }
  }
}

/** Checks shorthand `(tp Trait ...)` constraints against concrete bindings in `binds`. */
// local
function xaeT15ChkCnsCall(cns: unknown, binds: unknown, ctx: unknown): boolean {
  if ((!pairp(cns))) {
    return true;
  } else {
    const tp = head(head(cns));
    const trs = tail(head(cns));
    const ty = (binds.get(tp) ?? null);
    if ((!(ty === null))) {
      xaeT15ChkCnsTraits(trs, ty, ctx);
    } else {
      true;
    }
    return xaeT15ChkCnsCall(tail(cns), binds, ctx);
  }
}

/** Checks each single-parameter trait in `trs` has an impl for `ty`. */
// local
function xaeT15ChkCnsTraits(trs: unknown, ty: unknown, ctx: unknown): boolean {
  if ((!pairp(trs))) {
    return true;
  } else if ((xaeT15SelectImpl(head(trs), [ty], ctx) === null)) {
    return xaeRaise(("Type error: type " + xaeFormatSexp(ty) + " does not implement trait " + head(trs)));
  } else {
    return xaeT15ChkCnsTraits(tail(trs), ty, ctx);
  }
}

/** True when `tp` appears in `cns` or in any constraint of `wcons`. */
// local
function xaeT15TpConstrainedP(tp: string, cns: unknown, wcons: unknown): boolean {
  return ((!(xaeTconTraitsOf(cns, tp) === null)) ? true : xaeT15WconsMentionsTpP(wcons, tp));
}

/** Checks whether any constraint in `wcons` mentions lowercase symbol `tp`. */
// local
function xaeT15WconsMentionsTpP(wcons: unknown, tp: string): boolean {
  if ((!pairp(wcons))) {
    return null;
  } else if (al_truthy((() => {
    const c = head(wcons);
    if (al_eq(al_at(c, 0n), sym("eq"))) {
      return al_or(xaeT15SexpHasSymP(al_at(c, 2n), tp), () => xaeT15SexpHasSymP(al_at(c, 3n), tp));
    } else {
      return xaeT15SexpHasSymP(al_at(c, 2n), tp);
    }
  })())) {
    return true;
  } else {
    return xaeT15WconsMentionsTpP(tail(wcons), tp);
  }
}

/** True when `x` contains a symbol matching lowercase `tp`. */
// local
function xaeT15SexpHasSymP(x: unknown, tp: string): boolean {
  if ((symbolp(x) && (!(x === null)))) {
    return al_equal(stringDowncase(al_str(x)), tp);
  } else if (pairp(x)) {
    return al_or(xaeT15SexpHasSymP(head(x), tp), () => xaeT15SexpHasSymP(tail(x), tp));
  } else {
    return null;
  }
}

/** Returns the first constrained type parameter in `tps` that `binds` leaves unbound, or nil. */
// local
function xaeT15FirstUnboundCtps(tps: unknown, cns: unknown, wcons: unknown, binds: unknown): unknown {
  if ((!pairp(tps))) {
    return null;
  } else if ((al_truthy(xaeT15TpConstrainedP(head(tps), cns, wcons)) && (!binds.has(head(tps))))) {
    return head(tps);
  } else {
    return xaeT15FirstUnboundCtps(tail(tps), cns, wcons, binds);
  }
}

/** True when `wcons` carries any equality constraint or non-unary trait constraint (allowing full expected-type fixing). */
// local
function xaeT15WconsHasMultiOrEqP(wcons: unknown, tpset: unknown): boolean {
  if ((!pairp(wcons))) {
    return null;
  } else if (al_truthy((() => {
    const c = head(wcons);
    return (
      al_eq(al_at(c, 0n), sym("eq")) ||
      al_bool((!(pairp(al_at(c, 2n)) &&
        (tail(al_at(c, 2n)) === null) &&
        symbolp(head(al_at(c, 2n))) &&
        (!(head(al_at(c, 2n)) === null)) &&
        tpset.has(stringDowncase(al_str(head(al_at(c, 2n))))))))
    );
  })())) {
    return true;
  } else {
    return xaeT15WconsHasMultiOrEqP(tail(wcons), tpset);
  }
}

/** Builds the set of return-only type parameters in `tps` (not mentioned in `ptys` outside projections). */
// local
function xaeT15RetOnlyTpset(tps: unknown, ptys: unknown, smap: unknown, acc: unknown): unknown {
  if ((!pairp(tps))) {
    return acc;
  } else {
    return xaeT15RetOnlyTpset(tail(tps), ptys, smap, (al_truthy(xaeT15ListMentionsTpP(ptys, head(tps), smap)) ? acc : mapPut(acc, head(tps), true)));
  }
}

/** True when parameter list `ps` includes `&rest`. */
// local
function xaeT15HasRestP(ps: unknown): boolean {
  if ((!pairp(ps))) {
    return null;
  } else if (al_truthy(xaeRestMarkerP(head(ps)))) {
    return true;
  } else {
    return xaeT15HasRestP(tail(ps));
  }
}

/** Substitutes and projects parameter specs `((x T) ...)` using `b2`, optionally renaming to fresh `__xat_p<i>` binders. */
// local
function xaeT15GuardParamSpecs(ps: unknown, b2: unknown, tpset: unknown, ctx: unknown, fresh: boolean, idx: bigint, acc: unknown, nacc: unknown): unknown {
  if ((!pairp(ps))) {
    return [reverse(acc), reverse(nacc)];
  } else {
    const p = head(ps);
    const nm = (al_truthy(fresh) ? stringToSymbol(("__xae_g" + al_str(idx))) : (pairp(p) ? head(p) : p));
    const rawT = ((pairp(p) && pairp(tail(p))) ? head(tail(p)) : null);
    const subT = ((rawT === null) ? null : xaeT15SubstAndProj(rawT, b2, ctx, 0n));
    const smap = al_at(ctx, 0n);
    const okT = (al_bool((!(subT === null))) && al_bool((!(al_truthy(xaeT15HasOpenTyP(subT, tpset, smap))))));
    const spec = (al_truthy(okT) ? [nm, xaeT15StripBangTy(subT)] : nm);
    return xaeT15GuardParamSpecs(tail(ps), b2, tpset, ctx, fresh, al_wrap((idx + 1n)), cons(spec, acc), cons(nm, nacc));
  }
}

/** Builds a typed `(funcall (lambda <gsps> [-> <gret>] <body...>) <sargs...>)` enforcing specialized runtime guards. */
// local
function xaeT15MakeGuardCall(gsps: unknown, hasRet: unknown, retSub: unknown, bodyForms: unknown, sargs: unknown, tpset: unknown, smap: unknown): unknown {
  const okR = (
    al_truthy(hasRet)
      ? (
        al_bool((!(retSub === null))) &&
        al_bool((!(al_truthy(xaeT15HasOpenTyP(retSub, tpset, smap)))))
      )
      : null
  );
  const lamTail = (al_truthy(okR) ? cons(sym("->"), cons(xaeT15StripBangTy(retSub), bodyForms)) : bodyForms);
  return cons(sym("funcall"), cons(cons(sym("lambda"), cons(gsps, lamTail)), sargs));
}

/**
 * Resolves and specializes a call to a constrained generic, rejecting undetermined type arguments, checking `:where`
 * constraints, stamping multi-param calls, and enforcing specialized record/projection runtime guards.
 */
// local
function xaeT15StampWhereCall(h: string, sig: unknown, args: unknown, env: unknown, want: unknown, scope: unknown, ctx: unknown): unknown {
  const smap = al_at(ctx, 0n);
  const tps = al_at(sig, 1n);
  const tpset = xaeTparamSet(tps, new Map());
  const ptys = al_at(sig, 2n);
  const rty = al_at(sig, 3n);
  const wcons = al_at(sig, 4n);
  const defF = al_at(sig, 5n);
  const cns = al_at(sig, 6n);
  const wantAr = xaeProperListLenLoop(ptys, 0n);
  const gotAr = xaeProperListLenLoop(args, 0n);
  if ((!(wantAr === gotAr))) {
    return xaeRaise(("Type error: constrained generic " + h + " expects " + al_str(wantAr) + " arguments"));
  } else {
    const sargs = xaeT15StampCallArgs(args, null, env, scope, ctx, null);
    const atys = xaeT15InferArgTys(sargs, env, ctx, null);
    const [ok1, b1] = xaeT15MatchTyList(ptys, atys, tpset, smap, new Map());
    if ((!al_truthy(ok1))) {
      return xaeRaise(("Type error: argument mismatch in call to constrained generic " + h));
    } else {
      const wset = (
        al_truthy(xaeT15WconsHasMultiOrEqP(wcons, tpset))
          ? tpset
          : xaeT15RetOnlyTpset(tps, ptys, smap, new Map())
      );
      const [_ok2, b2] = (
  ((!(want === null)) && (!(rty === null)) && (al_len(wset) > 0n))
    ? xaeT15MatchTy(rty, want, wset, smap, b1)
    : [true, b1]
);
      const miss = xaeT15FirstUnboundCtps(tps, cns, wcons, b2);
      if ((!(miss === null))) {
        return xaeRaise(("Type error: cannot infer type argument " + miss + " of constrained generic " + h));
      } else {
        const _wc = xaeT15ChkWhereCall(wcons, b2, h, ctx);
        const _cc = xaeT15ChkCnsCall(cns, b2, ctx);
        const ps = nth(2n, defF);
        const after = tail(tail(tail(defF)));
        const hasRet = xaeReturnArrowP(after);
        const rawRet = (al_truthy(hasRet) ? head(tail(after)) : null);
        const retSub = (al_truthy(hasRet) ? xaeT15SubstAndProj(rawRet, b2, ctx, 0n) : null);
        const after1 = (al_truthy(hasRet) ? tail(tail(after)) : after);
        const hasCap = (pairp(after1) ? (pairp(tail(after1)) ? xaeTraitCapFormP(head(after1)) : null) : null);
        const rem = (al_truthy(hasCap) ? tail(after1) : after1);
        const needG = (
          (!al_truthy(xaeT15HasRestP(ps)))
            ? al_or(
              xaeT15ListNeedsGuardP(ptys, tpset, smap),
              () => (al_truthy(hasRet) ? xaeT15NeedsGuardTyP(rawRet, tpset, smap) : null)
            )
            : null
        );
        const [rawCtrs, body] = xaeT15SplitRawContracts(rem, null);
        if ((al_truthy(xaeT15BodyHasMpCallP(body, ctx)) && (!(al_truthy(xaeT15BodyCallsFnP(body, h)))))) {
          const [sps, _pns] = xaeT15GuardParamSpecs(ps, b2, tpset, ctx, null, 0n, null, null);
          const benv = xaeT15StampBindParams(sps, new Map());
          const cscope = xaeT15SubstWconsScope(wcons, b2, null);
          const sbody = xaeT15StampSeq(body, benv, retSub, cscope, ctx, null);
          if ((al_truthy(needG) && (rawCtrs === null))) {
            return xaeT15MakeGuardCall(sps, hasRet, retSub, sbody, sargs, tpset, smap);
          } else {
            return cons(sym("let"), cons(xaeT15ZipLetBnds(ps, sargs, null), sbody));
          }
        } else if (al_truthy(needG)) {
          const [gsps, gpns] = xaeT15GuardParamSpecs(ps, b2, tpset, ctx, true, 0n, null, null);
          return xaeT15MakeGuardCall(gsps, hasRet, retSub, [cons(stringToSymbol(h), gpns)], sargs, tpset, smap);
        } else {
          return cons(stringToSymbol(h), sargs);
        }
      }
    }
  }
}

/** True when every type parameter in `tps` has a concrete binding in `binds`. */
export function xaeT15AllTpsBoundP(tps: unknown, binds: unknown): boolean {
  if ((!pairp(tps))) {
    return true;
  } else if (binds.has(head(tps))) {
    return xaeT15AllTpsBoundP(tail(tps), binds);
  } else {
    return null;
  }
}

/** Substitutes concrete bindings into `:where` trait constraints for in-body scope resolution. */
// local
function xaeT15SubstWconsScope(wcons: unknown, binds: unknown, acc: unknown): unknown {
  if ((!pairp(wcons))) {
    return reverse(acc);
  } else {
    const c = head(wcons);
    return xaeT15SubstWconsScope(tail(wcons), binds, (
      al_eq(al_at(c, 0n), sym("trait"))
        ? cons([sym("trait"), al_at(c, 1n), xaeT15SubstManyList(al_at(c, 2n), binds, null)], acc)
        : acc
    ));
  }
}

/** True when `expr` mentions any multi-parameter trait method in `ctx`. */
// local
function xaeT15BodyHasMpCallP(expr: unknown, ctx: unknown): boolean {
  if ((pairp(expr) && symbolp(head(expr)) && (!(head(expr) === null)))) {
    const h = stringDowncase(al_str(head(expr)));
    return al_or(
      (
        (al_at(ctx, 3n)).has(h)
          ? (() => {
            const tr = ((al_at(ctx, 1n)).get(al_at(((al_at(ctx, 3n)).get(h) ?? null), 0n)) ?? null);
            return (al_bool((!(tr === null))) && pairp(tail(al_at(tr, 1n))));
          })()
          : null
      ),
      () => xaeT15BodyHasMpCallP(tail(expr), ctx)
    );
  } else if (pairp(expr)) {
    return al_or(xaeT15BodyHasMpCallP(head(expr), ctx), () => xaeT15BodyHasMpCallP(tail(expr), ctx));
  } else {
    return null;
  }
}

/** True when `expr` calls `fnm` recursively. */
// local
function xaeT15BodyCallsFnP(expr: unknown, fnm: string): boolean {
  if ((symbolp(expr) && (!(expr === null)))) {
    return al_equal(stringDowncase(al_str(expr)), fnm);
  } else if (pairp(expr)) {
    return al_or(xaeT15BodyCallsFnP(head(expr), fnm), () => xaeT15BodyCallsFnP(tail(expr), fnm));
  } else {
    return null;
  }
}

/** Pairs parameter binder names from `ps` with evaluated argument expressions `sargs` into `let` bindings. */
// local
function xaeT15ZipLetBnds(ps: unknown, sargs: unknown, acc: unknown): unknown {
  if (((!pairp(ps)) || (!pairp(sargs)))) {
    return reverse(acc);
  } else {
    const p = head(ps);
    const nm = (pairp(p) ? head(p) : p);
    return xaeT15ZipLetBnds(tail(ps), tail(sargs), cons([nm, head(sargs)], acc));
  }
}

/** Stamps expressions, threading `" ?want"` through `let`/`let*`, `bind`/`mv-let`, `if`, `cond`, `case`, `match`, `when`, `progn`, `cons`, `list`, `vec`, `values`, and calls. */
// local
function xaeT15StampExpr(e: unknown, env: unknown, want: unknown, scope: unknown, ctx: unknown): unknown {
  if ((!(pairp(e) && al_truthy(xaeProperListP(e)) && symbolp(head(e)) && (!(head(e) === null))))) {
    return e;
  } else {
    const h = stringDowncase(al_str(head(e)));
    const args = tail(e);
    const w = xaeT15UnwrapOptWant(want);
    if ((al_equal(h, "quote") || al_equal(h, "quasiquote") || al_equal(h, "__xa_vec_lit"))) {
      return e;
    } else if ((al_equal(h, "pack-dyn") && pairp(args) && pairp(tail(args)))) {
      return [head(e), head(args), xaeT15StampExpr(head(tail(args)), env, null, scope, ctx)];
    } else if ((al_equal(h, "let") || al_equal(h, "let*") || al_equal(h, "par-let"))) {
      if (pairp(args)) {
        const [nb, env2] = xaeT15StampLetBnds(head(args), env, env, al_equal(h, "let*"), scope, ctx, null);
        return cons(head(e), cons(nb, xaeT15StampSeq(tail(args), env2, want, scope, ctx, null)));
      } else {
        return e;
      }
    } else if ((al_equal(h, "bind") || al_equal(h, "mv-let"))) {
      if ((pairp(args) && pairp(tail(args)))) {
        const [pwant, env2] = xaeT15StampBindVars(head(args), env, null);
        return cons(
          head(e),
          cons(
            head(args),
            cons(
              xaeT15StampExpr(head(tail(args)), env, pwant, scope, ctx),
              xaeT15StampSeq(tail(tail(args)), env2, want, scope, ctx, null)
            )
          )
        );
      } else {
        return e;
      }
    } else if (al_equal(h, "if")) {
      if ((xaeProperListLenLoop(args, 0n) >= 2n)) {
        const c2 = xaeT15StampExpr(head(args), env, null, scope, ctx);
        const t2 = xaeT15StampExpr(head(tail(args)), env, want, scope, ctx);
        if (pairp(tail(tail(args)))) {
          return [head(e), c2, t2, xaeT15StampExpr(nth(2n, args), env, want, scope, ctx)];
        } else {
          return [head(e), c2, t2];
        }
      } else {
        return e;
      }
    } else if (al_equal(h, "cond")) {
      return cons(head(e), xaeT15StampCondCls(args, env, want, scope, ctx, null));
    } else if (al_equal(h, "case")) {
      if (pairp(args)) {
        return cons(
          head(e),
          cons(
            xaeT15StampExpr(head(args), env, null, scope, ctx),
            xaeT15StampCaseCls(tail(args), env, want, scope, ctx, null)
          )
        );
      } else {
        return e;
      }
    } else if (al_equal(h, "match")) {
      if (pairp(args)) {
        const sscr = xaeT15StampExpr(head(args), env, null, scope, ctx);
        const scrTy = xaeT15InferRawTy(sscr, env, ctx);
        return cons(head(e), cons(sscr, xaeT15StampMatchCls(scrTy, tail(args), env, want, scope, ctx, null)));
      } else {
        return e;
      }
    } else if (al_equal(h, "recv-match")) {
      return cons(head(e), xaeT15StampMatchCls(null, args, env, want, scope, ctx, null));
    } else if ((al_equal(h, "if-some") || al_equal(h, "when-some"))) {
      if ((pairp(args) && pairp(head(args)))) {
        const spec = head(args);
        const env2 = xaeT15BindSomeEnv(spec, env, ctx);
        if ((al_equal(h, "if-some") && pairp(tail(args)))) {
          return cons(
            head(e),
            cons(
              spec,
              cons(
                xaeT15StampExpr(head(tail(args)), env2, want, scope, ctx),
                xaeT15StampSeq(tail(tail(args)), env, want, scope, ctx, null)
              )
            )
          );
        } else {
          return cons(head(e), cons(spec, xaeT15StampSeq(tail(args), env2, w, scope, ctx, null)));
        }
      } else {
        return e;
      }
    } else if ((al_equal(h, "if-match") || al_equal(h, "when-match"))) {
      if ((pairp(args) && pairp(tail(args)))) {
        const sscr = xaeT15StampExpr(head(tail(args)), env, null, scope, ctx);
        const scrTy = xaeT15InferRawTy(sscr, env, ctx);
        const env2 = xaeT15BindPatEnv(head(args), scrTy, env, ctx);
        if ((al_equal(h, "if-match") && pairp(tail(tail(args))))) {
          return cons(
            head(e),
            cons(
              head(args),
              cons(
                sscr,
                cons(
                  xaeT15StampExpr(nth(2n, args), env2, want, scope, ctx),
                  xaeT15StampSeq(tail(tail(tail(args))), env, want, scope, ctx, null)
                )
              )
            )
          );
        } else {
          return cons(
            head(e),
            cons(head(args), cons(sscr, xaeT15StampSeq(tail(tail(args)), env2, w, scope, ctx, null)))
          );
        }
      } else {
        return e;
      }
    } else if ((al_equal(h, "when") || al_equal(h, "unless"))) {
      if (pairp(args)) {
        return cons(
          head(e),
          cons(
            xaeT15StampExpr(head(args), env, null, scope, ctx),
            xaeT15StampSeq(tail(args), env, want, scope, ctx, null)
          )
        );
      } else {
        return e;
      }
    } else if (al_equal(h, "progn")) {
      return cons(head(e), xaeT15StampSeq(args, env, want, scope, ctx, null));
    } else if ((al_equal(h, "cons") && (xaeProperListLenLoop(args, 0n) === 2n) && pairp(w) && symbolp(head(w)))) {
      const wh = stringDowncase(al_str(head(w)));
      if ((al_equal(wh, "pair") && (xaeProperListLenLoop(tail(w), 0n) === 2n))) {
        return [
          head(e),
          xaeT15StampExpr(head(args), env, head(tail(w)), scope, ctx),
          xaeT15StampExpr(head(tail(args)), env, nth(2n, w), scope, ctx)
        ];
      } else if ((al_equal(wh, "list") && pairp(tail(w)))) {
        return [
          head(e),
          xaeT15StampExpr(head(args), env, head(tail(w)), scope, ctx),
          xaeT15StampExpr(head(tail(args)), env, w, scope, ctx)
        ];
      } else {
        return cons(head(e), xaeT15StampCallArgs(args, null, env, scope, ctx, null));
      }
    } else if (((al_equal(h, "list") || al_equal(h, "vec")) &&
      pairp(w) &&
      symbolp(head(w)) &&
      (al_equal(stringDowncase(al_str(head(w))), "list") ||
        al_equal(stringDowncase(al_str(head(w))), "vec")) &&
      pairp(tail(w)))) {
      return cons(head(e), xaeT15StampAllWant(args, head(tail(w)), env, scope, ctx, null));
    } else if ((al_equal(h, "values") &&
      pairp(w) &&
      symbolp(head(w)) &&
      al_equal(stringDowncase(al_str(head(w))), "values"))) {
      return cons(head(e), xaeT15StampCallArgs(args, tail(w), env, scope, ctx, null));
    } else if ((al_equal(h, "lambda") && pairp(args))) {
      const ps = head(args);
      const after = tail(args);
      const hasRet = xaeReturnArrowP(after);
      const lwant = (al_truthy(hasRet) ? head(tail(after)) : null);
      const body = (al_truthy(hasRet) ? tail(tail(after)) : after);
      const env2 = xaeT15StampBindParams(ps, env);
      const nbody = xaeT15StampSeq(body, env2, lwant, scope, ctx, null);
      return cons(head(e), cons(ps, (al_truthy(hasRet) ? cons(head(after), cons(lwant, nbody)) : nbody)));
    } else if (((!env.has(h)) &&
      (al_at(ctx, 3n)).has(h) &&
      al_truthy((() => {
        const tr = ((al_at(ctx, 1n)).get(al_at(((al_at(ctx, 3n)).get(h) ?? null), 0n)) ?? null);
        return (al_bool((!(tr === null))) && pairp(tail(al_at(tr, 1n))));
      })()))) {
      return xaeT15StampTraitCall(h, args, env, w, scope, ctx);
    } else {
      const sig = (env.has(h) ? null : ((al_at(ctx, 4n)).get(h) ?? null));
      if (((!(sig === null)) && (pairp(al_at(sig, 4n)) || pairp(al_at(sig, 6n))))) {
        return xaeT15StampWhereCall(h, sig, args, env, w, scope, ctx);
      } else {
        const ptys = (((!(sig === null)) && (al_at(sig, 1n) === null)) ? al_at(sig, 2n) : null);
        return cons(head(e), xaeT15StampCallArgs(args, ptys, env, scope, ctx, null));
      }
    }
  }
}

/** Stamps all items in a list with one shared expected element type `ewant`. */
// local
function xaeT15StampAllWant(args: unknown, ewant: unknown, env: unknown, scope: unknown, ctx: unknown, acc: unknown): unknown {
  if ((!pairp(args))) {
    return reverse(acc);
  } else {
    return xaeT15StampAllWant(tail(args), ewant, env, scope, ctx, cons(xaeT15StampExpr(head(args), env, ewant, scope, ctx), acc));
  }
}

/** Stamps `let`/`let*` bindings, threading annotated binder types as expected types into their initializers. */
// local
function xaeT15StampLetBnds(bnds: unknown, outer: unknown, cur: unknown, isStar: boolean, scope: unknown, ctx: unknown, acc: unknown): unknown {
  if ((!pairp(bnds))) {
    return [reverse(acc), cur];
  } else {
    const b = head(bnds);
    const rhsEnv = (al_truthy(isStar) ? cur : outer);
    if ((!(pairp(b) && pairp(tail(b))))) {
      return xaeT15StampLetBnds(tail(bnds), outer, cur, isStar, scope, ctx, cons(b, acc));
    } else {
      const lhs = head(b);
      const rhs = head(tail(b));
      if ((pairp(lhs) && symbolp(head(lhs)) && pairp(tail(lhs)))) {
        const vn = stringDowncase(al_str(head(lhs)));
        const bty = head(tail(lhs));
        const nrhs = xaeT15StampExpr(rhs, rhsEnv, bty, scope, ctx);
        return xaeT15StampLetBnds(tail(bnds), outer, mapPut(cur, vn, bty), isStar, scope, ctx, cons([lhs, nrhs], acc));
      } else {
        const vn = ((symbolp(lhs) && (!(lhs === null))) ? stringDowncase(al_str(lhs)) : "");
        const nrhs = xaeT15StampExpr(rhs, rhsEnv, null, scope, ctx);
        const ity = (al_equal(vn, "") ? null : xaeT15InferRawTy(nrhs, rhsEnv, ctx));
        return xaeT15StampLetBnds(tail(bnds), outer, (al_equal(vn, "") ? cur : mapPut(cur, vn, ity)), isStar, scope, ctx, cons([lhs, nrhs], acc));
      }
    }
  }
}

