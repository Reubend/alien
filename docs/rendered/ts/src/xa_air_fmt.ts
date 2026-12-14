// [Alien pure view (ts) | 228 fns, 0 structs | 0 effectful]
// effects: pmap=1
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
function al_len(v: any): any { // len: nil -> 0n, strings are byte strings (UTF-8 byte count), vectors by element count (BigInt)
  if (v === null) return 0n;
  return BigInt(typeof v === "string" ? al_bytes(v).length : (v instanceof Map ? v.size : v.length));
}
function al_vec_ref(v: any, i: any): any { // negative i counts from the end; out of range is an error
  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= v.length) throw new Error("Index out of bounds");
  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Parses an S-expression scalar or (v/vec elem lanes) vector type into canonical AIR representation. */
export function xaAirParseType(form: unknown): unknown {
  if (symbolp(form)) {
    const s = symbolToString(form);
    if (al_truthy(xaAirTypeValidP(s))) {
      return xaAirOk(s);
    } else {
      return xaAirErr(("air-parse: invalid type " + s));
    }
  } else if (stringp(form)) {
    if (al_truthy(xaAirTypeValidP(form))) {
      return xaAirOk(form);
    } else {
      return xaAirErr(("air-parse: invalid type " + form));
    }
  } else if ((pairp(form) && al_truthy(xaAirProperListP(form)) && al_equal(xaListLen(form), 3n))) {
    const hd = xaAirIdentStr(head(form));
    const el = xaAirIdentStr(nth(1n, form));
    const lanes = nth(2n, form);
    if (((al_equal(hd, "v") || al_equal(hd, "vec")) && stringp(el))) {
      const vty = [sym("vec"), el, lanes];
      if (al_truthy(xaAirTypeValidP(vty))) {
        return xaAirOk(vty);
      } else {
        return xaAirErr("air-parse: invalid vector type");
      }
    } else {
      return xaAirErr("air-parse: invalid type form");
    }
  } else {
    return xaAirErr("air-parse: invalid type form");
  }
}

/**
 * Parses an S-expression refinement fact (fix, kind, tag, range, len-of, len-is, len-class, the W13-C claims
 * `len-lin` / `shape`, etc.) with domain validation; the internal `cert` wrapper is rejected.
 */
export function xaAirParseFact(form: unknown): unknown {
  if (symbolp(form)) {
    const s = symbolToString(form);
    if (al_truthy(xaAirFactValidP(s))) {
      return xaAirOk(s);
    } else {
      return xaAirErr(("air-parse: invalid fact " + s));
    }
  } else if (stringp(form)) {
    if (al_truthy(xaAirFactValidP(form))) {
      return xaAirOk(form);
    } else {
      return xaAirErr(("air-parse: invalid fact " + form));
    }
  } else if ((pairp(form) && al_truthy(xaAirProperListP(form)))) {
    const hd = xaAirIdentStr(head(form));
    const n = xaListLen(form);
    if ((al_equal(hd, "kind") && al_equal(n, 2n))) {
      const k = xaAirIdentStr(nth(1n, form));
      if ((stringp(k) && (al_equal(k, "list") || (!(xaAirKindInfo(k) === null))))) {
        return xaAirOk(["kind", k]);
      } else {
        return xaAirErr("air-parse: invalid kind in fact");
      }
    } else if ((al_equal(hd, "tag") && al_equal(n, 2n))) {
      const tg = nth(1n, form);
      if ((numberp(tg) && (tg >= 0n) && (tg <= 7n))) {
        return xaAirOk(["tag", tg]);
      } else {
        return xaAirErr("air-parse: invalid tag in fact");
      }
    } else if ((al_equal(hd, "range") && al_equal(n, 3n))) {
      const lo = nth(1n, form);
      const hi = nth(2n, form);
      if ((numberp(lo) && numberp(hi) && (lo <= hi))) {
        return xaAirOk(["range", lo, hi]);
      } else {
        return xaAirErr("air-parse: invalid range in fact");
      }
    } else if ((al_equal(hd, "len-of") && al_equal(n, 2n))) {
      const vn = xaAirValIdentStr(nth(1n, form));
      if (stringp(vn)) {
        return xaAirOk(["len-of", vn]);
      } else {
        return xaAirErr("air-parse: invalid len-of in fact");
      }
    } else if (((al_equal(hd, "len-is") || al_equal(hd, "len-class")) && al_equal(n, 2n))) {
      const f = [hd, (al_equal(hd, "len-is") ? nth(1n, form) : xaAirIdentStr(nth(1n, form)))];
      if (al_truthy(xaAirFactValidP(f))) {
        return xaAirOk(f);
      } else {
        return xaAirErr(("air-parse: invalid " + (hd + " in fact")));
      }
    } else if ((al_equal(hd, "len-lin") || al_equal(hd, "shape") || al_equal(hd, "cert"))) {
      return xaAirWproofParseFact(hd, form);
    } else {
      return xaAirErr("air-parse: invalid fact form");
    }
  } else {
    return xaAirErr("air-parse: invalid fact form");
  }
}

/** Tail-recursively parses a list of refinement facts, short-circuiting on the first error. */
export function xaAirParseFactsLoop(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return xaAirOk(reverse(acc));
  } else {
    const fr = xaAirParseFact(head(xs));
    if (al_truthy(xaAirErrP(fr))) {
      return fr;
    } else {
      return xaAirParseFactsLoop(tail(xs), cons(tail(fr), acc));
    }
  }
}

/** Parses a function or block parameter (bare name defaulting to val, or typed with optional facts). */
export function xaAirParseParam(form: unknown): unknown {
  if (symbolp(form)) {
    const nm = xaAirValIdentStr(form);
    if ((nm === null)) {
      return xaAirErr("air-parse: invalid param name");
    } else {
      return xaAirOk([nm, "val", null]);
    }
  } else if ((pairp(form) && al_truthy(xaAirProperListP(form)) && (xaListLen(form) >= 2n))) {
    const nm = xaAirValIdentStr(head(form));
    if ((nm === null)) {
      return xaAirErr("air-parse: param name must be non-empty symbol or string (not t)");
    } else {
      const tr = xaAirParseType(nth(1n, form));
      if (al_truthy(xaAirErrP(tr))) {
        return tr;
      } else {
        const rest = tail(tail(form));
        if ((rest === null)) {
          return xaAirOk([nm, tail(tr), null]);
        } else if ((tail(rest) === null)) {
          const f1 = head(rest);
          if ((f1 === null)) {
            return xaAirOk([nm, tail(tr), null]);
          } else {
            const sfr = xaAirParseFact(f1);
            if ((!al_truthy(xaAirErrP(sfr)))) {
              return xaAirOk([nm, tail(tr), [tail(sfr)]]);
            } else if ((pairp(f1) && al_truthy(xaAirProperListP(f1)))) {
              const lfr = xaAirParseFactsLoop(f1, null);
              if (al_truthy(xaAirErrP(lfr))) {
                return lfr;
              } else {
                return xaAirOk([nm, tail(tr), tail(lfr)]);
              }
            } else {
              return sfr;
            }
          }
        } else {
          const fr = xaAirParseFactsLoop(rest, null);
          if (al_truthy(xaAirErrP(fr))) {
            return fr;
          } else {
            return xaAirOk([nm, tail(tr), tail(fr)]);
          }
        }
      }
    }
  } else {
    return xaAirErr("air-parse: malformed parameter");
  }
}

/** Tail-recursively parses a parameter list into canonical (name type facts) entries. */
export function xaAirParseParamsLoop(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return xaAirOk(reverse(acc));
  } else {
    const pr = xaAirParseParam(head(xs));
    if (al_truthy(xaAirErrP(pr))) {
      return pr;
    } else {
      return xaAirParseParamsLoop(tail(xs), cons(tail(pr), acc));
    }
  }
}

/** Rejects duplicate SSA value names within a parameter list using a balanced string map. */
export function xaAirCheckDupParamsLoop(ps: unknown, seen: unknown): unknown {
  if ((ps === null)) {
    return xaAirOk(true);
  } else {
    const nm = nth(0n, head(ps));
    if (al_truthy(xaSbHasP(nm, seen))) {
      return xaAirErr(("air-parse: duplicate SSA value " + nm));
    } else {
      return xaAirCheckDupParamsLoop(tail(ps), xaSbPut(nm, true, seen));
    }
  }
}

/** Tail-recursively parses a function's return type signature list. */
export function xaAirParseRetsLoop(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return xaAirOk(reverse(acc));
  } else {
    const tr = xaAirParseType(head(xs));
    if (al_truthy(xaAirErrP(tr))) {
      return tr;
    } else {
      return xaAirParseRetsLoop(tail(xs), cons(tail(tr), acc));
    }
  }
}

/** Folds a list of effect names or integer masks into a validated 9-bit effect bitmask. */
export function xaAirParseEffsLoop(xs: unknown, mask: unknown): unknown {
  if ((xs === null)) {
    return xaAirOk(mask);
  } else {
    const x = head(xs);
    if (numberp(x)) {
      if (((x >= 0n) && (x <= 511n))) {
        return xaAirParseEffsLoop(tail(xs), (mask | x));
      } else {
        return xaAirErr("air-parse: effect mask out of range 0..511");
      }
    } else {
      const s = xaAirIdentStr(x);
      if ((s === null)) {
        return xaAirErr("air-parse: invalid effect entry");
      } else {
        const b = xaAirEffBit(s);
        if (al_equal(b, 0n)) {
          return xaAirErr(("air-parse: unknown effect " + s));
        } else {
          return xaAirParseEffsLoop(tail(xs), (mask | b));
        }
      }
    }
  }
}

/** Folds a list of capability names or integer masks into a validated 10-bit capability bitmask (0..1023). */
export function xaAirParseCapsLoop(xs: unknown, mask: unknown): unknown {
  if ((xs === null)) {
    return xaAirOk(mask);
  } else {
    const x = head(xs);
    if (numberp(x)) {
      if (((x >= 0n) && (x <= 1023n))) {
        return xaAirParseCapsLoop(tail(xs), (mask | x));
      } else {
        return xaAirErr("air-parse: cap mask out of range 0..1023");
      }
    } else {
      const s = xaAirIdentStr(x);
      if ((s === null)) {
        return xaAirErr("air-parse: invalid cap entry");
      } else {
        const b = xaAirCapBit(s);
        if (al_equal(b, 0n)) {
          return xaAirErr(("air-parse: unknown cap " + s));
        } else {
          return xaAirParseCapsLoop(tail(xs), (mask | b));
        }
      }
    }
  }
}

/** Canonicalizes textual special floating-point literals (inf, +inf, -inf, nan). */
export function xaAirSpecialFloatStr(s: unknown): unknown {
  const low = stringDowncase(s);
  if ((al_equal(low, "inf") || al_equal(low, "+inf"))) {
    return "inf";
  } else if (al_equal(low, "-inf")) {
    return "-inf";
  } else if (al_equal(low, "nan")) {
    return "nan";
  } else {
    return null;
  }
}

/** Parses an (f ...) float immediate payload, accepting numbers, hex bit patterns, and special floats. */
export function xaAirParseOperandF(v: unknown): unknown {
  if (f64p(v)) {
    return xaAirOk([sym("imm-f"), f64ToStr(v)]);
  } else if (numberp(v)) {
    return xaAirOk([sym("imm-f"), f64ToStr(f64(v))]);
  } else if (symbolp(v)) {
    const s = symbolToString(v);
    if (al_truthy(xaAirHexImmP(s))) {
      return xaAirOk([sym("imm-f"), s]);
    } else {
      const sp = xaAirSpecialFloatStr(s);
      if (stringp(sp)) {
        return xaAirOk([sym("imm-f"), sp]);
      } else {
        return xaAirErr(("air-parse: invalid (f ...) float literal " + s));
      }
    }
  } else if (stringp(v)) {
    if (al_truthy(xaAirHexImmP(v))) {
      return xaAirOk([sym("imm-f"), v]);
    } else if (al_truthy(xaStdFlLitP(v))) {
      return xaAirOk([sym("imm-f"), f64ToStr(f64(v))]);
    } else {
      const sp = xaAirSpecialFloatStr(v);
      if (stringp(sp)) {
        return xaAirOk([sym("imm-f"), sp]);
      } else {
        return xaAirErr(("air-parse: invalid (f ...) float literal " + v));
      }
    }
  } else {
    return xaAirErr("air-parse: invalid (f ...) operand");
  }
}

/** Parses a non-block-ref AIR operand (literals, SSA vars, and tagged immediate forms). */
export function xaAirParseSimpleOperand(form: unknown): unknown {
  if ((form === null)) {
    return xaAirOk([sym("imm-nil")]);
  } else if (al_equal(form, true)) {
    return xaAirOk([sym("imm-t")]);
  } else if (symbolp(form)) {
    const s = symbolToString(form);
    if ((al_len(s) > 0n)) {
      return xaAirOk([sym("var"), s]);
    } else {
      return xaAirErr("air-parse: empty var name");
    }
  } else if (numberp(form)) {
    return xaAirOk([sym("imm-i"), form]);
  } else if (f64p(form)) {
    return xaAirOk([sym("imm-f"), f64ToStr(form)]);
  } else if (stringp(form)) {
    return xaAirOk([sym("imm-str"), form]);
  } else if ((pairp(form) && al_truthy(xaAirProperListP(form)))) {
    const hd = xaAirIdentStr(head(form));
    const n = xaListLen(form);
    if ((al_equal(hd, "i") && al_equal(n, 2n) && numberp(nth(1n, form)))) {
      return xaAirOk([sym("imm-i"), nth(1n, form)]);
    } else if ((al_equal(hd, "f") && al_equal(n, 2n))) {
      return xaAirParseOperandF(nth(1n, form));
    } else if ((al_equal(hd, "sym") && al_equal(n, 2n))) {
      const v = nth(1n, form);
      if (symbolp(v)) {
        return xaAirOk([sym("imm-sym"), symbolToString(v)]);
      } else if (stringp(v)) {
        return xaAirOk([sym("imm-sym"), stringDowncase(v)]);
      } else {
        return xaAirErr("air-parse: invalid (sym ...) operand");
      }
    } else if ((al_equal(hd, "str") && al_equal(n, 2n) && stringp(nth(1n, form)))) {
      return xaAirOk([sym("imm-str"), nth(1n, form)]);
    } else if ((al_equal(hd, "data") && al_equal(n, 2n))) {
      const lbl = xaAirIdentStr(nth(1n, form));
      if ((lbl === null)) {
        return xaAirErr("air-parse: invalid (data ...) operand");
      } else {
        return xaAirOk([sym("imm-data"), lbl]);
      }
    } else if ((al_equal(hd, "type") && al_equal(n, 2n))) {
      const tr = xaAirParseType(nth(1n, form));
      if (al_truthy(xaAirErrP(tr))) {
        return tr;
      } else {
        return xaAirOk([sym("imm-type"), tail(tr)]);
      }
    } else if ((al_equal(hd, "kind") && al_equal(n, 2n))) {
      const k = xaAirIdentStr(nth(1n, form));
      if (al_truthy(xaAirGuardKindP(k))) {
        return xaAirOk([sym("imm-kind"), k]);
      } else {
        return xaAirErr("air-parse: unknown kind in (kind ...)");
      }
    } else if ((al_equal(hd, "fact") && al_equal(n, 2n))) {
      const fr = xaAirParseFact(nth(1n, form));
      if (al_truthy(xaAirErrP(fr))) {
        return fr;
      } else {
        return xaAirOk([sym("imm-fact"), tail(fr)]);
      }
    } else if (al_equal(hd, "blk")) {
      return xaAirErr("air-parse: nested (blk ...) not allowed inside block-ref args");
    } else if ((al_equal(hd, "v") || al_equal(hd, "vec"))) {
      const tr = xaAirParseType(form);
      if (al_truthy(xaAirErrP(tr))) {
        return tr;
      } else {
        return xaAirOk([sym("imm-type"), tail(tr)]);
      }
    } else {
      return xaAirErr("air-parse: malformed operand form");
    }
  } else {
    return xaAirErr("air-parse: malformed operand");
  }
}

/** Tail-recursively parses the argument operands passed to a block target reference. */
export function xaAirParseBlkRefArgs(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return xaAirOk(reverse(acc));
  } else {
    const or1 = xaAirParseSimpleOperand(head(xs));
    if (al_truthy(xaAirErrP(or1))) {
      return or1;
    } else {
      return xaAirParseBlkRefArgs(tail(xs), cons(tail(or1), acc));
    }
  }
}

/** Parses a block jump target as either a bare label or (label arg...) carrying block arguments. */
export function xaAirParseBlkRef(form: unknown): unknown {
  if ((symbolp(form) || stringp(form))) {
    const bn = xaAirIdentStr(form);
    if ((bn === null)) {
      return xaAirErr("air-parse: block ref name must be non-empty symbol or string");
    } else {
      return xaAirOk([sym("blk-ref"), bn, null]);
    }
  } else if ((pairp(form) && al_truthy(xaAirProperListP(form)))) {
    const bn = xaAirIdentStr(head(form));
    if ((bn === null)) {
      return xaAirErr("air-parse: block ref name must be non-empty symbol or string");
    } else {
      const ar = xaAirParseBlkRefArgs(tail(form), null);
      if (al_truthy(xaAirErrP(ar))) {
        return ar;
      } else {
        return xaAirOk([sym("blk-ref"), bn, tail(ar)]);
      }
    }
  } else {
    return xaAirErr("air-parse: malformed block ref");
  }
}

/** Parses any instruction operand, routing (blk ...) forms to block-ref parsing and others to simple operands. */
export function xaAirParseOperand(form: unknown): unknown {
  if ((pairp(form) &&
    al_truthy(xaAirProperListP(form)) &&
    (xaListLen(form) >= 2n) &&
    al_equal(xaAirIdentStr(head(form)), "blk"))) {
    return xaAirParseBlkRef(tail(form));
  } else {
    return xaAirParseSimpleOperand(form);
  }
}

/** Tests whether an S-expression is a trailing metadata clause (facts, src, ord, reuse, cap, eff, attr). */
export function xaAirClauseHeadP(x: unknown): unknown {
  if ((pairp(x) && al_truthy(xaAirProperListP(x)))) {
    const hd = xaAirIdentStr(head(x));
    return (
      al_equal(hd, "facts")
        ? true
        : (
          al_equal(hd, "src")
            ? true
            : (
              al_equal(hd, "ord")
                ? true
                : (
                  al_equal(hd, "reuse")
                    ? true
                    : (
                      al_equal(hd, "cap")
                        ? true
                        : (al_equal(hd, "eff") ? true : (al_equal(hd, "attr") ? true : xaAirReservedClauseP(hd)))
                    )
                )
            )
        )
    );
  } else {
    return null;
  }
}

/** Wave-13 internal trailing clauses: only the compiler creates them in memory, so parsed input must not carry them. */
export function xaAirReservedClauseP(hd: unknown): boolean {
  return (
    al_equal(hd, "wproof") ||
    (
      al_equal(hd, "wproof-body") ||
      (
        al_equal(hd, "wproof-calls") ||
        (
          al_equal(hd, "abi") ||
          (
            al_equal(hd, "fma3") ||
            (
              al_equal(hd, "f16c") ||
              (al_equal(hd, "sse41") || (al_equal(hd, "fpre") || (al_equal(hd, "nz") || al_equal(hd, "u32"))))
            )
          )
        )
      )
    )
  );
}

/**
 * Internal function attributes (`wproof-body`, `wproof-calls`, `fpre`, `h-final`, `mod-local`, `raw-mv`, `raw-f64-v2`,
 * `closed-world`, and the leaf clone compile's `leaf-nojt`), rejected in parsed input as atoms and as list heads since
 * `xa-air-v-has-tag-p` matches both shapes.
 */
export function xaAirReservedFnAttrP(x: unknown): boolean {
  const k = ((pairp(x) && al_truthy(xaAirProperListP(x))) ? xaAirIdentStr(head(x)) : ((symbolp(x) || stringp(x)) ? xaAirIdentStr(x) : null));
  return (
    al_equal(k, "h-final") ||
    (
      al_equal(k, "wproof-body") ||
      (
        al_equal(k, "wproof-calls") ||
        (
          al_equal(k, "fpre") ||
          (
            al_equal(k, "mod-local") ||
            (
              al_equal(k, "raw-mv") ||
              (al_equal(k, "raw-f64-v2") || (al_equal(k, "closed-world") || al_equal(k, "leaf-nojt")))
            )
          )
        )
      )
    )
  );
}

/** Rejects (attr k v) keys that have dedicated first-class clause syntax. */
export function xaAirReservedAttrKeyP(k: unknown): unknown {
  return (
    al_equal(k, "ord")
      ? true
      : (
        al_equal(k, "reuse")
          ? true
          : (
            al_equal(k, "cap")
              ? true
              : (
                al_equal(k, "eff")
                  ? true
                  : (al_equal(k, "facts") ? true : (al_equal(k, "src") ? true : xaAirReservedClauseP(k)))
              )
          )
      )
  );
}

/** Checks whether an attribute alist already contains a key to detect duplicate clauses. */
export function xaAirAttrHasKeyP(attrs: unknown, k: unknown): unknown {
  if ((attrs === null)) {
    return null;
  } else if (al_equal(nth(0n, head(attrs)), k)) {
    return true;
  } else {
    return xaAirAttrHasKeyP(tail(attrs), k);
  }
}

/** Strips trailing metadata clauses off a reversed raw argument list, separating operands from clauses. */
export function xaAirSplitTailClausesLoop(revXs: unknown, clauses: unknown): unknown {
  if ((pairp(revXs) && al_truthy(xaAirClauseHeadP(head(revXs))))) {
    return xaAirSplitTailClausesLoop(tail(revXs), cons(head(revXs), clauses));
  } else {
    return cons(reverse(revXs), clauses);
  }
}

/** Parses trailing instruction/terminator clauses into (facts src attrs), enforcing uniqueness and domains. */
export function xaAirParseClausesLoop(xs: unknown, facts: unknown, src: unknown, attrs: unknown): unknown {
  if ((xs === null)) {
    return xaAirOk([facts, src, reverse(attrs)]);
  } else {
    const cl = head(xs);
    if ((!(pairp(cl) && al_truthy(xaAirProperListP(cl))))) {
      return xaAirErr("air-parse: malformed trailing clause");
    } else {
      const hd = xaAirIdentStr(head(cl));
      const n = xaListLen(cl);
      if (al_truthy(xaAirReservedClauseP(hd))) {
        return xaAirErr(xaCat3("air-parse: reserved (", hd, " ...) clause"));
      } else if (al_equal(hd, "facts")) {
        const fr = xaAirParseFactsLoop(tail(cl), null);
        if (al_truthy(xaAirErrP(fr))) {
          return fr;
        } else {
          return xaAirParseClausesLoop(tail(xs), xaAppendFast(facts, tail(fr)), src, attrs);
        }
      } else if ((al_equal(hd, "src") && al_equal(n, 2n))) {
        const v = nth(1n, cl);
        if (((v === null) || (numberp(v) && (v >= 0n) && (v <= 2305843009213693951n)))) {
          return xaAirParseClausesLoop(tail(xs), facts, v, attrs);
        } else {
          return xaAirErr("air-parse: (src ...) expects non-negative fixnum or nil");
        }
      } else if ((al_equal(hd, "ord") && al_equal(n, 2n))) {
        const o = xaAirIdentStr(nth(1n, cl));
        if (((!stringp(o)) || (!al_truthy(xaAirOrdValidP(o))))) {
          return xaAirErr("air-parse: invalid (ord ...) clause");
        } else if (al_truthy(xaAirAttrHasKeyP(attrs, "ord"))) {
          return xaAirErr("air-parse: duplicate (ord ...) clause");
        } else {
          return xaAirParseClausesLoop(tail(xs), facts, src, cons(["ord", o], attrs));
        }
      } else if ((al_equal(hd, "reuse") && (n <= 2n))) {
        const rv = ((n === 2n) ? nth(1n, cl) : true);
        if (((!(rv === null)) && (!(al_equal(rv, true))))) {
          return xaAirErr("air-parse: (reuse ...) expects boolean or no args");
        } else if (al_truthy(xaAirAttrHasKeyP(attrs, "reuse"))) {
          return xaAirErr("air-parse: duplicate (reuse ...) clause");
        } else {
          return xaAirParseClausesLoop(tail(xs), facts, src, cons(["reuse", ((rv === null) ? null : true)], attrs));
        }
      } else if ((al_equal(hd, "cap") && al_equal(n, 2n))) {
        const cp = xaAirIdentStr(nth(1n, cl));
        if (((!stringp(cp)) || al_equal(xaAirCapBit(cp), 0n))) {
          return xaAirErr(("air-parse: invalid (cap ...) clause " + (stringp(cp) ? cp : "")));
        } else if (al_truthy(xaAirAttrHasKeyP(attrs, "cap"))) {
          return xaAirErr("air-parse: duplicate (cap ...) clause");
        } else {
          return xaAirParseClausesLoop(tail(xs), facts, src, cons(["cap", cp], attrs));
        }
      } else if ((al_equal(hd, "eff") && (n >= 2n))) {
        if (al_truthy(xaAirAttrHasKeyP(attrs, "eff"))) {
          return xaAirErr("air-parse: duplicate (eff ...) clause");
        } else {
          const er = xaAirParseEffsLoop(tail(cl), 0n);
          if (al_truthy(xaAirErrP(er))) {
            return er;
          } else {
            return xaAirParseClausesLoop(tail(xs), facts, src, cons(["eff", tail(er)], attrs));
          }
        }
      } else if ((al_equal(hd, "attr") && al_equal(n, 3n))) {
        const ak = xaAirIdentStr(nth(1n, cl));
        if ((!stringp(ak))) {
          return xaAirErr("air-parse: invalid (attr ...) key");
        } else if (al_truthy(xaAirReservedAttrKeyP(ak))) {
          return xaAirErr(("air-parse: reserved attr key " + ak));
        } else {
          return xaAirParseClausesLoop(tail(xs), facts, src, cons([ak, nth(2n, cl)], attrs));
        }
      } else {
        return xaAirErr(("air-parse: invalid or unknown clause " + (stringp(hd) ? hd : "")));
      }
    }
  }
}

/** Tail-recursively parses a homogeneous list of general AIR operands. */
export function xaAirParseOpListLoop(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return xaAirOk(reverse(acc));
  } else {
    const or1 = xaAirParseOperand(head(xs));
    if (al_truthy(xaAirErrP(or1))) {
      return or1;
    } else {
      return xaAirParseOpListLoop(tail(xs), cons(tail(or1), acc));
    }
  }
}

