// [Alien pure view (ts) | 74 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x: any): string => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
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
function al_vec_ref(v: any, i: any): any { // negative i counts from the end; out of range is an error
  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= v.length) throw new Error("Index out of bounds");
  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/**
 * True for the exact borrow head names (lowercased). Matching is by whole name, never by prefix, so `&rest`,
 * `&open` and other `&` markers are never mistaken for a borrow type.
 */
export function xaBorHeadP(s: unknown): unknown {
  return xaStrIn(
    s,
    "&vec",
    "&map",
    "&record",
    "&strbuf",
    "&i64-vec",
    "&f64-vec",
    "&f32-vec",
    "&i32-vec",
    "&u8-vec"
  );
}

/**
 * True when a raw type expression is a borrow type: a bare borrow symbol (`&strbuf`) or an application headed by
 * one (`(&vec i64)`).
 */
export function xaBorTypeP(typ: unknown): unknown {
  if (al_truthy(xaNtNtbP(typ))) {
    return true;
  } else if ((symbolp(typ) && (!(typ === null)))) {
    return xaBorHeadP(stringDowncase(al_str(typ)));
  } else if ((pairp(typ) && symbolp(head(typ)) && (!(head(typ) === null)))) {
    return xaBorHeadP(stringDowncase(al_str(head(typ))));
  } else {
    return null;
  }
}

/** Name of a borrow head with its leading `&` removed (`&vec` -> `vec`). */
export function xaBorTail(s: unknown): unknown {
  const n = al_str(s);
  return al_sub(n, 1n, al_len(n));
}

/**
 * The base type a borrow type erases to: `(&vec T)` -> `(vec T)`, `&strbuf` -> `strbuf`, `(&record ...)` ->
 * `(record ...)`. Any other type is returned unchanged.
 */
export function xaBorErase(typ: unknown): unknown {
  if (al_truthy(xaNtNtbP(typ))) {
    return nth(1n, typ);
  } else if ((xaBorTypeP(typ) === null)) {
    return typ;
  } else if (pairp(typ)) {
    return cons(stringToSymbol(xaBorTail(head(typ))), tail(typ));
  } else {
    return stringToSymbol(xaBorTail(typ));
  }
}

/** The `!` spelling of a borrow type, whose shape rules `xa-type-unique-base` already enforces. */
export function xaBorToBang(typ: unknown): unknown {
  if (pairp(typ)) {
    return cons(stringToSymbol(("!" + xaBorTail(head(typ)))), tail(typ));
  } else {
    return stringToSymbol(("!" + xaBorTail(typ)));
  }
}

/**
 * True when the `!` spelling of a borrow type is a well-formed unique type (the same arities `!` accepts), so
 * `xa-type-unique-base` on it cannot fail.
 */
export function xaBorValidBangP(bang: unknown): unknown {
  if (pairp(bang)) {
    return (
      al_truthy(xaAsmProperListP(bang))
        ? (() => {
          const s = stringDowncase(al_str(head(bang)));
          const base = al_sub(s, 1n, al_len(s));
          const argc = xaListLen(tail(bang));
          if (al_equal(base, "record")) {
            return true;
          } else if (al_equal(base, "vec")) {
            return (al_equal(argc, 1n) || (al_equal(argc, 2n) && al_bool((!(xaVecnParse(bang) === null)))));
          } else if (al_equal(base, "map")) {
            return al_equal(argc, 2n);
          } else if (al_truthy(xaVecnPackedKindP(base))) {
            return (al_equal(argc, 1n) && al_bool((!(xaVecnParse(bang) === null))));
          } else {
            return null;
          }
        })()
        : null
    );
  } else {
    const s = stringDowncase(al_str(bang));
    return xaTypeFbipBaseP(al_sub(s, 1n, al_len(s)));
  }
}

/**
 * Container base code of a borrow type (`"vec"`, `"map"`, `"strbuf"`, a packed kind), raising
 * `Type error: invalid borrow type <t>` for a malformed one.
 */
export function xaBorBase(typ: unknown): unknown {
  const bang = (al_truthy(xaNtNtbP(typ)) ? xaBorToBang(nth(2n, typ)) : xaBorToBang(typ));
  if (al_truthy(xaBorValidBangP(bang))) {
    return xaTypeUniqueBase(bang);
  } else {
    throw new Error(("Type error: invalid borrow type " + al_str(typ)));
  }
}

/** Message for a borrow type outside the top level of a `def` parameter. */
export function xaBorPosMsg(): unknown {
  return "Type error: borrow annotation & is only allowed at the top level of a def parameter";
}

/**
 * Rejects a borrow type in a non-parameter position (a return, binder, field or `&rest` type): returns `t`
 * when `typ` is not a borrow type.
 */
export function xaBorChkNotHere(typ: unknown): unknown {
  if (al_truthy(xaBorTypeP(typ))) {
    throw new Error(xaBorPosMsg());
  } else {
    return true;
  }
}

/** Rejects a borrow type on a lambda or `bind` parameter. */
export function xaBorChkLambdaParam(typ: unknown): unknown {
  if (al_truthy(xaBorTypeP(typ))) {
    throw new Error("Type error: borrow annotation & is not supported in lambda/bind");
  } else {
    return true;
  }
}

/** True for a borrow slot: `(bor . base)` in a uniqueness table or `(bor base fname)` in a checker environment. */
export function xaBorSlotP(x: unknown): unknown {
  return (pairp(x) && al_eq(head(x), sym("bor")));
}

/** Uniqueness-table slot for a borrow parameter of container base `base`. */
export function xaBorMkSlot(base: unknown): unknown {
  return cons(sym("bor"), base);
}

/** Uniqueness-table slot of one parameter's raw type: a base string for `!`, `(bor . base)` for `&`, else nil. */
export function xaBorParamSlot(rawt: unknown): unknown {
  if (al_truthy(xaTypeIsUniqueP(rawt))) {
    return xaTypeUniqueBase(rawt);
  } else if (al_truthy(xaBorTypeP(rawt))) {
    return xaBorMkSlot(xaBorBase(rawt));
  } else {
    return null;
  }
}

