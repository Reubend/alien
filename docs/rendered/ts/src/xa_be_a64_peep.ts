// [Alien pure view (ts) | 239 fns, 0 structs | 0 effectful]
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
function al_map_fold(fn: any, init: any, m: any): any { // unordered fold calling fn(acc, k, v) for each entry
  if (typeof fn !== "function") throw new TypeError("map-fold: expected function");
  if (!(m instanceof Map)) throw new TypeError("map-fold: expected map");
  let acc = init;
  for (const [k, v] of m.entries()) acc = fn(acc, k, v);
  return acc;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/**
 * Encode an f64 bit pattern as the 8-bit VFP immediate of `fmov Dd, #imm`, or return -1 when it is not representable
 * (the low 48 bits must be zero and the exponent must be `!b:bbbbbbbb:cd`).
 */
export function xaBeA64FmovImm8(bits: unknown): unknown {
  const cs = xaBeA64U64Chunks(bits);
  const w3 = nth(3n, cs);
  if ((!((nth(0n, cs) === 0n) && (nth(1n, cs) === 0n) && (nth(2n, cs) === 0n)))) {
    return -1n;
  } else {
    const b = ((w3 >> 13n) & 1n);
    const mid = ((w3 >> 6n) & 255n);
    const nb = ((w3 >> 14n) & 1n);
    if (((mid === ((b === 1n) ? 255n : 0n)) && (nb === al_wrap((1n - b))))) {
      return (al_wrap(((w3 >> 15n) << 7n)) | (al_wrap((b << 6n)) | (al_wrap((((w3 >> 4n) & 3n) << 4n)) | (w3 & 15n))));
    } else {
      return -1n;
    }
  }
}

/** Decode the raw IEEE-754 bit pattern of an `imm-f` AIR operand payload (special names, `#x` hex, or decimal). */
export function xaBeA64ImmFBits(a1: unknown): unknown {
  const spbits = xaBeA64FloatSpecialBits(a1);
  if ((!(spbits === null))) {
    return spbits;
  } else if (al_truthy(xaAirHexImmP(a1))) {
    return xaBeA64ParseHexI64(a1);
  } else {
    return xaBeA64F64ToBits(f64(a1));
  }
}

/** Scan reversed cmod data list `xs` (up to `lim` items) for an immutable 8B `xba_dfk_` pool entry matching `bits`. */
// local
function xaBeA64FindF64PoolLbl(xs: unknown, bits: unknown, lim: unknown): unknown {
  if (((xs === null) || (lim <= 0n))) {
    return null;
  } else {
    const d0 = head(xs);
    const r1 = tail(xs);
    if ((pairp(d0) &&
      al_eq(head(d0), 46n) &&
      al_equal(head(tail(d0)), bits) &&
      pairp(r1) &&
      pairp(head(r1)) &&
      al_eq(head(head(r1)), 0n) &&
      stringp(head(tail(head(r1)))) &&
      al_truthy((() => {
        const p = stringFind(head(tail(head(r1))), "xba_dfk_", 0n);
        return (numberp(p) && al_bool((p >= 0n)));
      })()) &&
      pairp(tail(r1)) &&
      al_equal(head(tail(r1)), [50n]))) {
      return head(tail(head(r1)));
    } else {
      return xaBeA64FindF64PoolLbl(r1, bits, al_wrap((lim - 1n)));
    }
  }
}

/**
 * Materialize f64 bits into FPR `freg` with the shortest sequence: `movi` for +0.0, one `fmov #imm8`, a deduplicated
 * data-pool `adrp`+`add`+`ldr d` through GPR `tmp` when move-wide needs >= 3 insns, else move-wide + `fmov`.
 */
export function xaBeA64EmitF64BitsFpr(bits: unknown, freg: unknown, tmp: unknown, st: unknown): unknown {
  const imm8 = xaBeA64FmovImm8(bits);
  if (al_equal(bits, 0n)) {
    return xaBeA64Emit([sym("v-movi0"), freg], st);
  } else if ((imm8 >= 0n)) {
    return xaBeA64Emit([sym("fmov-di"), freg, imm8], st);
  } else if ((xaListLen(xaBeA64EmitImm64Onto(tmp, bits, null)) >= 3n)) {
    const hit = xaBeA64FindF64PoolLbl(xaCmodXcmdata(nth(2n, st)), bits, 512n);
    if ((!(hit === null))) {
      const __th_1 = st;
      const __th_2 = xaBeA64Emit([sym("adr-lbl"), tmp, hit], __th_1);
      return xaBeA64EmitLoadOff(sym("d"), freg, tmp, 0n, 17n, __th_2);
    } else {
      const lp = xaBeA64NewDataLbl("xba_dfk_", st);
      const lbl = head(lp);
      const st1 = tail(lp);
      const cm1 = (() => {
        const __th_1 = nth(2n, st1);
        const __th_2 = xaCmodEmitData([50n], __th_1);
        const __th_3 = xaCmodEmitData([0n, lbl], __th_2);
        return xaCmodEmitData([46n, bits], __th_3);
      })();
      const __th_1 = [nth(0n, st1), nth(1n, st1), cm1];
      const __th_2 = xaBeA64Emit([sym("adr-lbl"), tmp, lbl], __th_1);
      return xaBeA64EmitLoadOff(sym("d"), freg, tmp, 0n, 17n, __th_2);
    }
  } else {
    const __th_1 = st;
    const __th_2 = xaBeA64EmitImm64(tmp, bits, __th_1);
    return xaBeA64Emit([sym("fmov-dx"), freg, tmp], __th_2);
  }
}

/**
 * Load a constant AIR operand into FPR `freg`: `imm-f` payloads use `xa-be-a64-emit-f64-bits-fpr`, every other constant
 * keeps the GPR staging through `tmp` + `fmov`.
 */
export function xaBeA64LoadConstFpr(op: unknown, freg: unknown, tmp: unknown, dataMap: unknown, st: unknown): unknown {
  if (al_eq(xaAirVOpTag(op), sym("imm-f"))) {
    return xaBeA64EmitF64BitsFpr(xaBeA64ImmFBits(xaAirVOpArg1(op)), freg, tmp, st);
  } else {
    const __th_1 = st;
    const __th_2 = xaBeA64LoadConstReg(op, tmp, null, dataMap, __th_1);
    return xaBeA64Emit([sym("fmov-dx"), freg, tmp], __th_2);
  }
}

/**
 * True when `l.bitcast` of constant `op` into f64 location `xloc` can use the FPR constant forms: the destination is an
 * FPR and the operand is raw integer bits (`imm-i`) or an `imm-f` literal.
 */
export function xaBeA64F64ImmToFprP(xloc: unknown, op: unknown): unknown {
  const tag = xaAirVOpTag(op);
  const a1 = xaAirVOpArg1(op);
  return (
    al_bool((xaBeA64OpFprId(xloc) >= 0n)) &&
    (
      (al_eq(tag, sym("imm-i")) && (numberp(a1) && al_bool((!f64p(a1))))) ||
      al_eq(tag, sym("imm-f"))
    )
  );
}

/** Materialize the constant f64 operand `op` straight into the FPR named by `xloc` (staging through `x16` if needed). */
export function xaBeA64EmitF64ImmToFpr(xloc: unknown, op: unknown, st: unknown): unknown {
  const a1 = xaAirVOpArg1(op);
  const bits = (al_eq(xaAirVOpTag(op), sym("imm-f")) ? xaBeA64ImmFBits(a1) : a1);
  return xaBeA64EmitF64BitsFpr(bits, xaBeA64OpFprId(xloc), 16n, st);
}

/**
 * Audited runtime leaves allowed inside NHR code: GC-free per `xa-be-a64-rt-nogc-p`, never arena entry/exit, never the
 * variadic argv-staging ABI, and none of the helpers that read `hp`/`hl` or touch GC metadata.
 */
export function xaBeA64RtNhrP(callee: unknown): unknown {
  return (
    stringp(callee)
      ? (
        al_truthy(xaBeA64RtNogcP(callee))
          ? (
            al_bool((!(al_truthy(stringEqAt(callee, 0n, "rt_arena_"))))) &&
            (
              al_bool((!al_truthy(xaBeA64RtVariadicP(callee)))) &&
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
          : null
      )
      : null
  );
}

/**
 * True for AIR-L `l.*` opcodes that may appear in NHR code (rejects allocation, GC polls, write barriers, syscalls,
 * frame/heap/limit register access, thread-context slots and any `l.arena*` op).
 */
export function xaBeA64NhrLOpOkP(op: unknown): unknown {
  return al_bool((!(al_equal(op, "l.alloc") ||
    al_equal(op, "l.alloc.fill") ||
    al_equal(op, "l.gc.poll") ||
    al_equal(op, "l.sys") ||
    al_equal(op, "l.store.wb") ||
    al_equal(op, "l.fp.get") ||
    al_equal(op, "l.hp.get") ||
    al_equal(op, "l.hp.set") ||
    al_equal(op, "l.hl.get") ||
    al_equal(op, "l.hl.set") ||
    al_equal(op, "l.tc.load") ||
    al_equal(op, "l.tc.store") ||
    al_truthy(stringEqAt(op, 0n, "l.arena")))));
}

/** Classify one call for NHR analysis: `deps` (t = none yet, list = module callees) or nil when the call is not provable. */
export function xaBeA64NhrCallDeps(op: unknown, args: unknown, attrs: unknown, deps: unknown): unknown {
  const callee = xaAirVCalleeName(args);
  if (((callee === null) || (pairp(attrs) && al_truthy(xaAirVHasAttrP(attrs, "safepoint"))))) {
    return null;
  } else if (al_truthy(xaAirVCallOpP(op))) {
    return cons(callee, (al_eq(deps, true) ? null : deps));
  } else if (al_truthy(xaBeA64RtNhrP(callee))) {
    return deps;
  } else {
    return null;
  }
}

/** Scan one block's instructions for NHR eligibility, threading the dependency state (nil stops the scan). */
export function xaBeA64NhrInstDeps(insts: unknown, i: unknown, n: unknown, deps: unknown): unknown {
  if (((deps === null) || (i >= n))) {
    return deps;
  } else {
    const ins = xaAirVInstAt(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const d1 = ((al_truthy(xaAirVCallOpP(op)) || al_equal(op, "call.rt")) ? xaBeA64NhrCallDeps(op, xaAirInstArgs(ins), xaAirInstAttrs(ins), deps) : ((al_equal(op, "h.const") || al_equal(op, "h.refine")) ? deps : (al_truthy(stringEqAt(op, 0n, "v.")) ? deps : ((al_truthy(stringEqAt(op, 0n, "l.")) && al_truthy(xaBeA64NhrLOpOkP(op))) ? deps : null))));
    return xaBeA64NhrInstDeps(insts, al_wrap((i + 1n)), n, d1);
  }
}

/** Scan every block (handler blocks and user traps disqualify; tail calls count as call-graph edges). */
export function xaBeA64NhrBlkDeps(blocks: unknown, i: unknown, n: unknown, deps: unknown): unknown {
  if (((deps === null) || (i >= n))) {
    return deps;
  } else {
    const blk = xaAirVBlkAt(blocks, i);
    const tm = xaAirBlkTerm(blk);
    const op = al_str(xaAirTermOp(tm));
    const args = xaAirTermArgs(tm);
    const d1 = (al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")) ? null : ((al_truthy(xaAirVCallOpP(op)) || al_equal(op, "tailcall.rt")) ? xaBeA64NhrCallDeps(op, args, xaAirTermAttrs(tm), deps) : ((al_equal(op, "ret") ||
      al_equal(op, "jump") ||
      al_equal(op, "br") ||
      al_equal(op, "switch") ||
      al_equal(op, "unreachable")) ? deps : ((al_equal(op, "trap") && pairp(args) && (!(al_equal(al_str(xaAirVOpArg1(head(args))), "user")))) ? deps : null))));
    return xaBeA64NhrBlkDeps(blocks, al_wrap((i + 1n)), n, xaBeA64NhrInstDeps(xaAirBlkInsts(blk), 0n, xaAirVNinsts(xaAirBlkInsts(blk)), d1));
  }
}

/** Dependency state of one AIR-L function: t (leaf-like), a callee name list, or nil (not NHR). */
export function xaBeA64NhrFnDeps(fn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  return xaBeA64NhrBlkDeps(blocks, 0n, xaAirVNblks(blocks), true);
}

/** Collect optimistic NHR candidates and their call-graph edges for greatest-fixpoint pruning. */
export function xaBeA64NhrInit(funcs: unknown, candidates: unknown, edges: unknown): unknown {
  if ((funcs === null)) {
    return cons(candidates, edges);
  } else {
    const fn = head(funcs);
    const nm = xaAirFnName(fn);
    const deps = xaBeA64NhrFnDeps(fn);
    return xaBeA64NhrInit(tail(funcs), (al_truthy(deps) ? mapPut(candidates, nm, true) : candidates), (pairp(deps) ? cons(cons(nm, deps), edges) : edges));
  }
}

/**
 * Prove transitive NHR over `funcs` (closed recursive cycles survive, calls leaving the set are pruned); returns the
 * name map or nil when no function qualifies.
 */
export function xaBeA64ComputeNhrFns(funcs: unknown): unknown {
  const init = xaBeA64NhrInit(funcs, new Map(), null);
  const m = xaBeA64SvFixpoint(tail(init), head(init));
  if ((al_len(m) === 0n)) {
    return null;
  } else {
    return m;
  }
}

/** True when every callee in `deps` is `self-nm` (self-recursion is the only call-graph edge a local check can close). */
export function xaBeA64NhrAllSelfP(deps: unknown, selfNm: unknown): unknown {
  if ((deps === null)) {
    return true;
  } else if (al_equal(head(deps), selfNm)) {
    return xaBeA64NhrAllSelfP(tail(deps), selfNm);
  } else {
    return null;
  }
}

/** Single-function NHR check used without module facts: leaf, NHR-runtime-only, or purely self-recursive functions. */
export function xaBeA64FnLocalNhrP(airFn: unknown): unknown {
  const deps = xaBeA64NhrFnDeps(airFn);
  if ((deps === null)) {
    return null;
  } else if (al_eq(deps, true)) {
    return true;
  } else {
    return xaBeA64NhrAllSelfP(deps, xaAirFnName(airFn));
  }
}

/**
 * Resolve the NHR callee map for compiling `air-fn`: nil when disabled (fast RA, sandbox), a module map as given, or for
 * `'local` the singleton self map when the function passes the local check.
 */
export function xaBeA64NhrResolve(nhr: unknown, airFn: unknown, cmod: unknown, fastRaP: unknown): unknown {
  if (((nhr === null) || al_truthy(fastRaP) || al_truthy(xaCmodSandboxP(cmod)))) {
    return null;
  } else if (al_eq(nhr, sym("local"))) {
    if (al_truthy(xaBeA64FnLocalNhrP(airFn))) {
      return mapPut(new Map(), xaAirFnName(airFn), true);
    } else {
      return null;
    }
  } else {
    return nhr;
  }
}

/** Module NHR map for user code compiled into `cmod` (nil for sandboxed modules, which keep every call a safepoint). */
export function xaBeA64UserNhrFns(funcs: unknown, cmod: unknown): unknown {
  if (al_truthy(xaCmodSandboxP(cmod))) {
    return null;
  } else {
    return xaBeA64ComputeNhrFns(funcs);
  }
}

/** Append no-heap-regs facts `nhr` as element 8 of each packed worker task list in vector `tasks` (unchanged when nil). */
export function xaBeA64ParTasksAddNhr(tasks: unknown, i: unknown, n: unknown, nhr: unknown): unknown {
  if (((nhr === null) || (i >= n))) {
    return tasks;
  } else {
    return xaBeA64ParTasksAddNhr(mapPut(tasks, i, xaAppendFast(al_vec_ref(tasks, i), [nhr])), al_wrap((i + 1n)), n, nhr);
  }
}

/**
 * Clear the safepoint bit of a direct `call`/`call.u` MIR instruction whose callee is in `nhr-m` (no GC can run in the
 * callee, so live roots need no GC-visible home across it); every other instruction is returned unchanged.
 */
export function xaBeA64NhrDemoteCall(mi: unknown, ins: unknown, op: unknown, c0: unknown, nhrM: unknown): unknown {
  if (((nhrM === null) ||
    (!(c0 === 99n)) ||
    ((xaAirRaMinstFlags(mi) & 1n) === 0n) ||
    (!(al_equal(op, "call") || al_equal(op, "call.u"))))) {
    return mi;
  } else {
    const attrs = xaAirInstAttrs(ins);
    const callee = xaAirVCalleeName(xaAirInstArgs(ins));
    if (((!(callee === null)) &&
      nhrM.has(callee) &&
      (!(pairp(attrs) && al_truthy(xaAirVHasAttrP(attrs, "safepoint")))))) {
      return mapPut(mi, 4n, al_wrap((xaAirRaMinstFlags(mi) - 1n)));
    } else {
      return mi;
    }
  }
}

/** True when `ins` neither reads nor writes NZCV nor touches GPR `r`, so a `cset r` may move across it. */
export function xaBeA64PeepCsetNeutralP(ins: unknown, r: unknown): unknown {
  switch (head(ins)) {
    case sym("movz"):
    case sym("movn"):
    case sym("movk"):
    case sym("adr-ldr-x"):
    case sym("adr-lbl"):
    case sym("adr-lbl-add"):
    {
      return al_bool((!(al_equal(nth(1n, ins), r))));
    }
    case sym("mov-rr"):
    case sym("add-i"):
    case sym("sub-i"):
    case sym("neg-r"):
    case sym("mvn-r"):
    {
      return (al_bool((!(al_equal(nth(1n, ins), r)))) && al_bool((!(al_equal(nth(2n, ins), r)))));
    }
    default:
    {
      return null;
    }
  }
}

/** Scan up to `fuel` neutral insns after `cset r`; returns `(mids-rev . rest)` when `rest` starts with `cmp-i r 0`. */
export function xaBeA64PeepCsetSinkScan(xs: unknown, r: unknown, fuel: unknown, midsRev: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_truthy((() => {
    const ins = head(xs);
    return (al_eq(head(ins), sym("cmp-i")) && (al_equal(nth(1n, ins), r) && al_equal(nth(2n, ins), 0n)));
  })())) {
    if ((midsRev === null)) {
      return null;
    } else {
      return cons(midsRev, xs);
    }
  } else if ((fuel <= 0n)) {
    return null;
  } else if (al_truthy(xaBeA64PeepCsetNeutralP(head(xs), r))) {
    return xaBeA64PeepCsetSinkScan(tail(xs), r, al_wrap((fuel - 1n)), cons(head(xs), midsRev));
  } else {
    return null;
  }
}

/** Forward loop sinking each `cset r cc` past flag/`r`-neutral moves so it lands next to its `cmp-i r 0` test. */
export function xaBeA64PeepPreLoop(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    if ((al_eq(head(ins), sym("cset")) && pairp(tail(xs)))) {
      const m = xaBeA64PeepCsetSinkScan(tail(xs), nth(1n, ins), 4n, null);
      if ((m === null)) {
        return xaBeA64PeepPreLoop(tail(xs), cons(ins, acc));
      } else {
        return xaBeA64PeepPreLoop(tail(m), cons(ins, xaAppendFast(head(m), acc)));
      }
    } else {
      return xaBeA64PeepPreLoop(tail(xs), cons(ins, acc));
    }
  }
}

/** True when `xs` contains an instruction with opcode `op` (zero-alloc prescan). */
export function xaBeA64PeepHasOpP(xs: unknown, op: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_eq(head(head(xs)), op)) {
    return true;
  } else {
    return xaBeA64PeepHasOpP(tail(xs), op);
  }
}

/**
 * Pre-peephole pass: sinks `cset` next to its `cmp-i #0` so the backward fusion folds `cset; cmp; csel/b.cc` (bool
 * boxing of `fcmp` results). Returns `ir` itself when it contains no `cset`.
 */
export function xaBeA64PeepPre(ir: unknown): unknown {
  if (al_truthy(xaBeA64PeepHasOpP(ir, sym("cset")))) {
    return xaBeA64PeepPreLoop(ir, null);
  } else {
    return ir;
  }
}

/** True for the frame base registers whose slots are thread-private and never device memory (`x29`, `sp`). */
export function xaBeA64PeepFrameBaseP(b: unknown): unknown {
  return (al_equal(b, 29n) || al_equal(b, 31n));
}

/** Rewrite for `str/stur xR, [fb, off]; ldr/ldur xR2, [fb, off]`: `'drop` (R2 = R), a `mov-rr R2 R`, or nil (no match). */
export function xaBeA64PeepStLdRep(ins: unknown, ins1: unknown): unknown {
  const op = head(ins);
  const op1 = head(ins1);
  if (((al_eq(op, sym("str-x")) || al_eq(op, sym("stur-x"))) &&
    (al_eq(op1, sym("ldr-x")) || al_eq(op1, sym("ldur-x"))) &&
    al_truthy(xaBeA64PeepFrameBaseP(nth(2n, ins))) &&
    al_equal(nth(2n, ins), nth(2n, ins1)) &&
    al_equal(nth(3n, ins), nth(3n, ins1)) &&
    numberp(nth(1n, ins)) &&
    numberp(nth(1n, ins1)) &&
    (nth(1n, ins) < 29n) &&
    (nth(1n, ins1) < 29n))) {
    if ((nth(1n, ins) === nth(1n, ins1))) {
      return sym("drop");
    } else {
      return [sym("mov-rr"), nth(1n, ins1), nth(1n, ins)];
    }
  } else {
    return null;
  }
}

/** True when `mov-rr d s` is dead because the very next instruction overwrites all of `d` without reading it. */
export function xaBeA64PeepDeadMovP(ins: unknown, ins1: unknown): unknown {
  const d = nth(1n, ins);
  const s = nth(2n, ins);
  return (
    numberp(d)
      ? (numberp(s) ? ((d < 29n) ? ((s < 31n) ? xaBeA64PeepKillsGprP(ins1, d) : null) : null) : null)
      : null
  );
}

