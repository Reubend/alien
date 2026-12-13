// [Alien pure view (ts) | 236 fns, 0 structs | 0 effectful]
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
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Keep function-signature names reserved even in parsed AIR where only block parameters are indexed. */
// local
function xaAirH2lReserveParams(ps: unknown, used: unknown): unknown {
  if ((ps === null)) {
    return used;
  } else {
    const name = head(head(ps));
    return xaAirH2lReserveParams(tail(ps), (used.has(name) ? used : xaSbPut(name, true, used)));
  }
}

/** Shortlist box producers before edge kind propagation. An immediate runtime callee cannot change under SSA substitution. */
export function xaAirH2lF64SiteP(op: unknown, args: unknown): unknown {
  return (
    al_equal(op, "h.f64.box")
      ? true
      : (
        al_equal(op, "call.rt")
          ? (
            pairp(args)
              ? (
                al_eq(xaAirVOpTag(head(args)), sym("imm-sym"))
                  ? (() => {
                    const callee = al_str(xaAirVOpArg1(head(args)));
                    return (
                      al_equal(callee, "rt_b_at")
                        ? true
                        : (
                          al_equal(callee, "rt_b_f32_vec_ref")
                            ? true
                            : al_or(
                              stringEqAt(callee, 0n, "rt_b_f64"),
                              () => (
                                al_equal(callee, "rt_b_bits_to_f64")
                                  ? true
                                  : (
                                    al_equal(callee, "rt_ffi_read_f64")
                                      ? true
                                      : (
                                        al_equal(callee, "rt_ffi_read_f32")
                                          ? true
                                          : (al_equal(callee, "rt_ffi_f64_dot_ptr") ? true : xaWordRtF64P(callee))
                                      )
                                  )
                              )
                            )
                        )
                    );
                  })()
                  : null
              )
              : null
          )
          : null
      )
  );
}

/**
 * Propagate known kinds (fixnum immediates or typed variables) from a single predecessor's branch
 * arguments to target block parameters.
 */
export function xaAirH2lPropParamKinds(params: unknown, args: unknown, kindMap: unknown): unknown {
  if (((params === null) || (args === null))) {
    return kindMap;
  } else {
    const pnm = nth(0n, head(params));
    const a = head(args);
    const ak = (al_eq(xaAirVOpTag(a), sym("imm-i")) ? "fix" : (al_eq(xaAirVOpTag(a), sym("var")) ? xaSbGetVal(xaAirVOpArg1(a), kindMap) : null));
    const nkm = (((!(ak === null)) && (xaSbHasP(pnm, kindMap) === null)) ? xaSbPut(pnm, ak, kindMap) : kindMap);
    return xaAirH2lPropParamKinds(tail(params), tail(args), nkm);
  }
}

/** Propagate kinds along a non-handler block's only forward edge. Instruction-level targets may have extra edges. */
// local
function xaAirH2lPropSinglePred(blocks: unknown, b: unknown, nb: unknown, emap: unknown, irefs: unknown, kindMap: unknown): unknown {
  if ((b >= nb)) {
    return kindMap;
  } else {
    const blk = al_vec_ref(blocks, b);
    const ps = xaAirBlkParams(blk);
    const bname = xaAirBlkName(blk);
    const edges = (pairp(ps) ? (emap.get(bname) ?? null) : null);
    const edge = ((pairp(edges) && (tail(edges) === null)) ? head(edges) : null);
    const nkm = (
      (pairp(edge) &&
        (head(edge) < b) &&
        (!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")))) &&
        (!irefs.has(bname)) &&
        (xaListLen(ps) === xaListLen(tail(edge))))
        ? xaAirH2lPropParamKinds(ps, tail(edge), kindMap)
        : kindMap
    );
    return xaAirH2lPropSinglePred(blocks, al_wrap((b + 1n)), nb, emap, irefs, nkm);
  }
}

/** Record terminator edges as target -> list of (source index . arguments), including repeated switch targets. */
// local
function xaAirH2lRecEdgeArgs(ops: unknown, b: unknown, emap: unknown): unknown {
  if ((ops === null)) {
    return emap;
  } else {
    const opnd = head(ops);
    if (al_eq(xaAirVOpTag(opnd), sym("blk-ref"))) {
      const tname = nth(1n, opnd);
      return xaAirH2lRecEdgeArgs(tail(ops), b, mapPut(emap, tname, cons(cons(b, nth(2n, opnd)), (emap.get(tname) ?? null))));
    } else if ((pairp(opnd) && al_eq(head(opnd), sym("sw-arm")))) {
      return xaAirH2lRecEdgeArgs(cons(nth(2n, opnd), tail(ops)), b, emap);
    } else {
      return xaAirH2lRecEdgeArgs(tail(ops), b, emap);
    }
  }
}

/**
 * Add the blocks named by blk-ref operands (bare or inside sw-arm groups) of one non-terminator instruction (catch
 * handlers, h.case arms) to `acc`.
 */
export function xaAirH2lMarkInstBlkrefs(ops: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return acc;
  } else {
    const o = head(ops);
    const tag = (pairp(o) ? head(o) : null);
    if (al_eq(tag, sym("blk-ref"))) {
      return xaAirH2lMarkInstBlkrefs(tail(ops), xaSbPut(head(tail(o)), true, acc));
    } else if (al_eq(tag, sym("sw-arm"))) {
      return xaAirH2lMarkInstBlkrefs(cons(nth(2n, o), tail(ops)), acc);
    } else {
      return xaAirH2lMarkInstBlkrefs(tail(ops), acc);
    }
  }
}

/** True iff every recorded edge passes exactly np arguments. */
export function xaAirH2lMpEdgesArityP(edges: unknown, np: unknown): unknown {
  if ((edges === null)) {
    return true;
  } else if ((xaListLen(tail(head(edges))) === np)) {
    return xaAirH2lMpEdgesArityP(tail(edges), np);
  } else {
    return null;
  }
}

/** Convert recorded edge list `((src . args) ...)` into a list of argument vectors for O(1) param indexing. */
export function xaAirH2lMpEdgesVecs(edges: unknown, acc: unknown): unknown {
  if ((edges === null)) {
    return reverse(acc);
  } else {
    return xaAirH2lMpEdgesVecs(tail(edges), cons(xaAirListToVec(tail(head(edges))), acc));
  }
}

/**
 * Param blocks eligible for edge-based kind inference: (bname params edge-vecs) in forward block order for each
 * non-entry, non-handler block that no instruction operand names and whose recorded edges all pass one arg per param.
 */
export function xaAirH2lMpCands(blocks: unknown, b: unknown, nb: unknown, emap: unknown, irefs: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return reverse(acc);
  } else {
    const blk = al_vec_ref(blocks, b);
    const bname = xaAirBlkName(blk);
    const ps = xaAirBlkParams(blk);
    const edges = xaSbGetVal(bname, emap);
    const ok = (
      pairp(ps)
        ? (
          pairp(edges)
            ? (
              (!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler"))))
                ? ((xaSbGetVal(bname, irefs) === null) ? xaAirH2lMpEdgesArityP(edges, xaListLen(ps)) : null)
                : null
            )
            : null
        )
        : null
    );
    return xaAirH2lMpCands(blocks, al_wrap((b + 1n)), nb, emap, irefs, (al_truthy(ok) ? cons([bname, ps, xaAirH2lMpEdgesVecs(edges, null)], acc) : acc));
  }
}

/** Add the val-typed params of one candidate block that have no kind yet to the candidate set. */
export function xaAirH2lMpCsetParams(ps: unknown, kindMap: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return acc;
  } else {
    const pnm = nth(0n, head(ps));
    return xaAirH2lMpCsetParams(tail(ps), kindMap, (
      (al_truthy(xaSbHasP(pnm, kindMap)) || (!(al_equal(al_str(nth(1n, head(ps))), "val"))))
        ? acc
        : xaSbPut(pnm, true, acc)
    ));
  }
}

/** Set of all not-yet-kinded params of the candidate blocks. */
export function xaAirH2lMpCset(cands: unknown, kindMap: unknown, acc: unknown): unknown {
  if ((cands === null)) {
    return acc;
  } else {
    return xaAirH2lMpCset(tail(cands), kindMap, xaAirH2lMpCsetParams(nth(1n, head(cands)), kindMap, acc));
  }
}

/**
 * Canonical name of a kind that edge-based param inference propagates (fixnums, boxed `f64`, the list family, the
 * vector family, strings, symbols, maps and typed vectors; the `str`/`sym` kind aliases of `h.check` canonicalize),
 * else nil. A param every edge feeds a boxed `f64` (an `if`/`cond` join of f64 arms, a loop-carried float) becomes an
 * `f64` param: its consumers take the inline unboxed path and `xa-air-h2l-fp-select` may unbox it entirely.
 */
export function xaAirH2lMpKind(k: unknown): unknown {
  if (al_equal(k, "str")) {
    return "string";
  } else if (al_equal(k, "sym")) {
    return "symbol";
  } else if ((al_equal(k, "fix") ||
    al_equal(k, "bigint") ||
    al_equal(k, "int") ||
    al_equal(k, "number") ||
    al_equal(k, "f64") ||
    al_equal(k, "pair") ||
    al_equal(k, "nil") ||
    al_equal(k, "list") ||
    al_equal(k, "vec") ||
    al_equal(k, "struct") ||
    al_equal(k, "raw-f64-struct") ||
    al_equal(k, "raw-i64-struct") ||
    al_equal(k, "string") ||
    al_equal(k, "symbol") ||
    al_equal(k, "map") ||
    al_equal(k, "future") ||
    al_equal(k, "i64-vec") ||
    al_equal(k, "f64-vec") ||
    al_equal(k, "f32-vec") ||
    al_equal(k, "i32-vec") ||
    al_equal(k, "u8-vec"))) {
    return k;
  } else {
    return null;
  }
}

/** True for the members of the integer family (`fix`, `bigint`, `int`). */
export function xaAirH2lMpIntFamP(k: unknown): unknown {
  return (al_equal(k, "fix") || (al_equal(k, "bigint") || al_equal(k, "int")));
}

/** True for the members of the numeric family (`fix`, `bigint`, `int`, `f64`, `number`). */
export function xaAirH2lMpNumFamP(k: unknown): unknown {
  return al_or(xaAirH2lMpIntFamP(k), () => (al_equal(k, "f64") || al_equal(k, "number")));
}

/** True for the members of the list family (`pair`, `nil`, `list`). */
export function xaAirH2lMpListFamP(k: unknown): unknown {
  return (al_equal(k, "pair") || (al_equal(k, "nil") || al_equal(k, "list")));
}

/** True for the members of the vector family (every one a tag-5 object with subtag 104, 120 or 152). */
export function xaAirH2lMpVecFamP(k: unknown): unknown {
  return (
    al_equal(k, "vec") ||
    (al_equal(k, "struct") || (al_equal(k, "raw-f64-struct") || al_equal(k, "raw-i64-struct")))
  );
}

/**
 * Kind of one edge argument under the current assumption: a propagated kind (`xa-air-h2l-mp-kind`; fixnum literals
 * count as "fix"), 'top (undecided candidate param) or 'none.
 */
export function xaAirH2lMpArgKind(a: unknown, kindMap: unknown, cset: unknown, pk: unknown): unknown {
  const tg = xaAirVOpTag(a);
  if (al_eq(tg, sym("imm-i"))) {
    if (al_truthy(xaAirLFixnumFits(xaAirVOpArg1(a)))) {
      return "fix";
    } else {
      return sym("none");
    }
  } else if (al_eq(tg, sym("imm-nil"))) {
    return "nil";
  } else if (al_eq(tg, sym("var"))) {
    const vn = xaAirVOpArg1(a);
    const k = xaSbGetVal(vn, kindMap);
    if ((!(k === null))) {
      const ck = xaAirH2lMpKind(k);
      if ((ck === null)) {
        return sym("none");
      } else {
        return ck;
      }
    } else {
      const p = xaSbGetVal(vn, pk);
      if ((!(p === null))) {
        return p;
      } else if (al_truthy(xaSbHasP(vn, cset))) {
        return sym("top");
      } else {
        return sym("none");
      }
    }
  } else {
    return sym("none");
  }
}

/**
 * Lattice join of edge kinds: 'top is the identity, 'none absorbs, equal kinds stay, two members of the list or vector
 * family widen to `list` or `vec`, and any other pair is 'none.
 */
export function xaAirH2lMpMeet(acc: unknown, k: unknown): unknown {
  if (al_eq(k, sym("top"))) {
    return acc;
  } else if (al_eq(acc, sym("top"))) {
    return k;
  } else if ((al_eq(acc, sym("none")) || al_eq(k, sym("none")))) {
    return sym("none");
  } else if (al_equal(acc, k)) {
    return acc;
  } else if ((al_truthy(xaAirH2lMpListFamP(acc)) && al_truthy(xaAirH2lMpListFamP(k)))) {
    return "list";
  } else if ((al_truthy(xaAirH2lMpVecFamP(acc)) && al_truthy(xaAirH2lMpVecFamP(k)))) {
    return "vec";
  } else if ((al_truthy(xaAirH2lMpIntFamP(acc)) && al_truthy(xaAirH2lMpIntFamP(k)))) {
    return "int";
  } else if ((al_truthy(xaAirH2lMpNumFamP(acc)) && al_truthy(xaAirH2lMpNumFamP(k)))) {
    return "number";
  } else {
    return sym("none");
  }
}

/** Meet of argument j over every edge argument vector. */
export function xaAirH2lMpEdgesMeet(edges: unknown, j: unknown, kindMap: unknown, cset: unknown, pk: unknown, acc: unknown): unknown {
  if (((edges === null) || al_eq(acc, sym("none")))) {
    return acc;
  } else {
    return xaAirH2lMpEdgesMeet(tail(edges), j, kindMap, cset, pk, xaAirH2lMpMeet(acc, xaAirH2lMpArgKind(al_vec_ref(head(edges), j), kindMap, cset, pk)));
  }
}

/**
 * Re-evaluate the candidate params of one block; returns (pk . changed). States only descend (top -> kind -> family
 * kind -> none), so params already at `'none` are skipped immediately.
 */
export function xaAirH2lMpUpdateParams(ps: unknown, j: unknown, edges: unknown, kindMap: unknown, cset: unknown, pk: unknown, changed: unknown): unknown {
  if ((ps === null)) {
    return cons(pk, changed);
  } else {
    const pnm = nth(0n, head(ps));
    if ((!(al_truthy(xaSbHasP(pnm, cset))))) {
      return xaAirH2lMpUpdateParams(tail(ps), al_wrap((j + 1n)), edges, kindMap, cset, pk, changed);
    } else {
      const cur0 = xaSbGetVal(pnm, pk);
      if (al_eq(cur0, sym("none"))) {
        return xaAirH2lMpUpdateParams(tail(ps), al_wrap((j + 1n)), edges, kindMap, cset, pk, changed);
      } else {
        const cur = ((cur0 === null) ? sym("top") : cur0);
        const nk = xaAirH2lMpEdgesMeet(edges, j, kindMap, cset, pk, sym("top"));
        if ((al_eq(nk, sym("top")) || al_equal(nk, cur))) {
          return xaAirH2lMpUpdateParams(tail(ps), al_wrap((j + 1n)), edges, kindMap, cset, pk, changed);
        } else {
          return xaAirH2lMpUpdateParams(tail(ps), al_wrap((j + 1n)), edges, kindMap, cset, xaSbPut(pnm, nk, pk), true);
        }
      }
    }
  }
}

/** One pass over all candidate blocks; returns (pk . changed). */
export function xaAirH2lMpPass(cands: unknown, kindMap: unknown, cset: unknown, pk: unknown, changed: unknown): unknown {
  if ((cands === null)) {
    return cons(pk, changed);
  } else {
    const c = head(cands);
    const r = xaAirH2lMpUpdateParams(nth(1n, c), 0n, nth(2n, c), kindMap, cset, pk, changed);
    return xaAirH2lMpPass(tail(cands), kindMap, cset, head(r), tail(r));
  }
}

/** Iterate passes to the greatest fixpoint; a run that has not converged within `iters` passes infers nothing. */
export function xaAirH2lMpFix(cands: unknown, kindMap: unknown, cset: unknown, pk: unknown, iters: unknown): unknown {
  const r = xaAirH2lMpPass(cands, kindMap, cset, pk, null);
  if ((tail(r) === null)) {
    return head(r);
  } else if ((iters <= 0n)) {
    return new Map();
  } else {
    return xaAirH2lMpFix(cands, kindMap, cset, head(r), al_wrap((iters - 1n)));
  }
}

/** Copy the params that settled on a concrete kind into the kind map. */
export function xaAirH2lMpMerge(ks: unknown, pk: unknown, kindMap: unknown): unknown {
  if ((ks === null)) {
    return kindMap;
  } else {
    const k = xaSbGetVal(head(ks), pk);
    return xaAirH2lMpMerge(tail(ks), pk, (stringp(k) ? xaSbPut(head(ks), k, kindMap) : kindMap));
  }
}

/**
 * Edge-based kinds for params of multi-predecessor blocks (loop headers, joins): a param gets the join of the kinds
 * every incoming terminator edge passes, with params passed around a cycle optimistically assumed to agree until some
 * edge disagrees (`sc` is the edge pair from xa-air-h2l-scan-meta). Lets h2l drop tag checks on loop-carried typed counters,
 * accumulators and lists (a `list` param tested non-nil is a pair).
 */
export function xaAirH2lPropMultiPred(blocks: unknown, nb: unknown, sc: unknown, kindMap: unknown): unknown {
  const cands = xaAirH2lMpCands(blocks, 1n, nb, head(sc), tail(sc), null);
  const cset = xaAirH2lMpCset(cands, kindMap, new Map());
  if ((al_len(cset) === 0n)) {
    return kindMap;
  } else {
    const pk = xaAirH2lMpFix(cands, kindMap, cset, new Map(), al_wrap((al_wrap((4n * al_len(cset))) + 4n)));
    return xaAirH2lMpMerge(mapKeys(pk), pk, kindMap);
  }
}

/**
 * Classify an instruction as an inline unboxed-f64 consumer (`'unbox`, `'sqrt` (one f64 operand: `f64sqrt`,
 * `f64->bits`, `f64->int` or `int`), `'f64-to-str`, `'f64-set`, `'f64-push` (an inline float append), `'bin` or the
 * `f64-vec-axpy` / `f64-vec-scale` scalar kinds of `xa-air-h2l-f64v-sc-site`) that can read `f64-unbox-map` directly.
 */
