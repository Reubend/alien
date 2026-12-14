// [Alien pure view (ts) | 138 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
function mapPut(m: any, k: any, v: any): any { const out = new Map(m); out.set(k, v); return out; }
function mapDel(m: any, k: any): any { const out = new Map(m); out.delete(k); return out; }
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
function al_list_head_or(xs: any, d: any): any { // head of list or default
  if (xs === null || xs === undefined) return d;
  if (!Array.isArray(xs)) throw new TypeError("list-head-or: expected list");
  return xs.length === 0 ? d : xs[0];
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/**
 * Runtime `equal` compares maps order-insensitively and floats numerically, but Lean's derived structural `=` does not.
 * A typed `equal` may therefore be emitted as `=` only when the compared kind contains no AVal / float / generic
 * payload (those compare through aEqual/aValEq in the untyped path instead).
 * Checks whether a type expression contains no `AVal`, float, or generic payload so Lean `=` matches runtime `equal`.
 */
export function xalTypeAvalfreePWith(ty: unknown, tpset: unknown, smap: unknown, dmap: unknown, depth: unknown): unknown {
  if ((depth <= 0n)) {
    return null;
  } else if ((ty === null)) {
    return null;
  } else if (symbolp(ty)) {
    if (((!(tpset === null)) && (!(member(ty, tpset) === null)))) {
      return null;
    } else {
      const s = xalUnbangTypeStr(ty);
      if ((al_equal(s, "i64") ||
        al_equal(s, "int") ||
        al_equal(s, "integer") ||
        al_equal(s, "fixnum") ||
        al_equal(s, "bool") ||
        al_equal(s, "str") ||
        al_equal(s, "string") ||
        al_equal(s, "i64-vec") ||
        al_equal(s, "i32-vec") ||
        al_equal(s, "u8-vec"))) {
        return true;
      } else if (((!(smap === null)) &&
        smap.has(ty) &&
        al_truthy(al_at((smap.get(ty) ?? null), 3n)) &&
        (al_at((smap.get(ty) ?? null), 4n) === null))) {
        return xalAllAvalfreePWith(al_at((smap.get(ty) ?? null), 2n), null, smap, dmap, al_wrap((depth - 1n)));
      } else if (((!(dmap === null)) && dmap.has(ty) && (al_at((dmap.get(ty) ?? null), 2n) === null))) {
        return xalDataAvalfreePWith(al_at((dmap.get(ty) ?? null), 1n), null, smap, dmap, al_wrap((depth - 1n)));
      } else {
        return null;
      }
    }
  } else if ((pairp(ty) && al_truthy(xalProperListP(ty)) && symbolp(head(ty)))) {
    const hd = head(ty);
    const targs = tail(ty);
    const tlen = xalProperListLen(tail(ty));
    const hs = xalUnbangTypeStr(head(ty));
    if ((al_equal(stringDowncase(al_str(hd)), "list") && (tlen === 1n))) {
      return xalTypeAvalfreePWith(head(targs), tpset, smap, dmap, al_wrap((depth - 1n)));
    } else if ((((al_equal(hs, "vec") || al_equal(hs, "pvec") || al_equal(hs, "?") || al_equal(hs, "pid")) &&
        (tlen === 1n)) ||
      ((al_equal(hs, "map") || al_equal(hs, "pair")) && (tlen === 2n)) ||
      ((al_equal(hs, "tuple") || al_equal(hs, "values")) && (tlen >= 1n)) ||
      (al_equal(hs, "or") && (tlen >= 2n)))) {
      return null;
    } else if (((!(smap === null)) &&
      smap.has(hd) &&
      al_truthy(al_at((smap.get(hd) ?? null), 3n)) &&
      (tlen === xalProperListLen(al_at((smap.get(hd) ?? null), 4n))))) {
      return (
        al_truthy(xalAllAvalfreePWith(al_at((smap.get(hd) ?? null), 2n), al_at((smap.get(hd) ?? null), 4n), smap, dmap, al_wrap((depth - 1n))))
          ? xalAllAvalfreePWith(targs, tpset, smap, dmap, al_wrap((depth - 1n)))
          : null
      );
    } else if (((!(dmap === null)) &&
      dmap.has(hd) &&
      (tlen === xalProperListLen(al_at((dmap.get(hd) ?? null), 2n))))) {
      return (
        al_truthy(xalDataAvalfreePWith(al_at((dmap.get(hd) ?? null), 1n), al_at((dmap.get(hd) ?? null), 2n), smap, dmap, al_wrap((depth - 1n))))
          ? xalAllAvalfreePWith(targs, tpset, smap, dmap, al_wrap((depth - 1n)))
          : null
      );
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Verifies `AVal`/float-freedom across all field types of a struct or variant. */
export function xalAllAvalfreePWith(ftypes: unknown, tpset: unknown, smap: unknown, dmap: unknown, depth: unknown): unknown {
  if ((ftypes === null)) {
    return true;
  } else if (al_truthy(xalTypeAvalfreePWith(head(ftypes), tpset, smap, dmap, depth))) {
    return xalAllAvalfreePWith(tail(ftypes), tpset, smap, dmap, depth);
  } else {
    return null;
  }
}

/** Verifies `AVal`/float-freedom across all variants of a `data` declaration. */
export function xalDataAvalfreePWith(vs: unknown, tpset: unknown, smap: unknown, dmap: unknown, depth: unknown): unknown {
  if ((vs === null)) {
    return true;
  } else if (al_truthy(xalAllAvalfreePWith(al_at(head(vs), 2n), tpset, smap, dmap, depth))) {
    return xalDataAvalfreePWith(tail(vs), tpset, smap, dmap, depth);
  } else {
    return null;
  }
}

/** Checks that every instantiated type-argument kind in a list is free of `AVal` and floats. */
export function xalKindListAvalfreeP(ks: unknown, smap: unknown, dmap: unknown): unknown {
  if ((ks === null)) {
    return true;
  } else if (al_truthy(xalKindAvalfreeP(head(ks), smap, dmap))) {
    return xalKindListAvalfreeP(tail(ks), smap, dmap);
  } else {
    return null;
  }
}

/** Determines whether an internal type kind is free of `AVal`/float payloads for sound Lean `=` lowering. */
export function xalKindAvalfreeP(k: unknown, smap: unknown, dmap: unknown): unknown {
  if ((al_eq(k, sym("int")) ||
    al_eq(k, sym("bool")) ||
    al_eq(k, sym("str")) ||
    al_eq(k, sym("i64vec")) ||
    al_eq(k, sym("i32vec")) ||
    al_eq(k, sym("u8vec")))) {
    return true;
  } else if (al_truthy(xalListKindP(k))) {
    return xalKindAvalfreeP(head(tail(k)), smap, dmap);
  } else if ((pairp(k) && al_eq(head(k), sym("struct")))) {
    const sn = head(tail(k));
    const targs = xalKindTargs(k);
    if (((!(smap === null)) && smap.has(sn))) {
      return (
        al_truthy(xalAllAvalfreePWith(al_at((smap.get(sn) ?? null), 2n), al_at((smap.get(sn) ?? null), 4n), smap, dmap, 16n))
          ? xalKindListAvalfreeP(targs, smap, dmap)
          : null
      );
    } else {
      return null;
    }
  } else if ((pairp(k) && al_eq(head(k), sym("data")))) {
    const tn = head(tail(k));
    const targs = xalKindTargs(k);
    if (((!(dmap === null)) && dmap.has(tn))) {
      return (
        al_truthy(xalDataAvalfreePWith(al_at((dmap.get(tn) ?? null), 1n), al_at((dmap.get(tn) ?? null), 2n), smap, dmap, 16n))
          ? xalKindListAvalfreeP(targs, smap, dmap)
          : null
      );
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Checks whether `eq`, `equal` or a numeric comparison is faithfully modelled by Lean's relation on a kind; `equal`
 * on lists/structs/ADTs is excluded (unchecked elements and payloads can make it non-reflexive, V-01/V-05), except a
 * newtype over an `i64`, `str` or `bool` base (`xal-t21a-nt-cmp-kind-p`).
 */
export function xalComparisonKindP(op: unknown, kind: unknown, tenv: unknown): unknown {
  switch (op) {
    case sym("eq"):
    {
      return al_eq(kind, sym("bool"));
    }
    case sym("equal"):
    {
      return al_or(
        (
          (al_eq(kind, sym("int")) ||
            al_eq(kind, sym("str")) ||
            al_eq(kind, sym("bool")) ||
            al_eq(kind, sym("i64vec")) ||
            al_eq(kind, sym("i32vec")) ||
            al_eq(kind, sym("u8vec")))
            ? (
              al_truthy(xalKindDecidableEqP(kind, xalTenvSmap(tenv), xalTenvDmap(tenv)))
                ? xalKindAvalfreeP(kind, xalTenvSmap(tenv), xalTenvDmap(tenv))
                : null
            )
            : null
        ),
        () => xalT21aNtCmpKindP(sym("equal"), kind, tenv)
      );
    }
    default:
    {
      return al_eq(kind, sym("int"));
    }
  }
}

/** Maps Alien comparison and equality operators to Lean `Prop` relation symbols (`≤`, `<`, `≥`, `>`, `=`). */
export function xalContractCmpPropOp(op: unknown): unknown {
  switch (op) {
    case sym("<="):
    {
      return "≤";
    }
    case sym("fx<="):
    {
      return "≤";
    }
    case sym("<"):
    {
      return "<";
    }
    case sym("fx<"):
    {
      return "<";
    }
    case sym(">="):
    {
      return "≥";
    }
    case sym("fx>="):
    {
      return "≥";
    }
    case sym(">"):
    {
      return ">";
    }
    case sym("fx>"):
    {
      return ">";
    }
    case sym("="):
    {
      return "=";
    }
    case sym("fx="):
    {
      return "=";
    }
    case sym("eq"):
    {
      return "=";
    }
    case sym("equal"):
    {
      return "=";
    }
    default:
    {
      return null;
    }
  }
}

/** Translates a list of contract subterms, optionally checking each against an expected kind. */
export function xalContractTermList(args: unknown, vt: unknown, tsigs: unknown, tenv: unknown, expectedK: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return cons(true, reverse(acc));
  } else {
    const r = xalContractTerm(head(args), vt, tsigs, tenv, expectedK);
    if (((r === null) || ((!(expectedK === null)) && (!(al_equal(head(r), expectedK)))))) {
      return cons(null, null);
    } else {
      return xalContractTermList(tail(args), vt, tsigs, tenv, expectedK, cons(tail(r), acc));
    }
  }
}

/** Translates int-operator operands inside a contract (same admissibility as xal-int-args-typed). */
export function xalIntArgsContract(args: unknown, vt: unknown, tsigs: unknown, tenv: unknown, ks: unknown, ss: unknown): unknown {
  if ((args === null)) {
    return cons(true, cons(reverse(ks), reverse(ss)));
  } else {
    const r = xalContractTerm(head(args), vt, tsigs, tenv, sym("int"));
    if (((r === null) || (!(al_eq(head(r), sym("int")) || al_truthy(xalUtdIntP(head(r))))))) {
      return cons(null, null);
    } else {
      return xalIntArgsContract(tail(args), vt, tsigs, tenv, cons(head(r), ks), cons(tail(r), ss));
    }
  }
}

/** Translates function call arguments inside a contract against a typed callee's parameter kinds. */
export function xalContractCallArgs(args: unknown, paramKinds: unknown, vt: unknown, tsigs: unknown, tenv: unknown, acc: unknown): unknown {
  if (((args === null) && (paramKinds === null))) {
    return cons(true, reverse(acc));
  } else if (((args === null) || (paramKinds === null))) {
    return cons(null, null);
  } else {
    const storage = head(paramKinds);
    const base = xalT14ValueKind(storage);
    const r = xalContractTerm(head(args), vt, tsigs, tenv, base);
    if (((r === null) || (!(al_truthy(xalKindBoundaryOkP(head(r), base, true)))))) {
      return cons(null, null);
    } else {
      return xalContractCallArgs(tail(args), tail(paramKinds), vt, tsigs, tenv, cons(xalT14Pack(storage, tail(r)), acc));
    }
  }
}

/** Translates `let`/`let*` bindings inside contracts, handling shadowing of the special `result` postcondition symbol. */
export function xalContractLetBindsIn(binds: unknown, vt: unknown, tsigs: unknown, tenv: unknown, seqP: unknown, boundSet: unknown, pnames: unknown, vstrs: unknown, vtCur: unknown): unknown {
  if ((binds === null)) {
    return cons(true, [reverse(pnames), reverse(vstrs), vtCur]);
  } else {
    const b = head(binds);
    const lp = ((pairp(b) && (xalProperListLen(b) === 2n)) ? xalLetLhsParts(head(b)) : null);
    if ((!(lp === null))) {
      const vsym = al_at(lp, 0n);
      const hasTy = al_at(lp, 1n);
      const vty = al_at(lp, 2n);
      const ek = ((hasTy === null) ? null : xalTypeKind(vty, xalTenvSmap(tenv), xalTenvDmap(tenv)));
      if ((al_truthy(hasTy) && (ek === null))) {
        return cons(null, null);
      } else {
        const evVt = (al_truthy(seqP) ? vtCur : vt);
        const r = xalContractTerm(head(tail(b)), evVt, tsigs, tenv, ek);
        if (((r === null) || ((!(ek === null)) && (!(al_equal(head(r), ek)))))) {
          return cons(null, null);
        } else {
          const vt1 = xalVtPutVar(vtCur, vsym, head(r));
          const vt1f = (
            (al_truthy(xalnTagP(r, sym("int"))) && al_truthy(xalFix61ExprP(head(tail(b)), evVt)))
              ? xalVtMarkFix(vt1, vsym)
              : vt1
          );
          const vt1v = xalVtBindI64vecInfoIn(vt1f, vsym, head(tail(b)), evVt, boundSet);
          const vt2 = (al_eq(vsym, sym("result")) ? mapPut(vt1v, 8n, xalLeanVar(vsym)) : vt1v);
          return xalContractLetBindsIn(tail(binds), vt, tsigs, tenv, seqP, boundSet, cons(xalLeanVar(vsym), pnames), cons(tail(r), vstrs), vt2);
        }
      }
    } else {
      return cons(null, null);
    }
  }
}

/** Evaluates a non-empty sequence of pure contract body expressions, returning the final term and discarding prefixes. */
export function xalContractPrognTerm(exprs: unknown, vt: unknown, tsigs: unknown, tenv: unknown, expectedK: unknown): unknown {
  if ((exprs === null)) {
    return null;
  } else if ((tail(exprs) === null)) {
    return xalContractTerm(head(exprs), vt, tsigs, tenv, expectedK);
  } else {
    const r0 = xalContractTerm(head(exprs), vt, tsigs, tenv, null);
    if ((r0 === null)) {
      return null;
    } else {
      const rr = xalContractPrognTerm(tail(exprs), vt, tsigs, tenv, expectedK);
      if ((rr === null)) {
        return null;
      } else {
        return cons(head(rr), ("(let _ := " + tail(r0) + "; " + tail(rr) + ")"));
      }
    }
  }
}

/** Evaluates a non-empty sequence of pure contract body expressions, returning the final Prop and discarding prefixes. */
export function xalContractPrognProp(exprs: unknown, vt: unknown, tsigs: unknown, tenv: unknown): unknown {
  if ((exprs === null)) {
    return null;
  } else if ((tail(exprs) === null)) {
    return xalContractProp(head(exprs), vt, tsigs, tenv);
  } else {
    const r0 = xalContractTerm(head(exprs), vt, tsigs, tenv, null);
    if ((r0 === null)) {
      return null;
    } else {
      const pr = xalContractPrognProp(tail(exprs), vt, tsigs, tenv);
      if ((pr === null)) {
        return null;
      } else {
        return ("(let _ := " + tail(r0) + "; " + pr + ")");
      }
    }
  }
}

/** Wrapper around `xal-contract-let-binds-in` collecting the bound-variable set for parallel `let` blocks. */
export function xalContractLetBinds(binds: unknown, vt: unknown, tsigs: unknown, tenv: unknown, seqP: unknown, pnames: unknown, vstrs: unknown, vtCur: unknown): unknown {
  const boundSet = (al_truthy(seqP) ? null : xalCollectLetBoundSet(binds, new Map()));
  return xalContractLetBindsIn(binds, vt, tsigs, tenv, seqP, boundSet, pnames, vstrs, vtCur);
}

/** Resolves a variable name in contract context, mapping `result` to the theorem's `_xa_result` binding unless shadowed. */
export function xalContractVar(sym_2: unknown, vt: unknown): unknown {
  const resultName = (vt.get(8n) ?? null);
  if ((al_eq(sym_2, sym("result")) && (!(resultName === null)))) {
    return resultName;
  } else {
    return xalLeanVar(sym_2);
  }
}

/** Translates a contract's f32 input using the same direct integer rounding as the runtime model. */
export function xalContractAsFloat(expr: unknown, vt: unknown, tsigs: unknown, tenv: unknown): unknown {
  const r = xalContractTerm(expr, vt, tsigs, tenv, sym("float"));
  if ((r === null)) {
    return null;
  } else if (al_truthy(xalnTagP(r, sym("float")))) {
    return tail(r);
  } else if (al_truthy(xalnTagP(r, sym("int")))) {
    return ("(aIntToF32Float " + tail(r) + ")");
  } else {
    return null;
  }
}

/** Translates literal float-vector element terms inside contracts, rounding each with `aF32Cast`. */
export function xalContractFloatList(xs: unknown, vt: unknown, tsigs: unknown, tenv: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return cons(true, reverse(acc));
  } else {
    const s = xalContractAsFloat(head(xs), vt, tsigs, tenv);
    if ((s === null)) {
      return cons(null, null);
    } else {
      return xalContractFloatList(tail(xs), vt, tsigs, tenv, cons(("(aF32Cast " + s + ")"), acc));
    }
  }
}

/** Translates literal `i32`/`u8` vector element terms inside contracts with optional width wrapping. */
export function xalContractIntList(xs: unknown, vt: unknown, tsigs: unknown, tenv: unknown, wrapFn: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return cons(true, reverse(acc));
  } else {
    const r = xalContractTerm(head(xs), vt, tsigs, tenv, sym("int"));
    if (((r === null) || (!(al_truthy(xalnTagP(r, sym("int"))))))) {
      return cons(null, null);
    } else {
      return xalContractIntList(tail(xs), vt, tsigs, tenv, wrapFn, cons(((wrapFn === null) ? tail(r) : ("(" + wrapFn + " " + tail(r) + ")")), acc));
    }
  }
}

/** Translates an Alien expression inside a contract (`requires`/`ensures`/`decreases`) and taints untrusted bools. */
export function xalContractTerm(expr: unknown, vt: unknown, tsigs: unknown, tenv: unknown, expectedK: unknown): unknown {
  const ek = xalStripUtd(expectedK);
  return xalOptCoerceRes(xalTaintResult(expr, tsigs, xalContractTermCore(expr, vt, tsigs, tenv, ek)), ek);
}

/** Verify argument kinds and emit the selected ADT constructor. */
// local
function xalContractTermAdt(hd: unknown, args: unknown, len_2: unknown, vt: unknown, tsigs: unknown, tenv: unknown, expectedK: unknown, vmap: unknown, smap: unknown, dmap: unknown): unknown {
  const vi = (vmap.get(hd) ?? null);
  const tname = al_at(vi, 0n);
  const vname = al_at(vi, 1n);
  const ftypes = al_at(vi, 3n);
  const tps = al_at(vi, 4n);
  const cname = (xalLeanTypeIdent(tname) + "." + xalLeanVariantIdent(vname));
  if ((!(len_2 === xalProperListLen(ftypes)))) {
    return null;
  } else if ((tps === null)) {
    if (al_truthy(xalAnyAvalFieldGuardedP(ftypes, null, null, smap, dmap))) {
      return null;
    } else {
      const fkinds = xalFieldKindsList(ftypes, smap, dmap, null);
      return xalLetOkNil(
        (astrs(xalContractCallArgs(args, fkinds, vt, tsigs, tenv, null)))(),
        cons(
          [sym("data"), tname, null],
          ((astrs === null) ? cname : ("(" + cname + " " + xalJoin(astrs, " ") + ")"))
        )
      );
    }
  } else {
    const expTargs = (
      (pairp(expectedK) &&
        al_truthy(xalnTagP(expectedK, sym("data"))) &&
        al_eq(head(tail(expectedK)), tname))
        ? xalKindTargs(expectedK)
        : null
    );
    if ((!(expTargs === null))) {
      const tpEnv = xalMakeTpEnv(tps, expTargs, new Map());
      if (al_truthy(xalAnyAvalFieldGuardedP(ftypes, tps, tpEnv, smap, dmap))) {
        return null;
      } else {
        const fkinds = xalFieldKindsListIn(ftypes, tpEnv, smap, dmap, null);
        return xalLetOkNil(
          (astrs(xalContractCallArgs(args, fkinds, vt, tsigs, tenv, null)))(),
          (() => {
            const app = ((astrs === null) ? cname : (cname + " " + xalJoin(astrs, " ")));
            return cons(expectedK, ("(" + app + " : " + xalKindLeanType(expectedK) + ")"));
          })()
        );
      }
    } else {
      const ir = xalContractInferCtorArgs(args, ftypes, tps, new Map(), vt, tsigs, tenv, null);
      if ((head(ir) === null)) {
        return null;
      } else {
        const tpEnv = head(tail(ir));
        const astrs = tail(tail(ir));
        if (al_truthy(xalAnyAvalFieldGuardedP(ftypes, tps, tpEnv, smap, dmap))) {
          return null;
        } else {
          return xalLetOkNil(
            (tr(xalResolveTargsFromMap(tps, tpEnv, null)))(),
            (() => {
              const rk = [sym("data"), tname, tr];
              const app = ((astrs === null) ? cname : (cname + " " + xalJoin(astrs, " ")));
              return cons(rk, ("(" + app + " : " + xalKindLeanType(rk) + ")"));
            })()
          );
        }
      }
    }
  }
}

/** Check and emit structure construction, field reads, and functional updates. */
// local
function xalContractTermStruct(hd: unknown, args: unknown, len_2: unknown, vt: unknown, tsigs: unknown, tenv: unknown, expectedK: unknown, sop: unknown, smap: unknown, dmap: unknown): unknown {
  const opinfo = (sop.get(hd) ?? null);
  const okind = al_at(opinfo, 0n);
  const sn = al_at(opinfo, 1n);
  const tps = al_at(opinfo, 4n);
  if (al_eq(okind, sym("make"))) {
    const ftypes = al_at(opinfo, 3n);
    const mkname = (xalLeanTypeIdent(sn) + ".mk");
    if ((!(len_2 === xalProperListLen(ftypes)))) {
      return null;
    } else if ((tps === null)) {
      if (al_truthy(xalAnyAvalFieldGuardedP(ftypes, null, null, smap, dmap))) {
        return null;
      } else {
        const fkinds = xalFieldKindsList(ftypes, smap, dmap, null);
        return xalLetOkNil(
          (astrs(xalContractCallArgs(args, fkinds, vt, tsigs, tenv, null)))(),
          cons(
            [sym("struct"), sn, null],
            ((astrs === null) ? mkname : ("(" + mkname + " " + xalJoin(astrs, " ") + ")"))
          )
        );
      }
    } else {
      const expTargs = (
        (pairp(expectedK) &&
          al_truthy(xalnTagP(expectedK, sym("struct"))) &&
          al_eq(head(tail(expectedK)), sn))
          ? xalKindTargs(expectedK)
          : null
      );
      if ((!(expTargs === null))) {
        const tpEnv = xalMakeTpEnv(tps, expTargs, new Map());
        if (al_truthy(xalAnyAvalFieldGuardedP(ftypes, tps, tpEnv, smap, dmap))) {
          return null;
        } else {
          const fkinds = xalFieldKindsListIn(ftypes, tpEnv, smap, dmap, null);
          return xalLetOkNil(
            (astrs(xalContractCallArgs(args, fkinds, vt, tsigs, tenv, null)))(),
            (() => {
              const app = ((astrs === null) ? mkname : (mkname + " " + xalJoin(astrs, " ")));
              return cons(expectedK, ("(" + app + " : " + xalKindLeanType(expectedK) + ")"));
            })()
          );
        }
      } else {
        const ir = xalContractInferCtorArgs(args, ftypes, tps, new Map(), vt, tsigs, tenv, null);
        if ((head(ir) === null)) {
          return null;
        } else {
          const tpEnv = head(tail(ir));
          const astrs = tail(tail(ir));
          if (al_truthy(xalAnyAvalFieldGuardedP(ftypes, tps, tpEnv, smap, dmap))) {
            return null;
          } else {
            return xalLetOkNil(
              (tr(xalResolveTargsFromMap(tps, tpEnv, null)))(),
              (() => {
                const rk = [sym("struct"), sn, tr];
                const app = ((astrs === null) ? mkname : (mkname + " " + xalJoin(astrs, " ")));
                return cons(rk, ("(" + app + " : " + xalKindLeanType(rk) + ")"));
              })()
            );
          }
        }
      }
    }
  } else if ((al_eq(okind, sym("get")) && (len_2 === 1n))) {
    const r0 = xalContractTerm(head(args), vt, tsigs, tenv, null);
    if (((r0 === null) ||
      (!pairp(xalStripUtd(head(r0)))) ||
      (!(al_truthy(xalnTagP(xalStripUtd(head(r0)), sym("struct"))))) ||
      (!(al_eq(head(tail(xalStripUtd(head(r0)))), sn))))) {
      return null;
    } else {
      const tpEnv = xalMakeTpEnv(tps, xalKindTargs(xalStripUtd(head(r0))), new Map());
      if (al_truthy(xalAvalFieldGuardedP(al_at(opinfo, 3n), tps, tpEnv, smap, dmap))) {
        return null;
      } else {
        const fk0 = xalFieldTypeKindIn(al_at(opinfo, 3n), tpEnv, smap, dmap);
        const fk = ((tps === null) ? fk0 : xalUtdKind(fk0));
        return cons(fk, (tail(r0) + "." + xalLeanIdent(al_at(opinfo, 2n))));
      }
    }
  } else if ((al_eq(okind, sym("set")) && (len_2 === 2n))) {
    const r0 = xalContractTerm(nth(0n, args), vt, tsigs, tenv, null);
    if (((r0 === null) ||
      (!pairp(xalStripUtd(head(r0)))) ||
      (!(al_truthy(xalnTagP(xalStripUtd(head(r0)), sym("struct"))))) ||
      (!(al_eq(head(tail(xalStripUtd(head(r0)))), sn))))) {
      return null;
    } else {
      const tpEnv = xalMakeTpEnv(tps, xalKindTargs(xalStripUtd(head(r0))), new Map());
      if (al_truthy(xalAvalFieldGuardedP(al_at(opinfo, 3n), tps, tpEnv, smap, dmap))) {
        return null;
      } else {
        const fk = xalFieldTypeKindIn(al_at(opinfo, 3n), tpEnv, smap, dmap);
        const r1 = xalContractTerm(nth(1n, args), vt, tsigs, tenv, fk);
        if (((!(r1 === null)) && al_truthy(xalKindBoundaryOkP(head(r1), fk, true)))) {
          return cons(
            xalStripUtd(head(r0)),
            ("{ " + tail(r0) + " with " + xalLeanIdent(al_at(opinfo, 2n)) + " := " + tail(r1) + " }")
          );
        } else {
          return null;
        }
      }
    }
  } else {
    return null;
  }
}

/** Check i64-vector operations against index, length, and element facts in contracts. */
// local
function xalContractTermI64Vectors(hd: unknown, args: unknown, len_2: unknown, vt: unknown, tsigs: unknown, tenv: unknown, expectedK: unknown, vmap: unknown, sop: unknown, smap: unknown, dmap: unknown): unknown {
  if (al_truthy(xalT21cVecxOpP(hd))) {
    return xalT21cTypedExpr(hd, args, len_2, vt, tsigs, tenv, true);
  } else if ((al_eq(hd, sym("i64-vec-len")) && (len_2 === 1n))) {
    const r = xalContractTerm(head(args), vt, tsigs, tenv, sym("i64vec"));
    if (((!(r === null)) && al_truthy(xalnTagP(r, sym("i64vec"))))) {
      return cons(sym("int"), ("(aI64VecLenTyped " + tail(r) + ")"));
    } else {
      return null;
    }
  } else if ((al_eq(hd, sym("i64-vec-make")) && (len_2 === 2n))) {
    if ((!(al_truthy(xalI64vecSafeP(sym("i64-vec-make"), args, vt))))) {
      return null;
    } else {
      const r0 = xalContractTerm(nth(0n, args), vt, tsigs, tenv, sym("int"));
      const r1 = xalContractTerm(nth(1n, args), vt, tsigs, tenv, sym("int"));
      if (((!(r0 === null)) &&
        (!(r1 === null)) &&
        al_truthy(xalnTagP(r0, sym("int"))) &&
        al_truthy(xalnTagP(r1, sym("int"))))) {
        return cons(sym("i64vec"), ("(aI64VecMakeTyped " + tail(r0) + " " + tail(r1) + ")"));
      } else {
        return null;
      }
    }
  } else if ((al_eq(hd, sym("i64-vec-ref")) && (len_2 === 2n))) {
    if ((!(al_truthy(xalI64vecSafeP(sym("i64-vec-ref"), args, vt))))) {
      return null;
    } else {
      const r0 = xalContractTerm(nth(0n, args), vt, tsigs, tenv, sym("i64vec"));
      const r1 = xalContractTerm(nth(1n, args), vt, tsigs, tenv, sym("int"));
      if (((!(r0 === null)) &&
        (!(r1 === null)) &&
        al_truthy(xalnTagP(r0, sym("i64vec"))) &&
        al_truthy(xalnTagP(r1, sym("int"))))) {
        return cons(sym("int"), ("(aI64VecRefTyped " + tail(r0) + " " + tail(r1) + ")"));
      } else {
        return null;
      }
    }
  } else if ((al_eq(hd, sym("i64-vec-set")) && (len_2 === 3n))) {
    if ((!(al_truthy(xalI64vecSafeP(sym("i64-vec-set"), args, vt))))) {
      return null;
    } else {
      const r0 = xalContractTerm(nth(0n, args), vt, tsigs, tenv, sym("i64vec"));
      const r1 = xalContractTerm(nth(1n, args), vt, tsigs, tenv, sym("int"));
      const r2 = xalContractTerm(nth(2n, args), vt, tsigs, tenv, sym("int"));
      if (((!(r0 === null)) &&
        (!(r1 === null)) &&
        (!(r2 === null)) &&
        al_truthy(xalnTagP(r0, sym("i64vec"))) &&
        al_truthy(xalnTagP(r1, sym("int"))) &&
        al_truthy(xalnTagP(r2, sym("int"))))) {
        return cons(sym("i64vec"), ("(aI64VecSetTyped " + tail(r0) + " " + tail(r1) + " " + tail(r2) + ")"));
      } else {
        return null;
      }
    }
  } else if ((al_eq(hd, sym("i64-vec-sum")) && (len_2 === 1n))) {
    const r = xalContractTerm(head(args), vt, tsigs, tenv, sym("i64vec"));
    if (((!(r === null)) && al_truthy(xalnTagP(r, sym("i64vec"))))) {
      return cons(sym("int"), ("(aSumInts " + tail(r) + ")"));
    } else {
      return null;
    }
  } else {
    return xalContractTermF32Vectors(hd, args, len_2, vt, tsigs, tenv, expectedK, vmap, sop, smap, dmap);
  }
}

/** Check f32-vector construction and typed lane operations in contracts. */
// local
function xalContractTermF32Vectors(hd: unknown, args: unknown, len_2: unknown, vt: unknown, tsigs: unknown, tenv: unknown, expectedK: unknown, vmap: unknown, sop: unknown, smap: unknown, dmap: unknown): unknown {
  if ((al_eq(hd, sym("f32-vec-len")) && (len_2 === 1n))) {
    const r = xalContractTerm(head(args), vt, tsigs, tenv, sym("f32vec"));
    if (((!(r === null)) && al_truthy(xalnTagP(r, sym("f32vec"))))) {
      return cons(sym("int"), ("(aF32VecLenTyped " + tail(r) + ")"));
    } else {
      return null;
    }
  } else if ((al_eq(hd, sym("f32-vec-make")) && (len_2 === 2n))) {
    if ((!(al_truthy(xalVecSafeP(sym("f32-vec-make"), args, vt))))) {
      return null;
    } else {
      const r0 = xalContractTerm(nth(0n, args), vt, tsigs, tenv, sym("int"));
      const s1 = xalContractAsFloat(nth(1n, args), vt, tsigs, tenv);
      if (((!(r0 === null)) && al_truthy(xalnTagP(r0, sym("int"))) && (!(s1 === null)))) {
        return cons(sym("f32vec"), ("(aF32VecMakeTyped " + tail(r0) + " " + s1 + ")"));
      } else {
        return null;
      }
    }
  } else if ((al_eq(hd, sym("f32-vec-from-list")) && (len_2 === 1n))) {
    if ((!(al_truthy(xalVecSafeP(sym("f32-vec-from-list"), args, vt))))) {
      return null;
    } else {
      return xalLetOkNil(
        lr(xalLiteralListElems(head(args)))(fr(xalContractFloatList(lr, vt, tsigs, tenv, null))),
        cons(sym("f32vec"), ("[" + xalJoin(fr, ", ") + "]"))
      );
    }
  } else if ((al_eq(hd, sym("f32-vec-ref")) && (len_2 === 2n))) {
    if ((!(al_truthy(xalVecSafeP(sym("f32-vec-ref"), args, vt))))) {
      return null;
    } else {
      return xalnEmitBinop(
        xalContractTerm(nth(0n, args), vt, tsigs, tenv, sym("f32vec")),
        xalContractTerm(nth(1n, args), vt, tsigs, tenv, sym("int")),
        sym("f32vec"),
        sym("int"),
        sym("float"),
        "(aF32VecRefTyped "
      );
    }
  } else if ((al_eq(hd, sym("f32-vec-set")) && (len_2 === 3n))) {
    if ((!(al_truthy(xalVecSafeP(sym("f32-vec-set"), args, vt))))) {
      return null;
    } else {
      const r0 = xalContractTerm(nth(0n, args), vt, tsigs, tenv, sym("f32vec"));
      const r1 = xalContractTerm(nth(1n, args), vt, tsigs, tenv, sym("int"));
      const s2 = xalContractAsFloat(nth(2n, args), vt, tsigs, tenv);
      if (((!(r0 === null)) &&
        (!(r1 === null)) &&
        (!(s2 === null)) &&
        al_truthy(xalnTagP(r0, sym("f32vec"))) &&
        al_truthy(xalnTagP(r1, sym("int"))))) {
        return cons(sym("f32vec"), ("(aF32VecSetTyped " + tail(r0) + " " + tail(r1) + " " + s2 + ")"));
      } else {
        return null;
      }
    }
  } else if ((al_eq(hd, sym("f32-vec-add")) && (len_2 === 2n))) {
    if ((!(al_truthy(xalVecSafeP(sym("f32-vec-add"), args, vt))))) {
      return null;
    } else {
      return xalnEmitBinop(
        xalContractTerm(nth(0n, args), vt, tsigs, tenv, sym("f32vec")),
        xalContractTerm(nth(1n, args), vt, tsigs, tenv, sym("f32vec")),
        sym("f32vec"),
        sym("f32vec"),
        sym("f32vec"),
        "(aF32VecAddTyped "
      );
    }
  } else if ((al_eq(hd, sym("f32-vec-scale")) && (len_2 === 2n))) {
    if ((!(al_truthy(xalVecSafeP(sym("f32-vec-scale"), args, vt))))) {
      return null;
    } else {
      const r0 = xalContractTerm(nth(0n, args), vt, tsigs, tenv, sym("f32vec"));
      const s1 = xalContractAsFloat(nth(1n, args), vt, tsigs, tenv);
      if (((!(r0 === null)) && al_truthy(xalnTagP(r0, sym("f32vec"))) && (!(s1 === null)))) {
        return cons(sym("f32vec"), ("(aF32VecScaleTyped " + tail(r0) + " " + s1 + ")"));
      } else {
        return null;
      }
    }
  } else if ((al_eq(hd, sym("f32-vec-dot")) && (len_2 === 2n))) {
    if ((!(al_truthy(xalVecSafeP(sym("f32-vec-dot"), args, vt))))) {
      return null;
    } else {
      return xalnEmitBinop(
        xalContractTerm(nth(0n, args), vt, tsigs, tenv, sym("f32vec")),
        xalContractTerm(nth(1n, args), vt, tsigs, tenv, sym("f32vec")),
        sym("f32vec"),
        sym("f32vec"),
        sym("float"),
        "(aF32VecDotTyped "
      );
    }
  } else if ((al_eq(hd, sym("f32-vec-sum")) && (len_2 === 1n))) {
    const r = xalContractTerm(head(args), vt, tsigs, tenv, sym("f32vec"));
    if (((!(r === null)) && al_truthy(xalnTagP(r, sym("f32vec"))))) {
      return cons(sym("float"), ("(aF32VecSumTyped " + tail(r) + ")"));
    } else {
      return null;
    }
  } else {
    return xalContractTermI32Vectors(hd, args, len_2, vt, tsigs, tenv, expectedK, vmap, sop, smap, dmap);
  }
}

/** Check signed narrow-vector operations in the contract model. */
// local
function xalContractTermI32Vectors(hd: unknown, args: unknown, len_2: unknown, vt: unknown, tsigs: unknown, tenv: unknown, expectedK: unknown, vmap: unknown, sop: unknown, smap: unknown, dmap: unknown): unknown {
  if ((al_eq(hd, sym("i32-vec-len")) && (len_2 === 1n))) {
    const r = xalContractTerm(head(args), vt, tsigs, tenv, sym("i32vec"));
    if (((!(r === null)) && al_truthy(xalnTagP(r, sym("i32vec"))))) {
      return cons(sym("int"), ("(aI32VecLenTyped " + tail(r) + ")"));
    } else {
      return null;
    }
  } else if ((al_eq(hd, sym("i32-vec-make")) && (len_2 === 2n))) {
    if ((!(al_truthy(xalVecSafeP(sym("i32-vec-make"), args, vt))))) {
      return null;
    } else {
      return xalnEmitBinop(
        xalContractTerm(nth(0n, args), vt, tsigs, tenv, sym("int")),
        xalContractTerm(nth(1n, args), vt, tsigs, tenv, sym("int")),
        sym("int"),
        sym("int"),
        sym("i32vec"),
        "(aI32VecMakeTyped "
      );
    }
  } else if ((al_eq(hd, sym("i32-vec-from-list")) && (len_2 === 1n))) {
    if ((!(al_truthy(xalVecSafeP(sym("i32-vec-from-list"), args, vt))))) {
      return null;
    } else {
      return xalLetOkNil(
        lr(xalLiteralListElems(head(args)))(ir(xalContractIntList(lr, vt, tsigs, tenv, "aI32Wrap", null))),
        cons(sym("i32vec"), ("[" + xalJoin(ir, ", ") + "]"))
      );
    }
  } else if ((al_eq(hd, sym("i32-vec-ref")) && (len_2 === 2n))) {
    if ((!(al_truthy(xalVecSafeP(sym("i32-vec-ref"), args, vt))))) {
      return null;
    } else {
      return xalnEmitBinop(
        xalContractTerm(nth(0n, args), vt, tsigs, tenv, sym("i32vec")),
        xalContractTerm(nth(1n, args), vt, tsigs, tenv, sym("int")),
        sym("i32vec"),
        sym("int"),
        sym("int"),
        "(aI32VecRefTyped "
      );
    }
  } else if ((al_eq(hd, sym("i32-vec-set")) && (len_2 === 3n))) {
    if ((!(al_truthy(xalVecSafeP(sym("i32-vec-set"), args, vt))))) {
      return null;
    } else {
      const r0 = xalContractTerm(nth(0n, args), vt, tsigs, tenv, sym("i32vec"));
      const r1 = xalContractTerm(nth(1n, args), vt, tsigs, tenv, sym("int"));
      const r2 = xalContractTerm(nth(2n, args), vt, tsigs, tenv, sym("int"));
      if (((!(r0 === null)) &&
        (!(r1 === null)) &&
        (!(r2 === null)) &&
        al_truthy(xalnTagP(r0, sym("i32vec"))) &&
        al_truthy(xalnTagP(r1, sym("int"))) &&
        al_truthy(xalnTagP(r2, sym("int"))))) {
        return cons(sym("i32vec"), ("(aI32VecSetTyped " + tail(r0) + " " + tail(r1) + " " + tail(r2) + ")"));
      } else {
        return null;
      }
    }
  } else if ((al_eq(hd, sym("i32-vec-add")) && (len_2 === 2n))) {
    if ((!(al_truthy(xalVecSafeP(sym("i32-vec-add"), args, vt))))) {
      return null;
    } else {
      return xalnEmitBinop(
        xalContractTerm(nth(0n, args), vt, tsigs, tenv, sym("i32vec")),
        xalContractTerm(nth(1n, args), vt, tsigs, tenv, sym("i32vec")),
        sym("i32vec"),
        sym("i32vec"),
        sym("i32vec"),
        "(aI32VecAddTyped "
      );
    }
  } else if ((al_eq(hd, sym("i32-vec-dot")) && (len_2 === 2n))) {
    if ((!(al_truthy(xalVecSafeP(sym("i32-vec-dot"), args, vt))))) {
      return null;
    } else {
      return xalnEmitBinop(
        xalContractTerm(nth(0n, args), vt, tsigs, tenv, sym("i32vec")),
        xalContractTerm(nth(1n, args), vt, tsigs, tenv, sym("i32vec")),
        sym("i32vec"),
        sym("i32vec"),
        sym("int"),
        "(aI32VecDotTyped "
      );
    }
  } else if ((al_eq(hd, sym("i32-vec-sum")) && (len_2 === 1n))) {
    const r = xalContractTerm(head(args), vt, tsigs, tenv, sym("i32vec"));
    if (((!(r === null)) && al_truthy(xalnTagP(r, sym("i32vec"))))) {
      return cons(sym("int"), ("(aSumInts ((" + tail(r) + ").map aI32Wrap))"));
    } else {
      return null;
    }
  } else {
    return xalContractTermU8Vectors(hd, args, len_2, vt, tsigs, tenv, expectedK, vmap, sop, smap, dmap);
  }
}

/** Check byte-vector operations, including the bounded start index of a search. */
// local
function xalContractTermU8Vectors(hd: unknown, args: unknown, len_2: unknown, vt: unknown, tsigs: unknown, tenv: unknown, expectedK: unknown, vmap: unknown, sop: unknown, smap: unknown, dmap: unknown): unknown {
  if ((al_eq(hd, sym("u8-vec-len")) && (len_2 === 1n))) {
    const r = xalContractTerm(head(args), vt, tsigs, tenv, sym("u8vec"));
    if (((!(r === null)) && al_truthy(xalnTagP(r, sym("u8vec"))))) {
      return cons(sym("int"), ("(aU8VecLenTyped " + tail(r) + ")"));
    } else {
      return null;
    }
  } else if ((al_eq(hd, sym("u8-vec-make")) && (len_2 === 2n))) {
    if ((!(al_truthy(xalVecSafeP(sym("u8-vec-make"), args, vt))))) {
      return null;
    } else {
      return xalnEmitBinop(
        xalContractTerm(nth(0n, args), vt, tsigs, tenv, sym("int")),
        xalContractTerm(nth(1n, args), vt, tsigs, tenv, sym("int")),
        sym("int"),
        sym("int"),
        sym("u8vec"),
        "(aU8VecMakeTyped "
      );
    }
  } else if ((al_eq(hd, sym("u8-vec-from-list")) && (len_2 === 1n))) {
    if ((!(al_truthy(xalVecSafeP(sym("u8-vec-from-list"), args, vt))))) {
      return null;
    } else {
      return xalLetOkNil(
        lr(xalLiteralListElems(head(args)))(ir(xalContractIntList(lr, vt, tsigs, tenv, "aU8Wrap", null))),
        cons(sym("u8vec"), ("[" + xalJoin(ir, ", ") + "]"))
      );
    }
  } else if ((al_eq(hd, sym("u8-vec-ref")) && (len_2 === 2n))) {
    if ((!(al_truthy(xalVecSafeP(sym("u8-vec-ref"), args, vt))))) {
      return null;
    } else {
      return xalnEmitBinop(
        xalContractTerm(nth(0n, args), vt, tsigs, tenv, sym("u8vec")),
        xalContractTerm(nth(1n, args), vt, tsigs, tenv, sym("int")),
        sym("u8vec"),
        sym("int"),
        sym("int"),
        "(aU8VecRefTyped "
      );
    }
  } else if ((al_eq(hd, sym("u8-vec-set")) && (len_2 === 3n))) {
    if ((!(al_truthy(xalVecSafeP(sym("u8-vec-set"), args, vt))))) {
      return null;
    } else {
      const r0 = xalContractTerm(nth(0n, args), vt, tsigs, tenv, sym("u8vec"));
      const r1 = xalContractTerm(nth(1n, args), vt, tsigs, tenv, sym("int"));
      const r2 = xalContractTerm(nth(2n, args), vt, tsigs, tenv, sym("int"));
      if (((!(r0 === null)) &&
        (!(r1 === null)) &&
        (!(r2 === null)) &&
        al_truthy(xalnTagP(r0, sym("u8vec"))) &&
        al_truthy(xalnTagP(r1, sym("int"))) &&
        al_truthy(xalnTagP(r2, sym("int"))))) {
        return cons(sym("u8vec"), ("(aU8VecSetTyped " + tail(r0) + " " + tail(r1) + " " + tail(r2) + ")"));
      } else {
        return null;
      }
    }
  } else if ((al_eq(hd, sym("u8-vec-find")) && (len_2 === 3n))) {
    if ((!(al_truthy(xalVecSafeP(sym("u8-vec-find"), args, vt))))) {
      return null;
    } else {
      const r0 = xalContractTerm(nth(0n, args), vt, tsigs, tenv, sym("u8vec"));
      const r1 = xalContractTerm(nth(1n, args), vt, tsigs, tenv, sym("int"));
      const r2 = xalContractTerm(nth(2n, args), vt, tsigs, tenv, sym("int"));
      if (((!(r0 === null)) &&
        (!(r1 === null)) &&
        (!(r2 === null)) &&
        al_truthy(xalnTagP(r0, sym("u8vec"))) &&
        al_truthy(xalnTagP(r1, sym("int"))) &&
        al_truthy(xalnTagP(r2, sym("int"))))) {
        return cons(sym("int"), ("(aU8VecFindTyped " + tail(r0) + " " + tail(r1) + " " + tail(r2) + ")"));
      } else {
        return null;
      }
    }
  } else if ((al_eq(hd, sym("u8-vec-sum")) && (len_2 === 1n))) {
    const r = xalContractTerm(head(args), vt, tsigs, tenv, sym("u8vec"));
    if (((!(r === null)) && al_truthy(xalnTagP(r, sym("u8vec"))))) {
      return cons(sym("int"), ("(aSumInts ((" + tail(r) + ").map aU8Wrap))"));
    } else {
      return null;
    }
  } else {
    return xalContractTermControl(hd, args, len_2, vt, tsigs, tenv, expectedK, vmap, sop, smap, dmap);
  }
}

/** Lower null, lengths, branches and scoped contract bindings after primitive dispatch. */
// local
function xalContractTermControl(hd: unknown, args: unknown, len_2: unknown, vt: unknown, tsigs: unknown, tenv: unknown, expectedK: unknown, vmap: unknown, sop: unknown, smap: unknown, dmap: unknown): unknown {
  if ((al_eq(hd, sym("null")) && (len_2 === 1n))) {
    const r = xalContractTerm(head(args), vt, tsigs, tenv, null);
    if ((r === null)) {
      return null;
    } else if (al_truthy(xalListKindP(head(r)))) {
      return cons(sym("bool"), ("(" + tail(r) + ").isEmpty"));
    } else if (al_truthy(xalOptKindP(head(r)))) {
      return cons(sym("bool"), ("(" + tail(r) + ").isNone"));
    } else if ((pairp(head(r)) && al_eq(head(head(r)), sym("rlist")))) {
      return cons(sym("bool"), ("(decide (" + tail(r) + " = AVal.nil))"));
    } else {
      return null;
    }
  } else if (((al_eq(hd, sym("length")) ||
      al_eq(hd, sym("len")) ||
      al_eq(hd, sym("string-length")) ||
      al_eq(hd, sym("vec-len"))) &&
    (len_2 === 1n))) {
    const r = xalContractTerm(head(args), vt, tsigs, tenv, null);
    if ((r === null)) {
      return null;
    } else if ((al_truthy(xalnTagP(r, sym("str"))) &&
      (al_eq(hd, sym("len")) || al_eq(hd, sym("string-length"))))) {
      return cons(sym("int"), ("(Int.ofNat (" + tail(r) + ").length)"));
    } else if ((al_eq(hd, sym("vec-len")) && al_eq(head(r), sym("bvec")))) {
      return cons(sym("int"), ("(Int.ofNat (" + tail(r) + ").length)"));
    } else if ((((al_eq(hd, sym("length")) || al_eq(hd, sym("len"))) && al_truthy(xalListKindP(head(r)))) ||
      (al_eq(hd, sym("len")) && al_truthy(xalTypedVecLenKindP(head(r)))))) {
      return cons(sym("int"), ("(Int.ofNat (" + tail(r) + ").length)"));
    } else if (al_truthy(xalT18AvalKindP(head(r)))) {
      return xalT18ExprDispatch(hd, args, len_2, vt, tsigs, tenv, null, expectedK, true);
    } else {
      return null;
    }
  } else if ((al_eq(hd, sym("if")) && (len_2 === 3n))) {
    const condE = nth(0n, args);
    const ov = xalOptIfVar(condE, vt);
    if ((!(ov === null))) {
      const v = al_at(ov, 0n);
      const ik = al_at(ov, 1n);
      const nullThen = al_at(ov, 2n);
      const lv = xalContractVar(v, vt);
      const eNone = (al_truthy(nullThen) ? nth(1n, args) : nth(2n, args));
      const eSome = (al_truthy(nullThen) ? nth(2n, args) : nth(1n, args));
      const vtSome = mapPut(vt, v, ik);
      const rn0 = xalContractTerm(eNone, vt, tsigs, tenv, expectedK);
      const expS = ((!(expectedK === null)) ? expectedK : ((rn0 === null) ? null : head(rn0)));
      const rs = xalContractTerm(eSome, vtSome, tsigs, tenv, expS);
      const rn = (
        ((rn0 === null) && (!(rs === null)) && (expectedK === null))
          ? xalContractTerm(eNone, vt, tsigs, tenv, head(rs))
          : rn0
      );
      if (((!(rn === null)) && (!(rs === null)) && (!(xalKindJoin(head(rn), head(rs)) === null)))) {
        return cons(
          xalKindJoin(head(rn), head(rs)),
          ("(match " + lv + " with | none => " + tail(rn) + " | some " + lv + " => " + tail(rs) + ")")
        );
      } else {
        return null;
      }
    } else {
      const pc = xalContractProp(condE, vt, tsigs, tenv);
      const vtT = xalVtAddNzFromPred(condE, vt);
      const vtF = xalVtAddNzFromPred([sym("not"), condE], vt);
      const rt0 = xalContractTerm(nth(1n, args), vtT, tsigs, tenv, expectedK);
      const expB = ((!(expectedK === null)) ? expectedK : ((rt0 === null) ? null : head(rt0)));
      const rf = xalContractTerm(nth(2n, args), vtF, tsigs, tenv, expB);
      const rt = (
        ((rt0 === null) && (!(rf === null)) && (expectedK === null))
          ? xalContractTerm(nth(1n, args), vtT, tsigs, tenv, head(rf))
          : rt0
      );
      if (((!(pc === null)) &&
        (!(rt === null)) &&
        (!(rf === null)) &&
        (!(xalKindJoin(head(rt), head(rf)) === null)))) {
        return cons(
          xalKindJoin(head(rt), head(rf)),
          ("(if _h : " + pc + " then " + tail(rt) + " else " + tail(rf) + ")")
        );
      } else {
        return null;
      }
    }
  } else if (((al_eq(hd, sym("let")) || al_eq(hd, sym("par-let")) || al_eq(hd, sym("let*"))) &&
    (len_2 >= 2n) &&
    al_truthy(xalProperListP(head(args))))) {
    const seqP = al_eq(hd, sym("let*"));
    return xalLetOkNil(
      (info(xalContractLetBinds(head(args), vt, tsigs, tenv, seqP, null, null, vt)))(),
      (() => {
        const pnames = al_at(info, 0n);
        const vstrs = al_at(info, 1n);
        const vt2 = al_at(info, 2n);
        const rbody = xalContractPrognTerm(tail(args), vt2, tsigs, tenv, expectedK);
        if ((rbody === null)) {
          return null;
        } else if ((al_truthy(seqP) || (pnames === null) || (tail(pnames) === null))) {
          return cons(head(rbody), xalTypedLetStarEmit(pnames, vstrs, tail(rbody)));
        } else {
          return cons(head(rbody), xalEmitParLetTemps(pnames, vstrs, tail(rbody), 0n, null));
        }
      })()
    );
  } else {
    return xalContractTermCall(hd, args, len_2, vt, tsigs, tenv, expectedK, vmap, sop, smap, dmap);
  }
}

/** Resolve a constructor, structure operation, or declared function signature in a contract. */
// local
function xalContractTermCall(hd: unknown, args: unknown, len_2: unknown, vt: unknown, tsigs: unknown, tenv: unknown, expectedK: unknown, vmap: unknown, sop: unknown, smap: unknown, dmap: unknown): unknown {
  if (((!(vmap === null)) && vmap.has(hd))) {
    return xalContractTermAdt(hd, args, len_2, vt, tsigs, tenv, expectedK, vmap, smap, dmap);
  } else if (((!(sop === null)) && sop.has(hd))) {
    return xalContractTermStruct(hd, args, len_2, vt, tsigs, tenv, expectedK, sop, smap, dmap);
  } else if (tsigs.has(hd)) {
    const sig = (tsigs.get(hd) ?? null);
    const rk = al_at(sig, 0n);
    const pks = al_at(sig, 1n);
    const pvlens = al_at(sig, 2n);
    if ((!(al_truthy(xalCallVlensOkP(args, pvlens, vt, tsigs))))) {
      return null;
    } else {
      return xalLetOkNil(
        (ra(xalContractCallArgs(args, pks, vt, tsigs, tenv, null)))(),
        (() => {
          const cname = (xalLeanIdent(hd) + "_typed");
          const astrs = ra;
          return cons(rk, ((astrs === null) ? cname : ("(" + cname + " " + xalJoin(astrs, " ") + ")")));
        })()
      );
    }
  } else {
    return xalT18ExprDispatch(hd, args, len_2, vt, tsigs, tenv, null, expectedK, true);
  }
}

/** Core contract term translator lowering arithmetic, vectors, structs, ADTs, and typed calls into Lean terms. */
export function xalContractTermCore(expr: unknown, vt: unknown, tsigs: unknown, tenv: unknown, expectedK: unknown): unknown {
  if (numberp(expr)) {
    return cons(sym("int"), xalLeanInt(expr));
  } else if (al_eq(expr, true)) {
    return cons(sym("bool"), "true");
  } else if ((expr === null)) {
    if (al_truthy(xalOptKindP(expectedK))) {
      return cons(expectedK, ("(none : " + xalKindLeanType(expectedK) + ")"));
    } else if ((pairp(expectedK) && al_eq(head(expectedK), sym("rlist")))) {
      return cons(expectedK, "AVal.nil");
    } else {
      return cons(sym("bool"), "false");
    }
  } else if (stringp(expr)) {
    return cons(sym("str"), xalLeanBytes(expr));
  } else if ((!(xalT12SymlitName(expr) === null))) {
    return cons(xalT12SymsetKind(expr), ("(AVal.sym " + xalLeanStr(xalT12SymlitName(expr)) + ")"));
  } else if (symbolp(expr)) {
    const k = (vt.get(expr) ?? null);
    if ((!(k === null))) {
      return cons(k, xalContractVar(expr, vt));
    } else {
      const vmap = xalTenvVmap(tenv);
      if (((!(vmap === null)) && vmap.has(expr) && (al_at((vmap.get(expr) ?? null), 2n) === null))) {
        const vi = (vmap.get(expr) ?? null);
        const tname = al_at(vi, 0n);
        const vname = al_at(vi, 1n);
        const tps = al_at(vi, 4n);
        const cname = (xalLeanTypeIdent(tname) + "." + xalLeanVariantIdent(vname));
        if ((tps === null)) {
          return cons([sym("data"), tname, null], cname);
        } else if ((pairp(expectedK) &&
          al_truthy(xalnTagP(expectedK, sym("data"))) &&
          al_eq(head(tail(expectedK)), tname))) {
          return cons(expectedK, ("(" + cname + " : " + xalKindLeanType(expectedK) + ")"));
        } else {
          return null;
        }
      } else {
        return null;
      }
    }
  } else if ((!pairp(expr))) {
    return null;
  } else if ((!symbolp(head(expr)))) {
    return null;
  } else if ((!al_truthy(xalProperListP(expr)))) {
    return null;
  } else {
    const hd = head(expr);
    const args = tail(expr);
    const len_2 = xalProperListLen(args);
    const aop = xalContractArithOp(hd);
    const fxop = xalFxBinIntFn(hd);
    const cop = xalContractCmpPropOp(hd);
    const vmap = xalTenvVmap(tenv);
    const sop = xalTenvSop(tenv);
    const smap = xalTenvSmap(tenv);
    const dmap = xalTenvDmap(tenv);
    if ((!(aop === null))) {
      if ((al_equal(aop, "Int.fdiv") || al_equal(aop, "Int.fmod"))) {
        if (((!(len_2 === 2n)) || (!(al_truthy(xalDivDivisorSafeP(nth(1n, args), vt, null)))))) {
          return null;
        } else {
          return xalLetOkNil(
            (ir(xalIntArgsContract(args, vt, tsigs, tenv, null, null)))(),
            cons(xalIntArithKind(head(ir)), xalIntArithTerm(aop, head(ir), tail(ir)))
          );
        }
      } else if ((len_2 === 0n)) {
        if (al_equal(aop, "+")) {
          return cons(sym("int"), "0");
        } else if (al_equal(aop, "*")) {
          return cons(sym("int"), "1");
        } else {
          return null;
        }
      } else if ((len_2 === 1n)) {
        const r = xalContractTerm(head(args), vt, tsigs, tenv, sym("int"));
        if (((r === null) || (!(al_truthy(xalnTagP(r, sym("int"))) || al_truthy(xalUtdIntP(head(r))))))) {
          return null;
        } else if (al_equal(aop, "-")) {
          return cons(sym("int"), ("(0 - " + tail(r) + ")"));
        } else {
          return r;
        }
      } else {
        return xalLetOkNil(
          (ir(xalIntArgsContract(args, vt, tsigs, tenv, null, null)))(),
          cons(xalIntArithKind(head(ir)), xalIntArithTerm(aop, head(ir), tail(ir)))
        );
      }
    } else if ((!(fxop === null))) {
      if ((!(al_truthy(xalFix61ExprListP(args, vt))))) {
        return null;
      } else if ((al_eq(hd, sym("fx-")) && (len_2 === 1n))) {
        const r = xalContractTerm(head(args), vt, tsigs, tenv, sym("int"));
        if (((r === null) || (!(al_truthy(xalnTagP(r, sym("int"))))))) {
          return null;
        } else {
          return cons(sym("int"), ("(aFxSubInt 0 " + tail(r) + ")"));
        }
      } else if (((al_eq(hd, sym("fx+")) || al_eq(hd, sym("fx*"))) && (len_2 === 1n))) {
        const r = xalContractTerm(head(args), vt, tsigs, tenv, sym("int"));
        if (((r === null) || (!(al_truthy(xalnTagP(r, sym("int"))))))) {
          return null;
        } else {
          return cons(sym("int"), ("(aFxWrap " + tail(r) + ")"));
        }
      } else if (al_truthy(xalFxDivOpP(hd))) {
        if (((!(len_2 === 2n)) || (!(al_truthy(xalDivDivisorSafeP(nth(1n, args), vt, true)))))) {
          return null;
        } else {
          return xalLetOkNil(
            (rs(xalContractTermList(args, vt, tsigs, tenv, sym("int"), null)))(),
            cons(sym("int"), xalFoldLeft(fxop, tail(rs), head(rs)))
          );
        }
      } else if (al_truthy((al_truthy(xalIntBinOnlyOpP(hd)) ? al_bool((len_2 === 2n)) : al_bool((len_2 >= 2n))))) {
        return xalLetOkNil(
          (rs(xalContractTermList(args, vt, tsigs, tenv, sym("int"), null)))(),
          cons(sym("int"), xalFoldLeft(fxop, tail(rs), head(rs)))
        );
      } else {
        return null;
      }
    } else if ((!(cop === null))) {
      const p = xalContractProp(expr, vt, tsigs, tenv);
      if ((p === null)) {
        return null;
      } else {
        return cons(sym("bool"), ("(decide (" + p + "))"));
      }
    } else if ((al_eq(hd, sym("and")) || al_eq(hd, sym("or")) || al_eq(hd, sym("not")))) {
      const p = xalContractProp(expr, vt, tsigs, tenv);
      const ko = (
        al_eq(hd, sym("not"))
          ? cons(true, [sym("bool")])
          : xalContractBoolOperands(args, vt, tsigs, tenv, null)
      );
      if (((p === null) || (head(ko) === null))) {
        return null;
      } else {
        return cons((al_eq(hd, sym("not")) ? sym("bool") : xalAndorKind(hd, tail(ko))), ("(decide (" + p + "))"));
      }
    } else {
      return xalContractTermI64Vectors(hd, args, len_2, vt, tsigs, tenv, expectedK, vmap, sop, smap, dmap);
    }
  }
}

/** Translates a list of contract predicates into Lean `Prop` strings without threading refinements between siblings. */
export function xalContractPropList(args: unknown, vt: unknown, tsigs: unknown, tenv: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return cons(true, reverse(acc));
  } else {
    const p = xalContractProp(head(args), vt, tsigs, tenv);
    if ((p === null)) {
      return cons(null, null);
    } else {
      return xalContractPropList(tail(args), vt, tsigs, tenv, cons(p, acc));
    }
  }
}

/** Translates a conjunction of contract predicates left-to-right, threading earlier facts into `vt` for later conjuncts. */
export function xalContractPropAndList(args: unknown, vt: unknown, tsigs: unknown, tenv: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return cons(true, reverse(acc));
  } else {
    const p = xalContractProp(head(args), vt, tsigs, tenv);
    if ((p === null)) {
      return cons(null, null);
    } else {
      return xalContractPropAndList(tail(args), xalVtAddNzFromPred(head(args), vt), tsigs, tenv, cons(p, acc));
    }
  }
}

/** Emits contract `and` via nested dependent `if _h : ... then ... else False` when later clauses call typed functions. */
export function xalContractPropAndDep(args: unknown, vt: unknown, tsigs: unknown, tenv: unknown): unknown {
  if ((args === null)) {
    return "True";
  } else if ((tail(args) === null)) {
    return xalContractProp(head(args), vt, tsigs, tenv);
  } else {
    const p1 = xalContractProp(head(args), vt, tsigs, tenv);
    if ((p1 === null)) {
      return null;
    } else {
      const vt1 = xalVtAddNzFromPred(head(args), vt);
      const p2 = xalContractPropAndDep(tail(args), vt1, tsigs, tenv);
      if ((p2 === null)) {
        return null;
      } else {
        return ("(if _h : " + p1 + " then " + p2 + " else False)");
      }
    }
  }
}

/** Emits contract `or` via nested dependent `if _h : ... then True else ...` so negated earlier clauses refine later calls. */
export function xalContractPropOrDep(args: unknown, vt: unknown, tsigs: unknown, tenv: unknown): unknown {
  if ((args === null)) {
    return "False";
  } else if ((tail(args) === null)) {
    return xalContractProp(head(args), vt, tsigs, tenv);
  } else {
    const p1 = xalContractProp(head(args), vt, tsigs, tenv);
    if ((p1 === null)) {
      return null;
    } else {
      const vt1 = xalVtAddNzFromPred([sym("not"), head(args)], vt);
      const p2 = xalContractPropOrDep(tail(args), vt1, tsigs, tenv);
      if ((p2 === null)) {
        return null;
      } else {
        return ("(if _h : " + p1 + " then True else " + p2 + ")");
      }
    }
  }
}

/** Translates a boolean contract formula (`requires`/`ensures`) into a Lean 4 `Prop` expression. */
export function xalContractProp(expr: unknown, vt: unknown, tsigs: unknown, tenv: unknown): unknown {
  if (al_eq(expr, true)) {
    return "True";
  } else if ((expr === null)) {
    return "False";
  } else if (symbolp(expr)) {
    const k = (vt.get(expr) ?? null);
    if ((al_eq(k, sym("bool")) || al_eq(k, sym("tbool")))) {
      return (xalContractVar(expr, vt) + " = true");
    } else {
      return null;
    }
  } else if ((!pairp(expr))) {
    return null;
  } else if ((!symbolp(head(expr)))) {
    return null;
  } else if ((!al_truthy(xalProperListP(expr)))) {
    return null;
  } else {
    const hd = head(expr);
    const args = tail(expr);
    const len_2 = xalProperListLen(args);
    const cop = xalContractCmpPropOp(hd);
    if (al_eq(hd, sym("__xal_t18_all"))) {
      return xalT18AllProp(args, vt, tsigs, tenv);
    } else if (al_eq(hd, sym("__xal_t18_rec"))) {
      return xalT18RecProp(args, vt, tsigs, tenv);
    } else if ((al_eq(hd, sym("null")) && (len_2 === 1n))) {
      const r = xalContractTerm(head(args), vt, tsigs, tenv, null);
      if ((r === null)) {
        return null;
      } else if ((pairp(head(r)) && al_eq(head(head(r)), sym("rlist")))) {
        return ("(" + tail(r) + " = AVal.nil)");
      } else if (al_truthy(xalListKindP(head(r)))) {
        return ("(" + tail(r) + ").isEmpty = true");
      } else if (al_truthy(xalOptKindP(head(r)))) {
        return ("(" + tail(r) + ").isNone = true");
      } else {
        return null;
      }
    } else if ((!(cop === null))) {
      if (((!(len_2 === 2n)) ||
        (al_truthy(xalFxCmpOpP(hd)) && (!(al_truthy(xalFix61ExprListP(args, vt))))))) {
        return null;
      } else {
        const r0a = xalContractTerm(nth(0n, args), vt, tsigs, tenv, null);
        const r1 = (
          (!(r0a === null))
            ? xalContractTerm(nth(1n, args), vt, tsigs, tenv, head(r0a))
            : xalContractTerm(nth(1n, args), vt, tsigs, tenv, null)
        );
        const r0 = (
          ((r0a === null) && (!(r1 === null)))
            ? xalContractTerm(nth(0n, args), vt, tsigs, tenv, head(r1))
            : r0a
        );
        if (((!(r0 === null)) &&
          (!(r1 === null)) &&
          al_truthy((
            (al_eq(hd, sym("eq")) || al_eq(hd, sym("equal")))
              ? al_or(
                xalT12SymCmpOkP(head(r0), head(r1)),
                () => (al_equal(head(r0), head(r1)) ? xalComparisonKindP(hd, head(r0), tenv) : null)
              )
              : al_or(
                xalIntOperandPairOkP(head(r0), head(r1), xalFxCmpOpP(hd)),
                () => (al_equal(head(r0), head(r1)) ? xalT21aNtCmpKindP(hd, head(r0), tenv) : null)
              )
          )))) {
          const isFx = xalFxCmpOpP(hd);
          const s0 = (al_truthy(isFx) ? ("(aFxWrap " + tail(r0) + ")") : xalT21aNtCmpTerm(head(r0), tail(r0), tenv));
          const s1 = (al_truthy(isFx) ? ("(aFxWrap " + tail(r1) + ")") : xalT21aNtCmpTerm(head(r1), tail(r1), tenv));
          return (s0 + " " + cop + " " + s1);
        } else {
          return null;
        }
      }
    } else if (((al_eq(hd, sym("let")) || al_eq(hd, sym("par-let")) || al_eq(hd, sym("let*"))) &&
      (len_2 >= 2n) &&
      al_truthy(xalProperListP(head(args))))) {
      const seqP = al_eq(hd, sym("let*"));
      return xalLetOkNil(
        (info(xalContractLetBinds(head(args), vt, tsigs, tenv, seqP, null, null, vt)))(),
        (() => {
          const pnames = al_at(info, 0n);
          const vstrs = al_at(info, 1n);
          const vt2 = al_at(info, 2n);
          const pbody = xalContractPrognProp(tail(args), vt2, tsigs, tenv);
          if ((pbody === null)) {
            return null;
          } else if ((al_truthy(seqP) || (pnames === null) || (tail(pnames) === null))) {
            return xalTypedLetStarEmit(pnames, vstrs, pbody);
          } else {
            return xalEmitParLetTemps(pnames, vstrs, pbody, 0n, null);
          }
        })()
      );
    } else if (al_eq(hd, sym("and"))) {
      if ((len_2 === 0n)) {
        return "True";
      } else if ((len_2 === 1n)) {
        return xalContractProp(head(args), vt, tsigs, tenv);
      } else if (al_truthy(xalExprHasTsigsCallP(tail(args), tsigs))) {
        return xalContractPropAndDep(args, vt, tsigs, tenv);
      } else {
        return xalLetOkNil(
          (ps(xalContractPropAndList(args, vt, tsigs, tenv, null)))(),
          xalFoldInfix("∧", tail(ps), head(ps))
        );
      }
    } else if (al_eq(hd, sym("or"))) {
      if ((len_2 === 0n)) {
        return "False";
      } else if ((len_2 === 1n)) {
        return xalContractProp(head(args), vt, tsigs, tenv);
      } else if (al_truthy(xalExprHasTsigsCallP(tail(args), tsigs))) {
        return xalContractPropOrDep(args, vt, tsigs, tenv);
      } else {
        return xalLetOkNil(
          (ps(xalContractPropList(args, vt, tsigs, tenv, null)))(),
          xalFoldInfix("∨", tail(ps), head(ps))
        );
      }
    } else if (al_eq(hd, sym("not"))) {
      if ((!(len_2 === 1n))) {
        return null;
      } else {
        const p = xalContractProp(head(args), vt, tsigs, tenv);
        if ((p === null)) {
          return null;
        } else {
          return ("(¬ (" + p + "))");
        }
      }
    } else if ((al_eq(hd, sym("if")) && (len_2 === 3n))) {
      const condE = nth(0n, args);
      const ov = xalOptIfVar(condE, vt);
      if ((!(ov === null))) {
        const v = al_at(ov, 0n);
        const ik = al_at(ov, 1n);
        const nullThen = al_at(ov, 2n);
        const lv = xalContractVar(v, vt);
        const eNone = (al_truthy(nullThen) ? nth(1n, args) : nth(2n, args));
        const eSome = (al_truthy(nullThen) ? nth(2n, args) : nth(1n, args));
        const pn = xalContractProp(eNone, vt, tsigs, tenv);
        const ps = xalContractProp(eSome, mapPut(vt, v, ik), tsigs, tenv);
        if (((!(pn === null)) && (!(ps === null)))) {
          return ("(match " + lv + " with | none => " + pn + " | some " + lv + " => " + ps + ")");
        } else {
          return null;
        }
      } else {
        const pc = xalContractProp(condE, vt, tsigs, tenv);
        const vtT = xalVtAddNzFromPred(condE, vt);
        const vtF = xalVtAddNzFromPred([sym("not"), condE], vt);
        const pt = xalContractProp(nth(1n, args), vtT, tsigs, tenv);
        const pf = xalContractProp(nth(2n, args), vtF, tsigs, tenv);
        if (((!(pc === null)) && (!(pt === null)) && (!(pf === null)))) {
          return ("(if _h : " + pc + " then " + pt + " else " + pf + ")");
        } else {
          return null;
        }
      }
    } else {
      const rt = xalContractTerm(expr, vt, tsigs, tenv, sym("bool"));
      if (al_truthy(xalBoolishP(rt))) {
        return (tail(rt) + " = true");
      } else {
        return null;
      }
    }
  }
}

/** Emits `(_h_reqN : Prop)` hypothesis binders for a `<name>_spec` theorem while threading preconditions into `vt`. */
export function xalContractReqParams(reqs: unknown, idx: unknown, vt: unknown, tsigs: unknown, tenv: unknown, acc: unknown): unknown {
  if ((reqs === null)) {
    return cons(true, reverse(acc));
  } else {
    const p = xalContractProp(head(reqs), vt, tsigs, tenv);
    if ((p === null)) {
      return cons(null, null);
    } else {
      return xalContractReqParams(tail(reqs), al_wrap((idx + 1n)), xalVtAddNzFromPred(head(reqs), vt), tsigs, tenv, cons(("(_h_req" + al_str(idx) + " : " + p + ")"), acc));
    }
  }
}

/** Emits auto-discharged `(_h_reqN : Prop := by ...)` precondition binders on recursive/contracted `_typed` functions. */
export function xalRecReqBinders(reqs: unknown, idx: unknown, vt: unknown, tsigs: unknown, tenv: unknown, acc: unknown): unknown {
  if ((reqs === null)) {
    return cons(true, reverse(acc));
  } else {
    const p = xalContractProp(head(reqs), vt, tsigs, tenv);
    if ((p === null)) {
      return cons(null, null);
    } else {
      return xalRecReqBinders(tail(reqs), al_wrap((idx + 1n)), xalVtAddNzFromPred(head(reqs), vt), tsigs, tenv, cons(("(_h_req" + al_str(idx) + " : " + p + " := " + xalT18ReqTac(tenv) + ")"), acc));
    }
  }
}

/** Generates the ordered list of `_h_req0`, `_h_req1`, ... hypothesis names passed to a `_typed` call in its spec theorem. */
export function xalRecReqNames(reqs: unknown, idx: unknown, acc: unknown): unknown {
  if ((reqs === null)) {
    return reverse(acc);
  } else {
    return xalRecReqNames(tail(reqs), al_wrap((idx + 1n)), cons(("_h_req" + al_str(idx)), acc));
  }
}

/** Formats encoded Lean parameter variable names separated by spaces for function application. */
export function xalFmtParamNames(params: unknown, acc: unknown): unknown {
  if ((params === null)) {
    return xalJoin(reverse(acc), " ");
  } else {
    return xalFmtParamNames(tail(params), cons(xalLeanVar(head(params)), acc));
  }
}

/** Iteratively checks whether any expression in a worklist mentions a target symbol (e.g. `result` in `ensures`). */
export function xalExprMentionsSymWork(work: unknown, target: unknown): unknown {
  if ((work === null)) {
    return null;
  } else {
    const cur = head(work);
    const rem = tail(work);
    if (symbolp(cur)) {
      if (al_eq(cur, target)) {
        return true;
      } else {
        return xalExprMentionsSymWork(rem, target);
      }
    } else if (pairp(cur)) {
      return xalExprMentionsSymWork(cons(head(cur), cons(tail(cur), rem)), target);
    } else {
      return xalExprMentionsSymWork(rem, target);
    }
  }
}

/** Collects transitive non-recursive `_typed` callees so non-recursive spec theorems can unfold them via `dsimp only`. */
export function xalCollectTypedCalleesLoop(work: unknown, cg: unknown, nf: unknown, tsigs: unknown, visited: unknown, acc: unknown): unknown {
  if ((work === null)) {
    return reverse(acc);
  } else {
    const cur = head(work);
    const rem = tail(work);
    if (visited.has(cur)) {
      return xalCollectTypedCalleesLoop(rem, cg, nf, tsigs, visited, acc);
    } else {
      const visited1 = mapPut(visited, cur, true);
      const callees = (cg.get(cur) ?? null);
      const work1 = xalAppendFast(callees, rem);
      const acc1 = ((tsigs.has(cur) && (!nf.has(cur))) ? cons((xalLeanIdent(cur) + "_typed"), acc) : acc);
      return xalCollectTypedCalleesLoop(work1, cg, nf, tsigs, visited1, acc1);
    }
  }
}

/** Builds a chain of guarded per-callee `(try unfold <c> at *);` tactic fragments in O(N) time. */
// local
function xalFmtTryUnfoldsLoop(callees: XalStrlist, acc: unknown): string {
  if ((callees === null)) {
    return bytesConcat(reverse(acc));
  } else {
    return xalFmtTryUnfoldsLoop(tail(callees), cons(("(try unfold " + head(callees) + " at *); "), acc));
  }
}

/**
 * Builds a chain of guarded per-callee `(try unfold <c> at *);` tactic fragments.
 * `unfold` in Lean 4 is strict and aborts when any listed identifier is absent from
 * the goal, so we must guard each callee individually (a helper called only inside
 * `(requires ...)` lives in `_h_req*` hypotheses, not the goal; `at *` reaches them).
 */
// local
function xalFmtTryUnfolds(callees: XalStrlist, acc: string): string {
  if ((callees === null)) {
    return acc;
  } else {
    return (acc + xalFmtTryUnfoldsLoop(callees, null));
  }
}

/** Wave-T11 `i64 <: int` widening: reports whether any type in a list is the fix61-ranged `i64`/`fixnum`. */
export function xalAnyI64TypeP(tys: unknown): unknown {
  if ((!pairp(tys))) {
    return null;
  } else if (al_truthy(xalI64TypeP(head(tys)))) {
    return true;
  } else {
    return xalAnyI64TypeP(tail(tys));
  }
}

/** Reports whether any type in a list is the exact arbitrary-precision `int`. */
export function xalAnyIntExactTypeP(tys: unknown): unknown {
  if ((!pairp(tys))) {
    return null;
  } else if (al_truthy(xalIntExactTypeP(head(tys)))) {
    return true;
  } else {
    return xalAnyIntExactTypeP(tail(tys));
  }
}

/**
 * True exactly where a function widens `i64` into an exact `int` position (an `i64` parameter together with
 * an exact `int` parameter or return type), the only signatures that need the widened fix61 range facts.
 */
export function xalWidensI64ToIntP(ptypes: unknown, retTy: unknown): unknown {
  return (
    al_truthy(xalAnyI64TypeP(ptypes))
      ? al_or(xalIntExactTypeP(retTy), () => xalAnyIntExactTypeP(ptypes))
      : null
  );
}

/**
 * Emits `(_h_fix61_N : -2^60 <= x /\ x <= 2^60-1)` hypothesis binders carrying each `i64` parameter's runtime
 * range into a `_spec` theorem, so a value widened to the exact `int` keeps its fix61 bounds.  The runtime
 * `aIn61` parameter guard rejects every out-of-range argument before the body runs, so the hypothesis holds
 * on exactly the runs the partial-correctness statement is about.
 */
export function xalFix61SpecBinders(params: unknown, ptypes: unknown, idx: unknown, acc: unknown): unknown {
  if (((params === null) || (!pairp(ptypes)))) {
    return reverse(acc);
  } else {
    const p = head(params);
    const ty = head(ptypes);
    return xalFix61SpecBinders(tail(params), tail(ptypes), al_wrap((idx + 1n)), (
      al_truthy(xalI64TypeP(ty))
        ? cons(
          ("(_h_fix61_" + al_str(idx) + " : -1152921504606846976 ≤ " + xalLeanVar(p) + " ∧ " + xalLeanVar(p) + " ≤ 1152921504606846975)"),
          acc
        )
        : acc
    ));
  }
}

/** Emits a Lean `<name>_spec` theorem (plus `#print axioms`) proving a function's `ensures` contract under its length, record, and `requires` hypotheses. */
export function xalTryEmitSpecTheorem(lname: unknown, nm: unknown, params: unknown, pkinds: unknown, ptypes: unknown, retTy: unknown, vfacts: unknown, rfacts: unknown, reqs: unknown, ens: unknown, retK: unknown, vt0: unknown, tsigs: unknown, tenv: unknown, cg: unknown, nf: unknown, isRec: unknown, hasReqs: unknown): unknown {
  if ((ens === null)) {
    return "";
  } else {
    const rparams = xalContractReqParams(reqs, 0n, vt0, tsigs, tenv, null);
    if ((head(rparams) === null)) {
      return "";
    } else {
      const resBinder = "__xal_result";
      const letBinder = (al_truthy(xalExprMentionsSymWork(ens, sym("result"))) ? resBinder : "_");
      const vtReq = xalVtAddNzFromPreds(reqs, vt0);
      const vtEns = mapPut(xalVtPutVar(vtReq, sym("result"), retK), 8n, resBinder);
      const epRes = xalContractPropList(ens, vtEns, tsigs, tenv, null);
      if ((head(epRes) === null)) {
        return "";
      } else {
        const eprops = tail(epRes);
        const ensProp = ((tail(eprops) === null) ? head(eprops) : xalFoldInfix("∧", tail(eprops), head(eprops)));
        const tpstr = xalFmtTypedParamsLoop(params, pkinds, null);
        const vlstrs = xalVlenSpecBinders(vfacts, 0n, null);
        const rcstrs = xalT18RecSpecBinders(rfacts, 0n, null);
        const fixstrs = (
          (al_truthy(xalWidensI64ToIntP(ptypes, retTy)) ||
            al_truthy(xalT18NeedsFix61P(ptypes, retTy, xalTenvRmap(tenv))))
            ? xalFix61SpecBinders(params, ptypes, 0n, null)
            : null
        );
        const rstrs = xalAppendFast(vlstrs, xalAppendFast(rcstrs, xalAppendFast(tail(rparams), fixstrs)));
        const allBinders = ((rstrs === null) ? tpstr : ((al_len(tpstr) === 0n) ? xalJoin(rstrs, " ") : (tpstr + " " + xalJoin(rstrs, " "))));
        const pnames = xalFmtParamNames(params, null);
        const vlnames = xalVlenArgNames(vfacts, 0n, null);
        const rcnames = xalT18RecArgNames(rfacts, 0n, null);
        const reqnames = (al_truthy(hasReqs) ? xalRecReqNames(reqs, 0n, null) : null);
        const rnames = xalJoin(xalAppendFast(vlnames, xalAppendFast(rcnames, reqnames)), " ");
        const callArgs = (((al_len(pnames) === 0n) && (al_len(rnames) === 0n)) ? "" : ((al_len(pnames) === 0n) ? rnames : ((al_len(rnames) === 0n) ? pnames : (pnames + " " + rnames))));
        const callRhs = ((al_len(callArgs) === 0n) ? (lname + "_typed") : (lname + "_typed " + callArgs));
        const sigBinders = ((al_len(allBinders) === 0n) ? "" : (" " + allBinders));
        const unfoldCallees = (
          (al_truthy(isRec) || (cg === null))
            ? [(lname + "_typed")]
            : (() => {
              const cExtra = xalCollectCallsLoop(xalAppendFast(reqs, ens), tsigs, null);
              return xalCollectTypedCalleesLoop(xalAppendFast((cg.get(nm) ?? null), cExtra), cg, nf, tsigs, mapPut(new Map(), nm, true), [(lname + "_typed")]);
            })()
        );
        const gargs = xalT18GrindArgs(tenv);
        const proofTac = (
          al_truthy(isRec)
            ? ("  fun_induction " + callRhs + " <;> (try simp_all +zetaDelta) <;>\n" + "    (repeat (first | rfl | omega | apply And.intro | (split <;> try dsimp only) | simp_all +zetaDelta | (simp only [Int.fdiv_eq_ediv, Int.fmod_eq_emod]; omega) | (apply Int.mul_pos <;> omega) | (apply Int.mul_nonneg <;> omega) | decide | grind [" + gargs + "]));\n" + "    all_goals (try omega); all_goals (try (simp_all +zetaDelta; omega)); all_goals (try decide); all_goals (try grind [" + gargs + "])\n")
            : ("  " + xalFmtTryUnfolds(unfoldCallees, "") + "\n" + "    first\n" + "    | rfl\n" + "    | omega\n" + "    | (simp only [aFxWrap, aFxModVal, aFxHalf] at *; omega)\n" + "    | (simp only [aFxWrap, aFxModVal, aFxHalf]; decide)\n" + "    | grind (splits := 32)\n" + "    | grind [" + gargs + "]\n" + "    | (dsimp only; grind [aFxWrap_of_bounds, aFxWrap_aFxMulInt, aFxWrap_aFxAddInt, aFxWrap_aFxSubInt, aFxWrap_aFxDivInt, aFxAddInt, aFxSubInt, aFxMulInt_of_small])\n" + "    | ((repeat (first | rfl | omega | apply And.intro | (split <;> try dsimp only) | simp_all | (simp only [Int.fdiv_eq_ediv, Int.fmod_eq_emod]; omega) | (apply Int.mul_pos <;> omega) | (apply Int.mul_nonneg <;> omega) | decide | grind [" + gargs + "]));\n" + "       all_goals (try omega); all_goals (try (simp_all; omega)); all_goals (try decide); all_goals (try grind [" + gargs + "]))\n")
        );
        return ("set_option linter.unusedSimpArgs false in\n" + "theorem " + lname + "_spec" + sigBinders + " :\n" + "    let " + letBinder + " := " + callRhs + "\n" + "    " + ensProp + " := by\n" + proofTac + "#print axioms " + lname + "_spec\n\n");
      }
    }
  }
}

/** Emits a `@[simp] private theorem __xal_vlen_<name>` recording the exact return length of a non-recursive length-indexed vector helper. */
// local
function xalTryEmitVlenTheorem(lname: unknown, nm: unknown, params: unknown, pkinds: unknown, vfacts: unknown, reqs: unknown, retVlen: unknown, vt0: unknown, tsigs: unknown, tenv: unknown, cg: unknown, nf: unknown, hasReqs: unknown): unknown {
  const rparams = xalContractReqParams(reqs, 0n, vt0, tsigs, tenv, null);
  if ((head(rparams) === null)) {
    return "";
  } else {
    const tpstr = xalFmtTypedParamsLoop(params, pkinds, null);
    const vlstrs = xalVlenSpecBinders(vfacts, 0n, null);
    const rstrs = xalAppendFast(vlstrs, tail(rparams));
    const allBinders = ((rstrs === null) ? tpstr : ((al_len(tpstr) === 0n) ? xalJoin(rstrs, " ") : (tpstr + " " + xalJoin(rstrs, " "))));
    const pnames = xalFmtParamNames(params, null);
    const vlnames = xalVlenArgNames(vfacts, 0n, null);
    const reqnames = (al_truthy(hasReqs) ? xalRecReqNames(reqs, 0n, null) : null);
    const rnames = xalJoin(xalAppendFast(vlnames, reqnames), " ");
    const callArgs = (((al_len(pnames) === 0n) && (al_len(rnames) === 0n)) ? "" : ((al_len(pnames) === 0n) ? rnames : ((al_len(rnames) === 0n) ? pnames : (pnames + " " + rnames))));
    const callRhs = ((al_len(callArgs) === 0n) ? (lname + "_typed") : (lname + "_typed " + callArgs));
    const sigBinders = ((al_len(allBinders) === 0n) ? "" : (" " + allBinders));
    const unfoldCallees = (
      (cg === null)
        ? [(lname + "_typed")]
        : xalCollectTypedCalleesLoop((cg.get(nm) ?? null), cg, nf, tsigs, mapPut(new Map(), nm, true), [(lname + "_typed")])
    );
    return ("set_option linter.unusedSimpArgs false in\n" + "@[simp] private theorem __xal_vlen_" + lname + sigBinders + " :\n" + "    (" + callRhs + ").length = " + al_str(retVlen) + " := by\n" + "  dsimp only [" + xalJoin(unfoldCallees, ", ") + "]; repeat (first | rfl | (split <;> try dsimp only) | omega | simp_all)\n\n");
  }
}

/** Translates a single `decreases` expression into a Lean well-founded termination measure (`.toNat` or `sizeOf`). */
export function xalDecAtom(expr: unknown, vt: unknown, tsigs: unknown, tenv: unknown): unknown {
  const r = xalTypedExpr(expr, vt, tsigs, tenv, null, null);
  if ((r === null)) {
    return null;
  } else {
    const k = head(r);
    const s = tail(r);
    if (al_eq(k, sym("int"))) {
      if (numberp(expr)) {
        return ("Int.toNat " + s);
      } else {
        return (s + ".toNat");
      }
    } else if ((al_eq(k, sym("i64vec")) ||
      al_eq(k, sym("i32vec")) ||
      al_eq(k, sym("u8vec")) ||
      al_eq(k, sym("f32vec")) ||
      al_eq(k, sym("f64vec")) ||
      al_eq(k, sym("bvec")) ||
      al_truthy(xalListKindP(k)) ||
      (pairp(k) && al_truthy(xalnTagP(k, sym("data")))))) {
      return ("sizeOf " + s);
    } else {
      return null;
    }
  }
}

/** `(>= m 0)` obligations for every int-kinded `decreases` measure (list/vector/ADT sizes are never negative). */
export function xalDecNonnegObligations(decs: unknown, vt: unknown, tsigs: unknown, tenv: unknown, acc: unknown): unknown {
  if ((decs === null)) {
    return reverse(acc);
  } else {
    const r = xalTypedExpr(head(decs), vt, tsigs, tenv, null, null);
    return xalDecNonnegObligations(tail(decs), vt, tsigs, tenv, (((!(r === null)) && al_eq(head(r), sym("int"))) ? cons([sym(">="), head(decs), 0n], acc) : acc));
  }
}

/** Translates all expressions in a `(decreases ...)` clause into Lean termination measure components. */
export function xalDecList(decs: unknown, vt: unknown, tsigs: unknown, tenv: unknown, acc: unknown): unknown {
  if ((decs === null)) {
    return cons(true, reverse(acc));
  } else {
    const a = xalDecAtom(head(decs), vt, tsigs, tenv);
    if ((a === null)) {
      return cons(null, null);
    } else {
      return xalDecList(tail(decs), vt, tsigs, tenv, cons(a, acc));
    }
  }
}

/** Emits Lean `termination_by` and `decreasing_by` clauses from a function's `decreases` measure expressions. */
export function xalEmitTerminationBy(decs: unknown, vt: unknown, tsigs: unknown, tenv: unknown): unknown {
  return xalLetOkNil(
    (ms(xalDecList(decs, vt, tsigs, tenv, null)))(),
    (
      (ms === null)
        ? null
        : (() => {
          const meas = ((tail(ms) === null) ? head(ms) : ("(" + xalJoin(ms, ", ") + ")"));
          return ("\ntermination_by " + meas + "\ndecreasing_by all_goals (try simp_wf); first | omega | simp_all | (simp_all; omega)");
        })()
    )
  );
}

/** Checks whether any parameter has an inductive `data` type, enabling structural recursion without `decreases`. */
export function xalHasDataParamP(pkinds: unknown): unknown {
  if ((pkinds === null)) {
    return null;
  } else {
    const k = head(pkinds);
    if ((pairp(k) && al_truthy(xalnTagP(k, sym("data"))))) {
      return true;
    } else {
      return xalHasDataParamP(tail(pkinds));
    }
  }
}

/** Removes a list of shadowed type-parameter symbols from a struct/data declaration map. */
export function xalMapDelSyms(m: unknown, syms: unknown): unknown {
  if (((syms === null) || (m === null))) {
    return m;
  } else {
    return xalMapDelSyms((m.has(head(syms)) ? mapDel(m, head(syms)) : m), tail(syms));
  }
}

/** Extracts a `{fn-sym -> (ret-len . param-vlens)}` map from `tsigs` for return-length propagation in `vt` key 14. */
// local
function xalTsigsRetVlensLoop(ks: unknown, tsigs: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    const sig = (tsigs.get(k) ?? null);
    const vl = al_at(sig, 3n);
    return xalTsigsRetVlensLoop(tail(ks), tsigs, ((vl === null) ? acc : mapPut(acc, k, cons(vl, al_at(sig, 2n)))));
  }
}

/**
 * Extracts the set of `tsigs` functions declared to return `i64` for `vt` key 15: their results are runtime
 * range-guarded fixnums, so an `fx*` operand may be a call to one.  A function declared `-> int` shares the
 * `'int` KIND but returns an EXACT integer with no 61-bit guard, so entry 4 of its signature marks it exact
 * and it is excluded here.
 */
// local
function xalTsigsFix61FnsLoop(ks: unknown, tsigs: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    const sig = (tsigs.get(k) ?? null);
    return xalTsigsFix61FnsLoop(tail(ks), tsigs, (
      (al_eq(al_at(sig, 0n), sym("int")) && (!al_truthy(xalTsigRetExactP(sig))))
        ? mapPut(acc, k, true)
        : acc
    ));
  }
}

