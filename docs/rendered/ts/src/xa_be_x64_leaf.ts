// [Alien pure view (ts) | 225 fns, 0 structs | 0 effectful]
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
function al_mod(a: any, b: any): any { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/**
 * Report whether an FFI scalar type is one the leaf entry tags in place: i64/int and u64/c-ptr after a 61-bit range
 * check, i32/u32 always.
 */
export function xaBeX64LeafIntFtyP(fty: unknown): unknown {
  return (
    al_equal(fty, "i64") ||
    (
      al_equal(fty, "int") ||
      (
        al_equal(fty, "u64") ||
        (al_equal(fty, "c-ptr") || (al_equal(fty, "i32") || al_equal(fty, "u32")))
      )
    )
  );
}

/**
 * Check an export-c signature against the leaf entry: at most 6 integer/pointer/bool params (all in rdi..r9) and an
 * i64/int/bool/void return; f64/f32/c-str params or returns keep the general trampoline.
 */
export function xaBeX64LeafSigOkP(params: unknown, retTy: unknown, n: unknown): unknown {
  if ((params === null)) {
    return (
      al_equal(retTy, "i64") ||
      (al_equal(retTy, "int") || (al_equal(retTy, "bool") || al_equal(retTy, "void")))
    );
  } else {
    const fty = xaBeX64ParamFty(head(params));
    if (((n < 6n) && (al_truthy(xaBeX64LeafIntFtyP(fty)) || al_equal(fty, "bool")))) {
      return xaBeX64LeafSigOkP(tail(params), retTy, al_wrap((n + 1n)));
    } else {
      return null;
    }
  }
}

/**
 * Return the SysV argument registers holding tagged fixnums once the leaf entry tagged the integer/pointer params
 * (bool params hold nil/t and are left out).
 */
export function xaBeX64LeafFixRegs(params: unknown, gi: unknown, acc: unknown): unknown {
  if ((params === null)) {
    return acc;
  } else {
    return xaBeX64LeafFixRegs(tail(params), al_wrap((gi + 1n)), (
      al_truthy(xaBeX64LeafIntFtyP(xaBeX64ParamFty(head(params))))
        ? cons(nth(gi, [7n, 6n, 2n, 1n, 8n, 9n]), acc)
        : acc
    ));
  }
}

/** Tail-recursively test whether x is equal to an element of xs. */
export function xaBeX64LeafInP(x: unknown, xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_equal(x, head(xs))) {
    return true;
  } else {
    return xaBeX64LeafInP(x, tail(xs));
  }
}

/**
 * Report whether an AIR-L opcode may appear in a leaf body: constants, pinned refinements, tag/untag, select,
 * integer ALU, bit counts and compares (no memory, TC, allocation, call, division, overflow branch or check).
 */
export function xaBeX64LeafAirOpOkP(op: unknown): unknown {
  return xaBeX64LeafInP(op, [
    "h.const",
    "h.refine",
    "l.val.bits",
    "l.fix.word",
    "l.select",
    "l.add",
    "l.sub",
    "l.mul",
    "l.and",
    "l.or",
    "l.xor",
    "l.shl",
    "l.shr",
    "l.sar",
    "l.neg",
    "l.not",
    "l.clz",
    "l.ctz",
    "l.popcnt",
    "l.bswap",
    "l.rotr32",
    "l.eq",
    "l.ne",
    "l.lt",
    "l.le",
    "l.gt",
    "l.ge",
    "l.ult",
    "l.ule",
    "l.ugt",
    "l.uge",
    "l.zext",
    "l.sext",
    "l.trunc"
  ]);
}

/**
 * Add every SSA name defined by dsts (instruction destinations or block parameters) to defs, returning 'fail when a
 * name is missing or already defined.
 */
export function xaBeX64LeafAddDefs(dsts: unknown, defs: unknown): unknown {
  if ((dsts === null)) {
    return defs;
  } else {
    const nm = xaAirVDstName(head(dsts));
    if (((nm === null) || defs.has(nm))) {
      return sym("fail");
    } else {
      return xaBeX64LeafAddDefs(tail(dsts), mapPut(defs, nm, true));
    }
  }
}

/** Return the SSA names of a parameter list in order. */
export function xaBeX64LeafNames(ps: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    return xaBeX64LeafNames(tail(ps), cons(xaAirVParamName(head(ps)), acc));
  }
}

/**
 * Prepend the fixnum rule (dst . source operands) of one leaf instruction onto rules: l.fix.word and an in-range
 * integer h.const always yield a tagged fixnum, h.refine and l.select do when every source does.
 */
export function xaBeX64LeafInstRule(op: unknown, args: unknown, d0: unknown, rules: unknown): unknown {
  const a0 = (pairp(args) ? head(args) : null);
  if ((d0 === null)) {
    return rules;
  } else if (al_equal(op, "l.fix.word")) {
    return cons(cons(d0, null), rules);
  } else if (al_equal(op, "h.const")) {
    if ((pairp(a0) &&
      al_eq(head(a0), sym("imm-i")) &&
      numberp(nth(1n, a0)) &&
      al_truthy(xaBeX64FixnumFits(nth(1n, a0))))) {
      return cons(cons(d0, null), rules);
    } else {
      return rules;
    }
  } else if ((al_equal(op, "h.refine") && pairp(a0))) {
    return cons(cons(d0, [a0]), rules);
  } else if ((al_equal(op, "l.select") && (xaListLen(args) === 3n))) {
    return cons(cons(d0, tail(args)), rules);
  } else {
    return rules;
  }
}

/**
 * Scan instructions i..n-1 of one leaf candidate block into (defs rules), or 'fail when an instruction is not a
 * whitelisted pure scalar op, an h.const is not an integer/nil/t immediate, or an SSA name is redefined.
 */
export function xaBeX64LeafAirInsts(insts: unknown, i: unknown, n: unknown, defs: unknown, rules: unknown): unknown {
  if ((i >= n)) {
    return [defs, rules];
  } else {
    const ins = xaAirVInstAt(insts, i);
    const op = xaAirInstOp(ins);
    const args = xaAirInstArgs(ins);
    const dsts = xaAirInstDsts(ins);
    const a0 = (pairp(args) ? head(args) : null);
    const ndefs = xaBeX64LeafAddDefs(dsts, defs);
    if ((!al_truthy(xaBeX64LeafAirOpOkP(op)))) {
      return sym("fail");
    } else if ((al_equal(op, "h.const") &&
      (!(pairp(a0) &&
        (al_eq(head(a0), sym("imm-i")) ||
          al_eq(head(a0), sym("imm-nil")) ||
          al_eq(head(a0), sym("imm-t"))))))) {
      return sym("fail");
    } else if (al_eq(ndefs, sym("fail"))) {
      return sym("fail");
    } else {
      return xaBeX64LeafAirInsts(insts, al_wrap((i + 1n)), n, ndefs, xaBeX64LeafInstRule(op, args, ((pairp(dsts) && (tail(dsts) === null)) ? xaAirVDstName(head(dsts)) : null), rules));
    }
  }
}

/** Report whether an AIR-L terminator operand is a block reference (blk-ref name args). */
export function xaBeX64LeafBrefP(o: unknown): unknown {
  return (pairp(o) && (al_eq(head(o), sym("blk-ref")) && pairp(tail(o))));
}

/**
 * Scan blocks b..nb-1 of a leaf candidate, threading st = (defs rules edges rets bparams pnames): instructions, non-entry
 * block parameters as SSA definitions, jump/br edges as (target . args), ret operands, each non-entry block's
 * parameter names, and all of them. Returns 'fail on any other terminator, a multi-value ret, an edge into entry or a
 * block name defined twice (which would bind edges to the wrong parameters).
 */
export function xaBeX64LeafAirBlks(blks: unknown, b: unknown, nb: unknown, entry: unknown, st: unknown): unknown {
  if ((b >= nb)) {
    return st;
  } else {
    const blk = xaAirVBlkAt(blks, b);
    const dup = (
      al_bool((b > 0n)) &&
      (al_bool((nth(4n, st)).has(xaAirBlkName(blk))) || al_equal(xaAirBlkName(blk), entry))
    );
    const bps = ((b === 0n) ? null : xaAirBlkParams(blk));
    const bnames = xaBeX64LeafNames(bps, null);
    const defs1 = xaBeX64LeafAddDefs(bps, nth(0n, st));
    const insts = xaAirBlkInsts(blk);
    const ir = (
      al_eq(defs1, sym("fail"))
        ? sym("fail")
        : xaBeX64LeafAirInsts(insts, 0n, xaAirVNinsts(insts), defs1, nth(1n, st))
    );
    const tm = xaAirBlkTerm(blk);
    const top = xaAirTermOp(tm);
    const targs = xaAirTermArgs(tm);
    const bpm = ((b === 0n) ? nth(4n, st) : mapPut(nth(4n, st), xaAirBlkName(blk), bnames));
    const pns = xaRevPrepend(bnames, nth(5n, st));
    const edges = nth(2n, st);
    const rets = nth(3n, st);
    const rt = ((al_equal(top, "br") && (xaListLen(targs) === 3n)) ? nth(1n, targs) : null);
    const rf = ((al_equal(top, "br") && (xaListLen(targs) === 3n)) ? nth(2n, targs) : null);
    const rj = ((al_equal(top, "jump") && (xaListLen(targs) === 1n)) ? head(targs) : null);
    if ((al_truthy(dup) || al_eq(ir, sym("fail")))) {
      return sym("fail");
    } else if ((al_equal(top, "ret") && (xaListLen(targs) === 1n))) {
      return xaBeX64LeafAirBlks(blks, al_wrap((b + 1n)), nb, entry, [nth(0n, ir), nth(1n, ir), edges, cons(head(targs), rets), bpm, pns]);
    } else if (al_equal(top, "trap")) {
      return xaBeX64LeafAirBlks(blks, al_wrap((b + 1n)), nb, entry, [nth(0n, ir), nth(1n, ir), edges, rets, bpm, pns]);
    } else if ((al_truthy(xaBeX64LeafBrefP(rj)) && (!(al_equal(nth(1n, rj), entry))))) {
      return xaBeX64LeafAirBlks(blks, al_wrap((b + 1n)), nb, entry, [nth(0n, ir), nth(1n, ir), cons(cons(nth(1n, rj), nth(2n, rj)), edges), rets, bpm, pns]);
    } else if ((al_truthy(xaBeX64LeafBrefP(rt)) &&
      al_truthy(xaBeX64LeafBrefP(rf)) &&
      (!(al_equal(nth(1n, rt), entry))) &&
      (!(al_equal(nth(1n, rf), entry))))) {
      return xaBeX64LeafAirBlks(blks, al_wrap((b + 1n)), nb, entry, [
        nth(0n, ir),
        nth(1n, ir),
        cons(cons(nth(1n, rt), nth(2n, rt)), cons(cons(nth(1n, rf), nth(2n, rf)), edges)),
        rets,
        bpm,
        pns
      ]);
    } else {
      return sym("fail");
    }
  }
}

/** Prepend each argument operand of one edge onto the source list of the target parameter at the same position. */
export function xaBeX64LeafZipSrcs(pnames: unknown, args: unknown, srcs: unknown): unknown {
  if (((pnames === null) || (args === null))) {
    return srcs;
  } else {
    return xaBeX64LeafZipSrcs(tail(pnames), tail(args), mapPut(srcs, head(pnames), cons(head(args), (srcs.get(head(pnames)) ?? null))));
  }
}

/**
 * Collect the incoming operands of every non-entry block parameter from edges (target . args) into srcs
 * (param -> operands); 'fail on an unknown target block or an argument-count mismatch.
 */
export function xaBeX64LeafEdgeSrcs(edges: unknown, bpm: unknown, srcs: unknown): unknown {
  if ((edges === null)) {
    return srcs;
  } else {
    const e = head(edges);
    const pnames = (bpm.get(head(e)) ?? null);
    if ((bpm.has(head(e)) && (xaListLen(pnames) === xaListLen(tail(e))))) {
      return xaBeX64LeafEdgeSrcs(tail(edges), bpm, xaBeX64LeafZipSrcs(pnames, tail(e), srcs));
    } else {
      return sym("fail");
    }
  }
}

/**
 * Prepend the rule (param . incoming operands) of every non-entry block parameter some edge reaches onto rules
 * (a parameter with no incoming edge is never assumed to hold a fixnum).
 */
export function xaBeX64LeafBparamRules(pnames: unknown, srcs: unknown, rules: unknown): unknown {
  if ((pnames === null)) {
    return rules;
  } else {
    const ss = (srcs.get(head(pnames)) ?? null);
    return xaBeX64LeafBparamRules(tail(pnames), srcs, ((ss === null) ? rules : cons(cons(head(pnames), ss), rules)));
  }
}

/** Seed the rules with (param) for every Alien parameter whose FFI type the leaf entry tags as a fixnum. */
export function xaBeX64LeafParamRules(fps: unknown, params: unknown, rules: unknown): unknown {
  if (((fps === null) || (params === null))) {
    return rules;
  } else {
    return xaBeX64LeafParamRules(tail(fps), tail(params), (
      al_truthy(xaBeX64LeafIntFtyP(xaBeX64ParamFty(head(params))))
        ? cons(cons(xaAirVParamName(head(fps)), null), rules)
        : rules
    ));
  }
}

/**
 * Report whether AIR-L operand o is a tagged fixnum val under the candidate map fm (SSA name -> t). An (i n) immediate
 * is a raw i64 word, never a tagged val, so only SSA names count.
 */
export function xaBeX64LeafFixOpndP(o: unknown, fm: unknown): unknown {
  return (
    pairp(o) &&
    (al_eq(head(o), sym("var")) && al_bool((!((fm.get(nth(1n, o)) ?? null) === null))))
  );
}

/** Report whether every operand of os is a tagged fixnum under fm. */
export function xaBeX64LeafAllFixP(os: unknown, fm: unknown): unknown {
  if ((os === null)) {
    return true;
  } else if (al_truthy(xaBeX64LeafFixOpndP(head(os), fm))) {
    return xaBeX64LeafAllFixP(tail(os), fm);
  } else {
    return null;
  }
}

/** Seed the candidate map with every rule head. */
export function xaBeX64LeafFmInit(rules: unknown, fm: unknown): unknown {
  if ((rules === null)) {
    return fm;
  } else {
    return xaBeX64LeafFmInit(tail(rules), mapPut(fm, head(head(rules)), true));
  }
}

/**
 * One refinement sweep: drop every candidate that has a source operand which is not a fixnum under fm, returning
 * (fm . changed-p).
 */
export function xaBeX64LeafFmSweep(rules: unknown, fm: unknown, changed: unknown): unknown {
  if ((rules === null)) {
    return cons(fm, changed);
  } else {
    const r = head(rules);
    if ((al_truthy((fm.get(head(r)) ?? null)) && (!(al_truthy(xaBeX64LeafAllFixP(tail(r), fm)))))) {
      return xaBeX64LeafFmSweep(tail(rules), mapPut(fm, head(r), null), true);
    } else {
      return xaBeX64LeafFmSweep(tail(rules), fm, changed);
    }
  }
}

/**
 * Sweep to the greatest fixpoint: each surviving name is a tagged argument, an l.fix.word or in-range integer h.const
 * result, or defined only from surviving names, so by induction over SSA execution it holds a tagged fixnum on every
 * run. 'fail if fuel runs out.
 */
export function xaBeX64LeafFmFix(rules: unknown, fm: unknown, fuel: unknown): unknown {
  const r = xaBeX64LeafFmSweep(rules, fm, null);
  if ((!al_truthy(tail(r)))) {
    return head(r);
  } else if ((fuel <= 0n)) {
    return sym("fail");
  } else {
    return xaBeX64LeafFmFix(rules, head(r), al_wrap((fuel - 1n)));
  }
}

/** Report whether every parameter of ps has AIR type val. */
export function xaBeX64LeafAllValP(ps: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else if (al_truthy(xaAirVTypeIsP(xaAirVParamType(head(ps)), "val"))) {
    return xaBeX64LeafAllValP(tail(ps));
  } else {
    return null;
  }
}

/**
 * AIR-L half of the leaf proof for export target fn: val parameters and one val result (what the trampoline passes
 * and untags), SSA, whitelisted pure scalar instructions, jump/br/ret/trap terminators, no edge back into the entry
 * block, one value per ret and, for an i64/int return, a tagged fixnum at every ret. Traps stay to
 * xa-be-x64-leaf-clone-ir, which must prove each one unreachable.
 */
export function xaBeX64LeafAirOkP(fn: unknown, params: unknown, retTy: unknown): unknown {
  const fps = xaAirFnParams(fn);
  const rets = xaAirFnRets(fn);
  const blks = xaAirFnBlocks(fn);
  const nb = xaAirVNblks(blks);
  const b0 = ((nb > 0n) ? xaAirVBlkAt(blks, 0n) : null);
  const defs0 = xaBeX64LeafAddDefs(fps, new Map());
  const st = (
    ((b0 === null) ||
      al_eq(defs0, sym("fail")) ||
      (!al_truthy(xaBeX64LeafAllValP(fps))) ||
      (!(pairp(rets) && (tail(rets) === null) && al_truthy(xaAirVTypeIsP(head(rets), "val")))) ||
      (!(xaListLen(fps) === xaListLen(params))) ||
      (!(al_equal(xaBeX64LeafNames(xaAirBlkParams(b0), null), xaBeX64LeafNames(fps, null)))))
      ? sym("fail")
      : xaBeX64LeafAirBlks(blks, 0n, nb, xaAirBlkName(b0), [defs0, xaBeX64LeafParamRules(fps, params, null), null, null, new Map(), null])
  );
  const srcs = (
    al_eq(st, sym("fail"))
      ? sym("fail")
      : xaBeX64LeafEdgeSrcs(nth(2n, st), nth(4n, st), new Map())
  );
  const rules = (al_eq(srcs, sym("fail")) ? null : xaBeX64LeafBparamRules(nth(5n, st), srcs, nth(1n, st)));
  const fm = (
    al_eq(srcs, sym("fail"))
      ? sym("fail")
      : xaBeX64LeafFmFix(rules, xaBeX64LeafFmInit(rules, new Map()), al_wrap((xaListLen(rules) + 1n)))
  );
  if (al_eq(fm, sym("fail"))) {
    return null;
  } else if ((al_equal(retTy, "i64") || al_equal(retTy, "int"))) {
    return xaBeX64LeafAllFixP(nth(3n, st), fm);
  } else {
    return true;
  }
}

/**
 * Report whether r is a caller-saved GPR a leaf clone may touch: SysV rax/rcx/rdx/rsi/rdi/r8..r11, or Win64
 * rax/rcx/rdx/r8..r11 (rdi and rsi are callee-saved on Win64 and strictly forbidden there).
 */
export function xaBeX64LeafRegOkPWin(r: unknown, win64P: unknown): unknown {
  return (
    numberp(r) &&
    (
      (al_bool((r >= 0n)) && al_bool((r <= 2n))) ||
      (
        (al_bool((!al_truthy(win64P))) && (al_bool((r === 6n)) || al_bool((r === 7n)))) ||
        (al_bool((r >= 8n)) && al_bool((r <= 11n)))
      )
    )
  );
}

/** Report whether r is a SysV caller-saved scratch GPR. */
export function xaBeX64LeafRegOkP(r: unknown): unknown {
  return xaBeX64LeafRegOkPWin(r, null);
}

/** Report whether x is a caller-saved XMM register: xmm0..xmm15 on SysV, xmm0..xmm5 only on Win64 (xmm6..15 nonvol). */
export function xaBeX64LeafXmmOkP(x: unknown, win64P: unknown): unknown {
  return (numberp(x) && (al_bool((x >= 0n)) && al_bool((x <= (al_truthy(win64P) ? 5n : 15n)))));
}

/**
 * Check one clone instruction: register-only integer or scalar SSE2 ops over ABI-volatile GPRs/XMMs, the RIP-relative
 * load of rt_val_t, align16 padding, ret, and branches to clone labels (keys of lm). Any store, memory load, push/pop,
 * rsp/rbp/callee-saved use, call, gs:/TC access, syscall, division, AVX or external branch fails.
 */
export function xaBeX64LeafMinsOkPOpts(ins: unknown, lm: unknown, win64P: unknown): unknown {
  const op = (pairp(ins) ? head(ins) : null);
  if ((!numberp(op))) {
    return null;
  } else if (((op === 0n) || (op === 21n) || (op === 51n) || (op === 191n))) {
    return true;
  } else if (((op === 5n) || (op === 6n))) {
    return (stringp(nth(1n, ins)) && al_bool(lm.has(nth(2n, ins))));
  } else if (((op === 7n) || (op === 8n))) {
    return al_bool(lm.has(nth(1n, ins)));
  } else if (al_truthy(xaBeX64LeafInP(op, [
    1n,
    14n,
    22n,
    23n,
    24n,
    25n,
    26n,
    27n,
    28n,
    29n,
    30n,
    37n,
    56n,
    69n,
    77n,
    78n,
    189n,
    139n,
    163n,
    263n
  ]))) {
    return (
      al_truthy(xaBeX64LeafRegOkPWin(nth(1n, ins), win64P))
        ? xaBeX64LeafRegOkPWin(nth(2n, ins), win64P)
        : null
    );
  } else if (al_truthy(xaBeX64LeafInP(op, [
    4n,
    10n,
    11n,
    12n,
    13n,
    31n,
    32n,
    33n,
    34n,
    35n,
    36n,
    57n,
    58n,
    61n,
    62n,
    67n,
    137n,
    183n,
    138n,
    207n,
    141n
  ]))) {
    return xaBeX64LeafRegOkPWin(nth(1n, ins), win64P);
  } else if ((op === 148n)) {
    return (
      al_truthy(xaBeX64LeafRegOkPWin(nth(1n, ins), win64P))
        ? (
          al_truthy(xaBeX64LeafRegOkPWin(nth(2n, ins), win64P))
            ? xaBeX64LeafRegOkPWin(nth(3n, ins), win64P)
            : null
        )
        : null
    );
  } else if ((op === 76n)) {
    return (
      al_truthy(xaBeX64LeafRegOkPWin(nth(2n, ins), win64P))
        ? xaBeX64LeafRegOkPWin(nth(3n, ins), win64P)
        : null
    );
  } else if ((op === 140n)) {
    return xaBeX64LeafRegOkPWin(nth(2n, ins), win64P);
  } else if ((op === 145n)) {
    return (
      al_truthy(xaBeX64LeafInP(nth(1n, ins), [8n, 16n, 32n]))
        ? (
          al_truthy(xaBeX64LeafRegOkPWin(nth(2n, ins), win64P))
            ? xaBeX64LeafRegOkPWin(nth(3n, ins), win64P)
            : null
        )
        : null
    );
  } else if ((op === 16n)) {
    return (
      al_truthy(xaBeX64LeafRegOkPWin(nth(1n, ins), win64P))
        ? al_equal(nth(2n, ins), "rt_val_t")
        : null
    );
  } else if (al_truthy(xaBeX64LeafInP(op, [79n, 92n]))) {
    return (
      al_truthy(xaBeX64LeafXmmOkP(nth(1n, ins), win64P))
        ? xaBeX64LeafRegOkPWin(nth(2n, ins), win64P)
        : null
    );
  } else if ((op === 80n)) {
    return (
      al_truthy(xaBeX64LeafRegOkPWin(nth(1n, ins), win64P))
        ? xaBeX64LeafXmmOkP(nth(2n, ins), win64P)
        : null
    );
  } else if (al_truthy(xaBeX64LeafInP(op, [83n, 86n, 87n, 88n, 89n, 90n, 91n, 94n, 152n, 168n, 184n, 185n, 195n]))) {
    return (
      al_truthy(xaBeX64LeafXmmOkP(nth(1n, ins), win64P))
        ? xaBeX64LeafXmmOkP(nth(2n, ins), win64P)
        : null
    );
  } else {
    return null;
  }
}

/** Check one SysV clone instruction against the register-only allowlist. */
export function xaBeX64LeafMinsOkP(ins: unknown, lm: unknown): unknown {
  return xaBeX64LeafMinsOkPOpts(ins, lm, null);
}

/** Report whether IR instruction ins reads the flags (jcc, cmovcc, setcc, adc, sbb). */
export function xaBeX64LeafFlagsUseP(ins: unknown): unknown {
  return (pairp(ins) ? xaBeX64LeafInP(head(ins), [5n, 6n, 29n, 30n, 76n, 140n]) : null);
}

/** Return the reader-visible flags (CF PF ZF SF OF; AF is read only by LAHF/PUSHF, which no clone holds). */
export function xaBeX64LeafAllFlags(): unknown {
  return ["cf", "pf", "zf", "sf", "of"];
}

/**
 * Return the flags clone instruction ins is architecturally guaranteed to define (SDM). A flag the op leaves
 * undefined (OF after a multi-bit shift, SF/ZF/PF after imul, all but ZF after bsf/bsr) or unaffected (shift by a
 * masked count of 0, any shift by cl, rotates' SF/ZF/PF) is not defined and may still hold its earlier value.
 */
export function xaBeX64LeafFlagsDef(ins: unknown): unknown {
  const op = head(ins);
  if (al_truthy(xaBeX64LeafInP(op, [10n, 11n, 12n, 13n, 22n, 23n, 24n, 25n, 26n, 27n, 28n, 31n, 32n, 33n, 61n, 69n, 91n, 163n]))) {
    return xaBeX64LeafAllFlags();
  } else if ((op === 263n)) {
    return ["cf", "of", "sf", "af", "pf"];
  } else if ((al_truthy(xaBeX64LeafInP(op, [34n, 35n, 36n])) && numberp(nth(2n, ins)))) {
    const c = (nth(2n, ins) & 63n);
    if ((c === 0n)) {
      return null;
    } else if ((c === 1n)) {
      return xaBeX64LeafAllFlags();
    } else {
      return ["cf", "pf", "zf", "sf"];
    }
  } else if (al_truthy(xaBeX64LeafInP(op, [37n, 77n]))) {
    return ["cf", "of"];
  } else if (al_truthy(xaBeX64LeafInP(op, [78n, 139n]))) {
    return ["zf"];
  } else if (((al_equal(op, 137n) || al_equal(op, 183n)) && numberp(nth(2n, ins)))) {
    const c = (nth(2n, ins) & (al_equal(op, 137n) ? 31n : 63n));
    if ((c === 0n)) {
      return null;
    } else if ((c === 1n)) {
      return ["cf", "of"];
    } else {
      return ["cf"];
    }
  } else {
    return null;
  }
}

/** Return the elements of xs that are not in ys. */
export function xaBeX64LeafMinus(xs: unknown, ys: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if (al_truthy(xaBeX64LeafInP(head(xs), ys))) {
    return xaBeX64LeafMinus(tail(xs), ys, acc);
  } else {
    return xaBeX64LeafMinus(tail(xs), ys, cons(head(xs), acc));
  }
}

/** Map each label of a body to the instructions that follow it, where a jump to it continues. */
export function xaBeX64LeafLabelTails(xs: unknown, m: unknown): unknown {
  if ((xs === null)) {
    return m;
  } else if ((pairp(head(xs)) && al_equal(head(head(xs)), 0n))) {
    return xaBeX64LeafLabelTails(tail(xs), mapPut(m, nth(1n, head(xs)), tail(xs)));
  } else {
    return xaBeX64LeafLabelTails(tail(xs), m);
  }
}

/**
 * Report whether the flags a dropped check left (live) are dead at the head of xs. Walk the one path execution takes
 * (fall through labels, follow jmp via tails, never revisit a label in seen), clearing each flag an instruction is
 * guaranteed to define; succeed once none is left or at ret. A flags reader first (every jcc is one, so the path
 * never forks), a jump outside the body or revisit, an unmodelled op or the end of the body fails.
 */
export function xaBeX64LeafFlagsDeadP(xs: unknown, live: unknown, tails: unknown, seen: unknown): unknown {
  if ((live === null)) {
    return true;
  } else if (((xs === null) || (!pairp(head(xs))))) {
    return null;
  } else if (al_equal(head(head(xs)), 21n)) {
    return true;
  } else if (al_equal(head(head(xs)), 0n)) {
    if (seen.has(nth(1n, head(xs)))) {
      return null;
    } else {
      return xaBeX64LeafFlagsDeadP(tail(xs), live, tails, mapPut(seen, nth(1n, head(xs)), true));
    }
  } else if (al_truthy(xaBeX64LeafInP(head(head(xs)), [7n, 8n]))) {
    if (((!(tails.has(nth(1n, head(xs))))) || seen.has(nth(1n, head(xs))))) {
      return null;
    } else {
      return xaBeX64LeafFlagsDeadP((tails.get(nth(1n, head(xs))) ?? null), live, tails, mapPut(seen, nth(1n, head(xs)), true));
    }
  } else if (al_truthy(xaBeX64LeafFlagsUseP(head(xs)))) {
    return null;
  } else if (al_truthy(xaBeX64LeafInP(head(head(xs)), [
    1n,
    4n,
    10n,
    11n,
    12n,
    13n,
    14n,
    16n,
    22n,
    23n,
    24n,
    25n,
    26n,
    27n,
    28n,
    263n,
    31n,
    32n,
    33n,
    34n,
    35n,
    36n,
    37n,
    51n,
    191n,
    56n,
    57n,
    58n,
    61n,
    62n,
    67n,
    69n,
    77n,
    78n,
    79n,
    80n,
    83n,
    86n,
    87n,
    88n,
    89n,
    90n,
    91n,
    92n,
    94n,
    152n,
    168n,
    184n,
    185n,
    189n,
    195n,
    137n,
    183n,
    138n,
    207n,
    139n,
    141n,
    145n,
    148n,
    163n
  ]))) {
    return xaBeX64LeafFlagsDeadP(tail(xs), xaBeX64LeafMinus(live, xaBeX64LeafFlagsDef(head(xs)), null), tails, seen);
  } else {
    return null;
  }
}

/**
 * Report whether clone instruction ins may read register r: sources of moves, loads, stores, lea, movsx, mul/div;
 * every register operand of read-modify-write ALU ops, cmov and setcc; rcx for shifts by cl; implicit return regs
 * (rax/rcx/rdx/r8) on ret (op 21). Unknown opcodes fail closed (return t).
 */
