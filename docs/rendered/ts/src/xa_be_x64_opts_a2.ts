// [Alien pure view (ts) | 190 fns, 0 structs | 0 effectful]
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
function al_vec_ref(v: any, i: any): any { // negative i counts from the end; out of range is an error
  const k = i < 0 ? v.length + al_idx(i) : al_idx(i);
  if (k < 0 || k >= v.length) throw new Error("Index out of bounds");
  return (v instanceof Uint8Array || v instanceof Int32Array) ? BigInt(v[k]) : v[k]; // integer-typed arrays hold Numbers: widen to BigInt
}
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/** Extract a 1..4-instruction straight-line stub body followed by `(7 tgt)`, returning `(cons body tgt)` or nil. */
export function xaBeX64StubBody(xs: unknown, k: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((op === 7n) && (k > 0n))) {
      return cons(reverse(acc), nth(1n, ins));
    } else if (((k >= 4n) ||
      (op === 0n) ||
      (op === 5n) ||
      (op === 6n) ||
      (op === 7n) ||
      (op === 8n) ||
      (op === 9n) ||
      (op === 21n) ||
      (op === 51n) ||
      (op === 191n) ||
      (op === 59n) ||
      (op === 60n) ||
      (op === 75n) ||
      (op === 186n))) {
      return null;
    } else {
      return xaBeX64StubBody(tail(xs), al_wrap((k + 1n)), cons(ins, acc));
    }
  }
}

/**
 * Find possible hoistable stubs before allocating the full reference and fallthrough tables.
 * A stub must follow a terminator, cannot alias the next label, and ends in a local direct jump.
 */
// local
function xaBeX64StubCandidates(xs: unknown, prevTerm: unknown, keepLbl: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const rest = tail(xs);
    const op = head(ins);
    switch (op) {
      case 0n:
      {
        const l = head(tail(ins));
        const sb = (
          (al_truthy(prevTerm) && al_truthy(xaBeX64PeepLocalLblP(l)) && (!(al_equal(l, keepLbl))))
            ? xaBeX64StubBody(rest, 0n, null)
            : null
        );
        const dst = (al_truthy(sb) ? tail(sb) : null);
        return xaBeX64StubCandidates(rest, null, keepLbl, (
          (al_truthy(sb) &&
            al_truthy(xaBeX64PeepLocalLblP(dst)) &&
            (!(al_equal(l, dst))) &&
            (!(al_equal(dst, keepLbl))))
            ? cons(cons(l, sb), acc)
            : acc
        ));
      }
      case 7n:
      case 8n:
      case 21n:
      case 60n:
      {
        return xaBeX64StubCandidates(rest, true, keepLbl, acc);
      }
      default:
      {
        return xaBeX64StubCandidates(rest, null, keepLbl, acc);
      }
    }
  }
}

/**
 * Select stubs with one destination predecessor and neither fallthrough nor address-taken aliases.
 * Process them in source order so conflicting candidates keep the original winner.
 */
// local
function xaBeX64StubCollect(cands: unknown, refCnt: unknown, fallM: unknown, badM: unknown, dropM: unknown, redirM: unknown, spliceM: unknown, usedM: unknown): unknown {
  if ((cands === null)) {
    return [dropM, redirM, spliceM];
  } else {
    const entry = head(cands);
    const ls = head(entry);
    const sb = tail(entry);
    const lt = tail(sb);
    const sc = (refCnt.get(ls) ?? null);
    if (((!(sc === null)) &&
      (sc >= 1n) &&
      al_equal((refCnt.get(lt) ?? null), 1n) &&
      (!fallM.has(ls)) &&
      (!badM.has(ls)) &&
      (!usedM.has(ls)) &&
      (!fallM.has(lt)) &&
      (!badM.has(lt)) &&
      (!usedM.has(lt)))) {
      return xaBeX64StubCollect(tail(cands), refCnt, fallM, badM, mapPut(dropM, ls, true), mapPut(redirM, ls, lt), mapPut(spliceM, lt, head(sb)), mapPut(mapPut(usedM, ls, true), lt, true));
    } else {
      return xaBeX64StubCollect(tail(cands), refCnt, fallM, badM, dropM, redirM, spliceM, usedM);
    }
  }
}

/** Skip a dropped stub's instructions up through its terminating `(7 tgt)`. */
export function xaBeX64StubSkip(xs: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if ((head(head(xs)) === 7n)) {
    return tail(xs);
  } else {
    return xaBeX64StubSkip(tail(xs));
  }
}

/** Apply single-predecessor stub hoisting: drop hoisted stubs, redirect branches to `L_tgt`, and splice body at `L_tgt`. */
export function xaBeX64StubRewrite(xs: unknown, dropM: unknown, redirM: unknown, spliceM: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((op === 0n) && dropM.has(nth(1n, ins)))) {
      return xaBeX64StubRewrite(xaBeX64StubSkip(tail(xs)), dropM, redirM, spliceM, acc);
    } else if (((op === 0n) && spliceM.has(nth(1n, ins)))) {
      return xaBeX64StubRewrite(tail(xs), dropM, redirM, spliceM, xaRevPrepend((spliceM.get(nth(1n, ins)) ?? null), cons(ins, acc)));
    } else if ((((op === 5n) || (op === 6n)) && redirM.has(nth(2n, ins)))) {
      return xaBeX64StubRewrite(tail(xs), dropM, redirM, spliceM, cons([op, nth(1n, ins), (redirM.get(nth(2n, ins)) ?? null)], acc));
    } else if ((((op === 7n) || (op === 8n)) && redirM.has(nth(1n, ins)))) {
      return xaBeX64StubRewrite(tail(xs), dropM, redirM, spliceM, cons([op, (redirM.get(nth(1n, ins)) ?? null)], acc));
    } else {
      return xaBeX64StubRewrite(tail(xs), dropM, redirM, spliceM, cons(ins, acc));
    }
  }
}

/**
 * Collect branch/address references and the only label shapes that may need CFG cleanup.
 * Keep candidate trampolines until all RIP-relative references are known, including forward ones.
 */
// local
function xaBeX64DdbIndex(xs: unknown, afterTerm: unknown, allM: unknown, addrM: unknown, dead: unknown, tramps: unknown): unknown {
  if ((xs === null)) {
    return [allM, addrM, dead, tramps];
  } else {
    const ins = head(xs);
    const rest = tail(xs);
    const op = head(ins);
    switch (op) {
      case 0n:
      {
        const l = nth(1n, ins);
        if (al_truthy(xaBeX64PeepLocalLblP(l))) {
          const next = ((rest === null) ? null : head(rest));
          const dst = ((pairp(next) && (head(next) === 7n)) ? nth(1n, next) : null);
          return xaBeX64DdbIndex(rest, afterTerm, allM, addrM, ((al_truthy(afterTerm) && (!allM.has(l))) ? cons(l, dead) : dead), (
            ((!(dst === null)) && al_truthy(xaBeX64PeepLocalLblP(dst)) && (!(al_equal(l, dst))))
              ? mapPut(tramps, l, dst)
              : tramps
          ));
        } else {
          return xaBeX64DdbIndex(rest, null, allM, addrM, dead, tramps);
        }
      }
      case 5n:
      case 6n:
      case 7n:
      case 8n:
      case 15n:
      case 16n:
      case 17n:
      case 47n:
      {
        const l = (((op === 5n) || (op === 6n) || (op === 15n) || (op === 16n)) ? nth(2n, ins) : nth(1n, ins));
        const locP = xaBeX64PeepLocalLblP(l);
        const all1 = ((al_truthy(locP) && (!allM.has(l))) ? mapPut(allM, l, true) : allM);
        const addr1 = (
          (al_truthy(locP) &&
            ((op === 15n) || (op === 16n) || (op === 17n) || (op === 47n)) &&
            (!addrM.has(l)))
            ? mapPut(addrM, l, true)
            : addrM
        );
        const dead1 = (
          (al_truthy(afterTerm) && ((dead === null) || (!(al_eq(head(dead), sym("unlabeled-dead"))))))
            ? cons(sym("unlabeled-dead"), dead)
            : dead
        );
        return xaBeX64DdbIndex(rest, (al_bool((op === 7n)) || al_bool((op === 8n))), all1, addr1, dead1, tramps);
      }
      case 21n:
      case 60n:
      case 75n:
      {
        return xaBeX64DdbIndex(rest, true, allM, addrM, (
          (al_truthy(afterTerm) && ((dead === null) || (!(al_eq(head(dead), sym("unlabeled-dead"))))))
            ? cons(sym("unlabeled-dead"), dead)
            : dead
        ), tramps);
      }
      case 51n:
      case 191n:
      {
        return xaBeX64DdbIndex(rest, afterTerm, allM, addrM, dead, tramps);
      }
      default:
      {
        return xaBeX64DdbIndex(rest, null, allM, addrM, (
          (al_truthy(afterTerm) && ((dead === null) || (!(al_eq(head(dead), sym("unlabeled-dead"))))))
            ? cons(sym("unlabeled-dead"), dead)
            : dead
        ), tramps);
      }
    }
  }
}

/**
 * xa-be-x64-ddb-index with each referenced fixnum label of `lo..hi` marked in slot `l - lo` of `sb` (filled in place)
 * instead of `all-m`, which keeps every other referenced label; returns `(list all-m addr-m dead tramps sb)`.
 */
// local
/** @unique sb: !i64-vec */
function xaBeX64DdbIndexBs(xs: unknown, afterTerm: unknown, allM: unknown, sb: bigint[], lo: bigint, hi: bigint, addrM: unknown, dead: unknown, tramps: unknown): unknown {
  if ((xs === null)) {
    return [allM, addrM, dead, tramps, sb];
  } else {
    const ins = head(xs);
    const rest = tail(xs);
    const op = head(ins);
    switch (op) {
      case 0n:
      {
        const l = nth(1n, ins);
        if (al_truthy(xaBeX64PeepLocalLblP(l))) {
          const next = ((rest === null) ? null : head(rest));
          const dst = ((pairp(next) && (head(next) === 7n)) ? nth(1n, next) : null);
          const dead1 = (
            (al_truthy(afterTerm) &&
              (!(al_truthy((
                (numberp(l) && (l >= lo) && (l <= hi))
                  ? al_bool((al_vec_ref(sb, al_wrap((l - lo))) === 1n))
                  : al_bool(allM.has(l))
              )))))
              ? cons(l, dead)
              : dead
          );
          return xaBeX64DdbIndexBs(rest, afterTerm, allM, sb, lo, hi, addrM, dead1, (
            ((!(dst === null)) && al_truthy(xaBeX64PeepLocalLblP(dst)) && (!(al_equal(l, dst))))
              ? mapPut(tramps, l, dst)
              : tramps
          ));
        } else {
          return xaBeX64DdbIndexBs(rest, null, allM, sb, lo, hi, addrM, dead, tramps);
        }
      }
      case 5n:
      case 6n:
      case 7n:
      case 8n:
      case 15n:
      case 16n:
      case 17n:
      case 47n:
      {
        const l = (((op === 5n) || (op === 6n) || (op === 15n) || (op === 16n)) ? nth(2n, ins) : nth(1n, ins));
        const termP = (al_bool((op === 7n)) || al_bool((op === 8n)));
        const dead1 = (
          (al_truthy(afterTerm) && ((dead === null) || (!(al_eq(head(dead), sym("unlabeled-dead"))))))
            ? cons(sym("unlabeled-dead"), dead)
            : dead
        );
        const addrM1 = (
          ((op === 15n) || (op === 16n) || (op === 17n) || (op === 47n))
            ? ((al_truthy(xaBeX64PeepLocalLblP(l)) && (!addrM.has(l))) ? mapPut(addrM, l, true) : addrM)
            : addrM
        );
        if ((numberp(l) && (l >= lo) && (l <= hi))) {
          return xaBeX64DdbIndexBs(rest, termP, allM, i64VecSet(sb, al_wrap((l - lo)), 1n), lo, hi, addrM1, dead1, tramps);
        } else {
          return xaBeX64DdbIndexBs(rest, termP, ((al_truthy(xaBeX64PeepLocalLblP(l)) && (!allM.has(l))) ? mapPut(allM, l, true) : allM), sb, lo, hi, addrM1, dead1, tramps);
        }
      }
      case 21n:
      case 60n:
      case 75n:
      {
        return xaBeX64DdbIndexBs(rest, true, allM, sb, lo, hi, addrM, (
          (al_truthy(afterTerm) && ((dead === null) || (!(al_eq(head(dead), sym("unlabeled-dead"))))))
            ? cons(sym("unlabeled-dead"), dead)
            : dead
        ), tramps);
      }
      case 51n:
      case 191n:
      {
        return xaBeX64DdbIndexBs(rest, afterTerm, allM, sb, lo, hi, addrM, dead, tramps);
      }
      default:
      {
        return xaBeX64DdbIndexBs(rest, null, allM, sb, lo, hi, addrM, (
          (al_truthy(afterTerm) && ((dead === null) || (!(al_eq(head(dead), sym("unlabeled-dead"))))))
            ? cons(sym("unlabeled-dead"), dead)
            : dead
        ), tramps);
      }
    }
  }
}

/** Marks the fixnum labels of `ks` within `lo..hi` in `sb` (the jump-table seed labels of xa-be-x64-ddb-index-bs). */
// local
/** @unique sb: !i64-vec, -> !i64-vec */
function xaBeX64DdbSeedBits(ks: unknown, sb: bigint[], lo: bigint, hi: bigint): bigint[] {
  if ((ks === null)) {
    return sb;
  } else if (al_truthy((() => {
    const k = head(ks);
    return (numberp(k) && (al_bool((k >= lo)) && al_bool((k <= hi))));
  })())) {
    return xaBeX64DdbSeedBits(tail(ks), i64VecSet(sb, al_wrap((head(ks) - lo)), 1n), lo, hi);
  } else {
    return xaBeX64DdbSeedBits(tail(ks), sb, lo, hi);
  }
}

/** xa-be-x64-ddb-unreferenced-p over the referenced set of xa-be-x64-ddb-index-bs (`sb` for `lo..hi`, else `refs`). */
export function xaBeX64DdbUnreferencedBsP(candidates: unknown, refs: unknown, sb: unknown, lo: unknown, hi: unknown): unknown {
  if ((candidates === null)) {
    return null;
  } else if (al_truthy((() => {
    const c = head(candidates);
    return al_bool((!(al_truthy((
      (numberp(c) && (c >= lo) && (c <= hi))
        ? al_bool((al_vec_ref(sb, al_wrap((c - lo))) === 1n))
        : al_bool(refs.has(c))
    )))));
  })())) {
    return true;
  } else {
    return xaBeX64DdbUnreferencedBsP(tail(candidates), refs, sb, lo, hi);
  }
}

/** If every candidate is referenced, no local block can trigger dead-block reachability. */
// local
function xaBeX64DdbUnreferencedP(candidates: unknown, refs: unknown): unknown {
  if ((candidates === null)) {
    return null;
  } else if ((!refs.has(head(candidates)))) {
    return true;
  } else {
    return xaBeX64DdbUnreferencedP(tail(candidates), refs);
  }
}

/** True if any label in `lbls` is non-local or present in `root-m` (jump-table target or address-taken handler). */
export function xaBeX64DdbRootLblsP(lbls: unknown, rootM: unknown): unknown {
  if ((lbls === null)) {
    return null;
  } else if (al_truthy((() => {
    const l = nth(1n, head(lbls));
    return (al_bool((!al_truthy(xaBeX64PeepLocalLblP(l)))) || al_bool(rootM.has(l)));
  })())) {
    return true;
  } else {
    return xaBeX64DdbRootLblsP(tail(lbls), rootM);
  }
}

/**
 * Seed BFS worklist and reachable `!map` with entry block 0 plus all non-local/data-ref/address-taken root blocks,
 * then run `xa-be-x64-ddb-bfs` directly to keep `reach` uniquely owned (`!map`).
 */
/** @unique reach: !map */
export function xaBeX64DdbSeed(blks: unknown, i: unknown, nb: unknown, rootM: unknown, l2b: unknown, work: unknown, reach: ReadonlyMap<unknown, unknown>): unknown {
  if ((i >= nb)) {
    return xaBeX64DdbBfs(blks, nb, l2b, work, reach);
  } else if (((i === 0n) || al_truthy(xaBeX64DdbRootLblsP(al_at(al_vec_ref(blks, i), 1n), rootM)))) {
    return xaBeX64DdbSeed(blks, al_wrap((i + 1n)), nb, rootM, l2b, cons(i, work), mapPut(reach, i, true));
  } else {
    return xaBeX64DdbSeed(blks, al_wrap((i + 1n)), nb, rootM, l2b, work, reach);
  }
}

/** Iterative BFS over local CFG edges computing the exact `!map` of reachable block ids. */
/** @unique reach: !map */
export function xaBeX64DdbBfs(blks: unknown, nb: unknown, l2b: unknown, work: unknown, reach: ReadonlyMap<unknown, unknown>): unknown {
  if ((work === null)) {
    return reach;
  } else {
    const bid = head(work);
    const b = al_vec_ref(blks, bid);
    return xaBeX64DdbBfsIns(al_at(b, 2n), al_at(b, 3n), al_wrap((bid + 1n)), blks, nb, l2b, tail(work), reach);
  }
}

/** Walks one block's reversed instructions pushing unseen local branch/jump targets onto BFS `work` and `!map` `reach`. */
// local
/** @unique reach: !map */
function xaBeX64DdbBfsIns(revIns: unknown, ftP: unknown, ftId: unknown, blks: unknown, nb: unknown, l2b: unknown, work: unknown, reach: ReadonlyMap<unknown, unknown>): unknown {
  if ((revIns === null)) {
    if ((al_truthy(ftP) && (ftId < nb) && (!reach.has(ftId)))) {
      return xaBeX64DdbBfs(blks, nb, l2b, cons(ftId, work), mapPut(reach, ftId, true));
    } else {
      return xaBeX64DdbBfs(blks, nb, l2b, work, reach);
    }
  } else {
    const ins = head(revIns);
    const op = head(ins);
    const tgt = (((op === 5n) || (op === 6n)) ? nth(2n, ins) : (((op === 7n) || (op === 8n)) ? nth(1n, ins) : null));
    const tbid = ((tgt === null) ? null : (l2b.get(tgt) ?? null));
    if (((!(tbid === null)) && (!reach.has(tbid)))) {
      return xaBeX64DdbBfsIns(tail(revIns), ftP, ftId, blks, nb, l2b, cons(tbid, work), mapPut(reach, tbid, true));
    } else {
      return xaBeX64DdbBfsIns(tail(revIns), ftP, ftId, blks, nb, l2b, work, reach);
    }
  }
}

/**
 * Emit reachable blocks back into a flat x86-64 IR list, keeping any bare `(51)` alignment directive
 * that `lv-split` separated immediately before a reachable block header.
 */
export function xaBeX64DdbEmit(blks: unknown, i: unknown, nb: unknown, reach: unknown, acc: unknown): unknown {
  if ((i >= nb)) {
    return reverse(acc);
  } else if (reach.has(i)) {
    const b = al_vec_ref(blks, i);
    const __th_1 = acc;
    const __th_2 = xaRevPrepend(al_at(b, 1n), __th_1);
    const __th_3 = xaRevPrepend(reverse(al_at(b, 2n)), __th_2);
    return xaBeX64DdbEmit(blks, al_wrap((i + 1n)), nb, reach, __th_3);
  } else if (((al_wrap((i + 1n)) < nb) &&
    reach.has(al_wrap((i + 1n))) &&
    al_truthy((() => {
      const b = al_vec_ref(blks, i);
      return (
        al_bool((al_at(b, 1n) === null)) &&
        (al_equal(al_at(b, 2n), [[51n]]) || al_equal(al_at(b, 2n), [[191n]]))
      );
    })()))) {
    return xaBeX64DdbEmit(blks, al_wrap((i + 1n)), nb, reach, cons(head(al_at(al_vec_ref(blks, i), 2n)), acc));
  } else {
    return xaBeX64DdbEmit(blks, al_wrap((i + 1n)), nb, reach, acc);
  }
}

/** Exclude address-taken trampoline labels and caller-supplied roots from threading. */
// local
function xaBeX64DdbPruneTramps(labels: unknown, rootM: unknown, tramps: unknown): unknown {
  if ((labels === null)) {
    return tramps;
  } else {
    const l = head(labels);
    return xaBeX64DdbPruneTramps(tail(labels), rootM, (rootM.has(l) ? mapDel(tramps, l) : tramps));
  }
}

/** Resolve local trampoline chain `L -> tramp-m[L] -> ...` with bounded fuel (safe on cycles). */
export function xaBeX64DdbResolve(lbl: unknown, trampM: unknown, fuel: unknown): unknown {
  if (((fuel <= 0n) || (!trampM.has(lbl)))) {
    return lbl;
  } else {
    const nxt = (trampM.get(lbl) ?? null);
    if (al_equal(nxt, lbl)) {
      return lbl;
    } else {
      return xaBeX64DdbResolve(nxt, trampM, al_wrap((fuel - 1n)));
    }
  }
}

/** Rewrite `(5/6 cc L)` and `(7/8 L)` through `tramp-m`, returning `(cons rewritten-ir changed-p)`. */
export function xaBeX64DdbApplyTramps(xs: unknown, trampM: unknown, chg: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return cons(reverse(acc), chg);
  } else {
    const ins = head(xs);
    const op = head(ins);
    if ((((op === 5n) || (op === 6n)) && trampM.has(nth(2n, ins)))) {
      const nt = xaBeX64DdbResolve(nth(2n, ins), trampM, 8n);
      if (al_equal(nt, nth(2n, ins))) {
        return xaBeX64DdbApplyTramps(tail(xs), trampM, chg, cons(ins, acc));
      } else {
        return xaBeX64DdbApplyTramps(tail(xs), trampM, true, cons([op, nth(1n, ins), nt], acc));
      }
    } else if ((((op === 7n) || (op === 8n)) && trampM.has(nth(1n, ins)))) {
      const nt = xaBeX64DdbResolve(nth(1n, ins), trampM, 8n);
      if (al_equal(nt, nth(1n, ins))) {
        return xaBeX64DdbApplyTramps(tail(xs), trampM, chg, cons(ins, acc));
      } else {
        return xaBeX64DdbApplyTramps(tail(xs), trampM, true, cons([op, nt], acc));
      }
    } else {
      return xaBeX64DdbApplyTramps(tail(xs), trampM, chg, cons(ins, acc));
    }
  }
}

/**
 * Thread empty local trampolines and remove unreachable local basic blocks (such as 0-indegree trampolines or dead
 * exits left after branch folding, jump threading, shrink-wrapping, or external-tailcall rewrites) so ACR CFG
 * verification sees no orphan roots and `xa-peephole-o2` leaves no dead trampoline blocks behind.
 */
export function xaBeX64DropDeadBlks(ir: unknown, ref0: unknown): unknown {
  if ((ir === null)) {
    return ir;
  } else {
    const r0 = ((ref0 === null) ? new Map() : ref0);
    const rg = xaBeX64PeepDefLblSpan(ir, 0n, 0n, null);
    const bsP = (al_bool((!(rg === null))) && al_bool((al_wrap((tail(rg) - head(rg))) <= 65535n)));
    const lo = (al_truthy(bsP) ? head(rg) : 0n);
    const hi = (al_truthy(bsP) ? tail(rg) : -1n);
    const idx = (
      al_truthy(bsP)
        ? xaBeX64DdbIndexBs(ir, null, r0, xaBeX64DdbSeedBits(((al_len(r0) === 0n) ? null : mapKeys(r0)), new Array(al_idx(al_wrap((al_wrap((hi - lo)) + 1n)))).fill(0n), lo, hi), lo, hi, r0, null, new Map())
        : xaBeX64DdbIndex(ir, null, r0, r0, null, new Map())
    );
    const tm0 = nth(3n, idx);
    const tm = ((al_len(tm0) === 0n) ? tm0 : xaBeX64DdbPruneTramps(mapKeys(tm0), nth(1n, idx), tm0));
    const tr = ((al_len(tm) === 0n) ? cons(ir, null) : xaBeX64DdbApplyTramps(ir, tm, null, null));
    const ir1 = head(tr);
    if ((!(al_truthy(tail(tr)) ||
      al_truthy((
        al_truthy(bsP)
          ? xaBeX64DdbUnreferencedBsP(nth(2n, idx), nth(0n, idx), nth(4n, idx), lo, hi)
          : xaBeX64DdbUnreferencedP(nth(2n, idx), nth(0n, idx))
      ))))) {
      return ir1;
    } else {
      const sp = xaBeX64LvSplit(ir1, null, null, 0n, null, null, null, null, null, new Map());
      const blksRaw = nth(0n, sp);
      const l2b = nth(1n, sp);
      if ((blksRaw === null)) {
        return ir1;
      } else {
        const blks = xaAirListToVec(blksRaw);
        const nb = al_len(blks);
        const reach = xaBeX64DdbSeed(blks, 0n, nb, nth(1n, idx), l2b, null, new Map());
        if ((al_len(reach) === nb)) {
          return ir1;
        } else {
          return xaBeX64DdbEmit(blks, 0n, nb, reach, null);
        }
      }
    }
  }
}

/** Hoist single-predecessor cold edge stubs into their unique target blocks and collapse exposed fallthrough branches. */
export function xaBeX64PostLvBrClean(ir: unknown, ref0: unknown, coldFirst: unknown, countedP: unknown): unknown {
  const keepLbl = ((pairp(coldFirst) && (head(coldFirst) === 0n)) ? nth(1n, coldFirst) : null);
  const bc1 = xaBeX64BrClean(ir);
  const ir1 = head(bc1);
  const cands = (al_truthy(tail(bc1)) ? xaBeX64StubCandidates(ir1, null, keepLbl, null) : null);
  const ir2 = (
    (cands === null)
      ? ir1
      : (() => {
        const sc = xaBeX64StubScan(ir1, null, new Map(), new Map(), ref0);
        const col = xaBeX64StubCollect(cands, nth(0n, sc), nth(1n, sc), nth(2n, sc), new Map(), new Map(), new Map(), new Map());
        if ((al_len(nth(0n, col)) === 0n)) {
          return ir1;
        } else {
          return head(xaBeX64BrClean(xaBeX64StubRewrite(ir1, nth(0n, col), nth(1n, col), nth(2n, col), null)));
        }
      })()
  );
  return xaBeX64DropDeadBlks(ir2, ((keepLbl === null) ? ref0 : mapPut(((ref0 === null) ? new Map() : ref0), keepLbl, true)));
}

/** Mark an 8-byte aligned range `[off .. off + n - 8]` in `used-m` for dead stack-slot store analysis. */
export function xaBeX64DssMarkSpan(off: unknown, n: unknown, usedM: unknown): unknown {
  if ((n <= 0n)) {
    return usedM;
  } else {
    return xaBeX64DssMarkSpan(al_wrap((off + 8n)), al_wrap((n - 8n)), (usedM.has(off) ? usedM : mapPut(usedM, off, true)));
  }
}

/** Mark the `[rbp - 8q]` save slot of one no-heap-regs header field `q` (`2..6`, `0` = none) in `used-m`. */
// local
function xaBeX64DssNhrQ(q: unknown, usedM: unknown): unknown {
  if (((q >= 2n) && (q <= 6n))) {
    return mapPut(usedM, al_wrap((0n - al_wrap((q << 3n)))), true);
  } else {
    return usedM;
  }
}

/**
 * Mark the `r12`/`r13` save slots a `push-i` no-heap-regs header `0x5A5A5A00 | (q12 << 4) | q13` declares: on an error
 * trap rt_restore_heap_regs reloads `r12`/`r13` from them, so their saves stay live after the epilogue reload is folded.
 */
// local
function xaBeX64DssNhrMark(h: unknown, usedM: unknown): unknown {
  if ((numberp(h) && ((h & -256n) === 1515870720n))) {
    return xaBeX64DssNhrQ((h & 15n), xaBeX64DssNhrQ(((h >> 4n) & 15n), usedM));
  } else {
    return usedM;
  }
}

/**
 * Scan IR for all read/address-taken `[rbp + off]` slots (including the no-heap-regs header save slots, see
 * xa-be-x64-dss-nhr-mark); returns `'bail` if an unaligned negative-rbp access or an `lea` targeting the raw/tmp region
 * `[safe-slot-min, gc-floor)` escapes.
 */
export function xaBeX64DssScanEx(xs: unknown, gcFloor: unknown, safeSlotMin: unknown, usedM: unknown): unknown {
  if ((xs === null)) {
    return usedM;
  } else {
    const ins = head(xs);
    const op = head(ins);
    switch (op) {
      case 20n:
      {
        return xaBeX64DssScanEx(tail(xs), gcFloor, safeSlotMin, xaBeX64DssNhrMark(nth(1n, ins), usedM));
      }
      case 2n:
      case 38n:
      case 135n:
      case 143n:
      case 245n:
      case 261n:
      {
        if ((nth(2n, ins) === 5n)) {
          const off = nth(3n, ins);
          if ((off < 0n)) {
            if ((!((off & 7n) === 0n))) {
              return sym("bail");
            } else {
              return xaBeX64DssScanEx(tail(xs), gcFloor, safeSlotMin, (usedM.has(off) ? usedM : mapPut(usedM, off, true)));
            }
          } else {
            return xaBeX64DssScanEx(tail(xs), gcFloor, safeSlotMin, usedM);
          }
        } else {
          return xaBeX64DssScanEx(tail(xs), gcFloor, safeSlotMin, usedM);
        }
      }
      case 95n:
      case 114n:
      {
        if (((nth(2n, ins) === 5n) && (nth(3n, ins) < 0n))) {
          if ((!((nth(3n, ins) & 7n) === 0n))) {
            return sym("bail");
          } else {
            return xaBeX64DssScanEx(tail(xs), gcFloor, safeSlotMin, mapPut(usedM, nth(3n, ins), true));
          }
        } else {
          return xaBeX64DssScanEx(tail(xs), gcFloor, safeSlotMin, usedM);
        }
      }
      case 81n:
      case 97n:
      case 111n:
      case 126n:
      case 134n:
      case 171n:
      {
        if (((nth(2n, ins) === 5n) && (nth(3n, ins) < 0n))) {
          if ((!((nth(3n, ins) & 7n) === 0n))) {
            return sym("bail");
          } else {
            return xaBeX64DssScanEx(tail(xs), gcFloor, safeSlotMin, xaBeX64DssMarkSpan(nth(3n, ins), 16n, usedM));
          }
        } else {
          return xaBeX64DssScanEx(tail(xs), gcFloor, safeSlotMin, usedM);
        }
      }
      case 106n:
      case 121n:
      case 127n:
      {
        if (((nth(2n, ins) === 5n) && (nth(3n, ins) < 0n))) {
          if ((!((nth(3n, ins) & 7n) === 0n))) {
            return sym("bail");
          } else {
            return xaBeX64DssScanEx(tail(xs), gcFloor, safeSlotMin, xaBeX64DssMarkSpan(nth(3n, ins), 32n, usedM));
          }
        } else {
          return xaBeX64DssScanEx(tail(xs), gcFloor, safeSlotMin, usedM);
        }
      }
      case 98n:
      case 151n:
      {
        if (((nth(1n, ins) === 5n) && (nth(2n, ins) < 0n))) {
          if ((!((nth(2n, ins) & 7n) === 0n))) {
            return sym("bail");
          } else {
            return xaBeX64DssScanEx(tail(xs), gcFloor, safeSlotMin, xaBeX64DssMarkSpan(nth(2n, ins), 16n, usedM));
          }
        } else {
          return xaBeX64DssScanEx(tail(xs), gcFloor, safeSlotMin, usedM);
        }
      }
      case 107n:
      case 122n:
      case 128n:
      {
        if (((nth(1n, ins) === 5n) && (nth(2n, ins) < 0n))) {
          if ((!((nth(2n, ins) & 7n) === 0n))) {
            return sym("bail");
          } else {
            return xaBeX64DssScanEx(tail(xs), gcFloor, safeSlotMin, xaBeX64DssMarkSpan(nth(2n, ins), 32n, usedM));
          }
        } else {
          return xaBeX64DssScanEx(tail(xs), gcFloor, safeSlotMin, usedM);
        }
      }
      case 39n:
      case 136n:
      case 144n:
      case 96n:
      case 115n:
      {
        if (((nth(1n, ins) === 5n) && (nth(2n, ins) < 0n))) {
          if ((!((nth(2n, ins) & 7n) === 0n))) {
            return sym("bail");
          } else {
            return xaBeX64DssScanEx(tail(xs), gcFloor, safeSlotMin, mapPut(usedM, nth(2n, ins), true));
          }
        } else {
          return xaBeX64DssScanEx(tail(xs), gcFloor, safeSlotMin, usedM);
        }
      }
      case 14n:
      {
        if (((nth(2n, ins) === 5n) && (nth(3n, ins) < gcFloor) && (nth(3n, ins) >= safeSlotMin))) {
          return sym("bail");
        } else {
          return xaBeX64DssScanEx(tail(xs), gcFloor, safeSlotMin, usedM);
        }
      }
      case 148n:
      {
        if (((nth(2n, ins) === 5n) || (nth(3n, ins) === 5n))) {
          return sym("bail");
        } else {
          return xaBeX64DssScanEx(tail(xs), gcFloor, safeSlotMin, usedM);
        }
      }
      case 40n:
      case 42n:
      case 44n:
      case 187n:
      case 196n:
      case 197n:
      case 120n:
      case 246n:
      case 247n:
      {
        if ((nth(2n, ins) === 5n)) {
          return sym("bail");
        } else {
          return xaBeX64DssScanEx(tail(xs), gcFloor, safeSlotMin, usedM);
        }
      }
      case 41n:
      case 43n:
      case 45n:
      case 188n:
      case 190n:
      case 248n:
      case 72n:
      case 73n:
      case 74n:
      {
        if ((nth(1n, ins) === 5n)) {
          return sym("bail");
        } else {
          return xaBeX64DssScanEx(tail(xs), gcFloor, safeSlotMin, usedM);
        }
      }
      case 210n:
      {
        if (((nth(2n, ins) === 5n) || (nth(3n, ins) === 5n))) {
          return sym("bail");
        } else {
          return xaBeX64DssScanEx(tail(xs), gcFloor, safeSlotMin, usedM);
        }
      }
      case 211n:
      {
        if (((nth(1n, ins) === 5n) || (nth(2n, ins) === 5n))) {
          return sym("bail");
        } else {
          return xaBeX64DssScanEx(tail(xs), gcFloor, safeSlotMin, usedM);
        }
      }
      default:
      {
        return xaBeX64DssScanEx(tail(xs), gcFloor, safeSlotMin, usedM);
      }
    }
  }
}

/** Backwards-compatible 2-argument dead-slot-store scanner (bails on any negative `lea [rbp+off]`). */
export function xaBeX64DssScan(xs: unknown, usedM: unknown): unknown {
  return xaBeX64DssScanEx(xs, 0n, -1000000000n, usedM);
}

/** Drop stores `(3 5 off r)` / `(142 5 off imm)` to raw/tmp slots strictly below `gc-floor` that are never read. */
export function xaBeX64DssFilter(xs: unknown, gcFloor: unknown, safeSlotMin: unknown, usedM: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const op = head(ins);
    if ((((op === 3n) || (op === 142n)) &&
      (nth(1n, ins) === 5n) &&
      al_truthy((() => {
        const off = nth(2n, ins);
        return (al_bool((off < gcFloor)) && (al_bool((off >= safeSlotMin)) && al_bool((!usedM.has(off)))));
      })()))) {
      return xaBeX64DssFilter(tail(xs), gcFloor, safeSlotMin, usedM, acc);
    } else {
      return xaBeX64DssFilter(tail(xs), gcFloor, safeSlotMin, usedM, cons(ins, acc));
    }
  }
}

/** Collect `nhr` `r12`/`r13` pinned save slots from op `20` (`push-i 0x5A5A5A..`) so intra-block DSE never drops them. */
// local
function xaBeX64DssPinScan(xs: unknown, pinM: unknown): unknown {
  if ((xs === null)) {
    return pinM;
  } else {
    const ins = head(xs);
    return xaBeX64DssPinScan(tail(xs), ((head(ins) === 20n) ? xaBeX64DssNhrMark(nth(1n, ins), pinM) : pinM));
  }
}

