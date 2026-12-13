// [Alien pure view (ts) | 244 fns, 0 structs | 0 effectful]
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
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** List of SSA variable names, diagnostic messages, or reserved identifier strings. */
export type XaAirLStrList = readonly string[];

/** List of generated or parameter symbol names in AST lowering. */
export type XaAirLSymList = readonly string[];

/** Pair of AIR-H opcode strings for compound accessor expansions (`cadr`/`cddr`/etc.). */
export type XaAirLStrPair = [string, string];

/** String-to-string lookup map used by lowering environments and kind maps. */
export type XaAirLStrMap = ReadonlyMap<string, string>;

/** String membership set used by Tarjan SCC and f64 box-elision analyses. */
export type XaAirLStrSet = ReadonlyMap<string, boolean>;

/** Function-name to effect-bitmask map used by interprocedural effect summarization. */
export type XaAirLEffMap = ReadonlyMap<string, bigint>;

/** Check whether an integer fits in the signed 61-bit tagged fixnum range ([-2^60, 2^60-1]). */
export function xaAirLFixnumFits(n: unknown): boolean {
  return (al_bool((n >= -1152921504606846976n)) && al_bool((n <= 1152921504606846975n)));
}

/** Test whether a value is a symbol whose print name equals the target string. */
export function xaAirLSymEq(s: unknown, target: string): boolean {
  return (symbolp(s) && al_equal(symbolToString(s), target));
}

/** Extract the leading symbol name of a list form as a string, or nil for non-symbol heads. */
export function xaAirLHeadName(expr: unknown): unknown {
  if ((pairp(expr) && symbolp(head(expr)))) {
    return symbolToString(head(expr));
  } else {
    return null;
  }
}

/** Concatenate verifier error entries into a single `; `-delimited diagnostic string. */
export function xaAirLJoinErrs(errs: unknown, acc: string): string {
  if ((errs === null)) {
    return acc;
  } else if (pairp(errs)) {
    const hd = head(errs);
    const s = (stringp(hd) ? hd : al_str(hd));
    const nxt = (al_equal(acc, "") ? s : xaCat3(acc, "; ", s));
    return xaAirLJoinErrs(tail(errs), nxt);
  } else {
    const s = (stringp(errs) ? errs : al_str(errs));
    if (al_equal(acc, "")) {
      return s;
    } else {
      return xaCat3(acc, "; ", s);
    }
  }
}

/** Build an AIR return-type list containing the requested count of `val` entries. */
export function xaAirLNVals(n: bigint, acc: XaAirLStrList): XaAirLStrList {
  if ((n <= 0n)) {
    return acc;
  } else {
    return xaAirLNVals(al_wrap((n - 1n)), cons("val", acc));
  }
}

/** Take the first N elements of a list, padding missing tail slots with nil. */
export function xaAirLTakeN(xs: readonly unknown[], n: bigint, acc: readonly unknown[]): readonly unknown[] {
  if ((n <= 0n)) {
    return reverse(acc);
  } else if ((xs === null)) {
    return xaAirLTakeN(null, al_wrap((n - 1n)), cons(null, acc));
  } else {
    return xaAirLTakeN(tail(xs), al_wrap((n - 1n)), cons(head(xs), acc));
  }
}

/** Wrap SSA variable names into `(var <name>)` AIR instruction operands. */
export function xaAirLMapVars(vnames: XaAirLStrList, acc: readonly unknown[]): readonly unknown[] {
  if ((vnames === null)) {
    return reverse(acc);
  } else {
    return xaAirLMapVars(tail(vnames), cons([sym("var"), head(vnames)], acc));
  }
}

/** Recognize `!`-prefixed capability or annotation symbols (length > 1, leading `!`). */
export function xaAirLBangSymP(x: unknown): boolean {
  return (
    symbolp(x)
      ? (() => {
        const s = symbolToString(x);
        return (al_bool((al_len(s) > 1n)) && al_bool((al_at(s, 0n) === 33n)));
      })()
      : null
  );
}

/** Check that a syntactic keyword is not shadowed by a lexical binding or user function. */
export function xaAirLKwFreeP(nm: string, env: unknown, fnSigs: unknown): boolean {
  return (al_bool((xaSbHasP(nm, env) === null)) && al_bool((xaSbHasP(nm, fnSigs) === null)));
}

/**
 * State vector: 5-slot hot (vec vid insts-rev blk-hdr fblks cold) + 27-slot cold
 * Hot slots:
 *  0: next-vid          1: cur-binsts-rev    2: blk-hdr (nil or (vec bname bparams battrs))
 *  3: finished-blks-rev 4: cold (25 slots)
 * Cold slots:
 *  0: cur-fn            1: cur-arity         2: cur-ret-count     3: fn-sigs
 *  4: data-tbl          5: data-rev          6: next-data-id      7: next-bid
 *  8: used-names        9: loop-hdr-p       10: arena-depth      11: catch-stack
 *  12: req-caps         13: fn-caps          14: ret-guards       15: (self-target . pguards)
 *  16: pure-clo-p       17: is-main-p        18: next-lam-id      19: lifted-fns-rev
 *  20: setq-names       21: mut-keys         22: mut-vals         23: next-mut-id
 *  24: root-fn          25: fbip-vars        26: dbg (`-g` only: `#(current-src keymap)`, see xa_dwarf_stmt.aln)
 */
export function xaAirLMkSt(fnSigs: unknown, dataTbl: unknown, dataRev: unknown, nextDataId: unknown): unknown {
  return [
    0n,
    null,
    null,
    null,
    [
      null,
      0n,
      1n,
      fnSigs,
      dataTbl,
      dataRev,
      nextDataId,
      0n,
      new Map(),
      null,
      0n,
      null,
      0n,
      0n,
      null,
      cons("entry", null),
      null,
      null,
      0n,
      null,
      null,
      null,
      null,
      0n,
      null,
      null,
      null
    ]
  ];
}

/** Read the name of the function currently being lowered from cold state. */
export function xaAirLStFn(st: unknown): unknown {
  return al_vec_ref(al_vec_ref(st, 4n), 0n);
}

/** Read the parameter count of the function currently being lowered. */
export function xaAirLStArity(st: unknown): unknown {
  return al_vec_ref(al_vec_ref(st, 4n), 1n);
}

/** Read the declared or inferred return arity of the current function (negative means callee-forwarded). */
export function xaAirLStRetcnt(st: unknown): unknown {
  return al_vec_ref(al_vec_ref(st, 4n), 2n);
}

/** Read the module function signature map (`name -> (arity retcnt caps ret-guards)`). */
export function xaAirLStFnsigs(st: unknown): unknown {
  return al_vec_ref(al_vec_ref(st, 4n), 3n);
}

/** Read the deduplication map from interned constant keys to module data labels. */
export function xaAirLStDatatbl(st: unknown): unknown {
  return al_vec_ref(al_vec_ref(st, 4n), 4n);
}

/** Read the reversed list of interned module data entries emitted so far. */
export function xaAirLStDatarev(st: unknown): unknown {
  return al_vec_ref(al_vec_ref(st, 4n), 5n);
}

/** Read the next sequential counter for interned module data labels. */
export function xaAirLStDataid(st: unknown): unknown {
  return al_vec_ref(al_vec_ref(st, 4n), 6n);
}

/** Read the next SSA value counter used to mint fresh virtual register names. */
export function xaAirLStVid(st: unknown): unknown {
  return al_vec_ref(st, 0n);
}

/** Read the next basic-block counter used to mint fresh block labels. */
export function xaAirLStBid(st: unknown): unknown {
  return al_vec_ref(al_vec_ref(st, 4n), 7n);
}

/** Read the set of reserved SSA names (such as parameters) that fresh value IDs must avoid. */
export function xaAirLStUsed(st: unknown): unknown {
  return al_vec_ref(al_vec_ref(st, 4n), 8n);
}

/** Read the label of the currently open basic block, or nil when no block is open. */
export function xaAirLStBname(st: unknown): unknown {
  const h = al_vec_ref(st, 2n);
  if ((h === null)) {
    return null;
  } else {
    return al_vec_ref(h, 0n);
  }
}

/** Read the SSA block-parameter list of the currently open basic block. */
export function xaAirLStBparams(st: unknown): unknown {
  const h = al_vec_ref(st, 2n);
  if ((h === null)) {
    return null;
  } else {
    return al_vec_ref(h, 1n);
  }
}

/** Read the reversed instruction list accumulated in the currently open basic block. */
export function xaAirLStBinsts(st: unknown): unknown {
  return al_vec_ref(st, 1n);
}

/** Read the attribute list (e.g. `cold`, `handler`) of the currently open basic block. */
export function xaAirLStBattrs(st: unknown): unknown {
  const h = al_vec_ref(st, 2n);
  if ((h === null)) {
    return null;
  } else {
    return al_vec_ref(h, 2n);
  }
}

/** Read the reversed list of finalized raw basic blocks for the current function. */
export function xaAirLStFblks(st: unknown): unknown {
  return al_vec_ref(st, 3n);
}

/** Read whether a self-tail-call back-edge was emitted, requiring a `loop-header` block attribute. */
export function xaAirLStLoophdr(st: unknown): unknown {
  return al_vec_ref(al_vec_ref(st, 4n), 9n);
}

/** Read the current lexical nesting depth of enclosing `with-arena` regions. */
export function xaAirLStAdepth(st: unknown): unknown {
  return al_vec_ref(al_vec_ref(st, 4n), 10n);
}

/** Read the stack of lexically enclosing `catch-return` frames for local early-return lowering. */
export function xaAirLStCstack(st: unknown): unknown {
  return al_vec_ref(al_vec_ref(st, 4n), 11n);
}

/** Read the bitmask of capabilities dynamically required by instructions lowered in the current function. */
export function xaAirLStRcaps(st: unknown): unknown {
  return al_vec_ref(al_vec_ref(st, 4n), 12n);
}

/** Read the declared capability bitmask of the function currently being lowered. */
export function xaAirLStFncaps(st: unknown): unknown {
  return al_vec_ref(al_vec_ref(st, 4n), 13n);
}

/** Read the per-slot return type guard kinds enforced before returning from the current function. */
export function xaAirLStRetguards(st: unknown): unknown {
  return al_vec_ref(al_vec_ref(st, 4n), 14n);
}

/**
 * Read the target block label for self-tail-call jumps (`entry` or `body_0` after parameter guards); slot 15's head is
 * `(label . self1-plan)` while a guard-bypass plan is installed (see `xa-air-l-s1-plan`).
 */
export function xaAirLStSelftgt(st: unknown): unknown {
  const x = head(al_vec_ref(al_vec_ref(st, 4n), 15n));
  if (pairp(x)) {
    return head(x);
  } else {
    return x;
  }
}

/** Read the current function's self-tail guard-bypass plan (`xa-air-l-s1-plan`), or nil. */
export function xaAirLStSelf1(st: unknown): unknown {
  const x = head(al_vec_ref(al_vec_ref(st, 4n), 15n));
  if (pairp(x)) {
    return tail(x);
  } else {
    return null;
  }
}

/** Install or replace the current function's self-tail guard-bypass plan. */
export function xaAirLStSetSelf1(st: unknown, plan: unknown): unknown {
  return xaAirLStWithCold(st, vecSet(al_vec_ref(st, 4n), 15n, cons(cons(xaAirLStSelftgt(st), plan), xaAirLStPguards(st))));
}

/** Read the per-parameter scalar guard kinds re-enforced on self-tail-call back-edges, or nil when none exist. */
export function xaAirLStPguards(st: unknown): unknown {
  return tail(al_vec_ref(al_vec_ref(st, 4n), 15n));
}

/** Read whether closures in this module are statically verified pure (omitting `dyn` caps on calls). */
export function xaAirLStPureclop(st: unknown): unknown {
  return al_vec_ref(al_vec_ref(st, 4n), 16n);
}

/** Read whether the function currently being lowered is the synthetic top-level entry function. */
export function xaAirLStIsmainp(st: unknown): unknown {
  return al_vec_ref(al_vec_ref(st, 4n), 17n);
}

/** Read the next sequential counter for naming lifted `lambda` functions. */
export function xaAirLStLamid(st: unknown): unknown {
  return al_vec_ref(al_vec_ref(st, 4n), 18n);
}

/** Read the reversed list of lifted `lambda` AIR functions accumulated across the module. */
export function xaAirLStLifted(st: unknown): unknown {
  return al_vec_ref(al_vec_ref(st, 4n), 19n);
}

/** Read the set of variable names assigned via `__xa_setq` anywhere in the current function. */
export function xaAirLStSetqnames(st: unknown): unknown {
  return al_vec_ref(al_vec_ref(st, 4n), 20n);
}

/** Read the ordered list of active mutable-variable keys threaded as implicit SSA block parameters. */
export function xaAirLStMutkeys(st: unknown): unknown {
  return al_vec_ref(al_vec_ref(st, 4n), 21n);
}

/** Read the map from active mutable-variable keys to their current SSA value names. */
export function xaAirLStMutvals(st: unknown): unknown {
  return al_vec_ref(al_vec_ref(st, 4n), 22n);
}

/** Read the next disambiguating ID counter for unique mutable-variable keys (`name@id`). */
export function xaAirLStMutid(st: unknown): unknown {
  return al_vec_ref(al_vec_ref(st, 4n), 23n);
}

/** Read the enclosing top-level function name used to namespace lifted lambda symbols. */
export function xaAirLStRootfn(st: unknown): unknown {
  return al_vec_ref(al_vec_ref(st, 4n), 24n);
}

/** Read the current function's FBIP linear-ownership SSA variable maps `(rlin mlin vlin)`, or nil. */
export function xaAirLStFbip(st: unknown): unknown {
  return al_vec_ref(al_vec_ref(st, 4n), 25n);
}

/** Rebuild the hot 5-slot lowering state vector with a replacement cold state vector. */
export function xaAirLStWithCold(st: unknown, ncold: unknown): unknown {
  return [al_vec_ref(st, 0n), al_vec_ref(st, 1n), al_vec_ref(st, 2n), al_vec_ref(st, 3n), ncold];
}

/**
 * Reset per-function lowering state (blocks, counters, caps, mutables) while preserving module-wide data
 * and lifted lambdas.
 */
export function xaAirLStResetFn(st: unknown, fname: unknown, arity: unknown, retcnt: unknown, used: unknown, fnCaps: unknown, retGuards: unknown, selfTgt: unknown, pguards: unknown): unknown {
  const c = al_vec_ref(st, 4n);
  return [
    0n,
    null,
    null,
    null,
    [
      fname,
      arity,
      retcnt,
      al_vec_ref(c, 3n),
      al_vec_ref(c, 4n),
      al_vec_ref(c, 5n),
      al_vec_ref(c, 6n),
      0n,
      used,
      null,
      0n,
      null,
      0n,
      fnCaps,
      retGuards,
      cons(selfTgt, pguards),
      al_vec_ref(c, 16n),
      al_vec_ref(c, 17n),
      al_vec_ref(c, 18n),
      al_vec_ref(c, 19n),
      al_vec_ref(c, 20n),
      null,
      new Map(),
      0n,
      al_vec_ref(c, 24n),
      null,
      null
    ]
  ];
}

/** Replace the currently open basic block header and instruction list in the lowering state. */
export function xaAirLStSetBlk(st: unknown, bname: unknown, bparams: unknown, binsts: unknown, battrs: unknown): unknown {
  const hdr = (
    ((bname === null) && (bparams === null) && (battrs === null))
      ? null
      : [bname, bparams, battrs]
  );
  return [al_vec_ref(st, 0n), binsts, hdr, al_vec_ref(st, 3n), al_vec_ref(st, 4n)];
}

/** Prepend a closed raw block to the function's finished block list and clear the open block. */
export function xaAirLStAddFblk(st: unknown, fblk: unknown): unknown {
  return [al_vec_ref(st, 0n), null, null, cons(fblk, al_vec_ref(st, 3n)), al_vec_ref(st, 4n)];
}

/** Update both the next SSA value counter and the reserved-names map. */
export function xaAirLStSetVid(st: unknown, vid: unknown, used: unknown): unknown {
  const c = al_vec_ref(st, 4n);
  return [
    vid,
    al_vec_ref(st, 1n),
    al_vec_ref(st, 2n),
    al_vec_ref(st, 3n),
    [
      al_vec_ref(c, 0n),
      al_vec_ref(c, 1n),
      al_vec_ref(c, 2n),
      al_vec_ref(c, 3n),
      al_vec_ref(c, 4n),
      al_vec_ref(c, 5n),
      al_vec_ref(c, 6n),
      al_vec_ref(c, 7n),
      used,
      al_vec_ref(c, 9n),
      al_vec_ref(c, 10n),
      al_vec_ref(c, 11n),
      al_vec_ref(c, 12n),
      al_vec_ref(c, 13n),
      al_vec_ref(c, 14n),
      al_vec_ref(c, 15n),
      al_vec_ref(c, 16n),
      al_vec_ref(c, 17n),
      al_vec_ref(c, 18n),
      al_vec_ref(c, 19n),
      al_vec_ref(c, 20n),
      al_vec_ref(c, 21n),
      al_vec_ref(c, 22n),
      al_vec_ref(c, 23n),
      al_vec_ref(c, 24n),
      al_vec_ref(c, 25n),
      al_vec_ref(c, 26n)
    ]
  ];
}

/** Advance the hot SSA value counter without reallocating the cold state vector. */
export function xaAirLStSetVidOnly(st: unknown, vid: unknown): unknown {
  return [vid, al_vec_ref(st, 1n), al_vec_ref(st, 2n), al_vec_ref(st, 3n), al_vec_ref(st, 4n)];
}

/** Atomically advance the SSA value counter and prepend an emitted instruction to the open block. */
export function xaAirLStSetVidInst(st: unknown, vid: unknown, ins: unknown): unknown {
  return [
    vid,
    cons(xaAirLDbgIns(st, ins), al_vec_ref(st, 1n)),
    al_vec_ref(st, 2n),
    al_vec_ref(st, 3n),
    al_vec_ref(st, 4n)
  ];
}

/** Prepend an instruction onto the currently open basic block's reversed instruction list. */
export function xaAirLStPushInst(st: unknown, ins: unknown): unknown {
  return [
    al_vec_ref(st, 0n),
    cons(xaAirLDbgIns(st, ins), al_vec_ref(st, 1n)),
    al_vec_ref(st, 2n),
    al_vec_ref(st, 3n),
    al_vec_ref(st, 4n)
  ];
}

/** The `-g` debug slot (`#(current-src keymap)`), nil in an ordinary build. */
export function xaAirLStDbg(st: unknown): unknown {
  return al_vec_ref(al_vec_ref(st, 4n), 26n);
}

/** Replace the `-g` debug slot. */
export function xaAirLStSetDbg(st: unknown, d: unknown): unknown {
  return xaAirLStWithCold(st, vecSet(al_vec_ref(st, 4n), 26n, d));
}

/** Instruction `ins` stamped with the current `-g` source position (`ins` itself in an ordinary build). */
export function xaAirLDbgIns(st: unknown, ins: unknown): unknown {
  const d = al_vec_ref(al_vec_ref(st, 4n), 26n);
  if ((d === null)) {
    return ins;
  } else {
    return xaDwsLStamp(ins, d);
  }
}

/** Update the next basic-block ID counter in the cold lowering state. */
export function xaAirLStSetBid(st: unknown, bid: unknown): unknown {
  const c = al_vec_ref(st, 4n);
  return xaAirLStWithCold(st, vecSet(c, 7n, bid));
}

/** Update the module interned-data lookup table, reversed entry list, and next data ID counter. */
export function xaAirLStSetData(st: unknown, dataTbl: unknown, dataRev: unknown, dataId: unknown): unknown {
  const c = al_vec_ref(st, 4n);
  return xaAirLStWithCold(st, [
    al_vec_ref(c, 0n),
    al_vec_ref(c, 1n),
    al_vec_ref(c, 2n),
    al_vec_ref(c, 3n),
    dataTbl,
    dataRev,
    dataId,
    al_vec_ref(c, 7n),
    al_vec_ref(c, 8n),
    al_vec_ref(c, 9n),
    al_vec_ref(c, 10n),
    al_vec_ref(c, 11n),
    al_vec_ref(c, 12n),
    al_vec_ref(c, 13n),
    al_vec_ref(c, 14n),
    al_vec_ref(c, 15n),
    al_vec_ref(c, 16n),
    al_vec_ref(c, 17n),
    al_vec_ref(c, 18n),
    al_vec_ref(c, 19n),
    al_vec_ref(c, 20n),
    al_vec_ref(c, 21n),
    al_vec_ref(c, 22n),
    al_vec_ref(c, 23n),
    al_vec_ref(c, 24n),
    al_vec_ref(c, 25n),
    al_vec_ref(c, 26n)
  ]);
}

/** Mark the current function as having a self-tail-call back-edge so its target block gets `loop-header`. */
export function xaAirLStSetLoophdr(st: unknown): unknown {
  const c = al_vec_ref(st, 4n);
  return xaAirLStWithCold(st, vecSet(c, 9n, true));
}

/** Update the active `with-arena` nesting depth in the lowering state. */
export function xaAirLStSetAdepth(st: unknown, ad: unknown): unknown {
  const c = al_vec_ref(st, 4n);
  return xaAirLStWithCold(st, vecSet(c, 10n, ad));
}

/** Replace the active lexical `catch-return` handler stack in the lowering state. */
export function xaAirLStSetCstack(st: unknown, cs: unknown): unknown {
  const c = al_vec_ref(st, 4n);
  return xaAirLStWithCold(st, vecSet(c, 11n, cs));
}

/** Bitwise-OR a required capability bitmask into the current function's observed capability set. */
export function xaAirLStAddCap(st: unknown, capBit: unknown): unknown {
  const c = al_vec_ref(st, 4n);
  if (((al_vec_ref(c, 12n) & capBit) === capBit)) {
    return st;
  } else {
    return xaAirLStWithCold(st, vecSet(c, 12n, (al_vec_ref(c, 12n) | capBit)));
  }
}

/**
 * Configure per-function lowering options: immutable module-wide pure-closure mode, entry-function flag, `setq` set,
 * and root function name.
 */
export function xaAirLStSetOpts(st: unknown, pureCloP: unknown, isMainP: unknown, setqNames: unknown, rootFn: unknown): unknown {
  const c = al_vec_ref(st, 4n);
  return xaAirLStWithCold(st, [
    al_vec_ref(c, 0n),
    al_vec_ref(c, 1n),
    al_vec_ref(c, 2n),
    al_vec_ref(c, 3n),
    al_vec_ref(c, 4n),
    al_vec_ref(c, 5n),
    al_vec_ref(c, 6n),
    al_vec_ref(c, 7n),
    al_vec_ref(c, 8n),
    al_vec_ref(c, 9n),
    al_vec_ref(c, 10n),
    al_vec_ref(c, 11n),
    al_vec_ref(c, 12n),
    al_vec_ref(c, 13n),
    al_vec_ref(c, 14n),
    al_vec_ref(c, 15n),
    pureCloP,
    isMainP,
    al_vec_ref(c, 18n),
    al_vec_ref(c, 19n),
    setqNames,
    al_vec_ref(c, 21n),
    al_vec_ref(c, 22n),
    al_vec_ref(c, 23n),
    rootFn,
    al_vec_ref(c, 25n),
    al_vec_ref(c, 26n)
  ]);
}

/** Set the current function's FBIP linear-ownership SSA variable maps `(rlin mlin vlin)`. */
export function xaAirLStSetFbip(st: unknown, fbipVars: unknown): unknown {
  const c = al_vec_ref(st, 4n);
  return xaAirLStWithCold(st, vecSet(c, 25n, fbipVars));
}

/** Update the SSA mutable-variable threading state (key order, key-to-SSA map, and key counter). */
export function xaAirLStSetMut(st: unknown, mutKeys: unknown, mutVals: unknown, mutId: unknown): unknown {
  const c = al_vec_ref(st, 4n);
  return xaAirLStWithCold(st, [
    al_vec_ref(c, 0n),
    al_vec_ref(c, 1n),
    al_vec_ref(c, 2n),
    al_vec_ref(c, 3n),
    al_vec_ref(c, 4n),
    al_vec_ref(c, 5n),
    al_vec_ref(c, 6n),
    al_vec_ref(c, 7n),
    al_vec_ref(c, 8n),
    al_vec_ref(c, 9n),
    al_vec_ref(c, 10n),
    al_vec_ref(c, 11n),
    al_vec_ref(c, 12n),
    al_vec_ref(c, 13n),
    al_vec_ref(c, 14n),
    al_vec_ref(c, 15n),
    al_vec_ref(c, 16n),
    al_vec_ref(c, 17n),
    al_vec_ref(c, 18n),
    al_vec_ref(c, 19n),
    al_vec_ref(c, 20n),
    mutKeys,
    mutVals,
    mutId,
    al_vec_ref(c, 24n),
    al_vec_ref(c, 25n),
    al_vec_ref(c, 26n)
  ]);
}

/** Update module-wide function signatures, lambda counter, and lifted lambda list. */
export function xaAirLStSetLam(st: unknown, fnSigs: unknown, lamId: unknown, liftedFns: unknown): unknown {
  const c = al_vec_ref(st, 4n);
  return xaAirLStWithCold(st, [
    al_vec_ref(c, 0n),
    al_vec_ref(c, 1n),
    al_vec_ref(c, 2n),
    fnSigs,
    al_vec_ref(c, 4n),
    al_vec_ref(c, 5n),
    al_vec_ref(c, 6n),
    al_vec_ref(c, 7n),
    al_vec_ref(c, 8n),
    al_vec_ref(c, 9n),
    al_vec_ref(c, 10n),
    al_vec_ref(c, 11n),
    al_vec_ref(c, 12n),
    al_vec_ref(c, 13n),
    al_vec_ref(c, 14n),
    al_vec_ref(c, 15n),
    al_vec_ref(c, 16n),
    al_vec_ref(c, 17n),
    lamId,
    liftedFns,
    al_vec_ref(c, 20n),
    al_vec_ref(c, 21n),
    al_vec_ref(c, 22n),
    al_vec_ref(c, 23n),
    al_vec_ref(c, 24n),
    al_vec_ref(c, 25n),
    al_vec_ref(c, 26n)
  ]);
}

/**
 * Construct a fresh per-function lowering state for a lifted `lambda` while sharing module data and
 * lambda counters.
 */
export function xaAirLStMkLam(st: unknown, lamName: unknown, arity: unknown, retcnt: unknown, fnSigs0: unknown, rguards: unknown, selfTgt: unknown, pguards: unknown, nlamId: unknown, sq: unknown, root0: unknown, used0: unknown): unknown {
  const c = al_vec_ref(st, 4n);
  return [
    0n,
    null,
    null,
    null,
    [
      lamName,
      arity,
      retcnt,
      fnSigs0,
      al_vec_ref(c, 4n),
      al_vec_ref(c, 5n),
      al_vec_ref(c, 6n),
      0n,
      used0,
      null,
      0n,
      null,
      0n,
      al_vec_ref(c, 13n),
      rguards,
      cons(selfTgt, pguards),
      al_vec_ref(c, 16n),
      null,
      nlamId,
      al_vec_ref(c, 19n),
      sq,
      null,
      new Map(),
      0n,
      root0,
      null,
      al_vec_ref(c, 26n)
    ]
  ];
}

/**
 * Restore the enclosing function's lowering state after compiling a lambda, merging back data,
 * signatures, and lifted lambdas.
 */
export function xaAirLStRestoreLam(st: unknown, stEnd: unknown, fnSigs1: unknown, nlifted: unknown): unknown {
  const c = al_vec_ref(st, 4n);
  return xaAirLStWithCold(st, [
    al_vec_ref(c, 0n),
    al_vec_ref(c, 1n),
    al_vec_ref(c, 2n),
    fnSigs1,
    xaAirLStDatatbl(stEnd),
    xaAirLStDatarev(stEnd),
    xaAirLStDataid(stEnd),
    al_vec_ref(c, 7n),
    al_vec_ref(c, 8n),
    al_vec_ref(c, 9n),
    al_vec_ref(c, 10n),
    al_vec_ref(c, 11n),
    al_vec_ref(c, 12n),
    al_vec_ref(c, 13n),
    al_vec_ref(c, 14n),
    al_vec_ref(c, 15n),
    al_vec_ref(c, 16n),
    al_vec_ref(c, 17n),
    xaAirLStLamid(stEnd),
    nlifted,
    al_vec_ref(c, 20n),
    al_vec_ref(c, 21n),
    al_vec_ref(c, 22n),
    al_vec_ref(c, 23n),
    al_vec_ref(c, 24n),
    al_vec_ref(c, 25n),
    al_vec_ref(c, 26n)
  ]);
}

