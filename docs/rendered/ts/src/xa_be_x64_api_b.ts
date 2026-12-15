// [Alien pure view (ts) | 224 fns, 0 structs | 3 effectful]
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

/** Scan one AIR-L function's block terminators for single-value return eligibility, returning `(cons ok-p tail-dep-lbls)`. */
export function xaBeX64SvScanBlks(blks: unknown, i: unknown, n: unknown, fnLblMap: unknown, deps: unknown): unknown {
  if ((i >= n)) {
    return cons(true, deps);
  } else {
    const blk = xaAirVBlkAt(blks, i);
    const tm = xaAirBlkTerm(blk);
    if ((tm === null)) {
      return xaBeX64SvScanBlks(blks, al_wrap((i + 1n)), n, fnLblMap, deps);
    } else {
      const top0 = xaAirTermOp(tm);
      const top = (stringp(top0) ? top0 : (symbolp(top0) ? symbolToString(top0) : al_str(top0)));
      const targs = xaAirTermArgs(tm);
      if (al_equal(top, "ret")) {
        if ((xaListLen(targs) > 1n)) {
          return cons(null, null);
        } else {
          return xaBeX64SvScanBlks(blks, al_wrap((i + 1n)), n, fnLblMap, deps);
        }
      } else if ((al_equal(top, "tailcall") || al_equal(top, "tailcall.u"))) {
        const flbl = xaBeX64FnLbl(xaAirVCalleeName(targs), fnLblMap);
        return xaBeX64SvScanBlks(blks, al_wrap((i + 1n)), n, fnLblMap, cons(flbl, deps));
      } else if (al_equal(top, "tailcall.rt")) {
        const rnm = xaAirVCalleeName(targs);
        if (al_truthy(xaBeX64PeepRtSvP(rnm))) {
          return xaBeX64SvScanBlks(blks, al_wrap((i + 1n)), n, fnLblMap, deps);
        } else {
          return cons(null, null);
        }
      } else if ((al_equal(top, "tailcall.clo") || al_equal(top, "h.catch-ret"))) {
        return cons(null, null);
      } else {
        return xaBeX64SvScanBlks(blks, al_wrap((i + 1n)), n, fnLblMap, deps);
      }
    }
  }
}

/** Initial optimistic scan over `funcs`, returning `(cons sv-map dep-alist)` for greatest-fixpoint single-value pruning. */
export function xaBeX64SvInitLoop(funcs: unknown, fnLblMap: unknown, svM: unknown, deps: unknown): unknown {
  if ((funcs === null)) {
    return cons(svM, deps);
  } else {
    const fn = head(funcs);
    const blks = xaAirFnBlocks(fn);
    const flbl = xaBeX64FnLbl(xaAirFnName(fn), fnLblMap);
    const sr = (
      al_truthy(xaAirFnNoSvClearP(fn))
        ? cons(null, null)
        : xaBeX64SvScanBlks(blks, 0n, xaAirVNblks(blks), fnLblMap, null)
    );
    if (al_truthy(head(sr))) {
      return xaBeX64SvInitLoop(tail(funcs), fnLblMap, mapPut(svM, flbl, true), ((tail(sr) === null) ? deps : cons(cons(flbl, tail(sr)), deps)));
    } else {
      return xaBeX64SvInitLoop(tail(funcs), fnLblMap, svM, deps);
    }
  }
}

/** One pruning pass of greatest-fixpoint single-value analysis over `deps`, returning `(list sv-m1 next-deps changed-p)`. */
export function xaBeX64SvPrunePass(deps: unknown, svM: unknown, keep: unknown, chg: unknown): unknown {
  if ((deps === null)) {
    return [svM, keep, chg];
  } else {
    const ent = head(deps);
    const flbl = head(ent);
    if ((!svM.has(flbl))) {
      return xaBeX64SvPrunePass(tail(deps), svM, keep, chg);
    } else if (al_truthy(xaAirPwfRoCsInP(tail(ent), svM))) {
      return xaBeX64SvPrunePass(tail(deps), svM, cons(ent, keep), chg);
    } else {
      return xaBeX64SvPrunePass(tail(deps), mapDel(svM, flbl), keep, true);
    }
  }
}

/** Iterate single-value tailcall pruning to a fixed point. */
export function xaBeX64SvFixpoint(deps: unknown, svM: unknown): unknown {
  const pr = xaBeX64SvPrunePass(deps, svM, null, null);
  if (al_truthy(nth(2n, pr))) {
    return xaBeX64SvFixpoint(nth(1n, pr), nth(0n, pr));
  } else {
    return nth(0n, pr);
  }
}

/** Compute the exact set of module function labels guaranteed to return with `gs:[224] == 0`. */
export function xaBeX64ComputeSvLbls(funcs: unknown, fnLblMap: unknown): unknown {
  const ir = xaBeX64SvInitLoop(funcs, fnLblMap, new Map(), null);
  if ((tail(ir) === null)) {
    return head(ir);
  } else {
    return xaBeX64SvFixpoint(tail(ir), head(ir));
  }
}

/**
 * Classify a call for transitive GC analysis. Only explicit, audited runtime
 * entries qualify; an instruction-level `nogc` hint is not a transitive proof.
 * Tail calls carrying `(attr ret-guard ...)` lower through `rt_tail_guard`, so
 * they are excluded to stay aligned with MIR verification.
 */
// local
function xaBeX64NogcCallDeps(op: unknown, args: unknown, attrs: unknown, deps: unknown): unknown {
  const callee = xaAirVCalleeName(args);
  if (((callee === null) ||
    al_truthy(xaAirVHasAttrP(attrs, "safepoint")) ||
    al_truthy(xaAirVHasAttrP(attrs, "ret-guard")))) {
    return null;
  } else if (al_truthy(xaAirVCallOpP(op))) {
    return cons(callee, (al_eq(deps, true) ? null : deps));
  } else if ((al_truthy(xaBeX64RtNogcP(callee)) &&
    (!(al_truthy(stringEqAt(callee, 0n, "rt_arena_")))) &&
    (!(al_equal(op, "tailcall.rt") && al_truthy(xaBeX64RtVariadicP(callee)))))) {
    return deps;
  } else {
    return null;
  }
}

/**
 * Scan one block's instructions. Dependencies are t (none yet), a nonempty
 * list of callees, or nil for a locally unproved function.
 */
// local
function xaBeX64NogcInstDeps(insts: unknown, i: unknown, n: unknown, deps: unknown): unknown {
  if (((deps === null) || (i >= n))) {
    return deps;
  } else {
    const ins = xaAirVInstAt(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const d1 = ((al_truthy(xaAirVCallOpP(op)) || al_equal(op, "call.rt")) ? xaBeX64NogcCallDeps(op, xaAirInstArgs(ins), xaAirInstAttrs(ins), deps) : ((al_equal(op, "h.const") || al_equal(op, "h.refine")) ? deps : (al_truthy(stringEqAt(op, 0n, "v.")) ? deps : ((al_truthy(stringEqAt(op, 0n, "l.")) &&
      (!(al_equal(op, "l.alloc") ||
        al_equal(op, "l.alloc.fill") ||
        al_equal(op, "l.gc.poll") ||
        al_equal(op, "l.sys") ||
        al_equal(op, "l.store.wb")))) ? deps : null))));
    return xaBeX64NogcInstDeps(insts, al_wrap((i + 1n)), n, d1);
  }
}

/**
 * Scan every block, including cold overflow paths and tail jumps that leave
 * no MIR safepoint in this frame but can still allocate in the destination.
 */
// local
function xaBeX64NogcBlkDeps(blocks: unknown, i: unknown, n: unknown, deps: unknown): unknown {
  if (((deps === null) || (i >= n))) {
    return deps;
  } else {
    const blk = xaAirVBlkAt(blocks, i);
    const ins = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    const op = al_str(xaAirTermOp(tm));
    const args = xaAirTermArgs(tm);
    const d1 = (al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")) ? null : ((al_truthy(xaAirVCallOpP(op)) || al_equal(op, "tailcall.rt")) ? xaBeX64NogcCallDeps(op, args, xaAirTermAttrs(tm), deps) : ((al_equal(op, "ret") ||
      al_equal(op, "jump") ||
      al_equal(op, "br") ||
      al_equal(op, "switch") ||
      al_equal(op, "unreachable")) ? deps : ((al_equal(op, "trap") && (!(al_equal(al_str(xaAirVOpArg1(head(args))), "user")))) ? deps : null))));
    return xaBeX64NogcBlkDeps(blocks, al_wrap((i + 1n)), n, xaBeX64NogcInstDeps(ins, 0n, xaAirVNinsts(ins), d1));
  }
}

/**
 * Collect optimistic candidates and edges. Calls to missing or GC-capable
 * functions are rejected by pruning, while closed recursive cycles survive.
 */
// local
function xaBeX64NogcInit(funcs: unknown, candidates: unknown, edges: unknown): unknown {
  if ((funcs === null)) {
    return cons(candidates, edges);
  } else {
    const fn = head(funcs);
    const nm = xaAirFnName(fn);
    const blocks = xaAirFnBlocks(fn);
    const deps = xaBeX64NogcBlkDeps(blocks, 0n, xaAirVNblks(blocks), true);
    return xaBeX64NogcInit(tail(funcs), (al_truthy(deps) ? mapPut(candidates, nm, true) : candidates), (pairp(deps) ? cons(cons(nm, deps), edges) : edges));
  }
}

/**
 * Prove transitive no-GC over the functions actually supplied to this backend
 * invocation. External callees (including other XAO shards) remain unknown.
 */
export function xaBeX64ComputeNogcFns(funcs: unknown): unknown {
  const init = xaBeX64NogcInit(funcs, new Map(), null);
  return xaBeX64MapOrNil(xaBeX64SvFixpoint(tail(init), head(init)));
}

/**
 * Whitelist non-allocating runtime entries that never read/write `r12`/`r13` (neither inline nor out-of-line)
 * and never require GC-rooted argv staging.
 */