/** Identifies memory and atomic ops whose first argument is a type token rather than a regular operand. */
export function xaAirOpTakesType0P(op: unknown): unknown {
  return (
    al_equal(op, "l.load") ||
    (
      al_equal(op, "l.load.imm") ||
      (
        al_equal(op, "l.load.vol") ||
        (
          al_equal(op, "l.store") ||
          (
            al_equal(op, "l.store.vol") ||
            (
              al_equal(op, "l.loadx") ||
              (
                al_equal(op, "l.storex") ||
                (
                  al_equal(op, "l.load.acq") ||
                  (
                    al_equal(op, "l.load.sc") ||
                    (
                      al_equal(op, "l.store.rel") ||
                      (
                        al_equal(op, "l.store.sc") ||
                        (
                          al_equal(op, "l.cas") ||
                          (
                            al_equal(op, "l.xchg") ||
                            (al_equal(op, "l.xadd") || (al_equal(op, "v.load") || al_equal(op, "v.store")))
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

/** Identifies call, trap, syscall, and symbol ops whose first argument is a bare symbol name. */
export function xaAirOpTakesSym0P(op: unknown): unknown {
  return (
    al_equal(op, "call") ||
    (
      al_equal(op, "call.u") ||
      (
        al_equal(op, "call.rt") ||
        (
          al_equal(op, "call.ext") ||
          (
            al_equal(op, "call.ext.raw") ||
            (
              al_equal(op, "tailcall") ||
              (
                al_equal(op, "tailcall.u") ||
                (
                  al_equal(op, "tailcall.rt") ||
                  (
                    al_equal(op, "h.clo.new") ||
                    (
                      al_equal(op, "l.cpu.has") ||
                      (al_equal(op, "l.sys") || (al_equal(op, "l.sym.addr") || al_equal(op, "trap")))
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

/** Identifies guard ops (h.is, h.check) whose first argument is a runtime kind tag. */
export function xaAirOpTakesKind0P(op: unknown): unknown {
  return (al_equal(op, "h.is") || al_equal(op, "h.check"));
}

/** Tests whether a raw argument parses as an explicit (type ...) form or a bare AIR type name. */
export function xaAirTypeFormP(x: unknown): unknown {
  return al_or(
    (
      pairp(x)
        ? (al_truthy(xaAirProperListP(x)) ? al_equal(xaAirIdentStr(head(x)), "type") : null)
        : null
    ),
    () => al_bool((!al_truthy(xaAirErrP(xaAirParseType(x)))))
  );
}

/** Parses a leading type argument, accepting either bare type syntax or explicit (type ...). */
export function xaAirParseTypeArg0(a0: unknown): unknown {
  if ((pairp(a0) && al_truthy(xaAirProperListP(a0)) && al_equal(xaAirIdentStr(head(a0)), "type"))) {
    return xaAirParseSimpleOperand(a0);
  } else {
    const tr = xaAirParseType(a0);
    if (al_truthy(xaAirErrP(tr))) {
      return tr;
    } else {
      return xaAirOk([sym("imm-type"), tail(tr)]);
    }
  }
}

/** Parses a leading symbol argument, promoting bare symbols or strings to (imm-sym ...) immediates. */
export function xaAirParseSymArg0(a0: unknown): unknown {
  if ((symbolp(a0) && (!(al_equal(a0, true))))) {
    const s = symbolToString(a0);
    if ((al_len(s) > 0n)) {
      return xaAirOk([sym("imm-sym"), s]);
    } else {
      return xaAirErr("air-parse: empty symbol arg");
    }
  } else if (stringp(a0)) {
    if ((al_len(a0) > 0n)) {
      return xaAirOk([sym("imm-sym"), a0]);
    } else {
      return xaAirErr("air-parse: empty string arg");
    }
  } else {
    return xaAirParseOperand(a0);
  }
}

/** Checks whether a string is a valid runtime guard kind (header kinds plus fix, nil, number, and list). */
export function xaAirGuardKindP(k: unknown): unknown {
  return (
    stringp(k) &&
    (
      al_bool((!(al_equal(k, "t")))) &&
      (
        al_equal(k, "fix") ||
        (
          al_equal(k, "nil") ||
          (al_equal(k, "number") || (al_equal(k, "list") || al_bool((!(xaAirKindInfo(k) === null)))))
        )
      )
    )
  );
}

/** Parses a leading kind argument for h.is/h.check, accepting bare names or (kind ...). */
export function xaAirParseKindArg0(a0: unknown): unknown {
  if ((pairp(a0) && al_truthy(xaAirProperListP(a0)) && al_equal(xaAirIdentStr(head(a0)), "kind"))) {
    return xaAirParseSimpleOperand(a0);
  } else {
    const k = xaAirIdentStr(a0);
    if (al_truthy(xaAirGuardKindP(k))) {
      return xaAirOk([sym("imm-kind"), k]);
    } else {
      return xaAirErr(("air-parse: unknown kind " + (stringp(k) ? k : "")));
    }
  }
}

/** Parses the refinement fact argument of h.refine, accepting bare fact syntax or (fact ...). */
export function xaAirParseFactArg(a1: unknown): unknown {
  if ((pairp(a1) && al_truthy(xaAirProperListP(a1)) && al_equal(xaAirIdentStr(head(a1)), "fact"))) {
    return xaAirParseSimpleOperand(a1);
  } else {
    const fr = xaAirParseFact(a1);
    if (al_truthy(xaAirErrP(fr))) {
      return fr;
    } else {
      return xaAirOk([sym("imm-fact"), tail(fr)]);
    }
  }
}

/** Parses a switch or h.case arm key (integer, symbol, string, (i ...), or (sym ...)). */
export function xaAirParseSwKey(k: unknown): unknown {
  if (numberp(k)) {
    return xaAirOk(k);
  } else if (symbolp(k)) {
    const s = symbolToString(k);
    if ((al_len(s) > 0n)) {
      return xaAirOk(s);
    } else {
      return xaAirErr("air-parse: empty switch key");
    }
  } else if (stringp(k)) {
    if ((al_len(k) > 0n)) {
      return xaAirOk(k);
    } else {
      return xaAirErr("air-parse: empty switch key");
    }
  } else if ((pairp(k) &&
    al_truthy(xaAirProperListP(k)) &&
    al_equal(xaAirIdentStr(head(k)), "sym") &&
    al_equal(xaListLen(k), 2n))) {
    const s = xaAirIdentStr(nth(1n, k));
    if (stringp(s)) {
      return xaAirOk(s);
    } else {
      return xaAirErr("air-parse: invalid switch key");
    }
  } else if ((pairp(k) &&
    al_truthy(xaAirProperListP(k)) &&
    al_equal(xaAirIdentStr(head(k)), "i") &&
    al_equal(xaListLen(k), 2n) &&
    numberp(nth(1n, k)))) {
    return xaAirOk(nth(1n, k));
  } else {
    return xaAirErr("air-parse: invalid switch key");
  }
}

/** Parses a single (key target) branch arm into a (sw-arm key blk-ref) record. */
export function xaAirParseSwArm(arm: unknown): unknown {
  if ((!(pairp(arm) && al_truthy(xaAirProperListP(arm)) && al_equal(xaListLen(arm), 2n)))) {
    return xaAirErr("air-parse: malformed switch arm");
  } else {
    const kr = xaAirParseSwKey(head(arm));
    if (al_truthy(xaAirErrP(kr))) {
      return kr;
    } else {
      const br1 = xaAirParseBlkRef(nth(1n, arm));
      if (al_truthy(xaAirErrP(br1))) {
        return br1;
      } else {
        return xaAirOk([sym("sw-arm"), tail(kr), tail(br1)]);
      }
    }
  }
}

/** Tail-recursively parses a list of switch arms into sw-arm records. */
export function xaAirParseSwArmsLoop(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return xaAirOk(reverse(acc));
  } else {
    const ar = xaAirParseSwArm(head(xs));
    if (al_truthy(xaAirErrP(ar))) {
      return ar;
    } else {
      return xaAirParseSwArmsLoop(tail(xs), cons(tail(ar), acc));
    }
  }
}

/** Checks whether an element has the 2-item proper-list shape of a grouped switch arm. */
export function xaAirGroupedSwArmElemP(a: unknown): unknown {
  return (pairp(a) ? (al_truthy(xaAirProperListP(a)) ? al_equal(xaListLen(a), 2n) : null) : null);
}

/** Verifies that every entry in a candidate grouped switch-arm list has valid 2-item arm shape. */
export function xaAirAllSwArmsP(xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if (al_truthy(xaAirGroupedSwArmElemP(head(xs)))) {
    return xaAirAllSwArmsP(tail(xs));
  } else {
    return null;
  }
}

/** Distinguishes grouped ((k blk) ...) switch syntax from flat arm lists or tagged (i/sym ...) operands. */
export function xaAirGroupedSwArmsP(r1: unknown): unknown {
  if ((r1 === null)) {
    return true;
  } else if ((pairp(r1) && al_truthy(xaAirProperListP(r1)) && al_truthy(xaAirAllSwArmsP(r1)))) {
    const a0 = head(r1);
    const hd = xaAirIdentStr(head(a0));
    return ((al_bool((!(al_equal(hd, "i")))) && al_bool((!(al_equal(hd, "sym"))))) || pairp(nth(1n, a0)));
  } else {
    return null;
  }
}

/** Recognizes a (default target) clause in switch and h.case forms. */
export function xaAirDefaultClauseP(x: unknown): unknown {
  return (
    pairp(x)
      ? (
        al_truthy(xaAirProperListP(x))
          ? (al_equal(xaListLen(x), 2n) && al_equal(xaAirIdentStr(head(x)), "default"))
          : null
      )
      : null
  );
}

/** Identifies S-expression heads that denote tagged AIR operands rather than h.case dispatch arms. */
export function xaAirOperandTagHdP(hd: unknown): unknown {
  return (
    al_equal(hd, "i") ||
    (
      al_equal(hd, "f") ||
      (
        al_equal(hd, "sym") ||
        (
          al_equal(hd, "str") ||
          (
            al_equal(hd, "data") ||
            (
              al_equal(hd, "type") ||
              (al_equal(hd, "kind") || (al_equal(hd, "fact") || al_equal(hd, "blk")))
            )
          )
        )
      )
    )
  );
}

/** Parses flat h.case arguments, disambiguating (default ...), tagged operands, and (key target) arms. */
export function xaAirParseHcaseFlatLoop(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return xaAirOk(reverse(acc));
  } else {
    const x = head(xs);
    if ((pairp(x) && al_truthy(xaAirProperListP(x)) && al_equal(xaListLen(x), 2n))) {
      const hd = xaAirIdentStr(head(x));
      const x1 = nth(1n, x);
      if (al_equal(hd, "default")) {
        const dr = xaAirParseBlkRef(x1);
        if (al_truthy(xaAirErrP(dr))) {
          return dr;
        } else {
          return xaAirParseHcaseFlatLoop(tail(xs), cons(tail(dr), acc));
        }
      } else if ((al_truthy(xaAirOperandTagHdP(hd)) && (!pairp(x1)))) {
        const or1 = xaAirParseOperand(x);
        if (al_truthy(xaAirErrP(or1))) {
          return or1;
        } else {
          return xaAirParseHcaseFlatLoop(tail(xs), cons(tail(or1), acc));
        }
      } else {
        const ar = xaAirParseSwArm(x);
        if (al_truthy(xaAirErrP(ar))) {
          return ar;
        } else {
          return xaAirParseHcaseFlatLoop(tail(xs), cons(tail(ar), acc));
        }
      }
    } else {
      const or1 = xaAirParseOperand(x);
      if (al_truthy(xaAirErrP(or1))) {
        return or1;
      } else {
        return xaAirParseHcaseFlatLoop(tail(xs), cons(tail(or1), acc));
      }
    }
  }
}

/** Parses h.case arms and optional default target in either grouped or flat textual syntax. */
export function xaAirParseHcaseTail(rest: unknown): unknown {
  if ((rest === null)) {
    return xaAirOk(null);
  } else {
    const r1 = head(rest);
    const tail_2 = tail(rest);
    if ((al_truthy(xaAirGroupedSwArmsP(r1)) &&
      ((tail_2 === null) || al_truthy(xaAirDefaultClauseP(head(tail_2)))))) {
      const ar = xaAirParseSwArmsLoop(r1, null);
      if (al_truthy(xaAirErrP(ar))) {
        return ar;
      } else if ((tail_2 === null)) {
        return xaAirOk(tail(ar));
      } else {
        const dr = xaAirParseBlkRef(nth(1n, head(tail_2)));
        const rr = xaAirParseOpListLoop(tail(tail_2), null);
        if (al_truthy(xaAirErrP(dr))) {
          return dr;
        } else if (al_truthy(xaAirErrP(rr))) {
          return rr;
        } else {
          return xaAirOk(xaAppendFast(tail(ar), cons(tail(dr), tail(rr))));
        }
      }
    } else {
      return xaAirParseHcaseFlatLoop(rest, null);
    }
  }
}

/** Parses a leading type argument followed by standard operands for typed memory and cast ops. */
export function xaAirParseTyped0AndRest(a0: unknown, rest: unknown): unknown {
  const r0 = xaAirParseTypeArg0(a0);
  if (al_truthy(xaAirErrP(r0))) {
    return r0;
  } else {
    const rr = xaAirParseOpListLoop(rest, null);
    if (al_truthy(xaAirErrP(rr))) {
      return rr;
    } else {
      return xaAirOk(cons(tail(r0), tail(rr)));
    }
  }
}

/** Parses a leading symbol argument followed by standard operands for calls, traps, and intrinsics. */
export function xaAirParseSym0AndRest(a0: unknown, rest: unknown): unknown {
  const r0 = xaAirParseSymArg0(a0);
  if (al_truthy(xaAirErrP(r0))) {
    return r0;
  } else {
    const rr = xaAirParseOpListLoop(rest, null);
    if (al_truthy(xaAirErrP(rr))) {
      return rr;
    } else {
      return xaAirOk(cons(tail(r0), tail(rr)));
    }
  }
}

/** Parses l.tc.load/l.tc.store arguments, handling the optional leading type before the TC slot name. */
export function xaAirParseTcArgs(op: unknown, a0: unknown, rest: unknown, n: unknown): unknown {
  if (((al_equal(op, "l.tc.load") && (al_equal(n, 2n) || al_equal(n, 3n))) ||
    (al_equal(op, "l.tc.store") && (al_equal(n, 3n) || al_equal(n, 4n))))) {
    if (al_truthy(xaAirTypeFormP(a0))) {
      const r0 = xaAirParseTypeArg0(a0);
      const r1 = xaAirParseSymArg0(head(rest));
      const rr = xaAirParseOpListLoop(tail(rest), null);
      if (al_truthy(xaAirErrP(r0))) {
        return r0;
      } else if (al_truthy(xaAirErrP(r1))) {
        return r1;
      } else if (al_truthy(xaAirErrP(rr))) {
        return rr;
      } else {
        return xaAirOk(cons(tail(r0), cons(tail(r1), tail(rr))));
      }
    } else {
      return xaAirParseSym0AndRest(a0, rest);
    }
  } else {
    return xaAirParseSym0AndRest(a0, rest);
  }
}

/** Identifies conversion and broadcast ops that accept an optional leading target-type argument. */
export function xaAirParseOptWidthOpP(op: unknown): unknown {
  return (
    al_equal(op, "l.zext") ||
    (
      al_equal(op, "l.sext") ||
      (
        al_equal(op, "l.trunc") ||
        (
          al_equal(op, "l.bitcast") ||
          (
            (al_equal(op, "v.broadcast") || (al_equal(op, "v.pack") || al_equal(op, "v.packh"))) ||
            (al_equal(op, "v.movemask") || (al_equal(op, "v.widen") || al_equal(op, "v.extract")))
          )
        )
      )
    )
  );
}

/** Dispatches op-specific argument parsing so bare types, symbols, kinds, facts, and h.case arms normalize cleanly. */
export function xaAirParseOpArgs(op: unknown, rawArgs: unknown): unknown {
  if ((rawArgs === null)) {
    return xaAirOk(null);
  } else {
    const a0 = head(rawArgs);
    const rest = tail(rawArgs);
    const n = xaListLen(rawArgs);
    if (al_truthy(xaAirOpTakesType0P(op))) {
      return xaAirParseTyped0AndRest(a0, rest);
    } else if ((al_equal(op, "l.tc.load") || al_equal(op, "l.tc.store"))) {
      return xaAirParseTcArgs(op, a0, rest, n);
    } else if ((al_equal(op, "l.store.wb") && al_equal(n, 4n) && al_truthy(xaAirTypeFormP(a0)))) {
      return xaAirParseTyped0AndRest(a0, rest);
    } else if ((al_truthy(xaAirParseOptWidthOpP(op)) && al_equal(n, 2n) && al_truthy(xaAirTypeFormP(a0)))) {
      return xaAirParseTyped0AndRest(a0, rest);
    } else if (al_truthy(xaAirOpTakesSym0P(op))) {
      return xaAirParseSym0AndRest(a0, rest);
    } else if (al_truthy(xaAirOpTakesKind0P(op))) {
      const r0 = xaAirParseKindArg0(a0);
      if (al_truthy(xaAirErrP(r0))) {
        return r0;
      } else {
        const rr = xaAirParseOpListLoop(rest, null);
        if (al_truthy(xaAirErrP(rr))) {
          return rr;
        } else {
          return xaAirOk(cons(tail(r0), tail(rr)));
        }
      }
    } else if ((al_equal(op, "h.refine") && al_equal(n, 2n))) {
      const r0 = xaAirParseOperand(a0);
      if (al_truthy(xaAirErrP(r0))) {
        return r0;
      } else {
        const r1 = xaAirParseFactArg(nth(1n, rawArgs));
        if (al_truthy(xaAirErrP(r1))) {
          return r1;
        } else {
          return xaAirOk([tail(r0), tail(r1)]);
        }
      }
    } else if ((al_equal(op, "h.catch.enter") && al_equal(n, 1n))) {
      const br1 = (
        (pairp(a0) && al_truthy(xaAirProperListP(a0)) && al_equal(xaAirIdentStr(head(a0)), "blk"))
          ? xaAirParseBlkRef(tail(a0))
          : xaAirParseBlkRef(a0)
      );
      if (al_truthy(xaAirErrP(br1))) {
        return br1;
      } else {
        return xaAirOk([tail(br1)]);
      }
    } else if ((al_equal(op, "l.fcmp") &&
      al_equal(n, 3n) &&
      (symbolp(a0) ||
        stringp(a0) ||
        (pairp(a0) && al_truthy(xaAirProperListP(a0)) && al_equal(xaAirIdentStr(head(a0)), "sym"))))) {
      return xaAirParseSym0AndRest(a0, rest);
    } else if ((al_equal(op, "v.reduce") &&
      (al_equal(n, 2n) || al_equal(n, 3n)) &&
      (symbolp(a0) ||
        stringp(a0) ||
        (pairp(a0) && al_truthy(xaAirProperListP(a0)) && al_equal(xaAirIdentStr(head(a0)), "sym"))))) {
      return xaAirParseSym0AndRest(a0, rest);
    } else if ((al_equal(op, "l.fence") && al_equal(n, 1n) && symbolp(a0))) {
      const s = xaAirIdentStr(a0);
      if ((s === null)) {
        return xaAirErr("air-parse: empty fence ordering");
      } else {
        return xaAirOk([[sym("imm-sym"), s]]);
      }
    } else if (al_equal(op, "h.struct.new")) {
      const k0 = xaAirIdentStr(a0);
      if ((stringp(k0) && (!(xaAirKindInfo(k0) === null)))) {
        const rr = xaAirParseOpListLoop(rest, null);
        if (al_truthy(xaAirErrP(rr))) {
          return rr;
        } else {
          return xaAirOk(cons([sym("imm-kind"), k0], tail(rr)));
        }
      } else {
        return xaAirParseOpListLoop(rawArgs, null);
      }
    } else if ((al_equal(op, "h.struct.get") && al_equal(n, 3n))) {
      const k0 = xaAirIdentStr(a0);
      if ((stringp(k0) && (!(xaAirKindInfo(k0) === null)))) {
        const rr = xaAirParseOpListLoop(rest, null);
        if (al_truthy(xaAirErrP(rr))) {
          return rr;
        } else {
          return xaAirOk(cons([sym("imm-kind"), k0], tail(rr)));
        }
      } else {
        return xaAirParseOpListLoop(rawArgs, null);
      }
    } else if (al_equal(op, "h.case")) {
      const r0 = xaAirParseOperand(a0);
      if (al_truthy(xaAirErrP(r0))) {
        return r0;
      } else {
        const rr = xaAirParseHcaseTail(rest);
        if (al_truthy(xaAirErrP(rr))) {
          return rr;
        } else {
          return xaAirOk(cons(tail(r0), tail(rr)));
        }
      }
    } else {
      return xaAirParseOpListLoop(rawArgs, null);
    }
  }
}

/** Parses a single SSA destination as either a bare name (defaulting to val) or (name type). */
export function xaAirParseDstSpec(spec: unknown): unknown {
  if (symbolp(spec)) {
    const nm = xaAirValIdentStr(spec);
    if ((nm === null)) {
      return xaAirErr("air-parse: invalid dst name");
    } else {
      return xaAirOk([nm, "val"]);
    }
  } else if (stringp(spec)) {
    const nm = xaAirValIdentStr(spec);
    if ((nm === null)) {
      return xaAirErr("air-parse: invalid dst name");
    } else {
      return xaAirOk([nm, "val"]);
    }
  } else if ((pairp(spec) && al_truthy(xaAirProperListP(spec)) && al_equal(xaListLen(spec), 2n))) {
    const nm = xaAirValIdentStr(head(spec));
    if ((nm === null)) {
      return xaAirErr("air-parse: dst name must be non-empty symbol or string (not t)");
    } else {
      const tr = xaAirParseType(nth(1n, spec));
      if (al_truthy(xaAirErrP(tr))) {
        return tr;
      } else {
        return xaAirOk([nm, tail(tr)]);
      }
    }
  } else {
    return xaAirErr("air-parse: malformed dst spec");
  }
}

/** Tail-recursively parses a multi-destination list for instructions returning multiple SSA values. */
export function xaAirParseDstsLoop(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return xaAirOk(reverse(acc));
  } else {
    const dr = xaAirParseDstSpec(head(xs));
    if (al_truthy(xaAirErrP(dr))) {
      return dr;
    } else {
      return xaAirParseDstsLoop(tail(xs), cons(tail(dr), acc));
    }
  }
}

/** Disambiguates a single typed destination (v i64) from a 2-element list of untyped destinations. */
export function xaAirSingleTypedDstP(dstForm: unknown): unknown {
  if ((pairp(dstForm) && al_truthy(xaAirProperListP(dstForm)) && al_equal(xaListLen(dstForm), 2n))) {
    const nm = head(dstForm);
    const ty = nth(1n, dstForm);
    return (
      al_bool((!(xaAirValIdentStr(nm) === null))) &&
      al_bool((!al_truthy(xaAirErrP(xaAirParseType(ty)))))
    );
  } else {
    return null;
  }
}

/** Parses the destination clause of (= dst ...) for bare, single-typed, or multi-value bindings. */
export function xaAirParseDsts(dstForm: unknown): unknown {
  if ((dstForm === null)) {
    return xaAirOk(null);
  } else if (symbolp(dstForm)) {
    const nm = xaAirValIdentStr(dstForm);
    if ((nm === null)) {
      return xaAirErr("air-parse: invalid dst name");
    } else {
      return xaAirOk([[nm, "val"]]);
    }
  } else if (al_truthy(xaAirSingleTypedDstP(dstForm))) {
    const tr = xaAirParseType(nth(1n, dstForm));
    return xaAirOk([[xaAirValIdentStr(head(dstForm)), tail(tr)]]);
  } else if ((pairp(dstForm) && al_truthy(xaAirProperListP(dstForm)))) {
    return xaAirParseDstsLoop(dstForm, null);
  } else {
    return xaAirErr("air-parse: malformed dst list");
  }
}

/** Parses a single AIR instruction in either (= dst (op ...)) or void (op ...) form with trailing clauses. */
export function xaAirParseInst(form: unknown): unknown {
  if ((!(pairp(form) && al_truthy(xaAirProperListP(form))))) {
    return xaAirErr("air-parse: malformed instruction");
  } else {
    const hd = xaAirIdentStr(head(form));
    if (al_equal(hd, "=")) {
      if ((xaListLen(form) < 3n)) {
        return xaAirErr("air-parse: (= dst (op ...)) requires dst and op form");
      } else {
        const dr = xaAirParseDsts(nth(1n, form));
        const opform = nth(2n, form);
        const clauses = tail(tail(tail(form)));
        if (al_truthy(xaAirErrP(dr))) {
          return dr;
        } else if ((tail(dr) === null)) {
          return xaAirErr("air-parse: = requires at least one destination");
        } else if ((!(pairp(opform) && al_truthy(xaAirProperListP(opform))))) {
          return xaAirErr("air-parse: expected (op args...) in =");
        } else {
          const op = xaAirIdentStr(head(opform));
          if ((op === null)) {
            return xaAirErr("air-parse: op must be non-empty symbol or string");
          } else {
            const ar = xaAirParseOpArgs(op, tail(opform));
            const cr = xaAirParseClausesLoop(clauses, null, null, null);
            if (al_truthy(xaAirErrP(ar))) {
              return ar;
            } else if (al_truthy(xaAirErrP(cr))) {
              return cr;
            } else {
              const cinfo = tail(cr);
              return xaAirOk(xaAirMkInst(tail(dr), op, tail(ar), nth(0n, cinfo), nth(1n, cinfo), nth(2n, cinfo)));
            }
          }
        }
      }
    } else {
      const split = xaAirSplitTailClausesLoop(reverse(tail(form)), null);
      const rawArgs = head(split);
      const clauses = tail(split);
      if ((hd === null)) {
        return xaAirErr("air-parse: op must be non-empty symbol or string");
      } else {
        const ar = xaAirParseOpArgs(hd, rawArgs);
        const cr = xaAirParseClausesLoop(clauses, null, null, null);
        if (al_truthy(xaAirErrP(ar))) {
          return ar;
        } else if (al_truthy(xaAirErrP(cr))) {
          return cr;
        } else {
          const cinfo = tail(cr);
          return xaAirOk(xaAirMkInst(null, hd, tail(ar), nth(0n, cinfo), nth(1n, cinfo), nth(2n, cinfo)));
        }
      }
    }
  }
}

/** Parses a jump terminator supporting both (jump (blk args...)) and shorthand (jump blk args...). */
export function xaAirParseJumpTerm(rawArgs: unknown): unknown {
  if ((rawArgs === null)) {
    return xaAirErr("air-parse: jump requires target block");
  } else if ((al_equal(xaListLen(rawArgs), 1n) && pairp(head(rawArgs)))) {
    const br1 = xaAirParseBlkRef(head(rawArgs));
    if (al_truthy(xaAirErrP(br1))) {
      return br1;
    } else {
      return xaAirOk([tail(br1)]);
    }
  } else {
    const bn = xaAirIdentStr(head(rawArgs));
    if ((bn === null)) {
      return xaAirErr("air-parse: jump target must be block name");
    } else {
      const ar = xaAirParseBlkRefArgs(tail(rawArgs), null);
      if (al_truthy(xaAirErrP(ar))) {
        return ar;
      } else {
        return xaAirOk([[sym("blk-ref"), bn, tail(ar)]]);
      }
    }
  }
}

/** Parses a conditional br terminator's condition operand and true/false block references. */
export function xaAirParseBrTerm(rawArgs: unknown): unknown {
  if ((!(al_equal(xaListLen(rawArgs), 3n)))) {
    return xaAirErr("air-parse: br requires cond and 2 branch targets");
  } else {
    const cnd = xaAirParseOperand(nth(0n, rawArgs));
    const b1 = xaAirParseBlkRef(nth(1n, rawArgs));
    const b2 = xaAirParseBlkRef(nth(2n, rawArgs));
    if (al_truthy(xaAirErrP(cnd))) {
      return cnd;
    } else if (al_truthy(xaAirErrP(b1))) {
      return b1;
    } else if (al_truthy(xaAirErrP(b2))) {
      return b2;
    } else {
      return xaAirOk([tail(cnd), tail(b1), tail(b2)]);
    }
  }
}

/** Splits flat switch arguments at the (default ...) clause into arms, default, and trailing clauses. */
export function xaAirSplitSwitchFlat(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return xaAirErr("air-parse: switch missing (default ...) clause");
  } else if (al_truthy(xaAirDefaultClauseP(head(xs)))) {
    return xaAirOk([reverse(acc), head(xs), tail(xs)]);
  } else {
    return xaAirSplitSwitchFlat(tail(xs), cons(head(xs), acc));
  }
}

/** Parses a switch terminator in grouped or flat arm syntax along with its default target and clauses. */
export function xaAirParseSwitchTerm(rawArgs: unknown): unknown {
  if ((xaListLen(rawArgs) < 2n)) {
    return xaAirErr("air-parse: switch requires value, arms, and default");
  } else {
    const vr = xaAirParseOperand(head(rawArgs));
    const rest = tail(rawArgs);
    if (al_truthy(xaAirErrP(vr))) {
      return vr;
    } else {
      const r1 = head(rest);
      if ((al_truthy(xaAirGroupedSwArmsP(r1)) &&
        (xaListLen(rest) >= 2n) &&
        al_truthy(xaAirDefaultClauseP(nth(1n, rest))))) {
        const ar = xaAirParseSwArmsLoop(r1, null);
        const dr = xaAirParseBlkRef(nth(1n, nth(1n, rest)));
        const cr = xaAirParseClausesLoop(tail(tail(rest)), null, null, null);
        if (al_truthy(xaAirErrP(ar))) {
          return ar;
        } else if (al_truthy(xaAirErrP(dr))) {
          return dr;
        } else if (al_truthy(xaAirErrP(cr))) {
          return cr;
        } else {
          return xaAirOk([cons(tail(vr), xaAppendFast(tail(ar), [tail(dr)])), tail(cr)]);
        }
      } else {
        const sr = xaAirSplitSwitchFlat(rest, null);
        if (al_truthy(xaAirErrP(sr))) {
          return sr;
        } else {
          const sinfo = tail(sr);
          const ar = xaAirParseSwArmsLoop(nth(0n, sinfo), null);
          const dr = xaAirParseBlkRef(nth(1n, nth(1n, sinfo)));
          const cr = xaAirParseClausesLoop(nth(2n, sinfo), null, null, null);
          if (al_truthy(xaAirErrP(ar))) {
            return ar;
          } else if (al_truthy(xaAirErrP(dr))) {
            return dr;
          } else if (al_truthy(xaAirErrP(cr))) {
            return cr;
          } else {
            return xaAirOk([cons(tail(vr), xaAppendFast(tail(ar), [tail(dr)])), tail(cr)]);
          }
        }
      }
    }
  }
}

/** Validates that a parsed terminator carries no (facts ...) clause and constructs the air-term record. */
export function xaAirFinishTerm(op: unknown, args: unknown, ci: unknown): unknown {
  if ((!(nth(0n, ci) === null))) {
    return xaAirErr("air-parse: terminators cannot have (facts ...) clause");
  } else {
    return xaAirOk(xaAirMkTerm(op, args, nth(1n, ci), nth(2n, ci)));
  }
}

/** Parses a basic block's final terminator form (br, switch, jump, ret, tailcall, trap, unreachable, h.catch-ret). */
export function xaAirParseTerm(form: unknown): unknown {
  if ((!(pairp(form) && al_truthy(xaAirProperListP(form))))) {
    return xaAirErr("air-parse: malformed terminator");
  } else {
    const op = xaAirIdentStr(head(form));
    if ((op === null)) {
      return xaAirErr("air-parse: terminator op must be symbol or string");
    } else if (al_equal(op, "=")) {
      return xaAirErr("air-parse: block cannot end with = instruction");
    } else if (al_equal(op, "br")) {
      const raw = tail(form);
      if ((xaListLen(raw) < 3n)) {
        return xaAirErr("air-parse: br requires cond and 2 targets");
      } else {
        const fixed = [nth(0n, raw), nth(1n, raw), nth(2n, raw)];
        const clauses = tail(tail(tail(raw)));
        const brr = xaAirParseBrTerm(fixed);
        const cr = xaAirParseClausesLoop(clauses, null, null, null);
        if (al_truthy(xaAirErrP(brr))) {
          return brr;
        } else if (al_truthy(xaAirErrP(cr))) {
          return cr;
        } else {
          return xaAirFinishTerm(op, tail(brr), tail(cr));
        }
      }
    } else if (al_equal(op, "switch")) {
      const swr = xaAirParseSwitchTerm(tail(form));
      if (al_truthy(xaAirErrP(swr))) {
        return swr;
      } else {
        const swi = tail(swr);
        return xaAirFinishTerm(op, nth(0n, swi), nth(1n, swi));
      }
    } else if (al_equal(op, "jump")) {
      const raw = tail(form);
      if ((raw === null)) {
        return xaAirErr("air-parse: jump requires target block");
      } else {
        const split = xaAirSplitTailClausesLoop(reverse(tail(raw)), null);
        const rawArgs = cons(head(raw), head(split));
        const clauses = tail(split);
        const ar = xaAirParseJumpTerm(rawArgs);
        const cr = xaAirParseClausesLoop(clauses, null, null, null);
        if (al_truthy(xaAirErrP(ar))) {
          return ar;
        } else if (al_truthy(xaAirErrP(cr))) {
          return cr;
        } else {
          return xaAirFinishTerm(op, tail(ar), tail(cr));
        }
      }
    } else {
      const split = xaAirSplitTailClausesLoop(reverse(tail(form)), null);
      const rawArgs = head(split);
      const clauses = tail(split);
      const ar = xaAirParseOpArgs(op, rawArgs);
      const cr = xaAirParseClausesLoop(clauses, null, null, null);
      if (al_truthy(xaAirErrP(ar))) {
        return ar;
      } else if (al_truthy(xaAirErrP(cr))) {
        return cr;
      } else {
        return xaAirFinishTerm(op, tail(ar), tail(cr));
      }
    }
  }
}

/** Tests whether an opcode mnemonic names a block terminator rather than an ordinary instruction. */
export function xaAirTermOpP(op: unknown): unknown {
  const info = xaAirOpInfoTerm(op);
  return al_bool((!(info === null)));
}

/** Tail-recursively parses a list of non-empty symbol or string attribute tags. */
export function xaAirParseStrAttrsLoop(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return xaAirOk(reverse(acc));
  } else {
    const s = xaAirIdentStr(head(xs));
    if (stringp(s)) {
      return xaAirParseStrAttrsLoop(tail(xs), cons(s, acc));
    } else {
      return xaAirErr("air-parse: attr must be non-empty symbol or string");
    }
  }
}

/** Parses a block's body forms into sequential instructions and requires the final form to be a terminator. */
export function xaAirParseBlkInstsLoop(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return xaAirErr("air-parse: block missing terminator");
  } else if ((tail(xs) === null)) {
    const lastf = head(xs);
    if ((!(pairp(lastf) && al_truthy(xaAirProperListP(lastf))))) {
      return xaAirErr("air-parse: malformed block terminator");
    } else {
      const hd = xaAirIdentStr(head(lastf));
      if (al_equal(hd, "=")) {
        return xaAirErr("air-parse: block cannot end with = instruction");
      } else if ((stringp(hd) && (!al_truthy(xaAirTermOpP(hd))) && (!(xaAirOpInfo(hd) === null)))) {
        return xaAirErr(("air-parse: block missing terminator after " + hd));
      } else {
        const tr = xaAirParseTerm(lastf);
        if (al_truthy(xaAirErrP(tr))) {
          return tr;
        } else {
          return xaAirOk(cons(reverse(acc), tail(tr)));
        }
      }
    }
  } else {
    const ir = xaAirParseInst(head(xs));
    if (al_truthy(xaAirErrP(ir))) {
      return ir;
    } else {
      return xaAirParseBlkInstsLoop(tail(xs), cons(tail(ir), acc));
    }
  }
}

/** Parses a (block name (params...) [(attrs ...)] insts... term) form into an air-blk record. */
export function xaAirParseBlock(form: unknown, blkId: unknown): unknown {
  if ((!(pairp(form) && al_truthy(xaAirProperListP(form)) && (xaListLen(form) >= 4n)))) {
    return xaAirErr("air-parse: malformed block form");
  } else {
    const hd = xaAirIdentStr(head(form));
    const bname = xaAirIdentStr(nth(1n, form));
    const pforms = nth(2n, form);
    const rest = tail(tail(tail(form)));
    if ((!(al_equal(hd, "block")))) {
      return xaAirErr("air-parse: expected (block ...)");
    } else if ((bname === null)) {
      return xaAirErr("air-parse: block name must be non-empty symbol or string");
    } else if ((!al_truthy(xaAirProperListP(pforms)))) {
      return xaAirErr("air-parse: block params must be a proper list");
    } else {
      const pr = xaAirParseParamsLoop(pforms, null);
      if (al_truthy(xaAirErrP(pr))) {
        return pr;
      } else {
        const hasAttrs = (
          pairp(rest)
            ? (
              pairp(head(rest))
                ? (
                  al_truthy(xaAirProperListP(head(rest)))
                    ? al_equal(xaAirIdentStr(head(head(rest))), "attrs")
                    : null
                )
                : null
            )
            : null
        );
        const ar = (al_truthy(hasAttrs) ? xaAirParseStrAttrsLoop(tail(head(rest)), null) : xaAirOk(null));
        const body = (al_truthy(hasAttrs) ? tail(rest) : rest);
        if (al_truthy(xaAirErrP(ar))) {
          return ar;
        } else {
          const br1 = xaAirParseBlkInstsLoop(body, null);
          if (al_truthy(xaAirErrP(br1))) {
            return br1;
          } else {
            const ilist = head(tail(br1));
            const term = tail(tail(br1));
            return xaAirOk(xaAirMkBlk(blkId, bname, tail(pr), xaAirListToVec(ilist), term, tail(ar)));
          }
        }
      }
    }
  }
}

/** Registers block parameter SSA bindings into the function value table, rejecting duplicate names. */
export function xaAirRegParamsValtbl(params: unknown, blkId: unknown, valtbl: unknown, valordRev: unknown, vid: unknown): unknown {
  if ((params === null)) {
    return xaAirOk([valtbl, valordRev, vid]);
  } else {
    const p = head(params);
    const pname = nth(0n, p);
    const pty = nth(1n, p);
    const pfacts = nth(2n, p);
    if (al_truthy(xaSbHasP(pname, valtbl))) {
      return xaAirErr(("air-parse: duplicate SSA value " + pname));
    } else {
      return xaAirRegParamsValtbl(tail(params), blkId, xaSbPut(pname, [vid, pty, pfacts, blkId, -1n, "param"], valtbl), cons(pname, valordRev), al_wrap((vid + 1n)));
    }
  }
}

/** Registers an instruction's SSA destination bindings into the value table, rejecting duplicate names. */
export function xaAirRegDstsValtbl(dsts: unknown, op: unknown, facts: unknown, blkId: unknown, idx: unknown, valtbl: unknown, valordRev: unknown, vid: unknown): unknown {
  if ((dsts === null)) {
    return xaAirOk([valtbl, valordRev, vid]);
  } else {
    const d = head(dsts);
    const dname = nth(0n, d);
    const dty = nth(1n, d);
    if (al_truthy(xaSbHasP(dname, valtbl))) {
      return xaAirErr(("air-parse: duplicate SSA value " + dname));
    } else {
      return xaAirRegDstsValtbl(tail(dsts), op, facts, blkId, idx, xaSbPut(dname, [vid, dty, facts, blkId, idx, op], valtbl), cons(dname, valordRev), al_wrap((vid + 1n)));
    }
  }
}

/** Walks all instructions in a block to populate the function's SSA value table and definition order. */
export function xaAirRegInstsValtbl(insts: unknown, i: unknown, n: unknown, blkId: unknown, valtbl: unknown, valordRev: unknown, vid: unknown): unknown {
  if ((i >= n)) {
    return xaAirOk([valtbl, valordRev, vid]);
  } else {
    const ins = al_vec_ref(insts, i);
    const dsts = xaAirInstDsts(ins);
    const op = xaAirInstOp(ins);
    const facts = xaAirInstFacts(ins);
    const str_2 = xaAirRegDstsValtbl(dsts, op, facts, blkId, i, valtbl, valordRev, vid);
    if (al_truthy(xaAirErrP(str_2))) {
      return str_2;
    } else {
      const st = tail(str_2);
      return xaAirRegInstsValtbl(insts, al_wrap((i + 1n)), n, blkId, nth(0n, st), nth(1n, st), nth(2n, st));
    }
  }
}

/** Parses all blocks in a function while building its value table, definition order, and block-name index. */
export function xaAirParseBlocksLoop(bforms: unknown, blkId: unknown, blkAcc: unknown, valtbl: unknown, valordRev: unknown, vid: unknown, blkidx: unknown): unknown {
  if ((bforms === null)) {
    return xaAirOk([reverse(blkAcc), valtbl, reverse(valordRev), blkidx]);
  } else {
    const br1 = xaAirParseBlock(head(bforms), blkId);
    if (al_truthy(xaAirErrP(br1))) {
      return br1;
    } else {
      const blk = tail(br1);
      const bname = xaAirBlkName(blk);
      const nblkidx = ((!(al_truthy(xaSbHasP(bname, blkidx)))) ? xaSbPut(bname, blkId, blkidx) : blkidx);
      const stpr = xaAirRegParamsValtbl(xaAirBlkParams(blk), blkId, valtbl, valordRev, vid);
      if (al_truthy(xaAirErrP(stpr))) {
        return stpr;
      } else {
        const stp = tail(stpr);
        const insts = xaAirBlkInsts(blk);
        const stir = xaAirRegInstsValtbl(insts, 0n, al_len(insts), blkId, nth(0n, stp), nth(1n, stp), nth(2n, stp));
        if (al_truthy(xaAirErrP(stir))) {
          return stir;
        } else {
          const sti = tail(stir);
          return xaAirParseBlocksLoop(tail(bforms), al_wrap((blkId + 1n)), cons(blk, blkAcc), nth(0n, sti), nth(1n, sti), nth(2n, sti), nblkidx);
        }
      }
    }
  }
}

/** Validates that an (entry ...) function attribute lists at least one valid exported alias. */
export function xaAirEntryAttrValidP(xs: unknown): unknown {
  return (pairp(xs) ? xaAirEntryAliasesOkP(xs) : null);
}

/** Checks that every entry-point alias in an (entry ...) attribute is a non-empty string or non-t symbol. */
export function xaAirEntryAliasesOkP(xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else {
    const a = head(xs);
    if (((stringp(a) && (al_len(a) > 0n)) ||
      (symbolp(a) && (!(al_equal(a, true))) && (al_len(symbolToString(a)) > 0n)))) {
      return xaAirEntryAliasesOkP(tail(xs));
    } else {
      return null;
    }
  }
}

/** Parses a function's (attrs ...) clause, folding effects/caps bitmasks and preserving extra attributes. */
export function xaAirParseFnAttrsLoop(xs: unknown, effs: unknown, caps: unknown, attrs: unknown): unknown {
  if ((xs === null)) {
    return xaAirOk([effs, caps, reverse(attrs)]);
  } else {
    const x = head(xs);
    if (al_truthy(xaAirReservedFnAttrP(x))) {
      return xaAirErr(xaCat3("air-parse: reserved (", xaAirIdentStr((pairp(x) ? head(x) : x)), " ...) clause"));
    } else if ((pairp(x) && al_truthy(xaAirProperListP(x)) && al_equal(xaAirIdentStr(head(x)), "effects"))) {
      const er = xaAirParseEffsLoop(tail(x), effs);
      if (al_truthy(xaAirErrP(er))) {
        return er;
      } else {
        return xaAirParseFnAttrsLoop(tail(xs), tail(er), caps, attrs);
      }
    } else if ((pairp(x) && al_truthy(xaAirProperListP(x)) && al_equal(xaAirIdentStr(head(x)), "caps"))) {
      const cr = xaAirParseCapsLoop(tail(x), caps);
      if (al_truthy(xaAirErrP(cr))) {
        return cr;
      } else {
        return xaAirParseFnAttrsLoop(tail(xs), effs, tail(cr), attrs);
      }
    } else if ((pairp(x) && al_truthy(xaAirProperListP(x)) && al_equal(xaAirIdentStr(head(x)), "entry"))) {
      if (al_truthy(xaAirEntryAttrValidP(tail(x)))) {
        return xaAirParseFnAttrsLoop(tail(xs), effs, caps, cons(cons(sym("entry"), tail(x)), attrs));
      } else {
        return xaAirErr("air-parse: (entry ...) requires non-empty string or symbol aliases");
      }
    } else if ((symbolp(x) || stringp(x))) {
      const s = xaAirIdentStr(x);
      if (stringp(s)) {
        return xaAirParseFnAttrsLoop(tail(xs), effs, caps, cons(s, attrs));
      } else {
        return xaAirErr("air-parse: empty function attr");
      }
    } else if ((pairp(x) && al_truthy(xaAirProperListP(x)))) {
      return xaAirParseFnAttrsLoop(tail(xs), effs, caps, cons(x, attrs));
    } else {
      return xaAirErr("air-parse: invalid function attr");
    }
  }
}

/** Parses a (func name (params) [-> (rets)] [(attrs ...)] blocks...) form into an air-fn record. */
export function xaAirParseFunc(form: unknown): unknown {
  if ((!(pairp(form) && al_truthy(xaAirProperListP(form)) && (xaListLen(form) >= 4n)))) {
    return xaAirErr("air-parse: malformed func form");
  } else {
    const hd = xaAirIdentStr(head(form));
    const fname = xaAirIdentStr(nth(1n, form));
    const pforms = nth(2n, form);
    const afterP = tail(tail(tail(form)));
    if ((!(al_equal(hd, "func")))) {
      return xaAirErr("air-parse: expected (func ...)");
    } else if ((fname === null)) {
      return xaAirErr("air-parse: func name must be non-empty symbol or string");
    } else if ((!al_truthy(xaAirProperListP(pforms)))) {
      return xaAirErr("air-parse: func params must be a proper list");
    } else {
      const pr = xaAirParseParamsLoop(pforms, null);
      if (al_truthy(xaAirErrP(pr))) {
        return pr;
      } else {
        const dpr = xaAirCheckDupParamsLoop(tail(pr), null);
        if (al_truthy(xaAirErrP(dpr))) {
          return dpr;
        } else {
          const hasArrow = (pairp(afterP) && al_equal(xaAirIdentStr(head(afterP)), "->"));
          const rr = (
            al_truthy(hasArrow)
              ? (
                (pairp(tail(afterP)) && al_truthy(xaAirProperListP(nth(1n, afterP))))
                  ? xaAirParseRetsLoop(nth(1n, afterP), null)
                  : xaAirErr("air-parse: -> must be followed by proper return type list")
              )
              : xaAirOk(null)
          );
          const body0 = (al_truthy(hasArrow) ? tail(tail(afterP)) : afterP);
          if (al_truthy(xaAirErrP(rr))) {
            return rr;
          } else {
            const hasAttrs = (
              pairp(body0)
                ? (
                  pairp(head(body0))
                    ? (
                      al_truthy(xaAirProperListP(head(body0)))
                        ? al_equal(xaAirIdentStr(head(head(body0))), "attrs")
                        : null
                    )
                    : null
                )
                : null
            );
            const ar = (
              al_truthy(hasAttrs)
                ? xaAirParseFnAttrsLoop(tail(head(body0)), 0n, 0n, null)
                : xaAirOk([0n, 0n, null])
            );
            const bforms = (al_truthy(hasAttrs) ? tail(body0) : body0);
            if (al_truthy(xaAirErrP(ar))) {
              return ar;
            } else if ((bforms === null)) {
              return xaAirErr("air-parse: func requires at least one block");
            } else {
              const br1 = xaAirParseBlocksLoop(bforms, 0n, null, null, null, 0n, null);
              if (al_truthy(xaAirErrP(br1))) {
                return br1;
              } else {
                const ai = tail(ar);
                const bi = tail(br1);
                return xaAirOk(
                  xaAirMkFn(
                    fname,
                    tail(pr),
                    tail(rr),
                    nth(0n, ai),
                    nth(1n, ai),
                    xaAirListToVec(nth(0n, bi)),
                    nth(1n, bi),
                    nth(2n, bi),
                    nth(3n, bi),
                    nth(2n, ai)
                  )
                );
              }
            }
          }
        }
      }
    }
  }
}

/** Tests whether a value is a non-float integer in the unsigned byte range 0..255. */
export function xaAirVByteIntP(x: unknown): unknown {
  return (numberp(x) && (al_bool((!f64p(x))) && (al_bool((x >= 0n)) && al_bool((x <= 255n)))));
}

/** Validates that a proper list contains only unsigned byte integers (0..255) for static data payloads. */
export function xaAirVByteListOkP(xs: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if (pairp(xs)) {
    if (al_truthy(xaAirVByteIntP(head(xs)))) {
      return xaAirVByteListOkP(tail(xs));
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Tail-recursively verifies that every element of a vector is an unsigned byte (0..255). */
export function xaAirVByteVecOkLoop(v: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else if (al_truthy(xaAirVByteIntP(al_vec_ref(v, i)))) {
    return xaAirVByteVecOkLoop(v, al_wrap((i + 1n)), n);
  } else {
    return null;
  }
}

/** Tests whether a value is a vector of valid unsigned bytes (0..255). */
export function xaAirVByteVecOkP(v: unknown): unknown {
  return (vecp(v) ? xaAirVByteVecOkLoop(v, 0n, al_len(v)) : null);
}

/** Validates static (data ...) payload shapes for bytes (string/byte-list/byte-vec) and raw (plus integers). */
export function xaAirVDataPayloadOkP(kind: unknown, payload: unknown): unknown {
  if (al_equal(kind, "bytes")) {
    return (stringp(payload) ? true : al_or(xaAirVByteListOkP(payload), () => xaAirVByteVecOkP(payload)));
  } else if (al_equal(kind, "raw")) {
    return (
      (numberp(payload) && (!f64p(payload)))
        ? true
        : (stringp(payload) ? true : al_or(xaAirVByteListOkP(payload), () => xaAirVByteVecOkP(payload)))
    );
  } else {
    return true;
  }
}

/** Checks whether a static data kind is a known heap header kind, bytes, or raw. */
export function xaAirDataKindValidP(k: unknown): unknown {
  return (al_bool((!(xaAirKindInfo(k) === null))) || (al_equal(k, "bytes") || al_equal(k, "raw")));
}

/** Parses a module-level (data label kind payload) declaration after validating its kind and payload. */
export function xaAirParseData(form: unknown): unknown {
  if ((!(pairp(form) && al_truthy(xaAirProperListP(form)) && al_equal(xaListLen(form), 4n)))) {
    return xaAirErr("air-parse: (data LABEL KIND PAYLOAD) expects 3 arguments");
  } else {
    const lbl = xaAirIdentStr(nth(1n, form));
    const kind = xaAirIdentStr(nth(2n, form));
    const payload = nth(3n, form);
    if (((!stringp(lbl)) || (!stringp(kind)))) {
      return xaAirErr("air-parse: data label and kind must be non-empty symbols or strings");
    } else if ((!al_truthy(xaAirDataKindValidP(kind)))) {
      return xaAirErr(("air-parse: invalid data kind " + kind));
    } else if ((!(al_truthy(xaAirVDataPayloadOkP(kind, payload))))) {
      return xaAirErr(xaCat4("air-parse: invalid ", kind, " data payload on ", lbl));
    } else {
      return xaAirOk([lbl, kind, payload]);
    }
  }
}

/** Partitions top-level module body forms into (attrs ...), (data ...), and (func ...) lists. */
export function xaAirParseModItems(items: unknown, dataAcc: unknown, fnAcc: unknown, attrAcc: unknown): unknown {
  if ((items === null)) {
    return xaAirOk([reverse(dataAcc), reverse(fnAcc), reverse(attrAcc)]);
  } else {
    const it = head(items);
    if ((!(pairp(it) && al_truthy(xaAirProperListP(it))))) {
      return xaAirErr("air-parse: malformed module item");
    } else {
      const hd = xaAirIdentStr(head(it));
      if (al_equal(hd, "attrs")) {
        const ar = xaAirParseStrAttrsLoop(tail(it), null);
        if (al_truthy(xaAirErrP(ar))) {
          return ar;
        } else {
          return xaAirParseModItems(tail(items), dataAcc, fnAcc, xaRevPrepend(tail(ar), attrAcc));
        }
      } else if (al_equal(hd, "data")) {
        const dr = xaAirParseData(it);
        if (al_truthy(xaAirErrP(dr))) {
          return dr;
        } else {
          return xaAirParseModItems(tail(items), cons(tail(dr), dataAcc), fnAcc, attrAcc);
        }
      } else if (al_equal(hd, "func")) {
        const fr = xaAirParseFunc(it);
        if (al_truthy(xaAirErrP(fr))) {
          return fr;
        } else {
          return xaAirParseModItems(tail(items), dataAcc, cons(tail(fr), fnAcc), attrAcc);
        }
      } else {
        return xaAirErr(("air-parse: unknown module item " + (stringp(hd) ? hd : "")));
      }
    }
  }
}

/** Parses an (air-module name ...) S-expression into a complete air-mod record. */
export function xaAirParseMod(form: unknown): unknown {
  if ((!(pairp(form) && al_truthy(xaAirProperListP(form)) && (xaListLen(form) >= 2n)))) {
    return xaAirErr("air-parse: expected (air-module NAME ...)");
  } else {
    const hd = xaAirIdentStr(head(form));
    const mname = xaAirIdentStr(nth(1n, form));
    if ((!(al_equal(hd, "air-module")))) {
      return xaAirErr("air-parse: expected air-module");
    } else if ((mname === null)) {
      return xaAirErr("air-parse: module name must be non-empty symbol or string");
    } else {
      const ir = xaAirParseModItems(tail(tail(form)), null, null, null);
      if (al_truthy(xaAirErrP(ir))) {
        return ir;
      } else {
        const info = tail(ir);
        return xaAirOk(xaAirMkMod(mname, nth(0n, info), nth(1n, info), nth(2n, info)));
      }
    }
  }
}

/** Reads textual AIR source via xa-std-parse-lisp and parses its single top-level air-module. */
export function xaAirParseStr(src: unknown): unknown {
  if ((!stringp(src))) {
    return xaAirErr("air-parse: expected string source");
  } else {
    const forms = xaStdParseLisp(src);
    if ((forms === null)) {
      return xaAirErr("air-parse: empty input");
    } else if ((!al_truthy(xaAirProperListP(forms)))) {
      return xaAirErr("air-parse: malformed top-level forms");
    } else if (pairp(tail(forms))) {
      return xaAirErr("air-parse: expected single air-module form");
    } else {
      return xaAirParseMod(head(forms));
    }
  }
}

/** Renders a normalized scalar or SIMD vector AIR type to its canonical S-expression string. */
export function xaAirFmtType(ty: unknown): string {
  if (stringp(ty)) {
    return xaAirSymRepr(ty);
  } else if ((pairp(ty) && al_equal(head(ty), sym("vec")))) {
    return xaCat5("(v ", xaAirSymRepr(nth(1n, ty)), " ", numberToString(nth(2n, ty)), ")");
  } else {
    return "val";
  }
}

/** Renders an atomic or structured AIR refinement fact (kind, tag, range, len-of, len-is, len-class) to canonical text. */
export function xaAirFmtFact(f: unknown): string {
  if (stringp(f)) {
    return xaAirSymRepr(f);
  } else if (pairp(f)) {
    const hd = head(f);
    if (al_equal(hd, "kind")) {
      return ("(kind " + (xaAirSymRepr(nth(1n, f)) + ")"));
    } else if (al_equal(hd, "tag")) {
      return ("(tag " + (numberToString(nth(1n, f)) + ")"));
    } else if (al_equal(hd, "range")) {
      return xaCat5("(range ", numberToString(nth(1n, f)), " ", numberToString(nth(2n, f)), ")");
    } else if (al_equal(hd, "len-of")) {
      return ("(len-of " + (xaAirSymRepr(nth(1n, f)) + ")"));
    } else if (al_equal(hd, "len-is")) {
      return ("(len-is " + (numberToString(nth(1n, f)) + ")"));
    } else if (al_equal(hd, "len-class")) {
      return ("(len-class " + (xaAirSymRepr(nth(1n, f)) + ")"));
    } else if ((al_equal(hd, "len-lin") || al_equal(hd, "shape") || al_equal(hd, "cert"))) {
      return xaAirWproofFmtFact(f);
    } else {
      return xaStdFormatSexp(f);
    }
  } else {
    return xaStdFormatSexp(f);
  }
}

/** Tail-recursively formats a list of refinement facts into printable strings. */
export function xaAirFmtFactsLoop(fs: readonly unknown[], acc: XaAirStrList): XaAirStrList {
  return xaAirMapListLoop(xaAirFmtFact, fs, acc);
}

/** Formats a function or block parameter as (name type) or (name type (facts...)). */
export function xaAirFmtParam(p: readonly unknown[]): string {
  const nm = xaAirSymRepr(nth(0n, p));
  const ty = xaAirFmtType(nth(1n, p));
  const fs = nth(2n, p);
  if ((fs === null)) {
    return xaCat5("(", nm, " ", ty, ")");
  } else {
    return xaCat5("(", nm, " ", ty, xaCat3(" (", xaAirJoinSp(xaAirFmtFactsLoop(fs, null)), "))"));
  }
}

/** Formats a parameter list as a parenthesized, space-separated sequence. */
export function xaAirFmtParamsLoop(ps: readonly unknown[], acc: XaAirStrList): string {
  if ((ps === null)) {
    return xaCat3("(", xaAirJoinSp(reverse(acc)), ")");
  } else {
    return xaAirFmtParamsLoop(tail(ps), cons(xaAirFmtParam(head(ps)), acc));
  }
}

/** Formats a function's return type list as a parenthesized, space-separated sequence. */
export function xaAirFmtRetsLoop(rs: readonly unknown[], acc: XaAirStrList): string {
  if ((rs === null)) {
    return xaCat3("(", xaAirJoinSp(reverse(acc)), ")");
  } else {
    return xaAirFmtRetsLoop(tail(rs), cons(xaAirFmtType(head(rs)), acc));
  }
}

/** Renders a float immediate as (f literal) for hex/numeric literals or (f "str") for special values. */
export function xaAirFmtImmF(s: string): string {
  if ((al_truthy(xaAirHexImmP(s)) || al_truthy(xaStdFlLitP(s)))) {
    return xaCat3("(f ", s, ")");
  } else {
    return xaCat3("(f ", xaStdEscapeStr(s), ")");
  }
}

/** Renders a non-block-ref AIR operand (SSA var or tagged immediate) into canonical syntax. */
export function xaAirFmtSimpleOperand(opnd: unknown): string {
  if ((!pairp(opnd))) {
    return xaStdFormatSexp(opnd);
  } else {
    const tag = head(opnd);
    if (al_equal(tag, sym("var"))) {
      return xaAirSymRepr(nth(1n, opnd));
    } else if (al_equal(tag, sym("imm-i"))) {
      return xaCat3("(i ", numberToString(nth(1n, opnd)), ")");
    } else if (al_equal(tag, sym("imm-f"))) {
      return xaAirFmtImmF(nth(1n, opnd));
    } else if (al_equal(tag, sym("imm-nil"))) {
      return "nil";
    } else if (al_equal(tag, sym("imm-t"))) {
      return "t";
    } else if (al_equal(tag, sym("imm-sym"))) {
      return xaCat3("(sym ", xaAirSymRepr(nth(1n, opnd)), ")");
    } else if (al_equal(tag, sym("imm-str"))) {
      return xaCat3("(str ", xaStdEscapeStr(nth(1n, opnd)), ")");
    } else if (al_equal(tag, sym("imm-data"))) {
      return xaCat3("(data ", xaAirSymRepr(nth(1n, opnd)), ")");
    } else if (al_equal(tag, sym("imm-type"))) {
      return xaCat3("(type ", xaAirFmtType(nth(1n, opnd)), ")");
    } else if (al_equal(tag, sym("imm-kind"))) {
      return xaCat3("(kind ", xaAirSymRepr(nth(1n, opnd)), ")");
    } else if (al_equal(tag, sym("imm-fact"))) {
      return xaCat3("(fact ", xaAirFmtFact(nth(1n, opnd)), ")");
    } else if (al_equal(tag, sym("blk-ref"))) {
      throw new Error("air-print: nested blk-ref not allowed in block-ref args");
    } else {
      return xaStdFormatSexp(opnd);
    }
  }
}

/** Tail-recursively formats a list of simple operands into canonical text fragments. */
export function xaAirFmtSimpleOpListLoop(xs: readonly unknown[], acc: XaAirStrList): XaAirStrList {
  return xaAirMapListLoop(xaAirFmtSimpleOperand, xs, acc);
}

/** Renders a block reference as a parenthesized (label args...) form (used in switch and h.case arms). */
export function xaAirFmtBlkRefList(br1: readonly unknown[]): string {
  const bn = xaAirSymRepr(nth(1n, br1));
  const args = nth(2n, br1);
  if ((args === null)) {
    return xaCat3("(", bn, ")");
  } else {
    return xaCat4("(", bn, " ", (xaAirJoinSp(xaAirFmtSimpleOpListLoop(args, null)) + ")"));
  }
}

/** Renders a br target as bare label when nullary or (label args...) when passing block arguments. */
export function xaAirFmtBlkRefBr(br1: readonly unknown[]): string {
  const bn = xaAirSymRepr(nth(1n, br1));
  const args = nth(2n, br1);
  if ((args === null)) {
    return bn;
  } else {
    return xaCat4("(", bn, " ", (xaAirJoinSp(xaAirFmtSimpleOpListLoop(args, null)) + ")"));
  }
}

/** Renders a switch arm key as a decimal integer or canonical AIR symbol. */
export function xaAirFmtSwKey(k: unknown): string {
  if (numberp(k)) {
    return numberToString(k);
  } else {
    return xaAirSymRepr(k);
  }
}

/** Renders a (sw-arm key blk-ref) entry as (key (label args...)). */
export function xaAirFmtSwArm(arm: readonly unknown[]): string {
  const k = xaAirFmtSwKey(nth(1n, arm));
  const br1 = xaAirFmtBlkRefList(nth(2n, arm));
  return xaCat5("(", k, " ", br1, ")");
}

/** Renders any instruction operand, including (blk label args...) references and sw-arm entries. */
export function xaAirFmtOperand(opnd: unknown): string {
  if ((!pairp(opnd))) {
    return xaStdFormatSexp(opnd);
  } else {
    const tag = head(opnd);
    if (al_equal(tag, sym("blk-ref"))) {
      const bn = xaAirSymRepr(nth(1n, opnd));
      const args = nth(2n, opnd);
      if ((args === null)) {
        return xaCat3("(blk ", bn, ")");
      } else {
        return xaCat3("(blk ", bn, (" " + (xaAirJoinSp(xaAirFmtSimpleOpListLoop(args, null)) + ")")));
      }
    } else if (al_equal(tag, sym("sw-arm"))) {
      return xaAirFmtSwArm(opnd);
    } else {
      return xaAirFmtSimpleOperand(opnd);
    }
  }
}

/** Tail-recursively formats a list of general AIR operands into canonical strings. */
export function xaAirFmtOpListLoop(xs: readonly unknown[], acc: XaAirStrList): XaAirStrList {
  return xaAirMapListLoop(xaAirFmtOperand, xs, acc);
}

/** Renders an attribute entry as its dedicated clause (ord/reuse/cap/eff) or generic (attr k v). */
export function xaAirFmtAttr(kv: unknown): unknown {
  if ((!(pairp(kv) && pairp(tail(kv))))) {
    return xaCat3("(attr unknown ", xaStdFormatSexp(kv), ")");
  } else {
    const k = nth(0n, kv);
    const v = nth(1n, kv);
    if (al_equal(k, "ord")) {
      return xaCat3("(ord ", (stringp(v) ? xaAirSymRepr(v) : xaStdFormatSexp(v)), ")");
    } else if (al_equal(k, "reuse")) {
      if ((v === null)) {
        return "(reuse nil)";
      } else {
        return "(reuse t)";
      }
    } else if (al_equal(k, "wproof")) {
      return xaAirWproofFmtClause(v);
    } else if (al_equal(k, "cap")) {
      return xaCat3("(cap ", (stringp(v) ? xaAirSymRepr(v) : xaStdFormatSexp(v)), ")");
    } else if (al_equal(k, "eff")) {
      if (numberp(v)) {
        const names = xaAirEffNames(v);
        if ((names === null)) {
          return "(eff 0)";
        } else {
          return xaCat3("(eff ", xaAirJoinSp(names), ")");
        }
      } else {
        return xaCat3("(eff ", (stringp(v) ? xaAirSymRepr(v) : xaStdFormatSexp(v)), ")");
      }
    } else {
      return xaCat5("(attr ", (stringp(k) ? xaAirSymRepr(k) : xaStdFormatSexp(k)), " ", xaStdFormatSexp(v), ")");
    }
  }
}

/** Tail-recursively formats an instruction or terminator attribute list into trailing clause strings. */
export function xaAirFmtAttrsClauses(attrs: unknown, acc: unknown): unknown {
  if ((attrs === null)) {
    return reverse(acc);
  } else {
    return xaAirFmtAttrsClauses(tail(attrs), cons(xaAirFmtAttr(head(attrs)), acc));
  }
}

/** Extracts the integer source position from a plain fixnum or an inlined `#(inl pos chain)` tag. */
export function xaAirFmtSrcPos(src: unknown): unknown {
  if (numberp(src)) {
    return src;
  } else if ((vecp(src) && (al_len(src) >= 2n) && al_eq(al_vec_ref(src, 0n), sym("inl")))) {
    return al_vec_ref(src, 1n);
  } else {
    return null;
  }
}

/** Assembles trailing (facts ...), (src ...), and attribute clauses for canonical printing. */
export function xaAirFmtTailClauses(facts: unknown, src: unknown, attrs: unknown): unknown {
  const c1 = (
    (facts === null)
      ? null
      : [xaCat3("(facts ", xaAirJoinSp(xaAirFmtFactsLoop(facts, null)), ")")]
  );
  const spos = xaAirFmtSrcPos(src);
  const c2 = ((spos === null) ? c1 : xaAppendFast(c1, [xaCat3("(src ", numberToString(spos), ")")]));
  const c3 = ((attrs === null) ? c2 : xaAppendFast(c2, xaAirFmtAttrsClauses(attrs, null)));
  return c3;
}

/** Formats a single SSA destination binding as (name type). */
export function xaAirFmtDst(d: unknown): unknown {
  return xaCat5("(", xaAirSymRepr(nth(0n, d)), " ", xaAirFmtType(nth(1n, d)), ")");
}

/** Formats a multi-value SSA destination list as ((v1 t1) (v2 t2) ...). */
export function xaAirFmtDstsLoop(ds: unknown, acc: unknown): unknown {
  if ((ds === null)) {
    return xaCat3("(", xaAirJoinSp(reverse(acc)), ")");
  } else {
    return xaAirFmtDstsLoop(tail(ds), cons(xaAirFmtDst(head(ds)), acc));
  }
}

/** Formats an instruction's destination list, omitting outer parens for single-result bindings. */
export function xaAirFmtDsts(ds: unknown): unknown {
  if ((tail(ds) === null)) {
    return xaAirFmtDst(head(ds));
  } else {
    return xaAirFmtDstsLoop(ds, null);
  }
}

/** Separates h.case arguments into formatted arms, the optional default block ref, and trailing operands. */
export function xaAirSplitHcaseArgs(xs: unknown, armsAcc: unknown, defBlk: unknown, extraAcc: unknown): unknown {
  if ((xs === null)) {
    return [reverse(armsAcc), defBlk, reverse(extraAcc)];
  } else {
    const x = head(xs);
    if ((pairp(x) && al_equal(head(x), sym("sw-arm")) && (defBlk === null) && (extraAcc === null))) {
      return xaAirSplitHcaseArgs(tail(xs), cons(xaAirFmtSwArm(x), armsAcc), defBlk, extraAcc);
    } else if ((pairp(x) && al_equal(head(x), sym("blk-ref")) && (defBlk === null) && (extraAcc === null))) {
      return xaAirSplitHcaseArgs(tail(xs), armsAcc, x, extraAcc);
    } else {
      return xaAirSplitHcaseArgs(tail(xs), armsAcc, defBlk, cons(xaAirFmtOperand(x), extraAcc));
    }
  }
}

/** Formats h.case into its canonical grouped-arms and (default ...) token sequence. */
export function xaAirFmtHcaseParts(args: unknown): unknown {
  if ((args === null)) {
    return ["h.case"];
  } else {
    const vstr = xaAirFmtOperand(head(args));
    const hc = xaAirSplitHcaseArgs(tail(args), null, null, null);
    const arms = nth(0n, hc);
    const defBlk = nth(1n, hc);
    const extras = nth(2n, hc);
    const armsStr = xaCat3("(", xaAirJoinSp(arms), ")");
    const p1 = ["h.case", vstr, armsStr];
    const p2 = (
      (defBlk === null)
        ? p1
        : xaAppendFast(p1, [xaCat3("(default ", xaAirFmtBlkRefList(defBlk), ")")])
    );
    return xaAppendFast(p2, extras);
  }
}

/** Renders the (op args...) RHS expression of an assignment instruction, special-casing h.case. */
export function xaAirFmtCallStr(op: unknown, args: unknown): unknown {
  if (al_equal(op, "h.case")) {
    return xaCat3("(", xaAirJoinSp(xaAirFmtHcaseParts(args)), ")");
  } else {
    const sop = xaAirSymRepr(op);
    if ((args === null)) {
      return xaCat3("(", sop, ")");
    } else {
      return xaCat5("(", sop, " ", xaAirJoinSp(xaAirFmtOpListLoop(args, null)), ")");
    }
  }
}

/** Renders a single AIR instruction line (assignment or void form) with 6-space indentation and clauses. */
export function xaAirFmtInst(ins: unknown): unknown {
  const dsts = xaAirInstDsts(ins);
  const op = xaAirInstOp(ins);
  const args = xaAirInstArgs(ins);
  const facts = xaAirInstFacts(ins);
  const src = xaAirInstSrc(ins);
  const attrs = xaAirInstAttrs(ins);
  const clauses = xaAirFmtTailClauses(facts, src, attrs);
  if ((dsts === null)) {
    const baseParts = (
      al_equal(op, "h.case")
        ? xaAirFmtHcaseParts(args)
        : cons(xaAirSymRepr(op), xaAirFmtOpListLoop(args, null))
    );
    const parts = xaAppendFast(baseParts, clauses);
    return xaCat3("      (", xaAirJoinSp(parts), ")");
  } else {
    const dstr = xaAirFmtDsts(dsts);
    const cstr = xaAirFmtCallStr(op, args);
    if ((clauses === null)) {
      return xaCat5("      (= ", dstr, " ", cstr, ")");
    } else {
      return xaCat5("      (= ", dstr, (" " + cstr), (" " + xaAirJoinSp(clauses)), ")");
    }
  }
}

/** Splits a switch terminator's argument tail into formatted arms and the final default block ref. */
export function xaAirFmtSwitchArms(xs: unknown, armsAcc: unknown): unknown {
  if ((xs === null)) {
    return cons(reverse(armsAcc), null);
  } else if ((tail(xs) === null)) {
    return cons(reverse(armsAcc), head(xs));
  } else {
    return xaAirFmtSwitchArms(tail(xs), cons(xaAirFmtSwArm(head(xs)), armsAcc));
  }
}

/** Renders a block's terminator line with canonical syntax for jump, br, switch, and general terminators. */
export function xaAirFmtTerm(tm: unknown): unknown {
  const op = xaAirTermOp(tm);
  const args = xaAirTermArgs(tm);
  const src = xaAirTermSrc(tm);
  const attrs = xaAirTermAttrs(tm);
  const clauses = xaAirFmtTailClauses(null, src, attrs);
  const core = ((al_equal(op, "jump") &&
    pairp(args) &&
    pairp(head(args)) &&
    al_equal(head(head(args)), sym("blk-ref"))) ? (() => {
    const br1 = head(args);
    const bn = xaAirSymRepr(nth(1n, br1));
    const bargs = nth(2n, br1);
    return cons("jump", cons(bn, xaAirFmtSimpleOpListLoop(bargs, null)));
  })() : ((al_equal(op, "br") && al_equal(xaListLen(args), 3n)) ? [
    "br",
    xaAirFmtOperand(nth(0n, args)),
    xaAirFmtBlkRefBr(nth(1n, args)),
    xaAirFmtBlkRefBr(nth(2n, args))
  ] : ((al_equal(op, "switch") && (xaListLen(args) >= 2n)) ? (() => {
    const vstr = xaAirFmtOperand(head(args));
    const sa = xaAirFmtSwitchArms(tail(args), null);
    const armsStr = xaCat3("(", xaAirJoinSp(head(sa)), ")");
    const defStr = xaCat3("(default ", xaAirFmtBlkRefList(tail(sa)), ")");
    return ["switch", vstr, armsStr, defStr];
  })() : cons(xaAirSymRepr(op), xaAirFmtOpListLoop(args, null)))));
  return xaCat3("      (", xaAirJoinSp(xaAppendFast(core, clauses)), ")");
}

/** Tail-recursively formats a list of attribute symbol names using canonical escaping. */
export function xaAirFmtSymList(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaAirFmtSymList(tail(xs), cons(xaAirSymRepr(head(xs)), acc));
  }
}

/** Appends all formatted instructions of a basic block onto a reversed string accumulator. */
export function xaAirFmtBlkInsts(insts: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    return xaAirFmtBlkInsts(insts, al_wrap((i + 1n)), n, cons("\n", cons(xaAirFmtInst(al_vec_ref(insts, i)), acc)));
  }
}

/** Appends a formatted (block ...) form (header, attrs, instructions, terminator) onto a reversed accumulator. */
export function xaAirFmtBlock(blk: unknown, acc: unknown): unknown {
  const bname = xaAirSymRepr(xaAirBlkName(blk));
  const pstr = xaAirFmtParamsLoop(xaAirBlkParams(blk), null);
  const attrs = xaAirBlkAttrs(blk);
  const insts = xaAirBlkInsts(blk);
  const term = xaAirBlkTerm(blk);
  const acc1 = cons("\n", cons(xaCat4("    (block ", bname, " ", pstr), acc));
  const acc2 = (
    (attrs === null)
      ? acc1
      : cons("\n", cons(xaCat3("      (attrs ", xaAirJoinSp(xaAirFmtSymList(attrs, null)), ")"), acc1))
  );
  const acc3 = xaAirFmtBlkInsts(insts, 0n, al_len(insts), acc2);
  const acc4 = cons(")", cons(xaAirFmtTerm(term), acc3));
  return acc4;
}

/** Appends all formatted basic blocks of a function onto a reversed string accumulator. */
export function xaAirFmtFnBlocks(blocks: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    return xaAirFmtFnBlocks(blocks, al_wrap((i + 1n)), n, xaAirFmtBlock(al_vec_ref(blocks, i), cons("\n", acc)));
  }
}

/** Formats non-effects/non-caps function attributes for inclusion in a function's (attrs ...) clause. */
export function xaAirFmtFnExtraAttrs(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const x = head(xs);
    if (al_equal(x, "mod-local")) {
      return xaAirFmtFnExtraAttrs(tail(xs), acc);
    } else {
      return xaAirFmtFnExtraAttrs(tail(xs), cons(
        (stringp(x) ? xaAirSymRepr(x) : ((pairp(x) && al_equal(head(x), "wproof-body")) ? xaAirWproofFmtBody(x) : xaStdFormatSexp(x))),
        acc
      ));
    }
  }
}

/** Collects formatted (effects ...), (caps ...), and extra attribute entries for a function header. */
export function xaAirFmtFnAttrs(fn: unknown): unknown {
  const effs = xaAirFnEffects(fn);
  const caps = xaAirFnCaps(fn);
  const extra = xaAirFnAttrs(fn);
  const p1 = (al_equal(effs, 0n) ? null : [xaCat3("(effects ", xaAirJoinSp(xaAirEffNames(effs)), ")")]);
  const p2 = (
    al_equal(caps, 0n)
      ? p1
      : xaAppendFast(p1, [xaCat3("(caps ", xaAirJoinSp(xaAirCapNames(caps)), ")")])
  );
  const p3 = ((extra === null) ? p2 : xaAppendFast(p2, xaAirFmtFnExtraAttrs(extra, null)));
  return p3;
}

/** Appends a complete formatted (func ...) definition onto a reversed string accumulator. */
export function xaAirFmtFnInto(fn: unknown, acc: unknown): unknown {
  const fname = xaAirSymRepr(xaAirFnName(fn));
  const pstr = xaAirFmtParamsLoop(xaAirFnParams(fn), null);
  const rstr = xaAirFmtRetsLoop(xaAirFnRets(fn), null);
  const fattrs = xaAirFmtFnAttrs(fn);
  const blocks = xaAirFnBlocks(fn);
  const hdr = xaCat5("  (func ", fname, " ", pstr, (" -> " + rstr));
  const acc1 = cons(hdr, acc);
  const __th_1 = (
    (fattrs === null)
      ? acc1
      : cons(xaCat3("    (attrs ", xaAirJoinSp(fattrs), ")"), cons("\n", acc1))
  );
  const __th_2 = xaAirFmtFnBlocks(blocks, 0n, al_len(blocks), __th_1);
  return cons(")", __th_2);
}

/** Renders a single air-fn record to a canonical S-expression string. */
export function xaAirPrintFn(fn: unknown): unknown {
  return xaJoinRev(xaAirFmtFnInto(fn, null));
}

/** Appends all formatted (data ...) declarations of a module onto a reversed string accumulator. */
export function xaAirFmtModData(ds: unknown, acc: unknown): unknown {
  if ((ds === null)) {
    return acc;
  } else {
    const d = head(ds);
    const line = xaCat5(
      "  (data ",
      xaAirSymRepr(nth(0n, d)),
      " ",
      xaAirSymRepr(nth(1n, d)),
      (" " + (xaStdFormatSexp(nth(2n, d)) + ")"))
    );
    return xaAirFmtModData(tail(ds), cons(line, cons("\n", acc)));
  }
}

/** Appends all formatted (func ...) definitions of a module onto a reversed string accumulator. */
export function xaAirFmtModFuncs(fns: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return acc;
  } else {
    return xaAirFmtModFuncs(tail(fns), xaAirFmtFnInto(head(fns), cons("\n", acc)));
  }
}

/** Renders a complete air-mod record to a canonical round-trippable S-expression string. */
export function xaAirPrintMod(mod: unknown): unknown {
  const mname = xaAirSymRepr(xaAirModName(mod));
  const attrs = xaAirModAttrs(mod);
  const data = xaAirModData(mod);
  const funcs = xaAirModFuncs(mod);
  const acc0 = [("(air-module " + mname)];
  const __th_1 = (
    (attrs === null)
      ? acc0
      : cons(xaCat3("  (attrs ", xaAirJoinSp(xaAirFmtSymList(attrs, null)), ")"), cons("\n", acc0))
  );
  const __th_2 = xaAirFmtModData(data, __th_1);
  const __th_3 = xaAirFmtModFuncs(funcs, __th_2);
  const __th_4 = cons(")", __th_3);
  return xaJoinRev(__th_4);
}

/**
 * Claim-fact errors of function `fn` (consed onto `acc`): C-F1 `len-lin` / `shape` only on entry and `body_0` loop
 * parameters with peers among the same parameters and never on an instruction; C-F2 no `cert` wrapper anywhere and
 * no claim in AIR-L (a function with no AIR-H operation beyond `h.const` / `h.refine`); C-F3 a `shape` names a
 * `__struct_` symbol; C-N1 no `nt:` string in an attribute, a fact or an `h.const` type.
 */
export function xaAirWproofFactErrs(fn: unknown, fname: unknown, acc: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const lP = al_bool((!(al_truthy(xaAirWproofHOpsP(blocks, 0n)))));
  const e0 = xaAirWproofPsErrs(xaAirFnParams(fn), xaAirFnParams(fn), true, lP, fname, acc);
  const e1 = (
    al_truthy(xaAirWproofNtP(xaAirFnAttrs(fn), 4096n))
      ? cons(("[AIR verify] " + (fname + ": nt: string survives (C-N1)")), e0)
      : e0
  );
  return xaAirWproofBlkErrs(blocks, 0n, lP, fname, e1);
}

/** True when a block of `blocks` from `b` holds an AIR-H operation other than `h.const` / `h.refine`. */
export function xaAirWproofHOpsP(blocks: unknown, b: unknown): unknown {
  if ((b >= al_len(blocks))) {
    return null;
  } else if (al_truthy(xaAirWproofHInstsP(xaAirBlkInsts(al_vec_ref(blocks, b)), 0n))) {
    return true;
  } else {
    return xaAirWproofHOpsP(blocks, al_wrap((b + 1n)));
  }
}

/** Scan of instructions `i..` for xa-air-wproof-h-ops-p. */
export function xaAirWproofHInstsP(insts: unknown, i: unknown): unknown {
  if ((i >= al_len(insts))) {
    return null;
  } else if (al_truthy((() => {
    const o = al_str(xaAirInstOp(al_vec_ref(insts, i)));
    return (
      al_truthy(stringEqAt(o, 0n, "h."))
        ? (al_bool((!(al_equal(o, "h.const")))) && al_bool((!(al_equal(o, "h.refine")))))
        : null
    );
  })())) {
    return true;
  } else {
    return xaAirWproofHInstsP(insts, al_wrap((i + 1n)));
  }
}

/** Errors of blocks `b..`: their parameters (claims allowed only on block 0 and `body_0` of AIR-H) and instructions. */
export function xaAirWproofBlkErrs(blocks: unknown, b: unknown, lP: unknown, fname: unknown, acc: unknown): unknown {
  if ((b >= al_len(blocks))) {
    return acc;
  } else {
    const blk = al_vec_ref(blocks, b);
    const ps = xaAirBlkParams(blk);
    const e1 = xaAirWproofPsErrs(ps, ps, (al_bool((b === 0n)) || al_equal(xaAirBlkName(blk), "body_0")), lP, fname, acc);
    return xaAirWproofBlkErrs(blocks, al_wrap((b + 1n)), lP, fname, xaAirWproofInstErrs(xaAirBlkInsts(blk), 0n, fname, e1));
  }
}

/** Errors of parameters `ps` (peer scope `all`, claims placed legally when `ok-place` and not AIR-L `l-p`). */
export function xaAirWproofPsErrs(ps: unknown, all: unknown, okPlace: unknown, lP: unknown, fname: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return acc;
  } else {
    return xaAirWproofPsErrs(tail(ps), all, okPlace, lP, fname, xaAirWproofFsErrs(xaAirVParamFacts(head(ps)), all, okPlace, lP, fname, acc));
  }
}

/** Errors of the fact list `fs` of one parameter. */
export function xaAirWproofFsErrs(fs: unknown, all: unknown, okPlace: unknown, lP: unknown, fname: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return acc;
  } else {
    const f = head(fs);
    const h = (pairp(f) ? al_str(head(f)) : "");
    const e = (al_truthy(xaAirWproofNtP(f, 256n)) ? "nt: string survives (C-N1)" : (al_equal(h, "cert") ? "internal (cert ...) fact (C-F2)" : ((!(al_equal(h, "len-lin") || al_equal(h, "shape"))) ? null : (al_truthy(lP) ? "len-lin / shape claim survives into AIR-L (C-F2)" : ((!al_truthy(okPlace)) ? "len-lin / shape claim off an entry or body_0 parameter (C-F1)" : ((al_equal(h, "shape") && (!(al_truthy(stringEqAt(al_str(nth(1n, f)), 0n, "__struct_"))))) ? "shape names no struct symbol (C-F3)" : ((al_equal(h, "len-lin") && (!(al_truthy(xaAirWproofPeersInP(tail(tail(f)), all))))) ? "len-lin peer is no parameter of the same list (C-F1)" : null)))))));
    return xaAirWproofFsErrs(tail(fs), all, okPlace, lP, fname, ((e === null) ? acc : cons(("[AIR verify] " + (fname + (": " + e))), acc)));
  }
}

/** True when every `(C P)` term of `ts` names a parameter of `ps`. */
export function xaAirWproofPeersInP(ts: unknown, ps: unknown): unknown {
  if ((ts === null)) {
    return true;
  } else if ((pairp(head(ts)) && al_truthy(xaAirWproofParamNamedP(ps, al_str(nth(1n, head(ts))))))) {
    return xaAirWproofPeersInP(tail(ts), ps);
  } else {
    return null;
  }
}

/** True when a parameter of `ps` is named `n`. */
export function xaAirWproofParamNamedP(ps: unknown, n: unknown): unknown {
  if ((ps === null)) {
    return null;
  } else if (al_equal(xaAirVParamName(head(ps)), n)) {
    return true;
  } else {
    return xaAirWproofParamNamedP(tail(ps), n);
  }
}

/** Errors of instructions `i..`: a claim or `cert` in instruction facts (C-F1 / C-F2) and `nt:` strings (C-N1). */
export function xaAirWproofInstErrs(insts: unknown, i: unknown, fname: unknown, acc: unknown): unknown {
  if ((i >= al_len(insts))) {
    return acc;
  } else {
    const x = al_vec_ref(insts, i);
    const e = (al_truthy(xaAirWproofFactsClaimP(xaAirInstFacts(x))) ? "claim or (cert ...) fact on an instruction (C-F1/C-F2)" : ((al_truthy(xaAirWproofNtP(xaAirInstFacts(x), 256n)) ||
      al_truthy(xaAirWproofNtP(xaAirInstAttrs(x), 256n)) ||
      (al_equal(al_str(xaAirInstOp(x)), "h.const") &&
        al_eq(xaAirVOpTag(head(xaAirInstArgs(x))), sym("imm-type")) &&
        al_truthy(xaAirWproofNtP(xaAirInstArgs(x), 64n)))) ? "nt: string survives (C-N1)" : null));
    return xaAirWproofInstErrs(insts, al_wrap((i + 1n)), fname, ((e === null) ? acc : cons(("[AIR verify] " + (fname + (": " + e))), acc)));
  }
}

/** True when the tree `x` (at most `k` nodes visited) holds a string or symbol starting with `nt:`. */
export function xaAirWproofNtP(x: unknown, k: unknown): unknown {
  return xaAirWproofNtLoop([x], k);
}

/** Worklist loop of xa-air-wproof-nt-p. */
export function xaAirWproofNtLoop(stk: unknown, k: unknown): unknown {
  if (((stk === null) || (k <= 0n))) {
    return null;
  } else if (pairp(head(stk))) {
    return xaAirWproofNtLoop(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), al_wrap((k - 1n)));
  } else if (((stringp(head(stk)) || (symbolp(head(stk)) && (!(head(stk) === null)))) &&
    al_truthy(stringEqAt(al_str(head(stk)), 0n, "nt:")))) {
    return true;
  } else {
    return xaAirWproofNtLoop(tail(stk), al_wrap((k - 1n)));
  }
}

/**
 * Defensive peer drop (Section 7.1) at the start of the AIR-L pipeline: every `len-of` fact on a parameter that names
 * no value of `fn`, and every `len-lin` / `shape` / `cert` claim, is removed; `fn` itself when none is present.
 */
export function xaAirWproofPeerDrop(fn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  if ((!(vecp(blocks) &&
    (al_truthy(xaAirWproofPdPsP(xaAirFnParams(fn), xaAirFnValtbl(fn))) ||
      al_truthy(xaAirWproofPdBlksP(blocks, 0n, xaAirFnValtbl(fn))))))) {
    return fn;
  } else {
    return xaAirMkFn(
      xaAirFnName(fn),
      xaAirWproofPdPs(xaAirFnParams(fn), xaAirFnValtbl(fn), null),
      xaAirFnRets(fn),
      xaAirFnEffects(fn),
      xaAirFnCaps(fn),
      xaAirListToVec(xaAirWproofPdBlks(blocks, 0n, xaAirFnValtbl(fn), null)),
      xaAirFnValtbl(fn),
      xaAirFnValord(fn),
      xaAirFnBlkidx(fn),
      xaAirFnAttrs(fn)
    );
  }
}

/** True for a parameter fact the peer drop removes. */
export function xaAirWproofPdFactP(f: unknown, vt: unknown): unknown {
  return al_or(
    xaAirWproofClaimP(f),
    () => (
      pairp(f) &&
      (
        al_equal(al_str(head(f)), "len-of") &&
        (pairp(tail(f)) && al_bool((xaAirVValEntry(al_str(nth(1n, f)), vt) === null)))
      )
    )
  );
}

/** True when a parameter of `ps` carries a fact the peer drop removes. */
export function xaAirWproofPdPsP(ps: unknown, vt: unknown): unknown {
  if ((ps === null)) {
    return null;
  } else if (al_truthy(xaAirWproofPdFsP(xaAirVParamFacts(head(ps)), vt))) {
    return true;
  } else {
    return xaAirWproofPdPsP(tail(ps), vt);
  }
}

/** True when the fact list `fs` holds a fact the peer drop removes. */
export function xaAirWproofPdFsP(fs: unknown, vt: unknown): unknown {
  if ((fs === null)) {
    return null;
  } else if (al_truthy(xaAirWproofPdFactP(head(fs), vt))) {
    return true;
  } else {
    return xaAirWproofPdFsP(tail(fs), vt);
  }
}

/** True when the function or a block of `blocks` (from `b`) carries a fact the peer drop removes. */
export function xaAirWproofPdBlksP(blocks: unknown, b: unknown, vt: unknown): unknown {
  if ((b >= al_len(blocks))) {
    return null;
  } else if (al_truthy(xaAirWproofPdPsP(xaAirBlkParams(al_vec_ref(blocks, b)), vt))) {
    return true;
  } else {
    return xaAirWproofPdBlksP(blocks, al_wrap((b + 1n)), vt);
  }
}

/** Parameters `ps` with the dropped facts removed. */
export function xaAirWproofPdPs(ps: unknown, vt: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    const p = head(ps);
    const fs = xaAirWproofPdFs(xaAirVParamFacts(p), vt, null);
    return xaAirWproofPdPs(tail(ps), vt, cons(((fs === null) ? [nth(0n, p), nth(1n, p)] : [nth(0n, p), nth(1n, p), fs]), acc));
  }
}

/** Fact list `fs` without the dropped facts. */
export function xaAirWproofPdFs(fs: unknown, vt: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return reverse(acc);
  } else if (al_truthy(xaAirWproofPdFactP(head(fs), vt))) {
    return xaAirWproofPdFs(tail(fs), vt, acc);
  } else {
    return xaAirWproofPdFs(tail(fs), vt, cons(head(fs), acc));
  }
}

/** Blocks `b..` with the dropped parameter facts removed. */
export function xaAirWproofPdBlks(blocks: unknown, b: unknown, vt: unknown, acc: unknown): unknown {
  if ((b >= al_len(blocks))) {
    return reverse(acc);
  } else {
    const blk = al_vec_ref(blocks, b);
    return xaAirWproofPdBlks(blocks, al_wrap((b + 1n)), vt, cons(
      (
        al_truthy(xaAirWproofPdPsP(xaAirBlkParams(blk), vt))
          ? xaAirMkBlk(
            xaAirBlkId(blk),
            xaAirBlkName(blk),
            xaAirWproofPdPs(xaAirBlkParams(blk), vt, null),
            xaAirBlkInsts(blk),
            xaAirBlkTerm(blk),
            xaAirBlkAttrs(blk)
          )
          : blk
      ),
      acc
    ));
  }
}

/**
 * Parse a W13-C claim fact form `(len-lin K (C P) ...)` or `(shape NAME)` (head `hd`) into its validated fact; the
 * internal `(cert ...)` wrapper is never accepted from input.
 */
export function xaAirWproofParseFact(hd: unknown, form: unknown): unknown {
  if (al_equal(hd, "cert")) {
    return xaAirErr("air-parse: reserved (cert ...) fact");
  } else if (al_equal(hd, "shape")) {
    const f = ["shape", xaAirIdentStr(nth(1n, form))];
    if (((xaListLen(form) === 2n) && al_truthy(xaAirFactValidP(f)))) {
      return xaAirOk(f);
    } else {
      return xaAirErr("air-parse: invalid shape in fact");
    }
  } else {
    const ts = xaAirWproofParseTerms(tail(tail(form)), null);
    const f = (al_eq(ts, sym("bad")) ? null : cons("len-lin", cons(nth(1n, form), ts)));
    if ((pairp(f) && al_truthy(xaAirFactValidP(f)))) {
      return xaAirOk(f);
    } else {
      return xaAirErr("air-parse: invalid len-lin in fact");
    }
  }
}

/** `(C "P")` terms of a parsed `len-lin` form, or 'bad. */
export function xaAirWproofParseTerms(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((pairp(head(xs)) &&
    al_truthy(xaAirProperListP(head(xs))) &&
    (xaListLen(head(xs)) === 2n) &&
    numberp(nth(0n, head(xs))))) {
    const p = xaAirValIdentStr(nth(1n, head(xs)));
    if (stringp(p)) {
      return xaAirWproofParseTerms(tail(xs), cons([nth(0n, head(xs)), p], acc));
    } else {
      return sym("bad");
    }
  } else {
    return sym("bad");
  }
}

/** Canonical text of a claim fact (`len-lin`, `shape`) or of the internal `cert` wrapper (dumps only). */
export function xaAirWproofFmtFact(f: unknown): unknown {
  if (al_equal(head(f), "cert")) {
    return ("(cert " + (xaAirWproofFmtClaim(nth(1n, f)) + ")"));
  } else {
    return xaAirWproofFmtClaim(f);
  }
}

/** Canonical text of a `len-lin` or `shape` claim. */
export function xaAirWproofFmtClaim(f: unknown): unknown {
  if ((!pairp(f))) {
    return xaStdFormatSexp(f);
  } else if (al_equal(head(f), "shape")) {
    return ("(shape " + (xaAirSymRepr(al_str(nth(1n, f))) + ")"));
  } else {
    return ("(len-lin " + (al_str(nth(1n, f)) + (xaAirWproofFmtNamed(tail(tail(f)), null) + ")")));
  }
}

/** ` (C P)` texts of named `len-lin` terms. */
export function xaAirWproofFmtNamed(ts: unknown, acc: unknown): unknown {
  if ((ts === null)) {
    return xaJoinRev(acc);
  } else {
    return xaAirWproofFmtNamed(tail(ts), cons(
      (" (" + (al_str(nth(0n, head(ts))) + (" " + (xaAirSymRepr(al_str(nth(1n, head(ts)))) + ")")))),
      acc
    ));
  }
}

/**
 * Text `(len-lin K (C J) ...)` of a canonical fact `(K . ((J . C) ...))`, peers named by parameter index, or
 * `(shape S)` of a `shape` fact.
 */
export function xaAirWproofFmtCanon(cn: unknown): unknown {
  if (al_truthy(xaAirWproofShapeP(cn))) {
    return ("(shape " + (xaAirSymRepr(al_str(nth(1n, cn))) + ")"));
  } else {
    return ("(len-lin " + (al_str(head(cn)) + (xaAirWproofFmtIdx(tail(cn), null) + ")")));
  }
}

/** ` (C J)` texts of canonical terms. */
export function xaAirWproofFmtIdx(ts: unknown, acc: unknown): unknown {
  if ((ts === null)) {
    return xaJoinRev(acc);
  } else {
    return xaAirWproofFmtIdx(tail(ts), cons((" (" + (al_str(tail(head(ts))) + (" " + (al_str(head(head(ts))) + ")")))), acc));
  }
}

/**
 * Text of a `wproof` clause `(ID ("ops" V ...) ("wit" (I KIND canon) ...))`: `(attr wproof (ID (ops V ...) (wit (I KIND
 * FACT) ...)))`, printed for dumps only. The compiler parser rejects the reserved `wproof` attribute key, and the
 * generic `(attr ...)` shape keeps the dump readable by `alien-ir-verify`, which treats it as an untrusted claim.
 */
export function xaAirWproofFmtClause(v: unknown): unknown {
  if ((!(pairp(v) && pairp(tail(v)) && pairp(tail(tail(v)))))) {
    return "(attr wproof ?)";
  } else {
    return ("(attr wproof (" + (xaAirSymRepr(al_str(head(v))) + (" (ops" + (xaAirWproofFmtOps(tail(nth(1n, v)), null) + (") (wit" + (xaAirWproofFmtWits(tail(nth(2n, v)), null) + ")))"))))));
  }
}

/** ` V` texts of clause operands (`_` for a non-variable operand). */
export function xaAirWproofFmtOps(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return xaJoinRev(acc);
  } else {
    return xaAirWproofFmtOps(tail(xs), cons((" " + (stringp(head(xs)) ? xaAirSymRepr(head(xs)) : "_")), acc));
  }
}

/** ` (I KIND FACT)` texts of clause witnesses. */
export function xaAirWproofFmtWits(ws: unknown, acc: unknown): unknown {
  if ((ws === null)) {
    return xaJoinRev(acc);
  } else {
    const w = head(ws);
    return xaAirWproofFmtWits(tail(ws), cons(
      (
        (pairp(w) && pairp(tail(w)) && pairp(tail(tail(w))) && pairp(nth(2n, w)))
          ? (" (" + (al_str(nth(0n, w)) + (" " + (al_str(nth(1n, w)) + (" " + (xaAirWproofFmtCanon(nth(2n, w)) + ")"))))))
          : " ?"
      ),
      acc
    ));
  }
}

/** Text of the internal function attribute `("wproof-body" ("twin" ("entry" (I . canon) ...)))` (or `checked`). */
export function xaAirWproofFmtBody(x: unknown): unknown {
  const b = (pairp(tail(x)) ? nth(1n, x) : null);
  const k = (pairp(b) ? al_str(head(b)) : "checked");
  const es = ((pairp(b) && pairp(tail(b))) ? tail(nth(1n, b)) : null);
  if (al_equal(k, "twin")) {
    return ("(wproof-body twin (entry" + (xaAirWproofFmtEntry(es, null) + "))"));
  } else {
    return ("(wproof-body " + (k + ")"));
  }
}

/** ` (I FACT)` texts of a twin's entry facts. */
export function xaAirWproofFmtEntry(es: unknown, acc: unknown): unknown {
  if ((es === null)) {
    return xaJoinRev(acc);
  } else {
    return xaAirWproofFmtEntry(tail(es), cons((" (" + (al_str(head(head(es))) + (" " + (xaAirWproofFmtCanon(tail(head(es))) + ")")))), acc));
  }
}

/**
 * AIR-L caller text of the self-test: `len(a) = len(b) + 1` guarded by the value-word `l.eq` H2L emits (compare word
 * `cmp`, success branch order `ord`), then `pre` instructions and the site `site` in block `ok`.
 */
export function xaAirWproofStSrc(cmp: unknown, ord: unknown, pre: unknown, site: unknown): unknown {
  return ("(air-module st (attrs target-independent)\n  (func c ((a val) (b val) (d val)) -> (val)\n    (block entry ((a val) (b val) (d val))\n" + ("      (= (r0 val) (call.rt (sym rt_b_len) a))\n      (= (r1 val) (call.rt (sym rt_b_len) b))\n" + ("      (= (v2 val) (h.const (i 1)))\n      (= (s val) (call.rt (sym rt_add2) r1 v2))\n" + ("      (= (x0 i64) (l.val.bits r0))\n      (= (x1 i64) (l.val.bits " + (cmp + ("))\n      (= (c0 b1) (l.eq x0 x1))\n      (br c0 " + (ord + ("))\n    (block ok ()\n" + (pre + (site + "\n    (block bad ()\n      (trap (sym type)))))\n"))))))))));
}

/** First function of parsed AIR text `src`, or nil. */
export function xaAirWproofStFn(src: unknown): unknown {
  const pr = xaAirParseStr(src);
  if ((head(pr) === null)) {
    return null;
  } else {
    return head(xaAirModFuncs(tail(pr)));
  }
}

/** `fn` with the `wproof` clause `wits` attached to every worker call (instructions and terminators). */
export function xaAirWproofStAttach(fn: unknown, wits: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const sm = xaAirWproofStSites(blocks, 0n, wits, new Map());
  return xaAirWproofRetargetFn(fn, sm);
}

/** Retarget map naming each worker call of blocks `b..` with itself as the target and the claimed `wits`. */
export function xaAirWproofStSites(blocks: unknown, b: unknown, wits: unknown, acc: unknown): unknown {
  if ((b >= al_len(blocks))) {
    return acc;
  } else {
    const blk = al_vec_ref(blocks, b);
    const term = xaAirBlkTerm(blk);
    const a1 = (
      ((!(term === null)) &&
        al_truthy(xaAirWproofStCallP(al_str(xaAirTermOp(term)), xaAirTermArgs(term))))
        ? mapPut(acc, xaAirWproofSiteKey(b, -1n), [xaAirVCalleeName(xaAirTermArgs(term)), wits])
        : acc
    );
    return xaAirWproofStSites(blocks, al_wrap((b + 1n)), wits, xaAirWproofStIsites(xaAirBlkInsts(blk), 0n, b, wits, a1));
  }
}

/** Instruction part of xa-air-wproof-st-sites. */
export function xaAirWproofStIsites(insts: unknown, i: unknown, b: unknown, wits: unknown, acc: unknown): unknown {
  if ((i >= al_len(insts))) {
    return acc;
  } else {
    const x = al_vec_ref(insts, i);
    return xaAirWproofStIsites(insts, al_wrap((i + 1n)), b, wits, (
      al_truthy(xaAirWproofStCallP(al_str(xaAirInstOp(x)), xaAirInstArgs(x)))
        ? mapPut(acc, xaAirWproofSiteKey(b, i), [xaAirVCalleeName(xaAirInstArgs(x)), wits])
        : acc
    ));
  }
}

/** True for a self-test call whose callee has a worker prefix (fixtures only; production uses worker sets). */
export function xaAirWproofStCallP(op: unknown, args: unknown): unknown {
  return (
    (al_equal(op, "call") || al_equal(op, "tailcall"))
      ? (pairp(args) ? xaAirWproofWorkerSymP(xaAirVCalleeName(args)) : null)
      : null
  );
}

/** `fn` with every `wproof` clause dropped (its `wproof-calls` attribute kept): a pass that lost the clauses. */
export function xaAirWproofStStrip(fn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  return xaAirMkFn(
    xaAirFnName(fn),
    xaAirFnParams(fn),
    xaAirFnRets(fn),
    xaAirFnEffects(fn),
    xaAirFnCaps(fn),
    xaAirListToVec(xaAirWproofStStripBlks(blocks, 0n, null)),
    xaAirFnValtbl(fn),
    xaAirFnValord(fn),
    xaAirFnBlkidx(fn),
    xaAirFnAttrs(fn)
  );
}

/** Blocks `b..` with clause-free terminators. */
export function xaAirWproofStStripBlks(blocks: unknown, b: unknown, acc: unknown): unknown {
  if ((b >= al_len(blocks))) {
    return reverse(acc);
  } else {
    const blk = al_vec_ref(blocks, b);
    const term = xaAirBlkTerm(blk);
    return xaAirWproofStStripBlks(blocks, al_wrap((b + 1n)), cons(
      xaAirMkBlk(
        xaAirBlkId(blk),
        xaAirBlkName(blk),
        xaAirBlkParams(blk),
        xaAirBlkInsts(blk),
        (
          (term === null)
            ? term
            : xaAirMkTerm(
              xaAirTermOp(term),
              xaAirTermArgs(term),
              xaAirTermSrc(term),
              xaAirWproofDropClause(xaAirTermAttrs(term), null)
            )
        ),
        xaAirBlkAttrs(blk)
      ),
      acc
    ));
  }
}

/** `fn` carrying the twin attribute with entry facts `efs` (in memory; no parser accepts it). */
export function xaAirWproofStTwin(fn: unknown, efs: unknown): unknown {
  return xaAirMkFn(
    xaAirFnName(fn),
    xaAirFnParams(fn),
    xaAirFnRets(fn),
    xaAirFnEffects(fn),
    xaAirFnCaps(fn),
    xaAirFnBlocks(fn),
    xaAirFnValtbl(fn),
    xaAirFnValord(fn),
    xaAirFnBlkidx(fn),
    cons(["wproof-body", ["twin", cons("entry", efs)]], xaAirFnAttrs(fn))
  );
}

/** Callee of the terminator call of `fn`'s block named `bname`, else of its first call instruction, else nil. */
export function xaAirWproofStCallee(fn: unknown, bname: unknown): unknown {
  const b = (xaAirFnBlkidx(fn).get(bname) ?? null);
  const blk = ((b === null) ? null : al_vec_ref(xaAirFnBlocks(fn), b));
  if ((blk === null)) {
    return null;
  } else {
    return xaAirWproofStFirstCall(cons(
      [xaAirTermOp(xaAirBlkTerm(blk)), xaAirTermArgs(xaAirBlkTerm(blk)), null],
      reverse(xaAirWproofTriplesInsts(xaAirBlkInsts(blk), 0n, null))
    ));
  }
}

/** Callee of the first call triple of `ts`. */
export function xaAirWproofStFirstCall(ts: unknown): unknown {
  if ((ts === null)) {
    return null;
  } else if (al_truthy((() => {
    const o = al_str(head(head(ts)));
    return (al_equal(o, "call") || al_equal(o, "tailcall"));
  })())) {
    return xaAirVCalleeName(nth(1n, head(ts)));
  } else {
    return xaAirWproofStFirstCall(tail(ts));
  }
}

/**
 * True when AIR-L function `fn` (with `wits` attached unless `bare`) keeps its site in block `ok` on the worker when
 * `keep`, or demotes it to `partner` otherwise, and the strict backstop agrees (no error exactly when kept).
 */
export function xaAirWproofStCaseP(fn: unknown, wits: unknown, bare: unknown, keep: unknown, partner: unknown): unknown {
  if ((fn === null)) {
    return null;
  } else {
    const f1 = (al_truthy(bare) ? fn : xaAirWproofStAttach(fn, wits));
    const l = xaAirWproofLCheck(f1);
    const errs = xaAirWproofVerifyMod([f1, xaAirWproofStCalleeTwin()], null);
    const cn = xaAirWproofStCallee(l, "ok");
    if (al_truthy(keep)) {
      return (al_truthy(xaAirWproofWorkerSymP(cn)) ? al_bool((errs === null)) : null);
    } else {
      return (
        al_equal(cn, partner) &&
        (pairp(errs) && al_bool((xaAirWproofClauseOf(xaAirWproofStSiteAttrs(l)) === null)))
      );
    }
  }
}

/** The self-test callee twin `__air_u_f` (entry fact `len(a) = 1 + len(b)`), so the backstop knows it is a worker. */
export function xaAirWproofStCalleeTwin(): unknown {
  return xaAirWproofStTwin(xaAirWproofStFn("(air-module st (attrs target-independent)\n  (func __air_u_f ((a val) (b val) (d val)) -> (val)\n    (block entry ((a val) (b val) (d val))\n      (ret a))))\n"), [cons(0n, cons(1n, [cons(1n, 1n)]))]);
}

/** Attributes of the site in block `ok` of `fn` (terminator first, else the first call instruction). */
export function xaAirWproofStSiteAttrs(fn: unknown): unknown {
  const b = (xaAirFnBlkidx(fn).get("ok") ?? null);
  const term = ((b === null) ? null : xaAirBlkTerm(al_vec_ref(xaAirFnBlocks(fn), b)));
  if ((term === null)) {
    return null;
  } else {
    return xaAirTermAttrs(term);
  }
}

/**
 * Pillar C arithmetic bound pins: `x + (2^28 - 2)` and `(-200000000) + 3 * 100000000 + x` normalize, while a literal
 * `2^28` and an accumulator `c0 + sc*k = 2^28 - 1` do not.
 */
export function xaAirWproofStBoundsP(): unknown {
  const fn = xaAirWproofStFn(("(air-module st (attrs target-independent)\n  (func h ((x val)) -> (val)\n    (block entry ((x val))\n" + ("      (= (n val) (call.rt (sym rt_b_len) x))\n      (= (k1 val) (h.const (i 268435454)))\n" + ("      (= (e1 val) (h.add n k1))\n      (= (m val) (h.const (i -200000000)))\n      (= (k3 val) (h.const (i 3)))\n" + ("      (= (h8 val) (h.const (i 100000000)))\n      (= (p val) (h.mul k3 h8))\n      (= (q val) (h.add m p))\n" + ("      (= (e2 val) (h.add q n))\n      (= (big val) (h.const (i 268435456)))\n      (= (e3 val) (h.add n big))\n" + ("      (= (one val) (h.const (i 1)))\n      (= (w val) (h.add e1 one))\n" + "      (ret n))))\n")))))));
  if ((fn === null)) {
    return null;
  } else {
    const fi = xaAirWproofHInfo(fn);
    return (
      pairp(xaAirWproofHEval(fi, [sym("var"), "e1"])) &&
      (
        pairp(xaAirWproofHEval(fi, [sym("var"), "e2"])) &&
        (
          al_bool((xaAirWproofHEval(fi, [sym("var"), "e3"]) === null)) &&
          (
            al_bool((xaAirWproofHEval(fi, [sym("var"), "w"]) === null)) &&
            al_equal(xaAirWproofLinCanon(
              cons(1n, [cons("q", 2n), cons("p", 1n)]),
              xaSbPut("q", 1n, xaSbPut("p", 0n, new Map()))
            ), cons(1n, [cons(0n, 1n), cons(1n, 2n)]))
          )
        )
      )
    );
  }
}

/**
 * Self-test entry: certify the parsed AIR-H module `src`, then lower its first relied-upon base body after an extra
 * function attribute changed its text; the gate must stop with `wproof: <fn> changed after certification`.
 */
export function xaAirWproofStChanged(src: unknown): unknown {
  const pr = xaAirParseStr(src);
  const fns = ((head(pr) === null) ? null : xaAirModFuncs(tail(pr)));
  const dk = ((fns === null) ? new Map() : xaAirH2lBuildDataKinds(xaAirModData(tail(pr)), new Map()));
  const wcr = xaAirWproofCertifyFns(fns, dk);
  const tbl = xaAirWproofTbl(tail(wcr));
  const fn = xaAirWproofStRelied(head(wcr), tbl);
  if ((fn === null)) {
    return "no certified body";
  } else {
    const m = xaAirMkFn(
      xaAirFnName(fn),
      xaAirFnParams(fn),
      xaAirFnRets(fn),
      xaAirFnEffects(fn),
      xaAirFnCaps(fn),
      xaAirFnBlocks(fn),
      xaAirFnValtbl(fn),
      xaAirFnValord(fn),
      xaAirFnBlkidx(fn),
      cons("no-loop-vec", xaAirFnAttrs(fn))
    );
    return xaAirPrintFn(xaAirH2lFnWithData(m, tail(wcr)));
  }
}

/** First function of `fns` whose table entry pins its text (a base or twin something relies on), else nil. */
export function xaAirWproofStRelied(fns: unknown, tbl: unknown): unknown {
  if (((fns === null) || (tbl === null))) {
    return null;
  } else if (al_truthy((() => {
    const e = xaSbGetVal(xaAirFnName(head(fns)), tbl);
    return (al_bool((!(e === null))) && stringp(al_vec_ref(e, 1n)));
  })())) {
    return head(fns);
  } else {
    return xaAirWproofStRelied(tail(fns), tbl);
  }
}

/**
 * Self-test entry over AIR-L text `src` (driven by tests/compiler/w13c_wproof_airl_test.aln): the first function,
 * marked a twin with entry facts `efs` when given, gets the `wproof` clause `wits` on every worker call; then
 * xa-air-wproof-l-check runs, and the backstop verifies the clause beside the second function marked a twin with
 * entry facts `cefs`. Returns `(callee-of-block-ok backstop-error-count)`, or `("parse-error" -1)`.
 */
export function xaAirWproofStL(src: unknown, wits: unknown, efs: unknown, cefs: unknown): unknown {
  const pr = xaAirParseStr(src);
  const fs = ((head(pr) === null) ? null : xaAirModFuncs(tail(pr)));
  if ((fs === null)) {
    return ["parse-error", -1n];
  } else {
    const f0 = ((efs === null) ? head(fs) : xaAirWproofStTwin(head(fs), efs));
    const f1 = xaAirWproofStAttach(f0, wits);
    const l = xaAirWproofLCheck(f1);
    const tw = (pairp(tail(fs)) ? [xaAirWproofStTwin(nth(1n, fs), cefs)] : null);
    return [xaAirWproofStCallee(l, "ok"), xaListLen(xaAirWproofVerifyMod(cons(f1, tw), null))];
  }
}

/**
 * Peer-drop pin (Section 7.1): a block parameter `len-of` fact naming a value the function lacks is removed by
 * xa-air-wproof-peer-drop while one naming a live value stays, and a function without such facts comes back `eq`.
 */
export function xaAirWproofStPeerDropP(): unknown {
  const fn = xaAirWproofStFn(("(air-module st (attrs target-independent)\n  (func h ((a val)) -> (val)\n    (block entry ((a val))\n" + "      (jump k a a))\n    (block k ((x val ((len-of zz))) (y val ((len-of a))))\n      (ret x))))\n"));
  const d = ((fn === null) ? null : xaAirWproofPeerDrop(fn));
  const ps = ((d === null) ? null : xaAirBlkParams(al_vec_ref(xaAirFnBlocks(d), 1n)));
  return (
    pairp(ps) &&
    (
      al_bool((xaAirVParamFacts(nth(0n, ps)) === null)) &&
      (al_equal(xaAirVParamFacts(nth(1n, ps)), [["len-of", "a"]]) && al_eq(xaAirWproofPeerDrop(d), d))
    )
  );
}

/**
 * Self-test helper: verify AIR-L len/range IPA (call + tailcall), AIR-H plist IPA, x86-64 sv-nomv promotion,
 * and KD constant seeding all propagate W13-C worker (`__air_u_*`) call sites into their checked fallback partners.
 */
export function xaAirWproofIpaStP(): unknown {
  const lrSrc = ("(air-module st_wp_lr\n" + "  (func f ((w val (fix))) -> (val) (attrs (ipa-owner main))\n" + "    (block entry ((w val (fix))) (ret w)))\n" + "  (func __air_u_f ((w val (fix))) -> (val) (attrs (ipa-owner main))\n" + "    (block entry ((w val (fix))) (ret w)))\n" + "  (func main ((k val)) -> (val) (attrs entry)\n" + "    (block entry ((k val)) (= (z val) (h.const (i 0)) (facts fix))\n" + "      (= (o val) (h.const (i 1)) (facts fix)) (= (r0 val) (call (sym __air_u_f) z))\n" + "      (= (r1 val) (call (sym f) o)) (ret r1))))");
  const tcSrc = ("(air-module st_wp_tc\n" + "  (func f ((w val (fix))) -> (val) (attrs (ipa-owner main))\n" + "    (block entry ((w val (fix))) (ret w)))\n" + "  (func __air_u_f ((w val (fix))) -> (val) (attrs (ipa-owner main))\n" + "    (block entry ((w val (fix))) (ret w)))\n" + "  (func main ((k val)) -> (val) (attrs entry)\n" + "    (block entry ((k val)) (= (z val) (h.const (i 0)) (facts fix))\n" + "      (= (o val) (h.const (i 2)) (facts fix)) (= (r1 val) (call (sym f) o))\n" + "      (tailcall (sym __air_u_f) z))))");
  const plSrc = ("(air-module st_wp_pl\n" + "  (func f ((x val)) -> (val) (attrs (ipa-owner main))\n" + "    (block entry ((x val)) (ret x)))\n" + "  (func __air_u_f ((x val)) -> (val) (attrs (ipa-owner main))\n" + "    (block entry ((x val)) (ret x)))\n" + "  (func main ((k val)) -> (val) (attrs entry)\n" + "    (block entry ((k val)) (= (n val) (h.const (i 42)) (facts fix))\n" + "      (= (e val) (h.const nil) (facts (tag 7))) (= (r0 val) (call (sym __air_u_f) n))\n" + "      (= (r1 val) (call (sym f) e)) (ret r1))))");
  const svSrc = ("(air-module st_wp_sv\n" + "  (func f ((x val)) -> (val) (attrs (effects read write alloc))\n" + "    (block entry ((x val)) (= (r val) (call.rt (sym rt_b_apply) x x)) (ret r)))\n" + "  (func __air_u_f ((x val)) -> (val)\n" + "    (block entry ((x val)) (ret x)))\n" + "  (func caller ((x val)) -> (val) (attrs (ipa-owner main))\n" + "    (block entry ((x val)) (= (r val) (call (sym __air_u_f) x)) (ret r))))");
  const kdSrc = ("(air-module st_wp_kd\n" + "  (func f ((w val (fix))) -> (val) (block entry ((w val (fix))) (ret w)))\n" + "  (func __air_u_f ((w val (fix))) -> (val) (block entry ((w val (fix))) (ret w)))\n" + "  (func main ((k val)) -> (val) (attrs entry)\n" + "    (block entry ((k val)) (= (a val) (h.const (i -5)) (facts fix))\n" + "      (= (b val) (h.const (i 10)) (facts fix)) (= (r0 val) (call (sym __air_u_f) a))\n" + "      (= (r1 val) (call (sym f) b)) (ret r1))))");
  const lrP = xaAirParseStr(lrSrc);
  const tcP = xaAirParseStr(tcSrc);
  const plP = xaAirParseStr(plSrc);
  const svP = xaAirParseStr(svSrc);
  const kdP = xaAirParseStr(kdSrc);
  const lrFns = (al_truthy(xaAirErrP(lrP)) ? null : xaAirIpaLenRangeLMod(xaAirModFuncs(tail(lrP)), null));
  const tcFns = (al_truthy(xaAirErrP(tcP)) ? null : xaAirIpaLenRangeLMod(xaAirModFuncs(tail(tcP)), null));
  const plFns = (al_truthy(xaAirErrP(plP)) ? null : xaAirIpaPlistMod(xaAirModFuncs(tail(plP)), new Map()));
  const svFns0 = (al_truthy(xaAirErrP(svP)) ? null : xaAirModFuncs(tail(svP)));
  const svC0 = ((pairp(svFns0) && pairp(tail(svFns0)) && pairp(tail(tail(svFns0)))) ? nth(2n, svFns0) : null);
  const svC1 = (
    (svC0 === null)
      ? null
      : xaAirMkFn(
        xaAirFnName(svC0),
        xaAirFnParams(svC0),
        xaAirFnRets(svC0),
        xaAirFnEffects(svC0),
        xaAirFnCaps(svC0),
        xaAirFnBlocks(svC0),
        xaAirFnValtbl(svC0),
        xaAirFnValord(svC0),
        xaAirFnBlkidx(svC0),
        cons("sv-nomv-a64", xaAirFnAttrs(svC0))
      )
  );
  const svFns = ((svC1 === null) ? null : xaAirIpaSvnmPromoteX64([nth(0n, svFns0), nth(1n, svFns0), svC1]));
  const kdSr = (al_truthy(xaAirErrP(kdP)) ? null : xaAirOptKdCollectSeeds(xaAirModFuncs(tail(kdP)), null));
  const lrR = (pairp(lrFns) ? xaAirOptKbParamRng(xaAirVParamFacts(head(xaAirFnParams(head(lrFns))))) : null);
  const tcR = (pairp(tcFns) ? xaAirOptKbParamRng(xaAirVParamFacts(head(xaAirFnParams(head(tcFns))))) : null);
  const plFs = (pairp(plFns) ? xaAirVParamFacts(head(xaAirFnParams(head(plFns)))) : null);
  const svOk = (
    pairp(svFns) &&
    (
      pairp(tail(tail(svFns))) &&
      al_bool((!(al_truthy(xaAirVHasAttrP(xaAirFnAttrs(nth(2n, svFns)), "sv-nomv")))))
    )
  );
  const kdTup = (pairp(kdSr) ? (tail(kdSr).get("f") ?? null) : null);
  const kdOk = (pairp(kdTup) && (pairp(head(kdTup)) && al_bool((head(head(kdTup)) <= -40n))));
  return (
    pairp(lrR)
      ? (
        (head(lrR) <= 0n)
          ? (
            (tail(lrR) >= 1n)
              ? (
                pairp(tcR)
                  ? (
                    (head(tcR) <= 0n)
                      ? ((tail(tcR) >= 2n) ? ((plFs === null) ? (al_truthy(svOk) ? kdOk : null) : null) : null)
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

/** True when `pred` is a valid IEEE-754 floating-point comparison predicate for `l.fcmp`. */
export function xaAirVFcmpPredOkP(pred: unknown): boolean {
  const p = stringDowncase(al_str(pred));
  return (
    al_equal(p, "eq") ||
    (
      al_equal(p, "ne") ||
      (
        al_equal(p, "lt") ||
        (
          al_equal(p, "le") ||
          (
            al_equal(p, "gt") ||
            (
              al_equal(p, "ge") ||
              (
                al_equal(p, "oeq") ||
                (
                  al_equal(p, "one") ||
                  (
                    al_equal(p, "olt") ||
                    (
                      al_equal(p, "ole") ||
                      (
                        al_equal(p, "ogt") ||
                        (
                          al_equal(p, "oge") ||
                          (
                            al_equal(p, "ueq") ||
                            (
                              al_equal(p, "une") ||
                              (
                                al_equal(p, "ult") ||
                                (
                                  al_equal(p, "ule") ||
                                  (
                                    al_equal(p, "ugt") ||
                                    (
                                      al_equal(p, "uge") ||
                                      (
                                        al_equal(p, "ord") ||
                                        (
                                          al_equal(p, "uno") ||
                                          (
                                            al_equal(p, "==") ||
                                            (
                                              al_equal(p, "!=") ||
                                              (al_equal(p, "<") || (al_equal(p, "<=") || (al_equal(p, ">") || al_equal(p, ">="))))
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

/** Validate optional `scale` and `off` operands of `l.loadx` (`has-val-p` nil) / `l.storex` (`has-val-p` t) are i64. */
export function xaAirVCheckIdxTail(rem: unknown, hasValP: unknown, valtbl: unknown, fnName: unknown, blkName: unknown, src: unknown, opstr: unknown, errs: unknown): unknown {
  const nrem = xaListLen(rem);
  const hasSc = al_bool((nrem >= (al_truthy(hasValP) ? 4n : 3n)));
  const hasOff = al_bool((nrem >= (al_truthy(hasValP) ? 5n : 4n)));
  const sty = (al_truthy(hasSc) ? xaAirVOpType(nth(2n, rem), valtbl) : null);
  const oty = (al_truthy(hasOff) ? xaAirVOpType(nth(3n, rem), valtbl) : null);
  const e1 = (
    ((!al_truthy(hasSc)) || ((!(sty === null)) && al_truthy(xaAirVTypeIsP(sty, "i64"))))
      ? errs
      : xaAirVPushErr(errs, fnName, blkName, src, (opstr + " scale must be i64"))
  );
  if (((!al_truthy(hasOff)) || ((!(oty === null)) && al_truthy(xaAirVTypeIsP(oty, "i64"))))) {
    return e1;
  } else {
    return xaAirVPushErr(e1, fnName, blkName, src, (opstr + " offset must be i64"));
  }
}

/** Reject writes or atomic RMWs targeting static read-only `(data ...)` in unprivileged AIR modules. */
export function xaAirVCheckMutBase(baseOp: unknown, privP: unknown, fnName: unknown, blkName: unknown, src: unknown, opstr: unknown, errs: unknown): unknown {
  if (((privP === null) && al_eq(xaAirVOpTag(baseOp), sym("imm-data")))) {
    return xaAirVPushErr(errs, fnName, blkName, src, (opstr + " illegal on immutable static data base"));
  } else {
    return errs;
  }
}

/** Check typing of `l.fcmp` (valid IEEE-754 predicate, 1 b1 dst, matching float operands). */
export function xaAirVCheckFcmp(args: unknown, ndsts: unknown, d0ty: unknown, valtbl: unknown, fnName: unknown, blkName: unknown, src: unknown, errs: unknown): unknown {
  const hasP = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-sym")));
  const rem = (al_truthy(hasP) ? tail(args) : args);
  const a0ty = (pairp(rem) ? xaAirVOpType(nth(0n, rem), valtbl) : null);
  const a1ty = ((pairp(rem) && pairp(tail(rem))) ? xaAirVOpType(nth(1n, rem), valtbl) : null);
  const e0 = (
    ((!al_truthy(hasP)) || al_truthy(xaAirVFcmpPredOkP(xaAirVOpArg1(head(args)))))
      ? errs
      : xaAirVPushErr(errs, fnName, blkName, src, "l.fcmp unknown predicate")
  );
  const e1 = (
    ((ndsts === 1n) && al_truthy(xaAirVTypeIsP(d0ty, "b1")))
      ? e0
      : xaAirVPushErr(e0, fnName, blkName, src, "l.fcmp must produce 1 b1 dst")
  );
  if ((al_truthy(xaAirVFloatTypeP(a0ty)) &&
    al_truthy(xaAirVFloatTypeP(a1ty)) &&
    al_truthy(xaAirTypeEqP(a0ty, a1ty)))) {
    return e1;
  } else {
    return xaAirVPushErr(e1, fnName, blkName, src, "l.fcmp expects matching float operands");
  }
}

/** Rename ops/insts/blocks of one unrolled copy `k` (blocks in `lset` get suffix `sfx`; header back-edges target `nxt-h`). */
// local
function xaAirR2uRenBargs(ops: unknown, vren: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return reverse(acc);
  } else {
    const op = head(ops);
    const nv = (al_eq(xaAirVOpTag(op), sym("var")) ? (vren.get(xaAirVOpArg1(op)) ?? null) : null);
    return xaAirR2uRenBargs(tail(ops), vren, cons(((nv === null) ? op : [sym("var"), nv]), acc));
  }
}

// local
function xaAirR2uRenBref(op: unknown, vren: unknown, lsetN: unknown, hname: unknown, nxtH: unknown, sfx: unknown): unknown {
  const bn = al_str(xaAirVOpArg1(op));
  const nbn = (al_equal(bn, hname) ? nxtH : (lsetN.has(bn) ? (bn + sfx) : bn));
  return [sym("blk-ref"), nbn, xaAirR2uRenBargs(xaAirVOpArg2(op), vren, null)];
}

export function xaAirR2uRenOps(ops: unknown, vren: unknown, lsetN: unknown, hname: unknown, nxtH: unknown, sfx: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return reverse(acc);
  } else {
    const op = head(ops);
    const tg = xaAirVOpTag(op);
    const nop = (al_eq(tg, sym("var")) ? (() => {
      const nv = (vren.get(xaAirVOpArg1(op)) ?? null);
      if ((nv === null)) {
        return op;
      } else {
        return [sym("var"), nv];
      }
    })() : (al_eq(tg, sym("blk-ref")) ? xaAirR2uRenBref(op, vren, lsetN, hname, nxtH, sfx) : (al_eq(tg, sym("sw-arm")) ? (() => {
      const br = nth(2n, op);
      return [
        sym("sw-arm"),
        nth(1n, op),
        (
          al_eq(xaAirVOpTag(br), sym("blk-ref"))
            ? xaAirR2uRenBref(br, vren, lsetN, hname, nxtH, sfx)
            : br
        )
      ];
    })() : op)));
    return xaAirR2uRenOps(tail(ops), vren, lsetN, hname, nxtH, sfx, cons(nop, acc));
  }
}

export function xaAirR2uRenDsts(ds: unknown, vren: unknown, acc: unknown): unknown {
  if ((ds === null)) {
    return reverse(acc);
  } else {
    const d = head(ds);
    const nm = xaAirVDstName(d);
    const nv = (vren.get(nm) ?? null);
    return xaAirR2uRenDsts(tail(ds), vren, cons(((nv === null) ? d : cons(nv, tail(d))), acc));
  }
}

export function xaAirR2uRenInsts(insts: readonly unknown[], i: bigint, n: bigint, vren: unknown, lsetN: unknown, hname: unknown, nxtH: unknown, sfx: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const ins = al_vec_ref(insts, i);
    return xaAirR2uRenInsts(insts, al_wrap((i + 1n)), n, vren, lsetN, hname, nxtH, sfx, cons(
      xaAirMkInst(
        xaAirR2uRenDsts(xaAirInstDsts(ins), vren, null),
        xaAirInstOp(ins),
        xaAirR2uRenOps(xaAirInstArgs(ins), vren, lsetN, hname, nxtH, sfx, null),
        xaAirInstFacts(ins),
        xaAirInstSrc(ins),
        xaAirInstAttrs(ins)
      ),
      acc
    ));
  }
}

export function xaAirR2uStripLh(at: unknown, acc: unknown): unknown {
  if ((at === null)) {
    return reverse(acc);
  } else {
    return xaAirR2uStripLh(tail(at), (al_equal(al_str(head(at)), "loop-header") ? acc : cons(head(at), acc)));
  }
}

export function xaAirR2uBuildVren(keys: unknown, sfx: unknown, m: unknown): unknown {
  if ((keys === null)) {
    return m;
  } else {
    return xaAirR2uBuildVren(tail(keys), sfx, mapPut(m, head(keys), (head(keys) + sfx)));
  }
}

// local
function xaAirR2uPinIv(insts: readonly unknown[], i: bigint, n: bigint, ivbNm: unknown, vk: bigint, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const ins = al_vec_ref(insts, i);
    const ds = xaAirInstDsts(ins);
    const hit = (
      pairp(ds) &&
      (
        al_bool((tail(ds) === null)) &&
        (al_equal(xaAirVDstName(head(ds)), ivbNm) && al_equal(al_str(xaAirInstOp(ins)), "l.val.bits"))
      )
    );
    const nins = (
      al_truthy(hit)
        ? xaAirMkInst(ds, "l.add", [[sym("imm-i"), vk], [sym("imm-i"), 0n]], null, xaAirInstSrc(ins), null)
        : ins
    );
    return xaAirR2uPinIv(insts, al_wrap((i + 1n)), n, ivbNm, vk, cons(nins, acc));
  }
}

// local
function xaAirR2uCloneCopy(lbids: unknown, hbid: bigint, blocks: unknown, hname: unknown, nxtH: unknown, lsetN: unknown, sfx: unknown, vren: unknown, exitOnTrue: unknown, ivbNm: unknown, vk: bigint, pinP: unknown, acc: unknown): unknown {
  if ((lbids === null)) {
    return reverse(acc);
  } else {
    const b = head(lbids);
    const blk = al_vec_ref(blocks, b);
    const bn = (al_str(xaAirBlkName(blk)) + sfx);
    const nps = xaAirR2uRenDsts(xaAirBlkParams(blk), vren, null);
    const nis0 = xaAirR2uRenInsts(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)), vren, lsetN, hname, nxtH, sfx, null);
    const nis = (
      (al_truthy(pinP) && (b === hbid) && (!(ivbNm === null)))
        ? xaAirR2uPinIv(nis0, 0n, al_len(nis0), (ivbNm + sfx), vk, null)
        : nis0
    );
    const tm = xaAirBlkTerm(blk);
    const ntm = ((tm === null) ? null : ((b === hbid) ? (() => {
      const tas = xaAirR2uRenOps(xaAirTermArgs(tm), vren, lsetN, hname, nxtH, sfx, null);
      return xaAirMkTerm("jump", [(al_truthy(exitOnTrue) ? nth(2n, tas) : nth(1n, tas))], xaAirTermSrc(tm), null);
    })() : xaAirMkTerm(
      xaAirTermOp(tm),
      xaAirR2uRenOps(xaAirTermArgs(tm), vren, lsetN, hname, nxtH, sfx, null),
      xaAirTermSrc(tm),
      xaAirTermAttrs(tm)
    )));
    const nat = ((b === hbid) ? xaAirR2uStripLh(xaAirBlkAttrs(blk), null) : xaAirBlkAttrs(blk));
    return xaAirR2uCloneCopy(tail(lbids), hbid, blocks, hname, nxtH, lsetN, sfx, vren, exitOnTrue, ivbNm, vk, pinP, cons(xaAirMkBlk(-1n, bn, nps, nis, ntm, nat), acc));
  }
}

export function xaAirR2uCloneAll(k: bigint, trip: bigint, lbids: unknown, hbid: bigint, blocks: unknown, hname: unknown, lsetN: unknown, defkeys: unknown, pfx: unknown, exitOnTrue: unknown, ivbNm: unknown, start: bigint, stp: bigint, pinP: unknown, acc: unknown): unknown {
  if ((k >= trip)) {
    return acc;
  } else {
    const sfx = (pfx + numberToString(k));
    const nxt = (hname + (pfx + numberToString(al_wrap((k + 1n)))));
    const vren = xaAirR2uBuildVren(defkeys, sfx, new Map());
    const cl = xaAirR2uCloneCopy(lbids, hbid, blocks, hname, nxt, lsetN, sfx, vren, exitOnTrue, ivbNm, (start + (k * stp)), pinP, null);
    return xaAirR2uCloneAll(al_wrap((k + 1n)), trip, lbids, hbid, blocks, hname, lsetN, defkeys, pfx, exitOnTrue, ivbNm, start, stp, pinP, xaAppendFast(acc, cl));
  }
}

// local
function xaAirR2NoFrefsP(ks: unknown, frefs: unknown): unknown {
  if ((ks === null)) {
    return true;
  } else if (frefs.has(head(ks))) {
    return null;
  } else {
    return xaAirR2NoFrefsP(tail(ks), frefs);
  }
}

export function xaAirR2uFactsCleanP(fn: unknown, blocks: unknown, defset: unknown): unknown {
  return xaAirR2NoFrefsP(mapKeys(defset), xaAirUivFactRefs(fn, blocks, 0n, al_len(blocks), xaAirDbpMarkPfacts(xaAirFnParams(fn), new Map())));
}

export function xaAirR2uTryHeader(fn: unknown, blocks: unknown, hbid: bigint, predsM: unknown, idom: unknown, instTgts: unknown, defM: unknown, vt: unknown): unknown {
  const nb = al_len(blocks);
  const hblk = al_vec_ref(blocks, hbid);
  const hname = al_str(xaAirBlkName(hblk));
  const ps = (predsM.get(hbid) ?? null);
  if (((!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(hblk), "loop-header")))) ||
    al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(hblk), "handler")) ||
    instTgts.has(hname) ||
    (ps === null))) {
    return null;
  } else {
    const pp = xaAirR2uPartPreds(ps, hbid, idom, nb, null, null);
    const exts = head(pp);
    const lats = tail(pp);
    if (((exts === null) || pairp(tail(exts)) || (lats === null))) {
      return null;
    } else {
      const preBid = head(exts);
      const pblk = al_vec_ref(blocks, preBid);
      const ptm = xaAirBlkTerm(pblk);
      const lsetRaw = xaAirR2uBfs(lats, hbid, predsM, idom, nb, mapPut(new Map(), hbid, true));
      const htm = xaAirBlkTerm(hblk);
      const htas = ((htm === null) ? null : xaAirTermArgs(htm));
      const blkidx = xaAirFnBlkidx(fn);
      const hexit = (
        ((!(lsetRaw === null)) &&
          (!(htm === null)) &&
          al_equal(al_str(xaAirTermOp(htm)), "br") &&
          (xaListLen(htas) >= 3n) &&
          al_eq(xaAirVOpTag(nth(1n, htas)), sym("blk-ref")) &&
          al_eq(xaAirVOpTag(nth(2n, htas)), sym("blk-ref")))
          ? (() => {
            const tb = (blkidx.get(xaAirVOpArg1(nth(1n, htas))) ?? null);
            const fb = (blkidx.get(xaAirVOpArg1(nth(2n, htas))) ?? null);
            if (((!(tb === null)) && (!lsetRaw.has(tb)))) {
              return tb;
            } else if (((!(fb === null)) && (!lsetRaw.has(fb)))) {
              return fb;
            } else {
              return -1n;
            }
          })()
          : -1n
      );
      const lset0 = (
        (lsetRaw === null)
          ? null
          : xaAirR2uAddExits(blocks, 0n, nb, hbid, hexit, predsM, idom, lsetRaw)
      );
      const heBlk = ((hexit >= 0n) ? al_vec_ref(blocks, hexit) : null);
      const heOk = (
        al_bool((!(heBlk === null))) &&
        (
          al_equal(xaListLen((predsM.get(hexit) ?? null)), 1n) &&
          (
            al_bool((!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(heBlk), "handler"))))) &&
            (
              al_bool((!instTgts.has(al_str(xaAirBlkName(heBlk))))) &&
              (
                al_bool((lset0 === null)) ||
                al_bool((!(al_truthy(xaAirR2uHeReentersP(heBlk, lset0, blkidx)))))
              )
            )
          )
        )
      );
      const escSet = (((!(lset0 === null)) && al_truthy(heOk)) ? mapPut(lset0, hexit, true) : lset0);
      if (((lset0 === null) ||
        (ptm === null) ||
        (!(al_equal(al_str(xaAirTermOp(ptm)), "jump"))) ||
        (!(xaAirTermAttrs(htm) === null)))) {
        return null;
      } else {
        const lbids = mapKeys(lset0);
        const ck = xaAirR2uCheckBody(lbids, hbid, blocks, predsM, lset0, instTgts, 0n, 0n, new Map());
        if ((ck === null)) {
          return null;
        } else {
          const nins = nth(0n, ck);
          const ninner = nth(1n, ck);
          const defset = nth(2n, ck);
          const heClone = (
            al_truthy(heOk)
              ? al_bool((!(al_truthy(xaAirR2uNoEsc(blocks, hexit, al_wrap((hexit + 1n)), new Map(), defset)))))
              : null
          );
          const escSet1 = (al_truthy(heClone) ? escSet : lset0);
          const maxT = ((ninner === 0n) ? 8n : ((ninner <= 2n) ? 4n : 0n));
          const szOk = (
            (maxT > 0n)
              ? (
                (ninner === 0n)
                  ? (al_bool((xaListLen(lbids) <= 12n)) && al_bool((nins <= 52n)))
                  : (al_bool((xaListLen(lbids) <= 22n)) && al_bool((nins <= 205n)))
              )
              : null
          );
          if (((!al_truthy(szOk)) ||
            (!(al_truthy(xaAirR2uNoEsc(blocks, 0n, nb, escSet1, defset)))) ||
            (!(al_truthy(xaAirR2uFactsCleanP(fn, blocks, defset)))))) {
            return null;
          } else {
            return xaAirR2uMatchIv(fn, blocks, hbid, preBid, lbids, lset0, defset, maxT, defM, vt);
          }
        }
      }
    }
  }
}

// local
function xaAirR2uLsetNames(lbids: unknown, blocks: unknown, m: unknown): unknown {
  if ((lbids === null)) {
    return m;
  } else {
    return xaAirR2uLsetNames(tail(lbids), blocks, mapPut(m, al_str(xaAirBlkName(al_vec_ref(blocks, head(lbids)))), true));
  }
}

// local
function xaAirR2uPickBase(vkeys: unknown, bkeys: unknown, vt: unknown, bi: unknown, k: bigint, trip: bigint): unknown {
  const pfx = ("_u" + (numberToString(k) + "_"));
  if (al_truthy(xaAirR2uBaseFreeP(0n, al_wrap((trip + 1n)), pfx, vkeys, bkeys, vt, bi))) {
    return pfx;
  } else {
    return xaAirR2uPickBase(vkeys, bkeys, vt, bi, al_wrap((k + 1n)), trip);
  }
}

// local
function xaAirR2uBaseFreeP(j: bigint, lim: bigint, pfx: unknown, vkeys: unknown, bkeys: unknown, vt: unknown, bi: unknown): unknown {
  if ((j >= lim)) {
    return true;
  } else {
    const sfx = (pfx + numberToString(j));
    if ((al_truthy(xaAirR2SfxFreeP(vkeys, sfx, vt)) && al_truthy(xaAirR2SfxFreeP(bkeys, sfx, bi)))) {
      return xaAirR2uBaseFreeP(al_wrap((j + 1n)), lim, pfx, vkeys, bkeys, vt, bi);
    } else {
      return null;
    }
  }
}

export function xaAirR2uEmit(fn: unknown, blocks: unknown, hbid: bigint, preBid: bigint, lbids: unknown, lset: unknown, defset: unknown, trip: bigint, pos: bigint, ic: unknown, stp: bigint, ivBits: unknown, exitOnTrue: unknown, hexit: bigint, vt: unknown): unknown {
  const nb = al_len(blocks);
  const bi = xaAirFnBlkidx(fn);
  const hblk = al_vec_ref(blocks, hbid);
  const hname = al_str(xaAirBlkName(hblk));
  const pblk = al_vec_ref(blocks, preBid);
  const ptm = xaAirBlkTerm(pblk);
  const lsetN = xaAirR2uLsetNames(lbids, blocks, new Map());
  const heBlk = (((hexit >= 0n) && (!lset.has(hexit))) ? al_vec_ref(blocks, hexit) : null);
  const heCloneP = (
    al_bool((!(heBlk === null))) &&
    al_bool((!(al_truthy(xaAirR2uNoEsc(blocks, hexit, al_wrap((hexit + 1n)), new Map(), defset)))))
  );
  const defkeys = mapKeys(defset);
  const pfx = xaAirR2uPickBase(defkeys, mapKeys(lsetN), vt, bi, hbid, trip);
  const tsfx = (pfx + numberToString(trip));
  const h0Nm = (hname + (pfx + "0"));
  const htNm = (hname + tsfx);
  const pinP = al_bool((!(head(ic) === null)));
  const clones = xaAirR2uCloneAll(0n, trip, lbids, hbid, blocks, hname, lsetN, defkeys, pfx, exitOnTrue, ivBits, tail(ic), stp, pinP, null);
  const vrenT = xaAirR2uBuildVren(defkeys, tsfx, new Map());
  const htTas = xaAirR2uRenOps(xaAirTermArgs(xaAirBlkTerm(hblk)), vrenT, lsetN, hname, htNm, tsfx, null);
  const htNtm = xaAirMkTerm(
    "jump",
    [(al_truthy(exitOnTrue) ? nth(1n, htTas) : nth(2n, htTas))],
    xaAirTermSrc(xaAirBlkTerm(hblk)),
    null
  );
  const htBlk = xaAirMkBlk(
    -1n,
    htNm,
    xaAirR2uRenDsts(xaAirBlkParams(hblk), vrenT, null),
    xaAirR2uRenInsts(xaAirBlkInsts(hblk), 0n, al_len(xaAirBlkInsts(hblk)), vrenT, lsetN, hname, htNm, tsfx, null),
    htNtm,
    xaAirR2uStripLh(xaAirBlkAttrs(hblk), null)
  );
  const heCl = (
    (!al_truthy(heCloneP))
      ? null
      : (() => {
        const heIs = xaAirR2uRenHeInsts(xaAirBlkInsts(heBlk), 0n, al_len(xaAirBlkInsts(heBlk)), vrenT, null);
        const heTm = xaAirBlkTerm(heBlk);
        const heNtm = (
          (heTm === null)
            ? null
            : xaAirMkTerm(
              xaAirTermOp(heTm),
              xaAirR2uRenOps(xaAirTermArgs(heTm), vrenT, new Map(), "", "", "", null),
              xaAirTermSrc(heTm),
              xaAirTermAttrs(heTm)
            )
        );
        return [xaAirMkBlk(-1n, xaAirBlkName(heBlk), xaAirBlkParams(heBlk), heIs, heNtm, xaAirBlkAttrs(heBlk))];
      })()
  );
  const needHc = al_eq(head(ic), sym("range"));
  const hcNm = (al_truthy(needHc) ? xaAirOptLoopFreshBlk("_r2u_c", "", hbid, vt, new Map()) : null);
  const pinsts = (
    al_truthy(needHc)
      ? (() => {
        const kv = (tail(ic) >> 3n);
        return xaAirListToVec(
          xaAppendFast(
            reverse(xaAirOptGvnPrefix(xaAirBlkInsts(pblk), 0n, al_len(xaAirBlkInsts(pblk)), null)),
            [
              xaAirMkInst(
                [[hcNm, "val"]],
                "h.const",
                [[sym("imm-i"), kv]],
                ["fix", ["range", kv, kv]],
                null,
                null
              )
            ]
          )
        );
      })()
      : xaAirBlkInsts(pblk)
  );
  const pBref = head(xaAirTermArgs(ptm));
  const pArgs = (
    al_truthy(needHc)
      ? xaAirUivSetNth(nth(2n, pBref), pos, [sym("var"), hcNm], null)
      : nth(2n, pBref)
  );
  const npblk = xaAirMkBlk(
    preBid,
    xaAirBlkName(pblk),
    xaAirBlkParams(pblk),
    pinsts,
    xaAirMkTerm("jump", [[sym("blk-ref"), h0Nm, pArgs]], xaAirTermSrc(ptm), xaAirTermAttrs(ptm)),
    xaAirBlkAttrs(pblk)
  );
  const dropM = (al_truthy(heCloneP) ? mapPut(lset, hexit, true) : lset);
  const blks1 = xaAirR2uKeepBlks(blocks, 0n, nb, preBid, npblk, dropM, null);
  const blks2 = xaAirOptLAppendBlks(blks1, 0n, al_len(blks1), xaAppendFast(clones, cons(htBlk, heCl)), null);
  return xaAirOptLFnCore(xaAirOptLAlgFoldFn(xaAirOptLFnCore(xaAirOptRebuildFn(fn, blks2))));
}

// local
function xaAirR2uKeepBlks(blocks: readonly unknown[], b: bigint, nb: bigint, preBid: bigint, npblk: unknown, dropM: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    if ((b === preBid)) {
      return xaAirR2uKeepBlks(blocks, al_wrap((b + 1n)), nb, preBid, npblk, dropM, cons(npblk, acc));
    } else if (dropM.has(b)) {
      return xaAirR2uKeepBlks(blocks, al_wrap((b + 1n)), nb, preBid, npblk, dropM, acc);
    } else {
      return xaAirR2uKeepBlks(blocks, al_wrap((b + 1n)), nb, preBid, npblk, dropM, cons(al_vec_ref(blocks, b), acc));
    }
  }
}

/**
 * Constant-offset `v.load`/`v.store` & `l.load`/`l.store` forwarding + self-store DSE.
 * Caps store->load forwarding distance at `<= 160` insts on large blocks (`> 64` insts) to avoid extending live ranges across hundreds of FP ops and causing XMM stack spills.
 */
// local
function xaAirR2mFwdInsts(insts: readonly unknown[], i: bigint, n: bigint, vt: unknown, ents: unknown, subM: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return [(al_truthy(chg) ? xaAirListToVec(reverse(acc)) : insts), subM, chg];
  } else {
    const ins0 = al_vec_ref(insts, i);
    const ins = (
      (al_len(subM) === 0n)
        ? ins0
        : xaAirMkInst(
          xaAirInstDsts(ins0),
          xaAirInstOp(ins0),
          xaAirOptSubstOps(xaAirInstArgs(ins0), subM, null),
          xaAirInstFacts(ins0),
          xaAirInstSrc(ins0),
          xaAirInstAttrs(ins0)
        )
    );
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const ds = xaAirInstDsts(ins);
    if (((al_equal(op, "l.load") || al_equal(op, "v.load")) &&
      (xaListLen(as) === 3n) &&
      pairp(ds) &&
      (tail(ds) === null) &&
      (xaAirInstAttrs(ins) === null) &&
      (xaAirInstFacts(ins) === null) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(2n, as)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(2n, as)))) &&
      (xaAirVOpArg1(nth(2n, as)) >= 0n))) {
      const ty0 = xaAirVOpArg1(nth(0n, as));
      const tk = xaAirR2mTyKey(ty0);
      const sz = xaAirR2mTySz(ty0);
      const base = xaAirVOpArg1(nth(1n, as));
      const d = xaAirVOpArg1(nth(2n, as));
      const hit = ((sz > 0n) ? xaAirR2mFind(ents, base, tk, d) : null);
      const distOk = (
        (!(hit === null))
          ? (
            (n <= 64n)
              ? true
              : (() => {
                const hp = nth(6n, hit);
                return (numberp(hp) && al_bool((al_wrap((i - hp)) <= 160n)));
              })()
          )
          : null
      );
      const hitOk = (
        al_truthy(distOk)
          ? (
            al_eq(nth(5n, hit), sym("ld"))
              ? true
              : (
                ((sz === 8n) || (sz === 16n))
                  ? xaAirTypeEqP(xaAirVOpType(nth(4n, hit), vt), xaAirVDstType(head(ds)))
                  : null
              )
          )
          : null
      );
      if (al_truthy(hitOk)) {
        return xaAirR2mFwdInsts(insts, al_wrap((i + 1n)), n, vt, ents, mapPut(subM, xaAirVDstName(head(ds)), nth(4n, hit)), acc, true);
      } else {
        const e1 = (
          ((n <= 40n) && (sz > 0n))
            ? cons([base, tk, d, sz, [sym("var"), xaAirVDstName(head(ds))], sym("ld"), i], ents)
            : ents
        );
        return xaAirR2mFwdInsts(insts, al_wrap((i + 1n)), n, vt, e1, subM, cons(ins, acc), chg);
      }
    } else if (((al_equal(op, "l.store") || al_equal(op, "v.store")) &&
      (xaListLen(as) === 4n) &&
      (xaAirInstAttrs(ins) === null) &&
      (xaAirInstFacts(ins) === null) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(2n, as)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(2n, as)))) &&
      (xaAirVOpArg1(nth(2n, as)) >= 0n))) {
      const ty0 = xaAirVOpArg1(nth(0n, as));
      const tk = xaAirR2mTyKey(ty0);
      const sz = xaAirR2mTySz(ty0);
      const base = xaAirVOpArg1(nth(1n, as));
      const d = xaAirVOpArg1(nth(2n, as));
      const val = nth(3n, as);
      const cur = ((sz > 0n) ? xaAirR2mFind(ents, base, tk, d) : null);
      if ((sz <= 0n)) {
        return xaAirR2mFwdInsts(insts, al_wrap((i + 1n)), n, vt, null, subM, cons(ins, acc), chg);
      } else if (((!(cur === null)) && al_eq(nth(5n, cur), sym("st")) && al_equal(nth(4n, cur), val))) {
        return xaAirR2mFwdInsts(insts, al_wrap((i + 1n)), n, vt, ents, subM, acc, true);
      } else {
        const e1 = (
          al_eq(xaAirVOpTag(val), sym("var"))
            ? cons([base, tk, d, sz, val, sym("st"), i], xaAirR2mKill(ents, base, d, sz, null))
            : xaAirR2mKill(ents, base, d, sz, null)
        );
        return xaAirR2mFwdInsts(insts, al_wrap((i + 1n)), n, vt, e1, subM, cons(ins, acc), chg);
      }
    } else if ((al_equal(op, "l.loadx") ||
      al_equal(op, "l.val.bits") ||
      al_equal(op, "l.fix.word") ||
      al_equal(op, "l.bitcast") ||
      al_equal(op, "l.fadd") ||
      al_equal(op, "l.fsub") ||
      al_equal(op, "l.fmul") ||
      al_equal(op, "l.fdiv") ||
      al_equal(op, "l.fsqrt") ||
      al_equal(op, "l.ffloor") ||
      al_equal(op, "l.fceil") ||
      al_equal(op, "l.ftrunc") ||
      al_equal(op, "v.add") ||
      al_equal(op, "v.sub") ||
      al_equal(op, "v.mul") ||
      al_equal(op, "v.div") ||
      al_equal(op, "v.sqrt") ||
      al_equal(op, "v.broadcast") ||
      al_equal(op, "v.pack") ||
      al_equal(op, "v.packh") ||
      al_equal(op, "v.extract") ||
      al_equal(op, "l.add") ||
      al_equal(op, "l.sub") ||
      al_equal(op, "l.mul") ||
      al_equal(op, "l.sar") ||
      al_equal(op, "l.shl") ||
      al_equal(op, "l.sext") ||
      al_equal(op, "l.zext") ||
      al_equal(op, "l.trunc") ||
      al_equal(op, "l.and") ||
      al_equal(op, "l.or") ||
      al_equal(op, "l.xor") ||
      al_equal(op, "l.eq") ||
      al_equal(op, "l.ne") ||
      al_equal(op, "l.lt") ||
      al_equal(op, "l.le") ||
      al_equal(op, "l.gt") ||
      al_equal(op, "l.ge") ||
      al_equal(op, "l.ult") ||
      al_equal(op, "l.ule") ||
      al_equal(op, "l.select") ||
      al_equal(op, "h.const"))) {
      return xaAirR2mFwdInsts(insts, al_wrap((i + 1n)), n, vt, ents, subM, cons(ins, acc), chg);
    } else {
      return xaAirR2mFwdInsts(insts, al_wrap((i + 1n)), n, vt, null, subM, cons(ins, acc), chg);
    }
  }
}

// local
function xaAirR2mDseInsts(insts: readonly unknown[], i: bigint, liveSt: unknown, acc: unknown, chg: unknown): unknown {
  if ((i < 0n)) {
    return cons((al_truthy(chg) ? xaAirListToVec(acc) : insts), chg);
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    if (((al_equal(op, "l.store") || al_equal(op, "v.store")) &&
      (xaListLen(as) === 4n) &&
      (xaAirInstAttrs(ins) === null) &&
      (xaAirInstFacts(ins) === null) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(2n, as)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(2n, as)))) &&
      (xaAirVOpArg1(nth(2n, as)) >= 0n))) {
      const ty0 = xaAirVOpArg1(nth(0n, as));
      const tk = xaAirR2mTyKey(ty0);
      const sz = xaAirR2mTySz(ty0);
      const base = xaAirVOpArg1(nth(1n, as));
      const d = xaAirVOpArg1(nth(2n, as));
      if ((sz <= 0n)) {
        return xaAirR2mDseInsts(insts, al_wrap((i - 1n)), null, cons(ins, acc), chg);
      } else if ((!(xaAirR2mFind(liveSt, base, tk, d) === null))) {
        return xaAirR2mDseInsts(insts, al_wrap((i - 1n)), liveSt, acc, true);
      } else {
        return xaAirR2mDseInsts(insts, al_wrap((i - 1n)), cons([base, tk, d, sz, true], xaAirR2mKill(liveSt, base, d, sz, null)), cons(ins, acc), chg);
      }
    } else if (((al_equal(op, "l.load") || al_equal(op, "v.load")) &&
      (xaListLen(as) === 3n) &&
      (xaAirInstAttrs(ins) === null) &&
      (xaAirInstFacts(ins) === null) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("imm-type")) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(2n, as)), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(2n, as)))))) {
      const sz = xaAirR2mTySz(xaAirVOpArg1(nth(0n, as)));
      const base = xaAirVOpArg1(nth(1n, as));
      const d = xaAirVOpArg1(nth(2n, as));
      return xaAirR2mDseInsts(insts, al_wrap((i - 1n)), ((sz > 0n) ? xaAirR2mKill(liveSt, base, d, sz, null) : null), cons(ins, acc), chg);
    } else if ((al_equal(op, "l.val.bits") ||
      al_equal(op, "l.fix.word") ||
      al_equal(op, "l.bitcast") ||
      al_equal(op, "l.fadd") ||
      al_equal(op, "l.fsub") ||
      al_equal(op, "l.fmul") ||
      al_equal(op, "l.fdiv") ||
      al_equal(op, "l.fsqrt") ||
      al_equal(op, "l.ffloor") ||
      al_equal(op, "l.fceil") ||
      al_equal(op, "l.ftrunc") ||
      al_equal(op, "v.add") ||
      al_equal(op, "v.sub") ||
      al_equal(op, "v.mul") ||
      al_equal(op, "v.div") ||
      al_equal(op, "v.sqrt") ||
      al_equal(op, "v.broadcast") ||
      al_equal(op, "v.pack") ||
      al_equal(op, "v.packh") ||
      al_equal(op, "v.extract") ||
      al_equal(op, "l.add") ||
      al_equal(op, "l.sub") ||
      al_equal(op, "l.mul") ||
      al_equal(op, "l.sar") ||
      al_equal(op, "l.shl") ||
      al_equal(op, "l.sext") ||
      al_equal(op, "l.zext") ||
      al_equal(op, "l.trunc") ||
      al_equal(op, "l.and") ||
      al_equal(op, "l.or") ||
      al_equal(op, "l.xor") ||
      al_equal(op, "l.eq") ||
      al_equal(op, "l.ne") ||
      al_equal(op, "l.lt") ||
      al_equal(op, "l.le") ||
      al_equal(op, "l.gt") ||
      al_equal(op, "l.ge") ||
      al_equal(op, "l.ult") ||
      al_equal(op, "l.ule") ||
      al_equal(op, "l.select") ||
      al_equal(op, "h.const"))) {
      return xaAirR2mDseInsts(insts, al_wrap((i - 1n)), liveSt, cons(ins, acc), chg);
    } else {
      return xaAirR2mDseInsts(insts, al_wrap((i - 1n)), null, cons(ins, acc), chg);
    }
  }
}

// local
function xaAirR2mBlks(blocks: readonly unknown[], b: bigint, nb: bigint, vt: unknown, subM: unknown, acc: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return [xaAirListToVec(reverse(acc)), subM, chg];
  } else {
    const blk = al_vec_ref(blocks, b);
    const iv = xaAirBlkInsts(blk);
    const fr = xaAirR2mFwdInsts(iv, 0n, al_len(iv), vt, null, new Map(), null, null);
    const dr = xaAirR2mDseInsts(nth(0n, fr), al_wrap((al_len(nth(0n, fr)) - 1n)), null, null, null);
    const bchg = al_or(nth(2n, fr), () => tail(dr));
    const nblk = (
      al_truthy(bchg)
        ? xaAirMkBlk(
          b,
          xaAirBlkName(blk),
          xaAirBlkParams(blk),
          head(dr),
          xaAirBlkTerm(blk),
          xaAirBlkAttrs(blk)
        )
        : blk
    );
    const sm1 = (
      (al_len(nth(1n, fr)) === 0n)
        ? subM
        : xaAirR2mMergeMap(mapKeys(nth(1n, fr)), nth(1n, fr), subM)
    );
    return xaAirR2mBlks(blocks, al_wrap((b + 1n)), nb, vt, sm1, cons(nblk, acc), (al_truthy(chg) ? chg : bchg));
  }
}

export function xaAirR2mMergeMap(ks: unknown, src: unknown, dst: unknown): unknown {
  if ((ks === null)) {
    return dst;
  } else {
    return xaAirR2mMergeMap(tail(ks), src, mapPut(dst, head(ks), (src.get(head(ks)) ?? null)));
  }
}

export function xaAirOptR2MemfwdFn(fn: unknown): unknown {
  if ((!al_truthy(xaAirOptLoopEnabledP(fn)))) {
    return fn;
  } else {
    const blocks = xaAirFnBlocks(fn);
    const nb = al_len(blocks);
    const vt = xaAirFnValtbl(fn);
    const r = xaAirR2mBlks(blocks, 0n, nb, vt, new Map(), null, null);
    if ((!(al_truthy(nth(2n, r))))) {
      return fn;
    } else {
      const blks1 = nth(0n, r);
      const sm0 = nth(1n, r);
      const n0 = al_len(sm0);
      const sm = ((n0 === 0n) ? sm0 : xaAirR2mFlatten(mapKeys(sm0), sm0, al_wrap((n0 + 2n)), new Map()));
      if (((sm === null) || ((al_len(sm) > 0n) && (!(al_truthy(xaAirR2uFactsCleanP(fn, blocks, sm))))))) {
        return fn;
      } else {
        const blks2 = ((al_len(sm) === 0n) ? blks1 : xaAirOptApplySubstBlks(blks1, 0n, nb, sm, null));
        return xaAirOptLCfgDce(xaAirOptRebuildFn(fn, blks2));
      }
    }
  }
}

export function xaAirR2jBindParams(ps: unknown, args: unknown, sm: unknown): unknown {
  if (((ps === null) || (args === null))) {
    return sm;
  } else {
    return xaAirR2jBindParams(tail(ps), tail(args), mapPut(sm, xaAirVParamName(head(ps)), head(args)));
  }
}

/**
 * Preserve `handler`, `loop-header`, `lv-avx2`, `lv-wdisp`, `pwf-cold`, `cold` (unless `cur-cold`), and `lv-wfh`
 * whenever the function has any `lv-wdisp` ACR-revocable dispatch block; allow benign unrolled metadata attrs.
 */
// local
function xaAirR2jAttrsOkP(tat: unknown, curCold: unknown, hasWdisp: unknown): unknown {
  if ((tat === null)) {
    return true;
  } else if (al_truthy((() => {
    const s = al_str((pairp(head(tat)) ? head(head(tat)) : head(tat)));
    return (
      al_equal(s, "r3wg-done")
        ? true
        : (
          al_equal(s, "lv-bce-fh")
            ? true
            : al_or(
              (al_truthy(curCold) ? al_equal(s, "cold") : null),
              () => (al_bool((!al_truthy(hasWdisp))) && al_equal(s, "lv-wfh"))
            )
        )
    );
  })())) {
    return xaAirR2jAttrsOkP(tail(tat), curCold, hasWdisp);
  } else {
    return null;
  }
}

// local
function xaAirR2jHasWdispP(blocks: readonly unknown[], b: bigint, nb: bigint): unknown {
  if ((b >= nb)) {
    return null;
  } else if (al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(al_vec_ref(blocks, b)), "lv-wdisp"))) {
    return true;
  } else {
    return xaAirR2jHasWdispP(blocks, al_wrap((b + 1n)), nb);
  }
}

/** Find a single-pred jump target `tid` safe to merge into `b`, preserving target block attributes (`lv-avx2`, `cold`, etc.). */
// local
function xaAirR2jFind(blocks: readonly unknown[], b: bigint, nb: bigint, blkidx: unknown, predCnt: unknown, instTgts: unknown, frefs: unknown, maxBi: bigint, hasWdisp: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const blk = al_vec_ref(blocks, b);
    const tm = xaAirBlkTerm(blk);
    if (((tm === null) ||
      (!(al_equal(al_str(xaAirTermOp(tm)), "jump"))) ||
      (!(xaAirTermAttrs(tm) === null)))) {
      return xaAirR2jFind(blocks, al_wrap((b + 1n)), nb, blkidx, predCnt, instTgts, frefs, maxBi, hasWdisp);
    } else {
      const tas = xaAirTermArgs(tm);
      const bref = (
        (pairp(tas) && (tail(tas) === null) && al_eq(xaAirVOpTag(head(tas)), sym("blk-ref")))
          ? head(tas)
          : null
      );
      const tnm = ((bref === null) ? null : al_str(xaAirVOpArg1(bref)));
      const tid = ((tnm === null) ? null : (blkidx.get(tnm) ?? null));
      if (((tid === null) ||
        (tid === 0n) ||
        (tid === b) ||
        (!(al_equal((predCnt.get(tid) ?? null), 1n))) ||
        instTgts.has(tnm))) {
        return xaAirR2jFind(blocks, al_wrap((b + 1n)), nb, blkidx, predCnt, instTgts, frefs, maxBi, hasWdisp);
      } else {
        const tblk = al_vec_ref(blocks, tid);
        const tat = xaAirBlkAttrs(tblk);
        const tps = xaAirBlkParams(tblk);
        if (((!(al_truthy(xaAirR2jAttrsOkP(tat, xaAirVHasAttrP(xaAirBlkAttrs(blk), "cold"), hasWdisp)))) ||
          al_truthy(xaAirOptLScStartsPinnedP(xaAirBlkInsts(tblk))) ||
          ((maxBi >= 0n) && (al_len(xaAirBlkInsts(tblk)) > maxBi)) ||
          (!(xaListLen(tps) === xaListLen(nth(2n, bref)))) ||
          (!(al_truthy(xaAirR2NoFrefsP(mapKeys(xaAirOptLoopDset(tps, new Map())), frefs)))))) {
          return xaAirR2jFind(blocks, al_wrap((b + 1n)), nb, blkidx, predCnt, instTgts, frefs, maxBi, hasWdisp);
        } else {
          return [b, tid, nth(2n, bref)];
        }
      }
    }
  }
}

// local
function xaAirR2jApply(fn: unknown, blocks: readonly unknown[], nb: bigint, hit: unknown): unknown {
  const aid = nth(0n, hit);
  const bid = nth(1n, hit);
  const eargs = nth(2n, hit);
  const ablk = al_vec_ref(blocks, aid);
  const bblk = al_vec_ref(blocks, bid);
  const sm = xaAirR2jBindParams(xaAirBlkParams(bblk), eargs, new Map());
  const ai = xaAirBlkInsts(ablk);
  const bi = xaAirBlkInsts(bblk);
  const comb = xaAirListToVec(
    xaAppendFast(
      reverse(xaAirOptGvnPrefix(ai, 0n, al_len(ai), null)),
      reverse(xaAirOptGvnPrefix(bi, 0n, al_len(bi), null))
    )
  );
  const nablk = xaAirMkBlk(
    aid,
    xaAirBlkName(ablk),
    xaAirBlkParams(ablk),
    comb,
    xaAirBlkTerm(bblk),
    xaAirBlkAttrs(ablk)
  );
  const blks1 = xaAirR2uKeepBlks(blocks, 0n, nb, aid, nablk, mapPut(new Map(), bid, true), null);
  const blks2 = ((al_len(sm) === 0n) ? blks1 : xaAirOptApplySubstBlks(blks1, 0n, al_len(blks1), sm, null));
  return xaAirOptRebuildFn(fn, blks2);
}

export function xaAirR2jLoopEx(fn: unknown, rem: bigint, maxBi: bigint): unknown {
  if ((rem <= 0n)) {
    return fn;
  } else {
    const blocks = xaAirFnBlocks(fn);
    const nb = al_len(blocks);
    if ((nb < 2n)) {
      return fn;
    } else {
      const blkidx = xaAirFnBlkidx(fn);
      const predCnt = xaAirOptLDpPredCounts(blocks, 0n, nb, blkidx, new Map());
      const instTgts = xaAirDbpInstTgtsBlks(blocks, 0n, nb, new Map());
      const frefs = xaAirUivFactRefs(fn, blocks, 0n, nb, xaAirDbpMarkPfacts(xaAirFnParams(fn), new Map()));
      const hasWdisp = xaAirR2jHasWdispP(blocks, 0n, nb);
      const hit = xaAirR2jFind(blocks, 0n, nb, blkidx, predCnt, instTgts, frefs, maxBi, hasWdisp);
      if ((hit === null)) {
        return fn;
      } else {
        return xaAirR2jLoopEx(xaAirR2jApply(fn, blocks, nb, hit), al_wrap((rem - 1n)), maxBi);
      }
    }
  }
}

export function xaAirR2jLoop(fn: unknown, rem: bigint): unknown {
  return xaAirR2jLoopEx(fn, rem, -1n);
}

/**
 * Recognize a self-recursive call/alloc-free leaf base case at entry (stores allowed; cloned faithfully):
 *   entry -> [optional cold-trap-guarded fallthrough b1] -> br (l.eq (l.val.bits p_k) (i C)) base_blk rec_blk
 * where `base_blk` is call/alloc-free (<= 6 insts) ending in `(ret rv)`.
 */
// local
function xaAirR2rlPureInstsP(insts: readonly unknown[], i: bigint, n: bigint): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const op = al_str(xaAirInstOp(al_vec_ref(insts, i)));
    if ((al_truthy(xaAirVAnyCallOpP(op)) ||
      al_equal(op, "h.refine") ||
      al_equal(op, "l.alloc") ||
      al_equal(op, "l.alloc.clo") ||
      al_equal(op, "h.arena.enter") ||
      al_equal(op, "h.arena.exit") ||
      al_equal(op, "h.catch.enter") ||
      al_equal(op, "h.catch.exit"))) {
      return null;
    } else {
      return xaAirR2rlPureInstsP(insts, al_wrap((i + 1n)), n);
    }
  }
}

export function xaAirR2rlColdTrapP(blk: unknown): unknown {
  const tm = xaAirBlkTerm(blk);
  return (
    al_bool((!(tm === null))) &&
    (
      (al_equal(al_str(xaAirTermOp(tm)), "trap") || al_equal(al_str(xaAirTermOp(tm)), "unreachable")) &&
      al_bool((!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")))))
    )
  );
}

// local
function xaAirR2rlBlkPlainP(blk: unknown, instTgts: unknown): unknown {
  const at = xaAirBlkAttrs(blk);
  return (
    al_bool((!(al_truthy(xaAirVHasAttrP(at, "handler"))))) &&
    (
      al_bool((!(al_truthy(xaAirVHasAttrP(at, "loop-header"))))) &&
      al_bool((!instTgts.has(al_str(xaAirBlkName(blk)))))
    )
  );
}

// local
function xaAirR2rlMatchBase(fn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  const blkidx = xaAirFnBlkidx(fn);
  if (((nb < 4n) ||
    (!(xaListLen(xaAirFnRets(fn)) === 1n)) ||
    al_truthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "opt-size")) ||
    al_truthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "wproof-body")))) {
    return null;
  } else {
    const instTgts = xaAirDbpInstTgtsBlks(blocks, 0n, nb, new Map());
    const b0 = al_vec_ref(blocks, 0n);
    const tm0 = xaAirBlkTerm(b0);
    const i0 = xaAirBlkInsts(b0);
    if (((tm0 === null) ||
      (!(al_equal(al_str(xaAirTermOp(tm0)), "br"))) ||
      (!(xaAirTermAttrs(tm0) === null)) ||
      (!(al_truthy(xaAirR2rlBlkPlainP(b0, instTgts)))) ||
      (!(al_truthy(xaAirR2rlPureInstsP(i0, 0n, al_len(i0))))) ||
      (al_len(i0) > 8n))) {
      return null;
    } else {
      const tas0 = xaAirTermArgs(tm0);
      const t0 = (
        ((xaListLen(tas0) >= 3n) && al_eq(xaAirVOpTag(nth(1n, tas0)), sym("blk-ref")))
          ? (blkidx.get(xaAirVOpArg1(nth(1n, tas0))) ?? null)
          : null
      );
      const f0 = (
        ((xaListLen(tas0) >= 3n) && al_eq(xaAirVOpTag(nth(2n, tas0)), sym("blk-ref")))
          ? (blkidx.get(xaAirVOpArg1(nth(2n, tas0))) ?? null)
          : null
      );
      const step1 = (((!(t0 === null)) &&
        (!(f0 === null)) &&
        al_truthy(xaAirR2rlColdTrapP(al_vec_ref(blocks, f0))) &&
        (nth(2n, nth(1n, tas0)) === null) &&
        (nth(2n, nth(2n, tas0)) === null)) ? [t0, f0, true] : (((!(t0 === null)) &&
        (!(f0 === null)) &&
        al_truthy(xaAirR2rlColdTrapP(al_vec_ref(blocks, t0))) &&
        (nth(2n, nth(1n, tas0)) === null) &&
        (nth(2n, nth(2n, tas0)) === null)) ? [f0, t0, null] : null));
      const chkBid = ((step1 === null) ? 0n : nth(0n, step1));
      const trapBid = ((step1 === null) ? -1n : nth(1n, step1));
      const bchk = al_vec_ref(blocks, chkBid);
      const ichk = xaAirBlkInsts(bchk);
      const tmc = xaAirBlkTerm(bchk);
      if (((tmc === null) ||
        (!(al_equal(al_str(xaAirTermOp(tmc)), "br"))) ||
        (!(xaAirTermAttrs(tmc) === null)) ||
        (!(al_truthy(xaAirR2rlBlkPlainP(bchk, instTgts)))) ||
        ((trapBid >= 0n) && instTgts.has(al_str(xaAirBlkName(al_vec_ref(blocks, trapBid))))) ||
        (!(al_truthy(xaAirR2rlPureInstsP(ichk, 0n, al_len(ichk))))) ||
        (al_len(ichk) > 8n))) {
        return null;
      } else {
        const tasc = xaAirTermArgs(tmc);
        const nc = al_len(ichk);
        const cins = ((nc >= 1n) ? al_vec_ref(ichk, al_wrap((nc - 1n))) : null);
        const cop = ((cins === null) ? "" : al_str(xaAirInstOp(cins)));
        const cas = ((cins === null) ? null : xaAirInstArgs(cins));
        const condOk = (
          al_bool((!(cins === null))) &&
          (
            (al_equal(cop, "l.eq") || al_equal(cop, "l.ne")) &&
            (
              al_bool((xaListLen(cas) === 2n)) &&
              (
                al_eq(xaAirVOpTag(nth(0n, cas)), sym("var")) &&
                (
                  al_eq(xaAirVOpTag(nth(1n, cas)), sym("imm-i")) &&
                  (
                    al_eq(xaAirVOpTag(nth(0n, tasc)), sym("var")) &&
                    al_equal(xaAirVOpArg1(nth(0n, tasc)), xaAirVDstName(head(xaAirInstDsts(cins))))
                  )
                )
              )
            )
          )
        );
        const baseRef = ((!al_truthy(condOk)) ? null : (al_equal(cop, "l.eq") ? nth(1n, tasc) : nth(2n, tasc)));
        const baseId = (
          ((!(baseRef === null)) &&
            al_eq(xaAirVOpTag(baseRef), sym("blk-ref")) &&
            (nth(2n, baseRef) === null))
            ? (blkidx.get(xaAirVOpArg1(baseRef)) ?? null)
            : null
        );
        const bbase = ((baseId === null) ? null : al_vec_ref(blocks, baseId));
        const tmb = ((bbase === null) ? null : xaAirBlkTerm(bbase));
        const rv = (
          ((!(tmb === null)) &&
            al_equal(al_str(xaAirTermOp(tmb)), "ret") &&
            (xaAirTermAttrs(tmb) === null) &&
            al_truthy(xaAirR2rlBlkPlainP(bbase, instTgts)) &&
            (xaListLen(xaAirTermArgs(tmb)) === 1n) &&
            al_truthy(xaAirR2rlPureInstsP(xaAirBlkInsts(bbase), 0n, al_len(xaAirBlkInsts(bbase)))) &&
            (al_len(xaAirBlkInsts(bbase)) <= 6n))
            ? head(xaAirTermArgs(tmb))
            : null
        );
        const vbP = (
          al_bool((!(rv === null))) &&
          al_bool((!(al_truthy(xaAirR2rlIsParamP(xaAirVOpArg1(nth(0n, cas)), xaAirBlkParams(b0))))))
        );
        const pidx = (
          (rv === null)
            ? -1n
            : xaAirR2rlParamOf(xaAirVOpArg1(nth(0n, cas)), xaAirBlkParams(b0), i0, ichk, 0n)
        );
        if ((pidx < 0n)) {
          return null;
        } else {
          return [
            pidx,
            xaAirVOpArg1(nth(1n, cas)),
            chkBid,
            trapBid,
            baseId,
            rv,
            ((step1 === null) ? null : nth(2n, step1)),
            vbP
          ];
        }
      }
    }
  }
}

// local
function xaAirR2rlIsParamP(vnm: unknown, ps: unknown): unknown {
  if ((ps === null)) {
    return null;
  } else if (al_equal(xaAirVParamName(head(ps)), vnm)) {
    return true;
  } else {
    return xaAirR2rlIsParamP(vnm, tail(ps));
  }
}

export function xaAirR2rlParamOf(vnm: unknown, ps: unknown, i0: unknown, ichk: unknown, i: bigint): bigint {
  if ((ps === null)) {
    return -1n;
  } else {
    const pn = xaAirVParamName(head(ps));
    if ((al_equal(pn, vnm) ||
      al_equal(xaAirUivFindVbits(i0, 0n, al_len(i0), pn), vnm) ||
      al_equal(xaAirUivFindVbits(ichk, 0n, al_len(ichk), pn), vnm))) {
      return i;
    } else {
      return xaAirR2rlParamOf(vnm, tail(ps), i0, ichk, al_wrap((i + 1n)));
    }
  }
}

export function xaAirR2rlNoRegP(iv: readonly unknown[], i: bigint, n: bigint): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const op = al_str(xaAirInstOp(al_vec_ref(iv, i)));
    if ((((al_len(op) >= 8n) && al_truthy(stringEqAt(op, 0n, "h.catch."))) ||
      ((al_len(op) >= 8n) && al_truthy(stringEqAt(op, 0n, "h.arena."))))) {
      return null;
    } else {
      return xaAirR2rlNoRegP(iv, al_wrap((i + 1n)), n);
    }
  }
}

