// [Alien pure view (ts) | 225 fns, 0 structs | 23 effectful]
// effects: sys-exec=1, io=4
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
function mapPut(m: any, k: any, v: any): any { const out = new Map(m); out.set(k, v); return out; }
function cons<A, B>(a: A, b: B): [A, B] { return [a, b]; }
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
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/**
 * Builds the struct/ADT table the compiler's xa-mac-collect-structs gives match expansion, from top-level forms only:
 * "s:<name>" -> struct field count, "v:<variant>" -> #(type nfields), "d:<type>" -> #(type variants tparams) with
 * variants #(name nfields field-types) in declaration order, " tp" -> every generic struct/data tparam, and for the
 * alias pass "n:<name>" -> struct/data tparam count, "t:<alias>" -> #(tparams target), " al" -> t when aliases exist.
 */
export function xaeSmvTable(forms: unknown, smap: unknown): unknown {
  return xaeSmvTableLoop(forms, smap, xaeSmvDeclLoop(forms, mapPut(mapPut(new Map(), " tp", new Map()), " smap", smap)));
}

/**
 * Pass 1: records struct/data tparam counts and generic tparams, and top-level type aliases (xa-ta-collect-sd-loop,
 * xa-ta-collect-aliases); malformed declarations are skipped, their own validation reports them.
 */
export function xaeSmvDeclLoop(forms: unknown, tbl: unknown): unknown {
  if (pairp(forms)) {
    const f = head(forms);
    const hn = (
      (pairp(f) && symbolp(head(f)) && pairp(tail(f)) && al_truthy(xaeProperListP(f)))
        ? stringDowncase(al_str(head(f)))
        : ""
    );
    const hdr = (al_equal(hn, "") ? null : xaeSmvTypeHdr(head(tail(f))));
    return xaeSmvDeclLoop(tail(forms), ((hdr === null) ? tbl : ((al_equal(hn, "struct") ||
      al_equal(hn, "defstruct") ||
      al_equal(hn, "data") ||
      al_equal(hn, "newtype")) ? xaeSmvAddTps(mapPut(tbl, ("n:" + head(hdr)), xaeProperListLenLoop(tail(hdr), 0n)), tail(hdr)) : ((al_equal(hn, "type") && (xaeProperListLenLoop(f, 0n) === 3n)) ? mapPut(mapPut(tbl, ("t:" + head(hdr)), [tail(hdr), nth(2n, f)]), " al", true) : tbl))));
  } else {
    return tbl;
  }
}

/** Pass 2: folds xae-smv-table-form over the top-level forms. */
export function xaeSmvTableLoop(forms: unknown, smap: unknown, tbl: unknown): unknown {
  if (pairp(forms)) {
    return xaeSmvTableLoop(tail(forms), smap, xaeSmvTableForm(head(forms), smap, tbl));
  } else {
    return tbl;
  }
}

/**
 * Adds one top-level struct or data declaration; a malformed one is skipped (its own validation reports it) and the
 * first declaration of a name wins.
 */
export function xaeSmvTableForm(f: unknown, smap: unknown, tbl: unknown): unknown {
  if ((pairp(f) && symbolp(head(f)) && pairp(tail(f)) && al_truthy(xaeProperListP(f)))) {
    const hn = stringDowncase(al_str(head(f)));
    const hdr = xaeSmvTypeHdr(head(tail(f)));
    if ((hdr === null)) {
      return tbl;
    } else if ((al_equal(hn, "struct") || al_equal(hn, "defstruct"))) {
      return xaeSmvTableStruct(f, hdr, smap, tbl);
    } else if (al_equal(hn, "data")) {
      return xaeSmvTableData(f, hdr, tbl);
    } else {
      return tbl;
    }
  } else {
    return tbl;
  }
}

/** Leniently parses a struct/data/alias header into (lowercase-name . lowercase-tparams), or nil when malformed. */
export function xaeSmvTypeHdr(hdr: unknown): unknown {
  if ((symbolp(hdr) && (!(hdr === null)))) {
    return cons(stringDowncase(al_str(hdr)), null);
  } else if ((pairp(hdr) &&
    symbolp(head(hdr)) &&
    (!(head(hdr) === null)) &&
    pairp(tail(hdr)) &&
    al_truthy(xaeProperListP(hdr)))) {
    return cons(stringDowncase(al_str(head(hdr))), reverse(xaeCollectSymStrs(tail(hdr), null)));
  } else {
    return null;
  }
}

/** Records every generic type parameter name in the table's " tp" set (the compiler's __all_tparams). */
export function xaeSmvAddTps(tbl: unknown, tps: unknown): unknown {
  if ((tps === null)) {
    return tbl;
  } else {
    return mapPut(tbl, " tp", xaeTparamSet(tps, (tbl.get(" tp") ?? null)));
  }
}

/** Registers a struct's field count, using the evaluator's struct field-list reading (one `(f T)` spec vs a field list). */
export function xaeSmvTableStruct(f: unknown, hdr: unknown, smap: unknown, tbl: unknown): unknown {
  const key = ("s:" + head(hdr));
  const fields = xaeDefstructRawFields(tail(tail(f)), xaeTparamSet(tail(hdr), new Map()), smap);
  const nf = xaeProperListLenLoop(fields, 0n);
  if ((tbl.has(key) || (nf < 0n))) {
    return tbl;
  } else {
    return mapPut(tbl, key, nf);
  }
}

/**
 * Registers an ADT with its variants (field counts and alias-expanded field types); a declaration with a malformed
 * variant or field spec is skipped.
 */
export function xaeSmvTableData(f: unknown, hdr: unknown, tbl: unknown): unknown {
  const tname = head(hdr);
  const vs = (
    tbl.has(("d:" + tname))
      ? sym("bad")
      : xaeSmvVariants(tail(tail(f)), xaeSmvIdSub(tail(hdr), new Map()), tbl, null)
  );
  if (al_eq(vs, sym("bad"))) {
    return tbl;
  } else {
    return xaeSmvPutVars(vs, tname, mapPut(tbl, ("d:" + tname), [tname, vs, tail(hdr)]));
  }
}

/** Parses the variant specs of a data declaration into #(name nfields field-types), or the symbol `bad`. */
export function xaeSmvVariants(vars: unknown, sub: unknown, tbl: unknown, acc: unknown): unknown {
  if ((vars === null)) {
    return reverse(acc);
  } else if ((!pairp(vars))) {
    return sym("bad");
  } else {
    const v = head(vars);
    if ((symbolp(v) && (!(v === null)))) {
      return xaeSmvVariants(tail(vars), sub, tbl, cons([stringDowncase(al_str(v)), 0n, null], acc));
    } else if ((pairp(v) && symbolp(head(v)) && (!(head(v) === null)) && al_truthy(xaeProperListP(v)))) {
      const raws = xaeSmvRawFtypes(tail(v), sub, tbl, null);
      if (al_eq(raws, sym("bad"))) {
        return sym("bad");
      } else {
        return xaeSmvVariants(tail(vars), sub, tbl, cons([stringDowncase(al_str(head(v))), xaeProperListLenLoop(raws, 0n), raws], acc));
      }
    } else {
      return sym("bad");
    }
  }
}

/**
 * True when bare variant field symbol `sp` auto-promotes to a typed field (0-arity declared type, in-scope value
 * generic parameter, or nullary builtin value type), matching `xae-rewrite-fields-type-promote` and the AOT compiler.
 */
export function xaeSmvBarePromP(sp: unknown, sub: unknown, tbl: unknown): boolean {
  if (((sp === null) || al_eq(sp, true))) {
    return null;
  } else {
    const low = stringDowncase(al_str(sp));
    const nar = (tbl.get(("n:" + low)) ?? null);
    const tal = (tbl.get(("t:" + low)) ?? null);
    const sar = xaeLookupTdeclArity(low, (tbl.get(" smap") ?? null));
    if ((!(nar === null))) {
      return al_bool((nar === 0n));
    } else if ((!(tal === null))) {
      return al_bool((al_at(tal, 0n) === null));
    } else if ((!(sar === null))) {
      return al_bool((sar === 0n));
    } else if ((sub.has(low) && (al_len(low) > 0n) && (!(al_at(low, 0n) === 33n)))) {
      return true;
    } else {
      return xaePromotableBuiltinP(sp);
    }
  }
}

/**
 * Field types of a variant's field specs (0 for an untyped field, as xa-mac-struct-rawftypes) after bare-symbol
 * auto-promotion and the compiler's alias pass, or `bad` for a malformed spec.
 */
export function xaeSmvRawFtypes(specs: unknown, sub: unknown, tbl: unknown, acc: unknown): unknown {
  if ((specs === null)) {
    return reverse(acc);
  } else {
    const sp = head(specs);
    if ((symbolp(sp) && (!(sp === null)))) {
      return xaeSmvRawFtypes(tail(specs), sub, tbl, cons((al_truthy(xaeSmvBarePromP(sp, sub, tbl)) ? xaeSmvExpandType(sp, sub, tbl) : 0n), acc));
    } else if ((pairp(sp) && symbolp(head(sp)) && pairp(tail(sp)) && (tail(tail(sp)) === null))) {
      return xaeSmvRawFtypes(tail(specs), sub, tbl, cons(xaeSmvExpandType(head(tail(sp)), sub, tbl), acc));
    } else {
      return sym("bad");
    }
  }
}

/** Registers each variant name of an ADT as "v:<name>" -> #(type nfields), keeping the first owner of a name. */
export function xaeSmvPutVars(vs: unknown, tname: unknown, tbl: unknown): unknown {
  if ((vs === null)) {
    return tbl;
  } else {
    const key = ("v:" + al_at(head(vs), 0n));
    return xaeSmvPutVars(tail(vs), tname, (tbl.has(key) ? tbl : mapPut(tbl, key, [tname, al_at(head(vs), 1n)])));
  }
}

/** Identity substitution of enclosing type parameters, which shadow aliases (xa-ta-tpset-submap). */
export function xaeSmvIdSub(tps: unknown, acc: unknown): unknown {
  if (pairp(tps)) {
    return xaeSmvIdSub(tail(tps), mapPut(acc, head(tps), stringToSymbol(head(tps))));
  } else {
    return acc;
  }
}

/** Applies the compiler's alias pass to a declared type when the program has aliases (it skips the pass otherwise). */
export function xaeSmvExpandType(te: unknown, sub: unknown, tbl: unknown): unknown {
  if (al_truthy((tbl.get(" al") ?? null))) {
    return xaeSmvTa(te, sub, new Map(), tbl, 64n);
  } else {
    return te;
  }
}

/**
 * Mirrors the compiler's type-alias expansion (xa-ta-exp-eval), which rewrites declared types before match expansion:
 * aliases are substituted (`submap` binds shadowing type parameters and alias parameters) and, inside an alias body, a
 * bare non-generic struct/data name becomes `(struct Name)`, an opaque domain for exhaustiveness. Expansion errors
 * (arity, cycles) keep the type as written; the evaluator's alias validation reports them.
 */
export function xaeSmvTa(te: unknown, submap: unknown, vis: unknown, tbl: unknown, fuel: bigint): unknown {
  if ((fuel <= 0n)) {
    return te;
  } else if ((symbolp(te) && (!(te === null)))) {
    const low = stringDowncase(al_str(te));
    const ent = (tbl.get(("t:" + low)) ?? null);
    if (submap.has(low)) {
      return (submap.get(low) ?? null);
    } else if ((ent === null)) {
      if (((al_len(vis) > 0n) && al_equal((tbl.get(("n:" + low)) ?? null), 0n))) {
        return [sym("struct"), te];
      } else {
        return te;
      }
    } else if (((!(al_at(ent, 0n) === null)) || vis.has(low))) {
      return te;
    } else {
      return xaeSmvTa(al_at(ent, 1n), new Map(), mapPut(vis, low, true), tbl, al_wrap((fuel - 1n)));
    }
  } else if ((pairp(te) && symbolp(head(te)) && (!(head(te) === null)) && al_truthy(xaeProperListP(te)))) {
    const hs = stringDowncase(al_str(head(te)));
    const ent = (tbl.get(("t:" + hs)) ?? null);
    if ((al_equal(hs, "struct") || al_equal(hs, "fn"))) {
      return te;
    } else if ((ent === null)) {
      if ((tail(te) === null)) {
        return te;
      } else {
        return cons(head(te), xaeSmvTaList(tail(te), submap, vis, tbl, fuel));
      }
    } else if ((vis.has(hs) ||
      (!(xaeProperListLenLoop(al_at(ent, 0n), 0n) === xaeProperListLenLoop(tail(te), 0n))))) {
      return te;
    } else {
      return xaeSmvTa(al_at(ent, 1n), xaeSmvBindSub(al_at(ent, 0n), xaeSmvTaList(tail(te), submap, vis, tbl, fuel), new Map()), mapPut(vis, hs, true), tbl, al_wrap((fuel - 1n)));
    }
  } else {
    return te;
  }
}

/** Expands each type of a list (alias arguments or constructor arguments) under the current substitution. */
export function xaeSmvTaList(xs: unknown, submap: unknown, vis: unknown, tbl: unknown, fuel: bigint): unknown {
  if (pairp(xs)) {
    return cons(xaeSmvTa(head(xs), submap, vis, tbl, fuel), xaeSmvTaList(tail(xs), submap, vis, tbl, fuel));
  } else {
    return null;
  }
}

/** Binds alias parameters to their expanded argument types (xa-ta-bind-submap). */
export function xaeSmvBindSub(tps: unknown, vals: unknown, acc: unknown): unknown {
  if ((pairp(tps) && pairp(vals))) {
    return xaeSmvBindSub(tail(tps), tail(vals), mapPut(acc, head(tps), head(vals)));
  } else {
    return acc;
  }
}

/** Variant record #(type nfields) of a lowercase name, or nil. */
export function xaeSmvVar(tbl: unknown, nm: string): unknown {
  return (tbl.get(("v:" + nm)) ?? null);
}

/**
 * Mirrors xa-mac-pat-var-sym-p: a symbol other than `_`, `nil` and `t` binds a variable unless, in an ADT match, it
 * names a variant.
 */
export function xaeSmvPvarP(p: unknown, allowAdt: unknown, tbl: unknown): boolean {
  return (
    symbolp(p)
      ? (() => {
        const nm = stringDowncase(al_str(p));
        return (
          al_bool((!(al_equal(nm, "_")))) &&
          (
            al_bool((!(al_equal(nm, "nil")))) &&
            (
              al_bool((!(al_equal(nm, "t")))) &&
              (al_bool((!al_truthy(allowAdt))) || al_bool((xaeSmvVar(tbl, nm) === null)))
            )
          )
        );
      })()
      : null
  );
}

/**
 * Mirrors xa-mac-pat-dup-loop: no pattern binds a variable twice along any `or` path, within the compiler's limits
 * (65536 steps, 512 `or` patterns, 64 queued alternatives).
 */
export function xaeSmvDupLoop(stk: unknown, seen: unknown, alts: unknown, allowAdt: unknown, tbl: unknown, brcnt: bigint, orsteps: bigint, steps: bigint): unknown {
  if ((steps > 65536n)) {
    return xaeRaise("Match pattern complexity limit exceeded");
  } else {
    const nsteps = al_wrap((steps + 1n));
    if ((stk === null)) {
      if ((alts === null)) {
        return true;
      } else {
        return xaeSmvDupLoop(head(head(alts)), tail(head(alts)), tail(alts), allowAdt, tbl, brcnt, orsteps, nsteps);
      }
    } else if (al_truthy(xaeSmvPvarP(head(stk), allowAdt, tbl))) {
      const low = stringDowncase(al_str(head(stk)));
      if (seen.has(low)) {
        return xaeRaise(("Match error: duplicate pattern variable " + al_str(head(stk))));
      } else {
        return xaeSmvDupLoop(tail(stk), mapPut(seen, low, true), alts, allowAdt, tbl, brcnt, orsteps, nsteps);
      }
    } else if (((!pairp(head(stk))) || (!symbolp(head(head(stk)))))) {
      return xaeSmvDupLoop(tail(stk), seen, alts, allowAdt, tbl, brcnt, orsteps, nsteps);
    } else {
      const p = head(stk);
      const rem = tail(stk);
      const hn = stringDowncase(al_str(head(p)));
      if ((!al_truthy(xaeProperListP(tail(p))))) {
        return xaeRaise((al_equal(hn, "or") ? "match: invalid or pattern" : "match: invalid pattern list"));
      } else if (al_equal(hn, "quote")) {
        if ((pairp(tail(p)) && (tail(tail(p)) === null))) {
          return xaeSmvDupLoop(rem, seen, alts, allowAdt, tbl, brcnt, orsteps, nsteps);
        } else {
          return xaeRaise("Match error: quote pattern expects 1 argument");
        }
      } else if (al_equal(hn, "__xa_vec_lit")) {
        return xaeSmvDupLoop(rem, seen, alts, allowAdt, tbl, brcnt, orsteps, nsteps);
      } else if (al_equal(hn, ":")) {
        const sub = (pairp(tail(p)) ? cons(head(tail(p)), rem) : rem);
        return xaeSmvDupLoop(sub, seen, alts, allowAdt, tbl, brcnt, orsteps, nsteps);
      } else if (al_equal(hn, "record")) {
        const it = xaeT18RecExtractItems(tail(p), null, null);
        const ns = xaeT18SmvAddBindersDup(head(it), seen);
        return xaeSmvDupLoop(xaeRevOnto(tail(it), rem), ns, alts, allowAdt, tbl, brcnt, orsteps, nsteps);
      } else if (al_equal(hn, "or")) {
        const nos = al_wrap((orsteps + 1n));
        if ((nos > 512n)) {
          return xaeRaise("Match error: pattern or-expansion limit exceeded");
        } else if ((tail(p) === null)) {
          return xaeSmvDupLoop(rem, seen, alts, allowAdt, tbl, brcnt, nos, nsteps);
        } else {
          const pr = xaeSmvDupPushOr(tail(tail(p)), rem, seen, alts, brcnt);
          return xaeSmvDupLoop(cons(head(tail(p)), rem), seen, head(pr), allowAdt, tbl, tail(pr), nos, nsteps);
        }
      } else {
        return xaeSmvDupLoop(xaeRevOnto(tail(p), rem), seen, alts, allowAdt, tbl, brcnt, orsteps, nsteps);
      }
    }
  }
}

/** Mirrors xa-mac-pat-dup-push-or: queues the other `or` alternatives with the current binder set (64-branch cap). */
export function xaeSmvDupPushOr(args: unknown, rem: unknown, seen: unknown, alts: unknown, brcnt: bigint): unknown {
  if (pairp(args)) {
    const nb = al_wrap((brcnt + 1n));
    if ((nb > 64n)) {
      return xaeRaise("Match error: pattern or-expansion limit exceeded");
    } else {
      return xaeSmvDupPushOr(tail(args), rem, seen, cons(cons(cons(head(args), rem), seen), alts), nb);
    }
  } else {
    return cons(alts, brcnt);
  }
}

/** Mirrors xa-mac-pat-flat-vars-loop: the set of variables a pattern binds (the first alternative of each `or`). */
export function xaeSmvFlatVars(stk: unknown, allowAdt: unknown, tbl: unknown, vset: unknown): unknown {
  if ((stk === null)) {
    return vset;
  } else if (al_truthy(xaeSmvPvarP(head(stk), allowAdt, tbl))) {
    return xaeSmvFlatVars(tail(stk), allowAdt, tbl, mapPut(vset, stringDowncase(al_str(head(stk))), true));
  } else if (((!pairp(head(stk))) || (!symbolp(head(head(stk)))))) {
    return xaeSmvFlatVars(tail(stk), allowAdt, tbl, vset);
  } else {
    const p = head(stk);
    const hn = stringDowncase(al_str(head(p)));
    if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
      return xaeSmvFlatVars(tail(stk), allowAdt, tbl, vset);
    } else if (al_equal(hn, ":")) {
      return xaeSmvFlatVars((pairp(tail(p)) ? cons(head(tail(p)), tail(stk)) : tail(stk)), allowAdt, tbl, vset);
    } else if (al_equal(hn, "record")) {
      const it = xaeT18RecExtractItems(tail(p), null, null);
      return xaeSmvFlatVars(xaeRevOnto(tail(it), tail(stk)), allowAdt, tbl, xaeT18AddBindersSet(head(it), vset));
    } else if (al_equal(hn, "or")) {
      return xaeSmvFlatVars((pairp(tail(p)) ? cons(head(tail(p)), tail(stk)) : tail(stk)), allowAdt, tbl, vset);
    } else {
      return xaeSmvFlatVars(xaeRevOnto(tail(p), tail(stk)), allowAdt, tbl, vset);
    }
  }
}

/** Mirrors xa-mac-collect-ors-loop: the alternative lists of every `or` subpattern, nested ones included. */
export function xaeSmvCollectOrs(stk: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else if (((!pairp(head(stk))) || (!symbolp(head(head(stk)))))) {
    return xaeSmvCollectOrs(tail(stk), acc);
  } else {
    const p = head(stk);
    const hn = stringDowncase(al_str(head(p)));
    if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
      return xaeSmvCollectOrs(tail(stk), acc);
    } else if (al_equal(hn, ":")) {
      return xaeSmvCollectOrs((pairp(tail(p)) ? cons(head(tail(p)), tail(stk)) : tail(stk)), acc);
    } else if (al_equal(hn, "record")) {
      const it = xaeT18RecExtractItems(tail(p), null, null);
      return xaeSmvCollectOrs(xaeRevOnto(tail(it), tail(stk)), acc);
    } else {
      return xaeSmvCollectOrs(xaeRevOnto(tail(p), tail(stk)), (al_equal(hn, "or") ? cons(tail(p), acc) : acc));
    }
  }
}

/**
 * Mirrors xa-mac-check-or-vars-pat: every `or` subpattern is a non-empty proper list whose alternatives all bind the
 * variables of its first alternative.
 */
export function xaeSmvCheckOrVars(pat: unknown, allowAdt: unknown, tbl: unknown): unknown {
  return xaeSmvCheckOrList(xaeSmvCollectOrs([pat], null), allowAdt, tbl);
}

