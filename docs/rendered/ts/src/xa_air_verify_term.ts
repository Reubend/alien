// [Alien pure view (ts) | 4 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x: any): string => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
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
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Verifies ret operand count and types against the function's return signature (honoring var-results). */
export function xaAirVCheckRetTypes(targs: unknown, rets: unknown, varResults: unknown, idx: unknown, fnName: unknown, blkName: unknown, src: unknown, valtbl: unknown, errs: unknown): unknown {
  if (((targs === null) && (al_truthy(varResults) || (rets === null)))) {
    return errs;
  } else if (((targs === null) || (rets === null))) {
    return xaAirVPushErr(errs, fnName, blkName, src, "Return operand count does not match function signature");
  } else {
    const aty = xaAirVOpType(head(targs), valtbl);
    const rty = head(rets);
    const e1 = (
      ((aty === null) ||
        (rty === null) ||
        (!al_truthy(xaAirTypeValidP(rty))) ||
        al_truthy(xaAirTypeEqP(aty, rty)))
        ? (
          ((aty === null) && (!(al_eq(xaAirVOpTag(head(targs)), sym("var")))))
            ? xaAirVPushErr(
              errs,
              fnName,
              blkName,
              src,
              xaCat4("Invalid ret operand #", al_str(idx), " for expected type ", formatSexp(rty))
            )
            : errs
        )
        : xaAirVPushErr(
          errs,
          fnName,
          blkName,
          src,
          xaCat4(
            "Return type mismatch at #",
            al_str(idx),
            ": expected ",
            xaCat3(formatSexp(rty), ", got ", formatSexp(aty))
          )
        )
    );
    return xaAirVCheckRetTypes(tail(targs), tail(rets), varResults, al_wrap((idx + 1n)), fnName, blkName, src, valtbl, e1);
  }
}

/**
 * Normalize a trap terminator kind operand exactly as every accepted spelling reads (`imm-kind`, `imm-sym`,
 * `imm-str`, or a bare string/symbol), returning the kind string or nil.
 */
export function xaAirVTrapKindNorm(a0: unknown): unknown {
  const tag = xaAirVOpTag(a0);
  if ((al_eq(tag, sym("imm-kind")) || al_eq(tag, sym("imm-sym")) || al_eq(tag, sym("imm-str")))) {
    return al_str(xaAirVOpArg1(a0));
  } else if ((stringp(a0) || symbolp(a0))) {
    return al_str(a0);
  } else {
    return null;
  }
}

/**
 * Verifies that a trap terminator supplies a recognized AIR runtime trap kind. The internal leaf-clone bailout kind
 * `"leaf_bail"` (normalized over every accepted spelling) is accepted ONLY when `allow-leaf-bail-p` is `t` (the
 * unprivileged leaf-clone entry `xa-air-v-verify-fn-opts2`), and then only with zero extra operands.
 */
export function xaAirVCheckTrapTerm(targs: unknown, fnName: unknown, blkName: unknown, src: unknown, allowLeafBailP: unknown, errs: unknown): unknown {
  if ((targs === null)) {
    return xaAirVPushErr(errs, fnName, blkName, src, "trap terminator missing kind operand");
  } else {
    const a0 = head(targs);
    const k = xaAirVTrapKindNorm(a0);
    if ((al_equal(k, "leaf_bail") && (!al_truthy(allowLeafBailP)))) {
      return xaAirVPushErr(
        errs,
        fnName,
        blkName,
        src,
        "Trap kind leaf_bail is reserved for verified leaf clones"
      );
    } else if (al_equal(k, "leaf_bail")) {
      if ((tail(targs) === null)) {
        return errs;
      } else {
        return xaAirVPushErr(errs, fnName, blkName, src, "Trap kind leaf_bail takes no extra operands");
      }
    } else if (((k === null) || (xaAirTrapValidP(k) === null))) {
      return xaAirVPushErr(errs, fnName, blkName, src, ("Invalid trap kind " + formatSexp(a0)));
    } else {
      return errs;
    }
  }
}

/** Verifies that a switch terminator has unique arm keys and ends with a default blk-ref. */
export function xaAirVCheckSwitchArms(rest: unknown, seenKeys: unknown, fnName: unknown, blkName: unknown, src: unknown, errs: unknown): unknown {
  if ((rest === null)) {
    return xaAirVPushErr(errs, fnName, blkName, src, "switch missing default blk-ref");
  } else if ((tail(rest) === null)) {
    if (al_eq(xaAirVOpTag(head(rest)), sym("blk-ref"))) {
      return errs;
    } else {
      return xaAirVPushErr(errs, fnName, blkName, src, "switch final arg must be default blk-ref");
    }
  } else {
    const a = head(rest);
    if ((!(al_eq(xaAirVOpTag(a), sym("sw-arm"))))) {
      return xaAirVPushErr(errs, fnName, blkName, src, "switch arm must be sw-arm");
    } else {
      const k = xaAirVOpArg1(a);
      if (al_truthy(xaSbHasP(k, seenKeys))) {
        return xaAirVCheckSwitchArms(tail(rest), seenKeys, fnName, blkName, src, xaAirVPushErr(errs, fnName, blkName, src, ("Duplicate switch arm key " + formatSexp(k))));
      } else {
        return xaAirVCheckSwitchArms(tail(rest), xaSbPut(k, true, seenKeys), fnName, blkName, src, errs);
      }
    }
  }
}

