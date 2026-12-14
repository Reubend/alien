// [Alien pure view (ts) | 122 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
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
function al_map_get_or(m: any, k: any, d: any): any { // preserves nil values when key is present
  if (!(m instanceof Map)) throw new TypeError("map-get-or: expected map");
  return m.has(k) ? m.get(k) : d;
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Construct an empty 8-slot HAMT-backed e-graph state vector. */
export function xaoEgEmpty(): unknown {
  return [0n, new Map(), new Map(), new Map(), new Map(), null, new Map(), new Map()];
}

/** Return the next fresh e-node ID counter from an e-graph. */
export function xaoEgNext(eg: readonly unknown[]): bigint {
  return al_at(eg, 0n);
}

/** Return the union-find parent HAMT from an e-graph. */
export function xaoEgUf(eg: readonly unknown[]): XaoIntMap {
  return al_at(eg, 1n);
}

/** Return the node-ID to node-data HAMT from an e-graph. */
export function xaoEgRaw(eg: readonly unknown[]): XaoRawTable {
  return al_at(eg, 2n);
}

/** Return the canonical e-node hash-consing HAMT from an e-graph. */
export function xaoEgHcons(eg: readonly unknown[]): XaoHconsMap {
  return al_at(eg, 3n);
}

/** Return the root class-ID to member node-ID list HAMT from an e-graph. */
export function xaoEgClasses(eg: readonly unknown[]): XaoClassMap {
  return al_at(eg, 4n);
}

/** Return the accumulated proof-edge list recording every union and congruence merge. */
export function xaoEgPedges(eg: readonly unknown[]): readonly (readonly unknown[])[] {
  return al_at(eg, 5n);
}

/** Return the HAMT of node IDs marked reduced by directional rewrites (for extraction tie-breaking). */
export function xaoEgReduced(eg: readonly unknown[]): XaoIntSet {
  return al_at(eg, 6n);
}

/** Return the operator-indexed HAMT mapping op symbols to canonical node IDs for fast e-matching. */
export function xaoEgOpnids(eg: readonly unknown[]): XaoOpnidsMap {
  return al_at(eg, 7n);
}

/** Return the (leaf ...) or (app op args) e-node shape from a node-data record. */
export function xaoNdEnode(nd: readonly unknown[]): unknown {
  return al_at(nd, 0n);
}

/** Return the concrete representative S-expression stored in a node-data record. */
export function xaoNdExpr(nd: readonly unknown[]): unknown {
  return al_at(nd, 1n);
}

/** Return the cached AST size stored in a node-data record. */
export function xaoNdSize(nd: readonly unknown[]): bigint {
  return al_at(nd, 2n);
}

/** Return the cached purity flag stored in a node-data record. */
export function xaoNdPure(nd: readonly unknown[]): unknown {
  return al_at(nd, 3n);
}

/** Follow union-find parent links in the HAMT to find an e-class's canonical root ID. */
export function xaoFind(cid: bigint, uf: XaoIntMap): bigint {
  const par = (uf.get(cid) ?? null);
  if ((par === null)) {
    return cid;
  } else {
    return xaoFind(par, uf);
  }
}

/** Inline fast-path exact list-length check for arities 0..3 (falling back to `xao-list-len-eq`) used heavily during e-matching. */
export function xaoListLenEqFast(xs: unknown, n: bigint): boolean {
  if ((n === 2n)) {
    return (pairp(xs) && (pairp(tail(xs)) && al_bool((tail(tail(xs)) === null))));
  } else if ((n === 1n)) {
    return (pairp(xs) && al_bool((tail(xs) === null)));
  } else if ((n === 3n)) {
    return (
      pairp(xs) &&
      (pairp(tail(xs)) && (pairp(tail(tail(xs))) && al_bool((tail(tail(tail(xs))) === null))))
    );
  } else if ((n === 0n)) {
    return al_bool((xs === null));
  } else {
    return xaoListLenEq(xs, n);
  }
}

/** Return true when every e-class ID in `args` is already a union-find root, letting e-node canonicalization skip list allocation. */
export function xaoCanonArgsSameP(args: XaoIntList, uf: XaoIntMap): boolean {
  if ((args === null)) {
    return true;
  } else if ((!uf.has(head(args)))) {
    return xaoCanonArgsSameP(tail(args), uf);
  } else {
    return null;
  }
}

/** Canonicalize a list of child e-node IDs via union-find lookup. */
export function xaoCanonArgsLoop(args: XaoIntList, uf: XaoIntMap, acc: XaoIntList): XaoIntList {
  if ((args === null)) {
    return reverse(acc);
  } else {
    return xaoCanonArgsLoop(tail(args), uf, cons(xaoFind(head(args), uf), acc));
  }
}

/** Canonicalize common unary and binary nodes in one root pass; retain the original key if nothing changes. */
export function xaoCanonEnode(enode: unknown, uf: XaoIntMap): unknown {
  if ((al_eq(head(enode), sym("leaf")) || (al_len(uf) === 0n))) {
    return enode;
  } else {
    const args = head(tail(tail(enode)));
    if ((args === null)) {
      return enode;
    } else if ((tail(args) === null)) {
      const a = head(args);
      const r = xaoFind(a, uf);
      if ((a === r)) {
        return enode;
      } else {
        return [sym("app"), head(tail(enode)), [r]];
      }
    } else if ((tail(tail(args)) === null)) {
      const a = head(args);
      const b = head(tail(args));
      const ra = xaoFind(a, uf);
      const rb = xaoFind(b, uf);
      if (((a === ra) && (b === rb))) {
        return enode;
      } else {
        return [sym("app"), head(tail(enode)), [ra, rb]];
      }
    } else if (al_truthy(xaoCanonArgsSameP(args, uf))) {
      return enode;
    } else {
      return [sym("app"), head(tail(enode)), xaoCanonArgsLoop(args, uf, null)];
    }
  }
}

/** Reconstruct argument expressions, total AST size, and combined purity from child node IDs. */
export function xaoBuildExprArgs(cids: XaoIntList, rawtbl: XaoRawTable, accExprs: readonly unknown[], accSz: bigint, allPure: unknown): [readonly unknown[], bigint, unknown] {
  if ((cids === null)) {
    return [reverse(accExprs), accSz, allPure];
  } else {
    const nd = (rawtbl.get(head(cids)) ?? null);
    const nsz = xaoNdSize(nd);
    const np = xaoNdPure(nd);
    const nextSz = (((accSz < 0n) || (nsz < 0n)) ? -1n : al_wrap((accSz + nsz)));
    const nextP = (((allPure === null) || (np === null)) ? null : ((al_eq(allPure, sym("lazy")) || al_eq(np, sym("lazy"))) ? sym("lazy") : true));
    return xaoBuildExprArgs(tail(cids), rawtbl, cons(xaoNdExpr(nd), accExprs), nextSz, nextP);
  }
}

/** Build a node-data vector (enode, concrete expr, AST size, purity) for a newly interned e-node. */
export function xaoEnodeToNdata(enode: unknown, rawtbl: XaoRawTable, impureFns: unknown, shadow: XaoShadowSet): readonly unknown[] {
  if (al_eq(head(enode), sym("leaf"))) {
    const v = tail(enode);
    if ((!pairp(v))) {
      return [enode, v, 1n, true];
    } else {
      return [enode, v, -1n, sym("lazy")];
    }
  } else {
    const op = nth(1n, enode);
    const cids = nth(2n, enode);
    const [aexprs, asz, apure] = xaoBuildExprArgs(cids, rawtbl, null, 1n, true);
    const expr = cons(op, aexprs);
    const opPure = (
      (!(apure === null))
        ? (
          (!shadow.has(op))
            ? (
              (!((!(impureFns === null)) && impureFns.has(op)))
                ? al_or(
                  xaoPureOpP(op),
                  () => (
                    (al_eq(op, sym("/")) || al_eq(op, sym("mod")))
                      ? (al_truthy(xaoListLenEqFast(aexprs, 2n)) ? xaoNonzeroIntLitP(head(tail(aexprs))) : null)
                      : null
                  )
                )
                : null
            )
            : null
        )
        : null
    );
    const pure = (al_truthy(opPure) ? apure : null);
    return [enode, expr, asz, pure];
  }
}

/** Register a newly interned operator application node ID in the op-indexed HAMT. */
export function xaoAddOpnid(op: string, nid: bigint, opNids: XaoOpnidsMap): XaoOpnidsMap {
  const old = al_map_get_or(opNids, op, null);
  return mapPut(opNids, op, cons(nid, old));
}

/** Linear-map variant registering an operator node ID during congruence-closure rebuild. */
export function xaoAddOpnidLin(op: string, nid: bigint, opNids: XaoUniqOpnidsMap): XaoUniqOpnidsMap {
  const old = al_map_get_or(opNids, op, null);
  return mapPut(opNids, op, cons(nid, old));
}

/** Allocate a new e-node ID and singleton e-class when hash-consing finds no canonical match. */
export function xaoInternFresh(enode: unknown, cn: unknown, eg: readonly unknown[], impureFns: unknown, shadow: XaoShadowSet): [bigint, readonly unknown[]] {
  const nid = xaoEgNext(eg);
  const nd = xaoEnodeToNdata(enode, xaoEgRaw(eg), impureFns, shadow);
  const nraw = mapPut(xaoEgRaw(eg), nid, nd);
  const nhc = mapPut(xaoEgHcons(eg), cn, nid);
  const ncls = mapPut(xaoEgClasses(eg), nid, [nid]);
  const nop = (
    al_eq(head(enode), sym("app"))
      ? xaoAddOpnid(nth(1n, enode), nid, xaoEgOpnids(eg))
      : xaoEgOpnids(eg)
  );
  const neg = [al_wrap((nid + 1n)), xaoEgUf(eg), nraw, nhc, ncls, xaoEgPedges(eg), xaoEgReduced(eg), nop];
  return [nid, neg];
}

/** Reuse an existing hash-consed node ID, or link a congruent concrete term with a 'cong proof edge. */
export function xaoInternExisting(enode: unknown, oldnid: bigint, eg: readonly unknown[], impureFns: unknown, shadow: XaoShadowSet): [bigint, readonly unknown[]] {
  if (al_eq(head(enode), sym("leaf"))) {
    return [oldnid, eg];
  } else {
    const rawtbl = xaoEgRaw(eg);
    const oldnd = (rawtbl.get(oldnid) ?? null);
    if (al_equal(xaoNdEnode(oldnd), enode)) {
      return [oldnid, eg];
    } else {
      const nd = xaoEnodeToNdata(enode, rawtbl, impureFns, shadow);
      if (al_equal(xaoNdExpr(oldnd), xaoNdExpr(nd))) {
        return [oldnid, eg];
      } else {
        const nid = xaoEgNext(eg);
        const uf = xaoEgUf(eg);
        const root = xaoFind(oldnid, uf);
        const nuf = mapPut(uf, nid, root);
        const nraw = mapPut(rawtbl, nid, nd);
        const edge = [nid, oldnid, sym("cong"), null, null];
        const npf = cons(edge, xaoEgPedges(eg));
        const neg = [
          al_wrap((nid + 1n)),
          nuf,
          nraw,
          xaoEgHcons(eg),
          xaoEgClasses(eg),
          npf,
          xaoEgReduced(eg),
          xaoEgOpnids(eg)
        ];
        return [nid, neg];
      }
    }
  }
}

/** Hash-cons an e-node into the e-graph, recording a congruence proof edge when shapes differ. */
export function xaoInternRaw(enode: unknown, eg: readonly unknown[], impureFns: unknown, shadow: XaoShadowSet): [bigint, readonly unknown[]] {
  const cn = xaoCanonEnode(enode, xaoEgUf(eg));
  const hit = al_map_get_or(xaoEgHcons(eg), cn, -1n);
  if ((hit >= 0n)) {
    return xaoInternExisting(enode, hit, eg, impureFns, shadow);
  } else {
    return xaoInternFresh(enode, cn, eg, impureFns, shadow);
  }
}

/** Recognize scoping, control, quoting, and mutation forms kept as opaque leaves inside the e-graph. */
export function xaoSpecialOpaqueHeadP(sym_2: unknown): unknown {
  switch (sym_2) {
    case sym("quote"):
    {
      return true;
    }
    case sym("quasiquote"):
    {
      return true;
    }
    case sym("unquote"):
    {
      return true;
    }
    case sym("unquote-splicing"):
    {
      return true;
    }
    case sym("let"):
    {
      return true;
    }
    case sym("par-let"):
    {
      return true;
    }
    case sym("let*"):
    {
      return true;
    }
    case sym("->>"):
    {
      return true;
    }
    case sym("pack-dyn"):
    {
      return true;
    }
    case sym("future"):
    {
      return true;
    }
    case sym("lambda"):
    {
      return true;
    }
    case sym("mv-let"):
    {
      return true;
    }
    case sym("bind"):
    {
      return true;
    }
    case sym("match"):
    {
      return true;
    }
    case sym("recv-match"):
    {
      return true;
    }
    case sym("if-some"):
    {
      return true;
    }
    case sym("when-some"):
    {
      return true;
    }
    case sym("if-match"):
    {
      return true;
    }
    case sym("when-match"):
    {
      return true;
    }
    case sym("with-arena"):
    {
      return true;
    }
    case sym("module"):
    {
      return true;
    }
    case sym("import"):
    {
      return true;
    }
    case sym("cond"):
    {
      return true;
    }
    case sym("case"):
    {
      return true;
    }
    case sym("progn"):
    {
      return true;
    }
    case sym("while"):
    {
      return true;
    }
    case sym("catch-return"):
    {
      return true;
    }
    case sym("return-val"):
    {
      return true;
    }
    case sym("setq"):
    {
      return true;
    }
    case sym("defvar"):
    {
      return true;
    }
    default:
    {
      return null;
    }
  }
}

/** Recursively intern a list of argument expressions into the e-graph. */
export function xaoAddExprList(args: unknown, eg: unknown, impureFns: unknown, shadow: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return [reverse(acc), eg];
  } else {
    const [cid, eg1] = xaoAddExpr(head(args), eg, impureFns, shadow);
    return xaoAddExprList(tail(args), eg1, impureFns, shadow, cons(cid, acc));
  }
}

