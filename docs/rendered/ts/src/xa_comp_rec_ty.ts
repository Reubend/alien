// [Alien pure view (ts) | 250 fns, 0 structs | 0 effectful]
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
function al_vec_ref(v: any, i: any): any { // negative i counts from the end; out of range is an error
  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= v.length) throw new Error("Index out of bounds");
  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** True for a reserved record term name (`" rec:<shape>"`). */
export function xaGtrecNameP(nm: unknown): unknown {
  return (stringp(nm) ? ((al_len(nm) >= 6n) ? stringEqAt(nm, 0n, " rec:") : null) : null);
}

/** True for a record term `("g" " rec:<shape>" args)`. */
export function xaGtrecTermP(t0: unknown): unknown {
  return (
    pairp(t0)
      ? (al_equal(head(t0), "g") ? (pairp(tail(t0)) ? xaGtrecNameP(nth(1n, t0)) : null) : null)
      : null
  );
}

/** Mode leaf of a record built from an annotation (rigid: unknown keys are errors). */
export function xaGtrecRigid(): unknown {
  return " rec-rigid";
}

/** Mode leaf of a record inferred from a literal (growable by `put`). */
export function xaGtrecLit(): unknown {
  return " rec-lit";
}

/** Appends the `:<len>:<key>:<r|o>` segment of every sorted field to the shape string `acc`. */
export function xaGtrecShapeLoop(fields: unknown, acc: unknown): unknown {
  if ((fields === null)) {
    return acc;
  } else {
    const k = head(head(fields));
    return xaGtrecShapeLoop(tail(fields), (acc + (":" + (al_str(al_len(k)) + (":" + (k + xaGtrecReqTag(nth(1n, head(fields)))))))));
  }
}

/**
 * Shape tag of a field's requiredness: `:r` required, `:h` required only by `has` narrowing (still deletable),
 * `:o` optional.
 */
export function xaGtrecReqTag(rq: unknown): unknown {
  if (al_eq(rq, sym("has"))) {
    return ":h";
  } else if (al_truthy(rq)) {
    return ":r";
  } else {
    return ":o";
  }
}

/** Injective shape name of a record: open flag, then each sorted key length-prefixed with its requiredness. */
export function xaGtrecShape(fields: unknown, openP: unknown): unknown {
  return xaGtrecShapeLoop(fields, (" rec:" + (al_truthy(openP) ? "o" : "c")));
}

/** Field types of a field list, in order. */
export function xaGtrecFieldTypes(fields: unknown, acc: unknown): unknown {
  if ((fields === null)) {
    return reverse(acc);
  } else {
    return xaGtrecFieldTypes(tail(fields), cons(nth(2n, head(fields)), acc));
  }
}

/**
 * Builds a record term from sorted fields `((key req type) ...)`, the open flag, the row (nil when none) and
 * the mode leaf. A row variable makes the record open.
 */
export function xaGtrecMk(fields: unknown, openP: unknown, row: unknown, mode: unknown): unknown {
  return [
    "g",
    xaGtrecShape(fields, (al_truthy(openP) ? openP : al_bool((!(row === null))))),
    xaAppendFast(xaGtrecFieldTypes(fields, null), [((row === null) ? " rec-nil" : row), mode])
  ];
}

/** Parses the `:<len>:<key>:<r|o>` segments of a shape name from index `i` into `((key req) ...)`. */
export function xaGtrecShapeFields(nm: unknown, i: unknown, acc: unknown): unknown {
  if ((i >= al_len(nm))) {
    return reverse(acc);
  } else {
    const j = stringFind(nm, ":", (i + 1n));
    const kl = xaParseUintStr(al_sub(nm, (i + 1n), j), 0n, 0n);
    const k = al_sub(nm, (j + 1n), (j + (1n + kl)));
    const rq = al_at(nm, (j + (2n + kl)));
    return xaGtrecShapeFields(nm, (j + (3n + kl)), cons([k, (al_equal(rq, 114n) ? true : (al_equal(rq, 104n) ? sym("has") : null))], acc));
  }
}

/** Zips parsed `(key req)` pairs with their argument types into fields; returns `(fields . rest-args)`. */
export function xaGtrecZip(krs: unknown, args: unknown, acc: unknown): unknown {
  if ((krs === null)) {
    return cons(reverse(acc), args);
  } else {
    return xaGtrecZip(tail(krs), tail(args), cons([head(head(krs)), nth(1n, head(krs)), head(args)], acc));
  }
}

/** Unflattened view `(fields open-p row mode)` of a record term (`row` nil when the slot holds `" rec-nil"`). */
export function xaGtrecView(t0: unknown): unknown {
  const nm = nth(1n, t0);
  const z = xaGtrecZip(xaGtrecShapeFields(nm, 6n, null), nth(2n, t0), null);
  const rest = tail(z);
  const row = (pairp(rest) ? head(rest) : null);
  const mode = ((pairp(rest) && pairp(tail(rest))) ? nth(1n, rest) : xaGtrecRigid());
  return [head(z), al_equal(al_at(nm, 5n), 111n), (al_equal(row, " rec-nil") ? null : row), mode];
}

/** Display name of a row variable term for diagnostics. */
export function xaGtrecRowName(row: unknown): unknown {
  if ((pairp(row) && al_equal(head(row), "tp"))) {
    return al_str(nth(1n, row));
  } else {
    return "r";
  }
}

/** Inserts field `f` into sorted fields `xs`, raising the row-label clash when the key is already present. */
export function xaGtrecMergeOne(f: unknown, xs: unknown, pre: unknown, row: unknown): unknown {
  if ((xs === null)) {
    return xaRevPrepend(pre, [f]);
  } else if (al_equal(head(f), head(head(xs)))) {
    throw new Error(("Type error: row " + (xaGtrecRowName(row) + (" already lacks key " + head(f)))));
  } else if (al_truthy(xaRecStrLt(head(f), head(head(xs))))) {
    return xaRevPrepend(pre, cons(f, xs));
  } else {
    return xaGtrecMergeOne(f, tail(xs), cons(head(xs), pre), row);
  }
}

/** Merges the fields a bound row contributes into the outer fields (duplicate labels rejected). */
export function xaGtrecMergeFields(fields: unknown, extra: unknown, row: unknown): unknown {
  if ((extra === null)) {
    return fields;
  } else {
    return xaGtrecMergeFields(xaGtrecMergeOne(head(extra), fields, null, row), tail(extra), row);
  }
}

/**
 * Flattening worker: follows bound rows, merging their fields, until an unbound row variable, a rigid row, an
 * anonymous open tail (`any`), or the end of a closed record.
 */
export function xaGtrecFlatLoop(fields: unknown, openP: unknown, row: unknown, mode: unknown, subst: unknown, n: unknown): unknown {
  if ((row === null)) {
    return [fields, openP, null, mode];
  } else {
    const d = xaGtypDeref(row, subst);
    if ((n > 64n)) {
      throw new Error("Type error: record row chain exceeds the type size budget");
    } else if (al_truthy(xaGtrecTermP(d))) {
      const v = xaGtrecView(d);
      return xaGtrecFlatLoop(xaGtrecMergeFields(fields, nth(0n, v), row), nth(1n, v), nth(2n, v), mode, subst, (n + 1n));
    } else if (((d === null) || stringp(d))) {
      return [fields, true, null, mode];
    } else {
      return [fields, true, d, mode];
    }
  }
}

/**
 * Flattened view `(fields open-p row mode)` of a record term under `subst`: bound rows are merged in, so `row` is
 * nil (closed or anonymous open) or an unbound / rigid row variable.
 */
export function xaGtrecFlat(t0: unknown, subst: unknown): unknown {
  const v = xaGtrecView(t0);
  return xaGtrecFlatLoop(nth(0n, v), nth(1n, v), nth(2n, v), nth(3n, v), subst, 0n);
}

/** Fields of a flattened view. */
export function xaGtrecFFields(fv: unknown): unknown {
  return nth(0n, fv);
}

/** True when a flattened view is open (an anonymous tail or a row variable). */
export function xaGtrecFOpen(fv: unknown): unknown {
  return al_or(nth(1n, fv), () => al_bool((!(nth(2n, fv) === null))));
}

/** Row variable of a flattened view, or nil. */
export function xaGtrecFRow(fv: unknown): unknown {
  return nth(2n, fv);
}

/** True when a flattened view comes from an annotation (rigid mode). */
export function xaGtrecFRigidP(fv: unknown): unknown {
  return al_bool((!(al_equal(nth(3n, fv), " rec-lit"))));
}

/** Rebuilds a term from a flattened view. */
export function xaGtrecOfFlat(fv: unknown): unknown {
  return xaGtrecMk(nth(0n, fv), nth(1n, fv), nth(2n, fv), nth(3n, fv));
}

/**
 * Normalizes a resolved record term (every row already substituted) into one flat term, so `xa-gtyp-resolve-eval`
 * never leaves a record nested in another's row slot; any other term is returned unchanged.
 */
export function xaGtrecResolvedFix(t0: unknown): unknown {
  if ((al_truthy(xaGtrecTermP(t0)) && al_truthy(xaGtrecTermP(nth(2n, xaGtrecView(t0)))))) {
    return xaGtrecOfFlat(xaGtrecFlat(t0, null));
  } else {
    return t0;
  }
}

/** Fields with the entry of key `k` replaced (or inserted) by `(k req tp)`. */
export function xaGtrecFieldPut(fields: unknown, k: unknown, req: unknown, tp: unknown, pre: unknown): unknown {
  if ((fields === null)) {
    return xaRevPrepend(pre, [[k, req, tp]]);
  } else if (al_equal(head(head(fields)), k)) {
    return xaRevPrepend(pre, cons([k, req, tp], tail(fields)));
  } else if (al_truthy(xaRecStrLt(k, head(head(fields))))) {
    return xaRevPrepend(pre, cons([k, req, tp], fields));
  } else {
    return xaGtrecFieldPut(tail(fields), k, req, tp, cons(head(fields), pre));
  }
}

/** Fields without key `k`. */
export function xaGtrecFieldDel(fields: unknown, k: unknown, acc: unknown): unknown {
  if ((fields === null)) {
    return reverse(acc);
  } else if (al_equal(head(head(fields)), k)) {
    return xaRevPrepend(acc, tail(fields));
  } else {
    return xaGtrecFieldDel(tail(fields), k, cons(head(fields), acc));
  }
}

/**
 * Row term of a raw row variable name: its binding in `tmap` (an instantiated variable at a call site, a skolem in
 * its own body, `xa-gtyp-lr-get`), else a rigid `("tp" r)` when it is a declared type parameter, else nil (anonymous).
 */
export function xaGtrecRawRow(rv: unknown, tmap: unknown, st0: unknown): unknown {
  if ((rv === null)) {
    return null;
  } else {
    const hit = xaGtypLrGet(rv, tmap);
    if ((!(hit === null))) {
      return tail(hit);
    } else if (al_truthy(xaSbHasP(rv, xaSbGetVal(" ?all_tparams", st0)))) {
      return ["tp", rv];
    } else {
      return null;
    }
  }
}

/**
 * Starts evaluating a raw record annotation: parses it, then evaluates each field type through the raw
 * evaluator's frame kind 11 (`xa-gtrec-raw-cont`), building `("g" " rec:<shape>" ...)` in rigid mode.
 */
export function xaGtrecRawStart(rawt: unknown, tmap: unknown, st0: unknown, kstk: unknown): unknown {
  const pr = xaRecParse(rawt);
  const fields = xaRecPFields(pr);
  const row = xaGtrecRawRow(xaRecPRow(pr), tmap, st0);
  const openP = xaRecPOpen(pr);
  if ((fields === null)) {
    return xaGtypRawCont(xaGtrecMk(null, openP, row, xaGtrecRigid()), tmap, st0, kstk);
  } else {
    return xaGtypRawEval(
      nth(2n, head(fields)),
      tmap,
      st0,
      cons([11n, fields, null, tail(fields), openP, row], kstk)
    );
  }
}

/**
 * Frame kind 11 of `xa-gtyp-raw-cont`: records the evaluated type of the current field and either evaluates the
 * next field type or assembles the record term.
 */
export function xaGtrecRawCont(val: unknown, tmap: unknown, st0: unknown, fr: unknown, rem: unknown): unknown {
  const done = cons(val, nth(2n, fr));
  const todo = nth(3n, fr);
  if ((todo === null)) {
    return xaGtypRawCont(
      xaGtrecMk(xaGtrecZipTypes(nth(1n, fr), reverse(done), null), nth(4n, fr), nth(5n, fr), xaGtrecRigid()),
      tmap,
      st0,
      rem
    );
  } else {
    return xaGtypRawEval(
      nth(2n, head(todo)),
      tmap,
      st0,
      cons([11n, nth(1n, fr), done, tail(todo), nth(4n, fr), nth(5n, fr)], rem)
    );
  }
}

/** Pairs parsed raw fields `(key req rawT)` with their evaluated types. */
export function xaGtrecZipTypes(fields: unknown, ts: unknown, acc: unknown): unknown {
  if ((fields === null)) {
    return reverse(acc);
  } else {
    return xaGtrecZipTypes(tail(fields), tail(ts), cons([head(head(fields)), nth(1n, head(fields)), head(ts)], acc));
  }
}

/** Generic term of a record mono code (`"rec:<canon>"`), for signatures the checker reads from the mono table. */
export function xaGtrecFromCode(c: unknown): unknown {
  return xaGtypRawEval(xaRecCodeTree(c), null, null, null);
}

/**
 * Walks two sorted field lists (actual `as`, expected `es`) into `(ok pairs extra-actual missing-expected)`;
 * `ok` turns nil when an expected required key is only optional in the actual.
 */
export function xaGtrecCmp(as: unknown, es: unknown, ok: unknown, pairs: unknown, extra: unknown, missing: unknown): unknown {
  if (((as === null) && (es === null))) {
    return [ok, pairs, reverse(extra), reverse(missing)];
  } else if (((es === null) || ((!(as === null)) && al_truthy(xaRecStrLt(head(head(as)), head(head(es))))))) {
    return xaGtrecCmp(tail(as), es, ok, pairs, cons(head(as), extra), missing);
  } else if (((as === null) || al_truthy(xaRecStrLt(head(head(es)), head(head(as)))))) {
    return xaGtrecCmp(as, tail(es), ok, pairs, extra, cons(head(es), missing));
  } else {
    const a = head(as);
    const e = head(es);
    return xaGtrecCmp(tail(as), tail(es), (al_truthy(ok) ? ((nth(1n, e) === null) ? true : nth(1n, a)) : null), cons(cons(nth(2n, a), nth(2n, e)), pairs), extra, missing);
  }
}

/** True when every field of `fs` is optional. */
export function xaGtrecAllOptP(fs: unknown): unknown {
  if ((fs === null)) {
    return true;
  } else if (al_truthy(nth(1n, head(fs)))) {
    return null;
  } else {
    return xaGtrecAllOptP(tail(fs));
  }
}

/** True when unbound row variable `rv` occurs in the actual's field types or row. */
export function xaGtrecRowOccursP(rv: unknown, fa: unknown, subst: unknown): unknown {
  return (
    pairp(rv)
      ? (
        al_equal(head(rv), "uv")
          ? xaGtypOccursP(
            nth(1n, rv),
            cons(
              ((xaGtrecFRow(fa) === null) ? " rec-nil" : xaGtrecFRow(fa)),
              xaGtrecFieldTypes(xaGtrecFFields(fa), null)
            ),
            subst
          )
          : null
      )
      : null
  );
}

/**
 * Record-against-record subtyping (Section 4.3): width rules for closed / open / row-polymorphic expected
 * records, optional-key rules, row binding (a rigid row absorbs no label), then covariant field pairs. An extra
 * actual field owing a negative effect claim is never forgotten: neither an anonymous `&open` tail nor a row
 * variable (whose generic body may widen it to a map) may absorb it, so the tail of every open record owes none.
 */
export function xaGtrecUnifyRr(fa: unknown, fe: unknown, rem: unknown, subst: unknown, n: unknown): unknown {
  const c = xaGtrecCmp(xaGtrecFFields(fa), xaGtrecFFields(fe), true, null, null, null);
  const extra = nth(2n, c);
  const missing = nth(3n, c);
  const aOpen = xaGtrecFOpen(fa);
  const erow = xaGtrecFRow(fe);
  const arow = xaGtrecFRow(fa);
  if ((nth(0n, c) === null)) {
    return cons(null, subst);
  } else if ((xaGtrecAllOptP(missing) === null)) {
    return cons(null, subst);
  } else if (((!(missing === null)) && al_truthy(aOpen))) {
    return cons(null, subst);
  } else if (((xaGtrecFOpen(fe) === null) && (al_truthy(aOpen) || (!(extra === null))))) {
    return cons(null, subst);
  } else if (al_truthy(xaGtrecNegClaimP(extra, subst))) {
    return cons(null, subst);
  } else if ((erow === null)) {
    return xaGtypUnifyLoopN(xaObjWasmBs(nth(1n, c), rem), subst, n);
  } else if (al_equal(head(erow), "uv")) {
    if (al_truthy(xaGtrecRowOccursP(erow, fa, subst))) {
      return cons(null, subst);
    } else {
      return xaGtypUnifyLoopN(
        xaObjWasmBs(nth(1n, c), rem),
        xaAvlPut(xaGtypUvKey(nth(1n, erow)), xaGtrecMk(extra, nth(1n, fa), arow, nth(3n, fa)), subst),
        n
      );
    }
  } else if (((extra === null) && (!(arow === null)) && al_equal(xaGtypDeref(arow, subst), erow))) {
    return xaGtypUnifyLoopN(xaObjWasmBs(nth(1n, c), rem), subst, n);
  } else {
    return cons(null, subst);
  }
}

/** True when some field type of a record makes a NEGATIVE effect claim, which widening to a map would erase. */
export function xaGtrecNegClaimP(fields: unknown, subst: unknown): unknown {
  if ((fields === null)) {
    return null;
  } else if (al_truthy(xaGtypEffClaimNegP(nth(2n, head(fields)), subst))) {
    return true;
  } else {
    return xaGtrecNegClaimP(tail(fields), subst);
  }
}

/**
 * Common type of all field types when they are equal, closing heterogeneous closed records carrying typed `(pid M)`
 * protocols to `(or ...)` so widening to `(map sym V)` cannot erase them, else nil (gradual `any`).
 */
export function xaGtrecCommonType(fields: unknown, subst: unknown, acc: unknown): unknown {
  if ((fields === null)) {
    return acc;
  } else if (al_eq(acc, sym("none"))) {
    return xaGtrecCommonTypeClose(fields, subst);
  } else {
    return xaGtrecCommonTypeLoop(fields, subst, acc);
  }
}

/** Pushes `(field-type . v)` for every field. */
export function xaGtrecPushToOne(fields: unknown, v: unknown, rem: unknown): unknown {
  if ((fields === null)) {
    return rem;
  } else {
    return xaGtrecPushToOne(tail(fields), v, cons(cons(nth(2n, head(fields)), v), rem));
  }
}

/** True when a type is unknown or an unbound unification variable. */
export function xaGtrecOpenOrAnyP(d: unknown): unknown {
  return (al_bool((d === null)) || (pairp(d) && al_equal(head(d), "uv")));
}

/**
 * Record actual against a non-record expected type: widening to bare `map` (and `any`), to `(map K V)` for closed
 * records (`sym <: K`, fields `<: V`), to `(map any any)` only for open ones, never when a field makes a negative
 * effect claim.
 */
export function xaGtrecUnifyRm(t1: unknown, t2: unknown, rem: unknown, subst: unknown, n: unknown): unknown {
  const fa = xaGtrecFlat(t1, subst);
  const fs = xaGtrecFFields(fa);
  if (al_truthy(xaGtrecNegClaimP(fs, subst))) {
    return cons(null, subst);
  } else if (al_equal(t2, "map")) {
    return xaGtypUnifyLoopN(rem, subst, n);
  } else if ((pairp(t2) &&
    (al_equal(head(t2), "g") || al_equal(head(t2), "m")) &&
    al_equal(nth(1n, t2), "map") &&
    al_equal(xaListLen(nth(2n, t2)), 2n))) {
    const dk = xaGtypDeref(nth(0n, nth(2n, t2)), subst);
    const dv = xaGtypDeref(nth(1n, nth(2n, t2)), subst);
    if (al_truthy(xaGtrecFOpen(fa))) {
      if ((al_truthy(xaGtrecOpenOrAnyP(dk)) && al_truthy(xaGtrecOpenOrAnyP(dv)))) {
        return xaGtypUnifyLoopN(cons(cons(null, dk), cons(cons(null, dv), rem)), subst, n);
      } else {
        return cons(null, subst);
      }
    } else if ((pairp(dv) && al_equal(head(dv), "uv"))) {
      const ct = xaGtrecCommonType(fs, subst, sym("none"));
      return xaGtypUnifyLoopN(
        cons(cons("sym", dk), rem),
        xaAvlPut(xaGtypUvKey(nth(1n, dv)), (al_eq(ct, sym("none")) ? null : ct), subst),
        n
      );
    } else {
      return xaGtypUnifyLoopN(cons(cons("sym", dk), xaGtrecPushToOne(fs, dv, rem)), subst, n);
    }
  } else {
    return cons(null, subst);
  }
}

/**
 * True for an empty inferred map builder `("m" "map" (uv uv))` (a fresh `(make-map)`), which is exactly the
 * closed empty record.
 */