export function xaBeX64LeafReadsRegP(ins: unknown, r: unknown): unknown {
  const op = (pairp(ins) ? head(ins) : null);
  if ((!numberp(op))) {
    return true;
  } else if (al_equal(op, 21n)) {
    return xaBeX64LeafInP(r, [0n, 1n, 2n, 8n]);
  } else if (al_truthy(xaBeX64LeafInP(op, [
    0n,
    4n,
    5n,
    6n,
    7n,
    8n,
    16n,
    51n,
    80n,
    83n,
    86n,
    87n,
    88n,
    89n,
    90n,
    91n,
    94n,
    116n,
    117n,
    152n,
    168n,
    184n,
    185n,
    191n,
    195n
  ]))) {
    return null;
  } else if (al_truthy(xaBeX64LeafInP(op, [1n, 2n, 14n, 38n, 56n, 77n, 79n, 92n, 95n, 114n, 135n, 143n, 245n, 261n]))) {
    return al_equal(nth(2n, ins), r);
  } else if (al_truthy(xaBeX64LeafInP(op, [3n, 39n, 136n, 144n]))) {
    return (al_equal(nth(1n, ins), r) || al_equal(nth(3n, ins), r));
  } else if (al_truthy(xaBeX64LeafInP(op, [96n, 115n, 142n]))) {
    return al_equal(nth(1n, ins), r);
  } else if (al_truthy(xaBeX64LeafInP(op, [40n, 42n, 44n, 120n, 148n, 187n, 196n, 197n, 246n, 247n]))) {
    return (al_equal(nth(2n, ins), r) || al_equal(nth(3n, ins), r));
  } else if (al_truthy(xaBeX64LeafInP(op, [41n, 43n, 45n, 188n, 248n]))) {
    return (al_equal(nth(1n, ins), r) || (al_equal(nth(2n, ins), r) || al_equal(nth(3n, ins), r)));
  } else if (al_equal(op, 52n)) {
    return al_equal(r, 0n);
  } else if (al_truthy(xaBeX64LeafInP(op, [63n, 64n]))) {
    return (al_equal(nth(1n, ins), r) || al_equal(r, 0n));
  } else if (al_truthy(xaBeX64LeafInP(op, [65n, 66n]))) {
    return (al_equal(nth(1n, ins), r) || (al_equal(r, 0n) || al_equal(r, 2n)));
  } else if (al_equal(op, 145n)) {
    return al_equal(nth(3n, ins), r);
  } else if (al_truthy(xaBeX64LeafInP(op, [76n, 140n]))) {
    return xaBeX64LeafInP(r, tail(tail(ins)));
  } else if (al_truthy(xaBeX64LeafInP(op, [57n, 58n, 67n]))) {
    return (al_equal(nth(1n, ins), r) || al_equal(r, 1n));
  } else if (al_truthy(xaBeX64LeafInP(op, [10n, 11n, 12n, 13n, 31n, 32n, 33n, 34n, 35n, 36n, 61n, 62n, 137n, 183n, 138n, 207n, 141n]))) {
    return al_equal(nth(1n, ins), r);
  } else if (al_truthy(xaBeX64LeafInP(op, [22n, 23n, 24n, 25n, 26n, 27n, 28n, 29n, 30n, 37n, 69n, 78n, 139n, 163n, 189n, 263n]))) {
    return (al_equal(nth(1n, ins), r) || al_equal(nth(2n, ins), r));
  } else {
    return true;
  }
}

/** Report whether any instruction of xs may read register r. */
export function xaBeX64LeafAnyReadsP(xs: unknown, r: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if ((pairp(head(xs)) && al_truthy(xaBeX64LeafReadsRegP(head(xs), r)))) {
    return true;
  } else {
    return xaBeX64LeafAnyReadsP(tail(xs), r);
  }
}

/** Report whether xs starts with the entry stack-overflow guard mov r11, gs:[504]; cmp rsp, r11; jbe rt_sb_stack_err. */
export function xaBeX64LeafStackChkP(xs: unknown): unknown {
  return (
    pairp(xs) &&
    (
      pairp(tail(xs)) &&
      (
        pairp(tail(tail(xs))) &&
        (
          al_equal(head(xs), [70n, 11n, 504n]) &&
          (al_equal(nth(1n, xs), [22n, 4n, 11n]) && al_equal(nth(2n, xs), [5n, "be", "rt_sb_stack_err"]))
        )
      )
    )
  );
}

/**
 * Report whether xs starts with a fixnum tag check test r, 7; jne L of a register in fixr: its low 3 bits are known
 * zero, so the branch is never taken.
 */