/** Lower a concrete S-expression bottom-up into e-nodes, stopping at opaque or shadowed heads. */
export function xaoAddExpr(expr: unknown, eg: unknown, impureFns: unknown, shadow: unknown): unknown {
  if (((!pairp(expr)) ||
    (!symbolp(head(expr))) ||
    (!al_truthy(xaoProperListP(expr))) ||
    al_truthy(xaoSpecialOpaqueHeadP(head(expr))) ||
    shadow.has(head(expr)))) {
    return xaoInternRaw(cons(sym("leaf"), expr), eg, impureFns, shadow);
  } else {
    const op = head(expr);
    const args = tail(expr);
    const [cids, eg1] = xaoAddExprList(args, eg, impureFns, shadow, null);
    return xaoInternRaw([sym("app"), op, cids], eg1, impureFns, shadow);
  }
}

/** Link distinct, already resolved roots without repeating union-find lookups. Keep the lowest root ID. */
export function xaoUnionRoots(r1: bigint, r2: bigint, edge: unknown, eg: readonly unknown[]): readonly unknown[] {
  const uf = xaoEgUf(eg);
  const nuf = ((r1 < r2) ? mapPut(uf, r2, r1) : mapPut(uf, r1, r2));
  const npf = cons(edge, xaoEgPedges(eg));
  return [
    xaoEgNext(eg),
    nuf,
    xaoEgRaw(eg),
    xaoEgHcons(eg),
    xaoEgClasses(eg),
    npf,
    xaoEgReduced(eg),
    xaoEgOpnids(eg)
  ];
}

/** Merge congruent nodes unless an earlier merge in the same batch already linked their roots. */
export function xaoUnion(u: bigint, v: bigint, edge: unknown, eg: readonly unknown[]): readonly unknown[] {
  const uf = xaoEgUf(eg);
  const r1 = xaoFind(u, uf);
  const r2 = xaoFind(v, uf);
  if ((r1 === r2)) {
    return eg;
  } else {
    return xaoUnionRoots(r1, r2, edge, eg);
  }
}

/**
 * Congruence closure rebuild (HAMT-accelerated, 100% tail-recursive)
 * Compress all union-find parent pointers directly to their canonical roots after congruence closure.
 */
export function xaoFlattenUfLoop(keys: XaoIntList, uf: XaoIntMap, acc: XaoUniqIntMap): XaoUniqIntMap {
  if ((keys === null)) {
    return acc;
  } else {
    const k = head(keys);
    const r = xaoFind(k, uf);
    if ((k === r)) {
      return xaoFlattenUfLoop(tail(keys), uf, acc);
    } else {
      return xaoFlattenUfLoop(tail(keys), uf, mapPut(acc, k, r));
    }
  }
}

/** Enqueue a congruence merge pair when two colliding canonical e-nodes belong to different classes. */
export function xaoMaybeQueueMerge(kept: bigint, dup: bigint, uf: XaoIntMap, merges: readonly [bigint, bigint][]): readonly [bigint, bigint][] {
  const r1 = xaoFind(kept, uf);
  const r2 = xaoFind(dup, uf);
  if ((r1 === r2)) {
    return merges;
  } else {
    return cons(cons(kept, dup), merges);
  }
}

/**
 * Re-canonicalize old keys, propagating reduced flags and collecting collisions in the same order.
 * Resolving a previously resolved child is equivalent because unions only link roots.
 */
export function xaoRebuildScanLoop(keys: readonly unknown[], oldhc: XaoHconsMap, uf: XaoIntMap, newhc: XaoUniqHconsMap, merges: readonly [bigint, bigint][], red: XaoIntSet): [XaoHconsMap, readonly [bigint, bigint][], XaoIntSet] {
  if ((keys === null)) {
    return [newhc, merges, red];
  } else {
    const k = head(keys);
    const nid = (oldhc.get(k) ?? null);
    const cn = xaoCanonEnode(k, uf);
    const hit = (newhc.get(cn) ?? null);
    if ((hit === null)) {
      return xaoRebuildScanLoop(tail(keys), oldhc, uf, mapPut(newhc, cn, nid), merges, red);
    } else if ((nid < hit)) {
      const newhc2: XaoUniqHconsMap = mapPut(newhc, cn, nid);
      const nred = (red.has(hit) ? mapPut(red, nid, true) : red);
      const nmerges = xaoMaybeQueueMerge(nid, hit, uf, merges);
      return xaoRebuildScanLoop(tail(keys), oldhc, uf, newhc2, nmerges, nred);
    } else {
      const nred = (red.has(nid) ? mapPut(red, hit, true) : red);
      const nmerges = xaoMaybeQueueMerge(hit, nid, uf, merges);
      return xaoRebuildScanLoop(tail(keys), oldhc, uf, newhc, nmerges, nred);
    }
  }
}

/** Union every colliding node pair discovered during rebuild with an explicit 'cong proof edge. */
export function xaoApplyCongMerges(merges: readonly [bigint, bigint][], eg: readonly unknown[]): readonly unknown[] {
  if ((merges === null)) {
    return eg;
  } else {
    const mp = head(merges);
    const u = mp[0];
    const v = mp[1];
    const edge = [u, v, sym("cong"), null, null];
    const eg1 = xaoUnion(u, v, edge, eg);
    return xaoApplyCongMerges(tail(merges), eg1);
  }
}

/** Rebuild class and operator buckets directly from canonical keys, keeping their member order. */
export function xaoBuildClassesLoop(keys: readonly unknown[], hc: XaoHconsMap, uf: XaoIntMap, cls: XaoUniqClassMap, opnids: XaoUniqOpnidsMap): [XaoClassMap, XaoOpnidsMap] {
  if ((keys === null)) {
    return [cls, opnids];
  } else {
    const k = head(keys);
    const nid = (hc.get(k) ?? null);
    const cid = xaoFind(nid, uf);
    const oldC = (cls.get(cid) ?? null);
    const ncls: XaoUniqClassMap = mapPut(cls, cid, cons(nid, oldC));
    const nop: XaoUniqOpnidsMap = (al_eq(head(k), sym("app")) ? xaoAddOpnidLin(head(tail(k)), nid, opnids) : opnids);
    return xaoBuildClassesLoop(tail(keys), hc, uf, ncls, nop);
  }
}

/** Restore e-graph hash-cons and congruence invariants iteratively until no new merges occur. */
export function xaoRebuild(eg: readonly unknown[]): readonly unknown[] {
  const uf = xaoEgUf(eg);
  const hc = xaoEgHcons(eg);
  const rawtbl = xaoEgRaw(eg);
  const [newhc, merges, nred] = xaoRebuildScanLoop(mapKeys(hc), hc, uf, new Map(), null, xaoEgReduced(eg));
  const eg1 = [xaoEgNext(eg), uf, rawtbl, newhc, xaoEgClasses(eg), xaoEgPedges(eg), nred, xaoEgOpnids(eg)];
  if ((!(merges === null))) {
    return xaoRebuild(xaoApplyCongMerges(merges, eg1));
  } else {
    const flatuf = xaoFlattenUfLoop(mapKeys(uf), uf, new Map());
    const [ncls, nop] = xaoBuildClassesLoop(mapKeys(newhc), newhc, flatuf, new Map(), new Map());
    return [xaoEgNext(eg1), flatuf, rawtbl, newhc, ncls, xaoEgPedges(eg1), nred, nop];
  }
}

/**
 * E-matching (op-indexed via HAMT op-nids!)
 * Bind or unify a pattern variable against an e-class ID during e-matching.
 */
export function xaoEmatchPvar(v: string, cid: bigint, env: XaoSymIntMap): readonly XaoSymIntMap[] {
  const hit = (env.get(v) ?? null);
  if ((hit === null)) {
    return [mapPut(env, v, cid)];
  } else if ((hit === cid)) {
    return [env];
  } else {
    return null;
  }
}

/** Match a literal leaf pattern against an e-class via hash-cons lookup. */
export function xaoEmatchPlit(val: unknown, cid: bigint, env: XaoSymIntMap, eg: readonly unknown[]): readonly XaoSymIntMap[] {
  const hit = al_map_get_or(xaoEgHcons(eg), cons(sym("leaf"), val), -1n);
  if ((hit < 0n)) {
    return null;
  } else if ((xaoFind(hit, xaoEgUf(eg)) === cid)) {
    return [env];
  } else {
    return null;
  }
}

/** Extend a list of partial match environments against one argument pattern and child e-class. */
export function xaoEmatchArgEnvs(pat: unknown, cid: bigint, envs: readonly XaoSymIntMap[], eg: readonly unknown[], acc: readonly XaoSymIntMap[]): readonly XaoSymIntMap[] {
  if ((envs === null)) {
    return acc;
  } else {
    const hits = xaoEmatchPat(pat, cid, head(envs), eg);
    return xaoEmatchArgEnvs(pat, cid, tail(envs), eg, xaoRevAppend(hits, acc));
  }
}

/** E-match a sequence of argument patterns against an e-node's child e-classes. */
export function xaoEmatchArgs(pats: readonly unknown[], cids: XaoIntList, envs: readonly XaoSymIntMap[], eg: readonly unknown[]): readonly XaoSymIntMap[] {
  if (((pats === null) && (cids === null))) {
    return envs;
  } else if (((pats === null) || (cids === null) || (envs === null))) {
    return null;
  } else if ((tail(envs) === null)) {
    const pat = head(pats);
    const tag = head(pat);
    const env = head(envs);
    const uf = xaoEgUf(eg);
    const rc = xaoFind(head(cids), uf);
    if (al_eq(tag, sym("pvar"))) {
      const v = tail(pat);
      const hit = (env.get(v) ?? null);
      if ((hit === null)) {
        return xaoEmatchArgs(tail(pats), tail(cids), [mapPut(env, v, rc)], eg);
      } else if ((hit === rc)) {
        return xaoEmatchArgs(tail(pats), tail(cids), envs, eg);
      } else {
        return null;
      }
    } else if (al_eq(tag, sym("plit"))) {
      const hit = al_map_get_or(xaoEgHcons(eg), cons(sym("leaf"), tail(pat)), -1n);
      if (((hit >= 0n) && (xaoFind(hit, uf) === rc))) {
        return xaoEmatchArgs(tail(pats), tail(cids), envs, eg);
      } else {
        return null;
      }
    } else {
      const nenvs = xaoEmatchPat(pat, rc, env, eg);
      return xaoEmatchArgs(tail(pats), tail(cids), nenvs, eg);
    }
  } else {
    const rc = xaoFind(head(cids), xaoEgUf(eg));
    const nenvs = xaoEmatchArgEnvs(head(pats), rc, envs, eg, null);
    return xaoEmatchArgs(tail(pats), tail(cids), nenvs, eg);
  }
}