/** Remove slots in `[off .. off + n - 8]` from `dead-m` (an intervening load of any slot in the span keeps earlier stores live). */
// local
function xaBeX64DssDelSpan(off: unknown, n: unknown, deadM: unknown): unknown {
  if ((n <= 0n)) {
    return deadM;
  } else {
    return xaBeX64DssDelSpan(al_wrap((off + 8n)), al_wrap((n - 8n)), (deadM.has(off) ? mapDel(deadM, off) : deadM));
  }
}

/**
 * Backward straight-line intra-block DSE over safe non-GC spill slots `[safe-slot-min, gc-floor)` (caller already
 * verified via `xa-be-x64-dss-scan-ex` != `'bail` that no `rbp` address escapes or unaligned negative-rbp access exists).
 * Resets `dead-m` at every control-flow/call/trap/div boundary and excludes `pin-m` (`nhr` trap-reload slots).
 */
// local
function xaBeX64DssIntraRev(rxs: unknown, gcFloor: unknown, safeSlotMin: unknown, pinM: unknown, deadM: unknown, acc: unknown, chg: unknown): unknown {
  if ((rxs === null)) {
    return cons(acc, chg);
  } else {
    const ins = head(rxs);
    const op = head(ins);
    const rest = tail(rxs);
    switch (op) {
      case 3n:
      case 142n:
      {
        if ((nth(1n, ins) === 5n)) {
          const off = nth(2n, ins);
          if (((off < gcFloor) && (off >= safeSlotMin) && (!pinM.has(off)))) {
            if (deadM.has(off)) {
              return xaBeX64DssIntraRev(rest, gcFloor, safeSlotMin, pinM, deadM, acc, true);
            } else {
              return xaBeX64DssIntraRev(rest, gcFloor, safeSlotMin, pinM, mapPut(deadM, off, true), cons(ins, acc), chg);
            }
          } else {
            return xaBeX64DssIntraRev(rest, gcFloor, safeSlotMin, pinM, deadM, cons(ins, acc), chg);
          }
        } else {
          return xaBeX64DssIntraRev(rest, gcFloor, safeSlotMin, pinM, deadM, cons(ins, acc), chg);
        }
      }
      case 2n:
      case 38n:
      case 135n:
      case 143n:
      case 245n:
      case 261n:
      case 95n:
      case 114n:
      {
        const d1 = (((nth(2n, ins) === 5n) && deadM.has(nth(3n, ins))) ? mapDel(deadM, nth(3n, ins)) : deadM);
        return xaBeX64DssIntraRev(rest, gcFloor, safeSlotMin, pinM, d1, cons(ins, acc), chg);
      }
      case 81n:
      case 97n:
      case 111n:
      case 126n:
      case 134n:
      case 171n:
      {
        const d1 = ((nth(2n, ins) === 5n) ? xaBeX64DssDelSpan(nth(3n, ins), 16n, deadM) : deadM);
        return xaBeX64DssIntraRev(rest, gcFloor, safeSlotMin, pinM, d1, cons(ins, acc), chg);
      }
      case 106n:
      case 121n:
      case 127n:
      {
        const d1 = ((nth(2n, ins) === 5n) ? xaBeX64DssDelSpan(nth(3n, ins), 32n, deadM) : deadM);
        return xaBeX64DssIntraRev(rest, gcFloor, safeSlotMin, pinM, d1, cons(ins, acc), chg);
      }
      case 98n:
      case 151n:
      {
        const d1 = ((nth(1n, ins) === 5n) ? xaBeX64DssDelSpan(nth(2n, ins), 16n, deadM) : deadM);
        return xaBeX64DssIntraRev(rest, gcFloor, safeSlotMin, pinM, d1, cons(ins, acc), chg);
      }
      case 107n:
      case 122n:
      case 128n:
      {
        const d1 = ((nth(1n, ins) === 5n) ? xaBeX64DssDelSpan(nth(2n, ins), 32n, deadM) : deadM);
        return xaBeX64DssIntraRev(rest, gcFloor, safeSlotMin, pinM, d1, cons(ins, acc), chg);
      }
      case 39n:
      case 136n:
      case 144n:
      case 96n:
      case 115n:
      {
        const d1 = (((nth(1n, ins) === 5n) && deadM.has(nth(2n, ins))) ? mapDel(deadM, nth(2n, ins)) : deadM);
        return xaBeX64DssIntraRev(rest, gcFloor, safeSlotMin, pinM, d1, cons(ins, acc), chg);
      }
      case 0n:
      case 5n:
      case 6n:
      case 7n:
      case 8n:
      case 9n:
      case 15n:
      case 20n:
      case 21n:
      case 51n:
      case 53n:
      case 54n:
      case 55n:
      case 59n:
      case 60n:
      case 63n:
      case 64n:
      case 65n:
      case 66n:
      case 67n:
      case 68n:
      case 71n:
      case 72n:
      case 73n:
      case 74n:
      case 75n:
      case 186n:
      case 191n:
      case 238n:
      case 243n:
      case 244n:
      {
        return xaBeX64DssIntraRev(rest, gcFloor, safeSlotMin, pinM, ((al_len(deadM) === 0n) ? deadM : new Map()), cons(ins, acc), chg);
      }
      default:
      {
        return xaBeX64DssIntraRev(rest, gcFloor, safeSlotMin, pinM, deadM, cons(ins, acc), chg);
      }
    }
  }
}

/** Assigns bit indices `0..k-1` (`k <= 58`, strictly within signed 61-bit fixnum) to all safe, non-pinned, read spill slots. */
// local
function xaBeX64DssSlotBits(ks: unknown, gcFloor: unknown, safeSlotMin: unknown, pinM: unknown, idx: unknown, m: unknown): unknown {
  if ((ks === null)) {
    return cons(idx, m);
  } else if ((idx >= 58n)) {
    return cons(-1n, m);
  } else {
    const off = head(ks);
    if (((off < gcFloor) && (off >= safeSlotMin) && (!pinM.has(off)))) {
      return xaBeX64DssSlotBits(tail(ks), gcFloor, safeSlotMin, pinM, al_wrap((idx + 1n)), mapPut(m, off, idx));
    } else {
      return xaBeX64DssSlotBits(tail(ks), gcFloor, safeSlotMin, pinM, idx, m);
    }
  }
}

/** Bitmask of tracked slots in `sm` overlapping `[off .. off + n - 8]`. */
// local
function xaBeX64DssSpanMask(off: unknown, n: unknown, sm: unknown, acc: bigint): bigint {
  if ((n <= 0n)) {
    return acc;
  } else {
    const b = (sm.get(off) ?? null);
    return xaBeX64DssSpanMask(al_wrap((off + 8n)), al_wrap((n - 8n)), sm, ((b === null) ? acc : (acc | al_wrap((1n << (b & 63n))))));
  }
}

/** Bitmask of tracked spill slots READ by instruction `ins` (0 for non-rbp/non-read ops, -1 for `op 60` indirect jmp). */
// local
function xaBeX64DssInsReadMask(ins: unknown, sm: unknown): bigint {
  const op = head(ins);
  switch (op) {
    case 2n:
    case 38n:
    case 135n:
    case 143n:
    case 245n:
    case 261n:
    case 95n:
    case 114n:
    {
      if ((nth(2n, ins) === 5n)) {
        const b = (sm.get(nth(3n, ins)) ?? null);
        if ((b === null)) {
          return 0n;
        } else {
          return al_wrap((1n << (b & 63n)));
        }
      } else {
        return 0n;
      }
    }
    case 81n:
    case 97n:
    case 111n:
    case 126n:
    case 134n:
    case 171n:
    {
      if ((nth(2n, ins) === 5n)) {
        return xaBeX64DssSpanMask(nth(3n, ins), 16n, sm, 0n);
      } else {
        return 0n;
      }
    }
    case 106n:
    case 121n:
    case 127n:
    {
      if ((nth(2n, ins) === 5n)) {
        return xaBeX64DssSpanMask(nth(3n, ins), 32n, sm, 0n);
      } else {
        return 0n;
      }
    }
    case 98n:
    case 151n:
    {
      if ((nth(1n, ins) === 5n)) {
        return xaBeX64DssSpanMask(nth(2n, ins), 16n, sm, 0n);
      } else {
        return 0n;
      }
    }
    case 107n:
    case 122n:
    case 128n:
    {
      if ((nth(1n, ins) === 5n)) {
        return xaBeX64DssSpanMask(nth(2n, ins), 32n, sm, 0n);
      } else {
        return 0n;
      }
    }
    case 39n:
    case 136n:
    case 144n:
    case 96n:
    case 115n:
    {
      if ((nth(1n, ins) === 5n)) {
        const b = (sm.get(nth(2n, ins)) ?? null);
        if ((b === null)) {
          return 0n;
        } else {
          return al_wrap((1n << (b & 63n)));
        }
      } else {
        return 0n;
      }
    }
    case 60n:
    {
      return -1n;
    }
    default:
    {
      return 0n;
    }
  }
}

/** Tracked spill-slot bit WRITTEN (killed) by `(3|142 5 off ...)`, or -1. */
// local
function xaBeX64DssInsKillBit(ins: unknown, sm: unknown): bigint {
  const op = head(ins);
  if ((((op === 3n) || (op === 142n)) && (nth(1n, ins) === 5n))) {
    const b = (sm.get(nth(2n, ins)) ?? null);
    if ((b === null)) {
      return -1n;
    } else {
      return b;
    }
  } else {
    return -1n;
  }
}

/** Split flat MIR `xs` into basic blocks `(vec rev-insts succ-lbls fall-p)` and map `lbl -> bid`. */
// local
function xaBeX64DssSplit(xs: unknown, bid: bigint, curRev: unknown, lblM: unknown, blks: unknown): unknown {
  if ((xs === null)) {
    const blks1 = ((curRev === null) ? blks : cons([curRev, null, null], blks));
    return cons(xaAirListToVec(reverse(blks1)), lblM);
  } else {
    const ins = head(xs);
    const op = head(ins);
    const r1 = tail(xs);
    if ((op === 0n)) {
      const blks1 = ((curRev === null) ? blks : cons([curRev, null, true], blks));
      const nbid = ((curRev === null) ? bid : al_wrap((bid + 1n)));
      return xaBeX64DssSplit(r1, nbid, [ins], mapPut(lblM, nth(1n, ins), nbid), blks1);
    } else if (((op === 5n) || (op === 6n))) {
      return xaBeX64DssSplit(r1, al_wrap((bid + 1n)), null, lblM, cons([cons(ins, curRev), [nth(2n, ins)], true], blks));
    } else if (((op === 7n) || (op === 8n))) {
      return xaBeX64DssSplit(r1, al_wrap((bid + 1n)), null, lblM, cons([cons(ins, curRev), [nth(1n, ins)], null], blks));
    } else if (((op === 21n) || (op === 60n))) {
      return xaBeX64DssSplit(r1, al_wrap((bid + 1n)), null, lblM, cons([cons(ins, curRev), null, null], blks));
    } else {
      return xaBeX64DssSplit(r1, bid, cons(ins, curRev), lblM, blks);
    }
  }
}

/** Summarize reversed block instructions into `(cons use-mask kill-mask)` (`all-m` on indirect jmp `op 60`). */
// local
function xaBeX64DssBlkUk(rins: unknown, sm: unknown, allM: bigint, u: bigint, k: bigint): unknown {
  if ((rins === null)) {
    return cons(u, k);
  } else {
    const ins = head(rins);
    const rm = xaBeX64DssInsReadMask(ins, sm);
    const kb = xaBeX64DssInsKillBit(ins, sm);
    if ((rm < 0n)) {
      return xaBeX64DssBlkUk(tail(rins), sm, allM, allM, 0n);
    } else if ((kb >= 0n)) {
      const bm = al_wrap((1n << (kb & 63n)));
      return xaBeX64DssBlkUk(tail(rins), sm, allM, (u & (allM ^ bm)), (k | bm));
    } else if ((!(rm === 0n))) {
      return xaBeX64DssBlkUk(tail(rins), sm, allM, (u | rm), (k & (allM ^ rm)));
    } else {
      return xaBeX64DssBlkUk(tail(rins), sm, allM, u, k);
    }
  }
}

/** Compute block summary vector `#(use kill succ-bids)` for every block `0..nb-1`. */
// local
function xaBeX64DssPrep(blks: readonly unknown[], b: bigint, nb: bigint, lblM: unknown, sm: unknown, allM: bigint, acc: unknown): unknown {
  if ((b >= nb)) {
    return xaAirListToVec(reverse(acc));
  } else {
    const bk = al_vec_ref(blks, b);
    const uk = xaBeX64DssBlkUk(al_vec_ref(bk, 0n), sm, allM, 0n, 0n);
    const sb0 = ((al_truthy(al_vec_ref(bk, 2n)) && (al_wrap((b + 1n)) < nb)) ? [al_wrap((b + 1n))] : null);
    const sbs = xaBeX64DssMapSuccs(al_vec_ref(bk, 1n), lblM, sb0);
    return xaBeX64DssPrep(blks, al_wrap((b + 1n)), nb, lblM, sm, allM, cons([head(uk), tail(uk), sbs], acc));
  }
}

// local
function xaBeX64DssMapSuccs(lbls: unknown, lblM: unknown, acc: unknown): unknown {
  if ((lbls === null)) {
    return acc;
  } else {
    const id = (lblM.get(head(lbls)) ?? null);
    return xaBeX64DssMapSuccs(tail(lbls), lblM, ((id === null) ? acc : cons(id, acc)));
  }
}

/** Union live-in masks of successor block ids `sbs`. */
// local
function xaBeX64DssSuccLive(sbs: unknown, lin: unknown, acc: bigint): bigint {
  if ((sbs === null)) {
    return acc;
  } else {
    return xaBeX64DssSuccLive(tail(sbs), lin, (acc | al_vec_ref(lin, head(sbs))));
  }
}

/** One backward liveness sweep over `nb-1..0`; returns `(cons lin chg)`. */
// local
function xaBeX64DssFpSweep(sum_2: readonly unknown[], b: bigint, allM: bigint, lin: unknown, chg: unknown): unknown {
  if ((b < 0n)) {
    return cons(lin, chg);
  } else {
    const sb = al_vec_ref(sum_2, b);
    const lo = xaBeX64DssSuccLive(al_vec_ref(sb, 2n), lin, 0n);
    const nv = (al_vec_ref(sb, 0n) | (lo & (allM ^ al_vec_ref(sb, 1n))));
    const ov = al_vec_ref(lin, b);
    if ((nv === ov)) {
      return xaBeX64DssFpSweep(sum_2, al_wrap((b - 1n)), allM, lin, chg);
    } else {
      return xaBeX64DssFpSweep(sum_2, al_wrap((b - 1n)), allM, i64VecSet(lin, b, nv), true);
    }
  }
}

/** Fail closed (`nil`) if backward liveness has not converged within `rounds` iterations. */
// local
function xaBeX64DssFp(sum_2: readonly unknown[], nb: bigint, allM: bigint, rounds: bigint, lin: unknown): unknown {
  if ((rounds <= 0n)) {
    return null;
  } else {
    const r = xaBeX64DssFpSweep(sum_2, al_wrap((nb - 1n)), allM, lin, null);
    if (al_truthy(tail(r))) {
      return xaBeX64DssFp(sum_2, nb, allM, al_wrap((rounds - 1n)), head(r));
    } else {
      return head(r);
    }
  }
}

/** Filter one block backward using exact `live` bitmask; returns `(cons fwd-insts chg)`. */
// local
function xaBeX64DssFiltBlk(rins: unknown, sm: unknown, allM: bigint, live: bigint, acc: unknown, chg: unknown): unknown {
  if ((rins === null)) {
    return cons(acc, chg);
  } else {
    const ins = head(rins);
    const rm = xaBeX64DssInsReadMask(ins, sm);
    const kb = xaBeX64DssInsKillBit(ins, sm);
    if ((rm < 0n)) {
      return xaBeX64DssFiltBlk(tail(rins), sm, allM, allM, cons(ins, acc), chg);
    } else if ((kb >= 0n)) {
      const bm = al_wrap((1n << (kb & 63n)));
      if (((live & bm) === 0n)) {
        return xaBeX64DssFiltBlk(tail(rins), sm, allM, live, acc, true);
      } else {
        return xaBeX64DssFiltBlk(tail(rins), sm, allM, (live & (allM ^ bm)), cons(ins, acc), chg);
      }
    } else if ((!(rm === 0n))) {
      return xaBeX64DssFiltBlk(tail(rins), sm, allM, (live | rm), cons(ins, acc), chg);
    } else {
      return xaBeX64DssFiltBlk(tail(rins), sm, allM, live, cons(ins, acc), chg);
    }
  }
}

// local
function xaBeX64DssRebuild(blks: readonly unknown[], sum_2: readonly unknown[], b: bigint, sm: unknown, allM: bigint, lin: unknown, acc: unknown, chg: unknown): unknown {
  if ((b < 0n)) {
    return cons(acc, chg);
  } else {
    const lo = xaBeX64DssSuccLive(al_vec_ref(al_vec_ref(sum_2, b), 2n), lin, 0n);
    const r = xaBeX64DssFiltBlk(al_vec_ref(al_vec_ref(blks, b), 0n), sm, allM, lo, acc, chg);
    return xaBeX64DssRebuild(blks, sum_2, al_wrap((b - 1n)), sm, allM, lin, head(r), tail(r));
  }
}

/** True when any string operand of `args` is a local label defined in `lbl-m`. */
// local
function xaBeX64DssArgsRefLblP(args: unknown, lblM: unknown): unknown {
  if ((args === null)) {
    return null;
  } else if ((stringp(head(args)) && lblM.has(head(args)))) {
    return true;
  } else {
    return xaBeX64DssArgsRefLblP(tail(args), lblM);
  }
}

/**
 * True when any non-label/non-branch instruction in `xs` references a local label in `lbl-m`
 * (e.g. `h.catch.enter` taking a handler label via `op 15` or local continuations; indirect jump tables use `op 60`)
 * or updates the catch stack (`op 71` `mov gs:[208], r`).
 */
// local
function xaBeX64DssHasAddrLblP(xs: unknown, lblM: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((op === 0n) || (op === 5n) || (op === 6n) || (op === 7n) || (op === 8n))) {
      return xaBeX64DssHasAddrLblP(tail(xs), lblM);
    } else if ((((op === 71n) && (nth(1n, ins) === 208n)) ||
      (((op === 15n) || (op === 16n)) && lblM.has(nth(2n, ins))) ||
      (((op === 17n) || (op === 47n)) && (lblM.has(nth(1n, ins)) || lblM.has(nth(2n, ins)))) ||
      al_truthy(xaBeX64DssArgsRefLblP(tail(ins), lblM)))) {
      return true;
    } else {
      return xaBeX64DssHasAddrLblP(tail(xs), lblM);
    }
  }
}

/**
 * Run cross-block backward spill-slot DSE when <= 58 tracked slots exist and no local label has its address taken
 * (failing closed to intra-block DSE on catch handlers / jump tables / non-convergent CFGs).
 */
// local
function xaBeX64DssCfg(ir: unknown, gcFloor: unknown, safeSlotMin: unknown, usedM: unknown, pinM: unknown): unknown {
  const sb = xaBeX64DssSlotBits(mapKeys(usedM), gcFloor, safeSlotMin, pinM, 0n, new Map());
  const k = head(sb);
  const sm = tail(sb);
  if ((k <= 0n)) {
    const r = xaBeX64DssIntraRev(reverse(ir), gcFloor, safeSlotMin, pinM, new Map(), null, null);
    if (al_truthy(tail(r))) {
      return head(r);
    } else {
      return ir;
    }
  } else {
    const allM = al_wrap((al_wrap((1n << (k & 63n))) - 1n));
    const sp = xaBeX64DssSplit(ir, 0n, null, new Map(), null);
    const blks = head(sp);
    const lblM = tail(sp);
    const nb = al_len(blks);
    if (al_truthy(xaBeX64DssHasAddrLblP(ir, lblM))) {
      const r = xaBeX64DssIntraRev(reverse(ir), gcFloor, safeSlotMin, pinM, new Map(), null, null);
      if (al_truthy(tail(r))) {
        return head(r);
      } else {
        return ir;
      }
    } else {
      const sum_2 = xaBeX64DssPrep(blks, 0n, nb, lblM, sm, allM, null);
      const lin = xaBeX64DssFp(sum_2, nb, allM, 32n, new Array(al_idx(nb)).fill(0n));
      if ((lin === null)) {
        const r = xaBeX64DssIntraRev(reverse(ir), gcFloor, safeSlotMin, pinM, new Map(), null, null);
        if (al_truthy(tail(r))) {
          return head(r);
        } else {
          return ir;
        }
      } else {
        const res = xaBeX64DssRebuild(blks, sum_2, al_wrap((nb - 1n)), sm, allM, lin, null, null);
        if (al_truthy(tail(res))) {
          return head(res);
        } else {
          return ir;
        }
      }
    }
  }
}

/**
 * Eliminate dead stores to non-GC raw/scratch stack slots (`off < gc-floor`, `off >= safe-slot-min`):
 * globally unread slots + cross-block backward liveness DSE (fallback: intra-block when > 58 spill slots or catch/addr label).
 */
export function xaBeX64DeadSlotStores(ir: unknown, fr: unknown, safeSlotMin: unknown, hasFpGetP: unknown): unknown {
  const gcFloor = (
    al_truthy(xaBeX64FrCountedP(fr))
      ? al_wrap((-8n - al_wrap((8n * xaBeX64FrNTot(fr)))))
      : al_wrap((-8n - al_wrap((8n * xaListLen(xaBeX64FrSavedRawOffs(fr))))))
  );
  if ((al_truthy(hasFpGetP) ||
    al_truthy(xaBeX64FrFramelessP(fr)) ||
    (safeSlotMin >= gcFloor) ||
    (al_wrap((0n - xaBeX64FrTotBytes(fr))) >= gcFloor))) {
    return ir;
  } else {
    const usedM = xaBeX64DssScanEx(ir, gcFloor, safeSlotMin, new Map());
    if (al_eq(usedM, sym("bail"))) {
      return ir;
    } else {
      const ir1 = (
        al_truthy(xaBeX64DssAnyDeadP(ir, gcFloor, safeSlotMin, usedM))
          ? xaBeX64DssFilter(ir, gcFloor, safeSlotMin, usedM, null)
          : ir
      );
      const pinM = xaBeX64DssPinScan(ir1, new Map());
      return xaBeX64DssCfg(ir1, gcFloor, safeSlotMin, usedM, pinM);
    }
  }
}

/** True when some store of `xs` is one `xa-be-x64-dss-filter` drops (so a function without any keeps its list). */
export function xaBeX64DssAnyDeadP(xs: unknown, gcFloor: unknown, safeSlotMin: unknown, usedM: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_truthy((() => {
    const ins = head(xs);
    const op = head(ins);
    return (
      ((op === 3n) || (op === 142n))
        ? (
          (nth(1n, ins) === 5n)
            ? (() => {
              const off = nth(2n, ins);
              return (al_bool((off < gcFloor)) && (al_bool((off >= safeSlotMin)) && al_bool((!usedM.has(off)))));
            })()
            : null
        )
        : null
    );
  })())) {
    return true;
  } else {
    return xaBeX64DssAnyDeadP(tail(xs), gcFloor, safeSlotMin, usedM);
  }
}

/** Drop every key `off` of `sm` whose 8-byte slot `[off, off+8)` overlaps `[d, d+w)`. */
// local
function xaBeX64NtsKillOv(ks: unknown, d: unknown, w: unknown, sm: unknown): unknown {
  if ((ks === null)) {
    return sm;
  } else {
    const off = head(ks);
    return xaBeX64NtsKillOv(tail(ks), d, w, (((d < al_wrap((off + 8n))) && (off < al_wrap((d + w)))) ? mapDel(sm, off) : sm));
  }
}

/**
 * Prove which dedicated scratch slots in `safe-m` are never upward-exposed in any block, never aliased by an `rbp`
 * escape `< gc-floor`, and never touched by narrow/FP/vector `rbp` ops. Returns the surviving slot map.
 */
// local
function xaBeX64NtsScan(xs: unknown, gcFloor: unknown, safeM: unknown, wrM: unknown): unknown {
  if (((xs === null) || (al_len(safeM) === 0n))) {
    return safeM;
  } else {
    const ins = head(xs);
    const op = head(ins);
    const r1 = tail(xs);
    switch (op) {
      case 0n:
      case 7n:
      case 8n:
      case 21n:
      case 60n:
      case 75n:
      {
        return xaBeX64NtsScan(r1, gcFloor, safeM, new Map());
      }
      case 1n:
      {
        if ((((nth(2n, ins) === 5n) && (!(nth(1n, ins) === 4n))) ||
          ((nth(2n, ins) === 4n) && (!(nth(1n, ins) === 5n))))) {
          return new Map();
        } else {
          return xaBeX64NtsScan(r1, gcFloor, safeM, wrM);
        }
      }
      case 3n:
      case 142n:
      {
        if ((nth(1n, ins) === 5n)) {
          const d = nth(2n, ins);
          if ((((d & 7n) === 0n) && safeM.has(d))) {
            return xaBeX64NtsScan(r1, gcFloor, safeM, mapPut(wrM, d, true));
          } else {
            return xaBeX64NtsScan(r1, gcFloor, xaBeX64NtsKillOv(mapKeys(safeM), d, 8n, safeM), wrM);
          }
        } else {
          return xaBeX64NtsScan(r1, gcFloor, safeM, wrM);
        }
      }
      case 2n:
      {
        if ((nth(2n, ins) === 5n)) {
          const d = nth(3n, ins);
          if ((!((d & 7n) === 0n))) {
            return xaBeX64NtsScan(r1, gcFloor, xaBeX64NtsKillOv(mapKeys(safeM), d, 8n, safeM), wrM);
          } else if ((safeM.has(d) && (!wrM.has(d)))) {
            return xaBeX64NtsScan(r1, gcFloor, mapDel(safeM, d), wrM);
          } else {
            return xaBeX64NtsScan(r1, gcFloor, safeM, wrM);
          }
        } else {
          return xaBeX64NtsScan(r1, gcFloor, safeM, wrM);
        }
      }
      case 38n:
      case 95n:
      case 114n:
      case 135n:
      case 143n:
      case 245n:
      case 261n:
      {
        if ((nth(2n, ins) === 5n)) {
          return xaBeX64NtsScan(r1, gcFloor, xaBeX64NtsKillOv(mapKeys(safeM), nth(3n, ins), 8n, safeM), wrM);
        } else {
          return xaBeX64NtsScan(r1, gcFloor, safeM, wrM);
        }
      }
      case 39n:
      case 96n:
      case 115n:
      case 136n:
      case 144n:
      {
        if ((nth(1n, ins) === 5n)) {
          return xaBeX64NtsScan(r1, gcFloor, xaBeX64NtsKillOv(mapKeys(safeM), nth(2n, ins), 8n, safeM), wrM);
        } else {
          return xaBeX64NtsScan(r1, gcFloor, safeM, wrM);
        }
      }
      case 81n:
      case 97n:
      case 111n:
      case 126n:
      case 134n:
      case 171n:
      {
        if ((nth(2n, ins) === 5n)) {
          return xaBeX64NtsScan(r1, gcFloor, xaBeX64NtsKillOv(mapKeys(safeM), nth(3n, ins), 16n, safeM), wrM);
        } else {
          return xaBeX64NtsScan(r1, gcFloor, safeM, wrM);
        }
      }
      case 98n:
      case 151n:
      {
        if ((nth(1n, ins) === 5n)) {
          return xaBeX64NtsScan(r1, gcFloor, xaBeX64NtsKillOv(mapKeys(safeM), nth(2n, ins), 16n, safeM), wrM);
        } else {
          return xaBeX64NtsScan(r1, gcFloor, safeM, wrM);
        }
      }
      case 106n:
      case 121n:
      case 127n:
      {
        if ((nth(2n, ins) === 5n)) {
          return xaBeX64NtsScan(r1, gcFloor, xaBeX64NtsKillOv(mapKeys(safeM), nth(3n, ins), 32n, safeM), wrM);
        } else {
          return xaBeX64NtsScan(r1, gcFloor, safeM, wrM);
        }
      }
      case 107n:
      case 122n:
      case 128n:
      {
        if ((nth(1n, ins) === 5n)) {
          return xaBeX64NtsScan(r1, gcFloor, xaBeX64NtsKillOv(mapKeys(safeM), nth(2n, ins), 32n, safeM), wrM);
        } else {
          return xaBeX64NtsScan(r1, gcFloor, safeM, wrM);
        }
      }
      case 14n:
      {
        if (((nth(2n, ins) === 4n) ||
          ((nth(2n, ins) === 5n) && ((!(numberp(nth(3n, ins)))) || (nth(3n, ins) < gcFloor))))) {
          return new Map();
        } else {
          return xaBeX64NtsScan(r1, gcFloor, safeM, wrM);
        }
      }
      case 148n:
      {
        if (((nth(2n, ins) === 5n) || (nth(3n, ins) === 5n) || (nth(2n, ins) === 4n))) {
          return new Map();
        } else {
          return xaBeX64NtsScan(r1, gcFloor, safeM, wrM);
        }
      }
      case 40n:
      case 42n:
      case 44n:
      case 120n:
      case 187n:
      case 196n:
      case 197n:
      case 210n:
      case 246n:
      case 247n:
      {
        if (((nth(2n, ins) === 5n) || (nth(3n, ins) === 5n))) {
          return new Map();
        } else {
          return xaBeX64NtsScan(r1, gcFloor, safeM, wrM);
        }
      }
      case 41n:
      case 43n:
      case 45n:
      case 72n:
      case 73n:
      case 74n:
      case 188n:
      case 190n:
      case 211n:
      case 248n:
      {
        if (((nth(1n, ins) === 5n) || (nth(2n, ins) === 5n))) {
          return new Map();
        } else {
          return xaBeX64NtsScan(r1, gcFloor, safeM, wrM);
        }
      }
      default:
      {
        return xaBeX64NtsScan(r1, gcFloor, safeM, wrM);
      }
    }
  }
}

/**
 * True when `ins` is a straight-line op inside a no-op `(3 5 off r) ... (2 r 5 off)` bracket that neither writes `r`
 * nor reads/writes `[rbp+off]` nor transfers control.
 */
// local
function xaBeX64NtsMidOkP(ins: unknown, off: unknown, r: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case 10n:
    case 13n:
    case 22n:
    case 28n:
    case 263n:
    case 50n:
    case 51n:
    case 79n:
    case 94n:
    case 95n:
    case 114n:
    case 152n:
    case 168n:
    case 191n:
    {
      return true;
    }
    case 96n:
    case 115n:
    {
      return al_bool((!(nth(1n, ins) === 5n)));
    }
    case 1n:
    case 4n:
    case 11n:
    case 12n:
    case 14n:
    case 15n:
    case 16n:
    case 23n:
    case 24n:
    case 25n:
    case 26n:
    case 27n:
    case 31n:
    case 32n:
    case 33n:
    case 34n:
    case 35n:
    case 36n:
    case 37n:
    case 38n:
    case 40n:
    case 42n:
    case 44n:
    case 56n:
    case 61n:
    case 62n:
    case 69n:
    case 70n:
    case 77n:
    case 78n:
    case 120n:
    case 135n:
    case 137n:
    case 138n:
    case 139n:
    case 141n:
    case 143n:
    case 148n:
    case 163n:
    case 183n:
    case 187n:
    case 189n:
    case 207n:
    case 245n:
    case 246n:
    case 247n:
    case 261n:
    {
      const d = nth(1n, ins);
      return (al_bool((!(d === r))) && al_bool((!(d === 5n))));
    }
    case 2n:
    {
      const d = nth(1n, ins);
      return (
        al_bool((!(d === r))) &&
        (
          al_bool((!(d === 5n))) &&
          (al_bool((!(nth(2n, ins) === 5n))) || al_bool((!(nth(3n, ins) === off))))
        )
      );
    }
    case 76n:
    case 140n:
    case 145n:
    {
      const d = nth(2n, ins);
      return (al_bool((!(d === r))) && al_bool((!(d === 5n))));
    }
    default:
    {
      return null;
    }
  }
}

/** True when `[rbp+off]` (already proven non-live-in to every block) has no read before overwrite/block-end in `xs`. */
// local
function xaBeX64NtsAfterDeadP(off: unknown, xs: unknown, fuel: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else if ((fuel <= 0n)) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((op === 0n) || (op === 7n) || (op === 8n) || (op === 21n) || (op === 60n) || (op === 75n))) {
      return true;
    } else if ((((op === 3n) || (op === 142n)) && (nth(1n, ins) === 5n) && (nth(2n, ins) === off))) {
      return true;
    } else if (((op === 2n) && (nth(2n, ins) === 5n) && (nth(3n, ins) === off))) {
      return null;
    } else {
      return xaBeX64NtsAfterDeadP(off, tail(xs), al_wrap((fuel - 1n)));
    }
  }
}

/** Match `(3 5 off r); M[0..16]; (2 r 5 off)` where `M` never writes `r` and `off` is dead after the reload. */
// local
function xaBeX64NtsMatch(xs: unknown, off: unknown, r: unknown, rem: unknown, revMid: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if (al_truthy((() => {
    const ins = head(xs);
    return (
      al_bool((head(ins) === 2n)) &&
      (
        al_bool((nth(1n, ins) === r)) &&
        (al_bool((nth(2n, ins) === 5n)) && al_bool((nth(3n, ins) === off)))
      )
    );
  })())) {
    if (al_truthy(xaBeX64NtsAfterDeadP(off, tail(xs), 64n))) {
      return cons(reverse(revMid), tail(xs));
    } else {
      return null;
    }
  } else if (((rem <= 0n) || (!(al_truthy(xaBeX64NtsMidOkP(head(xs), off, r)))))) {
    return null;
  } else {
    return xaBeX64NtsMatch(tail(xs), off, r, al_wrap((rem - 1n)), cons(head(xs), revMid));
  }
}

/** Bitmask of GPRs written by `ins` (used to detect whether `r` was already defined earlier in the function). */
// local
function xaBeX64NtsDefBit(ins: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case 1n:
    case 2n:
    case 4n:
    case 11n:
    case 12n:
    case 14n:
    case 15n:
    case 16n:
    case 19n:
    case 23n:
    case 24n:
    case 25n:
    case 26n:
    case 27n:
    case 29n:
    case 30n:
    case 31n:
    case 32n:
    case 33n:
    case 34n:
    case 35n:
    case 36n:
    case 37n:
    case 38n:
    case 40n:
    case 42n:
    case 44n:
    case 56n:
    case 57n:
    case 58n:
    case 61n:
    case 62n:
    case 67n:
    case 69n:
    case 70n:
    case 77n:
    case 78n:
    case 80n:
    case 84n:
    case 93n:
    case 120n:
    case 132n:
    case 135n:
    case 137n:
    case 138n:
    case 139n:
    case 141n:
    case 143n:
    case 148n:
    case 163n:
    case 183n:
    case 187n:
    case 189n:
    case 207n:
    case 245n:
    case 246n:
    case 247n:
    case 261n:
    {
      const d = nth(1n, ins);
      if ((numberp(d) && (d >= 0n) && (d <= 15n))) {
        return al_wrap((1n << (d & 63n)));
      } else {
        return 0n;
      }
    }
    case 76n:
    case 140n:
    case 145n:
    {
      const d = nth(2n, ins);
      if ((numberp(d) && (d >= 0n) && (d <= 15n))) {
        return al_wrap((1n << (d & 63n)));
      } else {
        return 0n;
      }
    }
    case 9n:
    case 59n:
    {
      return 1n;
    }
    default:
    {
      return 0n;
    }
  }
}

/**
 * Rewrite `xs`, dropping every matched no-op temp-save/restore bracket over `safe-m` for a register `r` not yet
 * defined earlier in the function (preventing fake live-on-entry reads of uninitialized caller-saved GPRs).
 */
// local
function xaBeX64NtsRw(xs: unknown, safeM: unknown, defM: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    if (((head(ins) === 3n) &&
      (nth(1n, ins) === 5n) &&
      safeM.has(nth(2n, ins)) &&
      (!(nth(3n, ins) === 4n)) &&
      (!(nth(3n, ins) === 5n)) &&
      ((defM & al_wrap((1n << (nth(3n, ins) & 63n)))) === 0n))) {
      const hit = xaBeX64NtsMatch(tail(xs), nth(2n, ins), nth(3n, ins), 16n, null);
      if ((hit === null)) {
        return xaBeX64NtsRw(tail(xs), safeM, defM, cons(ins, acc));
      } else {
        return xaBeX64NtsRw(tail(hit), safeM, defM, xaRevPrepend(head(hit), acc));
      }
    } else {
      return xaBeX64NtsRw(tail(xs), safeM, (defM | xaBeX64NtsDefBit(ins)), cons(ins, acc));
    }
  }
}