// local
function xaAirR2rlFindInst(insts: readonly unknown[], i: bigint, n: bigint, fname: unknown, np: bigint): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const ds = xaAirInstDsts(ins);
    const as = xaAirInstArgs(ins);
    if (((al_equal(op, "call") || al_equal(op, "call.u")) &&
      pairp(ds) &&
      (tail(ds) === null) &&
      pairp(as) &&
      al_eq(xaAirVOpTag(head(as)), sym("imm-sym")) &&
      al_equal(al_str(xaAirVOpArg1(head(as))), fname) &&
      (xaListLen(tail(as)) === np))) {
      return [i, ins];
    } else {
      return xaAirR2rlFindInst(insts, al_wrap((i + 1n)), n, fname, np);
    }
  }
}

// local
function xaAirR2rlFindSite(blocks: readonly unknown[], b: bigint, lim: bigint, fname: unknown, np: bigint, skipM: unknown, instTgts: unknown): unknown {
  if ((b >= lim)) {
    return null;
  } else {
    const blk = al_vec_ref(blocks, b);
    if ((skipM.has(b) ||
      al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")) ||
      instTgts.has(al_str(xaAirBlkName(blk))) ||
      (!(al_truthy(xaAirR2rlNoRegP(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)))))))) {
      return xaAirR2rlFindSite(blocks, al_wrap((b + 1n)), lim, fname, np, skipM, instTgts);
    } else {
      const iv = xaAirBlkInsts(blk);
      const hit = xaAirR2rlFindInst(iv, 0n, al_len(iv), fname, np);
      if ((hit === null)) {
        return xaAirR2rlFindSite(blocks, al_wrap((b + 1n)), lim, fname, np, skipM, instTgts);
      } else {
        return cons(b, hit);
      }
    }
  }
}

