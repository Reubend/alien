// [Alien pure view (ts) | 253 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
function mapPut(m: any, k: any, v: any): any { const out = new Map(m); out.set(k, v); return out; }
function mapDel(m: any, k: any): any { const out = new Map(m); out.delete(k); return out; }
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
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Single-pass `let` binding splitter for `xa-air-l-cw-ev-form`: returns `(names . rhss)` or `'bad` on malformed binding. */
export function xaAirLCwLetSplit(bs: unknown, nacc: unknown, racc: unknown): unknown {
  if ((bs === null)) {
    return cons(reverse(nacc), reverse(racc));
  } else if ((!pairp(bs))) {
    return sym("bad");
  } else {
    const p = xaAirLLetBindName(head(bs));
    if ((p === null)) {
      return sym("bad");
    } else {
      return xaAirLCwLetSplit(tail(bs), cons(head(p), nacc), cons(nth(1n, p), racc));
    }
  }
}

/** Recognize an unshadowed `cond` default clause test (`t`, `else`, or `otherwise`) against symbol-keyed local scope `vm`. */
export function xaAirLCwCondDefaultP(tst: unknown, vm: unknown, fnSigs: unknown): unknown {
  if (al_eq(tst, true)) {
    return (al_bool((!vm.has(true))) && al_bool((!(al_truthy(xaSbHasP("t", fnSigs))))));
  } else if (al_eq(tst, sym("else"))) {
    return (al_bool((!vm.has(sym("else")))) && al_bool((!(al_truthy(xaSbHasP("else", fnSigs))))));
  } else if (al_eq(tst, sym("otherwise"))) {
    return (al_bool((!vm.has(sym("otherwise")))) && al_bool((!(al_truthy(xaSbHasP("otherwise", fnSigs))))));
  } else {
    return null;
  }
}

/** Filter caller list `ks` to names present in `dm` so non-`dm` callers recorded by `xa-air-l-cwh-walk-ext` never enter `xa-air-l-cw-fix-loop`. */
// local
function xaAirLCwhOnlyDm(ks: unknown, dm: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    return xaAirLCwhOnlyDm(tail(ks), dm, (al_truthy(xaSbHasP(head(ks), dm)) ? cons(head(ks), acc) : acc));
  }
}

/** Worklist fixpoint body of `xa-air-l-cw-fix` after optional initial queue ordering. */
export function xaAirLCwFixLoop(q: unknown, qs: unknown, dm: unknown, ctx: unknown, fuel: unknown, logs: unknown): unknown {
  if ((q === null)) {
    return cons(ctx, logs);
  } else if ((fuel <= 0n)) {
    return cons(
      xaAirLCwCtxSet(ctx, 4n, xaAirLCwNoneKinds(mapKeys(al_vec_ref(ctx, 4n)), al_vec_ref(ctx, 4n))),
      null
    );
  } else {
    const nm = head(q);
    const qs1 = mapDel(qs, nm);
    const de = xaSbGetVal(nm, dm);
    if ((de === null)) {
      return xaAirLCwFixLoop(tail(q), qs1, dm, ctx, fuel, logs);
    } else {
      const r = xaAirLCwWalkDefSq(head(de), tail(de), xaAirLCwCtxSet(xaAirLCwCtxSet(ctx, 6n, nm), 7n, [sym("log")]));
      const ctx1 = xaAirLCwCtxSet(tail(r), 7n, null);
      const nlogs = xaSbPut(nm, cons(head(r), reverse(tail(al_vec_ref(tail(r), 7n)))), logs);
      const old = xaSbGetVal(nm, al_vec_ref(ctx1, 4n));
      const nk = xaAirLCwJoin(old, head(r));
      if (al_equal(nk, old)) {
        return xaAirLCwFixLoop(tail(q), qs1, dm, ctx1, al_wrap((fuel - 1n)), nlogs);
      } else {
        const ctx2 = xaAirLCwCtxSet(ctx1, 4n, xaSbPut(nm, nk, al_vec_ref(ctx1, 4n)));
        const cs = xaSbGetVal(nm, al_vec_ref(ctx2, 5n));
        const ks = ((cs === null) ? null : xaAirLCwhOnlyDm(mapKeys(cs), dm, null));
        const eq1 = xaAirLCwEnqueue(
          (
            (al_truthy(xaSbHasP(nm, cs)) &&
              (!al_truthy(xaAirLCwMvP(nk))) &&
              al_truthy(xaAirLCwTailSelfP(nm, nth(4n, head(de)))))
              ? xaAirLCwDropName(ks, nm, null)
              : ks
          ),
          tail(q),
          qs1
        );
        return xaAirLCwFixLoop(head(eq1), tail(eq1), dm, ctx2, al_wrap((fuel - 1n)), nlogs);
      }
    }
  }
}

/**
 * Collect uniquely-named non-`dm` definitions (e.g. return-guarded defs) into `(ext-dm . ext-ord)` so `xa-air-l-cwh-solve-fast`
 * caches their call/escape event logs and `dm`-callee edges, avoiding repeated full AST walks across `iter-inc` rounds.
 */
// local
/** @unique em: !map, dups: !map */
function xaAirLCwhExtDefs(defs: unknown, sqs: unknown, dm: unknown, em: ReadonlyMap<unknown, unknown>, dups: ReadonlyMap<unknown, unknown>, ord: unknown): unknown {
  if ((defs === null)) {
    return cons(em, reverse(ord));
  } else {
    const d = head(defs);
    const sq = head(sqs);
    const nm = nth(0n, d);
    if (((!stringp(nm)) || al_truthy(xaSbHasP(nm, dm)) || dups.has(nm))) {
      return xaAirLCwhExtDefs(tail(defs), tail(sqs), dm, em, dups, ord);
    } else if (em.has(nm)) {
      return xaAirLCwhExtDefs(tail(defs), tail(sqs), dm, mapDel(em, nm), mapPut(dups, nm, true), ord);
    } else {
      return xaAirLCwhExtDefs(tail(defs), tail(sqs), dm, mapPut(em, nm, cons(d, sq)), dups, cons(nm, ord));
    }
  }
}

/**
 * Walk non-`dm` definitions `names` once with logging enabled (`cur-fn` set when `rec-callers` is true so `dm` callees
 * record their non-`dm` callers), returning `(ctx . ext-logs)`.
 */
// local
function xaAirLCwhWalkExt(names: unknown, extDm: unknown, ctx: unknown, extLogs: unknown, recCallers: unknown): unknown {
  if ((names === null)) {
    return cons(ctx, extLogs);
  } else {
    const nm = head(names);
    const de = xaSbGetVal(nm, extDm);
    if ((de === null)) {
      return xaAirLCwhWalkExt(tail(names), extDm, ctx, extLogs, recCallers);
    } else {
      const c0 = xaAirLCwCtxSet(xaAirLCwCtxSet(ctx, 6n, (al_truthy(recCallers) ? nm : null)), 7n, [sym("log")]);
      const r = xaAirLCwWalkDefSq(head(de), tail(de), c0);
      const ctx1 = xaAirLCwCtxSet(xaAirLCwCtxSet(tail(r), 7n, null), 6n, null);
      const nlogs = xaSbPut(nm, cons(head(r), reverse(tail(al_vec_ref(tail(r), 7n)))), extLogs);
      return xaAirLCwhWalkExt(tail(names), extDm, ctx1, nlogs, recCallers);
    }
  }
}

/**
 * Replay cached event logs from both `logs` (`dm`) and `ext-logs` (`ext-dm`) in exact definition order, falling back to
 * `xa-air-l-cw-walk-def-sq` only for uncached or duplicate-named definitions.
 */
// local
function xaAirLCwScanLogged2(defs: unknown, sqs: unknown, dm: unknown, extDm: unknown, logs: unknown, extLogs: unknown, ctx: unknown, bks: unknown): unknown {
  if ((defs === null)) {
    return cons(ctx, bks);
  } else {
    const d = head(defs);
    const nm = nth(0n, d);
    const lg = (stringp(nm) ? xaSbGetVal(nm, logs) : null);
    const de = ((lg === null) ? null : xaSbGetVal(nm, dm));
    const elg = ((pairp(de) && al_eq(head(de), d)) ? null : (stringp(nm) ? xaSbGetVal(nm, extLogs) : null));
    const ede = ((elg === null) ? null : xaSbGetVal(nm, extDm));
    const r = ((pairp(de) && al_eq(head(de), d)) ? cons(head(lg), xaAirLCwReplay(tail(lg), ctx)) : ((pairp(ede) && al_eq(head(ede), d)) ? cons(head(elg), xaAirLCwReplay(tail(elg), ctx)) : xaAirLCwWalkDefSq(d, head(sqs), ctx)));
    return xaAirLCwScanLogged2(tail(defs), tail(sqs), dm, extDm, logs, extLogs, tail(r), (stringp(nm) ? xaSbPut(nm, head(r), bks) : bks));
  }
}

/** Backward BFS over `callers0` restricted to `dm` from `hyps` keys, returning `(aff-list . aff-set)`. */
// local
/** @unique seen: !map */
function xaAirLCwhAffBfs(wl: unknown, q: unknown, callers: unknown, dm: unknown, seen: ReadonlyMap<unknown, unknown>, acc: unknown): unknown {
  if ((wl === null)) {
    if ((q === null)) {
      return cons(acc, seen);
    } else {
      return xaAirLCwhAffBfs(reverse(q), null, callers, dm, seen, acc);
    }
  } else {
    const cs = xaSbGetVal(head(wl), callers);
    const ks = ((cs === null) ? null : mapKeys(cs));
    return xaAirLCwhAffBfsAdd(ks, tail(wl), q, callers, dm, seen, acc);
  }
}

/** Enqueue unseen `dm` callers `ks` onto the backward BFS frontier. */
// local
/** @unique seen: !map */
function xaAirLCwhAffBfsAdd(ks: unknown, wl: unknown, q: unknown, callers: unknown, dm: unknown, seen: ReadonlyMap<unknown, unknown>, acc: unknown): unknown {
  if ((ks === null)) {
    return xaAirLCwhAffBfs(wl, q, callers, dm, seen, acc);
  } else {
    const c = head(ks);
    if ((al_truthy(xaSbHasP(c, dm)) && (!seen.has(c)))) {
      return xaAirLCwhAffBfsAdd(tail(ks), wl, cons(c, q), callers, dm, mapPut(seen, c, true), cons(c, acc));
    } else {
      return xaAirLCwhAffBfsAdd(tail(ks), wl, q, callers, dm, seen, acc);
    }
  }
}

/** Seed backward BFS with hypothesis targets in `dm`. */
// local
/** @unique seen: !map */
function xaAirLCwhAffSeed(ks: unknown, callers: unknown, dm: unknown, wl: unknown, seen: ReadonlyMap<unknown, unknown>): unknown {
  if ((ks === null)) {
    return xaAirLCwhAffBfs(wl, null, callers, dm, seen, wl);
  } else {
    const nm = head(ks);
    if ((al_truthy(xaSbHasP(nm, dm)) && (!seen.has(nm)))) {
      return xaAirLCwhAffSeed(tail(ks), callers, dm, cons(nm, wl), mapPut(seen, nm, true));
    } else {
      return xaAirLCwhAffSeed(tail(ks), callers, dm, wl, seen);
    }
  }
}

/** Reset return kinds of affected `dm` names `xs` to `'bot`. */
// local
function xaAirLCwhResetRk(xs: unknown, rk: unknown): unknown {
  if ((xs === null)) {
    return rk;
  } else {
    return xaAirLCwhResetRk(tail(xs), xaSbPut(head(xs), sym("bot"), rk));
  }
}

/** Mark every `ext-dm` name in `ks` inside `dirty` and prepend unseen ones to `ord`. */
// local
function xaAirLCwhMarkExt(ks: unknown, extDm: unknown, dirty: unknown, ord: unknown): unknown {
  if ((ks === null)) {
    return cons(dirty, ord);
  } else {
    const nm = head(ks);
    if ((al_truthy(xaSbHasP(nm, extDm)) && (!dirty.has(nm)))) {
      return xaAirLCwhMarkExt(tail(ks), extDm, mapPut(dirty, nm, true), cons(nm, ord));
    } else {
      return xaAirLCwhMarkExt(tail(ks), extDm, dirty, ord);
    }
  }
}

/** Mark every `ext-dm` direct caller of an `aff` function whose inferred return kind changed between `rk0` and `rk1`. */
// local
function xaAirLCwhDirtyExtCallers(aff: unknown, rk0: unknown, rk1: unknown, callers0: unknown, extDm: unknown, dirty: unknown, ord: unknown): unknown {
  if ((aff === null)) {
    return ord;
  } else {
    const nm = head(aff);
    if (al_equal(xaSbGetVal(nm, rk1), xaSbGetVal(nm, rk0))) {
      return xaAirLCwhDirtyExtCallers(tail(aff), rk0, rk1, callers0, extDm, dirty, ord);
    } else {
      const cs = xaSbGetVal(nm, callers0);
      const r = ((cs === null) ? cons(dirty, ord) : xaAirLCwhMarkExt(mapKeys(cs), extDm, dirty, ord));
      return xaAirLCwhDirtyExtCallers(tail(aff), rk0, rk1, callers0, extDm, head(r), tail(r));
    }
  }
}

/** Base closed-world walk caching both `dm` logs and non-`dm` (`ext-dm`) logs + callers for incremental rounds. */
// local
function xaAirLCwhPassRaw(defs: unknown, sqs: unknown, ir: unknown, ext: unknown, cands: unknown, fnSigs: unknown, elig: unknown): unknown {
  const dm = head(ir);
  const names = tail(ir);
  const extDm = head(ext);
  const extOrd = tail(ext);
  const bottoms = xaAirLCwBotKinds(names, new Map());
  const eh = cons(elig, new Map());
  const ctx0 = [
    cands,
    fnSigs,
    new Map(),
    new Map(),
    bottoms,
    new Map(),
    null,
    null,
    new Map(),
    new Map(),
    eh,
    new Map(),
    new Map()
  ];
  const fx_2 = xaAirLCwFix(names, bottoms, dm, ctx0, al_wrap((al_wrap((8n * xaListLen(names))) + 64n)), new Map());
  const ctx1 = head(fx_2);
  const logs0 = tail(fx_2);
  if ((logs0 === null)) {
    const sctx = [
      cands,
      fnSigs,
      xaAirLCwInitProofs(mapKeys(cands), cands, new Map()),
      new Map(),
      al_vec_ref(ctx1, 4n),
      new Map(),
      null,
      null,
      al_vec_ref(ctx1, 8n),
      al_vec_ref(ctx1, 9n),
      eh,
      new Map(),
      new Map()
    ];
    const sr = xaAirLCwScanDefs(defs, sqs, sctx, new Map());
    return [sr, ctx1, null, null];
  } else {
    const er = xaAirLCwhWalkExt(extOrd, extDm, ctx1, new Map(), true);
    const ctx2 = head(er);
    const extLogs0 = tail(er);
    const sctx = [
      cands,
      fnSigs,
      xaAirLCwInitProofs(mapKeys(cands), cands, new Map()),
      new Map(),
      al_vec_ref(ctx2, 4n),
      new Map(),
      null,
      null,
      al_vec_ref(ctx2, 8n),
      al_vec_ref(ctx2, 9n),
      eh,
      new Map(),
      new Map()
    ];
    const sr = xaAirLCwScanLogged2(defs, sqs, dm, extDm, logs0, extLogs0, sctx, new Map());
    return [sr, ctx2, logs0, extLogs0];
  }
}

/**
 * Incremental closed-world walk under `hyps`: re-walks only affected `dm` defs and dirty `ext-dm` defs (those in `hyps`
 * or directly calling a `dm` function whose return kind changed), replaying all other cached logs in exact `defs` order.
 */
// local
function xaAirLCwhPassInc(defs: unknown, sqs: unknown, ir: unknown, ext: unknown, cands: unknown, fnSigs: unknown, elig: unknown, hyps: unknown, base: unknown): unknown {
  const logs0 = nth(2n, base);
  if ((logs0 === null)) {
    return xaCwhPass(defs, sqs, ir, cands, fnSigs, elig, hyps);
  } else {
    const dm = head(ir);
    const names = tail(ir);
    const extDm = head(ext);
    const extLogs0 = nth(3n, base);
    const ctxB = nth(1n, base);
    const rk0 = al_vec_ref(ctxB, 4n);
    const callers0 = al_vec_ref(ctxB, 5n);
    const bcache0 = al_vec_ref(ctxB, 8n);
    const rcache0 = al_vec_ref(ctxB, 9n);
    const aff = xaAirLCwhAffSeed(mapKeys(hyps), callers0, dm, null, new Map());
    const affList = head(aff);
    const affSet = tail(aff);
    const eh = cons(elig, hyps);
    const d0 = xaAirLCwhMarkExt(mapKeys(hyps), extDm, new Map(), null);
    if ((affList === null)) {
      const c0 = [
        cands,
        fnSigs,
        new Map(),
        new Map(),
        rk0,
        new Map(),
        null,
        null,
        bcache0,
        rcache0,
        eh,
        new Map(),
        new Map()
      ];
      const er = (
        (tail(d0) === null)
          ? cons(c0, extLogs0)
          : xaAirLCwhWalkExt(tail(d0), extDm, c0, extLogs0, null)
      );
      const c1 = head(er);
      const sctx = [
        cands,
        fnSigs,
        xaAirLCwInitProofs(mapKeys(cands), cands, new Map()),
        new Map(),
        rk0,
        new Map(),
        null,
        null,
        al_vec_ref(c1, 8n),
        al_vec_ref(c1, 9n),
        eh,
        new Map(),
        new Map()
      ];
      return xaAirLCwScanLogged2(defs, sqs, dm, extDm, logs0, tail(er), sctx, new Map());
    } else {
      const rkSeed = xaAirLCwhResetRk(affList, rk0);
      const ctx0 = [
        cands,
        fnSigs,
        new Map(),
        new Map(),
        rkSeed,
        callers0,
        null,
        null,
        bcache0,
        rcache0,
        eh,
        new Map(),
        new Map()
      ];
      const fx_2 = xaAirLCwFix(affList, affSet, dm, ctx0, al_wrap((al_wrap((8n * xaListLen(names))) + 64n)), logs0);
      const ctx1 = head(fx_2);
      const logs1 = tail(fx_2);
      if ((logs1 === null)) {
        const sctx = [
          cands,
          fnSigs,
          xaAirLCwInitProofs(mapKeys(cands), cands, new Map()),
          new Map(),
          al_vec_ref(ctx1, 4n),
          new Map(),
          null,
          null,
          al_vec_ref(ctx1, 8n),
          al_vec_ref(ctx1, 9n),
          eh,
          new Map(),
          new Map()
        ];
        return xaAirLCwScanDefs(defs, sqs, sctx, new Map());
      } else {
        const rk1 = al_vec_ref(ctx1, 4n);
        const dord = xaAirLCwhDirtyExtCallers(affList, rk0, rk1, callers0, extDm, head(d0), tail(d0));
        const er = ((dord === null) ? cons(ctx1, extLogs0) : xaAirLCwhWalkExt(dord, extDm, ctx1, extLogs0, null));
        const ctx2 = head(er);
        const sctx = [
          cands,
          fnSigs,
          xaAirLCwInitProofs(mapKeys(cands), cands, new Map()),
          new Map(),
          rk1,
          new Map(),
          null,
          null,
          al_vec_ref(ctx2, 8n),
          al_vec_ref(ctx2, 9n),
          eh,
          new Map(),
          new Map()
        ];
        return xaAirLCwScanLogged2(defs, sqs, dm, extDm, logs1, tail(er), sctx, new Map());
      }
    }
  }
}

/** Incremental hypothesis solver loop using cached `ext-dm` logs. */
// local
function xaAirLCwhIterFast(defs: unknown, sqs: unknown, ir: unknown, ext: unknown, cands: unknown, fnSigs: unknown, elig: unknown, hyps: unknown, sr0: unknown, b0: unknown, round: unknown): unknown {
  const sr = xaAirLCwhPassInc(defs, sqs, ir, ext, cands, fnSigs, elig, hyps, b0);
  const pr = xaCwhPrune(mapKeys(hyps), hyps, al_vec_ref(head(sr), 11n), al_vec_ref(head(sr), 3n), null);
  if ((!al_truthy(tail(pr)))) {
    return sr;
  } else if (((round >= 4n) || (al_len(head(pr)) === 0n))) {
    return sr0;
  } else {
    return xaAirLCwhIterFast(defs, sqs, ir, ext, cands, fnSigs, elig, head(pr), sr0, b0, al_wrap((round + 1n)));
  }
}

/** Fast drop-in replacement for `xa-cwh-solve` caching both `dm` and return-guarded `ext-dm` event logs. */
export function xaAirLCwhSolveFast(defs: unknown, sqs: unknown, cands: unknown, fnSigs: unknown, elig: unknown): unknown {
  const ir = xaAirLCwInferDefs(defs, sqs, new Map(), null);
  const ext = xaAirLCwhExtDefs(defs, sqs, head(ir), new Map(), new Map(), null);
  const b0 = xaAirLCwhPassRaw(defs, sqs, ir, ext, cands, fnSigs, elig);
  const sr0 = nth(0n, b0);
  const seeds = xaCwhSeeds(defs, sqs, elig, head(sr0), new Map());
  if ((al_len(seeds) === 0n)) {
    return sr0;
  } else {
    return xaAirLCwhIterFast(defs, sqs, ir, ext, cands, fnSigs, elig, seeds, sr0, b0, 0n);
  }
}

/** Filter `defs` to only definitions whose name is present in `pm`. */
export function xaAirLRccFilterDefs(defs: unknown, pm: unknown, acc: unknown): unknown {
  if ((defs === null)) {
    return reverse(acc);
  } else {
    const d = head(defs);
    const nm = nth(0n, d);
    return xaAirLRccFilterDefs(tail(defs), pm, ((stringp(nm) && al_truthy(xaSbHasP(nm, pm))) ? cons(d, acc) : acc));
  }
}

/** Attach `(ptys . rty)` to the signature of every function with a raw parameter or return using `fn-sigs` arities directly. */
export function xaAirLRccAttachDirect(names: unknown, pm: unknown, rset: unknown, fnSigs: unknown): unknown {
  if ((names === null)) {
    return fnSigs;
  } else {
    const nm = head(names);
    const sig = xaSbGetVal(nm, fnSigs);
    if (((!pairp(sig)) || (xaListLen(sig) < 5n))) {
      return xaAirLRccAttachDirect(tail(names), pm, rset, fnSigs);
    } else {
      const ptys0 = xaSbGetVal(nm, pm);
      const ptys = ((ptys0 === null) ? xaAirLNVals(nth(0n, sig), null) : ptys0);
      const rty = (al_truthy(xaSbHasP(nm, rset)) ? "f64" : "val");
      return xaAirLRccAttachDirect(tail(names), pm, rset, xaSbPut(
        nm,
        [nth(0n, sig), nth(1n, sig), nth(2n, sig), nth(3n, sig), nth(4n, sig), cons(ptys, rty)],
        fnSigs
      ));
    }
  }
}

/**
 * True when dual entries may be built: not for an `.xao` unit (other units call its names directly), `--lib`,
 * the sandbox (its step budget counts calls), `--profile` (counters are kept per name) or `--check-contracts`.
 */
export function xaAirLDualOnP(cmod: unknown): unknown {
  const op = xaCmodXcmobjpfx(cmod);
  const lp = xaCmodLibPrefix(cmod);
  return (
    (al_bool((op === null)) || al_equal(al_len(op), 0n)) &&
    (
      (al_bool((lp === null)) || al_equal(al_len(lp), 0n)) &&
      (
        al_bool((xaCmodXcmprof(cmod) === null)) &&
        (al_bool((!al_truthy(xaCmodSandboxP(cmod)))) && al_bool((!al_truthy(xaCmodContractsP(cmod)))))
      )
    )
  );
}

/**
 * True when W13-B closed-world `raw-mv` / `raw-f64-v2` promotion is enabled for `cmod`: off for `.xao`, `--lib`,
 * JIT host builds, `--trace`, `--no-typecheck`, `--profile*`, `--check-contracts` and sandboxed builds.
 */
export function xaAirW13bModeOnP(cmod: unknown): unknown {
  return (
    al_truthy(xaAirLDualOnP(cmod))
      ? (
        al_bool((xaCmodTraceFn(cmod) === null)) &&
        (
          al_bool((!al_truthy(xaCmodNoTypecheckP(cmod)))) &&
          al_bool((!al_truthy(xaAirM4bPreJitP(cmod))))
        )
      )
      : null
  );
}

/** Name of the raw worker of dual-entry function `nm`. */
export function xaAirLDualWname(nm: unknown): unknown {
  return ("__air_lam_" + (nm + "_f64"));
}

/** Worker the signature `sig` of a dual-entry function sends direct calls to (slots 6..7 `'dual W`), else nil. */
export function xaAirLDualTarget(sig: unknown): unknown {
  if (al_eq(xaAirLNthOrNil(sig, 6n), sym("dual"))) {
    return xaAirLNthOrNil(sig, 7n);
  } else {
    return null;
  }
}

/**
 * Lambda-lifting root of definition `fname`: a dual-entry worker lifts its lambdas as its wrapper's own, so they get
 * the wrapper's labels and backtrace name.
 */
export function xaAirLDualRoot(fname: unknown, fnSigs: unknown): unknown {
  const o = (stringp(fname) ? xaAirLamOwner(fname) : null);
  if ((stringp(o) && al_equal(xaAirLDualTarget(xaSbGetVal(o, fnSigs)), fname))) {
    return o;
  } else {
    return fname;
  }
}

/**
 * True when definition `d` is a dual-entry candidate: visible outside its module, neither the entry, a main
 * definition nor a runtime hook, with an `f64` parameter guard or a single `f64` return guard, string parameter names,
 * a worker name free both as a definition and as a parameter (the wrapper's call of the worker would reach the
 * parameter), no local binding of an f64 builtin name (xa-air-l-dual-shadow-p), and not an -O2 inlinable struct field
 * accessor (7c inlines those instead).
 */