export function xaAirH2lIsF64ConsumerOpP(op: unknown, args: unknown, dsts: unknown, attrs: unknown, valtbl: unknown): unknown {
  if ((al_equal(op, "h.f64.unbox") &&
    (xaListLen(args) === 1n) &&
    pairp(dsts) &&
    (tail(dsts) === null) &&
    al_equal(xaAirVOpType(nth(0n, args), valtbl), "val") &&
    al_equal(xaAirVDstType(head(dsts)), "f64"))) {
    return sym("unbox");
  } else if ((al_equal(op, "call.rt") &&
    pairp(dsts) &&
    (tail(dsts) === null) &&
    al_truthy((() => {
      const d0ty = xaAirVDstType(head(dsts));
      return (al_bool((d0ty === null)) || al_equal(d0ty, "val"));
    })()) &&
    pairp(args) &&
    al_eq(xaAirVOpTag(nth(0n, args)), sym("imm-sym")))) {
    const cname = al_str(xaAirVOpArg1(nth(0n, args)));
    const ca = xaAirVGetAttr(attrs, "cap");
    if ((((ca === null) || al_equal(al_str(tail(ca)), "ffi")) &&
      (al_equal(cname, "rt_ffi_write_f64") || al_equal(cname, "rt_ffi_write_f32")) &&
      (xaListLen(args) === 4n) &&
      (!(nth(0n, head(dsts)) === null)) &&
      al_equal(xaAirVOpType(nth(1n, args), valtbl), "val") &&
      al_equal(xaAirVOpType(nth(2n, args), valtbl), "val") &&
      al_equal(xaAirVOpType(nth(3n, args), valtbl), "val"))) {
      return sym("f64-set");
    } else if ((!(ca === null))) {
      return null;
    } else if ((!(xaAirH2lF64vScSite(cname, args, nth(0n, head(dsts)), valtbl) === null))) {
      return head(xaAirH2lF64vScSite(cname, args, nth(0n, head(dsts)), valtbl));
    } else if (((!(xaAirH2lF64UnLop(cname) === null)) &&
      (xaListLen(args) === 2n) &&
      al_equal(xaAirVOpType(nth(1n, args), valtbl), "val"))) {
      return sym("sqrt");
    } else if ((al_equal(cname, "rt_b_f64_to_str") &&
      (xaListLen(args) === 2n) &&
      al_equal(xaAirVOpType(nth(1n, args), valtbl), "val"))) {
      return sym("f64-to-str");
    } else if (((al_equal(cname, "rt_fbip_f64_vec_set") || al_equal(cname, "rt_fbip_f32_vec_set")) &&
      (xaListLen(args) === 4n) &&
      (!(nth(0n, head(dsts)) === null)) &&
      al_eq(xaAirVOpTag(nth(1n, args)), sym("var")) &&
      al_equal(xaAirVOpType(nth(1n, args), valtbl), "val") &&
      al_equal(xaAirVOpType(nth(2n, args), valtbl), "val") &&
      al_equal(xaAirVOpType(nth(3n, args), valtbl), "val"))) {
      return sym("f64-set");
    } else if (al_truthy(xaAirH2lWordPushfP(cname, args, valtbl, nth(0n, head(dsts))))) {
      return sym("f64-push");
    } else if (al_truthy(xaAirH2lWordF2bP(cname, args, valtbl, nth(0n, head(dsts))))) {
      return sym("sqrt");
    } else if (al_truthy(xaAirH2lF2iP(cname, args, valtbl, nth(0n, head(dsts))))) {
      return sym("sqrt");
    } else if ((((!(xaAirH2lF64BinLop(cname) === null)) || (!(xaAirH2lF64CmpPred(cname) === null))) &&
      (xaListLen(args) === 3n) &&
      al_equal(xaAirVOpType(nth(1n, args), valtbl), "val") &&
      al_equal(xaAirVOpType(nth(2n, args), valtbl), "val"))) {
      return sym("bin");
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Check whether an instruction produces a boxed `f64` (`h.f64.box`, known-f64 `f64` math/sqrt, `rt_b_f64`, a
 * typed `f64-vec` element read, or `f64-vec-sum` / `f64-vec-dot`) eligible for box elision.
 */
export function xaAirH2lIsF64BoxCandP(op: unknown, args: unknown, origArgs: unknown, dsts: unknown, attrs: unknown, valtbl: unknown, blocks: unknown, kmap: unknown): unknown {
  if ((!(pairp(dsts) && (tail(dsts) === null)))) {
    return null;
  } else {
    const d0ty = xaAirVDstType(head(dsts));
    if ((al_equal(op, "h.f64.box") &&
      (xaListLen(args) === 1n) &&
      al_equal(xaAirVOpType(nth(0n, args), valtbl), "f64") &&
      ((d0ty === null) || al_equal(d0ty, "val")) &&
      al_eq(xaAirVOpTag(nth(0n, args)), sym("var")))) {
      return true;
    } else if ((al_equal(op, "call.rt") &&
      ((d0ty === null) || al_equal(d0ty, "val")) &&
      pairp(args) &&
      al_eq(xaAirVOpTag(nth(0n, args)), sym("imm-sym")))) {
      const cname = al_str(xaAirVOpArg1(nth(0n, args)));
      const ca = xaAirVGetAttr(attrs, "cap");
      if ((((ca === null) || al_equal(al_str(tail(ca)), "ffi")) &&
        (al_truthy(xaAirH2lFfiF64ReadP(cname, args, valtbl)) ||
          al_truthy(xaAirH2lFfiF64DotP(cname, args, nth(0n, head(dsts)), valtbl))))) {
        return true;
      } else if ((!(ca === null))) {
        return null;
      } else if (al_truthy(xaAirH2lFmaInlineP(cname, args, origArgs, kmap))) {
        return true;
      } else if (((!(xaAirH2lF64BinLop(cname) === null)) &&
        (xaListLen(args) === 3n) &&
        al_equal(xaAirVOpType(nth(1n, args), valtbl), "val") &&
        al_equal(xaAirVOpType(nth(2n, args), valtbl), "val"))) {
        return (
          al_truthy(al_or(
            xaAirH2lOpIsKindP(nth(1n, origArgs), kmap, "f64"),
            () => xaAirH2lOpIsKindP(nth(1n, args), kmap, "f64")
          ))
            ? al_or(
              xaAirH2lOpIsKindP(nth(2n, origArgs), kmap, "f64"),
              () => xaAirH2lOpIsKindP(nth(2n, args), kmap, "f64")
            )
            : null
        );
      } else if (((!(xaAirH2lF64UnLop(cname) === null)) &&
        (xaListLen(args) === 2n) &&
        al_equal(xaAirVOpType(nth(1n, args), valtbl), "val"))) {
        return al_or(
          xaAirH2lOpIsKindP(nth(1n, origArgs), kmap, "f64"),
          () => xaAirH2lOpIsKindP(nth(1n, args), kmap, "f64")
        );
      } else if (((al_equal(cname, "rt_b_f64") || al_equal(cname, "rt_b_f64_i64")) &&
        (xaListLen(args) === 2n) &&
        al_equal(xaAirVOpType(nth(1n, args), valtbl), "val"))) {
        return true;
      } else if (al_truthy(xaAirH2lTvecFloatP(xaAirH2lTvecRefKind(cname, args, origArgs, dsts, attrs, kmap, valtbl)))) {
        return true;
      } else if (al_truthy(xaAirH2lF64vRedP(cname, args, nth(0n, head(dsts)), valtbl))) {
        return true;
      } else if (al_truthy(xaAirH2lWordF64P(cname, args, valtbl))) {
        return true;
      } else if (al_truthy(xaAirH2lWordB2fP(cname, args, valtbl))) {
        return true;
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Boxes of raw f64 parameters may unbox from their dominating parameter in every block. */
// local
function xaAirH2lPboxAdd(op: unknown, dst: unknown, args: unknown, valtbl: unknown, pbox: unknown): unknown {
  if ((al_equal(op, "h.f64.box") &&
    pairp(args) &&
    (tail(args) === null) &&
    al_eq(xaAirVOpTag(head(args)), sym("var")))) {
    const name = xaAirVOpArg1(head(args));
    const ve = xaAirVValEntry(name, valtbl);
    if (((!(ve === null)) &&
      al_equal(al_str(nth(1n, ve)), "f64") &&
      al_equal(al_str(nth(5n, ve)), "param"))) {
      return mapPut(pbox, dst, name);
    } else {
      return pbox;
    }
  } else {
    return pbox;
  }
}

/** Confirm post-propagation box-elision candidates and collect raw parameter boxes from the same shortlist. */
// local
function xaAirH2lF64Sites(sites: unknown, valtbl: unknown, blocks: unknown, subst: unknown, kmap: unknown, defBlk: unknown, cands: unknown, pbox: unknown): unknown {
  if ((sites === null)) {
    return [defBlk, cands, pbox];
  } else {
    const site = head(sites);
    const ins = tail(site);
    const dsts = xaAirInstDsts(ins);
    const dst = head(head(dsts));
    const op = al_str(xaAirInstOp(ins));
    const origArgs = xaAirInstArgs(ins);
    const args = xaAirH2lSubstOps(origArgs, subst);
    const cand = xaAirH2lIsF64BoxCandP(op, args, origArgs, dsts, xaAirInstAttrs(ins), valtbl, blocks, kmap);
    return xaAirH2lF64Sites(tail(sites), valtbl, blocks, subst, kmap, (al_truthy(cand) ? mapPut(defBlk, dst, head(site)) : defBlk), (al_truthy(cand) ? cons(dst, cands) : cands), xaAirH2lPboxAdd(op, dst, origArgs, valtbl, pbox));
  }
}

/**
 * Mark every SSA variable (and its substitution root) referenced in arbitrary operands or terminators as
 * requiring a boxed representation.
 */
export function xaAirH2lMarkVarsStk(stk: unknown, subst: unknown, mustBox: unknown): unknown {
  if ((stk === null)) {
    return mustBox;
  } else {
    const opnd = head(stk);
    const rem = tail(stk);
    if ((!pairp(opnd))) {
      return xaAirH2lMarkVarsStk(rem, subst, mustBox);
    } else {
      const tag = head(opnd);
      if (al_eq(tag, sym("var"))) {
        const vn = nth(1n, opnd);
        const rv = xaAirH2lResolveVar(vn, subst, 0n);
        const mb1 = xaSbPut(vn, true, mustBox);
        return xaAirH2lMarkVarsStk(rem, subst, (al_equal(rv, vn) ? mb1 : xaSbPut(rv, true, mb1)));
      } else if (al_eq(tag, sym("blk-ref"))) {
        return xaAirH2lMarkVarsStk(xaAppendFast(nth(2n, opnd), rem), subst, mustBox);
      } else if (al_eq(tag, sym("sw-arm"))) {
        return xaAirH2lMarkVarsStk(cons(nth(2n, opnd), rem), subst, mustBox);
      } else {
        return xaAirH2lMarkVarsStk(rem, subst, mustBox);
      }
    }
  }
}

/**
 * Mark an f64 consumer operand as `must-box` if it crosses a basic-block boundary, differs from its
 * substitution alias, or pairs with a non-f64 sibling.
 */
export function xaAirH2lMarkF64Arg(opnd: unknown, origOpnd: unknown, b: unknown, otherOp: unknown, otherOrigOp: unknown, isBin: unknown, defBlk: unknown, kmap: unknown, pbox: unknown, mustBox: unknown): unknown {
  const mb0 = (
    (al_eq(xaAirVOpTag(origOpnd), sym("var")) &&
      ((!(al_eq(xaAirVOpTag(opnd), sym("var")))) ||
        (!(al_equal(xaAirVOpArg1(origOpnd), xaAirVOpArg1(opnd))))))
      ? xaSbPut(xaAirVOpArg1(origOpnd), true, mustBox)
      : mustBox
  );
  if ((!(al_eq(xaAirVOpTag(opnd), sym("var"))))) {
    return mb0;
  } else {
    const vn = xaAirVOpArg1(opnd);
    const db = xaSbGetVal(vn, defBlk);
    if ((((db === null) || (db > b)) && (!(al_truthy(xaSbHasP(vn, pbox)))))) {
      return xaSbPut(vn, true, mb0);
    } else if ((al_truthy(isBin) &&
      (!(al_truthy(xaAirH2lOpIsKindP(otherOrigOp, kmap, "f64")) ||
        al_truthy(xaAirH2lOpIsKindP(otherOp, kmap, "f64")))))) {
      return xaSbPut(vn, true, mb0);
    } else {
      return mb0;
    }
  }
}

/**
 * Scan a block's instructions to mark every SSA value that escapes an intra-block unboxed f64 consumer
 * as `must-box`.
 */
export function xaAirH2lScanF64UsesInsts(insts: unknown, i: unknown, n: unknown, b: unknown, valtbl: unknown, subst: unknown, defBlk: unknown, kmap: unknown, pbox: unknown, mustBox: unknown): unknown {
  if ((i >= n)) {
    return mustBox;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const dsts = xaAirInstDsts(ins);
    const origArgs = xaAirInstArgs(ins);
    const args = xaAirH2lSubstOps(origArgs, subst);
    const ckind = ((al_equal(op, "h.check") &&
      al_truthy(xaAirH2lCheckKnownP(xaAirVOpArg1(nth(0n, args)), nth(1n, args), kmap))) ? sym("skip") : ((al_equal(op, "call.rt") &&
      pairp(dsts) &&
      (xaAirVGetAttr(xaAirInstAttrs(ins), "cap") === null) &&
      al_truthy(xaAirH2lFmaInlineP(xaAirVCalleeName(args), args, origArgs, kmap))) ? sym("fma") : xaAirH2lIsF64ConsumerOpP(op, args, dsts, xaAirInstAttrs(ins), valtbl)));
    const nmb = (al_eq(ckind, sym("skip")) ? mustBox : (al_eq(ckind, sym("unbox")) ? xaAirH2lMarkF64Arg(nth(0n, args), nth(0n, origArgs), b, null, null, null, defBlk, kmap, pbox, mustBox) : (al_eq(ckind, sym("sqrt")) ? xaAirH2lMarkF64Arg(nth(1n, args), nth(1n, origArgs), b, null, null, null, defBlk, kmap, pbox, mustBox) : (al_eq(ckind, sym("f64-to-str")) ? xaAirH2lMarkF64Arg(nth(1n, args), nth(1n, origArgs), b, null, null, null, defBlk, kmap, pbox, mustBox) : (al_eq(ckind, sym("f64-set")) ? (() => {
      const mb1 = xaAirH2lMarkVarsStk([nth(1n, origArgs), nth(2n, origArgs)], subst, mustBox);
      return xaAirH2lMarkF64Arg(nth(3n, args), nth(3n, origArgs), b, null, null, null, defBlk, kmap, pbox, mb1);
    })() : (al_eq(ckind, sym("f64-push")) ? (() => {
      const mb1 = xaAirH2lMarkVarsStk([nth(1n, origArgs)], subst, mustBox);
      return xaAirH2lMarkF64Arg(nth(2n, args), nth(2n, origArgs), b, null, null, null, defBlk, kmap, pbox, mb1);
    })() : ((al_eq(ckind, sym("f64-sc1")) || al_eq(ckind, sym("f64-sc2"))) ? (() => {
      const si = xaAirH2lF64vScIdx(ckind);
      return xaAirH2lMarkF64Arg(nth(si, args), nth(si, origArgs), b, null, null, null, defBlk, kmap, pbox, xaAirH2lMarkVarsStk(xaAirH2lF64vScRest(ckind, origArgs), subst, mustBox));
    })() : (al_eq(ckind, sym("fma")) ? xaAirH2lMarkFmaArgs(tail(args), tail(origArgs), b, defBlk, kmap, pbox, mustBox) : (al_eq(ckind, sym("bin")) ? (() => {
      const mb1 = xaAirH2lMarkF64Arg(nth(1n, args), nth(1n, origArgs), b, nth(2n, args), nth(2n, origArgs), true, defBlk, kmap, pbox, mustBox);
      return xaAirH2lMarkF64Arg(nth(2n, args), nth(2n, origArgs), b, nth(1n, args), nth(1n, origArgs), true, defBlk, kmap, pbox, mb1);
    })() : xaAirH2lMarkVarsStk(origArgs, subst, mustBox))))))))));
    return xaAirH2lScanF64UsesInsts(insts, al_wrap((i + 1n)), n, b, valtbl, subst, defBlk, kmap, pbox, nmb);
  }
}

/**
 * Mark the edge arguments of one `blk-ref` as `must-box`, except an argument defined in this block `b` that flows into
 * an unboxed f64 parameter (`conv`): its raw value is still in the block's `f64-unbox-map` at the terminator.
 */
export function xaAirH2lFpMarkEdgeArgs(args: unknown, qs: unknown, b: unknown, subst: unknown, defBlk: unknown, conv: unknown, mustBox: unknown): unknown {
  if ((args === null)) {
    return mustBox;
  } else {
    const a = head(args);
    const q = (pairp(qs) ? head(qs) : null);
    const rv = (al_eq(xaAirVOpTag(a), sym("var")) ? xaAirH2lResolveVar(xaAirVOpArg1(a), subst, 0n) : null);
    const db = ((rv === null) ? null : xaSbGetVal(rv, defBlk));
    const keep = (
      (!(rv === null))
        ? (
          pairp(q)
            ? (
              al_truthy(xaSbHasP(nth(0n, q), conv))
                ? (al_bool((!(db === null))) && al_bool((db <= b)))
                : null
            )
            : null
        )
        : null
    );
    return xaAirH2lFpMarkEdgeArgs(tail(args), (pairp(qs) ? tail(qs) : null), b, subst, defBlk, conv, (al_truthy(keep) ? mustBox : xaAirH2lMarkVarsStk([a], subst, mustBox)));
  }
}

/** Mark terminator operands as `must-box` (see `xa-air-h2l-fp-mark-edge-args` for edges into unboxed f64 params). */
export function xaAirH2lFpMarkTerm(ops: unknown, b: unknown, subst: unknown, defBlk: unknown, conv: unknown, bpm: unknown, mustBox: unknown): unknown {
  if ((ops === null)) {
    return mustBox;
  } else {
    const o = head(ops);
    if ((pairp(o) && al_eq(head(o), sym("blk-ref")))) {
      return xaAirH2lFpMarkTerm(tail(ops), b, subst, defBlk, conv, bpm, xaAirH2lFpMarkEdgeArgs(nth(2n, o), xaSbGetVal(nth(1n, o), bpm), b, subst, defBlk, conv, mustBox));
    } else if ((pairp(o) && al_eq(head(o), sym("sw-arm")))) {
      return xaAirH2lFpMarkTerm(cons(nth(2n, o), tail(ops)), b, subst, defBlk, conv, bpm, mustBox);
    } else {
      return xaAirH2lFpMarkTerm(tail(ops), b, subst, defBlk, conv, bpm, xaAirH2lMarkVarsStk([o], subst, mustBox));
    }
  }
}

/**
 * Scan all instructions and terminators of a function to compute the complete `must-box` set for f64
 * box-elision analysis.
 */
export function xaAirH2lScanF64UsesBlks(blocks: unknown, b: unknown, nb: unknown, valtbl: unknown, subst: unknown, defBlk: unknown, kmap: unknown, conv: unknown, bpm: unknown, pbox: unknown, mustBox: unknown): unknown {
  if ((b >= nb)) {
    return mustBox;
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const mb1 = xaAirH2lScanF64UsesInsts(insts, 0n, al_len(insts), b, valtbl, subst, defBlk, kmap, pbox, mustBox);
    const term = xaAirBlkTerm(blk);
    const mb2 = ((term === null) ? mb1 : ((al_len(conv) === 0n) ? xaAirH2lMarkVarsStk(xaAirTermArgs(term), subst, mb1) : xaAirH2lFpMarkTerm(xaAirTermArgs(term), b, subst, defBlk, conv, bpm, mb1)));
    return xaAirH2lScanF64UsesBlks(blocks, al_wrap((b + 1n)), nb, valtbl, subst, defBlk, kmap, conv, bpm, pbox, mb2);
  }
}

/** Subtract `must-box` variables from box-elision candidates to form the final `elide-box-set`. */
export function xaAirH2lBuildElideSet(cands: XaAirLStrList, mustBox: XaAirLStrSet, acc: XaAirLStrSet): XaAirLStrSet {
  if ((cands === null)) {
    return acc;
  } else {
    const v = head(cands);
    return xaAirH2lBuildElideSet(tail(cands), mustBox, (mustBox.has(v) ? acc : mapPut(acc, v, true)));
  }
}

/** For converted loop edges, preserve the same-block test even when substitution roots are not box candidates. */
// local
function xaAirH2lSingleDefBlocks(blocks: unknown, b: unknown, nb: unknown, insts: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i < n)) {
    const ds = xaAirInstDsts(al_vec_ref(insts, i));
    return xaAirH2lSingleDefBlocks(blocks, b, nb, insts, al_wrap((i + 1n)), n, ((pairp(ds) && (tail(ds) === null)) ? mapPut(acc, head(head(ds)), al_wrap((b - 1n))) : acc));
  } else if ((b >= nb)) {
    return acc;
  } else {
    const v = xaAirBlkInsts(al_vec_ref(blocks, b));
    return xaAirH2lSingleDefBlocks(blocks, al_wrap((b + 1n)), nb, v, 0n, al_len(v), acc);
  }
}

/**
 * Compute the subset of box candidates whose uses can consume their unboxed representations; `mb0` holds the box
 * producers that keep their box regardless (one value two box events could share, see `xa-air-h2l-fp-mat-bad`).
 */
// local
function xaAirH2lF64ElideSet(blocks: unknown, nb: unknown, valtbl: unknown, subst: unknown, kmap: unknown, conv: unknown, bpm: unknown, info: unknown, mb0: unknown): unknown {
  const cands = nth(1n, info);
  if ((cands === null)) {
    return new Map();
  } else {
    const defs = (
      (al_len(conv) === 0n)
        ? head(info)
        : xaAirH2lSingleDefBlocks(blocks, 0n, nb, null, 0n, 0n, new Map())
    );
    const mb = xaAirH2lScanF64UsesBlks(blocks, 0n, nb, valtbl, subst, defs, kmap, conv, bpm, nth(2n, info), mb0);
    return xaAirH2lBuildElideSet(cands, mb, new Map());
  }
}

/** Drop candidates used by an instruction or terminator of another block. */
export function xaAirH2lLocalfPrune(blocks: unknown, b: unknown, nb: unknown, cands: unknown): unknown {
  if ((b >= nb)) {
    return cands;
  } else {
    const blk = al_vec_ref(blocks, b);
    const term = xaAirBlkTerm(blk);
    const c1 = xaAirH2lLocalfPruneInsts(xaAirBlkInsts(blk), 0n, b, cands);
    return xaAirH2lLocalfPrune(blocks, al_wrap((b + 1n)), nb, ((term === null) ? c1 : xaAirH2lLocalfPruneOps(xaAirTermArgs(term), b, c1)));
  }
}

/** Prune over one block's instruction operands. */
export function xaAirH2lLocalfPruneInsts(insts: unknown, i: unknown, b: unknown, cands: unknown): unknown {
  if ((i >= al_len(insts))) {
    return cands;
  } else {
    return xaAirH2lLocalfPruneInsts(insts, al_wrap((i + 1n)), b, xaAirH2lLocalfPruneOps(xaAirInstArgs(al_vec_ref(insts, i)), b, cands));
  }
}

/** Prune over an operand list (nested `blk-ref`/`sw-arm` arguments included). */
export function xaAirH2lLocalfPruneOps(ops: unknown, b: unknown, cands: unknown): unknown {
  if ((ops === null)) {
    return cands;
  } else {
    const o = head(ops);
    if ((!pairp(o))) {
      return xaAirH2lLocalfPruneOps(tail(ops), b, cands);
    } else if (al_eq(head(o), sym("var"))) {
      const db = xaSbGetVal(nth(1n, o), cands);
      return xaAirH2lLocalfPruneOps(tail(ops), b, (((db === null) || (db === b)) ? cands : mapDel(cands, nth(1n, o))));
    } else if (al_eq(head(o), sym("blk-ref"))) {
      return xaAirH2lLocalfPruneOps(xaAppendFast(nth(2n, o), tail(ops)), b, cands);
    } else if (al_eq(head(o), sym("sw-arm"))) {
      return xaAirH2lLocalfPruneOps(cons(nth(2n, o), tail(ops)), b, cands);
    } else {
      return xaAirH2lLocalfPruneOps(tail(ops), b, cands);
    }
  }
}

/** Union of two `name -> raw` maps (entries of `b` win). */
export function xaAirH2lMergeMaps(ks: unknown, b: unknown, a: unknown): unknown {
  if ((ks === null)) {
    return a;
  } else {
    return xaAirH2lMergeMaps(tail(ks), b, xaSbPut(head(ks), xaSbGetVal(head(ks), b), a));
  }
}

/** Map block names to their AIR-H parameter lists (edge positions -> target parameters). */
export function xaAirH2lFpBparams(blocks: unknown, b: unknown, nb: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return acc;
  } else {
    const blk = al_vec_ref(blocks, b);
    return xaAirH2lFpBparams(blocks, al_wrap((b + 1n)), nb, xaSbPut(xaAirBlkName(blk), xaAirBlkParams(blk), acc));
  }
}

/** True when an operand list holds only SSA variables. */
export function xaAirH2lFpAllVarsP(ops: unknown): unknown {
  if ((ops === null)) {
    return true;
  } else if (al_eq(xaAirVOpTag(head(ops)), sym("var"))) {
    return xaAirH2lFpAllVarsP(tail(ops));
  } else {
    return null;
  }
}

/**
 * Every edge passes one variable per parameter. An edge argument is unboxed before its terminator, so a conditional
 * edge (`br`/`switch`) loads it even on the untaken path: there, every argument of an `f64` parameter must itself be a
 * known `f64` (as edge-based inference proves for a join of f64 arms); an unconditional `jump` may rely on the target
 * parameter's own fact.
 */
// local
function xaAirH2lFpEdgesOkP(edges: unknown, ps: unknown, blocks: unknown, kmap: unknown): unknown {
  if ((edges === null)) {
    return true;
  } else {
    const edge = head(edges);
    const args = tail(edge);
    const term = xaAirBlkTerm(al_vec_ref(blocks, head(edge)));
    return (
      (xaListLen(args) === xaListLen(ps))
        ? (
          al_truthy(xaAirH2lFpAllVarsP(args))
            ? (
              al_truthy((al_equal(al_str(xaAirTermOp(term)), "jump") ? true : xaAirH2lFpArgsKnownP(args, ps, kmap)))
                ? xaAirH2lFpEdgesOkP(tail(edges), ps, blocks, kmap)
                : null
            )
            : null
        )
        : null
    );
  }
}

/** True when every edge argument bound to an `f64`-kind parameter is a known `f64` variable. */
export function xaAirH2lFpArgsKnownP(args: unknown, ps: unknown, kmap: unknown): unknown {
  if (((args === null) || (ps === null))) {
    return true;
  } else if ((al_equal(xaSbGetVal(nth(0n, head(ps)), kmap), "f64") &&
    (!(al_equal(xaSbGetVal(xaAirVOpArg1(head(args)), kmap), "f64"))))) {
    return null;
  } else {
    return xaAirH2lFpArgsKnownP(tail(args), tail(ps), kmap);
  }
}

/** Add a block's `val` parameters whose kind is `f64` to the candidate set. */
export function xaAirH2lFpCandParams(ps: unknown, kmap: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return acc;
  } else {
    const p = head(ps);
    return xaAirH2lFpCandParams(tail(ps), kmap, (
      (al_equal(al_str(nth(1n, p)), "val") && al_equal(xaSbGetVal(nth(0n, p), kmap), "f64"))
        ? xaSbPut(nth(0n, p), true, acc)
        : acc
    ));
  }
}

/**
 * Candidate parameters of non-entry, non-handler blocks (loop headers, and joins of two or more edges: a block with a
 * single incoming edge only renames its argument) that no instruction operand names and whose incoming edges all
 * pass one variable per parameter (see `xa-air-h2l-fp-edges-ok-p`).
 */
// local
function xaAirH2lFpCands(blocks: unknown, b: unknown, nb: unknown, emap: unknown, irefs: unknown, kmap: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return acc;
  } else {
    const blk = al_vec_ref(blocks, b);
    const bname = xaAirBlkName(blk);
    const ps = xaAirBlkParams(blk);
    const attrs = xaAirBlkAttrs(blk);
    const edges = xaSbGetVal(bname, emap);
    const ok = (
      pairp(ps)
        ? (
          pairp(edges)
            ? (
              al_truthy(al_or(xaAirVHasAttrP(attrs, "loop-header"), () => pairp(tail(edges))))
                ? (
                  (!(al_truthy(xaAirVHasAttrP(attrs, "handler"))))
                    ? ((xaSbGetVal(bname, irefs) === null) ? xaAirH2lFpEdgesOkP(edges, ps, blocks, kmap) : null)
                    : null
                )
                : null
            )
            : null
        )
        : null
    );
    return xaAirH2lFpCands(blocks, al_wrap((b + 1n)), nb, emap, irefs, kmap, (al_truthy(ok) ? xaAirH2lFpCandParams(ps, kmap, acc) : acc));
  }
}

/** Mark every candidate variable occurring anywhere in an operand stack (nested `blk-ref`/`sw-arm` included) as bad. */
export function xaAirH2lFpBadOps(stk: unknown, cands: unknown, bad: unknown): unknown {
  if ((stk === null)) {
    return bad;
  } else {
    const o = head(stk);
    const rem = tail(stk);
    if ((!pairp(o))) {
      return xaAirH2lFpBadOps(rem, cands, bad);
    } else if (al_eq(head(o), sym("var"))) {
      return xaAirH2lFpBadOps(rem, cands, (al_truthy(xaSbHasP(nth(1n, o), cands)) ? xaSbPut(nth(1n, o), true, bad) : bad));
    } else if (al_eq(head(o), sym("blk-ref"))) {
      return xaAirH2lFpBadOps(xaAppendFast(nth(2n, o), rem), cands, bad);
    } else if (al_eq(head(o), sym("sw-arm"))) {
      return xaAirH2lFpBadOps(cons(nth(2n, o), rem), cands, bad);
    } else {
      return xaAirH2lFpBadOps(rem, cands, bad);
    }
  }
}

/**
 * A candidate operand of a binary f64 op stays raw only when the other operand is known f64 (else the op's cold
 * runtime fallback would need the box).
 */
export function xaAirH2lFpBinOpnd(opnd: unknown, other: unknown, otherOrig: unknown, cands: unknown, kmap: unknown, bad: unknown): unknown {
  if ((al_eq(xaAirVOpTag(opnd), sym("var")) &&
    al_truthy(xaSbHasP(xaAirVOpArg1(opnd), cands)) &&
    (!(al_truthy(xaAirH2lOpIsKindP(other, kmap, "f64")) ||
      al_truthy(xaAirH2lOpIsKindP(otherOrig, kmap, "f64")))))) {
    return xaSbPut(xaAirVOpArg1(opnd), true, bad);
  } else {
    return bad;
  }
}

/**
 * Scan one block's instructions: candidates are fine as inline f64 consumer operands, bad anywhere else (a refinement
 * the H->L substitution collapses is no use; a narrowing one stays an instruction reading the box).
 */
export function xaAirH2lFpScanInsts(insts: unknown, i: unknown, n: unknown, subst: unknown, valtbl: unknown, cands: unknown, kmap: unknown, bad: unknown): unknown {
  if ((i >= n)) {
    return bad;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const origArgs = xaAirInstArgs(ins);
    const args = xaAirH2lSubstOps(origArgs, subst);
    const ck = ((al_equal(op, "h.check") &&
      al_truthy(xaAirH2lCheckKnownP(xaAirVOpArg1(nth(0n, args)), nth(1n, args), kmap))) ? sym("skip") : ((!(al_equal(op, "h.refine"))) ? xaAirH2lIsF64ConsumerOpP(op, args, xaAirInstDsts(ins), xaAirInstAttrs(ins), valtbl) : (al_truthy(xaAirH2lRefineNarrowsP(origArgs, kmap)) ? null : sym("skip"))));
    const nbad = ((al_eq(ck, sym("skip")) ||
      al_eq(ck, sym("unbox")) ||
      al_eq(ck, sym("sqrt")) ||
      al_eq(ck, sym("f64-to-str"))) ? bad : (al_eq(ck, sym("f64-set")) ? xaAirH2lFpBadOps([nth(1n, args), nth(2n, args)], cands, bad) : ((al_eq(ck, sym("f64-sc1")) || al_eq(ck, sym("f64-sc2"))) ? xaAirH2lFpBadOps(xaAirH2lF64vScRest(ck, args), cands, bad) : (al_eq(ck, sym("bin")) ? xaAirH2lFpBinOpnd(nth(2n, args), nth(1n, args), nth(1n, origArgs), cands, kmap, xaAirH2lFpBinOpnd(nth(1n, args), nth(2n, args), nth(2n, origArgs), cands, kmap, bad)) : xaAirH2lFpBadOps(args, cands, bad)))));
    return xaAirH2lFpScanInsts(insts, al_wrap((i + 1n)), n, subst, valtbl, cands, kmap, nbad);
  }
}

/**
 * Record the edge uses of one `blk-ref`: a candidate passed to a candidate parameter depends on it, to anything
 * else it is bad. Returns `(bad . deps)`.
 */
export function xaAirH2lFpEdgeUses(args: unknown, qs: unknown, cands: unknown, bad: unknown, deps: unknown): unknown {
  if ((args === null)) {
    return cons(bad, deps);
  } else {
    const a = head(args);
    const q = (pairp(qs) ? head(qs) : null);
    const v = (al_eq(xaAirVOpTag(a), sym("var")) ? xaAirVOpArg1(a) : null);
    if (((v === null) || (!(al_truthy(xaSbHasP(v, cands)))))) {
      return xaAirH2lFpEdgeUses(tail(args), (pairp(qs) ? tail(qs) : null), cands, bad, deps);
    } else if ((pairp(q) && al_truthy(xaSbHasP(nth(0n, q), cands)))) {
      return xaAirH2lFpEdgeUses(tail(args), tail(qs), cands, bad, xaSbPut(v, cons(nth(0n, q), xaSbGetVal(v, deps)), deps));
    } else {
      return xaAirH2lFpEdgeUses(tail(args), (pairp(qs) ? tail(qs) : null), cands, xaSbPut(v, true, bad), deps);
    }
  }
}

/**
 * Scan terminator operands: edges via `xa-air-h2l-fp-edge-uses`, a lone candidate under `ret` is fine, anything else
 * bad. Returns `(bad . deps)`.
 */
export function xaAirH2lFpScanTerm(ops: unknown, cands: unknown, bpm: unknown, bad: unknown, deps: unknown): unknown {
  if ((ops === null)) {
    return cons(bad, deps);
  } else {
    const o = head(ops);
    if ((pairp(o) && al_eq(head(o), sym("blk-ref")))) {
      const r = xaAirH2lFpEdgeUses(nth(2n, o), xaSbGetVal(nth(1n, o), bpm), cands, bad, deps);
      return xaAirH2lFpScanTerm(tail(ops), cands, bpm, head(r), tail(r));
    } else if ((pairp(o) && al_eq(head(o), sym("sw-arm")))) {
      return xaAirH2lFpScanTerm(cons(nth(2n, o), tail(ops)), cands, bpm, bad, deps);
    } else {
      return xaAirH2lFpScanTerm(tail(ops), cands, bpm, xaAirH2lFpBadOps([o], cands, bad), deps);
    }
  }
}

/** True for a terminator that leaves the function (`ret`, `tailcall`, `trap`). */
export function xaAirH2lFpExitOpP(top: unknown): unknown {
  return (al_equal(top, "ret") || (al_equal(top, "tailcall") || al_equal(top, "trap")));
}

/** Names of the blocks a terminator's operands branch to (`blk-ref`, also inside `sw-arm`). */
export function xaAirH2lFpTermSuccs(ops: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return acc;
  } else if ((pairp(head(ops)) && al_eq(head(head(ops)), sym("blk-ref")))) {
    return xaAirH2lFpTermSuccs(tail(ops), cons(nth(1n, head(ops)), acc));
  } else if ((pairp(head(ops)) && al_eq(head(head(ops)), sym("sw-arm")))) {
    return xaAirH2lFpTermSuccs(cons(nth(2n, head(ops)), tail(ops)), acc);
  } else {
    return xaAirH2lFpTermSuccs(tail(ops), acc);
  }
}

/** Successor names of a block (its terminator's branch targets). */
export function xaAirH2lFpBlkSuccs(blk: unknown): unknown {
  const term = xaAirBlkTerm(blk);
  if ((term === null)) {
    return null;
  } else {
    return xaAirH2lFpTermSuccs(xaAirTermArgs(term), null);
  }
}

/**
 * One backward pass adding to the final region `er` each block that leaves the function or (unless `exits-only`)
 * only branches into `er`. Returns `(er . changed)`.
 */
export function xaAirH2lFpErPass(blocks: unknown, b: unknown, exitsOnly: unknown, er: unknown, changed: unknown): unknown {
  if ((b < 0n)) {
    return cons(er, changed);
  } else {
    const blk = al_vec_ref(blocks, b);
    const bname = xaAirBlkName(blk);
    const term = xaAirBlkTerm(blk);
    const top = ((term === null) ? "" : al_str(xaAirTermOp(term)));
    const inP = (
      (!(term === null))
        ? (
          (!(al_truthy(xaSbHasP(bname, er))))
            ? al_or(
              xaAirH2lFpExitOpP(top),
              () => (
                (!al_truthy(exitsOnly))
                  ? (
                    (al_equal(top, "jump") || al_equal(top, "br") || al_equal(top, "switch"))
                      ? xaAirH2lFpAllInP(xaAirH2lFpBlkSuccs(blk), er)
                      : null
                  )
                  : null
              )
            )
            : null
        )
        : null
    );
    return xaAirH2lFpErPass(blocks, al_wrap((b - 1n)), exitsOnly, (al_truthy(inP) ? xaSbPut(bname, true, er) : er), (al_truthy(changed) ? changed : inP));
  }
}

/**
 * Final region: the blocks from which every path leaves the function without re-entering a cycle (least fixpoint of
 * `xa-air-h2l-fp-er-pass`), so each runs at most once per call. With instruction-level edges (`irefs`: `h.case` arms)
 * the terminators miss successors, so only the exit blocks themselves qualify.
 */
export function xaAirH2lFpEr(blocks: unknown, nb: unknown, irefs: unknown, er: unknown): unknown {
  const r = xaAirH2lFpErPass(blocks, al_wrap((nb - 1n)), al_bool((al_len(irefs) > 0n)), er, null);
  if ((al_truthy(tail(r)) && (al_len(irefs) === 0n))) {
    return xaAirH2lFpEr(blocks, nb, irefs, head(r));
  } else {
    return head(r);
  }
}

/** The final-region blocks reachable from the names of `stk`, as a set. */
export function xaAirH2lFpErReach(stk: unknown, blocks: unknown, bidx: unknown, er: unknown, seen: unknown): unknown {
  if ((stk === null)) {
    return seen;
  } else if ((al_truthy(xaSbHasP(head(stk), seen)) ||
    (!(al_truthy(xaSbHasP(head(stk), er)))) ||
    ((bidx.get(head(stk)) ?? null) === null))) {
    return xaAirH2lFpErReach(tail(stk), blocks, bidx, er, seen);
  } else {
    return xaAirH2lFpErReach(xaRevPrepend(xaAirH2lFpBlkSuccs(al_vec_ref(blocks, (bidx.get(head(stk)) ?? null))), tail(stk)), blocks, bidx, er, xaSbPut(head(stk), true, seen));
  }
}

/**
 * Box events of block `b`: the candidates its top re-boxes (`mat`) and the candidate its single-value `ret` returns
 * (`r1`). Each event boxes its value afresh when the value's memo is `nil` (its box was elided).
 */
export function xaAirH2lFpEvs(b: unknown, mat: unknown, r1: unknown): unknown {
  const ms = xaSbGetVal(b, mat);
  const rv = xaSbGetVal(b, r1);
  if (((rv === null) || al_truthy(xaAirH2lFpNameInP(rv, ms)))) {
    return ms;
  } else {
    return cons(rv, ms);
  }
}

/** Box events of every block of `bs`, prepended to `acc`. */
export function xaAirH2lFpEvsOf(bs: unknown, mat: unknown, r1: unknown, acc: unknown): unknown {
  if ((bs === null)) {
    return acc;
  } else {
    return xaAirH2lFpEvsOf(tail(bs), mat, r1, xaAppendFast(xaAirH2lFpEvs(head(bs), mat, r1), acc));
  }
}

/**
 * Keep one box per value on every path: resolve each two box events of one path (two of one block, or one of block
 * `u` and one of a final-region block `u` reaches; `us` are the event blocks) that may box one elided value. `anc`
 * maps each event candidate to its final-region ancestry and `al` holds the loop-region may-alias facts. Returns
 * `acc`, `(bad . mbox)`.
 */
export function xaAirH2lFpMatBad(us: unknown, mat: unknown, r1: unknown, anc: unknown, al: unknown, cands: unknown, ercs: unknown, blocks: unknown, bidx: unknown, er: unknown, acc: unknown): unknown {
  if ((us === null)) {
    return acc;
  } else {
    const evs = xaAirH2lFpEvs(head(us), mat, r1);
    const rs = mapKeys(xaAirH2lFpErReach(xaAirH2lFpBlkSuccs(al_vec_ref(blocks, (bidx.get(head(us)) ?? null))), blocks, bidx, er, new Map()));
    return xaAirH2lFpMatBad(tail(us), mat, r1, anc, al, cands, ercs, blocks, bidx, er, xaAirH2lFpPairBad(evs, evs, xaAirH2lFpEvsOf(rs, mat, r1, null), anc, al, cands, ercs, acc));
  }
}

/**
 * Resolve each event of `ps` against every other event of its block (`evs`) and every event of a later block
 * (`later`, where the same candidate counts too).
 */
export function xaAirH2lFpPairBad(ps: unknown, evs: unknown, later: unknown, anc: unknown, al: unknown, cands: unknown, ercs: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return acc;
  } else {
    return xaAirH2lFpPairBad(tail(ps), evs, later, anc, al, cands, ercs, xaAirH2lFpClashAll(head(ps), xaAirH2lFpDropName(head(ps), evs, later), anc, al, cands, ercs, acc));
  }
}