/** Checks each collected `or` alternative list in turn (xa-mac-check-one-or). */
export function xaeSmvCheckOrList(ors: unknown, allowAdt: unknown, tbl: unknown): unknown {
  if ((ors === null)) {
    return true;
  } else if (((head(ors) === null) || (!al_truthy(xaeProperListP(head(ors)))))) {
    return xaeRaise("Match error: invalid or-pattern");
  } else {
    const alts = head(ors);
    const ref = xaeSmvFlatVars([head(alts)], allowAdt, tbl, new Map());
    const _ok = xaeSmvCheckOrAlts(tail(alts), ref, allowAdt, tbl);
    return xaeSmvCheckOrList(tail(ors), allowAdt, tbl);
  }
}

/** Rejects an `or` alternative whose binder set differs from the first alternative's (xa-mac-check-or-alts-loop). */
export function xaeSmvCheckOrAlts(alts: unknown, ref: unknown, allowAdt: unknown, tbl: unknown): unknown {
  if ((alts === null)) {
    return true;
  } else if (al_truthy((() => {
    const vs = xaeSmvFlatVars([head(alts)], allowAdt, tbl, new Map());
    return ((al_len(vs) === al_len(ref)) ? xaeVarKeysInP(mapKeys(vs), ref) : null);
  })())) {
    return xaeSmvCheckOrAlts(tail(alts), ref, allowAdt, tbl);
  } else {
    return xaeRaise("Match error: or-pattern alternatives must bind identical variables");
  }
}

/** Mirrors xa-mac-split-all-clauses: #(pat hasg guard body) per clause, with a bare top-level `else` read as `_`. */
export function xaeSmvSplitAll(cls: unknown, acc: unknown): unknown {
  if (pairp(cls)) {
    const sc = xaeSplitMatchClause(head(cls));
    return xaeSmvSplitAll(tail(cls), cons([xaeNormTopPat(al_at(sc, 0n), null), al_at(sc, 1n), al_at(sc, 2n), al_at(sc, 3n)], acc));
  } else {
    return reverse(acc);
  }
}

/** Mirrors xa-mac-check-clause-dups: binder uniqueness then `or` consistency for every split clause, in order. */
export function xaeSmvCheckDups(scls: unknown, allowAdt: unknown, tbl: unknown): unknown {
  if ((scls === null)) {
    return true;
  } else {
    const pat = al_at(head(scls), 0n);
    const _d = xaeSmvDupLoop([pat], new Map(), null, allowAdt, tbl, 1n, 0n, 0n);
    const _o = xaeSmvCheckOrVars(pat, allowAdt, tbl);
    return xaeSmvCheckDups(tail(scls), allowAdt, tbl);
  }
}

/**
 * Mirrors xa-mac-adt-detect-pat: the data record of the first variant a top-level pattern (or a top-level `or`
 * alternative) names, or nil.
 */
export function xaeSmvDetectPat(stk: unknown, tbl: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else if ((pairp(head(stk)) && symbolp(head(head(stk))))) {
    const pat = head(stk);
    const hn = stringDowncase(al_str(head(pat)));
    if (al_equal(hn, "or")) {
      return xaeSmvDetectPat(append((al_truthy(xaeProperListP(tail(pat))) ? tail(pat) : null), tail(stk)), tbl);
    } else {
      const v = xaeSmvVar(tbl, hn);
      if ((v === null)) {
        return xaeSmvDetectPat(tail(stk), tbl);
      } else {
        return (tbl.get(("d:" + al_at(v, 0n))) ?? null);
      }
    }
  } else if (symbolp(head(stk))) {
    const sn = stringDowncase(al_str(head(stk)));
    if ((al_equal(sn, "_") || al_equal(sn, "else") || al_equal(sn, "t") || al_equal(sn, "nil"))) {
      return xaeSmvDetectPat(tail(stk), tbl);
    } else {
      const v = xaeSmvVar(tbl, sn);
      if ((v === null)) {
        return xaeSmvDetectPat(tail(stk), tbl);
      } else {
        return (tbl.get(("d:" + al_at(v, 0n))) ?? null);
      }
    }
  } else {
    return xaeSmvDetectPat(tail(stk), tbl);
  }
}

/** Mirrors xa-mac-adt-detect: the data record of the first clause whose top-level pattern names a variant. */
export function xaeSmvDetect(cls: unknown, tbl: unknown): unknown {
  if (pairp(cls)) {
    const hit = (pairp(head(cls)) ? xaeSmvDetectPat([head(head(cls))], tbl) : null);
    if ((hit === null)) {
      return xaeSmvDetect(tail(cls), tbl);
    } else {
      return hit;
    }
  } else {
    return null;
  }
}

/** Mirrors xa-mac-has-any-adt-pat: does a variant name appear at any depth of a pattern (outside quoted data)? */
export function xaeSmvAnyAdtPat(stk: unknown, tbl: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else if ((pairp(head(stk)) && symbolp(head(head(stk))))) {
    const pat = head(stk);
    const hn = stringDowncase(al_str(head(pat)));
    if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
      return xaeSmvAnyAdtPat(tail(stk), tbl);
    } else if (al_equal(hn, ":")) {
      return xaeSmvAnyAdtPat((pairp(tail(pat)) ? cons(head(tail(pat)), tail(stk)) : tail(stk)), tbl);
    } else if (al_equal(hn, "record")) {
      const it = xaeT18RecExtractItems(tail(pat), null, null);
      return xaeSmvAnyAdtPat(append(tail(it), tail(stk)), tbl);
    } else if ((!(xaeSmvVar(tbl, hn) === null))) {
      return true;
    } else {
      return xaeSmvAnyAdtPat(append((al_truthy(xaeProperListP(tail(pat))) ? tail(pat) : null), tail(stk)), tbl);
    }
  } else if (symbolp(head(stk))) {
    const sn = stringDowncase(al_str(head(stk)));
    if ((al_equal(sn, "_") || al_equal(sn, "else") || al_equal(sn, "t") || al_equal(sn, "nil"))) {
      return xaeSmvAnyAdtPat(tail(stk), tbl);
    } else if ((!(xaeSmvVar(tbl, sn) === null))) {
      return true;
    } else {
      return xaeSmvAnyAdtPat(tail(stk), tbl);
    }
  } else {
    return xaeSmvAnyAdtPat(tail(stk), tbl);
  }
}

/** Mirrors xa-mac-has-any-adt-p over raw match clauses. */
export function xaeSmvAnyAdt(cls: unknown, tbl: unknown): unknown {
  if ((!pairp(cls))) {
    return null;
  } else if ((pairp(head(cls)) && al_truthy(xaeSmvAnyAdtPat([head(head(cls))], tbl)))) {
    return true;
  } else {
    return xaeSmvAnyAdt(tail(cls), tbl);
  }
}

/** Mirrors xa-mac-adt-simple-fields-p: every field pattern is a plain variable or `_` (no literal or variant). */
export function xaeSmvSimpleFieldsP(pats: unknown, tbl: unknown): unknown {
  if ((!pairp(pats))) {
    return true;
  } else if (symbolp(head(pats))) {
    const nm = stringDowncase(al_str(head(pats)));
    if ((al_equal(nm, "nil") || al_equal(nm, "t") || (!(xaeSmvVar(tbl, nm) === null)))) {
      return null;
    } else {
      return xaeSmvSimpleFieldsP(tail(pats), tbl);
    }
  } else {
    return null;
  }
}

/** Structural membership (`equal`) of a pattern among earlier unguarded arm patterns (xa-mac-adt-pat-in-list-p). */
export function xaeSmvMemberP(p: unknown, ps: unknown): unknown {
  if ((ps === null)) {
    return null;
  } else if (al_equal(p, head(ps))) {
    return true;
  } else {
    return xaeSmvMemberP(p, tail(ps));
  }
}

/** Field-count check shared by ADT arm validation: raises the compiler's "expects N fields" message on a mismatch. */
export function xaeSmvChkArity(hn: string, v: unknown, got: bigint): unknown {
  if ((got === al_at(v, 1n))) {
    return true;
  } else {
    return xaeRaise(("Match error: variant " + hn + " expects " + al_str(al_at(v, 1n)) + " fields, got " + al_str(got)));
  }
}

/**
 * Mirrors xa-mac-adt-or-check2: validates the alternatives of a top-level ADT `or` arm (variant membership, field
 * counts, duplicates against earlier arms) and returns #(seen seenpats owild).
 */
export function xaeSmvOrCheck(stk: unknown, tname: unknown, tbl: unknown, hasg: unknown, preseen: unknown, seen: unknown, seenpats: unknown, owild: unknown): unknown {
  if ((stk === null)) {
    return [seen, seenpats, owild];
  } else {
    const p = head(stk);
    const rem = tail(stk);
    if (((p === null) || (symbolp(p) && al_equal(stringDowncase(al_str(p)), "nil")))) {
      return xaeRaise("Match error: invalid nil pattern in data match");
    } else if ((pairp(p) && symbolp(head(p)))) {
      const hn = stringDowncase(al_str(head(p)));
      const fargs = tail(p);
      if ((!al_truthy(xaeProperListP(fargs)))) {
        return xaeRaise("Match error: invalid pattern list in data match");
      } else if (al_equal(hn, "or")) {
        if ((fargs === null)) {
          return xaeRaise("Match error: empty or-pattern in data match");
        } else {
          return xaeSmvOrCheck(append(fargs, rem), tname, tbl, hasg, preseen, seen, seenpats, owild);
        }
      } else {
        const v = xaeSmvVar(tbl, hn);
        if ((v === null)) {
          return xaeRaise(("Match error: unknown variant " + hn));
        } else if ((!(al_equal(al_at(v, 0n), tname)))) {
          return xaeRaise(("Match error: variant " + hn + " does not belong to data type " + tname));
        } else if ((!(al_truthy(xaeSmvChkArity(hn, v, xaeProperListLenLoop(fargs, 0n)))))) {
          return null;
        } else if (preseen.has(hn)) {
          return xaeRaise(("Match error: duplicate pattern for variant " + hn));
        } else if (((!al_truthy(hasg)) && al_truthy(xaeSmvMemberP(p, seenpats)))) {
          return xaeRaise(("Match error: duplicate pattern for variant " + hn));
        } else {
          return xaeSmvOrCheck(rem, tname, tbl, hasg, preseen, (
            ((!al_truthy(hasg)) && al_truthy(xaeSmvSimpleFieldsP(fargs, tbl)))
              ? mapPut(seen, hn, true)
              : seen
          ), (al_truthy(hasg) ? seenpats : cons(p, seenpats)), owild);
        }
      }
    } else if (symbolp(p)) {
      const sn = stringDowncase(al_str(p));
      const v = (al_equal(sn, "t") ? null : xaeSmvVar(tbl, sn));
      if (al_equal(sn, "t")) {
        return xaeSmvOrCheck(rem, tname, tbl, hasg, preseen, seen, seenpats, owild);
      } else if ((v === null)) {
        return xaeSmvOrCheck(rem, tname, tbl, hasg, preseen, seen, seenpats, true);
      } else if ((!(al_equal(al_at(v, 0n), tname)))) {
        return xaeRaise(("Match error: variant " + sn + " does not belong to data type " + tname));
      } else if ((!(al_at(v, 1n) === 0n))) {
        return xaeRaise(("Match error: variant " + sn + " expects " + al_str(al_at(v, 1n)) + " fields, got 0"));
      } else if (preseen.has(sn)) {
        return xaeRaise(("Match error: duplicate pattern for variant " + sn));
      } else if (((!al_truthy(hasg)) && al_truthy(xaeSmvMemberP(p, seenpats)))) {
        return xaeRaise(("Match error: duplicate pattern for variant " + sn));
      } else {
        return xaeSmvOrCheck(rem, tname, tbl, hasg, preseen, (al_truthy(hasg) ? seen : mapPut(seen, sn, true)), (al_truthy(hasg) ? seenpats : cons(p, seenpats)), owild);
      }
    } else {
      return xaeRaise("Match error: invalid pattern in data match");
    }
  }
}

/**
 * Mirrors xa-mac-adt-validate-scls over clauses whose top-level `t`/`else` read as `_`: rejects `nil` patterns,
 * unknown or foreign variants, wrong field counts, duplicate variant arms and arms after an unguarded wildcard, and
 * returns #(seen haswild) for the exhaustiveness check.
 */
export function xaeSmvAdtValidate(scls: unknown, tname: unknown, tbl: unknown, seen: unknown, seenpats: unknown, haswild: unknown): unknown {
  if ((scls === null)) {
    return [seen, haswild];
  } else if (al_truthy(haswild)) {
    return xaeRaise("Match error: unreachable arm after wildcard");
  } else {
    const sc = head(scls);
    const pat = al_at(sc, 0n);
    const hasg = al_at(sc, 1n);
    if (((pat === null) || (symbolp(pat) && al_equal(stringDowncase(al_str(pat)), "nil")))) {
      return xaeRaise("Match error: invalid nil pattern in data match");
    } else if ((pairp(pat) && symbolp(head(pat)))) {
      const hn = stringDowncase(al_str(head(pat)));
      const fargs = tail(pat);
      if ((!al_truthy(xaeProperListP(fargs)))) {
        return xaeRaise("Match error: invalid pattern list in data match");
      } else if (al_equal(hn, "or")) {
        if ((fargs === null)) {
          return xaeRaise("Match error: empty or-pattern in data match");
        } else {
          const ores = xaeSmvOrCheck(fargs, tname, tbl, hasg, seen, seen, seenpats, null);
          return xaeSmvAdtValidate(tail(scls), tname, tbl, al_at(ores, 0n), al_at(ores, 1n), (((!al_truthy(hasg)) && al_truthy(al_at(ores, 2n))) ? true : haswild));
        }
      } else {
        const v = xaeSmvVar(tbl, hn);
        if ((v === null)) {
          return xaeRaise(("Match error: unknown variant " + hn));
        } else if ((!(al_equal(al_at(v, 0n), tname)))) {
          return xaeRaise(("Match error: variant " + hn + " does not belong to data type " + tname));
        } else if ((!(al_truthy(xaeSmvChkArity(hn, v, xaeProperListLenLoop(fargs, 0n)))))) {
          return null;
        } else if (seen.has(hn)) {
          return xaeRaise(("Match error: duplicate pattern for variant " + hn));
        } else if (((!al_truthy(hasg)) && al_truthy(xaeSmvMemberP(pat, seenpats)))) {
          return xaeRaise(("Match error: duplicate pattern for variant " + hn));
        } else {
          return xaeSmvAdtValidate(tail(scls), tname, tbl, (
            ((!al_truthy(hasg)) && al_truthy(xaeSmvSimpleFieldsP(fargs, tbl)))
              ? mapPut(seen, hn, true)
              : seen
          ), (al_truthy(hasg) ? seenpats : cons(pat, seenpats)), haswild);
        }
      }
    } else if (symbolp(pat)) {
      const sn = stringDowncase(al_str(pat));
      const wild = (al_equal(sn, "_") || (al_equal(sn, "else") || al_equal(sn, "t")));
      const v = (al_truthy(wild) ? null : xaeSmvVar(tbl, sn));
      if ((v === null)) {
        return xaeSmvAdtValidate(tail(scls), tname, tbl, seen, seenpats, (al_truthy(hasg) ? haswild : true));
      } else if ((!(al_equal(al_at(v, 0n), tname)))) {
        return xaeRaise(("Match error: variant " + sn + " does not belong to data type " + tname));
      } else if ((!(al_at(v, 1n) === 0n))) {
        return xaeRaise(("Match error: variant " + sn + " expects " + al_str(al_at(v, 1n)) + " fields, got 0"));
      } else if (seen.has(sn)) {
        return xaeRaise(("Match error: duplicate pattern for variant " + sn));
      } else if (((!al_truthy(hasg)) && al_truthy(xaeSmvMemberP(pat, seenpats)))) {
        return xaeRaise(("Match error: duplicate pattern for variant " + sn));
      } else {
        return xaeSmvAdtValidate(tail(scls), tname, tbl, (al_truthy(hasg) ? seen : mapPut(seen, sn, true)), (al_truthy(hasg) ? seenpats : cons(pat, seenpats)), haswild);
      }
    } else {
      return xaeRaise("Match error: invalid pattern in data match");
    }
  }
}

/** Mirrors xa-mac-adt-collect-sub-or for one variant: the field-pattern lists of the matching `or` alternatives. */
export function xaeSmvSubOr(alts: unknown, vn: string, acc: unknown): unknown {
  if (pairp(alts)) {
    const p = head(alts);
    if ((pairp(p) && symbolp(head(p)) && al_equal(stringDowncase(al_str(head(p))), "or"))) {
      return xaeSmvSubOr(append(tail(p), tail(alts)), vn, acc);
    } else if ((pairp(p) && symbolp(head(p)) && al_equal(stringDowncase(al_str(head(p))), vn))) {
      return xaeSmvSubOr(tail(alts), vn, cons(tail(p), acc));
    } else if ((symbolp(p) && al_equal(stringDowncase(al_str(p)), vn))) {
      return xaeSmvSubOr(tail(alts), vn, cons(null, acc));
    } else {
      return xaeSmvSubOr(tail(alts), vn, acc);
    }
  } else {
    return acc;
  }
}

/** Mirrors xa-mac-adt-ung-vrows: the field-pattern rows of the unguarded arms naming variant `vn` (in any order). */
export function xaeSmvUngRows(scls: unknown, vn: string, acc: unknown): unknown {
  if ((scls === null)) {
    return acc;
  } else {
    const pat = al_at(head(scls), 0n);
    return xaeSmvUngRows(tail(scls), vn, (al_truthy(al_at(head(scls), 1n)) ? acc : ((pairp(pat) && symbolp(head(pat))) ? (() => {
      const hn = stringDowncase(al_str(head(pat)));
      if (al_equal(hn, "or")) {
        return xaeSmvSubOr(tail(pat), vn, acc);
      } else if (al_equal(hn, vn)) {
        return cons(tail(pat), acc);
      } else {
        return acc;
      }
    })() : ((symbolp(pat) && al_equal(stringDowncase(al_str(pat)), vn)) ? cons(null, acc) : acc))));
  }
}

/** Mirrors xa-mac-mat-targ-for: the type argument bound to ADT type parameter `s` (0 when unknown), else `rt`. */
export function xaeSmvTargFor(s: string, rt: unknown, tps: unknown, targs: unknown): unknown {
  if ((!pairp(tps))) {
    return rt;
  } else if (al_equal(s, head(tps))) {
    if (pairp(targs)) {
      return head(targs);
    } else {
      return 0n;
    }
  } else {
    return xaeSmvTargFor(s, rt, tail(tps), (pairp(targs) ? tail(targs) : null));
  }
}

/** Mirrors xa-mac-mat-subst-eval: substitutes an ADT's type parameters in a raw field type (heads are kept). */
export function xaeSmvSubst(rt: unknown, tps: unknown, targs: unknown): unknown {
  if ((symbolp(rt) && (!(rt === null)))) {
    return xaeSmvTargFor(stringDowncase(al_str(rt)), rt, tps, targs);
  } else if ((pairp(rt) && pairp(tail(rt)) && al_truthy(xaeProperListP(rt)))) {
    return cons(head(rt), xaeSmvDomains(tail(rt), tps, targs));
  } else {
    return rt;
  }
}

/** Mirrors xa-mac-mat-field-domains for source declarations: raw field types instantiated with type arguments. */
export function xaeSmvDomains(raws: unknown, tps: unknown, targs: unknown): unknown {
  if (pairp(raws)) {
    return cons(xaeSmvSubst(head(raws), tps, targs), xaeSmvDomains(tail(raws), tps, targs));
  } else {
    return null;
  }
}

/**
 * Mirrors xa-mac-mat-resolve: (data-record . type-args) for a column type naming a declared ADT; a type parameter
 * (the definition's own, or a generic struct/data tparam no declared nullary type of the same name shadows), a builtin,
 * a struct, an alias-wrapped `(struct Name)` or an unknown (0) type is an open domain (nil).
 */
export function xaeSmvResolve(rt: unknown, tbl: unknown, fntps: unknown): unknown {
  if ((rt === null)) {
    return null;
  } else if (symbolp(rt)) {
    const s = stringDowncase(al_str(rt));
    if ((((tbl.get(" tp") ?? null).has(s) && (!(al_equal((tbl.get(("n:" + s)) ?? null), 0n)))) ||
      fntps.has(s))) {
      return null;
    } else {
      const d = (tbl.get(("d:" + s)) ?? null);
      if ((d === null)) {
        return null;
      } else {
        return cons(d, null);
      }
    }
  } else if ((pairp(rt) && symbolp(head(rt)) && (!(head(rt) === null)) && al_truthy(xaeProperListP(rt)))) {
    const d = (tbl.get(("d:" + stringDowncase(al_str(head(rt))))) ?? null);
    if ((d === null)) {
      return null;
    } else {
      return cons(d, tail(rt));
    }
  } else {
    return null;
  }
}

/** Mirrors xa-mac-mat-is-wild-p: `_` and binder symbols are wildcards; `nil`, `t`, literals and variants are not. */
export function xaeSmvWildP(p: unknown, tbl: unknown): boolean {
  if (symbolp(p)) {
    const sn = stringDowncase(al_str(p));
    if (al_equal(sn, "_")) {
      return true;
    } else if ((al_equal(sn, "nil") || al_equal(sn, "t"))) {
      return null;
    } else {
      return al_bool((xaeSmvVar(tbl, sn) === null));
    }
  } else {
    return null;
  }
}

/** Tests whether some matrix row holds only wildcards (xa-mac-mat-any-wild-row-p). */
export function xaeSmvWildRowP(rows: unknown, tbl: unknown): unknown {
  if ((rows === null)) {
    return null;
  } else if (al_truthy(xaeSmvAllWildP(head(rows), tbl))) {
    return true;
  } else {
    return xaeSmvWildRowP(tail(rows), tbl);
  }
}

/** Tests whether every cell of a matrix row is a wildcard (xa-mac-mat-row-wild-p). */
export function xaeSmvAllWildP(row: unknown, tbl: unknown): unknown {
  if ((!pairp(row))) {
    return true;
  } else if (al_truthy(xaeSmvWildP(head(row), tbl))) {
    return xaeSmvAllWildP(tail(row), tbl);
  } else {
    return null;
  }
}