/** Scan member e-nodes of an e-class matching a nested operator application pattern. */
export function xaoEmatchAppNids(op: string, pargs: readonly unknown[], parglen: bigint, nids: XaoIntList, env: XaoSymIntMap, eg: readonly unknown[], acc: readonly XaoSymIntMap[]): readonly XaoSymIntMap[] {
  if ((nids === null)) {
    return acc;
  } else {
    const nid = head(nids);
    const enode = xaoNdEnode((xaoEgRaw(eg).get(nid) ?? null));
    if ((al_eq(head(enode), sym("app")) &&
      al_eq(nth(1n, enode), op) &&
      al_truthy(xaoListLenEqFast(nth(2n, enode), parglen)))) {
      const hits = xaoEmatchArgs(pargs, nth(2n, enode), [env], eg);
      return xaoEmatchAppNids(op, pargs, parglen, tail(nids), env, eg, xaoRevAppend(hits, acc));
    } else {
      return xaoEmatchAppNids(op, pargs, parglen, tail(nids), env, eg, acc);
    }
  }
}

/** E-match a compiled pattern node against an e-class, returning all consistent variable bindings. */
export function xaoEmatchPat(pat: unknown, cid: bigint, env: XaoSymIntMap, eg: readonly unknown[]): readonly XaoSymIntMap[] {
  const tag = head(pat);
  if (al_eq(tag, sym("pvar"))) {
    return xaoEmatchPvar(tail(pat), cid, env);
  } else if (al_eq(tag, sym("plit"))) {
    return xaoEmatchPlit(tail(pat), cid, env, eg);
  } else if (al_eq(tag, sym("papp"))) {
    const op = head(tail(pat));
    const pargs = head(tail(tail(pat)));
    const nids = al_map_get_or(xaoEgClasses(eg), cid, null);
    if ((nids === null)) {
      return null;
    } else {
      return xaoEmatchAppNids(op, pargs, xaoProperListLen(pargs), nids, env, eg, null);
    }
  } else {
    return null;
  }
}

/** Look up existing canonical e-class IDs for every argument of a candidate RHS pattern. */
export function xaoRhsResolveArgs(pats: readonly unknown[], env: XaoSymIntMap, eg: readonly unknown[], acc: XaoIntList): [boolean, XaoIntList] {
  if ((pats === null)) {
    return cons(true, reverse(acc));
  } else {
    const rc = xaoRhsResolve(head(pats), env, eg);
    if ((rc === null)) {
      return cons(null, null);
    } else {
      return xaoRhsResolveArgs(tail(pats), env, eg, cons(rc, acc));
    }
  }
}

/** Check whether a matched rewrite's RHS already exists in the e-graph so redundant matches are skipped. */
export function xaoRhsResolve(repl: unknown, env: XaoSymIntMap, eg: readonly unknown[]): unknown {
  const tag = head(repl);
  if (al_eq(tag, sym("pvar"))) {
    const c = al_map_get_or(env, tail(repl), -1n);
    if ((c < 0n)) {
      return null;
    } else {
      return xaoFind(c, xaoEgUf(eg));
    }
  } else if (al_eq(tag, sym("plit"))) {
    const hit = al_map_get_or(xaoEgHcons(eg), cons(sym("leaf"), tail(repl)), -1n);
    if ((hit < 0n)) {
      return null;
    } else {
      return xaoFind(hit, xaoEgUf(eg));
    }
  } else if (al_eq(tag, sym("papp"))) {
    const ra = xaoRhsResolveArgs(nth(2n, repl), env, eg, null);
    if ((ra[0] === null)) {
      return null;
    } else {
      const hit = al_map_get_or(xaoEgHcons(eg), [sym("app"), nth(1n, repl), ra[1]], -1n);
      if ((hit < 0n)) {
        return null;
      } else {
        return xaoFind(hit, xaoEgUf(eg));
      }
    }
  } else {
    return null;
  }
}

/** Match record: (vec cid env pat repl rname dir is-bidi pure-vars int-reqs) */
export function xaoQueueEnvs(envs: unknown, cid: unknown, pat: unknown, repl: unknown, rname: unknown, dir: unknown, isBidi: unknown, pureVars: unknown, reqs: unknown, eg: unknown, acc: unknown): unknown {
  if ((envs === null)) {
    return acc;
  } else {
    const env = head(envs);
    const rcid = xaoRhsResolve(repl, env, eg);
    if (((!(rcid === null)) && (rcid === cid))) {
      return xaoQueueEnvs(tail(envs), cid, pat, repl, rname, dir, isBidi, pureVars, reqs, eg, acc);
    } else {
      const m = [cid, env, pat, repl, rname, dir, isBidi, pureVars, reqs];
      return xaoQueueEnvs(tail(envs), cid, pat, repl, rname, dir, isBidi, pureVars, reqs, eg, cons(m, acc));
    }
  }
}

/** Run e-matching from every op-indexed root e-node matching a law's top-level operator. */
export function xaoEmatchRootNids(nids: unknown, pargs: unknown, parglen: unknown, pat: unknown, repl: unknown, rname: unknown, dir: unknown, isBidi: unknown, pureVars: unknown, reqs: unknown, emptyEnv: unknown, eg: unknown, acc: unknown): unknown {
  if ((nids === null)) {
    return acc;
  } else {
    const nid = head(nids);
    const enode = xaoNdEnode((xaoEgRaw(eg).get(nid) ?? null));
    const args = head(tail(tail(enode)));
    if (al_truthy(xaoListLenEqFast(args, parglen))) {
      const cid = xaoFind(nid, xaoEgUf(eg));
      const envs = xaoEmatchArgs(pargs, args, [emptyEnv], eg);
      const nacc = xaoQueueEnvs(envs, cid, pat, repl, rname, dir, isBidi, pureVars, reqs, eg, acc);
      return xaoEmatchRootNids(tail(nids), pargs, parglen, pat, repl, rname, dir, isBidi, pureVars, reqs, emptyEnv, eg, nacc);
    } else {
      return xaoEmatchRootNids(tail(nids), pargs, parglen, pat, repl, rname, dir, isBidi, pureVars, reqs, emptyEnv, eg, acc);
    }
  }
}

/** Collect non-redundant matches, skipping unavailable heads or literals before scanning e-classes. */
export function xaoEmatchRuleDir(dr: readonly unknown[], emptyEnv: XaoSymIntMap, eg: readonly unknown[], shadow: XaoShadowSet): readonly (readonly unknown[])[] {
  const pat = al_at(dr, 2n);
  const tag = head(pat);
  const hc = xaoEgHcons(eg);
  const repl = al_at(dr, 3n);
  if (al_eq(tag, sym("papp"))) {
    const nids = (xaoEgOpnids(eg).get(head(tail(pat))) ?? null);
    if (((nids === null) ||
      (!(al_truthy(xaoAllMatchLiteralsP(al_at(dr, 10n), hc)))) ||
      (!(al_truthy(xaoMatchHeadsPresentP(al_at(dr, 11n), xaoEgOpnids(eg))))) ||
      al_truthy(xaoPatUsesShadowP(pat, shadow)) ||
      al_truthy(xaoPatUsesShadowP(repl, shadow)))) {
      return null;
    } else {
      return xaoEmatchRootNids(nids, head(tail(tail(pat))), al_at(dr, 9n), pat, repl, al_at(dr, 4n), al_at(dr, 5n), al_at(dr, 6n), al_at(dr, 7n), al_at(dr, 8n), emptyEnv, eg, null);
    }
  } else if (al_eq(tag, sym("plit"))) {
    const hit = (hc.get(cons(sym("leaf"), tail(pat))) ?? null);
    if (((hit === null) ||
      al_truthy(xaoPatUsesShadowP(pat, shadow)) ||
      al_truthy(xaoPatUsesShadowP(repl, shadow)))) {
      return null;
    } else {
      const cid = xaoFind(hit, xaoEgUf(eg));
      return xaoQueueEnvs([emptyEnv], cid, pat, repl, al_at(dr, 4n), al_at(dr, 5n), al_at(dr, 6n), al_at(dr, 7n), al_at(dr, 8n), eg, null);
    }
  } else {
    return null;
  }
}

/** Detect symmetric binary commutativity laws (op x y) <-> (op y x) to avoid redundant backward matching. */
export function xaoCommSwapP(lhs: unknown, rhs: unknown): boolean {
  if ((!(al_eq(head(lhs), sym("papp")) &&
    al_eq(head(rhs), sym("papp")) &&
    al_eq(nth(1n, lhs), nth(1n, rhs))))) {
    return null;
  } else {
    const la = nth(2n, lhs);
    const ra = nth(2n, rhs);
    return (
      al_truthy(xaoListLenEqFast(la, 2n))
        ? (
          al_truthy(xaoListLenEqFast(ra, 2n))
            ? (
              al_eq(head(nth(0n, la)), sym("pvar")) &&
              (
                al_eq(head(nth(1n, la)), sym("pvar")) &&
                (al_equal(nth(0n, la), nth(1n, ra)) && al_equal(nth(1n, la), nth(0n, ra)))
              )
            )
            : null
        )
        : null
    );
  }
}

/**
 * Pre-indexed law bundle (vec 'law-idx op-rules lit-rules rel-ops law-map empty-map):
 * eliminates O(|laws|) scans per saturation iteration while preserving exact rule order.
 */
export function xaoRuleTier(isBidi: boolean, lsz: bigint, rsz: bigint): bigint {
  if ((!al_truthy(isBidi))) {
    return 1n;
  } else if ((rsz <= lsz)) {
    return 2n;
  } else {
    return 3n;
  }
}

/**
 * Record cheap atomic literal keys that must exist before an application pattern can match.
 * Leave compound literals to the matcher so a precheck cannot force a deep structural lookup.
 */
export function xaoDirLiteralKeys(pats: readonly unknown[], acc: readonly unknown[]): readonly unknown[] {
  if ((pats === null)) {
    return acc;
  } else {
    const p = head(pats);
    switch (head(p)) {
      case sym("plit"):
      {
        const v = tail(p);
        return xaoDirLiteralKeys(tail(pats), (
          (symbolp(v) || numberp(v) || (v === null) || al_eq(v, true))
            ? cons(cons(sym("leaf"), v), acc)
            : acc
        ));
      }
      case sym("papp"):
      {
        return xaoDirLiteralKeys(tail(pats), xaoDirLiteralKeys(head(tail(tail(p))), acc));
      }
      default:
      {
        return xaoDirLiteralKeys(tail(pats), acc);
      }
    }
  }
}

/** A missing literal prevents all matches; present literals still need the normal class and shadow checks. */
export function xaoAllMatchLiteralsP(keys: readonly unknown[], hc: XaoHconsMap): boolean {
  return ((keys === null) ? true : (hc.has(head(keys)) ? xaoAllMatchLiteralsP(tail(keys), hc) : null));
}

/** Record operators required by nested application patterns, not heads from the replacement. */
// local
function xaoDirMatchHeads(pats: readonly unknown[], acc: XaoSymList): XaoSymList {
  if ((pats === null)) {
    return acc;
  } else {
    const p = head(pats);
    if (al_eq(head(p), sym("papp"))) {
      return xaoDirMatchHeads(tail(pats), xaoDirMatchHeads(head(tail(tail(p))), cons(head(tail(p)), acc)));
    } else {
      return xaoDirMatchHeads(tail(pats), acc);
    }
  }
}