export function xaGtrecEmptyBuilderP(t1: unknown, subst: unknown): unknown {
  return (
    pairp(t1)
      ? (
        al_equal(head(t1), "m")
          ? (
            al_equal(nth(1n, t1), "map")
              ? (
                al_equal(xaListLen(nth(2n, t1)), 2n)
                  ? (
                    al_truthy(xaGtrecOpenOrAnyP(xaGtypDeref(nth(0n, nth(2n, t1)), subst)))
                      ? xaGtrecOpenOrAnyP(xaGtypDeref(nth(1n, nth(2n, t1)), subst))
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
 * Non-record actual against an expected record nested inside a type: an empty builder is the closed empty record;
 * anything else (a bare or typed map) proves no key and is rejected. A bare `map` is accepted only at a top-level
 * guarded boundary (`xa-gtrec-map-boundary-p`, from `xa-gtyp-unify-one`).
 */
export function xaGtrecUnifyMr(t1: unknown, t2: unknown, rem: unknown, subst: unknown, n: unknown): unknown {
  if (al_truthy(xaGtrecEmptyBuilderP(t1, subst))) {
    return xaGtrecUnifyRr([null, null, null, " rec-lit"], xaGtrecFlat(t2, subst), rem, subst, n);
  } else {
    return cons(null, subst);
  }
}

/** Entry of `xa-gtyp-unify-loop-n` when either side is a record (`t1` actual, `t2` expected, both dereferenced). */
export function xaGtrecUnify(t1: unknown, t2: unknown, rem: unknown, subst: unknown, n: unknown): unknown {
  if ((al_truthy(xaGtrecTermP(t1)) && al_truthy(xaGtrecTermP(t2)))) {
    return xaGtrecUnifyRr(xaGtrecFlat(t1, subst), xaGtrecFlat(t2, subst), rem, subst, n);
  } else if (al_truthy(xaGtrecTermP(t1))) {
    return xaGtrecUnifyRm(t1, t2, rem, subst, n);
  } else {
    return xaGtrecUnifyMr(t1, t2, rem, subst, n);
  }
}

/**
 * Key-paired children of two record terms for the any-against-claim walk (`xa-gtyp-any-claim-push`): records of
 * different shapes pair field types by key, never by position, and share their row slots.
 */
export function xaGtrecClaimPairs(a: unknown, b: unknown, rem: unknown): unknown {
  const va = xaGtrecView(a);
  const vb = xaGtrecView(b);
  const c = xaGtrecCmp(nth(0n, va), nth(0n, vb), true, null, null, null);
  const rows = (
    ((!(nth(2n, va) === null)) && (!(nth(2n, vb) === null)))
      ? cons(cons(nth(2n, va), nth(2n, vb)), rem)
      : rem
  );
  return xaObjWasmBs(nth(1n, c), rows);
}

/**
 * Invariant (`(pid ...)`) equality of two records: same keys, requiredness and openness, identical row, field
 * types compared pairwise; returns the extended worklist or `'fail`. The mode leaf is ignored, so a literal record
 * meets the same declared record.
 */
export function xaGtrecInvEqPush(a: unknown, b: unknown, subst: unknown, rem: unknown): unknown {
  const fa = xaGtrecFlat(a, subst);
  const fb = xaGtrecFlat(b, subst);
  const c = xaGtrecCmp(xaGtrecFFields(fa), xaGtrecFFields(fb), true, null, null, null);
  const ra = xaGtrecFRow(fa);
  const rb = xaGtrecFRow(fb);
  if ((al_truthy(nth(0n, c)) &&
    (nth(2n, c) === null) &&
    (nth(3n, c) === null) &&
    al_equal(xaGtrecFOpen(fa), xaGtrecFOpen(fb)) &&
    al_truthy(xaGtrecReqEqP(xaGtrecFFields(fa), xaGtrecFFields(fb))) &&
    (al_equal(ra, rb) ||
      (pairp(ra) && al_equal(head(ra), "uv")) ||
      (pairp(rb) && al_equal(head(rb), "uv"))))) {
    return xaObjWasmBs(nth(1n, c), rem);
  } else {
    return sym("fail");
  }
}

/** True when two key-equal sorted field lists agree on requiredness. */
export function xaGtrecReqEqP(as: unknown, bs: unknown): unknown {
  if (((as === null) || (bs === null))) {
    return true;
  } else if ((!(al_equal(al_bool((nth(1n, head(as)) === null)), al_bool((nth(1n, head(bs)) === null)))))) {
    return null;
  } else {
    return xaGtrecReqEqP(tail(as), tail(bs));
  }
}

/**
 * Explicit-stack test that a type holds a record somewhere an unchecked value would forge it: a record with a
 * named row (at any depth, even directly at a guarded boundary), or any record nested inside a container (whose
 * shallow guard never checks elements, length-indexed vectors included) or returned by a function type (a `functionp`
 * guard never checks results). `(? record)` at the top keeps the boundary guard and is allowed, and a `(pid M)` holds
 * no message value (its senders are checked), so it is not a container here.
 */
export function xaGtrecCastBadLoop(stk: unknown, subst: unknown, n: unknown): unknown {
  if (((stk === null) || (n > 4096n))) {
    return null;
  } else {
    const t0 = xaGtypDeref(head(head(stk)), subst);
    const inside = tail(head(stk));
    const rem = tail(stk);
    if (al_truthy(xaGtrecTermP(t0))) {
      const fv = xaGtrecFlat(t0, subst);
      if ((al_truthy(inside) ||
        al_truthy(xaGtrecRowVarP(nth(2n, xaGtrecView(t0)))) ||
        (!(xaGtrecFRow(fv) === null)))) {
        return true;
      } else {
        return xaGtrecCastBadLoop(xaNtGrefPushPol(xaGtrecFieldTypes(xaGtrecFFields(fv), null), null, rem), subst, (n + 1n));
      }
    } else if ((pairp(t0) && al_equal(head(t0), "?"))) {
      return xaGtrecCastBadLoop(cons(cons(nth(1n, t0), inside), rem), subst, (n + 1n));
    } else if ((pairp(t0) && al_equal(head(t0), "g") && al_equal(nth(1n, t0), "pid"))) {
      return xaGtrecCastBadLoop(rem, subst, (n + 1n));
    } else if ((pairp(t0) && al_equal(head(t0), "vn"))) {
      return xaGtrecCastBadLoop(cons(cons(nth(2n, t0), true), rem), subst, (n + 1n));
    } else if ((pairp(t0) && al_equal(head(t0), "fn"))) {
      return xaGtrecCastBadLoop(cons(cons(nth(2n, t0), true), rem), subst, (n + 1n));
    } else if ((pairp(t0) && (al_equal(head(t0), "g") || al_equal(head(t0), "m") || al_equal(head(t0), "h")))) {
      return xaGtrecCastBadLoop(xaNtGrefPushPol((al_equal(head(t0), "h") ? xaGtypHetElems(t0) : nth(2n, t0)), true, rem), subst, (n + 1n));
    } else if ((pairp(t0) && (al_equal(head(t0), "or") || al_equal(head(t0), "values")))) {
      return xaGtrecCastBadLoop(xaNtGrefPushPol(nth(1n, t0), inside, rem), subst, (n + 1n));
    } else {
      return xaGtrecCastBadLoop(rem, subst, (n + 1n));
    }
  }
}

/**
 * True when a record's row slot holds a row variable term (instantiated or rigid), whatever it is bound to: the
 * cast checks run after an unknown actual already bound open variables to `any`.
 */
export function xaGtrecRowVarP(row: unknown): unknown {
  return (pairp(row) && (al_equal(head(row), "uv") || al_equal(head(row), "tp")));
}

/**
 * True when no unknown value may be cast to `t2` even at a guarded boundary (a named row, or a record nested in
 * a container); joined into `xa-gtyp-eff-cast-bad-p`.
 */
export function xaGtrecCastBadP(t2: unknown, subst: unknown): unknown {
  return xaGtrecCastBadLoop([cons(t2, null)], subst, 0n);
}

/**
 * True when a declared type holds a record at the top (directly, nullable, or as a union member), the binder
 * positions that reject an implicit cast.
 */
export function xaGtrecTopRecP(declt: unknown, subst: unknown): unknown {
  return xaGtrecTopAnyP([declt], subst, sym("rec"), 0n);
}

/**
 * Explicit-stack test that some member of the types in `stk`, looking through `?` and `or`, is a record (`what`
 * `'rec`) or an unchecked map-like actual (`'unchecked`: unknown, bare `map`, or a typed/inferred map).
 */
export function xaGtrecTopAnyP(stk: unknown, subst: unknown, what: unknown, n: unknown): unknown {
  if (((stk === null) || (n > 256n))) {
    return null;
  } else {
    const d = xaGtypDeref(head(stk), subst);
    if ((al_eq(what, sym("rec")) && al_truthy(xaGtrecTermP(d)))) {
      return true;
    } else if ((al_eq(what, sym("unchecked")) &&
      ((d === null) ||
        al_equal(d, "map") ||
        (pairp(d) && (al_equal(head(d), "g") || al_equal(head(d), "m")) && al_equal(nth(1n, d), "map"))))) {
      return true;
    } else if ((pairp(d) && al_equal(head(d), "?"))) {
      return xaGtrecTopAnyP(cons(nth(1n, d), tail(stk)), subst, what, (n + 1n));
    } else if (al_truthy(xaGtypOrP(d))) {
      return xaGtrecTopAnyP(xaAppendFast(nth(1n, d), tail(stk)), subst, what, (n + 1n));
    } else {
      return xaGtrecTopAnyP(tail(stk), subst, what, (n + 1n));
    }
  }
}

/**
 * True when a bare `map` (or `(? map)`) actual meets a record (or `(? record)`) at a top-level guarded boundary
 * (parameter, return or struct field): the runtime predicate checks it, so the gradual cast is allowed there.
 */
export function xaGtrecMapBoundaryP(t1: unknown, t2: unknown, subst: unknown): unknown {
  const d1 = xaGtypDeref(t1, subst);
  const d2 = xaGtypDeref(t2, subst);
  return (
    (al_equal(d1, "map") ||
      (pairp(d1) && al_equal(head(d1), "?") && al_equal(xaGtypDeref(nth(1n, d1), subst), "map")))
      ? (
        al_truthy(al_or(
          xaGtrecTermP(d2),
          () => (
            pairp(d2)
              ? (al_equal(head(d2), "?") ? xaGtrecTermP(xaGtypDeref(nth(1n, d2), subst)) : null)
              : null
          )
        ))
          ? al_bool((xaGtypEffCastBadP(d2, subst) === null))
          : null
      )
      : null
  );
}

/**
 * True for an actual a record binder cannot accept without a runtime guard: unknown, a bare `map`, or a typed or
 * inferred non-record map, also as a nullable or union member.
 */
export function xaGtrecUncheckActualP(cval: unknown, subst: unknown): unknown {
  return (
    (xaGtypDeref(cval, subst) === null)
      ? true
      : xaGtrecTopAnyP([cval], subst, sym("unchecked"), 0n)
  );
}

/**
 * Rejects an implicit cast of an unchecked value into a record at an unguarded binder (`let`, `bind`, `setq`):
 * only parameters, returns and struct fields carry the runtime guard a cast needs.
 */
export function xaGtrecChkBinderCast(cval: unknown, declt: unknown, subst: unknown, what: unknown): unknown {
  if ((al_truthy(xaGtrecTopRecP(declt, subst)) && al_truthy(xaGtrecUncheckActualP(cval, subst)))) {
    throw new Error(("Type error: cannot cast an untyped value into (record ...) at a " + (what + "; pass it through a typed function parameter")));
  } else {
    return true;
  }
}

/**
 * Joins the fields of two closed records: union of keys, a key on one side only (or optional on either) optional,
 * field types joined. Returns `(fields . dyn)`.
 */
export function xaGtrecJoinClosed(as: unknown, bs: unknown, dyn: unknown, strictP: unknown, acc: unknown): unknown {
  if (((as === null) && (bs === null))) {
    return cons(reverse(acc), dyn);
  } else if (((bs === null) || ((!(as === null)) && al_truthy(xaRecStrLt(head(head(as)), head(head(bs))))))) {
    return xaGtrecJoinClosed(tail(as), bs, dyn, strictP, cons([head(head(as)), null, nth(2n, head(as))], acc));
  } else if (((as === null) || al_truthy(xaRecStrLt(head(head(bs)), head(head(as)))))) {
    return xaGtrecJoinClosed(as, tail(bs), dyn, strictP, cons([head(head(bs)), null, nth(2n, head(bs))], acc));
  } else {
    const jr = xaGtypJoin2Strict(nth(2n, head(as)), nth(2n, head(bs)), dyn, strictP);
    return xaGtrecJoinClosed(tail(as), tail(bs), tail(jr), strictP, cons(
      [
        head(head(as)),
        ((al_truthy(nth(1n, head(as))) && al_truthy(nth(1n, head(bs)))) ? true : null),
        head(jr)
      ],
      acc
    ));
  }
}

/** Joins the common explicit keys of two records with an open side (keys on one side only drop into the open tail). */
export function xaGtrecJoinCommon(as: unknown, bs: unknown, dyn: unknown, strictP: unknown, acc: unknown): unknown {
  if (((as === null) || (bs === null))) {
    return cons(reverse(acc), dyn);
  } else if (al_truthy(xaRecStrLt(head(head(as)), head(head(bs))))) {
    return xaGtrecJoinCommon(tail(as), bs, dyn, strictP, acc);
  } else if (al_truthy(xaRecStrLt(head(head(bs)), head(head(as))))) {
    return xaGtrecJoinCommon(as, tail(bs), dyn, strictP, acc);
  } else {
    const jr = xaGtypJoin2Strict(nth(2n, head(as)), nth(2n, head(bs)), dyn, strictP);
    return xaGtrecJoinCommon(tail(as), tail(bs), tail(jr), strictP, cons(
      [
        head(head(as)),
        ((al_truthy(nth(1n, head(as))) && al_truthy(nth(1n, head(bs)))) ? true : null),
        head(jr)
      ],
      acc
    ));
  }
}

/**
 * Join of two records (Section 4.3): closed with closed over the union of keys; with an open side over the common
 * keys, keeping a row only when both rows are the same variable and no key was dropped (a dropped key would let the
 * shared row later claim it at another type). Mode is rigid iff both are rigid. Never fails.
 */
export function xaGtrecJoinRr(d1: unknown, d2: unknown, dyn: unknown, strictP: unknown): unknown {
  const f1 = xaGtrecFlat(d1, head(dyn));
  const f2 = xaGtrecFlat(d2, head(dyn));
  const mode = (
    (al_truthy(xaGtrecFRigidP(f1)) && al_truthy(xaGtrecFRigidP(f2)))
      ? xaGtrecRigid()
      : xaGtrecLit()
  );
  if (((xaGtrecFOpen(f1) === null) && (xaGtrecFOpen(f2) === null))) {
    const jr = xaGtrecJoinClosed(xaGtrecFFields(f1), xaGtrecFFields(f2), dyn, strictP, null);
    return cons(xaGtrecMk(head(jr), null, null, mode), tail(jr));
  } else {
    const jr = xaGtrecJoinCommon(xaGtrecFFields(f1), xaGtrecFFields(f2), dyn, strictP, null);
    const r1 = xaGtrecFRow(f1);
    const nj = xaListLen(head(jr));
    const row = (
      ((!(r1 === null)) &&
        al_equal(r1, xaGtrecFRow(f2)) &&
        al_equal(nj, xaListLen(xaGtrecFFields(f1))) &&
        al_equal(nj, xaListLen(xaGtrecFFields(f2))))
        ? r1
        : null
    );
    return cons(xaGtrecMk(head(jr), true, row, mode), tail(jr));
  }
}

/**
 * Join of a record with any other type: two records join structurally; a record with a map widens to bare `map`;
 * with a closed union it joins into the union (as does a record whose fields make a negative effect claim, which
 * widening would erase); anything else is gradual `any`, exactly as the map literal a record
 * literal replaces joined before Wave-T15 (so `(if c 'streamed (map ':streamed t))` keeps compiling).
 */
export function xaGtrecJoin(d1: unknown, d2: unknown, dyn: unknown, strictP: unknown): unknown {
  if ((al_truthy(xaGtrecTermP(d1)) && al_truthy(xaGtrecTermP(d2)))) {
    return xaGtrecJoinRr(d1, d2, dyn, strictP);
  } else if (al_truthy(xaGtrecNegClaimP(xaGtrecFFields(xaGtrecFlat((al_truthy(xaGtrecTermP(d1)) ? d1 : d2), head(dyn))), head(dyn)))) {
    return cons(xaGtypMkOrIn([d1, d2], head(dyn)), dyn);
  } else if ((al_equal(d1, "map") || al_equal(d2, "map"))) {
    return cons("map", dyn);
  } else if (((pairp(d1) &&
      (al_equal(head(d1), "g") || al_equal(head(d1), "m")) &&
      al_equal(nth(1n, d1), "map")) ||
    (pairp(d2) &&
      (al_equal(head(d2), "g") || al_equal(head(d2), "m")) &&
      al_equal(nth(1n, d2), "map")))) {
    return cons("map", dyn);
  } else if ((al_truthy(xaGtypOrP(d1)) || al_truthy(xaGtypOrP(d2)))) {
    return cons(xaGtypMkOrIn([d1, d2], head(dyn)), dyn);
  } else {
    return cons(null, dyn);
  }
}

/** Record operation a (builtin-resolved) call name denotes, or nil. */
export function xaGtrecOpName(hn: unknown): unknown {
  if (al_truthy(xaStrIn(hn, "get", "map-get"))) {
    return "get";
  } else if (al_truthy(xaStrIn(hn, "get-or", "map-get-or"))) {
    return "get-or";
  } else if (al_truthy(xaStrIn(hn, "has", "map-has"))) {
    return "has";
  } else if (al_truthy(xaStrIn(hn, "put", "map-put"))) {
    return "put";
  } else if (al_truthy(xaStrIn(hn, "del", "map-del"))) {
    return "del";
  } else if (al_truthy(xaStrIn(hn, "len", "map-len"))) {
    return "len";
  } else if (al_equal(hn, "map-keys")) {
    return "keys";
  } else if (al_equal(hn, "map-merge")) {
    return "merge";
  } else {
    return null;
  }
}

/** Arity each record operation takes. */
export function xaGtrecOpArity(op: unknown): unknown {
  if (al_truthy(xaStrIn(op, "get", "has", "del", "merge"))) {
    return 2n;
  } else if (al_truthy(xaStrIn(op, "get-or", "put"))) {
    return 3n;
  } else {
    return 1n;
  }
}

/** Keyword name a key's type pins (`"sym::host"` -> `":host"`), else nil. */
export function xaGtrecKeyLit(kt: unknown, subst: unknown): unknown {
  const d = xaGtypDeref(kt, subst);
  if ((al_truthy(xaSymLitP(d)) &&
    (al_len(xaSymLitName(d)) > 1n) &&
    al_equal(al_at(xaSymLitName(d), 0n), 58n))) {
    return xaSymLitName(d);
  } else {
    return null;
  }
}

/** True for an empty map literal `(make-map)` / `(map)` (unshadowed spelling), the start of a literal chain. */
export function xaGtrecEmptyMapExprP(e: unknown): unknown {
  return (
    pairp(e)
      ? (
        (tail(e) === null)
          ? (symbolp(head(e)) ? xaStrIn(xaBiName(al_str(head(e))), "make-map", "map") : null)
          : null
      )
      : null
  );
}

/**
 * True when a call is a record operation site: a record operation of the right arity whose map argument is a
 * record, or the first `put` of a keyword-key literal chain. `user-p` marks a user definition of the name.
 */
export function xaGtrecOpSiteP(hn: unknown, argc: unknown, args_orig: unknown, arg_vals: unknown, userP: unknown, subst: unknown): unknown {
  const op = xaGtrecOpName(xaBiName(hn));
  return (
    (!(op === null))
      ? (
        (userP === null)
          ? (
            al_equal(argc, xaGtrecOpArity(op))
              ? al_or(
                xaGtrecTermP(xaGtypDeref(head(arg_vals), subst)),
                () => al_or(
                  (al_equal(op, "merge") ? xaGtrecTermP(xaGtypDeref(nth(1n, arg_vals), subst)) : null),
                  () => (
                    al_equal(op, "put")
                      ? (
                        pairp(args_orig)
                          ? (
                            al_truthy(xaGtrecEmptyMapExprP(head(args_orig)))
                              ? al_bool((!(xaGtrecKeyLit(nth(1n, arg_vals), subst) === null)))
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
}

/** Raises a record diagnostic inside function `fn`. */
export function xaGtrecErr(state: unknown, msg: unknown): unknown {
  throw new Error(("Type error in " + (al_vec_ref(state, 0n) + (": " + msg))));
}

/** `record has no key :k (declared keys: ...)`. */
export function xaGtrecNoKey(state: unknown, k: unknown, fields: unknown): unknown {
  return xaGtrecErr(state, ("record has no key " + (k + (" (declared keys: " + (xaRecJoinKeys(xaAirWproofTermIdxs(fields, null), "") + ")")))));
}

/** Value type of a field read: the field type, nullable when the key is optional. */
export function xaGtrecReadType(f: unknown): unknown {
  if (al_truthy(nth(1n, f))) {
    return nth(2n, f);
  } else {
    return xaGtypMkOpt(nth(2n, f));
  }
}

/** Join of every field's read type plus `acc` (`'none` when nothing joined yet); returns `(type . dyn)`. */
export function xaGtrecJoinAll(fields: unknown, acc: unknown, dyn: unknown, strictP: unknown): unknown {
  if ((fields === null)) {
    return cons((al_eq(acc, sym("none")) ? "nil" : acc), dyn);
  } else if (al_eq(acc, sym("none"))) {
    return xaGtrecJoinAll(tail(fields), nth(2n, head(fields)), dyn, strictP);
  } else {
    const jr = xaGtypJoin2Strict(acc, nth(2n, head(fields)), dyn, strictP);
    return xaGtrecJoinAll(tail(fields), head(jr), tail(jr), strictP);
  }
}

/** Keyword names of a closed union of keyword singletons (`(or ':a ':b)`), else nil. */
export function xaGtrecKeyUnion(kt: unknown, subst: unknown): unknown {
  const d = xaGtypDeref(kt, subst);
  const ms = xaSymMembersGen(d);
  if ((al_truthy(xaGtypOrP(d)) && pairp(ms))) {
    return xaGtrecLitNames(ms, null);
  } else {
    return null;
  }
}

/** Names of singleton members. */
export function xaGtrecLitNames(ms: unknown, acc: unknown): unknown {
  if ((ms === null)) {
    return reverse(acc);
  } else {
    return xaGtrecLitNames(tail(ms), cons(xaSymLitName(head(ms)), acc));
  }
}

/**
 * `get` over a union of keys: the join of the named fields' read types; an undeclared member is an error on a
 * rigid record and contributes `nil` on a literal one.
 */
export function xaGtrecGetUnion(ks: unknown, fv: unknown, acc: unknown, state: unknown, dyn: unknown): unknown {
  if ((ks === null)) {
    return cons((al_eq(acc, sym("none")) ? "nil" : acc), dyn);
  } else {
    const f = xaAirOptBwHeadGroup(xaGtrecFFields(fv), head(ks));
    const tp = ((!(f === null)) ? xaGtrecReadType(f) : (al_truthy(xaGtrecFRigidP(fv)) ? xaGtrecNoKey(state, head(ks), xaGtrecFFields(fv)) : "nil"));
    const jr = (al_eq(acc, sym("none")) ? cons(tp, dyn) : xaGtypJoin2Strict(acc, tp, dyn, true));
    return xaGtrecGetUnion(tail(ks), fv, head(jr), state, tail(jr));
  }
}

/** Types `(get r k)` (Section 4.4). */
export function xaGtrecOpGet(fv: unknown, kt: unknown, state: unknown, dyn: unknown): unknown {
  const k = xaGtrecKeyLit(kt, head(dyn));
  const ks = ((k === null) ? xaGtrecKeyUnion(kt, head(dyn)) : null);
  const fs = xaGtrecFFields(fv);
  if ((!(k === null))) {
    const f = xaAirOptBwHeadGroup(fs, k);
    if ((!(f === null))) {
      return cons(xaGtrecReadType(f), dyn);
    } else if (al_truthy(xaGtrecFRigidP(fv))) {
      return xaGtrecNoKey(state, k, fs);
    } else {
      return cons("nil", dyn);
    }
  } else if ((!(ks === null))) {
    return xaGtrecGetUnion(ks, fv, sym("none"), state, dyn);
  } else if ((al_truthy(xaGtrecFOpen(fv)) && al_truthy(al_vec_ref(state, 10n)))) {
    return xaGtrecErr(state, "dynamic-key read of an open record is any, rejected under --strict-types");
  } else if (al_truthy(xaGtrecFOpen(fv))) {
    return cons(null, dyn);
  } else {
    const jr = xaGtrecJoinAll(fs, sym("none"), dyn, al_vec_ref(state, 10n));
    return cons(xaGtypMkOpt(head(jr)), tail(jr));
  }
}

/**
 * Checks that a value of type `vt` fits field type `ft`, returning the updated dyn or nil. `put` and `get-or` carry
 * no runtime guard, so an unchecked value never fits a record-typed field, and an unknown one never fits a type
 * making an effect claim, a named row or a record inside a container (`xa-gtyp-eff-cast-bad-p`).
 */
export function xaGtrecFits(vt: unknown, ft: unknown, dyn: unknown): unknown {
  const d = xaGtypDeref(vt, head(dyn));
  if (al_equal(d, "__err__")) {
    return dyn;
  } else if ((al_truthy(xaGtrecTopRecP(ft, head(dyn))) && al_truthy(xaGtrecUncheckActualP(vt, head(dyn))))) {
    return null;
  } else if ((d === null)) {
    if (al_truthy(xaGtypEffCastBadP(ft, head(dyn)))) {
      return null;
    } else {
      return dyn;
    }
  } else {
    const ur = xaGtypCompatOne(vt, ft, dyn);
    if (al_truthy(head(ur))) {
      return tail(ur);
    } else {
      return null;
    }
  }
}

/**
 * Types `(get-or r k d)` (Section 4.4): presence-based, the default must fit the field's type on a declared record;
 * on an inferred literal record (pre-Wave-T15 map code such as a `'not-found` sentinel) the two types join.
 */
export function xaGtrecOpGetOr(fv: unknown, kt: unknown, dt: unknown, state: unknown, dyn: unknown): unknown {
  const k = xaGtrecKeyLit(kt, head(dyn));
  const fs = xaGtrecFFields(fv);
  const dd = xaGtypDeref(dt, head(dyn));
  const sp = al_vec_ref(state, 10n);
  if (((k === null) && al_truthy(xaGtrecFOpen(fv)) && al_truthy(sp))) {
    return xaGtrecErr(state, "dynamic-key read of an open record is any, rejected under --strict-types");
  } else if ((k === null)) {
    if (al_truthy(xaGtrecFOpen(fv))) {
      return cons(null, dyn);
    } else {
      return xaGtrecJoinAll(fs, dt, dyn, sp);
    }
  } else if ((xaAirOptBwHeadGroup(fs, k) === null)) {
    if (al_truthy(xaGtrecFRigidP(fv))) {
      return xaGtrecNoKey(state, k, fs);
    } else {
      return cons(dt, dyn);
    }
  } else {
    const f = xaAirOptBwHeadGroup(fs, k);
    const ft = nth(2n, f);
    const fit = (al_equal(dd, "nil") ? dyn : xaGtrecFits(dt, ft, dyn));
    if (((nth(1n, f) === null) && al_truthy(xaGtypJaWashP(dt, ft, head(dyn))))) {
      return xaGtypJoin2Strict(xaGtrecReadType(f), dt, dyn, sp);
    } else if (((fit === null) && (xaGtrecFRigidP(fv) === null) && (xaGtypEffCastBadP(ft, head(dyn)) === null))) {
      return xaGtypJoin2Strict(xaGtrecReadType(f), dt, dyn, sp);
    } else if ((fit === null)) {
      return xaGtrecErr(state, ("default for record key " + (k + (" expects " + (xaGtypFmtEval(ft, head(dyn), null) + (", got " + xaGtypFmtEval(dt, head(dyn), null)))))));
    } else if ((al_equal(dd, "nil") && (nth(1n, f) === null))) {
      return cons(xaGtypMkOpt(ft), fit);
    } else {
      return cons(ft, fit);
    }
  }
}

/** `record key :k expects T, got V`. */
export function xaGtrecBadVal(state: unknown, k: unknown, ft: unknown, vt: unknown, subst: unknown): unknown {
  return xaGtrecErr(state, ("record key " + (k + (" expects " + (xaGtypFmtEval(ft, subst, null) + (", got " + xaGtypFmtEval(vt, subst, null)))))));
}

/** Checks `put` of value type `vt` into every named key of a rigid record (a literal or a union key). */
export function xaGtrecPutRigidKeys(ks: unknown, fv: unknown, vt: unknown, state: unknown, dyn: unknown): unknown {
  if ((ks === null)) {
    return dyn;
  } else {
    const f = xaAirOptBwHeadGroup(xaGtrecFFields(fv), head(ks));
    if ((f === null)) {
      return xaGtrecNoKey(state, head(ks), xaGtrecFFields(fv));
    } else {
      const d1 = xaGtrecFits(vt, nth(2n, f), dyn);
      if ((d1 === null)) {
        return xaGtrecBadVal(state, head(ks), nth(2n, f), vt, head(dyn));
      } else {
        return xaGtrecPutRigidKeys(tail(ks), fv, vt, state, d1);
      }
    }
  }
}

/** Map type a literal record widens to once a non-literal key is written: `(map (K join sym) (V join fields))`. */
export function xaGtrecWidenMap(fs: unknown, kt: unknown, vt: unknown, dyn: unknown, strictP: unknown): unknown {
  if (al_truthy(xaGtrecNegClaimP(fs, head(dyn)))) {
    throw new Error("Type error: a record whose fields make a negative effect claim cannot widen to a map");
  } else {
    const jk = xaGtypJoin2Strict(kt, "sym", dyn, strictP);
    const jv = (
      al_eq(vt, sym("none"))
        ? xaGtrecJoinAll(fs, sym("none"), tail(jk), strictP)
        : xaGtrecJoinAll(fs, vt, tail(jk), strictP)
    );
    return cons(["g", "map", [head(jk), head(jv)]], tail(jv));
  }
}

/**
 * Types `(put r k v)` (Section 4.4): rigid records keep their type and check the value; literal records grow or
 * replace the field; a non-literal key widens a literal record to a map.
 */
export function xaGtrecOpPut(t0: unknown, fv: unknown, kt: unknown, vt: unknown, state: unknown, dyn: unknown): unknown {
  const k = xaGtrecKeyLit(kt, head(dyn));
  const ks = ((k === null) ? xaGtrecKeyUnion(kt, head(dyn)) : [k]);
  const pv = xaGtypPrimaryType(vt, head(dyn));
  if (al_truthy(xaGtrecFRigidP(fv))) {
    if ((ks === null)) {
      return xaGtrecErr(state, ("put on a record needs a declared key, got " + xaGtypFmtEval(kt, head(dyn), null)));
    } else {
      return cons(xaGtypResolveEval(t0, head(dyn), null), xaGtrecPutRigidKeys(ks, fv, pv, state, dyn));
    }
  } else if ((!(k === null))) {
    return cons(
      xaGtrecMk(xaGtrecFieldPut(xaGtrecFFields(fv), k, true, pv, null), nth(1n, fv), nth(2n, fv), nth(3n, fv)),
      dyn
    );
  } else {
    return xaGtrecWidenMap(xaGtrecFFields(fv), kt, pv, dyn, al_vec_ref(state, 10n));
  }
}

/**
 * Types `(del r k)` (Section 4.4): a rigid record may drop only an optional declared key; a literal record removes
 * the field functionally.
 */
export function xaGtrecOpDel(t0: unknown, fv: unknown, kt: unknown, state: unknown, dyn: unknown): unknown {
  const k = xaGtrecKeyLit(kt, head(dyn));
  const fs = xaGtrecFFields(fv);
  const f = ((k === null) ? null : xaAirOptBwHeadGroup(fs, k));
  if (((k === null) && al_truthy(xaGtrecFRigidP(fv)))) {
    return xaGtrecErr(state, ("del on a record needs a declared key, got " + xaGtypFmtEval(kt, head(dyn), null)));
  } else if ((k === null)) {
    return xaGtrecWidenMap(fs, kt, sym("none"), dyn, al_vec_ref(state, 10n));
  } else if (((f === null) && al_truthy(xaGtrecFRigidP(fv)))) {
    return xaGtrecNoKey(state, k, fs);
  } else if ((f === null)) {
    return cons(t0, dyn);
  } else if ((al_truthy(xaGtrecFRigidP(fv)) && al_eq(nth(1n, f), sym("has")))) {
    return cons(
      xaGtrecMk(xaGtrecFieldPut(fs, k, null, nth(2n, f), null), nth(1n, fv), nth(2n, fv), nth(3n, fv)),
      dyn
    );
  } else if (al_truthy(xaGtrecFRigidP(fv))) {
    if (al_truthy(nth(1n, f))) {
      return xaGtrecErr(state, ("cannot delete required record key " + k));
    } else {
      return cons(xaGtypResolveEval(t0, head(dyn), null), dyn);
    }
  } else {
    return cons(xaGtrecMk(xaGtrecFieldDel(fs, k, null), nth(1n, fv), nth(2n, fv), nth(3n, fv)), dyn);
  }
}

/** Singleton key types of a field list. */
export function xaGtrecKeyTypes(fields: unknown, acc: unknown): unknown {
  if ((fields === null)) {
    return reverse(acc);
  } else {
    return xaGtrecKeyTypes(tail(fields), cons(xaSymMk(head(head(fields))), acc));
  }
}

/**
 * Types `(map-keys r)`: a closed record lists the closed union of its keys (marked inferred for a literal record,
 * so the Wave-T12 open-dispatch rule applies under a catch-all); an open record lists `any`.
 */
export function xaGtrecOpKeys(fv: unknown, dyn: unknown): unknown {
  if (al_truthy(xaGtrecFOpen(fv))) {
    return cons(["g", "list", [null]], dyn);
  } else if ((xaGtrecFFields(fv) === null)) {
    return cons("nil", dyn);
  } else {
    return cons(
      [
        "g",
        "list",
        [
          xaGtypMkOrK(
            xaGtrecKeyTypes(xaGtrecFFields(fv), null),
            (al_truthy(xaGtrecFRigidP(fv)) ? null : sym("inf"))
          )
        ]
      ],
      dyn
    );
  }
}

/**
 * Merges two closed records' fields (Section 4.4): a key in one side keeps that side's field; in both with a
 * required right field takes the right field; with an optional right field joins both value types and is
 * required iff it is required in either input.
 */
export function xaGtrecMergeClosed(as: unknown, bs: unknown, dyn: unknown, acc: unknown): unknown {
  if (((as === null) && (bs === null))) {
    return cons(reverse(acc), dyn);
  } else if (((bs === null) || ((!(as === null)) && al_truthy(xaRecStrLt(head(head(as)), head(head(bs))))))) {
    return xaGtrecMergeClosed(tail(as), bs, dyn, cons(head(as), acc));
  } else if (((as === null) || al_truthy(xaRecStrLt(head(head(bs)), head(head(as)))))) {
    return xaGtrecMergeClosed(as, tail(bs), dyn, cons(head(bs), acc));
  } else if (al_truthy(nth(1n, head(bs)))) {
    return xaGtrecMergeClosed(tail(as), tail(bs), dyn, cons(head(bs), acc));
  } else {
    const jr = xaGtypJoin2Strict(nth(2n, head(as)), nth(2n, head(bs)), dyn, true);
    return xaGtrecMergeClosed(tail(as), tail(bs), tail(jr), cons([head(head(as)), nth(1n, head(as)), head(jr)], acc));
  }
}

/**
 * True when every optional key of `bs` is already declared in `as` (so merging closed `bs` onto open `as`
 * cannot expose an untyped extra key from `as` under an optional field of `bs`).
 */
export function xaGtrecOptInFieldsP(bs: unknown, as: unknown): unknown {
  if ((bs === null)) {
    return true;
  } else if ((al_truthy(nth(1n, head(bs))) || (!(xaAirOptBwHeadGroup(as, head(head(bs))) === null)))) {
    return xaGtrecOptInFieldsP(tail(bs), as);
  } else {
    return null;
  }
}

/**
 * Types `(map-merge r1 r2)`: two closed records merge per key; an open left record merged with a closed right
 * record (whose optional keys are all declared on the left) stays an open record; otherwise delegates to
 * `xa-gtrec-merge-widen`.
 */
export function xaGtrecOpMerge(t1: unknown, t2: unknown, state: unknown, dyn: unknown): unknown {
  const d1 = xaGtypDeref(t1, head(dyn));
  const d2 = xaGtypDeref(t2, head(dyn));
  if ((al_truthy(xaGtrecTermP(d1)) && al_truthy(xaGtrecTermP(d2)))) {
    const f1 = xaGtrecFlat(d1, head(dyn));
    const f2 = xaGtrecFlat(d2, head(dyn));
    const o1 = xaGtrecFOpen(f1);
    const o2 = xaGtrecFOpen(f2);
    if (((o1 === null) && (o2 === null))) {
      const mr = xaGtrecMergeClosed(xaGtrecFFields(f1), xaGtrecFFields(f2), dyn, null);
      return cons(
        xaGtrecMk(head(mr), null, null, (
          (al_truthy(xaGtrecFRigidP(f1)) && al_truthy(xaGtrecFRigidP(f2)))
            ? xaGtrecRigid()
            : xaGtrecLit()
        )),
        tail(mr)
      );
    } else if (((o2 === null) && al_truthy(xaGtrecOptInFieldsP(xaGtrecFFields(f2), xaGtrecFFields(f1))))) {
      const mr = xaGtrecMergeClosed(xaGtrecFFields(f1), xaGtrecFFields(f2), dyn, null);
      return cons(xaGtrecMk(head(mr), true, null, xaGtrecRigid()), tail(mr));
    } else {
      return xaGtrecMergeWiden(d1, d2, state, dyn);
    }
  } else {
    return xaGtrecMergeWiden(d1, d2, state, dyn);
  }
}

/**
 * `map-merge` fallback when operands are not a closed-record merge: merges a closed record with a typed/inferred
 * map cleanly, preserves negative-claim checks, and forbids widening records to untyped `map` under `--strict-types`.
 */
export function xaGtrecMergeWiden(d1: unknown, d2: unknown, state: unknown, dyn: unknown): unknown {
  const strictP = al_vec_ref(state, 10n);
  if (((al_truthy(xaGtrecTermP(d1)) &&
      al_truthy(xaGtrecNegClaimP(xaGtrecFFields(xaGtrecFlat(d1, head(dyn))), head(dyn)))) ||
    (al_truthy(xaGtrecTermP(d2)) &&
      al_truthy(xaGtrecNegClaimP(xaGtrecFFields(xaGtrecFlat(d2, head(dyn))), head(dyn)))))) {
    throw new Error("Type error: a record whose fields make a negative effect claim cannot widen to a map");
  } else if ((al_truthy(xaGtrecTermP(d1)) &&
    pairp(d2) &&
    al_truthy(xaStrIn(head(d2), "g", "m")) &&
    al_equal(nth(1n, d2), "map") &&
    al_equal(xaListLen(nth(2n, d2)), 2n))) {
    const rm = xaGtypRecMergeMap(d1, d2, dyn, strictP);
    if ((!(rm === null))) {
      return rm;
    } else if (al_truthy(strictP)) {
      throw new Error(("Type error in " + (al_vec_ref(state, 0n) + ": map-merge cannot widen open record to untyped map under --strict-types")));
    } else {
      return cons("map", dyn);
    }
  } else if ((al_truthy(xaGtrecTermP(d2)) &&
    pairp(d1) &&
    al_truthy(xaStrIn(head(d1), "g", "m")) &&
    al_equal(nth(1n, d1), "map") &&
    al_equal(xaListLen(nth(2n, d1)), 2n))) {
    const rm = xaGtypRecMergeMap(d2, d1, dyn, strictP);
    if ((!(rm === null))) {
      return rm;
    } else if (al_truthy(strictP)) {
      throw new Error(("Type error in " + (al_vec_ref(state, 0n) + ": map-merge cannot widen open record to untyped map under --strict-types")));
    } else {
      return cons("map", dyn);
    }
  } else if (al_truthy(strictP)) {
    throw new Error(("Type error in " + (al_vec_ref(state, 0n) + ": map-merge cannot widen open record to untyped map under --strict-types")));
  } else {
    return cons("map", dyn);
  }
}

/**
 * Type a unification variable binds to for actual `t1`: a closed literal record (inferred from `(map ':k v ...)`)
 * widens to `(map sym V)` like the map literal it replaces, so generic code over keyword maps (`(pick (map ':a 1)
 * (map ':b 2))`, a fold accumulator) keeps typing as before Wave-T15; declared records and negative claims stay.
 */
export function xaGtrecBindWiden(t1: unknown, subst: unknown): unknown {
  if ((xaGtrecTermP(t1) === null)) {
    return t1;
  } else {
    const fv = xaGtrecFlat(t1, subst);
    if ((al_truthy(xaGtrecFRigidP(fv)) ||
      al_truthy(xaGtrecFOpen(fv)) ||
      al_truthy(xaGtrecNegClaimP(xaGtrecFFields(fv), subst)))) {
      return t1;
    } else {
      const ct = xaGtrecCommonType(xaGtrecFFields(fv), subst, sym("none"));
      return ["g", "map", ["sym", (al_eq(ct, sym("none")) ? null : ct)]];
    }
  }
}

/**
 * Types a record operation site (`xa-gtrec-op-site-p`); returns `(type . dyn)`. The first `put` of a literal
 * chain `(map ':k v ...)` starts a closed literal record.
 */
export function xaGtrecOp(hn: unknown, args_orig: unknown, arg_vals: unknown, state: unknown, dyn: unknown): unknown {
  const op = xaGtrecOpName(xaBiName(hn));
  const t0 = xaGtypDeref(head(arg_vals), head(dyn));
  if (al_equal(op, "merge")) {
    return xaGtrecOpMerge(nth(0n, arg_vals), nth(1n, arg_vals), state, dyn);
  } else if ((al_equal(op, "put") && (xaGtrecTermP(t0) === null))) {
    return cons(
      xaGtrecMk([[xaGtrecKeyLit(nth(1n, arg_vals), head(dyn)), true, xaGtypPrimaryType(nth(2n, arg_vals), head(dyn))]], null, null, xaGtrecLit()),
      dyn
    );
  } else {
    const fv = xaGtrecFlat(t0, head(dyn));
    if (al_equal(op, "get")) {
      return xaGtrecOpGet(fv, nth(1n, arg_vals), state, dyn);
    } else if (al_equal(op, "get-or")) {
      return xaGtrecOpGetOr(fv, nth(1n, arg_vals), nth(2n, arg_vals), state, dyn);
    } else if (al_equal(op, "has")) {
      return cons("bool", dyn);
    } else if (al_equal(op, "put")) {
      return xaGtrecOpPut(t0, fv, nth(1n, arg_vals), nth(2n, arg_vals), state, dyn);
    } else if (al_equal(op, "del")) {
      return xaGtrecOpDel(t0, fv, nth(1n, arg_vals), state, dyn);
    } else if (al_equal(op, "len")) {
      return cons("i64", dyn);
    } else {
      return xaGtrecOpKeys(fv, dyn);
    }
  }
}

/**
 * `has` narrowing (Section 4.4.1): in the true branch of `(has r ':k)` on a local record `r`, an optional `:k`
 * becomes required (tagged `'has`, so `del` may still drop it). Returns the narrowed type, or nil when nothing narrows.
 */
export function xaGtrecNarrowHas(cur: unknown, k: unknown, subst: unknown): unknown {
  const d = xaGtypDeref(cur, subst);
  if ((xaGtrecTermP(d) === null)) {
    return null;
  } else {
    const fv = xaGtrecFlat(d, subst);
    const f = xaAirOptBwHeadGroup(xaGtrecFFields(fv), k);
    if (((f === null) || al_truthy(nth(1n, f)))) {
      return null;
    } else {
      return xaGtrecMk(xaGtrecFieldPut(xaGtrecFFields(fv), k, sym("has"), nth(2n, f), null), nth(1n, fv), nth(2n, fv), nth(3n, fv));
    }
  }
}

/** Formats the fields of a record for diagnostics (`(:host str) (:timeout :opt i64)`). */
export function xaGtrecFmtFields(fields: unknown, subst: unknown, acc: unknown): unknown {
  if ((fields === null)) {
    return acc;
  } else {
    const f = head(fields);
    const s = ("(" + (head(f) + ((al_truthy(nth(1n, f)) ? " " : " :opt ") + (xaGtypFmtEval(nth(2n, f), subst, null) + ")"))));
    return xaGtrecFmtFields(tail(fields), subst, (al_equal(acc, "") ? s : (acc + (" " + s))));
  }
}

/** Surface spelling of a record term (`(record (:host str) (:port i64) &open)`). */
export function xaGtrecFmt(t0: unknown, subst: unknown): unknown {
  const fv = xaGtrecFlat(t0, subst);
  const body = xaGtrecFmtFields(xaGtrecFFields(fv), subst, "");
  const tail_2 = ((!(xaGtrecFRow(fv) === null)) ? ("&open " + xaGtrecRowName(xaGtrecFRow(fv))) : (al_truthy(xaGtrecFOpen(fv)) ? "&open" : ""));
  return ("(record" + ((al_equal(body, "") ? "" : (" " + body)) + ((al_equal(tail_2, "") ? "" : (" " + tail_2)) + ")")));
}

/** First field type mismatch between paired actual/expected field types, as a `record key :k expects ...` message. */
export function xaGtrecWhyPairs(as: unknown, es: unknown, subst: unknown): unknown {
  if (((as === null) || (es === null))) {
    return null;
  } else if (al_truthy(xaRecStrLt(head(head(as)), head(head(es))))) {
    return xaGtrecWhyPairs(tail(as), es, subst);
  } else if (al_truthy(xaRecStrLt(head(head(es)), head(head(as))))) {
    return xaGtrecWhyPairs(as, tail(es), subst);
  } else if ((head(xaGtypUnifyLoop([cons(nth(2n, head(as)), nth(2n, head(es)))], subst)) === null)) {
    return al_or(
      xaGtrecWhy(nth(2n, head(as)), nth(2n, head(es)), subst),
      () => ("record key " + (head(head(es)) + (" expects " + (xaGtypFmtEval(nth(2n, head(es)), subst, null) + (", got " + xaGtypFmtEval(nth(2n, head(as)), subst, null))))))
    );
  } else {
    return xaGtrecWhyPairs(tail(as), tail(es), subst);
  }
}

/** First required expected field missing from the actual, or an optional one an open actual cannot rule out. */
export function xaGtrecWhyMissing(missing: unknown, aOpen: unknown): unknown {
  if ((missing === null)) {
    return null;
  } else if (al_truthy(nth(1n, head(missing)))) {
    return ("record is missing required key " + head(head(missing)));
  } else if (al_truthy(aOpen)) {
    return ("open record may hold key " + (head(head(missing)) + " at another type"));
  } else {
    return xaGtrecWhyMissing(tail(missing), aOpen);
  }
}

/** First expected required key that is only optional in the actual. */
export function xaGtrecWhyOptreq(as: unknown, es: unknown): unknown {
  if (((as === null) || (es === null))) {
    return null;
  } else if (al_truthy(xaRecStrLt(head(head(as)), head(head(es))))) {
    return xaGtrecWhyOptreq(tail(as), es);
  } else if (al_truthy(xaRecStrLt(head(head(es)), head(head(as))))) {
    return xaGtrecWhyOptreq(as, tail(es));
  } else if ((al_truthy(nth(1n, head(es))) && (nth(1n, head(as)) === null))) {
    return ("optional record key " + (head(head(as)) + (" cannot satisfy required key " + head(head(es)))));
  } else {
    return xaGtrecWhyOptreq(tail(as), tail(es));
  }
}

/** Explanation of why actual record `fa` does not fit expected record `fe`, or nil. */
export function xaGtrecWhyRr(fa: unknown, fe: unknown, subst: unknown): unknown {
  const c = xaGtrecCmp(xaGtrecFFields(fa), xaGtrecFFields(fe), true, null, null, null);
  const aOpen = xaGtrecFOpen(fa);
  return al_or(
    xaGtrecWhyOptreq(xaGtrecFFields(fa), xaGtrecFFields(fe)),
    () => al_or(
      xaGtrecWhyMissing(nth(3n, c), aOpen),
      () => al_or(
        (
          ((xaGtrecFOpen(fe) === null) && pairp(nth(2n, c)))
            ? ("closed record does not accept key " + head(head(nth(2n, c))))
            : null
        ),
        () => al_or(
          (
            ((xaGtrecFOpen(fe) === null) && al_truthy(aOpen))
              ? ("open record " + (xaGtrecFmt(xaGtrecOfFlat(fa), subst) + " does not fit a closed record"))
              : null
          ),
          () => al_or(
            (
              (pairp(xaGtrecFRow(fe)) && al_equal(head(xaGtrecFRow(fe)), "tp") && pairp(nth(2n, c)))
                ? ("row " + (xaGtrecRowName(xaGtrecFRow(fe)) + (" is rigid and absorbs no key; got " + head(head(nth(2n, c))))))
                : null
            ),
            () => al_or(
              xaGtrecWhyNegExtra(nth(2n, c), subst),
              () => xaGtrecWhyPairs(xaGtrecFFields(fa), xaGtrecFFields(fe), subst)
            )
          )
        )
      )
    )
  );
}

/** First extra actual field owing a negative effect claim, which an open expected record or row would forget. */
export function xaGtrecWhyNegExtra(extra: unknown, subst: unknown): unknown {
  if ((extra === null)) {
    return null;
  } else if (al_truthy(xaGtypEffClaimNegP(nth(2n, head(extra)), subst))) {
    return ("record key " + (head(head(extra)) + " carries a negative effect claim and cannot be forgotten by an open record or row"));
  } else {
    return xaGtrecWhyNegExtra(tail(extra), subst);
  }
}

/**
 * Explanation of a record-related mismatch between an actual and an expected type (or nil when neither side is a
 * record): missing / extra / optional keys, wrong field types, and maps that prove no record key.
 */
export function xaGtrecWhy(ta: unknown, te: unknown, subst: unknown): unknown {
  const a = xaGtypDeref(ta, subst);
  const e = xaGtypDeref(te, subst);
  if ((pairp(e) && al_equal(head(e), "?") && al_truthy(xaGtrecTermP(xaGtypDeref(nth(1n, e), subst))))) {
    return xaGtrecWhy(a, nth(1n, e), subst);
  } else if ((al_truthy(xaGtrecTermP(a)) && al_truthy(xaGtrecTermP(e)))) {
    return xaGtrecWhyRr(xaGtrecFlat(a, subst), xaGtrecFlat(e, subst), subst);
  } else if ((al_truthy(xaGtrecTermP(e)) &&
    pairp(a) &&
    (al_equal(head(a), "g") || al_equal(head(a), "m")) &&
    al_equal(nth(1n, a), "map"))) {
    return (xaGtypFmtEval(a, subst, null) + (" does not prove the keys of " + xaGtrecFmt(e, subst)));
  } else if ((al_truthy(xaGtrecTermP(a)) &&
    al_truthy(xaGtrecNegClaimP(xaGtrecFFields(xaGtrecFlat(a, subst)), subst)))) {
    return ("record " + (xaGtrecFmt(a, subst) + " carries a negative effect claim and cannot widen to a map"));
  } else {
    return null;
  }
}

/**
 * Raises the precise record mismatch message for an actual/expected pair when one applies (prefixed by the
 * checker's usual `Type error in <fn>:`), else returns nil so the caller raises its generic mismatch.
 */
export function xaGtrecRaiseWhy(state: unknown, ta: unknown, te: unknown, subst: unknown): unknown {
  const w = xaGtrecWhy(ta, te, subst);
  if ((w === null)) {
    return null;
  } else {
    return xaGtrecErr(state, w);
  }
}

/** Rebinds local `vnm` to its `has`-narrowed record type in `env` (unchanged when nothing narrows). */
export function xaGtrecNarrowHasEnv(vnm: unknown, k: unknown, env: unknown, dyn: unknown): unknown {
  const hit = xaAvlGet(vnm, head(env));
  if ((hit === null)) {
    return env;
  } else {
    const nt = xaGtrecNarrowHas(tail(hit), k, head(dyn));
    if ((nt === null)) {
      return env;
    } else {
      return xaGtypEnvPut(vnm, nt, env);
    }
  }
}

/** True when `fs` does not statically rule out a tag-5 PTW packed-vector / strbuf container. */
// local
function xaAirPtwParamFactsOkP(fs: unknown): unknown {
  if ((fs === null)) {
    return true;
  } else {
    const f = head(fs);
    if ((al_equal(al_str(f), "fix") || al_equal(al_str(f), "non-ptr"))) {
      return null;
    } else if ((pairp(f) && al_equal(al_str(head(f)), "tag") && pairp(tail(f)) && (!(nth(1n, f) === 5n)))) {
      return null;
    } else if ((pairp(f) && al_equal(al_str(head(f)), "kind") && pairp(tail(f)))) {
      const k = al_str(nth(1n, f));
      if ((al_equal(k, "f64-vec") ||
        al_equal(k, "f32-vec") ||
        al_equal(k, "i64-vec") ||
        al_equal(k, "i32-vec") ||
        al_equal(k, "u8-vec") ||
        al_equal(k, "strbuf"))) {
        return xaAirPtwParamFactsOkP(tail(fs));
      } else {
        return null;
      }
    } else {
      return xaAirPtwParamFactsOkP(tail(fs));
    }
  }
}

/** True when fact list `fs` carries an explicit packed-vector `(kind ...)` fact. */
// local
function xaAirPtwParamHasPvecKindP(fs: unknown): unknown {
  if ((fs === null)) {
    return null;
  } else if ((pairp(head(fs)) && al_equal(al_str(head(head(fs))), "kind") && pairp(tail(head(fs))))) {
    const k = al_str(nth(1n, head(fs)));
    return (
      al_equal(k, "f64-vec") ||
      (
        al_equal(k, "f32-vec") ||
        (
          al_equal(k, "i64-vec") ||
          (al_equal(k, "i32-vec") || (al_equal(k, "u8-vec") || al_equal(k, "strbuf")))
        )
      )
    );
  } else {
    return xaAirPtwParamHasPvecKindP(tail(fs));
  }
}

/** Partition eligible `val` params into `(kind-annotated-rev . unannotated-rev)` in parameter order. */
// local
function xaAirPtwPickPart(params: unknown, idx: bigint, kacc: unknown, uacc: unknown): unknown {
  if ((params === null)) {
    return cons(reverse(kacc), reverse(uacc));
  } else {
    const p = head(params);
    const fs = xaAirVParamFacts(p);
    const ok = (al_equal(al_str(xaAirVParamType(p)), "val") ? xaAirPtwParamFactsOkP(fs) : null);
    if ((!al_truthy(ok))) {
      return xaAirPtwPickPart(tail(params), al_wrap((idx + 1n)), kacc, uacc);
    } else {
      const ent = cons(idx, xaAirVParamName(p));
      if (al_truthy(xaAirPtwParamHasPvecKindP(fs))) {
        return xaAirPtwPickPart(tail(params), al_wrap((idx + 1n)), cons(ent, kacc), uacc);
      } else {
        return xaAirPtwPickPart(tail(params), al_wrap((idx + 1n)), kacc, cons(ent, uacc));
      }
    }
  }
}

/** Merge two ascending-by-index param lists `a` and `b` in ascending parameter-index order. */
// local
function xaAirPtwPickMerge(a: unknown, b: unknown, acc: unknown): unknown {
  if ((a === null)) {
    return xaRevPrepend(acc, b);
  } else if ((b === null)) {
    return xaRevPrepend(acc, a);
  } else if ((head(head(a)) < head(head(b)))) {
    return xaAirPtwPickMerge(tail(a), b, cons(head(a), acc));
  } else {
    return xaAirPtwPickMerge(a, tail(b), cons(head(b), acc));
  }
}

/**
 * Multi-param PTW param picker: prioritizes explicit packed-vector `(kind ...)` params over unannotated `val` params
 * (such as `bool`) before applying `limit`, keeping the selected list in ascending parameter-index order.
 */
export function xaAirPtwPickParams(params: unknown, idx: unknown, limit: unknown, acc: unknown): unknown {
  const _ = acc;
  const pr = xaAirPtwPickPart(params, idx, null, null);
  const ks = xaAirPtwTakeN(head(pr), limit, null);
  const rem = al_wrap((limit - xaListLen(ks)));
  const us = ((rem > 0n) ? xaAirPtwTakeN(tail(pr), rem, null) : null);
  return xaAirPtwPickMerge(ks, us, null);
}

/** Extract kind symbol and object-provenance root from a PTW state entry `(kind . root)` (or nil). */
export function xaAirPtwVk(v: unknown): unknown {
  if (pairp(v)) {
    return head(v);
  } else {
    return v;
  }
}

export function xaAirPtwVroot(v: unknown): unknown {
  if (pairp(v)) {
    return tail(v);
  } else {
    return null;
  }
}

/** Lattice meet of two PTW entries `(kind . root)`: keeps kind when equal, and keeps root only when equal & non-nil. */
export function xaAirPtwMeetVal(v1: unknown, v2: unknown): unknown {
  const k1 = xaAirPtwVk(v1);
  const k2 = xaAirPtwVk(v2);
  if (((k1 === null) || (!(al_eq(k1, k2))))) {
    return null;
  } else {
    const r1 = xaAirPtwVroot(v1);
    const r2 = xaAirPtwVroot(v2);
    return cons(k1, (((!(r1 === null)) && al_equal(r1, r2)) ? r1 : null));
  }
}

/** Resolve the required PTW kind symbol for param index `pidx` from either a single kind symbol or a `pidx -> kind` map. */
export function xaAirPtwParamKind(sk: unknown, pidx: unknown): unknown {
  if ((sk === null)) {
    return null;
  } else if ((symbolp(sk) && al_truthy(xaAirPtwKindOkP(sk)))) {
    return sk;
  } else if (mapp(sk)) {
    return (sk.get(pidx) ?? null);
  } else {
    return null;
  }
}

/** Seed entry PTW state `pnm -> (kind . pnm)` for each `(pidx . pnm)` in `plist` using per-param kind `sk`. */
export function xaAirPtwSeedEst(plist: unknown, sk: unknown, acc: unknown): unknown {
  if ((plist === null)) {
    return acc;
  } else {
    const p = head(plist);
    const pk = xaAirPtwParamKind(sk, head(p));
    return xaAirPtwSeedEst(tail(plist), sk, ((pk === null) ? acc : mapPut(acc, tail(p), cons(pk, tail(p)))));
  }
}

// local
function xaAirPtwLocalXfer(insts: unknown, i: unknown, n: unknown, st: unknown): unknown {
  if ((i >= n)) {
    return st;
  } else {
    const ins = xaAirVInstAt(insts, i);
    const op = xaAirPwfOp(ins);
    const args = xaAirInstArgs(ins);
    const dst = xaAirPwfDst(ins);
    if ((al_equal(op, "l.copy") || al_equal(op, "h.refine"))) {
      const v = (pairp(args) ? xaAirPwfVar(head(args)) : null);
      const vk = ((v === null) ? null : (st.get(v) ?? null));
      const st1 = ((dst === null) ? st : ((vk === null) ? xaAirPwfKill(st, dst) : mapPut(st, dst, vk)));
      return xaAirPtwLocalXfer(insts, al_wrap((i + 1n)), n, st1);
    } else if ((al_equal(op, "l.select") && (xaListLen(args) === 3n) && (!(dst === null)))) {
      const va = xaAirPwfVar(nth(1n, args));
      const vb = xaAirPwfVar(nth(2n, args));
      const mv = (
        ((va === null) || (vb === null))
          ? null
          : xaAirPtwMeetVal((st.get(va) ?? null), (st.get(vb) ?? null))
      );
      const st1 = ((mv === null) ? xaAirPwfKill(st, dst) : mapPut(st, dst, mv));
      return xaAirPtwLocalXfer(insts, al_wrap((i + 1n)), n, st1);
    } else if ((al_equal(op, "call.rt") && al_truthy(xaAirPtwFbipRtP(xaAirVCalleeName(args))))) {
      const fk = xaAirPwfRtKind(xaAirVCalleeName(args));
      const v = ((pairp(args) && pairp(tail(args))) ? xaAirPwfVar(nth(1n, args)) : null);
      const ve = ((v === null) ? null : (st.get(v) ?? null));
      const st1 = (
        ((!(v === null)) && al_eq(xaAirPtwVk(ve), fk) && (!(dst === null)))
          ? mapPut(st, dst, ve)
          : xaAirPtwKillDsts(xaAirInstDsts(ins), st)
      );
      return xaAirPtwLocalXfer(insts, al_wrap((i + 1n)), n, st1);
    } else {
      return xaAirPtwLocalXfer(insts, al_wrap((i + 1n)), n, xaAirPtwKillDsts(xaAirInstDsts(ins), st));
    }
  }
}

// local
function xaAirPtwLocalPass(rpo: unknown, blocks: unknown, preds: unknown, deadf: unknown, exits: unknown, entrySt: unknown, strictP: unknown): unknown {
  if ((rpo === null)) {
    return exits;
  } else {
    const b = head(rpo);
    if (deadf.has(b)) {
      return xaAirPtwLocalPass(tail(rpo), blocks, preds, deadf, exits, entrySt, strictP);
    } else {
      const blk = al_vec_ref(blocks, b);
      const es = (preds.get(b) ?? null);
      const bps = xaAirBlkParams(blk);
      const st0 = (((b === 0n) && (es === null)) ? entrySt : ((b === 0n) ? tail(xaAirPtwJoinEdges(es, exits, bps, entrySt, new Map(), null, strictP, deadf)) : (() => {
        const jr = xaAirPtwJoinEdges(es, exits, bps, new Map(), new Map(), true, strictP, deadf);
        return xaAirR2mMergeMap(mapKeys(tail(jr)), tail(jr), xaAirPtwKillParams(bps, head(jr)));
      })()));
      const insts = xaAirBlkInsts(blk);
      const st1 = xaAirPtwLocalXfer(insts, 0n, xaAirVNinsts(insts), st0);
      return xaAirPtwLocalPass(tail(rpo), blocks, preds, deadf, mapPut(exits, b, st1), entrySt, strictP);
    }
  }
}

// local
function xaAirPtwLocalFp(rpo: unknown, blocks: unknown, preds: unknown, deadf: unknown, est: unknown, exits: unknown, prev: unknown, rounds: unknown): unknown {
  if ((rounds <= 0n)) {
    return null;
  } else {
    const nex = xaAirPtwLocalPass(rpo, blocks, preds, deadf, exits, est, al_bool((!(prev === null))));
    if (((!(prev === null)) && al_equal(nex, prev))) {
      return nex;
    } else {
      return xaAirPtwLocalFp(rpo, blocks, preds, deadf, est, nex, nex, al_wrap((rounds - 1n)));
    }
  }
}

export function xaAirPtwLocalSitesOkP(rpo: unknown, blocks: unknown, preds: unknown, deadf: unknown, sites: unknown, plist: unknown, sk: unknown): unknown {
  const est = xaAirPtwSeedEst(plist, sk, new Map());
  const ex = xaAirPtwLocalFp(rpo, blocks, preds, deadf, est, new Map(), null, 8n);
  return ((!(ex === null)) ? xaAirPtwSitesOkP(sites, ex) : null);
}

/** Append pairwise pointer-disjointness checks `v-vb != ptw_vb[_j]` for all `0 <= j < k`; returns `(final-cond . rev-insts)`. */
// local
function xaAirPtwWrapDisjIns(vVb: unknown, curC: unknown, ks: unknown, k: bigint, j: bigint, acc: unknown): unknown {
  if ((j >= k)) {
    return cons(curC, reverse(acc));
  } else {
    const js = ((j === 0n) ? "" : ("_" + al_str(j)));
    const vj = ("ptw_vb" + js);
    const vDx = ("ptw_dx" + (ks + js));
    const vDs = ("ptw_ds" + (ks + js));
    const vTd = ("ptw_td" + (ks + js));
    const i0 = xaAirMkInst([[vDx, "i64"]], "l.xor", [[sym("var"), vVb], [sym("var"), vj]], null, null, null);
    const i1 = xaAirMkInst(
      [[vDs, "i64"]],
      "l.select",
      [[sym("var"), curC], [sym("var"), vDx], [sym("imm-i"), 0n]],
      null,
      null,
      null
    );
    const i2 = xaAirMkInst([[vTd, "b1"]], "l.ne", [[sym("var"), vDs], [sym("imm-i"), 0n]], null, null, null);
    return xaAirPtwWrapDisjIns(vVb, vTd, ks, k, al_wrap((j + 1n)), cons(i2, cons(i1, cons(i0, acc))));
  }
}

/** Emit chained `(tag==5, pairwise disjoint, subtag==sub_k, rt_w1d_vec_writable)` guard blocks for each `(pidx . _)` in `plist`. */
export function xaAirPtwWrapChecks(plist: unknown, k: unknown, bid: unknown, wvs: unknown, sk: unknown, fbref: unknown, acc: unknown): unknown {
  if ((plist === null)) {
    return reverse(acc);
  } else {
    const pidx = head(head(plist));
    const sub = xaAirPwfSubtag(xaAirPtwParamKind(sk, pidx));
    const vp = nth(pidx, wvs);
    const ks = ((k === 0n) ? "" : ("_" + al_str(k)));
    const nxt = ((tail(plist) === null) ? "ptw_go" : ("ptw_tg_" + al_str(al_wrap((k + 1n)))));
    const vVb = ("ptw_vb" + ks);
    const vT = ("ptw_t" + ks);
    const vTc = ("ptw_tc" + ks);
    const vH = ("ptw_h" + ks);
    const vSt = ("ptw_st" + ks);
    const vHc = ("ptw_hc" + ks);
    const vOb = ("ptw_ob" + ks);
    const vOw = ("ptw_ow" + ks);
    const vOc = ("ptw_oc" + ks);
    const tgBase = [
      xaAirMkInst([[vVb, "i64"]], "l.val.bits", [vp], null, null, null),
      xaAirMkInst([[vT, "i64"]], "l.and", [[sym("var"), vVb], [sym("imm-i"), 7n]], null, null, null),
      xaAirMkInst([[vTc, "b1"]], "l.eq", [[sym("var"), vT], [sym("imm-i"), 5n]], null, null, null)
    ];
    const dj = ((k === 0n) ? cons(vTc, null) : xaAirPtwWrapDisjIns(vVb, vTc, ks, k, 0n, null));
    const tgIns = ((k === 0n) ? tgBase : xaAppendFast(tgBase, tail(dj)));
    const tgC = head(dj);
    const bTg = xaAirMkBlk(
      bid,
      ("ptw_tg" + ks),
      null,
      xaAirListToVec(tgIns),
      xaAirMkTerm("br", [[sym("var"), tgC], [sym("blk-ref"), ("ptw_hd" + ks), null], fbref], null, null),
      null
    );
    const bHd = xaAirMkBlk(
      al_wrap((bid + 1n)),
      ("ptw_hd" + ks),
      null,
      xaAirListToVec(
        [
          xaAirMkInst(
            [[vH, "i64"]],
            "l.load",
            [[sym("imm-type"), "i64"], vp, [sym("imm-i"), -5n]],
            null,
            null,
            null
          ),
          xaAirMkInst([[vSt, "i64"]], "l.and", [[sym("var"), vH], [sym("imm-i"), 248n]], null, null, null),
          xaAirMkInst([[vHc, "b1"]], "l.eq", [[sym("var"), vSt], [sym("imm-i"), sub]], null, null, null)
        ]
      ),
      xaAirMkTerm("br", [[sym("var"), vHc], [sym("blk-ref"), ("ptw_ow" + ks), null], fbref], null, null),
      null
    );
    const bOw = xaAirMkBlk(
      al_wrap((bid + 2n)),
      ("ptw_ow" + ks),
      null,
      xaAirListToVec(
        [
          xaAirMkInst([[vOb, "i64"]], "l.sub", [[sym("var"), vVb], [sym("imm-i"), 5n]], null, null, null),
          xaAirMkInst(
            [[vOw, "i64"]],
            "call.rt",
            [[sym("imm-sym"), "rt_w1d_vec_writable"], [sym("var"), vOb]],
            null,
            null,
            null
          ),
          xaAirMkInst([[vOc, "b1"]], "l.ne", [[sym("var"), vOw], [sym("imm-i"), 0n]], null, null, null)
        ]
      ),
      xaAirMkTerm("br", [[sym("var"), vOc], [sym("blk-ref"), nxt, null], fbref], null, null),
      null
    );
    return xaAirPtwWrapChecks(tail(plist), al_wrap((k + 1n)), al_wrap((bid + 3n)), wvs, sk, fbref, cons(bOw, cons(bHd, cons(bTg, acc))));
  }
}

/** True when any callee in `cs` is an external tailcall or reaches a candidate already in `ext-tc`. */
// local
function xaAirPtwHasExtTcP(cs: unknown, cands: unknown, roFns: unknown, extTc: unknown): unknown {
  if ((cs === null)) {
    return null;
  } else {
    const c = head(cs);
    const tag = head(c);
    const cn = head(tail(c));
    if ((extTc.has(cn) || (al_eq(tag, sym("tc")) && (!cands.has(cn)) && (!roFns.has(cn))))) {
      return true;
    } else {
      return xaAirPtwHasExtTcP(tail(cs), cands, roFns, extTc);
    }
  }
}

/** One fixpoint pass marking candidates in `ks` that can exit via an external `tailcall`. */
// local
function xaAirPtwExtTcStep(ks: unknown, cands: unknown, roFns: unknown, extTc: unknown, chg: unknown): unknown {
  if ((ks === null)) {
    return cons(extTc, chg);
  } else {
    const nm = head(ks);
    if (extTc.has(nm)) {
      return xaAirPtwExtTcStep(tail(ks), cands, roFns, extTc, chg);
    } else {
      const r = (cands.get(nm) ?? null);
      if (al_truthy(xaAirPtwHasExtTcP(al_vec_ref(r, 5n), cands, roFns, extTc))) {
        return xaAirPtwExtTcStep(tail(ks), cands, roFns, mapPut(extTc, nm, true), true);
      } else {
        return xaAirPtwExtTcStep(tail(ks), cands, roFns, extTc, chg);
      }
    }
  }
}

/** Compute the closed set of candidates in `cands` that may transitively exit via an external `tailcall` (fails closed). */
export function xaAirPtwExtTcSet(cands: unknown, roFns: unknown, extTc: unknown, rounds: unknown): unknown {
  if ((rounds <= 0n)) {
    return cands;
  } else {
    const pr = xaAirPtwExtTcStep(mapKeys(cands), cands, roFns, extTc, null);
    if (al_truthy(tail(pr))) {
      return xaAirPtwExtTcSet(cands, roFns, head(pr), al_wrap((rounds - 1n)));
    } else {
      return head(pr);
    }
  }
}

/** Collect all parameter and instruction destination names in `blocks` into map `taken` for fresh SSA naming. */
// local
function xaAirBrsTakenInsts(insts: unknown, i: bigint, n: bigint, taken: unknown): unknown {
  if ((i >= n)) {
    return taken;
  } else {
    const ds = xaAirInstDsts(xaAirVInstAt(insts, i));
    return xaAirBrsTakenInsts(insts, al_wrap((i + 1n)), n, (pairp(ds) ? xaAirPwfGcDefDsts(ds, taken) : taken));
  }
}

/** Collect all block parameter and instruction destination names across `blocks[i..nb-1]`. */
// local
function xaAirBrsTakenBlks(blocks: unknown, i: bigint, nb: bigint, taken: unknown): unknown {
  if ((i >= nb)) {
    return taken;
  } else {
    const blk = al_vec_ref(blocks, i);
    const t1 = xaAirPwfGcDefDsts(xaAirBlkParams(blk), taken);
    const insts = xaAirBlkInsts(blk);
    return xaAirBrsTakenBlks(blocks, al_wrap((i + 1n)), nb, xaAirBrsTakenInsts(insts, 0n, xaAirVNinsts(insts), t1));
  }
}

/** Build a map from block name to block vector for `blocks[i..nb-1]`. */
// local
function xaAirBrsBlkMap(blocks: unknown, i: bigint, nb: bigint, m: unknown): unknown {
  if ((i >= nb)) {
    return m;
  } else {
    const blk = al_vec_ref(blocks, i);
    return xaAirBrsBlkMap(blocks, al_wrap((i + 1n)), nb, mapPut(m, xaAirBlkName(blk), blk));
  }
}

/** Pick a fresh SSA name `brc_<k>` not in `taken`: returns `(name k1 taken1)`. */
// local
function xaAirBrsFresh(k: bigint, taken: unknown): unknown {
  const nm = ("brc_" + numberToString(k));
  if (taken.has(nm)) {
    return xaAirBrsFresh(al_wrap((k + 1n)), taken);
  } else {
    return [nm, al_wrap((k + 1n)), mapPut(taken, nm, true)];
  }
}

/** True when `op` is a valid typed operand for an `l.select` arm of type `ty` (`val` or `i64`). */
// local
function xaAirBrsArmOkP(op: unknown, ty: unknown): unknown {
  const tag = xaAirVOpTag(op);
  if (al_eq(tag, sym("var"))) {
    return true;
  } else if (al_equal(ty, "i64")) {
    return al_eq(tag, sym("imm-i"));
  } else if (al_equal(ty, "val")) {
    return (al_eq(tag, sym("imm-nil")) || al_eq(tag, sym("imm-t")));
  } else {
    return null;
  }
}

/** True when `ins` is a pure zero-effect scalar `h.const` (`(i N)`, `nil`, or `t`) safe to hoist into a dominating `br`. */
// local
function xaAirBrsSimpleConstP(ins: unknown): unknown {
  const op = xaAirOptLicmOpstr(xaAirInstOp(ins));
  const dsts = xaAirInstDsts(ins);
  const args = xaAirInstArgs(ins);
  return (
    al_equal(op, "h.const")
      ? (
        (xaAirInstAttrs(ins) === null)
          ? (
            pairp(dsts)
              ? (
                (tail(dsts) === null)
                  ? (
                    pairp(args)
                      ? (
                        (tail(args) === null)
                          ? (() => {
                            const tag = xaAirVOpTag(head(args));
                            return (al_eq(tag, sym("imm-i")) || (al_eq(tag, sym("imm-nil")) || al_eq(tag, sym("imm-t"))));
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
      )
      : null
  );
}

/** Replace occurrences of `(var old-nm)` with `(var new-nm)` across jump argument list `args`. */
// local
function xaAirBrsSubstArgs(args: unknown, oldNm: unknown, newNm: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return reverse(acc);
  } else {
    const a = head(args);
    return xaAirBrsSubstArgs(tail(args), oldNm, newNm, cons(
      ((al_truthy(xaAirOptLicmVarP(a)) && al_equal(xaAirVOpArg1(a), oldNm)) ? [sym("var"), newNm] : a),
      acc
    ));
  }
}

/** Count occurrences of `(var nm)` inside operand list `ops` (Stage-0 tail-only worklist). */
// local
function xaAirBrsCountInOps(ops: unknown, nm: unknown, acc: bigint): bigint {
  if ((ops === null)) {
    return acc;
  } else {
    const a = head(ops);
    const t0 = xaAirVOpTag(a);
    if ((al_eq(t0, sym("var")) && al_equal(xaAirVOpArg1(a), nm))) {
      return xaAirBrsCountInOps(tail(ops), nm, al_wrap((acc + 1n)));
    } else if (al_eq(t0, sym("blk-ref"))) {
      return xaAirBrsCountInOps(xaAppendFast(nth(2n, a), tail(ops)), nm, acc);
    } else if (al_eq(t0, sym("sw-arm"))) {
      return xaAirBrsCountInOps(cons(nth(2n, a), tail(ops)), nm, acc);
    } else {
      return xaAirBrsCountInOps(tail(ops), nm, acc);
    }
  }
}

/** Accumulate SSA variable uses across instructions `insts[i..n-1]`. */
// local
function xaAirBrsAddUsesInsts(insts: unknown, i: bigint, n: bigint, usesM: unknown): unknown {
  if ((i >= n)) {
    return usesM;
  } else {
    return xaAirBrsAddUsesInsts(insts, al_wrap((i + 1n)), n, xaAirR2u64UcntOps(xaAirInstArgs(xaAirVInstAt(insts, i)), usesM));
  }
}

/** Build a function-wide map from SSA variable name to total use count across `blocks[i..nb-1]`. */
// local
function xaAirBrsCountUsesBlks(blocks: unknown, i: bigint, nb: bigint, usesM: unknown): unknown {
  if ((i >= nb)) {
    return usesM;
  } else {
    const blk = al_vec_ref(blocks, i);
    const insts = xaAirBlkInsts(blk);
    const u1 = xaAirBrsAddUsesInsts(insts, 0n, xaAirVNinsts(insts), usesM);
    const tm = xaAirBlkTerm(blk);
    return xaAirBrsCountUsesBlks(blocks, al_wrap((i + 1n)), nb, ((tm === null) ? u1 : xaAirR2u64UcntOps(xaAirTermArgs(tm), u1)));
  }
}

/**
 * Resolve branch target `bref` through at most one 0-param non-handler empty or 1-const `(jump J ...)` block,
 * refusing to bypass any 1-const block whose defined SSA value is referenced outside its own jump args.
 * Returns `(target-name hoisted-insts jump-args k1 taken1)`.
 */
// local
function xaAirBrsResolveArm(bref: unknown, blkName: unknown, bmap: unknown, usesM: unknown, k: bigint, taken: unknown): unknown {
  const tgt = nth(1n, bref);
  const args = nth(2n, bref);
  const b = (((args === null) && (!(al_equal(tgt, blkName)))) ? (bmap.get(tgt) ?? null) : null);
  const tm = ((b === null) ? null : xaAirBlkTerm(b));
  const tas = ((tm === null) ? null : xaAirTermArgs(tm));
  if (((!(b === null)) &&
    (xaAirBlkParams(b) === null) &&
    (!(al_truthy(xaAirOptTagsHasP(xaAirBlkAttrs(b), "handler")))) &&
    (!(tm === null)) &&
    al_equal(xaAirOptLicmOpstr(xaAirTermOp(tm)), "jump") &&
    pairp(tas) &&
    (tail(tas) === null) &&
    pairp(head(tas)) &&
    al_eq(head(head(tas)), sym("blk-ref")) &&
    (!(al_equal(nth(1n, head(tas)), tgt))) &&
    (!(al_equal(nth(1n, head(tas)), blkName))))) {
    const jref = head(tas);
    const jnm = nth(1n, jref);
    const jargs = nth(2n, jref);
    const insts = xaAirBlkInsts(b);
    const ni = xaAirVNinsts(insts);
    if ((ni === 0n)) {
      return [jnm, null, jargs, k, taken];
    } else if (((ni === 1n) && al_truthy(xaAirBrsSimpleConstP(xaAirVInstAt(insts, 0n))))) {
      const ins0 = xaAirVInstAt(insts, 0n);
      const d0 = head(xaAirInstDsts(ins0));
      const oldNm = xaAirVDstName(d0);
      const totU = (() => {
        const u = (usesM.get(oldNm) ?? null);
        if ((u === null)) {
          return 0n;
        } else {
          return u;
        }
      })();
      const jU = xaAirBrsCountInOps(jargs, oldNm, 0n);
      if ((!(totU === jU))) {
        return [tgt, null, args, k, taken];
      } else {
        const fr = xaAirBrsFresh(k, taken);
        const nm = nth(0n, fr);
        const cins = xaAirMkInst(
          [cons(nm, tail(d0))],
          "h.const",
          xaAirInstArgs(ins0),
          xaAirInstFacts(ins0),
          xaAirInstSrc(ins0),
          null
        );
        const nargs = xaAirBrsSubstArgs(jargs, oldNm, nm, null);
        return [jnm, [cins], nargs, nth(1n, fr), nth(2n, fr)];
      }
    } else {
      return [tgt, null, args, k, taken];
    }
  } else {
    return [tgt, null, args, k, taken];
  }
}

/** True when `fs` is a single `fix` fact list (`'(fix)` or `'("fix")`). */
// local
function xaAirBrsFixOnlyP(fs: unknown): unknown {
  return (pairp(fs) && (al_bool((tail(fs) === null)) && al_equal(al_str(head(fs)), "fix")));
}

/** True when `op` is a `var` in `fix-m` (freshly hoisted `h.const (i N)` with `fix` fact). */
// local
function xaAirBrsIsFixOpP(op: unknown, fixM: unknown): unknown {
  return (al_truthy(xaAirOptLicmVarP(op)) ? al_bool(fixM.has(xaAirVOpArg1(op))) : null);
}

/** Record hoisted `(h.const (i N))` var names into `fix-m` so `l.select` safely preserves `(facts fix)`. */
// local
function xaAirBrsMarkFix(cinsts: unknown, fixM: unknown): unknown {
  if ((cinsts === null)) {
    return fixM;
  } else {
    const ins = head(cinsts);
    const a0 = head(xaAirInstArgs(ins));
    const nm = xaAirVDstName(head(xaAirInstDsts(ins)));
    return xaAirBrsMarkFix(tail(cinsts), (
      (al_eq(xaAirVOpTag(a0), sym("imm-i")) && al_truthy(xaAirVHasFactP(xaAirInstFacts(ins), "fix")))
        ? mapPut(fixM, nm, true)
        : fixM
    ));
  }
}

/** Match `(tps, targs, fargs)` of a same-target `br cond (T targs) (T fargs)` into `(sels rargs k taken)` or nil. */
// local
function xaAirBrsMatch(condOp: unknown, tps: unknown, targs: unknown, fargs: unknown, ndiff: bigint, k: bigint, taken: unknown, fixM: unknown, sels: unknown, rargs: unknown): unknown {
  if (((tps === null) && (targs === null) && (fargs === null))) {
    return [reverse(sels), reverse(rargs), k, taken];
  } else if (((tps === null) || (targs === null) || (fargs === null))) {
    return null;
  } else if (al_equal(head(targs), head(fargs))) {
    return xaAirBrsMatch(condOp, tail(tps), tail(targs), tail(fargs), ndiff, k, taken, fixM, sels, cons(head(targs), rargs));
  } else if ((ndiff >= 2n)) {
    return null;
  } else {
    const p = head(tps);
    const ty = xaAirOptLicmOpstr(nth(1n, p));
    const pfs = ((xaListLen(p) >= 3n) ? nth(2n, p) : null);
    const ta = head(targs);
    const fa = head(fargs);
    const bothFix = (
      al_equal(ty, "val")
        ? (al_truthy(xaAirBrsIsFixOpP(ta, fixM)) ? xaAirBrsIsFixOpP(fa, fixM) : null)
        : null
    );
    const factsOk = ((pfs === null) ? true : (al_truthy(bothFix) ? xaAirBrsFixOnlyP(pfs) : null));
    if ((al_truthy(factsOk) &&
      (al_equal(ty, "val") || al_equal(ty, "i64")) &&
      al_truthy(xaAirBrsArmOkP(ta, ty)) &&
      al_truthy(xaAirBrsArmOkP(fa, ty)))) {
      const fr = xaAirBrsFresh(k, taken);
      const nm = nth(0n, fr);
      const sfs = (al_truthy(bothFix) ? ["fix"] : null);
      const ins = xaAirMkInst([[nm, ty]], "l.select", [condOp, ta, fa], sfs, null, null);
      return xaAirBrsMatch(condOp, tail(tps), tail(targs), tail(fargs), al_wrap((ndiff + 1n)), nth(1n, fr), nth(2n, fr), fixM, cons(ins, sels), cons([sym("var"), nm], rargs));
    } else {
      return null;
    }
  }
}

/** Append a small list of `h.const`/`l.select` instructions onto `insts` (vector). */
// local
function xaAirBrsAppendInsts(insts: unknown, extra: unknown): unknown {
  if ((extra === null)) {
    return insts;
  } else {
    const n = xaAirVNinsts(insts);
    const lst = xaAirBrsInstsToList(insts, 0n, n, null);
    return xaAirListToVec(xaAppendFast(lst, extra));
  }
}

/** Convert instruction vector `insts[i..n-1]` into a list. */
// local
function xaAirBrsInstsToList(insts: unknown, i: bigint, n: bigint, acc: unknown): unknown {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    return xaAirBrsInstsToList(insts, al_wrap((i + 1n)), n, cons(xaAirVInstAt(insts, i), acc));
  }
}

/**
 * Rewrite same-target and 1-const-diamond `(br c T E)` blocks in `blocks[i..nb-1]` to `l.select` + `(jump (J r...))`.
 * Same-target `(br c T T)` folds directly to `T` without bypassing `T` (preserving SSA defs inside `T`).
 */
// local
function xaAirBrsRewriteBlks(blocks: unknown, i: bigint, nb: bigint, bmap: unknown, usesM: unknown, k: bigint, taken: unknown, acc: unknown, changed: unknown): unknown {
  if ((i >= nb)) {
    return cons(changed, xaAirListToVec(reverse(acc)));
  } else {
    const blk = al_vec_ref(blocks, i);
    const bnm = xaAirBlkName(blk);
    const term = xaAirBlkTerm(blk);
    const targs = ((term === null) ? null : xaAirTermArgs(term));
    const isBr = (
      (!(term === null))
        ? (
          al_equal(xaAirOptLicmOpstr(xaAirTermOp(term)), "br")
            ? (
              (xaListLen(targs) === 3n)
                ? (
                  al_truthy(xaAirOptLicmVarP(nth(0n, targs)))
                    ? (
                      pairp(nth(1n, targs)) &&
                      (
                        al_eq(head(nth(1n, targs)), sym("blk-ref")) &&
                        (pairp(nth(2n, targs)) && al_eq(head(nth(2n, targs)), sym("blk-ref")))
                      )
                    )
                    : null
                )
                : null
            )
            : null
        )
        : null
    );
    const rawSame = (al_truthy(isBr) ? al_equal(nth(1n, nth(1n, targs)), nth(1n, nth(2n, targs))) : null);
    const r1 = ((!al_truthy(isBr)) ? null : (al_truthy(rawSame) ? [nth(1n, nth(1n, targs)), null, nth(2n, nth(1n, targs)), k, taken] : xaAirBrsResolveArm(nth(1n, targs), bnm, bmap, usesM, k, taken)));
    const r2 = ((!al_truthy(isBr)) ? null : (al_truthy(rawSame) ? [nth(1n, nth(2n, targs)), null, nth(2n, nth(2n, targs)), k, taken] : xaAirBrsResolveArm(nth(2n, targs), bnm, bmap, usesM, nth(3n, r1), nth(4n, r1))));
    const sameJ = (
      al_truthy(isBr)
        ? (al_equal(nth(0n, r1), nth(0n, r2)) && al_bool((!(al_equal(nth(0n, r1), bnm)))))
        : null
    );
    const tblk = (al_truthy(sameJ) ? (bmap.get(nth(0n, r1)) ?? null) : null);
    const tblkOk = (
      al_bool((!(tblk === null))) &&
      al_bool((!(al_truthy(xaAirOptTagsHasP(xaAirBlkAttrs(tblk), "handler")))))
    );
    const fixM = (
      (!al_truthy(tblkOk))
        ? new Map()
        : xaAirBrsMarkFix(nth(1n, r2), xaAirBrsMarkFix(nth(1n, r1), new Map()))
    );
    const m = (
      (!al_truthy(tblkOk))
        ? null
        : xaAirBrsMatch(nth(0n, targs), xaAirBlkParams(tblk), nth(2n, r1), nth(2n, r2), 0n, nth(3n, r2), nth(4n, r2), fixM, null, null)
    );
    if ((m === null)) {
      return xaAirBrsRewriteBlks(blocks, al_wrap((i + 1n)), nb, bmap, usesM, k, taken, cons(blk, acc), changed);
    } else {
      const extra = xaAppendFast(nth(1n, r1), xaAppendFast(nth(1n, r2), nth(0n, m)));
      const ninsts = xaAirBrsAppendInsts(xaAirBlkInsts(blk), extra);
      const nterm = xaAirMkTerm("jump", [[sym("blk-ref"), nth(0n, r1), nth(1n, m)]], xaAirTermSrc(term), null);
      const nblk = xaAirMkBlk(xaAirBlkId(blk), bnm, xaAirBlkParams(blk), ninsts, nterm, xaAirBlkAttrs(blk));
      return xaAirBrsRewriteBlks(blocks, al_wrap((i + 1n)), nb, bmap, usesM, nth(2n, m), nth(3n, m), cons(nblk, acc), true);
    }
  }
}

/** Fast O(nb) zero-allocation pre-check: true iff `blocks[i..nb-1]` contains at least one `br` terminator. */
// local
function xaAirBrsHasBrP(blocks: unknown, i: bigint, nb: bigint): boolean {
  if ((i >= nb)) {
    return null;
  } else {
    const tm = xaAirBlkTerm(al_vec_ref(blocks, i));
    if (((!(tm === null)) && al_equal(xaAirOptLicmOpstr(xaAirTermOp(tm)), "br"))) {
      return true;
    } else {
      return xaAirBrsHasBrP(blocks, al_wrap((i + 1n)), nb);
    }
  }
}

/** Bounded fixpoint driver collapsing cascading same-target and 1-const-diamond branches to `l.select` + `jump`. */
// local
function xaAirOptBrSelectLoop(fn: unknown, rem: bigint, anyChg: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  if (((rem <= 0n) || (nb < 2n) || (!(al_truthy(xaAirBrsHasBrP(blocks, 0n, nb)))))) {
    return cons(anyChg, fn);
  } else {
    const bmap = xaAirBrsBlkMap(blocks, 0n, nb, new Map());
    const usesM = xaAirBrsCountUsesBlks(blocks, 0n, nb, new Map());
    const taken = xaAirBrsTakenBlks(blocks, 0n, nb, xaAirPwfGcDefDsts(xaAirFnParams(fn), new Map()));
    const res = xaAirBrsRewriteBlks(blocks, 0n, nb, bmap, usesM, 0n, taken, null, null);
    if (al_truthy(head(res))) {
      return xaAirOptBrSelectLoop(xaAirOptLCfgDce(xaAirOptRebuildFn(fn, tail(res))), al_wrap((rem - 1n)), true);
    } else {
      return cons(anyChg, fn);
    }
  }
}

/** Same-target and 1-const-diamond `br` -> `l.select` + `jump` if-conversion so `cmp + l.select` fuses to `cmovcc`/`csel`/`select`. */
export function xaAirOptBrSelectFn(fn: unknown): unknown {
  const r1 = xaAirOptBrSelectLoop(fn, 6n, null);
  if ((!al_truthy(head(r1)))) {
    return tail(r1);
  } else {
    return tail(xaAirOptBrSelectLoop(xaAirOptLFnCore(tail(r1)), 2n, null));
  }
}

/** Stage-0 predicate: true when `x` is a 61-bit signed fixnum safe for `fx*` operations. */
export function xaAirS3FixnumP(x: unknown): unknown {
  return (
    numberp(x) &&
    (
      al_bool((!f64p(x))) &&
      (al_bool((x >= -1152921504606846976n)) && al_bool((x <= 1152921504606846975n)))
    )
  );
}

/** True when `nm` is a parameter of the function entry block (guaranteed to dominate every block including `eb`). */
// local
function xaAirUsvInParamsP(ps: unknown, nm: unknown): unknown {
  if ((ps === null)) {
    return null;
  } else if (al_equal(xaAirVDstName(head(ps)), nm)) {
    return true;
  } else {
    return xaAirUsvInParamsP(tail(ps), nm);
  }
}

/** Scan all cloned blocks `cblks` to verify raw-IV unboxing of `(ivp val (fix))` -> `(sar0 i64)` is 100% closed. */
// local
function xaAirUsvCheck(cblks: unknown, fh: unknown, pidx: bigint, ivp: unknown, ivx: unknown, sar0: unknown, c: bigint, valtbl: unknown, eps: unknown): unknown {
  const fblk = xaAirOptLoopFindNamed(cblks, fh);
  const fi = ((fblk === null) ? null : xaAirBlkInsts(fblk));
  const cmpR = ((fi === null) ? null : xaAirUsvFindHdrCmp(fi, 0n, al_len(fi), ivx, valtbl, eps));
  const m0 = (
    (cmpR === null)
      ? null
      : xaAirUsvCollectRoles(cblks, ivp, c, mapPut(new Map(), ivx, true), new Map(), new Map())
  );
  if (((cmpR === null) || (m0 === null))) {
    return null;
  } else {
    const bm = nth(0n, m0);
    const am = nth(1n, m0);
    const fm = nth(2n, m0);
    const cid = nth(0n, cmpR);
    if (al_truthy(xaAirUsvAllUsesOkP(cblks, fh, pidx, ivp, ivx, sar0, cid, bm, am, fm))) {
      return [bm, am, fm, cid, nth(1n, cmpR), nth(2n, cmpR), nth(3n, cmpR)];
    } else {
      return null;
    }
  }
}

/** Find `(l.ge|gt|lt|le ivx lim)` in header `fi` where `lim` is `(i 8*K)` or `(l.val.bits lim_src)` with `lim_src` entry fix param. */
// local
function xaAirUsvFindHdrCmp(fi: readonly unknown[], i: bigint, n: bigint, ivx: unknown, valtbl: unknown, eps: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_vec_ref(fi, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const ds = xaAirInstDsts(ins);
    if (((al_equal(op, "l.ge") || al_equal(op, "l.gt") || al_equal(op, "l.lt") || al_equal(op, "l.le")) &&
      pairp(ds) &&
      (tail(ds) === null) &&
      (xaListLen(as) === 2n))) {
      const a0 = nth(0n, as);
      const a1 = nth(1n, as);
      const sw = ((al_eq(xaAirVOpTag(a0), sym("var")) && al_equal(xaAirVOpArg1(a0), ivx)) ? null : ((al_eq(xaAirVOpTag(a1), sym("var")) && al_equal(xaAirVOpArg1(a1), ivx)) ? true : sym("no")));
      const lo = (al_eq(sw, sym("no")) ? null : (al_truthy(sw) ? a0 : a1));
      if (al_eq(sw, sym("no"))) {
        return xaAirUsvFindHdrCmp(fi, al_wrap((i + 1n)), n, ivx, valtbl, eps);
      } else if ((al_eq(xaAirVOpTag(lo), sym("imm-i")) &&
        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(lo))) &&
        ((xaAirVOpArg1(lo) & 7n) === 0n))) {
        return [xaAirVDstName(head(ds)), [sym("imm"), (xaAirVOpArg1(lo) >> 3n)], sw, op];
      } else if (al_eq(xaAirVOpTag(lo), sym("var"))) {
        const ls = xaAirUsvFindVbits(fi, 0n, i, xaAirVOpArg1(lo), valtbl, eps);
        if ((ls === null)) {
          return xaAirUsvFindHdrCmp(fi, al_wrap((i + 1n)), n, ivx, valtbl, eps);
        } else {
          return [xaAirVDstName(head(ds)), [sym("val"), ls], sw, op];
        }
      } else {
        return xaAirUsvFindHdrCmp(fi, al_wrap((i + 1n)), n, ivx, valtbl, eps);
      }
    } else {
      return xaAirUsvFindHdrCmp(fi, al_wrap((i + 1n)), n, ivx, valtbl, eps);
    }
  }
}

/** Find `(= (ln i64) (l.val.bits src))` in `fi[0..lim)` where `src` is a function-entry `fix` param. */
// local
function xaAirUsvFindVbits(fi: readonly unknown[], i: bigint, lim: bigint, ln: unknown, valtbl: unknown, eps: unknown): unknown {
  if ((i >= lim)) {
    return null;
  } else {
    const ins = al_vec_ref(fi, i);
    const ds = xaAirInstDsts(ins);
    const as = xaAirInstArgs(ins);
    if ((al_equal(al_str(xaAirInstOp(ins)), "l.val.bits") &&
      pairp(ds) &&
      al_equal(xaAirVDstName(head(ds)), ln) &&
      pairp(as) &&
      (tail(as) === null) &&
      al_eq(xaAirVOpTag(head(as)), sym("var")) &&
      al_truthy(xaAirUsvInParamsP(eps, xaAirVOpArg1(head(as)))) &&
      al_truthy(xaAirOptLicmTagP(xaAirVValFacts(xaAirVOpArg1(head(as)), valtbl), "fix")))) {
      return xaAirVOpArg1(head(as));
    } else {
      return xaAirUsvFindVbits(fi, al_wrap((i + 1n)), lim, ln, valtbl, eps);
    }
  }
}

/** Collect `bits-m` (`l.val.bits ivp`), `add-m` (`l.add b (i c)`), `fix-m` (`l.fix.word n` -> `n`) across `cblks`. */
// local
function xaAirUsvCollectRoles(cblks: unknown, ivp: unknown, c: bigint, bm: unknown, am: unknown, fm: unknown): unknown {
  if ((cblks === null)) {
    return [bm, am, fm];
  } else {
    const insts = xaAirBlkInsts(head(cblks));
    const r = xaAirUsvColInsts(insts, 0n, al_len(insts), ivp, c, bm, am, fm);
    return xaAirUsvCollectRoles(tail(cblks), ivp, c, nth(0n, r), nth(1n, r), nth(2n, r));
  }
}

// local
function xaAirUsvColInsts(insts: readonly unknown[], i: bigint, n: bigint, ivp: unknown, c: bigint, bm: unknown, am: unknown, fm: unknown): unknown {
  if ((i >= n)) {
    return [bm, am, fm];
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const ds = xaAirInstDsts(ins);
    const as = xaAirInstArgs(ins);
    const d0 = ((pairp(ds) && (tail(ds) === null)) ? xaAirVDstName(head(ds)) : null);
    if (((!(d0 === null)) &&
      al_equal(op, "l.val.bits") &&
      pairp(as) &&
      (tail(as) === null) &&
      al_eq(xaAirVOpTag(head(as)), sym("var")) &&
      al_equal(xaAirVOpArg1(head(as)), ivp))) {
      return xaAirUsvColInsts(insts, al_wrap((i + 1n)), n, ivp, c, mapPut(bm, d0, true), am, fm);
    } else if (((!(d0 === null)) &&
      al_equal(op, "l.add") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      bm.has(xaAirVOpArg1(nth(0n, as))) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), c))) {
      return xaAirUsvColInsts(insts, al_wrap((i + 1n)), n, ivp, c, bm, mapPut(am, d0, true), fm);
    } else if (((!(d0 === null)) &&
      al_equal(op, "l.fix.word") &&
      pairp(as) &&
      (tail(as) === null) &&
      al_eq(xaAirVOpTag(head(as)), sym("var")) &&
      am.has(xaAirVOpArg1(head(as))))) {
      return xaAirUsvColInsts(insts, al_wrap((i + 1n)), n, ivp, c, bm, am, mapPut(fm, d0, xaAirVOpArg1(head(as))));
    } else {
      return xaAirUsvColInsts(insts, al_wrap((i + 1n)), n, ivp, c, bm, am, fm);
    }
  }
}

/** Verify every use of `ivp`, `bm`, `am`, `fm` in `cblks` is strictly inside allowed IV-unboxing roles. */
// local
function xaAirUsvAllUsesOkP(cblks: unknown, fh: unknown, pidx: bigint, ivp: unknown, ivx: unknown, sar0: unknown, cid: unknown, bm: unknown, am: unknown, fm: unknown): unknown {
  if ((cblks === null)) {
    return true;
  } else {
    const blk = head(cblks);
    const insts = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    if ((al_truthy(xaAirUsvInstsOkP(insts, 0n, al_len(insts), ivp, sar0, cid, bm, am, fm)) &&
      al_truthy(xaAirUsvTermOkP(tm, fh, pidx, ivp, bm, am, fm)))) {
      return xaAirUsvAllUsesOkP(tail(cblks), fh, pidx, ivp, ivx, sar0, cid, bm, am, fm);
    } else {
      return null;
    }
  }
}

// local
function xaAirUsvInstsOkP(insts: readonly unknown[], i: bigint, n: bigint, ivp: unknown, sar0: unknown, cid: unknown, bm: unknown, am: unknown, fm: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const ins = al_vec_ref(insts, i);
    const ds = xaAirInstDsts(ins);
    const d0 = ((pairp(ds) && (tail(ds) === null)) ? xaAirVDstName(head(ds)) : null);
    const ok = (((!(d0 === null)) &&
      (bm.has(d0) || am.has(d0) || fm.has(d0) || al_equal(d0, sar0) || al_equal(d0, cid))) ? true : xaAirUsvOpsFreeP(xaAirInstArgs(ins), ivp, bm, am, fm));
    if (al_truthy(ok)) {
      return xaAirUsvInstsOkP(insts, al_wrap((i + 1n)), n, ivp, sar0, cid, bm, am, fm);
    } else {
      return null;
    }
  }
}

// local
function xaAirUsvBrefFreeP(as: unknown, ivp: unknown, bm: unknown, am: unknown, fm: unknown): unknown {
  if ((as === null)) {
    return true;
  } else if ((al_eq(xaAirVOpTag(head(as)), sym("var")) &&
    al_truthy((() => {
      const v = xaAirVOpArg1(head(as));
      return (al_equal(v, ivp) || (al_bool(bm.has(v)) || (al_bool(am.has(v)) || al_bool(fm.has(v)))));
    })()))) {
    return null;
  } else {
    return xaAirUsvBrefFreeP(tail(as), ivp, bm, am, fm);
  }
}

// local
function xaAirUsvOpsFreeP(as: unknown, ivp: unknown, bm: unknown, am: unknown, fm: unknown): unknown {
  if ((as === null)) {
    return true;
  } else if ((al_eq(xaAirVOpTag(head(as)), sym("var")) &&
    al_truthy((() => {
      const v = xaAirVOpArg1(head(as));
      return (al_equal(v, ivp) || (al_bool(bm.has(v)) || (al_bool(am.has(v)) || al_bool(fm.has(v)))));
    })()))) {
    return null;
  } else if ((al_eq(xaAirVOpTag(head(as)), sym("blk-ref")) &&
    (!(al_truthy(xaAirUsvBrefFreeP(xaAirVOpArg2(head(as)), ivp, bm, am, fm)))))) {
    return null;
  } else if ((al_eq(xaAirVOpTag(head(as)), sym("sw-arm")) &&
    al_truthy((() => {
      const bref = xaAirVOpArg2(head(as));
      return al_bool((!(al_eq(xaAirVOpTag(bref), sym("blk-ref")) &&
        al_truthy(xaAirUsvBrefFreeP(xaAirVOpArg2(bref), ivp, bm, am, fm)))));
    })()))) {
    return null;
  } else {
    return xaAirUsvOpsFreeP(tail(as), ivp, bm, am, fm);
  }
}

// local
function xaAirUsvTermOkP(tm: unknown, fh: unknown, pidx: bigint, ivp: unknown, bm: unknown, am: unknown, fm: unknown): unknown {
  if ((tm === null)) {
    return true;
  } else {
    const top = al_str(xaAirTermOp(tm));
    const tas = xaAirTermArgs(tm);
    if ((al_equal(top, "jump") &&
      pairp(tas) &&
      (tail(tas) === null) &&
      al_eq(xaAirVOpTag(head(tas)), sym("blk-ref")) &&
      al_equal(xaAirVOpArg1(head(tas)), fh))) {
      const jargs = xaAirVOpArg2(head(tas));
      return (
        (pidx < xaListLen(jargs))
          ? (
            al_eq(xaAirVOpTag(nth(pidx, jargs)), sym("var"))
              ? (
                fm.has(xaAirVOpArg1(nth(pidx, jargs)))
                  ? xaAirUsvOpsFreeP(xaWordZivListSet(jargs, pidx, [sym("imm-i"), 0n], null), ivp, bm, am, fm)
                  : null
              )
              : null
          )
          : null
      );
    } else {
      return xaAirUsvOpsFreeP(tas, ivp, bm, am, fm);
    }
  }
}

/** Rewrite cloned loop blocks `cblks` to carry raw `(sar0 i64)` instead of tagged `(ivp val (fix))`. */
// local
function xaAirUsvRwBlks(cblks: unknown, fh: unknown, pidx: bigint, sar0: unknown, cu: bigint, cid: unknown, lmOp: unknown, sw: unknown, cmpOp: unknown, bm: unknown, am: unknown, fm: unknown, acc: unknown): unknown {
  if ((cblks === null)) {
    return reverse(acc);
  } else {
    const blk = head(cblks);
    const bn = xaAirBlkName(blk);
    const isH = al_equal(bn, fh);
    const ps = (
      al_truthy(isH)
        ? xaWordZivListSet(xaAirBlkParams(blk), pidx, [sar0, "i64"], null)
        : xaAirBlkParams(blk)
    );
    const insts = xaAirBlkInsts(blk);
    const ni = xaAirUsvRwInsts(insts, 0n, al_len(insts), sar0, cu, cid, lmOp, sw, cmpOp, bm, am, fm, null);
    const tm = xaAirBlkTerm(blk);
    const ntm = (
      ((!(tm === null)) &&
        al_equal(al_str(xaAirTermOp(tm)), "jump") &&
        al_truthy((() => {
          const tas = xaAirTermArgs(tm);
          return (
            pairp(tas) &&
            (
              al_bool((tail(tas) === null)) &&
              (al_eq(xaAirVOpTag(head(tas)), sym("blk-ref")) && al_equal(xaAirVOpArg1(head(tas)), fh))
            )
          );
        })()))
        ? (() => {
          const jref = head(xaAirTermArgs(tm));
          const jargs = xaAirVOpArg2(jref);
          const fv = xaAirVOpArg1(nth(pidx, jargs));
          return xaAirMkTerm(
            "jump",
            [[sym("blk-ref"), fh, xaWordZivListSet(jargs, pidx, [sym("var"), (fm.get(fv) ?? null)], null)]],
            xaAirTermSrc(tm),
            xaAirTermAttrs(tm)
          );
        })()
        : tm
    );
    return xaAirUsvRwBlks(tail(cblks), fh, pidx, sar0, cu, cid, lmOp, sw, cmpOp, bm, am, fm, cons(xaAirMkBlk(xaAirBlkId(blk), bn, ps, ni, ntm, xaAirBlkAttrs(blk)), acc));
  }
}

// local
function xaAirUsvRwInsts(insts: readonly unknown[], i: bigint, n: bigint, sar0: unknown, cu: bigint, cid: unknown, lmOp: unknown, sw: unknown, cmpOp: unknown, bm: unknown, am: unknown, fm: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const ins = al_vec_ref(insts, i);
    const ds = xaAirInstDsts(ins);
    const d0 = ((pairp(ds) && (tail(ds) === null)) ? xaAirVDstName(head(ds)) : null);
    if (((!(d0 === null)) && (bm.has(d0) || fm.has(d0) || al_equal(d0, sar0)))) {
      return xaAirUsvRwInsts(insts, al_wrap((i + 1n)), n, sar0, cu, cid, lmOp, sw, cmpOp, bm, am, fm, acc);
    } else if (((!(d0 === null)) && am.has(d0))) {
      return xaAirUsvRwInsts(insts, al_wrap((i + 1n)), n, sar0, cu, cid, lmOp, sw, cmpOp, bm, am, fm, cons(
        xaAirMkInst(ds, "l.add", [[sym("var"), sar0], [sym("imm-i"), cu]], null, xaAirInstSrc(ins), null),
        acc
      ));
    } else if (((!(d0 === null)) && al_equal(d0, cid))) {
      const na = (al_truthy(sw) ? [lmOp, [sym("var"), sar0]] : [[sym("var"), sar0], lmOp]);
      return xaAirUsvRwInsts(insts, al_wrap((i + 1n)), n, sar0, cu, cid, lmOp, sw, cmpOp, bm, am, fm, cons(xaAirMkInst(ds, cmpOp, na, xaAirInstFacts(ins), xaAirInstSrc(ins), null), acc));
    } else {
      return xaAirUsvRwInsts(insts, al_wrap((i + 1n)), n, sar0, cu, cid, lmOp, sw, cmpOp, bm, am, fm, cons(ins, acc));
    }
  }
}

// local
function xaAirUsvFindSar0(fi: readonly unknown[], i: bigint, n: bigint, ivx: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_vec_ref(fi, i);
    const ds = xaAirInstDsts(ins);
    const as = xaAirInstArgs(ins);
    if ((al_equal(al_str(xaAirInstOp(ins)), "l.sar") &&
      pairp(ds) &&
      (tail(ds) === null) &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, as)), ivx) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), 3n))) {
      return xaAirVDstName(head(ds));
    } else {
      return xaAirUsvFindSar0(fi, al_wrap((i + 1n)), n, ivx);
    }
  }
}

/**
 * Replace `xa-air-opt-loop-unbox-iv-sar` with post-DCE whole-function `xa-air-opt-unbox-sar-fn` that scans every
 * `loop-header` block carrying `(ivp val (fix))` with a hoisted `sar0 = (l.sar (l.val.bits ivp) 3)` and single
 * dominating entry edge (e.g. BCE fast clone `entry_lf0`), unboxing `(ivp val)` -> `(sar0 i64)` with zero dead-block interference.
 */
// local
function xaAirUsvCollectPreds(blocks: readonly unknown[], b: bigint, nb: bigint, hnm: unknown, entAcc: unknown, backAcc: unknown): unknown {
  if ((b >= nb)) {
    return cons(entAcc, backAcc);
  } else {
    const blk = al_vec_ref(blocks, b);
    const tm = xaAirBlkTerm(blk);
    const tas = ((tm === null) ? null : xaAirTermArgs(tm));
    const hits = xaAirUsvBrefsTo(tas, hnm, 0n, null);
    if ((hits === null)) {
      return xaAirUsvCollectPreds(blocks, al_wrap((b + 1n)), nb, hnm, entAcc, backAcc);
    } else if ((al_equal(al_str(xaAirTermOp(tm)), "jump") && (xaListLen(hits) === 1n))) {
      return xaAirUsvCollectPreds(blocks, al_wrap((b + 1n)), nb, hnm, entAcc, cons(cons(b, head(hits)), backAcc));
    } else {
      return xaAirUsvCollectPreds(blocks, al_wrap((b + 1n)), nb, hnm, cons(cons(b, hits), entAcc), backAcc);
    }
  }
}

/** Collect all incoming edges targeting `hnm`, including nested `sw-arm` targets (which mark `'sw` so the pass rejects). */
// local
function xaAirUsvBrefsTo(tas: unknown, hnm: unknown, idx: bigint, acc: unknown): unknown {
  if ((tas === null)) {
    return reverse(acc);
  } else {
    const a = head(tas);
    const tg = xaAirVOpTag(a);
    if ((al_eq(tg, sym("blk-ref")) && al_equal(xaAirVOpArg1(a), hnm))) {
      return xaAirUsvBrefsTo(tail(tas), hnm, al_wrap((idx + 1n)), cons(cons(idx, xaAirVOpArg2(a)), acc));
    } else if (al_eq(tg, sym("sw-arm"))) {
      const bref = xaAirVOpArg2(a);
      return xaAirUsvBrefsTo(tail(tas), hnm, al_wrap((idx + 1n)), (
        ((!(al_eq(xaAirVOpTag(bref), sym("blk-ref")))) || al_equal(xaAirVOpArg1(bref), hnm))
          ? cons(cons(-1n, null), acc)
          : acc
      ));
    } else {
      return xaAirUsvBrefsTo(tail(tas), hnm, al_wrap((idx + 1n)), acc);
    }
  }
}

/** Infer constant positive multiple-of-8 stride `c` across all back-edge jump args at `pidx`, else -1. */
// local
function xaAirUsvInferStride(backs: unknown, blocks: readonly unknown[], pidx: bigint, ivp: unknown, c: bigint): bigint {
  if ((backs === null)) {
    return c;
  } else {
    const b = head(head(backs));
    const jargs = tail(tail(head(backs)));
    const arg = ((pidx < xaListLen(jargs)) ? nth(pidx, jargs) : null);
    if (((arg === null) || (!(al_eq(xaAirVOpTag(arg), sym("var")))))) {
      return -1n;
    } else {
      const st = xaAirUsvBackStep(xaAirBlkInsts(al_vec_ref(blocks, b)), xaAirVOpArg1(arg), ivp);
      if (((st <= 8n) || (!((st & 7n) === 0n)))) {
        return -1n;
      } else if (((c > 0n) && (!(st === c)))) {
        return -1n;
      } else {
        return xaAirUsvInferStride(tail(backs), blocks, pidx, ivp, st);
      }
    }
  }
}

// local
function xaAirUsvBackStep(insts: readonly unknown[], fv: unknown, ivp: unknown): bigint {
  const n = al_len(insts);
  const fi = xaWordLFindDef(insts, 0n, n, fv);
  const fop = ((fi === null) ? "" : al_str(xaAirInstOp(fi)));
  const fas = ((fi === null) ? null : xaAirInstArgs(fi));
  if ((!(al_equal(fop, "l.fix.word") &&
    pairp(fas) &&
    (tail(fas) === null) &&
    al_eq(xaAirVOpTag(head(fas)), sym("var"))))) {
    return -1n;
  } else {
    const ai = xaWordLFindDef(insts, 0n, n, xaAirVOpArg1(head(fas)));
    const aop = ((ai === null) ? "" : al_str(xaAirInstOp(ai)));
    const aas = ((ai === null) ? null : xaAirInstArgs(ai));
    if ((!(al_equal(aop, "l.add") &&
      (xaListLen(aas) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, aas)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, aas)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, aas))))))) {
      return -1n;
    } else {
      const bi = xaWordLFindDef(insts, 0n, n, xaAirVOpArg1(nth(0n, aas)));
      const bop = ((bi === null) ? "" : al_str(xaAirInstOp(bi)));
      const bas = ((bi === null) ? null : xaAirInstArgs(bi));
      if ((al_equal(bop, "l.val.bits") &&
        pairp(bas) &&
        (tail(bas) === null) &&
        al_eq(xaAirVOpTag(head(bas)), sym("var")) &&
        al_equal(xaAirVOpArg1(head(bas)), ivp))) {
        return xaAirVOpArg1(nth(1n, aas));
      } else {
        return -1n;
      }
    }
  }
}

/** Scan all `loop-header` blocks post-DCE and unbox `(ivp val (fix))` -> `(sar0 i64)` when safe. */
// local
function xaAirUsvTryHdr(blocks: readonly unknown[], h: bigint, nb: bigint, blkidx: unknown, valtbl: unknown): unknown {
  const hblk = al_vec_ref(blocks, h);
  const hnm = xaAirBlkName(hblk);
  const hps = xaAirBlkParams(hblk);
  const hi = xaAirBlkInsts(hblk);
  return xaAirUsvTryParams(blocks, h, nb, hnm, hps, 0n, hi, blkidx, valtbl);
}

/** True when block `enm` terminates immediately (`ret` / `tailcall*`) and cannot reach `hnm`. */
// local
function xaAirUsvExitBlkP(blocks: readonly unknown[], blkidx: unknown, enm: unknown): unknown {
  const bid = (blkidx.get(enm) ?? null);
  const tm = ((bid === null) ? null : xaAirBlkTerm(al_vec_ref(blocks, bid)));
  const op = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
  return (
    al_equal(op, "ret") ||
    (al_equal(op, "tailcall") || (al_equal(op, "tailcall.u") || al_equal(op, "tailcall.rt")))
  );
}

/** True when `lv` is defined in `blocks` as `(l.val.bits ls)` (matching `lspec = ('val ls)`). */
// local
function xaAirUsvLvMatchesP(blocks: readonly unknown[], b: bigint, nb: bigint, lv: unknown, lspec: unknown): unknown {
  if (al_eq(head(lspec), sym("imm"))) {
    return null;
  } else if ((b >= nb)) {
    return null;
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
    const di = xaWordLFindDef(insts, 0n, al_len(insts), lv);
    if ((di === null)) {
      return xaAirUsvLvMatchesP(blocks, al_wrap((b + 1n)), nb, lv, lspec);
    } else {
      const as = xaAirInstArgs(di);
      return (
        al_equal(al_str(xaAirInstOp(di)), "l.val.bits") &&
        (
          pairp(as) &&
          (
            al_bool((tail(as) === null)) &&
            (al_eq(xaAirVOpTag(head(as)), sym("var")) && al_equal(xaAirVOpArg1(head(as)), nth(1n, lspec)))
          )
        )
      );
    }
  }
}

/**
 * Compute the set of `i64`/`b1` vars in `einsts` whose non-zero/true value is required by `ok` being true
 * (unwraps `ok = (l.ne a 0)`, `a = (l.and x y)`, `z = (l.zext i64 b)` in a bounded tail-recursive worklist).
 */
// local
function xaAirUsvReqSet(einsts: readonly unknown[], n: bigint, wl: unknown, seen: unknown, fuel: bigint): unknown {
  if (((wl === null) || (fuel <= 0n))) {
    return seen;
  } else {
    const v = head(wl);
    if (seen.has(v)) {
      return xaAirUsvReqSet(einsts, n, tail(wl), seen, fuel);
    } else {
      const seen1 = mapPut(seen, v, true);
      const ins = xaWordLFindDef(einsts, 0n, n, v);
      const op = ((ins === null) ? "" : al_str(xaAirInstOp(ins)));
      const as = ((ins === null) ? null : xaAirInstArgs(ins));
      const wl1 = ((al_equal(op, "l.ne") &&
        (xaListLen(as) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
        al_equal(xaAirVOpArg1(nth(1n, as)), 0n)) ? cons(xaAirVOpArg1(nth(0n, as)), tail(wl)) : ((al_equal(op, "l.zext") &&
        (xaListLen(as) === 2n) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("var"))) ? cons(xaAirVOpArg1(nth(1n, as)), tail(wl)) : ((al_equal(op, "l.and") && (xaListLen(as) === 2n)) ? (() => {
        const w0 = (
          al_eq(xaAirVOpTag(nth(0n, as)), sym("var"))
            ? cons(xaAirVOpArg1(nth(0n, as)), tail(wl))
            : tail(wl)
        );
        const w1 = (al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) ? cons(xaAirVOpArg1(nth(1n, as)), w0) : w0);
        return w1;
      })() : tail(wl))));
      return xaAirUsvReqSet(einsts, n, wl1, seen1, al_wrap((fuel - 1n)));
    }
  }
}

