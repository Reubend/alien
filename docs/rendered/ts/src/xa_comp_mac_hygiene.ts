// [Alien pure view (ts) | 175 fns, 0 structs | 0 effectful]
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

/** Tests whether an ASCII byte is a valid leading character for a module name segment (`A-Z`, `a-z`, `_`). */
export function xaModAlphaP(c: unknown): unknown {
  return (
    (al_bool((c >= 65n)) && al_bool((c <= 90n))) ||
    ((al_bool((c >= 97n)) && al_bool((c <= 122n))) || al_equal(c, 95n))
  );
}

/** Tests whether an ASCII byte is valid after the first character of a module name segment (alphanumeric, `_`, `-`). */
export function xaModRestP(c: unknown): unknown {
  return al_or(xaModAlphaP(c), () => ((al_bool((c >= 48n)) && al_bool((c <= 57n))) || al_equal(c, 45n)));
}

/** Tail-recursive character check over positions `1..n-1` of a single module name or alias segment. */
export function xaModValidSegLoop(s: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else if (al_truthy(xaModRestP(al_at(s, i)))) {
    return xaModValidSegLoop(s, (i + 1n), n);
  } else {
    return null;
  }
}

/** Validates a single module alias segment (1–64 chars, leading alpha/underscore, rest alphanumeric/`_`/`-`). */
export function xaModValidSegP(s: unknown): unknown {
  return (
    stringp(s)
      ? (
        (al_len(s) >= 1n)
          ? (
            (al_len(s) <= 64n)
              ? (al_truthy(xaModAlphaP(al_at(s, 0n))) ? xaModValidSegLoop(s, 1n, al_len(s)) : null)
              : null
          )
          : null
      )
      : null
  );
}

/** Tail-recursive validator for dotted module names ensuring 1–8 non-empty valid segments separated by `.`. */
export function xaModValidNameLoop(s: unknown, i: unknown, n: unknown, dotstart: unknown, segCnt: unknown): unknown {
  if ((i >= n)) {
    return (al_bool((i > dotstart)) && al_bool((segCnt <= 8n)));
  } else {
    const c = al_at(s, i);
    if (al_equal(c, 46n)) {
      if ((al_equal(i, dotstart) || (segCnt >= 8n))) {
        return null;
      } else {
        return xaModValidNameLoop(s, (i + 1n), n, (i + 1n), (segCnt + 1n));
      }
    } else if (al_equal(i, dotstart)) {
      if (al_truthy(xaModAlphaP(c))) {
        return xaModValidNameLoop(s, (i + 1n), n, dotstart, segCnt);
      } else {
        return null;
      }
    } else if (al_truthy(xaModRestP(c))) {
      return xaModValidNameLoop(s, (i + 1n), n, dotstart, segCnt);
    } else {
      return null;
    }
  }
}

/** Validates a module name string (1–64 chars, 1–8 dot-separated identifier segments). */
export function xaModValidNameP(s: unknown): unknown {
  return (
    stringp(s)
      ? (
        (al_len(s) >= 1n)
          ? ((al_len(s) <= 64n) ? xaModValidNameLoop(s, 0n, al_len(s), 0n, 1n) : null)
          : null
      )
      : null
  );
}

/** Tail-recursively locates the last `/` byte index in a symbol name (or `-1` if unqualified). */
export function xaModLastSlash(s: unknown, i: unknown, last: unknown): unknown {
  if ((i >= al_len(s))) {
    return last;
  } else {
    return xaModLastSlash(s, (i + 1n), (al_equal(al_at(s, i), 47n) ? i : last));
  }
}

/** Fast-path scan checking whether top-level forms contain any `module` or `import` declarations. */
export function xaModHasFormsP(forms: unknown): unknown {
  if ((forms === null)) {
    return null;
  } else {
    const f = head(forms);
    if ((pairp(f) && symbolp(head(f)))) {
      const hn = stringDowncase(al_str(head(f)));
      if ((al_equal(hn, "module") || al_equal(hn, "import"))) {
        return true;
      } else {
        return xaModHasFormsP(tail(forms));
      }
    } else {
      return xaModHasFormsP(tail(forms));
    }
  }
}

/** Validates that a declared or exported identifier is a symbol without `/` and returns its lowercased name. */
export function xaModCheckNoSlashSym(sym_2: unknown, what: unknown): unknown {
  if ((symbolp(sym_2) === null)) {
    throw new Error(("Module error: expected identifier for " + what));
  } else {
    const s = al_str(sym_2);
    if ((stringFind(s, "/", 0n) >= 0n)) {
      throw new Error(("Module error: identifier cannot contain '/': " + s));
    } else {
      return stringDowncase(s);
    }
  }
}

/** Lowercase name of a `(trait (Name a) ...)` declaration inside a module, rejecting a hand-written `/`. */
export function xaModTraitDeclName(f: unknown, mname: unknown): unknown {
  const hdr = (pairp(tail(f)) ? nth(1n, f) : null);
  if ((pairp(hdr) && symbolp(head(hdr)))) {
    return xaModCheckNoSlashSym(head(hdr), ("trait in module " + mname));
  } else {
    throw new Error(("Trait error: expected (trait (Name a) (method ((x a) ...) -> R) ...) in module " + mname));
  }
}

/**
 * Recognizes a Wave-T11 default method entry of a trait body, `(def le ((x a) (y a)) -> bool ...)` (also
 * spelled `defun`), whose member name is its second element and not its head. A trait method is always a
 * member of the trait, so the private `def-` and `defun-local` heads are not default method entries and
 * `xa-tr-chk-trait-entry` rejects a trait that uses one.
 */