/** A nested application cannot match unless its head occurs in some canonical e-node. */
// local
function xaoMatchHeadsPresentP(heads: XaoSymList, opnids: XaoOpnidsMap): boolean {
  return (
    (heads === null)
      ? true
      : (opnids.has(head(heads)) ? xaoMatchHeadsPresentP(tail(heads), opnids) : null)
  );
}

/** Pack one directed rewrite rule with its precomputed arity, literal keys and nested heads. */
export function xaoMakeDirRule(ridx: bigint, tier: bigint, pat: unknown, repl: unknown, rname: string, dir: string, isBidi: boolean, pureVars: XaoSymList, reqs: XaoReqList): readonly unknown[] {
  const pargs = (al_eq(head(pat), sym("papp")) ? head(tail(tail(pat))) : null);
  return [
    ridx,
    tier,
    pat,
    repl,
    rname,
    dir,
    isBidi,
    pureVars,
    reqs,
    xaoProperListLen(pargs),
    xaoDirLiteralKeys(pargs, null),
    xaoDirMatchHeads(pargs, null)
  ];
}

/** Insert a directed rule into the operator-keyed map (for `'papp` patterns) or literal-rule list (for `'plit` patterns) and mark its head op relevant. */
export function xaoIndexAddDr(dr: readonly unknown[], opRules: XaoOpRulesMap, litRules: readonly (readonly unknown[])[], relOps: XaoSymSet): [XaoOpRulesMap, readonly (readonly unknown[])[], XaoSymSet] {
  const pat = al_at(dr, 2n);
  const tag = head(pat);
  if (al_eq(tag, sym("papp"))) {
    const op = nth(1n, pat);
    const old = al_map_get_or(opRules, op, null);
    return [mapPut(opRules, op, cons(dr, old)), litRules, mapPut(relOps, op, true)];
  } else if (al_eq(tag, sym("plit"))) {
    return [opRules, cons(dr, litRules), relOps];
  } else {
    return [opRules, litRules, relOps];
  }
}

/** Reverse every bucket list in `src` into `dst` so indexed rules stay in original declaration order. */
/** @unique dst: (!map k (list v)), -> (!map k (list v)) */
export function xaoReverseMapLists<K, V>(ks: readonly K[], src: ReadonlyMap<K, readonly V[]>, dst: ReadonlyMap<K, readonly V[]>): ReadonlyMap<K, readonly V[]> {
  if ((ks === null)) {
    return dst;
  } else {
    const key = head(ks);
    return xaoReverseMapLists(tail(ks), src, mapPut(dst, key, reverse(al_map_get_or(src, key, null))));
  }
}

/**
 * Seed the relevant-operator map with the constant-foldable fixnum ops (`fx+`, `fx-`, `fx*`) so pure fixnum
 * arithmetic always enters the e-graph.
 */
export function xaoAddCfOps(m: XaoSymSet): XaoSymSet {
  return mapPut(mapPut(mapPut(m, sym("fx+"), true), sym("fx-"), true), sym("fx*"), true);
}

/** Compile parsed laws into forward and (for non-swap bidirectional laws) backward directed rules indexed by head operator and law name. */
export function xaoBuildLawIndexLoop(laws: readonly (readonly unknown[])[], ridx: bigint, opRules: XaoOpRulesMap, litRules: readonly (readonly unknown[])[], relOps: XaoSymSet, lawMap: XaoUniqLawMap): readonly unknown[] {
  if ((laws === null)) {
    const revOp = xaoReverseMapLists(mapKeys(opRules), opRules, new Map());
    return [sym("law-idx"), revOp, reverse(litRules), xaoAddCfOps(relOps), lawMap, new Map()];
  } else {
    const law = head(laws);
    const rname = xaoLawName(law);
    const isBidi = xaoLawBidi(law);
    const lhs = xaoLawLhs(law);
    const rhs = xaoLawRhs(law);
    const lsz = xaoLawLhsSz(law);
    const rsz = xaoLawRhsSz(law);
    const lm1: XaoUniqLawMap = mapPut(lawMap, rname, law);
    const drFwd = xaoMakeDirRule(ridx, xaoRuleTier(isBidi, lsz, rsz), lhs, rhs, rname, sym("fwd"), isBidi, xaoLawFwdPure(law), xaoLawFwdReqs(law));
    const [or1, lr1, ro1] = xaoIndexAddDr(drFwd, opRules, litRules, relOps);
    if ((al_truthy(isBidi) && (!(al_truthy(xaoCommSwapP(lhs, rhs)))))) {
      const drBwd = xaoMakeDirRule(al_wrap((ridx + 1n)), xaoRuleTier(true, rsz, lsz), rhs, lhs, rname, sym("bwd"), true, xaoLawBwdPure(law), xaoLawBwdReqs(law));
      const [or2, lr2, ro2] = xaoIndexAddDr(drBwd, or1, lr1, ro1);
      return xaoBuildLawIndexLoop(tail(laws), al_wrap((ridx + 2n)), or2, lr2, ro2, lm1);
    } else {
      return xaoBuildLawIndexLoop(tail(laws), al_wrap((ridx + 2n)), or1, lr1, ro1, lm1);
    }
  }
}

/** Build the `'law-idx` dispatch structure indexing all active laws by head operator, literal patterns, relevant ops, and name. */
export function xaoBuildLawIndex(laws: readonly (readonly unknown[])[]): readonly unknown[] {
  return xaoBuildLawIndexLoop(laws, 0n, new Map(), null, new Map(), new Map());
}

/** Return `laws` unchanged if already indexed as a `'law-idx` vector, otherwise build the index on demand. */
export function xaoEnsureLawIndex(laws: unknown): readonly unknown[] {
  if ((vecp(laws) && al_eq(al_at(laws, 0n), sym("law-idx")))) {
    return laws;
  } else {
    return xaoBuildLawIndex(laws);
  }
}

/** Merge two rule-index-sorted directed-rule lists while preserving deterministic declaration order across operators. */
export function xaoMergeTwoDr(a: readonly (readonly unknown[])[], b: readonly (readonly unknown[])[], acc: readonly (readonly unknown[])[]): readonly (readonly unknown[])[] {
  if ((a === null)) {
    return xaoRevAppend(acc, b);
  } else if ((b === null)) {
    return xaoRevAppend(acc, a);
  } else if ((al_at(head(a), 0n) < al_at(head(b), 0n))) {
    return xaoMergeTwoDr(tail(a), b, cons(head(a), acc));
  } else {
    return xaoMergeTwoDr(a, tail(b), cons(head(b), acc));
  }
}

/** K-way fold that merges active per-operator directed-rule lists into one index-ordered stream. */
export function xaoMergeDrLists(lists: readonly (readonly (readonly unknown[])[])[], acc: readonly (readonly unknown[])[]): readonly (readonly unknown[])[] {
  if ((lists === null)) {
    return acc;
  } else {
    return xaoMergeDrLists(tail(lists), xaoMergeTwoDr(acc, head(lists), null));
  }
}

/** Gather directed-rule buckets for unshadowed operators actually present in the current e-graph. */
export function xaoCollectActiveDrLists(ops: XaoSymList, opRules: XaoOpRulesMap, shadow: XaoShadowSet, acc: readonly (readonly (readonly unknown[])[])[]): readonly (readonly (readonly unknown[])[])[] {
  if ((ops === null)) {
    return acc;
  } else {
    const op = head(ops);
    if (shadow.has(op)) {
      return xaoCollectActiveDrLists(tail(ops), opRules, shadow, acc);
    } else {
      const rs = al_map_get_or(opRules, op, null);
      if ((rs === null)) {
        return xaoCollectActiveDrLists(tail(ops), opRules, shadow, acc);
      } else {
        return xaoCollectActiveDrLists(tail(ops), opRules, shadow, cons(rs, acc));
      }
    }
  }
}

/** Run e-matching over the active directed rules and bucket hits into shrinking (tier 1), neutral (tier 2), and expanding (tier 3) priority queues. */
export function xaoMatchActiveDrs(drs: unknown, emptyEnv: unknown, eg: unknown, shadow: unknown, t1: unknown, t2: unknown, t3: unknown): unknown {
  if ((drs === null)) {
    if (((t1 === null) && (t2 === null) && (t3 === null))) {
      return null;
    } else {
      return xaoRevAppend(t1, xaoRevAppend(t2, reverse(t3)));
    }
  } else {
    const dr = head(drs);
    const tier = al_at(dr, 1n);
    const hits = xaoEmatchRuleDir(dr, emptyEnv, eg, shadow);
    if ((hits === null)) {
      return xaoMatchActiveDrs(tail(drs), emptyEnv, eg, shadow, t1, t2, t3);
    } else if ((tier === 1n)) {
      return xaoMatchActiveDrs(tail(drs), emptyEnv, eg, shadow, xaoRevAppend(hits, t1), t2, t3);
    } else if ((tier === 2n)) {
      return xaoMatchActiveDrs(tail(drs), emptyEnv, eg, shadow, t1, xaoRevAppend(hits, t2), t3);
    } else {
      return xaoMatchActiveDrs(tail(drs), emptyEnv, eg, shadow, t1, t2, xaoRevAppend(hits, t3));
    }
  }
}

/** Collect all tiered e-graph rewrite matches for the current iteration using only literal rules and unshadowed operators present in `eg`. */
export function xaoCollectMatchesIndexed(lawIdx: unknown, eg: unknown, shadow: unknown): unknown {
  const opRules = al_at(lawIdx, 1n);
  const litRules = al_at(lawIdx, 2n);
  const emptyEnv = al_at(lawIdx, 5n);
  const rlists0 = ((litRules === null) ? null : [litRules]);
  const rlists = xaoCollectActiveDrLists(mapKeys(xaoEgOpnids(eg)), opRules, shadow, rlists0);
  if ((rlists === null)) {
    return null;
  } else if ((tail(rlists) === null)) {
    return xaoMatchActiveDrs(head(rlists), emptyEnv, eg, shadow, null, null, null);
  } else {
    const merged = xaoMergeDrLists(tail(rlists), head(rlists));
    return xaoMatchActiveDrs(merged, emptyEnv, eg, shadow, null, null, null);
  }
}

/** Concretize matched env vars -> smallest AST-size nid in each e-class */
export function xaoNdSizeEval(nd: unknown): unknown {
  const sz = xaoNdSize(nd);
  if ((sz >= 0n)) {
    return sz;
  } else {
    return xaoAstSize(xaoNdExpr(nd));
  }
}

/** Select the smallest AST-size concrete node ID in an e-class (breaking ties by lower ID). */
export function xaoScanMinNid(nids: XaoIntList, bnid: bigint, bsz: bigint, rawtbl: XaoRawTable): bigint {
  if ((nids === null)) {
    return bnid;
  } else {
    const n = head(nids);
    const sz = xaoNdSizeEval((rawtbl.get(n) ?? null));
    if (((sz < bsz) || ((sz === bsz) && (n < bnid)))) {
      return xaoScanMinNid(tail(nids), n, sz, rawtbl);
    } else {
      return xaoScanMinNid(tail(nids), bnid, bsz, rawtbl);
    }
  }
}

/** Pick the minimal-AST concrete representative node ID from an e-class for proof-safe instantiation. */
export function xaoPickMinNid(cid: bigint, eg: readonly unknown[]): bigint {
  const rcid = xaoFind(cid, xaoEgUf(eg));
  const nids = al_map_get_or(xaoEgClasses(eg), rcid, null);
  if ((nids === null)) {
    return rcid;
  } else if ((tail(nids) === null)) {
    return head(nids);
  } else {
    const rawtbl = xaoEgRaw(eg);
    const n0 = head(nids);
    return xaoScanMinNid(tail(nids), n0, xaoNdSizeEval((rawtbl.get(n0) ?? null)), rawtbl);
  }
}

/** Map every matched pattern variable from its e-class ID to a minimal concrete node ID. */
export function xaoConcretizeEnvLoop(keys: XaoSymList, env: XaoSymIntMap, eg: readonly unknown[], acc: XaoUniqSymIntMap): XaoUniqSymIntMap {
  if ((keys === null)) {
    return acc;
  } else {
    const v = head(keys);
    const cid = (env.get(v) ?? null);
    const nid = xaoPickMinNid(cid, eg);
    return xaoConcretizeEnvLoop(tail(keys), env, eg, mapPut(acc, v, nid));
  }
}

