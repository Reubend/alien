// [Alien pure view (ts) | 24 fns, 0 structs | 4 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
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
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** True when `hn` names a structural record type head (`record` or `!record`). */
export function xafT15RecordHeadP(hn: unknown): boolean {
  return (al_equal(hn, "record") || al_equal(hn, "!record"));
}

/** True when `s` is a keyword symbol name (`:foo`, length >= 2). */
export function xafT15KwSymP(s: unknown): boolean {
  return (stringp(s) && (al_bool((al_len(s) > 1n)) && al_bool((al_at(s, 0n) === 58n))));
}

/** True when `nd` is an associated type entry `(:type Name ...)` inside a `trait` or `impl`. */
export function xafT15AssocEntryP(nd: unknown): boolean {
  return (
    al_eq(al_at(nd, 0n), sym("list")) &&
    (pairp(al_at(nd, 1n)) && al_equal(xafSymLow(xafItemNode(head(al_at(nd, 1n)))), ":type"))
  );
}

/** Lowercase associated type member name declared by `(:type Name ...)`, or nil. */
export function xafT15AssocMemberName(nd: unknown): unknown {
  if ((al_truthy(xafT15AssocEntryP(nd)) && pairp(tail(al_at(nd, 1n))))) {
    return xafSymLow(xafItemNode(head(tail(al_at(nd, 1n)))));
  } else {
    return null;
  }
}

/** Collect bare lowercase type variable names from a list of symbol items into a map. */
// local
function xafT15BareTyvarSet(items: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return acc;
  } else if (al_truthy(xafImplTyvarSymP(xafItemNode(head(items))))) {
    return xafT15BareTyvarSet(tail(items), mapPut(acc, xafSymLow(xafItemNode(head(items))), true));
  } else {
    return null;
  }
}

/** True when any CST node under `nd` mentions a symbol present in `vset`. */
// local
function xafT15NodeUsesVarP(nd: unknown, vset: unknown): boolean {
  if (al_truthy(xafIsSymNode(nd))) {
    return al_bool(vset.has(al_at(nd, 2n)));
  } else if (al_eq(al_at(nd, 0n), sym("list"))) {
    return xafAnyP(
      al_at(nd, 1n),
      ((it) => {
        return xafT15NodeUsesVarP(xafItemNode(it), vset);
      })
    );
  } else {
    return null;
  }
}

/**
 * Shared parameterized-impl header predicate (Section 2.2): `a1` must be a list whose head is neither a
 * defun head nor a keyword (`:type`), and `a0` must be a constraint list `((a T) ...)` / `(a)` or bare
 * tyvar list `(a b ...)` whose variables appear in an N-ary trait target `a1`.
 */