/** Zero-allocation decimal string for SSA indices 64..127 (binary dispatch into static RO-data). */
// local
function xaAirLNumStrHi(vid: bigint): string {
  if ((vid < 96n)) {
    if ((vid < 80n)) {
      if ((vid < 72n)) {
        switch (vid) {
          case 64n:
          {
            return "64";
          }
          case 65n:
          {
            return "65";
          }
          case 66n:
          {
            return "66";
          }
          case 67n:
          {
            return "67";
          }
          case 68n:
          {
            return "68";
          }
          case 69n:
          {
            return "69";
          }
          case 70n:
          {
            return "70";
          }
          default:
          {
            return "71";
          }
        }
      } else {
        switch (vid) {
          case 72n:
          {
            return "72";
          }
          case 73n:
          {
            return "73";
          }
          case 74n:
          {
            return "74";
          }
          case 75n:
          {
            return "75";
          }
          case 76n:
          {
            return "76";
          }
          case 77n:
          {
            return "77";
          }
          case 78n:
          {
            return "78";
          }
          default:
          {
            return "79";
          }
        }
      }
    } else if ((vid < 88n)) {
      switch (vid) {
        case 80n:
        {
          return "80";
        }
        case 81n:
        {
          return "81";
        }
        case 82n:
        {
          return "82";
        }
        case 83n:
        {
          return "83";
        }
        case 84n:
        {
          return "84";
        }
        case 85n:
        {
          return "85";
        }
        case 86n:
        {
          return "86";
        }
        default:
        {
          return "87";
        }
      }
    } else {
      switch (vid) {
        case 88n:
        {
          return "88";
        }
        case 89n:
        {
          return "89";
        }
        case 90n:
        {
          return "90";
        }
        case 91n:
        {
          return "91";
        }
        case 92n:
        {
          return "92";
        }
        case 93n:
        {
          return "93";
        }
        case 94n:
        {
          return "94";
        }
        default:
        {
          return "95";
        }
      }
    }
  } else if ((vid < 112n)) {
    if ((vid < 104n)) {
      switch (vid) {
        case 96n:
        {
          return "96";
        }
        case 97n:
        {
          return "97";
        }
        case 98n:
        {
          return "98";
        }
        case 99n:
        {
          return "99";
        }
        case 100n:
        {
          return "100";
        }
        case 101n:
        {
          return "101";
        }
        case 102n:
        {
          return "102";
        }
        default:
        {
          return "103";
        }
      }
    } else {
      switch (vid) {
        case 104n:
        {
          return "104";
        }
        case 105n:
        {
          return "105";
        }
        case 106n:
        {
          return "106";
        }
        case 107n:
        {
          return "107";
        }
        case 108n:
        {
          return "108";
        }
        case 109n:
        {
          return "109";
        }
        case 110n:
        {
          return "110";
        }
        default:
        {
          return "111";
        }
      }
    }
  } else if ((vid < 120n)) {
    switch (vid) {
      case 112n:
      {
        return "112";
      }
      case 113n:
      {
        return "113";
      }
      case 114n:
      {
        return "114";
      }
      case 115n:
      {
        return "115";
      }
      case 116n:
      {
        return "116";
      }
      case 117n:
      {
        return "117";
      }
      case 118n:
      {
        return "118";
      }
      default:
      {
        return "119";
      }
    }
  } else {
    switch (vid) {
      case 120n:
      {
        return "120";
      }
      case 121n:
      {
        return "121";
      }
      case 122n:
      {
        return "122";
      }
      case 123n:
      {
        return "123";
      }
      case 124n:
      {
        return "124";
      }
      case 125n:
      {
        return "125";
      }
      case 126n:
      {
        return "126";
      }
      default:
      {
        return "127";
      }
    }
  }
}

/** Zero-allocation decimal string for small SSA indices 0..127 (binary dispatch into static RO-data), else `number-to-string`. */
// local
function xaAirLNumStr(vid: bigint): string {
  if (((vid < 0n) || (vid >= 128n))) {
    return numberToString(vid);
  } else if ((vid >= 64n)) {
    return xaAirLNumStrHi(vid);
  } else if ((vid < 32n)) {
    if ((vid < 16n)) {
      if ((vid < 8n)) {
        switch (vid) {
          case 0n:
          {
            return "0";
          }
          case 1n:
          {
            return "1";
          }
          case 2n:
          {
            return "2";
          }
          case 3n:
          {
            return "3";
          }
          case 4n:
          {
            return "4";
          }
          case 5n:
          {
            return "5";
          }
          case 6n:
          {
            return "6";
          }
          default:
          {
            return "7";
          }
        }
      } else {
        switch (vid) {
          case 8n:
          {
            return "8";
          }
          case 9n:
          {
            return "9";
          }
          case 10n:
          {
            return "10";
          }
          case 11n:
          {
            return "11";
          }
          case 12n:
          {
            return "12";
          }
          case 13n:
          {
            return "13";
          }
          case 14n:
          {
            return "14";
          }
          default:
          {
            return "15";
          }
        }
      }
    } else if ((vid < 24n)) {
      switch (vid) {
        case 16n:
        {
          return "16";
        }
        case 17n:
        {
          return "17";
        }
        case 18n:
        {
          return "18";
        }
        case 19n:
        {
          return "19";
        }
        case 20n:
        {
          return "20";
        }
        case 21n:
        {
          return "21";
        }
        case 22n:
        {
          return "22";
        }
        default:
        {
          return "23";
        }
      }
    } else {
      switch (vid) {
        case 24n:
        {
          return "24";
        }
        case 25n:
        {
          return "25";
        }
        case 26n:
        {
          return "26";
        }
        case 27n:
        {
          return "27";
        }
        case 28n:
        {
          return "28";
        }
        case 29n:
        {
          return "29";
        }
        case 30n:
        {
          return "30";
        }
        default:
        {
          return "31";
        }
      }
    }
  } else if ((vid < 48n)) {
    if ((vid < 40n)) {
      switch (vid) {
        case 32n:
        {
          return "32";
        }
        case 33n:
        {
          return "33";
        }
        case 34n:
        {
          return "34";
        }
        case 35n:
        {
          return "35";
        }
        case 36n:
        {
          return "36";
        }
        case 37n:
        {
          return "37";
        }
        case 38n:
        {
          return "38";
        }
        default:
        {
          return "39";
        }
      }
    } else {
      switch (vid) {
        case 40n:
        {
          return "40";
        }
        case 41n:
        {
          return "41";
        }
        case 42n:
        {
          return "42";
        }
        case 43n:
        {
          return "43";
        }
        case 44n:
        {
          return "44";
        }
        case 45n:
        {
          return "45";
        }
        case 46n:
        {
          return "46";
        }
        default:
        {
          return "47";
        }
      }
    }
  } else if ((vid < 56n)) {
    switch (vid) {
      case 48n:
      {
        return "48";
      }
      case 49n:
      {
        return "49";
      }
      case 50n:
      {
        return "50";
      }
      case 51n:
      {
        return "51";
      }
      case 52n:
      {
        return "52";
      }
      case 53n:
      {
        return "53";
      }
      case 54n:
      {
        return "54";
      }
      default:
      {
        return "55";
      }
    }
  } else {
    switch (vid) {
      case 56n:
      {
        return "56";
      }
      case 57n:
      {
        return "57";
      }
      case 58n:
      {
        return "58";
      }
      case 59n:
      {
        return "59";
      }
      case 60n:
      {
        return "60";
      }
      case 61n:
      {
        return "61";
      }
      case 62n:
      {
        return "62";
      }
      default:
      {
        return "63";
      }
    }
  }
}

/** Scan forward from the value counter until finding a prefixed SSA name absent from the reserved set. */
export function xaAirLFreshValLoop(pfx: unknown, vid: unknown, used: unknown): unknown {
  const cand = (pfx + xaAirLNumStr(vid));
  if (((used === null) || (al_bool(used.has(cand)) === null))) {
    return cons(cand, al_wrap((vid + 1n)));
  } else {
    return xaAirLFreshValLoop(pfx, al_wrap((vid + 1n)), used);
  }
}

/** Allocate a single fresh SSA variable name and advance the lowering state's value counter. */
export function xaAirLFreshVal(pfx: unknown, st: unknown): unknown {
  const r = xaAirLFreshValLoop(pfx, xaAirLStVid(st), xaAirLStUsed(st));
  return cons(head(r), xaAirLStSetVidOnly(st, tail(r)));
}

/** Allocate a sequence of fresh SSA variable names for multi-value destinations or block parameters. */
export function xaAirLFreshValsLoop(pfx: unknown, n: unknown, st: unknown, acc: unknown): unknown {
  if ((n <= 0n)) {
    return cons(reverse(acc), st);
  } else {
    const vr = xaAirLFreshVal(pfx, st);
    return xaAirLFreshValsLoop(pfx, al_wrap((n - 1n)), tail(vr), cons(head(vr), acc));
  }
}

/** Allocate a fresh basic-block label and advance the lowering state's block counter. */
export function xaAirLFreshBlk(pfx: unknown, st: unknown): unknown {
  const bid = xaAirLStBid(st);
  const nm = (pfx + numberToString(bid));
  const st1 = xaAirLStSetBid(st, al_wrap((bid + 1n)));
  return cons(nm, st1);
}

/** Deduplicate a constant payload into module data, returning an existing label on hit or allocating a new entry. */
export function xaAirLInternData(pfx: unknown, kind: unknown, key: unknown, payload: unknown, st: unknown): unknown {
  const tbl = xaAirLStDatatbl(st);
  const lbl0 = (tbl.get(key) ?? null);
  if ((!(lbl0 === null))) {
    return cons(lbl0, st);
  } else {
    const did = xaAirLStDataid(st);
    const lbl = (pfx + numberToString(did));
    const ntbl = mapPut(tbl, key, lbl);
    const ndata = cons([lbl, kind, payload], xaAirLStDatarev(st));
    const st1 = xaAirLStSetData(st, ntbl, ndata, al_wrap((did + 1n)));
    return cons(lbl, st1);
  }
}

/** Push vector elements `i..n-1` onto the bounded-size traversal stack `stk` tail-recursively. */
export function xaAirLSmallVecPush(v: unknown, i: unknown, n: unknown, stk: unknown): unknown {
  if ((i >= n)) {
    return stk;
  } else {
    return xaAirLSmallVecPush(v, al_wrap((i + 1n)), n, cons(al_vec_ref(v, i), stk));
  }
}

/** Tail-recursively check whether an S-expression datum (pairs and vectors) contains at most `rem` nodes. */
export function xaAirLSmallSexpP(cur: unknown, stk: unknown, rem: unknown): unknown {
  if ((rem <= 0n)) {
    return null;
  } else if (pairp(cur)) {
    return xaAirLSmallSexpP(head(cur), cons(tail(cur), stk), al_wrap((rem - 1n)));
  } else if (vecp(cur)) {
    const n = al_len(cur);
    if ((n >= rem)) {
      return null;
    } else if ((n === 0n)) {
      if ((stk === null)) {
        return true;
      } else {
        return xaAirLSmallSexpP(head(stk), tail(stk), al_wrap((rem - 1n)));
      }
    } else {
      return xaAirLSmallSexpP(al_vec_ref(cur, 0n), xaAirLSmallVecPush(cur, 1n, n, stk), al_wrap((rem - 1n)));
    }
  } else if ((stk === null)) {
    return true;
  } else {
    return xaAirLSmallSexpP(head(stk), tail(stk), al_wrap((rem - 1n)));
  }
}

/** Encode a capability bitmask into AIR `cap` or `caps` instruction attributes (collapsing mask 6 to `fs`). */
export function xaAirLCapsAttrs(mask: unknown): unknown {
  if ((mask === 0n)) {
    return null;
  } else if ((mask === 6n)) {
    return [["cap", "fs"]];
  } else {
    const names = xaAirCapNames(mask);
    if ((pairp(names) && (tail(names) === null))) {
      return [["cap", head(names)]];
    } else {
      return [["caps", mask]];
    }
  }
}

/** Open a new basic block with empty instructions, explicit parameters, and attributes. */
export function xaAirLOpenBlk(bname: unknown, bparams: unknown, battrs: unknown, st: unknown): unknown {
  return xaAirLStSetBlk(st, bname, bparams, null, battrs);
}

/** Append a constructed AIR instruction to the currently open basic block. */
export function xaAirLEmitInst(ins: unknown, st: unknown): unknown {
  return xaAirLStPushInst(st, ins);
}

/** Finalize the open basic block with a terminator, reversing its instructions into program order. */
export function xaAirLCloseBlk(term: unknown, st: unknown): unknown {
  const d = xaAirLStDbg(st);
  const fblk = [
    xaAirLStBname(st),
    xaAirLStBparams(st),
    reverse(xaAirLStBinsts(st)),
    ((d === null) ? term : xaDwsLStampTerm(term, d)),
    xaAirLStBattrs(st)
  ];
  return xaAirLStAddFblk(st, fblk);
}

/** Emit a single-result AIR instruction with a fresh SSA destination and no attributes. */
export function xaAirLEmit1(pfx: unknown, ty: unknown, op: unknown, args: unknown, st: unknown): unknown {
  const vr = xaAirLFreshValLoop(pfx, xaAirLStVid(st), xaAirLStUsed(st));
  const vn = head(vr);
  const ins = xaAirMkInst([[vn, ty]], op, args, null, null, null);
  return cons(vn, xaAirLStSetVidInst(st, tail(vr), ins));
}

/** Emit a single-result AIR instruction with a fresh SSA destination and explicit attributes. */
export function xaAirLEmit1Attrs(pfx: unknown, ty: unknown, op: unknown, args: unknown, attrs: unknown, st: unknown): unknown {
  const vr = xaAirLFreshValLoop(pfx, xaAirLStVid(st), xaAirLStUsed(st));
  const vn = head(vr);
  const ins = xaAirMkInst([[vn, ty]], op, args, null, null, attrs);
  return cons(vn, xaAirLStSetVidInst(st, tail(vr), ins));
}

/** Like xa-air-l-emit1, attaching `facts` to the single destination (e.g. a callee's enforced return kind). */
export function xaAirLEmit1Facts(pfx: unknown, ty: unknown, op: unknown, args: unknown, facts: unknown, st: unknown): unknown {
  const vr = xaAirLFreshValLoop(pfx, xaAirLStVid(st), xaAirLStUsed(st));
  const vn = head(vr);
  const ins = xaAirMkInst([[vn, ty]], op, args, facts, null, null);
  return cons(vn, xaAirLStSetVidInst(st, tail(vr), ins));
}

/** Convert SSA variable names into `(name "val")` instruction destination descriptors. */
export function xaAirLMkDstSpecs(vns: unknown, acc: unknown): unknown {
  if ((vns === null)) {
    return reverse(acc);
  } else {
    return xaAirLMkDstSpecs(tail(vns), cons([head(vns), "val"], acc));
  }
}

/** Emit a multi-value AIR instruction producing multiple fresh `val` SSA destinations. */
export function xaAirLEmitMv(pfx: unknown, n: unknown, op: unknown, args: unknown, attrs: unknown, st: unknown): unknown {
  const vr = xaAirLFreshValsLoop(pfx, n, st, null);
  const vns = head(vr);
  const st1 = tail(vr);
  const dsts = xaAirLMkDstSpecs(vns, null);
  const ins = xaAirMkInst(dsts, op, args, null, null, attrs);
  return cons(vns, xaAirLEmitInst(ins, st1));
}

/** Emit a zero-result side-effecting AIR instruction (e.g. region enter/exit or store). */
export function xaAirLEmit0(op: unknown, args: unknown, st: unknown): unknown {
  return xaAirLEmitInst(xaAirMkInst(null, op, args, null, null, null), st);
}

/**
 * Intern a string literal in module data and emit an `h.const` referencing its label with `(kind string)` fact and
 * `(attr slen N)`, its byte length, which constant-table bounds-check folding (xa-air-opt-kb-fn) reads.
 */
export function xaAirLEmitStrConst(s: unknown, st: unknown): unknown {
  const dr = xaAirLInternData("str_", "string", ("S:" + s), s, st);
  const vr = xaAirLFreshValLoop("v", xaAirLStVid(tail(dr)), xaAirLStUsed(tail(dr)));
  const ins = xaAirMkInst(
    [[head(vr), "val"]],
    "h.const",
    [[sym("imm-data"), head(dr)]],
    [["kind", "string"]],
    null,
    [["slen", al_len(s)]]
  );
  return cons(head(vr), xaAirLStSetVidInst(tail(dr), tail(vr), ins));
}

/** Emit an `h.const` producing the immediate `nil` value. */
export function xaAirLEmitNil(st: unknown): unknown {
  return xaAirLEmit1("v", "val", "h.const", [[sym("imm-nil")]], st);
}

/** Emit an `h.const` producing the immediate `t` value. */
export function xaAirLEmitT(st: unknown): unknown {
  return xaAirLEmit1("v", "val", "h.const", [[sym("imm-t")]], st);
}

/** Emit an immediate `h.const` for 61-bit fixnums, or intern wider integers as `bigint` module data. */
export function xaAirLEmitInt(n: unknown, st: unknown): unknown {
  if (al_truthy(xaAirLFixnumFits(n))) {
    const r = xaAirLEmit1("v", "val", "h.const", [[sym("imm-i"), n]], st);
    return cons(head(r), xaVlinSvPutCi(head(r), n, tail(r)));
  } else {
    const dr = xaAirLInternData("bi_", "bigint", ("B:" + numberToString(n)), n, st);
    return xaAirLEmit1Facts("v", "val", "h.const", [[sym("imm-data"), head(dr)]], [["kind", "bigint"]], tail(dr));
  }
}

/**
 * Intern an `f64` constant in module data and emit an `h.const` referencing its label. No `(kind f64)` fact is
 * attached: a speculative fixed-offset load inside a branch the optimizer has not yet proven dead would then be
 * bounds-checked against the `f64` header window and rejected by `xa-air-verify-mod`.
 */
export function xaAirLEmitF64(f: unknown, st: unknown): unknown {
  const dr = xaAirLInternData("f64_", "f64", ("F:" + f64ToStr(f)), f, st);
  return xaAirLEmit1("v", "val", "h.const", [[sym("imm-data"), head(dr)]], tail(dr));
}

/** True when element x is a list headed by the reader's `__xa_vec_lit` vector-literal marker. */
export function xaAirLVecLitHeadP(x: unknown): boolean {
  return (pairp(x) ? (symbolp(head(x)) ? xaAirLSymEq(head(x), "__xa_vec_lit") : null) : null);
}

/** Push every car of list spine x, then a non-nil improper tail (or embedded `__xa_vec_lit` tail), onto the element worklist. */
export function xaAirLMlSpinePush(x: unknown, work: unknown): unknown {
  if (al_truthy(xaAirLVecLitHeadP(x))) {
    return cons(x, work);
  } else if (pairp(x)) {
    return xaAirLMlSpinePush(tail(x), cons(head(x), work));
  } else if ((x === null)) {
    return work;
  } else {
    return cons(x, work);
  }
}

/** Push the elements of vector v from index i onto acc (the result is the element list reversed). */
export function xaAirLMlVecRev(v: unknown, i: bigint, acc: unknown): unknown {
  if ((i >= al_len(v))) {
    return acc;
  } else {
    return xaAirLMlVecRev(v, al_wrap((i + 1n)), cons(al_vec_ref(v, i), acc));
  }
}

/** Scan a worklist of element-position values for a `(__xa_vec_lit ...)` form inside pairs or vectors. */
export function xaAirLHasVecLitLoop(work: unknown): boolean {
  if ((work === null)) {
    return null;
  } else {
    const x = head(work);
    if (al_truthy(xaAirLVecLitHeadP(x))) {
      return true;
    } else if (pairp(x)) {
      return xaAirLHasVecLitLoop(xaAirLMlSpinePush(x, tail(work)));
    } else if (vecp(x)) {
      return xaAirLHasVecLitLoop(xaAirLMlVecRev(x, 0n, tail(work)));
    } else {
      return xaAirLHasVecLitLoop(tail(work));
    }
  }
}

/** Turn reversed elements into `(v e)` conversion items in source order ahead of work. */
export function xaAirLMlPushRev(rev: unknown, work: unknown): unknown {
  if ((rev === null)) {
    return work;
  } else {
    return xaAirLMlPushRev(tail(rev), cons([sym("v"), head(rev)], work));
  }
}

/** Pop n converted values from vals onto acc (restoring source order); returns (acc . remaining-vals). */
export function xaAirLMlPop(n: bigint, vals: unknown, acc: unknown): unknown {
  if ((n <= 0n)) {
    return cons(acc, vals);
  } else {
    return xaAirLMlPop(al_wrap((n - 1n)), tail(vals), cons(head(vals), acc));
  }
}

/** Walk list spine x collecting its cars reversed and their count (stopping before embedded proper `__xa_vec_lit` tails); returns (rev-cars n tail). */
export function xaAirLMlSpine(x: unknown, rev: unknown, n: bigint): unknown {
  if ((pairp(x) && (!((n > 0n) && al_truthy(xaAirLVecLitHeadP(x)) && al_truthy(xaAirProperListP(x)))))) {
    return xaAirLMlSpine(tail(x), cons(head(x), rev), al_wrap((n + 1n)));
  } else {
    return [rev, n, x];
  }
}

/**
 * Iterative post-order rebuild: `(v x)` converts an element, `(w n)` pops n values into a vector and
 * `(l n tail?)` pops n cars (after the converted improper tail when tail? is set) into a list.
 */
export function xaAirLMlLoop(work: unknown, vals: unknown): unknown {
  if ((work === null)) {
    return head(vals);
  } else {
    const it = head(work);
    const rest = tail(work);
    const tag = head(it);
    if (al_eq(tag, sym("v"))) {
      const x = nth(1n, it);
      if ((al_truthy(xaAirLVecLitHeadP(x)) && al_truthy(xaAirProperListP(x)))) {
        return xaAirLMlLoop(xaAirLMlPushRev(reverse(tail(x)), cons([sym("w"), xaListLen(tail(x))], rest)), vals);
      } else if (pairp(x)) {
        const sp = xaAirLMlSpine(x, null, 0n);
        const tl = nth(2n, sp);
        const hasTl = al_bool((!(tl === null)));
        const rev = (al_truthy(hasTl) ? cons(tl, head(sp)) : head(sp));
        return xaAirLMlLoop(xaAirLMlPushRev(rev, cons([sym("l"), nth(1n, sp), hasTl], rest)), vals);
      } else if (vecp(x)) {
        return xaAirLMlLoop(xaAirLMlPushRev(xaAirLMlVecRev(x, 0n, null), cons([sym("w"), al_len(x)], rest)), vals);
      } else {
        return xaAirLMlLoop(rest, cons(x, vals));
      }
    } else if (al_eq(tag, sym("w"))) {
      const pr = xaAirLMlPop(nth(1n, it), vals, null);
      return xaAirLMlLoop(rest, cons(xaAirListToVec(head(pr)), tail(pr)));
    } else {
      const hasTl = nth(2n, it);
      const tl = (al_truthy(hasTl) ? head(vals) : null);
      const vals1 = (al_truthy(hasTl) ? tail(vals) : vals);
      const pr = xaAirLMlPop(nth(1n, it), vals1, tl);
      return xaAirLMlLoop(rest, cons(head(pr), tail(pr)));
    }
  }
}

/**
 * Materialize every nested `(__xa_vec_lit ...)` form of quoted or vector literal data into a real vector (improper
 * pairs preserved) so module data, `--emit-air` text and alien-air-eval agree with native code; marker-free data is
 * returned unchanged.
 */
export function xaAirLMaterializeVecLits(x: unknown): unknown {
  if (al_truthy(xaAirLHasVecLitLoop([x]))) {
    return xaAirLMlLoop([[sym("v"), x]], null);
  } else {
    return x;
  }
}

/**
 * Emit a quoted cons-list constant keyed by source datum identity `src` (distinct source literals never alias under
 * `eq`, while copies sharing one source datum share its label). No `(kind pair)` fact is attached: speculative tag-5
 * header reads (`rt_b_at`, `vecp`) inside a branch the optimizer has not yet proven dead would then be bounds-checked
 * against the pair window `[-1..15]` and rejected by `xa-air-verify-mod`.
 */
export function xaAirLEmitPairDataSrc(src: unknown, p0: unknown, st: unknown): unknown {
  const p = xaAirLMaterializeVecLits(p0);
  const dr = xaAirLIdentData("pair_", "pair", src, p, st);
  return xaAirLEmit1("v", "val", "h.const", [[sym("imm-data"), head(dr)]], tail(dr));
}

/**
 * Emit a constant vector literal keyed by source datum identity `src` (distinct source literals never alias under
 * `eq`, while copies sharing one source datum share its label) with `(kind vec)` fact.
 */
export function xaAirLEmitVecDataSrc(src: unknown, v0: unknown, st: unknown): unknown {
  const v = xaAirLMaterializeVecLits(v0);
  const dr = xaAirLIdentData("vec_", "vec", src, v, st);
  const r = xaAirLEmit1Facts("v", "val", "h.const", [[sym("imm-data"), head(dr)]], [["kind", "vec"]], tail(dr));
  return cons(head(r), xaVlinSvPutVs(head(r), 104n, al_len(v), tail(r)));
}

/** Emit a constant vector literal keyed by `v0`'s own object identity. */
export function xaAirLEmitVecData(v0: unknown, st: unknown): unknown {
  return xaAirLEmitVecDataSrc(v0, v0, st);
}

/** Emit an `h.const` producing an immediate symbol value. */
export function xaAirLEmitSym(s: unknown, st: unknown): unknown {
  return xaAirLEmit1("v", "val", "h.const", [[sym("imm-sym"), s]], st);
}

/** Materialize a `b1` condition into a boxed Lisp boolean (`t` or `nil`) using a branch diamond and join block. */
export function xaAirLB1ToVal(cvar: unknown, st: unknown): unknown {
  const brt = xaAirLFreshBlk("bt_", st);
  const bt = head(brt);
  const brf = xaAirLFreshBlk("bf_", tail(brt));
  const bf = head(brf);
  const brj = xaAirLFreshBlk("bj_", tail(brf));
  const bj = head(brj);
  const vr = xaAirLFreshVal("b_", tail(brj));
  const rnm = head(vr);
  const st1 = tail(vr);
  const term = xaAirMkTerm(
    "br",
    [[sym("var"), cvar], [sym("blk-ref"), bt, null], [sym("blk-ref"), bf, null]],
    null,
    null
  );
  const st2 = xaAirLCloseBlk(term, st1);
  const st3 = xaAirLOpenBlk(bt, null, null, st2);
  const rt = xaAirLEmitT(st3);
  const st4 = xaAirLCloseBlk(xaAirMkTerm("jump", [[sym("blk-ref"), bj, [[sym("var"), head(rt)]]]], null, null), tail(rt));
  const st5 = xaAirLOpenBlk(bf, null, null, st4);
  const rf = xaAirLEmitNil(st5);
  const __th_1 = xaAirLCloseBlk(xaAirMkTerm("jump", [[sym("blk-ref"), bj, [[sym("var"), head(rf)]]]], null, null), tail(rf));
  const __th_2 = xaAirLOpenBlk(bj, [[rnm, "val", null]], null, __th_1);
  return cons(rnm, __th_2);
}

/** Normalize a list of SSA values to a target arity by truncating or padding trailing slots with `nil`. */
export function xaAirLPadValsLoop(vns: unknown, targetN: unknown, st: unknown, acc: unknown): unknown {
  if ((targetN <= 0n)) {
    return cons(reverse(acc), st);
  } else if (pairp(vns)) {
    return xaAirLPadValsLoop(tail(vns), al_wrap((targetN - 1n)), st, cons(head(vns), acc));
  } else {
    const nr = xaAirLEmitNil(st);
    return xaAirLPadValsLoop(null, al_wrap((targetN - 1n)), tail(nr), cons(head(nr), acc));
  }
}

/** Map a canonical lowercase type annotation name (e.g. `i64`, `str`, `fn`) to its AIR runtime guard kind. */
export function xaAirLGuardKindSym(s: unknown): unknown {
  const low = stringDowncase(s);
  if ((al_equal(low, "i64") || al_equal(low, "fixnum") || al_equal(low, "fix"))) {
    return "fix";
  } else if ((al_equal(low, "int") || al_equal(low, "integer"))) {
    return "int";
  } else if ((al_equal(low, "num") || al_equal(low, "number"))) {
    return "number";
  } else if ((al_equal(low, "str") || al_equal(low, "string"))) {
    return "string";
  } else if ((al_equal(low, "sym") || al_equal(low, "symbol"))) {
    return "symbol";
  } else if ((al_equal(low, "vec") || al_equal(low, "vector"))) {
    return "vec";
  } else if (al_equal(low, "map")) {
    return "map";
  } else if (al_equal(low, "pair")) {
    return "pair";
  } else if (al_equal(low, "list")) {
    return "list";
  } else if ((al_equal(low, "f64") || al_equal(low, "float"))) {
    return "f64";
  } else if (al_equal(low, "pid")) {
    return "pid";
  } else if (al_equal(low, "slice")) {
    return "slice";
  } else if (al_equal(low, "strbuf")) {
    return "strbuf";
  } else if ((al_equal(low, "ext-bytes") || al_equal(low, "mut-bytes"))) {
    return low;
  } else if ((al_equal(low, "closure") || al_equal(low, "fn") || al_equal(low, "function"))) {
    return "closure";
  } else if ((al_equal(low, "f64-vec") ||
    al_equal(low, "i64-vec") ||
    al_equal(low, "f32-vec") ||
    al_equal(low, "i32-vec") ||
    al_equal(low, "u8-vec") ||
    al_equal(low, "bigint") ||
    al_equal(low, "future") ||
    al_equal(low, "cell") ||
    al_equal(low, "hnode") ||
    al_equal(low, "raw-f64-struct") ||
    al_equal(low, "raw-i64-struct"))) {
    return low;
  } else {
    return null;
  }
}

/**
 * Extract an AIR guard kind from a parameter or return type annotation (stripping leading `!` and
 * handling compound heads).
 */
