// [Alien pure view (ts) | 214 fns, 0 structs | 5 effectful]
// effects: sys-exec=2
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
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Append unique elements of `xs` onto `acc` (preserving order of first appearance). */
// local
function xaBeWasmScfgUniq(xs: unknown, seen: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((!((seen.get(head(xs)) ?? null) === null))) {
    return xaBeWasmScfgUniq(tail(xs), seen, acc);
  } else {
    return xaBeWasmScfgUniq(tail(xs), mapPut(seen, head(xs), true), cons(head(xs), acc));
  }
}

/** Build unique block-index successor map `bi -> (list succ-idx ...)` for blocks `i..nb-1`. */
// local
function xaBeWasmScfgSuccs(blks: unknown, i: unknown, nb: unknown, bidx: unknown, m: unknown): unknown {
  if ((i >= nb)) {
    return m;
  } else {
    const tm = xaAirBlkTerm(xaAirVBlkAt(blks, i));
    const s0 = ((tm === null) ? null : xaBeWasmNamesToIdx(xaBeWasmTermSuccs(tm), bidx, null));
    return xaBeWasmScfgSuccs(blks, al_wrap((i + 1n)), nb, bidx, mapPut(m, i, xaBeWasmScfgUniq(s0, new Map(), null)));
  }
}

/** Push unvisited children of `u` onto DFS stack and record active-stack back-edges `(u . v)`. */
// local
function xaBeWasmScfgDfsKids(u: unknown, kids: unknown, vis: unknown, onStk: unknown, pushRev: unknown, back: unknown): unknown {
  if ((kids === null)) {
    return cons(pushRev, back);
  } else {
    const v = head(kids);
    if ((!((onStk.get(v) ?? null) === null))) {
      return xaBeWasmScfgDfsKids(u, tail(kids), vis, onStk, pushRev, cons(cons(u, v), back));
    } else if (((vis.get(v) ?? null) === null)) {
      return xaBeWasmScfgDfsKids(u, tail(kids), vis, onStk, cons(cons(sym("enter"), v), pushRev), back);
    } else {
      return xaBeWasmScfgDfsKids(u, tail(kids), vis, onStk, pushRev, back);
    }
  }
}

/** Prepend reversed list `xs` onto `ys` (preserving original order of `xs` at front of `ys`). */
// local
function xaBeWasmScfgPushRev(xs: unknown, ys: unknown): unknown {
  if ((xs === null)) {
    return ys;
  } else {
    return xaBeWasmScfgPushRev(tail(xs), cons(head(xs), ys));
  }
}

/** Iterative DFS from block 0 producing `(list rpo vis back-edges)`. */
// local
function xaBeWasmScfgDfs(stk: unknown, succs: unknown, vis: unknown, onStk: unknown, rpo: unknown, back: unknown): unknown {
  if ((stk === null)) {
    return [rpo, vis, back];
  } else {
    const top = head(stk);
    const rem = tail(stk);
    const tag = head(top);
    const u = tail(top);
    if (al_eq(tag, sym("exit"))) {
      return xaBeWasmScfgDfs(rem, succs, vis, mapPut(onStk, u, null), cons(u, rpo), back);
    } else if ((!((vis.get(u) ?? null) === null))) {
      return xaBeWasmScfgDfs(rem, succs, vis, onStk, rpo, back);
    } else {
      const vis1 = mapPut(vis, u, true);
      const on1 = mapPut(onStk, u, true);
      const kr = xaBeWasmScfgDfsKids(u, (succs.get(u) ?? null), vis1, on1, null, back);
      const stk1 = xaBeWasmScfgPushRev(reverse(head(kr)), cons(cons(sym("exit"), u), rem));
      return xaBeWasmScfgDfs(stk1, succs, vis1, on1, rpo, tail(kr));
    }
  }
}

/** Map each reachable block index in `rpo` to its RPO number `0..nr-1`, returning the `orig-bi -> rpo-idx` map. */
// local
function xaBeWasmScfgRpoPos(rpo: unknown, i: unknown, m: unknown): unknown {
  if ((rpo === null)) {
    return m;
  } else {
    return xaBeWasmScfgRpoPos(tail(rpo), al_wrap((i + 1n)), mapPut(m, head(rpo), i));
  }
}

/** Remap a single successor list from original block indices to RPO indices. */
// local
function xaBeWasmScfgMapIdxs(xs: unknown, rpos: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ri = (rpos.get(head(xs)) ?? null);
    return xaBeWasmScfgMapIdxs(tail(xs), rpos, ((ri === null) ? acc : cons(ri, acc)));
  }
}

/** Record RPO predecessor `u` onto every RPO successor in `vs` inside `rpreds`. */
// local
function xaBeWasmScfgAddPreds(u: unknown, vs: unknown, rpreds: unknown): unknown {
  if ((vs === null)) {
    return rpreds;
  } else {
    const v = head(vs);
    const cur = (rpreds.get(v) ?? null);
    return xaBeWasmScfgAddPreds(u, tail(vs), mapPut(rpreds, v, cons(u, ((cur === null) ? null : cur))));
  }
}

/** Populate RPO-indexed `rsuccs` and `rpreds` across `rpo` list from index `ri`. */
// local
function xaBeWasmScfgRgraph(rpo: unknown, ri: unknown, rpos: unknown, succs: unknown, rsuccs: unknown, rpreds: unknown): unknown {
  if ((rpo === null)) {
    return cons(rsuccs, rpreds);
  } else {
    const vs = xaBeWasmScfgMapIdxs((succs.get(head(rpo)) ?? null), rpos, null);
    return xaBeWasmScfgRgraph(tail(rpo), al_wrap((ri + 1n)), rpos, succs, mapPut(rsuccs, ri, vs), xaBeWasmScfgAddPreds(ri, vs, rpreds));
  }
}

/** Intersect two dominator tree paths in RPO indices (`a`, `b`) until they meet. */
// local
function xaBeWasmScfgDomInter(a: unknown, b: unknown, idom: unknown): unknown {
  if ((a === b)) {
    return a;
  } else if ((a > b)) {
    return xaBeWasmScfgDomInter((idom.get(a) ?? null), b, idom);
  } else {
    return xaBeWasmScfgDomInter(a, (idom.get(b) ?? null), idom);
  }
}

/** Compute candidate immediate dominator of RPO node `i` from its processed predecessors `ps`. */
// local
function xaBeWasmScfgIdomNode(ps: unknown, idom: unknown, cur: unknown): unknown {
  if ((ps === null)) {
    return cur;
  } else {
    const p = head(ps);
    if (((idom.get(p) ?? null) === null)) {
      return xaBeWasmScfgIdomNode(tail(ps), idom, cur);
    } else if ((cur === null)) {
      return xaBeWasmScfgIdomNode(tail(ps), idom, p);
    } else {
      return xaBeWasmScfgIdomNode(tail(ps), idom, xaBeWasmScfgDomInter(p, cur, idom));
    }
  }
}

/** One Cooper-Harvey-Kennedy sweep updating `idom` across RPO indices `1..nr-1`. */
// local
function xaBeWasmScfgIdomSweep(i: unknown, nr: unknown, rpreds: unknown, idom: unknown, changed: unknown): unknown {
  if ((i >= nr)) {
    return cons(idom, changed);
  } else {
    const ni = xaBeWasmScfgIdomNode((rpreds.get(i) ?? null), idom, null);
    const old = (idom.get(i) ?? null);
    const ch = (al_bool((!(ni === null))) && al_bool((!(al_equal(ni, old)))));
    return xaBeWasmScfgIdomSweep(al_wrap((i + 1n)), nr, rpreds, (al_truthy(ch) ? mapPut(idom, i, ni) : idom), (al_truthy(changed) ? changed : ch));
  }
}

/** Iterate dominator sweeps until fixed point. */
// local
function xaBeWasmScfgIdomFix(nr: unknown, rpreds: unknown, idom: unknown): unknown {
  const r = xaBeWasmScfgIdomSweep(1n, nr, rpreds, idom, null);
  if (al_truthy(tail(r))) {
    return xaBeWasmScfgIdomFix(nr, rpreds, head(r));
  } else {
    return head(r);
  }
}

/** True when RPO node `a` dominates RPO node `b` in dominator tree `idom`. */
// local
function xaBeWasmScfgDomP(a: unknown, b: unknown, idom: unknown): unknown {
  if ((a === b)) {
    return true;
  } else if (((b < a) || (b === 0n))) {
    return null;
  } else {
    return xaBeWasmScfgDomP(a, (idom.get(b) ?? null), idom);
  }
}

/** Verify reducibility: every DFS retreating edge `(u . v)` must have `v` dominating `u`. */
// local
function xaBeWasmScfgRedP(back: unknown, rpos: unknown, idom: unknown): unknown {
  if ((back === null)) {
    return true;
  } else if (al_truthy(xaBeWasmScfgDomP((rpos.get(tail(head(back))) ?? null), (rpos.get(head(head(back))) ?? null), idom))) {
    return xaBeWasmScfgRedP(tail(back), rpos, idom);
  } else {
    return null;
  }
}

/** Partition outgoing edges of RPO node `u` into DAG edges (`dsuccs`/`indeg`) and natural back-edges (`nbacks`). */
// local
function xaBeWasmScfgSplitU(u: unknown, vs: unknown, idom: unknown, dacc: unknown, indeg: unknown, nbacks: unknown): unknown {
  if ((vs === null)) {
    return [reverse(dacc), indeg, nbacks];
  } else {
    const v = head(vs);
    if (al_truthy(xaBeWasmScfgDomP(v, u, idom))) {
      return xaBeWasmScfgSplitU(u, tail(vs), idom, dacc, indeg, cons(cons(u, v), nbacks));
    } else {
      const c = (indeg.get(v) ?? null);
      return xaBeWasmScfgSplitU(u, tail(vs), idom, cons(v, dacc), mapPut(indeg, v, ((c === null) ? 1n : al_wrap((c + 1n)))), nbacks);
    }
  }
}

/** Partition all edges across RPO nodes `i..nr-1` into `(list dsuccs indeg nbacks)`. */
// local
function xaBeWasmScfgSplitEdges(i: unknown, nr: unknown, rsuccs: unknown, idom: unknown, dsuccs: unknown, indeg: unknown, nbacks: unknown): unknown {
  if ((i >= nr)) {
    return [dsuccs, indeg, nbacks];
  } else {
    const r = xaBeWasmScfgSplitU(i, (rsuccs.get(i) ?? null), idom, null, indeg, nbacks);
    return xaBeWasmScfgSplitEdges(al_wrap((i + 1n)), nr, rsuccs, idom, mapPut(dsuccs, i, nth(0n, r)), nth(1n, r), nth(2n, r));
  }
}

/** Backward BFS collecting all RPO nodes belonging to the natural loop of `(u -> h)` into `body`. */
// local
function xaBeWasmScfgLoopBfs(wl: unknown, rpreds: unknown, body: unknown): unknown {
  if ((wl === null)) {
    return body;
  } else {
    const ps = (rpreds.get(head(wl)) ?? null);
    return xaBeWasmScfgLoopBfsPs(ps, tail(wl), rpreds, body);
  }
}

/** Push unvisited predecessors `ps` onto backward BFS worklist `wl` and `body` set. */
// local
function xaBeWasmScfgLoopBfsPs(ps: unknown, wl: unknown, rpreds: unknown, body: unknown): unknown {
  if ((ps === null)) {
    return xaBeWasmScfgLoopBfs(wl, rpreds, body);
  } else {
    const p = head(ps);
    if (((body.get(p) ?? null) === null)) {
      return xaBeWasmScfgLoopBfsPs(tail(ps), cons(p, wl), rpreds, mapPut(body, p, true));
    } else {
      return xaBeWasmScfgLoopBfsPs(tail(ps), wl, rpreds, body);
    }
  }
}

/** Build natural loop body sets `loops[h]` for every natural back-edge `(u . h)` in `nbacks`. */
// local
function xaBeWasmScfgBuildLoops(nbacks: unknown, rpreds: unknown, loops: unknown): unknown {
  if ((nbacks === null)) {
    return loops;
  } else {
    const u = head(head(nbacks));
    const h = tail(head(nbacks));
    const cur = (() => {
      const b = (loops.get(h) ?? null);
      if ((b === null)) {
        return mapPut(new Map(), h, true);
      } else {
        return b;
      }
    })();
    const b1 = (((cur.get(u) ?? null) === null) ? xaBeWasmScfgLoopBfs([u], rpreds, mapPut(cur, u, true)) : cur);
    return xaBeWasmScfgBuildLoops(tail(nbacks), rpreds, mapPut(loops, h, b1));
  }
}

/** Find the innermost enclosing loop header `h != x` containing `x` (or -1 if top-level). */
// local
function xaBeWasmScfgParentOf(x: unknown, hs: unknown, loops: unknown, best: unknown, bestSz: unknown): unknown {
  if ((hs === null)) {
    return best;
  } else {
    const h = head(hs);
    const b = (loops.get(h) ?? null);
    const sz = al_len(b);
    if (((!(h === x)) && (!((b.get(x) ?? null) === null)) && (sz < bestSz))) {
      return xaBeWasmScfgParentOf(x, tail(hs), loops, h, sz);
    } else {
      return xaBeWasmScfgParentOf(x, tail(hs), loops, best, bestSz);
    }
  }
}

/** Map every RPO node `0..nr-1` to its innermost enclosing scope (`-1` or parent loop header). */
// local
function xaBeWasmScfgParents(i: unknown, nr: unknown, hs: unknown, loops: unknown, m: unknown): unknown {
  if ((i >= nr)) {
    return m;
  } else {
    return xaBeWasmScfgParents(al_wrap((i + 1n)), nr, hs, loops, mapPut(m, i, xaBeWasmScfgParentOf(i, hs, loops, -1n, 1000000000n)));
  }
}

/** Pick the best ready node from queue `rq`: defer cold dead-end blocks (`dsuccs == nil`), else smallest RPO index. */
// local
function xaBeWasmScfgPickBest(rq: unknown, cold: unknown, dsuccs: unknown, best: unknown): unknown {
  if ((rq === null)) {
    return best;
  } else {
    const x = head(rq);
    const xc = (al_bool((!((cold.get(x) ?? null) === null))) && al_bool(((dsuccs.get(x) ?? null) === null)));
    const bc = (
      (best === null)
        ? true
        : (
          al_bool((!((cold.get(best) ?? null) === null))) &&
          al_bool(((dsuccs.get(best) ?? null) === null))
        )
    );
    const better = (
      (best === null)
        ? true
        : al_or(((!al_truthy(xc)) ? bc : null), () => (al_eq(xc, bc) && al_bool((x < best))))
    );
    return xaBeWasmScfgPickBest(tail(rq), cold, dsuccs, (al_truthy(better) ? x : best));
  }
}

/** Remove element `target` from list `xs`. */
// local
function xaBeWasmScfgDel(xs: unknown, target: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((head(xs) === target)) {
    return xaBeWasmScfgPushRev(acc, tail(xs));
  } else {
    return xaBeWasmScfgDel(tail(xs), target, cons(head(xs), acc));
  }
}

/** Decrement DAG in-degrees of `vs` and enqueue newly zero-in-degree nodes into their scope's ready queue. */
// local
function xaBeWasmScfgRelease(vs: unknown, indeg: unknown, ready: unknown, parents: unknown): unknown {
  if ((vs === null)) {
    return cons(indeg, ready);
  } else {
    const v = head(vs);
    const d = al_wrap(((indeg.get(v) ?? null) - 1n));
    const ind1 = mapPut(indeg, v, d);
    if ((d === 0n)) {
      const sc = (parents.get(v) ?? null);
      const rq = (ready.get(sc) ?? null);
      return xaBeWasmScfgRelease(tail(vs), ind1, mapPut(ready, sc, cons(v, ((rq === null) ? null : rq))), parents);
    } else {
      return xaBeWasmScfgRelease(tail(vs), ind1, ready, parents);
    }
  }
}

/** Scope-respecting Kahn topological sort emitting every natural loop contiguously: `(list ord lstart lend)`. */
// local
function xaBeWasmScfgKahn(active: unknown, ready: unknown, indeg: unknown, dsuccs: unknown, loops: unknown, parents: unknown, cold: unknown, pos: unknown, emitted: unknown, lstart: unknown, lend: unknown): unknown {
  if ((active === null)) {
    return [reverse(emitted), lstart, lend];
  } else {
    const sc = head(active);
    const rq = (ready.get(sc) ?? null);
    if ((rq === null)) {
      return xaBeWasmScfgKahn(tail(active), ready, indeg, dsuccs, loops, parents, cold, pos, emitted, lstart, ((sc >= 0n) ? mapPut(lend, sc, al_wrap((pos - 1n))) : lend));
    } else {
      const u = xaBeWasmScfgPickBest(rq, cold, dsuccs, null);
      const rdy0 = mapPut(ready, sc, xaBeWasmScfgDel(rq, u, null));
      const rel = xaBeWasmScfgRelease((dsuccs.get(u) ?? null), indeg, rdy0, parents);
      const isHdr = al_bool((!((loops.get(u) ?? null) === null)));
      return xaBeWasmScfgKahn((al_truthy(isHdr) ? cons(u, active) : active), tail(rel), head(rel), dsuccs, loops, parents, cold, al_wrap((pos + 1n)), cons(u, emitted), (al_truthy(isHdr) ? mapPut(lstart, u, pos) : lstart), lend);
    }
  }
}

/** Map RPO indices `0..nr-1` to whether the corresponding original block carries `(attrs cold)`. */
// local
function xaBeWasmScfgColdMap(rpo: unknown, ri: unknown, blks: unknown, m: unknown): unknown {
  if ((rpo === null)) {
    return m;
  } else {
    const b = xaAirVBlkAt(blks, head(rpo));
    return xaBeWasmScfgColdMap(tail(rpo), al_wrap((ri + 1n)), blks, (al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(b), "cold")) ? mapPut(m, ri, true) : m));
  }
}

/** Build reordered block list from Kahn RPO order `ord` and RPO-to-orig vector `rpo-vec`. */
// local
function xaBeWasmScfgReorderBlks(ord: unknown, rpoVec: unknown, blks: unknown, acc: unknown): unknown {
  if ((ord === null)) {
    return xaAirListToVec(reverse(acc));
  } else {
    return xaBeWasmScfgReorderBlks(tail(ord), rpoVec, blks, cons(xaAirVBlkAt(blks, al_vec_ref(rpoVec, head(ord))), acc));
  }
}

/** Translate `lstart`/`lend` from RPO header keys to new emitted positions `new-pos -> new-end`. */
// local
function xaBeWasmScfgRemapLoops(hs: unknown, lstart: unknown, lend: unknown, m: unknown): unknown {
  if ((hs === null)) {
    return m;
  } else {
    const h = head(hs);
    const s = (lstart.get(h) ?? null);
    const e = (lend.get(h) ?? null);
    return xaBeWasmScfgRemapLoops(tail(hs), lstart, lend, (((s === null) || (e === null)) ? m : mapPut(m, s, e)));
  }
}

/** Certify every edge `u -> v` of `blks1` is either strictly forward (`v > u`) or a back-edge inside `[v, lend[v]]`. */
// local
function xaBeWasmScfgCertVs(u: unknown, vs: unknown, lend: unknown): unknown {
  if ((vs === null)) {
    return true;
  } else if ((head(vs) > u)) {
    return xaBeWasmScfgCertVs(u, tail(vs), lend);
  } else if (al_truthy((() => {
    const e = (lend.get(head(vs)) ?? null);
    return (al_bool((!(e === null))) && al_bool((u <= e)));
  })())) {
    return xaBeWasmScfgCertVs(u, tail(vs), lend);
  } else {
    return null;
  }
}

/** Certify all blocks `i..nr-1` in `blks1` satisfy the structured edge invariant. */
// local
function xaBeWasmScfgCertEdges(i: unknown, nr: unknown, succs1: unknown, lend: unknown): unknown {
  if ((i >= nr)) {
    return true;
  } else if (al_truthy(xaBeWasmScfgCertVs(i, (succs1.get(i) ?? null), lend))) {
    return xaBeWasmScfgCertEdges(al_wrap((i + 1n)), nr, succs1, lend);
  } else {
    return null;
  }
}

/** Certify loop intervals `lend` are pairwise disjoint or strictly nested (`h1 < h2` -> `e1 < h2` or `e2 <= e1`). */
// local
function xaBeWasmScfgCertPair(h1: unknown, e1: unknown, hs: unknown, lend: unknown): unknown {
  if ((hs === null)) {
    return true;
  } else {
    const h2 = head(hs);
    const e2 = (lend.get(h2) ?? null);
    const ok = ((h1 === h2) ? true : ((h1 < h2) ? (al_bool((e1 < h2)) || al_bool((e2 <= e1))) : (al_bool((e2 < h1)) || al_bool((e1 <= e2)))));
    if (al_truthy(ok)) {
      return xaBeWasmScfgCertPair(h1, e1, tail(hs), lend);
    } else {
      return null;
    }
  }
}

/** Certify all loop intervals in `hs` are properly nested. */
// local
function xaBeWasmScfgCertLoops(hs: unknown, allHs: unknown, lend: unknown): unknown {
  if ((hs === null)) {
    return true;
  } else if (al_truthy(xaBeWasmScfgCertPair(head(hs), (lend.get(head(hs)) ?? null), allHs, lend))) {
    return xaBeWasmScfgCertLoops(tail(hs), allHs, lend);
  } else {
    return null;
  }
}

/** Mark forward targets `j >= min-j` in `blks1` needing a structured `(block` label, skipping inlined diamond joins. */
// local
function xaBeWasmScfgMarkVs(vs: unknown, minJ: unknown, skipJ: unknown, m: unknown): unknown {
  if ((vs === null)) {
    return m;
  } else {
    const v = head(vs);
    return xaBeWasmScfgMarkVs(tail(vs), minJ, skipJ, (((v >= minJ) && (!(al_equal(v, skipJ)))) ? mapPut(m, v, true) : m));
  }
}

/** Collect all forward label targets across blocks `i..nr-1` of `blks1`. */
// local
function xaBeWasmScfgNeedLbls(blks1: unknown, succs1: unknown, inlif: unknown, i: unknown, nr: unknown, m: unknown): unknown {
  if ((i >= nr)) {
    return m;
  } else {
    const tm = xaAirBlkTerm(xaAirVBlkAt(blks1, i));
    const minJ = (
      ((!(tm === null)) && al_equal(al_str(xaAirTermOp(tm)), "switch"))
        ? al_wrap((i + 1n))
        : al_wrap((i + 2n))
    );
    const il = (inlif.get(i) ?? null);
    const is2 = (al_bool((!(il === null))) && pairp(tail(tail(tail(tail(il))))));
    const m1 = (
      al_truthy(is2)
        ? m
        : xaBeWasmScfgMarkVs((succs1.get(i) ?? null), minJ, ((il === null) ? null : nth(1n, il)), m)
    );
    return xaBeWasmScfgNeedLbls(blks1, succs1, inlif, (al_truthy(is2) ? al_wrap((i + 3n)) : al_wrap((i + 1n))), nr, m1);
  }
}

/** Build a set of block indices that are the closing end of any loop in `lend`. */
// local
function xaBeWasmScfgEndSet(hs: unknown, lend: unknown, m: unknown): unknown {
  if ((hs === null)) {
    return m;
  } else {
    return xaBeWasmScfgEndSet(tail(hs), lend, mapPut(m, (lend.get(head(hs)) ?? null), true));
  }
}

/** True when `mid`'s terminator can be emitted cleanly inline inside `(if 64 ... end)` falling through to `join`. */
// local
function xaBeWasmScfgInlifTmOkP(tm: unknown, bidx1: unknown, mid: unknown, join: unknown): unknown {
  if ((tm === null)) {
    return null;
  } else {
    const op = al_str(xaAirTermOp(tm));
    const args = xaAirTermArgs(tm);
    if ((al_equal(op, "trap") || al_equal(op, "ret") || al_equal(op, "unreachable"))) {
      return true;
    } else if (al_equal(op, "jump")) {
      return al_bool(((bidx1.get(xaAirVOpArg1(head(args))) ?? null) === join));
    } else if (al_equal(op, "br")) {
      const bt = nth(1n, args);
      const bf = nth(2n, args);
      const ti = (bidx1.get(xaAirVOpArg1(bt)) ?? null);
      const fi = (bidx1.get(xaAirVOpArg1(bf)) ?? null);
      return (
        (
          al_bool((ti === join)) &&
          (
            al_bool((!(fi === join))) &&
            (al_bool((!(fi === mid))) && al_bool((xaAirVOpArg2(bf) === null)))
          )
        ) ||
        (
          al_bool((fi === join)) &&
          (
            al_bool((!(ti === join))) &&
            (al_bool((!(ti === mid))) && al_bool((xaAirVOpArg2(bt) === null)))
          )
        )
      );
    } else {
      return null;
    }
  }
}

