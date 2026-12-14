// [Alien pure view (ts) | 70 fns, 0 structs | 0 effectful]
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
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Build `air-fn-name -> air-fn` map from a backend leaf index `idx` (`flbl -> (air-fn . mir-ir)`). */
export function xaBeLeafIdxFnMap(idx: unknown): unknown {
  if ((idx === null)) {
    return new Map();
  } else {
    return xaBeLeafIdxFnMapKs(idx, mapKeys(idx), new Map());
  }
}

export function xaBeLeafIdxFnMapKs(idx: unknown, ks: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const hit = (idx.get(head(ks)) ?? null);
    return xaBeLeafIdxFnMapKs(idx, tail(ks), (
      (pairp(hit) && (!(head(hit) === null)))
        ? mapPut(acc, al_str(xaAirFnName(head(hit))), head(hit))
        : acc
    ));
  }
}

/** True when opcode string op is a direct module-local call (`call` / `call.u`) or tailcall (`tailcall` / `tailcall.u`). */
export function xaBeLeafSpCallOpP(op: unknown): unknown {
  return (al_equal(op, "call") || al_equal(op, "call.u"));
}

export function xaBeLeafSpTcallOpP(op: unknown): unknown {
  return (al_equal(op, "tailcall") || al_equal(op, "tailcall.u"));
}

/** Callee name of a direct call/tailcall operand list `((imm-sym name) args...)`, or nil. */
export function xaBeLeafSpCalleeName(args: unknown): unknown {
  if ((pairp(args) && pairp(head(args)) && al_eq(head(head(args)), sym("imm-sym")))) {
    return al_str(nth(1n, head(args)));
  } else {
    return null;
  }
}

/** Fast O(n) predicate: true when AIR function fn contains any direct `call`, `call.u`, `tailcall`, or `tailcall.u`. */
export function xaBeLeafFnHasCallsP(fn: unknown): unknown {
  const blks = xaAirFnBlocks(fn);
  return xaBeLeafSpHasCallsBlks(blks, 0n, xaAirVNblks(blks));
}

export function xaBeLeafSpHasCallsBlks(blks: unknown, b: unknown, nb: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else if (al_truthy((() => {
    const blk = xaAirVBlkAt(blks, b);
    const tm = xaAirBlkTerm(blk);
    return al_or(
      xaBeLeafSpTcallOpP(al_str(xaAirTermOp(tm))),
      () => xaBeLeafSpHasCallsIs(xaAirBlkInsts(blk), 0n, xaAirVNinsts(xaAirBlkInsts(blk)))
    );
  })())) {
    return true;
  } else {
    return xaBeLeafSpHasCallsBlks(blks, al_wrap((b + 1n)), nb);
  }
}

export function xaBeLeafSpHasCallsIs(is: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else if (al_truthy(xaBeLeafSpCallOpP(al_str(xaAirInstOp(xaAirVInstAt(is, i)))))) {
    return true;
  } else {
    return xaBeLeafSpHasCallsIs(is, al_wrap((i + 1n)), n);
  }
}

/** True when AIR function fn contains at least one `ret` terminator. */
export function xaBeLeafSpHasRetP(fn: unknown): unknown {
  const blks = xaAirFnBlocks(fn);
  return xaBeLeafSpHasRetBlks(blks, 0n, xaAirVNblks(blks));
}

export function xaBeLeafSpHasRetBlks(blks: unknown, b: unknown, nb: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else if (al_equal(al_str(xaAirTermOp(xaAirBlkTerm(xaAirVBlkAt(blks, b)))), "ret")) {
    return true;
  } else {
    return xaBeLeafSpHasRetBlks(blks, al_wrap((b + 1n)), nb);
  }
}

/** Normalized numeric bitmask (0 when nil). */
export function xaBeLeafSpMask(x: unknown): unknown {
  if (numberp(x)) {
    return x;
  } else {
    return 0n;
  }
}

/** Build `ssa-name -> air-type-string` map for AIR function fn (params, block params, and instruction dsts). */
export function xaBeLeafSpValTys(fn: unknown): unknown {
  const m0 = xaBeLeafSpParamTys(xaAirFnParams(fn), new Map());
  const blks = xaAirFnBlocks(fn);
  return xaBeLeafSpBlkTys(blks, 0n, xaAirVNblks(blks), m0);
}

export function xaBeLeafSpParamTys(ps: unknown, m: unknown): unknown {
  if ((ps === null)) {
    return m;
  } else {
    return xaBeLeafSpParamTys(tail(ps), mapPut(m, xaAirVParamName(head(ps)), al_str(xaAirVParamType(head(ps)))));
  }
}

export function xaBeLeafSpBlkTys(blks: unknown, b: unknown, nb: unknown, m: unknown): unknown {
  if ((b >= nb)) {
    return m;
  } else {
    const blk = xaAirVBlkAt(blks, b);
    const m1 = xaBeLeafSpParamTys(xaAirBlkParams(blk), m);
    const is = xaAirBlkInsts(blk);
    return xaBeLeafSpBlkTys(blks, al_wrap((b + 1n)), nb, xaBeLeafSpInstTys(is, 0n, xaAirVNinsts(is), m1));
  }
}

export function xaBeLeafSpInstTys(is: unknown, i: unknown, n: unknown, m: unknown): unknown {
  if ((i >= n)) {
    return m;
  } else {
    return xaBeLeafSpInstTys(is, al_wrap((i + 1n)), n, xaBeLeafSpDstTys(xaAirInstDsts(xaAirVInstAt(is, i)), m));
  }
}

export function xaBeLeafSpDstTys(ds: unknown, m: unknown): unknown {
  if ((ds === null)) {
    return m;
  } else {
    return xaBeLeafSpDstTys(tail(ds), mapPut(m, xaAirVDstName(head(ds)), al_str(xaAirVDstType(head(ds)))));
  }
}

/** AIR type string of operand o under val-type map vt, or "" when untyped/unsupported. */
export function xaBeLeafSpOpTy(o: unknown, vt: unknown): unknown {
  if ((!pairp(o))) {
    return "";
  } else if (al_eq(head(o), sym("var"))) {
    if (vt.has(nth(1n, o))) {
      return (vt.get(nth(1n, o)) ?? null);
    } else {
      return "";
    }
  } else if (al_eq(head(o), sym("imm-i"))) {
    return "i64";
  } else if (al_eq(head(o), sym("imm-f"))) {
    return "f64";
  } else if ((al_eq(head(o), sym("imm-nil")) || al_eq(head(o), sym("imm-t")))) {
    return "val";
  } else {
    return "";
  }
}

/** True when call argument operands `aops` match callee parameter list `cparams` in exact arity and AIR type. */
export function xaBeLeafSpArgsMatchP(aops: unknown, cparams: unknown, vt: unknown): unknown {
  if (((aops === null) && (cparams === null))) {
    return true;
  } else if (((aops === null) || (cparams === null))) {
    return null;
  } else if (al_equal(xaBeLeafSpOpTy(head(aops), vt), al_str(xaAirVParamType(head(cparams))))) {
    return xaBeLeafSpArgsMatchP(tail(aops), tail(cparams), vt);
  } else {
    return null;
  }
}

/**
 * True when callee fn is structurally eligible to be spliced into root-fn (zero cap/effect widening, exact-arity
 * single or multi-value return, non-privileged, non-variadic, non-entry, non-empty blocks whose entry params match).
 */
export function xaBeLeafSpTyList(rs: unknown, acc: unknown): unknown {
  if ((rs === null)) {
    return reverse(acc);
  } else {
    return xaBeLeafSpTyList(tail(rs), cons(al_str(head(rs)), acc));
  }
}