export function xaBeX64LeafTagChkP(xs: unknown, fixr: unknown): unknown {
  return (
    pairp(xs)
      ? (
        pairp(tail(xs))
          ? (
            pairp(head(xs))
              ? (
                pairp(nth(1n, xs))
                  ? (
                    al_equal(head(head(xs)), 13n)
                      ? (
                        al_equal(nth(2n, head(xs)), 7n)
                          ? (
                            al_truthy(xaBeX64LeafInP(nth(1n, head(xs)), fixr))
                              ? (
                                al_truthy(xaBeX64LeafInP(head(nth(1n, xs)), [5n, 6n]))
                                  ? al_equal(nth(1n, nth(1n, xs)), "ne")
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

/** Remove register r from the register list xs. */
export function xaBeX64LeafDropReg(r: unknown, xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else if (al_equal(head(xs), r)) {
    return xaBeX64LeafDropReg(r, tail(xs), acc);
  } else {
    return xaBeX64LeafDropReg(r, tail(xs), cons(head(xs), acc));
  }
}

/**
 * Drop the provably dead checks from the straight-line head of a clone body (before its first label or any other
 * instruction): the stack guard only at function entry, before any kept instruction (the clone never touches the
 * stack), and tag checks of registers in fixr. A dropped check needs its flags dead (xa-be-x64-leaf-flags-dead-p over
 * the body's label tails). Register copies are kept and update fixr. Returns (stack-guard-dropped-p . body), or 'fail.
 */
export function xaBeX64LeafStripHead(xs: unknown, fixr: unknown, acc: unknown, sd: unknown, tails: unknown): unknown {
  if (((acc === null) && al_truthy(xaBeX64LeafStackChkP(xs)))) {
    const rest = tail(tail(tail(xs)));
    if (al_truthy(xaBeX64LeafFlagsDeadP(rest, xaBeX64LeafAllFlags(), tails, new Map()))) {
      return xaBeX64LeafStripHead(rest, xaBeX64LeafDropReg(11n, fixr, null), acc, true, tails);
    } else {
      return sym("fail");
    }
  } else if (al_truthy(xaBeX64LeafTagChkP(xs, fixr))) {
    const rest = tail(tail(xs));
    if (al_truthy(xaBeX64LeafFlagsDeadP(rest, xaBeX64LeafAllFlags(), tails, new Map()))) {
      return xaBeX64LeafStripHead(rest, fixr, acc, sd, tails);
    } else {
      return sym("fail");
    }
  } else if ((pairp(xs) && pairp(head(xs)) && al_equal(head(head(xs)), 1n))) {
    const fx2 = xaBeX64LeafDropReg(nth(1n, head(xs)), fixr, null);
    return xaBeX64LeafStripHead(tail(xs), (al_truthy(xaBeX64LeafInP(nth(2n, head(xs)), fixr)) ? cons(nth(1n, head(xs)), fx2) : fx2), cons(head(xs), acc), sd, tails);
  } else {
    return cons(sd, xaRevPrepend(acc, xs));
  }
}

/**
 * Remove zero-byte `-g` DWARF statement labels `(0 "xdbg_*")` before cloning so `-g` and non-`-g` produce
 * byte-identical `.text`; any branch to a stripped label fails closed in `xa-be-x64-leaf-reach`.
 */
export function xaBeX64LeafStripDbg(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((pairp(head(xs)) &&
    al_equal(head(head(xs)), 0n) &&
    stringp(nth(1n, head(xs))) &&
    (al_len(nth(1n, head(xs))) >= 5n) &&
    al_truthy(stringEqAt(nth(1n, head(xs)), 0n, "xdbg_")))) {
    return xaBeX64LeafStripDbg(tail(xs), acc);
  } else {
    return xaBeX64LeafStripDbg(tail(xs), cons(head(xs), acc));
  }
}

/** Remove every `mov qword gs:[224], 0` multi-value-count reset (TC state the C caller never reads). */
export function xaBeX64LeafStripGs224(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if (al_equal(head(xs), [150n, 224n, 0n])) {
    return xaBeX64LeafStripGs224(tail(xs), acc);
  } else {
    return xaBeX64LeafStripGs224(tail(xs), cons(head(xs), acc));
  }
}

/**
 * Map every internal label of a function body to its clone label pfx<label>; 'fail on a nil label, a second
 * definition of the entry label flbl, or a duplicate, judged on the emitted label string (used) so an integer label 9
 * and a string label "9" can never share one clone label.
 */
export function xaBeX64LeafLabelMap(xs: unknown, flbl: unknown, pfx: unknown, lm: unknown, used: unknown): unknown {
  if ((xs === null)) {
    return lm;
  } else if ((pairp(head(xs)) && al_equal(head(head(xs)), 0n))) {
    const l = nth(1n, head(xs));
    const nl = ((l === null) ? "" : (pfx + al_str(l)));
    if (((l === null) || al_equal(l, flbl) || lm.has(l) || used.has(nl))) {
      return sym("fail");
    } else {
      return xaBeX64LeafLabelMap(tail(xs), flbl, pfx, mapPut(lm, l, nl), mapPut(used, nl, true));
    }
  } else {
    return xaBeX64LeafLabelMap(tail(xs), flbl, pfx, lm, used);
  }
}

/** Report whether a non-label instruction of xs names label l (a branch, call or address of the function entry). */
export function xaBeX64LeafRefsP(xs: unknown, l: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if ((pairp(head(xs)) &&
    (!(al_equal(head(head(xs)), 0n))) &&
    al_truthy(xaBeX64LeafInP(l, tail(head(xs)))))) {
    return true;
  } else {
    return xaBeX64LeafRefsP(tail(xs), l);
  }
}

/** Split a body into layout-ordered blocks (label . instructions); the first block is labelled cur. */
export function xaBeX64LeafSplit(xs: unknown, cur: unknown, insts: unknown, blks: unknown): unknown {
  if ((xs === null)) {
    return reverse(cons(cons(cur, reverse(insts)), blks));
  } else if ((pairp(head(xs)) && al_equal(head(head(xs)), 0n))) {
    return xaBeX64LeafSplit(tail(xs), nth(1n, head(xs)), null, cons(cons(cur, reverse(insts)), blks));
  } else {
    return xaBeX64LeafSplit(tail(xs), cur, cons(head(xs), insts), blks);
  }
}

/** Index blocks by label: label -> instructions. */
export function xaBeX64LeafBlkMap(blks: unknown, bm: unknown): unknown {
  if ((blks === null)) {
    return bm;
  } else {
    return xaBeX64LeafBlkMap(tail(blks), mapPut(bm, head(head(blks)), tail(head(blks))));
  }
}

/** Map each block label to the label of the next block in layout order (its fallthrough successor). */
export function xaBeX64LeafNextMap(blks: unknown, nm: unknown): unknown {
  if (((blks === null) || (tail(blks) === null))) {
    return nm;
  } else {
    return xaBeX64LeafNextMap(tail(blks), mapPut(nm, head(head(blks)), head(head(tail(blks)))));
  }
}

/**
 * Scan one block up to its first ret/jmp, returning (successor labels . falls-through-p), or 'fail on a branch to a
 * label outside the clone (lm).
 */
export function xaBeX64LeafBlkSuccs(xs: unknown, lm: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return cons(acc, true);
  } else {
    const ins = head(xs);
    const op = (pairp(ins) ? head(ins) : null);
    if (al_equal(op, 21n)) {
      return cons(acc, null);
    } else if ((al_equal(op, 7n) || al_equal(op, 8n))) {
      if (lm.has(nth(1n, ins))) {
        return cons(cons(nth(1n, ins), acc), null);
      } else {
        return sym("fail");
      }
    } else if ((al_equal(op, 5n) || al_equal(op, 6n))) {
      if (lm.has(nth(2n, ins))) {
        return xaBeX64LeafBlkSuccs(tail(xs), lm, cons(nth(2n, ins), acc));
      } else {
        return sym("fail");
      }
    } else {
      return xaBeX64LeafBlkSuccs(tail(xs), lm, acc);
    }
  }
}

/**
 * Mark every block reachable from the worklist wl in seen, following branches and fallthrough (nxt); 'fail when a
 * reachable block falls off the end of the function or branches outside the clone.
 */
export function xaBeX64LeafReach(wl: unknown, bm: unknown, nxt: unknown, lm: unknown, seen: unknown): unknown {
  if ((wl === null)) {
    return seen;
  } else if (al_truthy((seen.get(head(wl)) ?? null))) {
    return xaBeX64LeafReach(tail(wl), bm, nxt, lm, seen);
  } else {
    const sr = xaBeX64LeafBlkSuccs((bm.get(head(wl)) ?? null), lm, null);
    if (al_eq(sr, sym("fail"))) {
      return sym("fail");
    } else if ((al_truthy(tail(sr)) && (!nxt.has(head(wl))))) {
      return sym("fail");
    } else {
      return xaBeX64LeafReach(xaRevPrepend(
        head(sr),
        (al_truthy(tail(sr)) ? cons((nxt.get(head(wl)) ?? null), tail(wl)) : tail(wl))
      ), bm, nxt, lm, mapPut(seen, head(wl), true));
    }
  }
}

/**
 * Return the C return conversion placed before each clone ret: untag an i64/int fixnum (sar rax, 3) or map a bool to
 * 0/1 (cmp rax, nil; setne al; movzx eax, al) exactly as the general trampoline unmarshals; void needs none.
 */
export function xaBeX64LeafRetConv(retTy: unknown): unknown {
  if ((al_equal(retTy, "i64") || al_equal(retTy, "int"))) {
    return [[36n, 0n, 3n]];
  } else if (al_equal(retTy, "bool")) {
    return [[10n, 0n, 7n], [140n, "ne", 0n], [141n, 0n]];
  } else {
    return null;
  }
}

/**
 * Copy one reachable block's instructions onto the reversed clone acc up to its first ret or jmp (later ones are dead;
 * align16 padding is kept), renaming branch targets through lm with short branches widened to rel32 and conv placed
 * before each ret. Returns 'fail when an instruction fails xa-be-x64-leaf-mins-ok-p-opts.
 */
export function xaBeX64LeafEmitInsts(xs: unknown, lm: unknown, conv: unknown, dead: unknown, win64P: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    const ins = head(xs);
    const op = (pairp(ins) ? head(ins) : null);
    if (al_truthy(dead)) {
      return xaBeX64LeafEmitInsts(tail(xs), lm, conv, true, win64P, ((al_equal(ins, [51n]) || al_equal(ins, [191n])) ? cons(ins, acc) : acc));
    } else if ((!(al_truthy(xaBeX64LeafMinsOkPOpts(ins, lm, win64P))))) {
      return sym("fail");
    } else if (al_equal(op, 21n)) {
      const acc1 = (
        (al_equal(conv, [[36n, 0n, 3n]]) && pairp(acc))
          ? (() => {
            const prev = head(acc);
            if ((al_equal(prev, [27n, 0n, 0n]) || al_equal(prev, [163n, 0n, 0n]))) {
              return acc;
            } else if ((pairp(prev) &&
              al_equal(head(prev), 4n) &&
              al_equal(nth(1n, prev), 0n) &&
              numberp(nth(2n, prev)) &&
              ((nth(2n, prev) & 7n) === 0n))) {
              return cons([4n, 0n, al_div(nth(2n, prev), 8n)], tail(acc));
            } else {
              return xaRevPrepend(conv, acc);
            }
          })()
          : xaRevPrepend(conv, acc)
      );
      return xaBeX64LeafEmitInsts(tail(xs), lm, conv, true, win64P, cons(ins, acc1));
    } else if ((al_equal(op, 7n) || al_equal(op, 8n))) {
      return xaBeX64LeafEmitInsts(tail(xs), lm, conv, true, win64P, cons([7n, (lm.get(nth(1n, ins)) ?? null)], acc));
    } else if ((al_equal(op, 5n) || al_equal(op, 6n))) {
      return xaBeX64LeafEmitInsts(tail(xs), lm, conv, null, win64P, cons([5n, nth(1n, ins), (lm.get(nth(2n, ins)) ?? null)], acc));
    } else {
      return xaBeX64LeafEmitInsts(tail(xs), lm, conv, null, win64P, cons(ins, acc));
    }
  }
}

/**
 * Emit the reachable blocks of blks (layout order) onto the reversed clone acc under their clone labels (lm also maps
 * the entry to the clone entry label); 'fail on a whitelist failure.
 */
export function xaBeX64LeafEmitBlks(blks: unknown, seen: unknown, lm: unknown, conv: unknown, win64P: unknown, acc: unknown): unknown {
  if ((blks === null)) {
    return acc;
  } else if (((seen.get(head(head(blks))) ?? null) === null)) {
    return xaBeX64LeafEmitBlks(tail(blks), seen, lm, conv, win64P, acc);
  } else {
    const r = xaBeX64LeafEmitInsts(tail(head(blks)), lm, conv, null, win64P, cons([0n, (lm.get(head(head(blks))) ?? null)], acc));
    if (al_eq(r, sym("fail"))) {
      return sym("fail");
    } else {
      return xaBeX64LeafEmitBlks(tail(blks), seen, lm, conv, win64P, r);
    }
  }
}

/**
 * Report whether the reversed clone racc ends (past trailing align16 padding) in a ret or jmp, so it can never run
 * into the general trampoline laid out after it.
 */
export function xaBeX64LeafEndsP(racc: unknown): unknown {
  if ((racc === null)) {
    return null;
  } else if ((al_equal(head(racc), [51n]) || al_equal(head(racc), [191n]))) {
    return xaBeX64LeafEndsP(tail(racc));
  } else {
    return (pairp(head(racc)) && (al_equal(head(head(racc)), 21n) || al_equal(head(head(racc)), 7n)));
  }
}

/** Machine-level half of the leaf proof with Win64 volatile-register enforcement when `win64-p` is set. */
export function xaBeX64LeafCloneIrOpts(uIr: unknown, flbl: unknown, leafLbl: unknown, pfx: unknown, fixr: unknown, retTy: unknown, win64P: unknown): unknown {
  const ir = xaNormInsts(uIr);
  const body0 = (
    (pairp(ir) && al_equal(head(ir), [0n, flbl]))
      ? xaBeX64LeafStripGs224(xaBeX64LeafStripDbg(tail(ir), null), null)
      : sym("fail")
  );
  const lm = (
    al_eq(body0, sym("fail"))
      ? sym("fail")
      : xaBeX64LeafLabelMap(body0, flbl, pfx, new Map(), new Map())
  );
  const sh = (
    (al_eq(lm, sym("fail")) || al_truthy(xaBeX64LeafRefsP(body0, flbl)))
      ? sym("fail")
      : xaBeX64LeafStripHead(body0, fixr, null, null, xaBeX64LeafLabelTails(body0, new Map()))
  );
  const body = (al_eq(sh, sym("fail")) ? sym("fail") : tail(sh));
  const blks = (al_eq(body, sym("fail")) ? null : xaBeX64LeafSplit(body, flbl, null, null));
  const seen = (
    al_eq(body, sym("fail"))
      ? sym("fail")
      : xaBeX64LeafReach([flbl], xaBeX64LeafBlkMap(blks, new Map()), xaBeX64LeafNextMap(blks, new Map()), lm, new Map())
  );
  const r = (
    al_eq(seen, sym("fail"))
      ? sym("fail")
      : xaBeX64LeafEmitBlks(blks, seen, mapPut(lm, flbl, leafLbl), xaBeX64LeafRetConv(retTy), win64P, null)
  );
  const fwd = (al_eq(r, sym("fail")) ? null : reverse(r));
  if (((!(al_eq(r, sym("fail")))) &&
    al_truthy(xaBeX64LeafEndsP(r)) &&
    ((!al_truthy(head(sh))) ||
      al_truthy(xaBeX64LeafR11DeadP(fwd, 11n, xaBeX64LeafLabelTails(fwd, new Map()), new Map()))))) {
    return fwd;
  } else {
    return null;
  }
}

/** SysV wrapper for `xa-be-x64-leaf-clone-ir-opts`. */
export function xaBeX64LeafCloneIr(uIr: unknown, flbl: unknown, leafLbl: unknown, pfx: unknown, fixr: unknown, retTy: unknown): unknown {
  return xaBeX64LeafCloneIrOpts(uIr, flbl, leafLbl, pfx, fixr, retTy, null);
}

/** Emit a SysV x86-64 --lib export-c trampoline with explicit `:on-error` sentinel that tries the leaf path first. */
export function xaBeX64EmitExportCTrampLeafErr(cSym: unknown, alienFn: unknown, params: unknown, retTy: unknown, onErr: unknown, clone: unknown): unknown {
  return xaBeX64LeafEmitTrampTd(cSym, alienFn, params, retTy, onErr, clone, null);
}

/** Emit a SysV x86-64 --lib export-c leaf-entry trampoline with default zero error sentinel. */
export function xaBeX64EmitExportCTrampLeaf(cSym: unknown, alienFn: unknown, params: unknown, retTy: unknown, clone: unknown): unknown {
  return xaBeX64EmitExportCTrampLeafErr(cSym, alienFn, params, retTy, 0n, clone);
}

/** Report whether target descriptor td takes the leaf entry: all x86-64 --lib targets (Linux SysV, Android tc-r15, Win64). */
export function xaBeX64LeafTargetP(td: unknown): unknown {
  return ((td === null) ? true : xaTgtX64P(td));
}

/** Leading entry label of compiled x86-64 IR list `ir` (skipping any leading alignment directives before `(0 lbl)`). */
export function xaBeX64LeafFirstLbl(ir: unknown): unknown {
  if ((ir === null)) {
    return null;
  } else if ((pairp(head(ir)) && al_equal(head(head(ir)), 0n) && stringp(nth(1n, head(ir))))) {
    return nth(1n, head(ir));
  } else if ((pairp(head(ir)) && al_truthy(xaBeX64LeafInP(head(head(ir)), [50n, 51n, 191n])))) {
    return xaBeX64LeafFirstLbl(tail(ir));
  } else {
    return null;
  }
}

/** Index compiled user function IR lists by entry label, pairing each with its AIR-L function: label -> (fn . ir). */
export function xaBeX64LeafIndex(funcs: unknown, irs: unknown, m: unknown): unknown {
  if (((funcs === null) || (irs === null))) {
    return m;
  } else {
    const ir = head(irs);
    const lbl = xaBeX64LeafFirstLbl(ir);
    return xaBeX64LeafIndex(tail(funcs), tail(irs), (stringp(lbl) ? mapPut(m, lbl, cons(head(funcs), ir)) : m));
  }
}

/**
 * Tail-recursively emit each export's trampoline, emitting shared cold TC/gs helpers only when at least one declined
 * export actually references them (`used-out-p`).
 */
export function xaBeX64EmitExportCTrampsLoopOpt(exps: unknown, libPfx: unknown, td: unknown, fnLblMap: unknown, idx: unknown, outP: unknown, acc: unknown): unknown {
  return xaBeX64EmitExportCTrampsLoopOpt2(exps, libPfx, td, fnLblMap, idx, outP, null, acc);
}

export function xaBeX64EmitExportCTrampsLoopOpt2(exps: unknown, libPfx: unknown, td: unknown, fnLblMap: unknown, idx: unknown, outP: unknown, usedOutP: unknown, acc: unknown): unknown {
  if ((exps === null)) {
    const base = xaObjFlattenIrsRev(reverse(acc), null);
    if ((al_truthy(outP) && al_truthy(usedOutP))) {
      return xaAppendFast(base, xaBeX64TrampSharedHelpers(((!(td === null)) ? xaTgtTcR15P(td) : null)));
    } else {
      return base;
    }
  } else {
    const d = head(exps);
    const flbl = xaObjResolveFnLbl(xaFfiExpAlienFn(d), fnLblMap);
    const lir = ((idx === null) ? null : xaFfiCstrLeafOrScalar(d, flbl, fnLblMap, idx, td));
    const tir = ((lir === null) ? xaBeX64EmitExportCTrampLblTdOpt(d, libPfx, flbl, td, outP) : lir);
    return xaBeX64EmitExportCTrampsLoopOpt2(tail(exps), libPfx, td, fnLblMap, idx, outP, (al_truthy(usedOutP) ? usedOutP : al_bool((lir === null))), cons(tir, acc));
  }
}

/** Legacy wrapper for `xa-be-x64-emit-export-c-tramps-loop-opt`. */
export function xaBeX64EmitExportCTrampsLoop(exps: unknown, libPfx: unknown, td: unknown, fnLblMap: unknown, idx: unknown, acc: unknown): unknown {
  return xaBeX64EmitExportCTrampsLoopOpt(exps, libPfx, td, fnLblMap, idx, null, acc);
}

/**
 * Emit the export-c trampolines of an x86-64 relocatable object for target td: on x86-64 Linux --lib objects every
 * qualifying export gets the TC-free leaf entry in front of its general trampoline, and non-Win64 objects share
 * outlined cold TC save/restore and `gs:` restore helpers across exports.
 */
export function xaBeX64EmitExportCTrampsTdData(exps: unknown, libPfx: unknown, td: unknown, fnLblMap: unknown, libP: unknown, funcs: unknown, irs: unknown, modData: unknown): unknown {
  const outP = (pairp(exps) && al_bool((!((!(td === null)) && al_truthy(xaTgtWin64AbiP(td))))));
  const idx0 = (
    (al_truthy(libP) && al_truthy(xaBeX64LeafTargetP(td)))
      ? xaBeX64LeafIndex(funcs, irs, new Map())
      : null
  );
  const md = ((al_truthy(idx0) && pairp(modData)) ? xaBeLeafModDataPack(modData) : null);
  const idx = ((al_truthy(idx0) && al_truthy(md)) ? mapPut(idx0, sym("xa-leaf-mod-data"), md) : idx0);
  return xaBeX64EmitExportCTrampsLoopOpt(exps, libPfx, td, fnLblMap, idx, outP, null);
}

export function xaBeX64EmitExportCTrampsTd(exps: unknown, libPfx: unknown, td: unknown, fnLblMap: unknown, libP: unknown, funcs: unknown, irs: unknown): unknown {
  return xaBeX64EmitExportCTrampsTdData(exps, libPfx, td, fnLblMap, libP, funcs, irs, null);
}

/** Run the machine-level leaf clone of the self-test function "f" (clone label .Lleaf_t) with tagged registers fixr. */
export function xaBeX64LeafStClone(ir: unknown, fixr: unknown, retTy: unknown): unknown {
  return xaBeX64LeafCloneIr(ir, "f", ".Lleaf_t", ".Llf_t_", fixr, retTy);
}

/** Run the AIR-L leaf proof on the first function of AIR module text src for FFI params and return type ret-ty. */
export function xaBeX64LeafStAir(src: unknown, params: unknown, retTy: unknown): unknown {
  const pr = xaAirParseStr(src);
  if (al_truthy(xaAirErrP(pr))) {
    throw new Error(("xa-be-x64-leaf-selftest: AIR parse failed: " + al_str(tail(pr))));
  } else {
    return xaBeX64LeafAirOkP(head(xaAirModFuncs(tail(pr))), params, retTy);
  }
}

/** Self-test machine IR: the entry fixnum tag check of rdi, the body mid, then the cold trap block it guards. */
export function xaBeX64LeafStIr(mid: unknown): unknown {
  return xaAppendFast(
    [[0n, "f"], [13n, 7n, 7n], [5n, "ne", 9n]],
    xaAppendFast(
      mid,
      [
        [0n, 9n],
        [1n, 6n, 7n],
        [70n, 11n, 504n],
        [22n, 4n, 11n],
        [5n, "be", "rt_sb_stack_err"],
        [18n, 5n],
        [1n, 5n, 4n],
        [9n, "rt_err_i64_val"],
        [75n]
      ]
    )
  );
}

/** Self-test AIR-L text: a two-parameter counted loop whose header parameters come from entry-args and step-tail. */
export function xaBeX64LeafStLoopSrc(stepTail: unknown, entryArgs: unknown): unknown {
  return ("(air-module m (func f ((n val) (a val)) -> (val) (block entry ((n val) (a val)) (jump hd " + (entryArgs + (")) (block hd ((bn val) (ba val)) (= (w i64) (l.val.bits bn)) (= (c b1) (l.le w (i 0))) (br c done step))" + (" (block step () (= (w2 i64) (l.sub w (i 8))) (= (n2 val) (l.fix.word w2)) " + (stepTail + ") (block done () (ret ba))))")))));
}

/** Self-test AIR-L function record defining w twice (the AIR parser already rejects that text, so build it directly). */
export function xaBeX64LeafStRedefFn(): unknown {
  return xaAirMkFn(
    "f",
    [["x", "val", null]],
    ["val"],
    0n,
    0n,
    [
      xaAirMkBlk(
        0n,
        "entry",
        [["x", "val", null]],
        [
          xaAirMkInst([["w", "i64"]], "l.val.bits", [[sym("var"), "x"]], null, null, null),
          xaAirMkInst([["w", "i64"]], "l.add", [[sym("var"), "w"], [sym("imm-i"), 8n]], null, null, null),
          xaAirMkInst([["v", "val"]], "l.fix.word", [[sym("var"), "w"]], null, null, null)
        ],
        xaAirMkTerm("ret", [[sym("var"), "v"]], null, null),
        null
      )
    ],
    null,
    null,
    null,
    null
  );
}

/**
 * Self-test AIR-L function record with two blocks named b1 (also built directly): entry jumps to b1 with its fixnum
 * argument; the first b1 traps, the second takes one parameter and returns it.
 */
export function xaBeX64LeafStDupBlkFn(): unknown {
  return xaAirMkFn(
    "f",
    [["x", "val", null]],
    ["val"],
    0n,
    0n,
    [
      xaAirMkBlk(
        0n,
        "entry",
        [["x", "val", null]],
        null,
        xaAirMkTerm("jump", [[sym("blk-ref"), "b1", [[sym("var"), "x"]]]], null, null),
        null
      ),
      xaAirMkBlk(
        1n,
        "b1",
        null,
        null,
        xaAirMkTerm("trap", [[sym("imm-sym"), "i64"], [sym("var"), "x"]], null, null),
        null
      ),
      xaAirMkBlk(
        2n,
        "b1",
        [["q", "val", null]],
        null,
        xaAirMkTerm("ret", [[sym("var"), "q"]], null, null),
        null
      )
    ],
    null,
    null,
    null,
    null
  );
}

/** Check each self-test case (name actual expected), raising on the first mismatch; returns the number checked. */
export function xaBeX64LeafStLoop(cases: unknown, n: unknown): unknown {
  if ((cases === null)) {
    return n;
  } else if (al_equal(nth(1n, head(cases)), nth(2n, head(cases)))) {
    return xaBeX64LeafStLoop(tail(cases), al_wrap((n + 1n)));
  } else {
    throw new Error(("xa-be-x64-leaf-selftest: case " + (nth(0n, head(cases)) + (" got " + al_str(nth(1n, head(cases)))))));
  }
}

/**
 * Built-in self-test of both leaf proofs on hand-built hostile inputs the backend never emits for real exports
 * (stores, calls, gs:, callee-saved or stack registers, external or entry branches, live traps, flags a dropped check
 * left that a later reader could see, a dropped stack guard's r11, colliding labels, raw immediates into val
 * parameters, non-val signatures, duplicate blocks, non-fixnum returns). Returns "OK <n>" or raises.
 */
export function xaBeX64LeafSelftest(): unknown {
  const trap = [
    [0n, 9n],
    [1n, 6n, 7n],
    [70n, 11n, 504n],
    [22n, 4n, 11n],
    [5n, "be", "rt_sb_stack_err"],
    [18n, 5n],
    [1n, 5n, 4n],
    [9n, "rt_err_i64_val"],
    [75n]
  ];
  const head_2 = [[0n, "f"], [13n, 7n, 7n], [5n, "ne", 9n]];
  const good = xaBeX64LeafStIr([[14n, 0n, 7n, 8n], [150n, 224n, 0n], [21n]]);
  const expGood = [[0n, ".Lleaf_t"], [14n, 0n, 7n, 8n], [36n, 0n, 3n], [21n]];
  const i64p = [cons("x", "i64")];
  const add1 = ("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (l_0 i64) (l.val.bits x))" + (" (= (l_1 i64) (l.and l_0 (i 7))) (= (l_2 b1) (l.eq l_1 (i 0))) (br l_2 body_0 lb_1))" + (" (block lb_1 () (trap (sym i64) x)) (block body_0 () (= (l_4 i64) (l.add l_0 (i 8)))" + " (= (v3 val) (l.fix.word l_4)) (ret v3))))")));
  const retnil = ("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (v3 val) (h.const nil))" + " (ret v3))))");
  const rett = ("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (v3 val) (h.const t))" + " (ret v3))))");
  const ii = [cons("n", "i64"), cons("a", "i64")];
  const ib = [cons("n", "i64"), cons("a", "bool")];
  const cases = xaAppendFast(
    xaBeX64LeafSelftestCasesM(good, expGood, trap, head_2),
    xaBeX64LeafSelftestCasesA(add1, retnil, rett, i64p, ii, ib)
  );
  return ("OK " + al_str(xaBeX64LeafStLoop(cases, 0n)));
}

/** Machine-IR leaf-clone test cases for `xa-be-x64-leaf-selftest` (names starting with `M-`). */
export function xaBeX64LeafSelftestCasesM(good: unknown, expGood: unknown, trap: unknown, head_2: unknown): unknown {
  return [
    ["M-ok", xaBeX64LeafStClone(good, [7n], "i64"), expGood],
    [
      "M-ok-bool-ret",
      xaBeX64LeafStClone(xaBeX64LeafStIr([[1n, 0n, 7n], [21n]]), [7n], "bool"),
      [[0n, ".Lleaf_t"], [1n, 0n, 7n], [10n, 0n, 7n], [140n, "ne", 0n], [141n, 0n], [21n]]
    ],
    [
      "M-store",
      xaBeX64LeafStClone(xaBeX64LeafStIr([[10n, 7n, 0n], [3n, 4n, 0n, 7n], [14n, 0n, 7n, 8n], [21n]]), [7n], "i64"),
      null
    ],
    [
      "M-call",
      xaBeX64LeafStClone(xaBeX64LeafStIr([[10n, 7n, 0n], [9n, "rt_x"], [21n]]), [7n], "i64"),
      null
    ],
    [
      "M-gs-load",
      xaBeX64LeafStClone(xaBeX64LeafStIr([[10n, 7n, 0n], [70n, 0n, 8n], [21n]]), [7n], "i64"),
      null
    ],
    [
      "M-gs-store",
      xaBeX64LeafStClone(xaBeX64LeafStIr([[10n, 7n, 0n], [150n, 216n, 0n], [21n]]), [7n], "i64"),
      null
    ],
    ["M-rbx-write", xaBeX64LeafStClone(xaBeX64LeafStIr([[1n, 3n, 7n], [21n]]), [7n], "i64"), null],
    ["M-r12-read", xaBeX64LeafStClone(xaBeX64LeafStIr([[1n, 0n, 12n], [21n]]), [7n], "i64"), null],
    ["M-rsp", xaBeX64LeafStClone(xaBeX64LeafStIr([[12n, 4n, 8n], [21n]]), [7n], "i64"), null],
    [
      "M-push",
      xaBeX64LeafStClone(xaBeX64LeafStIr([[10n, 7n, 0n], [18n, 7n], [21n]]), [7n], "i64"),
      null
    ],
    [
      "M-ext-jcc",
      xaBeX64LeafStClone(xaBeX64LeafStIr([[10n, 7n, 0n], [5n, "e", "rt_foo"], [21n]]), [7n], "i64"),
      null
    ],
    ["M-entry-loop", xaBeX64LeafStClone(xaBeX64LeafStIr([[7n, "f"]]), [7n], "i64"), null],
    ["M-live-trap", xaBeX64LeafStClone(good, null, "i64"), null],
    [
      "M-flags-after-drop",
      xaBeX64LeafStClone(xaBeX64LeafStIr([[76n, "e", 0n, 1n], [21n]]), [7n], "i64"),
      null
    ],
    ["M-fall-off", xaBeX64LeafStClone(xaAppendFast(head_2, [[14n, 0n, 7n, 8n]]), [7n], "i64"), null],
    [
      "M-idiv",
      xaBeX64LeafStClone(xaBeX64LeafStIr([[10n, 7n, 0n], [66n, 1n], [21n]]), [7n], "i64"),
      null
    ],
    [
      "M-sse",
      xaBeX64LeafStClone(xaBeX64LeafStIr([[10n, 7n, 0n], [95n, 0n, 7n, 0n], [21n]]), [7n], "i64"),
      null
    ],
    [
      "M-other-rip",
      xaBeX64LeafStClone(xaBeX64LeafStIr([[16n, 0n, "rt_other"], [21n]]), [7n], "i64"),
      null
    ],
    [
      "M-rt-val-t",
      xaBeX64LeafStClone(xaBeX64LeafStIr([[16n, 0n, "rt_val_t"], [21n]]), [7n], "i64"),
      [[0n, ".Lleaf_t"], [16n, 0n, "rt_val_t"], [36n, 0n, 3n], [21n]]
    ],
    [
      "M-short-jmp",
      xaBeX64LeafStClone(xaBeX64LeafStIr([[10n, 7n, 0n], [8n, 20n], [0n, 20n], [14n, 0n, 7n, 8n], [21n]]), [7n], "i64"),
      [
        [0n, ".Lleaf_t"],
        [10n, 7n, 0n],
        [7n, ".Llf_t_20"],
        [0n, ".Llf_t_20"],
        [14n, 0n, 7n, 8n],
        [36n, 0n, 3n],
        [21n]
      ]
    ],
    [
      "M-stack-guard",
      xaBeX64LeafStClone(xaAppendFast(
        [
          [0n, "f"],
          [70n, 11n, 504n],
          [22n, 4n, 11n],
          [5n, "be", "rt_sb_stack_err"],
          [13n, 7n, 7n],
          [5n, "ne", 9n],
          [14n, 0n, 7n, 8n],
          [21n]
        ],
        trap
      ), [7n], "i64"),
      expGood
    ],
    [
      "M-copy-check",
      xaBeX64LeafStClone(xaAppendFast(
        [[0n, "f"], [1n, 0n, 7n], [13n, 0n, 7n], [5n, "ne", 9n], [14n, 0n, 0n, 8n], [21n]],
        trap
      ), [7n], "i64"),
      [[0n, ".Lleaf_t"], [1n, 0n, 7n], [14n, 0n, 0n, 8n], [36n, 0n, 3n], [21n]]
    ],
    [
      "M-killed-copy",
      xaBeX64LeafStClone(xaAppendFast(
        [[0n, "f"], [1n, 7n, 6n], [13n, 7n, 7n], [5n, "ne", 9n], [14n, 0n, 7n, 8n], [21n]],
        trap
      ), [7n], "i64"),
      null
    ],
    [
      "M-r11-guard",
      xaBeX64LeafStClone(xaAppendFast(
        [
          [0n, "f"],
          [1n, 11n, 7n],
          [70n, 11n, 504n],
          [22n, 4n, 11n],
          [5n, "be", "rt_sb_stack_err"],
          [13n, 11n, 7n],
          [5n, "ne", 9n],
          [14n, 0n, 7n, 8n],
          [21n]
        ],
        trap
      ), [7n], "i64"),
      null
    ],
    ["M-dup-label", xaBeX64LeafStClone(xaAppendFast(good, [[0n, 9n], [21n]]), [7n], "i64"), null],
    ["M-wrong-entry", xaBeX64LeafStClone(cons([0n, "g"], tail(good)), [7n], "i64"), null],
    [
      "M-dead-after-ret",
      xaBeX64LeafStClone(xaBeX64LeafStIr([[14n, 0n, 7n, 8n], [21n], [9n, "rt_x"], [51n], [0n, 30n], [21n]]), [7n], "i64"),
      [[0n, ".Lleaf_t"], [14n, 0n, 7n, 8n], [36n, 0n, 3n], [21n], [51n]]
    ],
    [
      "M-flags-after-mov",
      xaBeX64LeafStClone(xaBeX64LeafStIr([[1n, 0n, 7n], [76n, "e", 0n, 1n], [21n]]), [7n], "i64"),
      null
    ],
    [
      "M-flags-after-lea",
      xaBeX64LeafStClone(xaBeX64LeafStIr([[14n, 0n, 7n, 8n], [140n, "e", 0n], [21n]]), [7n], "i64"),
      null
    ],
    [
      "M-flags-after-lbl",
      xaBeX64LeafStClone(xaBeX64LeafStIr([[0n, 20n], [76n, "e", 0n, 1n], [21n]]), [7n], "i64"),
      null
    ],
    [
      "M-flags-varshift",
      xaBeX64LeafStClone(xaBeX64LeafStIr([[57n, 0n], [76n, "e", 0n, 1n], [21n]]), [7n], "i64"),
      null
    ],
    [
      "M-flags-shift-of-live",
      xaBeX64LeafStClone(xaBeX64LeafStIr([[36n, 7n, 3n], [76n, "o", 0n, 1n], [21n]]), [7n], "i64"),
      null
    ],
    [
      "M-flags-shift-count0",
      xaBeX64LeafStClone(xaBeX64LeafStIr([[36n, 7n, 64n], [140n, "e", 0n], [21n]]), [7n], "i64"),
      null
    ],
    [
      "M-flags-ror-partial",
      xaBeX64LeafStClone(xaBeX64LeafStIr([[137n, 0n, 3n], [140n, "e", 0n], [21n]]), [7n], "i64"),
      null
    ],
    [
      "M-flags-killed-ok",
      xaBeX64LeafStClone(xaBeX64LeafStIr([[1n, 0n, 7n], [22n, 0n, 1n], [76n, "e", 0n, 1n], [21n]]), [7n], "i64"),
      [[0n, ".Lleaf_t"], [1n, 0n, 7n], [22n, 0n, 1n], [76n, "e", 0n, 1n], [36n, 0n, 3n], [21n]]
    ],
    [
      "M-flags-sar-imul-ok",
      xaBeX64LeafStClone(xaBeX64LeafStIr([[36n, 7n, 3n], [37n, 7n, 6n], [14n, 0n, 7n, 8n], [21n]]), [7n], "i64"),
      [[0n, ".Lleaf_t"], [36n, 7n, 3n], [37n, 7n, 6n], [14n, 0n, 7n, 8n], [36n, 0n, 3n], [21n]]
    ],
    [
      "M-flags-jmp-ok",
      xaBeX64LeafStClone(xaBeX64LeafStIr([[1n, 0n, 7n], [7n, 20n], [51n], [0n, 20n], [28n, 7n, 7n], [76n, "e", 0n, 1n], [21n]]), [7n], "i64"),
      [
        [0n, ".Lleaf_t"],
        [1n, 0n, 7n],
        [7n, ".Llf_t_20"],
        [51n],
        [0n, ".Llf_t_20"],
        [28n, 7n, 7n],
        [76n, "e", 0n, 1n],
        [36n, 0n, 3n],
        [21n]
      ]
    ],
    [
      "M-flags-jmp-reader",
      xaBeX64LeafStClone(xaBeX64LeafStIr([[1n, 0n, 7n], [7n, 20n], [0n, 20n], [76n, "e", 0n, 1n], [21n]]), [7n], "i64"),
      null
    ],
    [
      "M-flags-jmp-cycle",
      xaBeX64LeafStClone(xaBeX64LeafStIr([[7n, 20n], [0n, 20n], [1n, 0n, 7n], [7n, 20n]]), [7n], "i64"),
      null
    ],
    ["M-flags-jmp-out", xaBeX64LeafStClone(xaBeX64LeafStIr([[7n, "rt_x"]]), [7n], "i64"), null],
    [
      "M-stack-after-mov",
      xaBeX64LeafStClone(xaAppendFast(
        [
          [0n, "f"],
          [1n, 11n, 7n],
          [70n, 11n, 504n],
          [22n, 4n, 11n],
          [5n, "be", "rt_sb_stack_err"],
          [1n, 0n, 11n],
          [21n]
        ],
        trap
      ), [7n], "i64"),
      null
    ],
    [
      "M-stack-r11-read",
      xaBeX64LeafStClone(xaAppendFast(
        [[0n, "f"], [70n, 11n, 504n], [22n, 4n, 11n], [5n, "be", "rt_sb_stack_err"], [1n, 0n, 11n], [21n]],
        trap
      ), [7n], "i64"),
      null
    ],
    [
      "M-mixed-label",
      xaBeX64LeafStClone(xaBeX64LeafStIr([[10n, 7n, 0n], [5n, "e", "9"], [14n, 0n, 7n, 8n], [21n], [0n, "9"], [21n]]), [7n], "i64"),
      null
    ],
    [
      "M-sse-reg-ok",
      xaBeX64LeafStClone([[0n, "f"], [86n, 0n, 1n], [21n]], null, "f64"),
      [[0n, ".Lleaf_t"], [86n, 0n, 1n], [21n]]
    ],
    [
      "M-win64-rdi-bad",
      xaBeX64LeafCloneIrOpts([[0n, "f"], [1n, 0n, 7n], [21n]], "f", ".Lleaf_t", ".Llf_t_", null, "i64", true),
      null
    ],
    [
      "M-win64-xmm6-bad",
      xaBeX64LeafCloneIrOpts([[0n, "f"], [86n, 0n, 6n], [21n]], "f", ".Lleaf_t", ".Llf_t_", null, "f64", true),
      null
    ],
    [
      "M-win64-ok",
      xaBeX64LeafCloneIrOpts([[0n, "f"], [86n, 0n, 1n], [21n]], "f", ".Lleaf_t", ".Llf_t_", null, "f64", true),
      [[0n, ".Lleaf_t"], [86n, 0n, 1n], [21n]]
    ],
    [
      "M-dbg-transparent",
      xaBeX64LeafStClone(xaAppendFast(
        [
          [0n, "f"],
          [0n, "xdbg_f_0"],
          [13n, 7n, 7n],
          [5n, "ne", 9n],
          [0n, "xdbg_f_1"],
          [14n, 0n, 7n, 8n],
          [21n]
        ],
        trap
      ), [7n], "i64"),
      expGood
    ],
    [
      "M-stack-r11-def-ok",
      xaBeX64LeafStClone(xaAppendFast(
        [
          [0n, "f"],
          [70n, 11n, 504n],
          [22n, 4n, 11n],
          [5n, "be", "rt_sb_stack_err"],
          [4n, 11n, 0n],
          [79n, 0n, 11n],
          [21n]
        ],
        trap
      ), null, "f64"),
      [[0n, ".Lleaf_t"], [4n, 11n, 0n], [79n, 0n, 11n], [21n]]
    ]
  ];
}

/** AIR-source leaf-verifier test cases for `xa-be-x64-leaf-selftest` (names starting with `A-`). */
export function xaBeX64LeafSelftestCasesA(add1: unknown, retnil: unknown, rett: unknown, i64p: unknown, ii: unknown, ib: unknown): unknown {
  return [
    ["A-add1", xaBeX64LeafStAir(add1, i64p, "i64"), true],
    [
      "A-param-not-val",
      xaBeX64LeafStAir(("(air-module m (func f ((x i64)) -> (val) (block entry ((x i64)) (= (v val) (l.fix.word x))" + " (ret v))))"), i64p, "i64"),
      null
    ],
    [
      "A-ret-not-val",
      xaBeX64LeafStAir(("(air-module m (func f ((x val)) -> (i64) (block entry ((x val)) (= (w i64) (l.val.bits x))" + " (ret w))))"), i64p, "bool"),
      null
    ],
    ["A-dup-block", xaBeX64LeafAirOkP(xaBeX64LeafStDupBlkFn(), i64p, "i64"), null],
    ["A-nil-ret-i64", xaBeX64LeafStAir(retnil, i64p, "i64"), null],
    ["A-nil-ret-bool", xaBeX64LeafStAir(retnil, i64p, "bool"), true],
    ["A-t-ret-bool", xaBeX64LeafStAir(rett, i64p, "bool"), true],
    [
      "A-loop-fixpoint",
      xaBeX64LeafStAir(xaBeX64LeafStLoopSrc("(jump hd n2 ba)", "n a"), ii, "i64"),
      true
    ],
    [
      "A-loop-bool-src",
      xaBeX64LeafStAir(xaBeX64LeafStLoopSrc("(jump hd n2 ba)", "n a"), ib, "i64"),
      null
    ],
    [
      "A-raw-imm-src",
      xaBeX64LeafStAir(xaBeX64LeafStLoopSrc("(jump hd n2 ba)", "n (i 5)"), ii, "i64"),
      null
    ],
    [
      "A-entry-edge",
      xaBeX64LeafStAir(xaBeX64LeafStLoopSrc("(jump entry n2 ba)", "n a"), ii, "i64"),
      null
    ],
    ["A-arity", xaBeX64LeafStAir(add1, ii, "i64"), null],
    [
      "A-call",
      xaBeX64LeafStAir(("(air-module m (func f ((x val)) -> (val) (block entry ((x val))" + " (= (r val) (call.rt (sym rt_add2) x x)) (ret r))))"), i64p, "bool"),
      null
    ],
    [
      "A-div",
      xaBeX64LeafStAir(("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (w i64) (l.val.bits x))" + " (= (q i64) (l.sdiv w (i 16))) (= (v val) (l.fix.word q)) (ret v))))"), i64p, "i64"),
      null
    ],
    ["A-ssa-redef", xaBeX64LeafAirOkP(xaBeX64LeafStRedefFn(), i64p, "i64"), null]
  ];
}

/**
 * Emit a Win64 C-ABI 0-arg lifecycle wrapper saving all Win64 nonvol GPRs + xmm6..15 around call target and
 * preserving the caller's GetLastError value across the runtime call (design 5.2: every C-callable entrypoint).
 */
export function xaBeX64Win64LifeWrap0(cSym: unknown, rtSym: unknown): unknown {
  const a0 = xaBeX64Win64SaveXmms(
    6n,
    [
      [12n, 4n, 216n],
      [18n, 15n],
      [18n, 14n],
      [18n, 13n],
      [18n, 12n],
      [18n, 6n],
      [18n, 7n],
      [18n, 5n],
      [18n, 3n],
      [0n, cSym]
    ]
  );
  const a1 = (() => {
    const __th_1 = a0;
    const __th_2 = cons([9n, "GetLastError"], __th_1);
    const __th_3 = cons([3n, 4n, 192n, 0n], __th_2);
    const __th_4 = cons([9n, rtSym], __th_3);
    const __th_5 = cons([3n, 4n, 200n, 0n], __th_4);
    const __th_6 = cons([2n, 1n, 4n, 192n], __th_5);
    const __th_7 = cons([9n, "SetLastError"], __th_6);
    return cons([2n, 0n, 4n, 200n], __th_7);
  })();
  const a2 = xaBeX64Win64RestoreXmms(6n, a1);
  const a3 = (() => {
    const __th_1 = a2;
    const __th_2 = cons([11n, 4n, 216n], __th_1);
    const __th_3 = cons([19n, 15n], __th_2);
    const __th_4 = cons([19n, 14n], __th_3);
    const __th_5 = cons([19n, 13n], __th_4);
    const __th_6 = cons([19n, 12n], __th_5);
    const __th_7 = cons([19n, 6n], __th_6);
    const __th_8 = cons([19n, 7n], __th_7);
    const __th_9 = cons([19n, 5n], __th_8);
    const __th_10 = cons([19n, 3n], __th_9);
    return cons([21n], __th_10);
  })();
  return reverse(a3);
}

/** Emit POSIX tc-r15 internal rt_lib_enter and rt_lib_run_init_on_tc (zero gs:/rdgsbase/wrgsbase/arch_prctl). */
export function xaBeX64EmitTcR15LibHelpers(): unknown {
  return xaBeX64EmitPosixR15LibHelpers();
}

/** Emit x86-64 library lifecycle wrappers for target descriptor td with optional R2 ext-bytes exports (`eb-p`). */
export function xaBeX64EmitLibLifecycleWrappersTdOpt(libPfx: unknown, td: unknown, ebP: unknown): unknown {
  const pfx = (stringp(libPfx) ? libPfx : "");
  const win64P = ((!(td === null)) ? xaTgtWin64AbiP(td) : null);
  const tcR15P = ((!(td === null)) ? xaTgtTcR15P(td) : null);
  if (al_truthy(win64P)) {
    return xaAppendFast(
      [[0n, (pfx + "alien_abi_version")], [4n, 0n, 1n], [21n]],
      xaAppendFast(
        xaBeX64Win64LifeWrap0((pfx + "alien_lib_init"), "rt_lib_init"),
        xaAppendFast(
          xaBeX64Win64LifeWrap0((pfx + "alien_lib_thread_detach"), "rt_lib_thread_detach"),
          xaAppendFast(
            xaBeX64Win64LifeWrap0((pfx + "alien_lib_shutdown"), "rt_lib_shutdown"),
            xaAppendFast(
              xaBeX64Win64LifeWrap0((pfx + "alien_last_error"), "rt_lib_last_error"),
              xaBeX64EmitWin64LibHelpers()
            )
          )
        )
      )
    );
  } else if (al_truthy(tcR15P)) {
    return xaAppendFast(
      xaAppendFast(
        (al_truthy(ebP) ? xaBeX64EmitEbLifecycleWrappers(pfx) : null),
        [
          [0n, (pfx + "alien_abi_version")],
          [4n, 0n, 1n],
          [21n],
          [0n, (pfx + "alien_lib_init")],
          [7n, "rt_lib_init"],
          [0n, (pfx + "alien_lib_thread_detach")],
          [7n, "rt_lib_thread_detach"],
          [0n, (pfx + "alien_lib_shutdown")],
          [7n, "rt_lib_shutdown"],
          [0n, (pfx + "alien_last_error")],
          [7n, "rt_lib_last_error"]
        ]
      ),
      xaBeX64EmitPosixR15LibHelpers()
    );
  } else {
    return xaBeX64EmitLibLifecycleWrappersOpt(libPfx, ebP);
  }
}

/** Emit x86-64 library lifecycle wrappers for target descriptor td (SysV, Android-x64 tc-r15, Win64). */
export function xaBeX64EmitLibLifecycleWrappersTd(libPfx: unknown, td: unknown): unknown {
  return xaBeX64EmitLibLifecycleWrappersTdOpt(libPfx, td, true);
}

/** Emit x86-64 standalone C main wrapper for target descriptor td (SysV, Android-x64 tc-r15, Win64). */
export function xaBeX64EmitX64CMainTd(entryFnLbl: unknown, td: unknown, nurseryBytes: unknown): unknown {
  const win64P = ((!(td === null)) ? xaTgtWin64AbiP(td) : null);
  const tcR15P = ((!(td === null)) ? xaTgtTcR15P(td) : null);
  if (al_truthy(win64P)) {
    const pro = xaBeX64Win64SaveXmms(
      6n,
      [
        [12n, 4n, 216n],
        [18n, 15n],
        [18n, 14n],
        [18n, 13n],
        [18n, 12n],
        [18n, 6n],
        [18n, 7n],
        [18n, 5n],
        [18n, 3n],
        [0n, "main"]
      ]
    );
    const a0 = xaAppendFast(
      reverse(pro),
      [
        [1n, 5n, 4n],
        [3n, 4n, 192n, 1n],
        [3n, 4n, 200n, 2n],
        [4n, 7n, 131072n],
        [9n, "rt_pal_mmap_anon_raw"],
        [10n, 0n, 0n],
        [5n, "le", ".Lx64_cmain_fail"],
        [1n, 15n, 0n],
        [3n, 15n, 0n, 15n],
        [9n, "rt_pal_stack_limit_raw"],
        [71n, 504n, 0n],
        [2n, 7n, 4n, 192n],
        [2n, 6n, 4n, 200n],
        [4n, 2n, nurseryBytes],
        [9n, "rt_init_main_tc"],
        [70n, 12n, 70016n],
        [70n, 13n, 70024n],
        [4n, 3n, 7n],
        [4n, 14n, 7n],
        [4n, 11n, 0n],
        [3n, 4n, 0n, 11n],
        [20n, 0n],
        [20n, 0n],
        [9n, "xa_init_program"]
      ]
    );
    const a1 = (
      (stringp(entryFnLbl) && (al_len(entryFnLbl) > 0n))
        ? xaAppendFast(a0, [[9n, "rt_freeze_const_globals"], [9n, entryFnLbl]])
        : xaAppendFast(a0, [[163n, 0n, 0n]])
    );
    const epiOk = reverse(xaBeX64Win64RestoreXmms(6n, null));
    const epiFl = reverse(xaBeX64Win64RestoreXmms(6n, null));
    const a2 = xaAppendFast(
      [
        [1n, 11n, 0n],
        [31n, 11n, 7n],
        [10n, 11n, 0n],
        [5n, "ne", ".Lx64_cmain_zret"],
        [36n, 0n, 3n],
        [7n, ".Lx64_cmain_ret"],
        [0n, ".Lx64_cmain_zret"],
        [163n, 0n, 0n],
        [0n, ".Lx64_cmain_ret"],
        [11n, 4n, 16n]
      ],
      xaAppendFast(
        epiOk,
        xaAppendFast(
          [
            [11n, 4n, 216n],
            [19n, 15n],
            [19n, 14n],
            [19n, 13n],
            [19n, 12n],
            [19n, 6n],
            [19n, 7n],
            [19n, 5n],
            [19n, 3n],
            [21n],
            [0n, ".Lx64_cmain_fail"],
            [4n, 0n, 1n]
          ],
          xaAppendFast(
            epiFl,
            [
              [11n, 4n, 216n],
              [19n, 15n],
              [19n, 14n],
              [19n, 13n],
              [19n, 12n],
              [19n, 6n],
              [19n, 7n],
              [19n, 5n],
              [19n, 3n],
              [21n]
            ]
          )
        )
      )
    );
    return xaAppendFast(a1, a2);
  } else if (al_truthy(tcR15P)) {
    const a0 = [
      [0n, "main"],
      [18n, 3n],
      [18n, 5n],
      [18n, 12n],
      [18n, 13n],
      [18n, 14n],
      [18n, 15n],
      [12n, 4n, 24n],
      [3n, 4n, 0n, 7n],
      [3n, 4n, 8n, 6n],
      [4n, 7n, 131072n],
      [9n, "rt_pal_mmap_anon_raw"],
      [10n, 0n, 0n],
      [5n, "le", ".Lx64_cmain_fail"],
      [1n, 15n, 0n],
      [3n, 15n, 0n, 15n],
      [1n, 0n, 4n],
      [12n, 0n, 6291456n],
      [71n, 504n, 0n],
      [2n, 7n, 4n, 0n],
      [2n, 6n, 4n, 8n],
      [4n, 2n, nurseryBytes],
      [9n, "rt_init_main_tc"],
      [70n, 12n, 70016n],
      [70n, 13n, 70024n],
      [4n, 3n, 7n],
      [4n, 14n, 7n],
      [20n, 0n],
      [1n, 5n, 4n],
      [20n, 0n],
      [9n, "xa_init_program"]
    ];
    const a1 = (
      (stringp(entryFnLbl) && (al_len(entryFnLbl) > 0n))
        ? xaAppendFast(a0, [[9n, "rt_freeze_const_globals"], [9n, entryFnLbl]])
        : xaAppendFast(a0, [[163n, 0n, 0n]])
    );
    const a2 = [
      [1n, 11n, 0n],
      [31n, 11n, 7n],
      [10n, 11n, 0n],
      [5n, "ne", ".Lx64_cmain_zret"],
      [36n, 0n, 3n],
      [7n, ".Lx64_cmain_ret"],
      [0n, ".Lx64_cmain_zret"],
      [163n, 0n, 0n],
      [0n, ".Lx64_cmain_ret"],
      [11n, 4n, 40n],
      [19n, 15n],
      [19n, 14n],
      [19n, 13n],
      [19n, 12n],
      [19n, 5n],
      [19n, 3n],
      [21n],
      [0n, ".Lx64_cmain_fail"],
      [4n, 0n, 1n],
      [11n, 4n, 24n],
      [19n, 15n],
      [19n, 14n],
      [19n, 13n],
      [19n, 12n],
      [19n, 5n],
      [19n, 3n],
      [21n]
    ];
    return xaAppendFast(a1, a2);
  } else {
    return xaBeX64EmitX64CMain(entryFnLbl, nurseryBytes);
  }
}

/** Resolve an Alien function name to its AIR label string using fn-lbl-map (with xfn_ fallback). */
export function xaBeX64ResolveCbLbl(fnName: unknown, fnLblMap: unknown): unknown {
  const s = al_str(fnName);
  const h1 = ((fnLblMap === null) ? null : xaSbGet(s, fnLblMap));
  if ((!(h1 === null))) {
    return head(tail(h1));
  } else {
    const s2 = ("xfn_" + s);
    const h2 = ((fnLblMap === null) ? null : xaSbGet(s2, fnLblMap));
    if ((!(h2 === null))) {
      return head(tail(h2));
    } else {
      return s2;
    }
  }
}

/** Normalize frozen ffi-callback params shaped (name ty) or (name . ty) into (name . ty) pairs for every marshaller. */
export function xaBeX64CbNormParams(params: unknown, acc: unknown): unknown {
  if ((params === null)) {
    return reverse(acc);
  } else {
    const p = head(params);
    return xaBeX64CbNormParams(tail(params), cons((pairp(p) ? cons(head(p), stringToSymbol(xaBeX64ParamFty(p))) : p), acc));
  }
}

/** Emit x86-64 static C-ABI callback trampolines for ffi-callback descriptors ((cb-label alien-fn params ret-ty) ...). */
export function xaBeX64EmitCallbackTrampsLoop(cbs: unknown, tgtDesc: unknown, fnLblMap: unknown, acc: unknown): unknown {
  if ((cbs === null)) {
    return reverse(acc);
  } else {
    const cb = head(cbs);
    const cbLbl = al_str(nth(0n, cb));
    const afn = nth(1n, cb);
    const params = xaBeX64CbNormParams(nth(2n, cb), null);
    const retTy = al_str(nth(3n, cb));
    const flbl = xaBeX64ResolveCbLbl(afn, fnLblMap);
    const decl = [sym("export-c"), cbLbl, afn, params, retTy];
    const tir = xaBeX64EmitExportCTrampLblTd(decl, "", flbl, tgtDesc);
    return xaBeX64EmitCallbackTrampsLoop(tail(cbs), tgtDesc, fnLblMap, xaRevPrepend(tir, acc));
  }
}

/** Emit x86-64 static C-ABI callback trampolines for ffi-callback descriptors. */
export function xaBeX64EmitCallbackTramps(cbs: unknown, tgtDesc: unknown, fnLblMap: unknown): unknown {
  if ((cbs === null)) {
    return null;
  } else {
    return xaBeX64EmitCallbackTrampsLoop(cbs, tgtDesc, fnLblMap, null);
  }
}

/** Opcode of a 16-byte baseline SSE/SSE2 register-register vector binop, or nil when handled by a multi-op helper. */
export function xaBeX64VBinopOpc16(opstr: unknown, ety: unknown): unknown {
  if (al_equal(opstr, "v.add")) {
    if (al_equal(ety, "f64")) {
      return 99n;
    } else if (al_equal(ety, "f32")) {
      return 169n;
    } else if (al_equal(ety, "i32")) {
      return 154n;
    } else if (al_equal(ety, "i64")) {
      return 192n;
    } else if (al_equal(ety, "i8")) {
      return 179n;
    } else {
      return null;
    }
  } else if (al_equal(opstr, "v.sub")) {
    if (al_equal(ety, "f64")) {
      return 194n;
    } else if (al_equal(ety, "f32")) {
      return 198n;
    } else if (al_equal(ety, "i32")) {
      return 199n;
    } else if (al_equal(ety, "i64")) {
      return 193n;
    } else {
      return null;
    }
  } else if (al_equal(opstr, "v.mul")) {
    if (al_equal(ety, "f64")) {
      return 100n;
    } else if (al_equal(ety, "f32")) {
      return 170n;
    } else {
      return null;
    }
  } else if (al_equal(opstr, "v.div")) {
    if (al_equal(ety, "f64")) {
      return 208n;
    } else {
      return null;
    }
  } else if (al_equal(opstr, "v.min")) {
    if (al_equal(ety, "f32")) {
      return 200n;
    } else if (al_equal(ety, "f64")) {
      return 201n;
    } else {
      return null;
    }
  } else if (al_equal(opstr, "v.max")) {
    if (al_equal(ety, "f32")) {
      return 202n;
    } else if (al_equal(ety, "f64")) {
      return 203n;
    } else {
      return null;
    }
  } else if (al_equal(opstr, "v.cmpeq")) {
    if (al_equal(ety, "i8")) {
      return 82n;
    } else {
      return null;
    }
  } else if (al_equal(opstr, "v.cmpgt")) {
    if (al_equal(ety, "i8")) {
      return 181n;
    } else if (al_equal(ety, "i32")) {
      return 204n;
    } else {
      return null;
    }
  } else if (al_equal(opstr, "v.or")) {
    return 83n;
  } else if (al_equal(opstr, "v.and")) {
    return 195n;
  } else if (al_equal(opstr, "v.xor")) {
    return 168n;
  } else {
    return null;
  }
}

/**
 * Register-resident `v.sqrt` of a `(vec f64 2)` or `(vec f64 4)`: one `sqrtpd dst, src` (16 bytes) or AVX `vsqrtpd
 * ymm_dst, ymm_src` (32 bytes, MIR 214), whose destination is write-only, so every register pair (aliased or not) is
 * exact; nil when either side is spilled.
 */
export function xaBeX64VFastSqrt(srcOp: unknown, d0Xloc: unknown, d0Ty: unknown, locMap: unknown, vmap: unknown, fr: unknown, st: unknown): unknown {
  const dx = xaBeX64OpXmmId(d0Xloc);
  const sx = xaBeX64VOpXid(srcOp, locMap, vmap, fr);
  const tb = xaBeX64VBytes(d0Ty);
  if (((dx < 0n) || (sx < 0n))) {
    return null;
  } else if ((tb === 16n)) {
    return xaBeX64Emit([209n, dx, sx], st);
  } else if (((tb === 32n) && al_equal(nth(0n, xaBeX64VecInfo(d0Ty)), "f64"))) {
    return xaBeX64Emit([214n, dx, sx], st);
  } else {
    return null;
  }
}

/**
 * Memory-staged `v.sqrt` of a `(vec f64 2)` in any location: the source loads all 128 bits into the destination
 * register (a spilled destination borrows a saved XMM temporary), `sqrtpd` runs in place and the result is stored.
 */
export function xaBeX64EmitVSqrtMem(d0Xloc: unknown, srcOp: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const dx = xaBeX64OpXmmId(d0Xloc);
  const tx = ((dx >= 0n) ? dx : xaBeX64PickXmmTemp(fr, null));
  const tmp0 = xaBeX64FrTmp0(fr);
  const s0 = ((dx < 0n) ? xaBeX64EmitXmmTmpSaveOp(fr, 98n, tmp0, tx, st) : st);
  const s1 = (() => {
    const __th_1 = s0;
    const __th_2 = xaBeX64LoadOpXmm(srcOp, tx, locMap, vmap, fr, dataMap, __th_1);
    const __th_3 = xaBeX64Emit([209n, tx, tx], __th_2);
    return xaBeX64StoreXmm(d0Xloc, tx, fr, __th_3);
  })();
  if ((dx < 0n)) {
    return xaBeX64EmitXmmTmpRestOp(fr, 97n, tx, tmp0, s1);
  } else {
    return s1;
  }
}

/**
 * Address form of `base + off + disp` for a register-resident v.load / v.store from the base and offset GPR ids `bg`
 * / `og` (-1 outside the general registers), whether the base is a variable (`b-var`), the offset's operand tag
 * `otag`, the immediate offset with the tail displacement folded in (`oimm`, nil unless `otag` is 'imm-i) and that
 * displacement `d0`: 'imm (GPR base + disp) or 'imm-r11 (spilled base loaded into r11), 'sib or 'sib-swap (GPR base and
 * index, swapped for an rsp index), 'b11 or 'b11-swap (spilled base in r11 beside a GPR index), 'o11 (spilled offset in
 * r11 as the index), or nil when no form applies. The emitter (xa-be-x64-v-mem-addr) and the AVX2 dual-width check
 * (xa-be-x64-wide-unlowered-p) share this decision, so they cannot disagree.
 */
export function xaBeX64VMemForm(bg: bigint, og: bigint, bVar: unknown, otag: unknown, oimm: unknown, d0: unknown): unknown {
  if ((!(oimm === null))) {
    if ((!al_truthy(xaBeX64I32Fits(oimm)))) {
      return null;
    } else if ((bg >= 0n)) {
      return sym("imm");
    } else if (al_truthy(bVar)) {
      return sym("imm-r11");
    } else {
      return null;
    }
  } else if ((!(al_eq(otag, sym("var")) && al_truthy(xaBeX64I32Fits(d0))))) {
    return null;
  } else if (((bg >= 0n) && (og >= 0n))) {
    if ((!(og === 4n))) {
      return sym("sib");
    } else if ((!(bg === 4n))) {
      return sym("sib-swap");
    } else {
      return null;
    }
  } else if (((og >= 0n) && al_truthy(bVar))) {
    if ((og === 4n)) {
      return sym("b11-swap");
    } else {
      return sym("b11");
    }
  } else if ((bg >= 0n)) {
    return sym("o11");
  } else {
    return null;
  }
}

/**
 * Address `base + off + disp` of a register-resident v.load / v.store (`ext`: nil or the `((imm-i disp))` tail
 * xa-be-x64-vsib-fold-fn appends) as `(list base idx disp sc st)` in the form xa-be-x64-v-mem-form picks: an immediate
 * offset folds into disp (idx -1, a base+disp access), a GPR offset is the SIB index (an rsp index trades places with
 * the base), and one spilled base or offset loads into scratch r11 first. nil when neither form applies (the
 * memory-staged lowering takes over).
 */
export function xaBeX64VMemAddr(opBase: unknown, opOff: unknown, ext: unknown, locMap: unknown, vmap: unknown, fr: unknown, st: unknown): unknown {
  const d0 = xaBeX64VExtDisp(ext);
  const bg = xaBeX64SelOpGpr(opBase, locMap, vmap, fr);
  const og = xaBeX64SelOpGpr(opOff, locMap, vmap, fr);
  const oimm = (al_eq(xaAirVOpTag(opOff), sym("imm-i")) ? (d0 + xaAirVOpArg1(opOff)) : null);
  const form = xaBeX64VMemForm(bg, og, al_eq(xaAirVOpTag(opBase), sym("var")), xaAirVOpTag(opOff), oimm, d0);
  if ((form === null)) {
    return null;
  } else if (al_eq(form, sym("imm"))) {
    return [bg, -1n, oimm, 0n, st];
  } else if (al_eq(form, sym("imm-r11"))) {
    return [11n, -1n, oimm, 0n, xaBeX64LoadOpGpr(opBase, 11n, locMap, vmap, fr, null, null, st)];
  } else if (al_eq(form, sym("sib"))) {
    return [bg, og, d0, 0n, st];
  } else if (al_eq(form, sym("sib-swap"))) {
    return [og, bg, d0, 0n, st];
  } else if (al_eq(form, sym("b11"))) {
    return [11n, og, d0, 0n, xaBeX64LoadOpGpr(opBase, 11n, locMap, vmap, fr, null, null, st)];
  } else if (al_eq(form, sym("b11-swap"))) {
    return [og, 11n, d0, 0n, xaBeX64LoadOpGpr(opBase, 11n, locMap, vmap, fr, null, null, st)];
  } else {
    return [bg, 11n, d0, 0n, xaBeX64LoadOpGpr(opOff, 11n, locMap, vmap, fr, null, null, st)];
  }
}

/**
 * GPR id of operand `op` under an allocation (`vmap`: AIR name -> vreg id, `loc-map`: vreg id -> location), -1 for a
 * constant or a value outside the general registers: xa-be-x64-sel-op-gpr before the frame exists.
 */
export function xaBeX64RaOpGpr(op: unknown, vmap: unknown, locMap: unknown): unknown {
  if (al_eq(xaAirVOpTag(op), sym("var"))) {
    const vid = xaAirRaVmapGet(vmap, xaAirVOpArg1(op));
    const loc = ((vid === null) ? null : (locMap.get(vid) ?? null));
    if (stringp(loc)) {
      return xaBeX64GprId(loc);
    } else {
      return -1n;
    }
  } else {
    return -1n;
  }
}

/**
 * XMM id of operand `op` under an allocation (as xa-be-x64-ra-op-gpr): -1 for a constant or a value placed outside
 * the vector registers, -2 for a variable with no location at all.
 */
export function xaBeX64RaOpXmm(op: unknown, vmap: unknown, locMap: unknown): unknown {
  if (al_eq(xaAirVOpTag(op), sym("var"))) {
    const vid = xaAirRaVmapGet(vmap, xaAirVOpArg1(op));
    const loc = ((vid === null) ? null : (locMap.get(vid) ?? null));
    if ((loc === null)) {
      return -2n;
    } else if (stringp(loc)) {
      return xaBeX64XmmId(loc);
    } else {
      return -1n;
    }
  } else {
    return -1n;
  }
}

/**
 * True when 256-bit instruction `ins` of AIR-L function data `valtbl` has no register-resident lowering under the
 * allocation (`vmap`, `loc-map`), mirroring the fast path's failure tests (xa-be-x64-emit-v-fast): a vector operand or
 * result outside the vector registers, a v.load / v.store without an address form (xa-be-x64-v-mem-form: both its
 * base and its variable offset outside the general registers, say), an add / sub / mul / div / xor / or without a VEX
 * form for its lane type, a broadcast without a register-resident form (xa-be-x64-wide-bcast-bad-p), or any other
 * 256-bit op (none occurs in a dual-width arm, so it fails safe). Non-256-bit instructions are never reported.
 */
export function xaBeX64WideInstBadP(ins: unknown, valtbl: unknown, vmap: unknown, locMap: unknown): unknown {
  const opstr = al_str(xaAirInstOp(ins));
  const args = xaAirInstArgs(ins);
  const ds = xaAirInstDsts(ins);
  const d0Ty = (pairp(ds) ? xaAirVDstType(head(ds)) : null);
  const hasTy = (pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-type")));
  const rem = (al_truthy(hasTy) ? tail(args) : args);
  if ((!((al_len(opstr) > 2n) && (al_at(opstr, 0n) === 118n) && (al_at(opstr, 1n) === 46n)))) {
    return null;
  } else if ((!(al_truthy(xaBeX64VWideInstP(opstr, args, d0Ty, valtbl))))) {
    return null;
  } else if ((al_equal(opstr, "v.extract") &&
    pairp(d0Ty) &&
    al_eq(head(d0Ty), sym("vec")) &&
    (xaBeX64VBytes(d0Ty) === 16n))) {
    const k = ((pairp(rem) && pairp(tail(rem))) ? xaAirVOpArg1(nth(1n, rem)) : -1n);
    return (
      al_bool((!pairp(rem))) ||
      (
        al_bool((xaBeX64RaOpXmm(head(rem), vmap, locMap) < 0n)) ||
        al_bool((!(al_equal(k, 0n) || al_equal(k, 1n))))
      )
    );
  } else if (al_equal(opstr, "v.movemask")) {
    return (
      (!pairp(rem))
        ? true
        : (
          (xaBeX64RaOpXmm(head(rem), vmap, locMap) < 0n)
            ? true
            : (() => {
              const ety = nth(0n, xaBeX64VecInfo(xaAirVOpType(head(rem), valtbl)));
              return al_bool((!(al_equal(ety, "i8") || al_equal(ety, "i32") || al_equal(ety, "f64"))));
            })()
        )
    );
  } else if ((pairp(ds) && (xaBeX64RaOpXmm([sym("var"), xaAirVDstName(head(ds))], vmap, locMap) === -1n))) {
    return true;
  } else if (al_equal(opstr, "v.load")) {
    return xaBeX64WideMemBadP(rem, tail(tail(rem)), vmap, locMap);
  } else if (al_equal(opstr, "v.store")) {
    return (
      (!pairp(tail(tail(rem))))
        ? true
        : (
          (xaBeX64RaOpXmm(nth(2n, rem), vmap, locMap) < 0n)
            ? true
            : xaBeX64WideMemBadP(rem, tail(tail(tail(rem))), vmap, locMap)
        )
    );
  } else if ((al_equal(opstr, "v.add") ||
    al_equal(opstr, "v.sub") ||
    al_equal(opstr, "v.mul") ||
    al_equal(opstr, "v.div") ||
    al_equal(opstr, "v.cmpeq") ||
    al_equal(opstr, "v.cmpgt") ||
    al_equal(opstr, "v.xor") ||
    al_equal(opstr, "v.or"))) {
    return (
      al_bool((!pairp(tail(args)))) ||
      (
        al_bool((xaBeX64RaOpXmm(nth(0n, args), vmap, locMap) < 0n)) ||
        (
          al_bool((xaBeX64RaOpXmm(nth(1n, args), vmap, locMap) < 0n)) ||
          al_bool((xaBeX64VBinopOpc(opstr, nth(0n, xaBeX64VecInfo(d0Ty)), 32n) === null))
        )
      )
    );
  } else if (al_equal(opstr, "v.fma")) {
    return (
      al_bool((!pairp(tail(tail(args))))) ||
      (
        al_bool((xaBeX64RaOpXmm(nth(0n, args), vmap, locMap) < 0n)) ||
        (
          al_bool((xaBeX64RaOpXmm(nth(1n, args), vmap, locMap) < 0n)) ||
          (
            al_bool((xaBeX64RaOpXmm(nth(2n, args), vmap, locMap) < 0n)) ||
            al_bool((!(al_equal(nth(0n, xaBeX64VecInfo(d0Ty)), "f64") ||
              al_equal(nth(0n, xaBeX64VecInfo(d0Ty)), "f32"))))
          )
        )
      )
    );
  } else if (al_equal(opstr, "v.sqrt")) {
    return (al_bool((!pairp(rem))) || al_bool((xaBeX64RaOpXmm(head(rem), vmap, locMap) < 0n)));
  } else if (al_equal(opstr, "v.pack")) {
    return (
      al_bool((!pairp(tail(rem)))) ||
      (
        al_bool((xaBeX64RaOpXmm(nth(0n, rem), vmap, locMap) < 0n)) ||
        al_bool((xaBeX64RaOpXmm(nth(1n, rem), vmap, locMap) < 0n))
      )
    );
  } else if (al_equal(opstr, "v.extract")) {
    return (al_bool((!pairp(rem))) || al_bool((xaBeX64RaOpXmm(head(rem), vmap, locMap) < 0n)));
  } else if (al_equal(opstr, "v.broadcast")) {
    return xaBeX64WideBcastBadP(rem, d0Ty, vmap, locMap);
  } else {
    return true;
  }
}

/**
 * True when a 256-bit `v.broadcast` of the scalar operand `(car rem)` into `d0-ty` has no register-resident lowering
 * under the allocation, mirroring the 32-byte cases of xa-be-x64-v-fast-broadcast: a zero splat always lowers, an
 * `f64` lane takes a variable (in a register or a slot) or a literal, an `f32` lane a variable, an `i32` / `i64` lane a
 * variable or an integer literal (through r11 when not in a general register), and an `i8` lane only a scalar held in a
 * general register.
 */
export function xaBeX64WideBcastBadP(rem: unknown, d0Ty: unknown, vmap: unknown, locMap: unknown): unknown {
  if ((!pairp(rem))) {
    return true;
  } else {
    const src = head(rem);
    const tag = xaAirVOpTag(src);
    const ety = nth(0n, xaBeX64VecInfo(d0Ty));
    if (((al_eq(tag, sym("imm-i")) && al_equal(xaAirVOpArg1(src), 0n)) ||
      (al_eq(tag, sym("imm-f")) && al_equal(xaAirVOpArg1(src), "0.0")))) {
      return null;
    } else if (al_equal(ety, "f64")) {
      return al_bool((!(al_eq(tag, sym("var")) || al_eq(tag, sym("imm-f")))));
    } else if (al_equal(ety, "f32")) {
      return al_bool((!(al_eq(tag, sym("var")))));
    } else if ((al_equal(ety, "i32") || al_equal(ety, "i64"))) {
      return al_bool((!(al_eq(tag, sym("var")) || al_eq(tag, sym("imm-i")))));
    } else if (al_equal(ety, "i8")) {
      return al_bool((xaBeX64RaOpGpr(src, vmap, locMap) < 0n));
    } else {
      return true;
    }
  }
}

/**
 * True when the base and offset `rem` (then tail `ext`) of a 256-bit v.load / v.store have no address form
 * (xa-be-x64-v-mem-form) under the allocation.
 */
export function xaBeX64WideMemBadP(rem: unknown, ext: unknown, vmap: unknown, locMap: unknown): unknown {
  if ((!(pairp(rem) && pairp(tail(rem))))) {
    return true;
  } else {
    const ob = nth(0n, rem);
    const oo = nth(1n, rem);
    const d0 = xaBeX64VExtDisp(ext);
    const oimm = (al_eq(xaAirVOpTag(oo), sym("imm-i")) ? (d0 + xaAirVOpArg1(oo)) : null);
    return al_bool((xaBeX64VMemForm(xaBeX64RaOpGpr(ob, vmap, locMap), xaBeX64RaOpGpr(oo, vmap, locMap), al_eq(xaAirVOpTag(ob), sym("var")), xaAirVOpTag(oo), oimm, d0) === null));
  }
}

/**
 * True when some 256-bit value of AIR-L function `air-fn` (a block parameter included, which moves on edges as a
 * "ymmN" register) is placed outside the vector registers, or some 256-bit instruction has no register-resident
 * lowering (xa-be-x64-wide-inst-bad-p), under the allocation (`vmap`, `loc-map`): a dual-width AVX2 function must then
 * drop its 256-bit arms (xa-be-x64-ra-remat-ipra) instead of failing to compile.
 */
export function xaBeX64WideUnloweredP(airFn: unknown, vmap: unknown, locMap: unknown): unknown {
  const blocks = xaAirFnBlocks(airFn);
  const valtbl = xaAirFnValtbl(airFn);
  return al_or(
    xaBeX64WideSpillLoop(((valtbl === null) ? null : mapKeys(valtbl)), valtbl, vmap, locMap),
    () => xaBeX64WideUnloweredBlks(blocks, 0n, al_len(blocks), valtbl, vmap, locMap)
  );
}

/** True when a 256-bit value among the names `ns` has a location outside the vector registers. */
export function xaBeX64WideSpillLoop(ns: unknown, valtbl: unknown, vmap: unknown, locMap: unknown): unknown {
  if ((ns === null)) {
    return null;
  } else if ((al_truthy(xaBeX64WideTyP(xaAirVValType(head(ns), valtbl))) &&
    (xaBeX64RaOpXmm([sym("var"), head(ns)], vmap, locMap) === -1n))) {
    return true;
  } else {
    return xaBeX64WideSpillLoop(tail(ns), valtbl, vmap, locMap);
  }
}

/** Scan of xa-be-x64-wide-unlowered-p over blocks b..nb-1. */
export function xaBeX64WideUnloweredBlks(blocks: unknown, b: bigint, nb: bigint, valtbl: unknown, vmap: unknown, locMap: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else if (al_truthy(xaBeX64WideUnloweredInsts(xaAirBlkInsts(al_vec_ref(blocks, b)), 0n, valtbl, vmap, locMap))) {
    return true;
  } else {
    return xaBeX64WideUnloweredBlks(blocks, al_wrap((b + 1n)), nb, valtbl, vmap, locMap);
  }
}

/** Scan of xa-be-x64-wide-unlowered-p over the instructions i.. of one block. */
export function xaBeX64WideUnloweredInsts(insts: unknown, i: bigint, valtbl: unknown, vmap: unknown, locMap: unknown): unknown {
  if ((i >= al_len(insts))) {
    return null;
  } else if (al_truthy(xaBeX64WideInstBadP(al_vec_ref(insts, i), valtbl, vmap, locMap))) {
    return true;
  } else {
    return xaBeX64WideUnloweredInsts(insts, al_wrap((i + 1n)), valtbl, vmap, locMap);
  }
}

/**
 * SIB vector move kind (xa-enc-vsib-raw) of a `tb`-byte vector with float lanes `fl`: 0 movupd, 1 movdqu, 2 vmovupd,
 * 3 vmovdqu.
 */
export function xaBeX64VKind(tb: unknown, fl: unknown): unknown {
  return al_wrap((((tb === 32n) ? 2n : 0n) + (al_truthy(fl) ? 0n : 1n)));
}

/** Displacement of a folded vector address tail (nil or `((imm-i disp))`, see xa-be-x64-vsib-fold-fn), else 0. */
export function xaBeX64VExtDisp(ext: unknown): unknown {
  if (pairp(ext)) {
    return xaAirVOpArg1(head(ext));
  } else {
    return 0n;
  }
}

/**
 * Emit a vector move of XMM/YMM register `x` for address `ad` (xa-be-x64-v-mem-addr): the base+disp opcode `opc`, or
 * the SIB form of kind `k` (210 load, or 211 store when `st-p`; xa-enc-vsib-raw). nil when there is no address.
 */
export function xaBeX64VMemEmit(ad: unknown, opc: unknown, x: unknown, k: unknown, stP: unknown): unknown {
  if ((ad === null)) {
    return null;
  } else if ((nth(1n, ad) < 0n)) {
    return xaBeX64Emit(
      (al_truthy(stP) ? [opc, nth(0n, ad), nth(2n, ad), x] : [opc, x, nth(0n, ad), nth(2n, ad)]),
      nth(4n, ad)
    );
  } else if (al_truthy(stP)) {
    return xaBeX64Emit([211n, nth(0n, ad), nth(1n, ad), x, nth(2n, ad), nth(3n, ad), k], nth(4n, ad));
  } else {
    return xaBeX64Emit([210n, x, nth(0n, ad), nth(1n, ad), nth(2n, ad), nth(3n, ad), k], nth(4n, ad));
  }
}

/**
 * Resolve a register-resident SIMD address (xa-be-x64-v-mem-addr) to `(list base-reg disp st)` for an op with only a
 * base+disp memory form (the widening loads): a SIB address is first summed into scratch r11 with one lea.
 */
export function xaBeX64VAddr(opBase: unknown, opOff: unknown, ext: unknown, locMap: unknown, vmap: unknown, fr: unknown, st: unknown): unknown {
  const ad = xaBeX64VMemAddr(opBase, opOff, ext, locMap, vmap, fr, st);
  if ((ad === null)) {
    return null;
  } else if ((nth(1n, ad) < 0n)) {
    return [nth(0n, ad), nth(2n, ad), nth(4n, ad)];
  } else {
    return [11n, 0n, xaBeX64Emit([148n, 11n, nth(0n, ad), nth(1n, ad), nth(3n, ad), nth(2n, ad)], nth(4n, ad))];
  }
}

/**
 * Baseline SSE2 4-wide `i32` multiply (pmuludq + pshufd + punpckldq, zero SSE4.1): dx = ax * bx (mod 2^32).
 * Uses `dx` as the second working register when `dx` aliases neither input, so only `xmm15` (free scratch) is needed.
 */
export function xaBeX64VFastI32Mul(dx: unknown, ax: unknown, bx: unknown, fr: unknown, st: unknown): unknown {
  const reuseDx = (al_bool((!(dx === ax))) && al_bool((!(dx === bx))));
  const t0 = xaBeX64PickXmmTemp(fr, [dx, ax, bx]);
  const t1 = (al_truthy(reuseDx) ? dx : xaBeX64PickXmmTemp(fr, [dx, ax, bx, t0]));
  const tmp0 = xaBeX64FrTmp0(fr);
  const tmp1 = xaBeX64FrTmp1(fr);
  const s0 = xaBeX64EmitXmmTmpSave(fr, 5n, tmp0, t0, st);
  const s1 = (al_truthy(reuseDx) ? s0 : xaBeX64EmitXmmTmpSave(fr, 5n, tmp1, t1, s0));
  const s2 = (() => {
    const __th_1 = s1;
    const __th_2 = xaBeX64Emit([155n, t0, ax, 245n], __th_1);
    const __th_3 = xaBeX64Emit([155n, t1, bx, 245n], __th_2);
    const __th_4 = xaBeX64Emit([205n, t0, t1], __th_3);
    const __th_5 = xaBeX64Emit([152n, t1, ax], __th_4);
    const __th_6 = xaBeX64Emit([205n, t1, bx], __th_5);
    const __th_7 = xaBeX64Emit([155n, t1, t1, 8n], __th_6);
    const __th_8 = xaBeX64Emit([155n, t0, t0, 8n], __th_7);
    return xaBeX64Emit([206n, t1, t0], __th_8);
  })();
  const s3 = (
    al_truthy(reuseDx)
      ? s2
      : (() => {
        const __th_1 = s2;
        const __th_2 = xaBeX64Emit([152n, dx, t1], __th_1);
        return xaBeX64EmitXmmTmpRest(fr, t1, 5n, tmp1, __th_2);
      })()
  );
  return xaBeX64EmitXmmTmpRest(fr, t0, 5n, tmp0, s3);
}

/**
 * Baseline SSE2 4-wide signed `i32` min (`min-p = t`) or max (`min-p = nil`) via pcmpgtd + pxor + pand (zero SSE4.1).
 * Commutes operands when `dx == bx` so only a single scratch register (`xmm15`, free) is needed with zero spills.
 */
export function xaBeX64VFastI32Minmax(minP: unknown, dx: unknown, ax: unknown, bx: unknown, fr: unknown, st: unknown): unknown {
  if ((ax === bx)) {
    if ((dx === ax)) {
      return st;
    } else {
      return xaBeX64Emit([152n, dx, ax], st);
    }
  } else {
    const a = ((dx === bx) ? bx : ax);
    const b = ((dx === bx) ? ax : bx);
    const t0 = xaBeX64PickXmmTemp(fr, [dx, a, b]);
    const tmp0 = xaBeX64FrTmp0(fr);
    const s0 = xaBeX64EmitXmmTmpSave(fr, 5n, tmp0, t0, st);
    const s1 = (
      al_truthy(minP)
        ? (() => {
          const __th_1 = s0;
          const __th_2 = xaBeX64Emit([152n, t0, b], __th_1);
          return xaBeX64Emit([204n, t0, a], __th_2);
        })()
        : (() => {
          const __th_1 = s0;
          const __th_2 = xaBeX64Emit([152n, t0, a], __th_1);
          return xaBeX64Emit([204n, t0, b], __th_2);
        })()
    );
    const s2 = ((dx === a) ? s1 : xaBeX64Emit([152n, dx, a], s1));
    const s3 = (() => {
      const __th_1 = s2;
      const __th_2 = xaBeX64Emit([168n, dx, b], __th_1);
      const __th_3 = xaBeX64Emit([195n, dx, t0], __th_2);
      return xaBeX64Emit([168n, dx, b], __th_3);
    })();
    return xaBeX64EmitXmmTmpRest(fr, t0, 5n, tmp0, s3);
  }
}

/** Register-resident 16-byte `v.broadcast` for i8, i32, i64, f32, and f64 using baseline SSE2 instructions. */
export function xaBeX64VFastBroadcast16(ety: unknown, srcOp: unknown, dx: unknown, locMap: unknown, vmap: unknown, fr: unknown, st: unknown): unknown {
  const tag = xaAirVOpTag(srcOp);
  if (al_equal(ety, "i8")) {
    const sg = xaBeX64SelOpGpr(srcOp, locMap, vmap, fr);
    if ((sg < 0n)) {
      return null;
    } else {
      const __th_1 = st;
      const __th_2 = xaBeX64Emit([1n, 11n, sg], __th_1);
      const __th_3 = xaBeX64Emit([31n, 11n, 255n], __th_2);
      const __th_4 = xaBeX64Emit([77n, 11n, 11n, 16843009n], __th_3);
      const __th_5 = xaBeX64Emit([79n, dx, 11n], __th_4);
      return xaBeX64Emit([155n, dx, dx, 0n], __th_5);
    }
  } else if ((al_equal(ety, "i32") || al_equal(ety, "i64"))) {
    const sg = xaBeX64SelOpGpr(srcOp, locMap, vmap, fr);
    const shuf = (al_equal(ety, "i32") ? 0n : 68n);
    if ((sg >= 0n)) {
      const __th_1 = st;
      const __th_2 = xaBeX64Emit([79n, dx, sg], __th_1);
      return xaBeX64Emit([155n, dx, dx, shuf], __th_2);
    } else if ((al_eq(tag, sym("var")) || al_eq(tag, sym("imm-i")))) {
      const __th_1 = st;
      const __th_2 = xaBeX64LoadOpGpr(srcOp, 11n, locMap, vmap, fr, null, null, __th_1);
      const __th_3 = xaBeX64Emit([79n, dx, 11n], __th_2);
      return xaBeX64Emit([155n, dx, dx, shuf], __th_3);
    } else {
      return null;
    }
  } else if (al_equal(ety, "f64")) {
    const sx = xaBeX64VOpXid(srcOp, locMap, vmap, fr);
    if ((sx >= 0n)) {
      if ((sx === dx)) {
        return xaBeX64Emit([101n, dx, dx], st);
      } else {
        const __th_1 = st;
        const __th_2 = xaBeX64Emit([152n, dx, sx], __th_1);
        return xaBeX64Emit([101n, dx, dx], __th_2);
      }
    } else if (al_eq(tag, sym("var"))) {
      const __th_1 = st;
      const __th_2 = xaBeX64LoadOpXmm(srcOp, dx, locMap, vmap, fr, null, __th_1);
      return xaBeX64Emit([101n, dx, dx], __th_2);
    } else {
      return null;
    }
  } else if (al_equal(ety, "f32")) {
    const sx = xaBeX64VOpXid(srcOp, locMap, vmap, fr);
    if ((sx >= 0n)) {
      return xaBeX64Emit([155n, dx, sx, 0n], st);
    } else if (al_eq(tag, sym("var"))) {
      const __th_1 = st;
      const __th_2 = xaBeX64LoadOpXmmTyped(srcOp, "f32", dx, locMap, vmap, fr, null, __th_1);
      return xaBeX64Emit([155n, dx, dx, 0n], __th_2);
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/**
 * Scalar lane emulation step for `v.min`/`v.max` on integer lanes (`rax`, `r11`) when a vector is spilled, 64-bit or
 * narrower than 16 bytes: i8 / i16 / i32 lanes arrive zero-extended, so both are sign-extended first and the compare
 * is signed like NEON `smin`/`smax`, wasm `min_s`/`max_s` and alien-air-eval.
 */
export function xaBeX64SimdIntMinmax(opstr: unknown, ety: unknown, st: unknown): unknown {
  const w = (al_equal(ety, "i8") ? 8n : (al_equal(ety, "i16") ? 16n : (al_equal(ety, "i32") ? 32n : 0n)));
  const s0 = (
    (w > 0n)
      ? (() => {
        const __th_1 = st;
        const __th_2 = xaBeX64Emit([145n, w, 0n, 0n], __th_1);
        return xaBeX64Emit([145n, w, 11n, 11n], __th_2);
      })()
      : st
  );
  const cc = (al_equal(opstr, "v.min") ? "g" : "l");
  const __th_1 = s0;
  const __th_2 = xaBeX64Emit([22n, 0n, 11n], __th_1);
  return xaBeX64Emit([76n, cc, 0n, 11n], __th_2);
}

/**
 * SSE opcode of one emulated f32 (`addss`, `mulss`, or packed `subps`/`minps`/`maxps`, exact on a `movss`-loaded lane
 * whose upper lanes are zero) or f64 (`addsd`/`subsd`/`mulsd`/`minsd`/`maxsd`) lane of `v.add`/`v.sub`/`v.mul`/
 * `v.min`/`v.max`, or nil.
 */
export function xaBeX64SimdFltLaneOpc(opstr: unknown, ety: unknown): unknown {
  const k = (al_equal(opstr, "v.add") ? 0n : (al_equal(opstr, "v.sub") ? 1n : (al_equal(opstr, "v.mul") ? 2n : (al_equal(opstr, "v.min") ? 3n : (al_equal(opstr, "v.max") ? 4n : -1n)))));
  if ((k < 0n)) {
    return null;
  } else if (al_equal(ety, "f32")) {
    return nth(k, [118n, 198n, 119n, 200n, 202n]);
  } else if (al_equal(ety, "f64")) {
    return nth(k, [86n, 87n, 88n, 184n, 185n]);
  } else {
    return null;
  }
}

/**
 * One emulated f32/f64 lane `a op b` (opcode `opc`, operand order kept so NaN payloads and min/max selection match the
 * native packed op): loads lane a at [rbp + d-a] into `tx` and lane b at [rbp + d-b] into `t2`, stores the result to d-a.
 */
export function xaBeX64SimdFltLaneBinop(opc: unknown, ety: unknown, dA: unknown, dB: unknown, tx: unknown, t2: unknown, st: unknown): unknown {
  const f32P = al_equal(ety, "f32");
  const __th_1 = st;
  const __th_2 = xaBeX64Emit([(al_truthy(f32P) ? 114n : 95n), tx, 5n, dA], __th_1);
  const __th_3 = xaBeX64Emit([(al_truthy(f32P) ? 114n : 95n), t2, 5n, dB], __th_2);
  const __th_4 = xaBeX64Emit([opc, tx, t2], __th_3);
  return xaBeX64Emit([(al_truthy(f32P) ? 115n : 96n), 5n, dA, tx], __th_4);
}

/** Zero-alloc pre-check: true iff `insts[i..n)` contains any `v.load` or `v.store` instruction. */
// local
function xaBeX64VsfInstsVmemP(insts: readonly unknown[], i: bigint, n: bigint): boolean {
  if ((i >= n)) {
    return null;
  } else {
    const op0 = xaAirInstOp(al_vec_ref(insts, i));
    const op = (stringp(op0) ? op0 : al_str(op0));
    if (((al_len(op) >= 6n) &&
      (al_at(op, 0n) === 118n) &&
      (al_equal(op, "v.load") || al_equal(op, "v.store")))) {
      return true;
    } else {
      return xaBeX64VsfInstsVmemP(insts, al_wrap((i + 1n)), n);
    }
  }
}

/** Zero-alloc pre-check across `blocks[b..nb)`: skips use-count map and pick passes on non-SIMD functions. */
// local
function xaBeX64VsfHasVmemP(blocks: readonly unknown[], b: bigint, nb: bigint): boolean {
  if ((b >= nb)) {
    return null;
  } else if (al_truthy((() => {
    const is = xaAirBlkInsts(al_vec_ref(blocks, b));
    return xaBeX64VsfInstsVmemP(is, 0n, al_len(is));
  })())) {
    return true;
  } else {
    return xaBeX64VsfHasVmemP(blocks, al_wrap((b + 1n)), nb);
  }
}

/**
 * Fold every `o = l.add x (i c)` (either operand order) or `o = l.sub x (i c)`, with o and x i64, into the v.load /
 * v.store ops that take o as their byte offset when those are all of o's uses and sit in o's block: each then reads
 * `[base + x + c]` (operands `base x (i c)`, a store's value before the tail; xa-be-x64-v-mem-addr) and o's add is
 * gone. x is a raw word, never a GC root, and its live range only grows over o's, which disappears, so register
 * pressure never rises. Runs right before MIR construction; the rebuilt value table keeps later def positions exact.
 */
export function xaBeX64VsibFoldFn(fn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = xaAirVNblks(blocks);
  if (((nb === 0n) || (!(al_truthy(xaBeX64VsfHasVmemP(blocks, 0n, nb)))))) {
    return fn;
  } else {
    const nbs = xaBeX64VsfBlks(blocks, 0n, nb, xaAirFnValtbl(fn), xaBeX64CountFnUses(blocks, nb, null, 0n), null, null);
    if ((nbs === null)) {
      return fn;
    } else {
      return xaAirOptRebuildFnBi(fn, nbs, xaAirFnBlkidx(fn));
    }
  }
}

/** Blocks `blocks[b..)` with their vector addresses folded onto `acc`; nil when no block changed. */
export function xaBeX64VsfBlks(blocks: unknown, b: unknown, nb: unknown, valtbl: unknown, ucm: unknown, acc: unknown, chg: unknown): unknown {
  if ((b >= nb)) {
    if (al_truthy(chg)) {
      return xaAirListToVec(reverse(acc));
    } else {
      return null;
    }
  } else {
    const blk = xaAirVBlkAt(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const n = xaAirVNinsts(insts);
    const fm = xaBeX64VsfPick(insts, 0n, n, valtbl, ucm, new Map(), new Map());
    const ni = ((al_len(fm) === 0n) ? null : xaAirListToVec(xaBeX64VsfInsts(insts, 0n, n, fm, null)));
    return xaBeX64VsfBlks(blocks, al_wrap((b + 1n)), nb, valtbl, ucm, cons(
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
 * Fold candidate of `ins` as `(o x . c)`: `o = l.add x (i c)` (either order) or `o = l.sub x (i c)` (c negated)
 * with o and x i64 and c within i32; nil for anything else.
 */
export function xaBeX64VsfCand(ins: unknown, valtbl: unknown): unknown {
  const op = al_str(xaAirInstOp(ins));
  const dsts = xaAirInstDsts(ins);
  const a = xaAirInstArgs(ins);
  if ((!((al_equal(op, "l.add") || al_equal(op, "l.sub")) &&
    pairp(dsts) &&
    (tail(dsts) === null) &&
    al_equal(al_str(xaAirVDstType(head(dsts))), "i64") &&
    pairp(a) &&
    pairp(tail(a)) &&
    (tail(tail(a)) === null)))) {
    return null;
  } else {
    const swap = (al_equal(op, "l.add") && al_eq(xaAirVOpTag(head(a)), sym("imm-i")));
    const xo = (al_truthy(swap) ? nth(1n, a) : head(a));
    const co = (al_truthy(swap) ? head(a) : nth(1n, a));
    const c = (al_eq(xaAirVOpTag(co), sym("imm-i")) ? xaAirVOpArg1(co) : null);
    const d = ((!numberp(c)) ? null : (al_equal(op, "l.sub") ? (0n - c) : c));
    if (((!(d === null)) &&
      al_eq(xaAirVOpTag(xo), sym("var")) &&
      al_truthy(xaBeX64I32Fits(d)) &&
      al_equal(al_str(xaAirVValType(xaAirVOpArg1(xo), valtbl)), "i64"))) {
      return cons(xaAirVDstName(head(dsts)), cons(xaAirVOpArg1(xo), d));
    } else {
      return null;
    }
  }
}

/**
 * The offset variable of a v.load `((type T)) base off` or v.store `((type T)) base off val` with no folded
 * displacement yet, or nil.
 */
export function xaBeX64VsfOffVar(ins: unknown): unknown {
  const op = al_str(xaAirInstOp(ins));
  const a = xaAirInstArgs(ins);
  const rem = ((pairp(a) && al_eq(xaAirVOpTag(head(a)), sym("imm-type"))) ? tail(a) : a);
  const k = (al_equal(op, "v.load") ? 2n : (al_equal(op, "v.store") ? 3n : 0n));
  if (((k > 0n) && (xaListLen(rem) === k) && al_eq(xaAirVOpTag(nth(1n, rem)), sym("var")))) {
    return xaAirVOpArg1(nth(1n, rem));
  } else {
    return null;
  }
}

/**
 * Scan insts[i..n) collecting fold candidates `cm` (o -> (x . c)) and their vector-offset use counts `km`, then keep
 * the candidates (map o -> (x . c)) whose every use (function-wide count `ucm`) is such an offset in this block.
 */
export function xaBeX64VsfPick(insts: unknown, i: unknown, n: unknown, valtbl: unknown, ucm: unknown, cm: unknown, km: unknown): unknown {
  if ((i >= n)) {
    return xaBeX64VsfKeep(mapKeys(cm), cm, km, ucm, new Map());
  } else {
    const ins = xaAirVInstAt(insts, i);
    const cd = xaBeX64VsfCand(ins, valtbl);
    const ov = xaBeX64VsfOffVar(ins);
    return xaBeX64VsfPick(insts, al_wrap((i + 1n)), n, valtbl, ucm, ((cd === null) ? cm : mapPut(cm, head(cd), tail(cd))), (
      ((!(ov === null)) && cm.has(ov))
        ? mapPut(km, ov, al_wrap((1n + (km.has(ov) ? (km.get(ov) ?? null) : 0n))))
        : km
    ));
  }
}

/** The candidates of `ks` whose vector-offset use count in `km` equals their whole use count in `ucm`. */
export function xaBeX64VsfKeep(ks: unknown, cm: unknown, km: unknown, ucm: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else if ((km.has(head(ks)) && al_equal((km.get(head(ks)) ?? null), xaBeX64UseCnt(ucm, head(ks))))) {
    return xaBeX64VsfKeep(tail(ks), cm, km, ucm, mapPut(acc, head(ks), (cm.get(head(ks)) ?? null)));
  } else {
    return xaBeX64VsfKeep(tail(ks), cm, km, ucm, acc);
  }
}

/**
 * insts[i..n) as a list with the folded offsets `fm` applied: their defs dropped, each vector use rewritten to
 * `base x ... (i c)`.
 */
export function xaBeX64VsfInsts(insts: unknown, i: unknown, n: unknown, fm: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    const ins = xaAirVInstAt(insts, i);
    const ds = xaAirInstDsts(ins);
    const ov = xaBeX64VsfOffVar(ins);
    if ((pairp(ds) && (tail(ds) === null) && fm.has(xaAirVDstName(head(ds))))) {
      return xaBeX64VsfInsts(insts, al_wrap((i + 1n)), n, fm, acc);
    } else if (((!(ov === null)) && fm.has(ov))) {
      const xc = (fm.get(ov) ?? null);
      const a = xaAirInstArgs(ins);
      const tyP = al_eq(xaAirVOpTag(head(a)), sym("imm-type"));
      const rem = (al_truthy(tyP) ? tail(a) : a);
      const nrem = cons(head(rem), cons([sym("var"), head(xc)], append(tail(tail(rem)), [[sym("imm-i"), tail(xc)]])));
      return xaBeX64VsfInsts(insts, al_wrap((i + 1n)), n, fm, cons(
        xaAirMkInst(
          ds,
          xaAirInstOp(ins),
          (al_truthy(tyP) ? cons(head(a), nrem) : nrem),
          xaAirInstFacts(ins),
          xaAirInstSrc(ins),
          xaAirInstAttrs(ins)
        ),
        acc
      ));
    } else {
      return xaBeX64VsfInsts(insts, al_wrap((i + 1n)), n, fm, cons(ins, acc));
    }
  }
}

/** Maximum Tier-2 outgoing slot count across all instructions of block `insts` from `i` to `n`. */
export function xaBeX64Tier2MaxInsts(insts: unknown, i: unknown, n: unknown, tgt: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const m = (
      (al_equal(op, "call") || al_equal(op, "call.u"))
        ? xaAirIntTier2Count(xaAirIntCallLayout(ins, tgt))
        : 0n
    );
    return xaBeX64Tier2MaxInsts(insts, al_wrap((i + 1n)), n, tgt, ((m > acc) ? m : acc));
  }
}

/** Maximum Tier-2 outgoing slot count across all blocks of `blks` from `b` to `nb`. */
export function xaBeX64Tier2MaxBlks(blks: unknown, b: unknown, nb: unknown, tgt: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return acc;
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blks, b));
    const acc1 = xaBeX64Tier2MaxInsts(insts, 0n, al_len(insts), tgt, acc);
    return xaBeX64Tier2MaxBlks(blks, al_wrap((b + 1n)), nb, tgt, acc1);
  }
}

/** Bytes of the outgoing Tier-2 argument area reserved at the bottom of the frame of AIR function `x` under `tgt`. */
export function xaBeX64Tier2OutBytesTgt(x: unknown, tgt: unknown): unknown {
  if (((!(pairp(x) && al_eq(head(x), sym("air-fn")))) || al_truthy(xaAirIntWin64P(tgt)))) {
    return 0n;
  } else {
    const blks = xaAirFnBlocks(x);
    return xaAirIntTier2Bytes(xaBeX64Tier2MaxBlks(blks, 0n, al_len(blks), tgt, 0n));
  }
}

/**
 * Bytes of the outgoing Tier-2 argument area reserved at the bottom of the frame of AIR function `x`: the 16-byte
 * rounded maximum over its Tier-2 call sites, stored in the frame record (`fr-tier2-out-bytes`).
 */
export function xaBeX64Tier2OutBytes(x: unknown): unknown {
  if ((pairp(x) &&
    al_eq(head(x), sym("air-fn")) &&
    al_truthy(xaAirW13bEndsWithP(xaAirFnName(x), "_rmv6")))) {
    return 0n;
  } else {
    return xaBeX64Tier2OutBytesTgt(x, xaAirRaTargetX64());
  }
}

/** True when x86-64 MIR list `xs` loads any incoming Tier-2 parameter from `[rbp + disp]` (`disp >= 16`). */
export function xaBeX64IrHasTier2InP(xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else {
    const ins = head(xs);
    const op = (pairp(ins) ? head(ins) : -1n);
    if ((((op === 2n) || (op === 95n)) &&
      pairp(tail(ins)) &&
      pairp(tail(tail(ins))) &&
      pairp(tail(tail(tail(ins)))) &&
      (nth(2n, ins) === 5n) &&
      (nth(3n, ins) >= 16n))) {
      return true;
    } else {
      return xaBeX64IrHasTier2InP(tail(xs));
    }
  }
}

/** True when `x` (an AIR function or its MIR list) has incoming Tier-2 parameters under `tgt` and must stay framed. */
export function xaBeX64Tier2InPTgt(x: unknown, tgt: unknown): unknown {
  if ((pairp(x) && al_eq(head(x), sym("air-fn")))) {
    return (
      al_bool((!al_truthy(xaAirIntWin64P(tgt)))) &&
      al_bool((xaAirIntTier2Count(xaAirIntFnLayout(x, tgt)) > 0n))
    );
  } else if (pairp(x)) {
    return xaBeX64IrHasTier2InP(x);
  } else {
    return null;
  }
}

/** True when `x` (an AIR function or its MIR list) has incoming Tier-2 parameters and so must stay framed. */
export function xaBeX64Tier2InP(x: unknown): unknown {
  if ((pairp(x) &&
    al_eq(head(x), sym("air-fn")) &&
    al_truthy(xaAirW13bEndsWithP(xaAirFnName(x), "_rmv6")))) {
    return null;
  } else {
    return xaBeX64Tier2InPTgt(x, xaAirRaTargetX64());
  }
}

/** Split entry parameters under a `raw-f64-v2` layout `lay` into `(reg-pairs extras has-extra-p t2-loads)`. */
export function xaBeX64EntrySplitV2(params: unknown, pos: unknown, lay: unknown, locMap: unknown, vmap: unknown, liveM: unknown, target: unknown, regPairs: unknown, extras: unknown, t2Loads: unknown, hasEx: unknown): unknown {
  if ((params === null)) {
    return [reverse(regPairs), reverse(extras), hasEx, reverse(t2Loads)];
  } else {
    const p = head(params);
    const pname = xaAirVParamName(p);
    const vid0 = xaAirRaVmapGet(vmap, pname);
    const vid = ((vid0 === null) ? -1n : vid0);
    const liveP = ((vid >= 0n) ? xaBeX64LiveVidP(liveM, vid) : null);
    const loc = (al_truthy(liveP) ? (locMap.get(vid) ?? null) : null);
    const slot = xaAirIntArgSlot(lay, pos);
    const kind = head(slot);
    const targs = xaAirRaTgtArgs(target);
    if (al_eq(kind, sym("gpr"))) {
      return xaBeX64EntrySplitV2(tail(params), al_wrap((pos + 1n)), lay, locMap, vmap, liveM, target, ((loc === null) ? regPairs : cons(cons(loc, nth(nth(1n, slot), targs)), regPairs)), extras, t2Loads, hasEx);
    } else if (al_eq(kind, sym("fp"))) {
      return xaBeX64EntrySplitV2(tail(params), al_wrap((pos + 1n)), lay, locMap, vmap, liveM, target, ((loc === null) ? regPairs : cons(cons(loc, nth(1n, slot)), regPairs)), extras, t2Loads, hasEx);
    } else if (al_eq(kind, sym("tier2"))) {
      return xaBeX64EntrySplitV2(tail(params), al_wrap((pos + 1n)), lay, locMap, vmap, liveM, target, regPairs, extras, ((loc === null) ? t2Loads : cons(cons(nth(1n, slot), loc), t2Loads)), hasEx);
    } else if (al_eq(kind, sym("extra"))) {
      return xaBeX64EntrySplitV2(tail(params), al_wrap((pos + 1n)), lay, locMap, vmap, liveM, target, regPairs, ((loc === null) ? extras : cons([nth(1n, slot), nth(2n, slot), loc], extras)), t2Loads, true);
    } else {
      return xaBeX64EntrySplitV2(tail(params), al_wrap((pos + 1n)), lay, locMap, vmap, liveM, target, regPairs, extras, t2Loads, hasEx);
    }
  }
}

/** Emit loads for incoming Tier-2 stack parameters from `[rbp + 16 + 8*j]` into their RA locations. */
export function xaBeX64LoadTier2Params(t2Loads: unknown, fr: unknown, st: unknown): unknown {
  if ((t2Loads === null)) {
    return st;
  } else {
    const it = head(t2Loads);
    const j = head(it);
    const xloc = xaBeX64ResolveLoc(tail(it), fr);
    const disp = al_wrap((16n + al_wrap((8n * j))));
    const st1 = (al_eq(head(xloc), sym("xmm")) ? xaBeX64Emit([95n, tail(xloc), 5n, disp], st) : (al_eq(head(xloc), sym("gpr")) ? xaBeX64Emit([2n, tail(xloc), 5n, disp], st) : (() => {
      const __th_1 = st;
      const __th_2 = xaBeX64Emit([2n, 11n, 5n, disp], __th_1);
      return xaBeX64StoreGpr(xloc, 11n, __th_2);
    })()));
    return xaBeX64LoadTier2Params(tail(t2Loads), fr, st1);
  }
}

/** Emit entry parameter copies for a `raw-f64-v2` function (Tier-1 XMM8..14 + Tier-2 `[rbp + 16 + 8*j]`). */
export function xaBeX64EmitEntryParamsV2(airFn: unknown, raRes: unknown, locMap: unknown, vmap: unknown, fr: unknown, target: unknown, cloSelfVids: unknown, st: unknown): unknown {
  const params = xaAirFnParams(airFn);
  const liveM = xaBeX64FrLiveM(fr);
  const lay = xaAirIntFnLayout(airFn, target);
  const sp = xaBeX64EntrySplitV2(params, 0n, lay, locMap, vmap, liveM, target, null, null, null, null);
  const cloPairs = xaBeX64CloSelfPairs(cloSelfVids, locMap, liveM, null);
  const regPairs = xaAppendFast(nth(0n, sp), cloPairs);
  const extras = nth(1n, sp);
  const hasExtraP = nth(2n, sp);
  const t2Loads = nth(3n, sp);
  const movs = ((regPairs === null) ? null : xaBeX64ResolveParcopyFr(regPairs, fr));
  if ((pairp(movs) && al_eq(head(movs), sym("err")))) {
    throw new Error(("Entry v2 parcopy error: " + nth(1n, movs)));
  } else {
    const __th_1 = st;
    const __th_2 = xaBeX64EmitParcopyMovs(movs, fr, __th_1);
    const __th_3 = xaBeX64LoadExtraParams(hasExtraP, extras, fr, __th_2);
    return xaBeX64LoadTier2Params(t2Loads, fr, __th_3);
  }
}

/** Split call arguments `args` under layout `lay` into `(reg-pairs imm-regs extras n-extra-qwords t2-stores)`. */
export function xaBeX64SplitCallArgsLay(args: unknown, pos: unknown, lay: unknown, vmap: unknown, locMap: unknown, target: unknown, regPairs: unknown, immRegs: unknown, extras: unknown, maxE: unknown, t2Stores: unknown): unknown {
  if ((args === null)) {
    return [reverse(regPairs), reverse(immRegs), reverse(extras), maxE, reverse(t2Stores)];
  } else {
    const op = head(args);
    const tag = xaAirVOpTag(op);
    const slot = xaAirIntArgSlot(lay, pos);
    const kind = head(slot);
    const targs = xaAirRaTgtArgs(target);
    if ((al_eq(kind, sym("gpr")) || al_eq(kind, sym("fp")))) {
      const dstReg = (al_eq(kind, sym("gpr")) ? nth(nth(1n, slot), targs) : nth(1n, slot));
      if (al_eq(tag, sym("var"))) {
        const loc = (locMap.get(xaAirRaVmapGet(vmap, xaAirVOpArg1(op))) ?? null);
        return xaBeX64SplitCallArgsLay(tail(args), al_wrap((pos + 1n)), lay, vmap, locMap, target, cons(cons(dstReg, loc), regPairs), immRegs, extras, maxE, t2Stores);
      } else {
        return xaBeX64SplitCallArgsLay(tail(args), al_wrap((pos + 1n)), lay, vmap, locMap, target, regPairs, cons(cons(dstReg, op), immRegs), extras, maxE, t2Stores);
      }
    } else if (al_eq(kind, sym("tier2"))) {
      return xaBeX64SplitCallArgsLay(tail(args), al_wrap((pos + 1n)), lay, vmap, locMap, target, regPairs, immRegs, extras, maxE, cons(cons(nth(1n, slot), op), t2Stores));
    } else if (al_eq(kind, sym("extra"))) {
      const ei = nth(1n, slot);
      const rk = nth(2n, slot);
      const ne = al_wrap((ei + (al_eq(rk, sym("simd")) ? 2n : 1n)));
      return xaBeX64SplitCallArgsLay(tail(args), al_wrap((pos + 1n)), lay, vmap, locMap, target, regPairs, immRegs, cons([ei, rk, op], extras), ((ne > maxE) ? ne : maxE), t2Stores);
    } else {
      return xaBeX64SplitCallArgsLay(tail(args), al_wrap((pos + 1n)), lay, vmap, locMap, target, regPairs, immRegs, extras, maxE, t2Stores);
    }
  }
}

/** Store Tier-2 call arguments into `[rsp + 8*j]` using only scratch `r11` (before Tier-1/ABI register parcopy). */
export function xaBeX64StoreTier2Args(t2Stores: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  if ((t2Stores === null)) {
    return st;
  } else {
    const it = head(t2Stores);
    const j = head(it);
    const op = tail(it);
    const disp = al_wrap((8n * j));
    const varP = al_eq(xaAirVOpTag(op), sym("var"));
    const xloc = (al_truthy(varP) ? xaBeX64VregLoc(xaAirVOpArg1(op), locMap, vmap, fr) : null);
    const st1 = ((al_truthy(varP) && al_eq(head(xloc), sym("xmm"))) ? xaBeX64Emit([96n, 4n, disp, tail(xloc)], st) : ((al_truthy(varP) && al_eq(head(xloc), sym("mem"))) ? (() => {
      const __th_1 = st;
      const __th_2 = xaBeX64Emit([2n, 11n, 5n, tail(xloc)], __th_1);
      return xaBeX64Emit([3n, 4n, disp, 11n], __th_2);
    })() : ((al_truthy(varP) && al_eq(head(xloc), sym("gpr"))) ? xaBeX64Emit([3n, 4n, disp, tail(xloc)], st) : (() => {
      const __th_1 = st;
      const __th_2 = xaBeX64LoadOpGpr(op, 11n, locMap, vmap, fr, null, dataMap, __th_1);
      return xaBeX64Emit([3n, 4n, disp, 11n], __th_2);
    })())));
    return xaBeX64StoreTier2Args(tail(t2Stores), locMap, vmap, fr, dataMap, st1);
  }
}

/** Set up arguments for a direct call or tailcall carrying `(attr abi ...)`: extras -> Tier-2 `[rsp+8j]` -> parcopy. */
export function xaBeX64EmitAbiArgsSetup(ins: unknown, args: unknown, extraPairs: unknown, valtbl: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, td: unknown, isTailP: unknown, st: unknown): unknown {
  const target = xaAirRaTargetForX64Td(td);
  const lay = xaAirIntCallLayout(ins, target);
  if ((lay === null)) {
    return xaBeX64EmitFixedArgsSetup(args, extraPairs, valtbl, locMap, vmap, fr, dataMap, st);
  } else {
    const _chk = (
      (al_truthy(isTailP) && (xaAirIntTier2Count(lay) > 0n))
        ? (() => { throw new Error("x64 Tier-2 tailcall is forbidden (must demote)"); })()
        : null
    );
    const sp = xaBeX64SplitCallArgsLay(args, 0n, lay, vmap, locMap, target, null, null, null, 0n, null);
    const regPairs = xaAppendFast(nth(0n, sp), extraPairs);
    const immRegs = nth(1n, sp);
    const extras = nth(2n, sp);
    const nQwords = nth(3n, sp);
    const t2Stores = nth(4n, sp);
    const st1 = (() => {
      const __th_1 = st;
      const __th_2 = xaBeX64StoreExtraCallArgs(extras, nQwords, locMap, vmap, fr, dataMap, __th_1);
      return xaBeX64StoreTier2Args(t2Stores, locMap, vmap, fr, dataMap, __th_2);
    })();
    const movs = ((regPairs === null) ? null : xaBeX64ResolveParcopyFr(regPairs, fr));
    if ((pairp(movs) && al_eq(head(movs), sym("err")))) {
      throw new Error(("ABI call parcopy error: " + nth(1n, movs)));
    } else {
      const __th_1 = st1;
      const __th_2 = xaBeX64EmitParcopyMovs(movs, fr, __th_1);
      return xaBeX64LoadImmCallArgs(immRegs, locMap, vmap, fr, dataMap, __th_2);
    }
  }
}

/**
 * Receive `raw-mv` call results directly from `xmm0..xmm7` and `rax/rdx/rcx/r8` via parallel copies (zero TC access,
 * zero `mv-roots`, zero `gs:[224]` clear).
 */
export function xaBeX64EmitRecvRawMv(dsts: unknown, locMap: unknown, vmap: unknown, fr: unknown, st: unknown): unknown {
  const sp = xaBeX64SplitRecvDsts(dsts, locMap, vmap, fr, 0n, null, null, null, null);
  const gprRa = nth(0n, sp);
  const gprLive = nth(2n, sp);
  const fpPairs = nth(3n, sp);
  const fpMovs = ((fpPairs === null) ? null : xaBeX64ResolveParcopyFr(fpPairs, fr));
  const st1 = (
    (pairp(fpMovs) && al_eq(head(fpMovs), sym("err")))
      ? (() => { throw new Error(("raw-mv recv FP parcopy error: " + nth(1n, fpMovs))); })()
      : xaBeX64EmitParcopyMovs(fpMovs, fr, st)
  );
  const pairs = xaBeX64MvBuildParcopy123(gprRa, gprLive, 0n, null);
  const movs = ((pairs === null) ? null : xaAirRaResolveParcopy(pairs, "r11"));
  if ((pairp(movs) && al_eq(head(movs), sym("err")))) {
    throw new Error(("raw-mv recv GPR parcopy error: " + nth(1n, movs)));
  } else {
    return xaBeX64EmitParcopyMovs(movs, fr, st1);
  }
}

/** Lower a direct `call` / `call.u` instruction carrying `(attr abi ...)` (`raw-f64-v2` and/or `raw-mv`). */
export function xaBeX64LowerAbiCall(ins: unknown, ctx: unknown, st: unknown, args: unknown, dsts: unknown, dataMap: unknown, locMap: unknown, vmap: unknown, fr: unknown, valtbl: unknown): unknown {
  const rdsts = xaBeX64MvLiveDsts(dsts, al_vec_ref(ctx, 8n));
  const cname = xaAirVCalleeName(args);
  const flbl = xaBeX64FnLbl(cname, al_vec_ref(ctx, 0n));
  const td = ((al_len(ctx) > 13n) ? al_vec_ref(ctx, 13n) : null);
  const rmvP = xaAirIntCallRawMvP(ins);
  const exactP = (
    al_bool((!al_truthy(rmvP))) &&
    (
      al_bool((xaListLen(rdsts) > 1n)) &&
      al_bool((!(xaAirVGetAttr(xaAirInstAttrs(ins), "mv-exact") === null)))
    )
  );
  const st0 = (
    ((xaListLen(rdsts) > 1n) && (!al_truthy(rmvP)) && (!al_truthy(exactP)))
      ? xaBeX64Emit([150n, 224n, 0n], st)
      : st
  );
  const st1 = (() => {
    const __th_1 = st0;
    const __th_2 = xaBeX64EmitAbiArgsSetup(ins, tail(args), null, valtbl, locMap, vmap, fr, dataMap, td, null, __th_1);
    return xaBeX64Emit([9n, flbl], __th_2);
  })();
  if (al_truthy(rmvP)) {
    return xaBeX64EmitRecvRawMv(rdsts, locMap, vmap, fr, st1);
  } else if (al_truthy(exactP)) {
    return xaBeX64EmitRecvExact(rdsts, locMap, vmap, fr, st1);
  } else {
    return xaBeX64MvPostClear(dsts, rdsts, xaBeX64EmitRecvResults(rdsts, locMap, vmap, fr, st1));
  }
}

/** Win64-aware FP return register ceiling for `raw-mv`: 6 on Win64 (`xmm0..xmm5`), 8 on SysV/Android. */
export function xaBeX64RawMvFpLimit(win64P: unknown): unknown {
  if (al_truthy(win64P)) {
    return 6n;
  } else {
    return 8n;
  }
}

/** Root symbol of x86-64 MIR dumps: versioned `-v2` with mandatory `(ev 1 (air-fn ...) (tier2-v1 ...))` evidence. */
export function xaBeX64MirDumpRoot(): unknown {
  return "xa-air-mir-dump-v2";
}

/** Format a list of strings/symbols separated by spaces. */
export function xaBeX64T2Join(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xaBeX64T2Join(tail(xs), (al_equal(acc, "") ? head(xs) : (acc + (" " + head(xs)))));
  }
}

/** Format `(POS REP CLASS LOC)` entries of layout `lay` for parameter reps `preps`. */
export function xaBeX64T2FmtLayout(preps: unknown, lay: unknown, pos: unknown, acc: unknown): unknown {
  if ((preps === null)) {
    return xaBeX64T2Join(reverse(acc), "");
  } else {
    const slot = xaAirIntArgSlot(lay, pos);
    const cls = al_str(head(slot));
    const loc = (al_eq(head(slot), sym("extra")) ? ("(" + (al_str(nth(1n, slot)) + (" " + (al_str(nth(2n, slot)) + ")")))) : (pairp(tail(slot)) ? al_str(nth(1n, slot)) : "nil"));
    const item = ("(" + (al_str(pos) + (" " + (al_str(head(preps)) + (" " + (cls + (" " + (loc + ")"))))))));
    return xaBeX64T2FmtLayout(tail(preps), lay, al_wrap((pos + 1n)), cons(item, acc));
  }
}

/** Scan x86-64 MIR `ninsts` before the first call for `[rbp + 16 + 8*j]` Tier-2 entry loads: `(start end (j idx) ...)`. */
export function xaBeX64T2ScanEntry(xs: unknown, idx: unknown, start: unknown, end: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return [start, end, reverse(acc)];
  } else {
    const ins = head(xs);
    const op = (pairp(ins) ? head(ins) : -1n);
    if (((op === 9n) || (op === 59n))) {
      return [start, end, reverse(acc)];
    } else if ((((op === 2n) || (op === 95n)) &&
      pairp(tail(tail(tail(ins)))) &&
      (nth(2n, ins) === 5n) &&
      (nth(3n, ins) >= 16n) &&
      (al_mod(al_wrap((nth(3n, ins) - 16n)), 8n) === 0n))) {
      const j = al_wrap(al_div(al_wrap((nth(3n, ins) - 16n)), 8n));
      return xaBeX64T2ScanEntry(tail(xs), al_wrap((idx + 1n)), ((start < 0n) ? idx : start), al_wrap((idx + 1n)), cons([j, idx, nth(1n, ins)], acc));
    } else {
      return xaBeX64T2ScanEntry(tail(xs), al_wrap((idx + 1n)), start, end, acc);
    }
  }
}

/** Scan x86-64 MIR `ninsts` for Tier-2 call sites: `(call-idx callee (j store-idx) ...)`. */
export function xaBeX64T2ScanCalls(xs: unknown, idx: unknown, curStores: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const op = (pairp(ins) ? head(ins) : -1n);
    if ((((op === 3n) || (op === 96n)) &&
      pairp(tail(tail(ins))) &&
      (nth(1n, ins) === 4n) &&
      (nth(2n, ins) >= 0n) &&
      (al_mod(nth(2n, ins), 8n) === 0n))) {
      const j = al_wrap(al_div(nth(2n, ins), 8n));
      return xaBeX64T2ScanCalls(tail(xs), al_wrap((idx + 1n)), cons(cons(j, idx), curStores), acc);
    } else if (((op === 9n) && pairp(tail(ins)))) {
      return xaBeX64T2ScanCalls(tail(xs), al_wrap((idx + 1n)), null, ((curStores === null) ? acc : cons([idx, al_str(nth(1n, ins)), reverse(curStores)], acc)));
    } else if (((op === 0n) || (op === 5n) || (op === 7n) || (op === 21n) || (op === 59n) || (op === 60n))) {
      return xaBeX64T2ScanCalls(tail(xs), al_wrap((idx + 1n)), null, acc);
    } else {
      return xaBeX64T2ScanCalls(tail(xs), al_wrap((idx + 1n)), curStores, acc);
    }
  }
}

/** Build map `j -> param-name` for incoming Tier-2 slots of `afn` under layout `lay`. */
export function xaBeT2InVidMap(params: unknown, lay: unknown, pos: unknown, acc: unknown): unknown {
  if ((params === null)) {
    return acc;
  } else {
    const slot = xaAirIntArgSlot(lay, pos);
    return xaBeT2InVidMap(tail(params), lay, al_wrap((pos + 1n)), (
      (pairp(slot) && al_eq(head(slot), sym("tier2")))
        ? mapPut(acc, nth(1n, slot), al_str(xaAirVParamName(head(params))))
        : acc
    ));
  }
}

/** Printable AIR operand identifier (`var` name or `"_imm"` for immediates) for `tier2-v1` call slot bindings. */
export function xaBeT2OpVid(op: unknown): unknown {
  if (al_eq(xaAirVOpTag(op), sym("var"))) {
    return al_str(xaAirVOpArg1(op));
  } else {
    return "_imm";
  }
}

/** Build map `j -> air-vid` for outgoing Tier-2 argument slots of call args `args` under layout `lay`. */
export function xaBeT2CallVidMap(args: unknown, lay: unknown, pos: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return acc;
  } else {
    const slot = xaAirIntArgSlot(lay, pos);
    return xaBeT2CallVidMap(tail(args), lay, al_wrap((pos + 1n)), (
      (pairp(slot) && al_eq(head(slot), sym("tier2")))
        ? mapPut(acc, nth(1n, slot), xaBeT2OpVid(head(args)))
        : acc
    ));
  }
}

/** Collect ordered list of Tier-2 call `j -> air-vid` maps across all blocks of `afn` under `tgt`. */
export function xaBeT2CollectAirCalls(blks: unknown, b: unknown, nb: unknown, tgt: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return reverse(acc);
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blks, b));
    const acc1 = xaBeT2CollectAirCallsI(insts, 0n, al_len(insts), tgt, acc);
    return xaBeT2CollectAirCalls(blks, al_wrap((b + 1n)), nb, tgt, acc1);
  }
}

/** Helper for xa-be-t2-collect-air-calls over one block's instructions. */
export function xaBeT2CollectAirCallsI(insts: unknown, i: unknown, n: unknown, tgt: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const lay = ((al_equal(op, "call") || al_equal(op, "call.u")) ? xaAirIntCallLayout(ins, tgt) : null);
    return xaBeT2CollectAirCallsI(insts, al_wrap((i + 1n)), n, tgt, (
      ((!(lay === null)) && (xaAirIntTier2Count(lay) > 0n))
        ? cons(xaBeT2CallVidMap(tail(xaAirInstArgs(ins)), lay, 0n, new Map()), acc)
        : acc
    ));
  }
}

/** Format `(entry-copy START END (J AIR-VID MACH-IDX LOC) ...)` rows from entry-scan output and `in-vmap`. */
export function xaBeX64T2FmtEntryRows(rows: unknown, inVmap: unknown, acc: unknown): unknown {
  if ((rows === null)) {
    return xaBeX64T2Join(reverse(acc), "");
  } else {
    const r = head(rows);
    const j = nth(0n, r);
    const vid = (inVmap.has(j) ? (inVmap.get(j) ?? null) : "_");
    return xaBeX64T2FmtEntryRows(tail(rows), inVmap, cons(
      ("(" + (al_str(j) + (" " + (xaIrSexpEsc(vid) + (" " + (al_str(nth(1n, r)) + (" " + (al_str(nth(2n, r)) + ")")))))))),
      acc
    ));
  }
}

/** Format `(J AIR-VID MACH-IDX)` slot entries of one call using `cvmap`. */
export function xaBeX64T2FmtCallSlots(ss: unknown, cvmap: unknown, acc: unknown): unknown {
  if ((ss === null)) {
    return xaBeX64T2Join(reverse(acc), "");
  } else {
    const s = head(ss);
    const j = head(s);
    const vid = (((!(cvmap === null)) && cvmap.has(j)) ? (cvmap.get(j) ?? null) : "_");
    return xaBeX64T2FmtCallSlots(tail(ss), cvmap, cons(("(" + (al_str(j) + (" " + (xaIrSexpEsc(vid) + (" " + (al_str(tail(s)) + ")")))))), acc));
  }
}

/** Format call list entries `(BL-INDEX CALLEE M-CALL (J AIR-VID MACH-IDX) ...)` for `tier2-v1`. */
export function xaBeX64T2FmtCalls(cs: unknown, airCs: unknown, acc: unknown): unknown {
  if ((cs === null)) {
    return xaBeX64T2Join(reverse(acc), "");
  } else {
    const c = head(cs);
    const ss = nth(2n, c);
    const cvmap = (pairp(airCs) ? head(airCs) : null);
    const sstr = xaBeX64T2FmtCallSlots(ss, cvmap, null);
    const item = ("(" + (al_str(nth(0n, c)) + (" \"" + (nth(1n, c) + ("\" " + (al_str(xaListLen(ss)) + (al_equal(sstr, "") ? ")" : (" " + (sstr + ")")))))))));
    return xaBeX64T2FmtCalls(tail(cs), (pairp(airCs) ? tail(airCs) : null), cons(item, acc));
  }
}

/** Build `(tier2-v1 ...)` text for AIR function `afn`, target `tgt`, out-bytes `ob`, entry-scan `ec` and call-scan `cs`. */
export function xaBeT2FmtSection(afn: unknown, tgt: unknown, ob: unknown, ec: unknown, cs: unknown): unknown {
  const preps = reverse(xaAirIntParamTypes(xaAirFnParams(afn), null));
  const rreps = xaAirFnRets(afn);
  const conv = xaAirIntFnConv(xaAirFnAttrs(afn));
  const lay = xaAirIntFnLayout(afn, tgt);
  const mIn = xaAirIntTier2Count(lay);
  const inVmap = ((mIn > 0n) ? xaBeT2InVidMap(xaAirFnParams(afn), lay, 0n, new Map()) : new Map());
  const blks = xaAirFnBlocks(afn);
  const airCs = ((ob > 0n) ? xaBeT2CollectAirCalls(blks, 0n, al_len(blks), tgt, null) : null);
  const pstr = xaBeX64T2Join(xaBeT2StrList(preps, null), "");
  const rstr = xaBeX64T2Join(xaBeT2StrList(rreps, null), "");
  const lstr = xaBeX64T2FmtLayout(preps, lay, 0n, null);
  const s0 = ((nth(0n, ec) < 0n) ? 0n : nth(0n, ec));
  const e0 = nth(1n, ec);
  const erows = xaBeX64T2FmtEntryRows(nth(2n, ec), inVmap, null);
  const crows = xaBeX64T2FmtCalls(cs, airCs, null);
  return ("(tier2-v1 (sig (params" + ((al_equal(pstr, "") ? "" : (" " + pstr)) + (") (rets" + ((al_equal(rstr, "") ? "" : (" " + rstr)) + (") " + (xaStdFormatSexp(conv) + (") (layout" + ((al_equal(lstr, "") ? "" : (" " + lstr)) + (") " + (al_str(mIn) + (" " + (al_str(ob) + (" (entry-copy " + (al_str(s0) + (" " + (al_str(e0) + ((al_equal(erows, "") ? "" : (" " + erows)) + (") (calls" + ((al_equal(crows, "") ? "" : (" " + crows)) + "))")))))))))))))))))));
}

/** Convert rep list `xs` into printable strings. */
export function xaBeT2StrList(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaBeT2StrList(tail(xs), cons(xaAirFmtType(head(xs)), acc));
  }
}

/** Collect all RIP-relative rodata labels referenced by `movdqu xmm, [rip+lbl]` (op 180) in `ninsts`. */
export function xaBeX64T2CollectRoLbls(insts: unknown, acc: unknown): unknown {
  if ((insts === null)) {
    return acc;
  } else {
    const ins = head(insts);
    return xaBeX64T2CollectRoLbls(tail(insts), (
      (pairp(ins) &&
        al_equal(head(ins), 180n) &&
        pairp(tail(ins)) &&
        pairp(tail(tail(ins))) &&
        stringp(nth(2n, ins)))
        ? mapPut(acc, nth(2n, ins), true)
        : acc
    ));
  }
}

/** Scan reversed `xcmdata` for immutable 16B rodata pool entries `(50) (0 lbl) (46 lo) (46 hi)` whose `lbl` is in `want`. */
export function xaBeX64T2RodataScan(xs: unknown, want: unknown, seen: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    const d0 = head(xs);
    const r1 = tail(xs);
    if ((pairp(d0) &&
      al_eq(head(d0), 46n) &&
      pairp(r1) &&
      pairp(head(r1)) &&
      al_eq(head(head(r1)), 46n) &&
      numberp(head(tail(head(r1)))))) {
      const r2 = tail(r1);
      if ((pairp(r2) &&
        pairp(head(r2)) &&
        al_eq(head(head(r2)), 0n) &&
        stringp(head(tail(head(r2)))) &&
        want.has(head(tail(head(r2)))) &&
        (!seen.has(head(tail(head(r2))))) &&
        pairp(tail(r2)) &&
        al_equal(head(tail(r2)), [50n]))) {
        const lbl = head(tail(head(r2)));
        const lo = head(tail(head(r1)));
        const row = (" (" + (xaIrSexpEsc(lbl) + (" " + (al_str(lo) + ")"))));
        return xaBeX64T2RodataScan(tail(r2), want, mapPut(seen, lbl, true), (row + acc));
      } else {
        return xaBeX64T2RodataScan(r1, want, seen, acc);
      }
    } else {
      return xaBeX64T2RodataScan(r1, want, seen, acc);
    }
  }
}

/** Format optional ` (rodata (LBL BITS) ...)` evidence section for rodata constants referenced in `ninsts`. */
export function xaBeX64T2FmtRodata(ninsts: unknown, xcmdata: unknown): unknown {
  if ((xcmdata === null)) {
    return "";
  } else {
    const want = xaBeX64T2CollectRoLbls(ninsts, new Map());
    if ((al_len(want) === 0n)) {
      return "";
    } else {
      const rows = xaBeX64T2RodataScan(xcmdata, want, new Map(), "");
      if (al_equal(rows, "")) {
        return "";
      } else {
        return (" (rodata" + (rows + ")"));
      }
    }
  }
}

/**
 * Text of the evidence element of one x86-64 `-v2` dump entry for AIR function `afn`, MIR `ninsts`, target `tgt`,
 * and optional `xcmdata` for exact rodata constant pool resolution.
 */
export function xaBeX64Tier2DumpEvTgtData(afn: unknown, ninsts: unknown, tgt: unknown, xcmdata: unknown): unknown {
  const ob = xaBeX64Tier2OutBytesTgt(afn, tgt);
  const mIn = xaAirIntTier2Count(xaAirIntFnLayout(afn, tgt));
  const ec = ((mIn > 0n) ? xaBeX64T2ScanEntry(ninsts, 0n, -1n, 0n, null) : [0n, 0n, null]);
  const cs = ((ob > 0n) ? xaBeX64T2ScanCalls(ninsts, 0n, null, null) : null);
  const afnSec = ("(air-fn " + (xaIrSexpEsc(xaAirFnName(afn)) + ") "));
  const roSec = ((ob > 0n) ? xaBeX64T2FmtRodata(ninsts, xcmdata) : "");
  return (" (ev 1 " + (afnSec + (xaBeT2FmtSection(afn, tgt, ob, ec, cs) + (roSec + ")"))));
}

/** Text of the evidence element of one x86-64 `-v2` dump entry for AIR function `afn`, MIR `ninsts` and target `tgt`. */
export function xaBeX64Tier2DumpEvTgt(afn: unknown, ninsts: unknown, tgt: unknown): unknown {
  return xaBeX64Tier2DumpEvTgtData(afn, ninsts, tgt, null);
}

/** Text of the evidence element of one x86-64 dump entry for AIR function `afn`, final MIR `ninsts` and `xcmdata`. */
export function xaBeX64Tier2DumpEvData(afn: unknown, ninsts: unknown, xcmdata: unknown): unknown {
  return xaBeX64Tier2DumpEvTgtData(afn, ninsts, xaAirRaTargetX64(), xcmdata);
}

/** Text of the evidence element of one x86-64 dump entry for AIR function `afn` and its final MIR `ninsts`. */
export function xaBeX64Tier2DumpEv(afn: unknown, ninsts: unknown): unknown {
  return xaBeX64Tier2DumpEvTgtData(afn, ninsts, xaAirRaTargetX64(), null);
}

/** Resolves the `i`-th destination `xloc` of a multi-dst `l.isa` instruction. */
// local
function xaBeX64IsaDstXloc(dsts: unknown, i: unknown, locMap: unknown, vmap: unknown, fr: unknown): unknown {
  return xaBeX64VregLoc(xaAirVDstName(nth(i, dsts)), locMap, vmap, fr);
}

/** Lowers x86-64 port I/O (`in8/16/32`, `out8/16/32`) and MSR (`rdmsr`, `wrmsr`) `l.isa` ops. */
// local
function xaBeX64LowerIsaIo(kind: unknown, dsts: unknown, args: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  if ((al_equal(kind, "x64-in8") || al_equal(kind, "x64-in16") || al_equal(kind, "x64-in32"))) {
    const d0 = xaBeX64IsaDstXloc(dsts, 0n, locMap, vmap, fr);
    const op = (al_equal(kind, "x64-in8") ? 227n : (al_equal(kind, "x64-in16") ? 228n : 229n));
    const s1 = xaBeX64LoadOpGpr(nth(0n, args), 2n, locMap, vmap, fr, null, dataMap, st);
    const s2 = ((op === 229n) ? s1 : xaBeX64Emit([163n, 0n, 0n], s1));
    const __th_1 = s2;
    const __th_2 = xaBeX64Emit([op], __th_1);
    return xaBeX64StoreGpr(d0, 0n, __th_2);
  } else if ((al_equal(kind, "x64-out8") || al_equal(kind, "x64-out16") || al_equal(kind, "x64-out32"))) {
    const op = (al_equal(kind, "x64-out8") ? 230n : (al_equal(kind, "x64-out16") ? 231n : 232n));
    const __th_1 = st;
    const __th_2 = xaBeX64LoadOpGpr(nth(1n, args), 11n, locMap, vmap, fr, null, dataMap, __th_1);
    const __th_3 = xaBeX64LoadOpGpr(nth(0n, args), 2n, locMap, vmap, fr, null, dataMap, __th_2);
    const __th_4 = xaBeX64Emit([1n, 0n, 11n], __th_3);
    return xaBeX64Emit([op], __th_4);
  } else if (al_equal(kind, "x64-rdmsr")) {
    const d0 = xaBeX64IsaDstXloc(dsts, 0n, locMap, vmap, fr);
    const __th_1 = st;
    const __th_2 = xaBeX64LoadOpGpr(nth(0n, args), 1n, locMap, vmap, fr, null, dataMap, __th_1);
    const __th_3 = xaBeX64Emit([233n], __th_2);
    const __th_4 = xaBeX64Emit([34n, 2n, 32n], __th_3);
    const __th_5 = xaBeX64Emit([25n, 0n, 2n], __th_4);
    return xaBeX64StoreGpr(d0, 0n, __th_5);
  } else {
    const __th_1 = st;
    const __th_2 = xaBeX64LoadOpGpr(nth(1n, args), 11n, locMap, vmap, fr, null, dataMap, __th_1);
    const __th_3 = xaBeX64LoadOpGpr(nth(0n, args), 1n, locMap, vmap, fr, null, dataMap, __th_2);
    const __th_4 = xaBeX64Emit([1n, 0n, 11n], __th_3);
    const __th_5 = xaBeX64Emit([1n, 2n, 11n], __th_4);
    const __th_6 = xaBeX64Emit([35n, 2n, 32n], __th_5);
    return xaBeX64Emit([234n], __th_6);
  }
}

/**
 * Lowers privileged & ISA x86-64 `l.isa` instructions (`in/out`, `rdmsr/wrmsr`, `cpuid`, `rdtsc`, `rdrand/rdseed`, `hlt`);
 * fails closed on any non-x86-64 or unknown ISA kind.
 */
export function xaBeX64LowerIsa(ins: unknown, dsts: unknown, args: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  const ka = xaAirVGetAttr(xaAirInstAttrs(ins), "isa");
  const kind = (((!(ka === null)) && stringp(tail(ka))) ? tail(ka) : "");
  if ((al_equal(kind, "x64-in8") ||
    al_equal(kind, "x64-in16") ||
    al_equal(kind, "x64-in32") ||
    al_equal(kind, "x64-out8") ||
    al_equal(kind, "x64-out16") ||
    al_equal(kind, "x64-out32") ||
    al_equal(kind, "x64-rdmsr") ||
    al_equal(kind, "x64-wrmsr"))) {
    return xaBeX64LowerIsaIo(kind, dsts, args, locMap, vmap, fr, dataMap, st);
  } else if (al_equal(kind, "x64-rdtsc")) {
    const d0 = xaBeX64IsaDstXloc(dsts, 0n, locMap, vmap, fr);
    const __th_1 = st;
    const __th_2 = xaBeX64Emit([68n], __th_1);
    const __th_3 = xaBeX64Emit([34n, 2n, 32n], __th_2);
    const __th_4 = xaBeX64Emit([25n, 0n, 2n], __th_3);
    return xaBeX64StoreGpr(d0, 0n, __th_4);
  } else if ((al_equal(kind, "x64-rdrand") || al_equal(kind, "x64-rdseed"))) {
    const d0 = xaBeX64IsaDstXloc(dsts, 0n, locMap, vmap, fr);
    const d1 = xaBeX64IsaDstXloc(dsts, 1n, locMap, vmap, fr);
    const op = (al_equal(kind, "x64-rdrand") ? 235n : 236n);
    const __th_1 = st;
    const __th_2 = xaBeX64Emit([op, 0n], __th_1);
    const __th_3 = xaBeX64Emit([140n, "b", 2n], __th_2);
    const __th_4 = xaBeX64Emit([141n, 2n], __th_3);
    const __th_5 = xaBeX64Emit([1n, 11n, 2n], __th_4);
    const __th_6 = xaBeX64Emit([61n, 11n], __th_5);
    const __th_7 = xaBeX64Emit([26n, 0n, 11n], __th_6);
    const __th_8 = xaBeX64Emit([1n, 11n, 2n], __th_7);
    const __th_9 = xaBeX64StoreGpr(d0, 0n, __th_8);
    return xaBeX64StoreGpr(d1, 11n, __th_9);
  } else if (al_equal(kind, "x64-cpuid")) {
    const d0 = xaBeX64IsaDstXloc(dsts, 0n, locMap, vmap, fr);
    const d1 = xaBeX64IsaDstXloc(dsts, 1n, locMap, vmap, fr);
    const d2 = xaBeX64IsaDstXloc(dsts, 2n, locMap, vmap, fr);
    const d3 = xaBeX64IsaDstXloc(dsts, 3n, locMap, vmap, fr);
    const t0 = xaBeX64FrTmp0(fr);
    const t1 = xaBeX64FrTmp1(fr);
    const t2 = xaBeX64FrTmp2(fr);
    const __th_1 = st;
    const __th_2 = xaBeX64LoadOpGpr(nth(1n, args), 11n, locMap, vmap, fr, null, dataMap, __th_1);
    const __th_3 = xaBeX64LoadOpGpr(nth(0n, args), 0n, locMap, vmap, fr, null, dataMap, __th_2);
    const __th_4 = xaBeX64Emit([1n, 1n, 11n], __th_3);
    const __th_5 = xaBeX64Emit([3n, 5n, t0, 3n], __th_4);
    const __th_6 = xaBeX64Emit([103n], __th_5);
    const __th_7 = xaBeX64Emit([1n, 11n, 3n], __th_6);
    const __th_8 = xaBeX64Emit([2n, 3n, 5n, t0], __th_7);
    const __th_9 = xaBeX64Emit([3n, 5n, t2, 11n], __th_8);
    const __th_10 = xaBeX64Emit([3n, 5n, t0, 1n], __th_9);
    const __th_11 = xaBeX64Emit([3n, 5n, t1, 2n], __th_10);
    const __th_12 = xaBeX64StoreGpr(d0, 0n, __th_11);
    const __th_13 = xaBeX64Emit([2n, 11n, 5n, t2], __th_12);
    const __th_14 = xaBeX64StoreGpr(d1, 11n, __th_13);
    const __th_15 = xaBeX64Emit([2n, 11n, 5n, t0], __th_14);
    const __th_16 = xaBeX64StoreGpr(d2, 11n, __th_15);
    const __th_17 = xaBeX64Emit([2n, 11n, 5n, t1], __th_16);
    return xaBeX64StoreGpr(d3, 11n, __th_17);
  } else if (al_equal(kind, "x64-hlt")) {
    return xaBeX64Emit([237n], st);
  } else {
    throw new Error(("xa_be_x64: unsupported or wrong-arch l.isa kind: " + kind));
  }
}

/** Concatenate a list of raw byte integers into a binary string for `(ascii ...)`. */
// local
function xaMdBytesLoop(bs: unknown, acc: unknown): unknown {
  if ((bs === null)) {
    return bytesConcat(reverse(acc));
  } else {
    return xaMdBytesLoop(tail(bs), cons(bytesByte(head(bs)), acc));
  }
}

/** Emit raw x86-64 instruction bytes onto an xa-asm accumulator. */
// local
function xaMdEmitBytes(acc: unknown, bs: unknown): unknown {
  return xaAsm(acc, ascii(xaMdBytesLoop(bs, null)));
}

/** Store a list of 32-bit little-endian words to `[rsp + off]` using scratch GPR `tmp`. */
// local
function xaMdStoreU32s(acc: unknown, tmp: unknown, off: unknown, ws: unknown): unknown {
  if ((ws === null)) {
    return acc;
  } else {
    return xaMdStoreU32s(xaAsm(acc, movRi(tmp, head(ws)), movMr32(4n, off, tmp)), tmp, (off + 4n), tail(ws));
  }
}

/** Materialize a 128-bit constant via instructions into `[rsp + off]` and load into `xmm` (clobbers `tmp`). */
// local
function xaMdLoadXmm128(acc: unknown, xmm: unknown, tmp: unknown, off: unknown, ws: unknown): unknown {
  return xaAsm(xaMdStoreU32s(acc, tmp, off, ws), movdquXm(xmm, 4n, off));
}

/** Materialize a 256-bit constant via instructions into `[rsp + off]` and load into `ymm` (clobbers `tmp`). */
// local
function xaMdLoadYmm256(acc: unknown, ymm: unknown, tmp: unknown, off: unknown, ws: unknown): unknown {
  return xaAsm(xaMdStoreU32s(acc, tmp, off, ws), vmovdquYm(ymm, 4n, off));
}

/** Compute optional REX prefix (0 when unnecessary) for two register indices (reg, rm). */
// local
function xaMdRex(reg: unknown, rm: unknown): unknown {
  const r = ((reg >= 8n) ? 4n : 0n);
  const b = ((rm >= 8n) ? 1n : 0n);
  if (((r === 0n) && (b === 0n))) {
    return 0n;
  } else {
    return (64n + r + b);
  }
}

/** Compute register-to-register ModRM byte (`11 reg[2:0] rm[2:0]`). */
// local
function xaMdModrm(reg: unknown, rm: unknown): unknown {
  return (192n + (al_mod(reg, 8n) * 8n) + al_mod(rm, 8n));
}

/** Emit `66 [REX] 0F opc2 ModRM` (pand=0xDB, pmaddwd=0xF5, psadbw=0xF6). */
// local
function xaMdSse2(acc: unknown, opc2: unknown, dst: unknown, src: unknown): unknown {
  const rex = xaMdRex(dst, src);
  const m = xaMdModrm(dst, src);
  return xaMdEmitBytes(acc, ((rex === 0n) ? [102n, 15n, opc2, m] : [102n, rex, 15n, opc2, m]));
}

/** Emit `66 [REX] 0F 38 opc3 ModRM` (pmaddubsw=0x04). */
// local
function xaMdSse38(acc: unknown, opc3: unknown, dst: unknown, src: unknown): unknown {
  const rex = xaMdRex(dst, src);
  const m = xaMdModrm(dst, src);
  return xaMdEmitBytes(acc, ((rex === 0n) ? [102n, 15n, 56n, opc3, m] : [102n, rex, 15n, 56n, opc3, m]));
}

/** Emit `pclmulqdq dst, src, imm8` (`66 [REX] 0F 3A 44 ModRM imm8`). */
// local
function xaMdPclmul(acc: unknown, dst: unknown, src: unknown, imm: unknown): unknown {
  const rex = xaMdRex(dst, src);
  const m = xaMdModrm(dst, src);
  return xaMdEmitBytes(acc, ((rex === 0n) ? [102n, 15n, 58n, 68n, m, imm] : [102n, rex, 15n, 58n, 68n, m, imm]));
}

/** Emit `66 [REX.B] 0F opc /ext dst, imm8` (pslld=0x72/6, psrldq=0x73/3). */
// local
function xaMdSseShift(acc: unknown, opc: unknown, ext: unknown, dst: unknown, imm: unknown): unknown {
  const rex = xaMdRex(0n, dst);
  const m = xaMdModrm(ext, dst);
  return xaMdEmitBytes(acc, ((rex === 0n) ? [102n, 15n, opc, m, imm] : [102n, rex, 15n, opc, m, imm]));
}

/**
 * Emit a 3-byte VEX instruction (pp=66) with explicit W, L, map (1=0F, 2=0F38, 3=0F3A), vvvv, opcode, reg, rm,
 * and optional trailing imm8 (`imm < 0` omits imm8).
 */
// local
function xaMdVex(acc: unknown, mmmmm: unknown, w: unknown, l: unknown, vvvv: unknown, opc: unknown, reg: unknown, rm: unknown, imm: unknown): unknown {
  const rInv = ((reg >= 8n) ? 0n : 128n);
  const bInv = ((rm >= 8n) ? 0n : 32n);
  const b1 = (rInv + 64n + bInv + mmmmm);
  const b2 = ((w * 128n) + ((15n - vvvv) * 8n) + (l * 4n) + 1n);
  const m = xaMdModrm(reg, rm);
  return xaMdEmitBytes(acc, ((imm < 0n) ? [196n, b1, b2, opc, m] : [196n, b1, b2, opc, m, imm]));
}

/**
 * Emit `rt_media_hw_probe(rdi=envp) -> rax`: bit 0 = 1 (probed), bit 1 = PCLMULQDQ, bit 2 = AVX2, bit 3 = SSSE3,
 * bit 4 = VPCLMULQDQ (+ AVX2 + OSXSAVE YMM + PCLMULQDQ). `ALIEN_NO_HW_MEDIA=1` forces 1 (portable fallback only);
 * `=2` clears AVX2 + VPCLMULQDQ (bits 2, 4) for SSE-only paths; `=3` clears VPCLMULQDQ (bit 4) only.
 */
// local
function xaRtMediaProbeX64Ir(): unknown {
  return reverse(
    xaAsm(
      null,
      label("rt_media_hw_probe"),
      movRi(6n, -1n),
      cmpRi(7n, 0n),
      jcc("e", 5n),
      subRi(4n, 24n),
      movRi(0n, 1162431553n),
      movMr32(4n, 0n, 0n),
      movRi(0n, 1330536270n),
      movMr32(4n, 4n, 0n),
      movRi(0n, 1599555679n),
      movMr32(4n, 8n, 0n),
      movRi(0n, 1229210957n),
      movMr32(4n, 12n, 0n),
      movRi(0n, 65n),
      movMr8(4n, 16n, 0n),
      movRi(0n, 61n),
      movMr8(4n, 17n, 0n),
      movRr(8n, 7n),
      label(1n),
      movRm(9n, 8n, 0n),
      cmpRi(9n, 0n),
      jcc("e", 4n),
      addRi(8n, 8n),
      movRr(10n, 4n),
      movRi(11n, 18n),
      label(2n),
      cmpRi(11n, 0n),
      jcc("e", 3n),
      movzxRm8(0n, 9n, 0n),
      movzxRm8(2n, 10n, 0n),
      cmpRr(0n, 2n),
      jcc("ne", 1n),
      addRi(9n, 1n),
      addRi(10n, 1n),
      subRi(11n, 1n),
      jmp(2n),
      label(3n),
      movzxRm8(0n, 9n, 0n),
      cmpRi(0n, 0n),
      jcc("e", 1n),
      movzxRm8(2n, 9n, 1n),
      cmpRi(2n, 0n),
      jcc("ne", 1n),
      cmpRi(0n, 49n),
      jcc("e", 9n),
      cmpRi(0n, 50n),
      jcc("e", 10n),
      cmpRi(0n, 51n),
      jcc("ne", 1n),
      movRi(6n, -17n),
      jmp(4n),
      label(10n),
      movRi(6n, -21n),
      jmp(4n),
      label(9n),
      addRi(4n, 24n),
      movRi(0n, 1n),
      ret(),
      label(4n),
      addRi(4n, 24n),
      label(5n),
      push(3n),
      movRi(8n, 1n),
      xorRr(0n, 0n),
      cpuid(),
      movRr(11n, 0n),
      cmpRi(11n, 1n),
      jcc("b", 8n),
      movRi(0n, 1n),
      xorRr(1n, 1n),
      cpuid(),
      movRr(9n, 1n),
      testRi(9n, 2n),
      jcc("e", 6n),
      orRi(8n, 2n),
      label(6n),
      testRi(9n, 512n),
      jcc("e", 7n),
      orRi(8n, 8n),
      label(7n),
      cmpRi(11n, 7n),
      jcc("b", 8n),
      movRr(10n, 9n),
      andRi(10n, 402653184n),
      cmpRi(10n, 402653184n),
      jcc("ne", 8n),
      xorRr(1n, 1n),
      xgetbv(),
      andRi(0n, 6n),
      cmpRi(0n, 6n),
      jcc("ne", 8n),
      movRi(0n, 7n),
      xorRr(1n, 1n),
      cpuid(),
      testRi(3n, 32n),
      jcc("e", 8n),
      orRi(8n, 4n),
      testRi(1n, 1024n),
      jcc("e", 8n),
      testRi(8n, 2n),
      jcc("e", 8n),
      orRi(8n, 16n),
      label(8n),
      andRr(8n, 6n),
      pop(3n),
      movRr(0n, 8n),
      ret()
    )
  );
}

/** Horizontally reduce 8x u32 lanes of `ymm` (0 or 1) into zero-extended 32-bit GPR `dst` (8 or 9) via VEX ops. */
// local
function xaMdAdlerAvxHsum(acc: unknown, ymm: unknown, dst: unknown): unknown {
  const a0 = xaMdVex(acc, 3n, 0n, 1n, 0n, 57n, ymm, 7n, 1n);
  const a1 = xaMdVex(a0, 1n, 0n, 0n, ymm, 254n, ymm, 7n, -1n);
  const a2 = xaMdVex(a1, 1n, 0n, 0n, 0n, 112n, 7n, ymm, 238n);
  const a3 = xaMdVex(a2, 1n, 0n, 0n, ymm, 254n, ymm, 7n, -1n);
  const a4 = xaMdVex(a3, 1n, 0n, 0n, 0n, 112n, 7n, ymm, 85n);
  const a5 = xaMdVex(a4, 1n, 0n, 0n, ymm, 254n, ymm, 7n, -1n);
  return xaMdVex(a5, 1n, 0n, 0n, 0n, 126n, ymm, dst, -1n);
}

/** Emit the AVX2 32-byte/iter body of `rt_adler32_hw` (r8=a, r9=b, rsi=ptr, rdx=len32 > 0); jumps to label 9 on exit. */
// local
function xaMdAdlerAvxOnto(acc: unknown): unknown {
  const a0 = xaMdLoadYmm256(acc, 4n, 0n, 0n, [488513312n, 421141276n, 353769240n, 286397204n, 219025168n, 151653132n, 84281096n, 16909060n]);
  const a1 = xaMdLoadYmm256(a0, 5n, 0n, 0n, [65537n, 65537n, 65537n, 65537n, 65537n, 65537n, 65537n, 65537n]);
  const a2 = xaAsm(
    a1,
    vpxorYyy(6n, 6n, 6n),
    label(1n),
    movRr(10n, 2n),
    shrRi(10n, 5n),
    movRi(11n, 128n),
    cmpRr(10n, 11n),
    cmovcc("a", 10n, 11n),
    movRr(11n, 10n),
    shlRi(11n, 5n),
    subRr(2n, 11n)
  );
  const a3 = xaAsm(
    xaMdVex(xaMdVex(a2, 1n, 1n, 0n, 0n, 110n, 0n, 8n, -1n), 1n, 1n, 0n, 0n, 110n, 1n, 9n, -1n),
    vpxorYyy(2n, 2n, 2n),
    label(2n),
    vmovdquYm(3n, 6n, 0n),
    vpadddYyy(2n, 2n, 0n)
  );
  const a4 = xaMdVex(a3, 1n, 0n, 1n, 3n, 246n, 7n, 6n, -1n);
  const a5 = xaMdVex(xaMdVex(xaAsm(a4, vpadddYyy(0n, 0n, 7n)), 2n, 0n, 1n, 3n, 4n, 3n, 4n, -1n), 1n, 0n, 1n, 3n, 245n, 3n, 5n, -1n);
  const a6 = xaAsm(a5, vpadddYyy(1n, 1n, 3n), addRi(6n, 32n), subRi(10n, 1n), jcc("ne", 2n));
  const a7 = xaAsm(xaMdVex(a6, 1n, 0n, 1n, 2n, 114n, 6n, 2n, 5n), vpadddYyy(1n, 1n, 2n));
  const a8 = xaMdAdlerAvxHsum(xaMdAdlerAvxHsum(a7, 0n, 8n), 1n, 9n);
  return xaAsm(
    a8,
    movRr(1n, 2n),
    movRi(11n, 65521n),
    movRr(0n, 8n),
    xorRr(2n, 2n),
    divR(11n),
    movRr(8n, 2n),
    movRr(0n, 9n),
    xorRr(2n, 2n),
    divR(11n),
    movRr(9n, 2n),
    movRr(2n, 1n),
    cmpRi(2n, 0n),
    jcc("ne", 1n),
    vzeroupper(),
    jmp(9n)
  );
}

/** Emit the SSSE3 16-byte/iter body of `rt_adler32_hw` (label 5 entry, r8=a, r9=b, rsi=ptr, rdx=len16 > 0). */
// local
function xaMdAdlerSsse3Onto(acc: unknown): unknown {
  const a0 = xaMdLoadXmm128(xaAsm(acc, label(5n)), 4n, 0n, 0n, [219025168n, 151653132n, 84281096n, 16909060n]);
  const a1 = xaMdLoadXmm128(a0, 5n, 0n, 0n, [65537n, 65537n, 65537n, 65537n]);
  const a2 = xaAsm(
    a1,
    pxorXx(6n, 6n),
    label(6n),
    movRr(10n, 2n),
    shrRi(10n, 4n),
    movRi(11n, 128n),
    cmpRr(10n, 11n),
    cmovcc("a", 10n, 11n),
    movRr(11n, 10n),
    shlRi(11n, 4n),
    subRr(2n, 11n),
    movqXr(0n, 8n),
    movqXr(1n, 9n),
    pxorXx(2n, 2n),
    label(7n),
    movdquXm(3n, 6n, 0n),
    padddXx(2n, 0n),
    movdqaXx(7n, 3n)
  );
  const a3 = xaMdSse2(xaMdSse38(xaAsm(xaMdSse2(a2, 246n, 7n, 6n), padddXx(0n, 7n)), 4n, 3n, 4n), 245n, 3n, 5n);
  const a4 = xaAsm(
    xaMdSseShift(xaAsm(a3, padddXx(1n, 3n), addRi(6n, 16n), subRi(10n, 1n), jcc("ne", 7n)), 114n, 6n, 2n, 4n),
    padddXx(1n, 2n),
    pshufdXxi(7n, 0n, 238n),
    padddXx(0n, 7n),
    pshufdXxi(7n, 0n, 85n),
    padddXx(0n, 7n)
  );
  const a5 = xaMdEmitBytes(a4, [102n, 65n, 15n, 126n, 192n]);
  const a6 = xaAsm(a5, pshufdXxi(7n, 1n, 238n), padddXx(1n, 7n), pshufdXxi(7n, 1n, 85n), padddXx(1n, 7n));
  const a7 = xaMdEmitBytes(a6, [102n, 65n, 15n, 126n, 201n]);
  return xaAsm(
    a7,
    movRr(1n, 2n),
    movRi(11n, 65521n),
    movRr(0n, 8n),
    xorRr(2n, 2n),
    divR(11n),
    movRr(8n, 2n),
    movRr(0n, 9n),
    xorRr(2n, 2n),
    divR(11n),
    movRr(9n, 2n),
    movRr(2n, 1n),
    cmpRi(2n, 0n),
    jcc("ne", 6n)
  );
}

/**
 * Emit `rt_adler32_hw(rdi=state_u32, rsi=ptr, rdx=len, rcx=mode) -> rax=state_u32`.
 * mode == 2 runs AVX2 32B/iter (len % 32 == 0, len >= 32); mode == 1 runs SSSE3 16B/iter (len % 16 == 0, len >= 16).
 */
// local
function xaRtAdler32X64Ir(): unknown {
  const a0 = xaAsm(
    null,
    label("rt_adler32_hw"),
    subRi(4n, 40n),
    movRr(8n, 7n),
    andRi(8n, 65535n),
    movRr(9n, 7n),
    shrRi(9n, 16n),
    andRi(9n, 65535n),
    cmpRi(1n, 2n),
    jcc("ne", 5n)
  );
  const a1 = xaMdAdlerSsse3Onto(xaMdAdlerAvxOnto(a0));
  return reverse(xaAsm(a1, label(9n), shlRi(9n, 16n), orRr(9n, 8n), movRr(0n, 9n), addRi(4n, 40n), ret()));
}

/** Dispatch hand-assembled x86-64 SysV `x64-hw-leaf` runtime leaves by routine name. */
export function xaX64MediaLeafIr(fname: unknown): unknown {
  const r4 = xaX64R4MediaLeafIr(fname);
  if ((!(r4 === null))) {
    return r4;
  } else if (al_equal(fname, "rt_media_hw_probe")) {
    return xaRtMediaProbeX64Ir();
  } else if (al_equal(fname, "rt_crc32_ieee_hw")) {
    return xaX64Crc32IeeeIr();
  } else if (al_equal(fname, "rt_adler32_hw")) {
    return xaRtAdler32X64Ir();
  } else {
    throw new Error(("xa-x64-media-leaf-ir: unknown x64-hw-leaf " + fname));
  }
}

/** Shift every numeric local label (0=label, 5=jcc, 7=jmp) in a media leaf IR by `base` so labels stay unique across chunks. */
// local
function xaMdRebaseLbls(ir: unknown, base: unknown, acc: unknown): unknown {
  if ((ir === null)) {
    return reverse(acc);
  } else {
    const ins = head(ir);
    const op = head(ins);
    const ni = ((((op === 0n) || (op === 7n)) && numberp(nth(1n, ins))) ? [op, al_wrap((base + nth(1n, ins)))] : (((op === 5n) && numberp(nth(2n, ins))) ? [op, nth(1n, ins), al_wrap((base + nth(2n, ins)))] : ins));
    return xaMdRebaseLbls(tail(ir), base, cons(ni, acc));
  }
}

/** Compile one `x64-hw-leaf` media routine, reserving 2048 unique numeric labels in `cmod` so XAO and .o bundles never collide. */
export function xaX64CompileMediaLeaf(fname: unknown, cmod: unknown): unknown {
  const bl = xaBeX64ReserveBlkLbls(2048n, cmod);
  const base = head(bl);
  const cmod2 = tail(bl);
  const cmod3 = (al_equal(fname, "rt_r5_vp8_lpf_hw") ? xaR5xVp8P4ShufData(cmod2) : cmod2);
  const ir = xaMdRebaseLbls(xaX64MediaLeafIr(fname), base, null);
  return xaAirOk([ir, cmod3, [0n, 0n, 0n, sym("fast"), [null, 0n, true, 0n]]]);
}

/** Emit one 4-round Intel SHA-NI SHA-1 group g (0..19) with interleaved message-schedule expansion onto reversed acc. */
// local
function xaBeX64Sha1Group(g: unknown, acc: unknown): unknown {
  const m0 = (3n + (g & 3n));
  const m1 = (3n + ((g + 1n) & 3n));
  const m2 = (3n + ((g + 2n) & 3n));
  const m3 = (3n + ((g + 3n) & 3n));
  const eCur = (((g & 1n) === 0n) ? 1n : 2n);
  const eNxt = (((g & 1n) === 0n) ? 2n : 1n);
  const imm = al_div(g, 5n);
  const a1 = ((g < 4n) ? cons([156n, m0, 9n], cons([81n, m0, 6n, (g * 16n)], acc)) : acc);
  const a2 = ((g === 0n) ? cons([154n, 1n, 3n], a1) : cons([240n, eCur, m0], a1));
  const a3 = cons([152n, eNxt, 0n], a2);
  const a4 = (((g >= 3n) && (g <= 18n)) ? cons([242n, m1, m0], a3) : a3);
  const a5 = cons([239n, 0n, eCur, imm], a4);
  const a6 = (((g >= 1n) && (g <= 16n)) ? cons([241n, m3, m0], a5) : a5);
  if (((g >= 2n) && (g <= 17n))) {
    return cons([168n, m2, m0], a6);
  } else {
    return a6;
  }
}

/** Tail-recursively emit all 20 4-round SHA-NI SHA-1 groups (rounds 0..79). */
// local
function xaBeX64Sha1Groups(g: unknown, acc: unknown): unknown {
  if ((g >= 20n)) {
    return acc;
  } else {
    return xaBeX64Sha1Groups((g + 1n), xaBeX64Sha1Group(g, acc));
  }
}

/**
 * Emit the frameless x86-64 SHA-NI multi-block SHA-1 leaf `rt_sha1_blocks_shani(rdi=st_u32x5, rsi=msg, rdx=nblks)`;
 * preserves all callee-saved registers and zeroes rax and xmm0..xmm9 before returning.
 */
export function xaBeX64Sha1HwIr(lbl: unknown, lLp: unknown, lRet: unknown): unknown {
  const __th_1 = [
    [152n, 8n, 1n],
    [152n, 7n, 0n],
    [0n, lLp],
    [155n, 9n, 9n, 27n],
    [180n, 9n, "m4b_shani_shuf"],
    [155n, 1n, 1n, 21n],
    [79n, 1n, 0n],
    [135n, 0n, 7n, 16n],
    [155n, 0n, 0n, 27n],
    [81n, 0n, 7n, 0n],
    [5n, "le", lRet],
    [10n, 2n, 0n],
    [0n, lbl]
  ];
  const __th_2 = xaBeX64Sha1Groups(0n, __th_1);
  const __th_3 = xaRevPrepend(
    [
      [240n, 1n, 8n],
      [154n, 0n, 7n],
      [11n, 6n, 64n],
      [12n, 2n, 1n],
      [5n, "ne", lLp],
      [155n, 0n, 0n, 27n],
      [151n, 7n, 0n, 0n],
      [155n, 1n, 1n, 27n],
      [80n, 0n, 1n],
      [136n, 7n, 16n, 0n],
      [163n, 0n, 0n],
      [168n, 0n, 0n],
      [168n, 1n, 1n],
      [168n, 2n, 2n],
      [168n, 3n, 3n],
      [168n, 4n, 4n],
      [168n, 5n, 5n],
      [168n, 6n, 6n],
      [168n, 7n, 7n],
      [168n, 8n, 8n],
      [168n, 9n, 9n],
      [0n, lRet],
      [21n]
    ],
    __th_2
  );
  return reverse(__th_3);
}

/** Materialize the exact fallback as a normal ABI call, not an instruction-selection side effect. */
// local
function xaBeX64FpxCold(ins: unknown, ds: unknown, ptr: unknown, raw: unknown, ret: unknown): unknown {
  const op = xaAirInstOp(ins);
  const ty = xaAirVDstType(head(ds));
  const packed = xaAirVVecTypeP(ty);
  const nm = xaAirFpxSoftHelper(
    op,
    (al_truthy(packed) ? al_str(nth(1n, ty)) : al_str(ty)),
    (al_truthy(packed) ? nth(2n, ty) : 1n)
  );
  const _ok = (al_truthy(nm) ? true : (() => { throw new Error(("no x64 FP software helper for " + op)); })());
  if (al_truthy(packed)) {
    return xaBeX64FpxScratch(ins, ds, ptr, raw, ret, nm);
  } else {
    return [
      xaAirMkInst(
        ds,
        "call.rt",
        cons([sym("imm-sym"), nm], xaAirInstArgs(ins)),
        null,
        xaAirInstSrc(ins),
        [["nogc", true]]
      )
    ];
  }
}

/** Pass a dispatch-arm result to the original SSA destination, now a parameter of the join block. */
// local
function xaBeX64FpxJump(join: unknown, value: unknown): unknown {
  return xaAirMkTerm("jump", [[sym("blk-ref"), join, [[sym("var"), value]]]], null, null);
}

/**
 * Append the guard and two arms, retaining the original block's entry identity and its handler/cold metadata. The
 * guard reads `feature`'s cached flag right before its test, so no call separates them (byte-grounded guard dataflow).
 */
// local
function xaBeX64FpxSplit(ins: unknown, marker: unknown, fn: unknown, n: unknown, blk: unknown, rev: unknown, out: unknown, feature: unknown): unknown {
  const r = xaBeX64FpxFresh("w13f_", n, fn);
  const h = xaBeX64FpxFresh("w13h_", tail(r), fn);
  const c = xaBeX64FpxFresh("w13c_", tail(h), fn);
  const j = xaBeX64FpxFresh("w13j_", tail(c), fn);
  const hv = xaBeX64FpxFresh("w13hv_", tail(j), fn);
  const cv = xaBeX64FpxFresh("w13cv_", tail(hv), fn);
  const p = xaBeX64FpxFresh("w13p_", tail(cv), fn);
  const raw = xaBeX64FpxFresh("w13raw_", tail(p), fn);
  const g = xaBeX64FpxFresh("w13g_", tail(raw), fn);
  const q = xaBeX64FpxFresh("w13q_", tail(g), fn);
  const qp = xaBeX64FpxFresh("w13qp_", tail(q), fn);
  const n1 = tail(qp);
  const ds = xaAirInstDsts(ins);
  const ty = xaAirVDstType(head(ds));
  const ha = [[head(hv), ty]];
  const ca = [[head(cv), ty]];
  const src = xaAirInstSrc(ins);
  const attrs = xaAirBlkAttrs(blk);
  const test = xaAirMkInst(
    [[head(r), "b1"]],
    "l.ne",
    [[sym("var"), head(g)], [sym("imm-i"), 0n]],
    null,
    null,
    null
  );
  const tm = xaAirMkTerm(
    "br",
    [[sym("var"), head(r)], [sym("blk-ref"), head(h), null], [sym("blk-ref"), head(c), null]],
    src,
    null
  );
  const entry = xaAirMkBlk(
    -1n,
    xaAirBlkName(blk),
    xaAirBlkParams(blk),
    xaAirListToVec(reverse(cons(test, cons(xaBeX64FpxRead(head(g), feature), rev)))),
    tm,
    attrs
  );
  const hot = xaAirMkBlk(
    -1n,
    head(h),
    null,
    [xaAirMkInst(ha, xaAirInstOp(ins), xaAirInstArgs(ins), null, src, [[marker]])],
    xaBeX64FpxJump(head(j), head(hv)),
    null
  );
  const cold = xaAirMkBlk(
    -1n,
    head(c),
    null,
    xaAirListToVec(xaBeX64FpxCold(ins, ca, head(p), head(raw), cons(head(q), head(qp)))),
    xaBeX64FpxJump(head(j), head(cv)),
    ["cold"]
  );
  const join = xaAirMkBlk(
    -1n,
    head(j),
    ds,
    null,
    xaAirBlkTerm(blk),
    (al_truthy(xaAirVHasAttrP(attrs, "cold")) ? ["cold"] : null)
  );
  return [join, n1, cons(cold, cons(hot, cons(entry, out)))];
}

/** Scalarize sub-128-bit FP vectors, exposing each fused lane to legalization: `(vec n lane-insts stores)`, reversed. */
// local
function xaBeX64FpxLanes(ins: unknown, fn: unknown, lane: unknown, ety: unknown, nb: unknown, p: unknown, n: unknown, rev: unknown, stores: unknown): unknown {
  if ((al_wrap((lane * nb)) >= xaBeX64FpxWidth(ins))) {
    return [n, rev, stores];
  } else {
    const a = xaBeX64FpxFresh("w13a_", n, fn);
    const b = xaBeX64FpxFresh("w13b_", tail(a), fn);
    const c = xaBeX64FpxFresh("w13d_", tail(b), fn);
    const r = xaBeX64FpxFresh("w13r_", tail(c), fn);
    const args = xaAirInstArgs(ins);
    const ty = [sym("imm-type"), ety];
    const idx = [sym("imm-i"), lane];
    const ia = xaAirMkInst([[head(a), ety]], "v.extract", [ty, head(args), idx], null, null, null);
    const ib = xaAirMkInst([[head(b), ety]], "v.extract", [ty, nth(1n, args), idx], null, null, null);
    const ic = xaAirMkInst([[head(c), ety]], "v.extract", [ty, nth(2n, args), idx], null, null, null);
    const rv = [sym("var"), head(r)];
    const f = xaAirMkInst(
      [[head(r), ety]],
      "l.fma",
      [[sym("var"), head(a)], [sym("var"), head(b)], [sym("var"), head(c)]],
      null,
      xaAirInstSrc(ins),
      null
    );
    const s = xaAirMkInst(null, "l.store", [ty, p, [sym("imm-i"), al_wrap((lane * nb))], rv], null, null, null);
    return xaBeX64FpxLanes(ins, fn, al_wrap((lane + 1n)), ety, nb, p, tail(r), cons(f, cons(ic, cons(ib, cons(ia, rev)))), cons(s, stores));
  }
}

/**
 * Reserve a new stack slot per scalarized vector so the final reload can recover the original vector result. The slot
 * is taken after every lane is fused, so its address never lives across a lane's software fallback call.
 */
// local
function xaBeX64FpxScalarize(ins: unknown, fn: unknown, n: unknown): unknown {
  const ds = xaAirInstDsts(ins);
  const ty = xaAirVDstType(head(ds));
  const ety = al_str(nth(1n, ty));
  const p = xaBeX64FpxFresh("w13p_", n, fn);
  const v = [sym("var"), head(p)];
  const alloc = xaAirMkInst([[head(p), "ptr"]], "l.alloca", [[sym("imm-i"), 16n]], null, null, null);
  const r = xaBeX64FpxLanes(ins, fn, 0n, ety, (al_equal(ety, "f32") ? 4n : 8n), v, tail(p), null, null);
  const ld = xaAirMkInst(ds, "v.load", [[sym("imm-type"), ty], v, [sym("imm-i"), 0n]], null, null, null);
  return cons(
    al_at(r, 0n),
    xaAppendFast(reverse(al_at(r, 1n)), cons(alloc, xaAppendFast(reverse(al_at(r, 2n)), [ld])))
  );
}

/** Consume one original block's instructions, splicing in cold calls and SSA joins as necessary. */
// local
function xaBeX64FpxRewrite(is: unknown, fn: unknown, blk: unknown, flags: unknown, n: unknown, rev: unknown, out: unknown): unknown {
  if ((is === null)) {
    return [
      n,
      cons(
        xaAirMkBlk(
          -1n,
          xaAirBlkName(blk),
          xaAirBlkParams(blk),
          xaAirListToVec(reverse(rev)),
          xaAirBlkTerm(blk),
          xaAirBlkAttrs(blk)
        ),
        out
      )
    ];
  } else {
    const ins = head(is);
    const op = xaAirInstOp(ins);
    const w = xaBeX64FpxWidth(ins);
    const marker = xaBeX64FpxMarker(op, w);
    if (al_truthy(marker)) {
      const r = xaBeX64FpxSplit(ins, marker, fn, n, blk, rev, out, al_at(flags, (al_equal(marker, "f16c") ? 1n : (al_equal(marker, "sse41") ? 2n : 0n))));
      return xaBeX64FpxRewrite(tail(is), fn, al_at(r, 0n), flags, al_at(r, 1n), null, al_at(r, 2n));
    } else if (((w > 0n) && (w < 16n))) {
      const r = xaBeX64FpxScalarize(ins, fn, n);
      return xaBeX64FpxRewrite(xaAppendFast(tail(r), tail(is)), fn, blk, flags, head(r), rev, out);
    } else if (((w > 0n) && (!(w === 32n)))) {
      throw new Error("x64 FP FMA vector width is not representable");
    } else {
      return xaBeX64FpxRewrite(tail(is), fn, blk, flags, n, cons(ins, rev), out);
    }
  }
}

/** Cache definitions needed to recognize both direct CPU queries and compares with a folded offset-zero load. */
// local
function xaBeX64FpxDefs(bs: unknown, b: unknown, i: unknown, defs: unknown, mask: unknown): unknown {
  if ((b >= xaAirVNblks(bs))) {
    return cons(defs, mask);
  } else {
    const is = xaAirBlkInsts(xaAirVBlkAt(bs, b));
    if ((i >= xaAirVNinsts(is))) {
      return xaBeX64FpxDefs(bs, al_wrap((b + 1n)), 0n, defs, mask);
    } else {
      const in_ = xaAirVInstAt(is, i);
      const op = xaAirInstOp(in_);
      const w = xaBeX64FpxWidth(in_);
      const marker = xaBeX64FpxMarker(op, w);
      const d = (
        (al_equal(op, "l.ne") || al_equal(op, "l.eq") || al_equal(op, "l.cpu.has"))
          ? xaSbPut(xaAirVDstName(head(xaAirInstDsts(in_))), in_, defs)
          : defs
      );
      const bit = (al_equal(marker, "f16c") ? 2n : (al_equal(marker, "sse41") ? 8n : ((al_truthy(marker) || ((w > 0n) && (w < 16n))) ? 1n : ((al_equal(op, "l.cpu.has") && al_truthy(xaBeX64CpuHasFlagP(xaAirInstArgs(in_)))) ? 4n : 0n))));
      return xaBeX64FpxDefs(bs, b, al_wrap((i + 1n)), d, (mask | (bit & (mask | 15n))));
    }
  }
}

/** Is this SSA operand the result of the canonical AVX2/FMA flag read? */
// local
function xaBeX64FpxAvxReadP(a: unknown, defs: unknown): unknown {
  const v = xaBeX64FpxVar(a);
  if ((v === null)) {
    return null;
  } else {
    const in_ = xaSbGetVal(v, defs);
    return (
      al_truthy(in_)
        ? (
          al_equal(xaAirInstOp(in_), "l.cpu.has")
            ? (() => {
              const f = xaAirVOpArg1(head(xaAirInstArgs(in_)));
              return (stringp(f) && al_equal(stringDowncase(f), "avx2-fma"));
            })()
            : null
        )
        : null
    );
  }
}

/** Return the proven edge's position in a branch, allowing either operand order in the zero comparison. */
// local
function xaBeX64FpxGuardEdge(tm: unknown, defs: unknown): unknown {
  const a = xaAirTermArgs(tm);
  const v = xaBeX64FpxVar(head(a));
  if (((v === null) || (!(al_equal(xaAirTermOp(tm), "br"))))) {
    return null;
  } else {
    const in_ = xaSbGetVal(v, defs);
    const op = (al_truthy(in_) ? xaAirInstOp(in_) : null);
    const as = (al_truthy(in_) ? xaAirInstArgs(in_) : null);
    if (al_truthy(xaBeX64FpxAvxReadP(head(a), defs))) {
      return 1n;
    } else if (((al_equal(op, "l.eq") || al_equal(op, "l.ne")) &&
      ((al_equal(head(as), [sym("imm-i"), 0n]) && al_truthy(xaBeX64FpxAvxReadP(nth(1n, as), defs))) ||
        (al_equal(nth(1n, as), [sym("imm-i"), 0n]) && al_truthy(xaBeX64FpxAvxReadP(head(as), defs)))))) {
      if (al_equal(op, "l.ne")) {
        return 1n;
      } else {
        return 2n;
      }
    } else {
      return null;
    }
  }
}

/** Compute reachability after removing feature-true edges. Handler entries are independent conservative roots. */
// local
function xaBeX64FpxUnproven(wl: unknown, seen: unknown, bs: unknown, bi: unknown, defs: unknown): unknown {
  if ((wl === null)) {
    return seen;
  } else {
    const b = head(wl);
    if (al_truthy(xaSbGetVal(b, seen))) {
      return xaBeX64FpxUnproven(tail(wl), seen, bs, bi, defs);
    } else {
      const blk = xaAirVBlkAt(bs, b);
      const tm = xaAirBlkTerm(blk);
      const edge = xaBeX64FpxGuardEdge(tm, defs);
      const succ = (
        al_truthy(edge)
          ? (() => {
            const r = nth(al_wrap((3n - edge)), xaAirTermArgs(tm));
            const k = xaSbGetVal(xaAirVOpArg1(r), bi);
            const is = xaAirBlkInsts(blk);
            const old = ((k === null) ? null : [k]);
            return xaAirOptBlkSuccsInsts(is, 0n, xaAirVNinsts(is), bi, old, null, (al_truthy(old) ? 1n : 0n));
          })()
          : xaAirOptBlkSuccs(blk, bi)
      );
      return xaBeX64FpxUnproven(xaAppendFast(succ, tail(wl)), xaSbPut(b, true, seen), bs, bi, defs);
    }
  }
}

/** Seed all exceptional entries, even if their only normal predecessor holds a proof. */
// local
function xaBeX64FpxEntries(bs: unknown, b: unknown, rev: unknown): unknown {
  if ((b >= xaAirVNblks(bs))) {
    return rev;
  } else {
    return xaBeX64FpxEntries(bs, al_wrap((b + 1n)), (al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(xaAirVBlkAt(bs, b)), "handler")) ? cons(b, rev) : rev));
  }
}

