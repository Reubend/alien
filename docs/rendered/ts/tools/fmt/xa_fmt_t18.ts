// [Alien pure view (ts) | 36 fns, 0 structs | 4 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x: any): any => (x ? true : null); // Alien predicates return true or null (nil)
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
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** True when CST node `nd` is a `(record ...)` pattern list. */
export function xafT18RecPatP(nd: unknown): boolean {
  return (
    al_eq(al_at(nd, 0n), sym("list")) &&
    (pairp(al_at(nd, 1n)) && al_equal(xafSymLow(xafItemNode(head(al_at(nd, 1n)))), "record"))
  );
}

/** True when CST node `nd` is a `(: ...)` type pattern list. */
export function xafT18TyPatP(nd: unknown): boolean {
  return (
    al_eq(al_at(nd, 0n), sym("list")) &&
    (pairp(al_at(nd, 1n)) && al_equal(xafSymLow(xafItemNode(head(al_at(nd, 1n)))), ":"))
  );
}

/** True when CST node `nd` is the keyword symbol `:opt`. */
// local
function xafT18OptKwP(nd: unknown): boolean {
  return al_equal(xafSymLow(nd), ":opt");
}

/** Lowercase variable name bound by a record pun key `:host` -> `"host"`, or nil for `:_`/`:t`/`:nil`. */
export function xafT18PunLow(nd: unknown): unknown {
  const k = xafSymLow(nd);
  if ((!al_truthy(xafT15KwSymP(k)))) {
    return null;
  } else {
    const b = al_sub(k, 1n, al_len(k));
    if ((al_equal(b, "_") || al_equal(b, "t") || al_equal(b, "nil"))) {
      return null;
    } else {
      return b;
    }
  }
}

/** True when `s` is a valid non-nil, non-t, non-keyword binder name. */
// local
function xafT18ValidBinderP(s: unknown): boolean {
  return (
    stringp(s) &&
    (
      al_bool((al_len(s) > 0n)) &&
      (
        al_bool((!(al_equal(s, "_")))) &&
        (
          al_bool((!(al_equal(s, "nil")))) &&
          (al_bool((!(al_equal(s, "t")))) && al_bool((!al_truthy(xafT15KwSymP(s)))))
        )
      )
    )
  );
}

/** Adds all variables bound by a `(record ...)` pattern's field items into `bound` (puns, subpats, default binders). */
export function xafT18BindRecPatVars(args: unknown, bound: unknown): unknown {
  if ((args === null)) {
    return bound;
  } else {
    const nd = xafItemNode(head(args));
    return xafT18BindRecPatVars(tail(args), (
      (!(al_eq(al_at(nd, 0n), sym("list"))))
        ? bound
        : (() => {
          const xs = al_at(nd, 1n);
          const n = xafListLen(xs);
          if ((n === 1n)) {
            const p = xafT18PunLow(xafItemNode(head(xs)));
            if ((p === null)) {
              return bound;
            } else {
              return mapPut(bound, p, true);
            }
          } else if (((n === 2n) && (!al_truthy(xafT18OptKwP(xafItemNode(head(tail(xs)))))))) {
            return xafBindPatVars(xafItemNode(head(tail(xs))), bound);
          } else if (((n === 3n) && al_truthy(xafT18OptKwP(xafItemNode(head(tail(xs))))))) {
            return xafBindPatVars(xafItemNode(nth(2n, xs)), bound);
          } else if (((n === 4n) && al_truthy(xafT18OptKwP(xafItemNode(head(tail(xs))))))) {
            const b = xafSymLow(xafItemNode(nth(2n, xs)));
            if (al_truthy(xafT18ValidBinderP(b))) {
              return mapPut(bound, b, true);
            } else {
              return bound;
            }
          } else {
            return bound;
          }
        })()
    ));
  }
}

/** Removes all variables bound by a `(record ...)` pattern's field items from alpha-renaming map `rmap`. */
export function xafT18DelRecPatVars(args: unknown, rmap: unknown): unknown {
  if ((args === null)) {
    return rmap;
  } else {
    const nd = xafItemNode(head(args));
    return xafT18DelRecPatVars(tail(args), (
      (!(al_eq(al_at(nd, 0n), sym("list"))))
        ? rmap
        : (() => {
          const xs = al_at(nd, 1n);
          const n = xafListLen(xs);
          if ((n === 1n)) {
            const p = xafT18PunLow(xafItemNode(head(xs)));
            if ((p === null)) {
              return rmap;
            } else {
              return xafDiscDelIfHas(rmap, p);
            }
          } else if (((n === 2n) && (!al_truthy(xafT18OptKwP(xafItemNode(head(tail(xs)))))))) {
            return xafDiscDelPatVars(xafItemNode(head(tail(xs))), rmap);
          } else if (((n === 3n) && al_truthy(xafT18OptKwP(xafItemNode(head(tail(xs))))))) {
            return xafDiscDelPatVars(xafItemNode(nth(2n, xs)), rmap);
          } else if (((n === 4n) && al_truthy(xafT18OptKwP(xafItemNode(head(tail(xs))))))) {
            const b = xafSymLow(xafItemNode(nth(2n, xs)));
            if (al_truthy(xafT18ValidBinderP(b))) {
              return xafDiscDelIfHas(rmap, b);
            } else {
              return rmap;
            }
          } else {
            return rmap;
          }
        })()
    ));
  }
}

/** Marks rewrite targets (`t`, `cond`, `and`, `or`, `->>`, `let*`) shadowed by record puns inside `pat-nd`. */
export function xafT18BindPatPunSpecials(patNd: unknown, bound: unknown): unknown {
  const pv = xafBindPatVars(patNd, new Map());
  return xafT18CopySpecials(["t", "cond", "and", "or", "->>", "let*"], pv, bound);
}

/** Helper copying shadowed rewrite-target names from `pv` into `bound`. */
// local
function xafT18CopySpecials(names: XafStrlist, pv: unknown, bound: unknown): unknown {
  if ((names === null)) {
    return bound;
  } else {
    return xafT18CopySpecials(tail(names), pv, (pv.has(head(names)) ? mapPut(bound, head(names), true) : bound));
  }
}

/** Construct a rebuilt record pattern CST node tagged `'type-rec` (reuses the 88-col inline/per-field emitter). */
// local
function xafT18MkRecPatNode(items: unknown, trail: unknown): unknown {
  return [sym("list"), items, trail, -1n, -1n, -1n, sym("type-rec")];
}

/** Construct a rebuilt type pattern CST node tagged `'t18-ty-pat` so the emitter keeps `(: p T)` on one line. */
// local
function xafT18MkTyPatNode(items: unknown, trail: unknown): unknown {
  return [sym("list"), items, trail, -1n, -1n, -1n, sym("t18-ty-pat")];
}