/**
 * 60-bit borrow mask of a uniqueness list: bit `i` set for a borrow slot at parameter index `i < 60`. A borrow at
 * index 60 or above is checked inside its unit but never published (a cross-unit caller then consumes, which is
 * sound).
 */
export function xaBorMask(pu: unknown, idx: unknown, acc: unknown): unknown {
  if (((pu === null) || (idx >= 60n))) {
    return acc;
  } else if (al_truthy(xaBorSlotP(head(pu)))) {
    return xaBorMask(tail(pu), (idx + 1n), (acc | al_wrap((1n << (idx & 63n)))));
  } else {
    return xaBorMask(tail(pu), (idx + 1n), acc);
  }
}

/**
 * Decodes a cross-unit borrow mask into a uniqueness list of arity `ar`, keeping every slot `pu0` already gives
 * and turning a set bit over a nil slot into `(bor . "!any")`.
 */
export function xaBorMaskMerge(bmask: unknown, pu0: unknown, idx: unknown, ar: unknown, acc: unknown): unknown {
  if ((idx >= ar)) {
    return reverse(acc);
  } else {
    const s0 = (pairp(pu0) ? head(pu0) : null);
    const bit = (al_bool((idx < 60n)) && al_bool((!(al_equal((bmask & al_wrap((1n << (idx & 63n)))), 0n)))));
    const s1 = ((al_truthy(bit) && (s0 === null)) ? xaBorMkSlot("!any") : s0);
    return xaBorMaskMerge(bmask, (pairp(pu0) ? tail(pu0) : null), (idx + 1n), ar, cons(s1, acc));
  }
}

/**
 * Checker-environment form of a function's uniqueness list: every borrow slot `(bor . base)` becomes
 * `(bor base fname)` so later diagnostics can name the borrowing function.
 */
export function xaBorEnvPu(pu: unknown, fname: unknown, acc: unknown): unknown {
  if ((pu === null)) {
    return reverse(acc);
  } else {
    const s = head(pu);
    return xaBorEnvPu(tail(pu), fname, cons((al_truthy(xaBorSlotP(s)) ? [sym("bor"), tail(s), fname] : s), acc));
  }
}

/** True for a `ubor` checker value (a borrowed container read outside a borrow position). */
export function xaBorValP(v: unknown): unknown {
  return (pairp(v) && al_eq(head(v), sym("ubor")));
}

/** Raises the borrow-escape diagnostic for value `v` with `verb` (`be returned`, `be stored in vec` ...). */
export function xaBorErr(v: unknown, verb: unknown): unknown {
  throw new Error(("Borrow error: borrowed parameter " + (nth(3n, v) + (" of " + (nth(4n, v) + (" cannot " + verb))))));
}

/** Raises the borrow-escape diagnostic for a borrowed environment entry slot `(bor base fname)` read as `nm`. */
export function xaBorErrSlot(nm: unknown, slot: unknown, verb: unknown): unknown {
  return xaBorErr([sym("ubor"), nth(1n, slot), 0n, nm, nth(2n, slot)], verb);
}

/**
 * Reads a borrowed variable: a read inside a closure body is a capture (checked first, so even a borrow position
 * inside a `lambda` is rejected); a borrow position yields `'shared`; anything else yields a `ubor` value.
 */
export function xaBorRead(nm: unknown, slot: unknown, vuid: unknown, borrowP: unknown, env: unknown): unknown {
  if ((vuid < xaUqEnvLamfloor(env))) {
    return xaBorErrSlot(nm, slot, "be captured by a closure");
  } else if (al_truthy(borrowP)) {
    return sym("shared");
  } else {
    return [sym("ubor"), nth(1n, slot), vuid, nm, nth(2n, slot)];
  }
}

/** Environment slot 0 of a borrowed alias bound from `ubor` value `v`: the alias obeys the same rules. */
export function xaBorAliasSlot(v: unknown): unknown {
  return [sym("bor"), nth(1n, v), nth(4n, v)];
}

/** Binds every name of `pnames` as a borrowed alias with slot `slot` (an `mv-let` destructuring a borrowed value). */
export function xaBorBindAliasList(pnames: unknown, vars: unknown, ld: unknown, ad: unknown, uid: unknown, slot: unknown): unknown {
  if ((pnames === null)) {
    return cons(vars, uid);
  } else {
    return xaBorBindAliasList(tail(pnames), xaAvlPut(al_str(head(pnames)), [slot, ld, ad, uid], vars), ld, ad, (uid + 1n), slot);
  }
}

/** Builtins that store an argument inside the container they build or update. */
export function xaBorStoreCtorP(fname: unknown): unknown {
  return (
    stringp(fname)
      ? xaStrIn(
        fname,
        "cons",
        "list",
        "list*",
        "vec",
        "map",
        "make-map",
        "pvec",
        "pvec-conj",
        "pvec-set",
        "append",
        "put",
        "map-put",
        "vec-set",
        "vec-set!",
        "vec-push",
        "vec-make",
        "__xa_par_vec",
        "make-vec",
        "hash-set",
        "send",
        "spawn",
        "atom",
        "reset!",
        "box",
        "set-box!"
      )
      : null
  );
}

/**
 * Decides a `ubor` value reaching a call argument of `fname` at 1-based index `i` with uniqueness slot `pt`:
 * a borrow slot re-lends (accepted, `t`); a result-position form (`return-val`, `values`, `catch-return`)
 * returns it; a constructor stores it; any other slot passes it to a non-borrowing parameter.
 */
export function xaBorCallArg(v: unknown, pt: unknown, i: unknown, fname: unknown): unknown {
  if (al_truthy(xaBorSlotP(pt))) {
    return true;
  } else if (al_truthy(xaStrIn((stringp(fname) ? fname : ""), "return-val", "values", "catch-return"))) {
    return xaBorErr(v, "be returned");
  } else if (((pt === null) && al_truthy(xaBorStoreCtorP(fname)))) {
    return xaBorErr(v, ("be stored in " + fname));
  } else {
    return xaBorErr(v, ("be passed to non-borrowing parameter " + (al_str(i) + (" of " + (stringp(fname) ? fname : "funcall")))));
  }
}

/**
 * Collects `(vuid . name)` for every bare-symbol `!T` variable an argument list lends to a borrow slot of `pu`,
 * so the call's `chk-borrows` frame rejects a sibling argument that consumes or updates it.
 */