/** Resolve the events of `p` and of each name of `qs`. */
export function xaAirH2lFpClashAll(p: unknown, qs: unknown, anc: unknown, al: unknown, cands: unknown, ercs: unknown, acc: unknown): unknown {
  if ((qs === null)) {
    return acc;
  } else {
    return xaAirH2lFpClashAll(p, tail(qs), anc, al, cands, ercs, xaAirH2lFpClash(p, head(qs), anc, al, cands, ercs, acc));
  }
}

/**
 * Resolve two box events of `p` and `q`: when `q` is `p` the candidate stays boxed (`bad`, as before), else the
 * shared final-region ancestry and the origins of each loop-region alias between an ancestor of each keep their box
 * (`xa-air-h2l-fp-resolve`).
 */
export function xaAirH2lFpClash(p: unknown, q: unknown, anc: unknown, al: unknown, cands: unknown, ercs: unknown, acc: unknown): unknown {
  const pm = xaSbGetVal(p, anc);
  const ap = ((pm === null) ? [p] : mapKeys(pm));
  const aq = ((xaSbGetVal(q, anc) === null) ? xaSbPut(q, true, new Map()) : xaSbGetVal(q, anc));
  if (al_equal(p, q)) {
    return cons(xaSbPut(p, true, head(acc)), tail(acc));
  } else {
    return xaAirH2lFpAlClash(ap, mapKeys(aq), al, cands, ercs, xaAirH2lFpResolve(xaAirH2lFpInter(ap, aq, null), cands, ercs, acc));
  }
}

/** Resolve the origins of each loop-region alias between a name of `us` and a name of `vs`. */
export function xaAirH2lFpAlClash(us: unknown, vs: unknown, al: unknown, cands: unknown, ercs: unknown, acc: unknown): unknown {
  if ((us === null)) {
    return acc;
  } else {
    return xaAirH2lFpAlClash(tail(us), vs, al, cands, ercs, xaAirH2lFpAlClash1(head(us), vs, al, cands, ercs, acc));
  }
}

/** Resolve the origins of each loop-region alias between `u` and a name of `vs`. */
export function xaAirH2lFpAlClash1(u: unknown, vs: unknown, al: unknown, cands: unknown, ercs: unknown, acc: unknown): unknown {
  if ((vs === null)) {
    return acc;
  } else {
    const os = xaAirH2lFpAlGet(al, u, head(vs));
    return xaAirH2lFpAlClash1(u, tail(vs), al, cands, ercs, ((os === null) ? acc : xaAirH2lFpResolve(mapKeys(os), cands, ercs, acc)));
  }
}

/**
 * Give a box to each possible origin of a shared elided value among `xs`: a box producer keeps its box (`mbox`) and
 * a candidate defined outside the final region stays boxed (`bad`); a final-region candidate needs nothing, since
 * its own origins are among `xs` and it then carries their box as its memo. `acc` is `(bad . mbox)`.
 */
export function xaAirH2lFpResolve(xs: unknown, cands: unknown, ercs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else if ((!(al_truthy(xaSbHasP(head(xs), cands))))) {
    return xaAirH2lFpResolve(tail(xs), cands, ercs, cons(head(acc), xaSbPut(head(xs), true, tail(acc))));
  } else if (al_truthy(xaSbHasP(head(xs), ercs))) {
    return xaAirH2lFpResolve(tail(xs), cands, ercs, acc);
  } else {
    return xaAirH2lFpResolve(tail(xs), cands, ercs, cons(xaSbPut(head(xs), true, head(acc)), tail(acc)));
  }
}

/** The names of `xs` that set `m` holds, prepended to `acc`. */
export function xaAirH2lFpInter(xs: unknown, m: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else if (al_truthy(xaSbHasP(head(xs), m))) {
    return xaAirH2lFpInter(tail(xs), m, cons(head(xs), acc));
  } else {
    return xaAirH2lFpInter(tail(xs), m, acc);
  }
}

/** The names of `xs` other than `p`, prepended to `acc`. */
export function xaAirH2lFpDropName(p: unknown, xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else if (al_equal(p, head(xs))) {
    return xaAirH2lFpDropName(p, tail(xs), acc);
  } else {
    return xaAirH2lFpDropName(p, tail(xs), cons(head(xs), acc));
  }
}

/** Map each name of `ps` to its ancestor set along the reverse nil-flow edges `rdeps` (itself included). */
export function xaAirH2lFpAncMap(ps: unknown, rdeps: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return acc;
  } else if (al_truthy(xaSbHasP(head(ps), acc))) {
    return xaAirH2lFpAncMap(tail(ps), rdeps, acc);
  } else {
    return xaAirH2lFpAncMap(tail(ps), rdeps, xaSbPut(head(ps), xaAirH2lFpAnc([head(ps)], rdeps, new Map()), acc));
  }
}

/** The names reachable from the names of `stk` along `rdeps`, as a set. */
export function xaAirH2lFpAnc(stk: unknown, rdeps: unknown, seen: unknown): unknown {
  if ((stk === null)) {
    return seen;
  } else if (al_truthy(xaSbHasP(head(stk), seen))) {
    return xaAirH2lFpAnc(tail(stk), rdeps, seen);
  } else {
    return xaAirH2lFpAnc(xaRevPrepend(xaSbGetVal(head(stk), rdeps), tail(stk)), rdeps, xaSbPut(head(stk), true, seen));
  }
}

/**
 * Edge records `(src dst args)` of the function: source and target block names and the argument operands after
 * `subst`.
 */
export function xaAirH2lFpEdges(blocks: unknown, b: unknown, nb: unknown, subst: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return acc;
  } else {
    const blk = al_vec_ref(blocks, b);
    const term = xaAirBlkTerm(blk);
    return xaAirH2lFpEdges(blocks, al_wrap((b + 1n)), nb, subst, (
      (term === null)
        ? acc
        : xaAirH2lFpEdgesOps(xaAirH2lSubstOps(xaAirTermArgs(term), subst), xaAirBlkName(blk), acc)
    ));
  }
}

/** Add the edges of a terminator's `blk-ref`/`sw-arm` operands leaving block `sn`. */
export function xaAirH2lFpEdgesOps(ops: unknown, sn: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return acc;
  } else if ((pairp(head(ops)) && al_eq(head(head(ops)), sym("blk-ref")))) {
    return xaAirH2lFpEdgesOps(tail(ops), sn, cons([sn, nth(1n, head(ops)), nth(2n, head(ops))], acc));
  } else if ((pairp(head(ops)) && al_eq(head(head(ops)), sym("sw-arm")))) {
    return xaAirH2lFpEdgesOps(cons(nth(2n, head(ops)), tail(ops)), sn, acc);
  } else {
    return xaAirH2lFpEdgesOps(tail(ops), sn, acc);
  }
}

/**
 * `(param . arg)` pairs of one edge for the target parameters `ps` that are candidates with a variable argument,
 * prepended to `acc`.
 */
export function xaAirH2lFpEdgePairs(ps: unknown, args: unknown, cands: unknown, acc: unknown): unknown {
  if (((ps === null) || (args === null))) {
    return acc;
  } else {
    return xaAirH2lFpEdgePairs(tail(ps), tail(args), cands, (
      (al_truthy(xaSbHasP(nth(0n, head(ps)), cands)) && al_eq(xaAirVOpTag(head(args)), sym("var")))
        ? cons(cons(nth(0n, head(ps)), xaAirVOpArg1(head(args))), acc)
        : acc
    ));
  }
}

/**
 * Reverse nil-flow edges into final-region blocks, `q -> (v ...)`: a value `v` that may carry a `nil` memo (`ncap`:
 * a candidate or an elidable box producer) passed to candidate parameter `q`, unless the source block re-boxes `v`
 * first (it then passes that box as the memo). These blocks run at most once per call, so the edges are exact.
 */
export function xaAirH2lFpRdeps(es: unknown, bpm: unknown, er: unknown, cands: unknown, ncap: unknown, mat: unknown, acc: unknown): unknown {
  if ((es === null)) {
    return acc;
  } else {
    const e = head(es);
    return xaAirH2lFpRdeps(tail(es), bpm, er, cands, ncap, mat, (
      al_truthy(xaSbHasP(nth(1n, e), er))
        ? xaAirH2lFpRdepsPairs(xaAirH2lFpEdgePairs(xaSbGetVal(nth(1n, e), bpm), nth(2n, e), cands, null), ncap, xaSbGetVal(nth(0n, e), mat), acc)
        : acc
    ));
  }
}

/** Add the nil-flow `(param . arg)` pairs of one edge (`rb`: the candidates its source block re-boxes). */
export function xaAirH2lFpRdepsPairs(prs: unknown, ncap: unknown, rb: unknown, acc: unknown): unknown {
  if ((prs === null)) {
    return acc;
  } else if ((al_truthy(xaSbHasP(tail(head(prs)), ncap)) &&
    (!(al_truthy(xaAirH2lFpNameInP(tail(head(prs)), rb)))))) {
    return xaAirH2lFpRdepsPairs(tail(prs), ncap, rb, xaSbPut(head(head(prs)), cons(tail(head(prs)), xaSbGetVal(head(head(prs)), acc)), acc));
  } else {
    return xaAirH2lFpRdepsPairs(tail(prs), ncap, rb, acc);
  }
}

/** Origin set recorded for the may-alias fact of `x` and `y` in `al`, or nil. */
export function xaAirH2lFpAlGet(al: unknown, x: unknown, y: unknown): unknown {
  return xaSbGetVal(y, xaSbGetVal(x, al));
}

/** Add origin set `os` to the symmetric may-alias fact of `x` and `y`; returns `(al . changed)`. */
export function xaAirH2lFpAlAdd(al: unknown, x: unknown, y: unknown, os: unknown): unknown {
  const old = xaAirH2lFpAlGet(al, x, y);
  const nw = xaAirH2lFpSetAdd(mapKeys(os), ((old === null) ? new Map() : old));
  if (((!(old === null)) && (al_len(nw) === al_len(old)))) {
    return cons(al, null);
  } else {
    const al1 = xaSbPut(x, xaSbPut(y, nw, xaSbGetVal(x, al)), al);
    return cons(xaSbPut(y, xaSbPut(x, nw, xaSbGetVal(y, al1)), al1), true);
  }
}

/**
 * One pass of the loop-region may-alias analysis over the edges `es` into non-final blocks. Values that may carry a
 * `nil` memo alias (hold one elided box at once) as follows: two candidate parameters of the target when their edge
 * arguments are one value or alias, and a parameter and a value live at the target (defined in a strict dominator,
 * `dmap`) when its argument is or aliases that value. A fresh box producer of the loop body aliases nothing older,
 * so a parameter shifted into another one (the previous best kept as runner-up) is not an alias. Each fact records
 * the origins of the shared box. Returns `(al . changed)`.
 */
export function xaAirH2lFpAlPass(es: unknown, bpm: unknown, er: unknown, cands: unknown, ncap: unknown, dmap: unknown, blkidx: unknown, idom: unknown, al: unknown, changed: unknown): unknown {
  if ((es === null)) {
    return cons(al, changed);
  } else {
    const tn = nth(1n, head(es));
    const prs = (
      al_truthy(xaSbHasP(tn, er))
        ? null
        : xaAirH2lFpEdgePairs(xaSbGetVal(tn, bpm), nth(2n, head(es)), cands, null)
    );
    const r = xaAirH2lFpAlEdge(prs, prs, ncap, dmap, (blkidx.get(tn) ?? null), idom, al, null);
    return xaAirH2lFpAlPass(tail(es), bpm, er, cands, ncap, dmap, blkidx, idom, head(r), (al_truthy(changed) ? changed : tail(r)));
  }
}

/** Apply both alias rules to each `(param . arg)` pair of `ps` (`prs`: all pairs of the edge into block index `ti`). */
export function xaAirH2lFpAlEdge(ps: unknown, prs: unknown, ncap: unknown, dmap: unknown, ti: unknown, idom: unknown, al: unknown, changed: unknown): unknown {
  if ((ps === null)) {
    return cons(al, changed);
  } else {
    const y = head(head(ps));
    const a = tail(head(ps));
    const r1 = xaAirH2lFpAlR1(y, a, prs, ncap, al, changed);
    const am = xaSbGetVal(a, head(r1));
    const zs = ((!(al_truthy(xaSbHasP(a, ncap)))) ? null : ((am === null) ? [a] : cons(a, mapKeys(am))));
    const r2 = xaAirH2lFpAlR2(y, a, zs, prs, dmap, ti, idom, head(r1), tail(r1));
    return xaAirH2lFpAlEdge(tail(ps), prs, ncap, dmap, ti, idom, head(r2), tail(r2));
  }
}

/** Rule 1: parameter `y` (argument `a`) aliases each other parameter of the edge whose argument is `a` or aliases it. */
export function xaAirH2lFpAlR1(y: unknown, a: unknown, qs: unknown, ncap: unknown, al: unknown, changed: unknown): unknown {
  if ((qs === null)) {
    return cons(al, changed);
  } else {
    const a2 = tail(head(qs));
    const os = (al_equal(y, head(head(qs))) ? null : (al_equal(a, a2) ? (al_truthy(xaSbHasP(a, ncap)) ? xaSbPut(a, true, new Map()) : null) : xaAirH2lFpAlGet(al, a, a2)));
    const r = ((os === null) ? cons(al, null) : xaAirH2lFpAlAdd(al, y, head(head(qs)), os));
    return xaAirH2lFpAlR1(y, a, tail(qs), ncap, head(r), (al_truthy(changed) ? changed : tail(r)));
  }
}

/**
 * Rule 2: parameter `y` (argument `a`) aliases each value of `zs` (`a` itself, then the values aliasing it) that is
 * live at the target: not one of its parameters (`prs`) and defined in a strict dominator of block index `ti`.
 */
export function xaAirH2lFpAlR2(y: unknown, a: unknown, zs: unknown, prs: unknown, dmap: unknown, ti: unknown, idom: unknown, al: unknown, changed: unknown): unknown {
  if ((zs === null)) {
    return cons(al, changed);
  } else {
    const z = head(zs);
    const d = xaSbGetVal(z, dmap);
    const os = (((d === null) ||
      (ti === null) ||
      (d === ti) ||
      (!(al_truthy(xaAirVDomP(d, ti, idom)))) ||
      al_truthy(xaAirH2lFpPairNameP(z, prs))) ? null : (al_equal(z, a) ? xaSbPut(a, true, new Map()) : xaAirH2lFpAlGet(al, a, z)));
    const r = ((os === null) ? cons(al, null) : xaAirH2lFpAlAdd(al, y, z, os));
    return xaAirH2lFpAlR2(y, a, tail(zs), prs, dmap, ti, idom, head(r), (al_truthy(changed) ? changed : tail(r)));
  }
}

/** True when `z` is the parameter of some `(param . arg)` pair of `prs`. */
export function xaAirH2lFpPairNameP(z: unknown, prs: unknown): unknown {
  if ((prs === null)) {
    return null;
  } else if (al_equal(z, head(head(prs)))) {
    return true;
  } else {
    return xaAirH2lFpPairNameP(z, tail(prs));
  }
}

/** The loop-region may-alias facts: `xa-air-h2l-fp-al-pass` iterated to its fixpoint (facts and origins only grow). */
export function xaAirH2lFpAlFix(es: unknown, bpm: unknown, er: unknown, cands: unknown, ncap: unknown, dmap: unknown, blkidx: unknown, idom: unknown, al: unknown): unknown {
  const r = xaAirH2lFpAlPass(es, bpm, er, cands, ncap, dmap, blkidx, idom, al, null);
  if (al_truthy(tail(r))) {
    return xaAirH2lFpAlFix(es, bpm, er, cands, ncap, dmap, blkidx, idom, head(r));
  } else {
    return head(r);
  }
}

/**
 * Block index of each candidate parameter, added to `dmap` (which holds the box producers' blocks), and the set of
 * candidates whose block is in the final region. Returns `(dmap . ercs)`.
 */
export function xaAirH2lFpCandBlks(blocks: unknown, b: unknown, nb: unknown, cands: unknown, er: unknown, dmap: unknown, ercs: unknown): unknown {
  if ((b >= nb)) {
    return cons(dmap, ercs);
  } else {
    const blk = al_vec_ref(blocks, b);
    const r = xaAirH2lFpCandBlkPs(xaAirBlkParams(blk), b, xaSbHasP(xaAirBlkName(blk), er), cands, dmap, ercs);
    return xaAirH2lFpCandBlks(blocks, al_wrap((b + 1n)), nb, cands, er, head(r), tail(r));
  }
}

/** Record the candidates among one block's parameters `ps` (block index `b`, final region when `in-er`). */
export function xaAirH2lFpCandBlkPs(ps: unknown, b: unknown, inEr: unknown, cands: unknown, dmap: unknown, ercs: unknown): unknown {
  if ((ps === null)) {
    return cons(dmap, ercs);
  } else if (al_truthy(xaSbHasP(nth(0n, head(ps)), cands))) {
    return xaAirH2lFpCandBlkPs(tail(ps), b, inEr, cands, xaSbPut(nth(0n, head(ps)), b, dmap), (al_truthy(inEr) ? xaSbPut(nth(0n, head(ps)), true, ercs) : ercs));
  } else {
    return xaAirH2lFpCandBlkPs(tail(ps), b, inEr, cands, dmap, ercs);
  }
}

/**
 * Resolve the box events of the event blocks `us` (`xa-air-h2l-fp-mat-bad`); `pdef` maps each elidable box producer to
 * its block. Returns `(bad . mbox)`: `bad` extended with the candidates that stay boxed, and the producers that keep
 * their box.
 */
export function xaAirH2lFpEvBad(us: unknown, mat: unknown, r1: unknown, blocks: unknown, nb: unknown, blkidx: unknown, bpm: unknown, er: unknown, subst: unknown, cands: unknown, pdef: unknown, bad: unknown): unknown {
  const es = xaAirH2lFpEdges(blocks, 0n, nb, subst, null);
  const ncap = xaAirH2lFpSetAdd(mapKeys(pdef), xaAirH2lFpSetAdd(mapKeys(cands), new Map()));
  const cb = xaAirH2lFpCandBlks(blocks, 0n, nb, cands, er, xaAirH2lMergeMaps(mapKeys(pdef), pdef, new Map()), new Map());
  const anc = xaAirH2lFpAncMap(xaAirH2lFpEvsOf(us, mat, r1, null), xaAirH2lFpRdeps(es, bpm, er, cands, ncap, mat, new Map()), new Map());
  const al = xaAirH2lFpAlFix(es, bpm, er, cands, ncap, head(cb), blkidx, nth(2n, xaAirOptBlksPri(blocks, blkidx)), new Map());
  return xaAirH2lFpMatBad(us, mat, r1, anc, al, cands, tail(cb), blocks, blkidx, er, cons(bad, new Map()));
}

/** True when name `p` occurs in list `xs`. */
export function xaAirH2lFpNameInP(p: unknown, xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_equal(p, head(xs))) {
    return true;
  } else {
    return xaAirH2lFpNameInP(p, tail(xs));
  }
}

/**
 * Scan every block for candidate uses, returning `(bad deps rets mat r1)`: `rets` holds the candidates a single-value
 * `ret` returns, `r1` maps each such block to the candidate it returns, and `mat` maps each final-region (`er`) block
 * to the candidates it uses boxed. Such a block runs at most once per call, so it re-boxes the raw value there (once,
 * reusing the memo) instead of keeping the parameter boxed on every iteration.
 */
export function xaAirH2lFpScanBlks(blocks: unknown, b: unknown, nb: unknown, subst: unknown, valtbl: unknown, cands: unknown, kmap: unknown, bpm: unknown, er: unknown, bad: unknown, deps: unknown, rets: unknown, mat: unknown, r1: unknown): unknown {
  if ((b >= nb)) {
    return [bad, deps, rets, mat, r1];
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const term = xaAirBlkTerm(blk);
    const targs = ((term === null) ? null : xaAirH2lSubstOps(xaAirTermArgs(term), subst));
    const top = ((term === null) ? "" : al_str(xaAirTermOp(term)));
    const exitP = xaSbHasP(xaAirBlkName(blk), er);
    const bad1 = xaAirH2lFpScanInsts(insts, 0n, al_len(insts), subst, valtbl, cands, kmap, (al_truthy(exitP) ? new Map() : bad));
    const ret1 = (
      al_equal(top, "ret") &&
      (
        pairp(targs) &&
        (al_bool((tail(targs) === null)) && al_eq(xaAirVOpTag(head(targs)), sym("var")))
      )
    );
    const rv = (al_truthy(ret1) ? xaAirVOpArg1(head(targs)) : null);
    const r = ((term === null) ? cons(bad1, deps) : (al_truthy(ret1) ? cons(bad1, deps) : ((al_equal(top, "jump") || al_equal(top, "br") || al_equal(top, "switch")) ? xaAirH2lFpScanTerm(targs, cands, bpm, bad1, deps) : cons(xaAirH2lFpBadOps(targs, cands, bad1), deps))));
    const bm = (al_truthy(exitP) ? head(r) : null);
    return xaAirH2lFpScanBlks(blocks, al_wrap((b + 1n)), nb, subst, valtbl, cands, kmap, bpm, er, (al_truthy(exitP) ? bad : head(r)), tail(r), (al_truthy(ret1) ? xaSbPut(rv, true, rets) : rets), (((bm === null) || (al_len(bm) === 0n)) ? mat : xaSbPut(xaAirBlkName(blk), mapKeys(bm), mat)), ((al_truthy(ret1) && al_truthy(xaSbHasP(rv, cands))) ? xaSbPut(xaAirBlkName(blk), rv, r1) : r1));
  }
}

/** Add every candidate some exit block re-boxes to the set `acc` (those parameters carry a memo). */
export function xaAirH2lFpMatCands(ks: unknown, mat: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    return xaAirH2lFpMatCands(tail(ks), mat, xaAirH2lFpSetAdd(xaSbGetVal(head(ks), mat), acc));
  }
}

/** Add the names of a list to a set. */
export function xaAirH2lFpSetAdd(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xaAirH2lFpSetAdd(tail(xs), xaSbPut(head(xs), true, acc));
  }
}

/** Candidates that are neither bad nor (transitively) passed to a dropped candidate parameter. */
export function xaAirH2lFpKeep(names: unknown, bad: unknown, deps: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    return xaAirH2lFpKeep(tail(names), bad, deps, (al_truthy(xaSbHasP(head(names), bad)) ? acc : xaSbPut(head(names), true, acc)));
  }
}

/** Drop every kept candidate with a dependency outside the kept set; returns `(set . changed)`. */
export function xaAirH2lFpPrune(names: unknown, deps: unknown, keep: unknown, changed: unknown): unknown {
  if ((names === null)) {
    return cons(keep, changed);
  } else {
    const v = head(names);
    const ds = xaSbGetVal(v, deps);
    const ok = xaAirH2lFpAllInP(ds, keep);
    if ((al_truthy(ok) || (!(al_truthy(xaSbHasP(v, keep)))))) {
      return xaAirH2lFpPrune(tail(names), deps, keep, changed);
    } else {
      return xaAirH2lFpPrune(tail(names), deps, mapDel(keep, v), true);
    }
  }
}

/** True when every name of a list is in set `m`. */
export function xaAirH2lFpAllInP(xs: unknown, m: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if (al_truthy(xaSbHasP(head(xs), m))) {
    return xaAirH2lFpAllInP(tail(xs), m);
  } else {
    return null;
  }
}

/** Iterate `xa-air-h2l-fp-prune` to its fixpoint (each pass removes at least one name, so it terminates). */
export function xaAirH2lFpPruneFix(deps: unknown, keep: unknown): unknown {
  const r = xaAirH2lFpPrune(mapKeys(keep), deps, keep, null);
  if (al_truthy(tail(r))) {
    return xaAirH2lFpPruneFix(deps, head(r));
  } else {
    return head(r);
  }
}

/** Selected parameters that need a memo: those returned by a `ret`, and (transitively) those passed to one that does. */
export function xaAirH2lFpMemoFix(names: unknown, deps: unknown, keep: unknown, memo: unknown): unknown {
  const r = xaAirH2lFpMemoPass(names, deps, keep, memo, null);
  if (al_truthy(tail(r))) {
    return xaAirH2lFpMemoFix(names, deps, keep, head(r));
  } else {
    return head(r);
  }
}

/** One propagation pass of `xa-air-h2l-fp-memo-fix`; returns `(memo . changed)`. */
export function xaAirH2lFpMemoPass(names: unknown, deps: unknown, keep: unknown, memo: unknown, changed: unknown): unknown {
  if ((names === null)) {
    return cons(memo, changed);
  } else {
    const v = head(names);
    if ((al_truthy(xaSbHasP(v, memo)) ||
      (!(al_truthy(xaSbHasP(v, keep)))) ||
      (!(al_truthy(xaAirH2lFpAnyInP(xaSbGetVal(v, deps), memo)))))) {
      return xaAirH2lFpMemoPass(tail(names), deps, keep, memo, changed);
    } else {
      return xaAirH2lFpMemoPass(tail(names), deps, keep, xaSbPut(v, true, memo), true);
    }
  }
}

/** True when some name of a list is in set `m`. */
export function xaAirH2lFpAnyInP(xs: unknown, m: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_truthy(xaSbHasP(head(xs), m))) {
    return true;
  } else {
    return xaAirH2lFpAnyInP(tail(xs), m);
  }
}

/** Kept members of a candidate set. */
export function xaAirH2lFpOnlyKept(names: unknown, keep: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return acc;
  } else {
    return xaAirH2lFpOnlyKept(tail(names), keep, (al_truthy(xaSbHasP(head(names), keep)) ? xaSbPut(head(names), true, acc) : acc));
  }
}

/**
 * The f64 block parameters to unbox, the subset needing a memo (returned or re-boxed by an exit block), the
 * block-parameter index, the exit-block re-box map and the box producers that must keep their box (see
 * `xa-air-h2l-fp-mat-bad`; `pdef` maps each elidable producer to its block). Build the index only when at least one
 * candidate needs edge-use analysis, and run the box-event analysis only when some block boxes a candidate (`us`).
 */
// local
function xaAirH2lFpSelect(blocks: unknown, nb: unknown, blkidx: unknown, escan: unknown, kmap: unknown, subst: unknown, valtbl: unknown, pdef: unknown): unknown {
  const cands = xaAirH2lFpCands(blocks, 1n, nb, head(escan), tail(escan), kmap, new Map());
  if ((al_len(cands) === 0n)) {
    return [cands, new Map(), null, new Map(), new Map()];
  } else {
    const bpm = xaAirH2lFpBparams(blocks, 0n, nb, new Map());
    const er = xaAirH2lFpEr(blocks, nb, tail(escan), new Map());
    const r = xaAirH2lFpScanBlks(blocks, 0n, nb, subst, valtbl, cands, kmap, bpm, er, new Map(), new Map(), new Map(), new Map(), new Map());
    const deps = nth(1n, r);
    const mat = nth(3n, r);
    const r1 = nth(4n, r);
    const us = mapKeys(xaAirH2lFpSetAdd(mapKeys(r1), xaAirH2lFpSetAdd(mapKeys(mat), new Map())));
    const bm = (
      (us === null)
        ? cons(nth(0n, r), new Map())
        : xaAirH2lFpEvBad(us, mat, r1, blocks, nb, blkidx, bpm, er, subst, cands, pdef, nth(0n, r))
    );
    const keep = xaAirH2lFpPruneFix(deps, xaAirH2lFpKeep(mapKeys(cands), head(bm), deps, new Map()));
    const names = mapKeys(keep);
    const need = xaAirH2lFpMatCands(mapKeys(mat), mat, nth(2n, r));
    return [
      keep,
      xaAirH2lFpMemoFix(names, deps, keep, xaAirH2lFpOnlyKept(mapKeys(need), keep, new Map())),
      bpm,
      mat,
      tail(bm)
    ];
  }
}