/** Construct a rebuilt binding-form CST node tagged `'t18-bind-form`. */
// local
function xafT18MkBindFormNode(items: unknown, trail: unknown): unknown {
  return [sym("list"), items, trail, -1n, -1n, -1n, sym("t18-bind-form")];
}

/** True when untouched CST list `nd` spans multiple lines and carries no comments or trailing trivia. */
// local
function xafT18MultilineNoCmtP(nd: unknown, src: unknown): boolean {
  const st = xafNodeStart(nd);
  return (
    (st >= 0n)
      ? (
        (!(src === null))
          ? (() => {
            const nl = bytesFindByte(src, st, 10n);
            return (
              al_bool((nl >= 0n)) &&
              (
                al_bool((nl < xafNodeEnd(nd))) &&
                (
                  al_bool((al_at(nd, 2n) === null)) &&
                  al_bool((!(al_truthy(xafAnyP(
                    al_at(nd, 1n),
                    ((it) => {
                      return xafItemHasCmtsP(it);
                    })
                  )))))
                )
              )
            );
          })()
          : null
      )
      : null
  );
}

/**
 * Transform one field pattern item inside `(record ...)`: recurse into `(:k p)`/`(:k :opt p)` sub-patterns
 * and transform `(:k :opt x dflt)` defaults as expressions in enclosing `bound`.
 */
// local
function xafT18XformRecFpat(it: unknown, bound: unknown, flags: unknown): unknown {
  const nd = xafItemNode(it);
  if ((!(al_eq(al_at(nd, 0n), sym("list"))))) {
    return [null, it];
  } else {
    const xs = al_at(nd, 1n);
    const n = xafListLen(xs);
    if (((n === 2n) && (!al_truthy(xafT18OptKwP(xafItemNode(head(tail(xs)))))))) {
      const [chg, p2] = xafT18XformPat(xafItemNode(head(tail(xs))), bound, flags);
      if (al_truthy(chg)) {
        return [true, xafItemWithNode(it, xafMkListNode([head(xs), xafItemWithNode(head(tail(xs)), p2)], al_at(nd, 2n)))];
      } else {
        return [null, it];
      }
    } else if (((n === 3n) && al_truthy(xafT18OptKwP(xafItemNode(head(tail(xs))))))) {
      const [chg, p2] = xafT18XformPat(xafItemNode(nth(2n, xs)), bound, flags);
      if (al_truthy(chg)) {
        return [true, xafItemWithNode(
          it,
          xafMkListNode([head(xs), head(tail(xs)), xafItemWithNode(nth(2n, xs), p2)], al_at(nd, 2n))
        )];
      } else {
        return [null, it];
      }
    } else if (((n === 4n) && al_truthy(xafT18OptKwP(xafItemNode(head(tail(xs))))))) {
      const [chg, d2] = xafXformNode(xafItemNode(nth(3n, xs)), bound, flags);
      if (al_truthy(chg)) {
        return [true, xafItemWithNode(
          it,
          xafMkListNode(
            [head(xs), head(tail(xs)), nth(2n, xs), xafItemWithNode(nth(3n, xs), d2)],
            al_at(nd, 2n)
          )
        )];
      } else {
        return [null, it];
      }
    } else {
      return [null, it];
    }
  }
}

/** Transform every field pattern of a `(record ...)` pattern argument list. */
// local
function xafT18XformRecFpats(args: unknown, bound: unknown, flags: unknown, acc: unknown, anyChg: unknown): unknown {
  if ((args === null)) {
    return [anyChg, reverse(acc)];
  } else {
    const [chg, it2] = xafT18XformRecFpat(head(args), bound, flags);
    return xafT18XformRecFpats(tail(args), bound, flags, cons(it2, acc), (al_truthy(anyChg) ? anyChg : chg));
  }
}

/** Transform a sub-pattern list (for `cons`, `list`, `vec`, `or`, struct, and variant patterns). */
// local
function xafT18XformPatItems(xs: unknown, bound: unknown, flags: unknown, acc: unknown, anyChg: unknown): unknown {
  if ((xs === null)) {
    return [anyChg, reverse(acc)];
  } else {
    const it = head(xs);
    const [chg, nd2] = xafT18XformPat(xafItemNode(it), bound, flags);
    return xafT18XformPatItems(tail(xs), bound, flags, cons((al_truthy(chg) ? xafItemWithNode(it, nd2) : it), acc), (al_truthy(anyChg) ? anyChg : chg));
  }
}

/**
 * Transform a match pattern CST node: wrap long `(record ...)` patterns, keep `(: p T)` on one line,
 * format types inside `(: p T)` via `xaf-xform-type-node`, and format defaults as expressions in enclosing `bound`.
 */
export function xafT18XformPat(patNd: unknown, bound: unknown, flags: unknown): unknown {
  if ((!(al_eq(al_at(patNd, 0n), sym("list"))))) {
    return [null, patNd];
  } else {
    const items = al_at(patNd, 1n);
    if ((items === null)) {
      return [null, patNd];
    } else {
      const hn = xafSymLow(xafItemNode(head(items)));
      const src = (bound.get("__xaf_src__") ?? null);
      if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
        return [null, patNd];
      } else if (al_equal(hn, "record")) {
        const args = tail(items);
        const [chg, args2] = xafT18XformRecFpats(args, bound, flags, null, null);
        const wrapP = (
          (!al_truthy(chg))
            ? (pairp(args) ? (pairp(tail(args)) ? xafNodeOverColP(patNd, src, 88n) : null) : null)
            : null
        );
        if ((al_truthy(chg) || al_truthy(wrapP))) {
          return [true, xafT18MkRecPatNode(cons(head(items), (al_truthy(chg) ? args2 : args)), al_at(patNd, 2n))];
        } else {
          return [null, patNd];
        }
      } else if ((al_equal(hn, ":") && (xafListLen(items) === 3n))) {
        const [chg1, p2] = xafT18XformPat(xafItemNode(head(tail(items))), bound, flags);
        const [chg2, t2] = xafXformTypeNode(xafItemNode(nth(2n, items)), bound, flags);
        const joinP = xafT18MultilineNoCmtP(patNd, src);
        if ((al_truthy(chg1) || al_truthy(chg2) || al_truthy(joinP))) {
          return [true, xafT18MkTyPatNode([
            head(items),
            (al_truthy(chg1) ? xafItemWithNode(head(tail(items)), p2) : head(tail(items))),
            (al_truthy(chg2) ? xafItemWithNode(nth(2n, items), t2) : nth(2n, items))
          ], al_at(patNd, 2n))];
        } else {
          return [null, patNd];
        }
      } else {
        const [chg, subs2] = xafT18XformPatItems(tail(items), bound, flags, null, null);
        if (al_truthy(chg)) {
          return [true, xafMkListNode(cons(head(items), subs2), al_at(patNd, 2n))];
        } else {
          return [null, patNd];
        }
      }
    }
  }
}