/** True when a `tsigs` entry records an exact arbitrary-precision `int` return type. */
// local
function xalTsigRetExactP(sig: unknown): unknown {
  return (al_bool((al_len(sig) >= 5n)) && al_bool((!(al_at(sig, 4n) === null))));
}

/** Build the `(fn-vlens . fn-fix61)` incremental cache once from an existing `tsigs` map. */
// local
function xalTsigsMakeCache(tsigs: unknown): unknown {
  if (((tsigs === null) || (al_len(tsigs) === 0n))) {
    return cons(new Map(), new Map());
  } else {
    const ks = mapKeys(tsigs);
    return cons(xalTsigsRetVlensLoop(ks, tsigs, new Map()), xalTsigsFix61FnsLoop(ks, tsigs, new Map()));
  }
}

/** Update the `(fn-vlens . fn-fix61)` cache in O(1) when one new typed signature is registered. */
// local
function xalTsigsCacheAdd(cache: unknown, nm: unknown, sig: unknown): unknown {
  const vl = al_at(sig, 3n);
  const vlens = ((vl === null) ? head(cache) : mapPut(head(cache), nm, cons(vl, al_at(sig, 2n))));
  const fix61 = (
    (al_eq(al_at(sig, 0n), sym("int")) && (!al_truthy(xalTsigRetExactP(sig))))
      ? mapPut(tail(cache), nm, true)
      : tail(cache)
  );
  return cons(vlens, fix61);
}