export function xaAirLDualCandP(d: unknown, locals: unknown, exports: unknown, fnSigs: unknown, cmod: unknown, tfn: unknown): unknown {
  const nm = nth(0n, d);
  const rg = nth(7n, d);
  return (
    stringp(nm)
      ? (
        (nth(5n, d) === null)
          ? (
            (!(al_equal(nm, tfn)))
              ? (
                al_truthy(((!(al_truthy(xaSbGetVal(nm, locals)))) ? true : xaSbHasP(nm, exports)))
                  ? (
                    (!al_truthy(xaAirLCwHookNameP(nm)))
                      ? (
                        al_truthy(al_or(
                          xaAirLDualF64P(nth(6n, d)),
                          () => (
                            al_equal(nth(2n, d), 1n) &&
                            (pairp(rg) && (al_bool((tail(rg) === null)) && al_equal(head(rg), "f64")))
                          )
                        ))
                          ? (
                            al_truthy(xaAirLDualNamesP(nth(9n, d), xaListLen(nth(1n, d))))
                              ? (
                                al_bool((!(al_truthy(xaSbHasP(xaAirLDualWname(nm), fnSigs))))) &&
                                (
                                  al_bool((!(al_truthy(xaSbHasP(
                                    xaAirLDualWname(nm),
                                    xaAirLDualBindNames(nth(9n, d), xaAirLDualBindNames(nth(1n, d), new Map()))
                                  ))))) &&
                                  (
                                    al_bool((!al_truthy(xaAirLDualShadowP(d)))) &&
                                    al_bool((!(al_truthy(xaCmodO2P(cmod)) &&
                                      (!(xaCmodTyptbl(cmod) === null)) &&
                                      (!(xaAirLSaccEntry(d, fnSigs, cmod) === null)))))
                                  )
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
  );
}

/**
 * True when `d` binds the name of an f64 builtin the unboxed convention reads as an unboxed use
 * (xa-air-l-rcc-f64-op-class) as a parameter, a `let`/`let*`/`bind`/`mv-let`/`lambda` binder or a `match` pattern
 * variable: a call of that local would get a raw parameter re-boxed, a new object in place of the caller's.
 */
export function xaAirLDualShadowP(d: unknown): unknown {
  return al_or(
    xaAirLDualBindersOpP(nth(9n, d)),
    () => al_or(
      xaAirLDualBindersOpP(nth(1n, d)),
      () => xaAirLDualShadowScan((pairp(nth(4n, d)) ? nth(4n, d) : null))
    )
  );
}

/** True when a symbol or string anywhere in the worklist `stk` (a `match` pattern, deep) names an f64 builtin. */
export function xaAirLDualOpNamesP(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else if (pairp(head(stk))) {
    return xaAirLDualOpNamesP(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))));
  } else if (al_truthy(xaAirLDualOpNameP(head(stk)))) {
    return true;
  } else {
    return xaAirLDualOpNamesP(tail(stk));
  }
}

/** True when binder `b` (a string or symbol) names an f64 builtin the unboxed convention reads as an unboxed use. */
export function xaAirLDualOpNameP(b: unknown): unknown {
  const h = (stringp(b) ? xaBiName(b) : ((symbolp(b) && (!(b === null))) ? xaBiName(symbolToString(b)) : null));
  return (
    stringp(h) &&
    (
      al_bool((xaAirLRccF64OpClass(h, null) > 0n)) ||
      (
        al_equal(h, "f64-vec-set") ||
        (al_equal(h, "f32-vec-set") || (al_equal(h, "ffi-write-f64") || al_equal(h, "ffi-write-f32")))
      )
    )
  );
}

/** True when a form of the worklist `stk` binds an f64 builtin name (xa-air-l-dual-shadow-p). */
export function xaAirLDualShadowScan(stk: unknown): unknown {
  if ((stk === null)) {
    return null;
  } else if ((!pairp(head(stk)))) {
    return xaAirLDualShadowScan(tail(stk));
  } else {
    const e = head(stk);
    const h = ((symbolp(head(e)) && (!(head(e) === null))) ? symbolToString(head(e)) : "");
    if (((al_equal(h, "let") ||
        al_equal(h, "let*") ||
        al_equal(h, "bind") ||
        al_equal(h, "mv-let") ||
        al_equal(h, "lambda")) &&
      pairp(tail(e)) &&
      al_truthy(xaAirLDualBindersOpP(nth(1n, e))))) {
      return true;
    } else if ((al_equal(h, "match") &&
      al_truthy(xaAirLDualPatternsOpP((pairp(tail(e)) ? tail(tail(e)) : null))))) {
      return true;
    } else {
      return xaAirLDualShadowScan(xaAirLDualPushAll(e, tail(stk)));
    }
  }
}

/** True when a binder list `bs` (names, `(name init)` or `((name type) init)` forms) names an f64 builtin. */
export function xaAirLDualBindersOpP(bs: unknown): unknown {
  if ((!pairp(bs))) {
    return xaAirLDualOpNameP(bs);
  } else if (al_truthy(xaAirLDualOpNameP(((!pairp(head(bs))) ? head(bs) : (pairp(head(head(bs))) ? head(head(head(bs))) : head(head(bs))))))) {
    return true;
  } else {
    return xaAirLDualBindersOpP(tail(bs));
  }
}

/** True when the pattern of a `match` clause of `cls` holds an f64 builtin name (a pattern variable). */
export function xaAirLDualPatternsOpP(cls: unknown): unknown {
  if ((!pairp(cls))) {
    return null;
  } else if ((pairp(head(cls)) && al_truthy(xaAirLDualOpNamesP([head(head(cls))])))) {
    return true;
  } else {
    return xaAirLDualPatternsOpP(tail(cls));
  }
}

/** Worklist `stk` plus the elements of the (possibly improper) list `xs`. */
export function xaAirLDualPushAll(xs: unknown, stk: unknown): unknown {
  if (pairp(xs)) {
    return xaAirLDualPushAll(tail(xs), cons(head(xs), stk));
  } else {
    return stk;
  }
}

/** True when a guard list holds an `f64` scalar guard. */
export function xaAirLDualF64P(gs: unknown): unknown {
  if ((!pairp(gs))) {
    return null;
  } else if (al_equal(head(gs), "f64")) {
    return true;
  } else {
    return xaAirLDualF64P(tail(gs));
  }
}

/** True when `names` is a list of exactly `n` strings. */
export function xaAirLDualNamesP(names: unknown, n: unknown): unknown {
  if ((names === null)) {
    return al_bool((n === 0n));
  } else if (((!pairp(names)) || (!stringp(head(names))))) {
    return null;
  } else {
    return xaAirLDualNamesP(tail(names), al_wrap((n - 1n)));
  }
}

/**
 * Dual-entry candidates of `defs` (none in `cands`, the closed-world candidates), each mapped to its guard kinds as
 * xa-air-l-cw-cands maps a candidate. When W13-B closed-world promotion is active and `cands` is non-empty, records
 * a `"__w13b_cw__"` sentinel carrying `cands` so `xa-air-l-dual-finish` always runs (skipped by `xa-air-l-dual-merge`).
 */
export function xaAirLDualCands(defs: unknown, locals: unknown, exports: unknown, fnSigs: unknown, cmod: unknown, tfn: unknown, cands: unknown, acc: unknown): unknown {
  if ((defs === null)) {
    if ((al_truthy(xaAirW13bModeOnP(cmod)) && (al_len(cands) > 0n))) {
      return xaSbPut("__w13b_cw__", cands, acc);
    } else {
      return acc;
    }
  } else {
    const d = head(defs);
    return xaAirLDualCands(tail(defs), locals, exports, fnSigs, cmod, tfn, cands, (
      (stringp(nth(0n, d)) &&
        (!(al_truthy(xaSbHasP(nth(0n, d), cands)))) &&
        (!(al_truthy(xaSbHasP(nth(0n, d), acc)))) &&
        al_truthy(xaAirLDualCandP(d, locals, exports, fnSigs, cmod, tfn)))
        ? xaSbPut(nth(0n, d), xaAirLCwGuards(d), acc)
        : acc
    ));
  }
}

/** Map `m` with the entries of `src` named by `ks` added (skipping the `"__w13b_cw__"` sentinel). */
export function xaAirLDualMerge(ks: unknown, src: unknown, m: unknown): unknown {
  if ((ks === null)) {
    return m;
  } else if (al_equal(head(ks), "__w13b_cw__")) {
    return xaAirLDualMerge(tail(ks), src, m);
  } else {
    return xaAirLDualMerge(tail(ks), src, xaSbPut(head(ks), xaSbGetVal(head(ks), src), m));
  }
}

/** Set `acc` plus each key of `ks` that set `b` holds (`in-p` true) or lacks (`in-p` nil). */
export function xaAirLDualFilter(ks: unknown, b: unknown, inP: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    return xaAirLDualFilter(tail(ks), b, inP, (
      al_eq(al_bool((!(al_truthy(xaSbHasP(head(ks), b))))), al_bool((!al_truthy(inP))))
        ? xaSbPut(head(ks), true, acc)
        : acc
    ));
  }
}

/**
 * Closed-world context `ctx` with escaped set (slot 3) `esc`, boxed-return set (slot 13) `noraw` and set (slot 14)
 * `skip` of the functions only ever entered from outside (xa-air-l-rcc-tail-map).
 */
export function xaAirLDualCtx(ctx: unknown, esc: unknown, noraw: unknown, skip: unknown): unknown {
  return [
    al_vec_ref(ctx, 0n),
    al_vec_ref(ctx, 1n),
    al_vec_ref(ctx, 2n),
    esc,
    al_vec_ref(ctx, 4n),
    al_vec_ref(ctx, 5n),
    al_vec_ref(ctx, 6n),
    al_vec_ref(ctx, 7n),
    al_vec_ref(ctx, 8n),
    al_vec_ref(ctx, 9n),
    al_vec_ref(ctx, 10n),
    al_vec_ref(ctx, 11n),
    al_vec_ref(ctx, 12n),
    noraw,
    skip
  ];
}

/** True when context `ctx` keeps dual-entry candidate `nm` boxed-return (used as a value, or not always fresh). */
export function xaAirLDualNorawP(nm: unknown, ctx: unknown): unknown {
  return ((al_len(ctx) > 13n) ? xaSbHasP(nm, al_vec_ref(ctx, 13n)) : null);
}

/** The set of functions only ever entered from outside that context `ctx` carries (slot 14), else nil. */
export function xaAirLDualSkip(ctx: unknown): unknown {
  if ((al_len(ctx) > 14n)) {
    return al_vec_ref(ctx, 14n);
  } else {
    return null;
  }
}

/** Closed-world W13-B worker name for non-escaped `def-` function `nm` (`_rmv`, `_rmv6` on Win64, or `_cwv2`). */
export function xaAirW13bCwWname(nm: unknown, sfx: unknown): unknown {
  return ("__air_lam_" + (nm + sfx));
}

/**
 * Collect closed-world `def-` functions in `cands0` (not in `esc`, not in `duals`, free worker name) eligible for
 * W13-B `raw-mv` (`2 <= retcnt <= 8`) or `raw-f64-v2` (`> 8` raw f64 params on non-Win64), returning `nm -> wname`.
 */
export function xaAirW13bCwWorkers(defs: unknown, cands0: unknown, esc: unknown, duals: unknown, fs: unknown, win64P: unknown, acc: unknown): unknown {
  if ((defs === null)) {
    return acc;
  } else {
    const d = head(defs);
    const nm = nth(0n, d);
    const rc = nth(2n, d);
    const rcc = (stringp(nm) ? xaAirLRccOf(nm, fs) : null);
    const nf64 = ((pairp(rcc) && pairp(head(rcc))) ? xaAirLDualCountF64(head(rcc), 0n) : 0n);
    const rmvP = (numberp(rc) && (al_bool((rc >= 2n)) && al_bool((rc <= 8n))));
    const v2P = (al_bool((!al_truthy(win64P))) && al_bool((nf64 > 8n)));
    const sfx = ((al_truthy(rmvP) && al_truthy(win64P)) ? "_rmv6" : (al_truthy(rmvP) ? "_rmv" : (al_truthy(v2P) ? "_cwv2" : null)));
    const wn = ((sfx === null) ? null : xaAirW13bCwWname(nm, sfx));
    const ok = (
      (!(wn === null))
        ? (
          stringp(nm)
            ? (
              al_truthy(xaSbHasP(nm, cands0))
                ? (
                  al_bool((!(al_truthy(xaSbHasP(nm, esc))))) &&
                  (
                    al_bool((!(al_truthy(xaSbHasP(nm, duals))))) &&
                    (
                      al_bool((!(al_truthy(xaSbHasP(wn, fs))))) &&
                      al_bool((!(al_truthy(xaSbHasP(wn, xaAirLDualBindNames(nth(9n, d), xaAirLDualBindNames(nth(1n, d), new Map())))))))
                    )
                  )
                )
                : null
            )
            : null
        )
        : null
    );
    return xaAirW13bCwWorkers(tail(defs), cands0, esc, duals, fs, win64P, (al_truthy(ok) ? xaSbPut(nm, wn, acc) : acc));
  }
}

/** Tag a worker function's `fn-sigs` entry with internal `'w13b-worker` marker and `kind` (never set on user fns). */
export function xaAirW13bMarkWorkerSig(sig: unknown, kind: unknown): unknown {
  return [
    nth(0n, sig),
    nth(1n, sig),
    nth(2n, sig),
    nth(3n, sig),
    nth(4n, sig),
    nth(5n, sig),
    sym("w13b-worker"),
    kind
  ];
}

/**
 * Attach `"closed-world"` attribute to a lowered AIR-H function ONLY when its `fn-sigs` entry was marked by
 * `xa-air-w13b-cw-sigs` or `xa-air-l-dual-sigs-opts` (prevents arbitrary user functions named `__air_lam_*` from promoting).
 */
export function xaAirW13bDefAttrs(fname: unknown, fnsigs: unknown, attrs: unknown): unknown {
  const sig = xaSbGetVal(fname, fnsigs);
  if ((pairp(sig) && (xaListLen(sig) > 7n) && al_eq(nth(6n, sig), sym("w13b-worker")))) {
    return cons("closed-world", attrs);
  } else {
    return attrs;
  }
}

/** Redirect `fn-sigs` entries for closed-world `def-` workers `ks` (`nm -> wn`) via `'dual wn` (no boxed wrapper). */
export function xaAirW13bCwSigs(ks: unknown, cwm: unknown, fs: unknown): unknown {
  if ((ks === null)) {
    return fs;
  } else {
    const nm = head(ks);
    const wn = xaSbGetVal(nm, cwm);
    const sig = xaSbGetVal(nm, fs);
    const kind = (al_truthy(xaAirW13bEndsWithP(wn, "_rmv6")) ? sym("rmv6") : (al_truthy(xaAirW13bEndsWithP(wn, "_rmv")) ? sym("rmv") : sym("cwv2")));
    return xaAirW13bCwSigs(tail(ks), cwm, xaSbPut(
      nm,
      [nth(0n, sig), nth(1n, sig), nth(2n, sig), nth(3n, sig), nth(4n, sig), null, sym("dual"), wn],
      xaSbPut(wn, xaAirW13bMarkWorkerSig(sig, kind), fs)
    ));
  }
}

/** Build a list of `n` `nil` forms for an unreachable closed-world `def-` stub body. */
export function xaAirW13bNNils(n: unknown, acc: unknown): unknown {
  if ((n <= 0n)) {
    return acc;
  } else {
    return xaAirW13bNNils(al_wrap((n - 1n)), cons(null, acc));
  }
}

/**
 * Tiny unreachable stub for a closed-world `def-` redirected to its worker `wn` (keeps `xfn_<fid>` defined for
 * static `fnclos` entries without calling `wn`).
 */
export function xaAirW13bCwStub(d: unknown): unknown {
  const rc = nth(2n, d);
  const body = ((numberp(rc) && (rc >= 2n)) ? [cons(sym("values"), xaAirW13bNNils(rc, null))] : [null]);
  return xaDwsDefKeep(
    d,
    [nth(0n, d), nth(1n, d), rc, 0n, body, null, null, null, nth(8n, d), nth(9n, d), null, null]
  );
}

/** Emit the unreachable stub + closed-world worker `wn` for every definition in `rdefs` whose name is in `cwm`. */
export function xaAirW13bCwRenameDefs(rdefs: unknown, cwm: unknown, acc: unknown): unknown {
  if ((rdefs === null)) {
    return reverse(acc);
  } else {
    const nd = head(rdefs);
    const nm = nth(0n, nd);
    const wn = (stringp(nm) ? xaSbGetVal(nm, cwm) : null);
    return xaAirW13bCwRenameDefs(tail(rdefs), cwm, ((wn === null) ? cons(nd, acc) : cons(cons(wn, tail(nd)), cons(xaAirW13bCwStub(nd), acc))));
  }
}

/**
 * Representations and rewritten definitions for the closed-world scan result `sr` (`(ctx . body-kinds)`) with the
 * dual-entry candidates of `dset` that have a direct call live (one only ever entered from outside gains nothing and,
 * when fresh, constrains no raw return, xa-air-l-rcc-tail-map), each one given a raw position split into its wrapper
 * and worker. A possibly shared definition that a candidate reaches through tail calls (`tr`) keeps a boxed return, as
 * the boxed candidate's tail call forces without dual entries. `sqs` are the definitions' setq sets
 * (xa-cwh-apply-defs). Returns `(fn-sigs defs)`.
 */
export function xaAirLDualFinish(defs: unknown, sqs: unknown, sr: unknown, dset: unknown, fnSigs: unknown, cmod: unknown, tfn: unknown): unknown {
  const cands0 = xaSbGetVal("__w13b_cw__", dset);
  const dset0 = ((cands0 === null) ? dset : mapDel(dset, "__w13b_cw__"));
  const ctx = head(sr);
  const esc = al_vec_ref(ctx, 3n);
  const rel = xaAirLDualRelevant(defs, mapKeys(dset0));
  const sh = xaAirLDualSharedSet(rel);
  const tr = xaAirLDualTailReach(mapKeys(dset0), xaAirLDualTailCallees(rel, fnSigs, new Map()), new Map());
  const eu = xaAirLDualFilter(mapKeys(dset0), esc, null, esc);
  const live = xaAirLDualFilter(mapKeys(dset0), al_vec_ref(ctx, 12n), true, new Map());
  const outer = xaAirLDualFilter(mapKeys(xaAirLDualFilter(mapKeys(dset0), al_vec_ref(ctx, 12n), null, new Map())), esc, null, new Map());
  const fs0 = xaAirLRccApply(
    defs,
    xaAirLDualCtx(ctx, xaAirLDualFilter(mapKeys(eu), live, null, new Map()), xaAirLDualFilter(mapKeys(tr), sh, true, xaAirLDualFilter(mapKeys(live), sh, true, xaAirLDualFilter(mapKeys(esc), live, true, new Map()))), xaAirLDualFilter(mapKeys(outer), sh, null, new Map())),
    xaAirLDualFpCap(cmod),
    fnSigs
  );
  const fs = xaAirLDualDemoteT2Tails(defs, fs0, xaAirLDualT1Cap(cmod));
  const duals = xaAirLDualChosen(mapKeys(live), fs, new Map());
  const wctx = xaAirLDualCtx(ctx, xaAirLDualFilter(mapKeys(eu), duals, null, new Map()), new Map(), new Map());
  const rdefs = xaCwhApplyDefs(
    xaAirLCwRewriteDefs(defs, wctx, tail(sr), cmod, tfn, null),
    sqs,
    al_vec_ref(ctx, 10n),
    null
  );
  const win64P = xaTgtWin64AbiP(xaCmodTargetDesc(cmod));
  const w13bP = xaAirW13bModeOnP(cmod);
  const cwm = (
    ((!(cands0 === null)) && al_truthy(w13bP))
      ? xaAirW13bCwWorkers(defs, cands0, esc, duals, fs, win64P, new Map())
      : new Map()
  );
  const fs1 = ((al_len(duals) === 0n) ? fs : xaAirLDualSigsOpts(mapKeys(duals), fs, w13bP));
  const defs1 = ((al_len(duals) === 0n) ? rdefs : xaAirLDualSplit(defs, rdefs, duals, cmod, null));
  const fs2 = ((al_len(cwm) === 0n) ? fs1 : xaAirW13bCwSigs(mapKeys(cwm), cwm, fs1));
  const defs2 = ((al_len(cwm) === 0n) ? defs1 : xaAirW13bCwRenameDefs(defs1, cwm, null));
  return [fs2, defs2];
}

/** Map of each string definition name of `defs` to the set of definitions its body tail-calls (xa-air-l-rcc-tails). */
export function xaAirLDualTailCallees(defs: unknown, fnSigs: unknown, acc: unknown): unknown {
  if ((defs === null)) {
    return acc;
  } else {
    const nm = nth(0n, head(defs));
    return xaAirLDualTailCallees(tail(defs), fnSigs, (
      stringp(nm)
        ? xaSbPut(nm, xaAirLRccTails(xaAirLRccPushLast(nth(4n, head(defs)), null), fnSigs, new Map()), acc)
        : acc
    ));
  }
}

/**
 * Set `seen` plus the names of worklist `ks` and, transitively, the definitions they tail-call (`tm`,
 * xa-air-l-dual-tail-callees).
 */
export function xaAirLDualTailReach(ks: unknown, tm: unknown, seen: unknown): unknown {
  if ((ks === null)) {
    return seen;
  } else if (al_truthy(xaSbHasP(head(ks), seen))) {
    return xaAirLDualTailReach(tail(ks), tm, seen);
  } else {
    const cs = xaSbGetVal(head(ks), tm);
    return xaAirLDualTailReach(((cs === null) ? tail(ks) : xaAppendFast(mapKeys(cs), tail(ks))), tm, xaSbPut(head(ks), true, seen));
  }
}

/** The names among `ks` that the representation table `fs` gives a raw parameter or return, as a set. */
export function xaAirLDualChosen(ks: unknown, fs: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    return xaAirLDualChosen(tail(ks), fs, ((xaAirLRccOf(head(ks), fs) === null) ? acc : xaSbPut(head(ks), true, acc)));
  }
}

/**
 * Signatures with each dual-entry function `nm` of `ks` boxed again, its slots 6..7 (`'dual W`) sending direct calls
 * to the worker `W`, which carries `nm`'s representation (marked `'w13b-worker` only when `w13b-p` is true).
 */
export function xaAirLDualSigsOpts(ks: unknown, fs: unknown, w13bP: unknown): unknown {
  if ((ks === null)) {
    return fs;
  } else {
    const nm = head(ks);
    const sig = xaSbGetVal(nm, fs);
    const w = xaAirLDualWname(nm);
    return xaAirLDualSigsOpts(tail(ks), xaSbPut(
      nm,
      [nth(0n, sig), nth(1n, sig), nth(2n, sig), nth(3n, sig), nth(4n, sig), null, sym("dual"), w],
      xaSbPut(w, (al_truthy(w13bP) ? xaAirW13bMarkWorkerSig(sig, sym("dual")) : sig), fs)
    ), w13bP);
  }
}

/**
 * Definitions `rdefs` (rewritten from `defs`, in order) with each dual-entry function replaced by its wrapper and then
 * its worker, so the worker's code directly follows the wrapper's; the worker passes the shared W13-C guard-elision hook.
 */
export function xaAirLDualSplit(defs: unknown, rdefs: unknown, duals: unknown, cmod: unknown, acc: unknown): unknown {
  if ((defs === null)) {
    return reverse(acc);
  } else {
    const d = head(defs);
    const nd = head(rdefs);
    return xaAirLDualSplit(tail(defs), tail(rdefs), duals, cmod, (
      (stringp(nth(0n, d)) && al_truthy(xaSbHasP(nth(0n, d), duals)))
        ? cons(
          xaAirLWorkerDropGuards(cons(xaAirLDualWname(nth(0n, d)), tail(nd))),
          cons(xaAirLDualWrapper(d, cmod), acc)
        )
        : cons(nd, acc)
    ));
  }
}

/**
 * Boxed wrapper of dual-entry definition `d`: its parameters and scalar guards, its struct guards (field 12) around one
 * call of the worker, and no return guard (the worker's result is checked or proven; a raw one is boxed here).
 */
export function xaAirLDualWrapper(d: unknown, cmod: unknown): unknown {
  const call = [cons(stringToSymbol(xaAirLDualWname(nth(0n, d))), xaAirLDualSyms(nth(9n, d), null))];
  const sgi = ((xaListLen(d) > 12n) ? nth(12n, d) : null);
  const body = (
    (sgi === null)
      ? call
      : xaAirLCwRewrapBody([call, nth(1n, sgi), nth(2n, sgi), nth(3n, sgi), nth(4n, sgi)], null, cmod)
  );
  return xaDwsDefKeep(
    d,
    [
      nth(0n, d),
      nth(1n, d),
      nth(2n, d),
      nth(3n, d),
      body,
      null,
      nth(6n, d),
      null,
      nth(8n, d),
      nth(9n, d),
      null,
      null
    ]
  );
}

/** Symbols of parameter names, in order. */
export function xaAirLDualSyms(names: unknown, acc: unknown): unknown {
  if ((names === null)) {
    return reverse(acc);
  } else {
    return xaAirLDualSyms(tail(names), cons(stringToSymbol(head(names)), acc));
  }
}

/**
 * Set of the definitions of `defs` whose result may be an existing object (class not empty): the least fixpoint of the
 * classes, so a cycle of definitions with fresh leaves stays fresh. When the fuel runs out every definition counts.
 */
export function xaAirLDualSharedSet(defs: unknown): unknown {
  const dn = xaAirLDualDefSet(defs, new Map());
  const lk = xaAirLDualLeakMap(defs, dn, new Map());
  const cls = xaAirLDualClassFix(defs, dn, lk, new Map(), al_wrap((al_wrap((2n * xaListLen(defs))) + 4n)));
  return xaAirLDualFilter(mapKeys(cls), cls, true, new Map());
}

/**
 * The definitions of `defs` whose classes those of the definitions named `ks` can depend on: those and, transitively,
 * every definition whose name occurs in their bodies.
 */
export function xaAirLDualRelevant(defs: unknown, ks: unknown): unknown {
  const dm = xaAirLDualBodyMap(defs, new Map());
  return xaAirLDualKeepDefs(defs, xaAirLDualReach(ks, dm, new Map()), null);
}

/** Map of each string definition name of `defs` to the list of its bodies (a name may be defined twice). */
export function xaAirLDualBodyMap(defs: unknown, acc: unknown): unknown {
  if ((defs === null)) {
    return acc;
  } else if (stringp(nth(0n, head(defs)))) {
    return xaAirLDualBodyMap(tail(defs), xaSbPut(nth(0n, head(defs)), cons(nth(4n, head(defs)), xaSbGetVal(nth(0n, head(defs)), acc)), acc));
  } else {
    return xaAirLDualBodyMap(tail(defs), acc);
  }
}

/** Set `seen` plus the names of worklist `ks` and, transitively, every definition name of `dm` in their bodies. */
export function xaAirLDualReach(ks: unknown, dm: unknown, seen: unknown): unknown {
  if ((ks === null)) {
    return seen;
  } else if ((al_truthy(xaSbHasP(head(ks), seen)) || (!(al_truthy(xaSbHasP(head(ks), dm)))))) {
    return xaAirLDualReach(tail(ks), dm, seen);
  } else {
    return xaAirLDualReach(xaAirLDualNamesIn(xaSbGetVal(head(ks), dm), dm, seen, tail(ks)), dm, xaSbPut(head(ks), true, seen));
  }
}

/** Worklist `ks` plus each definition name of `dm` not yet `seen` that occurs anywhere in the forms of worklist `stk`. */
export function xaAirLDualNamesIn(stk: unknown, dm: unknown, seen: unknown, ks: unknown): unknown {
  if ((stk === null)) {
    return ks;
  } else if (pairp(head(stk))) {
    return xaAirLDualNamesIn(xaAirLDualPushAll(head(stk), tail(stk)), dm, seen, ks);
  } else if ((symbolp(head(stk)) && (!(head(stk) === null)))) {
    const n = symbolToString(head(stk));
    return xaAirLDualNamesIn(tail(stk), dm, seen, ((al_truthy(xaSbHasP(n, dm)) && (!(al_truthy(xaSbHasP(n, seen))))) ? cons(n, ks) : ks));
  } else {
    return xaAirLDualNamesIn(tail(stk), dm, seen, ks);
  }
}

/** The definitions of `defs` named in set `keep`, in order. */
export function xaAirLDualKeepDefs(defs: unknown, keep: unknown, acc: unknown): unknown {
  if ((defs === null)) {
    return reverse(acc);
  } else if ((stringp(nth(0n, head(defs))) && al_truthy(xaSbHasP(nth(0n, head(defs)), keep)))) {
    return xaAirLDualKeepDefs(tail(defs), keep, cons(head(defs), acc));
  } else {
    return xaAirLDualKeepDefs(tail(defs), keep, acc);
  }
}

/** Set of the string names of `defs`. */
export function xaAirLDualDefSet(defs: unknown, acc: unknown): unknown {
  if ((defs === null)) {
    return acc;
  } else if (stringp(nth(0n, head(defs)))) {
    return xaAirLDualDefSet(tail(defs), xaSbPut(nth(0n, head(defs)), true, acc));
  } else {
    return xaAirLDualDefSet(tail(defs), acc);
  }
}

/**
 * Iterate xa-air-l-dual-class-round over `defs` (names `dn`, leaky parameters `lk`) until no class `cls` (name ->
 * non-empty index list or `'all`) grows.
 */
export function xaAirLDualClassFix(defs: unknown, dn: unknown, lk: unknown, cls: unknown, fuel: unknown): unknown {
  const r = xaAirLDualClassRound(defs, dn, lk, cls, null);
  if ((tail(r) === null)) {
    return head(r);
  } else if ((fuel <= 0n)) {
    return xaAirLDualAllMap(mapKeys(dn), new Map());
  } else {
    return xaAirLDualClassFix(defs, dn, lk, head(r), al_wrap((fuel - 1n)));
  }
}

/** Map of every name of `ks` to `'all`. */
export function xaAirLDualAllMap(ks: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    return xaAirLDualAllMap(tail(ks), xaSbPut(head(ks), sym("all"), acc));
  }
}

/**
 * One round: reclass each definition of `defs` from the classes `cls` (`'all` for one that binds an f64 builtin name,
 * which the use counts of xa-air-l-dual-clear-p would misread). Returns `(cls . changed)`.
 */
export function xaAirLDualClassRound(defs: unknown, dn: unknown, lk: unknown, cls: unknown, changed: unknown): unknown {
  if ((defs === null)) {
    return cons(cls, changed);
  } else {
    const d = head(defs);
    const nm = nth(0n, d);
    const old = (stringp(nm) ? xaSbGetVal(nm, cls) : null);
    const new_ = (((!stringp(nm)) || al_eq(old, sym("all"))) ? old : (((!(al_equal(nth(3n, d), 0n))) || al_truthy(xaAirLDualShadowP(d))) ? sym("all") : xaAirLDualUnleaked(xaAirLDualClassP(xaAirLDualTailItems(d), dn, cls, old), xaSbGetVal(nm, lk))));
    const grew = al_bool((!(al_equal(new_, old))));
    return xaAirLDualClassRound(tail(defs), dn, lk, (al_truthy(grew) ? xaSbPut(nm, new_, cls) : cls), (al_truthy(changed) ? changed : grew));
  }
}

/** Class `c`, or `'all` when it may hand back a parameter of `leaky` (indices, xa-air-l-dual-leak-map). */
export function xaAirLDualUnleaked(c: unknown, leaky: unknown): unknown {
  if ((pairp(c) && al_truthy(xaAirLDualAnyIxP(c, leaky)))) {
    return sym("all");
  } else {
    return c;
  }
}

/** True when an index of list `xs` is in list `ys`. */
export function xaAirLDualAnyIxP(xs: unknown, ys: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_truthy(xaAirLDualHasIxP(head(xs), ys))) {
    return true;
  } else {
    return xaAirLDualAnyIxP(tail(xs), ys);
  }
}

/**
 * Map of each string definition name of `defs` to the indices of the parameters its body may keep or pass on (a use
 * that is neither a tail result, an unboxed f64 operand nor an argument of a tail call of a definition of `dn`).
 */
export function xaAirLDualLeakMap(defs: unknown, dn: unknown, acc: unknown): unknown {
  if ((defs === null)) {
    return acc;
  } else {
    const d = head(defs);
    const nm = nth(0n, d);
    return xaAirLDualLeakMap(tail(defs), dn, (
      stringp(nm)
        ? xaSbPut(
          nm,
          xaAirLDualLeaky(nth(9n, d), (pairp(nth(4n, d)) ? nth(4n, d) : null), dn, 0n, xaSbGetVal(nm, acc)),
          acc
        )
        : acc
    ));
  }
}

/** Indices from `i` of the names of `names` with another use in the forms `body` (xa-air-l-dual-leak-map), onto `acc`. */
export function xaAirLDualLeaky(names: unknown, body: unknown, dn: unknown, i: unknown, acc: unknown): unknown {
  if ((!pairp(names))) {
    return acc;
  } else {
    return xaAirLDualLeaky(tail(names), body, dn, al_wrap((i + 1n)), (
      (stringp(head(names)) &&
        (!(xaAirLDualOcc(body, head(names), 0n) === al_wrap((xaAirLDualSafe(body, head(names), dn, 0n) + al_wrap((xaAirLDualTailc(xaAirLDualPushLast(body, null), head(names), 0n) + xaAirLDualTailargs(xaAirLDualPushLast(body, null), head(names), dn, 0n))))))))
        ? cons(i, acc)
        : acc
    ));
  }
}

/**
 * Arguments that are the symbol named `n` of the calls of definitions of `dn` in the tail positions of worklist `stk`
 * that end the function (not a `cond` test or an `and`/`or` operand before the last), onto `acc`: such a call hands
 * the argument back only as its callee's class says.
 */
export function xaAirLDualTailargs(stk: unknown, n: unknown, dn: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else {
    const e = head(stk);
    const rem = tail(stk);
    const h = ((pairp(e) && symbolp(head(e)) && (!(head(e) === null))) ? symbolToString(head(e)) : "");
    const args = (pairp(e) ? tail(e) : null);
    if ((!pairp(e))) {
      return xaAirLDualTailargs(rem, n, dn, acc);
    } else if (al_equal(h, "if")) {
      return xaAirLDualTailargs(xaAirLDualPushAll((pairp(args) ? tail(args) : null), rem), n, dn, acc);
    } else if (al_equal(h, "cond")) {
      return xaAirLDualTailargs(xaAirLDualBodyLasts(args, rem), n, dn, acc);
    } else if (al_equal(h, "case")) {
      return xaAirLDualTailargs(xaAirLDualBodyLasts((pairp(args) ? tail(args) : null), rem), n, dn, acc);
    } else if ((al_equal(h, "progn") || al_equal(h, "and") || al_equal(h, "or"))) {
      return xaAirLDualTailargs(xaAirLDualPushLast(args, rem), n, dn, acc);
    } else if ((al_equal(h, "when") || al_equal(h, "unless") || al_equal(h, "let") || al_equal(h, "let*"))) {
      return xaAirLDualTailargs(xaAirLDualPushLast((pairp(args) ? tail(args) : null), rem), n, dn, acc);
    } else if ((al_equal(h, "mv-let") || al_equal(h, "bind"))) {
      return xaAirLDualTailargs(xaAirLDualPushLast(((pairp(args) && pairp(tail(args))) ? tail(tail(args)) : null), rem), n, dn, acc);
    } else if (al_truthy(xaSbHasP(h, dn))) {
      return xaAirLDualTailargs(rem, n, dn, xaAirLDualOccArgs(args, n, acc));
    } else {
      return xaAirLDualTailargs(rem, n, dn, acc);
    }
  }
}

/** Worklist `stk` plus the last form of each clause of `cls` that has a body (a test-only `cond` clause has none). */
export function xaAirLDualBodyLasts(cls: unknown, stk: unknown): unknown {
  if ((!pairp(cls))) {
    return stk;
  } else if ((pairp(head(cls)) && pairp(tail(head(cls))))) {
    return xaAirLDualBodyLasts(tail(cls), cons(head(reverse(head(cls))), stk));
  } else {
    return xaAirLDualBodyLasts(tail(cls), stk);
  }
}

/** Worklist `((form . bound))` of definition `d`: its last body form, with each parameter bound to `(index . guard)`. */
export function xaAirLDualTailItems(d: unknown): unknown {
  if (pairp(nth(4n, d))) {
    return [
      cons(
        head(reverse(nth(4n, d))),
        xaAirLDualParamGuards(nth(9n, d), nth(6n, d), 0n, xaAirLDualBindNames(nth(1n, d), new Map()))
      )
    ];
  } else {
    return null;
  }
}

/** Map `acc` plus each parameter name of `names` (from index `i`) bound to `(i . guard)` (guard `t` when it has none). */
export function xaAirLDualParamGuards(names: unknown, gs: unknown, i: unknown, acc: unknown): unknown {
  if ((!pairp(names))) {
    return acc;
  } else {
    return xaAirLDualParamGuards(tail(names), (pairp(gs) ? tail(gs) : null), al_wrap((i + 1n)), (
      stringp(head(names))
        ? xaSbPut(head(names), cons(i, ((pairp(gs) && stringp(head(gs))) ? head(gs) : true)), acc)
        : acc
    ));
  }
}

/** Map `acc` plus the binder names of `xs` (strings, symbols, `(name init)` or `((name type) init)` forms) bound to `t`. */
export function xaAirLDualBindNames(xs: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return acc;
  } else {
    return xaAirLDualBindNames(tail(xs), xaAirLDualBindOne(head(xs), acc));
  }
}