/**
 * Verify `hblk` carries `"lv-bce-fh"`, its header branch exits immediately on `iv >= lim` (`ret`/`tailcall*`),
 * and `eblk`'s true-arm `br` condition strictly requires `lc = (l.add lv (i c)); cg = (l.gt lc lv)` on the exact
 * same `lspec` limit — proving `iv < lim <= INT64_MAX - c`, so tagged `iv + c` can NEVER wrap signed `i64`.
 */
// local
function xaAirUsvNoOvfP(blocks: readonly unknown[], blkidx: unknown, hblk: unknown, eblk: unknown, eargIdx: bigint, cid: unknown, lspec: unknown, cmpOp: unknown, sw: unknown, c: bigint): unknown {
  const htm = xaAirBlkTerm(hblk);
  const etm = xaAirBlkTerm(eblk);
  const htas = ((htm === null) ? null : xaAirTermArgs(htm));
  const etas = ((etm === null) ? null : xaAirTermArgs(etm));
  const exArm = (((!al_truthy(sw)) && al_equal(cmpOp, "l.ge")) ? 1n : (((!al_truthy(sw)) && al_equal(cmpOp, "l.lt")) ? 2n : ((al_truthy(sw) && al_equal(cmpOp, "l.le")) ? 1n : ((al_truthy(sw) && al_equal(cmpOp, "l.gt")) ? 2n : -1n))));
  const cmpOk = (
    (exArm > 0n)
      ? (
        (!(htm === null))
          ? (
            al_equal(al_str(xaAirTermOp(htm)), "br")
              ? (
                (xaListLen(htas) === 3n)
                  ? (
                    al_eq(xaAirVOpTag(nth(0n, htas)), sym("var"))
                      ? (
                        al_equal(xaAirVOpArg1(nth(0n, htas)), cid)
                          ? (
                            al_eq(xaAirVOpTag(nth(exArm, htas)), sym("blk-ref"))
                              ? xaAirUsvExitBlkP(blocks, blkidx, xaAirVOpArg1(nth(exArm, htas)))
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
  const einsts = xaAirBlkInsts(eblk);
  const en = al_len(einsts);
  const okV = (
    ((!(etm === null)) &&
      al_equal(al_str(xaAirTermOp(etm)), "br") &&
      (eargIdx === 1n) &&
      (xaListLen(etas) === 3n) &&
      al_eq(xaAirVOpTag(nth(0n, etas)), sym("var")))
      ? xaAirVOpArg1(nth(0n, etas))
      : null
  );
  const req = ((okV === null) ? null : xaAirUsvReqSet(einsts, en, [okV], new Map(), 64n));
  const ebOk = ((!(req === null)) ? xaAirUsvEbHasOvfChkP(blocks, einsts, 0n, en, c, lspec, req) : null);
  return (
    al_truthy(xaAirOptLicmTagP(xaAirBlkAttrs(hblk), "lv-bce-fh"))
      ? (al_truthy(cmpOk) ? ebOk : null)
      : null
  );
}

/** True when `einsts` contains `lc = (l.add lv (i c))` followed by `cg = (l.gt lc lv)` with `cg` in `req` and `lv` == `lspec`. */
// local
function xaAirUsvEbHasOvfChkP(blocks: readonly unknown[], einsts: readonly unknown[], i: bigint, n: bigint, c: bigint, lspec: unknown, req: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_vec_ref(einsts, i);
    const ds = xaAirInstDsts(ins);
    const as = xaAirInstArgs(ins);
    if ((al_equal(al_str(xaAirInstOp(ins)), "l.add") &&
      pairp(ds) &&
      (tail(ds) === null) &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), c) &&
      al_truthy(xaAirUsvLvMatchesP(blocks, 0n, al_len(blocks), xaAirVOpArg1(nth(0n, as)), lspec)) &&
      al_truthy(xaAirUsvEbHasGtP(einsts, al_wrap((i + 1n)), n, xaAirVDstName(head(ds)), xaAirVOpArg1(nth(0n, as)), req)))) {
      return true;
    } else {
      return xaAirUsvEbHasOvfChkP(blocks, einsts, al_wrap((i + 1n)), n, c, lspec, req);
    }
  }
}

// local
function xaAirUsvEbHasGtP(einsts: readonly unknown[], i: bigint, n: bigint, lc: unknown, lv: unknown, req: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_vec_ref(einsts, i);
    const ds = xaAirInstDsts(ins);
    const as = xaAirInstArgs(ins);
    if ((al_equal(al_str(xaAirInstOp(ins)), "l.gt") &&
      pairp(ds) &&
      (tail(ds) === null) &&
      req.has(xaAirVDstName(head(ds))) &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, as)), lc) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), lv))) {
      return true;
    } else {
      return xaAirUsvEbHasGtP(einsts, al_wrap((i + 1n)), n, lc, lv, req);
    }
  }
}