/** Rewrite `cmp-i r 0; bcond cc L` (`eq`/`ne`/`lt`/`ge`/`ls`/`hi`) to `cbz`/`cbnz`/`tbnz #63`/`tbz #63` when flags are dead. */
export function xaBeA64PeepCmp0Br(ins: unknown, ins1: unknown, rest: unknown, flagM: unknown): unknown {
  if ((al_eq(head(ins), sym("cmp-i")) &&
    al_equal(nth(2n, ins), 0n) &&
    numberp(nth(1n, ins)) &&
    (nth(1n, ins) < 31n) &&
    al_eq(head(ins1), sym("bcond")))) {
    const r = nth(1n, ins);
    const cc = nth(1n, ins1);
    const tgt = nth(2n, ins1);
    const br = ((al_equal(cc, "eq") || al_equal(cc, "e") || al_equal(cc, "ls") || al_equal(cc, "be")) ? [sym("cbz"), r, tgt] : ((al_equal(cc, "ne") || al_equal(cc, "hi") || al_equal(cc, "a")) ? [sym("cbnz"), r, tgt] : ((al_equal(cc, "lt") || al_equal(cc, "l") || al_equal(cc, "mi")) ? [sym("tbnz"), r, 63n, tgt] : ((al_equal(cc, "ge") || al_equal(cc, "pl")) ? [sym("tbz"), r, 63n, tgt] : null))));
    if (((!(br === null)) && al_truthy(xaBeA64PeepFlagsDeadBothP(rest, tgt, flagM)))) {
      return br;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Map a non-flag-setting add/sub opcode to its flag-setting `adds`/`subs` counterpart, or nil. */
// local
function xaBeA64PeepToAlus(op: unknown): unknown {
  switch (op) {
    case sym("add-i"):
    {
      return sym("adds-i");
    }
    case sym("sub-i"):
    {
      return sym("subs-i");
    }
    case sym("add-i12"):
    {
      return sym("adds-i12");
    }
    case sym("sub-i12"):
    {
      return sym("subs-i12");
    }
    case sym("add-r"):
    {
      return sym("adds-r");
    }
    case sym("sub-r"):
    {
      return sym("subs-r");
    }
    default:
    {
      return null;
    }
  }
}

/** True when ARMv8 condition `cc` depends strictly on Z and/or N flags (never C or V), exact for `adds`/`subs` vs `cmp #0`. */
// local
function xaBeA64PeepZnCcP(cc: unknown): unknown {
  return (
    al_equal(cc, "eq") ||
    (al_equal(cc, "e") || (al_equal(cc, "ne") || (al_equal(cc, "mi") || al_equal(cc, "pl"))))
  );
}

/** Try folding `(add/sub d rn x); (cmp-i d 0); <Z/N-only cset/csel/csinc/csinv/csneg or b.mi/b.pl>` into `adds`/`subs`. */
// local
function xaBeA64PeepFoldAlus(ins: unknown, ins1: unknown, rest: unknown, flagM: unknown): unknown {
  const sop = xaBeA64PeepToAlus(head(ins));
  if (((sop === null) ||
    (!pairp(rest)) ||
    (!(al_eq(head(ins1), sym("cmp-i")))) ||
    (!(al_equal(nth(2n, ins1), 0n))))) {
    return null;
  } else {
    const d = nth(1n, ins);
    const rn = nth(2n, ins);
    const ins2 = head(rest);
    const op2 = head(ins2);
    if (((!numberp(d)) ||
      (d < 0n) ||
      (d >= 31n) ||
      (!numberp(rn)) ||
      (rn < 0n) ||
      (rn >= 31n) ||
      ((al_eq(head(ins), sym("add-r")) || al_eq(head(ins), sym("sub-r"))) &&
        ((!(numberp(nth(3n, ins)))) || (nth(3n, ins) >= 31n))) ||
      (!(al_equal(nth(1n, ins1), d))))) {
      return null;
    } else if ((al_eq(op2, sym("bcond")) &&
      (al_equal(nth(1n, ins2), "mi") || al_equal(nth(1n, ins2), "pl")) &&
      al_truthy(xaBeA64PeepFlagsDeadBothP(tail(rest), nth(2n, ins2), flagM)))) {
      return cons(cons(sop, tail(ins)), rest);
    } else if (((al_eq(op2, sym("cset")) ||
        al_eq(op2, sym("csel")) ||
        al_eq(op2, sym("csinc")) ||
        al_eq(op2, sym("csinv")) ||
        al_eq(op2, sym("csneg"))) &&
      al_truthy(xaBeA64PeepZnCcP((al_eq(op2, sym("cset")) ? nth(2n, ins2) : nth(4n, ins2)))) &&
      al_truthy(xaBeA64PeepFlagsDeadNextP(tail(rest), flagM, 16n)))) {
      return cons(cons(sop, tail(ins)), rest);
    } else {
      return null;
    }
  }
}

/** Emit 1-insn single-bit extract `(and-bm dst rn 0 0)` (bit 0) or `(ubfm dst rn bit bit)` (bits 1..63). */
// local
function xaBeA64PeepBitExtract(dst: unknown, rn: unknown, bit: unknown): unknown {
  if ((bit === 0n)) {
    return [sym("and-bm"), dst, rn, 0n, 0n];
  } else {
    return [sym("ubfm"), dst, rn, bit, bit];
  }
}

/**
 * Fold single-bit `and-bm d rn immr 0; cmp-i d 0; (b.eq/ne | cset ne)` when `d` and flags are dead, or return nil.
 * On the `bcond` arm, require `d == 16` and `x16-ok-p` so `d` is proven dead across both fallthrough and branch target.
 */
// local
function xaBeA64PeepFoldAndBit(ins: unknown, ins1: unknown, rest: unknown, flagM: unknown, x16OkP: unknown): unknown {
  if ((!(al_eq(head(ins), sym("and-bm")) &&
    al_equal(nth(4n, ins), 0n) &&
    (nth(1n, ins) < 31n) &&
    (nth(2n, ins) < 31n) &&
    al_eq(head(ins1), sym("cmp-i")) &&
    al_equal(nth(1n, ins1), nth(1n, ins)) &&
    al_equal(nth(2n, ins1), 0n) &&
    pairp(rest)))) {
    return null;
  } else {
    const d = nth(1n, ins);
    const rn = nth(2n, ins);
    const bit = (al_wrap((64n - nth(3n, ins))) & 63n);
    const ins2 = head(rest);
    const op2 = head(ins2);
    const tail_2 = tail(rest);
    if ((al_eq(op2, sym("bcond")) &&
      (al_equal(nth(1n, ins2), "eq") || al_equal(nth(1n, ins2), "e") || al_equal(nth(1n, ins2), "ne")) &&
      al_truthy(xaBeA64PeepFlagsDeadBothP(tail_2, nth(2n, ins2), flagM)) &&
      (d === 16n) &&
      al_truthy(x16OkP) &&
      al_truthy(xaBeA64PeepGprDeadInP(tail_2, 16n, 8n)))) {
      return cons([(al_equal(nth(1n, ins2), "ne") ? sym("tbnz") : sym("tbz")), rn, bit, nth(2n, ins2)], tail_2);
    } else if ((al_eq(op2, sym("cset")) &&
      al_equal(nth(2n, ins2), "ne") &&
      (nth(1n, ins2) < 31n) &&
      (al_equal(nth(1n, ins2), d) || al_truthy(xaBeA64PeepGprDeadInP(tail_2, d, 8n))) &&
      al_truthy(xaBeA64PeepFlagsDeadNextP(tail_2, flagM, 16n)))) {
      return cons(xaBeA64PeepBitExtract(nth(1n, ins2), rn, bit), tail_2);
    } else {
      return null;
    }
  }
}

/** Advance intra-block GPR copy-equivalence alist `copy-m` across one emitted post-RA instruction. */
// local
function xaBeA64PeepPostCpStep(ins: unknown, copyM: unknown): unknown {
  const op = head(ins);
  if (al_eq(op, sym("mov-rr"))) {
    const d = nth(1n, ins);
    const s = nth(2n, ins);
    if (((d < 31n) && (s < 31n))) {
      return cons(cons(d, s), ((copyM === null) ? null : xaBeA64PeepAlDelCopy(d, copyM, null)));
    } else {
      return null;
    }
  } else if ((copyM === null)) {
    return null;
  } else if (al_eq(op, sym("stp-pre"))) {
    const rn = nth(3n, ins);
    if ((rn < 31n)) {
      return xaBeA64PeepAlDelCopy(rn, copyM, null);
    } else {
      return copyM;
    }
  } else if (al_truthy((() => {
    switch (op) {
      case sym("cmp-i"):
      case sym("cmn-i"):
      case sym("cmp-i12"):
      case sym("cmn-i12"):
      case sym("cmp-r"):
      case sym("cmp-sp"):
      case sym("cmp-r-asr63"):
      case sym("cmp-r-lsl"):
      case sym("cmp-r-lsr"):
      case sym("cmp-r-asr"):
      case sym("ccmp-i"):
      case sym("tst-bm"):
      case sym("tst-bm0"):
      case sym("tst-r"):
      case sym("tst-r-lsl"):
      case sym("tst-r-lsr"):
      case sym("tst-r-asr"):
      case sym("bcond"):
      case sym("bcond-far"):
      case sym("cbz"):
      case sym("cbz-far"):
      case sym("cbnz"):
      case sym("cbnz-far"):
      case sym("tbz"):
      case sym("tbz-far"):
      case sym("tbnz"):
      case sym("tbnz-far"):
      case sym("str-x"):
      case sym("stur-x"):
      case sym("str-w"):
      case sym("stur-w"):
      case sym("str-h"):
      case sym("stur-h"):
      case sym("str-b"):
      case sym("stur-b"):
      case sym("str-rx"):
      case sym("str-rw"):
      case sym("str-rh"):
      case sym("str-rb"):
      case sym("str-d"):
      case sym("stur-d"):
      case sym("str-s"):
      case sym("stur-s"):
      case sym("str-q"):
      case sym("stur-q"):
      case sym("str-rd"):
      case sym("str-rs"):
      case sym("str-rq"):
      case sym("ldr-d"):
      case sym("ldur-d"):
      case sym("ldr-s"):
      case sym("ldur-s"):
      case sym("ldr-q"):
      case sym("ldur-q"):
      case sym("ldr-rd"):
      case sym("ldr-rs"):
      case sym("ldr-rq"):
      case sym("stp-off"):
      case sym("stp-d-off"):
      case sym("ldp-d-off"):
      case sym("stp-q-off"):
      case sym("ldp-q-off"):
      case sym("fcmp-d"):
      case sym("fcmp-s"):
      case sym("fadd-d"):
      case sym("fsub-d"):
      case sym("fmul-d"):
      case sym("fdiv-d"):
      case sym("fsqrt-d"):
      case sym("frintm-d"):
      case sym("frintp-d"):
      case sym("frintz-d"):
      case sym("fmadd-d"):
      case sym("fmsub-d"):
      case sym("fcsel-d"):
      case sym("fmov-dd"):
      case sym("fmov-di"):
      case sym("fmov-dx"):
      case sym("scvtf-dx"):
      case sym("fadd-s"):
      case sym("fsub-s"):
      case sym("fmul-s"):
      case sym("fdiv-s"):
      case sym("fsqrt-s"):
      case sym("fmadd-s"):
      case sym("fmsub-s"):
      case sym("fmov-ss"):
      case sym("fmov-sx"):
      case sym("fcvt-ds"):
      case sym("fcvt-sd"):
      case sym("fcvt-sh"):
      case sym("fcvt-hs"):
      case sym("v-mov"):
      case sym("v-movi0"):
      case sym("v-add"):
      case sym("v-sub"):
      case sym("v-mul"):
      case sym("v-mla"):
      case sym("v-smin"):
      case sym("v-smax"):
      case sym("v-cmeq"):
      case sym("v-cmgt"):
      case sym("v-fadd"):
      case sym("v-fsub"):
      case sym("v-fmul"):
      case sym("v-fdiv"):
      case sym("v-fsqrt"):
      case sym("v-fmla"):
      case sym("v-fmls"):
      case sym("v-fcmeq"):
      case sym("v-fcmgt"):
      case sym("v-orr"):
      case sym("v-and"):
      case sym("v-eor"):
      case sym("v-bsl"):
      case sym("v-ushr"):
      case sym("v-usra"):
      case sym("v-addv"):
      case sym("v-sminv"):
      case sym("v-smaxv"):
      case sym("v-dup-gpr"):
      case sym("v-dup-elt"):
      case sym("nop"):
      case sym("yield"):
      case sym("clrex"):
      case sym("dmb-ish"):
      case sym("dmb-osh"):
      case sym("dmb-ishld"):
      case sym("dmb-oshld"):
      case sym("dsb-ish"):
      case sym("dsb-ishst"):
      case sym("dsb-sy"):
      case sym("isb"):
      {
        return true;
      }
      default:
      {
        return null;
      }
    }
  })())) {
    return copyM;
  } else if (al_eq(op, sym("ldp-off"))) {
    const cm1 = xaBeA64PeepAlDelCopy(nth(1n, ins), copyM, null);
    if ((cm1 === null)) {
      return null;
    } else {
      return xaBeA64PeepAlDelCopy(nth(2n, ins), cm1, null);
    }
  } else if (al_eq(op, sym("adr-str-x"))) {
    return xaBeA64PeepAlDelCopy(nth(2n, ins), copyM, null);
  } else if (al_truthy(xaBeA64PeepSingleGprDefP(op))) {
    const d = nth(1n, ins);
    if ((d < 31n)) {
      return xaBeA64PeepAlDelCopy(d, copyM, null);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Unscale narrow-load tagged-shift roundtrip `(load32/16/8 d ...); (ubfm d d 61 60); (add-i/sub-i d d 8*K); (sbfm d d 3 63)`
 * into `(load d ...); (add-i/sub-i d d K)` (exact: 32-bit/narrow values cannot overflow bit 63 under `lsl #3 + imm12`).
 */
// local
function xaBeA64PeepUnscaleNarrow(ins: unknown, rest: unknown): unknown {
  const op = head(ins);
  if ((!(al_truthy((() => {
      switch (op) {
        case sym("ldrsw-x"):
        case sym("ldursw-x"):
        case sym("ldrsw-rx"):
        case sym("ldr-w"):
        case sym("ldur-w"):
        case sym("ldr-rw"):
        case sym("ldr-h"):
        case sym("ldur-h"):
        case sym("ldr-rh"):
        case sym("ldrsh-x"):
        case sym("ldursh-x"):
        case sym("ldrsh-rx"):
        case sym("ldr-b"):
        case sym("ldur-b"):
        case sym("ldr-rb"):
        case sym("ldrsb-x"):
        case sym("ldursb-x"):
        case sym("ldrsb-rx"):
        {
          return true;
        }
        default:
        {
          return null;
        }
      }
    })()) &&
    pairp(rest) &&
    pairp(tail(rest)) &&
    pairp(tail(tail(rest)))))) {
    return null;
  } else {
    const d = nth(1n, ins);
    const i1 = nth(0n, rest);
    const i2 = nth(1n, rest);
    const i3 = nth(2n, rest);
    if ((numberp(d) &&
      (d < 29n) &&
      al_equal(i1, [sym("ubfm"), d, d, 61n, 60n]) &&
      (al_eq(head(i2), sym("add-i")) || al_eq(head(i2), sym("sub-i"))) &&
      al_equal(nth(1n, i2), d) &&
      al_equal(nth(2n, i2), d) &&
      numberp(nth(3n, i2)) &&
      ((nth(3n, i2) & 7n) === 0n) &&
      al_equal(i3, [sym("sbfm"), d, d, 3n, 63n]))) {
      const k = (nth(3n, i2) >> 3n);
      const tail_2 = tail(tail(tail(rest)));
      if ((k === 0n)) {
        return cons(ins, tail_2);
      } else {
        return cons(ins, cons([head(i2), d, d, k], tail_2));
      }
    } else {
      return null;
    }
  }
}

/**
 * Forward post-RA rewrite loop over final IR: unref-label drop, copy-redundant/self/dead/folded moves, 1-step retarget,
 * frame reload forwarding, branch inversion, `cbz`/`cbnz`/`tbz`/`tbnz`, range/swidth/select/adds/mul-add/shift-ALU.
 */
// local
function xaBeA64PeepPostLoopEx(xs: unknown, refM: unknown, flagM: unknown, backM: unknown, x16OkP: unknown, copyM: unknown, acc: unknown, chg: unknown): unknown {
  if ((xs === null)) {
    return cons(chg, reverse(acc));
  } else {
    const ins = head(xs);
    const op = head(ins);
    const rest = tail(xs);
    const ins1 = (pairp(rest) ? head(rest) : null);
    if ((al_eq(op, sym("lbl")) &&
      (!(refM === null)) &&
      al_truthy(xaBeA64PeepLocalLblP(head(tail(ins)))) &&
      (!refM.has(head(tail(ins)))))) {
      return xaBeA64PeepPostLoopEx(rest, refM, flagM, backM, x16OkP, copyM, acc, true);
    } else if ((al_eq(op, sym("mov-rr")) && al_equal(nth(1n, ins), nth(2n, ins)))) {
      return xaBeA64PeepPostLoopEx(rest, refM, flagM, backM, x16OkP, copyM, acc, true);
    } else if ((al_eq(op, sym("mov-rr")) &&
      (nth(1n, ins) < 31n) &&
      (nth(2n, ins) < 31n) &&
      (!(copyM === null)) &&
      al_truthy((() => {
        const c1 = xaBeA64PeepAlGet(nth(1n, ins), copyM);
        const c2 = xaBeA64PeepAlGet(nth(2n, ins), copyM);
        return (
          (al_bool((!(c1 === null))) && al_bool((c1 === nth(2n, ins)))) ||
          (al_bool((!(c2 === null))) && al_bool((c2 === nth(1n, ins))))
        );
      })()))) {
      return xaBeA64PeepPostLoopEx(rest, refM, flagM, backM, x16OkP, copyM, acc, true);
    } else if ((al_eq(op, sym("mov-rr")) && pairp(ins1) && al_truthy(xaBeA64PeepDeadMovP(ins, ins1)))) {
      return xaBeA64PeepPostLoopEx(rest, refM, flagM, backM, x16OkP, copyM, acc, true);
    } else if ((al_eq(op, sym("mov-rr")) &&
      pairp(ins1) &&
      (nth(1n, ins) < 31n) &&
      (nth(2n, ins) < 31n) &&
      (!(nth(1n, ins) === 29n)) &&
      (!(nth(1n, ins) === 9n)) &&
      (!(nth(1n, ins) === nth(2n, ins))) &&
      al_truthy((() => {
        const fmo = al_or(
          xaBeA64PeepFoldMovOp(nth(1n, ins), nth(2n, ins), ins1),
          () => xaBeA64PeepFoldMovMem(nth(1n, ins), nth(2n, ins), ins1, tail(rest))
        );
        return al_bool((!(fmo === null)));
      })()))) {
      const fmo = al_or(
        xaBeA64PeepFoldMovOp(nth(1n, ins), nth(2n, ins), ins1),
        () => xaBeA64PeepFoldMovMem(nth(1n, ins), nth(2n, ins), ins1, tail(rest))
      );
      return xaBeA64PeepPostLoopEx(cons(fmo, tail(rest)), refM, flagM, backM, x16OkP, copyM, acc, true);
    } else if ((ins1 === null)) {
      return xaBeA64PeepPostLoopEx(rest, refM, flagM, backM, x16OkP, xaBeA64PeepPostCpStep(ins, copyM), cons(ins, acc), chg);
    } else if ((al_eq(op, sym("movz")) &&
      al_equal(nth(1n, ins), 16n) &&
      al_equal(nth(2n, ins), 0n) &&
      al_equal(nth(3n, ins), 0n) &&
      (al_eq(head(ins1), sym("str-x")) || al_eq(head(ins1), sym("stur-x"))) &&
      al_equal(nth(1n, ins1), 16n) &&
      (!(al_equal(nth(2n, ins1), 16n))) &&
      al_truthy(xaBeA64PeepGprDeadInP(tail(rest), 16n, 8n)))) {
      return xaBeA64PeepPostLoopEx(cons([head(ins1), 31n, nth(2n, ins1), nth(3n, ins1)], tail(rest)), refM, flagM, backM, x16OkP, copyM, acc, true);
    } else if (((al_eq(op, sym("orr-bm")) || al_eq(op, sym("movn"))) &&
      (!(flagM === null)) &&
      (!(xaBeA64PeepFoldSwidthRange(ins, rest, flagM, x16OkP, null) === null)))) {
      return xaBeA64PeepPostLoopEx(xaBeA64PeepFoldSwidthRange(ins, rest, flagM, x16OkP, null), refM, flagM, backM, x16OkP, copyM, acc, true);
    } else if ((al_eq(op, sym("b")) && al_truthy(xaBeA64PeepLeadingLblP(rest, head(tail(ins)))))) {
      return xaBeA64PeepPostLoopEx(rest, refM, flagM, backM, x16OkP, copyM, acc, true);
    } else if ((al_eq(op, sym("bcond")) ||
      al_eq(op, sym("cbz")) ||
      al_eq(op, sym("cbnz")) ||
      al_eq(op, sym("tbz")) ||
      al_eq(op, sym("tbnz")))) {
      const tgt = xaBeA64PeepBrTgt(ins);
      const sel = ((refM === null) ? null : xaBeA64PeepFoldSelectEx(ins, rest, tgt, refM, backM, flagM, x16OkP));
      const tbr = (
        ((!(sel === null)) || (flagM === null))
          ? null
          : xaBeA64PeepFoldTbnz63Range(ins, rest, refM, flagM, null)
      );
      const ccmp = (
        ((sel === null) && (tbr === null) && al_eq(op, sym("bcond")) && (!(flagM === null)))
          ? xaBeA64PeepFoldCcmp(ins, rest, flagM, null)
          : null
      );
      const td = (
        ((sel === null) && (tbr === null) && (ccmp === null) && (!(refM === null)))
          ? xaBeA64PeepFoldTailDiamond(ins, rest, tgt, refM, backM)
          : null
      );
      if ((!(sel === null))) {
        return xaBeA64PeepPostLoopEx(xaAppendFast(head(sel), tail(sel)), refM, flagM, backM, x16OkP, copyM, acc, true);
      } else if ((!(tbr === null))) {
        return xaBeA64PeepPostLoopEx(tbr, refM, flagM, backM, x16OkP, copyM, acc, true);
      } else if ((!(ccmp === null))) {
        return xaBeA64PeepPostLoopEx(ccmp, refM, flagM, backM, x16OkP, copyM, acc, true);
      } else if ((!(td === null))) {
        return xaBeA64PeepPostLoopEx(td, refM, flagM, backM, x16OkP, copyM, acc, true);
      } else if (al_truthy(xaBeA64PeepLeadingLblP(rest, tgt))) {
        return xaBeA64PeepPostLoopEx(rest, refM, flagM, backM, x16OkP, copyM, acc, true);
      } else if ((al_eq(head(ins1), sym("b")) &&
        al_truthy(xaBeA64PeepLeadingLblP(tail(rest), tgt)) &&
        (!(xaBeA64PeepInvertBr(ins, head(tail(ins1))) === null)))) {
        const inv = xaBeA64PeepInvertBr(ins, head(tail(ins1)));
        return xaBeA64PeepPostLoopEx(cons(inv, tail(rest)), refM, flagM, backM, x16OkP, copyM, acc, true);
      } else {
        return xaBeA64PeepPostLoopEx(rest, refM, flagM, backM, x16OkP, copyM, cons(ins, acc), chg);
      }
    } else if ((al_eq(op, sym("str-x")) || al_eq(op, sym("stur-x")))) {
      const rep = xaBeA64PeepStLdRep(ins, ins1);
      if ((rep === null)) {
        return xaBeA64PeepPostLoopEx(rest, refM, flagM, backM, x16OkP, copyM, cons(ins, acc), chg);
      } else if (al_eq(rep, sym("drop"))) {
        return xaBeA64PeepPostLoopEx(tail(rest), refM, flagM, backM, x16OkP, copyM, cons(ins, acc), true);
      } else {
        return xaBeA64PeepPostLoopEx(cons(rep, tail(rest)), refM, flagM, backM, x16OkP, copyM, cons(ins, acc), true);
      }
    } else if ((al_eq(op, sym("cmp-i")) && (!(flagM === null)))) {
      const fz = xaBeA64PeepCmp0Br(ins, ins1, tail(rest), flagM);
      const rng = (
        (fz === null)
          ? xaBeA64PeepFoldRangeCm(nth(1n, ins), nth(2n, ins), rest, refM, flagM, x16OkP, null)
          : null
      );
      const c1b = (
        ((fz === null) && (rng === null))
          ? xaBeA64PeepFoldCmp1bit(nth(1n, ins), nth(2n, ins), rest, flagM, x16OkP, null)
          : null
      );
      if ((!(fz === null))) {
        return xaBeA64PeepPostLoopEx(cons(fz, tail(rest)), refM, flagM, backM, x16OkP, copyM, acc, true);
      } else if ((!(rng === null))) {
        return xaBeA64PeepPostLoopEx(rng, refM, flagM, backM, x16OkP, copyM, acc, true);
      } else if ((!(c1b === null))) {
        return xaBeA64PeepPostLoopEx(c1b, refM, flagM, backM, x16OkP, copyM, acc, true);
      } else if ((al_equal(nth(2n, ins), 0n) &&
        (nth(1n, ins) < 31n) &&
        al_eq(head(ins1), sym("cset")) &&
        (nth(1n, ins1) < 31n) &&
        (al_equal(nth(2n, ins1), "lt") || al_equal(nth(2n, ins1), "l") || al_equal(nth(2n, ins1), "mi")) &&
        al_truthy(xaBeA64PeepFlagsDeadNextP(tail(rest), flagM, 16n)))) {
        return xaBeA64PeepPostLoopEx(tail(rest), refM, flagM, backM, x16OkP, xaBeA64PeepPostCpStep([sym("ubfm"), nth(1n, ins1), nth(1n, ins), 63n, 63n], copyM), cons([sym("ubfm"), nth(1n, ins1), nth(1n, ins), 63n, 63n], acc), true);
      } else {
        return xaBeA64PeepPostLoopEx(rest, refM, flagM, backM, x16OkP, copyM, cons(ins, acc), chg);
      }
    } else if ((al_eq(op, sym("csel")) && al_equal(nth(2n, ins), nth(3n, ins)) && (nth(1n, ins) < 29n))) {
      const d = nth(1n, ins);
      const s = nth(2n, ins);
      return xaBeA64PeepPostLoopEx(((s === 31n) ? cons([sym("movz"), d, 0n, 0n], rest) : ((d === s) ? rest : cons([sym("mov-rr"), d, s], rest))), refM, flagM, backM, x16OkP, copyM, acc, true);
    } else if (((al_eq(op, sym("orr-r")) ||
        al_eq(op, sym("and-r")) ||
        al_eq(op, sym("eor-r")) ||
        al_eq(op, sym("sub-r"))) &&
      al_equal(nth(2n, ins), nth(3n, ins)) &&
      (nth(1n, ins) < 29n) &&
      (nth(2n, ins) < 31n))) {
      const d = nth(1n, ins);
      const s = nth(2n, ins);
      return xaBeA64PeepPostLoopEx(((al_eq(op, sym("eor-r")) || al_eq(op, sym("sub-r"))) ? cons([sym("movz"), d, 0n, 0n], rest) : ((d === s) ? rest : cons([sym("mov-rr"), d, s], rest))), refM, flagM, backM, x16OkP, copyM, acc, true);
    } else if ((al_eq(op, sym("tst-bm")) &&
      al_equal(nth(3n, ins), 0n) &&
      (nth(1n, ins) < 31n) &&
      (!(flagM === null)))) {
      const bit = (al_wrap((64n - nth(2n, ins))) & 63n);
      if ((al_eq(head(ins1), sym("bcond")) &&
        (al_equal(nth(1n, ins1), "eq") || al_equal(nth(1n, ins1), "e") || al_equal(nth(1n, ins1), "ne")) &&
        al_truthy(xaBeA64PeepFlagsDeadBothP(tail(rest), nth(2n, ins1), flagM)))) {
        return xaBeA64PeepPostLoopEx(cons(
          [(al_equal(nth(1n, ins1), "ne") ? sym("tbnz") : sym("tbz")), nth(1n, ins), bit, nth(2n, ins1)],
          tail(rest)
        ), refM, flagM, backM, x16OkP, copyM, acc, true);
      } else if ((al_eq(head(ins1), sym("cset")) &&
        al_equal(nth(2n, ins1), "ne") &&
        (nth(1n, ins1) < 31n) &&
        al_truthy(xaBeA64PeepFlagsDeadNextP(tail(rest), flagM, 16n)))) {
        const be = xaBeA64PeepBitExtract(nth(1n, ins1), nth(1n, ins), bit);
        return xaBeA64PeepPostLoopEx(tail(rest), refM, flagM, backM, x16OkP, xaBeA64PeepPostCpStep(be, copyM), cons(be, acc), true);
      } else {
        return xaBeA64PeepPostLoopEx(rest, refM, flagM, backM, x16OkP, copyM, cons(ins, acc), chg);
      }
    } else if ((al_eq(op, sym("and-bm")) &&
      (!(flagM === null)) &&
      (!(xaBeA64PeepFoldAndBit(ins, ins1, tail(rest), flagM, x16OkP) === null)))) {
      return xaBeA64PeepPostLoopEx(xaBeA64PeepFoldAndBit(ins, ins1, tail(rest), flagM, x16OkP), refM, flagM, backM, x16OkP, copyM, acc, true);
    } else if (((!(flagM === null)) &&
      (!(xaBeA64PeepToAlus(op) === null)) &&
      (!(xaBeA64PeepFoldAlus(ins, ins1, tail(rest), flagM) === null)))) {
      return xaBeA64PeepPostLoopEx(xaBeA64PeepFoldAlus(ins, ins1, tail(rest), flagM), refM, flagM, backM, x16OkP, copyM, acc, true);
    } else if ((al_eq(op, sym("mul")) && (!(xaBeA64PeepFoldMulAddEx(ins, ins1, tail(rest)) === null)))) {
      return xaBeA64PeepPostLoopEx(cons(xaBeA64PeepFoldMulAddEx(ins, ins1, tail(rest)), tail(rest)), refM, flagM, backM, x16OkP, copyM, acc, true);
    } else if (((al_eq(op, sym("ubfm")) || al_eq(op, sym("sbfm"))) &&
      (!(xaBeA64PeepFoldShiftAluEx(ins, ins1, tail(rest)) === null)))) {
      return xaBeA64PeepPostLoopEx(cons(xaBeA64PeepFoldShiftAluEx(ins, ins1, tail(rest)), tail(rest)), refM, flagM, backM, x16OkP, copyM, acc, true);
    } else if ((!(xaBeA64PeepUnscaleNarrow(ins, rest) === null))) {
      return xaBeA64PeepPostLoopEx(xaBeA64PeepUnscaleNarrow(ins, rest), refM, flagM, backM, x16OkP, copyM, acc, true);
    } else if (((!(al_eq(op, sym("movk")))) &&
      al_truthy(xaBeA64PeepSingleGprDefP(op)) &&
      (!(xaBeA64PeepTryRetarget(ins, rest) === null)))) {
      return xaBeA64PeepPostLoopEx(cons(xaBeA64PeepTryRetarget(ins, rest), tail(rest)), refM, flagM, backM, x16OkP, copyM, acc, true);
    } else {
      return xaBeA64PeepPostLoopEx(rest, refM, flagM, backM, x16OkP, xaBeA64PeepPostCpStep(ins, copyM), cons(ins, acc), chg);
    }
  }
}

/** Backward-compatible wrapper around `xa-be-a64-peep-post-loop-ex`. */
export function xaBeA64PeepPostLoop(xs: unknown, flagM: unknown, acc: unknown): unknown {
  return tail(xaBeA64PeepPostLoopEx(xs, null, flagM, new Map(), null, null, acc, null));
}

/** True when `xs` holds any late branch, compare, bit-test, `adds`/`subs`, `mul-add`, or shift-ALU opportunity. */
export function xaBeA64PeepHasCmp0BrP(xs: unknown): unknown {
  if (((xs === null) || (tail(xs) === null))) {
    return null;
  } else if (al_truthy((() => {
    const ins = head(xs);
    const ins1 = head(tail(xs));
    const op = head(ins);
    const op1 = head(ins1);
    return (
      (al_eq(op, sym("cmp-i")) && (al_eq(op1, sym("bcond")) || al_eq(op1, sym("cset")))) ||
      (
        (
          al_eq(op, sym("tst-bm")) &&
          (al_equal(nth(3n, ins), 0n) && (al_eq(op1, sym("bcond")) || al_eq(op1, sym("cset"))))
        ) ||
        (
          (al_eq(op, sym("and-bm")) && (al_equal(nth(4n, ins), 0n) && al_eq(op1, sym("cmp-i")))) ||
          (
            (
              (al_eq(op, sym("orr-bm")) || al_eq(op, sym("movn"))) &&
              (al_equal(nth(1n, ins), 16n) && al_eq(op1, sym("cmp-r")))
            ) ||
            (
              (
                al_bool((!(xaBeA64PeepToAlus(op) === null))) &&
                (al_eq(op1, sym("cmp-i")) && al_equal(nth(2n, ins1), 0n))
              ) ||
              (
                (al_eq(op, sym("b")) && (al_eq(op1, sym("lbl")) && al_equal(head(tail(ins)), head(tail(ins1))))) ||
                (
                  al_eq(op, sym("bcond")) ||
                  (
                    al_eq(op, sym("cbz")) ||
                    (al_eq(op, sym("cbnz")) || (al_eq(op, sym("tbz")) || al_eq(op, sym("tbnz"))))
                  )
                )
              )
            )
          )
        )
      )
    );
  })())) {
    return true;
  } else {
    return xaBeA64PeepHasCmp0BrP(tail(xs));
  }
}

/** True when `xs` holds a self/dead/foldable move, zero-store, retargetable op, `mul-add`, shift-ALU, or frame reload pair. */
export function xaBeA64PeepHasMovStP(xs: unknown): unknown {
  if (((xs === null) || (tail(xs) === null))) {
    return null;
  } else if (al_truthy((() => {
    const ins = head(xs);
    const ins1 = head(tail(xs));
    const op = head(ins);
    if (al_eq(op, sym("mov-rr"))) {
      return true;
    } else if ((al_eq(op, sym("movz")) &&
      al_equal(nth(1n, ins), 16n) &&
      al_equal(nth(2n, ins), 0n) &&
      al_equal(nth(3n, ins), 0n) &&
      (al_eq(head(ins1), sym("str-x")) || al_eq(head(ins1), sym("stur-x"))))) {
      return true;
    } else if ((al_eq(op, sym("str-x")) || al_eq(op, sym("stur-x")))) {
      return al_bool((!(xaBeA64PeepStLdRep(ins, ins1) === null)));
    } else if (al_eq(op, sym("mul"))) {
      return (al_eq(head(ins1), sym("add-r")) || al_eq(head(ins1), sym("sub-r")));
    } else if ((al_eq(op, sym("csel")) && al_equal(nth(2n, ins), nth(3n, ins)))) {
      return true;
    } else if (((al_eq(op, sym("orr-r")) ||
        al_eq(op, sym("and-r")) ||
        al_eq(op, sym("eor-r")) ||
        al_eq(op, sym("sub-r"))) &&
      al_equal(nth(2n, ins), nth(3n, ins)))) {
      return true;
    } else if ((al_eq(op, sym("ubfm")) || al_eq(op, sym("sbfm")))) {
      return al_bool((!(xaBeA64PeepFoldShiftAluEx(ins, ins1, tail(tail(xs))) === null)));
    } else {
      return (al_eq(head(ins1), sym("mov-rr")) ? xaBeA64PeepSingleGprDefP(op) : null);
    }
  })())) {
    return true;
  } else {
    return xaBeA64PeepHasMovStP(tail(xs));
  }
}

/** Run bounded fixpoint (`<= rem` passes, exiting immediately when unchanged) of `xa-be-a64-peep-post-loop-ex`. */
// local
function xaBeA64PeepPostFix(ir: unknown, info: unknown, rem: unknown): unknown {
  if ((rem <= 0n)) {
    return ir;
  } else {
    const x16Ok = ((info === null) ? null : al_bool((!(al_truthy(xaBeA64PeepX16UeP(ir, null))))));
    const r = xaBeA64PeepPostLoopEx(ir, (al_truthy(info) ? nth(0n, info) : null), (al_truthy(info) ? nth(1n, info) : null), (al_truthy(info) ? nth(3n, info) : new Map()), x16Ok, null, null, null);
    if ((!al_truthy(head(r)))) {
      return ir;
    } else {
      const ir2 = tail(r);
      const info2 = (
        ((rem > 1n) && al_truthy(xaBeA64PeepHasCmp0BrP(ir2)))
          ? xaBeA64PeepLabelInfoEx(ir2, new Map(), new Map(), new Map(), new Map(), new Map())
          : null
      );
      return xaBeA64PeepPostFix(ir2, info2, al_wrap((rem - 1n)));
    }
  }
}

/**
 * Post-RA AArch64 peephole on a finished function IR list, run before LDP/STP pairing so new adjacencies pair:
 * deduplicates identical cold `(brk ...)` stubs, runs exact-liveness `cset`/`and-bit` + narrow-load `lsl #3` unscaling,
 * then runs a bounded fixpoint (`<= 4` passes) of late peepholes (copy-prop, retargets, reload forwarding, branch
 * inversion, `cbz`/`tbz`, `ccmp-i`, `adds`/`subs`, range/swidth/select/mul/shift).
 */
export function xaBeA64PeepPost(ir: unknown): unknown {
  const ir0 = xaBeA64PeepDedupTraps(ir);
  const liveP = xaBeA64PeepHasPostLiveP(ir0);
  const brP = (al_truthy(liveP) ? liveP : xaBeA64PeepHasCmp0BrP(ir0));
  if (((!al_truthy(brP)) && (!al_truthy(xaBeA64PeepHasMovStP(ir0))))) {
    return ir0;
  } else {
    const info0 = (
      al_truthy(brP)
        ? xaBeA64PeepLabelInfoEx(ir0, new Map(), new Map(), new Map(), new Map(), new Map())
        : null
    );
    const ir1 = (al_truthy(liveP) ? xaBeA64PeepPostLiveEx(ir0, nth(0n, info0), nth(1n, info0)) : ir0);
    const info1 = (
      al_eq(ir1, ir0)
        ? info0
        : xaBeA64PeepLabelInfoEx(ir1, new Map(), new Map(), new Map(), new Map(), new Map())
    );
    return xaBeA64PeepPostFix(ir1, info1, 4n);
  }
}

/** True when any integer operand in `args` equals `29` (x29) or `30` (x30), conservatively guarding leaf frame elision. */
// local
function xaBeA64PeepArgsHasFpLrP(args: unknown): unknown {
  if ((args === null)) {
    return null;
  } else if ((al_equal(head(args), 29n) || al_equal(head(args), 30n))) {
    return true;
  } else {
    return xaBeA64PeepArgsHasFpLrP(tail(args));
  }
}

/** True when `ins` reads or writes `x29`, `x30`, or `sp` (register `31` in SP-bearing operand positions), or is a call/indirect jump. */
// local
function xaBeA64PeepLeafUnsafeP(ins: unknown): unknown {
  const op = head(ins);
  if (al_truthy((() => {
    switch (op) {
      case sym("lbl"):
      case sym("b"):
      case sym("bcond"):
      case sym("bcond-far"):
      case sym("ret"):
      case sym("brk"):
      case sym("nop"):
      case sym("dmb-ish"):
      {
        return true;
      }
      default:
      {
        return null;
      }
    }
  })())) {
    return null;
  } else if (al_truthy((() => {
    switch (op) {
      case sym("bl"):
      case sym("blr"):
      case sym("svc"):
      case sym("br"):
      {
        return true;
      }
      default:
      {
        return null;
      }
    }
  })())) {
    return true;
  } else if (al_truthy(xaBeA64ChkNegFpP(ins))) {
    return true;
  } else if (al_truthy((() => {
    switch (op) {
      case sym("sub-i"):
      case sym("add-i"):
      case sym("sub-i12"):
      case sym("add-i12"):
      {
        return (al_equal(nth(1n, ins), 31n) || al_equal(nth(2n, ins), 31n));
      }
      case sym("ldr-x"):
      case sym("ldur-x"):
      case sym("str-x"):
      case sym("stur-x"):
      case sym("ldr-w"):
      case sym("ldur-w"):
      case sym("str-w"):
      case sym("stur-w"):
      case sym("ldr-h"):
      case sym("ldur-h"):
      case sym("str-h"):
      case sym("stur-h"):
      case sym("ldr-b"):
      case sym("ldur-b"):
      case sym("str-b"):
      case sym("stur-b"):
      case sym("ldr-d"):
      case sym("ldur-d"):
      case sym("str-d"):
      case sym("stur-d"):
      case sym("ldr-s"):
      case sym("ldur-s"):
      case sym("str-s"):
      case sym("stur-s"):
      case sym("ldr-q"):
      case sym("ldur-q"):
      case sym("str-q"):
      case sym("stur-q"):
      {
        return al_equal(nth(2n, ins), 31n);
      }
      case sym("stp-off"):
      case sym("ldp-off"):
      case sym("stp-pre"):
      case sym("ldp-post"):
      case sym("stp-d-off"):
      case sym("ldp-d-off"):
      case sym("stp-q-off"):
      case sym("ldp-q-off"):
      {
        return al_equal(nth(3n, ins), 31n);
      }
      case sym("mov-rr"):
      {
        return (al_equal(nth(1n, ins), 31n) || al_equal(nth(2n, ins), 31n));
      }
      default:
      {
        return null;
      }
    }
  })())) {
    return true;
  } else {
    switch (op) {
      case sym("movz"):
      case sym("movn"):
      case sym("movk"):
      case sym("add-i"):
      case sym("sub-i"):
      case sym("add-i12"):
      case sym("sub-i12"):
      case sym("adds-i"):
      case sym("subs-i"):
      case sym("adds-i12"):
      case sym("subs-i12"):
      case sym("cmp-i"):
      case sym("cmn-i"):
      case sym("cmp-i12"):
      case sym("cmn-i12"):
      case sym("ubfm"):
      case sym("sbfm"):
      case sym("and-bm"):
      case sym("and-bm0"):
      case sym("orr-bm"):
      case sym("orr-bm0"):
      case sym("eor-bm"):
      case sym("eor-bm0"):
      case sym("tst-bm"):
      case sym("tst-bm0"):
      case sym("ror-i32"):
      case sym("ror-i64"):
      case sym("add-r-lsl"):
      case sym("add-r-lsr"):
      case sym("add-r-asr"):
      case sym("sub-r-lsl"):
      case sym("sub-r-lsr"):
      case sym("sub-r-asr"):
      case sym("and-r-lsl"):
      case sym("and-r-lsr"):
      case sym("and-r-asr"):
      case sym("orr-r-lsl"):
      case sym("orr-r-lsr"):
      case sym("orr-r-asr"):
      case sym("eor-r-lsl"):
      case sym("eor-r-lsr"):
      case sym("eor-r-asr"):
      case sym("cmp-r-lsl"):
      case sym("cmp-r-lsr"):
      case sym("cmp-r-asr"):
      case sym("tst-r-lsl"):
      case sym("tst-r-lsr"):
      case sym("tst-r-asr"):
      case sym("tbz"):
      case sym("tbnz"):
      case sym("ldr-x"):
      case sym("ldur-x"):
      case sym("str-x"):
      case sym("stur-x"):
      case sym("ldr-w"):
      case sym("ldur-w"):
      case sym("str-w"):
      case sym("stur-w"):
      case sym("ldr-h"):
      case sym("ldur-h"):
      case sym("str-h"):
      case sym("stur-h"):
      case sym("ldr-b"):
      case sym("ldur-b"):
      case sym("str-b"):
      case sym("stur-b"):
      case sym("ldrsw-x"):
      case sym("ldursw-x"):
      case sym("ldrsh-x"):
      case sym("ldursh-x"):
      case sym("ldrsb-x"):
      case sym("ldursb-x"):
      case sym("ldr-rx"):
      case sym("ldr-rw"):
      case sym("ldrsw-rx"):
      case sym("ldr-rh"):
      case sym("ldrsh-rx"):
      case sym("ldr-rb"):
      case sym("ldrsb-rx"):
      case sym("str-rx"):
      case sym("str-rw"):
      case sym("str-rh"):
      case sym("str-rb"):
      case sym("ldr-rd"):
      case sym("ldr-rs"):
      case sym("ldr-rq"):
      case sym("str-rd"):
      case sym("str-rs"):
      case sym("str-rq"):
      {
        const r1 = nth(1n, ins);
        const r2 = (pairp(tail(tail(ins))) ? nth(2n, ins) : null);
        const r3 = (pairp(tail(tail(tail(ins)))) ? nth(3n, ins) : null);
        return (
          ((!(al_truthy((() => {
              switch (op) {
                case sym("ldr-rd"):
                case sym("ldr-rs"):
                case sym("ldr-rq"):
                case sym("str-rd"):
                case sym("str-rs"):
                case sym("str-rq"):
                {
                  return true;
                }
                default:
                {
                  return null;
                }
              }
            })()))) &&
            (al_equal(r1, 29n) || al_equal(r1, 30n)))
            ? true
            : (
              ((!(al_truthy((() => {
                  switch (op) {
                    case sym("movz"):
                    case sym("movn"):
                    case sym("movk"):
                    case sym("tbz"):
                    case sym("tbnz"):
                    case sym("cmp-i"):
                    case sym("cmn-i"):
                    case sym("cmp-i12"):
                    case sym("cmn-i12"):
                    {
                      return true;
                    }
                    default:
                    {
                      return null;
                    }
                  }
                })()))) &&
                (al_equal(r2, 29n) || al_equal(r2, 30n)))
                ? true
                : (
                  al_truthy((() => {
                    switch (op) {
                      case sym("add-r-lsl"):
                      case sym("add-r-lsr"):
                      case sym("add-r-asr"):
                      case sym("sub-r-lsl"):
                      case sym("sub-r-lsr"):
                      case sym("sub-r-asr"):
                      case sym("and-r-lsl"):
                      case sym("and-r-lsr"):
                      case sym("and-r-asr"):
                      case sym("orr-r-lsl"):
                      case sym("orr-r-lsr"):
                      case sym("orr-r-asr"):
                      case sym("eor-r-lsl"):
                      case sym("eor-r-lsr"):
                      case sym("eor-r-asr"):
                      case sym("ldr-rx"):
                      case sym("ldr-rw"):
                      case sym("ldrsw-rx"):
                      case sym("ldr-rh"):
                      case sym("ldrsh-rx"):
                      case sym("ldr-rb"):
                      case sym("ldrsb-rx"):
                      case sym("str-rx"):
                      case sym("str-rw"):
                      case sym("str-rh"):
                      case sym("str-rb"):
                      case sym("ldr-rd"):
                      case sym("ldr-rs"):
                      case sym("ldr-rq"):
                      case sym("str-rd"):
                      case sym("str-rs"):
                      case sym("str-rq"):
                      {
                        return true;
                      }
                      default:
                      {
                        return null;
                      }
                    }
                  })())
                    ? (al_equal(r3, 29n) || al_equal(r3, 30n))
                    : null
                )
            )
        );
      }
      case sym("fmov-di"):
      case sym("v-movi0"):
      case sym("fadd-d"):
      case sym("fsub-d"):
      case sym("fmul-d"):
      case sym("fdiv-d"):
      case sym("fsqrt-d"):
      case sym("frintm-d"):
      case sym("frintp-d"):
      case sym("frintz-d"):
      case sym("fmadd-d"):
      case sym("fmsub-d"):
      case sym("fcmp-d"):
      case sym("fcsel-d"):
      case sym("fmov-dd"):
      case sym("fadd-s"):
      case sym("fsub-s"):
      case sym("fmul-s"):
      case sym("fdiv-s"):
      case sym("fsqrt-s"):
      case sym("fmadd-s"):
      case sym("fmsub-s"):
      case sym("fcmp-s"):
      case sym("fmov-ss"):
      case sym("fcvt-ds"):
      case sym("fcvt-sd"):
      case sym("fcvt-sh"):
      case sym("fcvt-hs"):
      {
        return null;
      }
      case sym("ldr-d"):
      case sym("ldur-d"):
      case sym("str-d"):
      case sym("stur-d"):
      case sym("ldr-s"):
      case sym("ldur-s"):
      case sym("str-s"):
      case sym("stur-s"):
      case sym("ldr-q"):
      case sym("ldur-q"):
      case sym("str-q"):
      case sym("stur-q"):
      {
        return (al_equal(nth(2n, ins), 29n) || al_equal(nth(2n, ins), 30n));
      }
      case sym("fmov-dx"):
      case sym("fmov-sx"):
      case sym("scvtf-dx"):
      {
        return (al_equal(nth(2n, ins), 29n) || al_equal(nth(2n, ins), 30n));
      }
      case sym("fmov-xd"):
      case sym("fmov-xs"):
      case sym("fcvtzs-xd"):
      {
        return (al_equal(nth(1n, ins), 29n) || al_equal(nth(1n, ins), 30n));
      }
      default:
      {
        return xaBeA64PeepArgsHasFpLrP(tail(ins));
      }
    }
  }
}

/**
 * Scan `xs` for pure zero-call leaf frame elision: exactly one `stp x29,x30; mov x29,sp` prologue (with optional
 * empty 16B `sub sp,#16; stur xzr,[x29,#-8]`), matching `ldp x29,x30` epilogue(s), and zero calls or fp/lr/sp uses.
 */
// local
function xaBeA64PureLeafScan(xs: unknown, proCnt: unknown): unknown {
  if ((xs === null)) {
    return al_bool((proCnt === 1n));
  } else {
    const ins = head(xs);
    const r1 = tail(xs);
    if ((al_equal(ins, [sym("stp-pre"), 29n, 30n, 31n, -2n]) &&
      pairp(r1) &&
      al_equal(head(r1), [sym("mov-rr"), 29n, 31n]))) {
      if ((proCnt === 0n)) {
        const r2 = tail(r1);
        if ((pairp(r2) &&
          al_equal(head(r2), [sym("sub-i"), 31n, 31n, 16n]) &&
          pairp(tail(r2)) &&
          al_equal(head(tail(r2)), [sym("stur-x"), 31n, 29n, -8n]))) {
          return xaBeA64PureLeafScan(tail(tail(r2)), 1n);
        } else {
          return xaBeA64PureLeafScan(r2, 1n);
        }
      } else {
        return null;
      }
    } else if ((al_equal(ins, [sym("mov-rr"), 31n, 29n]) &&
      pairp(r1) &&
      al_equal(head(r1), [sym("ldp-post"), 29n, 30n, 31n, 2n]))) {
      if ((proCnt === 1n)) {
        return xaBeA64PureLeafScan(tail(r1), proCnt);
      } else {
        return null;
      }
    } else if (al_equal(ins, [sym("ldp-post"), 29n, 30n, 31n, 2n])) {
      if ((proCnt === 1n)) {
        return xaBeA64PureLeafScan(r1, proCnt);
      } else {
        return null;
      }
    } else if (al_truthy(xaBeA64PeepLeafUnsafeP(ins))) {
      return null;
    } else {
      return xaBeA64PureLeafScan(r1, proCnt);
    }
  }
}

/** Strip the validated pure zero-call leaf frame (`stp-pre`/`mov-rr 29 31`/optional empty 16B slot and `ldp-post`). */
// local
function xaBeA64PureLeafStrip(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const r1 = tail(xs);
    if ((al_equal(ins, [sym("stp-pre"), 29n, 30n, 31n, -2n]) &&
      pairp(r1) &&
      al_equal(head(r1), [sym("mov-rr"), 29n, 31n]))) {
      const r2 = tail(r1);
      if ((pairp(r2) &&
        al_equal(head(r2), [sym("sub-i"), 31n, 31n, 16n]) &&
        pairp(tail(r2)) &&
        al_equal(head(tail(r2)), [sym("stur-x"), 31n, 29n, -8n]))) {
        return xaBeA64PureLeafStrip(tail(tail(r2)), acc);
      } else {
        return xaBeA64PureLeafStrip(r2, acc);
      }
    } else if ((al_equal(ins, [sym("mov-rr"), 31n, 29n]) &&
      pairp(r1) &&
      al_equal(head(r1), [sym("ldp-post"), 29n, 30n, 31n, 2n]))) {
      return xaBeA64PureLeafStrip(tail(r1), acc);
    } else if (al_equal(ins, [sym("ldp-post"), 29n, 30n, 31n, 2n])) {
      return xaBeA64PureLeafStrip(r1, acc);
    } else {
      return xaBeA64PureLeafStrip(r1, cons(ins, acc));
    }
  }
}

/**
 * Fold `(add-i d s 1)` / `(neg-r d s)` / `(mvn-r d s)` + `(csel dst a b cc)` into one `csinc`/`csneg`/`csinv`
 * (caller verifies `d == dst` or `d` is dead after `csel`). Returns the fused instruction or nil.
 */
export function xaBeA64PeepFoldCselOp(ins: unknown, ins1: unknown): unknown {
  const op = head(ins);
  if ((!(al_eq(head(ins1), sym("csel")) && (xaBeA64CcCode(nth(4n, ins1)) < 14n)))) {
    return null;
  } else {
    const cop = ((al_eq(op, sym("add-i")) && al_equal(nth(3n, ins), 1n)) ? sym("csinc") : (al_eq(op, sym("neg-r")) ? sym("csneg") : (al_eq(op, sym("mvn-r")) ? sym("csinv") : null)));
    if (((cop === null) || (!(nth(1n, ins) < 31n)) || (!(nth(2n, ins) < 31n)))) {
      return null;
    } else {
      const d = nth(1n, ins);
      const s = nth(2n, ins);
      const dst = nth(1n, ins1);
      const a = nth(2n, ins1);
      const b = nth(3n, ins1);
      const cc = nth(4n, ins1);
      if ((al_equal(a, d) && (!(al_equal(b, d))) && (b < 31n))) {
        return [cop, dst, b, s, xaBeA64InvertCc(cc)];
      } else if ((al_equal(b, d) && (!(al_equal(a, d))) && (a < 31n))) {
        return [cop, dst, a, s, cc];
      } else {
        return null;
      }
    }
  }
}

/**
 * Elide unused `x29`/`x30` prologue/epilogue in pure zero-call `no-tc`+`noguard`+non-counted+non-fp-get leaves;
 * returns `ir` unchanged whenever any call, trap, or `x29`/`x30`/`sp` use exists (preserving all user backtraces).
 */
export function xaBeA64ElidePureLeafFrame(ir: unknown, noTcP: unknown, noguardP: unknown, countedP: unknown, hasFp: unknown): unknown {
  if ((al_truthy(noTcP) &&
    al_truthy(noguardP) &&
    (!al_truthy(countedP)) &&
    (!al_truthy(hasFp)) &&
    (!al_truthy(xaBeA64Tier2InP(ir))) &&
    al_truthy(xaBeA64PureLeafScan(ir, 0n)))) {
    return xaBeA64PureLeafStrip(ir, null);
  } else {
    return ir;
  }
}

/** AIR-L fixture for the NHR analysis: a leaf, a self-recursive fn, a caller of the leaf, an `hp` reader and its caller. */
export function xaBeA64NhrStSrc(): unknown {
  return "(air-module nhr_st (attrs privileged)\n    (func leaf ((a i64)) -> (i64) (attrs (effects) (caps))\n      (block entry ((a i64)) (= (r i64) (l.add a (i 1))) (ret r)))\n    (func rec ((a i64)) -> (i64) (attrs (effects trap) (caps))\n      (block entry ((a i64)) (= (r i64) (call (sym rec) a)) (ret r)))\n    (func mid ((a i64)) -> (i64) (attrs (effects trap) (caps))\n      (block entry ((a i64)) (= (r i64) (call (sym leaf) a)) (ret r)))\n    (func hpr ((a i64)) -> (i64) (attrs (effects hp) (caps) noguard)\n      (block entry ((a i64)) (= (h i64) (l.hp.get)) (ret h)))\n    (func up ((a i64)) -> (i64) (attrs (effects trap hp) (caps))\n      (block entry ((a i64)) (= (r i64) (call (sym hpr) a)) (ret r))))";
}

/** NHR analysis checks: transitive membership, pruning through an `hp` reader, and the local self-recursion check. */
export function xaBeA64NhrSelftest(): unknown {
  const pr = xaAirParseStr(xaBeA64NhrStSrc());
  const funcs = (al_truthy(head(pr)) ? xaAirModFuncs(tail(pr)) : null);
  const m = xaBeA64ComputeNhrFns(funcs);
  const byName = xaBeA64NhrStFind(funcs, "rec");
  const midFn = xaBeA64NhrStFind(funcs, "mid");
  return (
    (!(m === null))
      ? (
        m.has("leaf")
          ? (
            m.has("rec")
              ? (
                m.has("mid")
                  ? (
                    (!m.has("hpr"))
                      ? (
                        (!m.has("up"))
                          ? (
                            al_truthy(xaBeA64FnLocalNhrP(byName))
                              ? (
                                (!al_truthy(xaBeA64FnLocalNhrP(midFn)))
                                  ? (
                                    al_truthy(xaBeA64RtNhrP("rt_b_len"))
                                      ? (
                                        al_bool((!al_truthy(xaBeA64RtNhrP("rt_arena_enter")))) &&
                                        (
                                          al_bool((!al_truthy(xaBeA64RtNhrP("rt_w1d_in_nursery")))) &&
                                          al_bool((!al_truthy(xaBeA64RtNhrP("rt_alloc"))))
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
          )
          : null
      )
      : null
  );
}

/** Find the AIR function named `nm` in `funcs` (nil when absent). */
export function xaBeA64NhrStFind(funcs: unknown, nm: unknown): unknown {
  if ((funcs === null)) {
    return null;
  } else if (al_equal(al_str(xaAirFnName(head(funcs))), nm)) {
    return head(funcs);
  } else {
    return xaBeA64NhrStFind(tail(funcs), nm);
  }
}

/** f64 constant checks: VFP imm8 encodability (incl. the 2^-3..31 range edges) and the exact `fmov-di` encoding. */
export function xaBeA64FconstSelftest(): unknown {
  return (
    al_bool((xaBeA64FmovImm8(xaBeA64F64ToBits(f64(1n))) === 112n)) &&
    (
      al_bool((xaBeA64FmovImm8(xaBeA64F64ToBits(f64(3n))) === 8n)) &&
      (
        al_bool((xaBeA64FmovImm8(xaBeA64F64ToBits(f64(-2.5))) === 132n)) &&
        (
          al_bool((xaBeA64FmovImm8(xaBeA64F64ToBits(f64(0.125))) === 64n)) &&
          (
            al_bool((xaBeA64FmovImm8(xaBeA64F64ToBits(f64(31n))) === 63n)) &&
            (
              al_bool((xaBeA64FmovImm8(xaBeA64F64ToBits(f64(32n))) === -1n)) &&
              (
                al_bool((xaBeA64FmovImm8(xaBeA64F64ToBits(f64(0.0625))) === -1n)) &&
                (
                  al_bool((xaBeA64FmovImm8(0n) === -1n)) &&
                  (
                    al_bool((xaBeA64FmovImm8(xaBeA64F64ToBits(f64(0.1))) === -1n)) &&
                    (
                      al_bool((xaBeA64FmovImm8(xaBeA64F64ToBits(f64("inf"))) === -1n)) &&
                      (
                        al_bool((xaBeA64FmovImm8(xaBeA64U64ToI64(9223372036854775808n)) === -1n)) &&
                        (
                          al_equal(xaBeA64InstWord([sym("fmov-di"), 1n, 112n], 0n, null), 510529537n) &&
                          al_equal(xaBeA64InstWord([sym("fmov-di"), 31n, 132n], 0n, null), 510693407n)
                        )
                      )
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
 * Post-RA peephole checks: self/dead moves, frame reload forwarding (and non-frame refusal), cbz/cbnz fusion only with
 * dead flags on both paths, and `cset` sinking that stops at labels and `r` writers.
 */
export function xaBeA64PostPeepSelftest(): unknown {
  return (
    al_equal(xaBeA64PeepPost([[sym("mov-rr"), 3n, 3n], [sym("ret")]]), [[sym("ret")]]) &&
    (
      al_equal(xaBeA64PeepPost([[sym("mov-rr"), 4n, 5n], [sym("movz"), 4n, 1n, 0n], [sym("ret")]]), [[sym("movz"), 4n, 1n, 0n], [sym("ret")]]) &&
      (
        al_equal(xaBeA64PeepPost([[sym("mov-rr"), 4n, 5n], [sym("add-i"), 4n, 4n, 1n], [sym("ret")]]), [[sym("add-i"), 4n, 5n, 1n], [sym("ret")]]) &&
        (
          al_equal(xaBeA64PeepPost([[sym("mov-rr"), 4n, 5n], [sym("add-i"), 6n, 4n, 1n], [sym("ret")]]), [[sym("mov-rr"), 4n, 5n], [sym("add-i"), 6n, 4n, 1n], [sym("ret")]]) &&
          (
            al_equal(xaBeA64PeepPost([[sym("stur-x"), 5n, 29n, -24n], [sym("ldur-x"), 5n, 29n, -24n], [sym("ret")]]), [[sym("stur-x"), 5n, 29n, -24n], [sym("ret")]]) &&
            (
              al_equal(xaBeA64PeepPost([[sym("str-x"), 5n, 31n, 16n], [sym("ldr-x"), 6n, 31n, 16n], [sym("ret")]]), [[sym("str-x"), 5n, 31n, 16n], [sym("mov-rr"), 6n, 5n], [sym("ret")]]) &&
              (
                al_equal(xaBeA64PeepPost([[sym("stur-x"), 5n, 0n, 8n], [sym("ldur-x"), 6n, 0n, 8n], [sym("ret")]]), [[sym("stur-x"), 5n, 0n, 8n], [sym("ldur-x"), 6n, 0n, 8n], [sym("ret")]]) &&
                (
                  al_equal(xaBeA64PeepPost([[sym("stur-x"), 5n, 29n, -8n], [sym("ldur-x"), 6n, 29n, -16n], [sym("ret")]]), [[sym("stur-x"), 5n, 29n, -8n], [sym("ldur-x"), 6n, 29n, -16n], [sym("ret")]]) &&
                  (
                    al_equal(xaBeA64PeepPost([
                      [sym("cmp-i"), 3n, 0n],
                      [sym("bcond"), "eq", 7n],
                      [sym("movz"), 0n, 1n, 0n],
                      [sym("ret")],
                      [sym("lbl"), 7n],
                      [sym("movz"), 0n, 2n, 0n],
                      [sym("ret")]
                    ]), [
                      [sym("cbz"), 3n, 7n],
                      [sym("movz"), 0n, 1n, 0n],
                      [sym("ret")],
                      [sym("lbl"), 7n],
                      [sym("movz"), 0n, 2n, 0n],
                      [sym("ret")]
                    ]) &&
                    (
                      al_equal(xaBeA64PeepPost([
                        [sym("cmp-i"), 3n, 0n],
                        [sym("bcond"), "ne", 7n],
                        [sym("ret")],
                        [sym("lbl"), 7n],
                        [sym("movz"), 0n, 2n, 0n],
                        [sym("ret")]
                      ]), [[sym("cbnz"), 3n, 7n], [sym("ret")], [sym("lbl"), 7n], [sym("movz"), 0n, 2n, 0n], [sym("ret")]]) &&
                      (
                        al_equal(xaBeA64PeepPost([
                          [sym("cmp-i"), 3n, 0n],
                          [sym("bcond"), "eq", 7n],
                          [sym("ret")],
                          [sym("lbl"), 7n],
                          [sym("cset"), 0n, "eq"],
                          [sym("ret")]
                        ]), [
                          [sym("cmp-i"), 3n, 0n],
                          [sym("bcond"), "eq", 7n],
                          [sym("ret")],
                          [sym("lbl"), 7n],
                          [sym("cset"), 0n, "eq"],
                          [sym("ret")]
                        ]) &&
                        (
                          al_equal(xaBeA64PeepPost([
                            [sym("cmp-i"), 3n, 0n],
                            [sym("bcond"), "ne", 7n],
                            [sym("cset"), 0n, "eq"],
                            [sym("ret")],
                            [sym("lbl"), 7n],
                            [sym("ret")]
                          ]), [
                            [sym("cmp-i"), 3n, 0n],
                            [sym("bcond"), "ne", 7n],
                            [sym("cset"), 0n, "eq"],
                            [sym("ret")],
                            [sym("lbl"), 7n],
                            [sym("ret")]
                          ]) &&
                          (
                            al_equal(xaBeA64PeepPost([[sym("cmp-i"), 3n, 0n], [sym("bcond"), "lt", 7n], [sym("ret")], [sym("lbl"), 7n], [sym("ret")]]), [[sym("tbnz"), 3n, 63n, 7n], [sym("ret")], [sym("lbl"), 7n], [sym("ret")]]) &&
                            (
                              al_equal(xaBeA64PeepPost([[sym("cmp-i"), 3n, 0n], [sym("bcond"), "gt", 7n], [sym("ret")], [sym("lbl"), 7n], [sym("ret")]]), [[sym("cmp-i"), 3n, 0n], [sym("bcond"), "gt", 7n], [sym("ret")], [sym("lbl"), 7n], [sym("ret")]]) &&
                              (
                                al_equal(xaBeA64PeepPost([[sym("sub-i"), 1n, 2n, 8n], [sym("cmp-i"), 1n, 0n], [sym("cset"), 0n, "eq"], [sym("ret")]]), [[sym("subs-i"), 1n, 2n, 8n], [sym("cset"), 0n, "eq"], [sym("ret")]]) &&
                                (
                                  al_equal(xaBeA64PeepPost([[sym("sub-i"), 1n, 2n, 8n], [sym("cmp-i"), 1n, 0n], [sym("cset"), 0n, "lt"], [sym("ret")]]), [[sym("sub-i"), 1n, 2n, 8n], [sym("ubfm"), 0n, 1n, 63n, 63n], [sym("ret")]]) &&
                                  (
                                    al_equal(xaBeA64PeepPost([[sym("sub-i"), 1n, 2n, 8n], [sym("cmp-i"), 1n, 0n], [sym("csel"), 0n, 1n, 2n, "gt"], [sym("ret")]]), [[sym("sub-i"), 1n, 2n, 8n], [sym("cmp-i"), 1n, 0n], [sym("csel"), 0n, 1n, 2n, "gt"], [sym("ret")]]) &&
                                    (
                                      al_equal(xaBeA64PeepPre([
                                        [sym("fcmp-d"), 0n, 1n],
                                        [sym("cset"), 0n, "mi"],
                                        [sym("adr-ldr-x"), 1n, "rt_val_t"],
                                        [sym("movz"), 2n, 7n, 0n],
                                        [sym("cmp-i"), 0n, 0n],
                                        [sym("csel"), 0n, 1n, 2n, "ne"]
                                      ]), [
                                        [sym("fcmp-d"), 0n, 1n],
                                        [sym("adr-ldr-x"), 1n, "rt_val_t"],
                                        [sym("movz"), 2n, 7n, 0n],
                                        [sym("cset"), 0n, "mi"],
                                        [sym("cmp-i"), 0n, 0n],
                                        [sym("csel"), 0n, 1n, 2n, "ne"]
                                      ]) &&
                                      (
                                        al_equal(xaBeA64PeepPre([[sym("cset"), 0n, "mi"], [sym("lbl"), 9n], [sym("movz"), 2n, 7n, 0n], [sym("cmp-i"), 0n, 0n]]), [[sym("cset"), 0n, "mi"], [sym("lbl"), 9n], [sym("movz"), 2n, 7n, 0n], [sym("cmp-i"), 0n, 0n]]) &&
                                        (
                                          al_equal(xaBeA64PeepPre([[sym("cset"), 0n, "mi"], [sym("movz"), 0n, 7n, 0n], [sym("cmp-i"), 0n, 0n]]), [[sym("cset"), 0n, "mi"], [sym("movz"), 0n, 7n, 0n], [sym("cmp-i"), 0n, 0n]]) &&
                                          (
                                            al_equal(xaBeA64PeepPre([
                                              [sym("cset"), 0n, "eq"],
                                              [sym("add-i"), 2n, 1n, 1n],
                                              [sym("cmp-i"), 0n, 0n],
                                              [sym("csel"), 0n, 2n, 1n, "ne"]
                                            ]), [
                                              [sym("add-i"), 2n, 1n, 1n],
                                              [sym("cset"), 0n, "eq"],
                                              [sym("cmp-i"), 0n, 0n],
                                              [sym("csel"), 0n, 2n, 1n, "ne"]
                                            ]) &&
                                            (
                                              al_equal(xaBeA64PeepPre([
                                                [sym("cset"), 0n, "eq"],
                                                [sym("neg-r"), 2n, 1n],
                                                [sym("cmp-i"), 0n, 0n],
                                                [sym("csel"), 0n, 2n, 1n, "ne"]
                                              ]), [
                                                [sym("neg-r"), 2n, 1n],
                                                [sym("cset"), 0n, "eq"],
                                                [sym("cmp-i"), 0n, 0n],
                                                [sym("csel"), 0n, 2n, 1n, "ne"]
                                              ]) &&
                                              (
                                                al_equal(xaBeA64ElidePureLeafFrame([
                                                  [sym("lbl"), "f"],
                                                  [sym("stp-pre"), 29n, 30n, 31n, -2n],
                                                  [sym("mov-rr"), 29n, 31n],
                                                  [sym("sub-i"), 31n, 31n, 16n],
                                                  [sym("stur-x"), 31n, 29n, -8n],
                                                  [sym("add-i"), 0n, 0n, 1n],
                                                  [sym("mov-rr"), 31n, 29n],
                                                  [sym("ldp-post"), 29n, 30n, 31n, 2n],
                                                  [sym("ret")]
                                                ], true, true, null, null), [[sym("lbl"), "f"], [sym("add-i"), 0n, 0n, 1n], [sym("ret")]]) &&
                                                (
                                                  al_equal(xaBeA64ElidePureLeafFrame([
                                                    [sym("lbl"), "f"],
                                                    [sym("stp-pre"), 29n, 30n, 31n, -2n],
                                                    [sym("mov-rr"), 29n, 31n],
                                                    [sym("bl"), "g"],
                                                    [sym("ldp-post"), 29n, 30n, 31n, 2n],
                                                    [sym("ret")]
                                                  ], true, true, null, null), [
                                                    [sym("lbl"), "f"],
                                                    [sym("stp-pre"), 29n, 30n, 31n, -2n],
                                                    [sym("mov-rr"), 29n, 31n],
                                                    [sym("bl"), "g"],
                                                    [sym("ldp-post"), 29n, 30n, 31n, 2n],
                                                    [sym("ret")]
                                                  ]) &&
                                                  (
                                                    al_equal(xaBeA64ElidePureLeafFrame([
                                                      [sym("lbl"), "f"],
                                                      [sym("stp-pre"), 29n, 30n, 31n, -2n],
                                                      [sym("mov-rr"), 29n, 31n],
                                                      [sym("add-i"), 0n, 0n, 1n],
                                                      [sym("ldp-post"), 29n, 30n, 31n, 2n],
                                                      [sym("ret")]
                                                    ], null, true, null, null), [
                                                      [sym("lbl"), "f"],
                                                      [sym("stp-pre"), 29n, 30n, 31n, -2n],
                                                      [sym("mov-rr"), 29n, 31n],
                                                      [sym("add-i"), 0n, 0n, 1n],
                                                      [sym("ldp-post"), 29n, 30n, 31n, 2n],
                                                      [sym("ret")]
                                                    ]) &&
                                                    (
                                                      al_equal(xaBeA64PeepPairLdst(
                                                        [[sym("ldur-x"), 1n, 29n, -16n], [sym("ldur-x"), 2n, 29n, -8n], [sym("ret")]],
                                                        null
                                                      ), [[sym("ldp-off"), 1n, 2n, 29n, -2n], [sym("ret")]]) &&
                                                      (
                                                        al_equal(xaBeA64PeepPairLdst(
                                                          [[sym("str-d"), 0n, 31n, 16n], [sym("str-d"), 1n, 31n, 24n], [sym("ret")]],
                                                          null
                                                        ), [[sym("stp-d-off"), 0n, 1n, 31n, 2n], [sym("ret")]]) &&
                                                        (
                                                          al_equal(xaBeA64PeepPairLdst([[sym("ldr-x"), 0n, 0n, 0n], [sym("ldr-x"), 1n, 0n, 8n], [sym("ret")]], null), [[sym("ldr-x"), 0n, 0n, 0n], [sym("ldr-x"), 1n, 0n, 8n], [sym("ret")]]) &&
                                                          (
                                                            al_equal(xaBeA64PeepPairLdst([[sym("ldr-x"), 1n, 0n, 0n], [sym("ldr-x"), 1n, 0n, 8n], [sym("ret")]], null), [[sym("ldr-x"), 1n, 0n, 0n], [sym("ldr-x"), 1n, 0n, 8n], [sym("ret")]]) &&
                                                            al_equal(xaBeA64PeepPairLdst(
                                                              [[sym("ldr-x"), 1n, 0n, 512n], [sym("ldr-x"), 2n, 0n, 520n], [sym("ret")]],
                                                              null
                                                            ), [[sym("ldr-x"), 1n, 0n, 512n], [sym("ldr-x"), 2n, 0n, 520n], [sym("ret")]])
                                                          )
                                                        )
                                                      )
                                                    )
                                                  )
                                                )
                                              )
                                            )
                                          )
                                        )
                                      )
                                    )
                                  )
                                )
                              )
                            )
                          )
                        )
                      )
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

/** Parse one S-expression IR list on demand so selftest fixtures add zero static-quote cells to compiler startup. */
// local
function xaBeA64ParseIr(s: unknown): unknown {
  return head(xaStdParseLisp(s));
}

/**
 * Scalar codegen peephole checks: signed-width sbfm range fusion, ccmp-i short-circuit fusion (with live-NZCV refusal),
 * cold trap deduplication, framed epilogue merging, dead prologue nil-init folding, narrow-load unscaling, copy-prop,
 * orr-r tag-0 propagation, and user-fn-only `adr-ldr-x` CSE + `rt_*` startup safety.
 */
export function xaBeA64ScalarPeepSelftest(): unknown {
  return (
    al_equal(xaBeA64PeepPost(xaBeA64ParseIr("((lbl \"xfn_sw\") (orr-bm 16 31 33 32) (cmp-r 0 16) (bcond \"lt\" 9) (orr-bm 16 31 0 30) (cmp-r 0 16) (bcond \"gt\" 9) (ret) (lbl 9) (brk 0))")), xaBeA64ParseIr("((lbl \"xfn_sw\") (sbfm 16 0 0 31) (cmp-r 0 16) (bcond \"ne\" 9) (ret) (lbl 9) (brk 0))"))
      ? (
        al_equal(xaBeA64PeepPost(xaBeA64ParseIr("((cmp-i 0 32) (bcond \"eq\" 7) (cmp-i 0 9) (bcond \"eq\" 7) (movz 0 0 0) (ret) (lbl 7) (movz 0 1 0) (ret))")), xaBeA64ParseIr("((cmp-i 0 32) (ccmp-i 0 9 4 \"ne\") (bcond \"eq\" 7) (movz 0 0 0) (ret) (lbl 7) (movz 0 1 0) (ret))"))
          ? (
            al_equal(xaBeA64PeepPost(xaBeA64ParseIr("((tst-bm 0 0 2) (bcond \"ne\" 7) (cbz 1 7) (movz 0 1 0) (ret) (lbl 7) (movz 0 0 0) (ret))")), xaBeA64ParseIr("((tst-bm 0 0 2) (ccmp-i 1 0 4 \"eq\") (bcond \"eq\" 7) (movz 0 1 0) (ret) (lbl 7) (movz 0 0 0) (ret))"))
              ? (
                al_equal(xaBeA64PeepPost(xaBeA64ParseIr("((cmp-i 0 32) (bcond \"eq\" 7) (cmp-i 0 9) (bcond \"eq\" 7) (cset 0 \"eq\") (ret) (lbl 7) (ret))")), xaBeA64ParseIr("((cmp-i 0 32) (bcond \"eq\" 7) (cmp-i 0 9) (bcond \"eq\" 7) (cset 0 \"eq\") (ret) (lbl 7) (ret))"))
                  ? (
                    al_equal(xaBeA64PeepPost(xaBeA64ParseIr("((cbz 0 10) (cbz 1 11) (ret) (lbl 10) (bl \"rt_prim_oob\") (brk 0) (lbl 11) (bl \"rt_prim_oob\") (brk 0))")), xaBeA64ParseIr("((cbz 0 10) (cbz 1 10) (ret) (lbl 10) (bl \"rt_prim_oob\") (brk 0))"))
                      ? (
                        al_equal(xaBeA64PeepPairLdst(
                          xaBeA64ParseIr("((lbl \"xfn_ep\") (stp-off 16 22 29 -6) (mov-rr 19 0) (stur-x 1 29 -48) (cbz 0 20) (str-x 31 28 224) (ldp-off 20 19 29 -3) (mov-rr 31 29) (ldp-post 29 30 31 2) (ret) (lbl 20) (movz 0 7 0) (str-x 31 28 224) (ldp-off 20 19 29 -3) (mov-rr 31 29) (ldp-post 29 30 31 2) (ret))"),
                          null
                        ), xaBeA64ParseIr("((lbl \"xfn_ep\") (stp-off 1 22 29 -6) (mov-rr 19 0) (cbz 0 20) (lbl \".Ltm_xfn_ep_0\") (str-x 31 28 224) (ldp-off 20 19 29 -3) (mov-rr 31 29) (ldp-post 29 30 31 2) (ret) (lbl 20) (movz 0 7 0) (b \".Ltm_xfn_ep_0\"))"))
                          ? (
                            al_equal(xaBeA64PeepPost(xaBeA64ParseIr("((ldursw-x 8 0 131) (ubfm 8 8 61 60) (cmn-i 8 56) (bcond \"eq\" 8) (movz 0 0 0) (str-x 31 28 224) (ret) (lbl 8) (movz 0 8 0) (str-x 31 28 224) (ret))")), xaBeA64ParseIr("((ldursw-x 8 0 131) (cmn-i 8 7) (bcond \"eq\" 8) (movz 0 0 0) (str-x 31 28 224) (ret) (lbl 8) (movz 0 8 0) (str-x 31 28 224) (ret))"))
                              ? (
                                al_equal(xaBeA64PeepPost(xaBeA64ParseIr("((mov-rr 19 2) (mov-rr 20 0) (mov-rr 0 20) (mov-rr 2 19) (bl \"g\") (ret))")), xaBeA64ParseIr("((mov-rr 19 2) (mov-rr 20 0) (bl \"g\") (ret))"))
                                  ? (
                                    al_truthy((() => {
                                      const irMul = xaBeA64Peephole(xaBeA64ParseIr("((lbl \"xfn_m\") (orr-r 3 0 1) (tst-bm 3 0 2) (bcond \"ne\" 9) (sbfm 3 0 3 63) (mul 2 3 1) (and-bm 2 2 61 60) (mov-rr 0 2) (ret) (lbl 9) (brk 0))"));
                                      const irCse = xaBeA64Peephole(xaBeA64ParseIr("((lbl \"xfn_c\") (adr-ldr-x 0 \"rt_val_t\") (adr-ldr-x 1 \"rt_val_t\") (add-r 0 0 1) (ret))"));
                                      const irRt = xaBeA64Peephole(xaBeA64ParseIr("((lbl \"rt_w2p_intern_t\") (adr-ldr-x 3 \"rt_val_t\") (cbz 3 9) (cmp-i 3 7) (bcond \"ne\" 8) (lbl 9) (movz 0 0 0) (ret) (lbl 8) (mov-rr 0 3) (ret))"));
                                      return (
                                        (!(al_truthy(xaBeA64IrHasOpP(irMul, sym("and-bm")))))
                                          ? (
                                            al_truthy(xaBeA64IrHasExactOpP(irCse, [sym("mov-rr"), 1n, 0n]))
                                              ? (al_truthy(xaBeA64IrHasOpP(irRt, sym("cbz"))) ? xaBeA64IrHasOpP(irRt, sym("cmp-i")) : null)
                                              : null
                                          )
                                          : null
                                      );
                                    })())
                                      ? xaBeA64ScalarPeepAdvSelftest()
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
 * Adversarial regression checks covering jump-table/br CFG refusal, per-site live-x16 hoist safety, raw-mv x1 preservation,
 * target-live and-bit refusal, address-taken trap label preservation, stale copy-m swidth refusal, MV stp-off seen-clr, and reload copy-m.
 */
// local
function xaBeA64ScalarPeepAdvSelftest(): unknown {
  const irJtb = xaBeA64PeepPost(xaBeA64ParseIr("((lbl \"xfn_j\") (cbz 2 20) (movz 1 0 0) (lbl 5) (lbl \"xjtb_3\") (add-i 16 0 16) (ldr-rx 6 16 1 3) (add-i 1 1 1) (cmp-i 1 10) (bcond \"lt\" 5) (ret) (lbl 20) (adr-lbl 16 \"xjtbl_9\") (ldr-rx 16 16 3 1) (br 16))"));
  const irX16 = xaBeA64PeepPost(xaBeA64ParseIr("((lbl \"xfn_x16\") (movz 1 0 0) (lbl 5) (add-i 16 0 16) (ldr-rx 2 16 1 3) (ldr-rx 3 16 4 3) (add-i 16 0 16) (ldr-rx 6 16 7 3) (add-i 1 1 1) (cmp-i 1 10) (bcond \"lt\" 5) (add-r 0 2 3) (add-r 0 0 6) (ret))"));
  const irRmv = xaBeA64PeepPost(xaBeA64ParseIr("((lbl \"xfn_rmv\") (cmp-r 0 2) (cset 1 \"eq\") (cbz 1 7) (movz 0 1 0) (str-x 31 28 224) (ret) (lbl 7) (movz 0 2 0) (str-x 31 28 224) (ret))"));
  const irAb = xaBeA64PeepPost(xaBeA64ParseIr("((lbl \"xfn_ab\") (and-bm 16 3 63 0) (cmp-i 16 0) (bcond \"ne\" 7) (movz 16 5 0) (str-x 16 0 8) (ret) (lbl 7) (str-x 16 0 16) (ret))"));
  const irDt = xaBeA64PeepPost(xaBeA64ParseIr("((lbl \"xfn_dt\") (adr-lbl 5 8) (cbz 0 10) (cbz 1 11) (ret) (lbl 10) (bl \"rt_prim_oob\") (brk 0) (lbl 8) (lbl 11) (bl \"rt_prim_oob\") (brk 0) (lbl 12) (movz 0 9 0) (ret))"));
  const irSw = xaBeA64Peephole(xaBeA64ParseIr("((lbl \"xfn_swm\") (ldr-x 16 0 8) (mov-rr 17 16) (add-i 6 16 1) (movn 16 65535 0) (cmp-r 17 16) (bcond \"lt\" 9) (movz 16 65535 0) (cmp-r 17 16) (bcond \"gt\" 9) (add-r 0 17 6) (ret) (lbl 9) (brk 0))"));
  const irRl = xaBeA64PeepPost(xaBeA64ParseIr("((mov-rr 5 1) (stur-x 2 29 -24) (ldur-x 5 29 -24) (add-r 0 5 2) (mov-rr 5 1) (ret))"));
  const irMv = xaBeA64PeepDceRetarget(
    xaBeA64ParseIr("((lbl \"xfn_mv\") (bl \"xfn_h\") (str-x 31 28 224) (movz 1 336 0) (movz 16 2 0) (ldr-x 17 29 0) (stp-off 16 17 28 27) (ret))"),
    new Map(),
    null
  );
  const irFpLdp = xaBeA64PeepPairLdst(
    xaBeA64ParseIr("((ldr-x 30 29 8) (str-x 30 29 16) (ldr-x 29 29 0) (ret))"),
    null
  );
  const irFpInit1 = xaBeA64PeepPairLdst(
    xaBeA64ParseIr("((stp-off 16 16 29 -4) (ldr-x 29 29 0) (stur-x 0 29 -32) (ret))"),
    null
  );
  const irFpInit2 = xaBeA64PeepPairLdst(
    xaBeA64ParseIr("((stp-off 16 16 29 -4) (str-x 5 29 -28) (stur-x 0 29 -32) (ret))"),
    null
  );
  const irFpInit3 = xaBeA64PeepPairLdst(
    xaBeA64ParseIr("((stp-off 16 16 29 -4) (ldur-x 5 29 -28) (stur-x 0 29 -32) (ret))"),
    null
  );
  const irFpInit4 = xaBeA64PeepPairLdst(
    xaBeA64ParseIr("((stp-off 16 16 29 -4) (ldp-off 29 5 29 -2) (stur-x 0 29 -32) (ret))"),
    null
  );
  const irNilRef1 = xaBeA64PeepPostLoop(xaBeA64ParseIr("((tbz 0 63 10) (b 20) (lbl 10) (cmp-i 0 100) (bcond \"gt\" 20) (ret) (lbl 20) (ret))"), new Map(), null);
  const irNilRef2 = xaBeA64PeepPostLoop(xaBeA64ParseIr("((cmp-i 0 5) (bcond \"ge\" 10) (b 20) (lbl 10) (cmp-i 0 100) (bcond \"gt\" 20) (ret) (lbl 20) (ret))"), new Map(), null);
  const irC16 = xaBeA64PeepPairLdst(
    xaBeA64ParseIr("((lbl \"xfn_c16\") (ldur-x 16 29 -24) (str-x 16 28 216) (ldur-x 16 29 -16) (str-x 16 28 224) (ret))"),
    null
  );
  const irOv = xaBeA64PeepPairLdst(
    xaBeA64ParseIr("((lbl \"xfn_ov\") (movz 16 7 0) (stp-off 16 16 29 -4) (ldur-x 1 29 -28) (stur-x 0 29 -32) (ret))"),
    null
  );
  const irBlr = xaBeA64PeepDedupTraps(xaBeA64ParseIr("((cbz 0 10) (cbz 1 11) (ret) (lbl 10) (blr 2) (brk 0) (lbl 11) (blr 2) (brk 0))"));
  const irBlx = xaBeA64PeepDedupTraps(xaBeA64ParseIr("((cbz 0 10) (cbz 1 11) (ret) (lbl 10) (bl \"xfn_foo\") (brk 0) (lbl 11) (bl \"xfn_foo\") (brk 0))"));
  const irCtu = xaBeA64PeepDedupTraps(xaBeA64ParseIr("((stur-x 2 28 208) (cbz 0 10) (cbz 1 11) (ret) (lbl 10) (bl \"rt_prim_oob\") (brk 0) (lbl 11) (bl \"rt_prim_oob\") (brk 0))"));
  return (
    al_truthy(xaBeA64IrHasExactOpP(irJtb, [sym("add-i"), 16n, 0n, 16n]))
      ? (
        al_truthy(xaBeA64IrHasExactOpP(irX16, [sym("add-i"), 16n, 0n, 16n]))
          ? (
            al_truthy(xaBeA64IrHasExactOpP(irX16, [sym("ldr-rx"), 3n, 16n, 4n, 3n]))
              ? (
                al_truthy(xaBeA64IrHasExactOpP(irRmv, [sym("cset"), 1n, "eq"]))
                  ? (
                    al_truthy(xaBeA64IrHasExactOpP(irAb, [sym("and-bm"), 16n, 3n, 63n, 0n]))
                      ? (
                        al_truthy(xaBeA64IrHasExactOpP(irDt, [sym("lbl"), 11n]))
                          ? (
                            (!(al_truthy(xaBeA64IrHasExactOpP(irSw, [sym("cmp-r"), 16n, 16n]))))
                              ? (
                                al_truthy(xaBeA64IrHasExactOpP(irSw, [sym("cmp-r"), 17n, 16n]))
                                  ? (
                                    al_truthy(xaBeA64IrHasExactOpP(irRl, [sym("mov-rr"), 5n, 2n]))
                                      ? (
                                        al_truthy(xaBeA64IrHasExactOpP(irRl, [sym("mov-rr"), 5n, 1n]))
                                          ? (
                                            al_truthy(xaBeA64IrHasExactOpP(irMv, [sym("movz"), 1n, 336n, 0n]))
                                              ? (
                                                (!(al_truthy(xaBeA64IrHasOpP(irFpLdp, sym("ldp-off")))))
                                                  ? (
                                                    al_truthy(xaBeA64IrHasExactOpP(irFpInit1, [sym("stp-off"), 16n, 16n, 29n, -4n]))
                                                      ? (
                                                        al_truthy(xaBeA64IrHasExactOpP(irFpInit2, [sym("stp-off"), 16n, 16n, 29n, -4n]))
                                                          ? (
                                                            al_truthy(xaBeA64IrHasExactOpP(irFpInit3, [sym("stp-off"), 16n, 16n, 29n, -4n]))
                                                              ? (
                                                                al_truthy(xaBeA64IrHasExactOpP(irFpInit4, [sym("stp-off"), 16n, 16n, 29n, -4n]))
                                                                  ? (
                                                                    al_truthy(xaBeA64IrHasOpP(irNilRef1, sym("tbnz")))
                                                                      ? (
                                                                        al_truthy(xaBeA64IrHasOpP(irNilRef2, sym("cmp-i")))
                                                                          ? (
                                                                            (!(al_truthy(xaBeA64IrHasOpP(irC16, sym("stp-off")))))
                                                                              ? (
                                                                                al_truthy(xaBeA64IrHasExactOpP(irOv, [sym("stp-off"), 16n, 16n, 29n, -4n]))
                                                                                  ? (
                                                                                    al_truthy(xaBeA64IrHasExactOpP(irBlr, [sym("lbl"), 11n]))
                                                                                      ? (
                                                                                        al_truthy(xaBeA64IrHasExactOpP(irBlx, [sym("lbl"), 11n]))
                                                                                          ? (
                                                                                            al_truthy(xaBeA64IrHasExactOpP(irCtu, [sym("lbl"), 11n]))
                                                                                              ? (
                                                                                                al_bool((xaBeA64PeepFoldCselOp([sym("add-i"), 31n, 0n, 1n], [sym("csel"), 1n, 31n, 2n, "eq"]) === null)) &&
                                                                                                (
                                                                                                  al_bool((xaBeA64PeepFoldCselOp([sym("neg-r"), 31n, 0n], [sym("csel"), 1n, 31n, 2n, "eq"]) === null)) &&
                                                                                                  al_bool((xaBeA64PeepFoldCselOp([sym("mvn-r"), 31n, 0n], [sym("csel"), 1n, 2n, 31n, "eq"]) === null))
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
              )
              : null
          )
          : null
      )
      : null
  );
}

/** Combined P9 AArch64 peephole/NHR/f64-constant selftest returning t, or raising with the failing group's name. */
export function xaBeA64P9PeepSelftest(): unknown {
  if ((!al_truthy(xaBeA64FconstSelftest()))) {
    throw new Error("a64 P9 f64 constant selftest failed");
  } else if ((!al_truthy(xaBeA64PostPeepSelftest()))) {
    throw new Error("a64 P9 post-RA peephole selftest failed");
  } else if ((!al_truthy(xaBeA64ScalarPeepSelftest()))) {
    throw new Error("a64 scalar codegen peephole selftest failed");
  } else if ((!al_truthy(xaBeA64NhrSelftest()))) {
    throw new Error("a64 P9 NHR selftest failed");
  } else {
    return true;
  }
}

/** True when 64-bit integer multiply constant `c` lowers to a single ARMv8 ALU/shift instruction (`0`, `±1`, `2^k`, `2^k+1`, `1-2^k`). */
// local
function xaBeA64Mul1insnImmP(c: unknown): unknown {
  if ((al_equal(c, 0n) || al_equal(c, 1n) || al_equal(c, -1n))) {
    return true;
  } else if (((c >= 2n) && (c <= 576460752303423489n))) {
    return (
      (al_bool((c <= 576460752303423488n)) && al_bool(((c & al_wrap((c - 1n))) === 0n))) ||
      (al_bool((c > 2n)) && al_bool(((al_wrap((c - 1n)) & al_wrap((c - 2n))) === 0n)))
    );
  } else if (((c <= -3n) && (c >= -576460752303423487n))) {
    const m = al_wrap((1n - c));
    return al_bool(((m & al_wrap((m - 1n))) === 0n));
  } else {
    return null;
  }
}

// local
function xaBeA64HcImmWeight(op: unknown, idx: unknown, c: unknown): bigint {
  if (((!numberp(c)) || f64p(c))) {
    return 0n;
  } else if ((al_equal(op, "l.mul") || al_equal(op, "l.umulh") || al_equal(op, "l.mulh"))) {
    if ((al_equal(op, "l.mul") && al_truthy(xaBeA64Mul1insnImmP(c)))) {
      return 0n;
    } else if (((!(al_equal(op, "l.mul"))) && (!(idx === 1n)))) {
      return 0n;
    } else if (((c < 0n) || (c > 65535n))) {
      return 8n;
    } else if ((c > 1n)) {
      return 4n;
    } else {
      return 0n;
    }
  } else if (((al_equal(op, "l.udiv") || al_equal(op, "l.sdiv")) && (idx === 0n))) {
    if (((c < 0n) || (c > 65535n))) {
      return 6n;
    } else {
      return 0n;
    }
  } else if ((al_equal(op, "l.add") ||
    al_equal(op, "l.sub") ||
    al_equal(op, "l.lt") ||
    al_equal(op, "l.le") ||
    al_equal(op, "l.gt") ||
    al_equal(op, "l.ge") ||
    al_equal(op, "l.eq") ||
    al_equal(op, "l.ne"))) {
    if (((c >= 0n) && (c <= 4095n))) {
      return 0n;
    } else if (((c >= -4095n) && (c < 0n) && (!(al_equal(op, "l.sub") && (idx === 0n))))) {
      return 0n;
    } else if (((c < 0n) || (c > 65535n))) {
      return 6n;
    } else {
      return 2n;
    }
  } else if ((al_equal(op, "l.and") || al_equal(op, "l.or") || al_equal(op, "l.xor"))) {
    if ((al_equal(c, 0n) || al_equal(c, -1n) || (!(xaBeA64EncodeBitmask(c) === null)))) {
      return 0n;
    } else if (((c < 0n) || (c > 65535n))) {
      return 6n;
    } else {
      return 2n;
    }
  } else {
    return 0n;
  }
}

// local
function xaBeA64HcAddCnt(c: unknown, w: bigint, cntM: unknown, ks: unknown): unknown {
  if ((w <= 0n)) {
    return cons(cntM, ks);
  } else {
    const prev = (cntM.has(c) ? (cntM.get(c) ?? null) : 0n);
    const nks = ((prev === 0n) ? cons(c, ks) : ks);
    return cons(mapPut(cntM, c, al_wrap((prev + w))), nks);
  }
}

// local
function xaBeA64HcCountInsts(insts: readonly unknown[], i: bigint, n: bigint, valtbl: unknown, cntM: unknown, ks: unknown): unknown {
  if ((i >= n)) {
    return cons(cntM, ks);
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    const dsts = xaAirInstDsts(ins);
    const i64Ok = (
      pairp(dsts) &&
      (
        al_equal(al_str(xaAirVDstType(head(dsts))), "i64") ||
        (
          al_equal(al_str(xaAirVDstType(head(dsts))), "b1") &&
          (
            pairp(args) &&
            (
              pairp(tail(args)) &&
              (
                al_equal(al_str(xaAirVOpType(nth(0n, args), valtbl)), "i64") &&
                al_equal(al_str(xaAirVOpType(nth(1n, args), valtbl)), "i64")
              )
            )
          )
        )
      )
    );
    if (((!al_truthy(i64Ok)) ||
      (!pairp(args)) ||
      (!pairp(tail(args))) ||
      (al_equal(op, "l.add") && al_equal(nth(1n, args), [sym("imm-i"), 0n])))) {
      return xaBeA64HcCountInsts(insts, al_wrap((i + 1n)), n, valtbl, cntM, ks);
    } else {
      const a0 = nth(0n, args);
      const a1 = nth(1n, args);
      const r0 = (
        al_eq(xaAirVOpTag(a0), sym("imm-i"))
          ? xaBeA64HcAddCnt(xaAirVOpArg1(a0), xaBeA64HcImmWeight(op, 0n, xaAirVOpArg1(a0)), cntM, ks)
          : cons(cntM, ks)
      );
      const r1 = (
        al_eq(xaAirVOpTag(a1), sym("imm-i"))
          ? xaBeA64HcAddCnt(xaAirVOpArg1(a1), xaBeA64HcImmWeight(op, 1n, xaAirVOpArg1(a1)), head(r0), tail(r0))
          : r0
      );
      return xaBeA64HcCountInsts(insts, al_wrap((i + 1n)), n, valtbl, head(r1), tail(r1));
    }
  }
}

// local
function xaBeA64HcCountBlks(bids: unknown, bm: unknown, valtbl: unknown, cntM: unknown, ks: unknown): unknown {
  if ((bids === null)) {
    return cons(cntM, ks);
  } else {
    const iv = (bm.get(head(bids)) ?? null);
    const r = xaBeA64HcCountInsts(iv, 0n, al_len(iv), valtbl, cntM, ks);
    return xaBeA64HcCountBlks(tail(bids), bm, valtbl, head(r), tail(r));
  }
}

// local
function xaBeA64HcPickBest(ks: unknown, cntM: unknown, taken: unknown, bestK: unknown, bestW: bigint): unknown {
  if ((ks === null)) {
    return bestK;
  } else {
    const k = head(ks);
    const w = (cntM.get(k) ?? null);
    if (((!taken.has(k)) && (w > bestW))) {
      return xaBeA64HcPickBest(tail(ks), cntM, taken, k, w);
    } else {
      return xaBeA64HcPickBest(tail(ks), cntM, taken, bestK, bestW);
    }
  }
}

// local
function xaBeA64HcPickN(ks: unknown, cntM: unknown, valtbl: unknown, rem: bigint, id: bigint, km: unknown, insAcc: unknown): unknown {
  if ((rem <= 0n)) {
    return [km, reverse(insAcc), id];
  } else {
    const bk = xaBeA64HcPickBest(ks, cntM, km, null, 3n);
    if ((bk === null)) {
      return [km, reverse(insAcc), id];
    } else {
      const fr = xaAirOptFreshVar("_a64k_", id, valtbl);
      const vn = head(fr);
      const mi = xaAirMkInst([[vn, "i64"]], "l.add", [[sym("imm-i"), bk], [sym("imm-i"), 0n]], null, null, null);
      return xaBeA64HcPickN(ks, cntM, valtbl, al_wrap((rem - 1n)), tail(fr), mapPut(km, bk, vn), cons(mi, insAcc));
    }
  }
}

// local
function xaBeA64HcRwInsts(insts: readonly unknown[], i: bigint, n: bigint, valtbl: unknown, km: unknown, acc: unknown, chg: unknown): unknown {
  if ((i >= n)) {
    if (al_truthy(chg)) {
      return xaAirListToVec(reverse(acc));
    } else {
      return null;
    }
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    const dsts = xaAirInstDsts(ins);
    const i64Ok = (
      pairp(dsts) &&
      (
        al_equal(al_str(xaAirVDstType(head(dsts))), "i64") ||
        (
          al_equal(al_str(xaAirVDstType(head(dsts))), "b1") &&
          (
            pairp(args) &&
            (
              pairp(tail(args)) &&
              (
                al_equal(al_str(xaAirVOpType(nth(0n, args), valtbl)), "i64") &&
                al_equal(al_str(xaAirVOpType(nth(1n, args), valtbl)), "i64")
              )
            )
          )
        )
      )
    );
    if (((!al_truthy(i64Ok)) ||
      (!pairp(args)) ||
      (!pairp(tail(args))) ||
      (al_equal(op, "l.add") && al_equal(nth(1n, args), [sym("imm-i"), 0n])))) {
      return xaBeA64HcRwInsts(insts, al_wrap((i + 1n)), n, valtbl, km, cons(ins, acc), chg);
    } else {
      const a0 = nth(0n, args);
      const a1 = nth(1n, args);
      const h0 = (
        al_eq(xaAirVOpTag(a0), sym("imm-i")) &&
        (
          al_bool((xaBeA64HcImmWeight(op, 0n, xaAirVOpArg1(a0)) > 0n)) &&
          al_bool(km.has(xaAirVOpArg1(a0)))
        )
      );
      const h1 = (
        al_eq(xaAirVOpTag(a1), sym("imm-i")) &&
        (
          al_bool((xaBeA64HcImmWeight(op, 1n, xaAirVOpArg1(a1)) > 0n)) &&
          al_bool(km.has(xaAirVOpArg1(a1)))
        )
      );
      if ((al_truthy(h0) || al_truthy(h1))) {
        const na0 = (al_truthy(h0) ? [sym("var"), (km.get(xaAirVOpArg1(a0)) ?? null)] : a0);
        const na1 = (al_truthy(h1) ? [sym("var"), (km.get(xaAirVOpArg1(a1)) ?? null)] : a1);
        const nins = xaAirMkInst(
          dsts,
          xaAirInstOp(ins),
          cons(na0, cons(na1, tail(tail(args)))),
          xaAirInstFacts(ins),
          xaAirInstSrc(ins),
          xaAirInstAttrs(ins)
        );
        return xaBeA64HcRwInsts(insts, al_wrap((i + 1n)), n, valtbl, km, cons(nins, acc), true);
      } else {
        return xaBeA64HcRwInsts(insts, al_wrap((i + 1n)), n, valtbl, km, cons(ins, acc), chg);
      }
    }
  }
}

// local
function xaBeA64HcRwBlks(bids: unknown, bm: unknown, valtbl: unknown, km: unknown): unknown {
  if ((bids === null)) {
    return bm;
  } else {
    const b = head(bids);
    const iv = (bm.get(b) ?? null);
    const nv = xaBeA64HcRwInsts(iv, 0n, al_len(iv), valtbl, km, null, null);
    return xaBeA64HcRwBlks(tail(bids), ((nv === null) ? bm : mapPut(bm, b, nv)), valtbl, km);
  }
}

/** Append hoisted preheader instructions `pins` to `pv`, placing them before a trailing `b1` compare feeding `blk`'s `br`. */
// local
function xaBeA64HcAppendPre(pv: unknown, blk: unknown, pins: unknown): unknown {
  const n = al_len(pv);
  const tm = xaAirBlkTerm(blk);
  const brVar = (
    ((n > 0n) &&
      (!(tm === null)) &&
      al_equal(al_str(xaAirTermOp(tm)), "br") &&
      pairp(xaAirTermArgs(tm)) &&
      al_eq(xaAirVOpTag(head(xaAirTermArgs(tm))), sym("var")))
      ? xaAirVOpArg1(head(xaAirTermArgs(tm)))
      : null
  );
  const last = ((brVar === null) ? null : al_vec_ref(pv, al_wrap((n - 1n))));
  const ldsts = ((last === null) ? null : xaAirInstDsts(last));
  const keepLast = (
    al_bool((!(brVar === null))) &&
    (
      pairp(ldsts) &&
      (
        al_bool((tail(ldsts) === null)) &&
        (al_equal(nth(0n, head(ldsts)), brVar) && al_equal(al_str(nth(1n, head(ldsts))), "b1"))
      )
    )
  );
  if (al_truthy(keepLast)) {
    return xaAirOptLicmVecAppend(pv, 0n, al_wrap((n - 1n)), xaAppendFast(pins, [last]), null);
  } else {
    return xaAirOptLicmVecAppend(pv, 0n, n, pins, null);
  }
}

// local
function xaBeA64HcLoops(hdrs: unknown, hm: unknown, predsM: unknown, rn: unknown, rpo: unknown, blocks: unknown, blkidx: unknown, valtbl: unknown, bm: unknown, entryIns: unknown, id: bigint, chg: unknown): unknown {
  if ((hdrs === null)) {
    return [bm, entryIns, id, chg];
  } else {
    const h = head(hdrs);
    const li = xaAirOptLicmLoopInfo(h, hm, predsM, rn, rpo, bm, blocks, blkidx, valtbl);
    const bids = nth(1n, li);
    const pre = nth(2n, li);
    if (((pre === null) || (!(al_truthy(xaAirOptLhLoopSafeP(bids, bm)))))) {
      return xaBeA64HcLoops(tail(hdrs), hm, predsM, rn, rpo, blocks, blkidx, valtbl, bm, entryIns, id, chg);
    } else {
      const cr = xaBeA64HcCountBlks(bids, bm, valtbl, new Map(), null);
      const pr = xaBeA64HcPickN(tail(cr), head(cr), valtbl, 6n, id, new Map(), null);
      const km = nth(0n, pr);
      const pins = nth(1n, pr);
      const id1 = nth(2n, pr);
      if ((pins === null)) {
        return xaBeA64HcLoops(tail(hdrs), hm, predsM, rn, rpo, blocks, blkidx, valtbl, bm, entryIns, id1, chg);
      } else {
        const bm1 = xaBeA64HcRwBlks(bids, bm, valtbl, km);
        if (al_eq(pre, sym("entry"))) {
          return xaBeA64HcLoops(tail(hdrs), hm, predsM, rn, rpo, blocks, blkidx, valtbl, bm1, xaAppendFast(entryIns, pins), id1, true);
        } else {
          const pv = (bm1.get(pre) ?? null);
          const npv = xaBeA64HcAppendPre(pv, al_vec_ref(blocks, pre), pins);
          return xaBeA64HcLoops(tail(hdrs), hm, predsM, rn, rpo, blocks, blkidx, valtbl, mapPut(bm1, pre, npv), entryIns, id1, true);
        }
      }
    }
  }
}

/** Hoist up to 6 multi-instruction / >12-bit immediates out of call-free natural loops on AArch64. */
export function xaBeA64HoistLoopConsts(fn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = (vecp(blocks) ? al_len(blocks) : 0n);
  const blkidx = xaAirFnBlkidx(fn);
  if (((nb <= 1n) ||
    (blkidx === null) ||
    al_truthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "isr")) ||
    (!(al_truthy(xaAirOptLicmHasRetreatP(blocks, 0n, nb, blkidx)))) ||
    al_truthy(xaAirOptHasHandlerP(blocks, 0n, nb)) ||
    al_truthy(xaAirOptRpoHasHcaseP(xaAirOptLicmIota(0n, nb, null), blocks)))) {
    return fn;
  } else {
    const valtbl = xaAirFnValtbl(fn);
    const pri = xaAirOptBlksPri(blocks, blkidx);
    const predsM = nth(0n, pri);
    const rpo = nth(1n, pri);
    const idom = nth(2n, pri);
    const hm = xaAirOptLicmBackedges(rpo, blocks, blkidx, idom, new Map());
    if ((al_len(hm) === 0n)) {
      return fn;
    } else {
      const rn = xaAirOptBuildRpoNum(rpo, 0n, new Map());
      const bm0 = xaAirOptLicmBmInit(blocks, 0n, nb, new Map());
      const hdrs = xaAirOptLicmHeaders(rpo, hm, null);
      const res = xaBeA64HcLoops(hdrs, hm, predsM, rn, rpo, blocks, blkidx, valtbl, bm0, null, 0n, null);
      if ((!(al_truthy(nth(3n, res))))) {
        return fn;
      } else {
        const blks = xaAirOptLicmBlksFromBm(blocks, 0n, nb, nth(0n, res), null);
        const blks2 = ((nth(1n, res) === null) ? blks : xaAirOptLicmEntryPre(blks, nth(1n, res), blkidx, valtbl));
        return xaAirOptRebuildFn(fn, xaAirListToVec(blks2));
      }
    }
  }
}

/**
 * Owners of the final IR of a dump compile (`ev-p`): `o0` are the owners of the first list of `irs` (the stripped
 * emitted IR), carried through each consecutive pair of `irs` (one post-emission pass's input and output) by
 * xa-be-a64-own-step; nil when not `ev-p`.
 */
export function xaBeA64OwnChain(evP: unknown, o0: unknown, irs: unknown): unknown {
  if ((!al_truthy(evP))) {
    return null;
  } else if (((irs === null) || (tail(irs) === null))) {
    return o0;
  } else {
    return xaBeA64OwnChain(evP, xaBeA64OwnStep(head(irs), o0, head(tail(irs))), tail(irs));
  }
}

/**
 * Owners of the output `out` of one pass from its input `in` (owners `oin`, all lists): the same list keeps them, else
 * each output instruction is matched to the input object it is (xa-be-a64-own-match) and the unmatched runs are
 * assigned by xa-be-a64-own-runs.
 */
export function xaBeA64OwnStep(in_: unknown, oin: unknown, out: unknown): unknown {
  if (al_eq(in_, out)) {
    return oin;
  } else {
    const iv = xaAirListToVec(in_);
    const ov = xaAirListToVec(oin);
    const xv = xaAirListToVec(out);
    const m = xaAirListToVec(xaBeA64OwnMatch(xv, 0n, al_len(xv), iv, 0n, al_len(iv), null));
    return xaBeA64OwnRuns(m, 0n, al_len(m), xv, iv, ov, -1n, xaBeA64OwnUsed(m, 0n, al_len(m), new Map()), null);
  }
}

/**
 * Input index of each output instruction xv[j, n) (input cursor `p`, `ni` input instructions), on `acc` reversed: the
 * object `eq` to it ahead of the cursor (128 ahead first, then the rest; the cursor moves past it), else behind the
 * cursor (code a pass moved up; the cursor stays), else -1 (a new object).
 */
export function xaBeA64OwnMatch(xv: unknown, j: unknown, n: unknown, iv: unknown, p: unknown, ni: unknown, acc: unknown): unknown {
  if ((j >= n)) {
    return reverse(acc);
  } else {
    const ins = al_at(xv, j);
    const w = ((al_wrap((p + 128n)) < ni) ? al_wrap((p + 128n)) : ni);
    const q0 = xaBeA64EvFind(ins, iv, p, w);
    const q1 = ((q0 >= 0n) ? q0 : xaBeA64EvFind(ins, iv, w, ni));
    const q = ((q1 >= 0n) ? q1 : xaBeA64EvFind(ins, iv, 0n, p));
    return xaBeA64OwnMatch(xv, al_wrap((j + 1n)), n, iv, ((q1 >= 0n) ? al_wrap((q1 + 1n)) : p), ni, cons(q, acc));
  }
}

/** Set (map) of the input indices m[j, n) matched by some output instruction (kept or moved code). */
export function xaBeA64OwnUsed(m: unknown, j: unknown, n: unknown, acc: unknown): unknown {
  if ((j >= n)) {
    return acc;
  } else if ((al_at(m, j) >= 0n)) {
    return xaBeA64OwnUsed(m, al_wrap((j + 1n)), n, mapPut(acc, al_at(m, j), true));
  } else {
    return xaBeA64OwnUsed(m, al_wrap((j + 1n)), n, acc);
  }
}

/**
 * Owners of the output instructions m[j, n) (`m[j]`: input index or -1; `xv` / `iv` the output / input instructions,
 * `ov` the input owners; `pa` the input index of the last forward match; `used` the matched input indices), on `acc`
 * reversed. A run of new objects between forward matches `pa` and `qb` replaced the input instructions D of (pa, qb)
 * that no output instruction is (code the pass moved elsewhere is not replaced); xa-be-a64-own-new-run assigns them.
 */
export function xaBeA64OwnRuns(m: unknown, j: unknown, n: unknown, xv: unknown, iv: unknown, ov: unknown, pa: unknown, used: unknown, acc: unknown): unknown {
  if ((j >= n)) {
    return reverse(acc);
  } else if ((al_at(m, j) >= 0n)) {
    return xaBeA64OwnRuns(m, al_wrap((j + 1n)), n, xv, iv, ov, ((al_at(m, j) > pa) ? al_at(m, j) : pa), used, cons(al_at(ov, al_at(m, j)), acc));
  } else {
    const e = xaBeA64OwnRunEnd(m, j, n);
    const qb = ((e < n) ? xaBeA64OwnNextFwd(m, e, n, pa, al_len(ov)) : al_len(ov));
    const dv = xaAirListToVec(xaBeA64OwnUnused(al_wrap((qb - 1n)), pa, used, null));
    const nd = al_len(dv);
    const one = ((nd > 0n) ? xaBeA64OwnUniq(ov, dv, 0n, al_at(ov, al_at(dv, 0n))) : null);
    return xaBeA64OwnRuns(m, e, n, xv, iv, ov, pa, used, xaBeA64OwnNewRun(xv, j, j, e, iv, ov, dv, ((nd === al_wrap((e - j))) ? 0n : -1n), (((one === null) || (al_wrap((e - j)) > al_wrap((al_wrap((2n * nd)) + 2n)))) ? null : head(one)), acc, al_bool((al_wrap((e - j)) > al_wrap((al_wrap((2n * nd)) + 2n))))));
  }
}

/**
 * Owners of the new instructions xv[j, e) replacing the input instructions `dv`, on `acc`: a label is unowned (fill
 * gives it the code after it); a multi-instruction fused branch keeps the hot AIR owner of the branch it replaced in
 * `dv` (leaving 1-for-1 shrink-wrap retargets and inserted branches nil); a diamond `csel`/`csinc`/`csinv`/`csneg`
 * appended after a kept arm instruction (`dv` empty or deleted join labels only) inherits that arm's hot AIR owner so
 * it is not attributed to the join block; else position `i` of a one-for-one rewrite (`i >= 0`) of the same opcode
 * takes its input's owner, else D's single owner `one`, else xa-be-a64-own-source (`j0`: the run's first new
 * instruction; for a run far longer than the code it replaced, `long-p`, only an instruction of an opcode D holds takes
 * an owner).
 */
export function xaBeA64OwnNewRun(xv: unknown, j0: unknown, j: unknown, e: unknown, iv: unknown, ov: unknown, dv: unknown, i: unknown, one: unknown, acc: unknown, longP: unknown): unknown {
  if ((j >= e)) {
    return acc;
  } else {
    const ins = al_at(xv, j);
    const po = (pairp(acc) ? head(acc) : null);
    return xaBeA64OwnNewRun(xv, j0, al_wrap((j + 1n)), e, iv, ov, dv, ((i >= 0n) ? al_wrap((i + 1n)) : i), one, cons(
      (al_eq(head(ins), sym("lbl")) ? null : (al_truthy(xaBeA64EvBrP(ins)) ? (
        ((!al_truthy(longP)) && (al_wrap((e - j0)) === 1n) && (al_len(dv) > 1n))
          ? xaBeA64OwnBrOwner(iv, ov, dv, po)
          : null
      ) : (((al_wrap((j + 1n)) < e) &&
        al_truthy(member(
          head(al_at(xv, al_wrap((j + 1n)))),
          [sym("cmp-i"), sym("cmp-r"), sym("cmn-i"), sym("tst-bm")]
        )) &&
        pairp(xaBeA64EvDstRegs(ins)) &&
        al_truthy(xaBeA64EvScratchOnlyP(xaBeA64EvDstRegs(ins)))) ? null : ((al_truthy(member(head(ins), [sym("csel"), sym("csinc"), sym("csinv"), sym("csneg")])) &&
        al_truthy(xaBeA64OwnAllLblsP(iv, dv, 0n)) &&
        vecp(po) &&
        (!(al_truthy(al_at(po, 2n)))) &&
        (al_at(po, 0n) >= 0n)) ? po : (((i >= 0n) && al_eq(head(al_at(iv, al_at(dv, i))), head(ins))) ? al_at(ov, al_at(dv, i)) : ((!(one === null)) ? one : ((al_len(dv) === 0n) ? null : ((al_truthy(longP) && (xaBeA64OwnNthOp(head(ins), iv, dv, 0n, 0n) < 0n)) ? null : al_at(ov, xaBeA64OwnSource(ins, iv, dv, xaBeA64OwnOpCount(xv, j0, j, head(ins), 0n))))))))))),
      acc
    ), longP);
  }
}

/** True when every input instruction in dv[i, ..) is a label (no real instruction was replaced in `(pa, qb)`). */
export function xaBeA64OwnAllLblsP(iv: unknown, dv: unknown, i: unknown): unknown {
  if ((i >= al_len(dv))) {
    return true;
  } else if ((!(al_eq(head(al_at(iv, al_at(dv, i))), sym("lbl"))))) {
    return null;
  } else {
    return xaBeA64OwnAllLblsP(iv, dv, al_wrap((i + 1n)));
  }
}

/**
 * Hot AIR owner of the branch in `dv` that a fused or retargeted branch replaced: prefer the last hot branch in `dv`
 * sharing the preceding owner `po`'s block, else the unique block's last hot branch in `dv`, else nil.
 */
export function xaBeA64OwnBrOwner(iv: unknown, ov: unknown, dv: unknown, po: unknown): unknown {
  const pblk = ((vecp(po) && (!(al_truthy(al_at(po, 2n)))) && (al_at(po, 0n) >= 0n)) ? al_at(po, 0n) : -1n);
  const same = ((pblk >= 0n) ? xaBeA64OwnLastBrBlk(iv, ov, dv, al_len(dv), pblk) : null);
  if ((!(same === null))) {
    return same;
  } else {
    return xaBeA64OwnUniqBr(iv, ov, dv, 0n, al_len(dv), null);
  }
}

/** Last hot AIR-owned branch in dv[0, e) whose block id equals `blk`, or nil. */
export function xaBeA64OwnLastBrBlk(iv: unknown, ov: unknown, dv: unknown, e: unknown, blk: unknown): unknown {
  if ((e <= 0n)) {
    return null;
  } else {
    const k = al_at(dv, al_wrap((e - 1n)));
    const o = al_at(ov, k);
    if ((al_truthy(xaBeA64EvBrP(al_at(iv, k))) &&
      vecp(o) &&
      (!(al_truthy(al_at(o, 2n)))) &&
      (al_at(o, 0n) === blk))) {
      return o;
    } else {
      return xaBeA64OwnLastBrBlk(iv, ov, dv, al_wrap((e - 1n)), blk);
    }
  }
}

/** Last hot AIR-owned branch in dv[i, n) when every hot AIR-owned branch in `dv` shares one block (`best`), else nil. */
export function xaBeA64OwnUniqBr(iv: unknown, ov: unknown, dv: unknown, i: unknown, n: unknown, best: unknown): unknown {
  if ((i >= n)) {
    return best;
  } else {
    const k = al_at(dv, i);
    const o = al_at(ov, k);
    if ((al_truthy(xaBeA64EvBrP(al_at(iv, k))) &&
      vecp(o) &&
      (!(al_truthy(al_at(o, 2n)))) &&
      (al_at(o, 0n) >= 0n))) {
      if (((best === null) || (al_at(o, 0n) === al_at(best, 0n)))) {
        return xaBeA64OwnUniqBr(iv, ov, dv, al_wrap((i + 1n)), n, o);
      } else {
        return null;
      }
    } else {
      return xaBeA64OwnUniqBr(iv, ov, dv, al_wrap((i + 1n)), n, best);
    }
  }
}

/** True when every register name of `rs` is the scratch `x16` or `x17`. */
export function xaBeA64EvScratchOnlyP(rs: unknown): unknown {
  if ((rs === null)) {
    return true;
  } else if (al_truthy(member(head(rs), ["x16", "x17"]))) {
    return xaBeA64EvScratchOnlyP(tail(rs));
  } else {
    return null;
  }
}

/** Number of the instructions of xv[j, e) with opcode `op`, plus `k`. */
export function xaBeA64OwnOpCount(xv: unknown, j: unknown, e: unknown, op: unknown, k: unknown): unknown {
  if ((j >= e)) {
    return k;
  } else if (al_eq(head(al_at(xv, j)), op)) {
    return xaBeA64OwnOpCount(xv, al_wrap((j + 1n)), e, op, al_wrap((k + 1n)));
  } else {
    return xaBeA64OwnOpCount(xv, al_wrap((j + 1n)), e, op, k);
  }
}

/** Input indices of (lo, i] that no output instruction matched (`used`), ascending, on `acc`. */
export function xaBeA64OwnUnused(i: unknown, lo: unknown, used: unknown, acc: unknown): unknown {
  if ((i <= lo)) {
    return acc;
  } else if (used.has(i)) {
    return xaBeA64OwnUnused(al_wrap((i - 1n)), lo, used, acc);
  } else {
    return xaBeA64OwnUnused(al_wrap((i - 1n)), lo, used, cons(i, acc));
  }
}

/**
 * Input index among the non-empty `dv` of the instruction a new instruction `ins` was rewritten from: for a register
 * move, the last writing its destination (a move a pass adds restores a register whose value the replaced code
 * computed, such as a shrink-wrap restore of a renamed prefix temporary); else the last of the same opcode writing the
 * same register (a forwarded reload); else the `nth`
 * instruction of the same opcode (`nth`: the earlier new instructions of that opcode in the run; several fused
 * computations keep their order), else the last of the same opcode (a fused computation keeps the opcode of the
 * instruction computing its value; the moves around it are glue), else the last writing `ins`'s first destination
 * register (a pair load of two loads, a fused move), else the first.
 */
export function xaBeA64OwnSource(ins: unknown, iv: unknown, dv: unknown, nth: unknown): unknown {
  const ds = xaBeA64EvDstRegs(ins);
  const kw = ((ds === null) ? -1n : xaBeA64OwnLastWrites(head(ds), iv, dv, al_len(dv)));
  const km0 = (pairp(tail(tail(ins))) ? xaBeA64OwnSameTail(ins, iv, dv, al_len(dv)) : -1n);
  const km = ((km0 >= 0n) ? km0 : ((pairp(tail(tail(tail(ins)))) &&
    al_truthy(member(
      head(ins),
      [
        sym("add-i"),
        sym("sub-i"),
        sym("adds-i"),
        sym("subs-i"),
        sym("add-i12"),
        sym("sub-i12"),
        sym("ldur-x"),
        sym("ldr-x"),
        sym("ldur-w"),
        sym("ldr-w"),
        sym("ldur-d"),
        sym("ldr-d"),
        sym("ubfm"),
        sym("sbfm"),
        sym("and-bm"),
        sym("orr-bm"),
        sym("eor-bm"),
        sym("tst-bm")
      ]
    ))) ? xaBeA64OwnSameImm(ins, iv, dv, al_len(dv)) : -1n));
  const k0 = xaBeA64OwnNthOp(head(ins), iv, dv, 0n, nth);
  const k = ((k0 >= 0n) ? k0 : xaBeA64OwnLastOp(head(ins), iv, dv, al_len(dv)));
  if ((al_truthy(member(head(ins), [sym("mov-rr"), sym("fmov-dd")])) && (kw >= 0n))) {
    return kw;
  } else if (((kw >= 0n) && al_equal(al_at(iv, kw), ins))) {
    return kw;
  } else if ((km0 >= 0n)) {
    return km0;
  } else if (((kw >= 0n) && al_eq(head(al_at(iv, kw)), head(ins)))) {
    return kw;
  } else if ((km >= 0n)) {
    return km;
  } else if ((k >= 0n)) {
    return k;
  } else if ((kw >= 0n)) {
    return kw;
  } else {
    return al_at(dv, 0n);
  }
}

/** Input index of the last of dv[0, e) with the same opcode and identical operands after operand 0 as `ins`, or -1. */
export function xaBeA64OwnSameTail(ins: unknown, iv: unknown, dv: unknown, e: unknown): unknown {
  if ((e <= 0n)) {
    return -1n;
  } else {
    const prev = al_at(iv, al_at(dv, al_wrap((e - 1n))));
    if ((al_eq(head(prev), head(ins)) && al_equal(tail(tail(prev)), tail(tail(ins))))) {
      return al_at(dv, al_wrap((e - 1n)));
    } else {
      return xaBeA64OwnSameTail(ins, iv, dv, al_wrap((e - 1n)));
    }
  }
}

/** Input index of the last of dv[0, e) with the same opcode and identical immediate tail after dst/src as `ins`, or -1. */
export function xaBeA64OwnSameImm(ins: unknown, iv: unknown, dv: unknown, e: unknown): unknown {
  if ((e <= 0n)) {
    return -1n;
  } else {
    const prev = al_at(iv, al_at(dv, al_wrap((e - 1n))));
    if ((al_eq(head(prev), head(ins)) &&
      pairp(tail(tail(tail(prev)))) &&
      al_equal(tail(tail(tail(prev))), tail(tail(tail(ins)))))) {
      return al_at(dv, al_wrap((e - 1n)));
    } else {
      return xaBeA64OwnSameImm(ins, iv, dv, al_wrap((e - 1n)));
    }
  }
}

/** Input index of the `k`-th (from 0) of dv[i, ..) with opcode `op`, or -1. */
export function xaBeA64OwnNthOp(op: unknown, iv: unknown, dv: unknown, i: unknown, k: unknown): unknown {
  if ((i >= al_len(dv))) {
    return -1n;
  } else if ((!(al_eq(head(al_at(iv, al_at(dv, i))), op)))) {
    return xaBeA64OwnNthOp(op, iv, dv, al_wrap((i + 1n)), k);
  } else if ((k === 0n)) {
    return al_at(dv, i);
  } else {
    return xaBeA64OwnNthOp(op, iv, dv, al_wrap((i + 1n)), al_wrap((k - 1n)));
  }
}

/** Input index of the last of dv[0, e) with opcode `op`, or -1. */
export function xaBeA64OwnLastOp(op: unknown, iv: unknown, dv: unknown, e: unknown): unknown {
  if ((e <= 0n)) {
    return -1n;
  } else if (al_eq(head(al_at(iv, al_at(dv, al_wrap((e - 1n))))), op)) {
    return al_at(dv, al_wrap((e - 1n)));
  } else {
    return xaBeA64OwnLastOp(op, iv, dv, al_wrap((e - 1n)));
  }
}

/** Input index of the last of dv[0, e) writing register `r`, or -1. */
export function xaBeA64OwnLastWrites(r: unknown, iv: unknown, dv: unknown, e: unknown): unknown {
  if ((e <= 0n)) {
    return -1n;
  } else if (al_truthy(xaBeA64EvWritesP(al_at(iv, al_at(dv, al_wrap((e - 1n)))), r))) {
    return al_at(dv, al_wrap((e - 1n)));
  } else {
    return xaBeA64OwnLastWrites(r, iv, dv, al_wrap((e - 1n)));
  }
}

/** End of the run of -1 entries of m starting at j (below n). */
export function xaBeA64OwnRunEnd(m: unknown, j: unknown, n: unknown): unknown {
  if (((j >= n) || (al_at(m, j) >= 0n))) {
    return j;
  } else {
    return xaBeA64OwnRunEnd(m, al_wrap((j + 1n)), n);
  }
}

/** Input index of the first forward match (greater than `pa`) of m[j, n), else `ni`. */
export function xaBeA64OwnNextFwd(m: unknown, j: unknown, n: unknown, pa: unknown, ni: unknown): unknown {
  if ((j >= n)) {
    return ni;
  } else if ((al_at(m, j) > pa)) {
    return al_at(m, j);
  } else {
    return xaBeA64OwnNextFwd(m, al_wrap((j + 1n)), n, pa, ni);
  }
}

/** `(list o)` when the owner of every input index dv[i, ..) is `equal` to `o`, else nil. */
export function xaBeA64OwnUniq(ov: unknown, dv: unknown, i: unknown, o: unknown): unknown {
  if ((i >= al_len(dv))) {
    return [o];
  } else if (al_equal(al_at(ov, al_at(dv, i)), o)) {
    return xaBeA64OwnUniq(ov, dv, al_wrap((i + 1n)), o);
  } else {
    return null;
  }
}

/**
 * `(clean . owners)` of a marked emitted IR list: the instructions without markers and, in parallel, the owner of each:
 * `pro` before the first marker, else `(vec blk idx cold-p)` (`blk = -1`: the prologue's cold tail code).
 */
export function xaBeA64EvSplit(ir: unknown, blk: unknown, idx: unknown, coldP: unknown, seen: unknown, clean: unknown, owners: unknown): unknown {
  if ((ir === null)) {
    return cons(reverse(clean), reverse(owners));
  } else {
    const ins = head(ir);
    if ((!(al_eq(head(ins), sym("air-mark"))))) {
      return xaBeA64EvSplit(tail(ir), blk, idx, coldP, seen, cons(ins, clean), cons((al_truthy(seen) ? [blk, idx, coldP] : sym("pro")), owners));
    } else if (al_eq(nth(1n, ins), sym("cold"))) {
      return xaBeA64EvSplit(tail(ir), -1n, -1n, true, true, clean, owners);
    } else if ((nth(1n, ins) < 0n)) {
      return xaBeA64EvSplit(tail(ir), al_wrap((-1n - nth(1n, ins))), 0n, coldP, true, clean, owners);
    } else {
      return xaBeA64EvSplit(tail(ir), blk, nth(1n, ins), coldP, true, clean, owners);
    }
  }
}

/** The emit result `em` (`(ir . cmod)`) with its evidence markers stripped when `ev-p`. */
export function xaBeA64EvStripEm(evP: unknown, em: unknown): unknown {
  if (al_truthy(evP)) {
    return cons(head(xaBeA64EvSplit(head(em), -1n, -1n, null, null, null, null)), tail(em));
  } else {
    return em;
  }
}

/**
 * Compile payload `(ir cmod meta)`, extended for a dump compile (`ev-p`) with the bound evidence text of
 * xa-be-a64-csp-bind-ev and the compiled AIR-L function (`(at bind 0)`).
 */
export function xaBeA64EvPayload(evP: unknown, irList: unknown, cmod: unknown, meta: unknown, bind: unknown): unknown {
  if (al_truthy(evP)) {
    return [irList, cmod, meta, xaBeA64CspBindEv(irList, bind, xaCmodXcmdata(cmod)), al_at(bind, 0n)];
  } else {
    return [irList, cmod, meta];
  }
}

/** Index in ev[lo, hi) of the object `eq` to `ins`, or -1. */
export function xaBeA64EvFind(ins: unknown, ev: unknown, lo: unknown, hi: unknown): unknown {
  if ((lo >= hi)) {
    return -1n;
  } else if (al_eq(al_at(ev, lo), ins)) {
    return lo;
  } else {
    return xaBeA64EvFind(ins, ev, al_wrap((lo + 1n)), hi);
  }
}

/** True for an AArch64 MIR op whose operands are all registers and should not be matched by shrink-wrap prefix alignment. */
export function xaBeA64EvRegOpP(op: unknown): unknown {
  return member(
    op,
    [
      sym("mov-rr"),
      sym("cmp-r"),
      sym("cmn-r"),
      sym("tst-r"),
      sym("smulh"),
      sym("umulh"),
      sym("sdiv"),
      sym("udiv"),
      sym("madd"),
      sym("msub"),
      sym("lslv"),
      sym("lsrv"),
      sym("asrv"),
      sym("rorv"),
      sym("fmov-dd"),
      sym("fmov-xd"),
      sym("fmov-dx"),
      sym("fadd-d"),
      sym("fsub-d"),
      sym("fmul-d"),
      sym("fdiv-d"),
      sym("fcmp-d")
    ]
  );
}

/**
 * Owners `os` (a list over the final instructions `v`) with a shrink-wrapped prefix re-aligned: the code a pass moved
 * ahead of the frame push (between the stack check and the first `stp x29, x30, [sp, #-16]!`) is a register-renamed copy
 * of the start of the body, so each of its instructions takes the owner of the next emitted body instruction like it
 * (xa-be-a64-ev-same-op, from the first AIR-owned emitted instruction, 8 ahead at most; register moves, branches and
 * labels, which a pass may create or retarget, are left to the fill), unmatched ones nil.
 */
export function xaBeA64EvSwPrefix(v: unknown, os: unknown, ev: unknown, evo: unknown): unknown {
  const pp = xaBeA64EvPushAt(v, 0n, al_len(v));
  const b0 = xaBeA64EvFirstOwned(evo, 0n, al_len(evo));
  if (((pp <= 4n) || (b0 < 0n) || al_truthy(xaBeA64EvExitInP(v, 4n, pp)))) {
    return os;
  } else {
    return xaBeA64EvSwLoop(v, os, ev, evo, 0n, pp, b0, null);
  }
}

/**
 * True when v[i, e) holds a return, trap or call (then the first frame push is no shrink-wrapped prologue but a cold
 * bridge after a frameless body).
 */
export function xaBeA64EvExitInP(v: unknown, i: unknown, e: unknown): unknown {
  if ((i >= e)) {
    return null;
  } else if (al_truthy(member(head(al_at(v, i)), [sym("ret"), sym("brk"), sym("bl"), sym("blr")]))) {
    return true;
  } else {
    return xaBeA64EvExitInP(v, al_wrap((i + 1n)), e);
  }
}

/** Index of the first frame push `(stp-pre 29 30 31 -2)` of v[i, n), or -1. */
export function xaBeA64EvPushAt(v: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return -1n;
  } else if (al_equal(al_at(v, i), [sym("stp-pre"), 29n, 30n, 31n, -2n])) {
    return i;
  } else {
    return xaBeA64EvPushAt(v, al_wrap((i + 1n)), n);
  }
}

/** Index of the first AIR-owned entry of evo[i, n), or -1. */
export function xaBeA64EvFirstOwned(evo: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return -1n;
  } else if (vecp(al_at(evo, i))) {
    return i;
  } else {
    return xaBeA64EvFirstOwned(evo, al_wrap((i + 1n)), n);
  }
}

/** Loop of xa-be-a64-ev-sw-prefix over the owners `os` from final index `j` (prefix end `pp`, emitted cursor `c`). */
export function xaBeA64EvSwLoop(v: unknown, os: unknown, ev: unknown, evo: unknown, j: unknown, pp: unknown, c: unknown, acc: unknown): unknown {
  if ((os === null)) {
    return reverse(acc);
  } else if (((j < 4n) ||
    (j >= pp) ||
    vecp(head(os)) ||
    al_truthy(xaBeA64EvBrP(al_at(v, j))) ||
    al_eq(head(al_at(v, j)), sym("lbl")))) {
    return xaBeA64EvSwLoop(v, tail(os), ev, evo, al_wrap((j + 1n)), pp, c, cons(head(os), acc));
  } else {
    const hi = ((al_wrap((c + 12n)) < al_len(ev)) ? al_wrap((c + 12n)) : al_len(ev));
    const k = (
      al_truthy(xaBeA64EvRegOpP(head(al_at(v, j))))
        ? -1n
        : xaBeA64EvSameOp(al_at(v, j), ev, evo, c, hi)
    );
    if ((k < 0n)) {
      return xaBeA64EvSwLoop(v, tail(os), ev, evo, al_wrap((j + 1n)), pp, c, cons(head(os), acc));
    } else {
      return xaBeA64EvSwLoop(v, tail(os), ev, evo, al_wrap((j + 1n)), pp, al_wrap((k + 1n)), cons(al_at(evo, k), acc));
    }
  }
}

/**
 * Index of the first AIR-owned emitted instruction of ev[lo, hi) matching `ins` (exact operands after the first, or
 * for immediate-bearing ops, identical immediate tail after dst/src so shrink-wrap register renames match in order), or -1.
 */
export function xaBeA64EvSameOp(ins: unknown, ev: unknown, evo: unknown, lo: unknown, hi: unknown): unknown {
  if ((lo >= hi)) {
    return -1n;
  } else if ((vecp(al_at(evo, lo)) &&
    al_eq(head(al_at(ev, lo)), head(ins)) &&
    (xaListLen(al_at(ev, lo)) === xaListLen(ins)) &&
    ((xaListLen(ins) < 3n) ||
      al_equal(tail(tail(al_at(ev, lo))), tail(tail(ins))) ||
      ((xaListLen(ins) === 4n) &&
        al_truthy(member(
          head(ins),
          [
            sym("add-r"),
            sym("sub-r"),
            sym("adds-r"),
            sym("subs-r"),
            sym("mul"),
            sym("and-r"),
            sym("orr-r"),
            sym("eor-r")
          ]
        ))) ||
      ((xaListLen(ins) >= 4n) &&
        al_truthy(member(
          head(ins),
          [
            sym("add-i"),
            sym("sub-i"),
            sym("adds-i"),
            sym("subs-i"),
            sym("ldur-x"),
            sym("ldr-x"),
            sym("ldur-w"),
            sym("ldr-w"),
            sym("ldur-d"),
            sym("ldr-d"),
            sym("ubfm"),
            sym("sbfm"),
            sym("and-bm"),
            sym("orr-bm"),
            sym("eor-bm"),
            sym("tst-bm")
          ]
        )) &&
        al_equal(tail(tail(tail(al_at(ev, lo)))), tail(tail(tail(ins)))))))) {
    return lo;
  } else {
    return xaBeA64EvSameOp(ins, ev, evo, al_wrap((lo + 1n)), hi);
  }
}

/**
 * Order key of an owner (`pos` maps a block id to its emitted position): 0 for the prologue, hot owners by (block
 * position, index), every cold owner after every hot one and a duplicate copy `K` keyed apart from them.
 */
export function xaBeA64EvKey(o: unknown, pos: unknown): unknown {
  if ((!vecp(o))) {
    return 0n;
  } else if ((al_truthy(xaBeA64EvDupP(o)) && (al_at(o, 3n) === 0n))) {
    return 3n;
  } else if (al_truthy(xaBeA64EvDupP(o))) {
    return al_wrap((al_wrap((al_at(o, 3n) * 2199023255552n)) + xaBeA64EvHotKey(o, pos)));
  } else if ((al_at(o, 0n) < 0n)) {
    return 1099511627776n;
  } else {
    return al_wrap(((al_truthy(al_at(o, 2n)) ? 1099511627776n : 0n) + al_wrap((al_wrap((al_wrap((xaBeA64EvPosOf(pos, al_at(o, 0n)) + 1n)) * 65536n)) + al_wrap((al_at(o, 1n) + 1n))))));
  }
}

/** Hot order key of the position of owner `o` (xa-be-a64-ev-key of its main owner). */
export function xaBeA64EvHotKey(o: unknown, pos: unknown): unknown {
  return al_wrap((al_wrap((al_wrap((xaBeA64EvPosOf(pos, al_at(o, 0n)) + 1n)) * 65536n)) + al_wrap((al_at(o, 1n) + 1n))));
}

/** Emitted position of block `bid` in the position map `pos` (0 when absent). */
export function xaBeA64EvPosOf(pos: unknown, bid: unknown): unknown {
  const p = (pos.get(bid) ?? null);
  if ((p === null)) {
    return 0n;
  } else {
    return p;
  }
}

/**
 * Backward fill of unmatched owners over the reversed owners `rv` and instructions `ri`: each nil takes the owner of
 * the next matched instruction (`nx`), unless a label or unconditional terminator sits between them or the unmatched
 * instruction is a branch (pass glue ending a block, or a branch a pass retargeted, belongs to the code before it), in
 * which case it is left nil for xa-be-a64-ev-fill-fwd. `nl`: a label or terminator boundary was passed.
 */
export function xaBeA64EvFill(rv: unknown, ri: unknown, nx: unknown, nl: unknown, acc: unknown): unknown {
  if ((rv === null)) {
    return acc;
  } else {
    const m = head(rv);
    const op = head(head(ri));
    const termP = member(op, [sym("ret"), sym("brk"), sym("b"), sym("b-far"), sym("br")]);
    const o = ((!(m === null)) ? m : ((al_truthy(nl) || al_truthy(termP) || al_truthy(xaBeA64EvBrP(head(ri)))) ? null : nx));
    const nl1 = (
      (m === null)
        ? (al_truthy(nl) ? nl : (al_eq(op, sym("lbl")) ? true : termP))
        : al_eq(op, sym("lbl"))
    );
    return xaBeA64EvFill(tail(rv), tail(ri), ((m === null) ? nx : m), nl1, cons(o, acc));
  }
}

/** True for a branch or return instruction (it ends the code of its owner). */
export function xaBeA64EvBrP(ins: unknown): unknown {
  return member(
    head(ins),
    [
      sym("b"),
      sym("b-far"),
      sym("bcond"),
      sym("bcond-far"),
      sym("cbz"),
      sym("cbz-far"),
      sym("cbnz"),
      sym("cbnz-far"),
      sym("tbz"),
      sym("tbz-far"),
      sym("tbnz"),
      sym("tbnz-far"),
      sym("ret"),
      sym("br")
    ]
  );
}

/**
 * Owners `os` of the final instructions `ir` where a cold run that does not begin with a label continues the previous
 * owner (`pv`): out-of-line code a pass placed right after its hot block belongs to that block's range, on `acc`.
 */
export function xaBeA64EvColdLbl(ir: unknown, os: unknown, pv: unknown, acc: unknown): unknown {
  if (((ir === null) || (os === null))) {
    return reverse(acc);
  } else {
    const o = head(os);
    const cont = (
      vecp(o)
        ? (
          al_truthy(al_at(o, 2n))
            ? (al_bool((!(al_equal(o, pv)))) && (al_bool((!(al_eq(head(head(ir)), sym("lbl"))))) && vecp(pv)))
            : null
        )
        : null
    );
    const o1 = (al_truthy(cont) ? pv : o);
    return xaBeA64EvColdLbl(tail(ir), tail(os), o1, cons(o1, acc));
  }
}

/** True when an unmatched stub body starting at `ir`/`os` ends in a call-free `ret` (a shrink-wrap early exit stub). */
// local
function xaBeA64EvStubRetP(ir: unknown, os: unknown): unknown {
  if (((ir === null) || (os === null) || (!(head(os) === null)))) {
    return null;
  } else if (al_eq(head(head(ir)), sym("lbl"))) {
    return null;
  } else if (al_truthy(member(head(head(ir)), [sym("bl"), sym("blr")]))) {
    return null;
  } else if (al_eq(head(head(ir)), sym("ret"))) {
    return true;
  } else if (al_truthy(member(head(head(ir)), [sym("brk"), sym("b"), sym("b-far"), sym("br")]))) {
    return null;
  } else {
    return xaBeA64EvStubRetP(tail(ir), tail(os));
  }
}

/**
 * Owners `os` of the final instructions `ir` where code a pass rebuilt in the cold tail (an unmatched label after the
 * cold tail began, up to the next matched instruction) is the cold range of the hot owner of the branch targeting its
 * label (`bo`, xa-be-a64-ev-br-owners), else a stub of the prologue's cold owner `(vec -1 -1 t)` (such as the
 * shrink-wrap exit stubs); `cold-p`: the cold tail began, `stub`: the current stub owner, on `acc`.
 */
export function xaBeA64EvStubs(ir: unknown, os: unknown, coldP: unknown, stub: unknown, acc: unknown, bo: unknown): unknown {
  if (((ir === null) || (os === null))) {
    return reverse(acc);
  } else {
    const o = head(os);
    const lblP = al_eq(head(head(ir)), sym("lbl"));
    const c1 = (al_truthy(coldP) ? coldP : (vecp(o) ? al_at(o, 2n) : null));
    const bw = (al_truthy(lblP) ? (bo.get(nth(1n, head(ir))) ?? null) : null);
    const s1 = ((!(o === null)) ? null : ((al_truthy(c1) && al_truthy(lblP)) ? (
      (vecp(bw) &&
        (!(al_truthy(al_at(bw, 2n)))) &&
        (al_at(bw, 0n) >= 0n) &&
        (!(al_truthy(xaBeA64EvStubRetP(tail(ir), tail(os))))))
        ? [al_at(bw, 0n), al_at(bw, 1n), true]
        : [-1n, -1n, true]
    ) : stub));
    return xaBeA64EvStubs(tail(ir), tail(os), c1, s1, cons(((vecp(s1) && (o === null)) ? s1 : o), acc), bo);
  }
}

/** Map `label -> owner` of the first branch with an AIR owner targeting each label of the final instructions `ir`. */
export function xaBeA64EvBrOwners(ir: unknown, os: unknown, m: unknown): unknown {
  if (((ir === null) || (os === null))) {
    return m;
  } else {
    const ins = head(ir);
    const op = head(ins);
    const tg = ((al_eq(op, sym("b")) || al_eq(op, sym("b-far"))) ? nth(1n, ins) : ((al_eq(op, sym("bcond")) ||
      al_eq(op, sym("bcond-far")) ||
      al_eq(op, sym("cbz")) ||
      al_eq(op, sym("cbnz")) ||
      al_eq(op, sym("cbz-far")) ||
      al_eq(op, sym("cbnz-far"))) ? nth(2n, ins) : ((al_eq(op, sym("tbz")) ||
      al_eq(op, sym("tbnz")) ||
      al_eq(op, sym("tbz-far")) ||
      al_eq(op, sym("tbnz-far"))) ? nth(3n, ins) : null)));
    return xaBeA64EvBrOwners(tail(ir), tail(os), (
      ((!(tg === null)) && vecp(head(os)) && ((m.get(tg) ?? null) === null))
        ? mapPut(m, tg, head(os))
        : m
    ));
  }
}

/**
 * Owner vector `ov` with every machine call that no AIR call of its owner matches moved to the nearest earlier AIR call
 * of the same block it matches, or (when a stray block stole the run after a previous block's label) to the nearest
 * matching AIR call at or after the immediately preceding run's owner, from index `j`.
 */
export function xaBeA64EvCallOwn(v: unknown, ov: unknown, afn: unknown, fnLblMap: unknown, j: unknown, n: unknown): unknown {
  if ((j >= n)) {
    return ov;
  } else {
    const m = al_at(v, j);
    const o = al_at(ov, j);
    const ok = (
      (!(al_eq(head(m), sym("bl")) || al_eq(head(m), sym("blr"))))
        ? true
        : (
          (!vecp(o))
            ? true
            : al_or(
              al_at(o, 2n),
              () => (
                (al_at(o, 0n) < 0n)
                  ? true
                  : xaBeA64EvCallMatchP(xaBeA64EvAirIns(afn, al_at(o, 0n), al_at(o, 1n)), m, null, fnLblMap)
              )
            )
        )
    );
    const i2 = (
      al_truthy(ok)
        ? -1n
        : xaBeA64EvPrevCall(afn, al_at(o, 0n), al_wrap((al_at(o, 1n) - 1n)), m, fnLblMap)
    );
    const rs = ((i2 >= 0n) ? xaBeA64EvRunStart(ov, j, o) : -1n);
    const i2Ok = (
      (i2 >= 0n)
        ? (
          (rs <= 0n)
            ? true
            : (() => {
              const po = al_at(ov, al_wrap((rs - 1n)));
              return al_bool((!(vecp(po) &&
                (!(al_truthy(al_at(po, 2n)))) &&
                (al_at(po, 0n) === al_at(o, 0n)) &&
                (al_at(po, 1n) > i2))));
            })()
        )
        : null
    );
    const pb = ((al_truthy(ok) || al_truthy(i2Ok)) ? null : xaBeA64EvPrevBlkCall(ov, j, o, afn, m, fnLblMap));
    const ov1 = (al_truthy(ok) ? ov : (al_truthy(i2Ok) ? xaBeA64EvReown(ov, j, o, [al_at(o, 0n), i2, null]) : (pairp(pb) ? xaBeA64EvReownStubs(v, xaBeA64EvReownRange(ov, head(pb), j, tail(pb)), head(pb), j, tail(pb), n) : ov)));
    return xaBeA64EvCallOwn(v, ov1, afn, fnLblMap, al_wrap((j + 1n)), n);
  }
}

/**
 * If the run of `o` containing user or `rt_b_*` call `m` at `j` follows (within up to 2 preceding hot runs) a hot owner
 * `po` whose block has a matching AIR call at or after `(at po 1)`, return `(rs2 . (vec bid idx nil))` so re-owning
 * `[rs2 .. j]` keeps the block contiguous; else nil.
 */
export function xaBeA64EvPrevBlkCall(ov: unknown, j: unknown, o: unknown, afn: unknown, m: unknown, fnLblMap: unknown): unknown {
  if ((al_eq(head(m), sym("bl")) &&
    stringp(nth(1n, m)) &&
    ((!(al_truthy(stringEqAt(nth(1n, m), 0n, "rt_")))) ||
      al_truthy(stringEqAt(nth(1n, m), 0n, "rt_b_"))))) {
    return xaBeA64EvPrevBlkCallK(ov, xaBeA64EvRunStart(ov, j, o), afn, m, fnLblMap, 3n);
  } else {
    return null;
  }
}

/** Walk back up to `k` preceding runs from `rs` looking for a hot owner whose block has a matching AIR call. */
export function xaBeA64EvPrevBlkCallK(ov: unknown, rs: unknown, afn: unknown, m: unknown, fnLblMap: unknown, k: unknown): unknown {
  if (((rs <= 0n) || (k <= 0n))) {
    return null;
  } else {
    const po = al_at(ov, al_wrap((rs - 1n)));
    if ((vecp(po) &&
      (!(al_truthy(al_at(po, 2n)))) &&
      (!al_truthy(xaBeA64EvDupP(po))) &&
      (al_at(po, 0n) >= 0n))) {
      const i3 = xaBeA64EvNextCall(afn, al_at(po, 0n), al_at(po, 1n), m, fnLblMap);
      if ((i3 >= 0n)) {
        return cons(rs, [al_at(po, 0n), i3, null]);
      } else {
        return xaBeA64EvPrevBlkCallK(ov, xaBeA64EvRunStart(ov, al_wrap((rs - 1n)), po), afn, m, fnLblMap, al_wrap((k - 1n)));
      }
    } else {
      return null;
    }
  }
}

/** `ov` with owner `nw` on every index in `[lo, hi]`. */
export function xaBeA64EvReownRange(ov: unknown, lo: unknown, hi: unknown, nw: unknown): unknown {
  if ((lo > hi)) {
    return ov;
  } else {
    return xaBeA64EvReownRange(mapPut(ov, lo, nw), al_wrap((lo + 1n)), hi, nw);
  }
}

/**
 * After re-owning v[lo, hi] to hot owner `nw`, re-own any cold trap stub whose entry label is targeted by a branch in
 * v[lo, hi] to `(vec (at nw 0) (at nw 1) t)` so the stub remains owned by its entering hot range.
 */
export function xaBeA64EvReownStubs(v: unknown, ov: unknown, lo: unknown, hi: unknown, nw: unknown, n: unknown): unknown {
  if ((lo > hi)) {
    return ov;
  } else {
    const tg = xaBeA64EvBrTgt(al_at(v, lo));
    return xaBeA64EvReownStubs(v, (
      (tg === null)
        ? ov
        : xaBeA64EvReownStubLbl(v, ov, tg, [al_at(nw, 0n), al_at(nw, 1n), true], 0n, n)
    ), al_wrap((lo + 1n)), hi, nw, n);
  }
}

/** If `(lbl tg)` at index `i` starts a cold run in `ov`, re-own that cold run to `cnw`. */
export function xaBeA64EvReownStubLbl(v: unknown, ov: unknown, tg: unknown, cnw: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return ov;
  } else if ((al_eq(head(al_at(v, i)), sym("lbl")) && al_equal(nth(1n, al_at(v, i)), tg))) {
    const o = al_at(ov, i);
    if ((vecp(o) && al_truthy(al_at(o, 2n)))) {
      return xaBeA64EvReownRange(ov, i, al_wrap((xaBeA64EvSameRun(ov, i, n, o) - 1n)), cnw);
    } else {
      return ov;
    }
  } else {
    return xaBeA64EvReownStubLbl(v, ov, tg, cnw, al_wrap((i + 1n)), n);
  }
}

/** First index of the contiguous run of owner `o` ending at or after `j`. */
export function xaBeA64EvRunStart(ov: unknown, j: unknown, o: unknown): unknown {
  if (((j <= 0n) || (!(al_equal(al_at(ov, al_wrap((j - 1n))), o))))) {
    return j;
  } else {
    return xaBeA64EvRunStart(ov, al_wrap((j - 1n)), o);
  }
}

/** Index of the first AIR call at or after `i` in block `bid` matching machine call `m`, or -1. */
export function xaBeA64EvNextCall(afn: unknown, bid: unknown, i: unknown, m: unknown, fnLblMap: unknown): unknown {
  const ni = xaAirVNinsts(xaAirBlkInsts(xaAirVBlkAt(xaAirFnBlocks(afn), bid)));
  if ((i >= ni)) {
    return -1n;
  } else if (al_truthy(xaBeA64EvCallMatchP(xaBeA64EvAirIns(afn, bid, i), m, null, fnLblMap))) {
    return i;
  } else {
    return xaBeA64EvNextCall(afn, bid, al_wrap((i + 1n)), m, fnLblMap);
  }
}

/** Index of the nearest AIR call at or before `i` in block `bid` matching machine call `m`, or -1. */
export function xaBeA64EvPrevCall(afn: unknown, bid: unknown, i: unknown, m: unknown, fnLblMap: unknown): unknown {
  if ((i < 0n)) {
    return -1n;
  } else if (al_truthy(xaBeA64EvCallMatchP(xaBeA64EvAirIns(afn, bid, i), m, null, fnLblMap))) {
    return i;
  } else {
    return xaBeA64EvPrevCall(afn, bid, al_wrap((i - 1n)), m, fnLblMap);
  }
}

/** `ov` with owner `nw` on index `j` and on every earlier index of the same run (owner `o`). */
export function xaBeA64EvReown(ov: unknown, j: unknown, o: unknown, nw: unknown): unknown {
  if (((j < 0n) || (!(al_equal(al_at(ov, j), o))))) {
    return ov;
  } else {
    return xaBeA64EvReown(mapPut(ov, j, nw), al_wrap((j - 1n)), o, nw);
  }
}

/** Map `block label -> bid` of the blocks of the emitted order `ord` (labels `lm`, xa-be-a64-block-label). */
export function xaBeA64EvBlkLbls(lm: unknown, ord: unknown, m: unknown): unknown {
  if ((ord === null)) {
    return m;
  } else {
    return xaBeA64EvBlkLbls(lm, tail(ord), mapPut(m, xaBeA64BlockLabel(lm, head(ord)), head(ord)));
  }
}

/**
 * Owners `os` of the final instructions `ir` with every block label forced to the first instruction of its AIR block
 * (a pass may rebuild a label object, but its name keeps the block), on `acc`.
 */
export function xaBeA64EvForceLbls(ir: unknown, os: unknown, blM: unknown, acc: unknown): unknown {
  if (((ir === null) || (os === null))) {
    return reverse(acc);
  } else {
    const ins = head(ir);
    const bid = (al_eq(head(ins), sym("lbl")) ? (blM.get(nth(1n, ins)) ?? null) : null);
    return xaBeA64EvForceLbls(tail(ir), tail(os), blM, cons(((bid === null) ? head(os) : [bid, 0n, null]), acc));
  }
}

/**
 * Owners `os` with every prologue owner after the first AIR owner cleared (prologue code a pass moved into a block, such
 * as a cold-call bridge frame, belongs to the code it now precedes), on `acc` (`seen`: an AIR owner was passed).
 */
export function xaBeA64EvLatePro(os: unknown, seen: unknown, acc: unknown): unknown {
  if ((os === null)) {
    return reverse(acc);
  } else {
    const o = head(os);
    return xaBeA64EvLatePro(tail(os), (al_truthy(seen) ? seen : vecp(o)), cons(((al_truthy(seen) && al_eq(o, sym("pro"))) ? null : o), acc));
  }
}

/** Forward fill of the owners xa-be-a64-ev-fill left nil with the previous owner (`pv`), on `acc`. */
export function xaBeA64EvFillFwd(os: unknown, pv: unknown, acc: unknown): unknown {
  if ((os === null)) {
    return reverse(acc);
  } else {
    const o = ((head(os) === null) ? pv : head(os));
    return xaBeA64EvFillFwd(tail(os), o, cons(o, acc));
  }
}

/**
 * Forward repair of the owners `os` so each block's hot ranges come in instruction order and form one group (cold
 * ranges may sit between them or between blocks, one per owner): a prologue owner after the body began, an earlier
 * instruction of the current hot block (`hc`), an owner of a closed block or cold owner takes the current owner `cur`
 * (`closed`: closed block ids and cold owner keys), on `acc`.
 */
export function xaBeA64EvMono(os: unknown, pos: unknown, cur: unknown, hc: unknown, closed: unknown, acc: unknown): unknown {
  if ((os === null)) {
    return reverse(acc);
  } else if (al_truthy(xaBeA64EvDupP(head(os)))) {
    return xaBeA64EvMono(tail(os), pos, (vecp(cur) ? [-1n, -1n, null, 0n] : cur), hc, (
      (vecp(cur) && al_truthy(al_at(cur, 2n)))
        ? mapPut(closed, xaBeA64EvKey(cur, pos), true)
        : closed
    ), cons(head(os), acc));
  } else {
    const o = head(os);
    const ok = ((!vecp(o)) ? al_bool((!vecp(cur))) : (al_truthy(al_at(o, 2n)) ? (
      al_bool((al_at(o, 0n) < 0n)) ||
      (al_equal(o, cur) || al_bool((!(closed.has(xaBeA64EvKey(o, pos))))))
    ) : ((vecp(cur) && al_truthy(al_at(cur, 2n))) ? null : ((!vecp(hc)) ? al_bool((!(closed.has(al_at(o, 0n))))) : ((al_at(o, 0n) === al_at(hc, 0n)) ? (
      al_equal(cur, hc)
        ? al_bool((al_at(o, 1n) >= al_at(hc, 1n)))
        : al_bool((al_at(o, 1n) > al_at(hc, 1n)))
    ) : al_bool((!(closed.has(al_at(o, 0n))))))))));
    const o1 = (al_truthy(ok) ? o : cur);
    const c1 = (
      (al_truthy(ok) && vecp(cur) && al_truthy(al_at(cur, 2n)) && (!(al_equal(o, cur))))
        ? mapPut(closed, xaBeA64EvKey(cur, pos), true)
        : closed
    );
    const c2 = (
      (al_truthy(ok) &&
        vecp(o) &&
        (!(al_truthy(al_at(o, 2n)))) &&
        vecp(hc) &&
        (!(al_at(o, 0n) === al_at(hc, 0n))))
        ? mapPut(c1, al_at(hc, 0n), true)
        : c1
    );
    return xaBeA64EvMono(tail(os), pos, o1, ((al_truthy(ok) && vecp(o) && (!(al_truthy(al_at(o, 2n))))) ? o : hc), c2, cons(o1, acc));
  }
}

/** True for a duplicate owner `(vec bid idx nil K)` (copy `K` of a hot instruction's code, xa-be-a64-ev-mark-dups). */
export function xaBeA64EvDupP(o: unknown): unknown {
  return (vecp(o) && al_bool((al_len(o) === 4n)));
}

/**
 * Owners `os` of the final instructions `ir` with the code a pass copied marked as duplicates: the runs of each hot AIR
 * position (maximal stretches of its instructions with no other position's code between, labels aside) are found
 * (xa-be-a64-ev-pos-runs); the main run is the one holding a call, else the one best placed among its block's
 * neighbours (xa-be-a64-ev-run-score), else the first; every other run without a call becomes copy `K` (`(vec bid
 * idx nil K)`, K counting from 1 in machine order).
 */
export function xaBeA64EvMarkDups(ir: unknown, os: unknown): unknown {
  const ov = xaAirListToVec(os);
  const iv = xaAirListToVec(ir);
  const pp = xaBeA64EvSwPush(iv);
  const rs = xaBeA64EvPosRuns(iv, ov, 0n, al_len(ov), null, -1n, new Map());
  const mains = al_map_fold(((m, k, runs) => {
    return mapPut(m, k, xaBeA64EvMainRun(iv, ov, xaBeA64EvAfterRuns(runs, pp, runs)));
  }), new Map(), rs);
  return xaBeA64EvDupApply(iv, ov, 0n, al_len(ov), rs, mains, new Map(), null, pp);
}

/**
 * Index of the frame push of a shrink-wrapped prefix (the first `stp x29, x30, [sp, #-16]!` past the entry stack check
 * that no label precedes: the prefix falls into it), or -1 (a push at the entry, or only trap-stub pushes).
 */
export function xaBeA64EvSwPush(iv: unknown): unknown {
  const p = xaBeA64EvPushAt(iv, 0n, al_len(iv));
  if (al_truthy(xaBeA64EvSwJoinP(iv, p, al_len(iv)))) {
    return p;
  } else {
    return -1n;
  }
}

/**
 * True when a call, trap or return comes in v[j, n) before any label or branch (the push opens a trap stub or an
 * out-of-line call frame, no shrink-wrapped body).
 */
export function xaBeA64EvStubAfterP(iv: unknown, j: unknown, n: unknown): unknown {
  if ((j >= n)) {
    return true;
  } else if (al_truthy(member(head(al_at(iv, j)), [sym("bl"), sym("blr"), sym("brk"), sym("ret")]))) {
    return true;
  } else if ((al_eq(head(al_at(iv, j)), sym("lbl")) || al_truthy(xaBeA64EvBrP(al_at(iv, j))))) {
    return null;
  } else {
    return xaBeA64EvStubAfterP(iv, al_wrap((j + 1n)), n);
  }
}

/** The runs of `runs` starting after the shrink-wrap push `pp` (the loop or body copy is the main one), else `dflt`. */
export function xaBeA64EvAfterRuns(runs: unknown, pp: unknown, dflt: unknown): unknown {
  const a = xaBeA64EvRunsAfter(runs, pp, null);
  if (((pp < 0n) || (a === null))) {
    return dflt;
  } else {
    return a;
  }
}

/** The runs of `runs` starting after `pp`, on `acc` (in order). */
export function xaBeA64EvRunsAfter(runs: unknown, pp: unknown, acc: unknown): unknown {
  if ((runs === null)) {
    return reverse(acc);
  } else if ((head(head(runs)) > pp)) {
    return xaBeA64EvRunsAfter(tail(runs), pp, cons(head(runs), acc));
  } else {
    return xaBeA64EvRunsAfter(tail(runs), pp, acc);
  }
}

/** Hot AIR position key `(bid . idx)` of owner `o`, or nil. */
export function xaBeA64EvPosKey(o: unknown): unknown {
  if ((vecp(o) && (al_len(o) === 3n) && (!(al_truthy(al_at(o, 2n)))) && (al_at(o, 0n) >= 0n))) {
    return cons(al_at(o, 0n), al_at(o, 1n));
  } else {
    return null;
  }
}

/**
 * Map `key -> ((start . end) ...)` (machine order) of the runs of every hot position over ov[j, n) (`cur` the open
 * run's key, `s` its start).
 */
export function xaBeA64EvPosRuns(iv: unknown, ov: unknown, j: unknown, n: unknown, cur: unknown, s: unknown, m: unknown): unknown {
  if ((j >= n)) {
    return xaBeA64EvRunClose(m, cur, s, n);
  } else {
    const k = (al_eq(head(al_at(iv, j)), sym("lbl")) ? sym("skip") : xaBeA64EvPosKey(al_at(ov, j)));
    if (al_eq(k, sym("skip"))) {
      return xaBeA64EvPosRuns(iv, ov, al_wrap((j + 1n)), n, cur, s, m);
    } else if (al_equal(k, cur)) {
      return xaBeA64EvPosRuns(iv, ov, al_wrap((j + 1n)), n, cur, s, m);
    } else {
      return xaBeA64EvPosRuns(iv, ov, al_wrap((j + 1n)), n, k, j, xaBeA64EvRunClose(m, cur, s, j));
    }
  }
}

/** `m` with the run `(s . e)` of key `k` appended (no run when `k` is nil). */
export function xaBeA64EvRunClose(m: unknown, k: unknown, s: unknown, e: unknown): unknown {
  if (((k === null) || (s < 0n))) {
    return m;
  } else {
    return mapPut(m, k, append((m.has(k) ? (m.get(k) ?? null) : null), [cons(s, e)]));
  }
}

/**
 * Main run of a position among its runs `runs`: the first holding a call, else the first of the highest
 * xa-be-a64-ev-run-score.
 */
export function xaBeA64EvMainRun(iv: unknown, ov: unknown, runs: unknown): unknown {
  const c = xaBeA64EvCallRun(iv, runs);
  if (pairp(c)) {
    return c;
  } else {
    return xaBeA64EvBestRun(iv, ov, runs, null, -1n);
  }
}

/** First run of `runs` holding a call, or nil. */
export function xaBeA64EvCallRun(iv: unknown, runs: unknown): unknown {
  if ((runs === null)) {
    return null;
  } else if (al_truthy(xaBeA64EvHasCallP(iv, head(head(runs)), tail(head(runs))))) {
    return head(runs);
  } else {
    return xaBeA64EvCallRun(iv, tail(runs));
  }
}

/** First run of the highest score in `runs` (best `b` of score `bs` so far). */
export function xaBeA64EvBestRun(iv: unknown, ov: unknown, runs: unknown, b: unknown, bs: unknown): unknown {
  if ((runs === null)) {
    return b;
  } else {
    const sc = xaBeA64EvRunScore(iv, ov, head(runs));
    if ((sc > bs)) {
      return xaBeA64EvBestRun(iv, ov, tail(runs), head(runs), sc);
    } else {
      return xaBeA64EvBestRun(iv, ov, tail(runs), b, bs);
    }
  }
}

/**
 * Placement score of the run `r` = `(s . e)` of position `(bid, idx)`: one for the owned instruction before it (labels
 * aside) of the same block at a position not after it, one for the one after it of the same block at a position not
 * before it.
 */
export function xaBeA64EvRunScore(iv: unknown, ov: unknown, r: unknown): unknown {
  const o = al_at(ov, head(r));
  const p = xaBeA64EvPrevOwned(iv, ov, al_wrap((head(r) - 1n)));
  const x = xaBeA64EvNextOwned(iv, ov, tail(r), al_len(ov));
  return al_wrap((((vecp(p) && (al_at(p, 0n) === al_at(o, 0n)) && (al_at(p, 1n) <= al_at(o, 1n))) ? 1n : 0n) + ((vecp(x) && (al_at(x, 0n) === al_at(o, 0n)) && (al_at(x, 1n) >= al_at(o, 1n))) ? 1n : 0n)));
}

/** Owner of the last hot-owned non-label instruction of ov[0, j], or nil. */
export function xaBeA64EvPrevOwned(iv: unknown, ov: unknown, j: unknown): unknown {
  if ((j < 0n)) {
    return null;
  } else if (((!(al_eq(head(al_at(iv, j)), sym("lbl")))) && pairp(xaBeA64EvPosKey(al_at(ov, j))))) {
    return al_at(ov, j);
  } else {
    return xaBeA64EvPrevOwned(iv, ov, al_wrap((j - 1n)));
  }
}

/** Owner of the first hot-owned non-label instruction of ov[j, n), or nil. */
export function xaBeA64EvNextOwned(iv: unknown, ov: unknown, j: unknown, n: unknown): unknown {
  if ((j >= n)) {
    return null;
  } else if (((!(al_eq(head(al_at(iv, j)), sym("lbl")))) && pairp(xaBeA64EvPosKey(al_at(ov, j))))) {
    return al_at(ov, j);
  } else {
    return xaBeA64EvNextOwned(iv, ov, al_wrap((j + 1n)), n);
  }
}

/**
 * Owners ov[j, n) on `acc` reversed with every run of a position other than its main one (`mains`) and without a call
 * marked as copy `K` (`kd`: copies so far per position; a label inside a run keeps its owner); the copy of body code a
 * shrink-wrapped prefix runs before the frame push at `pp` is a duplicate whatever precedes it.
 */
export function xaBeA64EvDupApply(iv: unknown, ov: unknown, j: unknown, n: unknown, rs: unknown, mains: unknown, kd: unknown, acc: unknown, pp: unknown): unknown {
  if ((j >= n)) {
    return reverse(acc);
  } else {
    const o = al_at(ov, j);
    const k = xaBeA64EvPosKey(o);
    const r = ((k === null) ? null : xaBeA64EvRunOfIdx((rs.get(k) ?? null), j));
    const pre = (al_bool((pp >= 0n)) && (pairp(r) && al_bool((head(r) < pp))));
    const cand = (
      pairp(r)
        ? (
          (!(al_equal(r, (mains.get(k) ?? null))))
            ? (
              (!(al_eq(head(al_at(iv, j)), sym("lbl"))))
                ? (
                  al_truthy((
                    al_truthy(pre)
                      ? pre
                      : al_bool((!(al_truthy(xaBeA64EvProBeforeP(iv, ov, al_wrap((head(r) - 1n)))))))
                  ))
                    ? (
                      (!(al_truthy(xaBeA64EvHasCallP(iv, head(r), tail(r)))))
                        ? xaBeA64EvCopyLikeP(iv, head(r), tail(r), (mains.get(k) ?? null))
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
    const pz = (al_truthy(cand) ? xaBeA64EvPrevOwned(iv, ov, al_wrap((head(r) - 1n))) : null);
    const nz = (al_truthy(cand) ? xaBeA64EvNextOwned(iv, ov, tail(r), n) : null);
    const lo = (
      (al_truthy(cand) &&
        (head(r) > 0n) &&
        al_eq(head(al_at(iv, al_wrap((head(r) - 1n)))), sym("lbl")))
        ? al_at(ov, al_wrap((head(r) - 1n)))
        : null
    );
    const lb = (
      al_truthy(cand)
        ? (
          vecp(lo) &&
          (
            vecp(nz) &&
            (al_bool((al_at(lo, 0n) === al_at(nz, 0n))) && al_bool((!al_truthy(xaBeA64EvDupP(nz)))))
          )
        )
        : null
    );
    const stray = (
      (!al_truthy(pre))
        ? (al_truthy(lb) ? lb : (al_truthy(cand) ? (vecp(pz) && al_equal(pz, nz)) : null))
        : null
    );
    const dup = (al_truthy(cand) ? al_bool((!al_truthy(stray))) : null);
    const firstP = (al_truthy(dup) ? al_bool((j === xaBeA64EvRunFirst(iv, head(r)))) : null);
    const kk = (
      al_truthy(dup)
        ? (
          al_truthy(firstP)
            ? al_wrap(((kd.has(k) ? (kd.get(k) ?? null) : 0n) + 1n))
            : (kd.get(k) ?? null)
        )
        : 0n
    );
    return xaBeA64EvDupApply(iv, ov, al_wrap((j + 1n)), n, rs, mains, (al_truthy(firstP) ? mapPut(kd, k, kk) : kd), cons(
      (al_truthy(dup) ? [al_at(o, 0n), al_at(o, 1n), null, kk] : (al_truthy(stray) ? (al_truthy(lb) ? lo : pz) : o)),
      acc
    ), pp);
  }
}

/**
 * True when the opcodes of v[s, e) but labels, branches and register moves are, in order, those the main run `m` =
 * `(ms . me)` starts with, and some computation is copied when the run branches (the shape alien-ir-verify demands of a
 * duplicate range: a copy of the start of its position's code; frame pushes or glue a pass attached are no copy).
 */
export function xaBeA64EvCopyLikeP(iv: unknown, s: unknown, e: unknown, m: unknown): unknown {
  const d = xaBeA64EvOpsOf(iv, s, e, null);
  return (
    pairp(m)
      ? (
        al_truthy(xaBeA64EvOpsPrefixP(reverse(d), reverse(xaBeA64EvOpsOf(iv, head(m), tail(m), null))))
          ? (pairp(d) || al_bool((!(al_truthy(xaBeA64EvBrInP(iv, s, e))))))
          : null
      )
      : null
  );
}

/** Opcodes of v[s, e) but labels, branches and register moves, reversed on `acc`. */
export function xaBeA64EvOpsOf(iv: unknown, s: unknown, e: unknown, acc: unknown): unknown {
  if ((s >= e)) {
    return acc;
  } else if ((al_truthy(member(head(al_at(iv, s)), [sym("lbl"), sym("mov-rr"), sym("fmov-dd")])) ||
    al_truthy(xaBeA64EvBrP(al_at(iv, s))))) {
    return xaBeA64EvOpsOf(iv, al_wrap((s + 1n)), e, acc);
  } else {
    return xaBeA64EvOpsOf(iv, al_wrap((s + 1n)), e, cons(head(al_at(iv, s)), acc));
  }
}

/** True when list `a` is a prefix of list `b`. */
export function xaBeA64EvOpsPrefixP(a: unknown, b: unknown): unknown {
  if ((a === null)) {
    return true;
  } else if ((b === null)) {
    return null;
  } else if (al_eq(head(a), head(b))) {
    return xaBeA64EvOpsPrefixP(tail(a), tail(b));
  } else {
    return null;
  }
}

/** True when v[s, e) holds a branch. */
export function xaBeA64EvBrInP(iv: unknown, s: unknown, e: unknown): unknown {
  if ((s >= e)) {
    return null;
  } else if (al_truthy(xaBeA64EvBrP(al_at(iv, s)))) {
    return true;
  } else {
    return xaBeA64EvBrInP(iv, al_wrap((s + 1n)), e);
  }
}

/** First index of iv[s, e) with opcode `op`, or -1. */
export function xaBeA64OwnOpIn(iv: unknown, op: unknown, s: unknown, e: unknown): unknown {
  if ((s >= e)) {
    return -1n;
  } else if (al_eq(head(al_at(iv, s)), op)) {
    return s;
  } else {
    return xaBeA64OwnOpIn(iv, op, al_wrap((s + 1n)), e);
  }
}

/**
 * Owners `ds` (marked by xa-be-a64-ev-mark-dups) with each duplicate extended over the unowned branches right after
 * it (`ms`: the owners before marking; no label between: the branches a pass appended to its copy), on `acc` (`pd`: the
 * duplicate the open copy continues).
 */
export function xaBeA64EvDupExt(ir: unknown, ds: unknown, ms: unknown, pd: unknown, acc: unknown): unknown {
  if (((ir === null) || (ds === null))) {
    return reverse(acc);
  } else {
    const d = head(ds);
    const ext = (
      (d === null)
        ? ((head(ms) === null) ? (vecp(pd) ? xaBeA64EvBrP(head(ir)) : null) : null)
        : null
    );
    const o = (al_truthy(ext) ? pd : d);
    return xaBeA64EvDupExt(tail(ir), tail(ds), tail(ms), (al_truthy(xaBeA64EvDupP(d)) ? d : (al_truthy(ext) ? pd : null)), cons(o, acc));
  }
}

/**
 * The final owners (a list): the baseline tiling `bv` (filled and made monotone without duplicates) with each
 * duplicate run of `dv` laid over it where it does not split one position's range of `bv` (the owner of `bv` right
 * before it and the next owner after it, labels aside, differ: the copy sits between two positions' code, not inside
 * one), from index `j`.
 */
export function xaBeA64EvDupOverlay(iv: unknown, bv: unknown, dv: unknown, j: unknown, n: unknown, acc: unknown, pp: unknown): unknown {
  if ((j >= n)) {
    return xaAirListToVec(reverse(acc));
  } else if ((!(al_truthy(xaBeA64EvDupP(al_at(dv, j)))))) {
    return xaBeA64EvDupOverlay(iv, bv, dv, al_wrap((j + 1n)), n, cons(al_at(bv, j), acc), pp);
  } else {
    const e = xaBeA64EvSameRun(dv, j, n, al_at(dv, j));
    const b0 = ((j > 0n) ? al_at(bv, al_wrap((j - 1n))) : null);
    const b1 = ((e < n) ? al_at(bv, e) : null);
    const d = al_at(dv, j);
    const mf = xaBeA64EvOwnerAt(bv, [al_at(d, 0n), al_at(d, 1n), null], 0n, n);
    const ok = (
      (!(al_equal(b0, b1)))
        ? (
          (mf >= 0n)
            ? xaBeA64EvCopyLikeP(iv, j, e, cons(mf, xaBeA64EvSameRun(bv, mf, n, al_at(bv, mf))))
            : null
        )
        : null
    );
    return xaBeA64EvDupOverlay(iv, bv, dv, e, n, xaBeA64EvPushRange((al_truthy(ok) ? dv : bv), j, e, acc), pp);
  }
}

/**
 * Final owners `ov` from index `j` with every duplicate run whose code is no copy of the start of its position's main
 * range (xa-be-a64-ev-copy-like-p against the final tiling) given to the code before it (`pv`: the last owner that is no
 * duplicate), as a vector.
 */
export function xaBeA64EvDupCheck(iv: unknown, ov: unknown, j: unknown, n: unknown, acc: unknown): unknown {
  if ((j >= n)) {
    return xaAirListToVec(reverse(acc));
  } else if ((!(al_truthy(xaBeA64EvDupP(al_at(ov, j)))))) {
    return xaBeA64EvDupCheck(iv, ov, al_wrap((j + 1n)), n, cons(al_at(ov, j), acc));
  } else if ((al_at(al_at(ov, j), 3n) === 0n)) {
    return xaBeA64EvDupCheck(iv, ov, al_wrap((j + 1n)), n, cons(al_at(ov, j), acc));
  } else {
    const d = al_at(ov, j);
    const e = xaBeA64EvSameRun(ov, j, n, d);
    const mf = xaBeA64EvOwnerAt(ov, [al_at(d, 0n), al_at(d, 1n), null], 0n, n);
    const ok = (
      (mf >= 0n)
        ? xaBeA64EvCopyLikeP(iv, j, e, cons(mf, xaBeA64EvSameRun(ov, mf, n, al_at(ov, mf))))
        : null
    );
    const pv = ((acc === null) ? sym("pro") : (al_truthy(xaBeA64EvDupP(head(acc))) ? [-1n, -1n, null, 0n] : head(acc)));
    return xaBeA64EvDupCheck(iv, ov, e, n, (al_truthy(ok) ? xaBeA64EvPushRange(ov, j, e, acc) : xaBeA64EvReps(al_wrap((e - j)), pv, acc)));
  }
}

/** First index of ov[j, n) owned by `o` (`equal`), or -1. */
export function xaBeA64EvOwnerAt(ov: unknown, o: unknown, j: unknown, n: unknown): unknown {
  if ((j >= n)) {
    return -1n;
  } else if (al_equal(al_at(ov, j), o)) {
    return j;
  } else {
    return xaBeA64EvOwnerAt(ov, o, al_wrap((j + 1n)), n);
  }
}

/**
 * Final owner vector of the instructions `v` (list `ir`) from the pre-fill owners `os` (`pos`: emitted block
 * positions): unowned glue filled, the hot tiling made monotone, copied code marked as duplicates
 * (xa-be-a64-ev-mark-dups, laid over the tiling by xa-be-a64-ev-dup-overlay). With a shrink-wrapped prefix (frame push
 * at `pp`, prologue region to `re`) the prefix, whose code of a position also met in the body is a duplicate, the
 * prologue region `(pro)` and the body are bound apart, the prefix and the body each made monotone on its own.
 */
export function xaBeA64EvFinalOwners(v: unknown, ir: unknown, os: unknown, pos: unknown): unknown {
  const n = al_len(v);
  const mv = xaAirListToVec(os);
  const pp = xaBeA64EvSwPush(v);
  const re = ((pp < 0n) ? 0n : xaBeA64EvRegionEnd(v, mv, pp, n));
  const os1 = ((pp < 0n) ? os : xaBeA64EvPrefixTwins(v, mv, 0n, pp, re, n, null));
  const f1l = xaBeA64EvFillFwd(xaBeA64EvFill(reverse(os1), reverse(ir), null, null, null), sym("pro"), null);
  const f1 = xaAirListToVec(f1l);
  const dv = xaAirListToVec(xaBeA64EvDupExt(ir, xaBeA64EvMarkDups(ir, os), os, null, null));
  const bv = xaAirListToVec(
    xaAppendFast(
      xaBeA64EvNils(re, null),
      xaBeA64EvColdLbl(xaBeA64EvDrop(ir, re), xaBeA64EvMono(xaBeA64EvDrop(f1l, re), pos, sym("pro"), null, new Map(), null), sym("pro"), null)
    )
  );
  const body = xaBeA64EvDupOverlay(v, bv, dv, re, n, null, -1n);
  const ov0 = xaBeA64EvDupCheck(v, (
    (pp < 0n)
      ? body
      : xaAirListToVec(
        xaAppendFast(
          xaBeA64EvMono(xaBeA64EvPrefixDups(v, f1, xaAirListToVec(os1), 0n, pp, xaBeA64EvHotKeys(v, f1, re, n, new Map()), xaBeA64EvHotBlks(body, 0n, al_len(body), new Map()), new Map(), null), pos, sym("pro"), null, new Map(), null),
          xaAppendFast(
            xaBeA64EvReps(al_wrap((re - pp)), [-1n, -1n, null, 0n], null),
            reverse(xaBeA64EvPushRange(body, 0n, al_len(body), null))
          )
        )
      )
  ), 0n, n, null);
  return xaBeA64EvFixColdOwners(v, ov0, 0n, n, xaBeA64EvColdSet(ov0, 0n, n, new Map()), xaBeA64EvHotBrMap(v, ov0, 0n, n, new Map()), null);
}

/** Set of `(bid . idx)` keys that currently own a cold range in `ov`. */
export function xaBeA64EvColdSet(ov: unknown, j: unknown, n: unknown, m: unknown): unknown {
  if ((j >= n)) {
    return m;
  } else {
    const o = al_at(ov, j);
    return xaBeA64EvColdSet(ov, al_wrap((j + 1n)), n, (
      (vecp(o) && al_truthy(al_at(o, 2n)) && (al_at(o, 0n) >= 0n))
        ? mapPut(m, cons(al_at(o, 0n), al_at(o, 1n)), true)
        : m
    ));
  }
}

/** Branch target label of instruction `ins`, or nil. */
export function xaBeA64EvBrTgt(ins: unknown): unknown {
  const op = head(ins);
  if ((al_eq(op, sym("b")) || al_eq(op, sym("b-far")))) {
    return nth(1n, ins);
  } else if ((al_eq(op, sym("bcond")) ||
    al_eq(op, sym("bcond-far")) ||
    al_eq(op, sym("cbz")) ||
    al_eq(op, sym("cbnz")) ||
    al_eq(op, sym("cbz-far")) ||
    al_eq(op, sym("cbnz-far")))) {
    return nth(2n, ins);
  } else if ((al_eq(op, sym("tbz")) ||
    al_eq(op, sym("tbnz")) ||
    al_eq(op, sym("tbz-far")) ||
    al_eq(op, sym("tbnz-far")))) {
    return nth(3n, ins);
  } else {
    return null;
  }
}

/** Map `lbl -> list of owners` in `ov` that branch to `lbl` (hot, cold, duplicate, or `pro`), built in one O(N) pass. */
export function xaBeA64EvHotBrMap(v: unknown, ov: unknown, j: unknown, n: unknown, m: unknown): unknown {
  if ((j >= n)) {
    return m;
  } else {
    const tg = xaBeA64EvBrTgt(al_at(v, j));
    return xaBeA64EvHotBrMap(v, ov, al_wrap((j + 1n)), n, ((tg === null) ? m : mapPut(m, tg, cons(al_at(ov, j), (m.get(tg) ?? null)))));
  }
}

/** True when owner list `os` contains hot AIR owner `(bid, idx)`. */
export function xaBeA64EvOwnersHasP(os: unknown, bid: unknown, idx: unknown): unknown {
  if ((os === null)) {
    return null;
  } else if (al_truthy((() => {
    const o = head(os);
    return (
      vecp(o) &&
      (
        al_bool((!(al_truthy(al_at(o, 2n))))) &&
        (
          al_bool((!al_truthy(xaBeA64EvDupP(o)))) &&
          (al_bool((al_at(o, 0n) === bid)) && al_bool((al_at(o, 1n) === idx)))
        )
      )
    );
  })())) {
    return true;
  } else {
    return xaBeA64EvOwnersHasP(tail(os), bid, idx);
  }
}

/** True when every entrant in `os` belongs to hot or cold `(bid, idx)` (never `pro`, a duplicate, or another AIR owner). */
// local
function xaBeA64EvOwnersOnlyP(os: unknown, bid: unknown, idx: unknown): unknown {
  if ((os === null)) {
    return true;
  } else if (al_truthy((() => {
    const o = head(os);
    return (
      vecp(o) &&
      (
        al_bool((!al_truthy(xaBeA64EvDupP(o)))) &&
        (al_bool((al_at(o, 0n) === bid)) && al_bool((al_at(o, 1n) === idx)))
      )
    );
  })())) {
    return xaBeA64EvOwnersOnlyP(tail(os), bid, idx);
  } else {
    return null;
  }
}

/** First hot AIR owner `(vec bid idx nil)` (`bid >= 0`, not duplicate) in `os`, or nil. */
// local
function xaBeA64EvFirstHotOwner(os: unknown): unknown {
  if ((os === null)) {
    return null;
  } else if (al_truthy((() => {
    const o = head(os);
    return (
      vecp(o) &&
      (
        al_bool((!(al_truthy(al_at(o, 2n))))) &&
        (al_bool((!al_truthy(xaBeA64EvDupP(o)))) && al_bool((al_at(o, 0n) >= 0n)))
      )
    );
  })())) {
    return head(os);
  } else {
    return xaBeA64EvFirstHotOwner(tail(os));
  }
}

/** True when cold range v[j, e) holds no call other than a noreturn trap `bl` immediately followed by `brk`. */
// local
function xaBeA64EvStubSafeP(v: unknown, j: unknown, e: unknown): unknown {
  if ((j >= e)) {
    return true;
  } else if (al_eq(head(al_at(v, j)), sym("blr"))) {
    return null;
  } else if (al_eq(head(al_at(v, j)), sym("bl"))) {
    return (
      al_truthy(xaBeA64CspEvNoreturnP(nth(1n, al_at(v, j))))
        ? (
          (al_wrap((j + 1n)) < e)
            ? (
              al_eq(head(al_at(v, al_wrap((j + 1n)))), sym("brk"))
                ? xaBeA64EvStubSafeP(v, al_wrap((j + 1n)), e)
                : null
            )
            : null
        )
        : null
    );
  } else {
    return xaBeA64EvStubSafeP(v, al_wrap((j + 1n)), e);
  }
}

/** True when v[j, e) is straight-line (no internal labels, branches, returns, or indirect calls). */
// local
function xaBeA64EvStraightP(v: unknown, j: unknown, e: unknown): unknown {
  if ((j >= e)) {
    return true;
  } else if ((al_eq(head(al_at(v, j)), sym("lbl")) ||
    al_eq(head(al_at(v, j)), sym("blr")) ||
    al_truthy(xaBeA64EvBrP(al_at(v, j))))) {
    return null;
  } else {
    return xaBeA64EvStraightP(v, al_wrap((j + 1n)), e);
  }
}

/** End of a cold sub-run in `ov` starting at `j` with owner `o`, splitting at any `(lbl _)` after `ret`/`brk`/`b`. */
// local
function xaBeA64EvColdRunEnd(v: unknown, ov: unknown, k: unknown, lim: unknown, o: unknown): unknown {
  if (((k >= lim) || (!(al_equal(al_at(ov, k), o))))) {
    return k;
  } else if ((al_eq(head(al_at(v, k)), sym("lbl")) &&
    al_truthy(member(head(al_at(v, al_wrap((k - 1n)))), [sym("ret"), sym("brk"), sym("b"), sym("b-far")])))) {
    return k;
  } else {
    return xaBeA64EvColdRunEnd(v, ov, al_wrap((k + 1n)), lim, o);
  }
}

/**
 * Re-attribute any cold range `[j, e)` in `ov` that fails A-CSP cold-range ownership (its owner no longer branches to
 * its entry label, a non-small-trap range is entered from outside its owner, or a call-free `ret` stub was attributed
 * to an AIR owner) to the actual entering hot owner or prologue stub `(-1 -1 t)` when stub-safe.
 */
export function xaBeA64EvFixColdOwners(v: unknown, ov: unknown, j: unknown, n: unknown, cset: unknown, bmap: unknown, acc: unknown): unknown {
  if ((j >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const o = al_at(ov, j);
    if ((!(vecp(o) && al_truthy(al_at(o, 2n)) && (al_at(o, 0n) >= 0n)))) {
      return xaBeA64EvFixColdOwners(v, ov, al_wrap((j + 1n)), n, cset, bmap, cons(o, acc));
    } else {
      const e = xaBeA64EvColdRunEnd(v, ov, al_wrap((j + 1n)), n, o);
      const l0 = al_at(v, j);
      const lbl = (al_eq(head(l0), sym("lbl")) ? nth(1n, l0) : null);
      const hos = ((lbl === null) ? null : (bmap.get(lbl) ?? null));
      const stubOk = xaBeA64EvStubSafeP(v, j, e);
      const trapP = (
        al_truthy(stubOk)
          ? (al_bool((e > j)) && al_eq(head(al_at(v, al_wrap((e - 1n)))), sym("brk")))
          : null
      );
      const smallTrapP = (
        al_truthy(trapP)
          ? ((al_wrap((e - j)) <= 7n) ? xaBeA64EvStraightP(v, al_wrap((j + 1n)), al_wrap((e - 1n))) : null)
          : null
      );
      const retStubP = (
        al_truthy(stubOk)
          ? (al_bool((e > j)) && al_eq(head(al_at(v, al_wrap((e - 1n)))), sym("ret")))
          : null
      );
      const ok = (
        (!al_truthy(retStubP))
          ? (
            (lbl === null)
              ? true
              : (
                al_truthy(xaBeA64EvOwnersHasP(hos, al_at(o, 0n), al_at(o, 1n)))
                  ? (al_truthy(smallTrapP) ? smallTrapP : xaBeA64EvOwnersOnlyP(hos, al_at(o, 0n), al_at(o, 1n)))
                  : null
              )
          )
          : null
      );
      const ho = ((al_truthy(ok) || (hos === null) || al_truthy(retStubP)) ? null : xaBeA64EvFirstHotOwner(hos));
      const hoOk = (
        vecp(ho)
          ? (
            (!(cset.has(cons(al_at(ho, 0n), al_at(ho, 1n)))))
              ? (al_truthy(smallTrapP) ? smallTrapP : xaBeA64EvOwnersOnlyP(hos, al_at(ho, 0n), al_at(ho, 1n)))
              : null
          )
          : null
      );
      const no = (al_truthy(ok) ? o : (al_truthy(hoOk) ? [al_at(ho, 0n), al_at(ho, 1n), true] : ((al_truthy(trapP) || al_truthy(retStubP)) ? [-1n, -1n, true] : o)));
      const cset1 = (
        ((!al_truthy(ok)) && vecp(no) && (al_at(no, 0n) >= 0n))
          ? mapPut(cset, cons(al_at(no, 0n), al_at(no, 1n)), true)
          : cset
      );
      return xaBeA64EvFixColdOwners(v, ov, e, n, cset1, bmap, xaBeA64EvReps(al_wrap((e - j)), no, acc));
    }
  }
}

/**
 * Pre-fill owners `mv` (a vector, as a list) with every unowned instruction of the shrink-wrapped prefix v[0, pp) but
 * labels, register moves and branches owned like its structural twin in the body v[re, n)
 * (xa-be-a64-ev-twin-p; the first one from the cursor `c` on, else from the body start): the renamed copy of the body
 * code a pass hoisted before the frame push.
 */
export function xaBeA64EvPrefixTwins(v: unknown, mv: unknown, j: unknown, pp: unknown, re: unknown, n: unknown, acc: unknown): unknown {
  return xaBeA64EvTwinsLoop(v, mv, j, pp, re, n, re, acc);
}

/** Loop of xa-be-a64-ev-prefix-twins from index `j` (body cursor `c`). */
export function xaBeA64EvTwinsLoop(v: unknown, mv: unknown, j: unknown, pp: unknown, re: unknown, n: unknown, c: unknown, acc: unknown): unknown {
  if ((j >= al_len(mv))) {
    return reverse(acc);
  } else if (((j >= pp) ||
    (!(al_at(mv, j) === null)) ||
    al_truthy(member(head(al_at(v, j)), [sym("lbl"), sym("mov-rr"), sym("fmov-dd")])) ||
    al_truthy(xaBeA64EvBrP(al_at(v, j))))) {
    return xaBeA64EvTwinsLoop(v, mv, al_wrap((j + 1n)), pp, re, n, c, cons(al_at(mv, j), acc));
  } else {
    const q0 = xaBeA64EvTwinAt(v, mv, al_at(v, j), c, n);
    const q = ((q0 >= 0n) ? q0 : xaBeA64EvTwinAt(v, mv, al_at(v, j), re, c));
    if ((q < 0n)) {
      return xaBeA64EvTwinsLoop(v, mv, al_wrap((j + 1n)), pp, re, n, c, cons(null, acc));
    } else {
      return xaBeA64EvTwinsLoop(v, mv, al_wrap((j + 1n)), pp, re, n, al_wrap((q + 1n)), cons(al_at(mv, q), acc));
    }
  }
}

/** Index of the first hot-owned instruction of v[c, e) twin to `ins` (xa-be-a64-ev-twin-p), or -1. */
export function xaBeA64EvTwinAt(v: unknown, mv: unknown, ins: unknown, c: unknown, e: unknown): unknown {
  if ((c >= e)) {
    return -1n;
  } else if ((pairp(xaBeA64EvPosKey(al_at(mv, c))) && al_truthy(xaBeA64EvTwinP(al_at(v, c), ins)))) {
    return c;
  } else {
    return xaBeA64EvTwinAt(v, mv, ins, al_wrap((c + 1n)), e);
  }
}

/**
 * True when instructions `a` and `b` have the same opcode and operand count and agree at every operand up to register
 * numbers (fixnums 0..30, a renamed copy); a conditional branch's target is not compared (the copy branches to the
 * copy's labels).
 */
export function xaBeA64EvTwinP(a: unknown, b: unknown): unknown {
  return (
    al_eq(head(a), head(b))
      ? (
        (xaListLen(a) === xaListLen(b))
          ? (
            al_truthy(xaBeA64EvBrP(a))
              ? xaBeA64EvTwinOpsP(reverse(tail(reverse(tail(a)))), reverse(tail(reverse(tail(b)))), true)
              : xaBeA64EvTwinOpsP(tail(a), tail(b), true)
          )
          : null
      )
      : null
  );
}

/** Operand loop of xa-be-a64-ev-twin-p (`eq-p`: an operand agreed exactly so far). */
export function xaBeA64EvTwinOpsP(a: unknown, b: unknown, eqP: unknown): unknown {
  if (((a === null) || (b === null))) {
    return ((a === null) ? ((b === null) ? eqP : null) : null);
  } else if (al_equal(head(a), head(b))) {
    return xaBeA64EvTwinOpsP(tail(a), tail(b), true);
  } else if ((numberp(head(a)) &&
    numberp(head(b)) &&
    (head(a) >= 0n) &&
    (head(a) < 31n) &&
    (head(b) >= 0n) &&
    (head(b) < 31n))) {
    return xaBeA64EvTwinOpsP(tail(a), tail(b), eqP);
  } else {
    return null;
  }
}

/** `xs` without its first `k` elements. */
export function xaBeA64EvDrop(xs: unknown, k: unknown): unknown {
  if (((k <= 0n) || (xs === null))) {
    return xs;
  } else {
    return xaBeA64EvDrop(tail(xs), al_wrap((k - 1n)));
  }
}

/** `k` nils on `acc`. */
export function xaBeA64EvNils(k: unknown, acc: unknown): unknown {
  if ((k <= 0n)) {
    return acc;
  } else {
    return xaBeA64EvNils(al_wrap((k - 1n)), cons(null, acc));
  }
}

/** `k` copies of `x` on `acc`. */
export function xaBeA64EvReps(k: unknown, x: unknown, acc: unknown): unknown {
  if ((k <= 0n)) {
    return acc;
  } else {
    return xaBeA64EvReps(al_wrap((k - 1n)), x, cons(x, acc));
  }
}

/**
 * Set of the hot position keys of the owners ov[j, n) of computing instructions (no label, branch or register move:
 * the glue a pass attaches to a position is no copy of its code).
 */
export function xaBeA64EvHotKeys(iv: unknown, ov: unknown, j: unknown, n: unknown, m: unknown): unknown {
  if ((j >= n)) {
    return m;
  } else {
    const k = (
      (al_truthy(member(head(al_at(iv, j)), [sym("lbl"), sym("mov-rr"), sym("fmov-dd")])) ||
        al_truthy(xaBeA64EvBrP(al_at(iv, j))))
        ? null
        : xaBeA64EvPosKey(al_at(ov, j))
    );
    return xaBeA64EvHotKeys(iv, ov, al_wrap((j + 1n)), n, ((k === null) ? m : mapPut(m, k, true)));
  }
}

/**
 * Owners ov[j, e) (filled; `tv` before the fill, the body twins found) of a shrink-wrapped prefix, in order: the code
 * of a position the body also holds (`ks`) is a duplicate of it when it is that position's twin (or a branch or label
 * continuing such a copy), else code of no AIR owner (`(vec -1 -1 nil 0)`, glue a pass made); a position only the prefix
 * runs keeps its owner unless it comes back after other code (`kd`: the ones met), then glue of the code before it.
 */
export function xaBeA64EvPrefixDups(iv: unknown, ov: unknown, tv: unknown, j: unknown, e: unknown, ks: unknown, bks: unknown, kd: unknown, acc: unknown): unknown {
  if ((j >= e)) {
    return reverse(acc);
  } else {
    const o = al_at(ov, j);
    const k = xaBeA64EvPosKey(o);
    const pv = (pairp(acc) ? head(acc) : null);
    const glueP = (
      al_eq(head(al_at(iv, j)), sym("lbl"))
        ? true
        : al_or(
          xaBeA64EvBrP(al_at(iv, j)),
          () => member(head(al_at(iv, j)), [sym("mov-rr"), sym("fmov-dd")])
        )
    );
    const pvOk = (
      al_truthy(glueP)
        ? (vecp(pv) && al_bool((!(al_truthy(xaBeA64EvDupP(pv)) && (al_at(pv, 3n) === 0n)))))
        : null
    );
    const o1 = ((pairp(k) && ks.has(k)) ? (al_equal(al_at(tv, j), o) ? [al_at(o, 0n), al_at(o, 1n), null, 1n] : (al_truthy(pvOk) ? pv : [-1n, -1n, null, 0n])) : ((pairp(k) && bks.has(head(k))) ? (al_truthy(pvOk) ? pv : [-1n, -1n, null, 0n]) : ((vecp(pv) && ((!vecp(o)) || (pairp(k) && kd.has(k) && (!(al_equal(o, pv)))))) ? pv : o)));
    return xaBeA64EvPrefixDups(iv, ov, tv, al_wrap((j + 1n)), e, ks, bks, ((pairp(k) && al_equal(o1, o)) ? mapPut(kd, k, true) : kd), cons(o1, acc));
  }
}

/**
 * End of the prologue region of the shrink-wrapped frame push at `pp` (the push, the stores and register moves after it
 * and the jump into the body; a label, call, conditional branch or other AIR-owned instruction of the pre-fill owners
 * `mv` ends it).
 */
export function xaBeA64EvRegionEnd(iv: unknown, mv: unknown, j: unknown, n: unknown): unknown {
  const ins = ((j < n) ? al_at(iv, j) : null);
  if (((ins === null) ||
    ((!(al_equal(ins, [sym("stp-pre"), 29n, 30n, 31n, -2n]))) &&
      (!(al_eq(head(ins), sym("mov-rr")))) &&
      (al_truthy(member(head(ins), [sym("lbl"), sym("bl"), sym("blr")])) ||
        pairp(xaBeA64EvPosKey(al_at(mv, j))) ||
        (al_truthy(xaBeA64EvBrP(ins)) && (!(al_eq(head(ins), sym("b"))))))))) {
    return j;
  } else if (al_eq(head(ins), sym("b"))) {
    return al_wrap((j + 1n));
  } else {
    return xaBeA64EvRegionEnd(iv, mv, al_wrap((j + 1n)), n);
  }
}

/** End of the run of owners equal to `o` in dv[j, n). */
export function xaBeA64EvSameRun(dv: unknown, j: unknown, n: unknown, o: unknown): unknown {
  if (((j >= n) || (!(al_equal(al_at(dv, j), o))))) {
    return j;
  } else {
    return xaBeA64EvSameRun(dv, al_wrap((j + 1n)), n, o);
  }
}

/** Owner in `bv` of the nearest non-label instruction from `j` stepping by `d` (-1 or 1), or nil past either end. */
export function xaBeA64EvNonlblOwner(iv: unknown, bv: unknown, j: unknown, d: unknown): unknown {
  if (((j < 0n) || (j >= al_len(bv)))) {
    return null;
  } else if (al_eq(head(al_at(iv, j)), sym("lbl"))) {
    return xaBeA64EvNonlblOwner(iv, bv, al_wrap((j + d)), d);
  } else {
    return al_at(bv, j);
  }
}

/** `acc` with v[s, e) pushed in order. */
export function xaBeA64EvPushRange(v: unknown, s: unknown, e: unknown, acc: unknown): unknown {
  if ((s >= e)) {
    return acc;
  } else {
    return xaBeA64EvPushRange(v, al_wrap((s + 1n)), e, cons(al_at(v, s), acc));
  }
}

/**
 * True when the last instruction of ov[0, j] with an owner (an unowned label skipped) is owned by the prologue (`pro`,
 * nil, or its cold code `(-1 ...)`): code a shrink-wrapped prefix reaches stays in the prologue's code.
 */
export function xaBeA64EvProBeforeP(iv: unknown, ov: unknown, j: unknown): unknown {
  if ((j < 0n)) {
    return true;
  } else if ((al_eq(head(al_at(iv, j)), sym("lbl")) &&
    (!(vecp(al_at(ov, j)))) &&
    (!(al_eq(al_at(ov, j), sym("pro")))))) {
    return xaBeA64EvProBeforeP(iv, ov, al_wrap((j - 1n)));
  } else {
    const o = al_at(ov, j);
    return (al_bool((!vecp(o))) || al_bool((al_at(o, 0n) < 0n)));
  }
}

/** The run `(s . e)` of `runs` holding index `j`, or nil. */
export function xaBeA64EvRunOfIdx(runs: unknown, j: unknown): unknown {
  if ((runs === null)) {
    return null;
  } else if (((j >= head(head(runs))) && (j < tail(head(runs))))) {
    return head(runs);
  } else {
    return xaBeA64EvRunOfIdx(tail(runs), j);
  }
}

/** First non-label index from `s` (the first instruction a run's copy number is counted at). */
export function xaBeA64EvRunFirst(iv: unknown, s: unknown): unknown {
  if (((s >= al_len(iv)) || (!(al_eq(head(al_at(iv, s)), sym("lbl")))))) {
    return s;
  } else {
    return xaBeA64EvRunFirst(iv, al_wrap((s + 1n)));
  }
}

/** Maximal runs `(owner start end)` of equal owner keys `kv` over the owner vector ov[j, n) from the run opened at `s`. */
export function xaBeA64EvRuns(ov: unknown, kv: unknown, j: unknown, n: unknown, s: unknown, acc: unknown): unknown {
  if ((j >= n)) {
    return reverse(((s < n) ? cons([al_at(ov, s), s, n], acc) : acc));
  } else if ((al_at(kv, j) === al_at(kv, s))) {
    return xaBeA64EvRuns(ov, kv, al_wrap((j + 1n)), n, s, acc);
  } else {
    return xaBeA64EvRuns(ov, kv, al_wrap((j + 1n)), n, j, cons([al_at(ov, s), s, j], acc));
  }
}

/** Map `bid -> emitted position` of the block order `ord` from position `i`. */
export function xaBeA64EvPosMap(ord: unknown, i: unknown, m: unknown): unknown {
  if ((ord === null)) {
    return m;
  } else {
    return xaBeA64EvPosMap(tail(ord), al_wrap((i + 1n)), mapPut(m, head(ord), i));
  }
}

/** AIR instruction `idx` of block `bid` of `air-fn` (its terminator when `idx` is the instruction count), or nil. */
export function xaBeA64EvAirIns(airFn: unknown, bid: unknown, idx: unknown): unknown {
  const blks = xaAirFnBlocks(airFn);
  if (((bid < 0n) || (bid >= xaAirVNblks(blks)))) {
    return null;
  } else {
    const blk = xaAirVBlkAt(blks, bid);
    const insts = xaAirBlkInsts(blk);
    const ni = xaAirVNinsts(insts);
    if ((idx < 0n)) {
      return null;
    } else if ((idx < ni)) {
      return xaAirVInstAt(insts, idx);
    } else if ((idx === ni)) {
      return xaAirBlkTerm(blk);
    } else {
      return null;
    }
  }
}

/**
 * True when the machine call `m` (in a cold range when `cold-p`) is the call of AIR call instruction `ins`: the callee
 * label for `call` / `call.u`, the runtime label for `call.rt`, `blr` (hot) or `bl rt_call_clo` for `call.clo`, and
 * any `bl` / `blr` for `call.ext*`.
 */
export function xaBeA64EvCallMatchP(ins: unknown, m: unknown, coldP: unknown, fnLblMap: unknown): unknown {
  const op = ((ins === null) ? "" : xaBeA64OpStr(xaAirInstOp(ins)));
  if ((al_equal(op, "call") || al_equal(op, "call.u"))) {
    return (
      al_eq(head(m), sym("bl")) &&
      (
        al_bool((!al_truthy(coldP))) &&
        al_equal(nth(1n, m), xaBeA64FnLbl(xaAirVCalleeName(xaAirInstArgs(ins)), fnLblMap))
      )
    );
  } else if (al_equal(op, "call.rt")) {
    return (
      al_eq(head(m), sym("bl")) &&
      (al_bool((!al_truthy(coldP))) && al_equal(nth(1n, m), xaAirVCalleeName(xaAirInstArgs(ins))))
    );
  } else if ((al_equal(op, "call.clo") || al_equal(op, "h.mv.call"))) {
    if (al_eq(head(m), sym("blr"))) {
      return al_bool((!al_truthy(coldP)));
    } else {
      return al_equal(nth(1n, m), "rt_call_clo");
    }
  } else if ((al_equal(op, "call.ext") || al_equal(op, "call.ext.raw"))) {
    return al_bool((!al_truthy(coldP)));
  } else {
    return null;
  }
}

/** MIR flags of AIR instruction `idx` of block `bid` in the MIR function `mfn`, or 0. */
export function xaBeA64EvMflags(mfn: unknown, bid: unknown, idx: unknown): unknown {
  const blks = xaAirRaMfnBlks(mfn);
  if (((bid < 0n) || (bid >= al_len(blks)))) {
    return 0n;
  } else {
    const mis = al_vec_ref(al_vec_ref(blks, bid), 4n);
    if (((idx < 0n) || (idx >= al_len(mis)))) {
      return 0n;
    } else {
      return xaAirRaMinstFlags(al_vec_ref(mis, idx));
    }
  }
}

/** Path name of owner `o` for AIR instruction `ins` (`two-p`: a `call.clo` with a cold slow path). */
export function xaBeA64EvPath(o: unknown, twoP: unknown): unknown {
  if ((al_truthy(xaBeA64EvDupP(o)) && (al_at(o, 3n) === 0n))) {
    return "(pro)";
  } else if (al_truthy(xaBeA64EvDupP(o))) {
    return ("(dup " + (al_str(al_at(o, 3n)) + ")"));
  } else if (al_truthy(al_at(o, 2n))) {
    if (al_truthy(twoP)) {
      return "slow";
    } else {
      return "(rt-cold 0)";
    }
  } else if (al_truthy(twoP)) {
    return "fast";
  } else {
    return "main";
  }
}

/** Owner keys (xa-be-a64-ev-key) of the owner vector ov[j, n), on `acc`, as a vector. */
export function xaBeA64EvKeys(ov: unknown, pos: unknown, j: unknown, n: unknown, acc: unknown): unknown {
  if ((j >= n)) {
    return xaAirListToVec(reverse(acc));
  } else {
    return xaBeA64EvKeys(ov, pos, al_wrap((j + 1n)), n, cons(xaBeA64EvKey(al_at(ov, j), pos), acc));
  }
}

/** True when some cold run of `runs` is owned by AIR instruction `(bid, idx)`. */
export function xaBeA64EvHasColdP(runs: unknown, bid: unknown, idx: unknown): unknown {
  if ((runs === null)) {
    return null;
  } else if (al_truthy((() => {
    const o = head(head(runs));
    return (
      vecp(o)
        ? (
          al_truthy(al_at(o, 2n))
            ? (al_bool((al_at(o, 0n) === bid)) && al_bool((al_at(o, 1n) === idx)))
            : null
        )
        : null
    );
  })())) {
    return true;
  } else {
    return xaBeA64EvHasColdP(tail(runs), bid, idx);
  }
}

/** True when AIR instruction `(bid, idx)` of `afn` is a `call.clo` lowered with a cold slow path (`runs`). */
export function xaBeA64EvTwoP(afn: unknown, runs: unknown, bid: unknown, idx: unknown): unknown {
  const ins = xaBeA64EvAirIns(afn, bid, idx);
  return (
    (!(ins === null))
      ? (
        al_equal(xaBeA64OpStr(xaAirInstOp(ins)), "call.clo")
          ? xaBeA64EvHasColdP(runs, bid, idx)
          : null
      )
      : null
  );
}

/** `(blk idx path start end)` text of one range of owner `o`. */
export function xaBeA64EvRngText(bid: unknown, idx: unknown, path: unknown, s: unknown, e: unknown): unknown {
  return xaCat5(
    xaCat4(" (", al_str(bid), " ", al_str(idx)),
    " ",
    path,
    " ",
    xaCat4(al_str(s), " ", al_str(e), ")")
  );
}

/**
 * The imap entries `(owner start end)` in final order: every run, with an empty hot range (owner `(vec bid idx nil)`) at
 * its block's next code position for each AIR position without code (`cb`/`ni`: the open hot block and its next
 * position; `seen`: blocks opened), every block without code at the end `n`. The prologue region's runs are dropped.
 */
export function xaBeA64EvSeq(runs: unknown, afn: unknown, n: unknown, cb: unknown, ni: unknown, seen: unknown, acc: unknown): unknown {
  if ((runs === null)) {
    return xaBeA64EvSeqRest(afn, 0n, n, seen, xaBeA64EvClose(afn, cb, ni, n, acc));
  } else {
    const r = head(runs);
    const o = nth(0n, r);
    if ((!vecp(o))) {
      return xaBeA64EvSeq(tail(runs), afn, n, cb, ni, seen, acc);
    } else if ((al_truthy(al_at(o, 2n)) || al_truthy(xaBeA64EvDupP(o)))) {
      return xaBeA64EvSeq(tail(runs), afn, n, cb, ni, seen, cons(r, acc));
    } else if (al_equal(al_at(o, 0n), cb)) {
      return xaBeA64EvSeq(tail(runs), afn, n, cb, al_wrap((al_at(o, 1n) + 1n)), seen, cons(r, xaBeA64EvEmpties(cb, ni, al_at(o, 1n), nth(1n, r), acc)));
    } else {
      const a1 = xaBeA64EvClose(afn, cb, ni, nth(1n, r), acc);
      return xaBeA64EvSeq(tail(runs), afn, n, al_at(o, 0n), al_wrap((al_at(o, 1n) + 1n)), mapPut(seen, al_at(o, 0n), true), cons(r, xaBeA64EvEmpties(al_at(o, 0n), 0n, al_at(o, 1n), nth(1n, r), a1)));
    }
  }
}

/** Empty hot ranges of block `bid` positions [i, k) at `pos`, consed on `acc`. */
export function xaBeA64EvEmpties(bid: unknown, i: unknown, k: unknown, pos: unknown, acc: unknown): unknown {
  if ((i >= k)) {
    return acc;
  } else {
    return xaBeA64EvEmpties(bid, al_wrap((i + 1n)), k, pos, cons([[bid, i, null], pos, pos], acc));
  }
}

/** `acc` with the open block `cb`'s remaining positions from `ni` through its terminator as empty ranges at `pos`. */
export function xaBeA64EvClose(afn: unknown, cb: unknown, ni: unknown, pos: unknown, acc: unknown): unknown {
  if (((cb === null) || (cb < 0n))) {
    return acc;
  } else {
    return xaBeA64EvEmpties(cb, ni, al_wrap((xaAirVNinsts(xaAirBlkInsts(xaAirVBlkAt(xaAirFnBlocks(afn), cb))) + 1n)), pos, acc);
  }
}

/** `acc` (reversed entries) completed with empty ranges at `n` for every block from `b` not `seen`, in order. */
export function xaBeA64EvSeqRest(afn: unknown, b: unknown, n: unknown, seen: unknown, acc: unknown): unknown {
  if ((b >= xaAirVNblks(xaAirFnBlocks(afn)))) {
    return reverse(acc);
  } else {
    return xaBeA64EvSeqRest(afn, al_wrap((b + 1n)), n, seen, (seen.has(b) ? acc : xaBeA64EvClose(afn, b, 0n, n, acc)));
  }
}

/** imap range texts of the sequence entries `es`, on `acc`. */
export function xaBeA64EvSeqText(es: unknown, afn: unknown, runs: unknown, acc: unknown): unknown {
  if ((es === null)) {
    return acc;
  } else {
    const o = nth(0n, head(es));
    return xaBeA64EvSeqText(tail(es), afn, runs, cons(
      xaBeA64EvRngText(al_at(o, 0n), al_at(o, 1n), xaBeA64EvPath(o, xaBeA64EvTwoP(afn, runs, al_at(o, 0n), al_at(o, 1n))), nth(1n, head(es)), nth(2n, head(es))),
      acc
    ));
  }
}

/** Hot runs (`cold-p` nil) or cold runs (`cold-p` t) of `runs` with an AIR owner (prologue runs excluded from hot). */
export function xaBeA64EvSelRuns(runs: unknown, coldP: unknown, acc: unknown): unknown {
  if ((runs === null)) {
    return reverse(acc);
  } else {
    const o = head(head(runs));
    return xaBeA64EvSelRuns(tail(runs), coldP, (
      (vecp(o) &&
        (!al_truthy(xaBeA64EvDupP(o))) &&
        al_eq(al_bool((!(al_at(o, 2n) === null))), coldP) &&
        (al_truthy(coldP) || (al_at(o, 0n) >= 0n)))
        ? cons(head(runs), acc)
        : acc
    ));
  }
}

/**
 * `(calls ...)` records of v[j, n) on `acc` (text) with the bound AIR calls `(j bid idx path flags)` on `bound`:
 * a call matching its owner's AIR call (xa-be-a64-ev-call-match-p, first match per range) gets `(air BLK IDX PATH)`
 * and the instruction's MIR safepoint bit, any other call its machine-shape origin (xa-be-a64-csp-ev-origin).
 */
export function xaBeA64EvCalls(v: unknown, j: unknown, n: unknown, own: unknown, kv: unknown, afn: unknown, mfn: unknown, runs: unknown, fnLblMap: unknown, used: unknown, acc: unknown, bound: unknown): unknown {
  if ((j >= n)) {
    return cons(reverse(acc), reverse(bound));
  } else {
    const m = al_at(v, j);
    const o = al_at(own, j);
    if ((!(al_eq(head(m), sym("bl")) || al_eq(head(m), sym("blr"))))) {
      return xaBeA64EvCalls(v, al_wrap((j + 1n)), n, own, kv, afn, mfn, runs, fnLblMap, used, acc, bound);
    } else {
      const hit = (
        vecp(o)
          ? (
            (al_at(o, 0n) >= 0n)
              ? (
                (!(used.has(al_at(kv, j))))
                  ? xaBeA64EvCallMatchP(xaBeA64EvAirIns(afn, al_at(o, 0n), al_at(o, 1n)), m, al_at(o, 2n), fnLblMap)
                  : null
              )
              : null
          )
          : null
      );
      if (al_truthy(hit)) {
        const fl = xaBeA64EvMflags(mfn, al_at(o, 0n), al_at(o, 1n));
        const path = xaBeA64EvPath(o, xaBeA64EvTwoP(afn, runs, al_at(o, 0n), al_at(o, 1n)));
        return xaBeA64EvCalls(v, al_wrap((j + 1n)), n, own, kv, afn, mfn, runs, fnLblMap, mapPut(used, al_at(kv, j), true), cons(
          xaCat5(
            xaCat3(" (", al_str(j), " (air "),
            al_str(al_at(o, 0n)),
            " ",
            al_str(al_at(o, 1n)),
            xaCat5(" ", path, ") ", al_str((fl & 1n)), ")")
          ),
          acc
        ), cons([j, al_at(o, 0n), al_at(o, 1n), path, fl], bound));
      } else {
        const og = xaBeA64CspEvOrigin(v, j, n);
        return xaBeA64EvCalls(v, al_wrap((j + 1n)), n, own, kv, afn, mfn, runs, fnLblMap, used, cons(
          (" (" + (al_str(j) + (" " + (og + (al_truthy(stringEqAt(og, 0n, "(rt trap")) ? " 0)" : " 1)"))))),
          acc
        ), bound);
      }
    }
  }
}

/**
 * `(site ...)` texts on `acc`: every recognized cold-safepoint save plan of xa-be-a64-csp-ev-plan (`(rt alloc)` slow
 * paths and bridge saves included), and an empty `(site J (plan))` for each bound AIR call converted to a cold
 * safepoint (MIR flag 256, `bound`) whose call saves nothing.
 */
export function xaBeA64EvSites(v: unknown, sp: unknown, n: unknown, nn: unknown, bound: unknown, acc: unknown): unknown {
  if ((bound === null)) {
    return acc;
  } else {
    const b = head(bound);
    const j = nth(0n, b);
    return xaBeA64EvSites(v, sp, n, nn, tail(bound), (
      ((!((nth(4n, b) & 256n) === 0n)) &&
        (xaBeA64CspEvPlan(
          xaBeA64CspEvSaves(v, sp, xaBeA64CspEvRunStart(v, al_wrap((j - 1n))), j, null),
          v,
          sp,
          j,
          xaBeA64CspEvRunStart(v, al_wrap((j - 1n))),
          n,
          nn,
          null
        ) === null))
        ? cons((" (site " + (al_str(j) + " (plan))")), acc)
        : acc
    ));
  }
}

/**
 * Set of the machine call indices of the bound AIR calls `bound` (`(j bid idx path flags)`) that are no cold safepoint
 * (MIR flag 256 clear): their frame stores and loads are spills, never a save plan.
 */
export function xaBeA64EvOrdinary(bound: unknown, m: unknown): unknown {
  if ((bound === null)) {
    return m;
  } else {
    return xaBeA64EvOrdinary(tail(bound), (((nth(4n, head(bound)) & 256n) === 0n) ? mapPut(m, nth(0n, head(bound)), true) : m));
  }
}

/** Index of the first instruction of v[s, e) writing register `loc` (as xa-be-a64-ev-last-def), or -1. */
export function xaBeA64EvFirstDef(v: unknown, s: unknown, e: unknown, loc: unknown): unknown {
  if ((s >= e)) {
    return -1n;
  } else if (al_truthy(xaBeA64EvWritesP(al_at(v, s), loc))) {
    return s;
  } else {
    return xaBeA64EvFirstDef(v, al_wrap((s + 1n)), e, loc);
  }
}

/**
 * Index of the last instruction of v[s, e) writing register `loc` ("xN" / "dN"; "" for any GPR other than x29, x30
 * or sp, or any FP register), or -1.
 */
export function xaBeA64EvLastDef(v: unknown, s: unknown, e: unknown, loc: unknown): unknown {
  if ((e <= s)) {
    return -1n;
  } else if (al_truthy(xaBeA64EvWritesP(al_at(v, al_wrap((e - 1n))), loc))) {
    return al_wrap((e - 1n));
  } else {
    return xaBeA64EvLastDef(v, s, al_wrap((e - 1n)), loc);
  }
}

/**
 * xa-be-a64-ev-last-def over an instruction's own range, where a backend call (a `bl` / `blr` in the range of an AIR
 * instruction that is no call, such as the `rt_alloc_clo` of an `h.clo.new`) also writes its result `x0`.
 */
export function xaBeA64EvLastDefBl(v: unknown, s: unknown, e: unknown, loc: unknown): unknown {
  if ((e <= s)) {
    return -1n;
  } else if (al_truthy(xaBeA64EvWritesP(al_at(v, al_wrap((e - 1n))), loc))) {
    return al_wrap((e - 1n));
  } else if ((al_truthy(member(head(al_at(v, al_wrap((e - 1n)))), [sym("bl"), sym("blr")])) &&
    (al_equal(loc, "x0") || al_equal(loc, "")))) {
    return al_wrap((e - 1n));
  } else {
    return xaBeA64EvLastDefBl(v, s, al_wrap((e - 1n)), loc);
  }
}

/** Register name of the RA location of AIR value `nm` (`bind` slots 7 and 8: vmap and locations), or "". */
export function xaBeA64EvRaReg(bind: unknown, nm: unknown): unknown {
  const vid = xaAirRaVmapGet(al_at(bind, 7n), nm);
  const loc = ((vid === null) ? null : xaBeA64RaLoc(al_at(bind, 8n), vid));
  if ((stringp(loc) &&
    (al_len(loc) >= 2n) &&
    (al_truthy(stringEqAt(loc, 0n, "x")) || al_truthy(stringEqAt(loc, 0n, "d"))) &&
    (xaBeA64GprId(loc) < 29n))) {
    return loc;
  } else {
    return "";
  }
}

/**
 * True when the register allocator gave AIR value `nm` a location (a register or a frame slot; a value fused into its
 * user, such as a compare feeding a branch, has none and gets no def anchor).
 */
export function xaBeA64EvLocP(bind: unknown, nm: unknown): unknown {
  const vid = xaAirRaVmapGet(al_at(bind, 7n), nm);
  return (al_bool((!(vid === null))) && al_bool((!(xaBeA64RaLoc(al_at(bind, 8n), vid) === null))));
}

/**
 * Def anchor index of result 0 (RA register `loc`) of hot run `h` in `hs`: own range write, else fused `pv` before
 * forwarding into `nx` (skipping `nx` when `nx` or its fused successor owns `loc`), else -1.
 */
export function xaBeA64EvAnchor(v: unknown, h: unknown, hs: unknown, loc: unknown, afn: unknown, bind: unknown): unknown {
  const s = nth(1n, h);
  const e = nth(2n, h);
  const codeP = (al_bool((s < e)) && al_bool((!(al_truthy(xaBeA64EvLblsOnlyP(v, s, e))))));
  const j0 = (al_equal(loc, "") ? -1n : xaBeA64EvLastDefBl(v, s, e, loc));
  const j0a = (
    ((j0 >= 0n) && (al_wrap((j0 + 1n)) < e))
      ? (() => {
        const jn2 = xaBeA64EvLastNonaddr(v, al_wrap((j0 + 1n)), e);
        if (((jn2 >= 0n) &&
          al_truthy(member(
            head(al_at(v, jn2)),
            [
              sym("add-r"),
              sym("sub-r"),
              sym("add-i"),
              sym("sub-i"),
              sym("mul"),
              sym("madd"),
              sym("msub"),
              sym("and-r"),
              sym("orr-r"),
              sym("eor-r")
            ]
          )))) {
          return jn2;
        } else {
          return j0;
        }
      })()
      : j0
  );
  const nx = (al_truthy(codeP) ? null : xaBeA64EvNextRun(hs, al_at(nth(0n, h), 0n), e));
  const pv0 = (al_truthy(codeP) ? null : xaBeA64EvPrevRun(hs, al_at(nth(0n, h), 0n), s, null));
  const pv = (
    ((!(pv0 === null)) && (al_at(nth(0n, pv0), 1n) === al_wrap((al_at(nth(0n, h), 1n) - 1n))))
      ? pv0
      : null
  );
  const nrl = ((nx === null) ? "" : xaBeA64EvOwnerReg(afn, bind, nth(0n, nx)));
  const jn = (
    ((nx === null) ||
      al_equal(loc, "") ||
      al_equal(nrl, loc) ||
      al_truthy(xaBeA64EvHasCallP(v, nth(1n, nx), nth(2n, nx))) ||
      (al_truthy(xaBeA64EvFusedNextP(afn, hs, bind, nth(0n, nx), nrl, v, nx)) &&
        al_equal(xaBeA64EvOwnerReg(afn, bind, [al_at(nth(0n, nx), 0n), al_wrap((al_at(nth(0n, nx), 1n) + 1n)), al_at(nth(0n, nx), 2n)]), loc)))
      ? -1n
      : xaBeA64EvFirstDef(v, nth(1n, nx), nth(2n, nx), loc)
  );
  const jp = (
    ((pv === null) ||
      al_equal(loc, "") ||
      al_truthy(xaBeA64EvHasCallP(v, nth(1n, pv), nth(2n, pv))))
      ? -1n
      : xaBeA64EvLastDef(v, nth(1n, pv), nth(2n, pv), loc)
  );
  if ((j0a >= 0n)) {
    return j0a;
  } else if (al_truthy(codeP)) {
    const pp = xaBeA64EvPushAt(v, s, e);
    if ((pp > s)) {
      return xaBeA64EvSpillDef(v, s, pp);
    } else {
      return xaBeA64EvSpillDef(v, s, e);
    }
  } else if (((jp >= 0n) &&
    al_truthy(xaBeA64EvFusedNextP(afn, hs, bind, nth(0n, pv), xaBeA64EvOwnerReg(afn, bind, nth(0n, pv)), v, pv)))) {
    return jp;
  } else if ((jn >= 0n)) {
    return jn;
  } else {
    return jp;
  }
}

/** True when v[s, e) holds labels only (a range with no code: the block label of an instruction lowered elsewhere). */
export function xaBeA64EvLblsOnlyP(v: unknown, s: unknown, e: unknown): unknown {
  if ((s >= e)) {
    return true;
  } else if ((!(al_eq(head(al_at(v, s)), sym("lbl"))))) {
    return null;
  } else {
    return xaBeA64EvLblsOnlyP(v, al_wrap((s + 1n)), e);
  }
}

/**
 * Anchor of a value without an RA register (a frame slot) in the non-empty range v[s, e): the last write of the
 * register the range's last frame store stores (the value's bits on their way to its slot), else the last register
 * write that is no frame address computation (`add`/`sub` of x29 into a scratch address register), or -1.
 */
export function xaBeA64EvSpillDef(v: unknown, s: unknown, e: unknown): unknown {
  const k = xaBeA64EvLastStore(v, s, e);
  const r = ((k < 0n) ? "" : (al_truthy(member(head(al_at(v, k)), [sym("stur-d"), sym("str-d")])) ? ("d" + al_str(nth(1n, al_at(v, k)))) : xaBeA64EvAnchorReg([sym("ldur-x"), nth(1n, al_at(v, k))], "")));
  const j = (al_equal(r, "") ? -1n : xaBeA64EvLastDefBl(v, s, k, r));
  if ((j >= 0n)) {
    return j;
  } else {
    return xaBeA64EvLastDupLoop(v, s, e, -1n);
  }
}

/** Index of the last non-nil-scrub 8-byte X or D store of v[s, e), or -1. */
export function xaBeA64EvLastStore(v: unknown, s: unknown, e: unknown): unknown {
  if ((e <= s)) {
    return -1n;
  } else if ((al_truthy(member(
      head(al_at(v, al_wrap((e - 1n)))),
      [sym("stur-x"), sym("str-x"), sym("stur-d"), sym("str-d")]
    )) &&
    (!(al_truthy(member(head(al_at(v, al_wrap((e - 1n)))), [sym("stur-x"), sym("str-x")])) &&
      al_equal(nth(1n, al_at(v, al_wrap((e - 1n)))), 16n) &&
      al_truthy((() => {
        const d16 = xaBeA64EvLastDefBl(v, s, al_wrap((e - 1n)), "x16");
        return (al_bool((d16 >= 0n)) && al_equal(al_at(v, d16), [sym("movz"), 16n, 7n, 0n]));
      })()))))) {
    return al_wrap((e - 1n));
  } else {
    return xaBeA64EvLastStore(v, s, al_wrap((e - 1n)));
  }
}

/**
 * Index of the last register write of v[s, e) that is no x29-relative address computation or far-offset scratch
 * register restore (`(sub-i/sub-i12 R 29 OFF); (ldr-x R R 0)`), or -1.
 */
export function xaBeA64EvLastNonaddr(v: unknown, s: unknown, e: unknown): unknown {
  const j = xaBeA64EvLastDef(v, s, e, "");
  if ((j < 0n)) {
    return -1n;
  } else if ((al_truthy(member(head(al_at(v, j)), [sym("add-i"), sym("sub-i"), sym("add-i12"), sym("sub-i12")])) &&
    al_equal(nth(2n, al_at(v, j)), 29n))) {
    return xaBeA64EvLastNonaddr(v, s, j);
  } else if ((al_eq(head(al_at(v, j)), sym("ldr-x")) &&
    al_equal(nth(1n, al_at(v, j)), nth(2n, al_at(v, j))) &&
    al_equal(nth(3n, al_at(v, j)), 0n) &&
    (j > s) &&
    al_truthy(member(head(al_at(v, al_wrap((j - 1n)))), [sym("sub-i"), sym("sub-i12")])) &&
    al_equal(nth(1n, al_at(v, al_wrap((j - 1n)))), nth(1n, al_at(v, j))) &&
    al_equal(nth(2n, al_at(v, al_wrap((j - 1n)))), 29n))) {
    return xaBeA64EvLastNonaddr(v, s, al_wrap((j - 1n)));
  } else if ((al_equal(al_at(v, j), [sym("movz"), 16n, 7n, 0n]) && (xaBeA64EvLastDef(v, s, j, "") >= 0n))) {
    return xaBeA64EvLastNonaddr(v, s, j);
  } else {
    return j;
  }
}

/** RA register of the first result of the AIR instruction of owner `o` ("" for none, a terminator or a frame slot). */
export function xaBeA64EvOwnerReg(afn: unknown, bind: unknown, o: unknown): unknown {
  const ins = xaBeA64EvAirIns(afn, al_at(o, 0n), al_at(o, 1n));
  const ds = (
    ((ins === null) || al_truthy(xaBeA64EvTermP(afn, al_at(o, 0n), al_at(o, 1n))))
      ? null
      : xaAirInstDsts(ins)
  );
  if (pairp(ds)) {
    return xaBeA64EvRaReg(bind, xaAirVDstName(head(ds)));
  } else {
    return "";
  }
}

/** The non-empty run of `hs` holding index `j`, or nil. */
export function xaBeA64EvRunOf(hs: unknown, j: unknown): unknown {
  if ((hs === null)) {
    return null;
  } else if (((j >= nth(1n, head(hs))) && (j < nth(2n, head(hs))))) {
    return head(hs);
  } else {
    return xaBeA64EvRunOf(tail(hs), j);
  }
}

/**
 * Key of the `claimed` map of an anchor `j` binding RA location `rloc`: the index and the register it writes for it (a
 * pair load anchors two values, one per register).
 */
export function xaBeA64EvClaimKey(v: unknown, j: unknown, rloc: unknown): unknown {
  return (al_str(j) + (":" + xaBeA64EvAnchorReg(al_at(v, j), rloc)));
}

/** Index of the last register write of v[s, e) not `claimed` by another value's anchor, or -1. */
export function xaBeA64EvLastFree(v: unknown, s: unknown, e: unknown, claimed: unknown): unknown {
  const j = xaBeA64EvLastDef(v, s, e, "");
  if ((j < 0n)) {
    return -1n;
  } else if (claimed.has(xaBeA64EvClaimKey(v, j, ""))) {
    return xaBeA64EvLastFree(v, s, j, claimed);
  } else {
    return j;
  }
}

/** Last non-empty hot run of block `bid` ending at `s` in `hs` (the code an empty range's lowering merged into), or nil. */
export function xaBeA64EvPrevRun(hs: unknown, bid: unknown, s: unknown, acc: unknown): unknown {
  if ((hs === null)) {
    return acc;
  } else if (((al_at(nth(0n, head(hs)), 0n) === bid) &&
    (nth(2n, head(hs)) === s) &&
    (nth(1n, head(hs)) < nth(2n, head(hs))))) {
    return xaBeA64EvPrevRun(tail(hs), bid, s, head(hs));
  } else {
    return xaBeA64EvPrevRun(tail(hs), bid, s, acc);
  }
}

/** First non-empty hot run of block `bid` starting at `s` in `hs`, or nil. */
export function xaBeA64EvNextRun(hs: unknown, bid: unknown, s: unknown): unknown {
  if ((hs === null)) {
    return null;
  } else if (((al_at(nth(0n, head(hs)), 0n) === bid) &&
    (nth(1n, head(hs)) === s) &&
    (nth(1n, head(hs)) < nth(2n, head(hs))))) {
    return head(hs);
  } else {
    return xaBeA64EvNextRun(tail(hs), bid, s);
  }
}

/** True when `ins` writes register `loc` ("" for any register of xa-be-a64-ev-dst-regs). */
export function xaBeA64EvWritesP(ins: unknown, loc: unknown): unknown {
  const ds = xaBeA64EvDstRegs(ins);
  return (pairp(ds) && (al_equal(loc, "") || al_bool((!(member(loc, ds) === null)))));
}

/**
 * Destination register names ("xN" below x29 / "dN") of `ins`: both registers of a pair load, else its single
 * destination (xa-be-a64-ev-dst-reg), else nil.
 */
export function xaBeA64EvDstRegs(ins: unknown): unknown {
  switch (head(ins)) {
    case sym("ldp-off"):
    case sym("ldp-pre"):
    case sym("ldp-post"):
    {
      return xaBeA64EvGprsBelow29([nth(1n, ins), nth(2n, ins)], null);
    }
    case sym("ldp-d-off"):
    case sym("ldp-q-off"):
    {
      return [("d" + al_str(nth(1n, ins))), ("d" + al_str(nth(2n, ins)))];
    }
    default:
    {
      const d = xaBeA64EvDstReg(ins);
      if (al_equal(d, "")) {
        return null;
      } else {
        return [d];
      }
    }
  }
}

/** Names "xN" of the register numbers `rs` below 29, in order, appended to `acc` reversed. */
export function xaBeA64EvGprsBelow29(rs: unknown, acc: unknown): unknown {
  if ((rs === null)) {
    return reverse(acc);
  } else if ((numberp(head(rs)) && (head(rs) < 29n))) {
    return xaBeA64EvGprsBelow29(tail(rs), cons(("x" + al_str(head(rs))), acc));
  } else {
    return xaBeA64EvGprsBelow29(tail(rs), acc);
  }
}

/**
 * Name of the register an anchor `ins` writes for RA location `rloc`: `rloc` itself when `ins` writes it, else its
 * first destination (xa-be-a64-ev-dst-regs; x0 for a call), else "".
 */
export function xaBeA64EvAnchorReg(ins: unknown, rloc: unknown): unknown {
  const ds = (al_truthy(member(head(ins), [sym("bl"), sym("blr")])) ? ["x0"] : xaBeA64EvDstRegs(ins));
  if ((ds === null)) {
    return "";
  } else if (((!(al_equal(rloc, ""))) && al_truthy(member(rloc, ds)))) {
    return rloc;
  } else {
    return head(ds);
  }
}

/** Destination register name ("xN" / "dN") of a single-destination instruction, or "". */
export function xaBeA64EvDstReg(ins: unknown): unknown {
  const op = head(ins);
  if ((al_truthy(xaBeA64PeepSingleGprDefP(op)) && numberp(nth(1n, ins)) && (nth(1n, ins) < 29n))) {
    return ("x" + al_str(nth(1n, ins)));
  } else if (al_truthy(member(
    op,
    [
      sym("fadd-d"),
      sym("fsub-d"),
      sym("fmul-d"),
      sym("fdiv-d"),
      sym("fsqrt-d"),
      sym("frintm-d"),
      sym("frintp-d"),
      sym("frintz-d"),
      sym("fmadd-d"),
      sym("fmsub-d"),
      sym("fmov-dd"),
      sym("fmov-dx"),
      sym("scvtf-dx"),
      sym("fcsel-d"),
      sym("ldr-d"),
      sym("ldur-d"),
      sym("fmov-di"),
      sym("fadd-s"),
      sym("fsub-s"),
      sym("fmul-s"),
      sym("fdiv-s"),
      sym("fsqrt-s"),
      sym("fmadd-s"),
      sym("fmsub-s"),
      sym("fmov-ss"),
      sym("fmov-sx"),
      sym("fcvt-ds"),
      sym("fcvt-sd"),
      sym("ldr-s"),
      sym("ldur-s"),
      sym("ldr-q"),
      sym("ldur-q"),
      sym("ldr-rd"),
      sym("ldr-rs"),
      sym("ldr-rq"),
      sym("cnt-8b"),
      sym("addv-8b"),
      sym("v-mov"),
      sym("v-fcvtl"),
      sym("v-fcvtl2"),
      sym("v-sxtl"),
      sym("v-addp-d"),
      sym("v-faddp-d"),
      sym("v-dup-s"),
      sym("v-dup-d"),
      sym("v-movi0")
    ]
  ))) {
    return ("d" + al_str(nth(1n, ins)));
  } else if (al_truthy(member(
    op,
    [
      sym("v-add"),
      sym("v-sub"),
      sym("v-mul"),
      sym("v-mla"),
      sym("v-smin"),
      sym("v-smax"),
      sym("v-cmeq"),
      sym("v-cmgt"),
      sym("v-fadd"),
      sym("v-fsub"),
      sym("v-fmul"),
      sym("v-fmla"),
      sym("v-fcmeq"),
      sym("v-fcmgt"),
      sym("v-orr"),
      sym("v-and"),
      sym("v-bsl"),
      sym("v-addv"),
      sym("v-sminv"),
      sym("v-smaxv"),
      sym("v-dup-gpr"),
      sym("v-ushr"),
      sym("v-usra"),
      sym("v-dup-elt"),
      sym("v-fdiv"),
      sym("v-fsqrt")
    ]
  ))) {
    return ("d" + al_str(nth(2n, ins)));
  } else {
    return "";
  }
}

/** True for an AIR call opcode whose result 0 is written by the call instruction itself. */
export function xaBeA64EvCallOpP(op: unknown): unknown {
  return (
    al_equal(op, "call") ||
    (
      al_equal(op, "call.u") ||
      (
        al_equal(op, "call.rt") ||
        (
          al_equal(op, "call.clo") ||
          (al_equal(op, "h.mv.call") || (al_equal(op, "call.ext") || al_equal(op, "call.ext.raw")))
        )
      )
    )
  );
}

/** `((PATH J 0) ...)` anchor texts of the bound calls of AIR instruction `(bid, idx)` in `bound`, on `acc`. */
export function xaBeA64EvCallAnchors(bound: unknown, bid: unknown, idx: unknown, acc: unknown): unknown {
  if ((bound === null)) {
    return acc;
  } else if (((nth(1n, head(bound)) === bid) && (nth(2n, head(bound)) === idx))) {
    return xaBeA64EvCallAnchors(tail(bound), bid, idx, cons((" (" + (nth(3n, head(bound)) + (" " + (al_str(nth(0n, head(bound))) + " 0)")))), acc));
  } else {
    return xaBeA64EvCallAnchors(tail(bound), bid, idx, acc);
  }
}

/**
 * `(def ...)` record texts of the hot runs `hs` on `acc`: result 0 of every AIR instruction with destinations, bound
 * for a call to its machine calls (`x0`, or `d0` for an `f64` / `f32` result) and otherwise to the last register
 * write of its hot range.
 */
export function xaBeA64EvDefs(hs: unknown, v: unknown, afn: unknown, bound: unknown, acc: unknown, bind: unknown): unknown {
  const r0 = xaBeA64EvDefsLoop(hs, hs, v, afn, bound, acc, bind, new Map(), 0n);
  return head(xaBeA64EvDefsLoop(hs, hs, v, afn, bound, head(r0), bind, tail(r0), 1n));
}

/**
 * Loop of xa-be-a64-ev-defs over the hot runs `hr` (`hs` all of them): pass 0 binds the instructions with code of their
 * own, pass 1 the empty ranges (to a neighbour's unclaimed write), so an own-range write is never taken by a merged
 * neighbour; an anchor register already `claimed` (xa-be-a64-ev-claim-key) binds no other value. Returns `(acc . claimed)`.
 */
export function xaBeA64EvDefsLoop(hr: unknown, hs: unknown, v: unknown, afn: unknown, bound: unknown, acc: unknown, bind: unknown, claimed: unknown, pass: unknown): unknown {
  if ((hr === null)) {
    return cons(acc, claimed);
  } else if ((!(al_eq(al_bool((nth(1n, head(hr)) < nth(2n, head(hr)))), al_bool((pass === 0n)))))) {
    return xaBeA64EvDefsLoop(tail(hr), hs, v, afn, bound, acc, bind, claimed, pass);
  } else {
    const o = nth(0n, head(hr));
    const ins = xaBeA64EvAirIns(afn, al_at(o, 0n), al_at(o, 1n));
    const dsts = (
      ((ins === null) || al_truthy(xaBeA64EvTermP(afn, al_at(o, 0n), al_at(o, 1n))))
        ? null
        : xaAirInstDsts(ins)
    );
    const op = ((ins === null) ? "" : xaBeA64OpStr(xaAirInstOp(ins)));
    const d0 = (pairp(dsts) ? head(dsts) : null);
    const fpP = ((!(d0 === null)) ? member(al_str(xaAirVDstType(d0)), ["f64", "f32"]) : null);
    const rloc = ((d0 === null) ? "" : xaBeA64EvRaReg(bind, xaAirVDstName(d0)));
    const fpv = (
      ((pass === 1n) &&
        (!(d0 === null)) &&
        (!al_truthy(xaBeA64EvCallOpP(op))) &&
        (xaBeA64EvCopySrc(ins) === null))
        ? xaBeA64EvFusedPrev(afn, hs, bind, o, v)
        : -1n
    );
    const j0 = (((d0 === null) || al_truthy(xaBeA64EvCallOpP(op))) ? -1n : (((!(al_truthy(xaBeA64EvLocP(bind, xaAirVDstName(d0))))) &&
      ((pass === 1n) || al_equal(al_str(xaAirVDstType(d0)), "b1"))) ? fpv : ((al_equal(al_str(xaAirVDstType(d0)), "b1") && (nth(1n, head(hr)) >= nth(2n, head(hr)))) ? -1n : (((pass === 0n) && al_truthy(xaBeA64EvFusedNextP(afn, hs, bind, o, rloc, v, head(hr)))) ? -1n : (() => {
      const ja = xaBeA64EvAnchor(v, head(hr), hs, rloc, afn, bind);
      if ((ja >= 0n)) {
        return ja;
      } else {
        return fpv;
      }
    })()))));
    const aliasP = (
      al_bool((!(d0 === null))) &&
      (
        al_bool((!(xaBeA64EvCopySrc(ins) === null))) &&
        al_bool((xaBeA64EvLastDef(v, nth(1n, head(hr)), nth(2n, head(hr)), "") < 0n))
      )
    );
    const c0 = (al_bool((j0 >= 0n)) && al_bool(claimed.has(xaBeA64EvClaimKey(v, j0, rloc))));
    const jr = (al_truthy(c0) ? xaBeA64EvRunOf(hs, j0) : null);
    const j = (al_truthy(aliasP) ? -1n : ((!al_truthy(c0)) ? j0 : ((jr === null) ? -1n : xaBeA64EvLastFree(v, nth(1n, jr), nth(2n, jr), claimed))));
    const src = (al_truthy(aliasP) ? xaBeA64EvCopySrc(ins) : null);
    const dsa = (
      ((d0 === null) ||
        al_truthy(xaBeA64EvCallOpP(op)) ||
        (!(xaBeA64EvCopySrc(ins) === null)) ||
        (pass === 1n))
        ? null
        : (() => {
          const x = ((al_at(bind, 11n)).get(cons(al_at(o, 0n), al_at(o, 1n))) ?? null);
          if ((x === null)) {
            return null;
          } else {
            return x;
          }
        })()
    );
    const anch0 = ((d0 === null) ? null : (al_truthy(xaBeA64EvCallOpP(op)) ? xaBeA64EvCallAnchors(bound, al_at(o, 0n), al_at(o, 1n), null) : ((j >= 0n) ? [(" (main " + (al_str(j) + " 0)"))] : ((!(src === null)) ? [" (main -1 0)"] : null))));
    const anch = xaAppendFast(xaBeA64EvDupTexts(dsa, null), anch0);
    const loc = (al_truthy(xaBeA64EvCallOpP(op)) ? (al_truthy(fpP) ? "d0" : "x0") : ((j >= 0n) ? xaBeA64EvAnchorReg(al_at(v, j), rloc) : ((!(src === null)) ? ("=" + al_str(src)) : (pairp(dsa) ? tail(head(dsa)) : ""))));
    const a1 = (
      (anch === null)
        ? acc
        : cons(
          (" (" + (xaIrSexpEsc(al_str(xaAirVDstName(d0))) + (" (" + (xaJoinRev(anch) + (") " + (xaIrSexpEsc(loc) + ")")))))),
          acc
        )
    );
    const c1 = ((j >= 0n) ? mapPut(claimed, xaBeA64EvClaimKey(v, j, rloc), true) : claimed);
    const mv = (
      (al_truthy(xaBeA64EvCallOpP(op)) && pairp(dsts))
        ? xaBeA64EvMvDefs(head(hr), v, tail(dsts), xaBeA64EvHotCall(bound, al_at(o, 0n), al_at(o, 1n)), bind, 1n, (al_truthy(fpP) ? 0n : 1n), (al_truthy(fpP) ? 1n : 0n), a1, c1)
        : cons(a1, c1)
    );
    return xaBeA64EvDefsLoop(tail(hr), hs, v, afn, bound, head(mv), bind, tail(mv), pass);
  }
}

/** Anchor texts ` (dup J 0 "REG")` of the duplicate anchors `ds` (`((J . REG) ...)`), on `acc`. */
export function xaBeA64EvDupTexts(ds: unknown, acc: unknown): unknown {
  if ((ds === null)) {
    return acc;
  } else {
    return xaBeA64EvDupTexts(tail(ds), cons(xaCat4(" (dup ", al_str(head(head(ds))), " 0 ", (xaIrSexpEsc(tail(head(ds))) + ")")), acc));
  }
}

/**
 * Map `(bid . idx) -> ((J . REG) ...)` of the duplicate runs of the final owners own[j, n) (`(vec bid idx nil K)`,
 * K > 0): the last register write of each run that is no x29 address computation (the copy's computed value), REG
 * the register it writes; runs of no instruction with a result get none.
 */
export function xaBeA64EvDupAnchors(v: unknown, own: unknown, afn: unknown, j: unknown, n: unknown, m: unknown): unknown {
  if ((j >= n)) {
    return m;
  } else {
    const o = al_at(own, j);
    if ((al_truthy(xaBeA64EvDupP(o)) && (al_at(o, 3n) > 0n))) {
      const e = xaBeA64EvSameRun(own, j, n, o);
      const ins = xaBeA64EvAirIns(afn, al_at(o, 0n), al_at(o, 1n));
      const ds = (
        ((ins === null) ||
          al_truthy(xaBeA64EvTermP(afn, al_at(o, 0n), al_at(o, 1n))) ||
          (!(xaBeA64EvCopySrc(ins) === null)))
          ? null
          : xaAirInstDsts(ins)
      );
      const ja = (pairp(ds) ? xaBeA64EvLastDupLoop(v, j, e, -1n) : -1n);
      const r = ((ja >= 0n) ? xaBeA64EvAnchorReg(al_at(v, ja), "") : "");
      const k = cons(al_at(o, 0n), al_at(o, 1n));
      return xaBeA64EvDupAnchors(v, own, afn, e, n, (
        ((ja < 0n) || al_equal(r, "") || al_truthy(member(r, ["x16", "x17"])))
          ? m
          : mapPut(m, k, cons(cons(ja, r), (m.has(k) ? (m.get(k) ?? null) : null)))
      ));
    } else {
      return xaBeA64EvDupAnchors(v, own, afn, al_wrap((j + 1n)), n, m);
    }
  }
}

/**
 * `(j . path)` of the hot-path machine call bound to AIR call `(bid, idx)` in `bound` (`(j bid idx path flags)`), or
 * `(-1 . "main")`.
 */
export function xaBeA64EvHotCall(bound: unknown, bid: unknown, idx: unknown): unknown {
  if ((bound === null)) {
    return cons(-1n, "main");
  } else if (al_truthy((() => {
    const b = head(bound);
    return (
      al_bool((nth(1n, b) === bid)) &&
      (al_bool((nth(2n, b) === idx)) && al_bool((!(al_equal(nth(3n, b), "slow")))))
    );
  })())) {
    return cons(nth(0n, head(bound)), nth(3n, head(bound)));
  } else {
    return xaBeA64EvHotCall(tail(bound), bid, idx);
  }
}

/** Index of the first `csel` of v[s, e) selecting register `xk` (the multi-value receive of result `k`), or -1. */
export function xaBeA64EvRecvCsel(v: unknown, s: unknown, e: unknown, k: unknown): unknown {
  if ((s >= e)) {
    return -1n;
  } else if ((al_eq(head(al_at(v, s)), sym("csel")) && al_equal(nth(2n, al_at(v, s)), k))) {
    return s;
  } else {
    return xaBeA64EvRecvCsel(v, al_wrap((s + 1n)), e, k);
  }
}

/** True when `ins` is a multi-value receive `csel` selecting a different ABI result register (`rn != k`). */
// local
function xaBeA64EvOtherMvCselP(ins: unknown, k: unknown): unknown {
  return (
    pairp(ins) &&
    (
      al_eq(head(ins), sym("csel")) &&
      (
        al_equal(nth(3n, ins), 16n) &&
        (al_equal(nth(4n, ins), "gt") && al_bool((!(al_equal(nth(2n, ins), k)))))
      )
    )
  );
}

/**
 * Emit `(def ...)` anchors for multi-result AIR call `dsts` from hot machine call `hc`: prefers the result's own
 * receive `csel`, then its last/first write (excluding another result's receive `csel`), else the call itself.
 */
export function xaBeA64EvMvDefs(h: unknown, v: unknown, dsts: unknown, hc: unknown, bind: unknown, i: unknown, g: unknown, f: unknown, acc: unknown, claimed: unknown): unknown {
  if (((dsts === null) || (head(hc) < 0n))) {
    return cons(acc, claimed);
  } else {
    const cj = head(hc);
    const d = head(dsts);
    const fpP = member(al_str(xaAirVDstType(d)), ["f64", "f32"]);
    const k = (al_truthy(fpP) ? f : g);
    const abi = ((al_truthy(fpP) ? "d" : "x") + al_str(k));
    const rloc = xaBeA64EvRaReg(bind, xaAirVDstName(d));
    const rl = (al_equal(rloc, "") ? ((k < 8n) ? abi : "") : rloc);
    const jc = ((al_truthy(fpP) || (k >= 8n)) ? -1n : xaBeA64EvRecvCsel(v, al_wrap((cj + 1n)), nth(2n, h), k));
    const j1a = ((jc >= 0n) ? jc : (al_equal(rl, "") ? -1n : xaBeA64EvLastDef(v, al_wrap((cj + 1n)), nth(2n, h), rl)));
    const j1 = (((jc < 0n) && (j1a >= 0n) && al_truthy(xaBeA64EvOtherMvCselP(al_at(v, j1a), k))) ? -1n : j1a);
    const ja = (((j1 >= 0n) || (k >= 8n)) ? j1 : xaBeA64EvFirstDef(v, al_wrap((cj + 1n)), nth(2n, h), abi));
    const j = (((jc < 0n) && (ja >= 0n) && al_truthy(xaBeA64EvOtherMvCselP(al_at(v, ja), k))) ? -1n : ja);
    const rl_2 = ((jc >= 0n) ? ("x" + al_str(nth(1n, al_at(v, jc)))) : ((j === j1) ? rl : abi));
    const txt = ((j >= 0n) ? xaCat4(al_str(j), (" " + al_str(i)), ")) ", xaIrSexpEsc(rl_2)) : ((k < 8n) ? xaCat4(al_str(cj), (" " + al_str(i)), ")) ", xaIrSexpEsc(abi)) : null));
    const c1 = ((j >= 0n) ? mapPut(claimed, xaBeA64EvClaimKey(v, j, rl_2), true) : claimed);
    return xaBeA64EvMvDefs(h, v, tail(dsts), hc, bind, al_wrap((i + 1n)), (al_truthy(fpP) ? g : al_wrap((g + 1n))), (al_truthy(fpP) ? al_wrap((f + 1n)) : f), (
      (txt === null)
        ? acc
        : cons(
          xaCat4(" (", xaIrSexpEsc(al_str(xaAirVDstName(d))), (" ( (" + (tail(hc) + " ")), (txt + ")")),
          acc
        )
    ), c1);
  }
}

/**
 * `(def ...)` texts on `acc` of the block parameters of `afn` from block `b` with a register RA location: `(main -2 0)`
 * records the register a parameter takes at its block's entry (where the verifier renames each edge argument).
 */
export function xaBeA64EvParamDefs(afn: unknown, b: unknown, bind: unknown, acc: unknown): unknown {
  const blks = xaAirFnBlocks(afn);
  if ((b >= xaAirVNblks(blks))) {
    return acc;
  } else {
    return xaBeA64EvParamDefs(afn, al_wrap((b + 1n)), bind, xaBeA64EvParamDefsLoop(xaAirBlkParams(xaAirVBlkAt(blks, b)), bind, acc));
  }
}

/** xa-be-a64-ev-param-defs over one block's parameter list `ps` (records register or GC-slot RA location). */
export function xaBeA64EvParamDefsLoop(ps: unknown, bind: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return acc;
  } else {
    const nm = xaAirVParamName(head(ps));
    const r0 = xaBeA64EvRaReg(bind, nm);
    const r = (
      (!(al_equal(r0, "")))
        ? r0
        : (() => {
          const vid = xaAirRaVmapGet(al_at(bind, 7n), nm);
          const loc = ((vid === null) ? null : xaBeA64RaLoc(al_at(bind, 8n), vid));
          if ((pairp(loc) &&
            al_eq(head(loc), sym("gc-slot")) &&
            numberp(nth(1n, loc)) &&
            (nth(1n, loc) >= 0n))) {
            return ("g" + al_str(al_wrap((-16n - al_wrap((8n * nth(1n, loc)))))));
          } else if ((pairp(loc) &&
            al_eq(head(loc), sym("raw-slot")) &&
            numberp(nth(1n, loc)) &&
            (nth(1n, loc) >= 0n))) {
            const off = ((xaBeA64FrRawMap(al_at(bind, 12n))).get(nth(1n, loc)) ?? null);
            if ((numberp(off) && (off <= -16n) && ((al_wrap((0n - off)) & 7n) === 0n))) {
              return ("g" + al_str(off));
            } else {
              return "";
            }
          } else {
            return "";
          }
        })()
    );
    return xaBeA64EvParamDefsLoop(tail(ps), bind, (
      al_equal(r, "")
        ? acc
        : cons(xaCat4(" (", xaIrSexpEsc(al_str(nm)), " ( (main -2 0)) ", (xaIrSexpEsc(r) + ")")), acc)
    ));
  }
}

/**
 * True when the AIR instruction after owner `o` in its block has an empty hot range among the runs `hs`, is no identity
 * copy or call, and its first destination's RA register `rn` is the one `o`'s range `h` computes: `rn` is `o`'s own
 * register `rloc`, or the range writes `rn` after its last write of `rloc` (the lowering of `o` emitted the fused
 * instruction of its user, such as a shift folded into a shifted-operand `orr` or a multiply into a `madd`, whose
 * value is the user's).
 */
export function xaBeA64EvFusedNextP(afn: unknown, hs: unknown, bind: unknown, o: unknown, rloc: unknown, v: unknown, h: unknown): unknown {
  const nx = xaBeA64EvAirIns(afn, al_at(o, 0n), al_wrap((al_at(o, 1n) + 1n)));
  const r = xaBeA64EvRunAt(hs, al_at(o, 0n), al_wrap((al_at(o, 1n) + 1n)));
  const ds = (
    ((nx === null) || al_truthy(xaBeA64EvTermP(afn, al_at(o, 0n), al_wrap((al_at(o, 1n) + 1n)))))
      ? null
      : xaAirInstDsts(nx)
  );
  const rn = (pairp(ds) ? xaBeA64EvRaReg(bind, xaAirVDstName(head(ds))) : "");
  return (
    pairp(r)
      ? (
        (nth(1n, r) >= nth(2n, r))
          ? (
            pairp(ds)
              ? (
                (xaBeA64EvCopySrc(nx) === null)
                  ? (
                    (!(al_equal(al_str(xaAirVDstType(head(ds))), "b1")))
                      ? (
                        (!al_truthy(xaBeA64EvCallOpP(xaBeA64OpStr(xaAirInstOp(nx)))))
                          ? (
                            ((!(al_equal(rn, ""))) && al_equal(rn, rloc))
                              ? true
                              : (
                                ((!(al_equal(rn, ""))) &&
                                  (xaBeA64EvLastDef(v, nth(1n, h), nth(2n, h), rn) > (al_equal(rloc, "") ? -1n : xaBeA64EvLastDef(v, nth(1n, h), nth(2n, h), rloc))))
                                  ? true
                                  : (() => {
                                    const jw = xaBeA64EvLastDef(v, nth(1n, h), nth(2n, h), "");
                                    return (
                                      al_bool((!(al_equal(rloc, "")))) &&
                                      (
                                        al_bool((xaBeA64EvLastDef(v, nth(1n, h), nth(2n, h), rloc) < 0n)) &&
                                        (
                                          al_bool((jw >= 0n)) &&
                                          (
                                            al_bool((jw === al_wrap((nth(2n, h) - 1n)))) &&
                                            (
                                              al_bool((!(al_truthy(member(xaBeA64EvAnchorReg(al_at(v, jw), ""), ["x16", "x17"]))))) &&
                                              (
                                                al_bool((!(al_truthy(xaBeA64EvHasCallP(v, nth(1n, h), nth(2n, h)))))) &&
                                                al_bool((!(al_truthy(xaBeA64EvCallOpP(xaBeA64OpStr(xaAirInstOp(xaBeA64EvAirIns(afn, al_at(o, 0n), al_at(o, 1n)))))))))
                                              )
                                            )
                                          )
                                        )
                                      )
                                    );
                                  })()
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
  );
}

/** True when v[s, e) holds a call. */
export function xaBeA64EvHasCallP(v: unknown, s: unknown, e: unknown): unknown {
  if ((s >= e)) {
    return null;
  } else if (al_truthy(member(head(al_at(v, s)), [sym("bl"), sym("blr")]))) {
    return true;
  } else {
    return xaBeA64EvHasCallP(v, al_wrap((s + 1n)), e);
  }
}

/**
 * Anchor index in the range of the AIR instruction just before owner `o` when `o` (an empty range) is the user that
 * instruction's lowering computed (xa-be-a64-ev-fused-next-p): the range's last register write (into `o`'s register,
 * or the register its edge argument goes to); else -1.
 */
export function xaBeA64EvFusedPrev(afn: unknown, hs: unknown, bind: unknown, o: unknown, v: unknown): unknown {
  const po = ((al_at(o, 1n) > 0n) ? [al_at(o, 0n), al_wrap((al_at(o, 1n) - 1n)), al_at(o, 2n)] : null);
  const ph = ((po === null) ? null : xaBeA64EvRunAt(hs, al_at(po, 0n), al_at(po, 1n)));
  const pi = ((po === null) ? null : xaBeA64EvAirIns(afn, al_at(po, 0n), al_at(po, 1n)));
  const pd = ((pi === null) ? null : xaAirInstDsts(pi));
  const prl = (pairp(pd) ? xaBeA64EvRaReg(bind, xaAirVDstName(head(pd))) : "");
  if ((pairp(ph) &&
    (nth(1n, ph) < nth(2n, ph)) &&
    (!(al_equal(prl, ""))) &&
    al_truthy(xaBeA64EvFusedNextP(afn, hs, bind, po, prl, v, ph)))) {
    return xaBeA64EvLastDef(v, nth(1n, ph), nth(2n, ph), "");
  } else {
    return -1n;
  }
}

/** The hot run of AIR position `(bid, idx)` in `hs`, or nil. */
export function xaBeA64EvRunAt(hs: unknown, bid: unknown, idx: unknown): unknown {
  if ((hs === null)) {
    return null;
  } else if (al_truthy((() => {
    const o = nth(0n, head(hs));
    return (vecp(o) && (al_bool((al_at(o, 0n) === bid)) && al_bool((al_at(o, 1n) === idx))));
  })())) {
    return head(hs);
  } else {
    return xaBeA64EvRunAt(tail(hs), bid, idx);
  }
}

/**
 * Operand name of a one-operand identity AIR instruction (a bit reinterpretation, move, refinement, or `l.fix.word` of
 * a tag-0 word) lowered to no code, whose result therefore shares its operand's register; else nil.
 */
export function xaBeA64EvCopySrc(ins: unknown): unknown {
  const op = xaBeA64OpStr(xaAirInstOp(ins));
  const args = xaAirInstArgs(ins);
  const a0 = (pairp(args) ? head(args) : null);
  if ((pairp(args) &&
    (tail(args) === null) &&
    al_eq(xaAirVOpTag(a0), sym("var")) &&
    (al_equal(op, "l.val.bits") ||
      al_equal(op, "l.bits.val") ||
      al_equal(op, "l.bitcast") ||
      al_equal(op, "l.mov") ||
      al_equal(op, "h.refine") ||
      (al_equal(op, "l.fix.word") && al_truthy(xaAirOptKdAttrTrueP(xaAirInstAttrs(ins), "tag0")))))) {
    return xaAirVOpArg1(a0);
  } else {
    return null;
  }
}

/** True when `(bid, idx)` names the terminator of its block. */
export function xaBeA64EvTermP(afn: unknown, bid: unknown, idx: unknown): unknown {
  return al_bool((idx === xaAirVNinsts(xaAirBlkInsts(xaAirVBlkAt(xaAirFnBlocks(afn), bid)))));
}

/**
 * The ` (ev 1 (csp-v1 N PEND (imap (fn NAME) ...) (def ...) (use) (calls ...) (site ...) ...) [(tier2-v1 ...)])`
 * element of one dump entry, bound to its compiled AIR-L function (ranges and defs for every function, with or without
 * a site: alien-ir-verify checks every AIR-bearing entry against its full binding): `bind` is
 * `(vec air-fn mfn ra-res emit-ord fn-lbl-map marked-emitted-ir clean-ir vmap locations block-labels owners dup-anchors)`,
 * `owners` the per-pass owners of the final instructions (xa-be-a64-own-chain), `dup-anchors` the slot
 * xa-be-a64-ev-defs reads the duplicate anchors from (filled here, xa-be-a64-ev-dup-anchors).
 */
export function xaBeA64CspBindEv(irList: unknown, bind: unknown, xcmdata: unknown): unknown {
  const afn = al_at(bind, 0n);
  const v = xaAirListToVec(irList);
  const n = al_len(v);
  const sp = xaBeA64EvSplit(al_at(bind, 5n), -1n, -1n, null, null, null, null);
  const ev = xaAirListToVec(head(sp));
  const pos = xaBeA64EvPosMap(al_at(bind, 3n), 0n, new Map());
  const evo = xaAirListToVec(tail(sp));
  const own0 = xaBeA64EvSwPrefix(v, al_at(bind, 10n), ev, evo);
  const blM = xaBeA64EvBlkLbls(al_at(bind, 9n), al_at(bind, 3n), new Map());
  const own0a = xaBeA64EvForceLbls(irList, xaBeA64EvLatePro(own0, null, null), blM, null);
  const own0b = xaBeA64EvStubs(irList, own0a, null, null, null, xaBeA64EvBrOwners(irList, own0a, new Map()));
  const own2 = xaBeA64EvFinalOwners(v, irList, own0b, pos);
  const own = xaBeA64EvDupCheck(v, xaBeA64EvCallOwn(v, own2, afn, al_at(bind, 4n), 0n, n), 0n, n, null);
  const kv = xaBeA64EvKeys(own, pos, 0n, n, null);
  const runs = xaBeA64EvRuns(own, kv, 0n, n, 0n, null);
  const fp = xaBeA64CspEvFrame(v);
  const cr = xaBeA64EvCalls(v, 0n, n, own, kv, afn, al_at(bind, 1n), runs, al_at(bind, 4n), new Map(), null, null);
  const seq = xaBeA64EvSeq(runs, afn, n, null, 0n, new Map(), null);
  const imap = xaBeA64EvSeqText(seq, afn, runs, null);
  const sp_2 = xaBeA64CspEvSpans(v, 0n, n, null, null, null);
  const sites = xaBeA64EvSites(v, sp_2, n, head(fp), tail(cr), xaBeA64CspEvSites(v, sp_2, 0n, n, head(fp), null, xaBeA64EvOrdinary(tail(cr), new Map())));
  const csp = xaCat5(
    xaCat4("(csp-v1 ", al_str(head(fp)), " ", al_str(tail(fp))),
    xaCat4(" (imap (fn ", xaIrSexpEsc(al_str(xaAirFnName(afn))), ")", xaJoinRev(imap)),
    xaCat3(
      ") (def",
      xaJoinRev(xaBeA64EvParamDefs(afn, 0n, bind, xaBeA64EvDefs(xaBeA64EvSelRuns(seq, null, null), v, afn, tail(cr), null, mapPut(bind, 11n, xaBeA64EvDupAnchors(v, own, afn, 0n, n, new Map()))))),
      ") (use) (calls"
    ),
    xaJoinChunks(head(cr)),
    xaCat3(")", xaJoinRev(sites), ")")
  );
  const t2 = xaBeA64Tier2DumpEv(afn, irList);
  const ro = (
    ((!(al_equal(t2, ""))) && (xaBeA64Tier2OutBytes(afn) > 0n))
      ? xaBeA64T2FmtRodata(irList, xcmdata)
      : ""
  );
  return (" (ev 1 " + (csp + (al_equal(t2, "") ? ")" : (" " + (t2 + (ro + ")"))))));
}