/** Record potential address references, independent of guard dominance. */
// local
function xaBeX64FpxSymbolRefs(a: unknown, rev: unknown): unknown {
  if ((a === null)) {
    return rev;
  } else {
    const o = head(a);
    const tag = xaAirVOpTag(o);
    if ((al_eq(tag, sym("imm-sym")) || al_eq(tag, sym("imm-data")))) {
      return xaBeX64FpxSymbolRefs(tail(a), cons(xaAirVOpArg1(o), rev));
    } else if (al_eq(tag, sym("blk-ref"))) {
      return xaBeX64FpxSymbolRefs(xaAppendFast(xaAirVOpArg2(o), tail(a)), rev);
    } else if (al_eq(tag, sym("sw-arm"))) {
      return xaBeX64FpxSymbolRefs(cons(xaAirVOpArg2(o), tail(a)), rev);
    } else {
      return xaBeX64FpxSymbolRefs(tail(a), rev);
    }
  }
}

/** Byte width of an AIR `(vec elem n)` type, or 0 for non-vector types. */
// local
function xaBeX64FpxVecBytes(ty: unknown): unknown {
  if ((!al_truthy(xaAirVVecTypeP(ty)))) {
    return 0n;
  } else {
    const e = al_str(nth(1n, ty));
    const n = nth(2n, ty);
    return al_wrap((n * ((al_equal(e, "f64") || al_equal(e, "i64") || al_equal(e, "u64")) ? 8n : ((al_equal(e, "f32") || al_equal(e, "i32") || al_equal(e, "u32")) ? 4n : ((al_equal(e, "i16") || al_equal(e, "u16") || al_equal(e, "f16")) ? 2n : ((al_equal(e, "i8") || al_equal(e, "u8")) ? 1n : 0n))))));
  }
}