export function xaBorCollectLent(args: unknown, pu: unknown, env: unknown, acc: unknown): unknown {
  if (((args === null) || (pu === null))) {
    return acc;
  } else {
    const a0 = head(args);
    if ((al_truthy(xaBorSlotP(head(pu))) && symbolp(a0) && (!(a0 === null)))) {
      const hit = xaAvlGet(al_str(a0), xaUqEnvVars(env));
      if (((!(hit === null)) && stringp(nth(0n, tail(hit))))) {
        return xaBorCollectLent(tail(args), tail(pu), env, cons(cons(nth(3n, tail(hit)), al_str(a0)), acc));
      } else {
        return xaBorCollectLent(tail(args), tail(pu), env, acc);
      }
    } else {
      return xaBorCollectLent(tail(args), tail(pu), env, acc);
    }
  }
}

/** Binder name of the `let` / `let*` frame directly under a `uniq-cast` frame, for the unique-binder diagnostic. */
export function xaBorCastBinder(rem: unknown): unknown {
  if ((rem === null)) {
    return "?";
  } else {
    const fr = head(rem);
    if ((al_eq(head(fr), sym("let-bnd")) || al_eq(head(fr), sym("letstar-bnd")))) {
      return al_str(xaMacBndVar(nth(1n, fr)));
    } else if (al_eq(head(fr), sym("par-branch"))) {
      return ("par-let branch " + al_str(nth(1n, fr)));
    } else {
      return "?";
    }
  }
}

/**
 * Uniqueness-table update for the cross-unit borrow masks ` ?xb <name>` the linker seeded into `globs`: a callee
 * without a local entry in `utbl0` (no XIF1 stub) gets `(bor . "!any")` slots, merged with any ` ?xu` slots
 * `utbl` already holds for it, so a caller lends rather than consumes.
 */
export function xaBorBuildExt(ks: unknown, globs: unknown, funs: unknown, utbl0: unknown, utbl: unknown): unknown {
  if ((ks === null)) {
    return utbl;
  } else {
    const k = head(ks);
    if ((stringp(k) && (al_len(k) >= 6n) && al_truthy(stringEqAt(k, 0n, " ?xb ")))) {
      const nm = al_sub(k, 5n, al_len(k));
      const vhit = xaSbGet(k, globs);
      const bmask = ((vhit === null) ? 0n : tail(vhit));
      const fhit = xaSbGet(nm, funs);
      if ((numberp(bmask) &&
        (bmask > 0n) &&
        (!(fhit === null)) &&
        (xaSbHasP(nm, utbl0) === null) &&
        (nth(1n, tail(fhit)) > 0n))) {
        const old = xaSbGetVal(nm, utbl);
        const pu0 = (pairp(old) ? head(old) : null);
        const pu = xaBorMaskMerge(bmask, pu0, 0n, nth(1n, tail(fhit)), null);
        const ut1 = xaSbPut(" ?has_uniq", true, xaSbPut(nm, cons(pu, (pairp(old) ? tail(old) : null)), utbl));
        return xaBorBuildExt(tail(ks), globs, funs, utbl0, ut1);
      } else {
        return xaBorBuildExt(tail(ks), globs, funs, utbl0, utbl);
      }
    } else {
      return xaBorBuildExt(tail(ks), globs, funs, utbl0, utbl);
    }
  }
}

/**
 * Value of a `drop-shared` frame tagged `tag`: a `ubor` value assigned by `__xa_setq` escapes (`be stored by
 * assignment`), one that is the value arm of `and` / `or` stays borrowed for the enclosing join, and every other
 * dropped value is `'shared`.
 */
export function xaBorDrop(val: unknown, tag: unknown): unknown {
  if ((xaBorValP(val) === null)) {
    return sym("shared");
  } else if (al_eq(tag, sym("setq"))) {
    return xaBorErr(val, "be stored by assignment");
  } else if (al_eq(tag, sym("andor"))) {
    return val;
  } else {
    return sym("shared");
  }
}

/**
 * Value a body-less `cond` clause contributes: its test value when that is borrowed (the clause returns it), else
 * `'shared`.
 */
export function xaBorTv(val: unknown): unknown {
  if (al_truthy(xaBorValP(val))) {
    return val;
  } else {
    return sym("shared");
  }
}

/**
 * Explicit-stack scan: true when any symbol inside a type tree is a borrow head, for positions such as trait method
 * signatures where a borrow may appear at no depth.
 */
export function xaBorTreeHasLoop(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const x = head(stk);
    if ((symbolp(x) && (!(x === null)))) {
      if (al_truthy(xaBorHeadP(stringDowncase(al_str(x))))) {
        return true;
      } else {
        return xaBorTreeHasLoop(tail(stk));
      }
    } else if (pairp(x)) {
      return xaBorTreeHasLoop(cons(head(x), cons(tail(x), tail(stk))));
    } else {
      return xaBorTreeHasLoop(tail(stk));
    }
  }
}

/** Rejects a borrow type anywhere in a trait method's parameter or return types. */
export function xaBorChkTraitSig(ps: unknown, ret: unknown, mdisp: unknown, tdisp: unknown): unknown {
  if (al_truthy(xaBorTreeHasLoop([ps, ret]))) {
    throw new Error(("Trait error: borrow annotation & is not supported in the signature of method " + (mdisp + (" of trait " + tdisp))));
  } else {
    return true;
  }
}

/** Rejects a user type name beginning with `&` (borrow heads are reserved spellings). */
export function xaBorChkTypeName(nm: unknown): unknown {
  if ((stringp(nm) && (al_len(nm) > 0n) && al_equal(al_at(nm, 0n), 38n))) {
    throw new Error("Struct error: type names may not begin with &");
  } else {
    return true;
  }
}

/**
 * The `!T` part of a uniqueness list: borrow slots become nil, and a list with no `!T` slot left becomes nil, for
 * consumers (contract pre-state copies) that only track owned parameters.
 */
export function xaBorUniqOnly(pu: unknown): unknown {
  if ((xaUqAnyNonnullP(pu) === null)) {
    return null;
  } else {
    return xaBorUniqOnlyLoop(pu, null);
  }
}

