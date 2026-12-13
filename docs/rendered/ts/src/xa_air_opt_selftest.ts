// [Alien pure view (ts) | 129 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x: any): string => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x: any): any => (x ? true : null); // Alien predicates return true or null (nil)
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

/** Self-test helper looking up an optimized function record by name in an AIR module. */
export function xaAirOptStFindFn(mod: unknown, fname: unknown): unknown {
  return xaAirOptStFindFnLoop(xaAirModFuncs(mod), fname);
}

/** Tail-recursive function-list search backing xa-air-opt-st-find-fn. */
export function xaAirOptStFindFnLoop(fns: unknown, fname: unknown): unknown {
  if ((fns === null)) {
    return null;
  } else if (al_equal(xaAirFnName(head(fns)), fname)) {
    return head(fns);
  } else {
    return xaAirOptStFindFnLoop(tail(fns), fname);
  }
}

/** Self-test helper counting instructions with a given opcode within a single block. */
export function xaAirOptStCountOpInsts(insts: unknown, i: unknown, n: unknown, opname: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const ok = al_equal(al_str(xaAirInstOp(al_vec_ref(insts, i))), opname);
    return xaAirOptStCountOpInsts(insts, al_wrap((i + 1n)), n, opname, (al_truthy(ok) ? al_wrap((acc + 1n)) : acc));
  }
}

/** Self-test helper counting total occurrences of an opcode across an AIR function. */
export function xaAirOptStCountOp(fn: unknown, opname: unknown): unknown {
  return xaAirOptStCountOpBlks(xaAirFnBlocks(fn), 0n, al_len(xaAirFnBlocks(fn)), opname, 0n);
}

/** Self-test helper: true when an instruction is a direct `call`/`call.u` to a specific symbolic callee. */
export function xaAirOptStIsCalleeInsP(ins: unknown, callee: unknown): unknown {
  const op = al_str(xaAirInstOp(ins));
  const args = xaAirInstArgs(ins);
  return (
    (al_equal(op, "call") || al_equal(op, "call.u")) &&
    (
      pairp(args) &&
      (
        al_eq(xaAirVOpTag(head(args)), sym("imm-sym")) &&
        al_equal(al_str(xaAirVOpArg1(head(args))), callee)
      )
    )
  );
}

/** Self-test helper: true when a terminator is a `tailcall`/`tailcall.u` to a specific symbolic callee. */
export function xaAirOptStIsCalleeTermP(term: unknown, callee: unknown): unknown {
  if ((term === null)) {
    return null;
  } else {
    const op = al_str(xaAirTermOp(term));
    const targs = xaAirTermArgs(term);
    return (
      (al_equal(op, "tailcall") || al_equal(op, "tailcall.u")) &&
      (
        pairp(targs) &&
        (
          al_eq(xaAirVOpTag(head(targs)), sym("imm-sym")) &&
          al_equal(al_str(xaAirVOpArg1(head(targs))), callee)
        )
      )
    );
  }
}

/** Self-test helper counting `(call|tailcall ... (sym <callee>) ...)` sites across one function. */
export function xaAirOptStCountCalleeInsts(insts: unknown, i: unknown, n: unknown, callee: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    return xaAirOptStCountCalleeInsts(insts, al_wrap((i + 1n)), n, callee, (al_truthy(xaAirOptStIsCalleeInsP(al_vec_ref(insts, i), callee)) ? al_wrap((acc + 1n)) : acc));
  }
}

/** Tail-recursive block loop backing xa-air-opt-st-count-callee. */
export function xaAirOptStCountCalleeBlks(blocks: unknown, b: unknown, nb: unknown, callee: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return acc;
  } else {
    const blk = al_vec_ref(blocks, b);
    const insts = xaAirBlkInsts(blk);
    const term = xaAirBlkTerm(blk);
    const ic = xaAirOptStCountCalleeInsts(insts, 0n, al_len(insts), callee, acc);
    const tc = (al_truthy(xaAirOptStIsCalleeTermP(term, callee)) ? al_wrap((ic + 1n)) : ic);
    return xaAirOptStCountCalleeBlks(blocks, al_wrap((b + 1n)), nb, callee, tc);
  }
}

/** Self-test helper counting `(call (sym <callee>) ...)` or tail `(tailcall (sym <callee>) ...)` sites across one function. */
export function xaAirOptStCountCallee(fn: unknown, callee: unknown): unknown {
  return xaAirOptStCountCalleeBlks(xaAirFnBlocks(fn), 0n, al_len(xaAirFnBlocks(fn)), callee, 0n);
}

/** Tail-recursive block loop backing xa-air-opt-st-count-op. */
export function xaAirOptStCountOpBlks(blocks: unknown, b: unknown, nb: unknown, opname: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return acc;
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
    return xaAirOptStCountOpBlks(blocks, al_wrap((b + 1n)), nb, opname, xaAirOptStCountOpInsts(insts, 0n, al_len(insts), opname, acc));
  }
}

/** Self-test helper returning the first instruction matching an opcode name in a block. */
export function xaAirOptStFindInstOpLoop(insts: unknown, i: unknown, n: unknown, opname: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_vec_ref(insts, i);
    if (al_equal(al_str(xaAirInstOp(ins)), opname)) {
      return ins;
    } else {
      return xaAirOptStFindInstOpLoop(insts, al_wrap((i + 1n)), n, opname);
    }
  }
}

/** Self-test helper returning the first instruction matching an opcode across a function. */
export function xaAirOptStFindInst(fn: unknown, opname: unknown): unknown {
  return xaAirOptStFindInstBlks(xaAirFnBlocks(fn), 0n, al_len(xaAirFnBlocks(fn)), opname);
}

/** Tail-recursive block loop backing xa-air-opt-st-find-inst. */
export function xaAirOptStFindInstBlks(blocks: unknown, b: unknown, nb: unknown, opname: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
    const r = xaAirOptStFindInstOpLoop(insts, 0n, al_len(insts), opname);
    if ((!(r === null))) {
      return r;
    } else {
      return xaAirOptStFindInstBlks(blocks, al_wrap((b + 1n)), nb, opname);
    }
  }
}

/** Self-test helper counting instructions in a block matching an opcode and (key . val) attribute. */
export function xaAirOptStCountAttrInsts(insts: unknown, i: unknown, n: unknown, opname: unknown, key: unknown, val: unknown, acc: unknown): unknown {
  if ((i >= n)) {
    return acc;
  } else {
    const ins = al_vec_ref(insts, i);
    const ah = xaAirVGetAttr(xaAirInstAttrs(ins), key);
    const ok = (
      al_equal(al_str(xaAirInstOp(ins)), opname) &&
      (al_bool((!(ah === null))) && al_equal(tail(ah), val))
    );
    return xaAirOptStCountAttrInsts(insts, al_wrap((i + 1n)), n, opname, key, val, (al_truthy(ok) ? al_wrap((acc + 1n)) : acc));
  }
}

/** Self-test helper counting instructions in a function matching an opcode and attribute value (e.g., tag0, alloc-batch-*). */
export function xaAirOptStCountAttr(fn: unknown, opname: unknown, key: unknown, val: unknown): unknown {
  return xaAirOptStCountAttrBlks(xaAirFnBlocks(fn), 0n, al_len(xaAirFnBlocks(fn)), opname, key, val, 0n);
}

/** Tail-recursive block loop backing xa-air-opt-st-count-attr. */
export function xaAirOptStCountAttrBlks(blocks: unknown, b: unknown, nb: unknown, opname: unknown, key: unknown, val: unknown, acc: unknown): unknown {
  if ((b >= nb)) {
    return acc;
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
    return xaAirOptStCountAttrBlks(blocks, al_wrap((b + 1n)), nb, opname, key, val, xaAirOptStCountAttrInsts(insts, 0n, al_len(insts), opname, key, val, acc));
  }
}

/** Self-test predicate checking whether a function contains an (h.const (i val)) matching a target integer. */
export function xaAirOptStHasConstIP(fn: unknown, val: unknown): unknown {
  return xaAirOptStHasConstBlks(xaAirFnBlocks(fn), 0n, al_len(xaAirFnBlocks(fn)), val);
}

/** Tail-recursive block loop backing xa-air-opt-st-has-const-i-p. */
export function xaAirOptStHasConstBlks(blocks: unknown, b: unknown, nb: unknown, val: unknown): unknown {
  if ((b >= nb)) {
    return null;
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
    if (al_truthy(xaAirOptStHasConstInsts(insts, 0n, al_len(insts), val))) {
      return true;
    } else {
      return xaAirOptStHasConstBlks(blocks, al_wrap((b + 1n)), nb, val);
    }
  }
}

/** Tail-recursive instruction scan checking for (h.const (i val)) inside a single block. */
export function xaAirOptStHasConstInsts(insts: unknown, i: unknown, n: unknown, val: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else {
    const ins = al_vec_ref(insts, i);
    if ((al_equal(al_str(xaAirInstOp(ins)), "h.const") &&
      pairp(xaAirInstArgs(ins)) &&
      al_eq(xaAirVOpTag(head(xaAirInstArgs(ins))), sym("imm-i")) &&
      (xaAirVOpArg1(head(xaAirInstArgs(ins))) === val))) {
      return true;
    } else {
      return xaAirOptStHasConstInsts(insts, al_wrap((i + 1n)), n, val);
    }
  }
}

/** Self-test predicate verifying that every h.eq instruction in a block folded to (h.eq nil nil). */
export function xaAirOptStAllHeqTrueP(insts: unknown, i: unknown, n: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const ins = al_vec_ref(insts, i);
    if (al_equal(al_str(xaAirInstOp(ins)), "h.eq")) {
      if (al_equal(xaAirInstArgs(ins), [[sym("imm-nil")], [sym("imm-nil")]])) {
        return xaAirOptStAllHeqTrueP(insts, al_wrap((i + 1n)), n);
      } else {
        return null;
      }
    } else {
      return xaAirOptStAllHeqTrueP(insts, al_wrap((i + 1n)), n);
    }
  }
}

/** Self-test helper returning the target block name of a named block's `jump` terminator, or nil. */
export function xaAirOptStJumpTarget(fn: unknown, bname: unknown): unknown {
  const b = (xaAirFnBlkidx(fn).get(bname) ?? null);
  if ((b === null)) {
    return null;
  } else {
    const term = xaAirBlkTerm(al_vec_ref(xaAirFnBlocks(fn), b));
    if (((!(term === null)) &&
      al_equal(al_str(xaAirTermOp(term)), "jump") &&
      al_eq(xaAirVOpTag(head(xaAirTermArgs(term))), sym("blk-ref")))) {
      return xaAirVOpArg1(head(xaAirTermArgs(term)));
    } else {
      return null;
    }
  }
}

/** Checks that a threaded false edge reaches its final target after the second AIR-H pass prunes the empty intermediary. */
// local
function xaAirOptStFalseEdgeBypassedP(fn: unknown, from: unknown, bypassed: unknown, target: unknown): unknown {
  if ((fn === null)) {
    return null;
  } else {
    const idx = xaAirFnBlkidx(fn);
    const b = (idx.get(from) ?? null);
    return (
      (!(b === null))
        ? (
          (!idx.has(bypassed))
            ? (() => {
              const term = xaAirBlkTerm(al_vec_ref(xaAirFnBlocks(fn), b));
              return (
                al_equal(xaAirTermOp(term), "br")
                  ? (() => {
                    const edge = nth(2n, xaAirTermArgs(term));
                    return (al_eq(xaAirVOpTag(edge), sym("blk-ref")) && al_equal(xaAirVOpArg1(edge), target));
                  })()
                  : null
              );
            })()
            : null
        )
        : null
    );
  }
}

/**
 * Self-test: tagged constants beyond +-2^57 only prove tag 0, raw words beyond the fixnum range give nothing, and
 * tag extraction and masking stay BigInt-safe.
 */
export function xaAirOptStJtBigintP(): unknown {
  return (
    al_equal(xaAirOptJtImmInfo([sym("imm-i"), 144115188075855872n], null), cons(true, 0n)) &&
    (
      al_equal(xaAirOptJtImmInfo([sym("imm-i"), -144115188075855872n], null), cons(sym("b"), -1152921504606846976n)) &&
      (
        al_bool((xaAirOptJtImmInfo([sym("imm-i"), 1152921504606846976n], true) === null)) &&
        (
          al_bool((xaAirOptJtLow3(-9223372036854775807n) === 1n)) &&
          (
            al_equal(xaAirOptJtAndInfo(cons(sym("b"), 9223372036854775807n), cons(sym("b"), 7n)), cons(sym("b"), 7n)) &&
            al_bool((xaAirOptJtAndInfo(cons(sym("b"), 9223372036854775807n), cons(sym("b"), 12n)) === null))
          )
        )
      )
    )
  );
}

/** Self-test: `l.fix.word` clears the low three bits of an exact word and proves tag 0 otherwise. */
export function xaAirOptStJtFixWordP(): unknown {
  const cst = cons(new Map(), new Map());
  return (
    al_equal(xaAirOptJtEvalOp("l.fix.word", [[sym("imm-i"), 7n]], null, cst, "val", null), cons(sym("b"), 0n)) &&
    (
      al_equal(xaAirOptJtEvalOp("l.fix.word", [[sym("imm-i"), 13n]], null, cst, "val", null), cons(sym("b"), 8n)) &&
      al_equal(xaAirOptJtEvalOp("l.fix.word", [[sym("var"), "w"]], [cons("w", cons(true, 5n))], cst, "val", "i64"), cons(true, 0n))
    )
  );
}

/** Self-test: raw arithmetic and ordered comparisons fold only at i64, never at a narrower wrapping width. */
export function xaAirOptStJtNarrowP(): unknown {
  const cst = cons(new Map(), new Map());
  const big = [[sym("imm-i"), 2147483647n], [sym("imm-i"), 1n]];
  const cmp = [[sym("imm-i"), 2147483648n], [sym("imm-i"), 0n]];
  return (
    al_bool((xaAirOptJtEvalOp("l.add", big, null, cst, "i32", "i32") === null)) &&
    (
      al_equal(xaAirOptJtEvalOp("l.add", big, null, cst, "i64", "i64"), cons(sym("b"), 2147483648n)) &&
      (
        al_bool((xaAirOptJtEvalOp("l.lt", cmp, null, cst, "b1", "i32") === null)) &&
        (
          al_equal(xaAirOptJtEvalOp("l.lt", cmp, null, cst, "b1", "i64"), cons(sym("b"), 0n)) &&
          al_bool((xaAirOptJtEvalOp("l.eq", cmp, null, cst, "b1", "i8") === null))
        )
      )
    )
  );
}

/**
 * Builds the test-chain blocks of the wide-join self-test: block t<i> compares x with i and on a match jumps to the
 * join with y, else falls through to t<i+1>; the last block passes nil, the only edge the join's null test decides.
 */
export function xaAirOptStWideBlks(i: bigint, n: bigint, acc: unknown): unknown {
  if ((i > n)) {
    return acc;
  } else {
    const si = al_str(i);
    const line = (
      (i === n)
        ? ("    (block t" + si + " ()\n      (= (nv val) (h.const nil))\n      (jump (j nv)))\n")
        : ("    (block t" + si + " ()\n      (= (k" + si + " val) (h.const (i " + si + ")))\n      (= (c" + si + " b1) (h.eq x k" + si + "))\n      (br c" + si + " (j y) t" + al_str(al_wrap((i + 1n))) + "))\n")
    );
    return xaAirOptStWideBlks(al_wrap((i + 1n)), n, (acc + line));
  }
}

/**
 * Self-test helper running the jump-threading dominance check for bypassing join `bn` toward `sn` (other successor
 * `on`, names used in block `un`) over a parsed function's own CFG; returns (ok . fuel-left).
 */
export function xaAirOptStJtDom(fn: unknown, bn: unknown, on: unknown, sn: unknown, un: unknown, fuel: bigint): unknown {
  const blocks = xaAirFnBlocks(fn);
  const blkidx = xaAirFnBlkidx(fn);
  const rr = xaAirOptBlksRpoOpt(blocks, blkidx, null);
  const pm = xaAirOptGvnPredsOpt(head(rr), blocks, blkidx, new Map(), true);
  const idom = xaAirOptJtIdom(head(rr), pm, tail(rr), new Map(), 6n);
  return cons(
    (
      (!(idom === null))
        ? xaAirOptJtDomOkP(
          (blkidx.get(bn) ?? null),
          (blkidx.get(on) ?? null),
          (blkidx.get(sn) ?? null),
          [(blkidx.get(un) ?? null)],
          cons(idom, pm)
        )
        : null
    ),
    fuel
  );
}

/**
 * Self-test: a join fed by a 600-deep test chain threads its decided nil edge (the unused entry test only makes the
 * function big enough for GVN), and the dominance check behind that bypass walks only the other successor's own region
 * (no fuel spent) instead of the whole dominator chain.
 */
export function xaAirOptStJtWideJoinP(): unknown {
  const n = 600n;
  const src = ("(air-module jt_wide\n  (func w ((x val) (y val)) -> (val)\n    (attrs (effects trap))\n" + "    (block entry ((x val) (y val))\n      (= (q b1) (h.is (kind fix) x))\n      (jump t0))\n" + xaAirOptStWideBlks(0n, n, "") + "    (block j ((v val))\n      (= (z b1) (h.null? v))\n      (br z none some))\n" + "    (block none ()\n      (= (e val) (h.const (i 0)))\n      (ret e))\n" + "    (block some () (ret v))))\n");
  const pr = xaAirParseStr(src);
  const fn0 = (al_truthy(xaAirErrP(pr)) ? null : xaAirOptStFindFn(tail(pr), "w"));
  const dr = ((fn0 === null) ? null : xaAirOptStJtDom(fn0, "j", "some", "none", "some", 100n));
  const or1 = (al_truthy(xaAirErrP(pr)) ? pr : xaAirOptHMod(tail(pr)));
  const fn = (al_truthy(xaAirErrP(or1)) ? null : xaAirOptStFindFn(tail(or1), "w"));
  return (
    pairp(dr)
      ? (
        al_eq(head(dr), true)
          ? (
            (tail(dr) === 100n)
              ? xaAirOptStFalseEdgeBypassedP(fn, ("t" + al_str(al_wrap((n - 1n)))), ("t" + al_str(n)), "none")
              : null
          )
          : null
      )
      : null
  );
}

/**
 * Self-test: a decided edge is not threaded past a join whose parameter is used where the other successor's path
 * merges with the taken one, and a use behind a diamond inside the other successor's region still threads.
 */