// local
function xaAirUsvTryParams(blocks: readonly unknown[], h: bigint, nb: bigint, hnm: unknown, ps: unknown, pidx: bigint, hi: readonly unknown[], blkidx: unknown, valtbl: unknown): unknown {
  if ((ps === null)) {
    return null;
  } else {
    const p = head(ps);
    const ivp = xaAirVDstName(p);
    const isFix = (
      al_equal(al_str(xaAirVParamType(p)), "val")
        ? xaAirOptLicmTagP(xaAirVParamFacts(p), "fix")
        : null
    );
    const ivx = (al_truthy(isFix) ? xaAirOptLoopFindIvx(hi, 0n, al_len(hi), ivp) : null);
    const sar0 = ((ivx === null) ? null : xaAirUsvFindSar0(hi, 0n, al_len(hi), ivx));
    if (((sar0 === null) ||
      (!(al_truthy(xaAirOptLicmTagP(xaAirBlkAttrs(al_vec_ref(blocks, h)), "lv-bce-fh")))))) {
      return xaAirUsvTryParams(blocks, h, nb, hnm, tail(ps), al_wrap((pidx + 1n)), hi, blkidx, valtbl);
    } else {
      const pr = xaAirUsvCollectPreds(blocks, 0n, nb, hnm, null, null);
      const ents = head(pr);
      const backs = tail(pr);
      const c = (
        ((xaListLen(ents) === 1n) &&
          (xaListLen(tail(head(ents))) === 1n) &&
          (head(head(tail(head(ents)))) >= 0n) &&
          pairp(backs))
          ? xaAirUsvInferStride(backs, blocks, pidx, ivp, 0n)
          : -1n
      );
      if ((c <= 8n)) {
        return xaAirUsvTryParams(blocks, h, nb, hnm, tail(ps), al_wrap((pidx + 1n)), hi, blkidx, valtbl);
      } else {
        const eb = head(head(ents));
        const ehit = head(tail(head(ents)));
        const eargIdx = head(ehit);
        const edps = tail(ehit);
        const eblk = al_vec_ref(blocks, eb);
        const blist = xaAirUsvVecToList(blocks, 0n, nb, eb, null);
        const ck = xaAirUsvCheck(blist, hnm, pidx, ivp, ivx, sar0, c, valtbl, xaAirBlkParams(al_vec_ref(blocks, 0n)));
        if (((ck === null) ||
          (!(al_truthy(xaAirUsvNoOvfP(blocks, blkidx, al_vec_ref(blocks, h), eblk, eargIdx, nth(3n, ck), nth(4n, ck), nth(6n, ck), nth(5n, ck), c)))) ||
          (!(al_truthy(xaAirUsvOpsFreeP(xaAirBlkInstsArgsAll(eblk), ivp, nth(0n, ck), nth(1n, ck), nth(2n, ck))))))) {
          return xaAirUsvTryParams(blocks, h, nb, hnm, tail(ps), al_wrap((pidx + 1n)), hi, blkidx, valtbl);
        } else {
          const b0B = xaAirOptLoopFreshBlk("lv_ub", "", 0n, valtbl, new Map());
          const b0U = xaAirOptLoopFreshBlk("lv_u0", "", 0n, valtbl, mapPut(new Map(), b0B, true));
          const tk1 = mapPut(mapPut(new Map(), b0B, true), b0U, true);
          const initOp = nth(pidx, edps);
          const i0 = xaAirMkInst([[b0B, "i64"]], "l.val.bits", [initOp], null, null, null);
          const i1 = xaAirMkInst([[b0U, "i64"]], "l.sar", [[sym("var"), b0B], [sym("imm-i"), 3n]], null, null, null);
          const lspec = nth(4n, ck);
          const lmR = (
            al_eq(head(lspec), sym("imm"))
              ? [[sym("imm-i"), nth(1n, lspec)], [i0, i1]]
              : (() => {
                const lb = xaAirOptLoopFreshBlk("lv_lb", "", 0n, valtbl, tk1);
                const lu = xaAirOptLoopFreshBlk("lv_lu", "", 0n, valtbl, mapPut(tk1, lb, true));
                return [
                  [sym("var"), lu],
                  [
                    i0,
                    i1,
                    xaAirMkInst([[lb, "i64"]], "l.val.bits", [[sym("var"), nth(1n, lspec)]], null, null, null),
                    xaAirMkInst([[lu, "i64"]], "l.sar", [[sym("var"), lb], [sym("imm-i"), 3n]], null, null, null)
                  ]
                ];
              })()
          );
          const etm = xaAirBlkTerm(eblk);
          const etas = xaWordZivListSet(
            xaAirTermArgs(etm),
            eargIdx,
            [sym("blk-ref"), hnm, xaWordZivListSet(edps, pidx, [sym("var"), b0U], null)],
            null
          );
          const neblk = xaAirMkBlk(
            eb,
            xaAirBlkName(eblk),
            xaAirBlkParams(eblk),
            xaAirListToVec(
              append(
                reverse(xaAirOptGvnPrefix(xaAirBlkInsts(eblk), 0n, al_len(xaAirBlkInsts(eblk)), null)),
                nth(1n, lmR)
              )
            ),
            xaAirMkTerm(xaAirTermOp(etm), etas, xaAirTermSrc(etm), xaAirTermAttrs(etm)),
            xaAirBlkAttrs(eblk)
          );
          const rblks = xaAirUsvRwBlks(blist, hnm, pidx, sar0, (c >> 3n), nth(3n, ck), nth(0n, lmR), nth(5n, ck), nth(6n, ck), nth(0n, ck), nth(1n, ck), nth(2n, ck), null);
          return xaAirUsvRepackBlks(rblks, eb, neblk, 0n, nb, null);
        }
      }
    }
  }
}