/** Map `acc` plus the name binder `b` introduces. */
export function xaAirLDualBindOne(b: unknown, acc: unknown): unknown {
  if (stringp(b)) {
    return xaSbPut(b, true, acc);
  } else if ((symbolp(b) && (!(b === null)))) {
    return xaSbPut(symbolToString(b), true, acc);
  } else if (pairp(b)) {
    return xaAirLDualBindOne(head(b), acc);
  } else {
    return acc;
  }
}

/**
 * Class of the values the worklist `stk` of `(form . bound)` items may return, joined onto `acc` (an index list, or
 * `'all`), given the definition names `dn` and the classes `cls`; `bound` maps the names in scope (a parameter to
 * `(index . guard)`, a clear `let` local to `('let init . bound)` (xa-air-l-dual-let-binds), any other binder to `t`),
 * which also shadow call heads.
 */
export function xaAirLDualClassP(stk: unknown, dn: unknown, cls: unknown, acc: unknown): unknown {
  if (((stk === null) || al_eq(acc, sym("all")))) {
    return acc;
  } else {
    const e = head(head(stk));
    const bd = tail(head(stk));
    const hd = ((pairp(e) && symbolp(head(e)) && (!(head(e) === null))) ? symbolToString(head(e)) : null);
    const bn = ((hd === null) ? null : xaBiName(hd));
    if ((numberp(e) || f64p(e))) {
      return sym("all");
    } else if (symbolp(e)) {
      const v = ((e === null) ? null : xaSbGetVal(symbolToString(e), bd));
      if ((pairp(v) && numberp(head(v)))) {
        return xaAirLDualClassP(tail(stk), dn, cls, xaAirLDualAddIx(head(v), acc));
      } else if ((pairp(v) && al_eq(head(v), sym("let")))) {
        return xaAirLDualClassP(cons(tail(v), tail(stk)), dn, cls, acc);
      } else {
        return sym("all");
      }
    } else if (((hd === null) || al_truthy(xaSbHasP(hd, bd)))) {
      return sym("all");
    } else if (al_truthy(xaSbHasP(hd, dn))) {
      const c = xaSbGetVal(hd, cls);
      if (al_eq(c, sym("all"))) {
        return sym("all");
      } else {
        return xaAirLDualClassP(xaAirLDualArgItems(c, tail(e), bd, tail(stk)), dn, cls, acc);
      }
    } else if (al_truthy(xaAirLDualFreshOpP(bn))) {
      return xaAirLDualClassP(tail(stk), dn, cls, acc);
    } else if (al_equal(bn, "f64")) {
      return xaAirLDualClassP((
        al_truthy(xaAirLDualIntP(xaAirLNthOrNil(e, 1n), bd, dn))
          ? tail(stk)
          : cons(cons(xaAirLNthOrNil(e, 1n), bd), tail(stk))
      ), dn, cls, acc);
    } else {
      const ks = xaAirLDualTails(e, bn, bd, dn);
      if (al_eq(ks, sym("bad"))) {
        return sym("all");
      } else {
        return xaAirLDualClassP(xaAppendFast(ks, tail(stk)), dn, cls, acc);
      }
    }
  }
}

/** Index list `acc` with `i` added. */
export function xaAirLDualAddIx(i: unknown, acc: unknown): unknown {
  if (al_truthy(xaAirLDualHasIxP(i, acc))) {
    return acc;
  } else {
    return cons(i, acc);
  }
}

/** True when index `i` is in list `xs`. */
export function xaAirLDualHasIxP(i: unknown, xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if ((head(xs) === i)) {
    return true;
  } else {
    return xaAirLDualHasIxP(i, tail(xs));
  }
}

/** Worklist `stk` plus an item for each argument of `args` at an index of `ix` (a callee may hand those back). */
export function xaAirLDualArgItems(ix: unknown, args: unknown, bd: unknown, stk: unknown): unknown {
  if ((ix === null)) {
    return stk;
  } else {
    return xaAirLDualArgItems(tail(ix), args, bd, cons(cons(xaAirLNthOrNil(args, head(ix)), bd), stk));
  }
}