/**
 * Assign fresh raw `f64` names (and memo `val` names where `memo` asks) to each selected parameter: returns
 * `((conv . seed) . st)` with `conv`: name -> (raw . memo-or-nil) and `seed`: name -> raw (the `f64-unbox-map` every
 * block starts with).
 */
export function xaAirH2lFpNames(names: unknown, memo: unknown, conv: unknown, seed: unknown, st: unknown): unknown {
  if ((names === null)) {
    return cons(cons(conv, seed), st);
  } else {
    const rr = xaAirH2lFreshVal(st);
    const mr = (al_truthy(xaSbHasP(head(names), memo)) ? xaAirH2lFreshVal(tail(rr)) : cons(null, tail(rr)));
    return xaAirH2lFpNames(tail(names), memo, xaSbPut(head(names), cons(head(rr), head(mr)), conv), xaSbPut(head(names), head(rr), seed), tail(mr));
  }
}

/**
 * Rewrite a block's parameters: each selected one becomes its raw `f64` parameter, and the memo `val` parameters are
 * appended in order.
 */
export function xaAirH2lFpBlockParams(ps: unknown, conv: unknown, pacc: unknown, macc: unknown): unknown {
  if ((ps === null)) {
    return xaAppendFast(reverse(pacc), reverse(macc));
  } else {
    const p = head(ps);
    const c = xaSbGetVal(nth(0n, p), conv);
    if ((c === null)) {
      return xaAirH2lFpBlockParams(tail(ps), conv, cons(p, pacc), macc);
    } else {
      return xaAirH2lFpBlockParams(tail(ps), conv, cons([head(c), "f64", null], pacc), ((tail(c) === null) ? macc : cons([tail(c), "val", null], macc)));
    }
  }
}

/**
 * Raw f64 operand and (when `want-memo`) memo operand for edge argument `a` into a selected parameter: a selected
 * parameter forwards its own pair; a value with a live unboxed register passes it (memo `nil` when its box was elided,
 * else the box); any other (known f64) value is loaded. Returns `((raw . memo) . st)`.
 */
export function xaAirH2lFpEdgeArg(a: unknown, conv: unknown, wantMemo: unknown, st: unknown): unknown {
  const v = xaAirVOpArg1(a);
  const c = xaSbGetVal(v, conv);
  const uv = xaSbGetVal(v, xaAirH2lStF64map(st));
  if ((!(c === null))) {
    return cons(cons([sym("var"), head(c)], (al_truthy(wantMemo) ? [sym("var"), tail(c)] : null)), st);
  } else if (((!(uv === null)) && al_truthy(xaSbHasP(v, xaAirH2lStElidebox(st))))) {
    if (al_truthy(wantMemo)) {
      const nr = xaAirH2lEmitFresh("val", "h.const", [[sym("imm-nil")]], st);
      return cons(cons([sym("var"), uv], [sym("var"), head(nr)]), tail(nr));
    } else {
      return cons(cons([sym("var"), uv], null), st);
    }
  } else if ((!(uv === null))) {
    return cons(cons([sym("var"), uv], a), st);
  } else {
    const lr = xaAirH2lEmitFresh("f64", "l.load", [[sym("imm-type"), "f64"], a, [sym("imm-i"), 3n]], st);
    return cons(cons([sym("var"), head(lr)], a), tail(lr));
  }
}

/**
 * Rewrite the arguments of one edge into a block with selected parameters (memo arguments appended in order).
 * Returns `(args . st)`.
 */
export function xaAirH2lFpEdgeArgs(args: unknown, qs: unknown, conv: unknown, racc: unknown, macc: unknown, st: unknown): unknown {
  if ((args === null)) {
    return cons(xaAppendFast(reverse(racc), reverse(macc)), st);
  } else {
    const a = head(args);
    const q = (pairp(qs) ? head(qs) : null);
    if ((pairp(q) && al_truthy(xaSbHasP(nth(0n, q), conv)))) {
      const wm = al_bool((!(tail(xaSbGetVal(nth(0n, q), conv)) === null)));
      const r = xaAirH2lFpEdgeArg(a, conv, wm, st);
      return xaAirH2lFpEdgeArgs(tail(args), tail(qs), conv, cons(head(head(r)), racc), (al_truthy(wm) ? cons(tail(head(r)), macc) : macc), tail(r));
    } else {
      return xaAirH2lFpEdgeArgs(tail(args), (pairp(qs) ? tail(qs) : null), conv, cons(a, racc), macc, st);
    }
  }
}

/** Rewrite the `blk-ref`/`sw-arm` operands of a terminator for targets with selected parameters. Returns `(ops . st)`. */
export function xaAirH2lFpTermOps(ops: unknown, conv: unknown, bpm: unknown, acc: unknown, st: unknown): unknown {
  if ((ops === null)) {
    return cons(reverse(acc), st);
  } else {
    const o = head(ops);
    if ((pairp(o) && al_eq(head(o), sym("blk-ref")))) {
      const r = xaAirH2lFpEdgeArgs(nth(2n, o), xaSbGetVal(nth(1n, o), bpm), conv, null, null, st);
      return xaAirH2lFpTermOps(tail(ops), conv, bpm, cons([sym("blk-ref"), nth(1n, o), head(r)], acc), tail(r));
    } else if ((pairp(o) &&
      al_eq(head(o), sym("sw-arm")) &&
      pairp(nth(2n, o)) &&
      al_eq(head(nth(2n, o)), sym("blk-ref")))) {
      const b = nth(2n, o);
      const r = xaAirH2lFpEdgeArgs(nth(2n, b), xaSbGetVal(nth(1n, b), bpm), conv, null, null, st);
      return xaAirH2lFpTermOps(tail(ops), conv, bpm, cons([sym("sw-arm"), nth(1n, o), [sym("blk-ref"), nth(1n, b), head(r)]], acc), tail(r));
    } else {
      return xaAirH2lFpTermOps(tail(ops), conv, bpm, cons(o, acc), st);
    }
  }
}

/**
 * Close the current block with a (substituted) terminator, unboxing edges into selected parameters; a `ret` of a
 * selected parameter returns its memo box when present and boxes the raw value otherwise.
 */
export function xaAirH2lFpClose(term: unknown, conv: unknown, bpm: unknown, st: unknown): unknown {
  const top = al_str(xaAirTermOp(term));
  const targs = xaAirTermArgs(term);
  const src = xaAirTermSrc(term);
  const tattrs = xaAirTermAttrs(term);
  const c = (
    (al_equal(top, "ret") &&
      pairp(targs) &&
      (tail(targs) === null) &&
      al_eq(xaAirVOpTag(head(targs)), sym("var")))
      ? xaSbGetVal(xaAirVOpArg1(head(targs)), conv)
      : null
  );
  if ((!(c === null))) {
    const wr = xaAirH2lEmitFresh("i64", "l.val.bits", [[sym("var"), tail(c)]], st);
    const cr = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(wr)], [sym("imm-i"), 7n]], tail(wr));
    const brb = xaAirH2lFreshBlk(tail(cr));
    const brr = xaAirH2lFreshBlk(tail(brb));
    const st1 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(cr), head(brb), null, head(brr), null, src), tail(brr));
    const st2 = xaAirH2lCloseBlk(
      xaAirMkTerm("ret", [[sym("var"), tail(c)]], src, tattrs),
      xaAirH2lOpenBlk(head(brr), null, null, st1)
    );
    const bxr = xaAirH2lBoxF64To(head(c), null, null, null, xaAirH2lOpenBlk(head(brb), null, null, st2));
    return xaAirH2lCloseBlk(xaAirMkTerm("ret", [[sym("var"), head(bxr)]], src, tattrs), tail(bxr));
  } else if ((al_equal(top, "jump") || al_equal(top, "br") || al_equal(top, "switch"))) {
    const r = xaAirH2lFpTermOps(targs, conv, bpm, null, st);
    return xaAirH2lCloseBlk(xaAirMkTerm(xaAirTermOp(term), head(r), src, tattrs), tail(r));
  } else {
    return xaAirH2lCloseBlk(term, st);
  }
}

/** Re-box, at the top of an exit block, each unboxed parameter of `ps` it uses boxed (see `xa-air-h2l-fp-mat-one`). */
export function xaAirH2lFpMatBlk(ps: unknown, conv: unknown, st: unknown): unknown {
  if ((ps === null)) {
    return st;
  } else if (al_truthy(xaSbHasP(head(ps), conv))) {
    return xaAirH2lFpMatBlk(tail(ps), conv, xaAirH2lFpMatOne(head(ps), xaSbGetVal(head(ps), conv), st));
  } else {
    return xaAirH2lFpMatBlk(tail(ps), conv, st);
  }
}

/**
 * Re-box unboxed parameter `p` (`c` = `(raw . memo-or-nil)`) once: its non-nil memo (the original box, keeping its
 * identity) or else a fresh box. The block's boxed uses of `p` read the box through the substitution map, and f64
 * consumers keep the raw register through `f64-unbox-map`.
 */
export function xaAirH2lFpMatOne(p: unknown, c: unknown, st: unknown): unknown {
  const src = xaAirH2lStSrc(st);
  const r = (
    (tail(c) === null)
      ? xaAirH2lBoxF64To(head(c), null, null, null, st)
      : (() => {
        const wr = xaAirH2lEmitFresh("i64", "l.val.bits", [[sym("var"), tail(c)]], st);
        const cr = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(wr)], [sym("imm-i"), 7n]], tail(wr));
        const brb = xaAirH2lFreshBlk(tail(cr));
        const brj = xaAirH2lFreshBlk(tail(brb));
        const jv = xaAirH2lFreshVal(tail(brj));
        const st1 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(cr), head(brb), null, head(brj), [tail(c)], src), tail(jv));
        const bxr = xaAirH2lBoxF64To(head(c), null, null, null, xaAirH2lOpenBlk(head(brb), null, null, st1));
        const st2 = xaAirH2lCloseBlk(xaAirH2lJumpTerm(head(brj), [head(bxr)], src), tail(bxr));
        return cons(head(jv), xaAirH2lOpenBlk(head(brj), [[head(jv), "val", null]], null, st2));
      })()
  );
  const st3 = tail(r);
  const st4 = xaAirH2lStSetKinds(st3, xaSbPut(head(r), "f64", xaAirH2lStKmap(st3)), xaAirH2lStDkmap(st3));
  return xaAirH2lStSetF64map(
    xaAirH2lStSetSubst(st4, xaSbPut(p, head(r), xaAirH2lStSubst(st4))),
    xaSbPut(head(r), head(c), xaAirH2lStF64map(st4))
  );
}

/** Lower all AIR-H instructions in a block's instruction vector sequentially into AIR-L. */
export function xaAirH2lInstsLoop(insts: unknown, i: unknown, n: unknown, valtbl: unknown, blocks: unknown, st: unknown): unknown {
  if ((i >= n)) {
    return st;
  } else {
    const ins0 = al_vec_ref(insts, i);
    const op0 = (vecp(ins0) ? al_vec_ref(ins0, 2n) : xaAirInstOp(ins0));
    const ins = (
      (al_equal(op0, "call.rt") || al_eq(op0, sym("call.rt")))
        ? xaAirH2lMaybeFxuseInst(ins0, insts, i, n, valtbl, blocks, st)
        : ins0
    );
    return xaAirH2lInstsLoop(insts, al_wrap((i + 1n)), n, valtbl, blocks, xaAirH2lInst(ins, valtbl, blocks, st));
  }
}

/**
 * Lower every basic block of a function from AIR-H to AIR-L, resetting `f64-unbox-map` per block (to the raw
 * registers of unboxed f64 parameters, `fp` = `(conv seed bpm mat)` or nil) and substituting terminator operands. An
 * exit block first re-boxes the unboxed parameters it uses boxed (`mat`, see `xa-air-h2l-fp-mat-one`).
 */
export function xaAirH2lBlksLoop(blocks: unknown, b: unknown, nb: unknown, valtbl: unknown, fp: unknown, up: unknown, seed: unknown, st: unknown): unknown {
  if ((b >= nb)) {
    return st;
  } else {
    const blk = al_vec_ref(blocks, b);
    const bname = xaAirBlkName(blk);
    const insts = xaAirBlkInsts(blk);
    const term = xaAirBlkTerm(blk);
    const bs = xaWordU64BlkSetup(bname, xaAirBlkParams(blk), xaAirBlkAttrs(blk), b, fp, up, seed, valtbl, st);
    const st1 = nth(0n, bs);
    const bvt = nth(1n, bs);
    const vs1 = xaAirH2lStVs(st1);
    const fz = ((vs1 === null) ? null : xaSbGetVal(b, al_vec_ref(vs1, 7n)));
    if ((!(fz === null))) {
      return xaAirH2lBlksLoop(blocks, al_wrap((b + 1n)), nb, valtbl, fp, up, seed, xaAirH2lStSetSubst(
        xaAirH2lEmitIsBr(fz, xaAirH2lVsLeave(b, xaAirH2lInstsLoop(insts, 0n, al_wrap((al_len(insts) - 1n)), bvt, blocks, st1))),
        xaAirH2lStSubst(st)
      ));
    } else {
      return xaAirH2lBlksLoopTerm(blocks, b, nb, valtbl, bvt, fp, up, seed, insts, term, st1, st);
    }
  }
}

/**
 * Value table for one exit block's instructions: each re-boxed parameter's box (its substitute) borrows the
 * parameter's own entry (a boxed `val` with its `f64` facts), so type and fact queries on the box still answer.
 */
export function xaAirH2lFpMatVt(ps: unknown, subst: unknown, valtbl: unknown): unknown {
  if ((ps === null)) {
    return valtbl;
  } else if (al_truthy(xaSbHasP(head(ps), subst))) {
    return xaAirH2lFpMatVt(tail(ps), subst, mapPut(valtbl, xaSbGetVal(head(ps), subst), (valtbl.get(head(ps)) ?? null)));
  } else {
    return xaAirH2lFpMatVt(tail(ps), subst, valtbl);
  }
}

/**
 * Lower block `b`'s instructions and its own terminator (the unfused path of `xa-air-h2l-blks-loop`), then continue;
 * `bvt` is the value table for this block's instructions (`valtbl` plus any re-boxed parameter).
 */
export function xaAirH2lBlksLoopTerm(blocks: unknown, b: unknown, nb: unknown, valtbl: unknown, bvt: unknown, fp: unknown, up: unknown, seed: unknown, insts: unknown, term: unknown, st1: unknown, st: unknown): unknown {
  const st2 = xaAirH2lVsLeave(b, xaAirH2lInstsLoop(insts, 0n, al_len(insts), bvt, blocks, st1));
  const sub2 = xaAirH2lStSubst(st2);
  const nterm = ((term === null) ? null : ((al_len(sub2) === 0n) ? term : (() => {
    const targs = xaAirTermArgs(term);
    const ntargs = xaAirH2lSubstOps(targs, sub2);
    if (al_eq(ntargs, targs)) {
      return term;
    } else {
      return xaAirMkTerm(xaAirTermOp(term), ntargs, xaAirTermSrc(term), xaAirTermAttrs(term));
    }
  })()));
  return xaAirH2lBlksLoop(blocks, al_wrap((b + 1n)), nb, valtbl, fp, up, seed, xaAirH2lStSetSubst(xaWordU64CloseBoth(nterm, fp, up, valtbl, blocks, st2), xaAirH2lStSubst(st)));
}

/** Append all deferred per-function shared cold trap blocks at the end of the lowered function. */
export function xaAirH2lEmitSharedTrapBlks(ents: unknown, st: unknown): unknown {
  if ((ents === null)) {
    return st;
  } else {
    const e = head(ents);
    return xaAirH2lEmitSharedTrapBlks(tail(ents), xaAirH2lEmitTrapBlk(head(tail(e)), head(e), tail(tail(e)), st));
  }
}

/** Root SSA name of a `var` operand through the refine/check substitution map, else nil. */
export function xaAirH2lVsRoot(op: unknown, subst: unknown): unknown {
  if (al_eq(xaAirVOpTag(op), sym("var"))) {
    return xaAirH2lResolveVar(xaAirVOpArg1(op), subst, 0n);
  } else {
    return null;
  }
}

/** Constant non-negative index `k` of an element-read index operand (a raw `i64` immediate or a constant fixnum). */
export function xaAirH2lVsConstIdx(io: unknown, valtbl: unknown, blocks: unknown): unknown {
  const isI64 = al_equal(xaAirVOpType(io, valtbl), "i64");
  return xaAirH2lConstNonnegIdx(
    io,
    isI64,
    (al_truthy(isI64) ? null : xaAirH2lConstFixnum(io, valtbl, blocks)),
    268435454n
  );
}

/**
 * True for the runtime length routines of a vector family whose result is the element count the header stores at
 * +3: exactly the quantity `vec-len`/`len` return and every element bounds check compares against.
 */
export function xaAirH2lVsTlenRtP(cn: unknown): unknown {
  return (
    al_equal(cn, "rt_b_vec_len") ||
    (
      al_equal(cn, "rt_b_f64_vec_len") ||
      (
        al_equal(cn, "rt_b_i64_vec_len") ||
        (
          al_equal(cn, "rt_b_f32_vec_len") ||
          (al_equal(cn, "rt_b_i32_vec_len") || al_equal(cn, "rt_b_u8_vec_len"))
        )
      )
    )
  );
}

/**
 * Kind a length routine verifies before returning the count, as the short tag the length keys carry: "gen" for
 * polymorphic `len` (which accepts strings, lists and maps and verifies no vector kind at all) and one tag per
 * vector family. Nil for anything that is not a length routine. Keys are partitioned by this tag so a length a
 * dominating read produced under one kind never stands in for a read that must still verify a different one.
 */
export function xaAirH2lVsLenKt(cn: unknown): unknown {
  if (al_equal(cn, "rt_b_len")) {
    return "gen";
  } else if (al_equal(cn, "rt_b_vec_len")) {
    return "vec";
  } else if (al_equal(cn, "rt_b_f64_vec_len")) {
    return "f64v";
  } else if (al_equal(cn, "rt_b_i64_vec_len")) {
    return "i64v";
  } else if (al_equal(cn, "rt_b_f32_vec_len")) {
    return "f32v";
  } else if (al_equal(cn, "rt_b_i32_vec_len")) {
    return "i32v";
  } else if (al_equal(cn, "rt_b_u8_vec_len")) {
    return "u8v";
  } else if (al_equal(cn, "rt_b_string_length")) {
    return "str";
  } else {
    return null;
  }
}

/**
 * Verified kind of a length-read descriptor tag, else nil for the element-read and `h.vec.new` tags. `h.vec.len`
 * ("L") verifies the plain vector kind exactly as `rt_b_vec_len` ("Nvec") does, so both carry "vec".
 */
export function xaAirH2lVsTagKt(tag: unknown): unknown {
  if (al_equal(tag, "L")) {
    return "vec";
  } else if (al_equal(tag, "Ngen")) {
    return "gen";
  } else if (al_equal(tag, "Nvec")) {
    return "vec";
  } else if (al_equal(tag, "Nf64v")) {
    return "f64v";
  } else if (al_equal(tag, "Ni64v")) {
    return "i64v";
  } else if (al_equal(tag, "Nf32v")) {
    return "f32v";
  } else if (al_equal(tag, "Ni32v")) {
    return "i32v";
  } else if (al_equal(tag, "Nu8v")) {
    return "u8v";
  } else if (al_equal(tag, "Nstr")) {
    return "str";
  } else {
    return null;
  }
}

/**
 * Kind tags of the typed length families, in key order: the facts a polymorphic `len` may soundly reuse, since
 * each one was established by a routine that proved its container kind before returning the element/byte count.
 */
export function xaAirH2lVsKindTags(): unknown {
  return ["vec", "f64v", "i64v", "f32v", "i32v", "u8v", "str"];
}

/**
 * True for the runtime element-read routines of a typed vector: a completed read proves the stored count
 * exceeds the index (unlike `rt_b_at` on a list, which yields nil past the end).
 */
export function xaAirH2lVsTrefRtP(cn: unknown): unknown {
  return (
    al_equal(cn, "rt_b_f64_vec_ref") ||
    (
      al_equal(cn, "rt_b_i64_vec_ref") ||
      (
        al_equal(cn, "rt_b_f32_vec_ref") ||
        (al_equal(cn, "rt_b_i32_vec_ref") || al_equal(cn, "rt_b_u8_vec_ref"))
      )
    )
  );
}

/**
 * Constant negative index `k` (`-1` = last element) of an element-read index operand, else nil. Only `vec-ref`
 * and the typed `*-vec-ref` routines resolve a negative index against the length, so only they use this.
 */
export function xaAirH2lVsNegIdx(io: unknown, valtbl: unknown, blocks: unknown): unknown {
  const isI64 = al_equal(xaAirVOpType(io, valtbl), "i64");
  const k = ((al_truthy(isI64) && al_eq(xaAirVOpTag(io), sym("imm-i"))) ? xaAirVOpArg1(io) : (al_truthy(isI64) ? null : (() => {
    const c = xaAirH2lConstFixnum(io, valtbl, blocks);
    if (pairp(c)) {
      return tail(c);
    } else {
      return null;
    }
  })()));
  if ((numberp(k) && (f64p(k) === null) && (k < 0n) && (k > -268435454n))) {
    return k;
  } else {
    return null;
  }
}

/**
 * Vector-read descriptor `(tag root k)` of a single-destination AIR-H instruction: "L" `h.vec.len`, "N<kind>" a
 * length routine tagged with the kind it verifies ("Ngen" polymorphic `rt_b_len`, "Nvec", "Nf64v", "Ni64v",
 * "Nf32v", "Ni32v", "Nu8v"), "R" constant-index `h.vec.ref`, "A" constant-index `rt_b_at`, "T" constant-index
 * typed `rt_b_*_vec_ref`, "G" negative constant-index `vec-ref` / typed `*-vec-ref`, "V" `h.vec.new`
 * (root = its result, k = its length).
 */