/** True when a runtime AIR instruction uses a 256-bit (32-byte) vector type (AVX2 YMM), requiring `avx2-fma`. */
// local
function xaBeX64FpxAvx2SeedP(ins: unknown): unknown {
  const op = xaAirInstOp(ins);
  return (
    stringp(op)
      ? (
        (al_len(op) >= 2n)
          ? (
            (al_at(op, 0n) === 118n)
              ? (
                (al_at(op, 1n) === 46n)
                  ? (() => {
                    const ds = xaAirInstDsts(ins);
                    const as = xaAirInstArgs(ins);
                    return (
                      (pairp(ds) && al_bool((xaBeX64FpxVecBytes(xaAirVDstType(head(ds))) === 32n))) ||
                      (
                        pairp(as) &&
                        (
                          al_eq(xaAirVOpTag(head(as)), sym("imm-type")) &&
                          al_bool((xaBeX64FpxVecBytes(xaAirVOpArg1(head(as))) === 32n))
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
      : null
  );
}

/** Collect seeds, unproven direct calls, and forbidden address references from one program point. */
// local
function xaBeX64FpxSummaryOp(op: unknown, a: unknown, ins: unknown, unproven: unknown, runtime: unknown, r: unknown): unknown {
  const rt = (al_equal(op, "call.rt") || al_equal(op, "tailcall.rt"));
  const direct = (
    al_truthy(rt)
      ? rt
      : (
        al_equal(op, "call") ||
        (al_equal(op, "call.u") || (al_equal(op, "tailcall") || al_equal(op, "tailcall.u")))
      )
  );
  const target = (al_truthy(direct) ? xaAirVCalleeName(a) : null);
  const seed = (
    al_truthy(unproven)
      ? (
        al_truthy(ins)
          ? ((xaBeX64FpxWidth(ins) === 32n) ? true : (al_truthy(runtime) ? xaBeX64FpxAvx2SeedP(ins) : null))
          : null
      )
      : null
  );
  const cl = (al_truthy(unproven) ? (al_truthy((al_truthy(rt) ? rt : runtime)) ? target : null) : null);
  const refs = xaBeX64FpxSymbolRefs((al_truthy(target) ? tail(a) : a), al_at(r, 2n));
  if ((al_truthy(seed) || al_truthy(cl) || (!(al_eq(refs, al_at(r, 2n)))))) {
    return [al_or(al_at(r, 0n), () => seed), (al_truthy(cl) ? cons(target, al_at(r, 1n)) : al_at(r, 1n)), refs];
  } else {
    return r;
  }
}

/** Build the precondition summary without trusting labels, routine suffixes or already attached fpre attributes. */
// local
function xaBeX64FpxSummaryWalk(bs: unknown, b: unknown, i: unknown, unproven: unknown, reachable: unknown, runtime: unknown, r: unknown): unknown {
  if ((b >= xaAirVNblks(bs))) {
    return r;
  } else {
    const blk = xaAirVBlkAt(bs, b);
    const is = xaAirBlkInsts(blk);
    const u = (
      (reachable === null)
        ? true
        : al_or(xaSbGetVal(b, unproven), () => al_bool((!(al_truthy(xaSbGetVal(b, reachable))))))
    );
    if ((i >= xaAirVNinsts(is))) {
      const tm = xaAirBlkTerm(blk);
      return xaBeX64FpxSummaryWalk(bs, al_wrap((b + 1n)), 0n, unproven, reachable, runtime, xaBeX64FpxSummaryOp(xaAirTermOp(tm), xaAirTermArgs(tm), null, u, runtime, r));
    } else {
      const in_ = xaAirVInstAt(is, i);
      return xaBeX64FpxSummaryWalk(bs, b, al_wrap((i + 1n)), unproven, reachable, runtime, xaBeX64FpxSummaryOp(xaAirInstOp(in_), xaAirInstArgs(in_), in_, u, runtime, r));
    }
  }
}

/** Derive a conservative feature requirement even for dead code, which is still selected and may be emitted. */
// local
function xaBeX64FpxSummary(fn: unknown, info: unknown, runtime: unknown): unknown {
  const bs = xaAirFnBlocks(fn);
  const initial = [null, null, null];
  if (((tail(info) & 4n) === 0n)) {
    return xaBeX64FpxSummaryWalk(bs, 0n, 0n, null, null, runtime, initial);
  } else {
    const bi = xaAirFnBlkidx(fn);
    const entries = xaBeX64FpxEntries(bs, 0n, [0n]);
    const reachable = xaBeX64FpxUnproven(entries, new Map(), bs, bi, null);
    const u = xaBeX64FpxUnproven(entries, new Map(), bs, bi, head(info));
    return xaBeX64FpxSummaryWalk(bs, 0n, 0n, u, reachable, runtime, initial);
  }
}

/** Summarize all internal runtime bodies before computing the backwards closure of unguarded calls. */
// local
function xaBeX64FpxSummaries(fns: unknown, rev: unknown): unknown {
  if ((fns === null)) {
    return rev;
  } else {
    const orig = head(fns);
    const fn = xaBeX64FpxFold(orig);
    const info = xaBeX64FpxDefs(xaAirFnBlocks(fn), 0n, 0n, null, 0n);
    return xaBeX64FpxSummaries(tail(fns), cons(cons(orig, xaBeX64FpxSummary(fn, info, true)), rev));
  }
}

/** Find a referenced member of the current closure, or nil. */
// local
function xaBeX64FpxMember(xs: unknown, members: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_truthy(xaSbGetVal(head(xs), members))) {
    return head(xs);
  } else {
    return xaBeX64FpxMember(tail(xs), members);
  }
}

/** One monotone pass adds direct FMA seeds and callers whose unproven paths already reach a seed. */
// local
function xaBeX64FpxGrow(rows: unknown, p: unknown): unknown {
  if ((rows === null)) {
    return p;
  } else {
    const r = tail(head(rows));
    const nm = xaAirFnName(head(head(rows)));
    return xaBeX64FpxGrow(tail(rows), (
      (al_truthy(al_at(r, 0n)) || al_truthy(xaBeX64FpxMember(al_at(r, 1n), p)))
        ? xaSbPut(nm, true, p)
        : p
    ));
  }
}

/** Finish the closure; an address use or alternate/external entry invalidates a computed precondition. */
// local
function xaBeX64FpxClose(rows: unknown, p: unknown): unknown {
  const next = xaBeX64FpxGrow(rows, p);
  if ((al_len(p) === al_len(next))) {
    return next;
  } else {
    return xaBeX64FpxClose(rows, next);
  }
}

/** Refuse any address reference to a restricted entry, including pointers held in runtime data. */
// local
function xaBeX64FpxDataCheck(tree: unknown, p: unknown, stk: unknown): unknown {
  if (pairp(tree)) {
    return xaBeX64FpxDataCheck(head(tree), p, cons(tail(tree), stk));
  } else if (((stringp(tree) || symbolp(tree)) && al_truthy(xaSbGetVal(al_str(tree), p)))) {
    throw new Error(("address taken for restricted x64 runtime entry: " + al_str(tree)));
  } else if ((stk === null)) {
    return true;
  } else {
    return xaBeX64FpxDataCheck(head(stk), p, tail(stk));
  }
}

/** Public entry families are ineligible for a caller-only proof, even if not currently referenced by a wrapper. */
// local
function xaBeX64FpxPrivateLabelP(nm: unknown): unknown {
  return (
    stringp(nm)
      ? (
        al_truthy(stringEqAt(nm, 0n, "rt_"))
          ? al_bool((!(al_truthy(stringEqAt(nm, 0n, "rt_b_")) ||
            al_truthy(stringEqAt(nm, 0n, "rt_fbip_")) ||
            al_truthy(stringEqAt(nm, 0n, "rt_lib_")) ||
            al_truthy(stringEqAt(nm, 0n, "rt_clo_")))))
          : null
      )
      : null
  );
}

/** Delay whole-runtime lookup for user functions that cannot reference any eligible internal label. */
// local
function xaBeX64FpxAnyPrivateP(xs: unknown): unknown {
  return (
    pairp(xs)
      ? al_or(xaBeX64FpxPrivateLabelP(head(xs)), () => xaBeX64FpxAnyPrivateP(tail(xs)))
      : null
  );
}

/** Check alternate entry aliases and all references that could bypass the proven direct-call closure. */
// local
function xaBeX64FpxCheckRows(rows: unknown, p: unknown): unknown {
  if ((rows === null)) {
    return true;
  } else {
    const fn = head(head(rows));
    const r = tail(head(rows));
    const attrs = xaAirFnAttrs(fn);
    const nm = xaAirFnName(fn);
    const bad = xaBeX64FpxMember(al_at(r, 2n), p);
    if ((al_truthy(bad) ||
      (al_truthy(xaSbGetVal(nm, p)) &&
        (al_truthy(xaAirVHasAttrP(attrs, "entry")) ||
          al_truthy(xaAirVHasAttrP(attrs, "export")) ||
          al_truthy(xaAirVHasAttrP(attrs, "export-c")) ||
          (!al_truthy(xaBeX64FpxPrivateLabelP(nm))))))) {
      throw new Error(("external or address-taken restricted x64 runtime entry: " + (al_truthy(bad) ? bad : nm)));
    } else {
      return xaBeX64FpxCheckRows(tail(rows), p);
    }
  }
}

/** Compute allowed internal preconditions once over the complete lowered runtime, never one template at a time. */
export function xaBeX64FpxPreconds(rtMod: unknown): unknown {
  const rows = xaBeX64FpxSummaries(xaAirModFuncs(rtMod), null);
  const p = xaBeX64FpxClose(rows, new Map());
  const root = xaBeX64FpxMember(xaAppendFast(xaAirRtShakeCoreRoots(), xaAirRtCompactLibCoreRoots()), p);
  const _r = (
    al_truthy(root)
      ? (() => { throw new Error(("unguarded x64 runtime root: " + root)); })()
      : xaBeX64FpxCheckRows(rows, p)
  );
  const _d = xaBeX64FpxDataCheck(xaAirModData(rtMod), p, null);
  return p;
}

/** Re-coalesce newly split block fragments `cur` back to `prev` so no alloc-batch span crosses an FPX split/call. */
// local
function xaBeX64FpxFixBatches(cur: unknown, prev: unknown, acc: unknown): unknown {
  if (al_eq(cur, prev)) {
    return xaRevPrepend(acc, prev);
  } else {
    return xaBeX64FpxFixBatches(tail(cur), prev, cons(head(xaAirOptLCoalesceBlk(head(cur))), acc));
  }
}

/** Rebuild split blocks in original order; `flags` names the feature each dispatch kind reads at its own guard. */
// local
function xaBeX64FpxRewriteBlocks(bs: unknown, b: unknown, fn: unknown, flags: unknown, n: unknown, rev: unknown): unknown {
  if ((b >= xaAirVNblks(bs))) {
    return xaAirListToVec(reverse(rev));
  } else {
    const blk = xaAirVBlkAt(bs, b);
    const is = xaAirBlkInsts(blk);
    const r = xaBeX64FpxRewrite(xaBeX64VecToList(is), fn, blk, flags, n, null, rev);
    const rev1 = al_at(r, 1n);
    const rev2 = (
      (pairp(rev1) &&
        (!(al_eq(tail(rev1), rev))) &&
        al_truthy(xaAirOptLHasBatchAttrP(is, 0n, al_len(is))))
        ? xaBeX64FpxFixBatches(rev1, rev, null)
        : rev1
    );
    return xaBeX64FpxRewriteBlocks(bs, al_wrap((b + 1n)), fn, flags, al_at(r, 0n), rev2);
  }
}

/** Generate a canonical RIP read, in an internal selector shared with the folded runtime reads. */
// local
function xaBeX64FpxRead(dst: unknown, feature: unknown): unknown {
  return xaAirMkInst([[dst, "i64"]], "l.cpu.has", [[sym("imm-sym"), feature]], null, null, null);
}

/** Reuse the checked whole-runtime result embedded in generated shards; a template-free build derives it live. */
export function xaBeX64FpxUserTable(): unknown {
  const p = xaAirM4bTmplFpreOnly(xaAirM4bTmplTexts(), new Map());
  if ((al_len(p) === 0n)) {
    return xaAirRtFpreTable();
  } else {
    return p;
  }
}

/** Zero-alloc tail-recursive operand scan: true iff any operand (including blk-ref/sw-arm) names a private `rt_*` symbol. */
// local
function xaBeX64FpxArgsPrivP(args: unknown, rem: unknown): boolean {
  if ((!pairp(args))) {
    if ((rem === null)) {
      return null;
    } else {
      return xaBeX64FpxArgsPrivP(head(rem), tail(rem));
    }
  } else {
    const o = head(args);
    const tag = (pairp(o) ? head(o) : null);
    if ((al_eq(tag, sym("imm-sym")) || al_eq(tag, sym("imm-data")))) {
      const nm = xaAirVOpArg1(o);
      if (al_truthy(xaBeX64FpxPrivateLabelP((stringp(nm) ? nm : al_str(nm))))) {
        return true;
      } else {
        return xaBeX64FpxArgsPrivP(tail(args), rem);
      }
    } else if (al_eq(tag, sym("blk-ref"))) {
      const a2 = xaAirVOpArg2(o);
      if (pairp(a2)) {
        return xaBeX64FpxArgsPrivP(a2, (pairp(tail(args)) ? cons(tail(args), rem) : rem));
      } else {
        return xaBeX64FpxArgsPrivP(tail(args), rem);
      }
    } else if (al_eq(tag, sym("sw-arm"))) {
      const br = xaAirVOpArg2(o);
      const a2 = ((pairp(br) && al_eq(head(br), sym("blk-ref"))) ? xaAirVOpArg2(br) : null);
      if (pairp(a2)) {
        return xaBeX64FpxArgsPrivP(a2, (pairp(tail(args)) ? cons(tail(args), rem) : rem));
      } else {
        return xaBeX64FpxArgsPrivP(tail(args), rem);
      }
    } else {
      return xaBeX64FpxArgsPrivP(tail(args), rem);
    }
  }
}

/** True when `op` can trigger FP feature legalization or cached-flag folding. */
// local
function xaBeX64FpxOpInterestingP(op0: unknown): unknown {
  const op = (stringp(op0) ? op0 : al_str(op0));
  return (
    (al_len(op) >= 5n)
      ? (() => {
        const c0 = al_at(op, 0n);
        const c2 = al_at(op, 2n);
        return (
          (
            al_bool((c0 === 118n)) &&
            (
              al_bool((c2 === 102n)) &&
              (al_equal(op, "v.fma") || (al_equal(op, "v.f16.widen") || al_equal(op, "v.f16.narrow")))
            )
          ) ||
          (
            al_bool((c0 === 108n)) &&
            (
              (
                al_bool((c2 === 102n)) &&
                (
                  al_equal(op, "l.fma") ||
                  (
                    al_equal(op, "l.fmsub") ||
                    (
                      al_equal(op, "l.f16.widen") ||
                      (
                        al_equal(op, "l.f16.narrow") ||
                        (al_equal(op, "l.ffloor") || (al_equal(op, "l.fceil") || al_equal(op, "l.ftrunc")))
                      )
                    )
                  )
                )
              ) ||
              (
                (al_bool((c2 === 99n)) && al_equal(op, "l.cpu.has")) ||
                (al_bool((c2 === 115n)) && al_equal(op, "l.sym.addr"))
              )
            )
          )
        );
      })()
      : null
  );
}

/** One-pass zero-alloc gate for non-runtime user functions: returns t only when an FPX op or private `rt_*` symbol exists. */
// local
function xaBeX64FpxUserNeedsP(bs: unknown, b: bigint, nb: bigint, is: unknown, i: bigint, ni: bigint): boolean {
  if ((i < ni)) {
    const in_ = al_vec_ref(is, i);
    const op = xaAirInstOp(in_);
    if ((al_truthy(xaBeX64FpxOpInterestingP(op)) ||
      al_truthy(xaBeX64FpxArgsPrivP(xaAirInstArgs(in_), null)))) {
      return true;
    } else {
      return xaBeX64FpxUserNeedsP(bs, b, nb, is, al_wrap((i + 1n)), ni);
    }
  } else if ((b >= nb)) {
    return null;
  } else {
    const blk = al_vec_ref(bs, b);
    const tm = xaAirBlkTerm(blk);
    if (((!(tm === null)) && al_truthy(xaBeX64FpxArgsPrivP(xaAirTermArgs(tm), null)))) {
      return true;
    } else {
      const nis = xaAirBlkInsts(blk);
      return xaBeX64FpxUserNeedsP(bs, al_wrap((b + 1n)), nb, nis, 0n, al_len(nis));
    }
  }
}

/** Legalize final x86 AIR before MIR. Only trusted runtime compilation can inherit a computed precondition. */
export function xaBeX64LegalizeFpx(orig: unknown, p: unknown, runtime: unknown): unknown {
  const bs0 = xaAirFnBlocks(orig);
  if (((runtime === null) &&
    (p === null) &&
    (!(al_truthy(xaBeX64FpxUserNeedsP(bs0, 0n, xaAirVNblks(bs0), null, 0n, 0n)))))) {
    return orig;
  } else {
    const fn = xaBeX64FpxFold(orig);
    const bs = xaAirFnBlocks(fn);
    const d = xaBeX64FpxDefs(bs, 0n, 0n, null, 0n);
    const mask = (tail(d) & 11n);
    const r = xaBeX64FpxSummary(fn, d, runtime);
    const nm = xaAirFnName(fn);
    const fp = ((al_truthy(p) || al_truthy(runtime)) ? p : ((al_truthy(xaBeX64FpxAnyPrivateP(al_at(r, 1n))) ||
      al_truthy(xaBeX64FpxAnyPrivateP(al_at(r, 2n)))) ? xaBeX64FpxUserTable() : null));
    const own = (al_truthy(runtime) ? (al_truthy(fp) ? xaSbGetVal(nm, fp) : null) : null);
    const bad = (al_truthy(fp) ? xaBeX64FpxMember(al_at(r, 2n), fp) : null);
    const need = al_or(al_at(r, 0n), () => (al_truthy(fp) ? xaBeX64FpxMember(al_at(r, 1n), fp) : null));
    const _check = (
      (al_truthy(bad) || (al_truthy(need) && (!al_truthy(own))))
        ? (() => { throw new Error(("unproven x64 FP feature in " + nm)); })()
        : true
    );
    const marked = (
      al_truthy(own)
        ? xaAirMkFn(
          nm,
          xaAirFnParams(fn),
          xaAirFnRets(fn),
          xaAirFnEffects(fn),
          xaAirFnCaps(fn),
          bs,
          xaAirFnValtbl(fn),
          xaAirFnValord(fn),
          xaAirFnBlkidx(fn),
          cons(["fpre", "avx2-fma"], xaAirFnAttrs(fn))
        )
        : fn
    );
    if ((mask === 0n)) {
      return marked;
    } else {
      return xaAirOptRebuildFn(
        marked,
        xaBeX64FpxRewriteBlocks(bs, 0n, fn, ["avx2-fma", "f16c", "sse41"], 1n, null)
      );
    }
  }
}

/**
 * Lower a scalar `l.fma` / `l.fmsub` instruction `ins` (the lower-blk-insts fast path), with the block codegen
 * context `ctx` (data map, loc map, vmap, frame), onto codegen state `st`.
 */
export function xaBeX64LowerFmaOp(ins: unknown, opstr: unknown, ctx: unknown, st: unknown): unknown {
  const args = xaAirInstArgs(ins);
  const d0 = head(xaAirInstDsts(ins));
  const d0Xloc = xaBeX64VregLoc(xaAirVDstName(d0), al_at(ctx, 2n), al_at(ctx, 3n), al_at(ctx, 4n));
  xaBeX64FpxRequire(ins, "fma3");
  return xaBeX64EmitHwFmaEx(
    null,
    al_equal(opstr, "l.fmsub"),
    al_str(xaAirVDstType(d0)),
    d0Xloc,
    head(args),
    nth(1n, args),
    nth(2n, args),
    al_at(ctx, 2n),
    al_at(ctx, 3n),
    al_at(ctx, 4n),
    al_at(ctx, 1n),
    st
  );
}

/** Fail closed if a native op reaches isel without the backend's dispatch marker. */
export function xaBeX64FpxRequire(ins: unknown, marker: unknown): unknown {
  if (al_truthy(xaAirVHasAttrP(xaAirInstAttrs(ins), marker))) {
    return true;
  } else {
    throw new Error(("unlegalized x64 FP operation: " + xaAirInstOp(ins)));
  }
}

/** Widen a half of the signed-byte inputs in SSE2, then sum adjacent pairs as wrapping i32 lanes. */
// local
function xaBeX64SdotI8Half(unpack: unknown, a: unknown, b: unknown, st: unknown): unknown {
  const __th_1 = st;
  const __th_2 = xaBeX64Emit([unpack, a, a], __th_1);
  const __th_3 = xaBeX64Emit([unpack, b, b], __th_2);
  const __th_4 = xaBeX64Emit([220n, a, 8n], __th_3);
  const __th_5 = xaBeX64Emit([220n, b, 8n], __th_4);
  return xaBeX64Emit([217n, a, b], __th_5);
}

/** Regroup four signed-byte products per output lane using two cross-register shuffles. */
// local
function xaBeX64SdotI8(a: unknown, b: unknown, hiA: unknown, hiB: unknown, st: unknown): unknown {
  const __th_1 = st;
  const __th_2 = xaBeX64Emit([152n, hiA, a], __th_1);
  const __th_3 = xaBeX64Emit([152n, hiB, b], __th_2);
  const __th_4 = xaBeX64SdotI8Half(218n, a, b, __th_3);
  const __th_5 = xaBeX64SdotI8Half(219n, hiA, hiB, __th_4);
  const __th_6 = xaBeX64Emit([152n, b, a], __th_5);
  const __th_7 = xaBeX64Emit([221n, b, hiA, 136n], __th_6);
  const __th_8 = xaBeX64Emit([221n, a, hiA, 221n], __th_7);
  return xaBeX64Emit([154n, a, b], __th_8);
}

/** Preserve the low 128 bits of borrowed registers; legacy SSE instructions preserve their high halves. */
// local
function xaBeX64SdotSave(xs: unknown, off: unknown, storeP: unknown, st: unknown): unknown {
  if ((xs === null)) {
    return st;
  } else {
    return xaBeX64SdotSave(tail(xs), al_wrap((off + 16n)), storeP, xaBeX64Emit((al_truthy(storeP) ? [98n, 4n, off, head(xs)] : [97n, head(xs), 4n, off]), st));
  }
}

/**
 * Four dot temporaries may need to avoid four live XMM locations, so use a wider pool than ordinary isel. Public:
 * the FP16 narrowing in src/xa_be_x64_isel_b.aln shares it, and a per-module (XAO) build links the two modules.
 */
export function xaBeX64SdotTemp(avoid: unknown): unknown {
  return xaBeX64PickTempLoop([15n, 14n, 0n, 1n, 2n, 3n, 4n, 5n, 6n, 7n, 8n, 9n, 10n, 11n, 12n, 13n], avoid);
}

/** Bitmask of XMM/YMM registers assigned to any vreg in frame xloc vector `xm`, or 65535 when `xm` is not a vector. */
// local
function xaBeX64SdotUsedXmms(xm: unknown, i: bigint, n: bigint, mask: bigint): unknown {
  if ((!vecp(xm))) {
    return 65535n;
  } else if ((i >= n)) {
    return mask;
  } else {
    const xl = al_vec_ref(xm, i);
    return xaBeX64SdotUsedXmms(xm, al_wrap((i + 1n)), n, (
      (pairp(xl) && (al_eq(head(xl), sym("xmm")) || al_eq(head(xl), sym("ymm"))))
        ? (mask | al_wrap((1n << (tail(xl) & 63n))))
        : mask
    ));
  }
}

/** Pick an unused XMM temp outside `avoid` when `free15` holds, falling back to `xa-be-x64-sdot-temp`. */
// local
function xaBeX64SdotPick(pool: unknown, avoid: unknown, used: bigint): unknown {
  if ((pool === null)) {
    return xaBeX64SdotTemp(avoid);
  } else if (((!(al_truthy(xaBeX64InListP(head(pool), avoid)))) &&
    ((head(pool) === 15n) || ((used & al_wrap((1n << (head(pool) & 63n)))) === 0n)))) {
    return head(pool);
  } else {
    return xaBeX64SdotPick(tail(pool), avoid, used);
  }
}

/** Subset of `temps` that may hold a live or callee-saved XMM value and must be preserved across `v.sdot`. */
// local
function xaBeX64SdotSaves(temps: unknown, free15: unknown, used: bigint, acc: unknown): unknown {
  if ((temps === null)) {
    return reverse(acc);
  } else {
    const r = head(temps);
    return xaBeX64SdotSaves(tail(temps), free15, used, (
      (al_truthy(free15) && ((r === 15n) || ((used & al_wrap((1n << (r & 63n)))) === 0n)))
        ? acc
        : cons(r, acc)
    ));
  }
}

/**
 * Lower a signed dot without clobbering a live input, even when the destination aliases the accumulator.
 * On SysV/Android (`xmm15` free, all XMMs caller-saved), picks unallocated XMM temps first to avoid stack spills.
 */
export function xaBeX64EmitVsdot(dst: unknown, args: unknown, valtbl: unknown, lm: unknown, vm: unknown, fr: unknown, dm: unknown, st: unknown): unknown {
  const acc = head(args);
  const a = nth(1n, args);
  const b = nth(2n, args);
  const i8P = al_equal(nth(0n, xaBeX64VecInfo(xaAirVOpType(a, valtbl))), "i8");
  const avoid = [
    xaBeX64OpXmmId(dst),
    xaBeX64VOpXid(acc, lm, vm, fr),
    xaBeX64VOpXid(a, lm, vm, fr),
    xaBeX64VOpXid(b, lm, vm, fr)
  ];
  const free15 = xaBeX64XmmFreeP(fr, 15n);
  const xm = al_at(fr, 25n);
  const used = (al_truthy(free15) ? xaBeX64SdotUsedXmms(xm, 0n, (vecp(xm) ? al_len(xm) : 0n), 0n) : 65535n);
  const pool = [15n, 14n, 13n, 12n, 11n, 10n, 9n, 8n, 7n, 6n, 5n, 4n, 3n, 2n, 1n, 0n];
  const ra = xaBeX64SdotPick(pool, avoid, used);
  const rb = xaBeX64SdotPick(pool, cons(ra, avoid), used);
  const ha = (al_truthy(i8P) ? xaBeX64SdotPick(pool, cons(rb, cons(ra, avoid)), used) : null);
  const hb = (al_truthy(i8P) ? xaBeX64SdotPick(pool, cons(ha, cons(rb, cons(ra, avoid))), used) : null);
  const temps = (al_truthy(i8P) ? [ra, rb, ha, hb] : [ra, rb]);
  const saves = xaBeX64SdotSaves(temps, free15, used, null);
  const nb = al_wrap((xaListLen(saves) * 16n));
  const s00 = (
    (nb > 0n)
      ? (() => {
        const __th_1 = st;
        const __th_2 = xaBeX64Emit([12n, 4n, nb], __th_1);
        return xaBeX64SdotSave(saves, 0n, true, __th_2);
      })()
      : st
  );
  const s0 = (() => {
    const __th_1 = s00;
    const __th_2 = xaBeX64LoadOpXmm(a, ra, lm, vm, fr, dm, __th_1);
    return xaBeX64LoadOpXmm(b, rb, lm, vm, fr, dm, __th_2);
  })();
  const s1 = (al_truthy(i8P) ? xaBeX64SdotI8(ra, rb, ha, hb, s0) : xaBeX64Emit([217n, ra, rb], s0));
  const s2 = (() => {
    const __th_1 = s1;
    const __th_2 = xaBeX64LoadOpXmm(acc, rb, lm, vm, fr, dm, __th_1);
    const __th_3 = xaBeX64Emit([154n, ra, rb], __th_2);
    return xaBeX64StoreXmm(dst, ra, fr, __th_3);
  })();
  if ((nb > 0n)) {
    const __th_1 = s2;
    const __th_2 = xaBeX64SdotSave(saves, 0n, null, __th_1);
    return xaBeX64Emit([11n, 4n, nb], __th_2);
  } else {
    return s2;
  }
}

/** Text of `(rt-air-v1 ...)` appended to an x86-64 MIR dump, or "" for dump-only mode without a linked image. */
export function xaBeX64MirDumpRtAir(lmod: unknown): unknown {
  if ((vecp(lmod) && (al_len(lmod) > 0n) && al_eq(al_at(lmod, 0n), sym("rt-air-ctx")))) {
    return xaM4bBuildRtAirV1(lmod);
  } else {
    return "";
  }
}