/** Record aligned scratch slot `off` in `m` when it lies strictly below `gc-floor` and at or above `safe-slot-min`. */
// local
function xaBeX64NtsAddSlot(m: unknown, off: unknown, gcFloor: unknown, safeSlotMin: unknown): unknown {
  if ((numberp(off) && (off < gcFloor) && (off >= safeSlotMin) && ((off & 7n) === 0n))) {
    return mapPut(m, off, true);
  } else {
    return m;
  }
}

/**
 * Eliminate post-liveness no-op scratch-slot save/restore brackets `(3 5 tmp r); M; (2 r 5 tmp)` whose body `M`
 * never modifies `r` (e.g. after peephole forwarding + liveness DCE deleted all scratch writes to `r`), so dead
 * uninitialized caller-saved GPRs are never falsely kept live-on-entry.
 */
export function xaBeX64DropNoopTmpsave(ir: unknown, fr: unknown, safeSlotMin: unknown, hasFpGetP: unknown): unknown {
  const gcFloor = (al_truthy(xaBeX64FrCountedP(fr)) ? al_wrap((-8n - al_wrap((8n * xaBeX64FrNTot(fr))))) : -8n);
  if (((ir === null) ||
    al_truthy(hasFpGetP) ||
    al_truthy(xaBeX64FrFramelessP(fr)) ||
    (safeSlotMin >= gcFloor) ||
    (al_wrap((0n - xaBeX64FrTotBytes(fr))) >= gcFloor))) {
    return ir;
  } else {
    const m0 = xaBeX64NtsAddSlot(new Map(), xaBeX64FrTmp0(fr), gcFloor, safeSlotMin);
    const m1 = xaBeX64NtsAddSlot(m0, xaBeX64FrTmp1(fr), gcFloor, safeSlotMin);
    const m2 = xaBeX64NtsAddSlot(m1, xaBeX64FrTmp2(fr), gcFloor, safeSlotMin);
    const m3 = xaBeX64NtsAddSlot(m2, xaBeX64FrTmp3(fr), gcFloor, safeSlotMin);
    if ((al_len(m3) === 0n)) {
      return ir;
    } else {
      const safeM = xaBeX64NtsScan(ir, gcFloor, m3, new Map());
      if ((al_len(safeM) === 0n)) {
        return ir;
      } else {
        return xaBeX64NtsRw(ir, safeM, 0n, null);
      }
    }
  }
}

/** Drop every lea fact `(d . (s . disp))` of alist `lm` that defines or reads register `r`. */
export function xaBeX64LcseKill(lm: unknown, r: unknown, acc: unknown): unknown {
  if ((lm === null)) {
    return acc;
  } else if (((head(head(lm)) === r) || (head(tail(head(lm))) === r))) {
    return xaBeX64LcseKill(tail(lm), r, acc);
  } else {
    return xaBeX64LcseKill(tail(lm), r, cons(head(lm), acc));
  }
}

/**
 * One pre-scan for the post-forward passes: returns `(list has-align16 lea-cse-worth jmp-targets)`, where
 * lea-cse-worth is true once `n` register-based `lea d, [s + disp]` (d != s, the only shape `xa-be-x64-lea-cse`
 * drops) have been seen and jmp-targets maps every label an unconditional `(7 L)` targets.
 */
export function xaBeX64LlPrescan(xs: unknown, n: unknown, a16: unknown, jm: unknown): unknown {
  if ((xs === null)) {
    return [a16, al_bool((n <= 0n)), jm];
  } else {
    const ins = head(xs);
    const op = head(ins);
    if ((op === 7n)) {
      return xaBeX64LlPrescan(tail(xs), n, a16, mapPut(jm, nth(1n, ins), true));
    } else if (((op === 51n) || (op === 191n))) {
      return xaBeX64LlPrescan(tail(xs), n, true, jm);
    } else if (((op === 14n) &&
      (!(nth(1n, ins) === nth(2n, ins))) &&
      (!(nth(2n, ins) === 4n)) &&
      (!(nth(2n, ins) === 5n)))) {
      return xaBeX64LlPrescan(tail(xs), al_wrap((n - 1n)), a16, jm);
    } else {
      return xaBeX64LlPrescan(tail(xs), n, a16, jm);
    }
  }
}

/**
 * Forward redundant-`lea` elimination over the peepholed IR: `lea d, [s + disp]` is dropped when d already holds
 * exactly s + disp (the same lea executed earlier on every path, with neither d nor s written since). Facts survive
 * fallthrough-only labels and the fallthrough of a jcc, and are dropped at referenced labels, unconditional
 * transfers, calls and any instruction whose GPR writes are not known exactly.
 */
export function xaBeX64LeaCse(xs: unknown, ref: unknown, lm: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const op = head(ins);
    const r1 = tail(xs);
    if (((op === 1n) || (op === 2n) || (op === 4n))) {
      return xaBeX64LeaCse(r1, ref, ((lm === null) ? lm : xaBeX64LcseKill(lm, nth(1n, ins), null)), cons(ins, acc));
    } else if ((op === 3n)) {
      return xaBeX64LeaCse(r1, ref, lm, cons(ins, acc));
    } else if ((op === 0n)) {
      return xaBeX64LeaCse(r1, ref, ((ref.has(nth(1n, ins)) || (!(al_truthy(xaBeX64PeepLocalLblP(nth(1n, ins)))))) ? null : lm), cons(ins, acc));
    } else if (al_truthy((() => {
      switch (op) {
        case 5n:
        case 6n:
        case 10n:
        case 13n:
        case 22n:
        case 28n:
        case 263n:
        case 51n:
        case 191n:
        case 91n:
        {
          return true;
        }
        default:
        {
          return null;
        }
      }
    })())) {
      return xaBeX64LeaCse(r1, ref, lm, cons(ins, acc));
    } else if ((op === 14n)) {
      const d = nth(1n, ins);
      const b = nth(2n, ins);
      const disp = nth(3n, ins);
      if (((!(d === b)) &&
        (!(b === 4n)) &&
        (!(b === 5n)) &&
        al_truthy((() => {
          const h = xaBeX64PeepAlGet(d, lm);
          return (pairp(h) && (al_bool((head(h) === b)) && al_equal(tail(h), disp)));
        })()))) {
        return xaBeX64LeaCse(r1, ref, lm, acc);
      } else if (((d === b) || (b === 4n) || (b === 5n) || (d === 4n) || (d === 5n))) {
        return xaBeX64LeaCse(r1, ref, xaBeX64LcseKill(lm, d, null), cons(ins, acc));
      } else {
        return xaBeX64LeaCse(r1, ref, cons(cons(d, cons(b, disp)), xaBeX64LcseKill(lm, d, null)), cons(ins, acc));
      }
    } else if (al_truthy((() => {
      switch (op) {
        case 39n:
        case 41n:
        case 43n:
        case 45n:
        case 188n:
        case 190n:
        case 248n:
        case 71n:
        case 96n:
        case 98n:
        case 107n:
        case 115n:
        case 122n:
        case 128n:
        case 136n:
        case 142n:
        case 144n:
        case 150n:
        case 151n:
        {
          return true;
        }
        default:
        {
          return null;
        }
      }
    })())) {
      return xaBeX64LeaCse(r1, ref, lm, cons(ins, acc));
    } else if ((al_truthy(xaBeX64PeepSingleGprDefP(op)) || (op === 163n))) {
      return xaBeX64LeaCse(r1, ref, ((lm === null) ? lm : xaBeX64LcseKill(lm, nth(1n, ins), null)), cons(ins, acc));
    } else if (((op === 76n) || (op === 140n) || (op === 145n))) {
      return xaBeX64LeaCse(r1, ref, ((lm === null) ? lm : xaBeX64LcseKill(lm, nth(2n, ins), null)), cons(ins, acc));
    } else if (al_truthy((() => {
      switch (op) {
        case 79n:
        case 81n:
        case 82n:
        case 83n:
        case 85n:
        case 86n:
        case 87n:
        case 88n:
        case 89n:
        case 90n:
        case 92n:
        case 94n:
        case 95n:
        case 97n:
        case 99n:
        case 100n:
        case 101n:
        case 102n:
        case 105n:
        case 106n:
        case 108n:
        case 109n:
        case 110n:
        case 111n:
        case 112n:
        case 113n:
        case 114n:
        case 116n:
        case 117n:
        case 118n:
        case 119n:
        case 121n:
        case 123n:
        case 124n:
        case 125n:
        case 126n:
        case 127n:
        case 129n:
        case 130n:
        case 131n:
        case 133n:
        case 134n:
        case 152n:
        case 153n:
        case 154n:
        case 155n:
        case 156n:
        case 157n:
        case 158n:
        case 159n:
        case 160n:
        case 161n:
        case 162n:
        case 164n:
        case 165n:
        case 166n:
        case 167n:
        case 168n:
        case 169n:
        case 170n:
        case 171n:
        case 172n:
        case 173n:
        case 174n:
        case 175n:
        case 176n:
        case 179n:
        case 180n:
        case 181n:
        case 184n:
        case 185n:
        case 192n:
        case 193n:
        case 194n:
        case 195n:
        case 196n:
        case 197n:
        case 198n:
        case 199n:
        case 200n:
        case 201n:
        case 202n:
        case 203n:
        case 204n:
        case 205n:
        case 206n:
        case 208n:
        case 209n:
        case 210n:
        case 211n:
        case 212n:
        case 213n:
        case 214n:
        case 215n:
        case 216n:
        case 217n:
        case 218n:
        case 219n:
        case 220n:
        case 221n:
        case 222n:
        case 223n:
        case 224n:
        case 225n:
        case 226n:
        case 262n:
        case 264n:
        case 265n:
        {
          return true;
        }
        default:
        {
          return null;
        }
      }
    })())) {
      return xaBeX64LeaCse(r1, ref, lm, cons(ins, acc));
    } else {
      return xaBeX64LeaCse(r1, ref, null, cons(ins, acc));
    }
  }
}

/** True for the condition codes `xa-be-x64-invert-cc` accepts (integer and overflow/sign flags; never parity). */
export function xaBeX64InvertibleCcP(cc: unknown): unknown {
  return (
    stringp(cc) &&
    (
      al_equal(cc, "e") ||
      (
        al_equal(cc, "ne") ||
        (
          al_equal(cc, "l") ||
          (
            al_equal(cc, "ge") ||
            (
              al_equal(cc, "le") ||
              (
                al_equal(cc, "g") ||
                (
                  al_equal(cc, "b") ||
                  (
                    al_equal(cc, "ae") ||
                    (
                      al_equal(cc, "be") ||
                      (
                        al_equal(cc, "a") ||
                        (al_equal(cc, "o") || (al_equal(cc, "no") || (al_equal(cc, "s") || al_equal(cc, "ns"))))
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
 * True for straight-line ops a moved or duplicated loop test or return block may contain: anything but a label,
 * branch, call, return, pause, syscall, data or alignment directive.
 */
export function xaBeX64RotPlainOpP(op: unknown): unknown {
  switch (op) {
    case 0n:
    case 5n:
    case 6n:
    case 7n:
    case 8n:
    case 9n:
    case 21n:
    case 46n:
    case 47n:
    case 48n:
    case 49n:
    case 50n:
    case 51n:
    case 191n:
    case 53n:
    case 59n:
    case 60n:
    case 75n:
    case 186n:
    {
      return null;
    }
    default:
    {
      return true;
    }
  }
}

/**
 * Parse a loop-header test right after its label: 1..12 straight-line instructions, one `(5 cc E)` exit with an
 * invertible integer cc to a local label, then the body's local label `(0 B1)`. Returns
 * `(list rev-code cc E B1 rest)` (rest follows the `(0 B1)`), or nil.
 */
export function xaBeX64RotHdr(xs: unknown, k: unknown, acc: unknown): unknown {
  if (((xs === null) || (k > 12n))) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((op === 5n) &&
      (k > 0n) &&
      al_truthy(xaBeX64InvertibleCcP(nth(1n, ins))) &&
      al_truthy(xaBeX64PeepLocalLblP(nth(2n, ins))) &&
      pairp(tail(xs)) &&
      (head(head(tail(xs))) === 0n) &&
      al_truthy(xaBeX64PeepLocalLblP(nth(1n, head(tail(xs))))) &&
      (!(al_equal(nth(1n, head(tail(xs))), nth(2n, ins)))))) {
      return [acc, nth(1n, ins), nth(2n, ins), nth(1n, head(tail(xs))), tail(tail(xs))];
    } else if (al_truthy(xaBeX64RotPlainOpP(op))) {
      return xaBeX64RotHdr(tail(xs), al_wrap((k + 1n)), cons(ins, acc));
    } else {
      return null;
    }
  }
}

/**
 * Scan the hot remainder `xs` (stopping at `cold-first`) for the LAST unconditional back edge `(7 h)`, counting
 * calls before it. Returns `(list idx calls-before)` for that jump, or nil when there is none.
 */
export function xaBeX64RotLastBack(xs: unknown, h: unknown, coldFirst: unknown, i: unknown, calls: unknown, best: unknown): unknown {
  if (((xs === null) ||
    (pairp(coldFirst) && al_eq(head(head(xs)), head(coldFirst)) && al_equal(head(xs), coldFirst)))) {
    return best;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((op === 7n) && al_equal(nth(1n, ins), h))) {
      return xaBeX64RotLastBack(tail(xs), h, coldFirst, al_wrap((i + 1n)), calls, [i, calls]);
    } else if (((op === 9n) || (op === 59n))) {
      return xaBeX64RotLastBack(tail(xs), h, coldFirst, al_wrap((i + 1n)), al_wrap((calls + 1n)), best);
    } else {
      return xaBeX64RotLastBack(tail(xs), h, coldFirst, al_wrap((i + 1n)), calls, best);
    }
  }
}

/** Split `xs` after `n` elements, returning `(cons reversed-prefix suffix)`. */
export function xaBeX64RotSplit(xs: unknown, n: unknown, acc: unknown): unknown {
  if (((n <= 0n) || (xs === null))) {
    return cons(acc, xs);
  } else {
    return xaBeX64RotSplit(tail(xs), al_wrap((n - 1n)), cons(head(xs), acc));
  }
}

/** True when the last emitted instruction `(car acc)` can fall through into what follows it. */
export function xaBeX64RotFallsP(acc: unknown): unknown {
  if ((acc === null)) {
    return true;
  } else {
    const op = head(head(acc));
    return al_bool((!((op === 7n) || (op === 8n) || (op === 21n) || (op === 60n))));
  }
}

/**
 * Turn the reversed loop body `rev` into forward order, replacing every other latch `(7 h)` by the inverted test copy
 * `test; j!cc B1; jmp E` (`rtest` is the reversed test code), so no iteration pays a jump to the bottom test plus the
 * jump back.
 */
export function xaBeX64RotLatches(rev: unknown, h: unknown, rtest: unknown, invCc: unknown, b1: unknown, eLbl: unknown, acc: unknown): unknown {
  if ((rev === null)) {
    return acc;
  } else if (((head(head(rev)) === 7n) && al_equal(nth(1n, head(rev)), h))) {
    return xaBeX64RotLatches(tail(rev), h, rtest, invCc, b1, eLbl, xaRevPrepend(rtest, cons([5n, invCc, b1], cons([7n, eLbl], acc))));
  } else {
    return xaBeX64RotLatches(tail(rev), h, rtest, invCc, b1, eLbl, cons(head(rev), acc));
  }
}

/**
 * Rotate aligned loops of the forward-peepholed IR (before liveness) so their exit test sits at the bottom:
 *   [P] (51) H: test; jcc E; B1: body; jmp H          ->  [P] [jmp H] (51) B1: body; H: test; j!cc B1; jmp E
 * Every CFG edge is kept (H's exit and fallthrough edges become the inverted jcc and the explicit jmp E; the old
 * fallthrough into H becomes jmp H), so the back-edge jmp disappears from every iteration and the 16-byte padding
 * now follows an unconditional jump instead of executing on loop entry. Other latches `jmp H` inside the body get
 * their own copy of a test of at most 6 instructions (`test; j!cc B1; jmp E`). Loops whose body (up to the last back
 * edge) contains a call are not rotated and lose their alignment padding, which only costs NOPs there. Only the hot
 * region (before `cold-first`) is searched for back edges. Returns `(cons ir referenced-label-map)`.
 */
export function xaBeX64RotateLoops(xs: unknown, ref: unknown, coldFirst: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return cons(reverse(acc), ref);
  } else if (((head(head(xs)) === 51n) &&
    pairp(tail(xs)) &&
    (head(head(tail(xs))) === 0n) &&
    al_truthy(xaBeX64PeepLocalLblP(nth(1n, head(tail(xs))))))) {
    const h = nth(1n, head(tail(xs)));
    const hdr = xaBeX64RotHdr(tail(tail(xs)), 0n, null);
    const scanFrom = ((hdr === null) ? tail(tail(xs)) : nth(4n, hdr));
    const lb = xaBeX64RotLastBack(scanFrom, h, coldFirst, 0n, 0n, null);
    if (((!(lb === null)) && (nth(1n, lb) > 0n))) {
      return xaBeX64RotateLoops(tail(xs), ref, coldFirst, acc);
    } else if (((hdr === null) || (lb === null))) {
      return xaBeX64RotateLoops(tail(xs), ref, coldFirst, cons(head(xs), acc));
    } else {
      const cc = nth(1n, hdr);
      const eLbl = nth(2n, hdr);
      const b1 = nth(3n, hdr);
      const sp = xaBeX64RotSplit(nth(4n, hdr), nth(0n, lb), null);
      const tail_2 = tail(tail(sp));
      const acc1 = (al_truthy(xaBeX64RotFallsP(acc)) ? cons([7n, h], acc) : acc);
      const acc2 = cons([0n, b1], cons([51n], acc1));
      const inv = xaBeX64InvertCc(cc);
      const body = (
        al_truthy(xaBeX64ListLongerP(nth(0n, hdr), 6n))
          ? reverse(head(sp))
          : xaBeX64RotLatches(head(sp), h, nth(0n, hdr), inv, b1, eLbl, null)
      );
      const moved = cons([0n, h], xaRevPrepend(nth(0n, hdr), cons([5n, inv, b1], cons([7n, eLbl], tail_2))));
      return xaBeX64RotateLoops(xaAppendFast(body, moved), mapPut(ref, b1, true), coldFirst, acc2);
    }
  } else {
    return xaBeX64RotateLoops(tail(xs), ref, coldFirst, cons(head(xs), acc));
  }
}

/** True when list `xs` has more than `n` elements (stops after n + 1). */
export function xaBeX64ListLongerP(xs: unknown, n: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if ((n <= 0n)) {
    return true;
  } else {
    return xaBeX64ListLongerP(tail(xs), al_wrap((n - 1n)));
  }
}

/** True when inverted loop body starting at `xs` reaches back-edge `(7 h)` within `k` ops without calls or indirect jumps. */
// local
function xaBeX64TightB1P(xs: unknown, h: unknown, k: unknown): unknown {
  if (((xs === null) || (k <= 0n))) {
    return null;
  } else if (((head(head(xs)) === 7n) && al_equal(nth(1n, head(xs)), h))) {
    return true;
  } else if (al_truthy((() => {
    const op = head(head(xs));
    return (al_bool((op === 9n)) || (al_bool((op === 59n)) || al_bool((op === 60n))));
  })())) {
    return null;
  } else {
    return xaBeX64TightB1P(tail(xs), h, al_wrap((k - 1n)));
  }
}

/**
 * Replace each hot back-edge `jmp H` to a collected unaligned loop header by a copy of H's test that branches back
 * into the body: `H-test; j!cc B1; jmp E` (loop inversion by duplication), aligning tight `B1` bodies to 16 bytes.
 */
export function xaBeX64DupBackEdges(xs: unknown, hdrs: unknown, seen: unknown, coldFirst: unknown, inCold: unknown, acc: unknown, ref: unknown): unknown {
  if ((xs === null)) {
    return cons(reverse(acc), ref);
  } else {
    const ins = head(xs);
    const op = head(ins);
    const cold1 = (
      al_truthy(inCold)
        ? inCold
        : (pairp(coldFirst) && (al_eq(head(ins), head(coldFirst)) && al_equal(ins, coldFirst)))
    );
    if (al_truthy(cold1)) {
      return cons(xaRevPrepend(acc, xs), ref);
    } else if (((op === 0n) && hdrs.has(nth(1n, ins)))) {
      const lbl = nth(1n, ins);
      const b1 = nth(3n, (hdrs.get(lbl) ?? null));
      const a32 = (pairp(acc) && al_bool((head(head(acc)) === 191n)));
      const s0 = mapPut(seen, lbl, true);
      const s1 = (
        (s0.has(sym("no-align")) || al_eq((s0.get(b1) ?? null), true))
          ? s0
          : mapPut(s0, b1, cons((al_truthy(a32) ? sym("b1-32") : sym("b1")), lbl))
      );
      return xaBeX64DupBackEdges(tail(xs), hdrs, s1, coldFirst, cold1, cons(ins, (al_truthy(a32) ? tail(acc) : acc)), ref);
    } else if (((op === 0n) &&
      pairp((seen.get(nth(1n, ins)) ?? null)) &&
      (al_eq(head((seen.get(nth(1n, ins)) ?? null)), sym("b1")) ||
        al_eq(head((seen.get(nth(1n, ins)) ?? null)), sym("b1-32"))) &&
      (!(pairp(acc) && ((head(head(acc)) === 51n) || (head(head(acc)) === 191n)))) &&
      al_truthy(xaBeX64TightB1P(tail(xs), tail((seen.get(nth(1n, ins)) ?? null)), 64n)))) {
      return xaBeX64DupBackEdges(tail(xs), hdrs, seen, coldFirst, cold1, cons(ins, cons((al_eq(head((seen.get(nth(1n, ins)) ?? null)), sym("b1-32")) ? [191n] : [51n]), acc)), ref);
    } else if (((op === 7n) && (!al_truthy(cold1)) && al_eq((seen.get(nth(1n, ins)) ?? null), true))) {
      const h = (hdrs.get(nth(1n, ins)) ?? null);
      const b1 = nth(3n, h);
      const acc1 = cons([7n, nth(2n, h)], cons([5n, xaBeX64InvertCc(nth(1n, h)), b1], xaAppendFast(nth(0n, h), acc)));
      return xaBeX64DupBackEdges(tail(xs), hdrs, seen, coldFirst, cold1, acc1, mapPut(ref, b1, true));
    } else {
      return xaBeX64DupBackEdges(tail(xs), hdrs, seen, coldFirst, cold1, cons(ins, acc), ref);
    }
  }
}

/**
 * One walk collecting both halves of the layout pass's label survey: `label -> (list rev-code cc E B1)` for unaligned
 * loop-header candidates (a local label some `jmp` targets, per `jm`, whose block is a 1..6 instruction straight-line
 * test, one invertible `jcc E`, then the body label B1) and `label -> code` for every local label whose block is a
 * small return block (a local label followed by at most 4 straight-line instructions and `ret`, the `ret`
 * included). Headers stop at `cold-first` (rotation never moves cold code); return
 * blocks span the whole list and are collected for all local labels, not only the jmp-targeted ones, because header
 * duplication grows the jump-target set with the header exits and must not pay a second traversal to see them.
 * Back-edge duplication only rewrites `jmp H` edges, which `xa-be-x64-ret-body` already refuses, so no return block
 * it collected here changes and none appears. Returns `(hdrs . rets)`.
 */
// local
function xaBeX64HdrRetScan(xs: unknown, coldFirst: unknown, prevOp: bigint, inCold: unknown, jm: unknown, hdrs: unknown, rets: unknown): unknown {
  if ((xs === null)) {
    return cons(hdrs, rets);
  } else {
    const ins = head(xs);
    const cold1 = (
      al_truthy(inCold)
        ? inCold
        : (pairp(coldFirst) && (al_eq(head(ins), head(coldFirst)) && al_equal(ins, coldFirst)))
    );
    if (((head(ins) === 0n) && al_truthy(xaBeX64PeepLocalLblP(nth(1n, ins))))) {
      const lbl = nth(1n, ins);
      const tgtP = al_bool(jm.has(lbl));
      const hdr = (
        (al_truthy(cold1) || (prevOp === 51n) || (!al_truthy(tgtP)))
          ? null
          : xaBeX64RotHdr(tail(xs), 0n, null)
      );
      const body = xaBeX64RetBody(tail(xs), 0n, null);
      return xaBeX64HdrRetScan(tail(xs), coldFirst, 0n, cold1, jm, (
        ((!(hdr === null)) && (!(al_truthy(xaBeX64ListLongerP(nth(0n, hdr), 6n)))))
          ? mapPut(hdrs, lbl, [nth(0n, hdr), nth(1n, hdr), nth(2n, hdr), nth(3n, hdr)])
          : hdrs
      ), ((body === null) ? rets : mapPut(rets, lbl, body)));
    } else {
      return xaBeX64HdrRetScan(tail(xs), coldFirst, head(ins), cold1, jm, hdrs, rets);
    }
  }
}

/**
 * Keep only the surveyed return blocks whose label some `jmp` targets (per `jm`): the set xa-be-x64-dup-ret-jumps
 * may copy, so no edge is lost by duplicating a block that only ends a function path.
 */
// local
function xaBeX64RetsForTgts(ks: unknown, rets: unknown, jm: unknown, m: unknown): unknown {
  if ((ks === null)) {
    return m;
  } else {
    const k = head(ks);
    return xaBeX64RetsForTgts(tail(ks), rets, jm, (jm.has(k) ? mapPut(m, k, (rets.get(k) ?? null)) : m));
  }
}

/** Return the forward code of a return block body (up to and including `ret`, at most 4 plain instructions), or nil. */
export function xaBeX64RetBody(xs: unknown, k: unknown, acc: unknown): unknown {
  if (((xs === null) || (k > 4n))) {
    return null;
  } else if ((head(head(xs)) === 21n)) {
    return reverse(cons(head(xs), acc));
  } else if (al_truthy(xaBeX64RotPlainOpP(head(head(xs))))) {
    return xaBeX64RetBody(tail(xs), al_wrap((k + 1n)), cons(head(xs), acc));
  } else {
    return null;
  }
}

/** Replace hot `jmp L` to a small return block by a copy of that block (saving the jump on every such exit). */
export function xaBeX64DupRetJumps(xs: unknown, rets: unknown, coldFirst: unknown, inCold: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const cold1 = (
      al_truthy(inCold)
        ? inCold
        : (pairp(coldFirst) && (al_eq(head(ins), head(coldFirst)) && al_equal(ins, coldFirst)))
    );
    if (al_truthy(cold1)) {
      return xaRevPrepend(acc, xs);
    } else if (((head(ins) === 7n) && rets.has(nth(1n, ins)))) {
      return xaBeX64DupRetJumps(tail(xs), rets, coldFirst, cold1, xaRevPrepend((rets.get(nth(1n, ins)) ?? null), acc));
    } else {
      return xaBeX64DupRetJumps(tail(xs), rets, coldFirst, cold1, cons(ins, acc));
    }
  }
}

/** Collect local jump/address references for liveness label stripping. Global labels are never stripped. */
export function xaBeX64CollectRefLbls(xs: unknown, m: unknown): unknown {
  if ((xs === null)) {
    return m;
  } else {
    const ins = head(xs);
    const op = head(ins);
    switch (op) {
      case 5n:
      case 6n:
      case 15n:
      case 16n:
      case 180n:
      {
        const lbl = nth(2n, ins);
        return xaBeX64CollectRefLbls(tail(xs), (al_truthy(xaBeX64PeepLocalLblP(lbl)) ? mapPut(m, lbl, true) : m));
      }
      case 7n:
      case 8n:
      case 17n:
      case 47n:
      {
        const lbl = head(tail(ins));
        return xaBeX64CollectRefLbls(tail(xs), (al_truthy(xaBeX64PeepLocalLblP(lbl)) ? mapPut(m, lbl, true) : m));
      }
      default:
      {
        return xaBeX64CollectRefLbls(tail(xs), m);
      }
    }
  }
}

/** Collect the labels targeted by an unconditional `(7 L)` into map `m`. */
export function xaBeX64JmpTgts(xs: unknown, m: unknown): unknown {
  if ((xs === null)) {
    return m;
  } else if ((head(head(xs)) === 7n)) {
    return xaBeX64JmpTgts(tail(xs), mapPut(m, nth(1n, head(xs)), true));
  } else {
    return xaBeX64JmpTgts(tail(xs), m);
  }
}

/** Add the exit label E of every collected header (`label -> (list rev-code cc E B1)`) to map `m`. */
export function xaBeX64HdrExits(ks: unknown, hdrs: unknown, m: unknown): unknown {
  if ((ks === null)) {
    return m;
  } else {
    return xaBeX64HdrExits(tail(ks), hdrs, mapPut(m, nth(2n, (hdrs.get(head(ks)) ?? null)), true));
  }
}

/**
 * Loop layout and exit cleanup between the forward passes and liveness: rotate aligned loops, invert small unaligned
 * loops by duplicating their test at each back edge, then copy small return blocks over the jumps that reach them.
 * `jm0` maps the `jmp` targets of `xs`. Returns `(cons ir referenced-label-map)`; the IR is the input list itself
 * (`eq`) when nothing applied.
 */
export function xaBeX64LoopLayout(xs: unknown, ref: unknown, coldFirst: unknown, has51P: unknown, jm0: unknown): unknown {
  const rot = (al_truthy(has51P) ? xaBeX64RotateLoops(xs, ref, coldFirst, null) : cons(xs, ref));
  const jm = (al_truthy(has51P) ? xaBeX64JmpTgts(head(rot), new Map()) : jm0);
  const hr = (
    (al_len(jm) === 0n)
      ? cons(jm, jm)
      : xaBeX64HdrRetScan(head(rot), coldFirst, 0n, null, jm, new Map(), new Map())
  );
  const hdrs = head(hr);
  const rets0 = tail(hr);
  const noHdr = al_bool((al_len(hdrs) === 0n));
  const dup = (
    al_truthy(noHdr)
      ? rot
      : xaBeX64DupBackEdges(head(rot), hdrs, (
        ((!al_truthy(has51P)) ||
          (pairp(xs) &&
            (head(head(xs)) === 0n) &&
            stringp(nth(1n, head(xs))) &&
            al_truthy(stringEqAt(nth(1n, head(xs)), 0n, "rt_"))))
          ? mapPut(new Map(), sym("no-align"), true)
          : new Map()
      ), coldFirst, null, null, tail(rot))
  );
  const jm2 = (al_truthy(noHdr) ? jm : xaBeX64HdrExits(mapKeys(hdrs), hdrs, jm));
  const rets = ((al_len(jm2) === 0n) ? jm2 : xaBeX64RetsForTgts(mapKeys(rets0), rets0, jm2, new Map()));
  if ((al_len(rets) === 0n)) {
    return dup;
  } else {
    return cons(xaBeX64DupRetJumps(head(dup), rets, coldFirst, null, null), tail(dup));
  }
}

/**
 * Bitmask of callee-saved GPRs (`rbx=3, r12..r15`) written by `ins`, or `61448` (all five) for unlisted ops.
 * Returning direct calls (op 9) preserve `saved-cs` in uncounted frames (`r12`/`r13` only enter `saved-cs` in NHR).
 */
// local
function xaBeX64FcsWriteCsMask(ins: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case 0n:
    case 3n:
    case 5n:
    case 6n:
    case 7n:
    case 8n:
    case 9n:
    case 10n:
    case 13n:
    case 17n:
    case 18n:
    case 20n:
    case 21n:
    case 22n:
    case 28n:
    case 263n:
    case 39n:
    case 41n:
    case 43n:
    case 45n:
    case 50n:
    case 51n:
    case 52n:
    case 63n:
    case 64n:
    case 65n:
    case 66n:
    case 238n:
    case 71n:
    case 75n:
    case 79n:
    case 81n:
    case 82n:
    case 83n:
    case 85n:
    case 86n:
    case 87n:
    case 88n:
    case 89n:
    case 90n:
    case 91n:
    case 92n:
    case 94n:
    case 95n:
    case 96n:
    case 97n:
    case 98n:
    case 99n:
    case 100n:
    case 101n:
    case 102n:
    case 105n:
    case 106n:
    case 107n:
    case 108n:
    case 109n:
    case 110n:
    case 111n:
    case 112n:
    case 113n:
    case 114n:
    case 115n:
    case 116n:
    case 117n:
    case 118n:
    case 119n:
    case 121n:
    case 122n:
    case 123n:
    case 124n:
    case 125n:
    case 126n:
    case 127n:
    case 128n:
    case 129n:
    case 130n:
    case 131n:
    case 133n:
    case 134n:
    case 136n:
    case 142n:
    case 144n:
    case 150n:
    case 151n:
    case 152n:
    case 153n:
    case 154n:
    case 155n:
    case 156n:
    case 157n:
    case 158n:
    case 159n:
    case 160n:
    case 161n:
    case 162n:
    case 164n:
    case 165n:
    case 166n:
    case 167n:
    case 168n:
    case 169n:
    case 170n:
    case 171n:
    case 172n:
    case 173n:
    case 174n:
    case 175n:
    case 176n:
    case 178n:
    case 179n:
    case 180n:
    case 181n:
    case 184n:
    case 185n:
    case 186n:
    case 188n:
    case 190n:
    case 191n:
    case 192n:
    case 248n:
    case 193n:
    case 194n:
    case 195n:
    case 196n:
    case 197n:
    case 198n:
    case 199n:
    case 200n:
    case 201n:
    case 202n:
    case 203n:
    case 204n:
    case 205n:
    case 206n:
    case 208n:
    case 209n:
    case 210n:
    case 211n:
    case 212n:
    case 213n:
    case 214n:
    case 215n:
    case 216n:
    case 217n:
    case 218n:
    case 219n:
    case 220n:
    case 221n:
    case 222n:
    case 223n:
    case 224n:
    case 225n:
    case 226n:
    case 262n:
    case 264n:
    case 265n:
    {
      return 0n;
    }
    case 1n:
    case 2n:
    case 4n:
    case 11n:
    case 12n:
    case 14n:
    case 15n:
    case 16n:
    case 19n:
    case 23n:
    case 24n:
    case 25n:
    case 26n:
    case 27n:
    case 29n:
    case 30n:
    case 31n:
    case 32n:
    case 33n:
    case 34n:
    case 35n:
    case 36n:
    case 37n:
    case 38n:
    case 40n:
    case 42n:
    case 44n:
    case 56n:
    case 57n:
    case 58n:
    case 61n:
    case 62n:
    case 67n:
    case 69n:
    case 70n:
    case 77n:
    case 78n:
    case 80n:
    case 84n:
    case 93n:
    case 120n:
    case 132n:
    case 135n:
    case 137n:
    case 138n:
    case 207n:
    case 139n:
    case 141n:
    case 143n:
    case 148n:
    case 163n:
    case 177n:
    case 183n:
    case 187n:
    case 189n:
    case 245n:
    case 246n:
    case 247n:
    case 261n:
    {
      const r = nth(1n, ins);
      if (((r === 3n) || (r === 12n) || (r === 13n) || (r === 14n) || (r === 15n))) {
        return al_wrap((1n << (r & 63n)));
      } else {
        return 0n;
      }
    }
    case 76n:
    case 140n:
    case 145n:
    {
      const r = nth(2n, ins);
      if (((r === 3n) || (r === 12n) || (r === 13n) || (r === 14n) || (r === 15n))) {
        return al_wrap((1n << (r & 63n)));
      } else {
        return 0n;
      }
    }
    case 72n:
    case 73n:
    case 74n:
    {
      const r = nth(3n, ins);
      if (((r === 3n) || (r === 12n) || (r === 13n) || (r === 14n) || (r === 15n))) {
        return al_wrap((1n << (r & 63n)));
      } else {
        return 0n;
      }
    }
    default:
    {
      return 61448n;
    }
  }
}

/** Skip leading entry labels and match canonical uncounted prologue; returns `(list rev-prefix saves tail)` or nil. */
export function xaBeX64FcsSplitPro(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return null;
  } else if ((head(head(xs)) === 0n)) {
    return xaBeX64FcsSplitPro(tail(xs), cons(head(xs), acc));
  } else if ((al_equal(head(xs), [18n, 5n]) &&
    pairp(tail(xs)) &&
    al_equal(head(tail(xs)), [1n, 5n, 4n]) &&
    pairp(tail(tail(xs))) &&
    pairp(head(tail(tail(xs)))) &&
    (head(head(tail(tail(xs)))) === 20n))) {
    const a1 = cons(head(tail(tail(xs))), cons(head(tail(xs)), cons(head(xs), acc)));
    const r0 = tail(tail(tail(xs)));
    const hasSub = (
      pairp(r0) &&
      (pairp(head(r0)) && (al_bool((head(head(r0)) === 12n)) && al_bool((nth(1n, head(r0)) === 4n))))
    );
    const a2 = (al_truthy(hasSub) ? cons(head(r0), a1) : a1);
    const r1 = (al_truthy(hasSub) ? tail(r0) : r0);
    return xaBeX64FcsMatchSaves(r1, new Map(), null, a2);
  } else {
    return null;
  }
}

/** Match consecutive callee-saved prologue stores `(3 5 off cs)` into `(list rev-prefix saves tail)`. */
// local
function xaBeX64FcsMatchSaves(xs: unknown, seen: unknown, saves: unknown, acc: unknown): unknown {
  if ((pairp(xs) &&
    pairp(head(xs)) &&
    (head(head(xs)) === 3n) &&
    (nth(1n, head(xs)) === 5n) &&
    (nth(2n, head(xs)) < -8n) &&
    al_truthy((() => {
      const r = nth(3n, head(xs));
      return (
        (
          al_bool((r === 3n)) ||
          (
            al_bool((r === 12n)) ||
            (al_bool((r === 13n)) || (al_bool((r === 14n)) || al_bool((r === 15n))))
          )
        ) &&
        al_bool((!seen.has(r)))
      );
    })()))) {
    const off = nth(2n, head(xs));
    const r = nth(3n, head(xs));
    return xaBeX64FcsMatchSaves(tail(xs), mapPut(seen, r, true), cons(cons(off, r), saves), cons(head(xs), acc));
  } else if ((saves === null)) {
    return null;
  } else {
    return [acc, reverse(saves), xs];
  }
}

/**
 * Walk consecutive entry `(3 5 off src)` spills, `(1 dst src)` moves, and unreferenced entry labels recording origins
 * and chronological `cs-ord` (so duplicate coalescing always keeps the earliest-defined callee-saved register).
 */
// local
function xaBeX64FcsScanEntry(xs: unknown, refLbls: unknown, savedCs: unknown, savedOffs: unknown, safeMin: unknown, valM: unknown, slotM: unknown, csM: unknown, csOrd: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return [acc, slotM, csM, xs, reverse(csOrd)];
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((op === 0n) && (!(refLbls.has(nth(1n, ins)))))) {
      return xaBeX64FcsScanEntry(tail(xs), refLbls, savedCs, savedOffs, safeMin, valM, slotM, csM, csOrd, cons(ins, acc));
    } else if (((op === 3n) &&
      (nth(1n, ins) === 5n) &&
      (nth(2n, ins) < -8n) &&
      (nth(2n, ins) >= safeMin) &&
      (!(savedOffs.has(nth(2n, ins)))) &&
      (!(nth(3n, ins) === 4n)) &&
      (!(nth(3n, ins) === 5n)))) {
      const off = nth(2n, ins);
      const src = nth(3n, ins);
      const orig = (valM.has(src) ? (valM.get(src) ?? null) : src);
      const sm1 = mapPut(slotM, off, (slotM.has(off) ? -1n : orig));
      return xaBeX64FcsScanEntry(tail(xs), refLbls, savedCs, savedOffs, safeMin, valM, sm1, csM, csOrd, cons(ins, acc));
    } else if (((op === 1n) &&
      (!(nth(1n, ins) === 4n)) &&
      (!(nth(1n, ins) === 5n)) &&
      (!(nth(2n, ins) === 4n)) &&
      (!(nth(2n, ins) === 5n)))) {
      const dst = nth(1n, ins);
      const src = nth(2n, ins);
      const orig = (valM.has(src) ? (valM.get(src) ?? null) : src);
      const vm1 = mapPut(valM, dst, orig);
      const isCs = al_bool(savedCs.has(dst));
      const cm1 = (al_truthy(isCs) ? mapPut(csM, dst, (csM.has(dst) ? -1n : orig)) : csM);
      const co1 = ((al_truthy(isCs) && (!csM.has(dst))) ? cons(dst, csOrd) : csOrd);
      return xaBeX64FcsScanEntry(tail(xs), refLbls, savedCs, savedOffs, safeMin, vm1, slotM, cm1, co1, cons(ins, acc));
    } else {
      return [acc, slotM, csM, xs, reverse(csOrd)];
    }
  }
}

/** Build initial `off -> cs` candidate map from entry spills and callee-saved moves sharing an entry origin. */
// local
function xaBeX64FcsBuildCands(offs: unknown, slotM: unknown, csKs: unknown, csM: unknown, acc: unknown): unknown {
  if ((offs === null)) {
    return acc;
  } else {
    const off = head(offs);
    const orig = (slotM.get(off) ?? null);
    const hit = ((orig < 0n) ? -1n : xaBeX64FcsFindCs(csKs, csM, orig));
    return xaBeX64FcsBuildCands(tail(offs), slotM, csKs, csM, ((hit >= 0n) ? mapPut(acc, off, hit) : acc));
  }
}

/** Find a callee-saved register in `cs-ks` whose entry origin equals `orig`, or -1. */
// local
function xaBeX64FcsFindCs(ks: unknown, csM: unknown, orig: unknown): unknown {
  if ((ks === null)) {
    return -1n;
  } else if (((csM.get(head(ks)) ?? null) === orig)) {
    return head(ks);
  } else {
    return xaBeX64FcsFindCs(tail(ks), csM, orig);
  }
}

/** Match an epilogue restore suffix (0..6 restores matching `save-m` followed by `mov rsp,rbp; pop rbp; ret`). */
// local
function xaBeX64FcsEpiTail(xs: unknown, saveM: unknown, n: unknown): unknown {
  if ((n > 6n)) {
    return null;
  } else if ((pairp(xs) &&
    al_equal(head(xs), [1n, 4n, 5n]) &&
    pairp(tail(xs)) &&
    al_equal(head(tail(xs)), [19n, 5n]) &&
    pairp(tail(tail(xs))) &&
    al_equal(head(tail(tail(xs))), [21n]))) {
    return tail(tail(tail(xs)));
  } else if ((pairp(xs) &&
    (head(head(xs)) === 2n) &&
    (nth(2n, head(xs)) === 5n) &&
    al_truthy((() => {
      const r = nth(1n, head(xs));
      const off = nth(3n, head(xs));
      return (al_bool(saveM.has(r)) && al_bool(((saveM.get(r) ?? null) === off)));
    })()))) {
    return xaBeX64FcsEpiTail(tail(xs), saveM, al_wrap((n + 1n)));
  } else {
    return null;
  }
}

/** Drop every `off -> cs` entry in `cands` whose slot overlaps `[d, d+sz)` or whose register bit is in `wmask`. */
// local
function xaBeX64FcsPrune(ks: unknown, cands: unknown, d: unknown, sz: unknown, wmask: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const off = head(ks);
    const cs = (cands.get(off) ?? null);
    const slotHit = (
      al_bool((!(d === null))) &&
      (al_bool((al_wrap((d + sz)) > off)) && al_bool((d < al_wrap((off + 8n)))))
    );
    const regHit = al_bool((!((wmask & al_wrap((1n << (cs & 63n)))) === 0n)));
    return xaBeX64FcsPrune(tail(ks), cands, d, sz, wmask, ((al_truthy(slotHit) || al_truthy(regHit)) ? acc : mapPut(acc, off, cs)));
  }
}

/** Validate `cands` over the entire post-entry body, dropping any candidate whose slot or callee-saved reg is written. */
// local
function xaBeX64FcsValidate(xs: unknown, cands: unknown, saveM: unknown): unknown {
  if (((xs === null) || (al_len(cands) === 0n))) {
    return cands;
  } else if ((!(xaBeX64FcsEpiTail(xs, saveM, 0n) === null))) {
    return xaBeX64FcsValidate(xaBeX64FcsEpiTail(xs, saveM, 0n), cands, saveM);
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((op === 14n) && (nth(2n, ins) === 5n))) {
      return new Map();
    } else if (((op === 148n) && ((nth(2n, ins) === 5n) || (nth(3n, ins) === 5n)))) {
      return new Map();
    } else if ((((op === 41n) ||
        (op === 43n) ||
        (op === 45n) ||
        (op === 188n) ||
        (op === 190n) ||
        (op === 211n) ||
        (op === 248n)) &&
      ((nth(1n, ins) === 5n) || (nth(2n, ins) === 5n)))) {
      return new Map();
    } else {
      const stBp = (
        al_truthy((() => {
          switch (op) {
            case 3n:
            case 39n:
            case 136n:
            case 144n:
            case 142n:
            case 72n:
            case 73n:
            case 74n:
            case 96n:
            case 98n:
            case 115n:
            case 151n:
            case 107n:
            case 122n:
            case 128n:
            {
              return true;
            }
            default:
            {
              return null;
            }
          }
        })())
          ? al_bool((nth(1n, ins) === 5n))
          : null
      );
      const d = (al_truthy(stBp) ? nth(2n, ins) : null);
      const sz = ((!al_truthy(stBp)) ? 0n : (((op === 107n) || (op === 122n) || (op === 128n)) ? 32n : (((op === 98n) || (op === 151n)) ? 16n : 8n)));
      const wm = xaBeX64FcsWriteCsMask(ins);
      const c1 = (
        (al_truthy(stBp) || (!(wm === 0n)))
          ? xaBeX64FcsPrune(mapKeys(cands), cands, d, sz, wm, new Map())
          : cands
      );
      return xaBeX64FcsValidate(tail(xs), c1, saveM);
    }
  }
}

/** Rewrite `(2 dst 5 off)` reloads in `xs` to `(1 dst cs)` for each proven invariant `off -> cs` in `cands`. */
// local
function xaBeX64FcsRewrite(xs: unknown, cands: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    if (((head(ins) === 2n) && (nth(2n, ins) === 5n) && cands.has(nth(3n, ins)))) {
      return xaBeX64FcsRewrite(tail(xs), cands, cons([1n, nth(1n, ins), (cands.get(nth(3n, ins)) ?? null)], acc));
    } else {
      return xaBeX64FcsRewrite(tail(xs), cands, cons(ins, acc));
    }
  }
}