/** Emits a native `<name>_typed` companion using pre-indexed `tcache = (fn-vlens . fn-fix61)` in O(1) per defun. */
// local
function xalTryEmitTypedDefunC(d: unknown, tsigs: unknown, tcache: unknown, tenv: unknown, cg: unknown, nf: unknown, isRec: unknown, inMutual: unknown): unknown {
  const nm = al_at(d, 0n);
  const lname = xalLeanIdent(nm);
  const params = al_at(d, 1n);
  const body = al_at(d, 2n);
  const ptypes = al_at(d, 3n);
  const retTy = al_at(d, 4n);
  const reqs = al_at(d, 6n);
  const ens = al_at(d, 7n);
  const decs = al_at(d, 8n);
  const fnTparams = al_at(d, 12n);
  const hasEns = al_bool((!(ens === null)));
  const hasContract = ((!(reqs === null)) ? true : (al_truthy(hasEns) ? hasEns : al_bool((!(decs === null)))));
  const failMsg = ("Lean verify error: cannot extract contract for " + al_str(nm));
  const smap = xalMapDelSyms(xalTenvSmap(tenv), fnTparams);
  const dmap = xalMapDelSyms(xalTenvDmap(tenv), fnTparams);
  const tenv1 = (
    (fnTparams === null)
      ? tenv
      : [smap, dmap, xalTenvVmap(tenv), xalTenvSop(tenv), null, xalTenvRmap(tenv)]
  );
  const retK = (((!(fnTparams === null)) && (!al_truthy(hasContract))) ? null : xalTypeKind(retTy, smap, dmap));
  if (((retK === null) || (body === null) || (al_truthy(isRec) && al_truthy(inMutual)))) {
    if (al_truthy(hasContract)) {
      return [null, failMsg, tsigs];
    } else {
      return [true, "", tsigs];
    }
  } else {
    const pksRes = xalTypedParamKinds(ptypes, smap, dmap, null);
    if ((head(pksRes) === null)) {
      if (al_truthy(hasContract)) {
        return [null, failMsg, tsigs];
      } else {
        return [true, "", tsigs];
      }
    } else {
      const pkinds = tail(pksRes);
      const recOk = ((!al_truthy(isRec)) ? true : ((!(decs === null)) ? true : xalHasDataParamP(pkinds)));
      if ((!al_truthy(recOk))) {
        if (al_truthy(hasContract)) {
          return [null, failMsg, tsigs];
        } else {
          return [true, "", tsigs];
        }
      } else {
        const allowBig = (
          pairp(retK)
            ? (al_truthy(xalnTagP(retK, sym("struct"))) ? al_bool((!al_truthy(xalMvAllI64P(ptypes)))) : null)
            : null
        );
        const vfacts = xalVlenParamFacts(params, ptypes, null);
        const rfacts = xalT18RecParamFacts(params, ptypes, xalTenvRmap(tenv1), null);
        const paramVlens = xalParamVlensList(ptypes, null);
        const retVlen = xalPackedVecTypeLen(retTy);
        const fnVlens = ((tcache === null) ? new Map() : head(tcache));
        const fnFix61 = (((tcache === null) || (!(allowBig === null))) ? new Map() : tail(tcache));
        const vt0a = xalVtMarkVlenParams(vfacts, xalTypedBindVars(params, pkinds, ptypes, new Map(), allowBig));
        const vt0b = ((al_len(fnVlens) === 0n) ? vt0a : mapPut(vt0a, 14n, fnVlens));
        const vt0 = ((al_len(fnFix61) === 0n) ? vt0b : mapPut(vt0b, 15n, fnFix61));
        const hasReqs = al_bool((!(reqs === null)));
        const rrRes = (al_truthy(hasReqs) ? xalRecReqBinders(reqs, 0n, vt0, tsigs, tenv1, null) : cons(true, null));
        if ((head(rrRes) === null)) {
          if (al_truthy(hasContract)) {
            return [null, failMsg, tsigs];
          } else {
            return [true, "", tsigs];
          }
        } else {
          const vt = xalVtAddNzFromPreds(reqs, vt0);
          const tsigsBody = mapPut(tsigs, nm, [retK, pkinds, paramVlens, retVlen, xalIntExactTypeP(retTy)]);
          const bres = xalTypedProgn(body, vt, tsigsBody, tenv1, retK);
          if (((bres === null) ||
            (!(al_truthy(xalKindBoundaryOkP(head(bres), retK, null)))) ||
            ((!(retVlen === null)) && (!(al_equal(xalPrognExactVecLen(body, vt, tsigsBody), retVlen)))))) {
            if (al_truthy(hasContract)) {
              return [null, failMsg, tsigs];
            } else {
              return [true, "", tsigs];
            }
          } else {
            const measure = ((decs === null) ? "" : xalEmitTerminationBy(decs, vt, tsigsBody, tenv1));
            const termStr = (al_truthy(isRec) ? measure : "");
            if ((measure === null)) {
              if (al_truthy(hasContract)) {
                return [null, failMsg, tsigs];
              } else {
                return [true, "", tsigs];
              }
            } else {
              const tpstr = xalFmtTypedParamsLoop(params, pkinds, null);
              const vlstrs = xalVlenTypedBinders(vfacts, 0n, null);
              const rcstrs = xalT18RecTypedBinders(rfacts, 0n, tenv1, null);
              const rrstrs = xalAppendFast(vlstrs, xalAppendFast(rcstrs, tail(rrRes)));
              const allPstr = ((rrstrs === null) ? tpstr : ((al_len(tpstr) === 0n) ? xalJoin(rrstrs, " ") : (tpstr + " " + xalJoin(rrstrs, " "))));
              const rstr = xalKindLeanType(retK);
              const emitBody = tail(bres);
              const mens = xalDecNonnegObligations(decs, vt0, tsigsBody, tenv1, null);
              const specEns = xalAppendFast(ens, mens);
              const singleInv = (
                (mens === null)
                  ? (
                    (xalProperListLen(ens) === 1n)
                      ? (pairp(head(ens)) ? xalT18ContractHeadP(head(head(ens))) : null)
                      : null
                  )
                  : null
              );
              const invThm = (
                ((!al_truthy(isRec)) &&
                  (!(al_truthy(xalStrContainsP(emitBody, "aVecSetChecked")))) &&
                  (!(al_truthy(xalStrContainsP(emitBody, "aMapPutChecked")))) &&
                  (!al_truthy(xalT21cCheckedBodyP(emitBody))))
                  ? xalT18EmitInvTheorem(
                    lname,
                    params,
                    pkinds,
                    ptypes,
                    retTy,
                    retK,
                    vfacts,
                    rfacts,
                    reqs,
                    vt0,
                    tsigsBody,
                    tenv1,
                    hasReqs,
                    singleInv
                  )
                  : ""
              );
              const tsimpAttr = (
                ((!al_truthy(isRec)) &&
                  (al_len(emitBody) < 512n) &&
                  (al_len(invThm) === 0n) &&
                  (!(al_truthy(xalStrContainsP(emitBody, "aVecSetChecked")))) &&
                  (!(al_truthy(xalStrContainsP(emitBody, "aMapPutChecked")))) &&
                  (!al_truthy(xalT21cCheckedBodyP(emitBody))))
                  ? "@[simp] "
                  : ""
              );
              const tdef = (
                (al_len(allPstr) === 0n)
                  ? (tsimpAttr + "def " + lname + "_typed : " + rstr + " :=\n  " + emitBody + termStr + "\n\n")
                  : (tsimpAttr + "def " + lname + "_typed " + allPstr + " : " + rstr + " :=\n  " + emitBody + termStr + "\n\n")
              );
              const vlenThm = (
                ((!al_truthy(isRec)) && (!al_truthy(hasReqs)) && (!(retVlen === null)))
                  ? xalTryEmitVlenTheorem(lname, nm, params, pkinds, vfacts, reqs, retVlen, vt0, tsigsBody, tenv1, cg, nf, hasReqs)
                  : ""
              );
              const specThm = xalTryEmitSpecTheorem(lname, nm, params, pkinds, ptypes, retTy, vfacts, rfacts, reqs, specEns, retK, vt0, tsigsBody, tenv1, cg, nf, isRec, hasReqs);
              const tsigsOut = (
                ((!(retVlen === null)) && (al_len(vlenThm) === 0n))
                  ? mapPut(tsigs, nm, [retK, pkinds, paramVlens, null])
                  : tsigsBody
              );
              if (((!(specEns === null)) && (al_len(specThm) === 0n))) {
                return [null, failMsg, tsigs];
              } else {
                return [true, (tdef + vlenThm + specThm + invThm), tsigsOut];
              }
            }
          }
        }
      }
    }
  }
}