export function xaBeLeafSpDstsMatchRetsP(ds: unknown, rs: unknown): unknown {
  if (((ds === null) && (rs === null))) {
    return true;
  } else if (((ds === null) || (rs === null))) {
    return null;
  } else if (al_equal(al_str(xaAirVDstType(head(ds))), al_str(head(rs)))) {
    return xaBeLeafSpDstsMatchRetsP(tail(ds), tail(rs));
  } else {
    return null;
  }
}

export function xaBeLeafSpDstsParams(ds: unknown, acc: unknown): unknown {
  if ((ds === null)) {
    return reverse(acc);
  } else {
    return xaBeLeafSpDstsParams(tail(ds), cons([xaAirVDstName(head(ds)), xaAirVDstType(head(ds)), null], acc));
  }
}

export function xaBeLeafSpCalleeOkP(callee: unknown, rootCaps: unknown, rootEff: unknown): unknown {
  const at = xaAirFnAttrs(callee);
  const cc = xaBeLeafSpMask(xaAirFnCaps(callee));
  const ce = xaBeLeafSpMask(xaAirFnEffects(callee));
  const rs = xaAirFnRets(callee);
  const blks = xaAirFnBlocks(callee);
  return (
    pairp(rs) &&
    (
      al_bool((xaAirVNblks(blks) > 0n)) &&
      (
        al_equal(xaBeX64LeafNames(xaAirFnParams(callee), null), xaBeX64LeafNames(xaAirBlkParams(xaAirVBlkAt(blks, 0n)), null)) &&
        (
          al_bool((!(al_truthy(xaAirVHasAttrP(at, "privileged"))))) &&
          (
            al_bool((!(al_truthy(xaAirVHasAttrP(at, "no-tc"))))) &&
            (
              al_bool((!(al_truthy(xaAirVHasAttrP(at, "noguard"))))) &&
              (
                al_bool((!(al_truthy(xaAirVHasAttrP(at, "var-results"))))) &&
                (
                  al_bool((!(al_truthy(xaAirVHasAttrP(at, "entry"))))) &&
                  (al_bool(((cc & rootCaps) === cc)) && al_bool(((ce & rootEff) === ce)))
                )
              )
            )
          )
        )
      )
    )
  );
}

/** Validate a direct `call` / `call.u` instruction against fn-map and caller caps/effects; return callee name or nil. */
export function xaBeLeafSpCallCallee(ins: unknown, fm: unknown, vt: unknown, rc: unknown, re: unknown): unknown {
  const as = xaAirInstArgs(ins);
  const ds = xaAirInstDsts(ins);
  const cn = xaBeLeafSpCalleeName(as);
  const cfn = ((al_truthy(cn) && fm.has(cn)) ? (fm.get(cn) ?? null) : null);
  if ((al_truthy(cfn) &&
    pairp(ds) &&
    al_truthy(xaBeLeafSpCalleeOkP(cfn, rc, re)) &&
    al_truthy(xaBeLeafSpDstsMatchRetsP(ds, xaAirFnRets(cfn))) &&
    al_truthy(xaBeLeafSpArgsMatchP(tail(as), xaAirFnParams(cfn), vt)))) {
    return cn;
  } else {
    return null;
  }
}

/** Validate a direct `tailcall` / `tailcall.u` terminator; return callee name or nil. */
export function xaBeLeafSpTcallCallee(tm: unknown, fm: unknown, vt: unknown, rtys: unknown, rc: unknown, re: unknown): unknown {
  const as = xaAirTermArgs(tm);
  const cn = xaBeLeafSpCalleeName(as);
  const cfn = ((al_truthy(cn) && fm.has(cn)) ? (fm.get(cn) ?? null) : null);
  if ((al_truthy(cfn) &&
    (xaAirVGetAttr(xaAirTermAttrs(tm), "ret-guard") === null) &&
    al_truthy(xaBeLeafSpCalleeOkP(cfn, rc, re)) &&
    al_equal(xaBeLeafSpTyList(xaAirFnRets(cfn), null), rtys) &&
    al_truthy(xaBeLeafSpArgsMatchP(tail(as), xaAirFnParams(cfn), vt)))) {
    return cn;
  } else {
    return null;
  }
}

/**
 * Build an iterative reachability-DFS frame `#(nm fn blks bidx vt rtys work seen rblks sites may-ret cur-b cur-i)`
 * for function nm, or 'fail when its signature or block table is malformed.
 */
export function xaBeLeafSpMkFrame(nm: unknown, fn: unknown): unknown {
  const frets = xaAirFnRets(fn);
  const blks = xaAirFnBlocks(fn);
  const nb = xaAirVNblks(blks);
  const bidx = ((pairp(frets) && (nb > 0n)) ? xaBeLeafIvCfgNames(blks, 0n, nb, new Map()) : sym("fail"));
  if (al_eq(bidx, sym("fail"))) {
    return sym("fail");
  } else {
    return [
      nm,
      fn,
      blks,
      bidx,
      xaBeLeafSpValTys(fn),
      xaBeLeafSpTyList(frets, null),
      [0n],
      mapPut(new Map(), 0n, true),
      new Map(),
      null,
      null,
      null,
      0n
    ];
  }
}

/** Clone frame fr with updated mutable scan fields. */
export function xaBeLeafSpFrSet(fr: unknown, work: unknown, seen: unknown, rblks: unknown, sites: unknown, mr: unknown, cb: unknown, ci: unknown): unknown {
  return [
    al_vec_ref(fr, 0n),
    al_vec_ref(fr, 1n),
    al_vec_ref(fr, 2n),
    al_vec_ref(fr, 3n),
    al_vec_ref(fr, 4n),
    al_vec_ref(fr, 5n),
    work,
    seen,
    rblks,
    sites,
    mr,
    cb,
    ci
  ];
}

/** Enqueue unseen successor block indices of terminator refs rs into `(work . seen)`, or 'fail on an unknown target. */
export function xaBeLeafSpEnqRefs(rs: unknown, bidx: unknown, work: unknown, seen: unknown): unknown {
  if ((rs === null)) {
    return cons(work, seen);
  } else if ((!(bidx.has(nth(1n, head(rs)))))) {
    return sym("fail");
  } else {
    const idx = (bidx.get(nth(1n, head(rs))) ?? null);
    if (seen.has(idx)) {
      return xaBeLeafSpEnqRefs(tail(rs), bidx, work, seen);
    } else {
      return xaBeLeafSpEnqRefs(tail(rs), bidx, cons(idx, work), mapPut(seen, idx, true));
    }
  }
}

/**
 * Demand-driven entry-reachability DFS over the acyclic helper DAG from root-fn (O(V+E), zero upfront expansion):
 * returns `(topo sites-map may-ret-map rblks-map)` (topo bottom-up, callees strictly before callers, root-fn last;
 * `rblks-map` maps each reachable block index to `'full` or `('cut . call-inst-idx)` when a non-returning call cuts
 * off the remainder of that block) or 'fail on any reachable cycle or ineligible call site.
 */
export function xaBeLeafSpDag(rootFn: unknown, fnMap: unknown): unknown {
  const rnm = al_str(xaAirFnName(rootFn));
  const rrets = xaAirFnRets(rootFn);
  const rc = xaBeLeafSpMask(xaAirFnCaps(rootFn));
  const re = xaBeLeafSpMask(xaAirFnEffects(rootFn));
  const fm1 = mapPut(fnMap, rnm, rootFn);
  const fr0 = ((pairp(rrets) && (tail(rrets) === null)) ? xaBeLeafSpMkFrame(rnm, rootFn) : sym("fail"));
  if (al_eq(fr0, sym("fail"))) {
    return sym("fail");
  } else {
    return xaBeLeafSpDfs([fr0], fm1, rc, re, mapPut(new Map(), rnm, true), new Map(), new Map(), new Map(), new Map(), null);
  }
}