/** Verify cached purity of all concretized pattern variables required pure by a rewrite rule under `tctx`. */
export function xaoCheckCenvPureCtx(pvars: XaoSymList, cenv: XaoSymIntMap, rawtbl: XaoRawTable, shadow: XaoShadowSet, impureFns: unknown, tctx: unknown): boolean {
  if ((pvars === null)) {
    return true;
  } else {
    const v = head(pvars);
    const nid = al_map_get_or(cenv, v, -1n);
    if ((nid < 0n)) {
      return null;
    } else {
      const nd = (rawtbl.get(nid) ?? null);
      const p = xaoNdPure(nd);
      if (al_eq(p, true)) {
        return xaoCheckCenvPureCtx(tail(pvars), cenv, rawtbl, shadow, impureFns, tctx);
      } else if (((p === null) && (tctx === null))) {
        return null;
      } else if (al_truthy(xaoPureExprShCtxP(xaoNdExpr(nd), shadow, impureFns, tctx))) {
        return xaoCheckCenvPureCtx(tail(pvars), cenv, rawtbl, shadow, impureFns, tctx);
      } else {
        return null;
      }
    }
  }
}

/** Verify cached purity of all concretized pattern variables required pure by a rewrite rule. */
export function xaoCheckCenvPure(pvars: XaoSymList, cenv: XaoSymIntMap, rawtbl: XaoRawTable, shadow: XaoShadowSet, impureFns: unknown): boolean {
  return xaoCheckCenvPureCtx(pvars, cenv, rawtbl, shadow, impureFns, null);
}

/** Verify type and totality guards on the concrete expressions chosen for a matched rewrite under `tctx`. */
export function xaoCheckCenvReqsCtx(reqs: XaoReqList, cenv: XaoSymIntMap, rawtbl: XaoRawTable, shadow: XaoShadowSet, intVars: XaoSymAnyMap, tctx: unknown): boolean {
  if ((reqs === null)) {
    return true;
  } else {
    const rq = head(reqs);
    const v = head(rq);
    const kind = tail(rq);
    const nid = al_map_get_or(cenv, v, -1n);
    if ((nid < 0n)) {
      return null;
    } else {
      const nd = (rawtbl.get(nid) ?? null);
      if ((nd === null)) {
        return null;
      } else if (al_truthy(xaoExprSatisfiesReqCtxP(xaoNdExpr(nd), kind, shadow, intVars, tctx))) {
        return xaoCheckCenvReqsCtx(tail(reqs), cenv, rawtbl, shadow, intVars, tctx);
      } else {
        return null;
      }
    }
  }
}

/** Verify type and totality guards on the concrete expressions chosen for a matched rewrite. */
export function xaoCheckCenvReqs(reqs: XaoReqList, cenv: XaoSymIntMap, rawtbl: XaoRawTable, shadow: XaoShadowSet, intVars: XaoSymAnyMap): boolean {
  return xaoCheckCenvReqsCtx(reqs, cenv, rawtbl, shadow, intVars, null);
}

/** Concrete expression of every bound law variable of a concretized e-match. */
export function xaoCenvExprs(ks: unknown, cenv: XaoSymIntMap, rawtbl: XaoRawTable, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const nd = (rawtbl.get((cenv.get(head(ks)) ?? null)) ?? null);
    return xaoCenvExprs(tail(ks), cenv, rawtbl, ((nd === null) ? acc : mapPut(acc, head(ks), xaoNdExpr(nd))));
  }
}

/** Return true if any concretized e-match variable maps to a potentially non-i64 expression under `shadow`, `int-vars`, and `tctx`. */
export function xaoCenvHasNonIntCtxP(ks: unknown, cenv: XaoSymIntMap, rawtbl: XaoRawTable, shadow: XaoShadowSet, intVars: XaoSymAnyMap, tctx: unknown): boolean {
  if ((ks === null)) {
    return null;
  } else {
    const nd = (rawtbl.get((cenv.get(head(ks)) ?? null)) ?? null);
    if (((!(nd === null)) && al_truthy(xaoExprMayBeNonIntCtxP(xaoNdExpr(nd), shadow, intVars, tctx)))) {
      return true;
    } else {
      return xaoCenvHasNonIntCtxP(tail(ks), cenv, rawtbl, shadow, intVars, tctx);
    }
  }
}

/** Return true if any concretized e-match variable maps to a potentially non-i64 expression under `shadow` and `int-vars`. */
export function xaoCenvHasNonIntP(ks: unknown, cenv: XaoSymIntMap, rawtbl: XaoRawTable, shadow: XaoShadowSet, intVars: XaoSymAnyMap): boolean {
  return xaoCenvHasNonIntCtxP(ks, cenv, rawtbl, shadow, intVars, null);
}

/** Return true if any concretized e-match variable mentions an `int`- or `num`-typed value under `shadow` and `tctx`. */
export function xaoCenvHasNonfixTypedCtxP(ks: unknown, cenv: XaoSymIntMap, rawtbl: XaoRawTable, shadow: XaoShadowSet, intVars: XaoSymAnyMap, tctx: unknown): boolean {
  if ((ks === null)) {
    return null;
  } else {
    const nd = (rawtbl.get((cenv.get(head(ks)) ?? null)) ?? null);
    if (((!(nd === null)) && al_truthy(xaoExprHasNonfixTypedCtxP(xaoNdExpr(nd), shadow, intVars, tctx)))) {
      return true;
    } else {
      return xaoCenvHasNonfixTypedCtxP(tail(ks), cenv, rawtbl, shadow, intVars, tctx);
    }
  }
}

/** Return true if any concretized e-match variable mentions an `int`- or `num`-typed value. */
export function xaoCenvHasNonfixTypedP(ks: unknown, cenv: XaoSymIntMap, rawtbl: XaoRawTable, intVars: XaoSymAnyMap): boolean {
  return xaoCenvHasNonfixTypedCtxP(ks, cenv, rawtbl, new Map(), intVars, null);
}

/**
 * E-graph form of xao-law-type-ok-k-ctx-p on the match's concrete expressions under `tctx`, with the same
 * fail-closed T11 exact-int gate in front of the i64 guard.
 */
export function xaoMatchTypeOkCtxP(rname: unknown, repl: unknown, cenv: XaoSymIntMap, rawtbl: XaoRawTable, shadow: XaoShadowSet, intVars: XaoSymAnyMap, k: unknown, tctx: unknown): boolean {
  if (((!al_truthy(xaoExactIntSafeLawP(rname))) &&
    al_truthy(xaoCenvHasNonfixTypedCtxP(mapKeys(cenv), cenv, rawtbl, shadow, intVars, tctx)))) {
    return null;
  } else if ((al_truthy(xaoI64LawP(rname)) &&
    al_truthy(xaoCenvHasNonIntCtxP(mapKeys(cenv), cenv, rawtbl, shadow, intVars, tctx)))) {
    return null;
  } else if ((al_truthy(xaoTypeNarrowingLawP(rname)) && (k === null))) {
    return null;
  } else if ((al_truthy(xaoTypeNarrowingLawP(rname)) ||
    al_eq(rname, sym("if-true")) ||
    al_eq(rname, sym("if-false")))) {
    const xenv = xaoCenvExprs(mapKeys(cenv), cenv, rawtbl, new Map());
    const res = xaoSubstSexp(repl, xenv);
    return (
      al_truthy(head(res))
        ? xaoLawTypeOkKCtxP(rname, xenv, tail(res), shadow, intVars, k, tctx)
        : null
    );
  } else {
    return true;
  }
}

/** E-graph form of xao-law-type-ok-k-p without extra effect/alias context. */
export function xaoMatchTypeOkP(rname: unknown, repl: unknown, cenv: XaoSymIntMap, rawtbl: XaoRawTable, shadow: XaoShadowSet, intVars: XaoSymAnyMap, k: unknown): boolean {
  return xaoMatchTypeOkCtxP(rname, repl, cenv, rawtbl, shadow, intVars, k, null);
}

/** Recursively intern substituted argument patterns into the e-graph. */
export function xaoInternSubstList(pats: readonly unknown[], cenv: XaoSymIntMap, eg: readonly unknown[], impureFns: unknown, shadow: XaoShadowSet, acc: XaoIntList): [XaoIntList, readonly unknown[]] {
  if ((pats === null)) {
    return [reverse(acc), eg];
  } else {
    const [cid, eg1] = xaoInternSubst(head(pats), cenv, eg, impureFns, shadow);
    return xaoInternSubstList(tail(pats), cenv, eg1, impureFns, shadow, cons(cid, acc));
  }
}

/** Instantiate and intern a compiled pattern under a concrete node-ID substitution. */
export function xaoInternSubst(pat: unknown, cenv: XaoSymIntMap, eg: readonly unknown[], impureFns: unknown, shadow: XaoShadowSet): [bigint, readonly unknown[]] {
  const tag = head(pat);
  if (al_eq(tag, sym("pvar"))) {
    return [(cenv.get(tail(pat)) ?? null), eg];
  } else if (al_eq(tag, sym("plit"))) {
    return xaoInternRaw(cons(sym("leaf"), tail(pat)), eg, impureFns, shadow);
  } else if (al_eq(tag, sym("papp"))) {
    const [cids, eg1] = xaoInternSubstList(nth(2n, pat), cenv, eg, impureFns, shadow, null);
    return xaoInternRaw([sym("app"), nth(1n, pat), cids], eg1, impureFns, shadow);
  } else {
    return [0n, eg];
  }
}

/** Tag a node's canonical hash-cons entry as reduced so extraction prefers the simplified result on cost ties. */
export function xaoMarkReduced(nid: bigint, eg: readonly unknown[]): readonly unknown[] {
  const nd = (xaoEgRaw(eg).get(nid) ?? null);
  const cn = xaoCanonEnode(xaoNdEnode(nd), xaoEgUf(eg));
  const target = al_map_get_or(xaoEgHcons(eg), cn, nid);
  return [
    xaoEgNext(eg),
    xaoEgUf(eg),
    xaoEgRaw(eg),
    xaoEgHcons(eg),
    xaoEgClasses(eg),
    xaoEgPedges(eg),
    mapPut(xaoEgReduced(eg), target, true),
    xaoEgOpnids(eg)
  ];
}

/** Guard-check, concretize, intern, and union one e-match under the node cap and effect/alias context `tctx`. */
export function xaoApplyOneMatchCtx(m: unknown, nodeCap: unknown, eg: unknown, impureFns: unknown, shadow: unknown, intVars: unknown, rctx: unknown, tctx: unknown): unknown {
  const hardcap = al_wrap((nodeCap * 4n));
  if (((nodeCap <= 0n) || (xaoEgNext(eg) >= hardcap))) {
    return [null, eg];
  } else {
    const cid = xaoFind(al_at(m, 0n), xaoEgUf(eg));
    const env = al_at(m, 1n);
    const pat = al_at(m, 2n);
    const repl = al_at(m, 3n);
    const rname = al_at(m, 4n);
    const dir = al_at(m, 5n);
    const isBidi = al_at(m, 6n);
    const pvars = al_at(m, 7n);
    const reqs = al_at(m, 8n);
    const rcid = xaoRhsResolve(repl, env, eg);
    if (((!(rcid === null)) && (rcid === cid))) {
      return [null, eg];
    } else if (((rcid === null) && (al_len(xaoEgHcons(eg)) >= nodeCap))) {
      return [null, eg];
    } else {
      const cenv = xaoConcretizeEnvLoop(mapKeys(env), env, eg, new Map());
      if ((!(al_truthy(xaoCheckCenvPureCtx(pvars, cenv, xaoEgRaw(eg), shadow, impureFns, tctx)) &&
        al_truthy(xaoCheckCenvReqsCtx(reqs, cenv, xaoEgRaw(eg), shadow, intVars, tctx)) &&
        al_truthy(xaoMatchTypeOkCtxP(rname, repl, cenv, xaoEgRaw(eg), shadow, intVars, (((!(rctx === null)) && (cid === xaoFind(head(rctx), xaoEgUf(eg)))) ? tail(rctx) : null), tctx))))) {
        return [null, eg];
      } else {
        const [nidl, eg1] = xaoInternSubst(pat, cenv, eg, impureFns, shadow);
        const [nidr, eg2] = xaoInternSubst(repl, cenv, eg1, impureFns, shadow);
        const eg3 = (al_truthy(isBidi) ? eg2 : xaoMarkReduced(nidl, eg2));
        const rl = xaoFind(nidl, xaoEgUf(eg3));
        const rr = xaoFind(nidr, xaoEgUf(eg3));
        if ((rl === rr)) {
          return [null, eg3];
        } else {
          const edge = [nidl, nidr, sym("rule"), rname, dir];
          return [true, xaoUnionRoots(rl, rr, edge, eg3)];
        }
      }
    }
  }
}

