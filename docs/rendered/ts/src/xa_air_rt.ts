// [Alien pure view (ts) | 155 fns, 0 structs | 0 effectful]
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
function al_mod(a: any, b: any): any { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Normalizes an Alien-S v2 keyword (symbol, string, or nil) to a lowercase string for dispatch. */
export function xaAirRtKwStr(x: unknown): unknown {
  if ((x === null)) {
    return "nil";
  } else if (symbolp(x)) {
    return symbolToString(x);
  } else if (stringp(x)) {
    return stringDowncase(x);
  } else {
    return null;
  }
}

/** Extracts a routine, data, or symbol label name verbatim from a string or symbol. */
export function xaAirRtLblStr(x: unknown): unknown {
  if (stringp(x)) {
    return x;
  } else if (symbolp(x)) {
    return symbolToString(x);
  } else {
    return null;
  }
}

/**
 * Parses and validates an Alien-S v2 type designator against the AIR type system: a scalar type name, or a
 * `(vec ELEM LANES)` SIMD vector type (canonicalized by the AIR type parser).
 */
export function xaAirRtParseTy(x: unknown): unknown {
  if (symbolp(x)) {
    const s = symbolToString(x);
    if (al_truthy(xaAirTypeValidP(s))) {
      return s;
    } else {
      throw new Error(("xa-air-rt: invalid type " + s));
    }
  } else if (stringp(x)) {
    if (al_truthy(xaAirTypeValidP(x))) {
      return x;
    } else {
      throw new Error(("xa-air-rt: invalid type " + x));
    }
  } else if (pairp(x)) {
    const r = xaAirParseType(x);
    if (al_truthy(xaAirErrP(r))) {
      throw new Error(tail(r));
    } else {
      return tail(r);
    }
  } else {
    throw new Error("xa-air-rt: type must be symbol, string or (vec ELEM LANES)");
  }
}

/** Wraps a list of SSA variable names into (var name) AIR operands in original order. */
export function xaAirRtRevMapVars(vnames: unknown, acc: unknown): unknown {
  if ((vnames === null)) {
    return reverse(acc);
  } else {
    return xaAirRtRevMapVars(tail(vnames), cons([sym("var"), head(vnames)], acc));
  }
}

/** Tail-recursive equality membership check for small Stage-0 slot-ID and symbol lists. */
export function xaAirRtInListP(x: unknown, xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_equal(x, head(xs))) {
    return true;
  } else {
    return xaAirRtInListP(x, tail(xs));
  }
}

/** Removes all occurrences of a symbol from a list while preserving relative order. */
export function xaAirRtDelSymLoop(xs: unknown, nm: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if (al_equal(head(xs), nm)) {
    return xaAirRtDelSymLoop(tail(xs), nm, acc);
  } else {
    return xaAirRtDelSymLoop(tail(xs), nm, cons(head(xs), acc));
  }
}

/** Allocates a fresh 7-slot hot / 9-slot cold SSA lowering state for one Alien-S v2 routine. */
export function xaAirRtMkSt(target: unknown, fnSigs: unknown, fnRets: unknown): unknown {
  return [
    0n,
    null,
    null,
    [0n, new Map(), new Map(), new Map(), null, target, fnSigs, fnRets, null],
    0n,
    new Map(),
    null
  ];
}

/** Reports whether the lowerer currently has an open basic block accepting instructions. */
export function xaAirRtStOpenP(st: unknown): unknown {
  return al_bool((!(al_vec_ref(st, 6n) === null)));
}

/** Returns the label name of the currently open basic block, or nil when closed. */
export function xaAirRtStBname(st: unknown): unknown {
  const b = al_vec_ref(st, 6n);
  if ((b === null)) {
    return null;
  } else {
    return al_vec_ref(b, 0n);
  }
}

/** Returns the SSA block-parameter list of the currently open basic block, or nil when closed. */
export function xaAirRtStBparams(st: unknown): unknown {
  const b = al_vec_ref(st, 6n);
  if ((b === null)) {
    return null;
  } else {
    return al_vec_ref(b, 1n);
  }
}

/** Returns the attribute list (e.g. loop-header) of the currently open basic block. */
export function xaAirRtStBattrs(st: unknown): unknown {
  const b = al_vec_ref(st, 6n);
  if ((b === null)) {
    return null;
  } else {
    return al_vec_ref(b, 2n);
  }
}

/** Returns the reversed instruction accumulator for the currently open basic block. */
export function xaAirRtStInsts(st: unknown): unknown {
  return al_vec_ref(st, 1n);
}

/** Returns the reversed list of already-closed raw basic blocks for the current routine. */
export function xaAirRtStFblks(st: unknown): unknown {
  return al_vec_ref(st, 2n);
}

/** Returns the next monotonically increasing SSA value-ID counter from the hot state. */
export function xaAirRtStVid(st: unknown): unknown {
  return al_vec_ref(st, 0n);
}

/** Returns the next basic-block-ID counter from the hot state. */
export function xaAirRtStBid(st: unknown): unknown {
  return al_vec_ref(st, 4n);
}

/** Returns the map of already-allocated SSA value and block names to prevent collisions. */
export function xaAirRtStUsed(st: unknown): unknown {
  return al_vec_ref(st, 5n);
}

/** Returns the next lexical variable slot-ID counter from the cold state. */
export function xaAirRtStSid(st: unknown): unknown {
  return al_vec_ref(al_vec_ref(st, 3n), 0n);
}

/** Returns the lexical variable-name to slot-ID map active at the current program point. */
export function xaAirRtStEnv(st: unknown): unknown {
  return al_vec_ref(al_vec_ref(st, 3n), 1n);
}

/** Returns the slot-ID to AIR type map for all lexical variables in the current routine. */
export function xaAirRtStStys(st: unknown): unknown {
  return al_vec_ref(al_vec_ref(st, 3n), 2n);
}

/** Returns the current SSA operand map (slot-ID -> AIR operand) tracking mutable variable versions. */
export function xaAirRtStSvals(st: unknown): unknown {
  return al_vec_ref(al_vec_ref(st, 3n), 3n);
}

/** Returns the stack of enclosing while-loop descriptors used to lower break and continue. */
export function xaAirRtStLoops(st: unknown): unknown {
  return al_vec_ref(al_vec_ref(st, 3n), 4n);
}

/** Returns the compilation target string ("x86-64", "aarch64", or "portable") for impl selection. */
export function xaAirRtStTarget(st: unknown): unknown {
  return al_vec_ref(al_vec_ref(st, 3n), 5n);
}

/** Returns the module-wide routine-name to return-type-list map for call lowering. */
export function xaAirRtStSigs(st: unknown): unknown {
  return al_vec_ref(al_vec_ref(st, 3n), 6n);
}

/** Returns the declared return-type list of the routine currently being lowered. */
export function xaAirRtStRets(st: unknown): unknown {
  return al_vec_ref(al_vec_ref(st, 3n), 7n);
}

/** Returns the ordered list of in-scope lexical slot IDs eligible for join-point block parameters. */
export function xaAirRtStAsids(st: unknown): unknown {
  return al_vec_ref(al_vec_ref(st, 3n), 8n);
}

/**
 * Returns the open block's typed Alien-S address cache (alist of `"ptr idx"` keys to `l.ptr.add` results), or nil.
 * Each entry was computed in this block or in a block that dominates it (see xa-air-rt-s-guarded).
 */
export function xaAirRtStPcache(st: unknown): unknown {
  const b = al_vec_ref(st, 6n);
  if (((b === null) || (al_len(b) < 4n))) {
    return null;
  } else {
    return al_vec_ref(b, 3n);
  }
}

/** Replaces the open block's address cache; a closed block keeps no cache. */
export function xaAirRtStSetPcache(st: unknown, c: unknown): unknown {
  const b = al_vec_ref(st, 6n);
  if ((b === null)) {
    return st;
  } else {
    return [
      al_vec_ref(st, 0n),
      al_vec_ref(st, 1n),
      al_vec_ref(st, 2n),
      al_vec_ref(st, 3n),
      al_vec_ref(st, 4n),
      al_vec_ref(st, 5n),
      [al_vec_ref(b, 0n), al_vec_ref(b, 1n), al_vec_ref(b, 2n), c]
    ];
  }
}

/** Functionally replaces the 9-slot cold state vector while keeping all hot slots. */
export function xaAirRtStWithCold(st: unknown, ncold: unknown): unknown {
  return [
    al_vec_ref(st, 0n),
    al_vec_ref(st, 1n),
    al_vec_ref(st, 2n),
    ncold,
    al_vec_ref(st, 4n),
    al_vec_ref(st, 5n),
    al_vec_ref(st, 6n)
  ];
}

/** Updates the open basic block descriptor, current instruction list, and closed block list. */
export function xaAirRtStSetBlk(st: unknown, cbid: unknown, bname: unknown, bparams: unknown, battrs: unknown, instsRev: unknown, fblksRev: unknown): unknown {
  return [
    al_vec_ref(st, 0n),
    instsRev,
    fblksRev,
    al_vec_ref(st, 3n),
    al_vec_ref(st, 4n),
    al_vec_ref(st, 5n),
    ((cbid === null) ? null : [bname, bparams, battrs])
  ];
}

/** Updates the SSA value/block ID counters and reserved-name set after allocating a fresh name. */
export function xaAirRtStSetIds(st: unknown, vid: unknown, bid: unknown, used: unknown): unknown {
  return [vid, al_vec_ref(st, 1n), al_vec_ref(st, 2n), al_vec_ref(st, 3n), bid, used, al_vec_ref(st, 6n)];
}

/** Replaces lexical environment, slot-type/value maps, and active slot-ID list on scope changes. */
export function xaAirRtStSetVars(st: unknown, sidCnt: unknown, env: unknown, stys: unknown, svals: unknown, asids: unknown): unknown {
  const c = al_vec_ref(st, 3n);
  return xaAirRtStWithCold(st, [
    sidCnt,
    env,
    stys,
    svals,
    al_vec_ref(c, 4n),
    al_vec_ref(c, 5n),
    al_vec_ref(c, 6n),
    al_vec_ref(c, 7n),
    asids
  ]);
}

/** Replaces only the current slot-ID to SSA-operand map (used on set! and CFG joins). */
export function xaAirRtStSetSvals(st: unknown, svals: unknown): unknown {
  const c = al_vec_ref(st, 3n);
  return xaAirRtStWithCold(st, [
    al_vec_ref(c, 0n),
    al_vec_ref(c, 1n),
    al_vec_ref(c, 2n),
    svals,
    al_vec_ref(c, 4n),
    al_vec_ref(c, 5n),
    al_vec_ref(c, 6n),
    al_vec_ref(c, 7n),
    al_vec_ref(c, 8n)
  ]);
}

/** Replaces the active while-loop stack when entering or leaving a loop body. */
export function xaAirRtStSetLoops(st: unknown, loops: unknown): unknown {
  const c = al_vec_ref(st, 3n);
  return xaAirRtStWithCold(st, [
    al_vec_ref(c, 0n),
    al_vec_ref(c, 1n),
    al_vec_ref(c, 2n),
    al_vec_ref(c, 3n),
    loops,
    al_vec_ref(c, 5n),
    al_vec_ref(c, 6n),
    al_vec_ref(c, 7n),
    al_vec_ref(c, 8n)
  ]);
}

/** Probes prefixed numeric candidates until finding an unused SSA value or block name. */
export function xaAirRtFreshNameLoop(pfx: unknown, id: unknown, used: unknown): unknown {
  const cand = (pfx + numberToString(id));
  if (al_truthy(xaSbHasP(cand, used))) {
    return xaAirRtFreshNameLoop(pfx, al_wrap((id + 1n)), used);
  } else {
    return [cand, al_wrap((id + 1n)), xaSbPut(cand, true, used)];
  }
}

/** Allocates a collision-free SSA value name with the given prefix and advances the value counter. */
export function xaAirRtFreshVal(pfx: unknown, st: unknown): unknown {
  const r = xaAirRtFreshNameLoop(pfx, xaAirRtStVid(st), xaAirRtStUsed(st));
  return cons(nth(0n, r), xaAirRtStSetIds(st, nth(1n, r), xaAirRtStBid(st), nth(2n, r)));
}

/** Allocates a collision-free basic block label with the given prefix and advances the block counter. */
export function xaAirRtFreshBlk(pfx: unknown, st: unknown): unknown {
  const r = xaAirRtFreshNameLoop(pfx, xaAirRtStBid(st), xaAirRtStUsed(st));
  return cons(nth(0n, r), xaAirRtStSetIds(st, xaAirRtStVid(st), nth(1n, r), nth(2n, r)));
}

/** Opens a new basic block with empty instruction list, ready to receive lowered AIR instructions. */
export function xaAirRtOpenBlk(bname: unknown, bparams: unknown, battrs: unknown, st: unknown): unknown {
  return xaAirRtStSetBlk(st, 1n, bname, bparams, battrs, null, xaAirRtStFblks(st));
}

/** Appends an AIR instruction to the currently open block, dropping instructions in unreachable code. */
export function xaAirRtPushInst(ins: unknown, st: unknown): unknown {
  if ((!al_truthy(xaAirRtStOpenP(st)))) {
    return st;
  } else {
    return [
      al_vec_ref(st, 0n),
      cons(ins, al_vec_ref(st, 1n)),
      al_vec_ref(st, 2n),
      al_vec_ref(st, 3n),
      al_vec_ref(st, 4n),
      al_vec_ref(st, 5n),
      al_vec_ref(st, 6n)
    ];
  }
}

/** Finalizes the open basic block with its terminator and pushes it onto the closed-blocks list. */
export function xaAirRtCloseBlk(term: unknown, st: unknown): unknown {
  if ((!al_truthy(xaAirRtStOpenP(st)))) {
    return st;
  } else {
    const fb = [xaAirRtStBname(st), xaAirRtStBparams(st), reverse(xaAirRtStInsts(st)), term, xaAirRtStBattrs(st)];
    return xaAirRtStSetBlk(st, null, null, null, null, null, cons(fb, xaAirRtStFblks(st)));
  }
}

/**
 * Emits a single-result AIR instruction with attributes, returning ((var . ty) . next-state); the fresh
 * name and the instruction push share one hot-state rebuild (the push is dropped in unreachable code).
 */
export function xaAirRtEmit1Attrs(pfx: unknown, ty: unknown, op: unknown, args: unknown, attrs: unknown, st: unknown): unknown {
  const r = xaAirRtFreshNameLoop(pfx, al_vec_ref(st, 0n), al_vec_ref(st, 5n));
  const vn = head(r);
  const ins = xaAirMkInst([[vn, ty]], op, args, null, null, attrs);
  const insts = ((al_vec_ref(st, 6n) === null) ? al_vec_ref(st, 1n) : cons(ins, al_vec_ref(st, 1n)));
  return cons(
    cons([sym("var"), vn], ty),
    [
      nth(1n, r),
      insts,
      al_vec_ref(st, 2n),
      al_vec_ref(st, 3n),
      al_vec_ref(st, 4n),
      nth(2n, r),
      al_vec_ref(st, 6n)
    ]
  );
}

/** Emits a single-result AIR instruction without extra attributes, returning ((var . ty) . next-state). */
export function xaAirRtEmit1(pfx: unknown, ty: unknown, op: unknown, args: unknown, st: unknown): unknown {
  return xaAirRtEmit1Attrs(pfx, ty, op, args, null, st);
}

/** Emits a zero-result side-effecting AIR instruction carrying explicit attributes (e.g. memory ordering). */
export function xaAirRtEmit0Attrs(op: unknown, args: unknown, attrs: unknown, st: unknown): unknown {
  return xaAirRtPushInst(xaAirMkInst(null, op, args, null, null, attrs), st);
}

/** Emits a zero-result side-effecting AIR instruction (stores, fences, memcpy, void calls). */
export function xaAirRtEmit0(op: unknown, args: unknown, st: unknown): unknown {
  return xaAirRtEmit0Attrs(op, args, null, st);
}

/** Allocates a new lexical slot ID, binding a source variable name to its AIR type and initial operand. */
export function xaAirRtBindSlot(nm: unknown, ty: unknown, op: unknown, st: unknown): unknown {
  const sid = xaAirRtStSid(st);
  const env = xaSbPut(nm, sid, xaAirRtStEnv(st));
  const stys = xaSbPut(sid, ty, xaAirRtStStys(st));
  const svals = xaSbPut(sid, op, xaAirRtStSvals(st));
  const asids = cons(sid, xaAirRtStAsids(st));
  return xaAirRtStSetVars(st, al_wrap((sid + 1n)), env, stys, svals, asids);
}

/** Collects identifier names introduced by a let/let* /let-mv binding list for shadowing analysis. */
export function xaAirRtExtractBindingsNames(bs: unknown, acc: unknown): unknown {
  if ((bs === null)) {
    return acc;
  } else {
    const b = head(bs);
    if ((pairp(b) && pairp(tail(b)))) {
      const nm = xaAirIdentStr(head(b));
      return xaAirRtExtractBindingsNames(tail(bs), (stringp(nm) ? cons(nm, acc) : acc));
    } else {
      return xaAirRtExtractBindingsNames(tail(bs), acc);
    }
  }
}

/** Masks shadowed local variable names to nil in a scan environment so inner set! forms are ignored. */
export function xaAirRtShadowEnv(names: unknown, env: unknown): unknown {
  if ((names === null)) {
    return env;
  } else {
    return xaAirRtShadowEnv(tail(names), xaSbPut(head(names), null, env));
  }
}

/** Worklist-scans a while-loop body for outer slot IDs mutated by set! to determine loop-header SSA params. */
export function xaAirRtScanMutLoop(wl: unknown, sidsRev: unknown, seen: unknown): unknown {
  if ((wl === null)) {
    return reverse(sidsRev);
  } else {
    const item = head(wl);
    const rem = tail(wl);
    const form = head(item);
    const env = tail(item);
    if ((!(pairp(form) && al_truthy(xaAirProperListP(form))))) {
      return xaAirRtScanMutLoop(rem, sidsRev, seen);
    } else {
      const hd = xaAirRtKwStr(head(form));
      if (al_equal(hd, "set!")) {
        const nm = xaAirIdentStr(nth(1n, form));
        const h = (stringp(nm) ? xaSbGet(nm, env) : null);
        const sid = ((h === null) ? null : tail(h));
        if (((!(sid === null)) && (xaAirRtInListP(sid, seen) === null))) {
          return xaAirRtScanMutLoop(rem, cons(sid, sidsRev), cons(sid, seen));
        } else {
          return xaAirRtScanMutLoop(rem, sidsRev, seen);
        }
      } else if ((al_equal(hd, "let") || al_equal(hd, "let*"))) {
        const bnames = xaAirRtExtractBindingsNames(nth(1n, form), null);
        const nenv = xaAirRtShadowEnv(bnames, env);
        const body = tail(tail(form));
        const wl1 = xaAirRtPushForms(body, nenv, rem);
        return xaAirRtScanMutLoop(wl1, sidsRev, seen);
      } else if (al_equal(hd, "let-mv")) {
        const bnames = xaAirRtExtractBindingsNames(nth(1n, form), null);
        const nenv = xaAirRtShadowEnv(bnames, env);
        const body = tail(tail(tail(form)));
        const wl1 = xaAirRtPushForms(body, nenv, rem);
        return xaAirRtScanMutLoop(wl1, sidsRev, seen);
      } else if (al_equal(hd, "if")) {
        const w0 = ((xaListLen(form) >= 4n) ? cons(cons(nth(3n, form), env), rem) : rem);
        const w1 = ((xaListLen(form) >= 3n) ? cons(cons(nth(2n, form), env), w0) : w0);
        return xaAirRtScanMutLoop(w1, sidsRev, seen);
      } else if ((al_equal(hd, "progn") ||
        al_equal(hd, "when") ||
        al_equal(hd, "unless") ||
        al_equal(hd, "while"))) {
        const sub = (al_equal(hd, "progn") ? tail(form) : tail(tail(form)));
        return xaAirRtScanMutLoop(xaAirRtPushForms(sub, env, rem), sidsRev, seen);
      } else if (al_equal(hd, "impl")) {
        const wl1 = xaAirRtPushImplBodies(tail(form), env, rem);
        return xaAirRtScanMutLoop(wl1, sidsRev, seen);
      } else {
        return xaAirRtScanMutLoop(rem, sidsRev, seen);
      }
    }
  }
}

/** Pairs each form with its lexical scan environment and prepends them onto the mutation-scan worklist. */
export function xaAirRtPushFormsAcc(xs: unknown, env: unknown, acc: unknown, wl: unknown): unknown {
  if ((xs === null)) {
    return xaRevPrepend(acc, wl);
  } else {
    return xaAirRtPushFormsAcc(tail(xs), env, cons(cons(head(xs), env), acc), wl);
  }
}

/** Enqueues a sequence of AST forms under one scan environment onto the mutation-scan worklist. */
export function xaAirRtPushForms(xs: unknown, env: unknown, wl: unknown): unknown {
  return xaAirRtPushFormsAcc(xs, env, null, wl);
}

/** Enqueues all target-conditional (impl ...) arm bodies for conservative loop-mutation analysis. */
export function xaAirRtPushImplBodies(arms: unknown, env: unknown, wl: unknown): unknown {
  if ((arms === null)) {
    return wl;
  } else {
    const arm = head(arms);
    return xaAirRtPushImplBodies(tail(arms), env, (pairp(arm) ? xaAirRtPushForms(tail(arm), env, wl) : wl));
  }
}

/** Parses an Alien-S v2 routine parameter list ((name ty) ...) into AIR parameter descriptors. */
export function xaAirRtParseParamList(pforms: unknown, acc: unknown): unknown {
  if ((pforms === null)) {
    return reverse(acc);
  } else {
    const p = head(pforms);
    if ((!(pairp(p) && al_equal(xaListLen(p), 2n)))) {
      throw new Error("xa-air-rt: routine param must be (name ty)");
    } else {
      const nm = xaAirIdentStr(nth(0n, p));
      const ty = xaAirRtParseTy(nth(1n, p));
      return xaAirRtParseParamList(tail(pforms), cons([nm, ty, null], acc));
    }
  }
}

/** Parses and validates a routine's (-> (ty ...)) return-type list. */
export function xaAirRtParseRetList(rforms: unknown, acc: unknown): unknown {
  if ((rforms === null)) {
    return reverse(acc);
  } else {
    return xaAirRtParseRetList(tail(rforms), cons(xaAirRtParseTy(head(rforms)), acc));
  }
}

/** Extracts string label aliases from an (entry ...) routine attribute. */
export function xaAirRtParseEntryNames(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const s = xaAirRtLblStr(head(xs));
    if (stringp(s)) {
      return xaAirRtParseEntryNames(tail(xs), cons(s, acc));
    } else {
      throw new Error("xa-air-rt: invalid entry alias name");
    }
  }
}

/** Parses a routine's (attrs ...) clause into normalized AIR attribute strings and (entry ...) pairs. */
export function xaAirRtParseAttrs(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const a = head(xs);
    if ((symbolp(a) || stringp(a))) {
      return xaAirRtParseAttrs(tail(xs), cons(xaAirRtKwStr(a), acc));
    } else if ((pairp(a) && al_truthy(xaAirProperListP(a)))) {
      const hd = xaAirRtKwStr(head(a));
      if (al_equal(hd, "entry")) {
        return xaAirRtParseAttrs(tail(xs), cons(cons("entry", xaAirRtParseEntryNames(tail(a), null)), acc));
      } else {
        return xaAirRtParseAttrs(tail(xs), cons(cons(hd, tail(a)), acc));
      }
    } else {
      throw new Error("xa-air-rt: invalid routine attr");
    }
  }
}

/** Parses a top-level (routine name params [-> rets] [(attrs ...)] body...) header. */
export function xaAirRtParseRoutineHdr(form: unknown): unknown {
  if ((!(pairp(form) && al_truthy(xaAirProperListP(form)) && (xaListLen(form) >= 3n)))) {
    throw new Error("xa-air-rt: malformed routine form");
  } else {
    const hd = xaAirRtKwStr(nth(0n, form));
    const fname = xaAirRtLblStr(nth(1n, form));
    const params = xaAirRtParseParamList(nth(2n, form), null);
    const tail0 = tail(tail(tail(form)));
    const hasArrow = (pairp(tail0) && al_equal(xaAirRtKwStr(head(tail0)), "->"));
    const rets = (
      al_truthy(hasArrow)
        ? (() => {
          const rf = nth(1n, tail0);
          if ((rf === null)) {
            return null;
          } else {
            return xaAirRtParseRetList(rf, null);
          }
        })()
        : null
    );
    const tail1 = (al_truthy(hasArrow) ? tail(tail(tail0)) : tail0);
    const hasAttrs = (pairp(tail1) && (pairp(head(tail1)) && al_equal(xaAirRtKwStr(head(head(tail1))), "attrs")));
    const attrs = (al_truthy(hasAttrs) ? xaAirRtParseAttrs(tail(head(tail1)), null) : null);
    const body = (al_truthy(hasAttrs) ? tail(tail1) : tail1);
    if (((!(al_equal(hd, "routine"))) || (!stringp(fname)))) {
      throw new Error("xa-air-rt: expected (routine name ...)");
    } else {
      return [fname, params, rets, attrs, body];
    }
  }
}