export function xaBeLeafSpDfs(stk: unknown, fm: unknown, rc: unknown, re: unknown, grey: unknown, black: unknown, sm: unknown, rm: unknown, bmR: unknown, topo: unknown): unknown {
  if ((stk === null)) {
    return [reverse(topo), sm, rm, bmR];
  } else {
    const fr = head(stk);
    const rest = tail(stk);
    const nm = al_vec_ref(fr, 0n);
    const blks = al_vec_ref(fr, 2n);
    const work = al_vec_ref(fr, 6n);
    const seen = al_vec_ref(fr, 7n);
    const rblks = al_vec_ref(fr, 8n);
    const sites = al_vec_ref(fr, 9n);
    const mr = al_vec_ref(fr, 10n);
    const cb = al_vec_ref(fr, 11n);
    const ci = al_vec_ref(fr, 12n);
    if ((cb === null)) {
      if ((work === null)) {
        return xaBeLeafSpDfs(rest, fm, rc, re, mapDel(grey, nm), mapPut(black, nm, true), mapPut(sm, nm, reverse(sites)), mapPut(rm, nm, mr), mapPut(bmR, nm, rblks), cons(nm, topo));
      } else {
        return xaBeLeafSpDfs(cons(xaBeLeafSpFrSet(fr, tail(work), seen, rblks, sites, mr, head(work), 0n), rest), fm, rc, re, grey, black, sm, rm, bmR, topo);
      }
    } else if ((ci >= 0n)) {
      return xaBeLeafSpDfsInst(stk, fr, rest, blks, work, seen, rblks, sites, mr, cb, ci, fm, rc, re, grey, black, sm, rm, bmR, topo);
    } else {
      return xaBeLeafSpDfsTerm(stk, fr, rest, blks, work, seen, rblks, sites, mr, cb, fm, rc, re, grey, black, sm, rm, bmR, topo);
    }
  }
}

export function xaBeLeafSpDfsInst(stk: unknown, fr: unknown, rest: unknown, blks: unknown, work: unknown, seen: unknown, rblks: unknown, sites: unknown, mr: unknown, cb: unknown, ci: unknown, fm: unknown, rc: unknown, re: unknown, grey: unknown, black: unknown, sm: unknown, rm: unknown, bmR: unknown, topo: unknown): unknown {
  const is = xaAirBlkInsts(xaAirVBlkAt(blks, cb));
  const n = xaAirVNinsts(is);
  if ((ci >= n)) {
    return xaBeLeafSpDfs(cons(xaBeLeafSpFrSet(fr, work, seen, rblks, sites, mr, cb, -1n), rest), fm, rc, re, grey, black, sm, rm, bmR, topo);
  } else {
    const ins = xaAirVInstAt(is, ci);
    const op = al_str(xaAirInstOp(ins));
    if ((!al_truthy(xaBeLeafSpCallOpP(op)))) {
      return xaBeLeafSpDfs(cons(xaBeLeafSpFrSet(fr, work, seen, rblks, sites, mr, cb, al_wrap((ci + 1n))), rest), fm, rc, re, grey, black, sm, rm, bmR, topo);
    } else {
      const cn = xaBeLeafSpCallCallee(ins, fm, al_vec_ref(fr, 4n), rc, re);
      if (((cn === null) || grey.has(cn))) {
        return sym("fail");
      } else if ((!black.has(cn))) {
        const nfr = xaBeLeafSpMkFrame(cn, (fm.get(cn) ?? null));
        if (al_eq(nfr, sym("fail"))) {
          return sym("fail");
        } else {
          return xaBeLeafSpDfs(cons(nfr, stk), fm, rc, re, mapPut(grey, cn, true), black, sm, rm, bmR, topo);
        }
      } else if (al_truthy((rm.get(cn) ?? null))) {
        return xaBeLeafSpDfs(cons(
          xaBeLeafSpFrSet(fr, work, seen, rblks, cons(cons(sym("call"), cn), sites), mr, cb, al_wrap((ci + 1n))),
          rest
        ), fm, rc, re, grey, black, sm, rm, bmR, topo);
      } else {
        return xaBeLeafSpDfs(cons(
          xaBeLeafSpFrSet(fr, work, seen, mapPut(rblks, cb, cons(sym("cut"), ci)), cons(cons(sym("call"), cn), sites), mr, null, 0n),
          rest
        ), fm, rc, re, grey, black, sm, rm, bmR, topo);
      }
    }
  }
}

export function xaBeLeafSpDfsTerm(stk: unknown, fr: unknown, rest: unknown, blks: unknown, work: unknown, seen: unknown, rblks: unknown, sites: unknown, mr: unknown, cb: unknown, fm: unknown, rc: unknown, re: unknown, grey: unknown, black: unknown, sm: unknown, rm: unknown, bmR: unknown, topo: unknown): unknown {
  const tm = xaAirBlkTerm(xaAirVBlkAt(blks, cb));
  const op = al_str(xaAirTermOp(tm));
  if (al_truthy(xaBeLeafSpTcallOpP(op))) {
    const cn = xaBeLeafSpTcallCallee(tm, fm, al_vec_ref(fr, 4n), al_vec_ref(fr, 5n), rc, re);
    if (((cn === null) || grey.has(cn))) {
      return sym("fail");
    } else if ((!black.has(cn))) {
      const nfr = xaBeLeafSpMkFrame(cn, (fm.get(cn) ?? null));
      if (al_eq(nfr, sym("fail"))) {
        return sym("fail");
      } else {
        return xaBeLeafSpDfs(cons(nfr, stk), fm, rc, re, mapPut(grey, cn, true), black, sm, rm, bmR, topo);
      }
    } else {
      return xaBeLeafSpDfs(cons(
        xaBeLeafSpFrSet(fr, work, seen, mapPut(rblks, cb, sym("full")), cons(cons(sym("tail"), cn), sites), (al_truthy(mr) ? mr : (rm.get(cn) ?? null)), null, 0n),
        rest
      ), fm, rc, re, grey, black, sm, rm, bmR, topo);
    }
  } else if (al_truthy(xaBeX64LeafInP(op, ["tailcall.clo", "tailcall.rt", "h.catch-ret"]))) {
    return sym("fail");
  } else if (al_equal(op, "ret")) {
    return xaBeLeafSpDfs(cons(xaBeLeafSpFrSet(fr, work, seen, mapPut(rblks, cb, sym("full")), sites, true, null, 0n), rest), fm, rc, re, grey, black, sm, rm, bmR, topo);
  } else {
    const enq = xaBeLeafSpEnqRefs(xaBeLeafIvTermRefs(tm), al_vec_ref(fr, 3n), work, seen);
    if (al_eq(enq, sym("fail"))) {
      return sym("fail");
    } else {
      return xaBeLeafSpDfs(cons(
        xaBeLeafSpFrSet(fr, head(enq), tail(enq), mapPut(rblks, cb, sym("full")), sites, mr, null, 0n),
        rest
      ), fm, rc, re, grey, black, sm, rm, bmR, topo);
    }
  }
}