/** Builds `n` wildcard cells (xa-mac-mat-mk-wilds). */
export function xaeSmvWilds(n: bigint, acc: unknown): unknown {
  if ((n <= 0n)) {
    return acc;
  } else {
    return xaeSmvWilds(al_wrap((n - 1n)), cons(sym("_"), acc));
  }
}

/** Mirrors xa-mac-mat-replace-col: replaces column `c` of a row with the spliced list `sub`. */
export function xaeSmvReplaceCol(row: unknown, c: bigint, sub: unknown, acc: unknown): unknown {
  if ((!pairp(row))) {
    return reverse(acc);
  } else if ((c === 0n)) {
    return xaeSmvReplaceCol(tail(row), al_wrap((c - 1n)), sub, xaeRevOnto(sub, acc));
  } else {
    return xaeSmvReplaceCol(tail(row), al_wrap((c - 1n)), sub, cons(head(row), acc));
  }
}

/** Mirrors xa-mac-mat-flat-ors: nested `or` cells flattened into one alternative list. */
export function xaeSmvFlatOrs(stk: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return reverse(acc);
  } else if ((pairp(head(stk)) &&
    symbolp(head(head(stk))) &&
    al_equal(stringDowncase(al_str(head(head(stk)))), "or"))) {
    return xaeSmvFlatOrs(append(tail(head(stk)), tail(stk)), acc);
  } else {
    return xaeSmvFlatOrs(tail(stk), cons(head(stk), acc));
  }
}

/** Mirrors xa-mac-mat-expand-col-rows: one row per `or` alternative in column `c`. */
export function xaeSmvExpandRows(rows: unknown, c: bigint, acc: unknown): unknown {
  if ((rows === null)) {
    return reverse(acc);
  } else {
    const pc = nth(c, head(rows));
    if ((pairp(pc) && symbolp(head(pc)) && al_equal(stringDowncase(al_str(head(pc))), "or"))) {
      return xaeSmvExpandRows(tail(rows), c, xaeSmvExpandAlts(head(rows), c, xaeSmvFlatOrs(tail(pc), null), acc));
    } else {
      return xaeSmvExpandRows(tail(rows), c, cons(head(rows), acc));
    }
  }
}

/** Pushes one copy of `row` per alternative placed in column `c` (xa-mac-mat-expand-col-alts). */
export function xaeSmvExpandAlts(row: unknown, c: bigint, alts: unknown, acc: unknown): unknown {
  if ((alts === null)) {
    return acc;
  } else {
    return xaeSmvExpandAlts(row, c, tail(alts), cons(xaeSmvReplaceCol(row, c, [head(alts)], null), acc));
  }
}

/** Mirrors xa-mac-mat-find-col: the leftmost column holding a non-wildcard cell, or -1. */
export function xaeSmvFindCol(rows: unknown, c: bigint, ncols: bigint, tbl: unknown): unknown {
  if ((c >= ncols)) {
    return -1n;
  } else if (al_truthy(xaeSmvColNonwildP(rows, c, tbl))) {
    return c;
  } else {
    return xaeSmvFindCol(rows, al_wrap((c + 1n)), ncols, tbl);
  }
}

/** Tests whether column `c` holds a non-wildcard cell in some row (xa-mac-mat-col-has-nonwild-p). */
export function xaeSmvColNonwildP(rows: unknown, c: bigint, tbl: unknown): unknown {
  if ((rows === null)) {
    return null;
  } else if (al_truthy(xaeSmvWildP(nth(c, head(rows)), tbl))) {
    return xaeSmvColNonwildP(tail(rows), c, tbl);
  } else {
    return true;
  }
}

/**
 * Mirrors xa-mac-mat-spec-rows: specializes column `c` on variant `vname` of arity `varity`; a nil `vname` keeps
 * only the wildcard rows (the default matrix of an open domain).
 */
export function xaeSmvSpecRows(rows: unknown, c: bigint, vname: unknown, varity: bigint, tbl: unknown, acc: unknown): unknown {
  if ((rows === null)) {
    return reverse(acc);
  } else {
    const row = head(rows);
    const pc = nth(c, row);
    if (al_truthy(xaeSmvWildP(pc, tbl))) {
      return xaeSmvSpecRows(tail(rows), c, vname, varity, tbl, cons(xaeSmvReplaceCol(row, c, xaeSmvWilds(varity, null), null), acc));
    } else if ((al_truthy(vname) &&
      pairp(pc) &&
      symbolp(head(pc)) &&
      al_equal(stringDowncase(al_str(head(pc))), vname) &&
      (xaeProperListLenLoop(tail(pc), 0n) === varity))) {
      return xaeSmvSpecRows(tail(rows), c, vname, varity, tbl, cons(xaeSmvReplaceCol(row, c, tail(pc), null), acc));
    } else if ((al_truthy(vname) &&
      symbolp(pc) &&
      al_equal(stringDowncase(al_str(pc)), vname) &&
      (varity === 0n))) {
      return xaeSmvSpecRows(tail(rows), c, vname, varity, tbl, cons(xaeSmvReplaceCol(row, c, null, null), acc));
    } else {
      return xaeSmvSpecRows(tail(rows), c, vname, varity, tbl, acc);
    }
  }
}

/** Mirrors xa-mac-mat-push-vmeta: one specialized sub-problem per constructor of the resolved column ADT. */
export function xaeSmvPushVars(vs: unknown, drec: unknown, targs: unknown, rows: unknown, types: unknown, c: bigint, tbl: unknown, work: unknown): unknown {
  if (pairp(vs)) {
    const fields = xaeSmvDomains(al_at(head(vs), 2n), al_at(drec, 2n), targs);
    const srows = xaeSmvSpecRows(rows, c, al_at(head(vs), 0n), xaeProperListLenLoop(fields, 0n), tbl, null);
    return xaeSmvPushVars(tail(vs), drec, targs, rows, types, c, tbl, cons(cons(srows, xaeSmvReplaceCol(types, c, fields, null)), work));
  } else {
    return work;
  }
}

/** Mirrors xa-mac-mat-exhaust-loop: proves coverage of declared field domains over a pattern-matrix worklist. */
export function xaeSmvExhaust(work: unknown, tbl: unknown, fntps: unknown): unknown {
  if ((work === null)) {
    return true;
  } else {
    const rows = head(head(work));
    const types = tail(head(work));
    const rem = tail(work);
    if ((rows === null)) {
      return null;
    } else if (al_truthy(xaeSmvWildRowP(rows, tbl))) {
      return xaeSmvExhaust(rem, tbl, fntps);
    } else {
      const c = xaeSmvFindCol(rows, 0n, xaeProperListLenLoop(types, 0n), tbl);
      const erows = xaeSmvExpandRows(rows, c, null);
      const dr = xaeSmvResolve(nth(c, types), tbl, fntps);
      if (al_truthy(dr)) {
        return xaeSmvExhaust(xaeSmvPushVars(al_at(head(dr), 1n), head(dr), tail(dr), erows, types, c, tbl, rem), tbl, fntps);
      } else {
        return xaeSmvExhaust(cons(
          cons(xaeSmvSpecRows(erows, c, null, 0n, tbl, null), xaeSmvReplaceCol(types, c, null, null)),
          rem
        ), tbl, fntps);
      }
    }
  }
}

/**
 * Mirrors xa-mac-adt-check-exhaust: every variant of the matched ADT is covered by a simple unguarded arm or by a
 * matrix proof over its field domains instantiated with the scrutinee's type arguments.
 */
export function xaeSmvCheckExhaust(vs: unknown, seen: unknown, tname: string, scls: unknown, targs: unknown, drec: unknown, tbl: unknown, fntps: unknown): unknown {
  if ((!pairp(vs))) {
    return true;
  } else if (seen.has(al_at(head(vs), 0n))) {
    return xaeSmvCheckExhaust(tail(vs), seen, tname, scls, targs, drec, tbl, fntps);
  } else {
    const vn = al_at(head(vs), 0n);
    const rows = xaeSmvUngRows(scls, vn, null);
    if (((!(rows === null)) &&
      al_truthy(xaeSmvExhaust([cons(rows, xaeSmvDomains(al_at(head(vs), 2n), al_at(drec, 2n), targs))], tbl, fntps)))) {
      return xaeSmvCheckExhaust(tail(vs), seen, tname, scls, targs, drec, tbl, fntps);
    } else {
      return xaeRaise(("Non-exhaustive match on " + tname + ": missing variant " + vn));
    }
  }
}

/**
 * Mirrors the error behavior of xa-mac-pt-eval: walks a pattern as the compiler lowers it, rejecting a non-symbol
 * head, a `cons` without exactly 2 parts, an unknown head and wrong struct or variant field counts.
 */
export function xaeSmvPtChk(pat: unknown, allowAdt: unknown, tbl: unknown): unknown {
  if (((pat === null) || al_eq(pat, true) || numberp(pat) || stringp(pat))) {
    return true;
  } else if (symbolp(pat)) {
    const nm = stringDowncase(al_str(pat));
    const v = (
      ((!al_truthy(allowAdt)) || al_equal(nm, "nil") || al_equal(nm, "t"))
        ? null
        : xaeSmvVar(tbl, nm)
    );
    if (((v === null) || (al_at(v, 1n) === 0n))) {
      return true;
    } else {
      return xaeRaise(("Match error: variant " + nm + " expects " + al_str(al_at(v, 1n)) + " fields, got 0"));
    }
  } else if ((!pairp(pat))) {
    return true;
  } else if ((!symbolp(head(pat)))) {
    return xaeRaise("match: invalid pattern");
  } else {
    const hn = stringDowncase(al_str(head(pat)));
    const args = tail(pat);
    if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
      return true;
    } else if (al_equal(hn, "record")) {
      return xaeT18SmvPtChkRec(pat, allowAdt, tbl, null);
    } else if (al_equal(hn, ":")) {
      return xaeT18SmvPtChkTy(pat, allowAdt, tbl, null);
    } else if ((al_equal(hn, "list") || al_equal(hn, "vec"))) {
      return xaeSmvPtChkList(args, allowAdt, tbl);
    } else if (al_equal(hn, "or")) {
      return xaeT18SmvPtChkOrList(args, allowAdt, tbl, true);
    } else if (al_equal(hn, "cons")) {
      if ((xaeProperListLenLoop(args, 0n) === 2n)) {
        return xaeSmvPtChkList(args, allowAdt, tbl);
      } else {
        return xaeRaise("match: cons pattern expects 2 args");
      }
    } else if ((!((tbl.get(("s:" + hn)) ?? null) === null))) {
      if ((xaeProperListLenLoop(args, 0n) === (tbl.get(("s:" + hn)) ?? null))) {
        return xaeSmvPtChkList(args, allowAdt, tbl);
      } else {
        return xaeRaise(("match: wrong arity for struct " + hn));
      }
    } else {
      const v = xaeSmvVar(tbl, hn);
      if ((v === null)) {
        return xaeRaise(("match: unknown pattern head: " + hn));
      } else {
        xaeSmvChkArity(hn, v, xaeProperListLenLoop(args, 0n));
        return xaeSmvPtChkList(args, allowAdt, tbl);
      }
    }
  }
}

/** Applies xae-smv-pt-chk to each subpattern in order. */
export function xaeSmvPtChkList(xs: unknown, allowAdt: unknown, tbl: unknown): unknown {
  if (pairp(xs)) {
    xaeSmvPtChk(head(xs), allowAdt, tbl);
    return xaeSmvPtChkList(tail(xs), allowAdt, tbl);
  } else {
    return true;
  }
}

/** Mirrors xa-mac-pat-has-or-vars-p: does some `or` subpattern bind variables (its arm then lowers per disjunct)? */
export function xaeSmvHasOrVars(stk: unknown, allowAdt: unknown, tbl: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else if (((!pairp(head(stk))) || (!symbolp(head(head(stk)))))) {
    return xaeSmvHasOrVars(tail(stk), allowAdt, tbl);
  } else {
    const p = head(stk);
    const hn = stringDowncase(al_str(head(p)));
    if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
      return xaeSmvHasOrVars(tail(stk), allowAdt, tbl);
    } else if (al_equal(hn, ":")) {
      return xaeSmvHasOrVars((pairp(tail(p)) ? cons(head(tail(p)), tail(stk)) : tail(stk)), allowAdt, tbl);
    } else if (al_equal(hn, "record")) {
      const it = xaeT18RecExtractItems(tail(p), null, null);
      return xaeSmvHasOrVars(xaeRevOnto(tail(it), tail(stk)), allowAdt, tbl);
    } else if (al_equal(hn, "or")) {
      if ((al_len(xaeSmvFlatVars([p], allowAdt, tbl, new Map())) > 0n)) {
        return true;
      } else {
        return xaeSmvHasOrVars(tail(stk), allowAdt, tbl);
      }
    } else {
      return xaeSmvHasOrVars(xaeRevOnto(tail(p), tail(stk)), allowAdt, tbl);
    }
  }
}

/** Mirrors xa-mac-pat-find-or: the one-step expansion of the leftmost `or` subpattern (nil when there is none). */
export function xaeSmvFindOr(cur: unknown, ctx: unknown): unknown {
  if (pairp(cur)) {
    const hd = head(cur);
    if ((symbolp(hd) &&
      (al_equal(stringDowncase(al_str(hd)), "quote") || al_equal(al_str(hd), "__xa_vec_lit")))) {
      return xaeSmvFindOrCont(cur, ctx);
    } else if ((symbolp(hd) && al_equal(stringDowncase(al_str(hd)), ":"))) {
      return xaeT18SmvFindOrTy(cur, ctx);
    } else if ((symbolp(hd) && al_equal(stringDowncase(al_str(hd)), "record"))) {
      return xaeT18SmvFindOrRec(cur, ctx);
    } else if ((symbolp(hd) && al_equal(stringDowncase(al_str(hd)), "or"))) {
      return xaeSmvPlugAlts(tail(cur), ctx, null);
    } else {
      return xaeSmvFindOr(head(cur), cons(cons(null, tail(cur)), ctx));
    }
  } else {
    return xaeSmvFindOrCont(cur, ctx);
  }
}

/** Continuation of xae-smv-find-or across sibling elements and enclosing zipper frames (xa-mac-pat-find-or-cont). */
export function xaeSmvFindOrCont(val: unknown, ctx: unknown): unknown {
  if ((ctx === null)) {
    return null;
  } else {
    const ndone = cons(val, head(head(ctx)));
    const todo = tail(head(ctx));
    if (pairp(todo)) {
      return xaeSmvFindOr(head(todo), cons(cons(ndone, tail(todo)), tail(ctx)));
    } else {
      return xaeSmvFindOrCont(reverse(ndone), tail(ctx));
    }
  }
}

/** Plugs each `or` alternative back into its zipper context (xa-mac-pat-plug-or-alts). */
export function xaeSmvPlugAlts(alts: unknown, ctx: unknown, acc: unknown): unknown {
  if (pairp(alts)) {
    return xaeSmvPlugAlts(tail(alts), ctx, cons(xaeSmvPlug(head(alts), ctx), acc));
  } else {
    return reverse(acc);
  }
}

/** Rebuilds a pattern around a replacement subpattern through its zipper frames (xa-mac-pat-plug-ctx). */
export function xaeSmvPlug(val: unknown, ctx: unknown): unknown {
  if ((ctx === null)) {
    return val;
  } else {
    return xaeSmvPlug(xaeRevOnto(head(head(ctx)), cons(val, tail(head(ctx)))), tail(ctx));
  }
}

/** Mirrors xa-mac-pat-dist-ors: distributes nested `or` patterns into disjuncts, rejecting more than 128 branches. */
export function xaeSmvDistOrs(todo: unknown, done: unknown, cnt: bigint): unknown {
  if ((todo === null)) {
    return reverse(done);
  } else {
    const ex = xaeSmvFindOr(head(todo), null);
    if ((ex === null)) {
      return xaeSmvDistOrs(tail(todo), cons(head(todo), done), cnt);
    } else {
      const nc = al_wrap((cnt + xaeProperListLenLoop(ex, 0n)));
      if ((nc > 128n)) {
        return xaeRaise("Match error: or-pattern expansion exceeds 128 branches");
      } else {
        return xaeSmvDistOrs(append(ex, tail(todo)), done, nc);
      }
    }
  }
}

/**
 * Mirrors one arm's lowering (xa-mac-match-clause-one): an arm whose `or` subpatterns bind variables is distributed
 * into disjuncts lowered last-first, any other pattern is lowered as is.
 */
export function xaeSmvArmChk(pat: unknown, allowAdt: unknown, tbl: unknown): unknown {
  xaeT18ChkNoDfltInOr(pat, null);
  if (al_truthy(xaeSmvHasOrVars([pat], allowAdt, tbl))) {
    return xaeSmvPtChkList(reverse(xaeSmvDistOrs([pat], null, 0n)), allowAdt, tbl);
  } else {
    return xaeSmvPtChk(pat, allowAdt, tbl);
  }
}

/** Lowers the split arms in the compiler's order (xa-mac-match-scls-loop folds them from the last one). */
export function xaeSmvArmsChk(rscls: unknown, allowAdt: unknown, tbl: unknown): unknown {
  if ((rscls === null)) {
    return true;
  } else {
    xaeSmvArmChk(al_at(head(rscls), 0n), allowAdt, tbl);
    return xaeSmvArmsChk(tail(rscls), allowAdt, tbl);
  }
}

/** Rewrites top-level `t`/`else` arm patterns of an ADT match to `_` (xa-mac-adt-norm-scls). */
export function xaeSmvNormAdt(scls: unknown, acc: unknown): unknown {
  if ((scls === null)) {
    return reverse(acc);
  } else {
    const sc = head(scls);
    const pat = al_at(sc, 0n);
    const low = (symbolp(pat) ? stringDowncase(al_str(pat)) : "");
    return xaeSmvNormAdt(tail(scls), cons(
      [
        ((al_equal(low, "t") || al_equal(low, "else")) ? sym("_") : pat),
        al_at(sc, 1n),
        al_at(sc, 2n),
        al_at(sc, 3n)
      ],
      acc
    ));
  }
}

/**
 * Mirrors xa-mac-scrut-targs: the declared type arguments of a scrutinee naming a typed, never-rebound parameter
 * whose (alias-pass) type is the matched ADT, else nil (type-parameter fields then stay open domains).
 */