/** Build maps `saved-cs` (`cs -> off`) and `saved-offs` (`off -> t`) from prologue `saves`. */
export function xaBeX64FcsSaveMaps(saves: unknown, csm: unknown, offm: unknown): unknown {
  if ((saves === null)) {
    return cons(csm, offm);
  } else {
    return xaBeX64FcsSaveMaps(tail(saves), mapPut(csm, tail(head(saves)), head(head(saves))), mapPut(offm, head(head(saves)), true));
  }
}

/** Build `cs1 -> cs2` duplicate map for pairs of invariant entry callee-saved registers sharing the same origin. */
// local
function xaBeX64FcsBuildDupCs(ks: unknown, csM: unknown, seen: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const cs = head(ks);
    const orig = (csM.get(cs) ?? null);
    if ((orig < 0n)) {
      return xaBeX64FcsBuildDupCs(tail(ks), csM, seen, acc);
    } else if (seen.has(orig)) {
      return xaBeX64FcsBuildDupCs(tail(ks), csM, seen, mapPut(acc, cs, (seen.get(orig) ?? null)));
    } else {
      return xaBeX64FcsBuildDupCs(tail(ks), csM, mapPut(seen, orig, cs), acc);
    }
  }
}

/** Substitute every register occurrence of key `cs1` -> `cs2` in `dup-m` across straight-line/body instruction `ins`. */
// local
function xaBeX64FcsSubstReg(r: unknown, dupM: unknown): unknown {
  if ((numberp(r) && dupM.has(r))) {
    return (dupM.get(r) ?? null);
  } else {
    return r;
  }
}

/**
 * Substitute register operands of `ins` using `dup-m` (returns `(cons ok new-ins)`; `ok=nil` on unmodeled op).
 * Passthrough ops (`0 5 6 7 8 9 20 21 50 51 52 75 150 186 191`) have zero callee-saved GPR operands per xa_ir_asm_enc;
 * `18` (`push r`) and `19` (`pop r`) intentionally bail out via `else`.
 */
// local
function xaBeX64FcsSubstIns(ins: unknown, dupM: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case 0n:
    case 5n:
    case 6n:
    case 7n:
    case 8n:
    case 9n:
    case 20n:
    case 21n:
    case 50n:
    case 51n:
    case 52n:
    case 75n:
    case 150n:
    case 186n:
    case 191n:
    {
      return cons(true, ins);
    }
    case 1n:
    case 22n:
    case 23n:
    case 24n:
    case 25n:
    case 26n:
    case 27n:
    case 28n:
    case 263n:
    case 29n:
    case 30n:
    case 37n:
    case 56n:
    case 69n:
    case 78n:
    case 139n:
    case 189n:
    case 163n:
    {
      return cons(true, [op, xaBeX64FcsSubstReg(nth(1n, ins), dupM), xaBeX64FcsSubstReg(nth(2n, ins), dupM)]);
    }
    case 2n:
    case 14n:
    case 38n:
    case 135n:
    case 143n:
    case 245n:
    case 261n:
    {
      return cons(
        true,
        [op, xaBeX64FcsSubstReg(nth(1n, ins), dupM), xaBeX64FcsSubstReg(nth(2n, ins), dupM), nth(3n, ins)]
      );
    }
    case 3n:
    case 39n:
    case 136n:
    case 144n:
    case 72n:
    case 73n:
    case 74n:
    {
      return cons(
        true,
        [op, xaBeX64FcsSubstReg(nth(1n, ins), dupM), nth(2n, ins), xaBeX64FcsSubstReg(nth(3n, ins), dupM)]
      );
    }
    case 4n:
    case 10n:
    case 11n:
    case 12n:
    case 13n:
    case 31n:
    case 32n:
    case 33n:
    case 34n:
    case 35n:
    case 36n:
    case 137n:
    case 183n:
    {
      return cons(true, [op, xaBeX64FcsSubstReg(nth(1n, ins), dupM), nth(2n, ins)]);
    }
    case 57n:
    case 58n:
    case 61n:
    case 62n:
    case 63n:
    case 64n:
    case 65n:
    case 66n:
    case 238n:
    case 67n:
    case 138n:
    case 207n:
    case 141n:
    {
      return cons(true, [op, xaBeX64FcsSubstReg(nth(1n, ins), dupM)]);
    }
    case 142n:
    {
      return cons(true, [op, xaBeX64FcsSubstReg(nth(1n, ins), dupM), nth(2n, ins), nth(3n, ins)]);
    }
    case 15n:
    case 16n:
    case 70n:
    {
      return cons(true, [op, xaBeX64FcsSubstReg(nth(1n, ins), dupM), nth(2n, ins)]);
    }
    case 17n:
    case 71n:
    {
      return cons(true, [op, nth(1n, ins), xaBeX64FcsSubstReg(nth(2n, ins), dupM)]);
    }
    case 40n:
    case 42n:
    case 44n:
    case 120n:
    case 187n:
    case 41n:
    case 43n:
    case 45n:
    case 188n:
    case 246n:
    case 247n:
    case 248n:
    {
      const a1 = xaBeX64FcsSubstReg(nth(1n, ins), dupM);
      const a2 = xaBeX64FcsSubstReg(nth(2n, ins), dupM);
      const a3 = xaBeX64FcsSubstReg(nth(3n, ins), dupM);
      return cons(true, (pairp(tail(tail(tail(tail(ins))))) ? [op, a1, a2, a3, nth(4n, ins)] : [op, a1, a2, a3]));
    }
    case 148n:
    case 190n:
    {
      return cons(
        true,
        [
          op,
          xaBeX64FcsSubstReg(nth(1n, ins), dupM),
          xaBeX64FcsSubstReg(nth(2n, ins), dupM),
          xaBeX64FcsSubstReg(nth(3n, ins), dupM),
          nth(4n, ins),
          nth(5n, ins)
        ]
      );
    }
    case 76n:
    case 145n:
    {
      return cons(
        true,
        [op, nth(1n, ins), xaBeX64FcsSubstReg(nth(2n, ins), dupM), xaBeX64FcsSubstReg(nth(3n, ins), dupM)]
      );
    }
    case 77n:
    {
      return cons(
        true,
        [op, xaBeX64FcsSubstReg(nth(1n, ins), dupM), xaBeX64FcsSubstReg(nth(2n, ins), dupM), nth(3n, ins)]
      );
    }
    case 140n:
    {
      return cons(true, [op, nth(1n, ins), xaBeX64FcsSubstReg(nth(2n, ins), dupM)]);
    }
    default:
    {
      return cons(null, ins);
    }
  }
}

/** Prune any `cs1 -> cs2` pair from `dup-m` where either `cs1` or `cs2` is written in `xs` (outside epilogues). */
// local
function xaBeX64FcsValDup(xs: unknown, dupM: unknown, saveM: unknown): unknown {
  if (((xs === null) || (al_len(dupM) === 0n))) {
    return dupM;
  } else if ((!(xaBeX64FcsEpiTail(xs, saveM, 0n) === null))) {
    return xaBeX64FcsValDup(xaBeX64FcsEpiTail(xs, saveM, 0n), dupM, saveM);
  } else {
    const ins = head(xs);
    const wm = xaBeX64FcsWriteCsMask(ins);
    const d1 = ((wm === 0n) ? dupM : xaBeX64FcsPruneDup(mapKeys(dupM), dupM, wm, new Map()));
    return xaBeX64FcsValDup(tail(xs), d1, saveM);
  }
}

/** Filter `dup-m` dropping any `cs1 -> cs2` where either `cs1` or `cs2` appears in `wmask`. */
// local
function xaBeX64FcsPruneDup(ks: unknown, dupM: unknown, wmask: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const c1 = head(ks);
    const c2 = (dupM.get(c1) ?? null);
    return xaBeX64FcsPruneDup(tail(ks), dupM, wmask, (
      (((wmask & al_wrap((1n << (c1 & 63n)))) === 0n) &&
        ((wmask & al_wrap((1n << (c2 & 63n)))) === 0n))
        ? mapPut(acc, c1, c2)
        : acc
    ));
  }
}

/** Rewrite body `xs` substituting `dup-m` (leaving epilogues intact); returns rewritten list or nil on unmodeled op. */
// local
function xaBeX64FcsRewriteDup(xs: unknown, dupM: unknown, saveM: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else if ((!(xaBeX64FcsEpiTail(xs, saveM, 0n) === null))) {
    const et = xaBeX64FcsEpiTail(xs, saveM, 0n);
    return xaBeX64FcsRewriteDup(et, dupM, saveM, xaBeX64FcsPushUntil(xs, et, acc));
  } else {
    const sr = xaBeX64FcsSubstIns(head(xs), dupM);
    if ((head(sr) === null)) {
      return null;
    } else {
      return xaBeX64FcsRewriteDup(tail(xs), dupM, saveM, cons(tail(sr), acc));
    }
  }
}

/** Push elements of `xs` onto `acc` until `eq` to `stop`. */
// local
function xaBeX64FcsPushUntil(xs: unknown, stop: unknown, acc: unknown): unknown {
  if (((xs === null) || al_eq(xs, stop))) {
    return acc;
  } else {
    return xaBeX64FcsPushUntil(tail(xs), stop, cons(head(xs), acc));
  }
}

/**
 * Drop entry `(1 cs1 src)` moves in reversed post-prologue `rev-ent` for eliminated duplicate regs in `dup-m`,
 * and substitute `cs1 -> cs2` in any remaining entry move/spill reading `cs1`.
 */
// local
function xaBeX64FcsDropDupEntry(revEnt: unknown, dupM: unknown, acc: unknown): unknown {
  if ((revEnt === null)) {
    return acc;
  } else {
    const ins = head(revEnt);
    const op = head(ins);
    if (((op === 1n) && dupM.has(nth(1n, ins)))) {
      return xaBeX64FcsDropDupEntry(tail(revEnt), dupM, acc);
    } else if ((op === 1n)) {
      return xaBeX64FcsDropDupEntry(tail(revEnt), dupM, cons([1n, nth(1n, ins), xaBeX64FcsSubstReg(nth(2n, ins), dupM)], acc));
    } else if ((op === 3n)) {
      return xaBeX64FcsDropDupEntry(tail(revEnt), dupM, cons([3n, nth(1n, ins), nth(2n, ins), xaBeX64FcsSubstReg(nth(3n, ins), dupM)], acc));
    } else {
      return xaBeX64FcsDropDupEntry(tail(revEnt), dupM, cons(ins, acc));
    }
  }
}

/**
 * Forward function-invariant entry spill slots `[rbp+off]` to callee-saved registers holding the same entry value,
 * and coalesce duplicate invariant entry callee-saved registers (`cs1 -> cs2`) so `trim-framed-cs` can drop `cs1`.
 * Runs only on uncounted framed functions (`counted-p == nil` strictly implies `n-tot == 0`, zero GC-rooted slots per
 * `xa-be-x64-build-frame-opts`) without `l.fp.get`, before forward peephole copy propagation.
 */
export function xaBeX64FwdConstSlots(irList: unknown, refLbls: unknown, fr: unknown, safeSlotMin: unknown, hasFpGetP: unknown): unknown {
  if (((irList === null) ||
    al_truthy(hasFpGetP) ||
    al_truthy(xaBeX64FrCountedP(fr)) ||
    (!(xaBeX64FrNTot(fr) === 0n)) ||
    al_truthy(xaBeX64FrFramelessP(fr)))) {
    return irList;
  } else {
    const sp = xaBeX64FcsSplitPro(irList, null);
    if ((sp === null)) {
      return irList;
    } else {
      const sms = xaBeX64FcsSaveMaps(nth(1n, sp), new Map(), new Map());
      const er = xaBeX64FcsScanEntry(nth(2n, sp), refLbls, head(sms), tail(sms), safeSlotMin, new Map(), new Map(), new Map(), null, null);
      const csOrd = nth(4n, er);
      const c0 = xaBeX64FcsBuildCands(mapKeys(nth(1n, er)), nth(1n, er), csOrd, nth(2n, er), new Map());
      const c1 = ((al_len(c0) === 0n) ? c0 : xaBeX64FcsValidate(nth(3n, er), c0, head(sms)));
      const b1 = ((al_len(c1) === 0n) ? nth(3n, er) : xaBeX64FcsRewrite(nth(3n, er), c1, null));
      const d0 = xaBeX64FcsBuildDupCs(csOrd, nth(2n, er), new Map(), new Map());
      const d1 = ((al_len(d0) === 0n) ? d0 : xaBeX64FcsValDup(b1, d0, head(sms)));
      const b2 = ((al_len(d1) === 0n) ? null : xaBeX64FcsRewriteDup(b1, d1, head(sms), null));
      if ((!(b2 === null))) {
        return xaRevPrepend(nth(0n, sp), xaAppendFast(xaBeX64FcsDropDupEntry(nth(0n, er), d1, null), b2));
      } else if ((al_len(c1) > 0n)) {
        return xaRevPrepend(nth(0n, sp), xaRevPrepend(nth(0n, er), b1));
      } else {
        return irList;
      }
    }
  }
}

/** True when `(0 lbl)` is followed within `fuel` call-free instructions by a backward branch to `lbl` (tight inner loop). */
export function xaBeX64PpTightLoopP(lbl: unknown, xs: unknown, fuel: bigint): unknown {
  if (((xs === null) || (fuel <= 0n))) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if ((((op === 5n) || (op === 6n)) && al_equal(nth(2n, ins), lbl))) {
      return true;
    } else if ((((op === 7n) || (op === 8n)) && al_equal(nth(1n, ins), lbl))) {
      return true;
    } else if (((op === 9n) || (op === 21n) || (op === 59n) || (op === 60n))) {
      return null;
    } else {
      return xaBeX64PpTightLoopP(lbl, tail(xs), al_wrap((fuel - 1n)));
    }
  }
}

/** Bit contribution of a GPR read of `r` for CRF `cs -> r11` analysis: bit 0 = reads `cs`, bit 3 = reads `r11`. */
// local
function xaBeX64CrfRd(r: unknown, cs: unknown): unknown {
  if ((r === cs)) {
    return 1n;
  } else if ((r === 11n)) {
    return 8n;
  } else {
    return 0n;
  }
}

/** Bit contribution of an unconditional 64-bit write of `r` (write + kill): bits 1..2 for `cs`, bits 4..5 for `r11`. */
// local
function xaBeX64CrfWk(r: unknown, cs: unknown): unknown {
  if ((r === cs)) {
    return 6n;
  } else if ((r === 11n)) {
    return 48n;
  } else {
    return 0n;
  }
}

/** Bit contribution of a partial or conditional write of `r` (write, no kill): bit 1 for `cs`, bit 4 for `r11`. */
// local
function xaBeX64CrfWr(r: unknown, cs: unknown): unknown {
  if ((r === cs)) {
    return 2n;
  } else if ((r === 11n)) {
    return 16n;
  } else {
    return 0n;
  }
}

/**
 * Classify `ins` with respect to `(cs, r11)` for CRF demotion: bits 0..2 = read/write/kill `cs`,
 * bits 3..5 = read/write/kill `r11`, bit 6 = returning call, or `-1` on any unmodeled or disallowed op.
 */
// local
function xaBeX64CrfRw11(ins: unknown, cs: unknown, saveOff: unknown): unknown {
  const op = head(ins);
  if (((op === 3n) && (nth(1n, ins) === 5n) && (nth(2n, ins) === saveOff) && (nth(3n, ins) === cs))) {
    return 0n;
  } else if (((op === 2n) && (nth(1n, ins) === cs) && (nth(2n, ins) === 5n) && (nth(3n, ins) === saveOff))) {
    return 0n;
  } else if ((al_equal(ins, [18n, 5n]) || al_equal(ins, [19n, 5n]) || (op === 20n))) {
    return 0n;
  } else {
    switch (op) {
      case 0n:
      case 5n:
      case 6n:
      case 7n:
      case 8n:
      case 21n:
      case 50n:
      case 51n:
      case 52n:
      case 75n:
      case 186n:
      case 191n:
      {
        return 0n;
      }
      case 9n:
      {
        const tgt = nth(1n, ins);
        if (al_truthy(xaBeX64NoreturnRtP(tgt))) {
          return 0n;
        } else if ((al_equal(tgt, "rt_tail_guard") || al_equal(tgt, "rt_tail_guard_chk"))) {
          return -1n;
        } else {
          return 112n;
        }
      }
      case 27n:
      case 163n:
      {
        const d = nth(1n, ins);
        const s = nth(2n, ins);
        if ((d === s)) {
          return xaBeX64CrfWk(d, cs);
        } else {
          return (xaBeX64CrfWk(d, cs) | (xaBeX64CrfRd(d, cs) | xaBeX64CrfRd(s, cs)));
        }
      }
      case 4n:
      case 15n:
      case 16n:
      {
        return xaBeX64CrfWk(nth(1n, ins), cs);
      }
      case 1n:
      case 2n:
      case 14n:
      case 38n:
      case 56n:
      case 69n:
      case 77n:
      case 135n:
      case 143n:
      case 245n:
      case 261n:
      case 189n:
      {
        return (xaBeX64CrfWk(nth(1n, ins), cs) | xaBeX64CrfRd(nth(2n, ins), cs));
      }
      case 78n:
      case 139n:
      {
        return (xaBeX64CrfWr(nth(1n, ins), cs) | (xaBeX64CrfRd(nth(1n, ins), cs) | xaBeX64CrfRd(nth(2n, ins), cs)));
      }
      case 40n:
      case 42n:
      case 44n:
      case 120n:
      case 148n:
      case 187n:
      case 246n:
      case 247n:
      {
        return (xaBeX64CrfWk(nth(1n, ins), cs) | (xaBeX64CrfRd(nth(2n, ins), cs) | xaBeX64CrfRd(nth(3n, ins), cs)));
      }
      case 23n:
      case 24n:
      case 25n:
      case 26n:
      case 29n:
      case 30n:
      case 37n:
      {
        return (xaBeX64CrfWk(nth(1n, ins), cs) | (xaBeX64CrfRd(nth(1n, ins), cs) | xaBeX64CrfRd(nth(2n, ins), cs)));
      }
      case 11n:
      case 12n:
      case 31n:
      case 32n:
      case 33n:
      case 34n:
      case 35n:
      case 36n:
      case 57n:
      case 58n:
      case 61n:
      case 62n:
      case 67n:
      case 137n:
      case 138n:
      case 207n:
      case 141n:
      case 183n:
      {
        return (xaBeX64CrfWk(nth(1n, ins), cs) | xaBeX64CrfRd(nth(1n, ins), cs));
      }
      case 10n:
      case 13n:
      case 63n:
      case 64n:
      case 65n:
      case 66n:
      case 238n:
      case 142n:
      {
        return xaBeX64CrfRd(nth(1n, ins), cs);
      }
      case 22n:
      case 28n:
      case 263n:
      {
        return (xaBeX64CrfRd(nth(1n, ins), cs) | xaBeX64CrfRd(nth(2n, ins), cs));
      }
      case 3n:
      case 39n:
      case 136n:
      case 144n:
      case 74n:
      {
        return (xaBeX64CrfRd(nth(1n, ins), cs) | xaBeX64CrfRd(nth(3n, ins), cs));
      }
      case 41n:
      case 43n:
      case 45n:
      case 188n:
      case 190n:
      case 248n:
      {
        return (xaBeX64CrfRd(nth(1n, ins), cs) | (xaBeX64CrfRd(nth(2n, ins), cs) | xaBeX64CrfRd(nth(3n, ins), cs)));
      }
      case 17n:
      {
        if ((nth(2n, ins) === cs)) {
          return -1n;
        } else {
          return xaBeX64CrfRd(nth(2n, ins), cs);
        }
      }
      case 72n:
      case 73n:
      {
        return (xaBeX64CrfRd(nth(1n, ins), cs) | (xaBeX64CrfRd(nth(3n, ins), cs) | xaBeX64CrfWk(nth(3n, ins), cs)));
      }
      case 76n:
      {
        return (xaBeX64CrfWr(nth(2n, ins), cs) | (xaBeX64CrfRd(nth(2n, ins), cs) | xaBeX64CrfRd(nth(3n, ins), cs)));
      }
      case 140n:
      {
        return (xaBeX64CrfWr(nth(2n, ins), cs) | xaBeX64CrfRd(nth(2n, ins), cs));
      }
      case 145n:
      {
        return (xaBeX64CrfWk(nth(2n, ins), cs) | xaBeX64CrfRd(nth(3n, ins), cs));
      }
      default:
      {
        return -1n;
      }
    }
  }
}

/** Build `lbl -> index` map for instruction vector `v`; returns nil if any label is duplicated. */
// local
function xaBeX64CrfLblIdx(v: unknown, i: unknown, n: unknown, lblM: unknown): unknown {
  if ((i >= n)) {
    return lblM;
  } else {
    const ins = al_vec_ref(v, i);
    if ((head(ins) === 0n)) {
      const lbl = nth(1n, ins);
      if (lblM.has(lbl)) {
        return null;
      } else {
        return xaBeX64CrfLblIdx(v, al_wrap((i + 1n)), n, mapPut(lblM, lbl, i));
      }
    } else {
      return xaBeX64CrfLblIdx(v, al_wrap((i + 1n)), n, lblM);
    }
  }
}

/** Populate per-instruction `(cs, r11)` rw masks in `rw`; returns nil on any unmodeled op or same-ins `cs`+`r11` touch. */
// local
/** @unique rw: !i64-vec */
function xaBeX64CrfFillRw(v: unknown, i: unknown, n: unknown, cs: unknown, saveOff: unknown, rw: bigint[]): unknown {
  if ((i >= n)) {
    return rw;
  } else {
    const m = xaBeX64CrfRw11(al_vec_ref(v, i), cs, saveOff);
    if (((m < 0n) || ((!((m & 7n) === 0n)) && (!((m & 56n) === 0n))))) {
      return null;
    } else {
      return xaBeX64CrfFillRw(v, al_wrap((i + 1n)), n, cs, saveOff, i64VecSet(rw, i, m));
    }
  }
}

/** Compute 2-bit live-out mask `(bit0=cs, bit1=r11)` after instruction `i` in `v`, or `-1` on invalid control flow. */
// local
function xaBeX64CrfLiveOut(v: unknown, i: unknown, n: unknown, lblM: unknown, liveIn: unknown): unknown {
  const ins = al_vec_ref(v, i);
  const op = head(ins);
  const next = al_wrap((i + 1n));
  if ((op === 21n)) {
    return 0n;
  } else if (((op === 9n) && al_truthy(xaBeX64NoreturnRtP(nth(1n, ins))))) {
    return 0n;
  } else if (((op === 7n) || (op === 8n))) {
    const tgt = nth(1n, ins);
    if (lblM.has(tgt)) {
      return al_vec_ref(liveIn, (lblM.get(tgt) ?? null));
    } else if (al_truthy(xaBeX64NoreturnRtP(tgt))) {
      return 0n;
    } else {
      return -1n;
    }
  } else if (((op === 5n) || (op === 6n))) {
    const tgt = nth(2n, ins);
    const tIn = (lblM.has(tgt) ? al_vec_ref(liveIn, (lblM.get(tgt) ?? null)) : (al_truthy(xaBeX64NoreturnRtP(tgt)) ? 0n : -1n));
    if (((tIn < 0n) || (next >= n))) {
      return -1n;
    } else {
      return (al_vec_ref(liveIn, next) | tIn);
    }
  } else if ((next < n)) {
    return al_vec_ref(liveIn, next);
  } else if ((op === 75n)) {
    return 0n;
  } else {
    return -1n;
  }
}

/** Backward fixed-point liveness sweep for `(cs, r11)` across `v[n-1..0]`; returns converged `live-in` or nil. */
// local
/** @unique liveIn: !i64-vec */
function xaBeX64CrfLvSweep(v: unknown, i: unknown, n: unknown, lblM: unknown, rw: unknown, liveIn: bigint[], iter: unknown, chg: unknown): unknown {
  if ((i < 0n)) {
    if ((!al_truthy(chg))) {
      return liveIn;
    } else if ((iter >= al_wrap((n + 4n)))) {
      return null;
    } else {
      return xaBeX64CrfLvSweep(v, al_wrap((n - 1n)), n, lblM, rw, liveIn, al_wrap((iter + 1n)), null);
    }
  } else {
    const ins = al_vec_ref(v, i);
    const op = head(ins);
    const next = al_wrap((i + 1n));
    const out = ((op === 21n) ? 0n : (((op === 9n) && al_truthy(xaBeX64NoreturnRtP(nth(1n, ins)))) ? 0n : (((op === 7n) || (op === 8n)) ? (() => {
      const tgt = nth(1n, ins);
      if (lblM.has(tgt)) {
        return al_vec_ref(liveIn, (lblM.get(tgt) ?? null));
      } else if (al_truthy(xaBeX64NoreturnRtP(tgt))) {
        return 0n;
      } else {
        return -1n;
      }
    })() : (((op === 5n) || (op === 6n)) ? (() => {
      const tgt = nth(2n, ins);
      const tIn = (lblM.has(tgt) ? al_vec_ref(liveIn, (lblM.get(tgt) ?? null)) : (al_truthy(xaBeX64NoreturnRtP(tgt)) ? 0n : -1n));
      if (((tIn < 0n) || (next >= n))) {
        return -1n;
      } else {
        return (al_vec_ref(liveIn, next) | tIn);
      }
    })() : ((next < n) ? al_vec_ref(liveIn, next) : ((op === 75n) ? 0n : -1n))))));
    if ((out < 0n)) {
      return null;
    } else {
      const m = al_vec_ref(rw, i);
      const rd = (((!((m & 1n) === 0n)) ? 1n : 0n) | ((!((m & 8n) === 0n)) ? 2n : 0n));
      const kl = (((!((m & 4n) === 0n)) ? 1n : 0n) | ((!((m & 32n) === 0n)) ? 2n : 0n));
      const nin = ((out & (kl ^ 3n)) | rd);
      const old = al_vec_ref(liveIn, i);
      if ((nin === old)) {
        return xaBeX64CrfLvSweep(v, al_wrap((i - 1n)), n, lblM, rw, liveIn, iter, chg);
      } else {
        return xaBeX64CrfLvSweep(v, al_wrap((i - 1n)), n, lblM, rw, i64VecSet(liveIn, i, nin), iter, true);
      }
    }
  }
}