/** Reachable `(blocks . insts)` counts of AIR function fn under reachability map rblks (cut blocks count only `0..cut`). */
export function xaBeLeafSpReachCounts(blks: unknown, b: unknown, nb: unknown, rblks: unknown, nb0: unknown, ni0: unknown): unknown {
  if ((b >= nb)) {
    return cons(nb0, ni0);
  } else if ((!rblks.has(b))) {
    return xaBeLeafSpReachCounts(blks, al_wrap((b + 1n)), nb, rblks, nb0, ni0);
  } else {
    const st = (rblks.get(b) ?? null);
    const cnt = (
      al_eq(st, sym("full"))
        ? xaAirVNinsts(xaAirBlkInsts(xaAirVBlkAt(blks, b)))
        : al_wrap((tail(st) + 1n))
    );
    return xaBeLeafSpReachCounts(blks, al_wrap((b + 1n)), nb, rblks, al_wrap((nb0 + 1n)), al_wrap((ni0 + cnt)));
  }
}

/**
 * Exact O(V+E) reachability-aware transitive spliced block and instruction count DP over bottom-up topo (prevents
 * exponential blowup on diamond helper DAGs and ignores unreachable blocks/suffixes): true iff every reachable splice
 * stays within the pre-unbox admission caps (`<= 512` blocks, `<= 2560` insts); the tight emitted-clone cap
 * (`<= 96` blocks, `<= 640` insts) is enforced post-unbox after dead cold-block pruning and jump-chain merging.
 */
export function xaBeLeafSpSizeOkP(topo: unknown, sm: unknown, rm: unknown, bmR: unknown, fm: unknown): unknown {
  return xaBeLeafSpSizeDp(topo, sm, rm, bmR, fm, new Map(), new Map());
}

export function xaBeLeafSpSizeDp(topo: unknown, sm: unknown, rm: unknown, bmR: unknown, fm: unknown, bm: unknown, im: unknown): unknown {
  if ((topo === null)) {
    return true;
  } else {
    const nm = head(topo);
    const fn = (fm.get(nm) ?? null);
    const blks = xaAirFnBlocks(fn);
    const rc = xaBeLeafSpReachCounts(blks, 0n, xaAirVNblks(blks), (bmR.get(nm) ?? null), 0n, 0n);
    const tot = xaBeLeafSpSumSites((sm.get(nm) ?? null), bm, im, rm, head(rc), tail(rc));
    if (((head(tot) > xaBeLeafUbPreMaxBlks()) || (tail(tot) > xaBeLeafUbPreMaxInsts()))) {
      return null;
    } else {
      return xaBeLeafSpSizeDp(tail(topo), sm, rm, bmR, fm, mapPut(bm, nm, head(tot)), mapPut(im, nm, tail(tot)));
    }
  }
}

export function xaBeLeafSpSumSites(ss: unknown, bm: unknown, im: unknown, rm: unknown, nb: unknown, ni: unknown): unknown {
  if ((ss === null)) {
    return cons(nb, ni);
  } else {
    const k = head(head(ss));
    const cn = tail(head(ss));
    const cb = (bm.get(cn) ?? null);
    const ci = (im.get(cn) ?? null);
    const chr = (rm.get(cn) ?? null);
    if (al_eq(k, sym("call"))) {
      return xaBeLeafSpSumSites(tail(ss), bm, im, rm, al_wrap((nb + al_wrap((cb + (al_truthy(chr) ? 1n : 0n))))), al_wrap((al_wrap((ni - 1n)) + ci)));
    } else {
      return xaBeLeafSpSumSites(tail(ss), bm, im, rm, al_wrap((nb + cb)), al_wrap((ni + ci)));
    }
  }
}

/** Collect all existing block names and SSA names across every function in topo. */
export function xaBeLeafSpAllNames(topo: unknown, fm: unknown, acc: unknown): unknown {
  if ((topo === null)) {
    return acc;
  } else {
    return xaBeLeafSpAllNames(tail(topo), fm, xaBeLeafSpFnNames((fm.get(head(topo)) ?? null), acc));
  }
}

export function xaBeLeafSpFnNames(fn: unknown, acc: unknown): unknown {
  const a1 = xaRevPrepend(xaBeX64LeafNames(xaAirFnParams(fn), null), acc);
  const blks = xaAirFnBlocks(fn);
  return xaBeLeafSpBlkNames(blks, 0n, xaAirVNblks(blks), a1);
}

export function xaBeLeafSpBlkNames(blks: unknown, b: unknown, nb: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return acc;
  } else {
    const blk = xaAirVBlkAt(blks, b);
    const a1 = cons(xaAirBlkName(blk), xaRevPrepend(xaBeX64LeafNames(xaAirBlkParams(blk), null), acc));
    const is = xaAirBlkInsts(blk);
    return xaBeLeafSpBlkNames(blks, al_wrap((b + 1n)), nb, xaBeLeafSpInstNames(is, 0n, xaAirVNinsts(is), a1));
  }
}

export function xaBeLeafSpInstNames(is: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    return xaBeLeafSpInstNames(is, al_wrap((i + 1n)), n, xaRevPrepend(xaBeX64LeafNames(xaAirInstDsts(xaAirVInstAt(is, i)), null), acc));
  }
}

/** True when no name of names starts with prefix pfx. */
export function xaBeLeafSpPfxFreeP(pfx: unknown, names: unknown): unknown {
  if ((names === null)) {
    return true;
  } else if ((stringp(head(names)) &&
    (al_len(head(names)) >= al_len(pfx)) &&
    al_truthy(stringEqAt(head(names), 0n, pfx)))) {
    return null;
  } else {
    return xaBeLeafSpPfxFreeP(pfx, tail(names));
  }
}

/**
 * Allocate the next globally disjoint prefix pair `(pfx join-name next-k)` (`_li<k>_` and `_lj<k>_join`) from
 * counter k; neither prefix matches any original name, and `_lj` can never collide with any `_li`-prefixed callee block.
 */
export function xaBeLeafSpNextPfx(k: unknown, used: unknown): unknown {
  const pfx = ("_li" + al_str(k) + "_");
  const jpfx = ("_lj" + al_str(k) + "_");
  if ((al_truthy(xaBeLeafSpPfxFreeP(pfx, used)) && al_truthy(xaBeLeafSpPfxFreeP(jpfx, used)))) {
    return [pfx, (jpfx + "join"), al_wrap((k + 1n))];
  } else {
    return xaBeLeafSpNextPfx(al_wrap((k + 1n)), used);
  }
}

/** Rename a `blk-ref` operand with prefix pfx. */
export function xaBeLeafSpRenBref(o: unknown, pfx: unknown): unknown {
  if ((pairp(o) && al_eq(head(o), sym("blk-ref")))) {
    return [sym("blk-ref"), (pfx + nth(1n, o)), xaBeLeafSpRenOps(nth(2n, o), pfx, null)];
  } else {
    return o;
  }
}

/**
 * Rename one operand with prefix pfx (renames `var`, `blk-ref` target + args, `sw-arm` target + args; keeps all
 * immediates, symbols, types, facts, and data labels verbatim).
 */
export function xaBeLeafSpRenOp(o: unknown, pfx: unknown): unknown {
  if ((!pairp(o))) {
    return o;
  } else if (al_eq(head(o), sym("var"))) {
    return [sym("var"), (pfx + nth(1n, o))];
  } else if (al_eq(head(o), sym("blk-ref"))) {
    return xaBeLeafSpRenBref(o, pfx);
  } else if (al_eq(head(o), sym("sw-arm"))) {
    return [sym("sw-arm"), nth(1n, o), xaBeLeafSpRenBref(nth(2n, o), pfx)];
  } else {
    return o;
  }
}