export function xaBeX64RtNhrP(callee: unknown): unknown {
  return (
    al_truthy(xaBeX64RtNogcP(callee))
      ? (
        al_bool((!(al_truthy(stringEqAt(callee, 0n, "rt_arena_"))))) &&
        (
          al_bool((!al_truthy(xaBeX64RtVariadicP(callee)))) &&
          (
            al_bool((!(al_equal(callee, "rt_rem_slot")))) &&
            (
              al_bool((!(al_equal(callee, "rt_b_recv_stash_put")))) &&
              (
                al_bool((!(al_equal(callee, "rt_ffi_memset")))) &&
                (
                  al_bool((!(al_equal(callee, "rt_fatal_str")))) &&
                  (
                    al_bool((!(al_equal(callee, "rt_w1d_in_nursery")))) &&
                    (
                      al_bool((!(al_equal(callee, "rt_w1d_vec_writable")))) &&
                      (
                        al_bool((!(al_equal(callee, "rt_w1d_hash_seed")))) &&
                        (
                          al_bool((!(al_equal(callee, "rt_w1d_strbuf_writable")))) &&
                          (
                            al_bool((!(al_equal(callee, "rt_b_equal")))) &&
                            (
                              al_bool((!(al_equal(callee, "rt_equal_bool")))) &&
                              (
                                al_bool((!(al_equal(callee, "rt_b_map_get")))) &&
                                (
                                  al_bool((!(al_equal(callee, "rt_b_map_has")))) &&
                                  (
                                    al_bool((!(al_equal(callee, "rt_b_map_get_raw")))) &&
                                    (
                                      al_bool((!(al_equal(callee, "rt_b_map_get_id_sub")))) &&
                                      (
                                        al_bool((!(al_equal(callee, "rt_b_map_has_raw")))) &&
                                        (
                                          al_bool((!(al_equal(callee, "rt_b_map_get_str_sub")))) &&
                                          (
                                            al_bool((!(al_equal(callee, "rt_b_map_get_sym_raw")))) &&
                                            (
                                              al_bool((!(al_equal(callee, "rt_b_map_has_sym_raw")))) &&
                                              (
                                                al_bool((!(al_equal(callee, "rt_map_get_str_range")))) &&
                                                (
                                                  al_bool((!(al_equal(callee, "rt_b_fx_add")))) &&
                                                  (
                                                    al_bool((!(al_equal(callee, "rt_b_fx_sub")))) &&
                                                    (
                                                      al_bool((!(al_equal(callee, "rt_b_fx_mul")))) &&
                                                      (al_bool((!(al_equal(callee, "rt_b_fx_div")))) && al_bool((!(al_equal(callee, "rt_b_fx_mod")))))
                                                    )
                                                  )
                                                )
                                              )
                                            )
                                          )
                                        )
                                      )
                                    )
                                  )
                                )
                              )
                            )
                          )
                        )
                      )
                    )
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

/** Names of the raw-ABI module leaves (`no-tc`, such as Alien-S `call-leaf` targets) among the functions being compiled. */
export function xaBeX64LeafFns(funcs: unknown, m: unknown): unknown {
  if ((funcs === null)) {
    return m;
  } else if (al_truthy(xaAirVHasAttrP(xaAirFnAttrs(head(funcs)), "no-tc"))) {
    return xaBeX64LeafFns(tail(funcs), mapPut(m, xaAirFnName(head(funcs)), true));
  } else {
    return xaBeX64LeafFns(tail(funcs), m);
  }
}

/**
 * A non-safepoint `call.rt` (site `nogc` hint, no GC/alloc/io effects) to a `no-tc` leaf compiled in the same module:
 * the callee runs without an Alien thread context, so it cannot reach the collector, and the caller's analysis may
 * treat the site as an ordinary call-graph edge whose callee body is then checked transitively.
 */
export function xaBeX64LeafCallP(op: unknown, callee: unknown, attrs: unknown, leafM: unknown): unknown {
  return (
    (!(leafM === null))
      ? (
        al_equal(op, "call.rt")
          ? (
            leafM.has(callee)
              ? (
                pairp(attrs)
                  ? (() => {
                    const ng = xaAirVGetAttr(attrs, "nogc");
                    return (
                      al_bool((!(ng === null))) &&
                      (
                        al_bool((!(tail(ng) === null))) &&
                        al_bool(((tail(xaAirVAttrEffMask(attrs, 0n, null)) & 28n) === 0n))
                      )
                    );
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

/**
 * Classify a call for transitive no-heap-regs analysis (strictly stronger than `nogc`: rejects heap-reg RT helpers,
 * variadic staging calls, and `ret-guard` tail calls lowered through `rt_tail_guard`, so `r12`/`r13` can be
 * unlocked as callee-saved GPRs in uncounted frames).
 */
// local
function xaBeX64NhrCallDeps(op: unknown, args: unknown, attrs: unknown, deps: unknown, leafM: unknown): unknown {
  const callee = xaAirVCalleeName(args);
  if (((callee === null) ||
    al_truthy(xaAirVHasAttrP(attrs, "safepoint")) ||
    al_truthy(xaAirVHasAttrP(attrs, "ret-guard")))) {
    return null;
  } else if (al_truthy(xaAirVCallOpP(op))) {
    return cons(callee, (al_eq(deps, true) ? null : deps));
  } else if (al_truthy(xaBeX64RtNhrP(callee))) {
    return deps;
  } else if (al_truthy(xaBeX64LeafCallP(op, callee, attrs, leafM))) {
    return cons(callee, (al_eq(deps, true) ? null : deps));
  } else {
    return null;
  }
}

/** Scan one block's instructions for no-heap-regs eligibility (excluding alloc, GC, WB, syscall, hp/hl, and fp.get). */
// local
function xaBeX64NhrInstDeps(insts: unknown, i: unknown, n: unknown, deps: unknown, leafM: unknown): unknown {
  if (((deps === null) || (i >= n))) {
    return deps;
  } else {
    const ins = xaAirVInstAt(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const d1 = ((al_truthy(xaAirVCallOpP(op)) || al_equal(op, "call.rt")) ? xaBeX64NhrCallDeps(op, xaAirInstArgs(ins), xaAirInstAttrs(ins), deps, leafM) : ((al_equal(op, "h.const") || al_equal(op, "h.refine")) ? deps : (al_truthy(stringEqAt(op, 0n, "v.")) ? deps : ((al_truthy(stringEqAt(op, 0n, "l.")) &&
      (!(al_equal(op, "l.alloc") ||
        al_equal(op, "l.alloc.fill") ||
        al_equal(op, "l.gc.poll") ||
        al_equal(op, "l.sys") ||
        al_equal(op, "l.store.wb") ||
        al_equal(op, "l.fp.get") ||
        al_equal(op, "l.arena.enter") ||
        al_equal(op, "l.arena.exit") ||
        al_equal(op, "l.hp.get") ||
        al_equal(op, "l.hp.set") ||
        al_equal(op, "l.hl.get") ||
        al_equal(op, "l.hl.set")))) ? deps : null))));
    return xaBeX64NhrInstDeps(insts, al_wrap((i + 1n)), n, d1, leafM);
  }
}

/** Scan all blocks of one function for no-heap-regs eligibility (rejecting handlers, user traps, and non-nhr calls). */
// local
function xaBeX64NhrBlkDeps(blocks: unknown, i: unknown, n: unknown, deps: unknown, leafM: unknown): unknown {
  if (((deps === null) || (i >= n))) {
    return deps;
  } else {
    const blk = xaAirVBlkAt(blocks, i);
    const ins = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    const op = al_str(xaAirTermOp(tm));
    const args = xaAirTermArgs(tm);
    const d1 = (al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")) ? null : ((al_truthy(xaAirVCallOpP(op)) || al_equal(op, "tailcall.rt")) ? xaBeX64NhrCallDeps(op, args, xaAirTermAttrs(tm), deps, leafM) : ((al_equal(op, "ret") ||
      al_equal(op, "jump") ||
      al_equal(op, "br") ||
      al_equal(op, "switch") ||
      al_equal(op, "unreachable")) ? deps : ((al_equal(op, "trap") && (!(al_equal(al_str(xaAirVOpArg1(head(args))), "user")))) ? deps : null))));
    return xaBeX64NhrBlkDeps(blocks, al_wrap((i + 1n)), n, xaBeX64NhrInstDeps(ins, 0n, xaAirVNinsts(ins), d1, leafM), leafM);
  }
}

/** Collect optimistic no-heap-regs candidates and call-graph edges across `funcs` for GFP pruning. */
// local
function xaBeX64NhrInit(funcs: unknown, candidates: unknown, edges: unknown, leafM: unknown): unknown {
  if ((funcs === null)) {
    return cons(candidates, edges);
  } else {
    const fn = head(funcs);
    const nm = xaAirFnName(fn);
    const blocks = xaAirFnBlocks(fn);
    const deps = xaBeX64NhrBlkDeps(blocks, 0n, xaAirVNblks(blocks), true, leafM);
    return xaBeX64NhrInit(tail(funcs), (al_truthy(deps) ? mapPut(candidates, nm, true) : candidates), (pairp(deps) ? cons(cons(nm, deps), edges) : edges), leafM);
  }
}

/**
 * Prove transitive no-heap-regs over `funcs`: functions in the returned map never read/write `r12`/`r13`
 * directly or transitively (even across mutual recursion) and can unlock `r12`/`r13` as callee-saved GPRs.
 */
export function xaBeX64ComputeNhrFns(funcs: unknown): unknown {
  const init = xaBeX64NhrInit(funcs, new Map(), null, xaBeX64LeafFns(funcs, new Map()));
  return xaBeX64MapOrNil(xaBeX64SvFixpoint(tail(init), head(init)));
}

/** Build a hoisted `(nhr-fns . nhr-target)` context once per module/chunk (or nil when no function qualifies). */
export function xaBeX64MkNhrCtx(funcs: unknown, target: unknown): unknown {
  if (((target === null) || (!(al_equal(xaAirRaTgtName(target), "x86-64"))))) {
    return null;
  } else {
    const nhr = xaBeX64ComputeNhrFns(funcs);
    if ((nhr === null)) {
      return null;
    } else {
      return cons(nhr, xaAirRaTargetX64ForNhr(target));
    }
  }
}

/**
 * Single-function no-heap-regs check for callers without module-wide facts: succeeds on leaf, RT-nhr-only,
 * or purely self-recursive functions.
 */
export function xaBeX64FnLocalNhrP(airFn: unknown): unknown {
  const blocks = xaAirFnBlocks(airFn);
  const deps = xaBeX64NhrBlkDeps(blocks, 0n, xaAirVNblks(blocks), true, null);
  if ((deps === null)) {
    return null;
  } else if (al_eq(deps, true)) {
    return true;
  } else {
    return xaBeX64JrfAllP(deps, xaAirFnName(airFn));
  }
}

/**
 * Initial IPRA state `(vec leaf-m name-m lbl-m callee-m)` (no-tc no-heap-regs leaves; callee name and label -> mask;
 * leaves called from inside the module), or nil.
 */
export function xaBeX64IpraInit(funcs: unknown, nhrCtx: unknown): unknown {
  const nhr = (pairp(nhrCtx) ? head(nhrCtx) : null);
  if ((!al_truthy(xaCmodMapP(nhr)))) {
    return null;
  } else {
    const leafM = xaBeX64IpraLeafSet(funcs, nhr, new Map());
    if ((al_len(leafM) === 0n)) {
      return null;
    } else {
      return [leafM, new Map(), new Map(), xaBeX64IpraCallees(funcs, leafM, new Map())];
    }
  }
}

/** Leaves in `leaf-m` that some function in `funcs` reaches through a raw leaf call (xa-be-x64-leaf-call-p). */
export function xaBeX64IpraCallees(funcs: unknown, leafM: unknown, m: unknown): unknown {
  if ((funcs === null)) {
    return m;
  } else {
    const blocks = xaAirFnBlocks(head(funcs));
    return xaBeX64IpraCallees(tail(funcs), leafM, xaBeX64IpraCalleesBlks(blocks, 0n, xaAirVNblks(blocks), leafM, m));
  }
}

/** Block walk of xa-be-x64-ipra-callees. */
export function xaBeX64IpraCalleesBlks(blocks: unknown, i: unknown, n: unknown, leafM: unknown, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    const insts = xaAirBlkInsts(xaAirVBlkAt(blocks, i));
    return xaBeX64IpraCalleesBlks(blocks, al_wrap((i + 1n)), n, leafM, xaBeX64IpraCalleesInsts(insts, 0n, xaAirVNinsts(insts), leafM, m));
  }
}

/** Instruction walk of xa-be-x64-ipra-callees. */
export function xaBeX64IpraCalleesInsts(insts: unknown, j: unknown, n: unknown, leafM: unknown, m: unknown): unknown {
  if ((j >= n)) {
    return m;
  } else {
    const ins = xaAirVInstAt(insts, j);
    const args = xaAirInstArgs(ins);
    const callee = (pairp(args) ? xaAirVCalleeName(args) : null);
    return xaBeX64IpraCalleesInsts(insts, al_wrap((j + 1n)), n, leafM, (
      (stringp(callee) &&
        al_truthy(xaBeX64LeafCallP(al_str(xaAirInstOp(ins)), callee, xaAirInstAttrs(ins), leafM)))
        ? mapPut(m, callee, true)
        : m
    ));
  }
}

/** True when `m` is a non-empty map (a module-wide fact set rather than a tag like 'local). */
export function xaCmodMapP(m: unknown): unknown {
  return (
    al_bool((!(m === null))) &&
    (al_bool((!symbolp(m))) && (al_bool((!pairp(m))) && al_bool((al_len(m) > 0n))))
  );
}

/**
 * Names of the `no-tc` functions in `funcs` that the no-heap-regs analysis proved (their r12/r13 are saved) and
 * whose parameters and results are all integers or raw pointers (an FP/SIMD value crosses the call in XMM registers,
 * which the narrowed clobbers never list).
 */
export function xaBeX64IpraLeafSet(funcs: unknown, nhr: unknown, m: unknown): unknown {
  if ((funcs === null)) {
    return m;
  } else if ((al_truthy(xaAirVHasAttrP(xaAirFnAttrs(head(funcs)), "no-tc")) &&
    nhr.has(xaAirFnName(head(funcs))) &&
    al_truthy(xaBeX64IpraIntParamsP(xaAirFnParams(head(funcs)))) &&
    al_truthy(xaBeX64IpraIntTysP(xaAirFnRets(head(funcs)))))) {
    return xaBeX64IpraLeafSet(tail(funcs), nhr, mapPut(m, xaAirFnName(head(funcs)), true));
  } else {
    return xaBeX64IpraLeafSet(tail(funcs), nhr, m);
  }
}

/** True for the integer and raw-pointer AIR types that travel in GPRs only. */
export function xaBeX64IpraIntTyP(ty: unknown): unknown {
  const t0 = (stringp(ty) ? ty : al_str(ty));
  return (
    al_equal(t0, "i64") ||
    (
      al_equal(t0, "i32") ||
      (al_equal(t0, "i16") || (al_equal(t0, "i8") || (al_equal(t0, "b1") || al_equal(t0, "ptr"))))
    )
  );
}

/** True when every type in the list is an integer or raw pointer type. */
export function xaBeX64IpraIntTysP(tys: unknown): unknown {
  if ((tys === null)) {
    return true;
  } else if (al_truthy(xaBeX64IpraIntTyP(head(tys)))) {
    return xaBeX64IpraIntTysP(tail(tys));
  } else {
    return null;
  }
}

/** True when every `(name type)` parameter has an integer or raw pointer type. */
export function xaBeX64IpraIntParamsP(ps: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else if ((pairp(head(ps)) && pairp(tail(head(ps))) && al_truthy(xaBeX64IpraIntTyP(nth(1n, head(ps)))))) {
    return xaBeX64IpraIntParamsP(tail(ps));
  } else {
    return null;
  }
}

/** True when every call argument is an integer literal or an integer/pointer variable. */
export function xaBeX64IpraIntArgsP(args: unknown, valtbl: unknown): unknown {
  if ((args === null)) {
    return true;
  } else if (al_eq(xaAirVOpTag(head(args)), sym("imm-i"))) {
    return xaBeX64IpraIntArgsP(tail(args), valtbl);
  } else if ((al_eq(xaAirVOpTag(head(args)), sym("var")) &&
    al_truthy(xaBeX64IpraIntTyP(xaAirVOpType(head(args), valtbl))))) {
    return xaBeX64IpraIntArgsP(tail(args), valtbl);
  } else {
    return null;
  }
}

/** True when every `(name type)` destination has an integer or raw pointer type. */
export function xaBeX64IpraIntDstsP(ds: unknown): unknown {
  if ((ds === null)) {
    return true;
  } else if (al_truthy(xaBeX64IpraIntTyP(xaAirVParamType(head(ds))))) {
    return xaBeX64IpraIntDstsP(tail(ds));
  } else {
    return null;
  }
}

/** Records the clobber mask of a just-compiled leaf under its name and every entry label of its IR. */
export function xaBeX64IpraRecord(ipra: unknown, fn: unknown, ir: unknown): unknown {
  if (((ipra === null) || (!((al_vec_ref(ipra, 0n)).has(xaAirFnName(fn)))))) {
    return ipra;
  } else {
    const mask = xaBeX64IpraIrMask(ir, xaBeX64IpraOwnLbls(ir, new Map()), al_vec_ref(ipra, 2n), 0n);
    if ((mask < 0n)) {
      return ipra;
    } else {
      return [
        al_vec_ref(ipra, 0n),
        mapPut(al_vec_ref(ipra, 1n), xaAirFnName(fn), mask),
        xaBeX64IpraPutLbls(ir, mask, al_vec_ref(ipra, 2n)),
        al_vec_ref(ipra, 3n)
      ];
    }
  }
}

/** String labels defined in a function's IR (its entry label and aliases). */
export function xaBeX64IpraOwnLbls(ir: unknown, m: unknown): unknown {
  if ((ir === null)) {
    return m;
  } else if (((head(head(ir)) === 0n) && stringp(nth(1n, head(ir))))) {
    return xaBeX64IpraOwnLbls(tail(ir), mapPut(m, nth(1n, head(ir)), true));
  } else {
    return xaBeX64IpraOwnLbls(tail(ir), m);
  }
}

/** Maps every string label defined in `ir` to `mask`. */
export function xaBeX64IpraPutLbls(ir: unknown, mask: unknown, m: unknown): unknown {
  if ((ir === null)) {
    return m;
  } else if (((head(head(ir)) === 0n) && stringp(nth(1n, head(ir))))) {
    return xaBeX64IpraPutLbls(tail(ir), mask, mapPut(m, nth(1n, head(ir)), mask));
  } else {
    return xaBeX64IpraPutLbls(tail(ir), mask, m);
  }
}

/**
 * Mask contribution of a call or jump target: local numeric labels and the function's own labels add nothing, a
 * no-return runtime error entry never comes back, a recorded leaf adds its mask, anything else is unknown (-1).
 */
export function xaBeX64IpraTgtMask(tgt: unknown, own: unknown, lblM: unknown): unknown {
  if (numberp(tgt)) {
    return 0n;
  } else if ((!stringp(tgt))) {
    return -1n;
  } else if (own.has(tgt)) {
    return 0n;
  } else if (al_truthy(xaBeX64NoreturnRtP(tgt))) {
    return 0n;
  } else if (lblM.has(tgt)) {
    return (lblM.get(tgt) ?? null);
  } else {
    return -1n;
  }
}

/**
 * GPRs (read or) written by one final IR instruction for IPRA, or -1 when it is outside the audited set or writes
 * an FP/SIMD register.
 */
export function xaBeX64IpraInsMask(ins: unknown, own: unknown, lblM: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case 9n:
    {
      return xaBeX64IpraTgtMask(nth(1n, ins), own, lblM);
    }
    case 5n:
    case 6n:
    {
      return xaBeX64IpraTgtMask(nth(2n, ins), own, lblM);
    }
    case 7n:
    case 8n:
    {
      return xaBeX64IpraTgtMask(nth(1n, ins), own, lblM);
    }
    case 20n:
    case 21n:
    case 75n:
    {
      return 0n;
    }
    case 18n:
    case 19n:
    case 57n:
    {
      return al_wrap((1n << (nth(1n, ins) & 63n)));
    }
    case 79n:
    case 92n:
    {
      return -1n;
    }
    default:
    {
      return xaBeX64CcwInsGprMask(ins);
    }
  }
}

/**
 * Union of the instruction masks of `ir` restricted to the caller-saved GPRs (callee-saved ones are restored by
 * every function's own frame), or -1 as soon as one instruction is unknown.
 */
export function xaBeX64IpraIrMask(ir: unknown, own: unknown, lblM: unknown, acc: unknown): unknown {
  if ((ir === null)) {
    return (acc & 4039n);
  } else {
    const m = xaBeX64IpraInsMask(head(ir), own, lblM);
    if ((m < 0n)) {
      return -1n;
    } else {
      return xaBeX64IpraIrMask(tail(ir), own, lblM, (acc | m));
    }
  }
}

/** Caller-saved allocatable GPR names by register number (r11 is the reserved scratch and never allocated). */
export function xaBeX64IpraGprName(r: unknown): unknown {
  switch (r) {
    case 0n:
    {
      return "rax";
    }
    case 1n:
    {
      return "rcx";
    }
    case 2n:
    {
      return "rdx";
    }
    case 6n:
    {
      return "rsi";
    }
    case 7n:
    {
      return "rdi";
    }
    case 8n:
    {
      return "r8";
    }
    case 9n:
    {
      return "r9";
    }
    case 10n:
    {
      return "r10";
    }
    default:
    {
      return null;
    }
  }
}

/** Register names for the bits of `mask` among `regs`. */
export function xaBeX64IpraMaskNames(regs: unknown, mask: unknown, acc: unknown): unknown {
  if ((regs === null)) {
    return reverse(acc);
  } else if (((mask & al_wrap((1n << (head(regs) & 63n)))) === 0n)) {
    return xaBeX64IpraMaskNames(tail(regs), mask, acc);
  } else {
    return xaBeX64IpraMaskNames(tail(regs), mask, cons(xaBeX64IpraGprName(head(regs)), acc));
  }
}

/**
 * Narrow the MIR clobbers of every eligible raw leaf call (see xa-be-x64-ipra-site-mask) in `mir` (the
 * xa-be-x64-build-mir-nogc result). MIR block i and instruction j mirror AIR block i, instruction j.
 */
export function xaBeX64IpraApply(mir: unknown, airFn: unknown, ipraM: unknown): unknown {
  const blocks = xaAirFnBlocks(airFn);
  if (((ipraM === null) ||
    (al_len(ipraM) === 0n) ||
    al_truthy(xaAirRaBlocksHaveHandlerP(blocks, 0n, xaAirVNblks(blocks))))) {
    return mir;
  } else {
    const mfn = nth(0n, mir);
    return cons(
      vecSet(
        mfn,
        3n,
        xaBeX64IpraApplyBlks(blocks, 0n, xaAirVNblks(blocks), xaAirRaMfnBlks(mfn), ipraM, xaAirFnValtbl(airFn))
      ),
      tail(mir)
    );
  }
}

/** Rewrites the MIR blocks for xa-be-x64-ipra-apply, returning the updated block vector. */
export function xaBeX64IpraApplyBlks(blocks: unknown, i: unknown, n: unknown, mblks: unknown, ipraM: unknown, valtbl: unknown): unknown {
  if ((i >= n)) {
    return mblks;
  } else {
    const insts = xaAirBlkInsts(xaAirVBlkAt(blocks, i));
    const mb = al_vec_ref(mblks, i);
    const ms = xaAirRaMblkMinsts(mb);
    const ms1 = xaBeX64IpraApplyInsts(insts, 0n, xaAirVNinsts(insts), ms, ipraM, valtbl);
    return xaBeX64IpraApplyBlks(blocks, al_wrap((i + 1n)), n, (al_eq(ms1, ms) ? mblks : vecSet(mblks, i, vecSet(mb, 4n, ms1))), ipraM, valtbl);
  }
}

/**
 * Replaces each eligible call minst by a plain (non-call) instruction with the narrowed explicit clobbers, returning
 * the updated instruction vector.
 */
export function xaBeX64IpraApplyInsts(insts: unknown, j: unknown, n: unknown, minsts: unknown, ipraM: unknown, valtbl: unknown): unknown {
  if ((j >= n)) {
    return minsts;
  } else {
    const mi = al_vec_ref(minsts, j);
    const mask = xaBeX64IpraSiteMask(xaAirVInstAt(insts, j), mi, ipraM, valtbl);
    return xaBeX64IpraApplyInsts(insts, al_wrap((j + 1n)), n, (
      (mask >= 0n)
        ? vecSet(
          minsts,
          j,
          xaAirRaMkMinst(
            al_vec_ref(mi, 0n),
            al_vec_ref(mi, 1n),
            al_vec_ref(mi, 2n),
            cons("flags", xaBeX64IpraMaskNames([0n, 1n, 2n, 6n, 7n, 8n, 9n, 10n], mask, null)),
            0n
          )
        )
        : minsts
    ), ipraM, valtbl);
  }
}

/**
 * Clobbered GPR mask of an eligible site, or -1: a `nogc` call.rt (no GC/alloc/io effects) with at most six
 * integer/pointer arguments and results to a recorded leaf, whose MIR is a plain call (flag 2 only: no safepoint,
 * cold-call or other bits). Clearing that flag only changes the allocator's crossing and clobber sets: frame layout,
 * stack alignment and frameless decisions come from the AIR scan (xa-be-x64-scan-fn-frame), which still sees the call.
 */
export function xaBeX64IpraSiteMask(ins: unknown, mi: unknown, ipraM: unknown, valtbl: unknown): unknown {
  const args = xaAirInstArgs(ins);
  const callee = (pairp(args) ? xaAirVCalleeName(args) : null);
  if ((stringp(callee) &&
    ipraM.has(callee) &&
    (al_vec_ref(mi, 4n) === 2n) &&
    (xaListLen(tail(args)) <= 6n) &&
    al_truthy(xaBeX64IpraIntArgsP(tail(args), valtbl)) &&
    al_truthy(xaBeX64IpraIntDstsP(xaAirInstDsts(ins))) &&
    al_truthy(xaBeX64LeafCallP(al_str(xaAirInstOp(ins)), callee, xaAirInstAttrs(ins), ipraM)))) {
    return ((ipraM.get(callee) ?? null) | (1n | xaBeX64CcwEntryMask(xaListLen(tail(args)))));
  } else {
    return -1n;
  }
}

/**
 * True when `insts[i..n)` uses ONLY strictly audited single-value ops, direct calls outside `mv-m`, and
 * positive-allowlisted runtime entries in `rt-m` (rejects all closure/HOF/JIT/try/parallel/unwind/MV entries).
 */
// local
function xaAirIpaSvnmLocalInstsOkP(insts: unknown, i: bigint, n: bigint, mvM: unknown, rtM: unknown): boolean {
  if ((i >= n)) {
    return true;
  } else {
    const ins = al_vec_ref(insts, i);
    const ds = xaAirInstDsts(ins);
    const op = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    if ((pairp(ds) && pairp(tail(ds)))) {
      return null;
    } else if ((al_equal(op, "call") || al_equal(op, "call.u"))) {
      const cnm = (
        (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-sym")))
          ? al_str(xaAirVOpArg1(head(args)))
          : ""
      );
      if ((al_equal(cnm, "") || mvM.has(cnm))) {
        return null;
      } else {
        return xaAirIpaSvnmLocalInstsOkP(insts, al_wrap((i + 1n)), n, mvM, rtM);
      }
    } else if (al_equal(op, "call.rt")) {
      const rtn = (
        (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-sym")))
          ? al_str(xaAirVOpArg1(head(args)))
          : ""
      );
      if (((!(al_equal(rtn, ""))) && (al_truthy(xaBeX64PeepRtSvP(rtn)) || rtM.has(rtn)))) {
        return xaAirIpaSvnmLocalInstsOkP(insts, al_wrap((i + 1n)), n, mvM, rtM);
      } else {
        return null;
      }
    } else if ((al_equal(op, "h.const") ||
      al_equal(op, "h.refine") ||
      al_truthy(stringEqAt(op, 0n, "v.")) ||
      al_truthy((() => {
        const info = xaAirOpInfo(op);
        return (
          al_bool((!(info === null))) &&
          (
            al_equal(nth(0n, info), "l") &&
            (
              al_bool((!(al_equal(op, "l.tc.store")))) &&
              (al_bool((!(al_equal(op, "l.sys")))) && al_bool((!(al_equal(op, "l.arena.exit")))))
            )
          )
        );
      })()))) {
      return xaAirIpaSvnmLocalInstsOkP(insts, al_wrap((i + 1n)), n, mvM, rtM);
    } else {
      return null;
    }
  }
}

/** True when every block in `blks[b..nb)` has only single-value returns/calls, no `mv-m` calls/tailcalls, and no `handler`. */
// local
function xaAirIpaSvnmLocalBlksOkP(blks: unknown, b: bigint, nb: bigint, mvM: unknown, rtM: unknown): boolean {
  if ((b >= nb)) {
    return true;
  } else {
    const blk = al_vec_ref(blks, b);
    const ins = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
    const targs = ((tm === null) ? null : xaAirTermArgs(tm));
    if (al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler"))) {
      return null;
    } else if ((al_equal(top, "tailcall") || al_equal(top, "tailcall.u"))) {
      if ((pairp(targs) &&
        al_eq(xaAirVOpTag(head(targs)), sym("imm-sym")) &&
        (!mvM.has(al_str(xaAirVOpArg1(head(targs))))) &&
        al_truthy(xaAirIpaSvnmLocalInstsOkP(ins, 0n, al_len(ins), mvM, rtM)))) {
        return xaAirIpaSvnmLocalBlksOkP(blks, al_wrap((b + 1n)), nb, mvM, rtM);
      } else {
        return null;
      }
    } else if (((al_equal(top, "ret") && (xaListLen(targs) <= 1n)) ||
      al_equal(top, "jump") ||
      al_equal(top, "br") ||
      al_equal(top, "switch") ||
      al_equal(top, "trap") ||
      al_equal(top, "unreachable"))) {
      if (al_truthy(xaAirIpaSvnmLocalInstsOkP(ins, 0n, al_len(ins), mvM, rtM))) {
        return xaAirIpaSvnmLocalBlksOkP(blks, al_wrap((b + 1n)), nb, mvM, rtM);
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** True when any `".lambda"` prefix of `nm` starting at `pos` appears in `mv-m`. */
// local
function xaAirM4bInMvmDot(nm: string, pos: bigint, mvM: unknown): boolean {
  const p = stringFind(nm, ".lambda", pos);
  if ((p < 0n)) {
    return null;
  } else if (((p > 0n) && mvM.has(al_sub(nm, 0n, p)))) {
    return true;
  } else {
    return xaAirM4bInMvmDot(nm, al_wrap((p + 1n)), mvM);
  }
}

/** True when any `"_"`-delimited owner prefix of `"__air_lam_<owner>_..."` starting at `pos` appears in `mv-m`. */
// local
function xaAirM4bInMvmAirlam(nm: string, pos: bigint, mvM: unknown): boolean {
  const p = stringFind(nm, "_", pos);
  if ((p < 0n)) {
    return null;
  } else if (((p > 10n) && mvM.has(al_sub(nm, 10n, p)))) {
    return true;
  } else {
    return xaAirM4bInMvmAirlam(nm, al_wrap((p + 1n)), mvM);
  }
}

/** True when `nm` or any lifted-lambda owner prefix (`<owner>.lambda*` or `__air_lam_<owner>_*`) appears in `mv-m`. */
// local
function xaAirM4bInMvmP(nm: string, mvM: unknown): boolean {
  return (
    mvM.has(nm)
      ? true
      : al_or(
        xaAirM4bInMvmDot(nm, 0n, mvM),
        () => (
          (al_len(nm) > 10n)
            ? (al_truthy(stringEqAt(nm, 0n, "__air_lam_")) ? xaAirM4bInMvmAirlam(nm, 10n, mvM) : null)
            : null
        )
      )
  );
}

/**
 * Tag one AIR-L function with `"sv-clean-x64"` inside a closed-world standalone ELF when outside `mv-m` (which holds
 * every MV producer, every MV caller, every transitive tail-callee of any MV caller, and every non-clean callee when
 * closures could be called by an MV caller) and locally proven single-value clean under positive allowlist `rt-m`.
 */
export function xaAirIpaSvnmTagOneX64(fn: unknown, mvCtx: unknown): unknown {
  const mvM = head(mvCtx);
  const rtM = tail(mvCtx);
  const nm = al_str(xaAirFnName(fn));
  const at = xaAirFnAttrs(fn);
  const blks = xaAirFnBlocks(fn);
  const nb = al_len(blks);
  if (((nb > 0n) &&
    (!(al_truthy(xaAirM4bInMvmP(nm, mvM)))) &&
    (xaListLen(xaAirFnRets(fn)) <= 1n) &&
    (!(al_truthy(xaAirVHasAttrP(at, "sv-nomv")))) &&
    (!(al_truthy(xaAirVHasAttrP(at, "sv-clean-x64")))) &&
    (!(al_truthy(xaAirVHasAttrP(at, "entry")))) &&
    (!(al_truthy(xaAirVHasAttrP(at, "ffi-export")))) &&
    (!(al_truthy(xaAirVHasAttrP(at, "no-tc")))) &&
    (!(al_truthy(xaAirVHasAttrP(at, "raw-mv")))) &&
    (!(al_truthy(xaAirVHasAttrP(at, "var-results")))) &&
    (!(al_truthy(xaAirVHasAttrP(at, "isr")))) &&
    (!(al_truthy(xaAirVHasAttrP(at, "noguard")))) &&
    al_truthy(xaAirIpaSvnmLocalBlksOkP(blks, 0n, nb, mvM, rtM)))) {
    return xaAirMkFn(
      xaAirFnName(fn),
      xaAirFnParams(fn),
      xaAirFnRets(fn),
      xaAirFnEffects(fn),
      xaAirFnCaps(fn),
      blks,
      xaAirFnValtbl(fn),
      xaAirFnValord(fn),
      xaAirFnBlkidx(fn),
      cons("sv-clean-x64", at)
    );
  } else {
    return fn;
  }
}

/** True when any instruction in `insts[i..n)` invokes `rt_ffi_f64_dot_norm_ptr` or has >1 destinations. */
// local
function xaAirIpaSvnmInstsMvP(insts: unknown, i: bigint, n: bigint): boolean {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_vec_ref(insts, i);
    const ds = xaAirInstDsts(ins);
    if ((pairp(ds) && pairp(tail(ds)))) {
      return true;
    } else {
      const op = al_str(xaAirInstOp(ins));
      const args = xaAirInstArgs(ins);
      if ((al_equal(op, "call.rt") &&
        pairp(args) &&
        al_eq(xaAirVOpTag(head(args)), sym("imm-sym")) &&
        al_equal(al_str(xaAirVOpArg1(head(args))), "rt_ffi_f64_dot_norm_ptr"))) {
        return true;
      } else {
        return xaAirIpaSvnmInstsMvP(insts, al_wrap((i + 1n)), n);
      }
    }
  }
}

/** True when any block of `blks[b..nb)` returns >1 values or executes a multi-value call. */
// local
function xaAirIpaSvnmBlksMvP(blks: unknown, b: bigint, nb: bigint): boolean {
  if ((b >= nb)) {
    return null;
  } else {
    const blk = al_vec_ref(blks, b);
    const tm = xaAirBlkTerm(blk);
    const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
    if ((al_equal(top, "ret") && (xaListLen(xaAirTermArgs(tm)) > 1n))) {
      return true;
    } else {
      const ins = xaAirBlkInsts(blk);
      if (al_truthy(xaAirIpaSvnmInstsMvP(ins, 0n, al_len(ins)))) {
        return true;
      } else {
        return xaAirIpaSvnmBlksMvP(blks, al_wrap((b + 1n)), nb);
      }
    }
  }
}

/** True when any function in `fns` declares or emits multi-value returns or multi-result calls. */
// local
function xaAirIpaSvnmAnyMvP(fns: unknown): boolean {
  if ((fns === null)) {
    return null;
  } else {
    const fn = head(fns);
    const at = xaAirFnAttrs(fn);
    const blks = xaAirFnBlocks(fn);
    if (((xaListLen(xaAirFnRets(fn)) > 1n) ||
      al_truthy(xaAirVHasAttrP(at, "raw-mv")) ||
      al_truthy(xaAirVHasAttrP(at, "var-results")) ||
      al_truthy(xaAirIpaSvnmBlksMvP(blks, 0n, al_len(blks))))) {
      return true;
    } else {
      return xaAirIpaSvnmAnyMvP(tail(fns));
    }
  }
}

/** Record direct tailcall targets of one non-clean function's blocks into `bad-tc`. */
// local
function xaAirIpaSvnmDirtyTcBlks(blks: unknown, b: bigint, nb: bigint, badTc: unknown): unknown {
  if ((b >= nb)) {
    return badTc;
  } else {
    const tm = xaAirBlkTerm(al_vec_ref(blks, b));
    const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
    const targs = ((tm === null) ? null : xaAirTermArgs(tm));
    const m1 = (
      ((al_equal(top, "tailcall") || al_equal(top, "tailcall.u")) &&
        pairp(targs) &&
        al_eq(xaAirVOpTag(head(targs)), sym("imm-sym")))
        ? mapPut(badTc, al_str(xaAirVOpArg1(head(targs))), true)
        : badTc
    );
    return xaAirIpaSvnmDirtyTcBlks(blks, al_wrap((b + 1n)), nb, m1);
  }
}

/** Collect direct tailcall targets of every function in `fns` outside `clean-m`. */
// local
function xaAirIpaSvnmDirtyTc(fns: unknown, cleanM: unknown, badTc: unknown): unknown {
  if ((fns === null)) {
    return badTc;
  } else {
    const fn = head(fns);
    const nm = al_str(xaAirFnName(fn));
    return xaAirIpaSvnmDirtyTc(tail(fns), cleanM, (
      cleanM.has(nm)
        ? badTc
        : (() => {
          const blks = xaAirFnBlocks(fn);
          return xaAirIpaSvnmDirtyTcBlks(blks, 0n, al_len(blks), badTc);
        })()
    ));
  }
}

/** Attach `"sv-clean-x64"` to eligible callee-clean functions not tailcalled from non-clean callers. */
// local
function xaAirIpaSvnmTagCleanLoop(fns: unknown, cleanM: unknown, badTc: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    const fn = head(fns);
    const nm = al_str(xaAirFnName(fn));
    const at = xaAirFnAttrs(fn);
    const ok = (
      al_bool(cleanM.has(nm)) &&
      (
        al_bool((!badTc.has(nm))) &&
        (
          al_bool((!(al_truthy(xaAirVHasAttrP(at, "sv-nomv"))))) &&
          (
            al_bool((!(al_truthy(xaAirVHasAttrP(at, "sv-clean-x64"))))) &&
            (
              al_bool((!(al_truthy(xaAirVHasAttrP(at, "entry"))))) &&
              (
                al_bool((!(al_truthy(xaAirVHasAttrP(at, "ffi-export"))))) &&
                (
                  al_bool((!(al_truthy(xaAirVHasAttrP(at, "no-tc"))))) &&
                  (
                    al_bool((!(al_truthy(xaAirVHasAttrP(at, "raw-mv"))))) &&
                    (
                      al_bool((!(al_truthy(xaAirVHasAttrP(at, "var-results"))))) &&
                      (
                        al_bool((!(al_truthy(xaAirVHasAttrP(at, "isr"))))) &&
                        al_bool((!(al_truthy(xaAirVHasAttrP(at, "noguard")))))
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
    return xaAirIpaSvnmTagCleanLoop(tail(fns), cleanM, badTc, cons(
      (
        al_truthy(ok)
          ? xaAirMkFn(
            xaAirFnName(fn),
            xaAirFnParams(fn),
            xaAirFnRets(fn),
            xaAirFnEffects(fn),
            xaAirFnCaps(fn),
            xaAirFnBlocks(fn),
            xaAirFnValtbl(fn),
            xaAirFnValord(fn),
            xaAirFnBlkidx(fn),
            cons("sv-clean-x64", at)
          )
          : fn
      ),
      acc
    ));
  }
}

/**
 * Whole-module `-O1`/`-O2` x86-64 `"sv-clean-x64"` tagger: in single-value modules with zero multi-value returns or
 * multi-result calls, tags every callee-clean function (not tailcalled from a non-clean caller) so `xa-be-x64` elides
 * dead 13-byte `mov qword gs:[224], 0` epilogue clears without changing optimizer attributes.
 */
export function xaAirIpaSvnmTagCleanX64(fns: unknown): unknown {
  if (((fns === null) || al_truthy(xaAirIpaSvnmAnyMvP(fns)))) {
    return fns;
  } else {
    const cleanM = xaAirIpaSvnmX64CleanMap(fns);
    if ((al_len(cleanM) === 0n)) {
      return fns;
    } else {
      return xaAirIpaSvnmTagCleanLoop(fns, cleanM, xaAirIpaSvnmDirtyTc(fns, cleanM, new Map()), null);
    }
  }
}

/** Compile one AIR-L function with optional module-wide single-value, GC, and no-heap-regs facts. */
export function xaBeX64CompileFnWithFactsNhr(airLFn: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, fastRaP: unknown, checkP: unknown, target: unknown, svM: unknown, nogcFns: unknown, nhrCtx: unknown): unknown {
  return xaBeX64CompileFnWithFactsIpra(airLFn, fnLblMap, dataMap, cmod, fastRaP, checkP, target, svM, nogcFns, nhrCtx, null);
}

/** As xa-be-x64-compile-fn-with-facts-nhr, also narrowing the clobbers of raw leaf calls to the callee masks in `ipra-m`. */
export function xaBeX64CompileFnWithFactsIpra(airLFn0: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, fastRaP: unknown, checkP: unknown, target: unknown, svM: unknown, nogcFns: unknown, nhrCtx: unknown, ipraM: unknown): unknown {
  const mvM = (
    ((!(fnLblMap === null)) && fnLblMap.has(sym("xa-mv-excl-map")))
      ? (fnLblMap.get(sym("xa-mv-excl-map")) ?? null)
      : null
  );
  const airLFn = ((!(mvM === null)) ? xaAirIpaSvnmTagOneX64(airLFn0, mvM) : airLFn0);
  const wideSite = xaBeX64WideAbiSite(airLFn);
  if ((wideSite === null)) {
    return xaBeX64CompileFnRaSvTdIpra(airLFn, fnLblMap, dataMap, cmod, fastRaP, checkP, target, svM, null, nogcFns, nhrCtx, ipraM);
  } else {
    return xaAirErr(("x64 SIMD: 256-bit vector crosses a function boundary as " + (wideSite + (" in " + al_str(xaAirFnName(airLFn))))));
  }
}

/** Compile one AIR-L function with optional module-wide single-value and GC facts (using local no-heap-regs check). */
// local
function xaBeX64CompileFnWithFacts(airLFn: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, fastRaP: unknown, checkP: unknown, target: unknown, svM: unknown, nogcFns: unknown): unknown {
  return xaBeX64CompileFnWithFactsNhr(airLFn, fnLblMap, dataMap, cmod, fastRaP, checkP, target, svM, nogcFns, sym("local"));
}

/**
 * Compile one AIR-L function to x86-64 IR, returning an error value (fail closed) when a 256-bit vector would cross
 * a function boundary, which the SysV lowering cannot carry; otherwise `xa-be-x64-compile-fn-ra` does the work.
 */
export function xaBeX64CompileFnWithTgt(airLFn: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, fastRaP: unknown, checkP: unknown, target: unknown): unknown {
  return xaBeX64CompileFnWithFacts(airLFn, fnLblMap, dataMap, cmod, fastRaP, checkP, target, null, null);
}

/** An empty map as nil, so the boolean-join consumers (all nil-guarded) skip their per-branch lookups. */
export function xaBeX64MapOrNil(m: unknown): unknown {
  if ((al_len(m) === 0n)) {
    return null;
  } else {
    return m;
  }
}

/**
 * xa-be-x64-ra-remat with the raw leaf call clobbers narrowed by `ipra-m` (callee name -> clobbered GPR mask) and
 * optional `fn-lbl-map` for exact self-tailcall label resolution. A function holding a dual-width AVX2 select
 * (xa-air-opt-lv-avx2-p) whose allocation leaves a 256-bit instruction without a register-resident lowering (the fast
 * allocator, or xa-be-x64-wide-unlowered-p: a spilled vector, or a load / store whose base and offset both spilled) is
 * allocated again with every select sent to its 128-bit arm (xa-air-opt-lv-avx2-strip-fn), so it never fails to
 * compile.
 */
export function xaBeX64RaRematIpra(airFn00: unknown, fastRaP: unknown, checkP: unknown, target: unknown, nogcFns: unknown, ipraM: unknown, fnLblMap: unknown): unknown {
  const dual = xaAirOptLvAvx2P(airFn00);
  const r = (
    (al_truthy(dual) && al_truthy(fastRaP))
      ? null
      : xaBeX64RaRematCore(airFn00, fastRaP, checkP, target, nogcFns, ipraM, fnLblMap)
  );
  if ((al_truthy(dual) &&
    ((r === null) ||
      al_truthy(xaBeX64WideUnloweredP(nth(0n, r), nth(1n, nth(1n, r)), xaAirRaResLocMap(nth(2n, r))))))) {
    return xaBeX64RaRematCore(xaAirOptLvAvx2StripFn(airFn00), fastRaP, checkP, target, nogcFns, ipraM, fnLblMap);
  } else {
    return r;
  }
}

/** Collect all `val` function parameter names of `params` (candidates whose tag witness may be elided or split). */
export function xaBeX64R1wFixParams(params: unknown, acc: unknown): unknown {
  if ((params === null)) {
    return acc;
  } else {
    const p = head(params);
    const nm = xaAirVParamName(p);
    const ty = al_str(xaAirVParamType(p));
    return xaBeX64R1wFixParams(tail(params), (al_equal(ty, "val") ? mapPut(acc, nm, true) : acc));
  }
}

/** Scan `blocks[b..nb)` for bit 1 = any call/alloc/wb (`xa-air-l-r1w-calls-p`), bit 2 = any `tag0` `l.fix.word`. */
export function xaBeX64R1wPneedInsts(insts: unknown, i: unknown, n: unknown, mask: unknown): unknown {
  if (((i >= n) || (mask === 3n))) {
    return mask;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const m1 = (al_truthy(xaAirLR1wCallInsP(ins)) ? (mask | 1n) : mask);
    const m2 = (
      (al_equal(op, "l.fix.word") && al_truthy(xaAirVHasAttrP(xaAirInstAttrs(ins), "tag0")))
        ? (m1 | 2n)
        : m1
    );
    return xaBeX64R1wPneedInsts(insts, al_wrap((i + 1n)), n, m2);
  }
}

/** True when `blocks[b..nb)` contains both a call/alloc safepoint and a `tag0` `l.fix.word`. */
export function xaBeX64R1wPneedP(blocks: unknown, b: unknown, nb: unknown, mask: unknown): unknown {
  if ((mask === 3n)) {
    return true;
  } else if ((b >= nb)) {
    return null;
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
    return xaBeX64R1wPneedP(blocks, al_wrap((b + 1n)), nb, xaBeX64R1wPneedInsts(insts, 0n, al_len(insts), mask));
  }
}

/** True when `op` is a pure non-branching op that cannot split a MIR basic block between `l.val.bits` and `l.and`. */
// local
function xaBeX64R1wGuardSafeOpP(op: unknown): unknown {
  return (
    al_equal(op, "l.val.bits") ||
    (
      al_equal(op, "l.or") ||
      (
        al_equal(op, "l.and") ||
        (
          al_equal(op, "l.xor") ||
          (
            al_equal(op, "l.add") ||
            (
              al_equal(op, "l.sub") ||
              (
                al_equal(op, "l.shl") ||
                (
                  al_equal(op, "l.sar") ||
                  (
                    al_equal(op, "l.shr") ||
                    (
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
                                  (
                                    al_equal(op, "l.ule") ||
                                    (
                                      al_equal(op, "l.ugt") ||
                                      (
                                        al_equal(op, "l.uge") ||
                                        (
                                          al_equal(op, "l.load") ||
                                          (
                                            al_equal(op, "l.loadx") ||
                                            (al_equal(op, "l.store") || (al_equal(op, "l.storex") || al_equal(op, "h.const")))
                                          )
                                        )
                                      )
                                    )
                                  )
                                )
                              )
                            )
                          )
                        )
                      )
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

/** Extract variable name `v` from 2-arg commutative `(op (var v) (imm-i k))` or `(op (imm-i k) (var v))`, else nil. */
// local
function xaBeX64R1wVarImmEq(as: unknown, k: unknown): unknown {
  if ((!(pairp(as) && pairp(tail(as)) && (tail(tail(as)) === null)))) {
    return null;
  } else {
    const a0 = nth(0n, as);
    const a1 = nth(1n, as);
    if ((al_eq(xaAirVOpTag(a0), sym("var")) &&
      al_eq(xaAirVOpTag(a1), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(a1), k))) {
      return xaAirVOpArg1(a0);
    } else if ((al_eq(xaAirVOpTag(a1), sym("var")) &&
      al_eq(xaAirVOpTag(a0), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(a0), k))) {
      return xaAirVOpArg1(a1);
    } else {
      return null;
    }
  }
}

/**
 * Scan `insts[i..end)` collecting in-block `(l.val.bits v)` definitions for any `val` variable `v`,
 * resetting whenever a MIR-block-splitting or unsafe op intervenes.
 */
// local
function xaBeX64R1wBlkBits(insts: unknown, i: unknown, end: unknown, bitsM: unknown): unknown {
  if ((i >= end)) {
    return bitsM;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const ds = xaAirInstDsts(ins);
    const as = xaAirInstArgs(ins);
    if ((!al_truthy(xaBeX64R1wGuardSafeOpP(op)))) {
      return xaBeX64R1wBlkBits(insts, al_wrap((i + 1n)), end, new Map());
    } else if ((al_equal(op, "l.val.bits") &&
      pairp(ds) &&
      (tail(ds) === null) &&
      pairp(as) &&
      (tail(as) === null) &&
      al_eq(xaAirVOpTag(head(as)), sym("var")))) {
      return xaBeX64R1wBlkBits(insts, al_wrap((i + 1n)), end, mapPut(bitsM, xaAirVDstName(head(ds)), xaAirVOpArg1(head(as))));
    } else {
      return xaBeX64R1wBlkBits(insts, al_wrap((i + 1n)), end, bitsM);
    }
  }
}

/** Record `pos` under every GPR register saved to a non-GC raw slot in one CSP save pair list. */
// local
function xaBeX64R1wCspRawPairs(pos: unknown, pairs: unknown, m: unknown): unknown {
  if ((pairs === null)) {
    return m;
  } else {
    const sv = head(pairs);
    const rl = nth(0n, sv);
    const sl = nth(1n, sv);
    return xaBeX64R1wCspRawPairs(pos, tail(pairs), (
      (al_truthy(xaAirRaRawSlotP(sl)) && stringp(rl))
        ? mapPut(m, rl, cons(pos, (m.get(rl) ?? null)))
        : m
    ));
  }
}

/** Build `reg -> descending raw-CSP pos list` across RA `save-plan` (which is in ascending pos order). */
// local
function xaBeX64R1wCspRawPos(plan: unknown, m: unknown): unknown {
  if ((plan === null)) {
    return m;
  } else {
    const ent = head(plan);
    return xaBeX64R1wCspRawPos(tail(plan), xaBeX64R1wCspRawPairs(head(ent), tail(ent), m));
  }
}

/** Reverse every position list in `reg -> pos-list` map `m` so each list is ascending for `xa-air-ra-ranges-keep-across`. */
// local
function xaBeX64R1wRevPosM(ks: unknown, m: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    return xaBeX64R1wRevPosM(tail(ks), m, mapPut(acc, head(ks), reverse((m.get(head(ks)) ?? null))));
  }
}

/** Collect exact vreg IDs whose live ranges actually cross a CSP position where their assigned GPR is raw-saved. */
// local
function xaBeX64R1wCspRawVidsLoop(ivs: unknown, locMap: unknown, rposM: unknown, acc: unknown): unknown {
  if ((ivs === null)) {
    return acc;
  } else {
    const iv = head(ivs);
    const vid = al_vec_ref(iv, 0n);
    const loc = (locMap.get(vid) ?? null);
    const ps = (stringp(loc) ? (rposM.get(loc) ?? null) : null);
    const hit = (pairp(ps) && pairp(xaAirRaRangesKeepAcross(ps, xaAirRaIvRanges(iv), null)));
    return xaBeX64R1wCspRawVidsLoop(tail(ivs), locMap, rposM, (al_truthy(hit) ? mapPut(acc, vid, true) : acc));
  }
}

/** Compute the set of vreg IDs live across at least one CSP raw-slot save of their assigned GPR. */
// local
function xaBeX64R1wCspRawVids(ra: unknown, locMap: unknown): unknown {
  const plan = xaAirRaResSavePlan(ra);
  if ((plan === null)) {
    return new Map();
  } else {
    const rpm0 = xaBeX64R1wCspRawPos(plan, new Map());
    if ((al_len(rpm0) === 0n)) {
      return new Map();
    } else {
      const rpm = xaBeX64R1wRevPosM(mapKeys(rpm0), rpm0, new Map());
      const ivi = xaAirRaResIvinfo(ra);
      if ((ivi === null)) {
        return new Map();
      } else {
        return xaBeX64R1wCspRawVidsLoop(xaAirRaIvinfoIvs(ivi), locMap, rpm, new Map());
      }
    }
  }
}

/**
 * True when SSA name `vn` is spilled to a non-GC raw stack slot (which can become raw `vkind = 2` via slot sharing/merges).
 * Note: paired straight-line CSP raw save/restore of a non-raw `vkind in {1, 3}, nfx = 0` GPR clears `rslots[off]` before
 * the cold call and reloads `vkind = 3, nfx = 0` (still R1-safe), losing only `aux.dec` (blocked via `raw-vids` below).
 */
// local
function xaBeX64R1wRawSpilledP(vn: unknown, vmap: unknown, locMap: unknown): unknown {
  const vid = xaAirRaVmapGet(vmap, vn);
  const loc = ((vid === null) ? null : (locMap.get(vid) ?? null));
  return ((!(loc === null)) ? xaAirRaRawSlotP(loc) : null);
}

/** True when SSA name `vn` is assigned a GPR (not a stack slot). */
// local
function xaBeX64R1wGprCleanP(vn: unknown, vmap: unknown, locMap: unknown): unknown {
  const vid = xaAirRaVmapGet(vmap, vn);
  const loc = ((vid === null) ? null : (locMap.get(vid) ?? null));
  return stringp(loc);
}

/**
 * True when SSA name `vn` is assigned a GPR in `rax..r11` (tracked by MIR `aux.dec`, bits 48..59) and not live across
 * any CSP raw-slot save (which clobbers `aux.dec` across the cold call).
 */
// local
function xaBeX64R1wDecRegP(vn: unknown, vmap: unknown, locMap: unknown, rawVids: unknown): unknown {
  const vid = xaAirRaVmapGet(vmap, vn);
  const loc = ((vid === null) ? null : (locMap.get(vid) ?? null));
  return (
    stringp(loc) &&
    (
      al_bool((!rawVids.has(vid))) &&
      (
        al_bool((!(al_equal(loc, "r12")))) &&
        (
          al_bool((!(al_equal(loc, "r13")))) &&
          (
            al_bool((!(al_equal(loc, "r14")))) &&
            (
              al_bool((!(al_equal(loc, "r15")))) &&
              (al_bool((!(al_equal(loc, "rsp")))) && al_bool((!(al_equal(loc, "rbp")))))
            )
          )
        )
      )
    )
  );
}

/**
 * Match a block's fused MIR fixnum tag-guard exit (`[(l.or b0 b1)] (l.and x 7) (l.eq/l.ne m 0) (br c T F)`),
 * returning `(cons checked-succ-bid guarded-ssa-names)` bound strictly to the checked branch polarity, else nil.
 * Credits `xname` (in GPR, always refined to `vkind=1, aux.fx=1, nfx=0` by `xav-fx-guard-mask`), and credits its
 * `val` source `p` only when `p` is an immutable entry param (block 0 has no back-edge, so `nfx=0` even in a
 * `gc-slot`) or GPR-resident (`vid(r_x)==vid(r_p)`).
 */
// local
function xaBeX64R1wBlkGuard(blk: unknown, blocks: unknown, blkidx: unknown, pm0: unknown, ucm: unknown, vmap: unknown, locMap: unknown): unknown {
  const tm = xaAirBlkTerm(blk);
  const ta = ((tm === null) ? null : xaAirTermArgs(tm));
  const insts = xaAirBlkInsts(blk);
  const ni = al_len(insts);
  if ((!((ni >= 2n) &&
    (!(tm === null)) &&
    al_equal(al_str(xaAirTermOp(tm)), "br") &&
    (xaAirTermAttrs(tm) === null) &&
    (xaListLen(ta) === 3n) &&
    al_eq(xaAirVOpTag(nth(0n, ta)), sym("var")) &&
    al_eq(xaAirVOpTag(nth(1n, ta)), sym("blk-ref")) &&
    al_eq(xaAirVOpTag(nth(2n, ta)), sym("blk-ref"))))) {
    return null;
  } else {
    const cname = xaAirVOpArg1(nth(0n, ta));
    const tref = nth(1n, ta);
    const fref = nth(2n, ta);
    const tnm = xaAirVOpArg1(tref);
    const fnm = xaAirVOpArg1(fref);
    const tid = (blkidx.get(tnm) ?? null);
    const fid = (blkidx.get(fnm) ?? null);
    const lastIns = al_vec_ref(insts, al_wrap((ni - 1n)));
    const lop = al_str(xaAirInstOp(lastIns));
    const lds = xaAirInstDsts(lastIns);
    const mname = (
      ((al_equal(lop, "l.eq") || al_equal(lop, "l.ne")) &&
        pairp(lds) &&
        (tail(lds) === null) &&
        al_equal(xaAirVDstName(head(lds)), cname) &&
        al_equal(xaBeX64UseCnt(ucm, cname), 1n))
        ? xaBeX64R1wVarImmEq(xaAirInstArgs(lastIns), 0n)
        : null
    );
    const succId = ((mname === null) ? -1n : (al_equal(lop, "l.eq") ? tid : fid));
    const succRef = (al_equal(lop, "l.eq") ? tref : fref);
    if (((mname === null) ||
      (!numberp(tid)) ||
      (!numberp(fid)) ||
      (tid === fid) ||
      (!numberp(succId)) ||
      (succId <= 0n) ||
      (!(nth(2n, succRef) === null)) ||
      al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(al_vec_ref(blocks, succId)), "handler")) ||
      (!(al_equal(xaBeX64UseCnt(ucm, mname), 1n))))) {
      return null;
    } else {
      const prevIns = al_vec_ref(insts, al_wrap((ni - 2n)));
      const pop = al_str(xaAirInstOp(prevIns));
      const pds = xaAirInstDsts(prevIns);
      const xname = (
        (al_equal(pop, "l.and") &&
          pairp(pds) &&
          (tail(pds) === null) &&
          al_equal(xaAirVDstName(head(pds)), mname) &&
          al_equal(al_str(xaAirVParamType(head(pds))), "i64"))
          ? xaBeX64R1wVarImmEq(xaAirInstArgs(prevIns), 7n)
          : null
      );
      if ((xname === null)) {
        return null;
      } else {
        const bm2 = xaBeX64R1wBlkBits(insts, 0n, al_wrap((ni - 2n)), new Map());
        if (bm2.has(xname)) {
          const p = (bm2.get(xname) ?? null);
          if (al_truthy(xaBeX64R1wGprCleanP(xname, vmap, locMap))) {
            const pOk = (
              (!(al_truthy(xaBeX64R1wRawSpilledP(p, vmap, locMap))))
                ? (pm0.has(p) ? true : xaBeX64R1wGprCleanP(p, vmap, locMap))
                : null
            );
            return cons(succId, (al_truthy(pOk) ? [p, xname] : [xname]));
          } else {
            return null;
          }
        } else if ((ni < 3n)) {
          return null;
        } else {
          const ins3 = al_vec_ref(insts, al_wrap((ni - 3n)));
          const op3 = al_str(xaAirInstOp(ins3));
          const ds3 = xaAirInstDsts(ins3);
          const as3 = xaAirInstArgs(ins3);
          if ((!(al_equal(op3, "l.or") &&
            pairp(ds3) &&
            (tail(ds3) === null) &&
            al_equal(xaAirVDstName(head(ds3)), xname) &&
            al_equal(xaBeX64UseCnt(ucm, xname), 1n) &&
            pairp(as3) &&
            pairp(tail(as3)) &&
            (tail(tail(as3)) === null) &&
            al_eq(xaAirVOpTag(nth(0n, as3)), sym("var")) &&
            al_eq(xaAirVOpTag(nth(1n, as3)), sym("var"))))) {
            return null;
          } else {
            const b0 = xaAirVOpArg1(nth(0n, as3));
            const b1 = xaAirVOpArg1(nth(1n, as3));
            const bm3 = xaBeX64R1wBlkBits(insts, 0n, al_wrap((ni - 3n)), new Map());
            if ((bm3.has(b0) &&
              bm3.has(b1) &&
              al_truthy(xaBeX64R1wGprCleanP(xname, vmap, locMap)) &&
              al_truthy(xaBeX64R1wGprCleanP(b0, vmap, locMap)) &&
              al_truthy(xaBeX64R1wGprCleanP(b1, vmap, locMap)))) {
              const p0 = (bm3.get(b0) ?? null);
              const p1 = (bm3.get(b1) ?? null);
              const g0 = [b0, b1];
              const g1 = (
                ((!(al_truthy(xaBeX64R1wRawSpilledP(p0, vmap, locMap)))) &&
                  (pm0.has(p0) || al_truthy(xaBeX64R1wGprCleanP(p0, vmap, locMap))))
                  ? cons(p0, g0)
                  : g0
              );
              const g2 = (
                ((!(al_truthy(xaBeX64R1wRawSpilledP(p1, vmap, locMap)))) &&
                  (pm0.has(p1) || al_truthy(xaBeX64R1wGprCleanP(p1, vmap, locMap))))
                  ? cons(p1, g1)
                  : g1
              );
              return cons(succId, g2);
            } else {
              return null;
            }
          }
        }
      }
    }
  }
}

/** Precompute `xa-be-x64-r1w-blk-guard` for every block `0..nb-1` into a vector. */
// local
function xaBeX64R1wAllGuards(blocks: unknown, b: unknown, nb: unknown, blkidx: unknown, pm0: unknown, ucm: unknown, vmap: unknown, locMap: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    return xaBeX64R1wAllGuards(blocks, al_wrap((b + 1n)), nb, blkidx, pm0, ucm, vmap, locMap, cons(xaBeX64R1wBlkGuard(al_vec_ref(blocks, b), blocks, blkidx, pm0, ucm, vmap, locMap), acc));
  }
}

/** Intersect map `m1` (whose keys are `ks`) with map `m2`. */
// local
function xaBeX64R1wMapInter(ks: unknown, m1: unknown, m2: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else if (m2.has(head(ks))) {
    return xaBeX64R1wMapInter(tail(ks), m1, m2, mapPut(acc, head(ks), true));
  } else {
    return xaBeX64R1wMapInter(tail(ks), m1, m2, acc);
  }
}

/** Guard fact map holding along edge `src -> dst` given `g-in` (`bid -> guard-map`) and `guards`. */
// local
function xaBeX64R1wEdgeGuards(src: unknown, dst: unknown, gIn: unknown, guards: unknown): unknown {
  const gb0 = (gIn.get(src) ?? null);
  const gb = ((gb0 === null) ? new Map() : gb0);
  const gd = al_vec_ref(guards, src);
  if (((!(gd === null)) && (dst === head(gd)))) {
    return xaObjX64StrSet(tail(gd), gb);
  } else {
    return gb;
  }
}

/** Propagate guard facts from block `b` across its terminator target operands `ops` into `g-in`, returning `(g-in . chg)`. */
// local
function xaBeX64R1wGfEdges(b: unknown, ops: unknown, blocks: unknown, blkidx: unknown, guards: unknown, gIn: unknown, chg: unknown): unknown {
  if ((ops === null)) {
    return cons(gIn, chg);
  } else {
    const a = head(ops);
    const br = (al_eq(xaAirVOpTag(a), sym("blk-ref")) ? a : (al_eq(xaAirVOpTag(a), sym("sw-arm")) ? nth(2n, a) : null));
    const sid = ((br === null) ? null : (blkidx.get(xaAirVOpArg1(br)) ?? null));
    if (((!numberp(sid)) ||
      (sid <= 0n) ||
      al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(al_vec_ref(blocks, sid)), "handler")))) {
      return xaBeX64R1wGfEdges(b, tail(ops), blocks, blkidx, guards, gIn, chg);
    } else {
      const eg = xaBeX64R1wEdgeGuards(b, sid, gIn, guards);
      const cur = (gIn.get(sid) ?? null);
      if ((cur === null)) {
        return xaBeX64R1wGfEdges(b, tail(ops), blocks, blkidx, guards, mapPut(gIn, sid, eg), true);
      } else {
        const inter = xaBeX64R1wMapInter(mapKeys(cur), cur, eg, new Map());
        if ((al_len(inter) < al_len(cur))) {
          return xaBeX64R1wGfEdges(b, tail(ops), blocks, blkidx, guards, mapPut(gIn, sid, inter), true);
        } else {
          return xaBeX64R1wGfEdges(b, tail(ops), blocks, blkidx, guards, gIn, chg);
        }
      }
    }
  }
}

/** One forward intersection sweep of guard facts across `blocks[b..nb)`. */
// local
function xaBeX64R1wGfSweep(blocks: unknown, b: unknown, nb: unknown, blkidx: unknown, guards: unknown, gIn: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    return cons(gIn, chg);
  } else if ((!gIn.has(b))) {
    return xaBeX64R1wGfSweep(blocks, al_wrap((b + 1n)), nb, blkidx, guards, gIn, chg);
  } else {
    const tm = xaAirBlkTerm(al_vec_ref(blocks, b));
    if ((tm === null)) {
      return xaBeX64R1wGfSweep(blocks, al_wrap((b + 1n)), nb, blkidx, guards, gIn, chg);
    } else {
      const r = xaBeX64R1wGfEdges(b, xaAirTermArgs(tm), blocks, blkidx, guards, gIn, chg);
      return xaBeX64R1wGfSweep(blocks, al_wrap((b + 1n)), nb, blkidx, guards, head(r), tail(r));
    }
  }
}

/**
 * Compute greatest-fixpoint forward intersection guard facts `g-in` (`bid -> guard-map`; empty on block 0, handlers,
 * and unreachable/unguarded paths).
 */
// local
function xaBeX64R1wGuardFlowLoop(blocks: unknown, nb: unknown, blkidx: unknown, guards: unknown, gIn: unknown): unknown {
  const r = xaBeX64R1wGfSweep(blocks, 0n, nb, blkidx, guards, gIn, null);
  if (al_truthy(tail(r))) {
    return xaBeX64R1wGuardFlowLoop(blocks, nb, blkidx, guards, head(r));
  } else {
    return head(r);
  }
}

/** Seed empty guard facts for every `handler` block in `blocks[b..nb)` (entered by implicit `h.catch.enter` edges). */
// local
function xaBeX64R1wGfSeedHandlers(blocks: unknown, b: unknown, nb: unknown, m: unknown): unknown {
  if ((b >= nb)) {
    return m;
  } else if (al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(al_vec_ref(blocks, b)), "handler"))) {
    return xaBeX64R1wGfSeedHandlers(blocks, al_wrap((b + 1n)), nb, mapPut(m, b, new Map()));
  } else {
    return xaBeX64R1wGfSeedHandlers(blocks, al_wrap((b + 1n)), nb, m);
  }
}

/** Initialize `g-in` (block 0 and every handler -> `(map)`) and solve forward intersection guard flow. */
// local
function xaBeX64R1wGuardFlow(blocks: unknown, nb: unknown, blkidx: unknown, guards: unknown): unknown {
  return xaBeX64R1wGuardFlowLoop(blocks, nb, blkidx, guards, xaBeX64R1wGfSeedHandlers(blocks, 0n, nb, mapPut(new Map(), 0n, new Map())));
}

/** True when `op` is `l.mul`/`l.mul.ovf` with an immediate multiple of 8 (proves `aux.fx = 1` in MIR `imul-rri`/`imul-rr`). */
// local
function xaBeX64R1wMul8P(op: unknown, args: unknown): unknown {
  return (
    (al_equal(op, "l.mul") || al_equal(op, "l.mul.ovf")) &&
    (
      pairp(args) &&
      (
        pairp(tail(args)) &&
        (
          (
            al_eq(xaAirVOpTag(nth(0n, args)), sym("imm-i")) &&
            (
              numberp(xaAirVOpArg1(nth(0n, args))) &&
              (
                al_bool((!(f64p(xaAirVOpArg1(nth(0n, args)))))) &&
                al_bool((al_mod(xaAirVOpArg1(nth(0n, args)), 8n) === 0n))
              )
            )
          ) ||
          (
            al_eq(xaAirVOpTag(nth(1n, args)), sym("imm-i")) &&
            (
              numberp(xaAirVOpArg1(nth(1n, args))) &&
              (
                al_bool((!(f64p(xaAirVOpArg1(nth(1n, args)))))) &&
                al_bool((al_mod(xaAirVOpArg1(nth(1n, args)), 8n) === 0n))
              )
            )
          )
        )
      )
    )
  );
}

/**
 * True when `ins` proves low-3-bits-zero `aux.fx = 1` unconditionally in x86-64 MIR (`l.and %8==0`, `l.shl >=3`,
 * or `l.mul`/`l.mul.ovf` by an immediate multiple of 8).
 */
// local
function xaBeX64R1wClearsX64P(ins: unknown): unknown {
  return al_or(
    xaAirLR1wClearsP(ins),
    () => xaBeX64R1wMul8P(al_str(xaAirInstOp(ins)), xaAirInstArgs(ins))
  );
}

/** True when operand `a` is an immediate multiple of 8 or a var proven `vkind = 1, nfx = 0` in `ok-i64` or block guard `gb`. */
// local
function xaBeX64R1wVk1ArgP(a: unknown, okI64: unknown, gb: unknown): unknown {
  const tg = xaAirVOpTag(a);
  if (al_eq(tg, sym("imm-i"))) {
    const k = xaAirVOpArg1(a);
    return (numberp(k) && (al_bool((!f64p(k))) && al_bool((al_mod(k, 8n) === 0n))));
  } else if (al_eq(tg, sym("var"))) {
    const v = xaAirVOpArg1(a);
    return (al_bool(okI64.has(v)) || al_bool(gb.has(v)));
  } else {
    return null;
  }
}

/**
 * Collect `val` function parameter names whose ABI entry `vkind` is `1` (strictly the first 6 GPR ABI slots, excluding
 * `f64`/`f32` XMM params; params 7+ load from `gs:[512..]` with `vkind = 3` and require a bound dominated fixnum guard).
 */
// local
function xaBeX64R1wEntryVk1Vals(params: unknown, gprI: unknown, acc: unknown): unknown {
  if ((params === null)) {
    return acc;
  } else {
    const p = head(params);
    const nm = xaAirVParamName(p);
    const ty = al_str(xaAirVParamType(p));
    const isFp = (al_equal(ty, "f64") || al_equal(ty, "f32"));
    const nextG = (al_truthy(isFp) ? gprI : al_wrap((gprI + 1n)));
    const ok = (al_equal(ty, "val") && al_bool((gprI < 6n)));
    return xaBeX64R1wEntryVk1Vals(tail(params), nextG, (al_truthy(ok) ? mapPut(acc, nm, true) : acc));
  }
}

/** True when `a` is an `'imm-i` operand fitting in a signed 32-bit x86-64 `imm32` (for `imul-rri` op 77). */
// local
function xaBeX64R1wImm32P(a: unknown): unknown {
  return (
    al_eq(xaAirVOpTag(a), sym("imm-i"))
      ? (() => {
        const k = xaAirVOpArg1(a);
        return (
          numberp(k) &&
          (al_bool((!f64p(k))) && (al_bool((k >= -2147483648n)) && al_bool((k <= 2147483647n))))
        );
      })()
      : null
  );
}

/**
 * True when `i64` instruction `ins` preserves `vkind = 1, nfx = 0` in x86-64 MIR (`xav-amir-update-vkind`) given
 * `ok-val`, `ok-i64`, block guard map `gb`, and in-block decoded-fixnum (`sar 3` in `rax..r11`) map `dec-m`.
 */
// local
function xaBeX64R1wPreservesVk1P(ins: unknown, okVal: unknown, okI64: unknown, gb: unknown, decM: unknown): unknown {
  const op = al_str(xaAirInstOp(ins));
  const as = xaAirInstArgs(ins);
  if (al_truthy(xaBeX64R1wClearsX64P(ins))) {
    return true;
  } else if (al_equal(op, "l.val.bits")) {
    return (
      pairp(as)
        ? (
          al_eq(xaAirVOpTag(head(as)), sym("var"))
            ? (() => {
              const v = xaAirVOpArg1(head(as));
              return (al_bool(okVal.has(v)) || al_bool(gb.has(v)));
            })()
            : null
        )
        : null
    );
  } else if ((al_equal(op, "l.add") ||
    al_equal(op, "l.sub") ||
    al_equal(op, "l.or") ||
    al_equal(op, "l.xor") ||
    al_equal(op, "l.and") ||
    al_equal(op, "l.add.ovf") ||
    al_equal(op, "l.sub.ovf"))) {
    return (
      pairp(as)
        ? (
          pairp(tail(as))
            ? (
              al_truthy(xaBeX64R1wVk1ArgP(nth(0n, as), okI64, gb))
                ? xaBeX64R1wVk1ArgP(nth(1n, as), okI64, gb)
                : null
            )
            : null
        )
        : null
    );
  } else if ((al_equal(op, "l.shl") &&
    pairp(as) &&
    pairp(tail(as)) &&
    al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
    al_truthy(xaBeX64R1wVk1ArgP(nth(0n, as), okI64, gb)))) {
    return true;
  } else if (((al_equal(op, "l.mul") || al_equal(op, "l.mul.ovf")) && pairp(as) && pairp(tail(as)))) {
    const a0 = nth(0n, as);
    const a1 = nth(1n, as);
    return al_or(
      (al_truthy(xaBeX64R1wVk1ArgP(a0, okI64, gb)) ? xaBeX64R1wVk1ArgP(a1, okI64, gb) : null),
      () => al_or(
        (al_truthy(xaBeX64R1wVk1ArgP(a0, okI64, gb)) ? xaBeX64R1wImm32P(a1) : null),
        () => al_or(
          (
            al_equal(op, "l.mul")
              ? (al_truthy(xaBeX64R1wVk1ArgP(a1, okI64, gb)) ? xaBeX64R1wImm32P(a0) : null)
              : null
          ),
          () => al_or(
            (
              al_truthy(xaBeX64R1wVk1ArgP(a0, okI64, gb))
                ? (al_eq(xaAirVOpTag(a1), sym("var")) && al_bool(decM.has(xaAirVOpArg1(a1))))
                : null
            ),
            () => (
              al_truthy(xaBeX64R1wVk1ArgP(a1, okI64, gb))
                ? (al_eq(xaAirVOpTag(a0), sym("var")) && al_bool(decM.has(xaAirVOpArg1(a0))))
                : null
            )
          )
        )
      )
    );
  } else if ((al_equal(op, "l.select") && (xaListLen(as) >= 3n))) {
    return (
      al_truthy(xaBeX64R1wVk1ArgP(nth(1n, as), okI64, gb))
        ? xaBeX64R1wVk1ArgP(nth(2n, as), okI64, gb)
        : null
    );
  } else {
    return null;
  }
}

/**
 * Strict positive allowlist of runtime helpers proven disjoint from both `xav-rt-i64-unbox-p` and `xav-rt-nonfx-ret-p`
 * AND never inline-expanded by `xa-be-x64-emit-call-rt` (`src/xa_be_x64_isel_a2.aln`, which only inlines
 * `rt_w1d_{in_nursery,vec_writable,hash_seed}`), so every allowlisted site emits `(9 rt-name)` and `xav-amir-call-post-st`
 * unconditionally assigns `vkind = 1, nfx = 0` to its `"val"` return in `rax`.
 */
// local
function xaBeX64R1wRtVk1P(tgt: unknown): unknown {
  return (
    stringp(tgt)
      ? (() => {
        switch (tgt) {
          case "rt_b_bytes_skip_ws":
          case "rt_b_bytes_scan_atom":
          case "rt_b_bytes_find_byte":
          case "rt_b_bytes_find_byte_in":
          case "rt_b_bytes_find_html_special":
          case "rt_b_len":
          case "rt_b_vec_len":
          case "rt_b_str_len":
          case "rt_b_map_len":
          case "rt_b_at":
          case "rt_b_vec_ref":
          case "rt_b_car":
          case "rt_b_cdr":
          case "rt_b_nth":
          case "rt_b_map_get":
          case "rt_b_map_get_id_sub":
          case "rt_b_map_get_sym_raw":
          case "rt_b_map_has_sym_raw":
          case "rt_b_map_get_str_sub":
          case "rt_add2":
          case "rt_sub2":
          case "rt_mul2":
          case "rt_div2":
          case "rt_mod2":
          case "rt_neg":
          case "rt_add2_fold":
          case "rt_sub2_fold":
          case "rt_mul2_fold":
          case "rt_i64_to_val":
          case "rt_u64_to_val":
          case "rt_str_range_to_sym":
          case "rt_str_range_to_str":
          {
            return true;
          }
          default:
          {
            return null;
          }
        }
      })()
      : null
  );
}

/** True when string `s` ends with `"$f64"` (f64-ABI callee whose `ret-vk` is raw `2` in `xav-amir-call-post-st`). */
// local
function xaBeX64R1wF64abiP(s: unknown): unknown {
  return (
    stringp(s)
      ? ((al_len(s) >= 4n) ? stringEqAt(s, al_wrap((al_len(s) - 4n)), "$f64") : null)
      : null
  );
}

/** True when `tgt` is in the caller's `ipra-m` map (IPRA call where `rdx/rcx/r8` do not receive `vkind = 1` in IRV). */
// local
function xaBeX64R1wIpraTgtP(tgt: unknown, ipraM: unknown): unknown {
  return (stringp(tgt) && (al_bool((!(ipraM === null))) && al_bool(ipraM.has(tgt))));
}

/**
 * Seed all leading `"val"` destinations `0..3` of a non-IPRA, non-`$f64` `mv-exact` direct user call into `ok-val`
 * (`rax/rdx/rcx/r8` all receive `vkind = 1, nfx = 0` in `xav-amir-call-post-st` without `mov $7` / `cmovge`).
 */
// local
function xaBeX64R1wSeedMvVals(ds: unknown, idx: unknown, okVal: unknown): unknown {
  if (((ds === null) || (idx >= 4n))) {
    return okVal;
  } else {
    const d = head(ds);
    if (al_equal(al_str(xaAirVParamType(d)), "val")) {
      return xaBeX64R1wSeedMvVals(tail(ds), al_wrap((idx + 1n)), mapPut(okVal, xaAirVDstName(d), true));
    } else {
      return okVal;
    }
  }
}

/** True when `ins` is a `call`/`call.u`/`call.clo`/`call.rt` whose `"val"` dst in `rax` unconditionally gets `vkind = 1, nfx = 0`. */
// local
function xaBeX64R1wCallVk1P(op: unknown, as: unknown, ipraM: unknown): unknown {
  if (al_equal(op, "call.clo")) {
    return true;
  } else if ((al_equal(op, "call") || al_equal(op, "call.u"))) {
    const tgt = (pairp(as) ? xaAirVCalleeName(as) : null);
    return (
      stringp(tgt) &&
      (
        al_bool((!al_truthy(xaBeX64R1wF64abiP(tgt)))) &&
        (
          al_bool((!(al_truthy(xaBeX64R1wIpraTgtP(tgt, ipraM))))) ||
          al_bool((!(((ipraM.get(tgt) ?? null) & 1n) === 0n)))
        )
      )
    );
  } else if (al_equal(op, "call.rt")) {
    const tgt = (pairp(as) ? xaAirVCalleeName(as) : null);
    return (
      al_truthy(xaBeX64R1wRtVk1P(tgt))
        ? (
          al_bool((!(al_truthy(xaBeX64R1wIpraTgtP(tgt, ipraM))))) ||
          al_bool((!(((ipraM.get(tgt) ?? null) & 1n) === 0n)))
        )
        : null
    );
  } else {
    return null;
  }
}

/** True when a multi-dst `mv-exact` direct call guarantees `vkind = 1, nfx = 0` on `rax/rdx/rcx/r8` in `xav-amir-call-post-st`. */
// local
function xaBeX64R1wMvCallVk1P(op: unknown, as: unknown, attrs: unknown, ipraM: unknown): unknown {
  return (
    (al_equal(op, "call") || al_equal(op, "call.u"))
      ? (
        (!(xaAirVGetAttr(attrs, "mv-exact") === null))
          ? (
            pairp(as)
              ? (() => {
                const tgt = xaAirVCalleeName(as);
                return (
                  stringp(tgt) &&
                  (
                    al_bool((!(al_equal(tgt, "rt_b_funcall")))) &&
                    (
                      al_bool((!al_truthy(xaBeX64R1wF64abiP(tgt)))) &&
                      al_bool((!(al_truthy(xaBeX64R1wIpraTgtP(tgt, ipraM)))))
                    )
                  )
                );
              })()
              : null
          )
          : null
      )
      : null
  );
}

/**
 * Initialize optimistic greatest-fixpoint sets `(ok-val . ok-i64)` across `blocks[b..nb)` (excluding raw-spilled `i64`s
 * and BigInt `h.const` immediates outside 61-bit fixnum range, which lower to static `xbig_*` loads with `nfx = 1`).
 */
// local
function xaBeX64R1wVk1SeedInsts(insts: unknown, j: unknown, n: unknown, vmap: unknown, locMap: unknown, ipraM: unknown, okVal: unknown, okI64: unknown): unknown {
  if ((j >= n)) {
    return cons(okVal, okI64);
  } else {
    const ins = al_vec_ref(insts, j);
    const ds = xaAirInstDsts(ins);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const d0 = (pairp(ds) ? xaAirVDstName(head(ds)) : null);
    const dt = (pairp(ds) ? al_str(xaAirVParamType(head(ds))) : "");
    const ov1 = ((pairp(ds) &&
      pairp(tail(ds)) &&
      al_truthy(xaBeX64R1wMvCallVk1P(op, as, xaAirInstAttrs(ins), ipraM))) ? xaBeX64R1wSeedMvVals(ds, 0n, okVal) : (((!(d0 === null)) &&
      al_equal(dt, "val") &&
      ((al_equal(op, "h.const") &&
          pairp(as) &&
          al_eq(xaAirVOpTag(head(as)), sym("imm-i")) &&
          al_truthy((() => {
            const k = xaAirVOpArg1(head(as));
            return (numberp(k) ? ((!f64p(k)) ? xaBeX64FixnumFits(k) : null) : null);
          })())) ||
        al_equal(op, "l.fix.word") ||
        al_equal(op, "l.select") ||
        al_equal(op, "h.refine") ||
        al_equal(op, "l.copy") ||
        al_truthy(xaBeX64R1wCallVk1P(op, as, ipraM)))) ? mapPut(okVal, d0, true) : okVal));
    const oi1 = (
      ((!(d0 === null)) &&
        al_equal(dt, "i64") &&
        (!(al_truthy(xaBeX64R1wRawSpilledP(d0, vmap, locMap)))))
        ? mapPut(okI64, d0, true)
        : okI64
    );
    return xaBeX64R1wVk1SeedInsts(insts, al_wrap((j + 1n)), n, vmap, locMap, ipraM, ov1, oi1);
  }
}

/** Seed non-entry block parameters into optimistic `(ok-val . ok-i64)` (excluding raw-spilled `i64` params). */
// local
function xaBeX64R1wVk1SeedPs(ps: unknown, vmap: unknown, locMap: unknown, okVal: unknown, okI64: unknown): unknown {
  if ((ps === null)) {
    return cons(okVal, okI64);
  } else {
    const p = head(ps);
    const nm = xaAirVParamName(p);
    const ty = al_str(xaAirVParamType(p));
    const ov1 = (al_equal(ty, "val") ? mapPut(okVal, nm, true) : okVal);
    const oi1 = (
      (al_equal(ty, "i64") && (!(al_truthy(xaBeX64R1wRawSpilledP(nm, vmap, locMap)))))
        ? mapPut(okI64, nm, true)
        : okI64
    );
    return xaBeX64R1wVk1SeedPs(tail(ps), vmap, locMap, ov1, oi1);
  }
}

/** Seed optimistic `(ok-val . ok-i64)` across all `blocks[b..nb)` (never seeding entry or `handler` block params). */
// local
function xaBeX64R1wVk1SeedBlks(blocks: unknown, b: unknown, nb: unknown, vmap: unknown, locMap: unknown, ipraM: unknown, okVal: unknown, okI64: unknown): unknown {
  if ((b >= nb)) {
    return cons(okVal, okI64);
  } else {
    const blk = al_vec_ref(blocks, b);
    const r0 = (
      ((b > 0n) && (!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")))))
        ? xaBeX64R1wVk1SeedPs(xaAirBlkParams(blk), vmap, locMap, okVal, okI64)
        : cons(okVal, okI64)
    );
    const insts = xaAirBlkInsts(blk);
    const r1 = xaBeX64R1wVk1SeedInsts(insts, 0n, al_len(insts), vmap, locMap, ipraM, head(r0), tail(r0));
    return xaBeX64R1wVk1SeedBlks(blocks, al_wrap((b + 1n)), nb, vmap, locMap, ipraM, head(r1), tail(r1));
  }
}

/**
 * Prune any `ok-val` / `ok-i64` destination in `insts[j..n)` whose op no longer proves `vkind = 1, nfx = 0`.
 * Any `tag0` `l.fix.word` whose operand is in `tm0` always produces `vkind = 1, nfx = 0` in the emitted MIR: if its
 * operand stays in `ok-i64`/`gb` it inherits `vkind = 1, nfx = 0`, otherwise `strip-blks` strips `tag0` so it emits
 * `and -8` (which unconditionally produces `vkind = 1, nfx = 0`), preventing one cold raw spill from poisoning a loop.
 */
// local
function xaBeX64R1wVk1Insts(insts: unknown, j: unknown, n: unknown, gb: unknown, vmap: unknown, locMap: unknown, rawRegs: unknown, tm0: unknown, decM: unknown, okVal: unknown, okI64: unknown): unknown {
  if ((j >= n)) {
    return cons(okVal, okI64);
  } else {
    const ins = al_vec_ref(insts, j);
    const ds = xaAirInstDsts(ins);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const d0 = (pairp(ds) ? xaAirVDstName(head(ds)) : null);
    const dt = (pairp(ds) ? al_str(xaAirVParamType(head(ds))) : "");
    const ov1 = (((d0 === null) || (!(al_equal(dt, "val"))) || (!okVal.has(d0))) ? okVal : ((al_equal(op, "h.const") ||
      al_equal(op, "call") ||
      al_equal(op, "call.u") ||
      al_equal(op, "call.clo") ||
      al_equal(op, "call.rt")) ? okVal : (al_equal(op, "l.fix.word") ? (
      ((!(al_truthy(xaAirVHasAttrP(xaAirInstAttrs(ins), "tag0")))) ||
        (pairp(as) &&
          (al_truthy(xaBeX64R1wVk1ArgP(head(as), okI64, gb)) ||
            (al_eq(xaAirVOpTag(head(as)), sym("var")) && tm0.has(xaAirVOpArg1(head(as)))))))
        ? okVal
        : mapDel(okVal, d0)
    ) : ((al_equal(op, "l.select") && (xaListLen(as) >= 3n)) ? (() => {
      const a1 = nth(1n, as);
      const a2 = nth(2n, as);
      if ((al_eq(xaAirVOpTag(a1), sym("var")) &&
        al_truthy((() => {
          const v1 = xaAirVOpArg1(a1);
          return (al_bool(okVal.has(v1)) || al_bool(gb.has(v1)));
        })()) &&
        al_eq(xaAirVOpTag(a2), sym("var")) &&
        al_truthy((() => {
          const v2 = xaAirVOpArg1(a2);
          return (al_bool(okVal.has(v2)) || al_bool(gb.has(v2)));
        })()))) {
        return okVal;
      } else {
        return mapDel(okVal, d0);
      }
    })() : ((al_equal(op, "h.refine") || al_equal(op, "l.copy")) ? (
      (pairp(as) &&
        al_eq(xaAirVOpTag(head(as)), sym("var")) &&
        al_truthy((() => {
          const v0 = xaAirVOpArg1(head(as));
          return (al_bool(okVal.has(v0)) || al_bool(gb.has(v0)));
        })()))
        ? okVal
        : mapDel(okVal, d0)
    ) : mapDel(okVal, d0))))));
    const oi1 = (
      ((!(d0 === null)) &&
        al_equal(dt, "i64") &&
        okI64.has(d0) &&
        (!(al_truthy(xaBeX64R1wPreservesVk1P(ins, ov1, okI64, gb, decM)))))
        ? mapDel(okI64, d0)
        : okI64
    );
    const dec1 = ((al_equal(op, "l.select") || al_truthy(xaAirLR1wCallInsP(ins))) ? new Map() : ((al_equal(op, "l.sar") &&
      (!(d0 === null)) &&
      al_equal(dt, "i64") &&
      pairp(as) &&
      pairp(tail(as)) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(1n, as)), 3n) &&
      al_truthy(xaBeX64R1wVk1ArgP(nth(0n, as), oi1, gb)) &&
      al_truthy(xaBeX64R1wDecRegP(d0, vmap, locMap, rawRegs))) ? mapPut(decM, d0, true) : decM));
    return xaBeX64R1wVk1Insts(insts, al_wrap((j + 1n)), n, gb, vmap, locMap, rawRegs, tm0, dec1, ov1, oi1);
  }
}

/** Collect incoming edge `(src-bid . arg-list)` pairs per block name into `inc-m`. */
// local
function xaBeX64R1wIncEdgesOps(src: unknown, ops: unknown, incM: unknown): unknown {
  if ((ops === null)) {
    return incM;
  } else {
    const a = head(ops);
    const br = (al_eq(xaAirVOpTag(a), sym("blk-ref")) ? a : (al_eq(xaAirVOpTag(a), sym("sw-arm")) ? nth(2n, a) : null));
    return xaBeX64R1wIncEdgesOps(src, tail(ops), (
      (br === null)
        ? incM
        : (() => {
          const nm = xaAirVOpArg1(br);
          return mapPut(incM, nm, cons(cons(src, nth(2n, br)), (incM.get(nm) ?? null)));
        })()
    ));
  }
}

/** Collect all incoming edge `(src-bid . arg-list)` lists across `blocks[b..nb)`. */
// local
function xaBeX64R1wIncEdges(blocks: unknown, b: unknown, nb: unknown, incM: unknown): unknown {
  if ((b >= nb)) {
    return incM;
  } else {
    const tm = xaAirBlkTerm(al_vec_ref(blocks, b));
    return xaBeX64R1wIncEdges(blocks, al_wrap((b + 1n)), nb, ((tm === null) ? incM : xaBeX64R1wIncEdgesOps(b, xaAirTermArgs(tm), incM)));
  }
}

/**
 * True when terminator `(op . ta)` is a direct self-tailcall (`tailcall`/`tailcall.u` resolved via `xa-be-x64-fn-lbl`,
 * or non-variadic `tailcall.rt` targeting its raw symbol) whose emitted jump label matches `fn-lbl` or an `(entry ...)`
 * alias in `aliases`.
 */
// local
function xaBeX64R1wSelfTcP(op: unknown, ta: unknown, fnLbl: unknown, aliases: unknown, fnLblMap: unknown): unknown {
  return (
    pairp(ta)
      ? (() => {
        const cn = xaAirVCalleeName(ta);
        return (
          stringp(cn)
            ? (() => {
              const tgt = ((al_equal(op, "tailcall") || al_equal(op, "tailcall.u")) ? xaBeX64FnLbl(cn, fnLblMap) : ((al_equal(op, "tailcall.rt") && (!al_truthy(xaBeX64RtVariadicP(cn)))) ? cn : null));
              return (
                al_bool((!(tgt === null))) &&
                (al_equal(tgt, fnLbl) || (pairp(aliases) && al_bool((!(member(tgt, aliases) === null)))))
              );
            })()
            : null
        );
      })()
      : null
  );
}

/**
 * Add every direct self-tailcall in `blocks[b..nb)` to `inc-m` as an incoming edge `(src-bid . arg-list)` of block 0
 * (`b0nm`): a self tail call re-enters the entry, so alien-ir-verify joins its arguments into the entry parameter state.
 */
// local
function xaBeX64R1wSelfTcEdges(blocks: unknown, b: unknown, nb: unknown, fnLbl: unknown, aliases: unknown, fnLblMap: unknown, b0nm: unknown, incM: unknown): unknown {
  if ((b >= nb)) {
    return incM;
  } else {
    const tm = xaAirBlkTerm(al_vec_ref(blocks, b));
    const op = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
    const ta = ((tm === null) ? null : xaAirTermArgs(tm));
    return xaBeX64R1wSelfTcEdges(blocks, al_wrap((b + 1n)), nb, fnLbl, aliases, fnLblMap, b0nm, (
      al_truthy(xaBeX64R1wSelfTcP(op, ta, fnLbl, aliases, fnLblMap))
        ? mapPut(incM, b0nm, cons(cons(b, tail(ta)), (incM.get(b0nm) ?? null)))
        : incM
    ));
  }
}

/** True when every incoming edge `(src-bid . arg-list)` in `edges` passes an `ok` operand (or self `pnm`) at index `idx`. */
// local
function xaBeX64R1wPhiAllOkP(edges: unknown, dst: unknown, idx: unknown, pnm: unknown, isVal: unknown, gIn: unknown, guards: unknown, okVal: unknown, okI64: unknown): unknown {
  if ((edges === null)) {
    return true;
  } else {
    const ed = head(edges);
    const src = head(ed);
    const args = tail(ed);
    const eg = xaBeX64R1wEdgeGuards(src, dst, gIn, guards);
    const a = ((idx < xaListLen(args)) ? nth(idx, args) : null);
    if (((!(a === null)) &&
      ((al_eq(xaAirVOpTag(a), sym("var")) && al_equal(xaAirVOpArg1(a), pnm)) ||
        al_truthy((
          al_truthy(isVal)
            ? (
              al_eq(xaAirVOpTag(a), sym("var"))
                ? (() => {
                  const v = xaAirVOpArg1(a);
                  return (al_bool(okVal.has(v)) || al_bool(eg.has(v)));
                })()
                : null
            )
            : xaBeX64R1wVk1ArgP(a, okI64, eg)
        ))))) {
      return xaBeX64R1wPhiAllOkP(tail(edges), dst, idx, pnm, isVal, gIn, guards, okVal, okI64);
    } else {
      return null;
    }
  }
}

/** Prune any block param in `ok-val`/`ok-i64` that has a non-`ok` incoming edge. */
// local
function xaBeX64R1wVk1Phis(ps: unknown, idx: unknown, dst: unknown, edges: unknown, gIn: unknown, guards: unknown, okVal: unknown, okI64: unknown): unknown {
  if ((ps === null)) {
    return cons(okVal, okI64);
  } else {
    const p = head(ps);
    const nm = xaAirVParamName(p);
    const ty = al_str(xaAirVParamType(p));
    const ov1 = (
      (al_equal(ty, "val") &&
        okVal.has(nm) &&
        ((edges === null) ||
          (!(al_truthy(xaBeX64R1wPhiAllOkP(edges, dst, idx, nm, true, gIn, guards, okVal, okI64))))))
        ? mapDel(okVal, nm)
        : okVal
    );
    const oi1 = (
      (al_equal(ty, "i64") &&
        okI64.has(nm) &&
        ((edges === null) ||
          (!(al_truthy(xaBeX64R1wPhiAllOkP(edges, dst, idx, nm, null, gIn, guards, ov1, okI64))))))
        ? mapDel(okI64, nm)
        : okI64
    );
    return xaBeX64R1wVk1Phis(tail(ps), al_wrap((idx + 1n)), dst, edges, gIn, guards, ov1, oi1);
  }
}

/** One greatest-fixpoint prune sweep over `blocks[b..nb)` (enforcing back-edge soundness on loop-header block 0 too). */
// local
function xaBeX64R1wVk1Blks(blocks: unknown, b: unknown, nb: unknown, incM: unknown, gIn: unknown, guards: unknown, vmap: unknown, locMap: unknown, rawVids: unknown, tm0: unknown, okVal: unknown, okI64: unknown): unknown {
  if ((b >= nb)) {
    return cons(okVal, okI64);
  } else {
    const blk = al_vec_ref(blocks, b);
    const ps = xaAirBlkParams(blk);
    const edges = (incM.get(xaAirBlkName(blk)) ?? null);
    const r0 = ((ps === null) ? cons(okVal, okI64) : (((b === 0n) && (edges === null)) ? cons(okVal, okI64) : xaBeX64R1wVk1Phis(ps, 0n, b, edges, gIn, guards, okVal, okI64)));
    const gb0 = (gIn.get(b) ?? null);
    const gb = ((gb0 === null) ? new Map() : gb0);
    const insts = xaAirBlkInsts(blk);
    const r1 = xaBeX64R1wVk1Insts(insts, 0n, al_len(insts), gb, vmap, locMap, rawVids, tm0, new Map(), head(r0), tail(r0));
    return xaBeX64R1wVk1Blks(blocks, al_wrap((b + 1n)), nb, incM, gIn, guards, vmap, locMap, rawVids, tm0, head(r1), tail(r1));
  }
}

/** Greatest fixpoint computing `ok-i64` (values proven `vkind = 1, nfx = 0` without raw spill loss or unproven ops). */
// local
function xaBeX64R1wVk1Fix(blocks: unknown, nb: unknown, incM: unknown, gIn: unknown, guards: unknown, vmap: unknown, locMap: unknown, rawVids: unknown, tm0: unknown, okVal: unknown, okI64: unknown): unknown {
  const r = xaBeX64R1wVk1Blks(blocks, 0n, nb, incM, gIn, guards, vmap, locMap, rawVids, tm0, okVal, okI64);
  if (((al_len(head(r)) === al_len(okVal)) && (al_len(tail(r)) === al_len(okI64)))) {
    return tail(r);
  } else {
    return xaBeX64R1wVk1Fix(blocks, nb, incM, gIn, guards, vmap, locMap, rawVids, tm0, head(r), tail(r));
  }
}

/** True when `ins` is a `tag0` `l.fix.word` whose input is in `tm0` and unproven by both `ok-i64` and block guard `gb`. */
// local
function xaBeX64R1wStripOneP(ins: unknown, tm0: unknown, okI64: unknown, gb: unknown): unknown {
  return (
    al_equal(al_str(xaAirInstOp(ins)), "l.fix.word")
      ? (
        al_truthy(xaAirVHasAttrP(xaAirInstAttrs(ins), "tag0"))
          ? (
            pairp(xaAirInstArgs(ins))
              ? (() => {
                const a0 = head(xaAirInstArgs(ins));
                return (
                  al_eq(xaAirVOpTag(a0), sym("var"))
                    ? (() => {
                      const v = xaAirVOpArg1(a0);
                      return (
                        al_bool(tm0.has(v)) &&
                        (al_bool((!okI64.has(v))) && (al_bool((gb === null)) || al_bool((!gb.has(v)))))
                      );
                    })()
                    : null
                );
              })()
              : null
          )
          : null
      )
      : null
  );
}

/** Strip `tag0` from unproven `l.fix.word` sites in `insts[i..n)` of one block, or return nil if unchanged. */
// local
function xaBeX64R1wStripInsts(insts: unknown, i: unknown, n: unknown, tm0: unknown, okI64: unknown, gb: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    if (al_truthy(chg)) {
      return xaAirListToVec(reverse(acc));
    } else {
      return null;
    }
  } else {
    const ins = al_vec_ref(insts, i);
    if (al_truthy(xaBeX64R1wStripOneP(ins, tm0, okI64, gb))) {
      return xaBeX64R1wStripInsts(insts, al_wrap((i + 1n)), n, tm0, okI64, gb, cons(
        xaAirMkInst(
          xaAirInstDsts(ins),
          xaAirInstOp(ins),
          xaAirInstArgs(ins),
          xaAirInstFacts(ins),
          xaAirInstSrc(ins),
          xaAirLR1wDropTag0(xaAirInstAttrs(ins), null)
        ),
        acc
      ), true);
    } else {
      return xaBeX64R1wStripInsts(insts, al_wrap((i + 1n)), n, tm0, okI64, gb, cons(ins, acc), chg);
    }
  }
}

/** Strip `tag0` per block across `blocks[b..nb)` using `g-in` (or unconditionally for `tm0` when `g-in` is nil). */
// local
function xaBeX64R1wStripBlks(blocks: unknown, b: unknown, nb: unknown, tm0: unknown, okI64: unknown, gIn: unknown, acc: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    if (al_truthy(chg)) {
      return xaAirListToVec(reverse(acc));
    } else {
      return null;
    }
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const gb = ((gIn === null) ? null : (gIn.get(b) ?? null));
    const ni = xaBeX64R1wStripInsts(insts, 0n, al_len(insts), tm0, okI64, gb, null, null);
    return xaBeX64R1wStripBlks(blocks, al_wrap((b + 1n)), nb, tm0, okI64, gIn, cons(
      (
        (ni === null)
          ? blk
          : xaAirMkBlk(
            xaAirBlkId(blk),
            xaAirBlkName(blk),
            xaAirBlkParams(blk),
            ni,
            xaAirBlkTerm(blk),
            xaAirBlkAttrs(blk)
          )
      ),
      acc
    ), (al_truthy(chg) ? chg : al_bool((!(ni === null)))));
  }
}

/**
 * Propagate `val`-param taint through `val` select/refine/copy/tag0-fixword and `i64` ops in `insts[j..n)` into
 * `(vtm . tm)`. Skips memory loads (`l.load`/`l.loadx`, which never propagate index low-bits) and `aux.fx`-proving ops.
 */
export function xaBeX64R1wPtInsts(insts: unknown, j: unknown, n: unknown, vtm: unknown, tm: unknown): unknown {
  if ((j >= n)) {
    return cons(vtm, tm);
  } else {
    const ins = al_vec_ref(insts, j);
    const ds = xaAirInstDsts(ins);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const d0 = (pairp(ds) ? xaAirVDstName(head(ds)) : null);
    const dty = (pairp(ds) ? al_str(xaAirVParamType(head(ds))) : "");
    const vtaintP = (
      (!(d0 === null))
        ? (
          al_equal(dty, "val")
            ? ((al_equal(op, "l.select") && (xaListLen(as) >= 3n)) ? al_or(xaAirLR1wTaintedOpP(nth(1n, as), vtm), () => xaAirLR1wTaintedOpP(nth(2n, as), vtm)) : ((al_equal(op, "h.refine") || al_equal(op, "l.copy")) ? (pairp(as) ? xaAirLR1wTaintedOpP(head(as), vtm) : null) : ((al_equal(op, "l.fix.word") && al_truthy(xaAirVHasAttrP(xaAirInstAttrs(ins), "tag0"))) ? (pairp(as) ? xaAirLR1wTaintedOpP(head(as), tm) : null) : null)))
            : null
        )
        : null
    );
    const vtm1 = (al_truthy(vtaintP) ? mapPut(vtm, d0, true) : vtm);
    const taintP = (
      (!(d0 === null))
        ? (
          al_equal(dty, "i64")
            ? (al_equal(op, "l.val.bits") ? (
              pairp(as) &&
              (al_eq(xaAirVOpTag(head(as)), sym("var")) && al_bool(vtm1.has(xaAirVOpArg1(head(as)))))
            ) : (al_truthy(xaBeX64R1wClearsX64P(ins)) ? null : ((al_equal(op, "l.load") || al_equal(op, "l.loadx")) ? null : (al_truthy(stringEqAt(op, 0n, "l.")) ? xaAirLR1wAnyTaintedP(as, tm) : null))))
            : null
        )
        : null
    );
    return xaBeX64R1wPtInsts(insts, al_wrap((j + 1n)), n, vtm1, (al_truthy(taintP) ? mapPut(tm, d0, true) : tm));
  }
}

/** Propagate `val` and `i64` param taint along one edge `(params, vals)`. */
export function xaBeX64R1wPtParams(params: unknown, vals: unknown, vtm: unknown, tm: unknown): unknown {
  if (((params === null) || (vals === null))) {
    return cons(vtm, tm);
  } else {
    const p = head(params);
    const ty = al_str(xaAirVParamType(p));
    const nm = xaAirVParamName(p);
    const v = head(vals);
    return xaBeX64R1wPtParams(tail(params), tail(vals), ((al_equal(ty, "val") && al_truthy(xaAirLR1wTaintedOpP(v, vtm))) ? mapPut(vtm, nm, true) : vtm), ((al_equal(ty, "i64") && al_truthy(xaAirLR1wTaintedOpP(v, tm))) ? mapPut(tm, nm, true) : tm));
  }
}

/** Propagate `(vtm . tm)` across all outgoing terminator edges `args` of a block. */
export function xaBeX64R1wPtEdges(args: unknown, fn: unknown, vtm: unknown, tm: unknown): unknown {
  if ((args === null)) {
    return cons(vtm, tm);
  } else {
    const a = head(args);
    const br = (al_eq(xaAirVOpTag(a), sym("blk-ref")) ? a : (al_eq(xaAirVOpTag(a), sym("sw-arm")) ? nth(2n, a) : null));
    const bi = ((br === null) ? null : (xaAirFnBlkidx(fn).get(xaAirVOpArg1(br)) ?? null));
    if (numberp(bi)) {
      const r = xaBeX64R1wPtParams(xaAirBlkParams(al_vec_ref(xaAirFnBlocks(fn), bi)), nth(2n, br), vtm, tm);
      return xaBeX64R1wPtEdges(tail(args), fn, head(r), tail(r));
    } else {
      return xaBeX64R1wPtEdges(tail(args), fn, vtm, tm);
    }
  }
}

/** One pass of `val`-param taint over `blocks[b..nb)`. */
export function xaBeX64R1wPtBlks(blocks: unknown, b: unknown, nb: unknown, fn: unknown, vtm: unknown, tm: unknown): unknown {
  if ((b >= nb)) {
    return cons(vtm, tm);
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const ri = xaBeX64R1wPtInsts(insts, 0n, al_len(insts), vtm, tm);
    const vtm1 = head(ri);
    const tm1 = tail(ri);
    const term = xaAirBlkTerm(blk);
    if ((!(term === null))) {
      const r = xaBeX64R1wPtEdges(xaAirTermArgs(term), fn, vtm1, tm1);
      return xaBeX64R1wPtBlks(blocks, al_wrap((b + 1n)), nb, fn, head(r), tail(r));
    } else {
      return xaBeX64R1wPtBlks(blocks, al_wrap((b + 1n)), nb, fn, vtm1, tm1);
    }
  }
}

/** Fixpoint of `val`-param taint returning the candidate tainted `i64` map. */
export function xaBeX64R1wPtFix(blocks: unknown, nb: unknown, fn: unknown, vtm: unknown, tm: unknown): unknown {
  const r = xaBeX64R1wPtBlks(blocks, 0n, nb, fn, vtm, tm);
  if (((al_len(head(r)) === al_len(vtm)) && (al_len(tail(r)) === al_len(tm)))) {
    return tail(r);
  } else {
    return xaBeX64R1wPtFix(blocks, nb, fn, head(r), tail(r));
  }
}

/**
 * Post-RA R1 legalization for `val`-param-derived `l.fix.word (attr tag0 t)` sites: collects ALL `val`-param
 * candidates (never globally exempting guarded params), solves path-sensitive forward-intersection guard facts bound
 * strictly to fused `l.and 7 + l.eq/ne 0 + br` edges, and runs a greatest-fixpoint `vkind = 1, nfx = 0` proof over
 * RA's `loc-map`, CSP `save-plan`, instructions, and phi/back-edge joins (including loop-header block 0).
 */
export function xaBeX64R1wParamRaFn(fn: unknown, mfn: unknown, vmap: unknown, ra: unknown, fnLblMap: unknown, ipraM: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = xaAirVNblks(blocks);
  if (((nb === 0n) || (!(al_truthy(xaBeX64R1wPneedP(blocks, 0n, nb, 0n)))))) {
    return null;
  } else {
    const pm0 = xaBeX64R1wFixParams(xaAirFnParams(fn), new Map());
    if ((al_len(pm0) === 0n)) {
      return null;
    } else {
      const tm0 = xaBeX64R1wPtFix(blocks, nb, fn, pm0, new Map());
      if ((al_len(tm0) === 0n)) {
        return null;
      } else {
        const blkidx = xaAirFnBlkidx(fn);
        const locMap = xaAirRaResLocMap(ra);
        const rawVids = xaBeX64R1wCspRawVids(ra, locMap);
        const ucm = xaBeX64CountFnUses(blocks, nb, vmap, al_len(xaAirRaMfnVregs(mfn)));
        const fnLbl = xaBeX64FnLbl(al_str(xaAirFnName(fn)), fnLblMap);
        const incM = xaBeX64R1wSelfTcEdges(blocks, 0n, nb, fnLbl, xaBeX64FnEntryAliases(xaAirFnAttrs(fn), null), fnLblMap, xaAirBlkName(al_vec_ref(blocks, 0n)), xaBeX64R1wIncEdges(blocks, 0n, nb, new Map()));
        const immPm0 = (((incM.get(xaAirBlkName(al_vec_ref(blocks, 0n))) ?? null) === null) ? pm0 : new Map());
        const guards = xaBeX64R1wAllGuards(blocks, 0n, nb, blkidx, immPm0, ucm, vmap, locMap, null);
        const gIn = xaBeX64R1wGuardFlow(blocks, nb, blkidx, guards);
        const okV0 = xaBeX64R1wEntryVk1Vals(xaAirFnParams(fn), 0n, new Map());
        const seed = xaBeX64R1wVk1SeedBlks(blocks, 0n, nb, vmap, locMap, ipraM, okV0, new Map());
        const okI64 = xaBeX64R1wVk1Fix(blocks, nb, incM, gIn, guards, vmap, locMap, rawVids, tm0, head(seed), tail(seed));
        const nbs = xaBeX64R1wStripBlks(blocks, 0n, nb, tm0, okI64, gIn, null, null);
        if ((nbs === null)) {
          return null;
        } else {
          return xaAirMkFn(
            xaAirFnName(fn),
            xaAirFnParams(fn),
            xaAirFnRets(fn),
            xaAirFnEffects(fn),
            xaAirFnCaps(fn),
            nbs,
            xaAirFnValtbl(fn),
            xaAirFnValord(fn),
            blkidx,
            xaAirFnAttrs(fn)
          );
        }
      }
    }
  }
}

/** Fail-closed conservative strip: drop `tag0` from every `val`-param-derived `l.fix.word` in `fn`, or nil if none. */
// local
function xaBeX64R1wStripAllFn(fn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = xaAirVNblks(blocks);
  if (((nb === 0n) || (!(al_truthy(xaBeX64R1wPneedP(blocks, 0n, nb, 0n)))))) {
    return null;
  } else {
    const pm0 = xaBeX64R1wFixParams(xaAirFnParams(fn), new Map());
    if ((al_len(pm0) === 0n)) {
      return null;
    } else {
      const tm0 = xaBeX64R1wPtFix(blocks, nb, fn, pm0, new Map());
      const nbs = (
        (al_len(tm0) === 0n)
          ? null
          : xaBeX64R1wStripBlks(blocks, 0n, nb, tm0, new Map(), null, null, null)
      );
      if ((nbs === null)) {
        return null;
      } else {
        return xaAirMkFn(
          xaAirFnName(fn),
          xaAirFnParams(fn),
          xaAirFnRets(fn),
          xaAirFnEffects(fn),
          xaAirFnCaps(fn),
          nbs,
          xaAirFnValtbl(fn),
          xaAirFnValord(fn),
          xaAirFnBlkidx(fn),
          xaAirFnAttrs(fn)
        );
      }
    }
  }
}

/** Single RA (+ optional remat) pass returning `(list air-fn mir ra)`. */
// local
function xaBeX64RaRematOnce(airFn: unknown, fastRaP: unknown, checkP: unknown, target: unknown, nogcFns: unknown, ipraM: unknown): unknown {
  const mir0 = xaBeX64IpraApply(xaBeX64BuildMirNogc(airFn, target, nogcFns), airFn, ipraM);
  const ra0 = (
    al_truthy(fastRaP)
      ? xaAirRaAllocateFastOpts(nth(0n, mir0), target, checkP)
      : xaAirRaAllocateOpts(nth(0n, mir0), target, checkP)
  );
  const fn1 = (al_truthy(fastRaP) ? null : xaAirRaRematFn(airFn, nth(0n, mir0), ra0, target));
  if ((fn1 === null)) {
    return [airFn, mir0, ra0];
  } else {
    const mir1 = xaBeX64IpraApply(xaBeX64BuildMirNogc(fn1, target, nogcFns), fn1, ipraM);
    const ra1 = xaAirRaAllocateOpts(nth(0n, mir1), target, checkP);
    if (al_truthy(xaAirRaRematBetterP(ra0, ra1))) {
      return [fn1, mir1, ra1];
    } else {
      return [airFn, mir0, ra0];
    }
  }
}

/**
 * Bounded post-RA fixpoint applying `xa-be-x64-r1w-param-ra-fn` until verified clean; fails closed by stripping all
 * remaining `val`-param-derived `tag0` sites and re-allocating once if the iteration bound `rem` is exhausted.
 */
// local
function xaBeX64R1wPostRaFix(airFn: unknown, mir: unknown, ra: unknown, fastRaP: unknown, checkP: unknown, target: unknown, nogcFns: unknown, ipraM: unknown, fnLblMap: unknown, rem: unknown): unknown {
  const nfn = xaBeX64R1wParamRaFn(airFn, nth(0n, mir), nth(1n, mir), ra, fnLblMap, ipraM);
  if ((nfn === null)) {
    return [airFn, mir, ra];
  } else if ((rem <= 0n)) {
    const ffn = xaBeX64R1wStripAllFn(airFn);
    if ((ffn === null)) {
      return [airFn, mir, ra];
    } else {
      return xaBeX64RaRematOnce(ffn, fastRaP, checkP, target, nogcFns, ipraM);
    }
  } else {
    const r = xaBeX64RaRematOnce(nfn, fastRaP, checkP, target, nogcFns, ipraM);
    return xaBeX64R1wPostRaFix(nth(0n, r), nth(1n, r), nth(2n, r), fastRaP, checkP, target, nogcFns, ipraM, fnLblMap, al_wrap((rem - 1n)));
  }
}

/**
 * xa-be-x64-ra-remat-ipra without the AVX2 retry: product tags are legalized for GC-root rule R1 first
 * (xa-air-l-r1w-fn), vector offsets fold into SIB displacements (xa-be-x64-vsib-fold-fn), RA runs, and post-RA
 * unguarded-param R1 legalization fires only if an unguarded-param `i64` actually lost `vkind = 1` via raw spill.
 */
export function xaBeX64RaRematCore(airFn00: unknown, fastRaP: unknown, checkP: unknown, target: unknown, nogcFns: unknown, ipraM: unknown, fnLblMap: unknown): unknown {
  const airFn0 = xaBeX64VsibFoldFn(xaAirLR1wFn(airFn00));
  const airFn = (al_truthy(fastRaP) ? airFn0 : xaAirRaRematPresplit(airFn0, target));
  const r0 = xaBeX64RaRematOnce(airFn, fastRaP, checkP, target, nogcFns, ipraM);
  return xaBeX64R1wPostRaFix(nth(0n, r0), nth(1n, r0), nth(2n, r0), fastRaP, checkP, target, nogcFns, ipraM, fnLblMap, 3n);
}

/**
 * Lower one ABI-checked AIR-L function with optional module-wide `sv-m`, target descriptor `td`, `nogc-fns`, and
 * `nhr-ctx` (`(nhr-fns . nhr-target)`, `('local . nhr-target)` / `'local` for self-only check, or `nil`).
 */
export function xaBeX64CompileFnRaSvTdNhr(airLFn0: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, fastRaP: unknown, checkP: unknown, target0: unknown, svM: unknown, td: unknown, nogcFns: unknown, nhrCtx: unknown): unknown {
  return xaBeX64CompileFnRaSvTdIpra(airLFn0, fnLblMap, dataMap, cmod, fastRaP, checkP, target0, svM, td, nogcFns, nhrCtx, null);
}

/** Attach internal proof metadata once per module compilation, never under a user function's string key. */
export function xaBeX64FpxLabelMap(labels: unknown): unknown {
  const m = ((labels === null) ? new Map() : labels);
  if (m.has(sym("xa-fpx-preconditions"))) {
    return m;
  } else {
    return mapPut(m, sym("xa-fpx-preconditions"), xaBeX64FpxUserTable());
  }
}

/** Legalize before RA. Only the private full-runtime XAO label map carries the trusted proof key. */
export function xaBeX64CompileFnRaSvTdIpra(airLFn0: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, fastRaP: unknown, checkP: unknown, target0: unknown, svM: unknown, td: unknown, nogcFns: unknown, nhrCtx: unknown, ipraM: unknown): unknown {
  const rt = (al_truthy(fnLblMap) ? (fnLblMap.get(sym("xa-fpx-runtime-preconditions")) ?? null) : null);
  const p = (
    al_truthy(rt)
      ? rt
      : (al_truthy(fnLblMap) ? (fnLblMap.get(sym("xa-fpx-preconditions")) ?? null) : null)
  );
  return xaBeX64CompileFnLegalized(xaBeX64LegalizeFpx(airLFn0, p, al_bool((!(rt === null)))), fnLblMap, dataMap, cmod, fastRaP, checkP, target0, svM, td, nogcFns, nhrCtx, ipraM);
}

/** True when x86-64 MIR op `op` reads or writes the thread context (`gs:` / pinned-`r15` TC slot, `rd/wrgsbase`). */
// local
function xaBeX64R15bTcOpP(op: bigint): boolean {
  return (
    al_bool((op === 70n)) ||
    (
      al_bool((op === 71n)) ||
      (al_bool((op === 150n)) || (al_bool((op === 177n)) || al_bool((op === 178n))))
    )
  );
}

/**
 * True when MIR `ins` may sit in a borrowing function's entry prefix (`r15` still the caller's TC): a label, `align32`,
 * the stack guard's own `r11` forms and jumps, or the multi-value marker reset; none of them writes `r15`.
 */
// local
function xaBeX64R15bPfxInsP(ins: unknown): unknown {
  const op = head(ins);
  return (
    al_bool((op === 0n)) ||
    (
      al_bool((op === 191n)) ||
      (
        al_bool((op === 267n)) ||
        (
          al_bool((op === 5n)) ||
          (
            al_bool((op === 7n)) ||
            (
              al_equal(ins, [150n, 224n, 0n]) ||
              (
                (al_bool((op === 70n)) && al_bool((nth(1n, ins) === 11n))) ||
                (
                  (al_bool((op === 22n)) && (al_bool((nth(1n, ins) === 4n)) && al_bool((nth(2n, ins) === 11n)))) ||
                  (
                    (al_bool((op === 28n)) && (al_bool((nth(1n, ins) === 11n)) && al_bool((nth(2n, ins) === 11n)))) ||
                    (al_bool((op === 11n)) && al_bool((nth(1n, ins) === 11n)))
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

/** Jump target label of a `jcc`/`jmp` MIR instruction (ops 5 to 8), or nil for any other op. */
// local
function xaBeX64R15bJmpLbl(ins: unknown): unknown {
  const op = head(ins);
  if (((op === 5n) || (op === 6n))) {
    return nth(2n, ins);
  } else if (((op === 7n) || (op === 8n))) {
    return nth(1n, ins);
  } else {
    return null;
  }
}

/** True when `ir` saves `r15` (a raw `(3 5 off 15)` store or a `(18 15)` push), so the function borrows it. */
// local
function xaBeX64R15bUsesR15P(ir: unknown): unknown {
  if ((ir === null)) {
    return null;
  } else if ((al_equal(head(ir), [18n, 15n]) ||
    ((head(head(ir)) === 3n) && (nth(1n, head(ir)) === 5n) && al_equal(nth(3n, head(ir)), 15n)))) {
    return true;
  } else {
    return xaBeX64R15bUsesR15P(tail(ir));
  }
}

/** Set of the labels `ir` defines (`(0 lbl)`), added to map `m`. */
// local
function xaBeX64R15bLbls(ir: unknown, m: unknown): unknown {
  if ((ir === null)) {
    return m;
  } else if ((head(head(ir)) === 0n)) {
    return xaBeX64R15bLbls(tail(ir), mapPut(m, nth(1n, head(ir)), true));
  } else {
    return xaBeX64R15bLbls(tail(ir), m);
  }
}

/**
 * Safety net for an `r15` borrower: no call, `syscall` or indirect jump; TC ops only in the entry prefix (whose jumps
 * reach `rt_sb_stack_err` or `defs`); later jumps only to `defs` labels no prefix TC op or guard jump follows.
 */
// local
function xaBeX64R15bIrOkP(ir: unknown, pfx: unknown, defs: unknown, bad: unknown, pend: unknown): unknown {
  if ((ir === null)) {
    return true;
  } else {
    const ins = head(ir);
    const op = head(ins);
    const l = xaBeX64R15bJmpLbl(ins);
    if (((op === 9n) || (op === 59n) || (op === 53n) || (op === 60n))) {
      return null;
    } else if ((al_truthy(pfx) &&
      al_truthy(xaBeX64R15bPfxInsP(ins)) &&
      ((l === null) ||
        al_equal(l, "rt_sb_stack_err") ||
        (defs.has(l) && (!(al_truthy(member(l, bad)))) && (!(al_truthy(member(l, pend)))))))) {
      if ((op === 0n)) {
        return xaBeX64R15bIrOkP(tail(ir), true, defs, bad, cons(nth(1n, ins), pend));
      } else if ((al_truthy(xaBeX64R15bTcOpP(op)) || al_equal(l, "rt_sb_stack_err"))) {
        return xaBeX64R15bIrOkP(tail(ir), true, defs, append(pend, bad), null);
      } else {
        return xaBeX64R15bIrOkP(tail(ir), true, defs, bad, pend);
      }
    } else if (al_truthy(xaBeX64R15bTcOpP(op))) {
      return null;
    } else if (((!(l === null)) && ((!defs.has(l)) || al_truthy(member(l, bad))))) {
      return null;
    } else {
      return xaBeX64R15bIrOkP(tail(ir), null, defs, bad, pend);
    }
  }
}

/**
 * True when `ir`, past its entry prefix, opens exactly the raw `rbp` frame the `-g` CFI walker describes (`push rbp;
 * mov rbp, rsp; [push hdr]; sub rsp, k`) and saves `r15` in the run of distinct aligned stores that follows it.
 */
// local
function xaBeX64R15bFrameOkP(ir: unknown): unknown {
  if ((ir === null)) {
    return null;
  } else if (al_truthy(xaBeX64R15bPfxInsP(head(ir)))) {
    return xaBeX64R15bFrameOkP(tail(ir));
  } else if ((al_equal(head(ir), [18n, 5n]) && pairp(tail(ir)) && al_equal(head(tail(ir)), [1n, 5n, 4n]))) {
    const r = tail(tail(ir));
    const hdr = (pairp(r) && al_bool((head(head(r)) === 20n)));
    const r2 = (al_truthy(hdr) ? tail(r) : r);
    return (
      pairp(r2)
        ? (
          (head(head(r2)) === 12n)
            ? (
              (nth(1n, head(r2)) === 4n)
                ? (
                  numberp(nth(2n, head(r2)))
                    ? xaBeX64R15bSavesR15P(tail(r2), al_wrap((nth(2n, head(r2)) + (al_truthy(hdr) ? 8n : 0n))), (al_truthy(hdr) ? -16n : -8n), null)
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

/**
 * True when the leading `(3 5 off reg)` stores of `ir` (callee-saved `reg`, distinct, 8-aligned `off` in
 * `[-lim, top]`, `lim` the frame bytes below `rbp`) include `r15`; `seen` holds the registers and offsets so far.
 */
// local
function xaBeX64R15bSavesR15P(ir: unknown, lim: unknown, top: unknown, seen: unknown): unknown {
  const ins = (pairp(ir) ? head(ir) : null);
  return (
    pairp(ins)
      ? (
        (head(ins) === 3n)
          ? (
            (nth(1n, ins) === 5n)
              ? (
                numberp(nth(2n, ins))
                  ? (
                    (nth(2n, ins) <= top)
                      ? (
                        (nth(2n, ins) >= al_wrap((0n - lim)))
                          ? (
                            ((nth(2n, ins) & 7n) === 0n)
                              ? (
                                al_truthy(xaDwcCsRegP(nth(3n, ins)))
                                  ? (
                                    (!(al_truthy(member(nth(3n, ins), seen))))
                                      ? (
                                        (!(al_truthy(member(nth(2n, ins), seen))))
                                          ? (
                                            (nth(3n, ins) === 15n)
                                              ? true
                                              : xaBeX64R15bSavesR15P(tail(ir), lim, top, cons(nth(3n, ins), cons(nth(2n, ins), seen)))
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
 * True when `ir` contains a `(150 224 0)` multi-value marker reset; a `no-tc` routine has none and may run before
 * its thread has a TC, so it must never gain one.
 */
// local
function xaBeX64R15bHasMvResetP(ir: unknown): unknown {
  if ((ir === null)) {
    return null;
  } else if (al_equal(head(ir), [150n, 224n, 0n])) {
    return true;
  } else {
    return xaBeX64R15bHasMvResetP(tail(ir));
  }
}

/** True when `ir` starts with a string entry label `(0 "name")`, or an `align16`/`align32` (`51`/`191`) before one. */
// local
function xaBeX64R15bEntryLeadP(ir: unknown): unknown {
  const op = head(head(ir));
  if ((op === 0n)) {
    return stringp(nth(1n, head(ir)));
  } else if (((op === 51n) || (op === 191n) || (op === 267n))) {
    return (pairp(tail(ir)) ? xaBeX64R15bEntryLeadP(tail(ir)) : null);
  } else {
    return null;
  }
}

/**
 * Moves every `(150 224 0)` reset of `ir` to one right after the leading entry labels: a call-free function never sets
 * the marker, so clearing it on entry (while `r15` is still the TC) equals clearing it on every return.
 */
// local
function xaBeX64R15bMoveMvReset(ir: unknown, lead: unknown, acc: unknown): unknown {
  if ((ir === null)) {
    return reverse(acc);
  } else if (al_equal(head(ir), [150n, 224n, 0n])) {
    return xaBeX64R15bMoveMvReset(tail(ir), lead, acc);
  } else if ((al_truthy(lead) && al_truthy(xaBeX64R15bEntryLeadP(ir)))) {
    return xaBeX64R15bMoveMvReset(tail(ir), true, cons(head(ir), acc));
  } else if (al_truthy(lead)) {
    return xaBeX64R15bMoveMvReset(ir, null, cons([150n, 224n, 0n], acc));
  } else {
    return xaBeX64R15bMoveMvReset(tail(ir), null, cons(head(ir), acc));
  }
}

/**
 * True when no instruction of `insts[i..n)` may reach a call, safepoint, heap allocation, barrier or the TC; the
 * code-free `h.const`, `h.refine` and stack `l.alloca` pass (a lazily built quote is caught after emission).
 */
// local
function xaBeX64R15bInstsOkP(insts: unknown, i: bigint, n: bigint): boolean {
  if ((i >= n)) {
    return true;
  } else if (al_truthy((() => {
    const ins = xaAirVInstAt(insts, i);
    const o = al_str(xaAirInstOp(ins));
    return (
      al_truthy(xaAirLR1wCallInsP(ins))
        ? (
          al_bool((!(al_equal(o, "h.const")))) &&
          (al_bool((!(al_equal(o, "h.refine")))) && al_bool((!(al_equal(o, "l.alloca")))))
        )
        : null
    );
  })())) {
    return null;
  } else if (al_truthy((() => {
    const o = al_str(xaAirInstOp(xaAirVInstAt(insts, i)));
    return al_or(stringEqAt(o, 0n, "l.tc."), () => al_equal(o, "l.sys"));
  })())) {
    return null;
  } else {
    return xaBeX64R15bInstsOkP(insts, al_wrap((i + 1n)), n);
  }
}

/**
 * True when every block of `blocks[b..nb)` is call- and TC-free and ends in `jump`, `br` or a single-value `ret`
 * (no trap, tail call, jump-table `switch` or multi-value return).
 */
// local
function xaBeX64R15bBlksOkP(blocks: unknown, b: bigint, nb: bigint): boolean {
  if ((b >= nb)) {
    return true;
  } else {
    const blk = xaAirVBlkAt(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    const op = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
    return (
      al_truthy(xaBeX64R15bInstsOkP(insts, 0n, xaAirVNinsts(insts)))
        ? (
          (al_equal(op, "jump") ||
            al_equal(op, "br") ||
            (al_equal(op, "ret") && (xaListLen(xaAirTermArgs(tm)) <= 1n)))
            ? xaBeX64R15bBlksOkP(blocks, al_wrap((b + 1n)), nb)
            : null
        )
        : null
    );
  }
}

/**
 * True when root-register `target` pins `r15` for a Linux/Android `tc-r15` TC and AIR-L `fn` may borrow it: not a
 * leaf C-ABI clone or sandbox, at most 6 params (no TC staging); `-g` changes nothing, keeping images byte-identical.
 */
// local
function xaBeX64R15bCandP(fn: unknown, target: unknown, td: unknown, cmod: unknown, dataMap: unknown): unknown {
  return (
    (!(td === null))
      ? (
        al_truthy(xaTgtTcR15P(td))
          ? (
            (!al_truthy(xaTgtWin64AbiP(td)))
              ? (
                (!al_truthy(xaCmodSandboxP(cmod)))
                  ? (
                    (xaBeLeafCtxOf(dataMap) === null)
                      ? (
                        al_equal(xaAirRaTgtName(target), "x86-64")
                          ? (
                            al_truthy(xaAirRaTgtIsPinnedP(target, "r15"))
                              ? (
                                (!(al_truthy(xaAirRaTgtIsPinnedP(target, "rbx"))))
                                  ? (
                                    (xaListLen(xaAirFnRets(fn)) <= 1n)
                                      ? (
                                        (xaListLen(xaAirFnParams(fn)) <= 6n)
                                          ? (() => {
                                            const blocks = xaAirFnBlocks(fn);
                                            return xaBeX64R15bBlksOkP(blocks, 0n, xaAirVNblks(blocks));
                                          })()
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

/** The `r15`-unpinned twin of a pinned-TC x86-64 RA target: the no-heap-regs one when `r12`/`r13` are free. */
// local
function xaBeX64R15bTarget(target: unknown): unknown {
  if (al_truthy(xaAirRaTgtIsPinnedP(target, "r12"))) {
    return xaAirRaTargetX64();
  } else {
    return xaAirRaTargetX64Nhr();
  }
}

/**
 * Shared post-legalization backend; runtime callers apply their trusted whole-module context first. A call-free
 * `tc-r15` function may borrow `r15` (xa-be-x64-r15b-cand-p), recompiled with it pinned if its IR fails the check.
 */
export function xaBeX64CompileFnLegalized(airLFn0: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, fastRaP: unknown, checkP: unknown, target0: unknown, svM: unknown, td: unknown, nogcFns: unknown, nhrCtx: unknown, ipraM: unknown): unknown {
  return xaBeX64CompileFnLegalizedB(airLFn0, fnLblMap, dataMap, cmod, fastRaP, checkP, target0, svM, td, nogcFns, nhrCtx, ipraM, al_bool((!al_truthy(fastRaP))));
}

/** xa-be-x64-compile-fn-legalized with `r15` borrowing allowed only when `r15b-ok`. */
// local
function xaBeX64CompileFnLegalizedB(airLFn0: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, fastRaP: unknown, checkP: unknown, target0: unknown, svM: unknown, td: unknown, nogcFns: unknown, nhrCtx: unknown, ipraM: unknown, r15bOk: unknown): unknown {
  if ((al_truthy(xaAirVHasAttrP(xaAirFnAttrs(airLFn0), "x64-hw-leaf")) &&
    ((td === null) || (!al_truthy(xaTgtWindowsP(td)))))) {
    return xaX64CompileMediaLeaf(xaAirFnName(airLFn0), cmod);
  } else if ((al_equal(xaAirFnName(airLFn0), "rt_sha1_blocks_shani") &&
    al_truthy(xaAirVHasAttrP(xaAirFnAttrs(airLFn0), "hw-sha1")) &&
    al_truthy(xaAirVHasAttrP(xaAirFnAttrs(airLFn0), "noguard")) &&
    ((td === null) || (!al_truthy(xaTgtWindowsP(td)))))) {
    const bl = xaBeX64ReserveBlkLbls(2n, cmod);
    return xaAirOk(
      [
        xaBeX64Sha1HwIr(xaBeX64FnLbl("rt_sha1_blocks_shani", fnLblMap), head(bl), al_wrap((head(bl) + 1n))),
        tail(bl),
        [0n, 0n, 0n, sym("fast"), (al_truthy(checkP) ? [null, 0n, true, 0n] : null)]
      ]
    );
  } else {
    const fn0Name = xaAirFnName(airLFn0);
    const nhrTag = (pairp(nhrCtx) ? head(nhrCtx) : nhrCtx);
    const nhrTgt = (pairp(nhrCtx) ? tail(nhrCtx) : null);
    const isNhr = (
      (!al_truthy(fastRaP))
        ? (
          (!al_truthy(xaCmodSandboxP(cmod)))
            ? (
              al_equal(xaAirRaTgtName(target0), "x86-64")
                ? (al_eq(nhrTag, sym("local")) ? xaBeX64FnLocalNhrP(airLFn0) : ((nhrTag === null) ? null : al_bool(nhrTag.has(fn0Name))))
                : null
            )
            : null
        )
        : null
    );
    const target1 = (al_truthy(isNhr) ? ((nhrTgt === null) ? xaAirRaTargetX64ForNhr(target0) : nhrTgt) : target0);
    const r15bP = (al_truthy(r15bOk) ? xaBeX64R15bCandP(airLFn0, target1, td, cmod, dataMap) : null);
    const target = (al_truthy(r15bP) ? xaBeX64R15bTarget(target1) : target1);
    const effNogc = ((!al_truthy(isNhr)) ? nogcFns : ((nogcFns === null) ? (al_truthy(xaCmodMapP(nhrTag)) ? nhrTag : mapPut(new Map(), fn0Name, true)) : (al_truthy(xaCmodMapP(nhrTag)) ? xaObjX64StrSet(mapKeys(nhrTag), nogcFns) : (nogcFns.has(fn0Name) ? nogcFns : mapPut(nogcFns, fn0Name, true)))));
    const rm = xaBeX64RaRematIpra(airLFn0, fastRaP, checkP, target, effNogc, ipraM, fnLblMap);
    const airLFn = nth(0n, rm);
    const mirRes = nth(1n, rm);
    const mfn = nth(0n, mirRes);
    const vmap = nth(1n, mirRes);
    const vrepM = nth(2n, mirRes);
    const bmap = nth(3n, mirRes);
    const cloSelfVids = nth(4n, mirRes);
    const raRes = nth(2n, rm);
    const raChk = (al_truthy(checkP) ? xaAirRaCheckResult(mfn, target, raRes) : [true, null]);
    if ((nth(0n, raChk) === null)) {
      return xaAirErr(("Post-RA check failed in " + (xaAirFnName(airLFn) + (": " + xaBeX64JoinErrs(nth(1n, raChk))))));
    } else {
      const fname = xaAirFnName(airLFn);
      const fnLbl = xaBeX64FnLbl(fname, fnLblMap);
      const fattrs = xaAirFnAttrs(airLFn);
      const noguardP = xaAirVHasAttrP(fattrs, "noguard");
      const entryAliases = xaBeX64FnEntryAliases(fattrs, null);
      const blks = xaAirFnBlocks(airLFn);
      const nblks = xaAirVNblks(blks);
      const blRes = xaBeX64ReserveBlkLbls(nblks, cmod);
      const blkLblMap = head(blRes);
      const cmod1 = tail(blRes);
      const locMap = xaAirRaResLocMap(raRes);
      const useCntM = xaBeX64CountFnUses(blks, nblks, vmap, al_len(xaAirRaMfnVregs(mfn)));
      const bjoinM = xaBeX64MapOrNil(xaBeX64BuildBoolJoins(blks, 0n, nblks, useCntM, new Map()));
      const emitOrd0 = xaBeX64PartitionColdOrderEx(xaAirRaResOrder(raRes), blks, bjoinM, null, null);
      const emitOrd = xaBeX64R3LatchFallthrough(emitOrd0, blks, airLFn);
      const leafPlan = xaBeLeafCAbiPlan(dataMap);
      const xcands = (
        ((!(td === null)) && al_truthy(xaTgtWin64AbiP(td)) && (!(xaBeLeafCtxOf(dataMap) === null)))
          ? [5n, 4n, 3n, 2n, 1n, 0n]
          : null
      );
      const fmode0 = ((!(leafPlan === null)) ? sym("force-frame") : sym("try-frameless"));
      const fr0 = xaBeX64FrWithXmmCands(
        xaBeX64FrWithScratch(xaBeX64BuildFrameOpts(airLFn, mfn, raRes, vrepM, fmode0), target),
        xcands
      );
      const res0 = xaBeX64EmitFnBodySvTd(
        airLFn,
        raRes,
        locMap,
        vmap,
        fr0,
        fnLblMap,
        dataMap,
        fnLbl,
        entryAliases,
        noguardP,
        blkLblMap,
        bmap,
        useCntM,
        bjoinM,
        emitOrd,
        target,
        cloSelfVids,
        cmod1,
        svM,
        td
      );
      const needRetry = (al_truthy(xaBeX64FrFramelessP(fr0)) ? xaBeX64IrUsesNegRbpP(head(res0)) : null);
      const fr = (
        al_truthy(needRetry)
          ? xaBeX64FrWithXmmCands(
            xaBeX64FrWithScratch(xaBeX64BuildFrameOpts(airLFn, mfn, raRes, vrepM, sym("force-frame")), target),
            xcands
          )
          : fr0
      );
      const res1 = (
        al_truthy(needRetry)
          ? xaBeX64EmitFnBodySvTd(
            airLFn,
            raRes,
            locMap,
            vmap,
            fr,
            fnLblMap,
            dataMap,
            fnLbl,
            entryAliases,
            noguardP,
            blkLblMap,
            bmap,
            useCntM,
            bjoinM,
            emitOrd,
            target,
            cloSelfVids,
            cmod1,
            svM,
            td
          )
          : res0
      );
      const irList = (
        (al_truthy(r15bP) && al_truthy(xaBeX64R15bHasMvResetP(head(res1))))
          ? xaBeX64R15bMoveMvReset(head(res1), true, null)
          : head(res1)
      );
      const newCmod = tail(res1);
      const nVregs = al_len(xaAirRaMfnVregs(mfn));
      const nGcSlots = xaBeX64FrNTot(fr);
      const totBytes = xaBeX64FrTotBytes(fr);
      const pushi0 = xaBeX64IrFirstPushi(irList);
      const nGcMin = (
        (numberp(pushi0) && (pushi0 < nGcSlots) && al_truthy(xaCmodO2P(cmod1)))
          ? xaListLen(xaBeX64FrSavedRoots(fr))
          : nGcSlots
      );
      const minGuard = (al_truthy(xaBeX64FrFramelessP(fr)) ? 0n : al_wrap((totBytes + 16n)));
      const chk = (
        al_truthy(checkP)
          ? xaBeX64CheckIrFull(irList, xaBeX64FrCountedP(fr), nGcMin, noguardP, minGuard)
          : cons(true, null)
      );
      if ((al_truthy(r15bP) &&
        ((!(al_truthy(xaBeX64R15bIrOkP(irList, true, xaBeX64R15bLbls(irList, new Map()), null, null)))) ||
          (al_truthy(xaBeX64R15bUsesR15P(irList)) && (!al_truthy(xaBeX64R15bFrameOkP(irList)))) ||
          (!(al_eq(xaCmodXcmquos(newCmod), xaCmodXcmquos(cmod))))))) {
        return xaBeX64CompileFnLegalizedB(airLFn0, fnLblMap, dataMap, cmod, fastRaP, checkP, target0, svM, td, nogcFns, nhrCtx, ipraM, null);
      } else if ((head(chk) === null)) {
        return xaAirErr(("Post-emission IR check failed in " + (fname + (": " + xaBeX64JoinErrs(tail(chk))))));
      } else {
        return xaAirOk(
          [
            irList,
            newCmod,
            [
              nVregs,
              nGcSlots,
              totBytes,
              xaAirRaResMode(raRes),
              (al_truthy(checkP) ? [xaBeX64FrCountedP(fr), nGcMin, noguardP, minGuard] : null),
              ((!(leafPlan === null)) ? xaBeX64LeafParamHomes(airLFn, leafPlan, locMap, vmap, fr) : null)
            ]
          ]
        );
      }
    }
  }
}

/**
 * Re-run the post-emission check on a checked function's peepholed IR, the instructions the assembler encodes, with
 * the frame facts its compile meta carries; nil when it passes, else the diagnostic (also when the facts are absent).
 */
export function xaBeX64FinalIrErr(fname: unknown, ir: unknown, meta: unknown): unknown {
  const ca = xaNthSafe(4n, meta);
  const chk = (
    pairp(ca)
      ? xaBeX64CheckIrFull(ir, nth(0n, ca), nth(1n, ca), nth(2n, ca), nth(3n, ca))
      : cons(null, ["no post-emission frame facts"])
  );
  if (al_truthy(head(chk))) {
    return null;
  } else {
    return ("Post-peephole IR check failed in " + (fname + (": " + xaBeX64JoinErrs(tail(chk)))));
  }
}

/** Lower one ABI-checked AIR-L function with optional module-wide single-value map `sv-m` and target descriptor `td`. */
export function xaBeX64CompileFnRaSvTd(airLFn0: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, fastRaP: unknown, checkP: unknown, target: unknown, svM: unknown, td: unknown, nogcFns: unknown): unknown {
  return xaBeX64CompileFnRaSvTdNhr(airLFn0, fnLblMap, dataMap, cmod, fastRaP, checkP, target, svM, td, nogcFns, sym("local"));
}

/** Lower one ABI-checked AIR-L function with optional module-wide single-value map `sv-m`. */
export function xaBeX64CompileFnRaSv(airLFn: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, fastRaP: unknown, checkP: unknown, target: unknown, svM: unknown): unknown {
  return xaBeX64CompileFnRaSvTd(airLFn, fnLblMap, dataMap, cmod, fastRaP, checkP, target, svM, null, null);
}

/**
 * Lower one ABI-checked AIR-L function: MIR build, full or fast RA, optional post-RA check, optimistic frameless
 * emission with automatic framed retry on negative-rbp access, and IR check.
 */
export function xaBeX64CompileFnRa(airLFn: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, fastRaP: unknown, checkP: unknown, target: unknown): unknown {
  return xaBeX64CompileFnRaSv(airLFn, fnLblMap, dataMap, cmod, fastRaP, checkP, target, null);
}

/** Compile one AIR-L function to x86-64 IR using the default x86-64 RA target descriptor and caller-chosen check flags. */
export function xaBeX64CompileFnOpts(airLFn: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, fastRaP: unknown, checkP: unknown): unknown {
  return xaBeX64CompileFnWithTgt(airLFn, fnLblMap, dataMap, cmod, fastRaP, checkP, xaAirRaTargetX64());
}

/** Compile one AIR-L function to x86-64 IR with post-RA and post-emission checks enabled. */
export function xaBeX64CompileFn(airLFn: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, fastRaP: unknown): unknown {
  return xaBeX64CompileFnOpts(airLFn, fnLblMap, dataMap, cmod, fastRaP, true);
}

/** Build a lookup map from AIR module `(data name kind payload)` entries for constant lowering. */
export function xaBeX64BuildDataMapLoop(entries: unknown, dm: unknown): unknown {
  if ((entries === null)) {
    return dm;
  } else {
    const d = head(entries);
    return xaBeX64BuildDataMapLoop(tail(entries), mapPut(dm, al_str(nth(0n, d)), [al_str(nth(1n, d)), nth(2n, d)]));
  }
}

/**
 * `(qid . cm)` for the quote of data label `lbl`: one shared quote per `vec` or finite `f64` label so out-of-line
 * and every inlined `h.const` load the same `eq`-identical object; `pair`/`map` data get one per reference.
 */
export function xaBeX64DataQuote(kind: unknown, lbl: unknown, payload: unknown, cm: unknown): unknown {
  if ((al_equal(kind, "vec") ||
    (al_equal(kind, "f64") &&
      f64p(payload) &&
      (xaBeX64FloatSpecialBits(f64ToStr(payload)) === null)))) {
    const hit = xaCmodQuoteLblGet(lbl, payload, cm);
    if ((hit === null)) {
      return xaCmodAddQuoteLbl(lbl, payload, xaBeX64NormQval(payload), cm);
    } else {
      return cons(hit, cm);
    }
  } else {
    return xaCmodAddQuote(xaBeX64NormQval(payload), cm);
  }
}

/**
 * Compile each function with the same module facts, while threading updated intern tables and, for raw-ABI leaves,
 * the interprocedural clobber facts (`ipra`, see xa-be-x64-ipra-init) that later call sites in the module reuse. The
 * caller peepholes the returned IR, so checked builds also check that peepholed form (xa-be-x64-final-ir-err).
 * Optional `keep-call-trap-p` (default `nil`) enforces direct call-trap preservation for `"rt_prim_oob"`.
 */
// local
function xaBeX64CompileModLoopFactsEx(funcs: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, fastRaP: unknown, checkP: unknown, target: unknown, svM: unknown, nogcFns: unknown, nhrCtx: unknown, ipra: unknown, keepCallTrapP: unknown, acc: unknown): unknown {
  if ((funcs === null)) {
    return xaAirOk([reverse(acc), cmod]);
  } else {
    const res = xaBeX64CompileFnWithFactsIpra(head(funcs), fnLblMap, dataMap, cmod, fastRaP, checkP, target, svM, nogcFns, nhrCtx, ((ipra === null) ? null : al_vec_ref(ipra, 1n)));
    if (al_truthy(xaAirErrP(res))) {
      return res;
    } else {
      const payload = tail(res);
      const fnIr = xaBeX64PeepKeepCallTrap(nth(0n, payload), keepCallTrapP);
      const cmod1 = nth(1n, payload);
      const e = (
        al_truthy(checkP)
          ? xaBeX64FinalIrErr(xaAirFnName(head(funcs)), xaBeX64PeepKeepCallTrap(xaPeepholeForMod(fnIr, cmod1), keepCallTrapP), nth(2n, payload))
          : null
      );
      if (al_truthy(e)) {
        return xaAirErr(e);
      } else {
        return xaBeX64CompileModLoopFactsEx(tail(funcs), fnLblMap, dataMap, cmod1, fastRaP, checkP, target, svM, nogcFns, nhrCtx, xaBeX64IpraRecord(ipra, head(funcs), fnIr), keepCallTrapP, cons(xaBeX64IpraAlign(ipra, head(funcs), fnIr), acc));
      }
    }
  }
}

/** Default module-compilation loop with `keep-call-trap-p = nil` for hosted builds and preassembled templates. */
// local
function xaBeX64CompileModLoopFacts(funcs: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, fastRaP: unknown, checkP: unknown, target: unknown, svM: unknown, nogcFns: unknown, nhrCtx: unknown, ipra: unknown, acc: unknown): unknown {
  return xaBeX64CompileModLoopFactsEx(funcs, fnLblMap, dataMap, cmod, fastRaP, checkP, target, svM, nogcFns, nhrCtx, ipra, null, acc);
}

/**
 * Starts each raw module leaf that other module functions call on a 32-byte boundary (`align32`, op 191): small hot
 * leaves at a 48 mod 64 start measurably starve the front end; entry points called only from outside stay packed.
 */
export function xaBeX64IpraAlign(ipra: unknown, fn: unknown, ir: unknown): unknown {
  if (((ipra === null) || (!((al_vec_ref(ipra, 3n)).has(xaAirFnName(fn)))))) {
    return ir;
  } else {
    return cons([191n], ir);
  }
}

/** Compute the GC and no-heap-regs facts once for all functions supplied to the module backend. */
export function xaBeX64CompileModLoopTgtSv(funcs: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, fastRaP: unknown, checkP: unknown, target: unknown, svM: unknown, acc: unknown): unknown {
  const nhrCtx = xaBeX64MkNhrCtx(funcs, target);
  return xaBeX64CompileModLoopFacts(funcs, xaBeX64FpxLabelMap(fnLblMap), dataMap, cmod, fastRaP, checkP, target, svM, xaBeX64ComputeNogcFns(funcs), nhrCtx, (al_truthy(fastRaP) ? null : xaBeX64IpraInit(funcs, nhrCtx)), acc);
}

/** Compile every function in an AIR-L module sequentially while threading updated cmod intern tables. */
export function xaBeX64CompileModLoopOpts(funcs: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, fastRaP: unknown, checkP: unknown, acc: unknown): unknown {
  return xaBeX64CompileModLoopTgtSv(funcs, fnLblMap, dataMap, cmod, fastRaP, checkP, xaAirRaTargetX64(), xaBeX64ComputeSvLbls(funcs, fnLblMap), acc);
}

/** Verify and compile an entire AIR-L module to x86-64 IR lists with explicit privilege, check, and `keep-call-trap-p` flags. */
export function xaBeX64CompileModFullOptsEx(airLMod: unknown, fnLblMap: unknown, cmod: unknown, fastRaP: unknown, allowPrivP: unknown, verifyP: unknown, checkP: unknown, keepCallTrapP: unknown): unknown {
  const vres = (al_truthy(verifyP) ? xaAirVerifyModOpts(airLMod, allowPrivP) : [true, null]);
  if ((nth(0n, vres) === null)) {
    return xaAirErr(("AIR module verification failed: " + xaBeX64JoinErrs(nth(1n, vres))));
  } else {
    const dm = xaBeX64BuildDataMapLoop(xaAirModData(airLMod), new Map());
    const funcs = xaAirModFuncs(airLMod);
    const target = xaAirRaTargetX64();
    const svM = xaBeX64ComputeSvLbls(funcs, fnLblMap);
    const nhrCtx = xaBeX64MkNhrCtx(funcs, target);
    return xaBeX64CompileModLoopFactsEx(funcs, xaBeX64FpxLabelMap(fnLblMap), dm, cmod, fastRaP, checkP, target, svM, xaBeX64ComputeNogcFns(funcs), nhrCtx, (al_truthy(fastRaP) ? null : xaBeX64IpraInit(funcs, nhrCtx)), keepCallTrapP, null);
  }
}

/** Verify and compile an entire AIR-L module to x86-64 IR lists with explicit privilege and check flags. */
export function xaBeX64CompileModFullOpts(airLMod: unknown, fnLblMap: unknown, cmod: unknown, fastRaP: unknown, allowPrivP: unknown, verifyP: unknown, checkP: unknown): unknown {
  return xaBeX64CompileModFullOptsEx(airLMod, fnLblMap, cmod, fastRaP, allowPrivP, verifyP, checkP, null);
}

/** Verify and compile an AIR-L module with checks enabled and configurable privileged-op permission. */
export function xaBeX64CompileModOpts(airLMod: unknown, fnLblMap: unknown, cmod: unknown, fastRaP: unknown, allowPrivP: unknown): unknown {
  return xaBeX64CompileModFullOpts(airLMod, fnLblMap, cmod, fastRaP, allowPrivP, true, true);
}

/** Look up an external host symbol address, failing closed on names missing from `rt_jit_symtab`. */
export function xaBeX64JitLookupExt(sym_2: unknown, extTbl: unknown): unknown {
  const hit = (extTbl.get(sym_2) ?? null);
  if ((hit === null)) {
    throw new Error(("Unknown x86-64 JIT symbol: " + al_str(sym_2)));
  } else {
    return hit;
  }
}

/**
 * True iff a rel32/RIP-relative reference from anywhere inside the 32 MiB (+64 KiB) JIT buffer at `jitvbase`
 * reaches `addr` without signed 32-bit displacement overflow.
 */
export function xaBeX64JitRel32SafeP(addr: unknown, jitvbase: unknown): unknown {
  return (
    al_bool(((addr - (jitvbase + 33619968n)) >= -2147483648n)) &&
    al_bool(((addr - jitvbase) <= 2147483647n))
  );
}

/** Record every string label defined in a normalized IR/data list (numeric labels stay function-local). */
export function xaBeX64JitCollectLbls(insts: unknown, tbl: unknown): unknown {
  if ((insts === null)) {
    return tbl;
  } else {
    const ins = head(insts);
    if ((pairp(ins) && (head(ins) === 0n) && stringp(nth(1n, ins)))) {
      return xaBeX64JitCollectLbls(tail(insts), mapPut(tbl, nth(1n, ins), true));
    } else {
      return xaBeX64JitCollectLbls(tail(insts), tbl);
    }
  }
}

/** Record the string labels of every normalized function IR in `irs`. */
export function xaBeX64JitCollectIrsLbls(irs: unknown, tbl: unknown): unknown {
  if ((irs === null)) {
    return tbl;
  } else {
    return xaBeX64JitCollectIrsLbls(tail(irs), xaBeX64JitCollectLbls(head(irs), tbl));
  }
}

/**
 * Add to `need` every string label that a label-referencing opcode in the normalized list `insts` names and the unit
 * does not define: `jmp`/`jmps`/`call`/`mov-ripr`/`quad-label` keep it in slot 1, `jcc`/`jccs`/`lea-rip`/`mov-rrip`
 * in slot 2 (exactly the forms `xa-be-x64-jit-rw-ins` and `xa-be-x64-jit-rewrite-data` resolve against the host).
 */
export function xaBeX64JitNeedLbls(insts: unknown, localLbls: unknown, need: unknown): unknown {
  if ((insts === null)) {
    return need;
  } else {
    const ins = head(insts);
    const lbl = (() => {
      switch (head(ins)) {
        case 7n:
        case 8n:
        case 9n:
        case 17n:
        case 47n:
        {
          return nth(1n, ins);
        }
        case 5n:
        case 6n:
        case 15n:
        case 16n:
        case 180n:
        {
          return nth(2n, ins);
        }
        default:
        {
          return null;
        }
      }
    })();
    return xaBeX64JitNeedLbls(tail(insts), localLbls, ((stringp(lbl) && (!localLbls.has(lbl)) && (!need.has(lbl))) ? mapPut(need, lbl, true) : need));
  }
}

/** Collect the external labels referenced by every normalized function IR in `irs`. */
export function xaBeX64JitNeedIrs(irs: unknown, localLbls: unknown, need: unknown): unknown {
  if ((irs === null)) {
    return need;
  } else {
    return xaBeX64JitNeedIrs(tail(irs), localLbls, xaBeX64JitNeedLbls(head(irs), localLbls, need));
  }
}

/**
 * Bind the host symbols a unit references to their `rt_jit_symtab` addresses in one pass over the alist. Only names in
 * `need` are inserted (a later duplicate wins, as in a full-table build), so a unit pays one hash probe per host
 * symbol instead of two full 1,100+ entry map builds; the result is both the external table and the assembler seed.
 */
export function xaBeX64JitExtNeed(symalist: unknown, need: unknown, tbl: unknown): unknown {
  if ((symalist === null)) {
    return tbl;
  } else {
    const ent = head(symalist);
    return xaBeX64JitExtNeed(tail(symalist), need, (need.has(head(ent)) ? mapPut(tbl, head(ent), tail(ent)) : tbl));
  }
}

/** Normalize every function IR in `irs` to numeric opcodes, preserving order. */
export function xaBeX64JitNormIrs(irs: unknown, acc: unknown): unknown {
  if ((irs === null)) {
    return reverse(acc);
  } else {
    return xaBeX64JitNormIrs(tail(irs), cons(xaNormInsts(head(irs)), acc));
  }
}

/** External target of a label operand: a string label not defined by the unit itself, else nil. */
export function xaBeX64JitExtTarget(lbl: unknown, localLbls: unknown): unknown {
  if ((stringp(lbl) && (!localLbls.has(lbl)))) {
    return lbl;
  } else {
    return null;
  }
}

/**
 * Clear the hot and cold code accumulators of an xa-cmod. Plain functions stand in for `xa-cmod-upd` here: that
 * macro is defined in a later module, which the single-pass Stage-0 VM cannot expand inside this file.
 */
export function xaBeX64CmodResetCode(mod: unknown): unknown {
  return cons(null, cons(null, tail(tail(mod))));
}

/** Clear only the hot code accumulator of an xa-cmod, keeping its cold code, id counter, and metadata. */
export function xaBeX64CmodResetHot(mod: unknown): unknown {
  return cons(null, tail(mod));
}

/** Set the pure flag (metadata slot 20) and `xcmo2` (slot 21) of an xa-cmod, as for sandboxed JIT modules. */
export function xaBeX64CmodSetPureO2(mod: unknown, o2val: unknown): unknown {
  return xaCmodWithV(mod, mapPut(mapPut(tail(tail(tail(mod))), 20n, true), 21n, o2val));
}

/** First veneer id at or after `id` whose `.Ljit_ven_<id>` label collides with no unit-local or external label. */
export function xaBeX64JitFreeVenId(id: unknown, localLbls: unknown, extTbl: unknown): unknown {
  const vlbl = (".Ljit_ven_" + al_str(id));
  if ((localLbls.has(vlbl) || extTbl.has(vlbl))) {
    return xaBeX64JitFreeVenId(al_wrap((id + 1n)), localLbls, extTbl);
  } else {
    return id;
  }
}

/**
 * Return (label next-id ven-map ven-rev) for the deduplicated register-free far veneer
 * `jmp qword ptr [rip + 2]; ud2; .quad addr` (`FF 25 02 00 00 00 0F 0B` = 796855659068007935 LE + 8-byte addr).
 * Preserves every GPR (including r11 live into rt_tail_guard / rt_tail_guard_chk), flags, and stack.
 */
export function xaBeX64JitAddVeneer(sym_2: unknown, jc: unknown, nextId: unknown, venMap: unknown, venRev: unknown): unknown {
  const hit = (venMap.get(sym_2) ?? null);
  if ((!(hit === null))) {
    return [hit, nextId, venMap, venRev];
  } else {
    const addr = xaBeX64JitLookupExt(sym_2, nth(1n, jc));
    const vid = xaBeX64JitFreeVenId(nextId, nth(0n, jc), nth(1n, jc));
    const vlbl = (".Ljit_ven_" + al_str(vid));
    const venRev2 = cons([46n, addr], cons([46n, 796855659068007935n], cons([0n, vlbl], venRev)));
    return [vlbl, al_wrap((vid + 1n)), mapPut(venMap, sym_2, vlbl), venRev2];
  }
}

/**
 * Rewrite one branch (`op`/`cc` prefix + external `ext`) as a rel32 form when near, else through a far veneer;
 * short rel8 forms are widened since external targets are never within rel8 range.
 */
export function xaBeX64JitRwBranch(wop: unknown, cc: unknown, ext: unknown, jc: unknown, nextId: unknown, venMap: unknown, venRev: unknown, acc: unknown): unknown {
  const addr = xaBeX64JitLookupExt(ext, nth(1n, jc));
  if (al_truthy(xaBeX64JitRel32SafeP(addr, nth(2n, jc)))) {
    return [cons(((cc === null) ? [wop, ext] : [wop, cc, ext]), acc), nextId, venMap, venRev];
  } else {
    const vr = xaBeX64JitAddVeneer(ext, jc, nextId, venMap, venRev);
    const vlbl = nth(0n, vr);
    return [cons(((cc === null) ? [wop, vlbl] : [wop, cc, vlbl]), acc), nth(1n, vr), nth(2n, vr), nth(3n, vr)];
  }
}

/**
 * Rewrite one normalized instruction against the JIT link context `jc` = (local-lbls ext-tbl jitvbase), returning
 * (acc next-id ven-map ven-rev): far `lea-rip`/`mov-rrip` become `movabs` (+ load), far `mov-ripr` stores go
 * through r11, and external `quad-label` words become absolute quads.
 */
export function xaBeX64JitRwIns(ins: unknown, jc: unknown, nextId: unknown, venMap: unknown, venRev: unknown, acc: unknown): unknown {
  const op = head(ins);
  const localLbls = nth(0n, jc);
  const extTbl = nth(1n, jc);
  const jitvbase = nth(2n, jc);
  if (((op === 7n) || (op === 8n) || (op === 9n))) {
    const ext = xaBeX64JitExtTarget(nth(1n, ins), localLbls);
    if ((ext === null)) {
      return [cons(ins, acc), nextId, venMap, venRev];
    } else {
      return xaBeX64JitRwBranch(((op === 9n) ? 9n : 7n), null, ext, jc, nextId, venMap, venRev, acc);
    }
  } else if (((op === 5n) || (op === 6n))) {
    const ext = xaBeX64JitExtTarget(nth(2n, ins), localLbls);
    if ((ext === null)) {
      return [cons(ins, acc), nextId, venMap, venRev];
    } else {
      return xaBeX64JitRwBranch(5n, nth(1n, ins), ext, jc, nextId, venMap, venRev, acc);
    }
  } else if (((op === 15n) || (op === 16n))) {
    const ext = xaBeX64JitExtTarget(nth(2n, ins), localLbls);
    if ((ext === null)) {
      return [cons(ins, acc), nextId, venMap, venRev];
    } else {
      const addr = xaBeX64JitLookupExt(ext, extTbl);
      const reg = nth(1n, ins);
      if (al_truthy(xaBeX64JitRel32SafeP(addr, jitvbase))) {
        return [cons(ins, acc), nextId, venMap, venRev];
      } else if ((op === 15n)) {
        return [cons([4n, reg, addr], acc), nextId, venMap, venRev];
      } else {
        return [cons([2n, reg, reg, 0n], cons([4n, reg, addr], acc)), nextId, venMap, venRev];
      }
    }
  } else if ((op === 17n)) {
    const ext = xaBeX64JitExtTarget(nth(1n, ins), localLbls);
    if ((ext === null)) {
      return [cons(ins, acc), nextId, venMap, venRev];
    } else {
      const addr = xaBeX64JitLookupExt(ext, extTbl);
      const reg = nth(2n, ins);
      if (al_truthy(xaBeX64JitRel32SafeP(addr, jitvbase))) {
        return [cons(ins, acc), nextId, venMap, venRev];
      } else if ((reg === 11n)) {
        throw new Error("x86-64 JIT far mov-ripr from r11 unsupported");
      } else {
        return [cons([3n, 11n, 0n, reg], cons([4n, 11n, addr], acc)), nextId, venMap, venRev];
      }
    }
  } else if ((op === 180n)) {
    const ext = xaBeX64JitExtTarget(nth(2n, ins), localLbls);
    if ((ext === null)) {
      return [cons(ins, acc), nextId, venMap, venRev];
    } else {
      const addr = xaBeX64JitLookupExt(ext, extTbl);
      const reg = nth(1n, ins);
      if (al_truthy(xaBeX64JitRel32SafeP(addr, jitvbase))) {
        return [cons(ins, acc), nextId, venMap, venRev];
      } else {
        return [cons([81n, reg, 11n, 0n], cons([4n, 11n, addr], acc)), nextId, venMap, venRev];
      }
    }
  } else if ((op === 47n)) {
    const ext = xaBeX64JitExtTarget(nth(1n, ins), localLbls);
    if ((ext === null)) {
      return [cons(ins, acc), nextId, venMap, venRev];
    } else {
      return [cons([46n, xaBeX64JitLookupExt(ext, extTbl)], acc), nextId, venMap, venRev];
    }
  } else {
    return [cons(ins, acc), nextId, venMap, venRev];
  }
}

/** Rewrite normalized function IR, threading veneer state only for opcodes with possible external references. */
export function xaBeX64JitRwLoop(insts: unknown, jc: unknown, nextId: unknown, venMap: unknown, venRev: unknown, acc: unknown): unknown {
  if ((insts === null)) {
    return [reverse(acc), nextId, venMap, venRev];
  } else {
    const ins = head(insts);
    switch (head(ins)) {
      case 5n:
      case 6n:
      case 7n:
      case 8n:
      case 9n:
      case 15n:
      case 16n:
      case 17n:
      case 47n:
      case 180n:
      {
        const r = xaBeX64JitRwIns(ins, jc, nextId, venMap, venRev, acc);
        return xaBeX64JitRwLoop(tail(insts), jc, nth(1n, r), nth(2n, r), nth(3n, r), nth(0n, r));
      }
      default:
      {
        return xaBeX64JitRwLoop(tail(insts), jc, nextId, venMap, venRev, cons(ins, acc));
      }
    }
  }
}

/** Resolve external `quad-label` words in JIT data to absolute host addresses (all data references are absolute). */
export function xaBeX64JitRewriteData(dforms: unknown, localLbls: unknown, extTbl: unknown, acc: unknown): unknown {
  if ((dforms === null)) {
    return reverse(acc);
  } else {
    const ins = head(dforms);
    const ext = ((head(ins) === 47n) ? xaBeX64JitExtTarget(nth(1n, ins), localLbls) : null);
    return xaBeX64JitRewriteData(tail(dforms), localLbls, extTbl, cons(((ext === null) ? ins : [46n, xaBeX64JitLookupExt(ext, extTbl)]), acc));
  }
}

/**
 * Rewrite and stream each function IR into `sst` (per-function numeric label scopes), threading veneer state;
 * returns (sst next-id ven-map ven-rev).
 */
export function xaBeX64JitStreamIrs(irs: unknown, jc: unknown, nextId: unknown, venMap: unknown, venRev: unknown, sst: unknown): unknown {
  if ((irs === null)) {
    return [sst, nextId, venMap, venRev];
  } else {
    const rw = xaBeX64JitRwLoop(head(irs), jc, nextId, venMap, venRev, null);
    return xaBeX64JitStreamIrs(tail(irs), jc, nth(1n, rw), nth(2n, rw), nth(3n, rw), xaStreamAddFnIr(nth(0n, rw), nth(2n, jc), sst));
  }
}

/**
 * Link user, init, and top-level IR plus data into a W^X JIT package at `jitvbase`: user functions precede
 * `xa_init_program` (the backtrace symbolization bound), top-level code and far veneers follow it. The host-symbol
 * table holds only the externals the unit references (per call, so nothing is shared or stale across threads or
 * units); it doubles as the assembler seed since no referenced external is a unit-local label.
 */
export function xaBeX64EmitJit(uIrs: unknown, initIr: unknown, topIrs: unknown, udata: unknown, symalist: unknown, jitvbase: unknown): unknown {
  const uN = xaBeX64JitNormIrs(uIrs, null);
  const initN = xaNormInsts(initIr);
  const topN = xaBeX64JitNormIrs(topIrs, null);
  const udataN = xaNormInsts(udata);
  const localLbls = (() => {
    const __th_1 = new Map();
    const __th_2 = xaBeX64JitCollectIrsLbls(uN, __th_1);
    const __th_3 = xaBeX64JitCollectLbls(initN, __th_2);
    const __th_4 = xaBeX64JitCollectIrsLbls(topN, __th_3);
    return xaBeX64JitCollectLbls(udataN, __th_4);
  })();
  const need = (() => {
    const __th_1 = new Map();
    const __th_2 = xaBeX64JitNeedIrs(uN, localLbls, __th_1);
    const __th_3 = xaBeX64JitNeedLbls(initN, localLbls, __th_2);
    const __th_4 = xaBeX64JitNeedIrs(topN, localLbls, __th_3);
    return xaBeX64JitNeedLbls(udataN, localLbls, __th_4);
  })();
  const extTbl = ((al_len(need) === 0n) ? new Map() : xaBeX64JitExtNeed(symalist, need, new Map()));
  const jc = [localLbls, extTbl, jitvbase];
  const sst0 = xaStreamNew(0n, extTbl);
  const r1 = xaBeX64JitStreamIrs(uN, jc, 0n, new Map(), null, sst0);
  const r2 = xaBeX64JitStreamIrs([initN], jc, nth(1n, r1), nth(2n, r1), nth(3n, r1), nth(0n, r1));
  const r3 = xaBeX64JitStreamIrs(topN, jc, nth(1n, r2), nth(2n, r2), nth(3n, r2), nth(0n, r2));
  const venRev = nth(3n, r3);
  const sst4 = ((venRev === null) ? nth(0n, r3) : xaStreamAddIr(reverse(venRev), jitvbase, nth(0n, r3)));
  return xaStreamFinishJit(sst4, xaBeX64JitRewriteData(udataN, localLbls, extTbl, null), jitvbase);
}

/**
 * Synthesize the JIT unit's `xa_init_program`: frame-sized gs:[504] stack check, sandbox fuel tick, counted frame,
 * symbol/bigint/quote init, the rt_w2s_jit_init_freeze hook (non-sandbox units: a multicore CLI unit's constants go
 * to the perm heap before any top-level form runs), then a call to the post-init top-level function (no standalone
 * const freeze or sandbox-worker skip: those belong to the host binary); returns (cmod . peepholed-ir).
 */
export function xaBeX64JitInitProgramIr(cmod: unknown, topFn: unknown, fnLblMap: unknown): unknown {
  const initregs = [3n, 14n, 15n];
  const ctx0 = makeXaFnctx("", "", null, null, 0n, 0n, null, null, null, null, null, initregs, 0n, null);
  const qmod0 = xaBeX64CmodResetCode(cmod);
  const rq = xaInitQuotesLoop(reverse(xaCmodXcmquos(qmod0)), ctx0, qmod0);
  const qmod1 = tail(rq);
  const quocode = reverse(xaCmodXcmcode(qmod1));
  const smod2 = xaBeX64CmodResetHot(qmod1);
  const objpfx = xaCmodXcmobjpfx(smod2);
  const nslots0 = al_wrap((3n + xaFnctxXfcmaxslot(head(rq))));
  const nslots = (((nslots0 & 1n) === 0n) ? al_wrap((nslots0 + 1n)) : nslots0);
  const sbP = xaCmodSandboxP(smod2);
  const _sbFchk = (
    (al_truthy(sbP) && (nslots > 4096n))
      ? (() => { throw new Error("Sandbox frame size limit exceeded"); })()
      : true
  );
  const sgSt = xaBeX64EmitStackGuard(
    al_wrap((8n * al_wrap((nslots + 4n)))),
    [[[0n, "xa_init_program"]], null, smod2]
  );
  const b0 = nth(0n, sgSt);
  const smod3 = nth(2n, sgSt);
  const b1 = (
    al_truthy(sbP)
      ? xaAsm(b0, movRgs(11n, 328n), subRi(11n, 1n), movGsr(328n, 11n), jcc("l", "rt_sandbox_fuel_err"))
      : b0
  );
  const b2 = xaRtProWith(nslots, 0n, b1);
  const b3 = xaInitSymsBuf(reverse(xaCmodXcmsymord(smod3)), objpfx, b2);
  const b4 = xaInitBigsBuf(reverse(xaCmodXcmbigord(smod3)), objpfx, b3);
  const b5 = xaRevPrepend(quocode, b4);
  const b5f = (al_truthy(sbP) ? b5 : xaAsm(b5, call("rt_w2s_jit_init_freeze")));
  const b6 = ((xaCmodXcmtops(smod3) === null) ? b5f : xaAsm(b5f, call(xaBeX64FnLbl(topFn, fnLblMap))));
  const b7 = xaRtEpiOnto(b6);
  return cons(smod3, xaPeepholeForMod(reverse(b7), smod3));
}

/**
 * Compile AIR-L functions to peepholed x86-64 IR lists one after another (`o2-peep-p`: the AOT O2 peephole used for
 * non-sandbox user code, else the module peephole), threading cmod intern tables; returns (irs . cmod).
 */
export function xaBeX64JitCompileIrsSeq(funcs: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, fastRaP: unknown, checkP: unknown, o2PeepP: unknown, target: unknown, nogcFns: unknown, nhrCtx: unknown, acc: unknown): unknown {
  if ((funcs === null)) {
    return cons(reverse(acc), cmod);
  } else {
    const res = xaBeX64CompileFnWithFactsNhr(head(funcs), fnLblMap, dataMap, cmod, fastRaP, checkP, target, null, nogcFns, nhrCtx);
    if (al_truthy(xaAirErrP(res))) {
      throw new Error(tail(res));
    } else {
      const payload = tail(res);
      const cmod1 = xaBeX64CmodResetHot(nth(1n, payload));
      const ir = nth(0n, payload);
      const opt = (al_truthy(o2PeepP) ? xaPeepholeO2(ir) : xaPeepholeForMod(ir, cmod1));
      return xaBeX64JitCompileIrsSeq(tail(funcs), fnLblMap, dataMap, cmod1, fastRaP, checkP, o2PeepP, target, nogcFns, nhrCtx, cons(opt, acc));
    }
  }
}

/**
 * Label-id span reserved for each parallel JIT codegen chunk (chunk k counts up from `id0 + (k+1) * span`), so worker
 * labels never collide; a chunk that would outgrow it fails closed in `xa-be-x64-jit-par-merge`.
 */
export function xaBeX64JitParSpan(): unknown {
  return 10000000n;
}

/**
 * Worker cmod for one chunk: the fork-time module (its intern maps resolve what earlier code interned) with empty code,
 * cold code, intern order lists, quotes and data, and the chunk's private label-id base.
 */
export function xaBeX64JitParCmod(mod: unknown, baseId: unknown): unknown {
  const v = tail(tail(tail(mod)));
  return cons(
    null,
    cons(
      null,
      cons(
        baseId,
        mapPut(mapPut(mapPut(mapPut(mapPut(v, 7n, null), 9n, null), 11n, null), 12n, null), 13n, null)
      )
    )
  );
}

/**
 * `pmap-vec` worker: compile one contiguous chunk of functions in order, exactly as the sequential loop would from the
 * fork-time module; returns #(irs symord strord bigord quos data cold base-id final-id), the lists holding only
 * what the chunk added (newest first).
 */
export function xaBeX64JitParChunk(task: unknown): unknown {
  const r = xaBeX64JitCompileIrsSeq(al_at(task, 1n), al_at(task, 3n), al_at(task, 4n), al_at(task, 2n), al_at(task, 5n), al_at(task, 6n), al_at(task, 7n), xaAirRaTargetX64(), al_at(task, 8n), al_at(task, 9n), null);
  const cm = tail(r);
  return [
    head(r),
    xaCmodXcmsymord(cm),
    xaCmodXcmstrord(cm),
    xaCmodXcmbigord(cm),
    xaCmodXcmquos(cm),
    xaCmodXcmdata(cm),
    xaCmodXcmcold(cm),
    al_at(task, 0n),
    xaCmodXcmid(cm)
  ];
}

/** Build the contiguous, order-preserving chunk tasks from the chunk lists of `xa-be-x64-jit-par-split`. */
export function xaBeX64JitParTasks(chunks: unknown, k: unknown, id0: unknown, cmod: unknown, fnLblMap: unknown, dataMap: unknown, fastRaP: unknown, checkP: unknown, o2PeepP: unknown, nogcFns: unknown, nhrCtx: unknown, acc: unknown): unknown {
  if ((chunks === null)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const base = al_wrap((id0 + al_wrap((al_wrap((k + 1n)) * xaBeX64JitParSpan()))));
    return xaBeX64JitParTasks(tail(chunks), al_wrap((k + 1n)), id0, cmod, fnLblMap, dataMap, fastRaP, checkP, o2PeepP, nogcFns, nhrCtx, cons(
      [
        base,
        head(chunks),
        xaBeX64JitParCmod(cmod, base),
        fnLblMap,
        dataMap,
        fastRaP,
        checkP,
        o2PeepP,
        nogcFns,
        nhrCtx
      ],
      acc
    ));
  }
}

/** Codegen cost proxy of one AIR-L function: its instruction count plus one per block. */
export function xaBeX64JitFnWeightLoop(blks: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    return xaBeX64JitFnWeightLoop(blks, al_wrap((i + 1n)), n, al_wrap((acc + al_wrap((1n + xaAirVNinsts(xaAirBlkInsts(xaAirVBlkAt(blks, i))))))));
  }
}

/** Weights of `funcs` in order. */
export function xaBeX64JitFnWeights(funcs: unknown, acc: unknown): unknown {
  if ((funcs === null)) {
    return reverse(acc);
  } else {
    const blks = xaAirFnBlocks(head(funcs));
    return xaBeX64JitFnWeights(tail(funcs), cons(xaBeX64JitFnWeightLoop(blks, 0n, xaAirVNblks(blks), 0n), acc));
  }
}

/** Index of the first chunk boundary `j*wt/k` (j <= k) that cumulative weight `c` has not reached. */
export function xaBeX64JitParNextJ(c: unknown, k: unknown, wt: unknown, j: unknown): unknown {
  if (((j < k) && (al_wrap((c * k)) >= al_wrap((j * wt))))) {
    return xaBeX64JitParNextJ(c, k, wt, al_wrap((j + 1n)));
  } else {
    return j;
  }
}

/**
 * Cut `funcs` (weights `ws`, total `wt`) into at most `k` contiguous non-empty chunks of about `wt/k` weight each,
 * closing a chunk once the running weight `c` passes the next boundary; deterministic in the input alone.
 */
export function xaBeX64JitParSplit(funcs: unknown, ws: unknown, k: unknown, wt: unknown, c: unknown, j: unknown, cur: unknown, acc: unknown): unknown {
  if ((funcs === null)) {
    return reverse(((cur === null) ? acc : cons(reverse(cur), acc)));
  } else {
    const c1 = al_wrap((c + head(ws)));
    const cur1 = cons(head(funcs), cur);
    if (((j < k) && (al_wrap((c1 * k)) >= al_wrap((j * wt))))) {
      return xaBeX64JitParSplit(tail(funcs), tail(ws), k, wt, c1, xaBeX64JitParNextJ(c1, k, wt, j), null, cons(reverse(cur1), acc));
    } else {
      return xaBeX64JitParSplit(tail(funcs), tail(ws), k, wt, c1, j, cur1, acc);
    }
  }
}

/** Sum of a weight list. */
export function xaBeX64JitSum(ws: unknown, acc: unknown): unknown {
  if ((ws === null)) {
    return acc;
  } else {
    return xaBeX64JitSum(tail(ws), al_wrap((acc + head(ws))));
  }
}

/**
 * Fold one chunk's new intern entries (`fwd`, oldest first) into the module table `tbl` and order list `mord`: a key
 * that an earlier chunk already interned keeps the module's id, and the chunk's label (`pfx` + id) for it is mapped to
 * the module label in `ren`, exactly the dedup a sequential compile performs; returns (tbl mord ren).
 */
export function xaBeX64JitParMergeOrd(fwd: unknown, pfx: unknown, mod: unknown, tbl: unknown, mord: unknown, ren: unknown): unknown {
  if ((fwd === null)) {
    return [tbl, mord, ren];
  } else {
    const it = head(fwd);
    const hit = xaSbGetVal(tail(it), tbl);
    if ((hit === null)) {
      return xaBeX64JitParMergeOrd(tail(fwd), pfx, mod, xaSbPut(tail(it), head(it), tbl), cons(it, mord), ren);
    } else {
      return xaBeX64JitParMergeOrd(tail(fwd), pfx, mod, tbl, mord, mapPut(ren, xaObjSym(pfx, head(it), mod), xaObjSym(pfx, hit, mod)));
    }
  }
}

/**
 * The renamed label operand of one IR instruction (label-bearing opcodes as in `xa-be-x64-jit-need-lbls`, symbolic or
 * numeric), or nil when it carries no label from `ren`.
 */
export function xaBeX64JitParRenLbl(ins: unknown, ren: unknown): unknown {
  const op = (numberp(head(ins)) ? head(ins) : xaOpId(head(ins)));
  switch (op) {
    case 7n:
    case 8n:
    case 9n:
    case 17n:
    case 47n:
    {
      return (ren.get(nth(1n, ins)) ?? null);
    }
    case 5n:
    case 6n:
    case 15n:
    case 16n:
    {
      return (ren.get(nth(2n, ins)) ?? null);
    }
    default:
    {
      return null;
    }
  }
}

/** True when some instruction of `insts` references a label renamed in `ren`. */
export function xaBeX64JitParRenHitP(insts: unknown, ren: unknown): unknown {
  if ((insts === null)) {
    return null;
  } else if ((xaBeX64JitParRenLbl(head(insts), ren) === null)) {
    return xaBeX64JitParRenHitP(tail(insts), ren);
  } else {
    return true;
  }
}

/** Rewrite the label operands of `insts` through `ren` (renamed instructions come out in numeric-opcode form). */
export function xaBeX64JitParRenInsts(insts: unknown, ren: unknown, acc: unknown): unknown {
  if ((insts === null)) {
    return reverse(acc);
  } else {
    const ins = head(insts);
    const nl = xaBeX64JitParRenLbl(ins, ren);
    const op = (numberp(head(ins)) ? head(ins) : xaOpId(head(ins)));
    return xaBeX64JitParRenInsts(tail(insts), ren, cons(
      ((nl === null) ? ins : (al_truthy((() => {
        switch (op) {
          case 7n:
          case 8n:
          case 9n:
          case 17n:
          case 47n:
          {
            return true;
          }
          default:
          {
            return null;
          }
        }
      })()) ? cons(op, cons(nl, tail(tail(ins)))) : cons(op, cons(nth(1n, ins), cons(nl, tail(tail(tail(ins)))))))),
      acc
    ));
  }
}

/** Apply `ren` to each function IR of a chunk, copying only the IRs that reference a renamed label. */
export function xaBeX64JitParRenIrs(irs: unknown, ren: unknown, acc: unknown): unknown {
  if ((irs === null)) {
    return reverse(acc);
  } else {
    return xaBeX64JitParRenIrs(tail(irs), ren, cons(
      (
        al_truthy(xaBeX64JitParRenHitP(head(irs), ren))
          ? xaBeX64JitParRenInsts(head(irs), ren, null)
          : head(irs)
      ),
      acc
    ));
  }
}

/**
 * Merge chunk results in chunk order into the fork-time module `mod`: intern entries are deduplicated and renamed as
 * above, quotes, data and cold code are prepended chunk by chunk, so the module and every IR match what the
 * sequential loop produces up to label names; returns (irs . cmod) with the id counter past every chunk's span.
 */
export function xaBeX64JitParMerge(resVec: unknown, idx: unknown, mod: unknown, syms: unknown, symord: unknown, strs: unknown, strord: unknown, bigs: unknown, bigord: unknown, quos: unknown, data: unknown, cold: unknown, irsRev: unknown): unknown {
  if ((idx >= al_len(resVec))) {
    const v = tail(tail(tail(mod)));
    return cons(
      reverse(irsRev),
      cons(
        null,
        cons(
          cold,
          cons(
            al_wrap((xaCmodXcmid(mod) + al_wrap((al_wrap((idx + 1n)) * xaBeX64JitParSpan())))),
            mapPut(mapPut(mapPut(mapPut(mapPut(mapPut(mapPut(mapPut(v, 6n, syms), 7n, symord), 8n, strs), 9n, strord), 10n, bigs), 11n, bigord), 12n, quos), 13n, data)
          )
        )
      )
    );
  } else {
    const res = al_at(resVec, idx);
    if ((al_at(res, 8n) >= al_wrap((al_at(res, 7n) + xaBeX64JitParSpan())))) {
      throw new Error("x86-64 JIT parallel codegen: chunk label-id span exhausted");
    } else {
      const ms = xaBeX64JitParMergeOrd(reverse(al_at(res, 1n)), "xsym_", mod, syms, symord, new Map());
      const mt = xaBeX64JitParMergeOrd(reverse(al_at(res, 2n)), "xstr_", mod, strs, strord, nth(2n, ms));
      const mb = xaBeX64JitParMergeOrd(reverse(al_at(res, 3n)), "xbig_", mod, bigs, bigord, nth(2n, mt));
      const ren = nth(2n, mb);
      const dupP = al_bool((al_len(ren) > 0n));
      const cirs = (al_truthy(dupP) ? xaBeX64JitParRenIrs(al_at(res, 0n), ren, null) : al_at(res, 0n));
      const cdata = (al_truthy(dupP) ? xaBeX64JitParRenInsts(al_at(res, 5n), ren, null) : al_at(res, 5n));
      return xaBeX64JitParMerge(resVec, al_wrap((idx + 1n)), mod, nth(0n, ms), nth(1n, ms), nth(0n, mt), nth(1n, mt), nth(0n, mb), nth(1n, mb), xaAppendFast(al_at(res, 4n), quos), xaAppendFast(cdata, data), xaAppendFast(al_at(res, 6n), cold), xaRevPrepend(cirs, irsRev));
    }
  }
}

/**
 * Compile `n` (>= the parallel threshold) non-sandbox functions as up to `k` weight-balanced contiguous chunks over
 * `pmap-vec` (the pool claims chunks dynamically; the runtime runs them inline inside an `xa-jit-call`, a sandbox or a
 * non-main thread), then merge them deterministically. Quoted data labels are registered on the parent module first,
 * so chunks never build a second quote object for a label another chunk also references.
 */
export function xaBeX64JitParCompileIrs(funcs: unknown, n: unknown, fnLblMap: unknown, dataMap: unknown, cmod0: unknown, fastRaP: unknown, checkP: unknown, o2PeepP: unknown): unknown {
  const cmod = xaCmodPreregQuoteDm(dataMap, cmod0);
  const ws = xaBeX64JitFnWeights(funcs, null);
  const k = xaBeX64JitParNchunks(n);
  const chunks = xaBeX64JitParSplit(funcs, ws, k, xaBeX64JitSum(ws, 0n), 0n, 1n, null, null);
  const tasks = xaBeX64JitParTasks(chunks, 0n, xaCmodXcmid(cmod), cmod, fnLblMap, dataMap, fastRaP, checkP, o2PeepP, xaBeX64ComputeNogcFns(funcs), xaBeX64MkNhrCtx(funcs, xaAirRaTargetX64()), null);
  const resVec = pmapVec(xaBeX64JitParChunk, tasks);
  return xaBeX64JitParMerge(resVec, 0n, cmod, xaCmodXcmsyms(cmod), xaCmodXcmsymord(cmod), xaCmodXcmstrs(cmod), xaCmodXcmstrord(cmod), xaCmodXcmbigs(cmod), xaCmodXcmbigord(cmod), xaCmodXcmquos(cmod), xaCmodXcmdata(cmod), xaCmodXcmcold(cmod), null);
}

/** Chunk count for `n` functions: about three functions per chunk, between 8 and 24, so the 8-thread pool can balance. */
export function xaBeX64JitParNchunks(n: unknown): unknown {
  const k = al_wrap(al_div(n, 3n));
  if ((k < 8n)) {
    return 8n;
  } else if ((k > 24n)) {
    return 24n;
  } else {
    return k;
  }
}

/**
 * Compile AIR-L functions to peepholed x86-64 IR lists, returning (irs . cmod). From 24 functions, non-sandbox units
 * fan out over parallel chunk workers whose deterministic merge yields the sequential loop's IRs and module tables up
 * to label names (so the linked package bytes are identical); sandbox units and smaller lists stay sequential.
 */
export function xaBeX64JitCompileIrs(funcs: unknown, fnLblMap: unknown, dataMap: unknown, cmod: unknown, fastRaP: unknown, checkP: unknown, o2PeepP: unknown, target: unknown, acc: unknown): unknown {
  const n = (((acc === null) && (xaCmodSandboxP(cmod) === null)) ? xaListLen(funcs) : 0n);
  if ((n >= 24n)) {
    return xaBeX64JitParCompileIrs(funcs, n, fnLblMap, dataMap, cmod, fastRaP, checkP, o2PeepP);
  } else {
    return xaBeX64JitCompileIrsSeq(funcs, fnLblMap, dataMap, cmod, fastRaP, checkP, o2PeepP, target, xaBeX64ComputeNogcFns(funcs), xaBeX64MkNhrCtx(funcs, target), acc);
  }
}

/**
 * Lower a prepared cmod through AIR (full H/L optimization, or verify-only with fast RA and post-RA checks for
 * sandboxes) to x86-64 and link a W^X JIT package; the top-level function and its lifted lambdas are split past
 * `xa_init_program` exactly like the AOT layout so top-level quotes and backtraces behave identically.
 */
export function xaBeX64CompileJitFromCmod(cmod0: unknown, symalist: unknown, jitvbase: unknown): unknown {
  const topFn = xaAirPickTopFn(xaCmodXcmfuns(cmod0), 0n);
  const fnLblMap0 = xaAirBuildFnLblMap(cmod0, topFn);
  const lr = xaAirLLowerModCmodOpts(cmod0, topFn, ["jit", true, null]);
  const hmod = (al_truthy(xaAirErrP(lr)) ? (() => { throw new Error(tail(lr)); })() : tail(lr));
  const dataMap = xaAirBuildDataMapLoop(xaAirModData(hmod), new Map());
  const sb = al_bool((!(xaCmodSandboxP(cmod0) === null)));
  const lmod = (al_truthy(sb) ? xaAirOptVerifyHmod(true, hmod) : xaAirOptCompileHmod(null, hmod));
  const lfuncs = xaAirModFuncs(lmod);
  const fnLblMap = xaAirRegLiftedLamsLoop(lfuncs, fnLblMap0, 0n);
  const cmod0b = xaAirEmitLamClos(lfuncs, fnLblMap, topFn, cmod0);
  const target = xaAirRaTargetX64();
  const fSp = xaAirSplitTopFn(lfuncs, topFn, xaCmodXcmfuns(cmod0b), null, null);
  const upr = xaBeX64JitCompileIrs(head(fSp), fnLblMap, dataMap, cmod0b, sb, sb, al_bool((!al_truthy(sb))), target, null);
  const tpr = xaBeX64JitCompileIrs(tail(fSp), fnLblMap, dataMap, tail(upr), sb, sb, null, target, null);
  const ipr = xaBeX64JitInitProgramIr(tail(tpr), topFn, fnLblMap);
  return xaBeX64EmitJit(head(upr), tail(ipr), head(tpr), xaBuildUserData(head(ipr)), symalist, jitvbase);
}

/**
 * Run the x86-64 JIT front end over raw Alien forms on the whole program (user macros, std prelude, scan, &rest
 * lowering, export uniqueness, function caps, uniqueness, shake, fixparams and type inference), so every checked
 * error is raised before any codegen; returns `(cmod . uforms)` with the user-macro-expanded forms.
 */
/** @caps (!jit !io !try) */
export function xaBeX64JitFrontend(forms: unknown): unknown {
  const upm = xaExpandUserMacrosPm(forms, null, null);
  const uforms = head(upm);
  const mforms = xaModLocalizeGenPrivs(
    xaPrepFormsWith(uforms, al_or(xaFormsUseStdP([uforms]), () => xaAirRestApplyPlpP(uforms))),
    tail(upm)
  );
  const noTc = xaCliNoTypecheckP();
  const strictTc = xaCliStrictTypesP();
  const mod0a = xaCmodNew();
  const mod0 = (
    (al_truthy(noTc) || al_truthy(strictTc))
      ? xaCmodSetO2(mod0a, [null, null, null, xaCflagsWithTc(null, noTc, strictTc)])
      : mod0a
  );
  const mod1r = xaScanTopLoopPre(mforms, mod0);
  const _ffi = xaFfiValidateMod(mod1r);
  const mod1 = xaRstlLowerCmod(mod1r);
  const mod1s = xaShakeMod(xaCheckUniqueMod(xaCheckFnCapsMod(xaCheckJitExportUniq(mod1), null)), null);
  const mod1f = xaInferFixparams(mod1s);
  const mod1ty = xaInferTypesMod(mod1f);
  return cons(mod1ty, uforms);
}

/**
 * Compile raw Alien forms (user macros, std prelude, scan, shake, fixparam and type inference) into an x86-64
 * AIR W^X JIT package linked against the host runtime symbols in `symalist`.
 */
/** @caps (!jit !io !try) */
export function xaBeX64CompileJit(forms: unknown, symalist: unknown, jitvbase: unknown): unknown {
  return xaBeX64CompileJitFromCmod(head(xaBeX64JitFrontend(forms)), symalist, jitvbase);
}

/**
 * Hardened sandbox front end (AST shape/cost budget, purity, no defmacro, no std redefinition, static caps) that
 * compiles untrusted forms into a fuel-ticked x86-64 AIR W^X JIT package. Macros expand once, under the node
 * budget, and the scan takes that output as is: a second expansion would rerun trait Pass A over its own
 * `__xat_` helpers and reject them. The defmacro expander's scratch unit compiles only the functions its walker and
 * user macros reach (`xa-umac-scratch-shake`), and when its helpers shadow builtins its generated code calls them by
 * their `__xa_b_` aliases (`xa-umac-shield-forms`).
 */
/** @caps !io */
export function xaBeX64CompileJitSandbox(forms0: unknown, symalist: unknown, jitvbase: unknown, caps: unknown): unknown {
  const forms = xaNormVecLits(forms0);
  const mscratch = xaMacroScratchCapsP(caps);
  const _dchk = (al_truthy(mscratch) ? true : xaSbxCheckDepth(forms));
  const _chk = xaCheckNoInternalOps(forms);
  const _pchk = xaCheckPureSyntax(forms);
  const _sbok = (al_truthy(mscratch) ? true : xaSbValidateAst(forms));
  const _nchk = xaModChkNestedModimp(forms);
  const mforms = (al_truthy(xaModHasFormsP(forms)) ? xaExpandModules(forms) : forms);
  const _nomac = (
    al_truthy(xaUmacHasDefmacroP(mforms))
      ? (() => { throw new Error("defmacro is not supported inside xa-jit-sandbox; pre-expand macros first"); })()
      : true
  );
  const expanded = xaExpandMacrosLim(mforms, (al_truthy(mscratch) ? 0n : 20000n));
  const _dchk2 = (al_truthy(mscratch) ? true : xaSbxCheckDepth(expanded));
  const _nstd = xaSbCheckNoStdRedef(expanded);
  const snames = xaPrepShadowNames(expanded, null);
  const uforms = ((al_truthy(mscratch) && (!(snames === null))) ? xaUmacShieldForms(expanded, snames) : expanded);
  const stdforms = xaPrepStdFormsSn(snames);
  const pforms = xaAppendFast(stdforms, uforms);
  const cspec = xaSandboxCapsSpec(caps);
  const cf = xaCflagsWithTc([null, cspec, true], xaCliNoTypecheckDirectP(), xaCliStrictTypesDirectP());
  const mod0a = xaCmodNew();
  const mod0 = xaBeX64CmodSetPureO2(mod0a, [null, null, null, cf]);
  const mod1 = xaRstlLowerCmod(xaScanTopLoopPre(pforms, mod0));
  const mod1u = xaCheckUniqueMod(xaCheckFnCapsMod(xaCheckJitExportUniq(mod1), true));
  const mod1s = (al_truthy(mscratch) ? xaUmacScratchShake(mod1u, uforms, stdforms) : xaShakeMod(mod1u, null));
  const mod1c = xaCheckCapsMod(xaCheckFnCapsMod(mod1s, true));
  const mod1f = xaInferFixparams(mod1c);
  const mod1ty = xaInferTypesMod(mod1f);
  return xaBeX64CompileJitFromCmod(mod1ty, symalist, jitvbase);
}

/**
 * Strictly audited x86-64 pure XMM-to-memory store opcodes (`movsd`/`movupd`/`movss [base+disp], xmm`)
 * proven against `xa-enc-pfx-xmem-raw` to never write any GPR (`r11`, `b`, `i`) or alter control flow.
 */
// local
function xaBeX64Lea11SafeOpP(op: unknown): unknown {
  switch (op) {
    case 96n:
    case 98n:
    case 115n:
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** Eliminate back-to-back identical `(148 11 b i sc d)` (`lea r11, [b + i*2^sc + d]`) across non-GPR stores/FP ops. */
// local
function xaBeX64DedupLea11Loop(xs: unknown, cur: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((op === 148n) &&
      (xaListLen(ins) >= 4n) &&
      (nth(1n, ins) === 11n) &&
      (!(nth(2n, ins) === 11n)) &&
      (!(nth(3n, ins) === 11n)))) {
      if (al_equal(ins, cur)) {
        return xaBeX64DedupLea11Loop(tail(xs), cur, acc);
      } else {
        return xaBeX64DedupLea11Loop(tail(xs), ins, cons(ins, acc));
      }
    } else if (((!(cur === null)) && al_truthy(xaBeX64Lea11SafeOpP(op)))) {
      return xaBeX64DedupLea11Loop(tail(xs), cur, cons(ins, acc));
    } else {
      return xaBeX64DedupLea11Loop(tail(xs), null, cons(ins, acc));
    }
  }
}

/** Drop redundant duplicate `lea r11, [base + idx*sc + disp]` instructions emitted across consecutive scalar FP stores. */
export function xaBeX64DedupLeaR11(ir: unknown): unknown {
  if (pairp(ir)) {
    return xaBeX64DedupLea11Loop(ir, null, null);
  } else {
    return ir;
  }
}

/** Build a map from each local label `(0 lbl)` to its instruction-list tail in `xs`. */
// local
function xaBeX64LblTailMap(xs: unknown, m: unknown): unknown {
  if ((xs === null)) {
    return m;
  } else {
    const ins = head(xs);
    return xaBeX64LblTailMap(tail(xs), ((head(ins) === 0n) ? mapPut(m, nth(1n, ins), tail(xs)) : m));
  }
}

/**
 * Walk worklist `wl` of acyclic instruction tails confirming `r11` (bit 11 = 2048) is killed before any read on every path.
 * Uses `'done` for cleanly terminated paths; falling off end-of-IR (`(null cur)`) fails closed (`nil`).
 */
// local
function xaBeX64R11DeadWl(cur: unknown, wl: unknown, lblM: unknown, defs: unknown, seen: unknown, budget: bigint): unknown {
  if ((budget <= 0n)) {
    return null;
  } else if (al_eq(cur, sym("done"))) {
    if ((wl === null)) {
      return true;
    } else {
      return xaBeX64R11DeadWl(head(wl), tail(wl), lblM, defs, seen, al_wrap((budget - 1n)));
    }
  } else if ((cur === null)) {
    return null;
  } else {
    const ins = head(cur);
    const op = head(ins);
    const b1 = al_wrap((budget - 1n));
    if ((op === 0n)) {
      const lbl = nth(1n, ins);
      if (seen.has(lbl)) {
        return xaBeX64R11DeadWl(sym("done"), wl, lblM, defs, seen, b1);
      } else {
        return xaBeX64R11DeadWl(tail(cur), wl, lblM, defs, mapPut(seen, lbl, true), b1);
      }
    } else if ((op === 21n)) {
      return xaBeX64R11DeadWl(sym("done"), wl, lblM, defs, seen, b1);
    } else if (((op === 7n) || (op === 8n))) {
      const tgt = nth(1n, ins);
      if (lblM.has(tgt)) {
        if (seen.has(tgt)) {
          return xaBeX64R11DeadWl(sym("done"), wl, lblM, defs, seen, b1);
        } else {
          return xaBeX64R11DeadWl((lblM.get(tgt) ?? null), wl, lblM, defs, mapPut(seen, tgt, true), b1);
        }
      } else if (al_truthy(xaBeX64R11ExtClobberP(tgt, defs))) {
        return xaBeX64R11DeadWl(sym("done"), wl, lblM, defs, seen, b1);
      } else {
        return null;
      }
    } else if (((op === 5n) || (op === 6n))) {
      const tgt = nth(2n, ins);
      if (lblM.has(tgt)) {
        const wl1 = (seen.has(tgt) ? wl : cons((lblM.get(tgt) ?? null), wl));
        const s1 = (seen.has(tgt) ? seen : mapPut(seen, tgt, true));
        return xaBeX64R11DeadWl(tail(cur), wl1, lblM, defs, s1, b1);
      } else if (al_truthy(xaBeX64R11ExtClobberP(tgt, defs))) {
        return xaBeX64R11DeadWl(tail(cur), wl, lblM, defs, seen, b1);
      } else {
        return null;
      }
    } else if ((op === 9n)) {
      if (al_truthy(xaBeX64R11ExtClobberP(nth(1n, ins), defs))) {
        return xaBeX64R11DeadWl(sym("done"), wl, lblM, defs, seen, b1);
      } else {
        return null;
      }
    } else if (((op === 78n) || (op === 139n))) {
      if ((nth(2n, ins) === 11n)) {
        return null;
      } else {
        return xaBeX64R11DeadWl(tail(cur), wl, lblM, defs, seen, b1);
      }
    } else {
      const u = xaBeX64LvStep(ins, 0n, null, null, null, 61759n);
      const a = xaBeX64LvStep(ins, 131071n, null, null, null, 61759n);
      if ((!((u & 2048n) === 0n))) {
        return null;
      } else if (((a & 2048n) === 0n)) {
        return xaBeX64R11DeadWl(sym("done"), wl, lblM, defs, seen, b1);
      } else {
        return xaBeX64R11DeadWl(tail(cur), wl, lblM, defs, seen, b1);
      }
    }
  }
}

/** True when `r11` is provably dead on every path forward from `xs` in acyclic function IR `ir` (fails closed). */
export function xaBeX64R11DeadCfgP(xs: unknown, lblM: unknown, defs: unknown): unknown {
  return xaBeX64R11DeadWl(xs, null, lblM, defs, new Map(), 96n);
}

/** Build local label-to-tail lookup map for `xa-be-x64-r11-dead-cfg-p`. */
export function xaBeX64TcOvfLblTails(ir: unknown): unknown {
  return xaBeX64LblTailMap(ir, new Map());
}

/**
 * Reorder `emit-ord` so any hot tiny (<= 5 insts, 0-param, pred-cnt <= 2, non-cold) loop-latch target `F` of a
 * hot `br` block `b` (or a 2-hop chain `b -> g -> F` where `g` is a 1-inst pure guard) falls straight through after `b`.
 */
// local
function xaBeX64R3LatchInstsOk(iv: readonly unknown[], i: bigint, n: bigint): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const op = al_str(xaAirInstOp(al_vec_ref(iv, i)));
    if ((al_equal(op, "l.add") ||
      al_equal(op, "l.sub") ||
      al_equal(op, "l.loadx") ||
      al_equal(op, "l.storex") ||
      al_equal(op, "l.trunc") ||
      al_equal(op, "l.sext") ||
      al_equal(op, "l.zext") ||
      al_equal(op, "l.shl") ||
      al_equal(op, "l.fix.word"))) {
      return xaBeX64R3LatchInstsOk(iv, al_wrap((i + 1n)), n);
    } else {
      return null;
    }
  }
}

// local
function xaBeX64R3TinyLatchP(blk: unknown, blks: unknown, blkidx: unknown): unknown {
  const tm = xaAirBlkTerm(blk);
  const at = xaAirBlkAttrs(blk);
  const iv = xaAirBlkInsts(blk);
  return (
    (xaAirBlkParams(blk) === null)
      ? (
        (al_len(iv) <= 5n)
          ? (
            al_truthy(xaBeX64R3LatchInstsOk(iv, 0n, al_len(iv)))
              ? (
                (!(al_truthy(xaAirVHasAttrP(at, "cold"))))
                  ? (
                    (!(al_truthy(xaAirVHasAttrP(at, "handler"))))
                      ? (
                        (!(al_truthy(xaAirVHasAttrP(at, "loop-header"))))
                          ? (
                            (!(tm === null))
                              ? (
                                al_equal(al_str(xaAirTermOp(tm)), "jump")
                                  ? (() => {
                                    const as = xaAirTermArgs(tm);
                                    const tid = (
                                      (pairp(as) && al_eq(xaAirVOpTag(head(as)), sym("blk-ref")))
                                        ? (blkidx.get(al_str(xaAirVOpArg1(head(as)))) ?? null)
                                        : null
                                    );
                                    return ((!(tid === null)) ? xaAirVHasAttrP(xaAirBlkAttrs(al_vec_ref(blks, tid)), "loop-header") : null);
                                  })()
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

// local
function xaBeX64R4GuardCmpP(op: string): unknown {
  return (
    al_equal(op, "l.ule") ||
    (
      al_equal(op, "l.ult") ||
      (
        al_equal(op, "l.uge") ||
        (
          al_equal(op, "l.ugt") ||
          (
            al_equal(op, "l.le") ||
            (
              al_equal(op, "l.lt") ||
              (
                al_equal(op, "l.ge") ||
                (al_equal(op, "l.gt") || (al_equal(op, "l.eq") || al_equal(op, "l.ne")))
              )
            )
          )
        )
      )
    )
  );
}

/** If non-cold 0-param single-pred block `gid` holds <= 1 pure cmp inst ending in `br` to a tiny latch `L`, return `L` else nil. */
// local
function xaBeX64R4FastGuardLatch(gid: bigint, b: bigint, blks: unknown, blkidx: unknown, predCnt: unknown): unknown {
  if (((gid <= 0n) || (gid === b) || (!(al_equal((predCnt.get(gid) ?? null), 1n))))) {
    return null;
  } else {
    const gblk = al_vec_ref(blks, gid);
    const gt = xaAirBlkTerm(gblk);
    const gat = xaAirBlkAttrs(gblk);
    const giv = xaAirBlkInsts(gblk);
    if ((pairp(xaAirBlkParams(gblk)) ||
      (al_len(giv) > 1n) ||
      ((al_len(giv) === 1n) &&
        (!(al_truthy(xaBeX64R4GuardCmpP(al_str(xaAirInstOp(al_vec_ref(giv, 0n)))))))) ||
      al_truthy(xaAirVHasAttrP(gat, "cold")) ||
      al_truthy(xaAirVHasAttrP(gat, "handler")) ||
      al_truthy(xaAirVHasAttrP(gat, "loop-header")) ||
      (gt === null) ||
      (!(al_equal(al_str(xaAirTermOp(gt)), "br"))))) {
      return null;
    } else {
      const tas = xaAirTermArgs(gt);
      const t2 = (
        ((xaListLen(tas) >= 3n) && al_eq(xaAirVOpTag(nth(1n, tas)), sym("blk-ref")))
          ? (blkidx.get(al_str(xaAirVOpArg1(nth(1n, tas)))) ?? null)
          : null
      );
      const f2 = (
        ((xaListLen(tas) >= 3n) && al_eq(xaAirVOpTag(nth(2n, tas)), sym("blk-ref")))
          ? (blkidx.get(al_str(xaAirVOpArg1(nth(2n, tas)))) ?? null)
          : null
      );
      const t2Ok = (
        (!(t2 === null))
          ? (
            (t2 > 0n)
              ? (
                (!(t2 === b))
                  ? (
                    (!(t2 === gid))
                      ? (
                        al_truthy((() => {
                          const pc = (predCnt.get(t2) ?? null);
                          return (al_bool((!(pc === null))) && al_bool((pc <= 2n)));
                        })())
                          ? xaBeX64R3TinyLatchP(al_vec_ref(blks, t2), blks, blkidx)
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
      const f2Ok = (
        (!(f2 === null))
          ? (
            (f2 > 0n)
              ? (
                (!(f2 === b))
                  ? (
                    (!(f2 === gid))
                      ? (
                        al_truthy((() => {
                          const pc = (predCnt.get(f2) ?? null);
                          return (al_bool((!(pc === null))) && al_bool((pc <= 2n)));
                        })())
                          ? xaBeX64R3TinyLatchP(al_vec_ref(blks, f2), blks, blkidx)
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
      if ((al_truthy(t2Ok) && (!al_truthy(f2Ok)))) {
        return t2;
      } else if ((al_truthy(f2Ok) && (!al_truthy(t2Ok)))) {
        return f2;
      } else {
        return null;
      }
    }
  }
}

export function xaBeX64R3DropId(ord: unknown, mv: bigint, acc: unknown): unknown {
  if ((ord === null)) {
    return reverse(acc);
  } else if ((head(ord) === mv)) {
    return xaBeX64R3DropId(tail(ord), mv, acc);
  } else {
    return xaBeX64R3DropId(tail(ord), mv, cons(head(ord), acc));
  }
}

// local
function xaBeX64R3InsAfter(ord: unknown, aft: bigint, mv: bigint, acc: unknown): unknown {
  if ((ord === null)) {
    return reverse(acc);
  } else if ((head(ord) === aft)) {
    return xaBeX64R3InsAfter(tail(ord), aft, mv, cons(mv, cons(head(ord), acc)));
  } else {
    return xaBeX64R3InsAfter(tail(ord), aft, mv, cons(head(ord), acc));
  }
}

// local
function xaBeX64R3LatchFind(ord: unknown, blks: unknown, blkidx: unknown, predCnt: unknown): unknown {
  if (((ord === null) || (tail(ord) === null))) {
    return null;
  } else {
    const b = head(ord);
    const nx = head(tail(ord));
    const blk = al_vec_ref(blks, b);
    const tm = xaAirBlkTerm(blk);
    if (((tm === null) ||
      (!(al_equal(al_str(xaAirTermOp(tm)), "br"))) ||
      al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "cold")))) {
      return xaBeX64R3LatchFind(tail(ord), blks, blkidx, predCnt);
    } else {
      const tas = xaAirTermArgs(tm);
      const tid = (
        ((xaListLen(tas) >= 3n) && al_eq(xaAirVOpTag(nth(1n, tas)), sym("blk-ref")))
          ? (blkidx.get(al_str(xaAirVOpArg1(nth(1n, tas)))) ?? null)
          : null
      );
      const fid = (
        ((xaListLen(tas) >= 3n) && al_eq(xaAirVOpTag(nth(2n, tas)), sym("blk-ref")))
          ? (blkidx.get(al_str(xaAirVOpArg1(nth(2n, tas)))) ?? null)
          : null
      );
      const ft = (
        (!(fid === null))
          ? (
            (fid > 0n)
              ? (
                (!(fid === nx))
                  ? (
                    al_truthy((() => {
                      const pc = (predCnt.get(fid) ?? null);
                      return (al_bool((!(pc === null))) && al_bool((pc <= 2n)));
                    })())
                      ? xaBeX64R3TinyLatchP(al_vec_ref(blks, fid), blks, blkidx)
                      : null
                  )
                  : null
              )
              : null
          )
          : null
      );
      const tt = (
        (!(tid === null))
          ? (
            (tid > 0n)
              ? (
                (!(tid === nx))
                  ? (
                    al_truthy((() => {
                      const pc = (predCnt.get(tid) ?? null);
                      return (al_bool((!(pc === null))) && al_bool((pc <= 2n)));
                    })())
                      ? xaBeX64R3TinyLatchP(al_vec_ref(blks, tid), blks, blkidx)
                      : null
                  )
                  : null
              )
              : null
          )
          : null
      );
      const tg = (
        (al_truthy(ft) || al_truthy(tt) || (tid === null))
          ? null
          : xaBeX64R4FastGuardLatch(tid, b, blks, blkidx, predCnt)
      );
      const fg = (
        (al_truthy(ft) || al_truthy(tt) || (!(tg === null)) || (fid === null))
          ? null
          : xaBeX64R4FastGuardLatch(fid, b, blks, blkidx, predCnt)
      );
      if ((al_truthy(ft) && (!al_truthy(tt)))) {
        return [b, fid];
      } else if ((al_truthy(tt) && (!al_truthy(ft)))) {
        return [b, tid];
      } else if ((!(tg === null))) {
        return [b, tid, tg];
      } else if ((!(fg === null))) {
        return [b, fid, fg];
      } else {
        return xaBeX64R3LatchFind(tail(ord), blks, blkidx, predCnt);
      }
    }
  }
}

/** Returns `'yes` if reachable subgraph calls `fname`, `'no` if exhausted without calling `fname`, `'unk` on fuel limit. */
// local
function xaBeX64R4HasSelfCallP(wl: unknown, blks: unknown, bi: unknown, fname: unknown, seen: unknown, fuel: bigint): unknown {
  if ((wl === null)) {
    return sym("no");
  } else if ((fuel <= 0n)) {
    return sym("unk");
  } else if (seen.has(head(wl))) {
    return xaBeX64R4HasSelfCallP(tail(wl), blks, bi, fname, seen, fuel);
  } else {
    const b = head(wl);
    const blk = al_vec_ref(blks, b);
    const iv = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    if (al_truthy(xaBeX64R4IvCallsFn(iv, 0n, al_len(iv), fname))) {
      return sym("yes");
    } else {
      const tgs = ((tm === null) ? null : xaAirR2eqTargs(xaAirTermArgs(tm), bi, null));
      return xaBeX64R4HasSelfCallP(xaRevPrepend(tgs, tail(wl)), blks, bi, fname, mapPut(seen, b, true), al_wrap((fuel - 1n)));
    }
  }
}

// local
function xaBeX64R4IvCallsFn(iv: readonly unknown[], i: bigint, n: bigint, fname: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_vec_ref(iv, i);
    const as = xaAirInstArgs(ins);
    if ((al_equal(al_str(xaAirInstOp(ins)), "call") &&
      pairp(as) &&
      al_eq(xaAirVOpTag(head(as)), sym("imm-sym")) &&
      al_equal(al_str(xaAirVOpArg1(head(as))), fname))) {
      return true;
    } else {
      return xaBeX64R4IvCallsFn(iv, al_wrap((i + 1n)), n, fname);
    }
  }
}

// local
function xaBeX64R4ReachBlks(wl: unknown, blks: unknown, bi: unknown, seen: unknown, fuel: bigint): unknown {
  if (((wl === null) || (fuel <= 0n))) {
    return seen;
  } else if (seen.has(head(wl))) {
    return xaBeX64R4ReachBlks(tail(wl), blks, bi, seen, fuel);
  } else {
    const b = head(wl);
    const tm = xaAirBlkTerm(al_vec_ref(blks, b));
    const tgs = ((tm === null) ? null : xaAirR2eqTargs(xaAirTermArgs(tm), bi, null));
    return xaBeX64R4ReachBlks(xaRevPrepend(tgs, tail(wl)), blks, bi, mapPut(seen, b, true), al_wrap((fuel - 1n)));
  }
}

// local
function xaBeX64R4PartOrd(ord: unknown, lset: unknown, keepA: unknown, tailA: unknown): unknown {
  if ((ord === null)) {
    return xaAppendFast(reverse(keepA), reverse(tailA));
  } else {
    const b = head(ord);
    if (lset.has(b)) {
      return xaBeX64R4PartOrd(tail(ord), lset, keepA, cons(b, tailA));
    } else {
      return xaBeX64R4PartOrd(tail(ord), lset, cons(b, keepA), tailA);
    }
  }
}

// local
function xaBeX64R4SetDiff(ks: unknown, rset: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    return xaBeX64R4SetDiff(tail(ks), rset, (rset.has(head(ks)) ? acc : mapPut(acc, head(ks), true)));
  }
}

// local
function xaBeX64R4EntryRecFallthrough(ord: unknown, blks: unknown, airFn: unknown, bi: unknown): unknown {
  if (((ord === null) || (tail(ord) === null) || (!(head(ord) === 0n)))) {
    return ord;
  } else {
    const b0 = al_vec_ref(blks, 0n);
    const tm = xaAirBlkTerm(b0);
    const nx = head(tail(ord));
    if (((tm === null) || (!(al_equal(al_str(xaAirTermOp(tm)), "br"))))) {
      return ord;
    } else {
      const tas = xaAirTermArgs(tm);
      const tid = (
        ((xaListLen(tas) >= 3n) && al_eq(xaAirVOpTag(nth(1n, tas)), sym("blk-ref")))
          ? (bi.get(al_str(xaAirVOpArg1(nth(1n, tas)))) ?? null)
          : null
      );
      const fid = (
        ((xaListLen(tas) >= 3n) && al_eq(xaAirVOpTag(nth(2n, tas)), sym("blk-ref")))
          ? (bi.get(al_str(xaAirVOpArg1(nth(2n, tas)))) ?? null)
          : null
      );
      const fnm = al_str(xaAirFnName(airFn));
      if (((!(tid === null)) &&
        (!(fid === null)) &&
        (tid === nx) &&
        (!(fid === nx)) &&
        (fid > 0n) &&
        al_eq(xaBeX64R4HasSelfCallP([tid], blks, bi, fnm, new Map(), 128n), sym("no")) &&
        al_eq(xaBeX64R4HasSelfCallP([fid], blks, bi, fnm, new Map(), 128n), sym("yes")))) {
        const l0 = xaBeX64R4ReachBlks([tid], blks, bi, new Map(), 256n);
        const r0 = xaBeX64R4ReachBlks([fid], blks, bi, new Map(), 256n);
        const lonly = mapDel(xaBeX64R4SetDiff(mapKeys(l0), r0, new Map()), 0n);
        if (lonly.has(fid)) {
          return ord;
        } else {
          return xaBeX64R4PartOrd(ord, lonly, null, null);
        }
      } else {
        return ord;
      }
    }
  }
}

// local
function xaBeX64R3LatchFallthrough(ord: unknown, blks: unknown, airFn: unknown): unknown {
  const bi = xaAirFnBlkidx(airFn);
  const nb = al_len(blks);
  const ord0 = xaBeX64R4EntryRecFallthrough(ord, blks, airFn, bi);
  const pc = ((nb < 4n) ? null : xaAirOptLDpPredCounts(blks, 0n, nb, bi, new Map()));
  const hit = ((pc === null) ? null : xaBeX64R3LatchFind(ord0, blks, bi, pc));
  if ((hit === null)) {
    return ord0;
  } else if ((xaListLen(hit) === 2n)) {
    return xaBeX64R3InsAfter(xaBeX64R3DropId(ord0, nth(1n, hit), null), nth(0n, hit), nth(1n, hit), null);
  } else {
    const b = nth(0n, hit);
    const g = nth(1n, hit);
    const l = nth(2n, hit);
    const o1 = xaBeX64R3InsAfter(xaBeX64R3DropId(ord0, g, null), b, g, null);
    return xaBeX64R3InsAfter(xaBeX64R3DropId(o1, l, null), g, l, null);
  }
}

/** Selftest helper: check whether an IR list contains any instruction with the given opcode number. */
export function xaBeX64IrHasOpP(ir: unknown, op: unknown): unknown {
  if ((ir === null)) {
    return null;
  } else if ((pairp(head(ir)) && (head(head(ir)) === op))) {
    return true;
  } else {
    return xaBeX64IrHasOpP(tail(ir), op);
  }
}