/** Verify zero interference between `cs` and `r11` (and zero returning calls with `cs` live-out) across `v[i..n)`. */
// local
function xaBeX64CrfNoConflictP(v: unknown, i: unknown, n: unknown, lblM: unknown, rw: unknown, liveIn: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const in_ = al_vec_ref(liveIn, i);
    const out = xaBeX64CrfLiveOut(v, i, n, lblM, liveIn);
    const m = al_vec_ref(rw, i);
    if (((out < 0n) ||
      (in_ === 3n) ||
      (out === 3n) ||
      ((!((m & 2n) === 0n)) && (!((out & 2n) === 0n))) ||
      ((!((m & 16n) === 0n)) && (!((out & 1n) === 0n))) ||
      ((!((m & 64n) === 0n)) && (!((out & 1n) === 0n))))) {
      return null;
    } else {
      return xaBeX64CrfNoConflictP(v, al_wrap((i + 1n)), n, lblM, rw, liveIn);
    }
  }
}

/**
 * Rewrite every body occurrence of `cs` to `r11` (11), keeping prologue save `(3 5 save-off cs)`, epilogue restore
 * `(2 cs 5 save-off)`, and frame push/pop `(18 5)` / `(19 5)` intact for `xa-be-x64-crf-rewrite`.
 */
// local
function xaBeX64CrfSubstAll(xs: unknown, cs: unknown, saveOff: unknown, dupM: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const op = head(ins);
    if ((((op === 3n) && (nth(1n, ins) === 5n) && (nth(2n, ins) === saveOff) && (nth(3n, ins) === cs)) ||
      ((op === 2n) && (nth(1n, ins) === cs) && (nth(2n, ins) === 5n) && (nth(3n, ins) === saveOff)) ||
      al_equal(ins, [18n, 5n]) ||
      al_equal(ins, [19n, 5n]))) {
      return xaBeX64CrfSubstAll(tail(xs), cs, saveOff, dupM, cons(ins, acc));
    } else {
      const sr = xaBeX64FcsSubstIns(ins, dupM);
      if (al_truthy(head(sr))) {
        return xaBeX64CrfSubstAll(tail(xs), cs, saveOff, dupM, cons(tail(sr), acc));
      } else {
        return null;
      }
    }
  }
}

/** True when RFLAGS is dead (overwritten before any flag-reading op) in straight-line `xs` (up to `fuel` ops). */
export function xaBeX64PpFlagsDeadP(xs: unknown, fuel: bigint): unknown {
  if (((xs === null) || (fuel <= 0n))) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((op === 9n) ||
      (op === 21n) ||
      (op === 10n) ||
      (op === 11n) ||
      (op === 12n) ||
      (op === 13n) ||
      (op === 22n) ||
      (op === 23n) ||
      (op === 24n) ||
      (op === 25n) ||
      (op === 26n) ||
      (op === 27n) ||
      (op === 28n) ||
      (op === 31n) ||
      (op === 32n) ||
      (op === 33n) ||
      (op === 163n))) {
      return true;
    } else if (((op === 5n) ||
      (op === 6n) ||
      (op === 7n) ||
      (op === 8n) ||
      (op === 76n) ||
      (op === 140n) ||
      (op === 29n) ||
      (op === 30n) ||
      (op === 263n))) {
      return null;
    } else if (((op === 0n) ||
      (op === 1n) ||
      (op === 2n) ||
      (op === 3n) ||
      (op === 4n) ||
      (op === 14n) ||
      (op === 38n) ||
      (op === 39n) ||
      (op === 40n) ||
      (op === 41n) ||
      (op === 42n) ||
      (op === 43n) ||
      (op === 44n) ||
      (op === 45n) ||
      (op === 51n) ||
      (op === 186n) ||
      (op === 191n) ||
      (op === 135n) ||
      (op === 136n) ||
      (op === 137n) ||
      (op === 142n) ||
      (op === 143n) ||
      (op === 144n) ||
      (op === 148n) ||
      (op === 183n) ||
      (op === 187n) ||
      (op === 188n) ||
      (op === 245n) ||
      (op === 246n) ||
      (op === 247n) ||
      (op === 248n) ||
      (op === 261n))) {
      return xaBeX64PpFlagsDeadP(tail(xs), al_wrap((fuel - 1n)));
    } else {
      return null;
    }
  }
}

/** Scan a framed `no-tc`+`noguard` body collecting callee-saved regs referenced outside exact save/restore slots. */
// local
function xaBeX64FramedUsedCs(xs: unknown, saveM: unknown, used: unknown): unknown {
  if ((xs === null)) {
    return used;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((op === 2n) &&
      (nth(2n, ins) === 5n) &&
      saveM.has(nth(1n, ins)) &&
      ((saveM.get(nth(1n, ins)) ?? null) === nth(3n, ins)))) {
      return xaBeX64FramedUsedCs(tail(xs), saveM, used);
    } else if ((al_equal(ins, [1n, 4n, 5n]) || al_equal(ins, [19n, 5n]) || al_equal(ins, [18n, 5n]))) {
      return xaBeX64FramedUsedCs(tail(xs), saveM, used);
    } else {
      return xaBeX64FramedUsedCs(tail(xs), saveM, (used | xaBeX64CrfInsCsMask(ins)));
    }
  }
}

/**
 * Rewrite a callee-saved reg `cs` to `r11` (11) across `xs` when exact CFG liveness proves `cs` is never live on
 * entry, never live across a returning call, and never interferes with `r11`. Returns rewritten `xs` or nil.
 */
// local
function xaBeX64CrfDemoteOne(xs: unknown, cs: unknown, saveOff: unknown, _ltM: unknown, _acc: unknown): unknown {
  const v = xaAirListToVec(xs);
  const n = al_len(v);
  const lblM = ((n <= 0n) ? null : xaBeX64CrfLblIdx(v, 0n, n, new Map()));
  const rw = (
    (lblM === null)
      ? null
      : xaBeX64CrfFillRw(v, 0n, n, cs, saveOff, new Array(al_idx(n)).fill(0n))
  );
  const liveIn = (
    (rw === null)
      ? null
      : xaBeX64CrfLvSweep(v, al_wrap((n - 1n)), n, lblM, rw, new Array(al_idx(n)).fill(0n), 0n, null)
  );
  if (((!(liveIn === null)) &&
    (al_vec_ref(liveIn, 0n) === 0n) &&
    al_truthy(xaBeX64CrfNoConflictP(v, 0n, n, lblM, rw, liveIn)))) {
    return xaBeX64CrfSubstAll(xs, cs, saveOff, mapPut(new Map(), cs, 11n), null);
  } else {
    return null;
  }
}

/** Try to demote each callee-saved reg in `kept` to `r11` (eliminating `push`/`pop`); returns `(cons new-ir new-kept)`. */
export function xaBeX64CrfDemoteLoop(ir: unknown, kept: unknown, ltM: unknown, accKept: unknown): unknown {
  if ((kept === null)) {
    return cons(ir, reverse(accKept));
  } else {
    const sv = head(kept);
    const dem = xaBeX64CrfDemoteOne(ir, tail(sv), head(sv), ltM, null);
    if ((dem === null)) {
      return xaBeX64CrfDemoteLoop(ir, tail(kept), ltM, cons(sv, accKept));
    } else {
      return xaBeX64CrfDemoteLoop(dem, tail(kept), ltM, accKept);
    }
  }
}

/** Drop unused callee-saved saves/restores from a framed `no-tc`+`noguard` function and update its `(20 hdr)` tag. */
// local
function xaBeX64FramedStripCs(xs: unknown, dropM: unknown, newHdr: unknown, donePro: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((!al_truthy(donePro)) && (op === 20n))) {
      return xaBeX64FramedStripCs(tail(xs), dropM, newHdr, true, cons([20n, newHdr], acc));
    } else if (((op === 3n) &&
      (nth(1n, ins) === 5n) &&
      dropM.has(nth(3n, ins)) &&
      ((dropM.get(nth(3n, ins)) ?? null) === nth(2n, ins)))) {
      return xaBeX64FramedStripCs(tail(xs), dropM, newHdr, donePro, acc);
    } else if (((op === 2n) &&
      (nth(2n, ins) === 5n) &&
      dropM.has(nth(1n, ins)) &&
      ((dropM.get(nth(1n, ins)) ?? null) === nth(3n, ins)))) {
      return xaBeX64FramedStripCs(tail(xs), dropM, newHdr, donePro, acc);
    } else {
      return xaBeX64FramedStripCs(tail(xs), dropM, newHdr, donePro, cons(ins, acc));
    }
  }
}

/**
 * Build `cs -> off` map for unused saves (absent from `used-cs`) and `kept` `(reg-name . off)` pairs for hdr tag.
 * Names all 5 callee-saved GPRs (`rbx`, `r12`..`r15`) and returns nil if any kept register or `r12`/`r13` slot is unsupported.
 */
// local
function xaBeX64FramedSplitCs(saves: unknown, usedCs: unknown, dropM: unknown, kept: unknown): unknown {
  if ((saves === null)) {
    return cons(dropM, reverse(kept));
  } else {
    const sv = head(saves);
    const off = head(sv);
    const r = tail(sv);
    if (((usedCs & al_wrap((1n << (r & 63n)))) === 0n)) {
      return xaBeX64FramedSplitCs(tail(saves), usedCs, mapPut(dropM, r, off), kept);
    } else {
      const rn = ((r === 3n) ? "rbx" : ((r === 12n) ? "r12" : ((r === 13n) ? "r13" : ((r === 14n) ? "r14" : ((r === 15n) ? "r15" : null)))));
      const q = (al_wrap((0n - off)) >> 3n);
      if (((rn === null) ||
        (((r === 12n) || (r === 13n)) && ((!((off & 7n) === 0n)) || (q < 2n) || (q > 6n))))) {
        return null;
      } else {
        return xaBeX64FramedSplitCs(tail(saves), usedCs, dropM, cons(cons(rn, off), kept));
      }
    }
  }
}

/** Trim unused callee-saved saves/restores in a framed `no-tc`+`noguard` function (when `crf` could not fire). */
export function xaBeX64TrimFramedCs(ir: unknown): unknown {
  const sp = xaBeX64FcsSplitPro(ir, null);
  if ((sp === null)) {
    return ir;
  } else {
    const saves = nth(1n, sp);
    const sm = head(xaBeX64FcsSaveMaps(saves, new Map(), new Map()));
    const used = xaBeX64FramedUsedCs(nth(2n, sp), sm, 0n);
    const sd = xaBeX64FramedSplitCs(saves, used, new Map(), null);
    if (((sd === null) || (al_len(head(sd)) === 0n))) {
      return ir;
    } else {
      return xaBeX64FramedStripCs(ir, head(sd), xaBeX64NhrHdrTag(tail(sd)), null, null);
    }
  }
}

/**
 * True when GPR `r` (non-callee-saved caller reg) is dead at label `lbl`: the target returns a constant
 * (`mov r0, imm` / `xor r0, r0`) after optional callee-saved pops (`19`), `add rsp` (`11 4`), or rbp epilogue.
 */
export function xaBeX64PpDeadAtLblP(r: unknown, lbl: unknown, ltM: unknown, singleRetP: unknown): unknown {
  const tail_2 = (ltM.get(lbl) ?? null);
  if (((tail_2 === null) ||
    (r === 3n) ||
    (r === 4n) ||
    (r === 5n) ||
    (r === 12n) ||
    (r === 13n) ||
    (r === 14n) ||
    (r === 15n))) {
    return null;
  } else {
    return xaBeX64PpConstRetP(r, tail_2, 12n, singleRetP);
  }
}

/** True when GPR `r` is a caller-saved scratch register never used as a SysV argument (only rax=0, r10=10, r11=11). */
// local
function xaBeX64PpNonArgP(r: unknown): unknown {
  return (al_bool((r === 0n)) || (al_bool((r === 10n)) || al_bool((r === 11n))));
}

/** Walk up to `fuel` instructions at a target checking that `r` is never read before `ret` or an overwrite of `r`. */
export function xaBeX64PpConstRetP(r: unknown, xs: unknown, fuel: bigint, singleRetP: unknown): unknown {
  if (((xs === null) || (fuel <= 0n))) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if ((op === 21n)) {
      if (al_truthy(singleRetP)) {
        return al_bool((!(r === 0n)));
      } else {
        return (al_bool((r === 10n)) || al_bool((r === 11n)));
      }
    } else if ((((op === 7n) || (op === 9n)) && al_truthy(xaBeX64NoreturnRtP(nth(1n, ins))))) {
      return xaBeX64PpNonArgP(r);
    } else if (((op === 4n) && (head(tail(ins)) === r))) {
      return true;
    } else if ((((op === 27n) || (op === 163n)) && (head(tail(ins)) === r) && (nth(2n, ins) === r))) {
      return true;
    } else if (((op === 4n) || (((op === 27n) || (op === 163n)) && (head(tail(ins)) === nth(2n, ins))))) {
      return xaBeX64PpConstRetP(r, tail(xs), al_wrap((fuel - 1n)), singleRetP);
    } else if (((op === 2n) && (nth(2n, ins) === 5n) && (!(head(tail(ins)) === r)))) {
      return xaBeX64PpConstRetP(r, tail(xs), al_wrap((fuel - 1n)), singleRetP);
    } else if (((op === 33n) && (!(head(tail(ins)) === r)))) {
      return xaBeX64PpConstRetP(r, tail(xs), al_wrap((fuel - 1n)), singleRetP);
    } else if (((op === 190n) && (!(nth(1n, ins) === r)) && (!(nth(2n, ins) === r)) && (!(nth(3n, ins) === r)))) {
      return xaBeX64PpConstRetP(r, tail(xs), al_wrap((fuel - 1n)), singleRetP);
    } else if ((al_equal(ins, [1n, 4n, 5n]) || (op === 19n) || ((op === 11n) && (head(tail(ins)) === 4n)))) {
      return xaBeX64PpConstRetP(r, tail(xs), al_wrap((fuel - 1n)), singleRetP);
    } else {
      return null;
    }
  }
}

/** True when the first non-label instruction at label `lbl` in `lt-m` immediately overwrites GPR `a` without reading it. */
export function xaBeX64PpLblOverwritesP(a: unknown, lbl: unknown, ltM: unknown): unknown {
  return xaBeX64PpFirstOwP(a, (ltM.get(lbl) ?? null), 4n);
}

/**
 * Walk up to `fuel` leading labels/NOPs checking if the first real instruction overwrites `a` without reading `a`.
 * Single-base `[base+disp]` ops (`2, 14, 135`) check `base=(nth 2)`; indexed ops (`40, 42, 44, 120, 148, 187`) check both `base` and `idx`.
 */
// local
function xaBeX64PpFirstOwP(a: unknown, xs: unknown, fuel: bigint): unknown {
  if (((xs === null) || (fuel <= 0n))) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((op === 0n) || (op === 51n) || (op === 191n))) {
      return xaBeX64PpFirstOwP(a, tail(xs), al_wrap((fuel - 1n)));
    } else if (((op === 4n) && (head(tail(ins)) === a))) {
      return true;
    } else if ((((op === 27n) || (op === 163n)) && (head(tail(ins)) === a) && (nth(2n, ins) === a))) {
      return true;
    } else if ((((op === 1n) ||
        (op === 2n) ||
        (op === 14n) ||
        (op === 38n) ||
        (op === 135n) ||
        (op === 143n) ||
        (op === 245n) ||
        (op === 261n)) &&
      (head(tail(ins)) === a) &&
      (!(nth(2n, ins) === a)))) {
      return true;
    } else if ((((op === 40n) ||
        (op === 42n) ||
        (op === 44n) ||
        (op === 120n) ||
        (op === 148n) ||
        (op === 187n) ||
        (op === 246n) ||
        (op === 247n)) &&
      (head(tail(ins)) === a) &&
      (!(nth(2n, ins) === a)) &&
      (!(nth(3n, ins) === a)))) {
      return true;
    } else {
      return null;
    }
  }
}

/**
 * Tail-recursive worklist proving GPR `a` is overwritten before any read along every `(xs . fuel)` branch path.
 * At `ret` (21) `r10`/`r11` are always dead; volatile non-return GPRs (`rcx,rdx,r8,r9`) are dead only when `single-ret-p` is true.
 */
// local
function xaBeX64PpOwWork(a: unknown, work: unknown, ltM: unknown, singleRetP: unknown): unknown {
  if ((work === null)) {
    return true;
  } else {
    const item = head(work);
    const xs = head(item);
    const fuel = tail(item);
    const restW = tail(work);
    if (((xs === null) || (fuel <= 0n))) {
      return null;
    } else {
      const ins = head(xs);
      const op = head(ins);
      if (((op === 0n) || (op === 51n) || (op === 191n) || (op === 186n))) {
        return xaBeX64PpOwWork(a, cons(cons(tail(xs), al_wrap((fuel - 1n))), restW), ltM, singleRetP);
      } else if ((op === 21n)) {
        if (((a === 10n) ||
          (a === 11n) ||
          (al_truthy(singleRetP) && ((a === 1n) || (a === 2n) || (a === 8n) || (a === 9n))))) {
          return xaBeX64PpOwWork(a, restW, ltM, singleRetP);
        } else {
          return null;
        }
      } else if ((((op === 7n) || (op === 9n)) && al_truthy(xaBeX64NoreturnRtP(nth(1n, ins))))) {
        if (al_truthy(xaBeX64PpNonArgP(a))) {
          return xaBeX64PpOwWork(a, restW, ltM, singleRetP);
        } else {
          return null;
        }
      } else if ((((op === 7n) || (op === 8n)) && ltM.has(nth(1n, ins)))) {
        return xaBeX64PpOwWork(a, cons(cons((ltM.get(nth(1n, ins)) ?? null), al_wrap((fuel - 1n))), restW), ltM, singleRetP);
      } else if (((((op === 1n) ||
            (op === 2n) ||
            (op === 14n) ||
            (op === 38n) ||
            (op === 135n) ||
            (op === 143n) ||
            (op === 245n) ||
            (op === 261n)) &&
          (head(tail(ins)) === a) &&
          (!(nth(2n, ins) === a))) ||
        (((op === 40n) ||
            (op === 42n) ||
            (op === 44n) ||
            (op === 120n) ||
            (op === 148n) ||
            (op === 187n) ||
            (op === 246n) ||
            (op === 247n)) &&
          (head(tail(ins)) === a) &&
          (!(nth(2n, ins) === a)) &&
          (!(nth(3n, ins) === a))) ||
        ((op === 4n) && (head(tail(ins)) === a)) ||
        (((op === 27n) || (op === 163n)) && (head(tail(ins)) === a) && (nth(2n, ins) === a)))) {
        return xaBeX64PpOwWork(a, restW, ltM, singleRetP);
      } else if (((((op === 1n) ||
            (op === 2n) ||
            (op === 14n) ||
            (op === 38n) ||
            (op === 135n) ||
            (op === 143n) ||
            (op === 245n) ||
            (op === 261n)) &&
          (!(head(tail(ins)) === a)) &&
          (!(nth(2n, ins) === a))) ||
        (((op === 40n) ||
            (op === 42n) ||
            (op === 44n) ||
            (op === 120n) ||
            (op === 148n) ||
            (op === 187n) ||
            (op === 246n) ||
            (op === 247n)) &&
          (!(head(tail(ins)) === a)) &&
          (!(nth(2n, ins) === a)) &&
          (!(nth(3n, ins) === a))) ||
        (((op === 4n) ||
            (op === 10n) ||
            (op === 11n) ||
            (op === 12n) ||
            (op === 13n) ||
            (op === 31n) ||
            (op === 32n) ||
            (op === 33n) ||
            (op === 34n) ||
            (op === 35n) ||
            (op === 36n) ||
            (op === 61n) ||
            (op === 62n) ||
            (op === 137n) ||
            (op === 138n) ||
            (op === 207n) ||
            (op === 141n) ||
            (op === 142n) ||
            (op === 183n)) &&
          (!(head(tail(ins)) === a))) ||
        ((op === 140n) && (!(nth(2n, ins) === a))) ||
        (((op === 22n) ||
            (op === 25n) ||
            (op === 26n) ||
            (op === 27n) ||
            (op === 23n) ||
            (op === 24n) ||
            (op === 28n) ||
            (op === 163n) ||
            (op === 263n)) &&
          (!(head(tail(ins)) === a)) &&
          (!(nth(2n, ins) === a))) ||
        (((op === 3n) || (op === 39n) || (op === 136n) || (op === 144n)) &&
          (!(head(tail(ins)) === a)) &&
          (!(nth(3n, ins) === a))) ||
        (((op === 188n) || (op === 190n) || (op === 248n)) &&
          (!(nth(1n, ins) === a)) &&
          (!(nth(2n, ins) === a)) &&
          (!(nth(3n, ins) === a))) ||
        ((op === 77n) && (!(head(tail(ins)) === a)) && (!(nth(2n, ins) === a))))) {
        return xaBeX64PpOwWork(a, cons(cons(tail(xs), al_wrap((fuel - 1n))), restW), ltM, singleRetP);
      } else if (((op === 5n) || (op === 6n))) {
        const tgt = nth(2n, ins);
        if ((al_truthy(xaBeX64PpDeadAtLblP(a, tgt, ltM, singleRetP)) ||
          al_truthy(xaBeX64PpLblOverwritesP(a, tgt, ltM)))) {
          return xaBeX64PpOwWork(a, cons(cons(tail(xs), al_wrap((fuel - 1n))), restW), ltM, singleRetP);
        } else if (((fuel > 12n) && ltM.has(tgt))) {
          return xaBeX64PpOwWork(a, cons(
            cons(tail(xs), al_wrap((fuel - 1n))),
            cons(cons((ltM.get(tgt) ?? null), al_wrap((fuel - 12n))), restW)
          ), ltM, singleRetP);
        } else {
          return null;
        }
      } else {
        return null;
      }
    }
  }
}

/** True when `xs` overwrites GPR `a` without reading it (conservative: only `r10`/`r11` dead at `ret`). */
export function xaBeX64PpOverwritesSoonP(a: unknown, xs: unknown, ltM: unknown, fuel: bigint): unknown {
  return xaBeX64PpOwWork(a, [cons(xs, fuel)], ltM, null);
}

/** Single-return-aware variant: treats volatile non-return GPRs (`rcx,rdx,r8,r9`) as dead at `ret` only when `single-ret-p` is true. */
export function xaBeX64PpOverwritesSoonSrP(a: unknown, xs: unknown, ltM: unknown, fuel: bigint, singleRetP: unknown): unknown {
  return xaBeX64PpOwWork(a, [cons(xs, fuel)], ltM, singleRetP);
}

/** True when `r` is dead at branch target `lbl` (either returning a constant or overwritten before any read). */
export function xaBeX64PpDeadAtTgtP(r: unknown, lbl: unknown, ltM: unknown, singleRetP: unknown): unknown {
  return al_or(
    xaBeX64PpDeadAtLblP(r, lbl, ltM, singleRetP),
    () => al_or(
      xaBeX64PpLblOverwritesP(r, lbl, ltM),
      () => xaBeX64PpOverwritesSoonSrP(r, (ltM.get(lbl) ?? null), ltM, 36n, singleRetP)
    )
  );
}

/**
 * Scan reversed cmod data list `xs` (up to `lim` items) for an immutable 16B constant pool entry matching `(lo, hi)`
 * whose label carries prefix `pfx` (`"xbx_dfk_"` or `"xbx_vb16_"`), returning the existing label or nil.
 */
// local
function xaBeX64FindFpPoolLbl(xs: unknown, lo: unknown, hi: unknown, pfx: unknown, lim: unknown): unknown {
  if (((xs === null) || (lim <= 0n))) {
    return null;
  } else {
    const d0 = head(xs);
    const r1 = tail(xs);
    if ((pairp(d0) &&
      al_eq(head(d0), 46n) &&
      al_equal(head(tail(d0)), hi) &&
      pairp(r1) &&
      pairp(head(r1)) &&
      al_eq(head(head(r1)), 46n) &&
      al_equal(head(tail(head(r1))), lo))) {
      const r2 = tail(r1);
      if ((pairp(r2) &&
        pairp(head(r2)) &&
        al_eq(head(head(r2)), 0n) &&
        stringp(head(tail(head(r2)))) &&
        al_truthy((() => {
          const p = stringFind(head(tail(head(r2))), pfx, 0n);
          return (numberp(p) && al_bool((p >= 0n)));
        })()) &&
        pairp(tail(r2)) &&
        al_equal(head(tail(r2)), [50n]))) {
        return head(tail(head(r2)));
      } else {
        return xaBeX64FindFpPoolLbl(r1, lo, hi, pfx, al_wrap((lim - 1n)));
      }
    } else {
      return xaBeX64FindFpPoolLbl(r1, lo, hi, pfx, al_wrap((lim - 1n)));
    }
  }
}

/**
 * Load a deduplicated 16-byte static data constant `(lo, hi)` into `xreg` via RIP-relative `movdqu` (op 180),
 * reusing any matching `pfx` pool slot already emitted in `cmod`.
 */
export function xaBeX64EmitPoolV16Load(lo: unknown, hi: unknown, pfx: unknown, xreg: unknown, st: unknown): unknown {
  const hit = xaBeX64FindFpPoolLbl(xaCmodXcmdata(nth(2n, st)), lo, hi, pfx, 512n);
  if ((!(hit === null))) {
    return xaBeX64Emit([180n, xreg, hit], st);
  } else {
    const lp = xaBeX64NewDataLbl(pfx, st);
    const lbl = head(lp);
    const st1 = tail(lp);
    const cm1 = (() => {
      const __th_1 = nth(2n, st1);
      const __th_2 = xaCmodEmitData([50n], __th_1);
      const __th_3 = xaCmodEmitData([0n, lbl], __th_2);
      const __th_4 = xaCmodEmitData([46n, lo], __th_3);
      return xaCmodEmitData([46n, hi], __th_4);
    })();
    return xaBeX64Emit([180n, xreg, lbl], [nth(0n, st1), nth(1n, st1), cm1]);
  }
}

/** Materialize 64-bit IEEE-754 bits into `xreg`: `pxor` for +0.0 (never -0.0), else deduplicated RIP-relative `movdqu`. */
export function xaBeX64EmitF64BitsXmm(bits: unknown, xreg: unknown, st: unknown): unknown {
  if (al_equal(bits, 0n)) {
    return xaBeX64Emit([168n, xreg, xreg], st);
  } else {
    return xaBeX64EmitPoolV16Load(bits, 0n, "xbx_dfk_", xreg, st);
  }
}

/**
 * Load an AIR operand into `xreg`, pooling `imm-f` constants via `xa-be-x64-emit-f64-bits-xmm` and narrowing to f32
 * via `cvtsd2ss` when `ety` is `"f32"` (skipping `cvtsd2ss` for +0.0).
 */
export function xaBeX64LoadOpXmmPooled(op: unknown, ety: unknown, xreg: unknown, locMap: unknown, vmap: unknown, fr: unknown, dataMap: unknown, st: unknown): unknown {
  if (al_eq(xaAirVOpTag(op), sym("imm-f"))) {
    const bits = xaBeA64ImmFBits(xaAirVOpArg1(op));
    if (al_equal(bits, 0n)) {
      return xaBeX64Emit([168n, xreg, xreg], st);
    } else {
      const st1 = xaBeX64EmitPoolV16Load(bits, 0n, "xbx_dfk_", xreg, st);
      if (al_equal(ety, "f32")) {
        return xaBeX64Emit([117n, xreg, xreg], st1);
      } else {
        return st1;
      }
    }
  } else {
    const st1 = xaBeX64LoadOpXmm(op, xreg, locMap, vmap, fr, dataMap, st);
    if ((al_equal(ety, "f32") && (!(al_eq(xaAirVOpTag(op), sym("var")))))) {
      return xaBeX64Emit([117n, xreg, xreg], st1);
    } else {
      return st1;
    }
  }
}

/** True when `ins` is a non-rbp SIB indexed load whose base or index register equals `r`. */
// local
function xaBeX64DclSibLoadP(ins: unknown, r: unknown): unknown {
  return (
    pairp(ins)
      ? (
        al_truthy((() => {
          switch (head(ins)) {
            case 40n:
            case 42n:
            case 44n:
            case 120n:
            case 187n:
            case 246n:
            case 247n:
            {
              return true;
            }
            default:
            {
              return null;
            }
          }
        })())
          ? (() => {
            const b = nth(2n, ins);
            const ix = nth(3n, ins);
            return (
              al_bool((!(b === 5n))) &&
              (al_bool((!(ix === 5n))) && (al_bool((b === r)) || al_bool((ix === r))))
            );
          })()
          : null
      )
      : null
  );
}

/**
 * True when `tgt` is safe as the inverted `(5 !cc tgt)` target from a cold stub's `(5/6 cc L); (7 tgt)`:
 * either a local label or a non-tail-guard `rt_*` runtime trap (never an external `xfn_*` function or `rt_tail_guard*`).
 */
// local
function xaBeX64DclErrTgtOkP(tgt: unknown): unknown {
  return al_or(
    xaBeX64PeepLocalLblP(tgt),
    () => (
      stringp(tgt)
        ? (
          (al_len(tgt) >= 4n)
            ? (
              al_truthy(stringEqAt(tgt, 0n, "rt_"))
                ? (
                  al_bool((!(al_equal(tgt, "rt_tail_guard")))) &&
                  al_bool((!(al_equal(tgt, "rt_tail_guard_chk"))))
                )
                : null
            )
            : null
        )
        : null
    )
  );
}

/**
 * Scan IR to collect `(1 r s); (0 L); <sib-load(r)>` candidates where every jump to `L` is a backward `(7 L)` or
 * invertible `(5/6 cc L); (7 L_err)` (from an out-of-line cold stub placed after `L`, preserving `cold-first`).
 */
// local
function xaBeX64DclScan(xs: unknown, coldFirst: unknown, seenM: unknown, badM: unknown, cjmpM: unknown, candM: unknown): unknown {
  if ((xs === null)) {
    return [badM, cjmpM, candM];
  } else {
    const ins = head(xs);
    const op = head(ins);
    const r1 = tail(xs);
    if (((op === 60n) || (op === 46n))) {
      return null;
    } else if ((op === 0n)) {
      return xaBeX64DclScan(r1, coldFirst, mapPut(seenM, head(tail(ins)), true), badM, cjmpM, candM);
    } else if ((op === 7n)) {
      const tgt = head(tail(ins));
      if ((al_truthy(xaBeX64PeepLocalLblP(tgt)) && seenM.has(tgt))) {
        return xaBeX64DclScan(r1, coldFirst, seenM, badM, mapPut(cjmpM, tgt, al_wrap(((cjmpM.has(tgt) ? (cjmpM.get(tgt) ?? null) : 0n) + 1n))), candM);
      } else {
        return xaBeX64DclScan(r1, coldFirst, seenM, mapPut(badM, tgt, true), cjmpM, candM);
      }
    } else if (((op === 5n) || (op === 6n))) {
      const tgt = nth(2n, ins);
      if ((al_truthy(xaBeX64PeepLocalLblP(tgt)) &&
        seenM.has(tgt) &&
        al_truthy(xaBeX64InvertibleCcP(nth(1n, ins))) &&
        pairp(r1) &&
        (head(head(r1)) === 7n) &&
        al_truthy(xaBeX64DclErrTgtOkP(head(tail(head(r1))))))) {
        return xaBeX64DclScan(tail(r1), coldFirst, seenM, mapPut(badM, head(tail(head(r1))), true), mapPut(cjmpM, tgt, al_wrap(((cjmpM.has(tgt) ? (cjmpM.get(tgt) ?? null) : 0n) + 1n))), candM);
      } else {
        return xaBeX64DclScan(r1, coldFirst, seenM, mapPut(badM, tgt, true), cjmpM, candM);
      }
    } else if (((op === 15n) || (op === 16n))) {
      return xaBeX64DclScan(r1, coldFirst, seenM, mapPut(badM, nth(2n, ins), true), cjmpM, candM);
    } else if (((op === 8n) || (op === 9n) || (op === 17n) || (op === 47n))) {
      return xaBeX64DclScan(r1, coldFirst, seenM, mapPut(badM, head(tail(ins)), true), cjmpM, candM);
    } else if (((op === 1n) && pairp(r1) && (head(head(r1)) === 0n) && pairp(tail(r1)))) {
      const r = nth(1n, ins);
      const s = nth(2n, ins);
      const lbl = head(tail(head(r1)));
      const ld = head(tail(r1));
      if (((!(r === s)) &&
        (!(r === 4n)) &&
        (!(r === 5n)) &&
        (!(s === 4n)) &&
        (!(s === 5n)) &&
        al_truthy(xaBeX64PeepLocalLblP(lbl)) &&
        (!(al_equal(head(r1), coldFirst))) &&
        (!(al_equal(lbl, coldFirst))) &&
        al_truthy(xaBeX64DclSibLoadP(ld, r)))) {
        return xaBeX64DclScan(r1, coldFirst, seenM, (candM.has(lbl) ? mapPut(badM, lbl, true) : badM), cjmpM, mapPut(candM, lbl, ld));
      } else {
        return xaBeX64DclScan(r1, coldFirst, seenM, badM, cjmpM, candM);
      }
    } else {
      return xaBeX64DclScan(r1, coldFirst, seenM, badM, cjmpM, candM);
    }
  }
}

/** Build `lbl -> (ld . fresh-lbl)` map using module-unique `.Ldcl_<lbl>` names for 1..2 backward stub returns. */
// local
function xaBeX64DclKeep(ks: unknown, badM: unknown, cjmpM: unknown, candM: unknown, keepM: unknown): unknown {
  if ((ks === null)) {
    return keepM;
  } else {
    const lbl = head(ks);
    const cnt = (cjmpM.has(lbl) ? (cjmpM.get(lbl) ?? null) : 0n);
    if (((!badM.has(lbl)) && (cnt >= 1n) && (cnt <= 2n))) {
      return xaBeX64DclKeep(tail(ks), badM, cjmpM, candM, mapPut(keepM, lbl, cons((candM.get(lbl) ?? null), (".Ldcl_" + al_str(lbl)))));
    } else {
      return xaBeX64DclKeep(tail(ks), badM, cjmpM, candM, keepM);
    }
  }
}

/**
 * Rewrite `(0 L); ld` to `ld; (0 L_new)`, `(7 L)` to `ld; (7 L_new)`, and `(5/6 cc L); (7 L_err)` to
 * `(5 !cc L_err); ld; (7 L_new)`, widening short branches (6 -> 5, 8 -> 7) so added bytes stay within rel32 range.
 */
// local
function xaBeX64DclRw(xs: unknown, keepM: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const op = head(ins);
    const r1 = tail(xs);
    if (((op === 0n) &&
      keepM.has(head(tail(ins))) &&
      pairp(r1) &&
      al_equal(head(r1), head((keepM.get(head(tail(ins))) ?? null))))) {
      const ent = (keepM.get(head(tail(ins))) ?? null);
      return xaBeX64DclRw(tail(r1), keepM, cons([0n, tail(ent)], cons(head(ent), acc)));
    } else if (((op === 7n) && keepM.has(head(tail(ins))))) {
      const ent = (keepM.get(head(tail(ins))) ?? null);
      return xaBeX64DclRw(r1, keepM, cons([7n, tail(ent)], cons(head(ent), acc)));
    } else if ((((op === 5n) || (op === 6n)) &&
      keepM.has(nth(2n, ins)) &&
      pairp(r1) &&
      (head(head(r1)) === 7n))) {
      const ent = (keepM.get(nth(2n, ins)) ?? null);
      const inv = [5n, xaBeX64InvertCc(nth(1n, ins)), head(tail(head(r1)))];
      return xaBeX64DclRw(tail(r1), keepM, cons([7n, tail(ent)], cons(head(ent), cons(inv, acc))));
    } else if ((op === 6n)) {
      return xaBeX64DclRw(r1, keepM, cons([5n, nth(1n, ins), nth(2n, ins)], acc));
    } else if ((op === 8n)) {
      return xaBeX64DclRw(r1, keepM, cons([7n, head(tail(ins))], acc));
    } else {
      return xaBeX64DclRw(r1, keepM, cons(ins, acc));
    }
  }
}