export function xaBeLeafSpRenOps(os: unknown, pfx: unknown, acc: unknown): unknown {
  if ((os === null)) {
    return reverse(acc);
  } else {
    return xaBeLeafSpRenOps(tail(os), pfx, cons(xaBeLeafSpRenOp(head(os), pfx), acc));
  }
}

/** Rename block/function parameters with prefix pfx, stripping AIR facts to nil (interval domain never trusts facts). */
export function xaBeLeafSpRenParams(ps: unknown, pfx: unknown, acc: unknown): unknown {
  if ((ps === null)) {
    return reverse(acc);
  } else {
    return xaBeLeafSpRenParams(tail(ps), pfx, cons([(pfx + xaAirVParamName(head(ps))), xaAirVParamType(head(ps)), null], acc));
  }
}

/** Rename instruction destinations with prefix pfx. */
export function xaBeLeafSpRenDsts(ds: unknown, pfx: unknown, acc: unknown): unknown {
  if ((ds === null)) {
    return reverse(acc);
  } else {
    return xaBeLeafSpRenDsts(tail(ds), pfx, cons([(pfx + xaAirVDstName(head(ds))), xaAirVDstType(head(ds))], acc));
  }
}

/** Rename instructions of a callee block with prefix pfx, stripping instruction facts to nil (preserving attrs). */
export function xaBeLeafSpRenInsts(is: unknown, i: unknown, n: unknown, pfx: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    const ins = xaAirVInstAt(is, i);
    return xaBeLeafSpRenInsts(is, al_wrap((i + 1n)), n, pfx, cons(
      xaAirMkInst(
        xaBeLeafSpRenDsts(xaAirInstDsts(ins), pfx, null),
        xaAirInstOp(ins),
        xaBeLeafSpRenOps(xaAirInstArgs(ins), pfx, null),
        null,
        xaAirInstSrc(ins),
        xaAirInstAttrs(ins)
      ),
      acc
    ));
  }
}

/**
 * Rename a callee terminator with prefix pfx; when join-blk is non-nil (non-tail splice), rewrite `(ret v)` to
 * `(jump join-blk (rename v))`.
 */
export function xaBeLeafSpRenTerm(tm: unknown, pfx: unknown, joinBlk: unknown): unknown {
  const op = al_str(xaAirTermOp(tm));
  const ta = xaAirTermArgs(tm);
  if ((stringp(joinBlk) && al_equal(op, "ret"))) {
    return xaAirMkTerm(
      "jump",
      [[sym("blk-ref"), joinBlk, xaBeLeafSpRenOps(ta, pfx, null)]],
      xaAirTermSrc(tm),
      null
    );
  } else {
    return xaAirMkTerm(xaAirTermOp(tm), xaBeLeafSpRenOps(ta, pfx, null), xaAirTermSrc(tm), xaAirTermAttrs(tm));
  }
}

/**
 * Clone every block of callee into block-record list `(rb ...)` prefixed by pfx under continuation join-blk (nil for
 * tail splice, string for non-tail splice).
 */
export function xaBeLeafSpCloneCallee(callee: unknown, pfx: unknown, joinBlk: unknown): unknown {
  const blks = xaAirFnBlocks(callee);
  return xaBeLeafSpCloneBlks(blks, 0n, xaAirVNblks(blks), pfx, joinBlk, null);
}

export function xaBeLeafSpCloneBlks(blks: unknown, b: unknown, nb: unknown, pfx: unknown, joinBlk: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return reverse(acc);
  } else {
    const blk = xaAirVBlkAt(blks, b);
    const is = xaAirBlkInsts(blk);
    return xaBeLeafSpCloneBlks(blks, al_wrap((b + 1n)), nb, pfx, joinBlk, cons(
      xaBeLeafRbMk(
        (pfx + xaAirBlkName(blk)),
        xaBeLeafSpRenParams(xaAirBlkParams(blk), pfx, null),
        xaBeLeafSpRenInsts(is, 0n, xaAirVNinsts(is), pfx, null),
        xaBeLeafSpRenTerm(xaAirBlkTerm(blk), pfx, joinBlk),
        xaAirBlkAttrs(blk)
      ),
      acc
    ));
  }
}

/** Split instruction list `is` at the first `call` / `call.u`: `(pre call-inst post)` or nil. */
export function xaBeLeafSpSplitCall(is: unknown, pre: unknown): unknown {
  if ((is === null)) {
    return null;
  } else if (al_truthy(xaBeLeafSpCallOpP(al_str(xaAirInstOp(head(is)))))) {
    return [reverse(pre), head(is), tail(is)];
  } else {
    return xaBeLeafSpSplitCall(tail(is), cons(head(is), pre));
  }
}

/**
 * Convert reachable blocks of AIR function fn (under reachability map rblks) to replay block records `(rb ...)`,
 * truncating any block cut by a non-returning call right after that call instruction.
 */
export function xaBeLeafSpReachRbsOf(fn: unknown, rblks: unknown): unknown {
  const blks = xaAirFnBlocks(fn);
  return xaBeLeafSpReachRbsLoop(blks, 0n, xaAirVNblks(blks), rblks, null);
}

export function xaBeLeafSpReachRbsLoop(blks: unknown, b: unknown, nb: unknown, rblks: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return reverse(acc);
  } else if ((!rblks.has(b))) {
    return xaBeLeafSpReachRbsLoop(blks, al_wrap((b + 1n)), nb, rblks, acc);
  } else {
    const blk = xaAirVBlkAt(blks, b);
    const is = xaAirBlkInsts(blk);
    const st = (rblks.get(b) ?? null);
    const lim = (al_eq(st, sym("full")) ? xaAirVNinsts(is) : al_wrap((tail(st) + 1n)));
    return xaBeLeafSpReachRbsLoop(blks, al_wrap((b + 1n)), nb, rblks, cons(
      xaBeLeafRbMk(
        xaAirBlkName(blk),
        xaAirBlkParams(blk),
        xaBeLeafRwInstsList(is, 0n, lim, null),
        xaAirBlkTerm(blk),
        xaAirBlkAttrs(blk)
      ),
      acc
    ));
  }
}

/**
 * Splice all reachable direct calls/tailcalls in caller using already-spliced reachable callees `smap`: returns
 * `(spliced-fn next-k recs)` or 'fail. Non-returning callees omit dead joins and cut suffixes before scanning.
 */
export function xaBeLeafSpInlineFn(caller: unknown, rblks: unknown, smap: unknown, used: unknown, k: unknown): unknown {
  const res = xaBeLeafSpScanBlks(xaBeLeafSpReachRbsOf(caller, rblks), smap, used, k, null, null);
  const f1 = xaBeLeafSpBuildFn(caller, nth(0n, res));
  if (al_truthy(xaBeLeafSpVerify(caller, f1, nth(2n, res)))) {
    return [f1, nth(1n, res), nth(2n, res)];
  } else {
    return sym("fail");
  }
}

/**
 * Process pending block queue `wl`: split non-tail `call`/`call.u` (re-queuing the join block so multiple calls in
 * one block splice sequentially) and rewrite `tailcall`/`tailcall.u`.
 */