/** Guard-check, concretize, intern, and union one e-match without extra effect/alias context. */
export function xaoApplyOneMatch(m: unknown, nodeCap: unknown, eg: unknown, impureFns: unknown, shadow: unknown, intVars: unknown, rctx: unknown): unknown {
  return xaoApplyOneMatchCtx(m, nodeCap, eg, impureFns, shadow, intVars, rctx, null);
}

/** Apply a batch of tiered e-matches to the e-graph under `tctx` and report whether any union occurred. */
export function xaoApplyMatchesLoopCtx(matches: unknown, nodeCap: unknown, eg: unknown, impureFns: unknown, shadow: unknown, intVars: unknown, rctx: unknown, tctx: unknown, chg: unknown): unknown {
  if ((matches === null)) {
    return [chg, eg];
  } else {
    const [schg, eg1] = xaoApplyOneMatchCtx(head(matches), nodeCap, eg, impureFns, shadow, intVars, rctx, tctx);
    return xaoApplyMatchesLoopCtx(tail(matches), nodeCap, eg1, impureFns, shadow, intVars, rctx, tctx, (al_truthy(chg) ? chg : schg));
  }
}

/** Apply a batch of tiered e-matches to the e-graph and report whether any union occurred. */
export function xaoApplyMatchesLoop(matches: unknown, nodeCap: unknown, eg: unknown, impureFns: unknown, shadow: unknown, intVars: unknown, rctx: unknown, chg: unknown): unknown {
  return xaoApplyMatchesLoopCtx(matches, nodeCap, eg, impureFns, shadow, intVars, rctx, null, chg);
}

/**
 * Safe constant folding pass inside e-graph saturation
 * Find an exact integer literal leaf node inside an e-class for constant folding.
 */
export function xaoFindNumNid(nids: XaoIntList, rawtbl: XaoRawTable): unknown {
  if ((nids === null)) {
    return null;
  } else {
    const nid = head(nids);
    const enode = xaoNdEnode((rawtbl.get(nid) ?? null));
    if ((al_eq(head(enode), sym("leaf")) && al_truthy(xaoIntLitP(tail(enode))))) {
      return nid;
    } else {
      return xaoFindNumNid(tail(nids), rawtbl);
    }
  }
}

/** Constant-fold a binary arithmetic e-node when both child classes contain exact integer literals. */
export function xaoTryFoldNid(op: string, nid: bigint, nodeCap: bigint, eg: readonly unknown[], impureFns: unknown, shadow: XaoShadowSet): [boolean, readonly unknown[]] {
  return xaoTryFoldNidG(op, nid, nodeCap, eg, impureFns, shadow, null);
}

/** Constant-fold one e-node; gen selects the generic + - * evaluator (root exception only) over the fixnum one. */
export function xaoTryFoldNidG(op: string, nid: bigint, nodeCap: bigint, eg: readonly unknown[], impureFns: unknown, shadow: XaoShadowSet, gen: unknown): [boolean, readonly unknown[]] {
  if (((nodeCap <= 0n) || shadow.has(op) || (xaoEgNext(eg) >= al_wrap((nodeCap * 4n))))) {
    return [null, eg];
  } else {
    const enode = xaoNdEnode((xaoEgRaw(eg).get(nid) ?? null));
    const args = nth(2n, enode);
    if ((!(al_truthy(xaoListLenEq(args, 2n))))) {
      return [null, eg];
    } else {
      const uf = xaoEgUf(eg);
      const cls = xaoEgClasses(eg);
      const rawtbl = xaoEgRaw(eg);
      const c1 = xaoFind(nth(0n, args), uf);
      const c2 = xaoFind(nth(1n, args), uf);
      const n1 = xaoFindNumNid(al_map_get_or(cls, c1, null), rawtbl);
      const n2 = xaoFindNumNid(al_map_get_or(cls, c2, null), rawtbl);
      if (((n1 === null) || (n2 === null))) {
        return [null, eg];
      } else {
        const v1 = xaoNdExpr((rawtbl.get(n1) ?? null));
        const v2 = xaoNdExpr((rawtbl.get(n2) ?? null));
        const ev = (al_truthy(gen) ? xaoEvalGenericFold(op, v1, v2) : xaoEvalConstFold(op, v1, v2));
        if ((head(ev) === null)) {
          return [null, eg];
        } else {
          const res = tail(ev);
          const rcid = xaoFind(nid, uf);
          const hit = al_map_get_or(xaoEgHcons(eg), cons(sym("leaf"), res), -1n);
          if (((hit >= 0n) && (xaoFind(hit, uf) === rcid))) {
            return [null, eg];
          } else if (((hit < 0n) && (al_len(xaoEgHcons(eg)) >= nodeCap))) {
            return [null, eg];
          } else {
            const [nidl, eg1] = xaoInternRaw([sym("app"), op, [n1, n2]], eg, impureFns, shadow);
            const [nidr, eg2] = xaoInternRaw(cons(sym("leaf"), res), eg1, impureFns, shadow);
            const eg3 = xaoMarkReduced(nidl, eg2);
            const rl = xaoFind(nidl, xaoEgUf(eg3));
            const rr = xaoFind(nidr, xaoEgUf(eg3));
            if ((rl === rr)) {
              return [null, eg3];
            } else {
              const edge = [nidl, nidr, sym("const-fold"), sym("const-fold"), sym("fwd")];
              return [true, xaoUnionRoots(rl, rr, edge, eg3)];
            }
          }
        }
      }
    }
  }
}

/** Attempt constant folding across all e-nodes indexed under one arithmetic operator. */
export function xaoFoldOpNids(op: string, nids: XaoIntList, nodeCap: bigint, eg: readonly unknown[], impureFns: unknown, shadow: XaoShadowSet, chg: boolean): [boolean, readonly unknown[]] {
  if ((nids === null)) {
    return [chg, eg];
  } else {
    const [schg, eg1] = xaoTryFoldNid(op, head(nids), nodeCap, eg, impureFns, shadow);
    return xaoFoldOpNids(op, tail(nids), nodeCap, eg1, impureFns, shadow, (al_truthy(chg) ? chg : schg));
  }
}

/** Run constant folding across all foldable unshadowed arithmetic operators. */
export function xaoConstFoldOpsLoop(ops: XaoSymList, nodeCap: bigint, eg: readonly unknown[], impureFns: unknown, shadow: XaoShadowSet, chg: boolean): [boolean, readonly unknown[]] {
  if ((ops === null)) {
    return [chg, eg];
  } else {
    const op = head(ops);
    const nids = (shadow.has(op) ? null : al_map_get_or(xaoEgOpnids(eg), op, null));
    if ((nids === null)) {
      return xaoConstFoldOpsLoop(tail(ops), nodeCap, eg, impureFns, shadow, chg);
    } else {
      const [schg, eg1] = xaoFoldOpNids(op, nids, nodeCap, eg, impureFns, shadow, null);
      return xaoConstFoldOpsLoop(tail(ops), nodeCap, eg1, impureFns, shadow, (al_truthy(chg) ? chg : schg));
    }
  }
}

/** Execute one saturation constant-folding pass over the fixnum ops fx+, fx- and fx* (see xao-const-fold-op-p). */
export function xaoConstFoldPass(nodeCap: bigint, eg: readonly unknown[], impureFns: unknown, shadow: XaoShadowSet): [boolean, readonly unknown[]] {
  return xaoConstFoldOpsLoop([sym("fx+"), sym("fx-"), sym("fx*")], nodeCap, eg, impureFns, shadow, null);
}

/** Generic + - * folding restricted to the root e-class of a def body root whose declared return class is i64. */
export function xaoRootFoldPass(rctx: unknown, nodeCap: bigint, eg: readonly unknown[], impureFns: unknown, shadow: XaoShadowSet): [boolean, readonly unknown[]] {
  if (((rctx === null) || (!(al_eq(tail(rctx), sym("i64")))))) {
    return [null, eg];
  } else {
    return xaoRootFoldOps([sym("+"), sym("-"), sym("*")], head(rctx), nodeCap, eg, impureFns, shadow, null);
  }
}

/** Fold the root-class nodes of each unshadowed generic op in turn. */
export function xaoRootFoldOps(ops: unknown, rootNid: bigint, nodeCap: bigint, eg: readonly unknown[], impureFns: unknown, shadow: XaoShadowSet, chg: boolean): [boolean, readonly unknown[]] {
  if ((ops === null)) {
    return [chg, eg];
  } else {
    const nids = (shadow.has(head(ops)) ? null : al_map_get_or(xaoEgOpnids(eg), head(ops), null));
    const [schg, eg1] = xaoRootFoldNids(head(ops), nids, rootNid, nodeCap, eg, impureFns, shadow, null);
    return xaoRootFoldOps(tail(ops), rootNid, nodeCap, eg1, impureFns, shadow, (al_truthy(chg) ? chg : schg));
  }
}

/** Fold only those nodes of one generic op that sit in the root e-class. */
export function xaoRootFoldNids(op: string, nids: XaoIntList, rootNid: bigint, nodeCap: bigint, eg: readonly unknown[], impureFns: unknown, shadow: XaoShadowSet, chg: boolean): [boolean, readonly unknown[]] {
  if ((nids === null)) {
    return [chg, eg];
  } else if ((xaoFind(head(nids), xaoEgUf(eg)) === xaoFind(rootNid, xaoEgUf(eg)))) {
    const [schg, eg1] = xaoTryFoldNidG(op, head(nids), nodeCap, eg, impureFns, shadow, true);
    return xaoRootFoldNids(op, tail(nids), rootNid, nodeCap, eg1, impureFns, shadow, (al_truthy(chg) ? chg : schg));
  } else {
    return xaoRootFoldNids(op, tail(nids), rootNid, nodeCap, eg, impureFns, shadow, chg);
  }
}

/** Check if an e-class already contains an unreduced leaf node (minimum possible cost). */
export function xaoRootConstOptLoop(nids: XaoIntList, rawtbl: XaoRawTable, red: XaoIntSet): boolean {
  if ((nids === null)) {
    return null;
  } else {
    const nid = head(nids);
    const enode = xaoNdEnode((rawtbl.get(nid) ?? null));
    if ((al_eq(head(enode), sym("leaf")) && (!red.has(nid)))) {
      return true;
    } else {
      return xaoRootConstOptLoop(tail(nids), rawtbl, red);
    }
  }
}

/** Short-circuit saturation early once the root e-class contains an irreducible leaf. */
export function xaoRootOptimalP(rootNid: bigint, eg: readonly unknown[]): boolean {
  const rcid = xaoFind(rootNid, xaoEgUf(eg));
  const nids = al_map_get_or(xaoEgClasses(eg), rcid, null);
  return xaoRootConstOptLoop(nids, xaoEgRaw(eg), xaoEgReduced(eg));
}