/** Transform `if-some`/`when-some` bindings sequentially, returning `(values chg new-bnds-nd final-bound)`. */
// local
function xafT18XformSomeBnds(bndsNd: unknown, bound: unknown, flags: unknown): unknown {
  if ((!(al_eq(al_at(bndsNd, 0n), sym("list")) && pairp(al_at(bndsNd, 1n))))) {
    return [null, bndsNd, bound];
  } else {
    const xs = al_at(bndsNd, 1n);
    const firstNd = xafItemNode(head(xs));
    if (al_truthy(xafIsSymNode(firstNd))) {
      if ((xafListLen(xs) === 2n)) {
        const [chg, e2] = xafXformNode(xafItemNode(head(tail(xs))), bound, flags);
        const b2 = mapPut(bound, al_at(firstNd, 2n), true);
        if (al_truthy(chg)) {
          return [true, xafMkListNode([head(xs), xafItemWithNode(head(tail(xs)), e2)], al_at(bndsNd, 2n)), b2];
        } else {
          return [null, bndsNd, b2];
        }
      } else {
        return [null, bndsNd, bound];
      }
    } else {
      const [chg, xs2, b2] = xafT18XformSomeBndsLoop(xs, bound, flags, null, null);
      if (al_truthy(chg)) {
        return [true, xafMkListNode(xs2, al_at(bndsNd, 2n)), b2];
      } else {
        return [null, bndsNd, b2];
      }
    }
  }
}

/** Helper transforming multi-binding `((x e) ((y T) e2) ...)` sequentially. */
// local
function xafT18XformSomeBndsLoop(xs: unknown, bound: unknown, flags: unknown, acc: unknown, anyChg: unknown): unknown {
  if ((xs === null)) {
    return [anyChg, reverse(acc), bound];
  } else {
    const bi = head(xs);
    const bnd = xafItemNode(bi);
    if ((al_eq(al_at(bnd, 0n), sym("list")) && (xafListLen(al_at(bnd, 1n)) === 2n))) {
      const lhsIt = head(al_at(bnd, 1n));
      const rhsIt = head(tail(al_at(bnd, 1n)));
      const lhsNd = xafItemNode(lhsIt);
      const vname = (al_truthy(xafIsSymNode(lhsNd)) ? al_at(lhsNd, 2n) : ((al_eq(al_at(lhsNd, 0n), sym("list")) && (xafListLen(al_at(lhsNd, 1n)) === 2n)) ? xafSymLow(xafItemNode(head(al_at(lhsNd, 1n)))) : null));
      const [tchg, lhs2] = (
  (al_eq(al_at(lhsNd, 0n), sym("list")) && (xafListLen(al_at(lhsNd, 1n)) === 2n))
    ? (() => {
      const [tc, ty2] = xafXformTypeNode(xafItemNode(head(tail(al_at(lhsNd, 1n)))), bound, flags);
      if (al_truthy(tc)) {
        return [true, xafMkListNode(
          [head(al_at(lhsNd, 1n)), xafItemWithNode(head(tail(al_at(lhsNd, 1n))), ty2)],
          al_at(lhsNd, 2n)
        )];
      } else {
        return [null, lhsNd];
      }
    })()
    : [null, lhsNd]
);
      const [echg, rhs2] = xafXformNode(xafItemNode(rhsIt), bound, flags);
      const chg = (al_truthy(tchg) ? tchg : echg);
      const bi2 = (
        al_truthy(chg)
          ? xafItemWithNode(
            bi,
            xafMkListNode(
              [
                (al_truthy(tchg) ? xafItemWithNode(lhsIt, lhs2) : lhsIt),
                (al_truthy(echg) ? xafItemWithNode(rhsIt, rhs2) : rhsIt)
              ],
              al_at(bnd, 2n)
            )
          )
          : bi
      );
      const b2 = (al_truthy(xafT18ValidBinderP(vname)) ? mapPut(bound, vname, true) : bound);
      return xafT18XformSomeBndsLoop(tail(xs), b2, flags, cons(bi2, acc), (al_truthy(anyChg) ? anyChg : chg));
    } else {
      return xafT18XformSomeBndsLoop(tail(xs), bound, flags, cons(bi, acc), anyChg);
    }
  }
}