export function xaBeLeafSpScanBlks(wl: unknown, smap: unknown, used: unknown, k: unknown, out: unknown, recs: unknown): unknown {
  if ((wl === null)) {
    return [reverse(out), k, reverse(recs)];
  } else {
    const b = head(wl);
    const rest = tail(wl);
    const sp = xaBeLeafSpSplitCall(xaBeLeafRbInsts(b), null);
    if ((!(sp === null))) {
      const ci = nth(1n, sp);
      const as = xaAirInstArgs(ci);
      const ds = xaAirInstDsts(ci);
      const cn = xaBeLeafSpCalleeName(as);
      const cfn = (smap.get(cn) ?? null);
      const e0 = xaAirBlkName(xaAirVBlkAt(xaAirFnBlocks(cfn), 0n));
      const pk = xaBeLeafSpNextPfx(k, used);
      const pfx = nth(0n, pk);
      const k1 = nth(2n, pk);
      const hr = xaBeLeafSpHasRetP(cfn);
      const jn = (al_truthy(hr) ? nth(1n, pk) : null);
      const top = xaBeLeafRbMk(
        xaBeLeafRbName(b),
        xaBeLeafRbParams(b),
        nth(0n, sp),
        xaAirMkTerm("jump", [[sym("blk-ref"), (pfx + e0), tail(as)]], xaAirInstSrc(ci), null),
        xaBeLeafRbAttrs(b)
      );
      const cln = xaBeLeafSpCloneCallee(cfn, pfx, jn);
      const jb = (
        al_truthy(hr)
          ? xaBeLeafRbMk(
            jn,
            xaBeLeafSpDstsParams(ds, null),
            nth(2n, sp),
            xaBeLeafRbTerm(b),
            (al_truthy(xaBeLeafRwColdP(b)) ? ["cold"] : null)
          )
          : null
      );
      const rec = [pfx, cfn, xaBeLeafRbName(b), tail(as), (al_truthy(hr) ? jn : sym("no-ret"))];
      return xaBeLeafSpScanBlks((al_truthy(hr) ? cons(jb, rest) : rest), smap, used, k1, xaRevPrepend(cln, cons(top, out)), cons(rec, recs));
    } else if (al_truthy(xaBeLeafSpTcallOpP(xaBeLeafRwTop(b)))) {
      const tm = xaBeLeafRbTerm(b);
      const as = xaAirTermArgs(tm);
      const cn = xaBeLeafSpCalleeName(as);
      const cfn = (smap.get(cn) ?? null);
      const e0 = xaAirBlkName(xaAirVBlkAt(xaAirFnBlocks(cfn), 0n));
      const pk = xaBeLeafSpNextPfx(k, used);
      const pfx = nth(0n, pk);
      const k1 = nth(2n, pk);
      const top = xaBeLeafRbMk(
        xaBeLeafRbName(b),
        xaBeLeafRbParams(b),
        xaBeLeafRbInsts(b),
        xaAirMkTerm("jump", [[sym("blk-ref"), (pfx + e0), tail(as)]], xaAirTermSrc(tm), null),
        xaBeLeafRbAttrs(b)
      );
      const cln = xaBeLeafSpCloneCallee(cfn, pfx, null);
      const rec = [pfx, cfn, xaBeLeafRbName(b), tail(as), null];
      return xaBeLeafSpScanBlks(rest, smap, used, k1, xaRevPrepend(cln, cons(top, out)), cons(rec, recs));
    } else {
      return xaBeLeafSpScanBlks(rest, smap, used, k, cons(b, out), recs);
    }
  }
}

/** Rebuild AIR-L function from caller header and block-record list rbs (keeping caller effects/caps/attrs verbatim). */
export function xaBeLeafSpBuildFn(caller: unknown, rbs: unknown): unknown {
  const bv = xaAirListToVec(xaBeLeafSpMkBlks(rbs, 0n, null));
  const f0 = xaAirMkFn(
    xaAirFnName(caller),
    xaAirFnParams(caller),
    xaAirFnRets(caller),
    xaAirFnEffects(caller),
    xaAirFnCaps(caller),
    bv,
    null,
    null,
    null,
    xaAirFnAttrs(caller)
  );
  return xaAirOptRebuildFn(f0, bv);
}

export function xaBeLeafSpMkBlks(rbs: unknown, i: unknown, acc: unknown): unknown {
  if ((rbs === null)) {
    return reverse(acc);
  } else {
    const b = head(rbs);
    return xaBeLeafSpMkBlks(tail(rbs), al_wrap((i + 1n)), cons(
      xaAirMkBlk(
        i,
        xaBeLeafRbName(b),
        xaBeLeafRbParams(b),
        xaAirListToVec(xaBeLeafRbInsts(b)),
        xaBeLeafRbTerm(b),
        xaBeLeafRbAttrs(b)
      ),
      acc
    ));
  }
}

/** Exact equality of a block's instruction vector `iv` and an expected instruction list `es` (dsts, op, args, attrs). */
export function xaBeLeafSpInstsEqP(iv: unknown, es: unknown): unknown {
  return xaBeLeafSpInstsEqLoop(iv, 0n, xaAirVNinsts(iv), es);
}

export function xaBeLeafSpInstsEqLoop(iv: unknown, i: unknown, n: unknown, es: unknown): unknown {
  if ((i >= n)) {
    return al_bool((es === null));
  } else if ((es === null)) {
    return null;
  } else if (al_equal(xaBeLeafUbInstKey(xaAirVInstAt(iv, i)), xaBeLeafUbInstKey(head(es)))) {
    return xaBeLeafSpInstsEqLoop(iv, al_wrap((i + 1n)), n, tail(es));
  } else {
    return null;
  }
}

/** Exact equality of two raw AIR terminators (op, args, attrs). */
export function xaBeLeafSpRawTermEqP(a: unknown, b: unknown): unknown {
  return (
    al_equal(al_str(xaAirTermOp(a)), al_str(xaAirTermOp(b))) &&
    (al_equal(xaAirTermArgs(a), xaAirTermArgs(b)) && al_equal(xaAirTermAttrs(a), xaAirTermAttrs(b)))
  );
}

/**
 * Independent post-splice correspondence verifier (Section 3.7): checks exact caller header preservation, size caps,
 * zero remaining calls/tailcalls, well-formed all-reachable reducible CFG, exact presence and instruction/edge
 * correspondence of EVERY splice record and cloned callee block (zero silently skipped missing blocks!), and an
 * independent entry-reachability walk of `caller` establishing an exact bijection between reachable caller/join/clone
 * blocks (pruning ONLY blocks provably unreachable from caller entry or after verified zero-ret calls) and `f`.
 */
