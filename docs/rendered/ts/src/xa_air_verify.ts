// [Alien pure view (ts) | 126 fns, 0 structs | 0 effectful]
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
function al_sub(s: any, i: any, j: any): any { // sub: byte-string slice. APPROXIMATE: a cut inside a multi-byte character decodes to U+FFFD (JS strings cannot hold raw bytes)
  if (typeof s !== "string") return s.slice(al_idx(i), al_idx(j));
  return new TextDecoder().decode(al_bytes(s).slice(al_idx(i), al_idx(j)));
}
function al_vec_ref(v: any, i: any): any { // negative i counts from the end; out of range is an error
  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= v.length) throw new Error("Index out of bounds");
  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
function al_mod(a: any, b: any): any { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Validates every refinement fact in a list against xa-air-fact-valid-p, recording verifier errors. */
export function xaAirVCheckFactsList(facts: unknown, fnName: unknown, blkName: unknown, src: unknown, ctx: unknown, errs: unknown): unknown {
  if ((facts === null)) {
    return errs;
  } else {
    const f = head(facts);
    if (al_truthy(xaAirFactValidP(f))) {
      return xaAirVCheckFactsList(tail(facts), fnName, blkName, src, ctx, errs);
    } else {
      return xaAirVCheckFactsList(tail(facts), fnName, blkName, src, ctx, xaAirVPushErr(errs, fnName, blkName, src, xaCat4("Invalid fact ", formatSexp(f), " on ", ctx)));
    }
  }
}

/** Validates function parameter uniqueness, types, and facts, rejecting imported young or unique facts. */
export function xaAirVCheckFnParams(params: unknown, seen: unknown, fnName: unknown, errs: unknown): unknown {
  if ((params === null)) {
    return errs;
  } else {
    const p = head(params);
    const nm = xaAirVParamName(p);
    const ty = xaAirVParamType(p);
    const facts = xaAirVParamFacts(p);
    const e0 = (
      (!(al_truthy(xaSbHasP(nm, seen))))
        ? errs
        : xaAirVPushErr(errs, fnName, null, null, ("Duplicate function param " + al_str(nm)))
    );
    const e1 = (
      al_truthy(xaAirTypeValidP(ty))
        ? e0
        : xaAirVPushErr(
          e0,
          fnName,
          null,
          null,
          xaCat4("Invalid type on function param ", al_str(nm), ": ", formatSexp(ty))
        )
    );
    const e2 = xaAirVCheckFactsList(facts, fnName, null, null, ("function param " + al_str(nm)), e1);
    const e3 = (
      al_truthy(xaAirVHasFactP(facts, "young"))
        ? xaAirVPushErr(
          e2,
          fnName,
          null,
          null,
          ("Function param " + (al_str(nm) + " cannot carry imported young fact"))
        )
        : e2
    );
    const e4 = (
      al_truthy(xaAirVHasFactP(facts, "unique"))
        ? xaAirVPushErr(
          e3,
          fnName,
          null,
          null,
          ("Function param " + (al_str(nm) + " cannot carry imported unique fact"))
        )
        : e3
    );
    return xaAirVCheckFnParams(tail(params), xaSbPut(nm, true, seen), fnName, e4);
  }
}

/** Validates that every declared return type in a function signature is a well-formed AIR type. */
export function xaAirVCheckFnRets(rets: unknown, idx: unknown, fnName: unknown, errs: unknown): unknown {
  if ((rets === null)) {
    return errs;
  } else {
    const ty = head(rets);
    const e1 = (
      al_truthy(xaAirTypeValidP(ty))
        ? errs
        : xaAirVPushErr(
          errs,
          fnName,
          null,
          null,
          xaCat4("Invalid return type #", al_str(idx), ": ", formatSexp(ty))
        )
    );
    return xaAirVCheckFnRets(tail(rets), al_wrap((idx + 1n)), fnName, e1);
  }
}

/** Checks whether every refinement fact in the first list is structurally present in the second. */
export function xaAirVFactSetEqLoop(fs: unknown, other: unknown): unknown {
  if ((fs === null)) {
    return true;
  } else if (al_truthy(xaAirVInListP(head(fs), other))) {
    return xaAirVFactSetEqLoop(tail(fs), other);
  } else {
    return null;
  }
}

/** Tests order-independent set equality between two refinement fact lists. */
export function xaAirVFactsEqP(f1: unknown, f2: unknown): unknown {
  return (al_truthy(xaAirVFactSetEqLoop(f1, f2)) ? xaAirVFactSetEqLoop(f2, f1) : null);
}

/** Verifies that the entry block's parameters match the function signature in count, names, types, and facts. */
export function xaAirVCheckEntryParamsLoop(fparams: unknown, eparams: unknown, idx: unknown, fnName: unknown, blkName: unknown, errs: unknown): unknown {
  if (((fparams === null) && (eparams === null))) {
    return errs;
  } else if (((fparams === null) || (eparams === null))) {
    return xaAirVPushErr(
      errs,
      fnName,
      blkName,
      null,
      "Entry block parameter count does not match function parameter count"
    );
  } else {
    const fp = head(fparams);
    const ep = head(eparams);
    const fnm = xaAirVParamName(fp);
    const fty = xaAirVParamType(fp);
    const ffacts = xaAirVParamFacts(fp);
    const enm = xaAirVParamName(ep);
    const ety = xaAirVParamType(ep);
    const efacts = xaAirVParamFacts(ep);
    const e1 = (
      al_equal(fnm, enm)
        ? errs
        : xaAirVPushErr(
          errs,
          fnName,
          blkName,
          null,
          xaCat4(
            "Entry block param #",
            al_str(idx),
            " name ",
            xaCat3(al_str(enm), " does not match function param ", al_str(fnm))
          )
        )
    );
    const e2 = (
      (al_truthy(xaAirTypeValidP(fty)) &&
        al_truthy(xaAirTypeValidP(ety)) &&
        al_truthy(xaAirTypeEqP(fty, ety)))
        ? e1
        : xaAirVPushErr(
          e1,
          fnName,
          blkName,
          null,
          xaCat4(
            "Entry block param ",
            al_str(enm),
            " type ",
            xaCat3(formatSexp(ety), " does not match function param type ", formatSexp(fty))
          )
        )
    );
    const e3 = (
      al_truthy(xaAirVFactsEqP(ffacts, efacts))
        ? e2
        : xaAirVPushErr(
          e2,
          fnName,
          blkName,
          null,
          ("Entry block param " + (al_str(enm) + " facts do not match function param facts"))
        )
    );
    return xaAirVCheckEntryParamsLoop(tail(fparams), tail(eparams), al_wrap((idx + 1n)), fnName, blkName, e3);
  }
}

/** Verifies that every valtbl entry has a valid type, valid facts, and a live defining site in the CFG. */
export function xaAirVCheckValtblEntries(vnames: unknown, valtbl: unknown, seenDefs: unknown, fnName: unknown, errs: unknown): unknown {
  if ((vnames === null)) {
    return errs;
  } else {
    const vn = head(vnames);
    const e = xaAirVValEntry(vn, valtbl);
    if ((e === null)) {
      return xaAirVCheckValtblEntries(tail(vnames), valtbl, seenDefs, fnName, xaAirVPushErr(errs, fnName, null, null, ("Missing valtbl entry for " + al_str(vn))));
    } else {
      const ty = nth(1n, e);
      const facts = nth(2n, e);
      const e1 = (
        al_truthy(xaAirTypeValidP(ty))
          ? errs
          : xaAirVPushErr(
            errs,
            fnName,
            null,
            null,
            xaCat4("Invalid valtbl type for ", al_str(vn), ": ", formatSexp(ty))
          )
      );
      const e2 = xaAirVCheckFactsList(facts, fnName, null, null, ("value " + al_str(vn)), e1);
      const e3 = (
        (!(al_truthy(xaSbHasP(vn, seenDefs))))
          ? xaAirVPushErr(e2, fnName, null, null, ("Orphan valtbl entry without defining site: " + al_str(vn)))
          : e2
      );
      return xaAirVCheckValtblEntries(tail(vnames), valtbl, seenDefs, fnName, e3);
    }
  }
}

/** Checks block-argument arity and type compatibility along a CFG edge into a target block. */
export function xaAirVCheckEdgeArgs(argOps: unknown, bparams: unknown, idx: unknown, bname: unknown, blocks: unknown, blkidx: unknown, valtbl: unknown, fnName: unknown, blkName: unknown, src: unknown, errs: unknown): unknown {
  if (((argOps === null) && (bparams === null))) {
    return errs;
  } else if (((argOps === null) || (bparams === null))) {
    return xaAirVPushErr(
      errs,
      fnName,
      blkName,
      src,
      xaCat4(
        "Block-param arity mismatch on edge to block ",
        al_str(bname),
        xaCat3(" (got ", al_str(al_wrap((idx + xaListLen(argOps)))), ", expected "),
        (al_str(al_wrap((idx + xaListLen(bparams)))) + ")")
      )
    );
  } else {
    const aop = head(argOps);
    const bp = head(bparams);
    const pty = xaAirVParamType(bp);
    const aty = xaAirVOpType(aop, valtbl);
    const e1 = (
      ((aty === null) ||
        (pty === null) ||
        (!al_truthy(xaAirTypeValidP(pty))) ||
        al_truthy(xaAirTypeEqP(aty, pty)))
        ? (
          ((aty === null) && (!(al_eq(xaAirVOpTag(aop), sym("var")))))
            ? xaAirVPushErr(
              errs,
              fnName,
              blkName,
              src,
              xaCat4(
                "Invalid operand on edge to ",
                al_str(bname),
                (" param " + al_str(xaAirVParamName(bp))),
                (" for expected type " + formatSexp(pty))
              )
            )
            : errs
        )
        : xaAirVPushErr(
          errs,
          fnName,
          blkName,
          src,
          xaCat4(
            "Block-param type mismatch on edge to ",
            al_str(bname),
            xaCat3(" param ", al_str(xaAirVParamName(bp)), ": expected "),
            xaCat3(formatSexp(pty), ", got ", formatSexp(aty))
          )
        )
    );
    return xaAirVCheckEdgeArgs(tail(argOps), tail(bparams), al_wrap((idx + 1n)), bname, blocks, blkidx, valtbl, fnName, blkName, src, e1);
  }
}

/** Tests whether every parameter of a block has type val (required for omitted-arg catch handlers). */
export function xaAirVAllValParamsP(bparams: unknown): unknown {
  if ((bparams === null)) {
    return true;
  } else if (al_equal(xaAirVParamType(head(bparams)), "val")) {
    return xaAirVAllValParamsP(tail(bparams));
  } else {
    return null;
  }
}

/** Verifies that a block reference names an existing block and satisfies handler or normal edge-arg rules. */
export function xaAirVCheckBlkref(bname: unknown, argOps: unknown, blocks: unknown, blkidx: unknown, valtbl: unknown, fnName: unknown, blkName: unknown, src: unknown, allowHandlerOmitP: unknown, errs: unknown): unknown {
  const tid = xaSbGetVal(bname, blkidx);
  if ((tid === null)) {
    return xaAirVPushErr(errs, fnName, blkName, src, ("Unknown target block " + al_str(bname)));
  } else {
    const tblk = xaAirVBlkAt(blocks, tid);
    const bparams = xaAirBlkParams(tblk);
    const isHnd = xaAirVHasAttrP(xaAirBlkAttrs(tblk), "handler");
    if (al_truthy(allowHandlerOmitP)) {
      if ((!al_truthy(isHnd))) {
        return xaAirVPushErr(
          errs,
          fnName,
          blkName,
          src,
          ("h.catch.enter target block must carry (attrs handler): " + al_str(bname))
        );
      } else if (((argOps === null) && al_truthy(xaAirVAllValParamsP(bparams)))) {
        return errs;
      } else {
        return xaAirVCheckEdgeArgs(argOps, bparams, 0n, bname, blocks, blkidx, valtbl, fnName, blkName, src, errs);
      }
    } else {
      return xaAirVCheckEdgeArgs(argOps, bparams, 0n, bname, blocks, blkidx, valtbl, fnName, blkName, src, errs);
    }
  }
}

/** Recursively validates all operands in an instruction or terminator (vars, types, facts, data, block refs). */
export function xaAirVCheckOpList(ops: unknown, blocks: unknown, blkidx: unknown, valtbl: unknown, dataMap: unknown, fnName: unknown, blkName: unknown, src: unknown, allowHandlerOmitP: unknown, errs: unknown): unknown {
  if ((ops === null)) {
    return errs;
  } else {
    const op = head(ops);
    const tag = xaAirVOpTag(op);
    if (al_eq(tag, sym("var"))) {
      const vn = xaAirVOpArg1(op);
      if ((!(al_truthy(xaSbHasP(vn, valtbl))))) {
        return xaAirVCheckOpList(tail(ops), blocks, blkidx, valtbl, dataMap, fnName, blkName, src, allowHandlerOmitP, xaAirVPushErr(errs, fnName, blkName, src, ("Undefined variable " + al_str(vn))));
      } else {
        return xaAirVCheckOpList(tail(ops), blocks, blkidx, valtbl, dataMap, fnName, blkName, src, allowHandlerOmitP, errs);
      }
    } else if (al_eq(tag, sym("imm-type"))) {
      const ty = xaAirVOpArg1(op);
      if ((xaAirTypeValidP(ty) === null)) {
        return xaAirVCheckOpList(tail(ops), blocks, blkidx, valtbl, dataMap, fnName, blkName, src, allowHandlerOmitP, xaAirVPushErr(errs, fnName, blkName, src, ("Invalid imm-type " + formatSexp(ty))));
      } else {
        return xaAirVCheckOpList(tail(ops), blocks, blkidx, valtbl, dataMap, fnName, blkName, src, allowHandlerOmitP, errs);
      }
    } else if (al_eq(tag, sym("imm-fact"))) {
      const f = xaAirVOpArg1(op);
      if ((xaAirFactValidP(f) === null)) {
        return xaAirVCheckOpList(tail(ops), blocks, blkidx, valtbl, dataMap, fnName, blkName, src, allowHandlerOmitP, xaAirVPushErr(errs, fnName, blkName, src, ("Invalid imm-fact " + formatSexp(f))));
      } else {
        return xaAirVCheckOpList(tail(ops), blocks, blkidx, valtbl, dataMap, fnName, blkName, src, allowHandlerOmitP, errs);
      }
    } else if (al_eq(tag, sym("imm-data"))) {
      const lbl = al_str(xaAirVOpArg1(op));
      if ((!(al_truthy(xaSbHasP(lbl, dataMap))))) {
        return xaAirVCheckOpList(tail(ops), blocks, blkidx, valtbl, dataMap, fnName, blkName, src, allowHandlerOmitP, xaAirVPushErr(errs, fnName, blkName, src, ("Unknown data label " + lbl)));
      } else {
        return xaAirVCheckOpList(tail(ops), blocks, blkidx, valtbl, dataMap, fnName, blkName, src, allowHandlerOmitP, errs);
      }
    } else if (al_eq(tag, sym("blk-ref"))) {
      const bname = xaAirVOpArg1(op);
      const argOps = xaAirVOpArg2(op);
      const e1 = xaAirVCheckBlkref(bname, argOps, blocks, blkidx, valtbl, fnName, blkName, src, allowHandlerOmitP, errs);
      return xaAirVCheckOpList(xaAppendFast(argOps, tail(ops)), blocks, blkidx, valtbl, dataMap, fnName, blkName, src, null, e1);
    } else if (al_eq(tag, sym("sw-arm"))) {
      const bref = xaAirVOpArg2(op);
      if (al_eq(xaAirVOpTag(bref), sym("blk-ref"))) {
        const bname = xaAirVOpArg1(bref);
        const argOps = xaAirVOpArg2(bref);
        const e1 = xaAirVCheckBlkref(bname, argOps, blocks, blkidx, valtbl, fnName, blkName, src, null, errs);
        return xaAirVCheckOpList(xaAppendFast(argOps, tail(ops)), blocks, blkidx, valtbl, dataMap, fnName, blkName, src, null, e1);
      } else {
        return xaAirVCheckOpList(tail(ops), blocks, blkidx, valtbl, dataMap, fnName, blkName, src, null, xaAirVPushErr(errs, fnName, blkName, src, "Invalid sw-arm target (expected blk-ref)"));
      }
    } else {
      return xaAirVCheckOpList(tail(ops), blocks, blkidx, valtbl, dataMap, fnName, blkName, src, allowHandlerOmitP, errs);
    }
  }
}

/** Lists AIR opcodes that allocate or tag fresh storage eligible to introduce a unique fact. */
export function xaAirVUniqueAllocOpP(opstr: unknown): unknown {
  return (
    al_equal(opstr, "h.cons") ||
    (
      al_equal(opstr, "h.vec.new") ||
      (
        al_equal(opstr, "h.vec.set") ||
        (
          al_equal(opstr, "h.vec.set.reuse") ||
          (
            al_equal(opstr, "h.map.put") ||
            (
              al_equal(opstr, "h.map.put.reuse") ||
              (
                al_equal(opstr, "h.rev.reuse") ||
                (
                  al_equal(opstr, "h.str.cat") ||
                  (
                    al_equal(opstr, "h.struct.new") ||
                    (
                      al_equal(opstr, "h.clo.new") ||
                      (
                        al_equal(opstr, "h.f64.box") ||
                        (al_equal(opstr, "l.alloc") || (al_equal(opstr, "l.alloc.fill") || al_equal(opstr, "l.tag")))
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

/** Fresh-allocating runtime calls (results never alias an input) */
export function xaAirVUniqueAllocRtP(cname: unknown): unknown {
  return (
    al_equal(cname, "rt_b_map_put") ||
    (
      al_equal(cname, "rt_b_vec_set") ||
      (
        al_equal(cname, "rt_b_vec") ||
        (
          al_equal(cname, "rt_b_vec_make") ||
          (
            al_equal(cname, "rt_b_vecx_append") ||
            (
              al_equal(cname, "rt_b_vecx_push") ||
              (
                al_equal(cname, "rt_b_vecx_sub") ||
                (
                  al_equal(cname, "rt_b_vecx_take") ||
                  (
                    al_equal(cname, "rt_b_vecx_drop") ||
                    (
                      al_equal(cname, "rt_b_vecx_tail") ||
                      (
                        al_equal(cname, "rt_b_list_to_vec") ||
                        (
                          al_equal(cname, "rt_b_f64_vec_make") ||
                          (
                            al_equal(cname, "rt_str_append2") ||
                            (al_equal(cname, "rt_b_string_append") || al_equal(cname, "rt_f64_box"))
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

/** In-place FBIP runtime calls: may only produce unique when marked consuming (reuse) */
export function xaAirVFbipRtP(cname: unknown): unknown {
  return (
    al_equal(cname, "rt_fbip_map_put") ||
    (al_equal(cname, "rt_fbip_vec_set") || al_equal(cname, "rt_fbip_reverse"))
  );
}

/** Tests whether an instruction's attributes mark it as in-place consuming via (reuse t) or reuse. */
export function xaAirVReuseAttrP(attrs: unknown): unknown {
  const rattr = xaAirVGetAttr(attrs, "reuse");
  return (
    ((!(rattr === null)) && (!(tail(rattr) === null)))
      ? true
      : al_or(xaAirVInListP("reuse", attrs), () => xaAirVInListP(sym("reuse"), attrs))
  );
}

/** Checks whether an instruction (AIR op or fresh/FBIP call.rt) may legally produce a unique result. */
export function xaAirVUniqueAllocInstP(opstr: unknown, args: unknown, attrs: unknown): unknown {
  return al_or(
    xaAirVUniqueAllocOpP(opstr),
    () => (
      al_equal(opstr, "call.rt")
        ? (() => {
          const cn = xaAirVCalleeName(args);
          return (
            stringp(cn)
              ? al_or(
                xaAirVUniqueAllocRtP(cn),
                () => (al_truthy(xaAirVFbipRtP(cn)) ? xaAirVReuseAttrP(attrs) : null)
              )
              : null
          );
        })()
        : null
    )
  );
}

/** Verifies that the defining site of a unique-annotated SSA value is a legal fresh or consuming allocation. */
export function xaAirVUniqueDefOkP(e: unknown, blocks: unknown): unknown {
  const defOp = al_str(nth(5n, e));
  if (al_truthy(xaAirVUniqueAllocOpP(defOp))) {
    return true;
  } else if ((al_equal(defOp, "call.rt") && (!(blocks === null)))) {
    const b = nth(3n, e);
    const i = nth(4n, e);
    if (((b >= 0n) && (b < xaAirVNblks(blocks)))) {
      const insts = xaAirBlkInsts(xaAirVBlkAt(blocks, b));
      if (((i >= 0n) && (i < xaAirVNinsts(insts)))) {
        const ins = xaAirVInstAt(insts, i);
        return xaAirVUniqueAllocInstP(defOp, xaAirInstArgs(ins), xaAirInstAttrs(ins));
      } else {
        return null;
      }
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Audits valtbl entries to reject illegal unique facts on constants, entry params, h.refine, or non-alloc ops. */
export function xaAirVCheckUniqueConstValtblBlks(vnames: unknown, valtbl: unknown, blocks: unknown, fnName: unknown, errs: unknown): unknown {
  if ((vnames === null)) {
    return errs;
  } else {
    const vn = head(vnames);
    const e = xaAirVValEntry(vn, valtbl);
    if ((e === null)) {
      return xaAirVCheckUniqueConstValtblBlks(tail(vnames), valtbl, blocks, fnName, errs);
    } else {
      const facts = nth(2n, e);
      const defOp = al_str(nth(5n, e));
      if (al_truthy(xaAirVHasFactP(facts, "unique"))) {
        if ((al_equal(defOp, "h.const") || al_equal(defOp, "imm-data") || al_equal(defOp, "h.refine"))) {
          return xaAirVCheckUniqueConstValtblBlks(tail(vnames), valtbl, blocks, fnName, xaAirVPushErr(
            errs,
            fnName,
            null,
            null,
            xaCat3("Illegal unique fact on ", defOp, (" value " + al_str(vn)))
          ));
        } else if (al_equal(defOp, "param")) {
          if ((nth(3n, e) <= 0n)) {
            return xaAirVCheckUniqueConstValtblBlks(tail(vnames), valtbl, blocks, fnName, xaAirVPushErr(errs, fnName, null, null, ("Illegal unique fact on param value " + al_str(vn))));
          } else {
            return xaAirVCheckUniqueConstValtblBlks(tail(vnames), valtbl, blocks, fnName, errs);
          }
        } else if ((!(al_truthy(xaAirVUniqueDefOkP(e, blocks))))) {
          return xaAirVCheckUniqueConstValtblBlks(tail(vnames), valtbl, blocks, fnName, xaAirVPushErr(
            errs,
            fnName,
            null,
            null,
            xaCat3("Illegal unique fact on non-allocating op ", defOp, (" value " + al_str(vn)))
          ));
        } else {
          return xaAirVCheckUniqueConstValtblBlks(tail(vnames), valtbl, blocks, fnName, errs);
        }
      } else {
        return xaAirVCheckUniqueConstValtblBlks(tail(vnames), valtbl, blocks, fnName, errs);
      }
    }
  }
}

/** Convenience wrapper invoking xa-air-v-check-unique-const-valtbl-blks without block lookup. */
export function xaAirVCheckUniqueConstValtbl(vnames: unknown, valtbl: unknown, fnName: unknown, errs: unknown): unknown {
  return xaAirVCheckUniqueConstValtblBlks(vnames, valtbl, null, fnName, errs);
}

/** Identifies fixed-offset AIR-L memory and atomic instructions subject to constant-offset bounds checking. */
export function xaAirVMemOpP(opstr: unknown): unknown {
  return (
    al_equal(opstr, "l.load") ||
    (
      al_equal(opstr, "l.load.imm") ||
      (
        al_equal(opstr, "l.load.vol") ||
        (
          al_equal(opstr, "l.store") ||
          (
            al_equal(opstr, "l.store.vol") ||
            (
              al_equal(opstr, "l.store.wb") ||
              (
                al_equal(opstr, "v.load") ||
                (
                  al_equal(opstr, "v.store") ||
                  (
                    al_equal(opstr, "l.load.acq") ||
                    (
                      al_equal(opstr, "l.load.sc") ||
                      (
                        al_equal(opstr, "l.store.rel") ||
                        (
                          al_equal(opstr, "l.store.sc") ||
                          (al_equal(opstr, "l.cas") || (al_equal(opstr, "l.xchg") || al_equal(opstr, "l.xadd")))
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

/** Normalizes memory instruction operands into (imm-type base offset val) with or without a leading type. */
export function xaAirVMemOperands(args: unknown): unknown {
  if ((args === null)) {
    return [null, null, null, null];
  } else if (al_eq(xaAirVOpTag(head(args)), sym("imm-type"))) {
    return [
      xaAirVOpArg1(head(args)),
      (pairp(tail(args)) ? nth(1n, args) : null),
      (pairp(tail(tail(args))) ? nth(2n, args) : null),
      (pairp(tail(tail(tail(args)))) ? nth(3n, args) : null)
    ];
  } else {
    return [
      null,
      head(args),
      (pairp(tail(args)) ? nth(1n, args) : null),
      (pairp(tail(tail(args))) ? nth(2n, args) : null)
    ];
  }
}

/**
 * Resolves the heap-layout window governing a constant-offset access on a val base: the nearest `kind`
 * refinement, or only the header word of a tag-N object when a `tag` refinement contradicts that kind. Facts that
 * disagree describe a path no value takes, and the one access the compiler emits there is a union member guard
 * reading the header of a tag-5 object it statically knows as a string, so every other offset fails closed and a
 * contradicting non-pointer tag (0 or 7) admits none. Returns `(name tag min-off max-off var-size-p)`, or nil when
 * no layout is known.
 */
export function xaAirVOffsetWindow(bname: unknown, valtbl: unknown, blocks: unknown): unknown {
  const kf = xaAirVChainGetFactLoop(bname, "kind", valtbl, blocks, new Map(), 0n);
  if ((kf === null)) {
    return null;
  } else {
    const kname = tail(kf);
    const kinfo = xaAirKindInfo(kname);
    if ((kinfo === null)) {
      return null;
    } else {
      const tf = xaAirVChainGetFactLoop(bname, "tag", valtbl, blocks, new Map(), 0n);
      const tg = ((tf === null) ? null : tail(tf));
      if (((!numberp(tg)) || (tg === nth(1n, kinfo)))) {
        return [kname, nth(1n, kinfo), nth(2n, kinfo), nth(3n, kinfo), nth(4n, kinfo)];
      } else if (((tg >= 1n) && (tg <= 6n))) {
        return [(kname + (" refined to tag " + al_str(tg))), tg, (0n - tg), (0n - tg), null];
      } else {
        return [(kname + (" refined to non-pointer tag " + al_str(tg))), tg, 0n, -8n, null];
      }
    }
  }
}

/** Verifies constant byte offsets against known heap object kind bounds (min-off..max-off) and access width. */
export function xaAirVCheckConstOffset(opstr: unknown, args: unknown, valtbl: unknown, blocks: unknown, fnName: unknown, blkName: unknown, src: unknown, errs: unknown): unknown {
  if ((xaAirVMemOpP(opstr) === null)) {
    return errs;
  } else {
    const mops = xaAirVMemOperands(args);
    const mty = nth(0n, mops);
    const baseOp = nth(1n, mops);
    const offOp = nth(2n, mops);
    if ((al_eq(xaAirVOpTag(baseOp), sym("var")) && al_eq(xaAirVOpTag(offOp), sym("imm-i")))) {
      const bname = xaAirVOpArg1(baseOp);
      const bty = xaAirVValType(bname, valtbl);
      const off = xaAirVOpArg1(offOp);
      const win = xaAirVOffsetWindow(bname, valtbl, blocks);
      if ((win === null)) {
        return errs;
      } else {
        const kname = nth(0n, win);
        const tag = nth(1n, win);
        const minOff = nth(2n, win);
        const maxOff = nth(3n, win);
        const varP = nth(4n, win);
        const tb = ((mty === null) ? 8n : xaAirTypeBytes(mty));
        const w = ((tb > 0n) ? tb : 8n);
        const lo = (al_truthy(xaAirVTypeIsP(bty, "ptr")) ? (minOff + tag) : minOff);
        const hiEnd = (al_truthy(xaAirVTypeIsP(bty, "ptr")) ? ((maxOff + tag) + 8n) : (maxOff + 8n));
        if (((off < lo) || ((varP === null) && ((off + w) > hiEnd)))) {
          return xaAirVPushErr(
            errs,
            fnName,
            blkName,
            src,
            xaCat5(
              "Constant offset ",
              al_str(off),
              " (width ",
              al_str(w),
              xaCat5(
                ") out of bounds for kind ",
                al_str(kname),
                " [",
                al_str(lo),
                (".." + (al_str((hiEnd - w)) + "]"))
              )
            )
          );
        } else {
          return errs;
        }
      }
    } else {
      return errs;
    }
  }
}

/** Extracts the thread-context slot name string from a symbol, string, or kind immediate operand. */
export function xaAirVTcSlotName(slotOp: unknown): unknown {
  const stag = xaAirVOpTag(slotOp);
  if ((al_eq(stag, sym("imm-sym")) || al_eq(stag, sym("imm-str")) || al_eq(stag, sym("imm-kind")))) {
    return al_str(xaAirVOpArg1(slotOp));
  } else if ((stringp(slotOp) || symbolp(slotOp))) {
    return al_str(slotOp);
  } else {
    return null;
  }
}

/** Validates an indexed TC slot access (i64 index, array-sized slot, bounds check, privileged dynamic index). */
export function xaAirVCheckTcIdx(idxOp: unknown, opstr: unknown, sname: unknown, qwords: unknown, privP: unknown, valtbl: unknown, fnName: unknown, blkName: unknown, src: unknown, errs: unknown): unknown {
  const ity = xaAirVOpType(idxOp, valtbl);
  const e0 = (
    al_truthy(xaAirVTypeIsP(ity, "i64"))
      ? errs
      : xaAirVPushErr(errs, fnName, blkName, src, (opstr + " index must have type i64"))
  );
  if ((qwords === 1n)) {
    return xaAirVPushErr(
      e0,
      fnName,
      blkName,
      src,
      (opstr + (" indexed form not allowed on scalar slot " + sname))
    );
  } else if (al_eq(xaAirVOpTag(idxOp), sym("imm-i"))) {
    const k = xaAirVOpArg1(idxOp);
    if (((k < 0n) || (k >= qwords))) {
      return xaAirVPushErr(
        e0,
        fnName,
        blkName,
        src,
        xaCat4(opstr, " index out of bounds for TC slot ", sname, (": " + al_str(k)))
      );
    } else {
      return e0;
    }
  } else if ((privP === null)) {
    return xaAirVPushErr(e0, fnName, blkName, src, (opstr + " dynamic TC index requires privileged module"));
  } else {
    return e0;
  }
}

/** Loads that copy a memory word into their destination (plain, indexed, ordered, TC, and atomic old-value reads). */
export function xaAirVPtrMemLoadOpP(opstr: unknown): unknown {
  return (
    al_equal(opstr, "l.load") ||
    (
      al_equal(opstr, "l.load.imm") ||
      (
        al_equal(opstr, "l.load.vol") ||
        (
          al_equal(opstr, "l.load.acq") ||
          (
            al_equal(opstr, "l.load.sc") ||
            (
              al_equal(opstr, "l.loadx") ||
              (
                al_equal(opstr, "l.tc.load") ||
                (al_equal(opstr, "l.cas") || (al_equal(opstr, "l.xchg") || al_equal(opstr, "l.xadd")))
              )
            )
          )
        )
      )
    )
  );
}

/** Stores and atomics whose last operand is the word written to memory (plain, indexed, ordered, and TC stores). */
export function xaAirVPtrMemStoreOpP(opstr: unknown): unknown {
  return (
    al_equal(opstr, "l.store") ||
    (
      al_equal(opstr, "l.store.vol") ||
      (
        al_equal(opstr, "l.storex") ||
        (
          al_equal(opstr, "l.store.rel") ||
          (
            al_equal(opstr, "l.store.sc") ||
            (
              al_equal(opstr, "l.tc.store") ||
              (al_equal(opstr, "l.cas") || (al_equal(opstr, "l.xchg") || al_equal(opstr, "l.xadd")))
            )
          )
        )
      )
    )
  );
}

/** Returns the last operand of an operand list (the value a store or atomic writes), or nil when empty. */
export function xaAirVLastArg(args: unknown): unknown {
  if ((!pairp(args))) {
    return null;
  } else if ((tail(args) === null)) {
    return head(args);
  } else {
    return xaAirVLastArg(tail(args));
  }
}

/** True when any instruction destination is declared with type `ptr`. */
export function xaAirVAnyPtrDstP(dsts: unknown): unknown {
  if ((dsts === null)) {
    return null;
  } else if (al_truthy(xaAirVTypeIsP(xaAirVDstType(head(dsts)), "ptr"))) {
    return true;
  } else {
    return xaAirVAnyPtrDstP(tail(dsts));
  }
}

/**
 * Rejects a raw `ptr` moved through memory (a `(type ptr)` access, a ptr loaded into a dst, or a ptr operand stored)
 * outside privileged modules: Rule P1 sees only SSA values there (mirrors alien-ir-verify; lowering never emits one).
 */
export function xaAirVCheckPtrMem(opstr: unknown, args: unknown, dsts: unknown, valtbl: unknown, privP: unknown, fnName: unknown, blkName: unknown, src: unknown, errs: unknown): unknown {
  if ((al_truthy(privP) ||
    (!(al_truthy(xaAirVPtrMemLoadOpP(opstr)) || al_truthy(xaAirVPtrMemStoreOpP(opstr)))))) {
    return errs;
  } else {
    const mty = (
      (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")))
        ? xaAirVOpArg1(head(args))
        : null
    );
    const ldPtr = (al_truthy(xaAirVPtrMemLoadOpP(opstr)) ? xaAirVAnyPtrDstP(dsts) : null);
    const stPtr = (
      al_truthy(xaAirVPtrMemStoreOpP(opstr))
        ? xaAirVTypeIsP(xaAirVOpType(xaAirVLastArg(args), valtbl), "ptr")
        : null
    );
    if ((al_truthy(xaAirVTypeIsP(mty, "ptr")) || al_truthy(ldPtr) || al_truthy(stPtr))) {
      return xaAirVPushErr(
        errs,
        fnName,
        blkName,
        src,
        (opstr + " moves a raw ptr through memory, which requires a privileged module (Rule P1 cannot track it)")
      );
    } else {
      return errs;
    }
  }
}

/**
 * Verifies l.tc.load/l.tc.store slot existence, privilege level, GC-scanned val typing, and index bounds.
 * Sandboxed builtin fast paths may read the sandbox mode, but only privileged code can write it.
 */
export function xaAirVCheckTcOp(opstr: unknown, args: unknown, dsts: unknown, valtbl: unknown, privP: unknown, fnName: unknown, blkName: unknown, src: unknown, errs: unknown): unknown {
  if ((!(al_equal(opstr, "l.tc.load") || al_equal(opstr, "l.tc.store")))) {
    return errs;
  } else {
    const hasTy = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")));
    const mty = (al_truthy(hasTy) ? xaAirVOpArg1(head(args)) : null);
    const rem = (al_truthy(hasTy) ? tail(args) : args);
    const slotOp = (pairp(rem) ? head(rem) : null);
    const sname = xaAirVTcSlotName(slotOp);
    const sinfo = ((sname === null) ? null : xaAirTcSlotInfo(sname));
    if ((sinfo === null)) {
      return xaAirVPushErr(
        errs,
        fnName,
        blkName,
        src,
        ("Unknown or invalid TC slot in " + (opstr + (": " + formatSexp(slotOp))))
      );
    } else {
      const scannedP = nth(1n, sinfo);
      const qwords = xaAirTcSlotQwords(sname);
      const nrem = xaListLen(rem);
      const readSandboxP = (
        al_equal(sname, "sandbox")
          ? (
            al_equal(opstr, "l.tc.load")
              ? ((nrem === 1n) ? (pairp(dsts) ? xaAirVTypeIsP(xaAirVDstType(head(dsts)), "i64") : null) : null)
              : null
          )
          : null
      );
      const ep = (
        ((privP === null) && (xaAirTcSlotPublicP(sname) === null) && (readSandboxP === null))
          ? xaAirVPushErr(
            errs,
            fnName,
            blkName,
            src,
            ("l.tc.load/store on privileged TC slot requires privileged module: " + sname)
          )
          : errs
      );
      if (al_equal(opstr, "l.tc.load")) {
        const e1 = (
          al_equal(xaListLen(dsts), 1n)
            ? ep
            : xaAirVPushErr(ep, fnName, blkName, src, "l.tc.load must have 1 dst")
        );
        const e2 = (
          pairp(dsts)
            ? (() => {
              const dty = xaAirVDstType(head(dsts));
              const ea = (
                ((!(al_truthy(xaAirVTypeIsP(dty, "ptr")))) &&
                  ((mty === null) || al_truthy(xaAirTypeEqP(dty, mty))))
                  ? e1
                  : xaAirVPushErr(e1, fnName, blkName, src, "l.tc.load dst type mismatches imm-type")
              );
              if ((al_truthy(scannedP) && (xaAirVTypeIsP(dty, "val") === null))) {
                return xaAirVPushErr(ea, fnName, blkName, src, ("GC-scanned TC slot " + (sname + " requires val dst")));
              } else {
                return ea;
              }
            })()
            : e1
        );
        if ((nrem === 1n)) {
          return e2;
        } else if ((nrem === 2n)) {
          return xaAirVCheckTcIdx(nth(1n, rem), opstr, sname, qwords, privP, valtbl, fnName, blkName, src, e2);
        } else {
          return xaAirVPushErr(e2, fnName, blkName, src, "Malformed l.tc.load operands");
        }
      } else {
        const e0 = ((dsts === null) ? ep : xaAirVPushErr(ep, fnName, blkName, src, "l.tc.store cannot have dsts"));
        if ((nrem === 2n)) {
          const valOp = nth(1n, rem);
          const vty = xaAirVOpType(valOp, valtbl);
          const e1 = (
            ((!(vty === null)) &&
              (!(al_truthy(xaAirVTypeIsP(vty, "ptr")))) &&
              ((mty === null) || al_truthy(xaAirTypeEqP(vty, mty))))
              ? e0
              : xaAirVPushErr(e0, fnName, blkName, src, "l.tc.store value type mismatches imm-type")
          );
          if ((al_truthy(scannedP) && ((vty === null) || (xaAirVTypeIsP(vty, "val") === null)))) {
            return xaAirVPushErr(
              e1,
              fnName,
              blkName,
              src,
              xaCat4("Cannot store non-val type ", formatSexp(vty), " into GC-scanned TC slot ", sname)
            );
          } else {
            return e1;
          }
        } else if ((nrem === 3n)) {
          const idxOp = nth(1n, rem);
          const valOp = nth(2n, rem);
          const vty = xaAirVOpType(valOp, valtbl);
          const e1 = xaAirVCheckTcIdx(idxOp, opstr, sname, qwords, privP, valtbl, fnName, blkName, src, e0);
          const e2 = (
            ((!(vty === null)) &&
              (!(al_truthy(xaAirVTypeIsP(vty, "ptr")))) &&
              ((mty === null) || al_truthy(xaAirTypeEqP(vty, mty))))
              ? e1
              : xaAirVPushErr(e1, fnName, blkName, src, "l.tc.store value type mismatches imm-type")
          );
          if ((al_truthy(scannedP) && ((vty === null) || (xaAirVTypeIsP(vty, "val") === null)))) {
            return xaAirVPushErr(
              e2,
              fnName,
              blkName,
              src,
              xaCat4("Cannot store non-val type ", formatSexp(vty), " into GC-scanned TC slot ", sname)
            );
          } else {
            return e2;
          }
        } else {
          return xaAirVPushErr(e0, fnName, blkName, src, "Malformed l.tc.store operands");
        }
      }
    }
  }
}

/** Rejects memory orderings that are semantically illegal for a specific atomic load, store, or fence op. */
export function xaAirVAtomicOrdBadP(opstr: unknown, ostr: unknown): unknown {
  if (al_truthy(xaAirIoOrdP(ostr))) {
    return al_bool((!(al_equal(opstr, "l.fence"))));
  } else if (al_equal(opstr, "l.load.acq")) {
    return (
      al_equal(ostr, "rel") ||
      (
        al_equal(ostr, "release") ||
        (
          al_equal(ostr, "acqrel") ||
          (al_equal(ostr, "acq_rel") || (al_equal(ostr, "rlx") || al_equal(ostr, "relaxed")))
        )
      )
    );
  } else if (al_equal(opstr, "l.load.sc")) {
    return (
      al_equal(ostr, "rel") ||
      (
        al_equal(ostr, "release") ||
        (
          al_equal(ostr, "acqrel") ||
          (
            al_equal(ostr, "acq_rel") ||
            (
              al_equal(ostr, "acq") ||
              (al_equal(ostr, "acquire") || (al_equal(ostr, "rlx") || al_equal(ostr, "relaxed")))
            )
          )
        )
      )
    );
  } else if (al_equal(opstr, "l.store.rel")) {
    return (
      al_equal(ostr, "acq") ||
      (
        al_equal(ostr, "acquire") ||
        (
          al_equal(ostr, "acqrel") ||
          (al_equal(ostr, "acq_rel") || (al_equal(ostr, "rlx") || al_equal(ostr, "relaxed")))
        )
      )
    );
  } else if (al_equal(opstr, "l.store.sc")) {
    return (
      al_equal(ostr, "acq") ||
      (
        al_equal(ostr, "acquire") ||
        (
          al_equal(ostr, "acqrel") ||
          (
            al_equal(ostr, "acq_rel") ||
            (
              al_equal(ostr, "rel") ||
              (al_equal(ostr, "release") || (al_equal(ostr, "rlx") || al_equal(ostr, "relaxed")))
            )
          )
        )
      )
    );
  } else if (al_equal(opstr, "l.fence")) {
    return (al_equal(ostr, "rlx") || al_equal(ostr, "relaxed"));
  } else {
    return null;
  }
}

/** Extracts the byte-offset operand from an atomic memory instruction's remaining arguments. */
export function xaAirVAtomicOffOp(opstr: unknown, rem: unknown): unknown {
  const n = xaListLen(rem);
  if ((al_equal(opstr, "l.load.acq") || al_equal(opstr, "l.load.sc"))) {
    if ((n >= 2n)) {
      return nth(1n, rem);
    } else {
      return null;
    }
  } else if ((al_equal(opstr, "l.store.rel") ||
    al_equal(opstr, "l.store.sc") ||
    al_equal(opstr, "l.xchg") ||
    al_equal(opstr, "l.xadd"))) {
    if ((n >= 3n)) {
      return nth(1n, rem);
    } else {
      return null;
    }
  } else if (al_equal(opstr, "l.cas")) {
    if ((n >= 4n)) {
      return nth(1n, rem);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Identifies atomic RMW and fence ops (l.cas, l.xchg, l.xadd, l.fence) requiring an explicit (ord ...) clause. */
export function xaAirVAtomicNeedsOrdP(opstr: unknown): unknown {
  return (
    al_equal(opstr, "l.cas") ||
    (al_equal(opstr, "l.xchg") || (al_equal(opstr, "l.xadd") || al_equal(opstr, "l.fence")))
  );
}

/** Resolves the 3-bit runtime pointer tag for a val base from its tag or kind refinement chain. */
export function xaAirVValTagNum(bname: unknown, valtbl: unknown, blocks: unknown): unknown {
  const th = xaAirVChainGetFactLoop(bname, "tag", valtbl, blocks, new Map(), 0n);
  if ((!(th === null))) {
    return tail(th);
  } else {
    const kh = xaAirVChainGetFactLoop(bname, "kind", valtbl, blocks, new Map(), 0n);
    if ((kh === null)) {
      return null;
    } else {
      const ki = xaAirKindInfo(tail(kh));
      if ((ki === null)) {
        return null;
      } else {
        return nth(1n, ki);
      }
    }
  }
}

/** Resolves the order attribute or the legacy positional fence operand, returning an attribute pair. */
export function xaAirVExplicitOrd(opstr: unknown, args: unknown, attrs: unknown): unknown {
  const oa1 = xaAirVGetAttr(attrs, "ord");
  const oa2 = ((oa1 === null) ? xaAirVGetAttr(attrs, "ordering") : oa1);
  if (((oa2 === null) &&
    al_equal(opstr, "l.fence") &&
    pairp(args) &&
    (al_eq(xaAirVOpTag(head(args)), sym("imm-sym")) ||
      al_eq(xaAirVOpTag(head(args)), sym("imm-str"))))) {
    return cons(true, xaAirVOpArg1(head(args)));
  } else {
    return oa2;
  }
}

/** Returns the hardware I/O fence order for both canonical attributes and positional spelling. */
export function xaAirVIoFenceOrd(args: unknown, attrs: unknown): unknown {
  const oa = xaAirVExplicitOrd("l.fence", args, attrs);
  const ord = ((oa === null) ? null : al_str(tail(oa)));
  if (al_truthy(xaAirIoOrdP(ord))) {
    return ord;
  } else {
    return null;
  }
}

/** Count both spellings so extra ordering clauses cannot be silently ignored. */
export function xaAirVOrdAttrCount(attrs: unknown): unknown {
  return al_wrap((xaAirVCountTag(attrs, "ord", 0n) + xaAirVCountTag(attrs, "ordering", 0n)));
}

/** Verifies atomic ordering clauses and natural alignment of constant offsets (accounting for tagged val pointers). */
export function xaAirVCheckAtomic(opstr: unknown, flags: unknown, args: unknown, attrs: unknown, valtbl: unknown, blocks: unknown, fnName: unknown, blkName: unknown, src: unknown, errs: unknown): unknown {
  if (((flags & 8n) === 0n)) {
    if ((pairp(attrs) && (xaAirVOrdAttrCount(attrs) > 0n))) {
      return xaAirVPushErr(
        errs,
        fnName,
        blkName,
        src,
        "Ordering attributes are only valid on atomic ops and l.fence"
      );
    } else {
      return errs;
    }
  } else {
    const ordCnt = xaAirVOrdAttrCount(attrs);
    const e0 = ((ordCnt > 1n) ? xaAirVPushErr(errs, fnName, blkName, src, ("Duplicate ord attribute on atomic op " + opstr)) : ((al_equal(opstr, "l.fence") && pairp(args) && (ordCnt > 0n)) ? xaAirVPushErr(
      errs,
      fnName,
      blkName,
      src,
      "l.fence cannot mix a positional ordering and an ordering attribute"
    ) : errs));
    const oa = xaAirVExplicitOrd(opstr, args, attrs);
    const e1 = ((oa === null) ? (
      al_truthy(xaAirVAtomicNeedsOrdP(opstr))
        ? xaAirVPushErr(
          e0,
          fnName,
          blkName,
          src,
          ("Atomic op " + (opstr + " requires explicit ordering (ord ...)"))
        )
        : e0
    ) : (() => {
      const ord = tail(oa);
      if ((xaAirOrdValidP(ord) === null)) {
        return xaAirVPushErr(e0, fnName, blkName, src, ("Invalid atomic ordering " + formatSexp(ord)));
      } else if (al_truthy(xaAirVAtomicOrdBadP(opstr, al_str(ord)))) {
        return xaAirVPushErr(
          e0,
          fnName,
          blkName,
          src,
          xaCat4("Illegal ordering ", al_str(ord), " for atomic op ", opstr)
        );
      } else {
        return e0;
      }
    })());
    const hasTy = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")));
    const mty = (al_truthy(hasTy) ? xaAirVOpArg1(head(args)) : null);
    const tb = ((mty === null) ? 8n : xaAirTypeBytes(mty));
    const align = ((tb > 0n) ? tb : 8n);
    const rem = (al_truthy(hasTy) ? tail(args) : args);
    const baseOp = (pairp(rem) ? head(rem) : null);
    const offOp = xaAirVAtomicOffOp(opstr, rem);
    if ((al_eq(xaAirVOpTag(baseOp), sym("var")) && al_eq(xaAirVOpTag(offOp), sym("imm-i")))) {
      const bname = xaAirVOpArg1(baseOp);
      const bty = xaAirVValType(bname, valtbl);
      const off = xaAirVOpArg1(offOp);
      if (al_truthy(xaAirVTypeIsP(bty, "ptr"))) {
        if ((!(al_mod(off, align) === 0n))) {
          return xaAirVPushErr(
            e1,
            fnName,
            blkName,
            src,
            xaCat5(
              "Misaligned atomic offset ",
              al_str(off),
              " (align ",
              al_str(align),
              (") on ptr in " + opstr)
            )
          );
        } else {
          return e1;
        }
      } else if (al_truthy(xaAirVTypeIsP(bty, "val"))) {
        const tg = xaAirVValTagNum(bname, valtbl, blocks);
        if ((tg === null)) {
          return xaAirVPushErr(
            e1,
            fnName,
            blkName,
            src,
            ("Atomic op on val base without known tag/kind in " + opstr)
          );
        } else if ((!(al_mod((off + tg), align) === 0n))) {
          return xaAirVPushErr(
            e1,
            fnName,
            blkName,
            src,
            xaCat5(
              "Misaligned atomic offset ",
              al_str(off),
              " (tag ",
              al_str(tg),
              (", align " + (al_str(align) + (") on val in " + opstr)))
            )
          );
        } else {
          return e1;
        }
      } else {
        return e1;
      }
    } else {
      return e1;
    }
  }
}

/** Verifies that every operand in a list has the exact expected AIR type. */
export function xaAirVCheckAllArgsType(args: unknown, expected: unknown, valtbl: unknown, fnName: unknown, blkName: unknown, src: unknown, opstr: unknown, errs: unknown): unknown {
  if ((args === null)) {
    return errs;
  } else {
    const aty = xaAirVOpType(head(args), valtbl);
    if (((!(aty === null)) && al_truthy(xaAirTypeEqP(aty, expected)))) {
      return xaAirVCheckAllArgsType(tail(args), expected, valtbl, fnName, blkName, src, opstr, errs);
    } else {
      return xaAirVCheckAllArgsType(tail(args), expected, valtbl, fnName, blkName, src, opstr, xaAirVPushErr(
        errs,
        fnName,
        blkName,
        src,
        xaCat5(opstr, " expects arg of type ", formatSexp(expected), ", got ", formatSexp(aty))
      ));
    }
  }
}

/** Verifies that every operand in a list has an unboxed raw integer type (i8..i64). */
export function xaAirVCheckAllArgsRawInt(args: unknown, valtbl: unknown, fnName: unknown, blkName: unknown, src: unknown, opstr: unknown, errs: unknown): unknown {
  if ((args === null)) {
    return errs;
  } else {
    const aty = xaAirVOpType(head(args), valtbl);
    if (((!(aty === null)) && al_truthy(xaAirVRawIntTypeP(aty)))) {
      return xaAirVCheckAllArgsRawInt(tail(args), valtbl, fnName, blkName, src, opstr, errs);
    } else {
      return xaAirVCheckAllArgsRawInt(tail(args), valtbl, fnName, blkName, src, opstr, xaAirVPushErr(
        errs,
        fnName,
        blkName,
        src,
        xaCat4(opstr, " expects raw integer arg, got ", formatSexp(aty), "")
      ));
    }
  }
}

/** Verifies that every operand in a list has a raw integer or ptr type for low-level comparisons. */
export function xaAirVCheckAllArgsIntOrPtr(args: unknown, valtbl: unknown, fnName: unknown, blkName: unknown, src: unknown, opstr: unknown, errs: unknown): unknown {
  if ((args === null)) {
    return errs;
  } else {
    const aty = xaAirVOpType(head(args), valtbl);
    if (((!(aty === null)) &&
      (al_truthy(xaAirVRawIntTypeP(aty)) || al_truthy(xaAirVTypeIsP(aty, "ptr"))))) {
      return xaAirVCheckAllArgsIntOrPtr(tail(args), valtbl, fnName, blkName, src, opstr, errs);
    } else {
      return xaAirVCheckAllArgsIntOrPtr(tail(args), valtbl, fnName, blkName, src, opstr, xaAirVPushErr(
        errs,
        fnName,
        blkName,
        src,
        xaCat4(opstr, " expects raw integer or ptr arg, got ", formatSexp(aty), "")
      ));
    }
  }
}

/** Checks direct call argument count and types against the callee function's declared parameters. */
export function xaAirVCheckCallSigArgs(cargs: unknown, fparams: unknown, idx: unknown, cname: unknown, valtbl: unknown, fnName: unknown, blkName: unknown, src: unknown, opstr: unknown, errs: unknown): unknown {
  if (((cargs === null) && (fparams === null))) {
    return errs;
  } else if (((cargs === null) || (fparams === null))) {
    return xaAirVPushErr(errs, fnName, blkName, src, xaCat4(opstr, " to ", cname, " arity mismatch"));
  } else {
    const aty = xaAirVOpType(head(cargs), valtbl);
    const pty = xaAirVParamType(head(fparams));
    const e1 = (
      ((!(aty === null)) && (!(pty === null)) && al_truthy(xaAirTypeEqP(aty, pty)))
        ? errs
        : xaAirVPushErr(
          errs,
          fnName,
          blkName,
          src,
          xaCat5(
            opstr,
            " to ",
            cname,
            " arg #",
            xaCat3(al_str(idx), " type mismatch: expected ", formatSexp(pty))
          )
        )
    );
    return xaAirVCheckCallSigArgs(tail(cargs), tail(fparams), al_wrap((idx + 1n)), cname, valtbl, fnName, blkName, src, opstr, e1);
  }
}

/** Checks direct call destination count and types against the callee function's declared return types. */
export function xaAirVCheckCallSigRets(dsts: unknown, frets: unknown, idx: unknown, cname: unknown, fnName: unknown, blkName: unknown, src: unknown, opstr: unknown, errs: unknown): unknown {
  if (((dsts === null) && (frets === null))) {
    return errs;
  } else if (((dsts === null) || (frets === null))) {
    return xaAirVPushErr(errs, fnName, blkName, src, xaCat4(opstr, " to ", cname, " return arity mismatch"));
  } else {
    const dty = xaAirVDstType(head(dsts));
    const rty = head(frets);
    const e1 = (
      ((!(dty === null)) && (!(rty === null)) && al_truthy(xaAirTypeEqP(dty, rty)))
        ? errs
        : xaAirVPushErr(
          errs,
          fnName,
          blkName,
          src,
          xaCat5(
            opstr,
            " to ",
            cname,
            " ret #",
            xaCat3(al_str(idx), " type mismatch: expected ", formatSexp(rty))
          )
        )
    );
    return xaAirVCheckCallSigRets(tail(dsts), tail(frets), al_wrap((idx + 1n)), cname, fnName, blkName, src, opstr, e1);
  }
}

/** Verifies that a tail-callee's return type list matches the enclosing caller's return signature. */
export function xaAirVCheckTypeListsMatch(t1: unknown, t2: unknown, idx: unknown, cname: unknown, fnName: unknown, blkName: unknown, src: unknown, opstr: unknown, errs: unknown): unknown {
  if (((t1 === null) && (t2 === null))) {
    return errs;
  } else if (((t1 === null) || (t2 === null))) {
    return xaAirVPushErr(
      errs,
      fnName,
      blkName,
      src,
      xaCat4(opstr, " to ", cname, " return arity does not match caller")
    );
  } else {
    const e1 = (
      al_truthy(xaAirTypeEqP(head(t1), head(t2)))
        ? errs
        : xaAirVPushErr(
          errs,
          fnName,
          blkName,
          src,
          xaCat5(opstr, " to ", cname, " ret #", (al_str(idx) + " does not match caller return type"))
        )
    );
    return xaAirVCheckTypeListsMatch(tail(t1), tail(t2), al_wrap((idx + 1n)), cname, fnName, blkName, src, opstr, e1);
  }
}

/** Verifies that syscall arguments passed to l.sys are all i64 or ptr. */
export function xaAirVCheckAllArgsI64OrPtr(args: unknown, valtbl: unknown, fnName: unknown, blkName: unknown, src: unknown, opstr: unknown, errs: unknown): unknown {
  if ((args === null)) {
    return errs;
  } else {
    const aty = xaAirVOpType(head(args), valtbl);
    if (((!(aty === null)) &&
      (al_truthy(xaAirVTypeIsP(aty, "i64")) || al_truthy(xaAirVTypeIsP(aty, "ptr"))))) {
      return xaAirVCheckAllArgsI64OrPtr(tail(args), valtbl, fnName, blkName, src, opstr, errs);
    } else {
      return xaAirVCheckAllArgsI64OrPtr(tail(args), valtbl, fnName, blkName, src, opstr, xaAirVPushErr(
        errs,
        fnName,
        blkName,
        src,
        xaCat4(opstr, " expects i64 or ptr arg, got ", formatSexp(aty), "")
      ));
    }
  }
}

/** Whitelists the supported Linux x86-64 syscall names permitted in l.sys instructions. */
export function xaAirVKnownSysP(sname: unknown): unknown {
  return (
    al_equal(sname, "read") ||
    (
      al_equal(sname, "write") ||
      (
        al_equal(sname, "open") ||
        (
          al_equal(sname, "close") ||
          (
            al_equal(sname, "stat") ||
            (
              al_equal(sname, "fstat") ||
              (
                al_equal(sname, "lstat") ||
                (
                  al_equal(sname, "poll") ||
                  (
                    al_equal(sname, "lseek") ||
                    (
                      al_equal(sname, "mmap") ||
                      (
                        al_equal(sname, "mprotect") ||
                        (
                          al_equal(sname, "munmap") ||
                          (
                            al_equal(sname, "madvise") ||
                            (
                              al_equal(sname, "mlock") ||
                              (
                                al_equal(sname, "brk") ||
                                (
                                  al_equal(sname, "rt_sigaction") ||
                                  (
                                    al_equal(sname, "ioctl") ||
                                    (
                                      al_equal(sname, "pread64") ||
                                      (
                                        al_equal(sname, "pwrite64") ||
                                        (
                                          al_equal(sname, "pipe") ||
                                          (
                                            al_equal(sname, "sched_yield") ||
                                            (
                                              al_equal(sname, "dup") ||
                                              (
                                                al_equal(sname, "dup2") ||
                                                (
                                                  al_equal(sname, "nanosleep") ||
                                                  (
                                                    al_equal(sname, "getpid") ||
                                                    (
                                                      al_equal(sname, "socket") ||
                                                      (
                                                        al_equal(sname, "connect") ||
                                                        (
                                                          al_equal(sname, "accept") ||
                                                          (
                                                            al_equal(sname, "sendto") ||
                                                            (
                                                              al_equal(sname, "recvfrom") ||
                                                              (
                                                                al_equal(sname, "shutdown") ||
                                                                (
                                                                  al_equal(sname, "bind") ||
                                                                  (
                                                                    al_equal(sname, "listen") ||
                                                                    (
                                                                      al_equal(sname, "setsockopt") ||
                                                                      (
                                                                        al_equal(sname, "getsockopt") ||
                                                                        (
                                                                          al_equal(sname, "clone") ||
                                                                          (
                                                                            al_equal(sname, "fork") ||
                                                                            (
                                                                              al_equal(sname, "execve") ||
                                                                              (
                                                                                al_equal(sname, "exit") ||
                                                                                (
                                                                                  al_equal(sname, "wait4") ||
                                                                                  (
                                                                                    al_equal(sname, "waitid") ||
                                                                                    (
                                                                                      al_equal(sname, "kill") ||
                                                                                      (
                                                                                        al_equal(sname, "setpgid") ||
                                                                                        (
                                                                                          al_equal(sname, "fcntl") ||
                                                                                          (
                                                                                            al_equal(sname, "flock") ||
                                                                                            (
                                                                                              al_equal(sname, "fsync") ||
                                                                                              (
                                                                                                al_equal(sname, "fdatasync") ||
                                                                                                (
                                                                                                  al_equal(sname, "ftruncate") ||
                                                                                                  (
                                                                                                    al_equal(sname, "fallocate") ||
                                                                                                    (
                                                                                                      al_equal(sname, "getcwd") ||
                                                                                                      (
                                                                                                        al_equal(sname, "chdir") ||
                                                                                                        (
                                                                                                          al_equal(sname, "rename") ||
                                                                                                          (
                                                                                                            al_equal(sname, "mkdir") ||
                                                                                                            (
                                                                                                              al_equal(sname, "rmdir") ||
                                                                                                              (
                                                                                                                al_equal(sname, "unlink") ||
                                                                                                                (
                                                                                                                  al_equal(sname, "readlink") ||
                                                                                                                  (
                                                                                                                    al_equal(sname, "chmod") ||
                                                                                                                    (
                                                                                                                      al_equal(sname, "umask") ||
                                                                                                                      (
                                                                                                                        al_equal(sname, "getrlimit") ||
                                                                                                                        (
                                                                                                                          al_equal(sname, "getuid") ||
                                                                                                                          (
                                                                                                                            al_equal(sname, "getgid") ||
                                                                                                                            (
                                                                                                                              al_equal(sname, "geteuid") ||
                                                                                                                              (
                                                                                                                                al_equal(sname, "getegid") ||
                                                                                                                                (
                                                                                                                                  al_equal(sname, "getppid") ||
                                                                                                                                  (
                                                                                                                                    al_equal(sname, "arch_prctl") ||
                                                                                                                                    (
                                                                                                                                      al_equal(sname, "gettid") ||
                                                                                                                                      (
                                                                                                                                        al_equal(sname, "futex") ||
                                                                                                                                        (
                                                                                                                                          al_equal(sname, "getdents64") ||
                                                                                                                                          (
                                                                                                                                            al_equal(sname, "clock_gettime") ||
                                                                                                                                            (
                                                                                                                                              al_equal(sname, "exit_group") ||
                                                                                                                                              (
                                                                                                                                                al_equal(sname, "openat") ||
                                                                                                                                                (
                                                                                                                                                  al_equal(sname, "mkdirat") ||
                                                                                                                                                  (
                                                                                                                                                    al_equal(sname, "newfstatat") ||
                                                                                                                                                    (
                                                                                                                                                      al_equal(sname, "unlinkat") ||
                                                                                                                                                      (
                                                                                                                                                        al_equal(sname, "readlinkat") ||
                                                                                                                                                        (
                                                                                                                                                          al_equal(sname, "renameat") ||
                                                                                                                                                          (
                                                                                                                                                            al_equal(sname, "fchmodat") ||
                                                                                                                                                            (
                                                                                                                                                              al_equal(sname, "ppoll") ||
                                                                                                                                                              (
                                                                                                                                                                al_equal(sname, "dup3") ||
                                                                                                                                                                (
                                                                                                                                                                  al_equal(sname, "pipe2") ||
                                                                                                                                                                  (
                                                                                                                                                                    al_equal(sname, "renameat2") ||
                                                                                                                                                                    (
                                                                                                                                                                      al_equal(sname, "getrandom") ||
                                                                                                                                                                      (
                                                                                                                                                                        al_equal(sname, "statx") ||
                                                                                                                                                                        (
                                                                                                                                                                          al_equal(sname, "prctl") ||
                                                                                                                                                                          (
                                                                                                                                                                            al_equal(sname, "accept4") ||
                                                                                                                                                                            (
                                                                                                                                                                              al_equal(sname, "prlimit64") ||
                                                                                                                                                                              (
                                                                                                                                                                                al_equal(sname, "seccomp") ||
                                                                                                                                                                                (
                                                                                                                                                                                  al_equal(sname, "close_range") ||
                                                                                                                                                                                  (
                                                                                                                                                                                    al_equal(sname, "fchmod") ||
                                                                                                                                                                                    (al_equal(sname, "io_uring_setup") || al_equal(sname, "io_uring_enter"))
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
    )
  );
}

/** Checks whether an operand refers to static imm-data or an immutable SSA value. */
export function xaAirVOpImmutableP(op: unknown, valtbl: unknown, blocks: unknown): unknown {
  return (
    al_eq(xaAirVOpTag(op), sym("imm-data"))
      ? true
      : (
        al_eq(xaAirVOpTag(op), sym("var"))
          ? xaAirVValImmutableP(xaAirVOpArg1(op), valtbl, blocks)
          : null
      )
  );
}

/** Selects the memory typing checker for loads, stores, and barriered stores. */
export function xaAirVTypingMemOpP(opstr: unknown): boolean {
  return (
    al_equal(opstr, "l.load") ||
    (
      al_equal(opstr, "l.load.imm") ||
      (
        al_equal(opstr, "l.load.vol") ||
        (
          al_equal(opstr, "l.load.acq") ||
          (
            al_equal(opstr, "l.load.sc") ||
            (
              al_equal(opstr, "l.loadx") ||
              (
                al_equal(opstr, "l.store") ||
                (
                  al_equal(opstr, "l.store.vol") ||
                  (
                    al_equal(opstr, "l.store.rel") ||
                    (
                      al_equal(opstr, "l.store.sc") ||
                      (al_equal(opstr, "l.storex") || al_equal(opstr, "l.store.wb"))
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

/** Memory loads, stores, and write-barrier stores. */
export function xaAirVCheckInstTypingMem(inst: unknown, valtbl: unknown, blocks: unknown, dataMap: unknown, fnMap: unknown, privP: unknown, fnName: unknown, blkName: unknown, errs: unknown): unknown {
  const opstr = al_str(xaAirInstOp(inst));
  const args = xaAirInstArgs(inst);
  const dsts = xaAirInstDsts(inst);
  const src = xaAirInstSrc(inst);
  const ndsts = xaListLen(dsts);
  const d0ty = (pairp(dsts) ? xaAirVDstType(head(dsts)) : null);
  if ((al_equal(opstr, "l.load") ||
    al_equal(opstr, "l.load.imm") ||
    al_equal(opstr, "l.load.vol") ||
    al_equal(opstr, "l.load.acq") ||
    al_equal(opstr, "l.load.sc"))) {
    const hasTy = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")));
    const mty = (al_truthy(hasTy) ? xaAirVOpArg1(head(args)) : null);
    const rem = (al_truthy(hasTy) ? tail(args) : args);
    const baseOp = (pairp(rem) ? head(rem) : null);
    const offOp = ((pairp(rem) && pairp(tail(rem))) ? nth(1n, rem) : null);
    const bty = xaAirVOpType(baseOp, valtbl);
    const oty = xaAirVOpType(offOp, valtbl);
    const e1 = ((ndsts === 1n) ? errs : xaAirVPushErr(errs, fnName, blkName, src, (opstr + " requires 1 dst")));
    const e2 = (
      ((mty === null) || (d0ty === null) || al_truthy(xaAirTypeEqP(d0ty, mty)))
        ? e1
        : xaAirVPushErr(e1, fnName, blkName, src, (opstr + " dst type mismatches imm-type"))
    );
    const e3 = (
      ((!(bty === null)) &&
        (al_truthy(xaAirVTypeIsP(bty, "val")) || al_truthy(xaAirVTypeIsP(bty, "ptr"))))
        ? e2
        : xaAirVPushErr(e2, fnName, blkName, src, (opstr + " base must be val or ptr"))
    );
    const e4 = (
      ((!(oty === null)) && al_truthy(xaAirVTypeIsP(oty, "i64")))
        ? e3
        : xaAirVPushErr(e3, fnName, blkName, src, (opstr + " offset must be i64"))
    );
    if (al_equal(opstr, "l.load.imm")) {
      if ((al_eq(xaAirVOpTag(baseOp), sym("var")) &&
        al_truthy(xaAirVValImmutableP(xaAirVOpArg1(baseOp), valtbl, blocks)))) {
        return e4;
      } else if (al_eq(xaAirVOpTag(baseOp), sym("imm-data"))) {
        return e4;
      } else {
        return xaAirVPushErr(e4, fnName, blkName, src, "l.load.imm requires immutable or constant base");
      }
    } else {
      return e4;
    }
  } else if (al_equal(opstr, "l.loadx")) {
    const hasTy = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")));
    const mty = (al_truthy(hasTy) ? xaAirVOpArg1(head(args)) : null);
    const rem = (al_truthy(hasTy) ? tail(args) : args);
    const bty = (pairp(rem) ? xaAirVOpType(head(rem), valtbl) : null);
    const ity = ((pairp(rem) && pairp(tail(rem))) ? xaAirVOpType(nth(1n, rem), valtbl) : null);
    const e1 = ((ndsts === 1n) ? errs : xaAirVPushErr(errs, fnName, blkName, src, "l.loadx requires 1 dst"));
    const e2 = (
      ((mty === null) || (d0ty === null) || al_truthy(xaAirTypeEqP(d0ty, mty)))
        ? e1
        : xaAirVPushErr(e1, fnName, blkName, src, "l.loadx dst type mismatches imm-type")
    );
    const e3 = (
      ((!(bty === null)) &&
        (al_truthy(xaAirVTypeIsP(bty, "val")) || al_truthy(xaAirVTypeIsP(bty, "ptr"))))
        ? e2
        : xaAirVPushErr(e2, fnName, blkName, src, "l.loadx base must be val or ptr")
    );
    return xaAirVCheckIdxTail(
      rem,
      null,
      valtbl,
      fnName,
      blkName,
      src,
      "l.loadx",
      (
        ((!(ity === null)) && al_truthy(xaAirVTypeIsP(ity, "i64")))
          ? e3
          : xaAirVPushErr(e3, fnName, blkName, src, "l.loadx index must be i64")
      )
    );
  } else if ((al_equal(opstr, "l.store") ||
    al_equal(opstr, "l.store.vol") ||
    al_equal(opstr, "l.store.rel") ||
    al_equal(opstr, "l.store.sc"))) {
    const hasTy = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")));
    const mty = (al_truthy(hasTy) ? xaAirVOpArg1(head(args)) : null);
    const rem = (al_truthy(hasTy) ? tail(args) : args);
    const bop = (pairp(rem) ? head(rem) : null);
    const bty = (pairp(rem) ? xaAirVOpType(bop, valtbl) : null);
    const oty = ((pairp(rem) && pairp(tail(rem))) ? xaAirVOpType(nth(1n, rem), valtbl) : null);
    const vop = ((pairp(rem) && pairp(tail(tail(rem)))) ? nth(2n, rem) : null);
    const vty = xaAirVOpType(vop, valtbl);
    const e1 = (
      (ndsts === 0n)
        ? errs
        : xaAirVPushErr(errs, fnName, blkName, src, (opstr + " cannot have dsts"))
    );
    const e2 = (
      ((!(bty === null)) &&
        (al_truthy(xaAirVTypeIsP(bty, "val")) || al_truthy(xaAirVTypeIsP(bty, "ptr"))))
        ? e1
        : xaAirVPushErr(e1, fnName, blkName, src, (opstr + " base must be val or ptr"))
    );
    const e3 = (
      ((!(oty === null)) && al_truthy(xaAirVTypeIsP(oty, "i64")))
        ? e2
        : xaAirVPushErr(e2, fnName, blkName, src, (opstr + " offset must be i64"))
    );
    const e4 = xaAirVCheckMutBase(
      bop,
      privP,
      fnName,
      blkName,
      src,
      opstr,
      (
        ((!(vty === null)) && ((mty === null) || al_truthy(xaAirTypeEqP(vty, mty))))
          ? e3
          : xaAirVPushErr(e3, fnName, blkName, src, (opstr + " stored value mismatches imm-type"))
      )
    );
    if ((al_truthy(xaAirVTypeIsP(mty, "val")) && (!(al_truthy(xaAirVOpIsValP(vop, valtbl, dataMap)))))) {
      return xaAirVPushErr(e4, fnName, blkName, src, (opstr + " val store requires tagged val operand"));
    } else {
      return e4;
    }
  } else if (al_equal(opstr, "l.storex")) {
    const hasTy = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")));
    const mty = (al_truthy(hasTy) ? xaAirVOpArg1(head(args)) : null);
    const rem = (al_truthy(hasTy) ? tail(args) : args);
    const bop = (pairp(rem) ? head(rem) : null);
    const bty = (pairp(rem) ? xaAirVOpType(bop, valtbl) : null);
    const ity = ((pairp(rem) && pairp(tail(rem))) ? xaAirVOpType(nth(1n, rem), valtbl) : null);
    const vop = (pairp(rem) ? head(reverse(rem)) : null);
    const vty = xaAirVOpType(vop, valtbl);
    const e1 = ((ndsts === 0n) ? errs : xaAirVPushErr(errs, fnName, blkName, src, "l.storex cannot have dsts"));
    const e2 = (
      ((!(bty === null)) &&
        (al_truthy(xaAirVTypeIsP(bty, "val")) || al_truthy(xaAirVTypeIsP(bty, "ptr"))))
        ? e1
        : xaAirVPushErr(e1, fnName, blkName, src, "l.storex base must be val or ptr")
    );
    const e3 = xaAirVCheckIdxTail(
      rem,
      true,
      valtbl,
      fnName,
      blkName,
      src,
      "l.storex",
      (
        ((!(ity === null)) && al_truthy(xaAirVTypeIsP(ity, "i64")))
          ? e2
          : xaAirVPushErr(e2, fnName, blkName, src, "l.storex index must be i64")
      )
    );
    const e4 = xaAirVCheckMutBase(
      bop,
      privP,
      fnName,
      blkName,
      src,
      "l.storex",
      (
        ((!(vty === null)) && ((mty === null) || al_truthy(xaAirTypeEqP(vty, mty))))
          ? e3
          : xaAirVPushErr(e3, fnName, blkName, src, "l.storex stored value mismatches imm-type")
      )
    );
    if ((al_truthy(xaAirVTypeIsP(mty, "val")) && (!(al_truthy(xaAirVOpIsValP(vop, valtbl, dataMap)))))) {
      return xaAirVPushErr(e4, fnName, blkName, src, "l.storex val store requires tagged val operand");
    } else {
      return e4;
    }
  } else if (al_equal(opstr, "l.store.wb")) {
    const mops = xaAirVMemOperands(args);
    const mty = nth(0n, mops);
    const baseOp = nth(1n, mops);
    const offOp = nth(2n, mops);
    const valOp = nth(3n, mops);
    const bty = xaAirVOpType(baseOp, valtbl);
    const oty = xaAirVOpType(offOp, valtbl);
    const e1 = (
      (ndsts === 0n)
        ? errs
        : xaAirVPushErr(errs, fnName, blkName, src, "l.store.wb cannot have dsts")
    );
    const e2 = (
      ((mty === null) || al_truthy(xaAirVTypeIsP(mty, "val")))
        ? e1
        : xaAirVPushErr(e1, fnName, blkName, src, "l.store.wb imm-type must be val")
    );
    const e3 = (
      ((!(bty === null)) &&
        (al_truthy(xaAirVTypeIsP(bty, "val")) || al_truthy(xaAirVTypeIsP(bty, "ptr"))))
        ? e2
        : xaAirVPushErr(e2, fnName, blkName, src, "l.store.wb base must be val or ptr")
    );
    const e4 = (
      ((!(oty === null)) && al_truthy(xaAirVTypeIsP(oty, "i64")))
        ? e3
        : xaAirVPushErr(e3, fnName, blkName, src, "l.store.wb offset must be i64")
    );
    const e5 = (
      al_truthy(xaAirVOpIsValP(valOp, valtbl, dataMap))
        ? e4
        : xaAirVPushErr(e4, fnName, blkName, src, "l.store.wb value must have tagged val type")
    );
    if ((al_eq(xaAirVOpTag(baseOp), sym("imm-data")) ||
      (al_eq(xaAirVOpTag(baseOp), sym("var")) &&
        al_truthy(xaAirVValImmutableP(xaAirVOpArg1(baseOp), valtbl, blocks))))) {
      return xaAirVPushErr(e5, fnName, blkName, src, "l.store.wb illegal on immutable or constant base");
    } else {
      return e5;
    }
  } else {
    return errs;
  }
}

/** True for opcodes handled by xa-air-v-check-inst-typing-conv. */
export function xaAirVTypingConvOpP(opstr: unknown): boolean {
  return (
    al_equal(opstr, "l.bitcast") ||
    (
      al_equal(opstr, "l.val.bits") ||
      (
        al_equal(opstr, "l.fix.word") ||
        (
          al_equal(opstr, "l.alloc") ||
          (
            al_equal(opstr, "l.alloc.fill") ||
            (
              al_equal(opstr, "l.tag") ||
              (
                al_equal(opstr, "l.addr") ||
                (
                  al_equal(opstr, "l.add") ||
                  (
                    al_equal(opstr, "l.sub") ||
                    (
                      al_equal(opstr, "l.mul") ||
                      (
                        al_equal(opstr, "l.and") ||
                        (
                          al_equal(opstr, "l.or") ||
                          (
                            al_equal(opstr, "l.xor") ||
                            (
                              al_equal(opstr, "l.shl") ||
                              (
                                al_equal(opstr, "l.shr") ||
                                (
                                  al_equal(opstr, "l.sar") ||
                                  (
                                    al_equal(opstr, "l.sdiv") ||
                                    (
                                      al_equal(opstr, "l.udiv") ||
                                      (
                                        al_equal(opstr, "l.srem") ||
                                        (
                                          al_equal(opstr, "l.urem") ||
                                          (
                                            al_equal(opstr, "l.mulh") ||
                                            (
                                              al_equal(opstr, "l.umulh") ||
                                              (
                                                al_equal(opstr, "l.not") ||
                                                (
                                                  al_equal(opstr, "l.neg") ||
                                                  (
                                                    al_equal(opstr, "l.popcnt") ||
                                                    (
                                                      al_equal(opstr, "l.clz") ||
                                                      (
                                                        al_equal(opstr, "l.ctz") ||
                                                        (
                                                          al_equal(opstr, "l.bswap") ||
                                                          (
                                                            al_equal(opstr, "l.rotr32") ||
                                                            (
                                                              al_equal(opstr, "l.zext") ||
                                                              (
                                                                al_equal(opstr, "l.sext") ||
                                                                (
                                                                  al_equal(opstr, "l.trunc") ||
                                                                  (
                                                                    al_equal(opstr, "l.add.ovf") ||
                                                                    (
                                                                      al_equal(opstr, "l.sub.ovf") ||
                                                                      (al_equal(opstr, "l.mul.ovf") || (al_equal(opstr, "l.add.c") || al_equal(opstr, "l.sub.c")))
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
          )
        )
      )
    )
  );
}

/** Bitcasts, scalar conversions, allocations, tags, and raw-integer ALU ops. */
export function xaAirVCheckInstTypingConv(inst: unknown, valtbl: unknown, blocks: unknown, dataMap: unknown, fnMap: unknown, privP: unknown, fnName: unknown, blkName: unknown, errs: unknown): unknown {
  const opstr = al_str(xaAirInstOp(inst));
  const args = xaAirInstArgs(inst);
  const dsts = xaAirInstDsts(inst);
  const src = xaAirInstSrc(inst);
  const ndsts = xaListLen(dsts);
  const d0ty = (pairp(dsts) ? xaAirVDstType(head(dsts)) : null);
  if (al_equal(opstr, "l.bitcast")) {
    const hasTy = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")));
    const mty = (al_truthy(hasTy) ? xaAirVOpArg1(head(args)) : null);
    const srcOp = (al_truthy(hasTy) ? (pairp(tail(args)) ? nth(1n, args) : null) : head(args));
    const sty = xaAirVOpType(srcOp, valtbl);
    const e1 = ((ndsts === 1n) ? errs : xaAirVPushErr(errs, fnName, blkName, src, "l.bitcast requires 1 dst"));
    const e2 = (
      ((mty === null) || (d0ty === null) || al_truthy(xaAirTypeEqP(d0ty, mty)))
        ? e1
        : xaAirVPushErr(e1, fnName, blkName, src, "l.bitcast dst type mismatches imm-type")
    );
    const badD = (
      (d0ty === null)
        ? true
        : al_or(
          xaAirVTypeIsP(d0ty, "val"),
          () => al_or(
            xaAirVTypeIsP(d0ty, "ptr"),
            () => al_or(xaAirVTypeIsP(d0ty, "b1"), () => xaAirVVecTypeP(d0ty))
          )
        )
    );
    const badS = (
      (sty === null)
        ? true
        : al_or(
          xaAirVTypeIsP(sty, "val"),
          () => al_or(
            xaAirVTypeIsP(sty, "ptr"),
            () => al_or(xaAirVTypeIsP(sty, "b1"), () => xaAirVVecTypeP(sty))
          )
        )
    );
    if ((al_truthy(badD) || al_truthy(badS) || (!(xaAirTypeBytes(d0ty) === xaAirTypeBytes(sty))))) {
      return xaAirVPushErr(
        e2,
        fnName,
        blkName,
        src,
        xaCat4("Illegal l.bitcast between ", formatSexp(sty), " and ", formatSexp(d0ty))
      );
    } else {
      return e2;
    }
  } else if (al_equal(opstr, "l.val.bits")) {
    const vty = (pairp(args) ? xaAirVOpType(nth(0n, args), valtbl) : null);
    const e1 = (
      ((ndsts === 1n) && al_truthy(xaAirVTypeIsP(d0ty, "i64")))
        ? errs
        : xaAirVPushErr(errs, fnName, blkName, src, "l.val.bits must produce 1 i64 dst")
    );
    if (((!(vty === null)) && al_truthy(xaAirVTypeIsP(vty, "val")))) {
      return e1;
    } else {
      return xaAirVPushErr(e1, fnName, blkName, src, "l.val.bits arg0 must have type val");
    }
  } else if (al_equal(opstr, "l.fix.word")) {
    const wty = (pairp(args) ? xaAirVOpType(nth(0n, args), valtbl) : null);
    const e1 = (
      ((ndsts === 1n) && al_truthy(xaAirVTypeIsP(d0ty, "val")))
        ? errs
        : xaAirVPushErr(errs, fnName, blkName, src, "l.fix.word must produce 1 val dst")
    );
    if (((!(wty === null)) && al_truthy(xaAirVTypeIsP(wty, "i64")))) {
      return e1;
    } else {
      return xaAirVPushErr(e1, fnName, blkName, src, "l.fix.word arg0 must have type i64");
    }
  } else if ((al_equal(opstr, "l.alloc") || al_equal(opstr, "l.alloc.fill"))) {
    const nty = (pairp(args) ? xaAirVOpType(nth(0n, args), valtbl) : null);
    const hty = ((pairp(args) && pairp(tail(args))) ? xaAirVOpType(nth(1n, args), valtbl) : null);
    const e1 = (
      ((ndsts === 1n) && al_truthy(xaAirVTypeIsP(d0ty, "ptr")))
        ? errs
        : xaAirVPushErr(errs, fnName, blkName, src, (opstr + " must produce 1 ptr dst"))
    );
    const e2 = (
      ((!(nty === null)) && al_truthy(xaAirVTypeIsP(nty, "i64")))
        ? e1
        : xaAirVPushErr(e1, fnName, blkName, src, (opstr + " size must be i64"))
    );
    const e3 = (
      ((!(hty === null)) && al_truthy(xaAirVTypeIsP(hty, "i64")))
        ? e2
        : xaAirVPushErr(e2, fnName, blkName, src, (opstr + " header must be i64"))
    );
    if (al_equal(opstr, "l.alloc.fill")) {
      const fty = ((pairp(args) && pairp(tail(tail(args)))) ? xaAirVOpType(nth(2n, args), valtbl) : null);
      if (((fty === null) || al_truthy(xaAirVVecTypeP(fty)) || al_truthy(xaAirVTypeIsP(fty, "ptr")))) {
        return xaAirVPushErr(e3, fnName, blkName, src, "l.alloc.fill fill operand must be a non-ptr scalar or val");
      } else {
        return e3;
      }
    } else {
      return e3;
    }
  } else if (al_equal(opstr, "l.tag")) {
    const pty = (pairp(args) ? xaAirVOpType(nth(0n, args), valtbl) : null);
    const tOp = ((pairp(args) && pairp(tail(args))) ? nth(1n, args) : null);
    const e1 = (
      ((ndsts === 1n) && al_truthy(xaAirVTypeIsP(d0ty, "val")))
        ? errs
        : xaAirVPushErr(errs, fnName, blkName, src, "l.tag must produce 1 val dst")
    );
    const e2 = (
      ((!(pty === null)) && al_truthy(xaAirVTypeIsP(pty, "ptr")))
        ? e1
        : xaAirVPushErr(e1, fnName, blkName, src, "l.tag arg0 must have type ptr")
    );
    if (al_eq(xaAirVOpTag(tOp), sym("imm-i"))) {
      const tg = xaAirVOpArg1(tOp);
      if (((tg >= 1n) && (tg <= 6n))) {
        return e2;
      } else {
        return xaAirVPushErr(e2, fnName, blkName, src, ("l.tag immediate tag must be in 1..6, got " + al_str(tg)));
      }
    } else {
      return xaAirVPushErr(e2, fnName, blkName, src, "l.tag arg1 must be imm-i in 1..6");
    }
  } else if (al_equal(opstr, "l.addr")) {
    const vty = (pairp(args) ? xaAirVOpType(nth(0n, args), valtbl) : null);
    const e1 = (
      ((ndsts === 1n) && al_truthy(xaAirVTypeIsP(d0ty, "ptr")))
        ? errs
        : xaAirVPushErr(errs, fnName, blkName, src, "l.addr must produce 1 ptr dst")
    );
    if (((!(vty === null)) && al_truthy(xaAirVTypeIsP(vty, "val")))) {
      return e1;
    } else {
      return xaAirVPushErr(e1, fnName, blkName, src, "l.addr arg0 must have type val");
    }
  } else if ((al_equal(opstr, "l.add") ||
    al_equal(opstr, "l.sub") ||
    al_equal(opstr, "l.mul") ||
    al_equal(opstr, "l.and") ||
    al_equal(opstr, "l.or") ||
    al_equal(opstr, "l.xor") ||
    al_equal(opstr, "l.shl") ||
    al_equal(opstr, "l.shr") ||
    al_equal(opstr, "l.sar") ||
    al_equal(opstr, "l.sdiv") ||
    al_equal(opstr, "l.udiv") ||
    al_equal(opstr, "l.srem") ||
    al_equal(opstr, "l.urem") ||
    al_equal(opstr, "l.mulh") ||
    al_equal(opstr, "l.umulh") ||
    al_equal(opstr, "l.not") ||
    al_equal(opstr, "l.neg") ||
    al_equal(opstr, "l.popcnt") ||
    al_equal(opstr, "l.clz") ||
    al_equal(opstr, "l.ctz") ||
    al_equal(opstr, "l.bswap") ||
    al_equal(opstr, "l.rotr32"))) {
    const e1 = (
      ((ndsts === 1n) && al_truthy(xaAirVRawIntTypeP(d0ty)))
        ? errs
        : xaAirVPushErr(errs, fnName, blkName, src, (opstr + " must produce 1 raw integer dst"))
    );
    return xaAirVCheckAllArgsRawInt(args, valtbl, fnName, blkName, src, opstr, e1);
  } else if ((al_equal(opstr, "l.zext") || al_equal(opstr, "l.sext") || al_equal(opstr, "l.trunc"))) {
    const hasTy = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")));
    const mty = (al_truthy(hasTy) ? xaAirVOpArg1(head(args)) : null);
    const srcOp = (al_truthy(hasTy) ? (pairp(tail(args)) ? nth(1n, args) : null) : head(args));
    const sty = xaAirVOpType(srcOp, valtbl);
    const e1 = (
      ((ndsts === 1n) && al_truthy(xaAirVRawIntTypeP(d0ty)))
        ? errs
        : xaAirVPushErr(errs, fnName, blkName, src, (opstr + " must produce 1 raw integer dst"))
    );
    const e2 = (
      ((mty === null) || (d0ty === null) || al_truthy(xaAirTypeEqP(d0ty, mty)))
        ? e1
        : xaAirVPushErr(e1, fnName, blkName, src, (opstr + " dst type mismatches imm-type"))
    );
    if (((!(sty === null)) &&
      (al_truthy(xaAirVRawIntTypeP(sty)) ||
        (al_equal(opstr, "l.zext") && al_truthy(xaAirVTypeIsP(sty, "b1")))))) {
      return e2;
    } else {
      return xaAirVPushErr(e2, fnName, blkName, src, (opstr + " invalid source type " + formatSexp(sty)));
    }
  } else if ((al_equal(opstr, "l.add.ovf") ||
    al_equal(opstr, "l.sub.ovf") ||
    al_equal(opstr, "l.mul.ovf") ||
    al_equal(opstr, "l.add.c") ||
    al_equal(opstr, "l.sub.c"))) {
    const e1 = (
      ((ndsts === 2n) &&
        al_truthy(xaAirVTypeIsP(xaAirVDstType(nth(0n, dsts)), "i64")) &&
        al_truthy(xaAirVTypeIsP(xaAirVDstType(nth(1n, dsts)), "b1")))
        ? errs
        : xaAirVPushErr(errs, fnName, blkName, src, (opstr + " must have dsts (i64 b1)"))
    );
    return xaAirVCheckAllArgsType(args, "i64", valtbl, fnName, blkName, src, opstr, e1);
  } else {
    return errs;
  }
}

/** True for opcodes handled by xa-air-v-check-inst-typing-cmp. */
export function xaAirVTypingCmpOpP(opstr: unknown): boolean {
  return (
    al_equal(opstr, "l.eq") ||
    (
      al_equal(opstr, "l.ne") ||
      (
        al_equal(opstr, "l.lt") ||
        (
          al_equal(opstr, "l.le") ||
          (
            al_equal(opstr, "l.gt") ||
            (
              al_equal(opstr, "l.ge") ||
              (
                al_equal(opstr, "l.ult") ||
                (
                  al_equal(opstr, "l.ule") ||
                  (
                    al_equal(opstr, "l.ugt") ||
                    (
                      al_equal(opstr, "l.uge") ||
                      (
                        al_equal(opstr, "l.fcmp") ||
                        (
                          al_equal(opstr, "l.select") ||
                          (
                            al_equal(opstr, "l.fadd") ||
                            (
                              al_equal(opstr, "l.fsub") ||
                              (
                                al_equal(opstr, "l.fmul") ||
                                (
                                  al_equal(opstr, "l.fdiv") ||
                                  (
                                    al_equal(opstr, "l.fsqrt") ||
                                    (
                                      al_equal(opstr, "l.ffloor") ||
                                      (
                                        al_equal(opstr, "l.fceil") ||
                                        (
                                          al_equal(opstr, "l.ftrunc") ||
                                          (
                                            al_equal(opstr, "l.fma") ||
                                            (
                                              al_equal(opstr, "l.fmsub") ||
                                              (
                                                al_equal(opstr, "l.fmin") ||
                                                (
                                                  al_equal(opstr, "l.fmax") ||
                                                  (
                                                    al_equal(opstr, "l.cvt.i64.f64") ||
                                                    (
                                                      al_equal(opstr, "l.cvt.f64.i64") ||
                                                      (
                                                        al_equal(opstr, "l.cvt.f32.f64") ||
                                                        (
                                                          al_equal(opstr, "l.cvt.f64.f32") ||
                                                          (al_equal(opstr, "l.cas") || (al_equal(opstr, "l.xchg") || al_equal(opstr, "l.xadd")))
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

/** Comparisons, float arithmetic, conversions, and atomic compare-exchange ops. */
export function xaAirVCheckInstTypingCmp(inst: unknown, valtbl: unknown, blocks: unknown, dataMap: unknown, fnMap: unknown, privP: unknown, fnName: unknown, blkName: unknown, errs: unknown): unknown {
  const opstr = al_str(xaAirInstOp(inst));
  const args = xaAirInstArgs(inst);
  const dsts = xaAirInstDsts(inst);
  const src = xaAirInstSrc(inst);
  const ndsts = xaListLen(dsts);
  const d0ty = (pairp(dsts) ? xaAirVDstType(head(dsts)) : null);
  if ((al_equal(opstr, "l.eq") ||
    al_equal(opstr, "l.ne") ||
    al_equal(opstr, "l.lt") ||
    al_equal(opstr, "l.le") ||
    al_equal(opstr, "l.gt") ||
    al_equal(opstr, "l.ge") ||
    al_equal(opstr, "l.ult") ||
    al_equal(opstr, "l.ule") ||
    al_equal(opstr, "l.ugt") ||
    al_equal(opstr, "l.uge"))) {
    const e1 = (
      ((ndsts === 1n) && al_truthy(xaAirVTypeIsP(d0ty, "b1")))
        ? errs
        : xaAirVPushErr(errs, fnName, blkName, src, (opstr + " must produce 1 b1 dst"))
    );
    return xaAirVCheckAllArgsIntOrPtr(args, valtbl, fnName, blkName, src, opstr, e1);
  } else if (al_equal(opstr, "l.fcmp")) {
    return xaAirVCheckFcmp(args, ndsts, d0ty, valtbl, fnName, blkName, src, errs);
  } else if (al_equal(opstr, "l.select")) {
    const cty = (pairp(args) ? xaAirVOpType(nth(0n, args), valtbl) : null);
    const t1 = ((pairp(args) && pairp(tail(args))) ? xaAirVOpType(nth(1n, args), valtbl) : null);
    const t2 = ((pairp(args) && pairp(tail(tail(args)))) ? xaAirVOpType(nth(2n, args), valtbl) : null);
    const e1 = ((ndsts === 1n) ? errs : xaAirVPushErr(errs, fnName, blkName, src, "l.select requires 1 dst"));
    const e2 = (
      ((!(cty === null)) && al_truthy(xaAirVTypeIsP(cty, "b1")))
        ? e1
        : xaAirVPushErr(e1, fnName, blkName, src, "l.select cond must be b1")
    );
    if (((!(d0ty === null)) &&
      (!(t1 === null)) &&
      (!(t2 === null)) &&
      al_truthy(xaAirTypeEqP(d0ty, t1)) &&
      al_truthy(xaAirTypeEqP(d0ty, t2)))) {
      return e2;
    } else {
      return xaAirVPushErr(e2, fnName, blkName, src, "l.select arm types must match dst type");
    }
  } else if ((al_equal(opstr, "l.fadd") ||
    al_equal(opstr, "l.fsub") ||
    al_equal(opstr, "l.fmul") ||
    al_equal(opstr, "l.fdiv") ||
    al_equal(opstr, "l.fsqrt") ||
    al_equal(opstr, "l.fma") ||
    al_equal(opstr, "l.fmsub"))) {
    const e1 = (
      ((ndsts === 1n) && al_truthy(xaAirVFloatTypeP(d0ty)))
        ? errs
        : xaAirVPushErr(errs, fnName, blkName, src, (opstr + " must produce 1 float dst"))
    );
    return xaAirVCheckAllArgsType(args, d0ty, valtbl, fnName, blkName, src, opstr, e1);
  } else if ((al_equal(opstr, "l.fmin") ||
    al_equal(opstr, "l.fmax") ||
    al_equal(opstr, "l.ffloor") ||
    al_equal(opstr, "l.fceil") ||
    al_equal(opstr, "l.ftrunc"))) {
    const e1 = (
      ((ndsts === 1n) && al_truthy(xaAirVTypeIsP(d0ty, "f64")))
        ? errs
        : xaAirVPushErr(errs, fnName, blkName, src, (opstr + " must produce 1 f64 dst"))
    );
    return xaAirVCheckAllArgsType(args, "f64", valtbl, fnName, blkName, src, opstr, e1);
  } else if (al_equal(opstr, "l.cvt.i64.f64")) {
    const e1 = (
      ((ndsts === 1n) && al_truthy(xaAirVTypeIsP(d0ty, "i64")))
        ? errs
        : xaAirVPushErr(errs, fnName, blkName, src, "l.cvt.i64.f64 must produce i64")
    );
    return xaAirVCheckAllArgsType(args, "f64", valtbl, fnName, blkName, src, opstr, e1);
  } else if (al_equal(opstr, "l.cvt.f64.i64")) {
    const e1 = (
      ((ndsts === 1n) && al_truthy(xaAirVTypeIsP(d0ty, "f64")))
        ? errs
        : xaAirVPushErr(errs, fnName, blkName, src, "l.cvt.f64.i64 must produce f64")
    );
    return xaAirVCheckAllArgsType(args, "i64", valtbl, fnName, blkName, src, opstr, e1);
  } else if (al_equal(opstr, "l.cvt.f32.f64")) {
    const e1 = (
      ((ndsts === 1n) && al_truthy(xaAirVTypeIsP(d0ty, "f32")))
        ? errs
        : xaAirVPushErr(errs, fnName, blkName, src, "l.cvt.f32.f64 must produce f32")
    );
    return xaAirVCheckAllArgsType(args, "f64", valtbl, fnName, blkName, src, opstr, e1);
  } else if (al_equal(opstr, "l.cvt.f64.f32")) {
    const e1 = (
      ((ndsts === 1n) && al_truthy(xaAirVTypeIsP(d0ty, "f64")))
        ? errs
        : xaAirVPushErr(errs, fnName, blkName, src, "l.cvt.f64.f32 must produce f64")
    );
    return xaAirVCheckAllArgsType(args, "f32", valtbl, fnName, blkName, src, opstr, e1);
  } else if (al_equal(opstr, "l.cas")) {
    const hasTy = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")));
    const mty = (al_truthy(hasTy) ? xaAirVOpArg1(head(args)) : null);
    const rem = (al_truthy(hasTy) ? tail(args) : args);
    const bty = (pairp(rem) ? xaAirVOpType(nth(0n, rem), valtbl) : null);
    const oty = ((pairp(rem) && pairp(tail(rem))) ? xaAirVOpType(nth(1n, rem), valtbl) : null);
    const oldty = ((pairp(rem) && pairp(tail(tail(rem)))) ? xaAirVOpType(nth(2n, rem), valtbl) : null);
    const newty = ((pairp(rem) && pairp(tail(tail(tail(rem))))) ? xaAirVOpType(nth(3n, rem), valtbl) : null);
    const e1 = (
      ((ndsts === 1n) || (ndsts === 2n))
        ? errs
        : xaAirVPushErr(errs, fnName, blkName, src, "l.cas must have 1 or 2 dsts")
    );
    const e2 = (
      ((!(bty === null)) &&
        (al_truthy(xaAirVTypeIsP(bty, "val")) || al_truthy(xaAirVTypeIsP(bty, "ptr"))))
        ? e1
        : xaAirVPushErr(e1, fnName, blkName, src, "l.cas base must be val or ptr")
    );
    const e3 = (
      ((!(oty === null)) && al_truthy(xaAirVTypeIsP(oty, "i64")))
        ? e2
        : xaAirVPushErr(e2, fnName, blkName, src, "l.cas offset must be i64")
    );
    const e3b = xaAirVCheckMutBase((pairp(rem) ? nth(0n, rem) : null), privP, fnName, blkName, src, "l.cas", e3);
    if (((!(mty === null)) &&
      (!(oldty === null)) &&
      (!(newty === null)) &&
      al_truthy(xaAirTypeEqP(oldty, mty)) &&
      al_truthy(xaAirTypeEqP(newty, mty)))) {
      return e3b;
    } else {
      return xaAirVPushErr(e3b, fnName, blkName, src, "l.cas old/new types must match imm-type");
    }
  } else if ((al_equal(opstr, "l.xchg") || al_equal(opstr, "l.xadd"))) {
    const hasTy = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")));
    const mty = (al_truthy(hasTy) ? xaAirVOpArg1(head(args)) : null);
    const rem = (al_truthy(hasTy) ? tail(args) : args);
    const bty = (pairp(rem) ? xaAirVOpType(nth(0n, rem), valtbl) : null);
    const oty = ((pairp(rem) && pairp(tail(rem))) ? xaAirVOpType(nth(1n, rem), valtbl) : null);
    const vty = ((pairp(rem) && pairp(tail(tail(rem)))) ? xaAirVOpType(nth(2n, rem), valtbl) : null);
    const e1 = (
      ((ndsts === 1n) && ((mty === null) || al_truthy(xaAirTypeEqP(d0ty, mty))))
        ? errs
        : xaAirVPushErr(errs, fnName, blkName, src, (opstr + " dst must match imm-type"))
    );
    const e2 = (
      ((!(bty === null)) &&
        (al_truthy(xaAirVTypeIsP(bty, "val")) || al_truthy(xaAirVTypeIsP(bty, "ptr"))))
        ? e1
        : xaAirVPushErr(e1, fnName, blkName, src, (opstr + " base must be val or ptr"))
    );
    const e3 = (
      ((!(oty === null)) && al_truthy(xaAirVTypeIsP(oty, "i64")))
        ? e2
        : xaAirVPushErr(e2, fnName, blkName, src, (opstr + " offset must be i64"))
    );
    const e3b = xaAirVCheckMutBase((pairp(rem) ? nth(0n, rem) : null), privP, fnName, blkName, src, opstr, e3);
    if (((!(vty === null)) && ((mty === null) || al_truthy(xaAirTypeEqP(vty, mty))))) {
      return e3b;
    } else {
      return xaAirVPushErr(e3b, fnName, blkName, src, (opstr + " value must match imm-type"));
    }
  } else {
    return errs;
  }
}

/** True for opcodes handled by xa-air-v-check-inst-typing-h. */
export function xaAirVTypingHOpP(opstr: unknown): boolean {
  return (
    al_equal(opstr, "h.refine") ||
    (
      al_equal(opstr, "h.f64.unbox") ||
      (
        al_equal(opstr, "h.f64.box") ||
        (
          al_equal(opstr, "h.is") ||
          (
            al_equal(opstr, "h.null?") ||
            (
              al_equal(opstr, "h.fx.eq") ||
              (
                al_equal(opstr, "h.fx.lt") ||
                (
                  al_equal(opstr, "h.fx.le") ||
                  (
                    al_equal(opstr, "h.fx.gt") ||
                    (
                      al_equal(opstr, "h.fx.ge") ||
                      (
                        al_equal(opstr, "h.num.eq") ||
                        (
                          al_equal(opstr, "h.lt") ||
                          (
                            al_equal(opstr, "h.le") ||
                            (
                              al_equal(opstr, "h.gt") ||
                              (
                                al_equal(opstr, "h.ge") ||
                                (
                                  al_equal(opstr, "h.eq") ||
                                  (
                                    al_equal(opstr, "h.ne") ||
                                    (
                                      al_equal(opstr, "h.equal") ||
                                      (
                                        al_equal(opstr, "h.const") ||
                                        (
                                          al_equal(opstr, "h.check") ||
                                          (
                                            al_equal(opstr, "h.add") ||
                                            (
                                              al_equal(opstr, "h.sub") ||
                                              (
                                                al_equal(opstr, "h.mul") ||
                                                (
                                                  al_equal(opstr, "h.div") ||
                                                  (
                                                    al_equal(opstr, "h.mod") ||
                                                    (
                                                      al_equal(opstr, "h.fx.add") ||
                                                      (
                                                        al_equal(opstr, "h.fx.sub") ||
                                                        (
                                                          al_equal(opstr, "h.fx.mul") ||
                                                          (
                                                            al_equal(opstr, "h.fx.div") ||
                                                            (
                                                              al_equal(opstr, "h.fx.mod") ||
                                                              (
                                                                al_equal(opstr, "h.fx.and") ||
                                                                (
                                                                  al_equal(opstr, "h.fx.or") ||
                                                                  (
                                                                    al_equal(opstr, "h.fx.xor") ||
                                                                    (
                                                                      al_equal(opstr, "h.fx.shl") ||
                                                                      (
                                                                        al_equal(opstr, "h.fx.shr") ||
                                                                        (
                                                                          al_equal(opstr, "h.cons") ||
                                                                          (
                                                                            al_equal(opstr, "h.car") ||
                                                                            (
                                                                              al_equal(opstr, "h.cdr") ||
                                                                              (
                                                                                al_equal(opstr, "h.vec.new") ||
                                                                                (
                                                                                  al_equal(opstr, "h.vec.len") ||
                                                                                  (
                                                                                    al_equal(opstr, "h.str.len") ||
                                                                                    (
                                                                                      al_equal(opstr, "h.str.cat") ||
                                                                                      (
                                                                                        al_equal(opstr, "h.map.get") ||
                                                                                        (
                                                                                          al_equal(opstr, "h.map.put") ||
                                                                                          (
                                                                                            al_equal(opstr, "h.map.put.reuse") ||
                                                                                            (
                                                                                              al_equal(opstr, "h.rev.reuse") ||
                                                                                              (
                                                                                                al_equal(opstr, "h.vec.ref") ||
                                                                                                (
                                                                                                  al_equal(opstr, "h.vec.set") ||
                                                                                                  (
                                                                                                    al_equal(opstr, "h.vec.set.reuse") ||
                                                                                                    (al_equal(opstr, "h.str.byte") || al_equal(opstr, "h.arena.exit"))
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

/** AIR-H value, unboxing, checked, vector, and arena-exit ops. */
export function xaAirVCheckInstTypingH(inst: unknown, valtbl: unknown, blocks: unknown, dataMap: unknown, fnMap: unknown, privP: unknown, fnName: unknown, blkName: unknown, errs: unknown): unknown {
  const opstr = al_str(xaAirInstOp(inst));
  const args = xaAirInstArgs(inst);
  const dsts = xaAirInstDsts(inst);
  const src = xaAirInstSrc(inst);
  const ndsts = xaListLen(dsts);
  const d0ty = (pairp(dsts) ? xaAirVDstType(head(dsts)) : null);
  if (al_equal(opstr, "h.refine")) {
    const a0 = (pairp(args) ? nth(0n, args) : null);
    const a1 = ((pairp(args) && pairp(tail(args))) ? nth(1n, args) : null);
    const a0ty = xaAirVOpType(a0, valtbl);
    const e1 = (
      ((ndsts === 1n) && (!(a0ty === null)) && al_truthy(xaAirTypeEqP(d0ty, a0ty)))
        ? errs
        : xaAirVPushErr(errs, fnName, blkName, src, "h.refine dst type must match input type")
    );
    if ((al_eq(xaAirVOpTag(a1), sym("imm-fact")) && al_truthy(xaAirFactDynP(xaAirVOpArg1(a1))))) {
      return e1;
    } else {
      return xaAirVPushErr(
        e1,
        fnName,
        blkName,
        src,
        "h.refine fact must be dynamically checkable (unique/young/immutable/noescape forbidden)"
      );
    }
  } else if (al_equal(opstr, "h.f64.unbox")) {
    const e1 = (
      ((ndsts === 1n) && al_truthy(xaAirVTypeIsP(d0ty, "f64")))
        ? errs
        : xaAirVPushErr(errs, fnName, blkName, src, "h.f64.unbox must produce f64")
    );
    return xaAirVCheckAllArgsType(args, "val", valtbl, fnName, blkName, src, opstr, e1);
  } else if (al_equal(opstr, "h.f64.box")) {
    const e1 = (
      ((ndsts === 1n) && al_truthy(xaAirVTypeIsP(d0ty, "val")))
        ? errs
        : xaAirVPushErr(errs, fnName, blkName, src, "h.f64.box must produce val")
    );
    return xaAirVCheckAllArgsType(args, "f64", valtbl, fnName, blkName, src, opstr, e1);
  } else if ((al_equal(opstr, "h.is") ||
    al_equal(opstr, "h.null?") ||
    al_equal(opstr, "h.fx.eq") ||
    al_equal(opstr, "h.fx.lt") ||
    al_equal(opstr, "h.fx.le") ||
    al_equal(opstr, "h.fx.gt") ||
    al_equal(opstr, "h.fx.ge") ||
    al_equal(opstr, "h.num.eq") ||
    al_equal(opstr, "h.lt") ||
    al_equal(opstr, "h.le") ||
    al_equal(opstr, "h.gt") ||
    al_equal(opstr, "h.ge") ||
    al_equal(opstr, "h.eq") ||
    al_equal(opstr, "h.ne") ||
    al_equal(opstr, "h.equal"))) {
    const e1 = (
      ((ndsts === 1n) && al_truthy(xaAirVTypeIsP(d0ty, "b1")))
        ? errs
        : xaAirVPushErr(errs, fnName, blkName, src, (opstr + " must produce b1"))
    );
    const vargs = (
      (al_equal(opstr, "h.is") && pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-kind")))
        ? tail(args)
        : args
    );
    return xaAirVCheckAllArgsType(vargs, "val", valtbl, fnName, blkName, src, opstr, e1);
  } else if (al_equal(opstr, "h.const")) {
    const e1 = (
      ((ndsts === 1n) && al_truthy(xaAirVTypeIsP(d0ty, "val")))
        ? errs
        : xaAirVPushErr(errs, fnName, blkName, src, "h.const must produce 1 val dst")
    );
    const a0 = (pairp(args) ? head(args) : null);
    if (((privP === null) && al_eq(xaAirVOpTag(a0), sym("imm-data")))) {
      const dk = xaSbGetVal(xaAirVOpArg1(a0), dataMap);
      if ((al_truthy(xaAirVDataKindValP(dk)) || al_equal(dk, "f64"))) {
        return e1;
      } else {
        return xaAirVPushErr(e1, fnName, blkName, src, ("h.const cannot load non-val data kind " + al_str(dk)));
      }
    } else {
      return e1;
    }
  } else if ((al_equal(opstr, "h.check") ||
    al_equal(opstr, "h.add") ||
    al_equal(opstr, "h.sub") ||
    al_equal(opstr, "h.mul") ||
    al_equal(opstr, "h.div") ||
    al_equal(opstr, "h.mod") ||
    al_equal(opstr, "h.fx.add") ||
    al_equal(opstr, "h.fx.sub") ||
    al_equal(opstr, "h.fx.mul") ||
    al_equal(opstr, "h.fx.div") ||
    al_equal(opstr, "h.fx.mod") ||
    al_equal(opstr, "h.fx.and") ||
    al_equal(opstr, "h.fx.or") ||
    al_equal(opstr, "h.fx.xor") ||
    al_equal(opstr, "h.fx.shl") ||
    al_equal(opstr, "h.fx.shr") ||
    al_equal(opstr, "h.cons") ||
    al_equal(opstr, "h.car") ||
    al_equal(opstr, "h.cdr") ||
    al_equal(opstr, "h.vec.new") ||
    al_equal(opstr, "h.vec.len") ||
    al_equal(opstr, "h.str.len") ||
    al_equal(opstr, "h.str.cat") ||
    al_equal(opstr, "h.map.get") ||
    al_equal(opstr, "h.map.put") ||
    al_equal(opstr, "h.map.put.reuse") ||
    al_equal(opstr, "h.rev.reuse"))) {
    const e1 = (
      ((ndsts === 1n) && al_truthy(xaAirVTypeIsP(d0ty, "val")))
        ? errs
        : xaAirVPushErr(errs, fnName, blkName, src, (opstr + " must produce 1 val dst"))
    );
    const vargs = (
      (al_equal(opstr, "h.check") && pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-kind")))
        ? tail(args)
        : args
    );
    return xaAirVCheckAllArgsType(vargs, "val", valtbl, fnName, blkName, src, opstr, e1);
  } else if ((al_equal(opstr, "h.vec.ref") ||
    al_equal(opstr, "h.vec.set") ||
    al_equal(opstr, "h.vec.set.reuse") ||
    al_equal(opstr, "h.str.byte"))) {
    const e1 = (
      ((ndsts === 1n) && al_truthy(xaAirVTypeIsP(d0ty, "val")))
        ? errs
        : xaAirVPushErr(errs, fnName, blkName, src, (opstr + " must produce 1 val dst"))
    );
    const a0ty = (pairp(args) ? xaAirVOpType(nth(0n, args), valtbl) : null);
    const a1ty = ((pairp(args) && pairp(tail(args))) ? xaAirVOpType(nth(1n, args), valtbl) : null);
    const e2 = (
      ((!(a0ty === null)) && al_truthy(xaAirVTypeIsP(a0ty, "val")))
        ? e1
        : xaAirVPushErr(e1, fnName, blkName, src, (opstr + " arg0 must be val"))
    );
    const e3 = (
      ((!(a1ty === null)) &&
        (al_truthy(xaAirVTypeIsP(a1ty, "val")) || al_truthy(xaAirVTypeIsP(a1ty, "i64"))))
        ? e2
        : xaAirVPushErr(e2, fnName, blkName, src, (opstr + " index must be val or i64"))
    );
    if ((al_equal(opstr, "h.vec.set") || al_equal(opstr, "h.vec.set.reuse"))) {
      const a2ty = ((pairp(args) && pairp(tail(tail(args)))) ? xaAirVOpType(nth(2n, args), valtbl) : null);
      if (((!(a2ty === null)) && al_truthy(xaAirVTypeIsP(a2ty, "val")))) {
        return e3;
      } else {
        return xaAirVPushErr(e3, fnName, blkName, src, (opstr + " elem must be val"));
      }
    } else {
      return e3;
    }
  } else if (al_equal(opstr, "h.arena.exit")) {
    const e1 = (
      (ndsts === xaListLen(args))
        ? errs
        : xaAirVPushErr(errs, fnName, blkName, src, "h.arena.exit dst count must equal arg count")
    );
    return xaAirVCheckAllArgsType(args, "val", valtbl, fnName, blkName, src, opstr, e1);
  } else {
    return errs;
  }
}

/** True for opcodes handled by xa-air-v-check-inst-typing-vec-a. */
export function xaAirVTypingVecAOpP(opstr: unknown): boolean {
  return (
    al_equal(opstr, "v.load") ||
    (
      al_equal(opstr, "v.store") ||
      (
        al_equal(opstr, "v.add") ||
        (
          al_equal(opstr, "v.sub") ||
          (
            al_equal(opstr, "v.mul") ||
            (
              al_equal(opstr, "v.min") ||
              (
                al_equal(opstr, "v.max") ||
                (
                  al_equal(opstr, "v.fma") ||
                  (
                    al_equal(opstr, "v.cmpeq") ||
                    (
                      al_equal(opstr, "v.cmpgt") ||
                      (
                        al_equal(opstr, "v.or") ||
                        (
                          al_equal(opstr, "v.and") ||
                          (
                            al_equal(opstr, "v.xor") ||
                            (
                              al_equal(opstr, "v.broadcast") ||
                              (
                                al_equal(opstr, "v.pack") ||
                                (
                                  al_equal(opstr, "v.packh") ||
                                  (al_equal(opstr, "v.widen") || (al_equal(opstr, "v.div") || al_equal(opstr, "v.sqrt")))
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

/** SIMD loads, stores, arithmetic, broadcast, and widen ops. */
export function xaAirVCheckInstTypingVecA(inst: unknown, valtbl: unknown, blocks: unknown, dataMap: unknown, fnMap: unknown, privP: unknown, fnName: unknown, blkName: unknown, errs: unknown): unknown {
  const opstr = al_str(xaAirInstOp(inst));
  const args = xaAirInstArgs(inst);
  const dsts = xaAirInstDsts(inst);
  const src = xaAirInstSrc(inst);
  const ndsts = xaListLen(dsts);
  const d0ty = (pairp(dsts) ? xaAirVDstType(head(dsts)) : null);
  if (al_equal(opstr, "v.load")) {
    const hasTy = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")));
    const mty = (al_truthy(hasTy) ? xaAirVOpArg1(head(args)) : null);
    const rem = (al_truthy(hasTy) ? tail(args) : args);
    const bty = (pairp(rem) ? xaAirVOpType(nth(0n, rem), valtbl) : null);
    const oty = ((pairp(rem) && pairp(tail(rem))) ? xaAirVOpType(nth(1n, rem), valtbl) : null);
    const e1 = (
      ((ndsts === 1n) && al_truthy(xaAirVVecTypeP(d0ty)))
        ? errs
        : xaAirVPushErr(errs, fnName, blkName, src, "v.load must produce vec dst")
    );
    const e2 = (
      ((mty === null) || (d0ty === null) || al_truthy(xaAirTypeEqP(d0ty, mty)))
        ? e1
        : xaAirVPushErr(e1, fnName, blkName, src, "v.load dst mismatches imm-type")
    );
    const e3 = (
      ((!(bty === null)) &&
        (al_truthy(xaAirVTypeIsP(bty, "val")) || al_truthy(xaAirVTypeIsP(bty, "ptr"))))
        ? e2
        : xaAirVPushErr(e2, fnName, blkName, src, "v.load base must be val or ptr")
    );
    if (((!(oty === null)) && al_truthy(xaAirVTypeIsP(oty, "i64")))) {
      return e3;
    } else {
      return xaAirVPushErr(e3, fnName, blkName, src, "v.load offset must be i64");
    }
  } else if (al_equal(opstr, "v.store")) {
    const hasTy = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")));
    const mty = (al_truthy(hasTy) ? xaAirVOpArg1(head(args)) : null);
    const rem = (al_truthy(hasTy) ? tail(args) : args);
    const bty = (pairp(rem) ? xaAirVOpType(nth(0n, rem), valtbl) : null);
    const oty = ((pairp(rem) && pairp(tail(rem))) ? xaAirVOpType(nth(1n, rem), valtbl) : null);
    const vty = ((pairp(rem) && pairp(tail(tail(rem)))) ? xaAirVOpType(nth(2n, rem), valtbl) : null);
    const e1 = ((ndsts === 0n) ? errs : xaAirVPushErr(errs, fnName, blkName, src, "v.store cannot have dsts"));
    const e2 = (
      ((!(bty === null)) &&
        (al_truthy(xaAirVTypeIsP(bty, "val")) || al_truthy(xaAirVTypeIsP(bty, "ptr"))))
        ? e1
        : xaAirVPushErr(e1, fnName, blkName, src, "v.store base must be val or ptr")
    );
    const e3 = (
      ((!(oty === null)) && al_truthy(xaAirVTypeIsP(oty, "i64")))
        ? e2
        : xaAirVPushErr(e2, fnName, blkName, src, "v.store offset must be i64")
    );
    const e3b = xaAirVCheckMutBase((pairp(rem) ? nth(0n, rem) : null), privP, fnName, blkName, src, "v.store", e3);
    if ((al_truthy(xaAirVVecTypeP(vty)) && ((mty === null) || al_truthy(xaAirTypeEqP(vty, mty))))) {
      return e3b;
    } else {
      return xaAirVPushErr(e3b, fnName, blkName, src, "v.store value must be vec matching imm-type");
    }
  } else if ((al_equal(opstr, "v.add") ||
    al_equal(opstr, "v.sub") ||
    al_equal(opstr, "v.mul") ||
    al_equal(opstr, "v.min") ||
    al_equal(opstr, "v.max") ||
    al_equal(opstr, "v.fma") ||
    al_equal(opstr, "v.cmpeq") ||
    al_equal(opstr, "v.cmpgt") ||
    al_equal(opstr, "v.or") ||
    al_equal(opstr, "v.and") ||
    al_equal(opstr, "v.xor"))) {
    const e1 = (
      ((ndsts === 1n) && al_truthy(xaAirVVecTypeP(d0ty)))
        ? errs
        : xaAirVPushErr(errs, fnName, blkName, src, (opstr + " must produce vec dst"))
    );
    return xaAirVCheckAllArgsType(args, d0ty, valtbl, fnName, blkName, src, opstr, e1);
  } else if ((al_equal(opstr, "v.div") || al_equal(opstr, "v.sqrt"))) {
    const e1 = (
      ((ndsts === 1n) &&
        al_truthy(xaAirVVecTypeP(d0ty)) &&
        al_equal(al_str(nth(1n, d0ty)), "f64") &&
        (al_equal(nth(2n, d0ty), 2n) || al_equal(nth(2n, d0ty), 4n)))
        ? errs
        : xaAirVPushErr(
          errs,
          fnName,
          blkName,
          src,
          (opstr + " must produce one (vec f64 2) or (vec f64 4) dst")
        )
    );
    return xaAirVCheckAllArgsType(args, d0ty, valtbl, fnName, blkName, src, opstr, e1);
  } else if ((al_equal(opstr, "v.pack") || al_equal(opstr, "v.packh"))) {
    return xaAirVCheckPack(opstr, ndsts, d0ty, args, valtbl, fnName, blkName, src, errs);
  } else if (al_equal(opstr, "v.broadcast")) {
    const hasTy = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")));
    const srcOp = (al_truthy(hasTy) ? (pairp(tail(args)) ? nth(1n, args) : null) : head(args));
    const sty = xaAirVOpType(srcOp, valtbl);
    const ety = (al_truthy(xaAirVVecTypeP(d0ty)) ? nth(1n, d0ty) : null);
    const e1 = (
      ((ndsts === 1n) && al_truthy(xaAirVVecTypeP(d0ty)))
        ? errs
        : xaAirVPushErr(errs, fnName, blkName, src, "v.broadcast must produce vec dst")
    );
    if (((!(ety === null)) &&
      (!(sty === null)) &&
      (al_truthy(xaAirTypeEqP(sty, ety)) ||
        (al_truthy(xaAirVTypeIsP(sty, "i64")) &&
          (al_equal(ety, "i8") || al_equal(ety, "i16") || al_equal(ety, "i32"))) ||
        (al_equal(ety, "f32") && al_eq(xaAirVOpTag(srcOp), sym("imm-f")))))) {
      return e1;
    } else {
      return xaAirVPushErr(e1, fnName, blkName, src, "v.broadcast arg must match vec element type");
    }
  } else if (al_equal(opstr, "v.widen")) {
    const hasTy = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")));
    const mty = (al_truthy(hasTy) ? xaAirVOpArg1(head(args)) : null);
    const rem = (al_truthy(hasTy) ? tail(args) : args);
    const srcOp = (pairp(rem) ? head(rem) : null);
    const sty = xaAirVOpType(srcOp, valtbl);
    const pairOk = (
      al_truthy(xaAirVVecTypeP(sty))
        ? (
          al_truthy(xaAirVVecTypeP(d0ty))
            ? (
              (
                (al_equal(nth(1n, sty), "f32") && al_equal(nth(1n, d0ty), "f64")) ||
                (al_equal(nth(1n, sty), "i32") && al_equal(nth(1n, d0ty), "i64"))
              ) &&
              al_bool((nth(2n, sty) >= nth(2n, d0ty)))
            )
            : null
        )
        : null
    );
    const e0 = (
      (pairp(rem) && (tail(rem) === null))
        ? errs
        : xaAirVPushErr(errs, fnName, blkName, src, "v.widen expects exactly 1 vector operand")
    );
    const e1 = (
      (ndsts === 1n)
        ? e0
        : xaAirVPushErr(e0, fnName, blkName, src, "v.widen must produce one vec dst")
    );
    const e2 = (
      ((mty === null) || (d0ty === null) || al_truthy(xaAirTypeEqP(d0ty, mty)))
        ? e1
        : xaAirVPushErr(e1, fnName, blkName, src, "v.widen dst mismatches imm-type")
    );
    if (al_truthy(pairOk)) {
      return e2;
    } else {
      return xaAirVPushErr(
        e2,
        fnName,
        blkName,
        src,
        "v.widen needs (vec f32 M)->(vec f64 N) or (vec i32 M)->(vec i64 N), M >= N"
      );
    }
  } else {
    return errs;
  }
}

/** True for opcodes handled by xa-air-v-check-inst-typing-vec-b. */
export function xaAirVTypingVecBOpP(opstr: unknown): boolean {
  return (
    al_equal(opstr, "v.extract") ||
    (
      al_equal(opstr, "v.zeroupper") ||
      (al_equal(opstr, "v.movemask") || al_equal(opstr, "v.reduce"))
    )
  );
}

/** SIMD extract, zeroupper, movemask, and reduce ops. */
export function xaAirVCheckInstTypingVecB(inst: unknown, valtbl: unknown, blocks: unknown, dataMap: unknown, fnMap: unknown, privP: unknown, fnName: unknown, blkName: unknown, errs: unknown): unknown {
  const opstr = al_str(xaAirInstOp(inst));
  const args = xaAirInstArgs(inst);
  const dsts = xaAirInstDsts(inst);
  const src = xaAirInstSrc(inst);
  const ndsts = xaListLen(dsts);
  const d0ty = (pairp(dsts) ? xaAirVDstType(head(dsts)) : null);
  if (al_equal(opstr, "v.extract")) {
    const hasTy = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")));
    const mty = (al_truthy(hasTy) ? xaAirVOpArg1(head(args)) : null);
    const rem = (al_truthy(hasTy) ? tail(args) : args);
    const srcOp = (pairp(rem) ? head(rem) : null);
    const kOp = ((pairp(rem) && pairp(tail(rem))) ? nth(1n, rem) : null);
    const sty = xaAirVOpType(srcOp, valtbl);
    const k = (((!(kOp === null)) && al_eq(xaAirVOpTag(kOp), sym("imm-i"))) ? xaAirVOpArg1(kOp) : -1n);
    const e0 = (
      (al_truthy(hasTy) && (ndsts === 1n) && (!(d0ty === null)) && al_truthy(xaAirTypeEqP(d0ty, mty)))
        ? errs
        : xaAirVPushErr(errs, fnName, blkName, src, "v.extract needs one dst of its imm-type")
    );
    const e1 = (
      (pairp(rem) && pairp(tail(rem)) && (tail(tail(rem)) === null) && (k >= 0n))
        ? e0
        : xaAirVPushErr(e0, fnName, blkName, src, "v.extract expects a vector and an immediate index")
    );
    if ((!al_truthy(xaAirVVecTypeP(sty)))) {
      return xaAirVPushErr(e1, fnName, blkName, src, "v.extract arg must be vec");
    } else if (al_truthy(xaAirVVecTypeP(d0ty))) {
      if ((al_equal(nth(1n, d0ty), nth(1n, sty)) &&
        (al_wrap((nth(2n, d0ty) * al_wrap((k + 1n)))) <= nth(2n, sty)) &&
        al_truthy(xaAirVExtractPartBytesOkP(d0ty)))) {
        return e1;
      } else {
        return xaAirVPushErr(
          e1,
          fnName,
          blkName,
          src,
          "v.extract sub-vector out of range, element mismatch, or not 4, 8 or 16 bytes"
        );
      }
    } else if (((!(d0ty === null)) && al_truthy(xaAirTypeEqP(d0ty, nth(1n, sty))) && (k < nth(2n, sty)))) {
      return e1;
    } else {
      return xaAirVPushErr(e1, fnName, blkName, src, "v.extract lane out of range or element mismatch");
    }
  } else if (al_equal(opstr, "v.zeroupper")) {
    if (((ndsts === 0n) && (args === null))) {
      return errs;
    } else {
      return xaAirVPushErr(errs, fnName, blkName, src, "v.zeroupper takes no operands and no dsts");
    }
  } else if (al_equal(opstr, "v.movemask")) {
    const hasTy = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")));
    const mty = (al_truthy(hasTy) ? xaAirVOpArg1(head(args)) : null);
    const rem = (al_truthy(hasTy) ? tail(args) : args);
    const srcOp = (pairp(rem) ? head(rem) : null);
    const sty = xaAirVOpType(srcOp, valtbl);
    const e0 = (
      (pairp(rem) && (tail(rem) === null))
        ? errs
        : xaAirVPushErr(errs, fnName, blkName, src, "v.movemask expects exactly 1 vector operand")
    );
    const e1 = (
      ((ndsts === 1n) && al_truthy(xaAirVTypeIsP(d0ty, "i64")))
        ? e0
        : xaAirVPushErr(e0, fnName, blkName, src, "v.movemask must produce i64 dst")
    );
    const e2 = (
      ((mty === null) || (sty === null) || al_truthy(xaAirTypeEqP(sty, mty)))
        ? e1
        : xaAirVPushErr(e1, fnName, blkName, src, "v.movemask arg mismatches imm-type")
    );
    if (al_truthy(xaAirVVecTypeP(sty))) {
      return e2;
    } else {
      return xaAirVPushErr(e2, fnName, blkName, src, "v.movemask arg must be vec");
    }
  } else if (al_equal(opstr, "v.reduce")) {
    const hasRop = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-sym")));
    const rop = (al_truthy(hasRop) ? stringDowncase(xaAirVOpArg1(head(args))) : "add");
    const rem0 = (al_truthy(hasRop) ? tail(args) : args);
    const hasTy = (pairp(rem0) && al_eq(xaAirVOpTag(head(rem0)), sym("imm-type")));
    const mty = (al_truthy(hasTy) ? xaAirVOpArg1(head(rem0)) : null);
    const rem = (al_truthy(hasTy) ? tail(rem0) : rem0);
    const srcOp = (pairp(rem) ? head(rem) : null);
    const sty = xaAirVOpType(srcOp, valtbl);
    const e0 = (
      (pairp(rem) && (tail(rem) === null))
        ? errs
        : xaAirVPushErr(errs, fnName, blkName, src, "v.reduce expects exactly 1 vector operand")
    );
    const e1 = (
      ((mty === null) || (sty === null) || al_truthy(xaAirTypeEqP(sty, mty)))
        ? e0
        : xaAirVPushErr(e0, fnName, blkName, src, "v.reduce arg mismatches imm-type")
    );
    const ety = (al_truthy(xaAirVVecTypeP(sty)) ? nth(1n, sty) : null);
    const ropOk = ((al_equal(rop, "add") || al_equal(rop, "mul") || al_equal(rop, "min") || al_equal(rop, "max")) ? true : ((al_equal(rop, "and") || al_equal(rop, "or") || al_equal(rop, "xor")) ? al_bool((!al_truthy(xaAirVFloatTypeP(ety)))) : null));
    const e2 = (
      ((ety === null) || al_truthy(ropOk))
        ? e1
        : xaAirVPushErr(
          e1,
          fnName,
          blkName,
          src,
          xaCat4("v.reduce invalid reduction op ", rop, " for element type ", al_str(ety))
        )
    );
    if (((ndsts === 1n) && al_truthy(xaAirVVecTypeP(sty)) && al_truthy(xaAirTypeEqP(d0ty, ety)))) {
      return e2;
    } else {
      return xaAirVPushErr(e2, fnName, blkName, src, "v.reduce dst must match vec element type");
    }
  } else {
    return errs;
  }
}

/** True for opcodes handled by xa-air-v-check-inst-typing-misc. */
export function xaAirVTypingMiscOpP(opstr: unknown): boolean {
  return (
    al_equal(opstr, "l.clo.self") ||
    (
      al_equal(opstr, "l.ptr.to.i64") ||
      (
        al_equal(opstr, "l.i64.to.ptr") ||
        (
          al_equal(opstr, "l.ptr.add") ||
          (
            al_equal(opstr, "l.val.from.i64") ||
            (
              al_equal(opstr, "l.hp.get") ||
              (
                al_equal(opstr, "l.hl.get") ||
                (
                  al_equal(opstr, "l.fp.get") ||
                  (
                    al_equal(opstr, "l.hp.set") ||
                    (
                      al_equal(opstr, "l.hl.set") ||
                      (
                        al_equal(opstr, "l.sym.addr") ||
                        (al_equal(opstr, "l.alloca") || (al_equal(opstr, "l.icache.flush") || al_equal(opstr, "l.isa")))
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

/** Closure, pointer, header-pointer, symbol, alloca, and cache-flush ops. */
export function xaAirVCheckInstTypingMisc(inst: unknown, valtbl: unknown, blocks: unknown, dataMap: unknown, fnMap: unknown, privP: unknown, fnName: unknown, blkName: unknown, errs: unknown): unknown {
  const opstr = al_str(xaAirInstOp(inst));
  const args = xaAirInstArgs(inst);
  const dsts = xaAirInstDsts(inst);
  const src = xaAirInstSrc(inst);
  const ndsts = xaListLen(dsts);
  const d0ty = (pairp(dsts) ? xaAirVDstType(head(dsts)) : null);
  if (al_equal(opstr, "l.clo.self")) {
    if (((ndsts === 1n) && al_truthy(xaAirVTypeIsP(d0ty, "val")))) {
      return errs;
    } else {
      return xaAirVPushErr(errs, fnName, blkName, src, "l.clo.self must produce 1 val dst");
    }
  } else if (al_equal(opstr, "l.ptr.to.i64")) {
    const pty = (pairp(args) ? xaAirVOpType(nth(0n, args), valtbl) : null);
    const e1 = (
      ((ndsts === 1n) && al_truthy(xaAirVTypeIsP(d0ty, "i64")))
        ? errs
        : xaAirVPushErr(errs, fnName, blkName, src, "l.ptr.to.i64 must produce 1 i64 dst")
    );
    if (((!(pty === null)) && al_truthy(xaAirVTypeIsP(pty, "ptr")))) {
      return e1;
    } else {
      return xaAirVPushErr(e1, fnName, blkName, src, "l.ptr.to.i64 arg0 must have type ptr");
    }
  } else if (al_equal(opstr, "l.i64.to.ptr")) {
    const ity = (pairp(args) ? xaAirVOpType(nth(0n, args), valtbl) : null);
    const e1 = (
      ((ndsts === 1n) && al_truthy(xaAirVTypeIsP(d0ty, "ptr")))
        ? errs
        : xaAirVPushErr(errs, fnName, blkName, src, "l.i64.to.ptr must produce 1 ptr dst")
    );
    if (((!(ity === null)) && al_truthy(xaAirVTypeIsP(ity, "i64")))) {
      return e1;
    } else {
      return xaAirVPushErr(e1, fnName, blkName, src, "l.i64.to.ptr arg0 must have type i64");
    }
  } else if (al_equal(opstr, "l.ptr.add")) {
    const pty = (pairp(args) ? xaAirVOpType(nth(0n, args), valtbl) : null);
    const ity = ((pairp(args) && pairp(tail(args))) ? xaAirVOpType(nth(1n, args), valtbl) : null);
    const e1 = (
      ((ndsts === 1n) && al_truthy(xaAirVTypeIsP(d0ty, "ptr")))
        ? errs
        : xaAirVPushErr(errs, fnName, blkName, src, "l.ptr.add must produce 1 ptr dst")
    );
    const e2 = (
      ((!(pty === null)) && al_truthy(xaAirVTypeIsP(pty, "ptr")))
        ? e1
        : xaAirVPushErr(e1, fnName, blkName, src, "l.ptr.add arg0 must have type ptr")
    );
    if (((!(ity === null)) && al_truthy(xaAirVTypeIsP(ity, "i64")))) {
      return e2;
    } else {
      return xaAirVPushErr(e2, fnName, blkName, src, "l.ptr.add arg1 must have type i64");
    }
  } else if (al_equal(opstr, "l.val.from.i64")) {
    const wty = (pairp(args) ? xaAirVOpType(nth(0n, args), valtbl) : null);
    const e1 = (
      ((ndsts === 1n) && al_truthy(xaAirVTypeIsP(d0ty, "val")))
        ? errs
        : xaAirVPushErr(errs, fnName, blkName, src, "l.val.from.i64 must produce 1 val dst")
    );
    if (((!(wty === null)) && al_truthy(xaAirVTypeIsP(wty, "i64")))) {
      return e1;
    } else {
      return xaAirVPushErr(e1, fnName, blkName, src, "l.val.from.i64 arg0 must have type i64");
    }
  } else if ((al_equal(opstr, "l.hp.get") || al_equal(opstr, "l.hl.get") || al_equal(opstr, "l.fp.get"))) {
    if (((ndsts === 1n) && al_truthy(xaAirVTypeIsP(d0ty, "i64")))) {
      return errs;
    } else {
      return xaAirVPushErr(errs, fnName, blkName, src, (opstr + " must produce 1 i64 dst"));
    }
  } else if ((al_equal(opstr, "l.hp.set") || al_equal(opstr, "l.hl.set"))) {
    const ity = (pairp(args) ? xaAirVOpType(nth(0n, args), valtbl) : null);
    const e1 = (
      (ndsts === 0n)
        ? errs
        : xaAirVPushErr(errs, fnName, blkName, src, (opstr + " cannot have dsts"))
    );
    if (((!(ity === null)) && al_truthy(xaAirVTypeIsP(ity, "i64")))) {
      return e1;
    } else {
      return xaAirVPushErr(e1, fnName, blkName, src, (opstr + " arg0 must have type i64"));
    }
  } else if (al_equal(opstr, "l.sym.addr")) {
    const a0 = (pairp(args) ? nth(0n, args) : null);
    const e1 = (
      ((ndsts === 1n) && al_truthy(xaAirVTypeIsP(d0ty, "i64")))
        ? errs
        : xaAirVPushErr(errs, fnName, blkName, src, "l.sym.addr must produce 1 i64 dst")
    );
    if (al_eq(xaAirVOpTag(a0), sym("imm-sym"))) {
      return e1;
    } else {
      return xaAirVPushErr(e1, fnName, blkName, src, "l.sym.addr arg0 must be (sym LABEL)");
    }
  } else if (al_equal(opstr, "l.alloca")) {
    const a0 = (pairp(args) ? nth(0n, args) : null);
    const e1 = (
      ((ndsts === 1n) && al_truthy(xaAirVTypeIsP(d0ty, "ptr")))
        ? errs
        : xaAirVPushErr(errs, fnName, blkName, src, "l.alloca must produce 1 ptr dst")
    );
    if (al_eq(xaAirVOpTag(a0), sym("imm-i"))) {
      const n = xaAirVOpArg1(a0);
      if ((numberp(n) && (!f64p(n)) && (n >= 1n) && (n <= 65536n))) {
        return e1;
      } else {
        return xaAirVPushErr(e1, fnName, blkName, src, ("l.alloca size must be in 1..65536, got " + al_str(n)));
      }
    } else {
      return xaAirVPushErr(e1, fnName, blkName, src, "l.alloca arg0 must be (i N) in 1..65536");
    }
  } else if (al_equal(opstr, "l.icache.flush")) {
    const t0 = (pairp(args) ? xaAirVOpType(nth(0n, args), valtbl) : null);
    const t1 = ((pairp(args) && pairp(tail(args))) ? xaAirVOpType(nth(1n, args), valtbl) : null);
    const e1 = (
      (ndsts === 0n)
        ? errs
        : xaAirVPushErr(errs, fnName, blkName, src, "l.icache.flush cannot have dsts")
    );
    const e2 = (
      ((!(t0 === null)) && al_truthy(xaAirVTypeIsP(t0, "i64")))
        ? e1
        : xaAirVPushErr(e1, fnName, blkName, src, "l.icache.flush arg0 must have type i64")
    );
    if (((!(t1 === null)) && al_truthy(xaAirVTypeIsP(t1, "i64")))) {
      return e2;
    } else {
      return xaAirVPushErr(e2, fnName, blkName, src, "l.icache.flush arg1 must have type i64");
    }
  } else if (al_equal(opstr, "l.isa")) {
    return xaAirVCheckIsaInst(inst, valtbl, fnName, blkName, errs);
  } else {
    return errs;
  }
}

/** True for opcodes handled by xa-air-v-check-inst-typing-sys. */
export function xaAirVTypingSysOpP(opstr: unknown): boolean {
  return (
    al_equal(opstr, "l.sys")
      ? true
      : (
        al_equal(opstr, "l.memcpy")
          ? true
          : (al_equal(opstr, "l.memset") ? true : xaAirVAnyCallOpP(opstr))
      )
  );
}

/** System, memory-copy, memory-set, and call ops. */
export function xaAirVCheckInstTypingSys(inst: unknown, valtbl: unknown, blocks: unknown, dataMap: unknown, fnMap: unknown, privP: unknown, fnName: unknown, blkName: unknown, errs: unknown): unknown {
  const opstr = al_str(xaAirInstOp(inst));
  const args = xaAirInstArgs(inst);
  const dsts = xaAirInstDsts(inst);
  const src = xaAirInstSrc(inst);
  const ndsts = xaListLen(dsts);
  const d0ty = (pairp(dsts) ? xaAirVDstType(head(dsts)) : null);
  if (al_equal(opstr, "l.sys")) {
    const a0 = (pairp(args) ? nth(0n, args) : null);
    const e1 = (
      ((ndsts === 1n) && al_truthy(xaAirVTypeIsP(d0ty, "i64")))
        ? errs
        : xaAirVPushErr(errs, fnName, blkName, src, "l.sys must produce 1 i64 dst")
    );
    const e2 = ((!(al_eq(xaAirVOpTag(a0), sym("imm-sym")))) ? xaAirVPushErr(e1, fnName, blkName, src, "l.sys arg0 must be syscall symbol") : ((!al_truthy(xaAirVKnownSysP(al_str(xaAirVOpArg1(a0))))) ? xaAirVPushErr(
      e1,
      fnName,
      blkName,
      src,
      ("Unknown syscall name in l.sys: " + al_str(xaAirVOpArg1(a0)))
    ) : e1));
    if (pairp(args)) {
      return xaAirVCheckAllArgsI64OrPtr(tail(args), valtbl, fnName, blkName, src, opstr, e2);
    } else {
      return e2;
    }
  } else if (al_equal(opstr, "l.memcpy")) {
    const dstOp = (pairp(args) ? nth(0n, args) : null);
    const srcOp = ((pairp(args) && pairp(tail(args))) ? nth(1n, args) : null);
    const dty = xaAirVOpType(dstOp, valtbl);
    const sty = xaAirVOpType(srcOp, valtbl);
    const nty = ((pairp(args) && pairp(tail(tail(args)))) ? xaAirVOpType(nth(2n, args), valtbl) : null);
    const e1 = ((ndsts === 0n) ? errs : xaAirVPushErr(errs, fnName, blkName, src, "l.memcpy cannot have dsts"));
    const e2 = (
      ((!(dty === null)) && al_truthy(xaAirVTypeIsP(dty, "ptr")))
        ? e1
        : xaAirVPushErr(e1, fnName, blkName, src, "l.memcpy dst must be ptr")
    );
    const e2b = (
      al_truthy(xaAirVOpImmutableP(dstOp, valtbl, blocks))
        ? xaAirVPushErr(e2, fnName, blkName, src, "l.memcpy dst cannot be immutable or constant")
        : e2
    );
    const e3 = (
      ((!(sty === null)) && al_truthy(xaAirVTypeIsP(sty, "ptr")))
        ? e2b
        : xaAirVPushErr(e2b, fnName, blkName, src, "l.memcpy src must be ptr")
    );
    if (((!(nty === null)) && al_truthy(xaAirVTypeIsP(nty, "i64")))) {
      return e3;
    } else {
      return xaAirVPushErr(e3, fnName, blkName, src, "l.memcpy size must be i64");
    }
  } else if (al_equal(opstr, "l.memset")) {
    const dstOp = (pairp(args) ? nth(0n, args) : null);
    const dty = xaAirVOpType(dstOp, valtbl);
    const bty = ((pairp(args) && pairp(tail(args))) ? xaAirVOpType(nth(1n, args), valtbl) : null);
    const nty = ((pairp(args) && pairp(tail(tail(args)))) ? xaAirVOpType(nth(2n, args), valtbl) : null);
    const e1 = ((ndsts === 0n) ? errs : xaAirVPushErr(errs, fnName, blkName, src, "l.memset cannot have dsts"));
    const e2 = (
      ((!(dty === null)) && al_truthy(xaAirVTypeIsP(dty, "ptr")))
        ? e1
        : xaAirVPushErr(e1, fnName, blkName, src, "l.memset dst must be ptr")
    );
    const e2b = (
      al_truthy(xaAirVOpImmutableP(dstOp, valtbl, blocks))
        ? xaAirVPushErr(e2, fnName, blkName, src, "l.memset dst cannot be immutable or constant")
        : e2
    );
    const e3 = (
      ((!(bty === null)) &&
        (al_truthy(xaAirVTypeIsP(bty, "i64")) || al_truthy(xaAirVTypeIsP(bty, "i8"))))
        ? e2b
        : xaAirVPushErr(e2b, fnName, blkName, src, "l.memset byte must be i64 or i8")
    );
    if (((!(nty === null)) && al_truthy(xaAirVTypeIsP(nty, "i64")))) {
      return e3;
    } else {
      return xaAirVPushErr(e3, fnName, blkName, src, "l.memset size must be i64");
    }
  } else if (al_truthy(xaAirVAnyCallOpP(opstr))) {
    if ((al_equal(opstr, "call.ext") || al_equal(opstr, "call.ext.raw"))) {
      return xaAirVCheckInstTypesCallExtHook(opstr, args, dsts, valtbl, fnName, blkName, src, errs);
    } else {
      const mvc = xaAirVCountMvDsts(dsts, 0n, 0n);
      const e0 = xaAirVCheckMvCounts(head(mvc), tail(mvc), (opstr + " result"), fnName, blkName, src, errs);
      const xargs = (al_equal(opstr, "call.rt") ? (
        (al_equal(xaAirVCalleeName(args), "rt_b_funcall") && pairp(args) && pairp(tail(args)))
          ? tail(tail(args))
          : null
      ) : (pairp(args) ? tail(args) : null));
      const exqw = ((xargs === null) ? 0n : xaAirVExtraQwordsOps(xargs, valtbl, 0n, 0n, 0n));
      const e1 = xaAirVCheckExtraArgs(exqw, opstr, fnName, blkName, src, e0);
      if ((al_equal(opstr, "call") || al_equal(opstr, "call.u"))) {
        const cname = xaAirVCalleeName(args);
        const callee = ((cname === null) ? null : xaSbGetVal(cname, fnMap));
        if ((callee === null)) {
          return e1;
        } else {
          const e2 = xaAirVCheckCallSigArgs(tail(args), xaAirFnParams(callee), 0n, cname, valtbl, fnName, blkName, src, opstr, e1);
          return xaAirVCheckCallSigRets(dsts, xaAirFnRets(callee), 0n, cname, fnName, blkName, src, opstr, e2);
        }
      } else {
        return e1;
      }
    }
  } else {
    return errs;
  }
}

/** Check that a uniform-result operation defines only values of the requested type. */
export function xaAirVUniformDstsP(dsts: unknown, ty: unknown): unknown {
  if ((dsts === null)) {
    return true;
  } else if (al_truthy(xaAirVTypeIsP(xaAirVDstType(head(dsts)), ty))) {
    return xaAirVUniformDstsP(tail(dsts), ty);
  } else {
    return null;
  }
}

/** Validate operands before they cross a boxed ABI, including the kind of static-data references. */
export function xaAirVOperandsTypedP(args: unknown, ty: unknown, valtbl: unknown, dataMap: unknown): unknown {
  if ((args === null)) {
    return true;
  } else if (al_truthy((
    al_equal(ty, "val")
      ? xaAirVOpIsValP(head(args), valtbl, dataMap)
      : xaAirVTypeIsP(xaAirVOpType(head(args), valtbl), ty)
  ))) {
    return xaAirVOperandsTypedP(tail(args), ty, valtbl, dataMap);
  } else {
    return null;
  }
}

/** Match the 45 canonical __acr_b_* builtin closure symbols emitted by xa-acr-pass. */
// local
function xaAirVAcrCloTargetP(name: unknown): unknown {
  return (
    al_truthy(stringEqAt(name, 0n, "__acr_b_"))
      ? (() => {
        const s = al_sub(name, 8n, al_len(name));
        return (
          al_equal(s, "self") ||
          (
            al_equal(s, "spawn") ||
            (
              al_equal(s, "send") ||
              (
                al_equal(s, "recv") ||
                (
                  al_equal(s, "recv_timeout") ||
                  (
                    al_equal(s, "recv_mbox_raw") ||
                    (
                      al_equal(s, "monitor") ||
                      (
                        al_equal(s, "read_file") ||
                        (
                          al_equal(s, "write_file") ||
                          (
                            al_equal(s, "append_file") ||
                            (
                              al_equal(s, "bytes_write_file") ||
                              (
                                al_equal(s, "fd_flock") ||
                                (
                                  al_equal(s, "fd_fdatasync") ||
                                  (
                                    al_equal(s, "fd_fsync_dir") ||
                                    (
                                      al_equal(s, "sys_stat") ||
                                      (
                                        al_equal(s, "sys_mkdir") ||
                                        (
                                          al_equal(s, "sys_rename") ||
                                          (
                                            al_equal(s, "sys_unlink") ||
                                            (
                                              al_equal(s, "read_line") ||
                                              (
                                                al_equal(s, "sys_exec") ||
                                                (
                                                  al_equal(s, "proc_spawn") ||
                                                  (
                                                    al_equal(s, "proc_write") ||
                                                    (
                                                      al_equal(s, "proc_read_line") ||
                                                      (
                                                        al_equal(s, "proc_wait") ||
                                                        (
                                                          al_equal(s, "sys_lstat") ||
                                                          (
                                                            al_equal(s, "sys_readlink") ||
                                                            (
                                                              al_equal(s, "sys_getcwd") ||
                                                              (
                                                                al_equal(s, "sys_readdir") ||
                                                                (
                                                                  al_equal(s, "unix_listen") ||
                                                                  (
                                                                    al_equal(s, "unix_connect") ||
                                                                    (
                                                                      al_equal(s, "unix_accept") ||
                                                                      (
                                                                        al_equal(s, "unix_read_line") ||
                                                                        (
                                                                          al_equal(s, "unix_read_line_bounded") ||
                                                                          (
                                                                            al_equal(s, "unix_write") ||
                                                                            (
                                                                              al_equal(s, "unix_write_bounded") ||
                                                                              (
                                                                                al_equal(s, "unix_close") ||
                                                                                (
                                                                                  al_equal(s, "future") ||
                                                                                  (
                                                                                    al_equal(s, "force") ||
                                                                                    (
                                                                                      al_equal(s, "pmap") ||
                                                                                      (
                                                                                        al_equal(s, "pmap_vec") ||
                                                                                        (
                                                                                          al_equal(s, "pfold") ||
                                                                                          (
                                                                                            al_equal(s, "par_run") ||
                                                                                            (al_equal(s, "node_listen") || (al_equal(s, "node_connect") || al_equal(s, "shm_ring_call")))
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
      })()
      : null
  );
}

/** Require a known local target, or a capture-free registered builtin, ACR builtin, or XAO sibling. */
export function xaAirVBoxedCloTargetP(args: unknown, fnMap: unknown): unknown {
  const name = xaAirVOpArg1(head(args));
  if ((!stringp(name))) {
    return null;
  } else {
    const alias = stringEqAt(name, 0n, "__xa_b_");
    const fn = xaAirVCloLocal(name, fnMap);
    if ((fn === null)) {
      return (
        (tail(args) === null)
          ? al_or(
            xaAirVAcrCloTargetP(name),
            () => (
              (!(xaAirVCloExt(name, fnMap) === null))
                ? true
                : (() => {
                  const bi = xaBuiltinInfo((al_truthy(alias) ? al_sub(name, 7n, al_len(name)) : name));
                  return (pairp(bi) && al_bool((!(nth(2n, bi) === null))));
                })()
            )
          )
          : null
      );
    } else {
      return true;
    }
  }
}

/** Resolve an explicit struct layout to the ABI type of its fields. */
export function xaAirVStructFieldType(op: unknown): unknown {
  if (al_eq(xaAirVOpTag(op), sym("imm-kind"))) {
    const k = xaAirVOpArg1(op);
    if (al_equal(k, "raw-i64-struct")) {
      return "i64";
    } else if (al_equal(k, "raw-f64-struct")) {
      return "f64";
    } else if ((al_equal(k, "struct") || al_equal(k, "vec"))) {
      return "val";
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Match construction and field access to the tagged or raw struct layout. */
export function xaAirVStructTypingP(op: unknown, args: unknown, dsts: unknown, valtbl: unknown, dataMap: unknown): unknown {
  const newP = al_equal(op, "h.struct.new");
  const kindP = (
    al_truthy(newP)
      ? al_eq(xaAirVOpTag(head(args)), sym("imm-kind"))
      : al_bool((xaListLen(args) === 3n))
  );
  const field = (al_truthy(kindP) ? xaAirVStructFieldType(head(args)) : "val");
  const rem = (al_truthy(kindP) ? tail(args) : args);
  return (
    (!(field === null))
      ? (
        pairp(dsts)
          ? (
            (tail(dsts) === null)
              ? (
                al_truthy(xaAirVUniformDstsP(dsts, (al_truthy(newP) ? "val" : field)))
                  ? (
                    al_truthy(newP)
                      ? xaAirVOperandsTypedP(rem, field, valtbl, dataMap)
                      : (
                        pairp(rem)
                          ? (
                            pairp(tail(rem))
                              ? (
                                (tail(tail(rem)) === null)
                                  ? (
                                    al_truthy(xaAirVOpIsValP(head(rem), valtbl, dataMap))
                                      ? (() => {
                                        const idx = xaAirVOpType(nth(1n, rem), valtbl);
                                        return al_or(xaAirVTypeIsP(idx, "val"), () => xaAirVTypeIsP(idx, "i64"));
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
 * Match boxed closure ABI, structured control results, and machine intrinsic types.
 * Generic instruction validation also checks opcode arity and operand shape.
 */
export function xaAirVExtraTypingP(op: unknown, args: unknown, dsts: unknown, valtbl: unknown, dataMap: unknown, fnMap: unknown): unknown {
  if ((al_equal(op, "call.clo") || al_equal(op, "h.mv.call"))) {
    return (
      pairp(args)
        ? (
          al_truthy(xaAirVUniformDstsP(dsts, "val"))
            ? xaAirVOperandsTypedP(args, "val", valtbl, dataMap)
            : null
        )
        : null
    );
  } else if (al_equal(op, "h.clo.new")) {
    return (
      pairp(args)
        ? (
          al_eq(xaAirVOpTag(head(args)), sym("imm-sym"))
            ? (
              pairp(dsts)
                ? (
                  (tail(dsts) === null)
                    ? (
                      al_truthy(xaAirVUniformDstsP(dsts, "val"))
                        ? (
                          al_truthy(xaAirVOperandsTypedP(tail(args), "val", valtbl, dataMap))
                            ? xaAirVBoxedCloTargetP(args, fnMap)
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
  } else if ((al_equal(op, "h.struct.new") || al_equal(op, "h.struct.get"))) {
    return xaAirVStructTypingP(op, args, dsts, valtbl, dataMap);
  } else if (al_equal(op, "h.case")) {
    return (
      pairp(args)
        ? (
          al_truthy(xaAirVOpIsValP(head(args), valtbl, dataMap))
            ? xaAirVUniformDstsP(dsts, "val")
            : null
        )
        : null
    );
  } else if (al_equal(op, "h.catch.enter")) {
    return (
      al_bool((dsts === null)) &&
      (
        pairp(args) &&
        (al_bool((tail(args) === null)) && al_eq(xaAirVOpTag(head(args)), sym("blk-ref")))
      )
    );
  } else if (al_equal(op, "h.catch.exit")) {
    return ((dsts === null) ? xaAirVOperandsTypedP(args, "val", valtbl, dataMap) : null);
  } else if (al_equal(op, "h.fuel")) {
    return (
      (dsts === null)
        ? ((args === null) ? true : xaAirVTypeIsP(xaAirVOpType(head(args), valtbl), "i64"))
        : null
    );
  } else if ((al_equal(op, "h.arena.enter") || al_equal(op, "l.spin-hint"))) {
    return (al_bool((dsts === null)) && al_bool((args === null)));
  } else if (al_equal(op, "l.cycles")) {
    return (
      (args === null)
        ? (pairp(dsts) ? ((tail(dsts) === null) ? xaAirVUniformDstsP(dsts, "i64") : null) : null)
        : null
    );
  } else if (al_equal(op, "l.cpu.has")) {
    return (
      pairp(args)
        ? (
          al_eq(xaAirVOpTag(head(args)), sym("imm-sym"))
            ? (
              pairp(dsts)
                ? (
                  (tail(dsts) === null)
                    ? (() => {
                      const ty = xaAirVDstType(head(dsts));
                      return al_or(xaAirVTypeIsP(ty, "b1"), () => xaAirVRawIntTypeP(ty));
                    })()
                    : null
                )
                : null
            )
            : null
        )
        : null
    );
  } else {
    return null;
  }
}

/** Identify the boxed control and machine operations checked by the extra typing rules. */
export function xaAirVExtraTypingOpP(op: unknown): unknown {
  return (
    al_equal(op, "call.clo") ||
    (
      al_equal(op, "h.mv.call") ||
      (
        al_equal(op, "h.clo.new") ||
        (
          al_equal(op, "h.struct.new") ||
          (
            al_equal(op, "h.struct.get") ||
            (
              al_equal(op, "h.case") ||
              (
                al_equal(op, "h.catch.enter") ||
                (
                  al_equal(op, "h.catch.exit") ||
                  (
                    al_equal(op, "h.fuel") ||
                    (
                      al_equal(op, "h.arena.enter") ||
                      (al_equal(op, "l.spin-hint") || (al_equal(op, "l.cycles") || al_equal(op, "l.cpu.has")))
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

/** Dispatch operand, result and call-signature checks, rejecting operations without a typing rule. */
export function xaAirVCheckInstTyping(inst: unknown, valtbl: unknown, blocks: unknown, dataMap: unknown, fnMap: unknown, privP: unknown, fnName: unknown, blkName: unknown, errs: unknown): unknown {
  const opstr = al_str(xaAirInstOp(inst));
  if (al_equal(opstr, "l.fence")) {
    if ((xaAirInstDsts(inst) === null)) {
      return errs;
    } else {
      return xaAirVPushErr(errs, fnName, blkName, xaAirInstSrc(inst), "l.fence cannot have dsts");
    }
  } else if (al_truthy(xaAirVTypingMemOpP(opstr))) {
    return xaAirVCheckInstTypingMem(inst, valtbl, blocks, dataMap, fnMap, privP, fnName, blkName, errs);
  } else if (al_truthy(xaAirVTypingConvOpP(opstr))) {
    return xaAirVCheckInstTypingConv(inst, valtbl, blocks, dataMap, fnMap, privP, fnName, blkName, errs);
  } else if (al_truthy(xaAirVTypingCmpOpP(opstr))) {
    return xaAirVCheckInstTypingCmp(inst, valtbl, blocks, dataMap, fnMap, privP, fnName, blkName, errs);
  } else if (al_truthy(xaAirVTypingHOpP(opstr))) {
    return xaAirVCheckInstTypingH(inst, valtbl, blocks, dataMap, fnMap, privP, fnName, blkName, errs);
  } else if (al_truthy(xaAirVTypingVecAOpP(opstr))) {
    return xaAirVCheckInstTypingVecA(inst, valtbl, blocks, dataMap, fnMap, privP, fnName, blkName, errs);
  } else if (al_truthy(xaAirVTypingVecBOpP(opstr))) {
    return xaAirVCheckInstTypingVecB(inst, valtbl, blocks, dataMap, fnMap, privP, fnName, blkName, errs);
  } else if (al_truthy(xaAirVTypingMiscOpP(opstr))) {
    return xaAirVCheckInstTypingMisc(inst, valtbl, blocks, dataMap, fnMap, privP, fnName, blkName, errs);
  } else if (al_truthy(xaAirVTypingW13OpP(opstr))) {
    return xaAirVCheckInstTypingW13(inst, valtbl, fnName, blkName, errs);
  } else if ((al_equal(opstr, "l.tc.load") || al_equal(opstr, "l.tc.store"))) {
    return xaAirVCheckTcOp(opstr, xaAirInstArgs(inst), xaAirInstDsts(inst), valtbl, privP, fnName, blkName, xaAirInstSrc(inst), errs);
  } else if (al_truthy(xaAirVExtraTypingOpP(opstr))) {
    if (al_truthy(xaAirVExtraTypingP(opstr, xaAirInstArgs(inst), xaAirInstDsts(inst), valtbl, dataMap, fnMap))) {
      if (al_truthy(xaAirVAnyCallOpP(opstr))) {
        return xaAirVCheckInstTypingSys(inst, valtbl, blocks, dataMap, fnMap, privP, fnName, blkName, errs);
      } else {
        return errs;
      }
    } else {
      return xaAirVPushErr(
        errs,
        fnName,
        blkName,
        xaAirInstSrc(inst),
        ("Invalid operands or destinations for " + opstr)
      );
    }
  } else if (al_truthy(xaAirVTypingSysOpP(opstr))) {
    return xaAirVCheckInstTypingSys(inst, valtbl, blocks, dataMap, fnMap, privP, fnName, blkName, errs);
  } else {
    return xaAirVPushErr(errs, fnName, blkName, xaAirInstSrc(inst), ("No typing rule for AIR opcode " + opstr));
  }
}

/** Validate that every argument of call.ext/call.ext.raw is a raw machine scalar (never val), and variadic tail args are promoted (i64/ptr/f64). */
export function xaAirVCheckExtArgs(cargs: unknown, idx: unknown, nfixed: unknown, valtbl: unknown, fnName: unknown, blkName: unknown, src: unknown, opstr: unknown, errs: unknown): unknown {
  if ((cargs === null)) {
    return errs;
  } else {
    const a = head(cargs);
    const aty = xaAirVOpType(a, valtbl);
    const rawOk = (
      (!(aty === null))
        ? al_or(
          xaAirVTypeIsP(aty, "i64"),
          () => al_or(
            xaAirVTypeIsP(aty, "ptr"),
            () => al_or(xaAirVTypeIsP(aty, "f64"), () => xaAirVTypeIsP(aty, "f32"))
          )
        )
        : null
    );
    const e1 = (
      al_truthy(rawOk)
        ? errs
        : xaAirVPushErr(errs, fnName, blkName, src, (opstr + " arg must be raw i64/ptr/f64/f32 (never val)"))
    );
    const e2 = (
      ((nfixed > 0n) && (idx >= nfixed) && (!(aty === null)) && al_truthy(xaAirVTypeIsP(aty, "f32")))
        ? xaAirVPushErr(
          e1,
          fnName,
          blkName,
          src,
          (opstr + " variadic arg must be promoted (i64/ptr/f64, not f32)")
        )
        : e1
    );
    return xaAirVCheckExtArgs(tail(cargs), al_wrap((idx + 1n)), nfixed, valtbl, fnName, blkName, src, opstr, e2);
  }
}

/** Validate call.ext / call.ext.raw metadata (sym name, non-negative i nfixed), raw args, and optional single raw return. */
export function xaAirVCheckExtCall(args: unknown, dsts: unknown, valtbl: unknown, fnName: unknown, blkName: unknown, src: unknown, opstr: unknown, errs: unknown): unknown {
  const a0 = (pairp(args) ? head(args) : null);
  const a1 = ((pairp(args) && pairp(tail(args))) ? nth(1n, args) : null);
  const e0 = (
    ((!(a0 === null)) && al_eq(xaAirVOpTag(a0), sym("imm-sym")))
      ? errs
      : xaAirVPushErr(errs, fnName, blkName, src, (opstr + " arg0 must be (sym C_NAME)"))
  );
  const nfOk = (
    al_bool((!(a1 === null))) &&
    (
      al_eq(xaAirVOpTag(a1), sym("imm-i")) &&
      (numberp(xaAirVOpArg1(a1)) && al_bool((xaAirVOpArg1(a1) >= 0n)))
    )
  );
  const nfixed = (al_truthy(nfOk) ? xaAirVOpArg1(a1) : 0n);
  const e1 = (
    al_truthy(nfOk)
      ? e0
      : xaAirVPushErr(e0, fnName, blkName, src, (opstr + " arg1 must be non-negative (i nfixed)"))
  );
  const e2 = ((pairp(dsts) && pairp(tail(dsts))) ? xaAirVPushErr(e1, fnName, blkName, src, (opstr + " supports at most 1 return value")) : (pairp(dsts) ? (() => {
    const rty = xaAirVDstType(head(dsts));
    if ((al_truthy(xaAirVTypeIsP(rty, "i64")) ||
      al_truthy(xaAirVTypeIsP(rty, "ptr")) ||
      al_truthy(xaAirVTypeIsP(rty, "f64")) ||
      al_truthy(xaAirVTypeIsP(rty, "f32")))) {
      return e1;
    } else {
      return xaAirVPushErr(e1, fnName, blkName, src, (opstr + " return must be raw i64/ptr/f64/f32 (never val)"));
    }
  })() : e1));
  const cargs = ((pairp(args) && pairp(tail(args))) ? tail(tail(args)) : null);
  return xaAirVCheckExtArgs(cargs, 0n, nfixed, valtbl, fnName, blkName, src, opstr, e2);
}

/** Verifies instruction operand/result types across arithmetic, memory, control, and call operations. */
export function xaAirVCheckInstTypesCallExtHook(opstr: unknown, args: unknown, dsts: unknown, valtbl: unknown, fnName: unknown, blkName: unknown, src: unknown, errs: unknown): unknown {
  if ((al_equal(opstr, "call.ext") || al_equal(opstr, "call.ext.raw"))) {
    return xaAirVCheckExtCall(args, dsts, valtbl, fnName, blkName, src, opstr, errs);
  } else {
    return errs;
  }
}

/** Computes a feature bitmask (ptr, young, unique) over a parameter list to gate optional verifier passes. */
export function xaAirVParamsFeatMask(params: unknown, valtbl: unknown, mask: unknown): unknown {
  if ((params === null)) {
    return mask;
  } else {
    const p = head(params);
    const nm = xaAirVParamName(p);
    const ty = xaAirVParamType(p);
    const facts = xaAirVParamFacts(p);
    const vty = xaAirVValType(nm, valtbl);
    const vfacts = xaAirVValFacts(nm, valtbl);
    const b2 = ((al_truthy(xaAirVTypeIsP(ty, "ptr")) || al_truthy(xaAirVTypeIsP(vty, "ptr"))) ? 2n : 0n);
    const b4 = (
      (al_truthy(xaAirVHasFactP(facts, "young")) || al_truthy(xaAirVHasFactP(vfacts, "young")))
        ? 4n
        : 0n
    );
    const b16 = (
      (al_truthy(xaAirVHasFactP(facts, "unique")) || al_truthy(xaAirVHasFactP(vfacts, "unique")))
        ? 16n
        : 0n
    );
    return xaAirVParamsFeatMask(tail(params), valtbl, (mask | ((b2 | b4) | b16)));
  }
}

/** Validates block parameters for SSA uniqueness, valid types/facts, valtbl consistency, and entry unique bans. */
export function xaAirVRegCheckBlkParams(params: unknown, b: unknown, valtbl: unknown, seenDefs: unknown, fmask: unknown, fnName: unknown, blkName: unknown, errs: unknown): unknown {
  if ((params === null)) {
    return [seenDefs, errs, fmask];
  } else {
    const p = head(params);
    const nm = xaAirVParamName(p);
    const ty = xaAirVParamType(p);
    const facts = xaAirVParamFacts(p);
    const e0 = (
      (!(al_truthy(xaSbHasP(nm, seenDefs))))
        ? errs
        : xaAirVPushErr(errs, fnName, blkName, null, ("Duplicate SSA definition of " + al_str(nm)))
    );
    const ns = ((!(al_truthy(xaSbHasP(nm, seenDefs)))) ? xaSbPut(nm, [ty, b, -1n], seenDefs) : seenDefs);
    const e1 = (
      al_truthy(xaAirTypeValidP(ty))
        ? e0
        : xaAirVPushErr(
          e0,
          fnName,
          blkName,
          null,
          xaCat4("Invalid block param type on ", al_str(nm), ": ", formatSexp(ty))
        )
    );
    const e2 = xaAirVCheckFactsList(facts, fnName, blkName, null, ("block param " + al_str(nm)), e1);
    const ve = xaAirVValEntry(nm, valtbl);
    const e2u = (
      ((b === 0n) &&
        (al_truthy(xaAirVHasFactP(facts, "unique")) ||
          ((!(ve === null)) && al_truthy(xaAirVHasFactP(nth(2n, ve), "unique")))))
        ? xaAirVPushErr(
          e2,
          fnName,
          blkName,
          null,
          ("Entry block param " + (al_str(nm) + " cannot carry imported unique fact"))
        )
        : e2
    );
    const e3 = ((ve === null) ? xaAirVPushErr(e2u, fnName, blkName, null, ("Block param missing from valtbl: " + al_str(nm))) : ((((!al_truthy(xaAirTypeValidP(ty))) ||
        (!(al_truthy(xaAirTypeValidP(nth(1n, ve))))) ||
        al_truthy(xaAirTypeEqP(ty, nth(1n, ve)))) &&
      (nth(3n, ve) === b) &&
      ((nth(4n, ve) < 0n) || al_equal(al_str(nth(5n, ve)), "param"))) ? e2u : xaAirVPushErr(
      e2u,
      fnName,
      blkName,
      null,
      ("valtbl metadata mismatch for block param " + al_str(nm))
    )));
    const b2 = (
      (al_truthy(xaAirVTypeIsP(ty, "ptr")) ||
        ((!(ve === null)) && al_truthy(xaAirVTypeIsP(nth(1n, ve), "ptr"))))
        ? 2n
        : 0n
    );
    const b4 = (
      (al_truthy(xaAirVHasFactP(facts, "young")) ||
        ((!(ve === null)) && al_truthy(xaAirVHasFactP(nth(2n, ve), "young"))))
        ? 4n
        : 0n
    );
    const b16 = (
      (al_truthy(xaAirVHasFactP(facts, "unique")) ||
        ((!(ve === null)) && al_truthy(xaAirVHasFactP(nth(2n, ve), "unique"))))
        ? 16n
        : 0n
    );
    const nmask = (fmask | ((b2 | b4) | b16));
    return xaAirVRegCheckBlkParams(tail(params), b, valtbl, ns, nmask, fnName, blkName, e3);
  }
}

/** Validates instruction destinations for SSA uniqueness, valid types, valtbl consistency, and feature flags. */
export function xaAirVRegCheckDsts(dsts: unknown, b: unknown, i: unknown, valtbl: unknown, seenDefs: unknown, fmask: unknown, fnName: unknown, blkName: unknown, src: unknown, errs: unknown): unknown {
  if ((dsts === null)) {
    return [seenDefs, errs, fmask];
  } else {
    const d = head(dsts);
    const nm = xaAirVDstName(d);
    const ty = xaAirVDstType(d);
    const e0 = (
      (!(al_truthy(xaSbHasP(nm, seenDefs))))
        ? errs
        : xaAirVPushErr(errs, fnName, blkName, src, ("Duplicate SSA definition of " + al_str(nm)))
    );
    const ns = ((!(al_truthy(xaSbHasP(nm, seenDefs)))) ? xaSbPut(nm, [ty, b, i], seenDefs) : seenDefs);
    const e1 = (
      al_truthy(xaAirTypeValidP(ty))
        ? e0
        : xaAirVPushErr(
          e0,
          fnName,
          blkName,
          src,
          xaCat4("Invalid dst type on ", al_str(nm), ": ", formatSexp(ty))
        )
    );
    const ve = xaAirVValEntry(nm, valtbl);
    const e2 = ((ve === null) ? xaAirVPushErr(e1, fnName, blkName, src, ("Dst variable missing from valtbl: " + al_str(nm))) : ((((!al_truthy(xaAirTypeValidP(ty))) ||
        (!(al_truthy(xaAirTypeValidP(nth(1n, ve))))) ||
        al_truthy(xaAirTypeEqP(ty, nth(1n, ve)))) &&
      (nth(3n, ve) === b) &&
      (nth(4n, ve) === i)) ? e1 : xaAirVPushErr(e1, fnName, blkName, src, ("valtbl metadata mismatch for dst " + al_str(nm)))));
    const b2 = (
      (al_truthy(xaAirVTypeIsP(ty, "ptr")) ||
        ((!(ve === null)) && al_truthy(xaAirVTypeIsP(nth(1n, ve), "ptr"))))
        ? 2n
        : 0n
    );
    const b4 = (((!(ve === null)) && al_truthy(xaAirVHasFactP(nth(2n, ve), "young"))) ? 4n : 0n);
    const b16 = (((!(ve === null)) && al_truthy(xaAirVHasFactP(nth(2n, ve), "unique"))) ? 16n : 0n);
    const nmask = (fmask | ((b2 | b4) | b16));
    return xaAirVRegCheckDsts(tail(dsts), b, i, valtbl, ns, nmask, fnName, blkName, src, e2);
  }
}

/** Rejects unique facts attached to destinations of h.const, h.refine, or imm-data operations. */
export function xaAirVCheckUniqueConstDsts(dsts: unknown, valtbl: unknown, fnName: unknown, blkName: unknown, src: unknown, errs: unknown): unknown {
  if ((dsts === null)) {
    return errs;
  } else {
    const nm = xaAirVDstName(head(dsts));
    const facts = xaAirVValFacts(nm, valtbl);
    if (al_truthy(xaAirVHasFactP(facts, "unique"))) {
      return xaAirVCheckUniqueConstDsts(tail(dsts), valtbl, fnName, blkName, src, xaAirVPushErr(
        errs,
        fnName,
        blkName,
        src,
        ("Illegal unique fact on constant/refined value " + al_str(nm))
      ));
    } else {
      return xaAirVCheckUniqueConstDsts(tail(dsts), valtbl, fnName, blkName, src, errs);
    }
  }
}

/** Rejects unique facts attached to destinations of non-allocating instructions. */
export function xaAirVCheckUniqueNonallocDsts(dsts: unknown, opstr: unknown, valtbl: unknown, fnName: unknown, blkName: unknown, src: unknown, errs: unknown): unknown {
  if ((dsts === null)) {
    return errs;
  } else {
    const nm = xaAirVDstName(head(dsts));
    const facts = xaAirVValFacts(nm, valtbl);
    if (al_truthy(xaAirVHasFactP(facts, "unique"))) {
      return xaAirVCheckUniqueNonallocDsts(tail(dsts), opstr, valtbl, fnName, blkName, src, xaAirVPushErr(
        errs,
        fnName,
        blkName,
        src,
        xaCat4("Illegal unique fact on non-allocating op ", opstr, " value ", al_str(nm))
      ));
    } else {
      return xaAirVCheckUniqueNonallocDsts(tail(dsts), opstr, valtbl, fnName, blkName, src, errs);
    }
  }
}

/** Walks a block's instructions checking op validity, arity, prefix pinning, unique, TC, offsets, atomics, and typing. */
export function xaAirVCheckInstsStruct(insts: unknown, i: unknown, n: unknown, b: unknown, seenNonRefine: unknown, blocks: unknown, blkidx: unknown, valtbl: unknown, dataMap: unknown, fnMap: unknown, seenDefs: unknown, fmask: unknown, fnName: unknown, blkName: unknown, privP: unknown, errs: unknown): unknown {
  if ((i >= n)) {
    return [seenDefs, errs, fmask];
  } else {
    const inst = xaAirVInstAt(insts, i);
    const op = xaAirInstOp(inst);
    const opstr = al_str(op);
    const args = xaAirInstArgs(inst);
    const dsts = xaAirInstDsts(inst);
    const facts = xaAirInstFacts(inst);
    const attrs = xaAirInstAttrs(inst);
    const src = xaAirInstSrc(inst);
    const info = xaAirOpInfo(op);
    const nargs = xaListLen(args);
    const e1 = (
      (info === null)
        ? xaAirVPushErr(errs, fnName, blkName, src, ("Unknown instruction op " + opstr))
        : (() => {
          const catstr = al_str(nth(1n, info));
          const minA = nth(2n, info);
          const maxA = nth(3n, info);
          const ea = (
            al_equal(catstr, "op")
              ? errs
              : xaAirVPushErr(
                errs,
                fnName,
                blkName,
                src,
                xaCat4("Expected op category \"op\" for ", opstr, ", got ", catstr)
              )
          );
          const eb = (
            ((nargs >= minA) && ((maxA === null) || (maxA < 0n) || (nargs <= maxA)))
              ? ea
              : xaAirVPushErr(
                ea,
                fnName,
                blkName,
                src,
                xaCat5(
                  "Arg count mismatch for ",
                  opstr,
                  ": got ",
                  al_str(nargs),
                  xaCat5(", expected [", al_str(minA), "..", al_str(maxA), "]")
                )
              )
          );
          return eb;
        })()
    );
    const flags = xaAirVOpFlags(info);
    const isRefine = (al_equal(opstr, "h.refine") || al_bool((!((flags & 4n) === 0n))));
    const e2 = (
      (al_truthy(isRefine) && al_truthy(seenNonRefine))
        ? xaAirVPushErr(
          e1,
          fnName,
          blkName,
          src,
          ("Pinned op " + opstr + " must appear only in the leading prefix of block")
        )
        : e1
    );
    const nextNonRefine = (al_truthy(isRefine) ? seenNonRefine : true);
    const dres = xaAirVRegCheckDsts(dsts, b, i, valtbl, seenDefs, fmask, fnName, blkName, src, e2);
    const ns = nth(0n, dres);
    const e3 = nth(1n, dres);
    const fmask1 = nth(2n, dres);
    const isCatchEnt = (al_bool((!((flags & 128n) === 0n))) || al_equal(opstr, "h.catch.enter"));
    const b32 = (al_truthy(isCatchEnt) ? 32n : 0n);
    const b64 = (((!((flags & 256n) === 0n)) || al_equal(opstr, "h.catch.exit")) ? 64n : 0n);
    const b1 = (
      ((!((flags & 96n) === 0n)) ||
        al_equal(opstr, "h.arena.enter") ||
        al_equal(opstr, "h.arena.exit"))
        ? 1n
        : 0n
    );
    const isPtrOp = (
      al_equal(opstr, "l.alloc") ||
      (al_equal(opstr, "l.alloc.fill") || (al_equal(opstr, "l.addr") || al_equal(opstr, "l.tag")))
    );
    const b2 = (al_truthy(isPtrOp) ? 2n : 0n);
    const b4 = (
      (al_truthy(isPtrOp) ||
        al_truthy(xaAirVWbOpP(opstr)) ||
        al_truthy(xaAirVHasFactP(facts, "young")) ||
        (al_equal(opstr, "h.refine") && al_truthy(xaAirVArgsHaveYoungFactP(args))))
        ? 4n
        : 0n
    );
    const b8 = (al_truthy(xaAirVConsumingOpP(opstr, flags, attrs)) ? 8n : 0n);
    const uniqueFactP = xaAirVHasFactP(facts, "unique");
    const b16 = (al_truthy(uniqueFactP) ? 16n : 0n);
    const nmask = (fmask1 | ((b1 | b2) | ((b4 | b8) | (b16 | (b32 | b64)))));
    const e4a = (
      (facts === null)
        ? e3
        : xaAirVCheckFactsList(facts, fnName, blkName, src, ("inst " + opstr), e3)
    );
    const e4 = (
      (xaAirVGetAttr(attrs, "ret-guard") === null)
        ? e4a
        : xaAirVPushErr(
          e4a,
          fnName,
          blkName,
          src,
          ("ret-guard attribute is only valid on tailcall terminators, not " + opstr)
        )
    );
    const e5 = xaAirVCheckOpList(args, blocks, blkidx, valtbl, dataMap, fnName, blkName, src, isCatchEnt, e4);
    const e6 = ((al_equal(opstr, "h.const") ||
      al_equal(opstr, "h.refine") ||
      (al_truthy(xaAirVHasImmDataArgP(args)) &&
        (al_equal(opstr, "l.addr") || al_equal(opstr, "l.tag") || al_equal(opstr, "l.copy")))) ? (() => {
      const ea = xaAirVCheckUniqueConstDsts(dsts, valtbl, fnName, blkName, src, e5);
      if (al_truthy(uniqueFactP)) {
        return xaAirVPushErr(ea, fnName, blkName, src, ("Illegal unique fact on " + opstr));
      } else {
        return ea;
      }
    })() : ((!(al_truthy(xaAirVUniqueAllocInstP(opstr, args, attrs)))) ? (() => {
      const ea = xaAirVCheckUniqueNonallocDsts(dsts, opstr, valtbl, fnName, blkName, src, e5);
      if (al_truthy(uniqueFactP)) {
        return xaAirVPushErr(ea, fnName, blkName, src, ("Illegal unique fact on non-allocating op " + opstr));
      } else {
        return ea;
      }
    })() : e5));
    const __th_1 = (
      al_truthy(isCatchEnt)
        ? (
          ((nargs === 1n) && al_eq(xaAirVOpTag(head(args)), sym("blk-ref")))
            ? e6
            : xaAirVPushErr(e6, fnName, blkName, src, "h.catch.enter requires exactly 1 (blk HANDLER) argument")
        )
        : e6
    );
    const __th_2 = xaAirVCheckPtrMem(opstr, args, dsts, valtbl, privP, fnName, blkName, src, __th_1);
    const __th_3 = xaAirVCheckConstOffset(opstr, args, valtbl, blocks, fnName, blkName, src, __th_2);
    const __th_4 = xaAirVCheckAtomic(opstr, flags, args, attrs, valtbl, blocks, fnName, blkName, src, __th_3);
    const __th_5 = xaAirVCheckInstTyping(inst, valtbl, blocks, dataMap, fnMap, privP, fnName, blkName, __th_4);
    return xaAirVCheckInstsStruct(insts, al_wrap((i + 1n)), n, b, nextNonRefine, blocks, blkidx, valtbl, dataMap, fnMap, ns, nmask, fnName, blkName, privP, __th_5);
  }
}

/** Returns true when every element of a return/parameter type list is tagged `val`. */
export function xaAirVAllValTypesP(ts: unknown): unknown {
  if ((ts === null)) {
    return true;
  } else if (al_truthy(xaAirVTypeIsP(head(ts), "val"))) {
    return xaAirVAllValTypesP(tail(ts));
  } else {
    return null;
  }
}

/** Validates a tailcall `(attr ret-guard <kind>)` descriptor against the supported runtime guard codes. */
export function xaAirVRetGuardKindValidP(k: unknown): unknown {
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

/** Verifies that a `tailcall.rt` target with `(attr ret-guard ...)` returns tagged `val` results. */
export function xaAirVRtReturnsValP(cname: unknown, fnMap: unknown): unknown {
  const callee = ((cname === null) ? null : xaSbGetVal(cname, fnMap));
  if ((!(callee === null))) {
    return xaAirVAllValTypesP(xaAirFnRets(callee));
  } else if ((!stringp(cname))) {
    return null;
  } else if ((al_equal(cname, "rt_call_clo") || al_equal(cname, "rt_call_clo_vec"))) {
    return true;
  } else if (((al_len(cname) >= 5n) && al_equal(al_sub(cname, 0n, 5n), "rt_b_"))) {
    return true;
  } else {
    return null;
  }
}

/**
 * Checks a tail call's `(attr ret-guard K)`: `rt_tail_guard` checks and returns one tagged value, so K must be a known
 * guard kind and the caller must return exactly one `val` (not var-results).
 */
export function xaAirVCheckTailcallRg(rk: unknown, opstr: unknown, fnMap: unknown, fnRets: unknown, fnName: unknown, blkName: unknown, src: unknown, errs: unknown): unknown {
  const curFn = xaSbGetVal(fnName, fnMap);
  const vrP = ((curFn === null) ? null : xaAirVHasAttrP(xaAirFnAttrs(curFn), "var-results"));
  if ((!al_truthy(xaAirVRetGuardKindValidP(rk)))) {
    return xaAirVPushErr(errs, fnName, blkName, src, ("Invalid ret-guard kind on " + opstr));
  } else if ((al_truthy(vrP) ||
    (!(pairp(fnRets) && (tail(fnRets) === null) && al_truthy(xaAirVTypeIsP(head(fnRets), "val")))))) {
    return xaAirVPushErr(
      errs,
      fnName,
      blkName,
      src,
      (opstr + " ret-guard requires single val return signature")
    );
  } else {
    return errs;
  }
}

/**
 * Checks that the results `cre-ts` of an unguarded tail callee `cname` (a module function) are results the caller can
 * hand back unchanged: identical types, or no more `val`s than an all-`val` caller returns.
 */
export function xaAirVCheckTailcallRets(cname: unknown, creTs: unknown, fnRets: unknown, fnName: unknown, blkName: unknown, src: unknown, opstr: unknown, errs: unknown): unknown {
  if ((al_truthy(xaAirVAllValTypesP(creTs)) &&
    al_truthy(xaAirVAllValTypesP(fnRets)) &&
    (xaListLen(creTs) <= xaListLen(fnRets)))) {
    return errs;
  } else {
    return xaAirVCheckTypeListsMatch(creTs, fnRets, 0n, cname, fnName, blkName, src, opstr, errs);
  }
}

/**
 * Checks a direct `tailcall`/`tailcall.u` to module function `callee`: its parameter types, and results the caller can
 * hand back unchanged (xa-air-v-check-tailcall-rets; all `val` behind a `ret-guard`).
 */
export function xaAirVCheckTailcallDirect(cname: unknown, callee: unknown, args: unknown, rgA: unknown, valtbl: unknown, fnRets: unknown, fnName: unknown, blkName: unknown, src: unknown, opstr: unknown, errs: unknown): unknown {
  const eb = xaAirVCheckCallSigArgs(tail(args), xaAirFnParams(callee), 0n, cname, valtbl, fnName, blkName, src, opstr, errs);
  const creTs = xaAirFnRets(callee);
  if ((!(rgA === null))) {
    if (al_truthy(xaAirVAllValTypesP(creTs))) {
      return eb;
    } else {
      return xaAirVPushErr(
        eb,
        fnName,
        blkName,
        src,
        xaCat4(opstr, " to ", cname, " ret-guard callee must return val results")
      );
    }
  } else {
    return xaAirVCheckTailcallRets(cname, creTs, fnRets, fnName, blkName, src, opstr, eb);
  }
}

/**
 * True when the `tailcall.rt` target `cname` outside the module is a runtime routine returning tagged values: a closure
 * dispatcher or an `rt_b_*` builtin other than `rt_b_error`, which never returns.
 */
export function xaAirVRtTaggedValNameP(cname: unknown): unknown {
  return (
    stringp(cname) &&
    (
      al_bool((!(al_equal(cname, "rt_b_error")))) &&
      (
        al_equal(cname, "rt_call_clo") ||
        (
          al_equal(cname, "rt_call_clo_vec") ||
          (al_bool((al_len(cname) >= 5n)) && al_equal(al_sub(cname, 0n, 5n), "rt_b_"))
        )
      )
    )
  );
}

/** Error text for a closure or tagged-`val` runtime tail call from a caller whose results are not one or more `val`s. */
export function xaAirVTailcallValRetMsg(head_2: unknown, fnRets: unknown): unknown {
  return (head_2 + (
    (fnRets === null)
      ? " requires an all-val caller return signature (the caller returns no values)"
      : " requires an all-val caller return signature"
  ));
}

/**
 * Verifies a tail-call terminator: its TC extra arguments, its `ret-guard`, a direct or module-defined `tailcall.rt`
 * callee's signature, and the caller's results for a closure or tagged-`val` runtime target: the caller hands them back
 * unchanged, so its results must be one or more `val`s (not an unboxed `f64`, not none).
 */
export function xaAirVCheckTailcallTerm(term: unknown, opstr: unknown, args: unknown, valtbl: unknown, fnMap: unknown, fnRets: unknown, fnName: unknown, blkName: unknown, src: unknown, errs: unknown): unknown {
  const xargs = (al_equal(opstr, "tailcall.rt") ? (
    (al_equal(xaAirVCalleeName(args), "rt_b_funcall") && pairp(args) && pairp(tail(args)))
      ? tail(tail(args))
      : null
  ) : (pairp(args) ? tail(args) : null));
  const exqw = ((xargs === null) ? 0n : xaAirVExtraQwordsOps(xargs, valtbl, 0n, 0n, 0n));
  const ea0 = xaAirVCheckExtraArgs(exqw, opstr, fnName, blkName, src, errs);
  const rgA = xaAirVGetAttr(xaAirTermAttrs(term), "ret-guard");
  const ea = (
    (rgA === null)
      ? ea0
      : xaAirVCheckTailcallRg(tail(rgA), opstr, fnMap, fnRets, fnName, blkName, src, ea0)
  );
  const cname = xaAirVCalleeName(args);
  const callee = ((cname === null) ? null : xaSbGetVal(cname, fnMap));
  if ((al_equal(opstr, "tailcall") || al_equal(opstr, "tailcall.u"))) {
    if ((callee === null)) {
      return ea;
    } else {
      return xaAirVCheckTailcallDirect(cname, callee, args, rgA, valtbl, fnRets, fnName, blkName, src, opstr, ea);
    }
  } else if ((al_equal(opstr, "tailcall.rt") && (!(rgA === null)))) {
    if (al_truthy(xaAirVRtReturnsValP(cname, fnMap))) {
      return ea;
    } else {
      return xaAirVPushErr(
        ea,
        fnName,
        blkName,
        src,
        ("tailcall.rt ret-guard target must return tagged val: " + al_str(cname))
      );
    }
  } else if ((al_equal(opstr, "tailcall.rt") && (!(callee === null)))) {
    return xaAirVCheckTailcallRets(cname, xaAirFnRets(callee), fnRets, fnName, blkName, src, opstr, ea);
  } else if (((!(rgA === null)) || (pairp(fnRets) && al_truthy(xaAirVAllValTypesP(fnRets))))) {
    return ea;
  } else if (al_equal(opstr, "tailcall.clo")) {
    return xaAirVPushErr(ea, fnName, blkName, src, xaAirVTailcallValRetMsg("tailcall.clo", fnRets));
  } else if ((al_equal(opstr, "tailcall.rt") && al_truthy(xaAirVRtTaggedValNameP(cname)))) {
    return xaAirVPushErr(
      ea,
      fnName,
      blkName,
      src,
      xaAirVTailcallValRetMsg(("tailcall.rt to " + cname), fnRets)
    );
  } else {
    return ea;
  }
}

/** Verifies a block's terminator opcode, arity, operands, ret/catch-ret ABI limits, br/switch/trap, and tailcall sigs. */
export function xaAirVCheckTermStruct(term: unknown, blocks: unknown, blkidx: unknown, valtbl: unknown, dataMap: unknown, fnMap: unknown, fnRets: unknown, fnName: unknown, blkName: unknown, allowLeafBailP: unknown, errs: unknown): unknown {
  if ((term === null)) {
    return xaAirVPushErr(errs, fnName, blkName, null, "Block is missing a terminator");
  } else {
    const op = xaAirTermOp(term);
    const opstr = al_str(op);
    const args = xaAirTermArgs(term);
    const src = xaAirTermSrc(term);
    const info = xaAirOpInfo(op);
    const nargs = xaListLen(args);
    const e1 = (
      (info === null)
        ? xaAirVPushErr(errs, fnName, blkName, src, ("Unknown terminator op " + opstr))
        : (() => {
          const catstr = al_str(nth(1n, info));
          const minA = nth(2n, info);
          const maxA = nth(3n, info);
          const ea = (
            al_equal(catstr, "term")
              ? errs
              : xaAirVPushErr(
                errs,
                fnName,
                blkName,
                src,
                xaCat4("Expected term category \"term\" for ", opstr, ", got ", catstr)
              )
          );
          const eb = (
            ((nargs >= minA) && ((maxA === null) || (maxA < 0n) || (nargs <= maxA)))
              ? ea
              : xaAirVPushErr(
                ea,
                fnName,
                blkName,
                src,
                xaCat5(
                  "Terminator arg count mismatch for ",
                  opstr,
                  ": got ",
                  al_str(nargs),
                  xaCat5(", expected [", al_str(minA), "..", al_str(maxA), "]")
                )
              )
          );
          return eb;
        })()
    );
    const attrs = xaAirTermAttrs(term);
    const e1a = (
      (pairp(attrs) && (xaAirVOrdAttrCount(attrs) > 0n))
        ? xaAirVPushErr(e1, fnName, blkName, src, "Ordering attributes are not valid on terminators")
        : e1
    );
    const e2a = xaAirVCheckOpList(args, blocks, blkidx, valtbl, dataMap, fnName, blkName, src, null, e1a);
    const e2 = (
      ((!al_truthy(xaAirVTailcallOpP(opstr))) &&
        (!(xaAirVGetAttr(xaAirTermAttrs(term), "ret-guard") === null)))
        ? xaAirVPushErr(
          e2a,
          fnName,
          blkName,
          src,
          ("ret-guard attribute is only valid on tailcall terminators, not " + opstr)
        )
        : e2a
    );
    const e3 = (al_equal(opstr, "ret") ? (() => {
      const mvc = xaAirVCountMvOps(args, valtbl, 0n, 0n);
      const ea = xaAirVCheckMvCounts(head(mvc), tail(mvc), "ret", fnName, blkName, src, e2);
      return xaAirVCheckRetTypes(
        args,
        fnRets,
        xaAirVHasAttrP(xaAirFnAttrs(xaSbGetVal(fnName, fnMap)), "var-results"),
        0n,
        fnName,
        blkName,
        src,
        valtbl,
        ea
      );
    })() : (al_equal(opstr, "h.catch-ret") ? (() => {
      const mvc = xaAirVCountMvOps(args, valtbl, 0n, 0n);
      const ea = xaAirVCheckMvCounts(head(mvc), 0n, "h.catch-ret", fnName, blkName, src, e2);
      if ((tail(mvc) > 0n)) {
        return xaAirVPushErr(ea, fnName, blkName, src, "h.catch-ret does not support FP/SIMD operands");
      } else {
        return ea;
      }
    })() : (al_equal(opstr, "jump") ? (
      ((nargs === 1n) && al_eq(xaAirVOpTag(head(args)), sym("blk-ref")))
        ? e2
        : xaAirVPushErr(e2, fnName, blkName, src, "jump requires single blk-ref argument")
    ) : (al_equal(opstr, "br") ? (() => {
      const ea = (
        (nargs === 3n)
          ? (() => {
            const cty = xaAirVOpType(head(args), valtbl);
            if (((!(cty === null)) && al_truthy(xaAirVTypeIsP(cty, "b1")))) {
              return e2;
            } else {
              return xaAirVPushErr(e2, fnName, blkName, src, ("br condition must have type b1, got " + formatSexp(cty)));
            }
          })()
          : e2
      );
      if (((nargs === 3n) &&
        al_eq(xaAirVOpTag(nth(1n, args)), sym("blk-ref")) &&
        al_eq(xaAirVOpTag(nth(2n, args)), sym("blk-ref")))) {
        return ea;
      } else {
        return xaAirVPushErr(ea, fnName, blkName, src, "br requires two blk-ref targets");
      }
    })() : (al_equal(opstr, "switch") ? (
      pairp(args)
        ? (() => {
          const sty = xaAirVOpType(head(args), valtbl);
          const ea = (
            ((!(sty === null)) &&
              (al_truthy(xaAirVTypeIsP(sty, "val")) || al_truthy(xaAirVRawIntTypeP(sty))))
              ? e2
              : xaAirVPushErr(
                e2,
                fnName,
                blkName,
                src,
                ("switch scrutinee must be val or raw integer, got " + formatSexp(sty))
              )
          );
          return xaAirVCheckSwitchArms(tail(args), new Map(), fnName, blkName, src, ea);
        })()
        : e2
    ) : (al_equal(opstr, "trap") ? xaAirVCheckTrapTerm(args, fnName, blkName, src, allowLeafBailP, e2) : (al_truthy(xaAirVTailcallOpP(opstr)) ? xaAirVCheckTailcallTerm(term, opstr, args, valtbl, fnMap, fnRets, fnName, blkName, src, e2) : e2)))))));
    return e3;
  }
}

/**
 * Iterates over all basic blocks to verify blkidx consistency, block params, instructions, and terminators.
 * `allow-leaf-bail-p` is carried unchanged into every terminator check (xa-air-v-check-trap-term).
 */
export function xaAirVCheckBlksStruct(blocks: unknown, b: unknown, nb: unknown, blkidx: unknown, valtbl: unknown, dataMap: unknown, fnMap: unknown, fnRets: unknown, seenDefs: unknown, fmask: unknown, fnName: unknown, privP: unknown, allowLeafBailP: unknown, errs: unknown): unknown {
  if ((b >= nb)) {
    return [seenDefs, errs, fmask];
  } else {
    const blk = xaAirVBlkAt(blocks, b);
    const bname = xaAirBlkName(blk);
    const insts = xaAirBlkInsts(blk);
    const bid0 = xaSbGetVal(bname, blkidx);
    const e1 = (
      ((bid0 === null) || (!(bid0 === b)))
        ? xaAirVPushErr(errs, fnName, bname, null, "Block index mismatch in blkidx")
        : errs
    );
    const pres = xaAirVRegCheckBlkParams(xaAirBlkParams(blk), b, valtbl, seenDefs, fmask, fnName, bname, e1);
    const ns1 = nth(0n, pres);
    const e2 = nth(1n, pres);
    const fm1 = nth(2n, pres);
    const ires = xaAirVCheckInstsStruct(insts, 0n, xaAirVNinsts(insts), b, null, blocks, blkidx, valtbl, dataMap, fnMap, ns1, fm1, fnName, bname, privP, e2);
    const ns2 = nth(0n, ires);
    const fm2 = nth(2n, ires);
    const __th_1 = ires;
    const __th_2 = nth(1n, __th_1);
    const __th_3 = xaAirVCheckTermStruct(xaAirBlkTerm(blk), blocks, blkidx, valtbl, dataMap, fnMap, fnRets, fnName, bname, allowLeafBailP, __th_2);
    return xaAirVCheckBlksStruct(blocks, al_wrap((b + 1n)), nb, blkidx, valtbl, dataMap, fnMap, fnRets, ns2, fm2, fnName, privP, allowLeafBailP, __th_3);
  }
}

/** Converts a list of capability names or bitmasks into a combined mask, reporting unknown capabilities. */
export function xaAirVCapsToMask(caps: unknown, acc: unknown, fnName: unknown, blkName: unknown, src: unknown, errs: unknown): unknown {
  if ((caps === null)) {
    return cons(acc, errs);
  } else {
    const c = head(caps);
    if (numberp(c)) {
      return xaAirVCapsToMask(tail(caps), (acc | c), fnName, blkName, src, errs);
    } else {
      const b = xaAirCapBit(al_str(c));
      if ((numberp(b) && (!(b === 0n)))) {
        return xaAirVCapsToMask(tail(caps), (acc | b), fnName, blkName, src, errs);
      } else {
        return xaAirVCapsToMask(tail(caps), acc, fnName, blkName, src, xaAirVPushErr(errs, fnName, blkName, src, ("Unknown capability " + al_str(c))));
      }
    }
  }
}

/** Verifies each required capability in a list against a function's allowed capability set. */
export function xaAirVCheckReqCapList(reqs: unknown, allowed: unknown, fnName: unknown, blkName: unknown, src: unknown, ctx: unknown, errs: unknown): unknown {
  if ((reqs === null)) {
    return errs;
  } else {
    const r = head(reqs);
    if (numberp(r)) {
      if (((r === 0n) || al_truthy(xaAirCapAllowedP(r, allowed)))) {
        return xaAirVCheckReqCapList(tail(reqs), allowed, fnName, blkName, src, ctx, errs);
      } else {
        return xaAirVCheckReqCapList(tail(reqs), allowed, fnName, blkName, src, ctx, xaAirVPushErr(
          errs,
          fnName,
          blkName,
          src,
          xaCat4("Capability violation in ", ctx, ": requires ", al_str(r))
        ));
      }
    } else if ((xaAirCapBit(al_str(r)) === 0n)) {
      return xaAirVCheckReqCapList(tail(reqs), allowed, fnName, blkName, src, ctx, xaAirVPushErr(errs, fnName, blkName, src, xaCat4("Unknown capability ", al_str(r), " in ", ctx)));
    } else if (al_truthy(xaAirCapAllowedP(al_str(r), allowed))) {
      return xaAirVCheckReqCapList(tail(reqs), allowed, fnName, blkName, src, ctx, errs);
    } else {
      return xaAirVCheckReqCapList(tail(reqs), allowed, fnName, blkName, src, ctx, xaAirVPushErr(
        errs,
        fnName,
        blkName,
        src,
        xaCat4("Capability violation in ", ctx, ": requires ", al_str(r))
      ));
    }
  }
}

/** Checks whether a single capability, list, or bitmask is permitted by a function's declared capabilities. */
export function xaAirVCheckCapAllowed(req: unknown, allowed: unknown, fnName: unknown, blkName: unknown, src: unknown, ctx: unknown, errs: unknown): unknown {
  if (((req === null) || al_equal(req, 0n))) {
    return errs;
  } else if (numberp(allowed)) {
    if (numberp(req)) {
      if (((req === 0n) || al_truthy(xaAirCapAllowedP(req, allowed)))) {
        return errs;
      } else {
        return xaAirVPushErr(
          errs,
          fnName,
          blkName,
          src,
          xaCat4("Capability violation in ", ctx, ": requires ", formatSexp(req))
        );
      }
    } else if (pairp(req)) {
      const mr = xaAirVCapsToMask(req, 0n, fnName, blkName, src, errs);
      const rmask = head(mr);
      const e1 = tail(mr);
      if (((rmask === 0n) || al_truthy(xaAirCapAllowedP(rmask, allowed)))) {
        return e1;
      } else {
        return xaAirVPushErr(
          e1,
          fnName,
          blkName,
          src,
          xaCat4("Capability violation in ", ctx, ": requires ", formatSexp(req))
        );
      }
    } else {
      const rmask = xaAirCapBit(al_str(req));
      if (((rmask === null) || (rmask === 0n))) {
        return xaAirVPushErr(errs, fnName, blkName, src, xaCat4("Unknown capability ", al_str(req), " in ", ctx));
      } else if (al_truthy(xaAirCapAllowedP(rmask, allowed))) {
        return errs;
      } else {
        return xaAirVPushErr(
          errs,
          fnName,
          blkName,
          src,
          xaCat4("Capability violation in ", ctx, ": requires ", al_str(req))
        );
      }
    }
  } else if (pairp(req)) {
    return xaAirVCheckReqCapList(req, allowed, fnName, blkName, src, ctx, errs);
  } else {
    if ((xaAirCapBit(al_str(req)) === 0n)) {
      return xaAirVPushErr(errs, fnName, blkName, src, xaCat4("Unknown capability ", al_str(req), " in ", ctx));
    } else if (al_truthy(xaAirCapAllowedP(al_str(req), allowed))) {
      return errs;
    } else {
      return xaAirVPushErr(
        errs,
        fnName,
        blkName,
        src,
        xaCat4("Capability violation in ", ctx, ": requires ", al_str(req))
      );
    }
  }
}

/** Validates (cap ...) and (caps ...) instruction/terminator attributes against the function's capabilities. */
export function xaAirVCheckAttrCaps(attrs: unknown, allowed: unknown, fnName: unknown, blkName: unknown, src: unknown, opstr: unknown, errs: unknown, hasCap: unknown): unknown {
  if ((attrs === null)) {
    return cons(hasCap, errs);
  } else {
    const a = head(attrs);
    if ((pairp(a) && al_equal(al_str(head(a)), "cap") && pairp(tail(a)))) {
      const e1 = xaAirVCheckCapAllowed(nth(1n, a), allowed, fnName, blkName, src, opstr, errs);
      return xaAirVCheckAttrCaps(tail(attrs), allowed, fnName, blkName, src, opstr, e1, true);
    } else if ((pairp(a) && al_equal(al_str(head(a)), "caps"))) {
      const e1 = xaAirVCheckCapAllowed(tail(a), allowed, fnName, blkName, src, opstr, errs);
      return xaAirVCheckAttrCaps(tail(attrs), allowed, fnName, blkName, src, opstr, e1, (al_truthy(hasCap) ? hasCap : al_bool((!(tail(a) === null)))));
    } else {
      return xaAirVCheckAttrCaps(tail(attrs), allowed, fnName, blkName, src, opstr, errs, hasCap);
    }
  }
}

/**
 * `(own . deps)` plus one op's charges (what xa-air-v-check-op-caps-eff requires of it, a module callee or closure
 * target counted as a dependency instead of by its caps, its declared caps forgiven on the closure's caps attrs, and
 * no (dyn Trait) thunk charged), or 'unk once a direct call leaves the module.
 */
export function xaAirVEffAdd(acc: unknown, op: unknown, args: unknown, attrs: unknown, fnMap: unknown): unknown {
  if (al_eq(acc, sym("unk"))) {
    return acc;
  } else {
    const opstr = al_str(op);
    const cn = xaAirVCalleeName(args);
    const dep = xaAirVEffDep(opstr, args, fnMap);
    const pa = xaAirVGetAttr(attrs, "pure");
    const am = xaAirVCapMinus(xaAirVAttrsReqMask(attrs, 0n), xaAirVCloDeclMask(opstr, args, fnMap));
    const ext = (
      (al_equal(opstr, "h.clo.new") && (!al_truthy(xaAirVDynThunkP(cn))))
        ? xaAirVCloExt(cn, fnMap)
        : null
    );
    if (((dep === null) && al_truthy(xaAirVCallOpP(opstr)) && stringp(cn))) {
      return sym("unk");
    } else {
      return cons(
        ((head(acc) | xaAirVReqMask(xaAirVOpExtraCap(xaAirOpInfo(op)), 0n)) | ((am | xaAirVReqMask(((ext === null) ? null : nth(2n, ext)), 0n)) | (
          ((al_equal(opstr, "call.clo") || al_equal(opstr, "tailcall.clo") || al_equal(opstr, "h.mv.call")) &&
            ((pa === null) || (tail(pa) === null)))
            ? 256n
            : 0n
        ))),
        ((dep === null) ? tail(acc) : cons(dep, tail(acc)))
      );
    }
  }
}

/** `(own . deps)` charges of insts[i..n) onto `acc` (xa-air-v-eff-add). */
export function xaAirVEffInsts(insts: unknown, i: unknown, n: unknown, fnMap: unknown, acc: unknown): unknown {
  if ((al_eq(acc, sym("unk")) || (i >= n))) {
    return acc;
  } else {
    const ins = xaAirVInstAt(insts, i);
    return xaAirVEffInsts(insts, al_wrap((i + 1n)), n, fnMap, xaAirVEffAdd(acc, xaAirInstOp(ins), xaAirInstArgs(ins), xaAirInstAttrs(ins), fnMap));
  }
}

/** `(own . deps)` charges of the instructions and terminators of blocks[b..) onto `acc`, or 'unk. */
export function xaAirVEffBlks(blocks: unknown, b: unknown, nb: unknown, fnMap: unknown, acc: unknown): unknown {
  if ((al_eq(acc, sym("unk")) || (b >= nb))) {
    return acc;
  } else {
    const blk = xaAirVBlkAt(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const a1 = xaAirVEffInsts(insts, 0n, xaAirVNinsts(insts), fnMap, acc);
    const tm = xaAirBlkTerm(blk);
    return xaAirVEffBlks(blocks, al_wrap((b + 1n)), nb, fnMap, (
      (tm === null)
        ? a1
        : xaAirVEffAdd(a1, xaAirTermOp(tm), xaAirTermArgs(tm), xaAirTermAttrs(tm), fnMap)
    ));
  }
}

/** Checks privilege/capability constraints for one op or terminator and accumulates its effect bitmask. */
export function xaAirVCheckOpCapsEff(op: unknown, args: unknown, attrs: unknown, src: unknown, privP: unknown, fnCaps: unknown, fnMap: unknown, fnName: unknown, blkName: unknown, usedEff: unknown, errs: unknown): unknown {
  const opstr = al_str(op);
  const info = xaAirOpInfo(op);
  const opEff = xaAirVOpEff(info);
  const opFlags = xaAirVOpFlags(info);
  const aeres = xaAirVAttrEffMask(attrs, 0n, null);
  const hasAttrEff = head(aeres);
  const attrEff = tail(aeres);
  const extraCap = xaAirVOpExtraCap(info);
  const ffiI2pP = (() => {
    const ca = xaAirVGetAttr(attrs, "cap");
    return (
      (!(ca === null))
        ? (
          al_equal(al_str(tail(ca)), "ffi")
            ? (
              al_equal(opstr, "l.i64.to.ptr")
                ? true
                : (
                  al_equal(opstr, "call.ext")
                    ? true
                    : (
                      al_equal(opstr, "l.sym.addr")
                        ? (
                          pairp(args)
                            ? (
                              al_eq(xaAirVOpTag(head(args)), sym("imm-sym"))
                                ? (() => {
                                  const sn = al_str(xaAirVOpArg1(head(args)));
                                  return ((al_len(sn) >= 11n) ? stringEqAt(sn, 0n, "__alien_cb_") : null);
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
    );
  })();
  const e0 = (
    ((privP === null) && (ffiI2pP === null) && (!((opFlags & 1024n) === 0n)))
      ? xaAirVPushErr(
        errs,
        fnName,
        blkName,
        src,
        ("Privileged op " + (opstr + " requires privileged module"))
      )
      : errs
  );
  const e1 = (
    al_truthy(privP)
      ? e0
      : (() => {
        const ea = xaAirVCheckCapAllowed(extraCap, fnCaps, fnName, blkName, src, opstr, e0);
        const cr = xaAirVCheckAttrCaps(attrs, xaAirVAttrAllowed(opstr, args, fnCaps, fnMap), fnName, blkName, src, opstr, ea, null);
        const hasCap = head(cr);
        const eb = tail(cr);
        const ec = (
          (al_equal(opstr, "l.sys") && (hasCap === null))
            ? xaAirVPushErr(
              eb,
              fnName,
              blkName,
              src,
              "l.sys requires explicit (cap ...) attribute in non-privileged module"
            )
            : eb
        );
        if ((al_equal(opstr, "call.clo") || al_equal(opstr, "tailcall.clo") || al_equal(opstr, "h.mv.call"))) {
          const pa = xaAirVGetAttr(attrs, "pure");
          if (((!(pa === null)) && (!(tail(pa) === null)))) {
            return ec;
          } else {
            return xaAirVCheckCapAllowed("dyn", fnCaps, fnName, blkName, src, opstr, ec);
          }
        } else if (al_equal(opstr, "h.clo.new")) {
          const cname = xaAirVCalleeName(args);
          const local = xaAirVCloLocal(cname, fnMap);
          const ext = xaAirVCloExt(cname, fnMap);
          if (((al_truthy(local) || al_truthy(ext)) && (!al_truthy(xaAirVDynThunkP(cname))))) {
            return xaAirVCheckCapAllowed((al_truthy(local) ? xaAirVFnEffCaps(cname, local, fnMap) : nth(2n, ext)), fnCaps, fnName, blkName, src, xaCat3(opstr, " ", cname), ec);
          } else {
            return ec;
          }
        } else {
          return ec;
        }
      })()
  );
  const rgA = xaAirVGetAttr(attrs, "ret-guard");
  const rgTrap = (((!(rgA === null)) && (!(al_equal(tail(rgA), "any")))) ? 32n : 0n);
  if (al_truthy(xaAirVCallOpP(opstr))) {
    const cname = xaAirVCalleeName(args);
    const isNontail = (al_equal(opstr, "call") || al_equal(opstr, "call.u"));
    const callTrap = ((al_truthy(isNontail) ? 32n : 0n) | rgTrap);
    const callee = ((cname === null) ? null : xaSbGetVal(cname, fnMap));
    const recDiv = (al_equal(cname, fnName) ? 64n : 0n);
    if ((callee === null)) {
      return cons((((usedEff | opEff) | attrEff) | callTrap), e1);
    } else {
      const ceff = (() => {
        const ce = xaAirFnEffects(callee);
        if ((ce === null)) {
          return 0n;
        } else {
          return ce;
        }
      })();
      const u2 = ((((usedEff | ceff) | attrEff) | callTrap) | recDiv);
      const e2 = (
        al_truthy(privP)
          ? e1
          : xaAirVCheckCapAllowed(xaAirVFnEffCaps(cname, callee, fnMap), fnCaps, fnName, blkName, src, xaCat3(opstr, " ", cname), e1)
      );
      return cons(u2, e2);
    }
  } else if ((al_equal(opstr, "call.rt") || al_equal(opstr, "tailcall.rt"))) {
    const callTrap = ((al_equal(opstr, "call.rt") ? 32n : 0n) | rgTrap);
    const u1 = (
      (al_truthy(privP) && al_truthy(hasAttrEff))
        ? ((usedEff | attrEff) | callTrap)
        : (((usedEff | opEff) | attrEff) | callTrap)
    );
    return cons(u1, e1);
  } else if ((al_equal(opstr, "call.clo") || al_equal(opstr, "h.mv.call"))) {
    return cons((((usedEff | opEff) | attrEff) | 32n), e1);
  } else {
    return cons((((usedEff | opEff) | attrEff) | rgTrap), e1);
  }
}

/** Accumulates effect masks and checks privilege/capability rules across all instructions in a block. */
export function xaAirVCapsEffInsts(insts: unknown, i: unknown, n: unknown, privP: unknown, fnCaps: unknown, fnMap: unknown, fnName: unknown, blkName: unknown, usedEff: unknown, errs: unknown): unknown {
  if ((i >= n)) {
    return cons(usedEff, errs);
  } else {
    const inst = xaAirVInstAt(insts, i);
    const res = xaAirVCheckOpCapsEff(xaAirInstOp(inst), xaAirInstArgs(inst), xaAirInstAttrs(inst), xaAirInstSrc(inst), privP, fnCaps, fnMap, fnName, blkName, usedEff, errs);
    return xaAirVCapsEffInsts(insts, al_wrap((i + 1n)), n, privP, fnCaps, fnMap, fnName, blkName, head(res), tail(res));
  }
}

/** Accumulates effect masks and checks privilege/capability rules across all blocks' instructions and terminators. */
export function xaAirVCapsEffBlks(blocks: unknown, b: unknown, nb: unknown, privP: unknown, fnCaps: unknown, fnMap: unknown, fnName: unknown, usedEff: unknown, errs: unknown): unknown {
  if ((b >= nb)) {
    return cons(usedEff, errs);
  } else {
    const blk = xaAirVBlkAt(blocks, b);
    const bname = xaAirBlkName(blk);
    const insts = xaAirBlkInsts(blk);
    const r1 = xaAirVCapsEffInsts(insts, 0n, xaAirVNinsts(insts), privP, fnCaps, fnMap, fnName, bname, usedEff, errs);
    const term = xaAirBlkTerm(blk);
    const r2 = (
      (term === null)
        ? r1
        : xaAirVCheckOpCapsEff(xaAirTermOp(term), xaAirTermArgs(term), xaAirTermAttrs(term), xaAirTermSrc(term), privP, fnCaps, fnMap, fnName, bname, head(r1), tail(r1))
    );
    return xaAirVCapsEffBlks(blocks, al_wrap((b + 1n)), nb, privP, fnCaps, fnMap, fnName, head(r2), tail(r2));
  }
}

/** Tests whether any successor block has an RPO index <= the predecessor's (indicating a CFG back-edge). */
export function xaAirVHasBackEdgeSuccs(succs: unknown, predRpo: unknown, rpoNum: unknown): unknown {
  if ((succs === null)) {
    return null;
  } else {
    const srpo = xaSbGetVal(head(succs), rpoNum);
    if (((!(srpo === null)) && (srpo <= predRpo))) {
      return true;
    } else {
      return xaAirVHasBackEdgeSuccs(tail(succs), predRpo, rpoNum);
    }
  }
}

/** Detects whether a function's reachable CFG contains any loop back-edge (requiring div unless total). */
export function xaAirVHasBackEdgeP(rpo: unknown, succsM: unknown, rpoNum: unknown): unknown {
  if ((rpo === null)) {
    return null;
  } else {
    const b = head(rpo);
    const brpo = xaSbGetVal(b, rpoNum);
    const succs = xaSbGetVal(b, succsM);
    if (((!(succs === null)) && al_truthy(xaAirVHasBackEdgeSuccs(succs, brpo, rpoNum)))) {
      return true;
    } else {
      return xaAirVHasBackEdgeP(tail(rpo), succsM, rpoNum);
    }
  }
}

/** Verifies that declared function effects cover all body, callee, and loop effects and that capability checks hold. */
export function xaAirVCheckCapsAndEffects(fn: unknown, modAttrs: unknown, allowPrivP: unknown, fnMap: unknown, rpo: unknown, succsM: unknown, rpoNum: unknown, errs: unknown): unknown {
  const fnName = xaAirFnName(fn);
  const blocks = xaAirFnBlocks(fn);
  const nb = xaAirVNblks(blocks);
  const privP = (al_truthy(allowPrivP) ? xaAirVHasAttrP(modAttrs, "privileged") : null);
  const fnCaps = xaAirFnCaps(fn);
  const declEff = (() => {
    const de = xaAirFnEffects(fn);
    if ((de === null)) {
      return 0n;
    } else {
      return de;
    }
  })();
  const res = xaAirVCapsEffBlks(blocks, 0n, nb, privP, fnCaps, fnMap, fnName, 0n, errs);
  const loopDiv = (
    ((xaAirVHasAttrP(xaAirFnAttrs(fn), "total") === null) &&
      al_truthy(xaAirVHasBackEdgeP(rpo, succsM, rpoNum)))
      ? 64n
      : 0n
  );
  const usedEff = (head(res) | loopDiv);
  const e1 = tail(res);
  if (((usedEff & declEff) === usedEff)) {
    return e1;
  } else {
    const missing = al_wrap(((usedEff | declEff) - declEff));
    return xaAirVPushErr(
      e1,
      fnName,
      null,
      null,
      xaCat4(
        "Effect summary mismatch: declared mask ",
        al_str(declEff),
        " does not cover used effects ",
        (al_str(usedEff) + (" (missing bits " + (al_str(missing) + ")")))
      )
    );
  }
}

/**
 * Runs the full target-neutral AIR verifier pipeline on one function (structure, SSA, dom, regions, P1, alloc, reuse, caps).
 * Unchanged 5-argument entry: delegates with `allow-leaf-bail-p = nil`, so any `"leaf_bail"` trap is rejected.
 */
export function xaAirVVerifyFnOpts(fn: unknown, modAttrs: unknown, fnMap: unknown, dataMap: unknown, allowPrivP: unknown): unknown {
  return xaAirVVerifyFnOpts2(fn, modAttrs, fnMap, dataMap, allowPrivP, null);
}

/**
 * Internal entry (docs/ALIEN-LEAF-CABI-DESIGN.md Section 5.1): leaf clones call it with `allow-priv-p = nil` and
 * `allow-leaf-bail-p = t`; unprivileged `"noguard"` and `"no-tc"` are each rejected regardless of the flag.
 */
export function xaAirVVerifyFnOpts2(fn: unknown, modAttrs: unknown, fnMap: unknown, dataMap: unknown, allowPrivP: unknown, allowLeafBailP: unknown): unknown {
  const fnName = xaAirFnName(fn);
  const blocks = xaAirFnBlocks(fn);
  const nb = xaAirVNblks(blocks);
  const valtbl = xaAirFnValtbl(fn);
  const blkidx = xaAirFnBlkidx(fn);
  const fparams = xaAirFnParams(fn);
  const frets = xaAirFnRets(fn);
  const orderedVars = xaAirVOrderedVars(fn);
  const privP = (al_truthy(allowPrivP) ? xaAirVHasAttrP(modAttrs, "privileged") : null);
  const fattrs = xaAirFnAttrs(fn);
  const e0 = xaAirVCheckFnParams(fparams, new Map(), fnName, null);
  const e0p = xaAirVCheckExtraArgs(
    xaAirVExtraQwordsParams(fparams, 0n, 0n, 0n),
    "Function parameters",
    fnName,
    null,
    null,
    e0
  );
  const e0a = (
    ((privP === null) && al_truthy(xaAirVHasAttrP(fattrs, "noguard")))
      ? xaAirVPushErr(e0p, fnName, null, null, "Function attr noguard requires privileged module")
      : e0p
  );
  const e0t = (
    ((privP === null) && al_truthy(xaAirVHasAttrP(fattrs, "no-tc")))
      ? xaAirVPushErr(e0a, fnName, null, null, "Function attr no-tc requires privileged module")
      : e0a
  );
  const e0b = (
    ((privP === null) && al_truthy(xaAirVHasAttrP(fattrs, "entry")))
      ? xaAirVPushErr(e0t, fnName, null, null, "Function attr entry requires privileged module")
      : e0t
  );
  const e0c = (
    ((privP === null) &&
      (al_truthy(xaAirVHasAttrP(fattrs, "hw-sha1")) ||
        al_truthy(xaAirVHasAttrP(fattrs, "a64-aead-hw"))))
      ? xaAirVPushErr(
        e0b,
        fnName,
        null,
        null,
        "Function attr hw-sha1/a64-aead-hw requires privileged module"
      )
      : e0b
  );
  const e1a = xaAirVCheckFnRets(frets, 0n, fnName, e0c);
  const rmvc = xaAirVCountMvTypes(frets, 0n, 0n);
  const e1b = (
    (al_truthy(xaAirVHasAttrP(fattrs, "var-results")) &&
      (!(al_equal(frets, ["val", "val", "val", "val", "val", "val", "val", "val"]))))
      ? xaAirVPushErr(e1a, fnName, null, null, "Function attr var-results requires eight val result slots")
      : e1a
  );
  const e1 = xaAirVCheckMvCounts(head(rmvc), tail(rmvc), "Function return signature", fnName, null, null, e1b);
  if ((nb <= 0n)) {
    const errs = reverse(xaAirVPushErr(e1, fnName, null, null, "Function has no basic blocks"));
    return [al_bool((errs === null)), errs];
  } else {
    const blk0 = xaAirVBlkAt(blocks, 0n);
    const e2 = xaAirVCheckEntryParamsLoop(fparams, xaAirBlkParams(blk0), 0n, fnName, xaAirBlkName(blk0), e1);
    const featMask0 = xaAirVParamsFeatMask(fparams, valtbl, 0n);
    const sres = xaAirVCheckBlksStruct(blocks, 0n, nb, blkidx, valtbl, dataMap, fnMap, frets, new Map(), featMask0, fnName, privP, allowLeafBailP, e2);
    const seenDefs = nth(0n, sres);
    const e3 = nth(1n, sres);
    const featMask = nth(2n, sres);
    const e4 = xaAirVCheckValtblEntries(orderedVars, valtbl, seenDefs, fnName, e3);
    const e5 = xaAirVCheckUniqueConstValtblBlks(orderedVars, valtbl, blocks, fnName, e4);
    const cfg = xaAirVBuildCfgOpts(
      blocks,
      0n,
      nb,
      blkidx,
      new Map(),
      new Map(),
      new Map(),
      new Map(),
      new Map(),
      al_bool((!((featMask & 32n) === 0n)))
    );
    const edgesM = nth(0n, cfg);
    const succsM = nth(1n, cfg);
    const predsM = nth(2n, cfg);
    const inEdgesM = nth(3n, cfg);
    const htargetsM = nth(4n, cfg);
    const s0 = xaSbGetVal(0n, succsM);
    const rpo = xaAirVDfsRpoLoop([cons(0n, s0)], xaSbPut(0n, true, new Map()), null, succsM);
    const rpoNum = xaAirVBuildRpoNum(rpo, 0n, new Map());
    const idom = xaAirVComputeIdomLoop(rpo, predsM, xaSbPut(0n, 0n, new Map()), rpoNum);
    const e6 = xaAirVCheckDomBlks(blocks, 0n, nb, rpoNum, valtbl, idom, htargetsM, fnName, e5);
    const usesM = (
      (!((featMask & 24n) === 0n))
        ? xaAirVCountFnUses(blocks, 0n, nb, valtbl, new Map())
        : new Map()
    );
    const e7 = xaAirVCheckUniqueBlksUses(blocks, 0n, nb, inEdgesM, valtbl, usesM, fnName, e6);
    const rres = (
      ((e7 === null) && ((featMask & 97n) === 0n))
        ? cons(new Map(), e7)
        : xaAirVCheckRegionsCfg(fn, orderedVars, al_bool((!((featMask & 1n) === 0n))), succsM, e7)
    );
    const rstackM = head(rres);
    const e8 = tail(rres);
    const doYoungWb = (al_truthy(allowPrivP) ? allowPrivP : al_bool((!((featMask & 4n) === 0n))));
    const doP1 = (al_truthy(allowPrivP) ? allowPrivP : al_bool((!((featMask & 2n) === 0n))));
    const hptrs = (al_truthy(doYoungWb) ? xaAirVComputeHeapPtrs(blocks, edgesM) : new Map());
    const e9 = (
      al_truthy(doYoungWb)
        ? xaAirVCheckYoungAndWb(fn, rpo, rpoNum, succsM, inEdgesM, hptrs, fnMap, privP, orderedVars, e8)
        : e8
    );
    const e10 = xaAirVCheckP1AndAllocExt(
      fn,
      rpoNum,
      rstackM,
      dataMap,
      fnMap,
      privP,
      orderedVars,
      doP1,
      doYoungWb,
      e9
    );
    const e11 = (
      (!((featMask & 8n) === 0n))
        ? xaAirVCheckConsumeUses(fn, rpoNum, rstackM, orderedVars, usesM, e10)
        : e10
    );
    const e12 = xaAirVCheckCapsAndEffects(fn, modAttrs, allowPrivP, fnMap, rpo, succsM, rpoNum, e11);
    const errs = reverse(e12);
    return [al_bool((errs === null)), errs];
  }
}

/** Verifies a single AIR function with privileged mode enabled and an empty static data map. */
export function xaAirVerifyFn(fn: unknown, modAttrs: unknown, fnMap: unknown): unknown {
  return xaAirVVerifyFnOpts(fn, modAttrs, fnMap, new Map(), true);
}

/** Builds the module's static data label map while checking for duplicate labels, valid kinds, and valid payloads. */
export function xaAirVBuildDataMapOpts(dataList: unknown, dataMap: unknown, privP: unknown, errs: unknown): unknown {
  if ((dataList === null)) {
    return cons(dataMap, errs);
  } else {
    const d = head(dataList);
    const lbl = al_str(nth(0n, d));
    const kind = al_str(nth(1n, d));
    const hasPl = (pairp(tail(d)) && pairp(tail(tail(d))));
    const payload = (al_truthy(hasPl) ? nth(2n, d) : null);
    const e1 = (
      (!(al_truthy(xaSbHasP(lbl, dataMap))))
        ? errs
        : xaAirVPushErr(errs, "<module>", null, null, ("Duplicate data label " + lbl))
    );
    const e2 = (
      (al_truthy(xaAirDataKindValidP(kind)) || al_truthy(xaAirTypeValidP(kind)))
        ? e1
        : xaAirVPushErr(e1, "<module>", null, null, xaCat4("Invalid data kind ", kind, " on ", lbl))
    );
    const e3 = (
      ((hasPl === null) || al_truthy(xaAirVDataPayloadOkP(kind, payload)))
        ? e2
        : xaAirVPushErr(e2, "<module>", null, null, xaCat4("Invalid ", kind, " data payload on ", lbl))
    );
    const e4 = (
      ((privP === null) && al_equal(kind, "raw"))
        ? xaAirVPushErr(e3, "<module>", null, null, ("Raw data section requires privileged module on " + lbl))
        : e3
    );
    return xaAirVBuildDataMapOpts(tail(dataList), xaSbPut(lbl, kind, dataMap), privP, e4);
  }
}

/** Builds the module static-data kind map with privileged data kinds enabled by default. */
export function xaAirVBuildDataMap(dataList: unknown, dataMap: unknown, errs: unknown): unknown {
  return xaAirVBuildDataMapOpts(dataList, dataMap, true, errs);
}

/** Builds the module's function lookup table while rejecting duplicate function names. */
export function xaAirVBuildFnMap(funcs: unknown, fnMap: unknown, errs: unknown): unknown {
  if ((funcs === null)) {
    return cons(fnMap, errs);
  } else {
    const fn = head(funcs);
    const nm = xaAirFnName(fn);
    if ((!(al_truthy(xaSbHasP(nm, fnMap))))) {
      return xaAirVBuildFnMap(tail(funcs), xaSbPut(nm, fn, fnMap), errs);
    } else {
      return xaAirVBuildFnMap(tail(funcs), fnMap, xaAirVPushErr(errs, nm, null, null, "Duplicate function name in module"));
    }
  }
}

/** Identifies runtime-reserved linker labels (_start, rt_gc_entry, xa_init_program) forbidden as entry aliases. */
export function xaAirVReservedEntryLblP(lbl: unknown): unknown {
  return (al_equal(lbl, "_start") || (al_equal(lbl, "rt_gc_entry") || al_equal(lbl, "xa_init_program")));
}

/** Validates exported (entry ...) alias names against duplicates, function names, and reserved labels. */
export function xaAirVCheckEntryNamesLoop(xs: unknown, fnName: unknown, fnMap: unknown, seenAliases: unknown, errs: unknown): unknown {
  if ((xs === null)) {
    return cons(seenAliases, errs);
  } else {
    const x = head(xs);
    if ((stringp(x) || symbolp(x))) {
      const anm = (stringp(x) ? x : symbolToString(x));
      const e1 = (
        (!(al_truthy(xaSbHasP(anm, seenAliases))))
          ? errs
          : xaAirVPushErr(errs, fnName, null, null, ("Duplicate entry alias " + anm))
      );
      const e2 = (
        (!(al_truthy(xaSbHasP(anm, fnMap))))
          ? e1
          : xaAirVPushErr(e1, fnName, null, null, ("Entry alias collides with function name " + anm))
      );
      const e3 = (
        (xaAirVReservedEntryLblP(anm) === null)
          ? e2
          : xaAirVPushErr(e2, fnName, null, null, ("Entry alias collides with reserved label " + anm))
      );
      const nsa = ((!(al_truthy(xaSbHasP(anm, seenAliases)))) ? xaSbPut(anm, true, seenAliases) : seenAliases);
      return xaAirVCheckEntryNamesLoop(tail(xs), fnName, fnMap, nsa, e3);
    } else if ((pairp(x) && al_truthy(xaAirProperListP(x)))) {
      return xaAirVCheckEntryNamesLoop(xaAppendFast(x, tail(xs)), fnName, fnMap, seenAliases, errs);
    } else {
      return xaAirVCheckEntryNamesLoop(tail(xs), fnName, fnMap, seenAliases, errs);
    }
  }
}

/** Scans a function's attribute list to verify all (entry ...) alias declarations. */
export function xaAirVCheckFnEntryAliases(attrs: unknown, fnName: unknown, fnMap: unknown, seenAliases: unknown, errs: unknown): unknown {
  if ((attrs === null)) {
    return cons(seenAliases, errs);
  } else {
    const it = head(attrs);
    if ((pairp(it) && al_equal(stringDowncase(al_str(head(it))), "entry") && pairp(tail(it)))) {
      const res = xaAirVCheckEntryNamesLoop(tail(it), fnName, fnMap, seenAliases, errs);
      return xaAirVCheckFnEntryAliases(tail(attrs), fnName, fnMap, head(res), tail(res));
    } else {
      return xaAirVCheckFnEntryAliases(tail(attrs), fnName, fnMap, seenAliases, errs);
    }
  }
}

/** Verifies uniqueness and non-collision of (entry ...) aliases across every function in a module. */
export function xaAirVCheckAllEntryAliases(funcs: unknown, fnMap: unknown, seenAliases: unknown, errs: unknown): unknown {
  if ((funcs === null)) {
    return errs;
  } else {
    const fn = head(funcs);
    const res = xaAirVCheckFnEntryAliases(xaAirFnAttrs(fn), xaAirFnName(fn), fnMap, seenAliases, errs);
    return xaAirVCheckAllEntryAliases(tail(funcs), fnMap, head(res), tail(res));
  }
}

/** Verifies every function in a module sequentially and accumulates all verifier diagnostics. */
export function xaAirVVerifyFuncsLoop(funcs: unknown, modAttrs: unknown, fnMap: unknown, dataMap: unknown, allowPrivP: unknown, accErrs: unknown): unknown {
  if ((funcs === null)) {
    return accErrs;
  } else {
    const res = xaAirVVerifyFnOpts(head(funcs), modAttrs, fnMap, dataMap, allowPrivP);
    const ferrs = nth(1n, res);
    return xaAirVVerifyFuncsLoop(tail(funcs), modAttrs, fnMap, dataMap, allowPrivP, xaRevPrepend(ferrs, accErrs));
  }
}

/** Verifies an AIR module's attributes, static data, entry aliases, and functions with optional privilege allowance. */
export function xaAirVerifyModOpts(mod: unknown, allowPrivP: unknown): unknown {
  return xaAirVerifyModExtOpts(mod, allowPrivP, null);
}

/**
 * Verify a module with optional compiler-validated sibling closure signatures; AIR names are string keys. The W13-C
 * backstop (xa-air-wproof-verify-mod) rejects unproven worker calls and leaked claim facts.
 */
export function xaAirVerifyModExtOpts(mod: unknown, allowPrivP: unknown, extSigs: unknown): unknown {
  const funcs = xaAirModFuncs(mod);
  const modAttrs = xaAirModAttrs(mod);
  const dataList = xaAirModData(mod);
  const ep = (
    ((allowPrivP === null) && al_truthy(xaAirVHasAttrP(modAttrs, "privileged")))
      ? [("[AIR verify] " + (al_str(xaAirModName(mod)) + ": Module declares privileged attr without allow-privileged-p"))]
      : null
  );
  const modPrivP = (al_truthy(allowPrivP) ? xaAirVHasAttrP(modAttrs, "privileged") : null);
  const dmRes = xaAirVBuildDataMapOpts(dataList, new Map(), modPrivP, ep);
  const dataMap = head(dmRes);
  const e0 = tail(dmRes);
  const fmRes = xaAirVBuildFnMap(funcs, new Map(), e0);
  const fnMap0 = (al_truthy(extSigs) ? mapPut(head(fmRes), sym("xa-verify-extern-sigs"), extSigs) : head(fmRes));
  const fnMap = xaAirVAttachEffCaps(funcs, fnMap0, modPrivP);
  const e1 = tail(fmRes);
  const e1b = xaAirVCheckAllEntryAliases(funcs, fnMap, new Map(), e1);
  const e2 = xaAirWproofVerifyMod(funcs, xaAirVVerifyFuncsLoop(funcs, modAttrs, fnMap, dataMap, allowPrivP, e1b));
  const abiErr = xaAirW13bVerifyAbiMod(mod);
  const e3 = (
    (abiErr === null)
      ? e2
      : cons(("[AIR verify] " + (al_str(xaAirModName(mod)) + (": " + abiErr))), e2)
  );
  const errs = reverse(e3);
  return [al_bool((errs === null)), errs];
}

/** Public entry point verifying an unprivileged air-mod record. */
export function xaAirVerifyMod(mod: unknown): unknown {
  return xaAirVerifyModOpts(mod, null);
}

/** Parses and verifies textual AIR source as an unprivileged module. */
export function xaAirVerifyStr(src: unknown): unknown {
  const pr = xaAirParseStr(src);
  if ((head(pr) === null)) {
    return [null, [tail(pr)]];
  } else {
    return xaAirVerifyMod(tail(pr));
  }
}

/** Parses and verifies textual AIR source with privileged module features permitted. */
export function xaAirVerifyStrPriv(src: unknown): unknown {
  const pr = xaAirParseStr(src);
  if ((head(pr) === null)) {
    return [null, [tail(pr)]];
  } else {
    return xaAirVerifyModOpts(tail(pr), true);
  }
}

/** True when every `tag0` attr key on instructions in `iv[i..n)` is a string (never a symbol). */
// local
function xaAirR12fsTag0StrIv(iv: readonly unknown[], i: bigint, n: bigint): boolean {
  if ((i >= n)) {
    return true;
  } else {
    const at = xaAirInstAttrs(al_vec_ref(iv, i));
    const bad = (
      al_truthy(xaAirVHasAttrP(at, "tag0"))
        ? (pairp(head(at)) && al_bool((!stringp(head(head(at))))))
        : null
    );
    if (al_truthy(bad)) {
      return null;
    } else {
      return xaAirR12fsTag0StrIv(iv, al_wrap((i + 1n)), n);
    }
  }
}

/** Direct AIR-L text harness for R12-1 `tag0` string-key and falsy-`tag0` soundness unit tests. */
export function xaAirOptR12UnboxFixSelText(src: string): unknown {
  const pr = xaAirParseStr(src);
  if ((head(pr) === null)) {
    throw new Error(tail(pr));
  } else {
    const m = tail(pr);
    const f = head(xaAirModFuncs(m));
    const f1 = xaAirOptR12UnboxFixSelFn(f);
    const m1 = xaAirMkMod(xaAirModName(m), xaAirModData(m), [f1], xaAirModAttrs(m));
    const vr = xaAirVerifyMod(m1);
    const b0 = al_vec_ref(xaAirFnBlocks(f1), 0n);
    const iv = xaAirBlkInsts(b0);
    return [head(vr), xaAirR12fsTag0StrIv(iv, 0n, al_len(iv)), xaAirPrintMod(m1)];
  }
}

/** Tags each function in `fns` with `mod-local` for `xa-air-r7m-dead-ptw-text`. */
// local
function xaAirR7mTagMl(fns: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    const f = head(fns);
    return xaAirR7mTagMl(tail(fns), cons(
      xaAirMkFn(
        xaAirFnName(f),
        xaAirFnParams(f),
        xaAirFnRets(f),
        xaAirFnEffects(f),
        xaAirFnCaps(f),
        xaAirFnBlocks(f),
        xaAirFnValtbl(f),
        xaAirFnValord(f),
        xaAirFnBlkidx(f),
        cons("mod-local", xaAirFnAttrs(f))
      ),
      acc
    ));
  }
}

/** Direct AIR-L text harness verifying `xa-air-r7m-ptw-wrappers` and `xa-air-r7m-dead-ptw-map-data`. */
export function xaAirR7mDeadPtwText(src: string): unknown {
  const pr = xaAirParseStr(src);
  if ((head(pr) === null)) {
    throw new Error(tail(pr));
  } else {
    const m = tail(pr);
    const fns = xaAirR7mTagMl(xaAirModFuncs(m), null);
    const ptwM = xaAirR3PtwTwinsMap(fns);
    const wrM = xaAirR7mPtwWrappers(mapKeys(ptwM), ptwM, new Map());
    const dm = xaAirR7mDeadPtwMapData(fns, ptwM, xaAirModData(m));
    return [mapKeys(wrM), mapKeys(dm)];
  }
}