/** Transform `if-some`, `when-some`, `if-match`, or `when-match` with exact binder scoping. */
export function xafT18XformForm(nd: unknown, hn: string, items: unknown, bound: unknown, flags: unknown): unknown {
  const n = xafListLen(items);
  const src = (bound.get("__xaf_src__") ?? null);
  if (((al_equal(hn, "if-some") || al_equal(hn, "when-some")) && (n >= 3n))) {
    const isIf = al_equal(hn, "if-some");
    const [chg1, bnds2, b2] = xafT18XformSomeBnds(xafItemNode(head(tail(items))), bound, flags);
    if ((al_truthy(isIf) && (n === 4n))) {
      const [chg2, t2] = xafXformNode(xafItemNode(nth(2n, items)), b2, flags);
      const [chg3, e2] = xafXformNode(xafItemNode(nth(3n, items)), bound, flags);
      const any = (
        al_truthy(chg1)
          ? chg1
          : (al_truthy(chg2) ? chg2 : (al_truthy(chg3) ? chg3 : xafNodeOverColP(nd, src, 80n)))
      );
      if (al_truthy(any)) {
        return [true, xafT18MkBindFormNode([
          head(items),
          (al_truthy(chg1) ? xafItemWithNode(head(tail(items)), bnds2) : head(tail(items))),
          (al_truthy(chg2) ? xafItemWithNode(nth(2n, items), t2) : nth(2n, items)),
          (al_truthy(chg3) ? xafItemWithNode(nth(3n, items), e2) : nth(3n, items))
        ], al_at(nd, 2n))];
      } else {
        return [null, nd];
      }
    } else {
      const [chg2, bd2] = xafXformItems(tail(tail(items)), b2, flags);
      const any = (al_truthy(chg1) ? chg1 : (al_truthy(chg2) ? chg2 : xafNodeOverColP(nd, src, 80n)));
      if (al_truthy(any)) {
        return [true, xafT18MkBindFormNode(cons(
          head(items),
          cons((al_truthy(chg1) ? xafItemWithNode(head(tail(items)), bnds2) : head(tail(items))), bd2)
        ), al_at(nd, 2n))];
      } else {
        return [null, nd];
      }
    }
  } else if (((al_equal(hn, "if-match") || al_equal(hn, "when-match")) && (n >= 4n))) {
    const isIf = al_equal(hn, "if-match");
    const patIt = head(tail(items));
    const patNd = xafItemNode(patIt);
    const b1 = xafBindPatSpecials(patNd, bound);
    const b2 = xafBindPatVars(patNd, b1);
    const [chg1, p2] = xafT18XformPat(patNd, bound, flags);
    const [chg2, e2] = xafXformNode(xafItemNode(nth(2n, items)), bound, flags);
    if ((al_truthy(isIf) && (n === 5n))) {
      const [chg3, t2] = xafXformNode(xafItemNode(nth(3n, items)), b2, flags);
      const [chg4, el2] = xafXformNode(xafItemNode(nth(4n, items)), bound, flags);
      const any = (
        al_truthy(chg1)
          ? chg1
          : (
            al_truthy(chg2)
              ? chg2
              : (al_truthy(chg3) ? chg3 : (al_truthy(chg4) ? chg4 : xafNodeOverColP(nd, src, 80n)))
          )
      );
      if (al_truthy(any)) {
        return [true, xafT18MkBindFormNode([
          head(items),
          (al_truthy(chg1) ? xafItemWithNode(patIt, p2) : patIt),
          (al_truthy(chg2) ? xafItemWithNode(nth(2n, items), e2) : nth(2n, items)),
          (al_truthy(chg3) ? xafItemWithNode(nth(3n, items), t2) : nth(3n, items)),
          (al_truthy(chg4) ? xafItemWithNode(nth(4n, items), el2) : nth(4n, items))
        ], al_at(nd, 2n))];
      } else {
        return [null, nd];
      }
    } else {
      const [chg3, bd2] = xafXformItems(tail(tail(tail(items))), b2, flags);
      const any = (
        al_truthy(chg1)
          ? chg1
          : (al_truthy(chg2) ? chg2 : (al_truthy(chg3) ? chg3 : xafNodeOverColP(nd, src, 80n)))
      );
      if (al_truthy(any)) {
        return [true, xafT18MkBindFormNode(cons(
          head(items),
          cons(
            (al_truthy(chg1) ? xafItemWithNode(patIt, p2) : patIt),
            cons((al_truthy(chg2) ? xafItemWithNode(nth(2n, items), e2) : nth(2n, items)), bd2)
          )
        ), al_at(nd, 2n))];
      } else {
        return [null, nd];
      }
    }
  } else {
    return xafXformCallDefault(nd, items, bound, flags);
  }
}

/** Pretty-print a `(: p T)` type pattern on one line whenever comments permit. */
export function xafT18EmitTyPat(src: unknown, nd: unknown, hdS: unknown, args: unknown, trail: unknown, col: unknown): unknown {
  const inl = (
    ((trail === null) && (!al_truthy(xafHasNl(hdS))))
      ? xafTryEmitInlineArgs(src, args, (col + 1n + al_len(hdS)), -1n, null)
      : null
  );
  if ((!(inl === null))) {
    return ("(" + hdS + inl + ")");
  } else {
    return xafEmitListDefault(src, nd, hdS, args, trail, col);
  }
}

/** Pretty-print `if-some`/`when-some`/`if-match`/`when-match`: inline if <= 80 cols, else header + indented body. */
export function xafT18EmitBindForm(src: unknown, nd: unknown, hdS: unknown, hn: string, args: unknown, trail: unknown, col: unknown): unknown {
  const inl = (
    ((trail === null) && (!al_truthy(xafHasNl(hdS))))
      ? xafTryEmitInlineArgs(src, args, (col + 1n + al_len(hdS)), 79n, null)
      : null
  );
  if (((!(inl === null)) && ((col + 2n + al_len(hdS) + al_len(inl)) <= 80n))) {
    return ("(" + hdS + inl + ")");
  } else if ((al_equal(hn, "if-some") || al_equal(hn, "when-some"))) {
    const a0It = head(args);
    const a0S = (
      (xafItemTriv(a0It) === null)
        ? xafTryEmitItemSingle(src, a0It, (col + 2n + al_len(hdS)), 75n, true)
        : null
    );
    if (((!(a0S === null)) && ((col + 3n + al_len(hdS) + al_len(a0S)) <= 76n))) {
      const restS = xafEmitLinesLoop(src, tail(args), al_wrap((col + 2n)), null);
      return xafEmitClose(("(" + hdS + " " + a0S + "\n" + restS), trail, al_wrap((col + 2n)));
    } else {
      return xafEmitClose(
        ("(" + hdS + "\n" + xafEmitLinesLoop(src, args, al_wrap((col + 2n)), null)),
        trail,
        al_wrap((col + 2n))
      );
    }
  } else {
    const pIt = head(args);
    const eIt = head(tail(args));
    const pCol = (col + 2n + al_len(hdS));
    const pS = ((xafItemTriv(pIt) === null) ? xafTryEmitItemSingle(src, pIt, pCol, 80n, true) : null);
    const eCol = ((pS === null) ? 0n : (col + 3n + al_len(hdS) + al_len(pS)));
    const eS = (
      ((!(pS === null)) &&
        (xafItemTriv(eIt) === null) &&
        (al_len(xafItemEol(pIt)) === 0n) &&
        (!al_truthy(xafHasTrailingLineCmt(pS))))
        ? xafTryEmitItemSingle(src, eIt, eCol, 80n, true)
        : null
    );
    if (((!(eS === null)) && (al_wrap((eCol + al_len(eS))) <= 80n))) {
      const restS = xafEmitLinesLoop(src, tail(tail(args)), al_wrap((col + 2n)), null);
      return xafEmitClose(("(" + hdS + " " + pS + " " + eS + "\n" + restS), trail, al_wrap((col + 2n)));
    } else if (((!(pS === null)) && ((col + 3n + al_len(hdS) + al_len(pS)) <= 76n))) {
      return xafEmitClose(
        ("(" + hdS + " " + pS + "\n" + xafEmitLinesLoop(src, tail(args), al_wrap((col + 2n)), null)),
        trail,
        al_wrap((col + 2n))
      );
    } else {
      return xafEmitClose(
        ("(" + hdS + "\n" + xafEmitLinesLoop(src, args, al_wrap((col + 2n)), null)),
        trail,
        al_wrap((col + 2n))
      );
    }
  }
}