export function xaAirOptStJtMergeUseP(): unknown {
  const src = ("(air-module jt_merge\n" + "  (func m ((x val) (y val)) -> (val)\n" + "    (attrs (effects read trap))\n" + "    (block entry ((x val) (y val))\n" + "      (= (c0 b1) (h.is (kind pair) x))\n" + "      (br c0 isp notp))\n" + "    (block isp ()\n      (= (hd val) (h.car x))\n      (jump (join hd)))\n" + "    (block notp ()\n      (= (nv val) (h.const nil))\n      (jump (join nv)))\n" + "    (block join ((v val))\n      (= (z b1) (h.null? v))\n      (br z empty full))\n" + "    (block empty () (= (e0 val) (h.const (i 1))) (jump (tail e0)))\n" + "    (block full () (= (e1 val) (h.const (i 2))) (jump (tail e1)))\n" + "    (block tail ((k val)) (ret v)))\n" + "  (func d ((x val) (y val)) -> (val)\n" + "    (attrs (effects read trap))\n" + "    (block entry ((x val) (y val))\n" + "      (= (c0 b1) (h.is (kind pair) x))\n" + "      (br c0 isp notp))\n" + "    (block isp ()\n      (= (hd val) (h.car x))\n      (jump (join hd)))\n" + "    (block notp ()\n      (= (nv val) (h.const nil))\n      (jump (join nv)))\n" + "    (block join ((v val))\n      (= (z b1) (h.null? v))\n      (br z empty full))\n" + "    (block empty ()\n      (= (e val) (h.const (i 0)))\n      (ret e))\n" + "    (block full ()\n      (= (c1 b1) (h.is (kind fix) y))\n      (br c1 fa fb))\n" + "    (block fa () (= (a0 val) (h.const (i 1))) (jump (fj a0)))\n" + "    (block fb () (= (b0 val) (h.const (i 2))) (jump (fj b0)))\n" + "    (block fj ((k val)) (ret v))))\n");
  const pr = xaAirParseStr(src);
  const m0 = (al_truthy(xaAirErrP(pr)) ? null : xaAirOptStFindFn(tail(pr), "m"));
  const d0 = (al_truthy(xaAirErrP(pr)) ? null : xaAirOptStFindFn(tail(pr), "d"));
  const mr = ((m0 === null) ? null : xaAirOptStJtDom(m0, "join", "full", "empty", "tail", 100n));
  const dr = ((d0 === null) ? null : xaAirOptStJtDom(d0, "join", "full", "empty", "fj", 100n));
  const or1 = (al_truthy(xaAirErrP(pr)) ? pr : xaAirOptHMod(tail(pr)));
  const vr = (al_truthy(xaAirErrP(or1)) ? [null, null] : xaAirVerifyMod(tail(or1)));
  const m1 = (al_truthy(xaAirErrP(or1)) ? null : xaAirOptStFindFn(tail(or1), "m"));
  const d1 = (al_truthy(xaAirErrP(or1)) ? null : xaAirOptStFindFn(tail(or1), "d"));
  return (
    pairp(mr)
      ? (
        (head(mr) === null)
          ? (
            pairp(dr)
              ? (
                al_eq(head(dr), true)
                  ? (
                    (!(head(vr) === null))
                      ? (
                        (!(m1 === null))
                          ? (
                            (!(d1 === null))
                              ? (
                                al_equal(xaAirOptStJumpTarget(m1, "notp"), "join")
                                  ? xaAirOptStFalseEdgeBypassedP(d1, "entry", "notp", "empty")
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
 * Self-test: after jump threading leaves a join with one predecessor, the second fact round folds the type tests on
 * its parameter, so AIR-L carries no header load on the now statically known pair for the verifier to reject.
 */
export function xaAirOptStRefoldE2eP(): unknown {
  const h0 = xaAirLowerStr(
    "opt_refold",
    ("(def rf (x) (let ((v (if x nil (cons x x)))) (if (null v) 0 (list (i64-vecp v) (mapp v) (pairp v)))))" + " (rf 1)")
  );
  const h1 = (al_truthy(xaAirErrP(h0)) ? h0 : xaAirOptHMod(tail(h0)));
  const hv = (al_truthy(xaAirErrP(h1)) ? [null, null] : xaAirVerifyMod(tail(h1)));
  const l0 = (al_truthy(xaAirErrP(h1)) ? h1 : xaAirH2lMod(tail(h1)));
  const l1 = (al_truthy(xaAirErrP(l0)) ? l0 : xaAirOptLMod(tail(l0)));
  const lv = (al_truthy(xaAirErrP(l1)) ? [null, null] : xaAirVerifyMod(tail(l1)));
  const fn = (al_truthy(xaAirErrP(h1)) ? null : xaAirOptStFindFn(tail(h1), "rf"));
  return (
    al_bool((!(head(hv) === null))) &&
    (
      al_bool((!(head(lv) === null))) &&
      (al_bool((!(fn === null))) && al_bool((xaAirOptStCountOp(fn, "h.is") === 0n)))
    )
  );
}

/**
 * Self-test helper: lowers `src` to AIR-H, optimizes it, and reports whether AIR-H and the optimized AIR-L both
 * verify and function `fname` keeps no h.is type test.
 */
export function xaAirOptStSrcFoldsP(modName: unknown, src: unknown, fname: unknown): unknown {
  const h0 = xaAirLowerStr(modName, src);
  const h1 = (al_truthy(xaAirErrP(h0)) ? h0 : xaAirOptHMod(tail(h0)));
  const hv = (al_truthy(xaAirErrP(h1)) ? [null, null] : xaAirVerifyMod(tail(h1)));
  const l0 = (al_truthy(xaAirErrP(h1)) ? h1 : xaAirH2lMod(tail(h1)));
  const l1 = (al_truthy(xaAirErrP(l0)) ? l0 : xaAirOptLMod(tail(l0)));
  const lv = (al_truthy(xaAirErrP(l1)) ? [null, null] : xaAirVerifyMod(tail(l1)));
  const fn = (al_truthy(xaAirErrP(h1)) ? null : xaAirOptStFindFn(tail(h1), fname));
  return (
    al_bool((!(head(hv) === null))) &&
    (
      al_bool((!(head(lv) === null))) &&
      (al_bool((!(fn === null))) && al_bool((xaAirOptStCountOp(fn, "h.is") === 0n)))
    )
  );
}

/**
 * Builds stages `i`..`n` of a refold cascade: stage i joins y with (cons v<i-1> z) on (i64-vecp v<i-1>), so its join
 * keeps a single live predecessor only once the previous stage's test folds.
 */
export function xaAirOptStCascadeLets(i: bigint, n: bigint, acc: unknown): unknown {
  if ((i > n)) {
    return acc;
  } else {
    const pv = ("v" + al_str(al_wrap((i - 1n))));
    return xaAirOptStCascadeLets(al_wrap((i + 1n)), n, (acc + " (let ((v" + al_str(i) + " (if (i64-vecp " + pv + ") y (cons " + pv + " z))))"));
  }
}

/** Appends `k` copies of `s` to `acc` (the closing parentheses of a generated cascade). */
export function xaAirOptStRepeatStr(s: unknown, k: bigint, acc: unknown): unknown {
  if ((k <= 0n)) {
    return acc;
  } else {
    return xaAirOptStRepeatStr(s, al_wrap((k - 1n)), (acc + s));
  }
}

/** Source of an `n`-stage refold cascade function `casc` (threading the nil edge of v0 starts it). */
export function xaAirOptStCascadeSrc(n: bigint): unknown {
  const vn = ("v" + al_str(n));
  return ("(def casc (x y z) (let ((v0 (if x nil (cons x x)))) (if (null v0) 0" + xaAirOptStCascadeLets(1n, n, "") + " (if (i64-vecp " + vn + ") 1 (if (pairp " + vn + ") (car " + vn + ") 3))" + xaAirOptStRepeatStr(")", n, "") + "))) (casc nil 1 2)");
}

/**
 * Self-test (rev-2 R21 HIGH-1): joins left with one predecessor in a cascade (the second only once the first one's
 * type test folds and its dead arm goes) fold every type test, for the two-stage reproducer and a 24-stage chain, so
 * AIR-L verifies instead of rejecting a header load on a statically known pair.
 */
export function xaAirOptStRefoldCascadeP(): unknown {
  return (
    al_truthy(xaAirOptStSrcFoldsP("opt_refold2", ("(def worker (x y z) (let ((v1 (if x nil (cons x x)))) (if (null v1) 0" + " (let ((v2 (if (i64-vecp v1) y (cons v1 z)))) (if (i64-vecp v2) 1 (if (pairp v2) (car v2) 3))))))" + " (worker nil 1 2)"), "worker"))
      ? xaAirOptStSrcFoldsP("opt_refold24", xaAirOptStCascadeSrc(24n), "casc")
      : null
  );
}

/**
 * Self-test: one fact pass folds a type test that only a dead edge kept open. Entry's test on the pair `p` folds
 * false, so join `j` takes `v` only from `b` and folds its own test in the same pass, the two-block dead arm `a`/`a2`
 * included; `j`'s check on `z` is elided to `z` itself, not to b's check result (which does not dominate `j` while
 * `a2` still enters it), so the pass output verifies. In `g` the first test stays open and nothing folds.
 */
export function xaAirOptStFactsDeadEdgeP(): unknown {
  const src = ("(air-module dedge\n" + "  (func f ((x val) (y val) (z val)) -> (val)\n" + "    (attrs (effects read alloc move hp trap))\n" + "    (block entry ((x val) (y val) (z val))\n" + "      (= (p val) (h.cons x y))\n" + "      (= (c1 b1) (h.is (kind i64-vec) p))\n" + "      (br c1 a b))\n" + "    (block a () (jump a2))\n" + "    (block a2 () (jump (j y)))\n" + "    (block b ()\n" + "      (= (k val) (h.check (kind pair) z))\n" + "      (= (q val) (h.cons p k))\n" + "      (jump (j q)))\n" + "    (block j ((v val))\n" + "      (= (k2 val) (h.check (kind pair) z))\n" + "      (= (c2 b1) (h.is (kind i64-vec) v))\n" + "      (br c2 t2 f2))\n" + "    (block t2 () (ret k2))\n" + "    (block f2 () (ret v)))\n" + "  (func g ((x val) (y val) (z val)) -> (val)\n" + "    (attrs (effects read alloc move hp trap))\n" + "    (block entry ((x val) (y val) (z val))\n" + "      (= (c1 b1) (h.is (kind i64-vec) x))\n" + "      (br c1 a b))\n" + "    (block a () (jump (j y)))\n" + "    (block b ()\n" + "      (= (q val) (h.cons x z))\n" + "      (jump (j q)))\n" + "    (block j ((v val))\n" + "      (= (c2 b1) (h.is (kind i64-vec) v))\n" + "      (br c2 t2 f2))\n" + "    (block t2 () (ret y))\n" + "    (block f2 () (ret v))))\n");
  const pr = xaAirParseStr(src);
  const m0 = (al_truthy(xaAirErrP(pr)) ? null : tail(pr));
  const f0 = ((m0 === null) ? null : xaAirOptStFindFn(m0, "f"));
  const g0 = ((m0 === null) ? null : xaAirOptStFindFn(m0, "g"));
  const f1 = ((f0 === null) ? null : xaAirOptHFacts(f0));
  const g1 = ((g0 === null) ? null : xaAirOptHFacts(g0));
  const vr = (
    ((f1 === null) || (g1 === null))
      ? [null, null]
      : xaAirVerifyMod(xaAirMkMod(xaAirModName(m0), xaAirModData(m0), [f1, g1], xaAirModAttrs(m0)))
  );
  return (
    al_bool((!(head(vr) === null))) &&
    (
      al_bool((xaAirOptStCountOp(f1, "h.is") === 0n)) &&
      (
        al_bool((xaAirOptStCountOp(f1, "h.check") === 1n)) &&
        al_bool((xaAirOptStCountOp(g1, "h.is") === 2n))
      )
    )
  );
}

/**
 * Self-test: refold repeats its round while one folds a branch. The entry branch on `(h.eq k1 k2)` of two distinct
 * constants is left to cfold (the fact pass only folds `cp`), and only the round after that fold sees join `j` with
 * one predecessor and folds its test on the pair `p`; a single round left that h.is for the AIR-L verifier.
 */
export function xaAirOptStRefoldRepeatP(): unknown {
  const src = ("(air-module rrep\n" + "  (func g ((x val) (y val)) -> (val)\n" + "    (attrs (effects read alloc move hp trap))\n" + "    (block entry ((x val) (y val))\n" + "      (= (p val) (h.cons x y))\n" + "      (= (cp b1) (h.is (kind pair) p))\n" + "      (= (k1 val) (h.const (i 1)))\n" + "      (= (k2 val) (h.const (i 2)))\n" + "      (= (c b1) (h.eq k1 k2))\n" + "      (br c a b))\n" + "    (block a () (jump (j y)))\n" + "    (block b () (jump (j p)))\n" + "    (block j ((v val))\n" + "      (= (c2 b1) (h.is (kind i64-vec) v))\n" + "      (br c2 t2 f2))\n" + "    (block t2 () (ret y))\n" + "    (block f2 () (ret v))))\n");
  const pr = xaAirParseStr(src);
  const m0 = (al_truthy(xaAirErrP(pr)) ? null : tail(pr));
  const f0 = ((m0 === null) ? null : xaAirOptStFindFn(m0, "g"));
  const rf = ((f0 === null) ? null : xaAirOptHRefold(xaAirFnBlocks(f0), xaAirFnBlkidx(f0)));
  const f1 = (pairp(rf) ? xaAirOptRebuildFn(f0, head(rf)) : null);
  const vr = (
    (f1 === null)
      ? [null, null]
      : xaAirVerifyMod(xaAirMkMod(xaAirModName(m0), xaAirModData(m0), [f1], xaAirModAttrs(m0)))
  );
  return (
    pairp(rf) &&
    (
      al_eq(tail(rf), true) &&
      (
        al_bool((!(head(vr) === null))) &&
        (
          al_bool((xaAirOptStCountOp(f1, "h.is") === 0n)) &&
          al_bool(((xaAirFnBlkidx(f1).get("a") ?? null) === null))
        )
      )
    )
  );
}

/**
 * Self-test (rev-2 R21 CRIT-1): a decided edge is not threaded past a join whose other successor is the entry block,
 * here the target of a self-TCO jump from the join. The call enters it with no CFG edge, so it dominates the taken
 * successor and every use, and threading `notp` to `s` would leave u's use of `v` undominated.
 */
export function xaAirOptStJtEntryOtherP(): unknown {
  const src = ("(air-module ce1\n" + "  (func bad_entry ((x val) (y val)) -> (val)\n" + "    (attrs (effects read trap div))\n" + "    (block entry ((x val) (y val)) (= (c0 b1) (h.is (kind pair) x)) (br c0 isp notp))\n" + "    (block isp () (= (hd val) (h.car x)) (jump (join hd)))\n" + "    (block notp () (= (nv val) (h.const nil)) (jump (join nv)))\n" + "    (block join ((v val)) (= (k val) (h.car v)) (= (z b1) (h.null? v)) (br z s (entry v y)))\n" + "    (block s () (= (t0 val) (h.const (i 1))) (jump u))\n" + "    (block u () (ret k))))\n");
  const pr = xaAirParseStr(src);
  const v0 = (al_truthy(xaAirErrP(pr)) ? [null, null] : xaAirVerifyMod(tail(pr)));
  const f0 = (al_truthy(xaAirErrP(pr)) ? null : xaAirOptStFindFn(tail(pr), "bad_entry"));
  const dr = ((f0 === null) ? null : xaAirOptStJtDom(f0, "join", "entry", "s", "u", 100n));
  const or1 = (al_truthy(xaAirErrP(pr)) ? pr : xaAirOptHMod(tail(pr)));
  const v1 = (al_truthy(xaAirErrP(or1)) ? [null, null] : xaAirVerifyMod(tail(or1)));
  const f1 = (al_truthy(xaAirErrP(or1)) ? null : xaAirOptStFindFn(tail(or1), "bad_entry"));
  return (
    al_bool((!(head(v0) === null))) &&
    (
      pairp(dr) &&
      (
        al_bool((head(dr) === null)) &&
        (
          al_bool((!(head(v1) === null))) &&
          (al_bool((!(f1 === null))) && al_equal(xaAirOptStJumpTarget(f1, "notp"), "join"))
        )
      )
    )
  );
}

/** Converts a self-test boolean assertion into nil on pass or the check's name string on failure. */
export function xaAirOptStCheck(ok: unknown, name: unknown): unknown {
  if (al_truthy(ok)) {
    return null;
  } else {
    return name;
  }
}

/** Builds the body of an n-block trivial parameter chain to verify path-compressed subst resolution > 64 hops. */
export function xaAirOptStChainBlks(i: unknown, n: unknown, acc: unknown): unknown {
  if ((i > n)) {
    return acc;
  } else {
    const si = al_str(i);
    const sn = al_str(al_wrap((i + 1n)));
    const line = (
      (i === n)
        ? ("    (block b" + si + " ((p" + si + " i64)) (ret p" + si + ")))\n")
        : ("    (block b" + si + " ((p" + si + " i64)) (jump (b" + sn + " p" + si + ")))\n")
    );
    return xaAirOptStChainBlks(al_wrap((i + 1n)), n, (acc + line));
  }
}

/** Verifies that a 68-block trivial block-param chain collapses to 1 block and passes AIR verification. */
export function xaAirOptStLongChainP(): unknown {
  const src = ("(air-module chain68\n  (func f ((x i64)) -> (i64)\n" + "    (block entry ((x i64)) (jump (b1 x)))\n" + xaAirOptStChainBlks(1n, 68n, "") + ")\n");
  const pr = xaAirParseStr(src);
  const or1 = (al_truthy(xaAirErrP(pr)) ? pr : xaAirOptLMod(tail(pr)));
  const vr = (al_truthy(xaAirErrP(or1)) ? [null, null] : xaAirVerifyMod(tail(or1)));
  const fn = (al_truthy(xaAirErrP(or1)) ? null : xaAirOptStFindFn(tail(or1), "f"));
  return (
    al_bool((!(head(vr) === null))) &&
    (al_bool((!(fn === null))) && al_bool((al_len(xaAirFnBlocks(fn)) === 1n)))
  );
}

/** Exercises M4b static closure dispatch, scalar tail truncation, and dynamic-call fallbacks. */
export function xaAirOptStCallSpecializationP(): unknown {
  const r = xaAirLowerStr(
    "call-test",
    ("(def s (x) (+ 1 (funcall (lambda (a) (fx+ a 2)) x)))\n" + "(def tt (x) -> any (let ((f (lambda (a) (fx+ a 2)))) (funcall f x)))\n" + "(def gg (x) -> i64 (funcall (lambda (a) (fx+ a 2)) x))\n" + "(def cap (x) (funcall (lambda (a) (fx+ a x)) 1))\n" + "(def bad (x) (funcall (lambda (a) (fx+ a 2)) x x))\n" + "(def mv (x) (bind (a b c) (funcall (lambda (a) (values a 2)) x) (list a b c)))\n" + "(def keep (x) (let ((f (lambda (a) (fx+ a 2)))) (list (funcall f x) f)))\n")
  );
  const fs = (al_truthy(xaAirErrP(r)) ? null : xaAirModFuncs(tail(r)));
  const f1 = xaAirOptHKnownCloLocal(fs);
  const m = xaAirMkMod("call-test", null, f1, null);
  const s = xaAirOptStFindFn(m, "s");
  const tt = xaAirOptStFindFn(m, "tt");
  const gg = xaAirOptStFindFn(m, "gg");
  const cap = xaAirOptStFindFn(m, "cap");
  const bad = xaAirOptStFindFn(m, "bad");
  const mv = xaAirOptStFindFn(m, "mv");
  const keep = xaAirOptStFindFn(m, "keep");
  return (
    al_truthy(s)
      ? (
        al_truthy(tt)
          ? (
            al_truthy(gg)
              ? (
                al_truthy(cap)
                  ? (
                    al_truthy(bad)
                      ? (
                        al_truthy(mv)
                          ? (
                            al_truthy(keep)
                              ? (
                                al_bool((xaAirOptStCountOp(s, "call") === 1n)) &&
                                (
                                  al_bool((xaAirOptStCountOp(s, "h.clo.new") === 0n)) &&
                                  (
                                    al_equal(xaAirTermOp(xaAirBlkTerm(al_vec_ref(xaAirFnBlocks(tt), 0n))), "tailcall") &&
                                    (
                                      al_bool((xaAirTermAttrs(xaAirBlkTerm(al_vec_ref(xaAirFnBlocks(tt), 0n))) === null)) &&
                                      (
                                        al_equal(xaAirTermAttrs(xaAirBlkTerm(al_vec_ref(xaAirFnBlocks(gg), 0n))), [["ret-guard", "fix"]]) &&
                                        (
                                          al_bool((xaAirOptStCountOp(cap, "h.clo.new") === 1n)) &&
                                          (
                                            al_bool((xaAirOptStCountOp(bad, "h.clo.new") === 1n)) &&
                                            (
                                              al_bool((xaAirOptStCountOp(mv, "h.clo.new") === 1n)) &&
                                              al_bool((xaAirOptStCountOp(keep, "h.clo.new") === 1n))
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

/** Checks that DCE preserves untouched vectors and copies a retained suffix in order after a deletion. */
export function xaAirOptStDceVectorP(): unknown {
  const keep1 = xaAirMkInst([["v1", "i64"]], "l.add", [[sym("imm-i"), 1n], [sym("imm-i"), 2n]], null, null, null);
  const dead = xaAirMkInst([["v2", "i64"]], "l.add", [[sym("imm-i"), 3n], [sym("imm-i"), 4n]], null, null, null);
  const keep2 = xaAirMkInst([["v3", "i64"]], "l.add", [[sym("imm-i"), 5n], [sym("imm-i"), 6n]], null, null, null);
  const keep3 = xaAirMkInst([["v4", "i64"]], "l.add", [[sym("imm-i"), 7n], [sym("imm-i"), 8n]], null, null, null);
  const insts = [keep1, dead, keep2, keep3];
  const uses = new Map<any, any>([["v1", 1n], ["v3", 1n], ["v4", 1n]]);
  const filtered = xaAirOptDceFilterRev(insts, 3n, uses, null, null);
  const kept = xaAirOptDceFilterRev(insts, 3n, mapPut(uses, "v2", 1n), null, null);
  return (
    al_equal(head(filtered), [keep1, keep2, keep3]) &&
    (al_eq(head(kept), insts) && al_bool((nth(2n, kept) === null)))
  );
}

/** Check every current shortcut member against the authoritative effects/flags, not the optimized path itself. */
export function xaAirOptStShortcutsP(ops: unknown): unknown {
  if ((ops === null)) {
    return true;
  } else {
    const op = head(ops);
    const info = xaAirOpInfo(op);
    const pure = xaAirOptDcePureFastP(op);
    return (
      (!(info === null))
        ? (
          al_truthy(xaAirOptGvnNonbarrierFastP(op))
            ? (
              (!(al_truthy(xaAirOptGvnBarrierP(op, [sym("test-metadata")]))))
                ? (
                  ((!al_truthy(pure)) ||
                    ((nth(4n, info) === 0n) && (nth(5n, info) === 0n) && (!al_truthy(xaAirOptProtectedOpP(op)))))
                    ? xaAirOptStShortcutsP(tail(ops))
                    : null
                )
                : null
            )
            : null
        )
        : null
    );
  }
}

/** Ensure shortcut opcodes keep their metadata contracts, including purity for the DCE subset. */
export function xaAirOptStOpShortcutsP(): unknown {
  return xaAirOptStShortcutsP([
    "h.const",
    "h.car",
    "h.cdr",
    "h.eq",
    "h.fx.add",
    "h.fx.sub",
    "h.fx.mul",
    "h.fx.and",
    "h.fx.or",
    "h.fx.xor",
    "h.fx.shl",
    "h.fx.shr",
    "h.fx.eq",
    "h.fx.lt",
    "h.fx.gt",
    "h.fx.le",
    "h.fx.ge",
    "h.is",
    "h.null?",
    "h.refine",
    "h.str.len",
    "h.str.byte",
    "h.vec.len",
    "h.vec.ref",
    "l.add",
    "l.and",
    "l.add.ovf",
    "l.eq",
    "l.fix.word",
    "l.fadd",
    "l.fsub",
    "l.fmul",
    "l.fdiv",
    "l.fsqrt",
    "l.ffloor",
    "l.fceil",
    "l.ftrunc",
    "l.fma",
    "l.fcmp",
    "l.gt",
    "l.ge",
    "l.load",
    "l.loadx",
    "l.load.imm",
    "l.lt",
    "l.le",
    "l.mul",
    "l.mul.ovf",
    "l.ne",
    "l.neg",
    "l.not",
    "l.or",
    "l.sub",
    "l.sub.ovf",
    "l.shl",
    "l.shr",
    "l.sar",
    "l.select",
    "l.sext",
    "l.tag",
    "l.tc.load",
    "l.ult",
    "l.ule",
    "l.ugt",
    "l.uge",
    "l.val.bits",
    "l.xor",
    "l.zext"
  ]);
}

/** Exercise GVN's own branch fold, not the later jump threader, on both edges and at their merge. */
export function xaAirOptStGvnPrecomputedComplementP(): unknown {
  const lt = "h.fxcmp.lt:vi:x:0";
  const ge = "h.fxcmp.ge:vi:x:0";
  const av = xaAirOptPmapAdd(
    xaAirOptPmapAdd(xaAirOptPmapEmpty(), lt, ["lt", "b1", null]),
    ge,
    ["ge", "b1", null]
  );
  const state = cons(av, [lt, "taken", "untaken"]);
  const tests = new Map<any, any>([["lt", lt], ["ge", ge]]);
  const term = xaAirMkTerm(
    "br",
    [
      [sym("var"), "ge"],
      [sym("blk-ref"), "yes", [[sym("var"), "x"]]],
      [sym("blk-ref"), "no", [[sym("var"), "y"]]]
    ],
    null,
    null
  );
  const yes = xaAirOptGvnInEdge(state, "untaken");
  const no = xaAirOptGvnInEdge(state, "taken");
  const jyes = xaAirOptGvnTerm(term, yes, tests);
  const jno = xaAirOptGvnTerm(term, no, tests);
  return (
    al_equal(xaAirTermOp(jyes), "jump") &&
    (
      al_equal(xaAirTermArgs(jyes), [[sym("blk-ref"), "yes", [[sym("var"), "x"]]]]) &&
      (
        al_equal(xaAirTermOp(jno), "jump") &&
        (
          al_equal(xaAirTermArgs(jno), [[sym("blk-ref"), "no", [[sym("var"), "y"]]]]) &&
          al_eq(term, xaAirOptGvnTerm(term, xaAirOptPmapInter(yes, no), tests))
        )
      )
    )
  );
}

/** Verify that two successive fusions keep all three joins' edge values in SSA order. */
export function xaAirOptStFdChainP(): unknown {
  const src = ("(air-module fd_chain\n" + "  (func f ((test b1) (x i64) (y i64)) -> (i64)\n" + "    (block entry ((test b1) (x i64) (y i64)) (br test h1 c1))\n" + "    (block h1 () (jump j1 x))\n" + "    (block c1 () (jump j1 y))\n" + "    (block j1 ((a i64)) (br test h2 c2))\n" + "    (block h2 () (= (xh i64) (l.add a x)) (jump j2 xh))\n" + "    (block c2 () (= (yc i64) (l.sub a x)) (jump j2 yc))\n" + "    (block j2 ((b i64)) (br test h3 c3))\n" + "    (block h3 () (= (rh i64) (l.add a b)) (jump j3 rh))\n" + "    (block c3 () (= (rc i64) (l.sub a b)) (jump j3 rc))\n" + "    (block j3 ((r i64)) (= (s i64) (l.add a b)) (= (v i64) (l.add s r)) (ret v))))");
  const pr = xaAirParseStr(src);
  const m = (al_truthy(xaAirErrP(pr)) ? null : tail(pr));
  const fn = ((m === null) ? null : xaAirOptStFindFn(m, "f"));
  return (
    al_truthy(fn)
      ? (
        al_truthy(head(xaAirVerifyMod(m)))
          ? (() => {
            const idx = xaAirFnBlkidx(fn);
            const fd = xaAirOptLFuseDiamondsCore(xaAirFnBlocks(fn), idx, null, null);
            const p = xaAirOptPruneUnreachableCore(head(fd), idx);
            const f = xaAirOptRebuildFn(fn, nth(0n, p));
            const j = (xaAirFnBlkidx(f).get("j3") ?? null);
            return (
              al_truthy(tail(fd))
                ? (
                  (al_len(xaAirFnBlocks(f)) === 4n)
                    ? (
                      (!(j === null))
                        ? (
                          al_equal(xaAirBlkParams(al_vec_ref(xaAirFnBlocks(f), j)), [["a", "i64", null], ["b", "i64", null], ["r", "i64", null]])
                            ? head(xaAirVerifyMod(xaAirMkMod("fd_chain", null, [f], null)))
                            : null
                        )
                        : null
                    )
                    : null
                )
                : null
            );
          })()
          : null
      )
      : null
  );
}

/** Supply AIR-H cases for propagation, branch-local refinements, and join threading. */
// local
function xaAirOptStHFlowSrc(): unknown {
  return ("  (func h_facts ((a val) (b val)) -> (val)\n" + "    (attrs (effects alloc trap))\n" + "    (block entry ((a val) (b val))\n" + "      (= (s val) (h.fx.add a b))\n" + "      (= (s2 val) (h.check (kind fix) s))\n" + "      (= (c0 b1) (h.is (kind fix) s2))\n" + "      (br c0 ok dead))\n" + "    (block ok ()\n" + "      (= (p val) (h.cons s2 b))\n" + "      (= (p2 val) (h.check (kind pair) p))\n" + "      (= (np b1) (h.null? p2))\n" + "      (br np dead ok2))\n" + "    (block ok2 ()\n" + "      (= (v val) (h.vec.new s2 b))\n" + "      (= (v2 val) (h.check (kind vec) v))\n" + "      (ret v2))\n" + "    (block dead ()\n" + "      (= (z val) (h.const (i 99)))\n" + "      (ret z)))\n" + "  (func h_refine_no_hoist ((x val)) -> (val)\n" + "    (attrs (effects trap))\n" + "    (block entry ((x val))\n" + "      (= (c0 b1) (h.is (kind pair) x))\n" + "      (br c0 then_b else_b))\n" + "    (block then_b ()\n" + "      (= (xr val) (h.refine x (fact (kind pair))))\n" + "      (= (xc val) (h.check (kind pair) xr))\n" + "      (ret xc))\n" + "    (block else_b ()\n" + "      (= (xe val) (h.check (kind pair) x))\n" + "      (ret xe)))\n" + "  (func h_caret_names ((x val)) -> (val)\n" + "    (attrs (effects trap))\n" + "    (block entry ((x val))\n" + "      (= (^r b1) (h.null? x))\n" + "      (= (r val) (h.cdr x))\n" + "      (br ^r none some))\n" + "    (block none ()\n" + "      (= (e val) (h.const (i 0)))\n" + "      (ret e))\n" + "    (block some () (ret r)))\n" + "  (func h_jt_join ((x val)) -> (val)\n" + "    (attrs (effects trap))\n" + "    (block entry ((x val))\n" + "      (= (c0 b1) (h.is (kind pair) x))\n" + "      (br c0 isp notp))\n" + "    (block isp ()\n" + "      (= (hd val) (h.car x))\n" + "      (jump (join hd)))\n" + "    (block notp ()\n" + "      (= (nv val) (h.const nil))\n" + "      (jump (join nv)))\n" + "    (block join ((v val))\n" + "      (= (z b1) (h.null? v))\n" + "      (br z empty full))\n" + "    (block empty ()\n" + "      (= (e val) (h.const (i 0)))\n" + "      (ret e))\n" + "    (block full () (ret v)))\n" + "  (func h_jt_loop ((x val)) -> (val)\n" + "    (attrs (effects alloc move hp trap div))\n" + "    (block entry ((x val))\n" + "      (= (z val) (h.const (i 0)))\n" + "      (= (one val) (h.const (i 1)))\n" + "      (= (empty val) (h.const nil))\n" + "      (= (start b1) (h.eq z z))\n" + "      (= (gate b1) (h.null? x))\n" + "      (br gate skip (head start empty z)))\n" + "    (block skip () (ret z))\n" + "    (block head ((prev b1) (v val) (n val))\n" + "      (= (next b1) (h.null? v))\n" + "      (br prev body (done n)))\n" + "    (block body ()\n" + "      (= (m val) (h.add n one))\n" + "      (jump (head next z m)))\n" + "    (block done ((total val)) (ret total)))\n" + "  (func h_cc_chain ((x val)) -> (val)\n" + "    (attrs (effects trap))\n" + "    (block entry ((x val))\n" + "      (= (r val) (h.cdr x))\n" + "      (= (z b1) (h.null? r))\n" + "      (br z none some))\n" + "    (block none ()\n" + "      (= (e val) (h.const (i 0)))\n" + "      (ret e))\n" + "    (block some ()\n" + "      (= (a val) (h.car x))\n" + "      (ret a)))\n");
}

/** Supply AIR-H cases for value numbering, constant folding, and catch isolation. */
// local
function xaAirOptStHFoldSrc(): unknown {
  return ("  (func h_eq_facts ((x val) (y val)) -> (val)\n" + "    (attrs (effects alloc trap))\n" + "    (block entry ((x val) (y val))\n" + "      (= (p val) (h.cons y y))\n" + "      (= (e b1) (h.eq x p))\n" + "      (br e same diff))\n" + "    (block same ()\n" + "      (= (a val) (h.car x))\n" + "      (ret a))\n" + "    (block diff () (ret y)))\n" + "  (func h_gvn_diamond ((x val) (f b1)) -> (val val)\n" + "    (block entry ((x val) (f b1))\n" + "      (= (a val) (h.car x))\n" + "      (br f yes no))\n" + "    (block yes () (jump join))\n" + "    (block no () (jump join))\n" + "    (block join ()\n" + "      (= (b val) (h.car x))\n" + "      (ret a b)))\n" + "  (func h_gvn_false ((x val)) -> (b1)\n" + "    (block entry ((x val))\n" + "      (= (a b1) (h.is (kind pair) x))\n" + "      (br a yes no))\n" + "    (block yes () (ret a))\n" + "    (block no ()\n" + "      (= (b b1) (h.is (kind pair) x))\n" + "      (ret b)))\n" + "  (func h_cfold_wrap ((x val)) -> (val)\n" + "    (attrs (effects alloc trap))\n" + "    (block entry ((x val))\n" + "      (= (hi val) (h.const (i 1152921504606846975)))\n" + "      (= (one val) (h.const (i 1)))\n" + "      (= (w val) (h.fx.add hi one))\n" + "      (= (big val) (h.add hi one))\n" + "      (= (c0 b1) (h.fx.lt w one))\n" + "      (br c0 yes_b no_b))\n" + "    (block yes_b ()\n" + "      (= (s val) (h.fx.add w big))\n" + "      (ret s))\n" + "    (block no_b ()\n" + "      (ret big)))\n" + "  (func h_catch_keep () -> (val)\n" + "    (attrs (effects alloc move hp trap))\n" + "    (block entry ()\n" + "      (h.catch.enter (blk hnd))\n" + "      (= (c b1) (h.eq nil nil))\n" + "      (br c ok dead))\n" + "    (block ok ()\n" + "      (h.catch.exit)\n" + "      (= (r val) (h.const (i 7)))\n" + "      (ret r))\n" + "    (block dead ()\n" + "      (h.catch.exit)\n" + "      (= (d val) (h.const (i 8)))\n" + "      (ret d))\n" + "    (block hnd ((hv val)) (attrs handler)\n" + "      (ret hv)))\n" + "  (func catch_leak ((x val)) -> (val)\n" + "    (attrs (effects alloc move hp trap))\n" + "    (block entry ((x val))\n" + "      (h.catch.enter (blk hnd))\n" + "      (= (r val) (call may_throw))\n" + "      (= (xf val) (h.check (kind fix) x))\n" + "      (h.catch.exit)\n" + "      (ret xf))\n" + "    (block hnd ((hv val)) (attrs handler)\n" + "      (= (x2 val) (h.check (kind fix) x))\n" + "      (ret x2)))\n" + "  (func vec_subkind ((s val)) -> (b1)\n" + "    (attrs (effects trap))\n" + "    (block entry ((s val))\n" + "      (= (v val) (h.check (kind vec) s))\n" + "      (= (is_rf b1) (h.is (kind raw-f64-struct) v))\n" + "      (ret is_rf)))\n" + "  (func h_eq_t_sym () -> (b1 b1)\n" + "    (block entry ()\n" + "      (= (ct val) (h.const t))\n" + "      (= (cst val) (h.const (sym t)))\n" + "      (= (e1 b1) (h.eq ct cst))\n" + "      (= (cfoo_u val) (h.const (sym FOO)))\n" + "      (= (cfoo_l val) (h.const (sym foo)))\n" + "      (= (e2 b1) (h.eq cfoo_u cfoo_l))\n" + "      (ret e1 e2)))\n");
}

/** Supply AIR-H caller and callee cases for inlining and runtime return facts. */
// local
function xaAirOptStHInlineSrc(): unknown {
  return ("  (func h_inl_leaf ((x val)) -> (val)\n" + "    (attrs (effects alloc trap))\n" + "    (block entry ((x val))\n" + "      (= (c1 val) (h.const (i 1)))\n" + "      (= (r val) (h.fx.add x c1))\n" + "      (ret r)))\n" + "  (func h_inl_ret_nil ((x val)) -> (val)\n" + "    (block entry ((x val))\n" + "      (ret nil)))\n" + "  (func h_inl_noinline ((x val)) -> (val)\n" + "    (attrs noinline)\n" + "    (block entry ((x val))\n" + "      (ret x)))\n" + "  (func h_inl_cap_io ((x val)) -> (val)\n" + "    (attrs (caps io))\n" + "    (block entry ((x val))\n" + "      (ret x)))\n" + "  (func h_inl_2blk ((x val)) -> (val)\n" + "    (block entry ((x val))\n" + "      (jump (done x)))\n" + "    (block done ((y val))\n" + "      (ret y)))\n" + "  (func h_inl_diamond ((x val)) -> (val)\n" + "    (block entry ((x val))\n" + "      (= (c b1) (h.null? x))\n" + "      (br c tb fb))\n" + "    (block tb ()\n" + "      (= (t0 val) (h.const (i 10)))\n" + "      (jump (join t0)))\n" + "    (block fb ()\n" + "      (= (f0 val) (h.const (i 20)))\n" + "      (jump (join f0)))\n" + "    (block join ((res val))\n" + "      (ret res)))\n" + "  (func h_inl_loop ((x val)) -> (val)\n" + "    (block entry ((x val))\n" + "      (jump (hdr x)))\n" + "    (block hdr ((v val))\n" + "      (= (c b1) (h.null? v))\n" + "      (br c done hdr_loop))\n" + "    (block hdr_loop ()\n" + "      (jump (hdr v)))\n" + "    (block done ()\n" + "      (ret x)))\n" + "  (func h_inl_mv ((x val)) -> (val val)\n" + "    (block entry ((x val))\n" + "      (jump (done x)))\n" + "    (block done ((y val))\n" + "      (ret y x)))\n" + "  (func h_inl_caller ((a val) (b val)) -> (val val)\n" + "    (attrs (effects read write alloc move hp trap) (caps))\n" + "    (block entry ((a val) (b val))\n" + "      (= (r1 val) (call (sym h_inl_leaf) a))\n" + "      (= (r2 val) (call (sym h_inl_ret_nil) nil))\n" + "      (= (r3 val) (call (sym h_inl_noinline) r1))\n" + "      (= (r4 val) (call (sym h_inl_2blk) r2))\n" + "      (= (r5 val) (call (sym h_inl_diamond) r4))\n" + "      (= (r6 val) (h.cons r3 r5))\n" + "      (ret r6 r1)))\n" + "  (func h_inl_rej_multi ((x val)) -> (val val)\n" + "    (attrs (effects read write alloc move hp trap div))\n" + "    (block entry ((x val))\n" + "      (= (a val) (call (sym h_inl_loop) x))\n" + "      (= ((b val) (c val)) (call (sym h_inl_mv) a))\n" + "      (ret b c)))\n" + "  (func h_fxshr_add_fix ((x val)) -> (val val)\n" + "    (attrs (effects trap))\n" + "    (block entry ((x val))\n" + "      (= (xf val) (h.check (kind fix) x))\n" + "      (= (k1 val) (h.const (i 1)))\n" + "      (= (sh val) (h.fx.shr xf k1))\n" + "      (= (c1 val) (h.const (i 10)))\n" + "      (= (c5 val) (h.const (i 5)))\n" + "      (= (s1 val) (h.add sh c1))\n" + "      (= (s2 val) (h.sub c5 sh))\n" + "      (= (c2 val) (h.check (kind fix) s1))\n" + "      (= (c3 val) (h.check (kind fix) s2))\n" + "      (ret c2 c3)))\n" + "  (func h_inl_self ((n val)) -> (val)\n" + "    (attrs (effects read write alloc move hp trap div))\n" + "    (block entry ((n val))\n" + "      (= (r val) (call (sym h_inl_self) n))\n" + "      (ret r)))\n" + "  (func h_inl_cap_ok ((a val)) -> (val)\n" + "    (attrs (effects trap) (caps io))\n" + "    (block entry ((a val))\n" + "      (= (r val) (call (sym h_inl_cap_io) a))\n" + "      (ret r)))\n" + "  (func h_rt_facts ((a val) (b val)) -> (val val val val val)\n" + "    (attrs (effects read write alloc move hp trap div sync))\n" + "    (block entry ((a val) (b val))\n" + "      (= (f val) (call.rt (sym rt_b_f64_add) a b))\n" + "      (= (fc val) (h.check (kind f64) f))\n" + "      (= (s val) (call.rt (sym rt_b_f64_to_str) fc))\n" + "      (= (sc val) (h.check (kind string) s))\n" + "      (= (n val) (call.rt (sym rt_b_string_length) sc))\n" + "      (= (nc val) (h.check (kind fix) n))\n" + "      (= (m val) (call.rt (sym rt_b_make_map)))\n" + "      (= (mc val) (h.check (kind map) m))\n" + "      (= (y val) (call.rt (sym rt_b_sym) sc))\n" + "      (= (yc val) (h.check (kind symbol) y))\n" + "      (ret fc sc nc mc yc)))\n" + "  (func h_tc_cold ((n val)) -> (val)\n" + "    (block entry ((n val))\n" + "      (= (c val) (h.const (i 9)))\n" + "      (ret c)))\n" + "  (func h_tc_fast ((n val)) -> (val)\n" + "    (block entry ((n val))\n" + "      (= (c b1) (h.null? n))\n" + "      (br c cold fast))\n" + "    (block fast ()\n" + "      (= (r val) (h.const (i 7)))\n" + "      (ret r))\n" + "    (block cold ()\n" + "      (tailcall (sym h_tc_cold) n)))\n" + "  (func h_tc_caller ((n val)) -> (val)\n" + "    (attrs (effects read write alloc move hp trap div))\n" + "    (block entry ((n val))\n" + "      (= (r val) (call (sym h_tc_fast) n))\n" + "      (ret r)))\n" + "  (func h_tc_self ((n val)) -> (val)\n" + "    (attrs (effects div trap))\n" + "    (block entry ((n val))\n" + "      (= (c b1) (h.null? n))\n" + "      (br c done rec))\n" + "    (block rec ()\n" + "      (tailcall (sym h_tc_self) n))\n" + "    (block done ()\n" + "      (ret n)))\n" + "  (func h_tc_self_caller ((n val)) -> (val)\n" + "    (attrs (effects read write alloc move hp trap div))\n" + "    (block entry ((n val))\n" + "      (= (r val) (call (sym h_tc_self) n))\n" + "      (ret r)))");
}

/** Assemble the shared AIR-H fixture as one module for optimization and verification. */
// local
function xaAirOptStHSrc(): unknown {
  return ("(air-module opt_h_test\n" + xaAirOptStHFlowSrc() + xaAirOptStHFoldSrc() + xaAirOptStHInlineSrc() + ")\n");
}

/** Supply AIR-L cases for allocation coalescing and integer strength reduction. */
// local
function xaAirOptStLStrengthSrc(): unknown {
  return ("  (func l_sr_tag0 ((x i64) (fv val fix)) -> (val val i64)\n" + "    (attrs (effects trap))\n" + "    (block entry ((x i64) (fv val fix))\n" + "      (= (w0 i64) (l.val.bits fv))\n" + "      (= (w1 i64) (l.mul x (i 8)))\n" + "      (= (w2 i64) (l.add w0 w1))\n" + "      (= (w3 i64) (l.add w2 (i 0)))\n" + "      (= (fx0 val) (l.fix.word w3))\n" + "      (= (rt1 i64) (l.val.bits fx0))\n" + "      (= (rt2 val) (l.fix.word w0))\n" + "      (= (dead i64) (l.add (i 10) (i 20)))\n" + "      (= (cmp b1) (l.lt (i 3) (i 5)))\n" + "      (br cmp pt deadb))\n" + "    (block pt ()\n" + "      (jump (done fx0 rt2 rt1)))\n" + "    (block deadb ()\n" + "      (= (z i64) (l.sdiv x (i 0)))\n" + "      (ret fv fv x))\n" + "    (block done ((r0 val) (r1 val) (r2 i64))\n" + "      (ret r0 r1 r2)))\n" + "  (func l_coalesce_ok ((a val) (b val) (c val)) -> (val)\n" + "    (attrs (effects alloc move hp))\n" + "    (block entry ((a val) (b val) (c val))\n" + "      (= (p1 ptr) (l.alloc (i 24) (i 6152)))\n" + "      (l.store (type val) p1 (i 8) a)\n" + "      (l.store (type val) p1 (i 16) b)\n" + "      (= (v1 val) (l.tag p1 (i 1)))\n" + "      (= (p2 ptr) (l.alloc (i 24) (i 6152)))\n" + "      (l.store (type val) p2 (i 8) v1)\n" + "      (l.store (type val) p2 (i 16) c)\n" + "      (= (v2 val) (l.tag p2 (i 1)))\n" + "      (ret v2)))\n" + "  (func l_coalesce_barrier ((a val) (b val) (d i64) (d2 i64)) -> (val)\n" + "    (attrs (effects alloc move hp trap))\n" + "    (block entry ((a val) (b val) (d i64) (d2 i64))\n" + "      (= (p1 ptr) (l.alloc (i 24) (i 6152)))\n" + "      (l.store (type val) p1 (i 8) a)\n" + "      (l.store (type val) p1 (i 16) b)\n" + "      (= (v1 val) (l.tag p1 (i 1)))\n" + "      (= (q i64) (l.sdiv d d2))\n" + "      (= (p2 ptr) (l.alloc (i 24) (i 6152)))\n" + "      (l.store (type val) p2 (i 8) v1)\n" + "      (l.store (type val) p2 (i 16) b)\n" + "      (= (v2 val) (l.tag p2 (i 1)))\n" + "      (ret v2)))\n" + "  (func l_valbits_const ((x i64)) -> (i64)\n" + "    (block entry ((x i64))\n" + "      (= (c8 val) (h.const (i 8)))\n" + "      (= (w8 i64) (l.val.bits c8))\n" + "      (= (m i64) (l.mul x w8))\n" + "      (= (c0 val) (h.const (i 0)))\n" + "      (= (w0 i64) (l.val.bits c0))\n" + "      (= (r i64) (l.add m w0))\n" + "      (= (cn val) (h.const nil))\n" + "      (= (wn i64) (l.val.bits cn))\n" + "      (= (rn b1) (l.eq wn (i 7)))\n" + "      (br rn then_b else_b))\n" + "    (block then_b ()\n" + "      (ret r))\n" + "    (block else_b ()\n" + "      (ret x)))\n" + "  (func l_udivrem_sr ((x i64) (y i32)) -> (i64 i64 i64 i64 i64 i32)\n" + "    (attrs (effects trap))\n" + "    (block entry ((x i64) (y i32))\n" + "      (= (q8 i64) (l.udiv x (i 8)))\n" + "      (= (r8 i64) (l.urem x (i 8)))\n" + "      (= (q3 i64) (l.udiv x (i 3)))\n" + "      (= (r7 i64) (l.urem x (i 7)))\n" + "      (= (q0 i64) (l.udiv x (i 0)))\n" + "      (= (q32 i32) (l.udiv y (i 3)))\n" + "      (ret q8 r8 q3 r7 q0 q32)))\n");
}

/** Supply AIR-L cases for select/branch folding, tag extraction, and f64 forwarding. */
// local
function xaAirOptStLSelectBoxSrc(): unknown {
  return ("  (func l_cbr_select ((a f64) (b f64) (flag b1)) -> (i64)\n" + "    (block entry ((a f64) (b f64) (flag b1))\n" + "      (br flag fast slow))\n" + "    (block fast ()\n" + "      (= (c b1) (l.fcmp (sym ogt) a b))\n" + "      (= (vt val) (h.const t))\n" + "      (= (vn val) (h.const nil))\n" + "      (= (s val) (l.select c vt vn))\n" + "      (jump (join s)))\n" + "    (block slow ()\n" + "      (= (k b1) (l.fcmp (sym olt) a b))\n" + "      (= (vt2 val) (h.const t))\n" + "      (= (vn2 val) (h.const nil))\n" + "      (= (sv val) (l.select k vt2 vn2))\n" + "      (jump (join sv)))\n" + "    (block join ((r0 val))\n" + "      (= (bits i64) (l.val.bits r0))\n" + "      (= (is_nil b1) (l.eq bits (i 7)))\n" + "      (br is_nil f_blk t_blk))\n" + "    (block t_blk ()\n" + "      (ret (i 1)))\n" + "    (block f_blk ()\n" + "      (ret (i 0))))\n" + "  (func l_cbr_keep_multi ((a f64) (b f64)) -> (val)\n" + "    (block entry ((a f64) (b f64))\n" + "      (= (c b1) (l.fcmp (sym ogt) a b))\n" + "      (= (vt val) (h.const t))\n" + "      (= (vn val) (h.const nil))\n" + "      (= (s val) (l.select c vt vn))\n" + "      (jump (join s)))\n" + "    (block join ((r0 val))\n" + "      (= (bits i64) (l.val.bits r0))\n" + "      (= (is_nil b1) (l.eq bits (i 7)))\n" + "      (br is_nil f_blk t_blk))\n" + "    (block t_blk ()\n" + "      (ret r0))\n" + "    (block f_blk ()\n" + "      (ret r0)))\n" + "  (func l_tag_valbits_and7 () -> (i64)\n" + "    (attrs (effects alloc move hp))\n" + "    (block entry ()\n" + "      (= (p ptr) (l.alloc (i 16) (i 4312)))\n" + "      (= (v val) (l.tag p (i 5)))\n" + "      (= (b i64) (l.val.bits v))\n" + "      (= (tg i64) (l.and b (i 7)))\n" + "      (= (c b1) (l.eq tg (i 5)))\n" + "      (br c ok bad))\n" + "    (block ok ()\n" + "      (ret tg))\n" + "    (block bad ()\n" + "      (ret (i 0))))\n" + "  (func l_f64_box_fwd ((x f64)) -> (f64)\n" + "    (attrs (effects read write alloc move hp))\n" + "    (block entry ((x f64))\n" + "      (= (p ptr) (l.alloc (i 16) (i 4312)))\n" + "      (l.store (type f64) p (i 8) x)\n" + "      (= (v val) (l.tag p (i 5)))\n" + "      (= (y f64) (l.load (type f64) v (i 3)))\n" + "      (= (z f64) (l.fadd y x))\n" + "      (ret z)))\n" + "  (func l_f64_box_barrier ((x f64) (k i64)) -> (f64 val)\n" + "    (attrs (effects read write alloc move hp))\n" + "    (block entry ((x f64) (k i64))\n" + "      (= (p ptr) (l.alloc (i 16) (i 4312)))\n" + "      (l.store (type f64) p (i 8) x)\n" + "      (= (v val) (l.tag p (i 5)))\n" + "      (= (p2 ptr) (l.alloc (i 16) (i 4312)))\n" + "      (l.store (type i64) p2 (i 8) k)\n" + "      (= (v2 val) (l.tag p2 (i 5)))\n" + "      (= (y f64) (l.load (type f64) v (i 3)))\n" + "      (ret y v2)))\n");
}

/** Supply AIR-L cases for arithmetic rewrites, guarded reuse, and load barriers. */
// local
function xaAirOptStLArithGvnSrc(): unknown {
  return ("  (func l_sar_shl_61 ((b8 i8) (u i64)) -> (i64 i64)\n" + "    (block entry ((b8 i8) (u i64))\n" + "      (= (z i64) (l.zext (type i64) b8))\n" + "      (= (s1 i64) (l.shl z (i 3)))\n" + "      (= (r1 i64) (l.sar s1 (i 3)))\n" + "      (= (s2 i64) (l.shl u (i 3)))\n" + "      (= (r2 i64) (l.sar s2 (i 3)))\n" + "      (ret r1 r2)))\n" + "  (func l_masked_shifts ((x i64) (n i64) (w i32)) -> (i64 i32 i64)\n" + "    (block entry ((x i64) (n i64) (w i32))\n" + "      (= (m i64) (l.and (i 63) n))\n" + "      (jump (shift)))\n" + "    (block shift ()\n" + "      (= (a i64) (l.shr x m))\n" + "      (= (b i32) (l.sar w m))\n" + "      (ret a b m)))\n" + "  (func l_sdivrem_sr ((x i64) (fv val fix)) -> (i64 i64 i64 i64 i64 i64)\n" + "    (attrs (effects trap))\n" + "    (block entry ((x i64) (fv val fix))\n" + "      (= (q2 i64) (l.sdiv x (i 2)))\n" + "      (= (r4 i64) (l.srem x (i 4)))\n" + "      (= (q3 i64) (l.sdiv x (i 3)))\n" + "      (= (r7 i64) (l.srem x (i 7)))\n" + "      (= (q1b i64) (l.sdiv x (i 1000000007)))\n" + "      (= (wb i64) (l.val.bits fv))\n" + "      (= (tg0 i64) (l.and wb (i 7)))\n" + "      (ret q2 r4 q3 r7 q1b tg0)))\n" + "  (func l_add_sub_reassoc ((x i64)) -> (i64 i64 i64 i64)\n" + "    (block entry ((x i64))\n" + "      (= (a1 i64) (l.add x (i 8)))\n" + "      (= (a2 i64) (l.add a1 (i 16)))\n" + "      (= (b1 i64) (l.add x (i 10)))\n" + "      (= (b2 i64) (l.sub b1 (i 10)))\n" + "      (= (c1 i64) (l.add x (i 5)))\n" + "      (= (c2 i64) (l.sub c1 (i 12)))\n" + "      (= (d1 i64) (l.add x (i 2000000000)))\n" + "      (= (d2 i64) (l.add d1 (i 2000000000)))\n" + "      (ret a2 b2 c2 d2)))\n" + "  (func l_gvn_guard ((x i64) (n i64)) -> (i64)\n" + "    (block entry ((x i64) (n i64))\n" + "      (= (a b1) (l.ult x n))\n" + "      (br a yes no))\n" + "    (block yes ()\n" + "      (= (yt b1) (l.ult x n))\n" + "      (br yt (out (i 1)) wrong))\n" + "    (block no ()\n" + "      (= (nt b1) (l.ult x n))\n" + "      (br nt wrong (out (i 2))))\n" + "    (block wrong () (ret (i 3)))\n" + "    (block out ((v i64)) (ret v)))\n" + "  (func l_gvn_valload ((v val)) -> (i64 i64)\n" + "    (block entry ((v val))\n" + "      (= (a i64) (l.load (type i64) v (i -5)))\n" + "      (= (b i64) (l.load (type i64) v (i -5)))\n" + "      (ret a b)))\n" + "  (func l_jt_noparam ((x i64) (z i64)) -> (i64)\n" + "    (block entry ((x i64) (z i64))\n" + "      (= (c b1) (l.eq x (i 7)))\n" + "      (br c pa j))\n" + "    (block pa ()\n" + "      (= (y i64) (l.add x (i 1)))\n" + "      (= (e b1) (l.eq z (i 9)))\n" + "      (br e out j))\n" + "    (block out () (ret y))\n" + "    (block j ()\n" + "      (= (d b1) (l.eq x (i 7)))\n" + "      (br d yes no))\n" + "    (block yes () (ret (i 1)))\n" + "    (block no () (ret (i 2))))\n" + "  (func l_gvn_store ((p ptr)) -> (i64 i64)\n" + "    (block entry ((p ptr))\n" + "      (= (a i64) (l.load (type i64) p (i 0)))\n" + "      (l.store (type i64) p (i 0) (i 42))\n" + "      (= (b i64) (l.load (type i64) p (i 0)))\n" + "      (ret a b)))\n" + "  (func l_gvn_safepoint ((v val) (flag b1)) -> (i64 i64)\n" + "    (block entry ((v val) (flag b1))\n" + "      (= (a i64) (l.val.bits v))\n" + "      (br flag call_arm join))\n" + "    (block call_arm ()\n" + "      (= (w val) (call.rt (sym rt_b_cons) v v))\n" + "      (jump join))\n" + "    (block join ()\n" + "      (= (b i64) (l.val.bits v))\n" + "      (ret a b)))\n" + "  (func l_gvn_immutable ((v val (immutable))) -> (i64 i64)\n" + "    (block entry ((v val (immutable)))\n" + "      (= (a i64) (l.load.imm (type i64) v (i 0)))\n" + "      (= (b i64) (l.load.imm (type i64) v (i 0)))\n" + "      (ret a b)))\n");
}

/** Supply AIR-L cases for CFG cleanup and metadata preservation across block rewrites. */
// local
function xaAirOptStLCfgSrc(): unknown {
  return ("  (func l_zext_cmp ((f b1)) -> (b1)\n" + "    (block entry ((f b1))\n" + "      (= (w i64) (l.zext (type i64) f))\n" + "      (= (p b1) (l.eq (i 1) w))\n" + "      (ret p)))\n" + "  (func l_tag_cse_spred ((v val) (flag b1)) -> (i64 i64)\n" + "    (block entry ((v val) (flag b1))\n" + "      (= (b0 i64) (l.val.bits v))\n" + "      (= (t0 i64) (l.and b0 (i 7)))\n" + "      (br flag single_p other_p))\n" + "    (block single_p ()\n" + "      (= (b1 i64) (l.val.bits v))\n" + "      (= (t1 i64) (l.and b1 (i 7)))\n" + "      (jump (join t1)))\n" + "    (block other_p ()\n" + "      (jump (join t0)))\n" + "    (block join ((jv i64))\n" + "      (= (b2 i64) (l.val.bits v))\n" + "      (ret jv b2)))\n" + "  (func l_inv_bparam ((x val) (n i64)) -> (val i64)\n" + "    (block entry ((x val) (n i64))\n" + "      (jump (hdr x n)))\n" + "    (block hdr ((px val) (pn i64)) (attrs loop-header)\n" + "      (= (c b1) (l.gt pn (i 0)))\n" + "      (br c body done))\n" + "    (block body ()\n" + "      (= (n1 i64) (l.sub pn (i 1)))\n" + "      (jump (hdr px n1)))\n" + "    (block done ()\n" + "      (ret px pn)))\n" + "  (func l_merge_chain ((x i64)) -> (i64)\n" + "    (block entry ((x i64))\n" + "      (= (a i64) (l.add x (i 1)))\n" + "      (jump (b1 a)))\n" + "    (block b1 ((p1 i64))\n" + "      (= (b i64) (l.add p1 (i 2)))\n" + "      (jump (b2 b)))\n" + "    (block b2 ((p2 i64))\n" + "      (ret p2)))\n" + "  (func l_merge_cold_split ((x i64) (f b1)) -> (i64)\n" + "    (block entry ((x i64) (f b1))\n" + "      (br f hot_b cold_pre))\n" + "    (block hot_b ()\n" + "      (jump cold_dst))\n" + "    (block cold_pre ()\n" + "      (ret x))\n" + "    (block cold_dst () (attrs cold)\n" + "      (ret (i 0))))\n" + "  (func l_sc_imm_keep ((x val (immutable)) (v val)) -> (val)\n" + "    (attrs (effects write) (caps))\n" + "    (block entry ((x val (immutable)) (v val))\n" + "      (jump (b1 x)))\n" + "    (block b1 ((p val))\n" + "      (l.store.wb p (i 8) v)\n" + "      (ret p)))\n" + "  (func l_sc_const_keep ((v val)) -> (val)\n" + "    (attrs (effects write) (caps))\n" + "    (block entry ((v val))\n" + "      (= (c val) (h.const (i 0)))\n" + "      (jump (b1 c)))\n" + "    (block b1 ((p val))\n" + "      (l.store.wb p (i 8) v)\n" + "      (ret p)))\n" + "  (func l_sc_hrefine_keep ((x val)) -> (val i64)\n" + "    (attrs (effects) (caps))\n" + "    (block entry ((x val))\n" + "      (= (k i64) (l.val.bits x))\n" + "      (jump b1))\n" + "    (block b1 ()\n" + "      (= (rx val) (h.refine x (fact fix)))\n" + "      (ret rx k)))\n" + "  (func l_sc_hcase_keep ((x val) (a i64) (b i64)) -> (i64)\n" + "    (attrs (effects trap) (caps))\n" + "    (block entry ((x val) (a i64) (b i64))\n" + "      (h.case x (((i 1) (t1 b))) (default (t1 b)))\n" + "      (jump (t1 a)))\n" + "    (block t1 ((p i64))\n" + "      (ret p)))\n" + "  (func l_sc_lenof_rename ((x val) (base ptr)) -> (i64)\n" + "    (attrs (effects read) (caps))\n" + "    (block entry ((x val) (base ptr))\n" + "      (jump (b1 x)))\n" + "    (block b1 ((p val))\n" + "      (= (n i64) (l.load (type i64) base (i 0)) (facts (len-of p)))\n" + "      (ret n)))\n" + "  (func l_sc_atomic_tag ((x val)) -> (i64)\n" + "    (attrs (effects read sync) (caps))\n" + "    (block entry ((x val))\n" + "      (jump (b1 x)))\n" + "    (block b1 ((p val (tag 1)))\n" + "      (= (v i64) (l.load.acq (type i64) p (i 7)))\n" + "      (ret v)))\n" + "  (func l_sc_atomic_kind ((x val)) -> (i64)\n" + "    (attrs (effects read sync) (caps))\n" + "    (block entry ((x val))\n" + "      (jump (b1 x)))\n" + "    (block b1 ((p val (kind pair)))\n" + "      (= (v i64) (l.load.acq (type i64) p (i 7)))\n" + "      (ret v)))");
}

/** Assemble the shared AIR-L fixture as one module for optimization and verification. */
// local
function xaAirOptStLSrc(): unknown {
  return ("(air-module opt_l_test\n" + xaAirOptStLStrengthSrc() + xaAirOptStLSelectBoxSrc() + xaAirOptStLArithGvnSrc() + xaAirOptStLCfgSrc() + ")\n");
}

/** Optimize the capability-rejected caller for the inlining check, or return nil on error. */
// local
function xaAirOptStCapRejFn(): unknown {
  const capSrc = ("(air-module cap_rej_test\n" + "  (func cap_callee ((x val)) -> (val)\n" + "    (attrs (caps io))\n" + "    (block entry ((x val))\n" + "      (ret x)))\n" + "  (func cap_caller ((a val)) -> (val)\n" + "    (attrs (effects trap) (caps))\n" + "    (block entry ((a val))\n" + "      (= (r val) (call (sym cap_callee) a))\n" + "      (ret r))))\n");
  const capP = xaAirParseStr(capSrc);
  const capO = (al_truthy(xaAirErrP(capP)) ? capP : xaAirOptHMod(tail(capP)));
  const fnCapRej = (al_truthy(xaAirErrP(capO)) ? null : xaAirOptStFindFn(tail(capO), "cap_caller"));
  return fnCapRej;
}

/** Capture the verifier result and optimized caller for the unprivileged effect check. */
// local
function xaAirOptStUnprivEffResults(): unknown {
  const effSrc = ("(air-module unpriv_eff_test\n" + "  (func f ((a val) (b val)) -> (val)\n" + "    (attrs (effects read write alloc move hp trap div) (caps))\n" + "    (block entry ((a val) (b val))\n" + "      (= (p val) (call.rt (sym rt_b_cons) a b) (eff read))\n" + "      (ret p))))\n");
  const effP = xaAirParseStr(effSrc);
  const effO = (al_truthy(xaAirErrP(effP)) ? effP : xaAirOptLMod(tail(effP)));
  const effV = (al_truthy(xaAirErrP(effO)) ? [null, null] : xaAirVerifyMod(tail(effO)));
  const fnEffUnpriv = (al_truthy(xaAirErrP(effO)) ? null : xaAirOptStFindFn(tail(effO), "f"));
  return cons(effV, fnEffUnpriv);
}

/** Check optimizer primitives and AIR-H facts, folding, and catch isolation in suite order. */
// local
function xaAirOptStHChecks(hver: unknown, fnHf: unknown, fxInst: unknown, consInst: unknown, vecInst: unknown, fnHn: unknown, fnHc: unknown, fnHk: unknown, fnCl: unknown, clHndChkKept: unknown, fnVs: unknown, refinedFlist: unknown, fnEq: unknown, eqInsts: unknown): unknown {
  return [
    xaAirOptStCheck(xaAirOptStDceVectorP(), "dce-vector-reuse"),
    xaAirOptStCheck(xaAirOptStOpShortcutsP(), "op-shortcuts-match-metadata"),
    xaAirOptStCheck(xaAirOptStGvnPrecomputedComplementP(), "h-gvn-precomputed-complement"),
    xaAirOptStCheck(xaAirOptStFdChainP(), "l-fuse-diamond-chain"),
    xaAirOptStCheck(al_bool((!(head(hver) === null))), "h-verify"),
    xaAirOptStCheck((al_bool((!(fnHf === null))) && al_bool((xaAirOptStCountOp(fnHf, "h.check") === 0n))), "h-check-elided"),
    xaAirOptStCheck((al_bool((!(fnHf === null))) && al_bool((al_len(xaAirFnBlocks(fnHf)) === 3n))), "h-dead-blk-pruned"),
    xaAirOptStCheck(((!(fxInst === null)) ? xaAirVHasFactP(xaAirInstFacts(fxInst), "fix") : null), "h-fact-fix"),
    xaAirOptStCheck(((!(consInst === null)) ? xaAirOptListHasEqP(xaAirInstFacts(consInst), ["kind", "pair"]) : null), "h-fact-pair"),
    xaAirOptStCheck(((!(vecInst === null)) ? xaAirOptListHasEqP(xaAirInstFacts(vecInst), ["kind", "vec"]) : null), "h-fact-vec"),
    xaAirOptStCheck((al_bool((!(fnHn === null))) && al_bool((xaAirOptStCountOp(fnHn, "h.check") === 1n))), "h-no-hoist-refine"),
    xaAirOptStCheck(((!(fnHc === null)) ? xaAirOptStHasConstIP(fnHc, -1152921504606846976n) : null), "h-fx-wrap-fold"),
    xaAirOptStCheck((al_bool((!(fnHc === null))) && al_bool((xaAirOptStCountOp(fnHc, "h.add") === 1n))), "h-bigint-kept"),
    xaAirOptStCheck((al_bool((!(fnHc === null))) && al_bool((al_len(xaAirFnBlocks(fnHc)) === 2n))), "h-br-folded"),
    xaAirOptStCheck((al_bool((!(fnHk === null))) && al_bool((al_len(xaAirFnBlocks(fnHk)) === 3n))), "h-catch-kept"),
    xaAirOptStCheck((
      (!(fnCl === null))
        ? (al_truthy(clHndChkKept) ? al_bool((xaAirOptStCountOp(fnCl, "h.check") === 2n)) : null)
        : null
    ), "h-catch-no-leak"),
    xaAirOptStCheck((
      (!(fnVs === null))
        ? (
          (xaAirOptStCountOp(fnVs, "h.is") === 1n)
            ? (
              (xaAirOptHFactsDisjointP([["kind", "vec"]], "raw-f64-struct") === null)
                ? (
                  al_truthy(xaAirOptHFactsSatisfyP([["kind", "raw-f64-struct"]], "vec"))
                    ? (
                      al_truthy(xaAirOptHFactsSatisfyP(refinedFlist, "raw-f64-struct"))
                        ? xaAirOptHFactsDisjointP(refinedFlist, "raw-i64-struct")
                        : null
                    )
                    : null
                )
                : null
            )
            : null
        )
        : null
    ), "h-vec-subkind-sym"),
    xaAirOptStCheck((
      (!(fnEq === null))
        ? (
          (!(eqInsts === null))
            ? (
              (xaAirOptStCountOp(fnEq, "h.eq") === 2n)
                ? xaAirOptStAllHeqTrueP(eqInsts, 0n, al_len(eqInsts))
                : null
            )
            : null
        )
        : null
    ), "h-eq-t-sym-fold")
  ];
}

/** Check AIR-L strength reduction, allocation batching, and select rewrites in suite order. */
// local
function xaAirOptStLStrengthChecks(lver: unknown, fnLs: unknown, fnLc: unknown, fnLb: unknown, fnLvc: unknown, shlLvc: unknown, fnLms: unknown, fnSum2: unknown, fnLud: unknown, fnCbr: unknown, fnCbk: unknown): unknown {
  return [
    xaAirOptStCheck(al_bool((!(head(lver) === null))), "l-verify"),
    xaAirOptStCheck((al_bool((!(fnLs === null))) && al_bool((xaAirOptStCountOp(fnLs, "l.mul") === 0n))), "l-sr-mul-to-shl"),
    xaAirOptStCheck((al_bool((!(fnLs === null))) && al_bool((xaAirOptStCountOp(fnLs, "l.shl") === 1n))), "l-sr-shl-emitted"),
    xaAirOptStCheck((
      al_bool((!(fnLs === null))) &&
      al_bool((xaAirOptStCountAttr(fnLs, "l.fix.word", "tag0", true) === 1n))
    ), "l-tag0-fixword"),
    xaAirOptStCheck((al_bool((!(fnLs === null))) && al_bool((xaAirOptStCountOp(fnLs, "l.val.bits") === 1n))), "l-roundtrip-valbits"),
    xaAirOptStCheck((al_bool((!(fnLs === null))) && al_bool((xaAirOptStCountOp(fnLs, "l.fix.word") === 1n))), "l-roundtrip-fixword"),
    xaAirOptStCheck((al_bool((!(fnLs === null))) && al_bool((al_len(xaAirFnBlocks(fnLs)) === 1n))), "l-jump-thread-prune"),
    xaAirOptStCheck((al_bool((!(fnLs === null))) && al_bool(((xaAirFnEffects(fnLs) & 32n) === 0n))), "l-fix-effects"),
    xaAirOptStCheck((
      al_bool((!(fnLc === null))) &&
      al_bool((xaAirOptStCountAttr(fnLc, "l.alloc", "alloc-batch-total", 48n) === 1n))
    ), "l-coalesce-leader"),
    xaAirOptStCheck((
      al_bool((!(fnLc === null))) &&
      al_bool((xaAirOptStCountAttr(fnLc, "l.alloc", "alloc-batch-member", true) === 1n))
    ), "l-coalesce-member"),
    xaAirOptStCheck((
      al_bool((!(fnLb === null))) &&
      al_bool((xaAirOptStCountAttr(fnLb, "l.alloc", "alloc-batch-member", true) === 0n))
    ), "l-coalesce-barrier"),
    xaAirOptStCheck((
      al_bool((!(fnLvc === null))) &&
      (
        al_bool((xaAirOptStCountOp(fnLvc, "l.val.bits") === 0n)) &&
        (
          al_bool((xaAirOptStCountOp(fnLvc, "l.mul") === 0n)) &&
          al_bool((xaAirOptStCountOp(fnLvc, "l.add") === 0n))
        )
      )
    ), "l-valbits-const-fold"),
    xaAirOptStCheck((al_bool((!(shlLvc === null))) && al_equal(nth(1n, xaAirInstArgs(shlLvc)), [sym("imm-i"), 6n])), "l-valbits-const-shl6"),
    xaAirOptStCheck((
      al_bool((!(fnLms === null))) &&
      (
        al_bool((xaAirOptStCountOp(fnLms, "l.and") === 1n)) &&
        (
          al_equal(nth(1n, xaAirInstArgs(xaAirOptStFindInst(fnLms, "l.shr"))), [sym("var"), "n"]) &&
          al_equal(nth(1n, xaAirInstArgs(xaAirOptStFindInst(fnLms, "l.sar"))), [sym("var"), "n"])
        )
      )
    ), "l-bypass-mod64-shift-count-only"),
    xaAirOptStCheck((al_bool((!(fnLvc === null))) && al_bool((al_len(xaAirFnBlocks(fnLvc)) === 1n))), "l-valbits-nil-prune"),
    xaAirOptStCheck((
      al_bool((!(fnSum2 === null))) &&
      (
        al_bool((xaAirOptStCountOp(fnSum2, "l.val.bits") === 1n)) &&
        al_bool((xaAirOptStCountOp(fnSum2, "l.add.ovf") === 0n))
      )
    ), "e2e-sum2-const-valbits"),
    xaAirOptStCheck((
      al_bool((!(fnLud === null))) &&
      (
        al_bool((xaAirOptStCountOp(fnLud, "l.udiv") === 2n)) &&
        (
          al_bool((xaAirOptStCountOp(fnLud, "l.urem") === 0n)) &&
          (
            al_bool((xaAirOptStCountOp(fnLud, "l.umulh") === 2n)) &&
            al_bool((xaAirOptStCountOp(fnLud, "l.and") === 1n))
          )
        )
      )
    ), "l-udivrem-sr"),
    xaAirOptStCheck((
      al_bool((!(fnCbr === null))) &&
      (
        al_bool((xaAirOptStCountOp(fnCbr, "l.select") === 0n)) &&
        al_bool((xaAirOptStCountOp(fnCbr, "l.val.bits") === 0n))
      )
    ), "l-cbr-select-elim"),
    xaAirOptStCheck((al_bool((!(fnCbk === null))) && al_bool((xaAirOptStCountOp(fnCbk, "l.select") === 1n))), "l-cbr-keep-multi-use")
  ];
}

/** Check which AIR-H calls inline and which checks survive propagation in suite order. */
// local
function xaAirOptStHInlineChecks(fnInlc: unknown, fnInlrj: unknown, fnFxshr: unknown, fnInls: unknown, fnInlio: unknown, fnCapRej: unknown, fnRtf: unknown, fnTcc: unknown, fnTcs: unknown): unknown {
  return [
    xaAirOptStCheck(xaAirOptStCallSpecializationP(), "h-known-call-specialization"),
    xaAirOptStCheck((al_bool((!(fnTcc === null))) && al_bool((xaAirOptStCountCallee(fnTcc, "h_tc_fast") === 0n))), "h-inline-cold-tailcall-helper"),
    xaAirOptStCheck((al_bool((!(fnTcs === null))) && al_bool((xaAirOptStCountCallee(fnTcs, "h_tc_self") >= 1n))), "h-inline-no-self-tailcall"),
    xaAirOptStCheck((
      al_bool((!(fnInlc === null))) &&
      (
        al_bool((xaAirOptStCountOp(fnInlc, "call") === 1n)) &&
        (
          al_bool((al_len(xaAirFnBlocks(fnInlc)) >= 5n)) &&
          al_bool((xaAirOptStCountOp(fnInlc, "h.fx.add") === 1n))
        )
      )
    ), "h-inline-leaf-multiblk"),
    xaAirOptStCheck((
      al_truthy(fnInlrj)
        ? (
          al_bool((xaAirOptStCountOp(fnInlrj, "call") === 1n)) &&
          al_equal(xaAirVOpArg1(head(xaAirInstArgs(xaAirOptStFindInst(fnInlrj, "call")))), "h_inl_loop")
        )
        : null
    ), "h-inline-reject-loop-accept-mv"),
    xaAirOptStCheck((al_bool((!(fnFxshr === null))) && al_bool((xaAirOptStCountOp(fnFxshr, "h.check") === 1n))), "h-fxshr-add-fix"),
    xaAirOptStCheck((al_bool((!(fnInls === null))) && al_bool((xaAirOptStCountOp(fnInls, "call") === 1n))), "h-inline-no-self"),
    xaAirOptStCheck((al_bool((!(fnInlio === null))) && al_bool((xaAirOptStCountOp(fnInlio, "call") === 0n))), "h-inline-caps-ok"),
    xaAirOptStCheck((al_bool((!(fnCapRej === null))) && al_bool((xaAirOptStCountOp(fnCapRej, "call") === 1n))), "h-inline-caps-reject"),
    xaAirOptStCheck((al_bool((!(fnRtf === null))) && al_bool((xaAirOptStCountOp(fnRtf, "h.check") === 0n))), "h-rt-proven-facts")
  ];
}

/** Check AIR-L numeric and tagged-value rewrites in suite order. */
// local
function xaAirOptStLNumericChecks(fnLtg: unknown, fnLff: unknown, fnLfb: unknown, fnLss: unknown, fnLsd: unknown, fnLas: unknown, fnLtc: unknown): unknown {
  return [
    xaAirOptStCheck((
      al_bool((!(fnLtg === null))) &&
      (
        al_bool((xaAirOptStCountOp(fnLtg, "l.and") === 0n)) &&
        al_bool((al_len(xaAirFnBlocks(fnLtg)) === 1n))
      )
    ), "l-tag-valbits-and7"),
    xaAirOptStCheck((al_bool((!(fnLff === null))) && al_bool((xaAirOptStCountOp(fnLff, "l.load") === 0n))), "l-f64-box-fwd"),
    xaAirOptStCheck((al_bool((!(fnLfb === null))) && al_bool((xaAirOptStCountOp(fnLfb, "l.load") === 1n))), "l-f64-box-barrier"),
    xaAirOptStCheck((
      al_bool((!(fnLss === null))) &&
      (
        al_bool((xaAirOptStCountOp(fnLss, "l.sar") === 1n)) &&
        al_bool((xaAirOptStCountOp(fnLss, "l.shl") === 1n))
      )
    ), "l-sar-shl-61"),
    xaAirOptStCheck((
      al_bool((!(fnLsd === null))) &&
      (
        al_bool((xaAirOptStCountOp(fnLsd, "l.sdiv") === 0n)) &&
        (
          al_bool((xaAirOptStCountOp(fnLsd, "l.srem") === 0n)) &&
          (
            al_bool((xaAirOptStCountOp(fnLsd, "l.mulh") === 3n)) &&
            al_bool((xaAirOptStCountOp(fnLsd, "l.and") === 0n))
          )
        )
      )
    ), "l-sdivrem-sr-tag0"),
    xaAirOptStCheck((
      al_bool((!(fnLas === null))) &&
      (
        al_bool((xaAirOptStCountOp(fnLas, "l.add") === 3n)) &&
        al_bool((xaAirOptStCountOp(fnLas, "l.sub") === 1n))
      )
    ), "l-add-sub-reassoc"),
    xaAirOptStCheck((
      al_bool((!(fnLtc === null))) &&
      (
        al_bool((xaAirOptStCountOp(fnLtc, "l.val.bits") === 1n)) &&
        al_bool((xaAirOptStCountOp(fnLtc, "l.and") === 1n))
      )
    ), "l-tag-cse-at-join")
  ];
}

/** Check value numbering, edge facts, and jump threading across both IR levels in suite order. */
// local
function xaAirOptStEdgeChecks(fnGvh: unknown, fnGvf: unknown, fnGvg: unknown, fnGvs: unknown, fnGva: unknown, fnGvi: unknown, fnJtj: unknown, fnJtloop: unknown, fnCcc: unknown, fnEqf: unknown, fnGvv: unknown, fnJtl: unknown, fnCrt: unknown): unknown {
  return [
    xaAirOptStCheck((al_truthy(fnGvh) ? al_bool((xaAirOptStCountOp(fnGvh, "h.car") === 1n)) : null), "h-gvn-diamond"),
    xaAirOptStCheck((
      al_truthy(fnGvf)
        ? (
          al_bool((xaAirOptStCountOp(fnGvf, "h.is") === 1n)) &&
          al_bool((xaAirOptStCountOp(fnGvf, "h.eq") === 1n))
        )
        : null
    ), "h-gvn-false-edge"),
    xaAirOptStCheck((
      al_truthy(fnGvg)
        ? (
          al_bool((xaAirOptStCountOp(fnGvg, "l.ult") === 1n)) &&
          al_bool(((xaAirFnBlkidx(fnGvg).get("wrong") ?? null) === null))
        )
        : null
    ), "l-gvn-both-bounds-edges"),
    xaAirOptStCheck((al_truthy(fnGvs) ? al_bool((xaAirOptStCountOp(fnGvs, "l.load") === 2n)) : null), "l-gvn-mutable-load"),
    xaAirOptStCheck((al_truthy(fnGva) ? al_bool((xaAirOptStCountOp(fnGva, "l.val.bits") === 2n)) : null), "l-gvn-safepoint-arm"),
    xaAirOptStCheck((al_truthy(fnGvi) ? al_bool((xaAirOptStCountOp(fnGvi, "l.load.imm") === 1n)) : null), "l-gvn-immutable-load"),
    xaAirOptStCheck((
      al_truthy(xaAirOptStFalseEdgeBypassedP(fnJtj, "entry", "notp", "empty"))
        ? al_bool((xaAirOptStCountOp(fnJtj, "h.null?") === 1n))
        : null
    ), "h-jt-decided-nil-edge"),
    xaAirOptStCheck((al_truthy(fnJtloop) ? al_equal(xaAirOptStJumpTarget(fnJtloop, "body"), "head") : null), "h-jt-unannotated-loop"),
    xaAirOptStCheck((al_truthy(fnCcc) ? al_bool((xaAirOptStCountAttr(fnCcc, "h.car", "k0", "pair") === 1n)) : null), "h-cdr-non-nil-pair-src"),
    xaAirOptStCheck((al_truthy(fnEqf) ? al_bool((xaAirOptStCountAttr(fnEqf, "h.car", "k0", "pair") === 1n)) : null), "h-eq-edge-shares-facts"),
    xaAirOptStCheck((al_truthy(fnGvv) ? al_bool((xaAirOptStCountOp(fnGvv, "l.load") === 1n)) : null), "l-gvn-val-base-load"),
    xaAirOptStCheck((
      al_truthy(fnJtl)
        ? (
          al_bool(((xaAirFnBlkidx(fnJtl).get("j") ?? null) === null)) &&
          al_bool((xaAirOptStCountOp(fnJtl, "l.eq") === 2n))
        )
        : null
    ), "l-jt-paramless-join"),
    xaAirOptStCheck((al_truthy(fnCrt) ? al_bool((xaAirOptStCountOp(fnCrt, "h.cdr") === 1n)) : null), "h-caret-ssa-names"),
    xaAirOptStCheck(xaAirOptStJtBigintP(), "jt-bigint-words"),
    xaAirOptStCheck(xaAirOptStJtFixWordP(), "jt-fix-word-masks"),
    xaAirOptStCheck(xaAirOptStJtNarrowP(), "jt-narrow-int-no-fold"),
    xaAirOptStCheck(xaAirOptStJtWideJoinP(), "jt-wide-join-region-walk"),
    xaAirOptStCheck(xaAirOptStJtMergeUseP(), "jt-merge-use-not-threaded"),
    xaAirOptStCheck(xaAirOptStRefoldE2eP(), "h-refold-single-pred-kind"),
    xaAirOptStCheck(xaAirOptStJtEntryOtherP(), "jt-entry-other-not-threaded"),
    xaAirOptStCheck(xaAirOptStRefoldCascadeP(), "h-refold-cascade-fixpoint"),
    xaAirOptStCheck(xaAirOptStRefoldRepeatP(), "h-refold-repeat-after-cfold"),
    xaAirOptStCheck(xaAirOptStFactsDeadEdgeP(), "h-facts-dead-edge-joins")
  ];
}

/** Check AIR-L block simplification and the diamond fusion safety gates in suite order. */
// local
function xaAirOptStCfgChecks(fnZb: unknown, fnInvp: unknown, fnMch: unknown, fnMcs: unknown, lenofLd: unknown): unknown {
  return [
    xaAirOptStCheck((
      al_truthy(fnZb)
        ? (
          al_bool((xaAirOptStCountOp(fnZb, "l.zext") === 0n)) &&
          al_bool((xaAirOptStCountOp(fnZb, "l.eq") === 0n))
        )
        : null
    ), "l-zext-b1-cmp"),
    xaAirOptStCheck((
      al_truthy(fnInvp)
        ? al_bool((xaListLen(xaAirBlkParams(al_vec_ref(xaAirFnBlocks(fnInvp), 1n))) === 1n))
        : null
    ), "l-inv-bparam-elim"),
    xaAirOptStCheck((al_truthy(fnMch) ? al_bool((al_len(xaAirFnBlocks(fnMch)) === 1n)) : null), "l-merge-chain-1blk"),
    xaAirOptStCheck((
      al_truthy(fnMcs)
        ? al_bool((!((xaAirFnBlkidx(fnMcs).get("cold_dst") ?? null) === null)))
        : null
    ), "l-merge-cold-kept"),
    xaAirOptStCheck((al_truthy(lenofLd) ? xaAirOptListHasEqP(xaAirInstFacts(lenofLd), ["len-of", "x"]) : null), "l-sc-lenof-renamed"),
    xaAirOptStCheck(xaAirOptStLongChainP(), "l-sc-chain68"),
    xaAirOptStCheck(xaAirOptStW8OptP(), "w8-h-jt-pre-nan-l-fuse-dia"),
    xaAirOptStCheck(xaAirOptStW8FdGatesP(), "w8-l-fuse-dia-safety-gates")
  ];
}

/** Check end-to-end verification and optimizer boundary cases in suite order. */
// local
function xaAirOptStE2eChecks(e2eHv: unknown, e2eLv: unknown, effResults: unknown): unknown {
  const effV = head(effResults);
  const fnEffUnpriv = tail(effResults);
  return [
    xaAirOptStCheck(al_bool((!(head(e2eHv) === null))), "e2e-h-verify"),
    xaAirOptStCheck(al_bool((!(head(e2eLv) === null))), "e2e-l-verify"),
    xaAirOptStCheck((
      al_bool((!(head(effV) === null))) &&
      (al_bool((!(fnEffUnpriv === null))) && al_bool((xaAirFnEffects(fnEffUnpriv) === 127n)))
    ), "l-unpriv-callrt-no-eff-forge"),
    xaAirOptStCheck((() => {
      const er = xaAirOptBlksRpoOpt([], null, null);
      return (al_bool((head(er) === null)) && al_bool((xaAirOptRnCount(tail(er)) === 0n)));
    })(), "rpo-empty-blocks"),
    xaAirOptStCheck(xaAirOptStHcaseKeptP(), "h-l-hcase-targets-kept")
  ];
}

/** Check that known runtime returns lose their guards without misclassifying byte strings or wide integers. */
// local
function xaAirOptStFfiFactsP(): unknown {
  const p = xaAirParseStr(("(air-module ffi_facts (func f ((p val) (q val) (n val)) -> (val val val val) " + "(attrs (effects read write alloc move hp trap div sync)) (block entry ((p val) (q val) (n val)) " + "(= (a val) (call.rt (sym rt_b_bytes_find_json_special) p q n)) (= (aa val) (h.check (kind fix) a)) " + "(= (b val) (call.rt (sym rt_ffi_read_u8) p q)) (= (bb val) (h.check (kind fix) b)) " + "(= (c val) (call.rt (sym rt_ffi_memcpy) p q n)) (= (cc val) (h.check (kind fix) c)) " + "(= (d val) (call.rt (sym rt_b_bytes_byte) n)) (= (dd val) (h.check (kind string) d)) " + "(ret aa bb cc dd))))"));
  const r = (al_truthy(xaAirErrP(p)) ? p : xaAirOptHMod(tail(p)));
  const fn = (al_truthy(xaAirErrP(r)) ? null : xaAirOptStFindFn(tail(r), "f"));
  return (
    al_truthy(fn)
      ? (
        al_bool((xaAirOptStCountOp(fn, "h.check") === 0n)) &&
        (
          al_equal(xaAirOptHRtProvenFact("rt_b_bytes_byte"), ["kind", "string"]) &&
          (
            al_bool((xaAirOptHRtProvenFact("rt_ffi_read_i64") === null)) &&
            (
              al_bool((xaAirOptHRtProvenFact("rt_ffi_ptr_add") === null)) &&
              (
                al_bool((xaAirOptHRtProvenFact("rt_ffi_read_cstr") === null)) &&
                (
                  al_bool((xaAirOptHRtProvenFact("rt_b_bytes_i64_at") === null)) &&
                  al_bool((xaAirOptHRtProvenFact("rt_b_bytes_u64_at") === null))
                )
              )
            )
          )
        )
      )
      : null
  );
}

/** Test tag-mask and comparison elimination through bitwise operations and dynamic left shifts. */
// local
function xaAirOptStFfiTag0P(): unknown {
  const p = xaAirParseStr(("(air-module tag0_bits (func f ((x i64) (y i64)) -> (i64) (block entry ((x i64) (y i64)) " + "(= (a i64) (l.shl x (i 3))) (= (b i64) (l.shl y (i 4))) " + "(= (c i64) (l.or a b)) (= (d i64) (l.xor c b)) " + "(= (e i64) (l.and d y)) (= (f0 i64) (l.mul e x)) (= (g i64) (l.shl f0 y)) " + "(= (mask i64) (l.and g (i 7))) (= (ok b1) (l.eq mask (i 0))) " + "(br ok good bad)) (block good () (ret g)) (block bad () (ret y))))"));
  const r = (al_truthy(xaAirErrP(p)) ? p : xaAirOptLMod(tail(p)));
  const fn = (al_truthy(xaAirErrP(r)) ? null : xaAirOptStFindFn(tail(r), "f"));
  return (
    al_truthy(fn)
      ? (
        al_bool((xaAirOptStCountOp(fn, "l.and") === 1n)) &&
        al_bool((xaAirOptStCountOp(fn, "l.eq") === 0n))
      )
      : null
  );
}

/** Run the same guard diamond with or without an intervening effect on one arm. */
// local
function xaAirOptStFfiSandboxP(cmp: unknown, arm: unknown, loads: unknown): unknown {
  const p = xaAirParseStr(("(air-module sb_guard " + (al_truthy(stringEqAt(arm, 0n, "(l.tc.store")) ? "(attrs privileged) " : "") + "(func f ((x i64) (flag b1) (ptr0 ptr)) -> (i64) " + "(attrs (effects read write alloc move hp trap div sync)) (block entry ((x i64) (flag b1) (ptr0 ptr)) " + "(= (sb i64) (l.tc.load (type i64) (sym sandbox))) (= (s b1) (l.eq sb (i 2))) (br s cold fast)) " + "(block fast () (= (p b1) (" + cmp + " x (i 0))) (br p split cold)) " + "(block split () (br flag dirty clean)) (block dirty () " + arm + " (jump join)) " + "(block clean () (jump join)) (block join () " + "(= (p2 b1) (" + cmp + " x (i 0))) (br p2 check cold)) " + "(block check () (= (sb2 i64) (l.tc.load (type i64) (sym sandbox))) " + "(= (s2 b1) (l.eq sb2 (i 2))) (br s2 cold done)) " + "(block cold () (ret (i 0))) (block done () (ret (i 1)))))"));
  const r = (al_truthy(xaAirErrP(p)) ? p : xaAirOptLMod(tail(p)));
  const fn = (al_truthy(xaAirErrP(r)) ? null : xaAirOptStFindFn(tail(r), "f"));
  return (
    al_truthy(fn)
      ? (
        (xaAirOptStCountOp(fn, "l.tc.load") === loads)
          ? (
            (xaAirOptStCountOp(fn, "l.eq") === loads)
              ? (
                ((loads === 2n) || (xaAirOptStCountOp(fn, cmp) === 1n))
                  ? head(xaAirVerifyModOpts(tail(r), true))
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
}

/** A catch handler and a loop header reached after a call both need a fresh sandbox read. */
// local
function xaAirOptStFfiSandboxAbnormalP(): unknown {
  const p = xaAirParseStr(("(air-module sb_paths " + "(func catches () -> (i64) (attrs (effects read write alloc move hp trap div sync)) " + "(block entry () (= (s i64) (l.tc.load (type i64) (sym sandbox))) " + "(h.catch.enter (blk handler0)) (call.rt (sym rt_sandbox_tick)) (h.catch.exit) (ret s)) " + "(block handler0 ((err val)) (attrs handler) " + "(= (s2 i64) (l.tc.load (type i64) (sym sandbox))) (ret s2))) " + "(func loops ((again b1)) -> (i64) (attrs (effects read write alloc move hp trap div sync)) " + "(block entry ((again b1)) (= (s i64) (l.tc.load (type i64) (sym sandbox))) " + "(= (c b1) (l.eq s (i 2))) (br c cold loop)) " + "(block loop () (= (s2 i64) (l.tc.load (type i64) (sym sandbox))) " + "(= (d b1) (l.eq s2 (i 2))) (br d cold go)) " + "(block go () (br again back done)) (block back () (call.rt (sym rt_sandbox_tick)) (jump loop)) " + "(block cold () (ret (i 2))) (block done () (ret (i 0)))))"));
  const r = (al_truthy(xaAirErrP(p)) ? p : xaAirOptLMod(tail(p)));
  const h = (al_truthy(xaAirErrP(r)) ? null : xaAirOptStFindFn(tail(r), "catches"));
  const l = (al_truthy(xaAirErrP(r)) ? null : xaAirOptStFindFn(tail(r), "loops"));
  return (
    al_truthy(h)
      ? (
        al_truthy(l)
          ? (
            al_bool((xaAirOptStCountOp(h, "l.tc.load") === 2n)) &&
            al_bool((xaAirOptStCountOp(l, "l.tc.load") === 2n))
          )
          : null
      )
      : null
  );
}

/** Only the canonical one-slot access can share the sandbox key, never an explicit base or another slot/type. */
// local
function xaAirOptStFfiSandboxKeyP(): unknown {
  return (
    al_truthy(xaAirOptGvnSandboxKey([[sym("imm-type"), "i64"], [sym("imm-sym"), "sandbox"]], null))
      ? (
        al_bool((xaAirOptGvnSandboxKey(
          [[sym("imm-type"), "i64"], [sym("imm-sym"), "sandbox"], [sym("var"), "p"]],
          null
        ) === null)) &&
        (
          al_bool((xaAirOptGvnSandboxKey([[sym("imm-type"), "i32"], [sym("imm-sym"), "sandbox"]], null) === null)) &&
          al_bool((xaAirOptGvnSandboxKey([[sym("imm-type"), "i64"], [sym("imm-sym"), "fuel"]], null) === null))
        )
      )
      : null
  );
}

/** Check full result binding for valid calls and defensive rejection of malformed guard/arity shapes. */
// local
function xaAirOptStMvInlineP(rets: unknown, dests: unknown, guard: unknown, calls: unknown): unknown {
  const p = xaAirParseStr(("(air-module mv_inline (func callee ((c b1) (a val) (b val) (v val)) -> (" + rets + ") " + "(block entry ((c b1) (a val) (b val) (v val)) (br c lhs rhs)) " + "(block lhs () (ret a b" + (al_equal(rets, "val val") ? "" : " v") + ")) " + "(block rhs () (ret b a" + (al_equal(rets, "val val") ? "" : " a") + "))) " + "(func caller ((c b1) (a val) (b val) (v val)) -> (val val) " + "(attrs (effects read write alloc move hp trap div sync)) (block entry ((c b1) (a val) (b val) (v val)) " + "(= (" + dests + ") (call (sym callee) c a b v) " + guard + ") (ret r s))))"));
  const r = (al_truthy(xaAirErrP(p)) ? p : xaAirOptHMod(tail(p)));
  const fn = (al_truthy(xaAirErrP(r)) ? null : xaAirOptStFindFn(tail(r), "caller"));
  return (
    al_truthy(fn)
      ? (
        (xaAirOptStCountOp(fn, "call") === calls)
          ? ((calls === 1n) ? true : head(xaAirVerifyMod(tail(r))))
          : null
      )
      : null
  );
}

/**
 * Verify AIR-H inliner refuses to inline an `!ffi` callee into a pure (`caps == 0`) caller, while inlining it
 * into an `!ffi` caller (cap-subset soundness + real `(cap ffi)` call.rt acceptance).
 */
// local
function xaAirOptStFfiCapIsolatedP(): unknown {
  const src = ("(air-module t (attrs)\n" + "  (func f_leaf ((p val) (lo val) (hi val)) -> (val)\n" + "    (attrs (effects read write alloc move hp trap div) (caps ffi))\n" + "    (block entry ((p val) (lo val) (hi val))\n" + "      (= (r val) (call.rt (sym rt_ffi_find_json_special) p lo hi) (cap ffi))\n" + "      (ret r)))\n" + "  (func pure_caller ((p val) (lo val) (hi val)) -> (val)\n" + "    (attrs (effects read write alloc move hp trap div))\n" + "    (block entry ((p val) (lo val) (hi val))\n" + "      (= (r val) (call (sym f_leaf) p lo hi))\n" + "      (ret r)))\n" + "  (func ffi_caller ((p val) (lo val) (hi val)) -> (val)\n" + "    (attrs (effects read write alloc move hp trap div) (caps ffi))\n" + "    (block entry ((p val) (lo val) (hi val))\n" + "      (= (r val) (call (sym f_leaf) p lo hi))\n" + "      (ret r))))\n");
  const p = xaAirParseStr(src);
  const m = (al_truthy(xaAirErrP(p)) ? null : xaAirOptHInlineMod(tail(p)));
  const fp = ((m === null) ? null : xaAirOptStFindFn(m, "pure_caller"));
  const ff = ((m === null) ? null : xaAirOptStFindFn(m, "ffi_caller"));
  return (
    al_truthy(fp)
      ? (
        al_truthy(ff)
          ? (
            al_bool((xaAirOptStCountOp(fp, "call") === 1n)) &&
            (
              al_bool((xaAirOptStCountOp(ff, "call") === 0n)) &&
              al_bool((xaAirOptStCountOp(ff, "call.rt") === 1n))
            )
          )
          : null
      )
      : null
  );
}

/**
 * Backtrace-frame regression: `xa-air-opt-h-inline-mod` (the default, JIT, AArch64 and ACR pipelines) keeps a callee
 * whose non-tail direct call keeps its frame live (`kf_wrap` stays called, so `kf_wrap` shows in backtraces raised
 * under `kf_slow`), still splices a tailcall-only fast path (`kf_tc`), while the x86-64 `-O2` M4b path inlines both.
 */
// local
function xaAirOptStKeepFramesP(): unknown {
  const src = ("(air-module kf " + "(func kf_slow ((x val)) -> (val) (attrs noinline) (block entry ((x val)) (ret x))) " + "(func kf_wrap ((x val)) -> (val) (block entry ((x val)) " + "(= (r val) (call (sym kf_slow) x)) (= (c val) (h.cons x r)) (ret c))) " + "(func kf_tc ((x val)) -> (val) (block entry ((x val)) (= (n b1) (h.null? x)) (br n fast cold)) " + "(block fast () (ret x)) (block cold () (tailcall (sym kf_slow) x))) " + "(func kf_caller ((x val)) -> (val val) (attrs (effects read write alloc move hp trap div)) " + "(block entry ((x val)) (= (a val) (call (sym kf_wrap) x)) (= (b val) (call (sym kf_tc) x)) (ret a b))))");
  const p = xaAirParseStr(src);
  const m1 = (al_truthy(xaAirErrP(p)) ? null : xaAirOptHInlineMod(tail(p)));
  const f1 = ((m1 === null) ? null : xaAirOptStFindFn(m1, "kf_caller"));
  const fs2 = (
    al_truthy(xaAirErrP(p))
      ? null
      : xaAirOptHInlineM4bFns(
        xaAirModFuncs(tail(p)),
        xaAirOptHInlineBuildDataKinds(xaAirModData(tail(p)), new Map())
      )
  );
  const f2 = xaAirOptStFindFnLoop(fs2, "kf_caller");
  return (
    al_truthy(f1)
      ? (
        al_truthy(f2)
          ? (
            al_bool((xaAirOptStCountCallee(f1, "kf_wrap") === 1n)) &&
            (
              al_bool((xaAirOptStCountCallee(f1, "kf_tc") === 0n)) &&
              (
                al_bool((xaAirOptStCountCallee(f2, "kf_wrap") === 0n)) &&
                al_bool((xaAirOptStCountCallee(f2, "kf_tc") === 0n))
              )
            )
          )
          : null
      )
      : null
  );
}

/**
 * W8A regression: `xa-air-opt-h-fn-slot-fix-build` proves every slot fix for a mv helper whose only `ret`
 * returns fixnum-fitting `imm-i` operands (soundness positive); a mixed-ret helper where one slot returns
 * `nil` leaves that slot unproven (soundness negative).
 */
// local
function xaAirOptStW8aFnFixMapP(): unknown {
  const src = ("(air-module w8a_fix " + "(func mv_fix ((x i64)) -> (val val) " + "(block entry ((x i64)) (ret (i 1) (i 2)))) " + "(func mv_mix ((x i64)) -> (val val) " + "(block entry ((x i64)) (= (c b1) (l.eq x (i 0))) (br c t0 f0)) " + "(block t0 () (ret (i 3) (i 4))) " + "(block f0 () (ret (i 5) nil))))");
  const p = xaAirParseStr(src);
  const mod = (al_truthy(xaAirErrP(p)) ? null : tail(p));
  const funcs = ((mod === null) ? null : xaAirModFuncs(mod));
  const fm = ((funcs === null) ? new Map() : xaAirOptHFnSlotFixBuild(funcs));
  const fixBs = (fm.get("mv_fix") ?? null);
  const mixBs = (fm.get("mv_mix") ?? null);
  const csrc = ("(air-module w8a_chain " + "(func f0 ((x i64)) -> (val val) (block e ((x i64)) (= (c b1) (l.eq x (i 0))) (br c t0 f0b)) (block t0 () (ret (i 1) (i 2))) (block f0b () (tailcall (sym f1) x))) " + "(func f1 ((x i64)) -> (val val) (block e ((x i64)) (tailcall (sym f2) x))) " + "(func f2 ((x i64)) -> (val val) (block e ((x i64)) (tailcall (sym f3) x))) " + "(func f3 ((x i64)) -> (val val) (block e ((x i64)) (tailcall (sym f4) x))) " + "(func f4 ((x i64)) -> (val val) (block e ((x i64)) (tailcall (sym f5) x))) " + "(func f5 ((x i64)) -> (val val) (block e ((x i64)) (tailcall (sym f6) x))) " + "(func f6 ((x i64)) -> (val val) (block e ((x i64)) (tailcall (sym f7) x))) " + "(func f7 ((x i64)) -> (val val) (block e ((x i64)) (tailcall (sym f8) x))) " + "(func f8 ((x i64)) -> (val val) (block e ((x i64)) (tailcall (sym f9) x))) " + "(func f9 ((x i64)) -> (val val) (block e ((x i64)) (ret (i 1) nil))))");
  const cp = xaAirParseStr(csrc);
  const cfm = (al_truthy(xaAirErrP(cp)) ? null : xaAirOptHFnSlotFixBuild(xaAirModFuncs(tail(cp))));
  const f0Bs = ((cfm === null) ? [true, true] : (cfm.get("f0") ?? null));
  return (
    al_bool((!(fixBs === null))) &&
    (
      al_bool((!(mixBs === null))) &&
      (
        al_equal(fixBs, [true, true]) &&
        (
          al_equal(mixBs, [true, null]) &&
          (al_bool((f0Bs === null)) || al_bool((!(al_truthy(nth(1n, f0Bs))))))
        )
      )
    )
  );
}

/** W8A regression: `xa-air-opt-l-sbpos-init-fix-v-params` seeds entry fix-v from (facts fix) params. */
// local
function xaAirOptStW8aInitFixVP(): unknown {
  const m = xaAirOptLSbposInitFixVParams(
    [["p", sym("i64"), ["fix"]], ["q", sym("i64")], ["r", sym("val"), ["kind", "vec"]]],
    new Map()
  );
  return (al_bool((al_len(m) === 1n)) && al_bool(m.has("p")));
}

/**
 * W8A regression: new FFI builtins (`rt_ffi_scan_copy_json_str`, `rt_ffi_parse_i64_to`,
 * `rt_ffi_parse_f64_to`) propagate nz facts on their pointer slots (slots 0 and 3).
 */
// local
function xaAirOptStW8aRtNzArgsP(): unknown {
  const args = [
    [sym("imm-sym"), "rt_ffi_scan_copy_json_str"],
    [sym("var"), "p"],
    [sym("var"), "i"],
    [sym("var"), "n"],
    [sym("var"), "dst"],
    [sym("var"), "cap"],
    [sym("var"), "pos"]
  ];
  const m = xaAirOptLSbposRtNzArgs("rt_ffi_scan_copy_json_str", args, new Map(), new Map());
  const args2 = [
    [sym("imm-sym"), "rt_ffi_parse_i64_to"],
    [sym("var"), "src"],
    [sym("var"), "i"],
    [sym("var"), "n"],
    [sym("var"), "out"],
    [sym("var"), "neg"]
  ];
  const m2 = xaAirOptLSbposRtNzArgs("rt_ffi_parse_i64_to", args2, new Map(), new Map());
  const args3 = [
    [sym("imm-sym"), "rt_ffi_parse_f64_to"],
    [sym("var"), "src"],
    [sym("var"), "i"],
    [sym("var"), "n"],
    [sym("var"), "out"],
    [sym("var"), "neg"]
  ];
  const m3 = xaAirOptLSbposRtNzArgs("rt_ffi_parse_f64_to", args3, new Map(), new Map());
  return (
    al_bool(m.has("p")) &&
    (
      al_bool(m.has("dst")) &&
      (
        al_bool((al_len(m) === 2n)) &&
        (
          al_bool(m2.has("src")) &&
          (
            al_bool(m2.has("out")) &&
            (
              al_bool((al_len(m2) === 2n)) &&
              (al_bool(m3.has("src")) && (al_bool(m3.has("out")) && al_bool((al_len(m3) === 2n))))
            )
          )
        )
      )
    )
  );
}

/**
 * W8A regression: the `l.gt > 0` guard on a `(p i64)` param with `(facts fix)` folds to a b1 constant after
 * a gated FFI runtime call, because init-fix-v is now seeded from parameter facts.
 */
// local
function xaAirOptStW8aSbposParamFoldP(): unknown {
  const src = ("(air-module w8a_fold " + "(func f ((p i64 fix) (lo i64) (hi i64)) -> (i64) " + "(attrs (effects read write alloc move hp trap div sync) (caps ffi)) " + "(block entry ((p i64 fix) (lo i64) (hi i64)) " + "(= (sb i64) (l.tc.load (type i64) (sym sandbox))) " + "(= (s b1) (l.eq sb (i 2))) (br s cold fast)) " + "(block fast () (= (r0 val) (call.rt (sym rt_ffi_skip_json_ws) p lo hi) (cap ffi)) " + "(= (pb i64) (l.val.bits p)) (= (gt b1) (l.gt pb (i 0))) (br gt use cold)) " + "(block use () (ret (i 1))) (block cold () (ret (i 0)))))");
  const p = xaAirParseStr(src);
  const r = (al_truthy(xaAirErrP(p)) ? p : xaAirOptLMod(tail(p)));
  const fn = (al_truthy(xaAirErrP(r)) ? null : xaAirOptStFindFn(tail(r), "f"));
  return (
    al_truthy(fn)
      ? ((xaAirOptStCountOp(fn, "l.gt") === 0n) ? head(xaAirVerifyModOpts(tail(r), true)) : null)
      : null
  );
}

/** W9A: `l.store` + gated `call.rt` preserves both `sb-not2` and `nz`, folding second guards. */
// local
function xaAirOptStW9aStorePreservesSbP(): unknown {
  return xaAirOptStFfiSandboxP("l.gt", "(l.store (type i64) ptr0 (i 0) x) (= (q val) (call.rt (sym rt_ffi_write_i64) x x x))", 1n);
}

/** W9A negative: `l.tc.store` STILL kills `sb-not2` (delegates to existing ffi-guard-tc-store-diamond). */
// local
function xaAirOptStW9aTcStoreKillsSbP(): unknown {
  return xaAirOptStFfiSandboxP("l.gt", "(l.tc.store (type i64) (sym sandbox) x)", 2n);
}

/** W9A: `rt_ffi_write_i64` with non-zero offset unconditionally marks `p1` as `nz`. */
// local
function xaAirOptStW9aNzUnconditionalP(): unknown {
  const args = [[sym("imm-sym"), "rt_ffi_write_i64"], [sym("var"), "p"], [sym("var"), "off"], [sym("var"), "v"]];
  const m = xaAirOptLSbposRtNzArgs("rt_ffi_write_i64", args, new Map(), new Map());
  const args2 = [[sym("imm-sym"), "rt_ffi_ptr_add"], [sym("var"), "q"], [sym("var"), "d"]];
  const m2 = xaAirOptLSbposRtNzArgs("rt_ffi_ptr_add", args2, new Map(), new Map());
  return (
    al_bool(m.has("p")) &&
    (al_bool((al_len(m) === 1n)) && (al_bool(m2.has("q")) && al_bool((al_len(m2) === 1n))))
  );
}

/** W9A positive: `(facts fix)` param and `rt_ffi_scan_copy_json_str` return fold `(l.eq (l.and (l.val.bits v) 7) 0)` to true. */
// local
function xaAirOptStW9aFixTagFoldP(): unknown {
  const src = "(air-module w9a_fixtag (func f ((p i64 fix)) -> (i64) (attrs (effects read trap)) (block entry ((p i64 fix)) (= (vb i64) (l.val.bits p)) (= (a7 i64) (l.and vb (i 7))) (= (tg b1) (l.eq a7 (i 0))) (br tg ok cold)) (block ok () (ret (i 1))) (block cold () (ret (i 0)))) (func g ((a val) (b val) (c val) (d val) (e val) (h val)) -> (i64) (attrs (effects read write trap)) (block entry ((a val) (b val) (c val) (d val) (e val) (h val)) (= (rv val) (call.rt (sym rt_ffi_scan_copy_json_str) a b c d e h)) (jump (join rv))) (block join ((jv val fix)) (= (rb i64) (l.val.bits jv)) (= (a7 i64) (l.and rb (i 7))) (= (tg b1) (l.eq a7 (i 0))) (br tg ok cold)) (block ok () (ret (i 1))) (block cold () (ret (i 0)))))";
  const p = xaAirParseStr(src);
  const r = (al_truthy(xaAirErrP(p)) ? p : xaAirOptLMod(tail(p)));
  const fn = (al_truthy(xaAirErrP(r)) ? null : xaAirOptStFindFn(tail(r), "f"));
  const gn = (al_truthy(xaAirErrP(r)) ? null : xaAirOptStFindFn(tail(r), "g"));
  return (
    al_truthy(fn)
      ? (
        al_truthy(gn)
          ? (
            (xaAirOptStCountOp(fn, "l.and") === 0n)
              ? ((xaAirOptStCountOp(gn, "l.and") === 0n) ? head(xaAirVerifyModOpts(tail(r), true)) : null)
              : null
          )
          : null
      )
      : null
  );
}

/** W9A: `(l.ne (l.and (l.val.bits v) 7) 0)` folds to false when v is known fix. */
// local
function xaAirOptStW9aNfixTagFoldP(): unknown {
  const src = "(air-module w9a_nfix (func f ((p i64 fix)) -> (i64) (attrs (effects read trap)) (block entry ((p i64 fix)) (= (pb i64) (l.val.bits p)) (= (a7 i64) (l.and pb (i 7))) (= (tg b1) (l.ne a7 (i 0))) (br tg cold done)) (block done () (ret (i 1))) (block cold () (ret (i 0)))))";
  const p = xaAirParseStr(src);
  const r = (al_truthy(xaAirErrP(p)) ? p : xaAirOptLMod(tail(p)));
  const fn = (al_truthy(xaAirErrP(r)) ? null : xaAirOptStFindFn(tail(r), "f"));
  return (
    al_truthy(fn)
      ? ((xaAirOptStCountOp(fn, "l.ne") === 0n) ? head(xaAirVerifyModOpts(tail(r), true)) : null)
      : null
  );
}

/** W9A negative: an unknown `val` param does NOT fold fixnum tag checks. */
// local
function xaAirOptStW9aUnknownNoFoldP(): unknown {
  const src = "(air-module w9a_unk (func f ((v val)) -> (i64) (attrs (effects read trap)) (block entry ((v val)) (= (vb i64) (l.val.bits v)) (= (a7 i64) (l.and vb (i 7))) (= (tg b1) (l.eq a7 (i 0))) (br tg done cold)) (block done () (ret (i 1))) (block cold () (ret (i 0)))))";
  const p = xaAirParseStr(src);
  const r = (al_truthy(xaAirErrP(p)) ? p : xaAirOptLMod(tail(p)));
  const fn = (al_truthy(xaAirErrP(r)) ? null : xaAirOptStFindFn(tail(r), "f"));
  return (
    al_truthy(fn)
      ? ((xaAirOptStCountOp(fn, "l.eq") === 1n) ? head(xaAirVerifyModOpts(tail(r), true)) : null)
      : null
  );
}

/**
 * W10B positive: diamond join where one arm refines an unknown `val` via a fixnum branch guard and the other
 * passes a fixnum constant folds the join param's redundant fixnum tag check to true and collapses to 1 block (0 l.eq).
 */
// local
function xaAirOptStW10bJoinDiamondP(): unknown {
  const src = ("(air-module w10b_dia (func f ((x val)) -> (i64) (attrs (effects read trap)) " + "(block entry ((x val)) (= (xb i64) (l.val.bits x)) (= (xa i64) (l.and xb (i 7))) " + "(= (isx b1) (l.eq xa (i 0))) (br isx (join x) armf)) " + "(block armf () (= (c0 val) (h.const (i 42))) (jump (join c0))) " + "(block join ((p val)) (= (pb i64) (l.val.bits p)) (= (pa i64) (l.and pb (i 7))) " + "(= (tg b1) (l.eq pa (i 0))) (br tg ok cold)) " + "(block ok () (ret (i 1))) (block cold () (ret (i 0)))))");
  const p = xaAirParseStr(src);
  const r = (al_truthy(xaAirErrP(p)) ? p : xaAirOptLMod(tail(p)));
  const fn = (al_truthy(xaAirErrP(r)) ? null : xaAirOptStFindFn(tail(r), "f"));
  return (
    al_truthy(fn)
      ? (
        (xaAirOptStCountOp(fn, "l.eq") === 0n)
          ? ((al_len(xaAirFnBlocks(fn)) === 1n) ? head(xaAirVerifyModOpts(tail(r), true)) : null)
          : null
      )
      : null
  );
}

/**
 * W10B positive: loop header whose preheader passes a fixnum and whose backedges pass self-param or l.fix.word
 * folds the loop param's fixnum tag test to true.
 */
// local
function xaAirOptStW10bJoinLoopP(): unknown {
  const src = ("(air-module w10b_lp (func f ((n i64)) -> (i64) (attrs (effects read trap)) " + "(block entry ((n i64)) (= (z val) (l.fix.word (i 0))) (jump (hdr n z))) " + "(block hdr ((k i64) (p val)) (= (pb i64) (l.val.bits p)) (= (pa i64) (l.and pb (i 7))) " + "(= (tg b1) (l.eq pa (i 0))) (br tg body cold)) " + "(block body () (= (d b1) (l.le k (i 0))) (br d done step)) " + "(block step () (= (k1 i64) (l.sub k (i 1))) (= (e b1) (l.eq k1 (i 1))) " + "(= (p1 val) (l.fix.word (i 8))) (br e (hdr k1 p) (hdr k1 p1))) " + "(block done () (ret (i 1))) (block cold () (ret (i 0)))))");
  const p = xaAirParseStr(src);
  const r = (al_truthy(xaAirErrP(p)) ? p : xaAirOptLMod(tail(p)));
  const fn = (al_truthy(xaAirErrP(r)) ? null : xaAirOptStFindFn(tail(r), "f"));
  return (
    al_truthy(fn)
      ? ((xaAirOptStCountOp(fn, "l.and") === 0n) ? head(xaAirVerifyModOpts(tail(r), true)) : null)
      : null
  );
}

/**
 * W10B negative: a loop header with a fixnum preheader but an unproven backedge MUST keep its fixnum tag check
 * (verifying stale loop-header facts from sweep 1 are cleared on non-fix backedges).
 */
// local
function xaAirOptStW10bBadBackedgeP(): unknown {
  const src = ("(air-module w10b_neg1 (func f ((n i64) (u val)) -> (i64) (attrs (effects read trap)) " + "(block entry ((n i64) (u val)) (= (z val) (l.fix.word (i 0))) (jump (hdr n z))) " + "(block hdr ((k i64) (p val)) (= (pb i64) (l.val.bits p)) (= (pa i64) (l.and pb (i 7))) " + "(= (tg b1) (l.eq pa (i 0))) (br tg body cold)) " + "(block body () (= (d b1) (l.le k (i 0))) (br d done step)) " + "(block step () (= (k1 i64) (l.sub k (i 1))) (jump (hdr k1 u))) " + "(block done () (ret (i 1))) (block cold () (ret (i 0)))))");
  const p = xaAirParseStr(src);
  const r = (al_truthy(xaAirErrP(p)) ? p : xaAirOptLMod(tail(p)));
  const fn = (al_truthy(xaAirErrP(r)) ? null : xaAirOptStFindFn(tail(r), "f"));
  return (
    al_truthy(fn)
      ? ((xaAirOptStCountOp(fn, "l.eq") === 1n) ? head(xaAirVerifyModOpts(tail(r), true)) : null)
      : null
  );
}

/** W10B negative: a loop header with swapped params (p1, p0) from (fix, unknown) MUST keep its fixnum tag check. */
// local
function xaAirOptStW10bSwapParamsP(): unknown {
  const src = ("(air-module w10b_neg2 (func f ((n i64) (u val)) -> (i64) (attrs (effects read trap)) " + "(block entry ((n i64) (u val)) (= (z val) (l.fix.word (i 0))) (jump (hdr n z u))) " + "(block hdr ((k i64) (p0 val) (p1 val)) (= (pb i64) (l.val.bits p0)) (= (pa i64) (l.and pb (i 7))) " + "(= (tg b1) (l.eq pa (i 0))) (br tg body cold)) " + "(block body () (= (d b1) (l.le k (i 0))) (br d done step)) " + "(block step () (= (k1 i64) (l.sub k (i 1))) (jump (hdr k1 p1 p0))) " + "(block done () (ret (i 1))) (block cold () (ret (i 0)))))");
  const p = xaAirParseStr(src);
  const r = (al_truthy(xaAirErrP(p)) ? p : xaAirOptLMod(tail(p)));
  const fn = (al_truthy(xaAirErrP(r)) ? null : xaAirOptStFindFn(tail(r), "f"));
  return (
    al_truthy(fn)
      ? ((xaAirOptStCountOp(fn, "l.eq") === 1n) ? head(xaAirVerifyModOpts(tail(r), true)) : null)
      : null
  );
}

/** Collect optimizer regressions for correctly classified runtime returns, FFI guards, and multi-value calls. */
// local
function xaAirOptStFfiMvChecks(): unknown {
  return [
    xaAirOptStCheck(xaAirOptStFfiFactsP(), "ffi-rt-facts"),
    xaAirOptStCheck(xaAirOptStFfiTag0P(), "ffi-bitwise-tag0"),
    xaAirOptStCheck(xaAirOptStFfiSandboxP("l.gt", "", 1n), "ffi-guards-clean-diamond"),
    xaAirOptStCheck(xaAirOptStFfiSandboxP("l.ge", "", 1n), "ffi-guards-nonnegative"),
    xaAirOptStCheck(xaAirOptStFfiSandboxP("l.gt", "(call.rt (sym rt_sandbox_tick))", 2n), "ffi-guard-call-diamond"),
    xaAirOptStCheck(xaAirOptStFfiSandboxP("l.gt", "(call.rt (sym rt_ffi_find_json_special) x x x)", 2n), "ffi-guard-leaf-rt-call-diamond"),
    xaAirOptStCheck(xaAirOptGvnKeyMemP("l.load:var:0:i64:p"), "gvn-mem-l-load"),
    xaAirOptStCheck(xaAirOptGvnKeyMemP("l.loadx:var:0:i64:p"), "gvn-mem-l-loadx"),
    xaAirOptStCheck(xaAirOptGvnKeyMemP("l.tc.load:sandbox"), "gvn-mem-tc-load"),
    xaAirOptStCheck(al_bool((!al_truthy(xaAirOptGvnKeyMemP("l.gt:i0:wp")))), "gvn-pure-l-gt"),
    xaAirOptStCheck(al_bool((!al_truthy(xaAirOptGvnKeyMemP("l.and:7:wp")))), "gvn-pure-l-and"),
    xaAirOptStCheck(al_bool((!al_truthy(xaAirOptGvnKeyMemP("l.load.imm:data:0:val:cst")))), "gvn-pure-l-load-imm"),
    xaAirOptStCheck(xaAirOptStFfiCapIsolatedP(), "ffi-inline-cap-isolated"),
    xaAirOptStCheck(xaAirOptStKeepFramesP(), "h-inline-keep-frames"),
    xaAirOptStCheck(xaAirOptHInlineLeafRtP("rt_ffi_find_json_special"), "h-inline-leaf-rt-ffi"),
    xaAirOptStCheck(al_bool((!al_truthy(xaAirOptHInlineLeafRtP("rt_sandbox_tick")))), "h-inline-leaf-rt-not-tick"),
    xaAirOptStCheck(al_bool((!al_truthy(xaAirOptHInlineLeafRtP("rt_b_char_code_at")))), "h-inline-leaf-rt-not-non-ffi"),
    xaAirOptStCheck(xaAirOptStFfiSandboxP("l.gt", "(l.store (type i64) ptr0 (i 0) x)", 1n), "ffi-guard-store-diamond"),
    xaAirOptStCheck(xaAirOptStFfiSandboxP("l.gt", "(l.tc.store (type i64) (sym sandbox) x)", 2n), "ffi-guard-tc-store-diamond"),
    xaAirOptStCheck(xaAirOptStFfiSandboxAbnormalP(), "ffi-guard-handler-loop"),
    xaAirOptStCheck(xaAirOptStFfiSandboxKeyP(), "ffi-guard-canonical-key"),
    xaAirOptStCheck(xaAirOptStMvInlineP("val val", "(r val) (s val)", "", 0n), "inline-two-results"),
    xaAirOptStCheck(xaAirOptStMvInlineP("val val val", "(r val) (s val) (t0 val)", "", 0n), "inline-three-results"),
    xaAirOptStCheck(xaAirOptStMvInlineP("val val", "(r val) (s val)", "(attr ret-guard fix)", 1n), "inline-ret-guard-kept"),
    xaAirOptStCheck(xaAirOptStMvInlineP("val val val", "(r val) (s val)", "", 1n), "inline-arity-mismatch"),
    xaAirOptStCheck(xaAirOptStW8aFnFixMapP(), "w8a-fn-slot-fix-map"),
    xaAirOptStCheck(xaAirOptStW8aInitFixVP(), "w8a-init-fix-v-params"),
    xaAirOptStCheck(xaAirOptStW8aRtNzArgsP(), "w8a-rt-nz-args-new-ffi"),
    xaAirOptStCheck(xaAirOptStW8aSbposParamFoldP(), "w8a-sbpos-param-fix-fold"),
    xaAirOptStCheck(xaAirOptStW9aStorePreservesSbP(), "w9a-store-preserves-sb"),
    xaAirOptStCheck(xaAirOptStW9aTcStoreKillsSbP(), "w9a-tc-store-kills-sb"),
    xaAirOptStCheck(xaAirOptStW9aNzUnconditionalP(), "w9a-nz-unconditional"),
    xaAirOptStCheck(xaAirOptStW9aFixTagFoldP(), "w9a-fix-tag-fold"),
    xaAirOptStCheck(xaAirOptStW9aNfixTagFoldP(), "w9a-nfix-tag-fold"),
    xaAirOptStCheck(xaAirOptStW9aUnknownNoFoldP(), "w9a-unknown-no-fold"),
    xaAirOptStCheck(xaAirOptStW10bJoinDiamondP(), "w10b-join-diamond-fix"),
    xaAirOptStCheck(xaAirOptStW10bJoinLoopP(), "w10b-join-loop-fix"),
    xaAirOptStCheck(xaAirOptStW10bBadBackedgeP(), "w10b-bad-backedge-kept"),
    xaAirOptStCheck(xaAirOptStW10bSwapParamsP(), "w10b-swap-params-kept"),
    xaAirOptStCheck(al_bool((xaAirWproofSelftest() === null)), "w13c-wproof"),
    xaAirOptStCheck(xaWordLoopPostSelftest(), "word-loop-post-sound")
  ];
}

/** Run the AIR-H, AIR-L, and H-to-L optimizer regressions and report the count or failed labels. */
export function xaAirOptSelftest(): unknown {
  const hSrc = xaAirOptStHSrc();
  const hp = xaAirParseStr(hSrc);
  const hr = (al_truthy(xaAirErrP(hp)) ? hp : xaAirOptHMod(tail(hp)));
  const hmod = (al_truthy(xaAirErrP(hr)) ? null : tail(hr));
  const hver = ((hmod === null) ? [null, ["parse/opt error"]] : xaAirVerifyMod(hmod));
  const fnHf = ((hmod === null) ? null : xaAirOptStFindFn(hmod, "h_facts"));
  const fnHn = ((hmod === null) ? null : xaAirOptStFindFn(hmod, "h_refine_no_hoist"));
  const fnHc = ((hmod === null) ? null : xaAirOptStFindFn(hmod, "h_cfold_wrap"));
  const fnHk = ((hmod === null) ? null : xaAirOptStFindFn(hmod, "h_catch_keep"));
  const fnCl = ((hmod === null) ? null : xaAirOptStFindFn(hmod, "catch_leak"));
  const fnVs = ((hmod === null) ? null : xaAirOptStFindFn(hmod, "vec_subkind"));
  const fnEq = ((hmod === null) ? null : xaAirOptStFindFn(hmod, "h_eq_t_sym"));
  const fnInlc = ((hmod === null) ? null : xaAirOptStFindFn(hmod, "h_inl_caller"));
  const fnInls = ((hmod === null) ? null : xaAirOptStFindFn(hmod, "h_inl_self"));
  const fnInlio = ((hmod === null) ? null : xaAirOptStFindFn(hmod, "h_inl_cap_ok"));
  const fnInlrj = ((hmod === null) ? null : xaAirOptStFindFn(hmod, "h_inl_rej_multi"));
  const fnTcCaller = ((hmod === null) ? null : xaAirOptStFindFn(hmod, "h_tc_caller"));
  const fnTcSelfc = ((hmod === null) ? null : xaAirOptStFindFn(hmod, "h_tc_self_caller"));
  const fnFxshr = ((hmod === null) ? null : xaAirOptStFindFn(hmod, "h_fxshr_add_fix"));
  const fnRtf = ((hmod === null) ? null : xaAirOptStFindFn(hmod, "h_rt_facts"));
  const clHndInsts = (
    ((!(fnCl === null)) && (al_len(xaAirFnBlocks(fnCl)) >= 2n))
      ? xaAirBlkInsts(al_vec_ref(xaAirFnBlocks(fnCl), 1n))
      : null
  );
  const clHndChkKept = (
    al_bool((!(clHndInsts === null))) &&
    al_bool((xaAirOptStCountOpInsts(clHndInsts, 0n, al_len(clHndInsts), "h.check", 0n) === 1n))
  );
  const eqInsts = (
    ((!(fnEq === null)) && (al_len(xaAirFnBlocks(fnEq)) >= 1n))
      ? xaAirBlkInsts(al_vec_ref(xaAirFnBlocks(fnEq), 0n))
      : null
  );
  const refinedFlist = [["kind", "vec"], ["kind", "raw-f64-struct"]];
  const fxInst = ((fnHf === null) ? null : xaAirOptStFindInst(fnHf, "h.fx.add"));
  const consInst = ((fnHf === null) ? null : xaAirOptStFindInst(fnHf, "h.cons"));
  const vecInst = ((fnHf === null) ? null : xaAirOptStFindInst(fnHf, "h.vec.new"));
  const lSrc = xaAirOptStLSrc();
  const lp = xaAirParseStr(lSrc);
  const lr = (al_truthy(xaAirErrP(lp)) ? lp : xaAirOptLMod(tail(lp)));
  const lmod = (al_truthy(xaAirErrP(lr)) ? null : tail(lr));
  const lver = ((lmod === null) ? [null, ["parse/opt error"]] : xaAirVerifyMod(lmod));
  const fnLs = ((lmod === null) ? null : xaAirOptStFindFn(lmod, "l_sr_tag0"));
  const fnLc = ((lmod === null) ? null : xaAirOptStFindFn(lmod, "l_coalesce_ok"));
  const fnLb = ((lmod === null) ? null : xaAirOptStFindFn(lmod, "l_coalesce_barrier"));
  const fnLvc = ((lmod === null) ? null : xaAirOptStFindFn(lmod, "l_valbits_const"));
  const fnLud = ((lmod === null) ? null : xaAirOptStFindFn(lmod, "l_udivrem_sr"));
  const fnCbr = ((lmod === null) ? null : xaAirOptStFindFn(lmod, "l_cbr_select"));
  const fnCbk = ((lmod === null) ? null : xaAirOptStFindFn(lmod, "l_cbr_keep_multi"));
  const fnLtg = ((lmod === null) ? null : xaAirOptStFindFn(lmod, "l_tag_valbits_and7"));
  const fnLff = ((lmod === null) ? null : xaAirOptStFindFn(lmod, "l_f64_box_fwd"));
  const fnLfb = ((lmod === null) ? null : xaAirOptStFindFn(lmod, "l_f64_box_barrier"));
  const fnLss = ((lmod === null) ? null : xaAirOptStFindFn(lmod, "l_sar_shl_61"));
  const fnLsd = ((lmod === null) ? null : xaAirOptStFindFn(lmod, "l_sdivrem_sr"));
  const fnLms = ((lmod === null) ? null : xaAirOptStFindFn(lmod, "l_masked_shifts"));
  const fnLas = ((lmod === null) ? null : xaAirOptStFindFn(lmod, "l_add_sub_reassoc"));
  const fnLtc = ((lmod === null) ? null : xaAirOptStFindFn(lmod, "l_tag_cse_spred"));
  const fnGvh = ((hmod === null) ? null : xaAirOptStFindFn(hmod, "h_gvn_diamond"));
  const fnGvf = ((hmod === null) ? null : xaAirOptStFindFn(hmod, "h_gvn_false"));
  const fnGvg = ((lmod === null) ? null : xaAirOptStFindFn(lmod, "l_gvn_guard"));
  const fnGvs = ((lmod === null) ? null : xaAirOptStFindFn(lmod, "l_gvn_store"));
  const fnGva = ((lmod === null) ? null : xaAirOptStFindFn(lmod, "l_gvn_safepoint"));
  const fnGvi = ((lmod === null) ? null : xaAirOptStFindFn(lmod, "l_gvn_immutable"));
  const fnJtj = ((hmod === null) ? null : xaAirOptStFindFn(hmod, "h_jt_join"));
  const fnJtloop = ((hmod === null) ? null : xaAirOptStFindFn(hmod, "h_jt_loop"));
  const fnCrt = ((hmod === null) ? null : xaAirOptStFindFn(hmod, "h_caret_names"));
  const fnCcc = ((hmod === null) ? null : xaAirOptStFindFn(hmod, "h_cc_chain"));
  const fnEqf = ((hmod === null) ? null : xaAirOptStFindFn(hmod, "h_eq_facts"));
  const fnGvv = ((lmod === null) ? null : xaAirOptStFindFn(lmod, "l_gvn_valload"));
  const fnJtl = ((lmod === null) ? null : xaAirOptStFindFn(lmod, "l_jt_noparam"));
  const fnZb = ((lmod === null) ? null : xaAirOptStFindFn(lmod, "l_zext_cmp"));
  const fnInvp = ((lmod === null) ? null : xaAirOptStFindFn(lmod, "l_inv_bparam"));
  const fnMch = ((lmod === null) ? null : xaAirOptStFindFn(lmod, "l_merge_chain"));
  const fnMcs = ((lmod === null) ? null : xaAirOptStFindFn(lmod, "l_merge_cold_split"));
  const fnLenof = ((lmod === null) ? null : xaAirOptStFindFn(lmod, "l_sc_lenof_rename"));
  const lenofLd = ((fnLenof === null) ? null : xaAirOptStFindInst(fnLenof, "l.load"));
  const shlLvc = ((fnLvc === null) ? null : xaAirOptStFindInst(fnLvc, "l.shl"));
  const e2eSrc = "(def sum2 ((x fixnum)) (+ (fx+ x 10) 0)) (sum2 32)";
  const e2eH0 = xaAirLowerStr("opt_e2e", e2eSrc);
  const e2eH1 = (al_truthy(xaAirErrP(e2eH0)) ? e2eH0 : xaAirOptHMod(tail(e2eH0)));
  const e2eHv = (al_truthy(xaAirErrP(e2eH1)) ? [null, null] : xaAirVerifyMod(tail(e2eH1)));
  const e2eL0 = (al_truthy(xaAirErrP(e2eH1)) ? e2eH1 : xaAirH2lMod(tail(e2eH1)));
  const e2eL1 = (al_truthy(xaAirErrP(e2eL0)) ? e2eL0 : xaAirOptLMod(tail(e2eL0)));
  const e2eLv = (al_truthy(xaAirErrP(e2eL1)) ? [null, null] : xaAirVerifyMod(tail(e2eL1)));
  const fnSum2 = (al_truthy(xaAirErrP(e2eL1)) ? null : xaAirOptStFindFn(tail(e2eL1), "sum2"));
  const fnCapRej = xaAirOptStCapRejFn();
  const effResults = xaAirOptStUnprivEffResults();
  const hChecks = xaAirOptStHChecks(hver, fnHf, fxInst, consInst, vecInst, fnHn, fnHc, fnHk, fnCl, clHndChkKept, fnVs, refinedFlist, fnEq, eqInsts);
  const lChecks = xaAirOptStLStrengthChecks(lver, fnLs, fnLc, fnLb, fnLvc, shlLvc, fnLms, fnSum2, fnLud, fnCbr, fnCbk);
  const inlineChecks = xaAirOptStHInlineChecks(fnInlc, fnInlrj, fnFxshr, fnInls, fnInlio, fnCapRej, fnRtf, fnTcCaller, fnTcSelfc);
  const numericChecks = xaAirOptStLNumericChecks(fnLtg, fnLff, fnLfb, fnLss, fnLsd, fnLas, fnLtc);
  const edgeChecks = xaAirOptStEdgeChecks(fnGvh, fnGvf, fnGvg, fnGvs, fnGva, fnGvi, fnJtj, fnJtloop, fnCcc, fnEqf, fnGvv, fnJtl, fnCrt);
  const cfgChecks = xaAirOptStCfgChecks(fnZb, fnInvp, fnMch, fnMcs, lenofLd);
  const e2eChecks = xaAirOptStE2eChecks(e2eHv, e2eLv, effResults);
  const checks = append(
    hChecks,
    append(
      lChecks,
      append(
        inlineChecks,
        append(
          numericChecks,
          append(edgeChecks, append(cfgChecks, append(e2eChecks, xaAirOptStFfiMvChecks())))
        )
      )
    )
  );
  const fails = append(
    xaAirOptStCollectFails(append(checks, append(xaAirOptStLoopRp8c3Checks(), xaAirOptStW6cChecks())), null),
    append(
      xaAirOptLicmSelftest(),
      append(
        xaAirOptKbSelftest(),
        append(
          xaAirOptLoopSelftest(),
          append(
            xaAirOptLvSelftest(),
            append(xaAirSroaSelftest(), append(xaAirIpaSelftest(), xaAirOptStScanIvSelftest()))
          )
        )
      )
    )
  );
  if ((fails === null)) {
    return [true, "xa-air-opt-selftest", al_wrap((xaListLen(checks) + 2n))];
  } else {
    return [null, "xa-air-opt-selftest", fails];
  }
}

/** Self-test: both AIR-H and AIR-L optimizers preserve h.case arm target blocks and stay verifier-clean. */
// local
function xaAirOptStHcaseKeptP(): unknown {
  const src = "(air-module st_hcase (func f ((x val)) -> (val) (attrs (effects trap) (caps)) (block entry ((x val)) (= (r val) (h.case x (foo (b1)) (default (b2)))) (ret r)) (block b1 () (ret x)) (block b2 () (ret x))))";
  const pr = xaAirParseStr(src);
  const ho = (al_truthy(xaAirErrP(pr)) ? pr : xaAirOptHMod(tail(pr)));
  const hv = (al_truthy(xaAirErrP(ho)) ? [null, null] : xaAirVerifyMod(tail(ho)));
  const hfn = (al_truthy(xaAirErrP(ho)) ? null : xaAirOptStFindFn(tail(ho), "f"));
  const lo = (al_truthy(xaAirErrP(pr)) ? pr : xaAirOptLMod(tail(pr)));
  const lv = (al_truthy(xaAirErrP(lo)) ? [null, null] : xaAirVerifyMod(tail(lo)));
  const lfn = (al_truthy(xaAirErrP(lo)) ? null : xaAirOptStFindFn(tail(lo), "f"));
  return (
    (!(head(hv) === null))
      ? (
        (!(hfn === null))
          ? (
            (al_len(xaAirFnBlocks(hfn)) === 3n)
              ? (
                (!(head(lv) === null))
                  ? (
                    (!(lfn === null))
                      ? ((al_len(xaAirFnBlocks(lfn)) === 3n) ? xaAirIpa2SoundnessStP() : null)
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
 * Tests AIR-H fixnum-cmp complement + passthrough threading + first-inst read-only PRE, NaN safety for non-fixnum
 * comparisons, and AIR-L consecutive same-condition diamond fusion (all verified by xa-air-verify-mod).
 */
export function xaAirOptStW8OptP(): unknown {
  const hsrc = ("(air-module w8_h\n" + "  (func jt_pre ((s val ((kind string))) (i0 val (fix)) (n val (fix))) -> (val)\n" + "    (attrs (effects read trap))\n" + "    (block entry ((s val ((kind string))) (i0 val (fix)) (n val (fix)))\n" + "      (= (c1 b1) (h.lt i0 n))\n" + "      (br c1 and_2 els_1))\n" + "    (block and_2 ()\n" + "      (= (v2 val) (h.str.byte s i0))\n" + "      (= (v3 val) (h.const (i 59)))\n" + "      (= (c4 b1) (h.num.eq v2 v3))\n" + "      (br c4 thn_0 els_1))\n" + "    (block thn_0 ()\n" + "      (= (v5 val) (h.const (i 1)))\n" + "      (= (r5 val) (h.fx.add i0 v5))\n" + "      (jump ifj_3 r5))\n" + "    (block els_1 ()\n" + "      (jump ifj_3 i0))\n" + "    (block ifj_3 ((mr val))\n" + "      (= (c7 b1) (h.ge mr n))\n" + "      (br c7 thn_4 els_5))\n" + "    (block thn_4 ()\n" + "      (= (z val) (h.const (i 0)))\n" + "      (ret z))\n" + "    (block els_5 ()\n" + "      (= (v9 val) (h.str.byte s mr))\n" + "      (ret v9)))\n" + "  (func lift_chain ((flag b1) (x val (fix)) (y val (fix)) (n val (fix))) -> (val)\n" + "    (attrs (effects trap))\n" + "    (block entry ((flag b1) (x val (fix)) (y val (fix)) (n val (fix)))\n" + "      (br flag e1 p3))\n" + "    (block p3 () (jump b2 y))\n" + "    (block e1 ()\n" + "      (= (c0 b1) (h.lt x n))\n" + "      (br c0 p1 p2))\n" + "    (block p1 () (jump b x))\n" + "    (block p2 () (jump b y))\n" + "    (block b ((mr val))\n" + "      (= (cb b1) (h.ge mr n))\n" + "      (br cb (b2 mr) s))\n" + "    (block s () (ret mr))\n" + "    (block b2 ((k val))\n" + "      (= (c2 b1) (h.lt k n))\n" + "      (br c2 t2 (o2 k)))\n" + "    (block t2 () (ret x))\n" + "    (block o2 ((r val)) (ret r)))\n" + "  (func nan_safe ((a val) (b val)) -> (val)\n" + "    (attrs (effects trap))\n" + "    (block entry ((a val) (b val))\n" + "      (= (c1 b1) (h.lt a b))\n" + "      (br c1 t1 f1))\n" + "    (block t1 ()\n" + "      (= (r1 val) (h.const (i 1)))\n" + "      (ret r1))\n" + "    (block f1 ()\n" + "      (= (c2 b1) (h.ge a b))\n" + "      (br c2 t2 f2))\n" + "    (block t2 ()\n" + "      (= (r2 val) (h.const (i 2)))\n" + "      (ret r2))\n" + "    (block f2 ()\n" + "      (= (r3 val) (h.const (i 3)))\n" + "      (ret r3))))");
  const hp = xaAirParseStr(hsrc);
  const ho = (al_truthy(xaAirErrP(hp)) ? hp : xaAirOptHModOpts(tail(hp), true));
  const hv = (al_truthy(xaAirErrP(ho)) ? [null, null] : xaAirVerifyMod(tail(ho)));
  const fPre = (al_truthy(xaAirErrP(ho)) ? null : xaAirOptStFindFn(tail(ho), "jt_pre"));
  const fNan = (al_truthy(xaAirErrP(ho)) ? null : xaAirOptStFindFn(tail(ho), "nan_safe"));
  const lsrc = ("(air-module w8_l\n" + "  (func fuse_dia ((x val) (k i64)) -> (val)\n" + "    (attrs (effects read))\n" + "    (block entry ((x val) (k i64))\n" + "      (= (c1 b1) (l.eq k (i 104)))\n" + "      (br c1 h1 c1b))\n" + "    (block h1 ()\n" + "      (= (a1 val) (l.load (type val) x (i 19)))\n" + "      (jump j1 a1))\n" + "    (block c1b () (attrs cold)\n" + "      (= (b1 val) (l.load (type val) x (i 11)))\n" + "      (jump j1 b1))\n" + "    (block j1 ((p1 val))\n" + "      (= (k2 val) (h.const (i 2)))\n" + "      (= (c2 b1) (l.eq k (i 104)))\n" + "      (br c2 h2 c2b))\n" + "    (block h2 ()\n" + "      (= (a2 val) (l.load (type val) x (i 27)))\n" + "      (jump j2 a2))\n" + "    (block c2b () (attrs cold)\n" + "      (= (b2 val) (l.load (type val) k2 (i 0)))\n" + "      (jump j2 b2))\n" + "    (block j2 ((p2 val))\n" + "      (ret p1))))");
  const lp = xaAirParseStr(lsrc);
  const lo = (al_truthy(xaAirErrP(lp)) ? lp : xaAirOptLMod(tail(lp)));
  const lv = (al_truthy(xaAirErrP(lo)) ? [null, null] : xaAirVerifyMod(tail(lo)));
  const fFd = (al_truthy(xaAirErrP(lo)) ? null : xaAirOptStFindFn(tail(lo), "fuse_dia"));
  return (
    al_bool((!(hv === null))) &&
    (
      al_bool((!(head(hv) === null))) &&
      (
        al_bool((!(fPre === null))) &&
        (
          al_bool(((xaAirFnBlkidx(fPre).get("els_1") ?? null) === null)) &&
          (
            al_bool((xaListLen(xaAirBlkParams(al_vec_ref(xaAirFnBlocks(fPre), (xaAirFnBlkidx(fPre).get("els_5") ?? null)))) === 2n)) &&
            (
              al_bool((!(fNan === null))) &&
              (
                al_bool((xaAirOptStCountOp(fNan, "h.lt") === 1n)) &&
                (
                  al_bool((xaAirOptStCountOp(fNan, "h.ge") === 1n)) &&
                  (
                    al_bool((!(lv === null))) &&
                    (
                      al_bool((!(head(lv) === null))) &&
                      (
                        al_bool((!(fFd === null))) &&
                        (
                          al_bool(((xaAirFnBlkidx(fFd).get("j1") ?? null) === null)) &&
                          al_bool((xaAirOptStCountOp(fFd, "l.eq") === 1n))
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
 * Regression gate for AIR-L diamond fusion safety: every join parameter that is `ptr`-typed or carries a
 * non-droppable fact (`unique`, `young`), every arm that kills carried values (`h.arena.exit`, consuming
 * reuse), and every arm whose leading instruction is pinned (`h.refine`) must block fusion, keeping `j1`
 * alive and `xa-air-verify-mod` clean after `xa-air-opt-l-mod`.
 */
export function xaAirOptStW8FdGatesP(): unknown {
  const src = ("(air-module w8_fd_gates\n" + "  (func fd_arena ((x val) (y val) (k i64)) -> (val)\n" + "    (attrs (effects read write alloc move hp trap div))\n" + "    (block entry ((x val) (y val) (k i64))\n" + "      (h.arena.enter)\n" + "      (= (c1 b1) (l.eq k (i 104)))\n" + "      (br c1 h1 c1b))\n" + "    (block h1 ()\n" + "      (= (a1 val) (call.rt (sym rt_b_cons) x y))\n" + "      (jump j1 a1))\n" + "    (block c1b ()\n" + "      (= (b1 val) (call.rt (sym rt_b_cons) y x))\n" + "      (jump j1 b1))\n" + "    (block j1 ((p1 val))\n" + "      (= (k2 val) (h.const (i 2)))\n" + "      (= (c2 b1) (l.eq k (i 104)))\n" + "      (br c2 h2 c2b))\n" + "    (block h2 ()\n" + "      (= (v1 val) (l.load (type val) p1 (i 7)))\n" + "      (= (r1 val) (h.arena.exit v1))\n" + "      (jump j2 r1))\n" + "    (block c2b ()\n" + "      (= (v2 val) (l.load (type val) p1 (i 15)))\n" + "      (= (r2 val) (h.arena.exit k2))\n" + "      (jump j2 r2))\n" + "    (block j2 ((p2 val))\n" + "      (ret p2)))\n" + "  (func fd_ptr ((x val) (y val) (k i64)) -> (val)\n" + "    (attrs (effects read write alloc move hp trap div))\n" + "    (block entry ((x val) (y val) (k i64))\n" + "      (= (c1 b1) (l.eq k (i 104)))\n" + "      (br c1 h1 c1b))\n" + "    (block h1 ()\n" + "      (= (a1 ptr) (l.addr x))\n" + "      (jump j1 a1))\n" + "    (block c1b ()\n" + "      (= (b1 ptr) (l.addr y))\n" + "      (jump j1 b1))\n" + "    (block j1 ((p1 ptr))\n" + "      (= (k2 val) (h.const (i 2)))\n" + "      (= (c2 b1) (l.eq k (i 104)))\n" + "      (br c2 h2 c2b))\n" + "    (block h2 ()\n" + "      (= (v1 val) (l.load (type val) p1 (i 8)))\n" + "      (= (r1 val) (call.rt (sym rt_b_cons) v1 x))\n" + "      (jump j2 r1))\n" + "    (block c2b ()\n" + "      (= (v2 val) (l.load (type val) p1 (i 8)))\n" + "      (= (r2 val) (call.rt (sym rt_b_cons) v2 k2))\n" + "      (jump j2 r2))\n" + "    (block j2 ((p2 val))\n" + "      (ret p2)))\n" + "  (func fd_unique ((x val) (idx val (fix)) (k i64)) -> (val)\n" + "    (attrs (effects read write alloc move hp trap div))\n" + "    (block entry ((x val) (idx val (fix)) (k i64))\n" + "      (= (c1 b1) (l.eq k (i 104)))\n" + "      (br c1 h1 c1b))\n" + "    (block h1 ()\n" + "      (= (p0 ptr) (l.alloc (i 32) (i 8296)))\n" + "      (l.store (type i64) p0 (i 8) (i 2))\n" + "      (l.store (type val) p0 (i 16) x)\n" + "      (l.store (type val) p0 (i 24) x)\n" + "      (= (a1 val) (l.tag p0 (i 5)) (facts unique))\n" + "      (jump j1 a1))\n" + "    (block c1b ()\n" + "      (= (p0b ptr) (l.alloc (i 32) (i 8296)))\n" + "      (l.store (type i64) p0b (i 8) (i 2))\n" + "      (l.store (type val) p0b (i 16) x)\n" + "      (l.store (type val) p0b (i 24) idx)\n" + "      (= (b1 val) (l.tag p0b (i 5)) (facts unique))\n" + "      (jump j1 b1))\n" + "    (block j1 ((p1 val (unique)))\n" + "      (= (k2 val) (h.const (i 2)))\n" + "      (= (c2 b1) (l.eq k (i 104)))\n" + "      (br c2 h2 c2b))\n" + "    (block h2 ()\n" + "      (= (r1 val) (call.rt (sym rt_fbip_vec_set) p1 idx x) (reuse t))\n" + "      (jump j2 r1))\n" + "    (block c2b ()\n" + "      (= (r2 val) (l.load (type val) k2 (i 0)))\n" + "      (jump j2 r2))\n" + "    (block j2 ((p2 val))\n" + "      (ret p2)))\n" + "  (func fd_young ((x val) (y val) (k i64)) -> (val)\n" + "    (attrs (effects read write alloc move hp trap div))\n" + "    (block entry ((x val) (y val) (k i64))\n" + "      (= (c1 b1) (l.eq k (i 104)))\n" + "      (br c1 h1 c1b))\n" + "    (block h1 ()\n" + "      (= (p0 ptr) (l.alloc (i 24) (i 6152)))\n" + "      (l.store (type val) p0 (i 8) x)\n" + "      (l.store (type val) p0 (i 16) y)\n" + "      (= (a1 val) (l.tag p0 (i 1)) (facts young))\n" + "      (jump j1 a1))\n" + "    (block c1b ()\n" + "      (= (p0b ptr) (l.alloc (i 24) (i 6152)))\n" + "      (l.store (type val) p0b (i 8) y)\n" + "      (l.store (type val) p0b (i 16) x)\n" + "      (= (b1 val) (l.tag p0b (i 1)) (facts young))\n" + "      (jump j1 b1))\n" + "    (block j1 ((p1 val (young)))\n" + "      (= (k2 val) (h.const (i 2)))\n" + "      (= (c2 b1) (l.eq k (i 104)))\n" + "      (br c2 h2 c2b))\n" + "    (block h2 ()\n" + "      (= (r1 val) (call.rt (sym rt_b_cons) p1 x))\n" + "      (jump j2 r1))\n" + "    (block c2b ()\n" + "      (= (r2 val) (call.rt (sym rt_b_cons) p1 k2))\n" + "      (jump j2 r2))\n" + "    (block j2 ((p2 val))\n" + "      (ret p1)))\n" + "  (func fd_refine ((x val) (y val) (k i64)) -> (val)\n" + "    (attrs (effects read))\n" + "    (block entry ((x val) (y val) (k i64))\n" + "      (= (c1 b1) (l.eq k (i 104)))\n" + "      (br c1 h1 c1b))\n" + "    (block h1 ()\n" + "      (= (a1 val) (l.load (type val) x (i 19)))\n" + "      (jump j1 a1))\n" + "    (block c1b ()\n" + "      (= (b1 val) (l.load (type val) y (i 11)))\n" + "      (jump j1 b1))\n" + "    (block j1 ((p1 val))\n" + "      (= (k2 val) (h.const (i 2)))\n" + "      (= (c2 b1) (l.eq k (i 104)))\n" + "      (br c2 h2 c2b))\n" + "    (block h2 ()\n" + "      (= (r1 val) (h.refine p1 (tag 0)))\n" + "      (jump j2 r1))\n" + "    (block c2b ()\n" + "      (= (r2 val) (l.load (type val) k2 (i 0)))\n" + "      (jump j2 r2))\n" + "    (block j2 ((p2 val))\n" + "      (ret p2))))");
  const pr = xaAirParseStr(src);
  const pv = (al_truthy(xaAirErrP(pr)) ? [null, null] : xaAirVerifyMod(tail(pr)));
  const lo = (al_truthy(xaAirErrP(pr)) ? pr : xaAirOptLMod(tail(pr)));
  const lv = (al_truthy(xaAirErrP(lo)) ? [null, null] : xaAirVerifyMod(tail(lo)));
  const names = ["fd_arena", "fd_ptr", "fd_unique", "fd_young", "fd_refine"];
  return (
    (!(head(pv) === null))
      ? (
        (!al_truthy(xaAirErrP(lo)))
          ? ((!(head(lv) === null)) ? xaAirOptStW8FdJoinsKeptP(tail(lo), names) : null)
          : null
      )
      : null
  );
}

/** Confirms each named function still owns its unfused `j1` join block after the AIR-L pipeline ran. */
export function xaAirOptStW8FdJoinsKeptP(m: unknown, names: unknown): unknown {
  if ((names === null)) {
    return true;
  } else {
    const fn = xaAirOptStFindFn(m, head(names));
    if (((fn === null) || ((xaAirFnBlkidx(fn).get("j1") ?? null) === null))) {
      return null;
    } else {
      return xaAirOptStW8FdJoinsKeptP(m, tail(names));
    }
  }
}

/** Filters a list of self-test check outcomes to collect only non-nil failure names. */
export function xaAirOptStCollectFails(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaAirOptStCollectFails(tail(xs), ((head(xs) === null) ? acc : cons(head(xs), acc)));
  }
}

/**
 * rp8c3 loop-pass fixture: a tagged-IV vector loop with a safepoint (`rt_b_cons`) whose limit `n` is `(fix)` when
 * `nfix` holds and an unproven `val` (possibly a heap pointer) otherwise.
 */
export function xaAirOptStLpGcbSrc(fname: unknown, nfix: unknown): unknown {
  return ("  (func " + fname + " ((v val ((kind i64-vec))) (i val (fix)) (n val" + (al_truthy(nfix) ? " (fix)" : "") + ") (acc val (fix))) -> (val)\n" + "    (attrs (effects read write alloc move hp trap div noreturn) loop-opt)\n" + "    (block entry ((v val ((kind i64-vec))) (i val (fix)) (n val" + (al_truthy(nfix) ? " (fix)" : "") + ") (acc val (fix)))\n" + "      (jump (hdr i acc)))\n" + "    (block hdr ((bi val (fix)) (ba val (fix))) (attrs loop-header)\n" + "      (= (x i64) (l.val.bits bi))\n" + "      (= (lim i64) (l.val.bits n))\n" + "      (= (c b1) (l.lt x lim))\n" + "      (br c body done))\n" + "    (block body ()\n" + "      (= (x8 i64) (l.add x (i 8)))\n" + "      (= (nx val) (l.fix.word x8) (attr tag0 t))\n" + "      (= (ix i64) (l.sar x (i 3)))\n" + "      (= (ln i64) (l.load (type i64) v (i 3)))\n" + "      (= (ok b1) (l.ult ix ln))\n" + "      (br ok rd oob))\n" + "    (block rd ()\n" + "      (= (w i64) (l.loadx (type i64) v ix (i 8) (i 11)))\n" + "      (= (cc val) (call.rt (sym rt_b_cons) ba ba))\n" + "      (= (ws i64) (l.shl w (i 3)))\n" + "      (= (ab i64) (l.val.bits ba))\n" + "      (= (s i64) (l.add ab ws))\n" + "      (= (na val) (l.fix.word s) (attr tag0 t))\n" + "      (jump (hdr nx na)))\n" + "    (block oob () (attrs cold)\n" + "      (trap (sym bounds)))\n" + "    (block done ()\n" + "      (ret ba)))\n");
}

/**
 * rp8c3 loop-pass fixture: the header carries the vector `hv` and its length `hl` with a `(len-of hv)` fact, both
 * loop invariant, so the versioning dispatch block copies a `len-of` parameter fact.
 */
export function xaAirOptStLpLenofSrc(): unknown {
  return ("  (func lp_lenof ((v val ((kind i64-vec))) (i val (fix)) (n val (fix)) (acc val (fix))) -> (val)\n" + "    (attrs (effects read trap div noreturn) loop-opt)\n" + "    (block entry ((v val ((kind i64-vec))) (i val (fix)) (n val (fix)) (acc val (fix)))\n" + "      (= (l0 i64) (l.load (type i64) v (i 3)) (facts (len-of v)))\n" + "      (jump (hdr i acc v l0)))\n" + "    (block hdr ((bi val (fix)) (ba val (fix)) (hv val ((kind i64-vec))) (hl i64 ((len-of hv))))\n" + "      (attrs loop-header)\n" + "      (= (x i64) (l.val.bits bi))\n" + "      (= (lim i64) (l.val.bits n))\n" + "      (= (c b1) (l.lt x lim))\n" + "      (br c body done))\n" + "    (block body ()\n" + "      (= (x8 i64) (l.add x (i 8)))\n" + "      (= (nx val) (l.fix.word x8) (attr tag0 t))\n" + "      (= (ix i64) (l.sar x (i 3)))\n" + "      (= (ln i64) (l.load (type i64) hv (i 3)))\n" + "      (= (ok b1) (l.ult ix ln))\n" + "      (br ok rd oob))\n" + "    (block rd ()\n" + "      (= (w i64) (l.loadx (type i64) hv ix (i 8) (i 11)))\n" + "      (= (ws i64) (l.shl w (i 3)))\n" + "      (= (ab i64) (l.val.bits ba))\n" + "      (= (s i64) (l.add ab ws))\n" + "      (= (na val) (l.fix.word s) (attr tag0 t))\n" + "      (jump (hdr nx na hv hl)))\n" + "    (block oob () (attrs cold)\n" + "      (trap (sym bounds)))\n" + "    (block done ()\n" + "      (ret ba)))\n");
}

/** First block of `fn` whose name contains `part`, or nil. */
export function xaAirOptStBlkNamedLike(fn: unknown, part: unknown): unknown {
  return xaAirOptStBlkLikeLoop(xaAirFnBlocks(fn), 0n, al_len(xaAirFnBlocks(fn)), part);
}

/** Tail-recursive block loop backing xa-air-opt-st-blk-named-like. */
export function xaAirOptStBlkLikeLoop(blocks: unknown, i: unknown, n: unknown, part: unknown): unknown {
  if ((i >= n)) {
    return null;
  } else if ((stringFind(al_str(xaAirBlkName(al_vec_ref(blocks, i))), part, 0n) >= 0n)) {
    return al_vec_ref(blocks, i);
  } else {
    return xaAirOptStBlkLikeLoop(blocks, al_wrap((i + 1n)), n, part);
  }
}

/**
 * True when the BCE phase versions `lp_lenof` (before any cleanup) with a dispatch block whose length parameter's
 * `len-of` fact names the dispatch block's own vector parameter, not the header's `hv`.
 */
export function xaAirOptStLpLenofDispP(fn0: unknown): unknown {
  const f1 = ((fn0 === null) ? null : nth(0n, xaAirOptLoopPhase(sym("bce"), fn0, new Map(), 0n, 6n)));
  const d = ((f1 === null) ? null : xaAirOptStBlkNamedLike(f1, "_lvd"));
  const ps = ((d === null) ? null : xaAirBlkParams(d));
  return (
    al_bool((xaListLen(ps) === 4n)) &&
    (
      al_bool((!(al_equal(nth(0n, nth(2n, ps)), "hv")))) &&
      al_equal(nth(2n, nth(3n, ps)), [["len-of", nth(0n, nth(2n, ps))]])
    )
  );
}

/** True when every block-parameter `len-of` fact of `fn` names a value of its value table (no dangling referent). */
export function xaAirOptStParamLenofOkP(fn: unknown): unknown {
  return xaAirOptStParamLenofBlks(xaAirFnBlocks(fn), 0n, al_len(xaAirFnBlocks(fn)), xaAirFnValtbl(fn));
}

/** Tail-recursive block loop backing xa-air-opt-st-param-lenof-ok-p. */
export function xaAirOptStParamLenofBlks(blocks: unknown, i: unknown, n: unknown, vt: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else if ((!(al_truthy(xaAirOptStParamLenofPs(xaAirBlkParams(al_vec_ref(blocks, i)), vt))))) {
    return null;
  } else {
    return xaAirOptStParamLenofBlks(blocks, al_wrap((i + 1n)), n, vt);
  }
}

/** True when no parameter of the list has a `len-of` fact naming a value missing from `vt`. */
export function xaAirOptStParamLenofPs(ps: unknown, vt: unknown): unknown {
  if ((ps === null)) {
    return true;
  } else if (al_truthy(xaAirOptStDanglingLenofP(nth(2n, head(ps)), vt))) {
    return null;
  } else {
    return xaAirOptStParamLenofPs(tail(ps), vt);
  }
}

/** True when a fact list holds a `len-of` fact naming a value missing from `vt`. */
export function xaAirOptStDanglingLenofP(facts: unknown, vt: unknown): unknown {
  if ((!pairp(facts))) {
    return null;
  } else if ((pairp(head(facts)) &&
    al_equal(head(head(facts)), "len-of") &&
    (!(pairp((vt.get(nth(1n, head(facts))) ?? null)))))) {
    return true;
  } else {
    return xaAirOptStDanglingLenofP(tail(facts), vt);
  }
}

/**
 * rp8c3 regressions for the loop pass: no stale pre-GC pointer bits materialized at the loop entry across a loop
 * safepoint (with a `(fix)` positive control), and dispatch parameter `len-of` facts renamed to dispatch names and
 * never left dangling after the cleanup, with the transformed module verifier clean.
 */
export function xaAirOptStLoopRp8c3Checks(): unknown {
  const src = ("(air-module loop_rp8c3 (attrs privileged)\n" + xaAirOptStLpGcbSrc("lp_gcb_ptr", null) + xaAirOptStLpGcbSrc("lp_gcb_fix", true) + xaAirOptStLpLenofSrc() + ")\n");
  const pr = xaAirParseStr(src);
  const m0 = (al_truthy(xaAirErrP(pr)) ? null : tail(pr));
  const m = ((m0 === null) ? null : xaAirOptLoopMod(m0));
  const fp = ((m === null) ? null : xaAirOptStFindFn(m, "lp_gcb_ptr"));
  const ff = ((m === null) ? null : xaAirOptStFindFn(m, "lp_gcb_fix"));
  const fl = ((m === null) ? null : xaAirOptStFindFn(m, "lp_lenof"));
  return [
    xaAirOptStCheck((al_truthy(m0) ? head(xaAirVerifyModOpts(m0, true)) : null), "loop-rp8c3-fixture-verify"),
    xaAirOptStCheck((al_truthy(m) ? head(xaAirVerifyModOpts(m, true)) : null), "loop-rp8c3-out-verify"),
    xaAirOptStCheck((al_truthy(fp) ? al_eq(fp, xaAirOptStFindFn(m0, "lp_gcb_ptr")) : null), "loop-valbits-ptr-not-materialized"),
    xaAirOptStCheck((al_truthy(ff) ? al_bool((!(xaAirOptStBlkNamedLike(ff, "_lf") === null))) : null), "loop-valbits-fix-versioned"),
    xaAirOptStCheck((al_truthy(m0) ? xaAirOptStLpLenofDispP(xaAirOptStFindFn(m0, "lp_lenof")) : null), "loop-disp-lenof-renamed"),
    xaAirOptStCheck((
      al_truthy(fl)
        ? ((!(xaAirOptStBlkNamedLike(fl, "_lf") === null)) ? xaAirOptStParamLenofOkP(fl) : null)
        : null
    ), "loop-lenof-versioned-no-dangling")
  ];
}

/** Returns the target block name of arm `arm-i` (1=true, 2=false) of a `br` terminator in `bname`, or nil. */
// local
function xaAirOptStBrArmTarget(fn: unknown, bname: unknown, armI: bigint): unknown {
  const b = (xaAirFnBlkidx(fn).get(bname) ?? null);
  if ((b === null)) {
    return null;
  } else {
    const term = xaAirBlkTerm(al_vec_ref(xaAirFnBlocks(fn), b));
    if (((!(term === null)) &&
      al_equal(al_str(xaAirTermOp(term)), "br") &&
      al_eq(xaAirVOpTag(nth(armI, xaAirTermArgs(term))), sym("blk-ref")))) {
      return xaAirVOpArg1(nth(armI, xaAirTermArgs(term)));
    } else {
      return null;
    }
  }
}

/**
 * Regression tests for W6-C soundness fixes: signed-negative unsigned-cmp edge bounds and AIR-L jump-threading
 * purity (`l.load.vol`, `l.store`, `l.sdiv`) and join-parameter dominance checks.
 */
// local
function xaAirOptStW6cChecks(): unknown {
  const src = ("(air-module w6c_sound (attrs privileged)\n" + "  (func l_dp_ult_neg_no ((a i64) (b i64)) -> (i64)\n" + "    (block entry ((a i64) (b i64))\n" + "      (= (c1 b1) (l.ge b (i -5)))\n" + "      (br c1 chk_hi bad))\n" + "    (block chk_hi () (= (c2 b1) (l.le b (i 10))) (br c2 chk_u bad))\n" + "    (block chk_u () (= (cu b1) (l.ult a b)) (br cu inner bad))\n" + "    (block inner () (= (ca b1) (l.lt a (i 10))) (br ca ok bad))\n" + "    (block ok () (ret (i 1))) (block bad () (ret (i 0))))\n" + "  (func l_jt_vol_no ((p ptr) (x i64) (f2 b1)) -> (i64)\n" + "    (attrs (effects read sync))\n" + "    (block entry ((p ptr) (x i64) (f2 b1)) (= (f1 b1) (l.ge x (i 10))) (br f1 pa pb))\n" + "    (block pa () (br f2 out1 (j (i 0))))\n" + "    (block pb () (br f2 out2 (j (i -1))))\n" + "    (block out1 () (ret (i 10))) (block out2 () (ret (i 20)))\n" + "    (block j ((r i64)) (= (v i64) (l.load.vol (type i64) p (i 0))) (= (c b1) (l.ge r (i 0))) (br c pos neg))\n" + "    (block neg () (ret (i -1))) (block pos () (ret (i 1))))\n" + "  (func l_jt_store_no ((p ptr) (x i64) (f2 b1)) -> (i64)\n" + "    (attrs (effects write))\n" + "    (block entry ((p ptr) (x i64) (f2 b1)) (= (f1 b1) (l.ge x (i 10))) (br f1 pa pb))\n" + "    (block pa () (br f2 out1 (j (i 0))))\n" + "    (block pb () (br f2 out2 (j (i -1))))\n" + "    (block out1 () (ret (i 10))) (block out2 () (ret (i 20)))\n" + "    (block j ((r i64)) (l.store (type i64) p (i 0) (i 9)) (= (c b1) (l.ge r (i 0))) (br c pos neg))\n" + "    (block neg () (ret (i -1))) (block pos () (ret (i 1))))\n" + "  (func l_jt_trap_no ((x i64) (f2 b1)) -> (i64)\n" + "    (attrs (effects trap))\n" + "    (block entry ((x i64) (f2 b1)) (= (f1 b1) (l.ge x (i 10))) (br f1 pa pb))\n" + "    (block pa () (br f2 out1 (j (i 0))))\n" + "    (block pb () (br f2 out2 (j (i -1))))\n" + "    (block out1 () (ret (i 10))) (block out2 () (ret (i 20)))\n" + "    (block j ((r i64)) (= (q i64) (l.sdiv x r)) (= (c b1) (l.ge r (i 0))) (br c pos neg))\n" + "    (block neg () (ret (i -1))) (block pos () (ret (i 1))))\n" + "  (func l_jt_param_use_no ((x i64) (f2 b1)) -> (i64)\n" + "    (block entry ((x i64) (f2 b1)) (= (f1 b1) (l.ge x (i 10))) (br f1 pa pb))\n" + "    (block pa () (br f2 out1 (j (i 0))))\n" + "    (block pb () (br f2 out2 (j x)))\n" + "    (block out1 () (ret (i 10))) (block out2 () (ret (i 20)))\n" + "    (block j ((r i64)) (= (c b1) (l.ge r (i 0))) (br c pos neg))\n" + "    (block neg () (ret (i -1))) (block pos () (ret r)))\n" + "  (func l_jt_param_ok ((p ptr) (x i64) (f2 b1)) -> (i64)\n" + "    (attrs (effects write))\n" + "    (block entry ((p ptr) (x i64) (f2 b1)) (= (f1 b1) (l.ge x (i 10))) (br f1 pa pb))\n" + "    (block pa () (br f2 out1 (j (i 0))))\n" + "    (block pb () (br f2 out2 (j x)))\n" + "    (block out1 () (ret (i 10))) (block out2 () (ret (i 20)))\n" + "    (block j ((r i64)) (= (c b1) (l.ge r (i 0))) (br c pos neg))\n" + "    (block neg () (ret (i -1))) (block pos () (l.store (type i64) p (i 0) (i 7)) (ret (i 7)))))\n");
  const pr = xaAirParseStr(src);
  const m0 = (al_truthy(xaAirErrP(pr)) ? null : tail(pr));
  const r = ((m0 === null) ? null : xaAirOptLMod(m0));
  const m = (((r === null) || al_truthy(xaAirErrP(r))) ? null : tail(r));
  const fnUlt = ((m === null) ? null : xaAirOptStFindFn(m, "l_dp_ult_neg_no"));
  const fnVol = ((m === null) ? null : xaAirOptStFindFn(m, "l_jt_vol_no"));
  const fnSt = ((m === null) ? null : xaAirOptStFindFn(m, "l_jt_store_no"));
  const fnTr = ((m === null) ? null : xaAirOptStFindFn(m, "l_jt_trap_no"));
  const fnPu = ((m === null) ? null : xaAirOptStFindFn(m, "l_jt_param_use_no"));
  const fnOk = ((m === null) ? null : xaAirOptStFindFn(m, "l_jt_param_ok"));
  return [
    xaAirOptStCheck((al_truthy(m) ? head(xaAirVerifyModOpts(m, true)) : null), "w6c-sound-verify"),
    xaAirOptStCheck((al_truthy(fnUlt) ? al_bool((xaAirOptStCountOp(fnUlt, "l.lt") === 1n)) : null), "w6c-dp-ult-neg-no-fold"),
    xaAirOptStCheck((
      al_truthy(fnVol)
        ? (
          al_bool((xaAirOptStCountOp(fnVol, "l.load.vol") === 1n)) &&
          al_equal(xaAirOptStBrArmTarget(fnVol, "pa", 2n), "j")
        )
        : null
    ), "w6c-jt-vol-no-bypass"),
    xaAirOptStCheck((
      al_truthy(fnSt)
        ? (
          al_bool((xaAirOptStCountOp(fnSt, "l.store") === 1n)) &&
          al_equal(xaAirOptStBrArmTarget(fnSt, "pa", 2n), "j")
        )
        : null
    ), "w6c-jt-store-no-bypass"),
    xaAirOptStCheck((
      al_truthy(fnTr)
        ? (
          al_bool((xaAirOptStCountOp(fnTr, "l.sdiv") === 1n)) &&
          al_equal(xaAirOptStBrArmTarget(fnTr, "pa", 2n), "j")
        )
        : null
    ), "w6c-jt-trap-no-bypass"),
    xaAirOptStCheck((al_truthy(fnPu) ? al_equal(xaAirOptStBrArmTarget(fnPu, "pa", 2n), "j") : null), "w6c-jt-param-use-no-bypass"),
    xaAirOptStCheck((al_truthy(fnOk) ? al_equal(xaAirOptStBrArmTarget(fnOk, "pa", 2n), "pos") : null), "w6c-jt-param-ok-threaded"),
    xaAirOptStR1BrsCheck()
  ];
}

/** True when `v` has a `(kind strbuf)` fact in `valtbl`. */
// local
function xaAirSbbStrbufP(v: unknown, valtbl: unknown): unknown {
  return xaAirSbbHasKindP(xaAirVValFacts(v, valtbl), "strbuf");
}

// local
function xaAirSbbHasKindP(fs: unknown, k: unknown): unknown {
  if ((fs === null)) {
    return null;
  } else if ((pairp(head(fs)) &&
    al_equal(al_str(head(head(fs))), "kind") &&
    pairp(tail(head(fs))) &&
    al_equal(al_str(nth(1n, head(fs))), k))) {
    return true;
  } else {
    return xaAirSbbHasKindP(tail(fs), k);
  }
}

/**
 * Parse cap-check block `cblk`: `(l.load i64 sb 3)`, `(l.load i64 sb 11)`, `(l.add ln A)`, `(l.ule nx cp)`, `(br ok F G)`.
 * Returns `(vec c-id sb ln cp A f-id g-nm nx ok)` or nil.
 */
// local
function xaAirSbbMatchCap(cblk: unknown, blkidx: unknown, valtbl: unknown, needSbP: unknown): unknown {
  const insts = xaAirBlkInsts(cblk);
  const tm = xaAirBlkTerm(cblk);
  if (((!(al_len(insts) === 4n)) || (tm === null) || (!(al_equal(al_str(xaAirTermOp(tm)), "br"))))) {
    return null;
  } else {
    const i0 = al_vec_ref(insts, 0n);
    const i1 = al_vec_ref(insts, 1n);
    const i2 = al_vec_ref(insts, 2n);
    const i3 = al_vec_ref(insts, 3n);
    const a0 = xaAirInstArgs(i0);
    const a1 = xaAirInstArgs(i1);
    const a2 = xaAirInstArgs(i2);
    const a3 = xaAirInstArgs(i3);
    const d0 = xaAirInstDsts(i0);
    const d1 = xaAirInstDsts(i1);
    const d2 = xaAirInstDsts(i2);
    const d3 = xaAirInstDsts(i3);
    const tas = xaAirTermArgs(tm);
    if ((!(al_equal(al_str(xaAirInstOp(i0)), "l.load") &&
      al_equal(al_str(xaAirInstOp(i1)), "l.load") &&
      al_equal(al_str(xaAirInstOp(i2)), "l.add") &&
      al_equal(al_str(xaAirInstOp(i3)), "l.ule") &&
      pairp(d0) &&
      pairp(d1) &&
      pairp(d2) &&
      pairp(d3) &&
      (xaListLen(a0) === 3n) &&
      (xaListLen(a1) === 3n) &&
      (xaListLen(a2) === 2n) &&
      (xaListLen(a3) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, a0)), sym("imm-type")) &&
      al_equal(al_str(xaAirVOpArg1(nth(0n, a0))), "i64") &&
      al_eq(xaAirVOpTag(nth(0n, a1)), sym("imm-type")) &&
      al_equal(al_str(xaAirVOpArg1(nth(0n, a1))), "i64") &&
      al_eq(xaAirVOpTag(nth(1n, a0)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(2n, a0)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(2n, a0)), 3n) &&
      al_eq(xaAirVOpTag(nth(1n, a1)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(2n, a1)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(2n, a1)), 11n) &&
      al_equal(xaAirVOpArg1(nth(1n, a0)), xaAirVOpArg1(nth(1n, a1))) &&
      ((!al_truthy(needSbP)) || al_truthy(xaAirSbbStrbufP(xaAirVOpArg1(nth(1n, a0)), valtbl))) &&
      al_eq(xaAirVOpTag(nth(0n, a2)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, a2)), xaAirVDstName(head(d0))) &&
      al_eq(xaAirVOpTag(nth(1n, a2)), sym("imm-i")) &&
      numberp(xaAirVOpArg1(nth(1n, a2))) &&
      al_eq(xaAirVOpTag(nth(0n, a3)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, a3)), xaAirVDstName(head(d2))) &&
      al_eq(xaAirVOpTag(nth(1n, a3)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(1n, a3)), xaAirVDstName(head(d1))) &&
      (xaListLen(tas) === 3n) &&
      al_eq(xaAirVOpTag(nth(0n, tas)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, tas)), xaAirVDstName(head(d3))) &&
      al_eq(xaAirVOpTag(nth(1n, tas)), sym("blk-ref")) &&
      (xaAirVOpArg2(nth(1n, tas)) === null) &&
      al_eq(xaAirVOpTag(nth(2n, tas)), sym("blk-ref")) &&
      (xaAirVOpArg2(nth(2n, tas)) === null)))) {
      return null;
    } else {
      const fid = (blkidx.get(xaAirVOpArg1(nth(1n, tas))) ?? null);
      const a = xaAirVOpArg1(nth(1n, a2));
      if (((!(fid === null)) && (a >= 1n) && (a <= 8n))) {
        return [
          xaAirBlkId(cblk),
          xaAirVOpArg1(nth(1n, a0)),
          xaAirVDstName(head(d0)),
          xaAirVDstName(head(d1)),
          a,
          fid,
          xaAirVOpArg1(nth(2n, tas)),
          xaAirVDstName(head(d2)),
          xaAirVDstName(head(d3))
        ];
      } else {
        return null;
      }
    }
  }
}

/** True when `v` has an immutable `(kind string)` fact in `valtbl` (cannot alias any mutable `!strbuf`). */
// local
function xaAirSbbImmStrP(v: unknown, valtbl: unknown): unknown {
  return xaAirOptLicmStrKindP(xaAirVValFacts(v, valtbl));
}

/** True when instruction `ins` uses no variable in `forbid` (map `name -> t`). */
// local
function xaAirSbbUsesNoneP(as: unknown, forbid: unknown): unknown {
  if ((as === null)) {
    return true;
  } else if ((al_eq(xaAirVOpTag(head(as)), sym("var")) && forbid.has(xaAirVOpArg1(head(as))))) {
    return null;
  } else {
    return xaAirSbbUsesNoneP(tail(as), forbid);
  }
}

/**
 * Parse fast-store block `fblk` matching `cap`: pure prep insts (never reading `sb`, `cap`'s defs `{ln, cp, nx, ok}`,
 * or `extra-forb`) + `(l.storex T sb ln 1 19 val)` + `ln1 = (l.add ln W)` + `(l.store i64 sb 3 ln1)` + `(jump J sb [(i 1)])`.
 */
// local
function xaAirSbbMatchFast(fblk: unknown, cap: unknown, blkidx: unknown, valtbl: unknown, extraForb: unknown): unknown {
  const sb = al_vec_ref(cap, 1n);
  const ln = al_vec_ref(cap, 2n);
  const f0 = ((extraForb === null) ? new Map() : extraForb);
  const forb = mapPut(mapPut(mapPut(mapPut(mapPut(f0, sb, true), ln, true), al_vec_ref(cap, 3n), true), al_vec_ref(cap, 7n), true), al_vec_ref(cap, 8n), true);
  const insts = xaAirBlkInsts(fblk);
  const n = al_len(insts);
  const tm = xaAirBlkTerm(fblk);
  if (((n < 3n) || (tm === null) || (!(al_equal(al_str(xaAirTermOp(tm)), "jump"))))) {
    return null;
  } else {
    const sx = al_vec_ref(insts, al_wrap((n - 3n)));
    const ad = al_vec_ref(insts, al_wrap((n - 2n)));
    const st = al_vec_ref(insts, al_wrap((n - 1n)));
    const sxa = xaAirInstArgs(sx);
    const ada = xaAirInstArgs(ad);
    const sta = xaAirInstArgs(st);
    const add = xaAirInstDsts(ad);
    const tas = xaAirTermArgs(tm);
    const jref = (
      (pairp(tas) && (tail(tas) === null) && al_eq(xaAirVOpTag(head(tas)), sym("blk-ref")))
        ? head(tas)
        : null
    );
    const jargs = ((jref === null) ? null : xaAirVOpArg2(jref));
    const jn = xaListLen(jargs);
    if ((!(al_equal(al_str(xaAirInstOp(sx)), "l.storex") &&
      (xaListLen(sxa) === 6n) &&
      al_eq(xaAirVOpTag(nth(1n, sxa)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(1n, sxa)), sb) &&
      al_eq(xaAirVOpTag(nth(2n, sxa)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(2n, sxa)), ln) &&
      al_eq(xaAirVOpTag(nth(3n, sxa)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(3n, sxa)), 1n) &&
      al_eq(xaAirVOpTag(nth(4n, sxa)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(4n, sxa)), 19n) &&
      al_truthy(xaAirSbbUsesNoneP([nth(5n, sxa)], forb)) &&
      al_equal(al_str(xaAirInstOp(ad)), "l.add") &&
      pairp(add) &&
      (xaListLen(ada) === 2n) &&
      al_eq(xaAirVOpTag(nth(0n, ada)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, ada)), ln) &&
      al_eq(xaAirVOpTag(nth(1n, ada)), sym("imm-i")) &&
      numberp(xaAirVOpArg1(nth(1n, ada))) &&
      al_equal(al_str(xaAirInstOp(st)), "l.store") &&
      (xaListLen(sta) === 4n) &&
      al_eq(xaAirVOpTag(nth(0n, sta)), sym("imm-type")) &&
      al_equal(al_str(xaAirVOpArg1(nth(0n, sta))), "i64") &&
      al_eq(xaAirVOpTag(nth(1n, sta)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(1n, sta)), sb) &&
      al_eq(xaAirVOpTag(nth(2n, sta)), sym("imm-i")) &&
      al_equal(xaAirVOpArg1(nth(2n, sta)), 3n) &&
      al_eq(xaAirVOpTag(nth(3n, sta)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(3n, sta)), xaAirVDstName(head(add))) &&
      (!(jref === null)) &&
      ((jn === 1n) || (jn === 2n)) &&
      al_eq(xaAirVOpTag(nth(0n, jargs)), sym("var")) &&
      al_equal(xaAirVOpArg1(nth(0n, jargs)), sb) &&
      ((jn === 1n) ||
        (al_eq(xaAirVOpTag(nth(1n, jargs)), sym("imm-i")) && al_equal(xaAirVOpArg1(nth(1n, jargs)), 1n))) &&
      al_truthy(xaAirSbbPureSliceP(insts, 0n, al_wrap((n - 3n)), forb, valtbl))))) {
      return null;
    } else {
      const jid = (blkidx.get(xaAirVOpArg1(jref)) ?? null);
      const w = xaAirVOpArg1(nth(1n, ada));
      if (((!(jid === null)) && (w >= 1n) && (w <= 8n))) {
        return [
          reverse(xaAirOptGvnPrefix(insts, 0n, al_wrap((n - 3n)), null)),
          sx,
          w,
          jid,
          al_bool((jn === 2n)),
          tm,
          xaAirVDstName(head(add))
        ];
      } else {
        return null;
      }
    }
  }
}

/**
 * True when every instruction in `insts[i..n)` is pure (or an `l.loadx` on an immutable `(kind string)` container
 * that can never alias a mutable `!strbuf`) and never references any variable in `forbid`.
 */
// local
function xaAirSbbPureSliceP(insts: readonly unknown[], i: bigint, n: bigint, forbid: unknown, valtbl: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const ins = al_vec_ref(insts, i);
    const op = al_str(xaAirInstOp(ins));
    const as = xaAirInstArgs(ins);
    const okOp = ((al_equal(op, "l.add") ||
      al_equal(op, "l.sub") ||
      al_equal(op, "l.mul") ||
      al_equal(op, "l.and") ||
      al_equal(op, "l.or") ||
      al_equal(op, "l.xor") ||
      al_equal(op, "l.shl") ||
      al_equal(op, "l.shr") ||
      al_equal(op, "l.sar") ||
      al_equal(op, "l.zext") ||
      al_equal(op, "l.sext") ||
      al_equal(op, "l.trunc") ||
      al_equal(op, "l.bswap") ||
      al_equal(op, "l.val.bits") ||
      al_equal(op, "l.fix.word") ||
      al_equal(op, "h.const")) ? true : ((al_equal(op, "l.loadx") &&
      pairp(as) &&
      pairp(tail(as)) &&
      al_eq(xaAirVOpTag(nth(1n, as)), sym("var")) &&
      (!(al_truthy(xaAirOptLicmTagP(xaAirInstAttrs(ins), "volatile")))) &&
      al_truthy(xaAirSbbImmStrP(xaAirVOpArg1(nth(1n, as)), valtbl))) ? true : null));
    if ((al_truthy(okOp) && al_truthy(xaAirSbbUsesNoneP(as, forbid)))) {
      return xaAirSbbPureSliceP(insts, al_wrap((i + 1n)), n, forbid, valtbl);
    } else {
      return null;
    }
  }
}

/**
 * Check if join block `jblk` (entered with `(sb [1])`) runs only pure / immutable-string work and ends by branching/jumping
 * to the next cap-check block `c2-id` on `sb-p`. Returns `(list j-id sb-p body-insts c2-id pwf-eq-or-nil)` or nil.
 */
// local
function xaAirSbbMatchJoin(jblk: unknown, pwfP: unknown, blkidx: unknown, valtbl: unknown, extraForb: unknown): unknown {
  const ps = xaAirBlkParams(jblk);
  const insts = xaAirBlkInsts(jblk);
  const n = al_len(insts);
  const tm = xaAirBlkTerm(jblk);
  if (((tm === null) || (!(xaListLen(ps) === (al_truthy(pwfP) ? 2n : 1n))))) {
    return null;
  } else {
    const sbP = xaAirVDstName(nth(0n, ps));
    const pwfNm = (al_truthy(pwfP) ? xaAirVDstName(nth(1n, ps)) : null);
    const f0 = ((extraForb === null) ? new Map() : extraForb);
    const forb = ((pwfNm === null) ? mapPut(f0, sbP, true) : mapPut(mapPut(f0, sbP, true), pwfNm, true));
    const top = al_str(xaAirTermOp(tm));
    const tas = xaAirTermArgs(tm);
    if ((al_truthy(pwfP) &&
      al_equal(top, "br") &&
      (n >= 1n) &&
      (xaListLen(tas) === 3n) &&
      al_eq(xaAirVOpTag(nth(0n, tas)), sym("var")) &&
      al_eq(xaAirVOpTag(nth(2n, tas)), sym("blk-ref")) &&
      (xaAirVOpArg2(nth(2n, tas)) === null))) {
      const last = al_vec_ref(insts, al_wrap((n - 1n)));
      const la = xaAirInstArgs(last);
      const ld = xaAirInstDsts(last);
      const c2id = (blkidx.get(xaAirVOpArg1(nth(2n, tas))) ?? null);
      if (((!(c2id === null)) &&
        al_equal(al_str(xaAirInstOp(last)), "l.eq") &&
        pairp(ld) &&
        al_equal(xaAirVDstName(head(ld)), xaAirVOpArg1(nth(0n, tas))) &&
        (xaListLen(la) === 2n) &&
        al_eq(xaAirVOpTag(nth(0n, la)), sym("var")) &&
        al_equal(xaAirVOpArg1(nth(0n, la)), pwfNm) &&
        al_eq(xaAirVOpTag(nth(1n, la)), sym("imm-i")) &&
        al_equal(xaAirVOpArg1(nth(1n, la)), 0n) &&
        al_truthy(xaAirSbbPureSliceP(insts, 0n, al_wrap((n - 1n)), forb, valtbl)))) {
        return [
          xaAirBlkId(jblk),
          sbP,
          reverse(xaAirOptGvnPrefix(insts, 0n, al_wrap((n - 1n)), null)),
          c2id,
          xaAirVDstName(head(ld)),
          pwfNm
        ];
      } else {
        return null;
      }
    } else if ((al_equal(top, "jump") &&
      (xaListLen(tas) === 1n) &&
      al_eq(xaAirVOpTag(head(tas)), sym("blk-ref")) &&
      (xaAirVOpArg2(head(tas)) === null) &&
      al_truthy(xaAirSbbPureSliceP(insts, 0n, n, forb, valtbl)))) {
      const c2id = (blkidx.get(xaAirVOpArg1(head(tas))) ?? null);
      if ((c2id === null)) {
        return null;
      } else {
        return [xaAirBlkId(jblk), sbP, reverse(xaAirOptGvnPrefix(insts, 0n, n, null)), c2id, null, pwfNm];
      }
    } else {
      return null;
    }
  }
}

/** Collect a chain of `strbuf-push-*!` sites starting at `c0-id`: list of `(list cap-v fast-v join-or-nil)` (max 16). */
// local
function xaAirSbbChain(cid: unknown, expSb: unknown, blocks: unknown, blkidx: unknown, predCnt: unknown, valtbl: unknown, cforb: unknown, seen: unknown, rem: bigint, acc: unknown): unknown {
  if (((rem <= 0n) || seen.has(cid))) {
    return reverse(acc);
  } else {
    const cap = xaAirSbbMatchCap(al_vec_ref(blocks, cid), blkidx, valtbl, al_bool((expSb === null)));
    if (((cap === null) || ((!(expSb === null)) && (!(al_equal(al_vec_ref(cap, 1n), expSb)))))) {
      return reverse(acc);
    } else {
      const fid = al_vec_ref(cap, 5n);
      const cf1 = mapPut(mapPut(((cforb === null) ? new Map() : cforb), al_vec_ref(cap, 7n), true), al_vec_ref(cap, 8n), true);
      const cf2 = (
        (expSb === null)
          ? cf1
          : mapPut(mapPut(cf1, al_vec_ref(cap, 2n), true), al_vec_ref(cap, 3n), true)
      );
      const fst = (
        al_equal((predCnt.get(fid) ?? null), 1n)
          ? xaAirSbbMatchFast(al_vec_ref(blocks, fid), cap, blkidx, valtbl, cf2)
          : null
      );
      if ((fst === null)) {
        return reverse(acc);
      } else {
        const jid = al_vec_ref(fst, 3n);
        const cf3 = mapPut(cf2, al_vec_ref(fst, 6n), true);
        const jn = (
          (rem > 1n)
            ? xaAirSbbMatchJoin(al_vec_ref(blocks, jid), al_vec_ref(fst, 4n), blkidx, valtbl, cf3)
            : null
        );
        if ((jn === null)) {
          return reverse(cons([cap, fst, null], acc));
        } else {
          const c2 = nth(3n, jn);
          if ((xaAirSbbMatchCap(al_vec_ref(blocks, c2), blkidx, valtbl, null) === null)) {
            return reverse(cons([cap, fst, null], acc));
          } else {
            return xaAirSbbChain(c2, nth(1n, jn), blocks, blkidx, predCnt, valtbl, cf3, mapPut(seen, cid, true), al_wrap((rem - 1n)), cons([cap, fst, jn], acc));
          }
        }
      }
    }
  }
}

/** Add all defs from instruction list `is` into set `m`. */
// local
function xaAirSbbAddDefs(is: unknown, m: unknown): unknown {
  if ((is === null)) {
    return m;
  } else {
    const ds = xaAirInstDsts(head(is));
    return xaAirSbbAddDefs(tail(is), (pairp(ds) ? mapPut(m, xaAirVDstName(head(ds)), true) : m));
  }
}

/**
 * Collect internal block IDs (`F_j`, intermediate `J_j`, and bypassed `C_{j+1}`/`G_{j+1}`/`pwf-cold` blocks strictly
 * before `J_k`) and internal defined SSA vars of chain `ch`.
 */
// local
function xaAirSbbAddCold(blk: unknown, blkidx: unknown, bset: unknown, depth: bigint): unknown {
  if (((depth <= 0n) || (blk === null))) {
    return bset;
  } else {
    const id = xaAirBlkId(blk);
    if (bset.has(id)) {
      return bset;
    } else {
      const b1 = mapPut(bset, id, true);
      const tm = xaAirBlkTerm(blk);
      const op = ((tm === null) ? "" : al_str(xaAirTermOp(tm)));
      const tas = ((tm === null) ? null : xaAirTermArgs(tm));
      if (((al_equal(op, "jump") || al_equal(op, "br")) && pairp(tas))) {
        return xaAirSbbAddColdRefs(tas, blkidx, b1, al_wrap((depth - 1n)));
      } else {
        return b1;
      }
    }
  }
}

// local
function xaAirSbbAddColdRefs(tas: unknown, blkidx: unknown, bset: unknown, depth: bigint): unknown {
  if ((tas === null)) {
    return bset;
  } else {
    const a = head(tas);
    const tid = (al_eq(xaAirVOpTag(a), sym("blk-ref")) ? (blkidx.get(xaAirVOpArg1(a)) ?? null) : null);
    return xaAirSbbAddColdRefs(tail(tas), blkidx, (((tid === null) || bset.has(tid)) ? bset : mapPut(bset, tid, true)), depth);
  }
}

// local
function xaAirSbbChainSets(ch: unknown, blocks: unknown, blkidx: unknown, bset: unknown, dset: unknown, firstP: unknown): unknown {
  if ((ch === null)) {
    return cons(bset, dset);
  } else {
    const e = head(ch);
    const cap = nth(0n, e);
    const fst = nth(1n, e);
    const jn = nth(2n, e);
    const b1 = mapPut(bset, al_vec_ref(cap, 5n), true);
    const d0 = mapPut(mapPut(mapPut(dset, al_vec_ref(fst, 6n), true), al_vec_ref(cap, 7n), true), al_vec_ref(cap, 8n), true);
    const d0b = (
      al_truthy(firstP)
        ? d0
        : mapPut(mapPut(d0, al_vec_ref(cap, 2n), true), al_vec_ref(cap, 3n), true)
    );
    const d1 = xaAirSbbAddDefs(al_vec_ref(fst, 0n), d0b);
    if (((jn === null) || (tail(ch) === null))) {
      return xaAirSbbChainSets(tail(ch), blocks, blkidx, b1, d1, null);
    } else {
      const jid = nth(0n, jn);
      const jblk = al_vec_ref(blocks, jid);
      const jtm = xaAirBlkTerm(jblk);
      const jtas = ((jtm === null) ? null : xaAirTermArgs(jtm));
      const pwfId = (
        (al_equal(al_str(xaAirTermOp(jtm)), "br") &&
          (xaListLen(jtas) === 3n) &&
          al_eq(xaAirVOpTag(nth(1n, jtas)), sym("blk-ref")))
          ? (blkidx.get(xaAirVOpArg1(nth(1n, jtas))) ?? null)
          : null
      );
      const c2 = nth(0n, head(tail(ch)));
      const c2id = al_vec_ref(c2, 0n);
      const g2id = (blkidx.get(al_vec_ref(c2, 6n)) ?? null);
      const b2 = mapPut(mapPut(b1, jid, true), c2id, true);
      const b3 = ((g2id === null) ? b2 : mapPut(b2, g2id, true));
      const b4 = ((pwfId === null) ? b3 : xaAirSbbAddCold(al_vec_ref(blocks, pwfId), blkidx, b3, 2n));
      const peq = nth(4n, jn);
      const pnm = nth(5n, jn);
      const d1b = mapPut(d1, nth(1n, jn), true);
      const d1c = ((pnm === null) ? d1b : mapPut(d1b, pnm, true));
      const d2 = xaAirSbbAddDefs(nth(2n, jn), ((peq === null) ? d1c : mapPut(d1c, peq, true)));
      return xaAirSbbChainSets(tail(ch), blocks, blkidx, b4, d2, null);
    }
  }
}

/** Clone instruction list `is` with fresh `valtbl`-checked destination names and operand map `vm`; returns `(list rev-insts vm1 taken1)`. */
// local
function xaAirSbbCloneInsts(is: unknown, pfx: unknown, vm: unknown, valtbl: unknown, taken: unknown, acc: unknown): unknown {
  if ((is === null)) {
    return [acc, vm, taken];
  } else {
    const ins = head(is);
    const ds = xaAirInstDsts(ins);
    const nargs = xaAirOptSubstOps(xaAirInstArgs(ins), vm, null);
    const hasD = (pairp(ds) && al_bool((tail(ds) === null)));
    const onm = (al_truthy(hasD) ? xaAirVDstName(head(ds)) : null);
    const nnm = (al_truthy(hasD) ? xaAirOptLoopFreshBlk((pfx + onm), "_", 0n, valtbl, taken) : null);
    const tk1 = (al_truthy(hasD) ? mapPut(taken, nnm, true) : taken);
    const nds = (al_truthy(hasD) ? [[nnm, xaAirVDstType(head(ds))]] : ds);
    const nins = xaAirMkInst(
      nds,
      xaAirInstOp(ins),
      nargs,
      xaAirInstFacts(ins),
      xaAirInstSrc(ins),
      xaAirInstAttrs(ins)
    );
    return xaAirSbbCloneInsts(tail(is), pfx, (al_truthy(hasD) ? mapPut(vm, onm, [sym("var"), nnm]) : vm), valtbl, tk1, cons(nins, acc));
  }
}

/** Build fused block instructions for chain `ch` using base `(sb, ln)` and byte offset `off`; returns `(vec rev-insts off need last-term taken)`. */
// local
function xaAirSbbBuildBody(ch: unknown, sb: unknown, ln: unknown, off: bigint, need: bigint, pfx: unknown, vm: unknown, valtbl: unknown, taken: unknown, acc: unknown): unknown {
  const e = head(ch);
  const cap = nth(0n, e);
  const fst = nth(1n, e);
  const jn = nth(2n, e);
  const cl1 = xaAirSbbCloneInsts(al_vec_ref(fst, 0n), pfx, vm, valtbl, taken, acc);
  const vm1 = nth(1n, cl1);
  const tk1 = nth(2n, cl1);
  const sx = al_vec_ref(fst, 1n);
  const sxa = xaAirInstArgs(sx);
  const vop = head(xaAirOptSubstOps([nth(5n, sxa)], vm1, null));
  const nsx = xaAirMkInst(
    null,
    "l.storex",
    [
      nth(0n, sxa),
      [sym("var"), sb],
      [sym("var"), ln],
      [sym("imm-i"), 1n],
      [sym("imm-i"), al_wrap((19n + off))],
      vop
    ],
    xaAirInstFacts(sx),
    xaAirInstSrc(sx),
    xaAirInstAttrs(sx)
  );
  const a = al_vec_ref(cap, 4n);
  const w = al_vec_ref(fst, 2n);
  const need1 = (() => {
    const c = al_wrap((off + a));
    if ((c > need)) {
      return c;
    } else {
      return need;
    }
  })();
  const off1 = al_wrap((off + w));
  const acc1 = cons(nsx, nth(0n, cl1));
  if ((tail(ch) === null)) {
    const lnEnd = xaAirOptLoopFreshBlk((pfx + "ln_end"), "_", 0n, valtbl, tk1);
    const tk2 = mapPut(tk1, lnEnd, true);
    const iad = xaAirMkInst([[lnEnd, "i64"]], "l.add", [[sym("var"), ln], [sym("imm-i"), off1]], null, null, null);
    const ist = xaAirMkInst(
      null,
      "l.store",
      [[sym("imm-type"), "i64"], [sym("var"), sb], [sym("imm-i"), 3n], [sym("var"), lnEnd]],
      null,
      null,
      null
    );
    const ltm = al_vec_ref(fst, 5n);
    const jref = head(xaAirTermArgs(ltm));
    const njargs = xaAirOptSubstOps(xaAirVOpArg2(jref), vm1, null);
    const ntm = xaAirMkTerm(
      "jump",
      [[sym("blk-ref"), xaAirVOpArg1(jref), njargs]],
      xaAirTermSrc(ltm),
      xaAirTermAttrs(ltm)
    );
    return [cons(ist, cons(iad, acc1)), off1, need1, ntm, tk2];
  } else {
    const vm2 = mapPut(vm1, nth(1n, jn), [sym("var"), sb]);
    const cl2 = xaAirSbbCloneInsts(nth(2n, jn), pfx, vm2, valtbl, tk1, acc1);
    return xaAirSbbBuildBody(tail(ch), sb, ln, off1, need1, pfx, nth(1n, cl2), valtbl, nth(2n, cl2), nth(0n, cl2));
  }
}

/** Walk blocks `b..nb-1`, fusing every qualifying `strbuf-push-*!` chain of length >= 2. */
// local
function xaAirSbbScan(blocks: readonly unknown[], b: bigint, nb: bigint, blkidx: unknown, predCnt: unknown, valtbl: unknown, taken: unknown, skipM: unknown, edits: unknown, extra: unknown, seq: bigint): unknown {
  if ((b >= nb)) {
    return [edits, reverse(extra)];
  } else if (skipM.has(b)) {
    return xaAirSbbScan(blocks, al_wrap((b + 1n)), nb, blkidx, predCnt, valtbl, taken, skipM, edits, extra, seq);
  } else {
    const ch = xaAirSbbChain(b, null, blocks, blkidx, predCnt, valtbl, null, new Map(), 16n, null);
    if ((xaListLen(ch) < 2n)) {
      return xaAirSbbScan(blocks, al_wrap((b + 1n)), nb, blkidx, predCnt, valtbl, taken, skipM, edits, extra, seq);
    } else {
      const lastJid = al_vec_ref(nth(1n, head(reverse(ch))), 3n);
      const sets = xaAirSbbChainSets(ch, blocks, blkidx, mapPut(new Map(), b, true), new Map(), true);
      const bset = mapDel(head(sets), lastJid);
      if ((!(al_truthy(xaAirSbbNoEscapeP(blocks, 0n, nb, bset, tail(sets)))))) {
        return xaAirSbbScan(blocks, al_wrap((b + 1n)), nb, blkidx, predCnt, valtbl, taken, skipM, edits, extra, seq);
      } else {
        const c0 = nth(0n, head(ch));
        const sb = al_vec_ref(c0, 1n);
        const ln = al_vec_ref(c0, 2n);
        const cp = al_vec_ref(c0, 3n);
        const cblk = al_vec_ref(blocks, b);
        const cinsts = xaAirBlkInsts(cblk);
        const pfx = (xaAirOptLoopFreshBlk("sbb", "_", seq, valtbl, taken) + "_");
        const bfNm = xaAirOptLoopFreshBlk("sbb_f", "", seq, blkidx, taken);
        const bsNm = xaAirOptLoopFreshBlk("sbb_s", "", seq, blkidx, mapPut(taken, bfNm, true));
        const tk2 = mapPut(mapPut(taken, bfNm, true), bsNm, true);
        const bd = xaAirSbbBuildBody(ch, sb, ln, 0n, 0n, pfx, new Map(), valtbl, tk2, null);
        const need = al_vec_ref(bd, 2n);
        const tk3 = al_vec_ref(bd, 4n);
        const leNm = xaAirOptLoopFreshBlk((pfx + "le"), "_", 0n, valtbl, tk3);
        const rmNm = xaAirOptLoopFreshBlk((pfx + "rm"), "_", 0n, valtbl, mapPut(tk3, leNm, true));
        const okNm = xaAirOptLoopFreshBlk((pfx + "ok"), "_", 0n, valtbl, mapPut(mapPut(tk3, leNm, true), rmNm, true));
        const c1Nm = xaAirOptLoopFreshBlk(
          "sbb_c",
          "",
          seq,
          blkidx,
          mapPut(mapPut(mapPut(tk3, leNm, true), rmNm, true), okNm, true)
        );
        const tk4 = mapPut(mapPut(mapPut(mapPut(tk3, leNm, true), rmNm, true), okNm, true), c1Nm, true);
        const ncInsts = xaAirListToVec(
          [
            al_vec_ref(cinsts, 0n),
            al_vec_ref(cinsts, 1n),
            xaAirMkInst([[leNm, "b1"]], "l.ule", [[sym("var"), ln], [sym("var"), cp]], null, null, null)
          ]
        );
        const ncBlk = xaAirMkBlk(
          b,
          xaAirBlkName(cblk),
          xaAirBlkParams(cblk),
          ncInsts,
          xaAirMkTerm(
            "br",
            [[sym("var"), leNm], [sym("blk-ref"), c1Nm, null], [sym("blk-ref"), bsNm, null]],
            null,
            null
          ),
          xaAirBlkAttrs(cblk)
        );
        const c1Blk = xaAirMkBlk(
          -1n,
          c1Nm,
          null,
          xaAirListToVec(
            [
              xaAirMkInst([[rmNm, "i64"]], "l.sub", [[sym("var"), cp], [sym("var"), ln]], null, null, null),
              xaAirMkInst([[okNm, "b1"]], "l.ule", [[sym("imm-i"), need], [sym("var"), rmNm]], null, null, null)
            ]
          ),
          xaAirMkTerm(
            "br",
            [[sym("var"), okNm], [sym("blk-ref"), bfNm, null], [sym("blk-ref"), bsNm, null]],
            null,
            null
          ),
          null
        );
        const bfBlk = xaAirMkBlk(-1n, bfNm, null, xaAirListToVec(reverse(al_vec_ref(bd, 0n))), al_vec_ref(bd, 3n), null);
        const bsBlk = xaAirMkBlk(
          -1n,
          bsNm,
          null,
          xaAirListToVec([al_vec_ref(cinsts, 2n), al_vec_ref(cinsts, 3n)]),
          xaAirBlkTerm(cblk),
          ["cold"]
        );
        const skip1 = xaAirSbbMarkChain(ch, skipM);
        return xaAirSbbScan(blocks, al_wrap((b + 1n)), nb, blkidx, predCnt, valtbl, tk4, skip1, mapPut(edits, b, ncBlk), cons(bsBlk, cons(bfBlk, cons(c1Blk, extra))), al_wrap((seq + 1n)));
      }
    }
  }
}

// local
function xaAirSbbMarkChain(ch: unknown, m: unknown): unknown {
  if ((ch === null)) {
    return m;
  } else {
    return xaAirSbbMarkChain(tail(ch), mapPut(m, al_vec_ref(nth(0n, head(ch)), 0n), true));
  }
}

/** Public entry: Coalesce straight-line `strbuf-push-*!` chains on `-O2` functions. */
export function xaAirOptSbBatchFn(fn: unknown): unknown {
  const attrs = xaAirFnAttrs(fn);
  const blocks = xaAirFnBlocks(fn);
  const nb = al_len(blocks);
  if (((nb < 6n) ||
    al_truthy(xaAirVHasAttrP(attrs, "opt-size")) ||
    (!al_truthy(xaAirOptLoopEnabledP(fn))))) {
    return xaAirOptSar3CancelFn(fn);
  } else {
    const blkidx = xaAirFnBlkidx(fn);
    const valtbl = xaAirFnValtbl(fn);
    const predCnt = xaAirOptLDpPredCounts(blocks, 0n, nb, blkidx, new Map());
    const res = xaAirSbbScan(blocks, 0n, nb, blkidx, predCnt, valtbl, new Map(), new Map(), new Map(), null, 0n);
    const edits = nth(0n, res);
    const extra = nth(1n, res);
    if ((extra === null)) {
      return xaAirOptSar3CancelFn(fn);
    } else {
      const merged = xaAirOptHMergeBlks(blocks, 0n, nb, edits, null);
      return xaAirOptSar3CancelFn(xaAirOptDceFn(xaAirOptRebuildFn(fn, xaAirOptLAppendBlks(merged, 0n, nb, extra, null))));
    }
  }
}

/** Build a 3-site PWF chain AIR-L fixture whose intermediate join `j1` loads `(len-of vj1)` so chain fusion clones it. */
// local
function xaAirOptR496PwfSrc(): unknown {
  return ("(air-module r496_pwf (func f ((v0 val ((kind u8-vec))) (x val (fix))) -> (val) (attrs (effects read write alloc move hp trap div) loop-opt)\n" + "  (block h1 ((v0 val ((kind u8-vec))) (x val (fix)))\n" + "    (= (sb1 i64) (l.tc.load (type i64) (sym sandbox))) (= (c1 b1) (l.ne sb1 (i 2))) (br c1 w1 f1))\n" + "  (block w1 () (= (b1 i64) (l.val.bits v0)) (= (o1 i64) (l.sub b1 (i 5)))\n" + "    (= (ow1 i64) (call.rt (sym rt_w1d_vec_writable) o1)) (= (wc1 b1) (l.ne ow1 (i 0))) (br wc1 p1 f1))\n" + "  (block p1 () (= (z1 i8) (l.trunc (type i8) (i 1))) (l.store (type i8) v0 (i 11) z1) (jump j1 v0))\n" + "  (block f1 () (attrs cold) (= (r1 val) (call.rt (sym rt_fbip_u8_vec_set) v0 (i 0) x)) (jump j1 r1))\n" + "  (block j1 ((vj1 val)) (= (ln1 i64) (l.load (type i64) vj1 (i 3)) (facts (len-of vj1)))\n" + "    (= (sb2 i64) (l.tc.load (type i64) (sym sandbox))) (= (c2 b1) (l.ne sb2 (i 2))) (br c2 w2 f2))\n" + "  (block w2 () (= (b2 i64) (l.val.bits vj1)) (= (o2 i64) (l.sub b2 (i 5)))\n" + "    (= (ow2 i64) (call.rt (sym rt_w1d_vec_writable) o2)) (= (wc2 b1) (l.ne ow2 (i 0))) (br wc2 p2 f2))\n" + "  (block p2 () (= (t2 i8) (l.trunc (type i8) ln1)) (l.store (type i8) vj1 (i 12) t2) (jump j2 vj1))\n" + "  (block f2 () (attrs cold) (= (r2 val) (call.rt (sym rt_fbip_u8_vec_set) vj1 (i 8) x)) (jump j2 r2))\n" + "  (block j2 ((vj2 val)) (= (sb3 i64) (l.tc.load (type i64) (sym sandbox))) (= (c3 b1) (l.ne sb3 (i 2))) (br c3 w3 f3))\n" + "  (block w3 () (= (b3 i64) (l.val.bits vj2)) (= (o3 i64) (l.sub b3 (i 5)))\n" + "    (= (ow3 i64) (call.rt (sym rt_w1d_vec_writable) o3)) (= (wc3 b1) (l.ne ow3 (i 0))) (br wc3 p3 f3))\n" + "  (block p3 () (= (z3 i8) (l.trunc (type i8) (i 3))) (l.store (type i8) vj2 (i 13) z3) (jump j3 vj2))\n" + "  (block f3 () (attrs cold) (= (r3 val) (call.rt (sym rt_fbip_u8_vec_set) vj2 (i 16) x)) (jump j3 r3))\n" + "  (block j3 ((vj3 val)) (ret vj3))))\n");
}

/** True when every instruction `len-of` fact in `blocks[b..nb)` references a value present in `vt` and none names `bad`. */
// local
function xaAirOptR496InstLenofOkP(blocks: unknown, b: unknown, nb: unknown, vt: unknown, bad: unknown): unknown {
  if ((b >= nb)) {
    return true;
  } else {
    const insts = xaAirBlkInsts(al_vec_ref(blocks, b));
    const ok = xaAirOptR496InstsLenofOkP(insts, 0n, al_len(insts), vt, bad);
    if (al_truthy(ok)) {
      return xaAirOptR496InstLenofOkP(blocks, al_wrap((b + 1n)), nb, vt, bad);
    } else {
      return null;
    }
  }
}

/** Inner loop for `xa-air-opt-r496-inst-lenof-ok-p`. */
// local
function xaAirOptR496InstsLenofOkP(insts: unknown, i: unknown, n: unknown, vt: unknown, bad: unknown): unknown {
  if ((i >= n)) {
    return true;
  } else {
    const fs = xaAirInstFacts(al_vec_ref(insts, i));
    if (al_truthy(xaAirOptR496FactsOkP(fs, vt, bad))) {
      return xaAirOptR496InstsLenofOkP(insts, al_wrap((i + 1n)), n, vt, bad);
    } else {
      return null;
    }
  }
}

/** True when no `("len-of" v)` in `fs` is absent from `vt` or equals `bad`. */
// local
function xaAirOptR496FactsOkP(fs: unknown, vt: unknown, bad: unknown): unknown {
  if ((fs === null)) {
    return true;
  } else if ((pairp(head(fs)) && al_equal(al_str(head(head(fs))), "len-of") && pairp(tail(head(fs))))) {
    const vn = al_str(nth(1n, head(fs)));
    if ((al_equal(vn, bad) || ((vt.get(vn) ?? null) === null))) {
      return null;
    } else {
      return xaAirOptR496FactsOkP(tail(fs), vt, bad);
    }
  } else {
    return xaAirOptR496FactsOkP(tail(fs), vt, bad);
  }
}

/**
 * Regressions for 05712de25 AIR passes: (1) dom-prop must not alias raw-struct `vec` across `rt_b_vec_set` into `s104:`/`vl:`,
 * and (2) PWF straight-line store-chain fusion must rewrite `(len-of vj1)` facts on cloned instructions to `v0`.
 */
export function xaAirOptR496Selftest(): unknown {
  const sDp = ("(air-module r496_dp (func f ((v val ((kind vec))) (k val (fix)) (x val)) -> (i64)\n" + "  (attrs (effects write alloc trap) loop-opt)\n" + "  (block e ((v val ((kind vec))) (k val (fix)) (x val))\n" + "    (= (v2 val) (call.rt (sym rt_b_vec_set) v k x))\n" + "    (= (h2 i64) (l.load (type i64) v2 (i -5))) (= (sub2 i64) (l.and h2 (i 248)))\n" + "    (= (c b1) (l.eq sub2 (i 104))) (br c ok bad))\n" + "  (block ok () (= (l2 i64) (l.load (type i64) v2 (i 3))) (= (l1 i64) (l.load (type i64) v (i 3)))\n" + "    (= (sum i64) (l.add l2 l1)) (ret sum))\n" + "  (block bad () (attrs cold) (ret (i 0)))))\n");
  const pDp = xaAirParseStr(sDp);
  const fDp = (al_truthy(xaAirErrP(pDp)) ? null : xaAirOptLDomPropFn(head(xaAirModFuncs(tail(pDp)))));
  const dpOk = (al_bool((!(fDp === null))) && al_bool((xaAirOptStCountOp(fDp, "l.load") === 3n)));
  const pPw = xaAirParseStr(xaAirOptR496PwfSrc());
  const mPw = (al_truthy(xaAirErrP(pPw)) ? null : tail(pPw));
  const fPw0 = ((mPw === null) ? null : head(xaAirModFuncs(mPw)));
  const fPw = (
    (fPw0 === null)
      ? null
      : xaAirPwfRun(fPw0, xaAirFnBlocks(fPw0), al_len(xaAirFnBlocks(fPw0)), new Map())
  );
  const p1Blk = ((fPw === null) ? null : xaAirOptStBlkNamedLike(fPw, "p1"));
  const vrPw = ((fPw === null) ? null : xaAirVerifyModOpts(xaAirMkMod("r496_pwf", null, [fPw], null), true));
  const pwOk = (
    (!(fPw === null))
      ? (
        (!(p1Blk === null))
          ? (
            (al_len(xaAirBlkInsts(p1Blk)) >= 4n)
              ? (
                al_truthy(xaAirOptR496InstLenofOkP([p1Blk], 0n, 1n, xaAirFnValtbl(fPw), "vj1"))
                  ? (al_bool((!(vrPw === null))) && al_bool((!(head(vrPw) === null))))
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
  const pst = mapPut(mapPut(mapPut(mapPut(new Map(), "v0", cons(sym("f64"), "p0")), "v1", cons(sym("f64"), "p1")), "v2", cons(sym("f64"), "p0")), "v3", cons(sym("f64"), null));
  const pl2 = [cons(0n, "a"), cons(1n, "b")];
  const pl1 = [cons(0n, "a")];
  const ptwProvOk = (
    al_truthy(xaAirPtwCallArgsOkP(pl2, [[sym("var"), "v0"], [sym("var"), "v1"]], pst, sym("f64")))
      ? (
        (!(al_truthy(xaAirPtwCallArgsOkP(pl2, [[sym("var"), "v0"], [sym("var"), "v2"]], pst, sym("f64")))))
          ? (
            (!(al_truthy(xaAirPtwCallArgsOkP(pl2, [[sym("var"), "v0"], [sym("var"), "v3"]], pst, sym("f64")))))
              ? (
                al_truthy(xaAirPtwCallArgsOkP(pl1, [[sym("var"), "v3"]], pst, sym("f64")))
                  ? (
                    al_equal(xaAirPtwMeetVal(cons(sym("f64"), "p0"), cons(sym("f64"), "p1")), cons(sym("f64"), null)) &&
                    al_equal(xaAirPtwMeetVal(cons(sym("f64"), "p0"), cons(sym("f64"), "p0")), cons(sym("f64"), "p0"))
                  )
                  : null
              )
              : null
          )
          : null
      )
      : null
  );
  const sRg = ("(air-module c3_sl_retguard\n" + "  (func lp_any ((x val) (n i64)) -> (val) (attrs (effects div) loop-opt)\n" + "    (block e ((x val) (n i64)) (jump (h x n)))\n" + "    (block h ((px val) (pn i64)) (attrs loop-header) (= (c b1) (l.le pn (i 0))) (br c d s))\n" + "    (block s () (= (nn i64) (l.sub pn (i 1))) (jump (h px nn)))\n" + "    (block d () (ret px)))\n" + "  (func caller ((v val) (n i64)) -> (val) (attrs (effects trap div) loop-opt)\n" + "    (block e ((v val) (n i64)) (tailcall (sym lp_any) v n (attr ret-guard \"fix\")))))\n");
  const pRg = xaAirParseStr(sRg);
  const fnsRg = (al_truthy(xaAirErrP(pRg)) ? null : xaAirOptLInlineStraightMod(xaAirModFuncs(tail(pRg))));
  const fcRg = ((fnsRg === null) ? null : xaAirOptStFindFnLoop(fnsRg, "caller"));
  const vrRg = ((fnsRg === null) ? null : xaAirVerifyMod(xaAirMkMod("c3_sl_retguard", null, fnsRg, null)));
  const rgOk = (
    al_bool((!(fcRg === null))) &&
    (
      al_bool((!(vrRg === null))) &&
      (al_bool((!(head(vrRg) === null))) && al_bool((xaAirOptStCountCallee(fcRg, "lp_any") === 1n)))
    )
  );
  return append(
    xaAirOptLicmStFails(
      [
        xaAirOptLicmStCheck(dpOk, "r496-dp-raw-vec-set-no-vl-cse"),
        xaAirOptLicmStCheck(pwOk, "r496-pwf-chain-lenof-fact-subst"),
        xaAirOptLicmStCheck(ptwProvOk, "ptw-provenance-alias-guard"),
        xaAirOptLicmStCheck(rgOk, "c3-sl-loop-retguard-fix-kept"),
        xaAirOptLicmStCheck(xaAirOptR2StGuardsP(), "r2-trm-width-and-r3-sink-refine")
      ],
      null
    ),
    xaAirOptLC3Selftest()
  );
}