export function xaAirH2lVsDesc(op: unknown, ins: unknown, subst: unknown, valtbl: unknown, blocks: unknown): unknown {
  if ((!(al_equal(op, "call.rt") ||
    al_equal(op, "h.str.len") ||
    al_truthy(stringEqAt(op, 0n, "h.vec."))))) {
    return null;
  } else {
    const args = xaAirInstArgs(ins);
    const dsts = xaAirInstDsts(ins);
    if (((!pairp(dsts)) || pairp(tail(dsts)) || (!(al_equal(xaAirVDstType(head(dsts)), "val"))))) {
      return null;
    } else if (al_equal(op, "h.vec.len")) {
      const r = (pairp(args) ? xaAirH2lVsRoot(head(args), subst) : null);
      if ((r === null)) {
        return null;
      } else {
        return ["L", r, null];
      }
    } else if (al_equal(op, "h.str.len")) {
      const r = (pairp(args) ? xaAirH2lVsRoot(head(args), subst) : null);
      if ((r === null)) {
        return null;
      } else {
        return ["Nstr", r, null];
      }
    } else if (al_equal(op, "h.vec.ref")) {
      if ((pairp(args) && pairp(tail(args)))) {
        const r = xaAirH2lVsRoot(head(args), subst);
        const k = xaAirH2lVsConstIdx(nth(1n, args), valtbl, blocks);
        if ((r === null)) {
          return null;
        } else if ((!(k === null))) {
          return ["R", r, k];
        } else {
          const nk = xaAirH2lVsNegIdx(nth(1n, args), valtbl, blocks);
          if ((nk === null)) {
            return null;
          } else {
            return ["G", r, nk];
          }
        }
      } else {
        return null;
      }
    } else if (al_equal(op, "h.vec.new")) {
      return ["V", head(head(dsts)), xaListLen(args)];
    } else if ((al_equal(op, "call.rt") && pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-sym")))) {
      const cn = al_str(xaAirVOpArg1(head(args)));
      if (((!(xaAirH2lVsLenKt(cn) === null)) && (xaListLen(args) === 2n))) {
        const r = xaAirH2lVsRoot(nth(1n, args), subst);
        if ((r === null)) {
          return null;
        } else {
          return [("N" + xaAirH2lVsLenKt(cn)), r, null];
        }
      } else if ((al_equal(cn, "rt_b_at") && (xaListLen(args) === 3n))) {
        const r = xaAirH2lVsRoot(nth(1n, args), subst);
        const k = xaAirH2lVsConstIdx(nth(2n, args), valtbl, blocks);
        if (((r === null) || (k === null))) {
          return null;
        } else {
          return ["A", r, k];
        }
      } else if ((al_truthy(xaAirH2lVsTrefRtP(cn)) && (xaListLen(args) === 3n))) {
        const r = xaAirH2lVsRoot(nth(1n, args), subst);
        const k = xaAirH2lVsConstIdx(nth(2n, args), valtbl, blocks);
        if ((r === null)) {
          return null;
        } else if ((!(k === null))) {
          return ["T", r, k];
        } else {
          const nk = xaAirH2lVsNegIdx(nth(2n, args), valtbl, blocks);
          if ((nk === null)) {
            return null;
          } else {
            return ["G", r, nk];
          }
        }
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** In-place FBIP updates disable vector read reuse, but not length facts or header-subtag checks. */
export function xaAirH2lVsFbipP(op: unknown, args: unknown): unknown {
  return al_or(
    ((al_len(op) >= 6n) ? stringEqAt(op, al_wrap((al_len(op) - 6n)), ".reuse") : null),
    () => (
      al_equal(op, "call.rt")
        ? (
          pairp(args)
            ? (
              al_eq(xaAirVOpTag(head(args)), sym("imm-sym"))
                ? stringEqAt(al_str(xaAirVOpArg1(head(args))), 0n, "rt_fbip_")
                : null
            )
            : null
        )
        : null
    )
  );
}

/** Read-key string of descriptor tag `tag` on `root` (with constant index `k` for element reads). */
export function xaAirH2lVsKey(tag: unknown, root: unknown, k: unknown): unknown {
  if ((k === null)) {
    return xaCat3(tag, "|", root);
  } else {
    return xaCat5(tag, "|", root, "|", al_str(k));
  }
}

/** Defining AIR-H instruction of SSA value `vn` (via the value table), or nil for parameters and unknown values. */
export function xaAirH2lVsDefInst(vn: unknown, valtbl: unknown, blocks: unknown): unknown {
  const ve = xaAirVValEntry(vn, valtbl);
  if ((!pairp(ve))) {
    return null;
  } else {
    const t3 = tail(tail(tail(ve)));
    const vb = head(t3);
    const vi = head(tail(t3));
    if (((!numberp(vb)) || (!numberp(vi)) || (vb < 0n) || (vi < 0n) || (vb >= al_len(blocks)))) {
      return null;
    } else {
      const insts = xaAirBlkInsts(al_vec_ref(blocks, vb));
      if ((vi >= al_len(insts))) {
        return null;
      } else {
        return al_vec_ref(insts, vi);
      }
    }
  }
}

/** Relation of a comparison opcode on fixnums as 'ge/'gt/'le/'lt/'eq, else nil. */
export function xaAirH2lVsRel(op: unknown): unknown {
  if ((al_equal(op, "h.fx.ge") || al_equal(op, "h.ge"))) {
    return sym("ge");
  } else if ((al_equal(op, "h.fx.gt") || al_equal(op, "h.gt"))) {
    return sym("gt");
  } else if ((al_equal(op, "h.fx.le") || al_equal(op, "h.le"))) {
    return sym("le");
  } else if ((al_equal(op, "h.fx.lt") || al_equal(op, "h.lt"))) {
    return sym("lt");
  } else if ((al_equal(op, "h.fx.eq") || al_equal(op, "h.num.eq") || al_equal(op, "h.eq"))) {
    return sym("eq");
  } else {
    return null;
  }
}

/** Relation with its operands swapped. */
export function xaAirH2lVsFlip(rel: unknown): unknown {
  if (al_eq(rel, sym("ge"))) {
    return sym("le");
  } else if (al_eq(rel, sym("gt"))) {
    return sym("lt");
  } else if (al_eq(rel, sym("le"))) {
    return sym("ge");
  } else if (al_eq(rel, sym("lt"))) {
    return sym("gt");
  } else {
    return rel;
  }
}

/** Raise the proven minimum length of `root` in `ml` to `n` (bounds below 1 prove nothing). */
export function xaAirH2lVsRaise(root: unknown, n: unknown, ml: unknown): unknown {
  const old = xaSbGetVal(root, ml);
  if (((n < 1n) || ((!(old === null)) && (old >= n)))) {
    return ml;
  } else {
    return xaSbPut(root, n, ml);
  }
}

/**
 * Key of the exact-length fact of `root` under verified kind `kt` in the length-fact map (`E|<kt>|<root>`): the
 * length read of `root` on this edge is exactly `N`, not merely at least `N`, and the routine that proved it
 * verified kind `kt`. Partitioning by kind keeps a fact a polymorphic `len` (or one vector family) established
 * from folding a read that must still verify a different kind. `P|` and `A|` (`at` reads) share the same map.
 */
export function xaAirH2lVsExactKey(root: unknown, kt: unknown): unknown {
  return xaCat4("E|", kt, "|", root);
}

/**
 * Record `length(root) == n` as verified under kind `kt` (a `len == N` branch edge, or the exact size of an
 * `h.vec.new`). A later contradictory fact of the same kind simply replaces this one: it dominates, and two
 * different exact lengths of one value make the code holding both unreachable.
 */
export function xaAirH2lVsSetExact(root: unknown, kt: unknown, n: unknown, ml: unknown): unknown {
  if (((root === null) || (kt === null) || (n < 0n))) {
    return ml;
  } else {
    return xaSbPut(xaAirH2lVsExactKey(root, kt), n, ml);
  }
}

/** Exact length proven for `root` under verified kind `kt`, else nil. */
export function xaAirH2lVsExactGet(root: unknown, kt: unknown, ml: unknown): unknown {
  if (((root === null) || (kt === null))) {
    return null;
  } else {
    return xaSbGetVal(xaAirH2lVsExactKey(root, kt), ml);
  }
}

/**
 * Exact length proven for `root` under any kind in `kts`, else nil. Only a read whose own verification is implied
 * by the fact's kind may use this: a fact of any vector family proves both the kind and the element count a
 * polymorphic `len` would return, and every negative constant index resolves against that same count once the
 * read's own kind check has passed.
 */
export function xaAirH2lVsExactAny(root: unknown, kts: unknown, ml: unknown): unknown {
  if (((root === null) || (kts === null))) {
    return null;
  } else {
    const v = xaAirH2lVsExactGet(root, head(kts), ml);
    if ((v === null)) {
      return xaAirH2lVsExactAny(root, tail(kts), ml);
    } else {
      return v;
    }
  }
}

/**
 * Exact length of `root` proven under any kind: the polymorphic fact first, then each vector family's. Only a read
 * whose own verification the fact's kind implies may use it: every family's fact proves both the kind and the
 * element count `len` returns, and a negative constant index resolves against that count once the read's own kind
 * check has passed.
 */
export function xaAirH2lVsExactAnyKind(root: unknown, ml: unknown): unknown {
  const g = xaAirH2lVsExactGet(root, "gen", ml);
  if ((g === null)) {
    return xaAirH2lVsExactAny(root, xaAirH2lVsKindTags(), ml);
  } else {
    return g;
  }
}

/** Minimum length implied by `len REL k` having truth value `truth` (nil when it bounds nothing from below). */
export function xaAirH2lVsBound(rel: unknown, truth: unknown, k: unknown): unknown {
  if ((al_truthy(truth) && (al_eq(rel, sym("ge")) || al_eq(rel, sym("eq"))))) {
    return k;
  } else if ((al_truthy(truth) && al_eq(rel, sym("gt")))) {
    return al_wrap((k + 1n));
  } else if (((!al_truthy(truth)) && al_eq(rel, sym("lt")))) {
    return k;
  } else if (((!al_truthy(truth)) && al_eq(rel, sym("le")))) {
    return al_wrap((k + 1n));
  } else {
    return null;
  }
}

/**
 * Add the length facts of branch condition `c-op` taking value `truth`: a comparison of a length read (`lenof` maps
 * length-read results to `(root . kind)`, the value read and the kind that read verified) with a fixnum constant
 * raises the minimum length, and a true `len == N` edge also pins the exact length under that kind (which folds
 * later length reads verifying the same kind, and proves constant indices in bounds).
 */
export function xaAirH2lVsCondFact(cOp: unknown, truth: unknown, valtbl: unknown, blocks: unknown, lenof: unknown, ml: unknown): unknown {
  const ins = (
    al_eq(xaAirVOpTag(cOp), sym("var"))
      ? xaAirH2lVsDefInst(xaAirVOpArg1(cOp), valtbl, blocks)
      : null
  );
  if ((ins === null)) {
    return ml;
  } else {
    const rel = xaAirH2lVsRel(al_str(xaAirInstOp(ins)));
    const args = xaAirInstArgs(ins);
    if (((rel === null) || (!(xaListLen(args) === 2n)))) {
      return ml;
    } else {
      const a = nth(0n, args);
      const b = nth(1n, args);
      const ra = (al_eq(xaAirVOpTag(a), sym("var")) ? xaSbGetVal(xaAirVOpArg1(a), lenof) : null);
      const rb = (al_eq(xaAirVOpTag(b), sym("var")) ? xaSbGetVal(xaAirVOpArg1(b), lenof) : null);
      const kb = ((ra === null) ? null : xaAirH2lConstFixnum(b, valtbl, blocks));
      const ka = (((!(ra === null)) || (rb === null)) ? null : xaAirH2lConstFixnum(a, valtbl, blocks));
      const rp = ((kb === null) ? rb : ra);
      const root = ((rp === null) ? null : head(rp));
      const kt = ((rp === null) ? null : tail(rp));
      const rel2 = ((kb === null) ? xaAirH2lVsFlip(rel) : rel);
      const kc = ((kb === null) ? ka : kb);
      const k = ((kc === null) ? null : tail(kc));
      const n = ((k === null) ? null : xaAirH2lVsBound(rel2, truth, k));
      const ml1 = (((n === null) || (root === null)) ? ml : xaAirH2lVsRaise(root, n, ml));
      if ((al_truthy(truth) && al_eq(rel2, sym("eq")) && (!(k === null)) && (k >= 0n))) {
        return xaAirH2lVsSetExact(root, kt, k, ml1);
      } else {
        return ml1;
      }
    }
  }
}

/**
 * Length facts on entry to block `b` from its single predecessor `p`'s `br` terminator: the constant length bounds of
 * `xa-air-h2l-vs-cond-fact`, then the relational facts of `xa-air-h2l-bce-cond-fact`.
 */
export function xaAirH2lVsEdgeFact(p: unknown, b: unknown, blocks: unknown, subst: unknown, valtbl: unknown, lenof: unknown, ml: unknown): unknown {
  const term = xaAirBlkTerm(al_vec_ref(blocks, p));
  const targs = ((term === null) ? null : xaAirTermArgs(term));
  if (((term === null) ||
    (!(al_equal(al_str(xaAirTermOp(term)), "br"))) ||
    (!(xaListLen(targs) === 3n)) ||
    (!(al_eq(xaAirVOpTag(nth(1n, targs)), sym("blk-ref")))) ||
    (!(al_eq(xaAirVOpTag(nth(2n, targs)), sym("blk-ref")))))) {
    return ml;
  } else {
    const bname = xaAirBlkName(al_vec_ref(blocks, b));
    const tn = nth(1n, nth(1n, targs));
    const fname = nth(1n, nth(2n, targs));
    const truth = ((al_equal(tn, bname) && (!(al_equal(fname, bname)))) ? true : ((al_equal(fname, bname) && (!(al_equal(tn, bname)))) ? sym("f") : null));
    if ((truth === null)) {
      return ml;
    } else {
      const tv = al_eq(truth, true);
      return xaAirH2lBceCondFact(nth(0n, targs), tv, subst, valtbl, blocks, lenof, xaAirH2lVsCondFact(nth(0n, targs), tv, valtbl, blocks, lenof, ml));
    }
  }
}

/**
 * Truth of comparison `ins` (a length read against a fixnum constant, either operand order) implied by the proven
 * minimum lengths `ml` (lengths are never negative): 't, 'f, or nil when undecided. Only plain `ml` keys count: the
 * `A|` keys that `at` reads raise do not bound list lengths (`at` past a list's end yields nil).
 */
export function xaAirH2lVsCmpTruth(op: unknown, ins: unknown, valtbl: unknown, blocks: unknown, lenof: unknown, ml: unknown): unknown {
  const rel = xaAirH2lVsRel(op);
  const args = xaAirInstArgs(ins);
  const dsts = xaAirInstDsts(ins);
  if (((rel === null) ||
    (!(xaListLen(args) === 2n)) ||
    (!pairp(dsts)) ||
    pairp(tail(dsts)) ||
    (!(al_equal(xaAirVDstType(head(dsts)), "b1"))))) {
    return null;
  } else {
    const a = nth(0n, args);
    const b = nth(1n, args);
    const ra = (al_eq(xaAirVOpTag(a), sym("var")) ? xaSbGetVal(xaAirVOpArg1(a), lenof) : null);
    const rb = (
      ((ra === null) && al_eq(xaAirVOpTag(b), sym("var")))
        ? xaSbGetVal(xaAirVOpArg1(b), lenof)
        : null
    );
    const kc = ((!(ra === null)) ? xaAirH2lConstFixnum(b, valtbl, blocks) : ((!(rb === null)) ? xaAirH2lConstFixnum(a, valtbl, blocks) : null));
    if ((kc === null)) {
      return null;
    } else {
      const r = ((ra === null) ? xaAirH2lVsFlip(rel) : rel);
      const m0 = xaSbGetVal(head(((ra === null) ? rb : ra)), ml);
      const m = ((m0 === null) ? 0n : m0);
      const k = tail(kc);
      if ((al_eq(r, sym("ge")) && (m >= k))) {
        return true;
      } else if ((al_eq(r, sym("gt")) && (m > k))) {
        return true;
      } else if ((al_eq(r, sym("lt")) && (m >= k))) {
        return sym("f");
      } else if ((al_eq(r, sym("le")) && (m > k))) {
        return sym("f");
      } else if ((al_eq(r, sym("eq")) && (m > k))) {
        return sym("f");
      } else {
        return null;
      }
    }
  }
}

/**
 * Extract the `var` operand when `c-op` is `l.eq (l.and (l.load i64 v -5) 248) 104`, proving `v` is a plain
 * tag-5 boxed vector (subtag 104); returns its resolved root name or nil.
 */
export function xaAirH2lVsPlainCondRoot(cOp: unknown, subst: unknown, valtbl: unknown, blocks: unknown): unknown {
  const cins = (
    al_eq(xaAirVOpTag(cOp), sym("var"))
      ? xaAirH2lVsDefInst(xaAirVOpArg1(cOp), valtbl, blocks)
      : null
  );
  if (((cins === null) ||
    (!(al_equal(al_str(xaAirInstOp(cins)), "l.eq"))) ||
    (!(xaListLen(xaAirInstArgs(cins)) === 2n)))) {
    return null;
  } else {
    const ca = xaAirInstArgs(cins);
    const subOp = ((al_eq(xaAirVOpTag(nth(1n, ca)), sym("imm-i")) && al_equal(xaAirVOpArg1(nth(1n, ca)), 104n)) ? nth(0n, ca) : ((al_eq(xaAirVOpTag(nth(0n, ca)), sym("imm-i")) && al_equal(xaAirVOpArg1(nth(0n, ca)), 104n)) ? nth(1n, ca) : null));
    const sins = (
      ((!(subOp === null)) && al_eq(xaAirVOpTag(subOp), sym("var")))
        ? xaAirH2lVsDefInst(xaAirVOpArg1(subOp), valtbl, blocks)
        : null
    );
    if (((sins === null) ||
      (!(al_equal(al_str(xaAirInstOp(sins)), "l.and"))) ||
      (!(xaListLen(xaAirInstArgs(sins)) === 2n)))) {
      return null;
    } else {
      const sa = xaAirInstArgs(sins);
      const hdrOp = ((al_eq(xaAirVOpTag(nth(1n, sa)), sym("imm-i")) && al_equal(xaAirVOpArg1(nth(1n, sa)), 248n)) ? nth(0n, sa) : ((al_eq(xaAirVOpTag(nth(0n, sa)), sym("imm-i")) && al_equal(xaAirVOpArg1(nth(0n, sa)), 248n)) ? nth(1n, sa) : null));
      const hins = (
        ((!(hdrOp === null)) && al_eq(xaAirVOpTag(hdrOp), sym("var")))
          ? xaAirH2lVsDefInst(xaAirVOpArg1(hdrOp), valtbl, blocks)
          : null
      );
      if (((!(hins === null)) &&
        al_equal(al_str(xaAirInstOp(hins)), "l.load") &&
        (xaListLen(xaAirInstArgs(hins)) === 3n) &&
        al_truthy((() => {
          const ha = xaAirInstArgs(hins);
          return (
            al_eq(xaAirVOpTag(nth(0n, ha)), sym("imm-type")) &&
            (
              al_equal(al_str(xaAirVOpArg1(nth(0n, ha))), "i64") &&
              (al_eq(xaAirVOpTag(nth(2n, ha)), sym("imm-i")) && al_equal(xaAirVOpArg1(nth(2n, ha)), -5n))
            )
          );
        })()))) {
        return xaAirH2lVsRoot(nth(1n, xaAirInstArgs(hins)), subst);
      } else {
        return null;
      }
    }
  }
}

/** Plain-vector (`subtag 104`) edge facts on entry to block `b` from its single predecessor `p`'s `br` terminator. */
export function xaAirH2lVsEdgePlain(p: unknown, b: unknown, blocks: unknown, subst: unknown, valtbl: unknown, plain: unknown): unknown {
  const term = xaAirBlkTerm(al_vec_ref(blocks, p));
  const targs = ((term === null) ? null : xaAirTermArgs(term));
  if (((term === null) ||
    (!(al_equal(al_str(xaAirTermOp(term)), "br"))) ||
    (!(xaListLen(targs) === 3n)) ||
    (!(al_eq(xaAirVOpTag(nth(1n, targs)), sym("blk-ref")))) ||
    (!(al_eq(xaAirVOpTag(nth(2n, targs)), sym("blk-ref")))))) {
    return plain;
  } else {
    const bname = xaAirBlkName(al_vec_ref(blocks, b));
    const tn = nth(1n, nth(1n, targs));
    const fname = nth(1n, nth(2n, targs));
    if ((al_equal(tn, bname) && (!(al_equal(fname, bname))))) {
      const pr = xaAirH2lVsPlainCondRoot(nth(0n, targs), subst, valtbl, blocks);
      if ((pr === null)) {
        return plain;
      } else {
        return xaSbPut(pr, true, plain);
      }
    } else {
      return plain;
    }
  }
}

/** Extract vector root for dynamic-index `h.vec.ref` / `rt_b_at` (for recording plain-vec reads). */
export function xaAirH2lVsDynVecRoot(ins: unknown, subst: unknown): unknown {
  const op0 = xaAirInstOp(ins);
  const op = (stringp(op0) ? op0 : al_str(op0));
  const args = xaAirInstArgs(ins);
  const dsts = xaAirInstDsts(ins);
  if (((!pairp(dsts)) || pairp(tail(dsts)) || (!(al_equal(xaAirVDstType(head(dsts)), "val"))))) {
    return null;
  } else if ((al_equal(op, "h.vec.ref") && pairp(args))) {
    return xaAirH2lVsRoot(head(args), subst);
  } else if ((al_equal(op, "call.rt") &&
    (xaListLen(args) === 3n) &&
    al_eq(xaAirVOpTag(head(args)), sym("imm-sym")) &&
    al_equal(al_str(xaAirVOpArg1(head(args))), "rt_b_at"))) {
    return xaAirH2lVsRoot(nth(1n, args), subst);
  } else {
    return null;
  }
}

/** Collect resolved SSA variable names of `h.vec.new` arguments (<= 12 elements, all `'var`), or nil. */
export function xaAirH2lVsVnArgs(args: unknown, subst: unknown, cse: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return xaAirListToVec(reverse(acc));
  } else if ((!(al_eq(xaAirVOpTag(head(args)), sym("var"))))) {
    return null;
  } else {
    const r0 = xaAirH2lResolveVar(xaAirVOpArg1(head(args)), subst, 0n);
    const r1 = xaAirH2lResolveVar(r0, cse, 0n);
    return xaAirH2lVsVnArgs(tail(args), subst, cse, cons(r1, acc));
  }
}

/**
 * Recognize `(l.load (imm-type "val") v (imm-i off))` at a plain-vector element slot (`off = 11 + 8*k`, `k >= 0`),
 * returning `(root . k)` or nil.
 */
export function xaAirH2lVsVloadSlot(ins: unknown, subst: unknown): unknown {
  const op0 = xaAirInstOp(ins);
  const op = (stringp(op0) ? op0 : al_str(op0));
  const dsts = xaAirInstDsts(ins);
  const args = xaAirInstArgs(ins);
  if ((al_equal(op, "l.load") &&
    pairp(dsts) &&
    (tail(dsts) === null) &&
    al_equal(xaAirVDstType(head(dsts)), "val") &&
    (xaListLen(args) === 3n) &&
    al_eq(xaAirVOpTag(nth(0n, args)), sym("imm-type")) &&
    al_equal(al_str(xaAirVOpArg1(nth(0n, args))), "val") &&
    al_eq(xaAirVOpTag(nth(1n, args)), sym("var")) &&
    al_eq(xaAirVOpTag(nth(2n, args)), sym("imm-i")))) {
    const off = xaAirVOpArg1(nth(2n, args));
    if ((numberp(off) && (!f64p(off)) && (off >= 11n) && ((al_wrap((off - 11n)) & 7n) === 0n))) {
      return cons(xaAirH2lVsRoot(nth(1n, args), subst), (al_wrap((off - 11n)) >> 3n));
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** True when a call, raw write, volatile read or fence invalidates heap-vector forwarding. */
export function xaAirH2lVsCallClobbersP(ins: unknown): unknown {
  const op0 = xaAirInstOp(ins);
  const op = (stringp(op0) ? op0 : al_str(op0));
  if ((al_equal(op, "call") ||
    al_equal(op, "call.clo") ||
    al_equal(op, "call.u") ||
    al_equal(op, "h.mv.call") ||
    al_equal(op, "l.store") ||
    al_equal(op, "l.storex") ||
    al_equal(op, "l.store.rel") ||
    al_equal(op, "l.store.sc") ||
    al_equal(op, "l.store.wb") ||
    al_equal(op, "l.store.vol") ||
    al_equal(op, "l.load.vol") ||
    al_equal(op, "l.fence"))) {
    return true;
  } else if (al_equal(op, "call.rt")) {
    const args = xaAirInstArgs(ins);
    const cn = (
      (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-sym")))
        ? al_str(xaAirVOpArg1(head(args)))
        : ""
    );
    return al_bool((!(al_equal(cn, "rt_b_at") ||
      al_equal(cn, "rt_b_len") ||
      al_equal(cn, "rt_b_vec_len") ||
      al_equal(cn, "rt_b_vec_ref") ||
      al_equal(cn, "rt_b_string_length") ||
      al_equal(cn, "rt_b_char_code_at"))));
  } else {
    return null;
  }
}

/** Look up an intra-block forwarded element variable from `vne` (`root -> elem-vec`) for slot `k`, else nil. */
export function xaAirH2lVsVneGet(root: unknown, k: unknown, vne: unknown): unknown {
  if (((al_len(vne) === 0n) || (root === null) || (k === null) || (k < 0n))) {
    return null;
  } else {
    const ev = xaSbGetVal(root, vne);
    if (((!(ev === null)) && (k < al_len(ev)))) {
      return al_vec_ref(ev, k);
    } else {
      return null;
    }
  }
}

/**
 * Walk one block's instructions with the reads available (`avail`: key -> result), length bounds (`ml`),
 * proven plain-vector (`subtag 104`) set (`plain`), and intra-block `h.vec.new` elements (`vne`).
 * `acc` is `(vec cse inb lenof cmpk plain-insts)`. Returns `((list avail ml plain) . acc)`.
 * True when element read `tag` on `root` may stand in for a dominated identical read: never for `at` ("A": each read
 * of a packed float or wide i64 element boxes afresh), and for `h.vec.ref` ("R") only on a vector this function built
 * with `h.vec.new` (marked `P|root` in `ml`: its slots hold values, whereas a raw f64 struct field boxes afresh).
 */
export function xaAirH2lVsReuseP(tag: unknown, root: unknown, ml: unknown): unknown {
  return (al_equal(tag, "R") && al_bool((!(xaSbGetVal(("P|" + root), ml) === null))));
}

/**
 * Result of a dominating length read of `root` that a polymorphic `len` read may stand down for: any typed
 * family's read, which verified its kind and returned the same element count `len` would. The reverse never
 * holds, so a typed read only ever reuses its own kind's key.
 */
export function xaAirH2lVsGenPrev(root: unknown, kts: unknown, avail: unknown): unknown {
  if ((kts === null)) {
    return null;
  } else {
    const v = xaSbGetVal(xaAirH2lVsKey(("N" + head(kts)), root, null), avail);
    if ((v === null)) {
      return xaAirH2lVsGenPrev(root, tail(kts), avail);
    } else {
      return v;
    }
  }
}

/** Walk block instructions in order, recording verified vector shapes and redundant reads. */
export function xaAirH2lVsInsts(insts: unknown, i: unknown, n: unknown, subst: unknown, valtbl: unknown, blocks: unknown, dataMap: unknown, cseOk: unknown, avail: unknown, ml: unknown, plain: unknown, vne: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return cons([avail, ml, plain], acc);
  } else {
    const ins = al_vec_ref(insts, i);
    const isv = vecp(ins);
    const op0 = (al_truthy(isv) ? al_vec_ref(ins, 2n) : xaAirInstOp(ins));
    const op = (stringp(op0) ? op0 : al_str(op0));
    const c0 = ((al_len(op) > 0n) ? al_at(op, 0n) : 0n);
    const d = (
      (((c0 === 99n) && al_equal(op, "call.rt")) ||
        ((c0 === 104n) &&
          (al_len(op) >= 6n) &&
          (al_truthy(stringEqAt(op, 0n, "h.vec.")) || al_equal(op, "h.str.len"))))
        ? xaAirH2lVsDesc(op, ins, subst, valtbl, blocks)
        : null
    );
    if ((d === null)) {
      const vl = ((al_truthy(cseOk) && (al_len(vne) > 0n)) ? xaAirH2lVsVloadSlot(ins, subst) : null);
      const fwd = ((vl === null) ? null : xaAirH2lVsVneGet(head(vl), tail(vl), vne));
      if ((!(fwd === null))) {
        const dsts = (al_truthy(isv) ? al_vec_ref(ins, 1n) : xaAirInstDsts(ins));
        return xaAirH2lVsInsts(insts, al_wrap((i + 1n)), n, subst, valtbl, blocks, dataMap, cseOk, avail, ml, plain, vne, [
          xaSbPut(head(head(dsts)), fwd, al_vec_ref(acc, 0n)),
          al_vec_ref(acc, 1n),
          al_vec_ref(acc, 2n),
          al_vec_ref(acc, 3n),
          al_vec_ref(acc, 4n),
          al_vec_ref(acc, 5n),
          al_vec_ref(acc, 6n)
        ]);
      } else {
        const lenof = al_vec_ref(acc, 2n);
        const ct = ((al_len(lenof) === 0n) ? null : xaAirH2lVsCmpTruth(op, ins, valtbl, blocks, lenof, ml));
        const isHc = (al_bool((c0 === 104n)) && al_equal(op, "h.const"));
        const isConstVec = (
          al_truthy(isHc)
            ? (() => {
              const dsts = (al_truthy(isv) ? al_vec_ref(ins, 1n) : xaAirInstDsts(ins));
              const args = (al_truthy(isv) ? al_vec_ref(ins, 3n) : xaAirInstArgs(ins));
              return (
                pairp(dsts) &&
                (
                  al_bool((tail(dsts) === null)) &&
                  (
                    pairp(args) &&
                    (
                      al_eq(xaAirVOpTag(head(args)), sym("imm-data")) &&
                      al_equal(xaSbGetVal(al_str(xaAirVOpArg1(head(args))), dataMap), "vec")
                    )
                  )
                )
              );
            })()
            : null
        );
        const nplain = (
          al_truthy(isConstVec)
            ? xaSbPut(head(head((al_truthy(isv) ? al_vec_ref(ins, 1n) : xaAirInstDsts(ins)))), true, plain)
            : plain
        );
        const nvne = (((al_len(vne) > 0n) && al_truthy(xaAirH2lVsCallClobbersP(ins))) ? new Map() : vne);
        const dr = ((al_len(nplain) === 0n) ? null : xaAirH2lVsDynVecRoot(ins, subst));
        const pi = (
          ((!(dr === null)) && al_truthy(xaSbHasP(dr, nplain)))
            ? xaSbPut(
              head(head((al_truthy(isv) ? al_vec_ref(ins, 1n) : xaAirInstDsts(ins)))),
              true,
              al_vec_ref(acc, 4n)
            )
            : al_vec_ref(acc, 4n)
        );
        const nacc = (
          ((ct === null) && al_eq(pi, al_vec_ref(acc, 4n)))
            ? acc
            : [
              al_vec_ref(acc, 0n),
              al_vec_ref(acc, 1n),
              al_vec_ref(acc, 2n),
              (
                (ct === null)
                  ? al_vec_ref(acc, 3n)
                  : xaSbPut(
                    head(head((al_truthy(isv) ? al_vec_ref(ins, 1n) : xaAirInstDsts(ins)))),
                    ct,
                    al_vec_ref(acc, 3n)
                  )
              ),
              pi,
              al_vec_ref(acc, 5n),
              al_vec_ref(acc, 6n)
            ]
        );
        if (((c0 === 104n) && (al_equal(op, "h.fx.add") || al_equal(op, "h.add")))) {
          const ml1 = xaAirWproofLinAddOff(
            op,
            ins,
            subst,
            valtbl,
            blocks,
            xaAirH2lBceAddFact(op, ins, subst, valtbl, blocks, ml)
          );
          return xaAirH2lVsInsts(insts, al_wrap((i + 1n)), n, subst, valtbl, blocks, dataMap, cseOk, avail, ml1, nplain, nvne, nacc);
        } else if ((((c0 === 104n) && (al_equal(op, "h.vec.ref") || al_equal(op, "h.str.byte"))) ||
          ((c0 === 99n) && al_equal(op, "call.rt")))) {
          const vr = xaAirH2lBceVarRead(op, ins, subst, valtbl, blocks);
          const nacc2 = (
            ((!(vr === null)) && al_truthy(xaAirH2lBceInbP(head(vr), tail(vr), ml)))
              ? vecSet(
                nacc,
                1n,
                xaSbPut(
                  head(head((al_truthy(isv) ? al_vec_ref(ins, 1n) : xaAirInstDsts(ins)))),
                  true,
                  al_vec_ref(nacc, 1n)
                )
              )
              : nacc
          );
          return xaAirH2lVsInsts(insts, al_wrap((i + 1n)), n, subst, valtbl, blocks, dataMap, cseOk, avail, ml, nplain, nvne, nacc2);
        } else {
          return xaAirH2lVsInsts(insts, al_wrap((i + 1n)), n, subst, valtbl, blocks, dataMap, cseOk, avail, ml, nplain, nvne, nacc);
        }
      }
    } else {
      const tag = nth(0n, d);
      const root = nth(1n, d);
      const k = nth(2n, d);
      const kt = xaAirH2lVsTagKt(tag);
      const dst = head(head(xaAirInstDsts(ins)));
      const key = xaAirH2lVsKey(tag, root, k);
      const fwd = (
        (al_truthy(cseOk) && (al_equal(tag, "R") || al_equal(tag, "A")))
          ? xaAirH2lVsVneGet(root, k, vne)
          : null
      );
      const prev = ((!(fwd === null)) ? fwd : (((!al_truthy(cseOk)) ||
        al_equal(tag, "V") ||
        al_equal(tag, "A") ||
        al_equal(tag, "T") ||
        al_equal(tag, "G") ||
        (al_equal(tag, "R") && (!(al_truthy(xaAirH2lVsReuseP(tag, root, ml)))))) ? null : ((!(xaSbGetVal(key, avail) === null)) ? xaSbGetVal(key, avail) : (al_equal(tag, "Ngen") ? xaAirH2lVsGenPrev(root, xaAirH2lVsKindTags(), avail) : null))));
      const lenof = ((kt === null) ? al_vec_ref(acc, 2n) : xaSbPut(dst, cons(root, kt), al_vec_ref(acc, 2n)));
      const pi = (
        ((!(al_equal(tag, "V"))) && al_truthy(xaSbHasP(root, plain)))
          ? xaSbPut(dst, true, al_vec_ref(acc, 4n))
          : al_vec_ref(acc, 4n)
      );
      if (al_equal(tag, "V")) {
        const vargs = xaAirInstArgs(ins);
        const ev = (
          (al_truthy(cseOk) && (k <= 12n))
            ? xaAirH2lVsVnArgs(vargs, subst, al_vec_ref(acc, 0n), null)
            : null
        );
        const nvne = ((ev === null) ? vne : xaSbPut(root, ev, vne));
        return xaAirH2lVsInsts(insts, al_wrap((i + 1n)), n, subst, valtbl, blocks, dataMap, cseOk, avail, xaSbPut(("P|" + root), 1n, xaAirH2lVsSetExact(root, "vec", k, xaAirH2lVsRaise(root, k, ml))), xaSbPut(root, true, plain), nvne, acc);
      } else if (((!(prev === null)) &&
        ((kt === null) || (xaAirH2lBceLenExact(kt, root, ins, valtbl, blocks, ml) === null)))) {
        return xaAirH2lVsInsts(insts, al_wrap((i + 1n)), n, subst, valtbl, blocks, dataMap, cseOk, avail, ml, plain, vne, [
          xaSbPut(dst, prev, al_vec_ref(acc, 0n)),
          al_vec_ref(acc, 1n),
          lenof,
          al_vec_ref(acc, 3n),
          pi,
          al_vec_ref(acc, 5n),
          al_vec_ref(acc, 6n)
        ]);
      } else if ((!(kt === null))) {
        const ex = xaAirH2lBceLenExact(kt, root, ins, valtbl, blocks, ml);
        const lenk = ((ex === null) ? al_vec_ref(acc, 5n) : xaSbPut(dst, ex, al_vec_ref(acc, 5n)));
        return xaAirH2lVsInsts(insts, al_wrap((i + 1n)), n, subst, valtbl, blocks, dataMap, cseOk, (al_truthy(cseOk) ? xaSbPut(key, dst, avail) : avail), ml, plain, vne, [
          al_vec_ref(acc, 0n),
          al_vec_ref(acc, 1n),
          lenof,
          al_vec_ref(acc, 3n),
          pi,
          lenk,
          al_vec_ref(acc, 6n)
        ]);
      } else if (al_equal(tag, "G")) {
        const ex = xaAirH2lVsExactAnyKind(root, ml);
        const nk = ((ex === null) ? null : al_wrap((ex + k)));
        const ok = (al_bool((!(nk === null))) && al_bool((nk >= 0n)));
        const inb = (al_truthy(ok) ? xaSbPut(dst, true, al_vec_ref(acc, 1n)) : al_vec_ref(acc, 1n));
        const negk = (al_truthy(ok) ? xaSbPut(dst, nk, al_vec_ref(acc, 6n)) : al_vec_ref(acc, 6n));
        return xaAirH2lVsInsts(insts, al_wrap((i + 1n)), n, subst, valtbl, blocks, dataMap, cseOk, avail, ml, plain, vne, [al_vec_ref(acc, 0n), inb, lenof, al_vec_ref(acc, 3n), pi, al_vec_ref(acc, 5n), negk]);
      } else {
        const akey = ("A|" + root);
        const h0 = xaAirH2lBceMinlen(root, ml);
        const h1 = xaSbGetVal(akey, ml);
        const have = ((h1 === null) ? h0 : ((h0 === null) ? h1 : ((h1 > h0) ? h1 : h0)));
        const inb = (
          ((!(have === null)) && (have > k))
            ? xaSbPut(dst, true, al_vec_ref(acc, 1n))
            : al_vec_ref(acc, 1n)
        );
        return xaAirH2lVsInsts(insts, al_wrap((i + 1n)), n, subst, valtbl, blocks, dataMap, cseOk, (
          (al_truthy(cseOk) && al_truthy(xaAirH2lVsReuseP(tag, root, ml)))
            ? xaSbPut(key, dst, avail)
            : avail
        ), xaAirH2lVsRaise((al_equal(tag, "A") ? akey : root), al_wrap((k + 1n)), ml), plain, vne, [al_vec_ref(acc, 0n), inb, lenof, al_vec_ref(acc, 3n), pi, al_vec_ref(acc, 5n), al_vec_ref(acc, 6n)]);
      }
    }
  }
}

/** Member test on a list of SSA name strings. */
export function xaAirH2lBceMemP(s: unknown, xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_equal(head(xs), s)) {
    return true;
  } else {
    return xaAirH2lBceMemP(s, tail(xs));
  }
}

/** True when some name of `xs` is a member of `ys`. */
export function xaAirH2lBceAnyMemP(xs: unknown, ys: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_truthy(xaAirH2lBceMemP(head(xs), ys))) {
    return true;
  } else {
    return xaAirH2lBceAnyMemP(tail(xs), ys);
  }
}

/** Union of two name lists: `xs` plus every name of `ys` it lacks. */
export function xaAirH2lBceUnion(xs: unknown, ys: unknown): unknown {
  if ((ys === null)) {
    return xs;
  } else if (al_truthy(xaAirH2lBceMemP(head(ys), xs))) {
    return xaAirH2lBceUnion(xs, tail(ys));
  } else {
    return xaAirH2lBceUnion(cons(head(ys), xs), tail(ys));
  }
}

/** Equal-length class of `r`, which always contains `r` itself. */
export function xaAirH2lBceClass(r: unknown, ml: unknown): unknown {
  const q = xaSbGetVal(("Q|" + r), ml);
  if ((q === null)) {
    return [r];
  } else {
    return q;
  }
}

/** Publish class `cls` under the `Q|` key of every member in `ms`, so the relation stays symmetric. */
export function xaAirH2lBcePutClass(ms: unknown, cls: unknown, ml: unknown): unknown {
  if ((ms === null)) {
    return ml;
  } else {
    return xaAirH2lBcePutClass(tail(ms), cls, xaSbPut(("Q|" + head(ms)), cls, ml));
  }
}

/** Record `len ra == len rb` by merging both classes; a class past 16 members is not grown (the fact is dropped). */
export function xaAirH2lBceEqlen(ra: unknown, rb: unknown, ml: unknown): unknown {
  if (((ra === null) || (rb === null) || al_equal(ra, rb))) {
    return ml;
  } else {
    const cls = xaAirH2lBceUnion(xaAirH2lBceClass(ra, ml), xaAirH2lBceClass(rb, ml));
    if ((xaListLen(cls) > 16n)) {
      return ml;
    } else {
      return xaAirH2lBcePutClass(cls, cls, ml);
    }
  }
}

/** Largest positive minimum length `ml` proves for a member of `ms`, else `best`. */
export function xaAirH2lBceMinlenLoop(ms: unknown, ml: unknown, best: unknown): unknown {
  if ((ms === null)) {
    return best;
  } else {
    const v = xaSbGetVal(head(ms), ml);
    return xaAirH2lBceMinlenLoop(tail(ms), ml, ((numberp(v) && (v > best)) ? v : best));
  }
}

/** Proven minimum length of `r` through its equal-length class, or nil when none is positive. */
export function xaAirH2lBceMinlen(r: unknown, ml: unknown): unknown {
  const m = xaAirH2lBceMinlenLoop(xaAirH2lBceClass(r, ml), ml, 0n);
  if ((m > 0n)) {
    return m;
  } else {
    return null;
  }
}

/** Record `i < len r` and propagate through dominating H2L-local ` lin:` length relations. */
export function xaAirH2lBceAddUb(i: unknown, r: unknown, ml: unknown): unknown {
  const cur = xaSbGetVal(("B|" + i), ml);
  const ml1 = (al_truthy(xaAirH2lBceMemP(r, cur)) ? ml : xaSbPut(("B|" + i), cons(r, cur), ml));
  return xaAirLinUbClosure(i, r, ml1);
}

/** Record `i < k`, keeping the tightest bound; bounds outside `1 .. 2^28` are not recorded. */
export function xaAirH2lBceAddKb(i: unknown, k: unknown, ml: unknown): unknown {
  const cur = xaSbGetVal(("K|" + i), ml);
  if (((k < 1n) || (k > 268435454n) || (numberp(cur) && (cur <= k)))) {
    return ml;
  } else {
    return xaSbPut(("K|" + i), k, ml);
  }
}

/** Record `i >= 0`. */
export function xaAirH2lBceAddGe0(i: unknown, ml: unknown): unknown {
  if ((i === null)) {
    return ml;
  } else {
    return xaSbPut(("Z|" + i), true, ml);
  }
}

/** Fixnum value of an operand defined by a fixnum `h.const`, else nil (AIR-H comparisons take `val` operands only). */
export function xaAirH2lBceConst(op: unknown, valtbl: unknown, blocks: unknown): unknown {
  const c = xaAirH2lConstFixnum(op, valtbl, blocks);
  if (pairp(c)) {
    return tail(c);
  } else {
    return null;
  }
}

/** True when operand `op` is proven non-negative: a non-negative fixnum constant, or a value with a `Z|` fact. */
export function xaAirH2lBceGe0P(op: unknown, subst: unknown, valtbl: unknown, blocks: unknown, ml: unknown): unknown {
  const k = xaAirH2lBceConst(op, valtbl, blocks);
  if ((!(k === null))) {
    return al_bool((k >= 0n));
  } else {
    const r = xaAirH2lVsRoot(op, subst);
    return (al_bool((!(r === null))) && al_bool((!(xaSbGetVal(("Z|" + r), ml) === null))));
  }
}

/** True when value `r` is bounded above by a length or a constant. */
export function xaAirH2lBceBoundedP(r: unknown, ml: unknown): unknown {
  return (
    al_bool((!(xaSbGetVal(("B|" + r), ml) === null))) ||
    al_bool((!(xaSbGetVal(("K|" + r), ml) === null)))
  );
}

/**
 * Interval `(lo . hi)` (inclusive lower and exclusive upper bound, nil when open) that `i REL k` having value
 * `truth` implies for `i`, or nil.
 */
export function xaAirH2lBceCint(rel: unknown, truth: unknown, k: unknown): unknown {
  if ((al_truthy(truth) && al_eq(rel, sym("lt")))) {
    return cons(null, k);
  } else if ((al_truthy(truth) && al_eq(rel, sym("le")))) {
    return cons(null, al_wrap((k + 1n)));
  } else if ((al_truthy(truth) && al_eq(rel, sym("gt")))) {
    return cons(al_wrap((k + 1n)), null);
  } else if ((al_truthy(truth) && al_eq(rel, sym("ge")))) {
    return cons(k, null);
  } else if ((al_truthy(truth) && al_eq(rel, sym("eq")))) {
    return cons(k, al_wrap((k + 1n)));
  } else if (al_truthy(truth)) {
    return null;
  } else if (al_eq(rel, sym("lt"))) {
    return cons(k, null);
  } else if (al_eq(rel, sym("le"))) {
    return cons(al_wrap((k + 1n)), null);
  } else if (al_eq(rel, sym("gt"))) {
    return cons(null, al_wrap((k + 1n)));
  } else if (al_eq(rel, sym("ge"))) {
    return cons(null, k);
  } else {
    return null;
  }
}

/**
 * Facts of `i REL k` for index root `i` and fixnum constant `k`: a lower bound of at least 0 gives `Z|i`, an upper
 * bound gives `K|i`.
 */
export function xaAirH2lBceIdxConst(i: unknown, rel: unknown, truth: unknown, k: unknown, ml: unknown): unknown {
  const iv = xaAirH2lBceCint(rel, truth, k);
  if (((i === null) || (iv === null))) {
    return ml;
  } else {
    const ml1 = (((!(head(iv) === null)) && (head(iv) >= 0n)) ? xaAirH2lBceAddGe0(i, ml) : ml);
    if ((tail(iv) === null)) {
      return ml1;
    } else {
      return xaAirH2lBceAddKb(i, tail(iv), ml1);
    }
  }
}

/** Facts of `i REL len r`: only `i < len r` (a true `<` or a false `>=`) bounds an index. */
export function xaAirH2lBceIdxLen(i: unknown, rel: unknown, truth: unknown, r: unknown, ml: unknown): unknown {
  if (((!(i === null)) &&
    (!(r === null)) &&
    ((al_truthy(truth) && al_eq(rel, sym("lt"))) || ((!al_truthy(truth)) && al_eq(rel, sym("ge")))))) {
    return xaAirH2lBceAddUb(i, r, ml);
  } else {
    return ml;
  }
}

/**
 * Relational facts of branch condition `c-op` taking value `truth`: compound exact linear relations, equality of
 * two length reads, length read against index, and constant against index. `lenof` maps length reads to `(root . kind)`.
 */
export function xaAirH2lBceCondFact(cOp: unknown, truth: unknown, subst: unknown, valtbl: unknown, blocks: unknown, lenof: unknown, ml: unknown): unknown {
  const ins = (
    al_eq(xaAirVOpTag(cOp), sym("var"))
      ? xaAirH2lVsDefInst(xaAirVOpArg1(cOp), valtbl, blocks)
      : null
  );
  if ((ins === null)) {
    return ml;
  } else {
    const op = al_str(xaAirInstOp(ins));
    const rel = xaAirH2lVsRel(op);
    const args = xaAirInstArgs(ins);
    if (((rel === null) || (!(xaListLen(args) === 2n)))) {
      return ml;
    } else {
      return xaAirH2lBceCmpFact(op, rel, truth, nth(0n, args), nth(1n, args), subst, valtbl, blocks, lenof, ml);
    }
  }
}

/** Dispatch of `xa-air-h2l-bce-cond-fact` on the shapes of the two comparison operands `a REL b`. */
export function xaAirH2lBceCmpFact(op: unknown, rel: unknown, truth: unknown, a: unknown, b: unknown, subst: unknown, valtbl: unknown, blocks: unknown, lenof: unknown, ml: unknown): unknown {
  const la = (al_eq(xaAirVOpTag(a), sym("var")) ? xaSbGetVal(xaAirVOpArg1(a), lenof) : null);
  const lb = (al_eq(xaAirVOpTag(b), sym("var")) ? xaSbGetVal(xaAirVOpArg1(b), lenof) : null);
  const ka = ((la === null) ? xaAirH2lBceConst(a, valtbl, blocks) : null);
  const kb = ((lb === null) ? xaAirH2lBceConst(b, valtbl, blocks) : null);
  const lp = xaAirLinCmpPair(op, a, b, la, lb, ka, kb, subst, valtbl, blocks, lenof);
  const ml1 = ((lp === null) ? ml : xaAirLinCmpFact(op, rel, truth, head(lp), tail(lp), ml));
  if (((!(la === null)) && (!(lb === null)))) {
    if ((al_truthy(truth) && al_eq(rel, sym("eq")))) {
      return xaAirH2lBceEqlen(head(la), head(lb), ml1);
    } else {
      return ml1;
    }
  } else if ((!(la === null))) {
    if ((kb === null)) {
      return xaAirH2lBceIdxLen(xaAirH2lVsRoot(b, subst), xaAirH2lVsFlip(rel), truth, head(la), ml1);
    } else {
      return ml1;
    }
  } else if ((!(lb === null))) {
    if ((ka === null)) {
      return xaAirH2lBceIdxLen(xaAirH2lVsRoot(a, subst), rel, truth, head(lb), ml1);
    } else {
      return ml1;
    }
  } else if (((ka === null) && (!(kb === null)))) {
    return xaAirH2lBceIdxConst(xaAirH2lVsRoot(a, subst), rel, truth, kb, ml1);
  } else if (((kb === null) && (!(ka === null)))) {
    return xaAirH2lBceIdxConst(xaAirH2lVsRoot(b, subst), xaAirH2lVsFlip(rel), truth, ka, ml1);
  } else {
    return ml1;
  }
}

/**
 * `Z|` fact for the result of `x + c` (`0 <= c <= 1024`, either operand order) when `x` is non-negative and bounded
 * above by a length or a constant, so the fixnum sum can neither wrap nor go negative.
 */
export function xaAirH2lBceAddFact(op: unknown, ins: unknown, subst: unknown, valtbl: unknown, blocks: unknown, ml: unknown): unknown {
  const args = xaAirInstArgs(ins);
  const dsts = xaAirInstDsts(ins);
  if ((!((al_equal(op, "h.fx.add") || al_equal(op, "h.add")) &&
    (xaListLen(args) === 2n) &&
    pairp(dsts) &&
    (tail(dsts) === null)))) {
    return ml;
  } else {
    const kb = xaAirH2lBceConst(nth(1n, args), valtbl, blocks);
    const k = ((kb === null) ? xaAirH2lBceConst(nth(0n, args), valtbl, blocks) : kb);
    const x = ((kb === null) ? nth(1n, args) : nth(0n, args));
    const xr = xaAirH2lVsRoot(x, subst);
    if (((!(k === null)) &&
      (k >= 0n) &&
      (k <= 1024n) &&
      (!(xr === null)) &&
      al_truthy(xaAirH2lBceGe0P(x, subst, valtbl, blocks, ml)) &&
      al_truthy(xaAirH2lBceBoundedP(xr, ml)))) {
      return xaAirH2lBceAddGe0(head(head(dsts)), ml);
    } else {
      return ml;
    }
  }
}

/**
 * `(root . index-root)` of an element read with a variable `val` index: `h.vec.ref` or a typed `rt_b_*_vec_ref`
 * reader. Constant indices take the `R`/`T` descriptor path instead, so they yield nil here.
 */
export function xaAirH2lBceVarRead(op: unknown, ins: unknown, subst: unknown, valtbl: unknown, blocks: unknown): unknown {
  const args = xaAirInstArgs(ins);
  const dsts = xaAirInstDsts(ins);
  if ((!(pairp(dsts) && (tail(dsts) === null)))) {
    return null;
  } else if (((al_equal(op, "h.vec.ref") || al_equal(op, "h.str.byte")) && (xaListLen(args) === 2n))) {
    return xaAirH2lBceVarReadOps(nth(0n, args), nth(1n, args), subst, valtbl, blocks);
  } else if ((al_equal(op, "call.rt") &&
    (xaListLen(args) === 3n) &&
    al_eq(xaAirVOpTag(head(args)), sym("imm-sym")) &&
    al_truthy(xaAirH2lVsTrefRtP(al_str(xaAirVOpArg1(head(args))))))) {
    return xaAirH2lBceVarReadOps(nth(1n, args), nth(2n, args), subst, valtbl, blocks);
  } else {
    return null;
  }
}

/** Roots of a read's vector and `val` index operands, nil for an immediate or constant index. */
export function xaAirH2lBceVarReadOps(vOp: unknown, iOp: unknown, subst: unknown, valtbl: unknown, blocks: unknown): unknown {
  const r = xaAirH2lVsRoot(vOp, subst);
  const ir = xaAirH2lVsRoot(iOp, subst);
  if (((r === null) ||
    (ir === null) ||
    (!(al_equal(xaAirVOpType(iOp, valtbl), "val"))) ||
    (!(xaAirH2lBceConst(iOp, valtbl, blocks) === null)))) {
    return null;
  } else {
    return cons(r, ir);
  }
}

/**
 * True when index root `i` is proven within `[0, len r)`: non-negative, and below the length of a member of `r`'s
 * class (directly or via ` lin:` relations) or below a constant that the class's proven minimum length reaches.
 */
export function xaAirH2lBceInbP(r: unknown, i: unknown, ml: unknown): unknown {
  return (
    (!(xaSbGetVal(("Z|" + i), ml) === null))
      ? (() => {
        const bi = xaSbGetVal(("B|" + i), ml);
        const cls = xaAirH2lBceClass(r, ml);
        return al_or(
          xaAirH2lBceAnyMemP(bi, cls),
          () => al_or(
            (
              pairp(bi)
                ? (
                  (!(xaSbGetVal((" lin?|" + r), ml) === null))
                    ? xaAirLinBfs(bi, null, cls, ml, new Map(), 32n)
                    : null
                )
                : null
            ),
            () => (() => {
              const k = xaSbGetVal(("K|" + i), ml);
              const m = xaAirH2lBceMinlen(r, ml);
              return (numberp(k) && (numberp(m) && al_bool((k <= m))));
            })()
          )
        );
      })()
      : null
  );
}

/**
 * Relational step of one non-descriptor instruction: record a non-negative sum and mark a variable-index read proven
 * in bounds in the `inb` slot of `acc`. Returns `(ml . acc)`.
 */
export function xaAirH2lBceInst(op: unknown, ins: unknown, subst: unknown, valtbl: unknown, blocks: unknown, ml: unknown, acc: unknown): unknown {
  const ml1 = xaAirWproofLinAddOff(
    op,
    ins,
    subst,
    valtbl,
    blocks,
    xaAirH2lBceAddFact(op, ins, subst, valtbl, blocks, ml)
  );
  const vr = xaAirH2lBceVarRead(op, ins, subst, valtbl, blocks);
  if (((!(vr === null)) && al_truthy(xaAirH2lBceInbP(head(vr), tail(vr), ml1)))) {
    return cons(ml1, vecSet(acc, 1n, xaSbPut(head(head(xaAirInstDsts(ins))), true, al_vec_ref(acc, 1n))));
  } else {
    return cons(ml1, acc);
  }
}

/**
 * Loop-header induction for block `b`: proves `ge0` obligations `(pred param arg)` and exact-unchanged-SSA linear
 * relation obligations `('lin pred param src fwd arg)` checked by `xa-air-h2l-bce-obl-fail`; `deny` blocks retries.
 */
export function xaAirH2lBceInduct(b: unknown, blocks: unknown, predsM: unknown, subst: unknown, valtbl: unknown, ends: unknown, deny: unknown, ml: unknown, obl: unknown): unknown {
  const blk = al_vec_ref(blocks, b);
  const ps = xaAirBlkParams(blk);
  const preds = xaSbGetVal(b, predsM);
  if (((ps === null) || (preds === null) || al_eq(deny, true))) {
    return cons(ml, obl);
  } else {
    return xaAirH2lBceInductParams(ps, 0n, xaAirBlkName(blk), preds, blocks, subst, valtbl, ends, deny, ml, obl);
  }
}

/** Induction over block parameters `ps` (parameter index `j` onward) of the block named `bname`. */
export function xaAirH2lBceInductParams(ps: unknown, j: unknown, bname: unknown, preds: unknown, blocks: unknown, subst: unknown, valtbl: unknown, ends: unknown, deny: unknown, ml: unknown, obl: unknown): unknown {
  if ((ps === null)) {
    return cons(ml, obl);
  } else {
    const p = head(ps);
    const pn = xaAirVParamName(p);
    const vp = (al_bool((!(pn === null))) && al_equal(al_str(xaAirVParamType(p)), "val"));
    const r = (
      ((!al_truthy(vp)) || al_truthy(xaSbHasP(pn, deny)))
        ? cons(null, null)
        : xaAirH2lBceInductEdges(preds, j, pn, bname, blocks, subst, valtbl, ends, null)
    );
    const ml1 = (al_truthy(head(r)) ? xaAirH2lBceAddGe0(pn, ml) : ml);
    const obl1 = (al_truthy(head(r)) ? xaAppendFast(tail(r), obl) : obl);
    const lr = (
      ((!al_truthy(vp)) || al_truthy(xaSbHasP(("L|" + pn), deny)))
        ? cons(ml1, obl1)
        : xaAirLinInductParam(preds, j, pn, bname, blocks, subst, ends, ml1, obl1)
    );
    return xaAirH2lBceInductParams(tail(ps), al_wrap((j + 1n)), bname, preds, blocks, subst, valtbl, ends, deny, head(lr), tail(lr));
  }
}

/** Check parameter `j` (`pn`) on every edge into `bname` from the blocks `preds`: `(ok . obligations)`. */
export function xaAirH2lBceInductEdges(preds: unknown, j: unknown, pn: unknown, bname: unknown, blocks: unknown, subst: unknown, valtbl: unknown, ends: unknown, acc: unknown): unknown {
  if ((preds === null)) {
    return cons(true, acc);
  } else {
    const pd = head(preds);
    const term = xaAirBlkTerm(al_vec_ref(blocks, pd));
    const eds = (
      (term === null)
        ? null
        : xaSbGetVal(bname, xaAirH2lRecEdgeArgs(xaAirTermArgs(term), pd, new Map()))
    );
    const r = (
      (eds === null)
        ? cons(null, null)
        : xaAirH2lBceInductArgs(eds, j, pn, xaSbGetVal(pd, ends), subst, valtbl, blocks, acc)
    );
    if (al_truthy(head(r))) {
      return xaAirH2lBceInductEdges(tail(preds), j, pn, bname, blocks, subst, valtbl, ends, tail(r));
    } else {
      return cons(null, null);
    }
  }
}

/**
 * Check argument `j` on each edge `(pred . args)` of `eds` from one predecessor whose end facts are `pend` (nil when
 * that block is not walked yet): `(ok . obligations)`.
 */
export function xaAirH2lBceInductArgs(eds: unknown, j: unknown, pn: unknown, pend: unknown, subst: unknown, valtbl: unknown, blocks: unknown, acc: unknown): unknown {
  if ((eds === null)) {
    return cons(true, acc);
  } else {
    const ed = head(eds);
    const args = tail(ed);
    const a = ((j < xaListLen(args)) ? nth(j, args) : null);
    if ((a === null)) {
      return cons(null, null);
    } else if ((!(pend === null))) {
      if (al_truthy(xaAirH2lBceGe0P(a, subst, valtbl, blocks, nth(1n, pend)))) {
        return xaAirH2lBceInductArgs(tail(eds), j, pn, pend, subst, valtbl, blocks, acc);
      } else {
        return cons(null, null);
      }
    } else if (al_truthy(xaAirH2lBceBackArgP(a, pn, subst, valtbl, blocks))) {
      return xaAirH2lBceInductArgs(tail(eds), j, pn, pend, subst, valtbl, blocks, cons([head(ed), pn, a], acc));
    } else {
      return cons(null, null);
    }
  }
}

/**
 * Back-edge argument shape worth assuming for parameter `pn`: the parameter itself, a non-negative constant, or a
 * value an `h.fx.add`/`h.add` defines (the obligation check still proves it).
 */
export function xaAirH2lBceBackArgP(a: unknown, pn: unknown, subst: unknown, valtbl: unknown, blocks: unknown): unknown {
  const k = xaAirH2lBceConst(a, valtbl, blocks);
  const r = xaAirH2lVsRoot(a, subst);
  if ((!(k === null))) {
    return al_bool((k >= 0n));
  } else if ((r === null)) {
    return null;
  } else if (al_equal(r, pn)) {
    return true;
  } else {
    const ins = xaAirH2lVsDefInst(r, valtbl, blocks);
    return (
      (!(ins === null))
        ? (() => {
          const op = al_str(xaAirInstOp(ins));
          return (al_equal(op, "h.fx.add") || al_equal(op, "h.add"));
        })()
        : null
    );
  }
}

/**
 * Parameters (as a name set extending `acc`) whose back-edge obligations the finished walk does not discharge:
 * `ge0` obligations require non-negativity, `'lin` obligations require the exact unchanged dominating SSA value.
 */
export function xaAirH2lBceOblFail(obl: unknown, subst: unknown, valtbl: unknown, blocks: unknown, ends: unknown, acc: unknown): unknown {
  if ((obl === null)) {
    return acc;
  } else {
    const o = head(obl);
    const isLin = al_eq(head(o), sym("lin"));
    const pend = xaSbGetVal(nth((al_truthy(isLin) ? 1n : 0n), o), ends);
    const ok = (
      (!(pend === null))
        ? (
          al_truthy(isLin)
            ? (
              (al_equal(nth(5n, o), nth(2n, o)) || al_equal(nth(5n, o), nth(4n, o))) &&
              al_bool((!(xaSbGetVal((" lin?|" + nth(3n, o)), nth(1n, pend)) === null)))
            )
            : xaAirH2lBceGe0P(nth(2n, o), subst, valtbl, blocks, nth(1n, pend))
        )
        : null
    );
    return xaAirH2lBceOblFail(tail(obl), subst, valtbl, blocks, ends, (
      al_truthy(ok)
        ? acc
        : xaSbPut((al_truthy(isLin) ? ("L|" + nth(2n, o)) : nth(1n, o)), true, acc)
    ));
  }
}

/** True when `n` is an exact integer within the H2L linear arithmetic budget. */
export function xaAirLinOkP(n: unknown): unknown {
  return (
    numberp(n) &&
    (al_bool((!f64p(n))) && (al_bool((n >= -268435454n)) && al_bool((n <= 268435454n))))
  );
}

/** Add `sc * len(root)` into term alist `ts` (removing zero entries); returns `'bad` on overflow or > 16 terms. */
export function xaAirLinAddTerm(root: unknown, sc: unknown, ts: unknown, acc: unknown): unknown {
  if ((sc === 0n)) {
    return xaRevPrepend(acc, ts);
  } else if ((ts === null)) {
    if ((xaListLen(acc) >= 16n)) {
      return sym("bad");
    } else {
      return cons(cons(root, sc), reverse(acc));
    }
  } else if (al_equal(head(head(ts)), root)) {
    const nc = (tail(head(ts)) + sc);
    if ((!al_truthy(xaAirLinOkP(nc)))) {
      return sym("bad");
    } else if ((nc === 0n)) {
      return xaRevPrepend(acc, tail(ts));
    } else {
      return xaRevPrepend(acc, cons(cons(root, nc), tail(ts)));
    }
  } else {
    return xaAirLinAddTerm(root, sc, tail(ts), cons(head(ts), acc));
  }
}

/** Exact promoting binary arithmetic `(kind a0 a1)` of `ins` (`h.add`/`h.sub`/`h.mul` or `rt_b_add`/`sub`/`mul`), else nil. */
// local
function xaAirLinArithOp(ins: unknown): unknown {
  const op = al_str(xaAirInstOp(ins));
  const args = xaAirInstArgs(ins);
  const n = xaListLen(args);
  if (((n === 2n) && (al_equal(op, "h.add") || al_equal(op, "h.sub") || al_equal(op, "h.mul")))) {
    return [
      (al_equal(op, "h.add") ? sym("add") : (al_equal(op, "h.sub") ? sym("sub") : sym("mul"))),
      nth(0n, args),
      nth(1n, args)
    ];
  } else if (((n === 3n) && al_equal(op, "call.rt") && al_eq(xaAirVOpTag(head(args)), sym("imm-sym")))) {
    const cn = al_str(xaAirVOpArg1(head(args)));
    if (al_equal(cn, "rt_b_add")) {
      return [sym("add"), nth(1n, args), nth(2n, args)];
    } else if (al_equal(cn, "rt_b_sub")) {
      return [sym("sub"), nth(1n, args), nth(2n, args)];
    } else if (al_equal(cn, "rt_b_mul")) {
      return [sym("mul"), nth(1n, args), nth(2n, args)];
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Tail-recursively resolve worklist `stk` of `(scale operand depth)` into `(c0 . terms)` over exact promoting arithmetic. */
export function xaAirLinEvalStk(stk: unknown, c0: unknown, ts: unknown, steps: unknown, subst: unknown, valtbl: unknown, blocks: unknown, lenof: unknown): unknown {
  if ((stk === null)) {
    return cons(c0, ts);
  } else {
    const it = head(stk);
    const rem = tail(stk);
    const sc = nth(0n, it);
    const op = nth(1n, it);
    const dp = nth(2n, it);
    if (((dp > 8n) || (steps >= 32n))) {
      return null;
    } else {
      const k = xaAirH2lBceConst(op, valtbl, blocks);
      if ((!(k === null))) {
        const nc = (c0 + (sc * k));
        if ((al_truthy(xaAirLinOkP(k)) && al_truthy(xaAirLinOkP(nc)))) {
          return xaAirLinEvalStk(rem, nc, ts, al_wrap((steps + 1n)), subst, valtbl, blocks, lenof);
        } else {
          return null;
        }
      } else if ((!(al_eq(xaAirVOpTag(op), sym("var"))))) {
        return null;
      } else {
        const vn = xaAirVOpArg1(op);
        const lo0 = xaSbGetVal(vn, lenof);
        const rv = ((lo0 === null) ? xaAirH2lResolveVar(vn, subst, 0n) : vn);
        const lo = ((lo0 === null) ? xaSbGetVal(rv, lenof) : lo0);
        if ((!(lo === null))) {
          const nt = xaAirLinAddTerm(head(lo), sc, ts, null);
          if (al_eq(nt, sym("bad"))) {
            return null;
          } else {
            return xaAirLinEvalStk(rem, c0, nt, al_wrap((steps + 1n)), subst, valtbl, blocks, lenof);
          }
        } else {
          const ins = xaAirH2lVsDefInst(rv, valtbl, blocks);
          const ao = ((ins === null) ? null : xaAirLinArithOp(ins));
          const dp1 = al_wrap((dp + 1n));
          if ((ao === null)) {
            return null;
          } else if (al_eq(head(ao), sym("add"))) {
            return xaAirLinEvalStk(cons([sc, nth(1n, ao), dp1], cons([sc, nth(2n, ao), dp1], rem)), c0, ts, al_wrap((steps + 1n)), subst, valtbl, blocks, lenof);
          } else if (al_eq(head(ao), sym("sub"))) {
            const nsc = (0n - sc);
            if (al_truthy(xaAirLinOkP(nsc))) {
              return xaAirLinEvalStk(cons([sc, nth(1n, ao), dp1], cons([nsc, nth(2n, ao), dp1], rem)), c0, ts, al_wrap((steps + 1n)), subst, valtbl, blocks, lenof);
            } else {
              return null;
            }
          } else {
            const k0 = xaAirH2lBceConst(nth(1n, ao), valtbl, blocks);
            const mc = ((k0 === null) ? xaAirH2lBceConst(nth(2n, ao), valtbl, blocks) : k0);
            const arg = ((k0 === null) ? nth(1n, ao) : nth(2n, ao));
            const nsc = (((!(mc === null)) && al_truthy(xaAirLinOkP(mc))) ? (sc * mc) : null);
            if (((!(nsc === null)) && al_truthy(xaAirLinOkP(nsc)))) {
              return xaAirLinEvalStk(cons([nsc, arg, dp1], rem), c0, ts, al_wrap((steps + 1n)), subst, valtbl, blocks, lenof);
            } else {
              return null;
            }
          }
        }
      }
    }
  }
}

/** Subtract every `(r . c)` of `bts` from `ts`; returns `'bad` on overflow or > 16 terms. */
export function xaAirLinSubTs(bts: unknown, ts: unknown): unknown {
  if (((bts === null) || al_eq(ts, sym("bad")))) {
    return ts;
  } else {
    const nc = (0n - tail(head(bts)));
    if (al_truthy(xaAirLinOkP(nc))) {
      return xaAirLinSubTs(tail(bts), xaAirLinAddTerm(head(head(bts)), nc, ts, null));
    } else {
      return sym("bad");
    }
  }
}

/** Compute `ea - eb - cshift` as `(c0 . terms)`, or nil on missing operand or budget overflow. */
export function xaAirLinSub(ea: unknown, eb: unknown, cshift: unknown): unknown {
  if (((ea === null) || (eb === null))) {
    return null;
  } else {
    const c0 = ((head(ea) - head(eb)) - cshift);
    const ts = (al_truthy(xaAirLinOkP(c0)) ? xaAirLinSubTs(tail(eb), tail(ea)) : sym("bad"));
    if (al_eq(ts, sym("bad"))) {
      return null;
    } else {
      return cons(c0, ts);
    }
  }
}

/** Partition term alist `ts` into `(pos . neg)` with positive magnitudes on both sides. */
// local
function xaAirLinSplit(ts: unknown, pos: unknown, neg: unknown): unknown {
  if ((ts === null)) {
    return cons(pos, neg);
  } else if ((tail(head(ts)) > 0n)) {
    return xaAirLinSplit(tail(ts), cons(head(ts), pos), neg);
  } else {
    return xaAirLinSplit(tail(ts), pos, cons(cons(head(head(ts)), (0n - tail(head(ts)))), neg));
  }
}

/** Record `len(p) >= len(q)` in H2L-local ` lin:` state (capped at 16 peers per key) and mark both roots. */
// local
function xaAirLinPutGe(p: unknown, q: unknown, ml: unknown): unknown {
  if (((p === null) || (q === null) || al_equal(p, q))) {
    return ml;
  } else {
    const k = (" lin:" + q);
    const cur = xaSbGetVal(k, ml);
    const ml1 = (
      (al_truthy(xaAirH2lBceMemP(p, cur)) || (xaListLen(cur) >= 16n))
        ? ml
        : xaSbPut(k, cons(p, cur), ml)
    );
    return xaSbPut((" lin?|" + p), true, xaSbPut((" lin?|" + q), true, ml1));
  }
}

/** Derive `len(p) >= len(q)` (and minimum length transfer) for each `(q . dq)` in `neg` with `dq >= cp` and `c >= 0`. */
// local
function xaAirLinRecNeg(p: unknown, cp: unknown, c: unknown, neg: unknown, ml: unknown): unknown {
  if ((neg === null)) {
    return ml;
  } else {
    const it = head(neg);
    const q = head(it);
    const dq = tail(it);
    const ml1 = (
      ((dq >= cp) && (!(al_equal(p, q))))
        ? (() => {
          const ml0 = xaAirWproofLinPutOff(p, q, ((cp === 1n) ? c : 0n), xaAirLinPutGe(p, q, ml));
          const mq = xaAirH2lBceMinlen(q, ml0);
          const mp = ((mq === null) ? null : (mq + al_wrap(al_div(c, cp))));
          if (((!(mp === null)) && al_truthy(xaAirLinOkP(mp)))) {
            return xaAirH2lVsRaise(p, mp, ml0);
          } else {
            return ml0;
          }
        })()
        : ml
    );
    return xaAirLinRecNeg(p, cp, c, tail(neg), ml1);
  }
}

/** Record bounds from exact inequality `c0 + sum(ci * len(ri)) >= 0`: single positive term and non-negative offset only. */
export function xaAirLinRecordGe(diff: unknown, ml: unknown): unknown {
  if ((diff === null)) {
    return ml;
  } else {
    const c = (0n - head(diff));
    const sp = xaAirLinSplit(tail(diff), null, null);
    const pos = head(sp);
    if (((c < 0n) || (pos === null) || (!(tail(pos) === null)))) {
      return ml;
    } else {
      const p = head(head(pos));
      const cp = tail(head(pos));
      const minp = ((c > 0n) ? al_wrap(al_div((c + (cp - 1n)), cp)) : 0n);
      const ml1 = (((minp > 0n) && al_truthy(xaAirLinOkP(minp))) ? xaAirH2lVsRaise(p, minp, ml) : ml);
      return xaAirLinRecNeg(p, cp, c, tail(sp), ml1);
    }
  }
}

/** Evaluated pair `(ea . eb)` when `a REL b` is a qualifying exact promoting linear length comparison, else nil. */
// local
function xaAirLinCmpPair(op: unknown, a: unknown, b: unknown, la: unknown, lb: unknown, ka: unknown, kb: unknown, subst: unknown, valtbl: unknown, blocks: unknown, lenof: unknown): unknown {
  if ((!(al_equal(op, "h.num.eq") ||
    al_equal(op, "h.ge") ||
    al_equal(op, "h.gt") ||
    al_equal(op, "h.le") ||
    al_equal(op, "h.lt")))) {
    return null;
  } else if ((al_equal(op, "h.num.eq") && (!(la === null)) && (!(lb === null)))) {
    return null;
  } else if ((((!(la === null)) && (!(kb === null))) ||
    ((!(lb === null)) && (!(ka === null))) ||
    ((!(ka === null)) && (!(kb === null))))) {
    return null;
  } else {
    const ea = xaAirLinEvalStk([[1n, a, 0n]], 0n, null, 0n, subst, valtbl, blocks, lenof);
    const eb = (
      (ea === null)
        ? null
        : xaAirLinEvalStk([[1n, b, 0n]], 0n, null, 0n, subst, valtbl, blocks, lenof)
    );
    if (((!(eb === null)) && (pairp(tail(ea)) || pairp(tail(eb))))) {
      return cons(ea, eb);
    } else {
      return null;
    }
  }
}

/** Record exact linear length relations on the taken edge of `op` (`ea REL eb` with truth value `truth`). */
// local
function xaAirLinCmpFact(op: unknown, rel: unknown, truth: unknown, ea: unknown, eb: unknown, ml: unknown): unknown {
  if (al_equal(op, "h.num.eq")) {
    if (al_truthy(truth)) {
      return xaAirLinRecordGe(xaAirLinSub(eb, ea, 0n), xaAirLinRecordGe(xaAirLinSub(ea, eb, 0n), ml));
    } else {
      return ml;
    }
  } else if (((al_truthy(truth) && al_eq(rel, sym("ge"))) || ((!al_truthy(truth)) && al_eq(rel, sym("lt"))))) {
    return xaAirLinRecordGe(xaAirLinSub(ea, eb, 0n), ml);
  } else if (((al_truthy(truth) && al_eq(rel, sym("gt"))) || ((!al_truthy(truth)) && al_eq(rel, sym("le"))))) {
    return xaAirLinRecordGe(xaAirLinSub(ea, eb, 1n), ml);
  } else if (((al_truthy(truth) && al_eq(rel, sym("le"))) || ((!al_truthy(truth)) && al_eq(rel, sym("gt"))))) {
    return xaAirLinRecordGe(xaAirLinSub(eb, ea, 0n), ml);
  } else if (((al_truthy(truth) && al_eq(rel, sym("lt"))) || ((!al_truthy(truth)) && al_eq(rel, sym("ge"))))) {
    return xaAirLinRecordGe(xaAirLinSub(eb, ea, 1n), ml);
  } else {
    return ml;
  }
}

/** Bounded BFS over `Q|` and ` lin:`: when `i` is non-nil records into `B|i` (returning `ml`), else tests `targets` hit. */
// local
function xaAirLinBfs(stk: unknown, i: unknown, targets: unknown, ml: unknown, seen: unknown, steps: unknown): unknown {
  if (((stk === null) || (steps <= 0n))) {
    if ((i === null)) {
      return null;
    } else {
      return ml;
    }
  } else {
    const x = head(stk);
    const rem = tail(stk);
    if (al_truthy(xaSbHasP(x, seen))) {
      return xaAirLinBfs(rem, i, targets, ml, seen, steps);
    } else if (((i === null) && al_truthy(xaAirH2lBceMemP(x, targets)))) {
      return true;
    } else {
      const cur = ((i === null) ? null : xaSbGetVal(("B|" + i), ml));
      const ml1 = (
        ((i === null) || al_truthy(xaAirH2lBceMemP(x, cur)) || (xaListLen(cur) >= 32n))
          ? ml
          : xaSbPut(("B|" + i), cons(x, cur), ml)
      );
      const s1 = xaAppendFast(xaAirH2lBceClass(x, ml1), xaAppendFast(xaSbGetVal((" lin:" + x), ml1), rem));
      return xaAirLinBfs(s1, i, targets, ml1, xaSbPut(x, true, seen), al_wrap((steps - 1n)));
    }
  }
}

/** Propagate `i < len(r)` to every `p` with `len(p) >= len(r) + C` (`C >= 0`) via H2L-local ` lin:` relations. */
// local
function xaAirLinUbClosure(i: unknown, r: unknown, ml: unknown): unknown {
  if (((xaSbGetVal((" lin?|" + r), ml) === null) && (xaSbGetVal(("Q|" + r), ml) === null))) {
    return ml;
  } else {
    return xaAirLinBfs(xaAirH2lBceClass(r, ml), i, null, ml, new Map(), 32n);
  }
}

/** Scan edges `eds` from one predecessor for parameter `j` (`pn`) linear invariance: returns `(ok fwd bargs)`. */
// local
function xaAirLinInductArgs(eds: unknown, j: unknown, pn: unknown, pend: unknown, subst: unknown, ml: unknown, fwd: unknown, bargs: unknown): unknown {
  if ((eds === null)) {
    return [true, fwd, bargs];
  } else {
    const ed = head(eds);
    const args = tail(ed);
    const a = ((j < xaListLen(args)) ? nth(j, args) : null);
    if (((a === null) || (!(al_eq(xaAirVOpTag(a), sym("var")))))) {
      return [null, null, null];
    } else {
      const anm = xaAirVOpArg1(a);
      if ((!(pend === null))) {
        const sk = xaAirH2lResolveVar(anm, subst, 0n);
        if (((!(al_equal(anm, pn))) &&
          (!(xaSbGetVal((" lin?|" + sk), ml) === null)) &&
          ((fwd === null) || al_equal(fwd, anm)))) {
          return xaAirLinInductArgs(tail(eds), j, pn, pend, subst, ml, anm, bargs);
        } else {
          return [null, null, null];
        }
      } else {
        return xaAirLinInductArgs(tail(eds), j, pn, pend, subst, ml, fwd, cons(cons(head(ed), anm), bargs));
      }
    }
  }
}

/** Collect forward dominating SSA value `fwd` and unwalked back-edge args across all predecessors `preds`. */
// local
function xaAirLinInductEdges(preds: unknown, j: unknown, pn: unknown, bname: unknown, blocks: unknown, subst: unknown, ends: unknown, ml: unknown, fwd: unknown, bargs: unknown): unknown {
  if ((preds === null)) {
    return [true, fwd, bargs];
  } else {
    const pd = head(preds);
    const term = xaAirBlkTerm(al_vec_ref(blocks, pd));
    const eds = (
      (term === null)
        ? null
        : xaSbGetVal(bname, xaAirH2lRecEdgeArgs(xaAirTermArgs(term), pd, new Map()))
    );
    const r = (
      (eds === null)
        ? [null, null, null]
        : xaAirLinInductArgs(eds, j, pn, xaSbGetVal(pd, ends), subst, ml, fwd, bargs)
    );
    if (al_truthy(head(r))) {
      return xaAirLinInductEdges(tail(preds), j, pn, bname, blocks, subst, ends, ml, nth(1n, r), nth(2n, r));
    } else {
      return [null, null, null];
    }
  }
}

/** Verify every back-edge arg is the exact raw SSA name `pn` or `fwd` (no alias equivalence); returns `(ok . obls)`. */
// local
function xaAirLinInductBacks(bargs: unknown, pn: unknown, fwd: unknown, src: unknown, acc: unknown): unknown {
  if ((bargs === null)) {
    return cons(true, acc);
  } else if ((al_equal(tail(head(bargs)), pn) || al_equal(tail(head(bargs)), fwd))) {
    return xaAirLinInductBacks(tail(bargs), pn, fwd, src, cons([sym("lin"), head(head(bargs)), pn, src, fwd, tail(head(bargs))], acc));
  } else {
    return cons(null, null);
  }
}

/** Carry H2L-local linear relations onto block parameter `pn` only when every back edge passes the exact unchanged SSA value. */
// local
function xaAirLinInductParam(preds: unknown, j: unknown, pn: unknown, bname: unknown, blocks: unknown, subst: unknown, ends: unknown, ml: unknown, obl: unknown): unknown {
  const r = xaAirLinInductEdges(preds, j, pn, bname, blocks, subst, ends, ml, null, null);
  const fwd = nth(1n, r);
  if (((head(r) === null) || (fwd === null))) {
    return cons(ml, obl);
  } else {
    const src = xaAirH2lResolveVar(fwd, subst, 0n);
    const br = xaAirLinInductBacks(nth(2n, r), pn, fwd, src, null);
    if ((head(br) === null)) {
      return cons(ml, obl);
    } else {
      return cons(xaAirLinPutGe(src, pn, xaAirLinPutGe(pn, src, ml)), xaAppendFast(tail(br), obl));
    }
  }
}

/**
 * Seed the relational facts that block parameters `ps` import from the `-O2` inter-procedural analysis
 * (`xa-o2-bce-*`, attached by `xa-air-l-bce-apply`): `(range LO HI)` with `LO >= 0` gives `Z|p`, `(len-is K)` the exact
 * length `K` (any kind, as a polymorphic `len` would return it), and parameters sharing one `(len-class ID)` merge into
 * one equal-length class; a certified `(cert FACT)` (xa-air-wproof-gate) seeds its relation. `cls` accumulates `(ID . first-param)`.
 */
export function xaAirH2lBceParamFacts(ps: unknown, cls: unknown, ml: unknown): unknown {
  if ((ps === null)) {
    return ml;
  } else {
    const p = head(ps);
    const pn = xaAirVParamName(p);
    const r = (stringp(pn) ? xaAirH2lBceParamFactList(xaAirVParamFacts(p), pn, cls, ml) : cons(cls, ml));
    return xaAirH2lBceParamFacts(tail(ps), head(r), tail(r));
  }
}

/** Facts of one parameter `pn` (see `xa-air-h2l-bce-param-facts`). Returns `(cls . ml)`. */
export function xaAirH2lBceParamFactList(fs: unknown, pn: unknown, cls: unknown, ml: unknown): unknown {
  if ((fs === null)) {
    return cons(cls, ml);
  } else {
    const f = head(fs);
    const hd = (pairp(f) ? al_str(head(f)) : "");
    const n = (pairp(f) ? xaListLen(f) : 0n);
    if ((al_equal(hd, "range") && (n === 3n) && numberp(nth(1n, f)) && (nth(1n, f) >= 0n))) {
      return xaAirH2lBceParamFactList(tail(fs), pn, cls, xaAirH2lBceAddGe0(pn, ml));
    } else if ((al_equal(hd, "len-is") && (n === 2n) && numberp(nth(1n, f)) && (nth(1n, f) >= 0n))) {
      return xaAirH2lBceParamFactList(tail(fs), pn, cls, xaAirH2lVsSetExact(pn, "gen", nth(1n, f), xaAirH2lVsRaise(pn, nth(1n, f), ml)));
    } else if ((al_equal(hd, "cert") && (n === 2n))) {
      return xaAirH2lBceParamFactList(tail(fs), pn, cls, xaAirWproofSeedCert(pn, nth(1n, f), ml));
    } else if ((al_equal(hd, "len-class") && (n === 2n))) {
      const id = al_str(nth(1n, f));
      const hit = xaSbGetVal(id, cls);
      if ((hit === null)) {
        return xaAirH2lBceParamFactList(tail(fs), pn, xaSbPut(id, pn, cls), ml);
      } else {
        return xaAirH2lBceParamFactList(tail(fs), pn, cls, xaAirH2lBceEqlen(hit, pn, ml));
      }
    } else {
      return xaAirH2lBceParamFactList(tail(fs), pn, cls, ml);
    }
  }
}

/**
 * Exact length a length read verifying kind tag `kt` of `root` may fold to: any family's exact fact for a polymorphic
 * `len`; for a typed family, a fact under that family, or any family's fact when the read's operand is already proven
 * to be of that family (by an `h.refine` kind fact or a parameter kind fact), so folding drops no check that could
 * fail. Nil when nothing applies.
 */
export function xaAirH2lBceLenExact(kt: unknown, root: unknown, ins: unknown, valtbl: unknown, blocks: unknown, ml: unknown): unknown {
  if (al_equal(kt, "gen")) {
    return xaAirH2lVsExactAnyKind(root, ml);
  } else if ((!(xaAirH2lVsExactGet(root, kt, ml) === null))) {
    return xaAirH2lVsExactGet(root, kt, ml);
  } else if (al_truthy(xaAirH2lBceKindProvenP(xaAirH2lBceKtKind(kt), ins, valtbl, blocks))) {
    return xaAirH2lVsExactAnyKind(root, ml);
  } else {
    return null;
  }
}

/** Packed vector kind a typed length tag verifies, else nil (the plain-vector tag spans several subtags). */
export function xaAirH2lBceKtKind(kt: unknown): unknown {
  if (al_equal(kt, "f64v")) {
    return "f64-vec";
  } else if (al_equal(kt, "i64v")) {
    return "i64-vec";
  } else if (al_equal(kt, "f32v")) {
    return "f32-vec";
  } else if (al_equal(kt, "i32v")) {
    return "i32-vec";
  } else if (al_equal(kt, "u8v")) {
    return "u8-vec";
  } else {
    return null;
  }
}

/**
 * True when the operand of length routine call `ins` carries kind `k`: a parameter or value fact, or an `h.refine` of
 * that kind defining it.
 */
export function xaAirH2lBceKindProvenP(k: unknown, ins: unknown, valtbl: unknown, blocks: unknown): unknown {
  const args = xaAirInstArgs(ins);
  const op = ((stringp(k) && (xaListLen(args) === 2n)) ? nth(1n, args) : null);
  const vn = (((!(op === null)) && al_eq(xaAirVOpTag(op), sym("var"))) ? xaAirVOpArg1(op) : null);
  const kf = ["kind", k];
  if ((vn === null)) {
    return null;
  } else if (al_truthy(xaAirH2lBceMemFactP(kf, xaAirVValFacts(vn, valtbl)))) {
    return true;
  } else {
    const d = xaAirH2lVsDefInst(vn, valtbl, blocks);
    return (
      (!(d === null))
        ? (
          al_equal(al_str(xaAirInstOp(d)), "h.refine")
            ? (() => {
              const ra = xaAirInstArgs(d);
              return (
                al_bool((xaListLen(ra) === 2n)) &&
                (al_eq(xaAirVOpTag(nth(1n, ra)), sym("imm-fact")) && al_equal(xaAirVOpArg1(nth(1n, ra)), kf))
              );
            })()
            : null
        )
        : null
    );
  }
}

/** Member test of a fact in a fact list (`equal`). */
export function xaAirH2lBceMemFactP(f: unknown, fs: unknown): unknown {
  if ((fs === null)) {
    return null;
  } else if (al_equal(head(fs), f)) {
    return true;
  } else {
    return xaAirH2lBceMemFactP(f, tail(fs));
  }
}

/** Add every key of `bad` to the name set `deny`. */
export function xaAirH2lBceDenyAdd(ks: unknown, deny: unknown): unknown {
  if ((ks === null)) {
    return deny;
  } else {
    return xaAirH2lBceDenyAdd(tail(ks), xaSbPut(head(ks), true, deny));
  }
}

/**
 * True when block `x`, which `d` (the immediate dominator of `b`) dominates, is dominated by `b`: `b` then lies on the
 * `idom` chain from `x` below `d`, so the walk stops at `d` instead of climbing to the entry (bounded by `n` steps).
 */
export function xaAirH2lVsDomBelowP(x: unknown, b: unknown, d: unknown, idom: unknown, n: unknown): unknown {
  if ((x === b)) {
    return true;
  } else if (((x === d) || (n <= 0n))) {
    return null;
  } else {
    const i = xaSbGetVal(x, idom);
    if ((i === null)) {
      return null;
    } else {
      return xaAirH2lVsDomBelowP(i, b, d, idom, al_wrap((n - 1n)));
    }
  }
}

/**
 * True when the predecessor list `ps` of block `b` is one edge from its immediate dominator `d` plus back edges from
 * blocks `b` dominates. Every path into `b` then crosses that edge first, and back edges change no value defined
 * before `b`, so the edge's facts (about such values) hold throughout `b`, as for a single-predecessor block. `d`
 * dominates every predecessor, so each dominance walk ends at `d` (`xa-air-h2l-vs-dom-below-p`), never at the entry.
 */
export function xaAirH2lVsFwdEdgeP(ps: unknown, d: unknown, b: unknown, idom: unknown, seenD: unknown): unknown {
  if ((ps === null)) {
    return seenD;
  } else if ((head(ps) === d)) {
    if (al_truthy(seenD)) {
      return null;
    } else {
      return xaAirH2lVsFwdEdgeP(tail(ps), d, b, idom, true);
    }
  } else if (al_truthy(xaAirH2lVsDomBelowP(head(ps), b, d, idom, 100000n))) {
    return xaAirH2lVsFwdEdgeP(tail(ps), d, b, idom, seenD);
  } else {
    return null;
  }
}

/**
 * Seed `(ml . plain)` at block 0 from certified `wproof-body` twin `shape` facts (`tag5` + `sub:104`, and `w:3:i:K` count),
 * so folding plain-struct guards never causes H2L to re-emit subtag or bounds traps in the guard-free twin.
 */
// local
function xaAirH2lVsTwinSeed(efs: unknown, ps: unknown, ml: unknown, plain: unknown): unknown {
  if ((efs === null)) {
    return cons(ml, plain);
  } else {
    const ef = head(efs);
    const idx = (pairp(ef) ? head(ef) : -1n);
    const cn = (pairp(ef) ? tail(ef) : null);
    const p = ((numberp(idx) && (idx >= 0n) && (idx < xaListLen(ps))) ? nth(idx, ps) : null);
    const pn = ((p === null) ? null : xaAirVParamName(p));
    const as = ((stringp(pn) && al_truthy(xaAirWproofShapeP(cn))) ? tail(tail(cn)) : null);
    const isP104 = (
      pairp(as)
        ? (al_truthy(xaAirWproofAtomMemP("tag5", as)) ? xaAirWproofAtomMemP("sub:104", as) : null)
        : null
    );
    const k = (al_truthy(isP104) ? xaAirWproofVecCount(as) : null);
    return xaAirH2lVsTwinSeed(tail(efs), ps, ((k === null) ? ml : xaAirH2lVsSetExact(pn, "vec", k, xaAirH2lVsRaise(pn, k, ml))), (al_truthy(isP104) ? xaSbPut(pn, true, plain) : plain));
  }
}

/**
 * Walk the reachable blocks in reverse postorder, starting each from the facts at the end of its immediate dominator
 * plus its single-predecessor edge facts and its loop-header induction facts (entry seeds any certified twin shape).
 * Returns `(acc obligations ends)`.
 */
export function xaAirH2lVsWalk(rpo: unknown, blocks: unknown, idom: unknown, predsM: unknown, subst: unknown, valtbl: unknown, dataMap: unknown, cseOk: unknown, ends: unknown, acc: unknown, deny: unknown, obl: unknown, twSeed: unknown): unknown {
  if ((rpo === null)) {
    return [acc, obl, ends];
  } else {
    const b = head(rpo);
    const d = ((b === 0n) ? null : xaSbGetVal(b, idom));
    const base = ((d === null) ? null : xaSbGetVal(d, ends));
    const avail0 = ((base === null) ? new Map() : nth(0n, base));
    const ml0 = ((!(base === null)) ? nth(1n, base) : (((b === 0n) && (!(twSeed === null))) ? head(twSeed) : new Map()));
    const plain0 = ((!(base === null)) ? nth(2n, base) : (((b === 0n) && (!(twSeed === null))) ? tail(twSeed) : new Map()));
    const ps = ((base === null) ? null : xaSbGetVal(b, predsM));
    const singleP = (pairp(ps) ? xaAirH2lVsFwdEdgeP(ps, d, b, idom, null) : null);
    const ml1 = (
      al_truthy(singleP)
        ? xaAirH2lVsEdgeFact(d, b, blocks, subst, valtbl, al_vec_ref(acc, 2n), ml0)
        : ml0
    );
    const mlp = xaAirH2lBceParamFacts(xaAirBlkParams(al_vec_ref(blocks, b)), null, ml1);
    const ir = (
      (b === 0n)
        ? cons(mlp, obl)
        : xaAirH2lBceInduct(b, blocks, predsM, subst, valtbl, ends, deny, mlp, obl)
    );
    const plain1 = (al_truthy(singleP) ? xaAirH2lVsEdgePlain(d, b, blocks, subst, valtbl, plain0) : plain0);
    const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
    const r = xaAirH2lVsInsts(insts, 0n, al_len(insts), subst, valtbl, blocks, dataMap, cseOk, avail0, head(ir), plain1, new Map(), acc);
    return xaAirH2lVsWalk(tail(rpo), blocks, idom, predsM, subst, valtbl, dataMap, cseOk, xaSbPut(b, head(r), ends), tail(r), deny, tail(ir), twSeed);
  }
}

/**
 * Walk until every loop-header induction assumption is discharged: a round whose obligations fail reruns with the
 * failing parameters denied, and after 8 rounds induction is switched off altogether. Returns the walk's `acc`.
 */
export function xaAirH2lVsFixWalk(rpo: unknown, blocks: unknown, idom: unknown, predsM: unknown, subst: unknown, valtbl: unknown, dataMap: unknown, cseOk: unknown, deny: unknown, round: unknown, twSeed: unknown): unknown {
  const w = xaAirH2lVsWalk(rpo, blocks, idom, predsM, subst, valtbl, dataMap, cseOk, new Map(), [new Map(), new Map(), new Map(), new Map(), new Map(), new Map(), new Map()], deny, null, twSeed);
  const bad = (
    (nth(1n, w) === null)
      ? new Map()
      : xaAirH2lBceOblFail(nth(1n, w), subst, valtbl, blocks, nth(2n, w), new Map())
  );
  if ((al_len(bad) === 0n)) {
    return head(w);
  } else if ((round >= 8n)) {
    return xaAirH2lVsFixWalk(rpo, blocks, idom, predsM, subst, valtbl, dataMap, cseOk, true, round, twSeed);
  } else {
    return xaAirH2lVsFixWalk(rpo, blocks, idom, predsM, subst, valtbl, dataMap, cseOk, xaAirH2lBceDenyAdd(mapKeys(bad), deny), al_wrap((round + 1n)), twSeed);
  }
}

/**
 * Vector shape facts of a region-free AIR-H function: `(cse . vs)` where `cse` maps each skipped read's result to the
 * reused one (merged into the substitution map) and `vs` is the 9-slot H->L state vector
 * `(vec skip inb hdr-cur hdr-ends idom cmpk edge-hdrs fuse plain-insts)`; nil when the function has no vector reads.
 */
export function xaAirH2lVsAnalyze(fn: unknown, subst: unknown, valtbl: unknown, dataMap: unknown, cls: unknown): unknown {
  if (al_eq(cls, sym("none"))) {
    return null;
  } else {
    const blocks = xaAirFnBlocks(fn);
    const cr = xaAirOptBlksPri(blocks, xaAirFnBlkidx(fn));
    const predsM = nth(0n, cr);
    const idom = nth(2n, cr);
    const twEfs = xaAirWproofTwinFacts(fn);
    const twSeed = ((twEfs === null) ? null : xaAirH2lVsTwinSeed(twEfs, xaAirFnParams(fn), new Map(), new Map()));
    const vsubst = (
      (twSeed === null)
        ? subst
        : xaAirWproofParamAlias(
          blocks,
          1n,
          al_len(blocks),
          xaAirWproofLEdges(blocks, 0n, al_len(blocks), new Map()),
          subst
        )
    );
    const acc = xaAirH2lVsFixWalk(nth(1n, cr), blocks, idom, predsM, vsubst, valtbl, dataMap, al_eq(cls, sym("ok")), new Map(), 0n, twSeed);
    const cse = al_vec_ref(acc, 0n);
    return cons(
      cse,
      [
        cse,
        al_vec_ref(acc, 1n),
        new Map(),
        new Map(),
        idom,
        al_vec_ref(acc, 3n),
        new Map(),
        new Map(),
        al_vec_ref(acc, 4n),
        al_vec_ref(acc, 5n),
        al_vec_ref(acc, 6n)
      ]
    );
  }
}

/** True when vector read `dst` operates on a value proven to be a plain subtag-104 boxed vector. */
export function xaAirH2lVsPlainP(dst: unknown, st: unknown): unknown {
  const vs = xaAirH2lStVs(st);
  return ((!(vs === null)) ? ((!(dst === null)) ? xaSbHasP(dst, al_vec_ref(vs, 8n)) : null) : null);
}

/** Published header subtag of vector root `v-op` visible in the current block, or nil. */
export function xaAirH2lVsHdrGet(vOp: unknown, st: unknown): unknown {
  const vs = xaAirH2lStVs(st);
  if (((vs === null) || (!(al_eq(xaAirVOpTag(vOp), sym("var")))))) {
    return null;
  } else {
    return xaSbGetVal(xaAirVOpArg1(vOp), al_vec_ref(vs, 2n));
  }
}

/**
 * Header subtag of known vector `v-op`: the published subtag, else a fresh header load and mask whose subtag is
 * published for the reads this one dominates (only the masked subtag, so the full header word never stays live
 * across later safepoints). Returns `(sub . st)`.
 */
export function xaAirH2lVsHdr(vOp: unknown, st: unknown): unknown {
  const hit = xaAirH2lVsHdrGet(vOp, st);
  if ((!(hit === null))) {
    return cons(hit, st);
  } else {
    const hdrr = xaAirH2lEmitFresh("i64", "l.load", [[sym("imm-type"), "i64"], vOp, [sym("imm-i"), -5n]], st);
    const subr = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), head(hdrr)], [sym("imm-i"), 248n]], tail(hdrr));
    const vs = xaAirH2lStVs(tail(subr));
    return cons(
      head(subr),
      (
        ((vs === null) || (!(al_eq(xaAirVOpTag(vOp), sym("var")))))
          ? tail(subr)
          : xaAirH2lStSetVs(
            tail(subr),
            xaAirH2lVsWith(vs, 2n, xaSbPut(xaAirVOpArg1(vOp), head(subr), al_vec_ref(vs, 2n)))
          )
      )
    );
  }
}

/**
 * Exact constant length a dominating fact proved for the vector whose length read produced `dst`, else nil:
 * the length folds to that constant instead of reloading the header count.
 */
export function xaAirH2lVsLenKnown(dst: unknown, st: unknown): unknown {
  const vs = xaAirH2lStVs(st);
  if (((vs === null) || (dst === null))) {
    return null;
  } else {
    return xaSbGetVal(dst, al_vec_ref(vs, 9n));
  }
}

/**
 * Non-negative index a negative constant index normalized to (`E + k` for a value of proven exact length
 * `E`), else nil: the read lowers as that constant index, with no runtime index resolution.
 */
export function xaAirH2lVsNegk(dst: unknown, st: unknown): unknown {
  const vs = xaAirH2lStVs(st);
  if (((vs === null) || (dst === null))) {
    return null;
  } else {
    return xaSbGetVal(dst, al_vec_ref(vs, 10n));
  }
}

/** True when element read `dst` was proven in bounds of the plain-vector length. */
export function xaAirH2lVsInbP(dst: unknown, st: unknown): unknown {
  const vs = xaAirH2lStVs(st);
  return ((!(vs === null)) ? ((!(dst === null)) ? xaSbHasP(dst, al_vec_ref(vs, 1n)) : null) : null);
}

/**
 * Start lowering block `b`: the published headers are those at the end of its immediate dominator when that block
 * was already lowered (blocks lower in index order), else none; plus the subtag a fused vector test published for its
 * true edge into `b` (`xa-air-h2l-emit-is-br`).
 */
export function xaAirH2lVsEnter(b: unknown, st: unknown): unknown {
  const vs = xaAirH2lStVs(st);
  if ((vs === null)) {
    return st;
  } else {
    const d = ((b === 0n) ? null : xaSbGetVal(b, al_vec_ref(vs, 4n)));
    const cur0 = ((d === null) ? null : xaSbGetVal(d, al_vec_ref(vs, 3n)));
    const cur1 = ((cur0 === null) ? new Map() : cur0);
    const eh = xaSbGetVal(b, al_vec_ref(vs, 6n));
    return xaAirH2lStSetVs(
      st,
      xaAirH2lVsWith(vs, 2n, ((eh === null) ? cur1 : xaSbPut(head(eh), tail(eh), cur1)))
    );
  }
}

/**
 * Blocks whose `br` terminator only tests the vector-family `h.is` the block computes last: block index ->
 * `(cvar x-op subtags t-name f-name t-idx src)`. The test result has no other use, neither target takes arguments, and the
 * true target has no other predecessor (nor an instruction operand naming it), so the subtag the fused test loads
 * dominates that target (`xa-air-h2l-emit-is-br`).
 */
export function xaAirH2lFuseBlocks(blocks: unknown, nb: unknown, blkidx: unknown, emap: unknown, irefs: unknown): unknown {
  const cands = xaAirH2lFuseCands(blocks, 0n, nb, blkidx, emap, irefs, new Map());
  if ((al_len(cands) === 0n)) {
    return cands;
  } else {
    const ks = mapKeys(cands);
    const uses = xaAirH2lFuseUses(blocks, 0n, nb, xaAirH2lFuseCvars(ks, cands, new Map()), new Map());
    return xaAirH2lFuseKeep(ks, cands, uses, new Map());
  }
}

/** Collect `xa-air-h2l-fuse-cand` entries of blocks `b..nb-1` into `acc`. */
export function xaAirH2lFuseCands(blocks: unknown, b: unknown, nb: unknown, blkidx: unknown, emap: unknown, irefs: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return acc;
  } else {
    const c = xaAirH2lFuseCand(al_vec_ref(blocks, b), blkidx, emap, irefs);
    return xaAirH2lFuseCands(blocks, al_wrap((b + 1n)), nb, blkidx, emap, irefs, ((c === null) ? acc : xaSbPut(b, c, acc)));
  }
}

/** Fusion entry of one block (see `xa-air-h2l-fuse-blocks`; the single-use check comes later), else nil. */
export function xaAirH2lFuseCand(blk: unknown, blkidx: unknown, emap: unknown, irefs: unknown): unknown {
  const term = xaAirBlkTerm(blk);
  const insts = xaAirBlkInsts(blk);
  const n = al_len(insts);
  const targs = ((term === null) ? null : xaAirTermArgs(term));
  if (((term === null) ||
    (n === 0n) ||
    (!(al_equal(al_str(xaAirTermOp(term)), "br"))) ||
    (!(xaListLen(targs) === 3n)))) {
    return null;
  } else {
    const cop = nth(0n, targs);
    const tref = nth(1n, targs);
    const fref = nth(2n, targs);
    const ins = al_vec_ref(insts, al_wrap((n - 1n)));
    const dsts = xaAirInstDsts(ins);
    const iargs = xaAirInstArgs(ins);
    const kd = (
      ((xaListLen(iargs) === 2n) && al_eq(xaAirVOpTag(nth(0n, iargs)), sym("imm-kind")))
        ? al_str(xaAirVOpArg1(nth(0n, iargs)))
        : null
    );
    if ((al_eq(xaAirVOpTag(cop), sym("var")) &&
      al_eq(xaAirVOpTag(tref), sym("blk-ref")) &&
      al_eq(xaAirVOpTag(fref), sym("blk-ref")) &&
      (nth(2n, tref) === null) &&
      (nth(2n, fref) === null) &&
      (!(al_equal(nth(1n, tref), nth(1n, fref)))) &&
      pairp(dsts) &&
      (tail(dsts) === null) &&
      al_equal(head(head(dsts)), xaAirVOpArg1(cop)) &&
      al_equal(al_str(xaAirInstOp(ins)), "h.is") &&
      (!(kd === null)) &&
      al_truthy(xaAirH2lMpVecFamP(kd)) &&
      al_eq(xaAirVOpTag(nth(1n, iargs)), sym("var")) &&
      al_truthy((() => {
        const edges = (emap.get(nth(1n, tref)) ?? null);
        return (pairp(edges) && al_bool((tail(edges) === null)));
      })()) &&
      (xaSbGetVal(nth(1n, tref), irefs) === null) &&
      al_truthy(xaSbHasP(nth(1n, tref), blkidx)))) {
      return [
        xaAirVOpArg1(cop),
        nth(1n, iargs),
        tail(xaAirH2lKindSpec(kd)),
        nth(1n, tref),
        nth(1n, fref),
        xaSbGetVal(nth(1n, tref), blkidx),
        xaAirInstSrc(ins)
      ];
    } else {
      return null;
    }
  }
}

/** Set of the candidates' test result names. */
export function xaAirH2lFuseCvars(ks: unknown, cands: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    return xaAirH2lFuseCvars(tail(ks), cands, xaSbPut(head(xaSbGetVal(head(ks), cands)), true, acc));
  }
}

/** Count the operand uses of the names in `cset` across every instruction and terminator of blocks `b..nb-1`. */
export function xaAirH2lFuseUses(blocks: unknown, b: unknown, nb: unknown, cset: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return acc;
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const term = xaAirBlkTerm(blk);
    const a1 = xaAirH2lFuseUsesInsts(insts, 0n, al_len(insts), cset, acc);
    return xaAirH2lFuseUses(blocks, al_wrap((b + 1n)), nb, cset, ((term === null) ? a1 : xaAirH2lFuseCountOps(xaAirTermArgs(term), cset, a1)));
  }
}

/** Count candidate uses in the operands of instructions `i..n-1`. */
export function xaAirH2lFuseUsesInsts(insts: unknown, i: unknown, n: unknown, cset: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    return xaAirH2lFuseUsesInsts(insts, al_wrap((i + 1n)), n, cset, xaAirH2lFuseCountOps(xaAirInstArgs(al_vec_ref(insts, i)), cset, acc));
  }
}