/** Worker of `xa-bor-uniq-only`. */
export function xaBorUniqOnlyLoop(pu: unknown, acc: unknown): unknown {
  if ((pu === null)) {
    return reverse(acc);
  } else {
    return xaBorUniqOnlyLoop(tail(pu), cons((stringp(head(pu)) ? head(pu) : null), acc));
  }
}

/** `(name . bmask)` pairs of every public function `names` whose uniqueness slots carry a borrow (`UNIQ_BORROW`). */
export function xaBorCollectBexp(names: unknown, utbl: unknown, acc: unknown): unknown {
  if (((names === null) || (utbl === null))) {
    return acc;
  } else {
    const fname = head(names);
    const uhit = (() => {
      const h1 = xaSbGet(fname, utbl);
      if ((h1 === null)) {
        return xaSbGet(stringDowncase(fname), utbl);
      } else {
        return h1;
      }
    })();
    const bm = (((uhit === null) || (tail(uhit) === null)) ? 0n : xaBorMask(head(tail(uhit)), 0n, 0n));
    return xaBorCollectBexp(tail(names), utbl, ((bm > 0n) ? cons(cons(stringDowncase(fname), bm), acc) : acc));
  }
}

/**
 * `(name . bmask)` pairs of the ` ?xb <name>` extern borrow masks this unit's callers were checked against
 * (`UNIQ_BORROW_CHECKED`).
 */
export function xaBorCollectBchk(ks: unknown, globs: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    if ((stringp(k) && (al_len(k) >= 6n) && al_truthy(stringEqAt(k, 0n, " ?xb ")))) {
      const vhit = xaSbGet(k, globs);
      const bm = ((vhit === null) ? 0n : tail(vhit));
      return xaBorCollectBchk(tail(ks), globs, ((numberp(bm) && (bm > 0n)) ? cons(cons(al_sub(k, 5n, al_len(k)), bm), acc) : acc));
    } else {
      return xaBorCollectBchk(tail(ks), globs, acc);
    }
  }
}

/** Checked borrow pairs of a module (empty without globals). */
export function xaBorModBchk(mod: unknown): unknown {
  const globs = xaCmodXcmglobs(mod);
  if ((globs === null)) {
    return null;
  } else {
    return xaBorCollectBchk(mapKeys(globs), globs, null);
  }
}

/** Prepends one `<tag> <name> <mask>` XAO1 line per pair (sorted by name) onto `acc`. */
export function xaBorEmitLines(tag: unknown, pairs: unknown, acc: unknown): unknown {
  if ((pairs === null)) {
    return acc;
  } else {
    const p = head(pairs);
    return xaBorEmitLines(tag, tail(pairs), cons(xaCat5(tag, xaXaoEsc(head(p)), " ", al_str(tail(p)), "\n"), acc));
  }
}

/**
 * XAO1 borrow lines of a unit: `UNIQ_BORROW` for public borrowing functions, `UNIQ_BORROW_CHECKED` for checked
 * externs, each only for a non-zero mask (a borrow-free unit's XAO1 text is unchanged).
 */
export function xaBorFmtXao(pubs: unknown, mod: unknown, acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = xaBorEmitLines("UNIQ_BORROW ", xaXaoSortPairs(xaBorCollectBexp(pubs, xaCmodUtbl(mod), null), null), __th_1);
  return xaBorEmitLines("UNIQ_BORROW_CHECKED ", xaXaoSortPairs(xaBorModBchk(mod), null), __th_2);
}

/**
 * Records an imported sibling's published borrow mask under ` ?xb <name>` (from its XIF1 stub), so this unit's
 * `UNIQ_BORROW_CHECKED` names every borrow its callers relied on. A `&` at index 60 or above has no bit: the stub's
 * slot is dropped to an ordinary parameter by `xa-bor-cap60`.
 */
export function xaBorRecordXb(name: unknown, pu: unknown, mod: unknown): unknown {
  const bm = xaBorMask(pu, 0n, 0n);
  if ((bm > 0n)) {
    return xaCmodUpd(mod, _globs, xaSbPut((" ?xb " + stringDowncase(name)), bm, xaCmodXcmglobs(mod)));
  } else {
    return mod;
  }
}

/**
 * A cross-unit uniqueness list with every borrow slot at index 60 or above turned into an ordinary parameter: such a
 * borrow is never published, so a caller in another unit must consume rather than lend (sound, only less precise).
 */
export function xaBorCap60(pu: unknown, idx: unknown, acc: unknown): unknown {
  if ((pu === null)) {
    return reverse(acc);
  } else {
    return xaBorCap60(tail(pu), (idx + 1n), cons((((idx >= 60n) && al_truthy(xaBorSlotP(head(pu)))) ? null : head(pu)), acc));
  }
}

/**
 * Alias-expanded twin of `xa-bor-chk-trait-sig` over a parsed trait method record `(mlow mdisp params ret ...)`
 * (`params` as `(name . type)` pairs): Pass A runs before alias expansion, so a `(type BV (&vec i64))` alias in a
 * method signature is expanded through the trait context's alias table before the borrow ban is applied.
 */
export function xaBorChkTraitRec(rec: unknown, tdisp: unknown, ctx: unknown): unknown {
  return xaBorChkTraitSig(xaBorExpParamTys(nth(2n, rec), ctx, null), xaTrExpTy(nth(3n, rec), null, ctx), nth(1n, rec), tdisp);
}

/** Alias-expanded types of `(name . type)` parameter pairs. */
export function xaBorExpParamTys(ps: unknown, ctx: unknown, acc: unknown): unknown {
  if ((!pairp(ps))) {
    return reverse(acc);
  } else {
    const p = head(ps);
    return xaBorExpParamTys(tail(ps), ctx, (pairp(p) ? cons(xaTrExpTy(tail(p), null, ctx), acc) : acc));
  }
}

/** 60-bit borrow mask of `fname` in uniqueness table `ut` (0 when `ut` is nil or `fname` has no `&` parameters). */
export function xaBorUtblBmask(fname: unknown, ut: unknown): unknown {
  if ((ut === null)) {
    return 0n;
  } else {
    const uhit = xaUqUtblGet(fname, ut);
    if ((pairp(uhit) && pairp(tail(uhit)) && pairp(head(tail(uhit))))) {
      return xaBorMask(head(tail(uhit)), 0n, 0n);
    } else {
      return 0n;
    }
  }
}