export function xaAirLGuardKind(typ: unknown): unknown {
  if (symbolp(typ)) {
    const s = symbolToString(typ);
    if (((al_len(s) > 1n) && (al_at(s, 0n) === 33n))) {
      return xaAirLGuardKindSym(al_sub(s, 1n, al_len(s)));
    } else {
      return xaAirLGuardKindSym(s);
    }
  } else if (stringp(typ)) {
    return xaAirLGuardKindSym(typ);
  } else if ((pairp(typ) && al_truthy(xaAirProperListP(typ)) && symbolp(head(typ)))) {
    const hs = stringDowncase(symbolToString(head(typ)));
    if (al_equal(hs, "pair")) {
      return "pair";
    } else if (al_equal(hs, "list")) {
      return "list";
    } else if ((al_equal(hs, "vec") || al_equal(hs, "vector") || al_equal(hs, "!vec"))) {
      return "vec";
    } else if ((al_equal(hs, "map") || al_equal(hs, "!map"))) {
      return "map";
    } else if (al_equal(hs, "future")) {
      return "future";
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Check whether a parameter name can serve directly as an AIR SSA identifier without alpha-renaming. */
export function xaAirLValidSsaNmP(nm: unknown): unknown {
  return (
    stringp(nm) &&
    (
      al_bool((al_len(nm) > 0n)) &&
      (
        al_bool((!(al_equal(nm, "t")))) &&
        (
          al_bool((!(al_equal(nm, "nil")))) &&
          al_bool((!(xaAirValIdentStr(stringToSymbol(nm)) === null)))
        )
      )
    )
  );
}

/**
 * Synthesize a collision-free `p_<raw>_<idx>` SSA identifier for a parameter whose source name is not
 * valid in AIR.
 */
export function xaAirLFreshParamName(rawNm: unknown, idx: unknown, seen: unknown): unknown {
  const cand = xaCat4("p_", rawNm, "_", numberToString(idx));
  if ((al_truthy(xaAirLValidSsaNmP(cand)) && (xaSbHasP(cand, seen) === null))) {
    return cons(cand, al_wrap((idx + 1n)));
  } else {
    return xaAirLFreshParamName(rawNm, al_wrap((idx + 1n)), seen);
  }
}

/** Extract an Alien source variable name from a symbol (allowing the empty symbol `||`). */
export function xaAirLVarSymStr(x: unknown): unknown {
  if (symbolp(x)) {
    return symbolToString(x);
  } else {
    return null;
  }
}

/** Parse a single untyped `x` or typed `(x Type)` parameter form into `(name . guard-kind)`. */
export function xaAirLParseParam(p: unknown): unknown {
  if (symbolp(p)) {
    const nm = xaAirLVarSymStr(p);
    if ((nm === null)) {
      return xaAirErr("air-lower: invalid parameter name");
    } else {
      return xaAirOk(cons(nm, null));
    }
  } else if ((pairp(p) && al_truthy(xaAirProperListP(p)) && (xaListLen(p) >= 2n))) {
    const nm = xaAirLVarSymStr(head(p));
    if ((nm === null)) {
      return xaAirErr("air-lower: invalid typed parameter name");
    } else {
      return xaAirOk(cons(nm, xaAirLGuardKind(nth(1n, p))));
    }
  } else {
    return xaAirErr("air-lower: malformed parameter");
  }
}

/** Validate parameter forms in order, rejecting malformed entries and duplicate names. */
export function xaAirLParseParamsCollect(ps: unknown, seen: unknown, rawsRev: unknown): unknown {
  if ((ps === null)) {
    return xaAirOk(cons(reverse(rawsRev), seen));
  } else {
    const pr = xaAirLParseParam(head(ps));
    if (al_truthy(xaAirErrP(pr))) {
      return pr;
    } else {
      const nm = head(tail(pr));
      const gk = tail(tail(pr));
      if (al_truthy(xaSbHasP(nm, seen))) {
        return xaAirErr(("air-lower: duplicate parameter " + nm));
      } else {
        return xaAirLParseParamsCollect(tail(ps), xaSbPut(nm, true, seen), cons(cons(nm, gk), rawsRev));
      }
    }
  }
}

/** Assign valid AIR SSA identifiers to parsed parameters while preserving their guard kinds and raw source names. */
export function xaAirLFinalizeParamsLoop(raws: unknown, seen: unknown, idx: unknown, pacc: unknown, gacc: unknown, rnacc: unknown): unknown {
  if ((raws === null)) {
    return [reverse(pacc), reverse(gacc), reverse(rnacc)];
  } else {
    const it = head(raws);
    const rawNm = head(it);
    const gk = tail(it);
    if (al_truthy(xaAirLValidSsaNmP(rawNm))) {
      return xaAirLFinalizeParamsLoop(tail(raws), seen, idx, cons([rawNm, "val", null], pacc), cons(gk, gacc), cons(rawNm, rnacc));
    } else {
      const fr = xaAirLFreshParamName(rawNm, idx, seen);
      const ssaNm = head(fr);
      return xaAirLFinalizeParamsLoop(tail(raws), xaSbPut(ssaNm, true, seen), tail(fr), cons([ssaNm, "val", null], pacc), cons(gk, gacc), cons(rawNm, rnacc));
    }
  }
}

/** Parse a parameter list into `(ssa-params guard-kinds raw-names)` ready for entry block construction. */
export function xaAirLParseParamsFull(ps: unknown): unknown {
  const cr = xaAirLParseParamsCollect(ps, new Map(), null);
  if (al_truthy(xaAirErrP(cr))) {
    return cr;
  } else {
    const raws = head(tail(cr));
    const seen = tail(tail(cr));
    return xaAirOk(xaAirLFinalizeParamsLoop(raws, seen, 0n, null, null, null));
  }
}

/** Parse a parameter list and return only the `(ssa-params . guard-kinds)` projection. */
export function xaAirLParseParamsLoop(ps: unknown, seen: unknown, acc: unknown, gacc: unknown): unknown {
  const fr = xaAirLParseParamsFull(ps);
  if (al_truthy(xaAirErrP(fr))) {
    return fr;
  } else {
    return xaAirOk(cons(nth(0n, tail(fr)), nth(1n, tail(fr))));
  }
}

/** Parse a single `!cap` symbol into its capability bitmask, rejecting removed `!pure` and unknown caps. */
export function xaAirLParseOneCap(sym_2: unknown): unknown {
  if ((!al_truthy(xaAirLBangSymP(sym_2)))) {
    return xaAirErr(("air-lower: invalid capability annotation " + al_str(sym_2)));
  } else {
    const raw = symbolToString(sym_2);
    const low = stringDowncase(al_sub(raw, 1n, al_len(raw)));
    const bit = xaAirCapBit(low);
    if (al_equal(low, "pure")) {
      return xaAirErr("air-lower: !pure is removed; functions are pure by default");
    } else if ((bit === 0n)) {
      return xaAirErr(("air-lower: unknown capability " + raw));
    } else {
      return xaAirOk(bit);
    }
  }
}

/** Combine a list of `!cap` capability symbols into a bitwise-OR capability mask. */
export function xaAirLParseCapList(xs: unknown, mask: unknown): unknown {
  if ((xs === null)) {
    return xaAirOk(mask);
  } else {
    const cr = xaAirLParseOneCap(head(xs));
    if (al_truthy(xaAirErrP(cr))) {
      return cr;
    } else {
      return xaAirLParseCapList(tail(xs), (mask | tail(cr)));
    }
  }
}

/** Parse either a single `!cap` annotation or a non-empty list of capability annotations into a bitmask. */
export function xaAirLParseCaps(c0: unknown): unknown {
  if (symbolp(c0)) {
    return xaAirLParseOneCap(c0);
  } else if ((pairp(c0) && al_truthy(xaAirProperListP(c0)))) {
    if ((c0 === null)) {
      return xaAirErr("air-lower: empty capability list");
    } else {
      return xaAirLParseCapList(c0, 0n);
    }
  } else {
    return xaAirErr("air-lower: malformed capability spec");
  }
}

/** Drop leading `requires`, `ensures`, and `decreases` contract clauses before lowering a function body. */
export function xaAirLStripContracts(body: unknown): unknown {
  if ((pairp(body) && pairp(tail(body)))) {
    const hn = xaAirLHeadName(head(body));
    if ((al_equal(hn, "requires") || al_equal(hn, "ensures") || al_equal(hn, "decreases"))) {
      return xaAirLStripContracts(tail(body));
    } else {
      return body;
    }
  } else {
    return body;
  }
}

/** Determine the declared return-value count from a return type (`(values ...)` arity or 1). */
export function xaAirLRetCountFromType(rawret: unknown): unknown {
  if ((pairp(rawret) &&
    al_truthy(xaAirProperListP(rawret)) &&
    al_truthy(xaAirLSymEq(head(rawret), "values")))) {
    return xaListLen(tail(rawret));
  } else {
    return 1n;
  }
}

/** Map a list of `(values ...)` return types to guard kinds, returning nil when none require runtime checks. */
export function xaAirLRetGuardsList(ts: unknown, hasAny: unknown, acc: unknown): unknown {
  if ((ts === null)) {
    if (al_truthy(hasAny)) {
      return reverse(acc);
    } else {
      return null;
    }
  } else {
    const gk = xaAirLGuardKind(head(ts));
    return xaAirLRetGuardsList(tail(ts), (al_truthy(hasAny) ? hasAny : al_bool((!(gk === null)))), cons(gk, acc));
  }
}

/** Extract per-slot return guard kinds from a scalar or `(values ...)` return type annotation. */
export function xaAirLRetGuardsFromType(rawret: unknown): unknown {
  if ((pairp(rawret) &&
    al_truthy(xaAirProperListP(rawret)) &&
    al_truthy(xaAirLSymEq(head(rawret), "values")))) {
    return xaAirLRetGuardsList(tail(rawret), null, null);
  } else {
    const gk = xaAirLGuardKind(rawret);
    if ((gk === null)) {
      return null;
    } else {
      return [gk];
    }
  }
}

/** Parse a `let`/`let*` binding (`(x e)`, `((x T) e)`, or `(x !T e)`) into `(name rhs-expr)`. */
export function xaAirLLetBindName(b: unknown): unknown {
  if ((!pairp(b))) {
    return null;
  } else {
    const b1 = tail(b);
    if ((!pairp(b1))) {
      return null;
    } else {
      const b2 = tail(b1);
      const hd = head(b);
      if ((b2 === null)) {
        if (symbolp(hd)) {
          return [symbolToString(hd), head(b1)];
        } else if ((pairp(hd) && symbolp(head(hd)) && al_truthy(xaAirProperListP(tail(hd))))) {
          return [symbolToString(head(hd)), head(b1)];
        } else {
          return null;
        }
      } else if ((pairp(b2) && (tail(b2) === null) && symbolp(hd) && al_truthy(xaAirLBangSymP(head(b1))))) {
        return [symbolToString(hd), head(b2)];
      } else {
        return null;
      }
    }
  }
}

/** Recognize special forms that are lowered structurally rather than called as ordinary functions or `->>` steps. */
export function xaAirLSpecialFormP(hn: unknown): unknown {
  return (
    al_equal(hn, "quote") ||
    (
      al_equal(hn, "__xa_vec_lit") ||
      (
        al_equal(hn, "__xa_uniq") ||
        (
          al_equal(hn, "__xa_while") ||
          (
            al_equal(hn, "__xa_setq") ||
            (
              al_equal(hn, "__xa_raw_f64_struct") ||
              (
                al_equal(hn, "__xa_raw_f64_ref") ||
                (
                  al_equal(hn, "__xa_raw_i64_struct") ||
                  (
                    al_equal(hn, "__xa_raw_i64_ref") ||
                    (
                      al_equal(hn, "__xa_plain_vec_p") ||
                      (
                        al_equal(hn, "__xa_raw_f64_struct_p") ||
                        (
                          al_equal(hn, "__xa_raw_i64_struct_p") ||
                          (
                            al_equal(hn, "__xa_lam_ret") ||
                            (
                              al_equal(hn, "lambda") ||
                              (
                                al_equal(hn, "->>") ||
                                (
                                  al_equal(hn, "progn") ||
                                  (
                                    al_equal(hn, "let") ||
                                    (
                                      al_equal(hn, "let*") ||
                                      (
                                        al_equal(hn, "if") ||
                                        (
                                          al_equal(hn, "cond") ||
                                          (
                                            al_equal(hn, "case") ||
                                            (
                                              al_equal(hn, "and") ||
                                              (
                                                al_equal(hn, "or") ||
                                                (
                                                  al_equal(hn, "values") ||
                                                  (
                                                    al_equal(hn, "mv-let") ||
                                                    (
                                                      al_equal(hn, "bind") ||
                                                      (
                                                        al_equal(hn, "with-arena") ||
                                                        (
                                                          al_equal(hn, "catch-return") ||
                                                          (
                                                            al_equal(hn, "return-val") ||
                                                            (
                                                              al_equal(hn, "def") ||
                                                              (
                                                                al_equal(hn, "def-") ||
                                                                (al_equal(hn, "defun") || (al_equal(hn, "defun-local") || al_equal(hn, "export")))
                                                              )
                                                            )
                                                          )
                                                        )
                                                      )
                                                    )
                                                  )
                                                )
                                              )
                                            )
                                          )
                                        )
                                      )
                                    )
                                  )
                                )
                              )
                            )
                          )
                        )
                      )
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

/** Push every expression in a list onto the return-count analysis worklist with the same mode and environment. */
export function xaAirLPushAllMode(exprs: unknown, mode: unknown, env: unknown, inCatch: unknown, stk: unknown): unknown {
  if ((exprs === null)) {
    return stk;
  } else {
    return xaAirLPushAllMode(tail(exprs), mode, env, inCatch, cons([mode, head(exprs), env, inCatch], stk));
  }
}

/**
 * Push a sequential body onto the return-count worklist, analyzing only the tail form in `mode` (and
 * non-tail forms when inside `catch-return`).
 */
export function xaAirLPushSeqMode(exprs: unknown, mode: unknown, env: unknown, inCatch: unknown, stk: unknown): unknown {
  if ((exprs === null)) {
    return stk;
  } else if ((tail(exprs) === null)) {
    return cons([mode, head(exprs), env, inCatch], stk);
  } else if (al_truthy(inCatch)) {
    return xaAirLPushSeqMode(tail(exprs), mode, env, inCatch, cons([sym("scan-ret"), head(exprs), env, true], stk));
  } else {
    return xaAirLPushSeqMode(tail(exprs), mode, env, inCatch, stk);
  }
}

/** Add all names bound by a `let` binding list into a lexical shadowing set. */
export function xaAirLBindLetNames(bs: unknown, env: unknown): unknown {
  if ((bs === null)) {
    return env;
  } else {
    const bn = xaAirLLetBindName(head(bs));
    if ((bn === null)) {
      return xaAirLBindLetNames(tail(bs), env);
    } else {
      return xaAirLBindLetNames(tail(bs), xaSbPut(head(bn), true, env));
    }
  }
}

/** Add a list of symbol names (e.g. `mv-let`/`bind` targets) into a lexical shadowing set. */
export function xaAirLBindSymNames(vs: unknown, env: unknown): unknown {
  if ((vs === null)) {
    return env;
  } else {
    const nm = xaAirLVarSymStr(head(vs));
    if ((nm === null)) {
      return xaAirLBindSymNames(tail(vs), env);
    } else {
      return xaAirLBindSymNames(tail(vs), xaSbPut(nm, true, env));
    }
  }
}

/**
 * Walk `let`/`let*` bindings for return-count inference, scanning RHS forms inside `catch-return` and
 * updating sequential shadowing.
 */
export function xaAirLPushLetBinds(bs: unknown, seqP: unknown, modeRhs: unknown, env: unknown, inCatch: unknown, stk: unknown): unknown {
  if ((bs === null)) {
    return cons(env, stk);
  } else {
    const bn = xaAirLLetBindName(head(bs));
    const s1 = (
      (al_truthy(inCatch) && (!(bn === null)))
        ? cons([sym("scan-ret"), nth(1n, bn), env, true], stk)
        : stk
    );
    const nenv = ((al_truthy(seqP) && (!(bn === null))) ? xaSbPut(head(bn), true, env) : env);
    return xaAirLPushLetBinds(tail(bs), seqP, modeRhs, nenv, inCatch, s1);
  }
}

/** Push `cond` test and body expressions onto the return-count inference worklist. */
export function xaAirLPushCondClauses(cls: unknown, mode: unknown, env: unknown, inCatch: unknown, stk: unknown): unknown {
  if ((cls === null)) {
    return stk;
  } else {
    const cl = head(cls);
    if ((!(pairp(cl) && al_truthy(xaAirProperListP(cl))))) {
      return xaAirLPushCondClauses(tail(cls), mode, env, inCatch, stk);
    } else {
      const tst = head(cl);
      const cbdy = tail(cl);
      if ((cbdy === null)) {
        return xaAirLPushCondClauses(tail(cls), mode, env, inCatch, cons([mode, tst, env, inCatch], stk));
      } else {
        const __th_1 = (al_truthy(inCatch) ? cons([sym("scan-ret"), tst, env, true], stk) : stk);
        const __th_2 = xaAirLPushSeqMode(cbdy, mode, env, inCatch, __th_1);
        return xaAirLPushCondClauses(tail(cls), mode, env, inCatch, __th_2);
      }
    }
  }
}

/** Push `case` clause bodies onto the return-count worklist and track whether any clause has an empty body. */
export function xaAirLPushCaseClauses(cls: unknown, mode: unknown, env: unknown, inCatch: unknown, stk: unknown, hasEmpty: unknown): unknown {
  if ((cls === null)) {
    return cons(hasEmpty, stk);
  } else {
    const cl = head(cls);
    if ((!(pairp(cl) && al_truthy(xaAirProperListP(cl))))) {
      return xaAirLPushCaseClauses(tail(cls), mode, env, inCatch, stk, hasEmpty);
    } else {
      const cbdy = tail(cl);
      if ((cbdy === null)) {
        return xaAirLPushCaseClauses(tail(cls), mode, env, inCatch, stk, true);
      } else {
        return xaAirLPushCaseClauses(tail(cls), mode, env, inCatch, xaAirLPushSeqMode(cbdy, mode, env, inCatch, stk), hasEmpty);
      }
    }
  }
}

/** Inside `catch-return`, queue non-final `->>` step arguments for `return-val` scanning. */
export function xaAirLPushThreadNonlast(steps: unknown, env: unknown, stk: unknown): unknown {
  if (((steps === null) || (tail(steps) === null))) {
    return stk;
  } else {
    const s = head(steps);
    const s1 = (
      (pairp(s) && al_truthy(xaAirProperListP(s)))
        ? xaAirLPushAllMode(tail(s), sym("scan-ret"), env, true, stk)
        : stk
    );
    return xaAirLPushThreadNonlast(tail(steps), env, s1);
  }
}

/**
 * A negative inferred count describes a function whose actual result arity
 * follows its tail callee. Its AIR signature reserves up to eight value lanes.
 */
export function xaAirLRetcntCapacity(rc: unknown): unknown {
  if ((rc < 0n)) {
    return 8n;
  } else {
    return rc;
  }
}

/**
 * Query either the scalar arities used during the module fixpoint or a read-only signature table view.
 * The latter avoids projecting the whole module before inferring each lambda or return-val expression.
 */
// local
function xaAirLRetcntGet(name: unknown, arities: unknown): unknown {
  if (pairp(arities)) {
    return nth(1n, xaSbGetVal(name, head(arities)));
  } else {
    return xaSbGetVal(name, arities);
  }
}

/** Test membership independently of the result count, preserving catch-return's unknown-callee rules. */
// local
function xaAirLRetcntHasP(name: unknown, arities: unknown): unknown {
  return xaSbHasP(name, (pairp(arities) ? head(arities) : arities));
}

/** Look up the inferred return-value count of a call target, returning -1 for dynamic/higher-order callees. */
export function xaAirLInferCallRetcnt(hn: unknown, env: unknown, fnRetMap: unknown): unknown {
  const aliasP = ((!(hn === null)) ? xaBiAliasP(hn) : null);
  const name = (al_truthy(aliasP) ? xaBiName(hn) : hn);
  const lexicalP = ((!al_truthy(aliasP)) ? ((!(name === null)) ? xaSbHasP(name, env) : null) : null);
  const rc = (
    (al_truthy(aliasP) || al_truthy(lexicalP) || (name === null))
      ? null
      : xaAirLRetcntGet(name, fnRetMap)
  );
  if ((!(rc === null))) {
    return rc;
  } else if (((!al_truthy(lexicalP)) && al_equal(name, "ffi-f64-dot-norm-ptr"))) {
    return 2n;
  } else if (((name === null) || al_truthy(lexicalP) || al_equal(name, "funcall") || al_equal(name, "apply"))) {
    return -1n;
  } else {
    return 1n;
  }
}

/** Infer the return-value count of a call with arguments, resolving unshadowed known-fn/builtin `funcall`/`apply` targets. */
export function xaAirLInferCallRetcntArgs(hn: unknown, args: unknown, env: unknown, fnRetMap: unknown): unknown {
  const aliasP = ((!(hn === null)) ? xaBiAliasP(hn) : null);
  const name = (al_truthy(aliasP) ? xaBiName(hn) : hn);
  const lexicalP = ((!al_truthy(aliasP)) ? ((!(name === null)) ? xaSbHasP(name, env) : null) : null);
  const rc = (
    (al_truthy(aliasP) || al_truthy(lexicalP) || (name === null))
      ? null
      : xaAirLRetcntGet(name, fnRetMap)
  );
  if ((!(rc === null))) {
    return rc;
  } else if (((!al_truthy(lexicalP)) && al_equal(name, "ffi-f64-dot-norm-ptr"))) {
    return 2n;
  } else if (((!al_truthy(lexicalP)) && (al_equal(name, "funcall") || al_equal(name, "apply")))) {
    if ((pairp(args) && symbolp(head(args)) && (!(head(args) === null)) && (!(al_eq(head(args), true))))) {
      const tnm = symbolToString(head(args));
      const tAlias = xaBiAliasP(tnm);
      const tBase = (al_truthy(tAlias) ? xaBiName(tnm) : tnm);
      if ((al_equal(tBase, "funcall") || al_equal(tBase, "apply"))) {
        return -1n;
      } else if (((!al_truthy(tAlias)) && al_truthy(xaSbHasP(tBase, env)))) {
        return -1n;
      } else if (((!al_truthy(tAlias)) && al_truthy(xaAirLRetcntHasP(tBase, fnRetMap)))) {
        return xaAirLRetcntGet(tBase, fnRetMap);
      } else if (al_equal(tBase, "ffi-f64-dot-norm-ptr")) {
        return 2n;
      } else if (al_truthy(xaAirLBuiltinSymP(tBase))) {
        return 1n;
      } else {
        return -1n;
      }
    } else {
      return -1n;
    }
  } else if (((name === null) || al_truthy(lexicalP))) {
    return -1n;
  } else {
    return 1n;
  }
}

/** Threaded pipeline arity handling for the return count worklist, resolving the final step call in tail position. */
// local
function xaAirLInferRetcntThread(mode: unknown, args: unknown, env: unknown, inCatch: unknown, rem: unknown, fnRetMap: unknown, hasMv: unknown, maxCnt: unknown): unknown {
  if ((args === null)) {
    return xaAirLInferRetcntLoop(rem, fnRetMap, hasMv, maxCnt);
  } else {
    const init = head(args);
    const steps = tail(args);
    if ((steps === null)) {
      return xaAirLInferRetcntLoop(cons([mode, init, env, inCatch], rem), fnRetMap, hasMv, maxCnt);
    } else {
      const s1 = (al_truthy(inCatch) ? cons([sym("scan-ret"), init, env, true], rem) : rem);
      const s2 = (al_truthy(inCatch) ? xaAirLPushThreadNonlast(steps, env, s1) : s1);
      const ls = head(reverse(steps));
      const s3 = (
        (al_truthy(inCatch) && pairp(ls) && al_truthy(xaAirProperListP(ls)))
          ? xaAirLPushAllMode(tail(ls), sym("scan-ret"), env, true, s2)
          : s2
      );
      const lhn = (symbolp(ls) ? symbolToString(ls) : ((pairp(ls) && al_truthy(xaAirProperListP(ls)) && symbolp(head(ls))) ? symbolToString(head(ls)) : null));
      if ((!(al_eq(mode, sym("tail"))))) {
        return xaAirLInferRetcntLoop(s3, fnRetMap, hasMv, maxCnt);
      } else {
        const rc = xaAirLInferCallRetcnt(lhn, env, fnRetMap);
        if ((rc < 0n)) {
          return -1n;
        } else if ((rc === 1n)) {
          return xaAirLInferRetcntLoop(s3, fnRetMap, hasMv, ((maxCnt < 1n) ? 1n : maxCnt));
        } else {
          return xaAirLInferRetcntLoop(s3, fnRetMap, true, ((rc > maxCnt) ? rc : maxCnt));
        }
      }
    }
  }
}

/** Default call arity handling for the return count worklist, applying catch and tail rules to the resolved call. */
// local
function xaAirLInferRetcntCall(mode: unknown, args: unknown, env: unknown, inCatch: unknown, hn: unknown, rem: unknown, fnRetMap: unknown, hasMv: unknown, maxCnt: unknown): unknown {
  const s1 = (al_truthy(inCatch) ? xaAirLPushAllMode(args, sym("scan-ret"), env, true, rem) : rem);
  const rc = xaAirLInferCallRetcntArgs(hn, args, env, fnRetMap);
  const bn = (al_truthy(xaBiAliasP(hn)) ? xaBiName(hn) : hn);
  if ((al_truthy(inCatch) &&
    ((rc < 0n) ||
      al_truthy(xaAirLRetcntHasP(hn, fnRetMap)) ||
      al_equal(bn, "funcall") ||
      al_equal(bn, "apply")))) {
    return -1n;
  } else if ((!(al_eq(mode, sym("tail"))))) {
    return xaAirLInferRetcntLoop(s1, fnRetMap, hasMv, maxCnt);
  } else if ((rc < 0n)) {
    return -1n;
  } else if ((rc === 1n)) {
    return xaAirLInferRetcntLoop(s1, fnRetMap, hasMv, ((maxCnt < 1n) ? 1n : maxCnt));
  } else {
    return xaAirLInferRetcntLoop(s1, fnRetMap, true, ((rc > maxCnt) ? rc : maxCnt));
  }
}

/**
 * Worklist-driven analyzer inferring a function body's return arity (1, N, or -1 for callee-forwarded
 * dynamic arity).
 */
export function xaAirLInferRetcntLoop(stk: unknown, fnRetMap: unknown, hasMv: unknown, maxCnt: unknown): unknown {
  if ((stk === null)) {
    if (al_truthy(hasMv)) {
      return maxCnt;
    } else {
      return 1n;
    }
  } else {
    const it = head(stk);
    const rem = tail(stk);
    const mode = nth(0n, it);
    const e = nth(1n, it);
    const env = nth(2n, it);
    const inCatch = nth(3n, it);
    if ((!pairp(e))) {
      const nc = ((al_eq(mode, sym("tail")) && (maxCnt < 1n)) ? 1n : maxCnt);
      return xaAirLInferRetcntLoop(rem, fnRetMap, hasMv, nc);
    } else if ((!al_truthy(xaAirProperListP(e)))) {
      return xaAirLInferRetcntLoop(rem, fnRetMap, hasMv, maxCnt);
    } else if ((!symbolp(head(e)))) {
      if ((al_eq(mode, sym("tail")) || al_truthy(inCatch))) {
        return -1n;
      } else {
        return xaAirLInferRetcntLoop(rem, fnRetMap, hasMv, maxCnt);
      }
    } else {
      const hn = symbolToString(head(e));
      const args = tail(e);
      if ((al_equal(hn, "quote") || al_equal(hn, "lambda") || al_equal(hn, "__xa_vec_lit"))) {
        const nc = ((al_eq(mode, sym("tail")) && (maxCnt < 1n)) ? 1n : maxCnt);
        return xaAirLInferRetcntLoop(rem, fnRetMap, hasMv, nc);
      } else if ((al_equal(hn, "__xa_while") ||
        al_equal(hn, "__xa_raw_f64_struct") ||
        al_equal(hn, "__xa_raw_f64_ref") ||
        al_equal(hn, "__xa_raw_i64_struct") ||
        al_equal(hn, "__xa_raw_i64_ref") ||
        al_equal(hn, "__xa_plain_vec_p") ||
        al_equal(hn, "__xa_raw_f64_struct_p") ||
        al_equal(hn, "__xa_raw_i64_struct_p") ||
        al_equal(hn, "__xa_lam_ret"))) {
        const s1 = (al_truthy(inCatch) ? xaAirLPushAllMode(args, sym("scan-ret"), env, true, rem) : rem);
        const nc = ((al_eq(mode, sym("tail")) && (maxCnt < 1n)) ? 1n : maxCnt);
        return xaAirLInferRetcntLoop(s1, fnRetMap, hasMv, nc);
      } else if (al_equal(hn, "__xa_setq")) {
        const s1 = (
          (al_truthy(inCatch) && pairp(tail(args)))
            ? cons([sym("scan-ret"), nth(1n, args), env, true], rem)
            : rem
        );
        const nc = ((al_eq(mode, sym("tail")) && (maxCnt < 1n)) ? 1n : maxCnt);
        return xaAirLInferRetcntLoop(s1, fnRetMap, hasMv, nc);
      } else if (al_equal(hn, "__xa_uniq")) {
        if (pairp(tail(args))) {
          return xaAirLInferRetcntLoop(cons([mode, nth(1n, args), env, inCatch], rem), fnRetMap, hasMv, maxCnt);
        } else {
          return xaAirLInferRetcntLoop(rem, fnRetMap, hasMv, maxCnt);
        }
      } else if (al_equal(hn, "values")) {
        const s1 = (al_truthy(inCatch) ? xaAirLPushAllMode(args, sym("scan-ret"), env, true, rem) : rem);
        if (al_eq(mode, sym("tail"))) {
          const nv = xaListLen(args);
          return xaAirLInferRetcntLoop(s1, fnRetMap, true, ((nv > maxCnt) ? nv : maxCnt));
        } else {
          return xaAirLInferRetcntLoop(s1, fnRetMap, hasMv, maxCnt);
        }
      } else if ((al_equal(hn, "progn") || al_equal(hn, "with-arena"))) {
        if ((args === null)) {
          const nc = ((al_eq(mode, sym("tail")) && (maxCnt < 1n)) ? 1n : maxCnt);
          return xaAirLInferRetcntLoop(rem, fnRetMap, hasMv, nc);
        } else {
          return xaAirLInferRetcntLoop(xaAirLPushSeqMode(args, mode, env, inCatch, rem), fnRetMap, hasMv, maxCnt);
        }
      } else if (al_equal(hn, "catch-return")) {
        if (al_eq(mode, sym("scan-ret"))) {
          return xaAirLInferRetcntLoop(rem, fnRetMap, hasMv, maxCnt);
        } else if ((args === null)) {
          return xaAirLInferRetcntLoop(rem, fnRetMap, hasMv, ((maxCnt < 1n) ? 1n : maxCnt));
        } else {
          return xaAirLInferRetcntLoop(xaAirLPushSeqMode(args, sym("tail"), env, true, rem), fnRetMap, hasMv, maxCnt);
        }
      } else if (al_equal(hn, "return-val")) {
        if (al_truthy(inCatch)) {
          if (pairp(args)) {
            return xaAirLInferRetcntLoop(cons([sym("tail"), head(args), env, true], rem), fnRetMap, hasMv, maxCnt);
          } else {
            return xaAirLInferRetcntLoop(rem, fnRetMap, hasMv, ((maxCnt < 1n) ? 1n : maxCnt));
          }
        } else {
          return xaAirLInferRetcntLoop(rem, fnRetMap, hasMv, maxCnt);
        }
      } else if ((al_equal(hn, "let") || al_equal(hn, "let*"))) {
        if (((args === null) || (!al_truthy(xaAirProperListP(head(args)))))) {
          return xaAirLInferRetcntLoop(rem, fnRetMap, hasMv, maxCnt);
        } else {
          const seqP = al_equal(hn, "let*");
          const pr = xaAirLPushLetBinds(head(args), seqP, sym("scan-ret"), env, inCatch, rem);
          const nenv = (al_truthy(seqP) ? head(pr) : xaAirLBindLetNames(head(args), env));
          const s1 = tail(pr);
          const bdy = tail(args);
          if ((bdy === null)) {
            const nc = ((al_eq(mode, sym("tail")) && (maxCnt < 1n)) ? 1n : maxCnt);
            return xaAirLInferRetcntLoop(s1, fnRetMap, hasMv, nc);
          } else {
            return xaAirLInferRetcntLoop(xaAirLPushSeqMode(bdy, mode, nenv, inCatch, s1), fnRetMap, hasMv, maxCnt);
          }
        }
      } else if ((al_equal(hn, "mv-let") || al_equal(hn, "bind"))) {
        if (((args === null) || (tail(args) === null) || (!al_truthy(xaAirProperListP(head(args)))))) {
          return xaAirLInferRetcntLoop(rem, fnRetMap, hasMv, maxCnt);
        } else {
          const vars = head(args);
          const prod = nth(1n, args);
          const bdy = tail(tail(args));
          const nenv = xaAirLBindSymNames(vars, env);
          const s1 = (al_truthy(inCatch) ? cons([sym("scan-ret"), prod, env, true], rem) : rem);
          if ((bdy === null)) {
            const nc = ((al_eq(mode, sym("tail")) && (maxCnt < 1n)) ? 1n : maxCnt);
            return xaAirLInferRetcntLoop(s1, fnRetMap, hasMv, nc);
          } else {
            return xaAirLInferRetcntLoop(xaAirLPushSeqMode(bdy, mode, nenv, inCatch, s1), fnRetMap, hasMv, maxCnt);
          }
        }
      } else if (al_equal(hn, "if")) {
        if ((tail(args) === null)) {
          return xaAirLInferRetcntLoop(rem, fnRetMap, hasMv, maxCnt);
        } else {
          const s1 = (al_truthy(inCatch) ? cons([sym("scan-ret"), nth(0n, args), env, true], rem) : rem);
          const s2 = cons([mode, nth(1n, args), env, inCatch], s1);
          const hasEls = pairp(tail(tail(args)));
          const s3 = (al_truthy(hasEls) ? cons([mode, nth(2n, args), env, inCatch], s2) : s2);
          const nc = (((!al_truthy(hasEls)) && al_eq(mode, sym("tail")) && (maxCnt < 1n)) ? 1n : maxCnt);
          return xaAirLInferRetcntLoop(s3, fnRetMap, hasMv, nc);
        }
      } else if (al_equal(hn, "cond")) {
        if ((args === null)) {
          const nc = ((al_eq(mode, sym("tail")) && (maxCnt < 1n)) ? 1n : maxCnt);
          return xaAirLInferRetcntLoop(rem, fnRetMap, hasMv, nc);
        } else {
          return xaAirLInferRetcntLoop(xaAirLPushCondClauses(args, mode, env, inCatch, rem), fnRetMap, hasMv, maxCnt);
        }
      } else if (al_equal(hn, "case")) {
        if ((args === null)) {
          return xaAirLInferRetcntLoop(rem, fnRetMap, hasMv, maxCnt);
        } else {
          const s1 = (al_truthy(inCatch) ? cons([sym("scan-ret"), head(args), env, true], rem) : rem);
          const cr = xaAirLPushCaseClauses(tail(args), mode, env, inCatch, s1, null);
          const nc = (
            (((tail(args) === null) || al_truthy(head(cr))) && al_eq(mode, sym("tail")) && (maxCnt < 1n))
              ? 1n
              : maxCnt
          );
          return xaAirLInferRetcntLoop(tail(cr), fnRetMap, hasMv, nc);
        }
      } else if ((al_equal(hn, "and") || al_equal(hn, "or"))) {
        if ((args === null)) {
          const nc = ((al_eq(mode, sym("tail")) && (maxCnt < 1n)) ? 1n : maxCnt);
          return xaAirLInferRetcntLoop(rem, fnRetMap, hasMv, nc);
        } else {
          return xaAirLInferRetcntLoop(xaAirLPushSeqMode(args, mode, env, inCatch, rem), fnRetMap, hasMv, maxCnt);
        }
      } else if ((al_equal(hn, "->>") && al_truthy(inCatch) && pairp(tail(args)))) {
        return -1n;
      } else if (al_equal(hn, "->>")) {
        return xaAirLInferRetcntThread(mode, args, env, inCatch, rem, fnRetMap, hasMv, maxCnt);
      } else {
        return xaAirLInferRetcntCall(mode, args, env, inCatch, hn, rem, fnRetMap, hasMv, maxCnt);
      }
    }
  }
}

/** Seed a lexical shadowing set with parameter names from either string names or `(name ...)` descriptors. */
export function xaAirLSeedParamNamesSet(params: unknown, m: unknown): unknown {
  if ((params === null)) {
    return m;
  } else {
    const it = head(params);
    return xaAirLSeedParamNamesSet(tail(params), xaSbPut((stringp(it) ? it : nth(0n, it)), true, m));
  }
}

/** Infer the return-value arity of a single expression in tail position. */
export function xaAirLInferExprRetcnt(expr: unknown, env: unknown, fnRetMap: unknown): unknown {
  return xaAirLInferRetcntLoop([[sym("tail"), expr, env, null]], fnRetMap, null, 0n);
}

/** Infer the return-value arity of a function or lambda from its tail body expression and parameter shadowing set. */
export function xaAirLInferFnRetcnt(body: unknown, params: unknown, fnRetMap: unknown): unknown {
  const lastB = head(reverse(body));
  const env0 = xaAirLSeedParamNamesSet(params, new Map());
  return xaAirLInferExprRetcnt(lastB, env0, fnRetMap);
}

/** Initialize the function return-count map from parsed top-level definition records. */
export function xaAirLFnsigsToRetmapDefs(defs: unknown, m: unknown): unknown {
  if ((defs === null)) {
    return m;
  } else {
    const d = head(defs);
    return xaAirLFnsigsToRetmapDefs(tail(defs), xaSbPut(nth(0n, d), nth(2n, d), m));
  }
}

/** The prefilter must admit every call the fixed-point pass could widen. */
export function xaAirLCallCanMvP(hn: unknown, env: unknown, mvSet: unknown, fnRetMap: unknown): unknown {
  return (
    (!(xaAirLInferCallRetcnt(hn, env, fnRetMap) === 1n))
      ? true
      : ((!(hn === null)) ? ((!al_truthy(xaBiAliasP(hn))) ? xaSbHasP(hn, mvSet) : null) : null)
  );
}

/** Prefilter helper checking whether a call (including `funcall`/`apply` of a candidate callee) may yield multiple values. */
export function xaAirLCallCanMvPArgs(hn: unknown, args: unknown, env: unknown, mvSet: unknown, fnRetMap: unknown): unknown {
  return (
    (!(xaAirLInferCallRetcntArgs(hn, args, env, fnRetMap) === 1n))
      ? true
      : al_or(
        ((!(hn === null)) ? ((!al_truthy(xaBiAliasP(hn))) ? xaSbHasP(hn, mvSet) : null) : null),
        () => (() => {
          const bn = (((!(hn === null)) && al_truthy(xaBiAliasP(hn))) ? xaBiName(hn) : hn);
          return (
            (al_equal(bn, "funcall") || al_equal(bn, "apply"))
              ? (
                pairp(args)
                  ? (
                    symbolp(head(args))
                      ? (() => {
                        const tnm = symbolToString(head(args));
                        return ((!al_truthy(xaBiAliasP(tnm))) ? xaSbHasP(tnm, mvSet) : null);
                      })()
                      : null
                  )
                  : null
              )
              : null
          );
        })()
      )
  );
}

/**
 * Fast prefilter worklist checking whether an expression can return multiple values or forward a dynamic
 * multi-value tail call.
 */
export function xaAirLExprCanMvLoop(stk: unknown, mvSet: unknown, fnRetMap: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else {
    const it = head(stk);
    const rem = tail(stk);
    const mode = nth(0n, it);
    const e = nth(1n, it);
    const env = nth(2n, it);
    const inCatch = nth(3n, it);
    if (((!pairp(e)) || (!al_truthy(xaAirProperListP(e))))) {
      return xaAirLExprCanMvLoop(rem, mvSet, fnRetMap);
    } else if ((!symbolp(head(e)))) {
      return (
        al_eq(mode, sym("tail"))
          ? true
          : (al_truthy(inCatch) ? inCatch : xaAirLExprCanMvLoop(rem, mvSet, fnRetMap))
      );
    } else {
      const hn = symbolToString(head(e));
      const args = tail(e);
      if ((al_equal(hn, "quote") || al_equal(hn, "lambda") || al_equal(hn, "__xa_vec_lit"))) {
        return xaAirLExprCanMvLoop(rem, mvSet, fnRetMap);
      } else if ((al_equal(hn, "__xa_while") ||
        al_equal(hn, "__xa_raw_f64_struct") ||
        al_equal(hn, "__xa_raw_f64_ref") ||
        al_equal(hn, "__xa_raw_i64_struct") ||
        al_equal(hn, "__xa_raw_i64_ref") ||
        al_equal(hn, "__xa_plain_vec_p") ||
        al_equal(hn, "__xa_raw_f64_struct_p") ||
        al_equal(hn, "__xa_raw_i64_struct_p") ||
        al_equal(hn, "__xa_lam_ret"))) {
        return xaAirLExprCanMvLoop((al_truthy(inCatch) ? xaAirLPushAllMode(args, sym("scan-ret"), env, true, rem) : rem), mvSet, fnRetMap);
      } else if (al_equal(hn, "__xa_setq")) {
        return xaAirLExprCanMvLoop((
          (al_truthy(inCatch) && pairp(tail(args)))
            ? cons([sym("scan-ret"), nth(1n, args), env, true], rem)
            : rem
        ), mvSet, fnRetMap);
      } else if (al_equal(hn, "__xa_uniq")) {
        return xaAirLExprCanMvLoop((pairp(tail(args)) ? cons([mode, nth(1n, args), env, inCatch], rem) : rem), mvSet, fnRetMap);
      } else if (al_equal(hn, "values")) {
        if ((al_eq(mode, sym("tail")) && (!(xaListLen(args) === 1n)))) {
          return true;
        } else {
          return xaAirLExprCanMvLoop((al_truthy(inCatch) ? xaAirLPushAllMode(args, sym("scan-ret"), env, true, rem) : rem), mvSet, fnRetMap);
        }
      } else if ((al_equal(hn, "progn") ||
        al_equal(hn, "with-arena") ||
        al_equal(hn, "and") ||
        al_equal(hn, "or"))) {
        return xaAirLExprCanMvLoop(((args === null) ? rem : xaAirLPushSeqMode(args, mode, env, inCatch, rem)), mvSet, fnRetMap);
      } else if (al_equal(hn, "catch-return")) {
        if ((al_eq(mode, sym("scan-ret")) || (args === null))) {
          return xaAirLExprCanMvLoop(rem, mvSet, fnRetMap);
        } else {
          return xaAirLExprCanMvLoop(xaAirLPushSeqMode(args, sym("tail"), env, true, rem), mvSet, fnRetMap);
        }
      } else if (al_equal(hn, "return-val")) {
        return xaAirLExprCanMvLoop(((al_truthy(inCatch) && pairp(args)) ? cons([sym("tail"), head(args), env, true], rem) : rem), mvSet, fnRetMap);
      } else if ((al_equal(hn, "let") || al_equal(hn, "let*"))) {
        if (((args === null) || (!al_truthy(xaAirProperListP(head(args)))))) {
          return xaAirLExprCanMvLoop(rem, mvSet, fnRetMap);
        } else {
          const seqP = al_equal(hn, "let*");
          const pr = xaAirLPushLetBinds(head(args), seqP, sym("scan-ret"), env, inCatch, rem);
          const nenv = (al_truthy(seqP) ? head(pr) : xaAirLBindLetNames(head(args), env));
          const s1 = tail(pr);
          const bdy = tail(args);
          return xaAirLExprCanMvLoop(((bdy === null) ? s1 : xaAirLPushSeqMode(bdy, mode, nenv, inCatch, s1)), mvSet, fnRetMap);
        }
      } else if ((al_equal(hn, "mv-let") || al_equal(hn, "bind"))) {
        if (((args === null) || (tail(args) === null) || (!al_truthy(xaAirProperListP(head(args)))))) {
          return xaAirLExprCanMvLoop(rem, mvSet, fnRetMap);
        } else {
          const nenv = xaAirLBindSymNames(head(args), env);
          const s1 = (al_truthy(inCatch) ? cons([sym("scan-ret"), nth(1n, args), env, true], rem) : rem);
          const bdy = tail(tail(args));
          return xaAirLExprCanMvLoop(((bdy === null) ? s1 : xaAirLPushSeqMode(bdy, mode, nenv, inCatch, s1)), mvSet, fnRetMap);
        }
      } else if (al_equal(hn, "if")) {
        if ((tail(args) === null)) {
          return xaAirLExprCanMvLoop(rem, mvSet, fnRetMap);
        } else {
          const s1 = (al_truthy(inCatch) ? cons([sym("scan-ret"), nth(0n, args), env, true], rem) : rem);
          const s2 = cons([mode, nth(1n, args), env, inCatch], s1);
          const s3 = (pairp(tail(tail(args))) ? cons([mode, nth(2n, args), env, inCatch], s2) : s2);
          return xaAirLExprCanMvLoop(s3, mvSet, fnRetMap);
        }
      } else if (al_equal(hn, "cond")) {
        return xaAirLExprCanMvLoop(((args === null) ? rem : xaAirLPushCondClauses(args, mode, env, inCatch, rem)), mvSet, fnRetMap);
      } else if (al_equal(hn, "case")) {
        if ((args === null)) {
          return xaAirLExprCanMvLoop(rem, mvSet, fnRetMap);
        } else {
          const s1 = (al_truthy(inCatch) ? cons([sym("scan-ret"), head(args), env, true], rem) : rem);
          const cr = xaAirLPushCaseClauses(tail(args), mode, env, inCatch, s1, null);
          return xaAirLExprCanMvLoop(tail(cr), mvSet, fnRetMap);
        }
      } else if (al_equal(hn, "->>")) {
        if ((args === null)) {
          return xaAirLExprCanMvLoop(rem, mvSet, fnRetMap);
        } else if ((tail(args) === null)) {
          return xaAirLExprCanMvLoop(cons([mode, head(args), env, inCatch], rem), mvSet, fnRetMap);
        } else if (al_truthy(inCatch)) {
          return true;
        } else if (al_eq(mode, sym("tail"))) {
          const step = head(reverse(tail(args)));
          const head_2 = (pairp(step) ? head(step) : step);
          const lhn = (symbolp(head_2) ? symbolToString(head_2) : null);
          return al_or(
            xaAirLCallCanMvP(lhn, env, mvSet, fnRetMap),
            () => xaAirLExprCanMvLoop(rem, mvSet, fnRetMap)
          );
        } else {
          return xaAirLExprCanMvLoop(rem, mvSet, fnRetMap);
        }
      } else {
        const bn = (al_truthy(xaBiAliasP(hn)) ? xaBiName(hn) : hn);
        return al_or(
          (
            al_truthy((al_truthy(inCatch) ? inCatch : al_eq(mode, sym("tail"))))
              ? xaAirLCallCanMvPArgs(hn, args, env, mvSet, fnRetMap)
              : null
          ),
          () => al_or(
            (
              al_truthy(inCatch)
                ? al_or(xaSbHasP(hn, fnRetMap), () => (al_equal(bn, "funcall") || al_equal(bn, "apply")))
                : null
            ),
            () => xaAirLExprCanMvLoop((al_truthy(inCatch) ? xaAirLPushAllMode(args, sym("scan-ret"), env, true, rem) : rem), mvSet, fnRetMap)
          )
        );
      }
    }
  }
}

/** Collect top-level functions lacking explicit return annotations as candidates for multi-value arity widening. */
export function xaAirLBuildMvCandSet(defs: unknown, acc: unknown): unknown {
  if ((defs === null)) {
    return acc;
  } else {
    const d = head(defs);
    return xaAirLBuildMvCandSet(tail(defs), ((al_truthy(nth(5n, d)) || al_truthy(nth(8n, d))) ? acc : xaSbPut(nth(0n, d), true, acc)));
  }
}

/** Last proper element of non-empty list `xs` without reversing. */
// local
function xaAirLLastCar(xs: unknown): unknown {
  if (pairp(tail(xs))) {
    return xaAirLLastCar(tail(xs));
  } else {
    return head(xs);
  }
}

/** Filter unannotated definitions down to those whose bodies can potentially return multiple values. */
export function xaAirLFilterMvDefs(defs: unknown, mvSet: unknown, fnRetMap: unknown, acc: unknown): unknown {
  if ((defs === null)) {
    return reverse(acc);
  } else {
    const d = head(defs);
    const isMain = nth(5n, d);
    const hasRet = nth(8n, d);
    if ((al_truthy(isMain) || al_truthy(hasRet))) {
      return xaAirLFilterMvDefs(tail(defs), mvSet, fnRetMap, acc);
    } else {
      const b = nth(4n, d);
      const lastB = (pairp(b) ? xaAirLLastCar(b) : null);
      const env0 = xaAirLSeedParamNamesSet(nth(9n, d), new Map());
      const keep = xaAirLExprCanMvLoop([[sym("tail"), lastB, env0, null]], mvSet, fnRetMap);
      return xaAirLFilterMvDefs(tail(defs), mvSet, fnRetMap, (al_truthy(keep) ? cons(d, acc) : acc));
    }
  }
}

/** Run one fixpoint pass updating inferred return counts across candidate multi-value definitions. */
export function xaAirLRetcntFpPass(defs: unknown, fnRetMap: unknown, changed: unknown): unknown {
  if ((defs === null)) {
    return cons(fnRetMap, changed);
  } else {
    const d = head(defs);
    const fname = nth(0n, d);
    const params = nth(9n, d);
    const body = nth(4n, d);
    const isMain = nth(5n, d);
    const hasRet = nth(8n, d);
    if ((al_truthy(isMain) || al_truthy(hasRet))) {
      return xaAirLRetcntFpPass(tail(defs), fnRetMap, changed);
    } else {
      const oldRc = xaSbGetVal(fname, fnRetMap);
      const newRc = xaAirLInferFnRetcnt(body, params, fnRetMap);
      if ((oldRc === newRc)) {
        return xaAirLRetcntFpPass(tail(defs), fnRetMap, changed);
      } else {
        return xaAirLRetcntFpPass(tail(defs), xaSbPut(fname, newRc, fnRetMap), true);
      }
    }
  }
}

/** Iterate return-count inference until fixpoint or the iteration bound is reached. */
export function xaAirLRetcntFpLoop(defs: unknown, fnRetMap: unknown, iters: unknown): unknown {
  if ((iters <= 0n)) {
    return fnRetMap;
  } else {
    const res = xaAirLRetcntFpPass(defs, fnRetMap, null);
    if ((tail(res) === null)) {
      return head(res);
    } else {
      return xaAirLRetcntFpLoop(defs, head(res), al_wrap((iters - 1n)));
    }
  }
}

/**
 * Write converged return counts back into parsed definition records and the module signature table; a sig's fifth
 * element marks callees that return exactly `rc` values on every path (see `xa-air-l-exact-mv-loop`).
 */
export function xaAirLApplyRetcntDefs(defs: unknown, fnRetMap: unknown, exactM: unknown, fnSigs: unknown, acc: unknown): unknown {
  if ((defs === null)) {
    return [fnSigs, reverse(acc)];
  } else {
    const d = head(defs);
    const fname = nth(0n, d);
    const rc = xaSbGetVal(fname, fnRetMap);
    const ex = xaSbGetVal(fname, exactM);
    const oldSig = xaSbGetVal(fname, fnSigs);
    const same = (
      al_bool((rc === nth(2n, d))) &&
      (
        al_bool((ex === null)) &&
        (pairp(oldSig) && (al_bool((xaListLen(oldSig) >= 5n)) && al_bool((nth(4n, oldSig) === null))))
      )
    );
    if (al_truthy(same)) {
      return xaAirLApplyRetcntDefs(tail(defs), fnRetMap, exactM, fnSigs, cons(d, acc));
    } else {
      return xaAirLApplyRetcntUpd(d, fname, rc, ex, tail(defs), fnRetMap, exactM, fnSigs, acc);
    }
  }
}

/** Optional trailing fields of a def record from index `k` on (`kst` at 11, struct guard info at 12), or nil. */
export function xaAirLDefTail(d: unknown, k: unknown): unknown {
  if ((d === null)) {
    return null;
  } else if ((k <= 0n)) {
    return d;
  } else {
    return xaAirLDefTail(tail(d), al_wrap((k - 1n)));
  }
}

/**
 * Parse a top-level `def`/`defun` form into a normalized definition record with params, return guards,
 * caps, and stripped body.
 */
export function xaAirLParseDef(form: unknown): unknown {
  if (((!al_truthy(xaAirProperListP(form))) || (xaListLen(form) < 4n))) {
    return xaAirErr("air-lower: malformed def form");
  } else {
    const fname = xaAirIdentStr(nth(1n, form));
    const pforms = nth(2n, form);
    const rest = tail(tail(tail(form)));
    if ((fname === null)) {
      return xaAirErr("air-lower: def name must be non-empty symbol");
    } else if ((!al_truthy(xaAirProperListP(pforms)))) {
      return xaAirErr("air-lower: def params must be proper list");
    } else {
      const pr = xaAirLParseParamsFull(pforms);
      if (al_truthy(xaAirErrP(pr))) {
        return pr;
      } else {
        const pinfo = tail(pr);
        const params = nth(0n, pinfo);
        const pguards = nth(1n, pinfo);
        const rawPnames = nth(2n, pinfo);
        const hasRet = (pairp(rest) ? (al_truthy(xaAirLSymEq(head(rest), "->")) ? pairp(tail(rest)) : null) : null);
        const rawret = (al_truthy(hasRet) ? nth(1n, rest) : null);
        const afterRet = (al_truthy(hasRet) ? tail(tail(rest)) : rest);
        const hasCap = (
          pairp(afterRet)
            ? (
              pairp(tail(afterRet))
                ? al_or(
                  xaAirLBangSymP(head(afterRet)),
                  () => (pairp(head(afterRet)) ? xaAirLBangSymP(head(head(afterRet))) : null)
                )
                : null
            )
            : null
        );
        const cr = (al_truthy(hasCap) ? xaAirLParseCaps(head(afterRet)) : xaAirOk(0n));
        const body0 = (al_truthy(hasCap) ? tail(afterRet) : afterRet);
        const body = xaAirLStripContracts(body0);
        if (al_truthy(xaAirErrP(cr))) {
          return cr;
        } else if ((xaListLen(params) > 1030n)) {
          return xaAirErr(("air-lower: Too many function parameters (max 1030) in " + fname));
        } else if ((body === null)) {
          return xaAirErr(("air-lower: empty body in " + fname));
        } else {
          const retcnt = (al_truthy(hasRet) ? xaAirLRetCountFromType(rawret) : 1n);
          const rguards = (al_truthy(hasRet) ? xaAirLRetGuardsFromType(rawret) : null);
          if ((retcnt > 8n)) {
            return xaAirErr("values: more than 8 return values not supported");
          } else {
            return xaAirOk([fname, params, retcnt, tail(cr), body, null, pguards, rguards, hasRet, rawPnames]);
          }
        }
      }
    }
  }
}

/**
 * Run the multi-value prefilter and fixpoint return-arity inference across all module definitions, then find the
 * exact multi-value functions. Imported signatures (`sigs0` entries no local def overrides, e.g. XAO externs whose
 * dynamic -1 count is unknown) seed the map so a local tail call to them widens the caller exactly as a funcall does.
 */
export function xaAirLResolveRetcnts(defs0: unknown, sigs0: unknown): unknown {
  const rm0 = xaAirLFnsigsToRetmapDefs(defs0, xaAirLFnsigsToRetmap(sigs0));
  const mvSet = xaAirLBuildMvCandSet(defs0, new Map());
  const mvDefs = xaAirLFilterMvDefs(defs0, mvSet, rm0, null);
  const rm1 = ((mvDefs === null) ? rm0 : xaAirLRetcntFpLoop(mvDefs, rm0, al_wrap((xaListLen(mvDefs) + 2n))));
  const ex0 = xaAirLExactCands(mvDefs, rm1, new Map());
  const ex1 = (
    (al_len(ex0) === 0n)
      ? ex0
      : xaAirLExactFpLoop(mvDefs, rm1, sigs0, ex0, al_wrap((xaListLen(mvDefs) + 2n)))
  );
  return xaAirLApplyRetcntDefs(defs0, rm1, ex1, sigs0, null);
}

/**
 * Add the stdlib `get-or`/`map-get-or` markers (`xa-air-l-std-getor-mark`) to the `(fn-sigs defs)` scan result;
 * unchanged in instrumented builds (`--trace`, `--profile`, `--check-contracts`), which keep every call as written.
 */
export function xaAirLStdGetorApply(sd: unknown, cmod: unknown): unknown {
  if (((!(xaCmodTraceFn(cmod) === null)) ||
    (!(xaCmodXcmprof(cmod) === null)) ||
    al_truthy(xaCmodContractsP(cmod)))) {
    return sd;
  } else {
    return [xaAirLStdGetorMark(nth(1n, sd), nth(0n, sd), nth(0n, sd)), nth(1n, sd)];
  }
}

/**
 * True when `body` is the embedded stdlib `get-or`/`map-get-or` body (`src/xa_stdlib_embed.aln`), as written or with
 * the front end's `(if (null c) a b)` -> `(if c b a)` normalization applied.
 */
export function xaAirLStdGetorBodyP(body: unknown): unknown {
  return (
    al_equal(body, [
      [
        sym("if"),
        [sym("mapp"), sym("m")],
        [
          sym("let"),
          [[sym("v"), [sym("map-get"), sym("m"), sym("k")]]],
          [
            sym("if"),
            sym("v"),
            sym("v"),
            [sym("if"), [sym("map-has"), sym("m"), sym("k")], null, sym("default")]
          ]
        ],
        [sym("error"), "map-get-or: expected map"]
      ]
    ]) ||
    al_equal(body, [
      [
        sym("if"),
        [sym("null"), [sym("mapp"), sym("m")]],
        [sym("error"), "map-get-or: expected map"],
        [
          sym("let"),
          [[sym("v"), [sym("map-get"), sym("m"), sym("k")]]],
          [
            sym("if"),
            [sym("null"), sym("v")],
            [sym("if"), [sym("map-has"), sym("m"), sym("k")], null, sym("default")],
            sym("v")
          ]
        ]
      ]
    ])
  );
}

/**
 * True when def record `d` is the unmodified stdlib `get-or`/`map-get-or` and no module function shadows a name its
 * body depends on, so a call to it may take the inline HAMT lookup (`xa-air-h2l-emit-get-or`).
 */
export function xaAirLStdGetorP(d: unknown, fnSigs: unknown): unknown {
  const nm = nth(0n, d);
  return (
    (al_equal(nm, "get-or") || al_equal(nm, "map-get-or"))
      ? (
        al_equal(nth(9n, d), ["m", "k", "default"])
          ? (
            al_equal(nth(6n, d), [null, null, null])
              ? (
                (nth(7n, d) === null)
                  ? (
                    (nth(8n, d) === null)
                      ? (
                        al_equal(nth(3n, d), 0n)
                          ? (
                            al_truthy(xaAirLStdGetorBodyP(nth(4n, d)))
                              ? al_bool((!(al_truthy(xaSbHasP("if", fnSigs)) ||
                                al_truthy(xaSbHasP("let", fnSigs)) ||
                                al_truthy(xaSbHasP("null", fnSigs)) ||
                                al_truthy(xaSbHasP("mapp", fnSigs)) ||
                                al_truthy(xaSbHasP("map-get", fnSigs)) ||
                                al_truthy(xaSbHasP("map-has", fnSigs)) ||
                                al_truthy(xaSbHasP("error", fnSigs)))))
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

/** Signature-table key of the stdlib marker for function `nm` (see `xa-air-l-std-getor-mark`). */
export function xaAirLStdGetorKey(nm: unknown): unknown {
  return ("(std " + (nm + ")"));
}

/** True when `fn-sigs` carries the stdlib `get-or` marker for callee `fname`. */
export function xaAirLStdGetorCallP(fname: unknown, fnSigs: unknown): unknown {
  const sig = xaSbGetVal(xaAirLStdGetorKey(fname), fnSigs);
  return (pairp(sig) && (al_bool((xaListLen(sig) === 7n)) && al_eq(nth(6n, sig), sym("std-getor"))));
}

/**
 * Record a marker entry `"(std <name>)"` in `fn-sigs` for each stdlib `get-or`/`map-get-or` def
 * `xa-air-l-std-getor-p` accepts. The entry is shaped like a signature (arity -1, one result, tag `std-getor` at
 * index 6) so whole-table scans stay valid; an existing entry of that name (a function literally named so) is kept.
 */
export function xaAirLStdGetorMark(defs: unknown, sigs0: unknown, acc: unknown): unknown {
  if ((defs === null)) {
    return acc;
  } else if ((al_truthy(xaAirLStdGetorP(head(defs), sigs0)) &&
    (!(al_truthy(xaSbHasP(xaAirLStdGetorKey(nth(0n, head(defs))), acc)))))) {
    return xaAirLStdGetorMark(tail(defs), sigs0, xaSbPut(
      xaAirLStdGetorKey(nth(0n, head(defs))),
      [-1n, 1n, 0n, null, null, null, sym("std-getor")],
      acc
    ));
  } else {
    return xaAirLStdGetorMark(tail(defs), sigs0, acc);
  }
}

/**
 * Tail-position worklist: t when every path returns exactly `n` values (non-call tails pad to `n`; tail calls must hit an
 * exact local function of count `n`); nil for other user/imported, closure, funcall/apply, `->>` or catch tails.
 */
export function xaAirLExactMvLoop(stk: unknown, n: unknown, fnRetMap: unknown, sigs: unknown, exactM: unknown): unknown {
  if ((stk === null)) {
    return true;
  } else {
    const it = head(stk);
    const rem = tail(stk);
    const e = nth(1n, it);
    const env = nth(2n, it);
    if ((!pairp(e))) {
      return xaAirLExactMvLoop(rem, n, fnRetMap, sigs, exactM);
    } else if (((!al_truthy(xaAirProperListP(e))) || (!symbolp(head(e))))) {
      return null;
    } else {
      const hn = symbolToString(head(e));
      const args = tail(e);
      if ((al_equal(hn, "quote") ||
        al_equal(hn, "lambda") ||
        al_equal(hn, "values") ||
        al_equal(hn, "__xa_vec_lit") ||
        al_equal(hn, "__xa_while") ||
        al_equal(hn, "__xa_setq") ||
        al_equal(hn, "__xa_raw_f64_struct") ||
        al_equal(hn, "__xa_raw_f64_ref") ||
        al_equal(hn, "__xa_raw_i64_struct") ||
        al_equal(hn, "__xa_raw_i64_ref") ||
        al_equal(hn, "__xa_plain_vec_p") ||
        al_equal(hn, "__xa_raw_f64_struct_p") ||
        al_equal(hn, "__xa_raw_i64_struct_p") ||
        al_equal(hn, "__xa_lam_ret"))) {
        return xaAirLExactMvLoop(rem, n, fnRetMap, sigs, exactM);
      } else if (al_equal(hn, "__xa_uniq")) {
        return xaAirLExactMvLoop((pairp(tail(args)) ? cons([sym("tail"), nth(1n, args), env, null], rem) : rem), n, fnRetMap, sigs, exactM);
      } else if ((al_equal(hn, "catch-return") || al_equal(hn, "return-val") || al_equal(hn, "->>"))) {
        return null;
      } else if ((al_equal(hn, "progn") ||
        al_equal(hn, "with-arena") ||
        al_equal(hn, "and") ||
        al_equal(hn, "or"))) {
        return xaAirLExactMvLoop(xaAirLPushSeqMode(args, sym("tail"), env, null, rem), n, fnRetMap, sigs, exactM);
      } else if ((al_equal(hn, "let") || al_equal(hn, "let*"))) {
        if (((args === null) || (!al_truthy(xaAirProperListP(head(args)))))) {
          return null;
        } else {
          return xaAirLExactMvLoop(xaAirLPushSeqMode(tail(args), sym("tail"), xaAirLBindLetNames(head(args), env), null, rem), n, fnRetMap, sigs, exactM);
        }
      } else if ((al_equal(hn, "mv-let") || al_equal(hn, "bind"))) {
        if (((args === null) || (tail(args) === null) || (!al_truthy(xaAirProperListP(head(args)))))) {
          return null;
        } else {
          return xaAirLExactMvLoop(xaAirLPushSeqMode(tail(tail(args)), sym("tail"), xaAirLBindSymNames(head(args), env), null, rem), n, fnRetMap, sigs, exactM);
        }
      } else if (al_equal(hn, "if")) {
        const s1 = (pairp(tail(args)) ? cons([sym("tail"), nth(1n, args), env, null], rem) : rem);
        const s2 = (
          (pairp(tail(args)) && pairp(tail(tail(args))))
            ? cons([sym("tail"), nth(2n, args), env, null], s1)
            : s1
        );
        return xaAirLExactMvLoop(s2, n, fnRetMap, sigs, exactM);
      } else if (al_equal(hn, "cond")) {
        return xaAirLExactMvLoop(xaAirLPushCondClauses(args, sym("tail"), env, null, rem), n, fnRetMap, sigs, exactM);
      } else if (al_equal(hn, "case")) {
        if ((args === null)) {
          return xaAirLExactMvLoop(rem, n, fnRetMap, sigs, exactM);
        } else {
          return xaAirLExactMvLoop(tail(xaAirLPushCaseClauses(tail(args), sym("tail"), env, null, rem, null)), n, fnRetMap, sigs, exactM);
        }
      } else {
        const aliasP = xaBiAliasP(hn);
        const bn = (al_truthy(aliasP) ? xaBiName(hn) : hn);
        if (((!al_truthy(aliasP)) && al_truthy(xaSbHasP(hn, env)))) {
          return null;
        } else if (((!al_truthy(aliasP)) && (al_truthy(xaSbHasP(hn, fnRetMap)) || al_truthy(xaSbHasP(hn, sigs))))) {
          if ((al_truthy(xaSbGetVal(hn, exactM)) && al_equal(xaSbGetVal(hn, fnRetMap), n))) {
            return xaAirLExactMvLoop(rem, n, fnRetMap, sigs, exactM);
          } else {
            return null;
          }
        } else if ((al_equal(bn, "funcall") || al_equal(bn, "apply"))) {
          return null;
        } else {
          return xaAirLExactMvLoop(rem, n, fnRetMap, sigs, exactM);
        }
      }
    }
  }
}

/** Optimistic exact-MV candidates: unannotated non-entry definitions whose inferred return count is >= 2. */
export function xaAirLExactCands(defs: unknown, fnRetMap: unknown, acc: unknown): unknown {
  if ((defs === null)) {
    return acc;
  } else {
    const d = head(defs);
    const rc = xaSbGetVal(nth(0n, d), fnRetMap);
    return xaAirLExactCands(tail(defs), fnRetMap, (
      (numberp(rc) && (rc >= 2n) && (!(al_truthy(nth(5n, d)))) && (!(al_truthy(nth(8n, d)))))
        ? xaSbPut(nth(0n, d), true, acc)
        : acc
    ));
  }
}

/** One pass dropping candidates that have an inexact tail position under the current exact set. */
export function xaAirLExactFpPass(defs: unknown, fnRetMap: unknown, sigs: unknown, exactM: unknown, changed: unknown): unknown {
  if ((defs === null)) {
    return cons(exactM, changed);
  } else {
    const d = head(defs);
    const fname = nth(0n, d);
    if ((!(al_truthy(xaSbGetVal(fname, exactM))))) {
      return xaAirLExactFpPass(tail(defs), fnRetMap, sigs, exactM, changed);
    } else {
      const n = xaSbGetVal(fname, fnRetMap);
      const env0 = xaAirLSeedParamNamesSet(nth(9n, d), new Map());
      const ok = xaAirLExactMvLoop([[sym("tail"), head(reverse(nth(4n, d))), env0, null]], n, fnRetMap, sigs, exactM);
      if (al_truthy(ok)) {
        return xaAirLExactFpPass(tail(defs), fnRetMap, sigs, exactM, changed);
      } else {
        return xaAirLExactFpPass(tail(defs), fnRetMap, sigs, xaSbPut(fname, null, exactM), true);
      }
    }
  }
}

/** Iterate the exact-MV pass to its greatest fixpoint (a non-converged bound falls back to no exact functions). */
export function xaAirLExactFpLoop(defs: unknown, fnRetMap: unknown, sigs: unknown, exactM: unknown, iters: unknown): unknown {
  if ((iters <= 0n)) {
    return new Map();
  } else {
    const res = xaAirLExactFpPass(defs, fnRetMap, sigs, exactM, null);
    if ((tail(res) === null)) {
      return head(res);
    } else {
      return xaAirLExactFpLoop(defs, fnRetMap, sigs, head(res), al_wrap((iters - 1n)));
    }
  }
}

/**
 * Partition top-level forms into function definitions and top-level statements, synthesizing the entry
 * function and resolving return arities.
 */
export function xaAirLScanTopLoop(forms: unknown, fnSigs: unknown, defsRev: unknown, topsRev: unknown, topFnName: unknown): unknown {
  if ((forms === null)) {
    const tfn = ((stringp(topFnName) && (al_len(topFnName) > 0n)) ? topFnName : "xa_main");
    const baseRes = ((topsRev === null) ? xaAirOk([fnSigs, reverse(defsRev)]) : (al_truthy(xaSbHasP(tfn, fnSigs)) ? xaAirErr(("air-lower: top-level expressions conflict with existing " + (tfn + " definition"))) : (() => {
      const mainDef = [tfn, null, 1n, 0n, reverse(topsRev), true, null, null, true, null];
      const nsigs = xaSbPut(tfn, [0n, 1n, 0n], fnSigs);
      return xaAirOk([nsigs, reverse(cons(mainDef, defsRev))]);
    })()));
    if (al_truthy(xaAirErrP(baseRes))) {
      return baseRes;
    } else {
      return xaAirOk(xaAirLResolveRetcnts(nth(1n, tail(baseRes)), nth(0n, tail(baseRes))));
    }
  } else {
    const f = head(forms);
    const rem = tail(forms);
    if (pairp(f)) {
      const hn = xaAirLHeadName(f);
      if ((al_equal(hn, "def") ||
        al_equal(hn, "def-") ||
        al_equal(hn, "defun") ||
        al_equal(hn, "defun-local"))) {
        const dr = xaAirLParseDef(f);
        if (al_truthy(xaAirErrP(dr))) {
          return dr;
        } else {
          const d = tail(dr);
          const fnm = nth(0n, d);
          if (al_truthy(xaSbHasP(fnm, fnSigs))) {
            return xaAirErr(("air-lower: duplicate function " + fnm));
          } else {
            const nsigs = xaSbPut(fnm, [xaListLen(nth(1n, d)), nth(2n, d), nth(3n, d), nth(7n, d)], fnSigs);
            return xaAirLScanTopLoop(rem, nsigs, cons(d, defsRev), topsRev, topFnName);
          }
        }
      } else if (al_equal(hn, "extern-c")) {
        const d = xaFfiParseExtern(f);
        const anm = xaFfiExtAlienName(d);
        const csym = xaFfiExtCSym(d);
        const ps = xaFfiExtParams(d);
        const rty = xaFfiExtRet(d);
        if (al_truthy(xaSbHasP(anm, fnSigs))) {
          return xaAirErr(("air-lower: duplicate function " + anm));
        } else {
          const nsigs = xaSbPut(anm, [xaFfiListLen(ps), 1n, 512n, null, null, null, sym("extern-c"), csym, ps, rty], fnSigs);
          return xaAirLScanTopLoop(rem, nsigs, defsRev, topsRev, topFnName);
        }
      } else if ((al_equal(hn, "export") ||
        al_equal(hn, "export-c") ||
        al_equal(hn, "module") ||
        al_equal(hn, "import") ||
        al_equal(hn, "declare"))) {
        return xaAirLScanTopLoop(rem, fnSigs, defsRev, topsRev, topFnName);
      } else {
        return xaAirLScanTopLoop(rem, fnSigs, defsRev, cons(f, topsRev), topFnName);
      }
    } else {
      return xaAirLScanTopLoop(rem, fnSigs, defsRev, cons(f, topsRev), topFnName);
    }
  }
}

/** Verify that every `->>` pipeline step is a callable symbol or proper list and not a special form. */
export function xaAirLValidateThreadSteps(steps: unknown): unknown {
  if ((steps === null)) {
    return xaAirOk(true);
  } else {
    const s = head(steps);
    if ((symbolp(s) && (!(s === null)) && (!(al_eq(s, true))))) {
      if (al_truthy(xaAirLSpecialFormP(symbolToString(s)))) {
        return xaAirErr(("air-lower: special form not allowed as ->> step: " + symbolToString(s)));
      } else {
        return xaAirLValidateThreadSteps(tail(steps));
      }
    } else if ((pairp(s) && al_truthy(xaAirProperListP(s)))) {
      if ((symbolp(head(s)) && al_truthy(xaAirLSpecialFormP(symbolToString(head(s)))))) {
        return xaAirErr(("air-lower: special form not allowed as ->> step: " + symbolToString(head(s))));
      } else {
        return xaAirLValidateThreadSteps(tail(steps));
      }
    } else {
      return xaAirErr("air-lower: invalid ->> step");
    }
  }
}

/** Lower a `quote` datum into an `h.const` immediate or interned module data reference. */
export function xaAirLQuoteEval(qval: unknown, st: unknown): unknown {
  if ((qval === null)) {
    return xaAirLEmitNil(st);
  } else if (al_eq(qval, true)) {
    return xaAirLEmitT(st);
  } else if (numberp(qval)) {
    return xaAirLEmitInt(qval, st);
  } else if (f64p(qval)) {
    return xaAirLEmitF64(qval, st);
  } else if (stringp(qval)) {
    return xaAirLEmitStrConst(qval, st);
  } else if (symbolp(qval)) {
    return xaAirLEmitSym(symbolToString(qval), st);
  } else if (vecp(qval)) {
    return xaAirLEmitVecDataSrc(qval, qval, st);
  } else if (pairp(qval)) {
    if ((al_truthy(xaAirProperListP(qval)) &&
      symbolp(head(qval)) &&
      al_truthy(xaAirLSymEq(head(qval), "__xa_vec_lit")))) {
      return xaAirLEmitVecDataSrc(qval, xaAirListToVec(tail(qval)), st);
    } else {
      return xaAirLEmitPairDataSrc(qval, qval, st);
    }
  } else {
    return xaAirLEmitNil(st);
  }
}

/**
 * Builtins the lowerer expands inline rather than via a runtime `rt_clo_*` symbol. `fixnump` is the whole list:
 * direct calls lower to one `h.is fix` tag test on x86-64 and AArch64, and value-position references synthesize
 * a zero-capture pure lambda `(lambda (__xa_fp_x) (__xa_b_fixnump __xa_fp_x))` so `(map fixnump xs)` and
 * Phase 19 builtin parity work without adding a runtime template entry.
 */
export function xaAirLInlineOnlyBuiltinP(bnm: unknown): unknown {
  return al_equal(bnm, "fixnump");
}

/**
 * Map a single-argument type predicate builtin (e.g. `pairp`, `f64p`) to its AIR `h.is` kind name. `fixnump`
 * and the compiler-synthesized `__xa_fixp` (user code cannot name `__xa_` operators) share the one-op `fix`
 * tag test, so `fixnump` needs no runtime routine and no x86-64 template entry of its own.
 */
export function xaAirLPredKind(hn: unknown): unknown {
  if (al_equal(hn, "pairp")) {
    return "pair";
  } else if (al_equal(hn, "stringp")) {
    return "string";
  } else if (al_equal(hn, "symbolp")) {
    return "symbol";
  } else if (al_equal(hn, "vecp")) {
    return "vec";
  } else if (al_equal(hn, "f64p")) {
    return "f64";
  } else if (al_equal(hn, "mapp")) {
    return "map";
  } else if (al_equal(hn, "pidp")) {
    return "pid";
  } else if (al_equal(hn, "slicep")) {
    return "slice";
  } else if (al_equal(hn, "strbufp")) {
    return "strbuf";
  } else if (al_equal(hn, "ext-bytes-p")) {
    return "ext-bytes";
  } else if (al_equal(hn, "mut-bytes-p")) {
    return "mut-bytes";
  } else if (al_equal(hn, "functionp")) {
    return "closure";
  } else if (al_equal(hn, "i64-vecp")) {
    return "i64-vec";
  } else if (al_equal(hn, "f64-vecp")) {
    return "f64-vec";
  } else if (al_equal(hn, "f32-vecp")) {
    return "f32-vec";
  } else if (al_equal(hn, "i32-vecp")) {
    return "i32-vec";
  } else if (al_equal(hn, "u8-vecp")) {
    return "u8-vec";
  } else if (al_equal(hn, "futurep")) {
    return "future";
  } else if ((al_equal(hn, "fixnump") || al_equal(hn, "__xa_fixp"))) {
    return "fix";
  } else {
    return null;
  }
}

/** Map a binary comparison builtin (generic, fixnum, `eq`, `equal`) to its AIR-H `b1`-producing opcode. */
export function xaAirLCmpOp(hn: string): unknown {
  if (al_equal(hn, "<")) {
    return "h.lt";
  } else if (al_equal(hn, "<=")) {
    return "h.le";
  } else if (al_equal(hn, ">")) {
    return "h.gt";
  } else if ((al_equal(hn, ">=") || al_equal(hn, "__xa_contract_nonnegative"))) {
    return "h.ge";
  } else if (al_equal(hn, "=")) {
    return "h.num.eq";
  } else if (al_equal(hn, "fx<")) {
    return "h.fx.lt";
  } else if (al_equal(hn, "fx<=")) {
    return "h.fx.le";
  } else if (al_equal(hn, "fx>")) {
    return "h.fx.gt";
  } else if (al_equal(hn, "fx>=")) {
    return "h.fx.ge";
  } else if (al_equal(hn, "fx=")) {
    return "h.fx.eq";
  } else if (al_equal(hn, "eq")) {
    return "h.eq";
  } else if (al_equal(hn, "equal")) {
    return "h.equal";
  } else {
    return null;
  }
}

/** Map a unary structural builtin (`car`, `cdr`, `vec-len`, `string-length`) to its AIR-H opcode. */
export function xaAirLUnaryHOp(hn: string): unknown {
  if (al_equal(hn, "car")) {
    return "h.car";
  } else if (al_equal(hn, "cdr")) {
    return "h.cdr";
  } else if (al_equal(hn, "vec-len")) {
    return "h.vec.len";
  } else if (al_equal(hn, "string-length")) {
    return "h.str.len";
  } else {
    return null;
  }
}

/** Expand 2-deep cons accessors (`cadr`, `cddr`, `caar`, `cdar`) into ordered pairs of `h.car`/`h.cdr` opcodes. */
export function xaAirLCompoundPairOps(hn: string): unknown {
  if (al_equal(hn, "cadr")) {
    return cons("h.cdr", "h.car");
  } else if (al_equal(hn, "cddr")) {
    return cons("h.cdr", "h.cdr");
  } else if (al_equal(hn, "caar")) {
    return cons("h.car", "h.car");
  } else if (al_equal(hn, "cdar")) {
    return cons("h.car", "h.cdr");
  } else {
    return null;
  }
}

/** Map a binary fixnum, pair, vector, string-byte, or map builtin to its AIR-H opcode. */
export function xaAirLBinaryHOp(hn: string): unknown {
  if (al_equal(hn, "fx+")) {
    return "h.fx.add";
  } else if (al_equal(hn, "fx*")) {
    return "h.fx.mul";
  } else if (al_equal(hn, "fx/")) {
    return "h.fx.div";
  } else if (al_equal(hn, "fxmod")) {
    return "h.fx.mod";
  } else if (al_equal(hn, "fxand")) {
    return "h.fx.and";
  } else if (al_equal(hn, "fxor")) {
    return "h.fx.or";
  } else if (al_equal(hn, "fxxor")) {
    return "h.fx.xor";
  } else if (al_equal(hn, "fxshl")) {
    return "h.fx.shl";
  } else if (al_equal(hn, "fxshr")) {
    return "h.fx.shr";
  } else if (al_equal(hn, "cons")) {
    return "h.cons";
  } else if (al_equal(hn, "mod")) {
    return "h.mod";
  } else if (al_equal(hn, "vec-ref")) {
    return "h.vec.ref";
  } else if ((al_equal(hn, "char-code-at") || al_equal(hn, "byte"))) {
    return "h.str.byte";
  } else if ((al_equal(hn, "get") || al_equal(hn, "map-get"))) {
    return "h.map.get";
  } else {
    return null;
  }
}

/** Map a ternary container update builtin (`vec-set`, `map-put`) to its AIR-H opcode. */
export function xaAirLTernaryHOp(hn: unknown): unknown {
  if (al_equal(hn, "vec-set")) {
    return "h.vec.set";
  } else if (al_equal(hn, "map-put")) {
    return "h.map.put";
  } else {
    return null;
  }
}

/** Map explicit fused arithmetic and binary16 conversions to their pure boxed entry points. */
export function xaAirLW13FpBuiltin(hn: unknown): unknown {
  if (al_equal(hn, "f64-fma")) {
    return [3n, 3n, "rt_b_f64_fma", null];
  } else if (al_equal(hn, "f32-fma")) {
    return [3n, 3n, "rt_b_f32_fma", null];
  } else if (al_equal(hn, "f16-bits->f32")) {
    return [1n, 1n, "rt_b_f16_bits_to_f32", null];
  } else if (al_equal(hn, "f32->f16-bits")) {
    return [1n, 1n, "rt_b_f32_to_f16_bits", null];
  } else {
    return null;
  }
}

/** Returns `(list min-args max-args rt-name cap-or-nil)` for `ext-bytes-*` and `ffi-ext-bytes-wrap` builtins, else nil. */
// local
function xaAirLRtBuiltinEb(hn: unknown): unknown {
  if (al_equal(hn, "ffi-ext-bytes-wrap")) {
    return [1n, 1n, "rt_ffi_ext_bytes_wrap", "ffi"];
  } else if (al_equal(hn, "ext-bytes-from-str")) {
    return [1n, 1n, "rt_ext_bytes_from_str", null];
  } else if (al_equal(hn, "ext-bytes-len")) {
    return [1n, 1n, "rt_ext_bytes_len", null];
  } else if (al_equal(hn, "ext-bytes-u8-at")) {
    return [2n, 2n, "rt_ext_bytes_u8_at", null];
  } else if (al_equal(hn, "ext-bytes-u16-at")) {
    return [2n, 2n, "rt_ext_bytes_u16_at", null];
  } else if (al_equal(hn, "ext-bytes-u32-at")) {
    return [2n, 2n, "rt_ext_bytes_u32_at", null];
  } else if (al_equal(hn, "ext-bytes-i64-at")) {
    return [2n, 2n, "rt_ext_bytes_i64_at", null];
  } else if (al_equal(hn, "ext-bytes-u64-at")) {
    return [2n, 2n, "rt_ext_bytes_u64_at", null];
  } else if (al_equal(hn, "ext-bytes-slice")) {
    return [3n, 3n, "rt_ext_bytes_slice", null];
  } else if (al_equal(hn, "ext-bytes-to-str")) {
    return [3n, 3n, "rt_ext_bytes_to_str", null];
  } else if (al_equal(hn, "ext-bytes-crc32c")) {
    return [4n, 4n, "rt_ext_bytes_crc32c", null];
  } else if (al_equal(hn, "ext-bytes-eq")) {
    return [2n, 2n, "rt_ext_bytes_eq", null];
  } else if (al_equal(hn, "ext-bytes-eq-str-at")) {
    return [3n, 3n, "rt_ext_bytes_eq_str_at", null];
  } else if (al_equal(hn, "ext-bytes-cmp-str-range")) {
    return [4n, 4n, "rt_ext_bytes_cmp_str_range", null];
  } else if (al_equal(hn, "ext-bytes-f32-dot-at")) {
    return [4n, 4n, "rt_ext_bytes_f32_dot_at", null];
  } else if (al_equal(hn, "ext-bytes-f32-l2-at")) {
    return [4n, 4n, "rt_ext_bytes_f32_l2_at", null];
  } else if (al_equal(hn, "ext-bytes-f32-dot-batch")) {
    return [9n, 9n, "rt_b_ext_bytes_f32_dot_batch", null];
  } else if (al_equal(hn, "ext-bytes-f32-certify-slab")) {
    return [5n, 5n, "rt_b_ext_bytes_f32_certify_slab", null];
  } else if (al_equal(hn, "ext-bytes-f32-beam-search")) {
    return [4n, 4n, "rt_b_ext_bytes_f32_beam_search", null];
  } else {
    return null;
  }
}

/** Returns `(list min-args max-args rt-name cap-or-nil)` for builtins with first byte `< 109` (`_`..`l`), else nil. */
export function xaAirLRtBuiltinLo(hn: unknown): unknown {
  if (al_equal(hn, "len")) {
    return [1n, 1n, "rt_b_len", null];
  } else if (al_equal(hn, "length")) {
    return [1n, 1n, "rt_b_length", null];
  } else if (al_equal(hn, "at")) {
    return [2n, 2n, "rt_b_at", null];
  } else if (al_equal(hn, "elt")) {
    return [2n, 2n, "rt_b_elt", null];
  } else if (al_equal(hn, "append")) {
    return [0n, -1n, "rt_b_append", null];
  } else if (al_equal(hn, "assoc")) {
    return [2n, 2n, "rt_b_assoc", null];
  } else if (al_equal(hn, "del")) {
    return [2n, 2n, "rt_b_map_del", null];
  } else if (al_equal(hn, "has")) {
    return [2n, 2n, "rt_b_map_has", null];
  } else if (al_equal(hn, "apply")) {
    return [2n, -1n, "rt_b_apply", "dyn"];
  } else if (al_equal(hn, "funcall")) {
    return [1n, -1n, "rt_b_funcall", "dyn"];
  } else if (al_equal(hn, "char-code")) {
    return [1n, 1n, "rt_b_char_code", null];
  } else if (al_equal(hn, "int")) {
    return [1n, 1n, "rt_b_int", null];
  } else if (al_equal(hn, "f64")) {
    return [1n, 1n, "rt_b_f64", null];
  } else if (al_equal(hn, "f64->int")) {
    return [1n, 1n, "rt_b_f64_to_int", null];
  } else if (al_equal(hn, "f64->str")) {
    return [1n, 1n, "rt_b_f64_to_str", null];
  } else if (al_equal(hn, "f64+")) {
    return [2n, 2n, "rt_b_f64_add", null];
  } else if (al_equal(hn, "f64-")) {
    return [2n, 2n, "rt_b_f64_sub", null];
  } else if (al_equal(hn, "f64*")) {
    return [2n, 2n, "rt_b_f64_mul", null];
  } else if (al_equal(hn, "f64/")) {
    return [2n, 2n, "rt_b_f64_div", null];
  } else if (al_equal(hn, "f64sqrt")) {
    return [1n, 1n, "rt_b_f64_sqrt", null];
  } else if (al_equal(hn, "f64-floor")) {
    return [1n, 1n, "rt_b_f64_floor", null];
  } else if (al_equal(hn, "f64-ceil")) {
    return [1n, 1n, "rt_b_f64_ceil", null];
  } else if (al_equal(hn, "f64-trunc")) {
    return [1n, 1n, "rt_b_f64_trunc", null];
  } else if (al_equal(hn, "f64<")) {
    return [2n, 2n, "rt_b_f64_lt", null];
  } else if (al_equal(hn, "f64>")) {
    return [2n, 2n, "rt_b_f64_gt", null];
  } else if (al_equal(hn, "f64=")) {
    return [2n, 2n, "rt_b_f64_eq", null];
  } else if (al_equal(hn, "format-sexp")) {
    return [1n, 1n, "rt_b_format_sexp", null];
  } else if (al_equal(hn, "ffi-ptr-add")) {
    return [2n, 2n, "rt_ffi_ptr_add", "ffi"];
  } else if (al_equal(hn, "ffi-read-bytes")) {
    return [2n, 2n, "rt_ffi_read_bytes", "ffi"];
  } else if (al_equal(hn, "ffi-write-bytes")) {
    return [3n, 3n, "rt_ffi_write_bytes", "ffi"];
  } else if (al_equal(hn, "ffi-read-str")) {
    return [2n, 2n, "rt_ffi_read_str", "ffi"];
  } else if (al_equal(hn, "ffi-read-cstr")) {
    return [2n, 2n, "rt_ffi_read_cstr", "ffi"];
  } else if (al_equal(hn, "ffi-read-i64")) {
    return [2n, 2n, "rt_ffi_read_i64", "ffi"];
  } else if (al_equal(hn, "ffi-read-i64-fx")) {
    return [2n, 2n, "rt_ffi_read_i64_fx", "ffi"];
  } else if (al_equal(hn, "ffi-write-i64")) {
    return [3n, 3n, "rt_ffi_write_i64", "ffi"];
  } else if (al_equal(hn, "ffi-read-i32")) {
    return [2n, 2n, "rt_ffi_read_i32", "ffi"];
  } else if (al_equal(hn, "ffi-read-u32")) {
    return [2n, 2n, "rt_ffi_read_u32", "ffi"];
  } else if (al_equal(hn, "ffi-write-i32")) {
    return [3n, 3n, "rt_ffi_write_i32", "ffi"];
  } else if (al_equal(hn, "ffi-read-f64")) {
    return [2n, 2n, "rt_ffi_read_f64", "ffi"];
  } else if (al_equal(hn, "ffi-write-f64")) {
    return [3n, 3n, "rt_ffi_write_f64", "ffi"];
  } else if (al_equal(hn, "ffi-read-f32")) {
    return [2n, 2n, "rt_ffi_read_f32", "ffi"];
  } else if (al_equal(hn, "ffi-write-f32")) {
    return [3n, 3n, "rt_ffi_write_f32", "ffi"];
  } else if (al_equal(hn, "ffi-read-u32-be")) {
    return [2n, 2n, "rt_ffi_read_u32_be", "ffi"];
  } else if (al_equal(hn, "ffi-write-u32-be")) {
    return [3n, 3n, "rt_ffi_write_u32_be", "ffi"];
  } else if (al_equal(hn, "ffi-read-u64-be")) {
    return [2n, 2n, "rt_ffi_read_u64_be", "ffi"];
  } else if (al_equal(hn, "ffi-write-u64-be")) {
    return [3n, 3n, "rt_ffi_write_u64_be", "ffi"];
  } else if (al_equal(hn, "ffi-alloc-buf")) {
    return [1n, 1n, "rt_ffi_alloc_buf", "ffi"];
  } else if (al_equal(hn, "ffi-free-buf")) {
    return [2n, 2n, "rt_ffi_free_buf", "ffi"];
  } else if (al_equal(hn, "ffi-state-get")) {
    return [0n, 0n, "rt_ffi_state_get", "ffi"];
  } else if (al_equal(hn, "ffi-state-set")) {
    return [1n, 1n, "rt_ffi_state_set", "ffi"];
  } else if (al_equal(hn, "ffi-handle-new")) {
    return [1n, 1n, "rt_ffi_handle_new", "ffi"];
  } else if (al_equal(hn, "ffi-handle-get")) {
    return [1n, 1n, "rt_ffi_handle_get", "ffi"];
  } else if (al_equal(hn, "ffi-handle-set")) {
    return [2n, 2n, "rt_ffi_handle_set", "ffi"];
  } else if (al_equal(hn, "ffi-handle-take")) {
    return [1n, 1n, "rt_ffi_handle_take", "ffi"];
  } else if (al_equal(hn, "ffi-handle-put")) {
    return [2n, 2n, "rt_ffi_handle_put", "ffi"];
  } else if (al_equal(hn, "ffi-handle-poison")) {
    return [1n, 1n, "rt_ffi_handle_poison", "ffi"];
  } else if (al_equal(hn, "ffi-handle-free")) {
    return [1n, 1n, "rt_ffi_handle_free", "ffi"];
  } else if (al_equal(hn, "ffi-handle-valid-p")) {
    return [1n, 1n, "rt_ffi_handle_valid_p", "ffi"];
  } else if (al_equal(hn, "ffi-secret-alloc")) {
    return [1n, 1n, "rt_ffi_secret_alloc", "ffi"];
  } else if (al_equal(hn, "ffi-zeroize!")) {
    return [2n, 2n, "rt_ffi_zeroize", "ffi"];
  } else if (al_equal(hn, "ffi-read-u8")) {
    return [2n, 2n, "rt_ffi_read_u8", "ffi"];
  } else if (al_equal(hn, "ffi-write-u8")) {
    return [3n, 3n, "rt_ffi_write_u8", "ffi"];
  } else if (al_equal(hn, "ffi-memcpy")) {
    return [3n, 3n, "rt_ffi_memcpy", "ffi"];
  } else if (al_equal(hn, "ffi-memset")) {
    return [3n, 3n, "rt_ffi_memset", "ffi"];
  } else if (al_equal(hn, "ffi-find-json-special")) {
    return [3n, 3n, "rt_ffi_find_json_special", "ffi"];
  } else if (al_equal(hn, "ffi-skip-json-ws")) {
    return [3n, 3n, "rt_ffi_skip_json_ws", "ffi"];
  } else if (al_equal(hn, "ffi-span-eq")) {
    return [3n, 3n, "rt_ffi_span_eq", "ffi"];
  } else if (al_equal(hn, "ffi-copy-at")) {
    return [5n, 5n, "rt_ffi_copy_at", "ffi"];
  } else if (al_equal(hn, "ffi-scan-copy-json-str")) {
    return [6n, 6n, "rt_ffi_scan_copy_json_str", "ffi"];
  } else if (al_equal(hn, "ffi-parse-i64-to")) {
    return [5n, 5n, "rt_ffi_parse_i64_to", "ffi"];
  } else if (al_equal(hn, "ffi-parse-f64-to")) {
    return [5n, 5n, "rt_ffi_parse_f64_to", "ffi"];
  } else if (al_equal(hn, "ffi-memeq")) {
    return [5n, 5n, "rt_ffi_memeq", "ffi"];
  } else if (al_equal(hn, "ffi-read-leb128-to")) {
    return [5n, 5n, "rt_ffi_read_leb128_to", "ffi"];
  } else if (al_equal(hn, "ffi-read-zigzag-to")) {
    return [5n, 5n, "rt_ffi_read_zigzag_to", "ffi"];
  } else if (al_equal(hn, "ffi-read-zigzag-array")) {
    return [5n, 5n, "rt_ffi_read_zigzag_array", "ffi"];
  } else if (al_equal(hn, "ffi-write-leb128")) {
    return [4n, 4n, "rt_ffi_write_leb128", "ffi"];
  } else if (al_equal(hn, "ffi-write-zigzag")) {
    return [4n, 4n, "rt_ffi_write_zigzag", "ffi"];
  } else if (al_equal(hn, "ffi-write-i64-dec")) {
    return [4n, 4n, "rt_ffi_write_i64_dec", "ffi"];
  } else if (al_equal(hn, "ffi-write-zigzag-from")) {
    return [5n, 5n, "rt_ffi_write_zigzag_from", "ffi"];
  } else if (al_equal(hn, "ffi-write-zigzag-array")) {
    return [5n, 5n, "rt_ffi_write_zigzag_array", "ffi"];
  } else if (al_equal(hn, "ffi-read-f64-vec")) {
    return [2n, 2n, "rt_ffi_read_f64_vec", "ffi"];
  } else if (al_equal(hn, "ffi-read-f64-vec-into!")) {
    return [3n, 3n, "rt_ffi_read_f64_vec_into", "ffi"];
  } else if (al_equal(hn, "ffi-write-f64-vec")) {
    return [3n, 3n, "rt_ffi_write_f64_vec", "ffi"];
  } else if (al_equal(hn, "ffi-read-i64-vec")) {
    return [2n, 2n, "rt_ffi_read_i64_vec", "ffi"];
  } else if (al_equal(hn, "ffi-write-i64-vec")) {
    return [3n, 3n, "rt_ffi_write_i64_vec", "ffi"];
  } else if (al_equal(hn, "ffi-f64-dot-ptr")) {
    return [3n, 3n, "rt_ffi_f64_dot_ptr", "ffi"];
  } else if (al_equal(hn, "ffi-f64-dot-norm-ptr")) {
    return [3n, 3n, "rt_ffi_f64_dot_norm_ptr", "ffi"];
  } else if (al_equal(hn, "cli-args")) {
    return [0n, 0n, "rt_b_cli_args", "io"];
  } else if (al_equal(hn, "append-file")) {
    return [2n, 2n, "rt_b_append_file", "fs-rw"];
  } else if (al_equal(hn, "fd-open")) {
    return [3n, 3n, "rt_b_fd_open", "fs-rw"];
  } else if (al_equal(hn, "fd-close")) {
    return [1n, 1n, "rt_b_fd_close", "fs-rw"];
  } else if (al_equal(hn, "fd-size")) {
    return [1n, 1n, "rt_b_fd_size", "fs-ro"];
  } else if (al_equal(hn, "fd-pread")) {
    return [3n, 3n, "rt_b_fd_pread", "fs-ro"];
  } else if (al_equal(hn, "fd-pwrite")) {
    return [3n, 3n, "rt_b_fd_pwrite", "fs-rw"];
  } else if (al_equal(hn, "fd-write-append")) {
    return [2n, 2n, "rt_b_fd_write_append", "fs-rw"];
  } else if (al_equal(hn, "fd-pread-u8")) {
    return [3n, 3n, "rt_b_fd_pread_u8", "fs-ro"];
  } else if (al_equal(hn, "fd-pwrite-u8")) {
    return [5n, 5n, "rt_b_fd_pwrite_u8", "fs-rw"];
  } else if (al_equal(hn, "fd-pwrite-u8-slice")) {
    return [5n, 5n, "rt_b_fd_pwrite_u8", "fs-rw"];
  } else if (al_equal(hn, "crc32c-u8-vec")) {
    return [4n, 4n, "rt_b_crc32c_u8_vec", null];
  } else if (al_equal(hn, "crc32c-str")) {
    return [4n, 4n, "rt_b_crc32c_str", null];
  } else if (al_equal(hn, "crc32-ieee-u8-vec")) {
    return [4n, 4n, "rt_b_crc32_ieee_u8_vec", null];
  } else if (al_equal(hn, "crc32-ieee-str")) {
    return [4n, 4n, "rt_b_crc32_ieee_str", null];
  } else if (al_equal(hn, "adler32-update")) {
    return [4n, 4n, "rt_b_adler32_update", null];
  } else if (al_equal(hn, "adler32-combine")) {
    return [3n, 3n, "rt_b_adler32_combine", null];
  } else if (al_equal(hn, "fd-fdatasync")) {
    return [1n, 1n, "rt_b_fd_fdatasync", "fs-rw"];
  } else if (al_equal(hn, "fd-ftruncate")) {
    return [2n, 2n, "rt_b_fd_ftruncate", "fs-rw"];
  } else if (al_equal(hn, "fd-fallocate")) {
    return [3n, 3n, "rt_b_fd_fallocate", "fs-rw"];
  } else if (al_equal(hn, "fd-fallocate-keep-size")) {
    return [3n, 3n, "rt_b_fd_fallocate_keep_size", "fs-rw"];
  } else if (al_equal(hn, "fd-fsync-dir")) {
    return [1n, 1n, "rt_b_fd_fsync_dir", "fs-rw"];
  } else if (al_equal(hn, "fd-flock")) {
    return [2n, 2n, "rt_b_fd_flock", "fs-rw"];
  } else if (al_equal(hn, "fd-mmap-ro")) {
    return [3n, 3n, "rt_b_fd_mmap_ro", "fs-ro"];
  } else if (al_equal(hn, "fd-munmap")) {
    return [1n, 1n, "rt_b_fd_munmap", "fs-ro"];
  } else if (al_equal(hn, "fd-mmap-len")) {
    return [1n, 1n, "rt_b_fd_mmap_len", "fs-ro"];
  } else if (al_equal(hn, "fd-mmap-read-u8")) {
    return [3n, 3n, "rt_b_fd_mmap_read_u8", "fs-ro"];
  } else if (al_equal(hn, "fd-mmap-read-i64")) {
    return [2n, 2n, "rt_b_fd_mmap_read_i64", "fs-ro"];
  } else if (al_equal(hn, "fd-mmap-read-i64-vec")) {
    return [3n, 3n, "rt_b_fd_mmap_read_i64_vec", "fs-ro"];
  } else if (al_equal(hn, "fd-mmap-read-f64-vec")) {
    return [3n, 3n, "rt_b_fd_mmap_read_f64_vec", "fs-ro"];
  } else if (al_equal(hn, "fd-mmap-read-i32-vec")) {
    return [3n, 3n, "rt_b_fd_mmap_read_i32_vec", "fs-ro"];
  } else if (al_equal(hn, "fd-mmap-read-f32-vec")) {
    return [3n, 3n, "rt_b_fd_mmap_read_f32_vec", "fs-ro"];
  } else if (al_equal(hn, "bytes-crc32c")) {
    return [3n, 3n, "rt_b_bytes_crc32c", null];
  } else if (al_equal(hn, "bytes-to-i64-vec")) {
    return [3n, 3n, "rt_b_bytes_to_i64_vec", null];
  } else if (al_equal(hn, "bytes-to-f64-vec")) {
    return [3n, 3n, "rt_b_bytes_to_f64_vec", null];
  } else if (al_equal(hn, "bytes-to-i32-vec")) {
    return [3n, 3n, "rt_b_bytes_to_i32_vec", null];
  } else if (al_equal(hn, "bytes-to-f32-vec")) {
    return [3n, 3n, "rt_b_bytes_to_f32_vec", null];
  } else if (al_equal(hn, "bytes-from-tvec")) {
    return [3n, 3n, "rt_b_bytes_from_tvec", null];
  } else if (al_equal(hn, "i32-vec-filter-range")) {
    return [5n, 5n, "rt_b_i32_vec_filter_range", null];
  } else if (al_equal(hn, "f64-vec-filter-sel")) {
    return [5n, 5n, "rt_b_f64_vec_filter_sel", null];
  } else if (al_equal(hn, "i32-vec-hist")) {
    return [4n, 4n, "rt_b_i32_vec_hist", null];
  } else if (al_equal(hn, "f64-vec-scatter-add")) {
    return [5n, 5n, "rt_b_f64_vec_scatter_add", null];
  } else if (al_equal(hn, "i64-vec-radix-part8")) {
    return [4n, 4n, "rt_b_i64_vec_radix_part8", null];
  } else if (al_equal(hn, "i32-vec-pack-cond")) {
    return [7n, 7n, "rt_b_i32_vec_pack_cond", null];
  } else if (al_equal(hn, "i64-vec-count-distinct-sel")) {
    return [2n, 2n, "rt_b_i64_vec_count_distinct_sel", null];
  } else if (al_equal(hn, "i64-vec-hash-sum")) {
    return [4n, 4n, "rt_b_i64_vec_hash_sum", null];
  } else if (al_equal(hn, "f64-vec-mul-add1")) {
    return [3n, 3n, "rt_b_f64_vec_mul_add1", null];
  } else if (al_equal(hn, "f64-vec-scatter-add2")) {
    return [6n, 6n, "rt_b_f64_vec_scatter_add2", null];
  } else if (al_equal(hn, "i32-vec-filter-sel")) {
    return [4n, 4n, "rt_b_i32_vec_filter_sel", null];
  } else if (al_equal(hn, "f64-vec-dot-sel")) {
    return [3n, 3n, "rt_b_f64_vec_dot_sel", null];
  } else if (al_equal(hn, "i32-vec-mask-range")) {
    return [5n, 5n, "rt_b_i32_vec_mask_range", null];
  } else if (al_equal(hn, "f64-vec-mask-filter")) {
    return [6n, 6n, "rt_b_f64_vec_mask_filter", null];
  } else if (al_equal(hn, "f64-vec-mask-dot")) {
    return [4n, 4n, "rt_b_f64_vec_mask_dot", null];
  } else if (al_equal(hn, "__xa_b_f64")) {
    return [1n, 1n, "rt_b_f64", null];
  } else if (al_equal(hn, "__xa_slice_chk")) {
    return [3n, 3n, "rt_slice_chk", null];
  } else if (al_equal(hn, "__xa_str_range_to_str")) {
    return [3n, 3n, "rt_str_range_to_str", null];
  } else if (al_equal(hn, "__xa_str_range_to_sym")) {
    return [3n, 3n, "rt_str_range_to_sym", null];
  } else if (al_equal(hn, "__xa_map_get_str_range")) {
    return [4n, 4n, "rt_map_get_str_range", null];
  } else if (al_equal(hn, "__xa_str_range_eq")) {
    return [4n, 4n, "rt_str_range_eq", null];
  } else {
    return al_or(xaAirLRtBuiltinEb(hn), () => xaAirLW13FpBuiltin(hn));
  }
}

/** Returns `(list min-args max-args rt-name cap-or-nil)` for `mut-bytes-*` builtins, else nil. */
// local
function xaAirLRtBuiltinMb(hn: unknown): unknown {
  if (al_equal(hn, "mut-bytes-len")) {
    return [1n, 1n, "rt_mut_bytes_len", null];
  } else if (al_equal(hn, "mut-bytes-u8-at")) {
    return [2n, 2n, "rt_mut_bytes_u8_at", null];
  } else if (al_equal(hn, "mut-bytes-u16-at")) {
    return [2n, 2n, "rt_mut_bytes_u16_at", null];
  } else if (al_equal(hn, "mut-bytes-u32-at")) {
    return [2n, 2n, "rt_mut_bytes_u32_at", null];
  } else if (al_equal(hn, "mut-bytes-i64-at")) {
    return [2n, 2n, "rt_mut_bytes_i64_at", null];
  } else if (al_equal(hn, "mut-bytes-set-u8!")) {
    return [3n, 3n, "rt_mut_bytes_set_u8", null];
  } else if (al_equal(hn, "mut-bytes-set-u16!")) {
    return [3n, 3n, "rt_mut_bytes_set_u16", null];
  } else if (al_equal(hn, "mut-bytes-set-u32!")) {
    return [3n, 3n, "rt_mut_bytes_set_u32", null];
  } else if (al_equal(hn, "mut-bytes-set-i64!")) {
    return [3n, 3n, "rt_mut_bytes_set_i64", null];
  } else if (al_equal(hn, "mut-bytes-fill!")) {
    return [4n, 4n, "rt_mut_bytes_fill", null];
  } else if (al_equal(hn, "mut-bytes-copy-from!")) {
    return [5n, 5n, "rt_mut_bytes_copy_from", null];
  } else if (al_equal(hn, "mut-bytes-swizzle4!")) {
    return [6n, 6n, "rt_mut_bytes_swizzle4", null];
  } else if (al_equal(hn, "mut-bytes-color-conv!")) {
    return [9n, 9n, "rt_mut_bytes_color_conv", null];
  } else if (al_equal(hn, "mut-bytes-png-unfilter-row!")) {
    return [9n, 9n, "rt_mut_bytes_png_unfilter", null];
  } else if (al_equal(hn, "mut-bytes-yuv420-to-rgba!")) {
    return [9n, 9n, "rt_mut_bytes_yuv420_to_rgba", null];
  } else {
    return null;
  }
}

/** Returns `(list min-args max-args rt-name cap-or-nil)` for builtins with first byte in `109..114` (`m`..`r`), else nil. */
export function xaAirLRtBuiltinMid(hn: unknown): unknown {
  if (al_truthy(stringEqAt(hn, 0n, "mut-bytes-"))) {
    return xaAirLRtBuiltinMb(hn);
  } else if (al_equal(hn, "nth")) {
    return [2n, 2n, "rt_b_nth", null];
  } else if (al_equal(hn, "put")) {
    return [3n, 3n, "rt_b_put", null];
  } else if (al_equal(hn, "reverse")) {
    return [1n, 1n, "rt_b_reverse", null];
  } else if (al_equal(hn, "member")) {
    return [2n, 2n, "rt_b_member", null];
  } else if (al_equal(hn, "make-map")) {
    return [0n, 0n, "rt_b_make_map", null];
  } else if (al_equal(hn, "map-has")) {
    return [2n, 2n, "rt_b_map_has", null];
  } else if (al_equal(hn, "map-del")) {
    return [2n, 2n, "rt_b_map_del", null];
  } else if (al_equal(hn, "map-len")) {
    return [1n, 1n, "rt_b_map_len", null];
  } else if (al_equal(hn, "map-keys")) {
    return [1n, 1n, "rt_b_map_keys", null];
  } else if (al_equal(hn, "map-from-pairs")) {
    return [1n, 1n, "rt_b_map_from_pairs", null];
  } else if (al_equal(hn, "map-merge")) {
    return [2n, 2n, "rt_b_map_merge", null];
  } else if (al_equal(hn, "map-fold")) {
    return [3n, 3n, "rt_b_map_fold", null];
  } else if (al_equal(hn, "number-to-string")) {
    return [1n, 1n, "rt_b_number_to_string", null];
  } else if (al_equal(hn, "numberp")) {
    return [1n, 1n, "rt_b_numberp", null];
  } else if (al_equal(hn, "parse-lisp")) {
    return [1n, 1n, "rt_b_parse_lisp", null];
  } else if (al_equal(hn, "print")) {
    return [0n, -1n, "rt_b_print", "io"];
  } else if (al_equal(hn, "print-err")) {
    return [0n, -1n, "rt_b_print_err", "io"];
  } else if (al_equal(hn, "read-line")) {
    return [0n, 0n, "rt_b_read_line", "io"];
  } else if (al_equal(hn, "proc-spawn")) {
    return [1n, 1n, "rt_b_proc_spawn", "exec"];
  } else if (al_equal(hn, "proc-write")) {
    return [2n, 2n, "rt_b_proc_write", "exec"];
  } else if (al_equal(hn, "proc-read-line")) {
    return [1n, 1n, "rt_b_proc_read_line", "exec"];
  } else if (al_equal(hn, "proc-wait")) {
    return [1n, 1n, "rt_b_proc_wait", "exec"];
  } else if (al_equal(hn, "read-file")) {
    return [1n, 1n, "rt_b_read_file", "fs-ro"];
  } else {
    return null;
  }
}

/** Returns `(list min-args max-args rt-name cap-or-nil)` for builtins with first byte `>= 115` (`s`..`z`), else nil. */
export function xaAirLRtBuiltinHi(hn: unknown): unknown {
  if (al_equal(hn, "str")) {
    return [1n, 1n, "rt_b_str", null];
  } else if (al_equal(hn, "sym")) {
    return [1n, 1n, "rt_b_sym", null];
  } else if ((al_equal(hn, "sub") || al_equal(hn, "substring"))) {
    return [3n, 3n, "rt_b_substring", null];
  } else if (al_equal(hn, "symbol-to-string")) {
    return [1n, 1n, "rt_b_symbol_to_string", null];
  } else if (al_equal(hn, "string-downcase")) {
    return [1n, 1n, "rt_b_string_downcase", null];
  } else if (al_equal(hn, "string-to-symbol")) {
    return [1n, 1n, "rt_b_string_to_symbol", null];
  } else if (al_equal(hn, "string-to-number")) {
    return [1n, 1n, "rt_b_string_to_number", null];
  } else if (al_equal(hn, "string-ref")) {
    return [2n, 2n, "rt_b_string_ref", null];
  } else if (al_equal(hn, "string-find")) {
    return [3n, 3n, "rt_b_string_find", null];
  } else if (al_equal(hn, "string-eq-at")) {
    return [3n, 3n, "rt_b_string_eq_at", null];
  } else if (al_equal(hn, "string-join")) {
    return [2n, 2n, "rt_b_string_join", null];
  } else if (al_equal(hn, "sha256")) {
    return [1n, 1n, "rt_b_sha256", null];
  } else if (al_equal(hn, "sys-argv")) {
    return [0n, 0n, "rt_b_sys_argv", "io"];
  } else if (al_equal(hn, "sys-time-ns")) {
    return [0n, 0n, "rt_b_sys_time_ns", "io"];
  } else if (al_equal(hn, "sys-wall-seconds")) {
    return [0n, 0n, "rt_b_sys_wall_seconds", "io"];
  } else if (al_equal(hn, "sys-random-bytes")) {
    return [1n, 1n, "rt_b_sys_random_bytes", "fs-ro"];
  } else if (al_equal(hn, "secret-slot-random")) {
    return [1n, 1n, "rt_b_secret_slot_random", "fs-ro"];
  } else if (al_equal(hn, "secret-slot-from-ffi")) {
    return [2n, 2n, "rt_b_secret_slot_from_ffi", "ffi"];
  } else if (al_equal(hn, "sys-fd-read-ptr")) {
    return [3n, 3n, "rt_b_sys_fd_read_ptr", "io+ffi"];
  } else if (al_equal(hn, "sys-fd-read-exact-ptr")) {
    return [3n, 3n, "rt_b_sys_fd_read_exact_ptr", "io+ffi"];
  } else if (al_equal(hn, "sys-fd-write-ptr")) {
    return [3n, 3n, "rt_b_sys_fd_write_ptr", "io+ffi"];
  } else if (al_equal(hn, "sys-fd-read-bytes")) {
    return [2n, 2n, "rt_b_sys_fd_read_bytes", "io+fs-ro"];
  } else if (al_equal(hn, "sys-fd-write-bytes")) {
    return [4n, 4n, "rt_b_sys_fd_write_bytes", "io+fs-rw"];
  } else if (al_equal(hn, "write-file")) {
    return [2n, 2n, "rt_b_write_file", "fs-rw"];
  } else if (al_equal(hn, "write-stdout")) {
    return [1n, 1n, "rt_b_write_stdout", "io"];
  } else if (al_equal(hn, "xa-try")) {
    return [1n, 1n, "rt_b_xa_try", "try"];
  } else if (al_equal(hn, "uring-probe")) {
    return [0n, 0n, "rt_b_uring_probe", "fs-ro"];
  } else if (al_equal(hn, "uring-batch-pwrite-sync")) {
    return [4n, 4n, "rt_b_uring_batch_pwrite_sync", "fs-rw"];
  } else if (al_equal(hn, "uring-batch-pread-u8")) {
    return [3n, 3n, "rt_b_uring_batch_pread_u8", "fs-ro"];
  } else if (al_equal(hn, "uring-open")) {
    return [1n, 1n, "rt_b_uring_open", "fs-ro"];
  } else if (al_equal(hn, "uring-close")) {
    return [1n, 1n, "rt_b_uring_close", "fs-ro"];
  } else if (al_equal(hn, "uring-ring-pwrite-sync")) {
    return [5n, 5n, "rt_b_uring_ring_pwrite_sync", "fs-rw"];
  } else if (al_equal(hn, "uring-ring-pread-u8")) {
    return [4n, 4n, "rt_b_uring_ring_pread_u8", "fs-ro"];
  } else {
    return null;
  }
}

/** Returns `(list min-args max-args rt-name cap-or-nil)` or nil, dispatched by first character before general fallback. */
export function xaAirLRtBuiltin(hn: unknown): unknown {
  const c0 = ((stringp(hn) && (al_len(hn) > 0n)) ? al_at(hn, 0n) : 0n);
  const hit = ((c0 < 109n) ? xaAirLRtBuiltinLo(hn) : ((c0 < 115n) ? xaAirLRtBuiltinMid(hn) : xaAirLRtBuiltinHi(hn)));
  if ((!(hit === null))) {
    return hit;
  } else {
    const bi = xaBuiltinInfo(hn);
    if ((bi === null)) {
      return null;
    } else {
      const ar = nth(0n, bi);
      const rt = nth(1n, bi);
      const rng = xaBuiltinArityRange(hn, ar);
      const cap = xaOpRequiredCap(hn);
      return [head(rng), tail(rng), rt, cap];
    }
  }
}

/** Left-fold a variadic arithmetic operator over evaluated SSA operands using binary AIR-H instructions. */
export function xaAirLFoldBinopLoop(op: unknown, acc: unknown, vnames: unknown, st: unknown): unknown {
  if ((vnames === null)) {
    return cons(acc, st);
  } else {
    const r = xaAirLEmit1("v", "val", op, [[sym("var"), acc], [sym("var"), head(vnames)]], st);
    return xaAirLFoldBinopLoop(op, head(r), tail(vnames), tail(r));
  }
}

/**
 * Fold the third and later operands of a direct +, - or * call, tagging each step `(attr vfold t)` so its cold path
 * (rt_add2_fold / rt_sub2_fold / rt_mul2_fold) raises alien-eval's f64-fold diagnostic for a non-f64 operand.
 */
export function xaAirLFoldArithLoop(op: unknown, acc: unknown, vnames: unknown, st: unknown): unknown {
  if ((vnames === null)) {
    return cons(acc, st);
  } else {
    const r = xaAirLEmit1Attrs("v", "val", op, [[sym("var"), acc], [sym("var"), head(vnames)]], [["vfold", true]], st);
    return xaAirLFoldArithLoop(op, head(r), tail(vnames), tail(r));
  }
}

/**
 * Left-fold a direct 2+ operand +, - or *: the first binary step is a plain AIR-H op (so (+ 1.5 2) still raises
 * "Expected integer") and every later step continues the fold through xa-air-l-fold-arith-loop.
 */
export function xaAirLFoldArith(op: unknown, vnames: unknown, st: unknown): unknown {
  const r = xaAirLEmit1("v", "val", op, [[sym("var"), head(vnames)], [sym("var"), head(tail(vnames))]], st);
  return xaAirLFoldArithLoop(op, head(r), tail(tail(vnames)), tail(r));
}

/** Right-fold reversed evaluated element SSA values into a linked list via `h.cons` instructions. */
export function xaAirLBuildListLoop(revVs: unknown, tailV: unknown, st: unknown): unknown {
  if ((revVs === null)) {
    return cons(tailV, st);
  } else {
    const r = xaAirLEmit1("p", "val", "h.cons", [[sym("var"), head(revVs)], [sym("var"), tailV]], st);
    return xaAirLBuildListLoop(tail(revVs), head(r), tail(r));
  }
}

/** Sequentially insert evaluated key/value SSA pairs into a map via `h.map.put` instructions. */
export function xaAirLBuildMapLoop(vs: unknown, curM: unknown, st: unknown): unknown {
  if ((vs === null)) {
    return cons(curM, st);
  } else {
    const k = head(vs);
    const v = nth(1n, vs);
    const r = xaAirLEmit1("m", "val", "h.map.put", [[sym("var"), curM], [sym("var"), k], [sym("var"), v]], st);
    return xaAirLBuildMapLoop(tail(tail(vs)), head(r), tail(r));
  }
}

/** Validate parallel `let` bindings for syntactic well-formedness and duplicate variable names. */
export function xaAirLCheckLetBinds(bs: unknown, seen: unknown): unknown {
  if ((bs === null)) {
    return xaAirOk(true);
  } else {
    const bn = xaAirLLetBindName(head(bs));
    if ((bn === null)) {
      return xaAirErr("air-lower: malformed let binding");
    } else {
      const nm = head(bn);
      if (al_truthy(xaSbHasP(nm, seen))) {
        return xaAirErr(("air-lower: duplicate let binding " + nm));
      } else {
        return xaAirLCheckLetBinds(tail(bs), xaSbPut(nm, true, seen));
      }
    }
  }
}

/** Validate `mv-let`/`bind` target variable symbols, rejecting non-symbols and duplicates. */
export function xaAirLCheckMvVars(vars: unknown, seen: unknown): unknown {
  if ((vars === null)) {
    return xaAirOk(true);
  } else {
    const v = head(vars);
    if ((!symbolp(v))) {
      return xaAirErr("air-lower: mv-let/bind target must be symbol");
    } else {
      const nm = xaAirLVarSymStr(v);
      if ((nm === null)) {
        return xaAirErr("air-lower: invalid mv-let/bind variable");
      } else if (al_truthy(xaSbHasP(nm, seen))) {
        return xaAirErr(("air-lower: duplicate mv-let/bind variable " + nm));
      } else {
        return xaAirLCheckMvVars(tail(vars), xaSbPut(nm, true, seen));
      }
    }
  }
}

/** Resolve an environment entry to its current SSA variable name, dereferencing `(mut key)` slots via state. */
export function xaAirLLookupVar(vh: unknown, st: unknown): unknown {
  if ((pairp(vh) && al_eq(head(vh), sym("mut")))) {
    return xaSbGetVal(nth(1n, vh), xaAirLStMutvals(st));
  } else {
    return vh;
  }
}

/**
 * Bind a lexical variable in the environment, allocating a threaded `(mut key)` slot when the name is
 * mutated by `__xa_setq`.
 */
export function xaAirLBindLex(nm: unknown, ssaVar: unknown, env: unknown, st0: unknown): unknown {
  const stD = ((xaAirLStDbg(st0) === null) ? st0 : xaDwsLRecordLocal(st0, nm, ssaVar));
  const st = ((xaAirLStFbip(stD) === null) ? stD : xaAirLUniqBind(stD, nm, ssaVar));
  const sq = xaAirLStSetqnames(st);
  if (((sq === null) || (xaSbHasP(nm, sq) === null))) {
    return cons(xaSbPut(nm, ssaVar, env), st);
  } else {
    const mid = xaAirLStMutid(st);
    const mkey = (nm + ("@" + numberToString(mid)));
    const nenv = xaSbPut(nm, [sym("mut"), mkey], env);
    const st1 = xaAirLStSetMut(st, xaAppendFast(xaAirLStMutkeys(st), [mkey]), xaSbPut(mkey, ssaVar, xaAirLStMutvals(st)), al_wrap((mid + 1n)));
    return cons(nenv, st1);
  }
}

/** Commit all evaluated parallel `let` bindings into the lexical environment and mutable-variable state. */
export function xaAirLBindParallelEnvSt(pairs: unknown, env: unknown, st: unknown): unknown {
  if ((pairs === null)) {
    return cons(env, st);
  } else {
    const p = head(pairs);
    const br = xaAirLBindLex(head(p), tail(p), env, st);
    return xaAirLBindParallelEnvSt(tail(pairs), head(br), tail(br));
  }
}

/** Bind `mv-let`/`bind` target variables to produced SSA values, threading mutable slots for `setq`-assigned names. */
export function xaAirLBindMvEnvSt(vars: unknown, vnames: unknown, env: unknown, st: unknown): unknown {
  if ((vars === null)) {
    return cons(env, st);
  } else {
    const nm = xaAirLVarSymStr(head(vars));
    if ((nm === null)) {
      return xaAirLBindMvEnvSt(tail(vars), tail(vnames), env, st);
    } else {
      const br = xaAirLBindLex(nm, head(vnames), env, st);
      return xaAirLBindMvEnvSt(tail(vars), tail(vnames), head(br), tail(br));
    }
  }
}

/** Bind a list of `(name . ssa-var)` pairs directly into an immutable lexical environment. */
export function xaAirLBindParallelEnv(pairs: unknown, env: unknown): unknown {
  if ((pairs === null)) {
    return env;
  } else {
    const p = head(pairs);
    return xaAirLBindParallelEnv(tail(pairs), xaSbPut(head(p), tail(p), env));
  }
}

/** Bind target variable symbols to SSA value names directly into an immutable lexical environment. */
export function xaAirLBindMvEnv(vars: unknown, vnames: unknown, env: unknown): unknown {
  if ((vars === null)) {
    return env;
  } else {
    const nm = xaAirLVarSymStr(head(vars));
    if ((nm === null)) {
      return xaAirLBindMvEnv(tail(vars), tail(vnames), env);
    } else {
      return xaAirLBindMvEnv(tail(vars), tail(vnames), xaSbPut(nm, head(vnames), env));
    }
  }
}

/** Collect `(var <ssa>)` branch arguments for an ordered list of active mutable-variable keys. */
export function xaAirLMutBlkArgsKeys(mkeys: unknown, mvals: unknown, acc: unknown): unknown {
  if ((mkeys === null)) {
    return reverse(acc);
  } else {
    const mv = xaSbGetVal(head(mkeys), mvals);
    return xaAirLMutBlkArgsKeys(tail(mkeys), mvals, cons([sym("var"), ((mv === null) ? "" : mv)], acc));
  }
}

/** Collect implicit branch arguments for all currently active mutable variables in state. */
export function xaAirLMutBlkArgs(st: unknown): unknown {
  const mkeys = xaAirLStMutkeys(st);
  if ((mkeys === null)) {
    return null;
  } else {
    return xaAirLMutBlkArgsKeys(mkeys, xaAirLStMutvals(st), null);
  }
}

/** Rebind active mutable-variable keys to the fresh SSA block parameters of a newly opened block. */
export function xaAirLPutMutParams(mkeys: unknown, mpnames: unknown, mvals: unknown): unknown {
  if (((mkeys === null) || (mpnames === null))) {
    return mvals;
  } else {
    return xaAirLPutMutParams(tail(mkeys), tail(mpnames), xaSbPut(head(mkeys), head(mpnames), mvals));
  }
}

/** Open a basic block and append fresh SSA block parameters for all active mutable variables. */
export function xaAirLOpenBlkMut(bname: unknown, bparams: unknown, battrs: unknown, st: unknown): unknown {
  const mkeys = xaAirLStMutkeys(st);
  if ((mkeys === null)) {
    return xaAirLOpenBlk(bname, bparams, battrs, st);
  } else {
    const vr = xaAirLFreshValsLoop("mv_", xaListLen(mkeys), st, null);
    const mpnames = head(vr);
    const st1 = tail(vr);
    const mparams = xaAirLParamsAddNilFacts(xaAirLMkDstSpecs(mpnames, null), null);
    const nmvals = xaAirLPutMutParams(mkeys, mpnames, xaAirLStMutvals(st1));
    const st2 = xaAirLStSetMut(st1, mkeys, nmvals, xaAirLStMutid(st1));
    return xaAirLOpenBlk(bname, xaAppendFast(bparams, mparams), battrs, st2);
  }
}

/**
 * Build an unconditional `jump` terminator forwarding explicit arguments plus all active
 * mutable-variable SSA values.
 */
export function xaAirLJumpTerm(target: unknown, argVars: unknown, st: unknown): unknown {
  const vargs = xaAirLMapVars(argVars, null);
  const margs = xaAirLMutBlkArgs(st);
  return xaAirMkTerm(
    "jump",
    [[sym("blk-ref"), target, ((margs === null) ? vargs : xaAppendFast(vargs, margs))]],
    null,
    null
  );
}

/** Build a conditional `br` terminator forwarding all active mutable-variable SSA values along both branches. */
export function xaAirLBrTerm(cvar: unknown, tBlk: unknown, fBlk: unknown, st: unknown): unknown {
  const margs = xaAirLMutBlkArgs(st);
  return xaAirMkTerm(
    "br",
    [[sym("var"), cvar], [sym("blk-ref"), tBlk, margs], [sym("blk-ref"), fBlk, margs]],
    null,
    null
  );
}

/** Carry a known-struct proof (see `xa-air-l-sacc-note`) from SSA value `v` to its refinement `nv`. */
export function xaAirLSaccCopy(v: unknown, nv: unknown, st: unknown): unknown {
  const km = xaAirLNthOrNil(xaAirLStFbip(st), 2n);
  const hit = ((km === null) ? null : xaSbGetVal(xaAirLSaccKey(v), km));
  if (pairp(hit)) {
    return xaAirLStSetFbipAt(st, 2n, xaSbPut(xaAirLSaccKey(nv), hit, km));
  } else {
    return st;
  }
}

/**
 * Emit an `h.refine` flow-sensitive type narrowing instruction at a branch target and rebind the refined variable
 * (the fixnum kind is the bare `fix` fact; every other predicate kind is a `(kind K)` fact). The refinement is the same
 * object, so it inherits the variable's ownership and known-struct facts (`xa-air-l-s1-km-copy`): a raw f64/i64 struct
 * parameter its own body-wrapping guard refines keeps its unchecked, unboxed field reads.
 */
export function xaAirLApplyRefine(bname: unknown, refInfo: unknown, env: unknown, st: unknown): unknown {
  if (((!(refInfo === null)) && al_equal(bname, nth(0n, refInfo)))) {
    const sym_2 = nth(1n, refInfo);
    const origV = nth(2n, refInfo);
    const kind = nth(3n, refInfo);
    const rr = xaAirLEmit1((sym_2 + "_r"), "val", "h.refine", [[sym("var"), origV], [sym("imm-fact"), (al_equal(kind, "fix") ? "fix" : ["kind", kind])]], st);
    return cons(
      xaSbPut(sym_2, head(rr), env),
      xaAirLRefineOwnCopy(sym_2, origV, head(rr), xaAirLS1KmCopy(origV, head(rr), tail(rr)))
    );
  } else {
    return cons(env, st);
  }
}

/**
 * Emit `h.check` runtime guards for each non-nil parameter guard slot on a self-tail-call edge so
 * recursive iterations enforce declared scalar parameter types identically to function entry. A descriptor
 * with no single AIR kind (the `int` union) re-enforces through the same member chain function entry uses.
 */
export function xaAirLApplyPguardsLoop(vnames: unknown, pguards: unknown, st: unknown, acc: unknown): unknown {
  if (((vnames === null) || (pguards === null))) {
    return cons(xaRevPrepend(acc, vnames), st);
  } else if ((head(pguards) === null)) {
    return xaAirLApplyPguardsLoop(tail(vnames), tail(pguards), st, cons(head(vnames), acc));
  } else if (stringp(xaAirLGkExpand(head(pguards)))) {
    const r = xaAirLEmit1("pg", "val", "h.check", [[sym("imm-kind"), xaAirLGkExpand(head(pguards))], [sym("var"), head(vnames)]], st);
    return xaAirLApplyPguardsLoop(tail(vnames), tail(pguards), tail(r), cons(head(r), acc));
  } else {
    const r = xaAirLEmitOneRetguardNonopt(head(vnames), xaAirLGkExpand(head(pguards)), st);
    return xaAirLApplyPguardsLoop(tail(vnames), tail(pguards), tail(r), cons(head(r), acc));
  }
}

/** Build a plain conditional `br` terminator without mutable-variable block arguments for local guard checks. */
export function xaAirLEmitBrPlain(cvar: unknown, tBlk: unknown, fBlk: unknown): unknown {
  return xaAirMkTerm(
    "br",
    [[sym("var"), cvar], [sym("blk-ref"), tBlk, null], [sym("blk-ref"), fBlk, null]],
    null,
    null
  );
}

/**
 * Branch to `bok` iff `v` is a plain tag-5 boxed vector (subtag 104 only, rejecting raw structs 120/152), else `btr`.
 * The vec-family test goes through `h.is`, whose own header read is lowered in H->L (so no AIR-H kind window
 * applies), and the subtag read is taken through an `h.refine (kind vec)` justified by that test, keeping the
 * `-5` offset in bounds for `xa-air-verify-mod` even when `v` still carries a disjoint fact such as `(kind pair)`.
 */
export function xaAirLEmitPlainVecGuardBr(v: unknown, bok: unknown, btr: unknown, st: unknown): unknown {
  const kr = xaAirLEmit1("pvk", "b1", "h.is", [[sym("imm-kind"), "vec"], [sym("var"), v]], st);
  const bh = xaAirLFreshBlk("pvh_", tail(kr));
  const st1 = xaAirLCloseBlk(xaAirLEmitBrPlain(head(kr), head(bh), btr), tail(bh));
  const st2 = xaAirLOpenBlk(head(bh), null, null, st1);
  const vvr = xaAirLEmit1("pvv", "val", "h.refine", [[sym("var"), v], [sym("imm-fact"), ["kind", "vec"]]], st2);
  const hdr = xaAirLEmit1("pvhd", "i64", "l.load", [[sym("imm-type"), "i64"], [sym("var"), head(vvr)], [sym("imm-i"), -5n]], tail(vvr));
  const subr = xaAirLEmit1("pvsb", "i64", "l.and", [[sym("var"), head(hdr)], [sym("imm-i"), 248n]], tail(hdr));
  const i104 = xaAirLEmit1("pv104", "b1", "l.eq", [[sym("var"), head(subr)], [sym("imm-i"), 104n]], tail(subr));
  return xaAirLCloseBlk(xaAirLEmitBrPlain(head(i104), bok, btr), tail(i104));
}

/** Mint a guard's success block, reusing the caller's block when a union member supplies one. */
export function xaAirLGuardOkBlk(pfx: unknown, bok0: unknown, st: unknown): unknown {
  if ((bok0 === null)) {
    return xaAirLFreshBlk(pfx, st);
  } else {
    return cons(bok0, st);
  }
}

/** Mint a guard's failure block: the caller's next-member block for a union member, else a private trap block. */
export function xaAirLGuardFailBlk(pfx: unknown, bfail: unknown, st: unknown): unknown {
  if ((bfail === null)) {
    return xaAirLFreshBlk(pfx, st);
  } else {
    return cons(bfail, st);
  }
}

/**
 * Close a guard emitted in trapping mode by raising `Type error` on the cold failure block and opening the
 * success block; a union member (non-nil `bfail`) leaves both blocks to the chain that owns them.
 */
export function xaAirLFinishGuardBlks(bok: unknown, btr: unknown, bfail: unknown, st: unknown): unknown {
  if ((bfail === null)) {
    const __th_1 = st;
    const __th_2 = xaAirLOpenBlk(btr, null, ["cold"], __th_1);
    const __th_3 = xaAirLCloseBlk(xaAirMkTerm("trap", [[sym("imm-sym"), "type"]], null, null), __th_2);
    return xaAirLOpenBlk(bok, null, null, __th_3);
  } else {
    return st;
  }
}

/**
 * Emit a runtime return guard validating a `(tuple ...)` plain boxed vector (subtag 104) of exact length `n`.
 * `bok0`/`bfail` are nil for a standalone guard (own success block, trap on failure) and name the chain's
 * blocks when this is one member of a `(or ...)` union guard.
 */
export function xaAirLEmitTupRetguard(v: unknown, n: unknown, bok0: unknown, bfail: unknown, st: unknown): unknown {
  const bl = xaAirLFreshBlk("tgl_", st);
  const okr = xaAirLGuardOkBlk("tgok_", bok0, tail(bl));
  const trr = xaAirLGuardFailBlk("tgtr_", bfail, tail(okr));
  const bok = head(okr);
  const btr = head(trr);
  if ((n === null)) {
    const __th_1 = xaAirLEmitPlainVecGuardBr(v, bok, btr, tail(trr));
    const __th_2 = xaAirLFinishGuardBlks(bok, btr, bfail, __th_1);
    return cons(v, __th_2);
  } else {
    const st1 = xaAirLEmitPlainVecGuardBr(v, head(bl), btr, tail(trr));
    const st2 = xaAirLOpenBlk(head(bl), null, null, st1);
    const vvr = xaAirLEmit1("tgv", "val", "h.refine", [[sym("var"), v], [sym("imm-fact"), ["kind", "vec"]]], st2);
    const lnr = xaAirLEmit1("tgln", "i64", "l.load", [[sym("imm-type"), "i64"], [sym("var"), head(vvr)], [sym("imm-i"), 3n]], tail(vvr));
    const lck = xaAirLEmit1("tglk", "b1", "l.eq", [[sym("var"), head(lnr)], [sym("imm-i"), n]], tail(lnr));
    const __th_1 = xaAirLCloseBlk(xaAirLEmitBrPlain(head(lck), bok, btr), tail(lck));
    const __th_2 = xaAirLFinishGuardBlks(bok, btr, bfail, __th_1);
    return cons(head(vvr), __th_2);
  }
}

/**
 * Emit a runtime return guard validating a Wave-T9B length-indexed typed vector (`f64-vec` .. `u8-vec`) of
 * exact length `n`: the AIR kind test, then the element count the header stores at +3. The count load runs on
 * the refined value, so its offset stays inside that kind's layout window for `xa-air-verify-mod`.
 * `bok0`/`bfail` are nil for a standalone guard and name the chain's blocks inside a `(or ...)` union guard.
 */
export function xaAirLEmitTvecRetguard(v: unknown, kind: unknown, n: unknown, bok0: unknown, bfail: unknown, st: unknown): unknown {
  const bl = xaAirLFreshBlk("tvl_", st);
  const okr = xaAirLGuardOkBlk("tvok_", bok0, tail(bl));
  const trr = xaAirLGuardFailBlk("tvtr_", bfail, tail(okr));
  const bok = head(okr);
  const btr = head(trr);
  const kr = xaAirLEmit1("tvk", "b1", "h.is", [[sym("imm-kind"), kind], [sym("var"), v]], tail(trr));
  const st1 = xaAirLCloseBlk(xaAirLEmitBrPlain(head(kr), head(bl), btr), tail(kr));
  const st2 = xaAirLOpenBlk(head(bl), null, null, st1);
  const vvr = xaAirLEmit1("tvv", "val", "h.refine", [[sym("var"), v], [sym("imm-fact"), ["kind", kind]]], st2);
  const lnr = xaAirLEmit1("tvln", "i64", "l.load", [[sym("imm-type"), "i64"], [sym("var"), head(vvr)], [sym("imm-i"), 3n]], tail(vvr));
  const lck = xaAirLEmit1("tvlk", "b1", "l.eq", [[sym("var"), head(lnr)], [sym("imm-i"), n]], tail(lnr));
  const __th_1 = xaAirLCloseBlk(xaAirLEmitBrPlain(head(lck), bok, btr), tail(lck));
  const __th_2 = xaAirLFinishGuardBlks(bok, btr, bfail, __th_1);
  return cons(head(vvr), __th_2);
}

/**
 * Emit a runtime guard validating an ADT value: a plain boxed vector whose slot-0 fixnum tag lies in
 * `[base, base + nvars)`. Returns the `vec`-refined value so field reads inside the guarded region stay in bounds.
 */
export function xaAirLEmitAdtRetguard(v: unknown, base: unknown, nvars: unknown, bok0: unknown, bfail: unknown, st: unknown): unknown {
  const bl = xaAirLFreshBlk("agl_", st);
  const bt = xaAirLFreshBlk("agt_", tail(bl));
  const blo = xaAirLFreshBlk("aglo_", tail(bt));
  const bhi = xaAirLFreshBlk("aghi_", tail(blo));
  const okr = xaAirLGuardOkBlk("agok_", bok0, tail(bhi));
  const trr = xaAirLGuardFailBlk("agtr_", bfail, tail(okr));
  const bok = head(okr);
  const btr = head(trr);
  const st1 = xaAirLEmitPlainVecGuardBr(v, head(bl), btr, tail(trr));
  const st2 = xaAirLOpenBlk(head(bl), null, null, st1);
  const vvr = xaAirLEmit1("agv", "val", "h.refine", [[sym("var"), v], [sym("imm-fact"), ["kind", "vec"]]], st2);
  const lnr = xaAirLEmit1("agln", "i64", "l.load", [[sym("imm-type"), "i64"], [sym("var"), head(vvr)], [sym("imm-i"), 3n]], tail(vvr));
  const lck = xaAirLEmit1("aglk", "b1", "l.ge", [[sym("var"), head(lnr)], [sym("imm-i"), 1n]], tail(lnr));
  const st3 = xaAirLCloseBlk(xaAirLEmitBrPlain(head(lck), head(bt), btr), tail(lck));
  const st4 = xaAirLOpenBlk(head(bt), null, null, st3);
  const t0r = xaAirLEmit1("agtg", "val", "l.load", [[sym("imm-type"), "val"], [sym("var"), head(vvr)], [sym("imm-i"), 11n]], st4);
  const fkr = xaAirLEmit1("agfk", "b1", "h.is", [[sym("imm-kind"), "fix"], [sym("var"), head(t0r)]], tail(t0r));
  const st5 = xaAirLCloseBlk(xaAirLEmitBrPlain(head(fkr), head(blo), btr), tail(fkr));
  const st6 = xaAirLOpenBlk(head(blo), null, null, st5);
  const tfr = xaAirLEmit1("agtf", "val", "h.refine", [[sym("var"), head(t0r)], [sym("imm-fact"), "fix"]], st6);
  const cbr = xaAirLEmitInt(base, tail(tfr));
  const g1r = xaAirLEmit1("agg1", "b1", "h.fx.ge", [[sym("var"), head(tfr)], [sym("var"), head(cbr)]], tail(cbr));
  const st7 = xaAirLCloseBlk(xaAirLEmitBrPlain(head(g1r), head(bhi), btr), tail(g1r));
  const st8 = xaAirLOpenBlk(head(bhi), null, null, st7);
  const cer = xaAirLEmitInt(al_wrap((base + nvars)), st8);
  const g2r = xaAirLEmit1("agg2", "b1", "h.fx.lt", [[sym("var"), head(tfr)], [sym("var"), head(cer)]], tail(cer));
  const __th_1 = xaAirLCloseBlk(xaAirLEmitBrPlain(head(g2r), bok, btr), tail(g2r));
  const __th_2 = xaAirLFinishGuardBlks(bok, btr, bfail, __th_1);
  return cons(head(vvr), __th_2);
}

/**
 * Emit a runtime guard validating a boxed (`struct`) or raw (`raw-f64-struct` / `raw-i64-struct`) struct value:
 * its kind, its exact field count, and its slot-0 tag symbol. The field reads go through an `h.refine` justified
 * by the kind test just branched on, so the header and slot offsets stay in bounds for `xa-air-verify-mod` even
 * when `v` still carries a disjoint fact such as `(kind pair)` (a union member sees exactly that).
 */
export function xaAirLEmitStructRetguard(v: unknown, gk: unknown, bok0: unknown, bfail: unknown, st: unknown): unknown {
  const isBoxed = al_eq(head(gk), sym("struct"));
  const kstr = (al_eq(head(gk), sym("raw-f64-struct")) ? "raw-f64-struct" : (al_eq(head(gk), sym("raw-i64-struct")) ? "raw-i64-struct" : "vec"));
  const nf = nth(1n, gk);
  const tsymStr = nth(2n, gk);
  const bl = xaAirLFreshBlk("sgl_", st);
  const bt = xaAirLFreshBlk("sgt_", tail(bl));
  const okr = xaAirLGuardOkBlk("sgok_", bok0, tail(bt));
  const trr = xaAirLGuardFailBlk("sgtr_", bfail, tail(okr));
  const bok = head(okr);
  const btr = head(trr);
  const st1 = (
    al_truthy(isBoxed)
      ? xaAirLEmitPlainVecGuardBr(v, head(bl), btr, tail(trr))
      : (() => {
        const kr = xaAirLEmit1("sgk", "b1", "h.is", [[sym("imm-kind"), kstr], [sym("var"), v]], tail(trr));
        return xaAirLCloseBlk(xaAirLEmitBrPlain(head(kr), head(bl), btr), tail(kr));
      })()
  );
  const st2 = xaAirLOpenBlk(head(bl), null, null, st1);
  const vvr = xaAirLEmit1("sgv", "val", "h.refine", [[sym("var"), v], [sym("imm-fact"), ["kind", kstr]]], st2);
  const sv = head(vvr);
  const rawP = al_bool((!(al_eq(head(gk), sym("struct")))));
  const lck = (
    al_truthy(rawP)
      ? (() => {
        const hdr = xaAirLEmit1("sghd", "i64", "l.load", [[sym("imm-type"), "i64"], [sym("var"), sv], [sym("imm-i"), -5n]], tail(vvr));
        const szr = xaAirLEmit1("sgsz", "i64", "l.shr", [[sym("var"), head(hdr)], [sym("imm-i"), 8n]], tail(hdr));
        return xaAirLEmit1("sglk", "b1", "l.eq", [[sym("var"), head(szr)], [sym("imm-i"), al_wrap((8n * al_wrap((nf + 2n))))]], tail(szr));
      })()
      : (() => {
        const lnr = xaAirLEmit1("sgln", "i64", "l.load", [[sym("imm-type"), "i64"], [sym("var"), sv], [sym("imm-i"), 3n]], tail(vvr));
        return xaAirLEmit1("sglk", "b1", "l.eq", [[sym("var"), head(lnr)], [sym("imm-i"), al_wrap((nf + 1n))]], tail(lnr));
      })()
  );
  const st3 = xaAirLCloseBlk(xaAirLEmitBrPlain(head(lck), head(bt), btr), tail(lck));
  const st4 = xaAirLOpenBlk(head(bt), null, null, st3);
  const t0r = xaAirLEmit1("sgt0", "val", "l.load", [[sym("imm-type"), "val"], [sym("var"), sv], [sym("imm-i"), (al_truthy(rawP) ? 3n : 11n)]], st4);
  const tgr = xaAirLQuoteEval(stringToSymbol(tsymStr), tail(t0r));
  const tck = xaAirLEmit1("sgtk", "b1", "h.eq", [[sym("var"), head(t0r)], [sym("var"), head(tgr)]], tail(tgr));
  const __th_1 = xaAirLCloseBlk(xaAirLEmitBrPlain(head(tck), bok, btr), tail(tck));
  const __th_2 = xaAirLFinishGuardBlks(bok, btr, bfail, __th_1);
  return cons(sv, __th_2);
}

/**
 * Emit one non-optional return-type guard (scalar `h.check`, boxed/raw struct, ADT, `pvec`, `tup`, or `(or ...)`
 * union) on `v`; a nested `(opt ...)` descriptor goes back through the nullable wrapper.
 */
export function xaAirLEmitOneRetguardNonopt(v: unknown, gk0: unknown, st: unknown): unknown {
  const gk = xaAirLGkExpand(gk0);
  if (stringp(gk)) {
    return xaAirLEmit1("rg", "val", "h.check", [[sym("imm-kind"), gk], [sym("var"), v]], st);
  } else if (al_truthy(xaAirLGkOrP(gk))) {
    return xaAirLEmitOrRetguard(v, tail(gk), st);
  } else if ((pairp(gk) && al_eq(head(gk), sym("opt")))) {
    return xaAirLEmitOneRetguard(v, gk, st);
  } else if ((pairp(gk) && al_eq(head(gk), sym("adt")))) {
    return xaAirLEmitAdtRetguard(v, nth(1n, gk), nth(2n, gk), null, null, st);
  } else if ((pairp(gk) &&
    (al_eq(head(gk), sym("struct")) ||
      al_eq(head(gk), sym("raw-f64-struct")) ||
      al_eq(head(gk), sym("raw-i64-struct"))))) {
    return xaAirLEmitStructRetguard(v, gk, null, null, st);
  } else if ((pairp(gk) && al_eq(head(gk), sym("pvec")))) {
    return xaAirLEmitPvecRetguard(v, null, null, st);
  } else if ((pairp(gk) && al_eq(head(gk), sym("tup")))) {
    return xaAirLEmitTupRetguard(v, nth(1n, gk), null, null, st);
  } else if (al_truthy(xaAirLGkTvecP(gk))) {
    return xaAirLEmitTvecRetguard(v, nth(1n, gk), nth(2n, gk), null, null, st);
  } else if (al_truthy(xaAirLGkSymlitP(gk))) {
    return xaAirLEmitSymlitRetguard(v, nth(1n, gk), null, null, st);
  } else if (al_truthy(xaAirLGkRecP(gk))) {
    return xaAirLEmitRecRetguard(v, nth(2n, gk), null, null, st);
  } else {
    return cons(v, st);
  }
}

/**
 * True for a Wave-T12 singleton symbol guard descriptor `(symlit "<name>")`. Carrying it as a first-class return
 * guard (not a body-wrapping `let`) keeps self and same-guard tail calls in tail position.
 */
export function xaAirLGkSymlitP(gk: unknown): unknown {
  return (pairp(gk) && (al_eq(head(gk), sym("symlit")) && (pairp(tail(gk)) && stringp(nth(1n, gk)))));
}

/**
 * Emit a singleton symbol guard: `v` must be `eq` to the interned symbol `nm`, so a wrong symbol and every
 * non-symbol fail. `bok0`/`bfail` are nil for a standalone trapping guard and name the chain's blocks when this
 * is one member of a `(or ...)` union guard.
 */
export function xaAirLEmitSymlitRetguard(v: unknown, nm: unknown, bok0: unknown, bfail: unknown, st: unknown): unknown {
  const okr = xaAirLGuardOkBlk("ylok_", bok0, st);
  const trr = xaAirLGuardFailBlk("yltr_", bfail, tail(okr));
  const bok = head(okr);
  const btr = head(trr);
  const sr = xaAirLEmitSym(nm, tail(trr));
  const ck = xaAirLEmit1("ylk", "b1", "h.eq", [[sym("var"), v], [sym("var"), head(sr)]], tail(sr));
  const __th_1 = xaAirLCloseBlk(xaAirLEmitBrPlain(head(ck), bok, btr), tail(ck));
  const __th_2 = xaAirLFinishGuardBlks(bok, btr, bfail, __th_1);
  return cons(v, __th_2);
}

/**
 * True for a Wave-T15 record guard descriptor `(rec "<canon>" "<predicate>")`. Equality of two descriptors compares
 * the full canonical shape, so a self or same-record tail call stays a direct tail call.
 */
export function xaAirLGkRecP(gk: unknown): unknown {
  return (
    pairp(gk) &&
    (
      al_eq(head(gk), sym("rec")) &&
      (pairp(tail(gk)) && (stringp(nth(1n, gk)) && (pairp(tail(tail(gk))) && stringp(nth(2n, gk)))))
    )
  );
}

/**
 * Emit a record guard: one call to the unit's pure predicate `pname`, which tests `mapp`, the declared keys and
 * field values and closed-record exactness; a nil answer fails. `bok0`/`bfail` are nil for a standalone trapping
 * guard and name the chain's blocks inside a `(or ...)` / `(opt ...)` guard.
 */
export function xaAirLEmitRecRetguard(v: unknown, pname: unknown, bok0: unknown, bfail: unknown, st: unknown): unknown {
  const okr = xaAirLGuardOkBlk("rcok_", bok0, st);
  const trr = xaAirLGuardFailBlk("rctr_", bfail, tail(okr));
  const bok = head(okr);
  const btr = head(trr);
  const cr = xaAirLEmit1("rcc", "val", "call", [[sym("imm-sym"), pname], [sym("var"), v]], tail(trr));
  const nr = xaAirLEmit1("rcn", "b1", "h.null?", [[sym("var"), head(cr)]], tail(cr));
  const __th_1 = xaAirLCloseBlk(xaAirLEmitBrPlain(head(nr), btr, bok), tail(nr));
  const __th_2 = xaAirLFinishGuardBlks(bok, btr, bfail, __th_1);
  return cons(v, __th_2);
}

/** True for a union guard descriptor `(cons 'or members)`: the value must satisfy at least one member. */
export function xaAirLGkOrP(gk: unknown): unknown {
  return (pairp(gk) && al_eq(head(gk), sym("or")));
}

/**
 * True for the `int` guard descriptor (spelled `int` or `integer` in source): the Alien integer type, whose
 * values are the 61-bit tagged fixnums and the heap BigInts alike, never an `f64`. It is kept as a descriptor
 * string rather than an AIR kind because no single header kind covers both representations, so the closed-world
 * analysis can still reason about it while `xa-air-l-gk-expand` turns it into a test at every emission site.
 */
export function xaAirLGkIntP(gk: unknown): unknown {
  return (stringp(gk) && (al_equal(gk, "int") || al_equal(gk, "integer")));
}

/**
 * Expand a scalar guard descriptor into one an emitter can lower directly: `int` becomes the `(or fix bigint)`
 * union matching `integerp` (a BigInt argument must never trap), `num` the `number` kind matching `numberp`
 * (fixnum, BigInt or `f64`), and every other descriptor passes through untouched. Both expansions use only
 * kinds `h.is` already lowers, so x86-64 and AArch64, `-O1` and `-O2` enforce the identical test.
 */
export function xaAirLGkExpand(gk: unknown): unknown {
  if (al_truthy(xaAirLGkIntP(gk))) {
    return [sym("or"), "fix", "bigint"];
  } else if ((stringp(gk) && al_equal(gk, "num"))) {
    return "number";
  } else {
    return gk;
  }
}

/** True for the kinds the `int` guard accepts: a tagged fixnum, a heap BigInt, or the union `"int"` (never `f64`). */
export function xaAirLIntKindP(k: unknown): unknown {
  return (al_equal(k, "fix") || (al_equal(k, "bigint") || al_equal(k, "int")));
}

/**
 * True for the head symbol of a composite guard descriptor, so a descriptor carried as the cdr of a dotted
 * `(cons 'opt inner)` is recognized as the whole inner descriptor and never read as a one-element list.
 */
export function xaAirLGkHeadP(h: unknown): unknown {
  return (
    al_eq(h, sym("or")) ||
    (
      al_eq(h, sym("opt")) ||
      (
        al_eq(h, sym("pvec")) ||
        (
          al_eq(h, sym("tup")) ||
          (
            al_eq(h, sym("adt")) ||
            (
              al_eq(h, sym("tvec")) ||
              (
                al_eq(h, sym("symlit")) ||
                (
                  al_eq(h, sym("rec")) ||
                  (
                    al_eq(h, sym("struct")) ||
                    (al_eq(h, sym("raw-f64-struct")) || al_eq(h, sym("raw-i64-struct")))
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
 * Inner descriptor of a nullable guard descriptor, accepting the canonical `(list 'opt inner)` spelling and the
 * dotted `(cons 'opt inner)` one a normalized `(? T)` type carries.
 */
export function xaAirLGkOptInner(gk: unknown): unknown {
  const d = tail(gk);
  if ((!pairp(d))) {
    return d;
  } else if (al_truthy(xaAirLGkHeadP(head(d)))) {
    return d;
  } else if ((tail(d) === null)) {
    return head(d);
  } else {
    return d;
  }
}

/**
 * True for an AIR kind name `h.is` can test (exactly the names `xa-air-h2l-kind-spec` lowers); an unknown name
 * would lower to a constant-false test, so a guard naming one is elided instead of rejecting every value.
 */
export function xaAirLKindTestableP(k: unknown): unknown {
  return (stringp(k) && al_bool((!(xaAirH2lKindSpec(k) === null))));
}

/** Emit an unconditional jump to `blk`, used when a guard descriptor carries no runtime check. */
export function xaAirLEmitGuardJump(v: unknown, blk: unknown, st: unknown): unknown {
  return cons(v, xaAirLCloseBlk(xaAirMkTerm("jump", [[sym("blk-ref"), blk, null]], null, null), st));
}

/** Emit a scalar kind test on `v` branching to `bok` or `bfail` (the non-trapping `h.is` form of `h.check`). */
export function xaAirLEmitKindTestBr(v: unknown, k: unknown, bok: unknown, bfail: unknown, st: unknown): unknown {
  if ((xaAirLKindTestableP(k) === null)) {
    return xaAirLEmitGuardJump(v, bok, st);
  } else {
    const kr = xaAirLEmit1("mgk", "b1", "h.is", [[sym("imm-kind"), k], [sym("var"), v]], st);
    return cons(v, xaAirLCloseBlk(xaAirLEmitBrPlain(head(kr), bok, bfail), tail(kr)));
  }
}

/** Emit a nullable guard test: `nil` short-circuits to `bok`, any other value must satisfy `inner`. */
export function xaAirLEmitOptTestBr(v: unknown, inner: unknown, bok: unknown, bfail: unknown, st: unknown): unknown {
  const knil = xaAirLEmit1("ogn", "b1", "h.null?", [[sym("var"), v]], st);
  const bchk = xaAirLFreshBlk("ogc_", tail(knil));
  const st1 = xaAirLCloseBlk(xaAirLEmitBrPlain(head(knil), bok, head(bchk)), tail(bchk));
  return xaAirLEmitGuardTestBr(v, inner, bok, bfail, xaAirLOpenBlk(head(bchk), null, null, st1));
}

/**
 * Emit one guard descriptor as a test on `v` branching to `bok` (passes) or `bfail` (fails), never trapping:
 * the building block union members chain through. An unrecognized descriptor jumps to `bok` (no check).
 */
export function xaAirLEmitGuardTestBr(v: unknown, gk0: unknown, bok: unknown, bfail: unknown, st: unknown): unknown {
  const gk = xaAirLGkExpand(gk0);
  if (al_equal(gk, 1n)) {
    return xaAirLEmitKindTestBr(v, "fix", bok, bfail, st);
  } else if (stringp(gk)) {
    return xaAirLEmitKindTestBr(v, gk, bok, bfail, st);
  } else if ((!pairp(gk))) {
    return xaAirLEmitGuardJump(v, bok, st);
  } else if (al_eq(head(gk), sym("or"))) {
    return xaAirLEmitOrMembersBr(v, tail(gk), bok, bfail, st);
  } else if (al_eq(head(gk), sym("opt"))) {
    return xaAirLEmitOptTestBr(v, xaAirLGkOptInner(gk), bok, bfail, st);
  } else if (al_eq(head(gk), sym("adt"))) {
    return xaAirLEmitAdtRetguard(v, nth(1n, gk), nth(2n, gk), bok, bfail, st);
  } else if ((al_eq(head(gk), sym("struct")) ||
    al_eq(head(gk), sym("raw-f64-struct")) ||
    al_eq(head(gk), sym("raw-i64-struct")))) {
    return xaAirLEmitStructRetguard(v, gk, bok, bfail, st);
  } else if (al_eq(head(gk), sym("pvec"))) {
    return xaAirLEmitPvecRetguard(v, bok, bfail, st);
  } else if (al_eq(head(gk), sym("tup"))) {
    return xaAirLEmitTupRetguard(v, nth(1n, gk), bok, bfail, st);
  } else if (al_eq(head(gk), sym("tvec"))) {
    return xaAirLEmitTvecRetguard(v, nth(1n, gk), nth(2n, gk), bok, bfail, st);
  } else if (al_truthy(xaAirLGkSymlitP(gk))) {
    return xaAirLEmitSymlitRetguard(v, nth(1n, gk), bok, bfail, st);
  } else if (al_truthy(xaAirLGkRecP(gk))) {
    return xaAirLEmitRecRetguard(v, nth(2n, gk), bok, bfail, st);
  } else {
    return xaAirLEmitGuardJump(v, bok, st);
  }
}

/**
 * Emit a short-circuiting chain of union member tests: the first member that accepts `v` jumps to `bok`, and
 * the last member's failure falls through to `bfail`. An empty member list carries no check.
 */
export function xaAirLEmitOrMembersBr(v: unknown, ms: unknown, bok: unknown, bfail: unknown, st: unknown): unknown {
  if ((ms === null)) {
    return xaAirLEmitGuardJump(v, bok, st);
  } else if ((tail(ms) === null)) {
    return xaAirLEmitGuardTestBr(v, head(ms), bok, bfail, st);
  } else {
    const bn = xaAirLFreshBlk("orn_", st);
    const r = xaAirLEmitGuardTestBr(v, head(ms), bok, head(bn), tail(bn));
    return xaAirLEmitOrMembersBr(v, tail(ms), bok, bfail, xaAirLOpenBlk(head(bn), null, null, tail(r)));
  }
}

/**
 * Emit a refined `(or "fix" "bigint")` (`int`) guard joining `h.refine fix` and `h.refine bigint` into a
 * block parameter so H->L multi-pred kind inference proves `"int"` (non-string) without extra runtime checks.
 */
export function xaAirLEmitIntRetguard(v: unknown, st: unknown): unknown {
  const bf = xaAirLFreshBlk("orfx_", st);
  const bn = xaAirLFreshBlk("orn_", tail(bf));
  const bb = xaAirLFreshBlk("orbg_", tail(bn));
  const bok = xaAirLFreshBlk("orok_", tail(bb));
  const btr = xaAirLFreshBlk("ortr_", tail(bok));
  const vr = xaAirLFreshVal("ori_", tail(btr));
  const kf = xaAirLEmit1("mgk", "b1", "h.is", [[sym("imm-kind"), "fix"], [sym("var"), v]], tail(vr));
  const st1 = xaAirLCloseBlk(xaAirLEmitBrPlain(head(kf), head(bf), head(bn)), tail(kf));
  const rf = xaAirLEmit1("rfx", "val", "h.refine", [[sym("var"), v], [sym("imm-fact"), "fix"]], xaAirLOpenBlk(head(bf), null, null, st1));
  const st2 = xaAirLCloseBlk(xaAirMkTerm("jump", [[sym("blk-ref"), head(bok), [[sym("var"), head(rf)]]]], null, null), tail(rf));
  const kb = xaAirLEmit1("mgk", "b1", "h.is", [[sym("imm-kind"), "bigint"], [sym("var"), v]], xaAirLOpenBlk(head(bn), null, null, st2));
  const st3 = xaAirLCloseBlk(xaAirLEmitBrPlain(head(kb), head(bb), head(btr)), tail(kb));
  const rb = xaAirLEmit1("rbg", "val", "h.refine", [[sym("var"), v], [sym("imm-fact"), ["kind", "bigint"]]], xaAirLOpenBlk(head(bb), null, ["cold"], st3));
  const st4 = xaAirLCloseBlk(xaAirMkTerm("jump", [[sym("blk-ref"), head(bok), [[sym("var"), head(rb)]]]], null, null), tail(rb));
  const __th_1 = st4;
  const __th_2 = xaAirLOpenBlk(head(btr), null, ["cold"], __th_1);
  const __th_3 = xaAirLCloseBlk(xaAirMkTerm("trap", [[sym("imm-sym"), "type"]], null, null), __th_2);
  const __th_4 = xaAirLOpenBlk(head(bok), [[head(vr), "val", null]], null, __th_3);
  return cons(head(vr), __th_4);
}

/**
 * Emit a union return guard: `v` must satisfy at least one member descriptor, else it raises `Type error`.
 * The result keeps the unrefined value because each member proves a different kind on its own edge.
 */
export function xaAirLEmitOrRetguard(v: unknown, ms: unknown, st: unknown): unknown {
  if ((al_equal(ms, ["fix", "bigint"]) || al_equal(ms, ["bigint", "fix"]))) {
    return xaAirLEmitIntRetguard(v, st);
  } else {
    const bok = xaAirLFreshBlk("orok_", st);
    const btr = xaAirLFreshBlk("ortr_", tail(bok));
    const r = xaAirLEmitOrMembersBr(v, ms, head(bok), head(btr), tail(btr));
    const __th_1 = tail(r);
    const __th_2 = xaAirLOpenBlk(head(btr), null, ["cold"], __th_1);
    const __th_3 = xaAirLCloseBlk(xaAirMkTerm("trap", [[sym("imm-sym"), "type"]], null, null), __th_2);
    const __th_4 = xaAirLOpenBlk(head(bok), null, null, __th_3);
    return cons(v, __th_4);
  }
}

/** Emit one return-type guard on `v`, handling optional `(? T)` (`(opt inner-gk)`) by short-circuiting `nil`. */
export function xaAirLEmitOneRetguard(v: unknown, gk: unknown, st: unknown): unknown {
  if ((pairp(gk) && al_eq(head(gk), sym("opt")))) {
    const knil = xaAirLEmit1("ogn", "b1", "h.null?", [[sym("var"), v]], st);
    const bchk = xaAirLFreshBlk("ogc_", tail(knil));
    const bok = xaAirLFreshBlk("ogok_", tail(bchk));
    const st1 = xaAirLCloseBlk(xaAirLEmitBrPlain(head(knil), head(bok), head(bchk)), tail(bok));
    const st2 = xaAirLOpenBlk(head(bchk), null, null, st1);
    const ir = xaAirLEmitOneRetguardNonopt(v, xaAirLGkOptInner(gk), st2);
    const __th_1 = xaAirLCloseBlk(xaAirMkTerm("jump", [[sym("blk-ref"), head(bok), null]], null, null), tail(ir));
    const __th_2 = xaAirLOpenBlk(head(bok), null, null, __th_1);
    return cons(v, __th_2);
  } else {
    return xaAirLEmitOneRetguardNonopt(v, gk, st);
  }
}

/**
 * Emit a full AIR-H return guard validating all `xa-pvec-ok-p` invariants (N-10) on value `v`:
 * 5-slot plain vec tagged `'__pvec`, fixnum `cnt >= 0`, fixnum `shift` in `{5,10,...,60}`,
 * 32-slot `tail` vec, and `nil` or 32-slot `root` vec. `bok0`/`bfail` name the chain's blocks when this is
 * one member of a `(or ...)` union guard, and are nil for a standalone trapping guard.
 */
export function xaAirLEmitPvecRetguard(v: unknown, bok0: unknown, bfail: unknown, st: unknown): unknown {
  const bl = xaAirLFreshBlk("pvl_", st);
  const bt = xaAirLFreshBlk("pvt_", tail(bl));
  const bc = xaAirLFreshBlk("pvc_", tail(bt));
  const bcg = xaAirLFreshBlk("pvcg_", tail(bc));
  const bs = xaAirLFreshBlk("pvs_", tail(bcg));
  const bsg = xaAirLFreshBlk("pvsg_", tail(bs));
  const bsl = xaAirLFreshBlk("pvsl_", tail(bsg));
  const bsm = xaAirLFreshBlk("pvsm_", tail(bsl));
  const btl = xaAirLFreshBlk("pvtl_", tail(bsm));
  const btll = xaAirLFreshBlk("pvtll_", tail(btl));
  const br = xaAirLFreshBlk("pvr_", tail(btll));
  const brv = xaAirLFreshBlk("pvrv_", tail(br));
  const brvl = xaAirLFreshBlk("pvrvl_", tail(brv));
  const okr = xaAirLGuardOkBlk("pvok_", bok0, tail(brvl));
  const trr = xaAirLGuardFailBlk("pvtr_", bfail, tail(okr));
  const bok = head(okr);
  const btr = head(trr);
  const st1 = xaAirLEmitPlainVecGuardBr(v, head(bl), btr, tail(trr));
  const st2 = xaAirLOpenBlk(head(bl), null, null, st1);
  const lnr = xaAirLEmit1("pvln", "val", "h.vec.len", [[sym("var"), v]], st2);
  const c5 = xaAirLEmitInt(5n, tail(lnr));
  const lck = xaAirLEmit1("pvlk", "b1", "h.fx.eq", [[sym("var"), head(lnr)], [sym("var"), head(c5)]], tail(c5));
  const st3 = xaAirLCloseBlk(xaAirLEmitBrPlain(head(lck), head(bt), btr), tail(lck));
  const st4 = xaAirLOpenBlk(head(bt), null, null, st3);
  const c0 = xaAirLEmitInt(0n, st4);
  const t0r = xaAirLEmit1("pvt0", "val", "h.vec.ref", [[sym("var"), v], [sym("var"), head(c0)]], tail(c0));
  const tgr = xaAirLQuoteEval(sym("__pvec"), tail(t0r));
  const tck = xaAirLEmit1("pvtk", "b1", "h.eq", [[sym("var"), head(t0r)], [sym("var"), head(tgr)]], tail(tgr));
  const st5 = xaAirLCloseBlk(xaAirLEmitBrPlain(head(tck), head(bc), btr), tail(tck));
  const st6 = xaAirLOpenBlk(head(bc), null, null, st5);
  const c1 = xaAirLEmitInt(1n, st6);
  const cntr = xaAirLEmit1("pvcnt", "val", "h.vec.ref", [[sym("var"), v], [sym("var"), head(c1)]], tail(c1));
  const cfix = xaAirLEmit1("pvcf", "b1", "h.is", [[sym("imm-kind"), "fix"], [sym("var"), head(cntr)]], tail(cntr));
  const st7 = xaAirLCloseBlk(xaAirLEmitBrPlain(head(cfix), head(bcg), btr), tail(cfix));
  const st8 = xaAirLOpenBlk(head(bcg), null, null, st7);
  const z0 = xaAirLEmitInt(0n, st8);
  const cge = xaAirLEmit1("pvcg", "b1", "h.fx.ge", [[sym("var"), head(cntr)], [sym("var"), head(z0)]], tail(z0));
  const st9 = xaAirLCloseBlk(xaAirLEmitBrPlain(head(cge), head(bs), btr), tail(cge));
  const st10 = xaAirLOpenBlk(head(bs), null, null, st9);
  const c2 = xaAirLEmitInt(2n, st10);
  const shfr = xaAirLEmit1("pvshf", "val", "h.vec.ref", [[sym("var"), v], [sym("var"), head(c2)]], tail(c2));
  const sfix = xaAirLEmit1("pvsf", "b1", "h.is", [[sym("imm-kind"), "fix"], [sym("var"), head(shfr)]], tail(shfr));
  const st11 = xaAirLCloseBlk(xaAirLEmitBrPlain(head(sfix), head(bsg), btr), tail(sfix));
  const st12 = xaAirLOpenBlk(head(bsg), null, null, st11);
  const k5 = xaAirLEmitInt(5n, st12);
  const sge5 = xaAirLEmit1("pvsg5", "b1", "h.fx.ge", [[sym("var"), head(shfr)], [sym("var"), head(k5)]], tail(k5));
  const st13 = xaAirLCloseBlk(xaAirLEmitBrPlain(head(sge5), head(bsl), btr), tail(sge5));
  const st14 = xaAirLOpenBlk(head(bsl), null, null, st13);
  const k60 = xaAirLEmitInt(60n, st14);
  const sle60 = xaAirLEmit1("pvsl60", "b1", "h.fx.le", [[sym("var"), head(shfr)], [sym("var"), head(k60)]], tail(k60));
  const st15 = xaAirLCloseBlk(xaAirLEmitBrPlain(head(sle60), head(bsm), btr), tail(sle60));
  const st16 = xaAirLOpenBlk(head(bsm), null, null, st15);
  const k60b = xaAirLEmitInt(60n, st16);
  const seq60 = xaAirLEmit1("pvse60", "b1", "h.fx.eq", [[sym("var"), head(shfr)], [sym("var"), head(k60b)]], tail(k60b));
  const bmask = xaAirLFreshBlk("pvmk_", tail(seq60));
  const st17 = xaAirLCloseBlk(xaAirLEmitBrPlain(head(seq60), head(btl), head(bmask)), tail(bmask));
  const st18 = xaAirLOpenBlk(head(bmask), null, null, st17);
  const km = xaAirLEmitInt(37191016277640224n, st18);
  const k1 = xaAirLEmitInt(1n, tail(km));
  const shr1 = xaAirLEmit1("pvshr", "val", "h.fx.shr", [[sym("var"), head(km)], [sym("var"), head(shfr)]], tail(k1));
  const and1 = xaAirLEmit1("pvand", "val", "h.fx.and", [[sym("var"), head(shr1)], [sym("var"), head(k1)]], tail(shr1));
  const meq1 = xaAirLEmit1("pvmeq", "b1", "h.fx.eq", [[sym("var"), head(and1)], [sym("var"), head(k1)]], tail(and1));
  const st19 = xaAirLCloseBlk(xaAirLEmitBrPlain(head(meq1), head(btl), btr), tail(meq1));
  const st20 = xaAirLOpenBlk(head(btl), null, null, st19);
  const c4 = xaAirLEmitInt(4n, st20);
  const tlr = xaAirLEmit1("pvtl", "val", "h.vec.ref", [[sym("var"), v], [sym("var"), head(c4)]], tail(c4));
  const tlvec = xaAirLEmit1("pvtlv", "b1", "h.is", [[sym("imm-kind"), "vec"], [sym("var"), head(tlr)]], tail(tlr));
  const st21 = xaAirLCloseBlk(xaAirLEmitBrPlain(head(tlvec), head(btll), btr), tail(tlvec));
  const st22 = xaAirLOpenBlk(head(btll), null, null, st21);
  const tlln = xaAirLEmit1("pvtll", "val", "h.vec.len", [[sym("var"), head(tlr)]], st22);
  const k32a = xaAirLEmitInt(32n, tail(tlln));
  const tllck = xaAirLEmit1("pvtlk", "b1", "h.fx.eq", [[sym("var"), head(tlln)], [sym("var"), head(k32a)]], tail(k32a));
  const st23 = xaAirLCloseBlk(xaAirLEmitBrPlain(head(tllck), head(br), btr), tail(tllck));
  const st24 = xaAirLOpenBlk(head(br), null, null, st23);
  const c3 = xaAirLEmitInt(3n, st24);
  const rtr = xaAirLEmit1("pvrt", "val", "h.vec.ref", [[sym("var"), v], [sym("var"), head(c3)]], tail(c3));
  const rtnil = xaAirLEmit1("pvrn", "b1", "h.null?", [[sym("var"), head(rtr)]], tail(rtr));
  const st25 = xaAirLCloseBlk(xaAirLEmitBrPlain(head(rtnil), bok, head(brv)), tail(rtnil));
  const st26 = xaAirLOpenBlk(head(brv), null, null, st25);
  const rtvec = xaAirLEmit1("pvrv", "b1", "h.is", [[sym("imm-kind"), "vec"], [sym("var"), head(rtr)]], st26);
  const st27 = xaAirLCloseBlk(xaAirLEmitBrPlain(head(rtvec), head(brvl), btr), tail(rtvec));
  const st28 = xaAirLOpenBlk(head(brvl), null, null, st27);
  const rtln = xaAirLEmit1("pvrl", "val", "h.vec.len", [[sym("var"), head(rtr)]], st28);
  const k32b = xaAirLEmitInt(32n, tail(rtln));
  const rtlck = xaAirLEmit1("pvrlk", "b1", "h.fx.eq", [[sym("var"), head(rtln)], [sym("var"), head(k32b)]], tail(k32b));
  const __th_1 = xaAirLCloseBlk(xaAirLEmitBrPlain(head(rtlck), bok, btr), tail(rtlck));
  const __th_2 = xaAirLFinishGuardBlks(bok, btr, bfail, __th_1);
  return cons(v, __th_2);
}

/** Emit return type guards for each non-nil guard slot before a function returns. */
export function xaAirLApplyRetguardsLoop(rvars: unknown, rguards: unknown, st: unknown, acc: unknown): unknown {
  if (((rvars === null) || (rguards === null))) {
    return cons(xaRevPrepend(acc, rvars), st);
  } else if ((head(rguards) === null)) {
    return xaAirLApplyRetguardsLoop(tail(rvars), tail(rguards), st, cons(head(rvars), acc));
  } else {
    const r = xaAirLEmitOneRetguard(head(rvars), head(rguards), st);
    return xaAirLApplyRetguardsLoop(tail(rvars), tail(rguards), tail(r), cons(head(r), acc));
  }
}

/**
 * Classify the current function's tail-call return guard for `rt_tail_guard`: nil (var-results, direct tailcall),
 * `"any"` (MV truncation only), `"<kind>"` (primitive type guard + truncation, which `(pid M)` normalizes into),
 * or `'unsupported` (struct/ADT/`pvec`/tuple/union/MV, all composite checks that need a full post-call guard, and
 * any raw `f64` return, whose caller reads an FP register that no tagged-`val` tail callee writes).
 */
export function xaAirLTailRetguardKind(st: unknown): unknown {
  const rcnt = xaAirLStRetcnt(st);
  const rguards = xaAirLStRetguards(st);
  if (((rcnt < 0n) && (rguards === null))) {
    return null;
  } else if (al_equal(xaAirLRccCurRty(st), "f64")) {
    return sym("unsupported");
  } else if ((rcnt === 1n)) {
    if ((rguards === null)) {
      return "any";
    } else if ((tail(rguards) === null)) {
      const g0 = head(rguards);
      if ((g0 === null)) {
        return "any";
      } else if (al_equal(g0, "strbuf")) {
        return sym("unsupported");
      } else if (al_truthy(xaAirLGkIntP(g0))) {
        return sym("unsupported");
      } else if (stringp(g0)) {
        return g0;
      } else {
        return sym("unsupported");
      }
    } else {
      return sym("unsupported");
    }
  } else {
    return sym("unsupported");
  }
}

/**
 * Extract the static or dynamic (`"call"` / join / handler) result-count metadata carried by a lowered
 * value result.
 */
export function xaAirLResultCount(vres: unknown): unknown {
  const count = nth(3n, vres);
  if ((!(count === null))) {
    return count;
  } else if (al_eq(head(vres), sym("ok"))) {
    return 1n;
  } else {
    return xaListLen(nth(1n, vres));
  }
}

/**
 * Emit `h.catch.exit` on normal or local-return exit from `catch-return`, attaching result-count
 * metadata for multi-value handlers.
 */
export function xaAirLEmitCatchExit(handler: unknown, vres: unknown, st: unknown): unknown {
  if ((handler === null)) {
    return xaAirLEmit0("h.catch.exit", null, st);
  } else {
    const count = xaAirLResultCount(vres);
    const args = (al_equal(count, "call") ? [[sym("var"), head(nth(1n, vres))]] : null);
    const attrs = [["catch-result-count", count]];
    return xaAirLEmitInst(xaAirMkInst(null, "h.catch.exit", args, null, null, attrs), st);
  }
}

/**
 * Coerce a lowered expression result to the caller's expected value arity, or emit return guards and
 * close the block with `ret` in tail position.
 */
export function xaAirLFinishVal(vres: unknown, inTail: unknown, wantMv: unknown, st: unknown): unknown {
  if ((al_eq(head(vres), sym("err")) || al_eq(head(vres), sym("term")))) {
    return cons(vres, st);
  } else if ((inTail === null)) {
    const tag = head(vres);
    if ((al_eq(tag, sym("ok")) && (wantMv > 1n))) {
      const pr = xaAirLPadValsLoop([nth(1n, vres)], wantMv, st, null);
      return cons([sym("mv"), head(pr), null, 1n], tail(pr));
    } else if ((al_eq(tag, sym("mv")) && (wantMv === 1n))) {
      const vs = nth(1n, vres);
      if (pairp(vs)) {
        return cons([sym("ok"), head(vs)], st);
      } else {
        const nr = xaAirLEmitNil(st);
        return cons([sym("ok"), head(nr)], tail(nr));
      }
    } else {
      return cons(vres, st);
    }
  } else {
    const rcnt = xaAirLStRetcnt(st);
    const vs = (al_eq(head(vres), sym("ok")) ? [nth(1n, vres)] : nth(1n, vres));
    const pr = ((rcnt < 0n) ? cons(vs, st) : ((xaListLen(vs) < rcnt) ? xaAirLPadValsLoop(vs, rcnt, st, null) : cons(xaAirLTakeN(vs, rcnt, null), st)));
    const rguards = xaAirLStRetguards(st);
    const gr0 = ((rguards === null) ? pr : xaAirLApplyRetguardsLoop(head(pr), rguards, tail(pr), null));
    const gr = (
      ((rcnt === 1n) && pairp(head(gr0)) && al_equal(xaAirLRccCurRty(tail(gr0)), "f64"))
        ? (() => {
          const u = xaAirLEmit1("ur", "f64", "h.f64.unbox", [[sym("var"), head(head(gr0))]], tail(gr0));
          return cons([head(u)], tail(u));
        })()
        : gr0
    );
    const rvars = head(gr);
    const st1 = tail(gr);
    const attrs = (
      (rcnt < 0n)
        ? ((nth(3n, vres) === null) ? nth(2n, vres) : [["catch-result-count", nth(3n, vres)]])
        : null
    );
    const term = xaAirMkTerm("ret", xaAirLMapVars(rvars, null), null, attrs);
    return cons([sym("term")], xaAirLCloseBlk(term, st1));
  }
}

/**
 * True when every non-nil caller return guard slot is implied by the callee's own (identical) declared guard,
 * i.e. a tail call may skip the caller's guard because the callee checks its result itself.
 */
export function xaAirLRetGuardsCoveredP(caller: unknown, callee: unknown): unknown {
  if ((caller === null)) {
    return true;
  } else if ((callee === null)) {
    return null;
  } else if (((head(caller) === null) || al_equal(head(caller), head(callee)))) {
    return xaAirLRetGuardsCoveredP(tail(caller), tail(callee));
  } else {
    return null;
  }
}

/** Slow path of `xa-air-l-apply-retcnt-defs`: rebuilds `d` and updates `fn-sigs` when `rc` or `exact-m` changed. */
// local
function xaAirLApplyRetcntUpd(d: unknown, fname: unknown, rc: unknown, ex: unknown, rest: unknown, fnRetMap: unknown, exactM: unknown, fnSigs: unknown, acc: unknown): unknown {
  const params = nth(1n, d);
  const caps = nth(3n, d);
  const fbip = ((xaListLen(d) > 10n) ? nth(10n, d) : null);
  const nd = (
    (rc === nth(2n, d))
      ? d
      : xaAppendFast(
        [
          fname,
          params,
          rc,
          caps,
          nth(4n, d),
          nth(5n, d),
          nth(6n, d),
          nth(7n, d),
          nth(8n, d),
          nth(9n, d),
          fbip
        ],
        xaAirLDefTail(d, 11n)
      )
  );
  const nsigs = xaSbPut(fname, [xaListLen(params), rc, caps, nth(7n, d), ex], fnSigs);
  return xaAirLApplyRetcntDefs(rest, fnRetMap, exactM, nsigs, cons(nd, acc));
}

