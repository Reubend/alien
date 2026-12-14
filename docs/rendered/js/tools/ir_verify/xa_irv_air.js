// [Alien pure view (js) | 173 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const al_str = (x) => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x) => (x ? true : null); // Alien predicates return true or null (nil)
const al_or = (a, b) => (al_truthy(a) ? a : b()); // Alien `or`: first non-nil operand
const al_eq = (a, b) => (a === b ? true : null); // eq: identity (numbers by value; returns true or null)
function al_equal(a, b) { // equal: structural (NaN != NaN even in shared containers); returns true or null
  if (a === null || typeof a !== "object") return a === b ? true : null;
  if (b === null || typeof b !== "object") return null;
  if (Array.isArray(a) !== Array.isArray(b)) return null;
  if (a instanceof Map && b instanceof Map) return (a.size === b.size && [...a].every(([k, v]) => b.has(k) && al_equal(k, k) === true && al_equal(v, b.get(k)) === true)) ? true : null;
  if (a.constructor !== b.constructor) return null;
  const ka = Object.keys(a), kb = Object.keys(b);
  return (ka.length === kb.length && ka.every((k) => Object.prototype.hasOwnProperty.call(b, k) && al_equal(a[k], b[k]) === true)) ? true : null;
}
function al_bytes(s) { // UTF-8 bytes of a string; a lone surrogate U+DC80..U+DCFF stands for the raw byte 0x80..0xFF
  const out = [];
  for (const ch of s) {
    const c = ch.codePointAt(0);
    if (c >= 0xDC80 && c <= 0xDCFF) out.push(c - 0xDC00);
    else for (const b of new TextEncoder().encode(ch)) out.push(b);
  }
  return Uint8Array.from(out);
}
function al_idx(i) { // integer index (BigInt) -> JS Number for array/string access; a float index is an error as in Alien
  if (typeof i !== "bigint") throw new TypeError("index must be an integer");
  return Number(i);
}
function al_at(v, i) { // at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
  if (v === null) return null;
  const b = typeof v === "string" ? al_bytes(v) : v; // strings are byte strings (UTF-8)
  const k = i < 0 ? b.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= b.length) throw new Error("Index out of bounds");
  return (b instanceof Uint8Array || b instanceof Int32Array) ? BigInt(b[k]) : b[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
function al_len(v) { // len: nil -> 0n, strings are byte strings (UTF-8 byte count), vectors by element count (BigInt)
  if (v === null) return 0n;
  return BigInt(typeof v === "string" ? al_bytes(v).length : (v instanceof Map ? v.size : v.length));
}
function al_sub(s, i, j) { // sub: byte-string slice. APPROXIMATE: a cut inside a multi-byte character decodes to U+FFFD (JS strings cannot hold raw bytes)
  if (typeof s !== "string") return s.slice(al_idx(i), al_idx(j));
  return new TextDecoder().decode(al_bytes(s).slice(al_idx(i), al_idx(j)));
}
function al_map_get_or(m, k, d) { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
function al_map_fold(fn, init, m) { // unordered fold calling fn(acc, k, v) for each entry
  if (typeof fn !== "function") throw new TypeError("map-fold: expected function");
  if (!(m instanceof Map)) throw new TypeError("map-fold: expected map");
  let acc = init;
  for (const [k, v] of m.entries()) acc = fn(acc, k, v);
  return acc;
}
function al_list_head_or(xs, d) { // head of list or default
  if (xs === null || xs === undefined) return d;
  if (!Array.isArray(xs)) throw new TypeError("list-head-or: expected list");
  return xs.length === 0 ? d : xs[0];
}
const al_wrap = (x) => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Normalize symbol/string identifier to lowercase string (nil for non-ident) */
function xavAirId(x) {
  if (symbolp(x)) {
    return al_str(x);
  } else if (stringp(x)) {
    return stringDowncase(x);
  } else {
    return null;
  }
}

/** Recognized AIR block terminators */
/** @returns {boolean} */
function xavAirTermOpP(op) {
  return (
    stringp(op) &&
    (
      al_equal(op, "jump") ||
      (
        al_equal(op, "br") ||
        (
          al_equal(op, "switch") ||
          (
            al_equal(op, "ret") ||
            (
              al_equal(op, "tailcall") ||
              (
                al_equal(op, "tailcall.u") ||
                (
                  al_equal(op, "tailcall.clo") ||
                  (
                    al_equal(op, "tailcall.rt") ||
                    (al_equal(op, "h.catch-ret") || (al_equal(op, "trap") || al_equal(op, "unreachable")))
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

/** Tail clauses emitted at end of instructions / terminators by xa-air-print-mod */
/** @returns {boolean} */
function xavAirTailClauseP(x) {
  return (
    pairp(x)
      ? (() => {
        const h = xavAirId(head(x));
        return (
          al_bool((!(h === null))) &&
          (
            al_equal(h, "facts") ||
            (
              al_equal(h, "src") ||
              (
                al_equal(h, "ord") ||
                (
                  al_equal(h, "reuse") ||
                  (al_equal(h, "cap") || (al_equal(h, "eff") || (al_equal(h, "attr") || al_equal(h, "attrs"))))
                )
              )
            )
          )
        );
      })()
      : null
  );
}

/** Verify every element of a list of AIR clauses or subforms is either atomic or a proper list. */
/** @returns {boolean} */
function xavAirClausesProperP(cls) {
  if ((cls === null)) {
    return true;
  } else if ((!pairp(cls))) {
    return null;
  } else if ((pairp(head(cls)) && (xavListLen(head(cls)) < 0n))) {
    return null;
  } else {
    return xavAirClausesProperP(tail(cls));
  }
}

/** Strip trailing (facts ...) / (src ...) / (attr ...) clauses, returning (values ok-p core-args clauses err). */
/** @param {unknown} xs @param {readonly unknown[]} args @param {readonly unknown[]} cls */
function xavAirSplitClausesLoop(xs, args, cls) {
  if ((xs === null)) {
    return [true, reverse(args), reverse(cls), null];
  } else if ((!pairp(xs))) {
    return [null, null, null, "malformed AIR instruction (dotted tail)"];
  } else {
    const x = head(xs);
    if (al_truthy(xavAirTailClauseP(x))) {
      if (((xavListLen(x) < 1n) || (!al_truthy(xavAirClausesProperP(tail(x)))))) {
        return [null, null, null, "malformed AIR tail clause (dotted tail)"];
      } else {
        return xavAirSplitClausesLoop(tail(xs), args, cons(x, cls));
      }
    } else if ((pairp(x) &&
      (al_equal(xavAirId(head(x)), "blk") || al_equal(xavAirId(head(x)), "default")) &&
      (xavListLen(x) < 2n))) {
      return [null, null, null, "malformed AIR block/default operand (dotted tail)"];
    } else {
      return xavAirSplitClausesLoop(tail(xs), cons(x, args), cls);
    }
  }
}

/** Check whether clause list contains (attr key val) or bare key inside (attrs ...). */
/** @param {unknown} cls @param {string} key @returns {boolean} */
function xavAirClausesHasAttrP(cls, key) {
  if ((!pairp(cls))) {
    return null;
  } else {
    const c = head(cls);
    const h = (pairp(c) ? xavAirId(head(c)) : null);
    if ((al_equal(h, "attr") && pairp(tail(c)) && al_equal(xavAirId(nth(1n, c)), key))) {
      if (pairp(tail(tail(c)))) {
        return al_bool((!(nth(2n, c) === null)));
      } else {
        return true;
      }
    } else if ((al_equal(h, "attrs") && pairp(tail(c)))) {
      if (al_truthy(xavAirListHasIdP(tail(c), key))) {
        return true;
      } else {
        return xavAirClausesHasAttrP(tail(cls), key);
      }
    } else {
      return xavAirClausesHasAttrP(tail(cls), key);
    }
  }
}

/** Check whether an AIR attribute list contains `key` as a bare flag or as a truthy `(key val)` pair. */
/** @param {unknown} xs @param {string} key @returns {boolean} */
function xavAirListHasIdP(xs, key) {
  if ((!pairp(xs))) {
    return null;
  } else if (al_equal(xavAirId(head(xs)), key)) {
    return true;
  } else if ((pairp(head(xs)) && al_equal(xavAirId(head(head(xs))), key))) {
    if (pairp(tail(head(xs)))) {
      return al_bool((!(nth(1n, head(xs)) === null)));
    } else {
      return true;
    }
  } else {
    return xavAirListHasIdP(tail(xs), key);
  }
}

/** Extract effect names from function attrs list ((effects ...) ...). */
/** @param {unknown} attrs @returns {boolean} */
function xavAirFnHasAllocEffP(attrs) {
  if ((!pairp(attrs))) {
    return null;
  } else {
    const a = head(attrs);
    const h = (pairp(a) ? xavAirId(head(a)) : null);
    if (al_equal(h, "effects")) {
      return al_or(
        xavAirListHasIdP(tail(a), "alloc"),
        () => al_or(xavAirListHasIdP(tail(a), "move"), () => xavAirListHasIdP(tail(a), "hp"))
      );
    } else {
      return xavAirFnHasAllocEffP(tail(attrs));
    }
  }
}

/** Parse type forms, preserving lane type and count for vector operations with mixed shapes. */
/** @returns {string} */
function xavAirTypeStr(ty) {
  if ((symbolp(ty) || stringp(ty))) {
    const s = (symbolp(ty) ? al_str(ty) : stringDowncase(ty));
    if (al_truthy(xavAirVecTyP(s))) {
      return "unknown";
    } else {
      return s;
    }
  } else if ((pairp(ty) &&
    (xavListLen(ty) === 3n) &&
    (al_equal(xavAirId(head(ty)), "v") || al_equal(xavAirId(head(ty)), "vec")) &&
    al_truthy(xavAirTyInP(xavAirId(nth(1n, ty)), "scalar")) &&
    al_truthy(fixnump(nth(2n, ty))) &&
    (nth(2n, ty) > 0n))) {
    return ("vec:" + xavAirId(nth(1n, ty)) + ":" + al_str(nth(2n, ty)));
  } else {
    return "unknown";
  }
}

/** Parse parameter list ((name ty ...) ...) -> (values ok-p ((name . ty-str) ...) err) */
/** @param {unknown} ps @param {XaiStrPairList} acc */
function xavAirParseParamsLoop(ps, acc) {
  if ((ps === null)) {
    return [true, reverse(acc), null];
  } else if ((!pairp(ps))) {
    return [null, null, "malformed AIR parameter list (dotted tail)"];
  } else {
    const p = head(ps);
    if ((symbolp(p) && (!(p === null)) && (!(al_eq(p, true))))) {
      return xavAirParseParamsLoop(tail(ps), cons(cons(al_str(p), "val"), acc));
    } else if ((pairp(p) && (xavListLen(p) >= 2n))) {
      const nm = xavAirId(nth(0n, p));
      if (((nm === null) || al_equal(nm, "t"))) {
        return [null, null, "invalid AIR parameter name"];
      } else {
        return xavAirParseParamsLoop(tail(ps), cons(cons(nm, xavAirTypeStr(nth(1n, p))), acc));
      }
    } else {
      return [null, null, "malformed AIR parameter"];
    }
  }
}

/** Parse instruction destination spec: either (v ty ...) or ((v1 t1 ...) (v2 t2 ...) ...) */
function xavAirParseDsts(dspec) {
  if ((!pairp(dspec))) {
    return [null, null, "malformed '=' destination"];
  } else if (pairp(head(dspec))) {
    return xavAirParseParamsLoop(dspec, null);
  } else {
    if ((xavListLen(dspec) < 2n)) {
      return [null, null, "malformed single '=' destination"];
    } else {
      const nm = xavAirId(nth(0n, dspec));
      if (((nm === null) || al_equal(nm, "t"))) {
        return [null, null, "invalid '=' destination name"];
      } else {
        return [true, [cons(nm, xavAirTypeStr(nth(1n, dspec)))], null];
      }
    }
  }
}

/** Validate the 2 leading metadata operands `(sym C_NAME) (i nfixed)` for `call.ext` and `call.ext.raw`. */
function xavAirCheckCallExtArgs(op, args) {
  if ((!(al_equal(op, "call.ext") || al_equal(op, "call.ext.raw")))) {
    return null;
  } else if ((xavListLen(args) < 2n)) {
    return (op + " requires at least 2 metadata operands: (sym C_NAME) (i nfixed)");
  } else {
    const a0 = nth(0n, args);
    const a1 = nth(1n, args);
    if ((!(pairp(a0) &&
      al_equal(xavAirId(head(a0)), "sym") &&
      pairp(tail(a0)) &&
      (tail(tail(a0)) === null) &&
      (symbolp(nth(1n, a0)) || stringp(nth(1n, a0)))))) {
      return (op + " operand 0 must be (sym C_NAME)");
    } else if ((!(pairp(a1) &&
      al_equal(xavAirId(head(a1)), "i") &&
      pairp(tail(a1)) &&
      (tail(tail(a1)) === null) &&
      numberp(nth(1n, a1)) &&
      (nth(1n, a1) >= 0n)))) {
      return (op + " operand 1 must be non-negative (i nfixed)");
    } else {
      return null;
    }
  }
}

/** Parse a single AIR instruction form -> (values ok-p (list dsts op args clauses) err) */
function xavAirParseInst(form) {
  if (((!pairp(form)) || (xavListLen(form) < 1n))) {
    return [null, null, "AIR instruction is not a proper list"];
  } else {
    const hd = xavAirId(head(form));
    if (al_equal(hd, "=")) {
      if ((xavListLen(form) < 3n)) {
        return [null, null, "malformed '=' instruction"];
      } else {
        const [okD, dsts, errD] = xavAirParseDsts(nth(1n, form));
        if ((okD === null)) {
          return [null, null, errD];
        } else {
          const rhs = nth(2n, form);
          const tcls = tail(tail(tail(form)));
          if (((!pairp(rhs)) || (xavListLen(rhs) < 1n))) {
            return [null, null, "malformed '=' RHS"];
          } else if ((!al_truthy(xavAirClausesProperP(tcls)))) {
            return [null, null, "malformed '=' trailing clause (dotted tail)"];
          } else {
            const op = xavAirId(head(rhs));
            if ((op === null)) {
              return [null, null, "missing op in '=' RHS"];
            } else {
              const [okS, args, cls0, errS] = xavAirSplitClausesLoop(tail(rhs), null, null);
              if ((okS === null)) {
                return [null, null, errS];
              } else {
                const ceErr = xavAirCheckCallExtArgs(op, args);
                if ((!(ceErr === null))) {
                  return [null, null, ceErr];
                } else {
                  return [true, [dsts, op, args, xavAppendFast(cls0, tcls)], null];
                }
              }
            }
          }
        }
      }
    } else if ((hd === null)) {
      return [null, null, "missing op in AIR instruction"];
    } else {
      const [okS, args, cls, errS] = xavAirSplitClausesLoop(tail(form), null, null);
      if ((okS === null)) {
        return [null, null, errS];
      } else {
        const ceErr = xavAirCheckCallExtArgs(hd, args);
        if ((!(ceErr === null))) {
          return [null, null, ceErr];
        } else {
          return [true, [null, hd, args, cls], null];
        }
      }
    }
  }
}

/** Parse block-ref in br/switch: bare sym or (bname arg...) -> (values ok-p (cons bname args) err) */
function xavAirParseBlkRef(x) {
  if ((symbolp(x) && (!(x === null)) && (!(al_eq(x, true))))) {
    return [true, cons(al_str(x), null), null];
  } else if ((pairp(x) && (xavListLen(x) >= 1n) && (!(xavAirId(head(x)) === null)))) {
    return [true, cons(xavAirId(head(x)), tail(x)), null];
  } else {
    return [null, null, "malformed block reference"];
  }
}

/** Extract all SSA variable names (strings) referenced by a single AIR operand */
/** @param {XaiStrList} acc @returns {XaiStrList} */
function xavAirOpndVars(x, acc) {
  if (((x === null) || al_eq(x, true) || numberp(x) || stringp(x))) {
    return acc;
  } else if (symbolp(x)) {
    return cons(al_str(x), acc);
  } else if (pairp(x)) {
    const h = xavAirId(head(x));
    if ((al_equal(h, "i") ||
      al_equal(h, "f") ||
      al_equal(h, "sym") ||
      al_equal(h, "str") ||
      al_equal(h, "data") ||
      al_equal(h, "type") ||
      al_equal(h, "kind") ||
      al_equal(h, "fact") ||
      al_equal(h, "facts") ||
      al_equal(h, "src") ||
      al_equal(h, "ord") ||
      al_equal(h, "reuse") ||
      al_equal(h, "cap") ||
      al_equal(h, "eff") ||
      al_equal(h, "attr") ||
      al_equal(h, "attrs"))) {
      return acc;
    } else if (al_equal(h, "blk")) {
      if ((pairp(tail(x)) && pairp(tail(tail(x))))) {
        return xavAirOpndsVarsLoop(tail(tail(x)), acc);
      } else {
        return acc;
      }
    } else if (al_equal(h, "default")) {
      if ((pairp(tail(x)) && pairp(nth(1n, x)))) {
        return xavAirOpndsVarsLoop(tail(nth(1n, x)), acc);
      } else {
        return acc;
      }
    } else {
      return acc;
    }
  } else {
    return acc;
  }
}

/** Collect all SSA value-variable names referenced across a list of AIR instruction operands into `acc`. */
/** @param {unknown} xs @param {XaiStrList} acc @returns {XaiStrList} */
function xavAirOpndsVarsLoop(xs, acc) {
  if ((!pairp(xs))) {
    return acc;
  } else {
    return xavAirOpndsVarsLoop(tail(xs), xavAirOpndVars(head(xs), acc));
  }
}

/** Extract all (blk bname arg...) handler/branch block refs embedded in instruction args */
/** @param {unknown} args @param {readonly [string, readonly unknown[]][]} acc @returns {readonly [string, readonly unknown[]][]} */
function xavAirCollectBlkOpndsLoop(args, acc) {
  if ((!pairp(args))) {
    return reverse(acc);
  } else {
    const x = head(args);
    if ((pairp(x) && al_equal(xavAirId(head(x)), "blk") && (xavListLen(x) >= 2n))) {
      const bn = xavAirId(nth(1n, x));
      return xavAirCollectBlkOpndsLoop(tail(args), ((bn === null) ? acc : cons(cons(bn, tail(tail(x))), acc)));
    } else {
      return xavAirCollectBlkOpndsLoop(tail(args), acc);
    }
  }
}

/** Extract switch arm targets: ((k1 tgt1) ...) -> (values ok-p ((bname . args) ...) err) */
/** @param {unknown} arms */
function xavAirParseSwArms(arms, acc) {
  if ((arms === null)) {
    return [true, reverse(acc), null];
  } else if ((!pairp(arms))) {
    return [null, null, "malformed switch arms list (dotted tail)"];
  } else {
    const a = head(arms);
    if ((!(pairp(a) && (xavListLen(a) === 2n)))) {
      return [null, null, "malformed switch arm"];
    } else {
      const [okR, bref, errR] = xavAirParseBlkRef(nth(1n, a));
      if ((okR === null)) {
        return [null, null, errR];
      } else {
        return xavAirParseSwArms(tail(arms), cons(bref, acc));
      }
    }
  }
}

/**
 * Extract terminator CFG targets and value operands:
 * Returns (values ok-p targets-list val-vars err)
 * where targets-list is list of (cons bname arg-list)
 */
function xavAirTermInfo(term) {
  const op = nth(1n, term);
  const args = nth(2n, term);
  if (al_equal(op, "jump")) {
    if ((args === null)) {
      return [null, null, null, "jump missing target block"];
    } else {
      const bn = xavAirId(head(args));
      const bargs = tail(args);
      if ((bn === null)) {
        return [null, null, null, "jump target must be block name"];
      } else {
        return [true, [cons(bn, bargs)], xavAirOpndsVarsLoop(bargs, null), null];
      }
    }
  } else if (al_equal(op, "br")) {
    if ((!(xavListLen(args) === 3n))) {
      return [null, null, null, "br requires (br cond then-tgt else-tgt)"];
    } else {
      const [ok1, r1, e1] = xavAirParseBlkRef(nth(1n, args));
      if ((ok1 === null)) {
        return [null, null, null, ("br then target: " + e1)];
      } else {
        const [ok2, r2, e2] = xavAirParseBlkRef(nth(2n, args));
        if ((ok2 === null)) {
          return [null, null, null, ("br else target: " + e2)];
        } else {
          const v0 = xavAirOpndVars(nth(0n, args), null);
          const v1 = xavAirOpndsVarsLoop(tail(r1), v0);
          const v2 = xavAirOpndsVarsLoop(tail(r2), v1);
          return [true, [r1, r2], v2, null];
        }
      }
    }
  } else if (al_equal(op, "switch")) {
    if ((xavListLen(args) < 3n)) {
      return [null, null, null, "switch requires val, arms, and default"];
    } else {
      const valOp = nth(0n, args);
      const armsForm = nth(1n, args);
      const defForm = nth(2n, args);
      if ((!(pairp(defForm) && al_equal(xavAirId(head(defForm)), "default") && pairp(tail(defForm))))) {
        return [null, null, null, "switch missing (default <blk>)"];
      } else {
        const [okA, arefs, errA] = ((armsForm === null) ? [true, null, null] : xavAirParseSwArms(armsForm, null));
        if ((okA === null)) {
          return [null, null, null, errA];
        } else {
          const [okD, dref, errD] = xavAirParseBlkRef(nth(1n, defForm));
          if ((okD === null)) {
            return [null, null, null, ("switch default target: " + errD)];
          } else {
            const tgts = cons(dref, arefs);
            const v0 = xavAirOpndVars(valOp, null);
            const vs = xavAirCollectTgtsVars(tgts, v0);
            return [true, tgts, vs, null];
          }
        }
      }
    }
  } else if ((al_equal(op, "ret") ||
    al_equal(op, "tailcall") ||
    al_equal(op, "tailcall.u") ||
    al_equal(op, "tailcall.clo") ||
    al_equal(op, "tailcall.rt") ||
    al_equal(op, "h.catch-ret") ||
    al_equal(op, "trap") ||
    al_equal(op, "unreachable"))) {
    return [true, null, xavAirOpndsVarsLoop(args, null), null];
  } else {
    return [null, null, null, ("invalid terminator op: " + op)];
  }
}

/** Collect all SSA argument variables passed along a terminator's list of `(target-block . args)` jump edges. */
/** @param {readonly [string, readonly unknown[]][]} tgts @param {XaiStrList} acc @returns {XaiStrList} */
function xavAirCollectTgtsVars(tgts, acc) {
  if ((tgts === null)) {
    return acc;
  } else {
    return xavAirCollectTgtsVars(tail(tgts), xavAirOpndsVarsLoop(tail(head(tgts)), acc));
  }
}

/**
 * Parse all blocks of a function:
 * Returns (values ok-p blks-list bname->id bname->arity err)
 * Each parsed block is: (list bid bname bparams insts-list term)
 */
/** @param {unknown} forms @param {readonly unknown[]} instsAcc @param {string} fnName @param {string} bname */
function xavAirParseBlkBody(forms, instsAcc, fnName, bname) {
  if ((forms === null)) {
    return [null, null, null, (fnName + "/" + bname + ": empty block missing terminator")];
  } else if ((!pairp(forms))) {
    return [null, null, null, (fnName + "/" + bname + ": malformed block body (dotted tail)")];
  } else {
    const f = head(forms);
    const rem = tail(forms);
    const [okI, pi, errI] = xavAirParseInst(f);
    if ((okI === null)) {
      return [null, null, null, (fnName + "/" + bname + ": " + errI)];
    } else {
      const op = nth(1n, pi);
      const hasDsts = al_bool((!(nth(0n, pi) === null)));
      if ((rem === null)) {
        if ((al_truthy(hasDsts) || (!al_truthy(xavAirTermOpP(op))))) {
          return [null, null, null, (fnName + "/" + bname + ": block does not end in a valid terminator (got " + op + ")")];
        } else {
          return [true, reverse(instsAcc), pi, null];
        }
      } else if ((!pairp(rem))) {
        return [null, null, null, (fnName + "/" + bname + ": malformed block body (dotted tail)")];
      } else if (((!al_truthy(hasDsts)) && al_truthy(xavAirTermOpP(op)))) {
        return [null, null, null, (fnName + "/" + bname + ": terminator '" + op + "' in middle of block")];
      } else {
        return xavAirParseBlkBody(rem, cons(pi, instsAcc), fnName, bname);
      }
    }
  }
}

/** Return true when a block's `(attrs ...)` clause list contains the `handler` attribute. */
/** @param {readonly unknown[]} xs @returns {boolean} */
function xavAirBattrsHasHandlerP(xs) {
  if ((xs === null)) {
    return null;
  } else if (al_truthy((() => {
    const a = head(xs);
    return (al_equal(xavAirId(a), "handler") || (pairp(a) && al_equal(xavAirId(head(a)), "handler")));
  })())) {
    return true;
  } else {
    return xavAirBattrsHasHandlerP(tail(xs));
  }
}

/** Return true when every parsed block parameter `(name . ty-str)` has type `"val"`. */
/** @param {XaiStrPairList} ps @returns {boolean} */
function xavAirAllValParamsP(ps) {
  if ((ps === null)) {
    return true;
  } else if (al_equal(tail(head(ps)), "val")) {
    return xavAirAllValParamsP(tail(ps));
  } else {
    return null;
  }
}

/**
 * Parse an AIR function's `(block <name> (<params>...) ...)` list, rejecting duplicate names or empty functions
 * while populating block ID, arity, and `(is-handler . all-val-p)` metadata maps.
 */
/** @param {unknown} forms @param {bigint} bid @param {readonly unknown[]} blks @param {XaiStrIntMap} b2i @param {XaiStrIntMap} b2a @param {XaiBlkMetaMap} b2h @param {string} fnName */
function xavAirParseBlocksLoop(forms, bid, blks, b2i, b2a, b2h, fnName) {
  if ((forms === null)) {
    if ((bid === 0n)) {
      return [null, null, null, null, null, (fnName + ": function has zero blocks")];
    } else {
      return [true, reverse(blks), b2i, b2a, b2h, null];
    }
  } else if ((!pairp(forms))) {
    return [null, null, null, null, null, (fnName + ": malformed block list (dotted tail)")];
  } else {
    const f = head(forms);
    if ((!(pairp(f) && al_equal(xavAirId(head(f)), "block") && pairp(tail(f)) && pairp(tail(tail(f)))))) {
      return [null, null, null, null, null, (fnName + ": expected (block <name> (<params>...) ...)")];
    } else {
      const bname = xavAirId(nth(1n, f));
      const pform = nth(2n, f);
      const body0 = tail(tail(tail(f)));
      if ((bname === null)) {
        return [null, null, null, null, null, (fnName + ": invalid block name")];
      } else if (b2i.has(bname)) {
        return [null, null, null, null, null, (fnName + ": duplicate block name " + bname)];
      } else {
        const [okP, bparams, errP] = ((pform === null) ? [true, null, null] : xavAirParseParamsLoop(pform, null));
        if ((okP === null)) {
          return [null, null, null, null, null, (fnName + "/" + bname + ": " + errP)];
        } else {
          const hasBattrs = (pairp(body0) && (pairp(head(body0)) && al_equal(xavAirId(head(head(body0))), "attrs")));
          if ((al_truthy(hasBattrs) &&
            ((xavListLen(head(body0)) < 1n) || (!al_truthy(xavAirClausesProperP(tail(head(body0)))))))) {
            return [null, null, null, null, null, (fnName + "/" + bname + ": malformed block (attrs ...)")];
          } else {
            const isHnd = (al_truthy(hasBattrs) ? xavAirBattrsHasHandlerP(tail(head(body0))) : null);
            const allVal = xavAirAllValParamsP(bparams);
            const body = (al_truthy(hasBattrs) ? tail(body0) : body0);
            const [okB, insts, term, errB] = xavAirParseBlkBody(body, null, fnName, bname);
            if ((okB === null)) {
              return [null, null, null, null, null, errB];
            } else {
              return xavAirParseBlocksLoop(tail(forms), al_wrap((bid + 1n)), cons([bid, bname, bparams, insts, term], blks), mapPut(b2i, bname, bid), mapPut(b2a, bname, xavListLen(bparams)), mapPut(b2h, bname, cons(isHnd, allVal)), fnName);
            }
          }
        }
      }
    }
  }
}

/**
 * Check all block targets in a block (terminator or embedded `(blk ...)` ops) & build succs/preds.
 * When `allow-omit-p` is true (`h.catch.enter` handler targets), the target must carry `(attrs handler)`
 * and an empty argument list is accepted only when every target block parameter has type `val`.
 */
/** @param {readonly [string, readonly unknown[]][]} tgts @param {XaiStrIntMap} b2i @param {XaiStrIntMap} b2a @param {XaiBlkMetaMap} b2h @param {string} fnName @param {string} bname @param {boolean} allowOmitP @param {XaiIntList} succsAcc */
function xavAirCheckTgtList(tgts, b2i, b2a, b2h, fnName, bname, allowOmitP, succsAcc) {
  if ((tgts === null)) {
    return [true, reverse(succsAcc), null];
  } else {
    const t1 = head(tgts);
    const tn = head(t1);
    const targs = tail(t1);
    if ((!b2i.has(tn))) {
      return [null, null, (fnName + "/" + bname + ": branch/jump to non-existent block '" + tn + "'")];
    } else {
      const hm = al_map_get_or(b2h, tn, cons(null, null));
      if ((al_truthy(allowOmitP) && (!al_truthy(head(hm))))) {
        return [null, null, (fnName + "/" + bname + ": h.catch.enter target '" + tn + "' must carry (attrs handler)")];
      } else if (((!(al_truthy(allowOmitP) && (targs === null) && al_truthy(tail(hm)))) &&
        (!(xavListLen(targs) === (b2a.get(tn) ?? null))))) {
        return [null, null, (fnName + "/" + bname + ": block arg arity mismatch to '" + tn + "' (got " + al_str(xavListLen(targs)) + ", want " + al_str((b2a.get(tn) ?? null)) + ")")];
      } else {
        return xavAirCheckTgtList(tail(tgts), b2i, b2a, b2h, fnName, bname, allowOmitP, cons((b2i.get(tn) ?? null), succsAcc));
      }
    }
  }
}

/** Extract all block-reference operands (e.g. exception/catch handler targets) embedded inside a block's non-terminator instructions. */
/** @param {readonly unknown[]} insts @param {readonly [string, readonly unknown[]][]} acc @returns {readonly [string, readonly unknown[]][]} */
function xavAirCollectInstBlkRefs(insts, acc) {
  if ((insts === null)) {
    return acc;
  } else {
    return xavAirCollectInstBlkRefs(tail(insts), xavAppendFast(xavAirCollectBlkOpndsLoop(nth(2n, head(insts)), null), acc));
  }
}

/** Partition embedded `(blk ...)` operands in non-terminator instructions into `(catch-targets . other-targets)`. */
/** @param {readonly unknown[]} insts @param {readonly [string, readonly unknown[]][]} hacc @param {readonly [string, readonly unknown[]][]} oacc @returns {[readonly [string, readonly unknown[]][], readonly [string, readonly unknown[]][]]} */
function xavAirPartitionInstBlkRefs(insts, hacc, oacc) {
  if ((insts === null)) {
    return cons(hacc, oacc);
  } else {
    const ins = head(insts);
    const op = nth(1n, ins);
    const refs = xavAirCollectBlkOpndsLoop(nth(2n, ins), null);
    if (al_equal(op, "h.catch.enter")) {
      return xavAirPartitionInstBlkRefs(tail(insts), xavAppendFast(refs, hacc), oacc);
    } else {
      return xavAirPartitionInstBlkRefs(tail(insts), hacc, xavAppendFast(refs, oacc));
    }
  }
}

/** Validate every block's terminator and instruction block-references against `b2i`/`b2a`/`b2h` and build the CFG successor and predecessor maps. */
/** @param {readonly unknown[]} blks @param {XaiStrIntMap} b2i @param {XaiStrIntMap} b2a @param {XaiBlkMetaMap} b2h @param {string} fnName @param {XaiIntListMap} succsM @param {XaiIntListMap} predsM */
function xavAirBuildCfgLoop(blks, b2i, b2a, b2h, fnName, succsM, predsM) {
  if ((blks === null)) {
    return [true, succsM, predsM, null];
  } else {
    const blk = head(blks);
    const bid = nth(0n, blk);
    const bname = nth(1n, blk);
    const insts = nth(3n, blk);
    const term = nth(4n, blk);
    const [okT, ttgts, _tv, errT] = xavAirTermInfo(term);
    if ((okT === null)) {
      return [null, succsM, predsM, (fnName + "/" + bname + ": " + errT)];
    } else {
      const irefs = xavAirPartitionInstBlkRefs(insts, null, null);
      const htgts = head(irefs);
      const otgts = tail(irefs);
      const [okS, sids1, errS] = xavAirCheckTgtList(xavAppendFast(ttgts, otgts), b2i, b2a, b2h, fnName, bname, null, null);
      if ((okS === null)) {
        return [null, succsM, predsM, errS];
      } else {
        const [okH, sids2, errH] = xavAirCheckTgtList(htgts, b2i, b2a, b2h, fnName, bname, true, null);
        if ((okH === null)) {
          return [null, succsM, predsM, errH];
        } else {
          const sids = xavAppendFast(sids1, sids2);
          const pm2 = xavAirAddPreds(sids, bid, predsM);
          return xavAirBuildCfgLoop(tail(blks), b2i, b2a, b2h, fnName, mapPut(succsM, bid, sids), pm2);
        }
      }
    }
  }
}

/** Record `from-b` as a CFG predecessor for each successor block ID in `sids`. */
/** @param {XaiIntList} sids @param {bigint} fromB @param {XaiIntListMap} predsM @returns {XaiIntListMap} */
function xavAirAddPreds(sids, fromB, predsM) {
  if ((sids === null)) {
    return predsM;
  } else {
    const sb = head(sids);
    const cur = al_map_get_or(predsM, sb, null);
    return xavAirAddPreds(tail(sids), fromB, mapPut(predsM, sb, cons(fromB, cur)));
  }
}

/**
 * `small` minus the keys absent from the other dominator set `big`, reusing unchanged trie nodes: an unordered
 * zero-allocation traversal (map-fold), since a set intersection does not depend on the visiting order.
 */
// local
/** @param {XaiIntSet} small @param {XaiIntSet} big @returns {XaiIntSet} */
function xavAirInterSet(small, big) {
  return al_map_fold(((acc, k, _v) => {
    if (big.has(k)) {
      return acc;
    } else {
      return mapDel(acc, k);
    }
  }), small, small);
}

/** Intersect the smaller dominator set with the larger one without rebuilding it. */
/** @param {XaiIntSet} a @param {XaiIntSet} b @returns {XaiIntSet} */
function xavAirMapInter(a, b) {
  if (al_eq(a, b)) {
    return a;
  } else if ((al_len(a) <= al_len(b))) {
    return xavAirInterSet(a, b);
  } else {
    return xavAirInterSet(b, a);
  }
}

/** Initialize dominator sets for iterative dataflow: `{0}` for the entry block and the full reachable block set for all other blocks. */
/** @param {XaiIntList} rblks @param {XaiIntSet} allReach @param {XaiDomMap} domM @returns {XaiDomMap} */
function xavAirInitDomLoop(rblks, allReach, domM) {
  if ((rblks === null)) {
    return domM;
  } else {
    const b = head(rblks);
    return xavAirInitDomLoop(tail(rblks), allReach, mapPut(domM, b, ((b === 0n) ? mapPut(new Map(), 0n, true) : allReach)));
  }
}

/** Intersect the current dominator sets of all reachable predecessors of a block during dominator analysis. */
/** @param {XaiIntList} preds @param {XaiIntSet} reach @param {XaiDomMap} domM */
function xavAirInterPreds(preds, reach, domM, acc) {
  if ((preds === null)) {
    return acc;
  } else {
    const p = head(preds);
    if ((!reach.has(p))) {
      return xavAirInterPreds(tail(preds), reach, domM, acc);
    } else {
      const dp = (domM.get(p) ?? null);
      return xavAirInterPreds(tail(preds), reach, domM, ((acc === null) ? dp : xavAirMapInter(acc, dp)));
    }
  }
}

/** Run one iterative dominator update pass over reachable blocks in RPO order and report whether any block's dominator set shrank. */
/** @param {XaiIntList} rblks @param {XaiIntSet} reach @param {XaiIntListMap} predsM @param {XaiDomMap} domM @param {boolean} changed */
function xavAirDomPass(rblks, reach, predsM, domM, changed) {
  if ((rblks === null)) {
    return [domM, changed];
  } else {
    const b = head(rblks);
    if ((b === 0n)) {
      return xavAirDomPass(tail(rblks), reach, predsM, domM, changed);
    } else {
      const inter = xavAirInterPreds(al_map_get_or(predsM, b, null), reach, domM, null);
      const nd = mapPut(((inter === null) ? new Map() : inter), b, true);
      const od = (domM.get(b) ?? null);
      if (al_truthy(xavSetEqP(od, nd))) {
        return xavAirDomPass(tail(rblks), reach, predsM, domM, changed);
      } else {
        return xavAirDomPass(tail(rblks), reach, predsM, mapPut(domM, b, nd), true);
      }
    }
  }
}

/**
 * Iterative DFS to compute Reverse Postorder (RPO) over reachable blocks from entry 0.
 * Stack frame: (cons bid succs-rem). Returns (values rpo-list reach-map).
 */
/** @param {readonly XaiRpoFrame[]} stk @param {XaiIntListMap} succsM @param {XaiIntSet} vis @param {XaiIntList} po */
function xavAirRpoLoop(stk, succsM, vis, po) {
  if ((stk === null)) {
    return [po, vis];
  } else {
    const top = head(stk);
    const b = head(top);
    const srem = tail(top);
    if ((srem === null)) {
      return xavAirRpoLoop(tail(stk), succsM, vis, cons(b, po));
    } else {
      const s = head(srem);
      const stk1 = cons(cons(b, tail(srem)), tail(stk));
      if (vis.has(s)) {
        return xavAirRpoLoop(stk1, succsM, vis, po);
      } else {
        return xavAirRpoLoop(cons(cons(s, al_map_get_or(succsM, s, null)), stk1), succsM, mapPut(vis, s, true), po);
      }
    }
  }
}

/** Iterate `xav-air-dom-pass` until the AIR CFG dominator sets converge or fail closed if the iteration bound is exhausted. */
/** @param {XaiIntList} rpo @param {XaiIntSet} reach @param {XaiIntListMap} predsM @param {XaiDomMap} domM @param {bigint} iters @param {string} fnName */
function xavAirDomFixpt(rpo, reach, predsM, domM, iters, fnName) {
  if ((iters <= 0n)) {
    return [null, domM, (fnName + ": AIR dominator fixed-point did not converge")];
  } else {
    const [dm2, ch] = xavAirDomPass(rpo, reach, predsM, domM, null);
    if ((ch === null)) {
      return [true, dm2, null];
    } else {
      return xavAirDomFixpt(rpo, reach, predsM, dm2, al_wrap((iters - 1n)), fnName);
    }
  }
}

/**
 * Collect SSA defs across the function & reject duplicate defs.
 * Entry block params may mirror function params (exact same names).
 * Returns (values ok-p def-blk def-pos val-ty err)
 */
/** @param {XaiStrPairList} defs @param {bigint} bid @param {bigint} pos @param {XaiStrIntMap} defBlk @param {XaiStrIntMap} defPos @param {XaiStrStrMap} valTy @param {string} fnName @param {XaiStrSet} allowDupM */
function xavAirRegDefsLoop(defs, bid, pos, defBlk, defPos, valTy, fnName, allowDupM) {
  if ((defs === null)) {
    return [true, defBlk, defPos, valTy, null];
  } else {
    const d = head(defs);
    const nm = head(d);
    const ty = tail(d);
    if ((defBlk.has(nm) && (!allowDupM.has(nm)))) {
      return [null, defBlk, defPos, valTy, (fnName + ": duplicate SSA definition of '" + nm + "'")];
    } else {
      return xavAirRegDefsLoop(tail(defs), bid, pos, mapPut(defBlk, nm, bid), mapPut(defPos, nm, pos), mapPut(valTy, nm, ty), fnName, allowDupM);
    }
  }
}

/** Register every instruction destination in a block into the SSA definition block/position/type maps, rejecting duplicate SSA definitions. */
/** @param {readonly unknown[]} insts @param {bigint} bid @param {bigint} idx @param {XaiStrIntMap} defBlk @param {XaiStrIntMap} defPos @param {XaiStrStrMap} valTy @param {string} fnName */
function xavAirRegInstsDefs(insts, bid, idx, defBlk, defPos, valTy, fnName) {
  if ((insts === null)) {
    return [true, defBlk, defPos, valTy, null];
  } else {
    const dsts = nth(0n, head(insts));
    const [ok, db, dp, vt, err] = xavAirRegDefsLoop(dsts, bid, idx, defBlk, defPos, valTy, fnName, new Map());
    if ((ok === null)) {
      return [null, db, dp, vt, err];
    } else {
      return xavAirRegInstsDefs(tail(insts), bid, al_wrap((idx + 1n)), db, dp, vt, fnName);
    }
  }
}

/** Register all block-parameter and instruction SSA definitions across a function (allowing entry block params to match function params). */
/** @param {readonly unknown[]} blks @param {XaiStrSet} fnParamsM @param {XaiStrIntMap} defBlk @param {XaiStrIntMap} defPos @param {XaiStrStrMap} valTy @param {string} fnName */
function xavAirCollectAllDefs(blks, fnParamsM, defBlk, defPos, valTy, fnName) {
  if ((blks === null)) {
    return [true, defBlk, defPos, valTy, null];
  } else {
    const blk = head(blks);
    const bid = nth(0n, blk);
    const bparams = nth(2n, blk);
    const insts = nth(3n, blk);
    const allowM = ((bid === 0n) ? fnParamsM : new Map());
    const [ok1, db1, dp1, vt1, e1] = xavAirRegDefsLoop(bparams, bid, -1n, defBlk, defPos, valTy, fnName, allowM);
    if ((ok1 === null)) {
      return [null, db1, dp1, vt1, e1];
    } else {
      const [ok2, db2, dp2, vt2, e2] = xavAirRegInstsDefs(insts, bid, 0n, db1, dp1, vt1, fnName);
      if ((ok2 === null)) {
        return [null, db2, dp2, vt2, e2];
      } else {
        return xavAirCollectAllDefs(tail(blks), fnParamsM, db2, dp2, vt2, fnName);
      }
    }
  }
}

/** Check strict dominance of every SSA variable use in reachable blocks */
/** @param {XaiStrList} vars @param {bigint} bid @param {bigint} pos @param {XaiIntSet} domB @param {XaiStrIntMap} defBlk @param {XaiStrIntMap} defPos @param {string} fnName @param {string} bname */
function xavAirCheckUsesList(vars, bid, pos, domB, defBlk, defPos, fnName, bname) {
  if ((vars === null)) {
    return null;
  } else {
    const v = head(vars);
    if ((!defBlk.has(v))) {
      return (fnName + "/" + bname + ": use of undefined SSA value '" + v + "'");
    } else {
      const db = (defBlk.get(v) ?? null);
      const dp = (defPos.get(v) ?? null);
      if (((db === bid) && (dp < pos))) {
        return xavAirCheckUsesList(tail(vars), bid, pos, domB, defBlk, defPos, fnName, bname);
      } else if (((!(db === bid)) && domB.has(db))) {
        return xavAirCheckUsesList(tail(vars), bid, pos, domB, defBlk, defPos, fnName, bname);
      } else {
        return (fnName + "/" + bname + ": non-dominating SSA use of '" + v + "' (defined in blk#" + al_str(db) + ")");
      }
    }
  }
}

/** Verify that every SSA variable used by each instruction in a block is strictly dominated by its definition. */
/** @param {readonly unknown[]} insts @param {bigint} bid @param {bigint} idx @param {XaiIntSet} domB @param {XaiStrIntMap} defBlk @param {XaiStrIntMap} defPos @param {string} fnName @param {string} bname */
function xavAirCheckBlkDomInsts(insts, bid, idx, domB, defBlk, defPos, fnName, bname) {
  if ((insts === null)) {
    return null;
  } else {
    const ins = head(insts);
    const uvs = (al_equal(nth(1n, ins), "l.fence") ? null : xavAirOpndsVarsLoop(nth(2n, ins), null));
    const e1 = xavAirCheckUsesList(uvs, bid, idx, domB, defBlk, defPos, fnName, bname);
    if ((!(e1 === null))) {
      return e1;
    } else {
      return xavAirCheckBlkDomInsts(tail(insts), bid, al_wrap((idx + 1n)), domB, defBlk, defPos, fnName, bname);
    }
  }
}

/** Verify strict SSA dominance for all instruction and terminator uses across every reachable block in an AIR function. */
/** @param {readonly unknown[]} blks @param {XaiIntSet} reach @param {XaiDomMap} domM @param {XaiStrIntMap} defBlk @param {XaiStrIntMap} defPos @param {string} fnName */
function xavAirCheckAllDom(blks, reach, domM, defBlk, defPos, fnName) {
  if ((blks === null)) {
    return null;
  } else {
    const blk = head(blks);
    const bid = nth(0n, blk);
    const bname = nth(1n, blk);
    const insts = nth(3n, blk);
    const term = nth(4n, blk);
    if ((!reach.has(bid))) {
      return xavAirCheckAllDom(tail(blks), reach, domM, defBlk, defPos, fnName);
    } else {
      const domB = (domM.get(bid) ?? null);
      const e1 = xavAirCheckBlkDomInsts(insts, bid, 0n, domB, defBlk, defPos, fnName, bname);
      if ((!(e1 === null))) {
        return e1;
      } else {
        const [_ok, _tgts, tvs, _et] = xavAirTermInfo(term);
        const e2 = xavAirCheckUsesList(tvs, bid, 1000000n, domB, defBlk, defPos, fnName, bname);
        if ((!(e2 === null))) {
          return e2;
        } else {
          return xavAirCheckAllDom(tail(blks), reach, domM, defBlk, defPos, fnName);
        }
      }
    }
  }
}

/** These operations safepoint independently of their operands, attributes and callees. */
// local
/** @param {string} op @returns {boolean} */
function xavAirOpAlwaysSpP(op) {
  return (
    al_equal(op, "call.clo") ||
    (
      al_equal(op, "h.mv.call") ||
      (
        al_equal(op, "tailcall.clo") ||
        (
          al_equal(op, "call.ext") ||
          (
            al_equal(op, "l.alloc") ||
            (
              al_equal(op, "l.alloc.fill") ||
              (
                al_equal(op, "h.cons") ||
                (
                  al_equal(op, "h.clo.new") ||
                  (
                    al_equal(op, "h.add") ||
                    (
                      al_equal(op, "h.sub") ||
                      (
                        al_equal(op, "h.mul") ||
                        (
                          al_equal(op, "h.div") ||
                          (
                            al_equal(op, "h.mod") ||
                            (
                              al_equal(op, "h.f64.box") ||
                              (
                                al_equal(op, "h.map.put") ||
                                (
                                  al_equal(op, "h.map.put.reuse") ||
                                  (
                                    al_equal(op, "h.rev.reuse") ||
                                    (
                                      al_equal(op, "h.str.cat") ||
                                      (
                                        al_equal(op, "h.struct.new") ||
                                        (
                                          al_equal(op, "h.vec.new") ||
                                          (
                                            al_equal(op, "h.vec.set") ||
                                            (
                                              al_equal(op, "h.vec.set.reuse") ||
                                              (al_equal(op, "h.arena.exit") || al_equal(op, "h.catch.exit"))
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

/**
 * Classify safepointing AIR instructions (matches src/xa_air.aln xa-air-v-is-safepoint-p for the unprivileged modules
 * alien-ir-verify accepts: a `nogc` attribute is honored only in privileged modules, so every call.rt is a safepoint).
 */
/** @param {readonly unknown[]} ins @param {XaiStrSet} fnEffMap @returns {boolean} */
function xavAirInstIsSafepointP(ins, fnEffMap) {
  const op = nth(1n, ins);
  const args = nth(2n, ins);
  const cls = nth(3n, ins);
  if ((al_equal(op, "call") || al_equal(op, "call.u"))) {
    const c0 = al_list_head_or(args, null);
    if ((pairp(c0) && al_equal(xavAirId(head(c0)), "sym") && pairp(tail(c0)))) {
      const cn = xavAirId(nth(1n, c0));
      if (((!(cn === null)) && fnEffMap.has(cn))) {
        return al_or((fnEffMap.get(cn) ?? null), () => xavAirClausesHasAttrP(cls, "safepoint"));
      } else {
        return true;
      }
    } else {
      return true;
    }
  } else if ((al_equal(op, "call.clo") ||
    al_equal(op, "h.mv.call") ||
    al_equal(op, "call.rt") ||
    al_equal(op, "call.ext"))) {
    return true;
  } else if (al_equal(op, "call.ext.raw")) {
    return null;
  } else {
    return xavAirOpAlwaysSpP(op);
  }
}

/** Return true when an AIR opcode is any call instruction (`call`, `call.u`, `call.clo`, `call.rt`, `call.ext`, `call.ext.raw`, `h.mv.call`) subject to Rule P1 call-argument checks. */
/** @param {string} op @returns {boolean} */
function xavAirIsAnyCallP(op) {
  return (
    al_equal(op, "call") ||
    (
      al_equal(op, "call.u") ||
      (
        al_equal(op, "call.clo") ||
        (
          al_equal(op, "call.rt") ||
          (al_equal(op, "call.ext") || (al_equal(op, "call.ext.raw") || al_equal(op, "h.mv.call")))
        )
      )
    )
  );
}

/**
 * Rule P1 + Alloc->Init->Tag Forward CFG Dataflow
 * State at each block: (list defd-ptrs poisoned-ptrs untagged-allocs)
 */
/** @param {XaiStrList} vars @param {XaiStrSet} pois @param {string} fnName @param {string} bname */
function xavAirP1CheckPoisoned(vars, pois, fnName, bname) {
  if ((vars === null)) {
    return null;
  } else if (pois.has(head(vars))) {
    return (fnName + "/" + bname + ": Rule P1 violation: derived ptr '" + head(vars) + "' used after safepoint");
  } else {
    return xavAirP1CheckPoisoned(tail(vars), pois, fnName, bname);
  }
}

/** Enforce Rule P1 by rejecting any live raw heap `ptr` passed directly as an argument to a safepointing call or tailcall. */
/** @param {XaiStrList} vars @param {XaiStrSet} defd @param {string} op @param {string} fnName @param {string} bname */
function xavAirP1CheckCallArgs(vars, defd, op, fnName, bname) {
  if ((vars === null)) {
    return null;
  } else if (defd.has(head(vars))) {
    return (fnName + "/" + bname + ": Rule P1 violation: live heap ptr '" + head(vars) + "' passed to safepointing " + op);
  } else {
    return xavAirP1CheckCallArgs(tail(vars), defd, op, fnName, bname);
  }
}

/** Record newly defined heap `ptr` results (excluding stack `l.alloca`) in `defd` and mark `l.alloc`/`l.alloc.fill` pointers as untagged until `l.tag`. */
/** @param {XaiStrPairList} dsts @param {string} op @param {XaiStrSet} defd @param {XaiStrSet} untag @returns {[XaiStrSet, XaiStrSet]} */
function xavAirP1AddDsts(dsts, op, defd, untag) {
  if ((dsts === null)) {
    return cons(defd, untag);
  } else {
    const d = head(dsts);
    const nm = head(d);
    const ty = tail(d);
    const isPtr = (al_equal(ty, "ptr") && al_bool((!(al_equal(op, "l.alloca")))));
    const isAlloc = (al_equal(op, "l.alloc") || al_equal(op, "l.alloc.fill"));
    return xavAirP1AddDsts(tail(dsts), op, (al_truthy(isPtr) ? mapPut(defd, nm, true) : defd), ((al_truthy(isPtr) && al_truthy(isAlloc)) ? mapPut(untag, nm, true) : untag));
  }
}

/** Abstractly step a block's instructions for Rule P1 and Alloc-Init-Tag: reject poisoned ptr uses, ptr call args, and untagged allocs at safepoints, poisoning live ptrs on GC. */
/** @param {readonly unknown[]} insts @param {XaiStrSet} defd @param {XaiStrSet} pois @param {XaiStrSet} untag @param {XaiStrSet} fnEffMap @param {string} fnName @param {string} bname */
function xavAirP1StepInsts(insts, defd, pois, untag, fnEffMap, fnName, bname) {
  if ((insts === null)) {
    return [true, [defd, pois, untag], null];
  } else {
    const ins = head(insts);
    const dsts = nth(0n, ins);
    const op = nth(1n, ins);
    const args = nth(2n, ins);
    const spP = (((al_len(defd) > 0n) || (al_len(untag) > 0n)) ? xavAirInstIsSafepointP(ins, fnEffMap) : null);
    const checkCall = (
      al_truthy(spP)
        ? (al_truthy(xavAirIsAnyCallP(op)) ? al_bool((al_len(defd) > 0n)) : null)
        : null
    );
    const uvs = ((al_truthy(checkCall) || (al_len(pois) > 0n)) ? xavAirOpndsVarsLoop(args, null) : null);
    const e1 = xavAirP1CheckPoisoned(uvs, pois, fnName, bname);
    if ((!(e1 === null))) {
      return [null, null, e1];
    } else {
      const e2 = (al_truthy(checkCall) ? xavAirP1CheckCallArgs(uvs, defd, op, fnName, bname) : null);
      if ((!(e2 === null))) {
        return [null, null, e2];
      } else if ((al_truthy(spP) && (al_len(untag) > 0n))) {
        return [null, null, (fnName + "/" + bname + ": Alloc-Init-Tag violation: untagged l.alloc ptr '" + head(mapKeys(untag)) + "' live at safepoint " + op)];
      } else {
        const untag1 = (
          (al_equal(op, "l.tag") && pairp(args) && symbolp(head(args)))
            ? (() => {
              const vn = al_str(head(args));
              if (untag.has(vn)) {
                return mapDel(untag, vn);
              } else {
                return untag;
              }
            })()
            : untag
        );
        const pois1 = (al_truthy(spP) ? xavMapUnion(pois, defd) : pois);
        const pois2 = xavAirP1DelDsts(dsts, pois1);
        const defd1 = (al_truthy(spP) ? new Map() : defd);
        const du2 = xavAirP1AddDsts(dsts, op, defd1, untag1);
        return xavAirP1StepInsts(tail(insts), head(du2), pois2, tail(du2), fnEffMap, fnName, bname);
      }
    }
  }
}

/** Clear poison bits for SSA names being freshly (re)defined by an instruction or block parameter list. */
/** @param {XaiStrPairList} dsts @param {XaiStrSet} pois @returns {XaiStrSet} */
function xavAirP1DelDsts(dsts, pois) {
  if ((dsts === null)) {
    return pois;
  } else {
    const nm = head(head(dsts));
    return xavAirP1DelDsts(tail(dsts), (pois.has(nm) ? mapDel(pois, nm) : pois));
  }
}

/** Join two Rule P1 abstract states at a CFG merge by unioning their live-ptr, poisoned-ptr, and untagged-alloc sets. */
/** @param {XaiP1State} s1 @param {XaiP1State} s2 @returns {XaiP1State} */
function xavAirP1StMerge(s1, s2) {
  return [
    xavMapUnion(nth(0n, s1), nth(0n, s2)),
    xavMapUnion(nth(1n, s1), nth(1n, s2)),
    xavMapUnion(nth(2n, s1), nth(2n, s2))
  ];
}

/** Check exact equality of two Rule P1 3-set abstract states to detect fixed-point convergence. */
/** @param {XaiP1State} s1 @param {XaiP1State} s2 @returns {boolean} */
function xavAirP1StEqP(s1, s2) {
  return (
    al_truthy(xavSetEqP(nth(0n, s1), nth(0n, s2)))
      ? (al_truthy(xavSetEqP(nth(1n, s1), nth(1n, s2))) ? xavSetEqP(nth(2n, s1), nth(2n, s2)) : null)
      : null
  );
}

/** Insert any `ptr`-typed block parameters into the active live-heap-pointer set at block entry. */
/** @param {XaiStrPairList} bparams @param {XaiStrSet} defd @returns {XaiStrSet} */
function xavAirP1AddParamPtrs(bparams, defd) {
  if ((bparams === null)) {
    return defd;
  } else {
    const p = head(bparams);
    return xavAirP1AddParamPtrs(tail(bparams), (al_equal(tail(p), "ptr") ? mapPut(defd, head(p), true) : defd));
  }
}

/** Propagate a block's Rule P1 exit state into successor blocks (poisoning live ptrs along exception-handler edges) and enqueue changed successors. */
/** @param {XaiIntList} sids @param {XaiP1State} outSt @param {boolean} isHandlerP @param {XaiP1StateMap} inM @param {XaiIntList} wl */
function xavAirP1PropSuccs(sids, outSt, isHandlerP, inM, wl) {
  if ((sids === null)) {
    return [inM, wl];
  } else {
    const sb = head(sids);
    const est = (
      al_truthy(isHandlerP)
        ? [new Map(), xavMapUnion(nth(1n, outSt), nth(0n, outSt)), nth(2n, outSt)]
        : outSt
    );
    if ((!inM.has(sb))) {
      return xavAirP1PropSuccs(tail(sids), outSt, isHandlerP, mapPut(inM, sb, est), cons(sb, wl));
    } else {
      const old = (inM.get(sb) ?? null);
      const mrg = xavAirP1StMerge(old, est);
      if (al_truthy(xavAirP1StEqP(old, mrg))) {
        return xavAirP1PropSuccs(tail(sids), outSt, isHandlerP, inM, wl);
      } else {
        return xavAirP1PropSuccs(tail(sids), outSt, isHandlerP, mapPut(inM, sb, mrg), cons(sb, wl));
      }
    }
  }
}

/**
 * Determine whether an AIR terminator (`tailcall*`) can trigger GC using transitive callee effects and explicit
 * `safepoint` attributes; as for call.rt, a `nogc` tailcall.rt still safepoints in an unprivileged module.
 */
/** @param {readonly unknown[]} term @param {XaiStrSet} fnEffMap @returns {boolean} */
function xavAirTermIsSafepointP(term, fnEffMap) {
  const op = nth(1n, term);
  const args = nth(2n, term);
  const cls = nth(3n, term);
  if ((al_equal(op, "tailcall") || al_equal(op, "tailcall.u"))) {
    const c0 = al_list_head_or(args, null);
    if ((pairp(c0) && al_equal(xavAirId(head(c0)), "sym") && pairp(tail(c0)))) {
      const cn = xavAirId(nth(1n, c0));
      if (((!(cn === null)) && fnEffMap.has(cn))) {
        return al_or((fnEffMap.get(cn) ?? null), () => xavAirClausesHasAttrP(cls, "safepoint"));
      } else {
        return true;
      }
    } else {
      return true;
    }
  } else if ((al_equal(op, "tailcall.clo") || al_equal(op, "tailcall.rt"))) {
    return true;
  } else {
    return null;
  }
}

/**
 * Worklist step budget for the Rule P1 dataflow of an `nblks`-block function holding `nptr` ptr-typed values. The
 * union lattice is monotone (a block's in-state grows at most 3 x `nptr` times), so the budget only guards against
 * runaway input: per block, the larger of 64 visits (a 1047-block recv-match-heavy `xa-cli-main` converges in about
 * 25k) and 2 + 3 x `nptr`, instead of a flat 20000 that falsely rejected valid large functions.
 */
/** @param {bigint} nblks @param {bigint} nptr @returns {bigint} */
function xavAirP1StepBound(nblks, nptr) {
  const per = al_wrap((2n + al_wrap((3n * nptr))));
  return al_wrap((20000n + al_wrap((nblks * ((per > 64n) ? per : 64n)))));
}

/** Worklist dataflow driver verifying Rule P1 and Alloc-Init-Tag across all reachable blocks, terminators, and handler edges of an AIR function. */
/** @param {XaiIntList} wl @param {XaiInstMap} blkM @param {XaiStrIntMap} b2i @param {XaiStrSet} fnEffMap @param {XaiP1StateMap} inM @param {string} fnName @param {bigint} steps */
function xavAirP1WlLoop(wl, blkM, b2i, fnEffMap, inM, fnName, steps) {
  if ((wl === null)) {
    return null;
  } else if ((steps <= 0n)) {
    return (fnName + ": AIR P1 fixed-point exceeded iteration bound");
  } else {
    const bid = head(wl);
    const rem = tail(wl);
    const blk = (blkM.get(bid) ?? null);
    const bname = nth(1n, blk);
    const bparams = nth(2n, blk);
    const insts = nth(3n, blk);
    const term = nth(4n, blk);
    const ist = (inM.get(bid) ?? null);
    const defd0 = xavAirP1AddParamPtrs(bparams, nth(0n, ist));
    const pois0 = xavAirP1DelDsts(bparams, nth(1n, ist));
    const [okS, outSt, errS] = xavAirP1StepInsts(insts, defd0, pois0, nth(2n, ist), fnEffMap, fnName, bname);
    if ((okS === null)) {
      return errS;
    } else {
      const [_ok, ttgts, tvs, _et] = xavAirTermInfo(term);
      const eTv = xavAirP1CheckPoisoned(tvs, nth(1n, outSt), fnName, bname);
      const tSp = xavAirTermIsSafepointP(term, fnEffMap);
      const eTc = ((!(eTv === null)) ? eTv : ((!al_truthy(tSp)) ? null : ((!(xavAirP1CheckCallArgs(tvs, nth(0n, outSt), nth(1n, term), fnName, bname) === null)) ? xavAirP1CheckCallArgs(tvs, nth(0n, outSt), nth(1n, term), fnName, bname) : ((al_len(nth(2n, outSt)) > 0n) ? (fnName + "/" + bname + ": Alloc-Init-Tag violation: untagged l.alloc ptr '" + head(mapKeys(nth(2n, outSt))) + "' live at safepointing " + nth(1n, term)) : null))));
      if ((!(eTc === null))) {
        return eTc;
      } else {
        const tsids = xavAirTgtsToIds(ttgts, b2i, null);
        const hsids = xavAirTgtsToIds(xavAirCollectInstBlkRefs(insts, null), b2i, null);
        const [im1, wl1] = xavAirP1PropSuccs(tsids, outSt, null, inM, rem);
        const [im2, wl2] = xavAirP1PropSuccs(hsids, outSt, true, im1, wl1);
        return xavAirP1WlLoop(wl2, blkM, b2i, fnEffMap, im2, fnName, al_wrap((steps - 1n)));
      }
    }
  }
}

/** Map a list of `(block-name . args)` edge targets to their numeric block IDs via `b2i`. */
/** @param {readonly [string, readonly unknown[]][]} tgts @param {XaiStrIntMap} b2i @param {XaiIntList} acc @returns {XaiIntList} */
function xavAirTgtsToIds(tgts, b2i, acc) {
  if ((tgts === null)) {
    return reverse(acc);
  } else {
    return xavAirTgtsToIds(tail(tgts), b2i, cons((b2i.get(head(head(tgts))) ?? null), acc));
  }
}

/** Build a block-ID-to-block-record lookup map for O(1) block access during worklist verification. */
/** @param {readonly unknown[]} blks @param {XaiInstMap} m @returns {XaiInstMap} */
function xavAirIndexBlksM(blks, m) {
  if ((blks === null)) {
    return m;
  } else {
    return xavAirIndexBlksM(tail(blks), mapPut(m, nth(0n, head(blks)), head(blks)));
  }
}

/**
 * Count the SSA values declared `ptr` (an unordered map-fold: a count needs no sorted key list). The P1 merge only
 * unions the live, poisoned and untagged sets (all ptr names), so each block's in-state grows at most 3x this many
 * times: the worklist budget scales with it.
 */
/** @param {XaiStrStrMap} valTy @returns {bigint} */
function xavAirCountPtrVals(valTy) {
  return al_map_fold(((acc, _k, v) => {
    if (al_equal(v, "ptr")) {
      return al_wrap((acc + 1n));
    } else {
      return acc;
    }
  }), 0n, valTy);
}

/**
 * AIR op table mirrored from xa-air-op-info (src/xa_air.aln): (name min-args max-args privileged-p); max -1 = unbounded.
 * One deliberate difference: the C calls call.ext and call.ext.raw (privileged in the compiler, whose FFI lowering
 * marks its module privileged) are admitted with the C callee trusted, typed by xav-air-ext-call-typing-err.
 */
/** @returns {readonly unknown[]} */
function xavAirOpRows() {
  return [
    ["h.fx.add", 2n, 2n, null],
    ["h.fx.sub", 2n, 2n, null],
    ["h.fx.mul", 2n, 2n, null],
    ["h.fx.div", 2n, 2n, null],
    ["h.fx.mod", 2n, 2n, null],
    ["h.fx.and", 2n, 2n, null],
    ["h.fx.or", 2n, 2n, null],
    ["h.fx.xor", 2n, 2n, null],
    ["h.fx.shl", 2n, 2n, null],
    ["h.fx.shr", 2n, 2n, null],
    ["h.fx.eq", 2n, 2n, null],
    ["h.fx.lt", 2n, 2n, null],
    ["h.fx.le", 2n, 2n, null],
    ["h.fx.gt", 2n, 2n, null],
    ["h.fx.ge", 2n, 2n, null],
    ["h.const", 1n, 1n, null],
    ["h.check", 2n, 2n, null],
    ["h.cons", 2n, 2n, null],
    ["h.car", 1n, 1n, null],
    ["h.cdr", 1n, 1n, null],
    ["h.clo.new", 1n, -1n, null],
    ["h.catch.enter", 1n, 1n, null],
    ["h.catch.exit", 0n, -1n, null],
    ["h.catch-ret", 0n, -1n, null],
    ["h.case", 2n, -1n, null],
    ["h.add", 2n, 2n, null],
    ["h.arena.enter", 0n, 0n, null],
    ["h.arena.exit", 1n, -1n, null],
    ["h.div", 2n, 2n, null],
    ["h.eq", 2n, 2n, null],
    ["h.equal", 2n, 2n, null],
    ["h.f64.box", 1n, 1n, null],
    ["h.f64.unbox", 1n, 1n, null],
    ["h.fuel", 0n, 1n, null],
    ["h.ge", 2n, 2n, null],
    ["h.gt", 2n, 2n, null],
    ["h.is", 2n, 2n, null],
    ["h.le", 2n, 2n, null],
    ["h.lt", 2n, 2n, null],
    ["h.mul", 2n, 2n, null],
    ["h.mod", 2n, 2n, null],
    ["h.map.get", 2n, 2n, null],
    ["h.map.put", 3n, 3n, null],
    ["h.map.put.reuse", 3n, 3n, null],
    ["h.mv.call", 1n, -1n, null],
    ["h.null?", 1n, 1n, null],
    ["h.num.eq", 2n, 2n, null],
    ["h.ne", 2n, 2n, null],
    ["h.refine", 2n, 2n, null],
    ["h.rev.reuse", 1n, 2n, null],
    ["h.sub", 2n, 2n, null],
    ["h.str.len", 1n, 1n, null],
    ["h.str.byte", 2n, 2n, null],
    ["h.str.cat", 2n, -1n, null],
    ["h.struct.new", 1n, -1n, null],
    ["h.struct.get", 2n, 3n, null],
    ["h.vec.new", 0n, -1n, null],
    ["h.vec.ref", 2n, 2n, null],
    ["h.vec.len", 1n, 1n, null],
    ["h.vec.set", 3n, 3n, null],
    ["h.vec.set.reuse", 3n, 3n, null],
    ["l.add", 2n, 2n, null],
    ["l.add.ovf", 2n, 2n, null],
    ["l.add.c", 2n, 2n, null],
    ["l.and", 2n, 2n, null],
    ["l.alloc", 2n, 2n, null],
    ["l.alloc.fill", 3n, 3n, null],
    ["l.addr", 1n, 1n, null],
    ["l.alloca", 1n, 1n, true],
    ["l.bitcast", 1n, 2n, null],
    ["l.bswap", 1n, 1n, null],
    ["l.cas", 5n, 5n, null],
    ["l.clz", 1n, 1n, null],
    ["l.ctz", 1n, 1n, null],
    ["l.cycles", 0n, 0n, null],
    ["l.clo.self", 0n, 0n, null],
    ["l.cpu.has", 1n, 1n, null],
    ["l.cvt.i64.f64", 1n, 1n, null],
    ["l.cvt.f64.i64", 1n, 1n, null],
    ["l.cvt.f32.f64", 1n, 1n, null],
    ["l.cvt.f64.f32", 1n, 1n, null],
    ["l.eq", 2n, 2n, null],
    ["l.fadd", 2n, 2n, null],
    ["l.fsub", 2n, 2n, null],
    ["l.fmul", 2n, 2n, null],
    ["l.fdiv", 2n, 2n, null],
    ["l.fsqrt", 1n, 1n, null],
    ["l.ffloor", 1n, 1n, null],
    ["l.fceil", 1n, 1n, null],
    ["l.ftrunc", 1n, 1n, null],
    ["l.fma", 3n, 3n, null],
    ["l.fmsub", 3n, 3n, null],
    ["l.fmin", 2n, 2n, null],
    ["l.fmax", 2n, 2n, null],
    ["l.fcmp", 2n, 3n, null],
    ["l.fence", 0n, 1n, null],
    ["l.fp.get", 0n, 0n, true],
    ["l.fix.word", 1n, 1n, null],
    ["l.ge", 2n, 2n, null],
    ["l.gt", 2n, 2n, null],
    ["l.hp.get", 0n, 0n, true],
    ["l.hp.set", 1n, 1n, true],
    ["l.hl.get", 0n, 0n, true],
    ["l.hl.set", 1n, 1n, true],
    ["l.i64.to.ptr", 1n, 1n, true],
    ["l.icache.flush", 2n, 2n, true],
    ["l.isa", 0n, 4n, true],
    ["l.le", 2n, 2n, null],
    ["l.lt", 2n, 2n, null],
    ["l.load", 3n, 3n, null],
    ["l.load.imm", 3n, 3n, null],
    ["l.load.vol", 3n, 3n, null],
    ["l.loadx", 4n, 5n, null],
    ["l.load.acq", 3n, 3n, null],
    ["l.load.sc", 3n, 3n, null],
    ["l.memcpy", 3n, 3n, null],
    ["l.memset", 3n, 3n, null],
    ["l.mul", 2n, 2n, null],
    ["l.mul.ovf", 2n, 2n, null],
    ["l.mulh", 2n, 2n, null],
    ["l.ne", 2n, 2n, null],
    ["l.neg", 1n, 1n, null],
    ["l.not", 1n, 1n, null],
    ["l.or", 2n, 2n, null],
    ["l.popcnt", 1n, 1n, null],
    ["l.ptr.to.i64", 1n, 1n, true],
    ["l.ptr.add", 2n, 2n, true],
    ["l.rotr32", 2n, 2n, null],
    ["l.sar", 2n, 2n, null],
    ["l.sdiv", 2n, 2n, null],
    ["l.select", 3n, 3n, null],
    ["l.sext", 1n, 2n, null],
    ["l.shl", 2n, 2n, null],
    ["l.shr", 2n, 2n, null],
    ["l.spin-hint", 0n, 0n, null],
    ["l.srem", 2n, 2n, null],
    ["l.store", 4n, 4n, null],
    ["l.storex", 5n, 6n, null],
    ["l.store.wb", 3n, 4n, null],
    ["l.store.rel", 4n, 4n, null],
    ["l.store.sc", 4n, 4n, null],
    ["l.store.vol", 4n, 4n, null],
    ["l.sub", 2n, 2n, null],
    ["l.sub.ovf", 2n, 2n, null],
    ["l.sub.c", 2n, 2n, null],
    ["l.sym.addr", 1n, 1n, true],
    ["l.sys", 1n, 7n, null],
    ["l.tag", 2n, 2n, null],
    ["l.tc.load", 1n, 3n, null],
    ["l.tc.store", 2n, 4n, null],
    ["l.trunc", 1n, 2n, null],
    ["l.udiv", 2n, 2n, null],
    ["l.uge", 2n, 2n, null],
    ["l.ugt", 2n, 2n, null],
    ["l.ule", 2n, 2n, null],
    ["l.ult", 2n, 2n, null],
    ["l.umulh", 2n, 2n, null],
    ["l.urem", 2n, 2n, null],
    ["l.val.bits", 1n, 1n, null],
    ["l.val.from.i64", 1n, 1n, true],
    ["l.xadd", 4n, 4n, null],
    ["l.xchg", 4n, 4n, null],
    ["l.xor", 2n, 2n, null],
    ["l.zext", 1n, 2n, null],
    ["v.load", 3n, 3n, null],
    ["v.store", 4n, 4n, null],
    ["v.add", 2n, 2n, null],
    ["v.sub", 2n, 2n, null],
    ["v.mul", 2n, 2n, null],
    ["v.min", 2n, 2n, null],
    ["v.max", 2n, 2n, null],
    ["v.div", 2n, 2n, null],
    ["v.sqrt", 1n, 1n, null],
    ["v.sdot", 3n, 3n, null],
    ["v.f16.widen", 2n, 2n, null],
    ["v.f16.narrow", 2n, 2n, null],
    ["l.f16.widen", 1n, 1n, null],
    ["l.f16.narrow", 1n, 1n, null],
    ["v.or", 2n, 2n, null],
    ["v.and", 2n, 2n, null],
    ["v.xor", 2n, 2n, null],
    ["v.fma", 3n, 3n, null],
    ["v.broadcast", 1n, 2n, null],
    ["v.pack", 3n, 3n, null],
    ["v.packh", 3n, 3n, null],
    ["v.cmpeq", 2n, 2n, null],
    ["v.cmpgt", 2n, 2n, null],
    ["v.movemask", 1n, 2n, null],
    ["v.reduce", 1n, 3n, null],
    ["v.widen", 1n, 2n, null],
    ["v.extract", 3n, 3n, null],
    ["v.zeroupper", 0n, 0n, null],
    ["call", 1n, -1n, null],
    ["call.u", 1n, -1n, null],
    ["call.clo", 1n, -1n, null],
    ["call.rt", 1n, -1n, null],
    ["call.ext", 2n, -1n, null],
    ["call.ext.raw", 2n, -1n, null],
    ["jump", 1n, -1n, null],
    ["br", 3n, 3n, null],
    ["switch", 2n, -1n, null],
    ["ret", 0n, -1n, null],
    ["tailcall", 1n, -1n, null],
    ["tailcall.u", 1n, -1n, null],
    ["tailcall.clo", 1n, -1n, null],
    ["tailcall.rt", 1n, -1n, null],
    ["trap", 1n, -1n, null],
    ["unreachable", 0n, 0n, null]
  ];
}

/** Build the op-name -> (vec min-args max-args privileged-p) lookup map used by the type-discipline pass. */
/** @param {readonly unknown[]} rows @param {ReadonlyMap<string, readonly unknown[]>} m @returns {ReadonlyMap<string, readonly unknown[]>} */
function xavAirBuildOpMap(rows, m) {
  if ((rows === null)) {
    return m;
  } else {
    const r = head(rows);
    return xavAirBuildOpMap(tail(rows), mapPut(m, head(r), [nth(1n, r), nth(2n, r), nth(3n, r)]));
  }
}

/**
 * TC slot table mirrored from xa-air-tc-slot-info, xa-air-tc-slot-qwords and xa-air-tc-slot-public-p
 * (src/xa_air.aln): (name gc-scanned-p qwords public-p).
 */
/** @returns {readonly unknown[]} */
function xavAirTcSlotRows() {
  return [
    ["arena-base", null, 1n, null],
    ["arena-depth", null, 1n, null],
    ["arena-epoch", null, 1n, null],
    ["arena-epoch-gen", null, 1n, null],
    ["arena-epochs", null, 64n, null],
    ["arena-stack", null, 256n, null],
    ["base", null, 1n, null],
    ["caps-mask", null, 1n, null],
    ["catch-records", null, 6836n, null],
    ["catch-top", null, 1n, null],
    ["efw", null, 8n, null],
    ["equal-depth", null, 1n, null],
    ["errbuf", null, 128n, null],
    ["extra-argc", null, 1n, true],
    ["extra-args", true, 1024n, true],
    ["ffi-cleanup-top", null, 1n, null],
    ["ffi-depth", null, 1n, null],
    ["ffi-host-gs", null, 1n, null],
    ["ffi-last-err", null, 1n, null],
    ["ffi-saved-fp", null, 1n, null],
    ["ffi-saved-hl", null, 1n, null],
    ["ffi-saved-hp", null, 1n, null],
    ["ffi-tramp-prev", null, 1n, null],
    ["fmt-depth", null, 1n, null],
    ["gc-bytes-alloc", null, 1n, null],
    ["gc-bytes-live", null, 1n, null],
    ["gc-major-cnt", null, 1n, null],
    ["gc-minor-cnt", null, 1n, null],
    ["is-major", null, 1n, null],
    ["jit-chain", true, 1n, null],
    ["jit-roots", true, 2n, null],
    ["mv-count", null, 1n, true],
    ["mv-marker", null, 1n, true],
    ["mv-roots", true, 4n, true],
    ["non-main", null, 1n, null],
    ["nursery-end", null, 1n, null],
    ["nursery-size", null, 1n, null],
    ["nursery-start", null, 1n, null],
    ["old-alt-end", null, 1n, null],
    ["old-alt-start", null, 1n, null],
    ["old-bump", null, 1n, null],
    ["old-end", null, 1n, null],
    ["old-start", null, 1n, null],
    ["remset-buf", null, 1n, null],
    ["remset-cap", null, 1n, null],
    ["remset-count", null, 1n, null],
    ["root-stash", true, 1n, null],
    ["sandbox", null, 10n, null],
    ["sb-stack-limit", null, 1n, null],
    ["semi-size", null, 1n, null],
    ["stack-limit", null, 1n, null],
    ["thread-kind", null, 1n, null],
    ["weak-sym-dirty", null, 1n, null],
    ["weak-sym-head", null, 1n, null]
  ];
}

/** Find the TC slot row named `name` in `rows`, or nil for an unknown slot. */
/** @param {string} name @param {readonly unknown[]} rows @returns {unknown} */
function xavAirTcSlotRow(name, rows) {
  if ((rows === null)) {
    return null;
  } else if (al_equal(head(head(rows)), name)) {
    return head(rows);
  } else {
    return xavAirTcSlotRow(name, tail(rows));
  }
}

/**
 * Static builtin closure names, covering every xa-builtin-info entry (src/xa_comp_mac.aln) whose closure label
 * xa-air-rt-bclo-table (src/xa_air_rt_link.aln) defines, plus the xa-air-l-builtin-sym-p helper tables
 * (src/xa_air_lower.aln); every entry is a 0-capture runtime closure taking and returning tagged vals.
 */
/** @returns {XaiStrList} */
function xavAirBuiltinCloNames() {
  return [
    "*",
    "+",
    "-",
    "/",
    "<",
    "<=",
    "=",
    ">",
    ">=",
    "__xa_contract_fail",
    "__xa_contract_nonnegative",
    "__xa_fixp",
    "__xa_future",
    "__xa_map_get_str_range",
    "__xa_par_ref",
    "__xa_par_run",
    "__xa_par_vec",
    "__xa_recv_deadline",
    "__xa_recv_mbox_raw",
    "__xa_recv_stash_put",
    "__xa_recv_stash_take",
    "__xa_slice_chk",
    "__xa_str_range_eq",
    "__xa_str_range_to_str",
    "__xa_str_range_to_sym",
    "adler32-combine",
    "adler32-update",
    "append",
    "append-file",
    "apply",
    "assoc",
    "at",
    "bits->f64",
    "byte",
    "bytes-ascii-downcase",
    "bytes-ascii-upcase",
    "bytes-byte",
    "bytes-concat",
    "bytes-f32-at",
    "bytes-f64-at",
    "bytes-f64be-at",
    "bytes-find-byte",
    "bytes-find-byte-in",
    "bytes-find-html-special",
    "bytes-find-json-special",
    "bytes-find-non-ascii",
    "bytes-i64-at",
    "bytes-patch-u32",
    "bytes-scan-atom",
    "bytes-sha256-from-midstate",
    "bytes-sha256-midstate",
    "bytes-sha256-slice",
    "bytes-skip-json-ws",
    "bytes-skip-ws",
    "bytes-span-eq",
    "bytes-u16-at",
    "bytes-u16be-at",
    "bytes-u32",
    "bytes-u32-at",
    "bytes-u32be-at",
    "bytes-u56-at",
    "bytes-u64",
    "bytes-u64-at",
    "bytes-write-file",
    "bytes-xxh32",
    "bytes-xxh64",
    "bytes-xxh64-low",
    "caar",
    "cadr",
    "car",
    "cat",
    "cdar",
    "cddr",
    "cdr",
    "char-code",
    "char-code-at",
    "cli-args",
    "cons",
    "crc32-ieee-str",
    "crc32-ieee-u8-vec",
    "crc32c-str",
    "crc32c-u8-vec",
    "del",
    "elt",
    "eq",
    "equal",
    "error",
    "f16-bits->f32",
    "f32->f16-bits",
    "f32-fma",
    "f32-vec-add",
    "f32-vec-dot",
    "f32-vec-from-list",
    "f32-vec-len",
    "f32-vec-make",
    "f32-vec-ref",
    "f32-vec-scale",
    "f32-vec-set",
    "f32-vec-sum",
    "f32-vecp",
    "f64",
    "f64*",
    "f64+",
    "f64-",
    "f64->bits",
    "f64->int",
    "f64->str",
    "f64-fma",
    "f64-vec-add",
    "f64-vec-axpy",
    "f64-vec-dot",
    "f64-vec-from-list",
    "f64-vec-len",
    "f64-vec-make",
    "f64-vec-mul",
    "f64-vec-ref",
    "f64-vec-scale",
    "f64-vec-set",
    "f64-vec-sum",
    "f64-vecp",
    "f64/",
    "f64<",
    "f64=",
    "f64>",
    "f64p",
    "f64sqrt",
    "f64-floor",
    "f64-ceil",
    "f64-trunc",
    "fd-close",
    "fd-fallocate",
    "fd-fallocate-keep-size",
    "fd-fdatasync",
    "fd-flock",
    "fd-fsync-dir",
    "fd-ftruncate",
    "fd-mmap-len",
    "fd-mmap-read-f64-vec",
    "fd-mmap-read-i64",
    "fd-mmap-read-i64-vec",
    "fd-mmap-read-u8",
    "fd-mmap-ro",
    "fd-munmap",
    "fd-open",
    "fd-pread",
    "fd-pread-u8",
    "fd-pwrite",
    "fd-pwrite-u8",
    "fd-pwrite-u8-slice",
    "fd-size",
    "fd-write-append",
    "ffi-alloc-buf",
    "ffi-copy-at",
    "ffi-f64-dot-norm-ptr",
    "ffi-f64-dot-ptr",
    "ffi-find-json-special",
    "ffi-free-buf",
    "ffi-handle-free",
    "ffi-handle-get",
    "ffi-handle-new",
    "ffi-handle-poison",
    "ffi-handle-put",
    "ffi-handle-set",
    "ffi-handle-take",
    "ffi-handle-valid-p",
    "ext-bytes-cmp-str-range",
    "ext-bytes-crc32c",
    "ext-bytes-eq",
    "ext-bytes-eq-str-at",
    "ext-bytes-f32-beam-search",
    "ext-bytes-f32-certify-slab",
    "ext-bytes-f32-dot-at",
    "ext-bytes-f32-dot-batch",
    "ext-bytes-f32-l2-at",
    "ext-bytes-from-str",
    "ext-bytes-i64-at",
    "ext-bytes-len",
    "ext-bytes-p",
    "ext-bytes-slice",
    "ext-bytes-to-str",
    "ext-bytes-u16-at",
    "ext-bytes-u32-at",
    "ext-bytes-u64-at",
    "ext-bytes-u8-at",
    "ffi-ext-bytes-wrap",
    "mut-bytes-color-conv!",
    "mut-bytes-copy-from!",
    "mut-bytes-fill!",
    "mut-bytes-i64-at",
    "mut-bytes-len",
    "mut-bytes-p",
    "mut-bytes-png-unfilter-row!",
    "mut-bytes-set-i64!",
    "mut-bytes-set-u16!",
    "mut-bytes-set-u32!",
    "mut-bytes-set-u8!",
    "mut-bytes-swizzle4!",
    "mut-bytes-u16-at",
    "mut-bytes-u32-at",
    "mut-bytes-u8-at",
    "mut-bytes-yuv420-to-rgba!",
    "ffi-memcpy",
    "ffi-memeq",
    "ffi-memset",
    "ffi-parse-f64-to",
    "ffi-parse-i64-to",
    "ffi-read-i32",
    "ffi-read-i64-fx",
    "ffi-read-leb128-to",
    "ffi-read-u32",
    "ffi-read-zigzag-array",
    "ffi-read-zigzag-to",
    "ffi-scan-copy-json-str",
    "ffi-secret-alloc",
    "ffi-skip-json-ws",
    "ffi-span-eq",
    "ffi-state-get",
    "ffi-state-set",
    "ffi-write-i32",
    "ffi-write-i64-dec",
    "ffi-write-leb128",
    "ffi-write-zigzag",
    "ffi-write-zigzag-array",
    "ffi-write-zigzag-from",
    "ffi-null-ptr",
    "ffi-ptr-add",
    "ffi-ptr-null?",
    "ffi-read-bytes",
    "ffi-read-cstr",
    "ffi-read-f32",
    "ffi-read-f64",
    "ffi-read-f64-vec",
    "ffi-read-f64-vec-into!",
    "ffi-read-i64",
    "ffi-read-i64-vec",
    "ffi-read-str",
    "ffi-read-u32-be",
    "ffi-read-u64-be",
    "ffi-read-u8",
    "ffi-write-bytes",
    "ffi-write-f32",
    "ffi-write-f64",
    "ffi-write-f64-vec",
    "ffi-write-i64",
    "ffi-write-i64-vec",
    "ffi-write-u32-be",
    "ffi-write-u64-be",
    "ffi-write-u8",
    "ffi-zeroize!",
    "ffi-aes128-gcm-seal",
    "ffi-aes128-gcm-open",
    "ffi-aes256-gcm-seal",
    "ffi-aes256-gcm-open",
    "ffi-chacha20-poly1305-seal",
    "ffi-chacha20-poly1305-open",
    "ffi-sha256",
    "ffi-hmac-sha256",
    "force",
    "format-program",
    "format-sexp",
    "funcall",
    "functionp",
    "futurep",
    "fx*",
    "fx+",
    "fx-",
    "fx/",
    "fx<",
    "fx<=",
    "fx=",
    "fx>",
    "fx>=",
    "fxand",
    "fxmod",
    "fxmulhi",
    "fxor",
    "fxshl",
    "fxshr",
    "fxxor",
    "get",
    "has",
    "hmac-sha256",
    "i32-vec-add",
    "i32-vec-dot",
    "i32-vec-from-list",
    "i32-vec-jpeg-idct8x8",
    "i32-vec-len",
    "i32-vec-make",
    "i32-vec-ref",
    "i32-vec-set",
    "i32-vec-sum",
    "i32-vec-vp8l-xform",
    "i32-vecp",
    "i64-clz",
    "i64-ctz",
    "i64-popcnt",
    "i64-vec-from-list",
    "i64-vec-jpeg-fdct8x8",
    "i64-vec-len",
    "i64-vec-make",
    "i64-vec-ref",
    "i64-vec-set",
    "i64-vec-sum",
    "i64-vecp",
    "int",
    "integerp",
    "len",
    "length",
    "list",
    "make-map",
    "make-pid",
    "map",
    "map-del",
    "map-fold",
    "map-from-pairs",
    "map-get",
    "map-has",
    "map-keys",
    "map-len",
    "map-merge",
    "map-put",
    "mapp",
    "member",
    "mmap-file",
    "mod",
    "monitor",
    "node-connect",
    "node-listen",
    "not",
    "nth",
    "null",
    "number-to-string",
    "numberp",
    "pairp",
    "parse-lisp",
    "pfold",
    "pidp",
    "pmap",
    "pmap-vec",
    "print",
    "print-err",
    "proc-read-line",
    "proc-spawn",
    "proc-wait",
    "proc-write",
    "put",
    "read-file",
    "read-line",
    "recv",
    "recv-timeout",
    "reverse",
    "secret-slot-from-ffi",
    "self",
    "send",
    "sha256",
    "shm-ring-attach",
    "shm-ring-call",
    "shm-ring-close",
    "slice",
    "slice-eq",
    "slice-len",
    "slice-ref",
    "slice-to-string",
    "slice-to-symbol",
    "slicep",
    "spawn",
    "str",
    "strbuf-clear!",
    "strbuf-len",
    "strbuf-new",
    "strbuf-push-backref!",
    "strbuf-push-byte!",
    "strbuf-push-f32!",
    "strbuf-push-f64!",
    "strbuf-push-i64!",
    "strbuf-push-slice!",
    "strbuf-push-str!",
    "strbuf-push-u16!",
    "strbuf-push-u32!",
    "strbuf-push-u56!",
    "strbuf-push-u64!",
    "strbuf-to-str",
    "strbufp",
    "string-append",
    "string-downcase",
    "string-eq-at",
    "string-find",
    "string-join",
    "string-length",
    "string-ref",
    "string-to-number",
    "string-to-symbol",
    "stringp",
    "sub",
    "substring",
    "sym",
    "symbol-to-string",
    "symbolp",
    "sys-argv",
    "sys-exec",
    "sys-fd-read-bytes",
    "sys-fd-read-exact-ptr",
    "sys-fd-read-ptr",
    "sys-fd-write-bytes",
    "sys-fd-write-ptr",
    "sys-getcwd",
    "sys-lstat",
    "sys-mkdir",
    "sys-readdir",
    "sys-readlink",
    "sys-rename",
    "sys-stat",
    "sys-time-ns",
    "sys-unlink",
    "sys-wall-seconds",
    "u8-vec-byte-op",
    "u8-vec-copy-str",
    "u8-vec-deinterleave",
    "u8-vec-find",
    "u8-vec-from-list",
    "u8-vec-interleave",
    "u8-vec-len",
    "u8-vec-lut256",
    "u8-vec-macc-u8",
    "u8-vec-make",
    "u8-vec-png-unfilter-row",
    "u8-vec-ref",
    "u8-vec-resample-h",
    "u8-vec-resample-v16",
    "u8-vec-swizzle4",
    "u8-vec-vp8-lpf",
    "u8-vec-set",
    "u8-vec-sum",
    "u8-vecp",
    "unix-accept",
    "unix-close",
    "unix-connect",
    "unix-listen",
    "unix-read-line",
    "unix-read-line-bounded",
    "unix-write",
    "unix-write-bounded",
    "uring-batch-pread-u8",
    "uring-batch-pwrite-sync",
    "uring-probe",
    "vec",
    "vec-len",
    "vec-make",
    "vec-ref",
    "vec-set",
    "vecp",
    "write-file",
    "write-stdout",
    "xa-jit-call",
    "xa-jit-sandbox",
    "xa-jit-sandbox-isolated",
    "xa-jit-sandbox-stats",
    "xa-try",
    "xa-write-elf-raw",
    "bytes-aes128-cbc-mac",
    "bytes-aes128-ctr32be",
    "bytes-aes128-ecb-block",
    "bytes-aes128-ecb-decrypt-block",
    "bytes-aes256-ecb-block",
    "bytes-aes256-ecb-decrypt-block",
    "bytes-crc32c",
    "bytes-from-tvec",
    "bytes-to-f32-vec",
    "bytes-to-f64-vec",
    "bytes-to-i32-vec",
    "bytes-to-i64-vec",
    "f16-bits->f32",
    "f32->f16-bits",
    "f32-fma",
    "f64-fma",
    "f32-beam-search",
    "f32-beam-step",
    "f32-vec-dot-at",
    "f32-vec-dot-batch",
    "f32-vec-dot-rows",
    "f32-vec-rng-select",
    "f64-beam-merge",
    "f64-beam-pop",
    "f64-beam-reset",
    "f64-beam-sort",
    "f64-vec-dot-sel",
    "f64-vec-filter-sel",
    "f64-vec-mask-dot",
    "f64-vec-mask-filter",
    "f64-vec-mul-add1",
    "f64-vec-scatter-add",
    "f64-vec-scatter-add2",
    "fd-mmap-read-f32-vec",
    "fd-mmap-read-i32-vec",
    "i32-vec-filter-range",
    "i32-vec-filter-sel",
    "i32-vec-hist",
    "i32-vec-mask-range",
    "i32-vec-pack-cond",
    "i32-vec-argon2-fill-block",
    "i64-vec-count-distinct-sel",
    "i64-vec-ecc",
    "i64-vec-hash-sum",
    "i64-vec-ntt",
    "i64-vec-pqmul",
    "i64-vec-radix-part8",
    "u8-vec-adc-rows",
    "u8-vec-blit-2d",
    "u8-vec-copy",
    "u8-vec-copy-str-2d",
    "u8-vec-fill",
    "u8-vec-eq-range",
    "u8-vec-hamming-rows",
    "u8-vec-set-u16",
    "u8-vec-set-u32",
    "u8-vec-set-u56",
    "secret-slot-aead-seal-into",
    "secret-slot-aead-open-into",
    "secret-slot-quic-1rtt-seal-into",
    "secret-slot-quic-1rtt-open-into",
    "u64",
    "u64->i64",
    "u64-not",
    "u64-bswap",
    "u64+",
    "u64-",
    "u64*",
    "u64-mulhi",
    "u64-div",
    "u64-rem",
    "u64-add-carry",
    "u64-sub-borrow",
    "u64-and",
    "u64-or",
    "u64-xor",
    "u64-shl",
    "u64-shr",
    "u64-sar",
    "u64-rotl",
    "u64-rotr",
    "u64=",
    "u64<",
    "u64<=",
    "u64>",
    "u64>=",
    "u8-vec-u16-at",
    "u8-vec-u32-at",
    "u8-vec-u56-at",
    "i32-vec-jpeg-idct8x8",
    "i32-vec-vp8l-xform",
    "i64-vec-jpeg-fdct8x8",
    "u8-vec-png-unfilter-row",
    "u8-vec-vp8-lpf",
    "ext-bytes-f32-dot-at",
    "ext-bytes-f32-dot-batch",
    "ext-bytes-f32-l2-at",
    "uring-close",
    "uring-open",
    "uring-ring-pread-u8",
    "uring-ring-pwrite-sync",
    "vec-append",
    "vec-drop",
    "vec-push",
    "vec-sub",
    "vec-tail",
    "vec-take"
  ];
}

/** Build a string lookup set from a list of names. */
/** @param {XaiStrList} xs @param {XaiStrSet} m @returns {XaiStrSet} */
function xavAirBuildStrSet(xs, m) {
  if ((xs === null)) {
    return m;
  } else {
    return xavAirBuildStrSet(tail(xs), mapPut(m, head(xs), true));
  }
}

/** Tests whether `cn` uses the `__xa_b_` builtin-closure alias prefix. */
/** @param {string} cn @returns {boolean} */
function xavAirBiAliasP(cn) {
  return (al_bool((al_len(cn) >= 7n)) && al_equal(al_sub(cn, 0n, 7n), "__xa_b_"));
}

/** Tests whether an AIR operand names an SSA variable (a non-nil, non-t symbol). */
/** @returns {boolean} */
function xavAirVarOpndP(x) {
  return (symbolp(x) && (al_bool((!(x === null))) && al_bool((!(al_eq(x, true))))));
}

/** Recognize canonical lane-typed vectors, excluding malformed vector type forms. */
// local
/** @returns {boolean} */
function xavAirVecTyP(ty) {
  return (stringp(ty) ? xavStrStartsWithP(ty, "vec:") : null);
}

/** Canonical AIR value types: scalar machine types, boxed values, pointers and lane-typed vectors. */
/** @returns {boolean} */
function xavAirValidTyP(ty) {
  return (
    stringp(ty)
      ? (
        al_equal(ty, "val")
          ? true
          : (
            al_equal(ty, "ptr")
              ? true
              : (
                al_equal(ty, "i64")
                  ? true
                  : (
                    al_equal(ty, "i32")
                      ? true
                      : (
                        al_equal(ty, "i16")
                          ? true
                          : (
                            al_equal(ty, "i8")
                              ? true
                              : (
                                al_equal(ty, "b1")
                                  ? true
                                  : (al_equal(ty, "f64") ? true : (al_equal(ty, "f32") ? true : xavAirVecTyP(ty)))
                              )
                          )
                      )
                  )
              )
          )
      )
      : null
  );
}

/** Unboxed raw integer types i8..i64 (xa-air-v-raw-int-type-p). */
/** @returns {boolean} */
function xavAirRawIntTyP(ty) {
  return (al_equal(ty, "i64") || (al_equal(ty, "i32") || (al_equal(ty, "i16") || al_equal(ty, "i8"))));
}

/** Byte width of a type that l.bitcast may reinterpret (i8..i64, f32, f64), or -1 for val, ptr, b1, vec and unknowns. */
/** @returns {bigint} */
function xavAirBitcastBytes(ty) {
  if ((al_equal(ty, "i64") || al_equal(ty, "f64"))) {
    return 8n;
  } else if ((al_equal(ty, "i32") || al_equal(ty, "f32"))) {
    return 4n;
  } else if (al_equal(ty, "i16")) {
    return 2n;
  } else if (al_equal(ty, "i8")) {
    return 1n;
  } else {
    return -1n;
  }
}

/**
 * Whether type `ty` is in class `cls`: an exact type name, or "raw-int" (i8..i64), "float" (f32/f64), "scalar" (a raw
 * integer or float), "mem-base" (val/ptr), "int-or-ptr", "i64-or-ptr", "val-or-i64", "val-or-raw-int",
 * "b1-or-raw-int" or "i64-or-i8".
 */
/** @param {string} cls @returns {boolean} */
function xavAirTyInP(ty, cls) {
  if ((!stringp(ty))) {
    return null;
  } else if (al_equal(cls, "vec")) {
    return xavAirVecTyP(ty);
  } else if (al_equal(cls, "raw-int")) {
    return xavAirRawIntTyP(ty);
  } else if (al_equal(cls, "float")) {
    return (al_equal(ty, "f64") || al_equal(ty, "f32"));
  } else if (al_equal(cls, "scalar")) {
    return al_or(xavAirRawIntTyP(ty), () => (al_equal(ty, "f64") || al_equal(ty, "f32")));
  } else if (al_equal(cls, "mem-base")) {
    return (al_equal(ty, "val") || al_equal(ty, "ptr"));
  } else if (al_equal(cls, "int-or-ptr")) {
    return al_or(xavAirRawIntTyP(ty), () => al_equal(ty, "ptr"));
  } else if (al_equal(cls, "i64-or-ptr")) {
    return (al_equal(ty, "i64") || al_equal(ty, "ptr"));
  } else if (al_equal(cls, "val-or-i64")) {
    return (al_equal(ty, "val") || al_equal(ty, "i64"));
  } else if (al_equal(cls, "val-or-raw-int")) {
    return (al_equal(ty, "val") ? true : xavAirRawIntTyP(ty));
  } else if (al_equal(cls, "b1-or-raw-int")) {
    return (al_equal(ty, "b1") ? true : xavAirRawIntTyP(ty));
  } else if (al_equal(cls, "i64-or-i8")) {
    return (al_equal(ty, "i64") || al_equal(ty, "i8"));
  } else {
    return al_equal(ty, cls);
  }
}

/** Printable name of a possibly missing type. */
/** @returns {string} */
function xavAirTyName(ty) {
  if (stringp(ty)) {
    return ty;
  } else {
    return "none";
  }
}

/**
 * Type of an operand as xa-air-v-op-type infers it: an SSA variable's declared type, i64 for (i N), f64 for (f X),
 * val for nil, t, (sym S), (str S), (data D) and string literals, and nil for non-value forms ((type T), blocks).
 */
/** @param {XaiStrStrMap} valTy @returns {(string | null)} */
function xavAirOpndTy(x, valTy) {
  if (al_truthy(xavAirVarOpndP(x))) {
    return al_map_get_or(valTy, al_str(x), null);
  } else if (((x === null) || al_eq(x, true) || stringp(x))) {
    return "val";
  } else if (f64p(x)) {
    return "f64";
  } else if (numberp(x)) {
    return "i64";
  } else if (pairp(x)) {
    const h = xavAirId(head(x));
    if (al_equal(h, "i")) {
      return "i64";
    } else if (al_equal(h, "f")) {
      return "f64";
    } else if ((al_equal(h, "sym") || al_equal(h, "str") || al_equal(h, "data"))) {
      return "val";
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * The i-th operand of `xs`, or an empty-vector placeholder (typed nil by xav-air-opnd-ty) when `xs` is too short, so a
 * missing operand is never mistaken for the nil literal, which is a val.
 */
/** @param {bigint} i @returns {unknown} */
function xavAirNthOpnd(xs, i) {
  if ((!pairp(xs))) {
    return [];
  } else if ((i <= 0n)) {
    return head(xs);
  } else {
    return xavAirNthOpnd(tail(xs), al_wrap((i - 1n)));
  }
}

/** Error unless operand `x` (described by `what`) has a type in class `cls`. */
/** @param {string} cls @param {XaiStrStrMap} valTy @param {string} what @returns {(string | null)} */
function xavAirOpndInErr(x, cls, valTy, what) {
  const ty = xavAirOpndTy(x, valTy);
  if (al_truthy(xavAirTyInP(ty, cls))) {
    return null;
  } else {
    return (what + " must be " + cls + " (got " + xavAirTyName(ty) + ")");
  }
}

/** Error for the first operand of `xs` (numbered from `i`) whose type is outside class `cls`, or nil. */
/** @param {string} cls @param {XaiStrStrMap} valTy @param {string} op @param {bigint} i @returns {(string | null)} */
function xavAirOpndsInErr(xs, cls, valTy, op, i) {
  if ((!pairp(xs))) {
    return null;
  } else if (al_truthy(xavAirTyInP(xavAirOpndTy(head(xs), valTy), cls))) {
    return xavAirOpndsInErr(tail(xs), cls, valTy, op, al_wrap((i + 1n)));
  } else {
    return xavAirOpndInErr(head(xs), cls, valTy, (op + " operand " + al_str(i)));
  }
}

/** Error unless the instruction has exactly one destination and its type is in class `cls`. */
/** @param {XaiStrPairList} dsts @param {string} cls @param {string} op @returns {(string | null)} */
function xavAirDst1Err(dsts, cls, op) {
  if ((pairp(dsts) && (tail(dsts) === null) && al_truthy(xavAirTyInP(tail(head(dsts)), cls)))) {
    return null;
  } else {
    return (op + " must produce exactly 1 " + cls + " destination");
  }
}

/** Error for the first destination whose declared type is outside class `cls`, or nil. */
/** @param {XaiStrPairList} dsts @param {string} cls @param {string} op @returns {(string | null)} */
function xavAirDstsInErr(dsts, cls, op) {
  if ((dsts === null)) {
    return null;
  } else if (al_truthy(xavAirTyInP(tail(head(dsts)), cls))) {
    return xavAirDstsInErr(tail(dsts), cls, op);
  } else {
    return (op + " destination '" + head(head(dsts)) + "' must be " + cls + " (got " + tail(head(dsts)) + ")");
  }
}

/** Error unless the instruction has no destinations. */
/** @param {XaiStrPairList} dsts @param {string} op @returns {(string | null)} */
function xavAirNoDstErr(dsts, op) {
  if ((dsts === null)) {
    return null;
  } else {
    return (op + " cannot have destinations");
  }
}

/** Error for the first destination whose declared type is not a valid AIR type, or nil. */
/** @param {XaiStrPairList} dsts @param {string} op @returns {(string | null)} */
function xavAirDstsValidErr(dsts, op) {
  if ((dsts === null)) {
    return null;
  } else if (al_truthy(xavAirValidTyP(tail(head(dsts))))) {
    return xavAirDstsValidErr(tail(dsts), op);
  } else {
    return (op + " destination '" + head(head(dsts)) + "' has invalid AIR type " + tail(head(dsts)));
  }
}

/** Tests whether any parsed `(name . type)` destination has type `ptr`. */
/** @param {XaiStrPairList} dsts @returns {boolean} */
function xavAirHasPtrDstP(dsts) {
  if ((dsts === null)) {
    return null;
  } else if (al_equal(tail(head(dsts)), "ptr")) {
    return true;
  } else {
    return xavAirHasPtrDstP(tail(dsts));
  }
}

/** The type of a leading (type T) operand (canonicalized by xav-air-type-str), or nil when there is none. */
/** @returns {(string | null)} */
function xavAirLeadTy(args) {
  if ((pairp(args) &&
    pairp(head(args)) &&
    al_equal(xavAirId(head(head(args))), "type") &&
    pairp(tail(head(args))))) {
    return xavAirTypeStr(nth(1n, head(args)));
  } else {
    return null;
  }
}

/** The operands that follow an optional leading (type T). */
/** @returns {unknown} */
function xavAirAfterTy(args) {
  if ((xavAirLeadTy(args) === null)) {
    return args;
  } else {
    return tail(args);
  }
}

/** Tests whether an operand is a (kind K) guard-kind immediate (the optional first operand of h.is and h.check). */
/** @returns {boolean} */
function xavAirKindOpndP(x) {
  return (pairp(x) && al_equal(xavAirId(head(x)), "kind"));
}

/** Extract an optional leading struct kind from `(kind K)` or a bare kind symbol not bound as an SSA variable. */
/** @param {XaiStrStrMap} valTy @returns {(string | null)} */
function xavAirStructKind(x, valTy) {
  if ((al_truthy(xavAirKindOpndP(x)) && pairp(tail(x)))) {
    return xavAirId(nth(1n, x));
  } else if ((symbolp(x) && (!(x === null)) && (!(al_eq(x, true))) && (!valTy.has(al_str(x))))) {
    const k = al_str(x);
    if ((al_equal(k, "raw-i64-struct") ||
      al_equal(k, "raw-f64-struct") ||
      al_equal(k, "vec") ||
      al_equal(k, "struct"))) {
      return k;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Tests whether an operand is a (sym S) immediate. */
/** @returns {boolean} */
function xavAirSymOpndP(x) {
  return (pairp(x) && (al_equal(xavAirId(head(x)), "sym") && pairp(tail(x))));
}

/** Tests whether an operand is an integer (i N) immediate. */
/** @returns {boolean} */
function xavAirIntImmP(x) {
  return (
    pairp(x) &&
    (
      al_equal(xavAirId(head(x)), "i") &&
      (pairp(tail(x)) && (numberp(nth(1n, x)) && al_bool((!(f64p(nth(1n, x)))))))
    )
  );
}

/** Tests whether `op` starts with the two-character family prefix `pfx` ("h." or "v."). */
/** @param {string} op @param {string} pfx @returns {boolean} */
function xavAirOpFamilyP(op, pfx) {
  return (al_bool((al_len(op) >= 2n)) && al_equal(al_sub(op, 0n, 2n), pfx));
}

/** Memory and atomic ops whose first operand is a mandatory (type T) (xa-air-op-takes-type0-p). */
/** @param {string} op @returns {boolean} */
function xavAirType0OpP(op) {
  return (
    al_equal(op, "l.load") ||
    (
      al_equal(op, "l.load.imm") ||
      (
        al_equal(op, "l.load.vol") ||
        (
          al_equal(op, "l.loadx") ||
          (
            al_equal(op, "l.store") ||
            (
              al_equal(op, "l.store.vol") ||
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

/** Load ops whose first operand after the (type T) is the memory base. */
/** @param {string} op @returns {boolean} */
function xavAirMemLoadOpP(op) {
  return (
    al_equal(op, "l.load") ||
    (
      al_equal(op, "l.load.imm") ||
      (
        al_equal(op, "l.load.vol") ||
        (
          al_equal(op, "l.load.acq") ||
          (al_equal(op, "l.load.sc") || (al_equal(op, "l.loadx") || al_equal(op, "v.load")))
        )
      )
    )
  );
}

/** Memory ops (loads, stores and atomics) whose base operand must be a `val` or `ptr`. */
/** @param {string} op @returns {boolean} */
function xavAirMemBaseOpP(op) {
  return al_or(
    xavAirMemLoadOpP(op),
    () => (
      al_equal(op, "l.store") ||
      (
        al_equal(op, "l.store.vol") ||
        (
          al_equal(op, "l.storex") ||
          (
            al_equal(op, "l.store.wb") ||
            (
              al_equal(op, "l.store.rel") ||
              (
                al_equal(op, "l.store.sc") ||
                (
                  al_equal(op, "l.cas") ||
                  (al_equal(op, "l.xadd") || (al_equal(op, "l.xchg") || al_equal(op, "v.store")))
                )
              )
            )
          )
        )
      )
    )
  );
}

/** Raw-integer ALU ops taking and producing i8..i64 only (never a val or ptr, so neither can be laundered). */
/** @param {string} op @returns {boolean} */
function xavAirRawIntOpP(op) {
  return (
    al_equal(op, "l.add") ||
    (
      al_equal(op, "l.sub") ||
      (
        al_equal(op, "l.mul") ||
        (
          al_equal(op, "l.and") ||
          (
            al_equal(op, "l.or") ||
            (
              al_equal(op, "l.xor") ||
              (
                al_equal(op, "l.shl") ||
                (
                  al_equal(op, "l.shr") ||
                  (
                    al_equal(op, "l.sar") ||
                    (
                      al_equal(op, "l.sdiv") ||
                      (
                        al_equal(op, "l.udiv") ||
                        (
                          al_equal(op, "l.srem") ||
                          (
                            al_equal(op, "l.urem") ||
                            (
                              al_equal(op, "l.mulh") ||
                              (
                                al_equal(op, "l.umulh") ||
                                (
                                  al_equal(op, "l.not") ||
                                  (
                                    al_equal(op, "l.neg") ||
                                    (
                                      al_equal(op, "l.popcnt") ||
                                      (
                                        al_equal(op, "l.clz") ||
                                        (al_equal(op, "l.ctz") || (al_equal(op, "l.bswap") || al_equal(op, "l.rotr32")))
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

/** Overflow and carry ops producing (i64 b1) from i64 operands. */
/** @param {string} op @returns {boolean} */
function xavAirOvfOpP(op) {
  return (
    al_equal(op, "l.add.ovf") ||
    (
      al_equal(op, "l.sub.ovf") ||
      (al_equal(op, "l.mul.ovf") || (al_equal(op, "l.add.c") || al_equal(op, "l.sub.c")))
    )
  );
}

/** Integer and pointer comparisons producing a b1. */
/** @param {string} op @returns {boolean} */
function xavAirIntCmpOpP(op) {
  return (
    al_equal(op, "l.eq") ||
    (
      al_equal(op, "l.ne") ||
      (
        al_equal(op, "l.lt") ||
        (
          al_equal(op, "l.le") ||
          (
            al_equal(op, "l.gt") ||
            (
              al_equal(op, "l.ge") ||
              (
                al_equal(op, "l.ult") ||
                (al_equal(op, "l.ule") || (al_equal(op, "l.ugt") || al_equal(op, "l.uge")))
              )
            )
          )
        )
      )
    )
  );
}

/** AIR-H predicates producing a b1 from val operands. */
/** @param {string} op @returns {boolean} */
function xavAirHPredOpP(op) {
  return (
    al_equal(op, "h.is") ||
    (
      al_equal(op, "h.null?") ||
      (
        al_equal(op, "h.fx.eq") ||
        (
          al_equal(op, "h.fx.lt") ||
          (
            al_equal(op, "h.fx.le") ||
            (
              al_equal(op, "h.fx.gt") ||
              (
                al_equal(op, "h.fx.ge") ||
                (
                  al_equal(op, "h.num.eq") ||
                  (
                    al_equal(op, "h.lt") ||
                    (
                      al_equal(op, "h.le") ||
                      (
                        al_equal(op, "h.gt") ||
                        (
                          al_equal(op, "h.ge") ||
                          (al_equal(op, "h.eq") || (al_equal(op, "h.ne") || al_equal(op, "h.equal")))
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

/** AIR-H value ops producing one val from val operands. */
/** @param {string} op @returns {boolean} */
function xavAirHValOpP(op) {
  return (
    al_equal(op, "h.check") ||
    (
      al_equal(op, "h.add") ||
      (
        al_equal(op, "h.sub") ||
        (
          al_equal(op, "h.mul") ||
          (
            al_equal(op, "h.div") ||
            (
              al_equal(op, "h.mod") ||
              (
                al_equal(op, "h.fx.add") ||
                (
                  al_equal(op, "h.fx.sub") ||
                  (
                    al_equal(op, "h.fx.mul") ||
                    (
                      al_equal(op, "h.fx.div") ||
                      (
                        al_equal(op, "h.fx.mod") ||
                        (
                          al_equal(op, "h.fx.and") ||
                          (
                            al_equal(op, "h.fx.or") ||
                            (
                              al_equal(op, "h.fx.xor") ||
                              (
                                al_equal(op, "h.fx.shl") ||
                                (
                                  al_equal(op, "h.fx.shr") ||
                                  (
                                    al_equal(op, "h.cons") ||
                                    (
                                      al_equal(op, "h.car") ||
                                      (
                                        al_equal(op, "h.cdr") ||
                                        (
                                          al_equal(op, "h.vec.new") ||
                                          (
                                            al_equal(op, "h.vec.len") ||
                                            (
                                              al_equal(op, "h.str.len") ||
                                              (
                                                al_equal(op, "h.str.cat") ||
                                                (
                                                  al_equal(op, "h.map.get") ||
                                                  (al_equal(op, "h.map.put") || (al_equal(op, "h.map.put.reuse") || al_equal(op, "h.rev.reuse")))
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

/**
 * Tests whether an instruction carries a `(type ptr)` operand: a raw pointer stored to and reloaded from memory or
 * the TC block leaves SSA, so Rule P1 could not see it cross a safepoint.
 */
/** @returns {boolean} */
function xavAirHasPtrTypeArgP(args) {
  if ((!pairp(args))) {
    return null;
  } else if ((pairp(head(args)) &&
    al_equal(xavAirId(head(head(args))), "type") &&
    pairp(tail(head(args))) &&
    al_equal(xavAirTypeStr(nth(1n, head(args))), "ptr"))) {
    return true;
  } else {
    return xavAirHasPtrTypeArgP(tail(args));
  }
}

/**
 * Destination and stored-value typing of a memory op (xa-air-v-check-inst-typing) given its (type T) name `mty`
 * ("none" if absent) and the operands `rem` after it: loads and l.xchg/l.xadd define exactly one value of type T,
 * stores define nothing and store a T value (a val for l.store.wb, a vector for v.store), and l.cas swaps T values.
 */
/** @param {XaiStrPairList} dsts @param {string} op @param {string} mty @param {XaiStrStrMap} valTy @returns {(string | null)} */
function xavAirMemValueErr(dsts, op, mty, rem, valTy) {
  const d0 = (pairp(dsts) ? tail(head(dsts)) : null);
  if (al_truthy(xavAirMemLoadOpP(op))) {
    if ((!(pairp(dsts) && (tail(dsts) === null)))) {
      return (op + " requires exactly 1 destination");
    } else if ((al_equal(op, "v.load") && (!al_truthy(xavAirVecTyP(d0))))) {
      return "v.load must produce a vec destination";
    } else if ((!(al_equal(d0, mty)))) {
      return (op + " destination type " + xavAirTyName(d0) + " mismatches (type " + mty + ")");
    } else {
      return null;
    }
  } else if ((al_equal(op, "l.store") ||
    al_equal(op, "l.store.vol") ||
    al_equal(op, "l.store.rel") ||
    al_equal(op, "l.store.sc"))) {
    return al_or(
      xavAirNoDstErr(dsts, op),
      () => xavAirOpndInErr(xavAirNthOpnd(rem, 2n), mty, valTy, (op + " stored value"))
    );
  } else if (al_equal(op, "l.storex")) {
    return al_or(
      xavAirNoDstErr(dsts, op),
      () => xavAirOpndInErr(xavAirNthOpnd(rem, al_wrap((xavListLen(rem) - 1n))), mty, valTy, "l.storex stored value")
    );
  } else if (al_equal(op, "l.store.wb")) {
    if ((!(dsts === null))) {
      return "l.store.wb cannot have destinations";
    } else if ((!(al_equal(mty, "none") || al_equal(mty, "val")))) {
      return "l.store.wb (type T) must be val";
    } else if ((!(xavListLen(rem) === 3n))) {
      return "l.store.wb expects base, offset and value operands";
    } else {
      return xavAirOpndInErr(xavAirNthOpnd(rem, 2n), "val", valTy, "l.store.wb value");
    }
  } else if (al_equal(op, "v.store")) {
    return al_or(
      xavAirNoDstErr(dsts, op),
      () => al_or(
        (al_truthy(xavAirVecTyP(mty)) ? null : "v.store (type T) must be a vector type"),
        () => xavAirOpndInErr(xavAirNthOpnd(rem, 2n), "vec", valTy, "v.store value")
      )
    );
  } else if (al_equal(op, "l.cas")) {
    if ((!((xavListLen(dsts) === 1n) || (xavListLen(dsts) === 2n)))) {
      return "l.cas must have 1 or 2 destinations";
    } else if ((!(al_equal(d0, mty)))) {
      return "l.cas old-value destination must match its (type T)";
    } else if ((pairp(tail(dsts)) && (!(al_truthy(xavAirTyInP(tail(nth(1n, dsts)), "b1-or-raw-int")))))) {
      return "l.cas success destination must be b1 or a raw integer";
    } else {
      return al_or(
        xavAirOpndInErr(xavAirNthOpnd(rem, 2n), mty, valTy, "l.cas expected value"),
        () => xavAirOpndInErr(xavAirNthOpnd(rem, 3n), mty, valTy, "l.cas new value")
      );
    }
  } else if ((al_equal(op, "l.xchg") || al_equal(op, "l.xadd"))) {
    if ((pairp(dsts) && (tail(dsts) === null) && al_equal(d0, mty))) {
      return xavAirOpndInErr(xavAirNthOpnd(rem, 2n), mty, valTy, (op + " value"));
    } else {
      return (op + " must produce exactly 1 destination of its (type T)");
    }
  } else {
    return null;
  }
}

/** True when `op` writes memory (store or atomic RMW), forbidding static read-only `(data ...)` as its base. */
// local
/** @param {string} op @returns {boolean} */
function xavAirMemWriteOpP(op) {
  return (
    al_equal(op, "l.store") ||
    (
      al_equal(op, "l.store.vol") ||
      (
        al_equal(op, "l.store.rel") ||
        (
          al_equal(op, "l.store.sc") ||
          (
            al_equal(op, "l.storex") ||
            (
              al_equal(op, "l.store.wb") ||
              (
                al_equal(op, "v.store") ||
                (al_equal(op, "l.cas") || (al_equal(op, "l.xchg") || al_equal(op, "l.xadd")))
              )
            )
          )
        )
      )
    )
  );
}

/** True when `x` is a static `(data ...)` operand. */
// local
/** @returns {boolean} */
function xavAirDataOpndP(x) {
  return (pairp(x) && al_equal(xavAirId(head(x)), "data"));
}

/** Validate optional `scale` and `off` operands of `l.loadx` / `l.storex` are i64. */
// local
/** @param {string} op @param {XaiStrStrMap} valTy @returns {(string | null)} */
function xavAirIdxTailErr(op, rem, valTy) {
  const stP = al_equal(op, "l.storex");
  const nrem = xavListLen(rem);
  const scErr = (
    (nrem >= (al_truthy(stP) ? 4n : 3n))
      ? xavAirOpndInErr(xavAirNthOpnd(rem, 2n), "i64", valTy, (op + " scale"))
      : null
  );
  return (
    al_truthy(scErr)
      ? scErr
      : (
        (nrem >= (al_truthy(stP) ? 5n : 4n))
          ? xavAirOpndInErr(xavAirNthOpnd(rem, 3n), "i64", valTy, (op + " offset"))
          : null
      )
  );
}

/**
 * Typing of memory and atomic ops (xa-air-v-check-inst-typing): a valid leading (type T) on every typed access (never
 * ptr: a raw pointer that leaves SSA escapes Rule P1), T equal to the loaded or stored value type, a val/ptr base
 * (never immutable `(data ...)` on writes), and i64 offset/index/scale operands.
 */
/** @param {XaiStrPairList} dsts @param {string} op @param {XaiStrStrMap} valTy @returns {(string | null)} */
function xavAirMemTypingErr(dsts, op, args, valTy) {
  const mty = xavAirLeadTy(args);
  const rem = xavAirAfterTy(args);
  const baseOp = xavAirNthOpnd(rem, 0n);
  if ((al_truthy(xavAirType0OpP(op)) && (mty === null))) {
    return (op + " requires a leading (type T) operand");
  } else if (((!(mty === null)) && (!al_truthy(xavAirValidTyP(mty))))) {
    return (op + " has an invalid (type " + mty + ")");
  } else if ((al_truthy(xavAirMemWriteOpP(op)) && al_truthy(xavAirDataOpndP(baseOp)))) {
    return (op + " illegal on immutable static data base");
  } else {
    return al_or(
      xavAirOpndInErr(baseOp, "mem-base", valTy, (op + " memory base")),
      () => al_or(
        xavAirOpndInErr(xavAirNthOpnd(rem, 1n), "i64", valTy, (op + ((al_equal(op, "l.loadx") || al_equal(op, "l.storex")) ? " index" : " offset"))),
        () => al_or(
          (
            (al_equal(op, "l.loadx") || al_equal(op, "l.storex"))
              ? xavAirIdxTailErr(op, rem, valTy)
              : null
          ),
          () => xavAirMemValueErr(dsts, op, xavAirTyName(mty), rem, valTy)
        )
      )
    );
  }
}

/** The slot name a TC operand denotes ((sym S), (str S), (kind K) or a string literal, as xa-air-v-tc-slot-name). */
/** @returns {(string | null)} */
function xavAirTcSlotName(x) {
  if (stringp(x)) {
    return x;
  } else if ((pairp(x) &&
    pairp(tail(x)) &&
    (al_equal(xavAirId(head(x)), "sym") ||
      al_equal(xavAirId(head(x)), "str") ||
      al_equal(xavAirId(head(x)), "kind")))) {
    const v = nth(1n, x);
    if (symbolp(v)) {
      return al_str(v);
    } else if (stringp(v)) {
      return v;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Index check of an indexed TC access in an unprivileged module (xa-air-v-check-tc-idx): an i64 immediate (a dynamic
 * index needs a privileged module) within an array slot of `qwords` words.
 */
/** @param {string} op @param {string} sname @param {bigint} qwords @param {XaiStrStrMap} valTy @returns {(string | null)} */
function xavAirTcIdxErr(x, op, sname, qwords, valTy) {
  if ((!(al_equal(xavAirOpndTy(x, valTy), "i64")))) {
    return (op + " index must have type i64");
  } else if ((qwords === 1n)) {
    return (op + " indexed form not allowed on scalar slot " + sname);
  } else if ((!al_truthy(xavAirIntImmP(x)))) {
    return (op + " dynamic TC index requires privileged module");
  } else if (((nth(1n, x) < 0n) || (nth(1n, x) >= qwords))) {
    return (op + " index out of bounds for TC slot " + sname + ": " + al_str(nth(1n, x)));
  } else {
    return null;
  }
}

/** Typing of l.tc.store's value operand `vx`: a (type T) match, never a raw ptr, and a val for a GC-scanned slot. */
/** @param {(string | null)} mty @param {boolean} scannedP @param {string} sname @param {XaiStrStrMap} valTy @returns {(string | null)} */
function xavAirTcStoreValErr(vx, mty, scannedP, sname, valTy) {
  const vty = xavAirOpndTy(vx, valTy);
  if (((vty === null) || ((!(mty === null)) && (!(al_equal(vty, mty)))))) {
    return "l.tc.store value type mismatches (type T)";
  } else if (al_equal(vty, "ptr")) {
    return "l.tc.store cannot store a raw ptr (it would leave SSA and escape Rule P1)";
  } else if ((al_truthy(scannedP) && (!(al_equal(vty, "val"))))) {
    return ("Cannot store non-val type " + vty + " into GC-scanned TC slot " + sname);
  } else {
    return null;
  }
}

/**
 * TC op typing in an unprivileged module (xa-air-v-check-tc-op): a known slot, public unless reading the sandbox mode
 * into one i64, a (type T) matching the loaded or stored value, val values for GC-scanned slots, in-range immediate
 * indices on array slots only, and never a raw ptr in or out of the TC block.
 */
/** @param {XaiStrPairList} dsts @param {string} op @param {XaiStrStrMap} valTy @returns {(string | null)} */
function xavAirTcTypingErr(dsts, op, args, valTy) {
  const mty = xavAirLeadTy(args);
  const rem = xavAirAfterTy(args);
  const nrem = xavListLen(rem);
  const sname = xavAirTyName(xavAirTcSlotName(xavAirNthOpnd(rem, 0n)));
  const row = xavAirTcSlotRow(sname, xavAirTcSlotRows());
  const loadP = al_equal(op, "l.tc.load");
  const d0 = (pairp(dsts) ? tail(head(dsts)) : null);
  if (((!(mty === null)) && (!al_truthy(xavAirValidTyP(mty))))) {
    return (op + " has an invalid (type " + mty + ")");
  } else if ((row === null)) {
    return ("Unknown or invalid TC slot in " + op);
  } else if (((!(al_truthy(nth(3n, row)))) &&
    (!(al_truthy(loadP) &&
      al_equal(sname, "sandbox") &&
      (nrem === 1n) &&
      pairp(dsts) &&
      (tail(dsts) === null) &&
      al_equal(d0, "i64"))))) {
    return (op + " on privileged TC slot requires privileged module: " + sname);
  } else if (al_truthy(loadP)) {
    if ((!(pairp(dsts) && (tail(dsts) === null)))) {
      return "l.tc.load must have 1 destination";
    } else if (((!(mty === null)) && (!(al_equal(d0, mty))))) {
      return "l.tc.load destination type mismatches (type T)";
    } else if (al_equal(d0, "ptr")) {
      return "l.tc.load cannot define a ptr destination (a raw ptr never crosses the TC block)";
    } else if ((al_truthy(nth(1n, row)) && (!(al_equal(d0, "val"))))) {
      return ("GC-scanned TC slot " + sname + " requires a val destination");
    } else if ((nrem === 1n)) {
      return null;
    } else if ((nrem === 2n)) {
      return xavAirTcIdxErr(nth(1n, rem), op, sname, nth(2n, row), valTy);
    } else {
      return "Malformed l.tc.load operands";
    }
  } else if ((!(dsts === null))) {
    return "l.tc.store cannot have destinations";
  } else if ((nrem === 2n)) {
    return xavAirTcStoreValErr(nth(1n, rem), mty, nth(1n, row), sname, valTy);
  } else if ((nrem === 3n)) {
    return al_or(
      xavAirTcIdxErr(nth(1n, rem), op, sname, nth(2n, row), valTy),
      () => xavAirTcStoreValErr(nth(2n, rem), mty, nth(1n, row), sname, valTy)
    );
  } else {
    return "Malformed l.tc.store operands";
  }
}

/**
 * Typing of the AIR-L conversion ops l.zext/l.sext/l.trunc and l.bitcast (xa-air-v-check-inst-typing): integer
 * widening and narrowing stays among raw integers (b1 may be zero-extended), and l.bitcast reinterprets only between
 * equal-width i8..i64/f32/f64 types, never a val, ptr, b1 or vector.
 */
/** @param {XaiStrPairList} dsts @param {string} op @param {XaiStrStrMap} valTy @returns {(string | null)} */
function xavAirConvTypingErr(dsts, op, args, valTy) {
  const mty = xavAirLeadTy(args);
  const d0 = (pairp(dsts) ? tail(head(dsts)) : null);
  const sty = xavAirOpndTy(xavAirNthOpnd(xavAirAfterTy(args), 0n), valTy);
  if ((!(pairp(dsts) && (tail(dsts) === null)))) {
    return (op + " requires exactly 1 destination");
  } else if (((!(mty === null)) && (!(al_equal(d0, mty))))) {
    return (op + " destination type mismatches (type " + mty + ")");
  } else if (al_equal(op, "l.bitcast")) {
    if (((xavAirBitcastBytes(d0) > 0n) && (xavAirBitcastBytes(d0) === xavAirBitcastBytes(sty)))) {
      return null;
    } else {
      return ("Illegal l.bitcast between " + xavAirTyName(sty) + " and " + xavAirTyName(d0));
    }
  } else if ((!al_truthy(xavAirRawIntTyP(d0)))) {
    return (op + " must produce exactly 1 raw-int destination");
  } else if ((al_truthy(xavAirRawIntTyP(sty)) || (al_equal(op, "l.zext") && al_equal(sty, "b1")))) {
    return null;
  } else {
    return (op + " invalid source type " + xavAirTyName(sty));
  }
}

/**
 * Typing of the AIR-L float, select, pointer and system ops (xa-air-v-check-inst-typing), plus fixed raw
 * destinations for l.cycles and l.cpu.has, which the compiler leaves unchecked.
 */
/** @param {XaiStrPairList} dsts @param {string} op @param {XaiStrStrMap} valTy @returns {(string | null)} */
function xavAirLMiscTypingErr(dsts, op, args, valTy) {
  const d0 = (pairp(dsts) ? tail(head(dsts)) : null);
  const a0 = xavAirNthOpnd(args, 0n);
  const a1 = xavAirNthOpnd(args, 1n);
  const a2 = xavAirNthOpnd(args, 2n);
  if (al_equal(op, "l.select")) {
    if ((!(pairp(dsts) && (tail(dsts) === null)))) {
      return "l.select requires exactly 1 destination";
    } else if ((!(al_equal(xavAirOpndTy(a0, valTy), "b1")))) {
      return "l.select condition must be b1";
    } else if ((al_equal(xavAirOpndTy(a1, valTy), d0) && al_equal(xavAirOpndTy(a2, valTy), d0))) {
      return null;
    } else {
      return "l.select arm types must match its destination type";
    }
  } else if (al_equal(op, "l.fcmp")) {
    const hasP = xavAirSymOpndP(a0);
    const rem = (al_truthy(hasP) ? tail(args) : args);
    const p0 = (al_truthy(hasP) ? stringDowncase(al_str(nth(1n, a0))) : "eq");
    const pok = (
      al_equal(p0, "eq") ||
      (
        al_equal(p0, "ne") ||
        (
          al_equal(p0, "lt") ||
          (
            al_equal(p0, "le") ||
            (
              al_equal(p0, "gt") ||
              (
                al_equal(p0, "ge") ||
                (
                  al_equal(p0, "oeq") ||
                  (
                    al_equal(p0, "one") ||
                    (
                      al_equal(p0, "olt") ||
                      (
                        al_equal(p0, "ole") ||
                        (
                          al_equal(p0, "ogt") ||
                          (
                            al_equal(p0, "oge") ||
                            (
                              al_equal(p0, "ueq") ||
                              (
                                al_equal(p0, "une") ||
                                (
                                  al_equal(p0, "ult") ||
                                  (
                                    al_equal(p0, "ule") ||
                                    (
                                      al_equal(p0, "ugt") ||
                                      (
                                        al_equal(p0, "uge") ||
                                        (
                                          al_equal(p0, "ord") ||
                                          (
                                            al_equal(p0, "uno") ||
                                            (
                                              al_equal(p0, "==") ||
                                              (
                                                al_equal(p0, "!=") ||
                                                (al_equal(p0, "<") || (al_equal(p0, "<=") || (al_equal(p0, ">") || al_equal(p0, ">="))))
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
    const t0 = xavAirOpndTy(xavAirNthOpnd(rem, 0n), valTy);
    const t1 = xavAirOpndTy(xavAirNthOpnd(rem, 1n), valTy);
    return al_or(
      (al_truthy(pok) ? null : ("l.fcmp unknown predicate: " + p0)),
      () => al_or(
        xavAirDst1Err(dsts, "b1", op),
        () => (
          (al_truthy(xavAirTyInP(t0, "float")) && al_equal(t0, t1))
            ? null
            : "l.fcmp expects matching float operands"
        )
      )
    );
  } else if ((al_equal(op, "l.fadd") ||
    al_equal(op, "l.fsub") ||
    al_equal(op, "l.fmul") ||
    al_equal(op, "l.fdiv") ||
    al_equal(op, "l.fsqrt") ||
    al_equal(op, "l.fma") ||
    al_equal(op, "l.fmsub"))) {
    return al_or(xavAirDst1Err(dsts, "float", op), () => xavAirOpndsInErr(args, d0, valTy, op, 0n));
  } else if ((al_equal(op, "l.fmin") ||
    al_equal(op, "l.fmax") ||
    al_equal(op, "l.ffloor") ||
    al_equal(op, "l.fceil") ||
    al_equal(op, "l.ftrunc"))) {
    return al_or(xavAirDst1Err(dsts, "f64", op), () => xavAirOpndsInErr(args, "f64", valTy, op, 0n));
  } else if (al_equal(op, "l.cvt.i64.f64")) {
    return al_or(xavAirDst1Err(dsts, "i64", op), () => xavAirOpndsInErr(args, "f64", valTy, op, 0n));
  } else if (al_equal(op, "l.cvt.f64.i64")) {
    return al_or(xavAirDst1Err(dsts, "f64", op), () => xavAirOpndsInErr(args, "i64", valTy, op, 0n));
  } else if (al_equal(op, "l.cvt.f32.f64")) {
    return al_or(xavAirDst1Err(dsts, "f32", op), () => xavAirOpndsInErr(args, "f64", valTy, op, 0n));
  } else if (al_equal(op, "l.cvt.f64.f32")) {
    return al_or(xavAirDst1Err(dsts, "f64", op), () => xavAirOpndsInErr(args, "f32", valTy, op, 0n));
  } else if (al_equal(op, "l.val.bits")) {
    return al_or(
      xavAirDst1Err(dsts, "i64", op),
      () => xavAirOpndInErr(a0, "val", valTy, "l.val.bits operand")
    );
  } else if (al_equal(op, "l.fix.word")) {
    return al_or(
      xavAirDst1Err(dsts, "val", op),
      () => xavAirOpndInErr(a0, "i64", valTy, "l.fix.word operand")
    );
  } else if (al_equal(op, "l.addr")) {
    return al_or(xavAirDst1Err(dsts, "ptr", op), () => xavAirOpndInErr(a0, "val", valTy, "l.addr operand"));
  } else if (al_equal(op, "l.i64.to.ptr")) {
    return al_or(
      xavAirDst1Err(dsts, "ptr", op),
      () => xavAirOpndInErr(a0, "i64", valTy, "l.i64.to.ptr operand")
    );
  } else if (al_equal(op, "l.ptr.to.i64")) {
    return al_or(
      xavAirDst1Err(dsts, "i64", op),
      () => xavAirOpndInErr(a0, "ptr", valTy, "l.ptr.to.i64 operand")
    );
  } else if (al_equal(op, "l.ptr.add")) {
    return al_or(
      xavAirDst1Err(dsts, "ptr", op),
      () => al_or(
        xavAirOpndInErr(a0, "ptr", valTy, "l.ptr.add base"),
        () => xavAirOpndInErr(a1, "i64", valTy, "l.ptr.add offset")
      )
    );
  } else if (al_equal(op, "l.alloca")) {
    return al_or(
      xavAirDst1Err(dsts, "ptr", op),
      () => (
        (al_truthy(xavAirIntImmP(a0)) && (nth(1n, a0) >= 1n) && (nth(1n, a0) <= 65536n))
          ? null
          : "l.alloca size must be (i N) in 1..65536"
      )
    );
  } else if (al_equal(op, "l.sym.addr")) {
    return al_or(
      xavAirDst1Err(dsts, "i64", op),
      () => (al_truthy(xavAirSymOpndP(a0)) ? null : "l.sym.addr expects a (sym NAME)")
    );
  } else if ((al_equal(op, "l.alloc") || al_equal(op, "l.alloc.fill"))) {
    return al_or(
      xavAirDst1Err(dsts, "ptr", op),
      () => al_or(
        xavAirOpndInErr(a0, "i64", valTy, (op + " size")),
        () => al_or(
          xavAirOpndInErr(a1, "i64", valTy, (op + " header")),
          () => (
            (al_equal(op, "l.alloc.fill") &&
              (!(al_truthy(xavAirTyInP(xavAirOpndTy(a2, valTy), "scalar")) ||
                al_equal(xavAirOpndTy(a2, valTy), "val") ||
                al_equal(xavAirOpndTy(a2, valTy), "b1"))))
              ? "l.alloc.fill fill operand must be a non-ptr scalar or val"
              : null
          )
        )
      )
    );
  } else if (al_equal(op, "l.tag")) {
    return al_or(
      xavAirDst1Err(dsts, "val", op),
      () => al_or(
        xavAirOpndInErr(a0, "ptr", valTy, "l.tag operand"),
        () => (
          (al_truthy(xavAirIntImmP(a1)) && (nth(1n, a1) >= 1n) && (nth(1n, a1) <= 6n))
            ? null
            : "l.tag tag must be an (i N) in 1..6"
        )
      )
    );
  } else if (al_equal(op, "l.clo.self")) {
    return xavAirDst1Err(dsts, "val", op);
  } else if (al_equal(op, "l.cycles")) {
    return xavAirDst1Err(dsts, "i64", op);
  } else if (al_equal(op, "l.cpu.has")) {
    return al_or(
      xavAirDst1Err(dsts, "b1-or-raw-int", op),
      () => (al_truthy(xavAirSymOpndP(a0)) ? null : "l.cpu.has expects a (sym FEATURE)")
    );
  } else if (al_equal(op, "l.sys")) {
    return al_or(
      xavAirDst1Err(dsts, "i64", op),
      () => al_or(
        (al_truthy(xavAirSymOpndP(a0)) ? null : "l.sys operand 0 must be a (sym SYSCALL)"),
        () => xavAirOpndsInErr(tail(args), "i64-or-ptr", valTy, op, 1n)
      )
    );
  } else if (al_equal(op, "l.memcpy")) {
    return al_or(
      xavAirNoDstErr(dsts, op),
      () => al_or(
        xavAirOpndInErr(a0, "ptr", valTy, "l.memcpy destination"),
        () => al_or(
          xavAirOpndInErr(a1, "ptr", valTy, "l.memcpy source"),
          () => xavAirOpndInErr(a2, "i64", valTy, "l.memcpy size")
        )
      )
    );
  } else if (al_equal(op, "l.memset")) {
    return al_or(
      xavAirNoDstErr(dsts, op),
      () => al_or(
        xavAirOpndInErr(a0, "ptr", valTy, "l.memset destination"),
        () => al_or(
          xavAirOpndInErr(a1, "i64-or-i8", valTy, "l.memset byte"),
          () => xavAirOpndInErr(a2, "i64", valTy, "l.memset size")
        )
      )
    );
  } else if ((al_equal(op, "l.fence") || al_equal(op, "l.spin-hint"))) {
    return xavAirNoDstErr(dsts, op);
  } else {
    return null;
  }
}

/**
 * Typing of the AIR-L integer ops (xa-air-v-check-inst-typing): raw-integer ALU ops, (i64 b1) overflow and carry ops
 * on i64 operands, and b1 integer/pointer comparisons; the remaining AIR-L ops dispatch to the conversion and misc
 * rules.
 */
/** @param {XaiStrPairList} dsts @param {string} op @param {XaiStrStrMap} valTy @returns {(string | null)} */
function xavAirLTypingErr(dsts, op, args, valTy) {
  if (al_truthy(xavAirRawIntOpP(op))) {
    return al_or(
      xavAirDst1Err(dsts, "raw-int", op),
      () => xavAirOpndsInErr(args, "raw-int", valTy, op, 0n)
    );
  } else if (al_truthy(xavAirOvfOpP(op))) {
    if ((pairp(dsts) &&
      pairp(tail(dsts)) &&
      (tail(tail(dsts)) === null) &&
      al_equal(tail(head(dsts)), "i64") &&
      al_equal(tail(nth(1n, dsts)), "b1"))) {
      return xavAirOpndsInErr(args, "i64", valTy, op, 0n);
    } else {
      return (op + " must have destinations (i64 b1)");
    }
  } else if (al_truthy(xavAirIntCmpOpP(op))) {
    return al_or(xavAirDst1Err(dsts, "b1", op), () => xavAirOpndsInErr(args, "int-or-ptr", valTy, op, 0n));
  } else if ((al_equal(op, "l.zext") ||
    al_equal(op, "l.sext") ||
    al_equal(op, "l.trunc") ||
    al_equal(op, "l.bitcast"))) {
    return xavAirConvTypingErr(dsts, op, args, valTy);
  } else {
    return xavAirLMiscTypingErr(dsts, op, args, valTy);
  }
}

/**
 * Typing of AIR-H ops (xa-air-v-check-inst-typing): val operands and destinations for the generic value ops, b1 for
 * predicates, the f64 box/unbox pair, refine preserving its input type, val/i64 indices, arena exits passing vals
 * through both operands and destinations, typed struct construction/field access, val h.case dispatch, a (blk HANDLER)
 * catch entry, a val result for h.clo.new, and no result for the void catch, arena-entry and fuel ops.
 */
/** @param {XaiStrPairList} dsts @param {string} op @param {XaiStrStrMap} valTy @returns {(string | null)} */
function xavAirHTypingErr(dsts, op, args, valTy) {
  const d0 = (pairp(dsts) ? tail(head(dsts)) : null);
  if (al_equal(op, "h.refine")) {
    if ((pairp(dsts) &&
      (tail(dsts) === null) &&
      stringp(d0) &&
      al_equal(d0, xavAirOpndTy(xavAirNthOpnd(args, 0n), valTy)))) {
      return null;
    } else {
      return "h.refine destination type must match its input type";
    }
  } else if (al_equal(op, "h.f64.unbox")) {
    return al_or(xavAirDst1Err(dsts, "f64", op), () => xavAirOpndsInErr(args, "val", valTy, op, 0n));
  } else if (al_equal(op, "h.f64.box")) {
    return al_or(xavAirDst1Err(dsts, "val", op), () => xavAirOpndsInErr(args, "f64", valTy, op, 0n));
  } else if (al_truthy(xavAirHPredOpP(op))) {
    return al_or(
      xavAirDst1Err(dsts, "b1", op),
      () => xavAirOpndsInErr(((al_equal(op, "h.is") && al_truthy(xavAirKindOpndP(head(args)))) ? tail(args) : args), "val", valTy, op, 0n)
    );
  } else if (al_equal(op, "h.const")) {
    return xavAirDst1Err(dsts, "val", op);
  } else if (al_truthy(xavAirHValOpP(op))) {
    return al_or(
      xavAirDst1Err(dsts, "val", op),
      () => xavAirOpndsInErr(((al_equal(op, "h.check") && al_truthy(xavAirKindOpndP(head(args)))) ? tail(args) : args), "val", valTy, op, 0n)
    );
  } else if ((al_equal(op, "h.vec.ref") ||
    al_equal(op, "h.vec.set") ||
    al_equal(op, "h.vec.set.reuse") ||
    al_equal(op, "h.str.byte"))) {
    return al_or(
      xavAirDst1Err(dsts, "val", op),
      () => al_or(
        xavAirOpndInErr(xavAirNthOpnd(args, 0n), "val", valTy, (op + " operand 0")),
        () => al_or(
          xavAirOpndInErr(xavAirNthOpnd(args, 1n), "val-or-i64", valTy, (op + " index")),
          () => (
            (al_equal(op, "h.vec.set") || al_equal(op, "h.vec.set.reuse"))
              ? xavAirOpndInErr(xavAirNthOpnd(args, 2n), "val", valTy, (op + " element"))
              : null
          )
        )
      )
    );
  } else if (al_equal(op, "h.arena.exit")) {
    if ((xavListLen(dsts) === xavListLen(args))) {
      return al_or(xavAirDstsInErr(dsts, "val", op), () => xavAirOpndsInErr(args, "val", valTy, op, 0n));
    } else {
      return "h.arena.exit destination count must equal its operand count";
    }
  } else if (al_equal(op, "h.clo.new")) {
    return xavAirDst1Err(dsts, "val", op);
  } else if (al_equal(op, "h.struct.new")) {
    const k = (pairp(args) ? xavAirStructKind(head(args), valTy) : null);
    const rem = ((k === null) ? args : tail(args));
    const fcls = (al_equal(k, "raw-i64-struct") ? "i64" : (al_equal(k, "raw-f64-struct") ? "f64" : "val"));
    return al_or(
      xavAirDst1Err(dsts, "val", op),
      () => xavAirOpndsInErr(rem, fcls, valTy, op, ((k === null) ? 0n : 1n))
    );
  } else if (al_equal(op, "h.struct.get")) {
    const nargs = xavListLen(args);
    const k = ((nargs === 3n) ? xavAirStructKind(head(args), valTy) : null);
    const rem = ((nargs === 3n) ? tail(args) : args);
    const dcls = (al_equal(k, "raw-i64-struct") ? "i64" : (al_equal(k, "raw-f64-struct") ? "f64" : "val"));
    if (((nargs === 3n) && (k === null))) {
      return "h.struct.get 3-operand form requires a valid struct kind";
    } else {
      return al_or(
        xavAirDst1Err(dsts, dcls, op),
        () => al_or(
          xavAirOpndInErr(xavAirNthOpnd(rem, 0n), "val", valTy, "h.struct.get struct"),
          () => xavAirOpndInErr(xavAirNthOpnd(rem, 1n), "val-or-i64", valTy, "h.struct.get index")
        )
      );
    }
  } else if (al_equal(op, "h.case")) {
    return al_or(
      xavAirDstsInErr(dsts, "val", op),
      () => xavAirOpndInErr(xavAirNthOpnd(args, 0n), "val", valTy, "h.case scrutinee")
    );
  } else if (al_equal(op, "h.catch.enter")) {
    return al_or(
      xavAirNoDstErr(dsts, op),
      () => (
        (pairp(args) &&
          (tail(args) === null) &&
          pairp(head(args)) &&
          al_equal(xavAirId(head(head(args))), "blk"))
          ? null
          : "h.catch.enter requires exactly 1 (blk HANDLER) argument"
      )
    );
  } else if ((al_equal(op, "h.catch.exit") || al_equal(op, "h.arena.enter") || al_equal(op, "h.fuel"))) {
    return xavAirNoDstErr(dsts, op);
  } else {
    return null;
  }
}

/** Check the mixed-shape signed dot and binary16 forms without relying on a compiler-side type check. */
// local
/** @param {XaiStrPairList} dsts @param {string} op @param {XaiStrStrMap} valTy @returns {(string | null)} */
function xavAirFpxTypingErr(dsts, op, args, valTy) {
  const a = xavAirNthOpnd(args, 0n);
  const b = xavAirNthOpnd(args, 1n);
  const ty = xavAirOpndTy(b, valTy);
  if (al_equal(op, "l.f16.widen")) {
    return al_or(xavAirDst1Err(dsts, "f32", op), () => xavAirOpndInErr(a, "i64", valTy, op));
  } else if (al_equal(op, "l.f16.narrow")) {
    return al_or(xavAirDst1Err(dsts, "i64", op), () => xavAirOpndInErr(a, "f32", valTy, op));
  } else if (al_equal(op, "v.f16.widen")) {
    return al_or(
      xavAirDst1Err(dsts, "vec:f32:4", op),
      () => al_or(
        xavAirOpndInErr(a, "vec:i16:8", valTy, op),
        () => (
          (al_truthy(xavAirIntImmP(b)) &&
            (xavListLen(b) === 2n) &&
            (al_equal(nth(1n, b), 0n) || al_equal(nth(1n, b), 1n)))
            ? null
            : "v.f16.widen requires an (i 0) or (i 1) half selector"
        )
      )
    );
  } else if (al_equal(op, "v.f16.narrow")) {
    return al_or(
      xavAirDst1Err(dsts, "vec:i16:8", op),
      () => xavAirOpndsInErr(args, "vec:f32:4", valTy, op, 0n)
    );
  } else {
    return al_or(
      xavAirDst1Err(dsts, "vec:i32:4", op),
      () => al_or(
        xavAirOpndInErr(a, "vec:i32:4", valTy, op),
        () => (
          ((al_equal(ty, "vec:i16:8") || al_equal(ty, "vec:i8:16")) &&
            al_equal(ty, xavAirOpndTy(xavAirNthOpnd(args, 2n), valTy)))
            ? null
            : "v.sdot requires matching i8x16 or i16x8 operands"
        )
      )
    );
  }
}

/** Typing of the SIMD ops: vector operands and destinations, scalar lanes in and out, and an i64 movemask. */
/** @param {XaiStrPairList} dsts @param {string} op @param {XaiStrStrMap} valTy @returns {(string | null)} */
function xavAirVTypingErr(dsts, op, args, valTy) {
  const mty = xavAirLeadTy(args);
  const rem = xavAirAfterTy(args);
  const d0 = (pairp(dsts) ? tail(head(dsts)) : null);
  if ((al_equal(op, "v.add") ||
    al_equal(op, "v.sub") ||
    al_equal(op, "v.mul") ||
    al_equal(op, "v.min") ||
    al_equal(op, "v.max") ||
    al_equal(op, "v.fma") ||
    al_equal(op, "v.cmpeq") ||
    al_equal(op, "v.cmpgt") ||
    al_equal(op, "v.or") ||
    al_equal(op, "v.and") ||
    al_equal(op, "v.xor") ||
    al_equal(op, "v.div") ||
    al_equal(op, "v.sqrt"))) {
    return al_or(xavAirDst1Err(dsts, "vec", op), () => xavAirOpndsInErr(args, "vec", valTy, op, 0n));
  } else if (al_equal(op, "v.broadcast")) {
    return al_or(
      xavAirDst1Err(dsts, "vec", op),
      () => xavAirOpndInErr(xavAirNthOpnd(rem, 0n), "scalar", valTy, "v.broadcast lane")
    );
  } else if ((al_equal(op, "v.pack") || al_equal(op, "v.packh"))) {
    const t0 = xavAirOpndTy(xavAirNthOpnd(rem, 0n), valTy);
    const t1 = xavAirOpndTy(xavAirNthOpnd(rem, 1n), valTy);
    if ((!(stringp(mty) &&
      (al_equal(mty, "vec:f64:2") || (al_equal(op, "v.pack") && al_equal(mty, "vec:f64:4")))))) {
      return (op + " needs a leading (type (vec f64 2|4))");
    } else if ((!(pairp(dsts) && (tail(dsts) === null) && al_equal(d0, mty)))) {
      return (op + " needs one destination matching its (type T)");
    } else if ((al_equal(op, "v.packh") || al_equal(mty, "vec:f64:4"))) {
      if ((al_equal(t0, "vec:f64:2") && al_equal(t1, "vec:f64:2"))) {
        return null;
      } else {
        return (op + " requires two (vec f64 2) operands");
      }
    } else {
      if (((al_equal(t0, "f64") && al_equal(t1, "f64")) ||
        (al_equal(t0, "vec:f64:2") && al_equal(t1, "vec:f64:2")))) {
        return null;
      } else {
        return "v.pack (vec f64 2) requires two f64 or two (vec f64 2) operands";
      }
    }
  } else if (al_equal(op, "v.widen")) {
    return al_or(
      xavAirDst1Err(dsts, "vec", op),
      () => xavAirOpndInErr(xavAirNthOpnd(rem, 0n), "vec", valTy, "v.widen operand")
    );
  } else if (al_equal(op, "v.movemask")) {
    return al_or(
      xavAirDst1Err(dsts, "i64", op),
      () => xavAirOpndInErr(xavAirNthOpnd(rem, 0n), "vec", valTy, "v.movemask operand")
    );
  } else if (al_equal(op, "v.extract")) {
    if ((!(stringp(mty) && (al_truthy(xavAirVecTyP(mty)) || al_truthy(xavAirTyInP(mty, "scalar")))))) {
      return "v.extract needs a leading lane or vector (type T)";
    } else if ((!(pairp(dsts) && (tail(dsts) === null) && al_equal(d0, mty)))) {
      return "v.extract needs one destination of its (type T)";
    } else if ((!(al_truthy(xavAirIntImmP(xavAirNthOpnd(rem, 1n))) && (nth(1n, xavAirNthOpnd(rem, 1n)) >= 0n)))) {
      return "v.extract expects a vector and an immediate index";
    } else {
      return xavAirOpndInErr(xavAirNthOpnd(rem, 0n), "vec", valTy, "v.extract operand");
    }
  } else if (al_equal(op, "v.reduce")) {
    const r1 = (al_truthy(xavAirSymOpndP(head(args))) ? tail(args) : args);
    const r2 = xavAirAfterTy(r1);
    return al_or(
      xavAirDst1Err(dsts, "scalar", op),
      () => xavAirOpndInErr(xavAirNthOpnd(r2, 0n), "vec", valTy, "v.reduce operand")
    );
  } else if (al_equal(op, "v.zeroupper")) {
    if (((dsts === null) && (args === null))) {
      return null;
    } else {
      return "v.zeroupper takes no operands and no destinations";
    }
  } else {
    return null;
  }
}

/**
 * Check a list of operands against expected types for a call, edge or return, also requiring equal counts (a
 * `var-results` return may stop early, as in xa-air-v-check-ret-types).
 */
/** @param {XaiStrList} tys @param {XaiStrStrMap} valTy @param {string} what @param {bigint} i @param {boolean} shortOk @returns {(string | null)} */
function xavAirOpndsMatchErr(xs, tys, valTy, what, i, shortOk) {
  if (((xs === null) && (al_truthy(shortOk) || (tys === null)))) {
    return null;
  } else if (((xs === null) || (tys === null))) {
    return (what + " operand count mismatch");
  } else {
    return al_or(
      xavAirOpndInErr(head(xs), head(tys), valTy, (what + " operand " + al_str(i))),
      () => xavAirOpndsMatchErr(tail(xs), tail(tys), valTy, what, al_wrap((i + 1n)), shortOk)
    );
  }
}

/** Check call destinations against a callee's declared result types (count and order). */
/** @param {XaiStrPairList} dsts @param {XaiStrList} tys @param {string} what @returns {(string | null)} */
function xavAirDstsMatchErr(dsts, tys, what) {
  if (((dsts === null) && (tys === null))) {
    return null;
  } else if (((dsts === null) || (tys === null))) {
    return (what + " result count mismatch");
  } else if ((!(al_equal(tail(head(dsts)), head(tys))))) {
    return (what + " result '" + head(head(dsts)) + "' must have type " + head(tys) + " (got " + tail(head(dsts)) + ")");
  } else {
    return xavAirDstsMatchErr(tail(dsts), tail(tys), what);
  }
}

/** The callee name of a call or tail call whose first operand is (sym F) or a string, or nil. */
/** @returns {(string | null)} */
function xavAirCalleeName(args) {
  const c0 = xavAirNthOpnd(args, 0n);
  if (stringp(c0)) {
    return c0;
  } else if (al_truthy(xavAirSymOpndP(c0))) {
    return xavAirId(nth(1n, c0));
  } else {
    return null;
  }
}

/** Resolve the module signature `(param-types . result-types)` of a direct call or tail call callee, or nil. */
/** @param {ReadonlyMap<string, unknown>} sigm @returns {unknown} */
function xavAirDirectSig(op, args, sigm) {
  if ((al_equal(op, "call") ||
    al_equal(op, "call.u") ||
    al_equal(op, "tailcall") ||
    al_equal(op, "tailcall.u"))) {
    const cn = xavAirCalleeName(args);
    if ((cn === null)) {
      return null;
    } else {
      return al_map_get_or(sigm, cn, null);
    }
  } else {
    return null;
  }
}

/** Tests whether every type of a type list is val. */
/** @param {XaiStrList} tys @returns {boolean} */
function xavAirAllValTysP(tys) {
  if ((tys === null)) {
    return true;
  } else if (al_equal(head(tys), "val")) {
    return xavAirAllValTysP(tail(tys));
  } else {
    return null;
  }
}

/**
 * Check call.ext C arguments from index `i`: raw i64, ptr, f64 or f32 only (never a val), and no f32 at or past
 * `nfixed` when `nfixed` > 0 (variadic arguments are promoted), as xa-air-v-check-ext-args.
 */
/** @param {bigint} i @param {bigint} nfixed @param {string} op @param {XaiStrStrMap} valTy @returns {(string | null)} */
function xavAirExtArgsErr(xs, i, nfixed, op, valTy) {
  if ((!pairp(xs))) {
    return null;
  } else {
    const ty = xavAirOpndTy(head(xs), valTy);
    if ((!(al_equal(ty, "i64") || al_equal(ty, "ptr") || al_equal(ty, "f64") || al_equal(ty, "f32")))) {
      return (op + " C argument " + al_str(i) + " must be raw i64/ptr/f64/f32 (got " + xavAirTyName(ty) + ")");
    } else if (((nfixed > 0n) && (i >= nfixed) && al_equal(ty, "f32"))) {
      return (op + " variadic C argument " + al_str(i) + " must be promoted to i64/ptr/f64 (got f32)");
    } else {
      return xavAirExtArgsErr(tail(xs), al_wrap((i + 1n)), nfixed, op, valTy);
    }
  }
}

/**
 * Typing of call.ext / call.ext.raw after the `(sym C_NAME) (i nfixed)` metadata the parser checks
 * (xa-air-v-check-ext-call): raw C arguments and at most one raw i64, f64 or f32 result. Unlike the compiler, no ptr
 * result: a C return value is unchecked, so a ptr (and through l.tag a val) minted from it would forge provenance.
 */
/** @param {XaiStrPairList} dsts @param {string} op @param {XaiStrStrMap} valTy @returns {(string | null)} */
function xavAirExtCallTypingErr(dsts, op, args, valTy) {
  const nf = xavAirNthOpnd(args, 1n);
  const nfixed = (al_truthy(xavAirIntImmP(nf)) ? nth(1n, nf) : 0n);
  const d0 = (pairp(dsts) ? tail(head(dsts)) : null);
  if ((pairp(dsts) && pairp(tail(dsts)))) {
    return (op + " supports at most 1 return value");
  } else if (al_equal(d0, "ptr")) {
    return (op + " cannot define a ptr destination (a C result is unchecked)");
  } else if ((pairp(dsts) && (!(al_equal(d0, "i64") || al_equal(d0, "f64") || al_equal(d0, "f32"))))) {
    return (op + " return must be raw i64/f64/f32 (got " + xavAirTyName(d0) + ")");
  } else {
    return xavAirExtArgsErr(((pairp(args) && pairp(tail(args))) ? tail(tail(args)) : null), 0n, nfixed, op, valTy);
  }
}

/**
 * Typing of calls: a direct call must name a module function and match its signature (xa-air-v-check-call-sig-*),
 * closure calls (call.clo and h.mv.call) take val callee/arguments and define only val destinations, C calls follow
 * xav-air-ext-call-typing-err, and no call.rt whose result types are unchecked may define a raw ptr.
 */
/** @param {XaiStrPairList} dsts @param {string} op @param {XaiStrStrMap} valTy @param {ReadonlyMap<string, unknown>} sigm @returns {(string | null)} */
function xavAirCallTypingErr(dsts, op, args, valTy, sigm) {
  if ((al_equal(op, "call.ext") || al_equal(op, "call.ext.raw"))) {
    return xavAirExtCallTypingErr(dsts, op, args, valTy);
  } else if ((al_equal(op, "call") || al_equal(op, "call.u"))) {
    const sig = xavAirDirectSig(op, args, sigm);
    if ((sig === null)) {
      return (op + " target must be a function of this module (got " + xavAirTyName(xavAirCalleeName(args)) + ")");
    } else {
      return al_or(
        xavAirOpndsMatchErr(tail(args), head(sig), valTy, (op + " argument"), 0n, null),
        () => xavAirDstsMatchErr(dsts, tail(sig), op)
      );
    }
  } else if ((al_equal(op, "call.clo") || al_equal(op, "h.mv.call"))) {
    return al_or(xavAirDstsInErr(dsts, "val", op), () => xavAirOpndsInErr(args, "val", valTy, op, 0n));
  } else if (al_truthy(xavAirHasPtrDstP(dsts))) {
    return (op + " cannot define a ptr destination (its result types are unchecked)");
  } else {
    return null;
  }
}

/**
 * The ptr provenance and closure rules for h.clo.new: the target must be a module function whose parameters and
 * results are all val or (with zero captures) a known static builtin closure (matching xa-be-x64-clo-lbl), and
 * every captured env operand must be a val so no raw word or ptr enters the GC-scanned closure env.
 */
/** @param {XaiStrStrMap} valTy @param {ReadonlyMap<string, unknown>} sigm @param {XaiStrSet} bclos @returns {(string | null)} */
function xavAirCloNewErr(args, valTy, sigm, bclos) {
  const cn = xavAirCalleeName(args);
  const caps = (pairp(args) ? tail(args) : null);
  const sig = ((cn === null) ? null : al_map_get_or(sigm, cn, null));
  if ((cn === null)) {
    return "h.clo.new target must be a (sym FN)";
  } else if (al_truthy(xavAirBiAliasP(cn))) {
    if (((caps === null) && bclos.has(al_sub(cn, 7n, al_len(cn))))) {
      return null;
    } else {
      return ("h.clo.new target must be a module function or 0-capture builtin closure (got " + cn + ")");
    }
  } else if ((!(sig === null))) {
    if ((al_truthy(xavAirAllValTysP(head(sig))) && al_truthy(xavAirAllValTysP(tail(sig))))) {
      return xavAirOpndsInErr(caps, "val", valTy, "h.clo.new", 1n);
    } else {
      return ("h.clo.new target " + cn + " must have an all-val signature (closure calls are untyped)");
    }
  } else if (((caps === null) && bclos.has(cn))) {
    return null;
  } else {
    return ("h.clo.new target must be a module function or 0-capture builtin closure (got " + cn + ")");
  }
}

/** Per-op typing dispatch (memory/atomic, TC, call, SIMD, AIR-H, AIR-L), or nil for ops with no typing rule. */
/** @param {XaiStrPairList} dsts @param {string} op @param {XaiStrStrMap} valTy @param {ReadonlyMap<string, unknown>} sigm @param {XaiStrSet} bclos @returns {(string | null)} */
function xavAirOpTypingErr(dsts, op, args, valTy, sigm, bclos) {
  if (al_truthy(xavAirMemBaseOpP(op))) {
    return xavAirMemTypingErr(dsts, op, args, valTy);
  } else if ((al_equal(op, "l.tc.load") || al_equal(op, "l.tc.store"))) {
    return xavAirTcTypingErr(dsts, op, args, valTy);
  } else if (al_truthy(xavAirIsAnyCallP(op))) {
    return xavAirCallTypingErr(dsts, op, args, valTy, sigm);
  } else if (al_equal(op, "h.clo.new")) {
    return al_or(xavAirHTypingErr(dsts, op, args, valTy), () => xavAirCloNewErr(args, valTy, sigm, bclos));
  } else if ((al_equal(op, "v.sdot") ||
    al_equal(op, "v.f16.widen") ||
    al_equal(op, "v.f16.narrow") ||
    al_equal(op, "l.f16.widen") ||
    al_equal(op, "l.f16.narrow"))) {
    return xavAirFpxTypingErr(dsts, op, args, valTy);
  } else if (al_truthy(xavAirOpFamilyP(op, "v."))) {
    return xavAirVTypingErr(dsts, op, args, valTy);
  } else if (al_truthy(xavAirOpFamilyP(op, "h."))) {
    return xavAirHTypingErr(dsts, op, args, valTy);
  } else {
    return xavAirLTypingErr(dsts, op, args, valTy);
  }
}

/**
 * Whether operand position `i` of `op` may hold a raw ptr: a memory base, the l.tag, l.memcpy and l.memset pointer
 * operands, a comparison, a select arm, refine, an l.sys argument, or a call argument (typed by the callee signature,
 * or refused at the call's safepoint by Rule P1).
 */
/** @param {string} op @param {bigint} i @returns {boolean} */
function xavAirPtrOpndPosOkP(op, args, i) {
  if (al_truthy(xavAirMemBaseOpP(op))) {
    return al_bool((i === ((xavAirLeadTy(args) === null) ? 0n : 1n)));
  } else if ((al_equal(op, "l.tag") ||
    al_equal(op, "l.memset") ||
    al_equal(op, "h.refine") ||
    al_equal(op, "l.ptr.to.i64") ||
    al_equal(op, "l.ptr.add"))) {
    return al_bool((i === 0n));
  } else if (al_equal(op, "l.memcpy")) {
    return al_bool((i < 2n));
  } else if (al_truthy(xavAirIntCmpOpP(op))) {
    return true;
  } else if (al_equal(op, "l.select")) {
    return al_bool((i > 0n));
  } else if ((al_equal(op, "l.sys") || al_truthy(xavAirIsAnyCallP(op)))) {
    return al_bool((i > 0n));
  } else {
    return null;
  }
}

/** Error for the first ptr-typed SSA operand of `xs` (numbered from `i`) at a position that cannot hold a raw ptr. */
/** @param {string} op @param {unknown} xs @param {XaiStrStrMap} valTy @param {bigint} i @returns {(string | null)} */
function xavAirPtrOpndsErr(op, args, xs, valTy, i) {
  if ((!pairp(xs))) {
    return null;
  } else if ((al_truthy(xavAirVarOpndP(head(xs))) &&
    al_equal(al_map_get_or(valTy, al_str(head(xs)), null), "ptr") &&
    (!(al_truthy(xavAirPtrOpndPosOkP(op, args, i)))))) {
    return (op + " operand " + al_str(i) + " cannot be a raw ptr ('" + al_str(head(xs)) + "' would escape Rule P1 tracking)");
  } else {
    return xavAirPtrOpndsErr(op, args, tail(xs), valTy, al_wrap((i + 1n)));
  }
}

/**
 * Ops that may define a raw ptr destination: l.addr, l.alloc and l.alloc.fill (the privileged producers never
 * verify) and a select or refine of ptrs (each typed above). No call may: xav-air-fn-sig-err bars ptr results.
 */
/** @param {string} op @param {boolean} ffiI2pP @param {boolean} privP @returns {boolean} */
function xavAirPtrDstOkP(op, ffiI2pP, privP) {
  return (
    al_equal(op, "l.addr")
      ? true
      : (
        al_equal(op, "l.alloc")
          ? true
          : (
            al_equal(op, "l.alloc.fill")
              ? true
              : (
                al_equal(op, "l.select")
                  ? true
                  : (
                    al_equal(op, "h.refine")
                      ? true
                      : (
                        al_truthy(ffiI2pP)
                          ? ffiI2pP
                          : (
                            al_truthy(privP)
                              ? (al_equal(op, "l.alloca") || (al_equal(op, "l.i64.to.ptr") || al_equal(op, "l.ptr.add")))
                              : null
                          )
                      )
                  )
              )
          )
      )
  );
}

/** True when clause list carries `(cap ffi)` / `(cap "ffi")` / `(attr cap "ffi")` (inline FFI ptr cast). */
/** @returns {boolean} */
function xavAirClausesFfiCapP(cls) {
  if ((!pairp(cls))) {
    return null;
  } else {
    const c = head(cls);
    const h = (pairp(c) ? xavAirId(head(c)) : null);
    if ((al_equal(h, "cap") && pairp(tail(c)) && al_equal(xavAirId(nth(1n, c)), "ffi"))) {
      return true;
    } else if ((al_equal(h, "attr") &&
      pairp(tail(c)) &&
      pairp(tail(tail(c))) &&
      al_equal(xavAirId(nth(1n, c)), "cap") &&
      al_equal(xavAirId(nth(2n, c)), "ffi"))) {
      return true;
    } else if ((al_equal(h, "attrs") && pairp(tail(c)) && al_truthy(xavAirClausesFfiCapP(tail(c))))) {
      return true;
    } else {
      return xavAirClausesFfiCapP(tail(cls));
    }
  }
}

/** True when function attrs carry `(caps ... ffi ...)` allowing inline `(cap ffi)` `l.i64.to.ptr`. */
/** @returns {boolean} */
function xavAirFnHasFfiCapP(attrs) {
  if ((!pairp(attrs))) {
    return null;
  } else {
    const a = head(attrs);
    const h = (pairp(a) ? xavAirId(head(a)) : null);
    if ((al_equal(h, "caps") && al_truthy(xavAirListHasIdP(tail(a), "ffi")))) {
      return true;
    } else {
      return xavAirFnHasFfiCapP(tail(attrs));
    }
  }
}

/**
 * Check one non-terminator instruction: a known non-terminator op of the right arity needing no privilege
 * (except `(cap ffi)` `l.i64.to.ptr` inside an `ffi`-capable fn, mirroring `src/xa_air_verify.aln`), no
 * (type ptr) operand, valid destination types, its per-op typing, and the raw ptr operand and destination rules;
 * `env` is (vec op-map sig-map val-ty block-param-types fn-results var-results-p builtin-clo-set fn-ffi-p).
 */
/** @param {readonly unknown[]} env @param {string} pfx @returns {(string | null)} */
function xavAirCheckInstTypes(ins, env, pfx) {
  const dsts = nth(0n, ins);
  const op = nth(1n, ins);
  const args = nth(2n, ins);
  const cls = nth(3n, ins);
  const valTy = al_at(env, 2n);
  const info = al_map_get_or(al_at(env, 0n), op, null);
  const nargs = xavListLen(args);
  const privP = ((al_len(env) > 8n) ? al_at(env, 8n) : null);
  const ffiI2pP = (
    al_equal(op, "l.i64.to.ptr")
      ? (al_truthy(al_at(env, 7n)) ? xavAirClausesFfiCapP(cls) : null)
      : null
  );
  const e = ((info === null) ? ("unknown AIR op '" + op + "'") : (al_truthy(xavAirTermOpP(op)) ? ("terminator '" + op + "' used as an instruction") : (((nargs < al_at(info, 0n)) || ((al_at(info, 1n) >= 0n) && (nargs > al_at(info, 1n)))) ? ("AIR op '" + op + "' arity mismatch (got " + al_str(nargs) + " operands)") : ((al_truthy(al_at(info, 2n)) && (!al_truthy(ffiI2pP)) && (!al_truthy(privP))) ? ("privileged AIR op '" + op + "' requires a privileged module") : (al_truthy(xavAirHasPtrTypeArgP(args)) ? (op + " moves a raw ptr through memory or the TC block, which Rule P1 cannot track") : al_or(
    xavAirDstsValidErr(dsts, op),
    () => al_or(
      (
        (pairp(cls) || al_equal(op, "l.fence"))
          ? xavAirFenceOrderErr(op, args, xavAirOrderClauses(cls, null))
          : null
      ),
      () => al_or(
        xavAirOpTypingErr(dsts, op, args, valTy, al_at(env, 1n), al_at(env, 6n)),
        () => al_or(
          xavAirPtrOpndsErr(op, args, args, valTy, 0n),
          () => (
            (al_truthy(xavAirHasPtrDstP(dsts)) && (!(al_truthy(xavAirPtrDstOkP(op, ffiI2pP, privP)))))
              ? (op + " cannot define a ptr destination")
              : null
          )
        )
      )
    )
  ))))));
  if ((e === null)) {
    return null;
  } else {
    return (pfx + e);
  }
}

/**
 * Check the argument list of every CFG edge against the target block's parameter types. A handler edge is entered
 * after the unwind safepoint, so its target takes no raw ptr parameter, and it may omit its arguments only when every
 * target parameter is a val (the unwinder delivers vals, as xa-air-v-check-edge-args).
 */
/** @param {readonly [string, readonly unknown[]][]} tgts @param {ReadonlyMap<string, unknown>} b2p @param {boolean} allowOmit @param {XaiStrStrMap} valTy @param {string} pfx @returns {(string | null)} */
function xavAirEdgesTypesErr(tgts, b2p, allowOmit, valTy, pfx) {
  if ((tgts === null)) {
    return null;
  } else {
    const tg = head(tgts);
    const ptys = al_map_get_or(b2p, head(tg), null);
    return al_or(
      ((al_truthy(allowOmit) && al_truthy(xavAirHasTyP(ptys, "ptr"))) ? (pfx + "handler block '" + head(tg) + "' cannot take a raw ptr parameter (it is entered after a safepoint)") : ((al_truthy(allowOmit) && (tail(tg) === null)) ? (
        al_truthy(xavAirAllValTysP(ptys))
          ? null
          : (pfx + "handler edge to '" + head(tg) + "' omits its arguments but the target has non-val parameters")
      ) : xavAirOpndsMatchErr(tail(tg), ptys, valTy, (pfx + "edge to '" + head(tg) + "'"), 0n, null))),
      () => xavAirEdgesTypesErr(tail(tgts), b2p, allowOmit, valTy, pfx)
    );
  }
}

/** Tests whether a type list contains `ty`. */
/** @param {XaiStrList} tys @param {string} ty @returns {boolean} */
function xavAirHasTyP(tys, ty) {
  if ((tys === null)) {
    return null;
  } else if (al_equal(head(tys), ty)) {
    return true;
  } else {
    return xavAirHasTyP(tail(tys), ty);
  }
}

/** Tests whether a tail-call `ret-guard` kind is one the runtime guards support (xa-air-v-ret-guard-kind-valid-p). */
/** @returns {boolean} */
function xavAirRetGuardKindP(k) {
  return (
    stringp(k) &&
    (
      al_equal(k, "any") ||
      (
        al_equal(k, "fix") ||
        (
          al_equal(k, "f64") ||
          (
            al_equal(k, "string") ||
            (
              al_equal(k, "symbol") ||
              (
                al_equal(k, "pair") ||
                (
                  al_equal(k, "list") ||
                  (
                    al_equal(k, "vec") ||
                    (
                      al_equal(k, "map") ||
                      (
                        al_equal(k, "closure") ||
                        (
                          al_equal(k, "slice") ||
                          (
                            al_equal(k, "pid") ||
                            (
                              al_equal(k, "i64-vec") ||
                              (
                                al_equal(k, "f64-vec") ||
                                (
                                  al_equal(k, "f32-vec") ||
                                  (
                                    al_equal(k, "i32-vec") ||
                                    (
                                      al_equal(k, "u8-vec") ||
                                      (
                                        al_equal(k, "number") ||
                                        (
                                          al_equal(k, "bigint") ||
                                          (
                                            al_equal(k, "future") ||
                                            (
                                              al_equal(k, "raw-f64-struct") ||
                                              (al_equal(k, "raw-i64-struct") || (al_equal(k, "ext-bytes") || al_equal(k, "mut-bytes")))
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

/** The value of the first `(attr KEY V)` clause as `(found-p . V)`, with V nil when the key is absent. */
/** @param {string} key @returns {[boolean, unknown]} */
function xavAirClauseAttr(cls, key) {
  if ((!pairp(cls))) {
    return cons(null, null);
  } else if (al_truthy((() => {
    const c = head(cls);
    return (
      pairp(c) &&
      (al_equal(xavAirId(head(c)), "attr") && (pairp(tail(c)) && al_equal(xavAirId(nth(1n, c)), key)))
    );
  })())) {
    return cons(true, (pairp(tail(tail(head(cls)))) ? nth(2n, head(cls)) : null));
  } else {
    return xavAirClauseAttr(tail(cls), key);
  }
}

/** Collect explicit order clauses, preserving missing values so malformed input cannot hide duplicates. */
// local
/** @returns {readonly unknown[]} */
function xavAirOrderClauses(cls, acc) {
  if ((!pairp(cls))) {
    return acc;
  } else {
    const c = head(cls);
    const hd = (pairp(c) ? xavAirId(head(c)) : null);
    const k = ((al_equal(hd, "attr") && pairp(tail(c))) ? xavAirId(nth(1n, c)) : null);
    if ((al_equal(hd, "ord") && pairp(tail(c)) && (tail(tail(c)) === null))) {
      return xavAirOrderClauses(tail(cls), cons(nth(1n, c), acc));
    } else if (((al_equal(k, "ord") || al_equal(k, "ordering")) &&
      pairp(tail(tail(c))) &&
      (tail(tail(tail(c))) === null))) {
      return xavAirOrderClauses(tail(cls), cons(nth(2n, c), acc));
    } else if ((al_equal(hd, "ord") || al_equal(k, "ord") || al_equal(k, "ordering"))) {
      return xavAirOrderClauses(tail(cls), cons(null, acc));
    } else {
      return xavAirOrderClauses(tail(cls), acc);
    }
  }
}

/** Validate fence syntax and reserve I/O order names for fences, not atomics or plain ops. */
// local
/** @param {string} op @param {readonly unknown[]} orders @returns {(string | null)} */
function xavAirFenceOrderErr(op, args, orders) {
  const fenceP = al_equal(op, "l.fence");
  const raw = (pairp(orders) ? head(orders) : ((al_truthy(fenceP) && pairp(args)) ? head(args) : null));
  const ord = (
    (al_truthy(fenceP) &&
      (orders === null) &&
      pairp(raw) &&
      pairp(tail(raw)) &&
      (tail(tail(raw)) === null) &&
      al_truthy(member(xavAirId(head(raw)), ["sym", "str"])))
      ? xavAirId(nth(1n, raw))
      : xavAirId(raw)
  );
  const ioP = member(ord, ["io-acq", "io-rel", "io-seq"]);
  if ((pairp(orders) && (pairp(tail(orders)) || (al_truthy(fenceP) && pairp(args))))) {
    return "multiple ordering clauses";
  } else if (al_truthy(fenceP)) {
    if ((al_truthy(ioP) || al_truthy(member(ord, ["acq", "rel", "acqrel", "sc"])))) {
      return null;
    } else {
      return "invalid or missing l.fence ordering";
    }
  } else if (al_truthy(ioP)) {
    return "I/O ordering is only valid on l.fence";
  } else if ((pairp(orders) &&
    (!(al_truthy(member(op, ["l.load.acq", "l.load.sc", "l.store.rel", "l.store.sc", "l.cas", "l.xchg", "l.xadd"])))))) {
    return "ordering attributes are only valid on atomic ops and l.fence";
  } else {
    return null;
  }
}

/**
 * Whether a tailcall.rt ret-guard target returns a tagged val (xa-air-v-rt-returns-val-p): an all-val module
 * function, rt_call_clo(_vec), or an rt_b_* builtin.
 */
/** @param {(string | null)} cn @param {ReadonlyMap<string, unknown>} sigm @returns {boolean} */
function xavAirRtReturnsValP(cn, sigm) {
  if ((cn === null)) {
    return null;
  } else if (sigm.has(cn)) {
    return xavAirAllValTysP(tail((sigm.get(cn) ?? null)));
  } else if ((al_equal(cn, "rt_call_clo") || al_equal(cn, "rt_call_clo_vec"))) {
    return true;
  } else {
    return (al_bool((al_len(cn) >= 5n)) && al_equal(al_sub(cn, 0n, 5n), "rt_b_"));
  }
}

/**
 * Whether a tailcall.rt target outside the module returns tagged values (xa-air-v-rt-tagged-val-name-p): a closure
 * dispatcher or an rt_b_* builtin other than rt_b_error, which never returns.
 */
// local
/** @param {(string | null)} cn @returns {boolean} */
function xavAirRtTaggedValNameP(cn) {
  return (
    stringp(cn) &&
    (
      al_bool((!(al_equal(cn, "rt_b_error")))) &&
      (
        al_equal(cn, "rt_call_clo") ||
        (
          al_equal(cn, "rt_call_clo_vec") ||
          (al_bool((al_len(cn) >= 5n)) && al_equal(al_sub(cn, 0n, 5n), "rt_b_"))
        )
      )
    )
  );
}

/**
 * Results `crets` of an unguarded tail callee (a direct or module-defined tailcall.rt target) the caller can hand back
 * unchanged (xa-air-v-check-tailcall-rets): identical types, or no more vals than an all-val caller returns.
 */
// local
/** @param {string} op @returns {(string | null)} */
function xavAirTailRetsErr(op, cn, crets, frets) {
  if ((al_truthy(xavAirAllValTysP(crets)) &&
    al_truthy(xavAirAllValTysP(frets)) &&
    (xavListLen(crets) <= xavListLen(frets)))) {
    return null;
  } else if (al_equal(crets, frets)) {
    return null;
  } else {
    return (op + " to " + xavAirTyName(cn) + " return types do not match the caller's result types");
  }
}

/** Error for a closure or tagged-val runtime tail call unless the caller returns one or more vals. */
// local
/** @param {string} head_2 @returns {(string | null)} */
function xavAirTailValRetErr(head_2, frets) {
  if ((pairp(frets) && al_truthy(xavAirAllValTysP(frets)))) {
    return null;
  } else if ((frets === null)) {
    return (head_2 + " requires an all-val caller return signature (the caller returns no values)");
  } else {
    return (head_2 + " requires an all-val caller return signature");
  }
}

/**
 * Tail-call typing (xa-air-v-check-term-struct): a direct tail call names a module function, passes its parameter
 * types and returns the caller's result types (an all-val callee may return fewer than an all-val caller), as does an
 * unguarded tailcall.rt to a module function; a closure tail call takes val callee/arguments and needs a caller that
 * returns one or more vals, as does a tailcall.rt to a tagged-val runtime target; a `ret-guard` needs a valid kind, a
 * single-val caller and a val-returning target.
 */
/** @param {string} op @param {readonly unknown[]} env @returns {(string | null)} */
function xavAirTailcallTypesErr(op, args, cls, env) {
  const valTy = al_at(env, 2n);
  const frets = al_at(env, 4n);
  const rg = xavAirClauseAttr(cls, "ret-guard");
  const directP = (al_equal(op, "tailcall") || al_equal(op, "tailcall.u"));
  const sig = xavAirDirectSig(op, args, al_at(env, 1n));
  const cn = xavAirCalleeName(args);
  const rtSig = (
    (al_equal(op, "tailcall.rt") && (!(cn === null)))
      ? al_map_get_or(al_at(env, 1n), cn, null)
      : null
  );
  if ((al_truthy(head(rg)) && (!al_truthy(xavAirRetGuardKindP(tail(rg)))))) {
    return ("Invalid ret-guard kind on " + op);
  } else if ((al_truthy(head(rg)) &&
    (al_truthy(al_at(env, 5n)) ||
      (!(pairp(frets) && (tail(frets) === null) && al_equal(head(frets), "val")))))) {
    return (op + " ret-guard requires single val return signature");
  } else if ((al_truthy(directP) && (sig === null))) {
    return (op + " target must be a function of this module (got " + xavAirTyName(cn) + ")");
  } else if (al_truthy(directP)) {
    return al_or(
      xavAirOpndsMatchErr(tail(args), head(sig), valTy, (op + " argument"), 0n, null),
      () => (
        al_truthy(head(rg))
          ? (
            al_truthy(xavAirAllValTysP(tail(sig)))
              ? null
              : (op + " to " + xavAirTyName(cn) + " ret-guard callee must return val results")
          )
          : xavAirTailRetsErr(op, cn, tail(sig), frets)
      )
    );
  } else if (al_equal(op, "tailcall.clo")) {
    return al_or(
      xavAirOpndsInErr(args, "val", valTy, op, 0n),
      () => (al_truthy(head(rg)) ? null : xavAirTailValRetErr(op, frets))
    );
  } else if ((al_truthy(head(rg)) &&
    al_equal(op, "tailcall.rt") &&
    (!(al_truthy(xavAirRtReturnsValP(cn, al_at(env, 1n))))))) {
    return ("tailcall.rt ret-guard target must return tagged val: " + xavAirTyName(cn));
  } else if ((al_truthy(head(rg)) || (!(al_equal(op, "tailcall.rt"))))) {
    return null;
  } else if ((!(rtSig === null))) {
    return xavAirTailRetsErr(op, cn, tail(rtSig), frets);
  } else if (al_truthy(xavAirRtTaggedValNameP(cn))) {
    return xavAirTailValRetErr(("tailcall.rt to " + xavAirTyName(cn)), frets);
  } else {
    return null;
  }
}

/**
 * Normalize one trap-kind operand over every accepted spelling (bare string or symbol, `(sym k)`, `(kind k)`,
 * `(str "k")`), returning the lower-case kind string or nil.
 */
/** @returns {(string | null)} */
function xavAirTrapKindNorm(a) {
  if ((stringp(a) || symbolp(a))) {
    return xavAirId(a);
  } else if ((pairp(a) && pairp(tail(a)) && al_truthy(member(xavAirId(head(a)), ["sym", "kind", "str"])))) {
    const k = nth(1n, a);
    if ((stringp(k) || symbolp(k))) {
      return xavAirId(k);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * alien-ir-verify never accepts the compiler-internal leaf-clone bailout trap kind `leaf_bail` (in any spelling):
 * it is legal only inside a verified backend leaf clone, never in user/module AIR (ALIEN-LEAF-CABI-DESIGN 5.1).
 */
/** @param {unknown} args @returns {(string | null)} */
function xavAirLeafBailErr(args) {
  if ((pairp(args) && al_equal(xavAirTrapKindNorm(head(args)), "leaf_bail"))) {
    return "trap kind leaf_bail is reserved for compiler leaf clones";
  } else {
    return null;
  }
}

/**
 * Function attributes reserved for privileged runtime modules: alien-ir-verify checks unprivileged modules only, so
 * `noguard` and `no-tc` are each rejected unconditionally (ALIEN-LEAF-CABI-DESIGN Section 5.1).
 */
/** @param {string} fnName @returns {(string | null)} */
function xavAirFnPrivAttrErr(fnName, fnAttrs) {
  if (al_truthy(xavAirListHasIdP(fnAttrs, "noguard"))) {
    return (fnName + ": function attr noguard requires a privileged module");
  } else if (al_truthy(xavAirListHasIdP(fnAttrs, "no-tc"))) {
    return (fnName + ": function attr no-tc requires a privileged module");
  } else {
    return null;
  }
}

/**
 * Check a terminator (xa-air-v-check-term-struct): a known terminator op of the right arity, a b1 br condition, a val
 * or raw-integer switch scrutinee, val-only h.catch-ret values (the unwinder delivers them as vals), returns against
 * the function results (a var-results function may return fewer), tail-call typing, no raw ptr outside a typed
 * return, tail-call or jump position, and typed CFG edges.
 */
/** @param {readonly unknown[]} env @param {string} pfx @returns {(string | null)} */
function xavAirCheckTermTypes(term, env, pfx) {
  const op = nth(1n, term);
  const args = nth(2n, term);
  const valTy = al_at(env, 2n);
  const info = al_map_get_or(al_at(env, 0n), op, null);
  const nargs = xavListLen(args);
  const e = ((info === null) ? ("unknown AIR terminator '" + op + "'") : ((pairp(nth(3n, term)) && pairp(xavAirOrderClauses(nth(3n, term), null))) ? "ordering attributes are not valid on terminators" : (((nargs < al_at(info, 0n)) || ((al_at(info, 1n) >= 0n) && (nargs > al_at(info, 1n)))) ? ("AIR terminator '" + op + "' arity mismatch (got " + al_str(nargs) + " operands)") : (al_equal(op, "br") ? xavAirOpndInErr(xavAirNthOpnd(args, 0n), "b1", valTy, "br condition") : (al_equal(op, "switch") ? xavAirOpndInErr(xavAirNthOpnd(args, 0n), "val-or-raw-int", valTy, "switch scrutinee") : (al_equal(op, "h.catch-ret") ? xavAirOpndsInErr(args, "val", valTy, op, 0n) : (al_equal(op, "ret") ? xavAirOpndsMatchErr(args, al_at(env, 4n), valTy, "ret", 0n, al_at(env, 5n)) : ((al_equal(op, "tailcall") ||
    al_equal(op, "tailcall.u") ||
    al_equal(op, "tailcall.clo") ||
    al_equal(op, "tailcall.rt")) ? xavAirTailcallTypesErr(op, args, nth(3n, term), env) : (al_equal(op, "jump") ? null : ((al_equal(op, "trap") && (!(xavAirLeafBailErr(args) === null))) ? xavAirLeafBailErr(args) : xavAirPtrOpndsErr(op, args, args, valTy, 0n)))))))))));
  if ((!(e === null))) {
    return (pfx + e);
  } else {
    const [ok, tgts, _vs, _e] = xavAirTermInfo(term);
    if (al_truthy(ok)) {
      return xavAirEdgesTypesErr(tgts, al_at(env, 3n), null, valTy, pfx);
    } else {
      return null;
    }
  }
}

/**
 * Check every instruction, embedded block reference and terminator of every block (including unreachable blocks, so
 * dead code cannot hide privileged ops, unknown ops, arity mismatches or type violations); first error or nil.
 */
/** @param {readonly unknown[]} blks @param {readonly unknown[]} env @param {string} fnName @returns {(string | null)} */
function xavAirCheckBlksTypes(blks, env, fnName) {
  if ((blks === null)) {
    return null;
  } else {
    const blk = head(blks);
    const pfx = (fnName + "/" + nth(1n, blk) + ": ");
    const insts = nth(3n, blk);
    const irefs = xavAirPartitionInstBlkRefs(insts, null, null);
    const e1 = xavAirCheckInstsTypes(insts, env, pfx);
    return (
      al_truthy(e1)
        ? e1
        : al_or(
          xavAirEdgesTypesErr(tail(irefs), al_at(env, 3n), null, al_at(env, 2n), pfx),
          () => al_or(
            xavAirEdgesTypesErr(head(irefs), al_at(env, 3n), true, al_at(env, 2n), pfx),
            () => al_or(
              xavAirCheckTermTypes(nth(4n, blk), env, pfx),
              () => xavAirCheckBlksTypes(tail(blks), env, fnName)
            )
          )
        )
    );
  }
}

/** Check each instruction of a block in order, returning the first type-discipline violation or nil. */
/** @param {readonly unknown[]} insts @param {readonly unknown[]} env @param {string} pfx @returns {(string | null)} */
function xavAirCheckInstsTypes(insts, env, pfx) {
  if ((insts === null)) {
    return null;
  } else {
    return al_or(
      xavAirCheckInstTypes(head(insts), env, pfx),
      () => xavAirCheckInstsTypes(tail(insts), env, pfx)
    );
  }
}

/** Project the type strings out of parsed `(name . type)` parameter pairs, preserving their order. */
/** @param {XaiStrPairList} ps @param {XaiStrList} acc @returns {XaiStrList} */
function xavAirPairTys(ps, acc) {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    return xavAirPairTys(tail(ps), cons(tail(head(ps)), acc));
  }
}

/** Map every block name of a parsed function to the list of its parameter type strings. */
/** @param {readonly unknown[]} blks @param {ReadonlyMap<string, unknown>} m @returns {ReadonlyMap<string, unknown>} */
function xavAirBlkParamTys(blks, m) {
  if ((blks === null)) {
    return m;
  } else {
    const blk = head(blks);
    return xavAirBlkParamTys(tail(blks), mapPut(m, nth(1n, blk), xavAirPairTys(nth(2n, blk), null)));
  }
}

/** Parse a `(func ...)` result-type list into canonical type strings. */
/** @param {XaiStrList} acc @returns {XaiStrList} */
function xavAirResultTys(rform, acc) {
  if (pairp(rform)) {
    return xavAirResultTys(tail(rform), cons(xavAirTypeStr(head(rform)), acc));
  } else {
    return reverse(acc);
  }
}

/** @param {XaiStrList} tys @param {string} what @param {boolean} privP @returns {(string | null)} */
function xavAirSigTysErrOpts(tys, what, privP) {
  if ((tys === null)) {
    return null;
  } else if ((!al_truthy(xavAirValidTyP(head(tys))))) {
    return (what + " has invalid AIR type " + head(tys));
  } else if (((!al_truthy(privP)) && al_equal(head(tys), "ptr"))) {
    return (what + " cannot be a raw ptr (Rule P1 tracks ptrs within one function only)");
  } else {
    return xavAirSigTysErrOpts(tail(tys), what, privP);
  }
}

/**
 * Error for the first type of `tys` that is invalid or a raw `ptr` (a function boundary is no place for a derived
 * pointer: closure and runtime calls are untyped), naming the signature part `what`.
 */
/** @param {XaiStrList} tys @param {string} what @returns {(string | null)} */
function xavAirSigTysErr(tys, what) {
  return xavAirSigTysErrOpts(tys, what, null);
}

/** Error for the first block whose parameter list holds an invalid AIR type, or nil. */
/** @param {readonly unknown[]} blks @param {string} fnName @returns {(string | null)} */
function xavAirBlkParamsValidErr(blks, fnName) {
  if ((blks === null)) {
    return null;
  } else {
    const e = xavAirDstsValidErr(nth(2n, head(blks)), "block parameter");
    if ((e === null)) {
      return xavAirBlkParamsValidErr(tail(blks), fnName);
    } else {
      return (fnName + "/" + nth(1n, head(blks)) + ": " + e);
    }
  }
}

/** @param {string} fnName @param {XaiStrList} ptys @param {XaiStrList} frets @param {boolean} vrP @param {boolean} privP @returns {(string | null)} */
function xavAirFnSigErrOpts(fnName, ptys, frets, vrP, privP) {
  const e = al_or(
    xavAirSigTysErrOpts(ptys, "function parameter", privP),
    () => al_or(
      xavAirSigTysErrOpts(frets, "function result", privP),
      () => (
        (al_truthy(vrP) &&
          (!(al_equal(frets, ["val", "val", "val", "val", "val", "val", "val", "val"]))))
          ? "var-results requires eight val result slots"
          : null
      )
    )
  );
  if ((e === null)) {
    return null;
  } else {
    return (fnName + ": " + e);
  }
}

/**
 * Signature checks of one function: valid, ptr-free parameter and result types, and a var-results attribute only on
 * the eight-val result signature the multiple-value protocol pads (xa-air-v-verify-fn-opts).
 */
/** @param {string} fnName @param {XaiStrList} ptys @param {XaiStrList} frets @param {boolean} vrP @returns {(string | null)} */
function xavAirFnSigErr(fnName, ptys, frets, vrP) {
  return xavAirFnSigErrOpts(fnName, ptys, frets, vrP, null);
}

/** Collect each module function's `(param-types . result-types)` signature, rejecting duplicate function names. */
/** @param {readonly unknown[]} fns @param {ReadonlyMap<string, unknown>} m @returns {[boolean, ReadonlyMap<string, unknown>, (string | null)]} */
function xavAirCollectSigs(fns, m) {
  if ((fns === null)) {
    return [true, m, null];
  } else {
    const f = head(fns);
    const nm = xavAirId(nth(1n, f));
    if ((nm === null)) {
      return xavAirCollectSigs(tail(fns), m);
    } else if (m.has(nm)) {
      return [null, m, ("duplicate AIR function '" + nm + "'")];
    } else {
      const [ok, ps, _e] = ((nth(2n, f) === null) ? [true, null, null] : xavAirParseParamsLoop(nth(2n, f), null));
      if ((ok === null)) {
        return xavAirCollectSigs(tail(fns), m);
      } else {
        return xavAirCollectSigs(tail(fns), mapPut(m, nm, cons(xavAirPairTys(ps, null), xavAirResultTys(nth(4n, f), null))));
      }
    }
  }
}

/** Does any module-level `(attrs ...)` item of an air-module carry the `privileged` attribute (runtime modules only)? */
/** @returns {boolean} */
function xavAirModPrivilegedP(modForm) {
  return xavAirItemsPrivilegedP(tail(tail(modForm)));
}

/** Scan module items for an `(attrs ... privileged ...)` item. */
/** @returns {boolean} */
function xavAirItemsPrivilegedP(items) {
  if ((!pairp(items))) {
    return null;
  } else if ((pairp(head(items)) &&
    al_equal(xavAirId(head(head(items))), "attrs") &&
    al_truthy(xavAirListHasIdP(tail(head(items)), "privileged")))) {
    return true;
  } else {
    return xavAirItemsPrivilegedP(tail(items));
  }
}

/** Verify a single parsed AIR (func ...) form; `menv` is (vec op-map sig-map builtin-clo-set) for the type-discipline pass. */
/** @param {XaiStrSet} fnEffMap @param {readonly unknown[]} menv */
function xavAirVerifyFnForm(fform, fnEffMap, menv) {
  if ((!(pairp(fform) &&
    al_equal(xavAirId(head(fform)), "func") &&
    pairp(tail(fform)) &&
    pairp(tail(tail(fform))) &&
    pairp(tail(tail(tail(fform)))) &&
    pairp(tail(tail(tail(tail(fform))))) &&
    pairp(tail(tail(tail(tail(tail(fform))))))))) {
    return [null, "malformed (func ...) form"];
  } else {
    const fnName = xavAirId(nth(1n, fform));
    const pform = nth(2n, fform);
    const arr = xavAirId(nth(3n, fform));
    const body0 = tail(tail(tail(tail(tail(fform)))));
    if ((fnName === null)) {
      return [null, "invalid AIR function name"];
    } else if ((!(al_equal(arr, "->")))) {
      return [null, (fnName + ": expected '->' in func signature")];
    } else {
      const [okFp, fparams, errFp] = ((pform === null) ? [true, null, null] : xavAirParseParamsLoop(pform, null));
      if ((okFp === null)) {
        return [null, (fnName + ": " + errFp)];
      } else {
        const bforms = (
          (pairp(body0) && pairp(head(body0)) && al_equal(xavAirId(head(head(body0))), "attrs"))
            ? tail(body0)
            : body0
        );
        const [okBs, blks, b2i, b2a, b2h, errBs] = xavAirParseBlocksLoop(bforms, 0n, null, new Map(), new Map(), new Map(), fnName);
        if ((okBs === null)) {
          return [null, errBs];
        } else if ((!((nth(2n, head(blks)) === null) || al_equal(nth(2n, head(blks)), fparams)))) {
          return [null, (fnName + ": entry block parameters must be empty or mirror the function parameters")];
        } else {
          const [okCfg, succsM, predsM, errCfg] = xavAirBuildCfgLoop(blks, b2i, b2a, b2h, fnName, new Map(), new Map());
          if ((okCfg === null)) {
            return [null, errCfg];
          } else {
            const fpM = xavAirP1AddParamPtrsAll(fparams, new Map());
            const initDb = xavAirInitFpMap(fparams, 0n, new Map());
            const initDp = xavAirInitFpMap(fparams, -1n, new Map());
            const initVt = xavAirInitFpTy(fparams, new Map());
            const [okD, defBlk, defPos, valTy, errD] = xavAirCollectAllDefs(blks, fpM, initDb, initDp, initVt, fnName);
            if ((okD === null)) {
              return [null, errD];
            } else {
              const [rpo, reach] = xavAirRpoLoop([cons(0n, al_map_get_or(succsM, 0n, null))], succsM, mapPut(new Map(), 0n, true), null);
              const dom0 = xavAirInitDomLoop(rpo, reach, new Map());
              const maxIt = al_wrap((al_wrap((4n * xavListLen(rpo))) + 64n));
              const [okDom, domM, domConvErr] = xavAirDomFixpt(rpo, reach, predsM, dom0, maxIt, fnName);
              if ((okDom === null)) {
                return [null, domConvErr];
              } else {
                const domErr = xavAirCheckAllDom(blks, reach, domM, defBlk, defPos, fnName);
                const frets = xavAirResultTys(nth(4n, fform), null);
                const fnAttrs = (
                  (pairp(body0) && pairp(head(body0)) && al_equal(xavAirId(head(head(body0))), "attrs"))
                    ? tail(head(body0))
                    : null
                );
                const vrP = xavAirListHasIdP(fnAttrs, "var-results");
                const fnFfiP = xavAirFnHasFfiCapP(fnAttrs);
                const privP = ((al_len(menv) > 3n) ? al_at(menv, 3n) : null);
                const noTcP = (al_truthy(privP) ? xavAirListHasIdP(fnAttrs, "no-tc") : null);
                const tenv = [
                  al_at(menv, 0n),
                  al_at(menv, 1n),
                  valTy,
                  xavAirBlkParamTys(blks, new Map()),
                  frets,
                  vrP,
                  al_at(menv, 2n),
                  fnFfiP,
                  privP
                ];
                const tyErr = (
                  (domErr === null)
                    ? al_or(
                      (al_truthy(privP) ? null : xavAirFnPrivAttrErr(fnName, fnAttrs)),
                      () => al_or(
                        xavAirFnSigErrOpts(fnName, xavAirPairTys(fparams, null), frets, vrP, privP),
                        () => al_or(xavAirBlkParamsValidErr(blks, fnName), () => xavAirCheckBlksTypes(blks, tenv, fnName))
                      )
                    )
                    : null
                );
                if ((!(domErr === null))) {
                  return [null, domErr];
                } else if ((!(tyErr === null))) {
                  return [null, tyErr];
                } else if (al_truthy(noTcP)) {
                  return [true, "OK"];
                } else {
                  const nptrs = xavAirCountPtrVals(valTy);
                  if ((nptrs === 0n)) {
                    return [true, "OK"];
                  } else {
                    const blkM = xavAirIndexBlksM(blks, new Map());
                    const eDefd = xavAirP1AddParamPtrs(fparams, new Map());
                    const in0 = mapPut(new Map(), 0n, [eDefd, new Map(), new Map()]);
                    const p1Steps = xavAirP1StepBound(xavListLen(blks), nptrs);
                    const p1Err = xavAirP1WlLoop([0n], blkM, b2i, fnEffMap, in0, fnName, p1Steps);
                    if ((!(p1Err === null))) {
                      return [null, p1Err];
                    } else {
                      return [true, "OK"];
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
  }
}

/** Mark every parameter name in `ps` in a lookup set (used to identify entry function parameters). */
/** @param {XaiStrPairList} ps @param {XaiStrSet} m @returns {XaiStrSet} */
function xavAirP1AddParamPtrsAll(ps, m) {
  return xavListFold(
    ((acc, p) => {
      return mapPut(acc, head(p), true);
    }),
    m,
    ps
  );
}

/** Initialize an SSA metadata map (`def-blk` or `def-pos`) with a uniform value `val` for all function parameters. */
/** @template K, A, V @param {readonly [K, A][]} ps @param {V} val @param {ReadonlyMap<K, V>} m @returns {ReadonlyMap<K, V>} */
function xavAirInitFpMap(ps, val, m) {
  return xavListFold(
    ((acc, p) => {
      return mapPut(acc, head(p), val);
    }),
    m,
    ps
  );
}

/** Seed the SSA value-type map with the declared types of all function parameters. */
/** @param {XaiStrPairList} ps @param {XaiStrStrMap} m @returns {XaiStrStrMap} */
function xavAirInitFpTy(ps, m) {
  return xavListFold(
    ((acc, p) => {
      return mapPut(acc, head(p), tail(p));
    }),
    m,
    ps
  );
}

/** Collect function effect summary map (fname -> alloc/move/hp-p) and list of func forms, rejecting dotted tails. */
/** @param {unknown} items @param {readonly unknown[]} fns @param {XaiStrSet} fnEffMap @returns {[boolean, readonly unknown[], XaiStrSet, (string | null)]} */
function xavAirScanModItems(items, fns, fnEffMap) {
  if ((items === null)) {
    return [true, reverse(fns), fnEffMap, null];
  } else if ((!pairp(items))) {
    return [null, null, fnEffMap, "malformed air-module item list (dotted tail)"];
  } else {
    const it = head(items);
    if ((pairp(it) && al_equal(xavAirId(head(it)), "func"))) {
      if ((xavListLen(it) < 6n)) {
        return [null, null, fnEffMap, "malformed (func ...) form"];
      } else {
        const fnName = xavAirId(nth(1n, it));
        const body0 = tail(tail(tail(tail(tail(it)))));
        const hasAttrs = (pairp(body0) && (pairp(head(body0)) && al_equal(xavAirId(head(head(body0))), "attrs")));
        if ((fnName === null)) {
          return [null, null, fnEffMap, "invalid AIR function name"];
        } else if (fnEffMap.has(fnName)) {
          return [null, null, fnEffMap, ("duplicate AIR function name: " + fnName)];
        } else if ((al_truthy(hasAttrs) &&
          ((xavListLen(head(body0)) < 1n) || (!al_truthy(xavAirClausesProperP(tail(head(body0)))))))) {
          return [null, null, fnEffMap, "malformed function (attrs ...) form"];
        } else {
          const allocP = (al_truthy(hasAttrs) ? xavAirFnHasAllocEffP(tail(head(body0))) : null);
          return xavAirScanModItems(tail(items), cons(it, fns), mapPut(fnEffMap, fnName, allocP));
        }
      }
    } else if ((pairp(it) && (al_equal(xavAirId(head(it)), "attrs") || al_equal(xavAirId(head(it)), "data")))) {
      return xavAirScanModItems(tail(items), fns, fnEffMap);
    } else {
      return [null, null, fnEffMap, ("unknown air-module item: " + xavTrunc(formatSexp(it), 80n))];
    }
  }
}

/** Verify every AIR `(func ...)` form in a module against `fn-eff-map`, stopping on the first failure and counting verified functions. */
/** @param {readonly unknown[]} fns @param {XaiStrSet} fnEffMap @param {bigint} cnt @param {readonly unknown[]} menv @returns {[boolean, string, bigint]} */
function xavAirVerifyFnsLoop(fns, fnEffMap, cnt, menv) {
  if ((fns === null)) {
    return [true, "OK", cnt];
  } else {
    const [ok, err] = xavAirVerifyFnForm(head(fns), fnEffMap, menv);
    if ((ok === null)) {
      return [null, err, cnt];
    } else {
      return xavAirVerifyFnsLoop(tail(fns), fnEffMap, al_wrap((cnt + 1n)), menv);
    }
  }
}

/**
 * The effect pass only needs to parse operands and clauses for calls that may or may not safepoint.
 * The later structural pass still parses and validates every statement, including faulting shapes here.
 */
/** @param {XaiStrSet} fnEffMap @returns {boolean} */
function xavAirEffRawInstSpP(form, fnEffMap) {
  if ((!pairp(form))) {
    return null;
  } else {
    const head_2 = xavAirId(head(form));
    const rhs = (al_equal(head_2, "=") ? nth(2n, form) : null);
    const op = (al_equal(head_2, "=") ? (pairp(rhs) ? xavAirId(head(rhs)) : null) : head_2);
    if ((op === null)) {
      return null;
    } else if (al_truthy(xavAirOpAlwaysSpP(op))) {
      return true;
    } else if ((al_equal(op, "call") || al_equal(op, "call.u") || al_equal(op, "call.rt"))) {
      const [ok, ins, _e] = xavAirParseInst(form);
      return (al_truthy(ok) ? xavAirInstIsSafepointP(ins, fnEffMap) : null);
    } else if ((al_equal(op, "tailcall") || al_equal(op, "tailcall.u") || al_equal(op, "tailcall.rt"))) {
      const [ok, ins, _e] = xavAirParseInst(form);
      return (al_truthy(ok) ? xavAirTermIsSafepointP(ins, fnEffMap) : null);
    } else {
      return null;
    }
  }
}

/** Scan a block's raw statements to detect whether any instruction or terminator may reach a GC safepoint under `fn-eff-map`. */
/** @param {unknown} stmts @param {XaiStrSet} fnEffMap @returns {boolean} */
function xavAirEffScanStmts(stmts, fnEffMap) {
  if ((!pairp(stmts))) {
    return null;
  } else if (al_truthy(xavAirEffRawInstSpP(head(stmts), fnEffMap))) {
    return true;
  } else {
    return xavAirEffScanStmts(tail(stmts), fnEffMap);
  }
}

/** Scan all `(block ...)` forms of a function to test whether its body contains any direct or transitive safepoint. */
/** @param {unknown} blks @param {XaiStrSet} fnEffMap @returns {boolean} */
function xavAirEffScanBlks(blks, fnEffMap) {
  if ((!pairp(blks))) {
    return null;
  } else if ((pairp(head(blks)) &&
    al_equal(xavAirId(head(head(blks))), "block") &&
    (xavListLen(head(blks)) >= 4n) &&
    al_truthy(xavAirEffScanStmts(tail(tail(tail(head(blks)))), fnEffMap)))) {
    return true;
  } else {
    return xavAirEffScanBlks(tail(blks), fnEffMap);
  }
}

/** Skip optional function `(attrs ...)` and check whether an AIR function's body can trigger a safepoint under the current effect map. */
/** @param {XaiStrSet} fnEffMap @returns {boolean} */
function xavAirEffFnBodySpP(fnForm, fnEffMap) {
  if ((!(pairp(fnForm) && (xavListLen(fnForm) >= 6n)))) {
    return null;
  } else {
    const body0 = tail(tail(tail(tail(tail(fnForm)))));
    const blks = (
      (pairp(body0) && pairp(head(body0)) && al_equal(xavAirId(head(head(body0))), "attrs"))
        ? tail(body0)
        : body0
    );
    return xavAirEffScanBlks(blks, fnEffMap);
  }
}

/** Run one monotone pass marking AIR functions as safepointing whenever their bodies call an already-marked callee or allocating op. */
/** @param {readonly unknown[]} fns @param {XaiStrSet} fnEffMap @param {boolean} changed */
function xavAirEffPass(fns, fnEffMap, changed) {
  if ((fns === null)) {
    return [fnEffMap, changed];
  } else {
    const fnForm = head(fns);
    const fname = xavAirId(nth(1n, fnForm));
    if (((fname === null) || al_truthy(al_map_get_or(fnEffMap, fname, null)))) {
      return xavAirEffPass(tail(fns), fnEffMap, changed);
    } else if (al_truthy(xavAirEffFnBodySpP(fnForm, fnEffMap))) {
      return xavAirEffPass(tail(fns), mapPut(fnEffMap, fname, true), true);
    } else {
      return xavAirEffPass(tail(fns), fnEffMap, changed);
    }
  }
}

/** Compute the transitive safepoint effect closure across all functions in an AIR module so callees cannot lie about `nogc`/purity. */
/** @param {readonly unknown[]} fns @param {XaiStrSet} fnEffMap @param {bigint} iters */
function xavAirEffFixpt(fns, fnEffMap, iters) {
  if ((iters <= 0n)) {
    return [null, fnEffMap, "AIR transitive safepoint effect closure did not converge"];
  } else {
    const [m2, ch] = xavAirEffPass(fns, fnEffMap, null);
    if ((ch === null)) {
      return [true, m2, null];
    } else {
      return xavAirEffFixpt(fns, m2, al_wrap((iters - 1n)));
    }
  }
}

/**
 * Verify a parsed (air-module ...) S-expression. Like xa-air-verify-str, only unprivileged modules verify: a module
 * declaring the `privileged` attribute could otherwise use raw pointer ops the type discipline never admits.
 */
function xavAirVerifyMod(modForm) {
  return xavAirVerifyModOpts(modForm, null);
}

/**
 * Verify a parsed (air-module ...) S-expression; `allow-empty` accepts zero functions and `allow-priv` (strictly
 * opt-in for `--ct-rt` runtime audits) admits privileged runtime modules while enforcing all CFG/SSA/typing checks.
 */
/** @param {boolean} allowEmpty @param {boolean} allowPriv */
function xavAirVerifyModEx(modForm, allowEmpty, allowPriv) {
  if (((!pairp(modForm)) ||
    (!(al_equal(xavAirId(head(modForm)), "air-module"))) ||
    (xavListLen(modForm) < 2n))) {
    return [null, "expected (air-module <name> ...)", 0n];
  } else {
    const [okS, fns, fnEff0, errS] = xavAirScanModItems(tail(tail(modForm)), null, new Map());
    if ((okS === null)) {
      return [null, errS, 0n];
    } else if (((!al_truthy(allowPriv)) && al_truthy(xavAirModPrivilegedP(modForm)))) {
      return [null, "air-module declares the privileged attr: alien-ir-verify checks unprivileged modules only", 0n];
    } else if (((fns === null) && al_truthy(allowEmpty))) {
      return [true, "OK", 0n];
    } else if ((fns === null)) {
      return [null, "air-module contains zero functions", 0n];
    } else {
      const [okE, fnEffMap, errE] = xavAirEffFixpt(fns, fnEff0, al_wrap((xavListLen(fns) + 4n)));
      if ((okE === null)) {
        return [null, errE, 0n];
      } else {
        const [okG, sigm, errG] = xavAirCollectSigs(fns, new Map());
        if ((okG === null)) {
          return [null, errG, 0n];
        } else {
          const [okF, msgF, nf] = xavAirVerifyFnsLoop(fns, fnEffMap, 0n, [
  xavAirBuildOpMap(xavAirOpRows(), new Map()),
  sigm,
  xavAirBuildStrSet(xavAirBuiltinCloNames(), new Map()),
  allowPriv
]);
          if ((okF === null)) {
            return [null, msgF, nf];
          } else if (al_truthy(allowPriv)) {
            return [true, "OK", nf];
          } else {
            const [okA, msgA] = xavT2CheckAirAbiMod(modForm);
            if ((okA === null)) {
              return [null, msgA, nf];
            } else {
              return [true, "OK", nf];
            }
          }
        }
      }
    }
  }
}

/**
 * Verify a parsed (air-module ...) S-expression; `allow-empty` accepts a well-formed module with zero functions (a
 * macro-only source whose dump has no MIR either, so nothing is left unverified) instead of rejecting it.
 */
/** @param {boolean} allowEmpty */
function xavAirVerifyModOpts(modForm, allowEmpty) {
  return xavAirVerifyModEx(modForm, allowEmpty, null);
}