/** Alpha-normalizes record default expressions inside `pat` under enclosing `rmap`, stripping non-default spans. */
export function xafT18DiscAlphaPat(pat: unknown, rmap: unknown, usedOrig: unknown, gcnt: unknown): unknown {
  if ((!(al_eq(al_at(pat, 0n), sym("list"))))) {
    return [xafDiscStripSpans(pat), usedOrig, gcnt];
  } else {
    const items = al_at(pat, 1n);
    if ((items === null)) {
      return [xafDiscStripSpans(pat), usedOrig, gcnt];
    } else {
      const hn = xafSymLow(xafItemNode(head(items)));
      if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
        return [xafDiscStripSpans(pat), usedOrig, gcnt];
      } else if ((al_equal(hn, ":") && (xafListLen(items) === 3n))) {
        const [p2, u1, g1] = xafT18DiscAlphaPat(xafItemNode(head(tail(items))), rmap, usedOrig, gcnt);
        return [xafMkListNode(
          [
            xafMkItem(null, xafDiscStripSpans(xafItemNode(head(items))), ""),
            xafMkItem(null, p2, ""),
            xafMkItem(null, xafDiscStripSpans(xafItemNode(nth(2n, items))), "")
          ],
          null
        ), u1, g1];
      } else if (al_equal(hn, "record")) {
        const [fs2, u1, g1] = xafT18DiscAlphaRecFpats(tail(items), rmap, usedOrig, gcnt, null);
        return [xafMkListNode(cons(xafMkItem(null, xafDiscStripSpans(xafItemNode(head(items))), ""), fs2), null), u1, g1];
      } else {
        const [ss2, u1, g1] = xafT18DiscAlphaPatList(tail(items), rmap, usedOrig, gcnt, null);
        return [xafMkListNode(cons(xafMkItem(null, xafDiscStripSpans(xafItemNode(head(items))), ""), ss2), null), u1, g1];
      }
    }
  }
}

/** Helper alpha-normalizing `(record ...)` field sub-patterns and default expressions. */
// local
function xafT18DiscAlphaRecFpats(args: unknown, rmap: unknown, usedOrig: unknown, gcnt: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return [reverse(acc), usedOrig, gcnt];
  } else {
    const nd = xafItemNode(head(args));
    if ((!(al_eq(al_at(nd, 0n), sym("list"))))) {
      return xafT18DiscAlphaRecFpats(tail(args), rmap, usedOrig, gcnt, cons(xafMkItem(null, xafDiscStripSpans(nd), ""), acc));
    } else {
      const xs = al_at(nd, 1n);
      const n = xafListLen(xs);
      if (((n === 2n) && (!al_truthy(xafT18OptKwP(xafItemNode(head(tail(xs)))))))) {
        const [p2, u1, g1] = xafT18DiscAlphaPat(xafItemNode(head(tail(xs))), rmap, usedOrig, gcnt);
        return xafT18DiscAlphaRecFpats(tail(args), rmap, u1, g1, cons(
          xafMkItem(
            null,
            xafMkListNode(
              [xafMkItem(null, xafDiscStripSpans(xafItemNode(head(xs))), ""), xafMkItem(null, p2, "")],
              null
            ),
            ""
          ),
          acc
        ));
      } else if (((n === 3n) && al_truthy(xafT18OptKwP(xafItemNode(head(tail(xs))))))) {
        const [p2, u1, g1] = xafT18DiscAlphaPat(xafItemNode(nth(2n, xs)), rmap, usedOrig, gcnt);
        return xafT18DiscAlphaRecFpats(tail(args), rmap, u1, g1, cons(
          xafMkItem(
            null,
            xafMkListNode(
              [
                xafMkItem(null, xafDiscStripSpans(xafItemNode(head(xs))), ""),
                xafMkItem(null, xafDiscStripSpans(xafItemNode(head(tail(xs)))), ""),
                xafMkItem(null, p2, "")
              ],
              null
            ),
            ""
          ),
          acc
        ));
      } else if (((n === 4n) && al_truthy(xafT18OptKwP(xafItemNode(head(tail(xs))))))) {
        const [d2, u1, g1] = xafDiscAlphaNode(xafItemNode(nth(3n, xs)), rmap, usedOrig, gcnt);
        return xafT18DiscAlphaRecFpats(tail(args), rmap, u1, g1, cons(
          xafMkItem(
            null,
            xafMkListNode(
              [
                xafMkItem(null, xafDiscStripSpans(xafItemNode(head(xs))), ""),
                xafMkItem(null, xafDiscStripSpans(xafItemNode(head(tail(xs)))), ""),
                xafMkItem(null, xafDiscStripSpans(xafItemNode(nth(2n, xs))), ""),
                xafMkItem(null, d2, "")
              ],
              null
            ),
            ""
          ),
          acc
        ));
      } else {
        return xafT18DiscAlphaRecFpats(tail(args), rmap, usedOrig, gcnt, cons(xafMkItem(null, xafDiscStripSpans(nd), ""), acc));
      }
    }
  }
}

/** Helper mapping `xaf-t18-disc-alpha-pat` over a sub-pattern item list. */
// local
function xafT18DiscAlphaPatList(xs: unknown, rmap: unknown, usedOrig: unknown, gcnt: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return [reverse(acc), usedOrig, gcnt];
  } else {
    const [p2, u1, g1] = xafT18DiscAlphaPat(xafItemNode(head(xs)), rmap, usedOrig, gcnt);
    return xafT18DiscAlphaPatList(tail(xs), rmap, u1, g1, cons(xafMkItem(null, p2, ""), acc));
  }
}

/** Collects default-expression CST items inside `pat-nd` for discovery DFS pushing under enclosing `bound`. */
export function xafT18PatDfltItems(patNd: unknown, acc: unknown): unknown {
  if ((!(al_eq(al_at(patNd, 0n), sym("list"))))) {
    return acc;
  } else {
    const items = al_at(patNd, 1n);
    if ((items === null)) {
      return acc;
    } else {
      const hn = xafSymLow(xafItemNode(head(items)));
      if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
        return acc;
      } else if ((al_equal(hn, ":") && (xafListLen(items) === 3n))) {
        return xafT18PatDfltItems(xafItemNode(head(tail(items))), acc);
      } else if (al_equal(hn, "record")) {
        return xafT18RecDfltItems(tail(items), acc);
      } else {
        return xafT18PatListDfltItems(tail(items), acc);
      }
    }
  }
}