/** Count candidate `var` operands, including those inside `blk-ref` argument lists and `sw-arm` groups. */
export function xaAirH2lFuseCountOps(ops: unknown, cset: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return acc;
  } else {
    const o = head(ops);
    if ((!pairp(o))) {
      return xaAirH2lFuseCountOps(tail(ops), cset, acc);
    } else if (al_eq(head(o), sym("var"))) {
      const nm = nth(1n, o);
      return xaAirH2lFuseCountOps(tail(ops), cset, (
        al_truthy(xaSbHasP(nm, cset))
          ? xaSbPut(nm, al_wrap((1n + (al_truthy(xaSbHasP(nm, acc)) ? xaSbGetVal(nm, acc) : 0n))), acc)
          : acc
      ));
    } else if (al_eq(head(o), sym("blk-ref"))) {
      return xaAirH2lFuseCountOps(xaAppendFast(nth(2n, o), tail(ops)), cset, acc);
    } else if (al_eq(head(o), sym("sw-arm"))) {
      return xaAirH2lFuseCountOps(cons(nth(2n, o), tail(ops)), cset, acc);
    } else {
      return xaAirH2lFuseCountOps(tail(ops), cset, acc);
    }
  }
}

/** Keep the candidates whose test result is used exactly once (by their own `br`). */
export function xaAirH2lFuseKeep(ks: unknown, cands: unknown, uses: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const c = xaSbGetVal(head(ks), cands);
    return xaAirH2lFuseKeep(tail(ks), cands, uses, (al_equal(xaSbGetVal(head(c), uses), 1n) ? xaSbPut(head(ks), c, acc) : acc));
  }
}