/** Emits a native `<name>_typed` companion (and optional `<name>_spec` theorem); fails closed if a contracted fn cannot lower. */
export function xalTryEmitTypedDefun(d: unknown, tsigs: unknown, tenv: unknown, cg: unknown, nf: unknown, isRec: unknown, inMutual: unknown): unknown {
  return xalTryEmitTypedDefunC(d, tsigs, xalTsigsMakeCache(tsigs), tenv, cg, nf, isRec, inMutual);
}

/** Attaches (or clears) a declaration's generic type-parameter list in `tenv` so only in-scope type params skip guards. */
export function xalTenvWithTparams(tenv: unknown, tps: unknown): unknown {
  if ((tenv === null)) {
    return null;
  } else {
    return [al_at(tenv, 0n), al_at(tenv, 1n), al_at(tenv, 2n), al_at(tenv, 3n), tps, xalTenvRmap(tenv)];
  }
}

/** Emits a non-recursive `AVal` function plus optional `_int`, `_typed`, and `_spec` companions using cached `tcache`. */
// local
function xalEmitNonfuelDefunC(d: unknown, nf: unknown, tsigs: unknown, tcache: unknown, tenv: unknown, cg: unknown): unknown {
  const tres = xalTryEmitTypedDefunC(d, tsigs, tcache, tenv, cg, nf, null, null);
  if ((al_at(tres, 0n) === null)) {
    return tres;
  } else {
    const nm = al_at(d, 0n);
    const lname = xalLeanIdent(nm);
    const params = al_at(d, 1n);
    const body = al_at(d, 2n);
    const smap = xalTenvSmap(tenv);
    const dmap = xalTenvDmap(tenv);
    const tenvFn = xalTenvWithTparams(tenv, al_at(d, 12n));
    const doc = xalEmitDefunDoc(d, smap, dmap);
    const pstr = xalFmtParamsLoop(params, "AVal", null);
    const bstr = xalFnI64Guard(d, xalEmitProgn(body, nf, null, tenvFn, params), tenvFn);
    const head_2 = (doc + (
      (al_len(pstr) === 0n)
        ? ("def " + lname + " : AVal :=\n  " + bstr + "\n\n")
        : ("def " + lname + " " + pstr + " : AVal :=\n  " + bstr + "\n\n")
    ));
    const ihead = (
      al_truthy(xalDefunPureIntP(d))
        ? (() => {
          const ipstr = xalFmtParamsLoop(params, "Int", null);
          const ibstr = xalEmitIntExpr(head(body));
          if ((al_len(ipstr) === 0n)) {
            return ("def " + lname + "_int : Int :=\n  " + ibstr + "\n\n");
          } else {
            return ("def " + lname + "_int " + ipstr + " : Int :=\n  " + ibstr + "\n\n");
          }
        })()
        : ""
    );
    return [true, (head_2 + ihead + al_at(tres, 1n)), al_at(tres, 2n)];
  }
}