/** Inline the matched leaf base case at self-call site `(bid idx call-ins)` in `fn`. */
// local
function xaAirR2rlApply(fn: unknown, spec: unknown, site: unknown, seq: bigint): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  const vt = xaAirFnValtbl(fn);
  const bi = xaAirFnBlkidx(fn);
  const pidx = nth(0n, spec);
  const kval = nth(1n, spec);
  const chkBid = nth(2n, spec);
  const trapBid = nth(3n, spec);
  const baseId = nth(4n, spec);
  const rv = nth(5n, spec);
  const tIsChk = nth(6n, spec);
  const vbP = nth(7n, spec);
  const bid = nth(0n, site);
  const idx = nth(1n, site);
  const cins = nth(2n, site);
  const cdst = head(xaAirInstDsts(cins));
  const rty = xaAirVDstType(cdst);
  const cargs = tail(xaAirInstArgs(cins));
  const blk = al_vec_ref(blocks, bid);
  const iv = xaAirBlkInsts(blk);
  const ni = al_len(iv);
  const b0 = al_vec_ref(blocks, 0n);
  const bchk = al_vec_ref(blocks, chkBid);
  const bbase = al_vec_ref(blocks, baseId);
  const ps0 = xaAirBlkParams(b0);
  const pmap = xaAirR2jBindParams(ps0, cargs, new Map());
  const dset0 = xaAirOptLoopDsetInsts(xaAirBlkInsts(b0), 0n, al_len(xaAirBlkInsts(b0)), new Map());
  const dset1 = (
    (chkBid === 0n)
      ? dset0
      : xaAirOptLoopDsetInsts(xaAirBlkInsts(bchk), 0n, al_len(xaAirBlkInsts(bchk)), dset0)
  );
  const dset2 = xaAirOptLoopDsetInsts(xaAirBlkInsts(bbase), 0n, al_len(xaAirBlkInsts(bbase)), dset1);
  const dset3 = (
    (trapBid < 0n)
      ? dset2
      : xaAirOptLoopDsetInsts(
        xaAirBlkInsts(al_vec_ref(blocks, trapBid)),
        0n,
        al_len(xaAirBlkInsts(al_vec_ref(blocks, trapBid))),
        dset2
      )
  );
  const rvSub = (
    (al_eq(xaAirVOpTag(rv), sym("var")) && pmap.has(xaAirVOpArg1(rv)))
      ? (pmap.get(xaAirVOpArg1(rv)) ?? null)
      : rv
  );
  const cFs = xaAirInstFacts(cins);
  if (((!(al_truthy(xaAirR2uFactsCleanP(fn, blocks, dset3)))) ||
    (!(al_truthy(xaAirR2uFactsCleanP(fn, blocks, pmap)))) ||
    ((!(cFs === null)) &&
      (!(((!(al_eq(xaAirVOpTag(rv), sym("var")))) || pmap.has(xaAirVOpArg1(rv))) &&
        al_truthy(xaAirOptLlFactsCoverP(cFs, xaAirOptLlArgFacts(rvSub, vt, blocks)))))))) {
    return fn;
  } else {
    const sfx = xaAirR2PickSfx("_rl", mapKeys(dset3), null, vt, bi, seq);
    const vren = xaAirR2uBuildVren(mapKeys(dset3), sfx, new Map());
    const lsetN = new Map();
    const argk = nth(pidx, cargs);
    const vbNm = xaAirOptLoopFreshBlk("_rlb_", "", seq, vt, new Map());
    const cmpNm = xaAirOptLoopFreshBlk("_rlc_", "", seq, vt, mapPut(new Map(), vbNm, true));
    const rslNm = xaAirOptLoopFreshBlk("_rls_", "", seq, vt, mapPut(mapPut(new Map(), vbNm, true), cmpNm, true));
    const fastNm = xaAirOptLoopFreshBlk("rl_fast_", "", seq, bi, new Map());
    const fchkNm = xaAirOptLoopFreshBlk("rl_fchk_", "", seq, bi, mapPut(new Map(), fastNm, true));
    const ftrapNm = xaAirOptLoopFreshBlk(
      "rl_ftrap_",
      "",
      seq,
      bi,
      mapPut(mapPut(new Map(), fastNm, true), fchkNm, true)
    );
    const slowNm = xaAirOptLoopFreshBlk(
      "rl_slow_",
      "",
      seq,
      bi,
      mapPut(mapPut(mapPut(new Map(), fastNm, true), fchkNm, true), ftrapNm, true)
    );
    const contNm = xaAirOptLoopFreshBlk(
      "rl_cont_",
      "",
      seq,
      bi,
      mapPut(mapPut(mapPut(mapPut(new Map(), fastNm, true), fchkNm, true), ftrapNm, true), slowNm, true)
    );
    const preIs = reverse(xaAirOptGvnPrefix(iv, 0n, idx, null));
    const chkIs = (
      al_truthy(vbP)
        ? [
          xaAirMkInst([[vbNm, "i64"]], "l.val.bits", [argk], null, null, null),
          xaAirMkInst([[cmpNm, "b1"]], "l.eq", [[sym("var"), vbNm], [sym("imm-i"), kval]], null, null, null)
        ]
        : [xaAirMkInst([[cmpNm, "b1"]], "l.eq", [argk, [sym("imm-i"), kval]], null, null, null)]
    );
    const nbHead = xaAirMkBlk(
      bid,
      xaAirBlkName(blk),
      xaAirBlkParams(blk),
      xaAirListToVec(xaAppendFast(preIs, chkIs)),
      xaAirMkTerm(
        "br",
        [[sym("var"), cmpNm], [sym("blk-ref"), fastNm, null], [sym("blk-ref"), slowNm, null]],
        null,
        null
      ),
      xaAirBlkAttrs(blk)
    );
    const postIs = xaAirR1VecSlice(iv, al_wrap((idx + 1n)), ni, null);
    const cdstP = (
      (xaAirInstFacts(cins) === null)
        ? [xaAirVDstName(cdst), rty]
        : [xaAirVDstName(cdst), rty, xaAirInstFacts(cins)]
    );
    const nbCont = xaAirMkBlk(
      -1n,
      contNm,
      [cdstP],
      postIs,
      xaAirBlkTerm(blk),
      xaAirR2uStripLh(xaAirBlkAttrs(blk), null)
    );
    const cins2 = xaAirMkInst(
      [[rslNm, rty]],
      xaAirInstOp(cins),
      xaAirInstArgs(cins),
      xaAirInstFacts(cins),
      xaAirInstSrc(cins),
      xaAirInstAttrs(cins)
    );
    const nbSlow = xaAirMkBlk(
      -1n,
      slowNm,
      null,
      xaAirListToVec([cins2]),
      xaAirMkTerm("jump", [[sym("blk-ref"), contNm, [[sym("var"), rslNm]]]], null, null),
      null
    );
    const rvR = head(xaAirOptSubstOps(xaAirR2uRenOps([rv], vren, lsetN, "", "", sfx, null), pmap, null));
    const i0R = xaAirR2rlSubInsts(xaAirR2uRenInsts(xaAirBlkInsts(b0), 0n, al_len(xaAirBlkInsts(b0)), vren, lsetN, "", "", sfx, null), pmap);
    const ibR = xaAirR2rlSubInsts(xaAirR2uRenInsts(xaAirBlkInsts(bbase), 0n, al_len(xaAirBlkInsts(bbase)), vren, lsetN, "", "", sfx, null), pmap);
    const extra = (
      (chkBid === 0n)
        ? (() => {
          const fi = xaAirListToVec(
            xaAppendFast(
              reverse(xaAirOptGvnPrefix(i0R, 0n, al_len(i0R), null)),
              reverse(xaAirOptGvnPrefix(ibR, 0n, al_len(ibR), null))
            )
          );
          const nbFast = xaAirMkBlk(
            -1n,
            fastNm,
            null,
            fi,
            xaAirMkTerm("jump", [[sym("blk-ref"), contNm, [rvR]]], null, null),
            null
          );
          return [nbFast, nbSlow, nbCont];
        })()
        : (() => {
          const icR = xaAirR2rlSubInsts(xaAirR2uRenInsts(xaAirBlkInsts(bchk), 0n, al_len(xaAirBlkInsts(bchk)), vren, lsetN, "", "", sfx, null), pmap);
          const c0Op = head(xaAirOptSubstOps(
            xaAirR2uRenOps([nth(0n, xaAirTermArgs(xaAirBlkTerm(b0)))], vren, lsetN, "", "", sfx, null),
            pmap,
            null
          ));
          const nbFast = xaAirMkBlk(
            -1n,
            fastNm,
            null,
            i0R,
            xaAirMkTerm(
              "br",
              (
                al_truthy(tIsChk)
                  ? [c0Op, [sym("blk-ref"), fchkNm, null], [sym("blk-ref"), ftrapNm, null]]
                  : [c0Op, [sym("blk-ref"), ftrapNm, null], [sym("blk-ref"), fchkNm, null]]
              ),
              null,
              null
            ),
            null
          );
          const fcIs = xaAirListToVec(
            xaAppendFast(
              reverse(xaAirOptGvnPrefix(icR, 0n, al_len(icR), null)),
              reverse(xaAirOptGvnPrefix(ibR, 0n, al_len(ibR), null))
            )
          );
          const nbFchk = xaAirMkBlk(
            -1n,
            fchkNm,
            null,
            fcIs,
            xaAirMkTerm("jump", [[sym("blk-ref"), contNm, [rvR]]], null, null),
            null
          );
          const btr = al_vec_ref(blocks, trapBid);
          const trTm = xaAirBlkTerm(btr);
          const trIs = xaAirR2rlSubInsts(xaAirR2uRenInsts(xaAirBlkInsts(btr), 0n, al_len(xaAirBlkInsts(btr)), vren, lsetN, "", "", sfx, null), pmap);
          const trTm1 = xaAirMkTerm(
            xaAirTermOp(trTm),
            xaAirOptSubstOps(xaAirR2uRenOps(xaAirTermArgs(trTm), vren, lsetN, "", "", sfx, null), pmap, null),
            xaAirTermSrc(trTm),
            xaAirTermAttrs(trTm)
          );
          const nbFtrap = xaAirMkBlk(-1n, ftrapNm, null, trIs, trTm1, ["cold"]);
          return [nbFast, nbFchk, nbFtrap, nbSlow, nbCont];
        })()
    );
    const blks1 = xaAirR2ApplyEdits(blocks, 0n, nb, mapPut(new Map(), bid, nbHead), null);
    const blks2 = xaAirOptLAppendBlks(blks1, 0n, nb, extra, null);
    return xaAirOptRebuildFn(fn, blks2);
  }
}