export function xaeSmvScrutTargs(scrut: unknown, tname: string, mtp: unknown): unknown {
  if ((symbolp(scrut) && (!(scrut === null)) && (!(mtp === null)))) {
    const rt = (mtp.get(stringDowncase(al_str(scrut))) ?? null);
    if ((pairp(rt) &&
      symbolp(head(rt)) &&
      (!(head(rt) === null)) &&
      al_equal(stringDowncase(al_str(head(rt))), tname))) {
      return tail(rt);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Checks the subpatterns of a validated ADT match arm (variant heads are already validated against the ADT, not structs). */
export function xaeSmvAdtPatChk(pat: unknown, tbl: unknown): unknown {
  if ((!pairp(pat))) {
    return true;
  } else if ((!symbolp(head(pat)))) {
    return xaeRaise("match: invalid pattern");
  } else if (al_equal(stringDowncase(al_str(head(pat))), "or")) {
    return xaeSmvAdtPatChkList(tail(pat), tbl);
  } else {
    return xaeSmvPtChkList(tail(pat), true, tbl);
  }
}

/** Applies xae-smv-adt-pat-chk to every disjunct of a top-level ADT `or` pattern. */
export function xaeSmvAdtPatChkList(pats: unknown, tbl: unknown): unknown {
  if (pairp(pats)) {
    xaeSmvAdtPatChk(head(pats), tbl);
    return xaeSmvAdtPatChkList(tail(pats), tbl);
  } else {
    return true;
  }
}

/** Lowers a single ADT match arm: distributes variable-binding `or` subpatterns then checks each variant's field subpatterns. */
export function xaeSmvAdtArmChk(pat: unknown, tbl: unknown): unknown {
  if (al_truthy(xaeSmvHasOrVars([pat], true, tbl))) {
    return xaeSmvAdtPatChkList(reverse(xaeSmvDistOrs([pat], null, 0n)), tbl);
  } else {
    return xaeSmvAdtPatChk(pat, tbl);
  }
}

/** Lowers the validated arms of an ADT match in the compiler's last-first order without letting same-name structs shadow variants. */
export function xaeSmvAdtArmsChk(rscls: unknown, tbl: unknown): unknown {
  if ((rscls === null)) {
    return true;
  } else {
    xaeSmvAdtArmChk(al_at(head(rscls), 0n), tbl);
    return xaeSmvAdtArmsChk(tail(rscls), tbl);
  }
}

/**
 * Mirrors the checks of xa-mac-expand-match for one `match` (ctx #(table fn-tparams scoped-typed-params)): clause
 * shapes, binder rules, ADT arm validation and exhaustiveness (when no unguarded wildcard arm), then pattern lowering.
 */
export function xaeSmvMatch(scrut: unknown, cls: unknown, ctx: unknown): unknown {
  const tbl = mapPut(al_at(ctx, 0n), " fntps", al_at(ctx, 1n));
  const scls0 = xaeSmvSplitAll(cls, null);
  const isTyped = xaeT18SmvTypedMatchP(scls0, tbl);
  const drec = (al_truthy(isTyped) ? null : xaeSmvDetect(cls, tbl));
  const allowAdt = ((!(drec === null)) ? true : xaeSmvAnyAdt(cls, tbl));
  const _d = xaeSmvCheckDups(scls0, allowAdt, tbl);
  if ((drec === null)) {
    return xaeSmvArmsChk(reverse(scls0), allowAdt, tbl);
  } else {
    const tname = al_at(drec, 0n);
    const scls = xaeSmvNormAdt(scls0, null);
    const vr = xaeSmvAdtValidate(scls, tname, tbl, new Map(), null, null);
    const _e = (
      al_truthy(al_at(vr, 1n))
        ? true
        : xaeSmvCheckExhaust(al_at(drec, 1n), al_at(vr, 0n), tname, scls, xaeSmvScrutTargs(scrut, tname, al_at(ctx, 2n)), drec, tbl, al_at(ctx, 1n))
    );
    return xaeSmvAdtArmsChk(reverse(scls), tbl);
  }
}

/**
 * Mirrors xa-mac-parse-recv-raw: #(clauses has-after after-spec) of a recv-match (clauses #(pat hasg guard body),
 * after-spec (timeout-expr . body)), raising its syntax errors.
 */
export function xaeSmvParseRecv(cls: unknown, seenAfter: unknown, pcls: unknown, after: unknown): unknown {
  if ((cls === null)) {
    if (((pcls === null) && (!al_truthy(seenAfter)))) {
      return xaeRaise("recv-match: expected at least one clause");
    } else {
      return [reverse(pcls), seenAfter, after];
    }
  } else if ((!pairp(cls))) {
    return xaeRaise("Malformed recv-match: improper argument list");
  } else if (((!pairp(head(cls))) || (!al_truthy(xaeProperListP(head(cls)))))) {
    return xaeRaise("recv-match: invalid clause");
  } else if (al_truthy(seenAfter)) {
    return xaeRaise("recv-match: :after clause must be last");
  } else {
    const cl = head(cls);
    const c0 = head(cl);
    const crest = tail(cl);
    if ((symbolp(c0) && al_equal(stringDowncase(al_str(c0)), ":after"))) {
      return xaeRaise("recv-match: :after clause must be ((:after timeout-ms) body...)");
    } else if ((pairp(c0) && symbolp(head(c0)) && al_equal(stringDowncase(al_str(head(c0))), ":after"))) {
      if (((!pairp(tail(c0))) || (!(tail(tail(c0)) === null)))) {
        return xaeRaise("recv-match: :after expects 1 timeout expression");
      } else {
        return xaeSmvParseRecv(tail(cls), true, pcls, cons(head(tail(c0)), crest));
      }
    } else if ((pairp(crest) && symbolp(head(crest)) && al_equal(stringDowncase(al_str(head(crest))), ":when"))) {
      if (pairp(tail(crest))) {
        return xaeSmvParseRecv(tail(cls), null, cons([xaeNormTopPat(c0, null), true, head(tail(crest)), tail(tail(crest))], pcls), after);
      } else {
        return xaeRaise("recv-match: :when expects guard expression");
      }
    } else {
      return xaeSmvParseRecv(tail(cls), null, cons([xaeNormTopPat(c0, null), null, true, crest], pcls), after);
    }
  }
}

/** Mirrors xa-mac-adt-detect-recv: the ADT named by the first recv-match clause whose top-level pattern is a variant. */
export function xaeSmvDetectRecv(pcls: unknown, tbl: unknown): unknown {
  if ((pcls === null)) {
    return null;
  } else {
    const hit = xaeSmvDetectPat([al_at(head(pcls), 0n)], tbl);
    if ((hit === null)) {
      return xaeSmvDetectRecv(tail(pcls), tbl);
    } else {
      return hit;
    }
  }
}

/** Mirrors xa-mac-has-any-adt-recv: checks whether any parsed recv-match clause mentions an ADT variant at any depth. */
export function xaeSmvAnyAdtRecv(pcls: unknown, tbl: unknown): unknown {
  if ((pcls === null)) {
    return null;
  } else if (al_truthy(xaeSmvAnyAdtPat([al_at(head(pcls), 0n)], tbl))) {
    return true;
  } else {
    return xaeSmvAnyAdtRecv(tail(pcls), tbl);
  }
}

/**
 * Mirrors the per-clause checks of xa-mac-expand-recv-match from the last clause: binder rules, then pattern lowering
 * (unmatched messages stay queued, so there is no exhaustiveness check).
 */
export function xaeSmvRecvLoop(rcls: unknown, allowAdt: unknown, tbl: unknown): unknown {
  if ((rcls === null)) {
    return true;
  } else {
    const pat = al_at(head(rcls), 0n);
    const _d = xaeSmvDupLoop([pat], new Map(), null, allowAdt, tbl, 1n, 0n, 0n);
    const _o = xaeSmvCheckOrVars(pat, allowAdt, tbl);
    const _p = xaeSmvArmChk(pat, allowAdt, tbl);
    return xaeSmvRecvLoop(tail(rcls), allowAdt, tbl);
  }
}

/** Mirrors the shape check of xa-mac-rw-bnd-type-in: a typed let binder `(name T)` needs a symbol name and one type. */
export function xaeSmvChkBnd(b: unknown): unknown {
  if ((pairp(b) && pairp(head(b)))) {
    const lhs = head(b);
    if (((!symbolp(head(lhs))) || (!pairp(tail(lhs))) || (!(tail(tail(lhs)) === null)))) {
      return xaeRaise("Invalid typed binding in let/let*");
    } else {
      return true;
    }
  } else {
    return true;
  }
}

/**
 * Walks one expression in the compiler macro pass's order: every match/recv-match is validated after its scrutinee,
 * guards and bodies, typed let binders before their initializers; quoted data and quasiquote templates are skipped.
 */
export function xaeSmvWalk(e: unknown, ctx: unknown): unknown {
  if ((!pairp(e))) {
    return true;
  } else {
    const args = tail(e);
    if ((!symbolp(head(e)))) {
      return xaeSmvWalkList(e, ctx);
    } else {
      const hn = stringDowncase(al_str(head(e)));
      if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
        return true;
      } else if (al_equal(hn, "pack-dyn")) {
        if ((pairp(args) && pairp(tail(args)))) {
          return xaeSmvWalk(head(tail(args)), ctx);
        } else {
          return true;
        }
      } else if ((al_equal(hn, "let") || al_equal(hn, "let*"))) {
        if (pairp(args)) {
          xaeSmvWalkBnds(head(args), ctx);
          return xaeSmvWalkList(tail(args), ctx);
        } else {
          return true;
        }
      } else if (al_equal(hn, "par-let")) {
        if (pairp(args)) {
          xaeSmvChkBnds(head(args));
          xaeSmvWalkBndInits(head(args), ctx);
          return xaeSmvWalkList(tail(args), ctx);
        } else {
          return true;
        }
      } else if (al_equal(hn, "quasiquote")) {
        if (pairp(args)) {
          return xaeSmvWalkQq(head(args), 0n, ctx);
        } else {
          return true;
        }
      } else if (al_equal(hn, "cond")) {
        return xaeSmvWalkCond(args, ctx);
      } else if (al_equal(hn, "lambda")) {
        return xaeSmvWalkList(xaeSmvLambdaBody(args), ctx);
      } else if ((al_equal(hn, "mv-let") || al_equal(hn, "bind") || al_equal(hn, "__xa_setq"))) {
        if (pairp(args)) {
          return xaeSmvWalkList(tail(args), ctx);
        } else {
          return true;
        }
      } else if (al_equal(hn, "case")) {
        if (pairp(args)) {
          xaeSmvWalk(head(args), ctx);
          return xaeSmvWalkBodies(tail(args), ctx);
        } else {
          return true;
        }
      } else if (al_equal(hn, "match")) {
        if (pairp(args)) {
          xaeSmvWalk(head(args), ctx);
          xaeT18WalkClsDflts(
            tail(args),
            ((x) => {
              return xaeSmvWalk(x, ctx);
            })
          );
          xaeSmvWalkBodies(tail(args), ctx);
          return xaeSmvMatch(head(args), tail(args), ctx);
        } else {
          return true;
        }
      } else if (al_equal(hn, "recv-match")) {
        const pr = xaeSmvParseRecv(args, null, null, null);
        const rtbl = mapPut(al_at(ctx, 0n), " fntps", al_at(ctx, 1n));
        xaeT18WalkClsDflts(
          args,
          ((x) => {
            return xaeSmvWalk(x, ctx);
          })
        );
        xaeSmvWalkRecvBodies(al_at(pr, 0n), ctx);
        xaeSmvWalkList(al_at(pr, 2n), ctx);
        return xaeSmvRecvLoop(reverse(al_at(pr, 0n)), (
          (!(xaeSmvDetectRecv(al_at(pr, 0n), rtbl) === null))
            ? true
            : xaeSmvAnyAdtRecv(al_at(pr, 0n), rtbl)
        ), rtbl);
      } else if ((al_equal(hn, "if-some") || al_equal(hn, "when-some"))) {
        return xaeT18SmvWalkSome(hn, args, ctx);
      } else if ((al_equal(hn, "if-match") || al_equal(hn, "when-match"))) {
        return xaeT18SmvWalkIfmatch(hn, args, ctx);
      } else {
        return xaeSmvWalkList(args, ctx);
      }
    }
  }
}

/** Walks every element of a list as an expression. */
export function xaeSmvWalkList(xs: unknown, ctx: unknown): unknown {
  if (pairp(xs)) {
    xaeSmvWalk(head(xs), ctx);
    return xaeSmvWalkList(tail(xs), ctx);
  } else {
    return true;
  }
}

/** Walks `cond` clauses, each clause's test and body being expressions (xa-mac-rw-cond). */
export function xaeSmvWalkCond(cls: unknown, ctx: unknown): unknown {
  if (pairp(cls)) {
    if (pairp(head(cls))) {
      xaeSmvWalkList(head(cls), ctx);
    } else {
      xaeSmvWalk(head(cls), ctx);
    }
    return xaeSmvWalkCond(tail(cls), ctx);
  } else {
    return true;
  }
}

/** Walks the bodies of case/match clauses (guards included), leaving keys and patterns alone (xa-mac-rw-clauses). */
export function xaeSmvWalkBodies(cls: unknown, ctx: unknown): unknown {
  if (pairp(cls)) {
    if (pairp(head(cls))) {
      xaeSmvWalkList(tail(head(cls)), ctx);
    } else {
      true;
    }
    return xaeSmvWalkBodies(tail(cls), ctx);
  } else {
    return true;
  }
}

/** Walks the guards and bodies of parsed recv-match clauses. */
export function xaeSmvWalkRecvBodies(pcls: unknown, ctx: unknown): unknown {
  if ((pcls === null)) {
    return true;
  } else {
    xaeSmvWalk(al_at(head(pcls), 2n), ctx);
    xaeSmvWalkList(al_at(head(pcls), 3n), ctx);
    return xaeSmvWalkRecvBodies(tail(pcls), ctx);
  }
}

/** Mirrors xa-mac-rw-let: checks each typed binder, then walks its initializer, binding by binding. */
export function xaeSmvWalkBnds(bnds: unknown, ctx: unknown): unknown {
  if (pairp(bnds)) {
    xaeSmvChkBnd(head(bnds));
    if ((pairp(head(bnds)) && pairp(tail(head(bnds))))) {
      xaeSmvWalk(head(tail(head(bnds))), ctx);
    } else {
      true;
    }
    return xaeSmvWalkBnds(tail(bnds), ctx);
  } else {
    return true;
  }
}

/** Checks every typed binder of a binding list (par-let validates all of them before its initializers). */
export function xaeSmvChkBnds(bnds: unknown): unknown {
  if (pairp(bnds)) {
    xaeSmvChkBnd(head(bnds));
    return xaeSmvChkBnds(tail(bnds));
  } else {
    return true;
  }
}

/** Walks the initializers of a binding list. */
export function xaeSmvWalkBndInits(bnds: unknown, ctx: unknown): unknown {
  if (pairp(bnds)) {
    if ((pairp(head(bnds)) && pairp(tail(head(bnds))))) {
      xaeSmvWalk(head(tail(head(bnds))), ctx);
    } else {
      true;
    }
    return xaeSmvWalkBndInits(tail(bnds), ctx);
  } else {
    return true;
  }
}

/** Walks elements of a quasiquoted vector literal `#(...)` to validate depth-0 unquote holes. */
export function xaeSmvWalkQqVec(v: unknown, i: bigint, n: bigint, depth: bigint, ctx: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    xaeSmvWalkQq(al_at(v, i), depth, ctx);
    return xaeSmvWalkQqVec(v, al_wrap((i + 1n)), n, depth, ctx);
  }
}

/** Walks the depth-0 unquote holes of a quasiquote template (lists and vector literals; the template itself is data). */
export function xaeSmvWalkQq(e: unknown, depth: bigint, ctx: unknown): unknown {
  if (vecp(e)) {
    return xaeSmvWalkQqVec(e, 0n, al_len(e), depth, ctx);
  } else if ((!pairp(e))) {
    return true;
  } else if ((symbolp(head(e)) &&
    pairp(tail(e)) &&
    (tail(tail(e)) === null) &&
    (al_equal(stringDowncase(al_str(head(e))), "unquote") ||
      al_equal(stringDowncase(al_str(head(e))), "unquote-splicing")))) {
    if ((depth === 0n)) {
      return xaeSmvWalk(head(tail(e)), ctx);
    } else {
      return xaeSmvWalkQq(head(tail(e)), al_wrap((depth - 1n)), ctx);
    }
  } else if ((symbolp(head(e)) &&
    pairp(tail(e)) &&
    (tail(tail(e)) === null) &&
    al_equal(stringDowncase(al_str(head(e))), "quasiquote"))) {
    return xaeSmvWalkQq(head(tail(e)), al_wrap((depth + 1n)), ctx);
  } else {
    xaeSmvWalkQq(head(e), depth, ctx);
    return xaeSmvWalkQq(tail(e), depth, ctx);
  }
}

/** The body of a `lambda` after its parameter list and optional `-> T` (xa-parse-lambda-hdr). */
export function xaeSmvLambdaBody(args: unknown): unknown {
  if (pairp(args)) {
    const rest = tail(args);
    if ((pairp(rest) &&
      symbolp(head(rest)) &&
      al_equal(al_str(head(rest)), "->") &&
      pairp(tail(rest)) &&
      pairp(tail(tail(rest))))) {
      return tail(tail(rest));
    } else {
      return rest;
    }
  } else {
    return null;
  }
}

/**
 * Mirrors xa-mac-body-binders: every name a definition body may rebind (let/lambda/bind binders, nested definition
 * names and parameters, setq/defvar targets, and every symbol of a match/recv-match pattern).
 */
export function xaeSmvBinders(stk: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else if ((!pairp(head(stk)))) {
    return xaeSmvBinders(tail(stk), acc);
  } else {
    const e = head(stk);
    const args = tail(e);
    const hn = ((symbolp(head(e)) && (!(head(e) === null))) ? stringDowncase(al_str(head(e))) : "");
    if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
      return xaeSmvBinders(tail(stk), acc);
    } else {
      return xaeSmvBinders(xaeSmvPushAny(e, tail(stk)), ((!pairp(args)) ? acc : ((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) ? xaeSmvBndNames(head(args), acc) : ((al_equal(hn, "lambda") || al_equal(hn, "mv-let") || al_equal(hn, "bind")) ? xaeSmvParamNames(head(args), acc) : ((al_equal(hn, "def") ||
        al_equal(hn, "defun") ||
        al_equal(hn, "def-") ||
        al_equal(hn, "defun-local") ||
        al_equal(hn, "defmacro")) ? xaeSmvParamNames((pairp(tail(args)) ? head(tail(args)) : null), xaeSmvParamNames([head(args)], acc)) : ((al_equal(hn, "setq") || al_equal(hn, "defvar")) ? xaeSmvParamNames([head(args)], acc) : (al_equal(hn, "match") ? xaeSmvClsPatSyms(tail(args), acc) : (al_equal(hn, "recv-match") ? xaeSmvClsPatSyms(args, acc) : ((al_equal(hn, "if-some") || al_equal(hn, "when-some")) ? xaeT18SmvSomeBinders(args, acc) : ((al_equal(hn, "if-match") || al_equal(hn, "when-match")) ? xaeSmvPatSyms([head(args)], acc) : acc))))))))));
    }
  }
}

/** Pushes every element of a list, an improper tail included, onto a worklist (xa-mod-push-any). */
export function xaeSmvPushAny(xs: unknown, stk: unknown): unknown {
  if ((xs === null)) {
    return stk;
  } else if (pairp(xs)) {
    return xaeSmvPushAny(tail(xs), cons(head(xs), stk));
  } else {
    return cons(xs, stk);
  }
}

/** Adds the names a parameter list binds (bare symbols, `(name T ...)` entries, a dotted rest name) to a set. */
export function xaeSmvParamNames(ps: unknown, acc: unknown): unknown {
  if (pairp(ps)) {
    const p = head(ps);
    return xaeSmvParamNames(tail(ps), ((symbolp(p) && (!(p === null))) ? mapPut(acc, stringDowncase(al_str(p)), true) : ((pairp(p) && symbolp(head(p)) && (!(head(p) === null))) ? mapPut(acc, stringDowncase(al_str(head(p))), true) : acc)));
  } else if ((symbolp(ps) && (!(ps === null)))) {
    return mapPut(acc, stringDowncase(al_str(ps)), true);
  } else {
    return acc;
  }
}

/** Adds the binder names of a let/let* /par-let binding list (plain or typed binders) to a set. */
export function xaeSmvBndNames(bnds: unknown, acc: unknown): unknown {
  if (pairp(bnds)) {
    const b = head(bnds);
    const v = (symbolp(b) ? b : (pairp(b) ? (pairp(head(b)) ? head(head(b)) : head(b)) : null));
    return xaeSmvBndNames(tail(bnds), ((symbolp(v) && (!(v === null))) ? mapPut(acc, stringDowncase(al_str(v)), true) : acc));
  } else {
    return acc;
  }
}

/** Adds every symbol of the patterns of match/recv-match clauses to a set (any of them may be a binder). */
export function xaeSmvClsPatSyms(cls: unknown, acc: unknown): unknown {
  if ((!pairp(cls))) {
    return acc;
  } else if (pairp(head(cls))) {
    return xaeSmvClsPatSyms(tail(cls), xaeSmvPatSyms([head(head(cls))], acc));
  } else {
    return xaeSmvClsPatSyms(tail(cls), acc);
  }
}

/** Adds every binder symbol of a pattern tree to a set (skipping types in `(: p T)` and keys/defaults in `(record ...)`). */
export function xaeSmvPatSyms(stk: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else if (pairp(head(stk))) {
    const p = head(stk);
    if (al_truthy(xaeT18TyPatP(p))) {
      return xaeSmvPatSyms((pairp(tail(p)) ? cons(head(tail(p)), tail(stk)) : tail(stk)), acc);
    } else if (al_truthy(xaeT18RecPatP(p))) {
      const it = xaeT18RecExtractItems(tail(p), null, null);
      return xaeSmvPatSyms(xaeRevOnto(tail(it), tail(stk)), xaeT18AddBindersSet(head(it), acc));
    } else {
      return xaeSmvPatSyms(cons(head(p), cons(tail(p), tail(stk))), acc);
    }
  } else if ((symbolp(head(stk)) && (!(head(stk) === null)))) {
    return xaeSmvPatSyms(tail(stk), mapPut(acc, stringDowncase(al_str(head(stk))), true));
  } else {
    return xaeSmvPatSyms(tail(stk), acc);
  }
}

/** Mirrors xa-mac-typed-params: name -> alias-pass type of each `(name T ...)` parameter whose name is not in `rebound`. */
export function xaeSmvTypedParams(params: unknown, rebound: unknown, acc: unknown, sub: unknown, tbl: unknown): unknown {
  if (pairp(params)) {
    const p = head(params);
    return xaeSmvTypedParams(tail(params), rebound, (
      (pairp(p) &&
        symbolp(head(p)) &&
        (!(head(p) === null)) &&
        pairp(tail(p)) &&
        (!rebound.has(stringDowncase(al_str(head(p))))))
        ? mapPut(acc, stringDowncase(al_str(head(p))), xaeSmvExpandType(head(tail(p)), sub, tbl))
        : acc
    ), sub, tbl);
  } else {
    return acc;
  }
}

/**
 * Mirrors xa-mac-def-scope-stbl: the typed parameters a definition body never rebinds (nil when none is typed, so
 * untyped definitions skip the binder scan); `sub` shadows aliases with the definition's own type parameters.
 */
export function xaeSmvScope(params: unknown, body: unknown, sub: unknown, tbl: unknown): unknown {
  const typed = xaeSmvTypedParams(params, new Map(), new Map(), sub, tbl);
  if ((al_len(typed) === 0n)) {
    return null;
  } else {
    const rebound = xaeSmvBinders(body, new Map());
    if ((al_len(rebound) === 0n)) {
      return typed;
    } else {
      return xaeSmvTypedParams(params, rebound, new Map(), sub, tbl);
    }
  }
}

/**
 * Walks a top-level definition like xa-mac-expand-top-counted: parameter refinement predicates and a return
 * refinement under the definition's type parameters, then the body with its never-rebound typed parameters.
 */
export function xaeSmvDef(f: unknown, tbl: unknown): unknown {
  if ((pairp(tail(f)) && pairp(tail(tail(f))) && al_truthy(xaeProperListP(f)))) {
    const hinfo = (pairp(head(tail(f))) ? xaeParseFnHdr(head(tail(f))) : null);
    const fntps = ((hinfo === null) ? new Map() : al_at(hinfo, 2n));
    const params = nth(2n, f);
    const after = tail(tail(tail(f)));
    const hasRet = (
      pairp(after) &&
      (
        symbolp(head(after)) &&
        (al_equal(al_str(head(after)), "->") && (pairp(tail(after)) && pairp(tail(tail(after)))))
      )
    );
    const after1 = (al_truthy(hasRet) ? tail(tail(after)) : after);
    const body = (
      (pairp(after1) && pairp(tail(after1)) && al_truthy(xaeMacCapSpecP(head(after1))))
        ? tail(after1)
        : after1
    );
    const pctx = [tbl, fntps, null];
    const _p = xaeSmvWalkParamPreds(params, pctx);
    const _r = (
      (al_truthy(hasRet) && al_truthy(xaeMacRetRefinementP(head(tail(after)))))
        ? xaeSmvWalk(head(tail(head(tail(after)))), pctx)
        : true
    );
    return xaeSmvWalkList(body, [
      tbl,
      fntps,
      xaeSmvScope(params, body, xaeSmvIdSub(((hinfo === null) ? null : al_at(hinfo, 1n)), new Map()), tbl)
    ]);
  } else {
    return xaeSmvWalkList(tail(f), [tbl, new Map(), null]);
  }
}