// local
function xaAirUsvVecToList(blocks: readonly unknown[], i: bigint, nb: bigint, skip: bigint, acc: unknown): unknown {
  if ((i >= nb)) {
    return reverse(acc);
  } else {
    return xaAirUsvVecToList(blocks, al_wrap((i + 1n)), nb, skip, ((i === skip) ? acc : cons(al_vec_ref(blocks, i), acc)));
  }
}

// local
function xaAirUsvRepackBlks(rblks: unknown, eb: bigint, neblk: unknown, i: bigint, nb: bigint, acc: unknown): unknown {
  if ((i >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else if ((i === eb)) {
    return xaAirUsvRepackBlks(rblks, eb, neblk, al_wrap((i + 1n)), nb, cons(neblk, acc));
  } else {
    return xaAirUsvRepackBlks(tail(rblks), eb, neblk, al_wrap((i + 1n)), nb, cons(head(rblks), acc));
  }
}

// local
function xaAirBlkInstsArgsAll(blk: unknown): unknown {
  return xaAirUsvInstsArgsLoop(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)), null);
}

// local
function xaAirUsvInstsArgsLoop(insts: readonly unknown[], i: bigint, n: bigint, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    return xaAirUsvInstsArgsLoop(insts, al_wrap((i + 1n)), n, xaRevPrepend(xaAirInstArgs(al_vec_ref(insts, i)), acc));
  }
}

/** Public entry: Post-DCE raw-IV unboxing for BCE fast-clone loop headers with hoisted `lv_s* = (l.sar iv 3)`. */
export function xaAirOptUnboxSarFn(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    const blocks = xaAirFnBlocks(fn);
    const nb = al_len(blocks);
    const blkidx = xaAirFnBlkidx(fn);
    const vt = xaAirFnValtbl(fn);
    const nb2 = xaAirUsvScanHdrs(blocks, 0n, nb, blkidx, vt);
    if ((nb2 === null)) {
      return fn;
    } else {
      return xaAirOptLCfgDce(xaAirOptRebuildFn(fn, nb2));
    }
  }
}

// local
function xaAirUsvScanHdrs(blocks: readonly unknown[], b: bigint, nb: bigint, blkidx: unknown, vt: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const blk = al_vec_ref(blocks, b);
    const hit = (
      al_truthy(xaAirOptLicmTagP(xaAirBlkAttrs(blk), "loop-header"))
        ? xaAirUsvTryHdr(blocks, b, nb, blkidx, vt)
        : null
    );
    if ((!(hit === null))) {
      return hit;
    } else {
      return xaAirUsvScanHdrs(blocks, al_wrap((b + 1n)), nb, blkidx, vt);
    }
  }
}

/** True when no block outside `bset` uses any variable in `dset` (traverses `var`, `blk-ref`, and `sw-arm`). */
export function xaAirSbbNoEscapeP(blocks: readonly unknown[], b: bigint, nb: bigint, bset: unknown, dset: unknown): unknown {
  if ((b >= nb)) {
    return true;
  } else if (bset.has(b)) {
    return xaAirSbbNoEscapeP(blocks, al_wrap((b + 1n)), nb, bset, dset);
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    if ((al_truthy(xaAirSbbInstsUsesAnyP(insts, 0n, al_len(insts), dset)) ||
      ((!(tm === null)) && al_truthy(xaAirSbbOpsUsesAnyP(xaAirTermArgs(tm), dset))))) {
      return null;
    } else {
      return xaAirSbbNoEscapeP(blocks, al_wrap((b + 1n)), nb, bset, dset);
    }
  }
}

// local
function xaAirSbbOpsUsesAnyP(as: unknown, dset: unknown): unknown {
  if ((as === null)) {
    return null;
  } else if ((al_eq(xaAirVOpTag(head(as)), sym("var")) && dset.has(xaAirVOpArg1(head(as))))) {
    return true;
  } else if ((al_eq(xaAirVOpTag(head(as)), sym("blk-ref")) &&
    al_truthy(xaAirOptShl3AnyWatchedFlatP(xaAirVOpArg2(head(as)), dset)))) {
    return true;
  } else if ((al_eq(xaAirVOpTag(head(as)), sym("sw-arm")) &&
    al_truthy((() => {
      const bref = xaAirVOpArg2(head(as));
      return (
        (!(al_eq(xaAirVOpTag(bref), sym("blk-ref"))))
          ? true
          : xaAirOptShl3AnyWatchedFlatP(xaAirVOpArg2(bref), dset)
      );
    })()))) {
    return true;
  } else {
    return xaAirSbbOpsUsesAnyP(tail(as), dset);
  }
}

export function xaAirSbbInstsUsesAnyP(insts: readonly unknown[], i: bigint, n: bigint, dset: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else if (al_truthy(xaAirSbbOpsUsesAnyP(xaAirInstArgs(al_vec_ref(insts, i)), dset))) {
    return true;
  } else {
    return xaAirSbbInstsUsesAnyP(insts, al_wrap((i + 1n)), n, dset);
  }
}

/** Count distinct `(data sym)` LUTs among optional `dconst` moves in `us`. */
export function xaAirOptLicmCntOptDconst(us: unknown, opt: unknown, seen: unknown): bigint {
  if ((us === null)) {
    return al_len(seen);
  } else {
    const ins = head(us);
    const ds = xaAirInstDsts(ins);
    const dn = (pairp(ds) ? nth(0n, head(ds)) : null);
    return xaAirOptLicmCntOptDconst(tail(us), opt, (
      ((!(dn === null)) && opt.has(dn) && al_truthy(xaAirOptLicmDconstP(ins)))
        ? mapPut(seen, xaAirVOpArg1(head(xaAirInstArgs(ins))), true)
        : seen
    ));
  }
}

/** Drop optional `dconst` instructions when a safepoint-bearing loop has > 2 distinct LUTs. */
export function xaAirOptLicmDropOptDconst(us: unknown, opt: unknown, dropped: unknown, acc: unknown): unknown {
  if ((us === null)) {
    return reverse(acc);
  } else {
    const ins = head(us);
    const dn = nth(0n, head(xaAirInstDsts(ins)));
    const drop = al_or(
      (opt.has(dn) ? xaAirOptLicmDconstP(ins) : null),
      () => xaAirOptLicmUsesDroppedP(ins, dropped)
    );
    return xaAirOptLicmDropOptDconst(tail(us), opt, (al_truthy(drop) ? mapPut(dropped, dn, true) : dropped), (al_truthy(drop) ? acc : cons(ins, acc)));
  }
}

/**
 * Depth-0 leaf `(l.sar opnd (i 3))` rewrite: `(i K)`, `(l.shl x 3)` when `fits60(x)`, `(l.shl x K)` when `uw+K <= 63`,
 * or safe constant `l.add`/`l.sub` of `(l.shl x 3)` (`uw <= 55`, `|K| <= 2^20`, `(K & 7) == 0`).
 */
// local
function xaAirS3TryOp0(opnd: unknown, defM: unknown, uwM: unknown, valtbl: unknown): unknown {
  if (al_eq(xaAirVOpTag(opnd), sym("imm-i"))) {
    const k = xaAirVOpArg1(opnd);
    if (al_truthy(xaAirS3FixnumP(k))) {
      return [sym("imm"), (k >> 3n)];
    } else {
      return null;
    }
  } else if (al_eq(xaAirVOpTag(opnd), sym("var"))) {
    const v = xaAirVOpArg1(opnd);
    const r0 = xaAirS3TryRw(v, defM, uwM, valtbl);
    if ((!(r0 === null))) {
      return r0;
    } else {
      const ins = (defM.get(v) ?? null);
      if ((ins === null)) {
        return null;
      } else {
        const op = al_str(xaAirInstOp(ins));
        const as = xaAirInstArgs(ins);
        if (((al_equal(op, "l.add") || al_equal(op, "l.sub")) &&
          pairp(as) &&
          pairp(tail(as)) &&
          (tail(tail(as)) === null) &&
          al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
          al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
          al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))) &&
          ((xaAirVOpArg1(nth(1n, as)) & 7n) === 0n) &&
          (xaAirVOpArg1(nth(1n, as)) >= -1048576n) &&
          (xaAirVOpArg1(nth(1n, as)) <= 1048576n))) {
          const x = xaAirS3Shl3Fit(xaAirVOpArg1(nth(0n, as)), defM, uwM, valtbl);
          const ux = ((x === null) ? null : (uwM.get(x) ?? null));
          if (((!(ux === null)) && (ux <= 55n))) {
            return [sym("bw"), op, [sym("copy"), x], [sym("imm"), (xaAirVOpArg1(nth(1n, as)) >> 3n)]];
          } else {
            return null;
          }
        } else {
          return null;
        }
      }
    }
  } else {
    return null;
  }
}

// local
function xaAirS3TryOp1(opnd: unknown, defM: unknown, uwM: unknown, valtbl: unknown): unknown {
  const r0 = xaAirS3TryOp0(opnd, defM, uwM, valtbl);
  if ((!(r0 === null))) {
    return r0;
  } else if ((!(al_eq(xaAirVOpTag(opnd), sym("var"))))) {
    return null;
  } else {
    const ins = (defM.get(xaAirVOpArg1(opnd)) ?? null);
    if ((ins === null)) {
      return null;
    } else {
      const op = al_str(xaAirInstOp(ins));
      const as = xaAirInstArgs(ins);
      if (((al_equal(op, "l.or") || al_equal(op, "l.and") || al_equal(op, "l.xor")) &&
        pairp(as) &&
        pairp(tail(as)) &&
        (tail(tail(as)) === null))) {
        const ra = xaAirS3TryOp0(nth(0n, as), defM, uwM, valtbl);
        if ((ra === null)) {
          return null;
        } else {
          const rb = xaAirS3TryOp0(nth(1n, as), defM, uwM, valtbl);
          if ((rb === null)) {
            return null;
          } else {
            return [sym("bw"), op, ra, rb];
          }
        }
      } else {
        return null;
      }
    }
  }
}

/** Depth-2 non-recursive `(l.sar opnd (i 3))` rewriter. */
export function xaAirS3TryOp(opnd: unknown, defM: unknown, uwM: unknown, valtbl: unknown, depth: bigint): unknown {
  const r0 = (
    (depth <= 1n)
      ? xaAirS3TryOp1(opnd, defM, uwM, valtbl)
      : xaAirS3TryOp0(opnd, defM, uwM, valtbl)
  );
  if (((!(r0 === null)) || (depth <= 1n) || (!(al_eq(xaAirVOpTag(opnd), sym("var")))))) {
    return r0;
  } else {
    const ins = (defM.get(xaAirVOpArg1(opnd)) ?? null);
    if ((ins === null)) {
      return null;
    } else {
      const op = al_str(xaAirInstOp(ins));
      const as = xaAirInstArgs(ins);
      if (((al_equal(op, "l.or") || al_equal(op, "l.and") || al_equal(op, "l.xor")) &&
        pairp(as) &&
        pairp(tail(as)) &&
        (tail(tail(as)) === null))) {
        const ra = xaAirS3TryOp1(nth(0n, as), defM, uwM, valtbl);
        if ((ra === null)) {
          return null;
        } else {
          const rb = xaAirS3TryOp1(nth(1n, as), defM, uwM, valtbl);
          if ((rb === null)) {
            return null;
          } else {
            return [sym("bw"), op, ra, rb];
          }
        }
      } else {
        return null;
      }
    }
  }
}

/** Non-recursive depth-2 emitter for rewritten `(l.sar _ 3)` operand `r`. */
// local
function xaAirS3EmitR0(r: unknown, pfx: unknown, valtbl: unknown, taken: unknown, acc: unknown): unknown {
  if (al_eq(head(r), sym("copy"))) {
    return [[sym("var"), nth(1n, r)], acc, taken];
  } else if (al_eq(head(r), sym("imm"))) {
    return [[sym("imm-i"), nth(1n, r)], acc, taken];
  } else if (al_eq(head(r), sym("shl"))) {
    const t0 = xaAirOptLoopFreshBlk(pfx, "_s", 0n, valtbl, taken);
    const i0 = xaAirMkInst(
      [[t0, "i64"]],
      "l.shl",
      [[sym("var"), nth(1n, r)], [sym("imm-i"), nth(2n, r)]],
      null,
      null,
      null
    );
    return [[sym("var"), t0], cons(i0, acc), mapPut(taken, t0, true)];
  } else {
    return null;
  }
}

// local
function xaAirS3EmitR1(r: unknown, pfx: unknown, valtbl: unknown, taken: unknown, acc: unknown): unknown {
  if ((!(al_eq(head(r), sym("bw"))))) {
    return xaAirS3EmitR0(r, pfx, valtbl, taken, acc);
  } else {
    const ea = xaAirS3EmitR0(nth(2n, r), (pfx + "l"), valtbl, taken, acc);
    const eb = xaAirS3EmitR0(nth(3n, r), (pfx + "r"), valtbl, nth(2n, ea), nth(1n, ea));
    const t0 = xaAirOptLoopFreshBlk(pfx, "_b", 0n, valtbl, nth(2n, eb));
    const i0 = xaAirMkInst([[t0, "i64"]], nth(1n, r), [nth(0n, ea), nth(0n, eb)], null, null, null);
    return [[sym("var"), t0], cons(i0, nth(1n, eb)), mapPut(nth(2n, eb), t0, true)];
  }
}