/** Update `ref-m` by replacing each duplicated cold-join label with its fresh post-load label. */
// local
function xaBeX64DclRefs(ks: unknown, keepM: unknown, refM: unknown): unknown {
  if (((ks === null) || (!mapp(refM)))) {
    return refM;
  } else {
    const lbl = head(ks);
    return xaBeX64DclRefs(tail(ks), keepM, mapPut(mapDel(refM, lbl), tail((keepM.get(lbl) ?? null)), true));
  }
}

/**
 * Duplicate a single hot-path SIB load into 1..2 cold stub return edges so hot `(1 r s); (0 L); ld(r)` fuses to `ld(s)`.
 * Returns `(new-ir . new-ref-m)`.
 */
export function xaBeX64LvDupColdLoad(irList: unknown, refM: unknown, coldFirst: unknown): unknown {
  if (((irList === null) || (refM === null))) {
    return cons(irList, refM);
  } else {
    const sc = xaBeX64DclScan(irList, coldFirst, new Map(), new Map(), new Map(), new Map());
    if (((sc === null) || (al_len(al_vec_ref(sc, 2n)) === 0n))) {
      return cons(irList, refM);
    } else {
      const km = xaBeX64DclKeep(mapKeys(al_vec_ref(sc, 2n)), al_vec_ref(sc, 0n), al_vec_ref(sc, 1n), al_vec_ref(sc, 2n), new Map());
      if ((al_len(km) === 0n)) {
        return cons(irList, refM);
      } else {
        return cons(xaBeX64DclRw(irList, km, null), xaBeX64DclRefs(mapKeys(km), km, refM));
      }
    }
  }
}

/**
 * Return `(gc-lo . init-bad-m)` from the function prologue (`push rbp; mov rbp, rsp; push N`), seeding `init-bad-m`
 * with NHR `r12`/`r13` save slots for `0x5A5A5A__` headers, or nil (fail-closed) when no canonical prologue is found.
 */
// local
function xaBeX64LvProGcLo(xs: unknown, lim: unknown): unknown {
  if (((xs === null) || (lim <= 0n))) {
    return null;
  } else if ((al_equal(head(xs), [18n, 5n]) &&
    pairp(tail(xs)) &&
    al_equal(head(tail(xs)), [1n, 5n, 4n]) &&
    pairp(tail(tail(xs))) &&
    (head(nth(2n, xs)) === 20n) &&
    numberp(head(tail(nth(2n, xs)))))) {
    const n = head(tail(nth(2n, xs)));
    if (((n >= 1515870720n) && (n <= 1515870975n))) {
      return cons(-8n, xaBeX64DssNhrMark(n, new Map()));
    } else if (((n >= 0n) && (n <= 100000n))) {
      return cons(al_wrap((-8n - al_wrap((8n * n)))), new Map());
    } else {
      return null;
    }
  } else {
    return xaBeX64LvProGcLo(tail(xs), al_wrap((lim - 1n)));
  }
}

/** Mark every 8-byte aligned offset overlapping `[off, off + w - 1]` in `bad-m`. */
// local
function xaBeX64LvMarkBadSpan(off: unknown, w: unknown, badM: unknown): unknown {
  const lo = (off & -8n);
  const hi = (al_wrap((off + al_wrap((w - 1n)))) & -8n);
  return xaBeX64LvMarkBadLoop(lo, hi, badM);
}

/** Tail-recursive range-fill helper for `xa-be-x64-lv-mark-bad-span`. */
// local
function xaBeX64LvMarkBadLoop(cur: unknown, hi: unknown, badM: unknown): unknown {
  if ((cur > hi)) {
    return badM;
  } else {
    return xaBeX64LvMarkBadLoop(al_wrap((cur + 8n)), hi, mapPut(badM, cur, true));
  }
}

/**
 * Prescan `xs` for strictly block-local 1-to-1 store->single-load raw stack slots (`off < gc-lo`, `off >= safe-min`).
 * Fails closed (returns nil) if `rbp` escapes into `[safe-min, gc-lo)` via `lea`, the frame header is written, or an
 * unknown op touches `rbp`. Same-block aligned 8-byte `movsd` (`96`/`95`) scratch uses on `tmp0..tmp3` stay block-local
 * without poisoning GPR emergency-scratch elimination on that slot.
 */
// local
function xaBeX64LvLsScan(xs: unknown, gcLo: unknown, safeMin: unknown, defdM: unknown, readM: unknown, badM: unknown): unknown {
  if ((xs === null)) {
    return xaBeX64LvLsFilter(mapKeys(readM), badM, new Map());
  } else {
    const ins = head(xs);
    const op = head(ins);
    const r1 = tail(xs);
    if (((op === 0n) ||
      (op === 5n) ||
      (op === 6n) ||
      (op === 7n) ||
      (op === 8n) ||
      (op === 9n) ||
      (op === 21n) ||
      (op === 59n) ||
      (op === 60n))) {
      return xaBeX64LvLsScan(r1, gcLo, safeMin, new Map(), readM, badM);
    } else if (((op === 3n) && (nth(1n, ins) === 5n))) {
      const off = nth(2n, ins);
      if (((off <= -1n) && (off >= -15n))) {
        return null;
      } else if (((off < gcLo) && (off >= safeMin) && ((off & 7n) === 0n) && (!badM.has(off)))) {
        return xaBeX64LvLsScan(r1, gcLo, safeMin, mapPut(defdM, off, sym("gpr")), readM, badM);
      } else {
        return xaBeX64LvLsScan(r1, gcLo, safeMin, defdM, readM, xaBeX64LvMarkBadSpan(off, 8n, badM));
      }
    } else if (((op === 2n) && (nth(2n, ins) === 5n))) {
      const off = nth(3n, ins);
      if (((off < gcLo) &&
        (off >= safeMin) &&
        ((off & 7n) === 0n) &&
        al_eq((defdM.get(off) ?? null), sym("gpr")) &&
        (!badM.has(off)))) {
        return xaBeX64LvLsScan(r1, gcLo, safeMin, mapDel(defdM, off), mapPut(readM, off, true), badM);
      } else {
        return xaBeX64LvLsScan(r1, gcLo, safeMin, mapDel(defdM, off), readM, xaBeX64LvMarkBadSpan(off, 8n, badM));
      }
    } else if (((op === 96n) && (nth(1n, ins) === 5n))) {
      const off = nth(2n, ins);
      if (((off <= -1n) && (off >= -15n))) {
        return null;
      } else if (((off < gcLo) && (off >= safeMin) && ((off & 7n) === 0n) && (!badM.has(off)))) {
        return xaBeX64LvLsScan(r1, gcLo, safeMin, mapPut(defdM, off, sym("xmm")), readM, badM);
      } else {
        return xaBeX64LvLsScan(r1, gcLo, safeMin, defdM, readM, xaBeX64LvMarkBadSpan(off, 8n, badM));
      }
    } else if (((op === 95n) && (nth(2n, ins) === 5n))) {
      const off = nth(3n, ins);
      if (((off < gcLo) &&
        (off >= safeMin) &&
        ((off & 7n) === 0n) &&
        al_eq((defdM.get(off) ?? null), sym("xmm")) &&
        (!badM.has(off)))) {
        return xaBeX64LvLsScan(r1, gcLo, safeMin, mapDel(defdM, off), readM, badM);
      } else {
        return xaBeX64LvLsScan(r1, gcLo, safeMin, mapDel(defdM, off), readM, xaBeX64LvMarkBadSpan(off, 8n, badM));
      }
    } else if (((op === 14n) && (nth(2n, ins) === 5n))) {
      const off = nth(3n, ins);
      if (((off >= gcLo) || (off < safeMin))) {
        return xaBeX64LvLsScan(r1, gcLo, safeMin, defdM, readM, badM);
      } else {
        return null;
      }
    } else if (((op === 148n) && ((nth(2n, ins) === 5n) || (nth(3n, ins) === 5n)))) {
      return null;
    } else if ((al_equal(ins, [18n, 5n]) ||
      al_equal(ins, [19n, 5n]) ||
      al_equal(ins, [1n, 5n, 4n]) ||
      al_equal(ins, [1n, 4n, 5n]))) {
      return xaBeX64LvLsScan(r1, gcLo, safeMin, defdM, readM, badM);
    } else if ((((op === 38n) || (op === 135n) || (op === 143n) || (op === 245n) || (op === 261n)) &&
      (nth(2n, ins) === 5n))) {
      return xaBeX64LvLsScan(r1, gcLo, safeMin, defdM, readM, xaBeX64LvMarkBadSpan(nth(3n, ins), 8n, badM));
    } else if ((((op === 39n) || (op === 136n) || (op === 142n) || (op === 144n)) && (nth(1n, ins) === 5n))) {
      const off = nth(2n, ins);
      if (((off <= -1n) && (off >= -15n))) {
        return null;
      } else {
        return xaBeX64LvLsScan(r1, gcLo, safeMin, defdM, readM, xaBeX64LvMarkBadSpan(off, 8n, badM));
      }
    } else if ((((op === 81n) ||
        (op === 97n) ||
        (op === 106n) ||
        (op === 111n) ||
        (op === 114n) ||
        (op === 121n) ||
        (op === 126n) ||
        (op === 127n) ||
        (op === 134n) ||
        (op === 171n)) &&
      (nth(2n, ins) === 5n))) {
      return xaBeX64LvLsScan(r1, gcLo, safeMin, defdM, readM, xaBeX64LvMarkBadSpan(nth(3n, ins), 32n, badM));
    } else if ((((op === 98n) ||
        (op === 107n) ||
        (op === 115n) ||
        (op === 122n) ||
        (op === 128n) ||
        (op === 151n)) &&
      (nth(1n, ins) === 5n))) {
      const off = nth(2n, ins);
      if (((off <= -1n) && (off >= -39n))) {
        return null;
      } else {
        return xaBeX64LvLsScan(r1, gcLo, safeMin, defdM, readM, xaBeX64LvMarkBadSpan(off, 32n, badM));
      }
    } else if ((((op === 40n) ||
        (op === 42n) ||
        (op === 44n) ||
        (op === 120n) ||
        (op === 187n) ||
        (op === 246n) ||
        (op === 247n) ||
        (op === 196n) ||
        (op === 197n) ||
        (op === 210n)) &&
      ((nth(2n, ins) === 5n) || (nth(3n, ins) === 5n)))) {
      return null;
    } else if ((((op === 41n) ||
        (op === 43n) ||
        (op === 45n) ||
        (op === 188n) ||
        (op === 190n) ||
        (op === 211n) ||
        (op === 248n)) &&
      ((nth(1n, ins) === 5n) || (nth(2n, ins) === 5n)))) {
      return null;
    } else if (((!((xaBeX64LvStep(ins, 0n, null, null, null, 0n) & 32n) === 0n)) ||
      ((xaBeX64LvStep(ins, 131071n, null, null, null, 65535n) & 32n) === 0n))) {
      return null;
    } else {
      return xaBeX64LvLsScan(r1, gcLo, safeMin, defdM, readM, badM);
    }
  }
}

/** True when block-local raw slot `off` is never read in the remaining block suffix `xs` before overwrite or segment end. */
export function xaBeX64LvLocalSlotDeadP(xs: unknown, off: unknown): unknown {
  if ((xs === null)) {
    return true;
  } else {
    const x = head(xs);
    const op = head(x);
    if ((((op === 2n) || (op === 95n)) && (nth(2n, x) === 5n) && (nth(3n, x) === off))) {
      return null;
    } else if ((((op === 3n) || (op === 96n)) && (nth(1n, x) === 5n) && (nth(2n, x) === off))) {
      return true;
    } else if (((op === 0n) ||
      (op === 5n) ||
      (op === 6n) ||
      (op === 7n) ||
      (op === 8n) ||
      (op === 9n) ||
      (op === 21n) ||
      (op === 59n) ||
      (op === 60n))) {
      return true;
    } else {
      return xaBeX64LvLocalSlotDeadP(tail(xs), off);
    }
  }
}

/** Keep only offsets in `ks` absent from `bad-m` (returning nil when none qualify). */
// local
function xaBeX64LvLsFilter(ks: unknown, badM: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    if ((al_len(acc) === 0n)) {
      return null;
    } else {
      return acc;
    }
  } else {
    return xaBeX64LvLsFilter(tail(ks), badM, (badM.has(head(ks)) ? acc : mapPut(acc, head(ks), true)));
  }
}

/** Compute the map of strictly block-local 1-to-1 raw scratch slots for `ir-list`, or nil when none exist. */
export function xaBeX64LvLocalSlots(irList: unknown, safeSlotMin: unknown): unknown {
  if (((safeSlotMin === null) || (safeSlotMin >= 0n) || (irList === null))) {
    return null;
  } else {
    const pro = xaBeX64LvProGcLo(irList, 16n);
    if (((pro === null) || (head(pro) >= 0n))) {
      return null;
    } else {
      return xaBeX64LvLsScan(irList, head(pro), safeSlotMin, new Map(), new Map(), tail(pro));
    }
  }
}

/** True when `r` is one of the 8 SysV caller-saved scratch GPRs (`rax, rcx, rdx, rsi, rdi, r8, r9, r10`). */
// local
function xaBeX64LvCallerGprP(r: unknown): unknown {
  return (
    al_bool((r === 0n)) ||
    (
      al_bool((r === 1n)) ||
      (
        al_bool((r === 2n)) ||
        (
          al_bool((r === 6n)) ||
          (al_bool((r === 7n)) || (al_bool((r === 8n)) || (al_bool((r === 9n)) || al_bool((r === 10n)))))
        )
      )
    )
  );
}

/** True when `ins` unconditionally overwrites `r` without reading `r`'s prior value. */
// local
function xaBeX64LvOvwNoReadP(ins: unknown, r: unknown): unknown {
  switch (head(ins)) {
    case 4n:
    case 16n:
    {
      return al_bool((nth(1n, ins) === r));
    }
    case 1n:
    case 2n:
    case 14n:
    case 38n:
    case 56n:
    case 135n:
    case 143n:
    case 189n:
    case 245n:
    case 261n:
    {
      return (al_bool((nth(1n, ins) === r)) && al_bool((!(nth(2n, ins) === r))));
    }
    case 40n:
    case 42n:
    case 44n:
    case 120n:
    case 148n:
    case 187n:
    case 246n:
    case 247n:
    {
      return (
        al_bool((nth(1n, ins) === r)) &&
        (al_bool((!(nth(2n, ins) === r))) && al_bool((!(nth(3n, ins) === r))))
      );
    }
    case 77n:
    {
      return (al_bool((nth(1n, ins) === r)) && al_bool((!(nth(2n, ins) === r))));
    }
    case 145n:
    {
      return (al_bool((nth(2n, ins) === r)) && al_bool((!(nth(3n, ins) === r))));
    }
    case 163n:
    {
      return (al_bool((nth(1n, ins) === r)) && al_bool((nth(2n, ins) === r)));
    }
    default:
    {
      return null;
    }
  }
}

/**
 * Return the GPR read/write bitmask of an explicit-operand instruction safe for emergency-scratch register renaming
 * away from `[rbp+off]`, or -1 if disallowed. Excludes `op 15` (`lea rip`) to preserve MIR label-escape invariants.
 */
// local
function xaBeX64LvEmgRwMask(ins: unknown, off: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case 1n:
    case 22n:
    case 23n:
    case 24n:
    case 25n:
    case 26n:
    case 27n:
    case 28n:
    case 263n:
    case 37n:
    case 56n:
    case 77n:
    case 163n:
    case 189n:
    {
      return (al_wrap((1n << (nth(1n, ins) & 63n))) | al_wrap((1n << (nth(2n, ins) & 63n))));
    }
    case 4n:
    case 10n:
    case 11n:
    case 12n:
    case 16n:
    case 31n:
    case 32n:
    case 33n:
    case 34n:
    case 35n:
    case 36n:
    case 61n:
    case 62n:
    case 141n:
    {
      return al_wrap((1n << (nth(1n, ins) & 63n)));
    }
    case 140n:
    {
      return al_wrap((1n << (nth(2n, ins) & 63n)));
    }
    case 145n:
    {
      return (al_wrap((1n << (nth(2n, ins) & 63n))) | al_wrap((1n << (nth(3n, ins) & 63n))));
    }
    case 2n:
    case 38n:
    case 135n:
    case 143n:
    case 245n:
    case 261n:
    {
      if (((nth(2n, ins) === 5n) &&
        (nth(3n, ins) <= al_wrap((off + 7n))) &&
        (nth(3n, ins) >= al_wrap((off - 7n))))) {
        return -1n;
      } else {
        return (al_wrap((1n << (nth(1n, ins) & 63n))) | al_wrap((1n << (nth(2n, ins) & 63n))));
      }
    }
    case 14n:
    {
      if ((nth(2n, ins) === 5n)) {
        return -1n;
      } else {
        return (al_wrap((1n << (nth(1n, ins) & 63n))) | al_wrap((1n << (nth(2n, ins) & 63n))));
      }
    }
    case 3n:
    case 39n:
    case 136n:
    case 144n:
    {
      if (((nth(1n, ins) === 5n) &&
        (nth(2n, ins) <= al_wrap((off + 7n))) &&
        (nth(2n, ins) >= al_wrap((off - 7n))))) {
        return -1n;
      } else {
        return (al_wrap((1n << (nth(1n, ins) & 63n))) | al_wrap((1n << (nth(3n, ins) & 63n))));
      }
    }
    case 142n:
    {
      if (((nth(1n, ins) === 5n) &&
        (nth(2n, ins) <= al_wrap((off + 7n))) &&
        (nth(2n, ins) >= al_wrap((off - 7n))))) {
        return -1n;
      } else {
        return al_wrap((1n << (nth(1n, ins) & 63n)));
      }
    }
    case 40n:
    case 42n:
    case 44n:
    case 120n:
    case 148n:
    case 187n:
    case 246n:
    case 247n:
    {
      if (((nth(2n, ins) === 5n) || (nth(3n, ins) === 5n))) {
        return -1n;
      } else {
        return (al_wrap((1n << (nth(1n, ins) & 63n))) | (al_wrap((1n << (nth(2n, ins) & 63n))) | al_wrap((1n << (nth(3n, ins) & 63n)))));
      }
    }
    case 41n:
    case 43n:
    case 45n:
    case 188n:
    case 248n:
    {
      if (((nth(1n, ins) === 5n) || (nth(2n, ins) === 5n))) {
        return -1n;
      } else {
        return (al_wrap((1n << (nth(1n, ins) & 63n))) | (al_wrap((1n << (nth(2n, ins) & 63n))) | al_wrap((1n << (nth(3n, ins) & 63n)))));
      }
    }
    default:
    {
      return -1n;
    }
  }
}

/** Substitute GPR `r` with caller-saved GPR `f` in an instruction approved by `xa-be-x64-lv-emg-rw-mask`. */
// local
function xaBeX64LvEmgSubIns(ins: unknown, r: unknown, f: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case 4n:
    case 10n:
    case 11n:
    case 12n:
    case 15n:
    case 16n:
    case 31n:
    case 32n:
    case 33n:
    case 34n:
    case 35n:
    case 36n:
    case 61n:
    case 62n:
    case 141n:
    {
      if ((nth(1n, ins) === r)) {
        return cons(op, cons(f, tail(tail(ins))));
      } else {
        return ins;
      }
    }
    case 140n:
    {
      if ((nth(2n, ins) === r)) {
        return [140n, nth(1n, ins), f];
      } else {
        return ins;
      }
    }
    case 1n:
    case 22n:
    case 23n:
    case 24n:
    case 25n:
    case 26n:
    case 27n:
    case 28n:
    case 263n:
    case 37n:
    case 56n:
    case 163n:
    case 189n:
    {
      const a = nth(1n, ins);
      const b = nth(2n, ins);
      if (((a === r) || (b === r))) {
        return [op, ((a === r) ? f : a), ((b === r) ? f : b)];
      } else {
        return ins;
      }
    }
    case 2n:
    case 14n:
    case 38n:
    case 77n:
    case 135n:
    case 143n:
    case 245n:
    case 261n:
    {
      const a = nth(1n, ins);
      const b = nth(2n, ins);
      if (((a === r) || (b === r))) {
        return [op, ((a === r) ? f : a), ((b === r) ? f : b), nth(3n, ins)];
      } else {
        return ins;
      }
    }
    case 3n:
    case 39n:
    case 136n:
    case 144n:
    {
      const a = nth(1n, ins);
      const c = nth(3n, ins);
      if (((a === r) || (c === r))) {
        return [op, ((a === r) ? f : a), nth(2n, ins), ((c === r) ? f : c)];
      } else {
        return ins;
      }
    }
    case 142n:
    {
      if ((nth(1n, ins) === r)) {
        return [142n, f, nth(2n, ins), nth(3n, ins)];
      } else {
        return ins;
      }
    }
    case 145n:
    {
      const a = nth(2n, ins);
      const b = nth(3n, ins);
      if (((a === r) || (b === r))) {
        return [145n, nth(1n, ins), ((a === r) ? f : a), ((b === r) ? f : b)];
      } else {
        return ins;
      }
    }
    case 40n:
    case 41n:
    case 42n:
    case 43n:
    case 44n:
    case 45n:
    case 120n:
    case 187n:
    case 188n:
    case 246n:
    case 247n:
    case 248n:
    {
      const a = nth(1n, ins);
      const b = nth(2n, ins);
      const c = nth(3n, ins);
      if (((a === r) || (b === r) || (c === r))) {
        const na = ((a === r) ? f : a);
        const nb = ((b === r) ? f : b);
        const nc = ((c === r) ? f : c);
        const t4 = tail(tail(tail(tail(ins))));
        if (pairp(t4)) {
          return [op, na, nb, nc, head(t4)];
        } else {
          return [op, na, nb, nc];
        }
      } else {
        return ins;
      }
    }
    case 148n:
    {
      const a = nth(1n, ins);
      const b = nth(2n, ins);
      const c = nth(3n, ins);
      if (((a === r) || (b === r) || (c === r))) {
        return [148n, ((a === r) ? f : a), ((b === r) ? f : b), ((c === r) ? f : c), nth(4n, ins), nth(5n, ins)];
      } else {
        return ins;
      }
    }
    default:
    {
      return ins;
    }
  }
}

/** Map `xa-be-x64-lv-emg-sub-ins` across forward list `xs`, building reversed `acc`. */
// local
function xaBeX64LvEmgSubList(xs: unknown, r: unknown, f: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xaBeX64LvEmgSubList(tail(xs), r, f, cons(xaBeX64LvEmgSubIns(head(xs), r, f), acc));
  }
}

/** Union of `xa-be-x64-lv-emg-rw-mask` over `xs`. */
// local
function xaBeX64LvEmgRwAll(xs: unknown, off: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return acc;
  } else {
    return xaBeX64LvEmgRwAll(tail(xs), off, (acc | xaBeX64LvEmgRwMask(head(xs), off)));
  }
}

/**
 * Scan up to `steps` straight-line instructions after `(3 5 off r)` for its matching reload `(2 r 5 off)`.
 * Returns `(list mid-fwd l-reload tail-o tail-l rw-all)` or nil.
 */
// local
function xaBeX64LvEmgFind(xs: unknown, ls: unknown, off: unknown, r: unknown, steps: unknown, rwAcc: unknown, midRev: unknown): unknown {
  if (((xs === null) || (steps <= 0n))) {
    return null;
  } else {
    const x = head(xs);
    const lx = head(ls);
    if (((head(x) === 2n) && (nth(1n, x) === r) && (nth(2n, x) === 5n) && (nth(3n, x) === off))) {
      if ((midRev === null)) {
        return null;
      } else {
        return [reverse(midRev), lx, tail(xs), tail(ls), rwAcc];
      }
    } else {
      const rw = xaBeX64LvEmgRwMask(x, off);
      if ((rw < 0n)) {
        return null;
      } else {
        return xaBeX64LvEmgFind(tail(xs), tail(ls), off, r, al_wrap((steps - 1n)), (rwAcc | rw), cons(x, midRev));
      }
    }
  }
}

/**
 * Eliminate a block-local emergency scratch save/restore `(3 5 off r) <mid> (2 r 5 off)` using a dead caller-saved GPR.
 * Returns `(list nlive new-out new-lives)` or nil.
 */