export function xaModTraitDefEntryP(m: unknown): unknown {
  return (
    pairp(m)
      ? (
        symbolp(head(m))
          ? (
            (!(head(m) === null))
              ? (
                al_truthy(xaTrTraitDefHeadP(stringDowncase(al_str(head(m)))))
                  ? (pairp(tail(m)) && (symbolp(nth(1n, m)) && al_bool((!(nth(1n, m) === null)))))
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
 * Lowercase method names a module trait declares, each a member of the module callable as `m/<method>`; a
 * default method contributes its own name (`le`), never the `def` head that introduces it, so a defaulted
 * method is exported, kept private and imported exactly as a declared one is. The `:super` clause and its
 * operand name no method and are skipped; a malformed method is left for the trait validator to report.
 */
export function xaModTraitMethodNames(ms: unknown, mname: unknown, acc: unknown): unknown {
  if ((pairp(ms) === null)) {
    return reverse(acc);
  } else if (al_truthy(xaTrSuperKwP(head(ms)))) {
    return xaModTraitMethodNames((pairp(tail(ms)) ? tail(tail(ms)) : null), mname, acc);
  } else {
    const m = head(ms);
    const _pv = xaTrChkTraitEntry(m, ("in module " + mname));
    const mh = (al_truthy(xaModTraitDefEntryP(m)) ? nth(1n, m) : (al_truthy(xaTrmpAssocEntryP(m)) ? xaNthSafe(1n, m) : (pairp(m) ? head(m) : null)));
    return xaModTraitMethodNames(tail(ms), mname, (
      (symbolp(mh) && (!(mh === null)))
        ? cons(xaModCheckNoSlashSym(mh, ("trait method in module " + mname)), acc)
        : acc
    ));
  }
}

/**
 * Registers a module trait and its methods in the module definition table, so they are qualified, exported,
 * kept private and imported exactly as the module's functions and types are.
 */
export function xaModAddTraitDefs(names: unknown, defmap: unknown): unknown {
  if ((names === null)) {
    return defmap;
  } else {
    return xaModAddTraitDefs(tail(names), xaAvlPut(head(names), true, defmap));
  }
}

/** Maps each trait a module declares to its method names, so `(export Ord)` exports the trait's methods with it. */
export function xaModTraitExpMap(body: unknown, mname: unknown, acc: unknown): unknown {
  if ((body === null)) {
    return acc;
  } else {
    const f = head(body);
    if ((pairp(f) &&
      symbolp(head(f)) &&
      al_equal(stringDowncase(al_str(head(f))), "trait") &&
      pairp(tail(f)))) {
      return xaModTraitExpMap(tail(body), mname, xaAvlPut(xaModTraitDeclName(f, mname), xaModTraitMethodNames(tail(tail(f)), mname, null), acc));
    } else {
      return xaModTraitExpMap(tail(body), mname, acc);
    }
  }
}

/**
 * Extends an export list with the methods of every exported trait: exporting a trait exports the interface it
 * declares, while an unexported trait and its methods stay private to the module.
 */
export function xaModAddTraitExports(exps: unknown, tmap: unknown, acc: unknown): unknown {
  if ((exps === null)) {
    return reverse(acc);
  } else {
    const e = head(exps);
    const hit = xaAvlGet(e, tmap);
    const nacc = ((hit === null) ? cons(e, acc) : xaRevPrepend(tail(hit), cons(e, acc)));
    return xaModAddTraitExports(tail(exps), tmap, nacc);
  }
}

/**
 * Registers generated `<struct>-<field>` and `<struct>-with-<field>` names in a module's definition table, stopping
 * at an improper tail so the field validator (not a car of a non-pair) reports a malformed field list.
 */
export function xaModAddStructDefs(nstr: unknown, fields: unknown, defmap: unknown): unknown {
  if ((!pairp(fields))) {
    return defmap;
  } else {
    const fnm = stringDowncase(al_str(xaMacFieldName(head(fields))));
    const __th_1 = defmap;
    const __th_2 = xaAvlPut((nstr + ("-" + fnm)), true, __th_1);
    const __th_3 = xaAvlPut((nstr + ("-with-" + fnm)), true, __th_2);
    return xaModAddStructDefs(nstr, tail(fields), __th_3);
  }
}

/**
 * Registers generated `<variant>-<field>` accessor names in a module's definition table, stopping at an improper
 * tail so the post-expansion variant validator reports the malformed spec.
 */
export function xaModAddDataVarDefs(vname: unknown, fspecs: unknown, defmap: unknown): unknown {
  if ((!pairp(fspecs))) {
    return defmap;
  } else {
    const fnm = stringDowncase(al_str(xaMacFieldName(head(fspecs))));
    return xaModAddDataVarDefs(vname, tail(fspecs), xaAvlPut((vname + ("-" + fnm)), true, defmap));
  }
}

/**
 * Registers ADT variant constructors, `<variant>-p` predicates, field accessors, and nullary/ctor tags for a module,
 * rejecting a `/` in a variant or field name (an improper variant list is left to the post-expansion `data` validator).
 */
export function xaModAddDataVars(tname: unknown, vars: unknown, defmap: unknown, adtset: unknown, mname: unknown): unknown {
  if ((!pairp(vars))) {
    return cons(defmap, adtset);
  } else {
    const v = head(vars);
    const vsym = (symbolp(v) ? v : (pairp(v) ? head(v) : null));
    const vn = xaModCheckNoSlashSym(vsym, ("variant of " + tname));
    const fspecs = (symbolp(v) ? null : tail(v));
    const _fchk = xaModChkNoSlashNames(fspecs);
    const d1 = xaAvlPut(vn, true, xaAvlPut((vn + "-p"), true, defmap));
    const d2 = xaModAddDataVarDefs(vn, fspecs, d1);
    const a1 = xaAvlPut(vn, ((fspecs === null) ? sym("nullary") : sym("ctor")), adtset);
    return xaModAddDataVars(tname, tail(vars), d2, a1, mname);
  }
}

/** Collects and validates bare symbol names from an `(export ...)` declaration inside a module. */
export function xaModAddExportsLoop(syms: unknown, mname: unknown, exps: unknown): unknown {
  if ((syms === null)) {
    return exps;
  } else {
    const nm = xaModCheckNoSlashSym(head(syms), ("export in module " + mname));
    return xaModAddExportsLoop(tail(syms), mname, cons(nm, exps));
  }
}

/** Prescans a module body to seed `typmap` with all declared struct, data, and type alias arities so single-field structs resolve forward type references. */
export function xaModPrescanTypes(body: unknown, acc: unknown): unknown {
  if ((body === null)) {
    return acc;
  } else {
    const f = head(body);
    if ((pairp(f) && symbolp(head(f)) && pairp(tail(f)))) {
      const hn = stringDowncase(al_str(head(f)));
      if ((al_equal(hn, "struct") ||
        al_equal(hn, "defstruct") ||
        al_equal(hn, "data") ||
        al_equal(hn, "type"))) {
        const hinfo = xaParseTypeHdr(nth(1n, f), "Type error");
        const tn = nth(0n, hinfo);
        return xaModPrescanTypes(tail(body), xaAvlPut(tn, nth(1n, hinfo), acc));
      } else {
        return xaModPrescanTypes(tail(body), acc);
      }
    } else {
      return xaModPrescanTypes(tail(body), acc);
    }
  }
}

/**
 * Rejects a module-level `type`/`struct`/`data` name that is empty, starts with `!`, or is a builtin type name
 * (`i64`, `str`, `t`, `any`, ...): flattening would rebind it to `<mod>/<name>` in every importer's annotations.
 */
export function xaModChkTypeName(tname: unknown, mname: unknown): unknown {
  if ((al_equal(al_len(tname), 0n) ||
    al_equal(al_at(tname, 0n), 33n) ||
    al_truthy(xaBuiltinTypeNameP(tname)))) {
    throw new Error(("Module error: cannot define builtin type name " + (tname + (" in module " + mname))));
  } else {
    return true;
  }
}

/** Counts elements of a type-parameter list when every element is a symbol, returning -1 otherwise. */
export function xaModSymListLen(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else if ((pairp(xs) && symbolp(head(xs)) && (!(head(xs) === null)) && (!(al_eq(head(xs), true))))) {
    return xaModSymListLen(tail(xs), (acc + 1n));
  } else {
    return -1n;
  }
}

/** Non-throwing parser for a type header (`Name` or `(Name T ...)`) returning `(name . arity)` or nil. */
export function xaModTryTypeHdr(hdr: unknown): unknown {
  if ((symbolp(hdr) && (!(hdr === null)) && (!(al_eq(hdr, true))))) {
    return cons(stringDowncase(al_str(hdr)), 0n);
  } else if ((pairp(hdr) && symbolp(head(hdr)) && (!(head(hdr) === null)) && (!(al_eq(head(hdr), true))))) {
    const n = xaModSymListLen(tail(hdr), 0n);
    if ((n >= 0n)) {
      return cons(stringDowncase(al_str(head(hdr))), n);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Non-throwing prescan of declared struct/data/type arities in a module body for cross-module import hints. */
export function xaModPrescanTypesSafe(body: unknown, acc: unknown): unknown {
  if ((body === null)) {
    return acc;
  } else {
    const f = head(body);
    if ((pairp(f) && symbolp(head(f)) && pairp(tail(f)))) {
      const hn = stringDowncase(al_str(head(f)));
      if ((al_equal(hn, "struct") ||
        al_equal(hn, "defstruct") ||
        al_equal(hn, "data") ||
        al_equal(hn, "type"))) {
        const hi = xaModTryTypeHdr(nth(1n, f));
        if ((hi === null)) {
          return xaModPrescanTypesSafe(tail(body), acc);
        } else {
          return xaModPrescanTypesSafe(tail(body), xaAvlPut(head(hi), tail(hi), acc));
        }
      } else {
        return xaModPrescanTypesSafe(tail(body), acc);
      }
    } else {
      return xaModPrescanTypesSafe(tail(body), acc);
    }
  }
}

/** Collects raw exported symbol names from one `(export ...)` clause without throwing on malformed items. */
export function xaModPrescanExpSyms(syms: unknown, acc: unknown): unknown {
  if ((syms === null)) {
    return acc;
  } else if ((pairp(syms) && symbolp(head(syms)))) {
    return xaModPrescanExpSyms(tail(syms), xaAvlPut(stringDowncase(al_str(head(syms))), true, acc));
  } else if (pairp(syms)) {
    return xaModPrescanExpSyms(tail(syms), acc);
  } else {
    return acc;
  }
}

/** Walks a module body collecting all declared export names into an AVL set. */
export function xaModPrescanModExports(body: unknown, acc: unknown): unknown {
  if ((body === null)) {
    return acc;
  } else {
    const f = head(body);
    if ((pairp(f) && symbolp(head(f)) && al_equal(stringDowncase(al_str(head(f))), "export"))) {
      return xaModPrescanModExports(tail(body), xaModPrescanExpSyms(tail(f), acc));
    } else {
      return xaModPrescanModExports(tail(body), acc);
    }
  }
}

/** Restricts a module's prescanned type arity map to the type names listed in its `(export ...)` clauses. */
export function xaModFilterExpTypes(ks: unknown, typmap: unknown, expset: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    if ((!(xaSbHasP(k, expset) === null))) {
      return xaModFilterExpTypes(tail(ks), typmap, expset, xaAvlPut(k, tail(xaAvlGet(k, typmap)), acc));
    } else {
      return xaModFilterExpTypes(tail(ks), typmap, expset, acc);
    }
  }
}

/** Pre-indexes every module's exported type names/arities so sibling `(import ...)` forms disambiguate 1-field structs. */
export function xaModPrescanModExptyps(forms: unknown, acc: unknown): unknown {
  if ((forms === null)) {
    return acc;
  } else {
    const f = head(forms);
    if ((pairp(f) &&
      symbolp(head(f)) &&
      al_equal(stringDowncase(al_str(head(f))), "module") &&
      pairp(tail(f)) &&
      symbolp(nth(1n, f)) &&
      al_truthy(xaProperListP(f)))) {
      const mname = stringDowncase(al_str(nth(1n, f)));
      if ((al_truthy(xaModValidNameP(mname)) && (xaAvlGet(mname, acc) === null))) {
        const body = tail(tail(f));
        const typs = xaModPrescanTypesSafe(body, null);
        const exps = xaModPrescanModExports(body, null);
        const exptyps = xaModFilterExpTypes(xaAvlKeysStk([typs], null), typs, exps, null);
        return xaModPrescanModExptyps(tail(forms), xaAvlPut(mname, exptyps, acc));
      } else {
        return xaModPrescanModExptyps(tail(forms), acc);
      }
    } else {
      return xaModPrescanModExptyps(tail(forms), acc);
    }
  }
}

/** Non-throwing option scan for `(import mod ...)` returning `(has-as has-only onlyset)` for field-type hints. */
export function xaModScanImpOpts(opts: unknown, hasas: unknown, hasonly: unknown, onlyset: unknown): unknown {
  if ((pairp(opts) === null)) {
    return [hasas, hasonly, onlyset];
  } else {
    const kw = head(opts);
    if ((!symbolp(kw))) {
      return [true, null, null];
    } else {
      const ks = stringDowncase(al_str(kw));
      if (al_equal(ks, ":as")) {
        if (pairp(tail(opts))) {
          return xaModScanImpOpts(tail(tail(opts)), true, hasonly, onlyset);
        } else {
          return [true, null, null];
        }
      } else if (al_equal(ks, ":only")) {
        if ((pairp(tail(opts)) && al_truthy(xaProperListP(nth(1n, opts))))) {
          return xaModScanImpOpts(tail(tail(opts)), hasas, true, xaModPrescanExpSyms(nth(1n, opts), onlyset));
        } else {
          return [true, null, null];
        }
      } else {
        return [true, null, null];
      }
    }
  }
}

/** Copies exported type declarations from an unqualified imported module (optionally filtered by `:only`) into `stbl`. */
export function xaModPutImpTdecls(ks: unknown, typmap: unknown, hasonly: unknown, onlyset: unknown, stbl: unknown): unknown {
  if ((ks === null)) {
    return stbl;
  } else {
    const k = head(ks);
    if ((al_truthy(hasonly) && (xaSbHasP(k, onlyset) === null))) {
      return xaModPutImpTdecls(tail(ks), typmap, hasonly, onlyset, stbl);
    } else {
      const ar = tail(xaAvlGet(k, typmap));
      return xaModPutImpTdecls(tail(ks), typmap, hasonly, onlyset, xaAvlPut(("__typ_decl:" + k), [true, ar, null], stbl));
    }
  }
}

/** Updates a module body's field-type declaration table when an unqualified `(import mod ...)` brings types in scope. */
export function xaModScanImpDecls(impform: unknown, modExptyps: unknown, decls: unknown): unknown {
  if ((al_truthy(xaProperListP(impform)) && pairp(tail(impform)) && symbolp(nth(1n, impform)))) {
    const tname = stringDowncase(al_str(nth(1n, impform)));
    const mhit = xaAvlGet(tname, modExptyps);
    if ((mhit === null)) {
      return decls;
    } else {
      const opts = xaModScanImpOpts(tail(tail(impform)), null, null, null);
      const hasas = nth(0n, opts);
      const hasonly = nth(1n, opts);
      const onlyset = nth(2n, opts);
      const exptyps = tail(mhit);
      if (al_truthy(hasas)) {
        return decls;
      } else {
        return xaModPutImpTdecls(xaAvlKeysStk([exptyps], null), exptyps, hasonly, onlyset, decls);
      }
    }
  } else {
    return decls;
  }
}

/**
 * Scans a `module` body to collect exports, local defs, type arities, and ADT constructors while forbidding
 * nested modules and a `/` in a definition, type, trait, variant or field name.
 */
export function xaModScanBody(body: unknown, mname: unknown, exps: unknown, defmap: unknown, typmap: unknown, adtset: unknown, fieldDecls: unknown, modExptyps: unknown): unknown {
  if ((body === null)) {
    return [reverse(exps), defmap, typmap, adtset];
  } else {
    const f = head(body);
    if ((pairp(f) && symbolp(head(f)))) {
      const hn = stringDowncase(al_str(head(f)));
      if (al_equal(hn, "module")) {
        throw new Error("Module error: nested modules are not allowed");
      } else if (al_equal(hn, "import")) {
        return xaModScanBody(tail(body), mname, exps, defmap, typmap, adtset, xaModScanImpDecls(f, modExptyps, fieldDecls), modExptyps);
      } else if (al_equal(hn, "export")) {
        if ((xaProperListP(f) === null)) {
          throw new Error(("Module error: invalid export form in module " + mname));
        } else {
          return xaModScanBody(tail(body), mname, xaModAddExportsLoop(tail(f), mname, exps), defmap, typmap, adtset, fieldDecls, modExptyps);
        }
      } else if ((al_equal(hn, "def") ||
        al_equal(hn, "def-") ||
        al_equal(hn, "defun") ||
        al_equal(hn, "defun-local"))) {
        const hdr = nth(1n, f);
        const nm = (
          pairp(hdr)
            ? (() => {
              const hi = xaParseFnHdr(hdr, "Function error");
              return xaModCheckNoSlashSym(head(hdr), (hn + " in module " + mname));
            })()
            : xaModCheckNoSlashSym(hdr, (hn + " in module " + mname))
        );
        return xaModScanBody(tail(body), mname, exps, xaAvlPut(nm, true, defmap), typmap, adtset, fieldDecls, modExptyps);
      } else if (al_equal(hn, "defmacro")) {
        const nm = xaModCheckNoSlashSym(nth(1n, f), (hn + " in module " + mname));
        return xaModScanBody(tail(body), mname, exps, xaAvlPut(nm, true, defmap), typmap, adtset, fieldDecls, modExptyps);
      } else if ((al_equal(hn, "struct") || al_equal(hn, "defstruct"))) {
        if ((pairp(tail(f)) === null)) {
          throw new Error(("Module error: invalid struct in module " + mname));
        } else {
          const hinfo = xaParseTypeHdr(nth(1n, f), "Struct error");
          const sname = nth(0n, hinfo);
          const _chk = (
            (stringFind(sname, "/", 0n) >= 0n)
              ? (() => { throw new Error(("Module error: struct name cannot contain '/': " + sname)); })()
              : true
          );
          const _bchk = xaModChkTypeName(sname, mname);
          const _pchk = (
            al_truthy(xaProperListP(f))
              ? true
              : (() => { throw new Error("Struct error: malformed struct form"); })()
          );
          const mp = xaSplitModPrefix(sname);
          const tpset = xaStrListToAvl(nth(2n, hinfo), null);
          const stbl = xaModPutTdecls(xaAvlKeysStk([typmap], null), typmap, fieldDecls);
          const fields = xaMacStructFieldsInWith(f, stbl, tpset);
          const _fchk = xaModChkNoSlashNames(fields);
          const d0 = xaAvlPut(sname, true, xaAvlPut(("make-" + sname), true, xaAvlPut((sname + "-p"), true, defmap)));
          const d1 = xaModAddStructDefs(sname, fields, d0);
          return xaModScanBody(tail(body), mname, exps, d1, xaAvlPut(sname, nth(1n, hinfo), typmap), adtset, fieldDecls, modExptyps);
        }
      } else if (al_equal(hn, "data")) {
        if ((pairp(tail(f)) === null)) {
          throw new Error(("Module error: invalid data type in module " + mname));
        } else {
          const hinfo = xaParseTypeHdr(nth(1n, f), "Data error");
          const tname = nth(0n, hinfo);
          const _chk = (
            (stringFind(tname, "/", 0n) >= 0n)
              ? (() => { throw new Error(("Module error: data name cannot contain '/': " + tname)); })()
              : true
          );
          const _bchk = xaModChkTypeName(tname, mname);
          const d0 = xaAvlPut(tname, true, xaAvlPut((tname + "-p"), true, defmap));
          const res = xaModAddDataVars(tname, tail(tail(f)), d0, adtset, mname);
          return xaModScanBody(tail(body), mname, exps, head(res), xaAvlPut(tname, nth(1n, hinfo), typmap), tail(res), fieldDecls, modExptyps);
        }
      } else if (al_equal(hn, "type")) {
        if (((xaProperListP(f) === null) || (!(al_equal(xaListLen(f), 3n))))) {
          throw new Error("Type error: expected (type Name Target)");
        } else {
          const hinfo = xaParseTypeHdr(nth(1n, f), "Type error");
          const tname = nth(0n, hinfo);
          const _chk = (
            (stringFind(tname, "/", 0n) >= 0n)
              ? (() => { throw new Error(("Module error: type alias name cannot contain '/': " + tname)); })()
              : true
          );
          const _bchk = xaModChkTypeName(tname, mname);
          return xaModScanBody(tail(body), mname, exps, xaAvlPut(tname, true, defmap), xaAvlPut(tname, nth(1n, hinfo), typmap), adtset, fieldDecls, modExptyps);
        }
      } else if (al_equal(hn, "trait")) {
        return xaModScanBody(tail(body), mname, exps, xaModAddTraitDefs(cons(xaModTraitDeclName(f, mname), xaModTraitMethodNames(tail(tail(f)), mname, null)), defmap), xaTratModAssocTypes(f, typmap), adtset, fieldDecls, modExptyps);
      } else {
        return xaModScanBody(tail(body), mname, exps, defmap, typmap, adtset, fieldDecls, modExptyps);
      }
    } else {
      return xaModScanBody(tail(body), mname, exps, defmap, typmap, adtset, fieldDecls, modExptyps);
    }
  }
}

/** Verifies every symbol listed in `(export ...)` is actually defined in the module and builds its export AVL set. */
export function xaModVerifyExports(exps: unknown, defmap: unknown, mname: unknown, acc: unknown): unknown {
  if ((exps === null)) {
    return acc;
  } else {
    const e = head(exps);
    if ((xaSbHasP(e, defmap) === null)) {
      throw new Error(("Module error: exported symbol " + (e + (" is not defined in module " + mname))));
    } else {
      return xaModVerifyExports(tail(exps), defmap, mname, xaAvlPut(e, true, acc));
    }
  }
}

/** Collects the set of `defmacro` names defined inside a module body for import-clash and hygiene checks. */
export function xaModMacroNames(body: unknown, acc: unknown): unknown {
  if ((body === null)) {
    return acc;
  } else {
    const f = head(body);
    if ((pairp(f) &&
      symbolp(head(f)) &&
      al_equal(stringDowncase(al_str(head(f))), "defmacro") &&
      pairp(tail(f)) &&
      symbolp(nth(1n, f)))) {
      return xaModMacroNames(tail(body), xaAvlPut(stringDowncase(al_str(nth(1n, f))), true, acc));
    } else {
      return xaModMacroNames(tail(body), acc);
    }
  }
}

/** Pass 1 of module expansion: registers all module interfaces (exports/defs/types/ADTs/macros) and top-level symbols. */
export function xaModCollectLoop(forms: unknown, modmap: unknown, topdefs: unknown, toptypes: unknown, topadt: unknown, globalDecls: unknown, modExptyps: unknown): unknown {
  if ((forms === null)) {
    return [modmap, topdefs, toptypes, topadt];
  } else {
    const f = head(forms);
    if ((pairp(f) && symbolp(head(f)))) {
      const hn = stringDowncase(al_str(head(f)));
      if (al_equal(hn, "module")) {
        if (((xaProperListP(f) === null) || (pairp(tail(f)) === null) || (symbolp(nth(1n, f)) === null))) {
          throw new Error("Module error: expected (module name ...)");
        } else {
          const mname = stringDowncase(al_str(nth(1n, f)));
          if ((xaModValidNameP(mname) === null)) {
            throw new Error(("Module error: invalid module name " + al_str(nth(1n, f))));
          } else if ((!(xaSbHasP(mname, modmap) === null))) {
            throw new Error(("Module error: duplicate module " + mname));
          } else {
            const pretyps = xaModPrescanTypes(tail(tail(f)), null);
            const sc = xaModScanBody(tail(tail(f)), mname, null, null, pretyps, null, globalDecls, modExptyps);
            const exps = xaModAddTraitExports(nth(0n, sc), xaModTraitExpMap(tail(tail(f)), mname, null), null);
            const defmap = nth(1n, sc);
            const typmap = nth(2n, sc);
            const adtset = nth(3n, sc);
            const expmap = xaModVerifyExports(exps, defmap, mname, null);
            const mrec = [expmap, defmap, typmap, adtset, xaModMacroNames(tail(tail(f)), null)];
            return xaModCollectLoop(tail(forms), xaAvlPut(mname, mrec, modmap), topdefs, toptypes, topadt, globalDecls, modExptyps);
          }
        }
      } else if ((al_equal(hn, "def") ||
        al_equal(hn, "def-") ||
        al_equal(hn, "defun") ||
        al_equal(hn, "defun-local"))) {
        const hdr = nth(1n, f);
        const nm = (
          pairp(hdr)
            ? (() => {
              const hi = xaParseFnHdr(hdr, "Function error");
              return xaModCheckNoSlashSym(head(hdr), hn);
            })()
            : xaModCheckNoSlashSym(hdr, hn)
        );
        return xaModCollectLoop(tail(forms), modmap, xaAvlPut(nm, true, topdefs), toptypes, topadt, globalDecls, modExptyps);
      } else if (al_equal(hn, "defmacro")) {
        const nm = xaModCheckNoSlashSym(nth(1n, f), hn);
        return xaModCollectLoop(tail(forms), modmap, xaAvlPut(nm, true, topdefs), toptypes, topadt, globalDecls, modExptyps);
      } else if ((al_equal(hn, "struct") || al_equal(hn, "defstruct"))) {
        const hinfo = xaParseTypeHdr(nth(1n, f), "Struct error");
        const sname = nth(0n, hinfo);
        const _chk = (
          (stringFind(sname, "/", 0n) >= 0n)
            ? (() => { throw new Error(("Module error: identifier cannot contain '/': " + sname)); })()
            : true
        );
        return xaModCollectLoop(tail(forms), modmap, topdefs, xaAvlPut(sname, nth(1n, hinfo), toptypes), topadt, globalDecls, modExptyps);
      } else if (al_equal(hn, "data")) {
        const hinfo = xaParseTypeHdr(nth(1n, f), "Data error");
        const tname = nth(0n, hinfo);
        const _chk = (
          (stringFind(tname, "/", 0n) >= 0n)
            ? (() => { throw new Error(("Module error: identifier cannot contain '/': " + tname)); })()
            : true
        );
        const res = xaModAddDataVars(tname, tail(tail(f)), topdefs, topadt, "");
        return xaModCollectLoop(tail(forms), modmap, head(res), xaAvlPut(tname, nth(1n, hinfo), toptypes), tail(res), globalDecls, modExptyps);
      } else if (al_equal(hn, "type")) {
        if (((xaProperListP(f) === null) || (!(al_equal(xaListLen(f), 3n))))) {
          throw new Error("Type error: expected (type Name Target)");
        } else {
          const hinfo = xaParseTypeHdr(nth(1n, f), "Type error");
          const tname = nth(0n, hinfo);
          const _chk = (
            (stringFind(tname, "/", 0n) >= 0n)
              ? (() => { throw new Error(("Module error: identifier cannot contain '/': " + tname)); })()
              : true
          );
          return xaModCollectLoop(tail(forms), modmap, topdefs, xaAvlPut(tname, nth(1n, hinfo), toptypes), topadt, globalDecls, modExptyps);
        }
      } else {
        return xaModCollectLoop(tail(forms), modmap, topdefs, toptypes, topadt, globalDecls, modExptyps);
      }
    } else {
      return xaModCollectLoop(tail(forms), modmap, topdefs, toptypes, topadt, globalDecls, modExptyps);
    }
  }
}

/** Validates an `:only (...)` import list against the target module's export table. */
export function xaModParseOnlyList(syms: unknown, tname: unknown, expmap: unknown, onlyset: unknown): unknown {
  if ((syms === null)) {
    return onlyset;
  } else {
    const s = xaModCheckNoSlashSym(head(syms), (":only import of " + tname));
    if ((xaSbHasP(s, expmap) === null)) {
      throw new Error(("Module error: symbol " + (s + (" is not exported by module " + tname))));
    } else {
      return xaModParseOnlyList(tail(syms), tname, expmap, xaAvlPut(s, true, onlyset));
    }
  }
}

/**
 * Parses `:as <alias>` and `:only (...)` clauses on an `(import ...)` declaration, rejecting duplicates or
 * unknown options.
 */
export function xaModParseImpOpts(opts: unknown, tname: unknown, expmap: unknown, alias: unknown, onlyset: unknown, hasonly: unknown): unknown {
  if ((opts === null)) {
    return [alias, onlyset, hasonly];
  } else {
    const kw = head(opts);
    if ((symbolp(kw) === null)) {
      throw new Error(("Module error: invalid import option in import of " + tname));
    } else {
      const ks = stringDowncase(al_str(kw));
      if (al_equal(ks, ":as")) {
        if ((!(alias === null))) {
          throw new Error(("Module error: duplicate :as option in import of " + tname));
        } else if (((pairp(tail(opts)) === null) || (symbolp(nth(1n, opts)) === null))) {
          throw new Error(("Module error: invalid :as option in import of " + tname));
        } else {
          const al = stringDowncase(al_str(nth(1n, opts)));
          if ((xaModValidSegP(al) === null)) {
            throw new Error(("Module error: invalid import alias " + al_str(nth(1n, opts))));
          } else {
            return xaModParseImpOpts(tail(tail(opts)), tname, expmap, al, onlyset, hasonly);
          }
        }
      } else if (al_equal(ks, ":only")) {
        if ((al_truthy(hasonly) || (pairp(tail(opts)) === null) || (xaProperListP(nth(1n, opts)) === null))) {
          throw new Error(("Module error: invalid :only option in import of " + tname));
        } else {
          const os = xaModParseOnlyList(nth(1n, opts), tname, expmap, null);
          return xaModParseImpOpts(tail(tail(opts)), tname, expmap, alias, os, true);
        }
      } else {
        throw new Error(("Module error: unknown import option " + ks));
      }
    }
  }
}

/**
 * Binds unqualified imported names, rejecting conflicts with module-local or top-level definitions (deferred in
 * isolated Phase-1 XIF discovery where an unknown sibling type may still be provisional), imported macros, or
 * other imports.
 */
export function xaModBindUnqualKeys(keys: unknown, tname: unknown, curmod: unknown, localdefs: unknown, unqual: unknown, macset: unknown, partial: unknown): unknown {
  if ((keys === null)) {
    return unqual;
  } else {
    const k = head(keys);
    if (((partial === null) && (!(curmod === null)) && (!(xaSbHasP(k, localdefs) === null)))) {
      throw new Error(("Module error: ambiguous import of " + (k + (" conflicts with local definition in " + curmod))));
    } else {
      const _mclash = (((!(partial === null)) || (!(curmod === null)) || (xaSbHasP(k, localdefs) === null)) ? true : ((!(xaSbHasP(k, macset) === null)) ? (() => { throw new Error(("Module error: local definition of " + (k + (" conflicts with imported macro " + (tname + ("/" + k)))))); })() : (() => { throw new Error(("Module error: top-level definition of " + (k + (" conflicts with imported " + (tname + ("/" + k)))))); })()));
      const prev = xaAvlGet(k, unqual);
      const nq = (tname + ("/" + k));
      if (((!(prev === null)) && (!(al_equal(tail(tail(prev)), nq))))) {
        throw new Error(("Module error: ambiguous unqualified import of " + (k + (" from " + (head(tail(prev)) + (" and " + tname))))));
      } else {
        return xaModBindUnqualKeys(tail(keys), tname, curmod, localdefs, xaAvlPut(k, cons(tname, nq), unqual), macset, partial);
      }
    }
  }
}

/** Copies all keys from an AVL set `ks` into `dst` (used to union repeated `:as` `:only` import sets). */
export function xaModAvlUnion(ks: unknown, dst: unknown): unknown {
  if ((ks === null)) {
    return dst;
  } else {
    return xaModAvlUnion(tail(ks), xaAvlPut(head(ks), true, dst));
  }
}

/** Parses `:as <alias>` and `:only (...)` options on a deferred Phase-1 sibling `(import ...)` without validating export membership yet. */
export function xaModParseDeferredImpOpts(opts: unknown, tname: unknown, alias: unknown, hasonly: unknown): unknown {
  if ((opts === null)) {
    return alias;
  } else {
    const kw = head(opts);
    if ((symbolp(kw) === null)) {
      throw new Error(("Module error: invalid import option in import of " + tname));
    } else {
      const ks = stringDowncase(al_str(kw));
      if (al_equal(ks, ":as")) {
        if ((!(alias === null))) {
          throw new Error(("Module error: duplicate :as option in import of " + tname));
        } else if (((pairp(tail(opts)) === null) || (symbolp(nth(1n, opts)) === null))) {
          throw new Error(("Module error: invalid :as option in import of " + tname));
        } else {
          const al = stringDowncase(al_str(nth(1n, opts)));
          if ((xaModValidSegP(al) === null)) {
            throw new Error(("Module error: invalid import alias " + al_str(nth(1n, opts))));
          } else {
            return xaModParseDeferredImpOpts(tail(tail(opts)), tname, al, hasonly);
          }
        }
      } else if (al_equal(ks, ":only")) {
        if ((al_truthy(hasonly) || (pairp(tail(opts)) === null) || (xaProperListP(nth(1n, opts)) === null))) {
          throw new Error(("Module error: invalid :only option in import of " + tname));
        } else {
          return xaModParseDeferredImpOpts(tail(tail(opts)), tname, alias, true);
        }
      } else {
        throw new Error(("Module error: unknown import option " + ks));
      }
    }
  }
}

/**
 * Processes one `(import mod [:as alias] [:only ...])` form, validating module existence and updating
 * alias/unqualified maps.
 */
export function xaModProcessImport(impform: unknown, curmod: unknown, localdefs: unknown, unqual: unknown, aliases: unknown, modmap: unknown, partial: unknown): unknown {
  if (((xaProperListP(impform) === null) ||
    (pairp(tail(impform)) === null) ||
    (symbolp(nth(1n, impform)) === null))) {
    throw new Error("Module error: invalid import declaration");
  } else {
    const tname = stringDowncase(al_str(nth(1n, impform)));
    if ((xaModValidNameP(tname) === null)) {
      throw new Error(("Module error: invalid module name " + al_str(nth(1n, impform))));
    } else if (((!(curmod === null)) && al_equal(tname, curmod))) {
      throw new Error(("Module error: module cannot import itself: " + curmod));
    } else {
      const mhit = xaAvlGet(tname, modmap);
      if ((mhit === null)) {
        if ((partial === null)) {
          throw new Error(("Module error: unknown module " + tname));
        } else {
          const alias = xaModParseDeferredImpOpts(tail(tail(impform)), tname, null, null);
          const apfx = ((alias === null) ? tname : alias);
          const aprev = xaAvlGet(apfx, aliases);
          if (((!(aprev === null)) && (!(al_equal(head(tail(aprev)), tname))))) {
            throw new Error(("Module error: duplicate import alias " + apfx));
          } else {
            return cons(unqual, xaAvlPut(apfx, [tname, null, null, true], aliases));
          }
        }
      } else {
        const mrec = tail(mhit);
        const expmap = nth(0n, mrec);
        const opts = xaModParseImpOpts(tail(tail(impform)), tname, expmap, null, null, null);
        const alias = nth(0n, opts);
        const onlyset = nth(1n, opts);
        const hasonly = nth(2n, opts);
        const allowed = (al_truthy(hasonly) ? onlyset : expmap);
        const qallowed = ((alias === null) ? expmap : allowed);
        const apfx = ((alias === null) ? tname : alias);
        const aprev = xaAvlGet(apfx, aliases);
        if (((!(aprev === null)) && (!(al_equal(head(tail(aprev)), tname))))) {
          throw new Error(("Module error: duplicate import alias " + apfx));
        } else {
          const mqallowed = (
            (aprev === null)
              ? qallowed
              : xaModAvlUnion(xaAvlKeysStk([nth(1n, tail(aprev))], null), qallowed)
          );
          const naliases = xaAvlPut(apfx, [tname, mqallowed, expmap], aliases);
          if ((alias === null)) {
            const keys = xaAvlKeysStk([allowed], null);
            const nunqual = xaModBindUnqualKeys(keys, tname, curmod, localdefs, unqual, nth(4n, mrec), partial);
            return cons(nunqual, naliases);
          } else {
            return cons(unqual, naliases);
          }
        }
      }
    }
  }
}

/** Tests whether a module exports a declared `struct` or `data` type of the given name. */
export function xaModIsExportedTypeP(tmod: unknown, nm: unknown, modmap: unknown): unknown {
  const mhit = xaAvlGet(tmod, modmap);
  if ((mhit === null)) {
    return null;
  } else {
    const mrec = tail(mhit);
    return (
      al_bool((!(xaSbHasP(nm, nth(0n, mrec)) === null))) &&
      al_bool((!(xaSbHasP(nm, nth(2n, mrec)) === null)))
    );
  }
}

/** Looks up the generic type-parameter arity of an exported type in another module, or nil if not exported. */
export function xaModExportedTypeArity(tmod: unknown, nm: unknown, modmap: unknown): unknown {
  const mhit = xaAvlGet(tmod, modmap);
  if ((mhit === null)) {
    return null;
  } else {
    const mrec = tail(mhit);
    if ((xaSbHasP(nm, nth(0n, mrec)) === null)) {
      return null;
    } else {
      const thit = xaAvlGet(nm, nth(2n, mrec));
      if ((thit === null)) {
        return null;
      } else {
        return tail(thit);
      }
    }
  }
}

/** Tests whether a name is recorded as a nullary ADT variant constructor in an `adtset` table. */
export function xaModIsNullaryAdtP(nm: unknown, adtset: unknown): unknown {
  const hit = xaAvlGet(nm, adtset);
  return (al_bool((!(hit === null))) && al_eq(tail(hit), sym("nullary")));
}

/**
 * Checks whether an unqualified name resolves to a local or imported nullary ADT variant (rather than a
 * pattern variable).
 */
export function xaModIsAdtCtorP(nm: unknown, unqual: unknown, env: unknown): unknown {
  const curmod = nth(0n, env);
  const adtset = nth(3n, env);
  const modmap = nth(6n, env);
  if (((!(curmod === null)) && al_truthy(xaModIsNullaryAdtP(nm, adtset)))) {
    return true;
  } else {
    const uhit = xaAvlGet(nm, unqual);
    if ((uhit === null)) {
      return null;
    } else {
      const tmod = head(tail(uhit));
      const mhit = xaAvlGet(tmod, modmap);
      if ((mhit === null)) {
        return null;
      } else {
        const mrec = tail(mhit);
        return ((!(xaSbHasP(nm, nth(0n, mrec)) === null)) ? xaModIsNullaryAdtP(nm, nth(3n, mrec)) : null);
      }
    }
  }
}

/** Resolves and qualifies a symbol reference (value or type) against lexical scope, aliases, local defs, and imports. */
export function xaModRwSym(s: unknown, lex: unknown, istype: unknown, env: unknown): unknown {
  if ((symbolp(s) === null)) {
    return s;
  } else {
    const nm = stringDowncase(al_str(s));
    if ((al_equal(nm, "/") || al_equal(nm, "fx/") || al_equal(nm, "f64/"))) {
      return s;
    } else if (((istype === null) && (!(xaSbHasP(nm, lex) === null)))) {
      return s;
    } else if ((al_truthy(istype) && (!(xaSbHasP(nm, lex) === null)))) {
      return s;
    } else {
      const curmod = nth(0n, env);
      const defmap = nth(1n, env);
      const typmap = nth(2n, env);
      const unqual = nth(4n, env);
      const aliases = nth(5n, env);
      const modmap = nth(6n, env);
      const sl = xaModLastSlash(nm, 0n, -1n);
      if ((sl >= 0n)) {
        const pfx = al_sub(nm, 0n, sl);
        const mem = al_sub(nm, (sl + 1n), al_len(nm));
        if ((al_equal(al_len(pfx), 0n) || al_equal(al_len(mem), 0n))) {
          throw new Error(("Module error: invalid qualified symbol " + nm));
        } else {
          const ahit = xaAvlGet(pfx, aliases);
          if ((ahit === null)) {
            const mhit = xaAvlGet(pfx, modmap);
            if ((mhit === null)) {
              throw new Error(("Module error: undefined alias " + (pfx + (" in " + nm))));
            } else if ((xaSbHasP(mem, nth(0n, tail(mhit))) === null)) {
              throw new Error(("Module error: symbol " + (mem + (" is not exported by module " + pfx))));
            } else {
              throw new Error(("Module error: module " + (pfx + (" is not imported for " + nm))));
            }
          } else {
            const rec = tail(ahit);
            const tm = nth(0n, rec);
            if ((pairp(tail(tail(tail(rec)))) && al_truthy(nth(3n, rec)))) {
              return stringToSymbol((tm + ("/" + mem)));
            } else if ((xaSbHasP(mem, nth(2n, rec)) === null)) {
              throw new Error(("Module error: symbol " + (mem + (" is not exported by module " + tm))));
            } else if ((xaSbHasP(mem, nth(1n, rec)) === null)) {
              throw new Error(("Module error: symbol " + (mem + (" is not imported from module " + tm))));
            } else {
              return stringToSymbol((tm + ("/" + mem)));
            }
          }
        }
      } else if (al_truthy(istype)) {
        if (((!(curmod === null)) && (!(xaSbHasP(nm, typmap) === null)))) {
          return stringToSymbol((curmod + ("/" + nm)));
        } else {
          const uhit = xaAvlGet(nm, unqual);
          if (((!(uhit === null)) && al_truthy(xaModIsExportedTypeP(head(tail(uhit)), nm, modmap)))) {
            return stringToSymbol(tail(tail(uhit)));
          } else {
            return s;
          }
        }
      } else if (((!(curmod === null)) && (!(xaSbHasP(nm, defmap) === null)))) {
        return stringToSymbol((curmod + ("/" + nm)));
      } else {
        const uhit = xaAvlGet(nm, unqual);
        if ((!(uhit === null))) {
          return stringToSymbol(tail(tail(uhit)));
        } else {
          return s;
        }
      }
    }
  }
}

/** Explicit-stack helper qualifying all sub-expressions inside a compound type annotation during module rewriting. */
export function xaModRwTypeList(xs: unknown, tpset: unknown, env: unknown, kstk: unknown): unknown {
  if ((xs === null)) {
    return xaModRwTypeCont(null, tpset, env, kstk);
  } else {
    return xaModRwTypeEval(head(xs), tpset, env, cons([0n, null, tail(xs)], kstk));
  }
}

/**
 * Qualifies user-defined type names inside a type expression while preserving `!T` unique annotations and
 * type parameters.
 */
export function xaModRwTypeEval(texpr: unknown, tpset: unknown, env: unknown, kstk: unknown): unknown {
  if (symbolp(texpr)) {
    const s = al_str(texpr);
    if (((al_len(s) > 1n) && (al_equal(al_at(s, 0n), 33n) || al_equal(al_at(s, 0n), 38n)))) {
      return xaModRwTypeCont(xaNtModRwPrefixed(texpr, tpset, env), tpset, env, kstk);
    } else {
      return xaModRwTypeCont(xaModRwSym(texpr, tpset, true, env), tpset, env, kstk);
    }
  } else if ((pairp(texpr) &&
    symbolp(head(texpr)) &&
    al_equal(stringDowncase(al_str(head(texpr))), "dyn") &&
    pairp(tail(texpr)) &&
    (tail(tail(texpr)) === null))) {
    return xaModRwTypeCont([head(texpr), xaModRwDynSpec(nth(1n, texpr), tpset, env)], tpset, env, kstk);
  } else if ((pairp(texpr) && al_truthy(xaProperListP(texpr)))) {
    return xaModRwTypeList(texpr, tpset, env, kstk);
  } else {
    return xaModRwTypeCont(texpr, tpset, env, kstk);
  }
}

/**
 * Qualifies a `dyn` spec (Wave-T18): the trait name resolves like an impl header's trait, and the argument
 * types (effect arguments stay as written) through the type scope.
 */
export function xaModRwDynSpec(spec: unknown, tpset: unknown, env: unknown): unknown {
  if (symbolp(spec)) {
    return xaModRwSym(spec, null, null, env);
  } else if ((pairp(spec) && al_truthy(xaProperListP(spec)) && symbolp(head(spec)))) {
    return cons(xaModRwSym(head(spec), null, null, env), xaModRwTypeAll(tail(spec), tpset, env, null));
  } else {
    return spec;
  }
}

/** Continuation step of `xa-mod-rw-type-eval` rebuilding rewritten compound type lists. */
export function xaModRwTypeCont(val: unknown, tpset: unknown, env: unknown, kstk: unknown): unknown {
  if ((kstk === null)) {
    return val;
  } else {
    const fr = head(kstk);
    const rem = tail(kstk);
    const ndone = cons(val, nth(1n, fr));
    const todo = nth(2n, fr);
    if ((todo === null)) {
      return xaModRwTypeCont(reverse(ndone), tpset, env, rem);
    } else {
      return xaModRwTypeEval(head(todo), tpset, env, cons([0n, ndone, tail(todo)], rem));
    }
  }
}

/**
 * Entry point qualifying module-scoped type references in a surface type annotation written outside any lexical
 * scope (a top-level `type`, an `impl` header); a refinement spec's predicates see only its binder.
 */
export function xaModRwType(texpr: unknown, tpset: unknown, env: unknown): unknown {
  return xaModRwTypeLex(texpr, tpset, env, null);
}

/**
 * `xa-mod-rw-type` for an annotation written inside lexical scope `lex`: a refinement spec's predicates are qualified
 * as expressions with `lex` and the spec binder in scope, so a predicate naming a parameter or enclosing local that
 * shares a module helper's name keeps reading that local instead of becoming the helper. A spec is read through the
 * nullable `(? T)` and multi-value `(values T ...)` wrappers, the field types of a `(record ...)` and the key and element
 * types of a container the desugaring reads it through (`xa-mod-rw-wrap-types`, `xa-mod-rw-rec-items`,
 * `xa-mod-ctr-type-p`): qualified there as a plain type, `(? (i64 p (pos-p p)))`, `(record (:port (i64 p (pos-p p))))`
 * or `(vec (i64 p (pos-p p)))` left the module helper `pos-p` bare, unbound, or silently the top-level `pos-p` of the
 * same name.
 */
export function xaModRwTypeLex(texpr: unknown, tpset: unknown, env: unknown, lex: unknown): unknown {
  if (al_truthy(xaModWrapTypeP(texpr))) {
    return cons(head(texpr), xaModRwWrapTypes(tail(texpr), tpset, env, lex, null));
  } else if (al_truthy(xaRecTypeP(texpr))) {
    return cons(head(texpr), xaModRwRecItems(tail(texpr), tpset, env, lex, null));
  } else if (al_truthy(xaModCtrTypeP(texpr, env))) {
    return cons(
      xaModRwTypeEval(head(texpr), tpset, env, null),
      xaModRwWrapTypes(tail(texpr), tpset, env, lex, null)
    );
  } else if (al_truthy(xaModRspecShapeP(texpr))) {
    return xaModRwRtype(texpr, tpset, env, lex);
  } else {
    return xaModRwTypeEval(texpr, tpset, env, null);
  }
}

/**
 * True for a container annotation whose key and element types may carry refinement specs (`xa-ref-ctr-parts`): a
 * `list`, `vec`, `pvec` or `map` form, unique or length-indexed, whose head names no type the module sees.
 */
export function xaModCtrTypeP(texpr: unknown, env: unknown): unknown {
  return (
    al_bool((!(xaRefCtrParts(texpr, null) === null))) &&
    al_bool((xaModTypeArity(head(texpr), env) === null))
  );
}

/**
 * True for a container annotation (`xa-mod-ctr-type-p`) whose key or element types reach an inline refinement spec
 * (`xa-mod-rspec-kind` 2) through `(? T)` wrappers, inline record fields and nested containers, the leaves the element
 * checks read (`xa-ref-spec-leaves`): `-> (vec (i64 p (> p (len result))))` is that container type, its spec reading
 * `result`, while `-> (vec (non-empty result))` stays a `(T pred)` return.
 */
export function xaModCtrSpecP(texpr: unknown, tpset: unknown, env: unknown): unknown {
  return (al_truthy(xaModCtrTypeP(texpr, env)) ? xaModSpecLeafP(tail(texpr), tpset, env, 0n) : null);
}

/** Worklist worker of `xa-mod-ctr-spec-p` over the types on `stk`, bounded by a node budget (nil past it). */
export function xaModSpecLeafP(stk: unknown, tpset: unknown, env: unknown, n: unknown): unknown {
  if (((pairp(stk) === null) || (n > 4096n))) {
    return null;
  } else {
    const u = head(xaRefUnwrapOpt(head(stk), 0n));
    if ((al_truthy(xaModRspecShapeP(u)) && al_equal(xaModRspecKind(u, tpset, env), 2n))) {
      return true;
    } else if (al_truthy(xaRecTypeP(u))) {
      return xaModSpecLeafP(xaRefRecLeaves([u], tail(stk)), tpset, env, (n + 1n));
    } else if (al_truthy(xaModCtrTypeP(u, env))) {
      return xaModSpecLeafP(xaAppendFast(tail(u), tail(stk)), tpset, env, (n + 1n));
    } else {
      return xaModSpecLeafP(tail(stk), tpset, env, (n + 1n));
    }
  }
}

/**
 * Qualifies the items of a record type under lexical scope `lex`: the type of a `(:k T)` / `(:k :opt T)` field through
 * `xa-mod-rw-type-lex`, and every other part (a key, the `:opt` marker, `&open` and its row, a malformed item) as a
 * plain type, as before; an improper tail stays verbatim for the record validator.
 */
export function xaModRwRecItems(items: unknown, tpset: unknown, env: unknown, lex: unknown, acc: unknown): unknown {
  if ((pairp(items) === null)) {
    return xaRevPrepend(acc, items);
  } else {
    const a = head(items);
    const n = ((pairp(a) && al_truthy(xaProperListP(a))) ? xaListLen(a) : 0n);
    return xaModRwRecItems(tail(items), tpset, env, lex, cons(
      (al_equal(n, 2n) ? [xaModRwTypeEval(head(a), tpset, env, null), xaModRwTypeLex(nth(1n, a), tpset, env, lex)] : (al_equal(n, 3n) ? [
        xaModRwTypeEval(head(a), tpset, env, null),
        xaModRwTypeEval(nth(1n, a), tpset, env, null),
        xaModRwTypeLex(nth(2n, a), tpset, env, lex)
      ] : xaModRwTypeEval(a, tpset, env, null))),
      acc
    ));
  }
}

/**
 * Cheap shape gate for a Wave-T12 refinement spec `(Base binder pred ...)` (a symbol base, a symbol binder and only
 * call-shaped predicates), so ordinary type annotations never pay for the module type-arity map.
 */
export function xaModRspecShapeP(texpr: unknown): unknown {
  return (
    pairp(texpr)
      ? (
        symbolp(head(texpr))
          ? (
            pairp(tail(texpr))
              ? (
                symbolp(nth(1n, texpr))
                  ? (
                    pairp(tail(tail(texpr)))
                      ? (al_truthy(xaProperListP(texpr)) ? xaRefPredsShapeP(tail(tail(texpr))) : null)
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
 * Qualifies a refinement spec annotation written inside lexical scope `lex`: the base as a type, and every predicate
 * as an EXPRESSION with `lex` and the binder in scope, so a predicate that calls a module function names that
 * function's qualified symbol while a parameter or local of the same name stays the local (an empty scope rewrote
 * `(def f ((lim i64) (y (i64 p (< p lim))))) ...)` to read the helper `m/lim`). A spec-shaped annotation that is not
 * a refinement (a type application) is qualified as a plain type, exactly as before.
 */
export function xaModRwRtype(texpr: unknown, tpset: unknown, env: unknown, lex: unknown): unknown {
  if (al_equal(xaModRspecKind(texpr, tpset, env), 2n)) {
    return cons(
      xaModRwTypeEval(head(texpr), tpset, env, null),
      cons(
        nth(1n, texpr),
        xaModRwExprs(tail(tail(texpr)), xaAvlPut(xaRefLow(nth(1n, texpr)), true, lex), env)
      )
    );
  } else {
    return xaModRwTypeEval(texpr, tpset, env, null);
  }
}

/**
 * `xa-ref-spec-kind` of a spec-shaped module annotation, classified against every type the module sees: its own
 * and unqualified imported types, the top-level types and an alias-qualified head, so `(Box2 Elem (vec Elem))` over
 * a top-level or `:as`-imported two-parameter `Box2` stays a type application rather than a refinement of `Box2`.
 * A qualified or `:as`-imported head of resolved arity 0 (`a/Even`, `ga/Even`) is put in the map as such: absent, it
 * read as a non-atomic base, so a binder sharing any type's name (`p` beside `(struct P ...)`, `str`) turned the spec
 * into a type application that qualified the binder or left the module helper unbound.
 */
export function xaModRspecKind(texpr: unknown, tpset: unknown, env: unknown): unknown {
  const ar = xaModTypeArity(head(texpr), env);
  const top = xaNthSafe(12n, env);
  if ((numberp(ar) && (ar > 0n))) {
    return 0n;
  } else {
    const m = xaModMergeArities(xaAvlKeysStk([top], null), top, xaModAllTypesEnv(env));
    return xaRefSpecKind(texpr, (al_equal(ar, 0n) ? xaAvlPut(xaRefLow(head(texpr)), 0n, m) : m), tpset);
  }
}

/** Adds each type arity of `src` that the module map `acc` does not already carry. */
export function xaModMergeArities(ks: unknown, src: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else if ((!(xaAvlGet(head(ks), acc) === null))) {
    return xaModMergeArities(tail(ks), src, acc);
  } else {
    return xaModMergeArities(tail(ks), src, xaAvlPut(head(ks), tail(xaAvlGet(head(ks), src)), acc));
  }
}

/**
 * Lexical scope a field type's refinement predicates see: the field's own name, which the generated constructor,
 * accessor and updater contracts all bind.
 */
export function xaModFieldLex(sp: unknown): unknown {
  if ((symbolp(head(sp)) && (!(head(sp) === null)))) {
    return xaAvlPut(xaRefLow(head(sp)), true, null);
  } else {
    return null;
  }
}

/**
 * Qualifies the inline invariant of a `(field T pred)` spec as an expression with the field name in scope, the
 * binder the generated constructor, updater and accessor contracts read; every other spec tail stays verbatim.
 */
export function xaModRwFieldTail(sp: unknown, env: unknown): unknown {
  const tl = tail(tail(sp));
  if ((pairp(tl) &&
    (tail(tl) === null) &&
    pairp(head(tl)) &&
    symbolp(head(sp)) &&
    (!(head(sp) === null)))) {
    return [xaModRwExpr(head(tl), xaModFieldLex(sp), env)];
  } else {
    return tl;
  }
}

/**
 * `xa-mtp-type` for a macro-template annotation inside template scope `sc`: a refinement spec keeps its binder and
 * has every predicate rewritten as template code with `sc` and the binder in scope, so a predicate calling a module
 * helper is qualified like any other template call instead of staying a bare, unbound name. A spec is read through the
 * `(? T)` and `(values T ...)` wrappers, the field types of a `(record ...)` (`xa-mtp-rec-items`) and a container's
 * key and element types (`xa-mod-ctr-type-p`) too, unless a hole stands for part of the element list, and through each
 * item after a hole head `(,ty T ...)`, which the hole may make any of those wrappers (`xa-mtp-hole-items`): read as
 * plain types, `(,ty (i64 p (pos-p p)) i64)` with `,ty` = `values`, a parameter, typed `let` or record field
 * `(,ty (i64 p (pos-p p)))` called a top-level `pos-p` at the use site.
 */
export function xaMtpRtype(texpr: unknown, tpset: unknown, mlex: unknown, env: unknown, sc: unknown): unknown {
  if ((pairp(texpr) &&
    al_truthy(xaProperListP(texpr)) &&
    al_truthy(xaMtpHoleP(head(texpr))) &&
    al_truthy(xaMtpNoHoleTailP(tail(texpr))))) {
    return cons(xaMtpHole(head(texpr), mlex, env), xaMtpHoleItems(tail(texpr), tpset, mlex, env, sc, null));
  } else if ((al_truthy(xaModWrapTypeP(texpr)) && al_truthy(xaMtpNoHoleTailP(tail(texpr))))) {
    return cons(head(texpr), xaMtpWrapTypes(tail(texpr), tpset, mlex, env, sc, null));
  } else if ((al_truthy(xaRecTypeP(texpr)) &&
    al_truthy(xaProperListP(texpr)) &&
    al_truthy(xaMtpNoHoleTailP(tail(texpr))))) {
    return cons(head(texpr), xaMtpRecItems(tail(texpr), tpset, mlex, env, sc, null));
  } else if ((al_truthy(xaModCtrTypeP(texpr, env)) && al_truthy(xaMtpNoHoleTailP(tail(texpr))))) {
    return cons(
      xaMtpType(head(texpr), tpset, mlex, env),
      xaMtpWrapTypes(tail(texpr), tpset, mlex, env, sc, null)
    );
  } else if ((al_truthy(xaModRspecShapeP(texpr)) && al_equal(xaModRspecKind(texpr, tpset, env), 2n))) {
    return cons(
      xaMtpType(head(texpr), tpset, mlex, env),
      cons(nth(1n, texpr), xaMtpList(tail(tail(texpr)), xaMtpBind(nth(1n, texpr), sc), mlex, env, tpset))
    );
  } else {
    return xaMtpType(texpr, tpset, mlex, env);
  }
}

/**
 * Rewrites the items after a hole head `(,ty X ...)`: a keyword-headed `(:k T)` / `(:k :opt T)` record field item as
 * `xa-mtp-rec-items` rewrites one (`,ty` may be `record`), any other item through `xa-mtp-rtype` under template scope
 * `sc`.
 */
export function xaMtpHoleItems(items: unknown, tpset: unknown, mlex: unknown, env: unknown, sc: unknown, acc: unknown): unknown {
  if ((pairp(items) === null)) {
    return reverse(acc);
  } else {
    const a = head(items);
    return xaMtpHoleItems(tail(items), tpset, mlex, env, sc, cons(
      (
        (pairp(a) && al_truthy(xaProperListP(a)) && (!(xaRecKwName(head(a)) === null)))
          ? head(xaMtpRecItems([a], tpset, mlex, env, sc, null))
          : xaMtpRtype(a, tpset, mlex, env, sc)
      ),
      acc
    ));
  }
}

/**
 * Rewrites the items of a template record type: a `(:k T)` / `(:k :opt T)` field's type through `xa-mtp-rtype` under
 * template scope `sc`, every other part (a key, the `:opt` marker, a hole item, `&open` and its row) as a plain
 * template type, as before.
 */
export function xaMtpRecItems(items: unknown, tpset: unknown, mlex: unknown, env: unknown, sc: unknown, acc: unknown): unknown {
  if ((pairp(items) === null)) {
    return reverse(acc);
  } else {
    const a = head(items);
    const n = ((pairp(a) && (xaMtpHoleP(a) === null) && al_truthy(xaProperListP(a))) ? xaListLen(a) : 0n);
    return xaMtpRecItems(tail(items), tpset, mlex, env, sc, cons(
      (al_equal(n, 2n) ? [xaMtpType(head(a), tpset, mlex, env), xaMtpRtype(nth(1n, a), tpset, mlex, env, sc)] : (al_equal(n, 3n) ? [
        xaMtpType(head(a), tpset, mlex, env),
        xaMtpType(nth(1n, a), tpset, mlex, env),
        xaMtpRtype(nth(2n, a), tpset, mlex, env, sc)
      ] : xaMtpType(a, tpset, mlex, env))),
      acc
    ));
  }
}

/**
 * True for the nullable `(? T)` and multi-value `(values T ...)` type wrappers, through which the desugaring reads a
 * refinement spec (`xa-ref-unwrap-opt`, `xa-ref-rw-values-slots`), as proper lists.
 */
export function xaModWrapTypeP(texpr: unknown): unknown {
  return (
    pairp(texpr)
      ? (
        al_truthy(xaProperListP(texpr))
          ? (
            pairp(tail(texpr))
              ? (() => {
                const hs = xaRefLow2(head(texpr));
                return ((al_equal(hs, "?") && al_bool((tail(tail(texpr)) === null))) || al_equal(hs, "values"));
              })()
              : null
          )
          : null
      )
      : null
  );
}

/** `xa-mod-rw-type-lex` over the elements of a type wrapper (`xa-mod-wrap-type-p`) under the same lexical scope. */
export function xaModRwWrapTypes(ts: unknown, tpset: unknown, env: unknown, lex: unknown, acc: unknown): unknown {
  if ((pairp(ts) === null)) {
    return reverse(acc);
  } else {
    return xaModRwWrapTypes(tail(ts), tpset, env, lex, cons(xaModRwTypeLex(head(ts), tpset, env, lex), acc));
  }
}

/** `xa-mtp-rtype` over the elements of a template type wrapper under the same template scope. */
export function xaMtpWrapTypes(ts: unknown, tpset: unknown, mlex: unknown, env: unknown, sc: unknown, acc: unknown): unknown {
  if ((pairp(ts) === null)) {
    return reverse(acc);
  } else {
    return xaMtpWrapTypes(tail(ts), tpset, mlex, env, sc, cons(xaMtpRtype(head(ts), tpset, mlex, env, sc), acc));
  }
}

/**
 * True when no tail of a template element list is an unquote hole, the dotted `(values . ,rest)` shape that
 * `xa-mtp-type` rewrites as one hole.
 */
export function xaMtpNoHoleTailP(xs: unknown): unknown {
  if ((pairp(xs) === null)) {
    return true;
  } else if (al_truthy(xaMtpHoleP(xs))) {
    return null;
  } else {
    return xaMtpNoHoleTailP(tail(xs));
  }
}

/**
 * Explicit-stack pattern rewriter qualifying struct/ADT heads and nullary variants while collecting bound
 * pattern variables (a bare top-level `else` head binds nothing; a nested `else` is a variable).
 */
export function xaModPatEval(pat: unknown, headp: unknown, env: unknown, pvars: unknown, kstk: unknown): unknown {
  if (((headp === null) && pairp(pat) && al_truthy(xaMpatRichP(pat)))) {
    return xaModPatRich(pat, env, pvars, kstk);
  } else if (((pat === null) || al_eq(pat, true) || numberp(pat) || stringp(pat))) {
    return xaModPatCont(pat, pvars, env, kstk);
  } else if (symbolp(pat)) {
    const sn = stringDowncase(al_str(pat));
    if ((al_equal(sn, "_") ||
      al_equal(sn, "nil") ||
      al_equal(sn, "t") ||
      (al_equal(sn, "else") && (kstk === null)))) {
      return xaModPatCont(pat, pvars, env, kstk);
    } else if (al_truthy(headp)) {
      return xaModPatCont(xaModRwSym(pat, null, null, env), pvars, env, kstk);
    } else if (((xaModLastSlash(sn, 0n, -1n) >= 0n) || al_truthy(xaModIsAdtCtorP(sn, nth(4n, env), env)))) {
      return xaModPatCont(xaModRwSym(pat, null, null, env), pvars, env, kstk);
    } else if (((xaModIsNullaryAdtP(sn, nth(3n, env)) === null) &&
      (xaAvlGet(sn, nth(4n, env)) === null) &&
      al_truthy(xaModIsNullaryAdtP(sn, xaNthSafe(13n, env))))) {
      return xaModPatCont(pat, pvars, env, kstk);
    } else {
      return xaModPatCont(pat, xaAvlPut(sn, true, pvars), env, kstk);
    }
  } else if ((pairp(pat) === null)) {
    return xaModPatCont(pat, pvars, env, kstk);
  } else {
    const hd = head(pat);
    if ((symbolp(hd) === null)) {
      return xaModPatCont(pat, pvars, env, kstk);
    } else {
      const hn = stringDowncase(al_str(hd));
      if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
        return xaModPatCont(pat, pvars, env, kstk);
      } else if ((xaProperListP(tail(pat)) === null)) {
        throw new Error((al_equal(hn, "or") ? "match: invalid or pattern" : "match: invalid pattern list"));
      } else {
        const nhd = (
          (al_equal(hn, "cons") || al_equal(hn, "vec") || al_equal(hn, "list") || al_equal(hn, "or"))
            ? hd
            : xaModRwSym(hd, null, null, env)
        );
        return xaModPatList(tail(pat), env, pvars, cons([0n, [nhd]], kstk));
      }
    }
  }
}

/**
 * Rewrites a pattern holding record or type patterns: plain sub-patterns through `xa-mod-pat-eval`, types qualified
 * as types, defaults as expressions in the enclosing scope `pvars`; keys stay literal and puns bind their key name.
 */
export function xaModPatRich(pat: unknown, env: unknown, pvars: unknown, kstk: unknown): unknown {
  const r = xaModPatRichSlots(xaMpatPslotsFull(pat), env, pvars, pvars, null);
  return xaModPatCont(xaMpatPfillFull(pat, head(r)), tail(r), env, kstk);
}

/** Rewrites the full slots of a rich pattern; returns `(values . pvars)`. */
export function xaModPatRichSlots(slots: unknown, env: unknown, lex: unknown, pvars: unknown, acc: unknown): unknown {
  if ((slots === null)) {
    return cons(reverse(acc), pvars);
  } else {
    const s = head(slots);
    const k = head(s);
    const v = nth(1n, s);
    if (al_equal(k, "P")) {
      const r = xaModPatEval(v, null, env, pvars, null);
      return xaModPatRichSlots(tail(slots), env, lex, tail(r), cons(head(r), acc));
    } else if (al_equal(k, "B")) {
      return xaModPatRichSlots(tail(slots), env, lex, xaAvlPut(stringDowncase(al_str(v)), true, pvars), cons(v, acc));
    } else if (al_equal(k, "T")) {
      return xaModPatRichSlots(tail(slots), env, lex, pvars, cons(xaModRwType(v, xaNthSafe(11n, env), env), acc));
    } else {
      return xaModPatRichSlots(tail(slots), env, lex, pvars, cons(xaModRwExpr(v, lex, env), acc));
    }
  }
}

/**
 * Module rewrite of `if-some` / `when-some` / `if-match` / `when-match` with their scoping: each binding-list
 * initializer sees the earlier binders, the then-branch (body) sees every binder, the else-branch none.
 */
export function xaModRwBform(hd: unknown, hn: unknown, args: unknown, lex: unknown, env: unknown): unknown {
  if (al_truthy(xaStrIn(hn, "if-match", "when-match"))) {
    if ((pairp(args) && pairp(tail(args)))) {
      const pr = xaModPatEval(head(args), null, env, lex, null);
      const ne = xaModRwExpr(nth(1n, args), lex, env);
      const nthen = xaModRwExprs((al_equal(hn, "if-match") ? xaListHeadN(tail(tail(args)), 1n) : tail(tail(args))), tail(pr), env);
      const nelse = (al_equal(hn, "if-match") ? xaModRwExprs(xaListTailSafe(args, 3n), lex, env) : null);
      return cons(hd, cons(head(pr), cons(ne, xaAppendFast(nthen, nelse))));
    } else {
      return cons(hd, args);
    }
  } else if (pairp(args)) {
    const sr = xaModRwSomeSpec(head(args), lex, env);
    const nthen = xaModRwExprs((al_equal(hn, "if-some") ? xaListHeadN(tail(args), 1n) : tail(args)), tail(sr), env);
    const nelse = (al_equal(hn, "if-some") ? xaModRwExprs(xaListTailSafe(args, 2n), lex, env) : null);
    return cons(hd, cons(head(sr), xaAppendFast(nthen, nelse)));
  } else {
    return cons(hd, args);
  }
}

/** First `n` elements of a list. */
export function xaListHeadN(xs: unknown, n: unknown): unknown {
  return xaListHeadNAcc(xs, n, null);
}

/** Worker of `xa-list-head-n`. */
export function xaListHeadNAcc(xs: unknown, n: unknown, acc: unknown): unknown {
  if (((n <= 0n) || (pairp(xs) === null))) {
    return reverse(acc);
  } else {
    return xaListHeadNAcc(tail(xs), (n - 1n), cons(head(xs), acc));
  }
}

/** Rewrites an `if-some` binding spec (single pair or binding list); returns `(spec . lex-with-binders)`. */
export function xaModRwSomeSpec(spec: unknown, lex: unknown, env: unknown): unknown {
  if ((pairp(spec) && symbolp(head(spec)) && (!(head(spec) === null)))) {
    return cons(
      cons(head(spec), xaModRwExprs(tail(spec), lex, env)),
      xaAvlPut(stringDowncase(al_str(head(spec))), true, lex)
    );
  } else {
    return xaModRwSomeEnts(spec, lex, env, null);
  }
}

/** Rewrites binding-list entries `(x e)` / `((x T) e)` in order, each initializer under the earlier binders. */
export function xaModRwSomeEnts(bs: unknown, lex: unknown, env: unknown, acc: unknown): unknown {
  if ((pairp(bs) === null)) {
    return cons(reverse(acc), lex);
  } else {
    const b = head(bs);
    const lhs = (pairp(b) ? head(b) : null);
    const x = (pairp(lhs) ? head(lhs) : lhs);
    const nlhs = xaModRwBndPair(b, lex, null, env);
    const nb = (pairp(b) ? cons(nlhs, xaModRwExprs(tail(b), lex, env)) : b);
    return xaModRwSomeEnts(tail(bs), ((symbolp(x) && (!(x === null))) ? xaAvlPut(stringDowncase(al_str(x)), true, lex) : lex), env, cons(nb, acc));
  }
}

/** Explicit-stack helper rewriting subpattern lists inside compound `match` patterns during module expansion. */
export function xaModPatList(xs: unknown, env: unknown, pvars: unknown, kstk: unknown): unknown {
  if ((xs === null)) {
    return xaModPatCont(null, pvars, env, kstk);
  } else {
    return xaModPatEval(head(xs), null, env, pvars, cons([1n, null, tail(xs)], kstk));
  }
}

/** Continuation step of `xa-mod-pat-eval` reconstructing rewritten patterns and threading collected pattern variables. */
export function xaModPatCont(val: unknown, pvars: unknown, env: unknown, kstk: unknown): unknown {
  if ((kstk === null)) {
    return cons(val, pvars);
  } else {
    const fr = head(kstk);
    const rem = tail(kstk);
    if (al_equal(head(fr), 0n)) {
      return xaModPatCont(xaAppendFast(nth(1n, fr), val), pvars, env, rem);
    } else {
      const ndone = cons(val, nth(1n, fr));
      const todo = nth(2n, fr);
      if ((todo === null)) {
        return xaModPatCont(reverse(ndone), pvars, env, rem);
      } else {
        return xaModPatEval(head(todo), null, env, pvars, cons([1n, ndone, tail(todo)], rem));
      }
    }
  }
}

/**
 * Qualifies the type annotation on a typed `let` binder `((x T) init)` while leaving the bound variable name bare; a
 * malformed binder (no type, extra elements, or a dotted tail) keeps its shape so `xa-mac-rw-bnd-type-in` rejects it.
 * The binder's own name is in scope for its spec, as in the check `xa-ref-rw-let-bnds` / `xa-ref-fold-letstar` emit:
 * left out, `(let (((lim (i64 p (= p lim))) x)) ...)` beside a module helper `lim` read the helper `m/lim`.
 */
export function xaModRwBndPair(b: unknown, lex: unknown, tpset: unknown, env: unknown): unknown {
  if (pairp(b)) {
    const lhs = head(b);
    if ((pairp(lhs) && pairp(tail(lhs)))) {
      const tps = ((tpset === null) ? xaNthSafe(11n, env) : tpset);
      const slex = (
        (symbolp(head(lhs)) && (!(head(lhs) === null)))
          ? xaAvlPut(stringDowncase(al_str(head(lhs))), true, lex)
          : lex
      );
      return cons(head(lhs), cons(xaModRwTypeLex(nth(1n, lhs), tps, env, slex), tail(tail(lhs))));
    } else {
      return lhs;
    }
  } else {
    return b;
  }
}

/** Explicit-stack helper rewriting a list of module expressions under the same lexical scope. */
export function xaModRwExprList(xs: unknown, lex: unknown, env: unknown, kstk: unknown): unknown {
  if ((xs === null)) {
    return xaModRwExprCont(null, lex, env, kstk);
  } else {
    return xaModRwExprEval(head(xs), lex, env, cons([0n, null, tail(xs), lex], kstk));
  }
}

/** Extends a module-rewriting lexical scope AVL set with all variables bound by a `let`/`let*` binding list. */
export function xaModLexAddBnds(bnds: unknown, set_2: unknown): unknown {
  if ((bnds === null)) {
    return set_2;
  } else {
    const b = head(bnds);
    const nm = (pairp(b) ? stringDowncase(al_str(xaMacBndVar(b))) : stringDowncase(al_str(b)));
    return xaModLexAddBnds(tail(bnds), xaAvlPut(nm, true, set_2));
  }
}

/** Tests whether a `let` binding list consists strictly of 2-element `(lhs rhs)` pairs before module rewriting. */
export function xaModBndsPairListP(xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if ((pairp(xs) === null)) {
    return null;
  } else {
    const b = head(xs);
    if ((pairp(b) && pairp(tail(b)) && (tail(tail(b)) === null))) {
      return xaModBndsPairListP(tail(xs));
    } else {
      return null;
    }
  }
}

/** Tests whether `xs` is a proper (nil-terminated) list before module rewriting. */
export function xaModProperListP(xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if ((pairp(xs) === null)) {
    return null;
  } else {
    return xaModProperListP(tail(xs));
  }
}

/** Tests whether `xs` is a proper list whose every element is a non-empty proper list (for cond/case/match clauses). */
export function xaModAllProperPairsP(xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if ((pairp(xs) === null)) {
    return null;
  } else if ((pairp(head(xs)) && al_truthy(xaModProperListP(tail(head(xs)))))) {
    return xaModAllProperPairsP(tail(xs));
  } else {
    return null;
  }
}

/**
 * ---- flow analysis: which quasiquote nodes / quoted symbols of a module's macros (and of the helper functions
 * whose result reaches a macro result) can become part of an expansion ----
 * fl is t when the value of the expression may reach the macro result (the default for anything the analysis does
 * not positively know to be consumed as data). The only constructs that stop the flow are listed in
 * xa-mfl-consume-p (comparisons, predicates, arithmetic, string builders), conditions of if/cond, case keys and
 * the key/probe arguments of lookups (assoc/member/map-get/get). acc collects the nodes (pairs) that are
 * templates and, as strings, the names of variables and functions that were seen in a flowing position (fv, the
 * set of those names from the previous pass, makes let-bound variables and helper results flow: fixpoint).
 * Builtins that consume arguments as data (predicates, comparisons, arithmetic, string builders), stopping
 * macro-template flow.
 */
export function xaMflConsumeP(hn: unknown): unknown {
  return (
    al_equal(hn, "equal") ||
    (
      al_equal(hn, "eq") ||
      (
        al_equal(hn, "null") ||
        (
          al_equal(hn, "not") ||
          (
            al_equal(hn, "pairp") ||
            (
              al_equal(hn, "symbolp") ||
              (
                al_equal(hn, "numberp") ||
                (
                  al_equal(hn, "stringp") ||
                  (
                    al_equal(hn, "atom") ||
                    (
                      al_equal(hn, "length") ||
                      (
                        al_equal(hn, "len") ||
                        (
                          al_equal(hn, "has") ||
                          (
                            al_equal(hn, "map-has") ||
                            (
                              al_equal(hn, "str") ||
                              (
                                al_equal(hn, "cat") ||
                                (
                                  al_equal(hn, "format-sexp") ||
                                  (
                                    al_equal(hn, "error") ||
                                    (
                                      al_equal(hn, "=") ||
                                      (
                                        al_equal(hn, "<") ||
                                        (
                                          al_equal(hn, ">") ||
                                          (
                                            al_equal(hn, "<=") ||
                                            (
                                              al_equal(hn, ">=") ||
                                              (
                                                al_equal(hn, "+") ||
                                                (
                                                  al_equal(hn, "-") ||
                                                  (
                                                    al_equal(hn, "*") ||
                                                    (
                                                      al_equal(hn, "/") ||
                                                      (
                                                        al_equal(hn, "mod") ||
                                                        (
                                                          al_equal(hn, "fx=") ||
                                                          (
                                                            al_equal(hn, "fx<") ||
                                                            (
                                                              al_equal(hn, "fx>") ||
                                                              (al_equal(hn, "fx<=") || (al_equal(hn, "fx>=") || (al_equal(hn, "fx+") || al_equal(hn, "fx-"))))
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
        )
      )
    )
  );
}

/** results are (parts of) their arguments: the arguments flow when the call's value does */
export function xaMflDeriveP(hn: unknown): unknown {
  return (
    al_equal(hn, "car") ||
    (
      al_equal(hn, "cdr") ||
      (
        al_equal(hn, "cadr") ||
        (
          al_equal(hn, "cddr") ||
          (
            al_equal(hn, "caar") ||
            (
              al_equal(hn, "nth") ||
              (
                al_equal(hn, "first") ||
                (
                  al_equal(hn, "second") ||
                  (al_equal(hn, "third") || (al_equal(hn, "rest") || al_equal(hn, "last")))
                )
              )
            )
          )
        )
      )
    )
  );
}

/** Table-lookup primitives (`assoc`, `member`, `map-get`, `get`) whose quoted key probes do not flow into macro output. */
export function xaMflLookupP(hn: unknown): unknown {
  return (
    al_equal(hn, "assoc") ||
    (al_equal(hn, "member") || (al_equal(hn, "map-get") || al_equal(hn, "get")))
  );
}

/** Pointer-identity (`eq`) list membership check matching AST cons nodes collected by macro-hygiene flow analysis. */
export function xaMflMemq(x: unknown, xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_eq(x, head(xs))) {
    return true;
  } else {
    return xaMflMemq(x, tail(xs));
  }
}

/** Checks whether a symbol appears in the current flowing-names AVL set `fv` during macro-hygiene fixpoint iteration. */
export function xaMflNameInP(v: unknown, fv: unknown): unknown {
  return (
    symbolp(v) &&
    (al_bool((!(v === null))) && al_bool((!(xaSbHasP(stringDowncase(al_str(v)), fv) === null))))
  );
}

/** Tests whether any variable in a `bind`/`mv-let` binder list is in the flowing-names set `fv`. */
export function xaMflNamesInP(vs: unknown, fv: unknown): unknown {
  if ((pairp(vs) === null)) {
    return null;
  } else if (al_truthy(xaMflNameInP(head(vs), fv))) {
    return true;
  } else {
    return xaMflNamesInP(tail(vs), fv);
  }
}

/** Recognizes `(quote ...)` forms during macro-hygiene flow analysis. */
export function xaMflQuoteFormP(x: unknown): unknown {
  return (
    pairp(x) &&
    (symbolp(head(x)) && (al_equal(stringDowncase(al_str(head(x))), "quote") && pairp(tail(x))))
  );
}

/** Recognizes quoted definition heads (`'def`, `'defun`, `'def-`, `'defun-local`, `'defmacro`) in `(list ...)` builders. */
export function xaMflDefinerQuoteP(x: unknown): unknown {
  return (
    al_truthy(xaMflQuoteFormP(x))
      ? (
        symbolp(nth(1n, x))
          ? (() => {
            const s = stringDowncase(al_str(nth(1n, x)));
            return (
              al_equal(s, "def") ||
              (
                al_equal(s, "defun") ||
                (al_equal(s, "def-") || (al_equal(s, "defun-local") || al_equal(s, "defmacro")))
              )
            );
          })()
          : null
      )
      : null
  );
}

/** Thin recursive dispatch helper invoking `xa-mfl-expr` on a subexpression during macro-hygiene flow analysis. */
export function xaMflSub(e: unknown, fl: unknown, fv: unknown, acc: unknown): unknown {
  return xaMflExpr(e, fl, fv, acc);
}

/** Folds `xa-mfl-sub` across an expression list under a uniform flow flag `fl`. */
export function xaMflList(xs: unknown, fl: unknown, fv: unknown, acc: unknown): unknown {
  if (pairp(xs)) {
    return xaMflList(tail(xs), fl, fv, xaMflSub(head(xs), fl, fv, acc));
  } else {
    return acc;
  }
}

/**
 * lookup arguments: quoted probes are only compared, the other arguments (the table) flow with the call
 * a table that is itself computed (a call) and probed with a quoted key is data: its quoted keys must keep matching the
 * plain probe, so it is not a template and the helpers building it keep their run-time values
 * Recognizes non-quote call expressions so computed lookup tables probed by quoted keys stay unrewritten data.
 */
export function xaMflCallFormP(x: unknown): unknown {
  return (pairp(x) && (symbolp(head(x)) && al_bool((!al_truthy(xaMflQuoteFormP(x))))));
}

/** Checks whether any argument to a lookup call is a quoted probe literal. */
export function xaMflAnyQuoteP(xs: unknown): unknown {
  if ((!pairp(xs))) {
    return null;
  } else if (al_truthy(xaMflQuoteFormP(head(xs)))) {
    return true;
  } else {
    return xaMflAnyQuoteP(tail(xs));
  }
}

/**
 * Propagates macro-hygiene flow to lookup table arguments while excluding quoted probes and computed tables
 * probed by quotes.
 */
export function xaMflLookupArgsIn(xs: unknown, fl: unknown, qp: unknown, fv: unknown, acc: unknown): unknown {
  if (pairp(xs)) {
    return xaMflLookupArgsIn(tail(xs), fl, qp, fv, xaMflSub(head(xs), (
      al_truthy(fl)
        ? (
          al_bool((!al_truthy(xaMflQuoteFormP(head(xs))))) &&
          al_bool((!(al_truthy(qp) && al_truthy(xaMflCallFormP(head(xs))))))
        )
        : null
    ), fv, acc));
  } else {
    return acc;
  }
}

/** Entry point propagating macro-hygiene flow across `assoc`/`member`/`map-get`/`get` call arguments. */
export function xaMflLookupArgs(xs: unknown, fl: unknown, fv: unknown, acc: unknown): unknown {
  return xaMflLookupArgsIn(xs, fl, xaMflAnyQuoteP(xs), fv, acc);
}

/** (list 'def 'name ...) builds a definition: the quoted name belongs to the use site */
export function xaMflListArgs(xs: unknown, fv: unknown, acc: unknown): unknown {
  if ((pairp(xs) && al_truthy(xaMflDefinerQuoteP(head(xs))) && pairp(tail(xs)))) {
    return xaMflList(tail(tail(xs)), true, fv, xaMflSub(nth(1n, xs), al_bool((!(al_truthy(xaMflQuoteFormP(nth(1n, xs)))))), fv, acc));
  } else {
    return xaMflList(xs, true, fv, acc);
  }
}

/**
 * Explicit-stack walk over a `quasiquote` body propagating macro-hygiene flow to depth-0 unquotes (except
 * quoted `',x` data).
 */
export function xaMflQqLoop(stk: unknown, fl: unknown, fv: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else {
    const top = head(stk);
    const q = head(top);
    const depth = tail(top);
    const rem = tail(stk);
    if ((pairp(q) === null)) {
      return xaMflQqLoop(rem, fl, fv, acc);
    } else {
      const hd = head(q);
      const tl = tail(q);
      if ((symbolp(hd) && al_equal(stringDowncase(al_str(hd)), "__xa_vec_lit"))) {
        return xaMflQqLoop(xaChkPushQqList(tl, depth, rem), fl, fv, acc);
      } else if ((symbolp(hd) &&
        (al_equal(stringDowncase(al_str(hd)), "unquote") ||
          al_equal(stringDowncase(al_str(hd)), "unquote-splicing")) &&
        pairp(tl) &&
        (tail(tl) === null))) {
        if (al_equal(depth, 0n)) {
          return xaMflQqLoop(rem, fl, fv, xaMflSub(head(tl), fl, fv, acc));
        } else {
          return xaMflQqLoop(cons(cons(head(tl), (depth - 1n)), rem), fl, fv, acc);
        }
      } else if ((symbolp(hd) &&
        al_equal(stringDowncase(al_str(hd)), "quasiquote") &&
        pairp(tl) &&
        (tail(tl) === null))) {
        return xaMflQqLoop(cons(cons(head(tl), (depth + 1n)), rem), fl, fv, acc);
      } else if ((symbolp(hd) &&
        al_equal(stringDowncase(al_str(hd)), "quote") &&
        al_equal(depth, 0n) &&
        pairp(tl) &&
        (tail(tl) === null) &&
        al_truthy(xaMtpHoleP(head(tl))))) {
        return xaMflQqLoop(rem, fl, fv, xaMflSub(nth(1n, head(tl)), null, fv, acc));
      } else {
        return xaMflQqLoop(cons(cons(hd, depth), cons(cons(tl, depth), rem)), fl, fv, acc);
      }
    }
  }
}

/** Propagates macro-hygiene flow across `cond` clauses, treating tests as non-flowing data and bodies as flowing. */
export function xaMflClauses(cls: unknown, fl: unknown, fv: unknown, acc: unknown): unknown {
  if ((pairp(cls) === null)) {
    return acc;
  } else {
    const cl = head(cls);
    return xaMflClauses(tail(cls), fl, fv, ((pairp(cl) === null) ? acc : ((pairp(tail(cl)) === null) ? xaMflSub(head(cl), fl, fv, acc) : xaMflList(tail(cl), fl, fv, xaMflSub(head(cl), null, fv, acc)))));
  }
}

/** Propagates macro-hygiene flow across `case`/`match`/`recv-match` clause bodies while skipping keys/patterns. */
export function xaMflBodyClauses(cls: unknown, fl: unknown, fv: unknown, acc: unknown): unknown {
  if ((pairp(cls) === null)) {
    return acc;
  } else {
    const cl = head(cls);
    return xaMflBodyClauses(tail(cls), fl, fv, (pairp(cl) ? xaMflList(tail(cl), fl, fv, acc) : acc));
  }
}

/** Propagates macro-hygiene flow into `let`/`let*` initializers only when their bound variable name is in `fv`. */
export function xaMflLetBnds(bnds: unknown, fv: unknown, acc: unknown): unknown {
  if ((pairp(bnds) === null)) {
    return acc;
  } else {
    const b = head(bnds);
    return xaMflLetBnds(tail(bnds), fv, (
      (pairp(b) && pairp(tail(b)))
        ? xaMflSub(nth(1n, b), xaMflNameInP((pairp(head(b)) ? head(head(b)) : head(b)), fv), fv, acc)
        : acc
    ));
  }
}

/**
 * Records flowing call nodes/callees and dispatches argument flow rules for consumer, derive, lookup,
 * `list`, and general calls.
 */
export function xaMflCall(e: unknown, hd: unknown, hn: unknown, tl: unknown, fl: unknown, fv: unknown, acc: unknown): unknown {
  const acc1 = ((al_truthy(fl) && (!(hd === null))) ? cons(e, cons(hn, acc)) : acc);
  if (al_truthy(xaMflConsumeP(hn))) {
    return xaMflList(tl, null, fv, acc1);
  } else if (al_truthy(xaMflDeriveP(hn))) {
    return xaMflList(tl, fl, fv, acc1);
  } else if (al_truthy(xaMflLookupP(hn))) {
    return xaMflLookupArgs(tl, fl, fv, acc1);
  } else if ((al_equal(hn, "map-get-or") || al_equal(hn, "get-or"))) {
    if ((pairp(tl) && pairp(tail(tl)))) {
      const acc2 = xaMflLookupArgs([head(tl), nth(1n, tl)], fl, fv, acc1);
      return xaMflList(tail(tail(tl)), fl, fv, acc2);
    } else {
      return xaMflList(tl, fl, fv, acc1);
    }
  } else if (al_equal(hn, "list")) {
    return xaMflListArgs(tl, fv, acc1);
  } else {
    return xaMflList(tl, true, fv, acc1);
  }
}

/**
 * Core macro-hygiene flow walker collecting template quasiquotes, flowing quoted symbols, and flowing
 * variable/helper names.
 */
export function xaMflExpr(e: unknown, fl: unknown, fv: unknown, acc: unknown): unknown {
  if (symbolp(e)) {
    if ((al_truthy(fl) && (!(e === null)))) {
      return cons(stringDowncase(al_str(e)), acc);
    } else {
      return acc;
    }
  } else if ((pairp(e) === null)) {
    return acc;
  } else {
    const hd = head(e);
    const tl = tail(e);
    if ((symbolp(hd) === null)) {
      return xaMflList(e, true, fv, acc);
    } else {
      const hn = stringDowncase(al_str(hd));
      if (al_equal(hn, "__xa_vec_lit")) {
        return acc;
      } else if (al_equal(hn, "quote")) {
        if ((al_truthy(fl) && pairp(tl) && symbolp(head(tl)) && (!(head(tl) === null)))) {
          return cons(e, acc);
        } else {
          return acc;
        }
      } else if (al_equal(hn, "quasiquote")) {
        if ((pairp(tl) && (tail(tl) === null))) {
          return xaMflQqLoop([cons(head(tl), 0n)], fl, fv, (al_truthy(fl) ? cons(e, acc) : acc));
        } else {
          return acc;
        }
      } else if (al_equal(hn, "if")) {
        if (pairp(tl)) {
          return xaMflList(tail(tl), fl, fv, xaMflSub(head(tl), null, fv, acc));
        } else {
          return acc;
        }
      } else if (al_equal(hn, "cond")) {
        return xaMflClauses(tl, fl, fv, acc);
      } else if ((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let"))) {
        if (pairp(tl)) {
          return xaMflList(tail(tl), fl, fv, xaMflLetBnds(head(tl), fv, acc));
        } else {
          return acc;
        }
      } else if ((al_equal(hn, "bind") || al_equal(hn, "mv-let"))) {
        if ((pairp(tl) && pairp(tail(tl)))) {
          return xaMflList(tail(tail(tl)), fl, fv, xaMflSub(nth(1n, tl), xaMflNamesInP(head(tl), fv), fv, acc));
        } else {
          return acc;
        }
      } else if (al_equal(hn, "lambda")) {
        if (pairp(tl)) {
          return xaMflList(tail(tl), fl, fv, acc);
        } else {
          return acc;
        }
      } else if (al_equal(hn, "case")) {
        if (pairp(tl)) {
          return xaMflBodyClauses(tail(tl), fl, fv, xaMflSub(head(tl), null, fv, acc));
        } else {
          return acc;
        }
      } else if (al_equal(hn, "match")) {
        if (pairp(tl)) {
          return xaMflBodyClauses(tail(tl), fl, fv, xaMflSub(head(tl), true, fv, acc));
        } else {
          return acc;
        }
      } else if (al_equal(hn, "recv-match")) {
        return xaMflBodyClauses(tl, fl, fv, acc);
      } else if ((al_equal(hn, "and") ||
        al_equal(hn, "or") ||
        al_equal(hn, "progn") ||
        al_equal(hn, "values") ||
        al_equal(hn, "catch-return") ||
        al_equal(hn, "return-val") ||
        al_equal(hn, "with-arena") ||
        al_equal(hn, "future") ||
        al_equal(hn, "->>"))) {
        return xaMflList(tl, fl, fv, acc);
      } else {
        return xaMflCall(e, hd, hn, tl, fl, fv, acc);
      }
    }
  }
}

/** Walks a function/macro body sequence so only the final tail expression inherits return flow `t`. */
export function xaMflBodyLoop(xs: unknown, fv: unknown, acc: unknown): unknown {
  if ((pairp(xs) === null)) {
    return acc;
  } else if ((pairp(tail(xs)) === null)) {
    return xaMflSub(head(xs), true, fv, acc);
  } else {
    return xaMflBodyLoop(tail(xs), fv, xaMflSub(head(xs), null, fv, acc));
  }
}

/**
 * the analysable functions of a module: (macro-p name body-forms); macros always return their body's value,
 * helper functions only when some flowing position names them (name in fv)
 */
export function xaMflSpecs(forms: unknown, acc: unknown): unknown {
  if ((pairp(forms) === null)) {
    return reverse(acc);
  } else {
    const f = head(forms);
    return xaMflSpecs(tail(forms), (
      (pairp(f) && symbolp(head(f)) && pairp(tail(f)) && pairp(tail(tail(f))))
        ? (() => {
          const hn = stringDowncase(al_str(head(f)));
          if ((al_equal(hn, "defmacro") && symbolp(nth(1n, f)))) {
            return cons([true, "", tail(tail(tail(f)))], acc);
          } else if (((al_equal(hn, "def") ||
              al_equal(hn, "defun") ||
              al_equal(hn, "def-") ||
              al_equal(hn, "defun-local")) &&
            (!(xaDefHdrName(nth(1n, f)) === null)))) {
            return cons(
              [
                null,
                stringDowncase(al_str(xaDefHdrName(nth(1n, f)))),
                nth(4n, xaSplitDefunSig(tail(tail(tail(f)))))
              ],
              acc
            );
          } else {
            return acc;
          }
        })()
        : acc
    ));
  }
}

/** Fast-path check reporting whether a module defines at least one `defmacro` needing hygiene flow analysis. */
export function xaMflHasMacroP(specs: unknown): unknown {
  if ((specs === null)) {
    return null;
  } else if (al_truthy(head(head(specs)))) {
    return true;
  } else {
    return xaMflHasMacroP(tail(specs));
  }
}

/** Runs one flow-analysis sweep over all module macros plus any helper functions currently in `fv`. */
export function xaMflPass(specs: unknown, fv: unknown, acc: unknown): unknown {
  if ((specs === null)) {
    return acc;
  } else {
    const sp = head(specs);
    return xaMflPass(tail(specs), fv, (
      (al_truthy(nth(0n, sp)) || (!(xaSbHasP(nth(1n, sp), fv) === null)))
        ? xaMflBodyLoop(nth(2n, sp), fv, acc)
        : acc
    ));
  }
}

/** Adds newly discovered flowing variable and helper names from a pass accumulator into the `fv` AVL set. */
export function xaMflGrow(acc: unknown, fv: unknown): unknown {
  if ((acc === null)) {
    return fv;
  } else if ((stringp(head(acc)) && (xaSbHasP(head(acc), fv) === null))) {
    return xaMflGrow(tail(acc), xaAvlPut(head(acc), true, fv));
  } else {
    return xaMflGrow(tail(acc), fv);
  }
}

/** Filters the pass accumulator down to AST pair nodes proven to flow into macro expansions. */
export function xaMflNodes(acc: unknown, out: unknown): unknown {
  if ((acc === null)) {
    return out;
  } else if (pairp(head(acc))) {
    return xaMflNodes(tail(acc), cons(head(acc), out));
  } else {
    return xaMflNodes(tail(acc), out);
  }
}

/** Iterates `xa-mfl-pass` to a fixpoint over `fv`, returning `(flowing-names . template-nodes)` for the module. */
export function xaMflFix(specs: unknown, fv: unknown): unknown {
  const acc = xaMflPass(specs, fv, null);
  const nf = xaMflGrow(acc, fv);
  if (al_eq(nf, fv)) {
    return cons(fv, xaMflNodes(acc, null));
  } else {
    return xaMflFix(specs, nf);
  }
}

/** (flowing-names . template-nodes) of a module body (list of forms) */
export function xaMflModule(forms: unknown): unknown {
  const specs = xaMflSpecs(forms, null);
  if (al_truthy(xaMflHasMacroP(specs))) {
    return xaMflFix(specs, null);
  } else {
    return cons(null, null);
  }
}

/**
 * ---- scope-aware template walker ----
 * Recognizes 1-argument `unquote` or `unquote-splicing` template holes inside a quasiquote.
 */
export function xaMtpHoleP(x: unknown): unknown {
  return (
    pairp(x)
      ? (
        symbolp(head(x))
          ? (
            pairp(tail(x))
              ? (
                (tail(tail(x)) === null)
                  ? (() => {
                    const hn = stringDowncase(al_str(head(x)));
                    return (al_equal(hn, "unquote") || al_equal(hn, "unquote-splicing"));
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

/** Rewrites the expression inside a macro-template `,x` or `,@x` hole in the defining macro's lexical environment. */
export function xaMtpHole(x: unknown, mlex: unknown, env: unknown): unknown {
  return [head(x), xaModRwExpr(nth(1n, x), mlex, env)];
}

/** template data / unsupported shapes: nothing is renamed, only unquote holes are processed */
export function xaMtpOpaque(f: unknown, mlex: unknown, env: unknown): unknown {
  return xaModRwQqEval(f, 0n, mlex, env, null);
}

/**
 * Qualifies a free symbol inside a macro template while leaving unrecognized pre-qualified `other/name`
 * symbols untouched.
 */
export function xaMtpSym(s: unknown, sc: unknown, env: unknown): unknown {
  const nm = stringDowncase(al_str(s));
  const sl = xaModLastSlash(nm, 0n, -1n);
  if (((sl >= 0n) && ((sl <= 0n) || (xaSbHasP(al_sub(nm, 0n, sl), nth(5n, env)) === null)))) {
    return s;
  } else {
    return xaModRwSym(s, sc, null, env);
  }
}

/** Adds a parameter or binder symbol (ignoring `&rest` and holes) to the template walker's local scope set. */
export function xaMtpBind(x: unknown, sc: unknown): unknown {
  const s = ((pairp(x) && (xaMtpHoleP(x) === null)) ? head(x) : x);
  if ((symbolp(s) && (!(s === null)) && (!(al_equal(stringDowncase(al_str(s)), "&rest"))))) {
    return xaAvlPut(stringDowncase(al_str(s)), true, sc);
  } else {
    return sc;
  }
}

/** Reverses accumulated prefix elements onto a dotted or unquoted tail during template list rewriting. */
export function xaMtpRevOnto(acc: unknown, tail_2: unknown): unknown {
  if ((acc === null)) {
    return tail_2;
  } else {
    return xaMtpRevOnto(tail(acc), cons(head(acc), tail_2));
  }
}

/** Thin dispatch helper invoking `xa-mtp-expr-tp` on a template subform with the active type-parameter set. */
export function xaMtpSub(f: unknown, sc: unknown, mlex: unknown, env: unknown, tpset: unknown): unknown {
  return xaMtpExprTp(f, sc, mlex, env, tpset);
}

/** Rewrites a template list element-by-element while preserving improper tails and unquote-tail holes. */
export function xaMtpListLoop(xs: unknown, sc: unknown, mlex: unknown, env: unknown, tpset: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((pairp(xs) === null)) {
    return xaMtpRevOnto(acc, xs);
  } else if (al_truthy(xaMtpHoleP(xs))) {
    return xaMtpRevOnto(acc, xaMtpHole(xs, mlex, env));
  } else {
    return xaMtpListLoop(tail(xs), sc, mlex, env, tpset, cons(xaMtpSub(head(xs), sc, mlex, env, tpset), acc));
  }
}

/** Entry point rewriting all elements of a code list inside a macro quasiquote template. */
export function xaMtpList(xs: unknown, sc: unknown, mlex: unknown, env: unknown, tpset: unknown): unknown {
  return xaMtpListLoop(xs, sc, mlex, env, tpset, null);
}

/**
 * names a (proper) parameter / variable list binds; nil when the shape is not a plain list of symbols,
 * typed pairs (name type [default]) and unquote holes
 */
export function xaMtpParamsOk(ps: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else if ((pairp(ps) === null)) {
    return null;
  } else if (al_truthy(xaMtpHoleP(ps))) {
    return true;
  } else {
    const p = head(ps);
    if ((symbolp(p) ||
      al_truthy(xaMtpHoleP(p)) ||
      (pairp(p) &&
        (symbolp(head(p)) || al_truthy(xaMtpHoleP(head(p)))) &&
        pairp(tail(p)) &&
        al_truthy(xaProperListP(p)) &&
        (xaListLen(p) <= 3n)))) {
      return xaMtpParamsOk(tail(ps));
    } else {
      return null;
    }
  }
}

/**
 * Qualifies a non-hole type symbol inside a macro template while keeping `!T` unique annotations, `tpset` type
 * parameters, and unrecognized pre-qualified `other/T` symbols unprefixed.
 */
export function xaMtpTypeSym(s: unknown, tpset: unknown, env: unknown): unknown {
  const raw = al_str(s);
  if (((al_len(raw) > 0n) && al_equal(al_at(raw, 0n), 33n))) {
    return s;
  } else {
    const nm = stringDowncase(raw);
    const sl = xaModLastSlash(nm, 0n, -1n);
    if (((sl >= 0n) && ((sl <= 0n) || (xaSbHasP(al_sub(nm, 0n, sl), nth(5n, env)) === null)))) {
      return s;
    } else {
      return xaModRwSym(s, tpset, true, env);
    }
  }
}

/**
 * Explicit-stack evaluator qualifying compound template type annotations while routing unquote holes at any depth
 * through `xa-mtp-hole` in the macro's lexical environment.
 */
export function xaMtpTypeEval(texpr: unknown, tpset: unknown, mlex: unknown, env: unknown, kstk: unknown): unknown {
  if (al_truthy(xaMtpHoleP(texpr))) {
    return xaMtpTypeCont(xaMtpHole(texpr, mlex, env), tpset, mlex, env, kstk);
  } else if ((symbolp(texpr) && (!(texpr === null)))) {
    return xaMtpTypeCont(xaMtpTypeSym(texpr, tpset, env), tpset, mlex, env, kstk);
  } else if (pairp(texpr)) {
    return xaMtpTypeEval(head(texpr), tpset, mlex, env, cons([0n, null, tail(texpr)], kstk));
  } else {
    return xaMtpTypeCont(texpr, tpset, mlex, env, kstk);
  }
}

/** Continuation step of `xa-mtp-type-eval` rebuilding rewritten compound template type lists and unquote tails. */
export function xaMtpTypeCont(val: unknown, tpset: unknown, mlex: unknown, env: unknown, kstk: unknown): unknown {
  if ((kstk === null)) {
    return val;
  } else {
    const fr = head(kstk);
    const rem = tail(kstk);
    const ndone = cons(val, nth(1n, fr));
    const todo = nth(2n, fr);
    if ((todo === null)) {
      return xaMtpTypeCont(reverse(ndone), tpset, mlex, env, rem);
    } else if (al_truthy(xaMtpHoleP(todo))) {
      return xaMtpTypeCont(xaMtpRevOnto(ndone, xaMtpHole(todo, mlex, env)), tpset, mlex, env, rem);
    } else if ((pairp(todo) === null)) {
      return xaMtpTypeCont(xaMtpRevOnto(ndone, todo), tpset, mlex, env, rem);
    } else {
      return xaMtpTypeEval(head(todo), tpset, mlex, env, cons([0n, ndone, tail(todo)], rem));
    }
  }
}

/**
 * Rewrites a template type annotation recursively so unquote holes at any depth run in the macro's lexical
 * environment while non-hole type names are module-qualified with `tpset` left unprefixed.
 */
export function xaMtpType(texpr: unknown, tpset: unknown, mlex: unknown, env: unknown): unknown {
  return xaMtpTypeEval(texpr, tpset, mlex, env, null);
}

/** Collects literal parameter binders before any refinement is rewritten, leaving unquote holes opaque. */
export function xaMtpParamsScope(ps: unknown, sc: unknown): unknown {
  if (((pairp(ps) === null) || al_truthy(xaMtpHoleP(ps)))) {
    return sc;
  } else {
    return xaMtpParamsScope(tail(ps), xaMtpBind(head(ps), sc));
  }
}

/** Rewrites parameter type annotations and refinements using the full parameter scope for predicates. */
export function xaMtpParamsLoop(ps: unknown, sc: unknown, mlex: unknown, env: unknown, tpset: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else if ((pairp(ps) === null)) {
    return xaMtpRevOnto(acc, ps);
  } else if (al_truthy(xaMtpHoleP(ps))) {
    return xaMtpRevOnto(acc, xaMtpHole(ps, mlex, env));
  } else {
    const p = head(ps);
    return xaMtpParamsLoop(tail(ps), sc, mlex, env, tpset, cons(
      (al_truthy(xaMtpHoleP(p)) ? xaMtpHole(p, mlex, env) : (pairp(p) ? (() => {
        const pn = (al_truthy(xaMtpHoleP(head(p))) ? xaMtpHole(head(p), mlex, env) : head(p));
        if (pairp(tail(tail(p)))) {
          return [pn, xaMtpRtype(nth(1n, p), tpset, mlex, env, sc), xaMtpSub(nth(2n, p), sc, mlex, env, tpset)];
        } else {
          return [pn, xaMtpRtype(nth(1n, p), tpset, mlex, env, sc)];
        }
      })() : p)),
      acc
    ));
  }
}

/** Returns the rewritten binder list and its full lexical scope for the template's body and contracts. */
export function xaMtpParams(ps: unknown, sc: unknown, mlex: unknown, env: unknown, tpset: unknown): unknown {
  const psc = xaMtpParamsScope(ps, sc);
  return cons(xaMtpParamsLoop(ps, psc, mlex, env, tpset, null), psc);
}

/**
 * Rewrites a `(lambda params [-> ret] body...)` form inside a macro template with parameter scoping, falling back to
 * opaque on exotic shapes.
 */
export function xaMtpLambda(f: unknown, sc: unknown, mlex: unknown, env: unknown, tpset: unknown): unknown {
  if ((pairp(tail(f)) && al_truthy(xaMtpParamsOk(nth(1n, f))))) {
    const pr = xaMtpParams(nth(1n, f), sc, mlex, env, tpset);
    const rest = tail(tail(f));
    if (al_truthy(xaDefunHasRetP(rest))) {
      return cons(
        head(f),
        cons(
          head(pr),
          cons(
            sym("->"),
            cons(
              xaMtpRet(nth(1n, rest), tail(pr), mlex, env, tpset),
              xaMtpList(tail(tail(rest)), tail(pr), mlex, env, tpset)
            )
          )
        )
      );
    } else {
      return cons(head(f), cons(head(pr), xaMtpList(rest, tail(pr), mlex, env, tpset)));
    }
  } else {
    return xaMtpOpaque(f, mlex, env);
  }
}

/**
 * Validates a template def header: a symbol, a hole, or a generic `(name tp...)` whose head is a symbol or hole
 * and whose type parameters are plain symbols.
 */
export function xaMtpDefHdrOk(hdr: unknown): unknown {
  if (symbolp(hdr)) {
    return al_bool((!(hdr === null)));
  } else if (al_truthy(xaMtpHoleP(hdr))) {
    return true;
  } else if ((pairp(hdr) &&
    al_truthy(xaProperListP(hdr)) &&
    pairp(tail(hdr)) &&
    ((symbolp(head(hdr)) && (!(head(hdr) === null))) || al_truthy(xaMtpHoleP(head(hdr)))))) {
    return xaMtpSymsP(tail(hdr));
  } else {
    return null;
  }
}

/** Tests that every element of a proper list is a non-nil symbol (template generic type parameters). */
export function xaMtpSymsP(xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if ((symbolp(head(xs)) && (!(head(xs) === null)))) {
    return xaMtpSymsP(tail(xs));
  } else {
    return null;
  }
}

/**
 * Explicit-stack predicate detecting whether a template return-annotation subform mentions `result` outside
 * quoted data and unquote holes.
 */
export function xaMtpMentionsResultP(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const expr = head(stk);
    const rem = tail(stk);
    if (al_truthy(xaMtpHoleP(expr))) {
      return xaMtpMentionsResultP(rem);
    } else if (symbolp(expr)) {
      if (al_equal(stringDowncase(al_str(expr)), "result")) {
        return true;
      } else {
        return xaMtpMentionsResultP(rem);
      }
    } else if (pairp(expr)) {
      const hd = head(expr);
      if ((symbolp(hd) &&
        (al_equal(stringDowncase(al_str(hd)), "quote") || al_equal(al_str(hd), "__xa_vec_lit")))) {
        return xaMtpMentionsResultP(rem);
      } else {
        return xaMtpMentionsResultP(cons(head(expr), cons(tail(expr), rem)));
      }
    } else {
      return xaMtpMentionsResultP(rem);
    }
  }
}

/**
 * Mirrors `xa-mod-rw-ret-sig`: decides whether a 2-element `(T P)` template return spec is a refinement
 * `(Type (pred result ...))` rather than a generic type application, handling unquote holes cleanly. A compound
 * non-hole `T` (an inline spec, `(? spec)`) heads no type application, so a predicate-shaped `P` (a call form, a hole
 * or `result` unless a 0-arity type of that name hides it, `xa-ref-ret-pred-form-p`) makes it a refinement; tested
 * after the hole arm, an unquoted `P` left the module helper in `-> ((i64 p (pos-p p)) ,pred)` bare. Behind a hole `T`,
 * a call-form `P` is a refinement unless it reads as a type argument (`xa-mtp-type-call-p`), as alien-eval reads it:
 * `-> (,ty (pos-p x))` qualifies `m/pos-p`, while `(Box Result)`, `(i64 result ...)` or a record field item stay types
 * even though they mention `result`. A one-field `(record (:k T))` is no `(T pred)`: its field rewritten as a predicate,
 * `(:a Foo)` lost the module type. A bare `result` there is the predicate unless a type of that name can stand for it
 * (`xa-mod-ret-result-p`). Nor is a container whose element types reach a spec (`xa-mod-ctr-spec-p`), even when the spec
 * reads `result`: as a predicate, `-> (vec (i64 p (> p (len result))))` had its binder `p` qualified like a helper.
 */
export function xaMtpRetRefinedP(rawret: unknown, env: unknown, tpset: unknown): unknown {
  const t0 = head(rawret);
  const p0 = nth(1n, rawret);
  const resIsTp = (al_bool((!(tpset === null))) && al_bool((!(xaSbHasP("result", tpset) === null))));
  const mentRes = ((resIsTp === null) ? xaMtpMentionsResultP([p0]) : null);
  if ((pairp(t0) && (xaMtpHoleP(t0) === null))) {
    return xaRefRetPredFormP(p0, xaModResultTn(env), tpset);
  } else if (al_truthy(xaModRetResultP(t0, p0, env, tpset))) {
    return true;
  } else if (al_truthy(xaMtpHoleP(p0))) {
    return null;
  } else if ((pairp(p0) === null)) {
    return null;
  } else if (al_truthy(xaMtpHoleP(t0))) {
    return al_or(
      xaRetPredHeadCtxP(p0, [sym("env"), env]),
      () => al_bool((xaMtpTypeCallP(p0, env, tpset) === null))
    );
  } else if (symbolp(t0)) {
    const ts = stringDowncase(al_str(t0));
    if (al_truthy(xaStrIn(ts, "values", "fn", "struct", "?", "tuple", "record", "!record"))) {
      return null;
    } else if ((al_equal(xaModTypeArity(t0, env), 1n) && (mentRes === null))) {
      return null;
    } else if (((al_equal(ts, "list") ||
        al_equal(ts, "vec") ||
        al_equal(ts, "pvec") ||
        al_equal(ts, "!vec") ||
        al_equal(ts, "future") ||
        al_equal(ts, "pid")) &&
      (mentRes === null) &&
      (xaRetPredHeadCtxP(p0, [sym("env"), env]) === null))) {
      return null;
    } else if (al_truthy(xaModCtrSpecP(rawret, tpset, env))) {
      return null;
    } else {
      return true;
    }
  } else {
    return true;
  }
}

/**
 * True when the call form `p0` behind a hole return head `(,ty p0)` reads as a type argument, so `(,ty p0)` is the
 * type application it spells: its head is no symbol (a hole included), an `(or ...)` the predicate test declined (a
 * union of types), a builtin or `!` unique type name, `record`, a keyword (a `(:k T)` field item of `,ty` = `record`),
 * a quoted singleton, a type parameter, or a type the module sees.
 */
export function xaMtpTypeCallP(p0: unknown, env: unknown, tpset: unknown): unknown {
  const h = head(p0);
  return (
    (symbolp(h) === null)
      ? true
      : (
        (h === null)
          ? true
          : al_or(
            xaRetPredHeadSymP(h),
            () => al_or(
              xaSymBangP(h),
              () => al_or(
                xaPrimTypeNameP(stringDowncase(al_str(h))),
                () => al_or(
                  xaStrIn(stringDowncase(al_str(h)), "quote", "opt", "record"),
                  () => (
                    al_bool((!(xaRecKwName(h) === null))) ||
                    (
                      al_bool((!(xaSbHasP(stringDowncase(al_str(h)), tpset) === null))) ||
                      al_bool((!(xaModTypeArity(h, env) === null)))
                    )
                  )
                )
              )
            )
          )
      )
  );
}

/**
 * Rewrites a template def's `->` return spec: a hole in the macro's lexical environment, a refinement as a
 * rewritten type plus a predicate scoped over params and `result`, otherwise a rewritten compound type. The type
 * heading a refinement goes through `xa-mtp-rtype` with that scope as well: rewritten as a plain type, the module
 * helper in `-> ((i64 p (pos-p p)) (< result 10))` stayed bare and called a top-level `pos-p` at the use site. So
 * does every type after a hole head, `(,ty T ...)` (`xa-mtp-rtype`), which `,ty` may make the `(? T)`, `(values T ...)`
 * or `(record ...)` wrapper a spec is read through: `-> (,ty (i64 p (pos-p p)))` left `pos-p` bare for `,ty` = `?`.
 */
export function xaMtpRet(rawret: unknown, sc: unknown, mlex: unknown, env: unknown, tpset: unknown): unknown {
  const two = (
    pairp(rawret)
      ? (
        al_truthy(xaProperListP(rawret))
          ? (pairp(tail(rawret)) && al_bool((tail(tail(rawret)) === null)))
          : null
      )
      : null
  );
  const rsc = xaAvlPut("result", true, sc);
  if (al_truthy(xaMtpHoleP(rawret))) {
    return xaMtpHole(rawret, mlex, env);
  } else if ((al_truthy(two) && al_truthy(xaMtpRetRefinedP(rawret, env, tpset)))) {
    return [
      xaMtpRtype(head(rawret), tpset, mlex, env, rsc),
      xaMtpExprTp(nth(1n, rawret), rsc, mlex, env, tpset)
    ];
  } else {
    return xaMtpRtype(rawret, tpset, mlex, env, rsc);
  }
}

/**
 * Rewrites leading `requires`/`ensures`/`decreases` clauses of a template `def` body (putting `result` in scope
 * only inside `ensures`), then rewrites the remaining body forms without `result` in scope.
 */
export function xaMtpContractsBody(xs: unknown, sc: unknown, mlex: unknown, env: unknown, tpset: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((pairp(xs) === null)) {
    return xaMtpRevOnto(acc, xs);
  } else if (al_truthy(xaMtpHoleP(xs))) {
    return xaMtpRevOnto(acc, xaMtpHole(xs, mlex, env));
  } else {
    const f = head(xs);
    if (al_truthy(xaMtpHoleP(f))) {
      return xaMtpContractsBody(tail(xs), sc, mlex, env, tpset, cons(xaMtpHole(f, mlex, env), acc));
    } else if (((!(tail(xs) === null)) && pairp(f) && symbolp(head(f)))) {
      const hn = stringDowncase(al_str(head(f)));
      if (al_equal(hn, "ensures")) {
        return xaMtpContractsBody(tail(xs), sc, mlex, env, tpset, cons(cons(head(f), xaMtpList(tail(f), xaAvlPut("result", true, sc), mlex, env, tpset)), acc));
      } else if ((al_equal(hn, "requires") || al_equal(hn, "decreases"))) {
        return xaMtpContractsBody(tail(xs), sc, mlex, env, tpset, cons(cons(head(f), xaMtpList(tail(f), sc, mlex, env, tpset)), acc));
      } else {
        return xaMtpListLoop(xs, sc, mlex, env, tpset, acc);
      }
    } else {
      return xaMtpListLoop(xs, sc, mlex, env, tpset, acc);
    }
  }
}

/**
 * (def name params [-> ret] [caps] body...) emitted by a template, with a plain, hole, or generic `(name tp...)`
 * header (a nested `defmacro` keeps its plain body): the name belongs to the use site, params scope contracts and
 * body (`result` only in return refinements and `ensures`), and parameter/return/body types thread `tpset`.
 */
export function xaMtpDef(f: unknown, sc: unknown, mlex: unknown, env: unknown, tpset: unknown): unknown {
  const hdr = (pairp(tail(f)) ? nth(1n, f) : null);
  const shapeOk = (
    pairp(tail(f))
      ? (
        pairp(tail(tail(f)))
          ? (
            al_truthy(xaMtpDefHdrOk(hdr))
              ? (
                al_truthy((
                  symbolp(hdr)
                    ? true
                    : al_or(
                      xaMtpHoleP(hdr),
                      () => al_bool((al_equal(stringDowncase(al_str(head(f))), "defmacro") === null))
                    )
                ))
                  ? xaMtpParamsOk(nth(2n, f))
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
  const isdm = al_equal(stringDowncase(al_str(head(f))), "defmacro");
  const sig = ((shapeOk === null) ? null : (al_truthy(isdm) ? [null, null, null, null, tail(tail(tail(f)))] : xaSplitDefunSig(tail(tail(tail(f))))));
  if (al_truthy(shapeOk)) {
    const genp = (pairp(hdr) && al_bool((xaMtpHoleP(hdr) === null)));
    const tpset1 = (al_truthy(genp) ? xaStrListToAvl(xaMtpTparamNames(tail(hdr), null), tpset) : tpset);
    const pr = xaMtpParams(nth(2n, f), sc, mlex, env, tpset1);
    const bsc = tail(pr);
    const nhdr = (al_truthy(xaMtpHoleP(hdr)) ? xaMtpHole(hdr, mlex, env) : ((al_truthy(genp) && al_truthy(xaMtpHoleP(head(hdr)))) ? cons(xaMtpHole(head(hdr), mlex, env), tail(hdr)) : hdr));
    const nret = (al_truthy(nth(0n, sig)) ? xaMtpRet(nth(1n, sig), bsc, mlex, env, tpset1) : null);
    const nbody = (
      al_truthy(isdm)
        ? xaMtpList(nth(4n, sig), bsc, mlex, env, tpset1)
        : xaMtpContractsBody(nth(4n, sig), bsc, mlex, env, tpset1, null)
    );
    const withcap = (al_truthy(nth(2n, sig)) ? cons(xaMtpOpaque(nth(3n, sig), mlex, env), nbody) : nbody);
    return cons(
      head(f),
      cons(
        nhdr,
        cons(head(pr), (al_truthy(nth(0n, sig)) ? cons(sym("->"), cons(nret, withcap)) : withcap))
      )
    );
  } else {
    return xaMtpOpaque(f, mlex, env);
  }
}

/** Lowercase names of a template def's generic type parameter symbols. */
export function xaMtpTparamNames(tps: unknown, acc: unknown): unknown {
  if ((tps === null)) {
    return reverse(acc);
  } else {
    return xaMtpTparamNames(tail(tps), cons(stringDowncase(al_str(head(tps))), acc));
  }
}

/**
 * Validates that a template `let`/`let*`/`par-let` binding list has recognizable binder shapes before
 * scope-aware rewriting.
 */
export function xaMtpBndsOk(bnds: unknown): unknown {
  if ((bnds === null)) {
    return true;
  } else if ((pairp(bnds) === null)) {
    return null;
  } else {
    const b = head(bnds);
    if (((symbolp(b) && (!(b === null))) ||
      al_truthy(xaMtpHoleP(b)) ||
      (pairp(b) &&
        al_truthy(xaProperListP(b)) &&
        pairp(tail(b)) &&
        (tail(tail(b)) === null) &&
        (symbolp(head(b)) ||
          al_truthy(xaMtpHoleP(head(b))) ||
          (pairp(head(b)) &&
            (symbolp(head(head(b))) || al_truthy(xaMtpHoleP(head(head(b))))) &&
            pairp(tail(head(b))) &&
            (tail(tail(head(b))) === null)))))) {
      return xaMtpBndsOk(tail(bnds));
    } else {
      return null;
    }
  }
}

/**
 * rewrite the inits of a let-style binding list; returns (rewritten-bindings . scope-for-body). A typed binder's spec
 * sees the binder itself as well (`xa-mod-rw-bnd-pair`).
 */
export function xaMtpBndsLoop(bnds: unknown, sc: unknown, isstar: unknown, nsc: unknown, mlex: unknown, env: unknown, tpset: unknown, acc: unknown): unknown {
  if ((pairp(bnds) === null)) {
    return cons(reverse(acc), nsc);
  } else {
    const b = head(bnds);
    if (al_truthy(xaMtpHoleP(b))) {
      return xaMtpBndsLoop(tail(bnds), sc, isstar, nsc, mlex, env, tpset, cons(xaMtpHole(b, mlex, env), acc));
    } else if (pairp(b)) {
      const lhs = head(b);
      const init = xaMtpSub(nth(1n, b), (al_truthy(isstar) ? nsc : sc), mlex, env, tpset);
      const nlhs = (al_truthy(xaMtpHoleP(lhs)) ? xaMtpHole(lhs, mlex, env) : (pairp(lhs) ? [
        (al_truthy(xaMtpHoleP(head(lhs))) ? xaMtpHole(head(lhs), mlex, env) : head(lhs)),
        xaMtpRtype(nth(1n, lhs), tpset, mlex, env, xaMtpBind(lhs, (al_truthy(isstar) ? nsc : sc)))
      ] : lhs));
      return xaMtpBndsLoop(tail(bnds), sc, isstar, xaMtpBind(lhs, nsc), mlex, env, tpset, cons([nlhs, init], acc));
    } else {
      return xaMtpBndsLoop(tail(bnds), sc, isstar, xaMtpBind(b, nsc), mlex, env, tpset, cons(b, acc));
    }
  }
}

/**
 * Rewrites a template `let`/`let*`/`par-let` with proper parallel/sequential scoping, falling back to
 * opaque on exotic shapes.
 */
export function xaMtpLet(f: unknown, sc: unknown, mlex: unknown, env: unknown, tpset: unknown): unknown {
  const bnds = nth(1n, f);
  if ((pairp(tail(f)) === null)) {
    return xaMtpOpaque(f, mlex, env);
  } else if (al_truthy(xaMtpHoleP(bnds))) {
    return cons(head(f), cons(xaMtpHole(bnds, mlex, env), xaMtpList(tail(tail(f)), sc, mlex, env, tpset)));
  } else if (al_truthy(xaMtpBndsOk(bnds))) {
    const isstar = al_equal(stringDowncase(al_str(head(f))), "let*");
    const br = xaMtpBndsLoop(bnds, sc, isstar, sc, mlex, env, tpset, null);
    return cons(head(f), cons(head(br), xaMtpList(tail(tail(f)), tail(br), mlex, env, tpset)));
  } else {
    return xaMtpOpaque(f, mlex, env);
  }
}

/** Rewrites a template `bind`/`mv-let` form, qualifying the producer in outer scope and body in extended binder scope. */
export function xaMtpBindForm(f: unknown, sc: unknown, mlex: unknown, env: unknown, tpset: unknown): unknown {
  if ((pairp(tail(f)) && pairp(tail(tail(f))) && al_truthy(xaMtpParamsOk(nth(1n, f))))) {
    const pr = xaMtpParams(nth(1n, f), sc, mlex, env, tpset);
    return cons(
      head(f),
      cons(
        head(pr),
        cons(
          xaMtpSub(nth(2n, f), sc, mlex, env, tpset),
          xaMtpList(tail(tail(tail(f))), tail(pr), mlex, env, tpset)
        )
      )
    );
  } else {
    return xaMtpOpaque(f, mlex, env);
  }
}

/** Rewrites all `cond` clauses inside a macro template while preserving unquote-hole clauses and dotted tails. */
export function xaMtpCondCls(cls: unknown, sc: unknown, mlex: unknown, env: unknown, tpset: unknown, acc: unknown): unknown {
  if ((cls === null)) {
    return reverse(acc);
  } else if ((pairp(cls) === null)) {
    return xaMtpRevOnto(acc, cls);
  } else if (al_truthy(xaMtpHoleP(cls))) {
    return xaMtpRevOnto(acc, xaMtpHole(cls, mlex, env));
  } else {
    const cl = head(cls);
    return xaMtpCondCls(tail(cls), sc, mlex, env, tpset, cons(
      (al_truthy(xaMtpHoleP(cl)) ? xaMtpHole(cl, mlex, env) : xaMtpList(cl, sc, mlex, env, tpset)),
      acc
    ));
  }
}

/** Rewrites `case` clause bodies inside a macro template while keeping key datums opaque (only expanding unquote holes). */
export function xaMtpCaseCls(cls: unknown, sc: unknown, mlex: unknown, env: unknown, tpset: unknown, acc: unknown): unknown {
  if ((cls === null)) {
    return reverse(acc);
  } else if ((pairp(cls) === null)) {
    return xaMtpRevOnto(acc, cls);
  } else if (al_truthy(xaMtpHoleP(cls))) {
    return xaMtpRevOnto(acc, xaMtpHole(cls, mlex, env));
  } else {
    const cl = head(cls);
    return xaMtpCaseCls(tail(cls), sc, mlex, env, tpset, cons(
      (al_truthy(xaMtpHoleP(cl)) ? xaMtpHole(cl, mlex, env) : (pairp(cl) ? cons(xaMtpOpaque(head(cl), mlex, env), xaMtpList(tail(cl), sc, mlex, env, tpset)) : cl)),
      acc
    ));
  }
}

/** Explicit-stack check detecting whether a template match pattern contains any `,` or `,@` unquote holes. */
export function xaMtpPatHasHole(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else if (al_truthy(xaMtpHoleP(head(stk)))) {
    return true;
  } else if (pairp(head(stk))) {
    return xaMtpPatHasHole(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))));
  } else {
    return xaMtpPatHasHole(tail(stk));
  }
}

/**
 * Variables an opaque (hole-carrying) pattern may bind: every binder symbol (including record pun `(:k)` and
 * `(: pat T)` / `(:k :opt pat [dflt])`) except list heads, quoted data, `_`, `t`, and `nil`.
 */
export function xaMtpPatSyms(stk: unknown, sc: unknown): unknown {
  if ((stk === null)) {
    return sc;
  } else if (symbolp(head(stk))) {
    const s = stringDowncase(al_str(head(stk)));
    if (((head(stk) === null) || al_equal(s, "_") || al_equal(s, "t"))) {
      return xaMtpPatSyms(tail(stk), sc);
    } else {
      return xaMtpPatSyms(tail(stk), xaAvlPut(s, true, sc));
    }
  } else if (pairp(head(stk))) {
    const p = head(stk);
    const rem = tail(stk);
    if ((symbolp(head(p)) && (!(head(p) === null)))) {
      const hs = stringDowncase(al_str(head(p)));
      if ((al_equal(hs, "quote") || al_equal(hs, "__xa_vec_lit"))) {
        return xaMtpPatSyms(rem, sc);
      } else if ((al_equal(hs, ":") && pairp(tail(p)))) {
        return xaMtpPatSyms(cons(head(tail(p)), rem), sc);
      } else if (((al_len(hs) > 1n) && al_equal(al_at(hs, 0n), 58n))) {
        if ((tail(p) === null)) {
          const pun = al_sub(hs, 1n, al_len(hs));
          if ((al_equal(pun, "_") || al_equal(pun, "t") || al_equal(pun, "nil"))) {
            return xaMtpPatSyms(rem, sc);
          } else {
            return xaMtpPatSyms(rem, xaAvlPut(pun, true, sc));
          }
        } else if ((pairp(tail(p)) &&
          symbolp(head(tail(p))) &&
          al_equal(stringDowncase(al_str(head(tail(p)))), ":opt") &&
          pairp(tail(tail(p))))) {
          return xaMtpPatSyms(cons(head(tail(tail(p))), rem), sc);
        } else {
          return xaMtpPatSyms(cons(tail(p), rem), sc);
        }
      } else {
        return xaMtpPatSyms(cons(tail(p), rem), sc);
      }
    } else {
      return xaMtpPatSyms(cons(head(p), cons(tail(p), rem)), sc);
    }
  } else {
    return xaMtpPatSyms(tail(stk), sc);
  }
}

/** Rewrites `match`/`recv-match` clauses in a macro template with pattern-bound variables shadowing module bindings. */
export function xaMtpMatchCls(cls: unknown, isrecv: unknown, sc: unknown, mlex: unknown, env: unknown, tpset: unknown, acc: unknown): unknown {
  if ((cls === null)) {
    return reverse(acc);
  } else if ((pairp(cls) === null)) {
    return xaMtpRevOnto(acc, cls);
  } else if (al_truthy(xaMtpHoleP(cls))) {
    return xaMtpRevOnto(acc, xaMtpHole(cls, mlex, env));
  } else {
    const cl = head(cls);
    return xaMtpMatchCls(tail(cls), isrecv, sc, mlex, env, tpset, cons(
      (al_truthy(xaMtpHoleP(cl)) ? xaMtpHole(cl, mlex, env) : ((pairp(cl) === null) ? cl : ((al_truthy(isrecv) &&
        pairp(head(cl)) &&
        symbolp(head(head(cl))) &&
        al_equal(stringDowncase(al_str(head(head(cl)))), ":after") &&
        pairp(tail(head(cl)))) ? cons(
        [head(head(cl)), xaMtpSub(nth(1n, head(cl)), sc, mlex, env, tpset)],
        xaMtpList(tail(cl), sc, mlex, env, tpset)
      ) : (al_truthy(xaMtpPatHasHole([head(cl)])) ? cons(
        xaMtpOpaque(head(cl), mlex, env),
        xaMtpList(tail(cl), xaMtpPatSyms([head(cl)], sc), mlex, env, tpset)
      ) : (() => {
        const pr = xaModPatEval(head(cl), null, env, sc, null);
        return cons(head(pr), xaMtpList(tail(cl), tail(pr), mlex, env, tpset));
      })())))),
      acc
    ));
  }
}

/** Qualifies a macro-template call head, rewriting unshadowed control/effectful builtins to unshadowable `__xa_b_*` aliases. */
export function xaMtpCallHead(s: unknown, sc: unknown, env: unknown): unknown {
  const r = xaMtpSym(s, sc, env);
  if ((symbolp(r) && al_eq(r, s) && (!(s === null)))) {
    const nm = stringDowncase(al_str(s));
    if (((xaSbHasP(nm, sc) === null) && al_truthy(xaMtpShieldedBiP(nm)))) {
      return stringToSymbol(("__xa_b_" + nm));
    } else {
      return r;
    }
  } else {
    return r;
  }
}

/** Rewrites a template `if-some` or `when-some` form with sequential binder scoping over `then`/body only (not `else`). */
export function xaMtpSomeForm(f: unknown, isIf: unknown, sc: unknown, mlex: unknown, env: unknown, tpset: unknown): unknown {
  if ((pairp(tail(f)) === null)) {
    return xaMtpOpaque(f, mlex, env);
  } else {
    const spec = nth(1n, f);
    const rest = tail(tail(f));
    if (al_truthy(xaMtpHoleP(spec))) {
      return cons(head(f), cons(xaMtpHole(spec, mlex, env), xaMtpList(rest, sc, mlex, env, tpset)));
    } else if ((pairp(spec) &&
      (symbolp(head(spec)) || al_truthy(xaMtpHoleP(head(spec)))) &&
      al_truthy(xaProperListP(spec)) &&
      al_equal(xaListLen(spec), 2n))) {
      const br = xaMtpBndsLoop([spec], sc, true, sc, mlex, env, tpset, null);
      const nspec = head(head(br));
      const bsc = tail(br);
      if ((al_truthy(isIf) && pairp(rest))) {
        return cons(
          head(f),
          cons(
            nspec,
            cons(xaMtpSub(head(rest), bsc, mlex, env, tpset), xaMtpList(tail(rest), sc, mlex, env, tpset))
          )
        );
      } else {
        return cons(head(f), cons(nspec, xaMtpList(rest, bsc, mlex, env, tpset)));
      }
    } else if ((pairp(spec) && al_truthy(xaMtpBndsOk(spec)))) {
      const br = xaMtpBndsLoop(spec, sc, true, sc, mlex, env, tpset, null);
      const bsc = tail(br);
      if ((al_truthy(isIf) && pairp(rest))) {
        return cons(
          head(f),
          cons(
            head(br),
            cons(xaMtpSub(head(rest), bsc, mlex, env, tpset), xaMtpList(tail(rest), sc, mlex, env, tpset))
          )
        );
      } else {
        return cons(head(f), cons(head(br), xaMtpList(rest, bsc, mlex, env, tpset)));
      }
    } else {
      return xaMtpOpaque(f, mlex, env);
    }
  }
}

/** Rewrites a template `if-match` or `when-match` form, scoping pattern binders over `then`/body only (not `else`). */
export function xaMtpIfmatchForm(f: unknown, isIf: unknown, sc: unknown, mlex: unknown, env: unknown, tpset: unknown): unknown {
  if (((pairp(tail(f)) === null) || (pairp(tail(tail(f))) === null))) {
    return xaMtpOpaque(f, mlex, env);
  } else {
    const pat = nth(1n, f);
    const nscrut = xaMtpSub(nth(2n, f), sc, mlex, env, tpset);
    const rest = tail(tail(tail(f)));
    const pr = (
      al_truthy(xaMtpPatHasHole([pat]))
        ? cons(xaMtpOpaque(pat, mlex, env), xaMtpPatSyms([pat], sc))
        : xaModPatEval(pat, null, env, sc, null)
    );
    const npat = head(pr);
    const psc = tail(pr);
    if ((al_truthy(isIf) && pairp(rest))) {
      return cons(
        head(f),
        cons(
          npat,
          cons(
            nscrut,
            cons(xaMtpSub(head(rest), psc, mlex, env, tpset), xaMtpList(tail(rest), sc, mlex, env, tpset))
          )
        )
      );
    } else {
      return cons(head(f), cons(npat, cons(nscrut, xaMtpList(rest, psc, mlex, env, tpset))));
    }
  }
}

/**
 * Core scope-aware macro-template walker qualifying free module symbols while threading `tpset` into nested
 * type annotations and leaving binders, quotes, and decls intact.
 */
export function xaMtpExprTp(f: unknown, sc: unknown, mlex: unknown, env: unknown, tpset: unknown): unknown {
  if ((pairp(f) === null)) {
    if ((symbolp(f) && (!(f === null)))) {
      return xaMtpSym(f, sc, env);
    } else {
      return f;
    }
  } else if (al_truthy(xaMtpHoleP(f))) {
    return xaMtpHole(f, mlex, env);
  } else if ((xaProperListP(f) === null)) {
    return xaMtpOpaque(f, mlex, env);
  } else if ((symbolp(head(f)) === null)) {
    return xaMtpList(f, sc, mlex, env, tpset);
  } else {
    const hn = stringDowncase(al_str(head(f)));
    if ((al_equal(hn, "quote") ||
      al_equal(hn, "__xa_vec_lit") ||
      al_equal(hn, "quasiquote") ||
      al_equal(hn, "unquote") ||
      al_equal(hn, "unquote-splicing") ||
      al_equal(hn, "struct") ||
      al_equal(hn, "defstruct") ||
      al_equal(hn, "data") ||
      al_equal(hn, "type") ||
      al_equal(hn, "module") ||
      al_equal(hn, "import") ||
      al_equal(hn, "export"))) {
      return xaMtpOpaque(f, mlex, env);
    } else if ((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let"))) {
      return xaMtpLet(f, sc, mlex, env, tpset);
    } else if (al_equal(hn, "lambda")) {
      return xaMtpLambda(f, sc, mlex, env, tpset);
    } else if ((al_equal(hn, "bind") || al_equal(hn, "mv-let"))) {
      return xaMtpBindForm(f, sc, mlex, env, tpset);
    } else if ((al_equal(hn, "if-some") || al_equal(hn, "when-some"))) {
      return xaMtpSomeForm(f, al_equal(hn, "if-some"), sc, mlex, env, tpset);
    } else if ((al_equal(hn, "if-match") || al_equal(hn, "when-match"))) {
      return xaMtpIfmatchForm(f, al_equal(hn, "if-match"), sc, mlex, env, tpset);
    } else if ((al_equal(hn, "def") ||
      al_equal(hn, "defun") ||
      al_equal(hn, "def-") ||
      al_equal(hn, "defun-local") ||
      al_equal(hn, "defmacro"))) {
      return xaMtpDef(f, sc, mlex, env, tpset);
    } else if (al_equal(hn, "cond")) {
      return cons(head(f), xaMtpCondCls(tail(f), sc, mlex, env, tpset, null));
    } else if (al_equal(hn, "case")) {
      if (pairp(tail(f))) {
        return cons(
          head(f),
          cons(
            xaMtpSub(nth(1n, f), sc, mlex, env, tpset),
            xaMtpCaseCls(tail(tail(f)), sc, mlex, env, tpset, null)
          )
        );
      } else {
        return f;
      }
    } else if (al_equal(hn, "match")) {
      if (pairp(tail(f))) {
        return cons(
          head(f),
          cons(
            xaMtpSub(nth(1n, f), sc, mlex, env, tpset),
            xaMtpMatchCls(tail(tail(f)), null, sc, mlex, env, tpset, null)
          )
        );
      } else {
        return f;
      }
    } else if (al_equal(hn, "recv-match")) {
      return cons(head(f), xaMtpMatchCls(tail(f), true, sc, mlex, env, tpset, null));
    } else if ((al_equal(hn, "if") ||
      al_equal(hn, "and") ||
      al_equal(hn, "or") ||
      al_equal(hn, "progn") ||
      al_equal(hn, "__xa_while") ||
      al_equal(hn, "catch-return") ||
      al_equal(hn, "return-val") ||
      al_equal(hn, "values") ||
      al_equal(hn, "with-arena") ||
      al_equal(hn, "future") ||
      al_equal(hn, "->>"))) {
      return cons(head(f), xaMtpList(tail(f), sc, mlex, env, tpset));
    } else {
      return cons(xaMtpCallHead(head(f), sc, env), xaMtpList(tail(f), sc, mlex, env, tpset));
    }
  }
}

/** Entry point for scope-aware macro-template expression walking with an initially empty type-parameter set. */
export function xaMtpExpr(f: unknown, sc: unknown, mlex: unknown, env: unknown): unknown {
  return xaMtpExprTp(f, sc, mlex, env, null);
}

/** names a template defines itself (def/defun/defmacro heads at any depth): they belong to the use site */
export function xaMtpDefNames(stk: unknown, sc: unknown): unknown {
  if ((stk === null)) {
    return sc;
  } else if ((pairp(head(stk)) === null)) {
    return xaMtpDefNames(tail(stk), sc);
  } else {
    const x = head(stk);
    const hd = head(x);
    const hn = (symbolp(hd) ? stringDowncase(al_str(hd)) : "");
    const sc2 = (
      ((al_equal(hn, "def") ||
          al_equal(hn, "defun") ||
          al_equal(hn, "def-") ||
          al_equal(hn, "defun-local") ||
          al_equal(hn, "defmacro")) &&
        pairp(tail(x)) &&
        (!(xaDefHdrName(nth(1n, x)) === null)))
        ? xaAvlPut(stringDowncase(al_str(xaDefHdrName(nth(1n, x)))), true, sc)
        : sc
    );
    return xaMtpDefNames(cons(head(x), cons(tail(x), tail(stk))), sc2);
  }
}

/**
 * Entry point for template hygiene rewriting; pre-seeds scope with names defined by the template so they
 * stay use-site local.
 */
export function xaModTplRoot(form: unknown, mlex: unknown, env: unknown): unknown {
  return xaMtpExpr(form, xaMtpDefNames([form], null), mlex, env);
}

/**
 * Element-by-element quasiquote rewriter for `__xa_vec_lit` bodies so literal `unquote`/`quasiquote` symbols
 * inside vectors never hijack the tail spine.
 */
export function xaModRwQqVec(xs: unknown, depth: unknown, lex: unknown, env: unknown, kstk: unknown): unknown {
  if ((pairp(xs) === null)) {
    return xaModRwQqCont(xs, lex, env, kstk);
  } else {
    return xaModRwQqEval(head(xs), depth, lex, env, cons([3n, tail(xs), depth], kstk));
  }
}

/**
 * Explicit-stack quasiquote rewriter for non-template data: leaves template structure untouched and
 * qualifies depth-0 unquotes.
 */
export function xaModRwQqEval(form: unknown, depth: unknown, lex: unknown, env: unknown, kstk: unknown): unknown {
  if ((pairp(form) === null)) {
    return xaModRwQqCont(form, lex, env, kstk);
  } else {
    const hd = head(form);
    const tl = tail(form);
    if ((symbolp(hd) && al_equal(stringDowncase(al_str(hd)), "__xa_vec_lit"))) {
      return xaModRwQqVec(tl, depth, lex, env, cons([1n, hd], kstk));
    } else if ((symbolp(hd) &&
      (al_equal(stringDowncase(al_str(hd)), "unquote") ||
        al_equal(stringDowncase(al_str(hd)), "unquote-splicing")) &&
      pairp(tl) &&
      (tail(tl) === null))) {
      if (al_equal(depth, 0n)) {
        return xaModRwQqCont([hd, xaModRwExpr(head(tl), lex, env)], lex, env, kstk);
      } else {
        return xaModRwQqEval(head(tl), (depth - 1n), lex, env, cons([2n, hd], kstk));
      }
    } else if ((symbolp(hd) &&
      al_equal(stringDowncase(al_str(hd)), "quasiquote") &&
      pairp(tl) &&
      (tail(tl) === null))) {
      return xaModRwQqEval(head(tl), (depth + 1n), lex, env, cons([2n, hd], kstk));
    } else {
      return xaModRwQqEval(hd, depth, lex, env, cons([0n, tl, depth], kstk));
    }
  }
}

/** Continuation step of `xa-mod-rw-qq-eval` rebuilding rewritten quasiquote cons trees and nested unquote wrappers. */
export function xaModRwQqCont(val: unknown, lex: unknown, env: unknown, kstk: unknown): unknown {
  if ((kstk === null)) {
    return val;
  } else {
    const fr = head(kstk);
    const rem = tail(kstk);
    const kind = head(fr);
    if (al_equal(kind, 0n)) {
      return xaModRwQqEval(nth(1n, fr), nth(2n, fr), lex, env, cons([1n, val], rem));
    } else if (al_equal(kind, 1n)) {
      return xaModRwQqCont(cons(nth(1n, fr), val), lex, env, rem);
    } else if (al_equal(kind, 3n)) {
      return xaModRwQqVec(nth(1n, fr), nth(2n, fr), lex, env, cons([1n, val], rem));
    } else {
      return xaModRwQqCont([nth(1n, fr), val], lex, env, rem);
    }
  }
}

/**
 * macro-time code (a defmacro body, a macro-time helper copy) calls a flowing module helper through its
 * macro-time copy `<mod>/__xa_mh_<name>`; the helper's own run-time definition is never altered
 */
export function xaModRwCsym(s: unknown, lex: unknown, env: unknown, callp: unknown): unknown {
  const r = xaModRwSym(s, lex, null, env);
  if ((al_truthy(callp) &&
    (!(nth(7n, env) === null)) &&
    (!(nth(0n, env) === null)) &&
    symbolp(s) &&
    (!(s === null)) &&
    (!(nth(10n, env) === null)))) {
    const nm = stringDowncase(al_str(s));
    if (((xaSbHasP(nm, lex) === null) &&
      (!(xaSbHasP(nm, nth(10n, env)) === null)) &&
      al_equal(stringDowncase(al_str(r)), (nth(0n, env) + ("/" + nm))))) {
      return stringToSymbol((nth(0n, env) + ("/__xa_mh_" + nm)));
    } else {
      return r;
    }
  } else {
    return r;
  }
}

/**
 * Main explicit-stack module-expression rewriter resolving imports, aliases, local defs, and hygienic
 * macro-time templates.
 */
export function xaModRwExprEval(expr: unknown, lex: unknown, env: unknown, kstk: unknown): unknown {
  if ((pairp(expr) === null)) {
    if (symbolp(expr)) {
      return xaModRwExprCont(xaModRwCsym(expr, lex, env, true), lex, env, kstk);
    } else {
      return xaModRwExprCont(expr, lex, env, kstk);
    }
  } else if ((xaModProperListP(tail(expr)) === null)) {
    return xaModRwExprCont(expr, lex, env, kstk);
  } else {
    const hd = head(expr);
    const args = tail(expr);
    if ((symbolp(hd) === null)) {
      return xaModRwExprList(expr, lex, env, kstk);
    } else {
      const hn = stringDowncase(al_str(hd));
      if (al_truthy(xaStrIn(hn, "if-some", "when-some", "if-match", "when-match"))) {
        return xaModRwExprCont(xaModRwBform(hd, hn, args, lex, env), lex, env, kstk);
      } else if ((al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit"))) {
        return xaModRwExprCont((
          (al_equal(hn, "quote") &&
            (!(nth(7n, env) === null)) &&
            pairp(args) &&
            al_truthy(xaMflMemq(expr, nth(8n, env))))
            ? [hd, xaMtpSym(head(args), null, env)]
            : expr
        ), lex, env, kstk);
      } else if (al_equal(hn, "quasiquote")) {
        if ((pairp(args) && (tail(args) === null))) {
          return xaModRwExprCont([
            hd,
            (
              ((!(nth(7n, env) === null)) && al_truthy(xaMflMemq(expr, nth(8n, env))))
                ? xaModTplRoot(head(args), lex, env)
                : xaModRwQqEval(head(args), 0n, lex, env, null)
            )
          ], lex, env, kstk);
        } else {
          throw new Error("Malformed quasiquote: expects 1 argument");
        }
      } else if (al_equal(hn, "module")) {
        throw new Error("Module error: module must be at top level");
      } else if (al_equal(hn, "import")) {
        throw new Error("Module error: (import ...) is only allowed at top level or inside (module ...)");
      } else if (((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) &&
        pairp(args) &&
        al_truthy(xaModBndsPairListP(head(args))))) {
        const bnds = head(args);
        const body = tail(args);
        if ((bnds === null)) {
          return xaModRwExprList(body, lex, env, cons([1n, [hd, null]], kstk));
        } else {
          const b0 = head(bnds);
          const nlhs = xaModRwBndPair(b0, lex, null, env);
          return xaModRwExprEval(nth(1n, b0), lex, env, cons([2n, hd, null, tail(bnds), body, nlhs, lex, al_equal(hn, "let*"), lex], kstk));
        }
      } else if (((al_equal(hn, "mv-let") || al_equal(hn, "bind")) &&
        pairp(args) &&
        pairp(tail(args)) &&
        al_truthy(xaModProperListP(head(args))))) {
        const pr = xaModRwParams(head(args), lex, env);
        return xaModRwExprEval(nth(1n, args), lex, env, cons([3n, hd, nth(0n, pr), tail(tail(args)), nth(1n, pr)], kstk));
      } else if ((al_equal(hn, "lambda") && pairp(args) && al_truthy(xaModProperListP(head(args))))) {
        const lh = xaParseLambdaHdr(args);
        const pr = xaModRwParams(nth(0n, lh), lex, env);
        const pfx = (
          al_truthy(nth(2n, lh))
            ? [hd, nth(0n, pr), sym("->"), xaModRwRetSig(nth(3n, lh), nth(1n, pr), env)]
            : [hd, nth(0n, pr)]
        );
        return xaModRwExprList(nth(4n, lh), nth(1n, pr), env, cons([1n, pfx], kstk));
      } else if ((al_equal(hn, "case") && pairp(args) && al_truthy(xaModAllProperPairsP(tail(args))))) {
        return xaModRwExprEval(head(args), lex, env, cons([4n, hd, tail(args), lex], kstk));
      } else if ((al_equal(hn, "cond") && al_truthy(xaModAllProperPairsP(args)))) {
        return xaModRwExprCond(args, lex, env, kstk);
      } else if ((al_equal(hn, "match") && pairp(args) && al_truthy(xaModAllProperPairsP(tail(args))))) {
        return xaModRwExprEval(head(args), lex, env, cons([6n, hd, tail(args), lex], kstk));
      } else if ((al_equal(hn, "recv-match") && al_truthy(xaModAllProperPairsP(args)))) {
        return xaModRwExprMatchcls(args, true, lex, env, cons([1n, [hd]], kstk));
      } else if ((al_equal(hn, "if") ||
        al_equal(hn, "and") ||
        al_equal(hn, "or") ||
        al_equal(hn, "progn") ||
        al_equal(hn, "__xa_while") ||
        al_equal(hn, "catch-return") ||
        al_equal(hn, "return-val") ||
        al_equal(hn, "values") ||
        al_equal(hn, "with-arena") ||
        al_equal(hn, "let") ||
        al_equal(hn, "let*") ||
        al_equal(hn, "par-let") ||
        al_equal(hn, "mv-let") ||
        al_equal(hn, "bind") ||
        al_equal(hn, "lambda") ||
        al_equal(hn, "case") ||
        al_equal(hn, "cond") ||
        al_equal(hn, "match") ||
        al_equal(hn, "recv-match") ||
        al_equal(hn, "future") ||
        al_equal(hn, "->>"))) {
        return xaModRwExprList(args, lex, env, cons([1n, [hd]], kstk));
      } else if ((al_equal(hn, "pack-dyn") && pairp(args))) {
        return xaModRwExprList(tail(args), lex, env, cons([1n, [hd, xaModRwDynSpec(head(args), xaNthSafe(11n, env), env)]], kstk));
      } else if (al_equal(hn, "__xa_setq")) {
        const v = xaModRwSym(head(args), lex, null, env);
        return xaModRwExprList(tail(args), lex, env, cons([1n, [hd, v]], kstk));
      } else {
        const nhd = xaModRwCsym(hd, lex, env, xaMflMemq(expr, nth(8n, env)));
        return xaModRwExprList(args, lex, env, cons([1n, [nhd]], kstk));
      }
    }
  }
}

/** Explicit-stack helper rewriting every test and body expression of a `cond` form during module qualification. */
export function xaModRwExprCond(cls: unknown, lex: unknown, env: unknown, kstk: unknown): unknown {
  if ((cls === null)) {
    return xaModRwExprCont([sym("cond")], lex, env, kstk);
  } else {
    return xaModRwExprList(head(cls), lex, env, cons([5n, null, tail(cls), lex], cons([1n, [sym("cond")]], kstk)));
  }
}

/** Explicit-stack helper rewriting `case` clause bodies during module qualification while keeping key datums literal. */
export function xaModRwExprCasecls(cls: unknown, lex: unknown, env: unknown, kstk: unknown): unknown {
  if ((cls === null)) {
    return xaModRwExprCont(null, lex, env, kstk);
  } else {
    const cl0 = head(cls);
    return xaModRwExprList(tail(cl0), lex, env, cons([7n, null, tail(cls), head(cl0), lex], kstk));
  }
}

/** Explicit-stack helper qualifying `match`/`recv-match` patterns, `:after` timeouts, and arm bodies with pattern scope. */
export function xaModRwExprMatchcls(cls: unknown, isrecv: unknown, lex: unknown, env: unknown, kstk: unknown): unknown {
  if ((cls === null)) {
    return xaModRwExprCont(null, lex, env, kstk);
  } else {
    const cl0 = head(cls);
    if ((al_truthy(isrecv) &&
      pairp(head(cl0)) &&
      symbolp(head(head(cl0))) &&
      al_equal(stringDowncase(al_str(head(head(cl0)))), ":after"))) {
      const a0 = head(cl0);
      return xaModRwExprEval(nth(1n, a0), lex, env, cons([9n, null, tail(cls), tail(cl0), isrecv, lex], kstk));
    } else {
      const pr = xaModPatEval(head(cl0), null, env, lex, null);
      const npat = head(pr);
      const clex = tail(pr);
      return xaModRwExprList(tail(cl0), clex, env, cons([8n, null, tail(cls), npat, isrecv, lex], kstk));
    }
  }
}

/**
 * Continuation machine for `xa-mod-rw-expr-eval` reconstructing qualified `let*`, `mv-let`, `case`, `cond`,
 * and `match` forms.
 */
export function xaModRwExprCont(val: unknown, lex: unknown, env: unknown, kstk: unknown): unknown {
  if ((kstk === null)) {
    return val;
  } else {
    const fr = head(kstk);
    const rem = tail(kstk);
    const kind = head(fr);
    if (al_equal(kind, 0n)) {
      const ndone = cons(val, nth(1n, fr));
      const todo = nth(2n, fr);
      if ((todo === null)) {
        return xaModRwExprCont(reverse(ndone), lex, env, rem);
      } else {
        return xaModRwExprEval(head(todo), nth(3n, fr), env, cons([0n, ndone, tail(todo), nth(3n, fr)], rem));
      }
    } else if (al_equal(kind, 1n)) {
      return xaModRwExprCont(xaAppendFast(nth(1n, fr), val), lex, env, rem);
    } else if (al_equal(kind, 2n)) {
      const hd = nth(1n, fr);
      const ndone = cons([nth(5n, fr), val], nth(2n, fr));
      const btodo = nth(3n, fr);
      const body = nth(4n, fr);
      const curlex = nth(6n, fr);
      const isstar = nth(7n, fr);
      const baselex = nth(8n, fr);
      const vn = stringDowncase(al_str(xaMacBndVar([nth(5n, fr), null])));
      const nextlex = (al_truthy(isstar) ? xaAvlPut(vn, true, curlex) : curlex);
      if ((btodo === null)) {
        const rbnds = reverse(ndone);
        const f_lex = (al_truthy(isstar) ? nextlex : xaModLexAddBnds(rbnds, baselex));
        return xaModRwExprList(body, f_lex, env, cons([1n, [hd, rbnds]], rem));
      } else {
        const bn = head(btodo);
        const nlhs = xaModRwBndPair(bn, nextlex, null, env);
        return xaModRwExprEval(nth(1n, bn), nextlex, env, cons([2n, hd, ndone, tail(btodo), body, nlhs, nextlex, isstar, baselex], rem));
      }
    } else if (al_equal(kind, 3n)) {
      return xaModRwExprList(nth(3n, fr), nth(4n, fr), env, cons([1n, [nth(1n, fr), nth(2n, fr), val]], rem));
    } else if (al_equal(kind, 4n)) {
      return xaModRwExprCasecls(nth(2n, fr), nth(3n, fr), env, cons([1n, [nth(1n, fr), val]], rem));
    } else if (al_equal(kind, 5n)) {
      const ndone = cons(val, nth(1n, fr));
      const todo = nth(2n, fr);
      if ((todo === null)) {
        return xaModRwExprCont(reverse(ndone), lex, env, rem);
      } else {
        return xaModRwExprList(head(todo), nth(3n, fr), env, cons([5n, ndone, tail(todo), nth(3n, fr)], rem));
      }
    } else if (al_equal(kind, 6n)) {
      return xaModRwExprMatchcls(nth(2n, fr), null, nth(3n, fr), env, cons([1n, [nth(1n, fr), val]], rem));
    } else if (al_equal(kind, 7n)) {
      const ncl = cons(nth(3n, fr), val);
      const ndone = cons(ncl, nth(1n, fr));
      const todo = nth(2n, fr);
      if ((todo === null)) {
        return xaModRwExprCont(reverse(ndone), lex, env, rem);
      } else {
        const nxt = head(todo);
        return xaModRwExprList(tail(nxt), nth(4n, fr), env, cons([7n, ndone, tail(todo), head(nxt), nth(4n, fr)], rem));
      }
    } else if (al_equal(kind, 8n)) {
      const ncl = cons(nth(3n, fr), val);
      const ndone = cons(ncl, nth(1n, fr));
      const todo = nth(2n, fr);
      if ((todo === null)) {
        return xaModRwExprCont(reverse(ndone), lex, env, rem);
      } else {
        const nxt = head(todo);
        if ((al_truthy(nth(4n, fr)) &&
          pairp(head(nxt)) &&
          symbolp(head(head(nxt))) &&
          al_equal(stringDowncase(al_str(head(head(nxt)))), ":after"))) {
          return xaModRwExprEval(nth(1n, head(nxt)), nth(5n, fr), env, cons([9n, ndone, tail(todo), tail(nxt), true, nth(5n, fr)], rem));
        } else {
          const pr = xaModPatEval(head(nxt), null, env, nth(5n, fr), null);
          return xaModRwExprList(tail(nxt), tail(pr), env, cons([8n, ndone, tail(todo), head(pr), nth(4n, fr), nth(5n, fr)], rem));
        }
      }
    } else {
      const abody = xaModRwExprs(nth(3n, fr), nth(5n, fr), env);
      const ncl = cons([sym(":after"), val], abody);
      const ndone = cons(ncl, nth(1n, fr));
      const todo = nth(2n, fr);
      if ((todo === null)) {
        return xaModRwExprCont(reverse(ndone), lex, env, rem);
      } else {
        const nxt = head(todo);
        const pr = xaModPatEval(head(nxt), null, env, nth(5n, fr), null);
        return xaModRwExprList(tail(nxt), tail(pr), env, cons([8n, ndone, tail(todo), head(pr), true, nth(5n, fr)], rem));
      }
    }
  }
}

/** Entry point qualifying all module-scoped references in an expression under a given lexical scope. */
export function xaModRwExpr(expr: unknown, lex: unknown, env: unknown): unknown {
  return xaModRwExprEval(expr, lex, env, null);
}

/** Qualifies a list of expressions under a shared lexical scope during module expansion. */
export function xaModRwExprs(xs: unknown, lex: unknown, env: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else {
    return xaModRwExprsLoop(xs, lex, env, null);
  }
}

/** Tail-recursive driver applying `xa-mod-rw-expr` across a list of expressions. */
export function xaModRwExprsLoop(xs: unknown, lex: unknown, env: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaModRwExprsLoop(tail(xs), lex, env, cons(xaModRwExpr(head(xs), lex, env), acc));
  }
}

/**
 * Adds all parameter names of a `defun`/`lambda` to the lexical scope AVL set before rewriting predicates and bodies
 * (stopping at a bare-symbol or dotted parameter tail, which the post-expansion shape check rejects).
 */
export function xaModParamLexLoop(ps: unknown, lex: unknown): unknown {
  if ((!pairp(ps))) {
    return lex;
  } else {
    const p = head(ps);
    const nm = stringDowncase((pairp(p) ? al_str(head(p)) : al_str(p)));
    return xaModParamLexLoop(tail(ps), xaAvlPut(nm, true, lex));
  }
}

/**
 * Qualifies parameter type annotations and optional refinement predicates while building the rewritten parameter list;
 * a bare-symbol or dotted parameter tail is kept verbatim so the post-expansion shape check still reports it.
 */
export function xaModRwParamsLoop(ps: unknown, lex: unknown, env: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return [reverse(acc), lex];
  } else if ((!pairp(ps))) {
    return [xaRevPrepend(acc, ps), lex];
  } else {
    return xaModRwParamsLoop(tail(ps), lex, env, cons(xaModRwParamSpec(head(ps), lex, env), acc));
  }
}

/**
 * Qualifies one `(x T [pred])` parameter's type and refinement predicate, keeping any other shape verbatim (`(x)`,
 * `(x . T)`, extra elements, a dotted tail) so the post-expansion checks reject it exactly as in a module-free program.
 */
export function xaModRwParamSpec(p: unknown, lex: unknown, env: unknown): unknown {
  if ((pairp(p) && pairp(tail(p)))) {
    const nt = xaModRwTypeLex(nth(1n, p), xaNthSafe(11n, env), env, lex);
    const tl = tail(tail(p));
    if (pairp(tl)) {
      return cons(head(p), cons(nt, cons(xaModRwExpr(head(tl), lex, env), tail(tl))));
    } else {
      return cons(head(p), cons(nt, tl));
    }
  } else {
    return p;
  }
}

/**
 * Qualifies a parameter list and returns `(rewritten-params extended-lex-scope)` with parameters in scope
 * for predicates.
 */
export function xaModRwParams(ps: unknown, lex: unknown, env: unknown): unknown {
  const nlex = xaModParamLexLoop(ps, lex);
  return xaModRwParamsLoop(ps, nlex, env, null);
}

/**
 * Qualifies leading `requires`/`ensures`/`decreases` clauses (adding `result` to scope for `ensures`) and
 * the function body.
 */
export function xaModRwContractsBody(xs: unknown, lex: unknown, env: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const f = head(xs);
    if (((!(tail(xs) === null)) && pairp(f) && symbolp(head(f)))) {
      const hn = stringDowncase(al_str(head(f)));
      if (al_equal(hn, "ensures")) {
        const elex = xaAvlPut("result", true, lex);
        return xaModRwContractsBody(tail(xs), lex, env, cons(cons(head(f), xaModRwExprs(tail(f), elex, env)), acc));
      } else if ((al_equal(hn, "requires") || al_equal(hn, "decreases"))) {
        return xaModRwContractsBody(tail(xs), lex, env, cons(cons(head(f), xaModRwExprs(tail(f), lex, env)), acc));
      } else {
        return xaModRwExprsRev(xs, lex, env, acc);
      }
    } else {
      return xaModRwExprsRev(xs, lex, env, acc);
    }
  }
}

/** Tail-recursively qualifies remaining body forms onto an existing reversed accumulator. */
export function xaModRwExprsRev(xs: unknown, lex: unknown, env: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaModRwExprsRev(tail(xs), lex, env, cons(xaModRwExpr(head(xs), lex, env), acc));
  }
}