export function xaAirS3EmitR(r: unknown, pfx: unknown, valtbl: unknown, taken: unknown, acc: unknown): unknown {
  if ((!(al_eq(head(r), sym("bw"))))) {
    return xaAirS3EmitR0(r, pfx, valtbl, taken, acc);
  } else {
    const ea = xaAirS3EmitR1(nth(2n, r), (pfx + "l"), valtbl, taken, acc);
    const eb = xaAirS3EmitR1(nth(3n, r), (pfx + "r"), valtbl, nth(2n, ea), nth(1n, ea));
    const t0 = xaAirOptLoopFreshBlk(pfx, "_b", 0n, valtbl, nth(2n, eb));
    const i0 = xaAirMkInst([[t0, "i64"]], nth(1n, r), [nth(0n, ea), nth(0n, eb)], null, null, null);
    return [[sym("var"), t0], cons(i0, nth(1n, eb)), mapPut(nth(2n, eb), t0, true)];
  }
}

/** Non-recursive depth-2 `shl 3`-cancelled operand tree builder & emitter for `xa-air-s3-try-cmp`. */
// local
function xaAirS3CmpTree0(v: unknown, defM: unknown, uwM: unknown, valtbl: unknown): unknown {
  const s0 = xaAirS3Shl3Fit(v, defM, uwM, valtbl);
  if ((!(s0 === null))) {
    return [sym("var"), s0];
  } else {
    return null;
  }
}

// local
function xaAirS3CmpTree1(v: unknown, defM: unknown, uwM: unknown, valtbl: unknown): unknown {
  const s0 = xaAirS3CmpTree0(v, defM, uwM, valtbl);
  if ((!(s0 === null))) {
    return s0;
  } else {
    const ins = (defM.get(v) ?? null);
    if ((ins === null)) {
      return null;
    } else {
      const op = al_str(xaAirInstOp(ins));
      const as = xaAirInstArgs(ins);
      if (((al_equal(op, "l.or") || al_equal(op, "l.and") || al_equal(op, "l.xor")) &&
        pairp(as) &&
        pairp(tail(as)) &&
        (tail(tail(as)) === null) &&
        al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("var")))) {
        const ra = xaAirS3CmpTree0(xaAirVOpArg1(nth(0n, as)), defM, uwM, valtbl);
        if ((ra === null)) {
          return null;
        } else {
          const rb = xaAirS3CmpTree0(xaAirVOpArg1(nth(1n, as)), defM, uwM, valtbl);
          if ((rb === null)) {
            return null;
          } else {
            return [sym("bw"), op, ra, rb];
          }
        }
      } else {
        return null;
      }
    }
  }
}

// local
function xaAirS3CmpTree(v: unknown, defM: unknown, uwM: unknown, valtbl: unknown, depth: bigint): unknown {
  const s0 = ((depth <= 1n) ? xaAirS3CmpTree1(v, defM, uwM, valtbl) : xaAirS3CmpTree0(v, defM, uwM, valtbl));
  if (((!(s0 === null)) || (depth <= 1n))) {
    return s0;
  } else {
    const ins = (defM.get(v) ?? null);
    if ((ins === null)) {
      return null;
    } else {
      const op = al_str(xaAirInstOp(ins));
      const as = xaAirInstArgs(ins);
      if (((al_equal(op, "l.or") || al_equal(op, "l.and") || al_equal(op, "l.xor")) &&
        pairp(as) &&
        pairp(tail(as)) &&
        (tail(tail(as)) === null) &&
        al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("var")))) {
        const ra = xaAirS3CmpTree1(xaAirVOpArg1(nth(0n, as)), defM, uwM, valtbl);
        if ((ra === null)) {
          return null;
        } else {
          const rb = xaAirS3CmpTree1(xaAirVOpArg1(nth(1n, as)), defM, uwM, valtbl);
          if ((rb === null)) {
            return null;
          } else {
            return [sym("bw"), op, ra, rb];
          }
        }
      } else {
        return null;
      }
    }
  }
}

// local
function xaAirS3EmitCt1(ct: unknown, pfx: unknown, valtbl: unknown, taken: unknown, acc: unknown): unknown {
  if (al_eq(head(ct), sym("var"))) {
    return [ct, acc, taken];
  } else {
    const t0 = xaAirOptLoopFreshBlk(pfx, "_c", 0n, valtbl, taken);
    const i0 = xaAirMkInst([[t0, "i64"]], nth(1n, ct), [nth(2n, ct), nth(3n, ct)], null, null, null);
    return [[sym("var"), t0], cons(i0, acc), mapPut(taken, t0, true)];
  }
}

// local
function xaAirS3EmitCt(ct: unknown, pfx: unknown, valtbl: unknown, taken: unknown, acc: unknown): unknown {
  if (al_eq(head(ct), sym("var"))) {
    return [ct, acc, taken];
  } else {
    const ea = xaAirS3EmitCt1(nth(2n, ct), (pfx + "l"), valtbl, taken, acc);
    const eb = xaAirS3EmitCt1(nth(3n, ct), (pfx + "r"), valtbl, nth(2n, ea), nth(1n, ea));
    const t0 = xaAirOptLoopFreshBlk(pfx, "_c", 0n, valtbl, nth(2n, eb));
    const i0 = xaAirMkInst([[t0, "i64"]], nth(1n, ct), [nth(0n, ea), nth(0n, eb)], null, null, null);
    return [[sym("var"), t0], cons(i0, nth(1n, eb)), mapPut(nth(2n, eb), t0, true)];
  }
}

/** Try bit-exact `shl 3` cancellation on a `b1` comparison `(l.eq/ne/lt/le/gt/ge a b)`. */
export function xaAirS3TryCmp(ins: unknown, op: unknown, ds: unknown, as: unknown, defM: unknown, uwM: unknown, valtbl: unknown, pfx: unknown, taken: unknown, acc: unknown): unknown {
  if ((!(al_truthy(xaAirS3CmpOpP(op)) &&
    pairp(ds) &&
    (tail(ds) === null) &&
    al_equal(al_str(xaAirVParamType(head(ds))), "b1") &&
    pairp(as) &&
    pairp(tail(as)) &&
    (tail(tail(as)) === null)))) {
    return null;
  } else {
    const a0 = nth(0n, as);
    const a1 = nth(1n, as);
    const t0 = xaAirVOpTag(a0);
    const t1 = xaAirVOpTag(a1);
    const s0 = (al_eq(t0, sym("var")) ? xaAirS3Shl3Fit(xaAirVOpArg1(a0), defM, uwM, valtbl) : null);
    const s1 = (al_eq(t1, sym("var")) ? xaAirS3Shl3Fit(xaAirVOpArg1(a1), defM, uwM, valtbl) : null);
    if (((!(s0 === null)) && (!(s1 === null)))) {
      return [
        cons(
          xaAirMkInst(
            ds,
            op,
            [[sym("var"), s0], [sym("var"), s1]],
            xaAirInstFacts(ins),
            xaAirInstSrc(ins),
            null
          ),
          acc
        ),
        taken
      ];
    } else if (((!(s0 === null)) &&
      al_eq(t1, sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(a1))) &&
      ((xaAirVOpArg1(a1) & 7n) === 0n))) {
      return [
        cons(
          xaAirMkInst(
            ds,
            op,
            [[sym("var"), s0], [sym("imm-i"), (xaAirVOpArg1(a1) >> 3n)]],
            xaAirInstFacts(ins),
            xaAirInstSrc(ins),
            null
          ),
          acc
        ),
        taken
      ];
    } else if (((!(s1 === null)) &&
      al_eq(t0, sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(a0))) &&
      ((xaAirVOpArg1(a0) & 7n) === 0n))) {
      return [
        cons(
          xaAirMkInst(
            ds,
            op,
            [[sym("imm-i"), (xaAirVOpArg1(a0) >> 3n)], [sym("var"), s1]],
            xaAirInstFacts(ins),
            xaAirInstSrc(ins),
            null
          ),
          acc
        ),
        taken
      ];
    } else if ((al_eq(t0, sym("var")) &&
      al_eq(t1, sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(a1))) &&
      (xaAirVOpArg1(a1) >= 0n) &&
      ((xaAirVOpArg1(a1) & 7n) === 0n))) {
      const ap = xaAirS3AndShl3(xaAirVOpArg1(a0), defM);
      if ((!(ap === null))) {
        const ta = xaAirOptLoopFreshBlk(pfx, "_m", 0n, valtbl, taken);
        const ia = xaAirMkInst(
          [[ta, "i64"]],
          "l.and",
          [[sym("var"), head(ap)], [sym("imm-i"), tail(ap)]],
          null,
          null,
          null
        );
        const ic = xaAirMkInst(
          ds,
          op,
          [[sym("var"), ta], [sym("imm-i"), (xaAirVOpArg1(a1) >> 3n)]],
          xaAirInstFacts(ins),
          xaAirInstSrc(ins),
          null
        );
        return [cons(ic, cons(ia, acc)), mapPut(taken, ta, true)];
      } else {
        const ct = xaAirS3CmpTree(xaAirVOpArg1(a0), defM, uwM, valtbl, 2n);
        if ((ct === null)) {
          return null;
        } else {
          const ec = xaAirS3EmitCt(ct, pfx, valtbl, taken, acc);
          const ic = xaAirMkInst(
            ds,
            op,
            [nth(0n, ec), [sym("imm-i"), (xaAirVOpArg1(a1) >> 3n)]],
            xaAirInstFacts(ins),
            xaAirInstSrc(ins),
            null
          );
          return [cons(ic, nth(1n, ec)), nth(2n, ec)];
        }
      }
    } else {
      return null;
    }
  }
}

/** Map every proven immutable object-length load `(l.load i64 base 3/6)` (guaranteed `0 <= len < 2^56`) to its defining block index `b`. */
export function xaAirBpObjlenDefBlk(blocks: readonly unknown[], b: bigint, nb: bigint, valtbl: unknown, m: unknown): unknown {
  if ((b >= nb)) {
    return m;
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
    return xaAirBpObjlenDefBlk(blocks, al_wrap((b + 1n)), nb, valtbl, xaAirBpObjlenInsts(insts, 0n, al_len(insts), b, valtbl, m));
  }
}

// local
function xaAirBpObjlenInsts(insts: readonly unknown[], i: bigint, n: bigint, b: bigint, valtbl: unknown, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    const ins = al_vec_ref(insts, i);
    const ds = xaAirInstDsts(ins);
    const as = xaAirInstArgs(ins);
    const ok = (
      al_equal(al_str(xaAirInstOp(ins)), "l.load")
        ? (
          pairp(ds)
            ? (
              (tail(ds) === null)
                ? (
                  al_equal(al_str(xaAirVParamType(head(ds))), "i64")
                    ? xaAirOptLicmVecLenArgsP(as, valtbl)
                    : null
                )
                : null
            )
            : null
        )
        : null
    );
    return xaAirBpObjlenInsts(insts, al_wrap((i + 1n)), n, b, valtbl, (al_truthy(ok) ? mapPut(m, xaAirVDstName(head(ds)), b) : m));
  }
}

/** Match single-pred `B2` with no params and exactly `(x2 = l.add x K; c2 = l.ult x2 ln; br c2 B3 Trap)` (`1 <= K <= 16`). */
// local
function xaAirBpMatchB2(blk: unknown, x: unknown, ln: unknown, trap: unknown): unknown {
  const ps = xaAirBlkParams(blk);
  const insts = xaAirBlkInsts(blk);
  const tm = xaAirBlkTerm(blk);
  if ((pairp(ps) ||
    (!(al_len(insts) === 2n)) ||
    (tm === null) ||
    (!(al_equal(al_str(xaAirTermOp(tm)), "br"))))) {
    return null;
  } else {
    const i0 = al_vec_ref(insts, 0n);
    const i1 = al_vec_ref(insts, 1n);
    const d0 = xaAirInstDsts(i0);
    const d1 = xaAirInstDsts(i1);
    const a0 = xaAirInstArgs(i0);
    const a1 = xaAirInstArgs(i1);
    const tas = xaAirTermArgs(tm);
    if ((al_equal(al_str(xaAirInstOp(i0)), "l.add") &&
      pairp(d0) &&
      (tail(d0) === null) &&
      (xaListLen(a0) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, a0)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, a0)), x) &&
      al_eq(xaAirVOpTag(nth(1n, a0)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, a0)))) &&
      (xaAirVOpArg1(nth(1n, a0)) >= 1n) &&
      (xaAirVOpArg1(nth(1n, a0)) <= 16n) &&
      al_equal(al_str(xaAirInstOp(i1)), "l.ult") &&
      pairp(d1) &&
      (tail(d1) === null) &&
      (xaListLen(a1) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, a1)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, a1)), xaAirVDstName(head(d0))) &&
      al_eq(xaAirVOpTag(nth(1n, a1)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(1n, a1)), ln) &&
      (xaListLen(tas) === 3n) &&
      al_eq(xaAirVOpTag(nth(0n, tas)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, tas)), xaAirVDstName(head(d1))) &&
      al_eq(xaAirVOpTag(nth(1n, tas)), sym("blk-ref")) &&
      (xaAirVOpArg2(nth(1n, tas)) === null) &&
      al_eq(xaAirVOpTag(nth(2n, tas)), sym("blk-ref")) &&
      (xaAirVOpArg2(nth(2n, tas)) === null) &&
      al_equal(xaAirVOpArg1(nth(2n, tas)), trap))) {
      return [
        xaAirVOpArg1(nth(1n, a0)),
        xaAirVDstName(head(d0)),
        xaAirVDstName(head(d1)),
        xaAirVOpArg1(nth(1n, tas))
      ];
    } else {
      return null;
    }
  }
}

/** Insert forward-ordered `extras` (`(list ge dm lm)`) right after `ln`'s definition inside `insts`. */
// local
function xaAirBpInsAfter(insts: readonly unknown[], i: bigint, n: bigint, ln: unknown, extras: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const ins = al_vec_ref(insts, i);
    const ds = xaAirInstDsts(ins);
    const hit = (pairp(ds) && (al_bool((tail(ds) === null)) && al_equal(xaAirVDstName(head(ds)), ln)));
    return xaAirBpInsAfter(insts, al_wrap((i + 1n)), n, ln, extras, (al_truthy(hit) ? xaRevPrepend(extras, cons(ins, acc)) : cons(ins, acc)));
  }
}

/** Merge `(x <u len) && (x+K <u len)` same-trap checks (`len` from proven object-length load) into `(x <u max(len-K,0))`. */
// local
function xaAirBpScan(blocks: readonly unknown[], b: bigint, nb: bigint, blkidx: unknown, predCnt: unknown, lenM: unknown, valtbl: unknown, taken: unknown, limM: unknown, insM: unknown, edits: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return [edits, insM, chg];
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const n = al_len(insts);
    const tm = xaAirBlkTerm(blk);
    if (((n < 1n) || (tm === null) || (!(al_equal(al_str(xaAirTermOp(tm)), "br"))))) {
      return xaAirBpScan(blocks, al_wrap((b + 1n)), nb, blkidx, predCnt, lenM, valtbl, taken, limM, insM, edits, chg);
    } else {
      const last = al_vec_ref(insts, al_wrap((n - 1n)));
      const ld = xaAirInstDsts(last);
      const la = xaAirInstArgs(last);
      const tas = xaAirTermArgs(tm);
      const ok1 = (
        al_equal(al_str(xaAirInstOp(last)), "l.ult") &&
        (
          pairp(ld) &&
          (
            al_bool((tail(ld) === null)) &&
            (
              al_bool((xaListLen(la) === 2n)) &&
              (
                al_eq(xaAirVOpTag(nth(0n, la)), sym("var")) &&
                (
                  al_eq(xaAirVOpTag(nth(1n, la)), sym("var")) &&
                  (
                    al_bool(lenM.has(xaAirVOpArg1(nth(1n, la)))) &&
                    (
                      al_bool((xaListLen(tas) === 3n)) &&
                      (
                        al_eq(xaAirVOpTag(nth(0n, tas)), sym("var")) &&
                        (
                          al_equal(xaAirVOpArg1(nth(0n, tas)), xaAirVDstName(head(ld))) &&
                          (
                            al_eq(xaAirVOpTag(nth(1n, tas)), sym("blk-ref")) &&
                            (
                              al_bool((xaAirVOpArg2(nth(1n, tas)) === null)) &&
                              (
                                al_eq(xaAirVOpTag(nth(2n, tas)), sym("blk-ref")) &&
                                al_bool((xaAirVOpArg2(nth(2n, tas)) === null))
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
      const b2id = (al_truthy(ok1) ? (blkidx.get(xaAirVOpArg1(nth(1n, tas))) ?? null) : null);
      const x = (al_truthy(ok1) ? xaAirVOpArg1(nth(0n, la)) : null);
      const ln = (al_truthy(ok1) ? xaAirVOpArg1(nth(1n, la)) : null);
      const trap = (al_truthy(ok1) ? xaAirVOpArg1(nth(2n, tas)) : null);
      const m2 = (
        ((!(b2id === null)) && (!(b2id === b)) && al_equal((predCnt.get(b2id) ?? null), 1n))
          ? xaAirBpMatchB2(al_vec_ref(blocks, b2id), x, ln, trap)
          : null
      );
      if (((m2 === null) ||
        (!(al_truthy(xaAirSbbNoEscapeP(blocks, 0n, nb, mapPut(new Map(), b2id, true), mapPut(mapPut(new Map(), nth(1n, m2), true), nth(2n, m2), true))))))) {
        return xaAirBpScan(blocks, al_wrap((b + 1n)), nb, blkidx, predCnt, lenM, valtbl, taken, limM, insM, edits, chg);
      } else {
        const k = nth(0n, m2);
        const b3nm = nth(3n, m2);
        const lkey = (ln + ":" + numberToString(k));
        const hit = (limM.get(lkey) ?? null);
        const lmNm = ((!(hit === null)) ? hit : xaAirOptLoopFreshBlk(("_bpl_" + ln + "_"), "", k, valtbl, taken));
        const geNm = (
          (!(hit === null))
            ? null
            : xaAirOptLoopFreshBlk(("_bpg_" + ln + "_"), "", k, valtbl, mapPut(taken, lmNm, true))
        );
        const dmNm = (
          (!(hit === null))
            ? null
            : xaAirOptLoopFreshBlk(
              ("_bpd_" + ln + "_"),
              "",
              k,
              valtbl,
              mapPut(mapPut(taken, lmNm, true), geNm, true)
            )
        );
        const tk0 = ((!(hit === null)) ? taken : mapPut(mapPut(mapPut(taken, lmNm, true), geNm, true), dmNm, true));
        const ncNm = xaAirOptLoopFreshBlk(("_bpc_" + numberToString(b) + "_"), "", k, valtbl, tk0);
        const tk1 = mapPut(tk0, ncNm, true);
        const ex = (
          (!(hit === null))
            ? null
            : [
              xaAirMkInst([[geNm, "b1"]], "l.uge", [[sym("var"), ln], [sym("imm-i"), k]], null, null, null),
              xaAirMkInst([[dmNm, "i64"]], "l.sub", [[sym("var"), ln], [sym("imm-i"), k]], null, null, null),
              xaAirMkInst(
                [[lmNm, "i64"]],
                "l.select",
                [[sym("var"), geNm], [sym("var"), dmNm], [sym("imm-i"), 0n]],
                null,
                null,
                null
              )
            ]
        );
        const db = (lenM.get(ln) ?? null);
        const insM1 = ((ex === null) ? insM : mapPut(insM, db, cons(cons(ln, ex), (insM.get(db) ?? null))));
        const nlast = xaAirMkInst(
          [[ncNm, "b1"]],
          "l.ult",
          [[sym("var"), x], [sym("var"), lmNm]],
          xaAirInstFacts(last),
          xaAirInstSrc(last),
          xaAirInstAttrs(last)
        );
        const ninsts = xaAirListToVec(reverse(cons(nlast, xaAirOptGvnPrefix(insts, 0n, al_wrap((n - 1n)), null))));
        const ntm = xaAirMkTerm(
          "br",
          [[sym("var"), ncNm], [sym("blk-ref"), b3nm, null], nth(2n, tas)],
          xaAirTermSrc(tm),
          xaAirTermAttrs(tm)
        );
        const nblk = xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), ninsts, ntm, xaAirBlkAttrs(blk));
        return xaAirBpScan(blocks, al_wrap((b + 1n)), nb, blkidx, predCnt, lenM, valtbl, tk1, ((hit === null) ? mapPut(limM, lkey, lmNm) : limM), insM1, mapPut(edits, b, nblk), true);
      }
    }
  }
}

export function xaAirBpApplyIns(insts: unknown, pairs: unknown): unknown {
  if ((pairs === null)) {
    return insts;
  } else {
    return xaAirBpApplyIns(xaAirBpInsAfter(insts, 0n, al_len(insts), head(head(pairs)), tail(head(pairs)), null), tail(pairs));
  }
}

// local
function xaAirBpMerge(blocks: readonly unknown[], b: bigint, nb: bigint, edits: unknown, insM: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const b0 = (edits.has(b) ? (edits.get(b) ?? null) : al_vec_ref(blocks, b));
    const ps = (insM.get(b) ?? null);
    const b1 = (
      (ps === null)
        ? b0
        : xaAirMkBlk(
          xaAirBlkId(b0),
          xaAirBlkName(b0),
          xaAirBlkParams(b0),
          xaAirBpApplyIns(xaAirBlkInsts(b0), ps),
          xaAirBlkTerm(b0),
          xaAirBlkAttrs(b0)
        )
    );
    return xaAirBpMerge(blocks, al_wrap((b + 1n)), nb, edits, insM, cons(b1, acc));
  }
}

/** Public entry: Merge consecutive `(x <u len) && (x+K <u len)` same-trap bounds checks on `-O2` functions. */
export function xaAirOptBcePairFn(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    const blocks = xaAirFnBlocks(fn);
    const nb = al_len(blocks);
    if ((nb < 3n)) {
      return fn;
    } else {
      const blkidx = xaAirFnBlkidx(fn);
      const vt = xaAirFnValtbl(fn);
      const lenM = xaAirBpObjlenDefBlk(blocks, 0n, nb, vt, new Map());
      if ((al_len(lenM) === 0n)) {
        return fn;
      } else {
        const predCnt = xaAirOptLDpPredCounts(blocks, 0n, nb, blkidx, new Map());
        const r = xaAirBpScan(blocks, 0n, nb, blkidx, predCnt, lenM, vt, new Map(), new Map(), new Map(), new Map(), null);
        if ((!(al_truthy(nth(2n, r))))) {
          return fn;
        } else {
          return xaAirOptLCfgDce(xaAirOptRebuildFn(fn, xaAirBpMerge(blocks, 0n, nb, nth(0n, r), nth(1n, r), null)));
        }
      }
    }
  }
}

/** Also expose `xa-air-r1-dom-p`, `xa-air-r1-pure-sink-op-p`, `xa-air-r1-no-val-args-p` for `xa_comp_mod_m4b_b.aln`. */
export function xaAirR1DomP(a: bigint, b: bigint, idom: unknown, fuel: bigint): unknown {
  if ((a === b)) {
    return true;
  } else if (((fuel <= 0n) || (b <= 0n))) {
    return null;
  } else {
    const p = (idom.get(b) ?? null);
    if (((p === null) || (p === b))) {
      return null;
    } else {
      return xaAirR1DomP(a, p, idom, al_wrap((fuel - 1n)));
    }
  }
}

/** Minimum signed bit-width `w` (`1..61`) such that `k` lies in `[-2^(w-1), 2^(w-1)-1]` (requires fixnum `k`). */
// local
function xaAirR1Ubits(u: bigint, w: bigint): bigint {
  if (((u <= 0n) || (w >= 62n))) {
    return w;
  } else {
    return xaAirR1Ubits((u >> 1n), al_wrap((w + 1n)));
  }
}

// local
function xaAirR1ImmSw(k: bigint): bigint {
  if ((k === 0n)) {
    return 1n;
  } else if ((k > 0n)) {
    return al_wrap((xaAirR1Ubits(k, 0n) + 1n));
  } else if ((k === -1n)) {
    return 1n;
  } else {
    return al_wrap((xaAirR1Ubits(al_wrap((-1n - k)), 0n) + 1n));
  }
}

/** Operand signed bit-width (`1..63`, or `64` if unknown/unbounded). */
// local
function xaAirR1OpSw(opnd: unknown, swM: unknown): bigint {
  if (al_eq(xaAirVOpTag(opnd), sym("imm-i"))) {
    const k = xaAirVOpArg1(opnd);
    if (al_truthy(xaAirS3FixnumP(k))) {
      return xaAirR1ImmSw(k);
    } else {
      return 64n;
    }
  } else if (al_eq(xaAirVOpTag(opnd), sym("var"))) {
    const w = (swM.get(xaAirVOpArg1(opnd)) ?? null);
    if ((w === null)) {
      return 64n;
    } else {
      return w;
    }
  } else {
    return 64n;
  }
}

/** True when operand is a proven multiple of 8 (`(val & 7) == 0`). */
// local
function xaAirR1OpM8P(opnd: unknown, m8M: unknown): unknown {
  if (al_eq(xaAirVOpTag(opnd), sym("imm-i"))) {
    const k = xaAirVOpArg1(opnd);
    return (al_truthy(xaAirS3FixnumP(k)) ? al_bool(((k & 7n) === 0n)) : null);
  } else if (al_eq(xaAirVOpTag(opnd), sym("var"))) {
    return al_bool(m8M.has(xaAirVOpArg1(opnd)));
  } else {
    return null;
  }
}

/**
 * Collect single-dst defs (`def-m`), `(blk . idx)` (`dpos-m`), existing `(l.sar v 3)` lists (`s3e-m`), and shifted
 * `(l.sar (l.add b 8*K) 3)` lists (`s3a-m`: `b -> (list (dn K blk idx) ...)`).
 */
// local
function xaAirR1ScanBlk(insts: readonly unknown[], i: bigint, n: bigint, b: bigint, defM: unknown, dposM: unknown, s3eM: unknown, s3aM: unknown): unknown {
  if ((i >= n)) {
    return [defM, dposM, s3eM, s3aM];
  } else {
    const ins = al_vec_ref(insts, i);
    const ds = xaAirInstDsts(ins);
    const as = xaAirInstArgs(ins);
    if ((!(pairp(ds) && (tail(ds) === null)))) {
      return xaAirR1ScanBlk(insts, al_wrap((i + 1n)), n, b, defM, dposM, s3eM, s3aM);
    } else {
      const dn = xaAirVDstName(head(ds));
      const op = al_str(xaAirInstOp(ins));
      const isS3 = (
        al_equal(op, "l.sar") &&
        (
          al_bool((xaListLen(as) === 2n)) &&
          (
            al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
            (al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) && al_equal(xaAirVOpArg1(nth(1n, as)), 3n))
          )
        )
      );
      const v0 = (al_truthy(isS3) ? xaAirVOpArg1(nth(0n, as)) : null);
      const s3e1 = (al_truthy(isS3) ? mapPut(s3eM, v0, cons([dn, b, i], (s3eM.get(v0) ?? null))) : s3eM);
      const ai = (al_truthy(isS3) ? (defM.get(v0) ?? null) : null);
      const aas = (((!(ai === null)) && al_equal(al_str(xaAirInstOp(ai)), "l.add")) ? xaAirInstArgs(ai) : null);
      const s3a1 = (
        ((xaListLen(aas) === 2n) &&
          al_eq(xaAirVOpTag(nth(0n, aas)), sym("var")) &&
          al_eq(xaAirVOpTag(nth(1n, aas)), sym("imm-i")) &&
          al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, aas)))) &&
          ((xaAirVOpArg1(nth(1n, aas)) & 7n) === 0n) &&
          (xaAirVOpArg1(nth(1n, aas)) >= -1024n) &&
          (xaAirVOpArg1(nth(1n, aas)) <= 1024n))
          ? (() => {
            const bv = xaAirVOpArg1(nth(0n, aas));
            return mapPut(s3aM, bv, cons([dn, (xaAirVOpArg1(nth(1n, aas)) >> 3n), b, i], (s3aM.get(bv) ?? null)));
          })()
          : s3aM
      );
      return xaAirR1ScanBlk(insts, al_wrap((i + 1n)), n, b, mapPut(defM, dn, ins), mapPut(dposM, dn, cons(b, i)), s3e1, s3a1);
    }
  }
}

export function xaAirR1ScanBlks(blocks: readonly unknown[], b: bigint, nb: bigint, defM: unknown, dposM: unknown, s3eM: unknown, s3aM: unknown): unknown {
  if ((b >= nb)) {
    return [defM, dposM, s3eM, s3aM];
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
    const r = xaAirR1ScanBlk(insts, 0n, al_len(insts), b, defM, dposM, s3eM, s3aM);
    return xaAirR1ScanBlks(blocks, al_wrap((b + 1n)), nb, nth(0n, r), nth(1n, r), nth(2n, r), nth(3n, r));
  }
}

/** Compute signed bit-width `sw` (`1..63`, else `64`) and `m8` flag for one `i64` instruction. */
// local
function xaAirR1InstSwM8(op: unknown, as: unknown, swM: unknown, m8M: unknown, vt: unknown): unknown {
  const na = xaListLen(as);
  if ((al_equal(op, "l.sext") && (na === 2n) && al_eq(xaAirVOpTag(nth(1n, as)), sym("var")))) {
    const ty = al_str(xaAirVValType(xaAirVOpArg1(nth(1n, as)), vt));
    return cons(
      (al_equal(ty, "i32") ? 32n : (al_equal(ty, "i16") ? 16n : (al_equal(ty, "i8") ? 8n : 64n))),
      null
    );
  } else if ((al_equal(op, "l.zext") && (na === 2n) && al_eq(xaAirVOpTag(nth(1n, as)), sym("var")))) {
    const ty = al_str(xaAirVValType(xaAirVOpArg1(nth(1n, as)), vt));
    return cons(
      (al_equal(ty, "i32") ? 33n : (al_equal(ty, "i16") ? 17n : (al_equal(ty, "i8") ? 9n : (al_equal(ty, "b1") ? 2n : 64n)))),
      null
    );
  } else if ((al_equal(op, "l.sar") &&
    (na === 2n) &&
    al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
    al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))))) {
    const k = xaAirVOpArg1(nth(1n, as));
    const w0 = xaAirR1OpSw(nth(0n, as), swM);
    return cons(
      (
        ((k >= 1n) && (k <= 63n))
          ? (() => {
            const w1 = al_wrap((w0 - k));
            if ((w1 < 1n)) {
              return 1n;
            } else {
              return w1;
            }
          })()
          : 64n
      ),
      null
    );
  } else if ((al_equal(op, "l.shr") &&
    (na === 2n) &&
    al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
    al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))))) {
    const k = xaAirVOpArg1(nth(1n, as));
    return cons((((k >= 2n) && (k <= 63n)) ? al_wrap((65n - k)) : 64n), null);
  } else if ((al_equal(op, "l.val.bits") && (na === 1n) && al_eq(xaAirVOpTag(nth(0n, as)), sym("var")))) {
    const fs = xaAirVValFacts(xaAirVOpArg1(nth(0n, as)), vt);
    const isFix = xaAirOptTagsHasP(fs, "fix");
    const rg = (al_truthy(isFix) ? xaAirOptBwRangeFact(fs) : null);
    const sw = (
      ((!(rg === null)) &&
        al_truthy(xaAirS3FixnumP(head(rg))) &&
        al_truthy(xaAirS3FixnumP(tail(rg))) &&
        (head(rg) >= -1000000000000n) &&
        (tail(rg) <= 1000000000000n))
        ? (() => {
          const wa = xaAirR1ImmSw(al_wrap((head(rg) * 8n)));
          const wb = xaAirR1ImmSw(al_wrap((tail(rg) * 8n)));
          if ((wa >= wb)) {
            return wa;
          } else {
            return wb;
          }
        })()
        : 64n
    );
    return cons(sw, isFix);
  } else if ((al_equal(op, "l.mul") &&
    (na === 2n) &&
    al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
    al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))))) {
    const k = xaAirVOpArg1(nth(1n, as));
    const wk = xaAirR1ImmSw(k);
    const wa = xaAirR1OpSw(nth(0n, as), swM);
    return cons(
      (((wa <= 62n) && (al_wrap((wa + wk)) <= 63n)) ? al_wrap((wa + wk)) : 64n),
      (((k & 7n) === 0n) ? true : xaAirR1OpM8P(nth(0n, as), m8M))
    );
  } else if (((al_equal(op, "l.rem") || al_equal(op, "l.urem")) &&
    (na === 2n) &&
    al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
    al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))))) {
    const d = xaAirVOpArg1(nth(1n, as));
    return cons((((d >= 1n) && (d <= 1073741823n)) ? xaAirR1ImmSw(d) : 64n), null);
  } else if ((al_equal(op, "l.select") && (na === 3n))) {
    const wa = xaAirR1OpSw(nth(1n, as), swM);
    const wb = xaAirR1OpSw(nth(2n, as), swM);
    const m8 = (al_truthy(xaAirR1OpM8P(nth(1n, as), m8M)) ? xaAirR1OpM8P(nth(2n, as), m8M) : null);
    return cons((((wa <= 63n) && (wb <= 63n)) ? ((wa >= wb) ? wa : wb) : 64n), m8);
  } else if ((al_equal(op, "l.shl") &&
    (na === 2n) &&
    al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
    al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))))) {
    const k = xaAirVOpArg1(nth(1n, as));
    const w0 = xaAirR1OpSw(nth(0n, as), swM);
    return cons(
      (((k >= 1n) && (k <= 30n) && (al_wrap((w0 + k)) <= 63n)) ? al_wrap((w0 + k)) : 64n),
      (al_bool((k >= 3n)) && al_bool((k <= 63n)))
    );
  } else if ((al_equal(op, "l.and") && (na === 2n))) {
    const m8 = al_or(xaAirR1OpM8P(nth(0n, as), m8M), () => xaAirR1OpM8P(nth(1n, as), m8M));
    const k1 = (
      (al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))))
        ? xaAirVOpArg1(nth(1n, as))
        : -1n
    );
    const w = (
      (k1 >= 0n)
        ? xaAirR1ImmSw(k1)
        : (() => {
          const wa = xaAirR1OpSw(nth(0n, as), swM);
          const wb = xaAirR1OpSw(nth(1n, as), swM);
          if (((wa <= 63n) && (wb <= 63n))) {
            if ((wa >= wb)) {
              return wa;
            } else {
              return wb;
            }
          } else {
            return 64n;
          }
        })()
    );
    return cons(w, m8);
  } else if (((al_equal(op, "l.or") || al_equal(op, "l.xor")) && (na === 2n))) {
    const wa = xaAirR1OpSw(nth(0n, as), swM);
    const wb = xaAirR1OpSw(nth(1n, as), swM);
    const m8 = (al_truthy(xaAirR1OpM8P(nth(0n, as), m8M)) ? xaAirR1OpM8P(nth(1n, as), m8M) : null);
    return cons((((wa <= 63n) && (wb <= 63n)) ? ((wa >= wb) ? wa : wb) : 64n), m8);
  } else if (((al_equal(op, "l.add") || al_equal(op, "l.sub")) && (na === 2n))) {
    const wa = xaAirR1OpSw(nth(0n, as), swM);
    const wb = xaAirR1OpSw(nth(1n, as), swM);
    const m8 = (al_truthy(xaAirR1OpM8P(nth(0n, as), m8M)) ? xaAirR1OpM8P(nth(1n, as), m8M) : null);
    return cons((((wa <= 61n) && (wb <= 61n)) ? al_wrap((((wa >= wb) ? wa : wb) + 1n)) : 64n), m8);
  } else {
    return cons(64n, null);
  }
}