export function xaBeX64LvElimEmgSc(ins: unknown, out: unknown, outLives: unknown, localSlotM: unknown, lblToBid: unknown, liveInM: unknown, callArityM: unknown, retMask: unknown): unknown {
  const off = nth(2n, ins);
  const r = nth(3n, ins);
  if (((localSlotM === null) ||
    (!(nth(1n, ins) === 5n)) ||
    (!al_truthy(xaBeX64LvCallerGprP(r))) ||
    (!localSlotM.has(off)))) {
    return null;
  } else {
    const hit = xaBeX64LvEmgFind(out, outLives, off, r, 8n, 0n, null);
    if ((hit === null)) {
      return null;
    } else {
      const mid = nth(0n, hit);
      const lRel = nth(1n, hit);
      const tailO = nth(2n, hit);
      const tailL = nth(3n, hit);
      const rwAll = nth(4n, hit);
      const m0 = head(mid);
      const mTail = tail(mid);
      const busyGen = ((lRel | rwAll) | al_wrap((1n << (r & 63n))));
      const rewRev = (((head(m0) === 1n) &&
        (nth(1n, m0) === r) &&
        (!(nth(2n, m0) === r)) &&
        al_truthy(xaBeX64LvCallerGprP(nth(2n, m0))) &&
        (((lRel | xaBeX64LvEmgRwAll(mTail, off, 0n)) & al_wrap((1n << (nth(2n, m0) & 63n)))) === 0n)) ? xaBeX64LvEmgSubList(mTail, r, nth(2n, m0), null) : (((head(m0) === 1n) &&
        (nth(1n, m0) === r) &&
        (nth(2n, m0) === 11n) &&
        pairp(mTail) &&
        al_truthy((() => {
          const m1 = head(mTail);
          return (
            al_truthy((() => {
              switch (head(m1)) {
                case 23n:
                case 25n:
                case 26n:
                case 27n:
                case 37n:
                {
                  return true;
                }
                default:
                {
                  return null;
                }
              }
            })())
              ? (
                (nth(1n, m1) === r)
                  ? (
                    (!(nth(2n, m1) === r))
                      ? (
                        (!(nth(2n, m1) === 11n))
                          ? (
                            al_truthy(xaBeX64LvCallerGprP(nth(2n, m1)))
                              ? al_bool((((lRel | xaBeX64LvEmgRwAll(tail(mTail), off, 0n)) & al_wrap((1n << (nth(2n, m1) & 63n)))) === 0n))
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
        })())) ? (() => {
        const m1 = head(mTail);
        const s = nth(2n, m1);
        return xaBeX64LvEmgSubList(tail(mTail), r, s, [[head(m1), s, 11n]]);
      })() : (al_truthy(xaBeX64LvOvwNoReadP(m0, r)) ? (() => {
        const f = xaBeX64LvPickFreeSc(-1n, busyGen, [10n, 1n, 2n, 6n, 7n, 8n, 9n, 0n]);
        if ((f < 0n)) {
          return null;
        } else {
          return xaBeX64LvEmgSubList(mid, r, f, null);
        }
      })() : null)));
      if ((rewRev === null)) {
        return null;
      } else {
        return xaBeX64LvPrependRewritten(rewRev, lRel, tailO, tailL, lblToBid, liveInM, callArityM, retMask);
      }
    }
  }
}

/**
 * Fold `(4 s imm32)` + `(22/23/24/25/26/27 dst s)` into immediate ALU/cmp, or `(4 s imm32)` + `(3 5 off s)`
 * into `(142 5 off imm32)` (`movq $imm32, off(%rbp)`) when `s` is dead in `l0`.
 */
export function xaBeX64LvFoldImmAlu(ins: unknown, rem: unknown, o0: unknown, l0: unknown, out: unknown, outLives: unknown, lblToBid: unknown, liveInM: unknown, callArityM: unknown, retMask: unknown): unknown {
  const s = nth(1n, ins);
  const imm = nth(2n, ins);
  const o0Op = head(o0);
  const nop = (() => {
    switch (o0Op) {
      case 22n:
      {
        return 10n;
      }
      case 23n:
      {
        return 11n;
      }
      case 24n:
      {
        return 12n;
      }
      case 25n:
      {
        return 32n;
      }
      case 26n:
      {
        return 31n;
      }
      case 27n:
      {
        return 33n;
      }
      default:
      {
        return 0n;
      }
    }
  })();
  if (((nop > 0n) &&
    numberp(imm) &&
    al_truthy(xaBeX64I32Fits(imm)) &&
    (!(s === 4n)) &&
    (!(s === 5n)) &&
    (nth(2n, o0) === s) &&
    (!(nth(1n, o0) === s)) &&
    (!(nth(1n, o0) === 4n)) &&
    (!(nth(1n, o0) === 5n)) &&
    ((l0 & al_wrap((1n << (s & 63n)))) === 0n))) {
    const nins = [nop, nth(1n, o0), imm];
    const nlive = xaBeX64LvStep(nins, l0, lblToBid, liveInM, callArityM, retMask);
    return [rem, nlive, cons(nins, tail(out)), cons(l0, tail(outLives))];
  } else if (((o0Op === 3n) &&
    (nth(1n, o0) === 5n) &&
    (nth(3n, o0) === s) &&
    numberp(imm) &&
    al_truthy(xaBeX64I32Fits(imm)) &&
    (!(s === 4n)) &&
    (!(s === 5n)) &&
    ((l0 & al_wrap((1n << (s & 63n)))) === 0n))) {
    const nins = [142n, 5n, nth(2n, o0), imm];
    const nlive = xaBeX64LvStep(nins, l0, lblToBid, liveInM, callArityM, retMask);
    return [rem, nlive, cons(nins, tail(out)), cons(l0, tail(outLives))];
  } else {
    return null;
  }
}

/** True when `o0` is a narrow store whose value register is `dst` (not base/idx) and width `<= w`. */
// local
function xaBeX64LvSextStoreSub(w: unknown, dst: unknown, src: unknown, o0: unknown): unknown {
  const xop = head(o0);
  if ((((xop === 39n) || ((xop === 144n) && (w >= 16n)) || ((xop === 136n) && (w >= 32n))) &&
    (nth(3n, o0) === dst) &&
    (!(nth(1n, o0) === dst)))) {
    return [xop, nth(1n, o0), nth(2n, o0), src];
  } else if ((((xop === 41n) || (((xop === 43n) || (xop === 248n)) && (w >= 32n))) &&
    (nth(3n, o0) === dst) &&
    (!(nth(1n, o0) === dst)) &&
    (!(nth(2n, o0) === dst)))) {
    const t4 = tail(tail(tail(tail(o0))));
    if (pairp(t4)) {
      return [xop, nth(1n, o0), nth(2n, o0), src, head(t4)];
    } else {
      return [xop, nth(1n, o0), nth(2n, o0), src];
    }
  } else {
    return null;
  }
}

/** Drop `(145 w dst src)` (`movsx`, including `dst == src`) right before a narrow store consuming `dst` when `dst` dies. */
export function xaBeX64LvFoldSextStore(ins: unknown, rem: unknown, o0: unknown, l0: unknown, out: unknown, outLives: unknown, lblToBid: unknown, liveInM: unknown, callArityM: unknown, retMask: unknown): unknown {
  const w = nth(1n, ins);
  const dst = nth(2n, ins);
  const src = nth(3n, ins);
  if ((((w === 8n) || (w === 16n) || (w === 32n)) &&
    (!(dst === 4n)) &&
    (!(dst === 5n)) &&
    (!(src === 4n)) &&
    (!(src === 5n)) &&
    ((l0 & al_wrap((1n << (dst & 63n)))) === 0n))) {
    const nins = xaBeX64LvSextStoreSub(w, dst, src, o0);
    if ((nins === null)) {
      return null;
    } else {
      const nlive = xaBeX64LvStep(nins, l0, lblToBid, liveInM, callArityM, retMask);
      return [rem, nlive, cons(nins, tail(out)), cons(l0, tail(outLives))];
    }
  } else {
    return null;
  }
}

/**
 * Unscale tagged-shift roundtrips right after a 32-bit or narrower load (`movslq`/`movl`/`movzbl`/`movzwl`):
 * `(shl r 3; add/sub r 8*K; sar r 3)` -> `(add/sub r K)`, `(shl r 3; lea d [r+8*K]; sar d 3)` -> `(lea d [r+K])`,
 * and `(mov s r; shl s 3; lea d [s+8*K]; sar d 3)` -> `(mov s r; shl s 3; lea d [r+K])`.
 */
export function xaBeX64LvUnscaleNarrow(ins: unknown, rem: unknown, out: unknown, outLives: unknown, lblToBid: unknown, liveInM: unknown, callArityM: unknown, retMask: unknown): unknown {
  const r = nth(1n, ins);
  if (((r === 4n) || (r === 5n) || (tail(out) === null) || (tail(tail(out)) === null))) {
    return null;
  } else {
    const o0 = nth(0n, out);
    const o1 = nth(1n, out);
    const o2 = nth(2n, out);
    const l1 = nth(1n, outLives);
    const l2 = nth(2n, outLives);
    if (((head(o0) === 34n) &&
      (nth(1n, o0) === r) &&
      al_equal(nth(2n, o0), 3n) &&
      ((head(o1) === 11n) || (head(o1) === 12n)) &&
      (nth(1n, o1) === r) &&
      numberp(nth(2n, o1)) &&
      ((nth(2n, o1) & 7n) === 0n) &&
      (head(o2) === 36n) &&
      (nth(1n, o2) === r) &&
      al_equal(nth(2n, o2), 3n) &&
      ((l2 & 65536n) === 0n))) {
      const k = (nth(2n, o1) >> 3n);
      const rev = ((k === 0n) ? [ins] : [[head(o1), r, k], ins]);
      const res = xaBeX64LvPrependRewritten(
        rev,
        l2,
        tail(tail(tail(out))),
        tail(tail(tail(outLives))),
        lblToBid,
        liveInM,
        callArityM,
        retMask
      );
      return [rem, nth(0n, res), nth(1n, res), nth(2n, res)];
    } else if (((head(o0) === 34n) &&
      (nth(1n, o0) === r) &&
      al_equal(nth(2n, o0), 3n) &&
      (head(o1) === 14n) &&
      (nth(2n, o1) === r) &&
      (!(nth(1n, o1) === 4n)) &&
      (!(nth(1n, o1) === 5n)) &&
      numberp(nth(3n, o1)) &&
      ((nth(3n, o1) & 7n) === 0n) &&
      ((nth(1n, o1) === r) || ((l1 & al_wrap((1n << (r & 63n)))) === 0n)) &&
      (head(o2) === 36n) &&
      (nth(1n, o2) === nth(1n, o1)) &&
      al_equal(nth(2n, o2), 3n) &&
      ((l2 & 65536n) === 0n))) {
      const d = nth(1n, o1);
      const k = (nth(3n, o1) >> 3n);
      const nlea = ((k === 0n) ? ((d === r) ? null : [1n, d, r]) : [14n, d, r, k]);
      const rev = ((nlea === null) ? [ins] : [nlea, ins]);
      const res = xaBeX64LvPrependRewritten(
        rev,
        l2,
        tail(tail(tail(out))),
        tail(tail(tail(outLives))),
        lblToBid,
        liveInM,
        callArityM,
        retMask
      );
      return [rem, nth(0n, res), nth(1n, res), nth(2n, res)];
    } else if ((pairp(tail(tail(tail(out)))) &&
      (head(o0) === 1n) &&
      (nth(2n, o0) === r) &&
      (!(nth(1n, o0) === r)) &&
      al_truthy((() => {
        const s = nth(1n, o0);
        const o3 = nth(3n, out);
        const l3 = nth(3n, outLives);
        return (
          al_bool((head(o1) === 34n)) &&
          (
            al_bool((nth(1n, o1) === s)) &&
            (
              al_equal(nth(2n, o1), 3n) &&
              (
                al_bool((head(o2) === 14n)) &&
                (
                  al_bool((nth(2n, o2) === s)) &&
                  (
                    al_bool((!(nth(1n, o2) === s))) &&
                    (
                      al_bool((!(nth(1n, o2) === r))) &&
                      (
                        al_bool((!(nth(1n, o2) === 4n))) &&
                        (
                          al_bool((!(nth(1n, o2) === 5n))) &&
                          (
                            numberp(nth(3n, o2)) &&
                            (
                              al_bool(((nth(3n, o2) & 7n) === 0n)) &&
                              (
                                al_bool((head(o3) === 36n)) &&
                                (
                                  al_bool((nth(1n, o3) === nth(1n, o2))) &&
                                  (al_equal(nth(2n, o3), 3n) && al_bool(((l3 & 65536n) === 0n)))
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
      })()))) {
      const d = nth(1n, o2);
      const k = (nth(3n, o2) >> 3n);
      const l3 = nth(3n, outLives);
      const nlea = ((k === 0n) ? [1n, d, r] : [14n, d, r, k]);
      const rev = [nlea, o1, o0, ins];
      const res = xaBeX64LvPrependRewritten(
        rev,
        l3,
        tail(tail(tail(tail(out)))),
        tail(tail(tail(tail(outLives)))),
        lblToBid,
        liveInM,
        callArityM,
        retMask
      );
      return [rem, nth(0n, res), nth(1n, res), nth(2n, res)];
    } else {
      return null;
    }
  }
}

/** True when straight-line op `x` reads no hardware flags and touches no register in `r1-bit` (safe between `shl` pair). */
// local
function xaBeX64LvShlMidOkP(x: unknown, r1Bit: unknown): unknown {
  const op = head(x);
  return (
    al_truthy((() => {
      switch (op) {
        case 1n:
        case 2n:
        case 4n:
        case 11n:
        case 12n:
        case 14n:
        case 15n:
        case 16n:
        case 23n:
        case 24n:
        case 25n:
        case 26n:
        case 27n:
        case 31n:
        case 32n:
        case 33n:
        case 34n:
        case 35n:
        case 36n:
        case 37n:
        case 38n:
        case 40n:
        case 42n:
        case 44n:
        case 56n:
        case 120n:
        case 135n:
        case 143n:
        case 145n:
        case 148n:
        case 163n:
        case 187n:
        case 189n:
        case 245n:
        case 246n:
        case 247n:
        case 261n:
        {
          return true;
        }
        default:
        {
          return null;
        }
      }
    })())
      ? (() => {
        const rw = xaBeX64LvEmgRwMask(x, 1n);
        return (al_bool((rw >= 0n)) && al_bool(((rw & r1Bit) === 0n)));
      })()
      : null
  );
}

/** Scan up to `steps` non-flag-reading ops past `(34 r1 k)` for `(34 r2 k); (25/26/27 d s)` combining `r1` and `r2`. */
// local
function xaBeX64LvShlDistScan(r1: unknown, k: unknown, r1Bit: unknown, xs: unknown, ls: unknown, steps: unknown, midRev: unknown): unknown {
  if (((xs === null) || (tail(xs) === null))) {
    return null;
  } else {
    const x = head(xs);
    const x1 = head(tail(xs));
    const l1 = head(tail(ls));
    if (((head(x) === 34n) &&
      al_equal(nth(2n, x), k) &&
      (!(nth(1n, x) === r1)) &&
      (!(nth(1n, x) === 4n)) &&
      (!(nth(1n, x) === 5n)) &&
      al_truthy((() => {
        switch (head(x1)) {
          case 25n:
          case 26n:
          case 27n:
          {
            return true;
          }
          default:
          {
            return null;
          }
        }
      })()) &&
      al_truthy((() => {
        const r2 = nth(1n, x);
        const d = nth(1n, x1);
        const s = nth(2n, x1);
        return (
          ((al_bool((d === r1)) && al_bool((s === r2))) || (al_bool((d === r2)) && al_bool((s === r1)))) &&
          (al_bool(((l1 & 65536n) === 0n)) && al_bool(((l1 & al_wrap((1n << (s & 63n)))) === 0n)))
        );
      })()))) {
      return [cons([34n, nth(1n, x1), k], cons(x1, midRev)), l1, tail(tail(xs)), tail(tail(ls))];
    } else if ((steps <= 0n)) {
      return null;
    } else if (al_truthy(xaBeX64LvShlMidOkP(x, r1Bit))) {
      return xaBeX64LvShlDistScan(r1, k, r1Bit, tail(xs), tail(ls), al_wrap((steps - 1n)), cons(x, midRev));
    } else {
      return null;
    }
  }
}

/**
 * Distribute `(shl r1 k) ... (shl r2 k); (or/and/xor d s)` into `... (or/and/xor d s); (shl d k)` when `s` and flags die,
 * cascading once on the newly produced `(shl d k)` so 4-way bit-packed trees collapse to a single trailing shift.
 */
export function xaBeX64LvFoldShlDist(ins: unknown, rem: unknown, out: unknown, outLives: unknown, lblToBid: unknown, liveInM: unknown, callArityM: unknown, retMask: unknown): unknown {
  const r1 = nth(1n, ins);
  const k = nth(2n, ins);
  if (((!numberp(k)) || (k < 1n) || (k > 63n) || (r1 === 4n) || (r1 === 5n))) {
    return null;
  } else {
    const hit = xaBeX64LvShlDistScan(r1, k, al_wrap((1n << (r1 & 63n))), out, outLives, 12n, null);
    if ((hit === null)) {
      return null;
    } else {
      const rev0 = nth(0n, hit);
      const d1 = nth(1n, head(rev0));
      const hit2 = xaBeX64LvShlDistScan(d1, k, al_wrap((1n << (d1 & 63n))), nth(2n, hit), nth(3n, hit), 12n, null);
      const res = (
        (hit2 === null)
          ? xaBeX64LvPrependRewritten(
            rev0,
            nth(1n, hit),
            nth(2n, hit),
            nth(3n, hit),
            lblToBid,
            liveInM,
            callArityM,
            retMask
          )
          : xaBeX64LvPrependRewritten(
            xaAppendFast(nth(0n, hit2), tail(rev0)),
            nth(1n, hit2),
            nth(2n, hit2),
            nth(3n, hit2),
            lblToBid,
            liveInM,
            callArityM,
            retMask
          )
      );
      return [rem, nth(0n, res), nth(1n, res), nth(2n, res)];
    }
  }
}

/** Rewrite `mov r, s; <rmw r, ...>; <store(r)>` to operate in-place on dead `s`, eliminating the scratch copy. */
export function xaBeX64LvFoldMovRmwSt(r: unknown, s: unknown, rem: unknown, o0: unknown, out: unknown, outLives: unknown, lblToBid: unknown, liveInM: unknown, callArityM: unknown, retMask: unknown): unknown {
  if (((tail(out) === null) || (r === s) || (r === 4n) || (r === 5n) || (s === 4n) || (s === 5n))) {
    return null;
  } else {
    const o0Op = head(o0);
    const o1 = nth(1n, out);
    const l1 = nth(1n, outLives);
    const rmwOk = (
      al_truthy((() => {
        switch (o0Op) {
          case 11n:
          case 12n:
          case 23n:
          case 24n:
          case 25n:
          case 26n:
          case 27n:
          case 31n:
          case 32n:
          case 33n:
          case 34n:
          case 35n:
          case 36n:
          case 37n:
          {
            return true;
          }
          default:
          {
            return null;
          }
        }
      })())
        ? (
          al_bool((nth(1n, o0) === r)) &&
          (
            al_bool((!(al_truthy((() => {
              switch (o0Op) {
                case 23n:
                case 24n:
                case 25n:
                case 26n:
                case 27n:
                case 37n:
                {
                  return true;
                }
                default:
                {
                  return null;
                }
              }
            })())))) ||
            (al_bool((!(nth(2n, o0) === s))) && al_bool((!(nth(2n, o0) === r))))
          )
        )
        : null
    );
    const stRw = (
      al_truthy(rmwOk)
        ? (() => {
          const op1 = head(o1);
          if ((al_truthy((() => {
              switch (op1) {
                case 3n:
                case 39n:
                case 136n:
                case 144n:
                {
                  return true;
                }
                default:
                {
                  return null;
                }
              }
            })()) &&
            (nth(3n, o1) === r) &&
            (!(nth(1n, o1) === r)) &&
            (!(nth(1n, o1) === s)))) {
            return [op1, nth(1n, o1), nth(2n, o1), s];
          } else if ((al_truthy((() => {
              switch (op1) {
                case 41n:
                case 43n:
                case 45n:
                case 188n:
                case 248n:
                {
                  return true;
                }
                default:
                {
                  return null;
                }
              }
            })()) &&
            (nth(3n, o1) === r) &&
            (!(nth(1n, o1) === r)) &&
            (!(nth(2n, o1) === r)) &&
            (!(nth(1n, o1) === s)) &&
            (!(nth(2n, o1) === s)))) {
            const t4 = tail(tail(tail(tail(o1))));
            if (pairp(t4)) {
              return [op1, nth(1n, o1), nth(2n, o1), s, head(t4)];
            } else {
              return [op1, nth(1n, o1), nth(2n, o1), s];
            }
          } else {
            return null;
          }
        })()
        : null
    );
    if (((!(stRw === null)) &&
      ((l1 & al_wrap((1n << (r & 63n)))) === 0n) &&
      ((l1 & al_wrap((1n << (s & 63n)))) === 0n))) {
      const no0 = cons(o0Op, cons(s, tail(tail(o0))));
      const res = xaBeX64LvPrependRewritten(
        [stRw, no0],
        l1,
        tail(tail(out)),
        tail(tail(outLives)),
        lblToBid,
        liveInM,
        callArityM,
        retMask
      );
      return [rem, nth(0n, res), nth(1n, res), nth(2n, res)];
    } else {
      return null;
    }
  }
}

/** Extra `setcc; movzx` folds: drop redundant `and r, 1` / `mov d, r; and d, 1`, and fuse spilled `mov [rbp+off], r; test r, r; jcc`. */
export function xaBeX64LvRwSetccExtra(ins: unknown, rem: unknown, o0: unknown, out: unknown, outLives: unknown, lblToBid: unknown, liveInM: unknown, callArityM: unknown, retMask: unknown): unknown {
  const r = nth(2n, ins);
  if ((pairp(tail(out)) &&
    al_truthy((() => {
      const o1 = nth(1n, out);
      const l1 = nth(1n, outLives);
      return (
        al_bool((head(o1) === 31n)) &&
        (al_bool((nth(1n, o1) === r)) && (al_equal(nth(2n, o1), 1n) && al_bool(((l1 & 65536n) === 0n))))
      );
    })()))) {
    const l1 = nth(1n, outLives);
    const lzx = xaBeX64LvStep(o0, l1, lblToBid, liveInM, callArityM, retMask);
    const nlive = ((l1 & (131071n ^ al_wrap((1n << (r & 63n))))) | 65536n);
    return [rem, nlive, cons(ins, cons(o0, tail(tail(out)))), cons(lzx, cons(l1, tail(tail(outLives))))];
  } else if ((pairp(tail(out)) &&
    pairp(tail(tail(out))) &&
    al_truthy((() => {
      const o1 = nth(1n, out);
      const o2 = nth(2n, out);
      const l2 = nth(2n, outLives);
      return (
        al_bool((head(o1) === 1n)) &&
        (
          al_bool((nth(2n, o1) === r)) &&
          (
            al_bool((head(o2) === 31n)) &&
            (
              al_bool((nth(1n, o2) === nth(1n, o1))) &&
              (al_equal(nth(2n, o2), 1n) && al_bool(((l2 & 65536n) === 0n)))
            )
          )
        )
      );
    })()))) {
    const o1 = nth(1n, out);
    const l2 = nth(2n, outLives);
    const lmv = xaBeX64LvStep(o1, l2, lblToBid, liveInM, callArityM, retMask);
    const lzx = xaBeX64LvStep(o0, lmv, lblToBid, liveInM, callArityM, retMask);
    const nlive = ((lmv & (131071n ^ al_wrap((1n << (r & 63n))))) | 65536n);
    return [
      rem,
      nlive,
      cons(ins, cons(o0, cons(o1, tail(tail(tail(out)))))),
      cons(lzx, cons(lmv, cons(l2, tail(tail(tail(outLives))))))
    ];
  } else if ((pairp(tail(out)) &&
    pairp(tail(tail(out))) &&
    pairp(tail(tail(tail(out)))) &&
    al_truthy((() => {
      const o1 = nth(1n, out);
      const o2 = nth(2n, out);
      const o3 = nth(3n, out);
      const l3 = nth(3n, outLives);
      return (
        (head(o1) === 3n)
          ? (
            (nth(1n, o1) === 5n)
              ? (
                (nth(3n, o1) === r)
                  ? (
                    (((head(o2) === 28n) && (nth(1n, o2) === r) && (nth(2n, o2) === r)) ||
                      ((head(o2) === 10n) && (nth(1n, o2) === r) && al_equal(nth(2n, o2), 0n)))
                      ? (
                        ((head(o3) === 5n) || (head(o3) === 6n))
                          ? (
                            (al_equal(nth(1n, o3), "e") || al_equal(nth(1n, o3), "ne"))
                              ? (
                                al_truthy((al_equal(nth(1n, o3), "ne") ? true : xaBeX64InvertibleCcP(nth(1n, ins))))
                                  ? (((l3 & 65536n) === 0n) ? xaBeX64LvTgtFlDeadP(nth(2n, o3), lblToBid, liveInM) : null)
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
    })()))) {
    const o1 = nth(1n, out);
    const o3 = nth(3n, out);
    const l3 = nth(3n, outLives);
    const effCc = (al_equal(nth(1n, o3), "e") ? xaBeX64InvertCc(nth(1n, ins)) : nth(1n, ins));
    const njcc = [head(o3), effCc, nth(2n, o3)];
    const lj = xaBeX64LvStep(njcc, l3, lblToBid, liveInM, callArityM, retMask);
    const lst = xaBeX64LvStep(o1, lj, lblToBid, liveInM, callArityM, retMask);
    const lzx = xaBeX64LvStep(o0, lst, lblToBid, liveInM, callArityM, retMask);
    const nlive = ((lst & (131071n ^ al_wrap((1n << (r & 63n))))) | 65536n);
    return [
      rem,
      nlive,
      cons(ins, cons(o0, cons(o1, cons(njcc, tail(tail(tail(tail(out)))))))),
      cons(lzx, cons(lst, cons(lj, cons(l3, tail(tail(tail(tail(outLives))))))))
    ];
  } else {
    return null;
  }
}

/** Scan up to `steps` straight-line ops after `(3 5 off src)` for its matching block-local load `(2 dst 5 off)`. */
// local
function xaBeX64LvPlsFind(xs: unknown, ls: unknown, off: unknown, steps: unknown, rwAcc: unknown, midRev: unknown): unknown {
  if (((xs === null) || (steps <= 0n))) {
    return null;
  } else {
    const x = head(xs);
    const lx = head(ls);
    if (((head(x) === 2n) &&
      (nth(2n, x) === 5n) &&
      (nth(3n, x) === off) &&
      (!(nth(1n, x) === 4n)) &&
      (!(nth(1n, x) === 5n)))) {
      return [nth(1n, x), midRev, lx, tail(xs), tail(ls), rwAcc];
    } else {
      const rw = xaBeX64LvEmgRwMask(x, off);
      if ((rw < 0n)) {
        return null;
      } else {
        return xaBeX64LvPlsFind(tail(xs), tail(ls), off, al_wrap((steps - 1n)), (rwAcc | rw), cons(x, midRev));
      }
    }
  }
}

/**
 * Promote a strictly block-local 1-to-1 raw stack slot `(3 5 off src) <0..16 ops> (2 dst 5 off)` into a free
 * caller-saved GPR (or directly reuse untouched `src`/`dst`), deleting both stack store and stack load.
 */
// local
function xaBeX64LvPromLocalSlot(ins: unknown, out: unknown, outLives: unknown, localSlotM: unknown, lblToBid: unknown, liveInM: unknown, callArityM: unknown, retMask: unknown): unknown {
  const off = nth(2n, ins);
  const src = nth(3n, ins);
  if (((localSlotM === null) ||
    (!(nth(1n, ins) === 5n)) ||
    (src === 4n) ||
    (src === 5n) ||
    (!localSlotM.has(off)))) {
    return null;
  } else {
    const hit = xaBeX64LvPlsFind(out, outLives, off, 16n, 0n, null);
    if ((hit === null)) {
      return null;
    } else {
      const dst = nth(0n, hit);
      const midRev = nth(1n, hit);
      const lLd = nth(2n, hit);
      const tailO = nth(3n, hit);
      const tailL = nth(4n, hit);
      const rwAll = nth(5n, hit);
      const f = (((!(src === 11n)) && ((rwAll & al_wrap((1n << (src & 63n)))) === 0n)) ? src : ((al_truthy(xaBeX64LvCallerGprP(dst)) && ((rwAll & al_wrap((1n << (dst & 63n)))) === 0n)) ? dst : xaBeX64LvPickFreeSc(-1n, (lLd | rwAll), [10n, 8n, 9n, 7n, 6n, 2n, 1n, 0n])));
      if ((f < 0n)) {
        return null;
      } else {
        const w0 = ((dst === f) ? midRev : cons([1n, dst, f], midRev));
        const w1 = ((f === src) ? w0 : xaAppendFast(w0, [[1n, f, src]]));
        return xaBeX64LvPrependRewritten(w1, lLd, tailO, tailL, lblToBid, liveInM, callArityM, retMask);
      }
    }
  }
}

/**
 * Scan IR for forward `(140 cc r); (141 r); [(3 5 off r);] (5/6 jcc L_tgt)` where `L_tgt` is a forward no-fallthrough
 * single-predecessor block (`pos[L_tgt] > pos[jcc]`, `jcnt == 1`), regardless of `cold-first`.
 */
// local
function xaBeX64SscScan(xs: unknown, idx: unknown, prevNf: unknown, posM: unknown, nfM: unknown, jcntM: unknown, badM: unknown, candM: unknown): unknown {
  if ((xs === null)) {
    return [posM, nfM, jcntM, badM, candM];
  } else {
    const ins = head(xs);
    const op = head(ins);
    const r1 = tail(xs);
    if (((op === 60n) || (op === 46n))) {
      return null;
    } else if ((op === 0n)) {
      const lbl = head(tail(ins));
      return xaBeX64SscScan(r1, al_wrap((idx + 1n)), null, mapPut(posM, lbl, idx), (al_truthy(prevNf) ? mapPut(nfM, lbl, true) : nfM), jcntM, badM, candM);
    } else if (((op === 5n) || (op === 6n))) {
      const tgt = nth(2n, ins);
      return xaBeX64SscScan(r1, al_wrap((idx + 1n)), null, posM, nfM, mapPut(jcntM, tgt, al_wrap(((jcntM.has(tgt) ? (jcntM.get(tgt) ?? null) : 0n) + 1n))), badM, candM);
    } else if ((op === 7n)) {
      const tgt = head(tail(ins));
      return xaBeX64SscScan(r1, al_wrap((idx + 1n)), true, posM, nfM, mapPut(jcntM, tgt, al_wrap(((jcntM.has(tgt) ? (jcntM.get(tgt) ?? null) : 0n) + 1n))), badM, candM);
    } else if (((op === 8n) || (op === 9n) || (op === 17n) || (op === 47n))) {
      return xaBeX64SscScan(r1, al_wrap((idx + 1n)), al_bool((op === 8n)), posM, nfM, jcntM, mapPut(badM, head(tail(ins)), true), candM);
    } else if (((op === 15n) || (op === 16n))) {
      return xaBeX64SscScan(r1, al_wrap((idx + 1n)), null, posM, nfM, jcntM, mapPut(badM, nth(2n, ins), true), candM);
    } else if (((op === 140n) &&
      pairp(r1) &&
      (head(head(r1)) === 141n) &&
      (nth(1n, head(r1)) === nth(2n, ins)) &&
      (!(nth(2n, ins) === 4n)) &&
      (!(nth(2n, ins) === 5n)) &&
      pairp(tail(r1)))) {
      const cc = nth(1n, ins);
      const r = nth(2n, ins);
      const r2 = tail(r1);
      const x2 = head(r2);
      const spP = (
        al_bool((head(x2) === 3n)) &&
        (al_bool((nth(1n, x2) === 5n)) && (al_bool((nth(3n, x2) === r)) && pairp(tail(r2))))
      );
      const jins = (al_truthy(spP) ? head(tail(r2)) : x2);
      const jop = head(jins);
      if ((((jop === 5n) || (jop === 6n)) &&
        al_truthy(xaBeX64PeepLocalLblP(nth(2n, jins))) &&
        (al_equal(nth(1n, jins), cc) ||
          (al_truthy(xaBeX64InvertibleCcP(cc)) && al_equal(nth(1n, jins), xaBeX64InvertCc(cc)))))) {
        const tgt = nth(2n, jins);
        const tk = (al_equal(nth(1n, jins), cc) ? 1n : 0n);
        const ft = al_wrap((1n - tk));
        const ent = [r, ft, tk, (al_truthy(spP) ? nth(2n, x2) : null), null, idx];
        return xaBeX64SscScan(r1, al_wrap((idx + 1n)), null, posM, nfM, jcntM, badM, mapPut(candM, tgt, ent));
      } else {
        return xaBeX64SscScan(r1, al_wrap((idx + 1n)), null, posM, nfM, jcntM, badM, candM);
      }
    } else {
      return xaBeX64SscScan(r1, al_wrap((idx + 1n)), al_bool((op === 21n)), posM, nfM, jcntM, badM, candM);
    }
  }
}

/** Keep only forward targets (`pos[lbl] > jcc-idx`) with `jcnt == 1`, no fallthrough, and not in `bad-m`. */
// local
function xaBeX64SscKeep(ks: unknown, posM: unknown, nfM: unknown, jcntM: unknown, badM: unknown, candM: unknown, acc: unknown): unknown {
  if ((ks === null)) {
    return acc;
  } else {
    const lbl = head(ks);
    const ent = (candM.get(lbl) ?? null);
    return xaBeX64SscKeep(tail(ks), posM, nfM, jcntM, badM, candM, (
      (nfM.has(lbl) &&
        posM.has(lbl) &&
        ((posM.get(lbl) ?? null) > nth(5n, ent)) &&
        al_equal((jcntM.get(lbl) ?? null), 1n) &&
        (!badM.has(lbl)))
        ? mapPut(acc, lbl, ent)
        : acc
    ));
  }
}

/** Fail-closed forward check proving GPR `r` is dead along `xs` (using precomputed `live-in-m` at branch/label boundaries). */
// local
function xaBeX64SscDeadAfter(xs: unknown, r: unknown, rbit: unknown, lblToBid: unknown, liveInM: unknown, lim: unknown): unknown {
  if (((xs === null) || (lim <= 0n))) {
    return null;
  } else {
    const x = head(xs);
    const op = head(x);
    if ((op === 0n)) {
      const tin = xaBeX64LvTgtIn(head(tail(x)), lblToBid, liveInM);
      if ((tin >= 0n)) {
        return al_bool(((tin & rbit) === 0n));
      } else {
        return xaBeX64SscDeadAfter(tail(xs), r, rbit, lblToBid, liveInM, al_wrap((lim - 1n)));
      }
    } else if (((op === 5n) || (op === 6n))) {
      const tin = xaBeX64LvTgtIn(nth(2n, x), lblToBid, liveInM);
      if (((tin >= 0n) && ((tin & rbit) === 0n))) {
        return xaBeX64SscDeadAfter(tail(xs), r, rbit, lblToBid, liveInM, al_wrap((lim - 1n)));
      } else {
        return null;
      }
    } else if ((op === 7n)) {
      const tin = xaBeX64LvTgtIn(head(tail(x)), lblToBid, liveInM);
      return (al_bool((tin >= 0n)) && al_bool(((tin & rbit) === 0n)));
    } else if (al_truthy(xaBeX64LvOvwNoReadP(x, r))) {
      return true;
    } else if (((op === 9n) &&
      (r === 11n) &&
      (!(al_equal(nth(1n, x), "rt_tail_guard"))) &&
      (!(al_equal(nth(1n, x), "rt_tail_guard_chk"))))) {
      return true;
    } else {
      const rw = xaBeX64LvEmgRwMask(x, 1n);
      if (((rw >= 0n) && ((rw & rbit) === 0n))) {
        return xaBeX64SscDeadAfter(tail(xs), r, rbit, lblToBid, liveInM, al_wrap((lim - 1n)));
      } else {
        return null;
      }
    }
  }
}

/**
 * Rewrite `setcc; movzx; [store;] jcc L_tgt` -> `jcc L_tgt; mov r, ft; [store]` (or `movq $ft, [rbp+off]` when
 * `r` is proved dead) and prepend `mov r, tk; [store]` (or `movq $tk, [rbp+off]`) at `L_tgt`, widening short
 * branches (6 -> 5, 8 -> 7) across the rewritten function so added bytes stay within rel32 range.
 */
// local
function xaBeX64SscRw(xs: unknown, keepM: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const op = head(ins);
    const r1 = tail(xs);
    if ((op === 6n)) {
      return xaBeX64SscRw(r1, keepM, cons([5n, nth(1n, ins), nth(2n, ins)], acc));
    } else if ((op === 8n)) {
      return xaBeX64SscRw(r1, keepM, cons([7n, head(tail(ins))], acc));
    } else if (((op === 0n) && keepM.has(head(tail(ins))))) {
      const ent = (keepM.get(head(tail(ins))) ?? null);
      const r = nth(0n, ent);
      const tk = nth(2n, ent);
      const off = nth(3n, ent);
      const deadR = nth(4n, ent);
      if (((!(off === null)) && al_truthy(deadR))) {
        return xaBeX64SscRw(r1, keepM, cons([142n, 5n, off, tk], cons(ins, acc)));
      } else if ((!(off === null))) {
        return xaBeX64SscRw(r1, keepM, cons([3n, 5n, off, r], cons([4n, r, tk], cons(ins, acc))));
      } else {
        return xaBeX64SscRw(r1, keepM, cons([4n, r, tk], cons(ins, acc)));
      }
    } else if (((op === 140n) &&
      pairp(r1) &&
      (head(head(r1)) === 141n) &&
      (nth(1n, head(r1)) === nth(2n, ins)) &&
      pairp(tail(r1)))) {
      const r = nth(2n, ins);
      const r2 = tail(r1);
      const x2 = head(r2);
      const spP = (
        al_bool((head(x2) === 3n)) &&
        (al_bool((nth(1n, x2) === 5n)) && (al_bool((nth(3n, x2) === r)) && pairp(tail(r2))))
      );
      const jins0 = (al_truthy(spP) ? head(tail(r2)) : x2);
      const jins = ((head(jins0) === 6n) ? [5n, nth(1n, jins0), nth(2n, jins0)] : jins0);
      const after = (al_truthy(spP) ? tail(tail(r2)) : tail(r2));
      const ent = (((head(jins0) === 5n) || (head(jins0) === 6n)) ? (keepM.get(nth(2n, jins0)) ?? null) : null);
      if (((!(ent === null)) &&
        (nth(0n, ent) === r) &&
        al_equal(nth(3n, ent), (al_truthy(spP) ? nth(2n, x2) : null)))) {
        const ft = nth(1n, ent);
        const off = nth(3n, ent);
        const deadR = nth(4n, ent);
        if (((!(off === null)) && al_truthy(deadR))) {
          return xaBeX64SscRw(after, keepM, cons([142n, 5n, off, ft], cons(jins, acc)));
        } else if ((!(off === null))) {
          return xaBeX64SscRw(after, keepM, cons([3n, 5n, off, r], cons([4n, r, ft], cons(jins, acc))));
        } else {
          return xaBeX64SscRw(after, keepM, cons([4n, r, ft], cons(jins, acc)));
        }
      } else {
        return xaBeX64SscRw(r1, keepM, cons(ins, acc));
      }
    } else {
      return xaBeX64SscRw(r1, keepM, cons(ins, acc));
    }
  }
}

/** Annotate each spilled `keep-m` entry with whether `r` is proved dead after `jcc` on both fallthrough and `L_tgt`. */
// local
function xaBeX64SscAnnotate(xs: unknown, km: unknown, lblToBid: unknown, liveInM: unknown): unknown {
  if ((xs === null)) {
    return km;
  } else {
    const ins = head(xs);
    const op = head(ins);
    const r1 = tail(xs);
    if (((op === 140n) &&
      pairp(r1) &&
      (head(head(r1)) === 141n) &&
      (nth(1n, head(r1)) === nth(2n, ins)) &&
      pairp(tail(r1)))) {
      const r = nth(2n, ins);
      const r2 = tail(r1);
      const x2 = head(r2);
      const spP = (
        al_bool((head(x2) === 3n)) &&
        (al_bool((nth(1n, x2) === 5n)) && (al_bool((nth(3n, x2) === r)) && pairp(tail(r2))))
      );
      const jins = (al_truthy(spP) ? head(tail(r2)) : x2);
      const after = (al_truthy(spP) ? tail(tail(r2)) : tail(r2));
      const tgt = (((head(jins) === 5n) || (head(jins) === 6n)) ? nth(2n, jins) : null);
      const ent = ((tgt === null) ? null : (km.get(tgt) ?? null));
      if ((al_truthy(spP) &&
        (!(ent === null)) &&
        (nth(0n, ent) === r) &&
        al_equal(nth(3n, ent), nth(2n, x2)))) {
        const rbit = al_wrap((1n << (r & 63n)));
        const tin = xaBeX64LvTgtIn(tgt, lblToBid, liveInM);
        const dr = (
          (tin >= 0n)
            ? (((tin & rbit) === 0n) ? xaBeX64SscDeadAfter(after, r, rbit, lblToBid, liveInM, 24n) : null)
            : null
        );
        return xaBeX64SscAnnotate(after, mapPut(km, tgt, [nth(0n, ent), nth(1n, ent), nth(2n, ent), nth(3n, ent), dr, nth(5n, ent)]), lblToBid, liveInM);
      } else {
        return xaBeX64SscAnnotate(r1, km, lblToBid, liveInM);
      }
    } else {
      return xaBeX64SscAnnotate(r1, km, lblToBid, liveInM);
    }
  }
}

/**
 * Sink `setcc; movzx; [mov [rbp+off], r;] jcc L_tgt` into `jcc L_tgt; mov r, 0/1` (or `movq $0/1, [rbp+off]`
 * when `r` is proved dead) + target counterpart, enabling `cmp + jcc` macro-fusion on the hot path.
 */
export function xaBeX64LvSinkSetccCold(irList: unknown, coldFirst: unknown, lblToBid: unknown, liveInM: unknown): unknown {
  if ((irList === null)) {
    return irList;
  } else {
    const sc = xaBeX64SscScan(irList, 0n, null, new Map(), new Map(), new Map(), new Map(), new Map());
    if (((sc === null) || (al_len(al_vec_ref(sc, 4n)) === 0n))) {
      return irList;
    } else {
      const km0 = xaBeX64SscKeep(mapKeys(al_vec_ref(sc, 4n)), al_vec_ref(sc, 0n), al_vec_ref(sc, 1n), al_vec_ref(sc, 2n), al_vec_ref(sc, 3n), al_vec_ref(sc, 4n), new Map());
      if ((al_len(km0) === 0n)) {
        return irList;
      } else {
        return xaBeX64SscRw(irList, (
          ((lblToBid === null) || (liveInM === null))
            ? km0
            : xaBeX64SscAnnotate(irList, km0, lblToBid, liveInM)
        ), null);
      }
    }
  }
}

/**
 * Scan up to `steps` non-flag-reading ops past a zeroed reg `r` (`mov r, 0` / `xor r, r`) for `(28 r r); (5 "e"/"ne" L)`
 * when `r` is unmodified in between and flags die after the branch. Returns `(list rev-mid post-live tail-out tail-lives)`.
 */
// local
function xaBeX64LvZtestOkP(x: unknown, rBit: unknown): unknown {
  return (
    al_truthy((() => {
      switch (head(x)) {
        case 1n:
        case 2n:
        case 3n:
        case 4n:
        case 11n:
        case 12n:
        case 14n:
        case 27n:
        case 34n:
        case 35n:
        case 36n:
        {
          return true;
        }
        default:
        {
          return null;
        }
      }
    })())
      ? (() => {
        const rw = xaBeX64LvEmgRwMask(x, 1n);
        return (al_bool((rw >= 0n)) && al_bool(((rw & rBit) === 0n)));
      })()
      : null
  );
}

// local
function xaBeX64LvZtestScan(r: unknown, rBit: unknown, xs: unknown, ls: unknown, steps: bigint, midRev: unknown, lblToBid: unknown, liveInM: unknown): unknown {
  if (((xs === null) || (tail(xs) === null))) {
    return null;
  } else {
    const x = head(xs);
    const x1 = head(tail(xs));
    const l1 = head(tail(ls));
    if (((head(x) === 28n) &&
      (nth(1n, x) === r) &&
      (nth(2n, x) === r) &&
      ((head(x1) === 5n) || (head(x1) === 6n)) &&
      (al_equal(nth(1n, x1), "ne") ||
        (al_equal(nth(1n, x1), "e") && al_truthy(xaBeX64LvTgtFlDeadP(nth(2n, x1), lblToBid, liveInM)))) &&
      ((l1 & 65536n) === 0n))) {
      return [
        (al_equal(nth(1n, x1), "ne") ? midRev : cons([7n, nth(2n, x1)], midRev)),
        l1,
        tail(tail(xs)),
        tail(tail(ls))
      ];
    } else if ((steps <= 0n)) {
      return null;
    } else if (al_truthy(xaBeX64LvZtestOkP(x, rBit))) {
      return xaBeX64LvZtestScan(r, rBit, tail(xs), tail(ls), al_wrap((steps - 1n)), cons(x, midRev), lblToBid, liveInM);
    } else {
      return null;
    }
  }
}

// local
function xaBeX64LvFoldZeroTest(ins: unknown, rem: unknown, out: unknown, outLives: unknown, lblToBid: unknown, liveInM: unknown, callArityM: unknown, retMask: unknown): unknown {
  const r = nth(1n, ins);
  if (((r === 4n) || (r === 5n))) {
    return null;
  } else {
    const hit = xaBeX64LvZtestScan(r, al_wrap((1n << (r & 63n))), out, outLives, 6n, null, lblToBid, liveInM);
    if ((hit === null)) {
      return null;
    } else {
      const res = xaBeX64LvPrependRewritten(
        nth(0n, hit),
        nth(1n, hit),
        nth(2n, hit),
        nth(3n, hit),
        lblToBid,
        liveInM,
        callArityM,
        retMask
      );
      const nlive = nth(0n, res);
      const nout = nth(1n, res);
      const nlives = nth(2n, res);
      const rLive = al_bool((!((nlive & al_wrap((1n << (r & 63n)))) === 0n)));
      const dropOk = (
        al_bool((!al_truthy(rLive))) &&
        (al_bool((head(ins) === 4n)) || al_bool(((nlive & 65536n) === 0n)))
      );
      if ((!al_truthy(dropOk))) {
        const nl2 = xaBeX64LvStep(ins, nlive, lblToBid, liveInM, callArityM, retMask);
        return [rem, nl2, cons(ins, nout), cons(nlive, nlives)];
      } else {
        return [rem, nlive, nout, nlives];
      }
    }
  }
}

/**
 * Dispatch extra per-opcode backward liveness folds (emergency-scratch elimination, block-local raw slot promotion,
 * imm ALU/store, zero-reg test-branch fold, narrow unscaling, distributive `shl`, and dead `movsx` before narrow store).
 */
export function xaBeX64LvRwExtra(ins: unknown, op: unknown, rem: unknown, o0: unknown, o0Op: unknown, l0: unknown, out: unknown, outLives: unknown, lblToBid: unknown, liveInM: unknown, callArityM: unknown, retMask: unknown, localSlotM: unknown): unknown {
  switch (op) {
    case 3n:
    {
      const e = xaBeX64LvElimEmgSc(ins, out, outLives, localSlotM, lblToBid, liveInM, callArityM, retMask);
      if ((!(e === null))) {
        return [rem, nth(0n, e), nth(1n, e), nth(2n, e)];
      } else {
        const p = xaBeX64LvPromLocalSlot(ins, out, outLives, localSlotM, lblToBid, liveInM, callArityM, retMask);
        if ((p === null)) {
          return null;
        } else {
          return [rem, nth(0n, p), nth(1n, p), nth(2n, p)];
        }
      }
    }
    case 1n:
    {
      return xaBeX64LvFoldBtMask(ins, rem, out, outLives, lblToBid, liveInM, callArityM, retMask);
    }
    case 4n:
    {
      const zt = (
        al_equal(nth(2n, ins), 0n)
          ? xaBeX64LvFoldZeroTest(ins, rem, out, outLives, lblToBid, liveInM, callArityM, retMask)
          : null
      );
      if ((!(zt === null))) {
        return zt;
      } else {
        const cb = xaBeX64LvFoldCmovBool(ins, rem, out, outLives, lblToBid, liveInM, callArityM, retMask);
        if ((!(cb === null))) {
          return cb;
        } else {
          return xaBeX64LvFoldImmAlu(ins, rem, o0, l0, out, outLives, lblToBid, liveInM, callArityM, retMask);
        }
      }
    }
    case 27n:
    case 163n:
    {
      if ((nth(1n, ins) === nth(2n, ins))) {
        return xaBeX64LvFoldZeroTest(ins, rem, out, outLives, lblToBid, liveInM, callArityM, retMask);
      } else {
        return null;
      }
    }
    case 38n:
    case 40n:
    case 42n:
    case 120n:
    case 135n:
    case 245n:
    case 246n:
    case 247n:
    case 261n:
    {
      return xaBeX64LvUnscaleNarrow(ins, rem, out, outLives, lblToBid, liveInM, callArityM, retMask);
    }
    case 34n:
    {
      return xaBeX64LvFoldShlDist(ins, rem, out, outLives, lblToBid, liveInM, callArityM, retMask);
    }
    case 145n:
    {
      return xaBeX64LvFoldSextStore(ins, rem, o0, l0, out, outLives, lblToBid, liveInM, callArityM, retMask);
    }
    default:
    {
      return null;
    }
  }
}

/**
 * Scan function `xs` once: returns nil if indirect `jmp-r` (60) exists, else `(cons t slot-ok-p)` where `slot-ok-p`
 * proves every frame access is an aligned 8-byte `(2/3/142)` slot access with zero `rbp`/`rsp` escapes.
 */
export function xaBeX64LrFnOk(xs: unknown, gcLo: unknown, safeMin: unknown, slotOk: unknown): unknown {
  if ((xs === null)) {
    return cons(true, slotOk);
  } else {
    const ins = head(xs);
    const op = head(ins);
    const r1 = tail(xs);
    if ((op === 60n)) {
      return null;
    } else if ((!al_truthy(slotOk))) {
      return xaBeX64LrFnOk(r1, gcLo, safeMin, null);
    } else if ((((op === 2n) || (op === 3n) || (op === 142n)) &&
      (((op === 2n) ? nth(2n, ins) : nth(1n, ins)) === 5n) &&
      ((op === 142n) || al_truthy(xaBeX64LrGprP(((op === 2n) ? nth(1n, ins) : nth(3n, ins))))))) {
      const off = ((op === 2n) ? nth(3n, ins) : nth(2n, ins));
      return xaBeX64LrFnOk(r1, gcLo, safeMin, (al_bool(((off & 7n) === 0n)) && (al_bool((off >= gcLo)) || al_bool((off >= safeMin)))));
    } else if (al_truthy((() => {
      switch (op) {
        case 0n:
        case 5n:
        case 6n:
        case 7n:
        case 8n:
        case 9n:
        case 20n:
        case 21n:
        case 46n:
        case 47n:
        case 48n:
        case 49n:
        case 50n:
        case 51n:
        case 52n:
        case 53n:
        case 68n:
        case 75n:
        case 82n:
        case 83n:
        case 85n:
        case 86n:
        case 87n:
        case 88n:
        case 89n:
        case 90n:
        case 91n:
        case 94n:
        case 99n:
        case 100n:
        case 101n:
        case 102n:
        case 103n:
        case 104n:
        case 105n:
        case 108n:
        case 109n:
        case 110n:
        case 112n:
        case 113n:
        case 116n:
        case 117n:
        case 118n:
        case 119n:
        case 123n:
        case 124n:
        case 125n:
        case 129n:
        case 130n:
        case 131n:
        case 133n:
        case 150n:
        case 152n:
        case 153n:
        case 154n:
        case 155n:
        case 156n:
        case 157n:
        case 158n:
        case 159n:
        case 160n:
        case 161n:
        case 162n:
        case 164n:
        case 165n:
        case 166n:
        case 167n:
        case 168n:
        case 169n:
        case 170n:
        case 172n:
        case 173n:
        case 174n:
        case 175n:
        case 176n:
        case 179n:
        case 180n:
        case 181n:
        case 184n:
        case 185n:
        case 186n:
        case 191n:
        case 192n:
        case 193n:
        case 194n:
        case 195n:
        case 198n:
        case 199n:
        case 200n:
        case 201n:
        case 202n:
        case 203n:
        case 204n:
        case 205n:
        case 206n:
        case 208n:
        case 209n:
        case 212n:
        case 213n:
        case 214n:
        case 215n:
        case 216n:
        case 217n:
        case 218n:
        case 219n:
        case 220n:
        case 221n:
        case 222n:
        case 223n:
        case 224n:
        case 225n:
        case 226n:
        case 227n:
        case 228n:
        case 229n:
        case 230n:
        case 231n:
        case 232n:
        case 233n:
        case 234n:
        case 237n:
        case 239n:
        case 240n:
        case 241n:
        case 242n:
        case 249n:
        case 250n:
        case 251n:
        case 252n:
        case 253n:
        case 254n:
        case 255n:
        case 256n:
        case 257n:
        case 258n:
        case 262n:
        case 264n:
        case 265n:
        {
          return null;
        }
        case 54n:
        case 55n:
        case 243n:
        case 244n:
        {
          return true;
        }
        case 1n:
        {
          return (
            al_bool((!(al_equal(ins, [1n, 5n, 4n])))) &&
            (
              al_bool((!(al_equal(ins, [1n, 4n, 5n])))) &&
              al_bool((!(al_truthy(xaBeX64LrGprP(nth(1n, ins))) && al_truthy(xaBeX64LrGprP(nth(2n, ins))))))
            )
          );
        }
        case 14n:
        {
          return al_bool((!((al_truthy(xaBeX64LrGprP(nth(1n, ins))) && al_truthy(xaBeX64LrGprP(nth(2n, ins)))) ||
            ((al_equal(ins, [14n, 11n, 4n, 8n]) || al_equal(ins, [14n, 11n, 5n, 16n])) &&
              pairp(r1) &&
              al_equal(head(r1), [71n, 224n, 11n])) ||
            (al_equal(ins, [14n, 9n, 5n, 16n]) && pairp(r1) && al_equal(head(r1), [71n, 224n, 9n])) ||
            (al_truthy(xaBeX64LrGprP(nth(1n, ins))) &&
              (nth(2n, ins) === 5n) &&
              (nth(3n, ins) >= gcLo) &&
              pairp(r1) &&
              ((head(head(r1)) === 9n) ||
                (al_equal(head(r1), [163n, 11n, 11n]) &&
                  pairp(tail(r1)) &&
                  al_equal(head(tail(r1)), [71n, 224n, 11n]) &&
                  pairp(tail(tail(r1))) &&
                  (head(nth(2n, r1)) === 9n)))))));
        }
        case 18n:
        {
          return (
            al_bool((nth(1n, ins) === 4n)) ||
            (al_bool((nth(1n, ins) === 5n)) && al_bool((!(pairp(r1) && al_equal(head(r1), [1n, 5n, 4n])))))
          );
        }
        case 11n:
        case 12n:
        {
          return al_bool((nth(1n, ins) === 5n));
        }
        case 19n:
        {
          return al_bool((nth(1n, ins) === 4n));
        }
        case 22n:
        {
          return (
            al_bool((!(al_equal(ins, [22n, 4n, 11n])))) &&
            (
              al_bool((!(al_equal(ins, [22n, 9n, 4n])))) &&
              al_bool((!(al_truthy(xaBeX64LrGprP(nth(1n, ins))) && al_truthy(xaBeX64LrGprP(nth(2n, ins))))))
            )
          );
        }
        case 4n:
        case 10n:
        case 13n:
        case 15n:
        case 16n:
        case 31n:
        case 32n:
        case 33n:
        case 34n:
        case 35n:
        case 36n:
        case 57n:
        case 58n:
        case 59n:
        case 61n:
        case 62n:
        case 63n:
        case 64n:
        case 65n:
        case 66n:
        case 67n:
        case 70n:
        case 80n:
        case 84n:
        case 93n:
        case 96n:
        case 98n:
        case 107n:
        case 115n:
        case 122n:
        case 128n:
        case 132n:
        case 137n:
        case 138n:
        case 141n:
        case 142n:
        case 151n:
        case 177n:
        case 178n:
        case 183n:
        case 207n:
        case 235n:
        case 236n:
        case 238n:
        case 260n:
        {
          return al_bool((!(al_truthy(xaBeX64LrGprP(nth(1n, ins))))));
        }
        case 17n:
        case 71n:
        case 79n:
        case 81n:
        case 92n:
        case 95n:
        case 97n:
        case 106n:
        case 111n:
        case 114n:
        case 121n:
        case 126n:
        case 127n:
        case 134n:
        case 140n:
        case 171n:
        case 259n:
        {
          return al_bool((!(al_truthy(xaBeX64LrGprP(nth(2n, ins))))));
        }
        case 2n:
        case 23n:
        case 24n:
        case 25n:
        case 26n:
        case 27n:
        case 28n:
        case 29n:
        case 30n:
        case 37n:
        case 38n:
        case 56n:
        case 69n:
        case 77n:
        case 78n:
        case 135n:
        case 139n:
        case 143n:
        case 163n:
        case 189n:
        case 211n:
        case 245n:
        case 261n:
        {
          return al_bool((!(al_truthy(xaBeX64LrGprP(nth(1n, ins))) && al_truthy(xaBeX64LrGprP(nth(2n, ins))))));
        }
        case 3n:
        case 39n:
        case 72n:
        case 73n:
        case 74n:
        case 136n:
        case 144n:
        {
          return al_bool((!(al_truthy(xaBeX64LrGprP(nth(1n, ins))) && al_truthy(xaBeX64LrGprP(nth(3n, ins))))));
        }
        case 76n:
        case 145n:
        case 196n:
        case 197n:
        case 210n:
        {
          return al_bool((!(al_truthy(xaBeX64LrGprP(nth(2n, ins))) && al_truthy(xaBeX64LrGprP(nth(3n, ins))))));
        }
        case 40n:
        case 41n:
        case 42n:
        case 43n:
        case 44n:
        case 45n:
        case 120n:
        case 148n:
        case 187n:
        case 188n:
        case 190n:
        case 246n:
        case 247n:
        case 248n:
        {
          return al_bool((!(al_truthy(xaBeX64LrGprP(nth(1n, ins))) &&
            al_truthy(xaBeX64LrGprP(nth(2n, ins))) &&
            al_truthy(xaBeX64LrGprP(nth(3n, ins))))));
        }
        default:
        {
          return true;
        }
      }
    })())) {
      return xaBeX64LrFnOk(r1, gcLo, safeMin, null);
    } else {
      return xaBeX64LrFnOk(r1, gcLo, safeMin, slotOk);
    }
  }
}

/** True when raw frame slot `[rbp+off]` is never loaded (`op 2`) outside single-block loop `(0 lh)..(5/6 "l" lh)`. */
export function xaBeX64StSlotOutOk(xs: unknown, lh: unknown, off: unknown, st: bigint): unknown {
  if ((xs === null)) {
    return al_bool((st === 2n));
  } else {
    const ins = head(xs);
    const op = head(ins);
    if (((op === 0n) && al_equal(nth(1n, ins), lh))) {
      if ((st === 0n)) {
        return xaBeX64StSlotOutOk(tail(xs), lh, off, 1n);
      } else {
        return null;
      }
    } else if (((st === 1n) &&
      ((op === 5n) || (op === 6n)) &&
      al_equal(nth(1n, ins), "l") &&
      al_equal(nth(2n, ins), lh))) {
      return xaBeX64StSlotOutOk(tail(xs), lh, off, 2n);
    } else if (((!(st === 1n)) && (op === 2n) && (nth(2n, ins) === 5n) && (nth(3n, ins) === off))) {
      return null;
    } else {
      return xaBeX64StSlotOutOk(tail(xs), lh, off, st);
    }
  }
}

/** True when GPR `r` is neither `rsp` (4) nor `rbp` (5). */
// local
function xaBeX64LrGprP(r: unknown): unknown {
  return (al_bool((!(r === 4n))) && al_bool((!(r === 5n))));
}

/** Classify one straight-line loop-header prefix instruction into `(list rmask wmask wflags rslot wslot sink-ok)`, or nil. */
// local
function xaBeX64LrInsInfo(ins: unknown, gcLo: unknown, safeMin: unknown, initBad: unknown, slotOk: unknown): unknown {
  const op = head(ins);
  switch (op) {
    case 1n:
    case 14n:
    {
      const d = nth(1n, ins);
      const s = nth(2n, ins);
      if ((al_truthy(xaBeX64LrGprP(d)) && al_truthy(xaBeX64LrGprP(s)))) {
        return [al_wrap((1n << (s & 63n))), al_wrap((1n << (d & 63n))), null, null, null, true];
      } else {
        return null;
      }
    }
    case 4n:
    {
      const d = nth(1n, ins);
      if (al_truthy(xaBeX64LrGprP(d))) {
        return [0n, al_wrap((1n << (d & 63n))), null, null, null, true];
      } else {
        return null;
      }
    }
    case 163n:
    {
      const d = nth(1n, ins);
      if (((d === nth(2n, ins)) && al_truthy(xaBeX64LrGprP(d)))) {
        return [0n, al_wrap((1n << (d & 63n))), true, null, null, true];
      } else {
        return null;
      }
    }
    case 10n:
    case 13n:
    {
      const r = nth(1n, ins);
      if (al_truthy(xaBeX64LrGprP(r))) {
        return [al_wrap((1n << (r & 63n))), 0n, true, null, null, null];
      } else {
        return null;
      }
    }
    case 22n:
    case 28n:
    case 263n:
    {
      const a = nth(1n, ins);
      const b = nth(2n, ins);
      if ((al_truthy(xaBeX64LrGprP(a)) && al_truthy(xaBeX64LrGprP(b)))) {
        return [(al_wrap((1n << (a & 63n))) | al_wrap((1n << (b & 63n)))), 0n, true, null, null, null];
      } else {
        return null;
      }
    }
    case 11n:
    case 12n:
    case 31n:
    case 32n:
    case 33n:
    case 61n:
    case 62n:
    {
      const d = nth(1n, ins);
      if (al_truthy(xaBeX64LrGprP(d))) {
        return [al_wrap((1n << (d & 63n))), al_wrap((1n << (d & 63n))), al_bool((!(op === 62n))), null, null, true];
      } else {
        return null;
      }
    }
    case 34n:
    case 35n:
    case 36n:
    case 183n:
    {
      const d = nth(1n, ins);
      const k = nth(2n, ins);
      if ((al_truthy(xaBeX64LrGprP(d)) && numberp(k))) {
        return [
          al_wrap((1n << (d & 63n))),
          al_wrap((1n << (d & 63n))),
          al_bool((!((k & 63n) === 0n))),
          null,
          null,
          true
        ];
      } else {
        return null;
      }
    }
    case 23n:
    case 24n:
    case 25n:
    case 26n:
    case 27n:
    case 37n:
    {
      const d = nth(1n, ins);
      const s = nth(2n, ins);
      if ((al_truthy(xaBeX64LrGprP(d)) && al_truthy(xaBeX64LrGprP(s)))) {
        return [
          (((op === 27n) && (d === s)) ? 0n : (al_wrap((1n << (d & 63n))) | al_wrap((1n << (s & 63n))))),
          al_wrap((1n << (d & 63n))),
          true,
          null,
          null,
          true
        ];
      } else {
        return null;
      }
    }
    case 77n:
    {
      const d = nth(1n, ins);
      const s = nth(2n, ins);
      if ((al_truthy(xaBeX64LrGprP(d)) && al_truthy(xaBeX64LrGprP(s)))) {
        return [al_wrap((1n << (s & 63n))), al_wrap((1n << (d & 63n))), true, null, null, true];
      } else {
        return null;
      }
    }
    case 148n:
    {
      const d = nth(1n, ins);
      const b = nth(2n, ins);
      const x = nth(3n, ins);
      if ((al_truthy(xaBeX64LrGprP(d)) && al_truthy(xaBeX64LrGprP(b)) && al_truthy(xaBeX64LrGprP(x)))) {
        return [
          (al_wrap((1n << (b & 63n))) | al_wrap((1n << (x & 63n)))),
          al_wrap((1n << (d & 63n))),
          null,
          null,
          null,
          true
        ];
      } else {
        return null;
      }
    }
    case 2n:
    {
      const d = nth(1n, ins);
      const off = nth(3n, ins);
      if ((al_truthy(slotOk) &&
        (nth(2n, ins) === 5n) &&
        al_truthy(xaBeX64LrGprP(d)) &&
        (off < -8n) &&
        (off >= safeMin) &&
        ((off & 7n) === 0n))) {
        return [0n, al_wrap((1n << (d & 63n))), null, off, null, true];
      } else {
        return null;
      }
    }
    case 3n:
    {
      const off = nth(2n, ins);
      const s = nth(3n, ins);
      if ((al_truthy(slotOk) &&
        (nth(1n, ins) === 5n) &&
        al_truthy(xaBeX64LrGprP(s)) &&
        (off < gcLo) &&
        (off >= safeMin) &&
        ((off & 7n) === 0n) &&
        (!initBad.has(off)))) {
        return [al_wrap((1n << (s & 63n))), 0n, null, null, off, true];
      } else {
        return null;
      }
    }
    default:
    {
      return null;
    }
  }
}

/** Parse top-tested loop prefix up to `(5/6 cc L_exit)` (1..16 allowed prefix ops); returns `(list p-rev jcc rest)` or nil. */
// local
function xaBeX64LrParseHdr(xs: unknown, lh: unknown, k: unknown, gcLo: unknown, safeMin: unknown, initBad: unknown, slotOk: unknown, pRev: unknown): unknown {
  if (((xs === null) || (k > 16n))) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if ((((op === 5n) || (op === 6n)) &&
      (k > 0n) &&
      al_truthy(xaBeX64InvertibleCcP(nth(1n, ins))) &&
      al_truthy(xaBeX64PeepLocalLblP(nth(2n, ins))) &&
      (!(al_equal(nth(2n, ins), lh))))) {
      return [pRev, ins, tail(xs)];
    } else if ((!(xaBeX64LrInsInfo(ins, gcLo, safeMin, initBad, slotOk) === null))) {
      return xaBeX64LrParseHdr(tail(xs), lh, al_wrap((k + 1n)), gcLo, safeMin, initBad, slotOk, cons(ins, pRev));
    } else {
      return null;
    }
  }
}

/** Collect a call-free single-block loop body up to `(7/8 lh)` (1..160 ops), tracking frame slots read-before-write. */
// local
function xaBeX64LrScanBody(xs: unknown, lh: unknown, n: unknown, coldFirst: unknown, wslots: unknown, rslots: unknown, acc: unknown): unknown {
  if (((xs === null) || (n > 160n))) {
    return null;
  } else {
    const ins = head(xs);
    const op = head(ins);
    if ((pairp(coldFirst) && al_equal(ins, coldFirst))) {
      return null;
    } else if ((((op === 7n) || (op === 8n)) && al_equal(nth(1n, ins), lh) && (n > 0n))) {
      return [acc, rslots, tail(xs)];
    } else if (al_truthy((() => {
      switch (op) {
        case 0n:
        case 5n:
        case 6n:
        case 7n:
        case 8n:
        case 9n:
        case 21n:
        case 53n:
        case 59n:
        case 60n:
        case 75n:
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
    } else if ((((op === 3n) || (op === 142n)) && (nth(1n, ins) === 5n))) {
      return xaBeX64LrScanBody(tail(xs), lh, al_wrap((n + 1n)), coldFirst, mapPut(wslots, nth(2n, ins), true), rslots, cons(ins, acc));
    } else if (((op === 2n) && (nth(2n, ins) === 5n))) {
      const off = nth(3n, ins);
      return xaBeX64LrScanBody(tail(xs), lh, al_wrap((n + 1n)), coldFirst, wslots, (wslots.has(off) ? rslots : mapPut(rslots, off, true)), cons(ins, acc));
    } else {
      return xaBeX64LrScanBody(tail(xs), lh, al_wrap((n + 1n)), coldFirst, wslots, rslots, cons(ins, acc));
    }
  }
}

/** Compute exact 17-bit liveness at entry of reversed body `b-rev` starting from `live-out`. */
// local
function xaBeX64LrBodyLive(bRev: unknown, live: unknown, lblToBid: unknown, liveInM: unknown, callArityM: unknown, retMask: unknown): unknown {
  if ((bRev === null)) {
    return live;
  } else {
    return xaBeX64LrBodyLive(tail(bRev), xaBeX64LvStep(head(bRev), live, lblToBid, liveInM, callArityM, retMask), lblToBid, liveInM, callArityM, retMask);
  }
}

/** Backward slice of reversed header prefix `p-rev` into `(cons p-loop-fwd p-exit-fwd)` given `(need-m, need-sl)`. */
// local
function xaBeX64LrSlice(pRev: unknown, gcLo: unknown, safeMin: unknown, initBad: unknown, slotOk: unknown, needM: unknown, needSl: unknown, kAcc: unknown, eAcc: unknown): unknown {
  if ((pRev === null)) {
    return cons(kAcc, eAcc);
  } else {
    const ins = head(pRev);
    const inf = xaBeX64LrInsInfo(ins, gcLo, safeMin, initBad, slotOk);
    const rm = nth(0n, inf);
    const wm = nth(1n, inf);
    const wf = nth(2n, inf);
    const rs = nth(3n, inf);
    const ws = nth(4n, inf);
    if (((!(al_truthy(nth(5n, inf)))) ||
      (!((wm & needM) === 0n)) ||
      (al_truthy(wf) && (!((needM & 65536n) === 0n))) ||
      ((!(ws === null)) && needSl.has(ws)))) {
      return xaBeX64LrSlice(tail(pRev), gcLo, safeMin, initBad, slotOk, ((needM & (131071n ^ (wm | (al_truthy(wf) ? 65536n : 0n)))) | rm), (() => {
        const ns0 = ((ws === null) ? needSl : mapDel(needSl, ws));
        if ((rs === null)) {
          return ns0;
        } else {
          return mapPut(ns0, rs, true);
        }
      })(), cons(ins, kAcc), eAcc);
    } else {
      return xaBeX64LrSlice(tail(pRev), gcLo, safeMin, initBad, slotOk, needM, needSl, kAcc, cons(ins, eAcc));
    }
  }
}

/** Fetch symbolic GPR value `r` from `reg-m` (defaulting to `(r <id>)`). */
// local
function xaBeX64LrRg(regM: unknown, r: unknown): unknown {
  if (regM.has(r)) {
    return (regM.get(r) ?? null);
  } else {
    return [sym("r"), r];
  }
}

/** Fetch symbolic frame-slot value `off` from `slot-m` (defaulting to `(s <off>)`). */
// local
function xaBeX64LrSg(slotM: unknown, off: unknown): unknown {
  if (slotM.has(off)) {
    return (slotM.get(off) ?? null);
  } else {
    return [sym("s"), off];
  }
}

/** Symbolically execute allowed prefix ops `xs` into `(list reg-m slot-m fl wslots)` for translation validation. */
// local
function xaBeX64LrSymRun(xs: unknown, regM: unknown, slotM: unknown, fl: unknown, wsl: unknown): unknown {
  if ((xs === null)) {
    return [regM, slotM, fl, wsl];
  } else {
    const ins = head(xs);
    const op = head(ins);
    switch (op) {
      case 1n:
      {
        return xaBeX64LrSymRun(tail(xs), mapPut(regM, nth(1n, ins), xaBeX64LrRg(regM, nth(2n, ins))), slotM, fl, wsl);
      }
      case 4n:
      {
        return xaBeX64LrSymRun(tail(xs), mapPut(regM, nth(1n, ins), [sym("k"), nth(2n, ins)]), slotM, fl, wsl);
      }
      case 163n:
      {
        return xaBeX64LrSymRun(tail(xs), mapPut(regM, nth(1n, ins), [sym("k"), 0n]), slotM, [sym("z")], wsl);
      }
      case 14n:
      {
        return xaBeX64LrSymRun(tail(xs), mapPut(regM, nth(1n, ins), [14n, xaBeX64LrRg(regM, nth(2n, ins)), nth(3n, ins)]), slotM, fl, wsl);
      }
      case 10n:
      case 13n:
      {
        return xaBeX64LrSymRun(tail(xs), regM, slotM, [op, xaBeX64LrRg(regM, nth(1n, ins)), nth(2n, ins)], wsl);
      }
      case 22n:
      case 28n:
      case 263n:
      {
        return xaBeX64LrSymRun(tail(xs), regM, slotM, [op, xaBeX64LrRg(regM, nth(1n, ins)), xaBeX64LrRg(regM, nth(2n, ins))], wsl);
      }
      case 11n:
      case 12n:
      case 31n:
      case 32n:
      case 33n:
      case 34n:
      case 35n:
      case 36n:
      case 183n:
      {
        const v = [op, xaBeX64LrRg(regM, nth(1n, ins)), nth(2n, ins)];
        return xaBeX64LrSymRun(tail(xs), mapPut(regM, nth(1n, ins), v), slotM, (((op >= 34n) && ((nth(2n, ins) & 63n) === 0n)) ? fl : ((op === 183n) ? [sym("f"), fl, v] : v)), wsl);
      }
      case 61n:
      case 62n:
      {
        const v = [op, xaBeX64LrRg(regM, nth(1n, ins))];
        return xaBeX64LrSymRun(tail(xs), mapPut(regM, nth(1n, ins), v), slotM, ((op === 61n) ? v : fl), wsl);
      }
      case 23n:
      case 24n:
      case 25n:
      case 26n:
      case 27n:
      case 37n:
      {
        const d = nth(1n, ins);
        const s = nth(2n, ins);
        const v = (
          ((op === 27n) && (d === s))
            ? [sym("k"), 0n]
            : [op, xaBeX64LrRg(regM, d), xaBeX64LrRg(regM, s)]
        );
        return xaBeX64LrSymRun(tail(xs), mapPut(regM, d, v), slotM, v, wsl);
      }
      case 77n:
      {
        const v = [77n, xaBeX64LrRg(regM, nth(2n, ins)), nth(3n, ins)];
        return xaBeX64LrSymRun(tail(xs), mapPut(regM, nth(1n, ins), v), slotM, v, wsl);
      }
      case 148n:
      {
        return xaBeX64LrSymRun(tail(xs), mapPut(regM, nth(1n, ins), [148n, xaBeX64LrRg(regM, nth(2n, ins)), xaBeX64LrRg(regM, nth(3n, ins)), nth(4n, ins), nth(5n, ins)]), slotM, fl, wsl);
      }
      case 2n:
      {
        return xaBeX64LrSymRun(tail(xs), mapPut(regM, nth(1n, ins), xaBeX64LrSg(slotM, nth(3n, ins))), slotM, fl, wsl);
      }
      case 3n:
      {
        const off = nth(2n, ins);
        return xaBeX64LrSymRun(tail(xs), regM, mapPut(slotM, off, xaBeX64LrRg(regM, nth(3n, ins))), fl, mapPut(wsl, off, true));
      }
      default:
      {
        return null;
      }
    }
  }
}

/** Verify every GPR bit set in `mask` agrees between symbolic register maps `m1` and `m2`. */
// local
function xaBeX64LrRegsEqP(r: unknown, mask: unknown, m1: unknown, m2: unknown): unknown {
  if ((r >= 16n)) {
    return true;
  } else if ((((mask & al_wrap((1n << (r & 63n)))) === 0n) ||
    al_equal(xaBeX64LrRg(m1, r), xaBeX64LrRg(m2, r)))) {
    return xaBeX64LrRegsEqP(al_wrap((r + 1n)), mask, m1, m2);
  } else {
    return null;
  }
}

/** Verify every frame offset in `offs` agrees between symbolic slot maps `s1` and `s2`. */
// local
function xaBeX64LrSlotsEqP(offs: unknown, s1: unknown, s2: unknown): unknown {
  if ((offs === null)) {
    return true;
  } else if (al_equal(xaBeX64LrSg(s1, head(offs)), xaBeX64LrSg(s2, head(offs)))) {
    return xaBeX64LrSlotsEqP(tail(offs), s1, s2);
  } else {
    return null;
  }
}

/** Translation-validate both body path (`P == P_loop`) and exit path (`P == P_loop ++ P_exit`). */
// local
function xaBeX64LrValidP(pFwd: unknown, pLoop: unknown, pExit: unknown, liveB: unknown, rslotsB: unknown, liveExit: unknown): unknown {
  const sOrig = xaBeX64LrSymRun(pFwd, new Map(), new Map(), sym("init-fl"), new Map());
  const sLoop = (
    (sOrig === null)
      ? null
      : xaBeX64LrSymRun(pLoop, new Map(), new Map(), sym("init-fl"), new Map())
  );
  const sExit = (
    (sLoop === null)
      ? null
      : xaBeX64LrSymRun(pExit, nth(0n, sLoop), nth(1n, sLoop), nth(2n, sLoop), nth(3n, sLoop))
  );
  return (
    (!(sExit === null))
      ? (
        (!(al_eq(nth(2n, sOrig), sym("init-fl"))))
          ? (
            al_equal(nth(2n, sOrig), nth(2n, sLoop))
              ? (
                al_truthy(xaBeX64LrRegsEqP(0n, (liveB & 65535n), nth(0n, sOrig), nth(0n, sLoop)))
                  ? (
                    al_truthy(xaBeX64LrSlotsEqP(mapKeys(rslotsB), nth(1n, sOrig), nth(1n, sLoop)))
                      ? (
                        al_truthy(xaBeX64LrRegsEqP(0n, (liveExit & 65535n), nth(0n, sOrig), nth(0n, sExit)))
                          ? xaBeX64LrSlotsEqP(mapKeys(nth(3n, sOrig)), nth(1n, sOrig), nth(1n, sExit))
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

/** Widen short branches `(6 -> 5, 8 -> 7)` across `xs` when loop inversion adds instructions. */
// local
function xaBeX64LrWiden(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const ins = head(xs);
    const op = head(ins);
    return xaBeX64LrWiden(tail(xs), cons(
      ((op === 6n) ? [5n, nth(1n, ins), nth(2n, ins)] : ((op === 8n) ? [7n, nth(1n, ins)] : ins)),
      acc
    ));
  }
}

/** Add every frame slot the header prefix loads to the body-path slot demand (the next iteration reads it again). */
// local
function xaBeX64LrHdrRsl(p: unknown, m: unknown): unknown {
  if ((p === null)) {
    return m;
  } else if ((head(head(p)) === 2n)) {
    return xaBeX64LrHdrRsl(tail(p), mapPut(m, nth(3n, head(p)), true));
  } else {
    return xaBeX64LrHdrRsl(tail(p), m);
  }
}

/** Walk hot IR before `cold-first` inverting top-tested single-block loops with exit-only prefix sinking. */
// local
function xaBeX64LrWalk(xs: unknown, coldFirst: unknown, gcLo: unknown, safeMin: unknown, initBad: unknown, slotOk: unknown, lblToBid: unknown, liveInM: unknown, callArityM: unknown, retMask: unknown, chg: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    if (al_truthy(chg)) {
      return xaBeX64LrWiden(reverse(acc), null);
    } else {
      return null;
    }
  } else {
    const ins = head(xs);
    const op = head(ins);
    if ((pairp(coldFirst) && al_equal(ins, coldFirst))) {
      if (al_truthy(chg)) {
        return xaBeX64LrWiden(xaRevPrepend(acc, xs), null);
      } else {
        return null;
      }
    } else if (((op === 0n) && numberp(nth(1n, ins)))) {
      const lh = nth(1n, ins);
      const hdr = xaBeX64LrParseHdr(tail(xs), lh, 0n, gcLo, safeMin, initBad, slotOk, null);
      const bscan = (
        (hdr === null)
          ? null
          : xaBeX64LrScanBody(nth(2n, hdr), lh, 0n, coldFirst, new Map(), new Map(), null)
      );
      const hIn = ((bscan === null) ? -1n : xaBeX64LvTgtIn(lh, lblToBid, liveInM));
      const eLbl = ((bscan === null) ? null : nth(2n, nth(1n, hdr)));
      const eIn = ((bscan === null) ? -1n : xaBeX64LvTgtIn(eLbl, lblToBid, liveInM));
      if (((bscan === null) || (hIn < 0n) || (eIn < 0n) || (!((eIn & 65536n) === 0n)))) {
        return xaBeX64LrWalk(tail(xs), coldFirst, gcLo, safeMin, initBad, slotOk, lblToBid, liveInM, callArityM, retMask, chg, cons(ins, acc));
      } else {
        const bRev = nth(0n, bscan);
        const rslotsB = xaBeX64LrHdrRsl(nth(0n, hdr), nth(1n, bscan));
        const after = nth(2n, bscan);
        const liveB = xaBeX64LrBodyLive(bRev, hIn, lblToBid, liveInM, callArityM, retMask);
        const sl = (
          (!((liveB & 65536n) === 0n))
            ? null
            : xaBeX64LrSlice(nth(0n, hdr), gcLo, safeMin, initBad, slotOk, ((liveB & 65535n) | 65536n), rslotsB, null, null)
        );
        const pLoop = ((sl === null) ? null : head(sl));
        const pExit = ((sl === null) ? null : tail(sl));
        const blbl = (".Llrb_" + al_str(lh));
        const xlbl = (".Llrx_" + al_str(lh));
        if ((!((!(pLoop === null)) &&
          (!(al_truthy(xaBeX64ListLongerP(pLoop, 6n)))) &&
          (!lblToBid.has(blbl)) &&
          (!lblToBid.has(xlbl)) &&
          al_truthy(xaBeX64LrValidP(reverse(nth(0n, hdr)), pLoop, pExit, liveB, rslotsB, eIn))))) {
          return xaBeX64LrWalk(tail(xs), coldFirst, gcLo, safeMin, initBad, slotOk, lblToBid, liveInM, callArityM, retMask, chg, cons(ins, acc));
        } else {
          const cc = nth(1n, nth(1n, hdr));
          const inv = xaBeX64InvertCc(cc);
          const hasEx = pairp(pExit);
          const a1 = cons([5n, cc, (al_truthy(hasEx) ? xlbl : eLbl)], xaRevPrepend(pLoop, cons(ins, acc)));
          const a2 = (al_truthy(xaBeX64ListLongerP(bRev, 64n)) ? a1 : cons([51n], a1));
          const a3 = cons([5n, inv, blbl], xaRevPrepend(pLoop, xaAppendFast(bRev, cons([0n, blbl], a2))));
          const a4 = cons([7n, eLbl], (al_truthy(hasEx) ? xaRevPrepend(pExit, cons([0n, xlbl], a3)) : a3));
          return xaBeX64LrWalk(after, coldFirst, gcLo, safeMin, initBad, slotOk, lblToBid, liveInM, callArityM, retMask, true, a4);
        }
      }
    } else {
      return xaBeX64LrWalk(tail(xs), coldFirst, gcLo, safeMin, initBad, slotOk, lblToBid, liveInM, callArityM, retMask, chg, cons(ins, acc));
    }
  }
}

/**
 * Sink exit-only instructions out of top-tested single-block loop headers and invert into bottom-tested loops
 * with exact symbolic translation validation over both loop-body and exit paths.
 */
export function xaBeX64LvSinkRotLoops(irList: unknown, coldFirst: unknown, safeSlotMin: unknown, lblToBid: unknown, liveInM: unknown, callArityM: unknown, retMask: unknown): unknown {
  if (((irList === null) || (lblToBid === null) || (liveInM === null))) {
    return irList;
  } else {
    const pro = (((!(safeSlotMin === null)) && (safeSlotMin < 0n)) ? xaBeX64LvProGcLo(irList, 16n) : null);
    const gcLo = ((pairp(pro) && (head(pro) < 0n)) ? head(pro) : null);
    const fnOk = xaBeX64LrFnOk(irList, gcLo, ((safeSlotMin === null) ? 0n : safeSlotMin), al_bool((!(gcLo === null))));
    if ((fnOk === null)) {
      return irList;
    } else {
      const rw = xaBeX64LrWalk(irList, coldFirst, ((gcLo === null) ? 0n : gcLo), ((safeSlotMin === null) ? 0n : safeSlotMin), ((gcLo === null) ? new Map() : tail(pro)), tail(fnOk), lblToBid, liveInM, callArityM, retMask, null, null);
      if ((rw === null)) {
        return irList;
      } else {
        return rw;
      }
    }
  }
}