/** Emits a non-recursive `AVal` function (with AOT-faithful guards) plus optional `_int`, `_typed`, and `_spec` companions. */
export function xalEmitNonfuelDefun(d: unknown, nf: unknown, tsigs: unknown, tenv: unknown, cg: unknown): unknown {
  return xalEmitNonfuelDefunC(d, nf, tsigs, xalTsigsMakeCache(tsigs), tenv, cg);
}

/** Emits a fuel-indexed recursive `AVal` function matching `fuel` (`0 => AVal.nil | fuel + 1 => ...`) for a `mutual` block. */
export function xalEmitMutualDefun(d: unknown, nf: unknown, tenv: unknown): unknown {
  const nm = al_at(d, 0n);
  const lname = xalLeanIdent(nm);
  const params = al_at(d, 1n);
  const body = al_at(d, 2n);
  const smap = xalTenvSmap(tenv);
  const dmap = xalTenvDmap(tenv);
  const tenvFn = xalTenvWithTparams(tenv, al_at(d, 12n));
  const doc = xalEmitDefunDoc(d, smap, dmap);
  const pstr = xalFmtParamsLoop(params, "AVal", null);
  const bstr = xalFnI64Guard(d, xalEmitProgn(body, nf, null, tenvFn, params), tenvFn);
  const sig = ((al_len(pstr) === 0n) ? "(fuel : Nat)" : ("(fuel : Nat) " + pstr));
  return (doc + "def " + lname + " " + sig + " : AVal :=\n" + "  match fuel with\n" + "  | 0 => AVal.nil\n" + "  | fuel + 1 =>\n" + "    " + bstr + "\n\n");
}

/** Emits a non-cyclic `AVal` wrapper function that forwards `(fuel : Nat)` to recursive callees without decrementing it. */
export function xalEmitWrapperDefun(d: unknown, nf: unknown, tenv: unknown): unknown {
  const nm = al_at(d, 0n);
  const lname = xalLeanIdent(nm);
  const params = al_at(d, 1n);
  const body = al_at(d, 2n);
  const smap = xalTenvSmap(tenv);
  const dmap = xalTenvDmap(tenv);
  const tenvFn = xalTenvWithTparams(tenv, al_at(d, 12n));
  const doc = xalEmitDefunDoc(d, smap, dmap);
  const pstr = xalFmtParamsLoop(params, "AVal", null);
  const bstr = xalFnI64Guard(d, xalEmitProgn(body, nf, null, tenvFn, params), tenvFn);
  const sig = ((al_len(pstr) === 0n) ? "(fuel : Nat)" : ("(fuel : Nat) " + pstr));
  return (doc + "def " + lname + " " + sig + " : AVal :=\n  " + bstr + "\n\n");
}

/** Emit one non-fuel Lean definition inside a scratch arena using cached `tcache`. */
// local
function xalEmitNonfuelDefunArenaC(d: unknown, nf: unknown, tsigs: unknown, tcache: unknown, tenv: unknown, cg: unknown): unknown {
  {
    // with-arena
    const res = xalEmitNonfuelDefunC(d, nf, tsigs, tcache, tenv, cg);
    if ((al_at(res, 0n) === null)) {
      return [null, al_at(res, 1n), null];
    } else {
      const nm = al_at(d, 0n);
      const ts2 = al_at(res, 2n);
      const sig = (((!(al_eq(ts2, tsigs))) && ts2.has(nm)) ? cons(nm, (ts2.get(nm) ?? null)) : null);
      return [true, al_at(res, 1n), sig];
    }
  }
}

/** Emit one non-fuel Lean definition inside a scratch arena and return its Lean text plus any newly registered typed signature entry. */
export function xalEmitNonfuelDefunArena(d: unknown, nf: unknown, tsigs: unknown, tenv: unknown, cg: unknown): unknown {
  return xalEmitNonfuelDefunArenaC(d, nf, tsigs, xalTsigsMakeCache(tsigs), tenv, cg);
}

/** Thread `tcache` across non-fuel defuns so `fn-vlens` and `fn-fix61` update in O(1) per defun. */
// local
function xalEmitNonfuelDefunsLoopC(defuns: unknown, nf: unknown, tsigs: unknown, tcache: unknown, tenv: unknown, cg: unknown, acc: unknown): unknown {
  if ((defuns === null)) {
    return [true, bytesConcat(reverse(acc)), tsigs];
  } else {
    const res = xalEmitNonfuelDefunArenaC(head(defuns), nf, tsigs, tcache, tenv, cg);
    if ((al_at(res, 0n) === null)) {
      return [null, al_at(res, 1n), tsigs];
    } else {
      const sig = al_at(res, 2n);
      const tsigs2 = ((sig === null) ? tsigs : mapPut(tsigs, head(sig), tail(sig)));
      const tcache2 = ((sig === null) ? tcache : xalTsigsCacheAdd(tcache, head(sig), tail(sig)));
      return xalEmitNonfuelDefunsLoopC(tail(defuns), nf, tsigs2, tcache2, tenv, cg, cons(al_at(res, 1n), acc));
    }
  }
}

/** Emits all acyclic non-fuel definitions in topological order while accumulating typed signatures in `tsigs`. */
export function xalEmitNonfuelDefunsLoop(defuns: unknown, nf: unknown, tsigs: unknown, tenv: unknown, cg: unknown, acc: unknown): unknown {
  return xalEmitNonfuelDefunsLoopC(defuns, nf, tsigs, xalTsigsMakeCache(tsigs), tenv, cg, acc);
}

/** Emits either a mutual-block (`kind=2`) or wrapper-block list of fuel-indexed `AVal` functions. */
export function xalEmitDefunsLoop(defuns: unknown, kind: unknown, nf: unknown, tenv: unknown, acc: unknown): unknown {
  if ((defuns === null)) {
    return bytesConcat(reverse(acc));
  } else {
    const s = (() => {
      switch (kind) {
        case 2n:
        {
          return xalEmitMutualDefun(head(defuns), nf, tenv);
        }
        default:
        {
          return xalEmitWrapperDefun(head(defuns), nf, tenv);
        }
      }
    })();
    return xalEmitDefunsLoop(tail(defuns), kind, nf, tenv, cons(s, acc));
  }
}

/** Attempt typed Lean emission for a recursive or mutual function inside a scratch arena using cached `tcache`. */
// local
function xalEmitRecTypedArenaC(d: unknown, cyc: unknown, cg: unknown, nf: unknown, tsigs: unknown, tcache: unknown, tenv: unknown): unknown {
  {
    // with-arena
    const nm = al_at(d, 0n);
    const isRec = al_bool(cyc.has(nm));
    const inMut = al_eq((cyc.get(nm) ?? null), sym("mutual"));
    const res = xalTryEmitTypedDefunC(d, tsigs, tcache, tenv, cg, nf, isRec, inMut);
    if ((al_at(res, 0n) === null)) {
      return [null, al_at(res, 1n), null];
    } else {
      const ts2 = al_at(res, 2n);
      const sig = (((!(al_eq(ts2, tsigs))) && ts2.has(nm)) ? cons(nm, (ts2.get(nm) ?? null)) : null);
      return [true, al_at(res, 1n), sig];
    }
  }
}

/** Attempt typed Lean emission for a recursive or mutual function inside a scratch arena, returning its Lean text and newly registered signature if accepted. */
export function xalEmitRecTypedArena(d: unknown, cyc: unknown, cg: unknown, nf: unknown, tsigs: unknown, tenv: unknown): unknown {
  return xalEmitRecTypedArenaC(d, cyc, cg, nf, tsigs, xalTsigsMakeCache(tsigs), tenv);
}

/** Thread `tcache` across fuel-indexed defuns so `fn-vlens` and `fn-fix61` update in O(1) per defun. */
// local
function xalEmitRecTypedLoopC(defuns: unknown, cyc: unknown, cg: unknown, nf: unknown, tsigs: unknown, tcache: unknown, tenv: unknown, acc: unknown): unknown {
  if ((defuns === null)) {
    return [true, bytesConcat(reverse(acc)), tsigs];
  } else {
    const res = xalEmitRecTypedArenaC(head(defuns), cyc, cg, nf, tsigs, tcache, tenv);
    if ((al_at(res, 0n) === null)) {
      return [null, al_at(res, 1n), tsigs];
    } else {
      const sig = al_at(res, 2n);
      const tsigs2 = ((sig === null) ? tsigs : mapPut(tsigs, head(sig), tail(sig)));
      const tcache2 = ((sig === null) ? tcache : xalTsigsCacheAdd(tcache, head(sig), tail(sig)));
      return xalEmitRecTypedLoopC(tail(defuns), cyc, cg, nf, tsigs2, tcache2, tenv, cons(al_at(res, 1n), acc));
    }
  }
}

/** Attempts to emit native `_typed` companions and `_spec` theorems for fuel-indexed functions (via `decreases` or structural ADT). */
export function xalEmitRecTypedLoop(defuns: unknown, cyc: unknown, cg: unknown, nf: unknown, tsigs: unknown, tenv: unknown, acc: unknown): unknown {
  return xalEmitRecTypedLoopC(defuns, cyc, cg, nf, tsigs, xalTsigsMakeCache(tsigs), tenv, acc);
}

/**
 * Law / verify-theorem emission
 * Checks whether both sides of a `law`/`verify-theorem` stay within pure-Int arithmetic to select `Int` vs `AVal` binders.
 */
export function xalLawIsIntP(vars: unknown, lhs: unknown, rhs: unknown): unknown {
  return (al_truthy(xalPureIntExprP(lhs, vars)) ? xalPureIntExprP(rhs, vars) : null);
}

/** Collects transitive non-fuel user-defined function names called by a law so Lean's `simp` can unfold them safely. */
export function xalLawCalleesBfs(work: unknown, cg: unknown, nf: unknown, seen: unknown, acc: unknown): unknown {
  if ((work === null)) {
    return reverse(acc);
  } else {
    const fn = head(work);
    const rem = tail(work);
    if ((seen.has(fn) || nf.has(fn))) {
      return xalLawCalleesBfs(rem, cg, nf, seen, acc);
    } else {
      const next = (cg.get(fn) ?? null);
      return xalLawCalleesBfs(xalRevAppend(next, rem), cg, nf, mapPut(seen, fn, true), cons(xalLeanIdent(fn), acc));
    }
  }
}