export function xaAirR2rlSubInsts(insts: readonly unknown[], sm: unknown): unknown {
  return xaAirR2rlSubLoop(insts, 0n, al_len(insts), sm, null);
}

// local
function xaAirR2rlSubLoop(insts: readonly unknown[], i: bigint, n: bigint, sm: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const ins = al_vec_ref(insts, i);
    return xaAirR2rlSubLoop(insts, al_wrap((i + 1n)), n, sm, cons(
      xaAirMkInst(
        xaAirInstDsts(ins),
        xaAirInstOp(ins),
        xaAirOptSubstOps(xaAirInstArgs(ins), sm, null),
        xaAirInstFacts(ins),
        xaAirInstSrc(ins),
        xaAirInstAttrs(ins)
      ),
      acc
    ));
  }
}

// local
function xaAirR2rlRounds(fn: unknown, spec: unknown, origNb: bigint, seq: bigint, rem: bigint): unknown {
  if ((rem <= 0n)) {
    return fn;
  } else {
    const blocks = xaAirFnBlocks(fn);
    const skipM = mapPut(mapPut(mapPut(mapPut(new Map(), 0n, true), nth(2n, spec), true), nth(3n, spec), true), nth(4n, spec), true);
    const instTgts = xaAirDbpInstTgtsBlks(blocks, 0n, al_len(blocks), new Map());
    const site = xaAirR2rlFindSite(blocks, 1n, origNb, al_str(xaAirFnName(fn)), xaListLen(xaAirFnParams(fn)), skipM, instTgts);
    if ((site === null)) {
      return fn;
    } else {
      const fn1 = xaAirR2rlApply(fn, spec, site, seq);
      if (al_eq(fn1, fn)) {
        return fn;
      } else {
        return xaAirR2rlRounds(fn1, spec, origNb, al_wrap((seq + 1n)), al_wrap((rem - 1n)));
      }
    }
  }
}