/** Helper collecting default-expression items from `(record ...)` fields. */
// local
function xafT18RecDfltItems(args: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return acc;
  } else {
    const nd = xafItemNode(head(args));
    return xafT18RecDfltItems(tail(args), (
      (!(al_eq(al_at(nd, 0n), sym("list"))))
        ? acc
        : (() => {
          const xs = al_at(nd, 1n);
          const n = xafListLen(xs);
          if (((n === 2n) && (!al_truthy(xafT18OptKwP(xafItemNode(head(tail(xs)))))))) {
            return xafT18PatDfltItems(xafItemNode(head(tail(xs))), acc);
          } else if (((n === 3n) && al_truthy(xafT18OptKwP(xafItemNode(head(tail(xs))))))) {
            return xafT18PatDfltItems(xafItemNode(nth(2n, xs)), acc);
          } else if (((n === 4n) && al_truthy(xafT18OptKwP(xafItemNode(head(tail(xs))))))) {
            return cons(nth(3n, xs), acc);
          } else {
            return acc;
          }
        })()
    ));
  }
}

/** Helper collecting default-expression items across sub-patterns. */
// local
function xafT18PatListDfltItems(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xafT18PatListDfltItems(tail(xs), xafT18PatDfltItems(xafItemNode(head(xs)), acc));
  }
}

/** Extracts template holes from record default expressions inside `tpat`/`npat` under enclosing `cur-b`. */
export function xafT18DiscExtractPat(tpat: unknown, npat: unknown, gsMap: unknown, curB: unknown, hmap: unknown): unknown {
  const tds = reverse(xafT18PatDfltItems(tpat, null));
  const nds = reverse(xafT18PatDfltItems(npat, null));
  if ((!(xafListLen(tds) === xafListLen(nds)))) {
    return [null, null];
  } else {
    return xafDiscExtractItems(tds, nds, gsMap, curB, hmap);
  }
}

/** Alpha-normalizes `if-some`/`when-some`/`if-match`/`when-match` in `xaf-disc-alpha-node`. */
export function xafT18DiscAlphaForm(hn: string, items: unknown, rmap: unknown, usedOrig: unknown, gcnt: unknown): unknown {
  const n = xafListLen(items);
  const hdIt = xafMkItem(null, xafDiscStripSpans(xafItemNode(head(items))), "");
  if (((al_equal(hn, "if-some") || al_equal(hn, "when-some")) &&
    (n >= 3n) &&
    al_eq(al_at(xafItemNode(head(tail(items))), 0n), sym("list")))) {
    const isIf = al_equal(hn, "if-some");
    const bxs = al_at(xafItemNode(head(tail(items))), 1n);
    const isSingle = (
      pairp(bxs)
        ? (al_truthy(xafIsSymNode(xafItemNode(head(bxs)))) ? al_bool((xafListLen(bxs) === 2n)) : null)
        : null
    );
    const normBxs = (al_truthy(isSingle) ? [head(tail(items))] : bxs);
    const [b2, r2, u1, g1] = xafDiscAlphaLetBnds(normBxs, rmap, rmap, usedOrig, gcnt, true, null);
    const bItem = (al_truthy(isSingle) ? head(b2) : xafMkItem(null, xafMkListNode(b2, null), ""));
    if ((al_truthy(isIf) && (n === 4n))) {
      const [t2, u2, g2] = xafDiscAlphaNode(xafItemNode(nth(2n, items)), r2, u1, g1);
      const [e2, u3, g3] = xafDiscAlphaNode(xafItemNode(nth(3n, items)), rmap, u2, g2);
      return [xafMkListNode([hdIt, bItem, xafMkItem(null, t2, ""), xafMkItem(null, e2, "")], null), u3, g3];
    } else {
      const [bd2, u2, g2] = xafDiscAlphaItems(tail(tail(items)), r2, u1, g1, null);
      return [xafMkListNode(cons(hdIt, cons(bItem, bd2)), null), u2, g2];
    }
  } else if (((al_equal(hn, "if-match") || al_equal(hn, "when-match")) && (n >= 4n))) {
    const isIf = al_equal(hn, "if-match");
    const pat = xafItemNode(head(tail(items)));
    const rmap2 = xafDiscDelPatVars(pat, rmap);
    const [p2, u0, g0] = xafT18DiscAlphaPat(pat, rmap, usedOrig, gcnt);
    const [s2, u1, g1] = xafDiscAlphaNode(xafItemNode(nth(2n, items)), rmap, u0, g0);
    if ((al_truthy(isIf) && (n === 5n))) {
      const [t2, u2, g2] = xafDiscAlphaNode(xafItemNode(nth(3n, items)), rmap2, u1, g1);
      const [el2, u3, g3] = xafDiscAlphaNode(xafItemNode(nth(4n, items)), rmap, u2, g2);
      return [xafMkListNode(
        [
          hdIt,
          xafMkItem(null, p2, ""),
          xafMkItem(null, s2, ""),
          xafMkItem(null, t2, ""),
          xafMkItem(null, el2, "")
        ],
        null
      ), u3, g3];
    } else {
      const [bd2, u2, g2] = xafDiscAlphaItems(tail(tail(tail(items))), rmap2, u1, g1, null);
      return [xafMkListNode(cons(hdIt, cons(xafMkItem(null, p2, ""), cons(xafMkItem(null, s2, ""), bd2))), null), u2, g2];
    }
  } else {
    const [xs2, u1, g1] = xafDiscAlphaItems(items, rmap, usedOrig, gcnt, null);
    return [xafMkListNode(xs2, null), u1, g1];
  }
}

/** Pushes discovery DFS frames for `if-some`/`when-some`/`if-match`/`when-match` with exact binder scoping. */
export function xafT18DiscPushForm(hn: string, items: unknown, bound: unknown, fctx: unknown, rem1: unknown): unknown {
  const n = xafListLen(items);
  if (((al_equal(hn, "if-some") || al_equal(hn, "when-some")) &&
    (n >= 3n) &&
    al_eq(al_at(xafItemNode(head(tail(items))), 0n), sym("list")))) {
    const isIf = al_equal(hn, "if-some");
    const bxs = al_at(xafItemNode(head(tail(items))), 1n);
    const isSingle = (
      pairp(bxs)
        ? (al_truthy(xafIsSymNode(xafItemNode(head(bxs)))) ? al_bool((xafListLen(bxs) === 2n)) : null)
        : null
    );
    const normBxs = (al_truthy(isSingle) ? [head(tail(items))] : bxs);
    const [rhsPairs, nb] = xafDiscPrepLetBnds(normBxs, bound, bound, true, null);
    const s0 = (
      (al_truthy(isIf) && (n === 4n))
        ? cons([sym("enter"), xafItemNode(nth(3n, items)), bound, fctx], rem1)
        : rem1
    );
    const s1 = (
      (al_truthy(isIf) && (n === 4n))
        ? cons([sym("enter"), xafItemNode(nth(2n, items)), nb, fctx], s0)
        : xafDiscPushItems(tail(tail(items)), nb, fctx, s0)
    );
    return xafDiscPushPairsRev(reverse(rhsPairs), fctx, s1);
  } else if (((al_equal(hn, "if-match") || al_equal(hn, "when-match")) && (n >= 4n))) {
    const isIf = al_equal(hn, "if-match");
    const patNd = xafItemNode(head(tail(items)));
    const b1 = xafBindPatSpecials(patNd, bound);
    const b2 = xafBindPatVars(patNd, b1);
    const dflts = reverse(xafT18PatDfltItems(patNd, null));
    const s0 = (
      (al_truthy(isIf) && (n === 5n))
        ? cons([sym("enter"), xafItemNode(nth(4n, items)), bound, fctx], rem1)
        : rem1
    );
    const __th_1 = (
      (al_truthy(isIf) && (n === 5n))
        ? cons([sym("enter"), xafItemNode(nth(3n, items)), b2, fctx], s0)
        : xafDiscPushItems(tail(tail(tail(items))), b2, fctx, s0)
    );
    const __th_2 = xafDiscPushItems(dflts, bound, fctx, __th_1);
    return cons([sym("enter"), xafItemNode(nth(2n, items)), bound, fctx], __th_2);
  } else {
    return xafDiscPushItems(tail(items), bound, fctx, rem1);
  }
}