/** Walks the refinement predicate of every `(name T pred ...)` parameter (xa-mac-rw-param-preds). */
export function xaeSmvWalkParamPreds(ps: unknown, ctx: unknown): unknown {
  if (pairp(ps)) {
    if ((pairp(head(ps)) && pairp(tail(head(ps))) && pairp(tail(tail(head(ps)))))) {
      xaeSmvWalk(nth(2n, head(ps)), ctx);
    } else {
      true;
    }
    return xaeSmvWalkParamPreds(tail(ps), ctx);
  } else {
    return true;
  }
}

/** Validates one top-level form as xa-mac-expand-top-counted dispatches it (declarations hold no code to check). */
export function xaeSmvTopForm(f: unknown, tbl: unknown): unknown {
  const hn = ((pairp(f) && symbolp(head(f))) ? al_str(head(f)) : "");
  if ((al_equal(hn, "defstruct") ||
    al_equal(hn, "struct") ||
    al_equal(hn, "data") ||
    al_equal(hn, "export") ||
    al_equal(hn, "type") ||
    al_equal(hn, "extern-c") ||
    al_equal(hn, "export-c") ||
    al_equal(hn, "trait") ||
    al_equal(hn, "impl") ||
    al_equal(hn, "defmacro") ||
    al_equal(hn, "__xa_mod_priv_meta") ||
    al_equal(hn, "__xa_type_meta"))) {
    return true;
  } else if (al_equal(hn, "__xa_mod_top")) {
    if ((pairp(tail(f)) && pairp(tail(tail(f))))) {
      return xaeSmvWalk(nth(2n, f), [tbl, new Map(), null]);
    } else {
      return true;
    }
  } else if ((al_equal(hn, "defun") ||
    al_equal(hn, "defun-local") ||
    al_equal(hn, "def") ||
    al_equal(hn, "def-"))) {
    return xaeSmvDef(f, tbl);
  } else {
    return xaeSmvWalk(f, [tbl, new Map(), null]);
  }
}

/** Validates every top-level form in order. */
export function xaeSmvTop(forms: unknown, tbl: unknown): unknown {
  if (pairp(forms)) {
    xaeSmvTopForm(head(forms), tbl);
    return xaeSmvTop(tail(forms), tbl);
  } else {
    return true;
  }
}

/**
 * Entry point of the static macro-pass validation: builds the struct/ADT table from the expanded program and checks
 * every top-level form before anything is evaluated.
 */
export function xaeSmvProgram(forms: unknown, smap: unknown): unknown {
  return xaeSmvTop(forms, xaeSmvTable(forms, smap));
}

/**
 * A closed CLI program can only obtain a raw wrapper by constructing one, by receiving a wire value,
 * or by evaluating dynamically supplied code. Scan expanded code and its first-class builtin references;
 * any internal builtin alias is conservatively treated as a possible ingress.
 */
// local
function xaePlainMapProgramP(stk: readonly unknown[]): boolean {
  if ((stk === null)) {
    return true;
  } else {
    const x = head(stk);
    const rest = tail(stk);
    if (pairp(x)) {
      return xaePlainMapProgramP(cons(head(x), cons(tail(x), rest)));
    } else if (vecp(x)) {
      return xaePlainMapProgramP(xaePushVecWork(x, al_wrap((al_len(x) - 1n)), rest));
    } else if (symbolp(x)) {
      switch (x) {
        case sym("struct"):
        case sym("defstruct"):
        case sym("recv"):
        case sym("recv-timeout"):
        case sym("recv-match"):
        case sym("xa-jit-call"):
        {
          return null;
        }
        default:
        {
          const name = al_str(x);
          return (
            (!((al_len(name) >= 2n) && (al_at(name, 0n) === 95n) && (al_at(name, 1n) === 95n)))
              ? xaePlainMapProgramP(rest)
              : null
          );
        }
      }
    } else {
      return xaePlainMapProgramP(rest);
    }
  }
}

/** Strips an internal `(__xa_mod_top mod form)` ownership wrapper when present, returning the inner form. */
export function xaeUnwrapModTop(f: unknown): unknown {
  if ((pairp(f) &&
    symbolp(head(f)) &&
    al_equal(stringDowncase(al_str(head(f))), "__xa_mod_top") &&
    pairp(tail(f)) &&
    pairp(tail(tail(f))) &&
    (tail(tail(tail(f))) === null))) {
    return nth(2n, f);
  } else {
    return f;
  }
}

/** Tests whether a program declares any trait or impl at its top level (or inside a `__xa_mod_top` wrapper). */
export function xaeHasTraitP(forms: unknown): boolean {
  if ((!pairp(forms))) {
    return null;
  } else if (al_truthy((() => {
    const h = xaeTopHead(xaeUnwrapModTop(head(forms)));
    return (al_equal(h, "trait") || al_equal(h, "impl"));
  })())) {
    return true;
  } else {
    return xaeHasTraitP(tail(forms));
  }
}

/** Lowercase head name of a top-level form, or "" when it is not a symbol-headed list. */
export function xaeTopHead(f: unknown): string {
  if ((pairp(f) && symbolp(head(f)) && (!(head(f) === null)))) {
    return stringDowncase(al_str(head(f)));
  } else {
    return "";
  }
}

/** Partitions top-level forms into type declarations, traits, and everything else, each kept in source order. */
export function xaeTraitOrderLoop(forms: unknown, decls: unknown, traits: unknown, rest: unknown): unknown {
  if ((!pairp(forms))) {
    return append(reverse(decls), append(xaeTraitTopo(reverse(traits)), reverse(rest)));
  } else {
    const f = head(forms);
    const h = xaeTopHead(f);
    if ((al_equal(h, "struct") ||
      al_equal(h, "defstruct") ||
      al_equal(h, "data") ||
      al_equal(h, "type"))) {
      return xaeTraitOrderLoop(tail(forms), cons(f, decls), traits, rest);
    } else if (al_equal(h, "trait")) {
      return xaeTraitOrderLoop(tail(forms), decls, cons(f, traits), rest);
    } else {
      return xaeTraitOrderLoop(tail(forms), decls, traits, cons(f, rest));
    }
  }
}

/** Lowercase name a top-level trait form declares, or "" when its header is malformed (eval reports that). */
export function xaeTraitFormName(f: unknown): string {
  const hdr = (pairp(tail(f)) ? head(tail(f)) : null);
  if ((pairp(hdr) && symbolp(head(hdr)) && (!(head(hdr) === null)))) {
    return stringDowncase(al_str(head(hdr)));
  } else {
    return "";
  }
}

/** Lowercase direct supertrait names of a top-level trait form, read loosely (xae-eval-trait validates the clause). */
export function xaeTraitFormSupers(f: unknown): unknown {
  const body = (pairp(tail(f)) ? tail(tail(f)) : null);
  if ((pairp(body) && al_truthy(xaeSuperKwP(head(body))) && pairp(tail(body)))) {
    return xaeTraitEntryNames(xaeSuperSpecEntries(head(tail(body))), null);
  } else {
    return null;
  }
}

/** Lowercase head names of well-shaped `(Name a)` supertrait entries. */
export function xaeTraitEntryNames(es: unknown, acc: unknown): unknown {
  if ((!pairp(es))) {
    return reverse(acc);
  } else {
    return xaeTraitEntryNames(tail(es), (
      (pairp(head(es)) && symbolp(head(head(es))) && (!(head(head(es)) === null)))
        ? cons(stringDowncase(al_str(head(head(es)))), acc)
        : acc
    ));
  }
}

/** Maps each trait name to its first declaring form. */
export function xaeTraitNameMap(fs: unknown, acc: unknown): unknown {
  if ((!pairp(fs))) {
    return acc;
  } else {
    const nm = xaeTraitFormName(head(fs));
    return xaeTraitNameMap(tail(fs), ((al_equal(nm, "") || acc.has(nm)) ? acc : mapPut(acc, nm, head(fs))));
  }
}

/** Renders the supertrait cycle that closes on `nm` from the active visit path (most recent first). */
export function xaeTraitCycleStr(path: unknown, nm: string, acc: string): string {
  if ((!pairp(path))) {
    return acc;
  } else if (al_equal(head(path), nm)) {
    return (nm + " -> " + acc);
  } else {
    return xaeTraitCycleStr(tail(path), nm, (head(path) + " -> " + acc));
  }
}

/**
 * Depth-first visit of one trait name: its supertraits are emitted first, and meeting a name already on the visit
 * path is the cycle error. Returns (values done emitted-reversed).
 */
export function xaeTraitTopoVisit(nm: string, nmap: unknown, path: unknown, done: unknown, acc: unknown): unknown {
  if (done.has(nm)) {
    return [done, acc];
  } else if (al_truthy(xaeEffMemberP(nm, path))) {
    return xaeRaise(("Trait error: supertrait cycle: " + xaeTraitCycleStr(path, nm, nm)));
  } else if ((!nmap.has(nm))) {
    return [done, acc];
  } else {
    const f = (nmap.get(nm) ?? null);
    const [d2, a2] = xaeTraitTopoSupers(xaeTraitFormSupers(f), nmap, cons(nm, path), done, acc);
    return [mapPut(d2, nm, true), cons(f, a2)];
  }
}

/** Visits every supertrait of one trait in declaration order. */
export function xaeTraitTopoSupers(sups: unknown, nmap: unknown, path: unknown, done: unknown, acc: unknown): unknown {
  if ((!pairp(sups))) {
    return [done, acc];
  } else {
    const [d2, a2] = xaeTraitTopoVisit(head(sups), nmap, path, done, acc);
    return xaeTraitTopoSupers(tail(sups), nmap, path, d2, a2);
  }
}

/** Walks the trait forms in source order; a malformed or duplicate declaration is kept in place for eval to reject. */
export function xaeTraitTopoLoop(fs: unknown, nmap: unknown, done: unknown, acc: unknown): unknown {
  if ((!pairp(fs))) {
    return reverse(acc);
  } else {
    const f = head(fs);
    const nm = xaeTraitFormName(f);
    if ((al_equal(nm, "") || (!(al_eq((nmap.get(nm) ?? null), f))))) {
      return xaeTraitTopoLoop(tail(fs), nmap, done, cons(f, acc));
    } else {
      const [d2, a2] = xaeTraitTopoVisit(nm, nmap, null, done, acc);
      return xaeTraitTopoLoop(tail(fs), nmap, d2, a2);
    }
  }
}

/**
 * Orders trait declarations so every supertrait precedes the traits extending it (a stable topological sort that
 * keeps source order otherwise), rejecting a supertrait cycle of any length with the names on the cycle.
 */
export function xaeTraitTopo(fs: unknown): unknown {
  return xaeTraitTopoLoop(fs, xaeTraitNameMap(fs, new Map()), new Map(), null);
}

/**
 * Gives a trait program the compiler's whole-program view: every struct, ADT, alias and trait is declared before
 * any impl, definition or expression runs, so an impl may precede the trait or type it names, and a trait's
 * methods are checked against every struct and ADT helper. Local binders taking the reserved `__xat_` namespace
 * are refused first, as the compiler refuses them in a trait program. Programs without traits keep their order.
 */
export function xaeTraitOrder(forms: unknown): unknown {
  if (al_truthy(xaeHasTraitP(forms))) {
    const _lb = xaeXatChkLocals(forms);
    return xaeTraitOrderLoop(forms, null, null, null);
  } else {
    return forms;
  }
}

/**
 * Rejects one local binder taking the reserved `__xat_` namespace with the compiler's diagnostic: in the compiled
 * program such a binder would shadow the impl helper or specialization calls Pass B writes inside its scope.
 */
export function xaeXatBindChk(x: unknown): boolean {
  if ((symbolp(x) && (!(x === null)) && (stringFind(stringDowncase(al_str(x)), "__xat_", 0n) >= 0n))) {
    return xaeRaise(("Trait error: forbidden internal compiler name " + stringDowncase(al_str(x)) + ": the __xat_ prefix is reserved for trait lowering"));
  } else {
    return true;
  }
}

/** Checks a parameter or binder list: plain symbols, `(name type ...)` entries, and a dotted or bare rest symbol. */
export function xaeXatChkParams(ps: unknown): boolean {
  if (symbolp(ps)) {
    return xaeXatBindChk(ps);
  } else if ((!pairp(ps))) {
    return true;
  } else {
    const p = head(ps);
    const _c = (symbolp(p) ? xaeXatBindChk(p) : ((pairp(p) && symbolp(head(p))) ? xaeXatBindChk(head(p)) : true));
    return xaeXatChkParams(tail(ps));
  }
}

/** Checks `let`-style bindings: `name`, `(name init)` and `((name type) init)`. */
export function xaeXatChkBnds(bs: unknown): boolean {
  if ((!pairp(bs))) {
    return true;
  } else {
    const b = head(bs);
    const _c = (symbolp(b) ? xaeXatBindChk(b) : ((pairp(b) && symbolp(head(b))) ? xaeXatBindChk(head(b)) : ((pairp(b) && pairp(head(b)) && symbolp(head(head(b)))) ? xaeXatBindChk(head(head(b))) : true)));
    return xaeXatChkBnds(tail(bs));
  }
}

/** Checks every symbol a `match` pattern binds (quoted literals excepted). */
export function xaeXatChkPat(stk: unknown): boolean {
  if ((!pairp(stk))) {
    return true;
  } else {
    const p = head(stk);
    if (symbolp(p)) {
      xaeXatBindChk(p);
      return xaeXatChkPat(tail(stk));
    } else if ((pairp(p) &&
      al_truthy((() => {
        const ph = xaeTopHead(p);
        return (al_equal(ph, "quote") || al_equal(ph, "quasiquote"));
      })()))) {
      return xaeXatChkPat(tail(stk));
    } else if (pairp(p)) {
      return xaeXatChkPat(cons(head(p), cons(tail(p), tail(stk))));
    } else {
      return xaeXatChkPat(tail(stk));
    }
  }
}

/** Checks the pattern of every clause of a `match` / `recv-match`. */
export function xaeXatChkClauses(cls: unknown): boolean {
  if ((!pairp(cls))) {
    return true;
  } else {
    const _p = (pairp(head(cls)) ? xaeXatChkPat([head(head(cls))]) : true);
    return xaeXatChkClauses(tail(cls));
  }
}

/** Pushes the initializer expressions of `let`-style bindings onto a worklist. */
export function xaeXatBndInits(bs: unknown, stk: unknown): unknown {
  if ((!pairp(bs))) {
    return stk;
  } else if ((pairp(head(bs)) && pairp(tail(head(bs))))) {
    return xaeXatBndInits(tail(bs), append(tail(head(bs)), stk));
  } else {
    return xaeXatBndInits(tail(bs), stk);
  }
}

/** Pushes the refinement predicates of `(x T pred)` parameters onto a worklist. */
export function xaeXatPushParamPreds(ps: unknown, stk: unknown): unknown {
  if ((!pairp(ps))) {
    return stk;
  } else if ((pairp(head(ps)) && pairp(tail(head(ps))) && pairp(tail(tail(head(ps)))))) {
    return xaeXatPushParamPreds(tail(ps), append(tail(tail(head(ps))), stk));
  } else {
    return xaeXatPushParamPreds(tail(ps), stk);
  }
}

/**
 * Checks the binders of every `match` / `recv-match` clause pattern and pushes each clause's guard and body
 * expressions onto a worklist.
 */
export function xaeXatClsExprs(cls: unknown, stk: unknown): unknown {
  if ((!pairp(cls))) {
    return stk;
  } else if (pairp(head(cls))) {
    const _p = xaeXatChkPat([head(head(cls))]);
    return xaeXatClsExprs(tail(cls), append(tail(head(cls)), stk));
  } else {
    return xaeXatClsExprs(tail(cls), stk);
  }
}

/**
 * Walks a trait program (a worklist of forms) structurally, checking the binders of every `let`, `let*`,
 * `par-let`, `lambda`, `bind`, `mv-let`, definition parameter and `match` / `recv-match` pattern, and walking
 * initializers, refinements, guards and bodies as expressions; quoted data is skipped. Mirrors the binders the
 * compiler's Pass B checks.
 */
export function xaeXatChkLocals(stk: unknown): boolean {
  if ((!pairp(stk))) {
    return true;
  } else {
    const f = head(stk);
    const rem = tail(stk);
    if ((!pairp(f))) {
      return xaeXatChkLocals(rem);
    } else {
      const h = xaeTopHead(f);
      const args = (al_truthy(xaeProperListP(f)) ? tail(f) : null);
      if ((al_equal(h, "quote") || al_equal(h, "quasiquote"))) {
        return xaeXatChkLocals(rem);
      } else if ((al_equal(h, "let") || al_equal(h, "let*") || al_equal(h, "par-let"))) {
        const _b = (pairp(args) ? xaeXatChkBnds(head(args)) : true);
        return xaeXatChkLocals((pairp(args) ? xaeXatBndInits(head(args), append(tail(args), rem)) : rem));
      } else if ((al_equal(h, "lambda") || al_equal(h, "bind") || al_equal(h, "mv-let"))) {
        const _b = (pairp(args) ? xaeXatChkParams(head(args)) : true);
        return xaeXatChkLocals((pairp(args) ? xaeXatPushParamPreds(head(args), append(tail(args), rem)) : rem));
      } else if ((al_equal(h, "def") ||
        al_equal(h, "def-") ||
        al_equal(h, "defun") ||
        al_equal(h, "defun-local"))) {
        if ((pairp(args) && pairp(tail(args)))) {
          const _b = xaeXatChkParams(head(tail(args)));
          return xaeXatChkLocals(xaeXatPushParamPreds(head(tail(args)), append(tail(tail(args)), rem)));
        } else {
          return xaeXatChkLocals(rem);
        }
      } else if (al_equal(h, "match")) {
        return xaeXatChkLocals((pairp(args) ? cons(head(args), xaeXatClsExprs(tail(args), rem)) : rem));
      } else if (al_equal(h, "recv-match")) {
        return xaeXatChkLocals(xaeXatClsExprs(args, rem));
      } else {
        return xaeXatChkLocals(append((al_truthy(xaeProperListP(f)) ? f : null), rem));
      }
    }
  }
}

/** Lowercase names of the top-level `defmacro` forms of a program (unwrapping `__xa_mod_top`). */
export function xaeTraitMacroNames(forms: unknown, acc: unknown): unknown {
  if ((!pairp(forms))) {
    return acc;
  } else {
    const f = xaeUnwrapModTop(head(forms));
    if ((al_equal(xaeTopHead(f), "defmacro") &&
      pairp(tail(f)) &&
      symbolp(head(tail(f))) &&
      (!(head(tail(f)) === null)))) {
      return xaeTraitMacroNames(tail(forms), mapPut(acc, stringDowncase(al_str(head(tail(f)))), true));
    } else {
      return xaeTraitMacroNames(tail(forms), acc);
    }
  }
}

/**
 * First method of one trait body (signatures and default methods, a `:super` clause skipped) named like a macro,
 * as `(method . trait)`, or nil.
 */
export function xaeTraitMacroHitMs(ms0: unknown, tlow: string, mset: unknown): unknown {
  return xaeTraitMacroHitL(xaeTraitBodyItems(ms0), tlow, mset);
}

/** Spine walk of xae-trait-macro-hit-ms over the method items. */
export function xaeTraitMacroHitL(ms: unknown, tlow: string, mset: unknown): unknown {
  const h = (pairp(ms) ? xaeTraitItemHead(head(ms)) : null);
  if ((!pairp(ms))) {
    return null;
  } else if ((symbolp(h) && (!(h === null)) && mset.has(stringDowncase(al_str(h))))) {
    return cons(stringDowncase(al_str(h)), tlow);
  } else {
    return xaeTraitMacroHitL(tail(ms), tlow, mset);
  }
}

/**
 * Rejects a trait method named like a user macro before the macros expand, with the compiler's diagnostic: the
 * macro would silently rewrite every call of the method into its expansion.
 */
export function xaeTraitChkMacros(forms: unknown, mset: unknown): boolean {
  if ((!pairp(forms))) {
    return true;
  } else {
    const f = xaeUnwrapModTop(head(forms));
    if ((al_equal(xaeTopHead(f), "trait") &&
      pairp(tail(f)) &&
      pairp(head(tail(f))) &&
      symbolp(head(head(tail(f)))))) {
      const hit = xaeTraitMacroHitMs(tail(tail(f)), stringDowncase(al_str(head(head(tail(f))))), mset);
      if ((hit === null)) {
        return xaeTraitChkMacros(tail(forms), mset);
      } else {
        return xaeRaise(("Trait error: method " + head(hit) + " of trait " + tail(hit) + " collides with the definition of " + head(hit) + " in this unit"));
      }
    } else {
      return xaeTraitChkMacros(tail(forms), mset);
    }
  }
}

/** Rejects any top-level `trait` whose method name is bound by an unqualified top-level `(import ...)` in `unqual`. */
export function xaeTraitChkUnqualImports(forms: unknown, unqual: unknown): boolean {
  if (((!pairp(forms)) || (al_len(unqual) === 0n))) {
    return true;
  } else {
    const f = xaeUnwrapModTop(head(forms));
    if ((al_equal(xaeTopHead(f), "trait") &&
      pairp(tail(f)) &&
      pairp(head(tail(f))) &&
      symbolp(head(head(tail(f)))))) {
      const hit = xaeTraitMacroHitMs(tail(tail(f)), stringDowncase(al_str(head(head(tail(f))))), unqual);
      if ((hit === null)) {
        return xaeTraitChkUnqualImports(tail(forms), unqual);
      } else {
        const qn = tail((unqual.get(head(hit)) ?? null));
        return xaeRaise(("Trait error: method " + head(hit) + " of trait " + tail(hit) + " collides with imported " + qn + " in this unit"));
      }
    } else {
      return xaeTraitChkUnqualImports(tail(forms), unqual);
    }
  }
}