export function xaAirOptR2RecLeafFn(fn: unknown): unknown {
  const at = xaAirFnAttrs(fn);
  if (((!al_truthy(xaAirOptLoopEnabledP(fn))) ||
    al_truthy(xaAirVHasAttrP(at, "opt-size")) ||
    al_truthy(xaAirVHasAttrP(at, "wproof-body")))) {
    return fn;
  } else {
    const spec = xaAirR2rlMatchBase(fn);
    if ((spec === null)) {
      return fn;
    } else {
      const f1 = xaAirR2rlRounds(fn, spec, al_len(xaAirFnBlocks(fn)), 0n, 3n);
      if (al_eq(f1, fn)) {
        return fn;
      } else {
        return xaAirOptLFnCore(f1);
      }
    }
  }
}

// local
function xaAirR2eqReach(wl: unknown, blocks: unknown, blkidx: unknown, seen: unknown): unknown {
  if ((wl === null)) {
    return seen;
  } else {
    const b = head(wl);
    if (seen.has(b)) {
      return xaAirR2eqReach(tail(wl), blocks, blkidx, seen);
    } else {
      const tm = xaAirBlkTerm(al_vec_ref(blocks, b));
      const nx = ((tm === null) ? null : xaAirR2eqTargs(xaAirTermArgs(tm), blkidx, null));
      return xaAirR2eqReach(xaRevPrepend(nx, tail(wl)), blocks, blkidx, mapPut(seen, b, true));
    }
  }
}