/** Extracts template holes for `if-some`/`when-some`/`if-match`/`when-match` in `xaf-disc-extract-holes`. */
export function xafT18DiscExtractForm(thn: string, tits: unknown, nits: unknown, gsMap: unknown, curB: unknown, hmap: unknown): unknown {
  const n = xafListLen(tits);
  if (((al_equal(thn, "if-some") || al_equal(thn, "when-some")) &&
    (n >= 3n) &&
    al_eq(al_at(xafItemNode(head(tail(tits))), 0n), sym("list")) &&
    al_eq(al_at(xafItemNode(head(tail(nits))), 0n), sym("list")))) {
    const isIf = al_equal(thn, "if-some");
    const tbxs = al_at(xafItemNode(head(tail(tits))), 1n);
    const nbxs = al_at(xafItemNode(head(tail(nits))), 1n);
    const isSingle = (
      pairp(nbxs)
        ? (al_truthy(xafIsSymNode(xafItemNode(head(nbxs)))) ? al_bool((xafListLen(nbxs) === 2n)) : null)
        : null
    );
    const tn = (al_truthy(isSingle) ? [head(tail(tits))] : tbxs);
    const nn = (al_truthy(isSingle) ? [head(tail(nits))] : nbxs);
    const [okb, hm1, gs2, b2] = xafDiscExtractLetBnds(tn, nn, gsMap, curB, curB, true, gsMap, hmap);
    if ((okb === null)) {
      return [null, null];
    } else if ((al_truthy(isIf) && (n === 4n))) {
      const [okt, hm2] = xafDiscExtractHoles(xafItemNode(nth(2n, tits)), xafItemNode(nth(2n, nits)), gs2, b2, hm1);
      if ((okt === null)) {
        return [null, null];
      } else {
        return xafDiscExtractHoles(xafItemNode(nth(3n, tits)), xafItemNode(nth(3n, nits)), gsMap, curB, hm2);
      }
    } else {
      return xafDiscExtractItems(tail(tail(tits)), tail(tail(nits)), gs2, b2, hm1);
    }
  } else if (((al_equal(thn, "if-match") || al_equal(thn, "when-match")) && (n >= 4n))) {
    const isIf = al_equal(thn, "if-match");
    const tpat = xafItemNode(head(tail(tits)));
    const npat = xafItemNode(head(tail(nits)));
    const b2 = xafBindPatVars(npat, curB);
    const [okp, hm0] = xafT18DiscExtractPat(tpat, npat, gsMap, curB, hmap);
    if ((okp === null)) {
      return [null, null];
    } else {
      const [oks, hm1] = xafDiscExtractHoles(xafItemNode(nth(2n, tits)), xafItemNode(nth(2n, nits)), gsMap, curB, hm0);
      if ((oks === null)) {
        return [null, null];
      } else if ((al_truthy(isIf) && (n === 5n))) {
        const [okt, hm2] = xafDiscExtractHoles(xafItemNode(nth(3n, tits)), xafItemNode(nth(3n, nits)), gsMap, b2, hm1);
        if ((okt === null)) {
          return [null, null];
        } else {
          return xafDiscExtractHoles(xafItemNode(nth(4n, tits)), xafItemNode(nth(4n, nits)), gsMap, curB, hm2);
        }
      } else {
        return xafDiscExtractItems(tail(tail(tail(tits))), tail(tail(tail(nits))), gsMap, b2, hm1);
      }
    }
  } else {
    return xafDiscExtractItems(tits, nits, gsMap, curB, hmap);
  }
}

/**
 * Self-test part 1: record patterns (inline when <= 88 cols, wrapped one field per line when long),
 * `(: p T)` kept on one line, and idempotence on Contract Section 7 examples.
 */
// local
/** @caps (!io !fs !exec) */
function xafStT18Patterns(): unknown {
  const all = [true, true, true, true, null, null];
  return xafAllPass(
    xafStUnchanged(
      "t18-contract-examples-idempotent",
      ("(type Req (record (:method str) (:path str) (:timeout :opt i64)))\n" + "(def route ((q Req)) -> i64\n" + "  (match q\n" + "    ((record (:method \"GET\") (:path p) (:timeout :opt tmo 5000)) (+ (len p) tmo))\n" + "    ((record (:method m) (:path _) (:timeout :opt _)) (len m))))\n" + "(def describe (v)\n" + "  (match v\n" + "    (nil 0)\n" + "    ((: n i64) n)\n" + "    ((: s str) (len s))\n" + "    ((record (:path p) &open) (len p))))\n"),
      all
    ),
    xafStCase(
      "t18-long-record-pattern-wraps-one-per-line",
      ("(def handle (req)\n" + "  (match req\n" + "    ((record (:method \"POST\") (:path p) (:host) (:timeout :opt tmo 5000) (:retries :opt r 3) &open)\n" + "     (list p host tmo r))))\n"),
      ("(def handle (req)\n" + "  (match req\n" + "    ((record\n" + "       (:method \"POST\")\n" + "       (:path p)\n" + "       (:host)\n" + "       (:timeout :opt tmo 5000)\n" + "       (:retries :opt r 3)\n" + "       &open)\n" + "      (list p host tmo r))))\n"),
      all
    ),
    xafStCase(
      "t18-type-pattern-joins-one-line",
      ("(def classify (v)\n" + "  (match v\n" + "    ((:\n" + "       n\n" + "       i64)\n" + "     n)))\n"),
      ("(def classify (v)\n" + "  (match v\n" + "    ((: n i64) n)))\n"),
      all
    ),
    xafStCase(
      "t18-record-default-formatted-as-expr",
      ("(def dflt-fmt (v a b c)\n" + "  (match v\n" + "    ((record (:a x) (:b :opt y (and (and a b) c))) (list x y))))\n"),
      ("(def dflt-fmt (v a b c)\n" + "  (match v\n" + "    ((record (:a x) (:b :opt y (and a b c))) (list x y))))\n"),
      all
    ),
    xafStCase(
      "t18-long-if-some-and-if-match-wrap",
      ("(def long-forms (v a b)\n" + "  (if-some ((first-val (compute-first a)) (second-val (compute-second first-val b))) (combine first-val second-val) (fallback-value a b))\n" + "  (if-match (record (:method \"GET\") (:path p) (:timeout :opt tmo 5000)) v (+ (len p) tmo) -1))\n"),
      ("(def long-forms (v a b)\n" + "  (if-some\n" + "    ((first-val (compute-first a)) (second-val (compute-second first-val b)))\n" + "    (combine first-val second-val)\n" + "    (fallback-value a b))\n" + "  (if-match (record (:method \"GET\") (:path p) (:timeout :opt tmo 5000)) v\n" + "    (+ (len p) tmo)\n" + "    -1))\n"),
      all
    )
  );
}