/** Every lowercase symbol of a work list of forms (vectors included), as a set (the compiler's `xa-mpm-sym-set-loop`). */
export function xaeSymSetLoop(stk: readonly unknown[], acc: XaeStrSet): XaeStrSet {
  if ((stk === null)) {
    return acc;
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if (symbolp(x)) {
      return xaeSymSetLoop(rem, ((x === null) ? acc : mapPut(acc, stringDowncase(al_str(x)), true)));
    } else if (pairp(x)) {
      return xaeSymSetLoop(cons(head(x), cons(tail(x), rem)), acc);
    } else if (vecp(x)) {
      return xaeSymSetLoop(xaePushVecWork(x, al_wrap((al_len(x) - 1n)), rem), acc);
    } else {
      return xaeSymSetLoop(rem, acc);
    }
  }
}

/**
 * Full program pipeline: normalize f64 lits, prevalidate, expand modules & macros, enforce privacy, prescan types, run the
 * compiler's static macro-pass checks (match/recv-match/typed binders, dead code included), and eval.
 */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeEvalProgram(forms0: unknown, genv: unknown): unknown {
  const forms0a = xaeT18cEraseForms(xaeNormF64Lits(forms0), null);
  const _pgdm = xaeMacChkPrognDefmacro(xaeMacTagForms(forms0a, null, null));
  const _nxam = (al_truthy(xaeHasDefmacroP(forms0a)) ? xaeMacChkNoXam(forms0a) : true);
  const hasmac = xaeHasDefmacroP(forms0a);
  const _pv0 = (al_truthy(hasmac) ? xaePviForms(forms0a) : xaePrevalidate(forms0a));
  const forms = xaeT21aDesugarForms(forms0a);
  const hasm = xaeModHasFormsP(forms);
  const mres = (
    al_truthy(hasm)
      ? xaeExpandModulesWithPrivsU(forms)
      : [forms, new Map(), new Map(), new Map(), new Map()]
  );
  const expanded0 = al_at(mres, 0n);
  const privmap = al_at(mres, 1n);
  const unqual = al_at(mres, 2n);
  const authcounts = al_at(mres, 3n);
  const _pchk0 = ((al_truthy(hasm) || (al_len(privmap) > 0n)) ? xaeModChkAllPrivsPre(expanded0, privmap) : true);
  const _tic = (
    ((al_len(unqual) > 0n) && al_truthy(xaeHasTraitP(expanded0)))
      ? xaeTraitChkUnqualImports(expanded0, unqual)
      : true
  );
  const scope = (
    (al_truthy(hasm) && (al_len(al_at(mres, 4n)) > 0n))
      ? xaeModScopeBindsAll(forms, al_at(mres, 4n), new Map())
      : new Map()
  );
  const _msc = (al_truthy(xaeHasTraitP(forms)) ? xaeModChkScopeBinds(forms, scope) : true);
  const _tmac = (
    (al_truthy(hasmac) && al_truthy(xaeHasTraitP(expanded0)))
      ? xaeTraitChkMacros(expanded0, xaeTraitMacroNames(expanded0, new Map()))
      : true
  );
  const [expanded1, authcounts2] = (
  al_truthy(xaeHasDefmacroP(expanded0))
    ? (() => {
      const [wout, wac] = xaeMacRunWavesAcc(
      expanded0,
      (xaeMacMaxMg([expanded0], 0n) + 1n),
      0n,
      new Map(),
      unqual,
      privmap,
      hasm,
      authcounts
    );
      return [xaeNormF64Lits(wout), wac];
    })()
    : [expanded0, authcounts]
);
  const _mscw = ((al_len(scope) > 0n) ? xaeModChkScopeBinds(expanded1, scope) : true);
  const stripped = ((al_truthy(hasm) || (al_len(privmap) > 0n)) ? xaeMhStripLoop(expanded1, null) : expanded1);
  const _gcol = (
    (al_truthy(hasm) || (al_len(privmap) > 0n))
      ? xaeModChkGenCollisions(stripped, new Map())
      : true
  );
  const _tpd = xaeChkTopPrognDecls(stripped, xaeTopDefNames(stripped, new Map()));
  const expandedPre = (
    (al_truthy(hasm) || (al_len(privmap) > 0n))
      ? xaeModEnforcePrivsLoop(stripped, privmap, true, authcounts2, null)
      : expanded1
  );
  const _pv1 = (al_truthy(hasmac) ? xaePrevalidate(expandedPre) : true);
  const expanded = (al_truthy(hasmac) ? xaeT21aDesugarForms(expandedPre) : expandedPre);
  const smap1 = xaeT15PrescanAssocs(expanded, xaePrescanTypeDeclsLoop(expanded, xaeGenvStructs(genv)));
  const _smv = xaeSmvProgram(expanded, smap1);
  const _tchk = xaeValidateTopTypes(expanded, smap1);
  const _t21h = xaeT21aChkHelperRedefs(expanded, smap1);
  const _t12 = xaeT12StaticProgram(expanded, smap1, privmap);
  const expandedT15 = xaeT15StaticAndRewrite(expanded, smap1);
  const smap1d = xaeXatPrescanDefs(expandedT15, smap1);
  const ntr = xaeT21nRewrite(expandedT15, smap1);
  const g1 = xaeGenvWithStructs(
    genv,
    ((al_at(ntr, 1n) === null) ? smap1d : mapPut(smap1d, sym("__t21n_dflt"), al_at(ntr, 1n)))
  );
  const evalForms = (al_truthy(xaeGenvCtr(genv)) ? xaeT12eWrProgram(al_at(ntr, 0n), smap1) : al_at(ntr, 0n));
  const g2 = (al_eq(al_at(genv, 17n), sym("check-maps")) ? mapPut(g1, 17n, sym("plain-maps")) : g1);
  const [v, ng] = xaeEvalFormsLoop(xaeTraitOrder(evalForms), g2, null);
  const smap2 = xaeGenvStructs(ng);
  xaeImplChkPending(reverse(al_map_get_or(smap2, sym("__xat_pending_sup"), null)), smap2);
  xaeT15ChkPending(reverse(al_map_get_or(smap2, sym("__xat_t15_pending"), null)), smap2);
  if (((!((smap2.get(sym("__xat_any_gen")) ?? null) === null)) ||
    (!((smap2.get(sym("__xat_any_trait")) ?? null) === null)))) {
    xaeXatAuditProgram(expandedT15, smap2);
  } else {
    true;
  }
  xaeT18bAuditProgram(expandedT15, smap2);
  return [v, ng];
}

/** Builtin handler for xa-jit-call evaluating forms in a fresh isolated env and invoking only a newly defined user closure. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeBXaJitCall(args: unknown, genv: unknown): unknown {
  xaeArity3(args, "xa-jit-call");
  const forms = head(args);
  const fnName = xaeExpectStr(head(tail(args)), "xa-jit-call");
  const callArgs = nth(2n, args);
  xaeCheckProperList(forms, "xa-jit-call");
  xaeCheckProperList(callArgs, "xa-jit-call");
  const jitEnv0 = xaeGenvWithNestTry(xaeGenvWithTryDepth(xaeMakeEnv(), xaeGenvTryDepth(genv)), xaeGenvNestTry(genv));
  const fnSym = stringToSymbol(fnName);
  const bm0 = xaeGenvBindings(jitEnv0);
  const preVal = al_map_get_or(bm0, fnSym, xaeOkSentinel);
  const [_res, jitEnv1] = xaeEvalProgram(forms, jitEnv0);
  const bm1 = xaeGenvBindings(jitEnv1);
  if ((!bm1.has(fnSym))) {
    return xaeRaise(("Unknown user function in xa-jit-call: " + fnName));
  } else {
    const fn = (bm1.get(fnSym) ?? null);
    if ((al_eq(fn, preVal) ||
      (!al_truthy(functionp(fn))) ||
      (!(al_eq(al_at(fn(), 0n), sym("xae-clo")) || al_eq(al_at(fn(), 0n), sym("xae-raw-ctor")))))) {
      return xaeRaise(("Unknown user function in xa-jit-call: " + fnName));
    } else {
      const [cres, _jitEnv2] = xaeApplyTail(fn, callArgs, jitEnv1);
      return xaeSingle(cres);
    }
  }
}

xaeDefBCap(xaeBSysArgv, "sys-argv", Bangio, sysArgv);

xaeDefBCap(xaeBSysStat, "sys-stat", BangfsRo, sysStat, str);

xaeDefBCap(xaeBSysLstat, "sys-lstat", BangfsRo, sysLstat, str);

xaeDefBCap(xaeBSysReadlink, "sys-readlink", BangfsRo, sysReadlink, str);

xaeDefBCap(xaeBSysGetcwd, "sys-getcwd", BangfsRo, sysGetcwd);

xaeDefBCap(xaeBSysMkdir, "sys-mkdir", Bangfs, sysMkdir, str);

xaeDefBCap(xaeBSysRename, "sys-rename", Bangfs, sysRename, str, str);

xaeDefBCap(xaeBSysUnlink, "sys-unlink", Bangfs, sysUnlink, str);

xaeDefBCap(xaeBSysTimeNs, "sys-time-ns", Bangio, sysTimeNs);

xaeDefBCap(xaeBSysWallSeconds, "sys-wall-seconds", Bangio, sysWallSeconds);

xaeDefBCap(xaeBSysReaddir, "sys-readdir", BangfsRo, sysReaddir, str);

/**
 * Builtin handler for sys-exec delegating stdin and argv validation to the host runtime so every error message
 * (Expected string, Expected pair, NUL byte, argv over 1048576 entries or 16 MiB) is byte-identical to the compiled
 * backends, which check stdin first; it also walks a long argv once instead of twice.
 */
/** @caps !exec */
export function xaeBSysExec(args: unknown, genv: unknown): unknown {
  xaeArity2(args, "sys-exec");
  return sysExec(head(args), head(tail(args)));
}

/**
 * Builtin handler for proc-spawn delegating argv validation to the host runtime so every error message (Expected pair,
 * Expected string, NUL byte, argv over 1048576 entries or 16 MiB) is byte-identical to the compiled backends.
 */
/** @caps !exec */
export function xaeBProcSpawn(args: unknown, genv: unknown): unknown {
  return procSpawn(xaeArity1(args, "proc-spawn"));
}

/**
 * Builtin handler for proc-write delegating to the host runtime, which validates the handle before the data argument
 * exactly like the compiled backends (binary-safe string write, or nil to close the child's stdin).
 */
/** @caps !exec */
export function xaeBProcWrite(args: unknown, genv: unknown): unknown {
  xaeArity2(args, "proc-write");
  return procWrite(head(args), head(tail(args)));
}

/** Builtin handler for proc-read-line reading one dynamic newline-delimited line from child stdout. */
/** @caps !exec */
export function xaeBProcReadLine(args: unknown, genv: unknown): unknown {
  const h = xaeArity1(args, "proc-read-line");
  return procReadLine(h);
}

/** Builtin handler for proc-wait closing stdin, draining stdout to EOF, reaping the child, and returning normalized exit status. */
/** @caps !exec */
export function xaeBProcWait(args: unknown, genv: unknown): unknown {
  const h = xaeArity1(args, "proc-wait");
  return procWait(h);
}

/** Sequentially evaluates pmap over a proper list under the non-tail task barrier, preserving compiled error parity. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaePmapLoop(fn: unknown, xs: unknown, genv: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return [reverse(acc), genv];
  } else if (pairp(xs)) {
    const [v, ng] = xaeApplyTaskNt(fn, [head(xs)], genv);
    return xaePmapLoop(fn, tail(xs), ng, cons(v, acc));
  } else {
    return xaeRaise("Expected pair");
  }
}

/**
 * Builtin handler for pmap: rejects a non-callable (or future) function, then, like compiled code, raises "Expected pair"
 * for anything but a proper list before any element runs.
 */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeBPmap(args: unknown, genv: unknown): unknown {
  xaeArity2(args, "pmap");
  const fn = head(args);
  const xs = head(tail(args));
  if (((!al_truthy(functionp(fn))) || al_truthy(xaeFuturep(fn)))) {
    return xaeRaise("Not callable");
  } else if ((xaeProperListLenLoop(xs, 0n) < 0n)) {
    return xaeRaise("Expected pair");
  } else {
    return xaePmapLoop(fn, xs, genv, null);
  }
}

/** Builtin handler for force evaluating a future thunk under the task barrier and memoizing the result by future id. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeBForce(args: unknown, genv: unknown): unknown {
  const f = xaeArity1(args, "force");
  if (al_truthy(xaeFuturep(f))) {
    const desc = f();
    const thunk = al_at(desc, 1n);
    const fid = al_vec_get_or(desc, 2n, -1n);
    const fc = xaeGenvFcache(genv);
    const cmap = tail(fc);
    if (((fid >= 0n) && cmap.has(fid))) {
      return [(cmap.get(fid) ?? null), genv];
    } else {
      const [v, ng] = xaeApplyTask(thunk, null, genv);
      const sv = xaeSingle(v);
      const fc2 = xaeGenvFcache(ng);
      const ng2 = ((fid >= 0n) ? xaeGenvWithFcache(ng, cons(head(fc2), mapPut(tail(fc2), fid, sv))) : ng);
      return [sv, ng2];
    }
  } else {
    return xaeRaise(("force expects future, got " + xaeFormatSexp(f)));
  }
}

xaeDefB(xaeBFuturep, "futurep", xaeFuturep, any);

/**
 * Maps a callable across vector elements under the task barrier, returning a new immutable vector. Each element call
 * is non-tail (`xae-apply-task-nt`, like `pmap`): a typed callee's `-> T` checks its own element result, never the
 * enclosing definition's pending typed tail return (that is the result vector).
 */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaePmapVecLoop(fn: unknown, v: unknown, i: unknown, n: unknown, genv: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return [vec(...reverse(acc)), genv];
  } else {
    const [val, ng] = xaeApplyTaskNt(fn, [al_at(v, i)], genv);
    return xaePmapVecLoop(fn, v, al_wrap((i + 1n)), n, ng, cons(val, acc));
  }
}

/** Builtin handler for pmap-vec validating callable and boxed-vector arguments (rejecting raw structs for AOT parity) before task-isolated mapping. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeBPmapVec(args: unknown, genv: unknown): unknown {
  xaeArity2(args, "pmap-vec");
  const fn = head(args);
  const v = head(tail(args));
  if (((!al_truthy(functionp(fn))) || al_truthy(xaeFuturep(fn)))) {
    return xaeRaise("Not callable");
  } else if ((!al_truthy(xaePlainVecP(v)))) {
    return xaeRaise("Runtime type error");
  } else {
    return xaePmapVecLoop(fn, v, 0n, al_len(v), genv, null);
  }
}

/**
 * Evaluates one pfold element by applying fn then combine under the task barrier, both non-tail so a typed callee's
 * `-> T` checks its own result rather than joining the caller's pending typed tail return.
 */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaePfoldStep(fn: unknown, combine: unknown, el: unknown, acc: unknown, genv: unknown): unknown {
  const [mapped, ng1] = xaeApplyTaskNt(fn, [el], genv);
  const [nacc, ng2] = xaeApplyTaskNt(combine, [acc, mapped], ng1);
  return [nacc, ng2];
}

/** Folds a proper list left-to-right with xae-pfold-step under the task barrier. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaePfoldListLoop(fn: unknown, combine: unknown, xs: unknown, acc: unknown, genv: unknown): unknown {
  if ((xs === null)) {
    return [acc, genv];
  } else if (pairp(xs)) {
    const [nacc, ng] = xaePfoldStep(fn, combine, head(xs), acc, genv);
    return xaePfoldListLoop(fn, combine, tail(xs), nacc, ng);
  } else {
    return xaeRaise("pfold expects proper list");
  }
}

/** Reads element i from a generic or packed typed vector (vec, i64, f64, f32, i32, u8) for pfold. */
export function xaePfoldElem(coll: unknown, kind: unknown, i: unknown): unknown {
  switch (kind) {
    case sym("vec"):
    {
      return al_at(coll, i);
    }
    case sym("i64"):
    {
      return al_vec_ref(coll, i);
    }
    case sym("f64"):
    {
      return al_vec_ref(coll, i);
    }
    case sym("f32"):
    {
      return al_vec_ref(coll, i);
    }
    case sym("i32"):
    {
      return al_vec_ref(coll, i);
    }
    default:
    {
      return al_vec_ref(coll, i);
    }
  }
}

/** Folds a contiguous chunk [i, n) of an indexed collection using xae-pfold-step. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaePfoldIdxLoop(fn: unknown, combine: unknown, coll: unknown, kind: unknown, i: unknown, n: unknown, acc: unknown, genv: unknown): unknown {
  if ((i >= n)) {
    return [acc, genv];
  } else {
    const [nacc, ng] = xaePfoldStep(fn, combine, xaePfoldElem(coll, kind, i), acc, genv);
    return xaePfoldIdxLoop(fn, combine, coll, kind, al_wrap((i + 1n)), n, nacc, ng);
  }
}

/** Computes the chunk count floor(n/32) clamped to [1, 4096], matching the compiled runtime's pfold reduction tree. */
export function xaePfoldK(n: unknown): unknown {
  const k = al_div(n, 32n);
  if ((k < 1n)) {
    return 1n;
  } else if ((k > 4096n)) {
    return 4096n;
  } else {
    return k;
  }
}

/** Reduces chunks independently from init and merges chunk totals with combine to mirror compiled pfold associativity. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaePfoldChunks(fn: unknown, combine: unknown, init: unknown, coll: unknown, kind: unknown, n: unknown, k: unknown, j: unknown, lo: unknown, total: unknown, genv: unknown): unknown {
  if ((j >= k)) {
    return [total, genv];
  } else {
    const hi = al_div(((j + 1n) * n), k);
    const [r, g1] = xaePfoldIdxLoop(fn, combine, coll, kind, lo, hi, init, genv);
    if ((j === 0n)) {
      return xaePfoldChunks(fn, combine, init, coll, kind, n, k, (j + 1n), hi, r, g1);
    } else {
      const [nt, g2] = xaeApplyTaskNt(combine, [total, xaeSingle(r)], g1);
      return xaePfoldChunks(fn, combine, init, coll, kind, n, k, (j + 1n), hi, nt, g2);
    }
  }
}

/** Dispatches chunked pfold reduction over an indexed collection, returning init directly when empty. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaePfoldRun(fn: unknown, combine: unknown, init: unknown, coll: unknown, kind: unknown, n: unknown, genv: unknown): unknown {
  if ((n <= 0n)) {
    return [init, genv];
  } else {
    return xaePfoldChunks(fn, combine, init, coll, kind, n, xaePfoldK(n), 0n, 0n, null, genv);
  }
}

/**
 * Builtin handler for pfold validating callables and dispatching across vec, packed vectors, and proper lists; as in
 * compiled code an improper list raises "Expected pair" and any other collection "Runtime type error".
 */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeBPfold(args: unknown, genv: unknown): unknown {
  xaeArity4(args, "pfold");
  const fn = head(args);
  const combine = head(tail(args));
  const init = nth(2n, args);
  const coll = nth(3n, args);
  if (((!al_truthy(functionp(fn))) || al_truthy(xaeFuturep(fn)))) {
    return xaeRaise("Not callable");
  } else if (((!al_truthy(functionp(combine))) || al_truthy(xaeFuturep(combine)))) {
    return xaeRaise("Not callable");
  } else if (al_truthy(xaeRawStructP(coll))) {
    return xaeRaise("Runtime type error");
  } else if (al_truthy(xaeVecp(coll))) {
    return xaePfoldRun(fn, combine, init, coll, sym("vec"), al_len(coll), genv);
  } else if (Array.isArray(coll)) {
    return xaePfoldRun(fn, combine, init, coll, sym("i64"), al_len(coll), genv);
  } else if ((coll instanceof Float32Array)) {
    return xaePfoldRun(fn, combine, init, coll, sym("f32"), al_len(coll), genv);
  } else if ((coll instanceof Int32Array)) {
    return xaePfoldRun(fn, combine, init, coll, sym("i32"), al_len(coll), genv);
  } else if ((coll instanceof Uint8Array)) {
    return xaePfoldRun(fn, combine, init, coll, sym("u8"), al_len(coll), genv);
  } else if ((coll instanceof Float64Array)) {
    return xaePfoldRun(fn, combine, init, coll, sym("f64"), al_len(coll), genv);
  } else if (((coll === null) || pairp(coll))) {
    if ((xaeProperListLenLoop(coll, 0n) < 0n)) {
      return xaeRaise("Expected pair");
    } else {
      return xaePfoldRun(fn, combine, init, vec(...coll), sym("vec"), al_len(coll), genv);
    }
  } else {
    return xaeRaise("Runtime type error");
  }
}

/** Scan only after native-style fixnum checks (scanner positions are clamped, not bounds-checked). */
export function xaeBByteScan(args: unknown, name: unknown, op: unknown): unknown {
  xaeArity2(args, name);
  const s = xaeExpectStr(head(args), name);
  const i = head(tail(args));
  if ((numberp(i) && al_truthy(xaeFix61p(i)))) {
    return op(s, i);
  } else {
    return xaeRaise("Index out of bounds");
  }
}

/** Dispatch the ASCII-whitespace scanner with native offset errors. */
export function xaeBBytesSkipWs(args: unknown, genv: unknown): unknown {
  return xaeBByteScan(args, "bytes-skip-ws", bytesSkipWs);
}

/** Dispatch the atom-delimiter scanner with native offset errors. */
export function xaeBBytesScanAtom(args: unknown, genv: unknown): unknown {
  return xaeBByteScan(args, "bytes-scan-atom", bytesScanAtom);
}

/** Check both fixnum arguments before searching; a valid fixnum needle is masked to a byte. */
export function xaeBBytesFindByte(args: unknown, genv: unknown): unknown {
  xaeArity3(args, "bytes-find-byte");
  const s = xaeExpectStr(head(args), "bytes-find-byte");
  const i = head(tail(args));
  const b = nth(2n, args);
  if ((numberp(i) && al_truthy(xaeFix61p(i)) && numberp(b) && al_truthy(xaeFix61p(b)))) {
    return bytesFindByte(s, i, b);
  } else {
    return xaeRaise("Index out of bounds");
  }
}

/**
 * Native checks in native order (a string, then a fixnum start; a negative start scans from 0), then the reference
 * scan below rather than the native kernel, so alien-eval parity independently checks the SIMD paths.
 */