/**
 * Lower a fused vector-family test and `br` (`xa-air-h2l-fuse-blocks` entry `fz`) into tag-5 and header-subtag
 * branches straight to the targets, publishing the loaded subtag for the true target, whose only predecessor this
 * test is: its first vector read reuses the subtag instead of reloading the header.
 */
export function xaAirH2lEmitIsBr(fz: unknown, st: unknown): unknown {
  const xOp = xaAirH2lSubstOp(nth(1n, fz), xaAirH2lStSubst(st));
  const subtags = nth(2n, fz);
  const tblk = nth(3n, fz);
  const fblk = nth(4n, fz);
  const src = nth(6n, fz);
  const st0 = xaAirH2lStSetSrc(st, src);
  const wr = xaAirH2lEmitFresh("i64", "l.val.bits", [xOp], st0);
  const tr = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), head(wr)], [sym("imm-i"), 7n]], tail(wr));
  const t5r = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), head(tr)], [sym("imm-i"), 5n]], tail(tr));
  const brh = xaAirH2lFreshBlk(tail(t5r));
  const hblk = head(brh);
  const st1 = (() => {
    const __th_1 = tail(brh);
    const __th_2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(t5r), hblk, null, fblk, null, src), __th_1);
    return xaAirH2lOpenBlk(hblk, null, null, __th_2);
  })();
  const hr = xaAirH2lEmitFresh("i64", "l.load", [[sym("imm-type"), "i64"], xOp, [sym("imm-i"), -5n]], st1);
  const sr = xaAirH2lEmitFresh("i64", "l.and", [[sym("var"), head(hr)], [sym("imm-i"), 248n]], tail(hr));
  const st2 = xaAirH2lEmitSubtagBr(head(sr), subtags, tblk, fblk, src, tail(sr));
  const vs = xaAirH2lStVs(st2);
  if (((vs === null) || (!(al_eq(xaAirVOpTag(xOp), sym("var")))))) {
    return st2;
  } else {
    return xaAirH2lStSetVs(
      st2,
      xaAirH2lVsWith(vs, 6n, xaSbPut(nth(5n, fz), cons(xaAirVOpArg1(xOp), head(sr)), al_vec_ref(vs, 6n)))
    );
  }
}