export function xaBeLeafSpVerify(caller: unknown, f: unknown, recs: unknown): unknown {
  const hdrOk = (
    al_equal(al_str(xaAirFnName(f)), al_str(xaAirFnName(caller)))
      ? (
        al_equal(xaAirFnParams(f), xaAirFnParams(caller))
          ? (
            al_equal(xaAirFnRets(f), xaAirFnRets(caller))
              ? (
                al_equal(xaAirFnEffects(f), xaAirFnEffects(caller))
                  ? (
                    al_equal(xaAirFnCaps(f), xaAirFnCaps(caller))
                      ? (
                        al_equal(xaAirFnAttrs(f), xaAirFnAttrs(caller))
                          ? (al_truthy(xaBeLeafUbPreSizeOkP(f)) ? al_bool((!al_truthy(xaBeLeafFnHasCallsP(f)))) : null)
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
  const cfg = (al_truthy(hdrOk) ? xaBeLeafIvCfg(f) : sym("fail"));
  if (al_eq(cfg, sym("fail"))) {
    return null;
  } else {
    const fblks = xaAirFnBlocks(f);
    const nf = xaAirVNblks(fblks);
    const cblks = xaAirFnBlocks(caller);
    const rpo = xaBeLeafIvRpo(cfg);
    const pos = xaBeLeafIvRpoPos(rpo, 0n, new Map());
    const idom = xaBeLeafIvIdom(cfg, rpo, pos);
    const bm = xaBeLeafUbBlkIndex(fblks, 0n, new Map());
    const rv = (
      ((nf > 0n) &&
        (xaAirVNblks(cblks) > 0n) &&
        (xaListLen(rpo) === nf) &&
        al_equal(xaAirBlkName(xaAirVBlkAt(fblks, 0n)), xaAirBlkName(xaAirVBlkAt(cblks, 0n))) &&
        al_truthy(xaBeLeafIvReducibleP(cfg, rpo, pos, idom)))
        ? xaBeLeafSpVerifyRecs(recs, bm, new Map(), new Map(), new Map())
        : sym("fail")
    );
    if (al_eq(rv, sym("fail"))) {
      return null;
    } else {
      return xaBeLeafSpVerifyCaller(caller, f, bm, nth(0n, rv), nth(1n, rv), nf);
    }
  }
}

/**
 * Verify every splice record in `recs`: unique `cblk` and `pfx`, call-site entry jump MUST exist in `bm`, callee is
 * call-free with all blocks reachable, `cont` matches callee's reachable `ret` summary, and EVERY cloned callee block
 * MUST exist in `bm` with exact renamed params, instructions, and terminator. Returns `(rmap cseen)` or 'fail.
 */
export function xaBeLeafSpVerifyRecs(recs: unknown, bm: unknown, rmap: unknown, pfxs: unknown, cseen: unknown): unknown {
  if ((recs === null)) {
    return [rmap, cseen];
  } else {
    const rec = head(recs);
    const pfx = nth(0n, rec);
    const callee = nth(1n, rec);
    const cblk = nth(2n, rec);
    const cargs = nth(3n, rec);
    const cont = nth(4n, rec);
    if (((!stringp(pfx)) ||
      (!stringp(cblk)) ||
      pfxs.has(pfx) ||
      rmap.has(cblk) ||
      (!bm.has(cblk)) ||
      al_truthy(xaBeLeafFnHasCallsP(callee)))) {
      return sym("fail");
    } else {
      const ccfg = xaBeLeafIvCfg(callee);
      const cblks = xaAirFnBlocks(callee);
      const nc = xaAirVNblks(cblks);
      const hr = (al_eq(ccfg, sym("fail")) ? null : xaBeLeafSpHasRetP(callee));
      const contOk = ((cont === null) ? true : (al_eq(cont, sym("no-ret")) ? al_bool((!al_truthy(hr))) : (stringp(cont) ? (al_truthy(hr) ? al_bool(bm.has(cont)) : null) : null)));
      const e0 = ((nc > 0n) ? xaAirBlkName(xaAirVBlkAt(cblks, 0n)) : null);
      const ctm = xaAirBlkTerm((bm.get(cblk) ?? null));
      const entryOk = (
        (!(al_eq(ccfg, sym("fail"))))
          ? (
            (nc > 0n)
              ? (
                (xaListLen(xaBeLeafIvRpo(ccfg)) === nc)
                  ? (
                    al_truthy(contOk)
                      ? (
                        al_equal(al_str(xaAirTermOp(ctm)), "jump") &&
                        (
                          al_equal(xaAirTermArgs(ctm), [[sym("blk-ref"), (pfx + e0), cargs]]) &&
                          al_bool((xaAirTermAttrs(ctm) === null))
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
      const cseen1 = (al_truthy(entryOk) ? xaBeLeafSpVerifyCblks(cblks, 0n, nc, pfx, cont, bm, cseen) : sym("fail"));
      if (al_eq(cseen1, sym("fail"))) {
        return sym("fail");
      } else {
        return xaBeLeafSpVerifyRecs(tail(recs), bm, mapPut(rmap, cblk, rec), mapPut(pfxs, pfx, true), cseen1);
      }
    }
  }
}

export function xaBeLeafSpVerifyCblks(cblks: unknown, b: unknown, nb: unknown, pfx: unknown, cont: unknown, bm: unknown, cseen: unknown): unknown {
  if ((b >= nb)) {
    return cseen;
  } else {
    const ob = xaAirVBlkAt(cblks, b);
    const sn = (pfx + xaAirBlkName(ob));
    const ois = xaAirBlkInsts(ob);
    const sb = ((bm.has(sn) && (!cseen.has(sn))) ? (bm.get(sn) ?? null) : null);
    if ((al_truthy(sb) &&
      al_equal(xaAirBlkParams(sb), xaBeLeafSpRenParams(xaAirBlkParams(ob), pfx, null)) &&
      al_truthy(xaBeLeafSpInstsEqP(xaAirBlkInsts(sb), xaBeLeafSpRenInsts(ois, 0n, xaAirVNinsts(ois), pfx, null))) &&
      al_truthy(xaBeLeafSpTermEqP(xaAirBlkTerm(ob), xaAirBlkTerm(sb), pfx, cont)))) {
      return xaBeLeafSpVerifyCblks(cblks, al_wrap((b + 1n)), nb, pfx, cont, bm, mapPut(cseen, sn, true));
    } else {
      return sym("fail");
    }
  }
}

export function xaBeLeafSpTermEqP(ot: unknown, st: unknown, pfx: unknown, cont: unknown): unknown {
  const oop = al_str(xaAirTermOp(ot));
  const sop = al_str(xaAirTermOp(st));
  if (al_equal(oop, "ret")) {
    if ((cont === null)) {
      return (
        al_equal(sop, "ret") &&
        (
          al_equal(xaAirTermArgs(st), xaBeLeafSpRenOps(xaAirTermArgs(ot), pfx, null)) &&
          al_equal(xaAirTermAttrs(st), xaAirTermAttrs(ot))
        )
      );
    } else if (stringp(cont)) {
      return (
        al_equal(sop, "jump") &&
        (
          al_equal(xaAirTermArgs(st), [[sym("blk-ref"), cont, xaBeLeafSpRenOps(xaAirTermArgs(ot), pfx, null)]]) &&
          al_bool((xaAirTermAttrs(st) === null))
        )
      );
    } else {
      return null;
    }
  } else {
    return (
      al_equal(oop, sop) &&
      (
        al_equal(xaBeLeafSpRenOps(xaAirTermArgs(ot), pfx, null), xaAirTermArgs(st)) &&
        al_equal(xaAirTermAttrs(ot), xaAirTermAttrs(st))
      )
    );
  }
}

/**
 * Independent reachability walk of `caller` from entry block 0: every reachable caller block, call-site split, join
 * block, post-call instruction sequence, and terminator must exist verbatim in `f`, every splice record in `rmap`
 * must be matched, and the accounted-for blocks (`exp`) must equal the exact block set of `f`.
 */
export function xaBeLeafSpVerifyCaller(caller: unknown, f: unknown, bm: unknown, rmap: unknown, cseen: unknown, nf: unknown): unknown {
  const cblks = xaAirFnBlocks(caller);
  const obm = xaBeLeafUbBlkIndex(cblks, 0n, new Map());
  const e0 = xaAirBlkName(xaAirVBlkAt(cblks, 0n));
  return xaBeLeafSpVerifyCwalk([e0], mapPut(new Map(), e0, true), obm, bm, rmap, cseen, cseen, new Map(), nf);
}

export function xaBeLeafSpVerifyCwalk(wl: unknown, vis: unknown, obm: unknown, bm: unknown, rmap: unknown, cseen: unknown, exp: unknown, urecs: unknown, nf: unknown): unknown {
  if ((wl === null)) {
    return (al_bool((al_len(urecs) === al_len(rmap))) && al_bool((al_len(exp) === nf)));
  } else {
    const bn = head(wl);
    const rest = tail(wl);
    if (((!obm.has(bn)) || (!bm.has(bn)) || cseen.has(bn) || exp.has(bn))) {
      return null;
    } else {
      const ob = (obm.get(bn) ?? null);
      const sb = (bm.get(bn) ?? null);
      const ois = xaAirBlkInsts(ob);
      if ((!(al_equal(xaAirBlkParams(sb), xaAirBlkParams(ob))))) {
        return null;
      } else {
        const r = xaBeLeafSpVerifyBlkChain(bn, sb, xaBeLeafRwInstsList(ois, 0n, xaAirVNinsts(ois), null), xaAirBlkTerm(ob), bm, rmap, mapPut(exp, bn, true), urecs);
        if (al_eq(r, sym("fail"))) {
          return null;
        } else {
          const enq = xaBeLeafSpEnqNames(nth(2n, r), rest, vis);
          return xaBeLeafSpVerifyCwalk(head(enq), tail(enq), obm, bm, rmap, cseen, nth(0n, r), nth(1n, r), nf);
        }
      }
    }
  }
}

export function xaBeLeafSpVerifyBlkChain(cn: unknown, cb: unknown, ois: unknown, otm: unknown, bm: unknown, rmap: unknown, exp: unknown, urecs: unknown): unknown {
  const sp = xaBeLeafSpSplitCall(ois, null);
  if ((!(sp === null))) {
    const pre = nth(0n, sp);
    const ci = nth(1n, sp);
    const post = nth(2n, sp);
    const as = xaAirInstArgs(ci);
    const ds = xaAirInstDsts(ci);
    const rec = ((rmap.has(cn) && (!urecs.has(cn))) ? (rmap.get(cn) ?? null) : null);
    if (((rec === null) ||
      (!(al_truthy(xaBeLeafSpInstsEqP(xaAirBlkInsts(cb), pre)))) ||
      (!pairp(ds)) ||
      (!(al_truthy(xaBeLeafSpDstsMatchRetsP(ds, xaAirFnRets(nth(1n, rec)))))) ||
      (!(al_equal(xaBeLeafSpCalleeName(as), al_str(xaAirFnName(nth(1n, rec)))))) ||
      (!(al_equal(tail(as), nth(3n, rec)))) ||
      (nth(4n, rec) === null))) {
      return sym("fail");
    } else {
      const cont = nth(4n, rec);
      const urecs1 = mapPut(urecs, cn, true);
      if (al_eq(cont, sym("no-ret"))) {
        return [exp, urecs1, null];
      } else if (((!stringp(cont)) || (!bm.has(cont)) || exp.has(cont))) {
        return sym("fail");
      } else {
        const jb = (bm.get(cont) ?? null);
        if ((!(al_equal(xaAirBlkParams(jb), xaBeLeafSpDstsParams(ds, null))))) {
          return sym("fail");
        } else {
          return xaBeLeafSpVerifyBlkChain(cont, jb, post, otm, bm, rmap, mapPut(exp, cont, true), urecs1);
        }
      }
    }
  } else {
    const oop = al_str(xaAirTermOp(otm));
    if ((!(al_truthy(xaBeLeafSpInstsEqP(xaAirBlkInsts(cb), ois))))) {
      return sym("fail");
    } else if (al_truthy(xaBeLeafSpTcallOpP(oop))) {
      const rec = ((rmap.has(cn) && (!urecs.has(cn))) ? (rmap.get(cn) ?? null) : null);
      const as = xaAirTermArgs(otm);
      if ((al_truthy(rec) &&
        (nth(4n, rec) === null) &&
        al_equal(xaBeLeafSpCalleeName(as), al_str(xaAirFnName(nth(1n, rec)))) &&
        al_equal(tail(as), nth(3n, rec)))) {
        return [exp, mapPut(urecs, cn, true), null];
      } else {
        return sym("fail");
      }
    } else if ((rmap.has(cn) || (!(al_truthy(xaBeLeafSpRawTermEqP(otm, xaAirBlkTerm(cb))))))) {
      return sym("fail");
    } else {
      return [exp, urecs, xaBeLeafRwRefNames(xaBeLeafIvTermRefs(otm), null)];
    }
  }
}

export function xaBeLeafSpEnqNames(ns: unknown, wl: unknown, vis: unknown): unknown {
  if ((ns === null)) {
    return cons(wl, vis);
  } else if (vis.has(head(ns))) {
    return xaBeLeafSpEnqNames(tail(ns), wl, vis);
  } else {
    return xaBeLeafSpEnqNames(tail(ns), cons(head(ns), wl), mapPut(vis, head(ns), true));
  }
}

/**
 * Splice all reachable module-local helpers from `fn-map` into `fn` bottom-up in reverse topological order (Section
 * 3.7): returns `fn` unchanged when `fn` makes no direct calls, the verified spliced `fn-pre` on success, or nil to
 * decline cleanly on any reachable cycle, cap/effect mismatch, multi-value / `ret-guard`, type mismatch, or oversize DAG.
 */
export function xaBeLeafSpliceHelpers(fn: unknown, fnMap: unknown): unknown {
  if ((!al_truthy(xaBeLeafFnHasCallsP(fn)))) {
    return fn;
  } else if ((fnMap === null)) {
    return null;
  } else {
    const dag = xaBeLeafSpDag(fn, fnMap);
    if (al_eq(dag, sym("fail"))) {
      return null;
    } else {
      const topo = nth(0n, dag);
      const sm = nth(1n, dag);
      const rm = nth(2n, dag);
      const bmR = nth(3n, dag);
      const fm = mapPut(fnMap, al_str(xaAirFnName(fn)), fn);
      if ((!(al_truthy(xaBeLeafSpSizeOkP(topo, sm, rm, bmR, fm))))) {
        return null;
      } else {
        const smap = xaBeLeafSpTopoLoop(topo, sm, bmR, fm, xaBeLeafSpAllNames(topo, fm, null), 0n, new Map());
        if (al_eq(smap, sym("fail"))) {
          return null;
        } else {
          return (smap.get(al_str(xaAirFnName(fn))) ?? null);
        }
      }
    }
  }
}

/**
 * Walk `topo` bottom-up, pruning unreachable blocks of leaf helpers, splicing each caller's reachable callees
 * (already call-free and reachable-pruned in `smap`), and verifying every step.
 */
export function xaBeLeafSpTopoLoop(topo: unknown, sm: unknown, bmR: unknown, fm: unknown, used: unknown, k: unknown, smap: unknown): unknown {
  if ((topo === null)) {
    return smap;
  } else {
    const nm = head(topo);
    const f = (fm.get(nm) ?? null);
    const ss = (sm.get(nm) ?? null);
    const rblks = (bmR.get(nm) ?? null);
    if ((ss === null)) {
      if ((al_len(rblks) < xaAirVNblks(xaAirFnBlocks(f)))) {
        const f1 = xaBeLeafSpBuildFn(f, xaBeLeafSpReachRbsOf(f, rblks));
        if (al_truthy(xaBeLeafSpVerify(f, f1, null))) {
          return xaBeLeafSpTopoLoop(tail(topo), sm, bmR, fm, used, k, mapPut(smap, nm, f1));
        } else {
          return sym("fail");
        }
      } else {
        return xaBeLeafSpTopoLoop(tail(topo), sm, bmR, fm, used, k, mapPut(smap, nm, f));
      }
    } else {
      const r = xaBeLeafSpInlineFn(f, rblks, smap, used, k);
      if (al_eq(r, sym("fail"))) {
        return sym("fail");
      } else {
        return xaBeLeafSpTopoLoop(tail(topo), sm, bmR, fm, used, nth(1n, r), mapPut(smap, nm, nth(0n, r)));
      }
    }
  }
}