export function xafT15PimplHdrP(a0: readonly unknown[], a1: readonly unknown[]): boolean {
  return (
    al_eq(al_at(a1, 0n), sym("list"))
      ? (
        pairp(al_at(a1, 1n))
          ? (
            pairp(tail(al_at(a1, 1n)))
              ? (() => {
                const h1 = xafSymLow(xafItemNode(head(al_at(a1, 1n))));
                return (
                  (!(h1 === null))
                    ? (
                      (!al_truthy(xafDefunHeadP(h1)))
                        ? (
                          (!al_truthy(xafT15KwSymP(h1)))
                            ? al_or(
                              xafT18bImplPrefixP(a0),
                              () => al_or(
                                xafImplConsShapeP(a0),
                                () => (
                                  al_eq(al_at(a0, 0n), sym("list"))
                                    ? (
                                      pairp(al_at(a0, 1n))
                                        ? (
                                          pairp(tail(al_at(a0, 1n)))
                                            ? (() => {
                                              const vset = xafT15BareTyvarSet(al_at(a0, 1n), new Map());
                                              return (
                                                (!(vset === null))
                                                  ? xafAnyP(
                                                    tail(al_at(a1, 1n)),
                                                    ((it) => {
                                                      return xafT15NodeUsesVarP(xafItemNode(it), vset);
                                                    })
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
                              )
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
  );
}

/**
 * True when a trait or impl form is N-ary (>= 2 type arguments) or carries `:type` associated-type entries,
 * preventing macro folding inside its members while preserving Wave-T11 unary folding behavior.
 */
export function xafT15NoFoldTraitImplP(hn: string, hdr: readonly (readonly unknown[])[], members: readonly (readonly unknown[])[]): boolean {
  return al_or(
    xafAnyP(
      members,
      ((it) => {
        return xafT15AssocEntryP(xafItemNode(it));
      })
    ),
    () => (() => {
      const appIt = ((al_equal(hn, "impl") && pairp(tail(hdr))) ? head(tail(hdr)) : head(hdr));
      const appNd = xafItemNode(appIt);
      return (al_eq(al_at(appNd, 0n), sym("list")) && al_bool((xafListLen(al_at(appNd, 1n)) >= 3n)));
    })()
  );
}

/** Return a copy of `flags` with macro folding (slots 4 and 5) disabled for protected Wave-T15 trait/impl bodies. */
export function xafT15FlagsNoFold(flags: readonly unknown[]): readonly unknown[] {
  return [al_at(flags, 0n), al_at(flags, 1n), al_at(flags, 2n), al_at(flags, 3n), null, null];
}

/** Construct a rebuilt record type CST list node tagged `'type-rec` so the emitter formats it with record layout. */
// local
function xafT15MkRecNode(items: unknown, trail: unknown): unknown {
  return [sym("list"), items, trail, -1n, -1n, -1n, sym("type-rec")];
}

/** Construct a rebuilt generic header CST list node tagged `'t15-where-hdr` so the emitter wraps `:where` clauses. */
// local
function xafT15MkWhereHdrNode(items: unknown, trail: unknown): unknown {
  return [sym("list"), items, trail, -1n, -1n, -1n, sym("t15-where-hdr")];
}

/** Transform one field entry `(:k T)` or `(:k :opt T)` inside a `(record ...)` type node. */
// local
function xafT15XformRecField(it: unknown, bound: unknown, flags: unknown): unknown {
  const nd = xafItemNode(it);
  if ((!(al_eq(al_at(nd, 0n), sym("list"))))) {
    return [null, it];
  } else {
    const xs = al_at(nd, 1n);
    if (((xafListLen(xs) === 2n) && al_truthy(xafT15KwSymP(xafSymLow(xafItemNode(head(xs))))))) {
      const [chg, ty2] = xafXformTypeNode(xafItemNode(head(tail(xs))), bound, flags);
      if (al_truthy(chg)) {
        return [true, xafItemWithNode(it, xafMkListNode([head(xs), xafItemWithNode(head(tail(xs)), ty2)], al_at(nd, 2n)))];
      } else {
        return [null, it];
      }
    } else if (((xafListLen(xs) === 3n) &&
      al_truthy(xafT15KwSymP(xafSymLow(xafItemNode(head(xs))))) &&
      al_equal(xafSymLow(xafItemNode(head(tail(xs)))), ":opt"))) {
      const [chg, ty2] = xafXformTypeNode(xafItemNode(nth(2n, xs)), bound, flags);
      if (al_truthy(chg)) {
        return [true, xafItemWithNode(
          it,
          xafMkListNode([head(xs), head(tail(xs)), xafItemWithNode(nth(2n, xs), ty2)], al_at(nd, 2n))
        )];
      } else {
        return [null, it];
      }
    } else {
      return [null, it];
    }
  }
}

/** Transform every field entry of a `(record ...)` or `(!record ...)` argument list. */
// local
function xafT15XformRecArgs(args: unknown, bound: unknown, flags: unknown, acc: unknown, anyChg: unknown): unknown {
  if ((args === null)) {
    return [anyChg, reverse(acc)];
  } else {
    const [chg, it2] = xafT15XformRecField(head(args), bound, flags);
    return xafT15XformRecArgs(tail(args), bound, flags, cons(it2, acc), (al_truthy(anyChg) ? anyChg : chg));
  }
}

/** Transform a `(record ...)` or `(!record ...)` type node, wrapping multi-field forms that exceed 88 columns. */
export function xafT15XformRecordType(nd: unknown, items: unknown, bound: unknown, flags: unknown, src: unknown): unknown {
  const hdIt = head(items);
  const args = tail(items);
  const [chg, args2] = xafT15XformRecArgs(args, bound, flags, null, null);
  const newArgs = (al_truthy(chg) ? args2 : args);
  const wrapP = (
    (!al_truthy(chg))
      ? (pairp(args) ? (pairp(tail(args)) ? xafNodeOverColP(nd, src, 88n) : null) : null)
      : null
  );
  if ((al_truthy(chg) || al_truthy(wrapP))) {
    return [true, xafT15MkRecNode(cons(hdIt, newArgs), al_at(nd, 2n))];
  } else {
    return [null, nd];
  }
}

/** Split a generic header item list at `:where`, returning `(values before where-it constraints)`. */
export function xafT15SplitWhere(items: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return [reverse(acc), null, null];
  } else if (al_equal(xafSymLow(xafItemNode(head(items))), ":where")) {
    return [reverse(acc), head(items), tail(items)];
  } else {
    return xafT15SplitWhere(tail(items), cons(head(items), acc));
  }
}

/** Tag a generic `def` header containing `:where` when its single-line span exceeds 80 columns so `:where` wraps. */
export function xafT15XformWhereHdr(hdrNd: unknown, bound: unknown): unknown {
  if ((!(al_eq(al_at(hdrNd, 0n), sym("list")) && pairp(al_at(hdrNd, 1n))))) {
    return [null, hdrNd];
  } else {
    const [pre, wIt, ctrs] = xafT15SplitWhere(al_at(hdrNd, 1n), null);
    if ((pairp(pre) &&
      (!(wIt === null)) &&
      pairp(ctrs) &&
      (al_truthy(xafNodeOverColP(hdrNd, (bound.get("__xaf_src__") ?? null), 80n)) ||
        al_truthy(xafT18bTraitHdrChangeP(ctrs, bound))))) {
      return [true, xafT15MkWhereHdrNode(al_at(hdrNd, 1n), al_at(hdrNd, 2n))];
    } else {
      return [null, hdrNd];
    }
  }
}

/** Emit record field lines at `fcol`, keeping `&open` and an optional row variable `r` together on the final line. */
// local
function xafT15EmitRecLines(src: unknown, args: unknown, fcol: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return stringJoin(reverse(acc), "\n");
  } else {
    const it = head(args);
    const rem = tail(args);
    const hn = xafSymLow(xafItemNode(it));
    if ((al_equal(hn, "&open") &&
      pairp(rem) &&
      (tail(rem) === null) &&
      (al_len(xafItemEol(it)) === 0n) &&
      (xafItemTriv(head(rem)) === null))) {
      const tr = xafEmitTriv(xafItemTriv(it), fcol, null);
      const aS = xafEmitItemBody(src, it, fcol);
      const rS = xafEmitItemBody(src, head(rem), al_wrap((fcol + al_wrap((al_len(aS) + 1n)))));
      return xafT15EmitRecLines(src, null, fcol, cons((tr + xafSpaces(fcol) + aS + " " + rS), acc));
    } else {
      const tr = xafEmitTriv(xafItemTriv(it), fcol, null);
      const bs = xafEmitItemBody(src, it, fcol);
      return xafT15EmitRecLines(src, rem, fcol, cons((tr + xafSpaces(fcol) + bs), acc));
    }
  }
}

/** Pretty-print a `(record ...)` or `(!record ...)` node inline when <= 88 columns, else one field per line. */
export function xafT15EmitRecord(src: unknown, nd: unknown, hdS: unknown, args: unknown, trail: unknown, col: unknown): unknown {
  const inl = (
    ((trail === null) && (!al_truthy(xafHasNl(hdS))))
      ? xafTryEmitInlineArgs(src, args, (col + 1n + al_len(hdS)), 87n, null)
      : null
  );
  if (((!(inl === null)) && ((col + 2n + al_len(hdS) + al_len(inl)) <= 88n))) {
    return ("(" + hdS + inl + ")");
  } else if ((args === null)) {
    return xafEmitClose(("(" + hdS), trail, al_wrap((col + 2n)));
  } else {
    return xafEmitClose(
      ("(" + hdS + "\n" + xafT15EmitRecLines(src, args, al_wrap((col + 2n)), null)),
      trail,
      al_wrap((col + 2n))
    );
  }
}

/** Emit `:where` constraints one per line aligned at `ccol`. */
// local
function xafT15EmitWhereCtrs(src: unknown, ctrs: unknown, ccol: unknown, acc: unknown): unknown {
  if ((ctrs === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const it = head(ctrs);
    const tr = xafEmitTriv(xafItemTriv(it), ccol, null);
    const bs = xafT18bEmitTraitHdrItem(src, it, ccol);
    return xafT15EmitWhereCtrs(src, tail(ctrs), ccol, cons(("\n" + tr + xafSpaces(ccol) + bs), acc));
  }
}

/**
 * Pretty-print a generic `def` header `(name tp ... :where c1 c2 ...)` inline when <= 80 cols, else one
 * constraint per line aligned under the first constraint.
 */
export function xafT15EmitWhereHdr(src: unknown, nd: unknown, col: unknown): unknown {
  const items = al_at(nd, 1n);
  const trail = al_at(nd, 2n);
  const flat = xafT18bFlatEffectHeader(src, nd, col);
  const inl = ((trail === null) ? xafTryEmitInlineArgs(src, items, al_wrap((col + 1n)), 80n, null) : null);
  if (((!(flat === null)) && (al_wrap((col + al_len(flat))) <= 80n))) {
    return flat;
  } else if (((!(inl === null)) && ((col + 1n + al_len(inl)) <= 80n))) {
    return ("(" + al_sub(inl, 1n, al_len(inl)) + ")");
  } else {
    const [pre, wIt, ctrs] = xafT15SplitWhere(items, null);
    const preInl = ((pre === null) ? null : xafTryEmitInlineArgs(src, pre, al_wrap((col + 1n)), -1n, null));
    const preS = ((pre === null) ? "" : (((!(preInl === null)) && (al_len(preInl) > 0n)) ? al_sub(preInl, 1n, al_len(preInl)) : xafEmitLinesLoop(src, pre, al_wrap((col + 2n)), null)));
    const wS = xafEmitItemBody(src, wIt, al_wrap((col + 2n)));
    const c0 = head(ctrs);
    const onSameCol = (col + 3n + al_len(preS) + al_len(wS));
    const c0Same = (
      ((!(preInl === null)) &&
        (xafItemTriv(wIt) === null) &&
        (xafItemTriv(c0) === null) &&
        (al_len(xafItemEol(wIt)) === 0n))
        ? xafT18bEmitTraitHdrItem(src, c0, onSameCol)
        : null
    );
    const sameOk = (
      al_bool((!(c0Same === null))) &&
      (
        al_bool((!al_truthy(xafHasNl(c0Same)))) &&
        al_bool((al_wrap((onSameCol + al_len(c0Same))) <= 80n))
      )
    );
    if (al_truthy(sameOk)) {
      const restS = xafT15EmitWhereCtrs(src, tail(ctrs), onSameCol, null);
      return xafEmitClose(("(" + preS + " " + wS + " " + c0Same + restS), trail, onSameCol);
    } else {
      const wcol = al_wrap((col + 2n));
      const openP = (((preInl === null) && (!(pre === null))) ? "(\n" : "(");
      const wtr = xafEmitTriv(xafItemTriv(wIt), wcol, null);
      if (((al_len(xafItemEol(wIt)) > 0n) || (!(xafItemTriv(c0) === null)))) {
        const ccol = al_wrap((wcol + 2n));
        const allS = xafT15EmitWhereCtrs(src, ctrs, ccol, null);
        return xafEmitClose((openP + preS + "\n" + wtr + xafSpaces(wcol) + wS + allS), trail, ccol);
      } else {
        const ccol = al_wrap((wcol + al_wrap((al_len(wS) + 1n))));
        const c0S = xafT18bEmitTraitHdrItem(src, c0, ccol);
        const restS = xafT15EmitWhereCtrs(src, tail(ctrs), ccol, null);
        return xafEmitClose((openP + preS + "\n" + wtr + xafSpaces(wcol) + wS + " " + c0S + restS), trail, ccol);
      }
    }
  }
}

/**
 * Self-test part 1: multi-parameter traits, N-ary concrete and parameterized impls, `(def- ...)` concrete impl,
 * and `:where` constraints (both short inline and long wrapped) stay clean and idempotent.
 */
// local
/** @caps (!io !fs !exec) */
function xafStT15Traits(): unknown {
  const all = [true, true, true, true, null, null];
  const allFold = [true, true, true, true, true, null];
  return xafAllPass(
    xafStUnchanged(
      "t15-mp-trait-impl-where-inline",
      ("(trait (Convert a b)\n" + "  (convert ((x a)) -> b))\n" + "(impl (Convert i64 str)\n" + "  (def convert ((x i64)) -> str (number-to-string x)))\n" + "(impl ((a Show) (b Show)) (Convert (pair a b) str)\n" + "  (def convert ((x (pair a b))) -> str (cat (shw (car x)) (shw (cdr x)))))\n" + "(impl (a b) (Convert (pair a b) i64)\n" + "  (def convert ((x (pair a b))) -> i64 0))\n" + "(impl (a b) (Show (pair a b))\n" + "  (def show ((x (pair a b))) -> str \"p\"))\n" + "(trait (Bijection a b) :super ((Convert a b) (Convert b a))\n" + "  (def consistent-p ((x a) (y b)) -> bool\n" + "    (and (equal (convert x) y) (equal (convert y) x))))\n" + "(def (to-pair a b :where (Convert a b)) ((x a)) -> (pair a b)\n" + "  (cons x (convert x)))\n"),
      all
    ),
    xafStCase(
      "t15-impl-defminus-is-concrete",
      ("(impl (Show i64)\n" + "  (def- helper ((x i64)) -> str (let ((s (number-to-string x))) (let ((t2 (cat s \"!\"))) t2)))\n" + "  (def show ((x i64)) -> str (helper x)))\n"),
      ("(impl (Show i64)\n" + "  (def- helper ((x i64)) -> str\n" + "    (let* ((s (number-to-string x))\n" + "           (t2 (cat s \"!\")))\n" + "      t2))\n" + "  (def show ((x i64)) -> str (helper x)))\n"),
      all
    ),
    xafStCase(
      "t15-where-long-wraps-under-first",
      ("(def (transform-seq-values a b c :where (Convert a b) (Convert b c) (Show a) (Show c)) ((x a)) -> c\n" + "  (convert (convert x)))\n"),
      ("(def (transform-seq-values a b c :where (Convert a b)\n" + "                                        (Convert b c)\n" + "                                        (Show a)\n" + "                                        (Show c))\n" + "  ((x a)) -> c\n" + "  (convert (convert x)))\n"),
      all
    ),
    xafStUnchanged(
      "t15-where-empty-prefix-malformed-no-corrupt",
      "(def (:where (Show a) (Eq b) (Ord c) (Convert a b) (Convert b c) (Show d) (Show e) (Show f)) ((x a)) -> a x)\n",
      all
    ),
    xafStUnchanged(
      "t15-nary-impl-no-fold",
      ("(defmacro inc1 (x) `(+ (* ,x 2) 1))\n" + "(impl (Convert i64 i64)\n" + "  (def convert ((x i64)) -> i64 (+ (* x 2) 1)))\n" + "(impl ((a Show) (b Show)) (Convert (pair a b) i64)\n" + "  (def convert ((x (pair a b))) -> i64 (+ (* 3 2) 1)))\n"),
      allFold
    )
  );
}

/**
 * Self-test part 2: associated types `(:type Elem)`, bounds, bindings, `(Elem c)` projections,
 * equality constraints, member shadowing, and no false discovery.
 */
// local
/** @caps (!io !fs !exec) */
function xafStT15Assoc(): unknown {
  const all = [true, true, true, true, null, null];
  const allFold = [true, true, true, true, true, null];
  const dcfgLow = [true, "auto-mac-", 1n, 15n, null];
  const dcfgHo = [true, "auto-mac-", 1n, 15n, true];
  return xafAllPass(
    xafStUnchanged(
      "t15-assoc-types-and-eq-constraints",
      ("(trait (Seq c)\n" + "  (:type Elem Show)\n" + "  (seq-head ((xs c)) -> (? Elem))\n" + "  (seq-len ((xs c)) -> i64))\n" + "(impl (a) (Seq (list a))\n" + "  (:type Elem a)\n" + "  (def seq-head ((xs (list a))) -> (? a) (if (null xs) nil (car xs)))\n" + "  (def seq-len ((xs (list a))) -> i64 (len xs)))\n" + "(impl (Seq str)\n" + "  (:type Elem i64)\n" + "  (def seq-head ((xs str)) -> (? i64) (if (fx= (len xs) 0) nil (byte xs 0)))\n" + "  (def seq-len ((xs str)) -> i64 (len xs)))\n" + "(def (first-or c :where (Seq c)) ((xs c) (d (Elem c))) -> (Elem c)\n" + "  (let ((h (seq-head xs))) (if (null h) d h)))\n" + "(def (sum-seq c :where (Seq c) (= (Elem c) i64)) ((xs c)) -> i64\n" + "  (seq-len xs))\n"),
      all
    ),
    xafStUnchanged(
      "t15-assoc-no-fold-and-member-shadow",
      ("(defmacro inc1 (x) `(+ (* ,x 2) 1))\n" + "(defmacro elem (x) `(+ ,x 10))\n" + "(trait (Seq c)\n" + "  (:type Elem)\n" + "  (seq-len ((xs c)) -> i64))\n" + "(impl (Seq str)\n" + "  (:type Elem i64)\n" + "  (def seq-len ((xs str)) -> i64 (+ (* (len xs) 2) 1)))\n" + "(def use-it ((x i64)) -> i64 (+ x 10))\n"),
      allFold
    ),
    xafStNoTypeCandidates(
      "t15-assoc-no-false-discover",
      "t15-assoc.aln",
      ("(trait (Seq c)\n" + "  (:type Elem Show)\n" + "  (seq-head ((xs c)) -> (? Elem)))\n" + "(impl (Seq str)\n" + "  (:type Elem i64)\n" + "  (def seq-head ((xs str)) -> (? i64) nil))\n"),
      dcfgLow,
      dcfgHo
    )
  );
}

/**
 * Self-test part 3: typed structural records `(record ...)` and `(!record ...)`, optional keys, `&open r`,
 * wrapping when over 88 cols, uniqueness threading safety, comment preservation, and stream-mode parity.
 */
// local
/** @caps (!io !fs !exec) */
function xafStT15Records(): unknown {
  const all = [true, true, true, true, null, null];
  const sRecInline = ("(type Port (i64 p (and (>= p 1) (<= p 65535))))\n" + "(type Config (record (:host str) (:port Port) (:tls (? bool)) (:timeout :opt i64)))\n" + "(def (get-host r) ((cfg (record (:host str) &open r))) -> str (get cfg ':host))\n" + "(def (with-host r) ((cfg (record (:host str) &open r)) (h str))\n" + "  -> (record (:host str) &open r)\n" + "  (put cfg ':host h))\n" + "(def bump ((c (!record (:host str) (:port i64)))) -> (!record (:host str) (:port i64))\n" + "  (put c ':port 443))\n");
  const sRecLong = "(type BigCfg (record (:host str) (:port i64) (:tls (? bool)) (:timeout :opt i64) (:retries :opt i64) &open r))\n";
  const sRecLongOut = ("(type BigCfg\n" + "  (record\n" + "    (:host str)\n" + "    (:port i64)\n" + "    (:tls (? bool))\n" + "    (:timeout :opt i64)\n" + "    (:retries :opt i64)\n" + "    &open r))\n");
  return xafAllPass(
    xafStUnchanged("t15-records-inline-and-open-row", sRecInline, all),
    xafStCase("t15-records-long-wraps-with-open-last", sRecLong, sRecLongOut, all),
    xafStThreadTyping(
      "t15-record-uniq-threading-safety",
      all,
      "(import ext)\n",
      ("(def f-rec ((c (record (:k str)))) -> (record (:k str))")("c", "a", "b", null),
      ("(def f-urec ((c (!record (:k str)))) -> (!record (:k str))")("c", "a", "b", true)
    ),
    xafStCmtOk(
      "t15-records-and-where-comments-preserved",
      (";; Config record\n" + "(type Cfg (record (:host str) ; hostname\n" + "                  (:timeout :opt i64) ; ms\n" + "                  &open r))\n" + "(def (f a b :where (Convert a b)) ((x a)) -> b ; return-only\n" + "  (let ((y (convert x))) (let ((z y)) z)))\n"),
      all
    ),
    xafStCmtOk(
      "t15-where-eol-and-c0-leading-comments-preserved",
      ("(def (load-a s :where ; where eol\n" + "  (Store s\n" + "    (!io !fs))\n" + "  (Show s)) ((x s)) -> str\n" + "  (store-get x))\n" + "(def (load-b s :where\n" + "  ; c0 leading\n" + "  (Show s)\n" + "  (Store s\n" + "    (!io !fs))) ((x s)) -> str\n" + "  (store-get x))\n"),
      all
    ),
    xafStCase(
      "t15-where-pre-comment-breaks-after-open-paren",
      ("(def (load-a s ; cmt\n" + "  :where (Store s\n" + "    (!io !fs))) ((x s)) -> str\n" + "  (store-get x))\n"),
      ("(def (\n" + "       load-a\n" + "       s ; cmt\n" + "       :where (Store s (!io !fs)))\n" + "  ((x s)) -> str\n" + "  (store-get x))\n"),
      all
    ),
    (() => {
      const pad = xafStRepeat(60n, ";; xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx\n", null);
      const bigSrc = (pad + sRecLong);
      const [ok1, chg1, out1] = xafFormatSource(bigSrc, all);
      const [ok2, chg2, out2] = xafFormatSource(out1, all);
      if ((al_truthy(ok1) &&
        al_truthy(chg1) &&
        al_equal(out1, (pad + sRecLongOut)) &&
        al_truthy(ok2) &&
        (!al_truthy(chg2)) &&
        al_equal(out2, out1))) {
        print("  [PASS] t15-stream-mode-parity-and-idempotence");
        return true;
      } else {
        print(("[FAIL] t15-stream-mode-parity-and-idempotence:\n" + out1));
        return null;
      }
    })()
  );
}

/** Run all Wave-T15 formatting self-test groups. */
/** @caps (!io !fs !exec) */
export function xafRunWaveT15SelfTests(): unknown {
  return xafAllPass(xafStT15Traits(), xafStT15Assoc(), xafStT15Records());
}