// local
function xaAirR1PropBlk(insts: readonly unknown[], i: bigint, n: bigint, swM: unknown, m8M: unknown, vt: unknown): unknown {
  if ((i >= n)) {
    return cons(swM, m8M);
  } else {
    const ins = al_vec_ref(insts, i);
    const ds = xaAirInstDsts(ins);
    if ((!(pairp(ds) && (tail(ds) === null) && al_equal(al_str(xaAirVParamType(head(ds))), "i64")))) {
      return xaAirR1PropBlk(insts, al_wrap((i + 1n)), n, swM, m8M, vt);
    } else {
      const dn = xaAirVDstName(head(ds));
      const r = xaAirR1InstSwM8(al_str(xaAirInstOp(ins)), xaAirInstArgs(ins), swM, m8M, vt);
      const w = head(r);
      const m8 = tail(r);
      const old = (swM.get(dn) ?? null);
      const sw1 = (((w < 64n) && ((old === null) || (w < old))) ? mapPut(swM, dn, w) : swM);
      const m81 = (al_truthy(m8) ? mapPut(m8M, dn, true) : m8M);
      return xaAirR1PropBlk(insts, al_wrap((i + 1n)), n, sw1, m81, vt);
    }
  }
}

export function xaAirR1PropBlks(blocks: readonly unknown[], b: bigint, nb: bigint, swM: unknown, m8M: unknown, vt: unknown): unknown {
  if ((b >= nb)) {
    return cons(swM, m8M);
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
    const r = xaAirR1PropBlk(insts, 0n, al_len(insts), swM, m8M, vt);
    return xaAirR1PropBlks(blocks, al_wrap((b + 1n)), nb, head(r), tail(r), vt);
  }
}

/** Collect per-block incoming `blk-ref` edge arg lists (`in-m`: `bid -> (list args ...)`), marking `'sw` if `sw-arm`. */
// local
function xaAirR1InOps(tas: unknown, blkidx: unknown, inM: unknown): unknown {
  if ((tas === null)) {
    return inM;
  } else {
    const a = head(tas);
    const tg = xaAirVOpTag(a);
    if (al_eq(tg, sym("blk-ref"))) {
      const tid = (blkidx.get(xaAirVOpArg1(a)) ?? null);
      return xaAirR1InOps(tail(tas), blkidx, (
        ((tid === null) || al_eq((inM.get(tid) ?? null), sym("sw")))
          ? inM
          : mapPut(inM, tid, cons(xaAirVOpArg2(a), (inM.get(tid) ?? null)))
      ));
    } else if (al_eq(tg, sym("sw-arm"))) {
      const br = xaAirVOpArg2(a);
      const tid = (al_eq(xaAirVOpTag(br), sym("blk-ref")) ? (blkidx.get(xaAirVOpArg1(br)) ?? null) : null);
      return xaAirR1InOps(tail(tas), blkidx, ((tid === null) ? inM : mapPut(inM, tid, sym("sw"))));
    } else {
      return xaAirR1InOps(tail(tas), blkidx, inM);
    }
  }
}

export function xaAirR1CollectIn(blocks: readonly unknown[], b: bigint, nb: bigint, blkidx: unknown, inM: unknown): unknown {
  if ((b >= nb)) {
    return inM;
  } else {
    const tm = xaAirBlkTerm(al_vec_ref(blocks, b));
    return xaAirR1CollectIn(blocks, al_wrap((b + 1n)), nb, blkidx, ((tm === null) ? inM : xaAirR1InOps(xaAirTermArgs(tm), blkidx, inM)));
  }
}

/** Compute max signed width across all incoming edge args at param index `pi` (ignoring self-loops `arg == pnm`). */
// local
function xaAirR1BparamSw(edges: unknown, pi: bigint, pnm: unknown, swM: unknown, mx: bigint): bigint {
  if ((edges === null)) {
    return mx;
  } else {
    const as = head(edges);
    const a = ((pi < xaListLen(as)) ? nth(pi, as) : null);
    if ((a === null)) {
      return 64n;
    } else if ((al_eq(xaAirVOpTag(a), sym("var")) && al_equal(xaAirVOpArg1(a), pnm))) {
      return xaAirR1BparamSw(tail(edges), pi, pnm, swM, mx);
    } else {
      const w = xaAirR1OpSw(a, swM);
      if ((w >= 64n)) {
        return 64n;
      } else {
        return xaAirR1BparamSw(tail(edges), pi, pnm, swM, ((w > mx) ? w : mx));
      }
    }
  }
}

// local
function xaAirR1PropBpsOne(ps: unknown, pi: bigint, edges: unknown, swM: unknown): unknown {
  if ((ps === null)) {
    return swM;
  } else {
    const p = head(ps);
    const pnm = xaAirVDstName(p);
    const pty = al_str(xaAirVParamType(p));
    if ((!(al_equal(pty, "i64")))) {
      return xaAirR1PropBpsOne(tail(ps), al_wrap((pi + 1n)), edges, swM);
    } else {
      const w = xaAirR1BparamSw(edges, pi, pnm, swM, 0n);
      return xaAirR1PropBpsOne(tail(ps), al_wrap((pi + 1n)), edges, (((w >= 1n) && (w <= 63n)) ? mapPut(swM, pnm, w) : swM));
    }
  }
}

export function xaAirR1PropBparams(blocks: readonly unknown[], b: bigint, nb: bigint, inM: unknown, swM: unknown): unknown {
  if ((b >= nb)) {
    return swM;
  } else {
    const ps = xaAirBlkParams(al_vec_ref(blocks, b));
    const es = (inM.get(b) ?? null);
    if (((b === 0n) || (ps === null) || (es === null) || al_eq(es, sym("sw")))) {
      return xaAirR1PropBparams(blocks, al_wrap((b + 1n)), nb, inM, swM);
    } else {
      return xaAirR1PropBparams(blocks, al_wrap((b + 1n)), nb, inM, xaAirR1PropBpsOne(ps, 0n, es, swM));
    }
  }
}

/** Count total var uses (`1` vs `2` = multi-use) and per-block var use sets (`buse-m`: `bid -> map(var -> t)`). */
// local
function xaAirR1UcntBargs(as: unknown, ucnt: unknown, bm: unknown): unknown {
  if ((as === null)) {
    return cons(ucnt, bm);
  } else {
    const a = head(as);
    if (al_eq(xaAirVOpTag(a), sym("var"))) {
      const v = xaAirVOpArg1(a);
      const c = (ucnt.get(v) ?? null);
      return xaAirR1UcntBargs(tail(as), mapPut(ucnt, v, ((c === null) ? 1n : 2n)), mapPut(bm, v, true));
    } else {
      return xaAirR1UcntBargs(tail(as), ucnt, bm);
    }
  }
}

// local
function xaAirR1UcntOps(as: unknown, ucnt: unknown, bm: unknown): unknown {
  if ((as === null)) {
    return cons(ucnt, bm);
  } else {
    const a = head(as);
    const tg = xaAirVOpTag(a);
    if (al_eq(tg, sym("var"))) {
      const v = xaAirVOpArg1(a);
      const c = (ucnt.get(v) ?? null);
      return xaAirR1UcntOps(tail(as), mapPut(ucnt, v, ((c === null) ? 1n : 2n)), mapPut(bm, v, true));
    } else if (al_eq(tg, sym("blk-ref"))) {
      const r = xaAirR1UcntBargs(xaAirVOpArg2(a), ucnt, bm);
      return xaAirR1UcntOps(tail(as), head(r), tail(r));
    } else if (al_eq(tg, sym("sw-arm"))) {
      const br = xaAirVOpArg2(a);
      const r = (
        al_eq(xaAirVOpTag(br), sym("blk-ref"))
          ? xaAirR1UcntBargs(xaAirVOpArg2(br), ucnt, bm)
          : cons(ucnt, bm)
      );
      return xaAirR1UcntOps(tail(as), head(r), tail(r));
    } else {
      return xaAirR1UcntOps(tail(as), ucnt, bm);
    }
  }
}

// local
function xaAirR1UcntInsts(insts: readonly unknown[], i: bigint, n: bigint, ucnt: unknown, bm: unknown): unknown {
  if ((i >= n)) {
    return cons(ucnt, bm);
  } else {
    const r = xaAirR1UcntOps(xaAirInstArgs(al_vec_ref(insts, i)), ucnt, bm);
    return xaAirR1UcntInsts(insts, al_wrap((i + 1n)), n, head(r), tail(r));
  }
}

export function xaAirR1UcntBlks(blocks: readonly unknown[], b: bigint, nb: bigint, ucnt: unknown, buseM: unknown): unknown {
  if ((b >= nb)) {
    return cons(ucnt, buseM);
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    const r0 = xaAirR1UcntInsts(insts, 0n, al_len(insts), ucnt, new Map());
    const r1 = ((tm === null) ? r0 : xaAirR1UcntOps(xaAirTermArgs(tm), head(r0), tail(r0)));
    return xaAirR1UcntBlks(blocks, al_wrap((b + 1n)), nb, head(r1), mapPut(buseM, b, tail(r1)));
  }
}

/**
 * Map `var -> single-pred true-branch block id` for `(br (l.ult var L) T F)` where `0 < L < 2^56` (`len-m` or imm).
 * NOTE: `ult-m` is used strictly to prove `0 <= var < 2^56` (no 64-bit signed overflow on small `+k`), NEVER as an object bound!
 */
// local
function xaAirR1CollectUlt(blocks: readonly unknown[], b: bigint, nb: bigint, blkidx: unknown, predCnt: unknown, lenM: unknown, ultM: unknown): unknown {
  if ((b >= nb)) {
    return ultM;
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const n = al_len(insts);
    const tm = xaAirBlkTerm(blk);
    if (((n < 1n) || (tm === null) || (!(al_equal(al_str(xaAirTermOp(tm)), "br"))))) {
      return xaAirR1CollectUlt(blocks, al_wrap((b + 1n)), nb, blkidx, predCnt, lenM, ultM);
    } else {
      const last = al_vec_ref(insts, al_wrap((n - 1n)));
      const ld = xaAirInstDsts(last);
      const la = xaAirInstArgs(last);
      const tas = xaAirTermArgs(tm);
      const limOk = (
        (xaListLen(la) === 2n)
          ? (
            (al_eq(xaAirVOpTag(nth(1n, la)), sym("var")) && lenM.has(xaAirVOpArg1(nth(1n, la))))
              ? true
              : (
                al_eq(xaAirVOpTag(nth(1n, la)), sym("imm-i"))
                  ? (
                    al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, la))))
                      ? (
                        al_bool((xaAirVOpArg1(nth(1n, la)) > 0n)) &&
                        al_bool((xaAirVOpArg1(nth(1n, la)) < 72057594037927936n))
                      )
                      : null
                  )
                  : null
              )
          )
          : null
      );
      const ok = (
        al_equal(al_str(xaAirInstOp(last)), "l.ult")
          ? (
            pairp(ld)
              ? (
                (tail(ld) === null)
                  ? (
                    (xaListLen(la) === 2n)
                      ? (
                        al_eq(xaAirVOpTag(nth(0n, la)), sym("var"))
                          ? (
                            al_truthy(limOk)
                              ? (
                                al_bool((xaListLen(tas) === 3n)) &&
                                (
                                  al_eq(xaAirVOpTag(nth(0n, tas)), sym("var")) &&
                                  (
                                    al_equal(xaAirVOpArg1(nth(0n, tas)), xaAirVDstName(head(ld))) &&
                                    al_eq(xaAirVOpTag(nth(1n, tas)), sym("blk-ref"))
                                  )
                                )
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
      const tid = (al_truthy(ok) ? (blkidx.get(xaAirVOpArg1(nth(1n, tas))) ?? null) : null);
      const vx = (al_truthy(ok) ? xaAirVOpArg1(nth(0n, la)) : null);
      const ult1 = (
        ((!(tid === null)) && al_equal((predCnt.get(tid) ?? null), 1n) && (!ultM.has(vx)))
          ? mapPut(ultM, vx, tid)
          : ultM
      );
      return xaAirR1CollectUlt(blocks, al_wrap((b + 1n)), nb, blkidx, predCnt, lenM, ult1);
    }
  }
}

/** True when `v` is proven `0 <= v < obj_len < 2^56` at block `b` via a dominating single-pred `l.ult` true branch. */
// local
function xaAirR1UltDomP(v: unknown, b: bigint, ultM: unknown, idom: unknown, nb: bigint): unknown {
  const tb = (ultM.get(v) ?? null);
  return ((!(tb === null)) ? xaAirR1DomP(tb, b, idom, nb) : null);
}

/** Look up an existing dominating `(l.sar v 3)` result before `(b, idx)` without extending live ranges across unrelated blocks. */
// local
function xaAirR1DomS3List(es: unknown, b: bigint, idx: bigint, selfDn: unknown, ctx: unknown): unknown {
  if ((es === null)) {
    return null;
  } else {
    const e = head(es);
    const dn = nth(0n, e);
    const db = nth(1n, e);
    const di = nth(2n, e);
    const idom = al_vec_ref(ctx, 4n);
    const nb = al_vec_ref(ctx, 6n);
    const buseM = al_vec_ref(ctx, 8n);
    const predCnt = al_vec_ref(ctx, 9n);
    const domOk = (
      (!(al_equal(dn, selfDn)))
        ? ((db === b) ? al_bool((di < idx)) : xaAirR1DomP(db, b, idom, nb))
        : null
    );
    const nearOk = (
      al_bool((db === b)) ||
      (
        al_bool((db === 0n)) ||
        (
          al_bool((buseM.get(b) ?? null).has(dn)) ||
          (al_equal((idom.get(b) ?? null), db) && al_equal((predCnt.get(b) ?? null), 1n))
        )
      )
    );
    if ((al_truthy(domOk) && al_truthy(nearOk))) {
      return dn;
    } else {
      return xaAirR1DomS3List(tail(es), b, idx, selfDn, ctx);
    }
  }
}

// local
function xaAirR1DomS3(v: unknown, b: bigint, idx: bigint, selfDn: unknown, ctx: unknown): unknown {
  return xaAirR1DomS3List(((al_vec_ref(ctx, 3n)).get(v) ?? null), b, idx, selfDn, ctx);
}

// local
function xaAirR1DomS3aList(es: unknown, k: bigint, b: bigint, idx: bigint, selfDn: unknown, ctx: unknown): unknown {
  if ((es === null)) {
    return null;
  } else {
    const e = head(es);
    const s1 = nth(0n, e);
    const k1 = nth(1n, e);
    const db = nth(2n, e);
    const di = nth(3n, e);
    const dk = al_wrap((k - k1));
    const domOk = (
      (!(al_equal(s1, selfDn)))
        ? (
          (db === b)
            ? al_bool((di < idx))
            : xaAirR1DomP(db, b, al_vec_ref(ctx, 4n), al_vec_ref(ctx, 6n))
        )
        : null
    );
    if ((al_truthy(domOk) &&
      (dk >= 1n) &&
      (dk <= 16n) &&
      al_truthy(xaAirR1UltDomP(s1, b, al_vec_ref(ctx, 5n), al_vec_ref(ctx, 4n), al_vec_ref(ctx, 6n))))) {
      return [sym("bin"), "l.add", [sym("var"), s1], [sym("imm"), dk]];
    } else {
      return xaAirR1DomS3aList(tail(es), k, b, idx, selfDn, ctx);
    }
  }
}

/** Non-recursive depth-3 `(l.sar opnd 3)` planner (`ctx = [def-m sw-m m8-m s3e-m idom ult-m nb ucnt buse-m pred-cnt]`). */
// local
function xaAirR1Plan0(opnd: unknown, b: bigint, idx: bigint, selfDn: unknown, ctx: unknown, allowDom: bigint): unknown {
  if (al_eq(xaAirVOpTag(opnd), sym("imm-i"))) {
    const k = xaAirVOpArg1(opnd);
    if (al_truthy(xaAirS3FixnumP(k))) {
      return [sym("imm"), (k >> 3n)];
    } else {
      return null;
    }
  } else if (al_eq(xaAirVOpTag(opnd), sym("var"))) {
    const v = xaAirVOpArg1(opnd);
    const defM = al_vec_ref(ctx, 0n);
    const swM = al_vec_ref(ctx, 1n);
    const ins = (defM.get(v) ?? null);
    const op = ((ins === null) ? "" : al_str(xaAirInstOp(ins)));
    const as = ((ins === null) ? null : xaAirInstArgs(ins));
    if ((al_equal(op, "l.shl") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))))) {
      const x = xaAirVOpArg1(nth(0n, as));
      const k = xaAirVOpArg1(nth(1n, as));
      const wx = xaAirR1OpSw(nth(0n, as), swM);
      if (((k === 3n) && (wx <= 61n))) {
        return [sym("var"), x];
      } else if (((k > 3n) && (k <= 60n) && (al_wrap((wx + k)) <= 64n))) {
        return [sym("shl"), x, al_wrap((k - 3n))];
      } else {
        return null;
      }
    } else if (((al_equal(op, "l.add") || al_equal(op, "l.sub")) &&
      (xaListLen(as) === 2n) &&
      al_equal(((al_vec_ref(ctx, 7n)).get(v) ?? null), 1n) &&
      ((al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) && al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i"))) ||
        (al_equal(op, "l.add") &&
          al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-i")) &&
          al_eq(xaAirVOpTag(nth(1n, as)), sym("var")))))) {
      const swp = al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-i"));
      const vop = (al_truthy(swp) ? nth(1n, as) : nth(0n, as));
      const iop = (al_truthy(swp) ? nth(0n, as) : nth(1n, as));
      const ik = xaAirVOpArg1(iop);
      if ((!(al_truthy(xaAirS3FixnumP(ik)) && ((ik & 7n) === 0n) && (ik >= -8388608n) && (ik <= 8388608n)))) {
        return null;
      } else {
        const bv = xaAirVOpArg1(vop);
        const k = (ik >> 3n);
        const s = xaAirR1DomS3(bv, b, idx, selfDn, ctx);
        const narrowOk = (
          al_bool((al_vec_ref(ctx, 2n)).has(bv)) &&
          al_bool((xaAirR1OpSw(vop, al_vec_ref(ctx, 1n)) <= 61n))
        );
        if (((!(s === null)) &&
          (al_truthy(narrowOk) ||
            al_truthy(xaAirR1UltDomP(s, b, al_vec_ref(ctx, 5n), al_vec_ref(ctx, 4n), al_vec_ref(ctx, 6n)))))) {
          return [sym("bin"), op, [sym("var"), s], [sym("imm"), k]];
        } else if (al_equal(op, "l.add")) {
          return xaAirR1DomS3aList(((al_vec_ref(ctx, 10n)).get(bv) ?? null), k, b, idx, selfDn, ctx);
        } else {
          return null;
        }
      }
    } else if ((allowDom === 1n)) {
      const s = xaAirR1DomS3(v, b, idx, selfDn, ctx);
      if ((s === null)) {
        return null;
      } else {
        return [sym("var"), s];
      }
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Allow 1-op bitwise `l.and`/`l.or`/`l.xor` of `(l.shl x 3)` + `(i 8*M)` unconditionally (even multi-use: same cost
 * as `l.sar` and kills `l.shl`/`l.and` once all `l.sar`s fold!); multi-op / arithmetic trees require single-use `ucnt == 1`.
 */
// local
function xaAirR1CheapBwP(op: unknown, as: unknown, ctx: unknown): unknown {
  return (
    (al_equal(op, "l.and") || al_equal(op, "l.or") || al_equal(op, "l.xor"))
      ? (
        (xaListLen(as) === 2n)
          ? (
            al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i"))
              ? (
                al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as))))
                  ? al_bool((!(xaAirR1Shl3Var(nth(0n, as), al_vec_ref(ctx, 0n), al_vec_ref(ctx, 1n)) === null)))
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
}

// local
function xaAirR1BinOkP(v: unknown, op: unknown, as: unknown, ctx: unknown): unknown {
  const u = ((al_vec_ref(ctx, 7n)).get(v) ?? null);
  return (
    (xaListLen(as) === 2n)
      ? al_or(
        xaAirR1CheapBwP(op, as, ctx),
        () => al_or(
          ((!(u === null)) ? ((u <= 4n) ? xaAirR1ShlImmAddP(op, as, ctx) : null) : null),
          () => (
            ((!(u === null)) &&
              (u <= 4n) &&
              (al_equal(op, "l.add") || al_equal(op, "l.sub")) &&
              (!(xaAirR1Shl3Var(nth(0n, as), al_vec_ref(ctx, 0n), al_vec_ref(ctx, 1n)) === null)) &&
              (!(xaAirR1Shl3Var(nth(1n, as), al_vec_ref(ctx, 0n), al_vec_ref(ctx, 1n)) === null)) &&
              (xaAirR1OpSw(nth(0n, as), al_vec_ref(ctx, 1n)) <= 62n) &&
              (xaAirR1OpSw(nth(1n, as), al_vec_ref(ctx, 1n)) <= 62n))
              ? true
              : (
                al_equal(u, 1n)
                  ? (
                    al_equal(op, "l.and")
                      ? true
                      : (
                        al_equal(op, "l.or")
                          ? true
                          : (
                            al_equal(op, "l.xor")
                              ? true
                              : (
                                (al_equal(op, "l.add") || al_equal(op, "l.sub"))
                                  ? (
                                    al_truthy(xaAirR1OpM8P(nth(0n, as), al_vec_ref(ctx, 2n)))
                                      ? (
                                        al_truthy(xaAirR1OpM8P(nth(1n, as), al_vec_ref(ctx, 2n)))
                                          ? (
                                            al_bool((xaAirR1OpSw(nth(0n, as), al_vec_ref(ctx, 1n)) <= 62n)) &&
                                            al_bool((xaAirR1OpSw(nth(1n, as), al_vec_ref(ctx, 1n)) <= 62n))
                                          )
                                          : null
                                      )
                                      : null
                                  )
                                  : null
                              )
                          )
                      )
                  )
                  : null
              )
          )
        )
      )
      : null
  );
}

// local
function xaAirR1Plan1(opnd: unknown, b: bigint, idx: bigint, selfDn: unknown, ctx: unknown, allowDom: bigint): unknown {
  const p0 = xaAirR1Plan0(opnd, b, idx, selfDn, ctx, allowDom);
  if (((!(p0 === null)) || (!(al_eq(xaAirVOpTag(opnd), sym("var")))))) {
    return p0;
  } else {
    const v = xaAirVOpArg1(opnd);
    const ins = ((al_vec_ref(ctx, 0n)).get(v) ?? null);
    if ((ins === null)) {
      return null;
    } else {
      const op = al_str(xaAirInstOp(ins));
      const as = xaAirInstArgs(ins);
      if ((!(al_truthy(xaAirR1BinOkP(v, op, as, ctx))))) {
        return null;
      } else {
        const pa = xaAirR1Plan0(nth(0n, as), b, idx, selfDn, ctx, 1n);
        if ((pa === null)) {
          return null;
        } else {
          const pb = xaAirR1Plan0(nth(1n, as), b, idx, selfDn, ctx, 1n);
          if ((pb === null)) {
            return null;
          } else {
            return [sym("bin"), op, pa, pb];
          }
        }
      }
    }
  }
}

// local
function xaAirR1Plan2(opnd: unknown, b: bigint, idx: bigint, selfDn: unknown, ctx: unknown, allowDom: bigint): unknown {
  const p0 = xaAirR1Plan1(opnd, b, idx, selfDn, ctx, allowDom);
  if (((!(p0 === null)) || (!(al_eq(xaAirVOpTag(opnd), sym("var")))))) {
    return p0;
  } else {
    const v = xaAirVOpArg1(opnd);
    const ins = ((al_vec_ref(ctx, 0n)).get(v) ?? null);
    if ((ins === null)) {
      return null;
    } else {
      const op = al_str(xaAirInstOp(ins));
      const as = xaAirInstArgs(ins);
      if ((!(al_truthy(xaAirR1BinOkP(v, op, as, ctx))))) {
        return null;
      } else {
        const pa = xaAirR1Plan1(nth(0n, as), b, idx, selfDn, ctx, 1n);
        if ((pa === null)) {
          return null;
        } else {
          const pb = xaAirR1Plan1(nth(1n, as), b, idx, selfDn, ctx, 1n);
          if ((pb === null)) {
            return null;
          } else {
            return [sym("bin"), op, pa, pb];
          }
        }
      }
    }
  }
}

// local
function xaAirR1Plan3(opnd: unknown, b: bigint, idx: bigint, selfDn: unknown, ctx: unknown): unknown {
  const p0 = xaAirR1Plan2(opnd, b, idx, selfDn, ctx, 0n);
  if (((!(p0 === null)) || (!(al_eq(xaAirVOpTag(opnd), sym("var")))))) {
    return p0;
  } else {
    const v = xaAirVOpArg1(opnd);
    const ins = ((al_vec_ref(ctx, 0n)).get(v) ?? null);
    if ((ins === null)) {
      return null;
    } else {
      const op = al_str(xaAirInstOp(ins));
      const as = xaAirInstArgs(ins);
      if ((!(al_truthy(xaAirR1BinOkP(v, op, as, ctx))))) {
        return null;
      } else {
        const pa = xaAirR1Plan2(nth(0n, as), b, idx, selfDn, ctx, 1n);
        if ((pa === null)) {
          return null;
        } else {
          const pb = xaAirR1Plan2(nth(1n, as), b, idx, selfDn, ctx, 1n);
          if ((pb === null)) {
            return null;
          } else {
            return [sym("bin"), op, pa, pb];
          }
        }
      }
    }
  }
}

/** Non-recursive depth-3 plan emitter. */
// local
function xaAirR1Emit0(p: unknown, pfx: unknown, vt: unknown, taken: unknown, acc: unknown): unknown {
  if (al_eq(head(p), sym("var"))) {
    return [[sym("var"), nth(1n, p)], acc, taken];
  } else if (al_eq(head(p), sym("imm"))) {
    return [[sym("imm-i"), nth(1n, p)], acc, taken];
  } else if (al_eq(head(p), sym("shl"))) {
    const t0 = xaAirOptLoopFreshBlk(pfx, "_s", 0n, vt, taken);
    const i0 = xaAirMkInst(
      [[t0, "i64"]],
      "l.shl",
      [[sym("var"), nth(1n, p)], [sym("imm-i"), nth(2n, p)]],
      null,
      null,
      null
    );
    return [[sym("var"), t0], cons(i0, acc), mapPut(taken, t0, true)];
  } else {
    return null;
  }
}

// local
function xaAirR1Emit1(p: unknown, pfx: unknown, vt: unknown, taken: unknown, acc: unknown): unknown {
  if ((!(al_eq(head(p), sym("bin"))))) {
    return xaAirR1Emit0(p, pfx, vt, taken, acc);
  } else {
    const ea = xaAirR1Emit0(nth(2n, p), (pfx + "a"), vt, taken, acc);
    const eb = xaAirR1Emit0(nth(3n, p), (pfx + "b"), vt, nth(2n, ea), nth(1n, ea));
    const t0 = xaAirOptLoopFreshBlk(pfx, "_r", 0n, vt, nth(2n, eb));
    const i0 = xaAirMkInst([[t0, "i64"]], nth(1n, p), [nth(0n, ea), nth(0n, eb)], null, null, null);
    return [[sym("var"), t0], cons(i0, nth(1n, eb)), mapPut(nth(2n, eb), t0, true)];
  }
}

// local
function xaAirR1Emit2(p: unknown, pfx: unknown, vt: unknown, taken: unknown, acc: unknown): unknown {
  if ((!(al_eq(head(p), sym("bin"))))) {
    return xaAirR1Emit0(p, pfx, vt, taken, acc);
  } else {
    const ea = xaAirR1Emit1(nth(2n, p), (pfx + "a"), vt, taken, acc);
    const eb = xaAirR1Emit1(nth(3n, p), (pfx + "b"), vt, nth(2n, ea), nth(1n, ea));
    const t0 = xaAirOptLoopFreshBlk(pfx, "_r", 0n, vt, nth(2n, eb));
    const i0 = xaAirMkInst([[t0, "i64"]], nth(1n, p), [nth(0n, ea), nth(0n, eb)], null, null, null);
    return [[sym("var"), t0], cons(i0, nth(1n, eb)), mapPut(nth(2n, eb), t0, true)];
  }
}

// local
function xaAirR1Emit3(p: unknown, pfx: unknown, vt: unknown, taken: unknown, acc: unknown): unknown {
  if ((!(al_eq(head(p), sym("bin"))))) {
    return xaAirR1Emit0(p, pfx, vt, taken, acc);
  } else {
    const ea = xaAirR1Emit2(nth(2n, p), (pfx + "a"), vt, taken, acc);
    const eb = xaAirR1Emit2(nth(3n, p), (pfx + "b"), vt, nth(2n, ea), nth(1n, ea));
    const t0 = xaAirOptLoopFreshBlk(pfx, "_r", 0n, vt, nth(2n, eb));
    const i0 = xaAirMkInst([[t0, "i64"]], nth(1n, p), [nth(0n, ea), nth(0n, eb)], null, null, null);
    return [[sym("var"), t0], cons(i0, nth(1n, eb)), mapPut(nth(2n, eb), t0, true)];
  }
}

/** Emit top-level plan (up to 4 binary levels matching `plan3` wrapping `plan0`'s 1-level `bin`) into `ds`. */
// local
function xaAirR1EmitTop(p: unknown, ds: unknown, ins: unknown, pfx: unknown, vt: unknown, taken: unknown, acc: unknown): unknown {
  if (al_eq(head(p), sym("var"))) {
    return [
      cons(
        xaAirMkInst(
          ds,
          "l.add",
          [[sym("var"), nth(1n, p)], [sym("imm-i"), 0n]],
          xaAirInstFacts(ins),
          xaAirInstSrc(ins),
          xaAirInstAttrs(ins)
        ),
        acc
      ),
      taken
    ];
  } else if (al_eq(head(p), sym("imm"))) {
    return [
      cons(
        xaAirMkInst(
          ds,
          "l.add",
          [[sym("imm-i"), nth(1n, p)], [sym("imm-i"), 0n]],
          xaAirInstFacts(ins),
          xaAirInstSrc(ins),
          xaAirInstAttrs(ins)
        ),
        acc
      ),
      taken
    ];
  } else if (al_eq(head(p), sym("shl"))) {
    return [
      cons(
        xaAirMkInst(
          ds,
          "l.shl",
          [[sym("var"), nth(1n, p)], [sym("imm-i"), nth(2n, p)]],
          xaAirInstFacts(ins),
          xaAirInstSrc(ins),
          xaAirInstAttrs(ins)
        ),
        acc
      ),
      taken
    ];
  } else if (al_eq(head(p), sym("bin"))) {
    const ea = xaAirR1Emit3(nth(2n, p), (pfx + "a"), vt, taken, acc);
    const eb = xaAirR1Emit3(nth(3n, p), (pfx + "b"), vt, nth(2n, ea), nth(1n, ea));
    const i0 = xaAirMkInst(
      ds,
      nth(1n, p),
      [nth(0n, ea), nth(0n, eb)],
      xaAirInstFacts(ins),
      xaAirInstSrc(ins),
      xaAirInstAttrs(ins)
    );
    return [cons(i0, nth(1n, eb)), nth(2n, eb)];
  } else {
    return null;
  }
}

/** Match `v = (l.shl x (i 3))` where `sw(x) <= 61`, returning `x` else nil. */
export function xaAirR1Shl3Var(opnd: unknown, defM: unknown, swM: unknown): unknown {
  if ((!(al_eq(xaAirVOpTag(opnd), sym("var"))))) {
    return null;
  } else {
    const ins = (defM.get(xaAirVOpArg1(opnd)) ?? null);
    if ((ins === null)) {
      return null;
    } else {
      const as = xaAirInstArgs(ins);
      if ((al_equal(al_str(xaAirInstOp(ins)), "l.shl") &&
        (xaListLen(as) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
        al_equal(xaAirVOpArg1(nth(1n, as)), 3n) &&
        (xaAirR1OpSw(nth(0n, as), swM) <= 61n))) {
        return xaAirVOpArg1(nth(0n, as));
      } else {
        return null;
      }
    }
  }
}

/** Try folding constant positive index offset `(l.add x (i K))` into `l.loadx`/`l.storex` `disp` (`0 <= disp+S*K <= 255`). */
// local
function xaAirR1TryMemdisp(ins: unknown, op: unknown, as: unknown, b: bigint, ctx: unknown): unknown {
  const isLd = al_equal(op, "l.loadx");
  const isSt = al_equal(op, "l.storex");
  const na = xaListLen(as);
  if ((!((al_truthy(isLd) && (na === 5n)) || (al_truthy(isSt) && (na === 6n))))) {
    return null;
  } else {
    const idx = nth(2n, as);
    const sc = nth(3n, as);
    const dp = nth(4n, as);
    if ((!(al_eq(xaAirVOpTag(idx), sym("var")) &&
      al_eq(xaAirVOpTag(sc), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(sc))) &&
      al_eq(xaAirVOpTag(dp), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(dp)))))) {
      return null;
    } else {
      const s = xaAirVOpArg1(sc);
      const d0 = xaAirVOpArg1(dp);
      const dins = ((al_vec_ref(ctx, 0n)).get(xaAirVOpArg1(idx)) ?? null);
      const dop = ((dins === null) ? "" : al_str(xaAirInstOp(dins)));
      if (((dins === null) ||
        (!(al_equal(dop, "l.add") || al_equal(dop, "l.sub"))) ||
        (!((s === 1n) || (s === 2n) || (s === 4n) || (s === 8n))) ||
        (d0 < 0n))) {
        return null;
      } else {
        const das = xaAirInstArgs(dins);
        if ((!((xaListLen(das) === 2n) &&
          ((al_eq(xaAirVOpTag(nth(0n, das)), sym("var")) &&
              al_eq(xaAirVOpTag(nth(1n, das)), sym("imm-i")) &&
              al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, das))))) ||
            (al_equal(dop, "l.add") &&
              al_eq(xaAirVOpTag(nth(0n, das)), sym("imm-i")) &&
              al_eq(xaAirVOpTag(nth(1n, das)), sym("var")) &&
              al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(0n, das))))))))) {
          return null;
        } else {
          const swp = al_eq(xaAirVOpTag(nth(0n, das)), sym("imm-i"));
          const x = xaAirVOpArg1((al_truthy(swp) ? nth(1n, das) : nth(0n, das)));
          const kraw = xaAirVOpArg1((al_truthy(swp) ? nth(0n, das) : nth(1n, das)));
          const k = (al_equal(dop, "l.sub") ? al_wrap((0n - kraw)) : kraw);
          const d1 = al_wrap((d0 + al_wrap((s * k))));
          if (((k >= -64n) &&
            (k <= 128n) &&
            (!(k === 0n)) &&
            (d1 >= 0n) &&
            (d1 <= 255n) &&
            ((xaAirR1OpSw([sym("var"), x], al_vec_ref(ctx, 1n)) <= 61n) ||
              al_truthy(xaAirR1UltDomP(x, b, al_vec_ref(ctx, 5n), al_vec_ref(ctx, 4n), al_vec_ref(ctx, 6n)))))) {
            return xaAirMkInst(
              xaAirInstDsts(ins),
              op,
              (
                al_truthy(isLd)
                  ? [nth(0n, as), nth(1n, as), [sym("var"), x], sc, [sym("imm-i"), d1]]
                  : [nth(0n, as), nth(1n, as), [sym("var"), x], sc, [sym("imm-i"), d1], nth(5n, as)]
              ),
              xaAirInstFacts(ins),
              xaAirInstSrc(ins),
              xaAirInstAttrs(ins)
            );
          } else {
            return null;
          }
        }
      }
    }
  }
}