/** Drive equality saturation under effect/alias context `tctx` until fixed point, leaf optimality, or cap. */
export function xaoSatLoopCtx(eg: unknown, rootNid: unknown, lawIdx: unknown, iter: unknown, maxIters: unknown, nodeCap: unknown, impureFns: unknown, shadow: unknown, intVars: unknown, rctx: unknown, tctx: unknown): unknown {
  if (((maxIters <= 0n) || (nodeCap <= 0n) || (iter >= maxIters))) {
    return [iter, eg];
  } else if (al_truthy(xaoRootOptimalP(rootNid, eg))) {
    return [iter, eg];
  } else {
    const matches = xaoCollectMatchesIndexed(lawIdx, eg, shadow);
    const [fchg0, eg0] = xaoConstFoldPass(nodeCap, eg, impureFns, shadow);
    const [gchg, eg1] = xaoRootFoldPass(rctx, nodeCap, eg0, impureFns, shadow);
    const [mchg, eg2] = xaoApplyMatchesLoopCtx(matches, nodeCap, eg1, impureFns, shadow, intVars, rctx, tctx, null);
    if ((!(al_truthy(fchg0) || al_truthy(gchg) || al_truthy(mchg)))) {
      return [iter, eg2];
    } else {
      const eg3 = xaoRebuild(eg2);
      return xaoSatLoopCtx(eg3, rootNid, lawIdx, al_wrap((iter + 1n)), maxIters, nodeCap, impureFns, shadow, intVars, rctx, tctx);
    }
  }
}

/** Drive equality saturation without extra effect/alias context. */
export function xaoSatLoop(eg: unknown, rootNid: unknown, lawIdx: unknown, iter: unknown, maxIters: unknown, nodeCap: unknown, impureFns: unknown, shadow: unknown, intVars: unknown, rctx: unknown): unknown {
  return xaoSatLoopCtx(eg, rootNid, lawIdx, iter, maxIters, nodeCap, impureFns, shadow, intVars, rctx, null);
}

/**
 * Cost model (scaled x10 so directional reduced tie-break +1 never alters real costs):
 *   leaf/constants: 10 (1)
 *   fxshl/fxshr:    10 (1)
 *   cheap ALU ops:  20 (2) (+, -, fx+, fx-, fxand, fxor, fxxor, not, car, cdr)
 *   general calls:  30 (3)
 *   expensive ops:  40 (4) (fx*, *, /, mod, fx/, fxmod, reverse, append)
 */
export function xaoOpCost(op: unknown): unknown {
  switch (op) {
    case sym("fxshl"):
    case sym("fxshr"):
    {
      return 10n;
    }
    case sym("+"):
    case sym("-"):
    case sym("fx+"):
    case sym("fx-"):
    case sym("fxand"):
    case sym("fxor"):
    case sym("fxxor"):
    case sym("not"):
    case sym("car"):
    case sym("cdr"):
    {
      return 20n;
    }
    case sym("fx*"):
    case sym("*"):
    case sym("/"):
    case sym("mod"):
    case sym("fx/"):
    case sym("fxmod"):
    case sym("reverse"):
    case sym("append"):
    {
      return 40n;
    }
    default:
    {
      return 30n;
    }
  }
}

/**
 * Generate packed and sparse relaxation from one class/member traversal.
 * Only cost lookup and updates differ; both preserve tail calls and the node ID tie-break.
 */
// macro
export function xaoDefineCostRelax(name: unknown, costType: unknown, packed: unknown): unknown {
  const skip = [name, sym("all-ckeys"), sym("ckeys"), sym("nids"), sym("cid"), 0n, null, -1n, sym("cls"), sym("costs"), sym("uf"), sym("rawtbl"), sym("red"), sym("chg"), sym("lim")];
  const total = (
    al_truthy(packed)
      ? [
        [sym("cost"), [sym("at"), sym("costs"), [sym("fx*"), sym("rc"), 2n]]],
        [sym("sum"), [sym("fx+"), sym("cur-acc"), sym("cost")]]
      ]
      : [
        [sym("entry"), [sym("get"), sym("costs"), sym("rc")]],
        [
          sym("sum"),
          [
            sym("if"),
            [sym("null"), sym("entry")],
            -1n,
            [sym("fx+"), sym("cur-acc"), [sym("car"), sym("entry")]]
          ]
        ]
      ]
  );
  const best = (
    al_truthy(packed)
      ? [
        [sym("slot"), [sym("fx*"), sym("cid"), 2n]],
        [sym("cur"), [sym("at"), sym("costs"), sym("slot")]],
        [sym("best-slot"), [sym("fx+"), sym("slot"), 1n]]
      ]
      : [[sym("cur"), [sym("get"), sym("costs"), sym("cid")]]]
  );
  return [sym("def"), name, [[sym("all-ckeys"), sym("xao-int-list")], [sym("ckeys"), sym("xao-int-list")], [sym("nids"), sym("xao-int-list")], [sym("cid"), sym("i64")], [sym("cur-nid"), sym("i64")], [sym("cur-args"), sym("xao-int-list")], [sym("cur-acc"), sym("i64")], [sym("cls"), sym("xao-class-map")], [sym("costs"), costType], [sym("uf"), sym("xao-int-map")], [sym("rawtbl"), sym("xao-raw-table")], [sym("red"), sym("xao-int-set")], [sym("chg"), sym("bool")], [sym("lim"), sym("i64")]], sym("->"), costType, [sym("cond"), [[sym("not"), [sym("null"), sym("cur-args")]], [sym("let*"), [[sym("rc"), [sym("xao-find"), [sym("car"), sym("cur-args")], sym("uf")]], ...total], [sym("if"), (
    al_truthy(packed)
      ? [sym("or"), [sym("fx<"), sym("cost"), 0n], [sym("fx<"), sym("sum"), 0n]]
      : [sym("fx<"), sym("sum"), 0n]
  ), skip, [name, sym("all-ckeys"), sym("ckeys"), sym("nids"), sym("cid"), sym("cur-nid"), [sym("cdr"), sym("cur-args")], sym("sum"), sym("cls"), sym("costs"), sym("uf"), sym("rawtbl"), sym("red"), sym("chg"), sym("lim")]]]], [[sym("fx>="), sym("cur-acc"), 0n], [sym("let*"), best, [sym("if"), (
    al_truthy(packed)
      ? [
        sym("or"),
        [sym("fx<"), sym("cur"), 0n],
        [sym("fx<"), sym("cur-acc"), sym("cur")],
        [
          sym("and"),
          [sym("fx="), sym("cur-acc"), sym("cur")],
          [sym("fx<"), sym("cur-nid"), [sym("at"), sym("costs"), sym("best-slot")]]
        ]
      ]
      : [
        sym("or"),
        [sym("null"), sym("cur")],
        [sym("fx<"), sym("cur-acc"), [sym("car"), sym("cur")]],
        [
          sym("and"),
          [sym("fx="), sym("cur-acc"), [sym("car"), sym("cur")]],
          [sym("fx<"), sym("cur-nid"), [sym("cdr"), sym("cur")]]
        ]
      ]
  ), (
    al_truthy(packed)
      ? [sym("let"), [[[sym("c1"), sym("!i64-vec")], [sym("put"), sym("costs"), sym("slot"), sym("cur-acc")]]], [name, sym("all-ckeys"), sym("ckeys"), sym("nids"), sym("cid"), 0n, null, -1n, sym("cls"), [sym("put"), sym("c1"), sym("best-slot"), sym("cur-nid")], sym("uf"), sym("rawtbl"), sym("red"), true, sym("lim")]]
      : [name, sym("all-ckeys"), sym("ckeys"), sym("nids"), sym("cid"), 0n, null, -1n, sym("cls"), [sym("put"), sym("costs"), sym("cid"), [sym("cons"), sym("cur-acc"), sym("cur-nid")]], sym("uf"), sym("rawtbl"), sym("red"), true, sym("lim")]
  ), skip]]], [[sym("not"), [sym("null"), sym("nids")]], [sym("let*"), [[sym("nid"), [sym("car"), sym("nids")]], [sym("enode"), [sym("xao-nd-enode"), [sym("get"), sym("rawtbl"), sym("nid")]]], [sym("pen"), [sym("if"), [sym("has"), sym("red"), sym("nid")], 1n, 0n]]], [sym("if"), [sym("eq"), [sym("car"), sym("enode")], [sym("quote"), sym("leaf")]], [name, sym("all-ckeys"), sym("ckeys"), [sym("cdr"), sym("nids")], sym("cid"), sym("nid"), null, [sym("fx+"), 10n, sym("pen")], sym("cls"), sym("costs"), sym("uf"), sym("rawtbl"), sym("red"), sym("chg"), sym("lim")], [sym("let"), [[sym("base"), [sym("fx+"), [sym("xao-op-cost"), [sym("cadr"), sym("enode")]], sym("pen")]]], [name, sym("all-ckeys"), sym("ckeys"), [sym("cdr"), sym("nids")], sym("cid"), sym("nid"), [sym("car"), [sym("cddr"), sym("enode")]], sym("base"), sym("cls"), sym("costs"), sym("uf"), sym("rawtbl"), sym("red"), sym("chg"), sym("lim")]]]]], [[sym("not"), [sym("null"), sym("ckeys")]], [sym("let"), [[sym("ncid"), [sym("car"), sym("ckeys")]]], [name, sym("all-ckeys"), [sym("cdr"), sym("ckeys")], [sym("get"), sym("cls"), sym("ncid")], sym("ncid"), 0n, null, -1n, sym("cls"), sym("costs"), sym("uf"), sym("rawtbl"), sym("red"), sym("chg"), sym("lim")]]], [[sym("or"), [sym("null"), sym("chg")], [sym("fx<="), sym("lim"), 1n]], sym("costs")], [true, [name, sym("all-ckeys"), sym("all-ckeys"), null, 0n, 0n, null, -1n, sym("cls"), sym("costs"), sym("uf"), sym("rawtbl"), sym("red"), null, [sym("fx-"), sym("lim"), 1n]]]]];
}

xaoDefineCostRelax(xaoCostRelaxAll, Bangi64Vec, true);

xaoDefineCostRelax(xaoCostRelaxSparse, xaoUniqSparseCosts, null);

/** Use two packed slots per node ID for ordinary graphs; keep a sparse fallback for large inputs. */
export function xaoComputeCosts(eg: readonly unknown[]): unknown {
  const cls = xaoEgClasses(eg);
  const ckeys = mapKeys(cls);
  const lim = al_wrap((al_len(cls) + 2n));
  const n = xaoEgNext(eg);
  const uf = xaoEgUf(eg);
  const raw = xaoEgRaw(eg);
  const red = xaoEgReduced(eg);
  if ((n > 65536n)) {
    return xaoCostRelaxSparse(ckeys, ckeys, null, 0n, 0n, null, -1n, cls, new Map(), uf, raw, red, null, lim);
  } else {
    const costs: bigint[] = new Array(al_idx(al_wrap((n * 2n)))).fill(-1n); // !unique
    return xaoCostRelaxAll(ckeys, ckeys, null, 0n, 0n, null, -1n, cls, costs, uf, raw, red, null, lim);
  }
}

/** Read the chosen node from either representation, or -1 when no candidate resolved. */
export function xaoCostBestNid(costs: unknown, cid: bigint): bigint {
  if (Array.isArray(costs)) {
    const slot = al_wrap((al_wrap((cid * 2n)) + 1n));
    if ((slot < al_len(costs))) {
      return al_at(costs, slot);
    } else {
      return -1n;
    }
  } else {
    const entry = (costs.get(cid) ?? null);
    if ((entry === null)) {
      return -1n;
    } else {
      return tail(entry);
    }
  }
}

/**
 * Cycle-safe recursive extraction (interns best concrete node into eg for explanation)
 * Recursively extract optimal concrete child node IDs for an extracted operator application.
 */
export function xaoExtractArgsLoop(args: XaoIntList, costs: unknown, eg: readonly unknown[], vis: XaoIntSet, impureFns: unknown, shadow: XaoShadowSet, acc: XaoIntList): [XaoIntList, readonly unknown[]] {
  if ((args === null)) {
    return [reverse(acc), eg];
  } else {
    const [bcid, eg1] = xaoExtractBest(head(args), costs, eg, vis, impureFns, shadow);
    return xaoExtractArgsLoop(tail(args), costs, eg1, vis, impureFns, shadow, cons(bcid, acc));
  }
}