/** Returns `cmod` with cross-unit ` ?xu`/` ?xb` masks merged into its uniqueness table (a no-op when absent). */
export function xaBorCmodWithExt(cmod: unknown): unknown {
  const ut0 = xaCmodUtbl(cmod);
  const ut1 = xaUqBuildTbl(xaCmodXcmfuns(cmod), ut0, xaCmodXcmglobs(cmod));
  if (al_eq(ut1, ut0)) {
    return cmod;
  } else {
    return xaCmodSetUtbl(cmod, ut1);
  }
}

/** True when `th` is a zero-arg compiler-generated `par-let` thunk `(lambda () body)`. */
export function xaBorpThunkP(th: unknown): unknown {
  return (
    pairp(th) &&
    (
      symbolp(head(th)) &&
      (
        al_equal(al_str(head(th)), "lambda") &&
        (
          pairp(tail(th)) &&
          (
            al_bool((nth(1n, th) === null)) &&
            (pairp(tail(tail(th))) && al_bool((tail(tail(tail(th))) === null)))
          )
        )
      )
    )
  );
}

/** True when every element of `ths` is a `(lambda () body)` thunk. */
export function xaBorpThunksP(ths: unknown): unknown {
  if ((ths === null)) {
    return true;
  } else if ((pairp(ths) === null)) {
    return null;
  } else if (al_truthy(xaBorpThunkP(head(ths)))) {
    return xaBorpThunksP(tail(ths));
  } else {
    return null;
  }
}