/** Branch on masked subtag `subv`: each listed subtag jumps to `tblk`, and a mismatch of the last one to `fblk`. */
export function xaAirH2lEmitSubtagBr(subv: unknown, subtags: unknown, tblk: unknown, fblk: unknown, src: unknown, st: unknown): unknown {
  const cr = xaAirH2lEmitFresh("b1", "l.eq", [[sym("var"), subv], [sym("imm-i"), head(subtags)]], st);
  if ((tail(subtags) === null)) {
    return xaAirH2lCloseBlk(xaAirH2lBrTerm(head(cr), tblk, null, fblk, null, src), tail(cr));
  } else {
    const brn = xaAirH2lFreshBlk(tail(cr));
    const __th_1 = tail(brn);
    const __th_2 = xaAirH2lCloseBlk(xaAirH2lBrTerm(head(cr), tblk, null, head(brn), null, src), __th_1);
    const __th_3 = xaAirH2lOpenBlk(head(brn), null, null, __th_2);
    return xaAirH2lEmitSubtagBr(subv, tail(subtags), tblk, fblk, src, __th_3);
  }
}

/** Copy of the 9-slot vector shape state `vs` with slot `i` replaced by `v`. */
export function xaAirH2lVsWith(vs: unknown, i: unknown, v: unknown): unknown {
  return [
    ((i === 0n) ? v : al_vec_ref(vs, 0n)),
    ((i === 1n) ? v : al_vec_ref(vs, 1n)),
    ((i === 2n) ? v : al_vec_ref(vs, 2n)),
    ((i === 3n) ? v : al_vec_ref(vs, 3n)),
    ((i === 4n) ? v : al_vec_ref(vs, 4n)),
    ((i === 5n) ? v : al_vec_ref(vs, 5n)),
    ((i === 6n) ? v : al_vec_ref(vs, 6n)),
    ((i === 7n) ? v : al_vec_ref(vs, 7n)),
    ((i === 8n) ? v : al_vec_ref(vs, 8n)),
    ((i === 9n) ? v : al_vec_ref(vs, 9n)),
    ((i === 10n) ? v : al_vec_ref(vs, 10n))
  ];
}

/** Add each skipped read's `result -> reused result` pair to the refine/check substitution map. */
export function xaAirH2lVsMergeSubst(ks: unknown, cse: unknown, subst: unknown): unknown {
  if ((ks === null)) {
    return subst;
  } else {
    return xaAirH2lVsMergeSubst(tail(ks), cse, xaSbPut(head(ks), xaSbGetVal(head(ks), cse), subst));
  }
}

/** Finish lowering block `b`: remember its published headers for the blocks it dominates. */
export function xaAirH2lVsLeave(b: unknown, st: unknown): unknown {
  const vs = xaAirH2lStVs(st);
  if ((vs === null)) {
    return st;
  } else {
    return xaAirH2lStSetVs(st, xaAirH2lVsWith(vs, 3n, xaSbPut(b, al_vec_ref(vs, 2n), al_vec_ref(vs, 3n))));
  }
}

/**
 * Legalize one AIR-H function into AIR-L using module data kinds: check the consumed-builder freeze sites
 * (xa-air-sbf-fn), peel small block-0 u64 loops when Pass B unboxes at least one param, seed kinds/substs,
 * compute f64/u64 box elision, lower all blocks, and rebuild indices.
 */
export function xaAirH2lFnWithData(fn0: unknown, dataMap: unknown): unknown {
  const fnBase = xaAirSbfFn(xaAirWproofGate(fn0, dataMap));
  const fnPeeled = xaWordU64PeelEntry(fnBase, dataMap);
  return xaAirH2lFnCore(fnPeeled, fnBase, dataMap);
}

export function xaAirH2lFnCore(fn: unknown, fnBase: unknown, dataMap: unknown): unknown {
  const fparams = xaAirFnParams(fn);
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  const valtbl = xaAirFnValtbl(fn);
  const blkidx = xaAirFnBlkidx(fn);
  const sr = xaAirH2lSeedBlksU(
    blocks,
    0n,
    nb,
    fparams,
    null,
    0n,
    0n,
    new Map(),
    new Map(),
    null,
    new Map(),
    0n,
    dataMap
  );
  const meta = xaAirH2lScanMetaU(
    blocks,
    0n,
    nb,
    null,
    0n,
    0n,
    head(sr),
    valtbl,
    new Map(),
    new Map(),
    null,
    sym("none")
  );
  const escan = head(meta);
  const kmap1 = (
    (nb <= 1n)
      ? nth(1n, sr)
      : xaAirH2lPropMultiPred(blocks, nb, escan, xaAirH2lPropSinglePred(blocks, 1n, nb, head(escan), tail(escan), nth(1n, sr)))
  );
  const hasReg = nth(1n, meta);
  const hasF64 = nth(4n, sr);
  const hasClaim = al_or(nth(5n, sr), () => al_bool((!(xaAirWproofTbl(dataMap) === null))));
  const vsr = (
    (al_truthy(hasReg) || (al_len(tail(escan)) > 0n))
      ? null
      : xaAirH2lVsAnalyze(fn, head(sr), valtbl, dataMap, nth(2n, meta))
  );
  const subst0 = ((vsr === null) ? head(sr) : xaAirH2lVsMergeSubst(mapKeys(head(vsr)), head(vsr), head(sr)));
  const em0 = new Map();
  const finfo = (
    (nth(2n, sr) === null)
      ? [em0, null, em0]
      : xaAirH2lF64Sites(reverse(nth(2n, sr)), valtbl, blocks, subst0, kmap1, new Map(), null, new Map())
  );
  const fsel = (
    (al_truthy(hasReg) || (!al_truthy(hasF64)) || (nb <= 1n))
      ? [em0, em0, null, em0, em0]
      : xaAirH2lFpSelect(blocks, nb, blkidx, escan, kmap1, subst0, valtbl, head(finfo))
  );
  const conv0 = head(fsel);
  const bpm = nth(2n, fsel);
  const pbox = nth(2n, finfo);
  const elideM = (
    (nth(1n, finfo) === null)
      ? em0
      : xaAirH2lF64ElideSet(blocks, nb, valtbl, subst0, kmap1, conv0, bpm, finfo, nth(4n, fsel))
  );
  const o2P = (
    al_truthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "loop-opt"))
      ? al_bool((!(al_truthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "wasm-compact")))))
      : null
  );
  const uvals0 = (al_truthy(nth(6n, sr)) ? xaAirH2lReserveParams(fparams, valtbl) : null);
  const st0a = xaAirH2lStSetO2(
    xaAirH2lStSetElidebox(
      xaAirH2lStSetKinds(xaAirH2lMkSt(uvals0, blkidx, subst0), kmap1, dataMap),
      elideM
    ),
    o2P
  );
  const lc = nth(3n, sr);
  const st0l = xaAirH2lStSetLocalf(st0a, ((al_len(lc) === 0n) ? lc : xaAirH2lLocalfPrune(blocks, 0n, nb, lc)));
  const st0v = (
    (vsr === null)
      ? st0l
      : xaAirH2lStSetVs(
        st0l,
        xaAirH2lVsWith(tail(vsr), 7n, xaAirH2lFuseBlocks(blocks, nb, blkidx, head(escan), tail(escan)))
      )
  );
  const st0b = (al_truthy(hasReg) ? xaAirH2lStSetTraptype(st0v, sym("no-share")) : st0v);
  const fpn = (
    (al_len(conv0) === 0n)
      ? null
      : xaAirH2lFpNames(mapKeys(conv0), nth(1n, fsel), new Map(), new Map(), st0b)
  );
  const fp = ((fpn === null) ? null : [head(head(fpn)), tail(head(fpn)), bpm, nth(3n, fsel)]);
  const st0f = ((fpn === null) ? st0b : tail(fpn));
  const ur = xaWordU64Init(blocks, nb, blkidx, escan, kmap1, subst0, valtbl, dataMap, hasReg, conv0, st0f);
  const up = head(ur);
  const st0 = tail(ur);
  if (((up === null) && (!(al_eq(fn, fnBase))))) {
    return xaAirH2lFnCore(fnBase, fnBase, dataMap);
  } else {
    const seed = ((al_len(pbox) === 0n) ? ((fp === null) ? em0 : nth(1n, fp)) : ((fp === null) ? pbox : xaAirH2lMergeMaps(mapKeys(pbox), pbox, nth(1n, fp))));
    const st1 = xaAirH2lBlksLoop(blocks, 0n, nb, valtbl, fp, up, seed, st0);
    const tt = xaAirH2lStTraptype(st1);
    const st2 = (pairp(tt) ? xaAirH2lEmitSharedTrapBlks(tt, st1) : st1);
    const rblks0 = reverse(xaAirH2lStFblks(st2));
    const rawBlks = (al_truthy(hasClaim) ? xaAirWproofStripRaw(rblks0) : rblks0);
    const bi = xaAirLBuildBlksLoop(rawBlks, 0n, null, null, null, em0, null, 0n, em0);
    return xaAirH2lContractFn(
      xaAirMkFn(
        xaAirFnName(fn),
        (al_truthy(hasClaim) ? xaAirWproofStripPs(fparams) : fparams),
        xaAirFnRets(fn),
        xaAirFnEffects(fn),
        xaAirFnCaps(fn),
        xaAirListToVec(nth(0n, bi)),
        nth(1n, bi),
        nth(2n, bi),
        nth(3n, bi),
        xaDwsH2lRemapLocals(xaAirFnAttrs(fn), xaAirH2lStF64map(st2))
      )
    );
  }
}

/** Legalize a standalone AIR-H function into AIR-L with an empty module data-kind map. */
export function xaAirH2lFn(fn: unknown): unknown {
  return xaAirH2lFnWithData(fn, new Map());
}

/** Legalize every function in a module from AIR-H to AIR-L in order. */
export function xaAirH2lFnsLoop(fns: unknown, dataMap: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    return xaAirH2lFnsLoop(tail(fns), dataMap, cons(xaAirH2lFnWithData(head(fns), dataMap), acc));
  }
}

/**
 * Legalize an entire AIR-H module into AIR-L and recompute exact interprocedural effect summaries on the
 * lowered functions.
 */
export function xaAirH2lMod(hmod: unknown): unknown {
  const wcr = xaAirWproofCertifyFns(xaAirModFuncs(hmod), xaAirH2lBuildDataKinds(xaAirModData(hmod), new Map()));
  const fns1 = xaAirH2lFnsLoop(head(wcr), tail(wcr), null);
  const privP = xaAirVHasAttrP(xaAirModAttrs(hmod), "privileged");
  const fns = xaAirLFixEffectsOpts(fns1, privP);
  return xaAirOk(xaAirMkMod(xaAirModName(hmod), xaAirModData(hmod), fns, xaAirModAttrs(hmod)));
}

/** Public API: lower module forms to AIR-H, verify, legalize to AIR-L, and verify the resulting AIR-L module. */
export function xaAirLowerToLModForms(modName: unknown, forms: unknown, topFnName: unknown): unknown {
  const hr = xaAirLowerModForms(modName, forms, topFnName);
  if (al_truthy(xaAirErrP(hr))) {
    return hr;
  } else {
    const hmod = tail(hr);
    const privP = xaAirVHasAttrP(xaAirModAttrs(hmod), "privileged");
    const vr1 = xaAirVerifyModOpts(hmod, privP);
    if ((head(vr1) === null)) {
      return xaAirErr(xaAirLJoinErrs(nth(1n, vr1), ""));
    } else {
      const lr = xaAirH2lMod(hmod);
      if (al_truthy(xaAirErrP(lr))) {
        return lr;
      } else {
        const lmod = tail(lr);
        const vr2 = xaAirVerifyModOpts(lmod, privP);
        if ((head(vr2) === null)) {
          return xaAirErr(xaAirLJoinErrs(nth(1n, vr2), ""));
        } else {
          return xaAirOk(lmod);
        }
      }
    }
  }
}

/** Public API: lower module forms to verified AIR-L using the default `xa_main` entry function name. */
export function xaAirLowerToLForms(modName: unknown, forms: unknown): unknown {
  return xaAirLowerToLModForms(modName, forms, "xa_main");
}

/** Public API: parse an ALIEN source string, lower and verify to AIR-L, and pretty-print as AIR text. */
export function xaAirLowerToLText(modName: unknown, src: unknown): unknown {
  if ((!stringp(src))) {
    return xaAirErr("air-lower: expected string source");
  } else {
    const forms = xaStdParseLisp(src);
    const lr = xaAirLowerToLForms(modName, forms);
    if (al_truthy(xaAirErrP(lr))) {
      return lr;
    } else {
      return xaAirOk(xaAirPrintMod(tail(lr)));
    }
  }
}