/** Detect 1-block acyclic `if` diamonds `(bi, mid=bi+1, join=bi+2)` eligible for inline `(if 64 ... end)` emission. */
// local
function xaBeWasmScfgInlifScan(blks1: unknown, bidx1: unknown, preds1: unknown, lend: unknown, ends: unknown, i: unknown, nr: unknown, inlif: unknown, skip: unknown): unknown {
  if ((al_wrap((i + 2n)) >= nr)) {
    return cons(inlif, skip);
  } else if ((!((skip.get(i) ?? null) === null))) {
    return xaBeWasmScfgInlifScan(blks1, bidx1, preds1, lend, ends, al_wrap((i + 1n)), nr, inlif, skip);
  } else {
    const bi = i;
    const mid = al_wrap((i + 1n));
    const join = al_wrap((i + 2n));
    const tm = xaAirBlkTerm(xaAirVBlkAt(blks1, bi));
    const ok0 = (
      (!(tm === null))
        ? (
          al_equal(al_str(xaAirTermOp(tm)), "br")
            ? (
              al_equal((preds1.get(mid) ?? null), [bi])
                ? (
                  (xaAirBlkParams(xaAirVBlkAt(blks1, mid)) === null)
                    ? (
                      ((lend.get(mid) ?? null) === null)
                        ? (
                          ((lend.get(join) ?? null) === null)
                            ? (
                              ((ends.get(bi) ?? null) === null)
                                ? (
                                  ((ends.get(mid) ?? null) === null)
                                    ? xaBeWasmScfgInlifTmOkP(xaAirBlkTerm(xaAirVBlkAt(blks1, mid)), bidx1, mid, join)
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
    if ((!al_truthy(ok0))) {
      const il2 = xaBeWasmScfgInlif2Try(blks1, bidx1, preds1, lend, ends, bi, nr);
      if ((!(il2 === null))) {
        return xaBeWasmScfgInlifScan(blks1, bidx1, preds1, lend, ends, al_wrap((i + 3n)), nr, mapPut(inlif, bi, il2), mapPut(mapPut(skip, al_wrap((bi + 1n)), true), al_wrap((bi + 2n)), true));
      } else {
        return xaBeWasmScfgInlifScan(blks1, bidx1, preds1, lend, ends, al_wrap((i + 1n)), nr, inlif, skip);
      }
    } else {
      const args = xaAirTermArgs(tm);
      const bt = nth(1n, args);
      const bf = nth(2n, args);
      const ti = (bidx1.get(xaAirVOpArg1(bt)) ?? null);
      const fi = (bidx1.get(xaAirVOpArg1(bf)) ?? null);
      const case1 = (al_bool((ti === join)) && (al_bool((fi === mid)) && al_bool((xaAirVOpArg2(bf) === null))));
      const case2 = (al_bool((fi === join)) && (al_bool((ti === mid)) && al_bool((xaAirVOpArg2(bt) === null))));
      if ((al_truthy(case1) || al_truthy(case2))) {
        const ej = (al_truthy(case1) ? bt : bf);
        const invP = case1;
        return xaBeWasmScfgInlifScan(blks1, bidx1, preds1, lend, ends, al_wrap((i + 2n)), nr, mapPut(inlif, bi, [mid, join, ej, invP]), mapPut(skip, mid, true));
      } else {
        return xaBeWasmScfgInlifScan(blks1, bidx1, preds1, lend, ends, al_wrap((i + 1n)), nr, inlif, skip);
      }
    }
  }
}

/** Build `(cons inlif inlif-skip)` map of inlineable 1-block acyclic `if` diamonds for `blks1`. */
// local
function xaBeWasmScfgInlifPlan(blks1: unknown, bidx1: unknown, succs1: unknown, lend: unknown, nr: unknown): unknown {
  const preds1 = xaBeWasmScfgPredsFromSuccs(0n, nr, succs1, new Map());
  const ends = xaBeWasmScfgEndSet(mapKeys(lend), lend, new Map());
  return xaBeWasmScfgInlifScan(blks1, bidx1, preds1, lend, ends, 0n, nr, new Map(), new Map());
}

/** Build predecessor map `preds[v]` from successor map `succs[i]` across `i..nr-1`. */
// local
function xaBeWasmScfgPredsFromSuccs(i: unknown, nr: unknown, succs: unknown, preds: unknown): unknown {
  if ((i >= nr)) {
    return preds;
  } else {
    return xaBeWasmScfgPredsFromSuccs(al_wrap((i + 1n)), nr, succs, xaBeWasmScfgAddPreds(i, (succs.get(i) ?? null), preds));
  }
}

/** Emit the terminator of an inlined `mid` block inside `(if 64 ... end)` at nesting offset `d = 1`, falling out to `join`. */
// local
function xaBeWasmScfgEmitMidTerm(tm: unknown, mid: unknown, join: unknown, fx_2: unknown, mc: unknown, acc: unknown): unknown {
  const op = al_str(xaAirTermOp(tm));
  const args = xaAirTermArgs(tm);
  if (al_equal(op, "jump")) {
    return xaBeWasmEdgeCopy(head(args), join, fx_2, mc, acc);
  } else if (al_equal(op, "br")) {
    const c0 = nth(0n, args);
    const bt = nth(1n, args);
    const bf = nth(2n, args);
    const ti = xaBeWasmEdgeIdx(bt, fx_2);
    const other = ((ti === join) ? bf : bt);
    const jedge = ((ti === join) ? bt : bf);
    const r0 = xaBeWasmPushBrCond(c0, al_bool((ti === join)), fx_2, mc, acc);
    const a1 = xaBeWasmBrif(other, mid, 1n, fx_2, head(r0));
    return xaBeWasmEdgeCopy(jedge, join, fx_2, tail(r0), a1);
  } else {
    return xaBeWasmLowerTerm(tm, mid, fx_2, mc, acc);
  }
}

/** Emit block `bi` together with its inlined 1-arm or 2-arm diamond (`select` when pure 1-param, else `if 64`). */
export function xaBeWasmScfgEmitInlif(blks: unknown, bi: unknown, il: unknown, fx_2: unknown, mc: unknown, acc: unknown): unknown {
  if (pairp(tail(tail(tail(tail(il)))))) {
    return xaBeWasmScfgEmitInlif2(blks, bi, il, fx_2, mc, acc);
  } else {
    const mid = nth(0n, il);
    const join = nth(1n, il);
    const ej = nth(2n, il);
    const invP = nth(3n, il);
    const b0 = xaAirVBlkAt(blks, bi);
    const i0 = xaAirBlkInsts(b0);
    const r0 = xaBeWasmEmitInsts(i0, 0n, xaAirVNinsts(i0), bi, fx_2, mc, acc);
    const bm = xaAirVBlkAt(blks, mid);
    const c0 = nth(0n, xaAirTermArgs(xaAirBlkTerm(b0)));
    const sel = xaBeWasmScfgTrySelect(bm, join, ej, c0, invP, fx_2, tail(r0), head(r0));
    if ((!(sel === null))) {
      return sel;
    } else {
      const r1 = xaBeWasmEdgeCopy(ej, join, fx_2, tail(r0), head(r0));
      const r2 = xaBeWasmPushBrCond(c0, invP, fx_2, tail(r1), head(r1));
      const im = xaAirBlkInsts(bm);
      const r3 = xaBeWasmEmitInsts(
        im,
        0n,
        xaAirVNinsts(im),
        mid,
        mapPut(fx_2, "cur-bi", mid),
        tail(r2),
        xaObjWasmIf(64n, head(r2))
      );
      const r4 = xaBeWasmScfgEmitMidTerm(xaAirBlkTerm(bm), mid, join, mapPut(fx_2, "cur-bi", mid), tail(r3), head(r3));
      return cons(xaObjWasmEnd(head(r4)), tail(r4));
    }
  }
}

/** Find largest loop header `h < t` with `t <= lend[h]`, or `-1` if `t` belongs to root scope. */
// local
function xaBeWasmScfgOwner(t0: unknown, hs: unknown, lend: unknown, best: unknown): unknown {
  if ((hs === null)) {
    return best;
  } else {
    const h = head(hs);
    const e = (lend.get(h) ?? null);
    return xaBeWasmScfgOwner(t0, tail(hs), lend, (((h < t0) && (t0 <= e) && (h > best)) ? h : best));
  }
}

/** Insert integer `x` into descending-sorted list `xs`. */
// local
function xaBeWasmScfgInsDesc(x: unknown, xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return xaBeWasmScfgPushRev(acc, [x]);
  } else if ((x > head(xs))) {
    return xaBeWasmScfgPushRev(acc, cons(x, xs));
  } else {
    return xaBeWasmScfgInsDesc(x, tail(xs), cons(head(xs), acc));
  }
}

/** Group forward target blocks `ts` into `scope-targets[owner]`, sorted descending (largest opened outermost). */
// local
function xaBeWasmScfgScopeTgts(ts: unknown, hs: unknown, lend: unknown, m: unknown): unknown {
  if ((ts === null)) {
    return m;
  } else {
    const t0 = head(ts);
    const ow = xaBeWasmScfgOwner(t0, hs, lend, -1n);
    const cur = (() => {
      const c = (m.get(ow) ?? null);
      if ((c === null)) {
        return null;
      } else {
        return c;
      }
    })();
    return xaBeWasmScfgScopeTgts(tail(ts), hs, lend, mapPut(m, ow, xaBeWasmScfgInsDesc(t0, cur, null)));
  }
}

/** Mark all non-cold blocks inside any loop `[h, lend[h]]` into `m`. */
// local
function xaBeWasmScfgInLoopRange(i: unknown, e: unknown, blks1: unknown, m: unknown): unknown {
  if ((i > e)) {
    return m;
  } else {
    const b = xaAirVBlkAt(blks1, i);
    return xaBeWasmScfgInLoopRange(al_wrap((i + 1n)), e, blks1, (al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(b), "cold")) ? m : mapPut(m, i, true)));
  }
}

/** Build set of non-cold loop blocks across all loop headers `hs`. */
// local
function xaBeWasmScfgInLoops(hs: unknown, lend: unknown, blks1: unknown, m: unknown): unknown {
  if ((hs === null)) {
    return m;
  } else {
    return xaBeWasmScfgInLoops(tail(hs), lend, blks1, xaBeWasmScfgInLoopRange(head(hs), (lend.get(head(hs)) ?? null), blks1, m));
  }
}

/** Plan reducible structured CFG for `blks`: returns `(list blks1 lend need-lbl scope-tgts in-loop-blks)` or `nil`. */
export function xaBeWasmScfgPlan(blks: unknown, nb: unknown, hasHnd: unknown): unknown {
  if ((al_truthy(hasHnd) || (nb <= 0n))) {
    return null;
  } else {
    const bidx0 = xaBeWasmBidxLoop(blks, 0n, nb, new Map());
    const succs0 = xaBeWasmScfgSuccs(blks, 0n, nb, bidx0, new Map());
    const dr = xaBeWasmScfgDfs([cons(sym("enter"), 0n)], succs0, new Map(), new Map(), null, null);
    const rpo = nth(0n, dr);
    const nr = xaListLen(rpo);
    const rpos = xaBeWasmScfgRpoPos(rpo, 0n, new Map());
    const rg = xaBeWasmScfgRgraph(rpo, 0n, rpos, succs0, new Map(), new Map());
    const idom = xaBeWasmScfgIdomFix(nr, tail(rg), mapPut(new Map(), 0n, 0n));
    if ((!(al_truthy(xaBeWasmScfgRedP(nth(2n, dr), rpos, idom))))) {
      return null;
    } else {
      const sp = xaBeWasmScfgSplitEdges(0n, nr, head(rg), idom, new Map(), new Map(), null);
      const loops = xaBeWasmScfgBuildLoops(nth(2n, sp), tail(rg), new Map());
      const hs = mapKeys(loops);
      const parents = xaBeWasmScfgParents(0n, nr, hs, loops, new Map());
      const cold = xaBeWasmScfgColdMap(rpo, 0n, blks, new Map());
      const kr = xaBeWasmScfgKahn([-1n], mapPut(new Map(), -1n, [0n]), nth(1n, sp), nth(0n, sp), loops, parents, cold, 0n, null, new Map(), new Map());
      const ord = nth(0n, kr);
      if ((!((xaListLen(ord) === nr) && pairp(ord) && (head(ord) === 0n)))) {
        return null;
      } else {
        const blks1 = xaBeWasmScfgReorderBlks(ord, xaAirListToVec(rpo), blks, null);
        const lend = xaBeWasmScfgRemapLoops(hs, nth(1n, kr), nth(2n, kr), new Map());
        const bidx1 = xaBeWasmBidxLoop(blks1, 0n, nr, new Map());
        const succs1 = xaBeWasmScfgSuccs(blks1, 0n, nr, bidx1, new Map());
        const lhs = mapKeys(lend);
        if ((al_truthy(xaBeWasmScfgCertEdges(0n, nr, succs1, lend)) &&
          al_truthy(xaBeWasmScfgCertLoops(lhs, lhs, lend)))) {
          const ilp = xaBeWasmScfgInlifPlan(blks1, bidx1, succs1, lend, nr);
          const nlbl = xaBeWasmScfgNeedLbls(blks1, succs1, head(ilp), 0n, nr, new Map());
          const stgts = xaBeWasmScfgScopeTgts(mapKeys(nlbl), lhs, lend, new Map());
          const ilb = xaBeWasmScfgInLoops(lhs, lend, blks1, new Map());
          return [blks1, lend, nlbl, stgts, ilb, head(ilp), tail(ilp)];
        } else {
          return null;
        }
      }
    }
  }
}

/** Look up Wasm branch depth of `(cons kind target)` on label stack `lstack`, adding nesting offset `d`. */
export function xaBeWasmScfgDepth(kind: unknown, target: unknown, d: unknown, lstack: unknown): unknown {
  if ((lstack === null)) {
    throw new Error(("xa-be-wasm: missing structured label " + al_str(target)));
  } else if ((al_eq(head(head(lstack)), kind) && (tail(head(lstack)) === target))) {
    return d;
  } else {
    return xaBeWasmScfgDepth(kind, target, al_wrap((d + 1n)), tail(lstack));
  }
}

/** Open `(block 64)` for each target in `ts` (already descending), pushing `(cons 'blk t)` onto `lstack`. */
export function xaBeWasmScfgOpenBlks(ts: unknown, lstack: unknown, acc: unknown): unknown {
  if ((ts === null)) {
    return cons(lstack, acc);
  } else {
    return xaBeWasmScfgOpenBlks(tail(ts), cons(cons(sym("blk"), head(ts)), lstack), xaObjWasmBlock(64n, acc));
  }
}

/** Close any loops on top of `lstack` whose `lend` equals `bi`. */
export function xaBeWasmScfgCloseLoops(bi: unknown, lend: unknown, lstack: unknown, acc: unknown): unknown {
  if ((pairp(lstack) &&
    al_eq(head(head(lstack)), sym("loop")) &&
    ((lend.get(tail(head(lstack))) ?? null) === bi))) {
    return xaBeWasmScfgCloseLoops(bi, lend, tail(lstack), xaObjWasmEnd(acc));
  } else {
    return cons(lstack, acc);
  }
}

/** Emit a 2-version guarded SIMD loop (`if (all_in_bounds) { unchecked } else { checked } end`) for blocks `bi, bi+1`. */
// local
function xaBeWasmScfgEmitVlh(blks: unknown, bi: unknown, ve: unknown, ls1: unknown, a1: unknown, fx_2: unknown, mc: unknown): unknown {
  const gr = xaBeWasmVlhEmitGuard(tail(ve), fx_2, mc, a1);
  const lsIf = cons(cons(sym("if"), -1n), ls1);
  const lsLp = cons(cons(sym("loop"), bi), lsIf);
  const aIf = xaObjWasmLoop(64n, xaObjWasmIf(64n, head(gr)));
  const fskip = xaBeWasmVlhMergeSkip(mapKeys(head(ve)), head(ve), (fx_2.get("mchk-skip") ?? null));
  const fxF = mapPut(mapPut(fx_2, "mchk-skip", fskip), "lstack", lsLp);
  const rf0 = xaBeWasmEmitBlk(xaAirVBlkAt(blks, bi), bi, mapPut(fxF, "cur-bi", bi), tail(gr), aIf);
  const rf1 = xaBeWasmEmitBlk(
    xaAirVBlkAt(blks, al_wrap((bi + 1n))),
    al_wrap((bi + 1n)),
    mapPut(fxF, "cur-bi", al_wrap((bi + 1n))),
    tail(rf0),
    head(rf0)
  );
  const aEl = xaObjWasmLoop(64n, xaObjWasmElse(xaObjWasmEnd(head(rf1))));
  const fxS = mapPut(fx_2, "lstack", lsLp);
  const rs0 = xaBeWasmEmitBlk(xaAirVBlkAt(blks, bi), bi, mapPut(fxS, "cur-bi", bi), tail(rf1), aEl);
  const rs1 = xaBeWasmEmitBlk(
    xaAirVBlkAt(blks, al_wrap((bi + 1n))),
    al_wrap((bi + 1n)),
    mapPut(fxS, "cur-bi", al_wrap((bi + 1n))),
    tail(rs0),
    head(rs0)
  );
  return cons(xaObjWasmEnd(xaObjWasmEnd(head(rs1))), tail(rs1));
}

/** Emit blocks `bi..nb-1` of a certified structured CFG, maintaining exact Wasm label stack `lstack`. */
// local
function xaBeWasmScfgEmitBlks(blks: unknown, bi: unknown, nb: unknown, lend: unknown, nlbl: unknown, stgts: unknown, inlif: unknown, iskip: unknown, lstack: unknown, fx_2: unknown, mc: unknown, acc: unknown): unknown {
  if ((bi >= nb)) {
    if ((lstack === null)) {
      return cons(acc, mc);
    } else {
      throw new Error("xa-be-wasm: unclosed structured CFG labels at end of function");
    }
  } else if ((!((iskip.get(bi) ?? null) === null))) {
    return xaBeWasmScfgEmitBlks(blks, al_wrap((bi + 1n)), nb, lend, nlbl, stgts, inlif, iskip, lstack, fx_2, mc, acc);
  } else {
    const closeB = (
      pairp(lstack) &&
      (al_eq(head(head(lstack)), sym("blk")) && al_bool((tail(head(lstack)) === bi)))
    );
    const _chk = (
      ((!((nlbl.get(bi) ?? null) === null)) && (!al_truthy(closeB)))
        ? (() => { throw new Error("xa-be-wasm: misaligned structured block label"); })()
        : true
    );
    const ls1 = (al_truthy(closeB) ? tail(lstack) : lstack);
    const a1 = (al_truthy(closeB) ? xaObjWasmEnd(acc) : acc);
    const isLp = al_bool((!((lend.get(bi) ?? null) === null)));
    const sp = (al_truthy(isLp) ? (fx_2.get("mchk-span") ?? null) : null);
    const gh = (
      (al_truthy(isLp) && (!(sp === null)) && (!(al_truthy(xaBeWasmO(mc, "compact")))))
        ? (() => {
          const gm = (sp.get("ghoist") ?? null);
          if ((gm === null)) {
            return null;
          } else {
            return (gm.get(bi) ?? null);
          }
        })()
        : null
    );
    const hlst = (
      (al_truthy(isLp) && (!(sp === null)))
        ? (() => {
          const lh = (sp.get("lhoist") ?? null);
          if ((lh === null)) {
            return null;
          } else {
            return (lh.get(bi) ?? null);
          }
        })()
        : null
    );
    const ve = (
      (al_truthy(isLp) &&
        (gh === null) &&
        (hlst === null) &&
        (!(al_truthy(xaBeWasmO(mc, "compact")))) &&
        (!(sp === null)) &&
        ((inlif.get(bi) ?? null) === null) &&
        ((inlif.get(al_wrap((bi + 1n))) ?? null) === null) &&
        ((nlbl.get(al_wrap((bi + 1n))) ?? null) === null))
        ? (() => {
          const vlh = (sp.get("vlh") ?? null);
          if ((vlh === null)) {
            return null;
          } else {
            return (vlh.get(bi) ?? null);
          }
        })()
        : null
    );
    if ((!(gh === null))) {
      const le = (lend.get(bi) ?? null);
      const gr = xaBeWasmScfgEmitGuardedLoop(blks, bi, le, lend, nlbl, stgts, inlif, iskip, gh, ls1, fx_2, mc, a1);
      return xaBeWasmScfgEmitBlks(blks, al_wrap((le + 1n)), nb, lend, nlbl, stgts, inlif, iskip, nth(0n, gr), fx_2, nth(2n, gr), nth(1n, gr));
    } else if ((!(ve === null))) {
      const vr = xaBeWasmScfgEmitVlh(blks, bi, ve, ls1, a1, fx_2, mc);
      const vcl = xaBeWasmScfgCloseLoops(al_wrap((bi + 1n)), lend, ls1, head(vr));
      return xaBeWasmScfgEmitBlks(blks, al_wrap((bi + 2n)), nb, lend, nlbl, stgts, inlif, iskip, head(vcl), fx_2, tail(vr), tail(vcl));
    } else {
      const hr = ((hlst === null) ? cons(a1, mc) : xaBeWasmLhoistEmitList(hlst, fx_2, mc, a1));
      const ls2 = (al_truthy(isLp) ? cons(cons(sym("loop"), bi), ls1) : ls1);
      const a2 = (al_truthy(isLp) ? xaObjWasmLoop(64n, head(hr)) : head(hr));
      const opn = (al_truthy(isLp) ? xaBeWasmScfgOpenBlks((stgts.get(bi) ?? null), ls2, a2) : cons(ls2, a2));
      const fx1 = mapPut(mapPut(fx_2, "lstack", head(opn)), "cur-bi", bi);
      const il = (inlif.get(bi) ?? null);
      const r = (
        (il === null)
          ? xaBeWasmEmitBlk(xaAirVBlkAt(blks, bi), bi, fx1, tail(hr), tail(opn))
          : xaBeWasmScfgEmitInlif(blks, bi, il, fx1, tail(hr), tail(opn))
      );
      const cl = xaBeWasmScfgCloseLoops(bi, lend, head(opn), head(r));
      return xaBeWasmScfgEmitBlks(blks, al_wrap((bi + 1n)), nb, lend, nlbl, stgts, inlif, iskip, head(cl), fx_2, tail(r), tail(cl));
    }
  }
}

/** Emit a function body using its certified reducible structured CFG plan (zero `$tpc`, zero `br_table`). */
export function xaBeWasmScfgEmitBody(fn: unknown, fx_2: unknown, mc: unknown): unknown {
  const scfg = (fx_2.get("scfg") ?? null);
  const blks = nth(0n, scfg);
  const lend = nth(1n, scfg);
  const nlbl = nth(2n, scfg);
  const stgts = nth(3n, scfg);
  const inlif = nth(5n, scfg);
  const iskip = nth(6n, scfg);
  const a0 = xaBeWasmInitSlotParams(fn, fx_2, xaBeWasmPro(fx_2, mc, xaBeWasmAllocPro(xaAirFnName(fn), mc, null)));
  const a0b = (
    al_truthy((fx_2.get("use-tlim8") ?? null))
      ? xaObjWasmLocalSet((fx_2.get("tlim8") ?? null), xaObjWasmGlobalGet(xaBeWasmGLim(8n), a0))
      : a0
  );
  const opn = xaBeWasmScfgOpenBlks((stgts.get(-1n) ?? null), null, a0b);
  const r = xaBeWasmScfgEmitBlks(blks, 0n, (fx_2.get("nb") ?? null), lend, nlbl, stgts, inlif, iskip, head(opn), fx_2, mc, tail(opn));
  return cons(xaObjWasmUnreachable(head(r)), tail(r));
}

/** AIR fixture testing 2-deep nested natural loops, phi-swap diamonds, and 2-entry irreducible CFG fallback. */
// local
function xaBeWasmScfgFixture(): unknown {
  return [
    sym("air-module"),
    sym("wasmscfg"),
    [
      sym("func"),
      sym("nested2"),
      [[sym("n"), sym("i64")], [sym("m"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), [sym("effects"), sym("div")], [sym("caps")]],
      [
        sym("block"),
        sym("entry"),
        [[sym("n"), sym("i64")], [sym("m"), sym("i64")]],
        [sym("jump"), [sym("outer"), [sym("i"), 0n], [sym("i"), 0n]]]
      ],
      [
        sym("block"),
        sym("outer"),
        [[sym("i"), sym("i64")], [sym("acc"), sym("i64")]],
        [sym("="), [sym("co"), sym("b1")], [sym("l.lt"), sym("i"), sym("n")]],
        [sym("br"), sym("co"), [sym("inner"), [sym("i"), 0n], sym("acc")], [sym("done"), sym("acc")]]
      ],
      [
        sym("block"),
        sym("inner"),
        [[sym("j"), sym("i64")], [sym("s"), sym("i64")]],
        [sym("="), [sym("ci"), sym("b1")], [sym("l.lt"), sym("j"), sym("m")]],
        [sym("br"), sym("ci"), sym("step"), sym("next")]
      ],
      [
        sym("block"),
        sym("step"),
        null,
        [sym("="), [sym("p"), sym("i64")], [sym("l.mul"), sym("i"), sym("j")]],
        [sym("="), [sym("s1"), sym("i64")], [sym("l.add"), sym("s"), sym("p")]],
        [sym("="), [sym("j1"), sym("i64")], [sym("l.add"), sym("j"), [sym("i"), 1n]]],
        [sym("jump"), [sym("inner"), sym("j1"), sym("s1")]]
      ],
      [
        sym("block"),
        sym("next"),
        null,
        [sym("="), [sym("i1"), sym("i64")], [sym("l.add"), sym("i"), [sym("i"), 1n]]],
        [sym("jump"), [sym("outer"), sym("i1"), sym("s")]]
      ],
      [sym("block"), sym("done"), [[sym("r"), sym("i64")]], [sym("ret"), sym("r")]]
    ],
    [
      sym("func"),
      sym("irred"),
      [[sym("c"), sym("b1")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), [sym("effects"), sym("div")], [sym("caps")]],
      [
        sym("block"),
        sym("entry"),
        [[sym("c"), sym("b1")], [sym("n"), sym("i64")]],
        [sym("br"), sym("c"), [sym("ba"), sym("n"), [sym("i"), 1n]], [sym("bb"), sym("n"), [sym("i"), 2n]]]
      ],
      [
        sym("block"),
        sym("ba"),
        [[sym("ka"), sym("i64")], [sym("sa"), sym("i64")]],
        [sym("="), [sym("da"), sym("b1")], [sym("l.le"), sym("ka"), [sym("i"), 0n]]],
        [sym("="), [sym("ka1"), sym("i64")], [sym("l.sub"), sym("ka"), [sym("i"), 1n]]],
        [sym("="), [sym("sa1"), sym("i64")], [sym("l.add"), sym("sa"), [sym("i"), 10n]]],
        [sym("br"), sym("da"), [sym("exit"), sym("sa")], [sym("bb"), sym("ka1"), sym("sa1")]]
      ],
      [
        sym("block"),
        sym("bb"),
        [[sym("kb"), sym("i64")], [sym("sb"), sym("i64")]],
        [sym("="), [sym("db"), sym("b1")], [sym("l.le"), sym("kb"), [sym("i"), 0n]]],
        [sym("="), [sym("kb1"), sym("i64")], [sym("l.sub"), sym("kb"), [sym("i"), 1n]]],
        [sym("="), [sym("sb1"), sym("i64")], [sym("l.add"), sym("sb"), [sym("i"), 3n]]],
        [sym("br"), sym("db"), [sym("exit"), sym("sb")], [sym("ba"), sym("kb1"), sym("sb1")]]
      ],
      [sym("block"), sym("exit"), [[sym("r"), sym("i64")]], [sym("ret"), sym("r")]]
    ],
    [
      sym("func"),
      sym("phi_swap"),
      [[sym("n"), sym("i64")], [sym("a"), sym("i64")], [sym("b"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), [sym("effects"), sym("div")], [sym("caps")]],
      [
        sym("block"),
        sym("entry"),
        [[sym("n"), sym("i64")], [sym("a"), sym("i64")], [sym("b"), sym("i64")]],
        [sym("jump"), [sym("hdr"), sym("n"), sym("a"), sym("b")]]
      ],
      [
        sym("block"),
        sym("hdr"),
        [[sym("k"), sym("i64")], [sym("x"), sym("i64")], [sym("y"), sym("i64")]],
        [sym("="), [sym("z"), sym("b1")], [sym("l.le"), sym("k"), [sym("i"), 0n]]],
        [sym("br"), sym("z"), sym("done"), sym("step")]
      ],
      [
        sym("block"),
        sym("step"),
        null,
        [sym("="), [sym("k1"), sym("i64")], [sym("l.sub"), sym("k"), [sym("i"), 1n]]],
        [sym("="), [sym("ny"), sym("i64")], [sym("l.add"), sym("x"), sym("y")]],
        [sym("jump"), [sym("hdr"), sym("k1"), sym("y"), sym("ny")]]
      ],
      [sym("block"), sym("done"), null, [sym("ret"), sym("x")]]
    ]
  ];
}

/** Lower one fixture function from `xa-be-wasm-scfg-fixture`, verifying expected structured-vs-fallback dispatch mode. */
// local
function xaBeWasmScfgFixtureFn(fn: unknown, typeI: unknown, expectScfg: unknown): unknown {
  const mc = mapPut(new Map(), "nogc", new Map());
  const fx_2 = xaBeWasmMkFx(fn, null, null, null, mc);
  const hasScfg = al_bool((!((fx_2.get("scfg") ?? null) === null)));
  const hasDisp = al_bool((!((fx_2.get("dispatch-depths") ?? null) === null)));
  const _ = (
    (al_eq(hasScfg, expectScfg) && al_eq(hasDisp, al_bool((!al_truthy(expectScfg)))))
      ? true
      : (() => { throw new Error(("scfg fixture mode mismatch for " + al_str(xaAirFnName(fn)))); })()
  );
  const r = xaBeWasmEmitBody(fn, fx_2, mc);
  const pv = xaBeWasmParamVts(xaAirFnParams(fn), null);
  const pp = xaObjWasmPpBody(reverse(head(r)), xaListLen(pv), reverse((fx_2.get("ltypes") ?? null)), [126n], 0n);
  return [typeI, nth(2n, pp), xaObjWasmPpFix(nth(0n, pp), new Map(), nth(3n, pp), null)];
}

/** Emit the structured-CFG + irreducible-fallback selftest Wasm module to the path passed after `--`. */
/** @caps (!io !fs) */
export function xaBeWasmScfgSelftestCli(): unknown {
  const av = xaObjCliAfterDd(sysArgv());
  const parsed = xaAirParseMod(xaBeWasmScfgFixture());
  const m = (al_truthy(xaAirErrP(parsed)) ? (() => { throw new Error(tail(parsed)); })() : tail(parsed));
  const chk = xaAirVerifyModOpts(m, true);
  const fs = (
    al_truthy(head(chk))
      ? xaAirModFuncs(m)
      : (() => { throw new Error(xaAirDrvJoinErrs(nth(1n, chk), "")); })()
  );
  const bytes = xaObjWasmEmit(
    [
      cons(sym("types"), [[[126n, 126n], [126n]], [[127n, 126n], [126n]], [[126n, 126n, 126n], [126n]]]),
      cons(
        sym("funcs"),
        [
          xaBeWasmScfgFixtureFn(nth(0n, fs), 0n, true),
          xaBeWasmScfgFixtureFn(nth(1n, fs), 1n, null),
          xaBeWasmScfgFixtureFn(nth(2n, fs), 2n, true)
        ]
      ),
      cons(sym("memory"), [1n, 1n]),
      cons(sym("globals"), xaBeWasmGlobals(61440n, 0n, 0n, new Map())),
      cons(
        sym("exports"),
        [["nested2", 0n, 0n], ["irred", 0n, 1n], ["phi_swap", 0n, 2n], ["memory", 2n, 0n]]
      )
    ]
  );
  xaObjWriteFile(head(av), bytes);
  return 0n;
}

/** True when instruction `ins` may grow linear memory (requiring `$tlim8` refresh when hoisted). */
export function xaBeWasmMayGrowP(ins: unknown, ng: unknown): unknown {
  const op = al_str(xaAirInstOp(ins));
  if (al_truthy(xaBeWasmSafepointP(ins, ng))) {
    return true;
  } else if (((al_equal(op, "call") || al_equal(op, "call.u") || al_equal(op, "call.rt")) &&
    (!((ng.get(xaAirVCalleeName(xaAirInstArgs(ins))) ?? null) === null)))) {
    return null;
  } else if ((al_equal(op, "call.ext.raw") ||
    al_equal(op, "l.sys") ||
    al_equal(op, "l.store.wb") ||
    al_equal(op, "call") ||
    al_equal(op, "call.u") ||
    al_equal(op, "call.clo"))) {
    return true;
  } else if (al_equal(op, "call.rt")) {
    const nm = xaAirVCalleeName(xaAirInstArgs(ins));
    return al_bool((!(al_equal(nm, "rt_w1d_vec_writable") ||
      al_equal(nm, "rt_w1d_in_nursery") ||
      al_equal(nm, "rt_w1d_hash_seed"))));
  } else {
    return null;
  }
}

/** Key string for an indexed `l.loadx`/`l.storex` access `(base, idx, scale)` in `mchk` maps (NUL-separated). */
// local
function xaBeWasmMchkXkey(bnm: unknown, inm: unknown, sc: unknown): unknown {
  return (al_str(bnm) + (bytesByte(0n) + (al_str(inm) + (bytesByte(0n) + al_str(sc)))));
}

/** Record 64-bit SSA affine index aliases (`l.val.bits`, `l.val.from.i64`, `l.mov`, `(tag0)` `l.fix.word`, `l.add`/`l.sub` with small const) into `aff`. */
// local
function xaBeWasmMchkAffInst(ins: unknown, aff: unknown): unknown {
  const dsts = xaAirInstDsts(ins);
  if (((dsts === null) ||
    pairp(tail(dsts)) ||
    (!al_truthy(xaBeWasmVlhI64TyP(xaAirVDstType(head(dsts))))))) {
    return aff;
  } else {
    const dn = al_str(xaAirVDstName(head(dsts)));
    const op = al_str(xaAirInstOp(ins));
    const args = xaAirInstArgs(ins);
    if ((al_equal(op, "l.val.bits") ||
      al_equal(op, "l.val.from.i64") ||
      al_equal(op, "l.mov") ||
      (al_equal(op, "l.fix.word") && al_truthy(xaBeA64AttrFlagP(xaAirInstAttrs(ins), "tag0"))))) {
      if ((pairp(args) && al_eq(xaAirVOpTag(head(args)), sym("var")))) {
        const vn = al_str(xaAirVOpArg1(head(args)));
        const p = (aff.get(vn) ?? null);
        return mapPut(aff, dn, ((p === null) ? cons(vn, 0n) : p));
      } else {
        return aff;
      }
    } else if ((al_equal(op, "l.add") || al_equal(op, "l.sub"))) {
      if ((!(pairp(args) && pairp(tail(args))))) {
        return aff;
      } else {
        const a0 = nth(0n, args);
        const a1 = nth(1n, args);
        const t0 = xaAirVOpTag(a0);
        const t1 = xaAirVOpTag(a1);
        const subP = al_equal(op, "l.sub");
        const vop = ((al_eq(t0, sym("var")) && al_eq(t1, sym("imm-i"))) ? a0 : (((!al_truthy(subP)) && al_eq(t0, sym("imm-i")) && al_eq(t1, sym("var"))) ? a1 : null));
        const c0 = ((al_eq(t0, sym("var")) && al_eq(t1, sym("imm-i"))) ? xaAirVOpArg1(a1) : (((!al_truthy(subP)) && al_eq(t0, sym("imm-i")) && al_eq(t1, sym("var"))) ? xaAirVOpArg1(a0) : 0n));
        const c = (al_truthy(subP) ? (0n - c0) : c0);
        if (((!(vop === null)) && (c >= -4096n) && (c <= 4096n))) {
          const vn = al_str(xaAirVOpArg1(vop));
          const p = (aff.get(vn) ?? null);
          const rn = ((p === null) ? vn : head(p));
          const d = (((p === null) ? 0n : tail(p)) + c);
          if (((d >= -4096n) && (d <= 4096n))) {
            return mapPut(aff, dn, cons(rn, d));
          } else {
            return aff;
          }
        } else {
          return aff;
        }
      }
    } else {
      return aff;
    }
  }
}

/** Collect SSA affine index map across instructions `ii..n-1` of a block. */
// local
function xaBeWasmMchkAffInsts(insts: unknown, ii: unknown, n: unknown, aff: unknown): unknown {
  if ((ii >= n)) {
    return aff;
  } else {
    return xaBeWasmMchkAffInsts(insts, al_wrap((ii + 1n)), n, xaBeWasmMchkAffInst(xaAirVInstAt(insts, ii), aff));
  }
}

/** Collect SSA affine index map across blocks `bi..nb-1`. */
// local
function xaBeWasmMchkAffBlks(blks: unknown, bi: unknown, nb: unknown, aff: unknown): unknown {
  if ((bi >= nb)) {
    return aff;
  } else {
    const insts = xaAirBlkInsts(xaAirVBlkAt(blks, bi));
    return xaBeWasmMchkAffBlks(blks, al_wrap((bi + 1n)), nb, xaBeWasmMchkAffInsts(insts, 0n, xaAirVNinsts(insts), aff));
  }
}

/** Normalize `(inm0, sc, k0)` through affine map `aff` into `(cons norm-inm eff-k)`. */
// local
function xaBeWasmMchkNormIdx(inm0: unknown, sc: unknown, k0: unknown, aff: unknown): unknown {
  const ap = (
    ((!(aff === null)) && ((sc === 1n) || (sc === 2n) || (sc === 4n) || (sc === 8n)))
      ? (aff.get(inm0) ?? null)
      : null
  );
  if ((ap === null)) {
    return cons(inm0, k0);
  } else {
    return cons(head(ap), (k0 + (tail(ap) * sc)));
  }
}

/** Extract `(list key eff-off width is-load raw-off)` for a fixed-offset or indexed `l.load*`/`l.store*`, or `nil`. */
// local
function xaBeWasmMchkAccess(ins: unknown, valtbl: unknown, aff: unknown): unknown {
  const op = al_str(xaAirInstOp(ins));
  if ((al_equal(op, "l.load") ||
    al_equal(op, "l.load.imm") ||
    al_equal(op, "l.load.acq") ||
    al_equal(op, "l.load.sc"))) {
    const args = xaAirInstArgs(ins);
    const ty = xaBeWasmImmType(args);
    const rest = ((ty === null) ? args : tail(args));
    const bop = nth(0n, rest);
    const off = (pairp(tail(rest)) ? nth(1n, rest) : [sym("imm-i"), 0n]);
    const d = head(xaAirInstDsts(ins));
    const mty = ((ty === null) ? xaBeWasmTyname(xaAirVDstType(d)) : ty);
    if ((al_eq(xaAirVOpTag(bop), sym("var")) &&
      al_eq(xaAirVOpTag(off), sym("imm-i")) &&
      (xaAirVOpArg1(off) >= -2147483648n) &&
      (xaAirVOpArg1(off) <= 2147483647n))) {
      const k = xaAirVOpArg1(off);
      return [al_str(xaAirVOpArg1(bop)), k, xaBeWasmMemWidth(mty), true, k];
    } else {
      return null;
    }
  } else if ((al_equal(op, "l.store") || al_equal(op, "l.store.rel") || al_equal(op, "l.store.sc"))) {
    const args = xaAirInstArgs(ins);
    const ty = xaBeWasmImmType(args);
    const rest = ((ty === null) ? args : tail(args));
    const bop = nth(0n, rest);
    const off = nth(1n, rest);
    const vop = nth(2n, rest);
    const mty = ((ty === null) ? xaBeWasmTyname(xaAirVOpType(vop, valtbl)) : ty);
    if ((al_eq(xaAirVOpTag(bop), sym("var")) &&
      al_eq(xaAirVOpTag(off), sym("imm-i")) &&
      (xaAirVOpArg1(off) >= -2147483648n) &&
      (xaAirVOpArg1(off) <= 2147483647n))) {
      const k = xaAirVOpArg1(off);
      return [al_str(xaAirVOpArg1(bop)), k, xaBeWasmMemWidth(mty), null, k];
    } else {
      return null;
    }
  } else if (al_equal(op, "l.loadx")) {
    const args = xaAirInstArgs(ins);
    const ty = xaBeWasmImmType(args);
    const rest = ((ty === null) ? args : tail(args));
    const bop = nth(0n, rest);
    const iop = nth(1n, rest);
    const sop = nth(2n, rest);
    const off = ((xaListLen(rest) >= 4n) ? nth(3n, rest) : [sym("imm-i"), 0n]);
    const d = head(xaAirInstDsts(ins));
    const mty = ((ty === null) ? xaBeWasmTyname(xaAirVDstType(d)) : ty);
    if ((al_eq(xaAirVOpTag(bop), sym("var")) &&
      al_eq(xaAirVOpTag(iop), sym("var")) &&
      al_eq(xaAirVOpTag(sop), sym("imm-i")) &&
      al_eq(xaAirVOpTag(off), sym("imm-i")))) {
      const sc = xaAirVOpArg1(sop);
      const k0 = xaAirVOpArg1(off);
      const nm = xaBeWasmMchkNormIdx(al_str(xaAirVOpArg1(iop)), sc, k0, aff);
      const k = tail(nm);
      if (((k >= -2147483648n) && (k <= 2147483647n))) {
        return [xaBeWasmMchkXkey(xaAirVOpArg1(bop), head(nm), sc), k, xaBeWasmMemWidth(mty), true, k0];
      } else {
        return null;
      }
    } else {
      return null;
    }
  } else if (al_equal(op, "l.storex")) {
    const args = xaAirInstArgs(ins);
    const ty = xaBeWasmImmType(args);
    const rest = ((ty === null) ? args : tail(args));
    const n = xaListLen(rest);
    const bop = nth(0n, rest);
    const iop = nth(1n, rest);
    const sop = nth(2n, rest);
    const off = ((n >= 5n) ? nth(3n, rest) : [sym("imm-i"), 0n]);
    const vop = nth(al_wrap((n - 1n)), rest);
    const mty = ((ty === null) ? xaBeWasmTyname(xaAirVOpType(vop, valtbl)) : ty);
    if ((al_eq(xaAirVOpTag(bop), sym("var")) &&
      al_eq(xaAirVOpTag(iop), sym("var")) &&
      al_eq(xaAirVOpTag(sop), sym("imm-i")) &&
      al_eq(xaAirVOpTag(off), sym("imm-i")))) {
      const sc = xaAirVOpArg1(sop);
      const k0 = xaAirVOpArg1(off);
      const nm = xaBeWasmMchkNormIdx(al_str(xaAirVOpArg1(iop)), sc, k0, aff);
      const k = tail(nm);
      if (((k >= -2147483648n) && (k <= 2147483647n))) {
        return [xaBeWasmMchkXkey(xaAirVOpArg1(bop), head(nm), sc), k, xaBeWasmMemWidth(mty), null, k0];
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

/** True when offset map `om` (`off -> width`) covers `[k, k + w)`. */
// local
function xaBeWasmMchkCoveredP(ks: unknown, om: unknown, k: unknown, w: unknown): unknown {
  if ((ks === null)) {
    return null;
  } else {
    const k0 = head(ks);
    const w0 = (om.get(k0) ?? null);
    if (((k0 <= k) && ((k + w) <= (k0 + w0)))) {
      return true;
    } else {
      return xaBeWasmMchkCoveredP(tail(ks), om, k, w);
    }
  }
}

/** Record proven checked span `[k, k + w)` for base `bnm` in check map `cm`. */
// local
function xaBeWasmMchkAdd(cm: unknown, bnm: unknown, k: unknown, w: unknown): unknown {
  const om = (() => {
    const v = (cm.get(bnm) ?? null);
    if ((v === null)) {
      return new Map();
    } else {
      return v;
    }
  })();
  const old = (om.get(k) ?? null);
  return mapPut(cm, bnm, mapPut(om, k, (((old === null) || (w > old)) ? w : old)));
}

/** Intersect two offset maps `om1` and `om2` (`off -> min(w1, w2)`). */
// local
function xaBeWasmMchkInterOm(ks: unknown, om1: unknown, om2: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    const w1 = (om1.get(k) ?? null);
    const w2 = (om2.get(k) ?? null);
    return xaBeWasmMchkInterOm(tail(ks), om1, om2, ((w2 === null) ? acc : mapPut(acc, k, ((w1 < w2) ? w1 : w2))));
  }
}

/** Intersect two base-check maps `cm1` and `cm2`. */
// local
function xaBeWasmMchkInter(ks: unknown, cm1: unknown, cm2: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const b = head(ks);
    const om2 = (cm2.get(b) ?? null);
    if ((om2 === null)) {
      return xaBeWasmMchkInter(tail(ks), cm1, cm2, acc);
    } else {
      const om = xaBeWasmMchkInterOm(mapKeys((cm1.get(b) ?? null)), (cm1.get(b) ?? null), om2, new Map());
      return xaBeWasmMchkInter(tail(ks), cm1, cm2, ((al_len(om) > 0n) ? mapPut(acc, b, om) : acc));
    }
  }
}

/** Meet proven check maps across all strictly-preceding predecessors `ps` of block `bi`. */
// local
function xaBeWasmMchkMeet(ps: unknown, bi: unknown, outs: unknown, found: unknown, cur: unknown): unknown {
  if ((ps === null)) {
    if (al_truthy(found)) {
      return cur;
    } else {
      return new Map();
    }
  } else {
    const p = head(ps);
    if ((p >= bi)) {
      return new Map();
    } else {
      const om = (outs.get(p) ?? null);
      if ((om === null)) {
        return new Map();
      } else {
        return xaBeWasmMchkMeet(tail(ps), bi, outs, true, ((!al_truthy(found)) ? om : xaBeWasmMchkInter(mapKeys(cur), cur, om, new Map())));
      }
    }
  }
}

/** True when `ins` is a pure, non-trapping, non-memory instruction safe to cross when coalescing loads on one base. */
// local
function xaBeWasmMchkPureP(ins: unknown): unknown {
  const op = al_str(xaAirInstOp(ins));
  return xaBeWasmStrCase(
    op,
    ("h.const"(
      "h.refine",
      "l.mov",
      "l.val.bits",
      "l.fix.word",
      "l.tag",
      "l.untag",
      "l.addr",
      "l.ptr.add",
      "l.i64.to.ptr",
      "l.ptr.to.i64",
      "l.add",
      "l.sub",
      "l.mul",
      "l.and",
      "l.or",
      "l.xor",
      "l.shl",
      "l.shr",
      "l.sar",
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
      "l.select",
      "l.zext",
      "l.sext",
      "l.trunc",
      "l.bitcast",
      "l.not",
      "l.neg",
      "l.clz",
      "l.ctz",
      "l.popcnt",
      "l.bswap",
      "l.fadd",
      "l.fsub",
      "l.fmul",
      "l.fdiv",
      "l.fcmp",
      "l.fmin",
      "l.fmax",
      "l.fsqrt",
      "l.ffloor",
      "l.fceil",
      "l.ftrunc",
      "l.cvt.i64.f64",
      "l.cvt.f64.i64",
      "l.cvt.f32.f64",
      "l.cvt.f64.f32",
      "l.tc.load",
      "l.cpu.has"
    ))(true),
    else_(null)
  );
}

/** Look ahead across consecutive pure ops and loads on the same base `bnm` to compute coalescable `[lo, hi)`. */
// local
function xaBeWasmMchkSpanAhead(insts: unknown, j: unknown, n: unknown, bnm: unknown, lo: unknown, hi: unknown, cnt: unknown, valtbl: unknown, aff: unknown): unknown {
  if ((j >= n)) {
    if (((cnt >= 2n) && ((hi - lo) <= 4096n))) {
      return cons(lo, (hi - lo));
    } else {
      return null;
    }
  } else {
    const ins = xaAirVInstAt(insts, j);
    const acc = xaBeWasmMchkAccess(ins, valtbl, aff);
    if (((!(acc === null)) && al_truthy(nth(3n, acc)) && al_equal(nth(0n, acc), bnm))) {
      const k = nth(1n, acc);
      const e = (k + nth(2n, acc));
      const nlo = ((k < lo) ? k : lo);
      const nhi = ((e > hi) ? e : hi);
      if (((nhi - nlo) <= 4096n)) {
        return xaBeWasmMchkSpanAhead(insts, al_wrap((j + 1n)), n, bnm, nlo, nhi, al_wrap((cnt + 1n)), valtbl, aff);
      } else if ((cnt >= 2n)) {
        return cons(lo, (hi - lo));
      } else {
        return null;
      }
    } else if (al_truthy(xaBeWasmMchkPureP(ins))) {
      return xaBeWasmMchkSpanAhead(insts, al_wrap((j + 1n)), n, bnm, lo, hi, cnt, valtbl, aff);
    } else {
      if (((cnt >= 2n) && ((hi - lo) <= 4096n))) {
        return cons(lo, (hi - lo));
      } else {
        return null;
      }
    }
  }
}

/** Scan instructions `ii..n-1` of block `bi` recording redundant checks (`skip`) and coalesced spans (`spans`). */
// local
function xaBeWasmMchkInsts(insts: unknown, ii: unknown, n: unknown, bi: unknown, cur: unknown, skip: unknown, spans: unknown, ng: unknown, valtbl: unknown, aff: unknown): unknown {
  if ((ii >= n)) {
    return [cur, skip, spans];
  } else {
    const ins = xaAirVInstAt(insts, ii);
    if (al_truthy(xaBeWasmSafepointP(ins, ng))) {
      return xaBeWasmMchkInsts(insts, al_wrap((ii + 1n)), n, bi, xaBeWasmMchkAllocSeed(ins), skip, spans, ng, valtbl, aff);
    } else {
      const acc = xaBeWasmMchkAccess(ins, valtbl, aff);
      if ((acc === null)) {
        return xaBeWasmMchkInsts(insts, al_wrap((ii + 1n)), n, bi, cur, skip, spans, ng, valtbl, aff);
      } else {
        const bnm = nth(0n, acc);
        const k = nth(1n, acc);
        const w = nth(2n, acc);
        const isLd = nth(3n, acc);
        const k0 = nth(4n, acc);
        const om = (cur.get(bnm) ?? null);
        const key = al_wrap((al_wrap((bi * 4294967296n)) + ii));
        if ((!((skip.get(key) ?? null) === null))) {
          return xaBeWasmMchkInsts(insts, al_wrap((ii + 1n)), n, bi, xaBeWasmMchkAdd(cur, bnm, k, w), skip, spans, ng, valtbl, aff);
        } else if (((!(om === null)) && al_truthy(xaBeWasmMchkCoveredP(mapKeys(om), om, k, w)))) {
          return xaBeWasmMchkInsts(insts, al_wrap((ii + 1n)), n, bi, cur, mapPut(skip, key, true), spans, ng, valtbl, aff);
        } else {
          const sp = (
            al_truthy(isLd)
              ? xaBeWasmMchkSpanAhead(insts, al_wrap((ii + 1n)), n, bnm, k, (k + w), 1n, valtbl, aff)
              : null
          );
          if (((!(sp === null)) && (tail(sp) > w))) {
            const kmin = (k0 + (head(sp) - k));
            return xaBeWasmMchkInsts(insts, al_wrap((ii + 1n)), n, bi, xaBeWasmMchkAdd(cur, bnm, head(sp), tail(sp)), skip, mapPut(spans, key, cons(kmin, tail(sp))), ng, valtbl, aff);
          } else {
            return xaBeWasmMchkInsts(insts, al_wrap((ii + 1n)), n, bi, xaBeWasmMchkAdd(cur, bnm, k, w), skip, spans, ng, valtbl, aff);
          }
        }
      }
    }
  }
}

/** Run forward bounds-check elimination and intra-block load-span coalescing across blocks `bi..nb-1`. */
// local
function xaBeWasmMchkBlks(blks: unknown, bi: unknown, nb: unknown, preds: unknown, lend: unknown, outs: unknown, skip: unknown, spans: unknown, ng: unknown, valtbl: unknown, aff: unknown): unknown {
  if ((bi >= nb)) {
    return cons(skip, spans);
  } else {
    const inM = (
      ((bi === 0n) || (!((lend.get(bi) ?? null) === null)))
        ? new Map()
        : xaBeWasmMchkMeet((preds.get(bi) ?? null), bi, outs, null, new Map())
    );
    const insts = xaAirBlkInsts(xaAirVBlkAt(blks, bi));
    const r = xaBeWasmMchkInsts(insts, 0n, xaAirVNinsts(insts), bi, inM, skip, spans, ng, valtbl, aff);
    return xaBeWasmMchkBlks(blks, al_wrap((bi + 1n)), nb, preds, lend, mapPut(outs, bi, nth(0n, r)), nth(1n, r), nth(2n, r), ng, valtbl, aff);
  }
}

/** Scan instructions in `H..E` checking zero safepoints/growth, recording defined vars, stores, and trapping ops. */
// local
function xaBeWasmLhScanInsts(insts: unknown, ii: unknown, n: unknown, ng: unknown, defs: unknown, hasSt: unknown, hasTrap: unknown): unknown {
  if ((ii >= n)) {
    return [true, defs, hasSt, hasTrap];
  } else {
    const ins = xaAirVInstAt(insts, ii);
    const op = al_str(xaAirInstOp(ins));
    if ((al_truthy(xaBeWasmSafepointP(ins, ng)) || al_truthy(xaBeWasmMayGrowP(ins, ng)))) {
      return [null, defs, hasSt, hasTrap];
    } else {
      const callP = (al_equal(op, "call") || (al_equal(op, "call.u") || al_equal(op, "call.rt")));
      const st2 = (
        al_truthy(hasSt)
          ? hasSt
          : (
            al_truthy(callP)
              ? callP
              : (
                al_equal(op, "l.store") ||
                (
                  al_equal(op, "l.store.rel") ||
                  (
                    al_equal(op, "l.store.sc") ||
                    (
                      al_equal(op, "l.store.vol") ||
                      (
                        al_equal(op, "l.storex") ||
                        (
                          al_equal(op, "v.store") ||
                          (
                            al_equal(op, "l.tc.store") ||
                            (
                              al_equal(op, "l.memcpy") ||
                              (
                                al_equal(op, "l.memset") ||
                                (
                                  al_equal(op, "l.cas") ||
                                  (
                                    al_equal(op, "l.xchg") ||
                                    (al_equal(op, "l.xadd") || (al_equal(op, "l.hp.set") || al_equal(op, "l.hl.set")))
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
      const tr2 = (
        al_truthy(hasTrap)
          ? hasTrap
          : (
            al_truthy(callP)
              ? callP
              : (
                al_equal(op, "l.sdiv") ||
                (al_equal(op, "l.srem") || (al_equal(op, "l.udiv") || al_equal(op, "l.urem")))
              )
          )
      );
      const defs2 = xaBeWasmLhAddParams(xaAirInstDsts(ins), defs);
      return xaBeWasmLhScanInsts(insts, al_wrap((ii + 1n)), n, ng, defs2, st2, tr2);
    }
  }
}

/** True when terminator `tm` has no hidden back-edges (`jump`/`br`/`ret`/`tailcall`/`trap`/`unreachable`). */
// local
function xaBeWasmLhTermSafeP(tm: unknown): unknown {
  if ((tm === null)) {
    return null;
  } else {
    const op = al_str(xaAirTermOp(tm));
    return (
      al_equal(op, "jump") ||
      (
        al_equal(op, "br") ||
        (
          al_equal(op, "ret") ||
          (al_equal(op, "tailcall") || (al_equal(op, "trap") || al_equal(op, "unreachable")))
        )
      )
    );
  }
}

/** Scan blocks `bi..le` for purity/no-grow, collecting `(list ok defs has-st has-early has-trap ninsts)`. */
// local
function xaBeWasmLhScanBlks(blks: unknown, bi: unknown, lh: unknown, le: unknown, bidx: unknown, ng: unknown, defs: unknown, hasSt: unknown, hasEarly: unknown, hasTrap: unknown, ninsts: unknown): unknown {
  if ((bi > le)) {
    return [true, defs, hasSt, hasEarly, hasTrap, ninsts];
  } else {
    const b = xaAirVBlkAt(blks, bi);
    const insts = xaAirBlkInsts(b);
    const ni = xaAirVNinsts(insts);
    const defs0 = ((bi === lh) ? defs : xaBeWasmLhAddParams(xaAirBlkParams(b), defs));
    const ir = xaBeWasmLhScanInsts(insts, 0n, ni, ng, defs0, hasSt, hasTrap);
    if ((!(al_truthy(nth(0n, ir))))) {
      return [null, defs, hasSt, hasEarly, hasTrap, ninsts];
    } else {
      const tm = xaAirBlkTerm(b);
      const safeTm = ((bi === lh) ? true : xaBeWasmLhTermSafeP(tm));
      if ((!al_truthy(safeTm))) {
        return [null, defs, hasSt, hasEarly, hasTrap, ninsts];
      } else {
        const early2 = (
          al_truthy(hasEarly)
            ? hasEarly
            : (al_bool((!(bi === lh))) && al_bool((!(al_truthy(xaBeWasmLhTermInLoopP(tm, lh, le, bidx))))))
        );
        return xaBeWasmLhScanBlks(blks, al_wrap((bi + 1n)), lh, le, bidx, ng, nth(1n, ir), nth(2n, ir), early2, nth(3n, ir), al_wrap((ninsts + ni)));
      }
    }
  }
}

/** Add destination/parameter names `ps` to defined-in-loop map `defs`. */
export function xaBeWasmLhAddParams(ps: unknown, defs: unknown): unknown {
  if ((ps === null)) {
    return defs;
  } else {
    return xaBeWasmLhAddParams(tail(ps), mapPut(defs, al_str(xaAirVDstName(head(ps))), true));
  }
}

/** Extract the list of target operands from a `jump` or `br` terminator `tm`, or `nil`. */
// local
function xaBeWasmLhTermTgts(tm: unknown): unknown {
  if ((tm === null)) {
    return null;
  } else {
    const op = al_str(xaAirTermOp(tm));
    const args = xaAirTermArgs(tm);
    if (al_equal(op, "jump")) {
      return [nth(0n, args)];
    } else if (al_equal(op, "br")) {
      return [nth(1n, args), nth(2n, args)];
    } else {
      return null;
    }
  }
}

/** True when terminator `tm` only branches/jumps to blocks within `[lh, le]` (no `ret`/`trap`/`tailcall`/external exit). */
// local
function xaBeWasmLhTermInLoopP(tm: unknown, lh: unknown, le: unknown, bidx: unknown): unknown {
  const ts = xaBeWasmLhTermTgts(tm);
  if ((ts === null)) {
    return null;
  } else {
    return xaBeWasmLhTgtsInP(ts, lh, le, bidx);
  }
}

/** True when every target label in `ts` resolves to a block index in `[lh, le]`. */
// local
function xaBeWasmLhTgtsInP(ts: unknown, lh: unknown, le: unknown, bidx: unknown): unknown {
  if ((ts === null)) {
    return true;
  } else {
    const ti = (bidx.get(al_str(xaAirVOpArg1(head(ts)))) ?? null);
    if (((!(ti === null)) && (ti >= lh) && (ti <= le))) {
      return xaBeWasmLhTgtsInP(tail(ts), lh, le, bidx);
    } else {
      return null;
    }
  }
}

/** Find index of block parameter named `nm` in `ps`, or -1. */
// local
function xaBeWasmLhParamIdx(ps: unknown, nm: unknown, i: unknown): unknown {
  if ((ps === null)) {
    return -1n;
  } else if (al_equal(al_str(xaAirVDstName(head(ps))), nm)) {
    return i;
  } else {
    return xaBeWasmLhParamIdx(tail(ps), nm, al_wrap((i + 1n)));
  }
}

/** Find instruction defining `nm` in `insts`, or `nil`. */
// local
function xaBeWasmLhFindDef(insts: unknown, ii: unknown, n: unknown, nm: unknown): unknown {
  if ((ii >= n)) {
    return null;
  } else {
    const ins = xaAirVInstAt(insts, ii);
    const ds = xaAirInstDsts(ins);
    if ((pairp(ds) && al_equal(al_str(xaAirVDstName(head(ds))), nm))) {
      return ins;
    } else {
      return xaBeWasmLhFindDef(insts, al_wrap((ii + 1n)), n, nm);
    }
  }
}

/** True when `st` is a supported power-of-two positive loop induction step (`1`, `8`, `16`, or `32`). */
// local
function xaBeWasmLhStepOkP(st: unknown): unknown {
  return (
    al_bool((st === 1n)) ||
    (al_bool((st === 8n)) || (al_bool((st === 16n)) || al_bool((st === 32n))))
  );
}

/** Record `(l.sar x (i 3))` affine untagging in `sar3` (`dst -> (cons root-nm delta-untagged)`). */
// local
function xaBeWasmLhSar3Inst(ins: unknown, aff: unknown, sar3: unknown): unknown {
  if ((!(al_equal(al_str(xaAirInstOp(ins)), "l.sar")))) {
    return sar3;
  } else {
    const ds = xaAirInstDsts(ins);
    const args = xaAirInstArgs(ins);
    if ((!(pairp(ds) &&
      (tail(ds) === null) &&
      al_truthy(xaBeWasmVlhI64TyP(xaAirVDstType(head(ds)))) &&
      pairp(args) &&
      pairp(tail(args))))) {
      return sar3;
    } else {
      const a0 = nth(0n, args);
      const a1 = nth(1n, args);
      if ((!(al_eq(xaAirVOpTag(a0), sym("var")) &&
        al_eq(xaAirVOpTag(a1), sym("imm-i")) &&
        (xaAirVOpArg1(a1) === 3n)))) {
        return sar3;
      } else {
        const dn = al_str(xaAirVDstName(head(ds)));
        const vn = al_str(xaAirVOpArg1(a0));
        const p = (aff.get(vn) ?? null);
        if ((p === null)) {
          return mapPut(sar3, dn, cons(vn, 0n));
        } else if (((al_div(tail(p), 8n) * 8n) === tail(p))) {
          return mapPut(sar3, dn, cons(head(p), al_div(tail(p), 8n)));
        } else {
          return sar3;
        }
      }
    }
  }
}

/** Collect `(l.sar x (i 3))` untagging entries across instructions `ii..n-1` of a block. */
// local
function xaBeWasmLhSar3Insts(insts: unknown, ii: unknown, n: unknown, aff: unknown, sar3: unknown): unknown {
  if ((ii >= n)) {
    return sar3;
  } else {
    return xaBeWasmLhSar3Insts(insts, al_wrap((ii + 1n)), n, aff, xaBeWasmLhSar3Inst(xaAirVInstAt(insts, ii), aff, sar3));
  }
}

/** Collect `(l.sar x (i 3))` untagging entries across blocks `bi..nb-1`. */
// local
function xaBeWasmLhSar3Blks(blks: unknown, bi: unknown, nb: unknown, aff: unknown, sar3: unknown): unknown {
  if ((bi >= nb)) {
    return sar3;
  } else {
    const insts = xaAirBlkInsts(xaAirVBlkAt(blks, bi));
    return xaBeWasmLhSar3Blks(blks, al_wrap((bi + 1n)), nb, aff, xaBeWasmLhSar3Insts(insts, 0n, xaAirVNinsts(insts), aff, sar3));
  }
}

/** Keep only zero pre-shift delta `sar3` entries (sound for Mode 1 `lhoist` over all signed 64-bit `iv`). */
export function xaBeWasmLhSar3Zero(ks: unknown, sar3: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    const v = (sar3.get(k) ?? null);
    return xaBeWasmLhSar3Zero(tail(ks), sar3, ((pairp(v) && (tail(v) === 0n)) ? mapPut(acc, k, v) : acc));
  }
}

/**
 * Check whether a single back-edge arg list `args` increments `iv-nm` (at `iv-pi`) by a uniform power-of-two step
 * (`1`, `8`, `16`, or `32`) and intersect `inv-map` to keep only loop-invariant header params.
 */
// local
function xaBeWasmLhChkEdge(args: unknown, ivPi: unknown, ivNm: unknown, hps: unknown, aff: unknown, invMap: unknown, wantStep: unknown): unknown {
  if ((ivPi >= xaListLen(args))) {
    return null;
  } else {
    const a = nth(ivPi, args);
    if ((!(al_eq(xaAirVOpTag(a), sym("var"))))) {
      return null;
    } else {
      const ap = (aff.get(al_str(xaAirVOpArg1(a))) ?? null);
      if (((!(ap === null)) &&
        al_equal(head(ap), ivNm) &&
        al_truthy(xaBeWasmLhStepOkP(tail(ap))) &&
        ((wantStep === 0n) || (tail(ap) === wantStep)))) {
        return cons(tail(ap), xaBeWasmLhKeepInv(hps, args, invMap));
      } else {
        return null;
      }
    }
  }
}

/** Keep only header params in `inv-map` whose incoming back-edge arg is that exact same param var. */
// local
function xaBeWasmLhKeepInv(hps: unknown, args: unknown, invMap: unknown): unknown {
  if (((hps === null) || (args === null))) {
    return invMap;
  } else {
    const pn = al_str(xaAirVDstName(head(hps)));
    const a = head(args);
    const same = (al_eq(xaAirVOpTag(a), sym("var")) && al_equal(al_str(xaAirVOpArg1(a)), pn));
    return xaBeWasmLhKeepInv(tail(hps), tail(args), (al_truthy(same) ? invMap : mapPut(invMap, pn, null)));
  }
}

/** Collect all back-edge arg lists targeting block label `hlbl` across blocks `bi..le` (chasing 1 trivial latch hop). */
// local
function xaBeWasmLhBackArgs(blks: unknown, bi: unknown, le: unknown, hlbl: unknown, acc: unknown): unknown {
  if ((bi > le)) {
    return acc;
  } else {
    const b = xaAirVBlkAt(blks, bi);
    const tm = xaAirBlkTerm(b);
    return xaBeWasmLhBackArgs(blks, al_wrap((bi + 1n)), le, hlbl, xaBeWasmLhTgtArgs(xaBeWasmLhTermTgts(tm), hlbl, acc));
  }
}

/** Append arg lists of targets matching `hlbl`. */
// local
function xaBeWasmLhTgtArgs(ts: unknown, hlbl: unknown, acc: unknown): unknown {
  if ((ts === null)) {
    return acc;
  } else {
    const t0 = head(ts);
    return xaBeWasmLhTgtArgs(tail(ts), hlbl, (al_equal(al_str(xaAirVOpArg1(t0)), hlbl) ? cons(xaAirVOpArg2(t0), acc) : acc));
  }
}

/** Resolve a trivial jump-only latch block (`0` insts, single `(jump hlbl ...)`) back 1 hop to its incoming edges. */
// local
function xaBeWasmLhResolveLatch(blks: unknown, lh: unknown, le: unknown, hlbl: unknown, bidx: unknown): unknown {
  const direct = xaBeWasmLhBackArgs(blks, lh, le, hlbl, null);
  if ((!(pairp(direct) && (tail(direct) === null)))) {
    return direct;
  } else {
    const latch = xaBeWasmLhFindLatch(blks, lh, le, hlbl);
    if ((latch === null)) {
      return direct;
    } else {
      const lb = xaAirVBlkAt(blks, latch);
      const lps = xaAirBlkParams(lb);
      const largs = head(direct);
      const inc = xaBeWasmLhBackArgs(blks, lh, le, al_str(xaAirBlkName(lb)), null);
      if ((inc === null)) {
        return direct;
      } else {
        return xaBeWasmLhSubstEdges(inc, lps, largs, null);
      }
    }
  }
}

/** Find a jump-only latch block in `[lh+1, le]` whose sole terminator is `(jump hlbl ...)`. */
// local
function xaBeWasmLhFindLatch(blks: unknown, bi: unknown, le: unknown, hlbl: unknown): unknown {
  if ((bi > le)) {
    return null;
  } else {
    const b = xaAirVBlkAt(blks, bi);
    const tm = xaAirBlkTerm(b);
    if (((xaAirVNinsts(xaAirBlkInsts(b)) === 0n) &&
      (!(tm === null)) &&
      al_equal(al_str(xaAirTermOp(tm)), "jump") &&
      al_equal(al_str(xaAirVOpArg1(nth(0n, xaAirTermArgs(tm)))), hlbl))) {
      return bi;
    } else {
      return xaBeWasmLhFindLatch(blks, al_wrap((bi + 1n)), le, hlbl);
    }
  }
}

/** Substitute latch params `lps` with each incoming edge's args in `largs`. */
// local
function xaBeWasmLhSubstEdges(inc: unknown, lps: unknown, largs: unknown, acc: unknown): unknown {
  if ((inc === null)) {
    return acc;
  } else {
    const pm = xaBeWasmLhZipPm(lps, head(inc), new Map());
    return xaBeWasmLhSubstEdges(tail(inc), lps, largs, cons(xaBeWasmLhSubstArgs(largs, pm, null), acc));
  }
}

/** Zip latch param names to incoming arg operands. */
// local
function xaBeWasmLhZipPm(ps: unknown, xs: unknown, m: unknown): unknown {
  if (((ps === null) || (xs === null))) {
    return m;
  } else {
    return xaBeWasmLhZipPm(tail(ps), tail(xs), mapPut(m, al_str(xaAirVDstName(head(ps))), head(xs)));
  }
}

/** Substitute latch param vars in `args` through `pm`. */
// local
function xaBeWasmLhSubstArgs(args: unknown, pm: unknown, acc: unknown): unknown {
  if ((args === null)) {
    return reverse(acc);
  } else {
    const a = head(args);
    const rep = (al_eq(xaAirVOpTag(a), sym("var")) ? (pm.get(al_str(xaAirVOpArg1(a))) ?? null) : null);
    return xaBeWasmLhSubstArgs(tail(args), pm, cons(((rep === null) ? a : rep), acc));
  }
}

/** Validate all back-edges in `edges` for a uniform power-of-two positive `iv-nm` step, returning `(cons step inv-map)`. */
// local
function xaBeWasmLhChkEdges(edges: unknown, ivPi: unknown, ivNm: unknown, hps: unknown, aff: unknown, invMap: unknown, wantStep: unknown): unknown {
  if ((edges === null)) {
    if ((wantStep === 0n)) {
      return null;
    } else {
      return cons(wantStep, invMap);
    }
  } else {
    const r = xaBeWasmLhChkEdge(head(edges), ivPi, ivNm, hps, aff, invMap, wantStep);
    if ((r === null)) {
      return null;
    } else {
      return xaBeWasmLhChkEdges(tail(edges), ivPi, ivNm, hps, aff, tail(r), head(r));
    }
  }
}

/** True when variable `nm` is loop-invariant in `H..E` (either invariant header param or defined outside `H..E`). */
export function xaBeWasmLhInvP(nm: unknown, defs: unknown, hpm: unknown, invMap: unknown): unknown {
  if ((!((hpm.get(nm) ?? null) === null))) {
    return al_bool((!((invMap.get(nm) ?? null) === null)));
  } else {
    return al_bool(((defs.get(nm) ?? null) === null));
  }
}

/** Match index var `inm` against loop counter `iv-nm` either directly (`sh = 0`) or via `(l.sar iv 3)` (`sh = 3`). */
export function xaBeWasmLhMatchIdx(inm: unknown, sc: unknown, offVal: unknown, ivNm: unknown, aff: unknown, sar3: unknown): unknown {
  const nm = xaBeWasmMchkNormIdx(inm, sc, offVal, aff);
  if (al_equal(head(nm), ivNm)) {
    return cons(0n, tail(nm));
  } else {
    const ap0 = (aff.get(inm) ?? null);
    const u = ((ap0 === null) ? inm : head(ap0));
    const du = ((ap0 === null) ? 0n : tail(ap0));
    const sp = (sar3.get(u) ?? null);
    if (((!(sp === null)) && al_equal(head(sp), ivNm))) {
      return cons(3n, (offVal + ((tail(sp) + du) * sc)));
    } else {
      return null;
    }
  }
}

/** Follow unconditional strictly-forward `(jump nxt ...)` chain from `cur` inside `[lh+1, le]` collecting hoistable accesses. */
export function xaBeWasmLhCollectChain(blks: unknown, cur: unknown, lh: unknown, le: unknown, bidx: unknown, ivNm: unknown, defs: unknown, hpm: unknown, invMap: unknown, valtbl: unknown, aff: unknown, sar3: unknown, vpPos: unknown, cands: unknown): unknown {
  const b = xaAirVBlkAt(blks, cur);
  const insts = xaAirBlkInsts(b);
  const c2 = xaBeWasmLhCollectInsts(insts, 0n, xaAirVNinsts(insts), cur, true, ivNm, defs, hpm, invMap, valtbl, aff, sar3, vpPos, cands);
  const tm = xaAirBlkTerm(b);
  if (((!(tm === null)) && al_equal(al_str(xaAirTermOp(tm)), "jump"))) {
    const nxt = (bidx.get(al_str(xaAirVOpArg1(nth(0n, xaAirTermArgs(tm))))) ?? null);
    if (((!(nxt === null)) && (nxt > cur) && (nxt <= le))) {
      return xaBeWasmLhCollectChain(blks, nxt, lh, le, bidx, ivNm, defs, hpm, invMap, valtbl, aff, sar3, vpPos, c2);
    } else {
      return c2;
    }
  } else {
    return c2;
  }
}

/** Scan instructions `ii..n-1` of block `bi` collecting hoistable `(base, iv-nm, scale, sh)` indexed & 32B-`vpair` accesses. */
export function xaBeWasmLhCollectInsts(insts: unknown, ii: unknown, n: unknown, bi: unknown, isBody: unknown, ivNm: unknown, defs: unknown, hpm: unknown, invMap: unknown, valtbl: unknown, aff: unknown, sar3: unknown, vpPos: unknown, cands: unknown): unknown {
  if ((ii >= n)) {
    return cands;
  } else {
    const ins = xaAirVInstAt(insts, ii);
    const op = al_str(xaAirInstOp(ins));
    if ((al_equal(op, "v.load") || al_equal(op, "v.store"))) {
      const vc = xaBeWasmLhMatchVpair(
        insts,
        ii,
        n,
        bi,
        isBody,
        ivNm,
        defs,
        hpm,
        invMap,
        valtbl,
        aff,
        sar3,
        vpPos,
        cands
      );
      if ((!(vc === null))) {
        return xaBeWasmLhCollectInsts(insts, al_wrap((ii + 2n)), n, bi, isBody, ivNm, defs, hpm, invMap, valtbl, aff, sar3, vpPos, vc);
      } else {
        const vc1 = xaBeWasmLhMatchV128(ins, ii, bi, isBody, ivNm, defs, hpm, invMap, valtbl, aff, sar3, cands);
        return xaBeWasmLhCollectInsts(insts, al_wrap((ii + 1n)), n, bi, isBody, ivNm, defs, hpm, invMap, valtbl, aff, sar3, vpPos, ((vc1 === null) ? cands : vc1));
      }
    } else if ((!(al_equal(op, "l.loadx") || al_equal(op, "l.storex")))) {
      return xaBeWasmLhCollectInsts(insts, al_wrap((ii + 1n)), n, bi, isBody, ivNm, defs, hpm, invMap, valtbl, aff, sar3, vpPos, cands);
    } else {
      const args = xaAirInstArgs(ins);
      const ty = xaBeWasmImmType(args);
      const rest = ((ty === null) ? args : tail(args));
      const bop = nth(0n, rest);
      const iop = nth(1n, rest);
      const sop = nth(2n, rest);
      const rn = xaListLen(rest);
      const off = ((al_equal(op, "l.loadx") && (rn >= 4n)) ? nth(3n, rest) : ((al_equal(op, "l.storex") && (rn >= 5n)) ? nth(3n, rest) : [sym("imm-i"), 0n]));
      const mty = (
        (ty === null)
          ? (
            al_equal(op, "l.loadx")
              ? xaBeWasmTyname(xaAirVDstType(head(xaAirInstDsts(ins))))
              : xaBeWasmTyname(xaAirVOpType(nth(al_wrap((rn - 1n)), rest), valtbl))
          )
          : ty
      );
      if ((!(al_eq(xaAirVOpTag(bop), sym("var")) &&
        al_eq(xaAirVOpTag(iop), sym("var")) &&
        al_eq(xaAirVOpTag(sop), sym("imm-i")) &&
        al_eq(xaAirVOpTag(off), sym("imm-i"))))) {
        return xaBeWasmLhCollectInsts(insts, al_wrap((ii + 1n)), n, bi, isBody, ivNm, defs, hpm, invMap, valtbl, aff, sar3, vpPos, cands);
      } else {
        const bsym = xaAirVOpArg1(bop);
        const bnm = al_str(bsym);
        const sc = xaAirVOpArg1(sop);
        const mt = (
          ((sc === 1n) || (sc === 2n) || (sc === 4n) || (sc === 8n))
            ? xaBeWasmLhMatchIdx(al_str(xaAirVOpArg1(iop)), sc, xaAirVOpArg1(off), ivNm, aff, sar3)
            : null
        );
        if (((!(mt === null)) && al_truthy(xaBeWasmLhInvP(bnm, defs, hpm, invMap)))) {
          const sh = head(mt);
          const k = tail(mt);
          const e = (k + xaBeWasmMemWidth(mty));
          const ck = (bnm + (bytesByte(0n) + (al_str(sc) + (":" + al_str(sh)))));
          const prev = (cands.get(ck) ?? null);
          const key = al_wrap((al_wrap((bi * 4294967296n)) + ii));
          const ent = (
            (prev === null)
              ? [bsym, sc, sh, k, e, [key], isBody, null]
              : [
                bsym,
                sc,
                sh,
                ((k < nth(3n, prev)) ? k : nth(3n, prev)),
                ((e > nth(4n, prev)) ? e : nth(4n, prev)),
                cons(key, nth(5n, prev)),
                al_or(nth(6n, prev), () => isBody),
                nth(7n, prev)
              ]
          );
          return xaBeWasmLhCollectInsts(insts, al_wrap((ii + 1n)), n, bi, isBody, ivNm, defs, hpm, invMap, valtbl, aff, sar3, vpPos, mapPut(cands, ck, ent));
        } else {
          return xaBeWasmLhCollectInsts(insts, al_wrap((ii + 1n)), n, bi, isBody, ivNm, defs, hpm, invMap, valtbl, aff, sar3, vpPos, cands);
        }
      }
    }
  }
}

/** Mark all instruction keys in `ks` in `skip`. */
export function xaBeWasmLhMarkSkip(ks: unknown, skip: unknown): unknown {
  if ((ks === null)) {
    return skip;
  } else {
    return xaBeWasmLhMarkSkip(tail(ks), mapPut(skip, head(ks), true));
  }
}

/** Analyze one certified loop `lh..le` for Mode 1 or Mode 2 bounds-check hoisting, returning `(list skip vp-skip lhoist ghoist)`. */
// local
function xaBeWasmLhOneLoop(blks: unknown, lh: unknown, le: unknown, allHs: unknown, bidx: unknown, ng: unknown, valtbl: unknown, aff: unknown, sar3: unknown, vpPos: unknown, skip: unknown, vpSkip: unknown, lhoist: unknown, ghoist: unknown): unknown {
  const hb = xaAirVBlkAt(blks, lh);
  const tm = xaAirBlkTerm(hb);
  const unch = [skip, vpSkip, lhoist, ghoist];
  if (((tm === null) || (!(al_equal(al_str(xaAirTermOp(tm)), "br"))))) {
    return unch;
  } else {
    const targs = xaAirTermArgs(tm);
    const ti0 = (bidx.get(al_str(xaAirVOpArg1(nth(1n, targs)))) ?? null);
    const ti1 = (bidx.get(al_str(xaAirVOpArg1(nth(2n, targs)))) ?? null);
    const exit0 = (al_bool((!(ti0 === null))) && (al_bool((ti0 < lh)) || al_bool((ti0 > le))));
    const exit1 = (al_bool((!(ti1 === null))) && (al_bool((ti1 < lh)) || al_bool((ti1 > le))));
    const in0 = (al_bool((!(ti0 === null))) && (al_bool((ti0 > lh)) && al_bool((ti0 <= le))));
    const in1 = (al_bool((!(ti1 === null))) && (al_bool((ti1 > lh)) && al_bool((ti1 <= le))));
    const exitTrue = (al_truthy(exit0) ? in1 : null);
    const bodyTrue = (al_truthy(exit1) ? in0 : null);
    const bodyBi = (al_truthy(exitTrue) ? ti1 : (al_truthy(bodyTrue) ? ti0 : -1n));
    if ((bodyBi < 0n)) {
      return unch;
    } else {
      const hinsts = xaAirBlkInsts(hb);
      const ca = head(xaAirTermArgs(tm));
      const cins = (
        ((!(ca === null)) && al_eq(xaAirVOpTag(ca), sym("var")))
          ? xaBeWasmLhFindDef(hinsts, 0n, xaAirVNinsts(hinsts), al_str(xaAirVOpArg1(ca)))
          : null
      );
      const cop = ((cins === null) ? "" : al_str(xaAirInstOp(cins)));
      const ltP = al_or(
        (al_truthy(exitTrue) ? al_equal(cop, "l.ge") : null),
        () => (al_truthy(bodyTrue) ? al_equal(cop, "l.lt") : null)
      );
      const leP = al_or(
        (al_truthy(exitTrue) ? al_equal(cop, "l.gt") : null),
        () => (al_truthy(bodyTrue) ? al_equal(cop, "l.le") : null)
      );
      if ((!(al_truthy(ltP) || al_truthy(leP)))) {
        return unch;
      } else {
        const cargs = xaAirInstArgs(cins);
        const lhs = nth(0n, cargs);
        const limOp = nth(1n, cargs);
        const ivAp = (
          al_eq(xaAirVOpTag(lhs), sym("var"))
            ? xaBeWasmMchkNormIdx(al_str(xaAirVOpArg1(lhs)), 1n, 0n, aff)
            : null
        );
        const hps = xaAirBlkParams(hb);
        const ivNm = (((!(ivAp === null)) && (tail(ivAp) === 0n)) ? head(ivAp) : null);
        const ivPi = ((ivNm === null) ? -1n : xaBeWasmLhParamIdx(hps, ivNm, 0n));
        if (((ivPi < 0n) || (!(al_truthy(xaBeWasmVlhI64TyP(xaAirVDstType(nth(ivPi, hps)))))))) {
          return unch;
        } else {
          const sc = xaBeWasmLhScanBlks(blks, lh, lh, le, bidx, ng, new Map(), null, null, null, 0n);
          const isWfh = xaAirVHasAttrP(xaAirBlkAttrs(hb), "lv-wfh");
          if ((!(al_truthy(nth(0n, sc))))) {
            return unch;
          } else {
            const defs = nth(1n, sc);
            const hpm = xaBeWasmLhAddParams(hps, new Map());
            const edges = xaBeWasmLhResolveLatch(blks, lh, le, al_str(xaAirBlkName(hb)), bidx);
            const er = ((edges === null) ? null : xaBeWasmLhChkEdges(edges, ivPi, ivNm, hps, aff, hpm, 0n));
            const step = ((er === null) ? 0n : head(er));
            const invMap = ((er === null) ? null : tail(er));
            const limNorm = (
              ((!(invMap === null)) && al_eq(xaAirVOpTag(limOp), sym("var")))
                ? (() => {
                  const lnm = al_str(xaAirVOpArg1(limOp));
                  const lap = (aff.get(lnm) ?? null);
                  if (((!(lap === null)) &&
                    (tail(lap) === 0n) &&
                    al_truthy(xaBeWasmLhInvP(head(lap), defs, hpm, invMap)))) {
                    const nm = head(lap);
                    if ((!((valtbl.get(nm) ?? null) === null))) {
                      return [sym("var"), nm];
                    } else if ((!((valtbl.get(stringToSymbol(nm)) ?? null) === null))) {
                      return [sym("var"), stringToSymbol(nm)];
                    } else {
                      return limOp;
                    }
                  } else {
                    return limOp;
                  }
                })()
                : limOp
            );
            const limOk = (
              (!(invMap === null))
                ? al_or(
                  (
                    al_eq(xaAirVOpTag(limNorm), sym("imm-i"))
                      ? (
                        al_truthy((
                          al_truthy(leP)
                            ? al_bool((xaAirVOpArg1(limNorm) >= -34359738368n))
                            : al_bool((xaAirVOpArg1(limNorm) > -34359738368n))
                        ))
                          ? al_bool((xaAirVOpArg1(limNorm) <= 34359738368n))
                          : null
                      )
                      : null
                  ),
                  () => (
                    al_eq(xaAirVOpTag(limNorm), sym("var"))
                      ? (
                        al_truthy(xaBeWasmVlhI64TyP(xaAirVOpType(limNorm, valtbl)))
                          ? xaBeWasmLhInvP(al_str(xaAirVOpArg1(limNorm)), defs, hpm, invMap)
                          : null
                      )
                      : null
                  )
                )
                : null
            );
            if ((!al_truthy(limOk))) {
              return unch;
            } else {
              const ivSym = xaAirVDstName(nth(ivPi, hps));
              const trapOk = (
                (!(al_truthy(nth(3n, sc))))
                  ? (
                    (!(al_truthy(nth(4n, sc))))
                      ? (al_truthy(isWfh) ? isWfh : al_bool((!(al_truthy(nth(2n, sc))))))
                      : null
                  )
                  : null
              );
              return xaBeWasmLhPlanLoop(
                blks,
                lh,
                le,
                bodyBi,
                bidx,
                allHs,
                ivSym,
                ivNm,
                limNorm,
                step,
                leP,
                trapOk,
                nth(5n, sc),
                defs,
                hpm,
                invMap,
                valtbl,
                aff,
                sar3,
                vpPos,
                skip,
                vpSkip,
                lhoist,
                ghoist
              );
            }
          }
        }
      }
    }
  }
}

/** Run loop-invariant indexed bounds-check hoisting across all loops in `lend`. */
// local
function xaBeWasmLhAllLoops(hs: unknown, allHs: unknown, blks: unknown, lend: unknown, bidx: unknown, ng: unknown, valtbl: unknown, aff: unknown, sar3: unknown, vpPos: unknown, skip: unknown, vpSkip: unknown, lhoist: unknown, ghoist: unknown): unknown {
  if ((hs === null)) {
    return [skip, vpSkip, lhoist, ghoist];
  } else {
    const lh = head(hs);
    const r = xaBeWasmLhOneLoop(blks, lh, (lend.get(lh) ?? null), allHs, bidx, ng, valtbl, aff, sar3, vpPos, skip, vpSkip, lhoist, ghoist);
    return xaBeWasmLhAllLoops(tail(hs), allHs, blks, lend, bidx, ng, valtbl, aff, sar3, vpPos, nth(0n, r), nth(1n, r), nth(2n, r), nth(3n, r));
  }
}

/** Map block name strings to block indices `0..nb-1`. */
// local
function xaBeWasmLhBidx(blks: unknown, bi: unknown, nb: unknown, m: unknown): unknown {
  if ((bi >= nb)) {
    return m;
  } else {
    return xaBeWasmLhBidx(blks, al_wrap((bi + 1n)), nb, mapPut(m, al_str(xaAirBlkName(xaAirVBlkAt(blks, bi))), bi));
  }
}

/** Apply optional arithmetic shift right by 3 (`sh = 3`) and power-of-two stride `sc` (`1`, `2`, `4`, or `8`) to `i64`. */
export function xaBeWasmLhoistScale(sc: unknown, sh: unknown, acc: unknown): unknown {
  const a0 = ((sh === 3n) ? xaObjWasmOp(135n, xaObjWasmI64Const(3n, acc)) : acc);
  if ((sc === 1n)) {
    return a0;
  } else if ((sc === 2n)) {
    return xaObjWasmOp(134n, xaObjWasmI64Const(1n, a0));
  } else if ((sc === 4n)) {
    return xaObjWasmOp(134n, xaObjWasmI64Const(2n, a0));
  } else {
    return xaObjWasmOp(134n, xaObjWasmI64Const(3n, a0));
  }
}

/** Push exact last loop-counter value `iv_max` (`hi - ((hi - iv_0) & (step - 1))`, where `hi = lim` if `le-p` else `lim - 1`). */
export function xaBeWasmLhoistPushIvmax(ivOp: unknown, limOp: unknown, step: unknown, leP: unknown, fx_2: unknown, mc: unknown, acc: unknown): unknown {
  const r0 = xaBeWasmOp(limOp, 126n, null, fx_2, mc, acc);
  const a0 = (al_truthy(leP) ? head(r0) : xaObjWasmOp(125n, xaObjWasmI64Const(1n, head(r0))));
  if ((step === 1n)) {
    return cons(a0, tail(r0));
  } else {
    const r1 = xaBeWasmOp(limOp, 126n, null, fx_2, tail(r0), a0);
    const a1 = (al_truthy(leP) ? head(r1) : xaObjWasmOp(125n, xaObjWasmI64Const(1n, head(r1))));
    const r2 = xaBeWasmOp(ivOp, 126n, null, fx_2, tail(r1), a1);
    const a2 = (() => {
      const __th_1 = head(r2);
      const __th_2 = xaObjWasmOp(125n, __th_1);
      const __th_3 = xaObjWasmI64Const((step - 1n), __th_2);
      const __th_4 = xaObjWasmOp(131n, __th_3);
      return xaObjWasmOp(125n, __th_4);
    })();
    return cons(a2, tail(r2));
  }
}

/** Emit one hoisted pre-loop bounds check for `(list base-sym iv-sym lim-op sc sh step lo hi le-p)` before `loop`. */
// local
function xaBeWasmLhoistEmitOne(ent: unknown, fx_2: unknown, mc: unknown, acc: unknown): unknown {
  const baseOp = [sym("var"), nth(0n, ent)];
  const ivOp = [sym("var"), nth(1n, ent)];
  const limOp = nth(2n, ent);
  const sc = nth(3n, ent);
  const sh = nth(4n, ent);
  const step = nth(5n, ent);
  const lo = nth(6n, ent);
  const hi = nth(7n, ent);
  const leP = nth(8n, ent);
  const span = (hi - lo);
  const tb = (fx_2.get("tb") ?? null);
  const r0 = xaBeWasmOp(ivOp, 126n, null, fx_2, mc, acc);
  const r1 = xaBeWasmOp(limOp, 126n, null, fx_2, tail(r0), head(r0));
  const a1 = xaObjWasmIf(64n, xaObjWasmOp((al_truthy(leP) ? 87n : 83n), head(r1)));
  const rmx = xaBeWasmLhoistPushIvmax(ivOp, limOp, step, leP, fx_2, tail(r1), a1);
  const amx = xaObjWasmLocalTee(tb, head(rmx));
  const r2 = xaBeWasmOp(ivOp, 126n, null, fx_2, tail(rmx), amx);
  const a2 = (() => {
    const __th_1 = head(r2);
    const __th_2 = xaObjWasmOp(125n, __th_1);
    const __th_3 = xaObjWasmI64Const(34359738368n, __th_2);
    const __th_4 = xaObjWasmOp(86n, __th_3);
    const __th_5 = xaBeWasmOobBr(__th_4);
    const __th_6 = xaObjWasmLocalGet(tb, __th_5);
    const __th_7 = xaObjWasmI64Const((9223372036854775807n - step), __th_6);
    const __th_8 = xaObjWasmOp(85n, __th_7);
    return xaBeWasmOobBr(__th_8);
  })();
  const r4a = xaBeWasmOp(baseOp, 126n, null, fx_2, tail(r2), a2);
  const r4b = xaBeWasmOp(ivOp, 126n, null, fx_2, tail(r4a), head(r4a));
  const a4 = (() => {
    const __th_1 = xaBeWasmLhoistScale(sc, sh, head(r4b));
    const __th_2 = xaObjWasmOp(124n, __th_1);
    const __th_3 = xaObjWasmI64Const((lo - 4096n), __th_2);
    const __th_4 = xaObjWasmOp(124n, __th_3);
    const __th_5 = xaBeWasmChkLimitFx(span, fx_2, __th_4);
    return xaBeWasmOobBr(__th_5);
  })();
  const r5 = xaBeWasmOp(baseOp, 126n, null, fx_2, tail(r4b), a4);
  const a6 = (() => {
    const __th_1 = xaBeWasmLhoistScale(sc, sh, xaObjWasmLocalGet(tb, head(r5)));
    const __th_2 = xaObjWasmOp(124n, __th_1);
    const __th_3 = xaObjWasmI64Const((lo - 4096n), __th_2);
    const __th_4 = xaObjWasmOp(124n, __th_3);
    const __th_5 = xaBeWasmChkLimitFx(span, fx_2, __th_4);
    const __th_6 = xaBeWasmOobBr(__th_5);
    return xaObjWasmEnd(__th_6);
  })();
  return cons(a6, tail(r5));
}

/** Emit all hoisted pre-loop bounds checks in `hlst` before entering `loop`. */
// local
function xaBeWasmLhoistEmitList(hlst: unknown, fx_2: unknown, mc: unknown, acc: unknown): unknown {
  if ((hlst === null)) {
    return cons(acc, mc);
  } else {
    const r = xaBeWasmLhoistEmitOne(head(hlst), fx_2, mc, acc);
    return xaBeWasmLhoistEmitList(tail(hlst), fx_2, tail(r), head(r));
  }
}

/** Build `(cons skip-chk span-chk)` bounds-check plan (with affine index coalescing and loop hoisting) for a function. */
export function xaBeWasmMchkPlan(blks: unknown, infos: unknown, nb: unknown, scfg: unknown, ng: unknown, valtbl: unknown, vpPos: unknown): unknown {
  const preds = xaBeWasmSsyncPreds(infos, 0n, nb, new Map());
  const lend = ((scfg === null) ? new Map() : nth(1n, scfg));
  const lhs = (((scfg === null) || (al_len(lend) === 0n)) ? null : mapKeys(lend));
  const aff = xaBeWasmMchkAffBlks(blks, 0n, nb, new Map());
  const sar3 = ((lhs === null) ? new Map() : xaBeWasmLhSar3Blks(blks, 0n, nb, aff, new Map()));
  const lhR = (
    (lhs === null)
      ? [new Map(), new Map(), new Map(), new Map()]
      : xaBeWasmLhAllLoops(lhs, lhs, blks, lend, xaBeWasmLhBidx(blks, 0n, nb, new Map()), ng, valtbl, aff, sar3, vpPos, new Map(), new Map(), new Map(), new Map())
  );
  const res = xaBeWasmMchkBlks(blks, 0n, nb, preds, lend, new Map(), nth(0n, lhR), new Map(), ng, valtbl, aff);
  const vlh = xaBeWasmVlhPlan(blks, nb, scfg, ng, valtbl, aff);
  const sp0 = tail(res);
  const sp1 = ((al_len(nth(1n, lhR)) > 0n) ? mapPut(sp0, "vp-skip", nth(1n, lhR)) : sp0);
  const sp2 = ((al_len(nth(2n, lhR)) > 0n) ? mapPut(sp1, "lhoist", nth(2n, lhR)) : sp1);
  const sp3 = ((al_len(nth(3n, lhR)) > 0n) ? mapPut(sp2, "ghoist", nth(3n, lhR)) : sp2);
  const sp4 = ((al_len(vlh) > 0n) ? mapPut(sp3, "vlh", vlh) : sp3);
  const sp5 = ((al_len(aff) > 0n) ? mapPut(sp4, "aff", aff) : sp4);
  return cons(head(res), sp5);
}

/** True when the current block should emit inline biased bounds checks rather than outlined `__wasm_chk*`/`ld64` calls. */
export function xaBeWasmInlineMemP(bi: unknown, fx_2: unknown, mc: unknown): unknown {
  return (
    (!(al_truthy(xaBeWasmO(mc, "compact"))))
      ? (
        (!(al_truthy((fx_2.get("rt-p") ?? null))))
          ? al_or(
            (() => {
              const ilb = (fx_2.get("in-loop-blks") ?? null);
              return (al_bool((!(ilb === null))) && al_bool((!((ilb.get(bi) ?? null) === null))));
            })(),
            () => (
              al_truthy((fx_2.get("use-tlim8") ?? null))
                ? (() => {
                  const scfg = (fx_2.get("scfg") ?? null);
                  return (
                    al_bool((!(scfg === null))) &&
                    al_bool((!(al_truthy(xaAirVHasAttrP(xaAirBlkAttrs(xaAirVBlkAt(nth(0n, scfg), bi)), "cold")))))
                  );
                })()
                : null
            )
          )
          : null
      )
      : null
  );
}

/** Compare `addr - 4096` on the stack against the `nb`-byte limit, reading hoisted `$tlim8` when active. */
export function xaBeWasmChkLimitFx(nb: unknown, fx_2: unknown, acc: unknown): unknown {
  if (((nb === 8n) && al_truthy((fx_2.get("use-tlim8") ?? null)))) {
    return xaObjWasmOp(86n, xaObjWasmLocalGet((fx_2.get("tlim8") ?? null), acc));
  } else {
    return xaBeWasmChkLimit(nb, xaBeWasmGLim(nb), acc);
  }
}

/** Inline biased address check using `$tlim8` when hoisted: leaves biased i32 (`addr - 4096` if `bias-p`, else `addr`). */
export function xaBeWasmAddrInline(base: unknown, off: unknown, nb: unknown, fx_2: unknown, mc: unknown, acc: unknown): unknown {
  const ta = (fx_2.get("ta") ?? null);
  if (al_truthy(xaBeWasmBiasP(off))) {
    const r0 = xaBeWasmOp(base, 126n, null, fx_2, mc, acc);
    return cons(
      (() => {
        const __th_1 = head(r0);
        const __th_2 = xaObjWasmI64Const((xaAirVOpArg1(off) - 4096n), __th_1);
        const __th_3 = xaObjWasmOp(124n, __th_2);
        const __th_4 = xaObjWasmLocalTee(ta, __th_3);
        const __th_5 = xaBeWasmChkLimitFx(nb, fx_2, __th_4);
        const __th_6 = xaBeWasmOobBr(__th_5);
        const __th_7 = xaObjWasmLocalGet(ta, __th_6);
        return xaObjWasmOp(167n, __th_7);
      })(),
      tail(r0)
    );
  } else {
    const r0 = xaBeWasmOp(base, 126n, null, fx_2, mc, acc);
    const r1 = (
      (al_eq(xaAirVOpTag(off), sym("imm-i")) && (xaAirVOpArg1(off) === 0n))
        ? r0
        : (() => {
          const ro = xaBeWasmOp(off, 126n, null, fx_2, tail(r0), head(r0));
          return cons(cons(124n, head(ro)), tail(ro));
        })()
    );
    return cons(
      (() => {
        const __th_1 = head(r1);
        const __th_2 = xaObjWasmLocalTee(ta, __th_1);
        const __th_3 = xaObjWasmI64Const(4096n, __th_2);
        const __th_4 = xaObjWasmOp(125n, __th_3);
        const __th_5 = xaBeWasmChkLimitFx(nb, fx_2, __th_4);
        const __th_6 = xaBeWasmOobBr(__th_5);
        const __th_7 = xaObjWasmLocalGet(ta, __th_6);
        return xaObjWasmOp(167n, __th_7);
      })(),
      tail(r1)
    );
  }
}

/** Inline indexed address check (`base + idx*scale + off`) using `$tlim8` when hoisted and biased memarg offset. */
export function xaBeWasmAddrxInline(base: unknown, idx: unknown, scale: unknown, off: unknown, nb: unknown, fx_2: unknown, mc: unknown, acc: unknown): unknown {
  const ta = (fx_2.get("ta") ?? null);
  const r0 = xaBeWasmOp(base, 126n, null, fx_2, mc, acc);
  const r1 = xaBeWasmOp(idx, 126n, null, fx_2, tail(r0), head(r0));
  const sk = (al_eq(xaAirVOpTag(scale), sym("imm-i")) ? xaAirVOpArg1(scale) : 0n);
  const r2 = ((sk === 1n) ? r1 : ((sk === 2n) ? cons(cons(134n, xaObjWasmI64Const(1n, head(r1))), tail(r1)) : ((sk === 4n) ? cons(cons(134n, xaObjWasmI64Const(2n, head(r1))), tail(r1)) : ((sk === 8n) ? cons(cons(134n, xaObjWasmI64Const(3n, head(r1))), tail(r1)) : (() => {
    const rs = xaBeWasmOp(scale, 126n, null, fx_2, tail(r1), head(r1));
    return cons(cons(126n, head(rs)), tail(rs));
  })()))));
  const a2 = cons(124n, head(r2));
  if (al_truthy(xaBeWasmBiasP(off))) {
    return cons(
      (() => {
        const __th_1 = a2;
        const __th_2 = xaObjWasmI64Const((xaAirVOpArg1(off) - 4096n), __th_1);
        const __th_3 = xaObjWasmOp(124n, __th_2);
        const __th_4 = xaObjWasmLocalTee(ta, __th_3);
        const __th_5 = xaBeWasmChkLimitFx(nb, fx_2, __th_4);
        const __th_6 = xaBeWasmOobBr(__th_5);
        const __th_7 = xaObjWasmLocalGet(ta, __th_6);
        return xaObjWasmOp(167n, __th_7);
      })(),
      tail(r2)
    );
  } else {
    const r3 = (
      (al_eq(xaAirVOpTag(off), sym("imm-i")) && (xaAirVOpArg1(off) === 0n))
        ? cons(a2, tail(r2))
        : (() => {
          const ro = xaBeWasmOp(off, 126n, null, fx_2, tail(r2), a2);
          return cons(cons(124n, head(ro)), tail(ro));
        })()
    );
    return cons(
      (() => {
        const __th_1 = head(r3);
        const __th_2 = xaObjWasmLocalTee(ta, __th_1);
        const __th_3 = xaObjWasmI64Const(4096n, __th_2);
        const __th_4 = xaObjWasmOp(125n, __th_3);
        const __th_5 = xaBeWasmChkLimitFx(nb, fx_2, __th_4);
        const __th_6 = xaBeWasmOobBr(__th_5);
        const __th_7 = xaObjWasmLocalGet(ta, __th_6);
        return xaObjWasmOp(167n, __th_7);
      })(),
      tail(r3)
    );
  }
}

/** Push an already-proven-safe i32 address; when `0 <= k <= 4096`, `k` folds into the Wasm memarg offset (0 extra ops). */
// local
function xaBeWasmUncheckedAddr(base: unknown, k: unknown, fx_2: unknown, mc: unknown, acc: unknown): unknown {
  const r0 = xaBeWasmOp(base, 126n, null, fx_2, mc, acc);
  const a1 = xaObjWasmOp(167n, head(r0));
  return cons((((k >= 0n) && (k <= 4096n)) ? a1 : xaObjWasmOp(106n, xaObjWasmI32Const(k, a1))), tail(r0));
}

/** Memarg offset paired with `xa-be-wasm-unchecked-addr` / `xa-be-wasm-unchecked-addrx`. */
// local
function xaBeWasmUncheckedMoff(k: unknown): unknown {
  if (((k >= 0n) && (k <= 4096n))) {
    return k;
  } else {
    return 0n;
  }
}

/**
 * Push an already-proven-safe i32 indexed address `(wrap(base) + wrap(idx)*scale)` (+ k when outside 0..4096).
 * Reuses preheader-hoisted `i32` base/IV locals from `b32-map` when available to avoid redundant `i32.wrap_i64` ops.
 */
// local
function xaBeWasmUncheckedAddrx(base: unknown, idx: unknown, scale: unknown, k: unknown, fx_2: unknown, mc: unknown, acc: unknown): unknown {
  const bm = (fx_2.get("b32-map") ?? null);
  const bl = (
    ((!(bm === null)) && al_eq(xaAirVOpTag(base), sym("var")))
      ? (bm.get(al_str(xaAirVOpArg1(base))) ?? null)
      : null
  );
  const r0 = (
    (!(bl === null))
      ? cons(xaObjWasmLocalGet(bl, acc), mc)
      : (() => {
        const rb = xaBeWasmOp(base, 126n, null, fx_2, mc, acc);
        return cons(xaObjWasmOp(167n, head(rb)), tail(rb));
      })()
  );
  const il = (
    ((!(bm === null)) && al_eq(xaAirVOpTag(idx), sym("var")))
      ? (bm.get(al_str(xaAirVOpArg1(idx))) ?? null)
      : null
  );
  const r1 = (
    (!(il === null))
      ? cons(xaObjWasmLocalGet(il, head(r0)), tail(r0))
      : (() => {
        const ri = xaBeWasmOp(idx, 126n, null, fx_2, tail(r0), head(r0));
        return cons(xaObjWasmOp(167n, head(ri)), tail(ri));
      })()
  );
  const a1 = head(r1);
  const sk = (al_eq(xaAirVOpTag(scale), sym("imm-i")) ? xaAirVOpArg1(scale) : 0n);
  const a2 = ((sk === 1n) ? a1 : ((sk === 2n) ? xaObjWasmOp(116n, xaObjWasmI32Const(1n, a1)) : ((sk === 4n) ? xaObjWasmOp(116n, xaObjWasmI32Const(2n, a1)) : ((sk === 8n) ? xaObjWasmOp(116n, xaObjWasmI32Const(3n, a1)) : xaObjWasmOp(108n, xaObjWasmI32Const(sk, a1))))));
  const a3 = xaObjWasmOp(106n, a2);
  return cons((((k >= 0n) && (k <= 4096n)) ? a3 : xaObjWasmOp(106n, xaObjWasmI32Const(k, a3))), tail(r1));
}

/** Check coalesced span `[base + k-min, base + k-min + span)` once and return biased i32 `wrap(base + k-min - 4096)`. */
// local
function xaBeWasmSpanAddr(base: unknown, kMin: unknown, span: unknown, fx_2: unknown, mc: unknown, acc: unknown): unknown {
  const ta = (fx_2.get("ta") ?? null);
  const r0 = xaBeWasmOp(base, 126n, null, fx_2, mc, acc);
  const a1 = (() => {
    const __th_1 = head(r0);
    const __th_2 = xaObjWasmI64Const((kMin - 4096n), __th_1);
    const __th_3 = xaObjWasmOp(124n, __th_2);
    const __th_4 = xaObjWasmLocalTee(ta, __th_3);
    const __th_5 = xaBeWasmChkLimitFx(span, fx_2, __th_4);
    const __th_6 = xaBeWasmOobBr(__th_5);
    const __th_7 = xaObjWasmLocalGet(ta, __th_6);
    return xaObjWasmOp(167n, __th_7);
  })();
  return cons(a1, tail(r0));
}

/** Check coalesced indexed span `[base + idx*scale + k-min, +span)` once, returning biased i32 `wrap(addr - 4096)`. */
// local
function xaBeWasmSpanAddrx(base: unknown, idx: unknown, scale: unknown, kMin: unknown, span: unknown, fx_2: unknown, mc: unknown, acc: unknown): unknown {
  const ta = (fx_2.get("ta") ?? null);
  const r0 = xaBeWasmOp(base, 126n, null, fx_2, mc, acc);
  const r1 = xaBeWasmOp(idx, 126n, null, fx_2, tail(r0), head(r0));
  const sk = (al_eq(xaAirVOpTag(scale), sym("imm-i")) ? xaAirVOpArg1(scale) : 0n);
  const r2 = ((sk === 1n) ? r1 : ((sk === 2n) ? cons(cons(134n, xaObjWasmI64Const(1n, head(r1))), tail(r1)) : ((sk === 4n) ? cons(cons(134n, xaObjWasmI64Const(2n, head(r1))), tail(r1)) : ((sk === 8n) ? cons(cons(134n, xaObjWasmI64Const(3n, head(r1))), tail(r1)) : (() => {
    const rs = xaBeWasmOp(scale, 126n, null, fx_2, tail(r1), head(r1));
    return cons(cons(126n, head(rs)), tail(rs));
  })()))));
  const a2 = (() => {
    const __th_1 = cons(124n, head(r2));
    const __th_2 = xaObjWasmI64Const((kMin - 4096n), __th_1);
    const __th_3 = xaObjWasmOp(124n, __th_2);
    const __th_4 = xaObjWasmLocalTee(ta, __th_3);
    const __th_5 = xaBeWasmChkLimitFx(span, fx_2, __th_4);
    const __th_6 = xaBeWasmOobBr(__th_5);
    const __th_7 = xaObjWasmLocalGet(ta, __th_6);
    return xaObjWasmOp(167n, __th_7);
  })();
  return cons(a2, tail(r2));
}

/** Optimized `l.load*` lowering: skips dominated redundant checks, coalesces same-base spans, inlines in hot loops. */
export function xaBeWasmEmitLoadOpt(ins: unknown, bi: unknown, ii: unknown, fx_2: unknown, mc: unknown, acc: unknown): unknown {
  const args = xaAirInstArgs(ins);
  const ty = xaBeWasmImmType(args);
  const rest = ((ty === null) ? args : tail(args));
  const d = head(xaAirInstDsts(ins));
  const dn = xaAirVDstName(d);
  const sk = xaBeWasmSlotOf(dn, fx_2);
  const mty = ((ty === null) ? xaBeWasmTyname(xaAirVDstType(d)) : ty);
  const off = (pairp(tail(rest)) ? nth(1n, rest) : [sym("imm-i"), 0n]);
  const key = al_wrap((al_wrap((bi * 4294967296n)) + ii));
  const skip = (fx_2.get("mchk-skip") ?? null);
  const spans = (fx_2.get("mchk-span") ?? null);
  if (((!(skip === null)) && (!((skip.get(key) ?? null) === null)))) {
    const k = xaAirVOpArg1(off);
    const r = xaBeWasmUncheckedAddr(nth(0n, rest), k, fx_2, mc, xaBeWasmSlotPre(sk, fx_2, acc));
    return cons(
      xaBeWasmSetPre(
        dn,
        sk,
        xaBeWasmMemVt(mty),
        fx_2,
        xaBeWasmLoadTyO(mty, xaBeWasmUncheckedMoff(k), head(r))
      ),
      tail(r)
    );
  } else if (((!(spans === null)) && (!((spans.get(key) ?? null) === null)))) {
    const sp = (spans.get(key) ?? null);
    const r = xaBeWasmSpanAddr(nth(0n, rest), head(sp), tail(sp), fx_2, mc, xaBeWasmSlotPre(sk, fx_2, acc));
    const mo = (4096n + (xaAirVOpArg1(off) - head(sp)));
    return cons(xaBeWasmSetPre(dn, sk, xaBeWasmMemVt(mty), fx_2, xaBeWasmLoadTyO(mty, mo, head(r))), tail(r));
  } else if (al_truthy(xaBeWasmInlineMemP(bi, fx_2, mc))) {
    const r = xaBeWasmAddrInline(nth(0n, rest), off, xaBeWasmMemWidth(mty), fx_2, mc, xaBeWasmSlotPre(sk, fx_2, acc));
    return cons(
      xaBeWasmSetPre(dn, sk, xaBeWasmMemVt(mty), fx_2, xaBeWasmLoadTyO(mty, xaBeWasmMoff(off), head(r))),
      tail(r)
    );
  } else {
    return xaBeWasmEmitLoad(ins, fx_2, mc, acc);
  }
}

/** Optimized `l.store*` lowering: skips dominated redundant checks and inlines bounds checks in hot loops. */
export function xaBeWasmEmitStoreOpt(ins: unknown, bi: unknown, ii: unknown, fx_2: unknown, mc: unknown, acc: unknown): unknown {
  const args = xaAirInstArgs(ins);
  const ty = xaBeWasmImmType(args);
  const rest = ((ty === null) ? args : tail(args));
  const off = nth(1n, rest);
  const vop = nth(2n, rest);
  const mty = ((ty === null) ? xaBeWasmOpty(vop, fx_2) : ty);
  const key = al_wrap((al_wrap((bi * 4294967296n)) + ii));
  const skip = (fx_2.get("mchk-skip") ?? null);
  if (((!(skip === null)) &&
    (!((skip.get(key) ?? null) === null)) &&
    (!(al_truthy(xaBeWasmO(mc, "compact")) &&
      (xaBeWasmMemVt(mty) === 126n) &&
      (xaBeWasmMemWidth(mty) === 8n) &&
      (!(xaBeWasmSt64OffStub(xaAirVOpArg1(off)) === null)))))) {
    const k = xaAirVOpArg1(off);
    const r0 = xaBeWasmUncheckedAddr(nth(0n, rest), k, fx_2, mc, acc);
    const r1 = xaBeWasmOp(vop, xaBeWasmMemVt(mty), null, fx_2, tail(r0), head(r0));
    return cons(xaBeWasmStoreTyO(mty, xaBeWasmUncheckedMoff(k), head(r1)), tail(r1));
  } else if (al_truthy(xaBeWasmInlineMemP(bi, fx_2, mc))) {
    const r0 = xaBeWasmAddrInline(nth(0n, rest), off, xaBeWasmMemWidth(mty), fx_2, mc, acc);
    const r1 = xaBeWasmOp(vop, xaBeWasmMemVt(mty), null, fx_2, tail(r0), head(r0));
    return cons(xaBeWasmStoreTyO(mty, xaBeWasmMoff(off), head(r1)), tail(r1));
  } else {
    return xaBeWasmEmitStore(ins, fx_2, mc, acc);
  }
}

/** Optimized `l.loadx` lowering: skips dominated redundant indexed checks, coalesces spans, and inlines in hot loops. */
export function xaBeWasmEmitLoadxOpt(ins: unknown, bi: unknown, ii: unknown, fx_2: unknown, mc: unknown, acc: unknown): unknown {
  const args = xaAirInstArgs(ins);
  const ty = xaBeWasmImmType(args);
  const rest = ((ty === null) ? args : tail(args));
  const d = head(xaAirInstDsts(ins));
  const dn = xaAirVDstName(d);
  const sk = xaBeWasmSlotOf(dn, fx_2);
  const mty = ((ty === null) ? xaBeWasmTyname(xaAirVDstType(d)) : ty);
  const off = ((xaListLen(rest) >= 4n) ? nth(3n, rest) : [sym("imm-i"), 0n]);
  const key = al_wrap((al_wrap((bi * 4294967296n)) + ii));
  const skip = (fx_2.get("mchk-skip") ?? null);
  const spans = (fx_2.get("mchk-span") ?? null);
  if (((!(skip === null)) && (!((skip.get(key) ?? null) === null)))) {
    const k = xaAirVOpArg1(off);
    const r = xaBeWasmUncheckedAddrx(nth(0n, rest), nth(1n, rest), nth(2n, rest), k, fx_2, mc, xaBeWasmSlotPre(sk, fx_2, acc));
    return cons(
      xaBeWasmSetPre(
        dn,
        sk,
        xaBeWasmMemVt(mty),
        fx_2,
        xaBeWasmLoadTyO(mty, xaBeWasmUncheckedMoff(k), head(r))
      ),
      tail(r)
    );
  } else if (((!(spans === null)) && (!((spans.get(key) ?? null) === null)))) {
    const sp = (spans.get(key) ?? null);
    const r = xaBeWasmSpanAddrx(nth(0n, rest), nth(1n, rest), nth(2n, rest), head(sp), tail(sp), fx_2, mc, xaBeWasmSlotPre(sk, fx_2, acc));
    const mo = (4096n + (xaAirVOpArg1(off) - head(sp)));
    return cons(xaBeWasmSetPre(dn, sk, xaBeWasmMemVt(mty), fx_2, xaBeWasmLoadTyO(mty, mo, head(r))), tail(r));
  } else if (al_truthy(xaBeWasmInlineMemP(bi, fx_2, mc))) {
    const r = xaBeWasmAddrxInline(nth(0n, rest), nth(1n, rest), nth(2n, rest), off, xaBeWasmMemWidth(mty), fx_2, mc, xaBeWasmSlotPre(sk, fx_2, acc));
    return cons(
      xaBeWasmSetPre(dn, sk, xaBeWasmMemVt(mty), fx_2, xaBeWasmLoadTyO(mty, xaBeWasmMoff(off), head(r))),
      tail(r)
    );
  } else {
    return xaBeWasmEmitLoadxDiet(ins, fx_2, mc, acc);
  }
}

/** Optimized `l.storex` lowering: skips dominated redundant indexed checks and inlines checks in hot loops. */
export function xaBeWasmEmitStorexOpt(ins: unknown, bi: unknown, ii: unknown, fx_2: unknown, mc: unknown, acc: unknown): unknown {
  const args = xaAirInstArgs(ins);
  const ty = xaBeWasmImmType(args);
  const rest = ((ty === null) ? args : tail(args));
  const n = xaListLen(rest);
  const vop = nth(al_wrap((n - 1n)), rest);
  const off = ((n >= 5n) ? nth(3n, rest) : [sym("imm-i"), 0n]);
  const mty = ((ty === null) ? xaBeWasmOpty(vop, fx_2) : ty);
  const key = al_wrap((al_wrap((bi * 4294967296n)) + ii));
  const skip = (fx_2.get("mchk-skip") ?? null);
  if (((!(skip === null)) && (!((skip.get(key) ?? null) === null)))) {
    const k = xaAirVOpArg1(off);
    const r0 = xaBeWasmUncheckedAddrx(nth(0n, rest), nth(1n, rest), nth(2n, rest), k, fx_2, mc, acc);
    const r1 = xaBeWasmOp(vop, xaBeWasmMemVt(mty), null, fx_2, tail(r0), head(r0));
    return cons(xaBeWasmStoreTyO(mty, xaBeWasmUncheckedMoff(k), head(r1)), tail(r1));
  } else if (al_truthy(xaBeWasmInlineMemP(bi, fx_2, mc))) {
    const r0 = xaBeWasmAddrxInline(nth(0n, rest), nth(1n, rest), nth(2n, rest), off, xaBeWasmMemWidth(mty), fx_2, mc, acc);
    const r1 = xaBeWasmOp(vop, xaBeWasmMemVt(mty), null, fx_2, tail(r0), head(r0));
    return cons(xaBeWasmStoreTyO(mty, xaBeWasmMoff(off), head(r1)), tail(r1));
  } else {
    return xaBeWasmEmitStorexDiet(ins, fx_2, mc, acc);
  }
}

/**
 * Inline Wasm32 fast path for `call.rt rt_w1d_vec_writable(obj)` and `rt_w1d_in_nursery(obj)` (zero call overhead).
 * Semantics match `src/xa_air_rt_w1_data.aln` exactly (with Wasm32 `tc[sandbox] == 0`); returns `(acc . mc)` or `nil`.
 */
export function xaBeWasmEmitCallInline(ins: unknown, bi: unknown, fx_2: unknown, mc: unknown, acc: unknown): unknown {
  const op = al_str(xaAirInstOp(ins));
  const args = xaAirInstArgs(ins);
  const nm = xaAirVCalleeName(args);
  const ds = xaAirInstDsts(ins);
  const vwP = al_equal(nm, "rt_w1d_vec_writable");
  const inP = al_equal(nm, "rt_w1d_in_nursery");
  if ((al_equal(op, "call.rt") &&
    (al_truthy(vwP) || al_truthy(inP)) &&
    (xaListLen(args) === 2n) &&
    pairp(ds) &&
    (tail(ds) === null) &&
    (!(al_truthy(xaBeWasmO(mc, "compact")))) &&
    (!(al_truthy((fx_2.get("rt-p") ?? null)))))) {
    const ta = (fx_2.get("ta") ?? null);
    const tb = (fx_2.get("tb") ?? null);
    const b0 = xaBeWasmTcBase();
    const ns = (b0 + nth(0n, xaAirTcSlotInfo("nursery-start")));
    const ab = (b0 + nth(0n, xaAirTcSlotInfo("arena-base")));
    const ne = (b0 + nth(0n, xaAirTcSlotInfo("nursery-end")));
    const ad = (b0 + nth(0n, xaAirTcSlotInfo("arena-depth")));
    const os = (b0 + nth(0n, xaAirTcSlotInfo("old-start")));
    const ob = (b0 + nth(0n, xaAirTcSlotInfo("old-bump")));
    const r0 = xaBeWasmOp(nth(1n, args), 126n, null, fx_2, mc, acc);
    const aNur = xaBeWasmAsm(
      head(r0),
      ltee(ta),
      i32(ns),
      mem(41n, 3n, 0n),
      op(90n),
      lget(ta),
      i32(ab),
      mem(41n, 3n, 0n),
      ltee(tb),
      op(90n),
      op(113n),
      lget(ta),
      i32(ne),
      mem(41n, 3n, 0n),
      op(84n),
      op(113n)
    );
    const aRes = (
      al_truthy(inP)
        ? xaObjWasmOp(173n, aNur)
        : xaBeWasmAsm(
          aNur,
          if_(126n),
          i64(1n),
          else_(),
          lget(tb),
          i32(ad),
          mem(41n, 3n, 0n),
          op(132n),
          op(80n),
          lget(ta),
          i32(os),
          mem(41n, 3n, 0n),
          op(90n),
          op(113n),
          lget(ta),
          i32(ob),
          mem(41n, 3n, 0n),
          op(84n),
          op(113n),
          op(173n),
          end()
        )
    );
    return cons(xaBeWasmSet(xaAirVDstName(head(ds)), 126n, fx_2, aRes), tail(r0));
  } else {
    return null;
  }
}

/** Push `(cons (fx+ d 1) elem)` onto `stk` for each element of a quoted list spine `xs`. */
// local
function xaBeWasmQNeedList(xs: unknown, d: unknown, stk: unknown): unknown {
  if ((xs === null)) {
    return stk;
  } else {
    return xaBeWasmQNeedList(tail(xs), d, cons(cons(al_wrap((d + 1n)), head(xs)), stk));
  }
}

/** Push `(cons k elem)` for each element of a quoted vector `xs` from slot `k` upward. */
// local
function xaBeWasmQNeedVec(xs: unknown, k: unknown, stk: unknown): unknown {
  if ((xs === null)) {
    return stk;
  } else {
    return xaBeWasmQNeedVec(tail(xs), al_wrap((k + 1n)), cons(cons(k, head(xs)), stk));
  }
}

/** Push `(visit (d+1) elem)` + `(vset d i)` tasks for an in-place O(1)-slot quoted vector (`rev-elems` is reversed). */
export function xaBeWasmQVecFill(revElems: unknown, d: unknown, i: unknown, rest: unknown): unknown {
  if ((revElems === null)) {
    return rest;
  } else {
    return xaBeWasmQVecFill(tail(revElems), d, al_wrap((i - 1n)), cons([sym("visit"), al_wrap((d + 1n)), head(revElems)], cons([sym("vset"), d, i], rest)));
  }
}

/** Fail closed at compile time if `nslots` startup shadow slots exceed usable Wasm32 shadow-stack capacity. */
export function xaBeWasmQCheckCap(nslots: unknown, mc: unknown): unknown {
  const need = al_wrap((8n * al_wrap((nslots + 2n))));
  const avail = al_wrap((al_wrap((xaBeWasmShadowHi(mc) - xaBeWasmShadowSoftMc(mc))) - 16384n));
  if ((need > avail)) {
    throw new Error(("unsupported on wasm32: quoted literal requires " + al_str(nslots) + " startup shadow slots (exceeds shadow stack capacity)"));
  } else {
    return true;
  }
}

/** Tail-recursive worklist computing peak startup shadow-slot count needed by `xa-be-wasm-q-work`. */
// local
function xaBeWasmQNeedLoop(stk: unknown, mx: unknown): unknown {
  if ((stk === null)) {
    return mx;
  } else {
    const top = head(stk);
    const d = head(top);
    const qv = tail(top);
    const rem = tail(stk);
    const mx1 = ((al_wrap((d + 1n)) > mx) ? al_wrap((d + 1n)) : mx);
    if ((pairp(qv) && al_eq(head(qv), sym("__xa_vec_lit")))) {
      if ((!al_truthy(xaAirProperListP(tail(qv))))) {
        throw new Error("Malformed vector literal: improper argument list");
      } else {
        const n = xaListLen(tail(qv));
        if ((n >= 32n)) {
          const mx2 = ((al_wrap((d + 2n)) > mx1) ? al_wrap((d + 2n)) : mx1);
          return xaBeWasmQNeedLoop(xaBeWasmQNeedList(tail(qv), d, rem), mx2);
        } else {
          const need = al_wrap((al_wrap((d + n)) + 1n));
          const mx2 = ((need > mx1) ? need : mx1);
          return xaBeWasmQNeedLoop(xaBeWasmQNeedVec(tail(qv), al_wrap((d + 1n)), rem), mx2);
        }
      }
    } else if ((pairp(qv) && al_eq(head(qv), sym("__xa_map_lit")))) {
      return xaBeWasmQNeedLoop(cons(cons(al_wrap((d + 1n)), tail(qv)), rem), mx1);
    } else if (pairp(qv)) {
      const sp = xaQpairSplit(qv, null);
      return xaBeWasmQNeedLoop(cons(cons(d, tail(sp)), xaBeWasmQNeedList(head(sp), d, rem)), mx1);
    } else {
      return xaBeWasmQNeedLoop(rem, mx1);
    }
  }
}

/** Compute exact startup shadow-slot count (minimum 16) needed across eager quotes `quos`. */
export function xaBeWasmQNeedSlots(quos: unknown): unknown {
  return xaBeWasmQNeedAll(quos, 16n);
}

/** Accumulate peak shadow-slot count across quote entries `quos` into `mx`. */
// local
function xaBeWasmQNeedAll(quos: unknown, mx: unknown): unknown {
  if ((quos === null)) {
    return mx;
  } else {
    return xaBeWasmQNeedAll(tail(quos), xaBeWasmQNeedLoop([cons(0n, tail(head(quos)))], mx));
  }
}

/**
 * Intern a Wasm32 static-quote source label into `st`, returning `(u32-word . st2)` with `(idx << 3) | tag`.
 * `st` is `#(mod src-map src-rev nsrc wide-map wide-rev nwide f64-map f64-rev nf64 hc-fast hc-slow bytes-rev ncells)`.
 */
// local
function xaBeWasmQsSrcWord(lbl: unknown, tag: unknown, st: unknown): unknown {
  const hit = ((al_at(st, 1n)).get(lbl) ?? null);
  if ((hit === null)) {
    const idx = al_at(st, 3n);
    if ((idx >= 536870912n)) {
      throw new Error("xa-be-wasm-qs: source table exceeds 29-bit index limit");
    } else {
      const st1 = mapPut(mapPut(mapPut(st, 1n, mapPut(al_at(st, 1n), lbl, idx)), 2n, cons(lbl, al_at(st, 2n))), 3n, al_wrap((idx + 1n)));
      return cons((al_wrap((idx << 3n)) | tag), st1);
    }
  } else {
    return cons((al_wrap((hit << 3n)) | tag), st);
  }
}

/** Intern a wide 61-bit fixnum into a deduplicated 8-byte data slot `xqw_<i>` for Wasm32 static quotes. */
// local
function xaBeWasmQsWideWord(x: unknown, st: unknown): unknown {
  const hit = ((al_at(st, 4n)).get(x) ?? null);
  if ((!(hit === null))) {
    return xaBeWasmQsSrcWord(hit, 2n, st);
  } else {
    const wi = al_at(st, 6n);
    const lbl = xaObjSym("xqw_", wi, al_at(st, 0n));
    const st1 = mapPut(mapPut(mapPut(st, 4n, mapPut(al_at(st, 4n), x, lbl)), 5n, cons(cons(lbl, (x * 8n)), al_at(st, 5n))), 6n, al_wrap((wi + 1n)));
    return xaBeWasmQsSrcWord(lbl, 2n, st1);
  }
}

/** Intern a static boxed f64 `(4312, bits)` into `xbw_qsf64_<i>`, returning tag-5 source word `(word . st2)`. */
// local
function xaBeWasmQsF64Word(x: unknown, st: unknown): unknown {
  const bits = xaBeA64F64ToBits(x);
  const hit = ((al_at(st, 7n)).get(bits) ?? null);
  if ((!(hit === null))) {
    return xaBeWasmQsSrcWord(hit, 5n, st);
  } else {
    const fi = al_at(st, 9n);
    const lbl = xaObjSym("xbw_qsf64_", fi, al_at(st, 0n));
    const st1 = mapPut(mapPut(mapPut(st, 7n, mapPut(al_at(st, 7n), bits, lbl)), 8n, cons(cons(lbl, bits), al_at(st, 8n))), 9n, al_wrap((fi + 1n)));
    return xaBeWasmQsSrcWord(lbl, 5n, st1);
  }
}

/** Encode one non-pair atom into a 32-bit Wasm32 DAG field word (`0..2^32-1`), returning `(word . st2)`. */
// local
function xaBeWasmQsEncAtom(x: unknown, st: unknown): unknown {
  if ((x === null)) {
    return cons(7n, st);
  } else if (f64p(x)) {
    return xaBeWasmQsF64Word(x, st);
  } else if (numberp(x)) {
    if (((x >= -268435456n) && (x <= 268435455n))) {
      const w0 = al_wrap((x * 8n));
      return cons(((w0 < 0n) ? (w0 + 4294967296n) : w0), st);
    } else if (al_truthy(xaBeA64FixnumFits(x))) {
      return xaBeWasmQsWideWord(x, st);
    } else {
      const pr = xaCmodInternBig(numberToString(x), al_at(st, 0n));
      return xaBeWasmQsSrcWord(xaObjSym("xbig_", head(pr), tail(pr)), 2n, mapPut(st, 0n, tail(pr)));
    }
  } else if (stringp(x)) {
    if ((al_len(x) === 0n)) {
      return xaBeWasmQsSrcWord("rt_val_empty_str", 2n, st);
    } else {
      const pr = xaCmodInternStr(x, al_at(st, 0n));
      return xaBeWasmQsSrcWord(xaObjSym("xstr_", head(pr), tail(pr)), 4n, mapPut(st, 0n, tail(pr)));
    }
  } else {
    const low = stringDowncase(al_str(x));
    if (al_equal(low, "t")) {
      return xaBeWasmQsSrcWord("rt_val_t", 2n, st);
    } else {
      const pr = xaCmodInternSym(low, al_at(st, 0n));
      return xaBeWasmQsSrcWord(xaObjSym("xsym_", head(pr), tail(pr)), 2n, mapPut(st, 0n, tail(pr)));
    }
  }
}

/** Append packed 8-byte little-endian `[car-w LE32][cdr-w LE32]` onto reversed chunk list `acc`. */
// local
function xaBeWasmQsPushCell(carW: unknown, cdrW: unknown, acc: unknown): unknown {
  if ((cdrW < 268435456n)) {
    return cons(bytesU64((carW | al_wrap((cdrW << 32n)))), acc);
  } else {
    return cons(bytesU32(cdrW), cons(bytesU32(carW), acc));
  }
}

/** Hash-cons one pair `(car-w, cdr-w)` into the Wasm32 global DAG in `st`, returning `(cell-field-word . st2)`. */
// local
function xaBeWasmQsInternPair(carW: unknown, cdrW: unknown, st: unknown): unknown {
  const fastP = (al_bool((carW < 1073741824n)) && al_bool((cdrW < 1073741824n)));
  const k = (al_truthy(fastP) ? (al_wrap((carW << 30n)) | cdrW) : ((carW * 4294967296n) + cdrW));
  const slot = (al_truthy(fastP) ? 10n : 11n);
  const tbl = al_at(st, slot);
  const hit = (tbl.get(k) ?? null);
  if ((!(hit === null))) {
    return cons((al_wrap((hit << 3n)) | 1n), st);
  } else {
    const idx = al_at(st, 13n);
    if ((idx >= 536870912n)) {
      throw new Error("xa-be-wasm-qs: static DAG exceeds 29-bit cell limit");
    } else {
      const b1 = xaBeWasmQsPushCell(carW, cdrW, al_at(st, 12n));
      const st1 = mapPut(mapPut(mapPut(st, slot, mapPut(tbl, k, idx)), 12n, b1), 13n, al_wrap((idx + 1n)));
      return cons((al_wrap((idx << 3n)) | 1n), st1);
    }
  }
}

/** Bottom-up iterative postorder hash-consing of one static quote into the Wasm32 DAG; returns `(root-idx . st2)`. */
// local
function xaBeWasmQsHcLoop(stk: unknown, wStk: unknown, st: unknown): unknown {
  if ((stk === null)) {
    return cons((head(wStk) >> 3n), st);
  } else {
    const top = head(stk);
    const rem = tail(stk);
    if ((head(top) === 0n)) {
      const x = tail(top);
      if (pairp(x)) {
        return xaBeWasmQsHcLoop(cons(cons(0n, head(x)), cons(cons(0n, tail(x)), cons(cons(1n, null), rem))), wStk, st);
      } else {
        const r = xaBeWasmQsEncAtom(x, st);
        return xaBeWasmQsHcLoop(rem, cons(head(r), wStk), tail(r));
      }
    } else {
      const cdrW = head(wStk);
      const carW = head(tail(wStk));
      const r = xaBeWasmQsInternPair(carW, cdrW, st);
      return xaBeWasmQsHcLoop(rem, cons(head(r), tail(tail(wStk))), tail(r));
    }
  }
}

/** Hash-cons every static quote of `sq` into one shared Wasm32 DAG; returns `(cons roots-fwd st)`. */
// local
function xaBeWasmQsImagesLoop(sq: unknown, rootsRev: unknown, st: unknown): unknown {
  if ((sq === null)) {
    return cons(reverse(rootsRev), st);
  } else {
    const ent = head(sq);
    const r = xaBeWasmQsHcLoop([cons(0n, tail(ent))], null, st);
    return xaBeWasmQsImagesLoop(tail(sq), cons(cons(head(ent), head(r)), rootsRev), tail(r));
  }
}

/** Prepend wide-fixnum 8-byte slots onto reversed data accumulator `acc`. */
// local
function xaBeWasmQsWideItems(ws: unknown, acc: unknown): unknown {
  if ((ws === null)) {
    return acc;
  } else {
    const w = head(ws);
    return xaBeWasmQsWideItems(tail(ws), cons([48n, xaQsWordBytes(tail(w))], cons([0n, head(w)], acc)));
  }
}

/** Prepend static boxed f64 `(4312, bits)` records onto reversed data accumulator `acc`. */
// local
function xaBeWasmQsF64Items(fs: unknown, acc: unknown): unknown {
  if ((fs === null)) {
    return acc;
  } else {
    const f = head(fs);
    return xaBeWasmQsF64Items(tail(fs), cons([46n, tail(f)], cons([46n, 4312n], cons([0n, head(f)], cons([50n], acc)))));
  }
}

/** Prepend `(root-byte-off+1, &xq_<qid>)` quad pairs onto reversed data accumulator `acc`. */
// local
function xaBeWasmQsRootItems(roots: unknown, mod: unknown, acc: unknown): unknown {
  if ((roots === null)) {
    return acc;
  } else {
    const r = head(roots);
    return xaBeWasmQsRootItems(tail(roots), mod, cons(
      [47n, xaObjSym("xq_", head(r), mod)],
      cons([46n, al_wrap((al_wrap((tail(r) * 24n)) + 1n))], acc)
    ));
  }
}

/**
 * Build Wasm32 static-quote DAG plan for live quotes `lquos`.
 * Returns `(list equos qs-bss-rev qs-data-rev ncells nroots mc2)` (`ncells = 0` when no quotes qualify).
 */
export function xaBeWasmQsBuild(lquos: unknown, mc: unknown): unknown {
  const sq = xaQsStaticQuos(lquos, null);
  if ((sq === null)) {
    return [lquos, null, null, 0n, 0n, mc];
  } else {
    const sqm = xaBeWasmQsQidMap(sq, new Map());
    const equos = xaQsEagerQuos(lquos, sqm, null);
    const st0 = [
      (mc.get("cmod") ?? null),
      new Map(),
      null,
      0n,
      new Map(),
      null,
      0n,
      new Map(),
      null,
      0n,
      new Map(),
      new Map(),
      null,
      0n
    ];
    const res = xaBeWasmQsImagesLoop(sq, null, st0);
    const roots = head(res);
    const st = tail(res);
    const mod = al_at(st, 0n);
    const ncells = al_at(st, 13n);
    const nroots = xaListLen(roots);
    const bssBytes = (al_wrap((al_wrap((ncells * 24n)) + 15n)) & -16n);
    const packed = bytesConcat(reverse(al_at(st, 12n)));
    const qbss = [[49n, bssBytes], [0n, "xa_qs_cells"], [51n]];
    const qdata = (() => {
      const __th_1 = [[50n]];
      const __th_2 = xaBeWasmQsWideItems(reverse(al_at(st, 5n)), __th_1);
      const __th_3 = xaBeWasmQsF64Items(reverse(al_at(st, 8n)), __th_2);
      const __th_4 = cons([50n], __th_3);
      const __th_5 = cons([0n, "xa_qs_src"], __th_4);
      const __th_6 = xaQsSrcItems(reverse(al_at(st, 2n)), __th_5);
      const __th_7 = cons([0n, "xa_qs_roots"], __th_6);
      const __th_8 = xaBeWasmQsRootItems(roots, mod, __th_7);
      const __th_9 = cons([0n, "xqp_all"], __th_8);
      return cons([48n, packed], __th_9);
    })();
    return [equos, qbss, qdata, ncells, nroots, mapPut(mc, "cmod", mod)];
  }
}

/** Build QID lookup map for static quote entries `sq`. */
// local
function xaBeWasmQsQidMap(sq: unknown, m: unknown): unknown {
  if ((sq === null)) {
    return m;
  } else {
    return xaBeWasmQsQidMap(tail(sq), mapPut(m, head(head(sq)), true));
  }
}

/**
 * Emit one field decode of `rt_wasm_qs_unpack`: load u32 `[xqp+src-off]`, decode tag 1/2/4/5/0/7, store at `[dst+dst-off]`.
 * Params: 0=cells_p, 1=xqp_p, 2=ncells, 3=src_p, 4=roots_p, 5=nroots. Locals: 6=dst, 7=w, 8=tag, 9=k.
 */
// local
function xaBeWasmQsUnpackField(srcOff: unknown, dstOff: unknown, acc: unknown): unknown {
  const __th_1 = acc;
  const __th_2 = xaObjWasmLocalGet(6n, __th_1);
  const __th_3 = xaObjWasmLocalGet(1n, __th_2);
  const __th_4 = xaObjWasmMem(40n, 2n, srcOff, __th_3);
  const __th_5 = xaObjWasmLocalTee(7n, __th_4);
  const __th_6 = xaObjWasmI32Const(7n, __th_5);
  const __th_7 = xaObjWasmOp(113n, __th_6);
  const __th_8 = xaObjWasmLocalTee(8n, __th_7);
  const __th_9 = xaObjWasmI32Const(1n, __th_8);
  const __th_10 = xaObjWasmOp(70n, __th_9);
  const __th_11 = xaObjWasmIf(126n, __th_10);
  const __th_12 = xaObjWasmLocalGet(0n, __th_11);
  const __th_13 = xaObjWasmLocalGet(7n, __th_12);
  const __th_14 = xaObjWasmI32Const(3n, __th_13);
  const __th_15 = xaObjWasmOp(118n, __th_14);
  const __th_16 = xaObjWasmI32Const(24n, __th_15);
  const __th_17 = xaObjWasmOp(108n, __th_16);
  const __th_18 = xaObjWasmOp(106n, __th_17);
  const __th_19 = xaObjWasmOp(173n, __th_18);
  const __th_20 = xaObjWasmI64Const(1n, __th_19);
  const __th_21 = xaObjWasmOp(132n, __th_20);
  const __th_22 = xaObjWasmElse(__th_21);
  const __th_23 = xaObjWasmLocalGet(8n, __th_22);
  const __th_24 = xaObjWasmI32Const(2n, __th_23);
  const __th_25 = xaObjWasmOp(70n, __th_24);
  const __th_26 = xaObjWasmIf(126n, __th_25);
  const __th_27 = xaObjWasmLocalGet(3n, __th_26);
  const __th_28 = xaObjWasmLocalGet(7n, __th_27);
  const __th_29 = xaObjWasmI32Const(-8n, __th_28);
  const __th_30 = xaObjWasmOp(113n, __th_29);
  const __th_31 = xaObjWasmOp(106n, __th_30);
  const __th_32 = xaObjWasmMem(40n, 2n, 0n, __th_31);
  const __th_33 = xaObjWasmMem(41n, 3n, 0n, __th_32);
  const __th_34 = xaObjWasmElse(__th_33);
  const __th_35 = xaObjWasmLocalGet(8n, __th_34);
  const __th_36 = xaObjWasmI32Const(4n, __th_35);
  const __th_37 = xaObjWasmOp(70n, __th_36);
  const __th_38 = xaObjWasmIf(126n, __th_37);
  const __th_39 = xaObjWasmLocalGet(3n, __th_38);
  const __th_40 = xaObjWasmLocalGet(7n, __th_39);
  const __th_41 = xaObjWasmI32Const(-8n, __th_40);
  const __th_42 = xaObjWasmOp(113n, __th_41);
  const __th_43 = xaObjWasmOp(106n, __th_42);
  const __th_44 = xaObjWasmMem(40n, 2n, 0n, __th_43);
  const __th_45 = xaObjWasmOp(173n, __th_44);
  const __th_46 = xaObjWasmI64Const(2n, __th_45);
  const __th_47 = xaObjWasmOp(132n, __th_46);
  const __th_48 = xaObjWasmElse(__th_47);
  const __th_49 = xaObjWasmLocalGet(8n, __th_48);
  const __th_50 = xaObjWasmI32Const(5n, __th_49);
  const __th_51 = xaObjWasmOp(70n, __th_50);
  const __th_52 = xaObjWasmIf(126n, __th_51);
  const __th_53 = xaObjWasmLocalGet(3n, __th_52);
  const __th_54 = xaObjWasmLocalGet(7n, __th_53);
  const __th_55 = xaObjWasmI32Const(-8n, __th_54);
  const __th_56 = xaObjWasmOp(113n, __th_55);
  const __th_57 = xaObjWasmOp(106n, __th_56);
  const __th_58 = xaObjWasmMem(40n, 2n, 0n, __th_57);
  const __th_59 = xaObjWasmOp(173n, __th_58);
  const __th_60 = xaObjWasmI64Const(5n, __th_59);
  const __th_61 = xaObjWasmOp(132n, __th_60);
  const __th_62 = xaObjWasmElse(__th_61);
  const __th_63 = xaObjWasmLocalGet(7n, __th_62);
  const __th_64 = xaObjWasmOp(172n, __th_63);
  const __th_65 = xaObjWasmEnd(__th_64);
  const __th_66 = xaObjWasmEnd(__th_65);
  const __th_67 = xaObjWasmEnd(__th_66);
  const __th_68 = xaObjWasmEnd(__th_67);
  return xaObjWasmMem(55n, 3n, dstOff, __th_68);
}

/** Wasm32 stub body of `rt_wasm_qs_unpack(cells_p, xqp_p, ncells, src_p, roots_p, nroots)` (zero GC/allocs). */
export function xaBeWasmQsUnpackBody(): unknown {
  const a0 = (() => {
    const __th_1 = null;
    const __th_2 = xaObjWasmLocalGet(0n, __th_1);
    const __th_3 = xaObjWasmLocalSet(6n, __th_2);
    const __th_4 = xaObjWasmLocalGet(2n, __th_3);
    const __th_5 = xaObjWasmLocalSet(9n, __th_4);
    const __th_6 = xaObjWasmBlock(64n, __th_5);
    const __th_7 = xaObjWasmLoop(64n, __th_6);
    const __th_8 = xaObjWasmLocalGet(9n, __th_7);
    const __th_9 = xaObjWasmOp(69n, __th_8);
    const __th_10 = xaObjWasmBrIf(1n, __th_9);
    const __th_11 = xaObjWasmLocalGet(6n, __th_10);
    const __th_12 = xaObjWasmI64Const(6152n, __th_11);
    return xaObjWasmMem(55n, 3n, 0n, __th_12);
  })();
  const a1 = xaBeWasmQsUnpackField(4n, 16n, xaBeWasmQsUnpackField(0n, 8n, a0));
  const a2 = (() => {
    const __th_1 = a1;
    const __th_2 = xaObjWasmLocalGet(1n, __th_1);
    const __th_3 = xaObjWasmI32Const(8n, __th_2);
    const __th_4 = xaObjWasmOp(106n, __th_3);
    const __th_5 = xaObjWasmLocalSet(1n, __th_4);
    const __th_6 = xaObjWasmLocalGet(6n, __th_5);
    const __th_7 = xaObjWasmI32Const(24n, __th_6);
    const __th_8 = xaObjWasmOp(106n, __th_7);
    const __th_9 = xaObjWasmLocalSet(6n, __th_8);
    const __th_10 = xaObjWasmLocalGet(9n, __th_9);
    const __th_11 = xaObjWasmI32Const(1n, __th_10);
    const __th_12 = xaObjWasmOp(107n, __th_11);
    const __th_13 = xaObjWasmLocalSet(9n, __th_12);
    const __th_14 = xaObjWasmBr(0n, __th_13);
    const __th_15 = xaObjWasmEnd(__th_14);
    const __th_16 = xaObjWasmEnd(__th_15);
    const __th_17 = xaObjWasmLocalGet(5n, __th_16);
    const __th_18 = xaObjWasmLocalSet(9n, __th_17);
    const __th_19 = xaObjWasmBlock(64n, __th_18);
    const __th_20 = xaObjWasmLoop(64n, __th_19);
    const __th_21 = xaObjWasmLocalGet(9n, __th_20);
    const __th_22 = xaObjWasmOp(69n, __th_21);
    const __th_23 = xaObjWasmBrIf(1n, __th_22);
    const __th_24 = xaObjWasmLocalGet(4n, __th_23);
    const __th_25 = xaObjWasmMem(40n, 2n, 8n, __th_24);
    const __th_26 = xaObjWasmLocalGet(0n, __th_25);
    const __th_27 = xaObjWasmLocalGet(4n, __th_26);
    const __th_28 = xaObjWasmMem(40n, 2n, 0n, __th_27);
    const __th_29 = xaObjWasmOp(106n, __th_28);
    const __th_30 = xaObjWasmOp(173n, __th_29);
    const __th_31 = xaObjWasmMem(55n, 3n, 0n, __th_30);
    const __th_32 = xaObjWasmLocalGet(4n, __th_31);
    const __th_33 = xaObjWasmI32Const(16n, __th_32);
    const __th_34 = xaObjWasmOp(106n, __th_33);
    const __th_35 = xaObjWasmLocalSet(4n, __th_34);
    const __th_36 = xaObjWasmLocalGet(9n, __th_35);
    const __th_37 = xaObjWasmI32Const(1n, __th_36);
    const __th_38 = xaObjWasmOp(107n, __th_37);
    const __th_39 = xaObjWasmLocalSet(9n, __th_38);
    const __th_40 = xaObjWasmBr(0n, __th_39);
    const __th_41 = xaObjWasmEnd(__th_40);
    return xaObjWasmEnd(__th_41);
  })();
  return [[127n, 127n, 127n, 127n], a2];
}

/** Intern string `s` into `.debug_str` state `(list tbl parts-rev pos)`, returning `(cons off st2)`. */
// local
function xaBeWasmDwStr(s: unknown, st: unknown): unknown {
  const hit = ((nth(0n, st)).get(s) ?? null);
  if ((!(hit === null))) {
    return cons(hit, st);
  } else {
    const pos = nth(2n, st);
    const cs = xaDwCstr(s);
    const st1 = [mapPut(nth(0n, st), s, pos), cons(cs, nth(1n, st)), al_wrap((pos + al_len(cs)))];
    return cons(pos, st1);
  }
}

/** Map surviving pre-shake user function indices `[i, end)` through `remap` into a post-shake membership set. */
// local
function xaBeWasmDwUserSet(i: unknown, end: unknown, remap: unknown, m: unknown): unknown {
  if ((i >= end)) {
    return m;
  } else {
    const ni = (remap.get(i) ?? null);
    return xaBeWasmDwUserSet(al_wrap((i + 1n)), end, remap, ((ni === null) ? m : mapPut(m, ni, true)));
  }
}

/** Look up `(file . line)` for Wasm debug function name `nm` in source scan `lmap`, returning `nil` if unresolved. */
// local
function xaBeWasmDwFl(nm: unknown, lmap: unknown): unknown {
  const k = xaDwLineKey(nm);
  const h = (lmap.get(nm) ?? null);
  if ((h === null)) {
    return (lmap.get(k) ?? null);
  } else {
    return h;
  }
}

/** Build DWARF subprogram records `(list name file line low-pc size stmts)` strictly for resolved user functions. */
// local
function xaBeWasmDwSubs(spans: unknown, names: unknown, drows: unknown, userSet: unknown, lmap: unknown, idx: unknown, acc: unknown): unknown {
  if ((spans === null)) {
    return reverse(acc);
  } else {
    const sp = head(spans);
    const low = head(sp);
    const sz = tail(sp);
    const nm = (pairp(names) ? head(names) : null);
    const stmts = (pairp(drows) ? head(drows) : null);
    const fl = (
      ((!((userSet.get(idx) ?? null) === null)) && stringp(nm) && (sz > 0n))
        ? xaBeWasmDwFl(nm, lmap)
        : null
    );
    return xaBeWasmDwSubs(tail(spans), (pairp(names) ? tail(names) : null), (pairp(drows) ? tail(drows) : null), userSet, lmap, al_wrap((idx + 1n)), ((fl === null) ? acc : cons([nm, head(fl), tail(fl), low, sz, stmts], acc)));
  }
}

/** Compute `(cons min-low max-end)` across subprogram records `subs`. */
// local
function xaBeWasmDwBounds(subs: unknown, lo: unknown, hi: unknown): unknown {
  if ((subs === null)) {
    return cons(lo, hi);
  } else {
    const s = head(subs);
    const a = nth(3n, s);
    const b = al_wrap((a + nth(4n, s)));
    return xaBeWasmDwBounds(tail(subs), ((a < lo) ? a : lo), ((b > hi) ? b : hi));
  }
}

/** Standard DWARF v4 `.debug_abbrev` for WebAssembly (`DW_TAG_compile_unit` + `DW_TAG_subprogram`, 32-bit PCs). */
// local
function xaBeWasmDwAbbrev(): unknown {
  return xaDwJoin(
    [
      xaDwU8(1n),
      xaDwU8(17n),
      xaDwU8(1n),
      xaDwU8(37n),
      xaDwU8(14n),
      xaDwU8(19n),
      xaDwU8(5n),
      xaDwU8(3n),
      xaDwU8(14n),
      xaDwU8(27n),
      xaDwU8(14n),
      xaDwU8(16n),
      xaDwU8(23n),
      xaDwU8(17n),
      xaDwU8(1n),
      xaDwU8(18n),
      xaDwU8(6n),
      xaDwU8(0n),
      xaDwU8(0n),
      xaDwU8(2n),
      xaDwU8(46n),
      xaDwU8(0n),
      xaDwU8(3n),
      xaDwU8(14n),
      xaDwU8(58n),
      xaDwU8(6n),
      xaDwU8(59n),
      xaDwU8(6n),
      xaDwU8(17n),
      xaDwU8(1n),
      xaDwU8(18n),
      xaDwU8(6n),
      xaDwU8(0n),
      xaDwU8(0n),
      xaDwU8(0n)
    ]
  );
}

/** Encode all `DW_TAG_subprogram` DIEs into reversed byte-string chunks, updating `.debug_str` state `st`. */
// local
function xaBeWasmDwSubDies(subs: unknown, st: unknown, acc: unknown): unknown {
  if ((subs === null)) {
    return cons(reverse(acc), st);
  } else {
    const s = head(subs);
    const sr = xaBeWasmDwStr(nth(0n, s), st);
    const die = xaDwJoin(
      [
        xaDwU8(2n),
        xaDwU32(head(sr)),
        xaDwU32(nth(1n, s)),
        xaDwU32(nth(2n, s)),
        xaDwU32(nth(3n, s)),
        xaDwU32(nth(4n, s))
      ]
    );
    return xaBeWasmDwSubDies(tail(subs), tail(sr), cons(die, acc));
  }
}

/** Emit statement-level line-program opcodes for one subprogram's exact `(rel-off . src)` list. */
// local
function xaBeWasmDwLineStmts(stmts: unknown, sz: unknown, curRel: unknown, curFile: unknown, curLine: unknown, acc: unknown): unknown {
  if ((stmts === null)) {
    return cons(curRel, acc);
  } else {
    const r = head(stmts);
    const ro = head(r);
    const src = tail(r);
    const f = xaDwsSrcFile(src);
    const l = xaDwsSrcLine(src);
    if (((ro <= curRel) || (ro >= sz) || (f <= 0n) || (l <= 0n) || ((f === curFile) && (l === curLine)))) {
      return xaBeWasmDwLineStmts(tail(stmts), sz, curRel, curFile, curLine, acc);
    } else {
      const a1 = ((f === curFile) ? acc : cons(xaDwUleb(f), cons(xaDwU8(4n), acc)));
      const a2 = ((l === curLine) ? a1 : cons(xaDwSleb(al_wrap((l - curLine))), cons(xaDwU8(3n), a1)));
      const a3 = cons(xaDwU8(1n), cons(xaDwUleb(al_wrap((ro - curRel))), cons(xaDwU8(2n), a2)));
      return xaBeWasmDwLineStmts(tail(stmts), sz, ro, f, l, a3);
    }
  }
}

/** Emit `.debug_line` sequences for all subprograms `subs` (`addr_size = 4`, Code-section-relative PCs). */
// local
function xaBeWasmDwLineSeqs(subs: unknown, acc: unknown): unknown {
  if ((subs === null)) {
    return xaDwJoin(reverse(acc));
  } else {
    const s = head(subs);
    const f = nth(1n, s);
    const l = nth(2n, s);
    const low = nth(3n, s);
    const sz = nth(4n, s);
    const stmts = nth(5n, s);
    const a0 = cons(
      xaDwU8(1n),
      cons(
        xaDwSleb(al_wrap((l - 1n))),
        cons(
          xaDwU8(3n),
          cons(
            xaDwUleb(f),
            cons(xaDwU8(4n), cons(xaDwU32(low), cons(xaDwU8(2n), cons(xaDwU8(5n), cons(xaDwU8(0n), acc)))))
          )
        )
      )
    );
    const sr = xaBeWasmDwLineStmts(stmts, sz, 0n, f, l, a0);
    const a1 = cons(
      xaDwU8(1n),
      cons(
        xaDwU8(1n),
        cons(xaDwU8(0n), cons(xaDwUleb(al_wrap((sz - head(sr)))), cons(xaDwU8(2n), tail(sr))))
      )
    );
    return xaBeWasmDwLineSeqs(tail(subs), a1);
  }
}

/** Build DWARF v4 `.debug_line` payload for `subs` and source file list `usrcs`. */
// local
function xaBeWasmDwLine(subs: unknown, usrcs: unknown): unknown {
  const files = ((usrcs === null) ? ["<alien>"] : usrcs);
  const pro = xaDwJoin(
    [
      xaDwU8(1n),
      xaDwU8(1n),
      xaDwU8(1n),
      xaDwU8(251n),
      xaDwU8(14n),
      xaDwU8(13n),
      xaDwU8(0n),
      xaDwU8(1n),
      xaDwU8(1n),
      xaDwU8(1n),
      xaDwU8(1n),
      xaDwU8(0n),
      xaDwU8(0n),
      xaDwU8(0n),
      xaDwU8(1n),
      xaDwU8(0n),
      xaDwU8(0n),
      xaDwU8(1n),
      xaDwU8(0n),
      xaDwLineFiles(files, null)
    ]
  );
  const prog = xaBeWasmDwLineSeqs(subs, null);
  const ulen = al_wrap((al_wrap((6n + al_len(pro))) + al_len(prog)));
  return xaDwJoin([xaDwU32(ulen), xaDwU16(4n), xaDwU32(al_len(pro)), pro, prog]);
}

/**
 * Build WebAssembly DWARF v4 custom sections (`.debug_abbrev`, `.debug_info`, `.debug_line`, `.debug_str`)
 * when `-g` (`dbg`) is active; returns `nil` (zero bytes) when `dbg` is `nil`.
 */
/** @caps (!fs-ro !try) */
export function xaBeWasmDwarfCustoms(funcs: unknown, allNames: unknown, dbgRows: unknown, nimp: unknown, uStart: unknown, uEnd: unknown, remap: unknown, dbg: unknown): unknown {
  if ((dbg === null)) {
    return null;
  } else {
    const disp = xaDwDisplay(dbg);
    const cdir = al_at(disp, 0n);
    const usrcs = al_at(disp, 1n);
    const scan = xaDwScanSources(nth(1n, dbg));
    const lmap = al_at(scan, 0n);
    const spans = xaObjWasmCodeSpans(funcs);
    const kept = xaBeWasmKeepNames(allNames, 0n, remap, null);
    const fnames = xaBeWasmDropN(kept, nimp);
    const uset = xaBeWasmDwUserSet(uStart, uEnd, remap, new Map());
    const subs = xaBeWasmDwSubs(spans, fnames, dbgRows, uset, lmap, nimp, null);
    const bnds = ((subs === null) ? cons(0n, 0n) : xaBeWasmDwBounds(subs, nth(3n, head(subs)), 0n));
    const cuLo = head(bnds);
    const cuSz = al_wrap((tail(bnds) - cuLo));
    const st0 = [mapPut(new Map(), "", 0n), [xaDwU8(0n)], 1n];
    const p0 = xaBeWasmDwStr(xaDwProducer(), st0);
    const p1 = xaBeWasmDwStr((pairp(usrcs) ? head(usrcs) : "<alien>"), tail(p0));
    const p2 = xaBeWasmDwStr(cdir, tail(p1));
    const sd = xaBeWasmDwSubDies(subs, tail(p2), null);
    const cuDie = xaDwJoin(
      [
        xaDwU8(1n),
        xaDwU32(head(p0)),
        xaDwU16(xaDwLang()),
        xaDwU32(head(p1)),
        xaDwU32(head(p2)),
        xaDwU32(0n),
        xaDwU32(cuLo),
        xaDwU32(cuSz)
      ]
    );
    const body = xaDwJoin(cons(cuDie, xaAppendFast(head(sd), [xaDwU8(0n)])));
    const info = xaDwJoin([xaDwU32(al_wrap((7n + al_len(body)))), xaDwU16(4n), xaDwU32(0n), xaDwU8(4n), body]);
    const abbrev = xaBeWasmDwAbbrev();
    const line = xaBeWasmDwLine(subs, usrcs);
    const dstr = xaDwJoin(reverse(nth(1n, tail(sd))));
    return [[".debug_abbrev", abbrev], [".debug_info", info], [".debug_line", line], [".debug_str", dstr]];
  }
}

/** AIR fixture testing indexed `mchk-skip` firing on same-width RMW and NOT firing on mixed-width accesses. */
// local
function xaBeWasmP4MchkFixture(): unknown {
  return [
    sym("air-module"),
    sym("wasmp4mchk"),
    [
      sym("func"),
      sym("rmw_same"),
      [[sym("p"), sym("ptr")], [sym("i"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), [sym("effects"), sym("read"), sym("write"), sym("trap")], [sym("caps")]],
      [
        sym("block"),
        sym("entry"),
        [[sym("p"), sym("ptr")], [sym("i"), sym("i64")]],
        [
          sym("="),
          [sym("x"), sym("i64")],
          [sym("l.loadx"), [sym("type"), sym("i64")], sym("p"), sym("i"), [sym("i"), 8n], [sym("i"), 16n]]
        ],
        [sym("="), [sym("y"), sym("i64")], [sym("l.add"), sym("x"), [sym("i"), 1n]]],
        [
          sym("l.storex"),
          [sym("type"), sym("i64")],
          sym("p"),
          sym("i"),
          [sym("i"), 8n],
          [sym("i"), 16n],
          sym("y")
        ],
        [sym("ret"), sym("y")]
      ]
    ],
    [
      sym("func"),
      sym("rmw_diff"),
      [[sym("p"), sym("ptr")], [sym("i"), sym("i64")], [sym("j"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), [sym("effects"), sym("read"), sym("write"), sym("trap")], [sym("caps")]],
      [
        sym("block"),
        sym("entry"),
        [[sym("p"), sym("ptr")], [sym("i"), sym("i64")], [sym("j"), sym("i64")]],
        [
          sym("="),
          [sym("x"), sym("i64")],
          [sym("l.loadx"), [sym("type"), sym("i64")], sym("p"), sym("i"), [sym("i"), 8n], [sym("i"), 16n]]
        ],
        [sym("="), [sym("y"), sym("i64")], [sym("l.add"), sym("x"), [sym("i"), 1n]]],
        [
          sym("l.storex"),
          [sym("type"), sym("i64")],
          sym("p"),
          sym("j"),
          [sym("i"), 8n],
          [sym("i"), 16n],
          sym("y")
        ],
        [sym("ret"), sym("y")]
      ]
    ],
    [
      sym("func"),
      sym("mix_idx"),
      [[sym("p"), sym("ptr")], [sym("i"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), [sym("effects"), sym("read"), sym("write"), sym("trap")], [sym("caps")]],
      [
        sym("block"),
        sym("entry"),
        [[sym("p"), sym("ptr")], [sym("i"), sym("i64")]],
        [
          sym("="),
          [sym("b"), sym("i8")],
          [sym("l.loadx"), [sym("type"), sym("i8")], sym("p"), sym("i"), [sym("i"), 1n], [sym("i"), 16n]]
        ],
        [sym("="), [sym("x"), sym("i64")], [sym("l.zext"), [sym("type"), sym("i64")], sym("b")]],
        [
          sym("l.storex"),
          [sym("type"), sym("i64")],
          sym("p"),
          sym("i"),
          [sym("i"), 1n],
          [sym("i"), 16n],
          sym("x")
        ],
        [sym("ret"), sym("x")]
      ]
    ],
    [
      sym("func"),
      sym("mix_fix"),
      [[sym("p"), sym("ptr")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), [sym("effects"), sym("read"), sym("write"), sym("trap")], [sym("caps")]],
      [
        sym("block"),
        sym("entry"),
        [[sym("p"), sym("ptr")]],
        [
          sym("="),
          [sym("b"), sym("i8")],
          [sym("l.load"), [sym("type"), sym("i8")], sym("p"), [sym("i"), 16n]]
        ],
        [sym("="), [sym("x"), sym("i64")], [sym("l.zext"), [sym("type"), sym("i64")], sym("b")]],
        [sym("l.store"), [sym("type"), sym("i64")], sym("p"), [sym("i"), 16n], sym("x")],
        [sym("ret"), sym("x")]
      ]
    ]
  ];
}

/** Count `mchk-skip` entries for AIR function `fn`. */
// local
function xaBeWasmP4SkipCnt(fn: unknown): unknown {
  const mc = mapPut(new Map(), "nogc", new Map());
  const fx_2 = xaBeWasmMkFx(fn, null, null, null, mc);
  const sk = (fx_2.get("mchk-skip") ?? null);
  if ((sk === null)) {
    return 0n;
  } else {
    return al_len(sk);
  }
}

/** Unit self-test for `xa-be-wasm-peep-opt` (`prev-bool` soundness) and `xa-be-wasm-dedup-loop` (strict immutable allowlist). */
// local
function xaBeWasmP6PeepDedupSelftest(): unknown {
  const p1 = xaBeWasmPeepOpt([32n, 69n, 65n, 0n, 114n, 69n, 69n, 11n], 70n);
  const p2 = xaBeWasmPeepOpt([65n, 69n, 65n, 0n, 26n, 69n, 69n, 11n], 1n);
  const p3 = xaBeWasmPeepOpt([32n, 0n, 40n, 2n, 80n, 65n, 0n, 106n, 69n, 69n, 11n], 1n);
  const p4 = xaBeWasmPeepOpt([32n, 0n, 32n, 1n, 72n, [sym("tbr")], 69n, 69n, 11n], 2n);
  const p5 = xaBeWasmPeepOpt([32n, 0n, 65n, 0n, 70n, 69n, 69n, 11n], 1n);
  const p6 = xaBeWasmPeepOpt([32n, 0n, 65n, 0n, 70n, [sym("dbg"), 42n], 69n, 69n, 11n], 1n);
  const dd = xaBeWasmDedupLoop(
    [
      [50n],
      [0n, "rt_d_aead_hw_flags"],
      [46n, 0n],
      [50n],
      [0n, "rt_d_sha512_hw_flags"],
      [46n, 0n],
      [50n],
      [0n, "rt_d_sslot_hdr"],
      [46n, 0n],
      [50n],
      [0n, "rt_d_sym_t_obj"],
      [46n, 0n],
      [50n],
      [0n, "xbw_dr_0"],
      [46n, 0n],
      [50n],
      [0n, "xbw_dr_1"],
      [46n, 0n],
      [50n],
      [0n, "xstr_1"],
      [46n, 42n],
      [50n],
      [0n, "xstr_2"],
      [46n, 42n],
      [50n],
      [0n, "xbw_df64_0"],
      [46n, 123n],
      [50n],
      [0n, "xbw_df64_1"],
      [46n, 123n]
    ],
    0n,
    new Map(),
    new Map(),
    null
  );
  const al = tail(dd);
  if ((!(al_equal(p1, [32n, 69n, 69n, 69n, 11n])))) {
    throw new Error(("p6 peep M1 local.get 69 failed: " + formatSexp(p1)));
  } else if ((!(al_equal(p2, [65n, 69n, 69n, 69n, 11n])))) {
    throw new Error(("p6 peep M1 i32.const -59 failed: " + formatSexp(p2)));
  } else if ((!(al_equal(p3, [32n, 0n, 40n, 2n, 80n, 69n, 69n, 11n])))) {
    throw new Error(("p6 peep M1 i32.load off=80 failed: " + formatSexp(p3)));
  } else if ((!(al_equal(p4, [32n, 0n, 32n, 1n, 72n, [sym("tbr")], 69n, 69n, 11n])))) {
    throw new Error(("p6 peep M1 tbr failed: " + formatSexp(p4)));
  } else if ((!(al_equal(p5, [32n, 0n, 69n, 11n])))) {
    throw new Error(("p6 peep M1 genuine i32.eq fold failed: " + formatSexp(p5)));
  } else if ((!(al_equal(p6, [32n, 0n, 69n, [sym("dbg"), 42n], 11n])))) {
    throw new Error(("p6 peep M1 dbg fold failed: " + formatSexp(p6)));
  } else if (((!((al.get("rt_d_sha512_hw_flags") ?? null) === null)) ||
    (!((al.get("rt_d_sslot_hdr") ?? null) === null)) ||
    (!((al.get("rt_d_sym_t_obj") ?? null) === null)) ||
    (!((al.get("xbw_dr_1") ?? null) === null)))) {
    throw new Error(("p6 dedup M2 collapsed mutable data: " + formatSexp(al)));
  } else if ((!(al_equal((al.get("xstr_2") ?? null), "xstr_1") &&
    al_equal((al.get("xbw_df64_1") ?? null), "xbw_df64_0")))) {
    throw new Error(("p6 dedup M2 missed immutable dedup: " + formatSexp(al)));
  } else if ((!al_truthy(xaBeWasmWave2Selftest()))) {
    throw new Error("wasm wave2 selftest failed");
  } else {
    return true;
  }
}

/**
 * CLI self-test (`alien-compiler --call xa-be-wasm-p4-selftest-cli`) verifying indexed check skip, mixed-width guard,
 * compile-time shadow-stack capacity fail-closed check, peephole `prev-bool` soundness, and strict immutable dedup.
 */
/** @caps (!io !try) */
export function xaBeWasmP4SelftestCli(): unknown {
  const parsed = xaAirParseMod(xaBeWasmP4MchkFixture());
  const m = (al_truthy(xaAirErrP(parsed)) ? (() => { throw new Error(tail(parsed)); })() : tail(parsed));
  const chk = xaAirVerifyModOpts(m, true);
  const fs = (
    al_truthy(head(chk))
      ? xaAirModFuncs(m)
      : (() => { throw new Error(xaAirDrvJoinErrs(nth(1n, chk), "")); })()
  );
  const cSame = xaBeWasmP4SkipCnt(nth(0n, fs));
  const cDiff = xaBeWasmP4SkipCnt(nth(1n, fs));
  const cMixi = xaBeWasmP4SkipCnt(nth(2n, fs));
  const cMixf = xaBeWasmP4SkipCnt(nth(3n, fs));
  const mcCmp = mapPut(new Map(), "wo", mapPut(new Map(), "compact", true));
  const mcDef = mapPut(new Map(), "wo", new Map());
  const _1 = (
    ((cSame === 1n) && (cDiff === 0n) && (cMixi === 0n) && (cMixf === 0n))
      ? true
      : (() => { throw new Error(("p4 mchk-skip mismatch: " + formatSexp([cSame, cDiff, cMixi, cMixf]))); })()
  );
  const _2 = xaBeWasmQCheckCap(16n, mcCmp);
  const _3 = xaBeWasmQCheckCap(20000n, mcDef);
  const _4 = xaBeWasmP6PeepDedupSelftest();
  const rCmp = xaTry(
    (() => {
      return xaBeWasmQCheckCap(20000n, mcCmp);
    })
  );
  const rDef = xaTry(
    (() => {
      return xaBeWasmQCheckCap(150000n, mcDef);
    })
  );
  if ((al_eq(al_at(rCmp, 0n), sym("err")) && al_eq(al_at(rDef, 0n), sym("err")))) {
    print("[PASS] wasm p4 mchk-skip + mixed-width + shadow-cap + p6 peep/dedup self-test");
    return 0n;
  } else {
    throw new Error(("p4 shadow-cap guard did not fail closed: " + formatSexp([rCmp, rDef])));
  }
}

/** Scan NUL-separated `/proc/self/environ` buffer `buf` for `key` (including `=`) and return its value or nil. */
// local
function xaBeWasmEnvFind(buf: unknown, pos: unknown, n: unknown, key: unknown, klen: unknown): unknown {
  if ((pos >= n)) {
    return null;
  } else {
    const z = stringFind(buf, bytesByte(0n), pos);
    const end = ((z < 0n) ? n : z);
    if (((al_wrap((end - pos)) >= klen) && al_truthy(stringEqAt(buf, pos, key)))) {
      return al_sub(buf, al_wrap((pos + klen)), end);
    } else {
      return xaBeWasmEnvFind(buf, al_wrap((end + 1n)), n, key, klen);
    }
  }
}

/** Overflow-safe decimal integer parser returning -1 on empty/non-digit, saturating above 64 to 65. */
// local
function xaBeWasmParseU64Pos(s: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    if ((n === 0n)) {
      return -1n;
    } else {
      return acc;
    }
  } else {
    const c = al_at(s, i);
    if (((c >= 48n) && (c <= 57n))) {
      const nxt = ((acc > 64n) ? 65n : al_wrap((al_wrap((acc * 10n)) + al_wrap((c - 48n)))));
      return xaBeWasmParseU64Pos(s, al_wrap((i + 1n)), n, nxt);
    } else {
      return -1n;
    }
  }
}

/** Strip trailing ASCII whitespace/CR/LF bytes from string `s`. */
// local
function xaBeWasmTrimWs(s: unknown): unknown {
  const n = al_len(s);
  if (((n > 0n) &&
    al_truthy((() => {
      const c = al_at(s, al_wrap((n - 1n)));
      return (
        al_bool((c === 10n)) ||
        (al_bool((c === 13n)) || (al_bool((c === 32n)) || al_bool((c === 9n))))
      );
    })()))) {
    return xaBeWasmTrimWs(al_sub(s, 0n, al_wrap((n - 1n))));
  } else {
    return s;
  }
}

/** Detect host CPU count on Darwin via `sysctl -n hw.ncpu` when `/proc/cpuinfo` is absent (0 on Linux/failure). */
/** @caps (!fs-ro !exec !try) */
export function xaBeWasmDetectDarwinCpus(): unknown {
  const ci = xaTry(
    (() => {
      return readFile("/proc/cpuinfo");
    })
  );
  if ((al_eq(al_at(ci, 0n), sym("ok")) && stringp(al_at(ci, 1n)))) {
    return 0n;
  } else {
    const sr = xaTry(
      (() => {
        return sysExec(["/usr/sbin/sysctl", "-n", "hw.ncpu"], "");
      })
    );
    if ((!(al_eq(al_at(sr, 0n), sym("ok")) && (al_at(al_at(sr, 1n), 0n) === 0n)))) {
      return 0n;
    } else {
      const s = xaBeWasmTrimWs(al_at(al_at(sr, 1n), 1n));
      const n = xaBeWasmParseU64Pos(s, 0n, al_len(s), 0n);
      if ((n < 1n)) {
        return 0n;
      } else if ((n > 16n)) {
        return 16n;
      } else {
        return n;
      }
    }
  }
}

/** Read `ALIEN_PAR_WORKERS` (via `/proc/self/environ` on Linux or `/bin/sh` when procfs is absent) with Darwin `sysctl` fallback. */
/** @caps (!fs-ro !exec !try) */
export function xaBeWasmReadParWorkers(): unknown {
  const pr = xaTry(
    (() => {
      return readFile("/proc/self/environ");
    })
  );
  const v = (
    (al_eq(al_at(pr, 0n), sym("ok")) && stringp(al_at(pr, 1n)))
      ? xaBeWasmEnvFind(al_at(pr, 1n), 0n, al_len(al_at(pr, 1n)), "ALIEN_PAR_WORKERS=", 18n)
      : (() => {
        const sr = xaTry(
          (() => {
            return sysExec(["/bin/sh", "-c", "printf '%s' \"$ALIEN_PAR_WORKERS\""], "");
          })
        );
        if ((al_eq(al_at(sr, 0n), sym("ok")) && (al_at(al_at(sr, 1n), 0n) === 0n))) {
          return al_at(al_at(sr, 1n), 1n);
        } else {
          return null;
        }
      })()
  );
  const n = (((v === null) || (al_len(v) === 0n)) ? 0n : xaBeWasmParseU64Pos(v, 0n, al_len(v), 0n));
  if ((n > 64n)) {
    return 64n;
  } else if ((n >= 1n)) {
    return n;
  } else {
    return xaBeWasmDetectDarwinCpus();
  }
}

/** Choose parallel worker count for `n` Wasm32 work items honoring `par-workers` in `mc`. */
// local
function xaBeWasmChooseWorkers(n: unknown, mc: unknown): unknown {
  const w = (mc.get("par-workers") ?? null);
  if ((numberp(w) && (w === 1n))) {
    return 1n;
  } else if ((numberp(w) && (w >= 2n))) {
    if ((w < n)) {
      return w;
    } else {
      return n;
    }
  } else {
    return xaAirChooseNchunks(n, null);
  }
}

/** Pre-intern one AIR operand into `mc` so parallel workers share read-only constant tables. */
// local
function xaBeWasmPreinternOp(op: unknown, boxed: unknown, dm: unknown, rtP: unknown, mc: unknown): unknown {
  const tag = xaAirVOpTag(op);
  const a1 = xaAirVOpArg1(op);
  if ((al_eq(tag, sym("imm-i")) && al_truthy(boxed) && (!al_truthy(xaBeA64FixnumFits(a1))))) {
    return tail(xaBeWasmIntVal(a1, mc, null));
  } else if ((al_eq(tag, sym("imm-f")) && al_truthy(boxed))) {
    return tail(xaBeWasmStaticF64Box(xaBeWasmFbits(a1), mc, null));
  } else if (al_eq(tag, sym("imm-sym"))) {
    return tail(xaBeWasmSymConst(al_str(a1), mc, null));
  } else if (al_eq(tag, sym("imm-str"))) {
    return tail(xaBeWasmStrConst(a1, mc, null));
  } else if (al_eq(tag, sym("imm-data"))) {
    const entry = ((dm === null) ? null : (dm.get(a1) ?? null));
    if ((entry === null)) {
      return mc;
    } else {
      const k = nth(0n, entry);
      if ((al_equal(k, "u8-vec") || al_equal(k, "i32-vec") || al_equal(k, "i64-vec"))) {
        return mc;
      } else {
        return tail(xaBeWasmDataConst(a1, boxed, mapPut(mapPut(new Map(), "dm", dm), "rt-p", rtP), mc, null));
      }
    }
  } else {
    return mc;
  }
}

/** Pre-intern a list of AIR operands into `mc`. */
// local
function xaBeWasmPreinternOps(ops: unknown, boxed: unknown, dm: unknown, rtP: unknown, mc: unknown): unknown {
  if ((ops === null)) {
    return mc;
  } else {
    return xaBeWasmPreinternOps(tail(ops), boxed, dm, rtP, xaBeWasmPreinternOp(head(ops), boxed, dm, rtP, mc));
  }
}

/** Pre-intern constant operands of block instructions `i..n-1` into `mc`. */
// local
function xaBeWasmPreinternInsts(insts: unknown, i: unknown, n: unknown, dm: unknown, rtP: unknown, mc: unknown): unknown {
  if ((i >= n)) {
    return mc;
  } else {
    const ins = xaAirVInstAt(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const boxed = (al_equal(op, "h.const") || al_equal(op, "h.box"));
    return xaBeWasmPreinternInsts(insts, al_wrap((i + 1n)), n, dm, rtP, xaBeWasmPreinternOps(xaAirInstArgs(ins), boxed, dm, rtP, mc));
  }
}

/** Pre-intern constant operands across blocks `bi..nb-1` of one function into `mc`. */
// local
function xaBeWasmPreinternBlks(blks: unknown, bi: unknown, nb: unknown, dm: unknown, rtP: unknown, mc: unknown): unknown {
  if ((bi >= nb)) {
    return mc;
  } else {
    const b = xaAirVBlkAt(blks, bi);
    const insts = xaAirBlkInsts(b);
    const mc1 = xaBeWasmPreinternInsts(insts, 0n, xaAirVNinsts(insts), dm, rtP, mc);
    const tm = xaAirBlkTerm(b);
    const mc2 = ((tm === null) ? mc1 : xaBeWasmPreinternOps(xaAirTermArgs(tm), null, dm, rtP, mc1));
    return xaBeWasmPreinternBlks(blks, al_wrap((bi + 1n)), nb, dm, rtP, mc2);
  }
}

/** Deterministically pre-intern constant operands across `fns` in module order before parallel lowering. */
// local
function xaBeWasmPreinternFns(fns: unknown, dm: unknown, rtP: unknown, mc: unknown): unknown {
  if ((fns === null)) {
    return mc;
  } else {
    const blks = xaAirFnBlocks(head(fns));
    return xaBeWasmPreinternFns(tail(fns), dm, rtP, xaBeWasmPreinternBlks(blks, 0n, xaAirVNblks(blks), dm, rtP, mc));
  }
}

/** Worker inner loop compiling one LPT bucket of `(idx . fn)` pairs against read-only `mc`. */
// local
function xaBeWasmParCompileLoop(items: unknown, dm: unknown, flm: unknown, rtP: unknown, mc: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return reverse(acc);
  } else {
    const it = head(items);
    const r = xaBeWasmCompileFn(tail(it), dm, flm, rtP, mc);
    return xaBeWasmParCompileLoop(tail(items), dm, flm, rtP, mc, cons(cons(head(it), (al_eq(tail(r), mc) ? head(r) : null)), acc));
  }
}

/** `pmap-vec` worker compiling one LPT chunk of AIR functions into Wasm records. */
export function xaBeWasmParCompileChunk(task: unknown): unknown {
  const sh = tail(task);
  return xaBeWasmParCompileLoop(head(task), nth(0n, sh), nth(1n, sh), nth(2n, sh), nth(3n, sh), null);
}

/** Collect non-empty index-sorted chunk result lists from a `pmap-vec` output vector. */
// local
function xaBeWasmParCollectRuns(resVec: unknown, i: unknown, n: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return reverse(acc);
  } else {
    const ps = al_vec_ref(resVec, i);
    return xaBeWasmParCollectRuns(resVec, al_wrap((i + 1n)), n, ((ps === null) ? acc : cons(ps, acc)));
  }
}

/** Reassemble compiled records in `0..n-1` order, recompiling any rare `mc`-mutating function sequentially. */
// local
function xaBeWasmParMergeCompile(pairs: unknown, fnsVec: unknown, dm: unknown, flm: unknown, rtP: unknown, mc: unknown, acc: unknown): unknown {
  if ((pairs === null)) {
    return cons(acc, mc);
  } else {
    const p = head(pairs);
    const rec = tail(p);
    if ((!(rec === null))) {
      return xaBeWasmParMergeCompile(tail(pairs), fnsVec, dm, flm, rtP, mc, cons(rec, acc));
    } else {
      const r = xaBeWasmCompileFn(al_vec_ref(fnsVec, head(p)), dm, flm, rtP, mc);
      return xaBeWasmParMergeCompile(tail(pairs), fnsVec, dm, flm, rtP, tail(r), cons(head(r), acc));
    }
  }
}

/** Compile AIR functions to Wasm records using deterministic LPT `pmap-vec` waves when large enough. */
export function xaBeWasmCompileFnsPar(fns: unknown, dm: unknown, flm: unknown, rtP: unknown, mc: unknown): unknown {
  if ((fns === null)) {
    return cons(null, mc);
  } else {
    const tg = xaAirOptParTagAll(fns, 0n, null, 0n);
    const n = nth(1n, tg);
    const tw = nth(2n, tg);
    if (((n < 16n) || (tw < 160n))) {
      return xaBeWasmCompileFns(fns, dm, flm, rtP, mc, null);
    } else {
      const mc1 = xaBeWasmPreinternFns(fns, dm, rtP, mc);
      const nw = xaBeWasmChooseWorkers(n, mc1);
      if ((nw <= 1n)) {
        return xaBeWasmCompileFns(fns, dm, flm, rtP, mc1, null);
      } else {
        const buckets = xaAirOptParLptBuckets(nth(0n, tg), nw);
        const tasks = xaAirOptParMkTasks(buckets, [dm, flm, rtP, mc1], null);
        const resVec = pmapVec(xaBeWasmParCompileChunk, tasks);
        const merged = xaAirOptParMergeRunsIdx(xaBeWasmParCollectRuns(resVec, 0n, al_len(resVec), null));
        return xaBeWasmParMergeCompile(merged, xaAirListToVec(fns), dm, flm, rtP, mc1, null);
      }
    }
  }
}

/** True for pure side-effect-free 1-push opcodes whose output followed by `drop` can be elided. */
// local
function xaBeWasmPeepPurePushP(op: unknown): unknown {
  return (
    al_bool((op === 32n)) ||
    (al_bool((op === 35n)) || (al_bool((op >= 65n)) && al_bool((op <= 68n))))
  );
}

/** Match `i32.const 0` (`65 0`) followed (across `(dbg src)`) by `i32.eq`, identity binop, `i32.ne+(br_if|if)`, or `drop`. */
// local
function xaBeWasmPeepI32z(rest: unknown, acc: unknown): unknown {
  const sk = xaObjWasmPpSkipDbg(rest, acc);
  const r = head(sk);
  if ((!(pairp(r) && (!pairp(head(r)))))) {
    return null;
  } else {
    const op2 = head(r);
    if ((op2 === 70n)) {
      return [tail(r), sym("eqz"), cons(69n, tail(sk))];
    } else if (((op2 === 106n) ||
      (op2 === 107n) ||
      (op2 === 114n) ||
      (op2 === 115n) ||
      (op2 === 116n) ||
      (op2 === 117n) ||
      (op2 === 118n) ||
      (op2 === 26n))) {
      return [tail(r), null, tail(sk)];
    } else if ((op2 === 71n)) {
      const sk2 = xaObjWasmPpSkipDbg(tail(r), tail(sk));
      const r2 = head(sk2);
      if ((pairp(r2) && (!pairp(head(r2))) && ((head(r2) === 13n) || (head(r2) === 4n)))) {
        return [r2, null, tail(sk2)];
      } else {
        return null;
      }
    } else {
      return null;
    }
  }
}

/** Match `i64.const 0` (`66 0`) followed (across `(dbg src)`) by `i64.eq`, `i64.ne` (+ `i32.eqz`/`if..else`), identity binop, or `drop`. */
// local
function xaBeWasmPeepI64z(rest: unknown, acc: unknown): unknown {
  const sk = xaObjWasmPpSkipDbg(rest, acc);
  const r = head(sk);
  if ((!(pairp(r) && (!pairp(head(r)))))) {
    return null;
  } else {
    const op2 = head(r);
    if ((op2 === 81n)) {
      return [tail(r), sym("bool"), cons(80n, tail(sk))];
    } else if (((op2 === 124n) ||
      (op2 === 125n) ||
      (op2 === 132n) ||
      (op2 === 133n) ||
      (op2 === 134n) ||
      (op2 === 135n) ||
      (op2 === 136n) ||
      (op2 === 26n))) {
      return [tail(r), null, tail(sk)];
    } else if ((op2 === 82n)) {
      const sk2 = xaObjWasmPpSkipDbg(tail(r), tail(sk));
      const r2 = head(sk2);
      if ((pairp(r2) && (!pairp(head(r2))) && (head(r2) === 69n))) {
        return [tail(r2), sym("bool"), cons(80n, tail(sk2))];
      } else if ((pairp(r2) &&
        (!pairp(head(r2))) &&
        (head(r2) === 4n) &&
        pairp(tail(r2)) &&
        (!pairp(head(tail(r2)))))) {
        const sp = xaBeWasmPeepSplitIf(tail(tail(r2)), 0n, null, null, null);
        if ((sp === null)) {
          return [tail(r), sym("i64ne0"), cons(82n, cons(0n, cons(66n, tail(sk))))];
        } else {
          const reord = xaAppendFast(nth(1n, sp), cons(5n, xaAppendFast(nth(0n, sp), cons(11n, nth(2n, sp)))));
          return [cons(4n, cons(head(tail(r2)), reord)), sym("bool"), cons(80n, tail(sk2))];
        }
      } else {
        return [tail(r), sym("i64ne0"), cons(82n, cons(0n, cons(66n, tail(sk))))];
      }
    } else {
      return null;
    }
  }
}

/** Match `i32.eqz; i32.eqz` when top-of-stack is already boolean (`0`/`1`), preserving `(dbg src)` markers. */
// local
function xaBeWasmPeepEqzBool(rest: unknown, acc: unknown): unknown {
  const sk = xaObjWasmPpSkipDbg(rest, acc);
  const r = head(sk);
  if ((pairp(r) && (!pairp(head(r))) && (head(r) === 69n))) {
    return [tail(r), sym("bool"), tail(sk)];
  } else {
    return null;
  }
}

/** Match `i32.eqz; i32.eqz` followed (across `(dbg src)`) by `br_if` or `if`. */
// local
function xaBeWasmPeepEqz2(rest: unknown, acc: unknown): unknown {
  const sk = xaObjWasmPpSkipDbg(rest, acc);
  const r = head(sk);
  if ((!(pairp(r) && (!pairp(head(r))) && (head(r) === 69n)))) {
    return null;
  } else {
    const sk2 = xaObjWasmPpSkipDbg(tail(r), tail(sk));
    const r2 = head(sk2);
    if ((pairp(r2) && (!pairp(head(r2))) && ((head(r2) === 13n) || (head(r2) === 4n)))) {
      return [r2, null, tail(sk2)];
    } else {
      return null;
    }
  }
}

/** Split body after `if <bt>` into `(list A-fwd B-fwd after-end)` if a depth-0 `else` exists, else `nil`. */
// local
function xaBeWasmPeepSplitIf(xs: unknown, d: unknown, hasElse: unknown, aRev: unknown, cur: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (pairp(head(xs))) {
    return xaBeWasmPeepSplitIf(tail(xs), d, hasElse, aRev, cons(head(xs), cur));
  } else {
    const op = head(xs);
    if (((d === 0n) && (op === 5n))) {
      if (al_truthy(hasElse)) {
        return null;
      } else {
        return xaBeWasmPeepSplitIf(tail(xs), 0n, true, cur, null);
      }
    } else if (((d === 0n) && (op === 11n))) {
      if (al_truthy(hasElse)) {
        return [reverse(aRev), reverse(cur), tail(xs)];
      } else {
        return null;
      }
    } else {
      const cp = xaObjWasmPpCopyImm(op, tail(xs), cons(op, cur));
      const d2 = (((op === 2n) || (op === 3n) || (op === 4n) || (op === 6n)) ? al_wrap((d + 1n)) : (((op === 11n) || (op === 24n)) ? al_wrap((d - 1n)) : d));
      return xaBeWasmPeepSplitIf(head(cp), d2, hasElse, aRev, tail(cp));
    }
  }
}

/** Match `i32.eqz; if <bt> A else B end` -> `if <bt> B else A end`, splicing `if <bt>` back into `xs` for `cstk` parity. */
// local
function xaBeWasmPeepEqzIf(rest: unknown, acc: unknown): unknown {
  const sk = xaObjWasmPpSkipDbg(rest, acc);
  const r = head(sk);
  if ((!(pairp(r) && (!pairp(head(r))) && (head(r) === 4n) && pairp(tail(r)) && (!pairp(head(tail(r))))))) {
    return null;
  } else {
    const sp = xaBeWasmPeepSplitIf(tail(tail(r)), 0n, null, null, null);
    if ((sp === null)) {
      return null;
    } else {
      const reord = xaAppendFast(nth(1n, sp), cons(5n, xaAppendFast(nth(0n, sp), cons(11n, nth(2n, sp)))));
      return [cons(4n, cons(head(tail(r)), reord)), null, tail(sk)];
    }
  }
}

/** True when `prev-op` proves top-of-stack is already a `0`/`1` boolean. */
// local
function xaBeWasmPeepBoolP(prevOp: unknown): unknown {
  return (
    al_eq(prevOp, sym("bool")) ||
    (
      al_eq(prevOp, sym("eqz")) ||
      (al_eq(prevOp, sym("i64ne0")) || (pairp(prevOp) && al_eq(head(prevOp), sym("inv"))))
    )
  );
}

/** Classify normal emitted opcode `op` for downstream peepholes without ever inspecting raw immediate bytes. */
// local
function xaBeWasmPeepNextPrev(op: unknown): unknown {
  if ((op === 69n)) {
    return sym("eqz");
  } else if ((xaObjWasmPpInvCmp(op) >= 0n)) {
    return cons(sym("inv"), op);
  } else if (((op >= 69n) && (op <= 102n))) {
    return sym("bool");
  } else if (al_truthy(xaObjWasmPpNoreturnP(op))) {
    return sym("noret");
  } else {
    return null;
  }
}

/** Pass 2 of bytecode peephole: fold zero/tag comparisons, extends, `if; br; end`, `br_if 0; br L; end`, `unreachable`, `nop`, and pure-push+`drop`. */
// local
function xaBeWasmPeepBytes(xs: unknown, prevOp: unknown, cstk: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if (pairp(head(xs))) {
    return xaBeWasmPeepBytes(tail(xs), (al_eq(head(head(xs)), sym("dbg")) ? prevOp : null), cstk, cons(head(xs), acc));
  } else if ((head(xs) === 1n)) {
    return xaBeWasmPeepBytes(tail(xs), prevOp, cstk, acc);
  } else if (((head(xs) === 0n) && al_eq(prevOp, sym("noret")))) {
    return xaBeWasmPeepBytes(tail(xs), sym("noret"), cstk, acc);
  } else {
    const op = head(xs);
    const rest = tail(xs);
    const m = (((op === 65n) && pairp(rest) && (!pairp(head(rest))) && (head(rest) === 0n)) ? xaBeWasmPeepI32z(tail(rest), acc) : (((op === 65n) &&
      pairp(rest) &&
      (!pairp(head(rest))) &&
      (((head(rest) === 1n) && al_truthy(xaBeWasmPeepBoolP(prevOp))) || (head(rest) === 127n))) ? xaBeWasmPeepAndId(113n, ((head(rest) === 1n) ? prevOp : null), tail(rest), acc) : (((op === 66n) && pairp(rest) && (!pairp(head(rest))) && (head(rest) === 0n)) ? (() => {
      const m0 = xaBeWasmPeepI64z(tail(rest), acc);
      if ((!(m0 === null))) {
        return m0;
      } else {
        return xaBeWasmPeepI64Const(rest, acc);
      }
    })() : (((op === 66n) && pairp(rest) && (!pairp(head(rest))) && (head(rest) === 127n)) ? (() => {
      const m0 = xaBeWasmPeepAndId(131n, null, tail(rest), acc);
      if ((!(m0 === null))) {
        return m0;
      } else {
        return xaBeWasmPeepI64Const(rest, acc);
      }
    })() : ((op === 66n) ? (() => {
      const m0 = xaBeWasmPeepI64andNe0(rest, acc);
      if ((!(m0 === null))) {
        return [head(m0), null, tail(m0)];
      } else {
        return xaBeWasmPeepI64Const(rest, acc);
      }
    })() : ((op === 167n) ? xaBeWasmPeepWrapExt(rest, acc) : (((op === 172n) || (op === 173n)) ? (() => {
      const m0 = xaBeWasmPeepExtZ(rest, acc);
      if ((!(m0 === null))) {
        return [head(m0), head(tail(m0)), tail(tail(m0))];
      } else {
        const m1 = xaBeWasmPeepExtDup(op, rest, acc);
        if ((!(m1 === null))) {
          return m1;
        } else {
          return xaBeWasmPeepNarrowUnscale(rest, cons(op, acc));
        }
      }
    })() : (((op >= 48n) && (op <= 53n)) ? xaBeWasmPeepNarrowLoad(op, rest, acc) : (((op >= 194n) && (op <= 196n)) ? xaBeWasmPeepExtDup(op, rest, acc) : (((op === 91n) || (op === 92n) || (op === 97n) || (op === 98n)) ? xaBeWasmPeepFeqEqz(op, rest, acc) : ((op === 4n) ? xaBeWasmPeepIfBr(rest, prevOp, acc) : ((op === 13n) ? (() => {
      const m0 = xaBeWasmPeepBrif0Br(rest, cstk, prevOp, acc);
      if ((m0 === null)) {
        return null;
      } else {
        return [head(m0), null, tail(m0)];
      }
    })() : ((op === 69n) ? (() => {
      const m0 = (al_truthy(xaBeWasmPeepBoolP(prevOp)) ? xaBeWasmPeepEqzBool(rest, acc) : null);
      if ((!(m0 === null))) {
        return m0;
      } else {
        const m1 = xaBeWasmPeepEqz2(rest, acc);
        if ((!(m1 === null))) {
          return m1;
        } else {
          return xaBeWasmPeepEqzIf(rest, acc);
        }
      }
    })() : null)))))))))))));
    if ((!(m === null))) {
      return xaBeWasmPeepBytes(nth(0n, m), nth(1n, m), cstk, nth(2n, m));
    } else if (al_truthy(xaBeWasmPeepPurePushP(op))) {
      const after = head(xaObjWasmPpCopyImm(op, rest, null));
      const sk = xaObjWasmPpSkipDbg(after, acc);
      const r = head(sk);
      const pd = (
        (pairp(r) && (!pairp(head(r))) && (head(r) === 26n))
          ? cons(tail(r), tail(sk))
          : xaBeWasmPeepPushDrop(after, acc)
      );
      if ((!(pd === null))) {
        return xaBeWasmPeepBytes(head(pd), null, cstk, tail(pd));
      } else {
        const cp = xaObjWasmPpCopyImm(op, rest, cons(op, acc));
        return xaBeWasmPeepBytes(head(cp), null, cstk, tail(cp));
      }
    } else {
      const cp = xaObjWasmPpCopyImm(op, rest, cons(op, acc));
      const cstk2 = ((op === 2n) ? cons(((pairp(rest) && (!pairp(head(rest))) && (head(rest) === 64n)) ? 0n : 2n), cstk) : ((op === 3n) ? cons(1n, cstk) : (((op === 4n) || (op === 6n)) ? cons(2n, cstk) : (((op === 11n) || (op === 24n)) ? (pairp(cstk) ? tail(cstk) : null) : cstk))));
      return xaBeWasmPeepBytes(head(cp), xaBeWasmPeepNextPrev(op), cstk2, tail(cp));
    }
  }
}

/** Run sound post-lowering bytecode peepholes, common-suffix hoisting, and dead-void-block stripping on a resolved Wasm body. */
export function xaBeWasmPeepOpt(body: unknown, np: unknown): unknown {
  const b0 = xaBeWasmPeepCopyFwd(body, np);
  const cnt = xaBeWasmPeepCount(b0, new Map(), new Map(), new Map());
  const b1 = xaBeWasmHoistBlkSuf(xaBeWasmPeepDeadRw(b0, np, nth(0n, cnt), nth(1n, cnt), nth(2n, cnt), null));
  const b2 = xaBeWasmPeepBytes(b1, null, null, null);
  return xaBeWasmPeepDeadBlocks(b2);
}

/** Map local index `idx + k` -> valtype from declared local type list `locals`. */
// local
function xaBeWasmClrLvtMap(locals: unknown, idx: unknown, m: unknown): unknown {
  if ((locals === null)) {
    return m;
  } else {
    return xaBeWasmClrLvtMap(tail(locals), al_wrap((idx + 1n)), mapPut(m, idx, head(locals)));
  }
}

/** Intersect keys `ks` of definite-assignment map `m1` against `m2` into `acc`. */
// local
function xaBeWasmClrInterLoop(ks: unknown, m1: unknown, m2: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const k = head(ks);
    return xaBeWasmClrInterLoop(tail(ks), m1, m2, (((m2.get(k) ?? null) === null) ? acc : mapPut(acc, k, true)));
  }
}

/** Lattice meet of two definite-assignment sets (`'top` = unreachable/identity, else map `v -> t`). */
// local
function xaBeWasmClrInter(m1: unknown, m2: unknown): unknown {
  if (al_eq(m1, sym("top"))) {
    return m2;
  } else if (al_eq(m2, sym("top"))) {
    return m1;
  } else if (al_eq(m1, m2)) {
    return m1;
  } else if (((al_len(m1) === 0n) || (al_len(m2) === 0n))) {
    return new Map();
  } else if ((al_len(m1) <= al_len(m2))) {
    return xaBeWasmClrInterLoop(mapKeys(m1), m1, m2, new Map());
  } else {
    return xaBeWasmClrInterLoop(mapKeys(m2), m2, m1, new Map());
  }
}

/** Record a reachable branch targeting depth `d` on control stack `stk`, intersecting `cdef` into non-loop `exit-def`. */
// local
function xaBeWasmClrBrLoop(stk: unknown, d: unknown, cdef: unknown, prev: unknown): unknown {
  if (((stk === null) || (tail(stk) === null))) {
    return xaRevPrepend(prev, stk);
  } else if ((d === 0n)) {
    const fr = head(stk);
    if ((nth(0n, fr) === 1n)) {
      return xaRevPrepend(prev, stk);
    } else {
      const fr2 = [
        nth(0n, fr),
        nth(1n, fr),
        nth(2n, fr),
        nth(3n, fr),
        nth(4n, fr),
        xaBeWasmClrInter(nth(5n, fr), cdef),
        nth(6n, fr)
      ];
      return xaRevPrepend(prev, cons(fr2, tail(stk)));
    }
  } else {
    return xaBeWasmClrBrLoop(tail(stk), al_wrap((d - 1n)), cdef, cons(head(stk), prev));
  }
}

/** Record a branch targeting depth `d` if current point is reachable (`not cdead`). */
// local
function xaBeWasmClrBr(stk: unknown, d: unknown, cdef: unknown, cdead: unknown): unknown {
  if (al_truthy(cdead)) {
    return stk;
  } else {
    return xaBeWasmClrBrLoop(stk, d, cdef, null);
  }
}

/** Record all `rem` ULEB target depths of `br_table` from `xs` into `stk`. */
// local
function xaBeWasmClrBrTable(xs: unknown, rem: unknown, stk: unknown, cdef: unknown, cdead: unknown): unknown {
  if ((rem <= 0n)) {
    return stk;
  } else {
    const r = xaObjWasmPpUleb(xs, 0n, 1n);
    return xaBeWasmClrBrTable(tail(r), al_wrap((rem - 1n)), xaBeWasmClrBr(stk, head(r), cdef, cdead), cdef, cdead);
  }
}

/** Record one `(loc op v)` access at `pos` under definite-assignment state `(cdef, cdead)`, returning `(cdef2 . linfo2)`. */
// local
function xaBeWasmClrTouch(v: unknown, op: unknown, pos: unknown, cdef: unknown, cdead: unknown, linfo: unknown): unknown {
  const isR = al_bool((op === 32n));
  const isW = (al_bool((op === 33n)) || al_bool((op === 34n)));
  const badR = (
    al_truthy(isR)
      ? (al_bool((!al_truthy(cdead))) && al_bool(((cdef.get(v) ?? null) === null)))
      : null
  );
  const prev = (linfo.get(v) ?? null);
  const li2 = (
    (prev === null)
      ? mapPut(linfo, v, [pos, pos, badR])
      : mapPut(linfo, v, [nth(0n, prev), pos, al_or(nth(2n, prev), () => badR)])
  );
  const cd2 = ((al_truthy(isW) && (!al_truthy(cdead))) ? mapPut(cdef, v, true) : cdef);
  return cons(cd2, li2);
}

/** Handle `else` (5), `catch` (7), or `catch_all` (25): save prior arm fallthrough into `alt-def` and restore entry state. */
// local
function xaBeWasmClrAlt(stk: unknown, cdef: unknown, cdead: unknown): unknown {
  if ((tail(stk) === null)) {
    return [stk, cdef, cdead];
  } else {
    const top = head(stk);
    const fdef = (al_truthy(cdead) ? sym("top") : cdef);
    const top2 = [
      nth(0n, top),
      nth(1n, top),
      nth(2n, top),
      nth(3n, top),
      xaBeWasmClrInter(nth(4n, top), fdef),
      nth(5n, top),
      true
    ];
    return [cons(top2, tail(stk)), nth(2n, top), nth(3n, top)];
  }
}

/** Handle `end` (11) or `delegate` (24): merge all paths exiting the closing structured frame and record loop spans. */
// local
function xaBeWasmClrEnd(stk: unknown, pos: unknown, cdef: unknown, cdead: unknown, loops: unknown): unknown {
  if ((tail(stk) === null)) {
    return [stk, cdef, cdead, loops];
  } else {
    const top = head(stk);
    const kind = nth(0n, top);
    const fdef = (al_truthy(cdead) ? sym("top") : cdef);
    const loops2 = ((kind === 1n) ? cons(cons(nth(1n, top), pos), loops) : loops);
    const merged = ((kind === 2n) ? (() => {
      const td = (al_truthy(nth(6n, top)) ? nth(4n, top) : fdef);
      const ed = (al_truthy(nth(6n, top)) ? fdef : (al_truthy(nth(3n, top)) ? sym("top") : nth(2n, top)));
      return xaBeWasmClrInter(xaBeWasmClrInter(td, ed), nth(5n, top));
    })() : ((kind === 3n) ? xaBeWasmClrInter(xaBeWasmClrInter(nth(4n, top), fdef), nth(5n, top)) : ((kind === 1n) ? fdef : xaBeWasmClrInter(fdef, nth(5n, top)))));
    const ndead = al_eq(merged, sym("top"));
    const ndef = (al_truthy(ndead) ? new Map() : merged);
    return [tail(stk), ndef, ndead, loops2];
  }
}

/** Scan forward post-`pp-body-rw` stream for exact structured-CFG definite-assignment liveness and loop spans. */
// local
function xaBeWasmClrScan(xs: unknown, np: unknown, pos: unknown, stk: unknown, cdef: unknown, cdead: unknown, loops: unknown, linfo: unknown): unknown {
  if ((xs === null)) {
    return cons(loops, linfo);
  } else {
    const x = head(xs);
    if (pairp(x)) {
      if (al_eq(head(x), sym("dbg"))) {
        return xaBeWasmClrScan(tail(xs), np, pos, stk, cdef, cdead, loops, linfo);
      } else if (al_eq(head(x), sym("loc"))) {
        const v = nth(2n, x);
        if ((v >= np)) {
          const tr = xaBeWasmClrTouch(v, nth(1n, x), pos, cdef, cdead, linfo);
          return xaBeWasmClrScan(tail(xs), np, al_wrap((pos + 1n)), stk, head(tr), cdead, loops, tail(tr));
        } else {
          return xaBeWasmClrScan(tail(xs), np, al_wrap((pos + 1n)), stk, cdef, cdead, loops, linfo);
        }
      } else {
        return xaBeWasmClrScan(tail(xs), np, al_wrap((pos + 1n)), stk, cdef, cdead, loops, linfo);
      }
    } else {
      const rest = head(xaObjWasmPpCopyImm(x, tail(xs), null));
      if (((x === 2n) || (x === 3n) || (x === 4n) || (x === 6n))) {
        const kind = ((x === 3n) ? 1n : ((x === 4n) ? 2n : ((x === 6n) ? 3n : 0n)));
        const sp = ((x === 3n) ? pos : -1n);
        return xaBeWasmClrScan(rest, np, al_wrap((pos + 1n)), cons([kind, sp, cdef, cdead, sym("top"), sym("top"), null], stk), cdef, cdead, loops, linfo);
      } else if (((x === 5n) || (x === 7n) || (x === 25n))) {
        const ar = xaBeWasmClrAlt(stk, cdef, cdead);
        return xaBeWasmClrScan(rest, np, al_wrap((pos + 1n)), nth(0n, ar), nth(1n, ar), nth(2n, ar), loops, linfo);
      } else if (((x === 11n) || (x === 24n))) {
        const er = xaBeWasmClrEnd(stk, pos, cdef, cdead, loops);
        return xaBeWasmClrScan(rest, np, al_wrap((pos + 1n)), nth(0n, er), nth(1n, er), nth(2n, er), nth(3n, er), linfo);
      } else if ((x === 12n)) {
        const d = head(xaObjWasmPpUleb(tail(xs), 0n, 1n));
        return xaBeWasmClrScan(rest, np, al_wrap((pos + 1n)), xaBeWasmClrBr(stk, d, cdef, cdead), new Map(), true, loops, linfo);
      } else if ((x === 13n)) {
        const d = head(xaObjWasmPpUleb(tail(xs), 0n, 1n));
        return xaBeWasmClrScan(rest, np, al_wrap((pos + 1n)), xaBeWasmClrBr(stk, d, cdef, cdead), cdef, cdead, loops, linfo);
      } else if ((x === 14n)) {
        const rn = xaObjWasmPpUleb(tail(xs), 0n, 1n);
        const stk2 = xaBeWasmClrBrTable(tail(rn), al_wrap((head(rn) + 1n)), stk, cdef, cdead);
        return xaBeWasmClrScan(rest, np, al_wrap((pos + 1n)), stk2, new Map(), true, loops, linfo);
      } else if (((x === 0n) || (x === 8n) || (x === 9n) || (x === 15n))) {
        return xaBeWasmClrScan(rest, np, al_wrap((pos + 1n)), stk, new Map(), true, loops, linfo);
      } else {
        return xaBeWasmClrScan(rest, np, al_wrap((pos + 1n)), stk, cdef, cdead, loops, linfo);
      }
    }
  }
}

/** Extend interval end `e` past every loop `(ls . le)` that the live range enters from before `ls`. */
// local
function xaBeWasmClrExtLoops(loops: unknown, s: unknown, e: unknown): unknown {
  if ((loops === null)) {
    return e;
  } else {
    const lp = head(loops);
    const ls = head(lp);
    const le = tail(lp);
    const e2 = (((s < ls) && (e >= ls) && (le > e)) ? le : e);
    return xaBeWasmClrExtLoops(tail(loops), s, e2);
  }
}

/** Group exact definite-assignment `(sort-key . (s v e))` live intervals by valtype. */
// local
function xaBeWasmClrGroupIvs(ks: unknown, linfo: unknown, loops: unknown, lvt: unknown, byVt: unknown): unknown {
  if ((ks === null)) {
    return byVt;
  } else {
    const v = head(ks);
    const info = (linfo.get(v) ?? null);
    const vt = (lvt.get(v) ?? null);
    if ((vt === null)) {
      return xaBeWasmClrGroupIvs(tail(ks), linfo, loops, lvt, byVt);
    } else {
      const s = (al_truthy(nth(2n, info)) ? -1n : nth(0n, info));
      const e = xaBeWasmClrExtLoops(loops, s, nth(1n, info));
      const key = al_wrap((al_wrap((al_wrap((s + 1n)) * 1048576n)) + v));
      const cur = (byVt.get(vt) ?? null);
      return xaBeWasmClrGroupIvs(tail(ks), linfo, loops, lvt, mapPut(byVt, vt, cons(cons(key, [s, v, e]), cur)));
    }
  }
}

/** Find first color bucket with `end < s` to reuse, or open a new bucket for `v`. Returns `(color . new-buckets)`. */
// local
function xaBeWasmClrAllocOne(s: unknown, v: unknown, e: unknown, buckets: unknown, prev: unknown): unknown {
  if ((buckets === null)) {
    return cons(v, xaRevPrepend(prev, [cons(e, v)]));
  } else {
    const b = head(buckets);
    if ((head(b) < s)) {
      return cons(tail(b), xaRevPrepend(prev, cons(cons(e, tail(b)), tail(buckets))));
    } else {
      return xaBeWasmClrAllocOne(s, v, e, tail(buckets), cons(b, prev));
    }
  }
}

/** Greedy linear-scan local coloring for one valtype's start-sorted interval list. */
// local
function xaBeWasmClrAssignVt(ivs: unknown, buckets: unknown, cmap: unknown, changed: unknown): unknown {
  if ((ivs === null)) {
    return cons(cmap, changed);
  } else {
    const iv = tail(head(ivs));
    const s = nth(0n, iv);
    const v = nth(1n, iv);
    const e = nth(2n, iv);
    const al = xaBeWasmClrAllocOne(s, v, e, buckets, null);
    const c = head(al);
    return xaBeWasmClrAssignVt(tail(ivs), tail(al), mapPut(cmap, v, c), (al_truthy(changed) ? changed : al_bool((!(c === v)))));
  }
}

/** Run linear-scan local coloring across all Wasm valtypes. */
// local
function xaBeWasmClrAssignAll(vts: unknown, byVt: unknown, cmap: unknown, changed: unknown): unknown {
  if ((vts === null)) {
    return cons(cmap, changed);
  } else {
    const ivs = (byVt.get(head(vts)) ?? null);
    if (((ivs === null) || (tail(ivs) === null))) {
      return xaBeWasmClrAssignAll(tail(vts), byVt, cmap, changed);
    } else {
      const r = xaBeWasmClrAssignVt(xaAirRaSortCar(ivs), null, cmap, changed);
      return xaBeWasmClrAssignAll(tail(vts), byVt, head(r), tail(r));
    }
  }
}

/** Rewrite `(loc op v)` placeholders in `rev` through color map `cmap`, keeping parameter indices unchanged. */
// local
function xaBeWasmClrRewrite(rev: unknown, np: unknown, cmap: unknown, acc: unknown): unknown {
  if ((rev === null)) {
    return reverse(acc);
  } else {
    const x = head(rev);
    if ((pairp(x) && al_eq(head(x), sym("loc")) && (nth(2n, x) >= np))) {
      const c = (cmap.get(nth(2n, x)) ?? null);
      return xaBeWasmClrRewrite(tail(rev), np, cmap, cons(((c === null) ? x : [sym("loc"), nth(1n, x), c]), acc));
    } else {
      return xaBeWasmClrRewrite(tail(rev), np, cmap, cons(x, acc));
    }
  }
}

/** Color non-interfering same-type Wasm locals with copy-affinity coalescing and dead-param reuse: `(crev . cmap)`. */
// local
function xaBeWasmColorLocalsMap(bodyRev: unknown, np: unknown, pvts: unknown, locals: unknown): unknown {
  if (((locals === null) || ((tail(locals) === null) && (pvts === null)))) {
    return cons(bodyRev, null);
  } else {
    const lvt = xaBeWasmClrLvtMap(locals, np, new Map());
    const sc = xaBeWasmClrScan(reverse(bodyRev), np, 0n, [[0n, -1n, new Map(), null, sym("top"), sym("top"), null]], new Map(), null, null, new Map());
    const linfo = tail(sc);
    if (((al_len(linfo) === 0n) || ((al_len(linfo) <= 1n) && (pvts === null)))) {
      return cons(bodyRev, null);
    } else {
      const pa = xaBeWasmClrScanAff(reverse(bodyRev), np, 0n, -1n, new Map(), new Map());
      const byVt = xaBeWasmClrGroupIvs(mapKeys(linfo), linfo, head(sc), lvt, new Map());
      const asgn = xaBeWasmClrAssignAff(
        [127n, 126n, 125n, 124n, 123n],
        byVt,
        pvts,
        head(pa),
        tail(pa),
        head(sc),
        np,
        new Map(),
        null
      );
      if ((!al_truthy(tail(asgn)))) {
        return cons(bodyRev, null);
      } else {
        return cons(xaBeWasmClrRewrite(bodyRev, np, head(asgn), null), head(asgn));
      }
    }
  }
}

/** Color non-interfering same-type Wasm locals in post-`pp-body-rw` reversed body `body-rev`. */
export function xaBeWasmColorLocals(bodyRev: unknown, np: unknown, locals: unknown): unknown {
  return head(xaBeWasmColorLocalsMap(bodyRev, np, null, locals));
}

/** Compose coloring map `cmap` (`old -> colored`) into relocal map `lmap` (`colored -> final`) for `-g` local lookup. */
// local
function xaBeWasmClrComposeLmap(ks: unknown, cmap: unknown, lmap: unknown, np: unknown): unknown {
  if ((ks === null)) {
    return lmap;
  } else {
    const k = head(ks);
    const c = (cmap.get(k) ?? null);
    const f = ((c === null) ? null : ((c < np) ? c : (lmap.get(c) ?? null)));
    return xaBeWasmClrComposeLmap(tail(ks), cmap, ((f === null) ? lmap : mapPut(lmap, k, f)), np);
  }
}

/** Finish one live function record through resolve, peepholes, stub-folding, `pp-body-rw`, coloring, and relocal. */
// local
function xaBeWasmFinishOne(r: unknown, tidx: unknown, amap: unknown, thunks: unknown, trapFn: unknown, stubM: unknown): unknown {
  const np = xaObjWasmLen(nth(1n, r));
  const res0 = xaBeWasmPeepOpt(xaBeWasmResolveBody(nth(4n, r), amap, thunks, null), np);
  const fnm = nth(0n, r);
  const res1 = (
    (stringp(fnm) && al_truthy(stringEqAt(fnm, 0n, "__wasm_")))
      ? res0
      : xaBeWasmPeepStubLoads(
        res0,
        stubM,
        al_bool((!(stringp(fnm) && al_truthy(stringEqAt(fnm, 0n, "rt_")))))
      )
  );
  const rw = xaObjWasmPpBodyRw(res1, np, nth(3n, r), nth(2n, r), trapFn);
  const cp = xaBeWasmColorLocalsMap(head(rw), np, nth(1n, r), nth(3n, r));
  const crev = xaBeWasmPcpExt(xaBeWasmPostColorPeep(head(cp)), np, stubM);
  const cmap = tail(cp);
  const lr = xaBeWasmRelocalFreq(crev, np, nth(3n, r));
  const nspec = (pairp(tail(tail(tail(tail(tail(r)))))) ? nth(5n, r) : null);
  const crev2 = ((nspec === null) ? crev : xaBeWasmPatchNat(crev, np, xaObjWasmLen(head(lr)), nspec));
  const lmap = (mapp(cmap) ? xaBeWasmClrComposeLmap(mapKeys(cmap), cmap, tail(lr), np) : tail(lr));
  return [tidx, head(lr), crev2, tail(rw), lmap];
}

/** Pre-intern function types sequentially and tag live records as `(weight . (pos tidx rec))` for LPT finishing. */
// local
function xaBeWasmFinishPrep(recs: unknown, idx: unknown, thunkBase: unknown, liveSeen: unknown, mc: unknown, pos: unknown, witems: unknown, liveCnt: unknown, names: unknown): unknown {
  if ((recs === null)) {
    return [mc, reverse(names), reverse(witems), liveCnt, pos];
  } else {
    const r = head(recs);
    if (((idx < thunkBase) && ((liveSeen.get(idx) ?? null) === null))) {
      return xaBeWasmFinishPrep(tail(recs), al_wrap((idx + 1n)), thunkBase, liveSeen, mc, al_wrap((pos + 1n)), witems, liveCnt, cons(nth(0n, r), names));
    } else {
      const tr = xaBeWasmTypeIdx(nth(1n, r), nth(2n, r), mc);
      const w = al_wrap((1n + xaListLen(nth(4n, r))));
      return xaBeWasmFinishPrep(tail(recs), al_wrap((idx + 1n)), thunkBase, liveSeen, tail(tr), al_wrap((pos + 1n)), cons(cons(w, [pos, head(tr), r]), witems), al_wrap((liveCnt + 1n)), cons(nth(0n, r), names));
    }
  }
}

/** Worker inner loop finishing one LPT bucket of `(pos tidx rec)` items. */
// local
function xaBeWasmFinishLoop(items: unknown, amap: unknown, thunks: unknown, trapFn: unknown, stubM: unknown, acc: unknown): unknown {
  if ((items === null)) {
    return reverse(acc);
  } else {
    const it = head(items);
    return xaBeWasmFinishLoop(tail(items), amap, thunks, trapFn, stubM, cons(
      cons(nth(0n, it), xaBeWasmFinishOne(nth(2n, it), nth(1n, it), amap, thunks, trapFn, stubM)),
      acc
    ));
  }
}

/** `pmap-vec` worker finishing one LPT chunk of live Wasm functions. */
export function xaBeWasmFinishChunk(task: unknown): unknown {
  const sh = tail(task);
  return xaBeWasmFinishLoop(head(task), nth(0n, sh), nth(1n, sh), nth(2n, sh), nth(3n, sh), null);
}

/** Reassemble finished live records and empty stubs for dead records in exact `0..total-1` order. */
// local
function xaBeWasmFinishAssemble(pos: unknown, total: unknown, livePairs: unknown, acc: unknown): unknown {
  if ((pos >= total)) {
    return reverse(acc);
  } else if ((pairp(livePairs) && (head(head(livePairs)) === pos))) {
    return xaBeWasmFinishAssemble(al_wrap((pos + 1n)), total, tail(livePairs), cons(tail(head(livePairs)), acc));
  } else {
    return xaBeWasmFinishAssemble(al_wrap((pos + 1n)), total, livePairs, cons([0n, null, null, null, null], acc));
  }
}

/** Finish live Wasm records in parallel LPT waves (or sequentially when small / `ALIEN_PAR_WORKERS=1`). */
export function xaBeWasmFinishFuncsLivePar(recs: unknown, idx: unknown, thunkBase: unknown, liveSeen: unknown, amap: unknown, mc: unknown): unknown {
  const stubM = xaBeWasmStubPeepMap(mc);
  const seen2 = xaBeWasmStubPeepLive(stubM, liveSeen);
  const prep = xaBeWasmFinishPrep(recs, idx, thunkBase, seen2, mc, 0n, null, 0n, null);
  const mc2 = nth(0n, prep);
  const names = nth(1n, prep);
  const witems = nth(2n, prep);
  const liveCnt = nth(3n, prep);
  const total = nth(4n, prep);
  const thunks = (mc2.get("thunks") ?? null);
  const trapFn = xaBeWasmFidx("rt_wasm_oob_trap", mc2);
  const nw = xaBeWasmChooseWorkers(liveCnt, mc2);
  const livePairs = (
    ((liveCnt < 16n) || (nw <= 1n))
      ? xaBeWasmFinishLoop(xaBeWasmStripWeights(witems, null), amap, thunks, trapFn, stubM, null)
      : (() => {
        const buckets = xaAirOptParLptBuckets(witems, nw);
        const tasks = xaAirOptParMkTasks(buckets, [amap, thunks, trapFn, stubM], null);
        const resVec = pmapVec(xaBeWasmFinishChunk, tasks);
        return xaAirOptParMergeRunsIdx(xaBeWasmParCollectRuns(resVec, 0n, al_len(resVec), null));
      })()
  );
  return [xaBeWasmFinishAssemble(0n, total, livePairs, null), mc2, names];
}

/** Strip `(weight . item)` wrappers from `witems` while preserving sequential order. */
// local
function xaBeWasmStripWeights(witems: unknown, acc: unknown): unknown {
  if ((witems === null)) {
    return reverse(acc);
  } else {
    return xaBeWasmStripWeights(tail(witems), cons(tail(head(witems)), acc));
  }
}