/** Emits a `theorem law_<name>` equality proof (with `#print axioms`) over either unboxed `Int` or `AVal` parameters. */
export function xalEmitLaw(form: unknown, nf: unknown, defMap: unknown, cg: unknown, tenv: unknown): unknown {
  const lname = xalLeanIdent(nth(1n, form));
  const vars = nth(2n, form);
  const lhs = nth(3n, form);
  const rhs = nth(4n, form);
  const isInt = (
    al_truthy(xalProperListP(vars))
      ? (al_truthy(xalAllSymbolsP(vars)) ? xalLawIsIntP(vars, lhs, rhs) : null)
      : null
  );
  if (al_truthy(isInt)) {
    const pstr = xalFmtParamsLoop(vars, "Int", null);
    const lstr = xalEmitExpr(lhs, nf, vars, tenv, vars);
    const rstr = xalEmitExpr(rhs, nf, vars, tenv, vars);
    return ("set_option linter.unusedSimpArgs false in\n" + "theorem law_" + lname + " " + pstr + " :\n" + "    " + lstr + " = " + rstr + " := by\n" + "  first\n" + "  | simp [Int.mul_add, Int.add_mul, Int.add_assoc, Int.add_comm, Int.mul_comm, Int.mul_assoc]\n" + "  | (simp; omega)\n" + "#print axioms law_" + lname + "\n\n");
  } else {
    const pstr = xalFmtParamsLoop(vars, "AVal", null);
    const lstr = xalEmitExpr(lhs, nf, null, tenv, vars);
    const rstr = xalEmitExpr(rhs, nf, null, tenv, vars);
    const direct = xalCollectCallsLoop([lhs, rhs], defMap, null);
    const unfolds = ((direct === null) ? null : xalLawCalleesBfs(direct, cg, nf, new Map(), null));
    if ((unfolds === null)) {
      return ("theorem law_" + lname + " " + pstr + " :\n" + "    " + lstr + " = " + rstr + " := by\n" + "  simp\n" + "#print axioms law_" + lname + "\n\n");
    } else {
      return ("set_option linter.unusedSimpArgs false in\n" + "theorem law_" + lname + " " + pstr + " :\n" + "    " + lstr + " = " + rstr + " := by\n" + "  simp [" + xalJoin(unfolds, ", ") + "]\n" + "#print axioms law_" + lname + "\n\n");
    }
  }
}

/** Emits Lean theorem blocks for all collected `law`, `bidi-law`, and `verify-theorem` declarations. */
export function xalEmitLawsLoop(laws: unknown, nf: unknown, defMap: unknown, cg: unknown, tenv: unknown, acc: unknown): unknown {
  if ((laws === null)) {
    return bytesConcat(reverse(acc));
  } else {
    return xalEmitLawsLoop(tail(laws), nf, defMap, cg, tenv, cons(xalEmitLaw(head(laws), nf, defMap, cg, tenv), acc));
  }
}

/** Partitions functions into non-fuel, mutual-fuel, and wrapper-fuel buckets for Lean emission ordering. */
export function xalSplitDefunsLoop(defuns: unknown, nf: unknown, mut: unknown, nonf: unknown, mutf: unknown, wrapf: unknown): unknown {
  if ((defuns === null)) {
    return [reverse(nonf), reverse(mutf), reverse(wrapf)];
  } else {
    const d = head(defuns);
    const nm = al_at(d, 0n);
    if ((!nf.has(nm))) {
      return xalSplitDefunsLoop(tail(defuns), nf, mut, cons(d, nonf), mutf, wrapf);
    } else if (mut.has(nm)) {
      return xalSplitDefunsLoop(tail(defuns), nf, mut, nonf, cons(d, mutf), wrapf);
    } else {
      return xalSplitDefunsLoop(tail(defuns), nf, mut, nonf, mutf, cons(d, wrapf));
    }
  }
}

/**
 * F6 Audit Validation: Duplicate Match Pattern Vars & Post-Sanitization Identifier Collisions
 * Validates each arm of an `(or ...)` pattern independently against outer pattern variables for duplicates.
 */
export function xalCheckDupPvarsOr(arms: unknown, seen: unknown, vmap: unknown, smap: unknown): unknown {
  if ((arms === null)) {
    return cons(true, seen);
  } else {
    return xalLetOk(
      (r(xalCheckDupPvarsPat(head(arms), seen, vmap, smap)))(),
      xalCheckDupPvarsOr(tail(arms), seen, vmap, smap)
    );
  }
}

/**
 * Collects the variables one `or` alternative binds (a nested `or` contributes its first alternative), mirroring
 * the compiler's binder-consistency rule.
 */
export function xalOrAltVars(pat: unknown, vmap: unknown, acc: unknown): unknown {
  if (((pat === null) || al_eq(pat, true) || numberp(pat) || stringp(pat))) {
    return acc;
  } else if (symbolp(pat)) {
    if ((al_eq(pat, sym("_")) ||
      ((!(vmap === null)) && vmap.has(pat) && (al_at((vmap.get(pat) ?? null), 2n) === null)))) {
      return acc;
    } else {
      return mapPut(acc, pat, true);
    }
  } else if ((pairp(pat) && al_truthy(xalProperListP(pat)) && symbolp(head(pat)))) {
    if ((al_eq(head(pat), sym("quote")) || al_eq(head(pat), sym("__xa_vec_lit")))) {
      return acc;
    } else if (al_eq(head(pat), sym("or"))) {
      if (pairp(tail(pat))) {
        return xalOrAltVars(head(tail(pat)), vmap, acc);
      } else {
        return acc;
      }
    } else {
      return xalOrAltVarsList(tail(pat), vmap, acc);
    }
  } else {
    return acc;
  }
}

/** Folds `xal-or-alt-vars` over the sub-patterns of a compound pattern. */
export function xalOrAltVarsList(pats: unknown, vmap: unknown, acc: unknown): unknown {
  if (pairp(pats)) {
    return xalOrAltVarsList(tail(pats), vmap, xalOrAltVars(head(pats), vmap, acc));
  } else {
    return acc;
  }
}

/** Tests whether every key of a variable list is present in a variable map. */
export function xalKeysInP(ks: unknown, m: unknown): unknown {
  if ((ks === null)) {
    return true;
  } else if (m.has(head(ks))) {
    return xalKeysInP(tail(ks), m);
  } else {
    return null;
  }
}

/**
 * Rejects an empty `(or)` and `or` alternatives that bind different variables (the compiler's compile errors), so
 * an alternative's body can never silently read an outer binding.
 */
export function xalCheckOrAltsSym(arms: unknown, vmap: unknown): unknown {
  if ((arms === null)) {
    return cons(null, "Match error: invalid or-pattern");
  } else {
    const ref = xalOrAltVars(head(arms), vmap, new Map());
    return xalCheckOrAltsSymLoop(tail(arms), vmap, ref);
  }
}

/** Compares each remaining `or` alternative's bound-variable set with the first alternative's. */
export function xalCheckOrAltsSymLoop(arms: unknown, vmap: unknown, ref: unknown): unknown {
  if ((arms === null)) {
    return cons(true, null);
  } else {
    const vs = xalOrAltVars(head(arms), vmap, new Map());
    if (((al_len(vs) === al_len(ref)) && al_truthy(xalKeysInP(mapKeys(vs), ref)))) {
      return xalCheckOrAltsSymLoop(tail(arms), vmap, ref);
    } else {
      return cons(null, "Match error: or-pattern alternatives must bind identical variables");
    }
  }
}

/** Checks a sequence of sub-patterns for duplicate variable bindings after Lean identifier sanitization. */
export function xalCheckDupPvarsList(pats: unknown, seen: unknown, vmap: unknown, smap: unknown): unknown {
  if ((pats === null)) {
    return cons(true, seen);
  } else {
    return xalLetOk(
      (r(xalCheckDupPvarsPat(head(pats), seen, vmap, smap)))(),
      xalCheckDupPvarsList(tail(pats), r, vmap, smap)
    );
  }
}

/** Rejects duplicate pattern variables (including post-sanitization Lean ident collisions) within a single `match` pattern. */
export function xalCheckDupPvarsPat(pat: unknown, seen: unknown, vmap: unknown, smap: unknown): unknown {
  if (((pat === null) || al_eq(pat, true) || numberp(pat) || stringp(pat))) {
    return cons(true, seen);
  } else if (symbolp(pat)) {
    if ((al_eq(pat, sym("_")) ||
      ((!(vmap === null)) && vmap.has(pat) && (al_at((vmap.get(pat) ?? null), 2n) === null)))) {
      return cons(true, seen);
    } else {
      const lid = xalLeanIdent(pat);
      if (seen.has(lid)) {
        return cons(
          null,
          ("Match error: duplicate pattern variable '" + al_str(pat) + "' (Lean ident '" + lid + "')")
        );
      } else {
        return cons(true, mapPut(seen, lid, al_str(pat)));
      }
    }
  } else if ((pairp(pat) && al_truthy(xalProperListP(pat)) && symbolp(head(pat)))) {
    const hd = head(pat);
    const args = tail(pat);
    if ((al_eq(hd, sym("quote")) || al_eq(hd, sym("__xa_vec_lit")))) {
      return cons(true, seen);
    } else if (al_eq(hd, sym("or"))) {
      return xalLetOk((_sym(xalCheckOrAltsSym(args, vmap)))(), xalCheckDupPvarsOr(args, seen, vmap, smap));
    } else {
      return xalCheckDupPvarsList(args, seen, vmap, smap);
    }
  } else {
    return cons(true, seen);
  }
}

/** Flattens `(or ...)` patterns in `match` clauses into `(vec pat has-guard from-or)` entries for exhaustiveness checking. */
export function xalExpandMatchClausesChkWork(work: unknown, acc: unknown): unknown {
  if ((work === null)) {
    return cons(true, reverse(acc));
  } else {
    const item = head(work);
    const cl = al_at(item, 0n);
    const fromOr = al_at(item, 1n);
    const sr = xalSplitMatchClause(cl);
    if ((al_at(sr, 0n) === null)) {
      return cons(null, null);
    } else {
      const pat = al_at(sr, 1n);
      const hasg = al_at(sr, 2n);
      const topOr = (pairp(pat) ? (al_truthy(xalProperListP(pat)) ? xalnTagP(pat, sym("or")) : null) : null);
      const nestedOr = ((!al_truthy(topOr)) ? xalPatHasOrP(pat) : null);
      if ((al_truthy(topOr) || al_truthy(nestedOr))) {
        const alts = (al_truthy(topOr) ? tail(pat) : xalDistPatOr(pat, 64n));
        if ((alts === null)) {
          return cons(null, null);
        } else {
          return xalExpandMatchClausesChkWork(xalMatchExpandOrTaggedRev(reverse(alts), tail(cl), tail(work)), acc);
        }
      } else {
        return xalExpandMatchClausesChkWork(tail(work), cons([pat, hasg, fromOr], acc));
      }
    }
  }
}

/** Tags and expands raw `match` clauses before running the static exhaustiveness check. */
export function xalExpandMatchClausesChk(clauses: unknown, acc: unknown): unknown {
  return xalExpandMatchClausesChkWork(xalTagMatchClauses(clauses, null, null), acc);
}

/** Tests whether a pattern matches a literal boolean (`t`, `nil`, `'t`, or `'nil`). */
export function xalPatBoolLitP(pat: unknown): unknown {
  return (
    (pat === null)
      ? true
      : (
        al_eq(pat, true)
          ? true
          : (
            pairp(pat)
              ? (
                al_truthy(xalProperListP(pat))
                  ? (
                    al_truthy(xalnTagP(pat, sym("quote")))
                      ? (
                        al_bool((xalProperListLen(pat) === 2n)) &&
                        (al_bool((head(tail(pat)) === null)) || al_eq(head(tail(pat)), true))
                      )
                      : null
                  )
                  : null
              )
              : null
          )
      )
  );
}

/**
 * Structural pattern heads the AVal model lowers itself; they are never ADT constructors, so an unknown-head
 * check must not flag them.
 */
export function xalPatBuiltinHeadP(hd: unknown): unknown {
  return (
    al_eq(hd, sym("quote")) ||
    (
      al_eq(hd, sym("__xa_vec_lit")) ||
      (
        al_eq(hd, sym("or")) ||
        (al_eq(hd, sym("list")) || (al_eq(hd, sym("cons")) || al_eq(hd, sym("vec"))))
      )
    )
  );
}

/**
 * Validates one `match` pattern head against the declared `data` constructor table (existence and field arity),
 * mirroring the macro expander so a source the Alien compiler refuses cannot be extracted at all.
 */
export function xalCheckOneAdtPat(pat: unknown, hasAdt: unknown, vmap: unknown, smap: unknown): unknown {
  if ((vmap === null)) {
    return cons(true, null);
  } else if ((symbolp(pat) &&
    (!(pat === null)) &&
    (!(al_eq(pat, true))) &&
    (!(al_eq(pat, sym("_")))) &&
    (!(al_eq(pat, sym("else")))) &&
    vmap.has(pat) &&
    (!(al_at((vmap.get(pat) ?? null), 2n) === null)))) {
    return cons(
      null,
      ("Lean verify error: match variant " + al_str(pat) + " expects " + al_str(xalProperListLen(al_at((vmap.get(pat) ?? null), 2n))) + " fields, got 0")
    );
  } else if ((pairp(pat) && al_truthy(xalProperListP(pat)) && symbolp(head(pat)) && vmap.has(head(pat)))) {
    const k = xalProperListLen(al_at((vmap.get(head(pat)) ?? null), 2n));
    const got = xalProperListLen(tail(pat));
    if ((got === k)) {
      return cons(true, null);
    } else {
      return cons(
        null,
        ("Lean verify error: match variant " + al_str(head(pat)) + " expects " + al_str(k) + " fields, got " + al_str(got))
      );
    }
  } else if ((al_truthy(hasAdt) &&
    pairp(pat) &&
    al_truthy(xalProperListP(pat)) &&
    symbolp(head(pat)) &&
    (!al_truthy(xalPatBuiltinHeadP(head(pat)))) &&
    ((smap === null) || (!smap.has(head(pat)))))) {
    return cons(null, ("Lean verify error: unknown match constructor " + al_str(head(pat))));
  } else {
    return cons(true, null);
  }
}

/**
 * Audits every expanded `match` arm, including arms earlier clauses already make unreachable, so a malformed or
 * wrong-arity constructor pattern fails closed instead of being silently dropped from the emitted Lean match.
 */
export function xalCheckAdtPatWf(items: unknown, hasAdt: unknown, vmap: unknown, smap: unknown): unknown {
  if ((items === null)) {
    return cons(true, null);
  } else {
    const r = xalCheckOneAdtPat(al_at(head(items), 0n), hasAdt, vmap, smap);
    if ((head(r) === null)) {
      return r;
    } else {
      return xalCheckAdtPatWf(tail(items), hasAdt, vmap, smap);
    }
  }
}

/** Identifies the parent `data` type name if a pattern matches a declared ADT constructor. */
export function xalPatAdtType(pat: unknown, vmap: unknown): unknown {
  if ((symbolp(pat) &&
    (!(vmap === null)) &&
    vmap.has(pat) &&
    (al_at((vmap.get(pat) ?? null), 2n) === null))) {
    return al_at((vmap.get(pat) ?? null), 0n);
  } else if ((pairp(pat) &&
    al_truthy(xalProperListP(pat)) &&
    symbolp(head(pat)) &&
    (!(vmap === null)) &&
    vmap.has(head(pat)))) {
    return al_at((vmap.get(head(pat)) ?? null), 0n);
  } else {
    return null;
  }
}

/** Walks expanded `match` arms to enforce exhaustiveness for ADTs (including nested multi-field ADTs), booleans, and `:when`-guarded matches. */
export function xalMatchExhaustStep(cls: unknown, hasAdt: unknown, covWild: unknown, ungBt: unknown, ungBf: unknown, sawGuard: unknown, prevCov: unknown, adtType: unknown, mixedAdt: unknown, ungAdts: unknown, ungPats: unknown, onlyBool: unknown, tenv: unknown): unknown {
  if ((cls === null)) {
    const vmap = xalTenvVmap(tenv);
    const dmap = xalTenvDmap(tenv);
    const adtCov = (
      (!(adtType === null))
        ? (
          (!al_truthy(mixedAdt))
            ? (
              (!(dmap === null))
                ? (
                  dmap.has(adtType)
                    ? al_or(
                      xalAllVariantsCoveredP(al_at((dmap.get(adtType) ?? null), 1n), ungAdts),
                      () => xalAdtPatsExhaustiveP(adtType, reverse(ungPats), tenv)
                    )
                    : null
                )
                : null
            )
            : null
        )
        : null
    );
    const boolCov = (al_truthy(onlyBool) ? (al_truthy(ungBt) ? ungBf : null) : null);
    if (al_truthy(sawGuard)) {
      if ((al_truthy(covWild) || al_truthy(adtCov) || al_truthy(boolCov))) {
        return cons(true, null);
      } else {
        return cons(null, "Lean verify error: non-exhaustive match (guarded arm requires unguarded fallback)");
      }
    } else if ((al_truthy(hasAdt) && (!al_truthy(covWild)) && (!al_truthy(adtCov)))) {
      return cons(null, "Lean verify error: non-exhaustive ADT match");
    } else if ((al_truthy(onlyBool) &&
      (al_truthy(ungBt) || al_truthy(ungBf)) &&
      (!al_truthy(covWild)) &&
      (!al_truthy(boolCov)))) {
      return cons(null, "Lean verify error: non-exhaustive Bool match");
    } else {
      return cons(true, null);
    }
  } else {
    const item = head(cls);
    const pat = al_at(item, 0n);
    const hasg = al_at(item, 1n);
    const fromOr = al_at(item, 2n);
    const isOrTElse = (al_truthy(fromOr) ? xalPatOrLitTP(pat) : null);
    if ((al_truthy(hasAdt) && al_truthy(isOrTElse))) {
      return cons(null, "Lean verify error: t inside (or ...) is not an ADT wildcard");
    } else {
      const isLast = al_bool((tail(cls) === null));
      const vmap = xalTenvVmap(tenv);
      const dmap = xalTenvDmap(tenv);
      const irref = (al_truthy(isOrTElse) ? null : xalPatIrrefutableP(pat, tenv));
      const atp = xalPatAdtType(pat, vmap);
      const nadt = ((adtType === null) ? atp : adtType);
      const nmixed = (
        al_truthy(mixedAdt)
          ? mixedAdt
          : (
            al_bool((!(adtType === null))) &&
            (al_bool((!(atp === null))) && al_bool((!(al_eq(adtType, atp)))))
          )
      );
      const adtDone = (
        (!(nadt === null))
          ? (
            (!al_truthy(nmixed))
              ? (
                (!(dmap === null))
                  ? (
                    dmap.has(nadt)
                      ? al_or(
                        xalAllVariantsCoveredP(al_at((dmap.get(nadt) ?? null), 1n), ungAdts),
                        () => xalAdtPatsExhaustiveP(nadt, reverse(ungPats), tenv)
                      )
                      : null
                  )
                  : null
              )
              : null
          )
          : null
      );
      const nowPrev = (
        al_truthy(prevCov)
          ? prevCov
          : (
            al_truthy(covWild)
              ? covWild
              : (
                al_truthy(adtDone)
                  ? adtDone
                  : (al_truthy(onlyBool) ? (al_truthy(ungBt) ? ungBf : null) : null)
              )
          )
      );
      if (al_truthy(hasg)) {
        if ((al_truthy(isLast) && (!al_truthy(nowPrev)))) {
          return cons(null, "Lean verify error: non-exhaustive match (guarded arm requires unguarded fallback)");
        } else {
          const nb = (al_truthy(onlyBool) ? (al_truthy(irref) ? irref : xalPatBoolLitP(pat)) : null);
          return xalMatchExhaustStep(tail(cls), hasAdt, covWild, ungBt, ungBf, true, nowPrev, nadt, nmixed, ungAdts, ungPats, nb, tenv);
        }
      } else {
        const isWc = (
          al_truthy(irref)
            ? irref
            : (al_truthy(hasAdt) ? (al_bool((!al_truthy(fromOr))) && al_eq(pat, true)) : null)
        );
        const bl = xalPatBoolLit(pat);
        const nbt = (al_truthy(ungBt) ? ungBt : al_eq(bl, sym("bool_true")));
        const nbf = (al_truthy(ungBf) ? ungBf : al_eq(bl, sym("bool_false")));
        const cv = xalPatTopCtorCovered(pat, tenv);
        const nuadts = ((cv === null) ? ungAdts : mapPut(ungAdts, cv, true));
        const nb = (al_truthy(onlyBool) ? (al_truthy(isWc) ? isWc : al_bool((!(bl === null)))) : null);
        return xalMatchExhaustStep(tail(cls), hasAdt, (al_truthy(covWild) ? covWild : isWc), nbt, nbf, sawGuard, nowPrev, nadt, nmixed, nuadts, cons(pat, ungPats), nb, tenv);
      }
    }
  }
}

/**
 * Proves two patterns can never match the same value (different constructors, literals or vector arities at some
 * common position); nil means they may overlap.
 */
export function xalPatsDisjointP(p1: unknown, p2: unknown, vmap: unknown): unknown {
  const c1 = xalPatCtorName(p1, vmap);
  const c2 = xalPatCtorName(p2, vmap);
  if (((!(c1 === null)) && (!(c2 === null)))) {
    if (al_eq(c1, c2)) {
      return (pairp(p1) ? (pairp(p2) ? xalPatsDisjointListP(tail(p1), tail(p2), vmap) : null) : null);
    } else {
      return true;
    }
  } else if ((numberp(p1) && numberp(p2))) {
    return al_bool((!(al_equal(p1, p2))));
  } else if ((stringp(p1) && stringp(p2))) {
    return al_bool((!(al_equal(p1, p2))));
  } else if ((((p1 === null) && al_eq(p2, true)) || (al_eq(p1, true) && (p2 === null)))) {
    return true;
  } else if ((pairp(p1) &&
    pairp(p2) &&
    al_eq(head(p1), sym("cons")) &&
    al_eq(head(p2), sym("cons")) &&
    (xalProperListLen(p1) === 3n) &&
    (xalProperListLen(p2) === 3n))) {
    return xalPatsDisjointListP(tail(p1), tail(p2), vmap);
  } else if ((pairp(p1) &&
    pairp(p2) &&
    al_eq(head(p1), sym("vec")) &&
    al_eq(head(p2), sym("vec")) &&
    al_truthy(xalProperListP(p1)) &&
    al_truthy(xalProperListP(p2)))) {
    if ((xalProperListLen(p1) === xalProperListLen(p2))) {
      return xalPatsDisjointListP(tail(p1), tail(p2), vmap);
    } else {
      return true;
    }
  } else if ((pairp(p1) &&
    pairp(p2) &&
    al_eq(head(p1), sym("list")) &&
    al_eq(head(p2), sym("list")) &&
    al_truthy(xalProperListP(p1)) &&
    al_truthy(xalProperListP(p2)))) {
    if ((xalProperListLen(p1) === xalProperListLen(p2))) {
      return xalPatsDisjointListP(tail(p1), tail(p2), vmap);
    } else {
      return true;
    }
  } else if (((al_truthy(xalPatSeqKindP(p1, sym("list"))) && al_truthy(xalPatSeqKindP(p2, sym("vec")))) ||
    (al_truthy(xalPatSeqKindP(p1, sym("vec"))) && al_truthy(xalPatSeqKindP(p2, sym("list")))))) {
    return true;
  } else {
    return null;
  }
}