/** True when `args` of `__xa_par_run` is the compiler-generated shape `((__xa_par_vec (lambda () body) ...))`. */
export function xaBorpShapeP(args: unknown): unknown {
  return (
    pairp(args)
      ? (
        (tail(args) === null)
          ? (() => {
            const v = head(args);
            return (
              pairp(v)
                ? (
                  symbolp(head(v))
                    ? (
                      al_equal(al_str(head(v)), "__xa_par_vec")
                        ? (pairp(tail(v)) ? xaBorpThunksP(tail(v)) : null)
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
  );
}

/** True when `kstk` contains an enclosing `par-branch` frame (lexically nested `par-let`). */
export function xaBorpInBranchP(kstk: unknown): unknown {
  if ((kstk === null)) {
    return null;
  } else if ((pairp(head(kstk)) && al_eq(head(head(kstk)), sym("par-branch")))) {
    return true;
  } else {
    return xaBorpInBranchP(tail(kstk));
  }
}

/** Raises one of the exact Pillar B diagnostics (B1, B2, B3) for a branch index. */
export function xaBorpErr(kind: unknown, ctx: unknown, vnm: unknown): unknown {
  throw new Error((al_eq(kind, sym("b1")) ? ("Borrow error: par-let branch " + (al_str(ctx) + (" cannot return the borrowed variable " + vnm))) : (al_eq(kind, sym("b2")) ? ("Borrow error: par-let branch " + (al_str(ctx) + (" cannot consume or update the outer unique variable " + (vnm + "; par-let branches may only read it")))) : ("Borrow error: par-let branch " + (al_str(ctx) + (" cannot assign the outer variable " + vnm))))));
}

/** Enters a compiler-generated `par-let` under the outer lambda floor, or falls back to closure capture when lexically nested. */
export function xaBorpEval(args: unknown, env: unknown, dead: unknown, uid: unknown, kstk: unknown, state: unknown): unknown {
  if (al_truthy(xaBorpInBranchP(kstk))) {
    return xaUqEvalFnArgs(
      args,
      0n,
      null,
      "__xa_par_run",
      env,
      dead,
      uid,
      cons([sym("ret-shared")], kstk),
      state
    );
  } else {
    const bodies = xaMpatFieldSubs(tail(head(args)), null);
    return xaUqEval(
      head(bodies),
      null,
      env,
      dead,
      uid,
      cons([sym("par-branch"), 1n, tail(bodies), dead, uid, env], kstk),
      state
    );
  }
}

/** Rejects a `par-let` branch result that is a borrowed `ubor` or an outer `!T` owner (`vuid < floor`) with B1. */
export function xaBorpChkResult(i: unknown, val: unknown, floor: unknown): unknown {
  if (al_truthy(xaBorValP(val))) {
    return xaBorpErr(sym("b1"), i, nth(3n, val));
  } else if ((pairp(val) && al_eq(head(val), sym("uvar")) && (nth(2n, val) < floor))) {
    return xaBorpErr(sym("b1"), i, nth(3n, val));
  } else {
    return true;
  }
}

/** Finds the outer variable name bound to `target-uid` in `vars` (or `"?"` if absent). */
export function xaBorpUidName(ks: unknown, vars: unknown, targetUid: unknown): unknown {
  if ((ks === null)) {
    return "?";
  } else {
    const k = head(ks);
    const ent = (vars.get(k) ?? null);
    if ((pairp(ent) && al_equal(nth(3n, ent), targetUid))) {
      return k;
    } else {
      return xaBorpUidName(tail(ks), vars, targetUid);
    }
  }
}

/** Rejects any outer unique variable (`uid < floor` live before `par-let`) consumed inside branch `i` with B2. */
export function xaBorpOuterDead(i: unknown, us: unknown, stop: unknown, preDead: unknown, floor: unknown, env: unknown, found: unknown): unknown {
  if (((us === null) || al_eq(us, stop))) {
    if ((found === null)) {
      return true;
    } else {
      const vars = xaUqEnvVars(env);
      return xaBorpErr(sym("b2"), i, xaBorpUidName(((vars === null) ? null : mapKeys(vars)), vars, found));
    }
  } else {
    const u = head(us);
    const hit = (al_bool((u < floor)) && al_bool((xaUqDeadHasP(u, preDead) === null)));
    return xaBorpOuterDead(i, tail(us), stop, preDead, floor, env, (al_truthy(hit) ? u : found));
  }
}

/** Continuation for a `par-branch` frame: enforces B1/B2 on branch `i`, then advances to the next branch or exits with `'shared`. */
export function xaBorpCont(fr: unknown, val: unknown, dead: unknown, uid: unknown, rem: unknown, state: unknown): unknown {
  const i = nth(1n, fr);
  const bodies = nth(2n, fr);
  const preDead = nth(3n, fr);
  const floor = nth(4n, fr);
  const env = nth(5n, fr);
  const _rchk = xaBorpChkResult(i, val, floor);
  const _dchk = xaBorpOuterDead(i, tail(dead), tail(preDead), preDead, floor, env, null);
  if ((bodies === null)) {
    return xaUqCont(sym("shared"), preDead, uid, rem, state);
  } else {
    return xaUqEval(
      head(bodies),
      null,
      env,
      preDead,
      uid,
      cons([sym("par-branch"), (i + 1n), tail(bodies), preDead, uid, env], rem),
      state
    );
  }
}

/** Rejects `__xa_setq` of a global (`hit` nil) or outer local (`vuid < floor`) inside any enclosing `par-branch` with B3. */
export function xaBorpChkSetq(vn: unknown, hit: unknown, kstk: unknown): unknown {
  if ((kstk === null)) {
    return true;
  } else if ((pairp(head(kstk)) && al_eq(head(head(kstk)), sym("par-branch")))) {
    const fr = head(kstk);
    const i = nth(1n, fr);
    const floor = nth(4n, fr);
    if (((hit === null) || (nth(3n, tail(hit)) < floor))) {
      return xaBorpErr(sym("b3"), i, vn);
    } else {
      return xaBorpChkSetq(vn, hit, tail(kstk));
    }
  } else {
    return xaBorpChkSetq(vn, hit, tail(kstk));
  }
}

/** True when `sk` holds at least one valid PTW container kind (single kind symbol or non-empty `pidx -> kind` map). */
export function xaAirPtwSkNonemptyP(sk: unknown): unknown {
  if ((sk === null)) {
    return null;
  } else if (symbolp(sk)) {
    return xaAirPtwKindOkP(sk);
  } else if (mapp(sk)) {
    return al_bool((al_len(sk) > 0n));
  } else {
    return null;
  }
}

/** Uniform kind symbol when every entry in `kmap` shares one kind, else nil (heterogeneous `'mix` or empty). */
// local
function xaAirPtwKmapUniform(ks: unknown, kmap: unknown, cur: unknown): unknown {
  if ((ks === null)) {
    return cur;
  } else {
    const k = (kmap.get(head(ks)) ?? null);
    if ((k === null)) {
      return null;
    } else if ((cur === null)) {
      return xaAirPtwKmapUniform(tail(ks), kmap, k);
    } else if (al_eq(k, cur)) {
      return xaAirPtwKmapUniform(tail(ks), kmap, cur);
    } else {
      return null;
    }
  }
}

/** Return the single uniform kind symbol of `sk` (for GFP return-kind seeding), or nil for heterogeneous `'mix` maps. */
export function xaAirPtwSkUniform(sk: unknown): unknown {
  if ((sk === null)) {
    return null;
  } else if (symbolp(sk)) {
    if (al_truthy(xaAirPtwKindOkP(sk))) {
      return sk;
    } else {
      return null;
    }
  } else if (mapp(sk)) {
    return xaAirPtwKmapUniform(mapKeys(sk), sk, null);
  } else {
    return null;
  }
}

/** True when at least two entries of `plist` require the same container kind `want-k` (requiring disjoint provenance roots). */
export function xaAirPtwKindDupP(plist: unknown, sk: unknown, wantK: unknown, seen: unknown): unknown {
  if ((plist === null)) {
    return null;
  } else if (al_eq(xaAirPtwParamKind(sk, head(head(plist))), wantK)) {
    if (al_truthy(seen)) {
      return true;
    } else {
      return xaAirPtwKindDupP(tail(plist), sk, wantK, true);
    }
  } else {
    return xaAirPtwKindDupP(tail(plist), sk, wantK, seen);
  }
}

/** Seed entry provenance state `pnm -> ('any . pidx)` for local demand-driven writable-param discovery. */
// local
function xaAirPtwSeedProv(vps: unknown, acc: unknown): unknown {
  if ((vps === null)) {
    return acc;
  } else {
    const p = head(vps);
    return xaAirPtwSeedProv(tail(vps), mapPut(acc, tail(p), cons(sym("any"), head(p))));
  }
}

/** Transfer one block's instructions for local provenance discovery (propagates entry param index across copies and FBIP sets). */
// local
function xaAirPtwProvXfer(insts: unknown, i: unknown, n: unknown, st: unknown): unknown {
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
      return xaAirPtwProvXfer(insts, al_wrap((i + 1n)), n, st1);
    } else if ((al_equal(op, "call.rt") && al_truthy(xaAirPtwFbipRtP(xaAirVCalleeName(args))))) {
      const v = ((pairp(args) && pairp(tail(args))) ? xaAirPwfVar(nth(1n, args)) : null);
      const ve = ((v === null) ? null : (st.get(v) ?? null));
      const st1 = (
        ((!(ve === null)) && (!(dst === null)))
          ? mapPut(st, dst, ve)
          : xaAirPtwKillDsts(xaAirInstDsts(ins), st)
      );
      return xaAirPtwProvXfer(insts, al_wrap((i + 1n)), n, st1);
    } else {
      return xaAirPtwProvXfer(insts, al_wrap((i + 1n)), n, xaAirPtwKillDsts(xaAirInstDsts(ins), st));
    }
  }
}

/** Single RPO pass for local entry-parameter provenance discovery. */
// local
function xaAirPtwProvPass(rpo: unknown, blocks: unknown, preds: unknown, deadf: unknown, exits: unknown, entrySt: unknown, strictP: unknown): unknown {
  if ((rpo === null)) {
    return exits;
  } else {
    const b = head(rpo);
    if (deadf.has(b)) {
      return xaAirPtwProvPass(tail(rpo), blocks, preds, deadf, exits, entrySt, strictP);
    } else {
      const blk = al_vec_ref(blocks, b);
      const es = (preds.get(b) ?? null);
      const bps = xaAirBlkParams(blk);
      const st0 = (((b === 0n) && (es === null)) ? entrySt : ((b === 0n) ? tail(xaAirPtwJoinEdges(es, exits, bps, entrySt, new Map(), null, strictP, deadf)) : (() => {
        const jr = xaAirPtwJoinEdges(es, exits, bps, new Map(), new Map(), true, strictP, deadf);
        return xaAirR2mMergeMap(mapKeys(tail(jr)), tail(jr), xaAirPtwKillParams(bps, head(jr)));
      })()));
      const insts = xaAirBlkInsts(blk);
      const st1 = xaAirPtwProvXfer(insts, 0n, xaAirVNinsts(insts), st0);
      return xaAirPtwProvPass(tail(rpo), blocks, preds, deadf, mapPut(exits, b, st1), entrySt, strictP);
    }
  }
}

/** Bounded fixpoint for local entry-parameter provenance discovery. */
// local
function xaAirPtwProvFp(rpo: unknown, blocks: unknown, preds: unknown, deadf: unknown, est: unknown, exits: unknown, prev: unknown, rounds: unknown): unknown {
  if ((rounds <= 0n)) {
    return null;
  } else {
    const nex = xaAirPtwProvPass(rpo, blocks, preds, deadf, exits, est, al_bool((!(prev === null))));
    if (((!(prev === null)) && al_equal(nex, prev))) {
      return nex;
    } else {
      return xaAirPtwProvFp(rpo, blocks, preds, deadf, est, nex, nex, al_wrap((rounds - 1n)));
    }
  }
}

/** Flatten per-block provenance exits `ex` into a `var -> pidx` map for caller-to-callee argument resolution. */
// local
function xaAirPtwFlatSt(ks: unknown, st: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    const r = xaAirPtwVroot((st.get(k) ?? null));
    return xaAirPtwFlatSt(tail(ks), st, (numberp(r) ? mapPut(acc, k, r) : acc));
  }
}

/** Collect `var -> pidx` across all converged blocks in `ex` (seeded with direct entry params `vps`). */
// local
function xaAirPtwFlatExits(bs: unknown, ex: unknown, acc: unknown): unknown {
  if ((bs === null)) {
    return acc;
  } else {
    const st = (ex.get(head(bs)) ?? null);
    return xaAirPtwFlatExits(tail(bs), ex, ((st === null) ? acc : xaAirPtwFlatSt(mapKeys(st), st, acc)));
  }
}

/** Map each local setter site's container root to its required kind in `kmap`; returns `(kmap . unmatched-p)` or `'conflict`. */
// local
function xaAirPtwSitesKmap(sites: unknown, ex: unknown, kmap: unknown, unm: unknown): unknown {
  if ((sites === null)) {
    return cons(kmap, unm);
  } else {
    const s = head(sites);
    const st = (ex.get(nth(0n, s)) ?? null);
    const ve = ((st === null) ? null : (st.get(nth(4n, s)) ?? null));
    const pidx = xaAirPtwVroot(ve);
    const sk = nth(5n, s);
    if ((!numberp(pidx))) {
      return xaAirPtwSitesKmap(tail(sites), ex, kmap, true);
    } else {
      const old = (kmap.get(pidx) ?? null);
      if (((!(old === null)) && (!(al_eq(old, sk))))) {
        return sym("conflict");
      } else if (((old === null) && (al_len(kmap) >= 4n))) {
        return sym("conflict");
      } else {
        return xaAirPtwSitesKmap(tail(sites), ex, mapPut(kmap, pidx, sk), unm);
      }
    }
  }
}

/** Take at most `n` entries from list `xs` in order. */
// local
function xaAirPtwTakeN(xs: unknown, n: bigint, acc: unknown): unknown {
  if (((xs === null) || (n <= 0n))) {
    return reverse(acc);
  } else {
    return xaAirPtwTakeN(tail(xs), al_wrap((n - 1n)), cons(head(xs), acc));
  }
}

/** Build a uniform `pidx -> sk` map for every `(pidx . _)` in `plist`. */
// local
function xaAirPtwUniformKmap(plist: unknown, sk: unknown, acc: unknown): unknown {
  if ((plist === null)) {
    return acc;
  } else {
    return xaAirPtwUniformKmap(tail(plist), sk, mapPut(acc, head(head(plist)), sk));
  }
}

/** Try uniform-kind prefixes of `vps` of lengths `k..4` in ascending order so unannotated non-container tail params stay out. */
// local
function xaAirPtwTryUniformPrefix(k: unknown, rpo: unknown, blocks: unknown, preds: unknown, deadf: unknown, sites: unknown, vps: unknown, sk0: unknown): unknown {
  if ((k > 4n)) {
    return null;
  } else {
    const vk = xaAirPtwTakeN(vps, k, null);
    if (al_truthy(xaAirPtwLocalSitesOkP(rpo, blocks, preds, deadf, sites, vk, sk0))) {
      return [vk, xaAirPtwUniformKmap(vk, sk0, new Map())];
    } else if ((xaListLen(vk) < k)) {
      return null;
    } else {
      return xaAirPtwTryUniformPrefix(al_wrap((k + 1n)), rpo, blocks, preds, deadf, sites, vps, sk0);
    }
  }
}

/**
 * Discover exact `(plist kmap prov-m)` for one PTW candidate (supports `'mix` kinds and up to 4 writable params), or nil.
 * Uses forward RPO pass `ex1` to seed `prov-m` (and callee-rejoined loop-param sites) so back-edges fed by callee twin
 * returns do not erase entry-param provenance before `prop-kinds`; `xa-air-ptw-verify-fp` enforces full strict soundness.
 */
export function xaAirPtwInferLocal(rpo: unknown, blocks: unknown, preds: unknown, deadf: unknown, sites: unknown, vps: unknown, callees: unknown): unknown {
  const est = xaAirPtwSeedProv(vps, new Map());
  const ex1 = xaAirPtwProvPass(rpo, blocks, preds, deadf, new Map(), est, null);
  const ex = xaAirPtwProvFp(rpo, blocks, preds, deadf, est, ex1, ex1, 7n);
  const pm0 = xaAirPtwFlatSt(mapKeys(est), est, new Map());
  const pm1 = xaAirPtwFlatExits(mapKeys(ex1), ex1, pm0);
  const provM = ((ex === null) ? pm1 : xaAirPtwFlatExits(mapKeys(ex), ex, pm1));
  if ((sites === null)) {
    return [null, new Map(), provM];
  } else if ((ex === null)) {
    return null;
  } else {
    const kr0 = xaAirPtwSitesKmap(sites, ex, new Map(), null);
    const kr = (
      (pairp(kr0) && al_truthy(tail(kr0)) && pairp(callees))
        ? xaAirPtwSitesKmap(sites, ex1, new Map(), null)
        : kr0
    );
    if (al_eq(kr, sym("conflict"))) {
      return null;
    } else if ((!al_truthy(tail(kr)))) {
      const km = head(kr);
      if ((al_len(km) === 0n)) {
        return null;
      } else {
        return [xaAirPtwFilterVps(vps, km, null), km, provM];
      }
    } else if (pairp(callees)) {
      return [xaAirPtwFilterVps(vps, head(kr), null), head(kr), provM];
    } else {
      const sk0 = xaAirPtwSitesKind(sites, null);
      if (((sk0 === null) || al_eq(sk0, sym("mix")))) {
        return null;
      } else {
        const pr = xaAirPtwTryUniformPrefix(1n, rpo, blocks, preds, deadf, sites, vps, sk0);
        if ((pr === null)) {
          return null;
        } else {
          return [nth(0n, pr), nth(1n, pr), provM];
        }
      }
    }
  }
}

/** Merge callee `cplist`/`csk` parameter demands for call args `cargs` into caller `kmap`, or return `'conflict`. */
// local
function xaAirPtwPropMergeArgs(cplist: unknown, cargs: unknown, csk: unknown, provM: unknown, kmap: unknown): unknown {
  if (((cplist === null) || al_eq(kmap, sym("conflict")))) {
    return kmap;
  } else {
    const cidx = head(head(cplist));
    const ck = xaAirPtwParamKind(csk, cidx);
    const ca = nth(cidx, cargs);
    const cv = ((ca === null) ? null : xaAirPwfVar(ca));
    const pidx = ((cv === null) ? null : (provM.get(cv) ?? null));
    if (((ck === null) || (!numberp(pidx)))) {
      return xaAirPtwPropMergeArgs(tail(cplist), cargs, csk, provM, kmap);
    } else {
      const old = (kmap.get(pidx) ?? null);
      if (((!(old === null)) && (!(al_eq(old, ck))))) {
        return sym("conflict");
      } else if (((old === null) && (al_len(kmap) >= 4n))) {
        return sym("conflict");
      } else {
        return xaAirPtwPropMergeArgs(tail(cplist), cargs, csk, provM, mapPut(kmap, pidx, ck));
      }
    }
  }
}

/** Propagate per-param writable kind demands from candidate callees `cs` into caller `kmap` (up to 4 writable params). */
export function xaAirPtwPropCallees(cs: unknown, cands: unknown, provM: unknown, kmap: unknown): unknown {
  if (((cs === null) || al_eq(kmap, sym("conflict")))) {
    return kmap;
  } else {
    const c = head(cs);
    const cr = (cands.get(head(tail(c))) ?? null);
    if (((cr === null) || (!(al_truthy(xaAirPtwSkNonemptyP(al_vec_ref(cr, 3n))))))) {
      return xaAirPtwPropCallees(tail(cs), cands, provM, kmap);
    } else {
      return xaAirPtwPropCallees(tail(cs), cands, provM, xaAirPtwPropMergeArgs(al_vec_ref(cr, 1n), tail(tail(c)), al_vec_ref(cr, 3n), provM, kmap));
    }
  }
}

/**
 * Self-test helper verifying 3-param same-kind pairwise aliasing rejection (`0==1`, `0==2`, `1==2`) and heterogeneous
 * `'mix` kind-map validation (including mixed `{i64, f64, f64}` aliasing rejection) in `xa-air-ptw-call-args-ok-p`.
 */
export function xaAirPtwStMix3OkP(): unknown {
  const st = mapPut(mapPut(mapPut(mapPut(mapPut(new Map(), "a", cons(sym("f64"), "ra")), "b", cons(sym("f64"), "rb")), "c", cons(sym("f64"), "rc")), "iv", cons(sym("i64"), "ri")), "uv", cons(sym("u8"), "ru"));
  const pl3 = [cons(0n, "p0"), cons(1n, "p1"), cons(2n, "p2")];
  const km3 = mapPut(mapPut(mapPut(new Map(), 0n, sym("i64")), 1n, sym("f64")), 2n, sym("u8"));
  const kmDup = mapPut(mapPut(mapPut(new Map(), 0n, sym("i64")), 1n, sym("f64")), 2n, sym("f64"));
  return (
    al_truthy(xaAirPtwCallArgsOkP(pl3, [[sym("var"), "a"], [sym("var"), "b"], [sym("var"), "c"]], st, sym("f64")))
      ? (
        (!(al_truthy(xaAirPtwCallArgsOkP(pl3, [[sym("var"), "a"], [sym("var"), "a"], [sym("var"), "c"]], st, sym("f64")))))
          ? (
            (!(al_truthy(xaAirPtwCallArgsOkP(pl3, [[sym("var"), "a"], [sym("var"), "b"], [sym("var"), "a"]], st, sym("f64")))))
              ? (
                (!(al_truthy(xaAirPtwCallArgsOkP(pl3, [[sym("var"), "a"], [sym("var"), "b"], [sym("var"), "b"]], st, sym("f64")))))
                  ? (
                    al_truthy(xaAirPtwCallArgsOkP(pl3, [[sym("var"), "iv"], [sym("var"), "a"], [sym("var"), "uv"]], st, km3))
                      ? (
                        (!(al_truthy(xaAirPtwCallArgsOkP(pl3, [[sym("var"), "a"], [sym("var"), "iv"], [sym("var"), "uv"]], st, km3))))
                          ? (
                            al_truthy(xaAirPtwCallArgsOkP(pl3, [[sym("var"), "iv"], [sym("var"), "a"], [sym("var"), "b"]], st, kmDup))
                              ? al_bool((!(al_truthy(xaAirPtwCallArgsOkP(pl3, [[sym("var"), "iv"], [sym("var"), "a"], [sym("var"), "a"]], st, kmDup)))))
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
}