/** True for a builtin whose every result is a newly boxed float, or that never returns (`error`). */
export function xaAirLDualFreshOpP(bn: unknown): unknown {
  return (
    stringp(bn) &&
    (
      al_equal(bn, "f64+") ||
      (
        al_equal(bn, "f64-") ||
        (
          al_equal(bn, "f64*") ||
          (
            al_equal(bn, "f64/") ||
            (
              al_equal(bn, "f64sqrt") ||
              (
                al_equal(bn, "f64-floor") ||
                (
                  al_equal(bn, "f64-ceil") ||
                  (
                    al_equal(bn, "f64-trunc") ||
                    (
                      al_equal(bn, "f64-vec-ref") ||
                      (
                        al_equal(bn, "f32-vec-ref") ||
                        (
                          al_equal(bn, "f64-vec-dot") ||
                          (
                            al_equal(bn, "f32-vec-dot") ||
                            (
                              al_equal(bn, "f32-vec-dot-at") ||
                              (
                                al_equal(bn, "f64-vec-sum") ||
                                (
                                  al_equal(bn, "f32-vec-sum") ||
                                  (
                                    al_equal(bn, "ext-bytes-f32-dot-at") ||
                                    (
                                      al_equal(bn, "ext-bytes-f32-l2-at") ||
                                      (
                                        al_equal(bn, "__xa_raw_f64_ref") ||
                                        (
                                          al_equal(bn, "bits->f64") ||
                                          (
                                            al_equal(bn, "bytes-f64-at") ||
                                            (
                                              al_equal(bn, "ffi-read-f64") ||
                                              (al_equal(bn, "ffi-read-f32") || (al_equal(bn, "ffi-f64-dot-ptr") || al_equal(bn, "error")))
                                            )
                                          )
                                        )
                                      )
                                    )
                                  )
                                )
                              )
                            )
                          )
                        )
                      )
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
 * True when `x` is never a float (so `(f64 x)` boxes a new one rather than returning `x`): an integer literal, a
 * parameter guarded as an integer, or a fixnum builtin call (no local or user definition `dn` of that name).
 */
export function xaAirLDualIntP(x: unknown, bd: unknown, dn: unknown): unknown {
  if (numberp(x)) {
    return true;
  } else if (symbolp(x)) {
    const v = ((x === null) ? null : xaSbGetVal(symbolToString(x), bd));
    return (
      pairp(v) &&
      (
        numberp(head(v)) &&
        (al_equal(tail(v), "i64") || (al_equal(tail(v), "fix") || al_equal(tail(v), "int")))
      )
    );
  } else if ((pairp(x) &&
    symbolp(head(x)) &&
    (!(head(x) === null)) &&
    (!(al_truthy(xaSbHasP(symbolToString(head(x)), bd)))) &&
    (al_truthy(xaBiAliasP(symbolToString(head(x)))) ||
      (!(al_truthy(xaSbHasP(symbolToString(head(x)), dn))))))) {
    const h = xaBiName(symbolToString(head(x)));
    return (
      al_equal(h, "fx+") ||
      (
        al_equal(h, "fx-") ||
        (al_equal(h, "fx*") || (al_equal(h, "fx/") || (al_equal(h, "fxmod") || al_equal(h, "len"))))
      )
    );
  } else {
    return null;
  }
}

/**
 * Worklist items for the values form `e` (builtin head name `bn`, bound names `bd`, definition names `dn`) may return,
 * or `'bad` for a form this walk does not follow.
 */
export function xaAirLDualTails(e: unknown, bn: unknown, bd: unknown, dn: unknown): unknown {
  if (al_equal(bn, "if")) {
    if ((xaListLen(e) === 4n)) {
      return [cons(nth(2n, e), bd), cons(nth(3n, e), bd)];
    } else {
      return sym("bad");
    }
  } else if (al_equal(bn, "cond")) {
    return xaAirLDualClauseTails(tail(e), bd, true, null);
  } else if (al_equal(bn, "case")) {
    return xaAirLDualClauseTails((pairp(tail(e)) ? tail(tail(e)) : null), bd, null, null);
  } else if (al_equal(bn, "progn")) {
    return xaAirLDualLast(tail(e), bd);
  } else if ((al_equal(bn, "when") || al_equal(bn, "unless"))) {
    return xaAirLDualLast((pairp(tail(e)) ? tail(tail(e)) : null), bd);
  } else if ((al_equal(bn, "let") || al_equal(bn, "let*"))) {
    const body = (pairp(tail(e)) ? tail(tail(e)) : null);
    return xaAirLDualLast(body, xaAirLDualLetBinds(nth(1n, e), body, al_equal(bn, "let*"), bd, bd, dn));
  } else if ((al_equal(bn, "mv-let") || al_equal(bn, "bind"))) {
    return xaAirLDualLast(((xaListLen(e) >= 3n) ? tail(tail(tail(e))) : null), xaAirLDualBindNames(nth(1n, e), bd));
  } else if ((al_equal(bn, "and") || al_equal(bn, "or"))) {
    return xaAirLDualItems(tail(e), bd, null);
  } else if (al_equal(bn, "->>")) {
    if ((!pairp(tail(e)))) {
      return sym("bad");
    } else if ((tail(tail(e)) === null)) {
      return [cons(nth(1n, e), bd)];
    } else {
      const s = head(reverse(e));
      return [cons((symbolp(s) ? [s] : s), bd)];
    }
  } else {
    return sym("bad");
  }
}

/** Items for the last forms of `cond` (`test-p`: a clause without a body yields its test) or `case` clauses `cls`. */
export function xaAirLDualClauseTails(cls: unknown, bd: unknown, testP: unknown, acc: unknown): unknown {
  if ((cls === null)) {
    return acc;
  } else if (((!pairp(head(cls))) || ((!al_truthy(testP)) && (!pairp(tail(head(cls))))))) {
    return sym("bad");
  } else {
    return xaAirLDualClauseTails(tail(cls), bd, testP, cons(cons(head(reverse(head(cls))), bd), acc));
  }
}

/** One item for the last form of body `forms`, or `'bad` when it is empty. */
export function xaAirLDualLast(forms: unknown, bd: unknown): unknown {
  if (pairp(forms)) {
    return [cons(head(reverse(forms)), bd)];
  } else {
    return sym("bad");
  }
}

/** Items for every form of `xs` (each operand of `and`/`or` may be its value). */
export function xaAirLDualItems(xs: unknown, bd: unknown, acc: unknown): unknown {
  if (pairp(xs)) {
    return xaAirLDualItems(tail(xs), bd, cons(cons(head(xs), bd), acc));
  } else {
    return acc;
  }
}

/**
 * Bound map for the body `body` of a `let` (or, with `star`, a `let*`) with binders `bs`, extending `bd` (`bd0` is the
 * map outside the form): a binder clear in its scope (xa-air-l-dual-clear-p) maps to `('let init . bound)`, so a
 * result through it is its initial form's, any other to `t`.
 */
export function xaAirLDualLetBinds(bs: unknown, body: unknown, star: unknown, bd0: unknown, bd: unknown, dn: unknown): unknown {
  if ((!pairp(bs))) {
    return bd;
  } else {
    const b = head(bs);
    const n = xaAirLDualBinderName(b);
    const v = (
      (stringp(n) &&
        pairp(b) &&
        pairp(tail(b)) &&
        (tail(tail(b)) === null) &&
        al_truthy(xaAirLDualClearP(n, xaAppendFast(tail(bs), body), body, dn)))
        ? cons(sym("let"), cons(nth(1n, b), (al_truthy(star) ? bd : bd0)))
        : true
    );
    return xaAirLDualLetBinds(tail(bs), body, star, bd0, (stringp(n) ? xaSbPut(n, v, bd) : bd), dn);
  }
}

/** Name a binder (`name`, `(name init)` or `((name type) init)`) introduces, or nil. */
export function xaAirLDualBinderName(b: unknown): unknown {
  if (stringp(b)) {
    return b;
  } else if ((symbolp(b) && (!(b === null)))) {
    return symbolToString(b);
  } else if (pairp(b)) {
    return xaAirLDualBinderName(head(b));
  } else {
    return null;
  }
}

/**
 * True when every occurrence of the variable named `n` in the forms `scope` (the later binders and the body) is a
 * tail result of `body` or a direct operand of an unboxed f64 builtin, so its object can leave only as the result. Any
 * other use, a rebinding included, counts against it.
 */
export function xaAirLDualClearP(n: unknown, scope: unknown, body: unknown, dn: unknown): unknown {
  return al_bool((xaAirLDualOcc(scope, n, 0n) === al_wrap((xaAirLDualSafe(scope, n, dn, 0n) + xaAirLDualTailc(xaAirLDualPushLast(body, null), n, 0n)))));
}

/** Occurrences of the symbol named `n` anywhere in the forms of worklist `stk`, onto `acc`. */
export function xaAirLDualOcc(stk: unknown, n: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else if (pairp(head(stk))) {
    return xaAirLDualOcc(xaAirLDualPushAll(head(stk), tail(stk)), n, acc);
  } else if (al_truthy(xaAirLDualSymIsP(head(stk), n))) {
    return xaAirLDualOcc(tail(stk), n, al_wrap((acc + 1n)));
  } else {
    return xaAirLDualOcc(tail(stk), n, acc);
  }
}

/**
 * Occurrences of the symbol named `n` in the forms of worklist `stk` as a direct operand of an f64 builtin that the
 * unboxed convention consumes unboxed (xa-air-l-rcc-f64-op-class) and that neither keeps nor returns it.
 */
export function xaAirLDualSafe(stk: unknown, n: unknown, dn: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else if ((!pairp(head(stk)))) {
    return xaAirLDualSafe(tail(stk), n, dn, acc);
  } else {
    const e = head(stk);
    const hd = ((symbolp(head(e)) && (!(head(e) === null))) ? symbolToString(head(e)) : null);
    const k = (
      (stringp(hd) &&
        (!(al_truthy(xaSbHasP(hd, dn)))) &&
        (xaAirLRccF64OpClass(xaBiName(hd), null) > 0n))
        ? xaAirLDualOccArgs(tail(e), n, 0n)
        : 0n
    );
    return xaAirLDualSafe(xaAirLDualPushAll(e, tail(stk)), n, dn, al_wrap((acc + k)));
  }
}

/** Elements of `xs` that are the symbol named `n`, onto `acc`. */
export function xaAirLDualOccArgs(xs: unknown, n: unknown, acc: unknown): unknown {
  if ((!pairp(xs))) {
    return acc;
  } else {
    return xaAirLDualOccArgs(tail(xs), n, (al_truthy(xaAirLDualSymIsP(head(xs), n)) ? al_wrap((acc + 1n)) : acc));
  }
}

/** True when `x` is the symbol named `n`. */
export function xaAirLDualSymIsP(x: unknown, n: unknown): unknown {
  return (symbolp(x) && (al_bool((!(x === null))) && al_equal(symbolToString(x), n)));
}

/**
 * Tail results of the forms of worklist `stk` that are the symbol named `n`, onto `acc` (the tail positions of
 * xa-air-l-dual-tails).
 */
export function xaAirLDualTailc(stk: unknown, n: unknown, acc: unknown): unknown {
  if ((stk === null)) {
    return acc;
  } else {
    const e = head(stk);
    const rem = tail(stk);
    const h = ((pairp(e) && symbolp(head(e)) && (!(head(e) === null))) ? symbolToString(head(e)) : "");
    const args = (pairp(e) ? tail(e) : null);
    if ((!pairp(e))) {
      return xaAirLDualTailc(rem, n, (al_truthy(xaAirLDualSymIsP(e, n)) ? al_wrap((acc + 1n)) : acc));
    } else if (al_equal(h, "if")) {
      return xaAirLDualTailc(xaAirLDualPushAll((pairp(args) ? tail(args) : null), rem), n, acc);
    } else if (al_equal(h, "cond")) {
      return xaAirLDualTailc(xaAirLDualClauseLasts(args, rem), n, acc);
    } else if (al_equal(h, "case")) {
      return xaAirLDualTailc(xaAirLDualClauseLasts((pairp(args) ? tail(args) : null), rem), n, acc);
    } else if (al_equal(h, "progn")) {
      return xaAirLDualTailc(xaAirLDualPushLast(args, rem), n, acc);
    } else if ((al_equal(h, "when") || al_equal(h, "unless") || al_equal(h, "let") || al_equal(h, "let*"))) {
      return xaAirLDualTailc(xaAirLDualPushLast((pairp(args) ? tail(args) : null), rem), n, acc);
    } else if ((al_equal(h, "mv-let") || al_equal(h, "bind"))) {
      return xaAirLDualTailc(xaAirLDualPushLast(((pairp(args) && pairp(tail(args))) ? tail(tail(args)) : null), rem), n, acc);
    } else if ((al_equal(h, "and") || al_equal(h, "or"))) {
      return xaAirLDualTailc(xaAirLDualPushAll(args, rem), n, acc);
    } else if ((al_equal(h, "->>") && pairp(args) && (tail(args) === null))) {
      return xaAirLDualTailc(cons(head(args), rem), n, acc);
    } else {
      return xaAirLDualTailc(rem, n, acc);
    }
  }
}

/** Worklist `stk` plus the last form of each clause of `cls` (its test when it has no body). */
export function xaAirLDualClauseLasts(cls: unknown, stk: unknown): unknown {
  if ((!pairp(cls))) {
    return stk;
  } else if (pairp(head(cls))) {
    return xaAirLDualClauseLasts(tail(cls), cons(head(reverse(head(cls))), stk));
  } else {
    return xaAirLDualClauseLasts(tail(cls), stk);
  }
}

/** Worklist `stk` plus the last form of `forms`. */
export function xaAirLDualPushLast(forms: unknown, stk: unknown): unknown {
  if (pairp(forms)) {
    return cons(head(reverse(forms)), stk);
  } else {
    return stk;
  }
}

/** Raw `f64` parameter budget for dual-entry analysis: 6 on Win64, 32 (Tier 1 + Tier 2) when W13-B is active, else 8. */
export function xaAirLDualFpCap(cmod: unknown): unknown {
  if (al_truthy(xaTgtWin64AbiP(xaCmodTargetDesc(cmod)))) {
    return 6n;
  } else if (al_truthy(xaAirW13bModeOnP(cmod))) {
    return 32n;
  } else {
    return 8n;
  }
}

/** Tier-1 FP register ceiling (non-self tailcalls demote Tier-2 callees to this limit): 6 Win64, 16 AArch64, 15 SysV. */
export function xaAirLDualT1Cap(cmod: unknown): unknown {
  const td = xaCmodTargetDesc(cmod);
  if (al_truthy(xaTgtWin64AbiP(td))) {
    return 6n;
  } else if (((!(td === null)) && al_truthy(xaTgtA64P(td)))) {
    return 16n;
  } else {
    return 15n;
  }
}

/** Collect `!map` of definitions whose `rcc` carries more than `t1-cap` raw `f64` parameters. */
// local
/** @unique acc: !map, -> !map */
function xaAirLDualT2Cands(defs: unknown, fs: unknown, t1Cap: bigint, acc: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((defs === null)) {
    return acc;
  } else {
    const nm = nth(0n, head(defs));
    const rcc = (stringp(nm) ? xaAirLRccOf(nm, fs) : null);
    return xaAirLDualT2Cands(tail(defs), fs, t1Cap, (
      (pairp(rcc) && pairp(head(rcc)) && (xaAirLDualCountF64(head(rcc), 0n) > t1Cap))
        ? mapPut(acc, nm, true)
        : acc
    ));
  }
}

/** Build per-function `!map` from `defs` and `sqs` (`fname -> (or sq t)`) so `xa-air-l-lower-def` skips re-scanning `body`. */
/** @unique acc: !map, -> !map */
export function xaAirLCwSetqMap(defs: unknown, sqs: unknown, acc: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if (((defs === null) || (sqs === null))) {
    return acc;
  } else {
    const nm = nth(0n, head(defs));
    const sq = head(sqs);
    return xaAirLCwSetqMap(tail(defs), tail(sqs), (stringp(nm) ? mapPut(acc, nm, ((sq === null) ? true : sq)) : acc));
  }
}

/** Push pair elements of a (possibly improper) list onto a worklist, skipping atoms with zero allocation. */
export function xaAirLRccPushItems(e: unknown, stk: unknown): unknown {
  if (pairp(e)) {
    return xaAirLRccPushItems(tail(e), (pairp(head(e)) ? cons(head(e), stk) : stk));
  } else {
    return stk;
  }
}

/** Possibly-tail positions of an expression list body: push its last proper element without reversing. */
export function xaAirLRccPushLast(body: unknown, stk: unknown): unknown {
  if ((!pairp(body))) {
    return stk;
  } else if (pairp(tail(body))) {
    return xaAirLRccPushLast(tail(body), stk);
  } else {
    return cons(head(body), stk);
  }
}

/** Demote Tier-2 (`> t1-cap`) raw `f64` parameters on any callee reached by a non-self tail call in `defs`. */
export function xaAirLDualDemoteT2Tails(defs: unknown, fs: unknown, t1Cap: unknown): unknown {
  const cands = xaAirLDualT2Cands(defs, fs, t1Cap, new Map());
  if ((al_len(cands) === 0n)) {
    return fs;
  } else {
    const tmap = xaAirLRccTailMap(defs, cands, null, new Map());
    const ks = mapKeys(tmap);
    return xaAirLDualDemoteT2Loop(ks, tmap, t1Cap, fs);
  }
}

/** Helper loop for xa-air-l-dual-demote-t2-tails: cap raw `f64` params of non-self tail-called callees at `t1-cap`. */
export function xaAirLDualDemoteT2Loop(ks: unknown, tmap: unknown, t1Cap: unknown, fs: unknown): unknown {
  if ((ks === null)) {
    return fs;
  } else {
    const nm = head(ks);
    const callers = xaSbGetVal(nm, tmap);
    const nonSelf = ((!(callers === null)) ? xaAirLDualHasOtherKeyP(mapKeys(callers), nm) : null);
    const rcc = (al_truthy(nonSelf) ? xaAirLRccOf(nm, fs) : null);
    if ((pairp(rcc) && pairp(head(rcc)) && (xaAirLDualCountF64(head(rcc), 0n) > t1Cap))) {
      const sig = xaSbGetVal(nm, fs);
      const nptys = xaAirLRccCapPtys(head(rcc), t1Cap, null);
      const nrcc = cons(nptys, tail(rcc));
      const nsig = [nth(0n, sig), nth(1n, sig), nth(2n, sig), nth(3n, sig), nth(4n, sig), nrcc];
      return xaAirLDualDemoteT2Loop(tail(ks), tmap, t1Cap, xaSbPut(nm, nsig, fs));
    } else {
      return xaAirLDualDemoteT2Loop(tail(ks), tmap, t1Cap, fs);
    }
  }
}

/** True when list `ks` contains a name other than `self`. */
export function xaAirLDualHasOtherKeyP(ks: unknown, self: unknown): unknown {
  if ((ks === null)) {
    return null;
  } else if ((!(al_equal(head(ks), self)))) {
    return true;
  } else {
    return xaAirLDualHasOtherKeyP(tail(ks), self);
  }
}

/** Count `"f64"` entries in representation list `ptys`. */
export function xaAirLDualCountF64(ptys: unknown, acc: unknown): unknown {
  if ((ptys === null)) {
    return acc;
  } else if (al_equal(head(ptys), "f64")) {
    return xaAirLDualCountF64(tail(ptys), al_wrap((acc + 1n)));
  } else {
    return xaAirLDualCountF64(tail(ptys), acc);
  }
}

/** Audited cold-block noreturn error routines eligible for B3 box-at-sink (never store or return their argument). */
export function xaAirDualB3Sinks(): unknown {
  return [
    "rt_err_expects",
    "rt_err_len_type",
    "rt_err_i64_val",
    "rt_err_type",
    "rt_err_not_num",
    "rt_err_not_str",
    "rt_err_not_vec",
    "rt_err_pair",
    "rt_err_arity",
    "rt_err_notfn",
    "rt_err_i64raw_ovf"
  ];
}

/** True when `name` is in the audited B3 cold-sink table. */
export function xaAirDualB3SinkP(name: unknown): unknown {
  return xaAirDualStrMemP(name, xaAirDualB3Sinks());
}

/** True when string `s` appears in string list `xs`. */
export function xaAirDualStrMemP(s: unknown, xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_equal(s, head(xs))) {
    return true;
  } else {
    return xaAirDualStrMemP(s, tail(xs));
  }
}

/** True when single convention atom `x` (symbol or string) equals `tag`. */
export function xaAirIntConvAtomP(x: unknown, tag: unknown): unknown {
  if (symbolp(x)) {
    return al_equal(symbolToString(x), tag);
  } else if (stringp(x)) {
    return al_equal(x, tag);
  } else {
    return null;
  }
}

/** True when convention descriptor `conv` (symbol, string, or list of them) includes `tag`. */
export function xaAirIntConvHasP(conv: unknown, tag: unknown): unknown {
  if ((conv === null)) {
    return null;
  } else if (pairp(conv)) {
    if (al_truthy(xaAirIntConvAtomP(head(conv), tag))) {
      return true;
    } else {
      return xaAirIntConvHasP(tail(conv), tag);
    }
  } else {
    return xaAirIntConvAtomP(conv, tag);
  }
}

/** True when RA target `target` is AArch64. */
export function xaAirIntA64P(target: unknown): unknown {
  return (vecp(target) && al_equal(xaAirRaTgtName(target), "aarch64"));
}

/** True when RA target `target` is Windows x64 (`xmm0..xmm5` only). */
export function xaAirIntWin64P(target: unknown): unknown {
  return (
    vecp(target) &&
    (al_equal(xaAirRaTgtName(target), "x86-64") && al_bool((xaListLen(xaAirRaTgtFp(target)) <= 6n)))
  );
}

/** True when any representation in `reps` is SIMD (disqualifies scalar `raw-f64-v2` layout). */
export function xaAirIntHasSimdP(reps: unknown): unknown {
  if ((reps === null)) {
    return null;
  } else if (al_eq(xaAirRaRepKind(xaAirRaNormRep(head(reps))), sym("simd"))) {
    return true;
  } else {
    return xaAirIntHasSimdP(tail(reps));
  }
}

/** GPR argument registers the direct conventions fill before TC `extra-args` (8 on AArch64, 6 on x86-64). */
export function xaAirIntGprArgCount(target: unknown): unknown {
  if (al_truthy(xaAirIntA64P(target))) {
    return 8n;
  } else {
    return 6n;
  }
}

/**
 * FP argument registers the legacy conventions fill before TC `extra-args`: the first 8 FP registers of `target`, or
 * all of them when it has fewer (6 on Win64).
 */
export function xaAirIntFpArgCount(target: unknown): unknown {
  const n = xaListLen(xaAirRaTgtFp(target));
  if ((n < 8n)) {
    return n;
  } else {
    return 8n;
  }
}

/**
 * FP argument register count under `raw-f64-v2`: 16 on AArch64 (`d0..d7, d16..d23`), 15 on x86-64 SysV
 * (`xmm0..xmm14`), 6 on Win64.
 */
export function xaAirIntFpV2Count(target: unknown): unknown {
  if (al_truthy(xaAirIntWin64P(target))) {
    return 6n;
  } else if (al_truthy(xaAirIntA64P(target))) {
    return 16n;
  } else {
    const n = xaListLen(xaAirRaTgtFp(target));
    if ((n < 15n)) {
      return n;
    } else {
      return 15n;
    }
  }
}

/** Argument entries `(gpr I)`, `(fp REG)` or `(extra E RK)` of the ordered reps `reps` under legacy conventions. */
export function xaAirIntArgEntries(reps: unknown, target: unknown, gidx: unknown, fidx: unknown, eidx: unknown, acc: unknown): unknown {
  if ((reps === null)) {
    return acc;
  } else {
    const rk = xaAirRaRepKind(xaAirRaNormRep(head(reps)));
    const fpP = (al_eq(rk, sym("fp")) || al_eq(rk, sym("simd")));
    if ((al_truthy(fpP) && (fidx < xaAirIntFpArgCount(target)))) {
      return xaAirIntArgEntries(tail(reps), target, gidx, al_wrap((fidx + 1n)), eidx, cons([sym("fp"), nth(fidx, xaAirRaTgtFp(target))], acc));
    } else if (al_truthy(fpP)) {
      return xaAirIntArgEntries(tail(reps), target, gidx, al_wrap((fidx + 1n)), al_wrap((eidx + (al_eq(rk, sym("simd")) ? 2n : 1n))), cons([sym("extra"), eidx, rk], acc));
    } else if ((gidx < xaAirIntGprArgCount(target))) {
      return xaAirIntArgEntries(tail(reps), target, al_wrap((gidx + 1n)), fidx, eidx, cons([sym("gpr"), gidx], acc));
    } else {
      return xaAirIntArgEntries(tail(reps), target, al_wrap((gidx + 1n)), fidx, al_wrap((eidx + 1n)), cons([sym("extra"), eidx, sym("gpr")], acc));
    }
  }
}

/** Argument entries under `raw-f64-v2`: Tier-1 FP regs up to `fcap`, Tier-2 `(tier2 J)` for `fcap..31`, `(boxed)` >= 32. */
export function xaAirIntArgEntriesV2(reps: unknown, target: unknown, fcap: unknown, gcap: unknown, gidx: unknown, fidx: unknown, t2idx: unknown, eidx: unknown, acc: unknown): unknown {
  if ((reps === null)) {
    return cons(acc, t2idx);
  } else {
    const rk = xaAirRaRepKind(xaAirRaNormRep(head(reps)));
    const fpP = al_eq(rk, sym("fp"));
    if ((al_truthy(fpP) && (fidx < fcap))) {
      return xaAirIntArgEntriesV2(tail(reps), target, fcap, gcap, gidx, al_wrap((fidx + 1n)), t2idx, eidx, cons([sym("fp"), nth(fidx, xaAirRaTgtFp(target))], acc));
    } else if ((al_truthy(fpP) && (fidx < 32n))) {
      return xaAirIntArgEntriesV2(tail(reps), target, fcap, gcap, gidx, al_wrap((fidx + 1n)), al_wrap((t2idx + 1n)), eidx, cons([sym("tier2"), t2idx], acc));
    } else if (al_truthy(fpP)) {
      return xaAirIntArgEntriesV2(tail(reps), target, fcap, gcap, gidx, al_wrap((fidx + 1n)), t2idx, eidx, cons([sym("boxed")], acc));
    } else if ((gidx < gcap)) {
      return xaAirIntArgEntriesV2(tail(reps), target, fcap, gcap, al_wrap((gidx + 1n)), fidx, t2idx, eidx, cons([sym("gpr"), gidx], acc));
    } else {
      return xaAirIntArgEntriesV2(tail(reps), target, fcap, gcap, al_wrap((gidx + 1n)), fidx, t2idx, al_wrap((eidx + 1n)), cons([sym("extra"), eidx, sym("gpr")], acc));
    }
  }
}

/** Result entries `(gpr R)`, `(fp REG)`, `(mv-root K)` or overflow markers of ordered result reps `reps`. */
export function xaAirIntRetEntriesEx(reps: unknown, target: unknown, rawMvP: unknown, fretCap: unknown, gidx: unknown, fidx: unknown, acc: unknown): unknown {
  if ((reps === null)) {
    return acc;
  } else {
    const rk = xaAirRaRepKind(xaAirRaNormRep(head(reps)));
    const fpP = (al_eq(rk, sym("fp")) || al_eq(rk, sym("simd")));
    const trets = xaAirRaTgtRets(target);
    if (al_truthy(fpP)) {
      return xaAirIntRetEntriesEx(tail(reps), target, rawMvP, fretCap, gidx, al_wrap((fidx + 1n)), cons(
        ((fidx < fretCap) ? [sym("fp"), nth(fidx, xaAirRaTgtFp(target))] : [sym("fp-overflow"), fidx]),
        acc
      ));
    } else if ((gidx < xaListLen(trets))) {
      return xaAirIntRetEntriesEx(tail(reps), target, rawMvP, fretCap, al_wrap((gidx + 1n)), fidx, cons([sym("gpr"), nth(gidx, trets)], acc));
    } else if (al_truthy(rawMvP)) {
      return xaAirIntRetEntriesEx(tail(reps), target, rawMvP, fretCap, al_wrap((gidx + 1n)), fidx, cons([sym("gpr-overflow"), gidx], acc));
    } else {
      return xaAirIntRetEntriesEx(tail(reps), target, rawMvP, fretCap, al_wrap((gidx + 1n)), fidx, cons([sym("mv-root"), al_wrap((gidx - xaListLen(trets)))], acc));
    }
  }
}

/** Legacy wrapper for xa-air-int-ret-entries-ex. */
export function xaAirIntRetEntries(reps: unknown, target: unknown, gidx: unknown, fidx: unknown, acc: unknown): unknown {
  return xaAirIntRetEntriesEx(reps, target, null, xaAirIntFpArgCount(target), gidx, fidx, acc);
}

/**
 * Layout `(args-vec rets-vec (n-fp-reg m-tier2 n-fp-ret))` of a signature under convention `conv` (`legacy`,
 * `raw-f64-v2`, `raw-mv`, or a list of conventions). SIMD params or Win64 keep legacy argument layout.
 */
export function xaAirIntArgLayout(target: unknown, conv: unknown, preps: unknown, rreps: unknown): unknown {
  const v2Req = xaAirIntConvHasP(conv, "raw-f64-v2");
  const v2P = (
    al_truthy(v2Req)
      ? (
        al_bool((!al_truthy(xaAirIntWin64P(target)))) &&
        al_bool((!al_truthy(xaAirIntHasSimdP(preps))))
      )
      : null
  );
  const rmvP = xaAirIntConvHasP(conv, "raw-mv");
  const fcap = (al_truthy(v2P) ? xaAirIntFpV2Count(target) : xaAirIntFpArgCount(target));
  const fretCap = xaAirIntFpArgCount(target);
  const ares = (
    al_truthy(v2P)
      ? xaAirIntArgEntriesV2(preps, target, fcap, xaAirIntGprArgCount(target), 0n, 0n, 0n, 0n, null)
      : cons(xaAirIntArgEntries(preps, target, 0n, 0n, 0n, null), 0n)
  );
  const arents = xaAirListToVec(reverse(head(ares)));
  const mT2 = tail(ares);
  const rrents = xaAirListToVec(reverse(xaAirIntRetEntriesEx(rreps, target, rmvP, fretCap, 0n, 0n, null)));
  return [arents, rrents, [fcap, mT2, fretCap]];
}

/** Argument entry of position `pos` in layout `lay`. */
export function xaAirIntArgSlot(lay: unknown, pos: unknown): unknown {
  return al_vec_ref(nth(0n, lay), pos);
}

/** Result entry of position `pos` in layout `lay`. */
export function xaAirIntRetSlot(lay: unknown, pos: unknown): unknown {
  return al_vec_ref(nth(1n, lay), pos);
}

/** Number of Tier-2 outgoing/incoming stack slots in layout `lay` (0 when nil or legacy). */
export function xaAirIntTier2Count(lay: unknown): unknown {
  if ((lay === null)) {
    return 0n;
  } else {
    return nth(1n, nth(2n, lay));
  }
}

/** 16-byte aligned stack area in bytes for `m` Tier-2 8-byte slots (0 when `m <= 0`). */
export function xaAirIntTier2Bytes(m: unknown): unknown {
  if ((m <= 0n)) {
    return 0n;
  } else {
    return al_wrap((al_wrap(al_div(al_wrap((al_wrap((m * 8n)) + 15n)), 16n)) * 16n));
  }
}

/** True when the `fidx`-th FP/SIMD-class argument travels in an FP register under layout `lay` (nil: today's rule). */
export function xaAirIntFpArgRegP(lay: unknown, fidx: unknown): boolean {
  return al_bool((fidx < ((lay === null) ? 8n : nth(0n, nth(2n, lay)))));
}

/** True when the `fidx`-th FP/SIMD-class result returns in an FP register under layout `lay` (nil: today's rule). */
export function xaAirIntFpRetRegP(lay: unknown, fidx: unknown): boolean {
  return al_bool((fidx < ((lay === null) ? 8n : nth(2n, nth(2n, lay)))));
}

/** Extract the `(convs (params ...) (rets ...))` payload of an instruction or terminator's `(attr abi ...)` clause. */
export function xaAirIntAbiAttr(ins: unknown): unknown {
  const tag = (vecp(ins) ? al_vec_ref(ins, 0n) : (pairp(ins) ? head(ins) : null));
  if ((tag === null)) {
    return null;
  } else {
    const attrs = (al_eq(tag, sym("air-inst")) ? xaAirInstAttrs(ins) : (al_eq(tag, sym("air-term")) ? xaAirTermAttrs(ins) : null));
    const av = ((attrs === null) ? null : xaAirVGetAttr(attrs, "abi"));
    if ((pairp(av) && pairp(tail(av)))) {
      return tail(av);
    } else {
      return null;
    }
  }
}

/** True when call instruction `ins` carries a `raw-mv` ABI clause. */
export function xaAirIntCallRawMvP(ins: unknown): unknown {
  const abi = xaAirIntAbiAttr(ins);
  return (pairp(abi) ? xaAirIntConvHasP(nth(0n, abi), "raw-mv") : null);
}

/** True when AIR function `air-fn` carries the `raw-mv` attribute. */
export function xaAirIntFnRawMvP(airFn: unknown): unknown {
  return (
    pairp(airFn)
      ? (al_eq(head(airFn), sym("air-fn")) ? xaAirVHasAttrP(xaAirFnAttrs(airFn), "raw-mv") : null)
      : null
  );
}

/** True when AIR function `air-fn` carries the `raw-f64-v2` attribute. */
export function xaAirIntFnV2P(airFn: unknown): unknown {
  return (
    pairp(airFn)
      ? (al_eq(head(airFn), sym("air-fn")) ? xaAirVHasAttrP(xaAirFnAttrs(airFn), "raw-f64-v2") : null)
      : null
  );
}

/**
 * Layout a call-side consumer derives from the call instruction `ins` alone (its `(attr abi ...)` clause), or nil
 * for today's legacy convention.
 */
export function xaAirIntCallLayout(ins: unknown, target: unknown): unknown {
  const abi = xaAirIntAbiAttr(ins);
  if (((abi === null) || (!vecp(target)))) {
    return null;
  } else {
    const convs = nth(0n, abi);
    const preps = ((pairp(nth(1n, abi)) && al_eq(head(nth(1n, abi)), sym("params"))) ? tail(nth(1n, abi)) : null);
    const rreps = ((pairp(nth(2n, abi)) && al_eq(head(nth(2n, abi)), sym("rets"))) ? tail(nth(2n, abi)) : null);
    return xaAirIntArgLayout(target, convs, preps, rreps);
  }
}

/** Declared types of the AIR parameters `params` (untyped ones as "val"), onto `acc` (reversed). */
export function xaAirIntParamTypes(params: unknown, acc: unknown): unknown {
  if ((params === null)) {
    return acc;
  } else {
    const pty = xaAirVParamType(head(params));
    return xaAirIntParamTypes(tail(params), cons(((pty === null) ? "val" : pty), acc));
  }
}

/** Representations of the entry-block parameter vreg ids `params` in `vregs` (unknown ones as "val"), onto `acc`. */
export function xaAirIntMfnParamReps(vregs: unknown, params: unknown, acc: unknown): unknown {
  if ((params === null)) {
    return acc;
  } else {
    const rep = xaAirRaVidRep(vregs, head(params));
    return xaAirIntMfnParamReps(vregs, tail(params), cons(((rep === null) ? "val" : rep), acc));
  }
}

/** Convention list derived from an AIR function's attributes (`raw-f64-v2` and/or `raw-mv`, or `'legacy`). */
export function xaAirIntFnConv(attrs: unknown): unknown {
  const c0 = (al_truthy(xaAirVHasAttrP(attrs, "raw-mv")) ? [sym("raw-mv")] : null);
  const c1 = (al_truthy(xaAirVHasAttrP(attrs, "raw-f64-v2")) ? cons(sym("raw-f64-v2"), c0) : c0);
  if ((c1 === null)) {
    return sym("legacy");
  } else {
    return c1;
  }
}

/**
 * Layout of the own signature of `fn` (an AIR function: parameters and results; an RA `ra-mfn`: its entry-block
 * parameters and function attributes from slot 6) under `target`, read by entry, return and RA-preference consumers;
 * nil without a function or target.
 */
export function xaAirIntFnLayout(fn: unknown, target: unknown): unknown {
  if ((!vecp(target))) {
    return null;
  } else if ((pairp(fn) && al_eq(head(fn), sym("air-fn")))) {
    return xaAirIntArgLayout(target, xaAirIntFnConv(xaAirFnAttrs(fn)), reverse(xaAirIntParamTypes(xaAirFnParams(fn), null)), xaAirFnRets(fn));
  } else if ((vecp(fn) && (al_len(fn) > 3n) && al_eq(al_vec_ref(fn, 0n), sym("ra-mfn")))) {
    const blks = al_vec_ref(fn, 3n);
    const preps = (
      (al_len(blks) > 0n)
        ? reverse(xaAirIntMfnParamReps(al_vec_ref(fn, 2n), al_vec_ref(al_vec_ref(blks, 0n), 3n), null))
        : null
    );
    const attrs = ((al_len(fn) > 6n) ? al_vec_ref(fn, 6n) : null);
    const conv = xaAirIntFnConv(attrs);
    return xaAirIntArgLayout(target, conv, preps, null);
  } else {
    return null;
  }
}

/**
 * Layout a block terminator `tm` (op `tm-op`) passes its operands under: the function's own layout `fn-lay` for `ret`,
 * the call layout for `tailcall` / `tailcall.u`, else nil (today's convention).
 */
export function xaAirIntTermLayout(tm: unknown, tmOp: unknown, fnLay: unknown, target: unknown): unknown {
  if (al_equal(tmOp, "ret")) {
    return fnLay;
  } else if ((al_equal(tmOp, "tailcall") || al_equal(tmOp, "tailcall.u"))) {
    return xaAirIntCallLayout(tm, target);
  } else {
    return null;
  }
}

/** Format ordered `(POS REP CLASS LOC)` rows for parameter or result vector `svec` and rep list `reps`. */
export function xaAirDualDescRows(reps: unknown, svec: unknown, pos: unknown, acc: unknown): unknown {
  if (((reps === null) || (pos >= al_len(svec)))) {
    return reverse(acc);
  } else {
    const slot = al_vec_ref(svec, pos);
    const cls = head(slot);
    const loc = (al_eq(cls, sym("extra")) ? [nth(1n, slot), nth(2n, slot)] : (pairp(tail(slot)) ? nth(1n, slot) : null));
    return xaAirDualDescRows(tail(reps), svec, al_wrap((pos + 1n)), cons([pos, al_str(head(reps)), cls, loc], acc));
  }
}

/** Stage-0 32-bit FNV-1a hash of string `s` starting from seed `h` (used for deterministic 16-hex worker-sym aliases). */
export function xaAirDualFnv32(s: unknown, i: unknown, n: unknown, h: unknown): unknown {
  if ((i >= n)) {
    return h;
  } else {
    return xaAirDualFnv32(s, al_wrap((i + 1n)), n, (((h ^ al_at(s, i)) * 16777619n) & 4294967295n));
  }
}

/** Format unsigned 32-bit integer `v` as 8 lowercase hex characters. */
export function xaAirDualHex8(v: unknown, i: unknown, acc: unknown): unknown {
  if ((i >= 8n)) {
    return acc;
  } else {
    const d = ((v >> (al_wrap((al_wrap((7n - i)) * 4n)) & 63n)) & 15n);
    const ch = al_sub("0123456789abcdef", d, al_wrap((d + 1n)));
    return xaAirDualHex8(v, al_wrap((i + 1n)), (acc + ch));
  }
}

/** Extract `(dropped-guards ...)` list recorded by `xa-air-l-worker-drop-guards` on `attrs`, or nil if none. */
export function xaAirDualDroppedGuards(attrs: unknown): unknown {
  if ((!pairp(attrs))) {
    return null;
  } else if ((pairp(head(attrs)) && al_equal(al_str(head(head(attrs))), "dropped-guards"))) {
    return tail(head(attrs));
  } else {
    return xaAirDualDroppedGuards(tail(attrs));
  }
}

/** Extract explicit `(worker-sym "...")` attribute from `attrs`, or nil. */
export function xaAirDualAttrWsym(attrs: unknown): unknown {
  if ((!pairp(attrs))) {
    return null;
  } else if ((pairp(head(attrs)) &&
    pairp(tail(head(attrs))) &&
    al_equal(al_str(head(head(attrs))), "worker-sym") &&
    stringp(nth(1n, head(attrs))))) {
    return nth(1n, head(attrs));
  } else {
    return xaAirDualAttrWsym(tail(attrs));
  }
}

/**
 * Derive hidden global worker alias `__air_w_<h16>_<name>` from worker function `fn`, target `tgt`, reps and dropped
 * guard set (uses explicit `(worker-sym ...)` attr when already attached).
 */
export function xaAirDualWorkerSym(fn: unknown, target: unknown, preps: unknown, rreps: unknown, dropped: unknown): unknown {
  const ex = xaAirDualAttrWsym(xaAirFnAttrs(fn));
  if (stringp(ex)) {
    return ex;
  } else {
    const nm = xaAirFnName(fn);
    const base = (
      ((al_len(nm) >= 14n) &&
        al_truthy(stringEqAt(nm, 0n, "__air_lam_")) &&
        al_truthy(stringEqAt(nm, al_wrap((al_len(nm) - 4n)), "_f64")))
        ? al_sub(nm, 10n, al_wrap((al_len(nm) - 4n)))
        : nm
    );
    const tstr = ((pairp(target) && (xaListLen(target) > 0n)) ? al_str(head(target)) : "x64");
    const canon = xaStdFormatSexp([tstr, base, preps, rreps, dropped]);
    const n = al_len(canon);
    const h1 = xaAirDualFnv32(canon, 0n, n, 2166136261n);
    const h2 = xaAirDualFnv32(canon, 0n, n, 3735928559n);
    const h16 = (xaAirDualHex8(h1, 0n, "") + xaAirDualHex8(h2, 0n, ""));
    return ("__air_w_" + (h16 + ("_" + base)));
  }
}

/**
 * Build exact Section 7.4 emitter-produced `(abi-desc "<worker-sym>" (params (POS REP CLASS LOC) ...) (rets ...)
 * (dropped-guards (I FACT) ...))` records for finalized internal `"closed-world"` workers of verified `lmod`.
 */
export function xaAirDualAbiDescRecords(fns: unknown, target: unknown, acc: unknown): unknown {
  if ((fns === null)) {
    return reverse(acc);
  } else {
    const fn = head(fns);
    const isW = (
      pairp(fn)
        ? (
          al_eq(head(fn), sym("air-fn"))
            ? (
              al_truthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "closed-world"))
                ? al_bool((al_len(xaAirFnBlocks(fn)) > 0n))
                : null
            )
            : null
        )
        : null
    );
    if ((!al_truthy(isW))) {
      return xaAirDualAbiDescRecords(tail(fns), target, acc);
    } else {
      const lay = xaAirIntFnLayout(fn, target);
      const preps = reverse(xaAirIntParamTypes(xaAirFnParams(fn), null));
      const rreps = xaAirFnRets(fn);
      const prows = xaAirDualDescRows(preps, nth(0n, lay), 0n, null);
      const rrows = xaAirDualDescRows(rreps, nth(1n, lay), 0n, null);
      const dropped = xaAirDualDroppedGuards(xaAirFnAttrs(fn));
      const wsym = xaAirDualWorkerSym(fn, target, preps, rreps, dropped);
      const rec = [
        sym("abi-desc"),
        wsym,
        cons(sym("params"), prows),
        cons(sym("rets"), rrows),
        cons(sym("dropped-guards"), dropped)
      ];
      return xaAirDualAbiDescRecords(tail(fns), target, cons(rec, acc));
    }
  }
}

/** Extract the serialized `abi-desc` payload string from an XAO1 text object (XAO7 stays unmodified until W13-Z), or nil. */
export function xaAirDualAbiDescExtract(xao7P: unknown, obj: unknown): unknown {
  if (((!stringp(obj)) || al_truthy(xao7P))) {
    return null;
  } else {
    const p = stringFind(obj, "\n;; ABI-DESC ", 0n);
    if (((p === null) || (p < 0n))) {
      return null;
    } else {
      const s = al_wrap((p + 13n));
      const e = stringFind(obj, "\n", s);
      if (((e === null) || (e < 0n))) {
        return al_sub(obj, s, al_len(obj));
      } else {
        return al_sub(obj, s, e);
      }
    }
  }
}

/**
 * XAO object `obj` (XAO1 text or XAO7 bytes per `xao7-p`) of module `cmod` extended with one `(abi-desc ...)` record per
 * finalized, verified `"closed-world"` worker of AIR-L module `lmod`; XAO7 is left unmodified until W13-Z adds the named
 * section to `xal-xao7-sec-names` so `xal-decode-xao2` / `alien-link` always see valid XAO7 headers.
 */
export function xaAirDualAbiDesc(cmod: unknown, lmod: unknown, xao7P: unknown, obj: unknown): unknown {
  if ((al_truthy(xao7P) ||
    (lmod === null) ||
    (!(pairp(lmod) && al_eq(head(lmod), sym("air-mod")))) ||
    (!stringp(obj)))) {
    return obj;
  } else {
    const td = ((cmod === null) ? null : xaCmodTargetDesc(cmod));
    const tgt = (
      ((!(td === null)) && al_truthy(xaTgtA64P(td)))
        ? xaAirRaTargetA64()
        : xaAirRaTargetForX64Td(td)
    );
    const recs = xaAirDualAbiDescRecords(xaAirModFuncs(lmod), tgt, null);
    if ((recs === null)) {
      return obj;
    } else {
      const vok = (
        al_bool((!al_truthy(xaAirErrP(xaAirVerifyMod(lmod))))) &&
        al_bool((xaAirW13bVerifyAbiMod(lmod) === null))
      );
      if ((!al_truthy(vok))) {
        return obj;
      } else {
        return (obj + ("\n;; ABI-DESC " + (xaStdFormatSexp(recs) + "\n")));
      }
    }
  }
}

/** Safe map lookup returning nil when key `k` is absent from map `m`. */
export function xaAirW13bMget(m: unknown, k: unknown): unknown {
  if (((!(m === null)) && m.has(k))) {
    return (m.get(k) ?? null);
  } else {
    return null;
  }
}

/** True when function `fn` has an attribute that disqualifies closed-world `raw-mv` / `raw-f64-v2` promotion. */
export function xaAirW13bFnEscAttrP(fn: unknown): unknown {
  const attrs = xaAirFnAttrs(fn);
  return al_or(
    xaAirVHasAttrP(attrs, "entry"),
    () => al_or(
      xaAirVHasAttrP(attrs, "ffi-export"),
      () => al_or(
        xaAirVHasAttrP(attrs, "prof"),
        () => al_or(
          xaAirVHasAttrP(attrs, "prof-id"),
          () => al_or(
            xaAirVHasAttrP(attrs, "no-tc"),
            () => al_or(xaAirVHasAttrP(attrs, "isr"), () => xaAirVHasAttrP(attrs, "abi-entry"))
          )
        )
      )
    )
  );
}

/** Record any symbol operands referencing module functions in a flat operand list `ops` into `!map` `esc`. */
// local
/** @unique esc: !map, -> !map */
function xaAirW13bEscFlatU(ops: unknown, fm: unknown, esc: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((ops === null)) {
    return esc;
  } else {
    const op = head(ops);
    if (al_eq(xaAirVOpTag(op), sym("imm-sym"))) {
      const s = al_str(xaAirVOpArg1(op));
      return xaAirW13bEscFlatU(tail(ops), fm, (fm.has(s) ? mapPut(esc, s, true) : esc));
    } else {
      return xaAirW13bEscFlatU(tail(ops), fm, esc);
    }
  }
}

/** Record any symbol operands referencing module functions in `ops` (including `blk-ref`/`sw-arm` args) into `!map` `esc`. */
// local
/** @unique esc: !map, -> !map */
function xaAirW13bEscOpsU(ops: unknown, fm: unknown, esc: ReadonlyMap<unknown, unknown>): ReadonlyMap<unknown, unknown> {
  if ((ops === null)) {
    return esc;
  } else {
    const op = head(ops);
    const tag = xaAirVOpTag(op);
    if (al_eq(tag, sym("imm-sym"))) {
      const s = al_str(xaAirVOpArg1(op));
      return xaAirW13bEscOpsU(tail(ops), fm, (fm.has(s) ? mapPut(esc, s, true) : esc));
    } else if (al_eq(tag, sym("blk-ref"))) {
      return xaAirW13bEscOpsU(tail(ops), fm, xaAirW13bEscFlatU(xaAirVOpArg2(op), fm, esc));
    } else if ((al_eq(tag, sym("sw-arm")) && al_eq(xaAirVOpTag(xaAirVOpArg2(op)), sym("blk-ref")))) {
      return xaAirW13bEscOpsU(tail(ops), fm, xaAirW13bEscFlatU(xaAirVOpArg2(xaAirVOpArg2(op)), fm, esc));
    } else {
      return xaAirW13bEscOpsU(tail(ops), fm, esc);
    }
  }
}

/** Fused in-place `!map` module/block/instruction scanner for W13-B (zero per-instruction state-list allocations). */
// local
/** @unique esc: !map, nstail: !map, tedges: !map, badMv: !map */
function xaAirW13bScanU(funcs: unknown, blks: unknown, b: bigint, nb: bigint, insts: unknown, i: bigint, ni: bigint, fname: unknown, fm: unknown, esc: ReadonlyMap<unknown, unknown>, nstail: ReadonlyMap<unknown, unknown>, tedges: ReadonlyMap<unknown, unknown>, badMv: ReadonlyMap<unknown, unknown>): unknown {
  if ((i < ni)) {
    const ins = al_vec_ref(insts, i);
    const isv = vecp(ins);
    const op0 = (al_truthy(isv) ? al_vec_ref(ins, 2n) : xaAirInstOp(ins));
    const op = (stringp(op0) ? op0 : al_str(op0));
    const args = (al_truthy(isv) ? al_vec_ref(ins, 3n) : xaAirInstArgs(ins));
    const isDir = (al_equal(op, "call") || al_equal(op, "call.u"));
    const cname = (
      (al_truthy(isDir) && pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-sym")))
        ? al_str(xaAirVOpArg1(head(args)))
        : null
    );
    const esc1: ReadonlyMap<unknown, unknown> = xaAirW13bEscOpsU((al_truthy(isDir) ? (pairp(args) ? tail(args) : null) : args), fm, esc); // !unique
    const callee = ((cname === null) ? null : (fm.get(cname) ?? null));
    const esc2: ReadonlyMap<unknown, unknown> = (
      ((!(callee === null)) && (!(xaListLen(tail(args)) === xaListLen(xaAirFnParams(callee)))))
        ? mapPut(esc1, cname, true)
        : esc1
    ); // !unique
    const bad1: ReadonlyMap<unknown, unknown> = (
      (!(callee === null))
        ? (() => {
          const crets = xaAirFnRets(callee);
          if ((pairp(crets) &&
            pairp(tail(crets)) &&
            (!(al_truthy(xaAirW13bDstsMatchP((al_truthy(isv) ? al_vec_ref(ins, 1n) : xaAirInstDsts(ins)), crets)))))) {
            return mapPut(badMv, cname, true);
          } else {
            return badMv;
          }
        })()
        : badMv
    ); // !unique
    return xaAirW13bScanU(funcs, blks, b, nb, insts, al_wrap((i + 1n)), ni, fname, fm, esc2, nstail, tedges, bad1);
  } else if ((b < nb)) {
    const blk = al_vec_ref(blks, b);
    const tm = xaAirBlkTerm(blk);
    const top0 = xaAirTermOp(tm);
    const top = (stringp(top0) ? top0 : al_str(top0));
    const targs = xaAirTermArgs(tm);
    const isTc = (al_equal(top, "tailcall") || al_equal(top, "tailcall.u"));
    const cname = (
      (al_truthy(isTc) && pairp(targs) && al_eq(xaAirVOpTag(head(targs)), sym("imm-sym")))
        ? al_str(xaAirVOpArg1(head(targs)))
        : null
    );
    const esc1: ReadonlyMap<unknown, unknown> = xaAirW13bEscOpsU((al_truthy(isTc) ? (pairp(targs) ? tail(targs) : null) : targs), fm, esc); // !unique
    const callee = ((cname === null) ? null : (fm.get(cname) ?? null));
    const esc2: ReadonlyMap<unknown, unknown> = (
      ((!(callee === null)) && (!(xaListLen(tail(targs)) === xaListLen(xaAirFnParams(callee)))))
        ? mapPut(esc1, cname, true)
        : esc1
    ); // !unique
    const nsP = (al_bool((!(cname === null))) && al_bool((!(al_equal(cname, fname)))));
    const nst1: ReadonlyMap<unknown, unknown> = (al_truthy(nsP) ? mapPut(nstail, cname, true) : nstail); // !unique
    const ted1: ReadonlyMap<unknown, unknown> = (al_truthy(nsP) ? mapPut(tedges, fname, cons(cname, (tedges.get(fname) ?? null))) : ((al_equal(top, "tailcall.clo") || al_equal(top, "tailcall.rt")) ? mapPut(tedges, fname, cons(sym("non-direct"), (tedges.get(fname) ?? null))) : tedges)); // !unique
    const hasCatch = al_or(
      xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler"),
      () => (al_equal(top, "h.catch.enter") || al_equal(top, "h.catch-ret"))
    );
    const bad1: ReadonlyMap<unknown, unknown> = (al_truthy(hasCatch) ? mapPut(badMv, fname, true) : badMv); // !unique
    const nb1 = al_wrap((b + 1n));
    if ((nb1 < nb)) {
      const iv = xaAirBlkInsts(al_vec_ref(blks, nb1));
      return xaAirW13bScanU(funcs, blks, nb1, nb, iv, 0n, al_len(iv), fname, fm, esc2, nst1, ted1, bad1);
    } else {
      return xaAirW13bScanU(funcs, blks, nb1, nb, null, 0n, 0n, fname, fm, esc2, nst1, ted1, bad1);
    }
  } else if ((funcs === null)) {
    return [esc, nstail, tedges, badMv];
  } else {
    const fn = head(funcs);
    const nm = xaAirFnName(fn);
    const esc0: ReadonlyMap<unknown, unknown> = (al_truthy(xaAirW13bFnEscAttrP(fn)) ? mapPut(esc, nm, true) : esc); // !unique
    const nblks = xaAirFnBlocks(fn);
    const nnb = al_len(nblks);
    if ((nnb > 0n)) {
      const iv = xaAirBlkInsts(al_vec_ref(nblks, 0n));
      return xaAirW13bScanU(tail(funcs), nblks, 0n, nnb, iv, 0n, al_len(iv), nm, fm, esc0, nstail, tedges, badMv);
    } else {
      return xaAirW13bScanU(tail(funcs), nblks, 0n, 0n, null, 0n, 0n, nm, fm, esc0, nstail, tedges, badMv);
    }
  }
}

/** True when destination bindings `dsts` match return rep list `crets` in exact length and type order. */
export function xaAirW13bDstsMatchP(dsts: unknown, crets: unknown): unknown {
  if (((dsts === null) && (crets === null))) {
    return true;
  } else if (((dsts === null) || (crets === null))) {
    return null;
  } else if (al_equal(al_str(xaAirVDstType(head(dsts))), al_str(head(crets)))) {
    return xaAirW13bDstsMatchP(tail(dsts), tail(crets));
  } else {
    return null;
  }
}

/** Scan all functions of module `funcs` into `(esc nstail tedges bad-mv)`. */
export function xaAirW13bScanMod(funcs: unknown, fm: unknown, st: unknown): unknown {
  const e0 = nth(0n, st);
  const n0 = nth(1n, st);
  const t0 = nth(2n, st);
  const b0 = nth(3n, st);
  const esc: ReadonlyMap<unknown, unknown> = ((al_len(e0) === 0n) ? new Map() : xaAirCopyToUmap(mapKeys(e0), e0, new Map())); // !unique
  const nst: ReadonlyMap<unknown, unknown> = ((al_len(n0) === 0n) ? new Map() : xaAirCopyToUmap(mapKeys(n0), n0, new Map())); // !unique
  const ted: ReadonlyMap<unknown, unknown> = ((al_len(t0) === 0n) ? new Map() : xaAirCopyToUmap(mapKeys(t0), t0, new Map())); // !unique
  const bad: ReadonlyMap<unknown, unknown> = ((al_len(b0) === 0n) ? new Map() : xaAirCopyToUmap(mapKeys(b0), b0, new Map())); // !unique
  return xaAirW13bScanU(funcs, null, 0n, 0n, null, 0n, 0n, "", fm, esc, nst, ted, bad);
}

/** True when `pname` is used ONLY as the operand of `h.f64.unbox` across all blocks of `fn` (and has >= 1 such use). */
export function xaAirW13bParamOnlyUnboxP(blks: unknown, b: unknown, nb: unknown, pname: unknown, seen: unknown): unknown {
  if ((b >= nb)) {
    return seen;
  } else {
    const blk = al_vec_ref(blks, b);
    const insts = xaAirBlkInsts(blk);
    const r = xaAirW13bInstsOnlyUnboxP(insts, 0n, al_len(insts), pname, seen);
    if (al_eq(r, sym("bad"))) {
      return null;
    } else if (al_truthy(xaAirW13bOpsHasVarP(xaAirTermArgs(xaAirBlkTerm(blk)), pname))) {
      return null;
    } else {
      return xaAirW13bParamOnlyUnboxP(blks, al_wrap((b + 1n)), nb, pname, r);
    }
  }
}

/** Helper for xa-air-w13b-param-only-unbox-p over one block's instructions; returns `'bad`, `t`, or `nil`. */
export function xaAirW13bInstsOnlyUnboxP(insts: unknown, i: unknown, n: unknown, pname: unknown, seen: unknown): unknown {
  if ((i >= n)) {
    return seen;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    if ((!(al_truthy(xaAirW13bOpsHasVarP(args, pname))))) {
      return xaAirW13bInstsOnlyUnboxP(insts, al_wrap((i + 1n)), n, pname, seen);
    } else if ((al_equal(op, "h.f64.unbox") &&
      (xaListLen(args) === 1n) &&
      al_eq(xaAirVOpTag(head(args)), sym("var")) &&
      al_equal(xaAirVOpArg1(head(args)), pname))) {
      return xaAirW13bInstsOnlyUnboxP(insts, al_wrap((i + 1n)), n, pname, true);
    } else {
      return sym("bad");
    }
  }
}

/** True when any flat operand in `ops` references SSA variable `vname`. */
export function xaAirW13bFlatOpsHasVarP(ops: unknown, vname: unknown): unknown {
  if ((ops === null)) {
    return null;
  } else if ((al_eq(xaAirVOpTag(head(ops)), sym("var")) && al_equal(xaAirVOpArg1(head(ops)), vname))) {
    return true;
  } else {
    return xaAirW13bFlatOpsHasVarP(tail(ops), vname);
  }
}

/** True when any operand (including `blk-ref` and `sw-arm` arg lists) in `ops` references SSA variable `vname`. */
export function xaAirW13bOpsHasVarP(ops: unknown, vname: unknown): unknown {
  if ((ops === null)) {
    return null;
  } else {
    const op = head(ops);
    const tag = xaAirVOpTag(op);
    if ((al_eq(tag, sym("var")) && al_equal(xaAirVOpArg1(op), vname))) {
      return true;
    } else if ((al_eq(tag, sym("blk-ref")) && al_truthy(xaAirW13bFlatOpsHasVarP(xaAirVOpArg2(op), vname)))) {
      return true;
    } else if ((al_eq(tag, sym("sw-arm")) &&
      al_eq(xaAirVOpTag(xaAirVOpArg2(op)), sym("blk-ref")) &&
      al_truthy(xaAirW13bFlatOpsHasVarP(xaAirVOpArg2(xaAirVOpArg2(op)), vname)))) {
      return true;
    } else {
      return xaAirW13bOpsHasVarP(tail(ops), vname);
    }
  }
}

/** True when entry parameter `p` carries a proven `(kind f64)` fact (so unboxing at callers never traps speculatively). */
export function xaAirW13bParamF64FactP(p: unknown): unknown {
  const kf = xaAirVGetFact(xaAirVParamFacts(p), "kind");
  return (pairp(kf) && al_equal(al_str(tail(kf)), "f64"));
}

/**
 * Select parameter indices of `fn` to promote from `"val"` to `"f64"` (up to `budget` new f64 params), returning
 * `(idx-map . total-f64)` where `idx-map` maps promoted param index -> param name.
 */
export function xaAirW13bPickF64Promos(params: unknown, idx: unknown, blks: unknown, nb: unknown, budget: unknown, acc: unknown, cnt: unknown): unknown {
  if (((params === null) || (budget <= 0n))) {
    return cons(acc, cnt);
  } else {
    const p = head(params);
    const pnm = xaAirVParamName(p);
    const pty = al_str(xaAirVParamType(p));
    if ((al_equal(pty, "val") &&
      al_truthy(xaAirW13bParamF64FactP(p)) &&
      al_truthy(xaAirW13bParamOnlyUnboxP(blks, 0n, nb, pnm, null)))) {
      return xaAirW13bPickF64Promos(tail(params), al_wrap((idx + 1n)), blks, nb, al_wrap((budget - 1n)), mapPut(acc, idx, pnm), al_wrap((cnt + 1n)));
    } else {
      return xaAirW13bPickF64Promos(tail(params), al_wrap((idx + 1n)), blks, nb, budget, acc, cnt);
    }
  }
}

/** Count GPR (`val`/`i64`) and FP (`f64`) return lanes of `rreps`, returning `(ok ng nf)`. */
export function xaAirW13bRetCounts(rreps: unknown, ng: unknown, nf: unknown): unknown {
  if ((rreps === null)) {
    return [true, ng, nf];
  } else {
    const r = al_str(head(rreps));
    if ((al_equal(r, "val") || al_equal(r, "i64"))) {
      return xaAirW13bRetCounts(tail(rreps), al_wrap((ng + 1n)), nf);
    } else if (al_equal(r, "f64")) {
      return xaAirW13bRetCounts(tail(rreps), ng, al_wrap((nf + 1n)));
    } else {
      return [null, 0n, 0n];
    }
  }
}

/** True when string `nm` ends with suffix `sfx`. */
export function xaAirW13bEndsWithP(nm: unknown, sfx: unknown): unknown {
  return (
    stringp(nm)
      ? ((al_len(nm) >= al_len(sfx)) ? stringEqAt(nm, al_wrap((al_len(nm) - al_len(sfx))), sfx) : null)
      : null
  );
}

/**
 * Closed-world worker kind of `fn`: accepts internal `"closed-world"` workers (set ONLY by `xa-air-w13b-cw-sigs` /
 * `xa-air-l-dual-sigs-opts`) and module-internal IPA clones (`ipa-owner`), classifying `'rmv6`/`'rmv`/`'cwv2`/`'dual`/`'ipa`.
 */
export function xaAirW13bWorkerKind(fn: unknown): unknown {
  const attrs = xaAirFnAttrs(fn);
  const ioa = xaAirVGetAttr(attrs, "ipa-owner");
  const io = ((pairp(ioa) && stringp(tail(ioa))) ? tail(ioa) : null);
  if (al_truthy(xaAirVHasAttrP(attrs, "closed-world"))) {
    const nm = xaAirFnName(fn);
    if (al_truthy(xaAirW13bEndsWithP(nm, "_rmv6"))) {
      return sym("rmv6");
    } else if (al_truthy(xaAirW13bEndsWithP(nm, "_rmv"))) {
      return sym("rmv");
    } else if (al_truthy(xaAirW13bEndsWithP(nm, "_cwv2"))) {
      return sym("cwv2");
    } else if (al_truthy(xaAirW13bEndsWithP(nm, "_f64"))) {
      return sym("dual");
    } else {
      return sym("rmv");
    }
  } else if (stringp(io)) {
    if (al_truthy(xaAirW13bEndsWithP(io, "_rmv6"))) {
      return sym("rmv6");
    } else if (al_truthy(xaAirW13bEndsWithP(io, "_rmv"))) {
      return sym("rmv");
    } else {
      return sym("ipa");
    }
  } else {
    return null;
  }
}

/** True when fact list `facts` contains a `(fix)` or fixnum-range `(range lo hi)` proof. */
export function xaAirW13bFactsFixP(facts: unknown): unknown {
  if ((!pairp(facts))) {
    return null;
  } else if ((pairp(head(facts)) &&
    (al_equal(al_str(head(head(facts))), "fix") ||
      (al_equal(al_str(head(head(facts))), "range") &&
        pairp(tail(head(facts))) &&
        pairp(tail(tail(head(facts)))) &&
        numberp(nth(1n, head(facts))) &&
        numberp(nth(2n, head(facts))) &&
        (nth(1n, head(facts)) >= -1152921504606846976n) &&
        (nth(2n, head(facts)) <= 1152921504606846975n))))) {
    return true;
  } else {
    return xaAirW13bFactsFixP(tail(facts));
  }
}

/** True when AIR op `op` produces a proven fixed-width `i64` representation. */
export function xaAirW13bI64OpP(op: unknown): unknown {
  return al_or(
    ((al_len(op) >= 2n) ? stringEqAt(op, 0n, "l.") : null),
    () => (al_equal(op, "h.fix.unbox") || al_equal(op, "h.i64.unbox"))
  );
}

/** Collect proven `i64` SSA variable names across function `fn` (typed `i64` params, `fix`/`range` facts, or `l.*` ops). */
export function xaAirW13bProvenI64Set(fn: unknown): unknown {
  const m0 = xaAirW13bProvenI64Params(xaAirFnParams(fn), new Map());
  const blks = xaAirFnBlocks(fn);
  return xaAirW13bProvenI64Blks(blks, 0n, al_len(blks), m0);
}

/** Seed proven `i64` set from typed `i64` function parameters. */
export function xaAirW13bProvenI64Params(ps: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return acc;
  } else {
    const p = head(ps);
    const ty = al_str(xaAirVParamType(p));
    return xaAirW13bProvenI64Params(tail(ps), (al_equal(ty, "i64") ? mapPut(acc, xaAirVParamName(p), true) : acc));
  }
}

/** Scan blocks of `fn` to record proven `i64` SSA defs. */
export function xaAirW13bProvenI64Blks(blks: unknown, b: unknown, nb: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return acc;
  } else {
    const blk = al_vec_ref(blks, b);
    const acc1 = xaAirW13bProvenI64Params(xaAirBlkParams(blk), acc);
    const insts = xaAirBlkInsts(blk);
    return xaAirW13bProvenI64Blks(blks, al_wrap((b + 1n)), nb, xaAirW13bProvenI64Insts(insts, 0n, al_len(insts), acc1));
  }
}

/** Scan one block's instructions for proven `i64` defs (`fix`/`range` fact or fixed-width `l.*` op). */
export function xaAirW13bProvenI64Insts(insts: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const dsts = xaAirInstDsts(ins);
    const ok = al_or(xaAirW13bI64OpP(op), () => xaAirW13bFactsFixP(xaAirInstFacts(ins)));
    return xaAirW13bProvenI64Insts(insts, al_wrap((i + 1n)), n, (
      (al_truthy(ok) && pairp(dsts) && al_equal(al_str(xaAirVDstType(head(dsts))), "i64"))
        ? mapPut(acc, xaAirVDstName(head(dsts)), true)
        : acc
    ));
  }
}

/** True when every `ret` in `fn` has proven representations for all `"i64"` lanes (Section 6.1). */
export function xaAirW13bRetLanesProvenP(fn: unknown, rreps: unknown): unknown {
  const pi64 = xaAirW13bProvenI64Set(fn);
  const blks = xaAirFnBlocks(fn);
  return xaAirW13bRetBlksProvenP(blks, 0n, al_len(blks), rreps, pi64);
}

/** Check every `ret` terminator in `blks` against `rreps` and proven-`i64` set `pi64`. */
export function xaAirW13bRetBlksProvenP(blks: unknown, b: unknown, nb: unknown, rreps: unknown, pi64: unknown): unknown {
  if ((b >= nb)) {
    return true;
  } else {
    const tm = xaAirBlkTerm(al_vec_ref(blks, b));
    const top = al_str(xaAirTermOp(tm));
    if ((al_equal(top, "ret") && (!(al_truthy(xaAirW13bRetOpsProvenP(xaAirTermArgs(tm), rreps, pi64)))))) {
      return null;
    } else {
      return xaAirW13bRetBlksProvenP(blks, al_wrap((b + 1n)), nb, rreps, pi64);
    }
  }
}

/** Check that each `"i64"` operand in `ops` is an integer immediate or in `pi64`. */
export function xaAirW13bRetOpsProvenP(ops: unknown, rreps: unknown, pi64: unknown): unknown {
  if (((ops === null) && (rreps === null))) {
    return true;
  } else if (((ops === null) || (rreps === null))) {
    return null;
  } else if (al_equal(al_str(head(rreps)), "i64")) {
    const op = head(ops);
    const tag = xaAirVOpTag(op);
    if ((al_eq(tag, sym("imm-i")) || (al_eq(tag, sym("var")) && pi64.has(xaAirVOpArg1(op))))) {
      return xaAirW13bRetOpsProvenP(tail(ops), tail(rreps), pi64);
    } else {
      return null;
    }
  } else {
    return xaAirW13bRetOpsProvenP(tail(ops), tail(rreps), pi64);
  }
}

/**
 * Build initial `v2-set` (`nm -> promo-idx-map` or `t`) and `rmv-set` (`nm -> rreps`) across `funcs`.
 * Strictly enforces Section 6.1: only closed-world `def-` workers (`_rmv`, `_rmv6`, `_cwv2`) and dual-entry `_f64`
 * workers (for `raw-f64-v2` only) are eligible; `closed` is required for `nf64 > 8`; `i64` lanes require proof;
 * `fp-lim` is target-aware via `xa-be-x64-raw-mv-fp-limit`.
 */
export function xaAirW13bClassifyFns(funcs: unknown, esc: unknown, nstail: unknown, badMv: unknown, v2m: unknown, rmvm: unknown): unknown {
  if ((funcs === null)) {
    return cons(v2m, rmvm);
  } else {
    const fn = head(funcs);
    const nm = xaAirFnName(fn);
    const wk = xaAirW13bWorkerKind(fn);
    const params = xaAirFnParams(fn);
    const preps = reverse(xaAirIntParamTypes(params, null));
    const rreps = xaAirFnRets(fn);
    const nf64 = xaAirLDualCountF64(preps, 0n);
    const noSimd = al_bool((!al_truthy(xaAirIntHasSimdP(preps))));
    const closed = (al_bool((!(wk === null))) && al_bool((!esc.has(nm))));
    const win64P = al_eq(wk, sym("rmv6"));
    const v2Entry = (((!al_truthy(closed)) || al_truthy(win64P) || (!al_truthy(noSimd))) ? null : ((nf64 > 8n) ? true : (((nf64 === 8n) && (!(al_eq(wk, sym("ipa"))))) ? (() => {
      const blks = xaAirFnBlocks(fn);
      const cap = (nstail.has(nm) ? 15n : 32n);
      const pr = xaAirW13bPickF64Promos(params, 0n, blks, al_len(blks), al_wrap((cap - 8n)), new Map(), 0n);
      if ((tail(pr) > 0n)) {
        return head(pr);
      } else {
        return null;
      }
    })() : null)));
    const rc = xaAirW13bRetCounts(rreps, 0n, 0n);
    const k = xaListLen(rreps);
    const fpLim = xaBeX64RawMvFpLimit(win64P);
    const rmvOk = (
      al_truthy(closed)
        ? (
          (al_eq(wk, sym("rmv")) || al_eq(wk, sym("rmv6")))
            ? (
              (!badMv.has(nm))
                ? (
                  (k >= 2n)
                    ? (
                      (k <= 8n)
                        ? (
                          al_truthy(nth(0n, rc))
                            ? (
                              (nth(1n, rc) <= 4n)
                                ? ((nth(2n, rc) <= fpLim) ? xaAirW13bRetLanesProvenP(fn, rreps) : null)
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
    return xaAirW13bClassifyFns(tail(funcs), esc, nstail, badMv, ((v2Entry === null) ? v2m : mapPut(v2m, nm, v2Entry)), (al_truthy(rmvOk) ? mapPut(rmvm, nm, rreps) : rmvm));
  }
}

/**
 * Greatest fixpoint for `raw-mv` tail-edge consistency: demote any function whose tail callee or tail caller is not
 * `raw-mv` with the exact same return rep vector.
 */
export function xaAirW13bRmvFix(rmvm: unknown, tedges: unknown, fuel: unknown): unknown {
  if (((fuel <= 0n) || (al_len(rmvm) === 0n))) {
    return rmvm;
  } else {
    const r = xaAirW13bRmvPass(mapKeys(tedges), rmvm, tedges, rmvm, null);
    if (al_truthy(tail(r))) {
      return xaAirW13bRmvFix(head(r), tedges, al_wrap((fuel - 1n)));
    } else {
      return head(r);
    }
  }
}

/** One pass of xa-air-w13b-rmv-fix over tail-edge callers `ks`. */
export function xaAirW13bRmvPass(ks: unknown, rmv0: unknown, tedges: unknown, rmvm: unknown, chg: unknown): unknown {
  if ((ks === null)) {
    return cons(rmvm, chg);
  } else {
    const caller = head(ks);
    const callees = (tedges.get(caller) ?? null);
    const r = xaAirW13bRmvCheckEdges(caller, callees, rmvm, chg);
    return xaAirW13bRmvPass(tail(ks), rmv0, tedges, head(r), tail(r));
  }
}

/** Check all tailcall callees of `caller` against `rmvm`, demoting mismatched caller or callee. */
export function xaAirW13bRmvCheckEdges(caller: unknown, callees: unknown, rmvm: unknown, chg: unknown): unknown {
  if ((callees === null)) {
    return cons(rmvm, chg);
  } else {
    const callee = head(callees);
    const cIn = al_bool(rmvm.has(caller));
    const gIn = (stringp(callee) && al_bool(rmvm.has(callee)));
    const matchP = (
      al_truthy(cIn)
        ? (al_truthy(gIn) ? al_equal((rmvm.get(caller) ?? null), (rmvm.get(callee) ?? null)) : null)
        : null
    );
    if (((!al_truthy(cIn)) && (!al_truthy(gIn)))) {
      return xaAirW13bRmvCheckEdges(caller, tail(callees), rmvm, chg);
    } else if (al_truthy(matchP)) {
      return xaAirW13bRmvCheckEdges(caller, tail(callees), rmvm, chg);
    } else {
      const m1 = (al_truthy(cIn) ? mapDel(rmvm, caller) : rmvm);
      const m2 = (al_truthy(gIn) ? mapDel(m1, callee) : m1);
      return xaAirW13bRmvCheckEdges(caller, tail(callees), m2, true);
    }
  }
}

/** Replace promoted `"val"` param types with `"f64"` in param list `params` according to index map `pm`. */
export function xaAirW13bRewriteParams(params: unknown, idx: unknown, pm: unknown, acc: unknown): unknown {
  if ((params === null)) {
    return reverse(acc);
  } else {
    const p = head(params);
    return xaAirW13bRewriteParams(tail(params), al_wrap((idx + 1n)), pm, cons((pm.has(idx) ? [xaAirVParamName(p), "f64"] : p), acc));
  }
}

/** Substitute SSA var names in a flat operand list `ops` using string map `sub`. */
export function xaAirW13bSubstFlatOps(ops: unknown, sub: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return reverse(acc);
  } else {
    const op = head(ops);
    return xaAirW13bSubstFlatOps(tail(ops), sub, cons(
      (
        (al_eq(xaAirVOpTag(op), sym("var")) && sub.has(xaAirVOpArg1(op)))
          ? [sym("var"), (sub.get(xaAirVOpArg1(op)) ?? null)]
          : op
      ),
      acc
    ));
  }
}

/** Substitute SSA var names in operand list `ops` (including `blk-ref` and `sw-arm` arg lists) using string map `sub`. */
export function xaAirW13bSubstOps(ops: unknown, sub: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return reverse(acc);
  } else {
    const op = head(ops);
    const tag = xaAirVOpTag(op);
    if ((al_eq(tag, sym("var")) && sub.has(xaAirVOpArg1(op)))) {
      return xaAirW13bSubstOps(tail(ops), sub, cons([sym("var"), (sub.get(xaAirVOpArg1(op)) ?? null)], acc));
    } else if (al_eq(tag, sym("blk-ref"))) {
      return xaAirW13bSubstOps(tail(ops), sub, cons([sym("blk-ref"), xaAirVOpArg1(op), xaAirW13bSubstFlatOps(xaAirVOpArg2(op), sub, null)], acc));
    } else if ((al_eq(tag, sym("sw-arm")) && al_eq(xaAirVOpTag(xaAirVOpArg2(op)), sym("blk-ref")))) {
      const br = xaAirVOpArg2(op);
      return xaAirW13bSubstOps(tail(ops), sub, cons(
        [
          sym("sw-arm"),
          xaAirVOpArg1(op),
          [sym("blk-ref"), xaAirVOpArg1(br), xaAirW13bSubstFlatOps(xaAirVOpArg2(br), sub, null)]
        ],
        acc
      ));
    } else {
      return xaAirW13bSubstOps(tail(ops), sub, cons(op, acc));
    }
  }
}

/** Build a name set of promoted parameters from index map `pm` (`idx -> pnm`). */
export function xaAirW13bPromoNameSet(ks: unknown, pm: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    return xaAirW13bPromoNameSet(tail(ks), pm, mapPut(acc, (pm.get(head(ks)) ?? null), true));
  }
}

/** Collect `unbox-dst -> param-name` substitution map for promoted parameters in `blks`. */
export function xaAirW13bCollectUnboxSub(blks: unknown, b: unknown, nb: unknown, pset: unknown, sub: unknown): unknown {
  if ((b >= nb)) {
    return sub;
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blks, b));
    return xaAirW13bCollectUnboxSub(blks, al_wrap((b + 1n)), nb, pset, xaAirW13bCollectUnboxInsts(insts, 0n, al_len(insts), pset, sub));
  }
}

/** Helper for xa-air-w13b-collect-unbox-sub over one block's instructions. */
export function xaAirW13bCollectUnboxInsts(insts: unknown, i: unknown, n: unknown, pset: unknown, sub: unknown): unknown {
  if ((i >= n)) {
    return sub;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    const dsts = xaAirInstDsts(ins);
    if ((al_equal(op, "h.f64.unbox") &&
      (xaListLen(args) === 1n) &&
      pairp(dsts) &&
      al_eq(xaAirVOpTag(head(args)), sym("var")) &&
      pset.has(xaAirVOpArg1(head(args))))) {
      return xaAirW13bCollectUnboxInsts(insts, al_wrap((i + 1n)), n, pset, mapPut(sub, xaAirVDstName(head(dsts)), xaAirVOpArg1(head(args))));
    } else {
      return xaAirW13bCollectUnboxInsts(insts, al_wrap((i + 1n)), n, pset, sub);
    }
  }
}

/** Update or add an attribute `(k v)` in attribute list `attrs`. */
export function xaAirW13bPutAttr(attrs: unknown, k: unknown, v: unknown, acc: unknown): unknown {
  if ((attrs === null)) {
    return reverse(cons([k, v], acc));
  } else if ((pairp(head(attrs)) && al_equal(al_str(head(head(attrs))), k))) {
    return xaAppendFast(reverse(acc), cons([k, v], tail(attrs)));
  } else {
    return xaAirW13bPutAttr(tail(attrs), k, v, cons(head(attrs), acc));
  }
}

/** Drop any attribute `(k ...)` from attribute list `attrs`. */
export function xaAirW13bDropAttr(attrs: unknown, k: unknown, acc: unknown): unknown {
  if ((attrs === null)) {
    return reverse(acc);
  } else if ((pairp(head(attrs)) && al_equal(al_str(head(head(attrs))), k))) {
    return xaAirW13bDropAttr(tail(attrs), k, acc);
  } else {
    return xaAirW13bDropAttr(tail(attrs), k, cons(head(attrs), acc));
  }
}

/** Drop bare symbol/string flag `flag` from function attributes `attrs`. */
export function xaAirW13bDropFlag(attrs: unknown, flag: unknown, acc: unknown): unknown {
  if ((attrs === null)) {
    return reverse(acc);
  } else if (((!pairp(head(attrs))) && al_equal(al_str(head(attrs)), flag))) {
    return xaAirW13bDropFlag(tail(attrs), flag, acc);
  } else {
    return xaAirW13bDropFlag(tail(attrs), flag, cons(head(attrs), acc));
  }
}

/** True when any function in `funcs` already carries `raw-f64-v2` or `raw-mv` (so a demotion round must strip stale tags). */
export function xaAirW13bAnyTaggedP(funcs: unknown): unknown {
  if ((funcs === null)) {
    return null;
  } else if (al_truthy((() => {
    const attrs = xaAirFnAttrs(head(funcs));
    return al_or(xaAirVHasAttrP(attrs, "raw-f64-v2"), () => xaAirVHasAttrP(attrs, "raw-mv"));
  })())) {
    return true;
  } else {
    return xaAirW13bAnyTaggedP(tail(funcs));
  }
}

/** Add bare symbol/string flag `flag` to function attributes `attrs` if not already present. */
export function xaAirW13bAddFlag(attrs: unknown, flag: unknown): unknown {
  if (al_truthy(xaAirVHasAttrP(attrs, flag))) {
    return attrs;
  } else {
    return cons(flag, attrs);
  }
}

/** Verify call-vs-callee `(attr abi ...)` consistency across an AIR-L module `lmod`, returning nil or an error string. */
export function xaAirW13bVerifyAbiMod(lmod: unknown): unknown {
  if ((!(pairp(lmod) && al_eq(head(lmod), sym("air-mod"))))) {
    return null;
  } else {
    const fns = xaAirModFuncs(lmod);
    const fm = xaAirSroaFnMap(fns, new Map());
    return xaAirW13bVerifyAbiFns(fns, fm);
  }
}

/** Check every function in `fns` for call-vs-callee `(attr abi ...)` agreement against `fm`. */
export function xaAirW13bVerifyAbiFns(fns: unknown, fm: unknown): unknown {
  if ((fns === null)) {
    return null;
  } else {
    const fn = head(fns);
    const blks0 = xaAirFnBlocks(fn);
    const blks = (vecp(blks0) ? blks0 : (pairp(blks0) ? xaAirListToVec(blks0) : []));
    const err = xaAirW13bVerifyAbiBlks(blks, 0n, al_len(blks), fm);
    if ((!(err === null))) {
      return err;
    } else {
      return xaAirW13bVerifyAbiFns(tail(fns), fm);
    }
  }
}

/** Check all blocks of one function for `(attr abi ...)` agreement. */
export function xaAirW13bVerifyAbiBlks(blks: unknown, b: unknown, nb: unknown, fm: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const blk = al_vec_ref(blks, b);
    const insts0 = xaAirBlkInsts(blk);
    const insts = (vecp(insts0) ? insts0 : (pairp(insts0) ? xaAirListToVec(insts0) : []));
    const e1 = xaAirW13bVerifyAbiInsts(insts, 0n, al_len(insts), fm);
    if ((!(e1 === null))) {
      return e1;
    } else {
      const tm = xaAirBlkTerm(blk);
      const top = ((!(tm === null)) ? al_str(xaAirTermOp(tm)) : "");
      const e2 = (
        (al_equal(top, "tailcall") || al_equal(top, "tailcall.u"))
          ? xaAirW13bVerifyAbiSite(tm, xaAirTermArgs(tm), null, fm)
          : null
      );
      if ((!(e2 === null))) {
        return e2;
      } else {
        return xaAirW13bVerifyAbiBlks(blks, al_wrap((b + 1n)), nb, fm);
      }
    }
  }
}

/** Check all instructions of one block for `(attr abi ...)` agreement. */
export function xaAirW13bVerifyAbiInsts(insts: unknown, i: unknown, n: unknown, fm: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const e = (
      (al_equal(op, "call") || al_equal(op, "call.u"))
        ? xaAirW13bVerifyAbiSite(ins, xaAirInstArgs(ins), xaAirInstDsts(ins), fm)
        : null
    );
    if ((!(e === null))) {
      return e;
    } else {
      return xaAirW13bVerifyAbiInsts(insts, al_wrap((i + 1n)), n, fm);
    }
  }
}

/** True when string/symbol rep lists `a` and `b` have identical lengths and element names. */
export function xaAirW13bRepsEqP(a: unknown, b: unknown): unknown {
  if (((a === null) && (b === null))) {
    return true;
  } else if (((a === null) || (b === null))) {
    return null;
  } else if (al_equal(al_str(head(a)), al_str(head(b)))) {
    return xaAirW13bRepsEqP(tail(a), tail(b));
  } else {
    return null;
  }
}

/** Verify one call or tailcall site `site` against its in-module callee's header in `fm`. */
export function xaAirW13bVerifyAbiSite(site: unknown, args: unknown, dsts: unknown, fm: unknown): unknown {
  if ((!(pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("imm-sym"))))) {
    return null;
  } else {
    const cname = al_str(xaAirVOpArg1(head(args)));
    if ((!fm.has(cname))) {
      return null;
    } else {
      const callee = (fm.get(cname) ?? null);
      const fconv = xaAirIntFnConv(xaAirFnAttrs(callee));
      const needP = al_bool((!(al_eq(fconv, sym("legacy")))));
      const abi = xaAirIntAbiAttr(site);
      if ((al_truthy(needP) && (abi === null))) {
        return ("missing (abi ...) clause on call to " + cname);
      } else if (((!al_truthy(needP)) && (!(abi === null)))) {
        return ("unexpected (abi ...) clause on call to legacy callee " + cname);
      } else if ((abi === null)) {
        return null;
      } else if ((!(pairp(abi) &&
        pairp(tail(abi)) &&
        pairp(tail(tail(abi))) &&
        (tail(tail(tail(abi))) === null) &&
        pairp(nth(1n, abi)) &&
        al_eq(head(nth(1n, abi)), sym("params")) &&
        pairp(nth(2n, abi)) &&
        al_eq(head(nth(2n, abi)), sym("rets"))))) {
        return ("malformed (abi ...) clause on call to " + cname);
      } else {
        const cV2 = xaAirIntConvHasP(nth(0n, abi), "raw-f64-v2");
        const cRmv = xaAirIntConvHasP(nth(0n, abi), "raw-mv");
        const fV2 = xaAirIntConvHasP(fconv, "raw-f64-v2");
        const fRmv = xaAirIntConvHasP(fconv, "raw-mv");
        const cpreps = reverse(xaAirIntParamTypes(xaAirFnParams(callee), null));
        const crreps = xaAirFnRets(callee);
        if (((!(al_eq(cV2, fV2))) || (!(al_eq(cRmv, fRmv))))) {
          return ("CONVS mismatch on call to " + cname);
        } else if ((!(al_truthy(xaAirW13bRepsEqP(tail(nth(1n, abi)), cpreps))))) {
          return ("(abi ...) param reps mismatch on call to " + cname);
        } else if ((!(al_truthy(xaAirW13bRepsEqP(tail(nth(2n, abi)), crreps))))) {
          return ("(abi ...) ret reps mismatch on call to " + cname);
        } else if ((al_truthy(fRmv) && (!(dsts === null)) && (!(al_truthy(xaAirW13bDstsMatchP(dsts, crreps)))))) {
          return ("raw-mv destination reps mismatch on call to " + cname);
        } else {
          return null;
        }
      }
    }
  }
}

/** Allocate a fresh `__w13b_u_<n>` SSA name absent from `vt`, returning `(name . next-uid)`. */
export function xaAirW13bFreshUnbox(vt: unknown, uid: unknown): unknown {
  const nm = ("__w13b_u_" + al_str(uid));
  if (((!(vt === null)) && vt.has(nm))) {
    return xaAirW13bFreshUnbox(vt, al_wrap((uid + 1n)));
  } else {
    return cons(nm, al_wrap((uid + 1n)));
  }
}

/**
 * Unbox promoted call arguments `cargs` at positions in index map `pm`, returning `(pre-insts-rev new-cargs next-uid)`.
 * Variables in `pset` were promoted to `"f64"` in this pass and are already unboxed even though `vt` predates promotion.
 */
export function xaAirW13bUnboxCallArgs(cargs: unknown, idx: unknown, pm: unknown, pset: unknown, vt: unknown, uid: unknown, pre: unknown, acc: unknown): unknown {
  if ((cargs === null)) {
    return [pre, reverse(acc), uid];
  } else {
    const arg = head(cargs);
    if ((!pm.has(idx))) {
      return xaAirW13bUnboxCallArgs(tail(cargs), al_wrap((idx + 1n)), pm, pset, vt, uid, pre, cons(arg, acc));
    } else {
      const alreadyF64 = (
        al_equal(al_str(xaAirVOpType(arg, vt)), "f64") ||
        (al_eq(xaAirVOpTag(arg), sym("var")) && al_bool(pset.has(xaAirVOpArg1(arg))))
      );
      if (al_truthy(alreadyF64)) {
        return xaAirW13bUnboxCallArgs(tail(cargs), al_wrap((idx + 1n)), pm, pset, vt, uid, pre, cons(arg, acc));
      } else {
        const fr = xaAirW13bFreshUnbox(vt, uid);
        const unm = head(fr);
        const uins = xaAirMkInst([[unm, "f64"]], "h.f64.unbox", [arg], null, null, null);
        return xaAirW13bUnboxCallArgs(tail(cargs), al_wrap((idx + 1n)), pm, pset, vt, tail(fr), cons(uins, pre), cons([sym("var"), unm], acc));
      }
    }
  }
}

/**
 * Rewrite one block's instructions: drop promoted-param unboxes, substitute `sub`, unbox promoted call args, and
 * attach (or clear stale) `(attr abi ...)` on direct calls targeting `abi-m` callees.
 */
export function xaAirW13bRwInsts(insts: unknown, i: unknown, n: unknown, pset: unknown, sub: unknown, promoM: unknown, abiM: unknown, vt: unknown, uid: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return cons(xaAirListToVec(reverse(acc)), uid);
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const args0 = xaAirInstArgs(ins);
    const dsts = xaAirInstDsts(ins);
    if ((al_equal(op, "h.f64.unbox") &&
      (xaListLen(args0) === 1n) &&
      al_eq(xaAirVOpTag(head(args0)), sym("var")) &&
      pset.has(xaAirVOpArg1(head(args0))))) {
      return xaAirW13bRwInsts(insts, al_wrap((i + 1n)), n, pset, sub, promoM, abiM, vt, uid, acc);
    } else {
      const args1 = ((al_len(sub) === 0n) ? args0 : xaAirW13bSubstOps(args0, sub, null));
      const isCall = (al_equal(op, "call") || al_equal(op, "call.u"));
      const cname = (
        (al_truthy(isCall) && pairp(args1) && al_eq(xaAirVOpTag(head(args1)), sym("imm-sym")))
          ? al_str(xaAirVOpArg1(head(args1)))
          : null
      );
      const pm = ((cname === null) ? null : xaAirW13bMget(promoM, cname));
      const abiv = ((cname === null) ? null : xaAirW13bMget(abiM, cname));
      const ur = (
        ((!(pm === null)) && (!(al_eq(pm, true))))
          ? xaAirW13bUnboxCallArgs(tail(args1), 0n, pm, pset, vt, uid, null, null)
          : [null, (pairp(args1) ? tail(args1) : null), uid]
      );
      const args2 = (((!(pm === null)) && (!(al_eq(pm, true)))) ? cons(head(args1), nth(1n, ur)) : args1);
      const attrs0 = xaAirInstAttrs(ins);
      const attrs1 = ((!(abiv === null)) ? xaAirW13bPutAttr(attrs0, "abi", abiv, null) : ((al_truthy(isCall) && (!(xaAirVGetAttr(attrs0, "abi") === null))) ? xaAirW13bDropAttr(attrs0, "abi", null) : attrs0));
      const nins = xaAirMkInst(dsts, xaAirInstOp(ins), args2, xaAirInstFacts(ins), xaAirInstSrc(ins), attrs1);
      const acc1 = ((nth(0n, ur) === null) ? acc : xaAppendFast(nth(0n, ur), acc));
      return xaAirW13bRwInsts(insts, al_wrap((i + 1n)), n, pset, sub, promoM, abiM, vt, nth(2n, ur), cons(nins, acc1));
    }
  }
}

/** Convert vector `v` from index `i` to `n` into a list. */
export function xaAirW13bVecToList(v: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    return xaAirW13bVecToList(v, al_wrap((i + 1n)), n, cons(al_vec_ref(v, i), acc));
  }
}

/** Rewrite all blocks of function `fn` for W13-B promotion and `(attr abi ...)` call tagging. */
export function xaAirW13bRwBlks(blks: unknown, b: unknown, nb: unknown, pset: unknown, sub: unknown, pmSelf: unknown, promoM: unknown, abiM: unknown, vt: unknown, uid: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const blk = al_vec_ref(blks, b);
    const insts = xaAirBlkInsts(blk);
    const bparams = (
      ((b === 0n) && (!(pmSelf === null)) && (!(al_eq(pmSelf, true))))
        ? xaAirW13bRewriteParams(xaAirBlkParams(blk), 0n, pmSelf, null)
        : xaAirBlkParams(blk)
    );
    const ir = xaAirW13bRwInsts(insts, 0n, al_len(insts), pset, sub, promoM, abiM, vt, uid, null);
    const tm = xaAirBlkTerm(blk);
    const top = al_str(xaAirTermOp(tm));
    const targs0 = xaAirTermArgs(tm);
    const targs1 = ((al_len(sub) === 0n) ? targs0 : xaAirW13bSubstOps(targs0, sub, null));
    const isTc = (al_equal(top, "tailcall") || al_equal(top, "tailcall.u"));
    const cname = (
      (al_truthy(isTc) && pairp(targs1) && al_eq(xaAirVOpTag(head(targs1)), sym("imm-sym")))
        ? al_str(xaAirVOpArg1(head(targs1)))
        : null
    );
    const pm = ((cname === null) ? null : xaAirW13bMget(promoM, cname));
    const abiv = ((cname === null) ? null : xaAirW13bMget(abiM, cname));
    const ur = (
      ((!(pm === null)) && (!(al_eq(pm, true))))
        ? xaAirW13bUnboxCallArgs(tail(targs1), 0n, pm, pset, vt, tail(ir), null, null)
        : [null, (pairp(targs1) ? tail(targs1) : null), tail(ir)]
    );
    const targs2 = (((!(pm === null)) && (!(al_eq(pm, true)))) ? cons(head(targs1), nth(1n, ur)) : targs1);
    const tattrs0 = xaAirTermAttrs(tm);
    const tattrs1 = ((!(abiv === null)) ? xaAirW13bPutAttr(tattrs0, "abi", abiv, null) : ((al_truthy(isTc) && (!(xaAirVGetAttr(tattrs0, "abi") === null))) ? xaAirW13bDropAttr(tattrs0, "abi", null) : tattrs0));
    const ntm = xaAirMkTerm(xaAirTermOp(tm), targs2, xaAirTermSrc(tm), tattrs1);
    const ninsts = (
      (nth(0n, ur) === null)
        ? head(ir)
        : xaAirListToVec(xaAppendFast(xaAirW13bVecToList(head(ir), 0n, al_len(head(ir)), null), reverse(nth(0n, ur))))
    );
    const nblk = xaAirMkBlk(xaAirBlkId(blk), xaAirBlkName(blk), bparams, ninsts, ntm, xaAirBlkAttrs(blk));
    return xaAirW13bRwBlks(blks, al_wrap((b + 1n)), nb, pset, sub, pmSelf, promoM, abiM, vt, nth(2n, ur), cons(nblk, acc));
  }
}

/** Build `abi-m` (`callee-name -> (convs (params ...) (rets ...))`) from finalized `v2m` and `rmvm`. */
export function xaAirW13bBuildAbiMap(funcs: unknown, v2m: unknown, rmvm: unknown, acc: unknown): unknown {
  if ((funcs === null)) {
    return acc;
  } else {
    const fn = head(funcs);
    const nm = xaAirFnName(fn);
    const v2e = xaAirW13bMget(v2m, nm);
    const rmve = xaAirW13bMget(rmvm, nm);
    if (((v2e === null) && (rmve === null))) {
      return xaAirW13bBuildAbiMap(tail(funcs), v2m, rmvm, acc);
    } else {
      const params = (
        ((!(v2e === null)) && (!(al_eq(v2e, true))))
          ? xaAirW13bRewriteParams(xaAirFnParams(fn), 0n, v2e, null)
          : xaAirFnParams(fn)
      );
      const preps = reverse(xaAirIntParamTypes(params, null));
      const rreps = xaAirFnRets(fn);
      const c0 = ((rmve === null) ? null : [sym("raw-mv")]);
      const convs = ((v2e === null) ? c0 : cons(sym("raw-f64-v2"), c0));
      const abiv = [convs, cons(sym("params"), preps), cons(sym("rets"), rreps)];
      return xaAirW13bBuildAbiMap(tail(funcs), v2m, rmvm, mapPut(acc, nm, abiv));
    }
  }
}

/** Rewrite every function in `funcs` with W13-B attributes, promoted f64 params, and call-site `(attr abi ...)` clauses. */
export function xaAirW13bRwFns(funcs: unknown, v2m: unknown, rmvm: unknown, abiM: unknown, acc: unknown): unknown {
  if ((funcs === null)) {
    return reverse(acc);
  } else {
    const fn = head(funcs);
    const nm = xaAirFnName(fn);
    const v2e = xaAirW13bMget(v2m, nm);
    const rmve = xaAirW13bMget(rmvm, nm);
    const blks = xaAirFnBlocks(fn);
    const pset = (
      ((!(v2e === null)) && (!(al_eq(v2e, true))))
        ? xaAirW13bPromoNameSet(mapKeys(v2e), v2e, new Map())
        : new Map()
    );
    const sub = (
      (al_len(pset) === 0n)
        ? new Map()
        : xaAirW13bCollectUnboxSub(blks, 0n, al_len(blks), pset, new Map())
    );
    const nblks = xaAirW13bRwBlks(blks, 0n, al_len(blks), pset, sub, v2e, v2m, abiM, xaAirFnValtbl(fn), 0n, null);
    const nparams = (
      ((!(v2e === null)) && (!(al_eq(v2e, true))))
        ? xaAirW13bRewriteParams(xaAirFnParams(fn), 0n, v2e, null)
        : xaAirFnParams(fn)
    );
    const a0 = xaAirFnAttrs(fn);
    const a1 = ((!(v2e === null)) ? xaAirW13bAddFlag(a0, "raw-f64-v2") : (al_truthy(xaAirVHasAttrP(a0, "raw-f64-v2")) ? xaAirW13bDropFlag(a0, "raw-f64-v2", null) : a0));
    const a2 = ((!(rmve === null)) ? xaAirW13bAddFlag(xaAirW13bAddFlag(a1, "closed-world"), "raw-mv") : (al_truthy(xaAirVHasAttrP(a1, "raw-mv")) ? xaAirW13bDropFlag(a1, "raw-mv", null) : a1));
    const fn1 = xaAirMkFn(
      nm,
      nparams,
      xaAirFnRets(fn),
      xaAirFnEffects(fn),
      xaAirFnCaps(fn),
      nblks,
      xaAirFnValtbl(fn),
      xaAirFnValord(fn),
      xaAirFnBlkidx(fn),
      a2
    );
    const fn2 = xaAirOptRebuildFn(fn1, nblks);
    return xaAirW13bRwFns(tail(funcs), v2m, rmvm, abiM, cons(fn2, acc));
  }
}

/**
 * Module-wide AIR-H W13-B promotion pass: promotes closed-world `>8 f64` (`raw-f64-v2`, Tier 1/Tier 2) and
 * direct-only multi-value (`raw-mv`) functions, and attaches `(attr abi ...)` to every direct call targeting them.
 */
export function xaAirW13bPromoteMod(funcs: unknown, dataKinds: unknown): unknown {
  if ((funcs === null)) {
    return funcs;
  } else {
    const fm = xaAirSroaFnMap(funcs, new Map());
    const sc = xaAirW13bScanMod(funcs, fm, [new Map(), new Map(), new Map(), new Map()]);
    const cl = xaAirW13bClassifyFns(funcs, nth(0n, sc), nth(1n, sc), nth(3n, sc), new Map(), new Map());
    const v2m = head(cl);
    const rmvm = xaAirW13bRmvFix(tail(cl), nth(2n, sc), al_wrap((al_len(tail(cl)) + 2n)));
    if (((al_len(v2m) === 0n) && (al_len(rmvm) === 0n) && (!al_truthy(xaAirW13bAnyTaggedP(funcs))))) {
      return funcs;
    } else {
      const abiM = xaAirW13bBuildAbiMap(funcs, v2m, rmvm, new Map());
      return xaAirW13bRwFns(funcs, v2m, rmvm, abiM, null);
    }
  }
}

/**
 * Audit one runtime AIR function `fn` for B3 cold-sink eligibility from its actual AIR-L body:
 * (1) returns `()` (noreturn error routine), (2) never stores any parameter (or alias) into heap memory via
 * `l.store` / `l.store.wb`, (3) never returns a parameter via `ret`.
 */
export function xaAirW13bAuditSinkFn(fn: unknown): unknown {
  if ((!(pairp(fn) && al_eq(head(fn), sym("air-fn")) && (xaAirFnRets(fn) === null)))) {
    return null;
  } else {
    const pnames = xaAirW13bParamNameSet(xaAirFnParams(fn), new Map());
    const blks = xaAirFnBlocks(fn);
    return xaAirW13bAuditSinkBlks(blks, 0n, al_len(blks), pnames);
  }
}

/** Collect parameter names of `params` into a map. */
export function xaAirW13bParamNameSet(params: unknown, acc: unknown): unknown {
  if ((params === null)) {
    return acc;
  } else {
    return xaAirW13bParamNameSet(tail(params), mapPut(acc, al_str(xaAirVParamName(head(params))), true));
  }
}

/** Check all blocks of a candidate B3 sink AIR function: no heap store of a param/alias, no non-empty `ret`. */
export function xaAirW13bAuditSinkBlks(blks: unknown, b: unknown, nb: unknown, pset: unknown): unknown {
  if ((b >= nb)) {
    return true;
  } else {
    const blk = al_vec_ref(blks, b);
    const insts = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    const top = al_str(xaAirTermOp(tm));
    if ((al_equal(top, "ret") && pairp(xaAirTermArgs(tm)))) {
      return null;
    } else if ((!(al_truthy(xaAirW13bAuditSinkInsts(insts, 0n, al_len(insts), pset))))) {
      return null;
    } else {
      return xaAirW13bAuditSinkBlks(blks, al_wrap((b + 1n)), nb, pset);
    }
  }
}

/** Check one block's instructions for heap stores of any variable in `pset` (propagating aliases). */
export function xaAirW13bAuditSinkInsts(insts: unknown, i: unknown, n: unknown, pset: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    const dsts = xaAirInstDsts(ins);
    const isStore = (al_equal(op, "l.store") || al_equal(op, "l.store.wb"));
    const valOp = (
      (al_truthy(isStore) && pairp(args) && pairp(tail(args)) && pairp(tail(tail(args))))
        ? nth(al_wrap((xaListLen(args) - 1n)), args)
        : null
    );
    const badStore = (
      al_bool((!(valOp === null))) &&
      (al_eq(xaAirVOpTag(valOp), sym("var")) && al_bool(pset.has(al_str(xaAirVOpArg1(valOp)))))
    );
    const isAlias = (
      (al_equal(op, "l.bitcast") || (al_equal(op, "l.val.bits") || al_equal(op, "h.refine"))) &&
      (
        pairp(args) &&
        (
          al_eq(xaAirVOpTag(head(args)), sym("var")) &&
          al_bool(pset.has(al_str(xaAirVOpArg1(head(args)))))
        )
      )
    );
    const pset1 = (
      (al_truthy(isAlias) && pairp(dsts))
        ? mapPut(pset, al_str(xaAirVDstName(head(dsts))), true)
        : pset
    );
    if (al_truthy(badStore)) {
      return null;
    } else {
      return xaAirW13bAuditSinkInsts(insts, al_wrap((i + 1n)), n, pset1);
    }
  }
}

/** Audit every routine in `sinks` against its real AIR-L body in `rt-fm`, returning list of failing names. */
export function xaAirW13bAuditSinkList(sinks: unknown, rtFm: unknown, errs: unknown): unknown {
  if ((sinks === null)) {
    return errs;
  } else {
    const s = head(sinks);
    const fn = (rtFm.has(s) ? (rtFm.get(s) ?? null) : null);
    return xaAirW13bAuditSinkList(tail(sinks), rtFm, (
      ((!(fn === null)) && al_truthy(xaAirW13bAuditSinkFn(fn)))
        ? errs
        : cons(("b3-sink-air-audit-failed:" + s), errs)
    ));
  }
}

/** SSA variable name of operand `o`, or nil. */
// local
function xaAirVsumVar(o: unknown): unknown {
  if ((pairp(o) && al_eq(xaAirVOpTag(o), sym("var")))) {
    return xaAirVOpArg1(o);
  } else {
    return null;
  }
}

/** Integer immediate value of operand `o` (non-f64), or nil. */
// local
function xaAirVsumImm(o: unknown): unknown {
  if ((pairp(o) &&
    al_eq(xaAirVOpTag(o), sym("imm-i")) &&
    numberp(xaAirVOpArg1(o)) &&
    (!f64p(xaAirVOpArg1(o))))) {
    return xaAirVOpArg1(o);
  } else {
    return null;
  }
}

/** `(var . imm)` for commutative `(l.and v k)` / `(l.and k v)` instruction `ins`, else nil. */
// local
function xaAirVsumAndVk(ins: unknown): unknown {
  if ((!(al_equal(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.and")))) {
    return null;
  } else {
    const as = xaAirInstArgs(ins);
    const v0 = ((xaListLen(as) === 2n) ? xaAirVsumVar(nth(0n, as)) : null);
    const v1 = ((xaListLen(as) === 2n) ? xaAirVsumVar(nth(1n, as)) : null);
    const k0 = ((xaListLen(as) === 2n) ? xaAirVsumImm(nth(0n, as)) : null);
    const k1 = ((xaListLen(as) === 2n) ? xaAirVsumImm(nth(1n, as)) : null);
    if (((!(v0 === null)) && (!(k1 === null)))) {
      return cons(v0, k1);
    } else if (((!(v1 === null)) && (!(k0 === null)))) {
      return cons(v1, k0);
    } else {
      return null;
    }
  }
}

/** Header subtag (`hdr & 248`) of a heap-object kind string, or -1 for tag-only/unknown kinds. */
// local
function xaAirLicmKindSubtag(k: unknown): unknown {
  if (al_equal(k, "f64-vec")) {
    return 56n;
  } else if (al_equal(k, "f32-vec")) {
    return 88n;
  } else if (al_equal(k, "i64-vec")) {
    return 136n;
  } else if (al_equal(k, "i32-vec")) {
    return 184n;
  } else if (al_equal(k, "u8-vec")) {
    return 248n;
  } else if (al_equal(k, "map")) {
    return 168n;
  } else if (al_equal(k, "strbuf")) {
    return 208n;
  } else {
    return -1n;
  }
}

/** True when `c` tests `(l.eq (l.and (l.val.bits vn) 7) want-tag)` (or subtag `(l.load i64 vn' -5) & 248 == want-sub`). */
// local
function xaAirLicmGuardProvesP(c: unknown, vn: unknown, wantTag: unknown, wantSub: unknown, blocks: unknown, valtbl: unknown): unknown {
  const site = (al_truthy(xaAirOptLicmVarP(c)) ? xaAirOptLicmSite(nth(1n, c), valtbl, blocks) : null);
  const ins = (pairp(site) ? nth(1n, site) : null);
  const as = (
    ((!(ins === null)) && al_equal(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.eq"))
      ? xaAirInstArgs(ins)
      : null
  );
  const want = ((wantSub >= 0n) ? wantSub : wantTag);
  const x = ((!(xaListLen(as) === 2n)) ? null : (al_equal(xaAirVsumImm(nth(1n, as)), want) ? nth(0n, as) : (al_equal(xaAirVsumImm(nth(0n, as)), want) ? nth(1n, as) : null)));
  const asite = (al_truthy(xaAirOptLicmVarP(x)) ? xaAirOptLicmSite(nth(1n, x), valtbl, blocks) : null);
  const ains = (pairp(asite) ? nth(1n, asite) : null);
  const avk = ((ains === null) ? null : xaAirVsumAndVk(ains));
  const ssite = (
    ((!(avk === null)) && al_equal(tail(avk), ((wantSub >= 0n) ? 248n : 7n)))
      ? xaAirOptLicmSite(head(avk), valtbl, blocks)
      : null
  );
  const sins = (pairp(ssite) ? nth(1n, ssite) : null);
  const sop = ((sins === null) ? "" : xaAirOptLicmOpstr(xaAirInstOp(sins)));
  const sas = ((sins === null) ? null : xaAirInstArgs(sins));
  if ((sins === null)) {
    return null;
  } else if ((wantSub < 0n)) {
    return (al_equal(sop, "l.val.bits") && al_equal(xaAirVsumVar(head(sas)), vn));
  } else if ((al_equal(sop, "l.load") &&
    (xaListLen(sas) === 3n) &&
    al_equal(xaAirVsumImm(nth(2n, sas)), -5n) &&
    (!(xaAirVsumVar(nth(1n, sas)) === null)))) {
    const lv = xaAirVsumVar(nth(1n, sas));
    const rs = (al_equal(lv, vn) ? null : xaAirOptLicmSite(lv, valtbl, blocks));
    const ri = (pairp(rs) ? nth(1n, rs) : null);
    return (
      al_equal(lv, vn) ||
      (
        al_bool((!(ri === null))) &&
        (
          al_equal(xaAirOptLicmOpstr(xaAirInstOp(ri)), "h.refine") &&
          al_equal(xaAirVsumVar(head(xaAirInstArgs(ri))), vn)
        )
      )
    );
  } else {
    return null;
  }
}

/** True when a strict dominator of block `b` proved tag/subtag fact `(want-tag, want-sub)` on `vn` along a sole-pred chain. */
// local
function xaAirLicmDomGuardP(vn: unknown, wantTag: bigint, wantSub: bigint, b: bigint, blocks: unknown, blkidx: unknown, predsM: unknown, idom: unknown, valtbl: unknown, n: bigint): unknown {
  const p = ((idom === null) ? null : (idom.get(b) ?? null));
  const tm = (((p === null) || (p === b) || (n <= 0n)) ? null : xaAirBlkTerm(al_vec_ref(blocks, p)));
  const as = ((tm === null) ? null : xaAirTermArgs(tm));
  if ((tm === null)) {
    return null;
  } else if ((al_equal(xaAirOptLicmOpstr(xaAirTermOp(tm)), "br") &&
    (xaListLen(as) === 3n) &&
    pairp(nth(1n, as)) &&
    al_eq(head(nth(1n, as)), sym("blk-ref")) &&
    al_equal((blkidx.get(nth(1n, nth(1n, as))) ?? null), b) &&
    (!(al_equal((blkidx.get(nth(1n, nth(2n, as))) ?? null), b))) &&
    al_equal((predsM.get(b) ?? null), [p]) &&
    al_truthy(xaAirLicmGuardProvesP(nth(0n, as), vn, wantTag, wantSub, blocks, valtbl)))) {
    return true;
  } else {
    return xaAirLicmDomGuardP(vn, wantTag, wantSub, p, blocks, blkidx, predsM, idom, valtbl, al_wrap((n - 1n)));
  }
}

/**
 * True when every fact in `need` is proven for preheader variable `vn` at `pre` by its own facts or a strict
 * dominating tag/subtag guard (never uses the header-parameter `pre-jump` shortcut).
 */
// local
function xaAirOptLicmFactsProvedAtPreP(need: unknown, vn: unknown, pre: unknown, blocks: unknown, blkidx: unknown, predsM: unknown, idom: unknown, valtbl: unknown): unknown {
  const have = xaAirOptLicmFactsOf(vn, valtbl);
  if (al_truthy(xaAirOptLicmFactsSubP(need, have))) {
    return true;
  } else if (((idom === null) || (!numberp(pre)))) {
    return null;
  } else {
    return xaAirLicmFactsDomAllP(need, have, vn, pre, blocks, blkidx, predsM, idom, valtbl);
  }
}

/** True when every fact in `need` holds for a loop-invariant header parameter's preheader value `vn` at `pre`. */
export function xaAirOptLicmFactsAtPreP(need: unknown, vn: unknown, pre: unknown, blocks: unknown, blkidx: unknown, predsM: unknown, idom: unknown, valtbl: unknown): unknown {
  if (al_truthy(xaAirOptLicmFactsProvedAtPreP(need, vn, pre, blocks, blkidx, predsM, idom, valtbl))) {
    return true;
  } else if (((!(idom === null)) &&
    numberp(pre) &&
    al_truthy(xaAirOptLicmPreJumpP(pre, blocks)) &&
    (!(al_truthy(xaAirOptLicmTagP(need, "len-of")))))) {
    return true;
  } else {
    return null;
  }
}

/** Check each fact of `need` against `have` or a strict dominating guard above `pre`. */
// local
function xaAirLicmFactsDomAllP(need: unknown, have: unknown, vn: unknown, pre: bigint, blocks: unknown, blkidx: unknown, predsM: unknown, idom: unknown, valtbl: unknown): unknown {
  if ((need === null)) {
    return true;
  } else {
    const f = head(need);
    const ok = (al_truthy(xaAirOptListHasEqP(have, f)) ? true : ((al_equal(f, "fix") || al_equal(f, ["tag", 0n])) ? xaAirLicmDomGuardP(vn, 0n, -1n, pre, blocks, blkidx, predsM, idom, valtbl, 32n) : ((pairp(f) && al_equal(head(f), "kind") && pairp(tail(f))) ? (() => {
      const k = nth(1n, f);
      if (al_equal(k, "string")) {
        return xaAirLicmDomGuardP(vn, 2n, -1n, pre, blocks, blkidx, predsM, idom, valtbl, 32n);
      } else {
        const st = xaAirLicmKindSubtag(k);
        return (
          (st >= 0n)
            ? xaAirLicmDomGuardP(vn, -1n, st, pre, blocks, blkidx, predsM, idom, valtbl, 32n)
            : null
        );
      }
    })() : null)));
    if (al_truthy(ok)) {
      return xaAirLicmFactsDomAllP(tail(need), have, vn, pre, blocks, blkidx, predsM, idom, valtbl);
    } else {
      return null;
    }
  }
}

/** Proven container kind required by pure read-only vector-sum runtime callee `rtn`, else nil. */
// local
function xaAirVsumRtKind(rtn: unknown): unknown {
  if (al_equal(rtn, "rt_b_i64_vec_sum")) {
    return "i64-vec";
  } else if (al_equal(rtn, "rt_b_i32_vec_sum")) {
    return "i32-vec";
  } else if ((al_equal(rtn, "rt_b_f64_vec_sum") || al_equal(rtn, "rt_b_f64_vec_sum_u"))) {
    return "f64-vec";
  } else if (al_equal(rtn, "rt_b_f32_vec_sum")) {
    return "f32-vec";
  } else if (al_equal(rtn, "rt_b_u8_vec_sum")) {
    return "u8-vec";
  } else {
    return null;
  }
}

/** True when instruction `ins` is a 1-arg pure vector-sum `call.rt` returning a single value. */
// local
function xaAirVsumInstP(ins: unknown): unknown {
  const op = xaAirOptLicmOpstr(xaAirInstOp(ins));
  const as = xaAirInstArgs(ins);
  const ds = xaAirInstDsts(ins);
  return (
    al_equal(op, "call.rt")
      ? (
        (xaListLen(as) === 2n)
          ? (
            pairp(ds)
              ? (
                (tail(ds) === null)
                  ? (
                    al_truthy(xaAirOptLicmVarP(nth(1n, as)))
                      ? al_bool((!(xaAirVsumRtKind(xaAirVCalleeName(as)) === null)))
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

/** Cheap pre-screen: true when any block of `blocks[b..nb)` contains a pure vector-sum `call.rt`. */
// local
function xaAirVsumAnyP(blocks: readonly unknown[], b: bigint, nb: bigint, i: bigint): unknown {
  if ((b >= nb)) {
    return null;
  } else if ((i >= al_len(xaAirBlkInsts(al_vec_ref(blocks, b))))) {
    return xaAirVsumAnyP(blocks, al_wrap((b + 1n)), nb, 0n);
  } else if (al_truthy(xaAirVsumInstP(al_vec_ref(xaAirBlkInsts(al_vec_ref(blocks, b)), i)))) {
    return true;
  } else {
    return xaAirVsumAnyP(blocks, b, nb, al_wrap((i + 1n)));
  }
}

/** True when every instruction in `bids` is read-only (no store/alloc/barrier/write-call; allows `vsum` & `hash_seed`). */
// local
function xaAirVsumRoLoopP(bids: unknown, blocks: readonly unknown[]): unknown {
  if ((bids === null)) {
    return true;
  } else {
    const blk = al_vec_ref(blocks, head(bids));
    const is = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    const ti = ((tm === null) ? null : xaAirOpInfo(xaAirOptLicmOpstr(xaAirTermOp(tm))));
    return (
      (!(ti === null))
        ? (
          (nth(4n, ti) === 0n)
            ? (al_truthy(xaAirVsumRoInstsP(is, 0n, al_len(is))) ? xaAirVsumRoLoopP(tail(bids), blocks) : null)
            : null
        )
        : null
    );
  }
}

/** Instruction loop backing `xa-air-vsum-ro-loop-p`. */
// local
function xaAirVsumRoInstsP(is: readonly unknown[], i: bigint, n: bigint): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const ins = al_vec_ref(is, i);
    const op = xaAirOptLicmOpstr(xaAirInstOp(ins));
    const info = xaAirOpInfo(op);
    const ok = (al_truthy(xaAirVsumInstP(ins)) ? true : ((al_equal(op, "call.rt") && al_equal(xaAirVCalleeName(xaAirInstArgs(ins)), "rt_w1d_hash_seed")) ? true : (((info === null) ||
      al_truthy(stringEqAt(op, 0n, "call")) ||
      (!((nth(5n, info) & 1022n) === 0n))) ? null : al_bool(((nth(4n, info) & 478n) === 0n)))));
    if (al_truthy(ok)) {
      return xaAirVsumRoInstsP(is, al_wrap((i + 1n)), n);
    } else {
      return null;
    }
  }
}

/** True when every instruction in `is[i..n)` is pure and non-trapping (effect mask 0). */
// local
function xaAirVsumPureInstsP(is: readonly unknown[], i: bigint, n: bigint): unknown {
  if ((i >= n)) {
    return true;
  } else if (al_truthy((() => {
    const inf = xaAirOpInfo(xaAirOptLicmOpstr(xaAirInstOp(al_vec_ref(is, i))));
    return (
      al_bool((!(inf === null))) &&
      (al_bool((nth(4n, inf) === 0n)) && al_bool((nth(5n, inf) === 0n)))
    );
  })())) {
    return xaAirVsumPureInstsP(is, al_wrap((i + 1n)), n);
  } else {
    return null;
  }
}

/** First hoistable `vsum` instruction index in `is[i..n)` ahead of any effectful op, else -1. */
// local
function xaAirVsumFindIdx(is: readonly unknown[], i: bigint, n: bigint, ps: unknown, body: unknown, entryP: unknown, pre: unknown, blocks: unknown, blkidx: unknown, predsM: unknown, idom: unknown, valtbl: unknown): bigint {
  if ((i >= n)) {
    return -1n;
  } else {
    const ins = al_vec_ref(is, i);
    const inf = xaAirOpInfo(xaAirOptLicmOpstr(xaAirInstOp(ins)));
    if (al_truthy(xaAirVsumInstP(ins))) {
      const vn = nth(1n, nth(1n, xaAirInstArgs(ins)));
      const knd = xaAirVsumRtKind(xaAirVCalleeName(xaAirInstArgs(ins)));
      const mo = (ps.has(vn) ? (ps.get(vn) ?? null) : [sym("var"), vn]);
      const mv = (al_truthy(xaAirOptLicmVarP(mo)) ? nth(1n, mo) : null);
      const db = (
        (mv === null)
          ? null
          : (() => {
            const s = xaAirOptLicmSite(mv, valtbl, blocks);
            if (pairp(s)) {
              return nth(0n, s);
            } else {
              return null;
            }
          })()
      );
      const ok = (
        al_truthy(entryP)
          ? (
            (!(mv === null))
              ? (ps.has(vn) ? xaAirOptLicmFactsSubP([["kind", knd]], xaAirOptLicmFactsOf(mv, valtbl)) : null)
              : null
          )
          : (
            (!(mv === null))
              ? (
                numberp(db)
                  ? (
                    (!body.has(db))
                      ? xaAirOptLicmFactsProvedAtPreP([["kind", knd]], mv, pre, blocks, blkidx, predsM, idom, valtbl)
                      : null
                  )
                  : null
              )
              : null
          )
      );
      if (al_truthy(ok)) {
        return i;
      } else {
        return -1n;
      }
    } else if (((!(inf === null)) && (nth(4n, inf) === 0n) && (nth(5n, inf) === 0n))) {
      return xaAirVsumFindIdx(is, al_wrap((i + 1n)), n, ps, body, entryP, pre, blocks, blkidx, predsM, idom, valtbl);
    } else {
      return -1n;
    }
  }
}

/** Clone pure instructions `is[i..n)` with fresh names (`pfx`), updating substitution `sm`: `(rev-insts . sm)`. */
// local
function xaAirVsumCloneInsts(is: readonly unknown[], i: bigint, n: bigint, pfx: unknown, valtbl: unknown, sm: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return cons(reverse(acc), sm);
  } else {
    const ins = xaAirOptSubstInst(al_vec_ref(is, i), sm);
    const ds = xaAirInstDsts(ins);
    const d0 = (pairp(ds) ? head(ds) : null);
    const nn = ((d0 === null) ? null : xaAirOptLicmFresh(nth(0n, d0), pfx, 0n, valtbl, sm));
    const nins = (
      (d0 === null)
        ? ins
        : xaAirMkInst(
          [[nn, nth(1n, d0)]],
          xaAirInstOp(ins),
          xaAirInstArgs(ins),
          xaAirInstFacts(ins),
          xaAirInstSrc(ins),
          xaAirInstAttrs(ins)
        )
    );
    return xaAirVsumCloneInsts(is, al_wrap((i + 1n)), n, pfx, valtbl, ((d0 === null) ? sm : mapPut(sm, nth(0n, d0), [sym("var"), nn])), cons(nins, acc));
  }
}

/** Parameter substitution map binding header `params` to `eargs`. */
// local
function xaAirVsumBindMap(params: unknown, eargs: unknown, sm: unknown): unknown {
  if (((params === null) || (eargs === null))) {
    return sm;
  } else {
    return xaAirVsumBindMap(tail(params), tail(eargs), mapPut(sm, nth(0n, head(params)), head(eargs)));
  }
}

/** Rewrite terminator `tm` replacing target block name `old-nm` with `(blk-ref new-nm nil)`. */
// local
function xaAirVsumRetargetTerm(tm: unknown, oldNm: unknown, newNm: unknown): unknown {
  return xaAirMkTerm(
    xaAirTermOp(tm),
    xaAirVsumRetargetOps(xaAirTermArgs(tm), oldNm, newNm, null),
    xaAirTermSrc(tm),
    xaAirTermAttrs(tm)
  );
}

/** Operand list helper for `xa-air-vsum-retarget-term` (retargets both direct `blk-ref` and `sw-arm` targets). */
// local
function xaAirVsumRetargetOps(ops: unknown, oldNm: unknown, newNm: unknown, acc: unknown): unknown {
  if ((ops === null)) {
    return reverse(acc);
  } else {
    const o = head(ops);
    const o2 = ((pairp(o) && al_eq(head(o), sym("blk-ref")) && al_equal(nth(1n, o), oldNm)) ? [sym("blk-ref"), newNm, null] : ((pairp(o) &&
      al_eq(head(o), sym("sw-arm")) &&
      pairp(nth(2n, o)) &&
      al_eq(head(nth(2n, o)), sym("blk-ref")) &&
      al_equal(nth(1n, nth(2n, o)), oldNm)) ? [sym("sw-arm"), nth(1n, o), [sym("blk-ref"), newNm, null]] : o));
    return xaAirVsumRetargetOps(tail(ops), oldNm, newNm, cons(o2, acc));
  }
}

/** Attempt zero-speculation guarded preheader hoisting of one pure `*_vec_sum` call in natural loop `h`. */
// local
function xaAirVsumTryLoop(fn: unknown, h: unknown, hm: unknown, predsM: unknown, rn: unknown, rpo: unknown, idom: unknown, blocks: unknown, blkidx: unknown, valtbl: unknown): unknown {
  const body = xaAirOptLicmBodyWl((hm.get(h) ?? null), mapPut(new Map(), h, true), predsM, rn);
  const bids = xaAirOptLicmBodyOrder(rpo, body, null);
  const outs = xaAirOptLicmOutsidePreds((predsM.get(h) ?? null), body, null);
  const entryP = (al_bool((h === 0n)) && al_bool((outs === null)));
  const pre = (al_truthy(entryP) ? sym("entry") : (((!(h === 0n)) && pairp(outs) && (tail(outs) === null)) ? head(outs) : null));
  const hblk = al_vec_ref(blocks, h);
  const hnm = xaAirBlkName(hblk);
  const htm = xaAirBlkTerm(hblk);
  const htas = ((htm === null) ? null : xaAirTermArgs(htm));
  const preArgs = (numberp(pre) ? xaAirOptLicmEdgeArgs([pre], blocks, hnm, null) : null);
  const brOk = (
    al_truthy((al_truthy(entryP) ? entryP : (numberp(pre) && al_bool((xaListLen(preArgs) === 1n)))))
      ? (
        (!(htm === null))
          ? (
            al_equal(xaAirOptLicmOpstr(xaAirTermOp(htm)), "br")
              ? (
                (xaListLen(htas) === 3n)
                  ? (
                    (nth(2n, nth(1n, htas)) === null)
                      ? (
                        (nth(2n, nth(2n, htas)) === null)
                          ? (
                            al_truthy(xaAirVsumPureInstsP(xaAirBlkInsts(hblk), 0n, al_len(xaAirBlkInsts(hblk))))
                              ? xaAirVsumRoLoopP(bids, blocks)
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
  const t1 = (al_truthy(brOk) ? (blkidx.get(nth(1n, nth(1n, htas))) ?? null) : null);
  const t2 = (al_truthy(brOk) ? (blkidx.get(nth(1n, nth(2n, htas))) ?? null) : null);
  const t1Exit = (numberp(t1) && (al_bool((!body.has(t1))) && (numberp(t2) && al_bool(body.has(t2)))));
  const t2Exit = (numberp(t2) && (al_bool((!body.has(t2))) && (numberp(t1) && al_bool(body.has(t1)))));
  const eid = (al_truthy(t1Exit) ? t1 : (al_truthy(t2Exit) ? t2 : null));
  const bid = (al_truthy(t1Exit) ? t2 : (al_truthy(t2Exit) ? t1 : null));
  if (((eid === null) ||
    (bid === null) ||
    (!(al_equal((predsM.get(bid) ?? null), [h]))) ||
    pairp(xaAirBlkParams(al_vec_ref(blocks, bid))) ||
    pairp(xaAirBlkParams(al_vec_ref(blocks, eid))))) {
    return null;
  } else {
    const eblk = al_vec_ref(blocks, eid);
    const etm = xaAirBlkTerm(eblk);
    const eop = ((etm === null) ? "" : xaAirOptLicmOpstr(xaAirTermOp(etm)));
    const bblk = al_vec_ref(blocks, bid);
    const bis = xaAirBlkInsts(bblk);
    const ps = xaAirOptLicmInvParams(
      xaAirBlkParams(hblk),
      0n,
      xaAirOptLicmEdgeArgs((hm.get(h) ?? null), blocks, hnm, null),
      preArgs,
      entryP,
      pre,
      blocks,
      blkidx,
      predsM,
      idom,
      valtbl,
      new Map()
    );
    const exitOk = (
      al_equal(eop, "ret") ||
      (
        al_equal(eop, "jump") &&
        al_bool((al_len(xaAirOptLoopOutUses(
          blocks,
          0n,
          al_len(blocks),
          mapPut(body, eid, true),
          xaAirOptLoopDefs([h, eid], blocks, new Map()),
          new Map()
        )) === 0n))
      )
    );
    const vidx = (
      (al_truthy(exitOk) &&
        (al_len(xaAirBlkInsts(eblk)) <= 4n) &&
        al_truthy(xaAirVsumPureInstsP(xaAirBlkInsts(eblk), 0n, al_len(xaAirBlkInsts(eblk)))))
        ? xaAirVsumFindIdx(bis, 0n, al_len(bis), ps, body, entryP, pre, blocks, blkidx, predsM, idom, valtbl)
        : -1n
    );
    if ((vidx < 0n)) {
      return null;
    } else {
      const vins = al_vec_ref(bis, vidx);
      const rdst = nth(0n, head(xaAirInstDsts(vins)));
      const vn = nth(1n, nth(1n, xaAirInstArgs(vins)));
      const vpre = (ps.has(vn) ? (ps.get(vn) ?? null) : [sym("var"), vn]);
      if ((al_len(xaAirOptLoopOutUses(blocks, 0n, al_len(blocks), body, mapPut(new Map(), rdst, true), new Map())) > 0n)) {
        return null;
      } else if (al_truthy(entryP)) {
        return xaAirOptLicmVsumFn(xaAirOptRebuildFn(
          fn,
          xaAirListToVec(
            xaAirOptLicmEntryPre(
              xaAirOptLicmVecToList(blocks, al_wrap((al_len(blocks) - 1n)), null),
              null,
              blkidx,
              valtbl
            )
          )
        ));
      } else {
        const pgNm = xaAirOptLicmFreshBlk("vsum_g", 0n, blkidx);
        const peNm = xaAirOptLicmFreshBlk("vsum_e", 0n, mapPut(blkidx, pgNm, -1n));
        const phNm = xaAirOptLicmFreshBlk("vsum_h", 0n, mapPut(mapPut(blkidx, pgNm, -1n), peNm, -1n));
        const sm0 = xaAirVsumBindMap(xaAirBlkParams(hblk), head(preArgs), new Map());
        const ch = xaAirVsumCloneInsts(xaAirBlkInsts(hblk), 0n, al_len(xaAirBlkInsts(hblk)), "_vg", valtbl, sm0, null);
        const ce = xaAirVsumCloneInsts(xaAirBlkInsts(eblk), 0n, al_len(xaAirBlkInsts(eblk)), "_ve", valtbl, tail(ch), null);
        const cg = xaAirOptSubstOp(nth(0n, htas), tail(ch));
        const pgBlk = xaAirMkBlk(
          -1n,
          pgNm,
          null,
          xaAirListToVec(head(ch)),
          xaAirMkTerm(
            "br",
            [
              cg,
              [sym("blk-ref"), (al_truthy(t1Exit) ? peNm : phNm), null],
              [sym("blk-ref"), (al_truthy(t1Exit) ? phNm : peNm), null]
            ],
            null,
            null
          ),
          null
        );
        const peBlk = xaAirMkBlk(-1n, peNm, null, xaAirListToVec(head(ce)), xaAirOptSubstTerm(etm, tail(ce)), null);
        const hvins = xaAirMkInst(
          xaAirInstDsts(vins),
          "call.rt",
          [nth(0n, xaAirInstArgs(vins)), vpre],
          xaAirInstFacts(vins),
          xaAirInstSrc(vins),
          xaAirInstAttrs(vins)
        );
        const phBlk = xaAirMkBlk(
          -1n,
          phNm,
          null,
          xaAirListToVec([hvins]),
          xaAirMkTerm("jump", [[sym("blk-ref"), hnm, head(preArgs)]], null, null),
          null
        );
        const pblk = al_vec_ref(blocks, pre);
        const pblk2 = xaAirMkBlk(
          xaAirBlkId(pblk),
          xaAirBlkName(pblk),
          xaAirBlkParams(pblk),
          xaAirBlkInsts(pblk),
          xaAirVsumRetargetTerm(xaAirBlkTerm(pblk), hnm, pgNm),
          xaAirBlkAttrs(pblk)
        );
        const bblk2 = xaAirMkBlk(
          xaAirBlkId(bblk),
          xaAirBlkName(bblk),
          null,
          xaAirOptLicmDropInsts(bis, 0n, al_len(bis), mapPut(new Map(), rdst, true), null, null),
          xaAirBlkTerm(bblk),
          xaAirBlkAttrs(bblk)
        );
        const rm = mapPut(mapPut(new Map(), pre, pblk2), bid, bblk2);
        return xaAirOptRebuildFn(
          fn,
          xaAirListToVec(xaAirOptLoopBlkList(blocks, 0n, al_len(blocks), rm, [pgBlk, peBlk, phBlk], null))
        );
      }
    }
  }
}

/** Hoist pure loop-invariant `*_vec_sum` calls out of read-only counted loops via zero-speculation guarded preheaders. */
export function xaAirOptLicmVsumFn(fn: unknown): unknown {
  const blocks = xaAirFnBlocks(fn);
  const nb = (vecp(blocks) ? al_len(blocks) : 0n);
  const blkidx = xaAirFnBlkidx(fn);
  if (((nb <= 2n) ||
    (blkidx === null) ||
    (!(al_truthy(xaAirOptLicmHasRetreatP(blocks, 0n, nb, blkidx)))) ||
    al_truthy(xaAirOptHasHandlerP(blocks, 0n, nb)) ||
    (!(al_truthy(xaAirVsumAnyP(blocks, 0n, nb, 0n)))))) {
    return fn;
  } else {
    const pri = xaAirOptBlksPri(blocks, blkidx);
    const predsM = nth(0n, pri);
    const rpo = nth(1n, pri);
    const idom = nth(2n, pri);
    const hm = xaAirOptLicmBackedges(rpo, blocks, blkidx, idom, new Map());
    if ((al_len(hm) === 0n)) {
      return fn;
    } else {
      return xaAirVsumTryHdrs(xaAirOptLicmHeaders(rpo, hm, null), fn, hm, predsM, xaAirOptBuildRpoNum(rpo, 0n, new Map()), rpo, idom, blocks, blkidx, xaAirFnValtbl(fn));
    }
  }
}

/** Try each natural loop header for `xa-air-opt-licm-vsum-fn`, returning after the first hoist (or original `fn`). */
// local
function xaAirVsumTryHdrs(hdrs: unknown, fn: unknown, hm: unknown, predsM: unknown, rn: unknown, rpo: unknown, idom: unknown, blocks: unknown, blkidx: unknown, valtbl: unknown): unknown {
  if ((hdrs === null)) {
    return fn;
  } else {
    const r = xaAirVsumTryLoop(fn, head(hdrs), hm, predsM, rn, rpo, idom, blocks, blkidx, valtbl);
    if ((!(r === null))) {
      return r;
    } else {
      return xaAirVsumTryHdrs(tail(hdrs), fn, hm, predsM, rn, rpo, idom, blocks, blkidx, valtbl);
    }
  }
}

/**
 * True when `vname` is passed on `lp`'s preheader edge into a header param whose facts prove packed-vector (`off=3`)
 * or string (`off=6`).
 */
// local
function xaAirOptLoopPreKindP(vname: unknown, off: bigint, hps: unknown, pas: unknown, valtbl: unknown): unknown {
  if (((hps === null) || (pas === null))) {
    return null;
  } else if ((al_equal(head(pas), [sym("var"), vname]) &&
    al_truthy((() => {
      const f = xaAirOptLicmFactsOf(nth(0n, head(hps)), valtbl);
      if ((off === 3n)) {
        return xaAirOptLicmPvecKindP(f);
      } else {
        return xaAirOptLoopKindP(f, "string");
      }
    })()))) {
    return true;
  } else {
    return xaAirOptLoopPreKindP(vname, off, tail(hps), tail(pas), valtbl);
  }
}

/** True when a strict dominator of block `db` proves any packed-vector subtag (56/88/136/184/248) on `vname`. */
// local
function xaAirLicmDomPvecP(vname: unknown, db: bigint, blocks: unknown, blkidx: unknown, predsM: unknown, idom: unknown, valtbl: unknown): unknown {
  return al_or(
    xaAirLicmDomGuardP(vname, -1n, 248n, db, blocks, blkidx, predsM, idom, valtbl, 32n),
    () => al_or(
      xaAirLicmDomGuardP(vname, -1n, 136n, db, blocks, blkidx, predsM, idom, valtbl, 32n),
      () => al_or(
        xaAirLicmDomGuardP(vname, -1n, 56n, db, blocks, blkidx, predsM, idom, valtbl, 32n),
        () => al_or(
          xaAirLicmDomGuardP(vname, -1n, 184n, db, blocks, blkidx, predsM, idom, valtbl, 32n),
          () => xaAirLicmDomGuardP(vname, -1n, 88n, db, blocks, blkidx, predsM, idom, valtbl, 32n)
        )
      )
    )
  );
}

/**
 * True when `(l.load (type i64) V (i off))` defining `vn` reads a packed-vector (`off=3`) or string (`off=6`) length
 * hoisted out of `lp` onto a preheader value whose kind is proved by a dominating guard or `lp`'s header param facts.
 */
export function xaAirOptLoopHoistedLenP(vn: unknown, op: unknown, args: unknown, lp: unknown, fx_2: unknown): unknown {
  if ((!(al_equal(op, "l.load") &&
    (xaListLen(args) === 3n) &&
    pairp(nth(0n, args)) &&
    al_eq(head(nth(0n, args)), sym("imm-type")) &&
    al_equal(al_str(nth(1n, nth(0n, args))), "i64") &&
    al_truthy(xaAirOptLicmVarP(nth(1n, args)))))) {
    return null;
  } else {
    const off = xaAirOptLoopImm(nth(2n, args));
    const vname = nth(1n, nth(1n, args));
    const db = xaAirOptLoopDblk(vn, fx_2);
    if ((!(numberp(db) && (al_equal(off, 3n) || al_equal(off, 6n))))) {
      return null;
    } else {
      const blocks = al_vec_ref(fx_2, 0n);
      const blkidx = al_vec_ref(fx_2, 1n);
      const valtbl = al_vec_ref(fx_2, 2n);
      const predsM = al_vec_ref(fx_2, 3n);
      const idom = al_vec_ref(fx_2, 5n);
      const hps = xaAirBlkParams(al_vec_ref(blocks, al_vec_ref(lp, 0n)));
      const pas = al_vec_ref(lp, 7n);
      return al_or(
        (pairp(pas) ? xaAirOptLoopPreKindP(vname, off, hps, pas, valtbl) : null),
        () => (
          al_equal(off, 3n)
            ? xaAirLicmDomPvecP(vname, db, blocks, blkidx, predsM, idom, valtbl)
            : xaAirLicmDomGuardP(vname, 2n, -1n, db, blocks, blkidx, predsM, idom, valtbl, 32n)
        )
      );
    }
  }
}

/** Collect reverse CFG adjacency `preds-m` (`tid -> list of pred bids`). */
// local
function xaAirR2uAddPreds(ops: unknown, b: bigint, blkidx: unknown, pm: unknown): unknown {
  if ((ops === null)) {
    return pm;
  } else {
    const a = head(ops);
    const tg = xaAirVOpTag(a);
    if (al_eq(tg, sym("blk-ref"))) {
      const tid = (blkidx.get(xaAirVOpArg1(a)) ?? null);
      return xaAirR2uAddPreds(tail(ops), b, blkidx, ((tid === null) ? pm : mapPut(pm, tid, cons(b, (pm.get(tid) ?? null)))));
    } else if (al_eq(tg, sym("sw-arm"))) {
      const br = xaAirVOpArg2(a);
      const tid = (al_eq(xaAirVOpTag(br), sym("blk-ref")) ? (blkidx.get(xaAirVOpArg1(br)) ?? null) : null);
      return xaAirR2uAddPreds(tail(ops), b, blkidx, ((tid === null) ? pm : mapPut(pm, tid, cons(b, (pm.get(tid) ?? null)))));
    } else {
      return xaAirR2uAddPreds(tail(ops), b, blkidx, pm);
    }
  }
}

export function xaAirR2uPreds(blocks: readonly unknown[], b: bigint, nb: bigint, blkidx: unknown, pm: unknown): unknown {
  if ((b >= nb)) {
    return pm;
  } else {
    const tm = xaAirBlkTerm(al_vec_ref(blocks, b));
    return xaAirR2uPreds(blocks, al_wrap((b + 1n)), nb, blkidx, ((tm === null) ? pm : xaAirR2uAddPreds(xaAirTermArgs(tm), b, blkidx, pm)));
  }
}

/** Backward BFS from `wl` (latches) stopping at `hbid` to collect natural loop body `lset`. */
export function xaAirR2uBfs(wl: unknown, hbid: bigint, predsM: unknown, idom: unknown, nb: bigint, lset: unknown): unknown {
  if ((wl === null)) {
    return lset;
  } else {
    const x = head(wl);
    if (((x === hbid) || lset.has(x))) {
      return xaAirR2uBfs(tail(wl), hbid, predsM, idom, nb, lset);
    } else if ((!(al_truthy(xaAirR1DomP(hbid, x, idom, nb))))) {
      return null;
    } else {
      return xaAirR2uBfs(xaRevPrepend((predsM.get(x) ?? null), tail(wl)), hbid, predsM, idom, nb, mapPut(lset, x, true));
    }
  }
}

/** Verify loop body `lset` blocks are clean (`nogc`, no handlers/regions/switches/inst-tgts), count insts & nested headers. */
// local
function xaAirR2uBodyOkInsts(insts: readonly unknown[], i: bigint, n: bigint, coldTrapP: unknown, defset: unknown): unknown {
  if ((i >= n)) {
    return defset;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    if ((al_equal(op, "l.alloc") ||
      al_equal(op, "l.alloc.clo") ||
      al_equal(op, "call.ind") ||
      (al_equal(op, "call.rt") && (!al_truthy(coldTrapP))) ||
      al_equal(op, "h.case") ||
      al_equal(op, "h.arena.enter") ||
      al_equal(op, "h.arena.exit") ||
      al_equal(op, "h.catch.enter") ||
      al_equal(op, "h.catch.exit"))) {
      return null;
    } else {
      return xaAirR2uBodyOkInsts(insts, al_wrap((i + 1n)), n, coldTrapP, xaAirOptLoopDset(xaAirInstDsts(ins), defset));
    }
  }
}

/** Include dominated non-loop `ret`/`trap`/`unreachable` leaf exit blocks (whose preds are all in `lset` and not header-exit `hexit`) in `lset`. */
export function xaAirR2uAddExits(blocks: readonly unknown[], b: bigint, nb: bigint, hbid: bigint, hexit: bigint, predsM: unknown, idom: unknown, lset: unknown): unknown {
  if ((b >= nb)) {
    return lset;
  } else if ((lset.has(b) || (b === hexit) || (!(al_truthy(xaAirR1DomP(hbid, b, idom, nb)))))) {
    return xaAirR2uAddExits(blocks, al_wrap((b + 1n)), nb, hbid, hexit, predsM, idom, lset);
  } else {
    const blk = al_vec_ref(blocks, b);
    const tm = xaAirBlkTerm(blk);
    const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
    const ps = (predsM.get(b) ?? null);
    const ok = (
      pairp(ps) &&
      (
        al_bool((!(al_truthy(xaAirR2uHasExtP(ps, lset))))) &&
        (
          al_bool((!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler"))))) &&
          (
            al_bool((al_len(xaAirBlkInsts(blk)) <= 6n)) &&
            (al_equal(top, "ret") || (al_equal(top, "trap") || al_equal(top, "unreachable")))
          )
        )
      )
    );
    return xaAirR2uAddExits(blocks, al_wrap((b + 1n)), nb, hbid, hexit, predsM, idom, (al_truthy(ok) ? mapPut(lset, b, true) : lset));
  }
}

export function xaAirR2uCheckBody(bids: unknown, hbid: bigint, blocks: unknown, predsM: unknown, lset: unknown, instTgts: unknown, nins: bigint, ninner: bigint, defset: unknown): unknown {
  if ((bids === null)) {
    return [nins, ninner, defset];
  } else {
    const b = head(bids);
    const blk = al_vec_ref(blocks, b);
    const at = xaAirBlkAttrs(blk);
    const tm = xaAirBlkTerm(blk);
    const top = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
    const psIn = ((b === hbid) ? null : (predsM.get(b) ?? null));
    const extIn = xaAirR2uHasExtP(psIn, lset);
    const coldTrapP = (al_equal(top, "trap") || al_equal(top, "unreachable"));
    if ((al_truthy(extIn) ||
      al_truthy(xaAirVHasAttrP(at, "handler")) ||
      instTgts.has(al_str(xaAirBlkName(blk))) ||
      al_equal(top, "switch") ||
      al_equal(top, "tailcall.ind") ||
      al_equal(top, "tailcall.rt"))) {
      return null;
    } else {
      const iv = xaAirBlkInsts(blk);
      const ni = al_len(iv);
      const ds1 = xaAirR2uBodyOkInsts(iv, 0n, ni, coldTrapP, xaAirOptLoopDset(xaAirBlkParams(blk), defset));
      if ((ds1 === null)) {
        return null;
      } else {
        return xaAirR2uCheckBody(tail(bids), hbid, blocks, predsM, lset, instTgts, al_wrap((nins + ni)), (
          ((!(b === hbid)) && al_truthy(xaAirVHasAttrP(at, "loop-header")))
            ? al_wrap((ninner + 1n))
            : ninner
        ), ds1);
      }
    }
  }
}

// local
function xaAirR2uHasExtP(ps: unknown, lset: unknown): unknown {
  if ((ps === null)) {
    return null;
  } else if ((!lset.has(head(ps)))) {
    return true;
  } else {
    return xaAirR2uHasExtP(tail(ps), lset);
  }
}

/** True when no block outside `lset` uses any SSA variable in `defset`. */
// local
function xaAirR2uNoEscBargs(ops: unknown, defset: unknown): unknown {
  if ((ops === null)) {
    return true;
  } else if ((al_eq(xaAirVOpTag(head(ops)), sym("var")) && defset.has(xaAirVOpArg1(head(ops))))) {
    return null;
  } else {
    return xaAirR2uNoEscBargs(tail(ops), defset);
  }
}

export function xaAirR2uNoEscOps(ops: unknown, defset: unknown): unknown {
  if ((ops === null)) {
    return true;
  } else {
    const a = head(ops);
    const tg = xaAirVOpTag(a);
    if (al_eq(tg, sym("var"))) {
      if (defset.has(xaAirVOpArg1(a))) {
        return null;
      } else {
        return xaAirR2uNoEscOps(tail(ops), defset);
      }
    } else if (al_eq(tg, sym("blk-ref"))) {
      if (al_truthy(xaAirR2uNoEscBargs(xaAirVOpArg2(a), defset))) {
        return xaAirR2uNoEscOps(tail(ops), defset);
      } else {
        return null;
      }
    } else if (al_eq(tg, sym("sw-arm"))) {
      const br = xaAirVOpArg2(a);
      if ((al_eq(xaAirVOpTag(br), sym("blk-ref")) &&
        (!(al_truthy(xaAirR2uNoEscBargs(xaAirVOpArg2(br), defset)))))) {
        return null;
      } else {
        return xaAirR2uNoEscOps(tail(ops), defset);
      }
    } else {
      return xaAirR2uNoEscOps(tail(ops), defset);
    }
  }
}

// local
function xaAirR2uNoEscInsts(insts: readonly unknown[], i: bigint, n: bigint, defset: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else if ((!(al_truthy(xaAirR2uNoEscOps(xaAirInstArgs(al_vec_ref(insts, i)), defset))))) {
    return null;
  } else {
    return xaAirR2uNoEscInsts(insts, al_wrap((i + 1n)), n, defset);
  }
}

export function xaAirR2uNoEsc(blocks: readonly unknown[], b: bigint, nb: bigint, lset: unknown, defset: unknown): unknown {
  if ((b >= nb)) {
    return true;
  } else if (lset.has(b)) {
    return xaAirR2uNoEsc(blocks, al_wrap((b + 1n)), nb, lset, defset);
  } else {
    const blk = al_vec_ref(blocks, b);
    const iv = xaAirBlkInsts(blk);
    const tm = xaAirBlkTerm(blk);
    if ((al_truthy(xaAirR2uNoEscInsts(iv, 0n, al_len(iv), defset)) &&
      ((tm === null) || al_truthy(xaAirR2uNoEscOps(xaAirTermArgs(tm), defset))))) {
      return xaAirR2uNoEsc(blocks, al_wrap((b + 1n)), nb, lset, defset);
    } else {
      return null;
    }
  }
}

/** Resolve constant initial `i64` (raw) or tagged `val` (`* 8`) value for `opnd`, returning `(cons is-val val-bits)` or nil. */
// local
function xaAirR2uInitConst(opnd: unknown, isVal: unknown, defM: unknown, vt: unknown): unknown {
  if (((!al_truthy(isVal)) &&
    al_eq(xaAirVOpTag(opnd), sym("imm-i")) &&
    al_truthy(xaAirS3FixnumP(xaAirVOpArg1(opnd))) &&
    (xaAirVOpArg1(opnd) >= -1000000000000n) &&
    (xaAirVOpArg1(opnd) <= 1000000000000n))) {
    return cons(null, xaAirVOpArg1(opnd));
  } else if (((!al_truthy(isVal)) && al_eq(xaAirVOpTag(opnd), sym("var")))) {
    const ins = (defM.get(xaAirVOpArg1(opnd)) ?? null);
    if (((!(ins === null)) &&
      al_equal(al_str(xaAirInstOp(ins)), "l.sar") &&
      (xaListLen(xaAirInstArgs(ins)) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, xaAirInstArgs(ins))), sym("imm-i")) &&
      al_eq(xaAirVOpTag(nth(1n, xaAirInstArgs(ins))), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(0n, xaAirInstArgs(ins))))) &&
      (xaAirVOpArg1(nth(0n, xaAirInstArgs(ins))) >= -1000000000000n) &&
      (xaAirVOpArg1(nth(0n, xaAirInstArgs(ins))) <= 1000000000000n) &&
      al_equal(xaAirVOpArg1(nth(1n, xaAirInstArgs(ins))), 3n))) {
      return cons(null, (xaAirVOpArg1(nth(0n, xaAirInstArgs(ins))) >> 3n));
    } else {
      return null;
    }
  } else if ((al_truthy(isVal) && al_eq(xaAirVOpTag(opnd), sym("var")))) {
    const vn = xaAirVOpArg1(opnd);
    const ins = (defM.get(vn) ?? null);
    const fs = xaAirVValFacts(vn, vt);
    const rg = (al_truthy(xaAirOptTagsHasP(fs, "fix")) ? xaAirOptBwRangeFact(fs) : null);
    if (((!(ins === null)) &&
      al_equal(al_str(xaAirInstOp(ins)), "h.const") &&
      pairp(xaAirInstArgs(ins)) &&
      al_eq(xaAirVOpTag(head(xaAirInstArgs(ins))), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(head(xaAirInstArgs(ins))))) &&
      (xaAirVOpArg1(head(xaAirInstArgs(ins))) >= -100000000000n) &&
      (xaAirVOpArg1(head(xaAirInstArgs(ins))) <= 100000000000n))) {
      return cons(true, (xaAirVOpArg1(head(xaAirInstArgs(ins))) * 8n));
    } else if (((!(ins === null)) &&
      al_equal(al_str(xaAirInstOp(ins)), "l.fix.word") &&
      pairp(xaAirInstArgs(ins)) &&
      al_eq(xaAirVOpTag(head(xaAirInstArgs(ins))), sym("imm-i")) &&
      al_truthy(xaAirS3FixnumP(xaAirVOpArg1(head(xaAirInstArgs(ins))))) &&
      (xaAirVOpArg1(head(xaAirInstArgs(ins))) >= -1000000000000n) &&
      (xaAirVOpArg1(head(xaAirInstArgs(ins))) <= 1000000000000n))) {
      return cons(true, xaAirVOpArg1(head(xaAirInstArgs(ins))));
    } else if (((!(rg === null)) &&
      al_equal(head(rg), tail(rg)) &&
      al_truthy(xaAirS3FixnumP(head(rg))) &&
      (head(rg) >= -1000000000n) &&
      (head(rg) <= 1000000000n))) {
      return cons(sym("range"), (head(rg) * 8n));
    } else {
      return null;
    }
  } else {
    return null;
  }
}

/** Match step `arg = iv-bits + K` (raw, wrapped in `l.fix.word`, or `(l.sar (l.add/l.sub (l.shl iv-bits 3) 8*K) 3)`). */
// local
function xaAirR2uStepOf(arg: unknown, isVal: unknown, ivBits: unknown, defM: unknown): unknown {
  if ((!(al_eq(xaAirVOpTag(arg), sym("var"))))) {
    return null;
  } else {
    const v0 = xaAirVOpArg1(arg);
    const ins0 = (defM.get(v0) ?? null);
    const v1 = (
      (al_truthy(isVal) &&
        (!(ins0 === null)) &&
        al_equal(al_str(xaAirInstOp(ins0)), "l.fix.word") &&
        pairp(xaAirInstArgs(ins0)) &&
        al_eq(xaAirVOpTag(head(xaAirInstArgs(ins0))), sym("var")))
        ? xaAirVOpArg1(head(xaAirInstArgs(ins0)))
        : (al_truthy(isVal) ? null : v0)
    );
    const ins1 = ((v1 === null) ? null : (defM.get(v1) ?? null));
    if ((ins1 === null)) {
      return null;
    } else if ((al_equal(al_str(xaAirInstOp(ins1)), "l.add") || al_equal(al_str(xaAirInstOp(ins1)), "l.sub"))) {
      const as = xaAirInstArgs(ins1);
      const isSub = al_equal(al_str(xaAirInstOp(ins1)), "l.sub");
      if (((xaListLen(as) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, as)), sym("var")) &&
        al_equal(xaAirVOpArg1(nth(0n, as)), ivBits) &&
        al_eq(xaAirVOpTag(nth(1n, as)), sym("imm-i")) &&
        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, as)))))) {
        const k = xaAirVOpArg1(nth(1n, as));
        if (al_truthy(isSub)) {
          return al_wrap((0n - k));
        } else {
          return k;
        }
      } else {
        return null;
      }
    } else if (((!al_truthy(isVal)) &&
      al_equal(al_str(xaAirInstOp(ins1)), "l.sar") &&
      (xaListLen(xaAirInstArgs(ins1)) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, xaAirInstArgs(ins1))), sym("var")) &&
      al_eq(xaAirVOpTag(nth(1n, xaAirInstArgs(ins1))), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(1n, xaAirInstArgs(ins1))), 3n))) {
      const a0 = (defM.get(xaAirVOpArg1(nth(0n, xaAirInstArgs(ins1)))) ?? null);
      const aop = ((a0 === null) ? "" : al_str(xaAirInstOp(a0)));
      const aas = ((a0 === null) ? null : xaAirInstArgs(a0));
      if (((al_equal(aop, "l.add") || al_equal(aop, "l.sub")) &&
        (xaListLen(aas) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, aas)), sym("var")) &&
        al_eq(xaAirVOpTag(nth(1n, aas)), sym("imm-i")) &&
        al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, aas)))) &&
        ((xaAirVOpArg1(nth(1n, aas)) & 7n) === 0n))) {
        const sh = (defM.get(xaAirVOpArg1(nth(0n, aas))) ?? null);
        const shas = (((!(sh === null)) && al_equal(al_str(xaAirInstOp(sh)), "l.shl")) ? xaAirInstArgs(sh) : null);
        if (((xaListLen(shas) === 2n) &&
          al_eq(xaAirVOpTag(nth(0n, shas)), sym("var")) &&
          al_equal(xaAirVOpArg1(nth(0n, shas)), ivBits) &&
          al_eq(xaAirVOpTag(nth(1n, shas)), sym("imm-i")) &&
          al_equal(xaAirVOpArg1(nth(1n, shas)), 3n))) {
          const k = (xaAirVOpArg1(nth(1n, aas)) >> 3n);
          if (al_equal(aop, "l.sub")) {
            return al_wrap((0n - k));
          } else {
            return k;
          }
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
}

/** Verify every back-edge to `hname` passes the exact same constant step `K != 0` at param `pos`. */
// local
function xaAirR2uAllSteps(eds: unknown, preBid: bigint, isVal: unknown, ivBits: unknown, defM: unknown, stp: unknown): unknown {
  if ((eds === null)) {
    return stp;
  } else {
    const eb = head(head(eds));
    const ea = tail(head(eds));
    if ((eb === preBid)) {
      return xaAirR2uAllSteps(tail(eds), preBid, isVal, ivBits, defM, stp);
    } else {
      const k = xaAirR2uStepOf(ea, isVal, ivBits, defM);
      if (((k === null) || (k === 0n))) {
        return null;
      } else if ((stp === null)) {
        return xaAirR2uAllSteps(tail(eds), preBid, isVal, ivBits, defM, k);
      } else if ((k === stp)) {
        return xaAirR2uAllSteps(tail(eds), preBid, isVal, ivBits, defM, stp);
      } else {
        return null;
      }
    }
  }
}

/** Evaluate exact trip count `T` (`2 <= T <= max-t`) by direct bounded simulation (100% immune to off-by-one/overflow). */
// local
function xaAirR2uSimTrip(cur: bigint, step: bigint, op: unknown, lim: bigint, exitOnTrue: unknown, k: bigint, maxT: bigint): bigint {
  const cmp = (al_equal(op, "l.ge") ? al_bool((cur >= lim)) : (al_equal(op, "l.gt") ? al_bool((cur > lim)) : (al_equal(op, "l.le") ? al_bool((cur <= lim)) : (al_equal(op, "l.lt") ? al_bool((cur < lim)) : null))));
  const exits = (al_truthy(exitOnTrue) ? cmp : al_bool((!al_truthy(cmp))));
  if (al_truthy(exits)) {
    if ((k >= 1n)) {
      return k;
    } else {
      return -1n;
    }
  } else if ((k >= maxT)) {
    return -1n;
  } else if (((cur < -1000000000000n) ||
    (cur > 1000000000000n) ||
    (step < -1000000000000n) ||
    (step > 1000000000000n))) {
    return -1n;
  } else {
    return xaAirR2uSimTrip((cur + step), step, op, lim, exitOnTrue, al_wrap((k + 1n)), maxT);
  }
}

export function xaAirR2uPartPreds(ps: unknown, hbid: bigint, idom: unknown, nb: bigint, exts: unknown, lats: unknown): unknown {
  if ((ps === null)) {
    return cons(exts, lats);
  } else {
    const p = head(ps);
    if (al_truthy(xaAirR1DomP(hbid, p, idom, nb))) {
      return xaAirR2uPartPreds(tail(ps), hbid, idom, nb, exts, cons(p, lats));
    } else {
      return xaAirR2uPartPreds(tail(ps), hbid, idom, nb, cons(p, exts), lats);
    }
  }
}

export function xaAirR2uMatchIv(fn: unknown, blocks: unknown, hbid: bigint, preBid: bigint, lbids: unknown, lset: unknown, defset: unknown, maxT: bigint, defM: unknown, vt: unknown): unknown {
  const hblk = al_vec_ref(blocks, hbid);
  const hname = al_str(xaAirBlkName(hblk));
  const htm = xaAirBlkTerm(hblk);
  const htas = ((htm === null) ? null : xaAirTermArgs(htm));
  const blkidx = xaAirFnBlkidx(fn);
  if (((htm === null) ||
    (!(al_equal(al_str(xaAirTermOp(htm)), "br"))) ||
    (xaListLen(htas) < 3n) ||
    (!(al_eq(xaAirVOpTag(nth(0n, htas)), sym("var")))) ||
    (!(al_eq(xaAirVOpTag(nth(1n, htas)), sym("blk-ref")))) ||
    (!(al_eq(xaAirVOpTag(nth(2n, htas)), sym("blk-ref")))))) {
    return null;
  } else {
    const tbid = (blkidx.get(xaAirVOpArg1(nth(1n, htas))) ?? null);
    const fbid = (blkidx.get(xaAirVOpArg1(nth(2n, htas))) ?? null);
    const tIn = (al_bool((!(tbid === null))) && al_bool(lset.has(tbid)));
    const fIn = (al_bool((!(fbid === null))) && al_bool(lset.has(fbid)));
    const cins = (defM.get(xaAirVOpArg1(nth(0n, htas))) ?? null);
    const cop = ((cins === null) ? "" : al_str(xaAirInstOp(cins)));
    const cas = ((cins === null) ? null : xaAirInstArgs(cins));
    if ((al_eq(tIn, fIn) ||
      (!(al_equal(cop, "l.ge") ||
        al_equal(cop, "l.gt") ||
        al_equal(cop, "l.le") ||
        al_equal(cop, "l.lt"))) ||
      (!(xaListLen(cas) === 2n)) ||
      (!(al_eq(xaAirVOpTag(nth(0n, cas)), sym("var")))) ||
      (!(al_eq(xaAirVOpTag(nth(1n, cas)), sym("imm-i")))) ||
      (!(al_truthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1n, cas)))))))) {
      return null;
    } else {
      const ivBits = xaAirVOpArg1(nth(0n, cas));
      const lim = xaAirVOpArg1(nth(1n, cas));
      const exitOnTrue = al_bool((!al_truthy(tIn)));
      const hps = xaAirBlkParams(hblk);
      const posIv = xaAirR2uFindIvParam(hps, 0n, ivBits, xaAirBlkInsts(hblk));
      if ((posIv === null)) {
        return null;
      } else {
        const pos = head(posIv);
        const isVal = tail(posIv);
        const eds = xaAirUivInEdges(blocks, 0n, al_len(blocks), hname, pos, null);
        const pOp = xaAirR2uEdgeFor(eds, preBid);
        const ic = ((pOp === null) ? null : xaAirR2uInitConst(pOp, isVal, defM, vt));
        const stp = ((ic === null) ? null : xaAirR2uAllSteps(eds, preBid, isVal, ivBits, defM, null));
        const trip = ((stp === null) ? -1n : xaAirR2uSimTrip(tail(ic), stp, cop, lim, exitOnTrue, 0n, maxT));
        if ((trip < 1n)) {
          return null;
        } else {
          return xaAirR2uEmit(
            fn,
            blocks,
            hbid,
            preBid,
            lbids,
            lset,
            defset,
            trip,
            pos,
            ic,
            stp,
            ivBits,
            exitOnTrue,
            (al_truthy(exitOnTrue) ? tbid : fbid),
            vt
          );
        }
      }
    }
  }
}