export function xaAirR2eqTargs(ops: unknown, bi: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return acc;
  } else {
    const a = head(ops);
    const tg = xaAirVOpTag(a);
    if (al_eq(tg, sym("blk-ref"))) {
      const id = (bi.get(al_str(xaAirVOpArg1(a))) ?? null);
      return xaAirR2eqTargs(tail(ops), bi, ((id === null) ? acc : cons(id, acc)));
    } else if (al_eq(tg, sym("sw-arm"))) {
      const br = nth(2n, a);
      const id = (al_eq(xaAirVOpTag(br), sym("blk-ref")) ? (bi.get(al_str(xaAirVOpArg1(br))) ?? null) : null);
      return xaAirR2eqTargs(tail(ops), bi, ((id === null) ? acc : cons(id, acc)));
    } else {
      return xaAirR2eqTargs(tail(ops), bi, acc);
    }
  }
}

// local
function xaAirR2eqHasEq(bids: unknown, blocks: unknown, v: unknown, k: bigint): unknown {
  if ((bids === null)) {
    return null;
  } else if (al_truthy(xaAirR2eqInstsHas(xaAirBlkInsts(al_vec_ref(blocks, head(bids))), 0n, al_len(xaAirBlkInsts(al_vec_ref(blocks, head(bids)))), v, k))) {
    return true;
  } else {
    return xaAirR2eqHasEq(tail(bids), blocks, v, k);
  }
}