export function xaeBBytesFindHtmlSpecial(args: unknown, genv: unknown): unknown {
  xaeArity2(args, "bytes-find-html-special");
  const s = xaeExpectStr(head(args), "bytes-find-html-special");
  const i = head(tail(args));
  if ((numberp(i) && al_truthy(xaeFix61p(i)))) {
    return xaeHtmlSpecialAt(s, ((i < 0n) ? 0n : i), al_len(s));
  } else {
    return xaeRaise("Index out of bounds");
  }
}

/** Reference HTML special scan: the first index >= i of `"` (34), `&` (38), `'` (39), `<` (60) or `>` (62), else -1. */
export function xaeHtmlSpecialAt(s: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return -1n;
  } else {
    const b = al_at(s, i);
    if (((b === 34n) || (b === 38n) || (b === 39n) || (b === 60n) || (b === 62n))) {
      return i;
    } else {
      return xaeHtmlSpecialAt(s, al_wrap((i + 1n)), n);
    }
  }
}

/** Mirror the runtime's checked start offset and end-of-string sentinel. */
export function xaeBBytesFindNonAscii(args: unknown, genv: unknown): unknown {
  xaeArity2(args, "bytes-find-non-ascii");
  const s = xaeExpectStr(head(args), "bytes-find-non-ascii");
  const i = xaeExpectCidx(head(tail(args)), "bytes-find-non-ascii");
  if (((i < 0n) || (i > al_len(s)))) {
    return xaeRaise("Index out of bounds");
  } else {
    return bytesFindNonAscii(s, i);
  }
}

/** Dispatch bounded scans after checking offsets with native fixnum semantics. */
export function xaeBBoundedScan(args: unknown, name: unknown, mode: unknown): unknown {
  if (al_eq(mode, sym("find"))) {
    xaeArity4(args, name);
  } else {
    xaeArity3(args, name);
  }
  const b = (al_eq(mode, sym("find")) ? xaeExpectCidx(nth(3n, args), name) : 0n);
  const s = xaeExpectStr(head(args), name);
  const i = xaeExpectCidx(head(tail(args)), name);
  const end = xaeExpectCidx(nth(2n, args), name);
  if (al_eq(mode, sym("find"))) {
    return bytesFindByteIn(s, i, end, b);
  } else if (al_eq(mode, sym("special"))) {
    return bytesFindJsonSpecial(s, i, end);
  } else {
    return bytesSkipJsonWs(s, i, end);
  }
}

xaeDefBBytesAt(xaeBBytesI64At, "bytes-i64-at", 8n, bytesI64At);

/**
 * Builtin handler for slice: fixnum start/end (else out of bounds), then a string/slice source, then 0 <= start <= end <= len,
 * in compiled code's order.
 */
export function xaeBSlice(args: unknown, genv: unknown): unknown {
  xaeArity3(args, "slice");
  const src = head(args);
  const st = xaeExpectCidx(head(tail(args)), "slice");
  const en = xaeExpectCidx(nth(2n, args), "slice");
  const n = (stringp(src) ? al_len(src) : (al_truthy(slicep(src)) ? al_len(src) : xaeRaise("Expected string")));
  if (((st < 0n) || (st > en) || (en > n))) {
    return xaeRaise("Index out of bounds");
  } else {
    return al_sub(src, st, en);
  }
}

xaeDefB(xaeBSlicep, "slicep", slicep, any);

xaeDefB(xaeBSliceLen, "slice-len", len, slice);

xaeDefBRef(xaeBSliceRef, "slice-ref", slice, cidx, len, at);

xaeDefB(xaeBSliceToString, "slice-to-string", str, slice);

xaeDefB(xaeBSliceToSymbol, "slice-to-symbol", sym, slice);

/** Builtin handler for slice-eq comparing byte contents of any combination of strings and slices. */
export function xaeBSliceEq(args: unknown, genv: unknown): unknown {
  xaeArity2(args, "slice-eq");
  const a = head(args);
  const b = head(tail(args));
  if (((stringp(a) || al_truthy(slicep(a))) && (stringp(b) || al_truthy(slicep(b))))) {
    return sliceEq(a, b);
  } else {
    return xaeRaise("Expected string");
  }
}

/** Checks that every map-from-pairs element is a cons pair ("Expected pair"); like compiled code, a non-list tail ends the walk. */
export function xaeCheckAlist(xs: unknown): unknown {
  if ((!pairp(xs))) {
    return true;
  } else if (pairp(head(xs))) {
    return xaeCheckAlist(tail(xs));
  } else {
    return xaeRaise("Expected pair");
  }
}

/** Inserts key-value pairs from a validated alist into acc with raw-struct and NaN key equivalence (stopping on any non-pair tail). */
export function xaeMapFromPairsLoop(ps: unknown, acc: unknown, plain: boolean): unknown {
  if ((!pairp(ps))) {
    return acc;
  } else {
    const p = head(ps);
    return xaeMapFromPairsLoop(tail(ps), xaeMapPutEq(acc, head(p), tail(p), plain), plain);
  }
}

/** Builtin handler for map-from-pairs returning an empty map for non-list inputs and validating alists otherwise. */
export function xaeBMapFromPairs(args: unknown, genv: unknown): unknown {
  const ps = xaeArity1(args, "map-from-pairs");
  if (((ps === null) || pairp(ps))) {
    xaeCheckAlist(ps);
    return xaeMapFromPairsLoop(ps, new Map(), xaeGenvPlainMapsP(genv));
  } else {
    return new Map();
  }
}

/** Merges entries of host map b over acc with raw-struct and NaN key equivalence. */
export function xaeMapMergeLoop(b: ReadonlyMap<unknown, unknown>, ks: readonly unknown[], acc: unknown, plain: boolean): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    return xaeMapMergeLoop(b, tail(ks), xaeMapPutEq(acc, k, (b.get(k) ?? null), plain), plain);
  }
}

/** Merges a list of (key . val) NaN-key entries into acc without host map get lookups. */
export function xaeMapMergeEntries(entries: readonly unknown[], acc: unknown, plain: boolean): unknown {
  if ((entries === null)) {
    return acc;
  } else {
    const e = head(entries);
    return xaeMapMergeEntries(tail(entries), xaeMapPutEq(acc, head(e), tail(e), plain), plain);
  }
}

/** Builtin handler for map-merge overlaying b's entries (including NaN-key entries) onto a. */
export function xaeBMapMerge(args: unknown, genv: unknown): unknown {
  xaeArity2(args, "map-merge");
  const a = xaeExpectMap(head(args), "map-merge");
  const b = xaeExpectMap(head(tail(args)), "map-merge");
  const bbase = (al_truthy(xaeNanMapP(b)) ? xaeNanMapBase(b) : b);
  const plain = xaeGenvPlainMapsP(genv);
  const acc1 = xaeMapMergeLoop(bbase, mapKeys(bbase), a, plain);
  if (al_truthy(xaeNanMapP(b))) {
    return xaeMapMergeEntries(xaeNanMapEntries(b), acc1, plain);
  } else {
    return acc1;
  }
}

/** Folds host-map entries `(fn acc k v)` over keys ks, threading updated global env. */
// local
/** @caps (!io !fs !net !exec !actors !jit !try) */
function xaeMapFoldKeys(fn: unknown, m: unknown, ks: unknown, acc: unknown, genv: unknown): unknown {
  if ((ks === null)) {
    return [acc, genv];
  } else {
    const k = head(ks);
    const [nacc, ng] = xaeApplyNt(fn, [acc, k, (m.get(k) ?? null)], genv);
    return xaeMapFoldKeys(fn, m, tail(ks), xaeSingle(nacc), ng);
  }
}

/** Folds a list of NaN-key `(k . v)` entries `(fn acc k v)`, threading updated global env. */
// local
/** @caps (!io !fs !net !exec !actors !jit !try) */
function xaeMapFoldEntries(fn: unknown, entries: unknown, acc: unknown, genv: unknown): unknown {
  if ((entries === null)) {
    return [acc, genv];
  } else {
    const e = head(entries);
    const [nacc, ng] = xaeApplyNt(fn, [acc, head(e), tail(e)], genv);
    return xaeMapFoldEntries(fn, tail(entries), xaeSingle(nacc), ng);
  }
}

/** Builtin handler for unordered `(map-fold fn init m)` validating callable fn and map m, including NaN-key entries. */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeBMapFold(args: unknown, genv: unknown): unknown {
  xaeArity3(args, "map-fold");
  const fn = head(args);
  const init = head(tail(args));
  const m = nth(2n, args);
  if (((!al_truthy(functionp(fn))) || al_truthy(xaeFuturep(fn)))) {
    return xaeRaise("Not callable");
  } else {
    const mv = xaeExpectMap(m, "map-fold");
    const mbase = (al_truthy(xaeNanMapP(mv)) ? xaeNanMapBase(mv) : mv);
    const [acc1, g1] = xaeMapFoldKeys(fn, mbase, mapKeys(mbase), init, genv);
    if (al_truthy(xaeNanMapP(mv))) {
      return xaeMapFoldEntries(fn, xaeNanMapEntries(mv), acc1, g1);
    } else {
      return [acc1, g1];
    }
  }
}

/** Validates a proper list of f64 or integer values for f64-vec-from-list. */
export function xaeCheckF64numList(xs: unknown, who: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if (pairp(xs)) {
    xaeExpectF64num(head(xs), who);
    return xaeCheckF64numList(tail(xs), who);
  } else {
    return xaeRaise("Expected pair");
  }
}

/** Validates that a builtin argument is a packed f64-vec. */
export function xaeExpectF64vec(v: unknown, name: unknown): unknown {
  if ((v instanceof Float64Array)) {
    return v;
  } else {
    return xaeRaise(("f64-vec operation expects an f64-vec, got " + xaeTypeName(v)));
  }
}

xaeDefB(xaeBF64Vecp, "f64-vecp", f64Vecp, any);

/** Builtin handler for f64-vec-from-list checking numeric list elements before constructing a packed f64-vec. */
export function xaeBF64VecFromList(args: unknown, genv: unknown): unknown {
  const xs = xaeArity1(args, "f64-vec-from-list");
  xaeCheckF64numList(xs, "f64-vec-from-list");
  return Float64Array.from(xs, Number);
}

xaeDefB(xaeBF64VecLen, "f64-vec-len", f64VecLen, f64vec);

xaeDefBRef(xaeBF64VecRef, "f64-vec-ref", f64vec, cidx, f64VecLen, f64VecRef);

xaeDefBSet(xaeBF64VecSet, "f64-vec-set", f64vec, f64numF64, f64VecLen, f64VecSet);

xaeDefBVeclen2(xaeBF64VecDot, "f64-vec-dot", f64vec, f64VecLen, f64VecDot);

xaeDefBVeclen2(xaeBF64VecAdd, "f64-vec-add", f64vec, f64VecLen, f64VecAdd);

xaeDefBVeclen2(xaeBF64VecMul, "f64-vec-mul", f64vec, f64VecLen, f64VecMul);

xaeDefB(xaeBF64VecScale, "f64-vec-scale", f64VecScale, f64vec, f64);

xaeDefB(xaeBF64VecSum, "f64-vec-sum", f64VecSum, f64vec);

/** Builtin handler for f64-vec-axpy verifying scalar f64 and matching vector lengths before computing a*x + y. */
export function xaeBF64VecAxpy(args: unknown, genv: unknown): unknown {
  xaeArity3(args, "f64-vec-axpy");
  const a = xaeExpectF64(head(args), "f64-vec-axpy");
  const x = xaeExpectF64vec(head(tail(args)), "f64-vec-axpy");
  const y = xaeExpectF64vec(head(tail(tail(args))), "f64-vec-axpy");
  if ((!(al_len(x) === al_len(y)))) {
    return xaeRaise("Index out of bounds");
  } else {
    return f64VecAxpy(a, x, y);
  }
}

/** Validates that a builtin argument is a packed i64-vec. */
export function xaeExpectI64vec(v: unknown, name: unknown): unknown {
  if (Array.isArray(v)) {
    return v;
  } else {
    return xaeRaise(("i64-vec operation expects an i64-vec, got " + xaeTypeName(v)));
  }
}

/** Checks a packed i64 lane before calling the native builtin, preserving its integer error. */
export function xaeExpectI64Elem(v: unknown): unknown {
  if (al_truthy(xaeFix64p(v))) {
    return v;
  } else {
    return xaeRaise("Expected integer");
  }
}

/** Validates a proper list of signed 64-bit integers for i64-vec-from-list. */
export function xaeCheckI64List(xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if (pairp(xs)) {
    xaeExpectI64Elem(head(xs));
    return xaeCheckI64List(tail(xs));
  } else {
    return xaeRaise("Expected pair");
  }
}

xaeDefB(xaeBI64Vecp, "i64-vecp", i64Vecp, any);

xaeDefB(xaeBI64VecLen, "i64-vec-len", i64VecLen, i64vec);

/** Builtin handler for i64-vec-make enforcing size 0..33554432 and a signed 64-bit fill value. */
export function xaeBI64VecMake(args: unknown, genv: unknown): unknown {
  xaeArity2(args, "i64-vec-make");
  const n = xaeExpectIdx(head(args), "i64-vec-make");
  if (((n < 0n) || (n > 33554432n))) {
    return xaeRaise("Vector size out of range (valid sizes are 0 to 33554432 elements)");
  } else {
    const fill = xaeExpectI64Elem(head(tail(args)));
    return new Array(al_idx(n)).fill(fill);
  }
}

/** Builtin handler for i64-vec-from-list checking signed 64-bit elements before constructing a packed i64-vec. */
export function xaeBI64VecFromList(args: unknown, genv: unknown): unknown {
  const xs = xaeArity1(args, "i64-vec-from-list");
  xaeCheckI64List(xs);
  return [...xs];
}

xaeDefBRef(xaeBI64VecRef, "i64-vec-ref", i64vec, cidx, i64VecLen, i64VecRef);

/** Builtin handler for i64-vec-set supporting negative fixnum indices and signed 64-bit elements. */
export function xaeBI64VecSet(args: unknown, genv: unknown): unknown {
  xaeArity3(args, "i64-vec-set");
  const v = xaeExpectI64vec(head(args), "i64-vec-set");
  const idx = xaeExpectCidx(head(tail(args)), "i64-vec-set");
  const n = al_len(v);
  const ridx = ((idx < 0n) ? (idx + n) : idx);
  if (((ridx < 0n) || (ridx >= n))) {
    return xaeRaise("Index out of bounds");
  } else {
    const val = xaeExpectI64Elem(nth(2n, args));
    return i64VecSet(v, ridx, val);
  }
}

xaeDefB(xaeBI64VecSum, "i64-vec-sum", i64VecSum, i64vec);

/** Validates that a builtin argument is a packed f32-vec. */
export function xaeExpectF32vec(v: unknown, name: unknown): unknown {
  if ((v instanceof Float32Array)) {
    return v;
  } else {
    return xaeRaise(("f32-vec operation expects an f32-vec, got " + xaeTypeName(v)));
  }
}

/** Validates that a builtin argument is a packed i32-vec. */
export function xaeExpectI32vec(v: unknown, name: unknown): unknown {
  if ((v instanceof Int32Array)) {
    return v;
  } else {
    return xaeRaise(("i32-vec operation expects an i32-vec, got " + xaeTypeName(v)));
  }
}

/** Validates that a builtin argument is a packed u8-vec. */
export function xaeExpectU8vec(v: unknown, name: unknown): unknown {
  if ((v instanceof Uint8Array)) {
    return v;
  } else {
    return xaeRaise(("u8-vec operation expects a u8-vec, got " + xaeTypeName(v)));
  }
}

/** Validates that a value is an integer within signed 32-bit range (-2^31..2^31-1). */
export function xaeExpectI32(v: unknown, name: unknown): unknown {
  const n = xaeExpectInt(v, name);
  if (((n >= -2147483648n) && (n <= 2147483647n))) {
    return n;
  } else {
    return xaeRaise("i32 element out of range (expected -2147483648..2147483647)");
  }
}

/** Validates that a value is an integer within unsigned byte range (0..255). */
export function xaeExpectU8(v: unknown, name: unknown): unknown {
  const n = xaeExpectInt(v, name);
  if (((n >= 0n) && (n <= 255n))) {
    return n;
  } else {
    return xaeRaise("u8 element out of range (expected 0..255)");
  }
}

/** Validates a proper list of i32 elements within the 134,217,724-element i32-vec cap. */
export function xaeCheckI32List(xs: unknown, who: unknown, cnt: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if (pairp(xs)) {
    if ((cnt >= 134217724n)) {
      return xaeRaise((who + ": list exceeds max i32-vec length"));
    } else {
      xaeExpectI32(head(xs), who);
      return xaeCheckI32List(tail(xs), who, (cnt + 1n));
    }
  } else {
    return xaeRaise("Expected pair");
  }
}

/** Validates a proper list of u8 bytes within the 268,435,456-element u8-vec cap. */
export function xaeCheckU8List(xs: unknown, who: unknown, cnt: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if (pairp(xs)) {
    if ((cnt >= 268435456n)) {
      return xaeRaise((who + ": list exceeds max u8-vec length"));
    } else {
      xaeExpectU8(head(xs), who);
      return xaeCheckU8List(tail(xs), who, (cnt + 1n));
    }
  } else {
    return xaeRaise("Expected pair");
  }
}

/** Validates a proper list of numeric f32 elements within the 134,217,724-element f32-vec cap. */
export function xaeCheckF32List(xs: unknown, who: unknown, cnt: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if (pairp(xs)) {
    if ((cnt >= 134217724n)) {
      return xaeRaise((who + ": list exceeds max f32-vec length"));
    } else {
      xaeExpectF64num(head(xs), who);
      return xaeCheckF32List(tail(xs), who, (cnt + 1n));
    }
  } else {
    return xaeRaise("Expected pair");
  }
}

xaeDefB(xaeBF32Vecp, "f32-vecp", f32Vecp, any);

xaeDefB(xaeBF32VecLen, "f32-vec-len", f32VecLen, f32vec);

/** Builtin handler for f32-vec-make enforcing size 0..134217724 and numeric fill value. */
export function xaeBF32VecMake(args: unknown, genv: unknown): unknown {
  xaeArity2(args, "f32-vec-make");
  const n = xaeExpectIdx(head(args), "f32-vec-make");
  if (((n < 0n) || (n > 134217724n))) {
    return xaeRaise("Vector size out of range (valid sizes are 0 to 134217724 elements)");
  } else {
    const fill = xaeExpectF64num(head(tail(args)), "f32-vec-make");
    return new Float32Array(al_idx(n)).fill(fill);
  }
}

/** Builtin handler for f32-vec-from-list checking list length and element types before building an f32-vec. */
export function xaeBF32VecFromList(args: unknown, genv: unknown): unknown {
  const xs = xaeArity1(args, "f32-vec-from-list");
  xaeCheckF32List(xs, "f32-vec-from-list", 0n);
  return new Float32Array(xs);
}

xaeDefBRef(xaeBF32VecRef, "f32-vec-ref", f32vec, cidx, f32VecLen, f32VecRef);

xaeDefBSet(xaeBF32VecSet, "f32-vec-set", f32vec, f64num, f32VecLen, f32VecSet);

xaeDefBVeclen2(xaeBF32VecDot, "f32-vec-dot", f32vec, f32VecLen, f32VecDot);

xaeDefBVeclen2(xaeBF32VecAdd, "f32-vec-add", f32vec, f32VecLen, f32VecAdd);

xaeDefB(xaeBF32VecScale, "f32-vec-scale", f32VecScale, f32vec, f64num);

xaeDefB(xaeBF32VecSum, "f32-vec-sum", f32VecSum, f32vec);

xaeDefB(xaeBI32Vecp, "i32-vecp", i32Vecp, any);

xaeDefB(xaeBI32VecLen, "i32-vec-len", i32VecLen, i32vec);

/** Builtin handler for i32-vec-make enforcing size 0..134217724 and signed 32-bit fill value. */
export function xaeBI32VecMake(args: unknown, genv: unknown): unknown {
  xaeArity2(args, "i32-vec-make");
  const n = xaeExpectIdx(head(args), "i32-vec-make");
  if (((n < 0n) || (n > 134217724n))) {
    return xaeRaise("Vector size out of range (valid sizes are 0 to 134217724 elements)");
  } else {
    const fill = xaeExpectI32(head(tail(args)), "i32-vec-make");
    return new Int32Array(al_idx(n)).fill(Number(fill));
  }
}

/** Builtin handler for i32-vec-from-list checking list length and i32 element range before building an i32-vec. */
export function xaeBI32VecFromList(args: unknown, genv: unknown): unknown {
  const xs = xaeArity1(args, "i32-vec-from-list");
  xaeCheckI32List(xs, "i32-vec-from-list", 0n);
  return Int32Array.from(xs, Number);
}

xaeDefBRef(xaeBI32VecRef, "i32-vec-ref", i32vec, cidx, i32VecLen, i32VecRef);

xaeDefBSet(xaeBI32VecSet, "i32-vec-set", i32vec, i32, i32VecLen, i32VecSet);

xaeDefBVeclen2(xaeBI32VecAdd, "i32-vec-add", i32vec, i32VecLen, i32VecAdd);

/** i32-vec-dot is exact (mathematical integer, BigInt when needed). */
export function xaeI32DotLoop(a: unknown, b: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    return xaeI32DotLoop(a, b, al_wrap((i + 1n)), n, (acc + (al_vec_ref(a, i) * al_vec_ref(b, i))));
  }
}

/** Builtin handler for i32-vec-dot checking equal lengths and computing an exact arbitrary-precision dot product. */
export function xaeBI32VecDot(args: unknown, genv: unknown): unknown {
  xaeArity2(args, "i32-vec-dot");
  const a = xaeExpectI32vec(head(args), "i32-vec-dot");
  const b = xaeExpectI32vec(head(tail(args)), "i32-vec-dot");
  if ((!(al_len(a) === al_len(b)))) {
    return xaeRaise("Index out of bounds");
  } else {
    return xaeI32DotLoop(a, b, 0n, al_len(a), 0n);
  }
}