/** Boolean self-test assertion printing PASS/FAIL like `xaf-st-case`. */
// local
/** @caps !io */
function xafStT18Bool(name: string, ok: boolean, msg: string): boolean {
  if (al_truthy(ok)) {
    print(("  [PASS] " + name));
    return true;
  } else {
    print(("  [FAIL] " + name + ": " + msg));
    return null;
  }
}

/** Self-test part 2: if-some, when-some, if-match, when-match formatting, ->> bad heads, and discovery binders. */
// local
/** @caps (!io !fs !exec) */
function xafStT18FormsAndDiscovery(): unknown {
  const all = [true, true, true, true, null, null];
  return xafAllPass(
    xafStUnchanged(
      "t18-binding-forms-inline-and-multiline",
      ("(def g (v)\n" + "  (if-match (record (:a (: x i64)) &open) v (* x 2) -1))\n" + "(def h (a b)\n" + "  (if-some ((x a) (y (+ x b))) (list x y) 'none))\n" + "(def w1 (a)\n" + "  (when-some (x a)\n" + "    (print x)\n" + "    (+ x 1)))\n" + "(def w2 (v)\n" + "  (when-match (record (:host) &open) v\n" + "    (print host)\n" + "    (len host)))\n"),
      all
    ),
    xafStT18Bool("t18-thread-bad-heads-include-four-forms", (
      al_truthy(xafThreadBadHeadP("if-some"))
        ? (
          al_truthy(xafThreadBadHeadP("when-some"))
            ? (al_truthy(xafThreadBadHeadP("if-match")) ? xafThreadBadHeadP("when-match") : null)
            : null
        )
        : null
    ), "if-some/when-some/if-match/when-match rejected as ->> heads"),
    xafStT18Bool("t18-binder-discovery-puns-types-defaults", (() => {
      const [_ok1, its1, _tr1] = xafParseCst("(record (:host) (:port p) (:tmo :opt tmo (+ z 1)) &open)");
      const [_ok2, its2, _tr2] = xafParseCst("(: x (or i64 str))");
      const pnd = xafItemNode(head(its1));
      const b = xafBindPatVars(pnd, new Map());
      const pnd2 = xafItemNode(head(its2));
      const b2 = xafBindPatVars(pnd2, new Map());
      const dflts = xafT18PatDfltItems(pnd, null);
      return (
        al_bool(b.has("host")) &&
        (
          al_bool(b.has("p")) &&
          (
            al_bool(b.has("tmo")) &&
            (
              al_bool((!b.has(":host"))) &&
              (
                al_bool((!b.has("z"))) &&
                (
                  al_bool((!b.has("&open"))) &&
                  (
                    al_bool(b2.has("x")) &&
                    (
                      al_bool((!b2.has("i64"))) &&
                      (al_bool((!b2.has("str"))) && (al_bool((!b2.has("or"))) && al_bool((xafListLen(dflts) === 1n))))
                    )
                  )
                )
              )
            )
          )
        )
      );
    })(), "record puns/binders discovered, types/keys/defaults excluded, default item found"),
    xafStUnchanged(
      "t18-pun-shadows-and-or-no-bogus-flatten",
      ("(def f (v)\n" + "  (match v\n" + "    ((record (:and)) (and (and 1 2) 3))))\n"),
      all
    ),
    xafStUnchanged(
      "t18-fold-record-pun-shadows-import-blocked",
      ("(module foo (export bar) (def bar () -> i64 999))\n" + "(import foo)\n" + "(defmacro match-bar (x b)\n" + "  `(match ,x\n" + "     ((record (:bar)) ,b)))\n" + "(def main (r)\n" + "  (match r\n" + "    ((record (:bar)) (+ bar 1))))\n"),
      [true, true, true, true, true, null]
    ),
    xafStCmtOk(
      "t18-if-when-match-pattern-eol-comment-preserved",
      ("(def f1 ((v any)) -> i64\n" + "  (if-match (Some x) ; pattern comment\n" + "    v\n" + "    (let ((a 1)) (let ((b 2)) (+ x a b)))\n" + "    0))\n" + "(def f2 ((v any)) -> i64\n" + "  (when-match (Some x) ; pattern comment\n" + "    v\n" + "    (let ((a 1)) (let ((b 2)) (+ x a b)))\n" + "    99))\n"),
      all
    ),
    xafStT18Bool("t18-disc-alpha-default-uses-outer-binder", (() => {
      const [_ok, its, _tr] = xafParseCst("(let ((a 1)) (match v ((record (:a) (:b :opt b (+ a 1))) (+ a b))))");
      const nd = xafItemNode(head(its));
      const an = xafDiscAlphaNorm(nd, null);
      const out = xafEmitNode("", an, 0n);
      return (
        al_bool((!(al_equal(out, "")))) &&
        (
          al_bool((stringFind(out, "(:b :opt b (+ v0# 1))", 0n) >= 0n)) &&
          al_bool((stringFind(out, "(+ a b)", 0n) >= 0n))
        )
      );
    })(), "default (+ a 1) renames outer a -> v0# while body (+ a b) keeps pun-shadowed a")
  );
}

/** Master Wave-T18 self-test entry point called from `xaf-run-self-test`. */
/** @caps (!io !fs !exec) */
export function xafRunWaveT18SelfTests(): unknown {
  return xafAllPass(xafStT18Patterns(), xafStT18FormsAndDiscovery());
}