// local
function xaAirR2eqInstsHas(insts: readonly unknown[], i: bigint, n: bigint, v: unknown, k: bigint): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_vec_ref(insts, i);
    const as = xaAirInstArgs(ins);
    if ((al_equal(al_str(xaAirInstOp(ins)), "l.eq") &&
      (xaListLen(as) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, as)), v) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), k))) {
      return true;
    } else {
      return xaAirR2eqInstsHas(insts, al_wrap((i + 1n)), n, v, k);
    }
  }
}

// local
function xaAirR2eqFindFastJmp(b: bigint, blocks: unknown, blkidx: unknown, predCnt: unknown, fuel: bigint): unknown {
  if ((fuel <= 0n)) {
    return null;
  } else {
    const blk = al_vec_ref(blocks, b);
    const tm = xaAirBlkTerm(blk);
    const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
    if (al_equal(top, "jump")) {
      const jid = (blkidx.get(al_str(xaAirVOpArg1(head(xaAirTermArgs(tm))))) ?? null);
      if (((!(jid === null)) && (!(al_equal((predCnt.get(jid) ?? null), 1n))))) {
        return cons(b, jid);
      } else {
        return null;
      }
    } else if (al_equal(top, "br")) {
      const tas = xaAirTermArgs(tm);
      const t1 = (blkidx.get(al_str(xaAirVOpArg1(nth(1n, tas)))) ?? null);
      const f1 = (blkidx.get(al_str(xaAirVOpArg1(nth(2n, tas)))) ?? null);
      if (((!(t1 === null)) &&
        (!(f1 === null)) &&
        al_truthy(xaAirR2rlColdTrapP(al_vec_ref(blocks, f1))) &&
        al_equal((predCnt.get(t1) ?? null), 1n))) {
        return xaAirR2eqFindFastJmp(t1, blocks, blkidx, predCnt, al_wrap((fuel - 1n)));
      } else if (((!(t1 === null)) &&
        (!(f1 === null)) &&
        al_truthy(xaAirR2rlColdTrapP(al_vec_ref(blocks, t1))) &&
        al_equal((predCnt.get(f1) ?? null), 1n))) {
        return xaAirR2eqFindFastJmp(f1, blocks, blkidx, predCnt, al_wrap((fuel - 1n)));
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

// local
function xaAirR2eqScan(blocks: readonly unknown[], b: bigint, nb: bigint, bi: unknown, predCnt: unknown, defM: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const blk = al_vec_ref(blocks, b);
    const tm = xaAirBlkTerm(blk);
    if (((tm === null) ||
      (!(al_equal(al_str(xaAirTermOp(tm)), "br"))) ||
      al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "loop-header")))) {
      return xaAirR2eqScan(blocks, al_wrap((b + 1n)), nb, bi, predCnt, defM);
    } else {
      const tas = xaAirTermArgs(tm);
      const ci = (
        ((xaListLen(tas) >= 3n) && al_eq(xaAirVOpTag(nth(0n, tas)), sym("var")))
          ? (defM.get(xaAirVOpArg1(nth(0n, tas))) ?? null)
          : null
      );
      const cas = (((!(ci === null)) && al_equal(al_str(xaAirInstOp(ci)), "l.eq")) ? xaAirInstArgs(ci) : null);
      const tid = (
        ((xaListLen(cas) === 2n) &&
          al_eq(xaAirVOpTag(nth(0n, cas)), sym("var")) &&
          al_eq(xaAirVOpTag(nth(1n, cas)), sym("imm-i")) &&
          al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, cas)))) &&
          al_eq(xaAirVOpTag(nth(1n, tas)), sym("blk-ref")))
          ? (bi.get(al_str(xaAirVOpArg1(nth(1n, tas)))) ?? null)
          : null
      );
      const fj = (
        ((!(tid === null)) && al_equal((predCnt.get(tid) ?? null), 1n))
          ? xaAirR2eqFindFastJmp(tid, blocks, bi, predCnt, 3n)
          : null
      );
      if ((fj === null)) {
        return xaAirR2eqScan(blocks, al_wrap((b + 1n)), nb, bi, predCnt, defM);
      } else {
        const v = xaAirVOpArg1(nth(0n, cas));
        const k = xaAirVOpArg1(nth(1n, cas));
        const rset = xaAirR2eqReach([tail(fj)], blocks, bi, new Map());
        const rbids = mapKeys(rset);
        if (((xaListLen(rbids) <= 12n) &&
          (!rset.has(b)) &&
          (!rset.has(head(fj))) &&
          al_truthy(xaAirR2eqHasEq(rbids, blocks, v, k)))) {
          return [head(fj), tail(fj), v, k, rset, rbids];
        } else {
          return xaAirR2eqScan(blocks, al_wrap((b + 1n)), nb, bi, predCnt, defM);
        }
      }
    }
  }
}

export function xaAirR2eqDset(bids: unknown, blocks: unknown, dset: unknown, bsetN: unknown): unknown {
  if ((bids === null)) {
    return cons(dset, bsetN);
  } else {
    const blk = al_vec_ref(blocks, head(bids));
    const iv = xaAirBlkInsts(blk);
    const d1 = xaAirOptLoopDset(xaAirBlkParams(blk), xaAirOptLoopDsetInsts(iv, 0n, al_len(iv), dset));
    return xaAirR2eqDset(tail(bids), blocks, d1, mapPut(bsetN, al_str(xaAirBlkName(blk)), true));
  }
}

// local
function xaAirR2eqClone(bids: unknown, blocks: unknown, vren: unknown, bsetN: unknown, sfx: unknown, v: unknown, k: bigint, acc: unknown): unknown {
  if ((bids === null)) {
    return reverse(acc);
  } else {
    const blk = al_vec_ref(blocks, head(bids));
    const bn = (al_str(xaAirBlkName(blk)) + sfx);
    const nps = xaAirR2uRenDsts(xaAirBlkParams(blk), vren, null);
    const is0 = xaAirR2uRenInsts(xaAirBlkInsts(blk), 0n, al_len(xaAirBlkInsts(blk)), vren, bsetN, "", "", sfx, null);
    const nis = xaAirR2rlSubInsts(is0, mapPut(new Map(), v, [sym("imm-i"), k]));
    const tm = xaAirBlkTerm(blk);
    const ntm = (
      (tm === null)
        ? null
        : xaAirMkTerm(
          xaAirTermOp(tm),
          xaAirOptSubstOps(
            xaAirR2uRenOps(xaAirTermArgs(tm), vren, bsetN, "", "", sfx, null),
            mapPut(new Map(), v, [sym("imm-i"), k]),
            null
          ),
          xaAirTermSrc(tm),
          xaAirTermAttrs(tm)
        )
    );
    return xaAirR2eqClone(tail(bids), blocks, vren, bsetN, sfx, v, k, cons(xaAirMkBlk(-1n, bn, nps, nis, ntm, xaAirBlkAttrs(blk)), acc));
  }
}

export function xaAirR2eqNoTgtsP(ks: unknown, instTgts: unknown): unknown {
  if ((ks === null)) {
    return true;
  } else if (instTgts.has(head(ks))) {
    return null;
  } else {
    return xaAirR2eqNoTgtsP(tail(ks), instTgts);
  }
}

export function xaAirOptR2SplitDomEqFn(fn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  const at = xaAirFnAttrs(fn);
  if (((!al_truthy(xaAirOptLoopEnabledP(fn))) ||
    al_truthy(xaAirVHasAttrP(at, "opt-size")) ||
    al_truthy(xaAirVHasAttrP(at, "wproof-body")) ||
    (nb < 4n) ||
    (nb > 24n) ||
    al_truthy(xaAirOptHasHandlerP(blocks, 0n, nb)))) {
    return fn;
  } else {
    const bi = xaAirFnBlkidx(fn);
    const vt = xaAirFnValtbl(fn);
    const predCnt = xaAirOptLDpPredCounts(blocks, 0n, nb, bi, new Map());
    const defM = nth(0n, xaAirR1ScanBlks(blocks, 0n, nb, new Map(), new Map(), new Map(), new Map()));
    const instTgts = xaAirDbpInstTgtsBlks(blocks, 0n, nb, new Map());
    const hit = xaAirR2eqScan(blocks, 0n, nb, bi, predCnt, defM);
    if ((hit === null)) {
      return fn;
    } else {
      const fbid = nth(0n, hit);
      const jbid = nth(1n, hit);
      const v = nth(2n, hit);
      const k = nth(3n, hit);
      const rset = nth(4n, hit);
      const rbids = nth(5n, hit);
      const db = xaAirR2eqDset(rbids, blocks, new Map(), new Map());
      if (((!(al_equal(al_str(xaAirVValType(v, vt)), "i64"))) ||
        (!(al_truthy(xaAirR2eqNoTgtsP(mapKeys(tail(db)), instTgts)))) ||
        (!(al_truthy(xaAirR2uFactsCleanP(fn, blocks, mapPut(head(db), v, true))))))) {
        return fn;
      } else {
        const sfx = xaAirR2PickSfx("_eq", mapKeys(head(db)), mapKeys(tail(db)), vt, bi, 1n);
        const vren = xaAirR2uBuildVren(mapKeys(head(db)), sfx, new Map());
        const clones = xaAirR2eqClone(rbids, blocks, vren, tail(db), sfx, v, k, null);
        const fblk = al_vec_ref(blocks, fbid);
        const ftm = xaAirBlkTerm(fblk);
        const fbref = head(xaAirTermArgs(ftm));
        const nfblk = xaAirMkBlk(
          fbid,
          xaAirBlkName(fblk),
          xaAirBlkParams(fblk),
          xaAirBlkInsts(fblk),
          xaAirMkTerm(
            "jump",
            [[sym("blk-ref"), (al_str(xaAirVOpArg1(fbref)) + sfx), nth(2n, fbref)]],
            xaAirTermSrc(ftm),
            xaAirTermAttrs(ftm)
          ),
          xaAirBlkAttrs(fblk)
        );
        const blks1 = xaAirR2ApplyEdits(blocks, 0n, nb, mapPut(new Map(), fbid, nfblk), null);
        return xaAirOptLFnCore(xaAirOptRebuildFn(fn, xaAirOptLAppendBlks(blks1, 0n, nb, clones, null)));
      }
    }
  }
}