/**
 * Match `(l.shl x (i 3))` for ANY `i64` var `x` (mod-2^64 factor-of-8 extraction; no width guard needed when
 * the outer `(l.shl ... 3)` + `(l.sar ... 3)` preserves exact 61-bit signed wrap).
 */
// local
function xaAirR1RawShl3(opnd: unknown, defM: unknown): unknown {
  if ((!(al_eq(xaAirVOpTag(opnd), sym("var"))))) {
    return null;
  } else {
    const ins = (defM.get(xaAirVOpArg1(opnd)) ?? null);
    if (((ins === null) || (!(al_equal(al_str(xaAirInstOp(ins)), "l.shl"))))) {
      return null;
    } else {
      const as = xaAirInstArgs(ins);
      if (((xaListLen(as) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
        al_equal(xaAirVOpArg1(nth(1n, as)), 3n))) {
        return nth(0n, as);
      } else {
        return null;
      }
    }
  }
}

/** Match single-use `(l.mul p (l.shl b 3))` or `(l.mul (l.shl b 3) p)` -> `(cons p b)`, else nil. */
// local
function xaAirR1MulShl3(opnd: unknown, defM: unknown, ucnt: unknown): unknown {
  if ((!(al_eq(xaAirVOpTag(opnd), sym("var"))))) {
    return null;
  } else {
    const v = xaAirVOpArg1(opnd);
    const ins = (al_equal((ucnt.get(v) ?? null), 1n) ? (defM.get(v) ?? null) : null);
    if (((ins === null) || (!(al_equal(al_str(xaAirInstOp(ins)), "l.mul"))))) {
      return null;
    } else {
      const as = xaAirInstArgs(ins);
      if ((!(xaListLen(as) === 2n))) {
        return null;
      } else {
        const s1 = xaAirR1RawShl3(nth(1n, as), defM);
        const s0 = xaAirR1RawShl3(nth(0n, as), defM);
        if ((!(s1 === null))) {
          return cons(nth(0n, as), s1);
        } else if ((!(s0 === null))) {
          return cons(nth(1n, as), s0);
        } else {
          return null;
        }
      }
    }
  }
}

/** True when every reference to `v` in `blocks` is `(l.sar (var v) (i 3))` (so rewriting every `(l.sar v 3)` kills `v`). */
// local
function xaAirR1OpUsesVP(ops: unknown, v: unknown): boolean {
  if ((ops === null)) {
    return null;
  } else {
    const o = head(ops);
    const tg = xaAirVOpTag(o);
    if ((al_eq(tg, sym("var")) && al_equal(xaAirVOpArg1(o), v))) {
      return true;
    } else if (al_eq(tg, sym("blk-ref"))) {
      return xaAirR1OpUsesVP(xaAppendFast(xaAirVOpArg2(o), tail(ops)), v);
    } else if (al_eq(tg, sym("sw-arm"))) {
      return xaAirR1OpUsesVP(cons(xaAirVOpArg2(o), tail(ops)), v);
    } else {
      return xaAirR1OpUsesVP(tail(ops), v);
    }
  }
}

// local
function xaAirR1AllSar3Iv(iv: readonly unknown[], i: bigint, n: bigint, v: unknown): boolean {
  if ((i >= n)) {
    return true;
  } else {
    const ins = al_vec_ref(iv, i);
    const as = xaAirInstArgs(ins);
    if ((!(al_truthy(xaAirR1OpUsesVP(as, v))))) {
      return xaAirR1AllSar3Iv(iv, al_wrap((i + 1n)), n, v);
    } else if ((al_equal(al_str(xaAirInstOp(ins)), "l.sar") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, as)), v) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), 3n))) {
      return xaAirR1AllSar3Iv(iv, al_wrap((i + 1n)), n, v);
    } else {
      return null;
    }
  }
}

// local
function xaAirR1AllSar3Blks(blocks: readonly unknown[], b: bigint, nb: bigint, v: unknown, buseM: unknown): boolean {
  if ((b >= nb)) {
    return true;
  } else {
    const bm = (buseM.get(b) ?? null);
    if (((bm === null) || (!bm.has(v)))) {
      return xaAirR1AllSar3Blks(blocks, al_wrap((b + 1n)), nb, v, buseM);
    } else {
      const blk = al_vec_ref(blocks, b);
      const iv = xaAirBlkInsts(blk);
      const tm = xaAirBlkTerm(blk);
      if ((al_truthy(xaAirR1AllSar3Iv(iv, 0n, al_len(iv), v)) &&
        ((tm === null) || (!(al_truthy(xaAirR1OpUsesVP(xaAirTermArgs(tm), v))))))) {
        return xaAirR1AllSar3Blks(blocks, al_wrap((b + 1n)), nb, v, buseM);
      } else {
        return null;
      }
    }
  }
}

/**
 * Factor `(l.add/l.sub (l.mul p (l.shl b 3)) (l.shl c 3))` IN PLACE into `(l.shl (l.add/l.sub (l.mul p b) c) 3)`
 * whenever every use of the destination is `(l.sar v 3)`. Unconditionally bit-exact mod 2^64, keeps `b`/`c` live
 * ranges local (zero added register pressure across blocks!), and eliminates both inner `l.shl 3`s.
 */
// local
function xaAirR1TryFmaShl3(op: unknown, as: unknown, ds: unknown, ins: unknown, pfx: unknown, blocks: readonly unknown[], ctx: unknown, vt: unknown, taken: unknown, acc: unknown): unknown {
  if ((!((al_equal(op, "l.add") || al_equal(op, "l.sub")) &&
    (xaListLen(as) === 2n) &&
    pairp(ds) &&
    (tail(ds) === null) &&
    (xaAirInstFacts(ins) === null)))) {
    return null;
  } else {
    const defM = al_vec_ref(ctx, 0n);
    const ucnt = al_vec_ref(ctx, 7n);
    const v = xaAirVDstName(head(ds));
    const m0 = xaAirR1MulShl3(nth(0n, as), defM, ucnt);
    const c1 = ((!(m0 === null)) ? xaAirR1RawShl3(nth(1n, as), defM) : null);
    const m1 = (((c1 === null) && al_equal(op, "l.add")) ? xaAirR1MulShl3(nth(1n, as), defM, ucnt) : null);
    const c0 = ((!(m1 === null)) ? xaAirR1RawShl3(nth(0n, as), defM) : null);
    const m = ((!(c1 === null)) ? m0 : m1);
    const c = ((!(c1 === null)) ? c1 : c0);
    if (((c === null) ||
      (!(al_truthy(xaAirR1AllSar3Blks(blocks, 0n, al_vec_ref(ctx, 6n), v, al_vec_ref(ctx, 8n))))))) {
      return null;
    } else {
      const tm = xaAirOptLoopFreshBlk(pfx, "_fm", 0n, vt, taken);
      const t1 = mapPut(taken, tm, true);
      const ta = xaAirOptLoopFreshBlk(pfx, "_fa", 0n, vt, t1);
      const t2 = mapPut(t1, ta, true);
      const im = xaAirMkInst([[tm, "i64"]], "l.mul", [head(m), tail(m)], null, null, null);
      const ia = xaAirMkInst([[ta, "i64"]], op, [[sym("var"), tm], c], null, null, null);
      const is = xaAirMkInst(
        ds,
        "l.shl",
        [[sym("var"), ta], [sym("imm-i"), 3n]],
        xaAirInstFacts(ins),
        xaAirInstSrc(ins),
        xaAirInstAttrs(ins)
      );
      return [cons(is, cons(ia, cons(im, acc))), t2];
    }
  }
}

/** Rewrite instructions of one block for R1-A (`sar3`, `fma-shl3`, `cmp-shl3`, `loadx/storex` disp fold). */
// local
function xaAirR1RwInsts(insts: readonly unknown[], i: bigint, n: bigint, b: bigint, blocks: readonly unknown[], ctx: unknown, vt: unknown, taken: unknown, subM: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return [xaAirListToVec(reverse(acc)), taken, subM, chg];
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const ds = xaAirInstDsts(ins);
    const as = xaAirInstArgs(ins);
    const md = xaAirR1TryMemdisp(ins, op, as, b, ctx);
    if ((!(md === null))) {
      return xaAirR1RwInsts(insts, al_wrap((i + 1n)), n, b, blocks, ctx, vt, taken, subM, cons(md, acc), true);
    } else if (((al_equal(op, "l.add") || al_equal(op, "l.sub")) &&
      pairp(ds) &&
      (tail(ds) === null) &&
      (xaListLen(as) === 2n))) {
      const fma = xaAirR1TryFmaShl3(op, as, ds, ins, ("_r1f_" + numberToString(b) + "_" + numberToString(i)), blocks, ctx, vt, taken, acc);
      if ((fma === null)) {
        return xaAirR1RwInsts(insts, al_wrap((i + 1n)), n, b, blocks, ctx, vt, taken, subM, cons(ins, acc), chg);
      } else {
        return xaAirR1RwInsts(insts, al_wrap((i + 1n)), n, b, blocks, ctx, vt, nth(1n, fma), subM, nth(0n, fma), true);
      }
    } else if ((al_equal(op, "l.sar") &&
      pairp(ds) &&
      (tail(ds) === null) &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), 3n))) {
      const plan = xaAirR1Plan3(nth(0n, as), b, i, xaAirVDstName(head(ds)), ctx);
      if ((plan === null)) {
        return xaAirR1RwInsts(insts, al_wrap((i + 1n)), n, b, blocks, ctx, vt, taken, subM, cons(ins, acc), chg);
      } else {
        const em = xaAirR1EmitTop(plan, ds, ins, ("_r1s_" + numberToString(b) + "_" + numberToString(i)), vt, taken, acc);
        const sm1 = (
          al_eq(head(plan), sym("var"))
            ? mapPut(subM, xaAirVDstName(head(ds)), [sym("var"), nth(1n, plan)])
            : subM
        );
        return xaAirR1RwInsts(insts, al_wrap((i + 1n)), n, b, blocks, ctx, vt, nth(1n, em), sm1, nth(0n, em), true);
      }
    } else if ((al_truthy(xaAirS3CmpOpP(op)) && pairp(ds) && (tail(ds) === null) && (xaListLen(as) === 2n))) {
      const a0 = nth(0n, as);
      const a1 = nth(1n, as);
      const defM = al_vec_ref(ctx, 0n);
      const swM = al_vec_ref(ctx, 1n);
      const m8M = al_vec_ref(ctx, 2n);
      const s0 = xaAirR1Shl3Var(a0, defM, swM);
      const s1 = xaAirR1Shl3Var(a1, defM, swM);
      const d1 = (
        ((!(s0 === null)) &&
          (s1 === null) &&
          al_eq(xaAirVOpTag(a1), sym("var")) &&
          m8M.has(xaAirVOpArg1(a1)))
          ? xaAirR1DomS3(xaAirVOpArg1(a1), b, i, "", ctx)
          : null
      );
      const d0 = (
        ((!(s1 === null)) &&
          (s0 === null) &&
          al_eq(xaAirVOpTag(a0), sym("var")) &&
          m8M.has(xaAirVOpArg1(a0)))
          ? xaAirR1DomS3(xaAirVOpArg1(a0), b, i, "", ctx)
          : null
      );
      const nins = (((!(s0 === null)) && (!(s1 === null))) ? xaAirMkInst(
        ds,
        op,
        [[sym("var"), s0], [sym("var"), s1]],
        xaAirInstFacts(ins),
        xaAirInstSrc(ins),
        null
      ) : ((!(d1 === null)) ? xaAirMkInst(
        ds,
        op,
        [[sym("var"), s0], [sym("var"), d1]],
        xaAirInstFacts(ins),
        xaAirInstSrc(ins),
        null
      ) : ((!(d0 === null)) ? xaAirMkInst(
        ds,
        op,
        [[sym("var"), d0], [sym("var"), s1]],
        xaAirInstFacts(ins),
        xaAirInstSrc(ins),
        null
      ) : (((!(s0 === null)) &&
        al_eq(xaAirVOpTag(a1), sym("imm-i")) &&
        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(a1))) &&
        ((xaAirVOpArg1(a1) & 7n) === 0n)) ? xaAirMkInst(
        ds,
        op,
        [[sym("var"), s0], [sym("imm-i"), (xaAirVOpArg1(a1) >> 3n)]],
        xaAirInstFacts(ins),
        xaAirInstSrc(ins),
        null
      ) : (((!(s1 === null)) &&
        al_eq(xaAirVOpTag(a0), sym("imm-i")) &&
        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(a0))) &&
        ((xaAirVOpArg1(a0) & 7n) === 0n)) ? xaAirMkInst(
        ds,
        op,
        [[sym("imm-i"), (xaAirVOpArg1(a0) >> 3n)], [sym("var"), s1]],
        xaAirInstFacts(ins),
        xaAirInstSrc(ins),
        null
      ) : null)))));
      if ((nins === null)) {
        return xaAirR1RwInsts(insts, al_wrap((i + 1n)), n, b, blocks, ctx, vt, taken, subM, cons(ins, acc), chg);
      } else {
        return xaAirR1RwInsts(insts, al_wrap((i + 1n)), n, b, blocks, ctx, vt, taken, subM, cons(nins, acc), true);
      }
    } else {
      return xaAirR1RwInsts(insts, al_wrap((i + 1n)), n, b, blocks, ctx, vt, taken, subM, cons(ins, acc), chg);
    }
  }
}

// local
function xaAirR1RwBlks(blocks: readonly unknown[], b: bigint, nb: bigint, ctx: unknown, vt: unknown, taken: unknown, subM: unknown, acc: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return [xaAirListToVec(reverse(acc)), subM, chg];
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const r = xaAirR1RwInsts(insts, 0n, al_len(insts), b, blocks, ctx, vt, taken, subM, null, null);
    const nblk = (
      al_truthy(nth(3n, r))
        ? xaAirMkBlk(
          b,
          xaAirBlkName(blk),
          xaAirBlkParams(blk),
          nth(0n, r),
          xaAirBlkTerm(blk),
          xaAirBlkAttrs(blk)
        )
        : blk
    );
    return xaAirR1RwBlks(blocks, al_wrap((b + 1n)), nb, ctx, vt, nth(1n, r), nth(2n, r), cons(nblk, acc), (al_truthy(chg) ? chg : nth(3n, r)));
  }
}

/** Public entry R1-A: Signed-width-aware depth-3 sar3/shl3/cmp/loadx-disp optimizer (2 rounds to expose disp folds). */
// local
function xaAirOptR1Sar3Once(fn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  const blkidx = xaAirFnBlkidx(fn);
  const vt = xaAirFnValtbl(fn);
  const pri = ((nb <= 1n) ? [new Map(), [0n], mapPut(new Map(), 0n, 0n)] : xaAirOptBlksPri(blocks, blkidx));
  const idom = nth(2n, pri);
  const sc = xaAirR1ScanBlks(blocks, 0n, nb, new Map(), new Map(), new Map(), new Map());
  const inM = xaAirR1CollectIn(blocks, 0n, nb, blkidx, new Map());
  const p1 = xaAirR1PropBlks(blocks, 0n, nb, new Map(), new Map(), vt);
  const sw1b = xaAirR1PropBparams(blocks, 0n, nb, inM, head(p1));
  const p2 = xaAirR1PropBlks(blocks, 0n, nb, sw1b, tail(p1), vt);
  const sw2b = xaAirR1PropBparams(blocks, 0n, nb, inM, head(p2));
  const lenM = xaAirBpObjlenDefBlk(blocks, 0n, nb, vt, new Map());
  const predCnt = xaAirOptLDpPredCounts(blocks, 0n, nb, blkidx, new Map());
  const ultM = xaAirR1CollectUlt(blocks, 0n, nb, blkidx, predCnt, lenM, new Map());
  const ur = xaAirR1UcntBlks(blocks, 0n, nb, new Map(), new Map());
  const ctx = [nth(0n, sc), sw2b, tail(p2), nth(2n, sc), idom, ultM, nb, head(ur), tail(ur), predCnt, nth(3n, sc)];
  const res = xaAirR1RwBlks(blocks, 0n, nb, ctx, vt, new Map(), new Map(), null, null);
  if ((!(al_truthy(nth(2n, res))))) {
    return fn;
  } else {
    const blks1 = nth(0n, res);
    const sm = nth(1n, res);
    const blks2 = ((al_len(sm) === 0n) ? blks1 : xaAirOptApplySubstBlks(blks1, 0n, nb, sm, null));
    return xaAirOptLCfgDce(xaAirOptRebuildFn(fn, blks2));
  }
}

/**
 * Factor `(l.sar (l.add/l.sub v (i 8*K)) 3)` when `sw(v) <= 61` and `m8(v)` and `v` has `>= 2` such shifted uses
 * and no dominating `(l.sar v 3)` yet: insert ONE `(= _r2s_v (l.sar v 3))` right after `v`'s definition so R1-A
 * immediately collapses every `lea + sar` into constant `l.loadx`/`l.storex` displacements!
 */
// local
function xaAirR2S3fInBlkP(es: unknown, db: unknown): unknown {
  if (((es === null) || (db === null))) {
    return null;
  } else if ((nth(1n, head(es)) === db)) {
    return true;
  } else {
    return xaAirR2S3fInBlkP(tail(es), db);
  }
}

// local
function xaAirR2S3fCount(blocks: readonly unknown[], b: bigint, nb: bigint, defM: unknown, swM: unknown, m8M: unknown, s3eM: unknown, defbM: unknown, postP: unknown, cntM: unknown): unknown {
  if ((b >= nb)) {
    return cntM;
  } else {
    return xaAirR2S3fCount(blocks, al_wrap((b + 1n)), nb, defM, swM, m8M, s3eM, defbM, postP, xaAirR2S3fCinsts(xaAirBlkInsts(al_vec_ref(blocks, b)), 0n, al_len(xaAirBlkInsts(al_vec_ref(blocks, b))), defM, swM, m8M, s3eM, defbM, postP, cntM));
  }
}

// local
function xaAirR2S3fCmpVar(op: unknown, as: unknown, defM: unknown, swM: unknown, m8M: unknown): unknown {
  if ((!(al_truthy(xaAirS3CmpOpP(op)) && (xaListLen(as) === 2n)))) {
    return null;
  } else {
    const a0 = nth(0n, as);
    const a1 = nth(1n, as);
    if (((!(xaAirR1Shl3Var(a0, defM, swM) === null)) &&
      al_eq(xaAirVOpTag(a1), sym("var")) &&
      m8M.has(xaAirVOpArg1(a1)) &&
      al_truthy((() => {
        const di = (defM.get(xaAirVOpArg1(a1)) ?? null);
        return (al_bool((!(di === null))) && al_equal(al_str(xaAirInstOp(di)), "l.val.bits"));
      })()))) {
      return xaAirVOpArg1(a1);
    } else if (((!(xaAirR1Shl3Var(a1, defM, swM) === null)) &&
      al_eq(xaAirVOpTag(a0), sym("var")) &&
      m8M.has(xaAirVOpArg1(a0)) &&
      al_truthy((() => {
        const di = (defM.get(xaAirVOpArg1(a0)) ?? null);
        return (al_bool((!(di === null))) && al_equal(al_str(xaAirInstOp(di)), "l.val.bits"));
      })()))) {
      return xaAirVOpArg1(a0);
    } else {
      return null;
    }
  }
}

// local
function xaAirR2S3fCinsts(insts: readonly unknown[], i: bigint, n: bigint, defM: unknown, swM: unknown, m8M: unknown, s3eM: unknown, defbM: unknown, postP: unknown, cntM: unknown): unknown {
  if ((i >= n)) {
    return cntM;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const ok = (
      al_equal(op, "l.sar") &&
      (
        al_bool((xaListLen(as) === 2n)) &&
        (
          al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
          (al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) && al_equal(xaAirVOpArg1(nth(1n, as)), 3n))
        )
      )
    );
    const di = (al_truthy(ok) ? (defM.get(xaAirVOpArg1(nth(0n, as))) ?? null) : null);
    const dop = ((di === null) ? "" : al_str(xaAirInstOp(di)));
    const das = ((di === null) ? null : xaAirInstArgs(di));
    const bv = (((al_equal(dop, "l.add") || al_equal(dop, "l.sub")) &&
      (xaListLen(das) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, das)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, das)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, das)))) &&
      ((xaAirVOpArg1(nth(1n, das)) & 7n) === 0n)) ? xaAirVOpArg1(nth(0n, das)) : ((al_equal(dop, "l.add") &&
      (xaListLen(das) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, das)), sym("imm-i")) &&
      al_eq(xaAirVOpTag(nth(1n, das)), sym("var")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(0n, das)))) &&
      ((xaAirVOpArg1(nth(0n, das)) & 7n) === 0n)) ? xaAirVOpArg1(nth(1n, das)) : null));
    const bv2 = (
      ((bv === null) && (al_equal(dop, "l.add") || al_equal(dop, "l.sub")) && (xaListLen(das) === 2n))
        ? ((al_eq(xaAirVOpTag(nth(0n, das)), sym("var")) &&
          (!(xaAirR1Shl3Var(nth(1n, das), defM, swM) === null)) &&
          al_truthy((() => {
            const bi = (defM.get(xaAirVOpArg1(nth(0n, das))) ?? null);
            return (al_bool((!(bi === null))) && al_equal(al_str(xaAirInstOp(bi)), "l.val.bits"));
          })())) ? xaAirVOpArg1(nth(0n, das)) : ((al_equal(dop, "l.add") &&
          al_eq(xaAirVOpTag(nth(1n, das)), sym("var")) &&
          (!(xaAirR1Shl3Var(nth(0n, das), defM, swM) === null)) &&
          al_truthy((() => {
            const bi = (defM.get(xaAirVOpArg1(nth(1n, das))) ?? null);
            return (al_bool((!(bi === null))) && al_equal(al_str(xaAirInstOp(bi)), "l.val.bits"));
          })())) ? xaAirVOpArg1(nth(1n, das)) : null))
        : null
    );
    const cv = (((bv === null) && (bv2 === null)) ? xaAirR2S3fCmpVar(op, as, defM, swM, m8M) : null);
    const tv = ((!(bv === null)) ? bv : ((!(bv2 === null)) ? bv2 : cv));
    const dp = ((tv === null) ? null : (defbM.get(tv) ?? null));
    const noS3 = (
      al_truthy(postP)
        ? (pairp(dp) && al_bool((!(al_truthy(xaAirR2S3fInBlkP((s3eM.get(tv) ?? null), head(dp)))))))
        : al_bool(((s3eM.get(tv) ?? null) === null))
    );
    const good = (
      (!(tv === null))
        ? (
          al_truthy(noS3)
            ? (
              al_bool(m8M.has(tv)) &&
              (al_bool((!(cv === null))) || al_bool((xaAirR1OpSw([sym("var"), tv], swM) <= 61n)))
            )
            : null
        )
        : null
    );
    const w = ((bv === null) ? 2n : 1n);
    const c1 = (
      al_truthy(good)
        ? (() => {
          const old = (cntM.get(tv) ?? null);
          return mapPut(cntM, tv, ((old === null) ? w : al_wrap((old + w))));
        })()
        : cntM
    );
    return xaAirR2S3fCinsts(insts, al_wrap((i + 1n)), n, defM, swM, m8M, s3eM, defbM, postP, c1);
  }
}

// local
function xaAirR2S3fInsBlk(insts: readonly unknown[], i: bigint, n: bigint, wantM: unknown, vt: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return cons((al_truthy(chg) ? xaAirListToVec(reverse(acc)) : insts), chg);
  } else {
    const ins = al_vec_ref(insts, i);
    const ds = xaAirInstDsts(ins);
    const dn = ((pairp(ds) && (tail(ds) === null)) ? xaAirVDstName(head(ds)) : null);
    const hit = (al_bool((!(dn === null))) && al_bool(wantM.has(dn)));
    if ((!al_truthy(hit))) {
      return xaAirR2S3fInsBlk(insts, al_wrap((i + 1n)), n, wantM, vt, cons(ins, acc), chg);
    } else {
      const snm = (wantM.get(dn) ?? null);
      const sins = xaAirMkInst([[snm, "i64"]], "l.sar", [[sym("var"), dn], [sym("imm-i"), 3n]], null, null, null);
      return xaAirR2S3fInsBlk(insts, al_wrap((i + 1n)), n, wantM, vt, cons(sins, cons(ins, acc)), true);
    }
  }
}

// local
function xaAirR2S3fBlks(blocks: readonly unknown[], b: bigint, nb: bigint, wantM: unknown, vt: unknown, acc: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return cons(xaAirListToVec(reverse(acc)), chg);
  } else {
    const blk = al_vec_ref(blocks, b);
    const r = xaAirR2S3fInsBlk(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)), wantM, vt, null, null);
    const nbk = (
      al_truthy(tail(r))
        ? xaAirMkBlk(
          b,
          xaAirBlkName(blk),
          xaAirBlkParams(blk),
          head(r),
          xaAirBlkTerm(blk),
          xaAirBlkAttrs(blk)
        )
        : blk
    );
    return xaAirR2S3fBlks(blocks, al_wrap((b + 1n)), nb, wantM, vt, cons(nbk, acc), (al_truthy(chg) ? chg : tail(r)));
  }
}

// local
function xaAirR2S3fWant(ks: unknown, cntM: unknown, vt: unknown, taken: unknown, m: unknown): unknown {
  if ((ks === null)) {
    return m;
  } else {
    const k = head(ks);
    if (((cntM.get(k) ?? null) >= 2n)) {
      const snm = xaAirOptLoopFreshBlk(("_r2s_" + k), "", 0n, vt, taken);
      return xaAirR2S3fWant(tail(ks), cntM, vt, mapPut(taken, snm, true), mapPut(m, k, snm));
    } else {
      return xaAirR2S3fWant(tail(ks), cntM, vt, taken, m);
    }
  }
}

// local
function xaAirR2S3FactorFn(fn: unknown, postP: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  const vt = xaAirFnValtbl(fn);
  const sc = xaAirR1ScanBlks(blocks, 0n, nb, new Map(), new Map(), new Map(), new Map());
  const p1 = xaAirR1PropBlks(blocks, 0n, nb, new Map(), new Map(), vt);
  const cntM = xaAirR2S3fCount(blocks, 0n, nb, nth(0n, sc), head(p1), tail(p1), nth(2n, sc), nth(1n, sc), postP, new Map());
  const wantM = xaAirR2S3fWant(mapKeys(cntM), cntM, vt, new Map(), new Map());
  if ((al_len(wantM) === 0n)) {
    return fn;
  } else {
    const r = xaAirR2S3fBlks(blocks, 0n, nb, wantM, vt, null, null);
    if (al_truthy(tail(r))) {
      return xaAirOptRebuildFn(fn, head(r));
    } else {
      return fn;
    }
  }
}

export function xaAirOptR1Sar3FnEx(fn: unknown, postP: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    const f0 = xaAirR2S3FactorFn(fn, postP);
    const f1 = xaAirOptR1Sar3Once(f0);
    if ((al_eq(f1, f0) && al_eq(f0, fn))) {
      return fn;
    } else {
      return xaAirOptR1Sar3Once(f1);
    }
  }
}

export function xaAirOptR1Sar3Fn(fn: unknown): unknown {
  return xaAirOptR1Sar3FnEx(fn, null);
}