/** Classifies a pattern as matching only lists (`cons`/`list`) or only vectors (`vec`), so the two never overlap. */
export function xalPatSeqKindP(p: unknown, kind: unknown): unknown {
  return (
    pairp(p)
      ? (
        symbolp(head(p))
          ? (
            al_eq(kind, sym("vec"))
              ? al_eq(head(p), sym("vec"))
              : (al_eq(head(p), sym("cons")) || al_eq(head(p), sym("list")))
          )
          : null
      )
      : null
  );
}

/** Tests whether some pair of corresponding sub-patterns is disjoint. */
export function xalPatsDisjointListP(ps1: unknown, ps2: unknown, vmap: unknown): unknown {
  if (((!pairp(ps1)) || (!pairp(ps2)))) {
    return null;
  } else if (al_truthy(xalPatsDisjointP(head(ps1), head(ps2), vmap))) {
    return true;
  } else {
    return xalPatsDisjointListP(tail(ps1), tail(ps2), vmap);
  }
}

/** Returns the ADT constructor a pattern requires (nullary symbol or constructor head), or nil. */
export function xalPatCtorName(pat: unknown, vmap: unknown): unknown {
  if ((vmap === null)) {
    return null;
  } else if ((symbolp(pat) &&
    (!(pat === null)) &&
    vmap.has(pat) &&
    (al_at((vmap.get(pat) ?? null), 2n) === null))) {
    return pat;
  } else if ((pairp(pat) && symbolp(head(pat)) && vmap.has(head(pat)))) {
    return head(pat);
  } else {
    return null;
  }
}

/** Tests whether an alternative is disjoint from every alternative in a list. */
export function xalPatDisjointAllP(p: unknown, ps: unknown, vmap: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else if (al_truthy(xalPatsDisjointP(p, head(ps), vmap))) {
    return xalPatDisjointAllP(p, tail(ps), vmap);
  } else {
    return null;
  }
}

/** Tests whether the alternatives of an `or` pattern are pairwise disjoint. */
export function xalOrAltsDisjointP(alts: unknown, vmap: unknown): unknown {
  if ((alts === null)) {
    return true;
  } else if (al_truthy(xalPatDisjointAllP(head(alts), tail(alts), vmap))) {
    return xalOrAltsDisjointP(tail(alts), vmap);
  } else {
    return null;
  }
}

/**
 * A guarded `or` arm tests its guard only with the first matching alternative (the per-alternative expansion would
 * retry later ones), so a variable-binding guarded `or` must have pairwise disjoint alternatives or fail closed.
 */
export function xalCheckGuardedOr(pat: unknown, hasg: unknown, vmap: unknown): unknown {
  if ((al_truthy(hasg) &&
    pairp(pat) &&
    al_truthy(xalProperListP(pat)) &&
    al_truthy(xalnTagP(pat, sym("or"))) &&
    (al_len(xalOrAltVars(pat, vmap, new Map())) > 0n) &&
    (!(al_truthy(xalOrAltsDisjointP(tail(pat), vmap)))))) {
    return cons(
      null,
      "Lean verify error: guarded or-pattern alternatives that bind variables must be disjoint"
    );
  } else {
    return cons(true, null);
  }
}

/** Checks every arm of a `match` for duplicate pattern variables and queues guards and bodies for nested match checks. */
export function xalCheckMatchDupsClauses(clauses: unknown, vmap: unknown, smap: unknown, stk: unknown, tenv: unknown): unknown {
  if ((clauses === null)) {
    return cons(true, stk);
  } else {
    const cl = head(clauses);
    if ((!pairp(cl))) {
      return xalCheckMatchDupsClauses(tail(clauses), vmap, smap, stk, tenv);
    } else {
      const sr = xalSplitMatchClause(cl);
      const pat = (al_truthy(al_at(sr, 0n)) ? al_at(sr, 1n) : head(cl));
      const hasg = (al_truthy(al_at(sr, 0n)) ? al_at(sr, 2n) : null);
      const guard = al_at(sr, 3n);
      const body = (al_truthy(al_at(sr, 0n)) ? al_at(sr, 4n) : tail(cl));
      return xalLetOk(
        (pr(xalCheckDupPvarsPat(pat, new Map(), vmap, smap)))(),
        (() => {
          const stk0 = (al_truthy(hasg) ? cons(guard, stk) : stk);
          const stk1 = (al_truthy(xalProperListP(body)) ? xalRevAppend(body, stk0) : stk0);
          return xalCheckMatchDupsClauses(tail(clauses), vmap, smap, stk1, tenv);
        })()
      );
    }
  }
}

/** Iteratively audits all `match` expressions in a worklist for exhaustiveness and duplicate pattern variables. */
export function xalCheckMatchDupsLoop(stk: unknown, tenv: unknown): unknown {
  if ((stk === null)) {
    return cons(true, null);
  } else {
    const expr = head(stk);
    const rem = tail(stk);
    if ((!pairp(expr))) {
      return xalCheckMatchDupsLoop(rem, tenv);
    } else {
      const hd = head(expr);
      const vmap = xalTenvVmap(tenv);
      const smap = xalTenvSmap(tenv);
      if ((!symbolp(hd))) {
        const stk1 = (al_truthy(xalProperListP(expr)) ? xalRevAppend(expr, rem) : rem);
        return xalCheckMatchDupsLoop(stk1, tenv);
      } else if ((al_eq(hd, sym("quote")) || al_eq(hd, sym("__xa_vec_lit")))) {
        return xalCheckMatchDupsLoop(rem, tenv);
      } else if (((al_eq(hd, sym("let")) || al_eq(hd, sym("par-let")) || al_eq(hd, sym("let*"))) &&
        pairp(tail(expr)))) {
        const binds = head(tail(expr));
        const body = tail(tail(expr));
        const stk1 = (al_truthy(xalProperListP(body)) ? xalRevAppend(body, rem) : rem);
        const stk2 = (al_truthy(xalProperListP(binds)) ? xalPushBindVals(binds, stk1) : stk1);
        return xalCheckMatchDupsLoop(stk2, tenv);
      } else if (((al_eq(hd, sym("mv-let")) || al_eq(hd, sym("bind"))) &&
        pairp(tail(expr)) &&
        pairp(tail(tail(expr))))) {
        const stk1 = (al_truthy(xalProperListP(tail(tail(expr)))) ? xalRevAppend(tail(tail(expr)), rem) : rem);
        return xalCheckMatchDupsLoop(stk1, tenv);
      } else if ((al_eq(hd, sym("lambda")) && pairp(tail(expr)) && pairp(tail(tail(expr))))) {
        const rest = tail(tail(expr));
        const body = (
          (pairp(rest) &&
            al_truthy(xalArrowSymP(head(rest))) &&
            pairp(tail(rest)) &&
            pairp(tail(tail(rest))))
            ? tail(tail(rest))
            : rest
        );
        const stk1 = (al_truthy(xalProperListP(body)) ? xalRevAppend(body, rem) : rem);
        return xalCheckMatchDupsLoop(stk1, tenv);
      } else if ((al_eq(hd, sym("match")) && al_truthy(xalProperListP(expr)) && pairp(tail(expr)))) {
        const cls = tail(tail(expr));
        const er = xalExpandMatchClausesChk(cls, null);
        if ((head(er) === null)) {
          return cons(null, "Lean verify error: malformed match clause");
        } else {
          const hadt = xalMatchHasAdtP(cls, vmap);
          return xalLetOk(
            (wfr(
              (
                al_truthy(xalT18aTypedClsP(cls))
                  ? cons(true, null)
                  : xalCheckAdtPatWf(tail(er), hadt, vmap, smap)
              )
            ))(
              exr(
                (
                  al_truthy(xalT18aTypedClsP(cls))
                    ? cons(true, null)
                    : xalMatchExhaustStep(tail(er), hadt, null, null, null, null, null, null, null, new Map(), null, true, tenv)
                )
              )
            ),
            (() => {
              const stk1 = cons(head(tail(expr)), rem);
              return xalLetOk(
                (cr(xalCheckMatchDupsClauses(cls, vmap, smap, stk1, tenv)))(),
                xalCheckMatchDupsLoop(cr, tenv)
              );
            })()
          );
        }
      } else {
        const stk1 = (al_truthy(xalProperListP(tail(expr))) ? xalRevAppend(tail(expr), rem) : rem);
        return xalCheckMatchDupsLoop(stk1, tenv);
      }
    }
  }
}

/** Collects all pure function bodies, contracts, law sides, and top-level expressions into a uniform audit worklist. */
export function xalCollectMatchStkLoop(forms: unknown, tmap: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return acc;
  } else {
    const f = head(forms);
    const drec = xalParseDefunFormWith(f, tmap);
    if ((!(drec === null))) {
      if (al_eq(al_at(drec, 9n), sym("effect"))) {
        return xalCollectMatchStkLoop(tail(forms), tmap, acc);
      } else {
        const acc1 = xalRevAppend(
          al_at(drec, 6n),
          xalRevAppend(al_at(drec, 7n), xalRevAppend(al_at(drec, 8n), xalRevAppend(al_at(drec, 2n), acc)))
        );
        return xalCollectMatchStkLoop(tail(forms), tmap, acc1);
      }
    } else if (((!(xalParseDefstructFormWith(f, tmap) === null)) ||
      (!(xalParseDataForm(f) === null)) ||
      (pairp(f) &&
        (al_truthy(xalnTagP(f, sym("export"))) ||
          al_truthy(xalnTagP(f, sym("type"))) ||
          al_truthy(xalnTagP(f, sym("extern-c"))) ||
          al_truthy(xalnTagP(f, sym("export-c"))))))) {
      return xalCollectMatchStkLoop(tail(forms), tmap, acc);
    } else if ((pairp(f) &&
      (al_truthy(xalnTagP(f, sym("law"))) ||
        al_truthy(xalnTagP(f, sym("bidi-law"))) ||
        al_truthy(xalnTagP(f, sym("verify-theorem")))) &&
      (xalProperListLen(f) >= 5n) &&
      symbolp(head(tail(f))))) {
      return xalCollectMatchStkLoop(tail(forms), tmap, cons(nth(3n, f), cons(nth(4n, f), acc)));
    } else {
      return xalCollectMatchStkLoop(tail(forms), tmap, cons(f, acc));
    }
  }
}

/** Top-level entry running pattern-variable uniqueness and match-exhaustiveness audits across a whole program. */
export function xalCheckMatchDupsForms(forms: unknown, tmap: unknown, tenv: unknown): unknown {
  return xalCheckMatchDupsLoop(xalCollectMatchStkLoop(forms, tmap, null), tenv);
}

/** Ensures a list of parameter, field, or law variable symbols remains pairwise distinct after Lean identifier sanitization. */
export function xalCheckUniqueSanitizedSyms(syms: unknown, seen: unknown, ctx: unknown): unknown {
  if ((syms === null)) {
    return cons(true, null);
  } else {
    const s = head(syms);
    const lid = xalLeanIdent(s);
    if (seen.has(lid)) {
      return cons(
        null,
        ("Lean identifier collision in " + ctx + ": '" + al_str(s) + "' -> '" + lid + "' (conflicts with '" + al_str((seen.get(lid) ?? null)) + "')")
      );
    } else {
      return xalCheckUniqueSanitizedSyms(tail(syms), mapPut(seen, lid, s), ctx);
    }
  }
}

/** Registers a sanitized top-level Lean name and rejects collisions with earlier top-level or generated sibling names. */
export function xalRegTopName(lid: unknown, desc: unknown, seenTop: unknown, seenSibs: unknown): unknown {
  if (seenTop.has(lid)) {
    return cons(
      null,
      ("Lean identifier collision: '" + lid + "' (" + desc + " conflicts with " + (seenTop.get(lid) ?? null) + ")")
    );
  } else if (((!(seenSibs === null)) && seenSibs.has(lid))) {
    return cons(
      null,
      ("Lean identifier collision: '" + lid + "' (" + desc + " conflicts with generated " + (seenSibs.get(lid) ?? null) + ")")
    );
  } else {
    return cons(true, mapPut(seenTop, lid, desc));
  }
}

/** Verifies that every generated struct getter and `-with-` updater sanitizes to a unique top-level Lean name. */
export function xalCheckStructOpNames(sn: unknown, fields: unknown, seenTop: unknown): unknown {
  if ((fields === null)) {
    return cons(true, seenTop);
  } else {
    const fn = head(fields);
    const an = xalLeanIdent(xalStructOpSymGet(sn, fn));
    const un = xalLeanIdent(xalStructOpSymSet(sn, fn));
    const sl = xalLeanIdent(sn);
    const fl = xalLeanIdent(fn);
    return xalLetOk(
      (r1(xalRegTopName(an, ("struct accessor " + sl + "." + fl), seenTop, null)))(r2(xalRegTopName(un, ("struct updater " + sl + "." + fl), r1, null))),
      xalCheckStructOpNames(sn, tail(fields), r2)
    );
  }
}

/**
 * Checks that all ADT constructor names and their field names stay collision-free after Lean sanitization,
 * registering each variant name in `seen-top` so collisions with `def` or struct ops fail closed.
 */
export function xalCheckVariantsSanitized(tname: unknown, vs: unknown, seenVars: unknown, seenTop: unknown): unknown {
  if ((vs === null)) {
    return [true, seenVars, seenTop];
  } else {
    const v = head(vs);
    const vn = al_at(v, 0n);
    const lv = xalLeanVariantIdent(vn);
    if (seenVars.has(lv)) {
      const prev = (seenVars.get(lv) ?? null);
      return [
        null,
        ("Lean identifier collision for data variant '" + al_str(vn) + "' -> '" + lv + "' (conflicts with '" + al_str(tail(prev)) + "' in " + al_str(head(prev)) + ")"),
        null
      ];
    } else {
      return xalLetOkOr(
        xalFailVec3,
        (_fr(xalCheckUniqueSanitizedSyms(al_at(v, 1n), new Map(), ("variant " + al_str(vn) + " field"))))(top1(xalRegTopName(lv, ("data variant " + al_str(vn) + " of " + al_str(tname)), seenTop, null))),
        xalCheckVariantsSanitized(tname, tail(vs), mapPut(seenVars, lv, cons(tname, vn)), top1)
      );
    }
  }
}

/** Audits all struct and data declarations for post-sanitization collisions among types, variants, fields, and struct ops. */
export function xalCheckTdeclsCollisions(tdecls: unknown, seenTypes: unknown, seenVars: unknown, seenTop: unknown): unknown {
  if ((tdecls === null)) {
    return [true, seenTop];
  } else {
    const td = head(tdecls);
    const kind = head(td);
    const rec = tail(td);
    const tn = al_at(rec, 0n);
    const lt = xalLeanTypeIdent(tn);
    if ((seenTypes.has(lt) || seenTop.has(lt))) {
      return [null, ("Lean identifier collision for type '" + al_str(tn) + "' -> '" + lt + "'"), null];
    } else {
      const st1 = mapPut(seenTypes, lt, tn);
      const top1 = mapPut(seenTop, lt, ("type " + al_str(tn)));
      if (al_eq(kind, sym("data"))) {
        const vr = xalCheckVariantsSanitized(tn, al_at(rec, 1n), seenVars, top1);
        if ((al_at(vr, 0n) === null)) {
          return vr;
        } else {
          return xalCheckTdeclsCollisions(tail(tdecls), st1, al_at(vr, 1n), al_at(vr, 2n));
        }
      } else {
        const fields = al_at(rec, 1n);
        return xalLetOkOr(
          xalFailVec3,
          (fr(xalCheckUniqueSanitizedSyms(fields, new Map(), ("struct " + al_str(tn) + " field"))))(),
          (() => {
            const mkLn = xalLeanIdent(xalStructOpSymMake(tn));
            const pLn = xalLeanIdent(xalStructOpSymPred(tn));
            return xalLetOkOr(
              xalFailVec3,
              (r1(xalRegTopName(mkLn, ("struct " + mkLn), top1, null)))(
                r2(xalRegTopName(pLn, ("struct " + pLn), r1, null)),
                r3(xalCheckStructOpNames(tn, fields, r2))
              ),
              xalCheckTdeclsCollisions(tail(tdecls), st1, seenVars, r3)
            );
          })()
        );
      }
    }
  }
}

/** Reserves a generated `_int`, `_typed`, or `_spec` sibling identifier and rejects clashes with any declaration. */
export function xalRegSiblingName(sib: unknown, desc: unknown, seenTop: unknown, seenSibs: unknown): unknown {
  if (seenTop.has(sib)) {
    return cons(
      null,
      ("Lean identifier collision: generated " + desc + " '" + sib + "' conflicts with " + (seenTop.get(sib) ?? null))
    );
  } else if (seenSibs.has(sib)) {
    return cons(
      null,
      ("Lean identifier collision: generated " + desc + " '" + sib + "' conflicts with " + (seenSibs.get(sib) ?? null))
    );
  } else {
    return cons(true, mapPut(seenSibs, sib, desc));
  }
}

/** Checks all functions for parameter shadowing of `t`, duplicate sanitized params, and top-level/sibling name clashes. */
export function xalCheckDefunsCollisions(defuns: unknown, seenTop: unknown, seenSibs: unknown): unknown {
  if ((defuns === null)) {
    return [true, seenTop, seenSibs];
  } else {
    const d = head(defuns);
    const nm = al_at(d, 0n);
    const lname = xalLeanIdent(nm);
    const params = al_at(d, 1n);
    return xalLetOkOr(
      xalFailVec3,
      (pr(
        (
          al_truthy(member(true, params))
            ? cons(null, ("Lean verify error: parameter shadows t in " + al_str(nm)))
            : xalCheckUniqueSanitizedSyms(params, new Map(), ("defun " + al_str(nm) + " parameter"))
        )
      ))(
        top1(xalRegTopName(lname, ("defun " + al_str(nm)), seenTop, seenSibs)),
        sib1(
          (
            al_truthy(xalDefunPureIntP(d))
              ? xalRegSiblingName((lname + "_int"), ("unboxed " + al_str(nm) + "_int"), top1, seenSibs)
              : cons(true, seenSibs)
          )
        ),
        sib2(
          (
            (((al_at(d, 12n) === null) ||
                (!(al_at(d, 6n) === null)) ||
                (!(al_at(d, 7n) === null)) ||
                (!(al_at(d, 8n) === null))) &&
              ((!(al_at(d, 4n) === null)) ||
                (!(al_at(d, 6n) === null)) ||
                (!(al_at(d, 7n) === null)) ||
                (!(al_at(d, 8n) === null))))
              ? xalRegSiblingName((lname + "_typed"), ("typed " + al_str(nm) + "_typed"), top1, sib1)
              : cons(true, sib1)
          )
        ),
        sib3(
          (
            (((al_at(d, 12n) === null) ||
                (!(al_at(d, 6n) === null)) ||
                (!(al_at(d, 7n) === null)) ||
                (!(al_at(d, 8n) === null))) &&
              (!(xalPackedVecTypeLen(al_at(d, 4n)) === null)))
              ? xalRegSiblingName(("__xal_vlen_" + lname), ("vlen lemma __xal_vlen_" + al_str(nm)), top1, sib2)
              : cons(true, sib2)
          )
        ),
        r3(
          (
            (!(al_at(d, 7n) === null))
              ? xalRegSiblingName((lname + "_spec"), ("spec theorem " + al_str(nm) + "_spec"), top1, sib3)
              : cons(true, sib3)
          )
        )
      ),
      xalCheckDefunsCollisions(tail(defuns), top1, r3)
    );
  }
}

/** Checks all `law`/`verify-theorem` names (`law_<id>`) and binder lists for post-sanitization Lean collisions. */
export function xalCheckLawsCollisions(laws: unknown, seenTop: unknown, seenSibs: unknown): unknown {
  if ((laws === null)) {
    return cons(true, null);
  } else {
    const f = head(laws);
    const lnm = nth(1n, f);
    const vars = nth(2n, f);
    const lname = ("law_" + xalLeanIdent(lnm));
    const r0 = xalRegTopName(lname, ("law " + al_str(lnm)), seenTop, seenSibs);
    if ((head(r0) === null)) {
      return r0;
    } else if ((al_truthy(xalProperListP(vars)) && al_truthy(xalAllSymbolsP(vars)))) {
      return xalLetOk(
        (vr(xalCheckUniqueSanitizedSyms(vars, new Map(), ("law " + al_str(lnm) + " variable"))))(),
        xalCheckLawsCollisions(tail(laws), tail(r0), seenSibs)
      );
    } else {
      return xalCheckLawsCollisions(tail(laws), tail(r0), seenSibs);
    }
  }
}

/**
 * The extractor has a first-order model. Resolve lexical call heads before
 * recognizing operators so an indirect call cannot be modeled as a builtin.
 * Pushes a list of expressions paired with the active lexical variable list onto the first-order scope worklist.
 */
export function xalScopePush(exprs: unknown, vars: unknown, work: unknown): unknown {
  if ((exprs === null)) {
    return work;
  } else {
    return xalScopePush(tail(exprs), vars, cons(cons(head(exprs), vars), work));
  }
}

/** Queues `let`/`let*` initializer expressions for call-head scope checking, extending lexical vars sequentially for `let*`. */
export function xalScopeLet(binds: unknown, vars: unknown, sequential: unknown, work: unknown): unknown {
  if ((binds === null)) {
    return work;
  } else {
    const binding = head(binds);
    const vsym = (pairp(binding) ? xalLetLhsSym(head(binding)) : null);
    const nextVars = ((al_truthy(sequential) && (!(vsym === null))) ? cons(vsym, vars) : vars);
    return xalScopeLet(tail(binds), nextVars, sequential, cons(cons(head(tail(binding)), vars), work));
  }
}

/** Adds non-wildcard, non-nullary-ctor variables bound by a `match` pattern to the lexical variable list. */
export function xalScopePatternVars(pat: unknown, vars: unknown, vmap: unknown): unknown {
  if ((symbolp(pat) &&
    (!(pat === null)) &&
    (!(al_eq(pat, true))) &&
    (!(al_eq(pat, sym("_")))) &&
    (!(vmap.has(pat) && (al_at((vmap.get(pat) ?? null), 2n) === null))))) {
    return cons(pat, vars);
  } else if ((pairp(pat) && (!(al_truthy(xalnTagP(pat, sym("quote"))))) && al_truthy(xalProperListP(pat)))) {
    return xalScopePatternList(tail(pat), vars, vmap);
  } else {
    return vars;
  }
}

/** Extends a lexical variable list across a list of `match` sub-patterns. */
export function xalScopePatternList(pats: unknown, vars: unknown, vmap: unknown): unknown {
  if ((pats === null)) {
    return vars;
  } else {
    return xalScopePatternList(tail(pats), xalScopePatternVars(head(pats), vars, vmap), vmap);
  }
}