xaeDefB(xaeBI32VecSum, "i32-vec-sum", i32VecSum, i32vec);

xaeDefB(xaeBU8Vecp, "u8-vecp", u8Vecp, any);

xaeDefB(xaeBU8VecLen, "u8-vec-len", u8VecLen, u8vec);

/** Builtin handler for u8-vec-make enforcing size 0..268435456 and byte fill value in 0..255. */
export function xaeBU8VecMake(args: unknown, genv: unknown): unknown {
  xaeArity2(args, "u8-vec-make");
  const n = xaeExpectIdx(head(args), "u8-vec-make");
  if (((n < 0n) || (n > 268435456n))) {
    return xaeRaise("Vector size out of range (valid sizes are 0 to 268435456 elements)");
  } else {
    const fill = xaeExpectU8(head(tail(args)), "u8-vec-make");
    return new Uint8Array(al_idx(n)).fill(Number(fill));
  }
}

/** Builtin handler for u8-vec-from-list checking list length and byte element range before building a u8-vec. */
export function xaeBU8VecFromList(args: unknown, genv: unknown): unknown {
  const xs = xaeArity1(args, "u8-vec-from-list");
  xaeCheckU8List(xs, "u8-vec-from-list", 0n);
  return Uint8Array.from(xs, Number);
}

xaeDefBRef(xaeBU8VecRef, "u8-vec-ref", u8vec, cidx, u8VecLen, u8VecRef);

xaeDefBSet(xaeBU8VecSet, "u8-vec-set", u8vec, u8, u8VecLen, u8VecSet);

/** Copy string bytes with the same bounds and persistent semantics as compiled code. */
export function xaeBU8VecCopyStr(args: unknown, genv: unknown): unknown {
  xaeArity3(args, "u8-vec-copy-str");
  const v = xaeExpectU8vec(head(args), "u8-vec-copy-str");
  const s = xaeExpectStr(nth(2n, args), "u8-vec-copy-str");
  const i = xaeExpectCidx(head(tail(args)), "u8-vec-copy-str");
  if (((i < 0n) || (i > (al_len(v) - al_len(s))))) {
    return xaeRaise("Index out of bounds");
  } else {
    return u8VecCopyStr(v, i, s);
  }
}

/** Enforces an exact argument count for the wide byte-buffer builtins, returning args. */
export function xaeArityExact(args: unknown, n: bigint, name: unknown): unknown {
  const got = xaeProperListLenLoop(args, 0n);
  if ((got === n)) {
    return args;
  } else {
    return xaeRaiseArity("function", n, got);
  }
}

/**
 * True when a 2D rectangle (rows rows of w bytes, row r at off + r * st) fits a len-byte vector, by the compiled
 * runtime's rule: off <= len always, and with rows > 0 and w > 0 also w <= len - off and, compared by division so
 * no product can overflow, (rows - 1) * st <= len - off - w. All arguments are non-negative fixnums.
 */
export function xaeSpan2dOk(vlen: bigint, off: bigint, st: bigint, w: bigint, rows: bigint): boolean {
  if ((off > vlen)) {
    return null;
  } else if (((rows === 0n) || (w === 0n))) {
    return true;
  } else if ((w > (vlen - off))) {
    return null;
  } else if (((rows === 1n) || (st === 0n))) {
    return true;
  } else {
    return al_bool(((rows - 1n) <= al_wrap(al_div(((vlen - off) - w), st))));
  }
}

/**
 * Copy a string into rows of a u8-vec with the compiled checks and error order (u8-vec, string, fixnum offset,
 * stride and row count, all non-negative, rectangle inside the vector), then the native copy.
 */
export function xaeBU8VecCopyStr2d(args: unknown, genv: unknown): unknown {
  xaeArityExact(args, 5n, "u8-vec-copy-str-2d");
  const v = xaeExpectU8vec(head(args), "u8-vec-copy-str-2d");
  const s = xaeExpectStr(nth(4n, args), "u8-vec-copy-str-2d");
  const off = xaeExpectCidx(nth(1n, args), "u8-vec-copy-str-2d");
  const st = xaeExpectCidx(nth(2n, args), "u8-vec-copy-str-2d");
  const rows = xaeExpectCidx(nth(3n, args), "u8-vec-copy-str-2d");
  if (((off < 0n) ||
    (st < 0n) ||
    (rows < 0n) ||
    (!(al_truthy(xaeSpan2dOk(al_len(v), off, st, al_len(s), rows)))))) {
    return xaeRaise("Index out of bounds");
  } else {
    return u8VecCopyStr2d(v, off, st, rows, s);
  }
}

/**
 * Blit a rectangle between u8-vecs with the compiled checks and error order (destination then source u8-vec, six
 * non-negative fixnum counts, both rectangles inside their vectors), then the native blit, which reads the source as
 * it was before the call even when it is the destination itself.
 */
export function xaeBU8VecBlit2d(args: unknown, genv: unknown): unknown {
  xaeArityExact(args, 8n, "u8-vec-blit-2d");
  const d = xaeExpectU8vec(head(args), "u8-vec-blit-2d");
  const s = xaeExpectU8vec(nth(3n, args), "u8-vec-blit-2d");
  const doff = xaeExpectCidx(nth(1n, args), "u8-vec-blit-2d");
  const dst = xaeExpectCidx(nth(2n, args), "u8-vec-blit-2d");
  const soff = xaeExpectCidx(nth(4n, args), "u8-vec-blit-2d");
  const sst = xaeExpectCidx(nth(5n, args), "u8-vec-blit-2d");
  const w = xaeExpectCidx(nth(6n, args), "u8-vec-blit-2d");
  const rows = xaeExpectCidx(nth(7n, args), "u8-vec-blit-2d");
  if (((doff < 0n) ||
    (dst < 0n) ||
    (soff < 0n) ||
    (sst < 0n) ||
    (w < 0n) ||
    (rows < 0n) ||
    (!(al_truthy(xaeSpan2dOk(al_len(d), doff, dst, w, rows)))) ||
    (!(al_truthy(xaeSpan2dOk(al_len(s), soff, sst, w, rows)))))) {
    return xaeRaise("Index out of bounds");
  } else {
    return u8VecBlit2d(d, doff, dst, s, soff, sst, w, rows);
  }
}

/** Builtin handler for u8-vec-find checking target byte range and start offset in 0..len before scanning. */
export function xaeBU8VecFind(args: unknown, genv: unknown): unknown {
  xaeArity3(args, "u8-vec-find");
  const v = xaeExpectU8vec(head(args), "u8-vec-find");
  const b = xaeExpectU8(head(tail(args)), "u8-vec-find");
  const st = xaeExpectCidx(nth(2n, args), "u8-vec-find");
  const n = al_len(v);
  if (((st < 0n) || (st > n))) {
    return xaeRaise("Index out of bounds");
  } else {
    return u8VecFind(v, b, st);
  }
}

xaeDefB(xaeBU8VecSum, "u8-vec-sum", u8VecSum, u8vec);

/** Builtin handler for f64 converting an integer, f64, or numeric string into an IEEE-754 f64. */
export function xaeBF64(args: unknown, genv: unknown): unknown {
  const v = xaeArity1(args, "f64");
  if ((numberp(v) || f64p(v) || stringp(v))) {
    return f64(v);
  } else {
    return xaeRaise("Expected integer");
  }
}

xaeDefB(xaeBF64ToInt, "f64->int", f64ToInt, f64num);

xaeDefB(xaeBF64ToStr, "f64->str", f64ToStr, f64num);

xaeDefB(xaeBF64p, "f64p", f64p, any);

xaeDefB(xaeBF64Add, "f64+", f64Plus, f64num, f64num);

xaeDefB(xaeBF64Sub, "f64-", f64_2, f64num, f64num);

xaeDefB(xaeBF64Mul, "f64*", f64Star, f64num, f64num);

xaeDefB(xaeBF64Div, "f64/", f64Div, f64num, f64num);

xaeDefB(xaeBF64sqrt, "f64sqrt", f64sqrt, f64num);

xaeDefB(xaeBF64Lt, "f64<", f64Lt, f64num, f64num);

xaeDefB(xaeBF64Gt, "f64>", f64Gt, f64num, f64num);

xaeDefB(xaeBF64Eq, "f64=", f64Eq, f64num, f64num);

/** Validates that a builtin argument is a persistent vector (pvec), raising a nonl error matching AOT. */
export function xaeExpectPvec(v: unknown, name: unknown): unknown {
  if (al_truthy(pvecp(v))) {
    return v;
  } else {
    return xaeRaiseNonl((name + ": expected pvec"));
  }
}

xaeDefB(xaeBPvecEmpty, "pvec-empty", pvecEmpty);

xaeDefB(xaeBPvecp, "pvecp", pvecp, any);

xaeDefB(xaeBPvecLen, "pvec-len", pvecLen, pvec);

xaeDefBRef(xaeBPvecRef, "pvec-ref", pvec, idx, pvecLen, pvecRef);

xaeDefBSet(xaeBPvecSet, "pvec-set", pvec, any, pvecLen, pvecSet);

xaeDefB(xaeBPvecPush, "pvec-push", pvecPush, pvec, any);

/** Private stdlib twin of `pvecp` (reserved by the compiler; lib/result.aln calls it so user overrides cannot hijack it). */
export function xaeBXaPvecOkP(args: unknown, genv: unknown): unknown {
  return xaeBPvecp(args, genv);
}

/** Private stdlib twin of `pvec-len` used by lib/result.aln (same checks and messages as the public builtin). */
export function xaeBXaPvecLen(args: unknown, genv: unknown): unknown {
  return xaeBPvecLen(args, genv);
}

/** Private stdlib twin of `pvec-ref` used by lib/result.aln (same checks and messages as the public builtin). */
export function xaeBXaPvecRef(args: unknown, genv: unknown): unknown {
  return xaeBPvecRef(args, genv);
}

/** Builds a persistent map from flat alternating key/value arguments, raising on odd argument counts. */
export function xaeMapKvLoop(xs: unknown, acc: unknown, plain: boolean): unknown {
  if ((xs === null)) {
    return acc;
  } else if ((tail(xs) === null)) {
    return xaeRaise("map expects even number of key/value arguments");
  } else {
    return xaeMapKvLoop(tail(tail(xs)), xaeMapPutEq(acc, head(xs), head(tail(xs)), plain), plain);
  }
}

/** Builtin handler for variadic (map k1 v1 ...) map construction. */
export function xaeBMap(args: unknown, genv: unknown): unknown {
  return xaeMapKvLoop(args, new Map(), xaeGenvPlainMapsP(genv));
}

/** Builtin handler for polymorphic len across nil, strings, vecs, packed vecs, maps, slices, pvecs, and lists. */
export function xaeBLen(args: unknown, genv: unknown): unknown {
  const x = xaeArity1(args, "len");
  if ((x === null)) {
    return 0n;
  } else if (stringp(x)) {
    return al_len(x);
  } else if (al_truthy(xaeMapp(x))) {
    return xaeMapLenVal(x);
  } else if (vecp(x)) {
    return al_len(xaeVecUnwrap(x));
  } else if (Array.isArray(x)) {
    return al_len(x);
  } else if ((x instanceof Float64Array)) {
    return al_len(x);
  } else if ((x instanceof Float32Array)) {
    return al_len(x);
  } else if ((x instanceof Int32Array)) {
    return al_len(x);
  } else if ((x instanceof Uint8Array)) {
    return al_len(x);
  } else if (al_truthy(slicep(x))) {
    return al_len(x);
  } else if (al_truthy(pvecp(x))) {
    return pvecLen(x);
  } else if (pairp(x)) {
    return al_len(x);
  } else {
    return xaeRaise(("len expects str, vec, map, slice, or list, got " + xaeTypeName(x)));
  }
}

/** Builtin handler for polymorphic at dispatching indexed access across vecs, packed vecs, pvecs, slices, strings, and lists. */
export function xaeBAt(args: unknown, genv: unknown): unknown {
  xaeArity2(args, "at");
  const seq = head(args);
  if (al_truthy(xaeVecp(seq))) {
    return xaeBVecRef(args, genv);
  } else if (Array.isArray(seq)) {
    return xaeBI64VecRef(args, genv);
  } else if ((seq instanceof Float64Array)) {
    return xaeBF64VecRef(args, genv);
  } else if ((seq instanceof Float32Array)) {
    return xaeBF32VecRef(args, genv);
  } else if ((seq instanceof Int32Array)) {
    return xaeBI32VecRef(args, genv);
  } else if ((seq instanceof Uint8Array)) {
    return xaeBU8VecRef(args, genv);
  } else if (al_truthy(pvecp(seq))) {
    return xaeBPvecRef(args, genv);
  } else if (al_truthy(slicep(seq))) {
    return xaeBSliceRef(args, genv);
  } else if (stringp(seq)) {
    return xaeBCharCodeAt(args, genv);
  } else if ((pairp(seq) || (seq === null))) {
    const idx = xaeExpectIdx(head(tail(args)), "at");
    if ((idx < 0n)) {
      return null;
    } else {
      return xaeNthWalk(idx, seq);
    }
  } else {
    return xaeRaise(("at expects str, list, vec, typed vec, or slice, got " + xaeTypeName(seq)));
  }
}

/** Builtin handler for polymorphic put dispatching functional update across maps, vecs, packed vecs, and pvecs. */
export function xaeBPut(args: unknown, genv: unknown): unknown {
  xaeArity3(args, "put");
  const col = head(args);
  if (al_truthy(xaeMapp(col))) {
    return xaeMapPutEq(col, head(tail(args)), nth(2n, args), xaeGenvPlainMapsP(genv));
  } else if (vecp(col)) {
    return xaeBVecSet(args, genv);
  } else if (Array.isArray(col)) {
    return xaeBI64VecSet(args, genv);
  } else if ((col instanceof Float32Array)) {
    return xaeBF32VecSet(args, genv);
  } else if ((col instanceof Int32Array)) {
    return xaeBI32VecSet(args, genv);
  } else if ((col instanceof Uint8Array)) {
    return xaeBU8VecSet(args, genv);
  } else if (al_truthy(pvecp(col))) {
    return xaeBPvecSet(args, genv);
  } else if ((col instanceof Float64Array)) {
    return xaeBF64VecSet(args, genv);
  } else {
    return xaeRaise(("put expects vec, typed vec, f64-vec, or map, got " + xaeTypeName(col)));
  }
}

/** Builtin handler for polymorphic str converting atoms directly and falling back to xae-format-sexp for containers. */
export function xaeBStr(args: unknown, genv: unknown): unknown {
  const x = xaeArity1(args, "str");
  if (stringp(x)) {
    return x;
  } else if ((x === null)) {
    return "nil";
  } else if (al_eq(x, true)) {
    return "t";
  } else if (symbolp(x)) {
    return al_str(x);
  } else if (numberp(x)) {
    return al_str(x);
  } else if (f64p(x)) {
    return al_str(x);
  } else if (al_truthy(slicep(x))) {
    return al_str(x);
  } else {
    return xaeFormatSexp(x);
  }
}

/** Builtin handler for sym interning a symbol from a symbol, string, or byte slice. */
export function xaeBSym(args: unknown, genv: unknown): unknown {
  const x = xaeArity1(args, "sym");
  if (symbolp(x)) {
    return x;
  } else if (stringp(x)) {
    return stringToSymbol(x);
  } else if (al_truthy(slicep(x))) {
    return stringToSymbol(x);
  } else {
    return xaeRaise(("sym expects str, sym, or slice, got " + xaeTypeName(x)));
  }
}

/** Builtin handler for int converting integers, f64s, or lenient decimal strings into integers. */
export function xaeBInt(args: unknown, genv: unknown): unknown {
  const x = xaeArity1(args, "int");
  if (numberp(x)) {
    return x;
  } else if (f64p(x)) {
    return al_int(x);
  } else if (stringp(x)) {
    return al_int(x);
  } else {
    return xaeRaise(("int expects integer, str, or f64, got " + xaeTypeName(x)));
  }
}

/** Builtin handler for byte aliasing 2-arg char-code-at string byte indexing. */
export function xaeBByte(args: unknown, genv: unknown): unknown {
  xaeArity2(args, "byte");
  return xaeBCharCodeAt(args, genv);
}

/** Builtin handler for 3-arg map-get-or / get-or returning the stored value (including nil) when present or default otherwise. */
export function xaeBMapGetOr(args: unknown, genv: unknown): unknown {
  xaeArity3(args, "map-get-or");
  const m = head(args);
  const k = head(tail(args));
  const default_ = nth(2n, args);
  if ((!al_truthy(xaeMapp(m)))) {
    return xaeRaiseNonl("map-get-or: expected map");
  } else {
    return xaeMapGetEq(m, k, default_, xaeGenvPlainMapsP(genv));
  }
}

/** Builtin handler for 3-arg vec-get-or supporting negative indices and returning default when out of bounds. */
export function xaeBVecGetOr(args: unknown, genv: unknown): unknown {
  xaeArity3(args, "vec-get-or");
  const v = head(args);
  const i = head(tail(args));
  const default_ = nth(2n, args);
  if ((!al_truthy(xaeVecp(v)))) {
    return xaeRaiseNonl("vec-get-or: expected vec");
  } else if ((!numberp(i))) {
    return xaeRaiseNonl("vec-get-or: expected integer index");
  } else {
    return al_vec_get_or(xaeVecUnwrap(v), i, default_);
  }
}

/** Builtin handler for 3-arg pvec-get-or supporting negative indices and returning default when out of bounds. */
export function xaeBPvecGetOr(args: unknown, genv: unknown): unknown {
  xaeArity3(args, "pvec-get-or");
  const v = head(args);
  const i = head(tail(args));
  const default_ = nth(2n, args);
  if ((!al_truthy(pvecp(v)))) {
    return xaeRaiseNonl("pvec-get-or: expected pvec");
  } else if ((!numberp(i))) {
    return xaeRaiseNonl("pvec-get-or: expected integer index");
  } else {
    return al_vec_get_or(v, i, default_);
  }
}

/** Builtin handler for 2-arg list-head-or returning car on pairs, default on nil, or raising on non-lists. */
export function xaeBListHeadOr(args: unknown, genv: unknown): unknown {
  xaeArity2(args, "list-head-or");
  const xs = head(args);
  const default_ = head(tail(args));
  if (pairp(xs)) {
    return head(xs);
  } else if ((xs === null)) {
    return default_;
  } else {
    return xaeRaiseNonl("list-head-or: expected list");
  }
}

/** Probes once whether the host compiled runtime supports native nested xa-try (1 yes, -1 no). */
/** @caps !try */
export function xaeProbeNativeNestTry(): unknown {
  const p = xaTry(
    (() => {
      return xaTry(
        (() => {
          return true;
        })
      );
    })
  );
  if ((vecp(p) &&
    al_eq(al_at(p, 0n), sym("ok")) &&
    vecp(al_at(p, 1n)) &&
    al_eq(al_at(al_at(p, 1n), 0n), sym("ok")))) {
    return 1n;
  } else {
    return -1n;
  }
}

/**
 * (xa-try thunk) -> #(ok v) | #(err msg); catches evaluator errors and native
 * runtime errors alike (used for batch differential testing). Nestable both
 * before and after native nestable xa-try lands.
 * Translates native xa-try + catch-return envelopes into #(ok v) or #(err msg) with AOT newline parity and state restoration.
 */
export function xaeTryUnwrap(r: unknown, genv: unknown): unknown {
  const d0 = xaeGenvDepth(genv);
  const c0 = xaeGenvChk(genv);
  const b0 = xaeGenvBarrier(genv);
  const td0 = xaeGenvTryDepth(genv);
  if (al_eq(al_at(r, 0n), sym("ok"))) {
    const res = al_at(r, 1n);
    if ((vecp(res) && (al_len(res) === 3n) && al_eq(al_at(res, 0n), xaeOkSentinel))) {
      return [[sym("ok"), al_at(res, 1n)], xaeGenvWithTryDepth(
        xaeGenvWithBarrier(xaeGenvWithChk(xaeGenvWithDepth(al_at(res, 2n), d0), c0), b0),
        td0
      )];
    } else if ((pairp(res) && al_eq(head(res), xaeErrSentinel))) {
      return [[sym("err"), (vecp(tail(res)) ? al_at(tail(res), 1n) : (tail(res) + "\n"))], genv];
    } else if ((vecp(res) && (al_len(res) === 3n) && al_eq(al_at(res, 0n), xaeRetSentinel))) {
      return [[sym("err"), "return-val outside catch-return\n"], genv];
    } else {
      throw res;
    }
  } else {
    return [r, genv];
  }
}

/** Builtin handler for nestable xa-try catching both evaluator-raised and native runtime errors into #(ok v) or #(err msg). */
/** @caps (!io !fs !net !exec !actors !jit !try) */
export function xaeBXaTry(args: unknown, genv: unknown): unknown {
  const f = xaeArity1(args, "xa-try");
  if (((!al_truthy(functionp(f))) || al_truthy(xaeFuturep(f)))) {
    return xaeRaise("xa-try expects a 0-arg function");
  } else {
    const td = xaeGenvTryDepth(genv);
    const nc0 = xaeGenvNestTry(genv);
    const nc = (((td === 0n) && (nc0 === 0n)) ? xaeProbeNativeNestTry() : nc0);
    const g0 = ((nc === nc0) ? genv : xaeGenvWithNestTry(genv, nc));
    const igenv = xaeGenvWithTryDepth(xaeGenvWithBarrier(g0, null), al_wrap((td + 1n)));
    if (((td > 0n) && (!(nc === 1n)))) {
      return xaeTryUnwrap([
        sym("ok"),
        (() => {
          try {
            const [v, ng] = xaeApplyNt(f, null, igenv);
            return [xaeOkSentinel, v, ng];
          } catch (_rv) {
            return _rv;
          }
        })()
      ], g0);
    } else {
      return xaeTryUnwrap(xaTry(
        (() => {
          try {
            const [v, ng] = xaeApplyNt(f, null, igenv);
            return [xaeOkSentinel, v, ng];
          } catch (_rv) {
            return _rv;
          }
        })
      ), g0);
    }
  }
}