/** Extract a cycle-safe minimum-cost concrete node from an e-class and intern it for proof explanation. */
export function xaoExtractBest(cid: bigint, costs: unknown, eg: readonly unknown[], vis: XaoIntSet, impureFns: unknown, shadow: XaoShadowSet): [bigint, readonly unknown[]] {
  const rcid = xaoFind(cid, xaoEgUf(eg));
  const bnid = xaoCostBestNid(costs, rcid);
  if (((bnid < 0n) || vis.has(rcid))) {
    return [xaoPickMinNid(rcid, eg), eg];
  } else {
    const nd = (xaoEgRaw(eg).get(bnid) ?? null);
    if ((nd === null)) {
      return [xaoPickMinNid(rcid, eg), eg];
    } else {
      const enode = xaoNdEnode(nd);
      if (al_eq(head(enode), sym("leaf"))) {
        return [bnid, eg];
      } else {
        const vis2 = mapPut(vis, rcid, true);
        const [bcids, eg1] = xaoExtractArgsLoop(nth(2n, enode), costs, eg, vis2, impureFns, shadow, null);
        return xaoInternRaw([sym("app"), nth(1n, enode), bcids], eg1, impureFns, shadow);
      }
    }
  }
}

/**
 * Spanning-forest proof explanation (HAMT adjacency + BFS + general N-ary congruence lifting)
 * Invert a rule direction ('fwd <-> 'bwd) when traversing a proof edge in reverse.
 */
export function xaoFlipDir(dir: string): string {
  if (al_eq(dir, sym("fwd"))) {
    return sym("bwd");
  } else {
    return sym("fwd");
  }
}

/** Add a directed edge entry to the proof-graph adjacency map. */
export function xaoAddAdj(u: bigint, v: bigint, fwdP: boolean, edge: readonly unknown[], adj: XaoAdjMap): XaoAdjMap {
  const old = al_map_get_or(adj, u, null);
  return mapPut(adj, u, cons([v, fwdP, edge], old));
}

/** Linear-map variant adding a directed edge entry while constructing the proof-graph adjacency table. */
export function xaoAddAdjLin(u: bigint, v: bigint, fwdP: boolean, edge: readonly unknown[], adj: XaoUniqAdjMap): XaoUniqAdjMap {
  const old = al_map_get_or(adj, u, null);
  return mapPut(adj, u, cons([v, fwdP, edge], old));
}

/** Build an undirected adjacency HAMT from all recorded rule, const-fold, and congruence proof edges. */
export function xaoBuildAdjLoop(pf: readonly (readonly unknown[])[], adj: XaoUniqAdjMap): XaoUniqAdjMap {
  if ((pf === null)) {
    return adj;
  } else {
    const edge = head(pf);
    const u = al_at(edge, 0n);
    const v = al_at(edge, 1n);
    const adj1: XaoUniqAdjMap = xaoAddAdjLin(u, v, true, edge, adj);
    const adj2: XaoUniqAdjMap = xaoAddAdjLin(v, u, null, edge, adj1);
    return xaoBuildAdjLoop(tail(pf), adj2);
  }
}

/** Reconstruct the shortest proof-edge path from BFS parent pointers. */
export function xaoTraceBfs(node: bigint, par: XaoBfsParMap, acc: readonly [boolean, readonly unknown[]][]): readonly [boolean, readonly unknown[]][] {
  const hit = (par.get(node) ?? null);
  if ((hit === null)) {
    return acc;
  } else {
    return xaoTraceBfs(head(hit), par, cons(tail(hit), acc));
  }
}

/** Two-stack BFS loop over the e-graph proof adjacency graph to find a shortest rewrite witness path from source to extracted e-node. */
export function xaoBfsStep(nbrs: readonly (readonly unknown[])[], cur: bigint, qfront: XaoIntList, qback: XaoIntList, dst: bigint, adj: XaoAdjMap, vis: XaoUniqIntSet, par: XaoUniqBfsParMap): readonly [boolean, readonly unknown[]][] {
  if ((!(nbrs === null))) {
    const rec = head(nbrs);
    const nb = al_at(rec, 0n);
    if (vis.has(nb)) {
      return xaoBfsStep(tail(nbrs), cur, qfront, qback, dst, adj, vis, par);
    } else {
      const nvis: XaoUniqIntSet = mapPut(vis, nb, true);
      const steprec = cons(cur, cons(al_at(rec, 1n), al_at(rec, 2n)));
      const npar: XaoUniqBfsParMap = mapPut(par, nb, steprec);
      if ((nb === dst)) {
        return xaoTraceBfs(dst, npar, null);
      } else {
        return xaoBfsStep(tail(nbrs), cur, qfront, cons(nb, qback), dst, adj, nvis, npar);
      }
    }
  } else if ((!(qfront === null))) {
    const ncur = head(qfront);
    return xaoBfsStep(al_map_get_or(adj, ncur, null), ncur, tail(qfront), qback, dst, adj, vis, par);
  } else if ((!(qback === null))) {
    const nf = reverse(qback);
    return xaoBfsStep(al_map_get_or(adj, head(nf), null), head(nf), tail(nf), null, dst, adj, vis, par);
  } else {
    return null;
  }
}

/** Find a shortest sequence of proof edges connecting two node IDs in the proof forest. */
export function xaoBfsPath(src: bigint, dst: bigint, adj: XaoAdjMap): readonly [boolean, readonly unknown[]][] {
  if ((src === dst)) {
    return null;
  } else {
    const v0: XaoUniqIntSet = mapPut(new Map(), src, true);
    return xaoBfsStep(al_map_get_or(adj, src, null), src, null, null, dst, adj, v0, new Map());
  }
}

/** Resolve a list of e-node IDs to their concrete S-expressions for congruence step lifting. */
export function xaoExprsOfNids(nids: unknown, rawtbl: unknown, acc: unknown): unknown {
  if ((nids === null)) {
    return reverse(acc);
  } else {
    return xaoExprsOfNids(tail(nids), rawtbl, cons(xaoNdExpr((rawtbl.get(head(nids)) ?? null)), acc));
  }
}

/** Lift sub-expression rewrite steps into an enclosing N-ary operator application context. */
export function xaoLiftArgSteps(op: unknown, revPrefix: unknown, suffix: unknown, steps: unknown, acc: unknown): unknown {
  if ((steps === null)) {
    return reverse(acc);
  } else {
    const st = head(steps);
    const sfrom = nth(0n, st);
    const sto = nth(1n, st);
    const srule = nth(2n, st);
    const sdir = nth(3n, st);
    const nfrom = cons(op, xaoRevAppend(revPrefix, cons(sfrom, suffix)));
    const nto = cons(op, xaoRevAppend(revPrefix, cons(sto, suffix)));
    return xaoLiftArgSteps(op, revPrefix, suffix, tail(steps), cons([nfrom, nto, srule, sdir], acc));
  }
}

/** Lift only changed arguments, carrying a reversed output list so each lifted step is appended once. */
export function xaoExpandCongArgs(op: unknown, aRem: unknown, bRem: unknown, revPrefix: unknown, adj: unknown, rawtbl: unknown, depth: unknown, revSteps: unknown): unknown {
  if (((aRem === null) || (bRem === null))) {
    return reverse(revSteps);
  } else {
    const ai = head(aRem);
    const bi = head(bRem);
    const tailA = tail(aRem);
    const tailB = tail(bRem);
    const sub = xaoExplainNodes(ai, bi, adj, rawtbl, al_wrap((depth - 1n)));
    const next = (
      (sub === null)
        ? revSteps
        : xaoRevAppend(
          xaoLiftArgSteps(op, revPrefix, xaoExprsOfNids(tailA, rawtbl, null), sub, null),
          revSteps
        )
    );
    const bexpr = xaoNdExpr((rawtbl.get(bi) ?? null));
    return xaoExpandCongArgs(op, tailA, tailB, cons(bexpr, revPrefix), adj, rawtbl, depth, next);
  }
}

/** Expand one proof-forest edge into concrete rewrite steps (direct rule/fold or congruence expansion). */
export function xaoExpandOneEdge(fwdP: unknown, edge: unknown, adj: unknown, rawtbl: unknown, depth: unknown): unknown {
  const kind = al_at(edge, 2n);
  const u = al_at(edge, 0n);
  const v = al_at(edge, 1n);
  if ((al_eq(kind, sym("rule")) || al_eq(kind, sym("const-fold")))) {
    const src = (al_truthy(fwdP) ? u : v);
    const dst = (al_truthy(fwdP) ? v : u);
    const rname = al_at(edge, 3n);
    const dir = (al_truthy(fwdP) ? al_at(edge, 4n) : xaoFlipDir(al_at(edge, 4n)));
    const tu = xaoNdExpr((rawtbl.get(src) ?? null));
    const tv = xaoNdExpr((rawtbl.get(dst) ?? null));
    if (al_equal(tu, tv)) {
      return null;
    } else {
      return [[tu, tv, rname, dir]];
    }
  } else {
    const n1 = (al_truthy(fwdP) ? u : v);
    const n2 = (al_truthy(fwdP) ? v : u);
    const e1 = xaoNdEnode((rawtbl.get(n1) ?? null));
    const e2 = xaoNdEnode((rawtbl.get(n2) ?? null));
    if ((al_eq(head(e1), sym("app")) && al_eq(head(e2), sym("app")))) {
      return xaoExpandCongArgs(nth(1n, e1), nth(2n, e1), nth(2n, e2), null, adj, rawtbl, depth, null);
    } else {
      return null;
    }
  }
}

/** Flatten proof edges in order without re-copying the accumulated prefix on each edge. */
export function xaoExpandPath(path: unknown, adj: unknown, rawtbl: unknown, depth: unknown, revSteps: unknown): unknown {
  if ((path === null)) {
    return reverse(revSteps);
  } else {
    const rec = head(path);
    const sub = xaoExpandOneEdge(head(rec), tail(rec), adj, rawtbl, depth);
    return xaoExpandPath(tail(path), adj, rawtbl, depth, xaoRevAppend(sub, revSteps));
  }
}

/** Generate an equational rewrite step sequence between two e-node IDs up to a recursion depth cap. */
export function xaoExplainNodes(u: unknown, v: unknown, adj: unknown, rawtbl: unknown, depth: unknown): unknown {
  if (((u === v) || (depth <= 0n))) {
    return null;
  } else {
    const tu = xaoNdExpr((rawtbl.get(u) ?? null));
    const tv = xaoNdExpr((rawtbl.get(v) ?? null));
    if (al_equal(tu, tv)) {
      return null;
    } else {
      const path = xaoBfsPath(u, v, adj);
      return xaoExpandPath(path, adj, rawtbl, depth, null);
    }
  }
}

/** Record each step's destination expression mapped to its latest `(index . tail)` for O(K) cycle pruning. */
// local
function xaoIndexStepTails(steps: unknown, idx: bigint, acc: unknown): unknown {
  if ((steps === null)) {
    return acc;
  } else {
    const st = head(steps);
    return xaoIndexStepTails(tail(steps), al_wrap((idx + 1n)), mapPut(acc, nth(1n, st), cons(idx, tail(steps))));
  }
}

/** Single-pass O(K) loop excision jumping directly past the last step that returns to `src`. */
// local
function xaoPruneStepsIndexed(steps: unknown, idx: bigint, lastTail: unknown, acc: unknown): unknown {
  if ((steps === null)) {
    return reverse(acc);
  } else {
    const st = head(steps);
    const hit = al_map_get_or(lastTail, nth(0n, st), null);
    if (((!(hit === null)) && (head(hit) >= idx))) {
      return xaoPruneStepsIndexed(tail(hit), al_wrap((head(hit) + 1n)), lastTail, acc);
    } else {
      return xaoPruneStepsIndexed(tail(steps), al_wrap((idx + 1n)), lastTail, cons(st, acc));
    }
  }
}

/** Excise redundant rewrite loops from a generated proof step chain in O(K) time. */
export function xaoPruneSteps(steps: unknown, acc: unknown): unknown {
  if ((steps === null)) {
    return reverse(acc);
  } else {
    return xaoPruneStepsIndexed(steps, 0n, xaoIndexStepTails(steps, 0n, new Map()), acc);
  }
}

/** Extract a pruned, shortest-path equational proof certificate between original and extracted e-nodes. */
export function xaoExplain(src: unknown, dst: unknown, eg: unknown): unknown {
  const adj = xaoBuildAdjLoop(xaoEgPedges(eg), new Map());
  const rawsteps = xaoExplainNodes(src, dst, adj, xaoEgRaw(eg), 64n);
  return xaoPruneSteps(rawsteps, null);
}

