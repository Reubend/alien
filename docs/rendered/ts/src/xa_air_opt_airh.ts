// [Alien pure view (ts) | 188 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
function mapPut(m: any, k: any, v: any): any { const out = new Map(m); out.set(k, v); return out; }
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
function al_vec_ref(v: any, i: any): any { // negative i counts from the end; out of range is an error
  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= v.length) throw new Error("Index out of bounds");
  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
function al_div(a: any, b: any): any { // integers (BigInt): floored division (rounds toward -infinity); f64: true division; mixing is an error
  if (typeof a === "bigint" && typeof b === "bigint") {
    if (b === 0n) throw new Error("division by zero");
    const q = a / b; return (a % b !== 0n && (a < 0n) !== (b < 0n)) ? q - 1n : q;
  }
  if (typeof a === "number" && typeof b === "number") return a / b;
  throw new TypeError("Cannot mix integer and float operands");
}
function al_mod(a: any, b: any): any { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Retrieves known facts for an AIR-H operand from the fact-map or directly from immediate tags. */
export function xaAirOptHOpFacts(opnd: unknown, fm: unknown): unknown {
  if ((!pairp(opnd))) {
    return null;
  } else {
    const tag = head(opnd);
    if (al_eq(tag, sym("var"))) {
      return xaAirOptFmapGet(fm, nth(1n, opnd));
    } else if (al_eq(tag, sym("imm-nil"))) {
      return [["tag", 7n]];
    } else if ((al_eq(tag, sym("imm-t")) || al_eq(tag, sym("imm-sym")))) {
      return [["kind", "symbol"]];
    } else {
      return null;
    }
  }
}

/** Seeds a block's entry fact-map with facts already annotated on its SSA block parameters. */
export function xaAirOptHSeedParams(params: unknown, fm: unknown): unknown {
  if ((params === null)) {
    return fm;
  } else {
    const p = head(params);
    const nm = xaAirVParamName(p);
    const pf = xaAirVParamFacts(p);
    return xaAirOptHSeedParams(tail(params), xaAirOptFmapAddList(fm, nm, pf));
  }
}

/** Filter unreachable predecessors only when the rank map is supplied. The CFG already deduplicates edges. */
// local
function xaAirOptHFilterRpreds(preds: unknown, rpoNum: unknown, acc: unknown): unknown {
  if ((preds === null)) {
    return reverse(acc);
  } else {
    const p = head(preds);
    return xaAirOptHFilterRpreds(tail(preds), rpoNum, (al_truthy(xaAirOptRnHas(rpoNum, p)) ? cons(p, acc) : acc));
  }
}

/** The common fully reachable CFG can share its predecessor list directly. */
// local
function xaAirOptHRpreds(preds: unknown, rpoNum: unknown): unknown {
  if (((rpoNum === null) || (preds === null))) {
    return preds;
  } else if ((tail(preds) === null)) {
    if (al_truthy(xaAirOptRnHas(rpoNum, head(preds)))) {
      return preds;
    } else {
      return null;
    }
  } else {
    return xaAirOptHFilterRpreds(preds, rpoNum, null);
  }
}

/** Checks whether every reachable predecessor has finished single-pass RPO fact propagation. */
export function xaAirOptHAllDoneP(preds: unknown, doneM: unknown): unknown {
  if ((preds === null)) {
    return true;
  } else if ((!doneM.has(head(preds)))) {
    return null;
  } else {
    return xaAirOptHAllDoneP(tail(preds), doneM);
  }
}

/** Read a saved block exit or pre-catch field. An unprocessed predecessor has no snapshot. */
// local
function xaAirOptHExitField(exits: unknown, block: unknown, field: unknown): unknown {
  const snapshot = (exits.get(block) ?? null);
  if ((snapshot === null)) {
    return null;
  } else {
    return al_vec_ref(snapshot, field);
  }
}

/** Intersects exit fact-maps across all reachable predecessors of a CFG merge block. */
export function xaAirOptHInterPredsFm(preds: unknown, exitM: unknown, acc: unknown): unknown {
  if ((preds === null)) {
    return acc;
  } else {
    const pf = xaAirOptHExitField(exitM, head(preds), 0n);
    return xaAirOptHInterPredsFm(tail(preds), exitM, xaAirOptFmapInter(acc, pf));
  }
}

/** Intersects exit checked-value maps across all reachable predecessors so reused checks dominate the join. */
export function xaAirOptHInterPredsChk(preds: unknown, exits: unknown, acc: unknown): unknown {
  if ((preds === null)) {
    return acc;
  } else {
    const pc = xaAirOptHExitField(exits, head(preds), 1n);
    return xaAirOptHInterPredsChk(tail(preds), exits, xaAirOptFmapInter(acc, pc));
  }
}

/** Projects incoming branch-argument facts from one predecessor onto the target block's parameter names. */
export function xaAirOptHEdgeParamFacts(argOps: unknown, bparams: unknown, predFm: unknown, accM: unknown): unknown {
  if (((argOps === null) || (bparams === null))) {
    return accM;
  } else {
    const bp = head(bparams);
    const bnm = xaAirVParamName(bp);
    const af = xaAirOptHOpFacts(head(argOps), predFm);
    return xaAirOptHEdgeParamFacts(tail(argOps), tail(bparams), predFm, ((af === null) ? accM : mapPut(accM, bnm, af)));
  }
}

/** Intersects incoming edge-argument fact maps across multiple predecessors for each block parameter. */
export function xaAirOptHInterParamMaps(bparams: unknown, m1: unknown, m2: unknown, acc: unknown): unknown {
  if ((bparams === null)) {
    return acc;
  } else {
    const bnm = xaAirVParamName(head(bparams));
    const fl1 = (m1.get(bnm) ?? null);
    const fl2 = (m2.get(bnm) ?? null);
    if (((fl1 === null) || (fl2 === null))) {
      return xaAirOptHInterParamMaps(tail(bparams), m1, m2, acc);
    } else {
      const common = xaAirOptFactsInterLoop(fl1, fl2, null);
      return xaAirOptHInterParamMaps(tail(bparams), m1, m2, ((common === null) ? acc : mapPut(acc, bnm, common)));
    }
  }
}

/** Collects and intersects incoming branch-argument facts across all non-handler incoming edges. */
export function xaAirOptHCollectInParamFacts(inEdges: unknown, bparams: unknown, exitM: unknown, cur: unknown, hasAny: unknown): unknown {
  if ((inEdges === null)) {
    if (al_truthy(hasAny)) {
      return cur;
    } else {
      return new Map();
    }
  } else {
    const ed = head(inEdges);
    const pred = head(ed);
    const argOps = nth(1n, ed);
    const handlerP = nth(2n, ed);
    const pfm = xaAirOptHExitField(exitM, pred, 0n);
    if ((al_truthy(handlerP) || (argOps === null))) {
      return new Map();
    } else if ((pfm === null)) {
      return xaAirOptHCollectInParamFacts(tail(inEdges), bparams, exitM, cur, hasAny);
    } else {
      const pm = xaAirOptHEdgeParamFacts(argOps, bparams, pfm, new Map());
      if ((hasAny === null)) {
        return xaAirOptHCollectInParamFacts(tail(inEdges), bparams, exitM, pm, true);
      } else {
        return xaAirOptHCollectInParamFacts(tail(inEdges), bparams, exitM, xaAirOptHInterParamMaps(bparams, cur, pm, new Map()), true);
      }
    }
  }
}

/** Installs intersected incoming edge-argument facts for a block's parameters into its entry fact-map. */
export function xaAirOptHApplyEdgePfacts(bparams: unknown, pm: unknown, fm: unknown): unknown {
  if ((bparams === null)) {
    return fm;
  } else {
    const bnm = xaAirVParamName(head(bparams));
    const fl = (pm.get(bnm) ?? null);
    return xaAirOptHApplyEdgePfacts(tail(bparams), pm, ((fl === null) ? fm : xaAirOptFmapAddList(fm, bnm, fl)));
  }
}

/** Propagates (kind pair) up the h.car/h.cdr provenance chain once a child value is proven non-nil. */
export function xaAirOptHAddCarcdrParents(v: unknown, carcdrM: unknown, fm: unknown, steps: unknown): unknown {
  if (((steps >= 16n) || (al_len(carcdrM) === 0n))) {
    return fm;
  } else {
    const p = (carcdrM.get(v) ?? null);
    if ((p === null)) {
      return fm;
    } else {
      return xaAirOptHAddCarcdrParents(p, carcdrM, xaAirOptFmapAdd(fm, p, ["kind", "pair"]), al_wrap((steps + 1n)));
    }
  }
}

/**
 * Refines a single-predecessor block's entry fact-map along the true edge of an h.is or h.null? branch,
 * records internal `non-nil` along the false edge of an h.null? branch, propagates (kind pair) up any h.car/h.cdr
 * provenance chain when a value is proven non-nil, and on the true edge of `h.eq a b` shares each operand's type
 * facts with the other.
 */
export function xaAirOptHBranchEdgeFact(predBlk: unknown, curBname: unknown, condM: unknown, carcdrM: unknown, fm: unknown): unknown {
  const term = xaAirBlkTerm(predBlk);
  if (((!(term === null)) && al_equal(al_str(xaAirTermOp(term)), "br"))) {
    const targs = xaAirTermArgs(term);
    const cOp = nth(0n, targs);
    const tRef = nth(1n, targs);
    const fRef = nth(2n, targs);
    const tName = xaAirVOpArg1(tRef);
    const fName = xaAirVOpArg1(fRef);
    if ((al_eq(xaAirVOpTag(cOp), sym("var")) && (!(al_equal(tName, fName))))) {
      const ci = (condM.get(xaAirVOpArg1(cOp)) ?? null);
      if ((ci === null)) {
        return fm;
      } else if (al_equal(curBname, tName)) {
        if (al_eq(head(ci), sym("is"))) {
          const kf = xaAirOptHKindToFact(nth(1n, ci));
          const vn = nth(2n, ci);
          if ((kf === null)) {
            return fm;
          } else {
            const fm1 = xaAirOptFmapAdd(fm, vn, kf);
            if (al_truthy(xaAirOptHFactsNonNilP([kf]))) {
              return xaAirOptHAddCarcdrParents(vn, carcdrM, fm1, 0n);
            } else {
              return fm1;
            }
          }
        } else if (al_eq(head(ci), sym("null"))) {
          return xaAirOptFmapAdd(fm, nth(1n, ci), ["tag", 7n]);
        } else if (al_eq(head(ci), sym("eq"))) {
          return xaAirOptHEqEdgeFacts(fm, carcdrM, nth(1n, ci), nth(2n, ci));
        } else {
          return fm;
        }
      } else if ((al_equal(curBname, fName) && al_eq(head(ci), sym("null")))) {
        const vn = nth(1n, ci);
        const fm1 = xaAirOptFmapAdd(fm, vn, "non-nil");
        return xaAirOptHAddCarcdrParents(vn, carcdrM, fm1, 0n);
      } else {
        return fm;
      }
    } else {
      return fm;
    }
  } else {
    return fm;
  }
}

/** Keeps only representation facts (fix, kind, tag, non-nil) that hold for every word identical to a value. */
export function xaAirOptHTypeFacts(flist: unknown, acc: unknown): unknown {
  if ((flist === null)) {
    return acc;
  } else {
    const f = head(flist);
    return xaAirOptHTypeFacts(tail(flist), (
      (al_equal(f, "fix") ||
        al_equal(f, "non-nil") ||
        (pairp(f) && (al_equal(head(f), "kind") || al_equal(head(f), "tag"))))
        ? cons(f, acc)
        : acc
    ));
  }
}

/**
 * True edge of `h.eq a b`: both operands are the same word, so each var operand inherits the other's representation
 * facts, and a non-nil operand proves pair sources along both operands' h.car/h.cdr provenance chains.
 */
export function xaAirOptHEqEdgeFacts(fm: unknown, carcdrM: unknown, aOp: unknown, bOp: unknown): unknown {
  const af = xaAirOptHTypeFacts(xaAirOptHOpFacts(aOp, fm), null);
  const bf = xaAirOptHTypeFacts(xaAirOptHOpFacts(bOp, fm), null);
  const an = (al_eq(xaAirVOpTag(aOp), sym("var")) ? xaAirVOpArg1(aOp) : null);
  const bn = (al_eq(xaAirVOpTag(bOp), sym("var")) ? xaAirVOpArg1(bOp) : null);
  const fm1 = ((an === null) ? fm : xaAirOptFmapAddList(fm, an, bf));
  const fm2 = ((bn === null) ? fm1 : xaAirOptFmapAddList(fm1, bn, af));
  if ((al_truthy(xaAirOptHFactsNonNilP(af)) || al_truthy(xaAirOptHFactsNonNilP(bf)))) {
    const fm3 = ((an === null) ? fm2 : xaAirOptHAddCarcdrParents(an, carcdrM, fm2, 0n));
    if ((bn === null)) {
      return fm3;
    } else {
      return xaAirOptHAddCarcdrParents(bn, carcdrM, fm3, 0n);
    }
  } else {
    return fm2;
  }
}

/** Maps known call.rt runtime primitive names to their statically guaranteed return kind/fixnum fact. */
export function xaAirOptHRtProvenFact(rtn: unknown): unknown {
  if ((!(xaAirRtSimdFact(rtn) === null))) {
    return xaAirRtSimdFact(rtn);
  } else if ((al_equal(rtn, "rt_b_f64") ||
    al_equal(rtn, "rt_b_f64_i64") ||
    al_equal(rtn, "rt_b_f64_add") ||
    al_equal(rtn, "rt_b_f64_sub") ||
    al_equal(rtn, "rt_b_f64_mul") ||
    al_equal(rtn, "rt_b_f64_div") ||
    al_equal(rtn, "rt_b_f64_sqrt") ||
    al_equal(rtn, "rt_b_f64_floor") ||
    al_equal(rtn, "rt_b_f64_ceil") ||
    al_equal(rtn, "rt_b_f64_trunc") ||
    al_equal(rtn, "rt_f64_box") ||
    al_equal(rtn, "rt_b_f64_vec_ref") ||
    al_equal(xaWordRtKind(rtn), "f64") ||
    al_equal(rtn, "rt_b_f32_vec_ref") ||
    al_equal(rtn, "rt_b_f32_vec_sum") ||
    al_equal(rtn, "rt_b_f32_vec_dot") ||
    al_equal(rtn, "rt_b_f64_vec_sum") ||
    al_equal(rtn, "rt_b_f64_vec_dot") ||
    al_equal(rtn, "rt_ffi_read_f64") ||
    al_equal(rtn, "rt_ffi_read_f32") ||
    al_equal(rtn, "rt_ffi_f64_dot_ptr"))) {
    return ["kind", "f64"];
  } else if ((al_equal(rtn, "rt_b_f64_to_str") ||
    al_equal(rtn, "rt_b_number_to_string") ||
    al_equal(rtn, "rt_b_substring") ||
    al_equal(rtn, "rt_b_str") ||
    al_equal(rtn, "rt_b_string_downcase") ||
    al_equal(rtn, "rt_b_string_append") ||
    al_equal(xaWordRtKind(rtn), "string") ||
    al_equal(rtn, "rt_str_append2") ||
    al_equal(rtn, "rt_b_symbol_to_string") ||
    al_equal(rtn, "rt_b_string_ref") ||
    al_equal(rtn, "rt_b_string_join") ||
    al_equal(rtn, "rt_b_slice_to_string") ||
    al_equal(rtn, "rt_b_format_sexp") ||
    al_equal(rtn, "rt_b_sha256") ||
    al_equal(rtn, "rt_str_range_to_str") ||
    al_equal(rtn, "rt_b_mmap_file") ||
    al_equal(rtn, "rt_b_read_file") ||
    al_equal(rtn, "rt_b_bytes_concat") ||
    al_equal(rtn, "rt_b_bytes_byte") ||
    al_equal(rtn, "rt_ffi_read_str"))) {
    return ["kind", "string"];
  } else if ((al_equal(rtn, "rt_b_string_length") ||
    al_equal(rtn, "rt_b_vec_len") ||
    al_equal(rtn, "rt_b_char_code") ||
    al_equal(rtn, "rt_b_char_code_at") ||
    al_equal(rtn, "rt_b_map_len") ||
    al_equal(rtn, "rt_b_f64_vec_len") ||
    al_equal(rtn, "rt_b_i64_vec_len") ||
    al_equal(rtn, "rt_b_i32_vec_len") ||
    al_equal(rtn, "rt_b_f32_vec_len") ||
    al_equal(rtn, "rt_b_u8_vec_len") ||
    al_equal(rtn, "rt_b_i32_vec_ref") ||
    al_equal(rtn, "rt_b_u8_vec_ref") ||
    al_equal(rtn, "rt_b_len") ||
    al_equal(rtn, "rt_b_length") ||
    al_equal(rtn, "rt_b_string_find") ||
    al_equal(rtn, "rt_b_bytes_skip_ws") ||
    al_equal(rtn, "rt_b_bytes_scan_atom") ||
    al_equal(rtn, "rt_b_bytes_find_byte") ||
    al_truthy(xaWordRtFixresP(rtn)) ||
    al_equal(rtn, "rt_b_bytes_crc32c") ||
    al_equal(rtn, "rt_b_i64_vec_count_distinct_sel") ||
    al_equal(rtn, "rt_b_bytes_find_json_special") ||
    al_equal(rtn, "rt_b_bytes_skip_json_ws") ||
    al_equal(rtn, "rt_b_bytes_find_byte_in") ||
    al_equal(rtn, "rt_b_bytes_find_non_ascii") ||
    al_equal(rtn, "rt_b_bytes_find_html_special") ||
    al_equal(rtn, "rt_ffi_read_u8") ||
    al_equal(rtn, "rt_ffi_read_i64_fx") ||
    al_equal(rtn, "rt_ffi_read_i32") ||
    al_equal(rtn, "rt_ffi_read_u32") ||
    al_equal(rtn, "rt_ffi_read_u32_be") ||
    al_equal(rtn, "rt_ffi_memcpy") ||
    al_equal(rtn, "rt_ffi_memset") ||
    al_equal(rtn, "rt_ffi_find_json_special") ||
    al_equal(rtn, "rt_ffi_skip_json_ws") ||
    al_equal(rtn, "rt_ffi_copy_at") ||
    al_equal(rtn, "rt_ffi_scan_copy_json_str") ||
    al_equal(rtn, "rt_ffi_parse_i64_to") ||
    al_equal(rtn, "rt_ffi_read_leb128_to") ||
    al_equal(rtn, "rt_ffi_read_zigzag_to") ||
    al_equal(rtn, "rt_ffi_read_zigzag_array") ||
    al_equal(rtn, "rt_ffi_parse_f64_to") ||
    al_equal(rtn, "rt_ffi_write_leb128") ||
    al_equal(rtn, "rt_ffi_write_zigzag") ||
    al_equal(rtn, "rt_ffi_write_zigzag_from") ||
    al_equal(rtn, "rt_ffi_write_zigzag_array") ||
    al_equal(rtn, "rt_ffi_write_bytes") ||
    al_equal(rtn, "rt_ffi_write_i64_dec"))) {
    return "fix";
  } else if ((al_equal(rtn, "rt_ffi_write_i64") ||
    al_equal(rtn, "rt_ffi_write_i32") ||
    al_equal(rtn, "rt_ffi_write_u8") ||
    al_equal(rtn, "rt_ffi_write_f64") ||
    al_equal(rtn, "rt_ffi_write_f32") ||
    al_equal(rtn, "rt_ffi_write_u32_be") ||
    al_equal(rtn, "rt_ffi_write_u64_be"))) {
    return ["tag", 7n];
  } else if ((al_equal(rtn, "rt_ffi_read_i64_vec") ||
    al_equal(rtn, "rt_b_i64_vec_make") ||
    al_equal(rtn, "rt_b_fd_mmap_read_i64_vec") ||
    al_equal(rtn, "rt_b_i64_vec_from_list") ||
    al_equal(rtn, "rt_b_i64_vec_set") ||
    al_equal(rtn, "rt_b_bytes_to_i64_vec") ||
    al_equal(rtn, "rt_fbip_i64_vec_set") ||
    al_equal(rtn, "rt_b_i32_vec_hist") ||
    al_truthy(xaWordNttRtP(rtn)))) {
    return ["kind", "i64-vec"];
  } else if ((al_equal(rtn, "rt_b_i32_vec_make") ||
    al_equal(rtn, "rt_b_i32_vec_from_list") ||
    al_equal(rtn, "rt_b_fd_mmap_read_i32_vec") ||
    al_equal(rtn, "rt_b_bytes_to_i32_vec") ||
    al_equal(rtn, "rt_b_i32_vec_set") ||
    al_equal(rtn, "rt_fbip_i32_vec_set") ||
    al_equal(rtn, "rt_b_i32_vec_filter_range") ||
    al_equal(rtn, "rt_b_f64_vec_filter_sel") ||
    al_equal(rtn, "rt_b_i32_vec_add") ||
    al_equal(rtn, "rt_b_i32_vec_pack_cond") ||
    al_equal(rtn, "rt_b_i32_vec_filter_sel"))) {
    return ["kind", "i32-vec"];
  } else if ((al_equal(rtn, "rt_b_f32_vec_make") ||
    al_equal(rtn, "rt_b_f32_vec_from_list") ||
    al_equal(rtn, "rt_b_fd_mmap_read_f32_vec") ||
    al_equal(rtn, "rt_b_f32_vec_set") ||
    al_equal(rtn, "rt_fbip_f32_vec_set") ||
    al_equal(rtn, "rt_b_bytes_to_f32_vec") ||
    al_equal(rtn, "rt_b_f32_vec_add") ||
    al_equal(rtn, "rt_b_f32_vec_scale"))) {
    return ["kind", "f32-vec"];
  } else if ((al_equal(rtn, "rt_b_u8_vec_make") ||
    al_equal(rtn, "rt_b_u8_vec_from_list") ||
    al_equal(rtn, "rt_b_fd_mmap_read_u8") ||
    al_equal(rtn, "rt_b_u8_vec_set") ||
    al_equal(rtn, "rt_fbip_u8_vec_set") ||
    al_equal(rtn, "rt_b_i32_vec_mask_range") ||
    al_equal(rtn, "rt_b_u8_vec_copy_str") ||
    al_equal(rtn, "rt_fbip_u8_vec_copy_str") ||
    al_equal(rtn, "rt_b_f64_vec_mask_filter") ||
    al_equal(rtn, "rt_b_u8_vec_copy_str_2d") ||
    al_equal(rtn, "rt_fbip_u8_vec_copy_str_2d") ||
    al_equal(rtn, "rt_b_u8_vec_blit_2d") ||
    al_equal(rtn, "rt_fbip_u8_vec_blit_2d"))) {
    return ["kind", "u8-vec"];
  } else if ((al_equal(rtn, "rt_b_make_map") ||
    al_equal(rtn, "rt_b_map_put") ||
    al_equal(rtn, "rt_fbip_map_put") ||
    al_equal(rtn, "rt_b_map_from_pairs") ||
    al_equal(rtn, "rt_b_map_merge") ||
    al_equal(rtn, "rt_b_map_del"))) {
    return ["kind", "map"];
  } else if ((al_equal(rtn, "rt_b_sym") ||
    al_equal(rtn, "rt_b_string_to_symbol") ||
    al_equal(rtn, "rt_str_range_to_sym") ||
    al_equal(rtn, "rt_intern_buf_ptr") ||
    al_equal(rtn, "rt_intern_buf"))) {
    return ["kind", "symbol"];
  } else if ((al_equal(rtn, "rt_b_f64_vec_from_list") ||
    al_equal(rtn, "rt_b_f64_vec_set") ||
    al_equal(rtn, "rt_fbip_f64_vec_set") ||
    al_equal(rtn, "rt_b_f64_vec_add") ||
    al_equal(rtn, "rt_b_f64_vec_mul") ||
    al_equal(rtn, "rt_b_f64_vec_scale") ||
    al_equal(rtn, "rt_b_f64_vec_axpy") ||
    al_equal(rtn, "rt_fbip_f64_vec_axpy") ||
    al_equal(rtn, "rt_b_fd_mmap_read_f64_vec") ||
    al_equal(rtn, "rt_b_bytes_to_f64_vec") ||
    al_equal(rtn, "rt_ffi_read_f64_vec") ||
    al_equal(rtn, "rt_b_f64_vec_scatter_add") ||
    al_equal(rtn, "rt_b_f64_vec_mul_add1") ||
    al_equal(rtn, "rt_b_f64_vec_make"))) {
    return ["kind", "f64-vec"];
  } else {
    return xaWordRtKindFact(rtn);
  }
}

/** Derives the proven output kind/fixnum/tag fact of an AIR-H defining instruction via prefix-char dispatch. */
export function xaAirOptHDefProvenFact(opstr: unknown, args: unknown): unknown {
  if ((al_len(opstr) < 3n)) {
    return null;
  } else {
    const c0 = al_at(opstr, 0n);
    const c2 = al_at(opstr, 2n);
    if ((c0 === 99n)) {
      if ((al_equal(opstr, "call.rt") && pairp(args) && al_eq(xaAirVOpTag(nth(0n, args)), sym("imm-sym")))) {
        return xaAirOptHRtProvenFact(al_str(xaAirVOpArg1(nth(0n, args))));
      } else {
        return null;
      }
    } else if ((!(c0 === 104n))) {
      return null;
    } else if ((c2 === 99n)) {
      if (al_equal(opstr, "h.const")) {
        const a0 = nth(0n, args);
        if ((al_eq(xaAirVOpTag(a0), sym("imm-i")) && al_truthy(xaAirLFixnumFits(xaAirVOpArg1(a0))))) {
          return "fix";
        } else if (al_eq(xaAirVOpTag(a0), sym("imm-nil"))) {
          return ["tag", 7n];
        } else if ((al_eq(xaAirVOpTag(a0), sym("imm-t")) || al_eq(xaAirVOpTag(a0), sym("imm-sym")))) {
          return ["kind", "symbol"];
        } else {
          return null;
        }
      } else if (al_equal(opstr, "h.cons")) {
        return ["kind", "pair"];
      } else if (al_equal(opstr, "h.clo.new")) {
        return ["kind", "closure"];
      } else if (al_equal(opstr, "h.check")) {
        return xaAirOptHKindToFact(xaAirVOpArg1(nth(0n, args)));
      } else {
        return null;
      }
    } else if ((c2 === 102n)) {
      if (al_equal(opstr, "h.f64.box")) {
        return ["kind", "f64"];
      } else if ((al_equal(opstr, "h.fx.add") ||
        al_equal(opstr, "h.fx.sub") ||
        al_equal(opstr, "h.fx.mul") ||
        al_equal(opstr, "h.fx.div") ||
        al_equal(opstr, "h.fx.mod") ||
        al_equal(opstr, "h.fx.and") ||
        al_equal(opstr, "h.fx.or") ||
        al_equal(opstr, "h.fx.xor") ||
        al_equal(opstr, "h.fx.shl") ||
        al_equal(opstr, "h.fx.shr"))) {
        return "fix";
      } else {
        return null;
      }
    } else if ((c2 === 109n)) {
      if ((al_equal(opstr, "h.map.put") || al_equal(opstr, "h.map.put.reuse"))) {
        return ["kind", "map"];
      } else {
        return null;
      }
    } else if ((c2 === 114n)) {
      if (al_equal(opstr, "h.refine")) {
        return xaAirVOpArg1(nth(1n, args));
      } else {
        return null;
      }
    } else if ((c2 === 115n)) {
      if (al_equal(opstr, "h.str.cat")) {
        return ["kind", "string"];
      } else if ((al_equal(opstr, "h.str.len") || al_equal(opstr, "h.str.byte"))) {
        return "fix";
      } else {
        return null;
      }
    } else if ((c2 === 118n)) {
      if (al_equal(opstr, "h.vec.len")) {
        return "fix";
      } else if ((al_equal(opstr, "h.vec.new") ||
        al_equal(opstr, "h.vec.set") ||
        al_equal(opstr, "h.vec.set.reuse"))) {
        return ["kind", "vec"];
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Builds the composite "var::kind" key used to remember dominating h.check outputs for copy reuse. */
export function xaAirOptHChkKey(vn: unknown, kind: unknown): unknown {
  return xaCat3(vn, "::", kind);
}

/** Materializes a folded AIR-H b1 constant as (h.eq nil nil) for true or (h.eq nil t) for false. */
export function xaAirOptHB1FoldInst(dsts: unknown, src: unknown, attrs: unknown, truthP: unknown): unknown {
  const rhs = (al_truthy(truthP) ? [[sym("imm-nil")], [sym("imm-nil")]] : [[sym("imm-nil")], [sym("imm-t")]]);
  return xaAirMkInst(dsts, "h.eq", rhs, null, src, attrs);
}

/** Extracts a known 61-bit fixnum constant from an 'imm-i operand or the propagated constant-int map. */
export function xaAirOptHOpIntConst(opnd: unknown, cintM: unknown): unknown {
  if ((!pairp(opnd))) {
    return null;
  } else if (al_eq(head(opnd), sym("imm-i"))) {
    const v = nth(1n, opnd);
    if ((numberp(v) && (!f64p(v)) && al_truthy(xaAirLFixnumFits(v)))) {
      return cons(true, v);
    } else {
      return null;
    }
  } else if (al_eq(head(opnd), sym("var"))) {
    return xaAirOptPmapGet(cintM, nth(1n, opnd));
  } else {
    return null;
  }
}

/** Checks whether an operand is a constant integer in [-2^20, 2^20] for overflow-free shr1 addition proofs. */
export function xaAirOptHOpSmallConstP(opnd: unknown, cintM: unknown): unknown {
  const c = xaAirOptHOpIntConst(opnd, cintM);
  return (
    al_bool((!(c === null))) &&
    (al_bool((tail(c) >= -1048576n)) && al_bool((tail(c) <= 1048576n)))
  );
}

/** Checks whether a 'var operand is known to come from a fixnum right-shift by 1..60 bits. */
export function xaAirOptHOpShr1P(opnd: unknown, shr1M: unknown): unknown {
  return (al_eq(xaAirVOpTag(opnd), sym("var")) ? xaAirOptPmapHasP(shr1M, xaAirVOpArg1(opnd)) : null);
}

/** Intersects two string-keyed maps, retaining only keys present in both with equal values. */
export function xaAirOptHInterSbLoop(keys: unknown, m1: unknown, m2: unknown, acc: unknown): unknown {
  if ((keys === null)) {
    return acc;
  } else {
    const k = head(keys);
    const h1 = xaSbGet(k, m1);
    const h2 = xaSbGet(k, m2);
    if (((!(h1 === null)) && (!(h2 === null)) && al_equal(tail(h1), tail(h2)))) {
      return xaAirOptHInterSbLoop(tail(keys), m1, m2, mapPut(acc, k, tail(h1)));
    } else {
      return xaAirOptHInterSbLoop(tail(keys), m1, m2, acc);
    }
  }
}

/** Intersects two metadata maps (cint-m or shr1-m) at a CFG join, bailing out above xa-air-opt-join-limit. */
export function xaAirOptHInterSb(m1: unknown, m2: unknown): unknown {
  if (((al_len(m1) === 0n) ||
    (al_len(m2) === 0n) ||
    (al_len(m1) > xaAirOptJoinLimit()) ||
    (al_len(m2) > xaAirOptJoinLimit()))) {
    return new Map();
  } else {
    return xaAirOptHInterSbLoop(mapKeys(m1), m1, m2, new Map());
  }
}

/** Intersects (cint-m . shr1-m) fixnum-range metadata pairs across all reachable predecessors. */
export function xaAirOptHInterPredsMeta(rpreds: unknown, exits: unknown, cur: unknown): unknown {
  if ((rpreds === null)) {
    return cur;
  } else {
    const pm = xaAirOptHExitField(exits, head(rpreds), 2n);
    if ((pm === null)) {
      return cons(xaAirOptPmapEmpty(), xaAirOptPmapEmpty());
    } else {
      return xaAirOptHInterPredsMeta(tail(rpreds), exits, cons(xaAirOptPmapInter(head(cur), head(pm)), xaAirOptPmapInter(tail(cur), tail(pm))));
    }
  }
}

/** Drops a redundant variable check by redirecting its uses to the first dominating checked value, if any. */
// local
function xaAirOptHFactsCheckSubst(subst: unknown, chkM: unknown, d0: unknown, xOp: unknown, kind: unknown): unknown {
  const xnm = xaAirVOpArg1(xOp);
  const chkh = xaAirOptFmapGet(chkM, xaAirOptHChkKey(xnm, kind));
  const rep = ((chkh === null) ? xnm : head(chkh));
  return mapPut(subst, d0, [sym("var"), rep]);
}

/** For a retained check, learns the source's kind and propagates non-nil evidence to its pair ancestors. */
// local
function xaAirOptHFactsCheckSource(xvar: unknown, kf: unknown, carcdrM: unknown, fm: unknown): unknown {
  if ((stringp(xvar) && (!(kf === null)))) {
    const fm2a = xaAirOptFmapAdd(fm, xvar, kf);
    if (al_truthy(xaAirOptHFactsNonNilP([kf]))) {
      return xaAirOptHAddCarcdrParents(xvar, carcdrM, fm2a, 0n);
    } else {
      return fm2a;
    }
  } else {
    return fm;
  }
}

/** Infers an opcode's result fact, including fixnum add/sub when the range evidence rules out overflow. */
// local
function xaAirOptHFactsResult(singleDst: unknown, opstr: unknown, args: unknown, cintM: unknown, shr1M: unknown): unknown {
  const pf0 = (al_truthy(singleDst) ? xaAirOptHDefProvenFact(opstr, args) : null);
  if (((pf0 === null) &&
    al_truthy(singleDst) &&
    (al_equal(opstr, "h.add") || al_equal(opstr, "h.sub")) &&
    pairp(args) &&
    pairp(tail(args)))) {
    const a0 = nth(0n, args);
    const a1 = nth(1n, args);
    if (((al_truthy(xaAirOptHOpSmallConstP(a0, cintM)) && al_truthy(xaAirOptHOpShr1P(a1, shr1M))) ||
      (al_truthy(xaAirOptHOpSmallConstP(a1, cintM)) && al_truthy(xaAirOptHOpShr1P(a0, shr1M))))) {
      return "fix";
    } else {
      return null;
    }
  } else {
    return pf0;
  }
}

/** Extends the fact map with result and successful-consumer evidence, then copies source facts through h.refine. */
// local
function xaAirOptHFactsDefMap(opstr: unknown, d0: unknown, args: unknown, nfacts: unknown, postFact: unknown, carcdrM: unknown, fm: unknown): unknown {
  const fm1 = (stringp(d0) ? xaAirOptFmapAddList(fm, d0, nfacts) : fm);
  const fm1p = (
    (postFact === null)
      ? fm1
      : (() => {
        const v = head(postFact);
        const k = tail(postFact);
        const f = xaAirOptFmapAdd(fm1, v, ["kind", k]);
        if (al_equal(k, "pair")) {
          return xaAirOptHAddCarcdrParents(v, carcdrM, f, 0n);
        } else {
          return f;
        }
      })()
  );
  if ((al_equal(opstr, "h.refine") &&
    stringp(d0) &&
    pairp(args) &&
    al_eq(xaAirVOpTag(head(args)), sym("var")))) {
    return xaAirOptFmapAddList(fm1p, d0, xaAirOptFmapGet(fm1p, xaAirVOpArg1(head(args))));
  } else {
    return fm1p;
  }
}

/** Tracks pair ancestry through selectors and refinements, discarding it when the arena exits. */
// local
function xaAirOptHFactsCarcdrMap(isAexit: unknown, singleDst: unknown, opstr: unknown, d0: unknown, args: unknown, carcdrM: unknown): unknown {
  if (al_truthy(isAexit)) {
    return new Map();
  } else if ((al_truthy(singleDst) &&
    stringp(d0) &&
    (al_equal(opstr, "h.car") || al_equal(opstr, "h.cdr")) &&
    pairp(args) &&
    al_eq(xaAirVOpTag(nth(0n, args)), sym("var")))) {
    return mapPut(carcdrM, d0, xaAirVOpArg1(nth(0n, args)));
  } else if ((al_truthy(singleDst) &&
    stringp(d0) &&
    al_equal(opstr, "h.refine") &&
    pairp(args) &&
    al_eq(xaAirVOpTag(head(args)), sym("var")))) {
    const p = (carcdrM.get(xaAirVOpArg1(head(args))) ?? null);
    if ((p === null)) {
      return carcdrM;
    } else {
      return mapPut(carcdrM, d0, p);
    }
  } else {
    return carcdrM;
  }
}

/** Remembers fixnum constants for later arithmetic range proofs. */
// local
function xaAirOptHFactsCintMap(opstr: unknown, d0: unknown, args: unknown, cintM: unknown): unknown {
  if ((stringp(d0) && al_equal(opstr, "h.const") && pairp(args))) {
    const c0 = xaAirOptHOpIntConst(nth(0n, args), cintM);
    if ((c0 === null)) {
      return cintM;
    } else {
      return xaAirOptPmapPut(cintM, d0, tail(c0));
    }
  } else {
    return cintM;
  }
}

/** Remembers right shifts that bound the result's magnitude, preserving the bound through h.refine. */
// local
function xaAirOptHFactsShr1Map(opstr: unknown, d0: unknown, args: unknown, cintM: unknown, shr1M: unknown): unknown {
  if ((stringp(d0) && al_equal(opstr, "h.fx.shr") && pairp(args) && pairp(tail(args)))) {
    const sh = xaAirOptHOpIntConst(nth(1n, args), cintM);
    if (((!(sh === null)) && (tail(sh) >= 1n) && (tail(sh) <= 60n))) {
      return xaAirOptPmapPut(shr1M, d0, true);
    } else {
      return shr1M;
    }
  } else if ((al_equal(opstr, "h.refine") &&
    stringp(d0) &&
    pairp(args) &&
    al_truthy(xaAirOptHOpShr1P(head(args), shr1M)))) {
    return xaAirOptPmapPut(shr1M, d0, true);
  } else {
    return shr1M;
  }
}

/**
 * Propagates intra-block facts and substitutions, recording predicate evidence for CFG edges.
 * Carries the pre-catch snapshot and preserves the original instruction vector until an edit.
 */
// local
function xaAirOptHFactsInsts(insts: readonly unknown[], i: bigint, n: bigint, fm: unknown, chkM: unknown, condM: unknown, carcdrM: unknown, cintM: unknown, shr1M: unknown, subst: unknown, preFm: unknown, preChk: unknown, hasCe: unknown, acc: unknown, chg: unknown, mvM: unknown): unknown {
  if ((i >= n)) {
    return [
      (al_truthy(chg) ? xaAirListToVec(reverse(acc)) : insts),
      fm,
      chkM,
      condM,
      cintM,
      shr1M,
      subst,
      chg,
      preFm,
      preChk,
      hasCe,
      carcdrM
    ];
  } else {
    const orig = al_vec_ref(insts, i);
    const ins0 = ((al_len(subst) === 0n) ? orig : xaAirOptSubstInst(orig, subst));
    const subChg = al_bool((!(al_eq(ins0, orig))));
    const dsts = xaAirInstDsts(ins0);
    const op = xaAirInstOp(ins0);
    const args = xaAirInstArgs(ins0);
    const facts0 = xaAirInstFacts(ins0);
    const isrc = xaAirInstSrc(ins0);
    const attrs = xaAirInstAttrs(ins0);
    const opstr = (stringp(op) ? op : al_str(op));
    const d0 = (pairp(dsts) ? xaAirVDstName(head(dsts)) : null);
    const isCe = (al_bool((hasCe === null)) && al_equal(opstr, "h.catch.enter"));
    const npreFm = (al_truthy(isCe) ? fm : preFm);
    const npreChk = (al_truthy(isCe) ? chkM : preChk);
    const nhasCe = (al_truthy(hasCe) ? hasCe : isCe);
    const class_ = xaAirOptHFactsInstClass(opstr, dsts, args, condM);
    if (al_eq(class_, sym("check"))) {
      const kind = xaAirVOpArg1(nth(0n, args));
      const xOp = nth(1n, args);
      const xf = xaAirOptHOpFacts(xOp, fm);
      const canElide = (
        al_truthy(xaAirOptHFactsSatisfyP(xf, kind))
          ? al_bool((!(al_truthy(xaAirOptTagsHasP(facts0, "unique")))))
          : null
      );
      if (al_truthy(canElide)) {
        if (al_eq(xaAirVOpTag(xOp), sym("var"))) {
          const nsubst = xaAirOptHFactsCheckSubst(subst, chkM, d0, xOp, kind);
          return xaAirOptHFactsInsts(insts, al_wrap((i + 1n)), n, fm, chkM, condM, carcdrM, cintM, shr1M, nsubst, npreFm, npreChk, nhasCe, (al_truthy(chg) ? acc : xaAirOptGvnPrefix(insts, 0n, i, null)), true, mvM);
        } else {
          const kf = xaAirOptHKindToFact(kind);
          const nfacts = ((kf === null) ? facts0 : xaAirOptFactsAdd(facts0, kf));
          const nins = xaAirMkInst(dsts, "h.const", [xOp], nfacts, isrc, attrs);
          const nfm = xaAirOptFmapAddList(fm, d0, nfacts);
          return xaAirOptHFactsInsts(insts, al_wrap((i + 1n)), n, nfm, chkM, condM, carcdrM, cintM, shr1M, subst, npreFm, npreChk, nhasCe, xaAirOptLSrAcc(insts, i, nins, acc, chg, true), true, mvM);
        }
      } else {
        const kf = xaAirOptHKindToFact(kind);
        const nfacts = ((kf === null) ? facts0 : xaAirOptFactsAdd(facts0, kf));
        const fchg = al_bool((!(al_equal(nfacts, facts0))));
        const nins = (al_truthy(fchg) ? xaAirMkInst(dsts, op, args, nfacts, isrc, attrs) : ins0);
        const fm1 = xaAirOptFmapAddList(fm, d0, nfacts);
        const xvar = (al_eq(xaAirVOpTag(xOp), sym("var")) ? xaAirVOpArg1(xOp) : null);
        const fm2 = xaAirOptHFactsCheckSource(xvar, kf, carcdrM, fm1);
        const nchk = (stringp(xvar) ? xaAirOptFmapPutOnce(chkM, xaAirOptHChkKey(xvar, kind), [d0]) : chkM);
        return xaAirOptHFactsInsts(insts, al_wrap((i + 1n)), n, fm2, nchk, condM, carcdrM, cintM, shr1M, subst, npreFm, npreChk, nhasCe, xaAirOptLSrAcc(insts, i, nins, acc, chg, (al_truthy(subChg) ? subChg : fchg)), (al_truthy(chg) ? chg : (al_truthy(subChg) ? subChg : fchg)), mvM);
      }
    } else if (al_truthy(class_)) {
      const spec = xaAirOptHFactsTestSpec(class_, opstr, args, condM);
      const kind = tail(spec);
      const xOp = head(spec);
      const xf = xaAirOptHOpFacts(xOp, fm);
      const truth = xaAirOptHFactsTestTruth(class_, xf, kind);
      if (al_eq(truth, sym("unknown"))) {
        const ncond = xaAirOptHFactsTestSource(class_, condM, d0, xOp, kind);
        return xaAirOptHFactsInsts(insts, al_wrap((i + 1n)), n, fm, chkM, ncond, carcdrM, cintM, shr1M, subst, npreFm, npreChk, nhasCe, xaAirOptLSrAcc(insts, i, ins0, acc, chg, subChg), (al_truthy(chg) ? chg : subChg), mvM);
      } else {
        const nins = xaAirOptHB1FoldInst(dsts, isrc, attrs, truth);
        return xaAirOptHFactsInsts(insts, al_wrap((i + 1n)), n, fm, chkM, mapPut(condM, d0, [sym("k"), truth]), carcdrM, cintM, shr1M, subst, npreFm, npreChk, nhasCe, xaAirOptLSrAcc(insts, i, nins, acc, chg, true), true, mvM);
      }
    } else {
      const singleDst = (pairp(dsts) && al_bool((tail(dsts) === null)));
      const pf = xaAirOptHFactsResult(singleDst, opstr, args, cintM, shr1M);
      const nfacts = ((pf === null) ? facts0 : xaAirOptFactsAdd(facts0, pf));
      const er = xaAirOptHEnrichConsumer(opstr, args, attrs, fm);
      const nattrs = ((er === null) ? attrs : head(er));
      const postFact = tail(er);
      const fchg = (al_bool((!(al_equal(nfacts, facts0)))) || al_bool((!(al_equal(nattrs, attrs)))));
      const nins = (al_truthy(fchg) ? xaAirMkInst(dsts, op, args, nfacts, isrc, nattrs) : ins0);
      const nfm = xaAirOptHMvSeedFm(
        opstr,
        dsts,
        args,
        nattrs,
        mvM,
        xaAirOptHFactsDefMap(opstr, d0, args, nfacts, postFact, carcdrM, fm)
      );
      const isAexit = al_equal(opstr, "h.arena.exit");
      const nchk = (al_truthy(isAexit) ? xaAirOptFmapEmpty() : chkM);
      const npreChk2 = ((al_truthy(isAexit) && al_truthy(nhasCe)) ? xaAirOptFmapEmpty() : npreChk);
      const ncarcdr = xaAirOptHFactsCarcdrMap(isAexit, singleDst, opstr, d0, args, carcdrM);
      const ncint = xaAirOptHFactsCintMap(opstr, d0, args, cintM);
      const nshr1 = xaAirOptHFactsShr1Map(opstr, d0, args, cintM, shr1M);
      return xaAirOptHFactsInsts(insts, al_wrap((i + 1n)), n, nfm, nchk, xaAirOptHNoteCondSrc(condM, opstr, d0, args), ncarcdr, ncint, nshr1, subst, npreFm, npreChk2, nhasCe, xaAirOptLSrAcc(insts, i, nins, acc, chg, (al_truthy(subChg) ? subChg : fchg)), (al_truthy(chg) ? chg : (al_truthy(subChg) ? subChg : fchg)), mvM);
    }
  }
}

/** Checks whether an AIR-H opcode consumes two fixnum-fast-path operands (for k0/k1 fixnum attribute hints). */
export function xaAirOptHFix2OpP(opstr: unknown): unknown {
  if (((al_len(opstr) < 3n) || (!(al_at(opstr, 0n) === 104n)))) {
    return null;
  } else {
    const c2 = al_at(opstr, 2n);
    if ((c2 === 102n)) {
      return (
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
                            al_equal(opstr, "h.fx.eq") ||
                            (
                              al_equal(opstr, "h.fx.lt") ||
                              (al_equal(opstr, "h.fx.le") || (al_equal(opstr, "h.fx.gt") || al_equal(opstr, "h.fx.ge")))
                            )
                          )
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
    } else if ((c2 === 97n)) {
      return al_equal(opstr, "h.add");
    } else if ((c2 === 100n)) {
      return al_equal(opstr, "h.div");
    } else if ((c2 === 103n)) {
      return (al_equal(opstr, "h.gt") || al_equal(opstr, "h.ge"));
    } else if ((c2 === 108n)) {
      return (al_equal(opstr, "h.lt") || al_equal(opstr, "h.le"));
    } else if ((c2 === 109n)) {
      return (al_equal(opstr, "h.mul") || al_equal(opstr, "h.mod"));
    } else if ((c2 === 110n)) {
      return al_equal(opstr, "h.num.eq");
    } else if ((c2 === 115n)) {
      return al_equal(opstr, "h.sub");
    } else {
      return null;
    }
  }
}

/**
 * Attaches flow-sensitive operand-kind attributes (`k0`/`k1`/`k2`/`non-nil`) from `fm` onto H-level
 * consumer instructions so H-to-L lowering elides redundant tag checks; returns `(attrs . (var . kind))`,
 * or nil to keep the existing attributes. The optional fact holds only after normal completion.
 */
export function xaAirOptHEnrichConsumer(opstr: unknown, args: unknown, attrs: unknown, fm: unknown): unknown {
  if (((args === null) || (al_len(opstr) < 3n))) {
    return null;
  } else {
    const c0 = al_at(opstr, 0n);
    const c2 = al_at(opstr, 2n);
    if ((c0 === 99n)) {
      if ((al_equal(opstr, "call.rt") &&
        al_eq(xaAirVOpTag(nth(0n, args)), sym("imm-sym")) &&
        pairp(tail(args)))) {
        const rtn = al_str(xaAirVOpArg1(nth(0n, args)));
        if ((al_equal(rtn, "rt_b_len") || al_equal(rtn, "rt_b_at"))) {
          const f1 = xaAirOptHOpFacts(nth(1n, args), fm);
          const a1 = (al_truthy(xaAirOptHFactsSatisfyP(f1, "string")) ? xaAirOptAttrsSet(attrs, "k1", "string") : (al_truthy(xaAirOptHFactsSatisfyP(f1, "vec")) ? xaAirOptAttrsSet(attrs, "k1", "vec") : attrs));
          const a2 = (
            (al_equal(rtn, "rt_b_at") &&
              pairp(tail(tail(args))) &&
              al_truthy(xaAirOptHFactsSatisfyP(xaAirOptHOpFacts(nth(2n, args), fm), "fix")))
              ? xaAirOptAttrsSet(a1, "k2", "fix")
              : a1
          );
          return cons(a2, null);
        } else if ((al_equal(rtn, "rt_b_f64") || al_equal(rtn, "rt_b_f64_i64") || al_equal(rtn, "rt_b_f64_to_str"))) {
          if (al_truthy(xaAirOptHFactsSatisfyP(xaAirOptHOpFacts(nth(1n, args), fm), "fix"))) {
            return cons(xaAirOptAttrsSet(attrs, "k1", "fix"), null);
          } else {
            return null;
          }
        } else {
          return null;
        }
      } else {
        return null;
      }
    } else if ((!(c0 === 104n))) {
      return null;
    } else if ((c2 === 99n)) {
      if ((al_equal(opstr, "h.car") || al_equal(opstr, "h.cdr"))) {
        const a0 = head(args);
        const f0 = xaAirOptHOpFacts(a0, fm);
        const v = (al_eq(xaAirVOpTag(a0), sym("var")) ? xaAirVOpArg1(a0) : null);
        if ((al_truthy(xaAirOptHFactsSatisfyP(f0, "pair")) ||
          (al_truthy(xaAirOptHFactsSatisfyP(f0, "list")) && al_truthy(xaAirOptHFactsNonNilP(f0))))) {
          return cons(xaAirOptAttrsSet(attrs, "k0", "pair"), null);
        } else if (al_truthy(xaAirOptHFactsNonNilP(f0))) {
          return cons(xaAirOptAttrsSet(attrs, "non-nil", true), ((v === null) ? null : cons(v, "pair")));
        } else if (al_truthy(xaAirOptHFactsSatisfyP(f0, "list"))) {
          return cons(xaAirOptAttrsSet(attrs, "k0", "list"), null);
        } else {
          if ((v === null)) {
            return null;
          } else {
            return cons(attrs, cons(v, "list"));
          }
        }
      } else {
        return null;
      }
    } else if ((c2 === 118n)) {
      if (al_equal(opstr, "h.vec.len")) {
        if (al_truthy(xaAirOptHFactsSatisfyP(xaAirOptHOpFacts(nth(0n, args), fm), "vec"))) {
          return cons(xaAirOptAttrsSet(attrs, "k0", "vec"), null);
        } else {
          return null;
        }
      } else if ((al_equal(opstr, "h.vec.ref") && pairp(tail(args)))) {
        const a1 = (
          al_truthy(xaAirOptHFactsSatisfyP(xaAirOptHOpFacts(nth(0n, args), fm), "vec"))
            ? xaAirOptAttrsSet(attrs, "k0", "vec")
            : attrs
        );
        const a2 = (
          al_truthy(xaAirOptHFactsSatisfyP(xaAirOptHOpFacts(nth(1n, args), fm), "fix"))
            ? xaAirOptAttrsSet(a1, "k1", "fix")
            : a1
        );
        return cons(a2, null);
      } else {
        return null;
      }
    } else if ((c2 === 115n)) {
      if (al_equal(opstr, "h.str.len")) {
        if (al_truthy(xaAirOptHFactsSatisfyP(xaAirOptHOpFacts(nth(0n, args), fm), "string"))) {
          return cons(xaAirOptAttrsSet(attrs, "k0", "string"), null);
        } else {
          return null;
        }
      } else if ((al_equal(opstr, "h.str.byte") && pairp(tail(args)))) {
        const a1 = (
          al_truthy(xaAirOptHFactsSatisfyP(xaAirOptHOpFacts(nth(0n, args), fm), "string"))
            ? xaAirOptAttrsSet(attrs, "k0", "string")
            : attrs
        );
        const a2 = (
          al_truthy(xaAirOptHFactsSatisfyP(xaAirOptHOpFacts(nth(1n, args), fm), "fix"))
            ? xaAirOptAttrsSet(a1, "k1", "fix")
            : a1
        );
        return cons(a2, null);
      } else if ((al_equal(opstr, "h.sub") && pairp(tail(args)))) {
        const a1 = (
          al_truthy(xaAirOptHFactsSatisfyP(xaAirOptHOpFacts(nth(0n, args), fm), "fix"))
            ? xaAirOptAttrsSet(attrs, "k0", "fix")
            : attrs
        );
        const a2 = (
          al_truthy(xaAirOptHFactsSatisfyP(xaAirOptHOpFacts(nth(1n, args), fm), "fix"))
            ? xaAirOptAttrsSet(a1, "k1", "fix")
            : a1
        );
        return cons(a2, null);
      } else {
        return null;
      }
    } else if ((c2 === 109n)) {
      if ((al_equal(opstr, "h.map.get") && pairp(tail(args)))) {
        const a1 = (
          al_truthy(xaAirOptHFactsSatisfyP(xaAirOptHOpFacts(nth(0n, args), fm), "map"))
            ? xaAirOptAttrsSet(attrs, "k0", "map")
            : attrs
        );
        const a2 = (
          al_truthy(xaAirOptHFactsSatisfyP(xaAirOptHOpFacts(nth(1n, args), fm), "symbol"))
            ? xaAirOptAttrsSet(a1, "k1", "symbol")
            : a1
        );
        return cons(a2, null);
      } else if (((al_equal(opstr, "h.mul") || al_equal(opstr, "h.mod")) && pairp(tail(args)))) {
        const a1 = (
          al_truthy(xaAirOptHFactsSatisfyP(xaAirOptHOpFacts(nth(0n, args), fm), "fix"))
            ? xaAirOptAttrsSet(attrs, "k0", "fix")
            : attrs
        );
        const a2 = (
          al_truthy(xaAirOptHFactsSatisfyP(xaAirOptHOpFacts(nth(1n, args), fm), "fix"))
            ? xaAirOptAttrsSet(a1, "k1", "fix")
            : a1
        );
        return cons(a2, null);
      } else {
        return null;
      }
    } else if (((c2 === 102n) && al_equal(opstr, "h.f64.unbox"))) {
      if (al_truthy(xaAirOptHFactsSatisfyP(xaAirOptHOpFacts(nth(0n, args), fm), "f64"))) {
        return cons(xaAirOptAttrsSet(attrs, "k0", "f64"), null);
      } else {
        return null;
      }
    } else if ((pairp(tail(args)) && al_truthy(xaAirOptHFix2OpP(opstr)))) {
      const a1 = (
        al_truthy(xaAirOptHFactsSatisfyP(xaAirOptHOpFacts(nth(0n, args), fm), "fix"))
          ? xaAirOptAttrsSet(attrs, "k0", "fix")
          : attrs
      );
      const a2 = (
        al_truthy(xaAirOptHFactsSatisfyP(xaAirOptHOpFacts(nth(1n, args), fm), "fix"))
          ? xaAirOptAttrsSet(a1, "k1", "fix")
          : a1
      );
      return cons(a2, null);
    } else {
      return null;
    }
  }
}

/** Filters an internal fact list down to verifier-legal AIR facts (`"fix"` and `(kind K)`), dropping internal markers. */
export function xaAirOptHFilterIrFacts(flist: unknown, acc: unknown): unknown {
  if ((flist === null)) {
    return reverse(acc);
  } else {
    const f = head(flist);
    if ((al_equal(f, "fix") ||
      (pairp(f) &&
        al_equal(head(f), "kind") &&
        pairp(tail(f)) &&
        stringp(nth(1n, f)) &&
        (!(xaAirKindInfo(nth(1n, f)) === null))))) {
      return xaAirOptHFilterIrFacts(tail(flist), cons(f, acc));
    } else {
      return xaAirOptHFilterIrFacts(tail(flist), acc);
    }
  }
}

/** Merges converged IR-valid facts from `pm` onto a block's formal parameter specs; returns `(new-params . changed)`. */
export function xaAirOptHAttachParamFacts(bparams: unknown, pm: unknown, acc: unknown, chg: unknown): unknown {
  if ((bparams === null)) {
    return cons(reverse(acc), chg);
  } else {
    const p = head(bparams);
    const nm = xaAirVParamName(p);
    const ty = xaAirVParamType(p);
    const pf0 = xaAirVParamFacts(p);
    const add0 = (pm.get(nm) ?? null);
    const add = ((add0 === null) ? null : xaAirOptHFilterIrFacts(add0, null));
    const pf1 = ((add === null) ? pf0 : xaAirOptFactsMerge(pf0, add));
    const pchg = al_bool((!(al_equal(pf1, pf0))));
    return xaAirOptHAttachParamFacts(tail(bparams), pm, cons((al_truthy(pchg) ? [nm, ty, pf1] : p), acc), (al_truthy(chg) ? chg : pchg));
  }
}

/** Checks whether any reachable predecessor of block `b` has RPO rank >= `b`'s rank (indicating a back-edge). */
export function xaAirOptHHasBackedgeP(preds: unknown, brank: unknown, rpoNum: unknown): unknown {
  if ((preds === null)) {
    return null;
  } else {
    const pr = xaAirOptRnGet(rpoNum, head(preds));
    if (((!(pr === null)) && (pr >= brank))) {
      return true;
    } else {
      return xaAirOptHHasBackedgeP(tail(preds), brank, rpoNum);
    }
  }
}

/** Collects all non-entry, non-handler loop headers that carry block parameters eligible for fact fixpoint. */
export function xaAirOptHFindLhBparams(rpo: unknown, blocks: unknown, predsM: unknown, inEdgesM: unknown, rpoNum: unknown, acc: unknown): unknown {
  if ((rpo === null)) {
    return reverse(acc);
  } else {
    const b = head(rpo);
    const blk = al_vec_ref(blocks, b);
    if (((!(b === 0n)) &&
      pairp(xaAirBlkParams(blk)) &&
      (!(al_truthy(xaAirOptTagsHasP(xaAirBlkAttrs(blk), "handler")))) &&
      (!(al_truthy(xaAirOptHHasHandlerInEdgeP((inEdgesM.get(b) ?? null))))) &&
      al_truthy(xaAirOptHHasBackedgeP((predsM.get(b) ?? null), xaAirOptRnGet(rpoNum, b), rpoNum)))) {
      return xaAirOptHFindLhBparams(tail(rpo), blocks, predsM, inEdgesM, rpoNum, cons(b, acc));
    } else {
      return xaAirOptHFindLhBparams(tail(rpo), blocks, predsM, inEdgesM, rpoNum, acc);
    }
  }
}

/** Fast fact-only instruction scan (no IR mutation) used inside the loop-header parameter fact fixpoint. */
export function xaAirOptHLhScanInsts(insts: unknown, i: unknown, n: unknown, fm: unknown, condM: unknown, carcdrM: unknown, preFm: unknown, hasCe: unknown, mvM: unknown): unknown {
  if ((i >= n)) {
    return [fm, condM, preFm, hasCe, carcdrM];
  } else {
    const ins = al_vec_ref(insts, i);
    const op = xaAirInstOp(ins);
    const opstr = (stringp(op) ? op : al_str(op));
    const dsts = xaAirInstDsts(ins);
    const args = xaAirInstArgs(ins);
    const facts0 = xaAirInstFacts(ins);
    const d0 = (pairp(dsts) ? xaAirVDstName(head(dsts)) : null);
    const isCe = (al_bool((hasCe === null)) && al_equal(opstr, "h.catch.enter"));
    const npre = (al_truthy(isCe) ? fm : preFm);
    const nce = (al_truthy(hasCe) ? hasCe : isCe);
    if ((al_equal(opstr, "h.check") && pairp(dsts) && pairp(args) && pairp(tail(args)))) {
      const kf = xaAirOptHKindToFact(xaAirVOpArg1(nth(0n, args)));
      const nf = ((kf === null) ? facts0 : xaAirOptFactsAdd(facts0, kf));
      const fm1 = xaAirOptFmapAddList(fm, d0, nf);
      const xop = nth(1n, args);
      const fm2 = (
        (al_eq(xaAirVOpTag(xop), sym("var")) && (!(kf === null)))
          ? (() => {
            const xv = xaAirVOpArg1(xop);
            const fm2a = xaAirOptFmapAdd(fm1, xv, kf);
            if (al_truthy(xaAirOptHFactsNonNilP([kf]))) {
              return xaAirOptHAddCarcdrParents(xv, carcdrM, fm2a, 0n);
            } else {
              return fm2a;
            }
          })()
          : fm1
      );
      return xaAirOptHLhScanInsts(insts, al_wrap((i + 1n)), n, fm2, condM, carcdrM, npre, nce, mvM);
    } else if ((al_equal(opstr, "h.is") && pairp(dsts) && pairp(args) && pairp(tail(args)))) {
      const xop = nth(1n, args);
      const nc = (
        al_eq(xaAirVOpTag(xop), sym("var"))
          ? mapPut(condM, d0, [sym("is"), xaAirVOpArg1(nth(0n, args)), xaAirVOpArg1(xop)])
          : condM
      );
      return xaAirOptHLhScanInsts(insts, al_wrap((i + 1n)), n, fm, nc, carcdrM, npre, nce, mvM);
    } else if ((al_equal(opstr, "h.null?") && pairp(dsts) && pairp(args))) {
      const xop = nth(0n, args);
      const nc = (
        al_eq(xaAirVOpTag(xop), sym("var"))
          ? mapPut(condM, d0, [sym("null"), xaAirVOpArg1(xop)])
          : condM
      );
      return xaAirOptHLhScanInsts(insts, al_wrap((i + 1n)), n, fm, nc, carcdrM, npre, nce, mvM);
    } else {
      const singleDst = (pairp(dsts) && al_bool((tail(dsts) === null)));
      const pf = (al_truthy(singleDst) ? xaAirOptHDefProvenFact(opstr, args) : null);
      const nf = ((pf === null) ? facts0 : xaAirOptFactsAdd(facts0, pf));
      const fm1 = xaAirOptHMvSeedFm(
        opstr,
        dsts,
        args,
        xaAirInstAttrs(ins),
        mvM,
        (stringp(d0) ? xaAirOptFmapAddList(fm, d0, nf) : fm)
      );
      const fm2 = (
        (al_equal(opstr, "h.refine") &&
          stringp(d0) &&
          pairp(args) &&
          al_eq(xaAirVOpTag(head(args)), sym("var")))
          ? xaAirOptFmapAddList(fm1, d0, xaAirOptFmapGet(fm1, xaAirVOpArg1(head(args))))
          : fm1
      );
      const fm3 = (
        ((al_equal(opstr, "h.car") || al_equal(opstr, "h.cdr")) &&
          pairp(args) &&
          al_eq(xaAirVOpTag(nth(0n, args)), sym("var")) &&
          al_truthy(xaAirOptHFactsNonNilP(xaAirOptHOpFacts(nth(0n, args), fm2))))
          ? (() => {
            const xv = xaAirVOpArg1(nth(0n, args));
            return xaAirOptHAddCarcdrParents(xv, carcdrM, xaAirOptFmapAdd(fm2, xv, ["kind", "pair"]), 0n);
          })()
          : fm2
      );
      const ncarcdr = ((al_truthy(singleDst) &&
        stringp(d0) &&
        (al_equal(opstr, "h.car") || al_equal(opstr, "h.cdr")) &&
        pairp(args) &&
        al_eq(xaAirVOpTag(nth(0n, args)), sym("var"))) ? mapPut(carcdrM, d0, xaAirVOpArg1(nth(0n, args))) : ((al_truthy(singleDst) &&
        stringp(d0) &&
        al_equal(opstr, "h.refine") &&
        pairp(args) &&
        al_eq(xaAirVOpTag(head(args)), sym("var"))) ? (() => {
        const p = (carcdrM.get(xaAirVOpArg1(head(args))) ?? null);
        if ((p === null)) {
          return carcdrM;
        } else {
          return mapPut(carcdrM, d0, p);
        }
      })() : carcdrM));
      return xaAirOptHLhScanInsts(insts, al_wrap((i + 1n)), n, fm3, xaAirOptHNoteCondSrc(condM, opstr, d0, args), ncarcdr, npre, nce, mvM);
    }
  }
}

/** Single RPO pass of the loop-header fact-only fixpoint computing block exit fact maps. */
export function xaAirOptHLhScanRpo(rpo: unknown, blocks: unknown, predsM: unknown, inEdgesM: unknown, rpoNum: unknown, idom: unknown, lhPfacts: unknown, exitM: unknown, condM: unknown, carcdrM: unknown, mvM: unknown): unknown {
  if ((rpo === null)) {
    return exitM;
  } else {
    const b = head(rpo);
    const blk = al_vec_ref(blocks, b);
    const bname = xaAirBlkName(blk);
    const bparams = xaAirBlkParams(blk);
    const insts = xaAirBlkInsts(blk);
    const inEdges = (inEdgesM.get(b) ?? null);
    const isHandler = al_or(
      xaAirOptHHasHandlerInEdgeP(inEdges),
      () => xaAirOptTagsHasP(xaAirBlkAttrs(blk), "handler")
    );
    const rpreds = (((b === 0n) || al_truthy(isHandler)) ? null : xaAirOptHRpreds((predsM.get(b) ?? null), rpoNum));
    const allDone = ((rpreds === null) ? null : xaAirOptHAllDoneP(rpreds, exitM));
    const inFm = ((b === 0n) ? xaAirOptHSeedParams(bparams, xaAirOptFmapEmpty()) : (al_truthy(isHandler) ? (() => {
      const epf = xaAirOptHCollectInParamFacts(inEdges, bparams, exitM, new Map(), null);
      const pfm = xaAirOptHApplyEdgePfacts(bparams, epf, xaAirOptFmapEmpty());
      return xaAirOptHSeedParams(bparams, pfm);
    })() : ((pairp(rpreds) && (tail(rpreds) === null) && al_truthy(allDone)) ? (() => {
      const p = head(rpreds);
      const pfm = xaAirOptHExitField(exitM, p, 0n);
      const pfm1 = xaAirOptHBranchEdgeFact(al_vec_ref(blocks, p), bname, condM, carcdrM, pfm);
      const epf = (
        (bparams === null)
          ? new Map()
          : xaAirOptHCollectInParamFacts(inEdges, bparams, exitM, new Map(), null)
      );
      const pfm2 = ((bparams === null) ? pfm1 : xaAirOptHApplyEdgePfacts(bparams, epf, pfm1));
      if ((bparams === null)) {
        return pfm2;
      } else {
        return xaAirOptHSeedParams(bparams, pfm2);
      }
    })() : ((pairp(rpreds) && al_truthy(allDone)) ? (() => {
      const p0 = head(rpreds);
      const fm0 = xaAirOptHExitField(exitM, p0, 0n);
      const fm1 = xaAirOptHInterPredsFm(tail(rpreds), exitM, fm0);
      const epf = (
        (bparams === null)
          ? new Map()
          : xaAirOptHCollectInParamFacts(inEdges, bparams, exitM, new Map(), null)
      );
      const fm2 = ((bparams === null) ? fm1 : xaAirOptHApplyEdgePfacts(bparams, epf, fm1));
      if ((bparams === null)) {
        return fm2;
      } else {
        return xaAirOptHSeedParams(bparams, fm2);
      }
    })() : (() => {
      const dh = xaSbGet(b, idom);
      const dom = ((dh === null) ? 0n : tail(dh));
      const pfm = xaAirOptHExitField(exitM, dom, 3n);
      const fm1 = ((!(pfm === null)) ? pfm : xaAirOptHExitField(exitM, dom, 0n));
      const fm0 = ((fm1 === null) ? xaAirOptFmapEmpty() : fm1);
      const lpm = (lhPfacts.get(b) ?? null);
      const epf = ((!(lpm === null)) ? lpm : ((bparams === null) ? new Map() : xaAirOptHCollectInParamFacts(inEdges, bparams, exitM, new Map(), null)));
      const fm2 = ((bparams === null) ? fm0 : xaAirOptHApplyEdgePfacts(bparams, epf, fm0));
      if ((bparams === null)) {
        return fm2;
      } else {
        return xaAirOptHSeedParams(bparams, fm2);
      }
    })()))));
    const sr = xaAirOptHLhScanInsts(insts, 0n, al_len(insts), inFm, condM, carcdrM, null, null, mvM);
    const efm = nth(0n, sr);
    const ncond = nth(1n, sr);
    const ncarcdr = nth(4n, sr);
    const pre = (al_truthy(nth(3n, sr)) ? nth(2n, sr) : null);
    return xaAirOptHLhScanRpo(tail(rpo), blocks, predsM, inEdgesM, rpoNum, idom, lhPfacts, mapPut(exitM, b, [efm, null, null, pre]), ncond, ncarcdr, mvM);
  }
}

/** Filters a block-param fact map down to verifier-valid IR facts for each parameter. */
export function xaAirOptHFilterPmLoop(bparams: unknown, pm: unknown, acc: unknown): unknown {
  if ((bparams === null)) {
    return acc;
  } else {
    const nm = xaAirVParamName(head(bparams));
    const fl = (pm.get(nm) ?? null);
    const vfl = ((fl === null) ? null : xaAirOptHFilterIrFacts(fl, null));
    return xaAirOptHFilterPmLoop(tail(bparams), pm, ((vfl === null) ? acc : mapPut(acc, nm, vfl)));
  }
}

/** Updates candidate loop-header parameter fact maps from all incoming edges (forward + back-edges). */
export function xaAirOptHLhUpdateAll(lhs: unknown, blocks: unknown, inEdgesM: unknown, exitM: unknown, prevM: unknown, outM: unknown, chg: unknown): unknown {
  if ((lhs === null)) {
    return cons(outM, chg);
  } else {
    const b = head(lhs);
    const bparams = xaAirBlkParams(al_vec_ref(blocks, b));
    const epf0 = xaAirOptHCollectInParamFacts((inEdgesM.get(b) ?? null), bparams, exitM, new Map(), null);
    const epf = xaAirOptHFilterPmLoop(bparams, epf0, new Map());
    const prev = (prevM.get(b) ?? null);
    const same = (al_bool((!(prev === null))) && al_equal(epf, prev));
    return xaAirOptHLhUpdateAll(tail(lhs), blocks, inEdgesM, exitM, prevM, mapPut(outM, b, epf), (al_truthy(chg) ? chg : al_bool((!al_truthy(same)))));
  }
}

/** Bounded monotonically-shrinking fixpoint proving inductive loop-header block-parameter facts. */
export function xaAirOptHLhFixpoint(lhs: unknown, rpo: unknown, blocks: unknown, predsM: unknown, inEdgesM: unknown, rpoNum: unknown, idom: unknown, curM: unknown, rem: unknown, mvM: unknown): unknown {
  if ((rem <= 0n)) {
    return new Map();
  } else {
    const exitM = xaAirOptHLhScanRpo(rpo, blocks, predsM, inEdgesM, rpoNum, idom, curM, new Map(), new Map(), new Map(), mvM);
    const ur = xaAirOptHLhUpdateAll(lhs, blocks, inEdgesM, exitM, curM, new Map(), null);
    if ((tail(ur) === null)) {
      return head(ur);
    } else {
      return xaAirOptHLhFixpoint(lhs, rpo, blocks, predsM, inEdgesM, rpoNum, idom, head(ur), al_wrap((rem - 1n)), mvM);
    }
  }
}

/** Checks whether any incoming CFG edge to a block is an exception-handler edge. */
export function xaAirOptHHasHandlerInEdgeP(inEdges: unknown): unknown {
  if ((inEdges === null)) {
    return null;
  } else if (al_truthy(nth(2n, head(inEdges)))) {
    return true;
  } else {
    return xaAirOptHHasHandlerInEdgeP(tail(inEdges));
  }
}

/**
 * Tests whether the edge from processed predecessor `p` into block `bname` can be taken: `live-m` maps a block whose
 * `br` condition this fact pass folded to its only live successor's name, and a block entered only over dead edges to
 * 'none (all its out-edges are dead).
 */
export function xaAirOptHEdgeLiveP(p: unknown, liveM: unknown, bname: unknown): unknown {
  const lv = (liveM.get(p) ?? null);
  return (al_bool((lv === null)) || (stringp(lv) && al_equal(lv, bname)));
}

/** Keeps the predecessors in `ps` whose edge into block `bname` can still be taken (xa-air-opt-h-edge-live-p). */
export function xaAirOptHLivePreds(ps: unknown, liveM: unknown, bname: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    return xaAirOptHLivePreds(tail(ps), liveM, bname, (al_truthy(xaAirOptHEdgeLiveP(head(ps), liveM, bname)) ? cons(head(ps), acc) : acc));
  }
}

/** Keeps the incoming edges `(pred args handler-p)` of block `bname` that can still be taken. */
export function xaAirOptHLiveInEdges(eds: unknown, liveM: unknown, bname: unknown, acc: unknown): unknown {
  if ((eds === null)) {
    return reverse(acc);
  } else {
    return xaAirOptHLiveInEdges(tail(eds), liveM, bname, (al_truthy(xaAirOptHEdgeLiveP(head(head(eds)), liveM, bname)) ? cons(head(eds), acc) : acc));
  }
}

/**
 * Name of the only successor a two-way `br` can take once the fact pass folded its condition (('k truth) in
 * cond-m), or nil while both edges stay live.
 */
export function xaAirOptHDecidedSucc(term: unknown, condM: unknown): unknown {
  if (((!(term === null)) && al_equal(al_str(xaAirTermOp(term)), "br"))) {
    const targs = xaAirTermArgs(term);
    const cOp = nth(0n, targs);
    const tRef = nth(1n, targs);
    const fRef = nth(2n, targs);
    if ((al_eq(xaAirVOpTag(cOp), sym("var")) &&
      al_eq(xaAirVOpTag(tRef), sym("blk-ref")) &&
      al_eq(xaAirVOpTag(fRef), sym("blk-ref")) &&
      (!(al_equal(xaAirVOpArg1(tRef), xaAirVOpArg1(fRef)))))) {
      const ci = (condM.get(xaAirVOpArg1(cOp)) ?? null);
      if ((!(pairp(ci) && al_eq(head(ci), sym("k"))))) {
        return null;
      } else if (al_truthy(nth(1n, ci))) {
        return xaAirVOpArg1(tRef);
      } else {
        return xaAirVOpArg1(fRef);
      }
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Drives AIR-H forward fact propagation in RPO order, joining predecessors, isolating catch handlers,
 * and falling back to pre-catch immediate-dominator facts at loop headers. Value, parameter and fixnum facts join
 * only predecessors whose edge is live (`live-m`), so a cascade of joins left with one live edge folds in one walk;
 * reusable check results still intersect every CFG predecessor, as they must dominate until cfold drops dead edges.
 * A single snapshot per block contains exit facts, checks, integer metadata and the optional pre-catch state.
 */
// local
/** @unique blksM: !map */
function xaAirOptHFactsRpoLoop(rpo: unknown, blocks: readonly unknown[], predsM: unknown, inEdgesM: unknown, rpoNum: unknown, idom: unknown, lhPfacts: unknown, exitM: unknown, condM: unknown, carcdrM: unknown, subst: unknown, blksM: ReadonlyMap<unknown, unknown>, liveM: unknown, mvM: unknown): unknown {
  if ((rpo === null)) {
    return [subst, blksM];
  } else {
    const b = head(rpo);
    const blk = al_vec_ref(blocks, b);
    const bname = xaAirBlkName(blk);
    const bparams0 = xaAirBlkParams(blk);
    const insts = xaAirBlkInsts(blk);
    const term0 = xaAirBlkTerm(blk);
    const battrs = xaAirBlkAttrs(blk);
    const lpm = ((lhPfacts === null) ? null : (lhPfacts.get(b) ?? null));
    const ap = (
      ((lpm === null) || (bparams0 === null))
        ? cons(bparams0, null)
        : xaAirOptHAttachParamFacts(bparams0, lpm, null, null)
    );
    const bparams = head(ap);
    const pchg = tail(ap);
    const inEdges0 = (inEdgesM.get(b) ?? null);
    const isHandler = al_or(xaAirOptHHasHandlerInEdgeP(inEdges0), () => xaAirOptTagsHasP(battrs, "handler"));
    const rpreds = (((b === 0n) || al_truthy(isHandler)) ? null : xaAirOptHRpreds((predsM.get(b) ?? null), rpoNum));
    const allDone = ((rpreds === null) ? null : xaAirOptHAllDoneP(rpreds, exitM));
    const lpreds = (
      (al_truthy(allDone) && (al_len(liveM) > 0n))
        ? xaAirOptHLivePreds(rpreds, liveM, bname, null)
        : rpreds
    );
    const deadP = (al_truthy(allDone) ? al_bool((lpreds === null)) : null);
    const fpreds = ((al_truthy(deadP) || al_eq(lpreds, rpreds)) ? rpreds : ((xaListLen(lpreds) === xaListLen(rpreds)) ? rpreds : lpreds));
    const inEdges = (al_eq(fpreds, rpreds) ? inEdges0 : xaAirOptHLiveInEdges(inEdges0, liveM, bname, null));
    const inMeta = (((b === 0n) || al_truthy(isHandler)) ? cons(xaAirOptPmapEmpty(), xaAirOptPmapEmpty()) : ((pairp(fpreds) && (tail(fpreds) === null) && al_truthy(allDone)) ? (() => {
      const pm = xaAirOptHExitField(exitM, head(fpreds), 2n);
      if ((pm === null)) {
        return cons(xaAirOptPmapEmpty(), xaAirOptPmapEmpty());
      } else {
        return pm;
      }
    })() : ((pairp(fpreds) && al_truthy(allDone)) ? (() => {
      const pm0 = xaAirOptHExitField(exitM, head(fpreds), 2n);
      if ((pm0 === null)) {
        return cons(xaAirOptPmapEmpty(), xaAirOptPmapEmpty());
      } else {
        return xaAirOptHInterPredsMeta(tail(fpreds), exitM, pm0);
      }
    })() : cons(xaAirOptPmapEmpty(), xaAirOptPmapEmpty()))));
    const inRes = ((b === 0n) ? cons(xaAirOptHSeedParams(bparams, xaAirOptFmapEmpty()), xaAirOptFmapEmpty()) : (al_truthy(isHandler) ? (() => {
      const epf = xaAirOptHCollectInParamFacts(inEdges, bparams, exitM, new Map(), null);
      const pfm = xaAirOptHApplyEdgePfacts(bparams, epf, xaAirOptFmapEmpty());
      return cons(xaAirOptHSeedParams(bparams, pfm), xaAirOptFmapEmpty());
    })() : ((pairp(fpreds) && (tail(fpreds) === null) && al_truthy(allDone)) ? (() => {
      const p = head(fpreds);
      const pfm = xaAirOptHExitField(exitM, p, 0n);
      const pchk = (
        (tail(rpreds) === null)
          ? xaAirOptHExitField(exitM, p, 1n)
          : xaAirOptHInterPredsChk(tail(rpreds), exitM, xaAirOptHExitField(exitM, head(rpreds), 1n))
      );
      const pfm1 = xaAirOptHBranchEdgeFact(al_vec_ref(blocks, p), bname, condM, carcdrM, pfm);
      const epf = (
        (bparams === null)
          ? new Map()
          : xaAirOptHCollectInParamFacts(inEdges, bparams, exitM, new Map(), null)
      );
      const pfm2 = ((bparams === null) ? pfm1 : xaAirOptHApplyEdgePfacts(bparams, epf, pfm1));
      return cons(((bparams === null) ? pfm2 : xaAirOptHSeedParams(bparams, pfm2)), pchk);
    })() : ((pairp(fpreds) && al_truthy(allDone)) ? (() => {
      const p0 = head(fpreds);
      const fm0 = xaAirOptHExitField(exitM, p0, 0n);
      const fm1 = xaAirOptHInterPredsFm(tail(fpreds), exitM, fm0);
      const ck1 = xaAirOptHInterPredsChk(tail(rpreds), exitM, xaAirOptHExitField(exitM, head(rpreds), 1n));
      const epf = (
        (bparams === null)
          ? new Map()
          : xaAirOptHCollectInParamFacts(inEdges, bparams, exitM, new Map(), null)
      );
      const fm2 = ((bparams === null) ? fm1 : xaAirOptHApplyEdgePfacts(bparams, epf, fm1));
      return cons(((bparams === null) ? fm2 : xaAirOptHSeedParams(bparams, fm2)), ck1);
    })() : (() => {
      const dh = xaSbGet(b, idom);
      const dom = ((dh === null) ? 0n : tail(dh));
      const snapshot = (exitM.get(dom) ?? null);
      const fm1 = ((snapshot === null) ? null : al_or(al_vec_ref(snapshot, 3n), () => al_vec_ref(snapshot, 0n)));
      const ck1 = ((snapshot === null) ? null : al_or(al_vec_ref(snapshot, 4n), () => al_vec_ref(snapshot, 1n)));
      const fm0 = ((fm1 === null) ? xaAirOptFmapEmpty() : fm1);
      const ck0 = ((ck1 === null) ? xaAirOptFmapEmpty() : ck1);
      return cons(((bparams === null) ? fm0 : xaAirOptHSeedParams(bparams, fm0)), ck0);
    })()))));
    const ir = xaAirOptHFactsInsts(insts, 0n, al_len(insts), head(inRes), tail(inRes), condM, carcdrM, head(inMeta), tail(inMeta), subst, null, null, null, null, null, mvM);
    const ninsts = head(ir);
    const ir1 = tail(ir);
    const efm = head(ir1);
    const ir2 = tail(ir1);
    const echk = head(ir2);
    const ir3 = tail(ir2);
    const ncond = head(ir3);
    const ir4 = tail(ir3);
    const ecint = head(ir4);
    const ir5 = tail(ir4);
    const eshr1 = head(ir5);
    const ir6 = tail(ir5);
    const nsubst = head(ir6);
    const ir7 = tail(ir6);
    const ichg = head(ir7);
    const ir8 = tail(ir7);
    const ir9 = tail(ir8);
    const ir10 = tail(ir9);
    const hasCe = head(ir10);
    const ncarcdr = head(tail(ir10));
    const nterm = xaAirOptSubstTerm(term0, nsubst);
    const bchg = (al_truthy(pchg) ? pchg : (al_truthy(ichg) ? ichg : al_bool((!(al_eq(nterm, term0))))));
    const nlive = (
      al_truthy(deadP)
        ? mapPut(liveM, b, sym("none"))
        : (() => {
          const ls = xaAirOptHDecidedSucc(nterm, ncond);
          if ((ls === null)) {
            return liveM;
          } else {
            return mapPut(liveM, b, ls);
          }
        })()
    );
    return xaAirOptHFactsRpoLoop(tail(rpo), blocks, predsM, inEdgesM, rpoNum, idom, lhPfacts, mapPut(exitM, b, [
      efm,
      echk,
      cons(ecint, eshr1),
      (al_truthy(hasCe) ? head(ir8) : null),
      (al_truthy(hasCe) ? head(ir9) : null)
    ]), ncond, ncarcdr, nsubst, (
      al_truthy(bchg)
        ? mapPut(blksM, b, xaAirMkBlk(b, bname, bparams, ninsts, nterm, battrs))
        : blksM
    ), nlive, mvM);
  }
}

/** Overlays a sparse map of modified blocks onto the original block vector to build the updated vector. */
export function xaAirOptHMergeBlks(blocks: unknown, b: unknown, nb: unknown, blksM: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const nb1 = (blksM.get(b) ?? null);
    return xaAirOptHMergeBlks(blocks, al_wrap((b + 1n)), nb, blksM, cons(((nb1 === null) ? al_vec_ref(blocks, b) : nb1), acc));
  }
}

/** Builds succs, preds, and in-edges for AIR-H facts using in-place `!map`s, skipping instruction scans without handlers. */
/** @unique succsM: !map, predsM: !map, inEdgesM: !map */
export function xaAirOptHCfgLoop(blocks: unknown, b: unknown, nb: unknown, blkidx: unknown, hasHnd: unknown, succsM: ReadonlyMap<unknown, unknown>, predsM: ReadonlyMap<unknown, unknown>, inEdgesM: ReadonlyMap<unknown, unknown>): unknown {
  if ((b >= nb)) {
    return [succsM, predsM, inEdgesM];
  } else {
    const blk = al_vec_ref(blocks, b);
    const term = xaAirBlkTerm(blk);
    const tedges = ((term === null) ? null : xaAirVTermEdgesLoop(xaAirTermArgs(term), blkidx, null));
    const alledges = (
      al_truthy(hasHnd)
        ? (() => {
          const insts = xaAirBlkInsts(blk);
          const cres = xaAirVCatchEdgesInsts(insts, 0n, al_len(insts), blkidx, null, new Map());
          return xaAppendFast(tedges, head(cres));
        })()
        : tedges
    );
    const succs = xaAirVEdgesToSuccs(alledges, null);
    return xaAirOptHCfgLoop(blocks, al_wrap((b + 1n)), nb, blkidx, hasHnd, mapPut(succsM, b, succs), xaAirOptAddPredsU(b, succs, predsM), xaAirOptAddInEdgesU(b, alledges, inEdgesM));
  }
}

/** Checks in O(B) whether any reachable block has a backedge (predecessor with RPO rank >= block's rank). */
export function xaAirOptHAnyBackedgeP(rpo: unknown, predsM: unknown, rpoNum: unknown): unknown {
  if ((rpo === null)) {
    return null;
  } else {
    const b = head(rpo);
    if (al_truthy(xaAirOptHHasBackedgeP((predsM.get(b) ?? null), xaAirOptRnGet(rpoNum, b), rpoNum))) {
      return true;
    } else {
      return xaAirOptHAnyBackedgeP(tail(rpo), predsM, rpoNum);
    }
  }
}

/** Single-block AIR-H needs intra-block facts and substitutions but no predecessor or exit-state tables. */
// local
function xaAirOptHFactsOne(blocks: unknown, mvM: unknown): unknown {
  const blk = al_vec_ref(blocks, 0n);
  const params = xaAirBlkParams(blk);
  const insts = xaAirBlkInsts(blk);
  const term = xaAirBlkTerm(blk);
  const rr = cons([0n], mapPut(new Map(), 0n, 0n));
  const ir = xaAirOptHFactsInsts(insts, 0n, al_len(insts), xaAirOptHSeedParams(params, xaAirOptFmapEmpty()), xaAirOptFmapEmpty(), new Map(), new Map(), xaAirOptPmapEmpty(), xaAirOptPmapEmpty(), new Map(), null, null, null, null, null, mvM);
  const nt = xaAirOptSubstTerm(term, nth(6n, ir));
  if ((al_truthy(nth(7n, ir)) || (!(al_eq(term, nt))))) {
    return [[xaAirMkBlk(0n, xaAirBlkName(blk), params, head(ir), nt, xaAirBlkAttrs(blk))], true, rr];
  } else {
    return [blocks, null, rr];
  }
}

/** Executes AIR-H fact propagation and guard elimination with optional multi-value return-slot facts `mv-m`. */
export function xaAirOptHFactsWithRpoMv(blocks: unknown, blkidx: unknown, mvM: unknown): unknown {
  const nb = al_len(blocks);
  if ((nb <= 0n)) {
    return [blocks, null, null];
  } else if ((nb === 1n)) {
    return xaAirOptHFactsOne(blocks, mvM);
  } else {
    return xaAirOptHFactsMulti(blocks, blkidx, nb, mvM);
  }
}

/** Executes AIR-H fact propagation and guard elimination over a block vector and applies deferred substs. */
export function xaAirOptHFactsWithRpo(blocks: unknown, blkidx: unknown): unknown {
  return xaAirOptHFactsWithRpoMv(blocks, blkidx, null);
}

/** Propagate facts where multiple blocks can contribute incoming facts or exceptional edges. */
// local
function xaAirOptHFactsMulti(blocks: unknown, blkidx: unknown, nb: bigint, mvM: unknown): unknown {
  const hasHnd = xaAirOptHasHandlerP(blocks, 0n, nb);
  const hcfg = xaAirOptHCfgLoop(blocks, 0n, nb, blkidx, hasHnd, new Map(), new Map(), new Map());
  const rpo = xaAirOptRpoDense(blocks, blkidx, hasHnd, nth(0n, hcfg));
  const rpoNum = xaAirOptRpoRank(rpo, nb);
  const rpoPair = cons(rpo, rpoNum);
  const predsM = nth(1n, hcfg);
  const inEdgesM = nth(2n, hcfg);
  const hasLoop = xaAirOptHAnyBackedgeP(rpo, predsM, rpoNum);
  const idom = (
    al_truthy(hasLoop)
      ? (
        Array.isArray(rpoNum)
          ? xaAirOptIdomDense(rpo, predsM, nb, rpoNum)
          : xaAirVComputeIdomLoop(rpo, predsM, mapPut(new Map(), 0n, 0n), xaAirOptRnMap(rpo, rpoNum))
      )
      : new Map()
  );
  const lhs = (
    al_truthy(hasLoop)
      ? xaAirOptHFindLhBparams(rpo, blocks, predsM, inEdgesM, rpoNum, null)
      : null
  );
  const lhPfacts = (
    (lhs === null)
      ? null
      : xaAirOptHLhFixpoint(lhs, rpo, blocks, predsM, inEdgesM, rpoNum, idom, new Map(), 3n, mvM)
  );
  const allVis = al_bool((xaAirOptRnCount(rpoNum) === nb));
  const res = xaAirOptHFactsRpoLoop(rpo, blocks, predsM, inEdgesM, (al_truthy(allVis) ? null : rpoNum), idom, lhPfacts, new Map(), new Map(), new Map(), new Map(), new Map(), new Map(), mvM);
  const subst = nth(0n, res);
  const blksM = nth(1n, res);
  const changed = al_bool((al_len(blksM) > 0n));
  const hasSubst = al_bool((al_len(subst) > 0n));
  if ((al_truthy(changed) || al_truthy(hasSubst))) {
    const next = (al_truthy(changed) ? xaAirOptHMergeBlks(blocks, 0n, nb, blksM, null) : blocks);
    return [
      (
        ((!al_truthy(hasSubst)) || al_truthy(allVis))
          ? next
          : xaAirOptApplySubstBlks(next, 0n, nb, subst, null)
      ),
      true,
      rpoPair
    ];
  } else {
    return [blocks, null, rpoPair];
  }
}

/** Runs AIR-H fact propagation over raw block arrays and returns `(blocks . changed-p)`. */
export function xaAirOptHFactsCore(blocks: unknown, blkidx: unknown): unknown {
  const r = xaAirOptHFactsWithRpo(blocks, blkidx);
  return cons(nth(0n, r), nth(1n, r));
}

/** Standalone AIR-H fact-propagation and redundant-check elimination pass on a function. */
export function xaAirOptHFacts(fn: unknown): unknown {
  const r = xaAirOptHFactsCore(xaAirFnBlocks(fn), xaAirFnBlkidx(fn));
  if ((tail(r) === null)) {
    return fn;
  } else {
    return xaAirOptRebuildFn(fn, head(r));
  }
}

/**
 * H-level Constant Folding & Branch Simplification
 * Resolves an AIR-H operand to a tagged constant (nil, case-folded sym, or 61-bit fix) from immediates or cval-m.
 */
export function xaAirOptHResolveCval(opnd: unknown, cvalM: unknown): unknown {
  if ((!pairp(opnd))) {
    return null;
  } else {
    const tag = head(opnd);
    if (al_eq(tag, sym("imm-nil"))) {
      return cons(null, null);
    } else if (al_eq(tag, sym("imm-t"))) {
      return cons(sym("sym"), "t");
    } else if (al_eq(tag, sym("imm-sym"))) {
      return cons(sym("sym"), stringDowncase(al_str(nth(1n, opnd))));
    } else if (al_eq(tag, sym("imm-i"))) {
      const n = nth(1n, opnd);
      if (al_truthy(xaAirLFixnumFits(n))) {
        return cons(sym("fix"), n);
      } else {
        return null;
      }
    } else if (al_eq(tag, sym("var"))) {
      return (cvalM.get(nth(1n, opnd)) ?? null);
    } else if (al_eq(tag, sym("imm-data"))) {
      const literals = (cvalM.get(sym("literal-vecs")) ?? null);
      const v = ((literals === null) ? null : (literals.get(al_str(nth(1n, opnd))) ?? null));
      if ((v === null)) {
        return null;
      } else {
        return cons(sym("vec"), v);
      }
    } else {
      return null;
    }
  }
}

/** Evaluates h.eq statically for identical SSA vars or resolved constants (folding t with sym t, case-insensitive). */
export function xaAirOptHEvalEq(aOp: unknown, bOp: unknown, cvalM: unknown): unknown {
  if ((al_eq(xaAirVOpTag(aOp), sym("var")) &&
    al_eq(xaAirVOpTag(bOp), sym("var")) &&
    al_equal(xaAirVOpArg1(aOp), xaAirVOpArg1(bOp)))) {
    return cons(true, true);
  } else {
    const ca = xaAirOptHResolveCval(aOp, cvalM);
    const cb = xaAirOptHResolveCval(bOp, cvalM);
    if (((ca === null) || (cb === null))) {
      return null;
    } else {
      const ta = head(ca);
      const tb = head(cb);
      if ((!(al_eq(ta, tb)))) {
        return cons(true, null);
      } else if ((al_eq(ta, null) || al_eq(ta, true))) {
        return cons(true, true);
      } else if (al_eq(ta, sym("sym"))) {
        return cons(true, al_equal(tail(ca), tail(cb)));
      } else if (al_eq(ta, sym("fix"))) {
        return cons(true, al_bool((tail(ca) === tail(cb))));
      } else {
        return null;
      }
    }
  }
}

/** Constant-folds wrapping fixnum binary ops (h.fx.*), leaving division or modulo by zero unfolded. */
export function xaAirOptHEvalFxBin(opstr: unknown, a: unknown, b: unknown): unknown {
  if (al_equal(opstr, "h.fx.add")) {
    return cons(true, al_wrap((a + b)));
  } else if (al_equal(opstr, "h.fx.sub")) {
    return cons(true, al_wrap((a - b)));
  } else if (al_equal(opstr, "h.fx.mul")) {
    return cons(true, al_wrap((a * b)));
  } else if (al_equal(opstr, "h.fx.and")) {
    return cons(true, (a & b));
  } else if (al_equal(opstr, "h.fx.or")) {
    return cons(true, (a | b));
  } else if (al_equal(opstr, "h.fx.xor")) {
    return cons(true, (a ^ b));
  } else if (al_equal(opstr, "h.fx.shl")) {
    return cons(true, al_wrap((a << (b & 63n))));
  } else if (al_equal(opstr, "h.fx.shr")) {
    return cons(true, (a >> (b & 63n)));
  } else if ((al_equal(opstr, "h.fx.div") && (!(b === 0n)))) {
    return cons(true, al_wrap(al_div(a, b)));
  } else if ((al_equal(opstr, "h.fx.mod") && (!(b === 0n)))) {
    return cons(true, al_mod(a, b));
  } else {
    return null;
  }
}

/** Constant-folds fixnum and generic numeric comparisons on two known fixnums. */
export function xaAirOptHEvalFxCmp(opstr: unknown, a: unknown, b: unknown): unknown {
  if ((al_equal(opstr, "h.fx.eq") || al_equal(opstr, "h.num.eq"))) {
    return cons(true, al_bool((a === b)));
  } else if ((al_equal(opstr, "h.fx.lt") || al_equal(opstr, "h.lt"))) {
    return cons(true, al_bool((a < b)));
  } else if ((al_equal(opstr, "h.fx.le") || al_equal(opstr, "h.le"))) {
    return cons(true, al_bool((a <= b)));
  } else if ((al_equal(opstr, "h.fx.gt") || al_equal(opstr, "h.gt"))) {
    return cons(true, al_bool((a > b)));
  } else if ((al_equal(opstr, "h.fx.ge") || al_equal(opstr, "h.ge"))) {
    return cons(true, al_bool((a >= b)));
  } else {
    return null;
  }
}

/**
 * Constant-folds generic h.add/h.sub/h.mul on two fixnums only when the exact result fits in 61 bits
 * so BigInt-promoting arithmetic is never mis-folded.
 */
export function xaAirOptHEvalGenArith(opstr: unknown, a: unknown, b: unknown): unknown {
  const r = (al_equal(opstr, "h.add") ? (a + b) : (al_equal(opstr, "h.sub") ? (a - b) : (al_equal(opstr, "h.mul") ? (a * b) : null)));
  if ((numberp(r) && al_truthy(xaAirLFixnumFits(r)))) {
    return cons(true, r);
  } else {
    return null;
  }
}

/** Evaluates safe scalar projections of a boxed static vector, preserving errors on other operands. */
export function xaAirOptHCfoldVecRead(op: unknown, args: unknown, cvalM: unknown): unknown {
  const a = xaAirOptHResolveCval(head(args), cvalM);
  if ((!(al_eq(head(a), sym("vec"))))) {
    return null;
  } else {
    const v = tail(a);
    const n = al_len(v);
    if (al_equal(op, "h.vec.len")) {
      return cons(sym("fix"), n);
    } else {
      const idx = xaAirOptHResolveCval(nth(1n, args), cvalM);
      const i = tail(idx);
      if ((al_eq(head(idx), sym("fix")) && (i >= 0n) && (i < n))) {
        const e = al_vec_ref(v, i);
        if ((numberp(e) && (!f64p(e)) && al_truthy(xaAirLFixnumFits(e)))) {
          return cons(sym("fix"), e);
        } else {
          return null;
        }
      } else {
        return null;
      }
    }
  }
}

/** Intra-block AIR-H constant folding for immutable vector reads, predicates, and scalar arithmetic. */
export function xaAirOptHCfoldInsts(insts: unknown, i: unknown, n: unknown, cvalM: unknown, cb1M: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return [(al_truthy(chg) ? xaAirListToVec(reverse(acc)) : insts), cvalM, cb1M, chg];
  } else {
    const ins = al_vec_ref(insts, i);
    const dsts = xaAirInstDsts(ins);
    const op = xaAirInstOp(ins);
    const args = xaAirInstArgs(ins);
    const facts = xaAirInstFacts(ins);
    const src = xaAirInstSrc(ins);
    const attrs = xaAirInstAttrs(ins);
    const opstr = (stringp(op) ? op : al_str(op));
    const d0 = (pairp(dsts) ? xaAirVDstName(head(dsts)) : null);
    if ((al_equal(opstr, "h.const") && stringp(d0) && pairp(args))) {
      const cv = xaAirOptHResolveCval(nth(0n, args), cvalM);
      return xaAirOptHCfoldInsts(insts, al_wrap((i + 1n)), n, ((cv === null) ? cvalM : mapPut(cvalM, d0, cv)), cb1M, cons(ins, acc), chg);
    } else if ((al_equal(opstr, "h.refine") && stringp(d0) && pairp(args))) {
      const cv = xaAirOptHResolveCval(head(args), cvalM);
      if ((pairp(cv) &&
        al_eq(head(cv), sym("fix")) &&
        (attrs === null) &&
        al_truthy(xaAirOptHRefinePrefixOkP(insts, al_wrap((i + 1n)), n, mapPut(cvalM, d0, cv))))) {
        return xaAirOptHCfoldInsts(insts, al_wrap((i + 1n)), n, mapPut(cvalM, d0, cv), cb1M, cons(xaAirMkInst(dsts, "h.const", [[sym("imm-i"), tail(cv)]], ["fix"], src, null), acc), true);
      } else {
        return xaAirOptHCfoldInsts(insts, al_wrap((i + 1n)), n, ((!(cv === null)) ? mapPut(cvalM, d0, cv) : cvalM), cb1M, cons(ins, acc), chg);
      }
    } else if ((stringp(d0) && pairp(args) && (al_equal(opstr, "h.vec.len") || al_equal(opstr, "h.vec.ref")))) {
      const cv = xaAirOptHCfoldVecRead(opstr, args, cvalM);
      if ((cv === null)) {
        return xaAirOptHCfoldInsts(insts, al_wrap((i + 1n)), n, cvalM, cb1M, cons(ins, acc), chg);
      } else {
        const ni = xaAirMkInst(dsts, "h.const", [[sym("imm-i"), tail(cv)]], ["fix"], src, null);
        return xaAirOptHCfoldInsts(insts, al_wrap((i + 1n)), n, mapPut(cvalM, d0, cv), cb1M, cons(ni, acc), true);
      }
    } else if ((al_equal(opstr, "h.is") &&
      stringp(d0) &&
      pairp(args) &&
      al_eq(xaAirVOpTag(head(args)), sym("imm-kind")) &&
      al_equal(xaAirVOpArg1(head(args)), "vec") &&
      al_eq(head(xaAirOptHResolveCval(nth(1n, args), cvalM)), sym("vec")))) {
      const ni = xaAirOptHB1FoldInst(dsts, src, attrs, true);
      return xaAirOptHCfoldInsts(insts, al_wrap((i + 1n)), n, cvalM, mapPut(cb1M, d0, sym("true")), cons(ni, acc), true);
    } else if ((al_equal(opstr, "h.null?") && stringp(d0) && pairp(args))) {
      const ca = xaAirOptHResolveCval(nth(0n, args), cvalM);
      if ((ca === null)) {
        return xaAirOptHCfoldInsts(insts, al_wrap((i + 1n)), n, cvalM, cb1M, cons(ins, acc), chg);
      } else {
        const truth = al_eq(head(ca), null);
        const nins = xaAirOptHB1FoldInst(dsts, src, attrs, truth);
        return xaAirOptHCfoldInsts(insts, al_wrap((i + 1n)), n, cvalM, mapPut(cb1M, d0, (al_truthy(truth) ? sym("true") : sym("false"))), cons(nins, acc), true);
      }
    } else if (((al_equal(opstr, "h.eq") || al_equal(opstr, "h.ne")) &&
      stringp(d0) &&
      pairp(args) &&
      pairp(tail(args)))) {
      const er = xaAirOptHEvalEq(nth(0n, args), nth(1n, args), cvalM);
      if ((er === null)) {
        return xaAirOptHCfoldInsts(insts, al_wrap((i + 1n)), n, cvalM, cb1M, cons(ins, acc), chg);
      } else {
        const truth = (al_equal(opstr, "h.eq") ? tail(er) : al_bool((!al_truthy(tail(er)))));
        const nins = xaAirOptHB1FoldInst(dsts, src, attrs, truth);
        return xaAirOptHCfoldInsts(insts, al_wrap((i + 1n)), n, cvalM, mapPut(cb1M, d0, (al_truthy(truth) ? sym("true") : sym("false"))), cons(nins, acc), true);
      }
    } else if ((stringp(d0) && pairp(args) && pairp(tail(args)))) {
      const ca = xaAirOptHResolveCval(nth(0n, args), cvalM);
      if (((!(ca === null)) && al_eq(head(ca), sym("fix")))) {
        const cb = xaAirOptHResolveCval(nth(1n, args), cvalM);
        if (((!(cb === null)) && al_eq(head(cb), sym("fix")))) {
          const av = tail(ca);
          const bv = tail(cb);
          const fxr = xaAirOptHEvalFxBin(opstr, av, bv);
          const gar = ((fxr === null) ? xaAirOptHEvalGenArith(opstr, av, bv) : fxr);
          if ((!(gar === null))) {
            const rv = xaAirOptFxWrap(tail(gar));
            const nf = xaAirOptFactsAdd(xaAirOptFactsDelUnique(facts), "fix");
            const nins = xaAirMkInst(dsts, "h.const", [[sym("imm-i"), rv]], nf, src, attrs);
            return xaAirOptHCfoldInsts(insts, al_wrap((i + 1n)), n, mapPut(cvalM, d0, cons(sym("fix"), rv)), cb1M, cons(nins, acc), true);
          } else {
            const cmpr = xaAirOptHEvalFxCmp(opstr, av, bv);
            if ((cmpr === null)) {
              return xaAirOptHCfoldInsts(insts, al_wrap((i + 1n)), n, cvalM, cb1M, cons(ins, acc), chg);
            } else {
              const truth = tail(cmpr);
              const nins = xaAirOptHB1FoldInst(dsts, src, attrs, truth);
              return xaAirOptHCfoldInsts(insts, al_wrap((i + 1n)), n, cvalM, mapPut(cb1M, d0, (al_truthy(truth) ? sym("true") : sym("false"))), cons(nins, acc), true);
            }
          }
        } else {
          return xaAirOptHCfoldInsts(insts, al_wrap((i + 1n)), n, cvalM, cb1M, cons(ins, acc), chg);
        }
      } else {
        return xaAirOptHCfoldInsts(insts, al_wrap((i + 1n)), n, cvalM, cb1M, cons(ins, acc), chg);
      }
    } else {
      return xaAirOptHCfoldInsts(insts, al_wrap((i + 1n)), n, cvalM, cb1M, cons(ins, acc), chg);
    }
  }
}

/** Strips "unique" and "young" ownership facts when folding a defining instruction into a constant. */
export function xaAirOptFactsDelUnique(facts: unknown): unknown {
  return xaAirOptAttrsDelLoop(xaAirOptAttrsDelLoop(facts, "unique", null), "young", null);
}

/** Rewrites a conditional br terminator into an unconditional jump when its b1 condition is statically known. */
export function xaAirOptCfoldTerm(term: unknown, cb1M: unknown): unknown {
  if (((!(term === null)) && al_equal(al_str(xaAirTermOp(term)), "br"))) {
    const args = xaAirTermArgs(term);
    const cOp = nth(0n, args);
    if (al_eq(xaAirVOpTag(cOp), sym("var"))) {
      const cv = (cb1M.get(xaAirVOpArg1(cOp)) ?? null);
      if ((cv === null)) {
        return term;
      } else {
        const tgt = (al_eq(cv, sym("true")) ? nth(1n, args) : nth(2n, args));
        return xaAirMkTerm("jump", [tgt], xaAirTermSrc(term), xaAirTermAttrs(term));
      }
    } else {
      return term;
    }
  } else {
    return term;
  }
}

/** Runs AIR-H constant folding and branch simplification across blocks in RPO order. */
export function xaAirOptHCfoldRpoLoop(rpo: unknown, blocks: unknown, cvalM: unknown, cb1M: unknown, blksM: unknown): unknown {
  if ((rpo === null)) {
    return blksM;
  } else {
    const b = head(rpo);
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const ir = xaAirOptHCfoldInsts(insts, 0n, al_len(insts), cvalM, cb1M, null, null);
    const ncval = nth(1n, ir);
    const ncb1 = nth(2n, ir);
    const ichg = nth(3n, ir);
    const term0 = xaAirBlkTerm(blk);
    const nterm = xaAirOptCfoldTerm(term0, ncb1);
    const bchg = (al_truthy(ichg) ? ichg : al_bool((!(al_eq(nterm, term0)))));
    const nblksM = (
      al_truthy(bchg)
        ? mapPut(blksM, b, xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), nth(0n, ir), nterm, xaAirBlkAttrs(blk)))
        : blksM
    );
    return xaAirOptHCfoldRpoLoop(tail(rpo), blocks, ncval, ncb1, nblksM);
  }
}

/** Executes AIR-H constant folding and branch simplification on a block vector and merges modified blocks. */
export function xaAirOptHCfoldWithRpo(blocks: unknown, blkidx: unknown, rpoOpt: unknown, literals: unknown): unknown {
  const nb = al_len(blocks);
  if ((nb <= 0n)) {
    return cons(blocks, null);
  } else {
    const rpo = ((nb === 1n) ? [0n] : ((!(rpoOpt === null)) ? rpoOpt : head(xaAirOptBlksRpo(blocks, blkidx))));
    const cvals = ((literals === null) ? new Map() : mapPut(new Map(), sym("literal-vecs"), literals));
    const blksM = xaAirOptHCfoldRpoLoop(rpo, blocks, cvals, new Map(), new Map());
    if ((al_len(blksM) === 0n)) {
      return cons(blocks, null);
    } else {
      return cons(xaAirOptHMergeBlks(blocks, 0n, nb, blksM, null), true);
    }
  }
}

/** Runs AIR-H constant folding and branch simplification without a cached RPO, returning `(blocks . changed-p)`. */
export function xaAirOptHCfoldCore(blocks: unknown, blkidx: unknown): unknown {
  return xaAirOptHCfoldWithRpo(blocks, blkidx, null, null);
}

/** Standalone AIR-H constant-folding and branch-simplification pass on a function. */
export function xaAirOptHCfold(fn: unknown): unknown {
  const r = xaAirOptHCfoldCore(xaAirFnBlocks(fn), xaAirFnBlkidx(fn));
  if ((tail(r) === null)) {
    return fn;
  } else {
    return xaAirOptRebuildFn(fn, head(r));
  }
}

/**
 * H-level DCE & unreachable block pruning
 * Prunes CFG-unreachable blocks and runs reverse-RPO effect-safe DCE on an AIR-H function.
 */
export function xaAirOptHDce(fn: unknown): unknown {
  return xaAirOptDceFn(xaAirOptPruneUnreachable(fn));
}

/**
 * Bounded Leaf Inliner at AIR-H
 * True when `fn` carries a wproof-pinned or finalized attribute that inlining must never inline or mutate.
 */
// local
function xaAirOptHInlinePinnedP(fn: unknown): unknown {
  const attrs = xaAirFnAttrs(fn);
  return al_or(
    xaAirVHasAttrP(attrs, "wproof"),
    () => al_or(
      xaAirVHasAttrP(attrs, "wproof-body"),
      () => al_or(xaAirVHasAttrP(attrs, "wproof-calls"), () => xaAirVHasAttrP(attrs, "h-final"))
    )
  );
}

/** Rejects AIR-H candidates with instrumentation, special entry/wproof ABI, or dynamic return arity. */
export function xaAirOptHInlineFnForbiddenAttrP(fn: unknown): unknown {
  const attrs = xaAirFnAttrs(fn);
  return al_or(
    xaAirVHasAttrP(attrs, "noinline"),
    () => al_or(
      xaAirVHasAttrP(attrs, "entry"),
      () => al_or(
        xaAirVHasAttrP(attrs, "noguard"),
        () => al_or(
          xaAirVHasAttrP(attrs, "prof-fid"),
          () => al_or(
            xaAirVHasAttrP(attrs, "trace"),
            () => al_or(
              xaAirVHasAttrP(attrs, "noreturn"),
              () => al_or(xaAirVHasAttrP(attrs, "var-results"), () => xaAirOptHInlinePinnedP(fn))
            )
          )
        )
      )
    )
  );
}

/** Checks whether any destination SSA value carries the "unique" FBIP ownership fact (blocking inlining). */
export function xaAirOptHInlineDstsUniqueP(dsts: unknown, valtbl: unknown): unknown {
  if ((dsts === null)) {
    return null;
  } else if (al_truthy(xaAirVHasFactP(xaAirVValFacts(xaAirVDstName(head(dsts)), valtbl), "unique"))) {
    return true;
  } else {
    return xaAirOptHInlineDstsUniqueP(tail(dsts), valtbl);
  }
}

/** Verifies that none of a candidate callee's parameters carry "unique" ownership facts. */
export function xaAirOptHInlineParamsOkP(params: unknown, valtbl: unknown): unknown {
  if ((params === null)) {
    return true;
  } else {
    const p = head(params);
    const nm = xaAirVParamName(p);
    if ((al_truthy(xaAirVHasFactP(xaAirVParamFacts(p), "unique")) ||
      al_truthy(xaAirVHasFactP(xaAirVValFacts(nm, valtbl), "unique")))) {
      return null;
    } else {
      return xaAirOptHInlineParamsOkP(tail(params), valtbl);
    }
  }
}

/** Ensures every imm-data operand in a candidate callee references immutable data (vector literals; boxed f64 if `rt-ok`). */
export function xaAirOptHInlineDataOkP(args: unknown, dataKinds: unknown): unknown {
  if ((args === null)) {
    return true;
  } else {
    const a = head(args);
    if (al_eq(xaAirVOpTag(a), sym("imm-data"))) {
      const dk = (dataKinds.get(al_str(xaAirVOpArg1(a))) ?? null);
      if ((al_equal(dk, "string") ||
        al_equal(dk, "symbol") ||
        al_equal(dk, "bigint") ||
        al_equal(dk, "vec") ||
        (al_equal(dk, "f64") && al_truthy((dataKinds.get(sym("rt-ok")) ?? null))))) {
        return xaAirOptHInlineDataOkP(tail(args), dataKinds);
      } else {
        return null;
      }
    } else {
      return xaAirOptHInlineDataOkP(tail(args), dataKinds);
    }
  }
}

/**
 * Whitelist of non-reentrant, non-allocating leaf runtime routines that only read or write foreign/ffi
 * memory and never capture continuations, inspect caller frames, mutate the sandbox TLS slot or invoke
 * closures. Added so small `!ffi` helpers (streaming parsers, scanners) that call just one of these
 * leaves can be inlined at AIR-H, letting GVN eliminate repeated `rdi` / `sandbox` checks across calls.
 */
export function xaAirOptHInlineLeafRtP(rtName: unknown): unknown {
  if ((!stringp(rtName))) {
    return null;
  } else {
    return (
      al_equal(rtName, "rt_ffi_find_json_special") ||
      (
        al_equal(rtName, "rt_ffi_skip_json_ws") ||
        (
          al_equal(rtName, "rt_ffi_span_eq") ||
          (
            al_equal(rtName, "rt_ffi_memeq") ||
            (
              al_equal(rtName, "rt_ffi_copy_at") ||
              (
                al_equal(rtName, "rt_ffi_memcpy") ||
                (
                  al_equal(rtName, "rt_ffi_memset") ||
                  (
                    al_equal(rtName, "rt_ffi_read_u8") ||
                    (
                      al_equal(rtName, "rt_ffi_write_u8") ||
                      (
                        al_equal(rtName, "rt_ffi_read_i64_fx") ||
                        (
                          al_equal(rtName, "rt_ffi_read_i32") ||
                          (
                            al_equal(rtName, "rt_ffi_read_u32") ||
                            (
                              al_equal(rtName, "rt_ffi_write_i32") ||
                              (
                                al_equal(rtName, "rt_ffi_read_u32_be") ||
                                (
                                  al_equal(rtName, "rt_ffi_write_u32_be") ||
                                  (
                                    al_equal(rtName, "rt_ffi_read_u64_be") ||
                                    (
                                      al_equal(rtName, "rt_ffi_write_u64_be") ||
                                      (
                                        al_equal(rtName, "rt_ffi_write_i64") ||
                                        (
                                          al_equal(rtName, "rt_ffi_read_f64") ||
                                          (
                                            al_equal(rtName, "rt_ffi_write_f64") ||
                                            (
                                              al_equal(rtName, "rt_ffi_read_f32") ||
                                              (
                                                al_equal(rtName, "rt_ffi_write_f32") ||
                                                (
                                                  al_equal(rtName, "rt_ffi_f64_dot_ptr") ||
                                                  (
                                                    al_equal(rtName, "rt_ffi_scan_copy_json_str") ||
                                                    (
                                                      al_equal(rtName, "rt_ffi_parse_i64_to") ||
                                                      (
                                                        al_equal(rtName, "rt_ffi_read_leb128_to") ||
                                                        (
                                                          al_equal(rtName, "rt_ffi_read_zigzag_to") ||
                                                          (
                                                            al_equal(rtName, "rt_ffi_read_zigzag_array") ||
                                                            (
                                                              al_equal(rtName, "rt_ffi_parse_f64_to") ||
                                                              (
                                                                al_equal(rtName, "rt_ffi_write_leb128") ||
                                                                (
                                                                  al_equal(rtName, "rt_ffi_write_zigzag") ||
                                                                  (
                                                                    al_equal(rtName, "rt_ffi_write_zigzag_from") ||
                                                                    (
                                                                      al_equal(rtName, "rt_ffi_write_zigzag_array") ||
                                                                      (al_equal(rtName, "rt_ffi_write_bytes") || al_equal(rtName, "rt_ffi_write_i64_dec"))
                                                                    )
                                                                  )
                                                                )
                                                              )
                                                            )
                                                          )
                                                        )
                                                      )
                                                    )
                                                  )
                                                )
                                              )
                                            )
                                          )
                                        )
                                      )
                                    )
                                  )
                                )
                              )
                            )
                          )
                        )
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
}

/**
 * True when a direct `call`/`call.u` inside a candidate acyclic callee is safe to clone during AIR-H inlining.
 * Accepts only a static `imm-sym` target distinct from the enclosing callee name (blocking direct self-recursion
 * expansion; caller-name indirect recursion is already bounded by the 360/200-inst caller growth budget and the
 * 2-pass cap in `xa-air-opt-h-inline-local-fns`). Rejects `ret-guard`/`handler`/`noinline`/`unique`/`caps`/
 * `safepoint` attrs (accepting only absent or `(cap ffi)` matching `xa-air-opt-h-inline-call-rt-ok-p`), `unique`
 * facts, `unique` dsts, and enforces immutable-data args. Enables fast-path / cold-slow-path helper inlining.
 * Under the `keep-frames` data-kinds flag (`xa-air-opt-h-inline-mod`) it accepts none: the callee's frame is live
 * across such a non-tail call, so cloning it would drop that frame from runtime backtraces.
 */
export function xaAirOptHInlineDirCallOkP(opstr: unknown, calleeName: unknown, valtbl: unknown, dataKinds: unknown, args: unknown, attrs: unknown, facts: unknown, dsts: unknown): unknown {
  return (
    ((dataKinds.get(sym("keep-frames")) ?? null) === null)
      ? (
        (al_equal(opstr, "call") || al_equal(opstr, "call.u"))
          ? (
            pairp(args)
              ? (
                al_eq(xaAirVOpTag(head(args)), sym("imm-sym"))
                  ? (
                    (!(al_equal(al_str(xaAirVOpArg1(head(args))), calleeName)))
                      ? (
                        (!(al_truthy(xaAirVHasAttrP(attrs, "ret-guard"))))
                          ? (
                            (!(al_truthy(xaAirVHasAttrP(attrs, "handler"))))
                              ? (
                                (!(al_truthy(xaAirVHasAttrP(attrs, "noinline"))))
                                  ? (
                                    al_truthy((() => {
                                      const ca = xaAirVGetAttr(attrs, "cap");
                                      return (al_bool((ca === null)) || al_equal(al_str(tail(ca)), "ffi"));
                                    })())
                                      ? (
                                        (!(al_truthy(xaAirVHasAttrP(attrs, "caps"))))
                                          ? (
                                            (!(al_truthy(xaAirVHasAttrP(attrs, "safepoint"))))
                                              ? (
                                                (!(al_truthy(xaAirVHasAttrP(attrs, "unique"))))
                                                  ? (
                                                    (!(al_truthy(xaAirVHasFactP(facts, "unique"))))
                                                      ? (
                                                        (!(al_truthy(xaAirOptHInlineDstsUniqueP(dsts, valtbl))))
                                                          ? xaAirOptHInlineDataOkP(args, dataKinds)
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
      )
      : null
  );
}

/** Zero-alloc pure non-reentrant string/bytes/len runtime leaves safe to clone inside `-O2` multi-value (`mv-rt`) callees. */
// local
function xaAirOptHInlineO2RtP(rtName: unknown, dataKinds: unknown): unknown {
  return (
    al_bool((!((dataKinds.get(sym("rt-ok")) ?? null) === null))) &&
    (
      al_bool((!((dataKinds.get(sym("mv-rt")) ?? null) === null))) &&
      (
        al_equal(rtName, "rt_b_len") ||
        (
          al_equal(rtName, "rt_b_string_length") ||
          (
            al_equal(rtName, "rt_b_vec_len") ||
            (
              al_equal(rtName, "rt_b_i64_vec_len") ||
              (
                al_equal(rtName, "rt_b_i32_vec_len") ||
                (
                  al_equal(rtName, "rt_b_u8_vec_len") ||
                  (
                    al_equal(rtName, "rt_b_f64_vec_len") ||
                    (
                      al_equal(rtName, "rt_b_f32_vec_len") ||
                      (
                        al_equal(rtName, "rt_b_bytes_find_byte") ||
                        (
                          al_equal(rtName, "rt_b_bytes_find_byte_in") ||
                          (
                            al_equal(rtName, "rt_b_bytes_skip_ws") ||
                            (
                              al_equal(rtName, "rt_b_bytes_find_json_special") ||
                              (
                                al_equal(rtName, "rt_b_bytes_byte") ||
                                (
                                  al_equal(rtName, "rt_b_bytes_scan_atom") ||
                                  (
                                    al_equal(rtName, "rt_b_char_code_at") ||
                                    (al_equal(rtName, "rt_b_string_eq_at") || al_equal(rtName, "rt_b_string_find"))
                                  )
                                )
                              )
                            )
                          )
                        )
                      )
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
 * True when a `call.rt` is to a whitelisted leaf runtime safe to clone in an inline (no `unique`/`ret-guard`/
 * `handler`/`caps`/`noinline` attrs, only absent or `(cap ffi)`, no `unique` facts or dsts, immutable data args).
 */
export function xaAirOptHInlineCallRtOkP(ins: unknown, valtbl: unknown, dataKinds: unknown, args: unknown, attrs: unknown, facts: unknown, dsts: unknown): unknown {
  return (
    pairp(args)
      ? (
        al_eq(xaAirVOpTag(head(args)), sym("imm-sym"))
          ? (
            al_truthy((() => {
              const rtn = al_str(xaAirVOpArg1(head(args)));
              return al_or(xaAirOptSroaInlRtP(rtn, dataKinds), () => xaAirOptHInlineO2RtP(rtn, dataKinds));
            })())
              ? (
                (!(al_truthy(xaAirVHasAttrP(attrs, "ret-guard"))))
                  ? (
                    (!(al_truthy(xaAirVHasAttrP(attrs, "handler"))))
                      ? (
                        (!(al_truthy(xaAirVHasAttrP(attrs, "noinline"))))
                          ? (
                            al_truthy((() => {
                              const ca = xaAirVGetAttr(attrs, "cap");
                              return (al_bool((ca === null)) || al_equal(al_str(tail(ca)), "ffi"));
                            })())
                              ? (
                                (!(al_truthy(xaAirVHasAttrP(attrs, "caps"))))
                                  ? (
                                    (!(al_truthy(xaAirVHasAttrP(attrs, "safepoint"))))
                                      ? (
                                        (!(al_truthy(xaAirVHasFactP(facts, "unique"))))
                                          ? (
                                            (!(al_truthy(xaAirOptHInlineDstsUniqueP(dsts, valtbl))))
                                              ? xaAirOptHInlineDataOkP(args, dataKinds)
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
 * Checks whether an instruction is safe to clone during AIR-H inlining. In addition to `h.refine` (allowed
 * only in multi-block DAG callees), `call.rt` to a whitelisted leaf runtime and the canonical
 * `l.tc.load sandbox` / `l.i64.to.ptr` ops emitted inline by `xa-air-l-emit-ffi-scalar` are allowed so
 * small `!ffi` helpers whose body is just `(ffi-* ...)` + `(call.rt rt_ffi_*)` can be inlined under the
 * existing cap-subset, data-immutability, unique-ownership and attribute safety checks.
 */
export function xaAirOptHInlineInstOkP(ins: unknown, valtbl: unknown, dataKinds: unknown, allowRefineP: unknown, calleeName: unknown): unknown {
  const op = xaAirInstOp(ins);
  const opstr = al_str(op);
  const info = xaAirOpInfo(op);
  if ((info === null)) {
    return null;
  } else {
    const flags = xaAirVOpFlags(info);
    const attrs = xaAirInstAttrs(ins);
    const facts = xaAirInstFacts(ins);
    const args = xaAirInstArgs(ins);
    const dsts = xaAirInstDsts(ins);
    if (al_equal(opstr, "call.rt")) {
      return xaAirOptHInlineCallRtOkP(ins, valtbl, dataKinds, args, attrs, facts, dsts);
    } else if ((al_equal(opstr, "call") || al_equal(opstr, "call.u"))) {
      return xaAirOptHInlineDirCallOkP(opstr, calleeName, valtbl, dataKinds, args, attrs, facts, dsts);
    } else if (al_truthy(xaAirVAnyCallOpP(opstr))) {
      return null;
    } else if (al_equal(opstr, "h.refine")) {
      const a0 = (pairp(args) ? head(args) : null);
      const ty0 = (((!(a0 === null)) && al_eq(xaAirVOpTag(a0), sym("var"))) ? xaAirVOpType(a0, valtbl) : null);
      return (
        al_truthy(allowRefineP)
          ? (
            al_bool((!(ty0 === null))) &&
            (
              al_equal(al_str(ty0), "val") &&
              (
                al_bool((!(al_truthy(xaAirVHasFactP(facts, "unique"))))) &&
                al_bool((!(al_truthy(xaAirOptHInlineDstsUniqueP(dsts, valtbl)))))
              )
            )
          )
          : null
      );
    } else if ((al_equal(opstr, "h.catch.enter") ||
      al_equal(opstr, "h.catch.exit") ||
      al_equal(opstr, "h.arena.enter") ||
      al_equal(opstr, "h.arena.exit") ||
      al_equal(opstr, "h.clo.new") ||
      al_equal(opstr, "h.case") ||
      al_equal(opstr, "l.alloca") ||
      al_equal(opstr, "l.clo.self") ||
      al_equal(opstr, "l.sys") ||
      al_equal(opstr, "l.tc.store"))) {
      return null;
    } else if (al_equal(opstr, "l.tc.load")) {
      return (
        pairp(args) &&
        (
          pairp(tail(args)) &&
          (
            al_bool((tail(tail(args)) === null)) &&
            (
              al_eq(xaAirVOpTag(head(args)), sym("imm-type")) &&
              (
                al_equal(xaAirVOpArg1(head(args)), "i64") &&
                (
                  al_eq(xaAirVOpTag(head(tail(args))), sym("imm-sym")) &&
                  (
                    al_equal(xaAirVOpArg1(head(tail(args))), "sandbox") &&
                    (
                      al_bool((!(al_truthy(xaAirVHasFactP(facts, "unique"))))) &&
                      al_bool((!(al_truthy(xaAirOptHInlineDstsUniqueP(dsts, valtbl)))))
                    )
                  )
                )
              )
            )
          )
        )
      );
    } else if (al_equal(opstr, "l.i64.to.ptr")) {
      const ca = xaAirVGetAttr(attrs, "cap");
      return (
        al_bool((!(ca === null))) &&
        (
          al_equal(al_str(tail(ca)), "ffi") &&
          (
            al_bool((!(al_truthy(xaAirVHasFactP(facts, "unique"))))) &&
            al_bool((!(al_truthy(xaAirOptHInlineDstsUniqueP(dsts, valtbl)))))
          )
        )
      );
    } else if ((!((flags & 1510n) === 0n))) {
      return null;
    } else if (al_truthy(xaAirVIsConsumingP(ins))) {
      return null;
    } else if (al_truthy(xaAirVHasFactP(facts, "unique"))) {
      return null;
    } else if (al_truthy(xaAirOptHInlineDstsUniqueP(dsts, valtbl))) {
      return null;
    } else if ((!(al_truthy(xaAirOptHInlineDataOkP(args, dataKinds))))) {
      return null;
    } else {
      return true;
    }
  }
}

/** Verifies that every instruction in a candidate callee block passes AIR-H inline safety checks. */
export function xaAirOptHInlineInstsOkP(insts: unknown, i: unknown, n: unknown, valtbl: unknown, dataKinds: unknown, allowRefineP: unknown, calleeName: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else if ((!(al_truthy(xaAirOptHInlineInstOkP(al_vec_ref(insts, i), valtbl, dataKinds, allowRefineP, calleeName))))) {
    return null;
  } else {
    return xaAirOptHInlineInstsOkP(insts, al_wrap((i + 1n)), n, valtbl, dataKinds, allowRefineP, calleeName);
  }
}

/**
 * Validates a candidate callee terminator: arity-matching ret, or jump/br/switch (and `trap` for a callee marked
 * `trap-ok` by `xa-air-opt-sroa-inl-kinds`) when multi-block inlining is enabled. Also accepts a direct `tailcall` /
 * `tailcall.u` to a non-self `imm-sym` target in multi-block (allow-ctrl-p) mode: `xa-air-opt-h-inline-clone-term-tc`
 * rewrites it into a `(call g ...)` plus a `(jump post-bname ...)` so fast-path / cold-slow-path helpers inline.
 */
export function xaAirOptHInlineTermOkP(term: unknown, nrets: unknown, dataKinds: unknown, allowCtrlP: unknown, calleeName: unknown): unknown {
  if ((term === null)) {
    return null;
  } else {
    const opstr = al_str(xaAirTermOp(term));
    const targs = xaAirTermArgs(term);
    const tattrs = xaAirTermAttrs(term);
    return (
      al_truthy(xaAirOptHInlineDataOkP(targs, dataKinds))
        ? (al_equal(opstr, "ret") ? al_bool((xaListLen(targs) === nrets)) : ((al_truthy(allowCtrlP) &&
          (al_equal(opstr, "jump") ||
            al_equal(opstr, "br") ||
            al_equal(opstr, "switch") ||
            (al_equal(opstr, "trap") && al_truthy((dataKinds.get(sym("trap-ok")) ?? null))))) ? true : ((al_truthy(allowCtrlP) && (al_equal(opstr, "tailcall") || al_equal(opstr, "tailcall.u"))) ? (
          pairp(targs)
            ? (
              al_eq(xaAirVOpTag(head(targs)), sym("imm-sym"))
                ? (
                  (!(al_equal(al_str(xaAirVOpArg1(head(targs))), calleeName)))
                    ? (
                      (!(al_truthy(xaAirVHasAttrP(tattrs, "ret-guard"))))
                        ? (
                          (!(al_truthy(xaAirVHasAttrP(tattrs, "handler"))))
                            ? (
                              (!(al_truthy(xaAirVHasAttrP(tattrs, "noinline"))))
                                ? (
                                  al_truthy((() => {
                                    const ca = xaAirVGetAttr(tattrs, "cap");
                                    return (al_bool((ca === null)) || al_equal(al_str(tail(ca)), "ffi"));
                                  })())
                                    ? (
                                      al_bool((!(al_truthy(xaAirVHasAttrP(tattrs, "caps"))))) &&
                                      (
                                        al_bool((!(al_truthy(xaAirVHasAttrP(tattrs, "safepoint"))))) &&
                                        al_bool((!(al_truthy(xaAirVHasAttrP(tattrs, "unique")))))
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
            )
            : null
        ) : null)))
        : null
    );
  }
}

/** Verifies that every 'blk-ref and 'sw-arm target in a candidate terminator resolves in the callee's blkidx. */
export function xaAirOptHInlineTermRefsValidP(ops: unknown, blkidx: unknown): unknown {
  if ((ops === null)) {
    return true;
  } else {
    const op = head(ops);
    const tag = xaAirVOpTag(op);
    if (al_eq(tag, sym("blk-ref"))) {
      if (((blkidx.get(xaAirVOpArg1(op)) ?? null) === null)) {
        return null;
      } else {
        return xaAirOptHInlineTermRefsValidP(tail(ops), blkidx);
      }
    } else if (al_eq(tag, sym("sw-arm"))) {
      const bref = xaAirVOpArg2(op);
      if (((!(al_eq(xaAirVOpTag(bref), sym("blk-ref")))) ||
        ((blkidx.get(xaAirVOpArg1(bref)) ?? null) === null))) {
        return null;
      } else {
        return xaAirOptHInlineTermRefsValidP(tail(ops), blkidx);
      }
    } else {
      return xaAirOptHInlineTermRefsValidP(tail(ops), blkidx);
    }
  }
}

/** Checks whether block 0 has any incoming CFG edge, which disqualifies entry-block splicing during multi-block inlining. */
export function xaAirOptHInlineEntryHasPredP(blocks: unknown, b: unknown, nb: unknown, blkidx: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const succs = xaAirOptBlkSuccs(al_vec_ref(blocks, b), blkidx);
    if (al_truthy(xaAirOptListHasEqP(succs, 0n))) {
      return true;
    } else {
      return xaAirOptHInlineEntryHasPredP(blocks, al_wrap((b + 1n)), nb, blkidx);
    }
  }
}

/** Iterative three-color DFS (gray=1, black=2) detecting back-edges from one starting block in a callee CFG. */
export function xaAirOptHInlineDfsAcyclic(stk: unknown, color: unknown, blocks: unknown, blkidx: unknown): unknown {
  if ((stk === null)) {
    return cons(true, color);
  } else {
    const top = head(stk);
    const b = head(top);
    const rem = tail(top);
    if ((rem === null)) {
      return xaAirOptHInlineDfsAcyclic(tail(stk), mapPut(color, b, 2n), blocks, blkidx);
    } else {
      const s = head(rem);
      const nstk = cons(cons(b, tail(rem)), tail(stk));
      const sc = (color.get(s) ?? null);
      if (((!(sc === null)) && (sc === 1n))) {
        return cons(null, color);
      } else if (((!(sc === null)) && (sc === 2n))) {
        return xaAirOptHInlineDfsAcyclic(nstk, color, blocks, blkidx);
      } else {
        const ss = xaAirOptBlkSuccs(al_vec_ref(blocks, s), blkidx);
        return xaAirOptHInlineDfsAcyclic(cons(cons(s, ss), nstk), mapPut(color, s, 1n), blocks, blkidx);
      }
    }
  }
}

/** Runs three-color cycle detection across all blocks of a callee to prove its CFG is a DAG. */
export function xaAirOptHInlineAcyclicAllP(b: unknown, nb: unknown, color: unknown, blocks: unknown, blkidx: unknown): unknown {
  if ((b >= nb)) {
    return true;
  } else if ((!((color.get(b) ?? null) === null))) {
    return xaAirOptHInlineAcyclicAllP(al_wrap((b + 1n)), nb, color, blocks, blkidx);
  } else {
    const ss = xaAirOptBlkSuccs(al_vec_ref(blocks, b), blkidx);
    const dr = xaAirOptHInlineDfsAcyclic([cons(b, ss)], mapPut(color, b, 1n), blocks, blkidx);
    if ((head(dr) === null)) {
      return null;
    } else {
      return xaAirOptHInlineAcyclicAllP(al_wrap((b + 1n)), nb, tail(dr), blocks, blkidx);
    }
  }
}

/** Proves a multi-block callee is acyclic and has an entry block with no predecessors before splicing. */
export function xaAirOptHInlineAcyclicP(blocks: unknown, blkidx: unknown): unknown {
  const nb = al_len(blocks);
  return (
    (!(al_truthy(xaAirOptHInlineEntryHasPredP(blocks, 0n, nb, blkidx))))
      ? xaAirOptHInlineAcyclicAllP(0n, nb, new Map(), blocks, blkidx)
      : null
  );
}

/**
 * Validates the instruction budget (`max-insts` whole-callee cap), presence of at least one return, and clone
 * safety of a DAG candidate. Multiple `ret` blocks are allowed: `xa-air-opt-h-inline-clone-term` converts each
 * into a jump passing all return values to the caller's split continuation block.
 */
export function xaAirOptHInlineMultiBlksOkP(blocks: unknown, b: unknown, nb: unknown, nrets: unknown, valtbl: unknown, blkidx: unknown, dataKinds: unknown, totInsts: unknown, retCount: unknown, maxInsts: unknown, calleeName: unknown): unknown {
  if ((b >= nb)) {
    return al_bool((retCount >= 1n));
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const ni = al_len(insts);
    const ntot = al_wrap((totInsts + ni));
    const term = xaAirBlkTerm(blk);
    const nret = (al_equal(al_str(xaAirTermOp(term)), "ret") ? al_wrap((retCount + 1n)) : retCount);
    if (((al_wrap((ntot + nb)) <= maxInsts) &&
      (!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")))) &&
      al_truthy(xaAirOptHInlineParamsOkP(xaAirBlkParams(blk), valtbl)) &&
      al_truthy(xaAirOptHInlineInstsOkP(insts, 0n, ni, valtbl, dataKinds, true, calleeName)) &&
      al_truthy(xaAirOptHInlineTermOkP(term, nrets, dataKinds, true, calleeName)) &&
      al_truthy(xaAirOptHInlineTermRefsValidP(xaAirTermArgs(term), blkidx)))) {
      return xaAirOptHInlineMultiBlksOkP(blocks, al_wrap((b + 1n)), nb, nrets, valtbl, blkidx, dataKinds, ntot, nret, maxInsts, calleeName);
    } else {
      return null;
    }
  }
}

/** True when `insts[i..n)` has no heavy generic BigInt/box op (`h.div`, `h.mod`, `h.f64.box`). */
// local
function xaAirOptHMvNoHeavyInstsP(insts: unknown, i: bigint, n: bigint): boolean {
  if ((i >= n)) {
    return true;
  } else {
    const op = al_str(xaAirInstOp(al_vec_ref(insts, i)));
    if ((al_equal(op, "h.div") || al_equal(op, "h.mod") || al_equal(op, "h.f64.box"))) {
      return null;
    } else {
      return xaAirOptHMvNoHeavyInstsP(insts, al_wrap((i + 1n)), n);
    }
  }
}

/** True when `blocks[b..nb)` has no heavy generic BigInt/box op (admits >12-block pure multi-value DAGs). */
// local
function xaAirOptHMvNoHeavyP(blocks: unknown, b: bigint, nb: bigint): boolean {
  if ((b >= nb)) {
    return true;
  } else {
    const is = xaAirBlkInsts(al_vec_ref(blocks, b));
    return (
      al_truthy(xaAirOptHMvNoHeavyInstsP(is, 0n, al_len(is)))
        ? xaAirOptHMvNoHeavyP(blocks, al_wrap((b + 1n)), nb)
        : null
    );
  }
}

/**
 * Classifies a small leaf or bounded acyclic decision tree for inlining under the caller's growth budget. Pure
 * (`caps == 0`) fast multi-value (`2..4` returns) DAGs get `<= 96` insts / `<= 28` blocks (other pure MV: `64` / `12`;
 * impure MV: `160` / `28`), keeping `--opt-size`, `--wasm-compact`, and code size tightly bounded.
 */
export function xaAirOptHInlineCalleeOkP(fn: unknown, dataKinds: unknown): unknown {
  if (al_truthy(xaAirOptHInlineFnForbiddenAttrP(fn))) {
    return null;
  } else {
    const blocks = xaAirFnBlocks(fn);
    const nb = al_len(blocks);
    const valtbl = xaAirFnValtbl(fn);
    const nrets = xaListLen(xaAirFnRets(fn));
    const pureP = al_equal(xaAirFnCaps(fn), 0n);
    const compactP = xaAirVHasAttrP(xaAirFnAttrs(fn), "wasm-compact");
    const sizeP = (al_truthy(compactP) ? compactP : xaAirVHasAttrP(xaAirFnAttrs(fn), "opt-size"));
    const mvFast = (al_truthy(pureP) ? ((nrets > 1n) ? xaAirOptHMvNoHeavyP(blocks, 0n, nb) : null) : null);
    const maxInsts = (al_truthy(compactP) ? 10n : (al_truthy(sizeP) ? 12n : (al_truthy(pureP) ? ((nrets > 1n) ? (al_truthy(mvFast) ? 96n : 64n) : 720n) : ((nrets > 1n) ? 160n : 180n))));
    const dkFn = (() => {
      const d0 = xaAirOptSroaInlKinds(fn, dataKinds);
      if ((nrets > 1n)) {
        return mapPut(d0, sym("mv-rt"), true);
      } else {
        return d0;
      }
    })();
    if ((nb === 1n)) {
      const blk0 = al_vec_ref(blocks, 0n);
      const insts = xaAirBlkInsts(blk0);
      const term = xaAirBlkTerm(blk0);
      return (
        (!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk0), "handler"))))
          ? (
            (al_len(insts) <= (al_truthy(compactP) ? 10n : (al_truthy(sizeP) ? 12n : (al_truthy(pureP) ? 120n : 40n))))
              ? (
                al_truthy(xaAirOptHInlineTermOkP(term, nrets, dkFn, null, xaAirFnName(fn)))
                  ? (
                    (xaListLen(xaAirBlkParams(blk0)) === xaListLen(xaAirFnParams(fn)))
                      ? (
                        al_truthy(xaAirOptHInlineParamsOkP(xaAirFnParams(fn), valtbl))
                          ? xaAirOptHInlineInstsOkP(insts, 0n, al_len(insts), valtbl, dkFn, null, xaAirFnName(fn))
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
    } else if (((!(al_truthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "opt-size")))) &&
      (nb >= 2n) &&
      (nrets <= 4n) &&
      al_truthy((al_truthy(compactP) ? al_bool((nb <= 3n)) : (al_truthy(pureP) ? al_bool((nb <= ((nrets > 1n) ? (al_truthy(mvFast) ? 28n : 12n) : 360n))) : al_bool((nb <= ((nrets > 1n) ? 28n : 36n)))))))) {
      const blk0 = al_vec_ref(blocks, 0n);
      const blkidx = xaAirFnBlkidx(fn);
      return (
        (xaListLen(xaAirBlkParams(blk0)) === xaListLen(xaAirFnParams(fn)))
          ? (
            al_truthy(xaAirOptHInlineMultiBlksOkP(blocks, 0n, nb, nrets, valtbl, blkidx, dkFn, 0n, 0n, maxInsts, xaAirFnName(fn)))
              ? xaAirOptHInlineAcyclicP(blocks, blkidx)
              : null
          )
          : null
      );
    } else {
      return null;
    }
  }
}

/** Indexes each module function name to its declared AIR return-type list. */
// local
function xaAirOptHInlineBuildRetsMap(fns: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return acc;
  } else {
    const fn = head(fns);
    return xaAirOptHInlineBuildRetsMap(tail(fns), mapPut(acc, xaAirFnName(fn), xaAirFnRets(fn)));
  }
}

/**
 * True when every `tailcall` / `tailcall.u` terminator in `blocks` targets a known function whose return
 * signature exactly matches `fn-rets` (required because rewriting `tailcall g` to non-tail `(call g ...)`
 * enforces exact call return-arity match, unlike shorter-returning `val` tailcalls).
 */
// local
function xaAirOptHInlineTcRetsMatchP(blocks: unknown, b: unknown, nb: unknown, fnRets: unknown, retsMap: unknown): unknown {
  if ((b >= nb)) {
    return true;
  } else {
    const term = xaAirBlkTerm(al_vec_ref(blocks, b));
    if ((term === null)) {
      return null;
    } else {
      const opstr = al_str(xaAirTermOp(term));
      const targs = xaAirTermArgs(term);
      if ((al_equal(opstr, "tailcall") || al_equal(opstr, "tailcall.u"))) {
        const tgt = (
          (pairp(targs) && al_eq(xaAirVOpTag(head(targs)), sym("imm-sym")))
            ? al_str(xaAirVOpArg1(head(targs)))
            : null
        );
        if (((!(tgt === null)) && retsMap.has(tgt) && al_equal((retsMap.get(tgt) ?? null), fnRets))) {
          return xaAirOptHInlineTcRetsMatchP(blocks, al_wrap((b + 1n)), nb, fnRets, retsMap);
        } else {
          return null;
        }
      } else {
        return xaAirOptHInlineTcRetsMatchP(blocks, al_wrap((b + 1n)), nb, fnRets, retsMap);
      }
    }
  }
}

/** Accumulates inline-eligible module callees whose tailcalls match their own return signature. */
export function xaAirOptHInlineBuildCandsLoop(fns: unknown, dataKinds: unknown, retsMap: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return acc;
  } else {
    const fn = head(fns);
    const blks = xaAirFnBlocks(fn);
    const ok = (
      al_truthy(xaAirOptHInlineCalleeOkP(fn, dataKinds))
        ? xaAirOptHInlineTcRetsMatchP(blks, 0n, al_len(blks), xaAirFnRets(fn), retsMap)
        : null
    );
    const nacc = (al_truthy(ok) ? mapPut(acc, xaAirFnName(fn), fn) : acc);
    return xaAirOptHInlineBuildCandsLoop(tail(fns), dataKinds, retsMap, nacc);
  }
}

/** Collects all module functions passing xa-air-opt-h-inline-callee-ok-p and tailcall return parity into a callee map. */
export function xaAirOptHInlineBuildCands(fns: unknown, dataKinds: unknown, acc: unknown): unknown {
  return xaAirOptHInlineBuildCandsLoop(fns, dataKinds, xaAirOptHInlineBuildRetsMap(fns, new Map()), acc);
}

/** Verifies that call-site argument count and SSA types exactly match the callee's entry parameters. */
export function xaAirOptHInlineArgsMatchP(cargs: unknown, cparams: unknown, valtbl: unknown): unknown {
  if (((cargs === null) && (cparams === null))) {
    return true;
  } else if (((cargs === null) || (cparams === null))) {
    return null;
  } else {
    const aty = xaAirVOpType(head(cargs), valtbl);
    const pty = xaAirVParamType(head(cparams));
    if (((!(aty === null)) && al_truthy(xaAirTypeEqP(aty, pty)))) {
      return xaAirOptHInlineArgsMatchP(tail(cargs), tail(cparams), valtbl);
    } else {
      return null;
    }
  }
}

/** Verifies that call-site destination count and SSA types exactly match the callee's return signature. */
export function xaAirOptHInlineDstsMatchP(dsts: unknown, frets: unknown): unknown {
  if (((dsts === null) && (frets === null))) {
    return true;
  } else if (((dsts === null) || (frets === null))) {
    return null;
  } else {
    if (al_truthy(xaAirTypeEqP(xaAirVDstType(head(dsts)), head(frets)))) {
      return xaAirOptHInlineDstsMatchP(tail(dsts), tail(frets));
    } else {
      return null;
    }
  }
}

/** Substitutes a cloned callee 'var operand through the inliner's fresh-name/argument map. */
export function xaAirOptHInlineSubstOp(opnd: unknown, subst: unknown): unknown {
  if ((pairp(opnd) && al_eq(head(opnd), sym("var")))) {
    const rep = (subst.get(nth(1n, opnd)) ?? null);
    if ((rep === null)) {
      return opnd;
    } else {
      return rep;
    }
  } else {
    return opnd;
  }
}

/** Applies the inliner's variable-renaming map across a list of cloned callee operands. */
export function xaAirOptHInlineSubstOps(ops: unknown, subst: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return reverse(acc);
  } else {
    return xaAirOptHInlineSubstOps(tail(ops), subst, cons(xaAirOptHInlineSubstOp(head(ops), subst), acc));
  }
}

/** Rewrites variable names inside ("len-of" v) facts on cloned instructions, dropping the fact if replaced by a non-var. */
export function xaAirOptHInlineRenameFact(f: unknown, subst: unknown): unknown {
  if ((pairp(f) && al_equal(head(f), "len-of") && pairp(tail(f)))) {
    const rep = xaAirOptHInlineSubstOp([sym("var"), nth(1n, f)], subst);
    if (al_eq(xaAirVOpTag(rep), sym("var"))) {
      return ["len-of", xaAirVOpArg1(rep)];
    } else {
      return null;
    }
  } else {
    return f;
  }
}

/** Renames all variable-bearing facts on a cloned callee instruction. */
export function xaAirOptHInlineRenameFacts(facts: unknown, subst: unknown, acc: unknown): unknown {
  if ((facts === null)) {
    return reverse(acc);
  } else {
    const nf = xaAirOptHInlineRenameFact(head(facts), subst);
    return xaAirOptHInlineRenameFacts(tail(facts), subst, ((nf === null) ? acc : cons(nf, acc)));
  }
}

/** Binds callee parameters to call-site args, materializing h.const temps for non-var val args to keep 'var invariants. */
export function xaAirOptHInlineBindParams(cparams: unknown, cargs: unknown, src: unknown, usedNames: unknown, curVt: unknown, cnt: unknown, inlSubst: unknown, acc: unknown, emitted: unknown): unknown {
  if ((cparams === null)) {
    return [usedNames, curVt, cnt, inlSubst, acc, emitted];
  } else {
    const p = head(cparams);
    const pname = xaAirVParamName(p);
    const pty = xaAirVParamType(p);
    const carg = head(cargs);
    if (al_eq(xaAirVOpTag(carg), sym("var"))) {
      return xaAirOptHInlineBindParams(tail(cparams), tail(cargs), src, usedNames, curVt, cnt, mapPut(inlSubst, pname, carg), acc, emitted);
    } else if (al_equal(al_str(pty), "val")) {
      const fr = xaAirOptFreshVar((pname + "_i"), cnt, usedNames);
      const tname = head(fr);
      const pf = xaAirOptHDefProvenFact("h.const", [carg]);
      const nfacts = ((pf === null) ? null : [pf]);
      const cins = xaAirMkInst([[tname, "val"]], "h.const", [carg], nfacts, src, null);
      return xaAirOptHInlineBindParams(tail(cparams), tail(cargs), src, mapPut(usedNames, tname, true), mapPut(curVt, tname, [-1n, "val", nfacts, -1n, -1n, "h.const"]), tail(fr), mapPut(inlSubst, pname, [sym("var"), tname]), cons(cins, acc), al_wrap((emitted + 1n)));
    } else {
      return xaAirOptHInlineBindParams(tail(cparams), tail(cargs), src, usedNames, curVt, cnt, mapPut(inlSubst, pname, carg), acc, emitted);
    }
  }
}

/** Allocates caller-unique SSA names for a cloned instruction's destinations and records them in inl-subst and valtbl. */
export function xaAirOptHInlineRenameDsts(cdsts: unknown, instFacts: unknown, op: unknown, usedNames: unknown, curVt: unknown, cnt: unknown, inlSubst: unknown, acc: unknown): unknown {
  if ((cdsts === null)) {
    return [reverse(acc), usedNames, curVt, cnt, inlSubst];
  } else {
    const d = head(cdsts);
    const dname = xaAirVDstName(d);
    const dty = xaAirVDstType(d);
    const fr = xaAirOptFreshVar((dname + "_i"), cnt, usedNames);
    const ndname = head(fr);
    const ncnt = tail(fr);
    const nused = mapPut(usedNames, ndname, true);
    const ncurVt = mapPut(curVt, ndname, [-1n, dty, instFacts, -1n, -1n, op]);
    const nsubst = mapPut(inlSubst, dname, [sym("var"), ndname]);
    return xaAirOptHInlineRenameDsts(tail(cdsts), instFacts, op, nused, ncurVt, ncnt, nsubst, cons([ndname, dty], acc));
  }
}

/** Clones a callee block's instructions into the caller with fresh destinations, substituted args, renamed facts, and source spans. */
export function xaAirOptHInlineCloneInsts(cinsts: unknown, i: unknown, n: unknown, callSrc: unknown, usedNames: unknown, curVt: unknown, cnt: unknown, inlSubst: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return [usedNames, curVt, cnt, inlSubst, acc];
  } else {
    const cins = al_vec_ref(cinsts, i);
    const op = xaAirInstOp(cins);
    const cfacts = xaAirInstFacts(cins);
    const nargs = xaAirOptHInlineSubstOps(xaAirInstArgs(cins), inlSubst, null);
    const dr = xaAirOptHInlineRenameDsts(xaAirInstDsts(cins), cfacts, op, usedNames, curVt, cnt, inlSubst, null);
    const ndsts = nth(0n, dr);
    const u1 = nth(1n, dr);
    const vt1 = nth(2n, dr);
    const cnt1 = nth(3n, dr);
    const sub1 = nth(4n, dr);
    const nfacts = xaAirOptHInlineRenameFacts(cfacts, sub1, null);
    const csrc = xaDwsInlMerge(xaAirInstSrc(cins), callSrc);
    const nins = xaAirMkInst(ndsts, op, nargs, nfacts, csrc, xaAirInstAttrs(cins));
    return xaAirOptHInlineCloneInsts(cinsts, al_wrap((i + 1n)), n, callSrc, u1, vt1, cnt1, sub1, cons(nins, acc));
  }
}

/** Wires single-block callee return values to call destinations via ret-subst (for vars) or materialized const ops (for immediates). */
export function xaAirOptHInlineBindRets(dsts: unknown, srets: unknown, src: unknown, retSubst: unknown, acc: unknown, emitted: unknown): unknown {
  if ((dsts === null)) {
    return [retSubst, acc, emitted];
  } else {
    const d = head(dsts);
    const dname = xaAirVDstName(d);
    const dty = xaAirVDstType(d);
    const r = head(srets);
    if (al_eq(xaAirVOpTag(r), sym("var"))) {
      return xaAirOptHInlineBindRets(tail(dsts), tail(srets), src, mapPut(retSubst, dname, r), acc, emitted);
    } else if (al_equal(al_str(dty), "val")) {
      const pf = xaAirOptHDefProvenFact("h.const", [r]);
      const nfacts = ((pf === null) ? null : [pf]);
      const cins = xaAirMkInst([d], "h.const", [r], nfacts, src, null);
      return xaAirOptHInlineBindRets(tail(dsts), tail(srets), src, retSubst, cons(cins, acc), al_wrap((emitted + 1n)));
    } else if ((al_equal(al_str(dty), "i64") && al_eq(xaAirVOpTag(r), sym("imm-i")))) {
      const cins = xaAirMkInst([d], "l.add", [r, [sym("imm-i"), 0n]], null, src, null);
      return xaAirOptHInlineBindRets(tail(dsts), tail(srets), src, retSubst, cons(cins, acc), al_wrap((emitted + 1n)));
    } else {
      return xaAirOptHInlineBindRets(tail(dsts), tail(srets), src, mapPut(retSubst, dname, r), acc, emitted);
    }
  }
}

/** Sums instruction counts across a callee's blocks to enforce the per-caller 200-inst inlining budget. */
export function xaAirOptHInlineCountInstsBlks(blocks: unknown, b: unknown, nb: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return acc;
  } else {
    return xaAirOptHInlineCountInstsBlks(blocks, al_wrap((b + 1n)), nb, al_wrap((acc + al_len(xaAirBlkInsts(al_vec_ref(blocks, b))))));
  }
}

/** Seeds the caller's used-block-name set so cloned callee blocks and split continuations never collide. */
export function xaAirOptHInlineSeedBnames(blocks: unknown, b: unknown, nb: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return acc;
  } else {
    return xaAirOptHInlineSeedBnames(blocks, al_wrap((b + 1n)), nb, mapPut(acc, xaAirBlkName(al_vec_ref(blocks, b)), true));
  }
}

/** Allocates fresh caller-unique block names for every block of a multi-block callee. */
export function xaAirOptHInlineAllocBnames(blocks: unknown, b: unknown, nb: unknown, usedBnames: unknown, bCnt: unknown, bnameMap: unknown): unknown {
  if ((b >= nb)) {
    return [usedBnames, bCnt, bnameMap];
  } else {
    const oldBn = xaAirBlkName(al_vec_ref(blocks, b));
    const fr = xaAirOptFreshVar((oldBn + "_ib"), bCnt, usedBnames);
    const newBn = head(fr);
    const ncnt = tail(fr);
    return xaAirOptHInlineAllocBnames(blocks, al_wrap((b + 1n)), nb, mapPut(usedBnames, newBn, true), ncnt, mapPut(bnameMap, oldBn, newBn));
  }
}

/** Allocates fresh SSA names for a cloned non-entry callee block's parameters and updates inl-subst and valtbl. */
export function xaAirOptHInlineRenameBparams(bparams: unknown, usedNames: unknown, curVt: unknown, cnt: unknown, inlSubst: unknown, acc: unknown): unknown {
  if ((bparams === null)) {
    return [reverse(acc), usedNames, curVt, cnt, inlSubst];
  } else {
    const p = head(bparams);
    const pname = xaAirVParamName(p);
    const pty = xaAirVParamType(p);
    const pfacts = xaAirVParamFacts(p);
    const fr = xaAirOptFreshVar((pname + "_i"), cnt, usedNames);
    const npname = head(fr);
    const ncnt = tail(fr);
    const nused = mapPut(usedNames, npname, true);
    const ncurVt = mapPut(curVt, npname, [-1n, pty, pfacts, -1n, -1n, "param"]);
    const nsubst = mapPut(inlSubst, pname, [sym("var"), npname]);
    return xaAirOptHInlineRenameBparams(tail(bparams), nused, ncurVt, ncnt, nsubst, cons([npname, pty, pfacts], acc));
  }
}

/** Remaps a cloned 'blk-ref target label through bname-map and substitutes its block-argument operands. */
export function xaAirOptHInlineRewriteBlkRef(opnd: unknown, inlSubst: unknown, bnameMap: unknown): unknown {
  const oldBn = nth(1n, opnd);
  const newBn = (bnameMap.get(oldBn) ?? null);
  return [
    sym("blk-ref"),
    ((newBn === null) ? oldBn : newBn),
    xaAirOptHInlineSubstOps(nth(2n, opnd), inlSubst, null)
  ];
}

/** Rewrites a single terminator operand ('var, 'blk-ref, or 'sw-arm) for a cloned callee block. */
export function xaAirOptHInlineRewriteTermOp(opnd: unknown, inlSubst: unknown, bnameMap: unknown): unknown {
  if ((!pairp(opnd))) {
    return opnd;
  } else {
    const tag = head(opnd);
    if (al_eq(tag, sym("var"))) {
      return xaAirOptHInlineSubstOp(opnd, inlSubst);
    } else if (al_eq(tag, sym("blk-ref"))) {
      return xaAirOptHInlineRewriteBlkRef(opnd, inlSubst, bnameMap);
    } else if (al_eq(tag, sym("sw-arm"))) {
      const tgt = nth(2n, opnd);
      return [
        sym("sw-arm"),
        nth(1n, opnd),
        (
          (pairp(tgt) && al_eq(head(tgt), sym("blk-ref")))
            ? xaAirOptHInlineRewriteBlkRef(tgt, inlSubst, bnameMap)
            : tgt
        )
      ];
    } else {
      return opnd;
    }
  }
}

/** Rewrites all operands of a cloned callee block's non-return terminator. */
export function xaAirOptHInlineRewriteTermOps(ops: unknown, inlSubst: unknown, bnameMap: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return reverse(acc);
  } else {
    return xaAirOptHInlineRewriteTermOps(tail(ops), inlSubst, bnameMap, cons(xaAirOptHInlineRewriteTermOp(head(ops), inlSubst, bnameMap), acc));
  }
}

/** Clones a multi-block callee terminator, lowering ret into a jump to the caller's split continuation block. */
export function xaAirOptHInlineCloneTerm(term: unknown, postBname: unknown, callSrc: unknown, inlSubst: unknown, bnameMap: unknown): unknown {
  const opstr = al_str(xaAirTermOp(term));
  const targs = xaAirTermArgs(term);
  const tsrc = xaDwsInlMerge(xaAirTermSrc(term), callSrc);
  if (al_equal(opstr, "ret")) {
    const srets = xaAirOptHInlineSubstOps(targs, inlSubst, null);
    return xaAirMkTerm("jump", [[sym("blk-ref"), postBname, srets]], tsrc, null);
  } else {
    return xaAirMkTerm(
      xaAirTermOp(term),
      xaAirOptHInlineRewriteTermOps(targs, inlSubst, bnameMap, null),
      tsrc,
      xaAirTermAttrs(term)
    );
  }
}

/**
 * Allocates fresh caller-unique SSA dsts (names `_tc_r0`..`_tc_r{k-1}`) of types `frets` for a tailcall rewrite,
 * registering each in `cur-vt`. Returns (list dsts var-ops used-names cur-vt cnt) with var-ops as the `(var name)`
 * operand list the follow-on `jump` will carry as continuation-block arguments.
 */
export function xaAirOptHInlineTcFreshDsts(frets: unknown, i: unknown, n: unknown, usedNames: unknown, curVt: unknown, cnt: unknown, dstsAcc: unknown, varsAcc: unknown): unknown {
  if ((i >= n)) {
    return [reverse(dstsAcc), reverse(varsAcc), usedNames, curVt, cnt];
  } else {
    const ty = head(frets);
    const fr = xaAirOptFreshVar("_tc_r", cnt, usedNames);
    const nm = head(fr);
    const ncnt = tail(fr);
    return xaAirOptHInlineTcFreshDsts(tail(frets), al_wrap((i + 1n)), n, mapPut(usedNames, nm, true), mapPut(curVt, nm, [-1n, ty, null, -1n, -1n, "call"]), ncnt, cons([nm, ty], dstsAcc), cons([sym("var"), nm], varsAcc));
  }
}

/**
 * Tailcall-aware variant of `xa-air-opt-h-inline-clone-term` used by `xa-air-opt-h-inline-clone-blks-rpo-tc`.
 * Lowers `ret` into a jump to the caller's split continuation block, and lowers a non-self direct `tailcall` /
 * `tailcall.u` (as pre-validated by `xa-air-opt-h-inline-term-ok-p`) into a `(call g ...)` + `(jump post-bname ...)`
 * pair so fast-path / cold-slow-path helpers inline end-to-end. Returns (list new-term extra-insts used cur-vt cnt);
 * extra-insts is nil for non-tailcall terminators.
 */
export function xaAirOptHInlineCloneTermTc(term: unknown, postBname: unknown, callSrc: unknown, inlSubst: unknown, bnameMap: unknown, frets: unknown, mvExactP: unknown, usedNames: unknown, curVt: unknown, cnt: unknown): unknown {
  const opstr = al_str(xaAirTermOp(term));
  const targs = xaAirTermArgs(term);
  const tsrc = xaDwsInlMerge(xaAirTermSrc(term), callSrc);
  if (al_equal(opstr, "ret")) {
    const srets = xaAirOptHInlineSubstOps(targs, inlSubst, null);
    return [xaAirMkTerm("jump", [[sym("blk-ref"), postBname, srets]], tsrc, null), null, usedNames, curVt, cnt];
  } else if ((al_equal(opstr, "tailcall") || al_equal(opstr, "tailcall.u"))) {
    const nargs = xaAirOptHInlineSubstOps(targs, inlSubst, null);
    const tattrs0 = xaAirTermAttrs(term);
    const nrets = xaListLen(frets);
    const tattrs = (
      (al_truthy(mvExactP) &&
        (nrets >= 2n) &&
        (xaAirVGetAttr(tattrs0, "mv-exact") === null) &&
        (!(al_truthy(xaAirVHasAttrP(tattrs0, "ret-guard")))))
        ? cons(["mv-exact", true], tattrs0)
        : tattrs0
    );
    const fr = xaAirOptHInlineTcFreshDsts(frets, 0n, nrets, usedNames, curVt, cnt, null, null);
    const ndsts = nth(0n, fr);
    const nvars = nth(1n, fr);
    const u1 = nth(2n, fr);
    const vt1 = nth(3n, fr);
    const cnt1 = nth(4n, fr);
    const callOp = (al_equal(opstr, "tailcall.u") ? "call.u" : "call");
    const callIns = xaAirMkInst(ndsts, callOp, nargs, null, tsrc, tattrs);
    const jumpTerm = xaAirMkTerm("jump", [[sym("blk-ref"), postBname, nvars]], tsrc, null);
    return [jumpTerm, [callIns], u1, vt1, cnt1];
  } else {
    return [
      xaAirMkTerm(
        xaAirTermOp(term),
        xaAirOptHInlineRewriteTermOps(targs, inlSubst, bnameMap, null),
        tsrc,
        xaAirTermAttrs(term)
      ),
      null,
      usedNames,
      curVt,
      cnt
    ];
  }
}

/** Clones a multi-block callee's blocks in RPO order into extra-blks-m so value renamings dominate all cloned uses. */
export function xaAirOptHInlineCloneBlksRpo(crpo: unknown, cblocks: unknown, bnameMap: unknown, postBname: unknown, callSrc: unknown, usedNames: unknown, curVt: unknown, cnt: unknown, inlSubst: unknown, nextBid: unknown, extraBlksM: unknown): unknown {
  if ((crpo === null)) {
    return [usedNames, curVt, cnt, inlSubst, nextBid, extraBlksM];
  } else {
    const cb = head(crpo);
    const cblk = al_vec_ref(cblocks, cb);
    const newBn = (bnameMap.get(xaAirBlkName(cblk)) ?? null);
    const pr = (
      (cb === 0n)
        ? [null, usedNames, curVt, cnt, inlSubst]
        : xaAirOptHInlineRenameBparams(xaAirBlkParams(cblk), usedNames, curVt, cnt, inlSubst, null)
    );
    const nbparams = nth(0n, pr);
    const cinsts = xaAirBlkInsts(cblk);
    const cl = xaAirOptHInlineCloneInsts(cinsts, 0n, al_len(cinsts), callSrc, nth(1n, pr), nth(2n, pr), nth(3n, pr), nth(4n, pr), null);
    const ninsts = xaAirListToVec(reverse(nth(4n, cl)));
    const nterm = xaAirOptHInlineCloneTerm(xaAirBlkTerm(cblk), postBname, callSrc, nth(3n, cl), bnameMap);
    const __th_1 = cblk;
    const __th_2 = xaAirBlkAttrs(__th_1);
    const __th_3 = xaAirMkBlk(nextBid, newBn, nbparams, ninsts, nterm, __th_2);
    const __th_4 = mapPut(extraBlksM, nextBid, __th_3);
    return xaAirOptHInlineCloneBlksRpo(tail(crpo), cblocks, bnameMap, postBname, callSrc, nth(0n, cl), nth(1n, cl), nth(2n, cl), nth(3n, cl), al_wrap((nextBid + 1n)), __th_4);
  }
}

/**
 * True when a candidate acyclic callee contains any `tailcall` / `tailcall.u` terminator that would, after
 * cloning via `xa-air-opt-h-inline-clone-term-tc`, lower to `(call caller-name ...) + (jump post ...)` inside
 * the caller: a non-tail self-recursion that the compiler can never prove bounded. Rejecting such inlinings
 * preserves mutual tail recursion (e.g. the classic `even-p` <-> `odd-p` pair) under our fast-path cold-call
 * inlining extension.
 */
export function xaAirOptHInlineBlkTcTargetsP(blk: unknown, callerName: unknown): unknown {
  const term = xaAirBlkTerm(blk);
  if ((term === null)) {
    return null;
  } else {
    const opstr = al_str(xaAirTermOp(term));
    const targs = xaAirTermArgs(term);
    return (
      (al_equal(opstr, "tailcall") || al_equal(opstr, "tailcall.u")) &&
      (
        pairp(targs) &&
        (
          al_eq(xaAirVOpTag(head(targs)), sym("imm-sym")) &&
          al_equal(al_str(xaAirVOpArg1(head(targs))), callerName)
        )
      )
    );
  }
}

/** Walks every block of a candidate callee rejecting it when any tailcall terminator targets caller-name. */
export function xaAirOptHInlineCalleeTcSafeP(blocks: unknown, b: unknown, nb: unknown, callerName: unknown): unknown {
  if ((b >= nb)) {
    return true;
  } else if (al_truthy(xaAirOptHInlineBlkTcTargetsP(al_vec_ref(blocks, b), callerName))) {
    return null;
  } else {
    return xaAirOptHInlineCalleeTcSafeP(blocks, al_wrap((b + 1n)), nb, callerName);
  }
}

/**
 * Tailcall-aware RPO clone used by the fast-path / cold-slow-path AIR-H inliner: identical to
 * `xa-air-opt-h-inline-clone-blks-rpo` but threads `callee-frets` through `xa-air-opt-h-inline-clone-term-tc`
 * so block-ending `tailcall` / `tailcall.u` terminators are lowered into `(call g ...)` + `(jump post-bname ...)`.
 */
export function xaAirOptHInlineCloneBlksRpoTc(crpo: unknown, cblocks: unknown, bnameMap: unknown, postBname: unknown, callSrc: unknown, calleeFrets: unknown, mvExactP: unknown, usedNames: unknown, curVt: unknown, cnt: unknown, inlSubst: unknown, nextBid: unknown, extraBlksM: unknown): unknown {
  if ((crpo === null)) {
    return [usedNames, curVt, cnt, inlSubst, nextBid, extraBlksM];
  } else {
    const cb = head(crpo);
    const cblk = al_vec_ref(cblocks, cb);
    const newBn = (bnameMap.get(xaAirBlkName(cblk)) ?? null);
    const pr = (
      (cb === 0n)
        ? [null, usedNames, curVt, cnt, inlSubst]
        : xaAirOptHInlineRenameBparams(xaAirBlkParams(cblk), usedNames, curVt, cnt, inlSubst, null)
    );
    const nbparams = nth(0n, pr);
    const cinsts = xaAirBlkInsts(cblk);
    const cl = xaAirOptHInlineCloneInsts(cinsts, 0n, al_len(cinsts), callSrc, nth(1n, pr), nth(2n, pr), nth(3n, pr), nth(4n, pr), null);
    const tr = xaAirOptHInlineCloneTermTc(xaAirBlkTerm(cblk), postBname, callSrc, nth(3n, cl), bnameMap, calleeFrets, mvExactP, nth(0n, cl), nth(1n, cl), nth(2n, cl));
    const nterm = nth(0n, tr);
    const tcExtra = nth(1n, tr);
    const u2 = nth(2n, tr);
    const vt2 = nth(3n, tr);
    const cnt2 = nth(4n, tr);
    const ninsts = xaAirListToVec(reverse(((tcExtra === null) ? nth(4n, cl) : cons(head(tcExtra), nth(4n, cl)))));
    return xaAirOptHInlineCloneBlksRpoTc(tail(crpo), cblocks, bnameMap, postBname, callSrc, calleeFrets, mvExactP, u2, vt2, cnt2, nth(3n, cl), al_wrap((nextBid + 1n)), mapPut(extraBlksM, nextBid, xaAirMkBlk(nextBid, newBn, nbparams, ninsts, nterm, xaAirBlkAttrs(cblk))));
  }
}

/** Operand is provably "fix"-tagged: fixnum-fitting `imm-i`, or SSA `var` whose valtbl facts carry "fix". */
export function xaAirOptHOpProvenFixP(opnd: unknown, valtbl: unknown): unknown {
  const tag = xaAirVOpTag(opnd);
  if (al_eq(tag, sym("imm-i"))) {
    const v = xaAirVOpArg1(opnd);
    return (numberp(v) ? ((!f64p(v)) ? xaAirLFixnumFits(v) : null) : null);
  } else if (al_eq(tag, sym("var"))) {
    return xaAirVHasFactP(xaAirVValFacts(xaAirVOpArg1(opnd), valtbl), "fix");
  } else {
    return null;
  }
}

/** Builds a list of n booleans, all `v` (v=t seeds GFP all-true, v=nil marks unprovable exits). */
export function xaAirOptHMkbs(n: unknown, v: unknown, acc: unknown): unknown {
  if ((n <= 0n)) {
    return acc;
  } else {
    return xaAirOptHMkbs(al_wrap((n - 1n)), v, cons(v, acc));
  }
}

/** Pairwise-AND of two equal-length boolean lists. */
export function xaAirOptHAndBools(xs: unknown, ys: unknown, acc: unknown): unknown {
  if (((xs === null) || (ys === null))) {
    return reverse(acc);
  } else {
    return xaAirOptHAndBools(tail(xs), tail(ys), cons((al_truthy(head(xs)) ? head(ys) : null), acc));
  }
}

/** Per-slot fix booleans for a `ret` operand list; args shorter than nrets fill with nil. */
export function xaAirOptHRetArgsFix(args: unknown, valtbl: unknown, i: unknown, nrets: unknown, acc: unknown): unknown {
  if ((i >= nrets)) {
    return reverse(acc);
  } else {
    const a = ((i < xaListLen(args)) ? nth(i, args) : null);
    return xaAirOptHRetArgsFix(args, valtbl, al_wrap((i + 1n)), nrets, cons(((!(a === null)) ? xaAirOptHOpProvenFixP(a, valtbl) : null), acc));
  }
}

/** Per-slot fix booleans for one exit (`ret` or direct `tailcall`/`tailcall.u`); nil if target unprovable. */
export function xaAirOptHRetSlotFix(term: unknown, valtbl: unknown, fnFixMap: unknown, nrets: unknown): unknown {
  const op = al_str(xaAirTermOp(term));
  const args = xaAirTermArgs(term);
  if (al_equal(op, "ret")) {
    return xaAirOptHRetArgsFix(args, valtbl, 0n, nrets, null);
  } else if ((al_equal(op, "tailcall") || al_equal(op, "tailcall.u"))) {
    const cn = (
      (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-sym")))
        ? al_str(xaAirVOpArg1(head(args)))
        : null
    );
    const entry = ((cn === null) ? null : (fnFixMap.get(cn) ?? null));
    if (((!(entry === null)) && (xaListLen(entry) === nrets))) {
      return entry;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Visits every block of one function AND-ing per-slot fix contributions across all exits. Internal
 * terminators (jump/br/switch/null) contribute nothing; unknown exits (tailcall.clo etc.) force all-false.
 */
export function xaAirOptHFnSlotFixVisitBlks(blocks: unknown, b: unknown, nb: unknown, valtbl: unknown, fnFixMap: unknown, nrets: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    if ((acc === null)) {
      return xaAirOptHMkbs(nrets, null, null);
    } else {
      return acc;
    }
  } else {
    const blk = al_vec_ref(blocks, b);
    const term = xaAirBlkTerm(blk);
    const op = ((term === null) ? null : al_str(xaAirTermOp(term)));
    if (((op === null) ||
      al_equal(op, "jump") ||
      al_equal(op, "br") ||
      al_equal(op, "switch") ||
      al_equal(op, "trap"))) {
      return xaAirOptHFnSlotFixVisitBlks(blocks, al_wrap((b + 1n)), nb, valtbl, fnFixMap, nrets, acc);
    } else if ((al_equal(op, "ret") || al_equal(op, "tailcall") || al_equal(op, "tailcall.u"))) {
      const this_ = xaAirOptHRetSlotFix(term, valtbl, fnFixMap, nrets);
      const this2 = ((this_ === null) ? xaAirOptHMkbs(nrets, null, null) : this_);
      const nacc = ((acc === null) ? this2 : xaAirOptHAndBools(acc, this2, null));
      return xaAirOptHFnSlotFixVisitBlks(blocks, al_wrap((b + 1n)), nb, valtbl, fnFixMap, nrets, nacc);
    } else {
      return xaAirOptHMkbs(nrets, null, null);
    }
  }
}

/** Seeds GFP with all-true booleans for every local fn with at least one return. */
/** @unique acc: !map, -> !map */
export function xaAirOptHFnSlotFixInit(funcs: unknown, acc: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((funcs === null)) {
    return acc;
  } else {
    const fn = head(funcs);
    const nrets = xaListLen(xaAirFnRets(fn));
    return xaAirOptHFnSlotFixInit(tail(funcs), ((nrets <= 0n) ? acc : mapPut(acc, xaAirFnName(fn), xaAirOptHMkbs(nrets, true, null))));
  }
}

/** One GFP sweep: recomputes every fn's per-slot fix bool list using `prev-map` for tailcall lookups. */
/** @unique acc: !map */
export function xaAirOptHFnSlotFixIter(funcs: unknown, acc: ReadonlyMap<unknown, unknown>, chg: unknown, prevMap: unknown): unknown {
  if ((funcs === null)) {
    return cons(acc, chg);
  } else {
    const fn = head(funcs);
    const nrets = xaListLen(xaAirFnRets(fn));
    if ((nrets <= 0n)) {
      return xaAirOptHFnSlotFixIter(tail(funcs), acc, chg, prevMap);
    } else {
      const bs = xaAirOptHFnSlotFixVisitBlks(xaAirFnBlocks(fn), 0n, al_len(xaAirFnBlocks(fn)), xaAirFnValtbl(fn), prevMap, nrets, null);
      const name = xaAirFnName(fn);
      const diff = al_bool((!(al_equal((prevMap.get(name) ?? null), bs))));
      return xaAirOptHFnSlotFixIter(tail(funcs), mapPut(acc, name, bs), (al_truthy(chg) ? chg : diff), prevMap);
    }
  }
}

/**
 * Bounded (<=8 sweeps) GFP of `fn-name -> (list bool_0 ...)`; AND across every returning exit so a slot's
 * bool goes from t to nil as soon as any ret returns a non-proven-fix value or any tailcall targets a
 * function whose matching slot is not proven fix.
 */
export function xaAirOptHFnSlotFixFp(funcs: unknown, prev: unknown, iter: unknown, maxi: unknown): unknown {
  if ((iter >= maxi)) {
    return new Map();
  } else {
    const r = xaAirOptHFnSlotFixIter(funcs, new Map(), null, prev);
    if ((!al_truthy(tail(r)))) {
      return head(r);
    } else {
      return xaAirOptHFnSlotFixFp(funcs, head(r), al_wrap((iter + 1n)), maxi);
    }
  }
}

/** Public builder: returns the converged fn-slot-fix-map keyed by local fn name. */
export function xaAirOptHFnSlotFixBuild(funcs: unknown): unknown {
  return xaAirOptHFnSlotFixFp(funcs, xaAirOptHFnSlotFixInit(funcs, new Map()), 0n, 8n);
}

/** Translates per-slot fix booleans into a list of facts lists; only `val`-typed slots get `("fix")` when proven. */
export function xaAirOptHInlineMvSlotFacts(fixBs: unknown, dsts: unknown, acc: unknown): unknown {
  if ((dsts === null)) {
    return reverse(acc);
  } else {
    return xaAirOptHInlineMvSlotFacts((pairp(fixBs) ? tail(fixBs) : null), tail(dsts), cons(
      (
        (pairp(fixBs) && al_truthy(head(fixBs)) && al_equal(al_str(xaAirVDstType(head(dsts))), "val"))
          ? ["fix"]
          : null
      ),
      acc
    ));
  }
}

/**
 * Per-slot facts list for continuation params: scalar calls keep instr facts on the single dst;
 * multi-value calls consult `fn-fix-m` so proven-fix return slots retain their refinement across inlining.
 */
export function xaAirOptHInlinePostSlotFacts(dsts: unknown, calleeName: unknown, fnFixM: unknown, scalarFacts: unknown): unknown {
  if ((dsts === null)) {
    return null;
  } else if ((tail(dsts) === null)) {
    return [scalarFacts];
  } else {
    return xaAirOptHInlineMvSlotFacts((fnFixM.get(calleeName) ?? null), dsts, null);
  }
}

/**
 * Makes one continuation parameter per call result; `per-slot-facts` lists the facts attached to each dst in
 * order. Scalar calls use the instruction's full fact list; multi-value calls use per-slot fix bits from
 * `fn-fix-m` so proven-fix return slots retain their refinement across the inlined boundary.
 */
export function xaAirOptHInlinePostParams(dsts: unknown, perSlotFacts: unknown, acc: unknown): unknown {
  if ((dsts === null)) {
    return reverse(acc);
  } else {
    const d0 = head(dsts);
    const sf = (pairp(perSlotFacts) ? head(perSlotFacts) : null);
    return xaAirOptHInlinePostParams(tail(dsts), (pairp(perSlotFacts) ? tail(perSlotFacts) : null), cons([xaAirVDstName(d0), xaAirVDstType(d0), sf], acc));
  }
}

/**
 * Splices eligible direct calls or splits the caller block around a cloned DAG, enforcing call guards,
 * types and a caller growth budget of 360 for pure callees or 200 for impure ones.
 */
export function xaAirOptHInlineInsts(insts: unknown, i: unknown, n: unknown, callerName: unknown, callerCaps: unknown, candMap: unknown, fnFixM: unknown, curBid: unknown, curBname: unknown, curBparams: unknown, curBattrs: unknown, origNb: unknown, usedNames: unknown, curVt: unknown, cnt: unknown, usedBnames: unknown, bCnt: unknown, nextBid: unknown, retSubst: unknown, added: unknown, blksM: unknown, extraBlksM: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return [
      xaAirListToVec(reverse(acc)),
      curBid,
      curBname,
      curBparams,
      curBattrs,
      usedNames,
      curVt,
      cnt,
      usedBnames,
      bCnt,
      nextBid,
      retSubst,
      added,
      blksM,
      extraBlksM,
      chg
    ];
  } else {
    const orig = al_vec_ref(insts, i);
    const ins = ((al_len(retSubst) === 0n) ? orig : xaAirOptSubstInst(orig, retSubst));
    const subChg = al_bool((!(al_eq(ins, orig))));
    const op = xaAirInstOp(ins);
    const opstr = (stringp(op) ? op : al_str(op));
    const args = xaAirInstArgs(ins);
    const dsts = xaAirInstDsts(ins);
    const attrs = xaAirInstAttrs(ins);
    const callee = (
      (al_equal(opstr, "call") &&
        pairp(args) &&
        al_eq(xaAirVOpTag(head(args)), sym("imm-sym")) &&
        (!(al_truthy(xaAirVHasAttrP(attrs, "noinline")))) &&
        (!(al_truthy(xaAirVHasAttrP(attrs, "ret-guard")))) &&
        (!(al_truthy(xaAirVHasAttrP(attrs, "cap")))) &&
        (!(al_truthy(xaAirVHasAttrP(attrs, "caps")))) &&
        (!(al_truthy(xaAirVHasFactP(xaAirInstFacts(ins), "unique")))) &&
        (!(al_truthy(xaAirOptHInlineDstsUniqueP(dsts, curVt)))))
        ? (() => {
          const cn = al_str(xaAirVOpArg1(head(args)));
          if (al_equal(cn, callerName)) {
            return null;
          } else {
            return (candMap.get(cn) ?? null);
          }
        })()
        : null
    );
    if ((callee === null)) {
      return xaAirOptHInlineInsts(insts, al_wrap((i + 1n)), n, callerName, callerCaps, candMap, fnFixM, curBid, curBname, curBparams, curBattrs, origNb, usedNames, curVt, cnt, usedBnames, bCnt, nextBid, retSubst, added, blksM, extraBlksM, cons(ins, acc), (al_truthy(chg) ? chg : subChg));
    } else {
      const calleeCaps = (() => {
        const c = xaAirFnCaps(callee);
        if (numberp(c)) {
          return c;
        } else {
          return 0n;
        }
      })();
      const cargs = tail(args);
      const cblocks = xaAirFnBlocks(callee);
      const cnb = al_len(cblocks);
      const cblk0 = al_vec_ref(cblocks, 0n);
      const cparams = xaAirBlkParams(cblk0);
      const totCni = (
        (cnb === 1n)
          ? al_len(xaAirBlkInsts(cblk0))
          : xaAirOptHInlineCountInstsBlks(cblocks, 0n, cnb, 0n)
      );
      const nargs = xaListLen(cargs);
      const estRaw = al_wrap((totCni + al_wrap((nargs + al_wrap((xaListLen(dsts) + cnb))))));
      const tinyLeaf = ((calleeCaps === 0n) ? ((totCni <= 20n) ? xaAirOptHFnLeafOnlyP(callee) : null) : null);
      const constBonus = (
        (calleeCaps === 0n)
          ? (
            (nargs >= 4n)
              ? (() => {
                const nc = xaAirOptHInlineConstArgs(cargs, curVt, 0n);
                return (al_bool((nc >= 4n)) && al_bool((al_wrap((nc * 2n)) >= nargs)));
              })()
              : null
          )
          : null
      );
      const estMax = ((al_truthy(tinyLeaf) || al_truthy(constBonus)) ? (estRaw >> 2n) : estRaw);
      const callerBudget = (al_truthy(tinyLeaf) ? 1600n : (al_truthy(constBonus) ? 1200n : ((calleeCaps === 0n) ? 400n : 300n)));
      const canInline = (
        al_truthy(xaAirCapAllowedP(calleeCaps, callerCaps))
          ? (
            (al_wrap((added + estMax)) <= callerBudget)
              ? (
                al_truthy(xaAirOptHInlineArgsMatchP(cargs, cparams, curVt))
                  ? (
                    al_truthy(xaAirOptHInlineDstsMatchP(dsts, xaAirFnRets(callee)))
                      ? xaAirOptHInlineCalleeTcSafeP(cblocks, 0n, cnb, callerName)
                      : null
                  )
                  : null
              )
              : null
          )
          : null
      );
      if ((canInline === null)) {
        return xaAirOptHInlineInsts(insts, al_wrap((i + 1n)), n, callerName, callerCaps, candMap, fnFixM, curBid, curBname, curBparams, curBattrs, origNb, usedNames, curVt, cnt, usedBnames, bCnt, nextBid, retSubst, added, blksM, extraBlksM, cons(ins, acc), (al_truthy(chg) ? chg : subChg));
      } else if ((cnb === 1n)) {
        const cinsts = xaAirBlkInsts(cblk0);
        const cni = al_len(cinsts);
        const retArgs = xaAirTermArgs(xaAirBlkTerm(cblk0));
        const csrc = xaAirInstSrc(ins);
        const isrc = xaDwsInlCtx(csrc, xaAirFnName(callee), [curBid, i, cnt]);
        const bp = xaAirOptHInlineBindParams(cparams, cargs, csrc, usedNames, curVt, cnt, new Map(), acc, 0n);
        const cl = xaAirOptHInlineCloneInsts(cinsts, 0n, cni, isrc, nth(0n, bp), nth(1n, bp), nth(2n, bp), nth(3n, bp), nth(4n, bp));
        const srets = xaAirOptHInlineSubstOps(retArgs, nth(3n, cl), null);
        const br = xaAirOptHInlineBindRets(dsts, srets, csrc, retSubst, nth(4n, cl), 0n);
        const netAdded = al_wrap((al_wrap((cni + al_wrap((nth(5n, bp) + nth(2n, br))))) - 1n));
        return xaAirOptHInlineInsts(insts, al_wrap((i + 1n)), n, callerName, callerCaps, candMap, fnFixM, curBid, curBname, curBparams, curBattrs, origNb, nth(0n, cl), nth(1n, cl), nth(2n, cl), usedBnames, bCnt, nextBid, nth(0n, br), al_wrap((added + netAdded)), blksM, extraBlksM, nth(1n, br), true);
      } else {
        const csrc = xaAirInstSrc(ins);
        const bp = xaAirOptHInlineBindParams(cparams, cargs, csrc, usedNames, curVt, cnt, new Map(), acc, 0n);
        const u1 = nth(0n, bp);
        const vt1 = nth(1n, bp);
        const cnt1 = nth(2n, bp);
        const inlSub1 = nth(3n, bp);
        const preAcc = nth(4n, bp);
        const bpEmit = nth(5n, bp);
        const abn = xaAirOptHInlineAllocBnames(cblocks, 0n, cnb, usedBnames, bCnt, new Map());
        const ub1 = nth(0n, abn);
        const bc1 = nth(1n, abn);
        const bnameMap = nth(2n, abn);
        const postFr = xaAirOptFreshVar((curBname + "_post"), bc1, ub1);
        const postBn = head(postFr);
        const bc2 = tail(postFr);
        const ub2 = mapPut(ub1, postBn, true);
        const cb0Bn = (bnameMap.get(xaAirBlkName(cblk0)) ?? null);
        const preTerm = xaAirMkTerm("jump", [[sym("blk-ref"), cb0Bn, null]], csrc, null);
        const preBlk = xaAirMkBlk(curBid, curBname, curBparams, xaAirListToVec(reverse(preAcc)), preTerm, curBattrs);
        const blksM1 = ((curBid < origNb) ? mapPut(blksM, curBid, preBlk) : blksM);
        const ex1 = ((curBid >= origNb) ? mapPut(extraBlksM, curBid, preBlk) : extraBlksM);
        const crpo = head(xaAirOptBlksRpo(cblocks, xaAirFnBlkidx(callee)));
        const clb = xaAirOptHInlineCloneBlksRpoTc(crpo, cblocks, bnameMap, postBn, xaDwsInlCtx(csrc, xaAirFnName(callee), [curBid, i, cnt]), xaAirFnRets(callee), (
          al_bool((!(xaAirVGetAttr(xaAirInstAttrs(ins), "mv-exact") === null))) &&
          al_bool((xaListLen(dsts) === xaListLen(xaAirFnRets(callee))))
        ), u1, vt1, cnt1, inlSub1, nextBid, ex1);
        const u2 = nth(0n, clb);
        const vt2 = nth(1n, clb);
        const cnt2 = nth(2n, clb);
        const nextBid1 = nth(4n, clb);
        const ex2 = nth(5n, clb);
        const postBid = nextBid1;
        const nextBid2 = al_wrap((postBid + 1n));
        const postParams = xaAirOptHInlinePostParams(dsts, xaAirOptHInlinePostSlotFacts(dsts, xaAirFnName(callee), fnFixM, xaAirInstFacts(ins)), null);
        const netAdded = (() => {
          const raw = al_wrap((totCni + al_wrap((bpEmit + cnb))));
          if ((al_truthy(tinyLeaf) || al_truthy(constBonus))) {
            return (raw >> 2n);
          } else {
            return raw;
          }
        })();
        return xaAirOptHInlineInsts(insts, al_wrap((i + 1n)), n, callerName, callerCaps, candMap, fnFixM, postBid, postBn, postParams, null, origNb, u2, vt2, cnt2, ub2, bc2, nextBid2, retSubst, al_wrap((added + netAdded)), blksM1, ex2, null, true);
      }
    }
  }
}

/** Walks caller blocks in RPO order to inline calls, rewrite terminators with ret-subst, and collect split blocks. */
export function xaAirOptHInlineRpoLoop(rpo: unknown, blocks: unknown, origNb: unknown, callerName: unknown, callerCaps: unknown, candMap: unknown, fnFixM: unknown, usedNames: unknown, curVt: unknown, cnt: unknown, usedBnames: unknown, bCnt: unknown, nextBid: unknown, retSubst: unknown, added: unknown, blksM: unknown, extraBlksM: unknown): unknown {
  if ((rpo === null)) {
    return [retSubst, blksM, extraBlksM, nextBid];
  } else {
    const b = head(rpo);
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const ir = xaAirOptHInlineInsts(insts, 0n, al_len(insts), callerName, callerCaps, candMap, fnFixM, b, xaAirBlkName(blk), xaAirBlkParams(blk), xaAirBlkAttrs(blk), origNb, usedNames, curVt, cnt, usedBnames, bCnt, nextBid, retSubst, added, blksM, extraBlksM, null, null);
    const ninsts = nth(0n, ir);
    const finBid = nth(1n, ir);
    const finBn = nth(2n, ir);
    const finBp = nth(3n, ir);
    const finBa = nth(4n, ir);
    const u1 = nth(5n, ir);
    const vt1 = nth(6n, ir);
    const cnt1 = nth(7n, ir);
    const ub1 = nth(8n, ir);
    const bc1 = nth(9n, ir);
    const nbid1 = nth(10n, ir);
    const rsub1 = nth(11n, ir);
    const add1 = nth(12n, ir);
    const blksM1 = nth(13n, ir);
    const ex1 = nth(14n, ir);
    const ichg = nth(15n, ir);
    const term0 = xaAirBlkTerm(blk);
    const nterm = xaAirOptSubstTerm(term0, rsub1);
    const bchg = (al_truthy(ichg) ? ichg : al_bool((!(al_eq(nterm, term0)))));
    const finBlk = (
      (al_truthy(bchg) || (finBid >= origNb))
        ? xaAirMkBlk(finBid, finBn, finBp, ninsts, nterm, finBa)
        : null
    );
    const nblksM = (((finBid < origNb) && (!(finBlk === null))) ? mapPut(blksM1, finBid, finBlk) : blksM1);
    const nex = ((finBid >= origNb) ? mapPut(ex1, finBid, finBlk) : ex1);
    return xaAirOptHInlineRpoLoop(tail(rpo), blocks, origNb, callerName, callerCaps, candMap, fnFixM, u1, vt1, cnt1, ub1, bc1, nbid1, rsub1, add1, nblksM, nex);
  }
}

/** Converts a block vector into a reversed list for O(N) appending of newly cloned inline blocks. */
export function xaAirOptVecToRevList(v: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    return xaAirOptVecToRevList(v, al_wrap((i + 1n)), n, cons(al_vec_ref(v, i), acc));
  }
}

/** Appends newly cloned callee and continuation blocks in ID order onto the caller's block vector. */
export function xaAirOptHInlineAppendExtra(b: unknown, endB: unknown, extraBlksM: unknown, acc: unknown): unknown {
  if ((b >= endB)) {
    return xaAirListToVec(reverse(acc));
  } else {
    return xaAirOptHInlineAppendExtra(al_wrap((b + 1n)), endB, extraBlksM, cons((extraBlksM.get(b) ?? null), acc));
  }
}

/** Runs bounded leaf and small-DAG AIR-H inlining on one caller function and rebuilds metadata if modified. */
export function xaAirOptHInlineFn(fn: unknown, candMap: unknown, fnFixM: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  if (((nb <= 0n) ||
    al_truthy(xaAirOptHInlinePinnedP(fn)) ||
    (!(al_truthy(xaAirOptHInlineHasSiteP(blocks, 0n, nb, candMap, xaAirFnName(fn))))))) {
    return fn;
  } else {
    const valtbl = (() => {
      const v = xaAirFnValtbl(fn);
      if (mapp(v)) {
        return v;
      } else {
        return new Map();
      }
    })();
    const usedNames = valtbl;
    const usedBnames = xaAirOptHInlineSeedBnames(blocks, 0n, nb, new Map());
    const callerCaps = (() => {
      const c = xaAirFnCaps(fn);
      if (numberp(c)) {
        return c;
      } else {
        return 0n;
      }
    })();
    const rpo = ((nb === 1n) ? [0n] : head(xaAirOptBlksRpo(blocks, xaAirFnBlkidx(fn))));
    const rr = xaAirOptHInlineRpoLoop(rpo, blocks, nb, xaAirFnName(fn), callerCaps, candMap, fnFixM, usedNames, valtbl, 0n, usedBnames, 0n, nb, new Map(), 0n, new Map(), new Map());
    const retSubst = nth(0n, rr);
    const blksM = nth(1n, rr);
    const extraBlksM = nth(2n, rr);
    const endBid = nth(3n, rr);
    if (((al_len(blksM) === 0n) && (al_len(extraBlksM) === 0n) && (al_len(retSubst) === 0n))) {
      return fn;
    } else {
      const blks0 = ((al_len(blksM) === 0n) ? blocks : xaAirOptHMergeBlks(blocks, 0n, nb, blksM, null));
      const blks1 = (
        (al_len(extraBlksM) === 0n)
          ? blks0
          : xaAirOptHInlineAppendExtra(nb, endBid, extraBlksM, xaAirOptVecToRevList(blks0, 0n, al_len(blks0), null))
      );
      const blks2 = (
        (al_len(retSubst) === 0n)
          ? blks1
          : xaAirOptApplySubstBlks(blks1, 0n, al_len(blks1), retSubst, null)
      );
      return xaAirOptRebuildFn(((al_len(retSubst) === 0n) ? fn : xaDwsHSubstLocals(fn, retSubst)), blks2);
    }
  }
}

/** Applies AIR-H inlining to every function in a module's function list, preserving list identity when unchanged. */
export function xaAirOptHInlineFnsLoop(fns: unknown, orig: unknown, candMap: unknown, fnFixM: unknown, acc: unknown, chg: unknown): unknown {
  if ((fns === null)) {
    if (al_truthy(chg)) {
      return reverse(acc);
    } else {
      return orig;
    }
  } else {
    const fn = head(fns);
    const nfn = xaAirOptHInlineFn(fn, candMap, fnFixM);
    return xaAirOptHInlineFnsLoop(tail(fns), orig, candMap, fnFixM, cons(nfn, acc), (al_truthy(chg) ? chg : al_bool((!(al_eq(nfn, fn))))));
  }
}

/** Linear scan over one block's instructions for a direct `call` or `call.u` opcode. */
export function xaAirOptHFnInstsHaveCallP(insts: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else if (al_truthy((() => {
    const op = al_str(xaAirInstOp(al_vec_ref(insts, i)));
    return (al_equal(op, "call") || al_equal(op, "call.u"));
  })())) {
    return true;
  } else {
    return xaAirOptHFnInstsHaveCallP(insts, al_wrap((i + 1n)), n);
  }
}

/** True when one block's instruction stream or terminator contains a `call`/`call.u`/`tailcall`/`tailcall.u` site. */
export function xaAirOptHFnBlkHasCallSiteP(blk: unknown): unknown {
  const term = xaAirBlkTerm(blk);
  if (((!(term === null)) &&
    al_truthy((() => {
      const top = al_str(xaAirTermOp(term));
      return (al_equal(top, "tailcall") || al_equal(top, "tailcall.u"));
    })()))) {
    return true;
  } else {
    const insts = xaAirBlkInsts(blk);
    return xaAirOptHFnInstsHaveCallP(insts, 0n, al_len(insts));
  }
}

/** Tail-recursive block loop backing `xa-air-opt-h-fn-leaf-only-p`. */
export function xaAirOptHFnLeafOnlyBlks(blocks: unknown, b: unknown, nb: unknown): unknown {
  if ((b >= nb)) {
    return true;
  } else if (al_truthy(xaAirOptHFnBlkHasCallSiteP(al_vec_ref(blocks, b)))) {
    return null;
  } else {
    return xaAirOptHFnLeafOnlyBlks(blocks, al_wrap((b + 1n)), nb);
  }
}

/**
 * True when a callee is a leaf: no `call`/`call.u` insts and no `tailcall`/`tailcall.u` terminators.
 * Required by `xa-air-opt-h-tc-devirt-ok-p`: rewriting a caller's `(tailcall callee ...)` into
 * `(call callee ...) + (ret result)` is only sound when callee cannot reach back into the caller
 * (preserving mutual tail recursion such as `even-p` <-> `odd-p` after the W6A fast-path / cold
 * -slow-path extension relaxed `xa-air-opt-h-inline-term-ok-p` to accept non-self tailcalls).
 */
export function xaAirOptHFnLeafOnlyP(fn: unknown): unknown {
  return xaAirOptHFnLeafOnlyBlks(xaAirFnBlocks(fn), 0n, al_len(xaAirFnBlocks(fn)));
}

/**
 * True when `callee` is a pure/ffi, non-forbidden acyclic LEAF callee (1..4 returns) whose tailcall may be
 * devirtualized into `call` + `ret` so the inliner can splice it. Callsite still requires `(null attrs)` for guards.
 */
export function xaAirOptHTcDevirtOkP(callee: unknown, callerCaps: unknown): unknown {
  return (
    (!(callee === null))
      ? (
        (!al_truthy(xaAirOptHInlineFnForbiddenAttrP(callee)))
          ? (
            al_truthy((() => {
              const cc = (() => {
                const c = xaAirFnCaps(callee);
                if (numberp(c)) {
                  return c;
                } else {
                  return 0n;
                }
              })();
              return (((cc === 0n) || (cc === 512n)) ? xaAirCapAllowedP(cc, callerCaps) : null);
            })())
              ? (
                al_truthy((() => {
                  const nr = xaListLen(xaAirFnRets(callee));
                  return (al_bool((nr >= 1n)) && al_bool((nr <= 4n)));
                })())
                  ? xaAirOptHFnLeafOnlyP(callee)
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
}

/** Allocates fresh `tcd_N` destinations and `(var tcd_N)` operands matching `rets` for tailcall devirtualization. */
// local
function xaAirOptHTcDevirtDsts(rets: unknown, usedNames: unknown, cnt: unknown, dstsAcc: unknown, varsAcc: unknown): unknown {
  if ((rets === null)) {
    return [reverse(dstsAcc), reverse(varsAcc), usedNames, cnt];
  } else {
    const fr = xaAirOptFreshVar("tcd_", cnt, usedNames);
    const nm = head(fr);
    return xaAirOptHTcDevirtDsts(tail(rets), mapPut(usedNames, nm, true), tail(fr), cons([nm, head(rets), null], dstsAcc), cons([sym("var"), nm], varsAcc));
  }
}

/**
 * Rewrites one eligible `(tailcall (sym <leaf>) args...)` (1..4 exact-matching returns) into a trailing `call`
 * (carrying `(attr mv-exact t)` for 2..4 returns) plus `(ret tcd_0 ...)`. Returns `(blk used-names cnt)`.
 */
export function xaAirOptHTcDevirtBlk(blk: unknown, callerName: unknown, callerCaps: unknown, callerRets: unknown, candMap: unknown, usedNames: unknown, cnt: unknown): unknown {
  const term = xaAirBlkTerm(blk);
  if ((term === null)) {
    return [blk, usedNames, cnt];
  } else {
    const opstr = al_str(xaAirTermOp(term));
    const isTc = (al_equal(opstr, "tailcall") || al_equal(opstr, "tailcall.u"));
    const targs = (al_truthy(isTc) ? xaAirTermArgs(term) : null);
    const first = (pairp(targs) ? head(targs) : null);
    const cnm = (
      (al_truthy(isTc) && (!(first === null)) && al_eq(xaAirVOpTag(first), sym("imm-sym")))
        ? al_str(xaAirVOpArg1(first))
        : null
    );
    const callee = (((cnm === null) || al_equal(cnm, callerName)) ? null : (candMap.get(cnm) ?? null));
    const nr = xaListLen(callerRets);
    const ok = (
      (!(callee === null))
        ? (
          (xaAirTermAttrs(term) === null)
            ? (
              al_truthy(xaAirOptHTcDevirtOkP(callee, callerCaps))
                ? (al_bool((nr >= 1n)) && (al_bool((nr <= 4n)) && al_equal(callerRets, xaAirFnRets(callee))))
                : null
            )
            : null
        )
        : null
    );
    if ((!al_truthy(ok))) {
      return [blk, usedNames, cnt];
    } else {
      const tsrc = xaAirTermSrc(term);
      const dr = xaAirOptHTcDevirtDsts(callerRets, usedNames, cnt, null, null);
      const cattrs = ((nr >= 2n) ? [["mv-exact", true]] : null);
      const callIns = xaAirMkInst(nth(0n, dr), "call", targs, null, tsrc, cattrs);
      const oldInsts = xaAirBlkInsts(blk);
      const newInsts = xaAirListToVec(reverse(cons(callIns, xaAirOptVecToRevList(oldInsts, 0n, al_len(oldInsts), null))));
      const newTerm = xaAirMkTerm("ret", nth(1n, dr), tsrc, null);
      const newBlk = xaAirMkBlk(
        xaAirBlkId(blk),
        xaAirBlkName(blk),
        xaAirBlkParams(blk),
        newInsts,
        newTerm,
        xaAirBlkAttrs(blk)
      );
      return [newBlk, nth(2n, dr), nth(3n, dr)];
    }
  }
}

/** Walk every block of `fn` running `xa-air-opt-h-tc-devirt-blk`; if any changed, rebuild the function. */
export function xaAirOptHTcDevirtFnLoop(blocks: unknown, i: unknown, n: unknown, callerName: unknown, callerCaps: unknown, callerRets: unknown, candMap: unknown, usedNames: unknown, cnt: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    return [xaAirListToVec(reverse(acc)), chg];
  } else {
    const blk = al_vec_ref(blocks, i);
    const dr = xaAirOptHTcDevirtBlk(blk, callerName, callerCaps, callerRets, candMap, usedNames, cnt);
    const nb = nth(0n, dr);
    return xaAirOptHTcDevirtFnLoop(blocks, al_wrap((i + 1n)), n, callerName, callerCaps, callerRets, candMap, nth(1n, dr), nth(2n, dr), cons(nb, acc), (al_truthy(chg) ? chg : al_bool((!(al_eq(nb, blk))))));
  }
}

/** Apply the tailcall-to-call+ret devirtualization across one caller's blocks and rebuild metadata if changed. */
export function xaAirOptHTcDevirtFn(fn: unknown, candMap: unknown): unknown {
  if ((al_truthy(xaAirOptHInlinePinnedP(fn)) ||
    al_truthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "var-results")))) {
    return fn;
  } else {
    const blocks = xaAirFnBlocks(fn);
    const nb = al_len(blocks);
    const cc = (() => {
      const c = xaAirFnCaps(fn);
      if (numberp(c)) {
        return c;
      } else {
        return 0n;
      }
    })();
    const used = (() => {
      const v = xaAirFnValtbl(fn);
      if (mapp(v)) {
        return v;
      } else {
        return new Map();
      }
    })();
    const dr = xaAirOptHTcDevirtFnLoop(blocks, 0n, nb, xaAirFnName(fn), cc, xaAirFnRets(fn), candMap, used, 0n, null, null);
    if ((nth(1n, dr) === null)) {
      return fn;
    } else {
      return xaAirOptRebuildFn(fn, nth(0n, dr));
    }
  }
}

/** Devirt every function in the module list before the main inliner runs, preserving list identity when unchanged. */
export function xaAirOptHTcDevirtFnsLoop(fns: unknown, orig: unknown, candMap: unknown, acc: unknown, chg: unknown): unknown {
  if ((fns === null)) {
    if (al_truthy(chg)) {
      return reverse(acc);
    } else {
      return orig;
    }
  } else {
    const fn = head(fns);
    const nfn = xaAirOptHTcDevirtFn(fn, candMap);
    return xaAirOptHTcDevirtFnsLoop(tail(fns), orig, candMap, cons(nfn, acc), (al_truthy(chg) ? chg : al_bool((!(al_eq(nfn, fn))))));
  }
}

/** At -O2 (`loop-opt`), fold + simplify single-pred block params/merges on changed functions. */
// local
function xaAirOptHInlineFoldOne(fn: unknown): unknown {
  const f1 = xaAirOptHFnWithLiterals(fn, null);
  const bs = xaAirFnBlocks(f1);
  const nb = al_len(bs);
  if (((nb <= 1n) || al_truthy(xaAirOptHasHandlerP(bs, 0n, nb)))) {
    return f1;
  } else {
    const sc = xaAirOptLSimpCfgCore(bs, bs, xaAirFnBlkidx(f1), xaAirFnValtbl(f1), null, null, true);
    if ((nth(2n, sc) === null)) {
      return f1;
    } else {
      return xaAirOptHFnWithLiterals(xaAirOptRebuildFnBi(f1, nth(0n, sc), nth(1n, sc)), null);
    }
  }
}

// local
function xaAirOptHInlineFoldO2(old: unknown, new_: unknown, acc: unknown, chg: unknown): unknown {
  if (((old === null) || (new_ === null))) {
    if (al_truthy(chg)) {
      return reverse(acc);
    } else {
      return null;
    }
  } else {
    const f0 = head(old);
    const f1 = head(new_);
    const nf = (((!(al_eq(f0, f1))) && al_truthy(xaAirIpaLoopOptP(f1))) ? xaAirOptHInlineFoldOne(f1) : f1);
    return xaAirOptHInlineFoldO2(tail(old), tail(new_), cons(nf, acc), (al_truthy(chg) ? chg : al_bool((!(al_eq(nf, f1))))));
  }
}

/** Bounded multi-pass AIR-H local inlining loop (2 passes at -O1, up to 4 with inter-pass fold at -O2). */
// local
function xaAirOptHInlinePassLoop(funcs: unknown, dataKinds: unknown, retsMap: unknown, candMap: unknown, rem: unknown): unknown {
  if (((rem <= 0n) || (al_len(candMap) === 0n))) {
    return funcs;
  } else {
    const devirtFns = xaAirOptParTcDevirtFns(funcs, funcs, candMap);
    const candMap2 = (
      al_eq(devirtFns, funcs)
        ? candMap
        : xaAirOptHInlineUpdateCands(funcs, devirtFns, dataKinds, retsMap, candMap)
    );
    const fixM = (
      al_truthy(xaAirOptHMvCandsP(mapKeys(candMap2), candMap2))
        ? xaAirOptHFnSlotFixBuild(xaAirOptHFilterMvFns(devirtFns, null))
        : new Map()
    );
    const pass1 = xaAirOptHInlineFnsLoop(devirtFns, devirtFns, candMap2, fixM, null, null);
    if ((al_eq(pass1, devirtFns) || (rem <= 1n))) {
      return pass1;
    } else {
      const p1f0 = xaAirOptHInlineFoldO2(devirtFns, pass1, null, null);
      const pass1b = ((p1f0 === null) ? pass1 : p1f0);
      const candNext = xaAirOptHInlineUpdateCands(devirtFns, pass1b, dataKinds, retsMap, candMap2);
      return xaAirOptHInlinePassLoop(pass1b, dataKinds, retsMap, candNext, al_wrap((rem - 1n)));
    }
  }
}

export function xaAirOptHInlineLocalFns(funcs: unknown, dataKinds: unknown): unknown {
  const retsMap = xaAirOptHInlineBuildRetsMap(funcs, new Map());
  const candMap = xaAirOptHInlineBuildCandsLoop(funcs, dataKinds, retsMap, new Map());
  return xaAirOptHInlinePassLoop(funcs, dataKinds, retsMap, candMap, (al_truthy(xaAirOptParAnyLoopOptP(funcs)) ? 4n : 2n));
}

/** Resolve a statically made closure through the caller's SSA table, without following phi or mutable loads. */
export function xaAirOptHKnownCloOrigin(opnd: unknown, caller: unknown): unknown {
  if ((!(al_eq(xaAirVOpTag(opnd), sym("var"))))) {
    return null;
  } else {
    const ve = (xaAirFnValtbl(caller).get(xaAirVOpArg1(opnd)) ?? null);
    if (((ve === null) || (!(al_equal(nth(5n, ve), "h.clo.new"))))) {
      return null;
    } else {
      return al_vec_ref(xaAirBlkInsts(al_vec_ref(xaAirFnBlocks(caller), nth(3n, ve))), nth(4n, ve));
    }
  }
}

/** Recognize the fixed-arity, capture-free, scalar closure ABI that is interchangeable with a direct call. */
export function xaAirOptHKnownCloCall(args: unknown, caller: unknown, targets: unknown): unknown {
  const origin = xaAirOptHKnownCloOrigin(head(args), caller);
  const ca = ((origin === null) ? null : xaAirInstArgs(origin));
  if (((ca === null) || pairp(tail(ca)))) {
    return null;
  } else {
    const callee = (targets.get(xaAirVCalleeName(ca)) ?? null);
    if (((!(callee === null)) &&
      al_truthy(xaAirOptHInlineArgsMatchP(tail(args), xaAirFnParams(callee), xaAirFnValtbl(caller))))) {
      return cons(head(ca), tail(args));
    } else {
      return null;
    }
  }
}

/** Keep only semantic-free dynamic call attributes; never bypass an explicit noinline or effect override. */
export function xaAirOptHKnownCloAttrsP(attrs: unknown): unknown {
  return (
    al_bool((attrs === null)) ||
    (
      al_bool((tail(attrs) === null)) &&
      (
        pairp(head(attrs)) &&
        (al_equal(head(head(attrs)), "pure") || al_equal(head(attrs), ["cap", "dyn"]))
      )
    )
  );
}

/** Scan only instructions which might call a closure, avoiding operand/destination loads on other ops. */
export function xaAirOptHKnownCloInst(ins: unknown, caller: unknown, targets: unknown): unknown {
  const op = xaAirInstOp(ins);
  if ((al_equal(op, "call.clo") ||
    (al_equal(op, "call.rt") && al_equal(xaAirVCalleeName(xaAirInstArgs(ins)), "rt_b_funcall")))) {
    const args = xaAirInstArgs(ins);
    const dsts = xaAirInstDsts(ins);
    const cargs = (al_equal(op, "call.clo") ? args : tail(args));
    if ((pairp(cargs) &&
      pairp(dsts) &&
      (tail(dsts) === null) &&
      al_equal(xaAirVDstType(head(dsts)), "val") &&
      al_truthy(xaAirOptHKnownCloAttrsP(xaAirInstAttrs(ins))))) {
      const direct = xaAirOptHKnownCloCall(cargs, caller, targets);
      if ((direct === null)) {
        return ins;
      } else {
        return xaAirMkInst(dsts, "call", direct, xaAirInstFacts(ins), xaAirInstSrc(ins), null);
      }
    } else {
      return ins;
    }
  } else {
    return ins;
  }
}

/** A scalar closure target already clears the MV marker. Keep actual type guards and their error order. */
export function xaAirOptHKnownCloTerm(term: unknown, caller: unknown, targets: unknown): unknown {
  if (((!(term === null)) && al_equal(xaAirTermOp(term), "tailcall.clo"))) {
    const attrs = xaAirTermAttrs(term);
    const guard = xaAirVGetAttr(attrs, "ret-guard");
    const rest = ((pairp(head(attrs)) && al_equal(head(head(attrs)), "ret-guard")) ? tail(attrs) : attrs);
    const direct = (
      al_truthy(xaAirOptHKnownCloAttrsP(rest))
        ? xaAirOptHKnownCloCall(xaAirTermArgs(term), caller, targets)
        : null
    );
    if ((direct === null)) {
      return term;
    } else {
      return xaAirMkTerm(
        "tailcall",
        direct,
        xaAirTermSrc(term),
        (((guard === null) || al_equal(tail(guard), "any")) ? null : [["ret-guard", tail(guard)]])
      );
    }
  } else {
    return term;
  }
}

/** Rewrite known closure dispatches in one block; preserve the original vector on no change. */
export function xaAirOptHKnownCloInsts(insts: unknown, i: unknown, n: unknown, caller: unknown, targets: unknown, acc: unknown, changed: unknown): unknown {
  if ((i >= n)) {
    if (al_truthy(changed)) {
      return xaAirListToVec(reverse(acc));
    } else {
      return insts;
    }
  } else {
    const ins = al_vec_ref(insts, i);
    const next = xaAirOptHKnownCloInst(ins, caller, targets);
    return xaAirOptHKnownCloInsts(insts, al_wrap((i + 1n)), n, caller, targets, cons(next, acc), (al_truthy(changed) ? changed : al_bool((!(al_eq(ins, next))))));
  }
}

/** Find a local scalar tail target whose ABI already clears the multiple-value marker. */
export function xaAirOptHScalarTailTarget(term: unknown, targets: unknown): unknown {
  const op = xaAirTermOp(term);
  if ((al_equal(op, "tailcall") || al_equal(op, "tailcall.u"))) {
    return (targets.get(xaAirVCalleeName(xaAirTermArgs(term))) ?? null);
  } else {
    return null;
  }
}

/** Drop only the truncation-only guard on a fixed scalar target; preserve all real type guards. */
export function xaAirOptHScalarTailTerm(term: unknown, targets: unknown): unknown {
  if (((!(term === null)) &&
    al_equal(xaAirTermAttrs(term), [["ret-guard", "any"]]) &&
    al_truthy(xaAirOptHScalarTailTarget(term, targets)))) {
    return xaAirMkTerm(xaAirTermOp(term), xaAirTermArgs(term), xaAirTermSrc(term), null);
  } else {
    return term;
  }
}

/** Collect only changed blocks so a function with no specialized calls needs no metadata rebuild. */
export function xaAirOptHKnownCloBlks(blocks: unknown, b: unknown, nb: unknown, caller: unknown, targets: unknown, changes: unknown): unknown {
  if ((b >= nb)) {
    return changes;
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const term = xaAirBlkTerm(blk);
    const i1 = xaAirOptHKnownCloInsts(insts, 0n, al_len(insts), caller, targets, null, null);
    const t1 = xaAirOptHScalarTailTerm(xaAirOptHKnownCloTerm(term, caller, targets), targets);
    return xaAirOptHKnownCloBlks(blocks, al_wrap((b + 1n)), nb, caller, targets, (
      (al_eq(insts, i1) && al_eq(term, t1))
        ? changes
        : mapPut(changes, b, xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), i1, t1, xaAirBlkAttrs(blk)))
    ));
  }
}

/** Drop an unused known static closure. M4b materializes it as an address, not a heap allocation. */
export function xaAirOptHKnownCloDeadP(ins: unknown, uses: unknown, targets: unknown): unknown {
  return (
    al_equal(xaAirInstOp(ins), "h.clo.new")
      ? (
        (tail(xaAirInstArgs(ins)) === null)
          ? (
            targets.has(xaAirVCalleeName(xaAirInstArgs(ins)))
              ? xaAirOptAllDstsUnusedP(xaAirInstDsts(ins), uses)
              : null
          )
          : null
      )
      : null
  );
}

/** Keep every live closure and all potentially allocating captured closures in the rebuilt block. */
export function xaAirOptHKnownCloLiveInsts(insts: unknown, i: unknown, n: unknown, uses: unknown, targets: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const ins = al_vec_ref(insts, i);
    return xaAirOptHKnownCloLiveInsts(insts, al_wrap((i + 1n)), n, uses, targets, (al_truthy(xaAirOptHKnownCloDeadP(ins, uses, targets)) ? acc : cons(ins, acc)));
  }
}

/** Remove now-unused static closure materializations only after counting uses across the whole rewritten CFG. */
export function xaAirOptHKnownCloLiveBlks(blocks: unknown, b: unknown, nb: unknown, uses: unknown, targets: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const next = xaAirOptHKnownCloLiveInsts(insts, 0n, al_len(insts), uses, targets, null);
    return xaAirOptHKnownCloLiveBlks(blocks, al_wrap((b + 1n)), nb, uses, targets, cons(
      xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), next, xaAirBlkTerm(blk), xaAirBlkAttrs(blk)),
      acc
    ));
  }
}

/** Keep the original function when dispatch cannot be made direct. */
export function xaAirOptHKnownCloFn(fn: unknown, targets: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  const changes = xaAirOptHKnownCloBlks(blocks, 0n, nb, fn, targets, new Map());
  if ((al_len(changes) === 0n)) {
    return fn;
  } else {
    const rewritten = xaAirOptHMergeBlks(blocks, 0n, nb, changes, null);
    const uses = xaAirOptCountUsesBlks(rewritten, 0n, nb, new Map());
    return xaAirOptRebuildFn(fn, xaAirOptHKnownCloLiveBlks(rewritten, 0n, nb, uses, targets, null));
  }
}

/** Index closure targets as well as non-variadic scalar direct callees in the current namespace. */
export function xaAirOptHKnownCloTargets(funcs: unknown, targets: unknown): unknown {
  if ((funcs === null)) {
    return targets;
  } else {
    const fn = head(funcs);
    const rets = xaAirFnRets(fn);
    return xaAirOptHKnownCloTargets(tail(funcs), (
      (al_equal(rets, ["val"]) &&
        al_equal(xaAirFnCaps(fn), 0n) &&
        (!al_truthy(xaAirOptHInlineFnForbiddenAttrP(fn))))
        ? mapPut(targets, xaAirFnName(fn), fn)
        : targets
    ));
  }
}

/** Apply static dispatch before inlining so newly direct calls can also be spliced. */
export function xaAirOptHKnownCloFns(funcs: unknown, targets: unknown, acc: unknown): unknown {
  if ((funcs === null)) {
    return reverse(acc);
  } else {
    return xaAirOptHKnownCloFns(tail(funcs), targets, cons(xaAirOptHKnownCloFn(head(funcs), targets), acc));
  }
}

/** Specialize static closures among local AIR-H definitions. */
export function xaAirOptHKnownCloLocal(funcs: unknown): unknown {
  const targets = xaAirOptHKnownCloTargets(funcs, new Map());
  if ((al_len(targets) === 0n)) {
    return funcs;
  } else {
    return xaAirOptParKnownCloFns(funcs, targets);
  }
}

/** Collects 2..4-return multi-value inline candidates for the post-IPA-ret-SROA inlining round. */
// local
function xaAirOptHInlineMvCands(fns: unknown, dataKinds: unknown, retsMap: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return acc;
  } else {
    const fn = head(fns);
    const nr = xaListLen(xaAirFnRets(fn));
    const blks = xaAirFnBlocks(fn);
    const ok = (
      (nr >= 2n)
        ? (
          (nr <= 4n)
            ? (
              al_truthy(xaAirOptHInlineCalleeOkP(fn, dataKinds))
                ? xaAirOptHInlineTcRetsMatchP(blks, 0n, al_len(blks), xaAirFnRets(fn), retsMap)
                : null
            )
            : null
        )
        : null
    );
    return xaAirOptHInlineMvCands(tail(fns), dataKinds, retsMap, (al_truthy(ok) ? mapPut(acc, xaAirFnName(fn), fn) : acc));
  }
}

/**
 * Post-IPA-ret-SROA `-O2` pass: inlines newly created/eligible 2..4-return multi-value helpers before ABI promotion,
 * under `keep-frames` (a ret-SROA clone calling its recursive owner must keep that frame in runtime backtraces).
 */
// local
function xaAirOptHInlineMvPostFns(funcs: unknown, dataKinds: unknown): unknown {
  if ((!al_truthy(xaAirOptParAnyLoopOptP(funcs)))) {
    return funcs;
  } else {
    const dk = mapPut(dataKinds, sym("keep-frames"), true);
    const retsMap = xaAirOptHInlineBuildRetsMap(funcs, new Map());
    const candMap = xaAirOptHInlineMvCands(funcs, dk, retsMap, new Map());
    if ((al_len(candMap) === 0n)) {
      return funcs;
    } else {
      return xaAirOptHInlinePassLoop(funcs, dk, retsMap, candMap, 2n);
    }
  }
}

/**
 * Specialize known scalar calls, local closures, IPA HOFs, inlining, IPA return-value SROA, post-SROA MV inlining,
 * and W13-B ABI promotion (x86-64 `-O2` M4b path; may clone non-tail direct calls).
 */
export function xaAirOptHInlineM4bFns(funcs: unknown, dataKinds: unknown): unknown {
  return xaAirIpaPlistMod(
    xaAirOptHMvStampFnsDk(
      xaAirW13bPromoteMod(
        xaAirOptHInlineMvPostFns(xaAirIpaRetSroa(
          xaAirOptHInlineLeafLoopsFns(
            xaAirIpaSpecFixnum(xaAirOptHInlineLocalFns(xaAirIpaSpecHof(xaAirSroaCloFns(xaAirOptHKnownCloLocal(funcs), dataKinds), dataKinds), dataKinds)),
            dataKinds
          ),
          dataKinds
        ), dataKinds),
        dataKinds
      ),
      dataKinds
    ),
    dataKinds
  );
}

/** True when any function in `fns` carries the `wasm-compact` attribute. */
// local
function xaAirOptHAnyCompactP(fns: unknown): unknown {
  if ((fns === null)) {
    return null;
  } else if (al_truthy(xaAirVHasAttrP(xaAirFnAttrs(head(fns)), "wasm-compact"))) {
    return true;
  } else {
    return xaAirOptHAnyCompactP(tail(fns));
  }
}

/** Public AIR-H module inline entry (`keep-frames` preserves non-tail backtrace frames; `--wasm-compact` skips bloat). */
export function xaAirOptHInlineMod(hmod: unknown): unknown {
  if ((!(pairp(hmod) && al_eq(head(hmod), sym("air-mod"))))) {
    return hmod;
  } else {
    const funcs = xaAirModFuncs(hmod);
    const compactP = xaAirOptHAnyCompactP(funcs);
    const dataKinds = mapPut(xaAirOptHInlineBuildDataKinds(xaAirModData(hmod), new Map()), sym("keep-frames"), true);
    const nfuns = (
      al_truthy(compactP)
        ? xaAirOptHMvStampFnsDk(xaAirSroaCloFns(funcs, dataKinds), dataKinds)
        : xaAirIpaPlistMod(
          xaAirOptHMvStampFnsDk(
            xaAirW13bPromoteMod(
              xaAirOptHInlineMvPostFns(xaAirIpaRetSroa(
                xaAirOptHInlineLeafLoopsFns(
                  xaAirIpaSpecFixnum(xaAirOptHInlineLocalFns(xaAirIpaSpecHof(xaAirSroaCloFns(funcs, dataKinds), dataKinds), dataKinds)),
                  dataKinds
                ),
                dataKinds
              ), dataKinds),
              dataKinds
            ),
            dataKinds
          ),
          dataKinds
        )
    );
    if (al_eq(nfuns, funcs)) {
      return hmod;
    } else {
      return xaAirMkMod(xaAirModName(hmod), xaAirModData(hmod), nfuns, xaAirModAttrs(hmod));
    }
  }
}

/**
 * Public AIR-H Entry Points
 * Maps each non-entry empty passthrough block's name to its jump target, the index that drives
 * passthrough-only threading of empty join wrappers (such as `els_1 -> jump ifj_3`).
 */
export function xaAirOptHBuildPtMap(blocks: unknown, b: unknown, nb: unknown, ptM: unknown): unknown {
  if ((b >= nb)) {
    return ptM;
  } else {
    const blk = al_vec_ref(blocks, b);
    const pt = ((b === 0n) ? null : xaAirOptLPassthruTarget(blk));
    return xaAirOptHBuildPtMap(blocks, al_wrap((b + 1n)), nb, ((pt === null) ? ptM : mapPut(ptM, xaAirBlkName(blk), pt)));
  }
}

/**
 * Eliminates trivial empty passthrough blocks in AIR-H before fact narrowing and GVN, so empty join
 * wrappers do not destroy branch facts or GVN availability across short-circuit `(and ...)` / `(or ...)` paths.
 */
export function xaAirOptHPassthruCore(blocks: unknown): unknown {
  const nb = al_len(blocks);
  const ptM = xaAirOptHBuildPtMap(blocks, 0n, nb, new Map());
  if ((al_len(ptM) === 0n)) {
    return cons(blocks, null);
  } else {
    return xaAirOptLThreadBlksOpt(blocks, 0n, nb, ptM, new Map(), true, null, null);
  }
}

/** Registers newly appended PRE edge-split blocks into `blkidx` without scanning unchanged blocks. */
export function xaAirOptHPreBlkidx(blocks: unknown, i: unknown, nb: unknown, blkidx: unknown): unknown {
  if ((i >= nb)) {
    return blkidx;
  } else {
    return xaAirOptHPreBlkidx(blocks, al_wrap((i + 1n)), nb, mapPut(blkidx, xaAirBlkName(al_vec_ref(blocks, i)), i));
  }
}

/**
 * Runs the full AIR-H optimization pipeline on a single function (passthrough cleanup, fact narrowing,
 * GVN + jump threading, read-only PRE on threaded joins, constant folding, pruning, DCE, and iterative
 * refolding over any CFG whose joins lost predecessors until no further branch folds).
 */
export function xaAirOptHFnWithLiterals(fn: unknown, literals: unknown): unknown {
  const blocks0 = xaAirFnBlocks(fn);
  const blkidx0 = xaAirFnBlkidx(fn);
  const valtbl0 = xaAirFnValtbl(fn);
  const mvM = xaAirOptHMvMapOf(fn, literals);
  const pt = xaAirOptHPassthruCore(blocks0);
  const fr = xaAirOptHFactsWithRpoMv(head(pt), blkidx0, mvM);
  const rr0 = nth(2n, fr);
  const nbh = al_len(nth(0n, fr));
  const hasHnd = ((nbh <= 1n) ? null : xaAirOptHasHandlerP(nth(0n, fr), 0n, nbh));
  const gv = xaAirOptGvnJt(nth(0n, fr), blkidx0, rr0, true, valtbl0, hasHnd, true);
  const pre = (
    al_truthy(nth(2n, gv))
      ? xaAirOptHPreAfterJt(nth(0n, gv), blkidx0, valtbl0, hasHnd)
      : cons(nth(0n, gv), null)
  );
  const preChg = tail(pre);
  const preBlks = head(pre);
  const blkidx1 = (
    (al_truthy(preChg) && (al_len(preBlks) > nbh))
      ? xaAirOptHPreBlkidx(preBlks, nbh, al_len(preBlks), blkidx0)
      : blkidx0
  );
  const gvRr = (al_truthy(preChg) ? null : nth(3n, gv));
  const cr = xaAirOptHCfoldWithRpo(preBlks, blkidx1, ((gvRr === null) ? null : head(gvRr)), literals);
  const pr = xaAirOptPruneUnreachableWithRpo(
    head(cr),
    blkidx1,
    ((al_truthy(preChg) || al_truthy(tail(cr))) ? null : gvRr)
  );
  const hasHcase = (
    (!al_truthy(hasHnd))
      ? (
        (al_len(nth(0n, pr)) > 1n)
          ? (
            (!(al_eq(nth(3n, pr), ((gvRr === null) ? null : head(gvRr)))))
              ? xaAirOptRpoHasHcaseP(nth(3n, pr), nth(0n, pr))
              : null
          )
          : null
      )
      : null
  );
  const dr = xaAirOptDceAfterPrune(pr, (al_truthy(hasHnd) ? hasHnd : hasHcase));
  const rf = (
    (al_truthy(tail(pt)) ||
      al_truthy(nth(2n, gv)) ||
      al_truthy(preChg) ||
      al_truthy(tail(cr)) ||
      al_truthy(nth(2n, pr)))
      ? xaAirOptHRefoldLoop(head(dr), nth(1n, pr), al_wrap((al_len(head(dr)) + 2n)), null, literals, mvM)
      : null
  );
  if ((pairp(rf) && al_truthy(nth(1n, rf)))) {
    return xaAirOptRebuildFnBi(fn, nth(0n, rf), nth(2n, rf));
  } else if ((al_truthy(tail(pt)) ||
    al_truthy(nth(1n, fr)) ||
    al_truthy(nth(1n, gv)) ||
    al_truthy(preChg) ||
    al_truthy(tail(cr)) ||
    al_truthy(nth(2n, pr)) ||
    al_truthy(tail(dr)))) {
    return xaAirOptRebuildFnBi(fn, head(dr), nth(1n, pr));
  } else {
    return fn;
  }
}

/** Optimizes an isolated function (after `-O2` SROA) without information about the module's data declarations. */
export function xaAirOptHFn(fn: unknown): unknown {
  return xaAirOptHFnWithLiterals(xaAirOptSroaFn(fn), null);
}

/**
 * Further AIR-H fact rounds over a CFG that the first round threaded, folded or pruned: a join that lost predecessors
 * gives its parameters the facts of the remaining edge arguments, so type tests that only now became decidable fold,
 * and cfold, pruning and DCE drop their dead tag-dispatch blocks (whose header or field loads on a now statically known
 * kind the AIR verifier rejects). Returns (blocks . changed).
 */
export function xaAirOptHRefold(blocks: unknown, blkidx: unknown): unknown {
  const r = xaAirOptHRefoldLoop(blocks, blkidx, al_wrap((al_len(blocks) + 2n)), null, null, null);
  return cons(nth(0n, r), nth(1n, r));
}

/**
 * One refold round (facts, cfold, pruning, DCE), repeated while its cfold turns a `br` into a `jump` (pruning only
 * follows such a fold): a join that fold strips of a predecessor gets its new facts from the next round's fact pass.
 * Each repeat removes a `br`, so the rounds stay below the block count `fuel` starts from and reach the fixed point.
 * Returns (blocks changed blkidx), `chg` saying an earlier round changed them and `blkidx` indexing the result.
 */
export function xaAirOptHRefoldLoop(blocks: unknown, blkidx: unknown, fuel: bigint, chg: unknown, literals: unknown, mvM: unknown): unknown {
  const fr = xaAirOptHFactsWithRpoMv(blocks, blkidx, mvM);
  const rr = nth(2n, fr);
  if ((nth(1n, fr) === null)) {
    return [blocks, chg, blkidx];
  } else {
    const fb = nth(0n, fr);
    const cr = xaAirOptHCfoldWithRpo(fb, blkidx, ((rr === null) ? null : head(rr)), literals);
    const pr = xaAirOptPruneUnreachableWithRpo(head(cr), blkidx, (al_truthy(tail(cr)) ? null : rr));
    const dr = xaAirOptDceWithRpo(nth(0n, pr), nth(1n, pr), nth(3n, pr));
    if (((fuel > 0n) &&
      (al_truthy(nth(2n, pr)) ||
        (al_truthy(tail(cr)) && al_truthy(xaAirOptHTermFoldedP(fb, head(cr), 0n, al_len(fb))))))) {
      return xaAirOptHRefoldLoop(head(dr), nth(1n, pr), al_wrap((fuel - 1n)), true, literals, mvM);
    } else {
      return [head(dr), true, nth(1n, pr)];
    }
  }
}

/**
 * Tests whether AIR-H constant folding turned a terminator of blocks `b`..`nb`-1 into a jump: cfold keeps every
 * terminator it does not fold `eq` to the one it read, so an identity change marks a removed CFG edge.
 */
export function xaAirOptHTermFoldedP(old: unknown, new_: unknown, b: bigint, nb: bigint): unknown {
  if ((b >= nb)) {
    return null;
  } else if ((!(al_eq(xaAirBlkTerm(al_vec_ref(old, b)), xaAirBlkTerm(al_vec_ref(new_, b)))))) {
    return true;
  } else {
    return xaAirOptHTermFoldedP(old, new_, al_wrap((b + 1n)), nb);
  }
}

/**
 * Applies the per-function AIR-H optimization pipeline across a module's function list: the same SROA, box
 * forwarding (with the H-to-L data kinds `dk`) and tag threading as native lowering (`xa-air-opt-h-fn-dk`).
 */
export function xaAirOptHFnsLoop(fns: unknown, literals: unknown, dk: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    return xaAirOptHFnsLoop(tail(fns), literals, dk, cons(xaAirOptHFnDkLit(head(fns), dk, literals), acc));
  }
}

/**
 * Runs the AIR-H module optimization pipeline: optional inlining, per-function passes, a second inline+cfold
 * round so freshly-folded constants (such as devirted tailcalls now returning a `h.const (data vec_N)` leaf
 * through a 1-block pure ADT constructor) can further propagate, and an effect fixpoint.
 */
export function xaAirOptHModOpts(hmod: unknown, noInlineP: unknown): unknown {
  if ((!(pairp(hmod) && al_eq(head(hmod), sym("air-mod"))))) {
    return xaAirErr("xa-air-opt-h-mod: expected air-mod record");
  } else {
    const kinds = xaAirOptHInlineBuildDataKinds(xaAirModData(hmod), new Map());
    const literals = (kinds.get(sym("literal-vecs")) ?? null);
    const dk = xaAirH2lBuildDataKinds(xaAirModData(hmod), new Map());
    const hmod1 = (al_truthy(noInlineP) ? hmod : xaAirOptHInlineMod(hmod));
    const lit1 = xaAirOptHMvAttachLiterals(literals, xaAirModFuncs(hmod1));
    const fns1 = xaAirOptParHFns(xaAirModFuncs(hmod1), lit1, dk);
    const hmod2 = (
      al_truthy(noInlineP)
        ? hmod1
        : xaAirOptHInlineMod(xaAirMkMod(xaAirModName(hmod1), xaAirModData(hmod1), fns1, xaAirModAttrs(hmod1)))
    );
    const lit2 = (al_truthy(noInlineP) ? lit1 : xaAirOptHMvAttachLiterals(literals, xaAirModFuncs(hmod2)));
    const fns2 = (al_truthy(noInlineP) ? fns1 : xaAirOptParHFns(xaAirModFuncs(hmod2), lit2, dk));
    const privP = xaAirVHasAttrP(xaAirModAttrs(hmod2), "privileged");
    const fns = xaAirLFixEffectsOpts(fns2, privP);
    return xaAirOk(xaAirMkMod(xaAirModName(hmod2), xaAirModData(hmod2), fns, xaAirModAttrs(hmod2)));
  }
}

/** Public AIR-H module optimizer entry point with bounded inlining enabled. */
export function xaAirOptHMod(hmod: unknown): unknown {
  return xaAirOptHModOpts(hmod, null);
}