/** Queues `case` or `match` arm guards and bodies with their lexical pattern bindings for call-head checking. */
export function xalScopeClauses(clauses: unknown, kind: unknown, vars: unknown, vmap: unknown, work: unknown): unknown {
  if ((clauses === null)) {
    return work;
  } else {
    const clause = head(clauses);
    if (al_eq(kind, sym("match"))) {
      const sr = xalSplitMatchClause(clause);
      const pat = (al_truthy(al_at(sr, 0n)) ? al_at(sr, 1n) : head(clause));
      const hasg = (al_truthy(al_at(sr, 0n)) ? al_at(sr, 2n) : null);
      const guard = al_at(sr, 3n);
      const body = (al_truthy(al_at(sr, 0n)) ? al_at(sr, 4n) : tail(clause));
      const armVars = xalScopePatternVars(pat, vars, vmap);
      const w1 = (al_truthy(hasg) ? cons(cons(guard, armVars), work) : work);
      return xalScopeClauses(tail(clauses), kind, vars, vmap, xalScopePush(body, armVars, w1));
    } else {
      return xalScopeClauses(tail(clauses), kind, vars, vmap, xalScopePush(tail(clause), vars, work));
    }
  }
}

/** Queues `cond` clauses for scope checking and rejects unbound `else` (Alien `cond` uses `t` as default). */
export function xalScopeCondClauses(clauses: unknown, vars: unknown, work: unknown): unknown {
  if ((clauses === null)) {
    return cons(true, work);
  } else {
    const clause = head(clauses);
    const test = head(clause);
    if (al_eq(test, true)) {
      return cons(true, xalScopePush(tail(clause), vars, work));
    } else if ((al_eq(test, sym("else")) && (!(al_truthy(member(sym("else"), vars)))))) {
      return cons(null, "Lean verify error: cond requires a binding for else. Use t for the default clause");
    } else {
      return xalScopeCondClauses(tail(clauses), vars, xalScopePush(clause, vars, work));
    }
  }
}

/** Rejects indirect calls where a lexically bound variable appears in call-head position (unsupported in first-order model). */
export function xalCheckCallScopeLoop(work: unknown, vmap: unknown): unknown {
  if ((work === null)) {
    return cons(true, null);
  } else {
    const expr = head(head(work));
    const vars = tail(head(work));
    const rest = tail(work);
    if (vecp(expr)) {
      return xalCheckCallScopeLoop(rest, vmap);
    } else if ((!pairp(expr))) {
      return xalCheckCallScopeLoop(rest, vmap);
    } else {
      const op = head(expr);
      const args = tail(expr);
      if (al_eq(op, sym("quote"))) {
        return xalCheckCallScopeLoop(rest, vmap);
      } else if ((al_eq(op, sym("let")) || al_eq(op, sym("par-let")) || al_eq(op, sym("let*")))) {
        const binds = head(args);
        const rhs = xalScopeLet(binds, vars, al_eq(op, sym("let*")), rest);
        const next = xalScopePush(tail(args), xalBindNames(binds, vars), rhs);
        return xalCheckCallScopeLoop(next, vmap);
      } else if ((al_eq(op, sym("bind")) || al_eq(op, sym("mv-let")))) {
        return xalCheckCallScopeLoop(xalScopePush(tail(tail(args)), xalAppendFast(xalMvBinderSyms(head(args), null), vars), cons(cons(head(tail(args)), vars), rest)), vmap);
      } else if (al_eq(op, sym("lambda"))) {
        const li = xalParseLambdaForm(expr);
        if ((li === null)) {
          return xalCheckCallScopeLoop(rest, vmap);
        } else {
          return xalCheckCallScopeLoop(xalScopePush(al_at(li, 4n), xalAppendFast(al_at(li, 0n), vars), rest), vmap);
        }
      } else if ((pairp(op) && al_eq(head(op), sym("lambda")))) {
        return xalCheckCallScopeLoop(cons(cons(op, vars), xalScopePush(args, vars, rest)), vmap);
      } else if (al_eq(op, sym("cond"))) {
        const res = xalScopeCondClauses(args, vars, rest);
        if (al_truthy(head(res))) {
          return xalCheckCallScopeLoop(tail(res), vmap);
        } else {
          return res;
        }
      } else if ((al_eq(op, sym("case")) || al_eq(op, sym("match")))) {
        return xalCheckCallScopeLoop(xalScopeClauses(tail(args), op, vars, vmap, cons(cons(head(args), vars), rest)), vmap);
      } else if ((al_truthy(member(op, vars)) && (!al_truthy(xalPureSpecialP(op))))) {
        return cons(null, ("Lean verify error: indirect call to local binding " + al_str(op)));
      } else {
        return xalCheckCallScopeLoop(xalScopePush(args, vars, rest), vmap);
      }
    }
  }
}

/** Runs first-order call-head scope auditing across every pure function's body and contracts. */
export function xalCheckDefunScopes(defuns: unknown, vmap: unknown): unknown {
  if ((defuns === null)) {
    return cons(true, null);
  } else {
    const d = head(defuns);
    const params = al_at(d, 1n);
    const work = xalScopePush(al_at(d, 2n), params, xalScopePush(al_at(d, 6n), params, xalScopePush(al_at(d, 7n), cons(sym("result"), params), xalScopePush(al_at(d, 8n), params, null))));
    return xalLetOk((res(xalCheckCallScopeLoop(work, vmap)))(), xalCheckDefunScopes(tail(defuns), vmap));
  }
}

/** Validates law variable lists and runs first-order call-head scope auditing across both sides of every law. */
export function xalCheckLawScopes(laws: unknown, vmap: unknown): unknown {
  if ((laws === null)) {
    return cons(true, null);
  } else {
    const f = head(laws);
    const vars = nth(2n, f);
    return xalLetOk(
      (res(
        (
          (al_truthy(xalProperListP(vars)) && (!(al_truthy(member(true, vars)))))
            ? xalCheckCallScopeLoop(xalScopePush([nth(3n, f), nth(4n, f)], vars, null), vmap)
            : cons(null, "Lean verify error: invalid law variables")
        )
      ))(),
      xalCheckLawScopes(tail(laws), vmap)
    );
  }
}

/** Master hygiene audit checking prelude/type/defun/sibling/law name collisions and lexical call-head shadowing. */
export function xalCheckLeanCollisions(tdecls: unknown, defuns: unknown, laws: unknown, tenv: unknown): unknown {
  const initTop = mapPut(mapPut(new Map(), "AVal", "prelude type AVal"), "aTrue", "prelude abbrev aTrue");
  const tr = xalCheckTdeclsCollisions(tdecls, new Map(), new Map(), initTop);
  if ((al_at(tr, 0n) === null)) {
    return cons(null, al_at(tr, 1n));
  } else {
    const dr = xalCheckDefunsCollisions(defuns, al_at(tr, 1n), new Map());
    if ((al_at(dr, 0n) === null)) {
      return cons(null, al_at(dr, 1n));
    } else {
      const lr = xalCheckLawsCollisions(laws, al_at(dr, 1n), al_at(dr, 2n));
      const vmap = xalTenvVmap(tenv);
      return xalLetOk(
        (drScope(((head(lr) === null) ? lr : xalCheckDefunScopes(defuns, vmap))))(),
        xalCheckLawScopes(laws, vmap)
      );
    }
  }
}

/** Checks whether an `eq` operand is a runtime immediate literal (nil, t, symbol, or 61-bit fixnum) with portable pointer identity. */
export function xalSafeEqImmP(e: unknown): unknown {
  return (
    (e === null)
      ? true
      : (
        al_eq(e, true)
          ? true
          : al_or(
            xalSafeConstForCmp(e, true),
            () => (
              pairp(e)
                ? (
                  al_truthy(xalnTagP(e, sym("quote")))
                    ? (
                      pairp(tail(e))
                        ? (
                          (tail(tail(e)) === null)
                            ? (() => {
                              const q = head(tail(e));
                              return ((q === null) ? true : (symbolp(q) ? true : xalSafeConstForCmp(q, true)));
                            })()
                            : null
                        )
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

/** Static literal division/mod by zero & non-immediate eq check across all expressions and contracts */
export function xalCheckDiv0Loop(stk: unknown): unknown {
  if ((stk === null)) {
    return cons(true, null);
  } else {
    const expr = head(stk);
    const rem = tail(stk);
    if (vecp(expr)) {
      return xalCheckDiv0Loop(rem);
    } else if ((!pairp(expr))) {
      return xalCheckDiv0Loop(rem);
    } else {
      const hd = head(expr);
      if ((!symbolp(hd))) {
        const stk1 = (al_truthy(xalProperListP(expr)) ? xalRevAppend(expr, rem) : rem);
        return xalCheckDiv0Loop(stk1);
      } else if ((al_eq(hd, sym("quote")) || al_eq(hd, sym("__xa_vec_lit")))) {
        return xalCheckDiv0Loop(rem);
      } else if (((al_eq(hd, sym("let")) || al_eq(hd, sym("par-let")) || al_eq(hd, sym("let*"))) &&
        pairp(tail(expr)))) {
        const binds = head(tail(expr));
        const body = tail(tail(expr));
        const stk1 = (al_truthy(xalProperListP(body)) ? xalRevAppend(body, rem) : rem);
        const stk2 = (al_truthy(xalProperListP(binds)) ? xalPushBindVals(binds, stk1) : stk1);
        return xalCheckDiv0Loop(stk2);
      } else if (((al_eq(hd, sym("mv-let")) || al_eq(hd, sym("bind"))) &&
        pairp(tail(expr)) &&
        pairp(tail(tail(expr))))) {
        const stk1 = (al_truthy(xalProperListP(tail(tail(expr)))) ? xalRevAppend(tail(tail(expr)), rem) : rem);
        return xalCheckDiv0Loop(stk1);
      } else if ((al_eq(hd, sym("lambda")) && pairp(tail(expr)) && pairp(tail(tail(expr))))) {
        const rest = tail(tail(expr));
        const body = (
          (pairp(rest) &&
            al_truthy(xalArrowSymP(head(rest))) &&
            pairp(tail(rest)) &&
            pairp(tail(tail(rest))))
            ? tail(tail(rest))
            : rest
        );
        const stk1 = (al_truthy(xalProperListP(body)) ? xalRevAppend(body, rem) : rem);
        return xalCheckDiv0Loop(stk1);
      } else if (al_eq(hd, sym("cond"))) {
        return xalCheckDiv0Loop(xalPushCondClauses(tail(expr), rem));
      } else if ((al_eq(hd, sym("case")) && pairp(tail(expr)))) {
        const scrut = head(tail(expr));
        const stk1 = xalPushCaseClauses(tail(tail(expr)), rem);
        return xalCheckDiv0Loop(cons(scrut, stk1));
      } else if ((al_eq(hd, sym("match")) && pairp(tail(expr)))) {
        const scrut = head(tail(expr));
        const mr = xalPushMatchClauses(tail(tail(expr)), rem);
        const stk1 = (al_truthy(head(mr)) ? tail(mr) : xalPushCaseClauses(tail(tail(expr)), rem));
        return xalCheckDiv0Loop(cons(scrut, stk1));
      } else if ((al_truthy(xalDivOpP(hd)) &&
        (xalProperListLen(expr) === 3n) &&
        al_truthy(xalZeroLitP(nth(2n, expr), xalFxDivOpP(hd))))) {
        return cons(null, "Lean verify error: division/mod by zero");
      } else if ((al_eq(hd, sym("eq")) &&
        (xalProperListLen(expr) === 3n) &&
        (!(al_truthy(xalSafeEqImmP(nth(1n, expr))) || al_truthy(xalSafeEqImmP(nth(2n, expr))))))) {
        return cons(
          null,
          "Lean verify error: eq requires at least one immediate literal (sym/nil/t/fixnum); use = or equal"
        );
      } else {
        const stk1 = (al_truthy(xalProperListP(tail(expr))) ? xalRevAppend(tail(expr), rem) : rem);
        return xalCheckDiv0Loop(stk1);
      }
    }
  }
}

/** Top-level entry running literal div-by-zero and immediate-`eq` checks across all pure forms and contracts. */
export function xalCheckDiv0Forms(forms: unknown, tmap: unknown): unknown {
  return xalCheckDiv0Loop(xalCollectMatchStkLoop(forms, tmap, null));
}

/**
 * Soundness audit for i64-vec-make / i64-vec-ref / i64-vec-set across BOTH typed & untyped defs
 * Seeds `vt` with known parameter types, 61-bit fixnum facts, and length-indexed vector lengths for the standalone typed-vector safety audit.
 */
export function xalBindI64ParamsOnly(params: XalSymlist, ptypes: readonly unknown[], vt: ReadonlyMap<unknown, unknown>, smap: unknown, dmap: unknown, allowBig: boolean): ReadonlyMap<unknown, unknown> {
  if ((params === null)) {
    return vt;
  } else {
    const p = head(params);
    const pt = al_list_head_or(ptypes, null);
    const k = ((pt === null) ? null : xalTypeKind(pt, smap, dmap));
    const vt0 = ((k === null) ? vt : mapPut(vt, p, k));
    const vt1 = ((al_eq(k, sym("int")) && al_truthy(xalIntExactTypeP(pt))) ? xalVtMarkExactInt(vt0, p) : ((al_eq(k, sym("int")) && (allowBig === null)) ? xalVtMarkFix(vt0, p) : vt0));
    const vlen = ((pt === null) ? null : xalPackedVecTypeLen(pt));
    const vt2 = ((vlen === null) ? vt1 : xalVtMarkVlenExact(vt1, p, vlen));
    return xalBindI64ParamsOnly(tail(params), (pairp(ptypes) ? tail(ptypes) : null), vt2, smap, dmap, allowBig);
  }
}

/** Seeds length-indexed packed-vector facts for typed `lambda` parameters during the typed-vector safety audit. */
// local
function xalBindLambdaVlenParams(raw: unknown, vt: unknown): unknown {
  if ((raw === null)) {
    return vt;
  } else {
    const p = head(raw);
    if ((pairp(p) && al_truthy(xalProperListP(p)) && (xalProperListLen(p) === 2n) && symbolp(head(p)))) {
      const vl = xalPackedVecTypeLen(head(tail(p)));
      return xalBindLambdaVlenParams(tail(raw), ((vl === null) ? vt : xalVtMarkVlenExact(vt, head(p), vl)));
    } else {
      return xalBindLambdaVlenParams(tail(raw), vt);
    }
  }
}

/** Collects all bound variable symbols from a list of `match` sub-patterns so stale `vt` facts can be cleared. */
export function xalCollectPatVarsList(pats: unknown, vmap: unknown, acc: unknown): unknown {
  if ((pats === null)) {
    return acc;
  } else {
    return xalCollectPatVarsList(tail(pats), vmap, xalCollectPatVars(head(pats), vmap, acc));
  }
}

/** Collects variable symbols introduced by a `match` pattern (skipping wildcards, quotes, and nullary constructors). */
export function xalCollectPatVars(pat: unknown, vmap: unknown, acc: unknown): unknown {
  if (((pat === null) || al_eq(pat, true) || numberp(pat) || stringp(pat))) {
    return acc;
  } else if (symbolp(pat)) {
    if ((al_eq(pat, sym("_")) ||
      ((!(vmap === null)) && vmap.has(pat) && (al_at((vmap.get(pat) ?? null), 2n) === null)))) {
      return acc;
    } else {
      return cons(pat, acc);
    }
  } else if ((pairp(pat) && al_truthy(xalProperListP(pat)) && symbolp(head(pat)))) {
    if ((al_truthy(xalnTagP(pat, sym("quote"))) || al_eq(head(pat), sym("__xa_vec_lit")))) {
      return acc;
    } else {
      return xalCollectPatVarsList(tail(pat), vmap, acc);
    }
  } else {
    return acc;
  }
}

/** Extracts bare or type-annotated binder symbols from `mv-let`/`bind`/`lambda` parameter lists. */
export function xalExtractBindSyms(raw: unknown, acc: unknown): unknown {
  if ((raw === null)) {
    return acc;
  } else {
    const p = head(raw);
    if (symbolp(p)) {
      return xalExtractBindSyms(tail(raw), cons(p, acc));
    } else if ((pairp(p) && symbolp(head(p)))) {
      return xalExtractBindSyms(tail(raw), cons(head(p), acc));
    } else {
      return xalExtractBindSyms(tail(raw), acc);
    }
  }
}

/** Runs the typed-vector bounds and domain safety audit over a list of expressions. */
export function xalCheckI64vecList(exprs: unknown, vt: unknown, fnName: unknown, vmap: unknown): unknown {
  if ((exprs === null)) {
    return cons(true, null);
  } else {
    return xalLetOk(
      (r(xalCheckI64vecExpr(head(exprs), vt, fnName, vmap)))(),
      xalCheckI64vecList(tail(exprs), vt, fnName, vmap)
    );
  }
}

/** Infers lightweight `'int`/`'float` result kinds for untyped `let` bindings during the typed-vector safety audit. */
export function xalAuditInferValKind(rhs: unknown, vt: unknown): unknown {
  if (symbolp(rhs)) {
    return (vt.get(rhs) ?? null);
  } else if ((pairp(rhs) && al_truthy(xalProperListP(rhs)) && symbolp(head(rhs)))) {
    const hd = head(rhs);
    if ((al_eq(hd, sym("f32-vec-ref")) ||
      al_eq(hd, sym("f32-vec-dot")) ||
      al_eq(hd, sym("f32-vec-sum")))) {
      return sym("float");
    } else if ((al_eq(hd, sym("i32-vec-ref")) ||
      al_eq(hd, sym("i32-vec-dot")) ||
      al_eq(hd, sym("i32-vec-sum")) ||
      al_eq(hd, sym("u8-vec-ref")) ||
      al_eq(hd, sym("u8-vec-find")) ||
      al_eq(hd, sym("u8-vec-sum")) ||
      al_eq(hd, sym("i64-vec-ref")) ||
      al_eq(hd, sym("i64-vec-sum")) ||
      al_eq(hd, sym("i32-vec-len")) ||
      al_eq(hd, sym("u8-vec-len")) ||
      al_eq(hd, sym("f32-vec-len")) ||
      al_eq(hd, sym("i64-vec-len")) ||
      al_eq(hd, sym("+")) ||
      al_eq(hd, sym("-")) ||
      al_eq(hd, sym("*")) ||
      al_eq(hd, sym("/")) ||
      al_eq(hd, sym("mod")))) {
      return sym("int");
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Audits `let`/`let*` initializers for safe typed-vector ops while propagating fix61, length, and interval facts. */
export function xalCheckI64vecLetBindsIn(binds: unknown, vt: unknown, vtCur: unknown, seqP: unknown, boundSet: unknown, fnName: unknown, vmap: unknown): unknown {
  if ((binds === null)) {
    return cons(true, vtCur);
  } else {
    const b = head(binds);
    if ((pairp(b) && (xalProperListLen(b) === 2n))) {
      const evVt = (al_truthy(seqP) ? vtCur : vt);
      const vs = (symbolp(head(b)) ? head(b) : ((pairp(head(b)) && symbolp(head(head(b)))) ? head(head(b)) : null));
      const rhs = head(tail(b));
      return xalLetOk(
        (r(xalCheckI64vecExpr(rhs, evVt, fnName, vmap)))(),
        (() => {
          const vt1 = ((vs === null) ? vtCur : xalVtClearNz(vtCur, vs));
          const rk = ((vs === null) ? null : xalAuditInferValKind(rhs, evVt));
          const vt1b = ((rk === null) ? vt1 : mapPut(vt1, vs, rk));
          const vt2 = (((!(vs === null)) && al_truthy(xalFix61ExprP(rhs, evVt))) ? xalVtMarkFix(vt1b, vs) : vt1b);
          const vt3 = ((vs === null) ? vt2 : xalVtBindI64vecInfoIn(vt2, vs, rhs, evVt, boundSet));
          return xalCheckI64vecLetBindsIn(tail(binds), vt, vt3, seqP, boundSet, fnName, vmap);
        })()
      );
    } else {
      return xalCheckI64vecLetBindsIn(tail(binds), vt, vtCur, seqP, boundSet, fnName, vmap);
    }
  }
}

/** Wrapper around `xal-check-i64vec-let-binds-in` computing the parallel bound-variable set for non-sequential `let`. */
export function xalCheckI64vecLetBinds(binds: unknown, vt: unknown, vtCur: unknown, seqP: unknown, fnName: unknown, vmap: unknown): unknown {
  const boundSet = (al_truthy(seqP) ? null : xalCollectLetBoundSet(binds, new Map()));
  return xalCheckI64vecLetBindsIn(binds, vt, vtCur, seqP, boundSet, fnName, vmap);
}

/** Audits `cond` clauses for typed-vector safety, refining `vt` with each branch predicate and its negation. */
export function xalCheckI64vecCond(clauses: unknown, vt: unknown, fnName: unknown, vmap: unknown): unknown {
  if ((clauses === null)) {
    return cons(true, null);
  } else {
    const cl = head(clauses);
    if ((!(pairp(cl) && al_truthy(xalProperListP(cl))))) {
      return xalCheckI64vecCond(tail(clauses), vt, fnName, vmap);
    } else {
      const test = head(cl);
      const body = tail(cl);
      const isElse = al_eq(test, true);
      return xalLetOk(
        (rt((al_truthy(isElse) ? cons(true, null) : xalCheckI64vecExpr(test, vt, fnName, vmap))))(),
        (() => {
          const vtThen = (al_truthy(isElse) ? vt : xalVtAddNzFromPred(test, vt));
          const rb = xalCheckI64vecList(body, vtThen, fnName, vmap);
          if ((head(rb) === null)) {
            return rb;
          } else if (al_truthy(isElse)) {
            return cons(true, null);
          } else {
            return xalCheckI64vecCond(tail(clauses), xalVtAddNzFromPred([sym("not"), test], vt), fnName, vmap);
          }
        })()
      );
    }
  }
}

/** Audits `case` and `match` arm guards and bodies for typed-vector safety while clearing shadowed pattern vars. */
export function xalCheckI64vecMatchClauses(clauses: unknown, vt: unknown, isMatch: unknown, fnName: unknown, vmap: unknown): unknown {
  if ((clauses === null)) {
    return cons(true, null);
  } else {
    const cl = head(clauses);
    if ((!(pairp(cl) && al_truthy(xalProperListP(cl))))) {
      return xalCheckI64vecMatchClauses(tail(clauses), vt, isMatch, fnName, vmap);
    } else if (al_truthy(isMatch)) {
      const sr = xalSplitMatchClause(cl);
      if ((al_at(sr, 0n) === null)) {
        return xalCheckI64vecMatchClauses(tail(clauses), vt, isMatch, fnName, vmap);
      } else {
        const pat = al_at(sr, 1n);
        const hasg = al_at(sr, 2n);
        const guard = al_at(sr, 3n);
        const body = al_at(sr, 4n);
        const vtArm = xalVtClearSyms(vt, xalCollectPatVars(pat, vmap, null));
        return xalLetOk(
          (rg((al_truthy(hasg) ? xalCheckI64vecExpr(guard, vtArm, fnName, vmap) : cons(true, null))))(),
          (() => {
            const vtBody = (al_truthy(hasg) ? xalVtAddNzFromPred(guard, vtArm) : vtArm);
            return xalLetOk(
              (rb(xalCheckI64vecList(body, vtBody, fnName, vmap)))(),
              xalCheckI64vecMatchClauses(tail(clauses), vt, isMatch, fnName, vmap)
            );
          })()
        );
      }
    } else {
      return xalLetOk(
        (rb(xalCheckI64vecList(tail(cl), vt, fnName, vmap)))(),
        xalCheckI64vecMatchClauses(tail(clauses), vt, isMatch, fnName, vmap)
      );
    }
  }
}