// local
function xaAirR2uEdgeFor(eds: unknown, bid: bigint): unknown {
  if ((eds === null)) {
    return null;
  } else if ((head(head(eds)) === bid)) {
    return tail(head(eds));
  } else {
    return xaAirR2uEdgeFor(tail(eds), bid);
  }
}

// local
function xaAirR2uFindIvParam(ps: unknown, i: bigint, ivBits: unknown, hinsts: unknown): unknown {
  if ((ps === null)) {
    return null;
  } else {
    const p = head(ps);
    const pn = xaAirVParamName(p);
    const pt = al_str(xaAirVParamType(p));
    if ((al_equal(pt, "i64") && al_equal(pn, ivBits))) {
      return cons(i, null);
    } else if ((al_equal(pt, "val") && al_equal(xaAirUivFindVbits(hinsts, 0n, al_len(hinsts), pn), ivBits))) {
      return cons(i, true);
    } else {
      return xaAirR2uFindIvParam(tail(ps), al_wrap((i + 1n)), ivBits, hinsts);
    }
  }
}

// local
function xaAirR2uScanFn(fn: unknown, b: bigint, nb: bigint, predsM: unknown, idom: unknown, instTgts: unknown, defM: unknown, vt: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const r = xaAirR2uTryHeader(fn, xaAirFnBlocks(fn), b, predsM, idom, instTgts, defM, vt);
    if ((r === null)) {
      return xaAirR2uScanFn(fn, al_wrap((b + 1n)), nb, predsM, idom, instTgts, defM, vt);
    } else {
      return r;
    }
  }
}

export function xaAirR2uRounds(fn: unknown, rem: bigint): unknown {
  if ((rem <= 0n)) {
    return fn;
  } else {
    const blocks = xaAirFnBlocks(fn);
    const nb = al_len(blocks);
    if ((nb < 3n)) {
      return fn;
    } else {
      const blkidx = xaAirFnBlkidx(fn);
      const vt = xaAirFnValtbl(fn);
      const idom = nth(2n, xaAirOptBlksPri(blocks, blkidx));
      const predsM = xaAirR2uPreds(blocks, 0n, nb, blkidx, new Map());
      const instTgts = xaAirDbpInstTgtsBlks(blocks, 0n, nb, new Map());
      const defM = nth(0n, xaAirR1ScanBlks(blocks, 0n, nb, new Map(), new Map(), new Map(), new Map()));
      const r = xaAirR2uScanFn(fn, 1n, nb, predsM, idom, instTgts, defM, vt);
      if ((r === null)) {
        return fn;
      } else {
        return xaAirR2uRounds(r, al_wrap((rem - 1n)));
      }
    }
  }
}