/** Reports whether an external hand-assembled trampoline symbol is a non-GC leaf (read/write only). */
export function xaAirRtNogcExtP(fnm: unknown): unknown {
  return (
    al_equal(fnm, "rt_sha256_blocks_shani") ||
    (
      al_equal(fnm, "rt_sha1_blocks_shani") ||
      (
        al_equal(fnm, "rt_crc32c_hw") ||
        (
          al_equal(fnm, "rt_x64_detect_avx2_fma") ||
          (
            al_equal(fnm, "rt_x64_detect_avx512vl_dq") ||
            (
              al_equal(fnm, "rt_x64_detect_sse41") ||
              (
                al_equal(fnm, "rt_x64_detect_sha_ni") ||
                (
                  al_equal(fnm, "rt_aead_hw_probe") ||
                  (
                    al_equal(fnm, "rt_aead_aes128_ecb_hw") ||
                    (
                      al_equal(fnm, "rt_aead_aes_ecb_hw") ||
                      (
                        al_equal(fnm, "rt_aead_aes128_cbcmac_hw") ||
                        (
                          al_equal(fnm, "rt_aead_aes128_ctr_hw") ||
                          (
                            al_equal(fnm, "rt_aead_aes128_gcm_hw") ||
                            (
                              al_equal(fnm, "rt_aead_aes256_gcm_hw") ||
                              (
                                al_equal(fnm, "rt_aead_chacha20_avx2") ||
                                (
                                  al_equal(fnm, "rt_aead_chacha20_avx512") ||
                                  (
                                    al_equal(fnm, "rt_aead_aes256_gcm_siv_hw") ||
                                    (
                                      al_equal(fnm, "rt_argon2_fill_block_avx512") ||
                                      (
                                        al_equal(fnm, "rt_argon2_fill_block_avx2") ||
                                        (
                                          al_equal(fnm, "rt_sha512_hw_probe") ||
                                          (
                                            al_equal(fnm, "rt_sha512_blocks_hw") ||
                                            (
                                              al_equal(fnm, "rt_sha512_blocks_avx512") ||
                                              (
                                                al_equal(fnm, "rt_pqc_hw_probe") ||
                                                (
                                                  al_equal(fnm, "rt_keccak4x_hw") ||
                                                  (
                                                    al_equal(fnm, "rt_keccak1x_hw") ||
                                                    (
                                                      al_equal(fnm, "rt_keccak1x_avx512") ||
                                                      (
                                                        al_equal(fnm, "rt_keccak1x_absorb_avx512") ||
                                                        (
                                                          al_equal(fnm, "rt_pqmul_avx2") ||
                                                          (
                                                            al_equal(fnm, "rt_ntt_avx2") ||
                                                            (
                                                              al_equal(fnm, "rt_ecc_hw_probe") ||
                                                              (
                                                                al_equal(fnm, "rt_fe25519_mul_hw") ||
                                                                (
                                                                  al_equal(fnm, "rt_fe25519_sq_hw") ||
                                                                  (
                                                                    al_equal(fnm, "rt_p256_mont_mul_hw") ||
                                                                    (
                                                                      al_equal(fnm, "rt_p256_mont_sq_hw") ||
                                                                      (
                                                                        al_equal(fnm, "rt_fe25519_add_hw") ||
                                                                        (
                                                                          al_equal(fnm, "rt_fe25519_sub_hw") ||
                                                                          (
                                                                            al_equal(fnm, "rt_p256_add_hw") ||
                                                                            (
                                                                              al_equal(fnm, "rt_p256_sub_hw") ||
                                                                              (
                                                                                al_equal(fnm, "rt_p256_dbl_hw") ||
                                                                                (
                                                                                  al_equal(fnm, "rt_p256_madd_hw") ||
                                                                                  (
                                                                                    al_equal(fnm, "rt_fe25519_ed_dbl_hw") ||
                                                                                    (
                                                                                      al_equal(fnm, "rt_fe25519_ed_add_hw") ||
                                                                                      (
                                                                                        al_equal(fnm, "rt_ecc_lookup_hw") ||
                                                                                        (
                                                                                          al_equal(fnm, "rt_p384_mont_mul_hw") ||
                                                                                          (
                                                                                            al_equal(fnm, "rt_p384_mont_sq_hw") ||
                                                                                            (
                                                                                              al_equal(fnm, "rt_p384_add_hw") ||
                                                                                              (
                                                                                                al_equal(fnm, "rt_p384_sub_hw") ||
                                                                                                (
                                                                                                  al_equal(fnm, "rt_p384_lookup_hw") ||
                                                                                                  (
                                                                                                    al_equal(fnm, "rt_modexp_hw_probe") ||
                                                                                                    (
                                                                                                      al_equal(fnm, "rt_mont_mul_hw") ||
                                                                                                      (
                                                                                                        al_equal(fnm, "rt_mont_sqr_hw") ||
                                                                                                        (
                                                                                                          al_equal(fnm, "rt_mont_gather_hw") ||
                                                                                                          (
                                                                                                            al_equal(fnm, "rt_mont_rmodn_hw") ||
                                                                                                            (
                                                                                                              al_equal(fnm, "rt_ffi_bmi2_probe") ||
                                                                                                              (al_equal(fnm, "rt_ffi_leb128_dec_bmi2") || al_equal(fnm, "rt_ffi_leb128_enc_bmi2"))
                                                                                                            )
                                                                                                          )
                                                                                                        )
                                                                                                      )
                                                                                                    )
                                                                                                  )
                                                                                                )
                                                                                              )
                                                                                            )
                                                                                          )
                                                                                        )
                                                                                      )
                                                                                    )
                                                                                  )
                                                                                )
                                                                              )
                                                                            )
                                                                          )
                                                                        )
                                                                      )
                                                                    )
                                                                  )
                                                                )
                                                              )
                                                            )
                                                          )
                                                        )
                                                      )
                                                    )
                                                  )
                                                )
                                              )
                                            )
                                          )
                                        )
                                      )
                                    )
                                  )
                                )
                              )
                            )
                          )
                        )
                      )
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

/** Seeds the routine signature map with return types for hand-assembled trampolines and GC/allocator entries. */
export function xaAirRtDefaultSigs(): unknown {
  const m = new Map();
  const m_2 = xaSbPut("rt_gc_entry", null, m);
  const m_3 = xaSbPut("rt_alloc", ["i64"], m_2);
  const m_4 = xaSbPut("rt_alloc_slow", ["i64"], m_3);
  const m_5 = xaSbPut("rt_call_clo", ["val"], m_4);
  const m_6 = xaSbPut("rt_call_clo_vec", ["val"], m_5);
  const m_7 = xaSbPut("rt_clone_thread", ["i64"], m_6);
  const m_8 = xaSbPut("rt_jit_invoke_tramp", ["val"], m_7);
  const m_9 = xaSbPut("rt_sb_longjmp", null, m_8);
  const m_10 = xaSbPut("rt_sha256_blocks_shani", null, m_9);
  const m_11 = xaSbPut("rt_sha1_blocks_shani", null, m_10);
  const m_12 = xaSbPut("rt_crc32c_hw", ["i64"], m_11);
  const m_13 = xaSbPut("rt_x64_detect_avx2_fma", null, m_12);
  const m_14 = xaSbPut("rt_x64_detect_avx512vl_dq", null, m_13);
  const m_15 = xaSbPut("rt_x64_detect_sse41", null, m_14);
  const m_16 = xaSbPut("rt_x64_detect_sha_ni", null, m_15);
  const m_17 = xaSbPut("rt_aead_hw_probe", ["i64"], m_16);
  const m_18 = xaSbPut("rt_aead_aes128_ecb_hw", ["i64"], m_17);
  const m_19 = xaSbPut("rt_aead_aes_ecb_hw", ["i64"], m_18);
  const m_20 = xaSbPut("rt_aead_aes128_cbcmac_hw", ["i64"], m_19);
  const m_21 = xaSbPut("rt_aead_aes128_ctr_hw", ["i64"], m_20);
  const m_22 = xaSbPut("rt_aead_aes128_gcm_hw", ["i64"], m_21);
  const m_23 = xaSbPut("rt_aead_aes256_gcm_hw", ["i64"], m_22);
  const m_24 = xaSbPut("rt_aead_chacha20_avx2", ["i64"], m_23);
  const m_25 = xaSbPut("rt_aead_chacha20_avx512", ["i64"], m_24);
  const m_26 = xaSbPut("rt_aead_aes256_gcm_siv_hw", ["i64"], m_25);
  const m_27 = xaSbPut("rt_argon2_fill_block_avx512", ["i64"], m_26);
  const m_28 = xaSbPut("rt_argon2_fill_block_avx2", ["i64"], m_27);
  const m_29 = xaSbPut("rt_sha512_hw_probe", ["i64"], m_28);
  const m_30 = xaSbPut("rt_wasm_memory_size", ["i64"], m_29);
  const m_31 = xaSbPut("rt_sha512_blocks_hw", ["i64"], m_30);
  const m_32 = xaSbPut("rt_sha512_blocks_avx512", ["i64"], m_31);
  const m_33 = xaSbPut("rt_pqc_hw_probe", ["i64"], m_32);
  const m_34 = xaSbPut("rt_keccak4x_hw", ["i64"], m_33);
  const m_35 = xaSbPut("rt_keccak1x_hw", ["i64"], m_34);
  const m_36 = xaSbPut("rt_keccak1x_avx512", ["i64"], m_35);
  const m_37 = xaSbPut("rt_keccak1x_absorb_avx512", ["i64"], m_36);
  const m_38 = xaSbPut("rt_pqmul_avx2", ["i64"], m_37);
  const m_39 = xaSbPut("rt_ntt_avx2", ["i64"], m_38);
  const m_40 = xaSbPut("rt_ecc_hw_probe", ["i64"], m_39);
  const m_41 = xaSbPut("rt_fe25519_mul_hw", ["i64"], m_40);
  const m_42 = xaSbPut("rt_fe25519_sq_hw", ["i64"], m_41);
  const m_43 = xaSbPut("rt_p256_mont_mul_hw", ["i64"], m_42);
  const m_44 = xaSbPut("rt_p256_mont_sq_hw", ["i64"], m_43);
  const m_45 = xaSbPut("rt_fe25519_add_hw", ["i64"], m_44);
  const m_46 = xaSbPut("rt_fe25519_sub_hw", ["i64"], m_45);
  const m_47 = xaSbPut("rt_p256_add_hw", ["i64"], m_46);
  const m_48 = xaSbPut("rt_p256_sub_hw", ["i64"], m_47);
  const m_49 = xaSbPut("rt_p256_dbl_hw", ["i64"], m_48);
  const m_50 = xaSbPut("rt_p256_madd_hw", ["i64"], m_49);
  const m_51 = xaSbPut("rt_fe25519_ed_dbl_hw", ["i64"], m_50);
  const m_52 = xaSbPut("rt_fe25519_ed_add_hw", ["i64"], m_51);
  const m_53 = xaSbPut("rt_ecc_lookup_hw", ["i64"], m_52);
  const m_54 = xaSbPut("rt_p384_mont_mul_hw", ["i64"], m_53);
  const m_55 = xaSbPut("rt_p384_mont_sq_hw", ["i64"], m_54);
  const m_56 = xaSbPut("rt_p384_add_hw", ["i64"], m_55);
  const m_57 = xaSbPut("rt_p384_sub_hw", ["i64"], m_56);
  const m_58 = xaSbPut("rt_p384_lookup_hw", ["i64"], m_57);
  const m_59 = xaSbPut("rt_modexp_hw_probe", ["i64"], m_58);
  const m_60 = xaSbPut("rt_mont_mul_hw", ["i64"], m_59);
  const m_61 = xaSbPut("rt_mont_sqr_hw", ["i64"], m_60);
  const m_62 = xaSbPut("rt_mont_gather_hw", ["i64"], m_61);
  const m_63 = xaSbPut("rt_mont_rmodn_hw", ["i64"], m_62);
  const m_64 = xaSbPut("rt_ffi_bmi2_probe", ["i64"], m_63);
  const m_65 = xaSbPut("rt_ffi_leb128_dec_bmi2", ["val"], m_64);
  const m_66 = xaSbPut("rt_ffi_leb128_enc_bmi2", ["val"], m_65);
  const m_67 = xaSbPut("rt_b_xa_try", ["val"], m_66);
  const m_68 = xaSbPut("rt_unwind_return", null, m_67);
  const m_69 = xaSbPut("rt_lib_run_init_on_tc", ["i64"], m_68);
  const m_70 = xaSbPut("rt_restore_heap_regs", null, m_69);
  const m_71 = xaSbPut("xa_init_program", null, m_70);
  return m_71;
}

/** Pre-scans module forms to collect every routine's declared return-type list before lowering calls. */
export function xaAirRtScanModSigs(forms: unknown, sigs: unknown): unknown {
  if ((forms === null)) {
    return sigs;
  } else {
    const f = head(forms);
    if ((pairp(f) && al_equal(xaAirRtKwStr(head(f)), "routine"))) {
      const hdr = xaAirRtParseRoutineHdr(f);
      return xaAirRtScanModSigs(tail(forms), xaSbPut(nth(0n, hdr), nth(2n, hdr), sigs));
    } else {
      return xaAirRtScanModSigs(tail(forms), sigs);
    }
  }
}

/** Maps an Alien-S v2 integer/bitwise binary operator keyword to its AIR-L opcode. */
export function xaAirRtBinAluOp(hd: unknown): unknown {
  if (al_equal(hd, "+")) {
    return "l.add";
  } else if (al_equal(hd, "-")) {
    return "l.sub";
  } else if (al_equal(hd, "*")) {
    return "l.mul";
  } else if (al_equal(hd, "sdiv")) {
    return "l.sdiv";
  } else if (al_equal(hd, "srem")) {
    return "l.srem";
  } else if (al_equal(hd, "udiv")) {
    return "l.udiv";
  } else if (al_equal(hd, "urem")) {
    return "l.urem";
  } else if (al_equal(hd, "and")) {
    return "l.and";
  } else if (al_equal(hd, "or")) {
    return "l.or";
  } else if (al_equal(hd, "xor")) {
    return "l.xor";
  } else if (al_equal(hd, "shl")) {
    return "l.shl";
  } else if (al_equal(hd, "shr")) {
    return "l.shr";
  } else if (al_equal(hd, "sar")) {
    return "l.sar";
  } else {
    return null;
  }
}

/** Maps an Alien-S v2 signed or unsigned integer comparison keyword to its AIR-L opcode. */
export function xaAirRtCmpOp(hd: unknown): unknown {
  if (al_equal(hd, "==")) {
    return "l.eq";
  } else if (al_equal(hd, "!=")) {
    return "l.ne";
  } else if (al_equal(hd, "<")) {
    return "l.lt";
  } else if (al_equal(hd, "<=")) {
    return "l.le";
  } else if (al_equal(hd, ">")) {
    return "l.gt";
  } else if (al_equal(hd, ">=")) {
    return "l.ge";
  } else if (al_equal(hd, "u<")) {
    return "l.ult";
  } else if (al_equal(hd, "u<=")) {
    return "l.ule";
  } else if (al_equal(hd, "u>")) {
    return "l.ugt";
  } else if (al_equal(hd, "u>=")) {
    return "l.uge";
  } else {
    return null;
  }
}

/** Maps an Alien-S v2 f64 or f32 binary arithmetic keyword to its (AIR-L-opcode result-type) pair. */
export function xaAirRtFbinOp(hd: unknown): unknown {
  if (al_equal(hd, "fadd")) {
    return ["l.fadd", "f64"];
  } else if (al_equal(hd, "fsub")) {
    return ["l.fsub", "f64"];
  } else if (al_equal(hd, "fmul")) {
    return ["l.fmul", "f64"];
  } else if (al_equal(hd, "fdiv")) {
    return ["l.fdiv", "f64"];
  } else if (al_equal(hd, "f32-add")) {
    return ["l.fadd", "f32"];
  } else if (al_equal(hd, "f32-sub")) {
    return ["l.fsub", "f32"];
  } else if (al_equal(hd, "f32-mul")) {
    return ["l.fmul", "f32"];
  } else if (al_equal(hd, "f32-div")) {
    return ["l.fdiv", "f32"];
  } else {
    return null;
  }
}

/** Maps an Alien-S v2 floating-point comparison keyword to its AIR l.fcmp predicate symbol. */
export function xaAirRtFcmpOp(hd: unknown): unknown {
  if (al_equal(hd, "f==")) {
    return "oeq";
  } else if (al_equal(hd, "f!=")) {
    return "une";
  } else if (al_equal(hd, "f<")) {
    return "olt";
  } else if (al_equal(hd, "f<=")) {
    return "ole";
  } else if (al_equal(hd, "f>")) {
    return "ogt";
  } else if (al_equal(hd, "f>=")) {
    return "oge";
  } else if (al_equal(hd, "f-ord")) {
    return "ord";
  } else {
    return null;
  }
}

/**
 * Resolves an ISA string, canonical target triple, or target descriptor to its ordered (impl ...) fallback chain.
 * Legacy ISA strings ("x86-64", "aarch64") prepend "static" so zero-libc --out-elf builds emit zero external C calls.
 */
export function xaAirRtTargetChain(target: unknown): unknown {
  if ((pairp(target) && (xaListLen(target) >= 8n))) {
    return xaTgtImplChain(target);
  } else if (al_equal(target, "x86-64")) {
    return ["static", "x86-64-linux", "linux-glibc", "linux", "linux-kernel", "x86-64", "portable"];
  } else if (al_equal(target, "aarch64")) {
    return ["static", "aarch64-linux", "linux-glibc", "linux", "linux-kernel", "aarch64", "portable"];
  } else if (stringp(target)) {
    const td = xaTgtLookup(target);
    if ((!(td === null))) {
      return xaTgtImplChain(td);
    } else {
      return [target, "portable"];
    }
  } else {
    return ["portable"];
  }
}

/** Reports whether a target string or descriptor belongs to the Apple (Darwin/iOS) target family. */
export function xaAirRtTargetAppleP(target: unknown): unknown {
  return al_bool((!(xaAirRtInListP("apple", xaAirRtTargetChain(target)) === null)));
}

/** Reports whether a target string or descriptor belongs to the Windows target family. */
export function xaAirRtTargetWindowsP(target: unknown): unknown {
  return al_bool((!(xaAirRtInListP("windows", xaAirRtTargetChain(target)) === null)));
}

/** Reports whether a target lowers Linux (sys ...) forms through PAL bridge routines (Apple or Windows). */
export function xaAirRtTargetPalSysP(target: unknown): unknown {
  return al_or(xaAirRtTargetAppleP(target), () => xaAirRtTargetWindowsP(target));
}

/** Maps a Linux syscall name to its PAL compatibility bridge routine when lowering for Apple or Windows. */
export function xaAirRtSysPalName(sname: unknown): unknown {
  if (al_equal(sname, "mmap")) {
    return "rt_pal_sys_mmap";
  } else if (al_equal(sname, "munmap")) {
    return "rt_pal_munmap";
  } else if (al_equal(sname, "mprotect")) {
    return "rt_pal_mprotect";
  } else if (al_equal(sname, "madvise")) {
    return "rt_pal_madvise";
  } else if (al_equal(sname, "close")) {
    return "rt_pal_close";
  } else if (al_equal(sname, "read")) {
    return "rt_pal_read";
  } else if (al_equal(sname, "write")) {
    return "rt_pal_write";
  } else if (al_equal(sname, "openat")) {
    return "rt_pal_sys_openat";
  } else if (al_equal(sname, "exit_group")) {
    return "rt_pal_exit";
  } else if (al_equal(sname, "sched_yield")) {
    return "rt_pal_sched_yield";
  } else if (al_equal(sname, "gettid")) {
    return "rt_pal_tid";
  } else if (al_equal(sname, "getrandom")) {
    return "rt_pal_sys_getrandom";
  } else if (al_equal(sname, "clock_gettime")) {
    return "rt_pal_sys_clock_gettime";
  } else if (al_equal(sname, "nanosleep")) {
    return "rt_pal_sys_nanosleep";
  } else if (al_equal(sname, "futex")) {
    return "rt_pal_sys_futex";
  } else if (al_equal(sname, "fcntl")) {
    return "rt_pal_sys_fcntl";
  } else if (al_equal(sname, "socket")) {
    return "rt_pal_socket";
  } else if (al_equal(sname, "bind")) {
    return "rt_pal_bind";
  } else if (al_equal(sname, "listen")) {
    return "rt_pal_listen";
  } else if (al_equal(sname, "accept4")) {
    return "rt_pal_sys_accept4";
  } else if (al_equal(sname, "connect")) {
    return "rt_pal_connect";
  } else if (al_equal(sname, "sendto")) {
    return "rt_pal_sendto";
  } else if (al_equal(sname, "recvfrom")) {
    return "rt_pal_recvfrom";
  } else if (al_equal(sname, "setsockopt")) {
    return "rt_pal_setsockopt";
  } else if (al_equal(sname, "shutdown")) {
    return "rt_pal_shutdown";
  } else if (al_equal(sname, "ppoll")) {
    return "rt_pal_sys_ppoll";
  } else if (al_equal(sname, "pipe2")) {
    return "rt_pal_sys_pipe2";
  } else if (al_equal(sname, "mkdirat")) {
    return "rt_pal_sys_mkdirat";
  } else if (al_equal(sname, "unlinkat")) {
    return "rt_pal_sys_unlinkat";
  } else if (al_equal(sname, "renameat")) {
    return "rt_pal_sys_renameat";
  } else if (al_equal(sname, "readlinkat")) {
    return "rt_pal_sys_readlinkat";
  } else if (al_equal(sname, "getcwd")) {
    return "rt_pal_getcwd";
  } else if (al_equal(sname, "fchmod")) {
    return "rt_pal_sys_fchmod";
  } else if (al_equal(sname, "fchmodat")) {
    return "rt_pal_sys_fchmodat";
  } else if (al_equal(sname, "wait4")) {
    return "rt_pal_sys_wait4";
  } else if (al_equal(sname, "kill")) {
    return "rt_pal_sys_kill";
  } else if (al_equal(sname, "dup3")) {
    return "rt_pal_sys_dup3";
  } else if (al_equal(sname, "ioctl")) {
    return "rt_pal_sys_ioctl";
  } else if (al_equal(sname, "rt_sigaction")) {
    return "rt_pal_sys_sigaction";
  } else if (al_equal(sname, "prlimit64")) {
    return "rt_pal_sys_prlimit64";
  } else if (al_equal(sname, "getrlimit")) {
    return "rt_pal_sys_getrlimit";
  } else if (al_equal(sname, "prctl")) {
    return "rt_pal_sys_enosys5";
  } else if (al_equal(sname, "seccomp")) {
    return "rt_pal_sys_enosys3";
  } else if (al_equal(sname, "close_range")) {
    return "rt_pal_sys_enosys3";
  } else if (al_equal(sname, "clone")) {
    return "rt_pal_sys_enosys5";
  } else if (al_equal(sname, "execve")) {
    return "rt_pal_sys_enosys3";
  } else if (al_equal(sname, "statx")) {
    return "rt_pal_sys_statx";
  } else if (al_equal(sname, "newfstatat")) {
    return "rt_pal_sys_fstatat";
  } else if (al_equal(sname, "getdents64")) {
    return "rt_pal_sys_enosys3";
  } else if (al_equal(sname, "pread64")) {
    return "rt_pal_sys_enosys4";
  } else if (al_equal(sname, "pwrite64")) {
    return "rt_pal_sys_enosys4";
  } else if (al_equal(sname, "fdatasync")) {
    return "rt_pal_sys_enosys1";
  } else if (al_equal(sname, "ftruncate")) {
    return "rt_pal_sys_enosys2";
  } else if (al_equal(sname, "fallocate")) {
    return "rt_pal_sys_enosys4";
  } else if (al_equal(sname, "fsync")) {
    return "rt_pal_sys_enosys1";
  } else if (al_equal(sname, "flock")) {
    return "rt_pal_sys_enosys2";
  } else if (al_equal(sname, "io_uring_setup")) {
    return "rt_pal_sys_enosys2";
  } else if (al_equal(sname, "io_uring_enter")) {
    return "rt_pal_sys_enosys6";
  } else {
    return "rt_pal_sys_enosys0";
  }
}

/** Compatibility alias mapping a Linux syscall name to its PAL bridge routine on Apple or Windows targets. */
export function xaAirRtAppleSysPalName(sname: unknown): unknown {
  return xaAirRtSysPalName(sname);
}

/** Searches (impl ...) arms for the exact key string and returns its body list or nil. */
export function xaAirRtFindImplArm(arms: unknown, key: unknown): unknown {
  if ((arms === null)) {
    return null;
  } else {
    const a = head(arms);
    const k = (pairp(a) ? xaAirRtKwStr(head(a)) : null);
    if (al_equal(k, key)) {
      return tail(a);
    } else {
      return xaAirRtFindImplArm(tail(arms), key);
    }
  }
}

/** Walks an ordered target-chain list, returning the first matching (impl ...) arm body or nil. */
export function xaAirRtPickImplChain(arms: unknown, chain: unknown): unknown {
  if ((chain === null)) {
    return null;
  } else {
    const hit = xaAirRtFindImplArm(arms, head(chain));
    if ((!(hit === null))) {
      return hit;
    } else {
      return xaAirRtPickImplChain(arms, tail(chain));
    }
  }
}

/** Selects the highest-priority matching target arm from an (impl ...) form using the target's impl-chain. */
export function xaAirRtPickImpl(arms: unknown, target: unknown): unknown {
  return xaAirRtPickImplChain(arms, xaAirRtTargetChain(target));
}

/** Snapshots the current SSA operand for each listed slot ID to form branch/jump block arguments. */
export function xaAirRtSidsOps(sids: unknown, svals: unknown, acc: unknown): unknown {
  if ((sids === null)) {
    return reverse(acc);
  } else {
    const sid = head(sids);
    const h = xaSbGet(sid, svals);
    return xaAirRtSidsOps(tail(sids), svals, cons(((h === null) ? [sym("imm-i"), 0n] : tail(h)), acc));
  }
}

/** Finds active slot IDs whose SSA operands differ between two branches and therefore need join parameters. */
export function xaAirRtDiffSidsLoop(sids: unknown, v1: unknown, v2: unknown, acc: unknown): unknown {
  if ((sids === null)) {
    return reverse(acc);
  } else {
    const sid = head(sids);
    const h1 = xaSbGet(sid, v1);
    const h2 = xaSbGet(sid, v2);
    const o1 = ((h1 === null) ? null : tail(h1));
    const o2 = ((h2 === null) ? null : tail(h2));
    return xaAirRtDiffSidsLoop(tail(sids), v1, v2, (al_equal(o1, o2) ? acc : cons(sid, acc)));
  }
}

/** Creates fresh SSA block parameters for mutated slots and returns the updated slot-to-operand map. */
export function xaAirRtMkBlkParams(sids: unknown, pfx: unknown, stys: unknown, st: unknown, paramsAcc: unknown, valsMap: unknown): unknown {
  if ((sids === null)) {
    return [reverse(paramsAcc), valsMap, st];
  } else {
    const sid = head(sids);
    const ty = tail(xaSbGet(sid, stys));
    const vr = xaAirRtFreshVal(pfx, st);
    const vn = head(vr);
    const st1 = tail(vr);
    return xaAirRtMkBlkParams(tail(sids), pfx, stys, st1, cons([vn, ty, null], paramsAcc), xaSbPut(sid, [sym("var"), vn], valsMap));
  }
}

/** Backpatches a branch's placeholder "__pending__" jump terminator once the join block and phi args are known. */
export function xaAirRtPatchLastJump(fblks: unknown, targetBid: unknown, jblkName: unknown, args: unknown): unknown {
  return xaAirRtPatchFblksLoop(fblks, targetBid, jblkName, args, null);
}

/** Searches closed blocks for a specific predecessor block and replaces its terminator with a finalized jump. */
export function xaAirRtPatchFblksLoop(fblks: unknown, targetBname: unknown, jblkName: unknown, args: unknown, acc: unknown): unknown {
  if ((fblks === null)) {
    return reverse(acc);
  } else {
    const fb = head(fblks);
    if (al_equal(nth(0n, fb), targetBname)) {
      const nfb = [
        nth(0n, fb),
        nth(1n, fb),
        nth(2n, fb),
        xaAirMkTerm("jump", [[sym("blk-ref"), jblkName, args]], null, null),
        nth(4n, fb)
      ];
      return xaRevPrepend(acc, cons(nfb, tail(fblks)));
    } else {
      return xaAirRtPatchFblksLoop(tail(fblks), targetBname, jblkName, args, cons(fb, acc));
    }
  }
}

/** Closes the current open block with an unconditional jump carrying block arguments. */
export function xaAirRtCloseWithJump(bname: unknown, args: unknown, st: unknown): unknown {
  return xaAirRtCloseBlk(xaAirMkTerm("jump", [[sym("blk-ref"), bname, args]], null, null), st);
}

/** Distinguishes integer literals from f64 constants during condition and memory-address folding. */
export function xaAirRtIntLitP(x: unknown): unknown {
  return (numberp(x) && al_bool((!f64p(x))));
}

/** Detects statically true integer `==`/`!=` literal comparisons so `while` and `step-cond` can elide dead tests. */
export function xaAirRtConstTrueP(form: unknown): unknown {
  if ((pairp(form) &&
    al_truthy(xaAirProperListP(form)) &&
    al_equal(xaListLen(form), 3n) &&
    al_truthy(xaAirRtIntLitP(nth(1n, form))) &&
    al_truthy(xaAirRtIntLitP(nth(2n, form))))) {
    const hd = xaAirRtKwStr(head(form));
    return (
      (al_equal(hd, "==") && al_bool((nth(1n, form) === nth(2n, form)))) ||
      (al_equal(hd, "!=") && al_bool((!(nth(1n, form) === nth(2n, form)))))
    );
  } else {
    return null;
  }
}

/** Recognizes expressions guaranteed to yield an AIR `b1` value for direct short-circuit branching and `select`-to-`zext` lowering. */
export function xaAirRtB1ExprP(form: unknown): unknown {
  if ((!(pairp(form) && al_truthy(xaAirProperListP(form))))) {
    return null;
  } else {
    const hd = xaAirRtKwStr(head(form));
    if ((!(xaAirRtCmpOp(hd) === null))) {
      return true;
    } else if ((!(xaAirRtFcmpOp(hd) === null))) {
      return true;
    } else if (al_equal(hd, "not")) {
      return true;
    } else if ((al_equal(hd, "and") || al_equal(hd, "or"))) {
      if ((tail(form) === null)) {
        return true;
      } else {
        return xaAirRtB1ExprP(nth(1n, form));
      }
    } else {
      return null;
    }
  }
}

/**
 * Scans a loop body worklist (skipping nested `while`s and picking the active `impl` branch) to detect
 * whether any `break` exits the enclosing loop.
 */
export function xaAirRtScanBreakLoop(wl: unknown, target: unknown): unknown {
  if ((wl === null)) {
    return null;
  } else {
    const f = head(wl);
    const rest = tail(wl);
    if ((!(pairp(f) && al_truthy(xaAirProperListP(f))))) {
      return xaAirRtScanBreakLoop(rest, target);
    } else {
      const hd = xaAirRtKwStr(head(f));
      if (al_equal(hd, "break")) {
        return true;
      } else if (al_equal(hd, "while")) {
        return xaAirRtScanBreakLoop(rest, target);
      } else if (al_equal(hd, "progn")) {
        return xaAirRtScanBreakLoop(xaAppendFast(tail(f), rest), target);
      } else if ((al_equal(hd, "let") || al_equal(hd, "let*"))) {
        return xaAirRtScanBreakLoop(xaAppendFast(tail(tail(f)), rest), target);
      } else if (al_equal(hd, "let-mv")) {
        return xaAirRtScanBreakLoop(xaAppendFast(tail(tail(tail(f))), rest), target);
      } else if (al_equal(hd, "if")) {
        const wl1 = ((xaListLen(f) >= 4n) ? cons(nth(3n, f), rest) : rest);
        return xaAirRtScanBreakLoop(cons(nth(2n, f), wl1), target);
      } else if ((al_equal(hd, "when") || al_equal(hd, "unless"))) {
        return xaAirRtScanBreakLoop(xaAppendFast(tail(tail(f)), rest), target);
      } else if (al_equal(hd, "impl")) {
        const br = xaAirRtPickImpl(tail(f), target);
        if ((br === null)) {
          return xaAirRtScanBreakLoop(rest, target);
        } else {
          return xaAirRtScanBreakLoop(xaAppendFast(br, rest), target);
        }
      } else {
        return xaAirRtScanBreakLoop(rest, target);
      }
    }
  }
}

/** Guards folded memory displacements within +/-1 MiB so combined offsets stay safely within native addressing-mode limits. */
export function xaAirRtDispOkP(d: unknown): unknown {
  return (al_bool((d >= -1048576n)) && al_bool((d <= 1048576n)));
}

/**
 * Peels constant integer offsets out of nested `+`/`-` chains into a `(residual . disp)` pair whenever
 * the accumulated displacement stays in range.
 */
export function xaAirRtPeelI64Const(expr: unknown, acc: unknown): unknown {
  if ((pairp(expr) && al_truthy(xaAirProperListP(expr)) && al_equal(xaListLen(expr), 3n))) {
    const hd = xaAirRtKwStr(head(expr));
    const a = nth(1n, expr);
    const b = nth(2n, expr);
    if ((al_equal(hd, "+") && al_truthy(xaAirRtIntLitP(b)) && al_truthy(xaAirRtDispOkP((acc + b))))) {
      return xaAirRtPeelI64Const(a, (acc + b));
    } else if ((al_equal(hd, "+") && al_truthy(xaAirRtIntLitP(a)) && al_truthy(xaAirRtDispOkP((acc + a))))) {
      return xaAirRtPeelI64Const(b, (acc + a));
    } else if ((al_equal(hd, "-") && al_truthy(xaAirRtIntLitP(b)) && al_truthy(xaAirRtDispOkP((acc - b))))) {
      return xaAirRtPeelI64Const(a, (acc - b));
    } else {
      return cons(expr, acc);
    }
  } else {
    return cons(expr, acc);
  }
}

/**
 * Extracts a constant byte displacement from `i64->ptr` (canceling `val->i64` round-trips) or constant `ptr+`
 * bases, returning `(base . disp)`.
 */
export function xaAirRtPeelBase(baseForm: unknown): unknown {
  if ((pairp(baseForm) && al_truthy(xaAirProperListP(baseForm)))) {
    const hd = xaAirRtKwStr(head(baseForm));
    const n = xaListLen(baseForm);
    if ((al_equal(hd, "i64->ptr") && al_equal(n, 2n))) {
      const pr = xaAirRtPeelI64Const(nth(1n, baseForm), 0n);
      const e0 = head(pr);
      const k0 = tail(pr);
      if ((pairp(e0) &&
        al_truthy(xaAirProperListP(e0)) &&
        al_equal(xaListLen(e0), 2n) &&
        al_equal(xaAirRtKwStr(head(e0)), "val->i64"))) {
        return cons(nth(1n, e0), k0);
      } else if ((k0 === 0n)) {
        return cons(baseForm, 0n);
      } else {
        return cons([sym("i64->ptr"), e0], k0);
      }
    } else if ((al_equal(hd, "ptr+") &&
      al_equal(n, 3n) &&
      al_truthy(xaAirRtIntLitP(nth(2n, baseForm))) &&
      al_truthy(xaAirRtDispOkP(nth(2n, baseForm))))) {
      return cons(nth(1n, baseForm), nth(2n, baseForm));
    } else {
      return cons(baseForm, 0n);
    }
  } else {
    return cons(baseForm, 0n);
  }
}

/**
 * Matches scaled-index expressions (`*` by scale, or `shl` by 2/3 for scale 4/8) and returns the unscaled
 * index expression or `nil` for SIB folding.
 */
export function xaAirRtMatchScaled(expr: unknown, scale: unknown): unknown {
  if ((pairp(expr) && al_truthy(xaAirProperListP(expr)) && al_equal(xaListLen(expr), 3n))) {
    const hd = xaAirRtKwStr(head(expr));
    const a = nth(1n, expr);
    const b = nth(2n, expr);
    if ((al_equal(hd, "*") && al_truthy(xaAirRtIntLitP(b)) && (b === scale))) {
      return a;
    } else if ((al_equal(hd, "*") && al_truthy(xaAirRtIntLitP(a)) && (a === scale))) {
      return b;
    } else if ((al_equal(hd, "shl") && (scale === 8n) && al_truthy(xaAirRtIntLitP(b)) && (b === 3n))) {
      return a;
    } else if ((al_equal(hd, "shl") && (scale === 4n) && al_truthy(xaAirRtIntLitP(b)) && (b === 2n))) {
      return a;
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Maps an AIR memory element type to its native SIB index scale (8, 4, 1) or 0 when indexed addressing is unsupported. */
export function xaAirRtNativeSibScale(mty: unknown): unknown {
  if ((al_equal(mty, "i64") || al_equal(mty, "val") || al_equal(mty, "ptr"))) {
    return 8n;
  } else if (al_equal(mty, "i32")) {
    return 4n;
  } else if (al_equal(mty, "i8")) {
    return 1n;
  } else {
    return 0n;
  }
}

/** Returns either (list 'load base-form off-form) or (list 'loadx base-form idx-form scale disp) */
export function xaAirRtFoldMem(mty: unknown, baseForm: unknown, offForm: unknown): unknown {
  const bp = xaAirRtPeelBase(baseForm);
  const b0 = head(bp);
  const k0 = tail(bp);
  const op = xaAirRtPeelI64Const(offForm, 0n);
  const o0 = head(op);
  const k1 = tail(op);
  const tot = (k0 + k1);
  const sc = xaAirRtNativeSibScale(mty);
  if ((al_truthy(xaAirRtIntLitP(o0)) && al_truthy(xaAirRtDispOkP((o0 + tot))))) {
    const cdisp = (o0 + tot);
    if (((sc > 0n) &&
      pairp(b0) &&
      al_truthy(xaAirProperListP(b0)) &&
      al_equal(xaListLen(b0), 2n) &&
      al_equal(xaAirRtKwStr(head(b0)), "i64->ptr") &&
      pairp(nth(1n, b0)) &&
      al_truthy(xaAirProperListP(nth(1n, b0))) &&
      al_equal(xaListLen(nth(1n, b0)), 3n) &&
      al_equal(xaAirRtKwStr(head(nth(1n, b0))), "+"))) {
      const a1 = nth(1n, nth(1n, b0));
      const a2 = nth(2n, nth(1n, b0));
      const idx2 = ((sc === 1n) ? a2 : xaAirRtMatchScaled(a2, sc));
      const idx1 = ((!(idx2 === null)) ? null : ((sc === 1n) ? null : xaAirRtMatchScaled(a1, sc)));
      if ((!(idx2 === null))) {
        const bp2 = xaAirRtPeelBase([sym("i64->ptr"), a1]);
        if (al_truthy(xaAirRtDispOkP((cdisp + tail(bp2))))) {
          return [sym("loadx"), head(bp2), idx2, sc, (cdisp + tail(bp2))];
        } else {
          return [sym("load"), b0, cdisp];
        }
      } else if (((!(idx1 === null)) && symbolp(a2))) {
        const bp2 = xaAirRtPeelBase([sym("i64->ptr"), a2]);
        if (al_truthy(xaAirRtDispOkP((cdisp + tail(bp2))))) {
          return [sym("loadx"), head(bp2), idx1, sc, (cdisp + tail(bp2))];
        } else {
          return [sym("load"), b0, cdisp];
        }
      } else {
        return [sym("load"), b0, cdisp];
      }
    } else {
      return [sym("load"), b0, cdisp];
    }
  } else if (((sc > 1n) && al_truthy(xaAirRtDispOkP(tot)))) {
    const idx = xaAirRtMatchScaled(o0, sc);
    if ((!(idx === null))) {
      return [sym("loadx"), b0, idx, sc, tot];
    } else if ((k0 === 0n)) {
      return [sym("load"), b0, offForm];
    } else {
      return [sym("load"), b0, [sym("+"), offForm, k0]];
    }
  } else if (((sc === 1n) && al_truthy(xaAirRtDispOkP(tot)))) {
    return [sym("loadx"), b0, o0, 1n, tot];
  } else {
    if ((k0 === 0n)) {
      return [sym("load"), b0, offForm];
    } else {
      return [sym("load"), baseForm, offForm];
    }
  }
}

/**
 * Lowers boolean conditions directly into CFG branches (inverting `not`, short-circuiting `b1` `and`/`or`,
 * and eliding constant-true tests) before falling back to value evaluation.
 */
export function xaAirRtStepCond(condE: unknown, tb: unknown, targs: unknown, fb: unknown, fargs: unknown, kstk: unknown, st: unknown): unknown {
  if (al_truthy(xaAirRtConstTrueP(condE))) {
    return xaAirRtApplyKUnit(kstk, xaAirRtCloseWithJump(tb, targs, st));
  } else if ((pairp(condE) && al_truthy(xaAirProperListP(condE)))) {
    const hd = xaAirRtKwStr(head(condE));
    const n = xaListLen(condE);
    if ((al_equal(hd, "not") && al_equal(n, 2n))) {
      return xaAirRtStepCond(nth(1n, condE), fb, fargs, tb, targs, kstk, st);
    } else if ((al_equal(hd, "and") && al_equal(n, 1n))) {
      return xaAirRtApplyKUnit(kstk, xaAirRtCloseWithJump(tb, targs, st));
    } else if ((al_equal(hd, "and") && al_equal(n, 2n))) {
      return xaAirRtStepCond(nth(1n, condE), tb, targs, fb, fargs, kstk, st);
    } else if ((al_equal(hd, "and") && (n >= 3n) && al_truthy(xaAirRtB1ExprP(nth(1n, condE))))) {
      const brm = xaAirRtFreshBlk("ca_", st);
      const mid = head(brm);
      const restE = (al_equal(n, 3n) ? nth(2n, condE) : cons(sym("and"), tail(tail(condE))));
      return xaAirRtStepCond(nth(1n, condE), mid, null, fb, fargs, cons([sym("k-cond-next"), mid, restE, tb, targs, fb, fargs], kstk), tail(brm));
    } else if ((al_equal(hd, "or") && al_equal(n, 1n))) {
      return xaAirRtApplyKUnit(kstk, xaAirRtCloseWithJump(fb, fargs, st));
    } else if ((al_equal(hd, "or") && al_equal(n, 2n))) {
      return xaAirRtStepCond(nth(1n, condE), tb, targs, fb, fargs, kstk, st);
    } else if ((al_equal(hd, "or") && (n >= 3n) && al_truthy(xaAirRtB1ExprP(nth(1n, condE))))) {
      const brm = xaAirRtFreshBlk("co_", st);
      const mid = head(brm);
      const restE = (al_equal(n, 3n) ? nth(2n, condE) : cons(sym("or"), tail(tail(condE))));
      return xaAirRtStepCond(nth(1n, condE), tb, targs, mid, null, cons([sym("k-cond-next"), mid, restE, tb, targs, fb, fargs], kstk), tail(brm));
    } else {
      return xaAirRtStep([sym("expr"), condE], cons([sym("k-br-cond"), tb, targs, fb, fargs], kstk), st);
    }
  } else {
    return xaAirRtStep([sym("expr"), condE], cons([sym("k-br-cond"), tb, targs, fb, fargs], kstk), st);
  }
}

/** Resolves a thread-context (TC) slot's AIR type ("val" for GC-traced slots, "i64" for raw slots). */
export function xaAirRtTcSlotTy(sname: unknown): unknown {
  const info = xaAirTcSlotInfo(sname);
  if ((info === null)) {
    throw new Error(("xa-air-rt: unknown TC slot " + sname));
  } else if (al_truthy(nth(1n, info))) {
    return "val";
  } else {
    return "i64";
  }
}

/** Looks up a lexical variable's current SSA operand and AIR type, erroring if unbound. */
export function xaAirRtEvalVar(nm: unknown, st: unknown): unknown {
  const key = (stringp(nm) ? nm : formatSexp(nm));
  const h = xaSbGet(key, xaAirRtStEnv(st));
  const sid = ((h === null) ? null : tail(h));
  if ((sid === null)) {
    throw new Error(("xa-air-rt: unbound variable " + key));
  } else {
    const vop = tail(xaSbGet(sid, xaAirRtStSvals(st)));
    const ty = tail(xaSbGet(sid, xaAirRtStStys(st)));
    return cons(vop, ty);
  }
}

/** Parses (let-mv ((name ty) ...) ...) multi-value result bindings into (name . ty) pairs. */
export function xaAirRtParseMvBindings(bs: unknown, acc: unknown): unknown {
  if ((bs === null)) {
    return reverse(acc);
  } else {
    const b = head(bs);
    if ((!(pairp(b) && al_equal(xaListLen(b), 2n)))) {
      throw new Error("xa-air-rt: let-mv binding must be (name ty)");
    } else {
      const nm = xaAirIdentStr(nth(0n, b));
      const ty = xaAirRtParseTy(nth(1n, b));
      if ((!stringp(nm))) {
        throw new Error("xa-air-rt: let-mv binding name must be identifier");
      } else {
        return xaAirRtParseMvBindings(tail(bs), cons(cons(nm, ty), acc));
      }
    }
  }
}

/** Allocates fresh SSA destination names for a multi-value instruction (ovf arithmetic, CAS, multi-ret call). */
export function xaAirRtFreshMvDsts(bs: unknown, pfx: unknown, st: unknown, dstsRev: unknown, varsRev: unknown): unknown {
  if ((bs === null)) {
    return [reverse(dstsRev), reverse(varsRev), st];
  } else {
    const b = head(bs);
    const nm = head(b);
    const ty = tail(b);
    const vr = xaAirRtFreshVal(pfx, st);
    const vn = head(vr);
    return xaAirRtFreshMvDsts(tail(bs), pfx, tail(vr), cons([vn, ty], dstsRev), cons([nm, ty, [sym("var"), vn]], varsRev));
  }
}

/** Emits branchless 64-bit SWAR Hamming weight using pure integer ALU ops (ISR-safe, zero CPUID/FP/SIMD). */
export function xaAirRtEmitPopcntSwar(op: unknown, st: unknown): unknown {
  const s1 = xaAirRtEmit1("ps_", "i64", "l.shr", [op, [sym("imm-i"), 1n]], st);
  const m1 = xaAirRtEmit1("ps_", "i64", "l.and", [head(head(s1)), [sym("imm-i"), 6148914691236517205n]], tail(s1));
  const x1 = xaAirRtEmit1("ps_", "i64", "l.sub", [op, head(head(m1))], tail(m1));
  const a2 = xaAirRtEmit1("ps_", "i64", "l.and", [head(head(x1)), [sym("imm-i"), 3689348814741910323n]], tail(x1));
  const s2 = xaAirRtEmit1("ps_", "i64", "l.shr", [head(head(x1)), [sym("imm-i"), 2n]], tail(a2));
  const b2 = xaAirRtEmit1("ps_", "i64", "l.and", [head(head(s2)), [sym("imm-i"), 3689348814741910323n]], tail(s2));
  const x2 = xaAirRtEmit1("ps_", "i64", "l.add", [head(head(a2)), head(head(b2))], tail(b2));
  const s3 = xaAirRtEmit1("ps_", "i64", "l.shr", [head(head(x2)), [sym("imm-i"), 4n]], tail(x2));
  const a3 = xaAirRtEmit1("ps_", "i64", "l.add", [head(head(x2)), head(head(s3))], tail(s3));
  const x3 = xaAirRtEmit1("ps_", "i64", "l.and", [head(head(a3)), [sym("imm-i"), 1085102592571150095n]], tail(a3));
  const p4 = xaAirRtEmit1("ps_", "i64", "l.mul", [head(head(x3)), [sym("imm-i"), 72340172838076673n]], tail(x3));
  return xaAirRtEmit1("ps_", "i64", "l.shr", [head(head(p4)), [sym("imm-i"), 56n]], tail(p4));
}

/** Emits the AIR-L instruction for a unary Alien-S v2 operator (casts, bitops, float converts, boolean not). */
export function xaAirRtApplyUnop(hd: unknown, pairOp: unknown, st: unknown): unknown {
  const op = head(pairOp);
  if (al_equal(hd, "val->i64")) {
    return xaAirRtEmit1("vb_", "i64", "l.val.bits", [op], st);
  } else if (al_equal(hd, "i64->val")) {
    return xaAirRtEmit1("iv_", "val", "l.val.from.i64", [op], st);
  } else if (al_equal(hd, "ptr->i64")) {
    return xaAirRtEmit1("pi_", "i64", "l.ptr.to.i64", [op], st);
  } else if (al_equal(hd, "i64->ptr")) {
    return xaAirRtEmit1("ip_", "ptr", "l.i64.to.ptr", [op], st);
  } else if (al_equal(hd, "fix-word")) {
    return xaAirRtEmit1("fx_", "val", "l.fix.word", [op], st);
  } else if (al_equal(hd, "neg")) {
    return xaAirRtEmit1("ng_", "i64", "l.neg", [op], st);
  } else if (al_equal(hd, "fsqrt")) {
    return xaAirRtEmit1("sq_", "f64", "l.fsqrt", [op], st);
  } else if (al_equal(hd, "ffloor")) {
    return xaAirRtEmit1("fl_", "f64", "l.ffloor", [op], st);
  } else if (al_equal(hd, "fceil")) {
    return xaAirRtEmit1("cl_", "f64", "l.fceil", [op], st);
  } else if (al_equal(hd, "ftrunc")) {
    return xaAirRtEmit1("tr_", "f64", "l.ftrunc", [op], st);
  } else if (al_equal(hd, "i64->f64")) {
    return xaAirRtEmit1("cf_", "f64", "l.cvt.f64.i64", [op], st);
  } else if (al_equal(hd, "f64->i64")) {
    return xaAirRtEmit1("ci_", "i64", "l.cvt.i64.f64", [op], st);
  } else if (al_equal(hd, "f32->f64")) {
    return xaAirRtEmit1("cf_", "f64", "l.cvt.f64.f32", [op], st);
  } else if (al_equal(hd, "f64->f32")) {
    return xaAirRtEmit1("cf_", "f32", "l.cvt.f32.f64", [op], st);
  } else if (al_equal(hd, "popcnt")) {
    return xaAirRtEmit1("pc_", "i64", "l.popcnt", [op], st);
  } else if (al_equal(hd, "popcnt-swar")) {
    return xaAirRtEmitPopcntSwar(op, st);
  } else if (al_equal(hd, "clz")) {
    return xaAirRtEmit1("lz_", "i64", "l.clz", [op], st);
  } else if (al_equal(hd, "ctz")) {
    return xaAirRtEmit1("tz_", "i64", "l.ctz", [op], st);
  } else if (al_equal(hd, "bswap32")) {
    return xaAirRtEmit1("bs_", "i32", "l.bswap", [op], st);
  } else if (al_equal(hd, "bswap64")) {
    return xaAirRtEmit1("bs_", "i64", "l.bswap", [op], st);
  } else if (al_equal(hd, "not")) {
    const r1 = xaAirRtEmit1("nz_", "i64", "l.zext", [[sym("imm-type"), "i64"], op], st);
    return xaAirRtEmit1("nt_", "b1", "l.eq", [head(head(r1)), [sym("imm-i"), 0n]], tail(r1));
  } else {
    throw new Error(("xa-air-rt: unknown unary op " + hd));
  }
}

/**
 * Emits `opc a b` (true means out of bounds) in the open block and closes it with a branch to err-ref
 * or a fresh continuation block; returns (continuation-block . st) with the continuation still unopened.
 */
export function xaAirRtSGuard(opc: unknown, a: unknown, b: unknown, errRef: unknown, st: unknown): unknown {
  const c = xaAirRtEmit1("ck_", "b1", opc, [a, b], st);
  const nx = xaAirRtFreshBlk("sck_", tail(c));
  const br = xaAirMkTerm("br", [head(head(c)), errRef, [sym("blk-ref"), head(nx), null]], null, null);
  return cons(head(nx), xaAirRtCloseBlk(br, tail(nx)));
}

/**
 * Emits guard specs in order: `(opc a b)` traps when true (b may be 'tmp), `("subk" x k)` sets tmp = x - k and
 * `("addk" x k)` sets tmp = x + k.
 * Returns (pending-block . st): pending, when non-nil, is the closed predecessor's unopened continuation.
 */
export function xaAirRtSGuardsLoop(specs: unknown, tmp: unknown, errRef: unknown, nxt: unknown, st: unknown): unknown {
  if ((specs === null)) {
    return cons(nxt, st);
  } else {
    const st1 = ((nxt === null) ? st : xaAirRtOpenBlk(nxt, null, null, st));
    const sp = head(specs);
    if ((al_equal(head(sp), "subk") || al_equal(head(sp), "addk"))) {
      const r = xaAirRtEmit1("lm_", "i64", (al_equal(head(sp), "subk") ? "l.sub" : "l.add"), [nth(1n, sp), [sym("imm-i"), nth(2n, sp)]], st1);
      return xaAirRtSGuardsLoop(tail(specs), head(head(r)), errRef, null, tail(r));
    } else {
      const g = xaAirRtSGuard(head(sp), nth(1n, sp), (al_eq(nth(2n, sp), sym("tmp")) ? tmp : nth(2n, sp)), errRef, st1);
      return xaAirRtSGuardsLoop(tail(specs), tmp, errRef, head(g), tail(g));
    }
  }
}

/**
 * Emits typed Alien-S bounds guards (ending in a guard), one shared cold `trap bounds` block, and
 * opens the in-bounds continuation block.
 */
export function xaAirRtSGuarded(specs: unknown, st: unknown): unknown {
  const chk = (
    (specs === null)
      ? (() => { throw new Error("xa-air-rt: checked access without guards"); })()
      : true
  );
  const err = xaAirRtFreshBlk("soob_", st);
  const pc = xaAirRtStPcache(st);
  const r = xaAirRtSGuardsLoop(specs, null, [sym("blk-ref"), head(err), null], null, tail(err));
  const __th_1 = xaAirRtOpenBlk(head(err), null, ["cold"], tail(r));
  const __th_2 = xaAirRtCloseBlk(xaAirMkTerm("trap", [[sym("imm-sym"), "bounds"]], null, null), __th_1);
  const __th_3 = xaAirRtOpenBlk(head(r), null, null, __th_2);
  return xaAirRtStSetPcacheTo(pc, __th_3);
}

/** Argument-order adapter of xa-air-rt-st-set-pcache for `->>` pipelines. */
export function xaAirRtStSetPcacheTo(c: unknown, st: unknown): unknown {
  return xaAirRtStSetPcache(st, c);
}

/**
 * Guard specs for a checked access. For span > 1, guard len before computing len - span, unless "range" proves
 * len >= span. The unsigned comparison rejects both negative and too-large indices. "none" keeps no index checks.
 * "bounded" (index proven in a small nonnegative range) needs only `len < idx + span`, which cannot wrap.
 */
export function xaAirRtSIdxSpecs(mode: unknown, len_2: unknown, idx: unknown, span: unknown): unknown {
  const neg = ["l.lt", idx, [sym("imm-i"), 0n]];
  const hasEnd = (al_equal(mode, "both") || al_equal(mode, "end"));
  if (((span > 1n) && al_equal(mode, "range"))) {
    return [["subk", len_2, span], ["l.ugt", idx, sym("tmp")]];
  } else if (((span > 1n) && al_equal(mode, "bounded") && al_eq(xaAirVOpTag(idx), sym("imm-i")))) {
    return [["l.lt", len_2, [sym("imm-i"), (xaAirVOpArg1(idx) + span)]]];
  } else if (((span > 1n) && al_equal(mode, "bounded"))) {
    return [["addk", idx, span], ["l.lt", len_2, sym("tmp")]];
  } else if ((!(al_truthy(hasEnd) || al_equal(mode, "neg") || al_equal(mode, "none")))) {
    throw new Error(("xa-air-rt: unknown typed Alien-S check mode " + al_str(mode)));
  } else if (((span > 1n) && al_truthy(hasEnd))) {
    return [["l.lt", len_2, [sym("imm-i"), span]], ["subk", len_2, span], ["l.ugt", idx, sym("tmp")]];
  } else if (al_equal(mode, "none")) {
    return null;
  } else if ((span > 1n)) {
    return [neg];
  } else if (al_equal(mode, "both")) {
    return [neg, ["l.ge", idx, len_2]];
  } else if (al_equal(mode, "end")) {
    return [["l.ge", idx, len_2]];
  } else {
    return [neg];
  }
}

/** Checked byte read for typed Alien-S `at`: emits the index guards mode requires, then zero-extends the byte. */
export function xaAirRtSByteAt(mode: unknown, ptr: unknown, len_2: unknown, idx: unknown, st: unknown): unknown {
  const st1 = xaAirRtSGuarded(xaAirRtSIdxSpecs(mode, len_2, idx, 1n), st);
  const byte = xaAirRtEmit1("ld_", "i8", "l.load", [[sym("imm-type"), "i8"], ptr, idx], st1);
  return xaAirRtEmit1("cv_", "i64", "l.zext", [[sym("imm-type"), "i64"], head(head(byte))], tail(byte));
}

/** Checked little-endian 8-byte read for typed Alien-S `load-u64` (unaligned; both targets are little-endian). */
export function xaAirRtSLoadU64(mode: unknown, ptr: unknown, len_2: unknown, idx: unknown, st: unknown): unknown {
  const st1 = xaAirRtSGuarded(xaAirRtSIdxSpecs(mode, len_2, idx, 8n), st);
  return xaAirRtEmit1("ld_", "i64", "l.load", [[sym("imm-type"), "i64"], ptr, idx], st1);
}

/**
 * Checked byte store for typed Alien-S `put!`: the index guards mode requires, then a value guard
 * (unsigned val > 255) before truncating and storing i8.
 */
export function xaAirRtSBytePut(mode: unknown, ptr: unknown, len_2: unknown, idx: unknown, val: unknown, st: unknown): unknown {
  const specs = xaAppendFast(xaAirRtSIdxSpecs(mode, len_2, idx, 1n), [["l.ugt", val, [sym("imm-i"), 255n]]]);
  const st1 = xaAirRtSGuarded(specs, st);
  const bval = xaAirRtEmit1("cv_", "i8", "l.trunc", [[sym("imm-type"), "i8"], val], st1);
  return xaAirRtEmit0("l.store", [[sym("imm-type"), "i8"], ptr, idx, head(head(bval))], tail(bval));
}

/** Maps typed Alien-S access byte width (1, 2, 4, or 8) to its AIR-L integer memory type string. */
export function xaAirRtSWidthTy(w: unknown): unknown {
  if ((w === 1n)) {
    return "i8";
  } else if ((w === 2n)) {
    return "i16";
  } else if ((w === 4n)) {
    return "i32";
  } else if ((w === 8n)) {
    return "i64";
  } else {
    throw new Error(("xa-air-rt: unsupported Alien-S width " + al_str(w)));
  }
}

/**
 * Forms the `(base . offset)` address of a checked access once the base index is validated. A literal base index
 * stays a single displacement; a variable one with a field offset becomes `ptr + idx` plus an immediate offset, so
 * the backend folds the field offset into the memory operand instead of materializing `idx + off` and `ptr + that`.
 */
export function xaAirRtSAddr(ptr: unknown, idx: unknown, off: unknown, st: unknown): unknown {
  if ((off === 0n)) {
    return cons(cons(ptr, idx), st);
  } else if (al_eq(xaAirVOpTag(idx), sym("imm-i"))) {
    return cons(cons(ptr, [sym("imm-i"), xaAirOptI64Wrap((xaAirVOpArg1(idx) + off))]), st);
  } else {
    const key = (al_str(ptr) + (" " + al_str(idx)));
    const pc = xaAirRtStPcache(st);
    const hit = (
      (al_eq(xaAirVOpTag(ptr), sym("var")) && al_eq(xaAirVOpTag(idx), sym("var")))
        ? assoc(key, pc)
        : null
    );
    if ((!(hit === null))) {
      return cons(cons(tail(hit), [sym("imm-i"), off]), st);
    } else {
      const r = xaAirRtEmit1("pa_", "ptr", "l.ptr.add", [ptr, idx], st);
      return cons(
        cons(head(head(r)), [sym("imm-i"), off]),
        xaAirRtStSetPcache(tail(r), cons(cons(key, head(head(r))), pc))
      );
    }
  }
}

/**
 * Checked multi-width little-endian load for typed Alien-S `load-u16`/`load-u32`/`field-get`.
 * Validates `off >= 0` and `off + w <= 65544`, checks base idx against `off + w` before adding `off`,
 * and zero-extends sub-64-bit loads.
 */
export function xaAirRtSLoadW(w: unknown, off: unknown, mode: unknown, ptr: unknown, len_2: unknown, idx: unknown, st: unknown): unknown {
  const okOff = (
    (numberp(off) && (off >= 0n) && ((off + w) <= 65544n))
      ? true
      : (() => { throw new Error(("xa-air-rt: invalid Alien-S field offset " + al_str(off))); })()
  );
  const specs = xaAirRtSIdxSpecs(mode, len_2, idx, (off + w));
  const st1 = ((specs === null) ? st : xaAirRtSGuarded(specs, st));
  const ad = xaAirRtSAddr(ptr, idx, off, st1);
  const mty = xaAirRtSWidthTy(w);
  const ld = xaAirRtEmit1("ld_", mty, "l.load", [[sym("imm-type"), mty], head(head(ad)), tail(head(ad))], tail(ad));
  if ((w === 8n)) {
    return ld;
  } else {
    return xaAirRtEmit1("cv_", "i64", "l.zext", [[sym("imm-type"), "i64"], head(head(ld))], tail(ld));
  }
}

/** True when a stored operand is an integer literal already inside the unsigned width range `0..vmax`. */
export function xaAirRtSImmFitsP(val: unknown, vmax: unknown): unknown {
  return (
    al_eq(xaAirVOpTag(val), sym("imm-i"))
      ? (() => {
        const k = xaAirVOpArg1(val);
        return (numberp(k) && (al_bool((!f64p(k))) && (al_bool((k >= 0n)) && al_bool((k <= vmax)))));
      })()
      : null
  );
}

/**
 * Checked multi-width little-endian store for typed Alien-S `put-u16!`/`put-u32!`/`put-u64!`/`field-put!`.
 * Validates `off >= 0` and `off + w <= 65544`, checks base idx against `off + w` and unsigned value range before
 * storing; an in-range literal needs no value guard.
 */
export function xaAirRtSPutW(w: unknown, off: unknown, mode: unknown, ptr: unknown, len_2: unknown, idx: unknown, val: unknown, st: unknown): unknown {
  const okOff = (
    (numberp(off) && (off >= 0n) && ((off + w) <= 65544n))
      ? true
      : (() => { throw new Error(("xa-air-rt: invalid Alien-S field offset " + al_str(off))); })()
  );
  const ispecs = xaAirRtSIdxSpecs(mode, len_2, idx, (off + w));
  const vmax = ((w === 1n) ? 255n : ((w === 2n) ? 65535n : ((w === 4n) ? 4294967295n : -1n)));
  const litP = ((vmax >= 0n) ? xaAirRtSImmFitsP(val, vmax) : null);
  const specs = (
    ((vmax >= 0n) && (!al_truthy(litP)))
      ? xaAppendFast(ispecs, [["l.ugt", val, [sym("imm-i"), vmax]]])
      : ispecs
  );
  const st1 = ((specs === null) ? st : xaAirRtSGuarded(specs, st));
  const ad = xaAirRtSAddr(ptr, idx, off, st1);
  const mty = xaAirRtSWidthTy(w);
  if ((w === 8n)) {
    return xaAirRtEmit0("l.store", [[sym("imm-type"), mty], head(head(ad)), tail(head(ad)), val], tail(ad));
  } else {
    const tval = xaAirRtEmit1("cv_", mty, "l.trunc", [[sym("imm-type"), mty], val], tail(ad));
    return xaAirRtEmit0("l.store", [[sym("imm-type"), mty], head(head(ad)), tail(head(ad)), head(head(tval))], tail(tval));
  }
}

/**
 * Checks both the mapping base and the byte offset for natural alignment, then bounds under `mode`.
 * Combining the low bits with OR prevents a misaligned base and offset cancelling each other; an aligned immediate
 * offset only needs to test `base & mask`. 1-byte MMIO needs no alignment check.
 */
export function xaAirRtSMmioChecked(w: unknown, mode: unknown, len_2: unknown, base: unknown, idx: unknown, val: unknown, st: unknown): unknown {
  const mask = ((w === 1n) ? 0n : ((w === 2n) ? 1n : ((w === 4n) ? 3n : ((w === 8n) ? 7n : (() => { throw new Error("xa-air-rt: invalid MMIO width"); })()))));
  const nativeP = (
    al_truthy(xaAirRtInListP("wasm32", xaAirRtTargetChain(xaAirRtStTarget(st))))
      ? (() => { throw new Error("Alien-S: MMIO is not supported on wasm32"); })()
      : true
  );
  const vmax = ((w === 1n) ? 255n : ((w === 2n) ? 65535n : ((w === 4n) ? 4294967295n : -1n)));
  const bchecks = xaAirRtSIdxSpecs(mode, len_2, idx, w);
  const vchecks = (
    (al_truthy(val) && (vmax >= 0n) && (!(al_truthy(xaAirRtSImmFitsP(val, vmax)))))
      ? xaAppendFast(bchecks, [["l.ugt", val, [sym("imm-i"), vmax]]])
      : bchecks
  );
  if ((mask === 0n)) {
    if ((vchecks === null)) {
      return st;
    } else {
      return xaAirRtSGuarded(vchecks, st);
    }
  } else {
    const idxAl = (al_eq(xaAirVOpTag(idx), sym("imm-i")) && al_bool((al_mod(xaAirVOpArg1(idx), w) === 0n)));
    const low = (
      al_truthy(idxAl)
        ? xaAirRtEmit1("ma_", "i64", "l.and", [base, [sym("imm-i"), mask]], st)
        : (() => {
          const bits = xaAirRtEmit1("mo_", "i64", "l.or", [base, idx], st);
          return xaAirRtEmit1("ma_", "i64", "l.and", [head(head(bits)), [sym("imm-i"), mask]], tail(bits));
        })()
    );
    return xaAirRtSGuarded(cons(["l.ne", head(head(low)), [sym("imm-i"), 0n]], vchecks), tail(low));
  }
}

/** Verifies target architecture compatibility for an `l.isa` intrinsic and returns its attribute list. */
// local
function xaAirRtIsaAttrs(kind: unknown, sysreg: unknown, st: unknown): unknown {
  const info = xaAirIsaInfo(kind);
  const _ok = (
    (info === null)
      ? (() => { throw new Error(("xa-air-rt: unknown ISA intrinsic " + kind)); })()
      : true
  );
  const arch = nth(0n, info);
  const chain = xaAirRtTargetChain(xaAirRtStTarget(st));
  const _tgt = (al_equal(arch, "x64") ? (
    al_truthy(xaAirRtInListP("x86-64", chain))
      ? true
      : (() => { throw new Error(("Alien-S: x86-64 ISA intrinsic " + kind + " is not supported on this target")); })()
  ) : (al_equal(arch, "a64") ? (
    al_truthy(xaAirRtInListP("aarch64", chain))
      ? true
      : (() => { throw new Error(("Alien-S: AArch64 ISA intrinsic " + kind + " is not supported on this target")); })()
  ) : (() => { throw new Error(("Alien-S: unsupported ISA arch for " + kind)); })()));
  if ((sysreg === null)) {
    return [["isa", kind]];
  } else {
    return [["isa", kind], ["sysreg", sysreg]];
  }
}

/** Issues a single volatile register read after validation; u32 is zero-extended to the leaf ABI. */
export function xaAirRtSMmioLoad(extra: unknown, vals: unknown, st: unknown): unknown {
  const w = (pairp(extra) ? head(extra) : extra);
  const mode = (pairp(extra) ? xaAirRtKwStr(tail(extra)) : "both");
  const ptr = head(nth(0n, vals));
  const idx = head(nth(3n, vals));
  const st1 = xaAirRtSMmioChecked(w, mode, head(nth(1n, vals)), head(nth(2n, vals)), idx, null, st);
  const ty = xaAirRtSWidthTy(w);
  const ld = xaAirRtEmit1("mv_", ty, "l.load.vol", [[sym("imm-type"), ty], ptr, idx], st1);
  if ((w === 8n)) {
    return ld;
  } else {
    return xaAirRtEmit1("cv_", "i64", "l.zext", [[sym("imm-type"), "i64"], head(head(ld))], tail(ld));
  }
}

/** Issues a single volatile register write (never a read/modify/write) after validation. */
export function xaAirRtSMmioPut(extra: unknown, vals: unknown, st: unknown): unknown {
  const w = (pairp(extra) ? head(extra) : extra);
  const mode = (pairp(extra) ? xaAirRtKwStr(tail(extra)) : "both");
  const ptr = head(nth(0n, vals));
  const idx = head(nth(3n, vals));
  const val = head(nth(4n, vals));
  const st1 = xaAirRtSMmioChecked(w, mode, head(nth(1n, vals)), head(nth(2n, vals)), idx, val, st);
  const ty = xaAirRtSWidthTy(w);
  const v = (
    (w === 8n)
      ? cons(val, st1)
      : (() => {
        const tr = xaAirRtEmit1("cv_", ty, "l.trunc", [[sym("imm-type"), ty], val], st1);
        return cons(head(head(tr)), tail(tr));
      })()
  );
  return xaAirRtEmit0("l.store.vol", [[sym("imm-type"), ty], ptr, idx, head(v)], tail(v));
}

/** Checks 8-byte alignment (unless already proven) and bounds for a 64-bit atomic slice operation. */
export function xaAirRtSAtomicChecked(extra: unknown, len_2: unknown, base: unknown, idx: unknown, st: unknown): unknown {
  const alP = head(extra);
  const mode = xaAirRtKwStr(tail(extra));
  const _chk = (
    al_truthy(xaAirRtInListP("wasm32", xaAirRtTargetChain(xaAirRtStTarget(st))))
      ? (() => { throw new Error("Alien-S: atomic slice ops are not supported on wasm32"); })()
      : true
  );
  const bchecks = xaAirRtSIdxSpecs(mode, len_2, idx, 8n);
  if (al_truthy(alP)) {
    if ((bchecks === null)) {
      return st;
    } else {
      return xaAirRtSGuarded(bchecks, st);
    }
  } else {
    const idxAl = (al_eq(xaAirVOpTag(idx), sym("imm-i")) && al_bool((al_mod(xaAirVOpArg1(idx), 8n) === 0n)));
    const low = (
      al_truthy(idxAl)
        ? xaAirRtEmit1("aa_", "i64", "l.and", [base, [sym("imm-i"), 7n]], st)
        : (() => {
          const bits = xaAirRtEmit1("ao_", "i64", "l.or", [base, idx], st);
          return xaAirRtEmit1("aa_", "i64", "l.and", [head(head(bits)), [sym("imm-i"), 7n]], tail(bits));
        })()
    );
    return xaAirRtSGuarded(cons(["l.ne", head(head(low)), [sym("imm-i"), 0n]], bchecks), tail(low));
  }
}

/**
 * `((base . off) . st)` for a checked atomic: a literal 8-aligned index stays a `[ptr + imm]` operand, any other
 * index becomes `ptr + idx` with offset 0, so the AIR verifier's atomic alignment rule never sees a misaligned
 * immediate (a literal one the guard always traps, or a local the AIR-L optimizer later folds to a constant).
 */
export function xaAirRtSAtomicAddr(ptr: unknown, idx: unknown, st: unknown): unknown {
  if ((al_eq(xaAirVOpTag(idx), sym("imm-i")) && (al_mod(xaAirVOpArg1(idx), 8n) === 0n))) {
    return cons(cons(ptr, idx), st);
  } else {
    const r = xaAirRtEmit1("pa_", "ptr", "l.ptr.add", [ptr, idx], st);
    return cons(cons(head(head(r)), [sym("imm-i"), 0n]), tail(r));
  }
}

/** Issues a checked 64-bit acquire atomic load from a byte slice. */
export function xaAirRtSAtomicLoad(extra: unknown, vals: unknown, st: unknown): unknown {
  const idx = head(nth(3n, vals));
  const st1 = xaAirRtSAtomicChecked(extra, head(nth(1n, vals)), head(nth(2n, vals)), idx, st);
  const ad = xaAirRtSAtomicAddr(head(nth(0n, vals)), idx, st1);
  return xaAirRtEmit1Attrs("la_", "i64", "l.load.acq", [[sym("imm-type"), "i64"], head(head(ad)), tail(head(ad))], [["ord", "acq"]], tail(ad));
}

/** Issues a checked 64-bit release atomic store to a mutable byte slice. */
export function xaAirRtSAtomicStore(extra: unknown, vals: unknown, st: unknown): unknown {
  const idx = head(nth(3n, vals));
  const val = head(nth(4n, vals));
  const st1 = xaAirRtSAtomicChecked(extra, head(nth(1n, vals)), head(nth(2n, vals)), idx, st);
  const ad = xaAirRtSAtomicAddr(head(nth(0n, vals)), idx, st1);
  return xaAirRtEmit0Attrs("l.store.rel", [[sym("imm-type"), "i64"], head(head(ad)), tail(head(ad)), val], [["ord", "rel"]], tail(ad));
}

/** Issues a checked 64-bit seq-cst compare-and-swap returning the previous 64-bit word. */
export function xaAirRtSAtomicCas(extra: unknown, vals: unknown, st: unknown): unknown {
  const idx = head(nth(3n, vals));
  const exp = head(nth(4n, vals));
  const des = head(nth(5n, vals));
  const st1 = xaAirRtSAtomicChecked(extra, head(nth(1n, vals)), head(nth(2n, vals)), idx, st);
  const ad = xaAirRtSAtomicAddr(head(nth(0n, vals)), idx, st1);
  return xaAirRtEmit1Attrs("ac_", "i64", "l.cas", [[sym("imm-type"), "i64"], head(head(ad)), tail(head(ad)), exp, des], [["ord", "sc"]], tail(ad));
}

/** Issues a checked 64-bit seq-cst atomic fetch-add returning the previous 64-bit word. */
export function xaAirRtSAtomicXadd(extra: unknown, vals: unknown, st: unknown): unknown {
  const idx = head(nth(3n, vals));
  const delta = head(nth(4n, vals));
  const st1 = xaAirRtSAtomicChecked(extra, head(nth(1n, vals)), head(nth(2n, vals)), idx, st);
  const ad = xaAirRtSAtomicAddr(head(nth(0n, vals)), idx, st1);
  return xaAirRtEmit1Attrs("ax_", "i64", "l.xadd", [[sym("imm-type"), "i64"], head(head(ad)), tail(head(ad)), delta], [["ord", "sc"]], tail(ad));
}

/** Emits a non-GC leaf call with read/write/trap/div effects, plus sync only for I/O-bearing callees. */
export function xaAirRtSCallLeaf(callee: unknown, vals: unknown, st: unknown): unknown {
  const ops = xaAirRtCollectOps(vals, null);
  return xaAirRtEmit1Attrs("sl_", "i64", "call.rt", cons([sym("imm-sym"), head(callee)], ops), [["nogc", true], ["eff", (al_truthy(tail(callee)) ? 227n : 99n)]], st);
}

/** Emits a volatile load after rejecting wasm32 targets. */
// local
function xaAirRtEmitLoadVol(mty: unknown, vals: unknown, st: unknown): unknown {
  const _chk = (
    al_truthy(xaAirRtInListP("wasm32", xaAirRtTargetChain(xaAirRtStTarget(st))))
      ? (() => { throw new Error("Alien-S: MMIO is not supported on wasm32"); })()
      : true
  );
  return xaAirRtEmit1("lv_", mty, "l.load.vol", [[sym("imm-type"), mty], head(nth(0n, vals)), head(nth(1n, vals))], st);
}

/** Emits the AIR instruction for a value-producing Alien-S v2 form once all argument expressions are lowered. */
export function xaAirRtFinishExprCall(kind: unknown, extra: unknown, vals: unknown, st: unknown): unknown {
  if (al_equal(kind, sym("unop"))) {
    return xaAirRtApplyUnop(extra, nth(0n, vals), st);
  } else if (al_equal(kind, sym("ty-unop"))) {
    const op = head(nth(0n, vals));
    const dty = extra;
    const airOp = head(extra);
    const mty = tail(extra);
    return xaAirRtEmit1("cv_", mty, airOp, [[sym("imm-type"), mty], op], st);
  } else if (al_equal(kind, sym("binop"))) {
    const a = head(nth(0n, vals));
    const b = head(nth(1n, vals));
    return xaAirRtEmit1("op_", nth(1n, extra), nth(0n, extra), [a, b], st);
  } else if (al_equal(kind, sym("fcmp"))) {
    return xaAirRtEmit1("fc_", "b1", "l.fcmp", [[sym("imm-sym"), extra], head(nth(0n, vals)), head(nth(1n, vals))], st);
  } else if (al_equal(kind, sym("rotr32"))) {
    const rty = (al_equal(tail(nth(0n, vals)), "i32") ? "i32" : "i64");
    return xaAirRtEmit1("rr_", rty, "l.rotr32", [head(nth(0n, vals)), head(nth(1n, vals))], st);
  } else if (al_equal(kind, sym("alloca"))) {
    return xaAirRtEmit1("al_", "ptr", "l.alloca", [head(nth(0n, vals))], st);
  } else if (al_equal(kind, sym("ptr+"))) {
    return xaAirRtEmit1("pa_", "ptr", "l.ptr.add", [head(nth(0n, vals)), head(nth(1n, vals))], st);
  } else if (al_equal(kind, sym("select"))) {
    return xaAirRtEmit1("sl_", tail(nth(1n, vals)), "l.select", [head(nth(0n, vals)), head(nth(1n, vals)), head(nth(2n, vals))], st);
  } else if (al_equal(kind, sym("fma"))) {
    return xaAirRtEmit1("fm_", extra, "l.fma", [head(nth(0n, vals)), head(nth(1n, vals)), head(nth(2n, vals))], st);
  } else if (al_equal(kind, sym("fmsub"))) {
    return xaAirRtEmit1("fms_", extra, "l.fmsub", [head(nth(0n, vals)), head(nth(1n, vals)), head(nth(2n, vals))], st);
  } else if (al_equal(kind, sym("f16"))) {
    return xaAirRtEmit1("hf_", tail(extra), head(extra), [head(nth(0n, vals))], st);
  } else if (al_equal(kind, sym("s-byte-at"))) {
    return xaAirRtSByteAt(extra, head(nth(0n, vals)), head(nth(1n, vals)), head(nth(2n, vals)), st);
  } else if (al_equal(kind, sym("s-load-u64"))) {
    return xaAirRtSLoadU64(extra, head(nth(0n, vals)), head(nth(1n, vals)), head(nth(2n, vals)), st);
  } else if (al_equal(kind, sym("s-load-w"))) {
    return xaAirRtSLoadW(nth(0n, extra), nth(1n, extra), nth(2n, extra), head(nth(0n, vals)), head(nth(1n, vals)), head(nth(2n, vals)), st);
  } else if (al_equal(kind, sym("s-mmio-load"))) {
    return xaAirRtSMmioLoad(extra, vals, st);
  } else if (al_equal(kind, sym("s-atomic-load"))) {
    return xaAirRtSAtomicLoad(extra, vals, st);
  } else if (al_equal(kind, sym("s-atomic-cas"))) {
    return xaAirRtSAtomicCas(extra, vals, st);
  } else if (al_equal(kind, sym("s-atomic-xadd"))) {
    return xaAirRtSAtomicXadd(extra, vals, st);
  } else if (al_equal(kind, sym("s-call-leaf"))) {
    return xaAirRtSCallLeaf(extra, vals, st);
  } else if (al_equal(kind, sym("load"))) {
    return xaAirRtEmit1("ld_", extra, "l.load", [[sym("imm-type"), extra], head(nth(0n, vals)), head(nth(1n, vals))], st);
  } else if (al_equal(kind, sym("load-acq"))) {
    return xaAirRtEmit1Attrs("la_", extra, "l.load.acq", [[sym("imm-type"), extra], head(nth(0n, vals)), head(nth(1n, vals))], [["ord", "acq"]], st);
  } else if (al_equal(kind, sym("load-vol"))) {
    return xaAirRtEmitLoadVol(extra, vals, st);
  } else if (al_equal(kind, sym("isa-expr"))) {
    return xaAirRtEmit1Attrs("is_", "i64", "l.isa", xaAirRtCollectOps(vals, null), extra, st);
  } else if (al_equal(kind, sym("xadd"))) {
    return xaAirRtEmit1Attrs("xa_", extra, "l.xadd", [[sym("imm-type"), extra], head(nth(0n, vals)), head(nth(1n, vals)), head(nth(2n, vals))], [["ord", "sc"]], st);
  } else if (al_equal(kind, sym("xchg"))) {
    return xaAirRtEmit1Attrs("xx_", extra, "l.xchg", [[sym("imm-type"), extra], head(nth(0n, vals)), head(nth(1n, vals)), head(nth(2n, vals))], [["ord", "sc"]], st);
  } else if (al_equal(kind, sym("loadx"))) {
    const mty = nth(0n, extra);
    const sc = nth(1n, extra);
    const disp = nth(2n, extra);
    return xaAirRtEmit1("lx_", mty, "l.loadx", [
      [sym("imm-type"), mty],
      head(nth(0n, vals)),
      head(nth(1n, vals)),
      [sym("imm-i"), sc],
      [sym("imm-i"), disp]
    ], st);
  } else if (al_equal(kind, sym("call-expr"))) {
    const fnm = extra;
    const h = xaSbGet(fnm, xaAirRtStSigs(st));
    const rets = ((h === null) ? null : tail(h));
    const rty = (
      pairp(rets)
        ? head(rets)
        : (() => { throw new Error(("xa-air-rt: void/unknown call in expr: " + fnm)); })()
    );
    const ops = xaAirRtCollectOps(vals, null);
    if (al_truthy(xaAirRtNogcExtP(fnm))) {
      return xaAirRtEmit1Attrs("cr_", rty, "call.rt", cons([sym("imm-sym"), fnm], ops), [["nogc", true], ["eff", 3n]], st);
    } else {
      return xaAirRtEmit1("cr_", rty, "call", cons([sym("imm-sym"), fnm], ops), st);
    }
  } else if (al_equal(kind, sym("call-clo-expr"))) {
    const ops = xaAirRtCollectOps(vals, null);
    return xaAirRtEmit1("cc_", "val", "call.clo", ops, st);
  } else if (al_equal(kind, sym("call-rt-expr"))) {
    const fnm = extra;
    const h = xaSbGet(fnm, xaAirRtStSigs(st));
    const rets = ((h === null) ? ["val"] : tail(h));
    const rty = (pairp(rets) ? head(rets) : "val");
    const ops = xaAirRtCollectOps(vals, null);
    return xaAirRtEmit1("rt_", rty, "call.rt", cons([sym("imm-sym"), fnm], ops), st);
  } else if (al_equal(kind, sym("call-ext-expr"))) {
    const csym = nth(0n, extra);
    const nfixed = nth(1n, extra);
    const rty = nth(2n, extra);
    const ops = xaAirRtCollectOps(vals, null);
    return xaAirRtEmit1("cx_", rty, "call.ext", cons([sym("imm-sym"), csym], cons([sym("imm-i"), nfixed], ops)), st);
  } else if (al_equal(kind, sym("call-ext-raw-expr"))) {
    const csym = nth(0n, extra);
    const nfixed = nth(1n, extra);
    const rty = nth(2n, extra);
    const ops = xaAirRtCollectOps(vals, null);
    return xaAirRtEmit1("cr_", rty, "call.ext.raw", cons([sym("imm-sym"), csym], cons([sym("imm-i"), nfixed], ops)), st);
  } else if (al_equal(kind, sym("sys-expr"))) {
    const ops = xaAirRtCollectOps(vals, null);
    if (al_truthy(xaAirRtTargetPalSysP(xaAirRtStTarget(st)))) {
      return xaAirRtEmit1("sy_", "i64", "call", cons([sym("imm-sym"), xaAirRtSysPalName(extra)], ops), st);
    } else {
      return xaAirRtEmit1("sy_", "i64", "l.sys", cons([sym("imm-sym"), extra], ops), st);
    }
  } else if (al_equal(kind, sym("vload"))) {
    return xaAirRtEmit1("vl_", extra, "v.load", [[sym("imm-type"), extra], head(nth(0n, vals)), head(nth(1n, vals))], st);
  } else if (al_equal(kind, sym("vbin"))) {
    return xaAirRtEmit1("vb_", tail(nth(0n, vals)), extra, [head(nth(0n, vals)), head(nth(1n, vals))], st);
  } else if (al_equal(kind, sym("vfma"))) {
    return xaAirRtEmit1("vf_", tail(nth(2n, vals)), "v.fma", [head(nth(0n, vals)), head(nth(1n, vals)), head(nth(2n, vals))], st);
  } else if (al_equal(kind, sym("vbcast"))) {
    return xaAirRtEmit1("vc_", extra, "v.broadcast", [[sym("imm-type"), extra], head(nth(0n, vals))], st);
  } else if (al_equal(kind, sym("vmask"))) {
    return xaAirRtEmit1("vm_", "i64", "v.movemask", [[sym("imm-type"), tail(nth(0n, vals))], head(nth(0n, vals))], st);
  } else if (al_equal(kind, sym("vred"))) {
    const vty = tail(nth(0n, vals));
    if ((!al_truthy(xaAirVVecTypeP(vty)))) {
      throw new Error("xa-air-rt: vred expects a (vec ELEM LANES) operand");
    } else if ((al_truthy(xaAirVFloatTypeP(nth(1n, vty))) &&
      (al_equal(extra, "and") || al_equal(extra, "or") || al_equal(extra, "xor")))) {
      throw new Error("xa-air-rt: vred and/or/xor needs integer lanes");
    } else {
      return xaAirRtEmit1("vr_", nth(1n, vty), "v.reduce", [[sym("imm-sym"), extra], [sym("imm-type"), vty], head(nth(0n, vals))], st);
    }
  } else if (al_equal(kind, sym("vwiden"))) {
    return xaAirRtEmit1("vw_", extra, "v.widen", [[sym("imm-type"), extra], head(nth(0n, vals))], st);
  } else if (al_equal(kind, sym("vget"))) {
    return xaAirRtEmit1("vg_", head(extra), "v.extract", [[sym("imm-type"), head(extra)], head(nth(0n, vals)), [sym("imm-i"), tail(extra)]], st);
  } else {
    throw new Error("xa-air-rt: unknown expr call kind");
  }
}

/** Strips type tags from evaluated (operand . type) pairs to produce a flat AIR argument operand list. */
export function xaAirRtCollectOps(vals: unknown, acc: unknown): unknown {
  if ((vals === null)) {
    return reverse(acc);
  } else {
    return xaAirRtCollectOps(tail(vals), cons(head(head(vals)), acc));
  }
}

/** Emits the AIR instruction or block terminator for a statement form once all argument expressions are lowered. */
export function xaAirRtFinishStmtCall(kind: unknown, extra: unknown, vals: unknown, st: unknown): unknown {
  if (al_equal(kind, sym("s-byte-put"))) {
    return xaAirRtSBytePut(extra, head(nth(0n, vals)), head(nth(1n, vals)), head(nth(2n, vals)), head(nth(3n, vals)), st);
  } else if (al_equal(kind, sym("s-put-w"))) {
    return xaAirRtSPutW(nth(0n, extra), nth(1n, extra), nth(2n, extra), head(nth(0n, vals)), head(nth(1n, vals)), head(nth(2n, vals)), head(nth(3n, vals)), st);
  } else if (al_equal(kind, sym("s-mmio-put"))) {
    return xaAirRtSMmioPut(extra, vals, st);
  } else if (al_equal(kind, sym("s-atomic-store"))) {
    return xaAirRtSAtomicStore(extra, vals, st);
  } else if (al_equal(kind, sym("s-atomic-cas-void"))) {
    return tail(xaAirRtSAtomicCas(extra, vals, st));
  } else if (al_equal(kind, sym("s-atomic-xadd-void"))) {
    return tail(xaAirRtSAtomicXadd(extra, vals, st));
  } else if (al_equal(kind, sym("store"))) {
    return xaAirRtEmit0("l.store", [[sym("imm-type"), extra], head(nth(0n, vals)), head(nth(1n, vals)), head(nth(2n, vals))], st);
  } else if (al_equal(kind, sym("store-rel"))) {
    return xaAirRtEmit0Attrs("l.store.rel", [[sym("imm-type"), extra], head(nth(0n, vals)), head(nth(1n, vals)), head(nth(2n, vals))], [["ord", "rel"]], st);
  } else if (al_equal(kind, sym("xadd-void"))) {
    return tail(xaAirRtEmit1Attrs("xa_", extra, "l.xadd", [[sym("imm-type"), extra], head(nth(0n, vals)), head(nth(1n, vals)), head(nth(2n, vals))], [["ord", "sc"]], st));
  } else if (al_equal(kind, sym("xchg-void"))) {
    return tail(xaAirRtEmit1Attrs("xx_", extra, "l.xchg", [[sym("imm-type"), extra], head(nth(0n, vals)), head(nth(1n, vals)), head(nth(2n, vals))], [["ord", "sc"]], st));
  } else if (al_equal(kind, sym("storex"))) {
    const mty = nth(0n, extra);
    const sc = nth(1n, extra);
    const disp = nth(2n, extra);
    return xaAirRtEmit0("l.storex", [
      [sym("imm-type"), mty],
      head(nth(0n, vals)),
      head(nth(1n, vals)),
      [sym("imm-i"), sc],
      [sym("imm-i"), disp],
      head(nth(2n, vals))
    ], st);
  } else if (al_equal(kind, sym("tc-store"))) {
    const sname = extra;
    const sty = xaAirRtTcSlotTy(sname);
    const ops = xaAirRtCollectOps(vals, null);
    return xaAirRtEmit0("l.tc.store", cons([sym("imm-type"), sty], cons([sym("imm-sym"), sname], ops)), st);
  } else if (al_equal(kind, sym("hp-set"))) {
    return xaAirRtEmit0("l.hp.set", [head(nth(0n, vals))], st);
  } else if (al_equal(kind, sym("hl-set"))) {
    return xaAirRtEmit0("l.hl.set", [head(nth(0n, vals))], st);
  } else if (al_equal(kind, sym("memcpy"))) {
    return xaAirRtEmit0("l.memcpy", xaAirRtCollectOps(vals, null), st);
  } else if (al_equal(kind, sym("memset"))) {
    return xaAirRtEmit0("l.memset", xaAirRtCollectOps(vals, null), st);
  } else if (al_equal(kind, sym("icache-flush"))) {
    return xaAirRtEmit0("l.icache.flush", xaAirRtCollectOps(vals, null), st);
  } else if (al_equal(kind, sym("isa-void"))) {
    return xaAirRtEmit0Attrs("l.isa", xaAirRtCollectOps(vals, null), extra, st);
  } else if (al_equal(kind, sym("let-mv"))) {
    const bs = nth(0n, extra);
    const aop = nth(1n, extra);
    const mty = nth(2n, extra);
    const attrs = nth(3n, extra);
    const ops0 = xaAirRtCollectOps(vals, null);
    const ops = ((mty === null) ? ops0 : cons([sym("imm-type"), mty], ops0));
    const mr = xaAirRtFreshMvDsts(bs, "mv_", st, null, null);
    const dsts = nth(0n, mr);
    const vars = nth(1n, mr);
    const st1 = xaAirRtPushInst(xaAirMkInst(dsts, aop, ops, null, null, attrs), nth(2n, mr));
    return xaAirRtBindListSlots(vars, st1);
  } else if (al_equal(kind, sym("let-mv-call"))) {
    const bs = nth(0n, extra);
    const fnm = nth(1n, extra);
    const ops = cons([sym("imm-sym"), fnm], xaAirRtCollectOps(vals, null));
    const mr = xaAirRtFreshMvDsts(bs, "mv_", st, null, null);
    const dsts = nth(0n, mr);
    const vars = nth(1n, mr);
    const st1 = xaAirRtPushInst(xaAirMkInst(dsts, "call", ops, null, null, null), nth(2n, mr));
    return xaAirRtBindListSlots(vars, st1);
  } else if (al_equal(kind, sym("let-mv-clo"))) {
    const bs = nth(0n, extra);
    const ops = xaAirRtCollectOps(vals, null);
    const mr = xaAirRtFreshMvDsts(bs, "mv_", st, null, null);
    const dsts = nth(0n, mr);
    const vars = nth(1n, mr);
    const st1 = xaAirRtPushInst(xaAirMkInst(dsts, "call.clo", ops, null, null, null), nth(2n, mr));
    return xaAirRtBindListSlots(vars, st1);
  } else if (al_equal(kind, sym("sys-void"))) {
    const ops = xaAirRtCollectOps(vals, null);
    if (al_truthy(xaAirRtTargetPalSysP(xaAirRtStTarget(st)))) {
      const pnm = xaAirRtSysPalName(extra);
      const h = xaSbGet(pnm, xaAirRtStSigs(st));
      const rets = ((h === null) ? null : tail(h));
      if (pairp(rets)) {
        return tail(xaAirRtEmit1("sv_", head(rets), "call", cons([sym("imm-sym"), pnm], ops), st));
      } else {
        return xaAirRtEmit0("call", cons([sym("imm-sym"), pnm], ops), st);
      }
    } else {
      return tail(xaAirRtEmit1("sv_", "i64", "l.sys", cons([sym("imm-sym"), extra], ops), st));
    }
  } else if (al_equal(kind, sym("call-ext-void"))) {
    const csym = nth(0n, extra);
    const nfixed = nth(1n, extra);
    const ops = xaAirRtCollectOps(vals, null);
    return xaAirRtEmit0("call.ext", cons([sym("imm-sym"), csym], cons([sym("imm-i"), nfixed], ops)), st);
  } else if (al_equal(kind, sym("call-ext-raw-void"))) {
    const csym = nth(0n, extra);
    const nfixed = nth(1n, extra);
    const ops = xaAirRtCollectOps(vals, null);
    return xaAirRtEmit0("call.ext.raw", cons([sym("imm-sym"), csym], cons([sym("imm-i"), nfixed], ops)), st);
  } else if (al_equal(kind, sym("call-void"))) {
    const fnm = extra;
    const h = xaSbGet(fnm, xaAirRtStSigs(st));
    const rets = ((h === null) ? null : tail(h));
    const ops = xaAirRtCollectOps(vals, null);
    if (al_truthy(xaAirRtNogcExtP(fnm))) {
      return xaAirRtEmit0Attrs("call.rt", cons([sym("imm-sym"), fnm], ops), [["nogc", true], ["eff", 3n]], st);
    } else if (pairp(rets)) {
      return tail(xaAirRtEmit1("cv_", head(rets), "call", cons([sym("imm-sym"), fnm], ops), st));
    } else {
      return xaAirRtEmit0("call", cons([sym("imm-sym"), fnm], ops), st);
    }
  } else if (al_equal(kind, sym("call-clo-void"))) {
    const ops = xaAirRtCollectOps(vals, null);
    return tail(xaAirRtEmit1("cv_", "val", "call.clo", ops, st));
  } else if (al_equal(kind, sym("ret"))) {
    return xaAirRtCloseBlk(xaAirMkTerm("ret", xaAirRtCollectOps(vals, null), null, null), st);
  } else if (al_equal(kind, sym("tailcall"))) {
    const ops = xaAirRtCollectOps(vals, null);
    if (al_truthy(xaAirRtNogcExtP(extra))) {
      return xaAirRtCloseBlk(xaAirMkTerm("tailcall.rt", cons([sym("imm-sym"), extra], ops), null, [["nogc", true], ["eff", 3n]]), st);
    } else {
      return xaAirRtCloseBlk(xaAirMkTerm("tailcall", cons([sym("imm-sym"), extra], ops), null, null), st);
    }
  } else if (al_equal(kind, sym("tailcall-clo"))) {
    return xaAirRtCloseBlk(xaAirMkTerm("tailcall.clo", xaAirRtCollectOps(vals, null), null, null), st);
  } else if (al_equal(kind, sym("vstore"))) {
    return xaAirRtEmit0("v.store", [[sym("imm-type"), extra], head(nth(0n, vals)), head(nth(1n, vals)), head(nth(2n, vals))], st);
  } else {
    throw new Error("xa-air-rt: unknown stmt call kind");
  }
}

/** Tail-recursive CPS trampoline dispatching statement, expression, value-continuation, and unit-continuation steps. */
export function xaAirRtStep(task: unknown, kstk: unknown, st: unknown): unknown {
  const tag = head(task);
  if (al_eq(tag, sym("unit"))) {
    return xaAirRtApplyKUnit(kstk, st);
  } else if (al_eq(tag, sym("val"))) {
    return xaAirRtApplyKVal(nth(1n, task), kstk, st);
  } else if (al_eq(tag, sym("expr"))) {
    return xaAirRtStepExpr(nth(1n, task), kstk, st);
  } else if (al_eq(tag, sym("stmt"))) {
    if ((!al_truthy(xaAirRtStOpenP(st)))) {
      return xaAirRtApplyKUnit(kstk, st);
    } else {
      return xaAirRtStepStmt(nth(1n, task), kstk, st);
    }
  } else {
    throw new Error("xa-air-rt: invalid CPS task");
  }
}

/** Resumes unit-returning continuations for sequencing, lexical scope exit, statement if-joins, and while exits. */
export function xaAirRtApplyKUnit(kstk: unknown, st: unknown): unknown {
  if ((kstk === null)) {
    return st;
  } else {
    const k = head(kstk);
    const krem = tail(kstk);
    const kt = head(k);
    if (al_eq(kt, sym("k-seq"))) {
      const stmts = nth(1n, k);
      if (((stmts === null) || (!al_truthy(xaAirRtStOpenP(st))))) {
        return xaAirRtApplyKUnit(krem, st);
      } else {
        return xaAirRtStep([sym("stmt"), head(stmts)], cons([sym("k-seq"), tail(stmts)], krem), st);
      }
    } else if (al_eq(kt, sym("k-let-end"))) {
      const savedEnv = nth(1n, k);
      const savedAsids = nth(2n, k);
      return xaAirRtApplyKUnit(krem, xaAirRtStSetVars(st, xaAirRtStSid(st), savedEnv, xaAirRtStStys(st), xaAirRtStSvals(st), savedAsids));
    } else if (al_eq(kt, sym("k-if-then"))) {
      const elseS = nth(1n, k);
      const hasElse = nth(2n, k);
      const preSids = nth(3n, k);
      const preVals = nth(4n, k);
      const elseB = nth(6n, k);
      const thenOpen = xaAirRtStOpenP(st);
      const thenEndB = xaAirRtStBname(st);
      const thenEndVals = xaAirRtStSvals(st);
      if ((!al_truthy(hasElse))) {
        if ((!al_truthy(thenOpen))) {
          const st1 = xaAirRtStSetSvals(st, preVals);
          return xaAirRtApplyKUnit(krem, xaAirRtOpenBlk(elseB, null, null, st1));
        } else {
          const jr = xaAirRtFreshBlk("ifj_", st);
          const joinB = head(jr);
          const st1 = tail(jr);
          const diffSids = xaAirRtDiffSidsLoop(preSids, preVals, thenEndVals, null);
          const thenArgs = xaAirRtSidsOps(diffSids, thenEndVals, null);
          const falseArgs = xaAirRtSidsOps(diffSids, preVals, null);
          const st2 = xaAirRtCloseWithJump(joinB, thenArgs, st1);
          const st3 = xaAirRtOpenBlk(elseB, null, null, st2);
          const st4 = xaAirRtCloseWithJump(joinB, falseArgs, st3);
          const jpr = xaAirRtMkBlkParams(diffSids, "jp_", xaAirRtStStys(st4), st4, null, preVals);
          return xaAirRtApplyKUnit(krem, xaAirRtOpenBlk(joinB, nth(0n, jpr), null, xaAirRtStSetSvals(nth(2n, jpr), nth(1n, jpr))));
        }
      } else {
        const st0 = (al_truthy(thenOpen) ? xaAirRtCloseWithJump("__pending__", null, st) : st);
        const st1 = xaAirRtOpenBlk(elseB, null, null, xaAirRtStSetSvals(st0, preVals));
        return xaAirRtStep([sym("stmt"), elseS], cons([sym("k-if-else"), preSids, preVals, thenOpen, thenEndB, thenEndVals], krem), st1);
      }
    } else {
      return xaAirRtApplyKUnitJoin(kt, k, krem, st);
    }
  }
}

/** Resumes the if-join unit continuations of xa-air-rt-apply-k-unit: else-branch joins, cond-chain steps and if entries. */
// local
function xaAirRtApplyKUnitJoin(kt: unknown, k: unknown, krem: unknown, st: unknown): unknown {
  if (al_eq(kt, sym("k-if-else"))) {
    const preSids = nth(1n, k);
    const preVals = nth(2n, k);
    const thenOpen = nth(3n, k);
    const thenEndB = nth(4n, k);
    const thenEndVals = nth(5n, k);
    const elseOpen = xaAirRtStOpenP(st);
    const elseEndB = xaAirRtStBname(st);
    const elseEndVals = xaAirRtStSvals(st);
    if (((!al_truthy(thenOpen)) && (!al_truthy(elseOpen)))) {
      return xaAirRtApplyKUnit(krem, st);
    } else if ((al_truthy(thenOpen) && (!al_truthy(elseOpen)))) {
      const jr = xaAirRtFreshBlk("ifj_", st);
      const joinB = head(jr);
      const st1 = tail(jr);
      const nfblks = xaAirRtPatchLastJump(xaAirRtStFblks(st1), thenEndB, joinB, null);
      const st2 = xaAirRtStSetBlk(st1, null, null, null, null, null, nfblks);
      const st3 = xaAirRtStSetSvals(st2, thenEndVals);
      return xaAirRtApplyKUnit(krem, xaAirRtOpenBlk(joinB, null, null, st3));
    } else if (((!al_truthy(thenOpen)) && al_truthy(elseOpen))) {
      const jr = xaAirRtFreshBlk("ifj_", st);
      const joinB = head(jr);
      const st1 = tail(jr);
      const st2 = xaAirRtCloseWithJump(joinB, null, st1);
      const st3 = xaAirRtStSetSvals(st2, elseEndVals);
      return xaAirRtApplyKUnit(krem, xaAirRtOpenBlk(joinB, null, null, st3));
    } else {
      const jr = xaAirRtFreshBlk("ifj_", st);
      const joinB = head(jr);
      const st1 = tail(jr);
      const diffSids = xaAirRtDiffSidsLoop(preSids, thenEndVals, elseEndVals, null);
      const thenArgs = xaAirRtSidsOps(diffSids, thenEndVals, null);
      const elseArgs = xaAirRtSidsOps(diffSids, elseEndVals, null);
      const st2 = xaAirRtCloseWithJump(joinB, elseArgs, st1);
      const nfblks = xaAirRtPatchLastJump(xaAirRtStFblks(st2), thenEndB, joinB, thenArgs);
      const st3 = xaAirRtStSetBlk(st2, null, null, null, null, null, nfblks);
      const jpr = xaAirRtMkBlkParams(diffSids, "jp_", xaAirRtStStys(st3), st3, null, thenEndVals);
      return xaAirRtApplyKUnit(krem, xaAirRtOpenBlk(joinB, nth(0n, jpr), null, xaAirRtStSetSvals(nth(2n, jpr), nth(1n, jpr))));
    }
  } else if (al_eq(kt, sym("k-cond-next"))) {
    const midB = nth(1n, k);
    const restE = nth(2n, k);
    const tb = nth(3n, k);
    const targs = nth(4n, k);
    const fb = nth(5n, k);
    const fargs = nth(6n, k);
    return xaAirRtStepCond(restE, tb, targs, fb, fargs, krem, xaAirRtOpenBlk(midB, null, null, st));
  } else if (al_eq(kt, sym("k-if-enter"))) {
    const thenS = nth(1n, k);
    const elseS = nth(2n, k);
    const hasElse = nth(3n, k);
    const preSids = nth(4n, k);
    const preVals = nth(5n, k);
    const thenB = nth(6n, k);
    const elseB = nth(7n, k);
    return xaAirRtStep([sym("stmt"), thenS], cons([sym("k-if-then"), elseS, hasElse, preSids, preVals, thenB, elseB], krem), xaAirRtOpenBlk(thenB, null, null, st));
  } else if (al_eq(kt, sym("k-if-expr-enter"))) {
    const thenE = nth(1n, k);
    const elseE = nth(2n, k);
    const preSids = nth(3n, k);
    const preVals = nth(4n, k);
    const thenB = nth(5n, k);
    const elseB = nth(6n, k);
    return xaAirRtStep([sym("expr"), thenE], cons([sym("k-if-expr-then"), elseE, elseB, preSids, preVals], krem), xaAirRtOpenBlk(thenB, null, null, st));
  } else {
    return xaAirRtApplyKUnitLoop(kt, k, krem, st);
  }
}

/** Resumes the while-loop unit continuations of xa-air-rt-apply-k-unit (body entry and back-edge/exit); errors on any other kont. */
// local
function xaAirRtApplyKUnitLoop(kt: unknown, k: unknown, krem: unknown, st: unknown): unknown {
  if (al_eq(kt, sym("k-while-enter"))) {
    const hdrB = nth(1n, k);
    const bodyB = nth(2n, k);
    const afterB = nth(3n, k);
    const mutSids = nth(4n, k);
    const afterParams = nth(5n, k);
    const afterSvals = nth(6n, k);
    const savedLoops = nth(7n, k);
    const body = nth(8n, k);
    const hasBrk = nth(9n, k);
    const loopRec = [hdrB, afterB, mutSids];
    const st2 = xaAirRtOpenBlk(bodyB, null, null, xaAirRtStSetLoops(st, cons(loopRec, savedLoops)));
    return xaAirRtStep([sym("stmt"), cons(sym("progn"), body)], cons(
      [sym("k-while-body-end"), hdrB, afterB, mutSids, afterParams, afterSvals, savedLoops, hasBrk],
      krem
    ), st2);
  } else if (al_eq(kt, sym("k-while-body-end"))) {
    const hdrB = nth(1n, k);
    const afterB = nth(2n, k);
    const mutSids = nth(3n, k);
    const afterParams = nth(4n, k);
    const afterSvals = nth(5n, k);
    const savedLoops = nth(6n, k);
    const hasBrk = nth(7n, k);
    const st0 = xaAirRtStSetLoops(st, savedLoops);
    const st1 = (
      al_truthy(xaAirRtStOpenP(st0))
        ? xaAirRtCloseWithJump(hdrB, xaAirRtSidsOps(mutSids, xaAirRtStSvals(st0), null), st0)
        : st0
    );
    if (al_truthy(hasBrk)) {
      return xaAirRtApplyKUnit(krem, xaAirRtOpenBlk(afterB, afterParams, null, xaAirRtStSetSvals(st1, afterSvals)));
    } else {
      return xaAirRtApplyKUnit(krem, st1);
    }
  } else {
    throw new Error("xa-air-rt: unexpected unit kont");
  }
}

/** Resumes value-receiving continuations for argument evaluation, n-ary folds, short-circuit logic, set!, let, if, and while. */
export function xaAirRtApplyKVal(valPair: unknown, kstk: unknown, st: unknown): unknown {
  const k = head(kstk);
  const krem = tail(kstk);
  const kt = head(k);
  const op = head(valPair);
  const ty = tail(valPair);
  if (al_eq(kt, sym("k-args"))) {
    const fnKind = nth(1n, k);
    const extra = nth(2n, k);
    const remExprs = nth(3n, k);
    const accPairs = cons(valPair, nth(4n, k));
    const isStmt = nth(5n, k);
    if (pairp(remExprs)) {
      return xaAirRtStep([sym("expr"), head(remExprs)], cons([sym("k-args"), fnKind, extra, tail(remExprs), accPairs, isStmt], krem), st);
    } else {
      const vals = reverse(accPairs);
      if (al_truthy(isStmt)) {
        return xaAirRtApplyKUnit(krem, xaAirRtFinishStmtCall(fnKind, extra, vals, st));
      } else {
        const res = xaAirRtFinishExprCall(fnKind, extra, vals, st);
        return xaAirRtApplyKVal(head(res), krem, tail(res));
      }
    }
  } else if (al_eq(kt, sym("k-fold"))) {
    const airOp = nth(1n, k);
    const outTy = nth(2n, k);
    const remExprs = nth(3n, k);
    const prevPair = nth(4n, k);
    const res = (
      (prevPair === null)
        ? cons(valPair, st)
        : xaAirRtEmit1("fl_", outTy, airOp, [head(prevPair), op], st)
    );
    if (pairp(remExprs)) {
      return xaAirRtStep([sym("expr"), head(remExprs)], cons([sym("k-fold"), airOp, outTy, tail(remExprs), head(res)], krem), tail(res));
    } else {
      return xaAirRtApplyKVal(head(res), krem, tail(res));
    }
  } else if (al_eq(kt, sym("k-and-first"))) {
    const remExprs = nth(1n, k);
    if ((remExprs === null)) {
      return xaAirRtApplyKVal(valPair, krem, st);
    } else if (al_equal(ty, "b1")) {
      const brt = xaAirRtFreshBlk("andt_", st);
      const tb = head(brt);
      const brj = xaAirRtFreshBlk("andj_", tail(brt));
      const jb = head(brj);
      const __th_1 = brj;
      const __th_2 = tail(__th_1);
      const __th_3 = xaAirRtCloseBlk(xaAirMkTerm("br", [op, [sym("blk-ref"), tb, null], [sym("blk-ref"), jb, [op]]], null, null), __th_2);
      const __th_4 = xaAirRtOpenBlk(tb, null, null, __th_3);
      return xaAirRtStep([sym("expr"), head(remExprs)], cons([sym("k-logic-rest"), sym("and"), tail(remExprs), jb], krem), __th_4);
    } else {
      return xaAirRtStep([sym("expr"), head(remExprs)], cons([sym("k-fold"), "l.and", ty, tail(remExprs), valPair], krem), st);
    }
  } else {
    return xaAirRtApplyKValLogic(kt, k, krem, op, ty, valPair, st);
  }
}

/** Resumes the short-circuit or and logic-chain value continuations of xa-air-rt-apply-k-val, plus set! stores. */
// local
function xaAirRtApplyKValLogic(kt: unknown, k: unknown, krem: unknown, op: unknown, ty: unknown, valPair: unknown, st: unknown): unknown {
  if (al_eq(kt, sym("k-or-first"))) {
    const remExprs = nth(1n, k);
    if ((remExprs === null)) {
      return xaAirRtApplyKVal(valPair, krem, st);
    } else if (al_equal(ty, "b1")) {
      const brf = xaAirRtFreshBlk("orf_", st);
      const fb = head(brf);
      const brj = xaAirRtFreshBlk("orj_", tail(brf));
      const jb = head(brj);
      const __th_1 = brj;
      const __th_2 = tail(__th_1);
      const __th_3 = xaAirRtCloseBlk(xaAirMkTerm("br", [op, [sym("blk-ref"), jb, [op]], [sym("blk-ref"), fb, null]], null, null), __th_2);
      const __th_4 = xaAirRtOpenBlk(fb, null, null, __th_3);
      return xaAirRtStep([sym("expr"), head(remExprs)], cons([sym("k-logic-rest"), sym("or"), tail(remExprs), jb], krem), __th_4);
    } else {
      return xaAirRtStep([sym("expr"), head(remExprs)], cons([sym("k-fold"), "l.or", ty, tail(remExprs), valPair], krem), st);
    }
  } else if (al_eq(kt, sym("k-logic-rest"))) {
    const lkind = nth(1n, k);
    const remExprs = nth(2n, k);
    const jb = nth(3n, k);
    if ((remExprs === null)) {
      const vr = xaAirRtFreshVal("lg_", st);
      const vn = head(vr);
      const __th_1 = xaAirRtCloseWithJump(jb, [op], tail(vr));
      const __th_2 = xaAirRtOpenBlk(jb, [[vn, "b1", null]], null, __th_1);
      return xaAirRtApplyKVal(cons([sym("var"), vn], "b1"), krem, __th_2);
    } else {
      const brn = xaAirRtFreshBlk("lgn_", st);
      const nb = head(brn);
      const st1 = tail(brn);
      const tref = (al_eq(lkind, sym("and")) ? [sym("blk-ref"), nb, null] : [sym("blk-ref"), jb, [op]]);
      const fref = (al_eq(lkind, sym("and")) ? [sym("blk-ref"), jb, [op]] : [sym("blk-ref"), nb, null]);
      const __th_1 = st1;
      const __th_2 = xaAirRtCloseBlk(xaAirMkTerm("br", [op, tref, fref], null, null), __th_1);
      const __th_3 = xaAirRtOpenBlk(nb, null, null, __th_2);
      return xaAirRtStep([sym("expr"), head(remExprs)], cons([sym("k-logic-rest"), lkind, tail(remExprs), jb], krem), __th_3);
    }
  } else if (al_eq(kt, sym("k-set"))) {
    const nm = nth(1n, k);
    const h = xaSbGet(nm, xaAirRtStEnv(st));
    const sid = ((h === null) ? (() => { throw new Error(("xa-air-rt: set! unbound " + nm)); })() : tail(h));
    const st1 = xaAirRtStSetSvals(st, xaSbPut(sid, op, xaAirRtStSvals(st)));
    return xaAirRtApplyKUnit(krem, st1);
  } else {
    return xaAirRtApplyKValBind(kt, k, krem, op, ty, valPair, st);
  }
}

/**
 * Resumes the let-binding, branch-condition and if-expression value continuations of xa-air-rt-apply-k-val;
 * errors on any other kont.
 */
// local
function xaAirRtApplyKValBind(kt: unknown, k: unknown, krem: unknown, op: unknown, ty: unknown, valPair: unknown, st: unknown): unknown {
  if (al_eq(kt, sym("k-let-step"))) {
    const isSeq = nth(1n, k);
    const remBs = nth(2n, k);
    const doneBs = cons([nth(7n, k), nth(8n, k), op], nth(3n, k));
    const body = nth(4n, k);
    const savedEnv = nth(5n, k);
    const savedAsids = nth(6n, k);
    const st1 = (al_truthy(isSeq) ? xaAirRtBindSlot(nth(7n, k), nth(8n, k), op, st) : st);
    if (pairp(remBs)) {
      const nb = head(remBs);
      const nnm = xaAirIdentStr(nth(0n, nb));
      const nty = xaAirRtParseTy(nth(1n, nb));
      return xaAirRtStep([sym("expr"), nth(2n, nb)], cons([sym("k-let-step"), isSeq, tail(remBs), doneBs, body, savedEnv, savedAsids, nnm, nty], krem), st1);
    } else {
      const st2 = (al_truthy(isSeq) ? st1 : xaAirRtBindListSlots(reverse(doneBs), st1));
      return xaAirRtStep([sym("stmt"), cons(sym("progn"), body)], cons([sym("k-let-end"), savedEnv, savedAsids], krem), st2);
    }
  } else if (al_eq(kt, sym("k-br-cond"))) {
    const tb = nth(1n, k);
    const targs = nth(2n, k);
    const fb = nth(3n, k);
    const fargs = nth(4n, k);
    return xaAirRtApplyKUnit(krem, xaAirRtCloseBlk(xaAirMkTerm("br", [op, [sym("blk-ref"), tb, targs], [sym("blk-ref"), fb, fargs]], null, null), st));
  } else if (al_eq(kt, sym("k-if-expr-then"))) {
    const elseE = nth(1n, k);
    const elseB = nth(2n, k);
    const preSids = nth(3n, k);
    const preVals = nth(4n, k);
    const thenEndB = xaAirRtStBname(st);
    const thenEndVals = xaAirRtStSvals(st);
    const st0 = xaAirRtCloseWithJump("__pending__", null, st);
    const st1 = xaAirRtOpenBlk(elseB, null, null, xaAirRtStSetSvals(st0, preVals));
    return xaAirRtStep([sym("expr"), elseE], cons([sym("k-if-expr-else"), preSids, preVals, thenEndB, thenEndVals, valPair], krem), st1);
  } else if (al_eq(kt, sym("k-if-expr-else"))) {
    const preSids = nth(1n, k);
    const preVals = nth(2n, k);
    const thenEndB = nth(3n, k);
    const thenEndVals = nth(4n, k);
    const thenPair = nth(5n, k);
    const thenOp = head(thenPair);
    const rty = tail(thenPair);
    const jr = xaAirRtFreshBlk("iej_", st);
    const joinB = head(jr);
    const st1 = tail(jr);
    const diffSids = xaAirRtDiffSidsLoop(preSids, thenEndVals, xaAirRtStSvals(st1), null);
    const thenArgs = cons(thenOp, xaAirRtSidsOps(diffSids, thenEndVals, null));
    const elseArgs = cons(op, xaAirRtSidsOps(diffSids, xaAirRtStSvals(st1), null));
    const st2 = xaAirRtCloseWithJump(joinB, elseArgs, st1);
    const nfblks = xaAirRtPatchLastJump(xaAirRtStFblks(st2), thenEndB, joinB, thenArgs);
    const st3 = xaAirRtStSetBlk(st2, null, null, null, null, null, nfblks);
    const vr = xaAirRtFreshVal("ie_", st3);
    const rvn = head(vr);
    const jpr = xaAirRtMkBlkParams(diffSids, "jep_", xaAirRtStStys(tail(vr)), tail(vr), null, thenEndVals);
    const jparams = cons([rvn, rty, null], nth(0n, jpr));
    const st4 = xaAirRtOpenBlk(joinB, jparams, null, xaAirRtStSetSvals(nth(2n, jpr), nth(1n, jpr)));
    return xaAirRtApplyKVal(cons([sym("var"), rvn], rty), krem, st4);
  } else {
    throw new Error("xa-air-rt: unexpected val kont");
  }
}

/** Commits a batch of evaluated (name ty operand) bindings into the lexical environment (parallel let / let-mv). */
export function xaAirRtBindListSlots(items: unknown, st: unknown): unknown {
  if ((items === null)) {
    return st;
  } else {
    const it = head(items);
    return xaAirRtBindListSlots(tail(items), xaAirRtBindSlot(nth(0n, it), nth(1n, it), nth(2n, it), st));
  }
}

/** Evaluates an argument expression list left-to-right in CPS before finalizing a statement or expression call. */
export function xaAirRtEvalArgs(kind: unknown, extra: unknown, exprs: unknown, isStmt: unknown, kstk: unknown, st: unknown): unknown {
  if ((exprs === null)) {
    if (al_truthy(isStmt)) {
      return xaAirRtApplyKUnit(kstk, xaAirRtFinishStmtCall(kind, extra, null, st));
    } else {
      const res = xaAirRtFinishExprCall(kind, extra, null, st);
      return xaAirRtApplyKVal(head(res), kstk, tail(res));
    }
  } else {
    return xaAirRtStep([sym("expr"), head(exprs)], cons([sym("k-args"), kind, extra, tail(exprs), null, isStmt], kstk), st);
  }
}

/** Lowers one value-producing Alien-S v2 expression (literals, vars, TC/heap regs, ALU, loads, calls, if-expr) via CPS. */
export function xaAirRtStepExpr(form: unknown, kstk: unknown, st: unknown): unknown {
  if (f64p(form)) {
    return xaAirRtApplyKVal(cons([sym("imm-f"), f64ToStr(form)], "f64"), kstk, st);
  } else if (numberp(form)) {
    return xaAirRtApplyKVal(cons([sym("imm-i"), form], "i64"), kstk, st);
  } else if (symbolp(form)) {
    const nm = symbolToString(form);
    const res = xaAirRtEvalVar(nm, st);
    return xaAirRtApplyKVal(res, kstk, st);
  } else if (stringp(form)) {
    const res = xaAirRtEmit1("cs_", "val", "h.const", [[sym("imm-str"), form]], st);
    return xaAirRtApplyKVal(head(res), kstk, tail(res));
  } else if ((!(pairp(form) && al_truthy(xaAirProperListP(form))))) {
    throw new Error("xa-air-rt: invalid expr");
  } else {
    const hd = xaAirRtKwStr(head(form));
    if (al_equal(hd, "nil")) {
      const res = xaAirRtEmit1("cn_", "val", "h.const", [[sym("imm-nil")]], st);
      return xaAirRtApplyKVal(head(res), kstk, tail(res));
    } else if (al_equal(hd, "true")) {
      const res = xaAirRtEmit1("ct_", "val", "h.const", [[sym("imm-t")]], st);
      return xaAirRtApplyKVal(head(res), kstk, tail(res));
    } else if (al_equal(hd, "f")) {
      const fr = xaAirParseOperandF(nth(1n, form));
      if (al_truthy(xaAirErrP(fr))) {
        throw new Error(tail(fr));
      } else {
        return xaAirRtApplyKVal(cons(tail(fr), "f64"), kstk, st);
      }
    } else if (al_equal(hd, "arch-id")) {
      const aid = (al_truthy(xaAirRtInListP("aarch64", xaAirRtTargetChain(xaAirRtStTarget(st)))) ? 1n : 0n);
      return xaAirRtApplyKVal(cons([sym("imm-i"), aid], "i64"), kstk, st);
    } else if (al_equal(hd, "alloca")) {
      const sz = nth(1n, form);
      if ((numberp(sz) && (!f64p(sz)))) {
        return xaAirRtEvalArgs(sym("alloca"), null, [sz], null, kstk, st);
      } else {
        throw new Error("xa-air-rt: alloca size must be integer constant");
      }
    } else if (al_equal(hd, "sym")) {
      const sn = xaAirRtLblStr(nth(1n, form));
      const res = xaAirRtEmit1("cs_", "val", "h.const", [[sym("imm-sym"), sn]], st);
      return xaAirRtApplyKVal(head(res), kstk, tail(res));
    } else if (al_equal(hd, "data")) {
      const dn = xaAirRtLblStr(nth(1n, form));
      const res = xaAirRtEmit1("cd_", "val", "h.const", [[sym("imm-data"), dn]], st);
      return xaAirRtApplyKVal(head(res), kstk, tail(res));
    } else if (al_equal(hd, "hp-get")) {
      const res = xaAirRtEmit1("hp_", "i64", "l.hp.get", null, st);
      return xaAirRtApplyKVal(head(res), kstk, tail(res));
    } else if (al_equal(hd, "hl-get")) {
      const res = xaAirRtEmit1("hl_", "i64", "l.hl.get", null, st);
      return xaAirRtApplyKVal(head(res), kstk, tail(res));
    } else if (al_equal(hd, "fp-get")) {
      const res = xaAirRtEmit1("fp_", "i64", "l.fp.get", null, st);
      return xaAirRtApplyKVal(head(res), kstk, tail(res));
    } else if (al_equal(hd, "cycles")) {
      const res = xaAirRtEmit1("cy_", "i64", "l.cycles", null, st);
      return xaAirRtApplyKVal(head(res), kstk, tail(res));
    } else if (al_equal(hd, "clo-self")) {
      const res = xaAirRtEmit1("cs_", "val", "l.clo.self", null, st);
      return xaAirRtApplyKVal(head(res), kstk, tail(res));
    } else if (al_equal(hd, "sym-addr")) {
      const lbl = xaAirRtLblStr(nth(1n, form));
      const res = xaAirRtEmit1("sa_", "i64", "l.sym.addr", [[sym("imm-sym"), lbl]], st);
      return xaAirRtApplyKVal(head(res), kstk, tail(res));
    } else if (al_equal(hd, "tc-load")) {
      const sname = xaAirRtKwStr(nth(1n, form));
      const sty = xaAirRtTcSlotTy(sname);
      const res = xaAirRtEmit1("tc_", sty, "l.tc.load", [[sym("imm-type"), sty], [sym("imm-sym"), sname]], st);
      return xaAirRtApplyKVal(head(res), kstk, tail(res));
    } else {
      return xaAirRtStepExprAlu(hd, form, kstk, st);
    }
  }
}

/** Lowers the conversion, unary, ALU, comparison, select and fma expression ops of xa-air-rt-step-expr. */
// local
function xaAirRtStepExprAlu(hd: unknown, form: unknown, kstk: unknown, st: unknown): unknown {
  if ((al_equal(hd, "val->i64") ||
    al_equal(hd, "i64->val") ||
    al_equal(hd, "ptr->i64") ||
    al_equal(hd, "i64->ptr") ||
    al_equal(hd, "fix-word") ||
    al_equal(hd, "neg") ||
    al_equal(hd, "not") ||
    al_equal(hd, "fsqrt") ||
    al_equal(hd, "ffloor") ||
    al_equal(hd, "fceil") ||
    al_equal(hd, "ftrunc") ||
    al_equal(hd, "i64->f64") ||
    al_equal(hd, "f64->i64") ||
    al_equal(hd, "f32->f64") ||
    al_equal(hd, "f64->f32") ||
    al_equal(hd, "popcnt") ||
    al_equal(hd, "popcnt-swar") ||
    al_equal(hd, "clz") ||
    al_equal(hd, "ctz") ||
    al_equal(hd, "bswap32") ||
    al_equal(hd, "bswap64"))) {
    return xaAirRtEvalArgs(sym("unop"), hd, [nth(1n, form)], null, kstk, st);
  } else if (al_equal(hd, "f64->bits")) {
    return xaAirRtEvalArgs(sym("ty-unop"), cons("l.bitcast", "i64"), [nth(1n, form)], null, kstk, st);
  } else if (al_equal(hd, "bits->f64")) {
    return xaAirRtEvalArgs(sym("ty-unop"), cons("l.bitcast", "f64"), [nth(1n, form)], null, kstk, st);
  } else if (al_equal(hd, "f32->bits")) {
    return xaAirRtEvalArgs(sym("ty-unop"), cons("l.bitcast", "i32"), [nth(1n, form)], null, kstk, st);
  } else if (al_equal(hd, "bits->f32")) {
    return xaAirRtEvalArgs(sym("ty-unop"), cons("l.bitcast", "f32"), [nth(1n, form)], null, kstk, st);
  } else if ((al_equal(hd, "zext") || al_equal(hd, "sext") || al_equal(hd, "trunc"))) {
    const mty = xaAirRtParseTy(nth(1n, form));
    const aop = ("l." + hd);
    return xaAirRtEvalArgs(sym("ty-unop"), cons(aop, mty), [nth(2n, form)], null, kstk, st);
  } else if ((al_equal(hd, "-") && al_equal(xaListLen(form), 2n))) {
    return xaAirRtEvalArgs(sym("unop"), "neg", [nth(1n, form)], null, kstk, st);
  } else if (al_equal(hd, "and")) {
    if ((tail(form) === null)) {
      const res = xaAirRtEmit1("tr_", "b1", "l.eq", [[sym("imm-i"), 0n], [sym("imm-i"), 0n]], st);
      return xaAirRtApplyKVal(head(res), kstk, tail(res));
    } else {
      return xaAirRtStep([sym("expr"), nth(1n, form)], cons([sym("k-and-first"), tail(tail(form))], kstk), st);
    }
  } else if (al_equal(hd, "or")) {
    if ((tail(form) === null)) {
      const res = xaAirRtEmit1("fl_", "b1", "l.eq", [[sym("imm-i"), 0n], [sym("imm-i"), 1n]], st);
      return xaAirRtApplyKVal(head(res), kstk, tail(res));
    } else {
      return xaAirRtStep([sym("expr"), nth(1n, form)], cons([sym("k-or-first"), tail(tail(form))], kstk), st);
    }
  } else if ((!(xaAirRtBinAluOp(hd) === null))) {
    const aop = xaAirRtBinAluOp(hd);
    if ((xaListLen(form) > 3n)) {
      return xaAirRtStep([sym("expr"), nth(1n, form)], cons([sym("k-fold"), aop, "i64", tail(tail(form)), null], kstk), st);
    } else {
      return xaAirRtEvalArgs(sym("binop"), [aop, "i64"], [nth(1n, form), nth(2n, form)], null, kstk, st);
    }
  } else if ((!(xaAirRtFbinOp(hd) === null))) {
    const fpair = xaAirRtFbinOp(hd);
    if ((xaListLen(form) > 3n)) {
      return xaAirRtStep([sym("expr"), nth(1n, form)], cons([sym("k-fold"), nth(0n, fpair), nth(1n, fpair), tail(tail(form)), null], kstk), st);
    } else {
      return xaAirRtEvalArgs(sym("binop"), fpair, [nth(1n, form), nth(2n, form)], null, kstk, st);
    }
  } else if ((!(xaAirRtCmpOp(hd) === null))) {
    return xaAirRtEvalArgs(sym("binop"), [xaAirRtCmpOp(hd), "b1"], [nth(1n, form), nth(2n, form)], null, kstk, st);
  } else if ((!(xaAirRtFcmpOp(hd) === null))) {
    return xaAirRtEvalArgs(sym("fcmp"), xaAirRtFcmpOp(hd), [nth(1n, form), nth(2n, form)], null, kstk, st);
  } else if (al_equal(hd, "rotr32")) {
    return xaAirRtEvalArgs(sym("rotr32"), null, [nth(1n, form), nth(2n, form)], null, kstk, st);
  } else if (al_equal(hd, "mulh")) {
    return xaAirRtEvalArgs(sym("binop"), ["l.mulh", "i64"], [nth(1n, form), nth(2n, form)], null, kstk, st);
  } else if (al_equal(hd, "umulh")) {
    return xaAirRtEvalArgs(sym("binop"), ["l.umulh", "i64"], [nth(1n, form), nth(2n, form)], null, kstk, st);
  } else if (al_equal(hd, "ptr+")) {
    return xaAirRtEvalArgs(sym("ptr+"), null, [nth(1n, form), nth(2n, form)], null, kstk, st);
  } else if (al_equal(hd, "select")) {
    if ((al_equal(xaListLen(form), 4n) &&
      al_truthy(xaAirRtB1ExprP(nth(1n, form))) &&
      al_truthy(xaAirRtIntLitP(nth(2n, form))) &&
      al_truthy(xaAirRtIntLitP(nth(3n, form))) &&
      (nth(2n, form) === 1n) &&
      (nth(3n, form) === 0n))) {
      return xaAirRtEvalArgs(sym("ty-unop"), cons("l.zext", "i64"), [nth(1n, form)], null, kstk, st);
    } else {
      return xaAirRtEvalArgs(sym("select"), null, [nth(1n, form), nth(2n, form), nth(3n, form)], null, kstk, st);
    }
  } else if (al_equal(hd, "fma")) {
    return xaAirRtEvalArgs(sym("fma"), "f64", [nth(1n, form), nth(2n, form), nth(3n, form)], null, kstk, st);
  } else if (al_equal(hd, "f32-fma")) {
    return xaAirRtEvalArgs(sym("fma"), "f32", [nth(1n, form), nth(2n, form), nth(3n, form)], null, kstk, st);
  } else if (al_equal(hd, "fmsub")) {
    return xaAirRtEvalArgs(sym("fmsub"), "f64", [nth(1n, form), nth(2n, form), nth(3n, form)], null, kstk, st);
  } else if (al_equal(hd, "f32-fmsub")) {
    return xaAirRtEvalArgs(sym("fmsub"), "f32", [nth(1n, form), nth(2n, form), nth(3n, form)], null, kstk, st);
  } else if (al_equal(hd, "f16-widen")) {
    return xaAirRtEvalArgs(sym("f16"), cons("l.f16.widen", "f32"), [nth(1n, form)], null, kstk, st);
  } else if (al_equal(hd, "f16-narrow")) {
    return xaAirRtEvalArgs(sym("f16"), cons("l.f16.narrow", "i64"), [nth(1n, form)], null, kstk, st);
  } else {
    return xaAirRtStepExprMem(hd, form, kstk, st);
  }
}

/** Lowers the if-expression, slice, load, atomic, call and syscall expression ops of xa-air-rt-step-expr. */
// local
function xaAirRtStepExprMem(hd: unknown, form: unknown, kstk: unknown, st: unknown): unknown {
  if (al_equal(hd, "if")) {
    const ce = nth(1n, form);
    const te = nth(2n, form);
    const ee = nth(3n, form);
    if ((al_truthy(xaAirRtIntLitP(te)) &&
      al_truthy(xaAirRtIntLitP(ee)) &&
      (te === 1n) &&
      (ee === 0n) &&
      pairp(ce) &&
      al_truthy(xaAirProperListP(ce)) &&
      ((!(xaAirRtCmpOp(xaAirRtKwStr(head(ce))) === null)) ||
        (!(xaAirRtFcmpOp(xaAirRtKwStr(head(ce))) === null))))) {
      return xaAirRtEvalArgs(sym("ty-unop"), cons("l.zext", "i64"), [ce], null, kstk, st);
    } else {
      const preSids = xaAirRtStAsids(st);
      const preVals = xaAirRtStSvals(st);
      const brt = xaAirRtFreshBlk("iet_", st);
      const thenB = head(brt);
      const bre = xaAirRtFreshBlk("iee_", tail(brt));
      const elseB = head(bre);
      return xaAirRtStepCond(ce, thenB, null, elseB, null, cons([sym("k-if-expr-enter"), te, ee, preSids, preVals, thenB, elseB], kstk), tail(bre));
    }
  } else if (al_equal(hd, "xa-s-byte-at")) {
    return xaAirRtEvalArgs(sym("s-byte-at"), xaAirRtKwStr(nth(1n, form)), tail(tail(form)), null, kstk, st);
  } else if (al_equal(hd, "xa-s-load-u64")) {
    return xaAirRtEvalArgs(sym("s-load-u64"), xaAirRtKwStr(nth(1n, form)), tail(tail(form)), null, kstk, st);
  } else if (al_equal(hd, "xa-s-load-w")) {
    return xaAirRtEvalArgs(sym("s-load-w"), [nth(1n, form), nth(2n, form), xaAirRtKwStr(nth(3n, form))], tail(tail(tail(tail(form)))), null, kstk, st);
  } else if (al_equal(hd, "xa-s-mmio-load")) {
    return xaAirRtEvalArgs(sym("s-mmio-load"), nth(1n, form), tail(tail(form)), null, kstk, st);
  } else if (al_equal(hd, "xa-s-atomic-load")) {
    return xaAirRtEvalArgs(sym("s-atomic-load"), nth(1n, form), tail(tail(form)), null, kstk, st);
  } else if (al_equal(hd, "xa-s-atomic-cas")) {
    return xaAirRtEvalArgs(sym("s-atomic-cas"), nth(1n, form), tail(tail(form)), null, kstk, st);
  } else if (al_equal(hd, "xa-s-atomic-xadd")) {
    return xaAirRtEvalArgs(sym("s-atomic-xadd"), nth(1n, form), tail(tail(form)), null, kstk, st);
  } else if ((al_equal(hd, "xa-s-call-leaf") || al_equal(hd, "xa-s-call-leaf-sync"))) {
    return xaAirRtEvalArgs(sym("s-call-leaf"), cons(xaAirRtLblStr(nth(1n, form)), al_equal(hd, "xa-s-call-leaf-sync")), tail(tail(form)), null, kstk, st);
  } else if (al_equal(hd, "load")) {
    const mty = xaAirRtParseTy(nth(1n, form));
    const fm = xaAirRtFoldMem(mty, nth(2n, form), nth(3n, form));
    if (al_eq(head(fm), sym("loadx"))) {
      return xaAirRtEvalArgs(sym("loadx"), [mty, nth(3n, fm), nth(4n, fm)], [nth(1n, fm), nth(2n, fm)], null, kstk, st);
    } else {
      return xaAirRtEvalArgs(sym("load"), mty, [nth(1n, fm), nth(2n, fm)], null, kstk, st);
    }
  } else if (al_equal(hd, "load-acq")) {
    const mty = xaAirRtParseTy(nth(1n, form));
    return xaAirRtEvalArgs(sym("load-acq"), mty, [nth(2n, form), nth(3n, form)], null, kstk, st);
  } else if (al_equal(hd, "load-vol")) {
    const mty = xaAirRtParseTy(nth(1n, form));
    return xaAirRtEvalArgs(sym("load-vol"), mty, [nth(2n, form), nth(3n, form)], null, kstk, st);
  } else if (al_equal(hd, "isa")) {
    const kind = nth(1n, form);
    const hasSr = al_equal(kind, "a64-mrs");
    const sr = (al_truthy(hasSr) ? nth(2n, form) : null);
    const aforms = (al_truthy(hasSr) ? tail(tail(tail(form))) : tail(tail(form)));
    const attrs = xaAirRtIsaAttrs(kind, sr, st);
    return xaAirRtEvalArgs(sym("isa-expr"), attrs, aforms, null, kstk, st);
  } else if (al_equal(hd, "xadd")) {
    const mty = xaAirRtParseTy(nth(1n, form));
    return xaAirRtEvalArgs(sym("xadd"), mty, [nth(2n, form), nth(3n, form), nth(4n, form)], null, kstk, st);
  } else if (al_equal(hd, "xchg")) {
    const mty = xaAirRtParseTy(nth(1n, form));
    return xaAirRtEvalArgs(sym("xchg"), mty, [nth(2n, form), nth(3n, form), nth(4n, form)], null, kstk, st);
  } else if (al_equal(hd, "loadx")) {
    const mty = xaAirRtParseTy(nth(1n, form));
    const sc = nth(4n, form);
    const disp = nth(5n, form);
    return xaAirRtEvalArgs(sym("loadx"), [mty, sc, disp], [nth(2n, form), nth(3n, form)], null, kstk, st);
  } else if (al_equal(hd, "call")) {
    return xaAirRtEvalArgs(sym("call-expr"), xaAirRtLblStr(nth(1n, form)), tail(tail(form)), null, kstk, st);
  } else if (al_equal(hd, "call-clo")) {
    return xaAirRtEvalArgs(sym("call-clo-expr"), null, tail(form), null, kstk, st);
  } else if (al_equal(hd, "call-rt")) {
    return xaAirRtEvalArgs(sym("call-rt-expr"), xaAirRtLblStr(nth(1n, form)), tail(tail(form)), null, kstk, st);
  } else if (al_equal(hd, "call-ext")) {
    return xaAirRtEvalArgs(sym("call-ext-expr"), [xaAirRtLblStr(nth(1n, form)), nth(2n, form), "i64"], tail(tail(tail(form))), null, kstk, st);
  } else if (al_equal(hd, "call-ext-raw")) {
    return xaAirRtEvalArgs(sym("call-ext-raw-expr"), [xaAirRtLblStr(nth(1n, form)), nth(2n, form), "i64"], tail(tail(tail(form))), null, kstk, st);
  } else if (al_equal(hd, "call-ext-ty")) {
    return xaAirRtEvalArgs(sym("call-ext-expr"), [xaAirRtLblStr(nth(2n, form)), nth(3n, form), xaAirRtParseTy(nth(1n, form))], tail(tail(tail(tail(form)))), null, kstk, st);
  } else if (al_equal(hd, "call-ext-raw-ty")) {
    return xaAirRtEvalArgs(sym("call-ext-raw-expr"), [xaAirRtLblStr(nth(2n, form)), nth(3n, form), xaAirRtParseTy(nth(1n, form))], tail(tail(tail(tail(form)))), null, kstk, st);
  } else if (al_equal(hd, "sys")) {
    return xaAirRtEvalArgs(sym("sys-expr"), xaAirRtLblStr(nth(1n, form)), tail(tail(form)), null, kstk, st);
  } else {
    return xaAirRtStepExprSimd(hd, form, kstk, st);
  }
}

/** Lowers the SIMD vector expression ops of xa-air-rt-step-expr; errors on any unsupported op. */
// local
function xaAirRtStepExprSimd(hd: unknown, form: unknown, kstk: unknown, st: unknown): unknown {
  if (al_equal(hd, "vload")) {
    return xaAirRtEvalArgs(sym("vload"), xaAirRtParseTy(nth(1n, form)), [nth(2n, form), nth(3n, form)], null, kstk, st);
  } else if ((al_equal(hd, "vadd") ||
    al_equal(hd, "vmul") ||
    al_equal(hd, "veq") ||
    al_equal(hd, "vgt") ||
    al_equal(hd, "vor") ||
    al_equal(hd, "vxor"))) {
    return xaAirRtEvalArgs(sym("vbin"), (al_equal(hd, "vadd") ? "v.add" : (al_equal(hd, "vmul") ? "v.mul" : (al_equal(hd, "vor") ? "v.or" : (al_equal(hd, "vxor") ? "v.xor" : (al_equal(hd, "vgt") ? "v.cmpgt" : "v.cmpeq"))))), [nth(1n, form), nth(2n, form)], null, kstk, st);
  } else if (al_equal(hd, "vfma")) {
    return xaAirRtEvalArgs(sym("vfma"), null, [nth(1n, form), nth(2n, form), nth(3n, form)], null, kstk, st);
  } else if (al_equal(hd, "vbcast")) {
    return xaAirRtEvalArgs(sym("vbcast"), xaAirRtParseTy(nth(1n, form)), [nth(2n, form)], null, kstk, st);
  } else if (al_equal(hd, "vzero")) {
    const vty = xaAirRtParseTy(nth(1n, form));
    const chk = (
      al_truthy(xaAirVVecTypeP(vty))
        ? true
        : (() => { throw new Error("xa-air-rt: vzero expects (vec ELEM LANES)"); })()
    );
    const z = (al_truthy(xaAirVFloatTypeP(nth(1n, vty))) ? [sym("imm-f"), "0.0"] : [sym("imm-i"), 0n]);
    const res = xaAirRtEmit1("vz_", vty, "v.broadcast", [[sym("imm-type"), vty], z], st);
    return xaAirRtApplyKVal(head(res), kstk, tail(res));
  } else if (al_equal(hd, "vmask")) {
    return xaAirRtEvalArgs(sym("vmask"), null, [nth(1n, form)], null, kstk, st);
  } else if (al_equal(hd, "vred")) {
    const rop = (symbolp(nth(1n, form)) ? symbolToString(nth(1n, form)) : "");
    if ((!(xaListLen(form) === 3n))) {
      throw new Error("xa-air-rt: vred expects (vred OP v)");
    } else if ((!(al_equal(rop, "add") ||
      al_equal(rop, "mul") ||
      al_equal(rop, "min") ||
      al_equal(rop, "max") ||
      al_equal(rop, "and") ||
      al_equal(rop, "or") ||
      al_equal(rop, "xor")))) {
      throw new Error("xa-air-rt: vred op must be add, mul, min, max, and, or or xor");
    } else {
      return xaAirRtEvalArgs(sym("vred"), rop, [nth(2n, form)], null, kstk, st);
    }
  } else if (al_equal(hd, "vwiden")) {
    return xaAirRtEvalArgs(sym("vwiden"), xaAirRtParseTy(nth(1n, form)), [nth(2n, form)], null, kstk, st);
  } else if (al_equal(hd, "vget")) {
    const k = nth(3n, form);
    if ((!(numberp(k) && (k >= 0n) && (k < 64n)))) {
      throw new Error("xa-air-rt: vget lane/half index must be a literal 0..63");
    } else {
      return xaAirRtEvalArgs(sym("vget"), cons(xaAirRtParseTy(nth(1n, form)), k), [nth(2n, form)], null, kstk, st);
    }
  } else {
    throw new Error(("xa-air-rt: unsupported expr op " + (stringp(hd) ? hd : formatSexp(form))));
  }
}

/** Lowers one Alien-S v2 statement (progn, let/let* /let-mv, set!, if/when/unless, while/break/continue, stores, ret/tailcall, impl). */
export function xaAirRtStepStmt(form: unknown, kstk: unknown, st: unknown): unknown {
  if ((!(pairp(form) && al_truthy(xaAirProperListP(form))))) {
    throw new Error("xa-air-rt: invalid stmt");
  } else {
    const hd = xaAirRtKwStr(head(form));
    if (al_equal(hd, "progn")) {
      return xaAirRtApplyKUnit(cons([sym("k-seq"), tail(form)], kstk), st);
    } else if ((al_equal(hd, "let") || al_equal(hd, "let*"))) {
      const isSeq = al_equal(hd, "let*");
      const bs = nth(1n, form);
      const body = tail(tail(form));
      const savedEnv = xaAirRtStEnv(st);
      const savedAsids = xaAirRtStAsids(st);
      if ((bs === null)) {
        return xaAirRtStep([sym("stmt"), cons(sym("progn"), body)], kstk, st);
      } else {
        const b0 = head(bs);
        const nm0 = xaAirIdentStr(nth(0n, b0));
        const ty0 = xaAirRtParseTy(nth(1n, b0));
        return xaAirRtStep([sym("expr"), nth(2n, b0)], cons([sym("k-let-step"), isSeq, tail(bs), null, body, savedEnv, savedAsids, nm0, ty0], kstk), st);
      }
    } else if (al_equal(hd, "let-mv")) {
      const bs = xaAirRtParseMvBindings(nth(1n, form), null);
      const expr = nth(2n, form);
      const body = tail(tail(tail(form)));
      const savedEnv = xaAirRtStEnv(st);
      const savedAsids = xaAirRtStAsids(st);
      const kstk1 = cons([sym("k-seq"), body], cons([sym("k-let-end"), savedEnv, savedAsids], kstk));
      const ehd = (
        (pairp(expr) && al_truthy(xaAirProperListP(expr)))
          ? xaAirRtKwStr(head(expr))
          : (() => { throw new Error("xa-air-rt: let-mv expr must be a form"); })()
      );
      if (al_equal(ehd, "add-ovf")) {
        return xaAirRtEvalArgs(sym("let-mv"), [bs, "l.add.ovf", null, null], [nth(1n, expr), nth(2n, expr)], true, kstk1, st);
      } else if (al_equal(ehd, "sub-ovf")) {
        return xaAirRtEvalArgs(sym("let-mv"), [bs, "l.sub.ovf", null, null], [nth(1n, expr), nth(2n, expr)], true, kstk1, st);
      } else if (al_equal(ehd, "mul-ovf")) {
        return xaAirRtEvalArgs(sym("let-mv"), [bs, "l.mul.ovf", null, null], [nth(1n, expr), nth(2n, expr)], true, kstk1, st);
      } else if (al_equal(ehd, "cas")) {
        const mty = xaAirRtParseTy(nth(1n, expr));
        return xaAirRtEvalArgs(sym("let-mv"), [bs, "l.cas", mty, [["ord", "sc"]]], [nth(2n, expr), nth(3n, expr), nth(4n, expr), nth(5n, expr)], true, kstk1, st);
      } else if (al_equal(ehd, "call")) {
        return xaAirRtEvalArgs(sym("let-mv-call"), [bs, xaAirRtLblStr(nth(1n, expr))], tail(tail(expr)), true, kstk1, st);
      } else if (al_equal(ehd, "call-clo")) {
        return xaAirRtEvalArgs(sym("let-mv-clo"), [bs], tail(expr), true, kstk1, st);
      } else if (al_equal(ehd, "isa")) {
        const kind = nth(1n, expr);
        const attrs = xaAirRtIsaAttrs(kind, null, st);
        return xaAirRtEvalArgs(sym("let-mv"), [bs, "l.isa", null, attrs], tail(tail(expr)), true, kstk1, st);
      } else {
        throw new Error(("xa-air-rt: unsupported let-mv expr " + (stringp(ehd) ? ehd : formatSexp(expr))));
      }
    } else if (al_equal(hd, "set!")) {
      const nm = xaAirIdentStr(nth(1n, form));
      return xaAirRtStep([sym("expr"), nth(2n, form)], cons([sym("k-set"), nm], kstk), st);
    } else if (al_equal(hd, "if")) {
      const n = xaListLen(form);
      const condE = nth(1n, form);
      const thenS = nth(2n, form);
      const hasElse = al_bool((n >= 4n));
      const elseS = (al_truthy(hasElse) ? nth(3n, form) : null);
      const preSids = xaAirRtStAsids(st);
      const preVals = xaAirRtStSvals(st);
      const brt = xaAirRtFreshBlk("ift_", st);
      const thenB = head(brt);
      const bre = xaAirRtFreshBlk("ife_", tail(brt));
      const elseB = head(bre);
      return xaAirRtStepCond(condE, thenB, null, elseB, null, cons([sym("k-if-enter"), thenS, elseS, hasElse, preSids, preVals, thenB, elseB], kstk), tail(bre));
    } else if (al_equal(hd, "when")) {
      return xaAirRtStepStmt([sym("if"), nth(1n, form), cons(sym("progn"), tail(tail(form)))], kstk, st);
    } else if (al_equal(hd, "unless")) {
      return xaAirRtStepStmt([sym("if"), [sym("not"), nth(1n, form)], cons(sym("progn"), tail(tail(form)))], kstk, st);
    } else {
      return xaAirRtStepStmtCtl(hd, form, kstk, st);
    }
  }
}

/** Lowers the while/break/continue, ret, call and tailcall statements of xa-air-rt-step-stmt. */
// local
function xaAirRtStepStmtCtl(hd: unknown, form: unknown, kstk: unknown, st: unknown): unknown {
  if (al_equal(hd, "while")) {
    const condE = nth(1n, form);
    const body = tail(tail(form));
    const env = xaAirRtStEnv(st);
    const mutSids = xaAirRtScanMutLoop(xaAirRtPushForms(body, env, null), null, null);
    const preVals = xaAirRtStSvals(st);
    const stys = xaAirRtStStys(st);
    const initArgs = xaAirRtSidsOps(mutSids, preVals, null);
    const isInf = xaAirRtConstTrueP(condE);
    const hasBrk = (al_truthy(isInf) ? xaAirRtScanBreakLoop(body, xaAirRtStTarget(st)) : true);
    const brh = xaAirRtFreshBlk("wh_", st);
    const hdrB = head(brh);
    const brb = (al_truthy(isInf) ? cons(hdrB, tail(brh)) : xaAirRtFreshBlk("wb_", tail(brh)));
    const bodyB = head(brb);
    const bra = xaAirRtFreshBlk("wa_", tail(brb));
    const afterB = head(bra);
    const st1 = xaAirRtCloseWithJump(hdrB, initArgs, tail(bra));
    const hpr = xaAirRtMkBlkParams(mutSids, "whp_", stys, st1, null, preVals);
    const hdrParams = nth(0n, hpr);
    const hdrSvals = nth(1n, hpr);
    const hdrOps = xaAirRtSidsOps(mutSids, hdrSvals, null);
    const apr = xaAirRtMkBlkParams(mutSids, "wap_", stys, nth(2n, hpr), null, preVals);
    const afterParams = nth(0n, apr);
    const afterSvals = nth(1n, apr);
    const st2 = xaAirRtOpenBlk(hdrB, hdrParams, ["loop-header"], xaAirRtStSetSvals(nth(2n, apr), hdrSvals));
    const savedLoops = xaAirRtStLoops(st2);
    if (al_truthy(isInf)) {
      const loopRec = [hdrB, afterB, mutSids];
      const st3 = xaAirRtStSetLoops(st2, cons(loopRec, savedLoops));
      return xaAirRtStep([sym("stmt"), cons(sym("progn"), body)], cons(
        [sym("k-while-body-end"), hdrB, afterB, mutSids, afterParams, afterSvals, savedLoops, hasBrk],
        kstk
      ), st3);
    } else {
      return xaAirRtStepCond(condE, bodyB, null, afterB, hdrOps, cons(
        [
          sym("k-while-enter"),
          hdrB,
          bodyB,
          afterB,
          mutSids,
          afterParams,
          afterSvals,
          savedLoops,
          body,
          true
        ],
        kstk
      ), st2);
    }
  } else if (al_equal(hd, "break")) {
    const loops = xaAirRtStLoops(st);
    if ((loops === null)) {
      throw new Error("xa-air-rt: break outside while");
    } else {
      const lp = head(loops);
      const afterB = nth(1n, lp);
      const mutSids = nth(2n, lp);
      const args = xaAirRtSidsOps(mutSids, xaAirRtStSvals(st), null);
      return xaAirRtApplyKUnit(kstk, xaAirRtCloseWithJump(afterB, args, st));
    }
  } else if (al_equal(hd, "continue")) {
    const loops = xaAirRtStLoops(st);
    if ((loops === null)) {
      throw new Error("xa-air-rt: continue outside while");
    } else {
      const lp = head(loops);
      const hdrB = nth(0n, lp);
      const mutSids = nth(2n, lp);
      const args = xaAirRtSidsOps(mutSids, xaAirRtStSvals(st), null);
      return xaAirRtApplyKUnit(kstk, xaAirRtCloseWithJump(hdrB, args, st));
    }
  } else if (al_equal(hd, "ret")) {
    return xaAirRtEvalArgs(sym("ret"), null, tail(form), true, kstk, st);
  } else if ((al_equal(hd, "call") || al_equal(hd, "call-void"))) {
    return xaAirRtEvalArgs(sym("call-void"), xaAirRtLblStr(nth(1n, form)), tail(tail(form)), true, kstk, st);
  } else if ((al_equal(hd, "call-ext") || al_equal(hd, "call-ext-void"))) {
    return xaAirRtEvalArgs(sym("call-ext-void"), [xaAirRtLblStr(nth(1n, form)), nth(2n, form)], tail(tail(tail(form))), true, kstk, st);
  } else if ((al_equal(hd, "call-ext-raw") || al_equal(hd, "call-ext-raw-void"))) {
    return xaAirRtEvalArgs(sym("call-ext-raw-void"), [xaAirRtLblStr(nth(1n, form)), nth(2n, form)], tail(tail(tail(form))), true, kstk, st);
  } else if (al_equal(hd, "call-clo")) {
    return xaAirRtEvalArgs(sym("call-clo-void"), null, tail(form), true, kstk, st);
  } else if (al_equal(hd, "tailcall")) {
    return xaAirRtEvalArgs(sym("tailcall"), xaAirRtLblStr(nth(1n, form)), tail(tail(form)), true, kstk, st);
  } else if (al_equal(hd, "tailcall-clo")) {
    return xaAirRtEvalArgs(sym("tailcall-clo"), null, tail(form), true, kstk, st);
  } else if (al_equal(hd, "xa-s-byte-put")) {
    return xaAirRtEvalArgs(sym("s-byte-put"), xaAirRtKwStr(nth(1n, form)), tail(tail(form)), true, kstk, st);
  } else if (al_equal(hd, "xa-s-put-w")) {
    return xaAirRtEvalArgs(sym("s-put-w"), [nth(1n, form), nth(2n, form), xaAirRtKwStr(nth(3n, form))], tail(tail(tail(tail(form)))), true, kstk, st);
  } else if (al_equal(hd, "xa-s-mmio-put")) {
    return xaAirRtEvalArgs(sym("s-mmio-put"), nth(1n, form), tail(tail(form)), true, kstk, st);
  } else if (al_equal(hd, "xa-s-atomic-store")) {
    return xaAirRtEvalArgs(sym("s-atomic-store"), nth(1n, form), tail(tail(form)), true, kstk, st);
  } else if (al_equal(hd, "xa-s-atomic-cas")) {
    return xaAirRtEvalArgs(sym("s-atomic-cas-void"), nth(1n, form), tail(tail(form)), true, kstk, st);
  } else if (al_equal(hd, "xa-s-atomic-xadd")) {
    return xaAirRtEvalArgs(sym("s-atomic-xadd-void"), nth(1n, form), tail(tail(form)), true, kstk, st);
  } else {
    return xaAirRtStepStmtMem(hd, form, kstk, st);
  }
}

/**
 * Lowers the store, atomic, fence, memory, syscall, trap, impl and SIMD statements of xa-air-rt-step-stmt;
 * errors on any unsupported op.
 */
// local
function xaAirRtStepStmtMem(hd: unknown, form: unknown, kstk: unknown, st: unknown): unknown {
  if (al_equal(hd, "store")) {
    const mty = xaAirRtParseTy(nth(1n, form));
    const fm = xaAirRtFoldMem(mty, nth(2n, form), nth(3n, form));
    if (al_eq(head(fm), sym("loadx"))) {
      return xaAirRtEvalArgs(sym("storex"), [mty, nth(3n, fm), nth(4n, fm)], [nth(1n, fm), nth(2n, fm), nth(4n, form)], true, kstk, st);
    } else {
      return xaAirRtEvalArgs(sym("store"), mty, [nth(1n, fm), nth(2n, fm), nth(4n, form)], true, kstk, st);
    }
  } else if (al_equal(hd, "store-rel")) {
    const mty = xaAirRtParseTy(nth(1n, form));
    return xaAirRtEvalArgs(sym("store-rel"), mty, [nth(2n, form), nth(3n, form), nth(4n, form)], true, kstk, st);
  } else if (al_equal(hd, "xadd")) {
    const mty = xaAirRtParseTy(nth(1n, form));
    return xaAirRtEvalArgs(sym("xadd-void"), mty, [nth(2n, form), nth(3n, form), nth(4n, form)], true, kstk, st);
  } else if (al_equal(hd, "xchg")) {
    const mty = xaAirRtParseTy(nth(1n, form));
    return xaAirRtEvalArgs(sym("xchg-void"), mty, [nth(2n, form), nth(3n, form), nth(4n, form)], true, kstk, st);
  } else if (al_equal(hd, "fence")) {
    const ord = (pairp(tail(form)) ? xaAirRtKwStr(nth(1n, form)) : "sc");
    return xaAirRtApplyKUnit(kstk, xaAirRtEmit0Attrs("l.fence", null, [["ord", ord]], st));
  } else if (al_equal(hd, "spin-hint")) {
    return xaAirRtApplyKUnit(kstk, xaAirRtEmit0("l.spin-hint", null, st));
  } else if (al_equal(hd, "isa-void")) {
    const kind = nth(1n, form);
    const hasSr = al_equal(kind, "a64-msr");
    const sr = (al_truthy(hasSr) ? nth(2n, form) : null);
    const aforms = (al_truthy(hasSr) ? tail(tail(tail(form))) : tail(tail(form)));
    const attrs = xaAirRtIsaAttrs(kind, sr, st);
    return xaAirRtEvalArgs(sym("isa-void"), attrs, aforms, true, kstk, st);
  } else if (al_equal(hd, "storex")) {
    const mty = xaAirRtParseTy(nth(1n, form));
    const sc = nth(4n, form);
    const disp = nth(5n, form);
    return xaAirRtEvalArgs(sym("storex"), [mty, sc, disp], [nth(2n, form), nth(3n, form), nth(6n, form)], true, kstk, st);
  } else if (al_equal(hd, "tc-store")) {
    return xaAirRtEvalArgs(sym("tc-store"), xaAirRtKwStr(nth(1n, form)), tail(tail(form)), true, kstk, st);
  } else if (al_equal(hd, "hp-set")) {
    return xaAirRtEvalArgs(sym("hp-set"), null, [nth(1n, form)], true, kstk, st);
  } else if (al_equal(hd, "hl-set")) {
    return xaAirRtEvalArgs(sym("hl-set"), null, [nth(1n, form)], true, kstk, st);
  } else if (al_equal(hd, "memcpy")) {
    return xaAirRtEvalArgs(sym("memcpy"), null, [nth(1n, form), nth(2n, form), nth(3n, form)], true, kstk, st);
  } else if (al_equal(hd, "memset")) {
    return xaAirRtEvalArgs(sym("memset"), null, [nth(1n, form), nth(2n, form), nth(3n, form)], true, kstk, st);
  } else if (al_equal(hd, "icache-flush")) {
    return xaAirRtEvalArgs(sym("icache-flush"), null, [nth(1n, form), nth(2n, form)], true, kstk, st);
  } else if (al_equal(hd, "sys-void")) {
    return xaAirRtEvalArgs(sym("sys-void"), xaAirRtLblStr(nth(1n, form)), tail(tail(form)), true, kstk, st);
  } else if (al_equal(hd, "trap")) {
    const tk = xaAirRtKwStr(nth(1n, form));
    return xaAirRtApplyKUnit(kstk, xaAirRtCloseBlk(xaAirMkTerm("trap", [[sym("imm-sym"), tk]], null, null), st));
  } else if (al_equal(hd, "impl")) {
    const branch = xaAirRtPickImpl(tail(form), xaAirRtStTarget(st));
    if ((branch === null)) {
      return xaAirRtApplyKUnit(kstk, st);
    } else {
      return xaAirRtStep([sym("stmt"), cons(sym("progn"), branch)], kstk, st);
    }
  } else if (al_equal(hd, "vstore")) {
    return xaAirRtEvalArgs(sym("vstore"), xaAirRtParseTy(nth(1n, form)), [nth(2n, form), nth(3n, form), nth(4n, form)], true, kstk, st);
  } else if (al_equal(hd, "vzeroupper")) {
    return xaAirRtApplyKUnit(kstk, xaAirRtEmit0("v.zeroupper", null, st));
  } else {
    throw new Error(("xa-air-rt: unsupported stmt op " + hd));
  }
}

/** Reserves routine parameter names in the used-name map and binds their initial SSA slots before lowering the body. */
export function xaAirRtSeedParams(params: unknown, st: unknown): unknown {
  if ((params === null)) {
    return st;
  } else {
    const p = head(params);
    const nm = nth(0n, p);
    const ty = nth(1n, p);
    const __th_1 = st;
    const __th_2 = xaAirRtStUsed(__th_1);
    const __th_3 = xaSbPut(nm, true, __th_2);
    const __th_4 = xaAirRtStSetIds(st, xaAirRtStVid(st), xaAirRtStBid(st), __th_3);
    const __th_5 = xaAirRtBindSlot(nm, ty, [sym("var"), nm], __th_4);
    return xaAirRtSeedParams(tail(params), __th_5);
  }
}

/** Lowers one Alien-S v2 (routine ...) form into a verified AIR-L function record using the module signature map. */
export function xaAirRtLowerRoutineSigs(form: unknown, target: unknown, sigMap: unknown): unknown {
  const hdr = xaAirRtParseRoutineHdr(form);
  const fname = nth(0n, hdr);
  const params = nth(1n, hdr);
  const rets = nth(2n, hdr);
  const attrs = nth(3n, hdr);
  const body = nth(4n, hdr);
  const st0 = xaAirRtSeedParams(params, xaAirRtMkSt(target, sigMap, rets));
  const st1 = xaAirRtOpenBlk("entry", params, null, st0);
  const st2 = xaAirRtStep([sym("stmt"), cons(sym("progn"), body)], null, st1);
  const st3 = (
    al_truthy(xaAirRtStOpenP(st2))
      ? (
        (rets === null)
          ? xaAirRtCloseBlk(xaAirMkTerm("ret", null, null, null), st2)
          : (() => { throw new Error(("xa-air-rt: missing ret in non-void routine " + fname)); })()
      )
      : st2
  );
  const rawBlks = reverse(xaAirRtStFblks(st3));
  const bi = xaAirLBuildBlksLoop(rawBlks, 0n, null, null, null, new Map(), null, 0n, new Map());
  return xaAirMkFn(
    fname,
    params,
    rets,
    0n,
    0n,
    xaAirListToVec(nth(0n, bi)),
    nth(1n, bi),
    nth(2n, bi),
    nth(3n, bi),
    attrs
  );
}

/** Standalone entry point lowering a single Alien-S v2 routine with default trampoline signatures. */
export function xaAirRtLowerRoutine(form: unknown, target: unknown): unknown {
  const hdr = xaAirRtParseRoutineHdr(form);
  const sigs = xaSbPut(nth(0n, hdr), nth(2n, hdr), xaAirRtDefaultSigs());
  return xaAirRtLowerRoutineSigs(form, target, sigs);
}

/** Partitions module forms into parsed static (data ...) records and raw (routine ...) forms. */
export function xaAirRtSplitModItems(forms: unknown, dataRev: unknown, rformsRev: unknown): unknown {
  if ((forms === null)) {
    return cons(reverse(dataRev), reverse(rformsRev));
  } else {
    const f = head(forms);
    if ((pairp(f) && al_equal(xaAirRtKwStr(head(f)), "data"))) {
      const dr = xaAirParseData(f);
      if (al_truthy(xaAirErrP(dr))) {
        throw new Error(tail(dr));
      } else {
        return xaAirRtSplitModItems(tail(forms), cons(tail(dr), dataRev), rformsRev);
      }
    } else if ((pairp(f) && al_equal(xaAirRtKwStr(head(f)), "routine"))) {
      return xaAirRtSplitModItems(tail(forms), dataRev, cons(f, rformsRev));
    } else {
      throw new Error("xa-air-rt: unknown module form");
    }
  }
}

/** Tail-recursively lowers a list of Alien-S v2 routine forms into AIR-L functions. */
export function xaAirRtLowerRoutinesSeq(rforms: unknown, target: unknown, sigs: unknown, acc: unknown): unknown {
  if ((rforms === null)) {
    return reverse(acc);
  } else {
    const fn = xaAirRtLowerRoutineSigs(head(rforms), target, sigs);
    return xaAirRtLowerRoutinesSeq(tail(rforms), target, sigs, cons(fn, acc));
  }
}

/** Lowers a list of Alien-S v2 routines under shared module signatures. */
export function xaAirRtLowerRoutines(rforms: unknown, target: unknown, sigs: unknown): unknown {
  return xaAirRtLowerRoutinesSeq(rforms, target, sigs, null);
}

/** Splits and lowers a module's static data and routines into a (data . funcs) pair. */
export function xaAirRtLowerModItems(forms: unknown, target: unknown, sigs: unknown, dataRev: unknown, fnsRev: unknown): unknown {
  const dr = xaAirRtSplitModItems(forms, dataRev, null);
  const data = head(dr);
  const fns = xaAirRtLowerRoutines(tail(dr), target, sigs);
  return cons(data, ((fnsRev === null) ? fns : xaAppendFast(reverse(fnsRev), fns)));
}

/** Lowers an Alien-S v2 module into a privileged AIR-L module, optionally running fixed-point effect inference. */
export function xaAirRtLowerModOpts(name: unknown, forms: unknown, target: unknown, fixEffP: unknown): unknown {
  const mn = xaAirRtLblStr(name);
  const sigs = xaAirRtScanModSigs(forms, xaAirRtDefaultSigs());
  const df = xaAirRtLowerModItems(forms, target, sigs, null, null);
  const fns = (al_truthy(fixEffP) ? xaAirLFixEffectsOpts(tail(df), true) : tail(df));
  return xaAirMkMod(mn, head(df), fns, ["privileged"]);
}

/** Public entry lowering an Alien-S v2 module with full effect inference enabled. */
export function xaAirRtLowerMod(name: unknown, forms: unknown, target: unknown): unknown {
  return xaAirRtLowerModOpts(name, forms, target, true);
}

/** Extracts the string name of a raw (routine ...) form, or nil for non-routine forms. */
export function xaAirRtRoutineName(f: unknown): unknown {
  if ((pairp(f) && al_equal(xaAirRtKwStr(head(f)), "routine") && pairp(tail(f)))) {
    return xaAirRtLblStr(nth(1n, f));
  } else {
    return null;
  }
}

/** Indexes an override routine list by routine name so later waves replace M4a core stubs in place. */
export function xaAirRtBuildOvMap(xs: unknown, m: unknown): unknown {
  if ((xs === null)) {
    return m;
  } else {
    const f = head(xs);
    const nm = xaAirRtRoutineName(f);
    if (stringp(nm)) {
      return xaAirRtBuildOvMap(tail(xs), xaSbPut(nm, f, m));
    } else {
      return xaAirRtBuildOvMap(tail(xs), m);
    }
  }
}

/** Replaces matching base routines with their override definitions while preserving base declaration order. */
export function xaAirRtMergeBaseLoop(base: unknown, ovMap: unknown, seen: unknown, acc: unknown): unknown {
  if ((base === null)) {
    return cons(seen, acc);
  } else {
    const f = head(base);
    const nm = xaAirRtRoutineName(f);
    const h = (stringp(nm) ? xaSbGet(nm, ovMap) : null);
    if ((!(h === null))) {
      return xaAirRtMergeBaseLoop(tail(base), ovMap, xaSbPut(nm, true, seen), cons(tail(h), acc));
    } else {
      return xaAirRtMergeBaseLoop(tail(base), ovMap, seen, cons(f, acc));
    }
  }
}

/** Appends newly introduced override routines that did not replace an existing base routine. */
export function xaAirRtMergeOvLoop(ovs: unknown, ovMap: unknown, seen: unknown, acc: unknown): unknown {
  if ((ovs === null)) {
    return reverse(acc);
  } else {
    const f = head(ovs);
    const nm = xaAirRtRoutineName(f);
    if ((!stringp(nm))) {
      return xaAirRtMergeOvLoop(tail(ovs), ovMap, seen, cons(f, acc));
    } else if ((!(xaSbGet(nm, seen) === null))) {
      return xaAirRtMergeOvLoop(tail(ovs), ovMap, seen, acc);
    } else {
      const h = xaSbGet(nm, ovMap);
      return xaAirRtMergeOvLoop(tail(ovs), ovMap, xaSbPut(nm, true, seen), cons(((h === null) ? f : tail(h)), acc));
    }
  }
}

/** Merges two routine lists by name so later runtime waves cleanly override earlier core stubs. */
export function xaAirRtMergeRoutines(baseRoutines: unknown, overrideRoutines: unknown): unknown {
  if ((overrideRoutines === null)) {
    return baseRoutines;
  } else {
    const ovMap = xaAirRtBuildOvMap(overrideRoutines, new Map());
    const r0 = xaAirRtMergeBaseLoop(baseRoutines, ovMap, new Map(), null);
    return xaAirRtMergeOvLoop(overrideRoutines, ovMap, head(r0), tail(r0));
  }
}

/** Merges raw routine layers, keeping the pairwise semantics for an explicitly supplied base list. */
export function xaAirRtMergeRoutineGroups(routineLists: unknown, acc: unknown): unknown {
  if ((routineLists === null)) {
    return acc;
  } else if ((acc === null)) {
    return xaAirRtMergeRoutineGroupsIndexed(routineLists);
  } else {
    return xaAirRtMergeRoutineGroups(tail(routineLists), xaAirRtMergeRoutines(acc, head(routineLists)));
  }
}

/** Flattens nested lists of static (data ...) forms from all runtime waves into a single list. */
export function xaAirRtFlattenData(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const x = head(xs);
    if ((x === null)) {
      return xaAirRtFlattenData(tail(xs), acc);
    } else if ((pairp(x) && al_equal(xaAirRtKwStr(head(x)), "data"))) {
      return xaAirRtFlattenData(tail(xs), cons(x, acc));
    } else if (pairp(x)) {
      return xaAirRtFlattenData(tail(xs), xaRevPrepend(x, acc));
    } else {
      throw new Error("xa-air-rt: invalid data-list item");
    }
  }
}

/** Flattens wave data, merges layered routine groups by name, and lowers them as one privileged AIR-L module. */
export function xaAirRtLowerModGroups(modName: unknown, target: unknown, dataList: unknown, routineLists: unknown): unknown {
  const dlist = xaAirRtFlattenData(dataList, null);
  const routines = xaAirRtMergeRoutineGroups(routineLists, null);
  const forms = xaAppendFast(dlist, routines);
  return xaAirRtLowerMod(modName, forms, target);
}

